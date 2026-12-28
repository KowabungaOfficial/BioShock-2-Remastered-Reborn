// Materials that point at the wrong picture, or at none, although the right one lies in the same level: they are pointed at it while the game runs. No file of the game is changed.
// Which picture belongs to which shape was found by laying the shapes' own outlines over all pictures in the game's files. A list of what another mod replaces helped to know where to look; the pictures used here are all
// the game's own.
#include "engine.h"
#include <math.h>
#include <string.h>
#include <algorithm>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>
struct Arr { uint8_t* p; int n, max; }; struct Mask { UObj* m; uint8_t ch; };
static std::string Path(UObj* o) { UObj* g = o ? o->At<UObj*>(0x1c) : nullptr; return g ? ObjName(g) + "." + ObjName(o) : ObjName(o); }
static bool Same(const std::string& a, const char* b) { return !_stricmp(a.c_str(), b); }
static bool IsMat(UObj* o) { return IsA(o, "Shader"); }
static UObj* Top(UObj* o) { for (int i = 0; o && i < 8; ++i) { UObj* g = o->At<UObj*>(0x1c); if (!g) break; o = g; } return o; }      // the file it came from: two files that are loaded together can each have a thing of the same name
static UObj* Find(const char* path, const char* cls, UObj* by = nullptr) { int n = 0; UObj *any = nullptr, *k = ClassOf(cls), **o = Objects(&n); const char* nm = strrchr(path, '.'); nm = nm ? nm + 1 : path; for (int i = 0; i < n; ++i) if (o[i] && (k && by ? ObjClass(o[i]) == k : IsA(o[i], cls)) && Same(ObjName(o[i]), nm) && Same(Path(o[i]), path)) { if (!by || Top(o[i]) == Top(by)) return o[i]; any = o[i]; } return any; }
static const char* const kSlots[] = {"Diffuse", "NormalMap", "SpecularColorMap", "Emissive", "Subsurface"}; static const char* const kMasks[] = {"Opacity", "HeightMap", "SpecularMask", "GlossinessMask", "EmissiveMask", "ReflectionMask"}; static const char* const kNums[] = {"Glossiness", "SpecularBrightness", "SpecularCubeMapBrightness", "EmissiveBrightness", "HeightMapStrength"}; static const char* const kBytes[] = {"OutputBlending"}; static const char* const kColors[] = {"DiffuseColor", "SpecularColor", "EmissiveColor"}; static const char* const kBools[] = {"Masked", "TwoSided", "UseSpecularCubemaps", "ForceTransparentSorting"};
// The engine reads a material's pictures only once, when it is drawn for the first time, and keeps what it found with it (once for each of up to six threads that draw). After a change it has to read them again.
// Things that bring their own material along keep what they were first drawn with until the level is loaded again.
#include <mutex>
struct DevMat { void** vt; }; static std::mutex s_m; static std::unordered_map<UObj*, int> s_again; static UObj* volatile s_few[8]; int g_matAgain = 0;      // s_few: the ones that wait, to be looked through without the lock for each thing that is drawn
static void* (__fastcall* o_Dev)(void*, void*, UObj*);
static void Few() { int i = 0; for (auto& q : s_again) if (i < 8) s_few[i++] = q.first; while (i < 8) s_few[i++] = nullptr; }
static void* __fastcall Hk_Dev(void* mgr, void* e, UObj* m) {
    bool one = false; if (m && s_few[0]) for (auto& q : s_few) one |= q == m;
    if (one) { const uint32_t tls = (uint32_t)((void***)__readfsdword(0x2c))[GV<int>(A::TlsIndex)], slot = *(uint32_t*)(tls + A::DrawSlot); bool now = false;
        if (slot < 6) { std::lock_guard<std::mutex> l(s_m); auto i = s_again.find(m); if (i != s_again.end() && (i->second >> slot & 1)) { now = true; i->second &= ~(1 << slot); if (!i->second) { s_again.erase(i); Few(); } } }
        if (now) if (DevMat* d = m->At<DevMat*>(A::DeviceBind + 4 * slot)) { ((void (__thiscall*)(DevMat*, UObj*, int))d->vt[1])(d, m, 1); ++g_matAgain; } }
    return o_Dev(mgr, e, m); }
