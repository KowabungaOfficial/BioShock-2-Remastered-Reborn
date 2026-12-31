// Materials that point at the wrong picture, or at none, although the right one lies in the same level: they are pointed at it while the game runs. No file of the game is changed.
// Which picture belongs to which shape was found by laying the shapes' own outlines over all pictures in the game's files. A list of what another mod replaces helped to know where to look; the pictures used here are all
// the game's own.
#include "engine.h"
#include "lost.h"
#include "whole.h"
#include "twice.h"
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
// "lost:name": one of the textures the Remaster lost (lost.cpp), when the player wants them and they are made; "=n": a number. need: only together with that texture. These take the place of what the list says otherwise for the same material and slot.
struct Fix { const char *mat, *slot, *pic, *need = nullptr; };
static const Fix kFix[] = {
    // the Remaster gave the shelves the picture of a floor, the worn trims and planks the same one, and broken walls and rubble a striped concrete
    {"GEN_Furniture.Shelves_diffuse_shader", "Diffuse", "lost:shelves"}, {"GEN_Furniture.Shelves_diffuse_shader", "NormalMap", "lost:shelves_n"}, {"GEN_Furniture.Shelves_diffuse_shader", "SpecularColorMap", "lost:shelves_s"}, {"GEN_Furniture.Shelves_diffuse_shader", "SpecularMask", "lost:shelves_s"},
    {"GEN_Furniture.Shelves_diffuse_shader", "HeightMapStrength", "=0", "shelves"}, {"GEN_Furniture.Shelves_diffuse_shader", "Glossiness", "=20", "shelves"}, {"GEN_Furniture.Shelves_diffuse_shader", "SpecularBrightness", "=1.2", "shelves"},
    {"GEN_FloorsWallsCeilings.Floor_Chewed", "Diffuse", "lost:chewed"}, {"GEN_FloorsWallsCeilings.Floor_Chewed", "NormalMap", "lost:chewed_n"}, {"GEN_FloorsWallsCeilings.Floor_Chewed", "SpecularMask", "lost:chewed_s"},
    {"GTO_architecture.GTO_ceilingB", "Diffuse", "lost:ceilingb"}, {"GTO_architecture.GTO_ceilingB", "NormalMap", "lost:ceilingb_n"}, {"GTO_architecture.GTO_ceilingB", "SpecularColorMap", "lost:ceilingb_s"}, {"GTO_architecture.GTO_ceilingB", "DiffuseColor", "#ffffff", "ceilingb"}, {"GTO_architecture.GTO_ceilingB", "SpecularBrightness", "=2.2", "ceilingb"},      // (the last one: no shinier than the concrete the Remaster shows there)
    {"GTO_signs.GTO_signD", "Diffuse", "lost:signd"}, {"GTO_signs.GTO_signD", "Opacity", "lost:signd"}, {"GTO_signs.GTO_signD", "SpecularColorMap", "lost:signd"},
    {"MIS_Lamb.GathererVentCloth_Banner_diffuse_shader", "Diffuse", "lost:banner"}, {"MIS_Lamb.GathererVentCloth_Banner_diffuse_shader", "Opacity", "lost:banner"}, {"MIS_Lamb.GathererVentCloth_Banner_diffuse_shader", "SpecularColorMap", "lost:banner"},
    {"GUL_Furniture.Cabinet", "Diffuse", "lost:cabinet"}, {"GUL_Furniture.shelf", "Diffuse", "lost:shelf"}, {"GTO_decor.bench_diffuse_shader", "Diffuse", "lost:bench"}, {"GUL_Signs.frame", "Diffuse", "lost:frame"},
    {"Gen_Decor.suitcase_diffuse_shader", "Diffuse", "lost:suitcase"}, {"MA_Vending.Vending_Weapon_broken_shader", "Diffuse", "lost:vending"}, {"MA_Vending.Vending_Weapon_broken_shader", "Emissive", "lost:vending"}, {"MA_Vending.Vending_Weapon_broken_shader", "EmissiveBrightness", "=0.5", "vending"},
    // the color picture is one of something else; the one of the shine is still their own and shows them in their colors
    {"GUL_Furniture.Cabinet", "Diffuse", "GUL_Furniture.Cabinet_Spec"}, {"GUL_Furniture.shelf", "Diffuse", "GUL_Furniture.shelf_spec"}, {"GTO_decor.bench_diffuse_shader", "Diffuse", "GTO_decor.bench_specular"}, {"GUL_Signs.frame", "Diffuse", "GUL_Signs.Frame_spec"},
    // Dionysus Park: the dirty version of a thing has the pictures of something else; the ones of the clean version fit
    {"GAL_Stairs.gate_01_fence_dirty", "Diffuse", "Gen_Doors.Gate_01_Fence_ALT_Diffuse"}, {"GAL_Stairs.gate_01_fence_dirty", "NormalMap", "Gen_Doors.Gate_01_Fence_ALT_Normal"}, {"GAL_Stairs.gate_01_fence_dirty", "SpecularMask", "Gen_Doors.Gate_01_Fence_ALT_Specular"},
    {"GEN_Doorways.GAL_PeepHoleDoor", "Diffuse", "Gen_Doors.PeepHoleDoor_Diffuse"}, {"GEN_Doorways.GAL_PeepHoleDoor", "NormalMap", "Gen_Doors.PeepHoleDoor_NormalMap"}, {"GEN_Doorways.GAL_PeepHoleDoor", "SpecularMask", "Gen_Doors.PeepHoleDoor_specular"}, {"GEN_Doorways.GAL_PeepHoleDoor", "GlossinessMask", "Gen_Doors.PeepHoleDoor_specular"},
    {"GEN_WallMachinery.Walltech_dirty", "Diffuse", "GEN_WallMachinery.WallTech_Diffuse"}, {"GEN_WallMachinery.Walltech_dirty", "NormalMap", "GEN_WallMachinery.WallTech_Normal"}, {"GEN_WallMachinery.Walltech_dirty", "SpecularColorMap", "GEN_WallMachinery.WallTech_Diffuse"}, {"GEN_WallMachinery.Walltech_dirty", "SpecularMask", "GEN_WallMachinery.WallTech_Spec"}, {"GEN_WallMachinery.Walltech_dirty", "GlossinessMask", "GEN_WallMachinery.WallTech_Spec"},
    {"GAL_Stairs.gate_01_fence_dirty", "DiffuseColor", "#8c8a78"}, {"GEN_WallMachinery.Walltech_dirty", "DiffuseColor", "#a0a080"}, {"Gen_BattleDebris.StraightCornerEndcapBroken_Diffuse_shader", "DiffuseColor", "#8a8f60"},
};
// Things whose own material fits them, but that were given another one: they keep their own. That has to be done while the level is loaded.
struct Skin { const char *mesh, *mat; int slot; const char* lost; };      // lost: with that texture they get a copy like the ones below
static const Skin kSkin[] = {{"GEN_Stairways.stairs_open__256", "RED_Industrial.RED_Stairs_open", 0, "stairs"}};
// Things that got a new shape for a new picture, but wear another material with a picture that is still laid out for the old shape, or the other way round. They get a copy of the material their shape was made for, multiplied with a color so that
// it looks as dirty as the one they wore. mesh: * at its end stands for all that begin like this. dark: a lamp that is off. Other things that wear the same
// material and still have the old shape keep it.
// pic: instead of a color, the dirty picture itself, laid out for the new shape (lost.cpp). mat "": the thing wears nothing of its own, but its list has an empty place for it, which only those have that were dirty in 2010.
// shine, gloss: how strong the light on it is and how sharp. The clean material is polished where the dirty one was dull: the columns of the flooded park shone like new marble. So the copy shines as much as what the thing wore. 0: like the clean one.
// stays: with "Textures: Remaster" the thing keeps what it wears, because the game has only a clean, bright picture for it, and it stands under water and moss.
struct Copy { const char *mesh, *mat; int slot; uint32_t tint; bool dark; const char* pic = nullptr; float shine = 0, gloss = 0; bool stays = false; };
static const Copy kCopy[] = {
    {"GAL_Modular_Architecture.GAL_BathColumn_Arch_128", "GAL_Flood_Aftermath.GAL_Arch_Shader", 0, 0xffffff, false, "arch", .585f, 103}, {"GAL_Modular_Architecture.GAL_BathColumn_*", "GAL_Flood_Aftermath.ExteriorColumns_Shader", 0, 0xffffff, false, "columns", .46f, 388},
    {"GEN_Counter.Counter_90_Endcap", "GAL_Flood_Aftermath.StraightCapBroken_Sha", 0, 0xffffff, false, "counter", .95f, 250}, {"Gen_BattleDebris.Gen_Counter_StraightBroken", "GAL_Flood_Aftermath.StraightCapBroken_Sha", 0, 0xffffff, false, "counter_broken", .71f, 250}, {"GEN_Stairways.stairs_open__256", "RED_Industrial.RED_Stairs_open", 0, 0xffffff, false, "stairs", 2.9f, 75},
    {"GEN_LightFixtures.Light_Wall_02*", "GEN_LightFixtures.Light_Ceiling_Dirty_Off", 0, 0xffffff, true, "lamp", 10, 250}, {"GEN_LightFixtures.Light_Wall_02*", "GEN_LightFixtures.Light_ceiling_dirty", 0, 0xffffff, false, "lamp", 10, 250}, {"GUL_Architecture.GUL_SteelPillar_Straight", "ABY_GilLab.ABY_steel_pillar_S", 0, 0xffffff, false, "steel", 10.6f, 300},
    {"Gen_Doors.gate_01_fencepost", "GAL_Stairs.gate_01_fence_dirty", 0, 0xffffff, false, "fence", 5, 450}, {"Gen_Doors.PeepHoleDoor_Frame", "GEN_Doorways.GAL_PeepHoleDoor", 0, 0xffffff, false, "peephole", 6.58f, 400},
    {"GEN_WallMachinery.WallTech_A", "GEN_WallMachinery.Walltech_dirty", 0, 0xffffff, false, "wall_a", 1.5f, 300}, {"GEN_WallMachinery.WallTech_B", "GEN_WallMachinery.Walltech_dirty", 0, 0xffffff, false, "wall_a", 1.5f, 300}, {"GEN_WallMachinery.WallTech_G", "GEN_WallMachinery.Walltech_dirty", 0, 0xffffff, false, "wall_a", 1.5f, 300},
    {"GEN_WallMachinery.WallTech_I", "GEN_WallMachinery.Walltech_dirty", 0, 0xffffff, false, "wall_i", 1.5f, 300}, {"GEN_WallMachinery.WallTech_J", "GEN_WallMachinery.Walltech_dirty", 0, 0xffffff, false, "wall_i", 1.5f, 300},
    {"GEN_WallMachinery.WallTech_Anim_A", "", 0, 0xffffff, false, "wall_anim"}, {"GEN_WallMachinery.WallTech_Anim_A", "", 1, 0xffffff, false, "piston"},
    {"GAL_Modular_Architecture.GAL_BathColumn_Column_*", "GAL_Flood_Aftermath.ExteriorColumns_Shader", 0, 0x787460, false, nullptr, .46f, 388, true}, {"GAL_Modular_Architecture.GAL_BathColumn_*", "GAL_Flood_Aftermath.ExteriorColumns_Shader", 0, 0xb5c4a8, false, nullptr, .46f, 388, true}, {"GAL_Modular_Architecture.GAL_BathColumn_Arch_128", "GAL_Flood_Aftermath.GAL_Arch_Shader", 0, 0x839d5c, false, nullptr, .585f, 103, true},
    {"GEN_OceanWindows.Oceanwindow_*", "GEN_OceanWindows.window_dirty", 0, 0xfff0d8, false, nullptr, 1.5f, 300}, {"GEN_Counter.Counter_90_Endcap", "GAL_Flood_Aftermath.StraightCapBroken_Sha", 0, 0xeaca72, false, nullptr, .95f, 250}, {"Gen_BattleDebris.Gen_Counter_StraightBroken", "GAL_Flood_Aftermath.StraightCapBroken_Sha", 0, 0x8a8f60, false, nullptr, .71f, 250, true},
    {"GEN_LightFixtures.Light_Wall_02*", "GEN_LightFixtures.Light_Ceiling_Dirty_Off", 0, 0xb8b7b1, true, nullptr, 10, 250}, {"GEN_LightFixtures.Light_Wall_02*", "GEN_LightFixtures.Light_ceiling_dirty", 0, 0xb8b7b1, false, nullptr, 10, 250},
    {"GAL_Theater.GAL_Theater_concesion_divider", "GAL_Theater.concesion_dirty_trans", 1, 0xb0a890, false, nullptr, 3.16f, 350},      // the glass of the stands in the theater: it took its transparency from a color
    {"GUL_Architecture.GUL_SteelPillar_Straight", "ABY_GilLab.ABY_steel_pillar_S", 0, 0xfffff0, false, nullptr, 10.6f, 300},
};
// Shapes of which two parts changed places: what a thing wears on the second belongs on the first (the glass and the frame of a window).
struct Turn { const char* mesh; int first, second; };
static const Turn kTurn[] = {{"GEN_OceanWindows.Oceanwindow_256_corner_halfdome", 0, 1}, {"WEL_main.WEL_mceiling07", 0, 1}};
// Parts of things with no material at all: they get the one of the same part in a sister of the thing.
struct Part { const char *mesh, *mat; int slot; };
static const Part kPart[] = {{"Res_Decor.Fridge_Red_Opened", "Res_Decor.Fridge_Diffuse_shader", 1}};
// Shapes that wear the picture of something else in the Remaster and had one of their own in 2010: their material becomes a copy with that one. unless: not in a level that has this material.
struct Own { const char* mesh; int slot; const char* pic; const char* unless; };
static const Own kOwn[] = {
    {"med_furniture.gurney", 0, "gurney"}, {"GEN_ArchesAndPillars.pillar_03_base", 0, "pillar", "PRE_Misc.BioRock"}, {"Gen_Doors.MedDoorClosedPreview", 0, "door"},
    {"Rec_Stores.Shelving_justshelf_single", 0, "shelving"}, {"Rec_Stores.Shelving_justshelf_quad", 0, "shelving"}, {"Rec_Stores.Shelving_low", 0, "shelving_low"}, {"Rec_Stores.Shelving_justshelf_single_broken", 0, "shelving_old"},
};
// Shapes that still lie on an old picture which the remaster does not have any more, and that were given a picture in which the parts lie elsewhere. Their points in the picture are moved onto the part of it that shows what belongs there:
// all points from first to last as one piece onto the middle of the place, or each piece of the shape for itself to somewhere in the place. points: how many the shape has, so that another one of the same name is left alone.
// fits: a material that fits the shape as it is. When a thing of the level wears that, the shape is put back.
struct Lay { const char* mesh; int points, first, last; bool whole; float size, place[4]; const char* fits = nullptr; };
static const Lay kLay[] = {
    {"Ryan.Key_Slot", 121, 0, 71, true, 1.09f, {.2f, .7844f, .2f, .7844f}},      // the ring of the ticket machine in Ryan Amusements: it lay on the two knobs of the television, now on the round frame of its screen
    {"Rec_Stores.Shelving_justshelf_single_broken", 366, 0, 365, false, .62f, {.05f, .365f, .38f, .955f}},      // the broken shelf there: the gaps between the boards were black bars across it, now it has the large board that whole shelves have
    // Siren Alley: the yellow pipes were half turquoise, with black gaps; all of it goes onto the yellow paint, like the pipes next to them. In Fontaine Futuristics the same pipes wear something that fits
    {"RED_Industrial.Pipe__512", 695, 0, 694, false, .8f, {.01f, .235f, .775f, .985f}, "GEN_Pipes.Pipe_shader"}, {"RED_Industrial.Pipe__256", 259, 0, 258, false, .8f, {.01f, .235f, .775f, .985f}, "GEN_Pipes.Pipe_shader"}, {"RED_Industrial.Pipe__128", 301, 0, 300, false, .8f, {.01f, .235f, .775f, .985f}, "GEN_Pipes.Pipe_shader"}, {"RED_Industrial.Pipe_90d", 162, 0, 161, false, .8f, {.01f, .235f, .775f, .985f}, "GEN_Pipes.Pipe_shader"},
    {"Gen_BattleDebris.Pillow00", 78, 0, 77, true, .44f, {.012f, .002f, .312f, .25f}},      // pillows in Siren Alley and the Atlantic Express: they lay on the bottoms of two sacks and the black between them
    {"GEN_Damage_Debris.debrisPile_singlepiece", 50, 0, 49, true, .8f, {.118f, .57f, .19f, .95f}},      // loose pieces of wood: they lay on the edge of a stone
    {"MIS_assets.MIS_LeanTo_Pillow", 56, 0, 55, true, 1.25f, {.67f, .01f, .99f, .45f}}, {"MIS_assets.MIS_LeanTo_Blanket", 35, 0, 34, true, .88f, {.1f, .16f, .53f, .5f}},      // the beds the Little Sister's followers made: half a stain, and half a blanket with half a pillow
};
static const int kFixes = sizeof kFix / sizeof *kFix;
// Done: one place in a material that holds something else now.
struct Done { UObj* m; int fix, off; uint32_t was, now; std::string wasPath; }; static std::vector<Done> s_done; static volatile LONG s_new = 0; static bool s_on = false; static int s_old = -1; static uint8_t s_off[kFixes]; static int s_parts = 0;
static void Put(const Done& d, bool on) { uint32_t& p = d.m->At<uint32_t>(d.off); const uint32_t v = on ? d.now : d.was; if (p != v) { p = v; Again(d.m); } }
// Once after new materials were loaded, and when the switch was used: all materials and pictures are gone through a single time.
static std::string Low(std::string s) { for (char& c : s) c = (char)tolower(c); return s; }
static const char* Last(const char* p) { const char* d = strrchr(p, '.'); return d ? d + 1 : p; }
// The copies of the level that is being loaded. The game makes them with the same call with which it copies a material itself. They hold the picture of the one they were made of, and go away with the level like all its things.
static std::map<std::pair<UObj*, const Copy*>, UObj*> s_copies; static int s_worn = 0, s_made = 0, s_turned = 0; static std::unordered_map<UObj*, int> s_seen;
static UObj* CopyOf(UObj* base, uint32_t tint, bool dark, const char* pic, float shine = 0, float gloss = 0) {
    if (!base) return nullptr; if (pic && ObjName(ObjClass(base)) == "Texture") return LostPicture(LostJob(pic), base);      // (a picture that is worn as it is, without a material)
    if (!IsMat(base)) return nullptr; UObj* t = pic ? LostPicture(LostJob(pic), base) : nullptr; if (pic && !t) return nullptr;
    UObj* m = ((UObj* (__cdecl*)(UObj*, UObj*, uint32_t, uint32_t, uint32_t, uint32_t, UObj*, void*, void*))G(A::MakeObject))(ObjClass(base), base->At<UObj*>(0x1c), 0, 0, 4, 0, base, GV<void*>(A::ErrorOut), nullptr); if (!m) return nullptr;
    int drawn = 0; for (int i = 0; i < 6; ++i) { UObj*& d = m->At<UObj*>(A::DeviceBind + 4 * i); drawn += d != nullptr; d = nullptr; }      // its drawing form is made anew
    static const Field col = FieldIn("Shader", "DiffuseColor"), glow = FieldIn("Shader", "EmissiveBrightness"); if (col.ok()) m->At<uint32_t>(col.off) = tint | 0xff000000; static const Field lit = FieldIn("Shader", "Emissive"); if (dark && glow.ok()) { m->At<float>(glow.off) = 0; if (lit.ok()) m->At<UObj*>(lit.off) = nullptr; } static const Field sb = FieldIn("Shader", "SpecularBrightness"), gl = FieldIn("Shader", "Glossiness"); if (shine > 0 && sb.ok()) m->At<float>(sb.off) = shine; if (gloss > 0 && gl.ok()) m->At<float>(gl.off) = gloss;
    if (t) { static const Field df = FieldIn("Shader", "Diffuse"); UObj* was = df.ok() ? m->At<UObj*>(df.off) : nullptr; if (!was) return nullptr; for (auto n : kSlots) { const Field q = FieldIn("Shader", n); if (q.ok() && m->At<UObj*>(q.off) == was) m->At<UObj*>(q.off) = t; } for (auto n : kMasks) { const Field q = FieldIn("Shader", n); if (q.ok() && m->At<Mask>(q.off).m == was) m->At<Mask>(q.off).m = t; } }      // a material keeps its make: where it had one picture twice, it has the new one twice
    ++s_made; if (drawn) Log("%s had been drawn before it was copied", Path(base).c_str()); return m; }
