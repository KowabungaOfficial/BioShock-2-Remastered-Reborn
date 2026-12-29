// Sounds the Remaster forgot. Which sound belongs to what happens is written down in lists inside every level. The Remaster's levels all have the list of Minerva's Den, and in that one 26 entries in a row had been cut out by accident: the one
// before the hole has the end of the last one in it as its own. So nobody hears a splicer freeze, shatter or thaw, or his pockets being searched, and a few things in the levels are silent. The sounds themselves are still there, but for the one of the airlock's lever: that one gets the sound of the game's other big levers.
// The entries that something in the game still asks for are added when a level has started.
#include "engine.h"
#include <string.h>
#include <string>
#include <vector>
bool CallScript(UObj* o, const char* name, void* parms); UObj* LevelInfoNow();
namespace {
struct Name { uint32_t i, n; }; struct List { void* p; int n, max; };
struct Line { const char *cls, *event, *tag, *sound, *file; };      // who, what happens, which one; the sound's name; and where it lies, for those whose own definition is gone as well
const Line kLines[] = {
    {"Aggressor", "ContainerOpened", nullptr, "container_corpse_open", "Interface/Containers/container_corpse_open"}, {"Aggressor", "ContainerClosed", nullptr, "container_corpse_close", "Interface/Containers/container_corpse_Close"},
    {"Aggressor", "AcquiredState", "Frozen", "PLSM_ICE_FrozenAI_Basic", "Verbs_1-5/Plasmids/WinterBlast/Impacts/PLSM_ICE_Frozen_Basic"}, {"Aggressor", "UnAcquiredState", "Frozen", "PLSM_ICE_Frozen_Basic_Break", "Verbs_1-5/Plasmids/WinterBlast/Impacts/PLSM_ICE_Frozen_Basic_Break"},
    {"AirlockControlSwitch", "WasUsed", "AirlockControlSwitch", "MACH_LEVR_LargeLeverMetalClunk", nullptr}, {"AmbientSound", "ScriptTrigger", "AMB_CREK_Ghetto_metal_train_triggered", "AMB_CREK_Ghetto_metal_train", "Levels_Ghetto/Ambiences/3D/AMB_CREK_Ghetto_metal_train"},
    {"AmbientSound", "ScriptTrigger", "AMB_ANML_Eden_Butterfly_Chirps", "AMB_ANML_Eden_Butterfly_Chirps", "Levels_Eden/Ambiences/3D/AMB_ANML_Eden_Butterfly_Chirps"}, {"Coffee_Pickup", "Collided", nullptr, "PHYS_METL_Thin_Small", nullptr}};
UObj* s_first = nullptr; int s_added = 0; std::vector<UObj*> s_cls;
Name Made(const char* s) { std::wstring w; for (const char* c = s; *c; ++c) w += (wchar_t)(uint8_t)*c; Name n = {}; ((void (__thiscall*)(Name*, const wchar_t*, int, int))G(A::MakeName))(&n, w.c_str(), 1, 1); return n; }
void* Room(List* l, int n, int size) { const int at = ((int (__thiscall*)(List*, int, int))G(A::ListAdd))(l, n, size); memset((uint8_t*)l->p + at * size, 0, n * size); return (uint8_t*)l->p + at * size; }
UObj* New(UObj* cls, UObj* in) { return ((UObj* (__cdecl*)(UObj*, UObj*, uint32_t, uint32_t, uint32_t, uint32_t, UObj*, void*, void*))G(A::MakeObject))(cls, in, 0, 0, 4, 0, nullptr, GV<void*>(A::ErrorOut), nullptr); }
template <class T> T* At(UObj* o, const char* cls, const char* f) { const Field x = FieldIn(cls, f); return x.ok() ? &o->At<T>(x.off) : nullptr; }
UObj* Subsystem() {      // the part of the game that turns what happens into sounds, in the level of now
    UObj* l = LevelInfoNow(); UObj** sys = l ? At<UObj*>(l, "LevelInfo", "EffectsSystem") : nullptr; if (!sys || !*sys) return nullptr; List* all = At<List>(*sys, "EffectsSystem", "AllEffectsSubsystems"); if (!all) return nullptr;
    for (int i = 0; i < all->n; ++i) { UObj* s = ((UObj**)all->p)[i]; if (s && ObjName(ObjClass(s)).find("SoundEffectsSubsystem") != std::string::npos) return s; } return nullptr; }
UObj* Add(UObj* sub, const Line& l, UObj* who) {
    UObj *rc = ClassOf("EventResponse_SoundEffectsSubsystem"), *sc = ClassOf("SoundEffectSpecification"); if (!rc || !sc || !who) return nullptr; const Name sound = Made(l.sound);
    struct { Name n; UObj* r; } find = {sound, nullptr}; CallScript(sub, "FindEffectSpecification", &find);
    if (!find.r && l.file) { UObj* s = New(sc, sub->At<UObj*>(0x1c)); if (!s) return nullptr; List* e = At<List>(s, "SoundEffectSpecification", "EventName"); if (!e) return nullptr; const int n = (int)strlen(l.file) + 1; wchar_t* w = (wchar_t*)Room(e, n, 2); for (int i = 0; i < n; ++i) w[i] = (uint8_t)l.file[i];
        for (const char* b : {"Precache", "AttachToSource"}) { const Field f = FieldIn("SoundEffectSpecification", b); if (f.ok()) s->At<uint32_t>(f.off) |= f.mask; } struct { UObj* s; } in = {sub}; if (!CallScript(s, "Init", &in)) return nullptr; struct { Name n; UObj* s; } a = {sound, s}; if (!CallScript(sub, "AddEffectSpecification", &a)) return nullptr; }
    UObj* r = New(rc, sub->At<UObj*>(0x1c)); if (!r) return nullptr; Name *ev = At<Name>(r, "EventResponse", "Event"), *cn = At<Name>(r, "EventResponse", "SourceClassName"), *tag = At<Name>(r, "EventResponse", "Tag"); UObj** c = At<UObj*>(r, "EventResponse", "SourceClass"); List *ch = At<List>(r, "EventResponse", "Chance"), *sp = At<List>(r, "EventResponse", "Specification"); if (!ev || !cn || !tag || !c || !ch || !sp) return nullptr;
    *ev = Made(l.event); *cn = Made(l.cls); *c = who; if (uint8_t* fs = At<uint8_t>(r, "EventResponse", "FilteredState")) *fs = 1; { const Field m = FieldIn("EventResponse", "bLevelContextsMoved"); if (m.ok()) r->At<uint32_t>(m.off) |= m.mask; } if (l.tag) *tag = Made(l.tag); *(int*)Room(ch, 1, 4) = 100; struct Spec { Name n; UObj* c; }; Spec* s = (Spec*)Room(sp, 1, sizeof(Spec)); s->n = sound; s->c = sc;
    struct { Name c, e; UObj* r; } a = {*cn, *ev, r}; if (!CallScript(sub, "AddEventResponse", &a)) return nullptr; struct { UObj* r; } i = {r}; return CallScript(sub, "InitializeResponseSpecifications", &i) ? r : nullptr; }
}
bool SoundTriggers(UObj* who, const char* event, const char* tag, bool ask) {      // TriggerEffectEvent, by hand: for tests
    UObj* f = FunctionOf(ObjClass(who), "TriggerEffectEvent"); if (!f) return false; std::vector<uint8_t> b(512); int ret = -1;
    for (UObj* p = f->At<UObj*>(0x5c); p; p = p->At<UObj*>(0x44)) { const std::string n = ObjName(p); const int o = PropOffset(p); if (o < 0 || o > 480) continue; if (n == "EffectEvent") *(Name*)&b[o] = Made(event); else if (n == "ReferenceTag" && tag && *tag) *(Name*)&b[o] = Made(tag); else if (n == "QueryOnly") *(uint32_t*)&b[o] = ask; else if (n == "ReturnValue") ret = o; }
    ((void (__thiscall*)(UObj*, UObj*, void*, void*))who->vt[3])(who, f, b.data(), nullptr); return ret >= 0 && *(uint32_t*)&b[ret]; }