static void Again(UObj* m) { std::lock_guard<std::mutex> l(s_m); s_again[m] = 63; Few(); }
static void AgainNone() { std::lock_guard<std::mutex> l(s_m); s_again.clear(); Few(); }
// ---- the lists. The remaster has new, larger pictures, and some of them went to the wrong material, for example to one of the same name in another package. What they show does not fit the shape: its parts lie
// elsewhere in the picture. Each of these materials gets the picture that fits, and it is always one that the same level has in memory already.
// slot: which picture of the material. "#rrggbb": a color it is multiplied with, where the right picture is a clean one and the thing stands in a flooded place.
struct Fix { const char *mat, *slot, *pic; };
static const Fix kFix[] = {
    // the color picture is one of something else; the one of the shine is still their own and shows them in their colors
    {"GUL_Furniture.Cabinet", "Diffuse", "GUL_Furniture.Cabinet_Spec"}, {"GUL_Furniture.shelf", "Diffuse", "GUL_Furniture.shelf_spec"}, {"GTO_decor.bench_diffuse_shader", "Diffuse", "GTO_decor.bench_specular"}, {"GUL_Signs.frame", "Diffuse", "GUL_Signs.Frame_spec"},
    // Dionysus Park: the dirty version of a thing has the pictures of something else; the ones of the clean version fit
    {"GAL_Stairs.gate_01_fence_dirty", "Diffuse", "Gen_Doors.Gate_01_Fence_ALT_Diffuse"}, {"GAL_Stairs.gate_01_fence_dirty", "NormalMap", "Gen_Doors.Gate_01_Fence_ALT_Normal"}, {"GAL_Stairs.gate_01_fence_dirty", "SpecularMask", "Gen_Doors.Gate_01_Fence_ALT_Specular"},
    {"GEN_Doorways.GAL_PeepHoleDoor", "Diffuse", "Gen_Doors.PeepHoleDoor_Diffuse"}, {"GEN_Doorways.GAL_PeepHoleDoor", "NormalMap", "Gen_Doors.PeepHoleDoor_NormalMap"}, {"GEN_Doorways.GAL_PeepHoleDoor", "SpecularMask", "Gen_Doors.PeepHoleDoor_specular"}, {"GEN_Doorways.GAL_PeepHoleDoor", "GlossinessMask", "Gen_Doors.PeepHoleDoor_specular"},
    {"GEN_WallMachinery.Walltech_dirty", "Diffuse", "GEN_WallMachinery.WallTech_Diffuse"}, {"GEN_WallMachinery.Walltech_dirty", "NormalMap", "GEN_WallMachinery.WallTech_Normal"}, {"GEN_WallMachinery.Walltech_dirty", "SpecularColorMap", "GEN_WallMachinery.WallTech_Diffuse"}, {"GEN_WallMachinery.Walltech_dirty", "SpecularMask", "GEN_WallMachinery.WallTech_Spec"}, {"GEN_WallMachinery.Walltech_dirty", "GlossinessMask", "GEN_WallMachinery.WallTech_Spec"},
    {"GAL_Stairs.gate_01_fence_dirty", "DiffuseColor", "#8c8a78"}, {"GEN_WallMachinery.Walltech_dirty", "DiffuseColor", "#a0a080"}, {"Gen_BattleDebris.StraightCornerEndcapBroken_Diffuse_shader", "DiffuseColor", "#8a8f60"},
};
// Things whose own material fits them, but that were given another one: they keep their own. That has to be done while the level is loaded.
struct Skin { const char *mesh, *mat; int slot; };
static const Skin kSkin[] = {{"Gen_BattleDebris.Gen_Counter_StraightBroken", "GAL_Flood_Aftermath.StraightCapBroken_Sha", 0}};
// Parts of things with no material at all: they get the one of the same part in a sister of the thing.
struct Part { const char *mesh, *mat; int slot; };
static const Part kPart[] = {{"Res_Decor.Fridge_Red_Opened", "Res_Decor.Fridge_Diffuse_shader", 1}};
// Shapes that still lie on an old picture which the remaster does not have any more, and that were given a picture in which the parts lie elsewhere. Their points in the picture are moved onto the part of it that shows what belongs there:
// all points from first to last as one piece onto the middle of the place, or each piece of the shape for itself to somewhere in the place. points: how many the shape has, so that another one of the same name is left alone.
struct Lay { const char* mesh; int points, first, last; bool whole; float size, place[4]; };
static const Lay kLay[] = {
    {"Ryan.Key_Slot", 121, 0, 71, true, 1.09f, {.2f, .7844f, .2f, .7844f}},      // the ring of the ticket machine in Ryan Amusements: it lay on the two knobs of the television, now on the round frame of its screen
    {"Rec_Stores.Shelving_justshelf_single_broken", 366, 0, 365, false, .62f, {.05f, .365f, .38f, .955f}},      // the broken shelf there: the gaps between the boards were black bars across it, now it has the large board that whole shelves have
};
static const int kFixes = sizeof kFix / sizeof *kFix;
// Done: one place in a material that holds something else now.
struct Done { UObj* m; int fix, off; uint32_t was, now; std::string wasPath; }; static std::vector<Done> s_done; static volatile LONG s_new = 0; static bool s_on = false; static uint8_t s_off[kFixes]; static int s_parts = 0;
static void Put(const Done& d, bool on) { uint32_t& p = d.m->At<uint32_t>(d.off); const uint32_t v = on ? d.now : d.was; if (p != v) { p = v; Again(d.m); } }
// Once after new materials were loaded, and when the switch was used: all materials and pictures are gone through a single time.
static std::string Low(std::string s) { for (char& c : s) c = (char)tolower(c); return s; }
static const char* Last(const char* p) { const char* d = strrchr(p, '.'); return d ? d + 1 : p; }
static void Pass() {
    static std::unordered_map<std::string, int> want; if (want.empty()) { for (auto& f : kFix) { want[Low(Last(f.mat))] |= 1; if (*f.pic != '#') want[Low(Last(f.pic))] |= 2; } }
    static int at[kFixes]; static bool known = false; if (!known) { if (FieldIn("Shader", "Diffuse").off < 0) return; known = true; for (int i = 0; i < kFixes; ++i) at[i] = FieldIn("Shader", kFix[i].slot).off; }
    LARGE_INTEGER t0, t1, fq; QueryPerformanceCounter(&t0); int n = 0; UObj** o = Objects(&n); if (!o) return; typedef std::unordered_map<std::string, std::vector<UObj*>> List; List mats, pics; std::unordered_map<UObj*, int> live; for (auto& d : s_done) { live[d.m]; if (d.was && *kFix[d.fix].pic != '#') live[(UObj*)d.was]; } UObj *shader = ClassOf("Shader"), *tex = ClassOf("Texture");
    for (int i = 0; i < n; ++i) { UObj* x = o[i]; if (!x) continue; if (!live.empty()) { auto l = live.find(x); if (l != live.end()) l->second = 1; } UObj* c = ObjClass(x); if (c != shader && c != tex) continue; const auto w = want.find(Low(ObjName(x))); if (w == want.end()) continue; if ((w->second & 1) && c == shader) mats[Low(Path(x))].push_back(x); if ((w->second & 2) && c == tex) pics[Low(Path(x))].push_back(x); }
    // what was set right before is kept only as long as all the things are still the same ones: another place may have put something else where they lay
    auto Is = [](List& l, const char* p, UObj* x) { auto i = l.find(Low(p)); if (i != l.end()) for (UObj* q : i->second) if (q == x) return true; return false; };
    std::vector<Done> keep; for (auto& d : s_done) { const Fix& f = kFix[d.fix]; if (live[d.m] && Is(mats, f.mat, d.m) && (*f.pic == '#' || (Is(pics, f.pic, (UObj*)d.now) && (!d.was || (live[(UObj*)d.was] && Path((UObj*)d.was) == d.wasPath))))) keep.push_back(d); } if (keep.size() != s_done.size()) AgainNone(); s_done.swap(keep);
    for (int i = 0; i < kFixes; ++i) { const Fix& f = kFix[i]; auto ms = mats.find(Low(f.mat)); if (ms == mats.end() || at[i] < 0) continue; const bool color = *f.pic == '#'; auto ps = pics.find(Low(f.pic)); if (!color && ps == pics.end()) continue;
        for (UObj* m : ms->second) { bool have = false; for (auto& d : s_done) have |= d.fix == i && d.m == m; if (have) continue; Done d = {m, i, at[i], m->At<uint32_t>(at[i]), 0, ""};
            if (color) d.now = strtoul(f.pic + 1, nullptr, 16) | (d.was & 0xff000000); else { UObj* pic = ps->second[0]; for (UObj* p : ps->second) if (Top(p) == Top(m)) pic = p; d.now = (uint32_t)pic; if (d.was) d.wasPath = Path((UObj*)d.was); } if (d.was != d.now) s_done.push_back(d); } }
    int k = 0; for (auto& d : s_done) { const bool on = s_on && !s_off[d.fix]; Put(d, on); k += on; } QueryPerformanceCounter(&t1); QueryPerformanceFrequency(&fq); if (k || s_parts) Log("Wrong textures set right here: %d, parts without one: %d (%.1f ms)", k, s_parts, (t1.QuadPart - t0.QuadPart) * 1000. / fq.QuadPart); }