static UObj* Copied(UObj* base, const Copy& c) { UObj*& have = s_copies[{base, &c}]; return have ? have : have = CopyOf(base, g_cfg.textures ? c.tint : 0xffffff, c.dark, c.pic, c.shine, c.gloss); }
static bool Like(const char* pattern, const std::string& path) { const size_t n = strlen(pattern); return n && pattern[n - 1] == '*' ? !_strnicmp(pattern, path.c_str(), n - 1) : Same(path, pattern); }
struct Was { const Lay* l; std::vector<uint32_t> uv; }; static std::unordered_map<UObj*, Was> s_was;      // how the points of a shape lay before, for as long as the level is loaded
static bool IsLost(const Fix& f) { return !strncmp(f.pic, "lost:", 5); } static bool Styled(const Fix& f) { return *f.pic == '#' && !f.need; }      // a color made for this mod: with "Textures: Remaster" the right picture is worn as the game has it
static bool IsPic(const Fix& f) { return *f.pic != '#' && *f.pic != '=' && !IsLost(f); }
static bool Usable(int i) {      // with a remade texture the entries that go without one stand back
    static int job[kFixes]; static bool known = false; if (!known) { known = true; for (int k = 0; k < kFixes; ++k) { const char* n = IsLost(kFix[k]) ? kFix[k].pic + 5 : kFix[k].need; job[k] = n ? LostJob(n) : -1; if (n && job[k] < 0) Log("There is no texture %s", n); } }
    if (Styled(kFix[i]) && !g_cfg.textures) return false; if (IsLost(kFix[i]) || kFix[i].need) return LostHas(job[i]); for (int k = 0; k < kFixes; ++k) if (k != i && job[k] >= 0 && LostHas(job[k]) && !strcmp(kFix[k].mat, kFix[i].mat) && !strcmp(kFix[k].slot, kFix[i].slot)) return false; return true; }
