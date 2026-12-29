// Mistakes of the game that can stop a playthrough, put right.
#include "engine.h"
#include <vector>
#include <string>
#include <d3d9.h>

// Searching again (the Scrounger tonic) rolls new contents for a container. A thing there is only one of is gone then, even one the story needs: Langford's safe
// in Arcadia is the known case. A container with such a thing in it cannot be searched again until the thing was taken out.
static bool IsClassOf(UObj* c, const char* name) { for (int i = 0; c && i < 40; ++i, c = SuperOf(c)) if (ObjName(c) == name) return true; return false; }
static bool HoldsQuestItem(UObj* box) {
    static const Field lo = FieldIn("LootSlot", "Loot"), ic = FieldIn("ItemStack", "ItemClass"); if (!box || !lo.ok() || !ic.ok()) return false;
    for (int i = 0; i < 3; ++i) { UObj* s = box->At<UObj*>(0x40 + i * 4); UObj* l = s ? s->At<UObj*>(lo.off) : nullptr; UObj* c = l ? l->At<UObj*>(ic.off) : nullptr; if (c) for (const char* w : {"QuestItem", "QuestLog", "CraftingFormula", "Plasmid", "Freebie"}) if (IsClassOf(c, w)) return true; }
    return false; }
static int (__fastcall* o_CanReRoll)(UObj*);
static int __fastcall Hk_CanReRoll(UObj* m) { const int r = o_CanReRoll(m); if (r && HoldsQuestItem(m->At<UObj*>(0x50))) { if (g_cfg.dbgLog) Log("This container holds something the story needs: it is not rolled again"); return 0; } return r; }

void LootList(FILE* f, const std::string& what) {      // tests: what the containers of the level hold
    int n = 0, k = 0; UObj** o = Objects(&n); const Field lo = FieldIn("LootSlot", "Loot"), ic = FieldIn("ItemStack", "ItemClass"), ow = FieldIn("Container", "Owner"), sp = FieldIn("LootSlot", "LootSpec");
    for (int i = 0; i < n; ++i) if (o[i] && ObjName(ObjClass(o[i])) == "Container") { std::string s; bool q = HoldsQuestItem(o[i]); for (int j = 0; j < 3; ++j) { UObj* t = o[i]->At<UObj*>(0x40 + j * 4); UObj* l = t ? t->At<UObj*>(lo.off) : nullptr; UObj* c = l ? l->At<UObj*>(ic.off) : nullptr; UObj* p = t ? t->At<UObj*>(sp.off) : nullptr; static const Field si = FieldIn("LootItemSpecification", "ItemClass"); UObj* pc = p && IsA(p, "LootItemSpecification") && si.ok() ? p->At<UObj*>(si.off) : nullptr; s += " | " + (c ? ObjName(c) : std::string("-")) + (pc ? " (always " + ObjName(pc) + " < " + (SuperOf(pc) ? ObjName(SuperOf(pc)) : std::string()) + ")" : p ? " (" + ObjName(ObjClass(p)) + ")" : ""); if (c) { UObj* u = SuperOf(c); if (u) s += " < " + ObjName(u); } }
        UObj* w = o[i]->At<UObj*>(ow.off); const std::string line = (w ? ObjName(w) : std::string("?")) + s; if (!what.empty() && line.find(what) == std::string::npos && !(what == "quest" && q)) continue; uint8_t fake[0x100] = {}; *(UObj**)(fake + 0x50) = o[i]; const int was = o_CanReRoll ? o_CanReRoll((UObj*)fake) : -1, now = o_CanReRoll ? Hk_CanReRoll((UObj*)fake) : -1; fprintf(f, "%p %ssearch again: the game %d, now %d; %s\n", o[i], q ? "QUEST " : "", was, now, line.c_str()); if (++k > 60) break; }
    fprintf(f, "%d\n", k); }