static void (__fastcall* o_ShaderLoaded)(UObj*); static void __fastcall Hk_ShaderLoaded(UObj* m) { o_ShaderLoaded(m); InterlockedExchange(&s_new, 1); }
static float FromHalf(uint16_t h) { const int e = h >> 10 & 31, m = h & 1023; const float v = e ? ldexpf((float)(m + 1024), e - 25) : ldexpf((float)m, -24); return h >> 15 ? -v : v; }
static uint16_t ToHalf(float v) { const uint16_t s = v < 0 ? 0x8000 : 0; v = fabsf(v); if (v < 6.104e-5f) return s | (uint16_t)lrintf(v * 16777216.f); int e; const float m = frexpf(v, &e); int k = (int)lrintf(m * 2048.f) - 1024; e += 14; if (k > 1023) { k = 0; ++e; } return e > 30 ? s | 0x7bff : s | (uint16_t)(e << 10 | k); }
// A shape: +160 its lists of places in the picture (2C each: +18 the points, two halves each, +20 how many), +190 its corners, three to a triangle, +198 how many.
static int s_laid = 0;
static bool Readable(const void* p, size_t n) { MEMORY_BASIC_INFORMATION i; return p && VirtualQuery(p, &i, sizeof i) && i.State == MEM_COMMIT && !(i.Protect & (PAGE_NOACCESS | PAGE_GUARD)) && (const uint8_t*)p + n <= (const uint8_t*)i.BaseAddress + i.RegionSize; }
static void LayOut(UObj* m, const Lay& l) {
    uint8_t* list = m->At<uint8_t*>(0x160); if (m->At<int>(0x164) < 1 || !Readable(list, 0x2c)) return; uint16_t* uv = *(uint16_t**)(list + 0x18); const int n = *(int*)(list + 0x20); const uint16_t* ix = m->At<uint16_t*>(0x190); const int c = m->At<int>(0x198);
    if (n != l.points || c < 3 || c % 3 || c > 60000 || !Readable(uv, n * 4) || !Readable(ix, c * 2)) { Log("%s is not the shape that is known (%d points, %d corners)", l.mesh, n, c); return; } for (int i = 0; i < c; ++i) if (ix[i] >= n) return;
    std::vector<int> p(n); for (int i = 0; i < n; ++i) p[i] = l.whole ? l.first : i; auto root = [&](int a) { while (p[a] != a) a = p[a] = p[p[a]]; return a; };
    if (!l.whole) { for (int i = 0; i < c; i += 3) { p[root(ix[i])] = root(ix[i + 1]); p[root(ix[i + 1])] = root(ix[i + 2]); } std::unordered_map<uint32_t, int> at; for (int i = 0; i < n; ++i) { auto r = at.insert({*(uint32_t*)(uv + i * 2), i}); if (!r.second) p[root(i)] = root(r.first->second); } }
    std::map<int, std::vector<int>> pieces; for (int i = l.first; i <= l.last && i < n; ++i) pieces[root(i)].push_back(i); int k = 0; const float w[2] = {l.place[2] - l.place[0], l.place[3] - l.place[1]};
    for (auto& e : pieces) { float lo[2] = {1e9f, 1e9f}, hi[2] = {-1e9f, -1e9f}; for (int i : e.second) for (int j = 0; j < 2; ++j) { const float v = FromHalf(uv[i * 2 + j]); lo[j] = std::min(lo[j], v); hi[j] = std::max(hi[j], v); }
        float s = l.size; if (!l.whole) for (int j = 0; j < 2; ++j) if (hi[j] - lo[j] > 1e-5f) s = std::min(s, w[j] / (hi[j] - lo[j])); const float part[2] = {l.whole ? .5f : fmodf(k * .618f, 1.f), l.whole ? .5f : fmodf(k * .414f, 1.f)};
        for (int i : e.second) for (int j = 0; j < 2; ++j) { uint16_t& h = uv[i * 2 + j]; h = ToHalf(l.place[j] + (w[j] - (hi[j] - lo[j]) * s) * part[j] + (FromHalf(h) - lo[j]) * s); } ++k; }
    ++s_laid; Log("%s: %d pieces laid onto the right part of the picture", l.mesh, k); }