static void Pass() {
    static std::unordered_map<std::string, int> want; if (want.empty()) { for (auto& f : kFix) { want[Low(Last(f.mat))] |= 1; if (IsPic(f)) want[Low(Last(f.pic))] |= 2; } }
    static int at[kFixes]; static bool known = false; if (!known) { if (FieldIn("Shader", "Diffuse").off < 0) return; known = true; for (int i = 0; i < kFixes; ++i) at[i] = FieldIn("Shader", kFix[i].slot).off; }
    LARGE_INTEGER t0, t1, fq; QueryPerformanceCounter(&t0); int n = 0; UObj** o = Objects(&n); if (!o) return; typedef std::unordered_map<std::string, std::vector<UObj*>> List; List mats, pics; std::unordered_map<UObj*, int> live; for (auto& d : s_done) { live[d.m]; if (d.was && !d.wasPath.empty()) live[(UObj*)d.was]; } UObj *shader = ClassOf("Shader"), *tex = ClassOf("Texture");
    for (int i = 0; i < n; ++i) { UObj* x = o[i]; if (!x) continue; if (!live.empty()) { auto l = live.find(x); if (l != live.end()) l->second = 1; } UObj* c = ObjClass(x); if ((c != shader && c != tex) || WholeFrom(x)) continue; const auto w = want.find(Low(ObjName(x))); if (w == want.end()) continue; if ((w->second & 1) && c == shader) mats[Low(Path(x))].push_back(x); if ((w->second & 2) && c == tex) pics[Low(Path(x))].push_back(x); }
    // what was set right before is kept only as long as all the things are still the same ones: another place may have put something else where they lay
    auto Is = [](List& l, const char* p, UObj* x) { auto i = l.find(Low(p)); if (i != l.end()) for (UObj* q : i->second) if (q == x) return true; return false; };
    std::vector<Done> keep; for (auto& d : s_done) { const Fix& f = kFix[d.fix]; if (live[d.m] && Is(mats, f.mat, d.m) && (d.wasPath.empty() || (live[(UObj*)d.was] && Path((UObj*)d.was) == d.wasPath))) { if (!Usable(d.fix)) Put(d, false); else if (IsPic(f) ? Is(pics, f.pic, (UObj*)d.now) : !IsLost(f) || LostIs((UObj*)d.now, LostJob(f.pic + 5))) keep.push_back(d); } } if (keep.size() != s_done.size()) AgainNone(); s_done.swap(keep);
    for (int i = 0; i < kFixes; ++i) { const Fix& f = kFix[i]; auto ms = mats.find(Low(f.mat)); if (ms == mats.end() || at[i] < 0 || !Usable(i)) continue; const bool color = *f.pic == '#', old = IsLost(f); auto ps = pics.find(Low(f.pic)); if (IsPic(f) && ps == pics.end()) continue;
        for (UObj* m : ms->second) { bool have = false; for (auto& d : s_done) have |= d.fix == i && d.m == m; if (have) continue; Done d = {m, i, at[i], m->At<uint32_t>(at[i]), 0, ""};
            if (color) d.now = strtoul(f.pic + 1, nullptr, 16) | (d.was & 0xff000000); else if (*f.pic == '=') { const float v = (float)atof(f.pic + 1); memcpy(&d.now, &v, 4); } else if (old) { if (!(d.now = (uint32_t)LostPicture(LostJob(f.pic + 5), m))) continue; if (d.was) d.wasPath = Path((UObj*)d.was); } else { UObj* pic = ps->second[0]; for (UObj* p : ps->second) if (Top(p) == Top(m)) pic = p; d.now = (uint32_t)pic; if (d.was) d.wasPath = Path((UObj*)d.was); } if (d.was != d.now) s_done.push_back(d); } }
    s_copies.clear(); s_seen.clear(); s_was.clear(); LostNewLevel(); if (s_turned) { Log("Things with the material of one part on another: %d", s_turned); s_turned = 0; } int k = 0; for (auto& d : s_done) { const bool on = s_on && !s_off[d.fix]; Put(d, on); k += on; } QueryPerformanceCounter(&t1); QueryPerformanceFrequency(&fq); if (k || s_parts || s_worn) Log("Wrong textures set right here: %d, parts without one: %d, things that got a copy: %d of %d (%.1f ms)", k, s_parts, s_worn, s_made, (t1.QuadPart - t0.QuadPart) * 1000. / fq.QuadPart); }