// At the start the game opens Direct3D 9 to ask the graphics card one thing (can it draw with eight textures at once?) and closes it again. The old
// driver this loads stays, with threads of its own that have nothing to do, in the game's 4 GB. Every card with DirectX 11 has the same answer, so it is given here.
struct Ask9 : IDirect3D9 {
    HRESULT WINAPI QueryInterface(REFIID, void** o) override { if (o) *o = nullptr; return E_NOINTERFACE; } ULONG WINAPI AddRef() override { return 1; } ULONG WINAPI Release() override { return 0; }
    HRESULT WINAPI RegisterSoftwareDevice(void*) override { return D3DERR_NOTAVAILABLE; } UINT WINAPI GetAdapterCount() override { return 1; } HRESULT WINAPI GetAdapterIdentifier(UINT, DWORD, D3DADAPTER_IDENTIFIER9*) override { return D3DERR_NOTAVAILABLE; }
    UINT WINAPI GetAdapterModeCount(UINT, D3DFORMAT) override { return 0; } HRESULT WINAPI EnumAdapterModes(UINT, D3DFORMAT, UINT, D3DDISPLAYMODE*) override { return D3DERR_NOTAVAILABLE; } HRESULT WINAPI GetAdapterDisplayMode(UINT, D3DDISPLAYMODE*) override { return D3DERR_NOTAVAILABLE; }
    HRESULT WINAPI CheckDeviceType(UINT, D3DDEVTYPE, D3DFORMAT, D3DFORMAT, BOOL) override { return D3DERR_NOTAVAILABLE; } HRESULT WINAPI CheckDeviceFormat(UINT, D3DDEVTYPE, D3DFORMAT, DWORD, D3DRESOURCETYPE, D3DFORMAT) override { return D3DERR_NOTAVAILABLE; }
    HRESULT WINAPI CheckDeviceMultiSampleType(UINT, D3DDEVTYPE, D3DFORMAT, BOOL, D3DMULTISAMPLE_TYPE, DWORD*) override { return D3DERR_NOTAVAILABLE; } HRESULT WINAPI CheckDepthStencilMatch(UINT, D3DDEVTYPE, D3DFORMAT, D3DFORMAT, D3DFORMAT) override { return D3DERR_NOTAVAILABLE; } HRESULT WINAPI CheckDeviceFormatConversion(UINT, D3DDEVTYPE, D3DFORMAT, D3DFORMAT) override { return D3DERR_NOTAVAILABLE; }
    HRESULT WINAPI GetDeviceCaps(UINT, D3DDEVTYPE, D3DCAPS9* c) override { if (!c) return D3DERR_INVALIDCALL; memset(c, 0, sizeof *c); c->DeviceType = D3DDEVTYPE_HAL; c->DevCaps = D3DDEVCAPS_HWTRANSFORMANDLIGHT | D3DDEVCAPS_HWRASTERIZATION | D3DDEVCAPS_PUREDEVICE; c->MaxTextureWidth = c->MaxTextureHeight = 16384; c->MaxAnisotropy = 16; c->MaxTextureBlendStages = c->MaxSimultaneousTextures = 8; c->MaxStreams = 16; c->VertexShaderVersion = D3DVS_VERSION(3, 0); c->PixelShaderVersion = D3DPS_VERSION(3, 0); return D3D_OK; }
    HMONITOR WINAPI GetAdapterMonitor(UINT) override { return nullptr; } HRESULT WINAPI CreateDevice(UINT, D3DDEVTYPE, HWND, DWORD, D3DPRESENT_PARAMETERS*, IDirect3DDevice9**) override { return D3DERR_NOTAVAILABLE; } };
static IDirect3D9* WINAPI Hk_Create9(UINT) { static Ask9 a; return &a; }
// Memory that is given back twice. When the first time emptied its block, the block went back to Windows, and the second one writes where nothing is any more.
static void (__fastcall* o_Free)(uint8_t*, void*, uint32_t); int g_twice = 0;
static void* s_heap = nullptr; void EngineFree(uint32_t p) { if (s_heap && o_Free) o_Free((uint8_t*)s_heap, nullptr, p); }
bool ListHold(uint32_t p); extern volatile uint32_t g_listNow;
static void __fastcall Hk_Free(uint8_t* m, void* e, uint32_t p) {
    if (p && p == g_listNow) { s_heap = m; if (ListHold(p)) return; }      // see crashes.cpp
    if (p) { uint8_t* t = *(uint8_t**)(m + 0x208 + (p >> 24) * 4); uint8_t* i = t ? t + ((p >> 16) & 255) * 32 : nullptr;      // the block's own notes: +8 pieces in use, +10 its size class, +14 its first free piece
        if (!i || (*(uint8_t**)(i + 0x10) != m + 0x1fc && (!*(void**)(i + 0x10) || *(int*)(i + 8) <= 0 || *(uint32_t*)(i + 0x14) == p))) { if (g_twice++ < 20) Log("Memory at %08X is given back a second time: left alone", p); return; } }
    o_Free(m, e, p); }
// A film's picture that is not there (any more), or is smaller than the film
static int (WINAPI* o_BinkCopy)(uint8_t*, uint8_t*, int, uint32_t, uint32_t, uint32_t, uint32_t);
static bool Room(uint8_t* p, uint64_t n) { while (n) { MEMORY_BASIC_INFORMATION q; if (!VirtualQuery(p, &q, sizeof q) || q.State != MEM_COMMIT || !(q.Protect & (PAGE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY)) || (q.Protect & PAGE_GUARD)) return false; const uint64_t k = (uint8_t*)q.BaseAddress + q.RegionSize - p; if (k >= n) return true; n -= k; p += k; } return true; }
static int WINAPI Hk_BinkCopy(uint8_t* bink, uint8_t* to, int pitch, uint32_t h, uint32_t x, uint32_t y, uint32_t fl) {
    if (!bink || !to || pitch <= 0 || !Room(to, (uint64_t)pitch * h)) { static int n = 0; if (n++ < 10) Log("A film's picture has no place to go: left out"); return 0; } return o_BinkCopy(bink, to, pitch, h, x, y, fl); }
