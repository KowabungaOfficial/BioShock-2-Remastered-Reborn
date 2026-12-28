// What the containers hold: the rule of 2010 that helps those who are low on something, and leaves less to those who have plenty.
//
// Whenever a container is filled, the game asks its difficulty manager to change what is in it. That one knows how the player is doing and has six rules: put in a first aid kit, an EVE hypo or ammunition; take some of each out.
// In the game of 2010 this was a script. The Remaster has it in its program, with four mistakes, found by comparing the program with the script that is still in its files. It has never run, or it would have been noticed:
//   - it calls the wrong function of a rule: the one that counts that the rule was used. So the rules are "used up" one by one, and nothing is ever put in or taken out. The wrong call leaves the stack out of order besides;
//   - the rules that put something in ask whether something may be taken out;
//   - the ones that take something out compare the class of the slot's record instead of the class of the item, and would go on to the other slots after the first;
//   - the wait between two gifts (30 to 60 seconds on the easiest setting, about five minutes on the hardest) is worked out and never looked at.
// Here the manager's function is replaced by what the script does. The rules themselves, how likely, how much and how often, are the game's own. With the switch off everything stays as in the Remaster, without the wrong call.
#include "engine.h"
#include <stdlib.h>
#include <string.h>
#include <map>
#include <string>
#include <vector>
extern UObj* LevelInfoNow(); extern UObj* Player();
namespace {
constexpr int Rules = 0xa4, Changed = 0xc0, Slots = 0x40, Flags = 0x4c;      // in the manager: the rules in force, "look at the player again"; in a container: three slots, 1 = something may be put in, 2 = taken out
constexpr int Chance = 0x4c, Most = 0x50, Used = 0x54, Least = 0x60, Longest = 0x6c, Next = 0x80;      // in a rule: how likely, how often at most, how often so far; the wait for three difficulties; when it may give again
constexpr int LootOf = 0x44, ItemClass = 0x50, Stack = 0x54;      // in a slot: its record; in a record: what and how many
struct Wait { float low, normal, high; };
template <class F> F V(UObj* o, int slot) { return (F)o->vt[slot / 4]; }
float Chance01() { return rand() / 32767.f; }
int s_given = 0, s_taken = 0, s_asked = 0; std::string s_last;
void Count(UObj* r) { V<void (__thiscall*)(UObj*)>(r, 0xf4)(r); }
bool Junk(UObj* cls) { static const Field j = FieldIn("Item", "JunkItem"); UObj* d = cls ? cls->At<UObj*>(0x548) : nullptr; return d && j.ok() && (d->At<uint32_t>(j.off) & j.mask); }
// Which ammunition: for one of the player's weapons, by chance, the emptier the likelier, and how much is in the rule. The Remaster's own version of this ends the game when no weapon needs any, for example when there is more than the
// player can normally carry; the script just gave nothing. So the choice is made here, and only the two questions about a weapon are asked of the game: how empty is it, how many shots does one gift have.
struct Shots { uint32_t level[2]; int n[7]; }; static_assert(sizeof(Shots) == 0x24, "");
void Ammo(UObj* r, UObj** cls, int* n) {
    static const Field pw = FieldIn("Controller", "Pawn"); UObj* pc = Player(); UObj *me = pc && pw.ok() ? pc->At<UObj*>(pw.off) : nullptr, *lv = LevelInfoNow(); if (!me || !lv || !IsA(me, "ShockPlayer")) return;
    std::vector<std::pair<UObj*, float>> l; float all = 0; UObj** h = me->At<UObj**>(0x70c); const int k = me->At<int>(0x710);
    for (int i = 0; i < k && h; ++i) if (h[i] && IsA(h[i], "Weapon") && !IsA(h[i], "ResearchVideoCamera")) { const float w = V<float (__thiscall*)(UObj*, UObj*, UObj*)>(r, 0x108)(r, me, h[i]); if (w > 0 && w <= 1) { l.push_back({h[i], w}); all += w; } }
    if (l.empty()) return; float x = Chance01() * all; UObj* gun = l[0].first; for (auto& w : l) { gun = w.first; if ((x -= w.second) < 0) break; }
    Shots* s = r->At<Shots*>(0x84); const int m = r->At<int>(0x88); if (!s || m < 1) return; int at = 0; for (int i = 0; i < m; ++i) { if (s[i].level[0] == 0x27a && !s[i].level[1]) at = i; if (!memcmp(s[i].level, &lv->At<uint32_t>(0x468), 8)) { at = i; break; } }
    *cls = gun->At<UObj*>(0x500); *n = V<int (__thiscall*)(UObj*, UObj*, Shots)>(r, 0x104)(r, gun, s[at]); }
bool Give(UObj* m, UObj* r, UObj* c) {
    if (!(c->At<uint32_t>(Flags) & 1)) return false; static const Field ts = FieldIn("LevelInfo", "TimeSeconds"); UObj* lv = LevelInfoNow(); if (!lv || !ts.ok()) return false; const float now = lv->At<float>(ts.off), next = r->At<float>(Next);
    if (now <= next && next - now < 400) return false;      // (further away than the longest wait: left over from another level)
    UObj* cls = nullptr; int n = 0; if (r->vt[0xfc / 4] == G(A::LootAmmo)) Ammo(r, &cls, &n); else V<void (__thiscall*)(UObj*, UObj**, int*)>(r, 0xfc)(r, &cls, &n); if (!cls || n < 1) return false; UObj** s = &c->At<UObj*>(Slots);
    for (int i = 0; i < 3; ++i) if (UObj* l = s[i] ? s[i]->At<UObj*>(LootOf) : nullptr) if (l->At<UObj*>(ItemClass) == cls) return false;
    for (int i = 0; i < 3; ++i) { if (!s[i]) continue; UObj* l = s[i]->At<UObj*>(LootOf); if (l && !Junk(l->At<UObj*>(ItemClass))) continue; auto secs = V<float (__thiscall*)(UObj*, Wait)>(m, 0xfc); const float a = secs(m, r->At<Wait>(Least)), b = secs(m, r->At<Wait>(Longest));
        r->At<float>(Next) = now + a + Chance01() * (b - a); V<void (__thiscall*)(UObj*, UObj*, UObj*, int)>(r, 0x100)(r, s[i], cls, n); Count(r); ++s_given; s_last = "gives " + std::to_string(n) + " " + ObjName(cls); return true; }
    return false; }
bool Take(UObj* r, UObj* c) {
    if (!(c->At<uint32_t>(Flags) & 2)) return false; UObj** s = &c->At<UObj*>(Slots);
    for (int i = 0; i < 3; ++i) { UObj* l = s[i] ? s[i]->At<UObj*>(LootOf) : nullptr; if (!l) continue; UObj* cls = l->At<UObj*>(ItemClass); const int was = l->At<int>(Stack); int n = was; V<void (__thiscall*)(UObj*, UObj*, int*)>(r, 0xfc)(r, cls, &n); if (n == was) continue;
        V<void (__thiscall*)(UObj*, UObj*, int)>(r, 0x100)(r, s[i], n); Count(r); ++s_taken; s_last = "leaves " + std::to_string(n) + " of " + std::to_string(was) + " " + (cls ? ObjName(cls) : "?"); return true; }
    return false; }
void (__fastcall* o_Fill)(UObj*, void*, UObj*);
void __fastcall Hk_Fill(UObj* m, void*, UObj* c) {
    if (!(m->At<uint32_t>(0x44) & 1)) return; m->At<uint32_t>(Changed) |= 1; if (!c) return; struct Rule { UObj* r; float rank; }; Rule* l = m->At<Rule*>(Rules); const int n = m->At<int>(Rules + 4); ++s_asked;
    for (int i = 0; i < n; ++i) { UObj* r = l[i].r; if (!r) continue; void* f = r->vt[0xf8 / 4]; const bool give = f == G(A::LootGive), take = f == G(A::LootTake); if (!give && !take) continue;
        const int most = r->At<int>(Most); if (!(Chance01() < r->At<float>(Chance)) || (r->At<int>(Used) >= most && most)) continue; if (!g_cfg.lootRules) { Count(r); continue; }
        if ((give ? Give(m, r, c) : Take(r, c)) && g_cfg.dbgLog) Log("Loot: %s %s", ObjName(ObjClass(r)).c_str(), s_last.c_str()); } }
}
void LootEarly() { GameCodeHook(G(A::LootFill), (void*)&Hk_Fill, (void**)&o_Fill, "what a container holds"); }
// tests: lootrules: the rules in force; lootrules <n>: the level's containers are filled n times more as the game would; lootrules <n> 1: with every one of the six rules, without its chance and its wait; lootrules <n> 2: the same, and the player could carry ten times as much ammunition
void LootTest(FILE* f, int rounds, int every) {
    static UObj* m; static int n0, k0; static int all; static std::string out; m = nullptr; int n = 0; UObj** o = Objects(&n); for (int i = 0; i < n; ++i) if (o[i] && ObjName(ObjClass(o[i])) == "DifficultyManager" && o[i]->At<int>(0x70) > 0) m = o[i]; if (!m) { fprintf(f, "no manager\n"); return; }
    static const Field ts = FieldIn("LevelInfo", "TimeSeconds"); UObj* lv = LevelInfoNow(); if (!lv) return; static auto Show = [](UObj* r) { char b[200]; snprintf(b, sizeof b, "  %s: chance %.2f, %d of %d, next at %.0f\n", ObjName(ObjClass(r)).c_str(), r->At<float>(Chance), r->At<int>(Used), r->At<int>(Most), r->vt[0xf8 / 4] == G(A::LootGive) ? r->At<float>(Next) : 0.f); return std::string(b); };
    fprintf(f, "on: %d, time %.0f, filled %d, given %d, taken %d (%s)\n", (int)(m->At<uint32_t>(0x44) & 1), lv->At<float>(ts.off), s_asked, s_given, s_taken, s_last.c_str()); struct Rule { UObj* r; float rank; }; Rule* l = m->At<Rule*>(Rules); for (int i = 0; i < m->At<int>(Rules + 4); ++i) if (l[i].r) fprintf(f, "%s", Show(l[i].r).c_str());
    if (rounds < 1) return; all = every; n0 = rounds; k0 = 0; out.clear(); void EngineCall(void (*)()); EngineCall([] {
        std::vector<UObj*> box; int n = 0; UObj** o = Objects(&n); for (int i = 0; i < n; ++i) if (o[i] && ObjName(ObjClass(o[i])) == "Container" && o[i]->At<UObj*>(Slots)) box.push_back(o[i]); const int a = s_given, b = s_taken; std::map<UObj*, int> most; if (all == 2) { static const Field pw = FieldIn("Controller", "Pawn"); UObj* me = Player()->At<UObj*>(pw.off); for (int i = 0; me && i < me->At<int>(0x710); ++i) if (UObj* w = me->At<UObj**>(0x70c)[i]) if (IsA(w, "Weapon")) for (int j = 0; j < w->At<int>(0x4f8); ++j) if (UObj* a = w->At<UObj**>(0x4f4)[j]) if (UObj* d = a->At<UObj*>(0x548)) if (!most.count(d)) { most[d] = d->At<int>(0x40); d->At<int>(0x40) *= 10; } }
        UObj** six = m->At<UObj**>(0x6c); const int k = m->At<int>(0x70); std::map<std::string, int> what;
        for (int q = 0; q < n0; ++q) for (UObj* c : box) { ++k0; if (!all) { const int s = s_given + s_taken; Hk_Fill(m, nullptr, c); if (s_given + s_taken != s) ++what[s_last]; continue; } for (int i = 0; i < k; ++i) { UObj* r = six[i]; if (!r) continue; const bool give = r->vt[0xf8 / 4] == G(A::LootGive); const int used = r->At<int>(Used); if (give) r->At<float>(Next) = 0; if (give ? Give(m, r, c) : Take(r, c)) ++what[ObjName(ObjClass(r)) + " " + s_last]; r->At<int>(Used) = used; if (give) r->At<float>(Next) = 0; } }
        for (auto& q : most) q.first->At<int>(0x40) = q.second; char t[200]; { static const Field pw = FieldIn("Controller", "Pawn"); UObj* me = Player()->At<UObj*>(pw.off); for (int i = 0; me && i < me->At<int>(0x710); ++i) { UObj* w = me->At<UObj**>(0x70c)[i]; if (!w) { out += "  -\n"; continue; } if (!IsA(w, "Weapon")) { out += "  " + ObjName(ObjClass(w)) + "\n"; continue; } for (int j = 0; j < k; ++j) if (six[j] && six[j]->vt[0xfc / 4] == G(A::LootAmmo)) { Shots* q = six[j]->At<Shots*>(0x84); UObj* a = w->At<UObj*>(0x500); snprintf(t, sizeof t, "  %s: empty %.2f, %s, %d kinds, gift %d\n", ObjName(ObjClass(w)).c_str(), V<float (__thiscall*)(UObj*, UObj*, UObj*)>(six[j], 0x108)(six[j], me, w), a ? ObjName(a).c_str() : "-", w->At<int>(0x4f8), q ? V<int (__thiscall*)(UObj*, UObj*, Shots)>(six[j], 0x104)(six[j], w, *q) : -1); out += t; } } }
        const std::string first = out; snprintf(t, sizeof t, "%zu containers, %d times filled: given %d, taken %d\n", box.size(), k0, s_given - a, s_taken - b); out = first + t; for (auto& w : what) { snprintf(t, sizeof t, "  %d x %s\n", w.second, w.first.c_str()); out += t; } out += "done\n"; });
    for (int i = 0; i < 400 && (out.size() < 5 || out.compare(out.size() - 5, 5, "done\n")); ++i) Sleep(10); fprintf(f, "%s", out.c_str()); }