static void (__fastcall* o_ShaderLoaded)(UObj*); static void __fastcall Hk_ShaderLoaded(UObj* m) { o_ShaderLoaded(m); InterlockedExchange(&s_new, 1); }
static float FromHalf(uint16_t h) { const int e = h >> 10 & 31, m = h & 1023; const float v = e ? ldexpf((float)(m + 1024), e - 25) : ldexpf((float)m, -24); return h >> 15 ? -v : v; }
static uint16_t ToHalf(float v) { const uint16_t s = v < 0 ? 0x8000 : 0; v = fabsf(v); if (v < 6.104e-5f) return s | (uint16_t)lrintf(v * 16777216.f); int e; const float m = frexpf(v, &e); int k = (int)lrintf(m * 2048.f) - 1024; e += 14; if (k > 1023) { k = 0; ++e; } return e > 30 ? s | 0x7bff : s | (uint16_t)(e << 10 | k); }
// A shape: +160 its lists of places in the picture (2C each: +18 the points, two halves each, +20 how many), +190 its corners, three to a triangle, +198 how many.
static int s_laid = 0; 
static bool Readable(const void* p, size_t n) { MEMORY_BASIC_INFORMATION i; return p && VirtualQuery(p, &i, sizeof i) && i.State == MEM_COMMIT && !(i.Protect & (PAGE_NOACCESS | PAGE_GUARD)) && (const uint8_t*)p + n <= (const uint8_t*)i.BaseAddress + i.RegionSize; }
static void LayOut(UObj* m, const Lay& l) {
    uint8_t* list = m->At<uint8_t*>(0x160); if (m->At<int>(0x164) < 1 || !Readable(list, 0x2c)) return; uint16_t* uv = *(uint16_t**)(list + 0x18); const int n = *(int*)(list + 0x20); const uint16_t* ix = m->At<uint16_t*>(0x190); const int c = m->At<int>(0x198);
    if (n != l.points || c < 3 || c % 3 || c > 60000 || !Readable(uv, n * 4) || !Readable(ix, c * 2)) { Log("%s is not the shape that is known (%d points, %d corners)", l.mesh, n, c); return; } for (int i = 0; i < c; ++i) if (ix[i] >= n) return;
    if (l.fits) s_was[m] = {&l, std::vector<uint32_t>((uint32_t*)uv, (uint32_t*)uv + n)};
    std::vector<int> p(n); for (int i = 0; i < n; ++i) p[i] = l.whole ? l.first : i; auto root = [&](int a) { while (p[a] != a) a = p[a] = p[p[a]]; return a; };
    if (!l.whole) { for (int i = 0; i < c; i += 3) { p[root(ix[i])] = root(ix[i + 1]); p[root(ix[i + 1])] = root(ix[i + 2]); } std::unordered_map<uint32_t, int> at; for (int i = 0; i < n; ++i) { auto r = at.insert({*(uint32_t*)(uv + i * 2), i}); if (!r.second) p[root(i)] = root(r.first->second); } }
    std::map<int, std::vector<int>> pieces; for (int i = l.first; i <= l.last && i < n; ++i) pieces[root(i)].push_back(i); int k = 0; const float w[2] = {l.place[2] - l.place[0], l.place[3] - l.place[1]};
    for (auto& e : pieces) { float lo[2] = {1e9f, 1e9f}, hi[2] = {-1e9f, -1e9f}; for (int i : e.second) for (int j = 0; j < 2; ++j) { const float v = FromHalf(uv[i * 2 + j]); lo[j] = std::min(lo[j], v); hi[j] = std::max(hi[j], v); }
        float s = l.size; if (!l.whole) for (int j = 0; j < 2; ++j) if (hi[j] - lo[j] > 1e-5f) s = std::min(s, w[j] / (hi[j] - lo[j])); const float part[2] = {l.whole ? .5f : fmodf(k * .618f, 1.f), l.whole ? .5f : fmodf(k * .414f, 1.f)};
        for (int i : e.second) for (int j = 0; j < 2; ++j) { uint16_t& h = uv[i * 2 + j]; h = ToHalf(l.place[j] + (w[j] - (hi[j] - lo[j]) * s) * part[j] + (FromHalf(h) - lo[j]) * s); } ++k; }
    ++s_laid; Log("%s: %d pieces laid onto the right part of the picture", l.mesh, k); }
