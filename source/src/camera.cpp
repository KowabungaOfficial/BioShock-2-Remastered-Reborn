// The camera and the hands: what moves the view besides the player, each with its own switch
#include "engine.h"
#include <unordered_map>
#include <set>
#include <math.h>
#include <algorithm>
bool SceneTakesControl() { UObj* v = Viewport(); return v && v->At<int>(0x18c) != 0; }      // the scripts' "enter cinematic mode"
UObj* Player() { UObj* v = Viewport(); return v ? v->At<UObj*>(0x48) : nullptr; }           // the player's controller
enum { FX_BOB = 1, FX_KICK, FX_SHAKE };
static int KindOf(UObj* settings) {      // a camera animation's kind, by the class and the name of the animation
    static std::unordered_map<UObj*, int> s; auto i = s.find(ObjClass(settings)); if (i != s.end()) return i->second;
    const std::string cls = ObjName(ObjClass(settings)); static Field an = FieldIn("CameraAnimationSettings", "AnimationName"); std::string a = an.ok() ? NameOf(settings->At<uint32_t>(an.off), settings->At<uint32_t>(an.off + 4)) : ""; std::string l; for (char c : cls + " " + a) l += (char)tolower(c);
    int k = FX_SHAKE; if (IsA(settings, "HeadbobAnimSettings") || l.find("bob") != std::string::npos) k = FX_BOB; else for (const char* w : {"fire", "shoot", "recoil", "kick", "attack", "melee", "swing", "hit", "damage", "pain", "gun", "pistol", "wrench", "reload", "plasmid"}) if (l.find(w) != std::string::npos) k = FX_KICK;
    if (g_cfg.dbgLog) Log("Camera animation %s (%s): %s", cls.c_str(), a.c_str(), k == FX_BOB ? "head bob" : k == FX_KICK ? "recoil and hits" : "shake"); return s[ObjClass(settings)] = k; }
static bool Off(int k) { return k == FX_BOB ? !g_cfg.headBob : k == FX_KICK ? !g_cfg.viewKick : !g_cfg.camShake; }
static void (__fastcall* o_CamAnims)(UObj*, void*, float);
void KickBefore(UObj*); void KickAfter(UObj*, float);
static void __fastcall Hk_CamAnims(UObj* pc, void* e, float dt) { KickBefore(pc);
    static const Field f = FieldIn("PlayerController", "CameraAnimationEffects"), k = FieldIn("PlayerController", "CameraSkeletonInstance"), sh = FieldIn("PlayerController", "MaxShakeRoll"); if (!f.ok() || !k.ok()) { o_CamAnims(pc, e, dt); KickAfter(pc, dt); return; }
    uint8_t* fx = pc->At<uint8_t*>(f.off); const int n = pc->At<int>(f.off + 4); UObj* an = pc->At<UObj*>(k.off);
    if (fx && an && n > 0 && n < 64) for (int i = 0; i < n; ++i) { UObj* s = *(UObj**)(fx + i * 0x34 + 0x28); const int h = *(int*)(fx + i * 0x34 + 0x2c); if (s && Off(KindOf(s))) ((void (__thiscall*)(UObj*, int, float))an->vt[0x7c / 4])(an, h, 0.f); }
    if (!g_cfg.camShake && sh.ok()) for (int o = sh.off; o < sh.off + 0x3c; o += 4) pc->At<uint32_t>(o) = 0;      // the shake the scripts ask for: how far, how fast, how long
    o_CamAnims(pc, e, dt); KickAfter(pc, dt); }
// The hands' own movement: with the steps it is an animation on the hands' third channel, while they rest the one on the first, which breathes and
// sways. Off means still: the first stands (and goes on when the switch comes back), the third weighs nothing.
static bool Resting(UObj* h) {
    uint8_t* fr = h->At<uint8_t*>(0x10); UObj* st = fr ? *(UObj**)(fr + 0x50) : nullptr; if (!st) return false; const std::string n = ObjName(st);
    return n == "WeaponIdling" || n == "WeaponZoomedIdling" || n == "AbilityIdling" || n == "AbilityGenericIdling"; }
static void Hands(UObj* h) {
    static bool still = false; if (g_cfg.weaponSway && !still) return; static const Field fs = FieldIn("Actor", "m_skeletonInstance"), fc = FieldIn("Actor", "m_animationChannelAdapter"); if (!fs.ok() || !fc.ok()) return; UObj *ch = h->At<UObj*>(fc.off), *an = h->At<UObj*>(fs.off); if (!an || !ch) return;
    const auto On = [&](int c) { return ((int (__thiscall*)(UObj*, int))ch->vt[0x14 / 4])(ch, c); }; const auto Rate = [&](int a, float r) { ((void (__thiscall*)(UObj*, int, float))an->vt[0x74 / 4])(an, a, r); };
    if (Resting(h)) { const int a = On(0); if (a && a != -1) Rate(a, g_cfg.weaponSway ? 1.f : 0.f); if (g_cfg.weaponSway) still = false; else still = true; } else if (g_cfg.weaponSway) still = false;
    if (g_cfg.weaponSway) return; const int hd = On(2); if (hd && hd != -1) ((void (__thiscall*)(UObj*, int, float))an->vt[0x7c / 4])(an, hd, 0.f); }