static void (__fastcall* o_MeshLoaded)(UObj*);
static void __fastcall Hk_MeshLoaded(UObj* m) {
    if (g_cfg.fixMaterials) { static std::unordered_map<std::string, int> names; if (names.empty()) { for (auto& p : kPart) names[Low(Last(p.mesh))] = 1; for (auto& l : kLay) names[Low(Last(l.mesh))] = 1; } if (names.count(Low(ObjName(m)))) { const std::string path = Path(m); for (auto& l : kLay) if (Same(path, l.mesh)) LayOut(m, l); static const Field q = FieldIn("StaticMesh", "Materials"); for (auto& p : kPart) if (q.ok() && Same(path, p.mesh)) if (UObj* t = Find(p.mat, "Shader", m)) { Arr& l = m->At<Arr>(q.off); for (int i = 0; i < l.n && i < 8; ++i) if (p.slot < 0 || p.slot == i) { UObj*& a = *(UObj**)(l.p + i * 12); if (!a) { a = t; ++s_parts; } } } } }
    o_MeshLoaded(m); }
static int s_actors = 0; static void (__fastcall* o_ActorLoaded)(UObj*);
static void __fastcall Hk_ActorLoaded(UObj* a) {
    if (g_cfg.fixMaterials) { static Field sm = {-1, 0, 0}, sk = {-1, 0, 0}; static int left = 200; if ((!sm.ok() || !sk.ok()) && left > 0) { --left; sm = FieldIn("Actor", "StaticMesh"); sk = FieldIn("Actor", "Skins"); if (sm.ok()) Log("Things are looked at while they are loaded: %x %x (%d)", sm.off, sk.off, left); } UObj* m = sm.ok() && sk.ok() ? a->At<UObj*>(sm.off) : nullptr; ++s_actors; if (m) { Arr& l = a->At<Arr>(sk.off); if (l.n > 0) for (auto& k : kSkin) if (k.slot < l.n) { UObj*& s = ((UObj**)l.p)[k.slot]; if (s && Same(ObjName(m), Last(k.mesh)) && Same(Path(m), k.mesh) && Same(Path(s), k.mat)) { s = nullptr; ++s_parts; } } } }
    o_ActorLoaded(a); }