static void PutBack(UObj* m, UObj* wears) {
    auto w = s_was.find(m); if (w == s_was.end() || !wears || !Same(Path(wears), w->second.l->fits) || !Same(Path(m), w->second.l->mesh)) return; uint8_t* list = m->At<uint8_t*>(0x160); const std::vector<uint32_t>& uv = w->second.uv;
    if (m->At<int>(0x164) > 0 && Readable(list, 0x2c) && *(int*)(list + 0x20) == (int)uv.size() && Readable(*(void**)(list + 0x18), uv.size() * 4)) { memcpy(*(void**)(list + 0x18), uv.data(), uv.size() * 4); Log("%s is worn with something that fits it: put back", w->second.l->mesh); } s_was.erase(w); }
static void (__fastcall* o_MeshLoaded)(UObj*);
static void __fastcall Hk_MeshLoaded(UObj* m) {
    if (!WholeFrom(m)) { static std::unordered_map<std::string, int> names; if (names.empty()) { for (auto& p : kPart) names[Low(Last(p.mesh))] = 1; for (auto& l : kLay) names[Low(Last(l.mesh))] = 1; for (auto& o : kOwn) names[Low(Last(o.mesh))] = 1; } static Field q = {-1, 0, 0}; static int left = 200;      // (the first shapes come before the engine knows what a shape is)
        if (!q.ok() && left > 0) { --left; q = FieldIn("StaticMesh", "Materials"); if (q.ok()) Log("Shapes are looked at while they are loaded: %x (%d)", q.off, left); }
        if (names.count(Low(ObjName(m)))) { const std::string path = Path(m); for (auto& o : kOwn) if (q.ok() && LostHas(LostJob(o.pic)) && Same(path, o.mesh) && (!o.unless || !Find(o.unless, "Shader"))) { Arr& l = m->At<Arr>(q.off); if (o.slot < l.n) if (UObj* t = CopyOf(*(UObj**)(l.p + o.slot * 12), 0xffffff, false, o.pic)) { *(UObj**)(l.p + o.slot * 12) = t; ++s_parts; } } for (auto& l : kLay) if (Same(path, l.mesh)) LayOut(m, l); for (auto& p : kPart) if (q.ok() && Same(path, p.mesh)) if (UObj* t = Find(p.mat, "Shader", m)) { Arr& l = m->At<Arr>(q.off); for (int i = 0; i < l.n && i < 8; ++i) if (p.slot < 0 || p.slot == i) { UObj*& a = *(UObj**)(l.p + i * 12); if (!a) { a = t; ++s_parts; } } } } }
    o_MeshLoaded(m); }
