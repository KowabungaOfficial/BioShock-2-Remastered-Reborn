// What the Remaster shows worse than the game of 2010, or not at all, put right while it runs: no file of the game is changed. What is wrong is known from players' lists; why, and what helps, was found in the game's own scripts and code. Nothing of another mod is used.
#include "engine.h"
#include <math.h>
#include <string.h>
#include <algorithm>
#include <string>
#include <unordered_map>
#include <vector>
// ------------------------------------------------------------------ recoil
// With each shot and each blow a weapon asks for a short movement of the view, by the name of an animation. None of these animations came along into the Remaster's files (rivet gun, machine gun,
// shotgun, launcher, spear gun, laser, hack tool, and the blows with all of them), so nothing moved. When the game does not find one, the view gets a kick made here: up at once, and back in a fifth of a second.
struct Kick { float pitch, yaw, roll, rise; float t; }; static std::vector<Kick> s_kicks; int g_kicks = 0;
static float Chance() { static uint32_t s = 0x9e3779b9; s ^= s << 13; s ^= s >> 17; s ^= s << 5; return (s & 0xffff) / 32767.5f - 1; }      // -1 to 1
static bool KickFor(const std::string& n, Kick* k) {      // in degrees; rise: how long it goes up, in seconds
    auto Is = [&](const char* w) { return n.find(w) != std::string::npos; }; float side = Is("_L_") || Is("UL_") || Is("DL_") ? -1.f : Is("_R_") || Is("UR_") || Is("DR_") ? 1.f : 0.f;
    if (Is("Melee") || Is("WrenchSwing")) { *k = {-1.1f, .9f + .3f * Chance(), 1.3f, .075f, 0}; return true; }
    if (Is("Drill_Fire")) { *k = {.35f * Chance(), .3f * Chance(), .4f * Chance(), .03f, 0}; return true; }
    if (Is("MachineGun_Fire")) { *k = {Is("DR_") || Is("DL_") ? .22f : Is("UR_") || Is("UL_") ? .55f : .4f, side * .28f + .06f * Chance(), side * .2f, .032f, 0}; return true; }
    if (Is("MGKick")) { *k = {.28f, .1f * Chance(), .1f * Chance(), .032f, 0}; return true; }
    if (Is("Shotgun")) { *k = {2.5f, .35f * Chance(), .7f * Chance(), .055f, 0}; return true; }
    if (Is("Grenade")) { *k = {2.1f, .3f * Chance(), .9f * Chance(), .065f, 0}; return true; }
    if (Is("Speargun")) { *k = {1.7f, .25f * Chance(), .5f * Chance(), .06f, 0}; return true; }
    if (Is("Xbow")) { *k = {1.2f, .2f * Chance(), .3f * Chance(), .055f, 0}; return true; }
    if (Is("HackTool")) { *k = {.6f, .1f * Chance(), .2f * Chance(), .05f, 0}; return true; }
    if (Is("Pistol") || Is("RivetGun")) { *k = {1.15f, .22f * Chance(), .35f * Chance(), .045f, 0}; return true; }
    if (Is("Kick")) { *k = {1.f, .2f * Chance(), .2f * Chance(), .05f, 0}; return true; } return false; }
static void (__fastcall* o_AddCam)(UObj*, void*, UObj*, UObj*, UObj*, UObj*, float, float, float, int);
static void __fastcall Hk_AddCam(UObj* pc, void* e, UObj* fx, UObj* src, UObj* spec, UObj* set, float dur, float in, float out, int how) {
    static const Field f = FieldIn("PlayerController", "CameraAnimationEffects"), al = FieldIn("ShockPlayerController", "KickbackAlpha"), sk = FieldIn("PlayerController", "CameraSkeletonInstance"); const int n = f.ok() ? pc->At<int>(f.off + 4) : 0; o_AddCam(pc, e, fx, src, spec, set, dur, in, out, how);
    if (!set || !f.ok() || !sk.ok() || !pc->At<UObj*>(sk.off)) return; bool there = false; UObj* def = set->At<UObj*>(0x548); const uint8_t* a = pc->At<uint8_t*>(f.off); const int m = pc->At<int>(f.off + 4); for (int i = 0; a && i < m && i < 64; ++i) { UObj* s = *(UObj**)(a + i * 0x34 + 0x28); if (s && (s == def || ObjClass(s) == set)) there = true; }
    const std::string name = ObjName(set); Kick k; const bool mine = !there && KickFor(name, &k); if (g_cfg.dbgLog) Log("View: %s, %d animations before, %d after%s", name.c_str(), n, m, there ? "" : mine ? ": not in the game's files, a kick instead" : ": not in the game's files"); if (!mine) return;
    float w = g_cfg.recoil; if (al.ok() && name.find("Melee") == std::string::npos) { const float v = pc->At<float>(al.off); if (v >= 0 && v <= 1) w *= .35f + .65f * v; } k.pitch *= w; k.yaw *= w; k.roll *= w; s_kicks.push_back(k); if (s_kicks.size() > 8) s_kicks.erase(s_kicks.begin()); ++g_kicks; }