// Brightness. The game changes the color curves of the whole desktop for it, and leaves them changed: a calibrated screen loses its profile. The curve is kept here and put on the game's own picture.
WORD g_ramp[3][256]; volatile LONG g_rampNew = 0;
static BOOL WINAPI Hk_SetRamp(HDC, LPVOID r) { if (!r) return FALSE; if (memcmp(g_ramp, r, sizeof g_ramp)) { memcpy(g_ramp, r, sizeof g_ramp); InterlockedExchange(&g_rampNew, 1); if (g_cfg.dbgLog) Log("Brightness curve: %u %u %u %u %u", g_ramp[0][0], g_ramp[0][64], g_ramp[0][128], g_ramp[0][192], g_ramp[0][255]); } return TRUE; }
// What is seen through is drawn from far to near, by the middle of each thing. The middle of a train is far behind somebody who stands at its front window: whatever outside came nearer than that was drawn later than the window
// and lay on top of it. In the arrivals by train the panes of a station's railings popped up that way, one after the other. While the eye is inside, a train's windows come last. (The engine sorts by a group first, the highest one being drawn first, then by the distance.)
// tests: what is seen through in one picture, in the order it is drawn
#include <algorithm>
#include <vector>
volatile LONG g_orderWant = 0; struct Ordered { UObj* a; int group; float d, r; }; static std::vector<Ordered> s_order; static LONG s_orderOf = 0; extern volatile LONG g_frameNo;
static void OrderNote(uint8_t* part, uint8_t* thing) { if (g_orderWant == 1) { s_order.clear(); s_orderOf = g_frameNo; g_orderWant = 2; } if (g_orderWant != 2) return; if (g_frameNo != s_orderOf || s_order.size() > 3000) { g_orderWant = 0; return; } s_order.push_back({*(UObj**)thing, *(int*)(part + 0x50), *(float*)(part + 0x2c), *(float*)(thing + 0x16c)}); }
void OrderWrite(FILE* f) { g_orderWant = 1; for (int i = 0; i < 200 && g_orderWant; ++i) Sleep(1); auto l = s_order; std::stable_sort(l.begin(), l.end(), [](const Ordered& a, const Ordered& b) { return a.group != b.group ? a.group > b.group : a.d > b.d; }); static const Field sm = FieldIn("Actor", "StaticMesh"); bool IsObj(uint32_t); for (auto& o : l) if (IsObj((uint32_t)(uintptr_t)o.a)) fprintf(f, "  %d %.0f r%.0f %s %s\n", o.group, o.d, o.r, ObjName(o.a).c_str(), ObjName(o.a->At<UObj*>(sm.off)).c_str()); }
static uint8_t* (__fastcall* o_SeeThrough)(uint8_t*, void*, uint8_t*, uint8_t*); volatile LONG g_trainGlass = 0;
static uint8_t* __fastcall Hk_SeeThrough(uint8_t* part, void* e, uint8_t* view, uint8_t* thing) {
    uint8_t* r = o_SeeThrough(part, e, view, thing); if (g_orderWant) OrderNote(part, thing); const float *eye = (const float*)(view + 0x310), *lo = (const float*)(thing + 0x24), *hi = lo + 3; if (!thing[0x3c] || !g_cfg.steadyGlass) return r; for (int i = 0; i < 3; ++i) if (!(eye[i] > lo[i] && eye[i] < hi[i])) return r;
    static const Field sm = FieldIn("Actor", "StaticMesh"); UObj* a = *(UObj**)thing; UObj* m = a && sm.ok() ? a->At<UObj*>(sm.off) : nullptr; if (!m || !IsA(a, "Mover") || [](std::string s) { for (char& c : s) c = (char)tolower(c); return s; }(ObjName(m)).find("metroset_train") == std::string::npos) return r;
    *(int*)(part + 0x50) = -0x10000; InterlockedIncrement(&g_trainGlass); return r; }
void FixesEarly() {
    static void *was = nullptr, *w2 = nullptr; HMODULE m = GetModuleHandleW(nullptr); if (!IatHook(m, "d3d9.dll", "Direct3DCreate9", (void*)&Hk_Create9, &was)) Log("Direct3D 9 is not asked for");
    IatHook(m, "bink2w32.dll", "_BinkCopyToBuffer@28", (void*)&Hk_BinkCopy, (void**)&o_BinkCopy); IatHook(m, "GDI32.dll", "SetDeviceGammaRamp", (void*)&Hk_SetRamp, &w2);
    GameCodeHook(G(A::Free), (void*)&Hk_Free, (void**)&o_Free, "memory that is given back"); GameCodeHook(G(A::CanReRoll), (void*)&Hk_CanReRoll, (void**)&o_CanReRoll, "searching again"); GameCodeHook(G(A::SeeThrough), (void*)&Hk_SeeThrough, (void**)&o_SeeThrough, "the order of what is seen through"); }