// What a thing wears, l: its own list. Most things wear nothing of their own or something that is right, so the names are looked at once for each material.
static std::map<std::string, int> s_who;      // tests: what kinds of things these are
// A saved game keeps what a thing of the level wears when it is not what the level's file says, and the copies are not in any file. So for as long as the game writes one, everything wears what it came with. A copy knows what it stands for
// and keeps it in memory: it points at it as the material that would be used if it could not be drawn itself.
static std::unordered_map<UObj*, UObj*> s_stands; static Field Instead() { static const Field f = FieldIn("Material", "DefaultMaterial"); return f; }
static int (__cdecl* o_Save)(void*, void*, void*, void*, void*, void*, void*, void*);
static int __cdecl Hk_Save(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h) {
    std::vector<std::pair<UObj**, UObj*>> back; if (!s_stands.empty()) { int n = 0; UObj** o = Objects(&n); static const Field sk = FieldIn("Actor", "Skins"); UObj* act = ClassOf("StaticMeshActor"); std::unordered_map<UObj*, UObj*> live;
        for (int i = 0; o && i < n; ++i) if (o[i]) { auto s = s_stands.find(o[i]); if (s != s_stands.end() && IsMat(o[i]) && o[i]->At<UObj*>(Instead().off) == s->second) live.insert(*s); } s_stands.swap(live);      // (the ones of a level that is gone are gone too)
        if (sk.ok() && act && !s_stands.empty()) for (int i = 0; i < n; ++i) if (o[i] && ObjClass(o[i]) == act) { Arr& l = o[i]->At<Arr>(sk.off); for (int j = 0; j < l.n && j < 8; ++j) { UObj*& w = ((UObj**)l.p)[j]; auto s = w ? s_stands.find(w) : s_stands.end(); if (s != s_stands.end()) { back.push_back({&w, w}); w = s->second; } } } }
    TwiceSaving(true); const int r = o_Save(a, b, c, d, e, f, g, h); TwiceSaving(false); for (auto& q : back) *q.first = q.second; if (!back.empty()) Log("A saved game is written: %zu things wore what they came with", back.size()); return r; }
