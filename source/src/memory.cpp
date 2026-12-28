// The game is a 32 bit program: everything it holds has to fit into 4 GB. Its menus keep every picture of every Flash file twice for nothing:
// once because the unpacked picture is never freed (a leak in the game: only its description is), once as a copy that waits for the first
// time the picture is drawn. In the first levels that is more than 1 GB. Here the leak is closed, and the waiting copy is kept outside of the
// 4 GB, in memory of its own that is looked at only for the moment the texture is made. The same picture in several files is kept once.
#include "common.h"
#include <map>
#include <vector>

typedef void (__thiscall* FreeFn)(void*, void*); typedef void* (__thiscall* MallocFn)(void*, uint32_t, uint32_t);
static void GameFree(void* p) { void* m = GV<void*>(A::Malloc); if (m && p) (*(FreeFn**)m)[4](m, p); }
static void* GameMalloc(uint32_t n) { void* m = GV<void*>(A::Malloc); return m ? (*(MallocFn**)m)[2](m, n, 8) : nullptr; }
static void GameDelete(void* p) { void* m = GV<void*>(A::Malloc); if (m && p) (*(FreeFn**)m)[10](m, p); }      // what was made with "new"

// The end of DefineBitsLossless: it frees the 16 bytes that describe the picture, {pixels, width, height, bytes per line}, and not the pixels.
extern "C" void __stdcall FlashImageDone(void** im) { if (!im) return; GameDelete(im[0]); GameDelete(im); }

struct Kept { HANDLE h; uint32_t n; uint64_t key; int refs; void* tex; };      // tex: the engine's texture
static void Hold(void* t, bool on) { void* r = GV<void*>(A::Rhi); if (r && t) (*(void (__thiscall***)(void*, void*))r)[(on ? 0x21c : 0x26c) / 4](r, t); }
static CRITICAL_SECTION s_cs; static bool s_ready = false; static std::map<void*, Kept*> s_of; static std::multimap<uint64_t, Kept*> s_by;
static uint64_t s_bytes = 0, s_saved = 0;
static uint64_t Key(const uint8_t* p, uint32_t n) { uint64_t h = 0xcbf29ce484222325ull ^ n; for (uint32_t i = 0; i + 8 <= n; i += 8) { uint64_t v; memcpy(&v, p + i, 8); h = (h ^ v) * 0x9e3779b97f4a7c15ull; h ^= h >> 29; } return h; }