void MaterialsTick() { const bool on = g_cfg.fixMaterials != 0; if (on == s_on && !s_new) return; s_on = on; InterlockedExchange(&s_new, 0); Pass(); s_parts = 0; }
void MaterialsEarly() { GameCodeHook(G(A::DeviceMaterial), (void*)&Hk_Dev, (void**)&o_Dev, "the drawing form of a material"); GameCodeHook(G(A::ShaderLoaded), (void*)&Hk_ShaderLoaded, (void**)&o_ShaderLoaded, "a material was loaded"); GameCodeHook(G(A::MeshLoaded), (void*)&Hk_MeshLoaded, (void**)&o_MeshLoaded, "a shape was loaded"); GameCodeHook(G(A::ActorLoaded), (void*)&Hk_ActorLoaded, (void**)&o_ActorLoaded, "a thing was loaded"); }
static void Like(UObj* m, UObj* t) {
    for (auto n : kSlots) { const Field q = FieldIn("Shader", n); if (q.ok()) m->At<UObj*>(q.off) = t->At<UObj*>(q.off); } for (auto n : kMasks) { const Field q = FieldIn("Shader", n); if (q.ok()) m->At<Mask>(q.off) = t->At<Mask>(q.off); }
    for (auto n : kNums) { const Field q = FieldIn("Shader", n); if (q.ok()) m->At<float>(q.off) = t->At<float>(q.off); } for (auto n : kColors) { const Field q = FieldIn("Shader", n); if (q.ok()) m->At<uint32_t>(q.off) = t->At<uint32_t>(q.off); } for (auto n : kBools) { const Field q = FieldIn("Shader", n); if (q.ok()) { uint32_t& v = m->At<uint32_t>(q.off); v = (v & ~q.mask) | (t->At<uint32_t>(q.off) & q.mask); } } }
