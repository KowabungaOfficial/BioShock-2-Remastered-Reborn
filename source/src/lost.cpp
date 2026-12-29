// The lost textures: the Remaster lacks some of the pictures the game was first sold with, and has others that lie as the shapes of 2010 needed them, not as its own do. The mod brings them along in BioShock2Reborn\\textures: made anew
// out of the Remaster's own textures (tools/textures in the sources), so that things look much as they did in 2010.
#include "lost.h"
#include <string.h>
#include <algorithm>
#include <map>
#include <unordered_map>
#include <vector>
static const char* const kNames[] = {"shelves", "shelves_s", "shelves_n", "chewed", "chewed_n", "chewed_s", "ceilingb", "ceilingb_s", "ceilingb_n", "signd", "banner", "cabinet", "shelf", "frame", "bench", "gurney", "suitcase", "pillar", "shelving", "shelving_low", "shelving_old", "door", "vending", "piston", "lamp", "columns", "arch", "counter", "counter_broken", "fence", "peephole", "wall_a", "wall_i", "wall_anim", "stairs", "steel"};
static const int kCount = sizeof kNames / sizeof *kNames; static bool s_have[kCount]; static int s_wanted = -1, s_ready = 0;
static std::wstring File(int i) { const std::string n = std::string(kNames[i]) + ".pst"; return g_modDir + L"textures\\" + std::wstring(n.begin(), n.end()); }
struct Picture { int w = 0, h = 0, levels = 0; bool alpha = false; std::vector<uint8_t> data; };      // DXT1, or DXT5 with alpha, all sizes down to 4 one after the other
static bool Load(FILE* f, Picture& p) { uint32_t h[6]; if (fread(h, 1, 24, f) != 24 || h[0] != 0x31545350 || h[1] > 8192 || h[2] > 8192 || h[1] < 4 || h[2] < 4 || h[3] < 1 || h[3] > 14 || h[5] > 128u << 20) return false; p.w = h[1]; p.h = h[2]; p.levels = h[3]; p.alpha = h[4] != 0; size_t want = 0;
    for (uint32_t i = 0; i < h[3]; ++i) want += (size_t)((std::max(1u, h[1] >> i) + 3) / 4) * ((std::max(1u, h[2] >> i) + 3) / 4) * (p.alpha ? 16 : 8); if (want != h[5]) return false; p.data.resize(want); return fread(p.data.data(), 1, want, f) == want; }
void LostTick() {      // called with every picture
    const int want = g_cfg.lostTextures && g_cfg.fixMaterials; if (s_wanted == want) return; s_wanted = want; if (!want) return; s_ready = 0; for (int i = 0; i < kCount; ++i) s_ready += s_have[i] = GetFileAttributesW(File(i).c_str()) != INVALID_FILE_ATTRIBUTES; Log("The lost textures: %d of %d are there", s_ready, kCount);
    const std::wstring dir = g_modDir + L"cache\\"; WIN32_FIND_DATAW d; HANDLE h = FindFirstFileW((dir + L"*.pst*").c_str(), &d); if (h != INVALID_HANDLE_VALUE) { do DeleteFileW((dir + d.cFileName).c_str()); while (FindNextFileW(h, &d)); FindClose(h); } }      // (version 1.04 and older made them on the player's PC and kept them there)
const char* LostStatus() {
    static char b[300]; if (g_cfg.lostTextures && !g_cfg.fixMaterials) return "This needs Fix Wrong Textures."; if (g_cfg.lostTextures && s_ready < kCount) { snprintf(b, sizeof b, "Only %d of its %d textures are in BioShock2Reborn\\textures. Copy the mod's folder anew.", s_ready, kCount); return b; }
    return "The Remaster lost some textures of 2010. These are made anew out of the Remaster's own ones, so that things look as they did then. You see a change after the next loading."; }