void SoundsTick() {      // called with every turn of the game
    if (!g_cfg.lostSounds) return; static DWORD last = 0; const DWORD t = GetTickCount(); if (t - last < 500) return; last = t; extern UObj* Player(); if (!Player()) return; UObj* s = Subsystem(); if (!s) return;
    int n = 0; UObj** o = Objects(&n); static UObj* in = nullptr; if (s_first && in == s) for (int k = 0; k < n; ++k) if (o[k] == s_first) { if (ObjName(ObjClass(s_first)) == "EventResponse_SoundEffectsSubsystem") return; break; }      // still there: the same level
    const int count = sizeof kLines / sizeof *kLines; UObj* who[count] = {}; uint32_t name[count]; for (int i = 0; i < count; ++i) name[i] = Made(kLines[i].cls).i;
    for (int k = 0; k < n; ++k) if (o[k]) for (int i = 0; i < count; ++i) if (o[k]->At<uint32_t>(0x28) == name[i] && ObjName(ObjClass(o[k])) == "Class") who[i] = o[k];
    in = s; s_first = nullptr; s_added = 0; for (int i = 0; i < count; ++i) if (UObj* r = Add(s, kLines[i], who[i])) { ++s_added; if (!s_first) s_first = r; } else if (g_cfg.dbgLog) Log("  not: %s %s%s", kLines[i].cls, kLines[i].event, who[i] ? "" : ", which this level has none of"); if (!s_first) s_first = s; Log("Sounds the Remaster forgot: %d brought back", s_added); }