static void Worn(UObj* m, Arr& l, UObj* a) {
    UObj** w = (UObj**)l.p; static const Field q = FieldIn("StaticMesh", "Materials"); if (!q.ok()) return; Arr& own = m->At<Arr>(q.off);
    if (l.n >= 2 && !w[0] && w[1]) { const std::string p = Path(m); for (auto& t : kTurn) if (t.second < l.n && w[t.second] && !w[t.first] && Same(p, t.mesh)) { std::swap(w[t.first], w[t.second]); ++s_turned; } }
    for (int i = 0; i < l.n && i < 4 && i < own.n; ++i) {
        auto s = s_seen.insert({w[i] ? w[i] : m, 0}); if (s.second) { const std::string p = w[i] ? Path(w[i]) : "", q = Path(m); for (auto& c : kCopy) if (Same(p, c.mat) && (w[i] || Like(c.mesh, q))) s.first->second = 1; } if (!s.first->second) continue;
        const std::string p = Path(m), n = w[i] ? Path(w[i]) : ""; for (auto& c : kCopy) if (c.slot == i && Same(n, c.mat) && Like(c.mesh, p) && (!c.pic || LostHas(LostJob(c.pic))) && (!c.stays || g_cfg.textures)) if (UObj* t = Instead().ok() ? Copied(*(UObj**)(own.p + i * 12), c) : nullptr) { s_stands[t] = w[i]; t->At<UObj*>(Instead().off) = w[i]; w[i] = t; ++s_worn; if (g_cfg.dbgLog && a) ++s_who[ObjName(ObjClass(a))]; break; } } }