void KickBefore(UObj* pc);
static int s_added[3] = {}, s_left[3] = {}; static UObj* s_on = nullptr;
void KickBefore(UObj* pc) {      // what was added in the last picture goes, if nobody has written there since
    static const Field r = FieldIn("PlayerController", "CameraAnimationOffsetRotation"); if (!r.ok() || s_on != pc) { s_on = pc; memset(s_added, 0, sizeof s_added); return; } int* v = &pc->At<int>(r.off); if (s_added[0] || s_added[1] || s_added[2]) if (!memcmp(v, s_left, 12)) for (int i = 0; i < 3; ++i) v[i] -= s_added[i]; memset(s_added, 0, sizeof s_added); }
void KickAfter(UObj* pc, float dt) {
    static const Field r = FieldIn("PlayerController", "CameraAnimationOffsetRotation"); if (!r.ok() || s_kicks.empty()) return; float p = 0, y = 0, o = 0; for (auto& k : s_kicks) { k.t += std::min(std::max(dt, 0.f), .1f); const float x = k.t / k.rise, w = x * expf(1 - x); p += k.pitch * w; y += k.yaw * w; o += k.roll * w; }
    s_kicks.erase(std::remove_if(s_kicks.begin(), s_kicks.end(), [](const Kick& k) { return k.t > k.rise * 9; }), s_kicks.end()); if (!g_cfg.viewKick) return; const float one = 65536 / 360.f; s_added[0] = (int)(p * one); s_added[1] = (int)(y * one); s_added[2] = (int)(o * one); int* v = &pc->At<int>(r.off); for (int i = 0; i < 3; ++i) { v[i] += s_added[i]; s_left[i] = v[i]; } }
// ------------------------------------------------------------------ spears
// "Can be used to pin enemies to walls", says the game of its spears. When a spear hits, the game looks whether the hit has killed, and only then has the body wait for a wall to hang on. But in the
// Remaster the damage is worked out a moment later: at that point everybody is still alive, and nobody ever hangs. So the same question is asked again as soon as the hit has killed, without a second blow.
struct Spear { UObj *s, *who; float at[3], n[3], v[3]; int a[6]; DWORD t; }; static std::vector<Spear> s_spears; static bool s_again = false; int g_spears = 0;
static void (__fastcall* o_SpearHit)(UObj*, void*, UObj*, float*, float*, int, int, int, int, int, int); static void (__fastcall* o_Blow)(UObj*, void*, UObj*, float*, float*, int, int, int, int, int, int); static void (__fastcall* o_SpearTouch)(UObj*, void*, void*, void*);
static bool Lives(UObj* p) { return ((int (__thiscall*)(UObj*))p->vt[0x138 / 4])(p) != 0; }
static void __fastcall Hk_Blow(UObj* s, void* e, UObj* who, float* at, float* n, int a, int b, int c, int d, int g, int h) { if (!s_again) o_Blow(s, e, who, at, n, a, b, c, d, g, h); }
static void __fastcall Hk_SpearHit(UObj* s, void* e, UObj* who, float* at, float* n, int a, int b, int c, int d, int g, int h) {
    static const Field vel = FieldIn("Actor", "Velocity"); Spear q = {s, who, {at[0], at[1], at[2]}, {n[0], n[1], n[2]}, {}, {a, b, c, d, g, h}, GetTickCount()}; const bool one = g_cfg.spearPins && !s_again && vel.ok() && who && IsA(who, "Pawn") && Lives(who); if (one) memcpy(q.v, &s->At<float>(vel.off), 12);
    o_SpearHit(s, e, who, at, n, a, b, c, d, g, h); if (one && Lives(who) && !s->At<void*>(A::SpearWaits)) { s_spears.push_back(q); if (s_spears.size() > 16) s_spears.erase(s_spears.begin()); }
    if (g_cfg.dbgLog && who) Log("Spear: %s hits %s%s, %s, %s", ObjName(s).c_str(), ObjName(who).c_str(), s_again ? " (asked again)" : "", IsA(who, "Pawn") ? Lives(who) ? "alive" : "dead" : "a thing", s->At<void*>(A::SpearWaits) ? "waits for a wall" : "no pin"); }