// ---- tests
static FILE* s_f; static std::vector<std::string> s_a;
static void Note(FILE* f, UObj* m) { fprintf(f, "%s %s at %p\n", ObjName(ObjClass(m)).c_str(), Path(m).c_str(), m); if (!IsMat(m)) return; for (auto n : kSlots) { const Field q = FieldIn("Shader", n); if (q.ok()) if (UObj* t = m->At<UObj*>(q.off)) fprintf(f, "  %s %s %s\n", n, ObjName(ObjClass(t)).c_str(), Path(t).c_str()); }
    for (auto n : kMasks) { const Field q = FieldIn("Shader", n); if (q.ok()) { Mask& k = m->At<Mask>(q.off); fprintf(f, "  %s %s channel %d\n", n, k.m ? Path(k.m).c_str() : "-", k.ch); } } for (auto n : kNums) { const Field q = FieldIn("Shader", n); if (q.ok()) fprintf(f, "  %s %g", n, m->At<float>(q.off)); } for (auto n : kBytes) { const Field q = FieldIn("Shader", n); if (q.ok()) fprintf(f, "  %s %d", n, m->At<uint8_t>(q.off)); } for (auto n : kBools) { const Field q = FieldIn("Shader", n); if (q.ok()) fprintf(f, "  %s %d", n, (m->At<uint32_t>(q.off) & q.mask) != 0); } for (auto n : kColors) { const Field q = FieldIn("Shader", n); if (q.ok()) fprintf(f, "  %s %08x", n, m->At<uint32_t>(q.off)); } fprintf(f, "\n"); }
