// The lost textures: the Remaster lacks some of the pictures the game was first sold with, and has others that lie as the shapes of 2010 needed them, not as its own do. They are put together anew out of the Remaster's own textures
// (remake.cpp, remake.inc), so that things look much as they did in 2010. That happens once, on the player's PC, and is kept in BioShock2Reborn\cache.
#include "lost.h"
#include "remake.h"
#include <string.h>
#include <algorithm>
#include <exception>
#include <map>
#include <unordered_map>
#include "remake.inc"
static const int kCount = sizeof kRecipes / sizeof *kRecipes; static const char kSort[] = "r4";      // changed whenever the pictures come out differently
static volatile LONG s_have[kCount], s_running = 0, s_stop = 0, s_ready = 0; static int s_wanted = -1;
static std::wstring Dir() { return g_modDir + L"cache\\"; } static std::wstring File(int i) { const std::string n = std::string(kRecipes[i].name) + "." + kSort + ".pst"; return Dir() + std::wstring(n.begin(), n.end()); }
// ---- the work, on a thread of its own that gives way to the game
static FILE* Open(const std::wstring& p) { return _wfopen(p.c_str(), L"rb"); }
static void Say(const std::string& s) { Log("The lost textures: %s", s.c_str()); }
static bool Keep(const char* name, const remake::Picture& p) {
    const int at = LostJob(name); if (at < 0) return false; const std::wstring f = File(at), t = f + L".tmp"; FILE* h = _wfopen(t.c_str(), L"wb"); if (!h) return false; const bool ok = remake::Save(h, p) && !ferror(h); fclose(h);
    if (!ok || !MoveFileExW(t.c_str(), f.c_str(), MOVEFILE_REPLACE_EXISTING)) { DeleteFileW(t.c_str()); return false; } InterlockedExchange(&s_have[at], 1); InterlockedIncrement(&s_ready); return true; }
static DWORD WINAPI Work(LPVOID) {
    LARGE_INTEGER t0, t1, fq; QueryPerformanceCounter(&t0); CreateDirectoryW(Dir().c_str(), nullptr); WIN32_FIND_DATAW d; HANDLE h = FindFirstFileW((Dir() + L"*.pst*").c_str(), &d);
    if (h != INVALID_HANDLE_VALUE) { do { bool keep = false; for (int i = 0; i < kCount; ++i) keep |= Dir() + d.cFileName == File(i); if (!keep) DeleteFileW((Dir() + d.cFileName).c_str()); } while (FindNextFileW(h, &d)); FindClose(h); }      // (those of an older version)
    std::wstring root = g_gameDir; for (int i = 0; i < 2; ++i) { const size_t p = root.find_last_of(L"\\/", root.size() - 2); if (p != std::wstring::npos) root = root.substr(0, p + 1); }
    const remake::Paths ps = {root, &Open, &Say, &s_stop}; int made = 0, not_ = 0; for (int i = 0; i < kCount && !s_stop; ++i) if (!s_have[i]) { bool ok = false; try { ok = remake::Make(ps, kSources, sizeof kSources / sizeof *kSources, kRecipes[i], &Keep); } catch (const std::exception& e) { Say(std::string(kRecipes[i].name) + ": " + e.what()); } if (ok) ++made; else if (!s_stop) ++not_; }
    QueryPerformanceCounter(&t1); QueryPerformanceFrequency(&fq); Log("The lost textures: %d made in %.1f s, %d not", made, (t1.QuadPart - t0.QuadPart) / (double)fq.QuadPart, not_); InterlockedExchange(&s_running, 0); return 0; }
void LostTick() {      // called with every picture
    const int want = g_cfg.lostTextures && g_cfg.fixMaterials; if (s_wanted == want) return; if (s_running) { InterlockedExchange(&s_stop, 1); return; } s_stop = 0; s_wanted = want; if (!want) return;
    LONG n = 0; for (int i = 0; i < kCount; ++i) n += s_have[i] = GetFileAttributesW(File(i).c_str()) != INVALID_FILE_ATTRIBUTES; s_ready = n; if (n == kCount) return;
    s_running = 1; if (HANDLE h = CreateThread(nullptr, 0, &Work, nullptr, 0, nullptr)) { SetThreadPriority(h, THREAD_PRIORITY_BELOW_NORMAL); CloseHandle(h); } else s_running = 0; }
