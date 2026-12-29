// What is being drawn, by its name in the game's files: beams of light, dust, steam, glows. The engine's drawing functions are
// followed as far as is needed to know the mesh or the emitter; the switches decide in gfx.cpp.
#include "engine.h"
#include "gfx.h"
#include <unordered_map>
#include <map>
#include <array>
#include <algorithm>
#include <math.h>
UObj *g_emitter = nullptr, *g_mesh = nullptr; static UObj* s_part = nullptr; static void* s_section = nullptr;
bool IsObj(uint32_t p) { uint32_t c = 0, cc = 0, i = 0; int n = 0; UObj** o = Objects(&n); return p > 0x10000 && !(p & 3) && ReadMem(p + 4, &i, 4) && (int)i > 0 && (int)i < n && o && (uint32_t)(uintptr_t)o[i] == p && ReadMem(p + 0x30, &c, 4) && c && ReadMem(c + 4, &cc, 4); }
void DrawnBy(FILE* f) {      // for the capture
    if (g_emitter) fprintf(f, " emitter %s %s", ObjName(ObjClass(g_emitter)).c_str(), ObjName(g_emitter).c_str());
    if (s_section) { UObj* m = (UObj*)((uint8_t*)s_section - 0x6c); if (IsObj((uint32_t)(uintptr_t)m)) fprintf(f, " mesh %s", ObjName(m).c_str()); }
    if (0) for (int k = 0; k < 40; ++k) { uint32_t v = 0; if (ReadMem((uint32_t)(uintptr_t)s_section + k * 4, &v, 4) && IsObj(v)) fprintf(f, " [%x] %s %s", k * 4, ObjName(ObjClass((UObj*)(uintptr_t)v)).c_str(), ObjName((UObj*)(uintptr_t)v).c_str()); } }
static int (__fastcall* o_Emit)(UObj*, void*, int, int*, int, void*, int, int);
static int __fastcall Hk_Emit(UObj* e, void* x, int a, int* b, int c, void* d, int g, int h) { extern bool EmitterShown(UObj*); UObj* who = e->At<UObj*>(0x28); { static const Field ow = FieldIn("ParticleEmitter", "Owner"); UObj* a = who && ow.ok() ? who->At<UObj*>(ow.off) : nullptr; if (a) who = a; } if (who && !EmitterShown(who)) return 0; UObj *was = g_emitter, *w2 = s_part; g_emitter = who; s_part = e; const int r = o_Emit(e, x, a, b, c, d, g, h); g_emitter = was; s_part = w2; return r; }
// Each cloud of smoke, steam or splashes is lit by the few lamps that reach the middle of it, up to four. When it drifts out of a lamp's reach, or another lamp is nearer, the whole cloud became dark or bright from one picture to the
// next: in the arrival at Pauper's Drop the lit steam in front of the station's railings was gone at once. Here a lamp that is dropped fades within .7 seconds and a new one comes up in .6, or in .1 when the cloud is well inside its reach, as with a flash. The flash of a shot or an explosion (lit for less than .4 seconds) goes at once, as it should.
struct Lamp { float v[20], on, spot, w; bool now; double born; float up; }; struct Lit { std::vector<Lamp> l; double t = 0; LONG frame = 0; float at[3] = {}; }; int g_lampFades = 0;
bool LampsNow(float* q) {      // 4 lamps of 20 numbers (place, 1, color, 1 / reach, turn), 4 times on, 4 times: a spot. Gives back whether anything is different from what the game wrote
    if (!s_part || !g_emitter) return false; static std::unordered_map<UObj*, Lit> all; extern volatile LONG g_frameNo; static double tick = 0; LARGE_INTEGER n; if (!tick) { QueryPerformanceFrequency(&n); tick = 1. / n.QuadPart; } QueryPerformanceCounter(&n); const double t = n.QuadPart * tick; static const Field loc = FieldIn("Actor", "Location"); const float* p = &g_emitter->At<float>(loc.off);
    if (all.size() > 600) for (auto i = all.begin(); i != all.end();) if (t - i->second.t > 3) i = all.erase(i); else ++i; Lit& s = all[s_part]; auto Far = [](const float* a, const float* b, float d) { const float x = a[0] - b[0], y = a[1] - b[1], z = a[2] - b[2]; return x * x + y * y + z * z > d * d; };
    const bool fresh = s.l.empty() || t - s.t > .3 || Far(p, s.at, 200); const float step = s.frame == g_frameNo ? 0 : (float)std::min(.1, t - s.t); s.t = t; s.frame = g_frameNo; memcpy(s.at, p, 12); if (fresh) s.l.clear(); for (auto& l : s.l) l.now = false;
    for (int i = 0; i < 4; ++i) { if (!(q[80 + i] > .5f)) continue; const float* v = q + i * 20; Lamp* m = nullptr; for (auto& l : s.l) if (!l.now && fabsf(l.v[7] - v[7]) < 1e-3f * v[7] && !Far(l.v, v, 60)) { m = &l; break; } if (!m) { s.l.push_back({}); m = &s.l.back(); m->w = fresh ? 1.f : .15f; m->born = fresh ? t - 1 : t; m->up = v[7] > 0 && Far(v, p, .5f / v[7]) ? .6f : .1f; } else m->w = std::min(1.f, m->w + step / m->up); memcpy(m->v, v, 80); m->on = q[80 + i]; m->spot = q[84 + i]; m->now = true; }
    bool plain = true; for (size_t i = 0; i < s.l.size();) { Lamp& l = s.l[i]; if (!l.now) { l.w -= step / .7f; if (l.w <= 0 || t - l.born < .4) { s.l.erase(s.l.begin() + i); continue; } } plain &= l.now && l.w >= 1; ++i; } if (plain) return false; ++g_lampFades;
    int k = 0; for (int round = 0; round < 2; ++round) for (auto& l : s.l) if (l.now == !round && k < 4) { memcpy(q + k * 20, l.v, 80); const float w = l.w * l.w * (3 - 2 * l.w); for (int j = 4; j < 7; ++j) q[k * 20 + j] *= w; q[80 + k] = l.on; q[84 + k] = l.spot; ++k; } for (; k < 4; ++k) q[80 + k] = 0; return true; }