static void (__fastcall* o_Event)(UObj*, void*, UObj*, void*, void*);
void InputPlayerTick(UObj* pc, float dt);
static void __fastcall Hk_Event(UObj* self, void* e, UObj* fn, void* parms, void* res) {
    if (!fn) { o_Event(self, e, fn, parms, res); return; } const uint32_t id = fn->At<uint32_t>(0x28); static std::vector<uint8_t> known; if (id >= known.size()) known.resize(id + 4096);
    if (!known[id]) known[id] = NameOf(id, 0) == "UpdateHandValues" ? 2 : 1;
    if (known[id] == 2) { o_Event(self, e, fn, parms, res); Hands(self); return; }
    o_Event(self, e, fn, parms, res); }
UObj* FindFn(UObj* o, const char* name) { for (UObj* c = ObjClass(o); c; c = SuperOf(c)) for (UObj* p = c->At<UObj*>(0x5c); p; p = p->At<UObj*>(0x44)) if (ObjName(p) == name && ObjName(ObjClass(p)) == "Function") return p; return nullptr; }
bool CallScript(UObj* o, const char* name, void* parms) { UObj* f = o ? FindFn(o, name) : nullptr; if (!f) return false; ((void (__thiscall*)(UObj*, UObj*, void*, void*))o->vt[3])(o, f, parms, nullptr); return true; }
// The camera's animations (steps, swings, blows, shakes) are moved on 30 times a second, whatever the frame rate: at 144 pictures a second the
// view stands still in four and jumps in the next. With one step a picture, as long as that picture took, they are as smooth as the rest.
static int (__fastcall* o_PcTick)(UObj*, void*, float, int);
static int __fastcall Hk_PcTick(UObj* pc, void* e, float dt, int kind) {
    static uint8_t* ask = G<uint8_t*>(A::CamStep + 6); static float* step = G<float*>(A::CamStep); static const Field c = FieldIn("PlayerController", "CameraAnimStepTimeCounter"); static int ok = -1;
    if (ok < 0) { DWORD o; ok = c.ok() && ask[0] == 0x74 && *(uint32_t*)step == 0x3d088889 && VirtualProtect(step, 8, PAGE_EXECUTE_READWRITE, &o); if (!ok) Log("The camera's steps: not where they were"); }      // the length of a step stands in the code, and after it whether to ask the level for another
    if (ok) { if (g_cfg.smoothAnims && dt > 0) { *step = std::min(dt, .067f); if (*ask != 0xeb) *ask = 0xeb; pc->At<float>(c.off) = 0; } else if (*ask != 0x74) { *step = 1.f / 30; *ask = 0x74; } }
    return o_PcTick(pc, e, dt, kind); }
void CameraEarly() {
    GameCodeHook(G(A::PcTick), (void*)&Hk_PcTick, (void**)&o_PcTick, "the player's turn"); GameCodeHook(G(A::CamAnims), (void*)&Hk_CamAnims, (void**)&o_CamAnims, "the camera's animations"); GameCodeHook(G(A::Event), (void*)&Hk_Event, (void**)&o_Event, "script events"); }

// The hands' extra idle animations (slapping the wrench, turning the launcher over): only the plain one is left when they are off
void IdleTick() {      // a few thousand objects at a time, so that no picture has to wait
    static bool was = true; static int at = 0; static DWORD next = 0; static std::unordered_map<UObj*, std::vector<float>> kept; if (g_cfg.idleZoom && was && !at) return; if (was != (bool)g_cfg.idleZoom) { was = g_cfg.idleZoom; at = 0; next = 0; }
    if (!at && GetTickCount() < next) return; static Field w = {-1, 0, 0}; static UObj* cls = nullptr; if (!w.ok()) w = FieldIn("Weapon", "IdlingHandsAnimWeight"); if (!cls) cls = ClassOf("Weapon"); if (!w.ok() || !cls) return; int n = 0; UObj** o = Objects(&n); const int to = std::min(n, at + 4000);
    for (int i = at; i < to; ++i) { if (!o[i]) continue; UObj* c = ObjClass(o[i]); while (c && c != cls) c = SuperOf(c); if (!c) continue; const uint32_t a = o[i]->At<uint32_t>(w.off); const int k = o[i]->At<int>(w.off + 4); if (!a || k < 2 || k > 16) continue;
        float* v = (float*)(uintptr_t)a; auto& q = kept[o[i]]; if ((int)q.size() != k) q.assign(v, v + k); for (int j = 1; j < k; ++j) v[j] = g_cfg.idleZoom ? q[j] : 0.f; }
    at = to >= n ? 0 : to; if (!at) { next = GetTickCount() + 2000; if (g_cfg.idleZoom) kept.clear(); } }