static void Do() {
    FILE* f = s_f; auto& a = s_a; if (a.empty()) return; const std::string c = a[0]; auto A = [&](size_t i) { return i < a.size() ? a[i] : std::string(); };
    if (c == "mat") { UObj* m = Find(A(1).c_str(), "Shader"); if (m) Note(f, m); else fprintf(f, "not here\n"); }
    else if (c == "matset") {      // matset <material> <slot> <picture, a number, or none> [channel]
        UObj* m = Find(A(1).c_str(), "Shader"); const Field q = FieldIn("Shader", A(2).c_str()); if (!m || !q.ok()) { fprintf(f, "not here\n"); return; } for (auto n : kSlots) if (A(2) == n) { UObj* t = A(3) == "none" ? nullptr : Find(A(3).c_str(), "Material"); if (A(3).find(':') != std::string::npos) t = Find(A(3).substr(A(3).find(':') + 1).c_str(), A(3).substr(0, A(3).find(':')).c_str()); m->At<UObj*>(q.off) = t; fprintf(f, "%s = %s\n", n, t ? Path(t).c_str() : "none"); }
        for (auto n : kMasks) if (A(2) == n) { UObj* t = A(3) == "none" ? nullptr : Find(A(3).c_str(), "Texture"); Mask& k = m->At<Mask>(q.off); k.m = t; if (a.size() > 4) k.ch = (uint8_t)atoi(A(4).c_str()); fprintf(f, "%s = %s %d\n", n, t ? Path(t).c_str() : "none", k.ch); }
        for (auto n : kNums) if (A(2) == n) m->At<float>(q.off) = (float)atof(A(3).c_str()); for (auto n : kBytes) if (A(2) == n) m->At<uint8_t>(q.off) = (uint8_t)atoi(A(3).c_str()); for (auto n : kColors) if (A(2) == n) m->At<uint32_t>(q.off) = strtoul(A(3).c_str(), nullptr, 16); for (auto n : kBools) if (A(2) == n) { uint32_t& v = m->At<uint32_t>(q.off); v = atoi(A(3).c_str()) ? v | q.mask : v & ~q.mask; } Again(m); }
    else if (c == "matfix") { const int on = atoi(A(1).c_str()); for (int i = 0; i < kFixes; ++i) if (a.size() < 3 || Low(kFix[i].mat).find(Low(A(2))) != std::string::npos) s_off[i] = !on; for (auto& d : s_done) Put(d, s_on && !s_off[d.fix]); for (auto& d : s_done) fprintf(f, "%s %s: %s\n", kFix[d.fix].mat, kFix[d.fix].slot, s_off[d.fix] ? "as the game has it" : "set right"); }
    else if (c == "matlike") {      // matlike <material> <other>: it looks like the other one
        int n = 0, k = 0; UObj **o = Objects(&n), *sh = ClassOf("Shader"); std::vector<UObj*> l; for (int i = 0; i < n; ++i) if (o[i] && ObjClass(o[i]) == sh && Same(Path(o[i]), A(1).c_str())) l.push_back(o[i]);
        for (UObj* m : l) { UObj* t = Find(A(2).c_str(), "Shader", m); if (!t) continue; ++k; fprintf(f, "%s in %s, like the one in %s\n", Path(m).c_str(), ObjName(Top(m)).c_str(), ObjName(Top(t)).c_str()); Like(m, t); Again(m); } if (!k) fprintf(f, "not here (%d)\n", (int)l.size()); }
    else if (c == "matagain") fprintf(f, "%d read again, %d waiting, %d things loaded\n", g_matAgain, (int)s_again.size(), s_actors);
    else if (c == "mesh") {      // mesh <mesh> [number material]: what it is made of
        UObj* m = Find(A(1).c_str(), "StaticMesh"); const Field q = FieldIn("StaticMesh", "Materials"); if (!m || !q.ok()) { fprintf(f, "not here (%p, %x)\n", m, q.off); return; } Arr& l = m->At<Arr>(q.off); fprintf(f, "%s at %p, list +%x size %d: %d at %p\n", Path(m).c_str(), m, q.off, q.size, l.n, l.p); for (int i = 0; i < l.n * 3 && i < 24; ++i) fprintf(f, " %08x", ((uint32_t*)l.p)[i]); fprintf(f, "\n");
        const Field in = FieldIn("StaticMesh", "Materials"); (void)in; if (a.size() > 3) { UObj* t = Find(A(3).c_str(), "Shader"); const int i = atoi(A(2).c_str()), st = a.size() > 4 ? atoi(A(4).c_str()) : 8; if (t && i < l.n) { *(UObj**)(l.p + i * st) = t; fprintf(f, "%d = %s\n", i, Path(t).c_str()); } } }
    else if (c == "skins") {      // skins <mesh>: the things with this mesh and the materials they bring along
        int n = 0, k = 0; UObj** o = Objects(&n); const Field sm = FieldIn("Actor", "StaticMesh"), sk = FieldIn("Actor", "Skins"), loc = FieldIn("Actor", "Location"); for (int i = 0; i < n; ++i) if (o[i] && IsA(o[i], "Actor") && o[i]->At<UObj*>(sm.off) && Same(Path(o[i]->At<UObj*>(sm.off)), A(1).c_str())) { Arr& l = o[i]->At<Arr>(sk.off); const float* p = &o[i]->At<float>(loc.off); fprintf(f, "%s at %.0f %.0f %.0f:", ObjName(o[i]).c_str(), p[0], p[1], p[2]); for (int j = 0; j < l.n; ++j) fprintf(f, " %s", ((UObj**)l.p)[j] ? Path(((UObj**)l.p)[j]).c_str() : "-"); fprintf(f, "\n"); if (++k > 40) break; } }
}
bool Wears(UObj* a, const char* mat) { static const Field sm = FieldIn("Actor", "StaticMesh"), sk = FieldIn("Actor", "Skins"), ms = FieldIn("StaticMesh", "Materials"); UObj* x = a->At<UObj*>(sm.off); Arr& l = a->At<Arr>(sk.off); for (int j = 0; j < l.n && j < 8; ++j) if (UObj* m = ((UObj**)l.p)[j]) if (Same(Path(m), mat)) return true; if (x) { Arr& q = x->At<Arr>(ms.off); for (int j = 0; j < q.n && j < 8; ++j) if (j >= l.n || !((UObj**)l.p)[j]) if (UObj* m = *(UObj**)(q.p + j * 12)) if (Same(Path(m), mat)) return true; } return false; }
bool MatCommand(FILE* f, const std::vector<std::string>& a) { if (a.empty() || (a[0] != "mat" && a[0] != "matset" && a[0] != "matlike" && a[0] != "matfix" && a[0] != "matagain" && a[0] != "mesh" && a[0] != "skins")) return false; extern void EngineCall(void (*)()); s_f = f; s_a = a; EngineCall(Do); return true; }