static void (__fastcall* o_Section)(void*, void*, uint32_t, uint32_t, int*);
static void __fastcall Hk_Section(void* s, void* x, uint32_t a, uint32_t b, int* c) { void* was = s_section; s_section = s; o_Section(s, x, a, b, c); s_section = was; }
static std::string Low(std::string s) { for (char& c : s) c = (char)tolower(c); return s; }
static bool Has(const std::string& s, std::initializer_list<const char*> w) { for (auto* x : w) if (s.find(x) != std::string::npos) return true; return false; }
enum { E_NONE, E_AIR, E_SCREEN };
int g_seenEm[3]; static std::map<UObj*, int> s_drawn; void DrawnEmitters(FILE* f) { auto m = s_drawn; s_drawn.clear(); if (f) for (auto& i : m) fprintf(f, " %s %d", ObjName(i.first).c_str(), i.second); }
static int EmitterKind(UObj* e) {      // by the name of its class, and by whether it is on the screen and not in the world
    static std::unordered_map<UObj*, int> m; UObj* cl = ObjClass(e); auto i = m.find(cl); if (i != m.end()) return i->second; const std::string n = Low(ObjName(cl)); int k = E_NONE;
    if (Has(n, {"dusthang", "dust_hang", "mistlow", "ground_mist", "hanging", "fogbank", "ice_fog", "haze", "brine", "tempsmoke"})) k = E_AIR;
    else { const Field sub = FieldIn("Emitter", "Emitters"), cs = FieldIn("ParticleEmitter", "CoordinateSystem"); if (sub.ok() && cs.ok()) { uint32_t a = e->At<uint32_t>(sub.off), p = 0; const int c = e->At<int>(sub.off + 4); for (int j = 0; j < c && j < 12; ++j) if (ReadMem(a + j * 4, &p, 4) && IsObj(p) && ((UObj*)(uintptr_t)p)->At<uint8_t>(cs.off) == 3) k = E_SCREEN; } }
    return m[cl] = k; }
bool EmitterShown(UObj* e) { if (g_cfg.atmosphere && g_cfg.screenBlood && !g_cfg.dbgRemote) return true; const int k = EmitterKind(e); ++g_seenEm[k]; if (g_cfg.dbgRemote) ++s_drawn[ObjClass(e)]; return !((k == E_AIR && !g_cfg.atmosphere) || (k == E_SCREEN && !g_cfg.screenBlood)); }
// The mesh that is seen through and drawn now: 1 a lamp's beam, 2 rays that come down through the sea, 3 a layer of mist, 0 anything else
int BeamKind() {
    if (!s_section) return 0; UObj* m = (UObj*)((uint8_t*)s_section - 0x6c); static std::unordered_map<UObj*, int> k; auto i = k.find(m); if (i != k.end()) return i->second; if (!IsObj((uint32_t)(uintptr_t)m)) return 0; if (k.size() > 5000) k.clear();
    const std::string n = Low(ObjName(m)); return k[m] = Has(n, {"lightshaft_underwater", "underwater_light", "lightbeam_underwater"}) ? 2 : Has(n, {"groundfog"}) ? 3 : Has(n, {"lightshaft", "light_beam", "lightbeam", "spotlight_beam", "cam_beam", "lightcone", "light_finecone", "lightfx_whole"}) ? 1 : 0; }