static void __fastcall Hk_SpearTouch(UObj* l, void* e, void* a, void* b) { UObj* s = l->At<UObj*>(0x40); UObj* was = s ? s->At<UObj*>(A::SpearHas) : nullptr; o_SpearTouch(l, e, a, b); UObj* t = s ? s->At<UObj*>(A::SpearHas) : nullptr; if (t && t != was) { ++g_spears; if (g_cfg.dbgLog) Log("Spear: %s hangs", ObjName(t).c_str()); } }
static bool Known(UObj* o, const char* cls) { int n = 0; UObj** l = Objects(&n); const int i = o->At<int>(4); return i >= 0 && i < n && l[i] == o && IsA(o, cls); }      // is it still there?
void SpearTick() {
    static UObj* lv = nullptr; extern UObj* LevelInfoNow(); UObj* now = LevelInfoNow(); if (now != lv) { lv = now; s_spears.clear(); } static const Field vel = FieldIn("Actor", "Velocity"), del = FieldIn("Actor", "bDeleteMe"); const DWORD t = GetTickCount();
    for (size_t i = 0; i < s_spears.size();) { Spear q = s_spears[i]; const bool ok = del.ok() && t - q.t < 600 && Known(q.s, "SpeargunProjectile") && Known(q.who, "Pawn") && !(q.s->At<uint32_t>(del.off) & del.mask) && !(q.who->At<uint32_t>(del.off) & del.mask); if (ok && Lives(q.who)) { ++i; continue; }
        s_spears.erase(s_spears.begin() + i); if (!ok || q.s->At<void*>(A::SpearWaits)) continue; float* v = &q.s->At<float>(vel.off); memcpy(v, q.v, 12); s_again = true; Hk_SpearHit(q.s, nullptr, q.who, q.at, q.n, q.a[0], q.a[1], q.a[2], q.a[3], q.a[4], q.a[5]); s_again = false; } }
static void SpearEarly() { GameCodeHook(G(A::SpearHit), (void*)&Hk_SpearHit, (void**)&o_SpearHit, "a spear that hits"); GameCodeHook(G(A::Blow), (void*)&Hk_Blow, (void**)&o_Blow, "the blow of a projectile"); GameCodeHook(G(A::SpearTouch), (void*)&Hk_SpearTouch, (void**)&o_SpearTouch, "a speared body that touches a wall"); }
// ------------------------------------------------------------------ wrong names
// An audio diary of Dionysus Park carries the title of another one from Ryan Amusements, and a gene tonic calls itself a plasmid. Only these exact English texts are changed, in memory.
void NamesTick() {
    static UObj* lv = nullptr; static DWORD at = 0; extern UObj* LevelInfoNow(); UObj* now = LevelInfoNow(); if (!now) { lv = nullptr; return; } if (now != lv) { lv = now; at = GetTickCount() + 500; return; } if (!at || (int)(GetTickCount() - at) < 0) return; at = 0;
    static const struct { const char *cls, *field; const wchar_t *was, *is; } k[] = {{"GAL_L_Lamb_ToEleanor_03", "FriendlyName", L"Truth is in the Body", L"The Voice of the Self"}, {"GTO_L_Lamb_ToEleanor_03", "FriendlyName", L"Truth is in the Body", L"The Voice of the Self"}, {"WalkingInferno_Tonic", "FlavorDescription", L"Walking Inferno -- the hottest Plasmid in Rapture!", L"Walking Inferno -- the hottest Gene Tonic in Rapture!"}};
    int n = 0; UObj** o = Objects(&n); void* m = GV<void*>(A::Malloc); if (!m) return; for (int i = 0; i < n; ++i) { if (!o[i]) continue; UObj* c = ObjClass(o[i]); static UObj* cc = nullptr; if (!cc) cc = ClassOf("Class"); if (c != cc) continue; const std::string nm = ObjName(o[i]);
        for (auto& q : k) if (nm == q.cls) { UObj* d = o[i]->At<UObj*>(0x548); UObj* p = d ? FieldOf(o[i], q.field) : nullptr; if (!p || ObjName(ObjClass(p)) != "StrProperty") continue; struct Str { wchar_t* p; int n, max; }; Str& s = d->At<Str>(PropOffset(p)); if (!s.p || s.n != (int)wcslen(q.was) + 1 || wcscmp(s.p, q.was)) continue;
            const int len = (int)wcslen(q.is) + 1; wchar_t* w = ((wchar_t* (__thiscall*)(void*, uint32_t, uint32_t))(*(void***)m)[2])(m, len * 2, 8); if (!w) continue; memcpy(w, q.is, len * 2); void* old = s.p; s.p = w; s.n = s.max = len; ((void (__thiscall*)(void*, void*))(*(void***)m)[4])(m, old); if (g_cfg.dbgLog) Log("Text of %s put right", q.cls); } } }
void VisualEarly() { SpearEarly(); GameCodeHook(G(A::AddCam), (void*)&Hk_AddCam, (void**)&o_AddCam, "an animation for the view"); }