// The class of the menus' pictures: +8 format, +c width, +10 height, +14 bytes per line, +18 the pixels until the texture is made, +20 the texture, +28 how many bytes
int ButtonOf(const uint8_t* p, uint32_t w, uint32_t h, uint32_t n); void ButtonNext(int job); static std::map<void*, int> s_job;
typedef void (__thiscall* CtorFn)(uint8_t*, uint32_t, uint32_t*, void*); static CtorFn o_ctor;
static void __thiscall Hk_Ctor(uint8_t* b, uint32_t fmt, uint32_t* desc, void* src) {
    o_ctor(b, fmt, desc, src); void*& data = *(void**)(b + 0x18); const uint32_t n = *(uint32_t*)(b + 0x28); if (!data) return;
    if (n < 0x8000) { const int job = ButtonOf((const uint8_t*)data, *(uint32_t*)(b + 0xc), *(uint32_t*)(b + 0x10), n); if (job >= 0) { EnterCriticalSection(&s_cs); s_job[b] = job; LeaveCriticalSection(&s_cs); } return; }
    const uint64_t key = Key((const uint8_t*)data, n) ^ ((uint64_t)fmt << 56) ^ ((uint64_t)*(uint32_t*)(b + 0xc) << 40);
    EnterCriticalSection(&s_cs); Kept* k = nullptr;
    for (auto r = s_by.equal_range(key); r.first != r.second && !k; ++r.first) if (r.first->second->n == n) if (void* v = MapViewOfFile(r.first->second->h, FILE_MAP_READ, 0, 0, n)) { if (!memcmp(v, data, n)) k = r.first->second; UnmapViewOfFile(v); }
    if (k) s_saved += n;
    else if (HANDLE h = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, n, nullptr)) {
        if (void* v = MapViewOfFile(h, FILE_MAP_WRITE, 0, 0, n)) { memcpy(v, data, n); UnmapViewOfFile(v); k = new Kept{h, n, key, 0, nullptr}; s_by.insert({key, k}); s_bytes += n; } else CloseHandle(h); }
    if (k) { ++k->refs; s_of[b] = k; GameFree(data); data = nullptr; }
    LeaveCriticalSection(&s_cs);
}
typedef void* (__thiscall* TexFn)(uint8_t*, void**); static TexFn o_tex;       // makes the texture at the first use, and frees the pixels then
static void* __thiscall Hk_Tex(uint8_t* b, void** out) {
    void*& t = *(void**)(b + 0x20); if (t) return o_tex(b, out);
    EnterCriticalSection(&s_cs); auto i = s_of.find(b); Kept* k = i == s_of.end() ? nullptr : i->second; { auto j = s_job.find(b); if (j != s_job.end()) ButtonNext(j->second); }
    if (k && k->tex) { Hold(k->tex, true); t = k->tex; } else if (k) if (void* v = MapViewOfFile(k->h, FILE_MAP_READ, 0, 0, k->n)) { if (void* p = GameMalloc(k->n)) { memcpy(p, v, k->n); *(void**)(b + 0x18) = p; } UnmapViewOfFile(v); }
    void* r = o_tex(b, out); ButtonNext(-1); if (k && t && !k->tex) { k->tex = t; Hold(t, true); }
    LeaveCriticalSection(&s_cs); return r;
}
typedef void (__thiscall* DtorFn)(uint8_t*); static DtorFn o_dtor;
static void __thiscall Hk_Dtor(uint8_t* b) {
    EnterCriticalSection(&s_cs); s_job.erase(b); auto i = s_of.find(b);
    if (i != s_of.end()) { Kept* k = i->second; s_of.erase(i); if (!--k->refs) { for (auto r = s_by.equal_range(k->key); r.first != r.second; ++r.first) if (r.first->second == k) { s_by.erase(r.first); break; } if (k->tex) Hold(k->tex, false); CloseHandle(k->h); s_bytes -= k->n; delete k; } }
    LeaveCriticalSection(&s_cs); o_dtor(b);
}
void MemoryNote(FILE* f) { if (!s_ready) return; EnterCriticalSection(&s_cs); int t = 0; uint64_t v = 0; for (auto& e : s_by) if (e.second->tex) { ++t; v += e.second->n; } fprintf(f, "menu pictures: %zu in use, %zu different ones, %.1f MB kept outside, %.1f MB found to be the same as another; %d are textures (%.1f MB)\n", s_of.size(), s_by.size(), s_bytes / 1048576., s_saved / 1048576., t, v / 1048576.); LeaveCriticalSection(&s_cs); }

void MemoryStart() {
    if (!g_isGame) return; InitializeCriticalSection(&s_cs); s_ready = true;
    static const uint8_t was[6] = {0x8B, 0x01, 0x56, 0xFF, 0x50, 0x28}; uint8_t* at = G<uint8_t*>(A::ImageDone);     // mov eax,[ecx]; push esi; call [eax+28]
    if (!memcmp(at, was, 6)) { uint8_t j[6] = {0x56, 0xE8}; const int32_t d = (int32_t)((uint32_t)(uintptr_t)&FlashImageDone - (uint32_t)(uintptr_t)(at + 6)); memcpy(j + 2, &d, 4); WriteMem(at, j, 6); } else Log("The leak of the menu pictures is not where it was");
    if (GameCodeHook(G(A::BitmapGone), (void*)&Hk_Dtor, (void**)&o_dtor, "~FGameswfBitmap") && GameCodeHook(G(A::BitmapTex), (void*)&Hk_Tex, (void**)&o_tex, "FGameswfBitmap texture")) GameCodeHook(G(A::FlashBitmap), (void*)&Hk_Ctor, (void**)&o_ctor, "FGameswfBitmap");
}