int LostJob(const char* name) { for (int i = 0; i < kCount; ++i) if (!strcmp(kNames[i], name)) return i; return -1; }
bool LostHas(int job) { return g_cfg.lostTextures && s_wanted == 1 && job >= 0 && s_have[job]; }
// ---- as a texture of the game: it is made with the engine's own calls, like one that is painted by the program, and handed all its sizes
struct Mine { int job; uint32_t name[2]; }; static std::unordered_map<UObj*, Mine> s_mine; static std::map<std::pair<int, UObj*>, UObj*> s_level;
static UObj* Root(UObj* o) { for (int i = 0; o && i < 8; ++i) { UObj* g = o->At<UObj*>(0x1c); if (!g) break; o = g; } return o; }
void LostNewLevel() { s_level.clear(); }
bool LostIs(UObj* t, int job) { auto i = s_mine.find(t); if (i == s_mine.end() || i->second.job != job) return false; int n = 0; UObj** o = Objects(&n); for (int k = 0; k < n; ++k) if (o[k] == t) return ObjClass(t) == ClassOf("Texture") && t->At<uint32_t>(0x20) == i->second.name[0] && t->At<uint32_t>(0x24) == i->second.name[1]; s_mine.erase(i); return false; }
UObj* LostPicture(int job, UObj* by) {
    if (!LostHas(job)) return nullptr; UObj*& have = s_level[{job, Root(by)}]; if (have) return have; UObj* cls = ClassOf("Texture"); if (!cls) return nullptr;
    Picture p; FILE* f = _wfopen(File(job).c_str(), L"rb"); const bool ok = f && Load(f, p); if (f) fclose(f); if (!ok) { Log("%ls cannot be read", File(job).c_str()); s_have[job] = false; return nullptr; }
    UObj* t = ((UObj* (__cdecl*)(UObj*, UObj*, uint32_t, uint32_t, uint32_t, uint32_t, UObj*, void*, void*))G(A::MakeObject))(cls, by->At<UObj*>(0x1c), 0, 0, 4, 0, nullptr, GV<void*>(A::ErrorOut), nullptr); if (!t) return nullptr;
    struct Level { int w, h; uint8_t wb, hb, pad[2]; int zero; void** vt; void* from; int a, at, b; uint8_t* data; int n, max, rest; }; static_assert(sizeof(Level) == 0x34, "the size of a level");
    t->At<uint8_t>(0x1bc) = p.alpha ? 8 : 3; t->At<uint8_t>(0x1bd) = strstr(kNames[job], "_n") ? 1 : 0; ((void (__thiscall*)(UObj*, int, int))t->vt[0x158 / 4])(t, p.w, p.h);      // the first size
    struct List { Level* p; int n, max; }; List& l = t->At<List>(0x23c); const uint8_t* d = p.data.data(); int bw = 0, bh = 0; while ((1 << bw) < p.w) ++bw; while ((1 << bh) < p.h) ++bh;
    for (int i = 0; i < p.levels; ++i) { const int w = std::max(1, p.w >> i), h = std::max(1, p.h >> i), n = ((w + 3) / 4) * ((h + 3) / 4) * (p.alpha ? 16 : 8);
        if (i) { const int at = ((int (__thiscall*)(List*, int, int))G(A::ListAdd))(&l, 1, sizeof(Level)); ((void (__thiscall*)(Level*, uint8_t, uint8_t, int))G(A::NewLevel))(l.p + at, (uint8_t)std::max(0, bw - i), (uint8_t)std::max(0, bh - i), n); }
        Level& q = l.p[i]; if (!q.data || q.n < n) { Log("A size of a texture has %d bytes, not %d", q.n, n); l.n = i; break; } memcpy(q.data, d, n); d += n; }
    t->At<uint32_t>(0x1e8) |= 0x10; if (g_cfg.dbgLog) Log("%s: %dx%d, %d sizes, at %p", kNames[job], p.w, p.h, l.n, t); s_mine[t] = {job, {t->At<uint32_t>(0x20), t->At<uint32_t>(0x24)}}; return have = t; }