static int s_actors = 0; static void (__fastcall* o_ActorLoaded)(UObj*);
static void __fastcall Hk_ActorLoaded(UObj* a) {
    if (!WholeFrom(a)) { static Field sm = {-1, 0, 0}, sk = {-1, 0, 0}; static int left = 200; if ((!sm.ok() || !sk.ok()) && left > 0) { --left; sm = FieldIn("Actor", "StaticMesh"); sk = FieldIn("Actor", "Skins"); if (sm.ok()) Log("Things are looked at while they are loaded: %x %x (%d)", sm.off, sk.off, left); } UObj* m = sm.ok() && sk.ok() ? a->At<UObj*>(sm.off) : nullptr; ++s_actors; if (m && !WholeFrom(m)) { Arr& l = a->At<Arr>(sk.off); if (l.n > 0) for (auto& k : kSkin) if (k.slot < l.n && !LostHas(LostJob(k.lost))) { UObj*& s = ((UObj**)l.p)[k.slot]; if (s && Same(ObjName(m), Last(k.mesh)) && Same(Path(m), k.mesh) && Same(Path(s), k.mat)) { s = nullptr; ++s_parts; } }
            if (l.n > 0) { Worn(m, l, a); if (!s_was.empty()) PutBack(m, ((UObj**)l.p)[0]); } } }
    o_ActorLoaded(a); }
void MaterialsTick() { TwiceSaving(false); LostTick(); if (!s_new && s_old == g_cfg.textures) return; s_on = true; s_old = g_cfg.textures; InterlockedExchange(&s_new, 0); Pass(); OriginalNewLevel(); s_parts = s_worn = s_made = 0; for (auto& w : s_who) Log("  %s: %d", w.first.c_str(), w.second); s_who.clear(); }
void MaterialsEarly() { GameCodeHook(G(A::SavePackage), (void*)&Hk_Save, (void**)&o_Save, "a saved game is written"); GameCodeHook(G(A::DeviceMaterial), (void*)&Hk_Dev, (void**)&o_Dev, "the drawing form of a material"); GameCodeHook(G(A::ShaderLoaded), (void*)&Hk_ShaderLoaded, (void**)&o_ShaderLoaded, "a material was loaded"); GameCodeHook(G(A::MeshLoaded), (void*)&Hk_MeshLoaded, (void**)&o_MeshLoaded, "a shape was loaded"); GameCodeHook(G(A::ActorLoaded), (void*)&Hk_ActorLoaded, (void**)&o_ActorLoaded, "a thing was loaded"); }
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