const char* LostStatus() {
    static char b[300]; if (!g_cfg.lostTextures) return "The Remaster lost some textures of 2010. This makes them anew out of the Remaster's own ones, so that things look as they did then."; if (!g_cfg.fixMaterials) return "This needs Fix Wrong Textures.";
    if (s_running) snprintf(b, sizeof b, "Being made out of the Remaster's own textures: %d of %d. You can go on playing.", (int)s_ready, kCount); else snprintf(b, sizeof b, "%d of %d textures the Remaster lost, made anew out of its own ones to look like 2010. You see a change after the next loading.", (int)s_ready, kCount); return b; }
int LostJob(const char* name) { for (int i = 0; i < kCount; ++i) if (!strcmp(kRecipes[i].name, name)) return i; return -1; }
bool LostHas(int job) { return g_cfg.lostTextures && s_wanted == 1 && job >= 0 && s_have[job]; }
// ---- as a texture of the game: it is made with the engine's own calls, like one that is painted by the program, and handed all its sizes
struct Mine { int job; uint32_t name[2]; }; static std::unordered_map<UObj*, Mine> s_mine; static std::map<std::pair<int, UObj*>, UObj*> s_level;
static UObj* Root(UObj* o) { for (int i = 0; o && i < 8; ++i) { UObj* g = o->At<UObj*>(0x1c); if (!g) break; o = g; } return o; }
void LostNewLevel() { s_level.clear(); }
bool LostIs(UObj* t, int job) { auto i = s_mine.find(t); if (i == s_mine.end() || i->second.job != job) return false; int n = 0; UObj** o = Objects(&n); for (int k = 0; k < n; ++k) if (o[k] == t) return ObjClass(t) == ClassOf("Texture") && t->At<uint32_t>(0x20) == i->second.name[0] && t->At<uint32_t>(0x24) == i->second.name[1]; s_mine.erase(i); return false; }
UObj* LostPicture(int job, UObj* by) {
    if (!LostHas(job)) return nullptr; UObj*& have = s_level[{job, Root(by)}]; if (have) return have; UObj* cls = ClassOf("Texture"); if (!cls) return nullptr;
    remake::Picture p; FILE* f = _wfopen(File(job).c_str(), L"rb"); const bool ok = f && remake::Load(f, p); if (f) fclose(f); if (!ok) { Log("%ls cannot be read", File(job).c_str()); InterlockedExchange(&s_have[job], 0); return nullptr; }
    UObj* t = ((UObj* (__cdecl*)(UObj*, UObj*, uint32_t, uint32_t, uint32_t, uint32_t, UObj*, void*, void*))G(A::MakeObject))(cls, by->At<UObj*>(0x1c), 0, 0, 4, 0, nullptr, GV<void*>(A::ErrorOut), nullptr); if (!t) return nullptr;
    struct Level { int w, h; uint8_t wb, hb, pad[2]; int zero; void** vt; void* from; int a, at, b; uint8_t* data; int n, max, rest; }; static_assert(sizeof(Level) == 0x34, "the size of a level");
    t->At<uint8_t>(0x1bc) = p.alpha ? 8 : 3; t->At<uint8_t>(0x1bd) = strstr(kRecipes[job].name, "_n") ? 1 : 0; ((void (__thiscall*)(UObj*, int, int))t->vt[0x158 / 4])(t, p.w, p.h);      // the first size
    struct List { Level* p; int n, max; }; List& l = t->At<List>(0x23c); const uint8_t* d = p.data.data(); int bw = 0, bh = 0; while ((1 << bw) < p.w) ++bw; while ((1 << bh) < p.h) ++bh;
    for (int i = 0; i < p.levels; ++i) { const int w = std::max(1, p.w >> i), h = std::max(1, p.h >> i), n = ((w + 3) / 4) * ((h + 3) / 4) * (p.alpha ? 16 : 8);
        if (i) { const int at = ((int (__thiscall*)(List*, int, int))G(A::ListAdd))(&l, 1, sizeof(Level)); ((void (__thiscall*)(Level*, uint8_t, uint8_t, int))G(A::NewLevel))(l.p + at, (uint8_t)std::max(0, bw - i), (uint8_t)std::max(0, bh - i), n); }
        Level& q = l.p[i]; if (!q.data || q.n < n) { Log("A size of a texture has %d bytes, not %d", q.n, n); l.n = i; break; } memcpy(q.data, d, n); d += n; }
    t->At<uint32_t>(0x1e8) |= 0x10; if (g_cfg.dbgLog) Log("%s: %dx%d, %d sizes, at %p", kRecipes[job].name, p.w, p.h, l.n, t); s_mine[t] = {job, {t->At<uint32_t>(0x20), t->At<uint32_t>(0x24)}}; return have = t; }