// Fog belongs to a place (the engine's zones). Fog of the place the view is in is fog in a room; the fog of other places is what lies outside, in the sea beyond the windows.
static float s_fogAt[2] = {-1, -1}; static bool s_sea = false;
void EffectsTick() { extern UObj* Player(); UObj* p = Player(); const Field r = FieldIn("Actor", "Region"); UObj* v = p ? p->At<UObj*>(FieldIn("PlayerController", "ViewTarget").off) : nullptr; if (!v) v = p; UObj* z = v && r.ok() ? v->At<UObj*>(r.off) : nullptr; s_fogAt[0] = s_fogAt[1] = -1; s_sea = false; if (!z) return; static const Field fo = FieldIn("ZoneInfo", "bDistanceFog"), fs = FieldIn("ZoneInfo", "DistanceFogStart"), fe = FieldIn("ZoneInfo", "DistanceFogEnd"); if (fo.ok() && fs.ok() && fe.ok() && (z->At<uint32_t>(fo.off) & fo.mask)) { s_fogAt[0] = z->At<float>(fs.off); s_fogAt[1] = z->At<float>(fe.off); } }
static std::map<std::array<float, 6>, int> s_fogs; void FogList(FILE* f) { fprintf(f, "%zu fogs\n", s_fogs.size()); for (auto& k : s_fogs) fprintf(f, "  drawn: start %g reach %g most %g; the place: %g to %g; %s, %d draws\n", k.first[0] ? -k.first[1] / k.first[0] : 0, k.first[0] ? 1 / k.first[0] : 0, k.first[5], k.first[2], k.first[3], k.first[4] ? "inside" : "sea", k.second); s_fogs.clear(); }
static bool Inside(const float* t) { if (s_fogAt[1] <= s_fogAt[0] || t[0] == 0) return false; const float start = -t[1] / t[0], reach = fabsf(1.f / t[0]), want = (s_fogAt[1] - s_fogAt[0]) / 4.60517f; return fabsf(start - s_fogAt[0]) < 2.f + fabsf(s_fogAt[0]) * .02f && fabsf(reach - want) < 2.f + want * .05f; }      // the fog is e^-x with 1% left at its end
bool FogIsIndoor(const float* t) { const bool in = Inside(t); if (g_cfg.dbgRemote && s_fogs.size() < 200 && t[0] != 0) ++s_fogs[{t[0], t[1], s_fogAt[0], s_fogAt[1], in ? 1.f : 0.f, t[2]}]; return in; }
// Text: letters come from small pictures up to those pictures' own size and from their outlines above it. Measured here, to be sure that no letter is ever stretched.
float g_glyphMost = 0; int g_glyphs = 0; float g_glyphScale = 0;
static void* o_Glyph; extern "C" void __cdecl GlyphNote(const float* m, int size) { const float s = sqrtf(m[0] * m[0] + m[3] * m[3]) * 1536.f / std::max(1, size) / 20.f * g_glyphScale; g_glyphMost = std::max(g_glyphMost, s); ++g_glyphs; }
__attribute__((naked)) static void Hk_Glyph() { __asm__("pushl %%ecx\n pushl %%edx\n pushl 16(%%esp)\n pushl %%ecx\n call _GlyphNote\n addl $8, %%esp\n popl %%edx\n popl %%ecx\n jmp *%0" : : "m"(o_Glyph)); }      // the caller cleans up here
void NameList(FILE* f) {      // the names of what a level has: its emitters by class (s: on the screen), its meshes that are seen through
    int n = 0; UObj** o = Objects(&n); std::map<std::string, int> em, me; const Field sub = FieldIn("Emitter", "Emitters"), cs = FieldIn("ParticleEmitter", "CoordinateSystem"), tx = FieldIn("ParticleEmitter", "Texture");
    for (int i = 0; i < n; ++i) { UObj* x = o[i]; if (!x) continue;
        if (IsA(x, "Emitter")) { std::string k = ObjName(ObjClass(x)); if (sub.ok()) { uint32_t a = x->At<uint32_t>(sub.off); const int c = x->At<int>(sub.off + 4); for (int j = 0; j < c && j < 12; ++j) { uint32_t p = 0; if (!ReadMem(a + j * 4, &p, 4) || !IsObj(p)) continue; UObj* q = (UObj*)(uintptr_t)p; if (cs.ok() && q->At<uint8_t>(cs.off) == 3) k += " SCREEN"; if (tx.ok()) if (UObj* t = q->At<UObj*>(tx.off)) k += " " + ObjName(t); } } ++em[k]; }
        else if (ObjName(ObjClass(x)) == "StaticMesh") ++me[ObjName(x)]; }
    fprintf(f, "emitters:"); for (auto& e : em) fprintf(f, " | %s", e.first.c_str()); fprintf(f, "\nmeshes:"); for (auto& e : me) fprintf(f, " %s", e.first.c_str()); fprintf(f, "\n"); }
void EffectsEarly() { GameCodeHook(G(A::Emit), (void*)&Hk_Emit, (void**)&o_Emit, "the emitters"); GameCodeHook(G(A::MeshSection), (void*)&Hk_Section, (void**)&o_Section, "the meshes that are seen through"); }
