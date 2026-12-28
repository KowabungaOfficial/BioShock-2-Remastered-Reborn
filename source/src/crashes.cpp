// Crashes players of the game know, each put right where it comes from. PCGamingWiki, jdibenes' patch (110372E0) and gir489's Crash Fix point to the places; what is done
// about them here was written new from the game's own code, and nothing of theirs is used.
#include "engine.h"
#include <string.h>
#include <string>

// ------------------------------------------------------------------ the list of everything in the level
// People, things, effects: whatever is made during play goes into one list. When the list is full it moves to a larger piece of memory, and the old piece is given
// back before the new place is written down. The sound library asks for the first thing in it (the level's own description) for every sound, to know whether a wall lies
// between, and it does so in another thread: in a fight, when much is made and much is heard, it sooner or later reads the piece that is gone, and the game ends. That is
// why keeping the game to four processor cores helps some players: it only makes the two meet less often. Here the old piece is kept for a second, so there is nothing to meet.
volatile uint32_t g_listNow = 0; int g_listMoves = 0, g_listHeld = 0; volatile LONG g_listFree = 0;      // g_listFree: tests, the old piece goes at once, as in the game
struct Held { uint32_t p; DWORD t; }; static Held s_held[256]; static uint32_t s_in = 0, s_out = 0; static CRITICAL_SECTION s_lock; static bool s_ready = false;      // a row: in at one end, out at the other, so the oldest goes first
void EngineFree(uint32_t p);
bool ListHold(uint32_t p) {      // (from the engine's "give back", in whatever thread)
    if (!s_ready || p != g_listNow || g_listFree) return false; uint32_t go = 0; EnterCriticalSection(&s_lock); g_listNow = 0; if (s_in - s_out == 256) go = s_held[s_out++ & 255].p; s_held[s_in++ & 255] = {p, GetTickCount()}; ++g_listHeld; LeaveCriticalSection(&s_lock); if (go) EngineFree(go); return true; }
static void* (__fastcall* o_Realloc)(void*, void*, uint32_t, uint32_t, uint32_t);
static void* __fastcall Hk_Realloc(void* m, void* e, uint32_t p, uint32_t n, uint32_t tag) { const bool list = p && p == g_listNow; void* r = o_Realloc(m, e, p, n, tag); if (list) { if ((uint32_t)(uintptr_t)r != p) ++g_listMoves; g_listNow = (uint32_t)(uintptr_t)r; } return r; }
static UObj* LevelNow() { extern UObj* Player(); UObj* p = Player(); static const Field f = FieldIn("Actor", "XLevel"); return p && f.ok() ? p->At<UObj*>(f.off) : nullptr; }
void CrashTick() {
    if (!s_ready) return; UObj* l = LevelNow(); g_listNow = l ? l->At<uint32_t>(0x44) : 0; const DWORD t = GetTickCount();
    for (;;) { uint32_t go = 0; EnterCriticalSection(&s_lock); if (s_out != s_in && t - s_held[s_out & 255].t > 1000 && t - s_held[s_out & 255].t < 0x80000000u) go = s_held[s_out++ & 255].p; LeaveCriticalSection(&s_lock); if (!go) break; EngineFree(go); } }

// ------------------------------------------------------------------ the three places in the sound's "is a wall between" that read the list. Without a list (a level that is just
// going) the first one says "no list" now, as it does for an empty one, instead of reading at address 0.
extern "C" {
uint32_t bsrNone[4] = {0, 0, 0, 0}; volatile LONG bsrWatch = 0; uint32_t bsrWinA = 0, bsrWinB = 0, bsrWinC = 0;
void __cdecl BsrHeard(UObj* level);
void BsrList(); void BsrFirst(); void BsrFocusA(); void BsrFocusB(); void BsrFocusC();
}
__asm__(".text\n"
    ".globl _BsrList\n_BsrList:\n cmpl $0,_bsrWatch\n je 1f\n pushal\n pushl %edi\n call _BsrHeard\n addl $4,%esp\n popal\n1: movl 0x44(%edi),%eax\n testl %eax,%eax\n jne 2f\n movl $_bsrNone,%eax\n2: cmpl $0,(%eax)\n ret\n"
    ".globl _BsrFirst\n_BsrFirst:\n movl 0x44(%edi),%edx\n testl %edx,%edx\n je 1f\n movl (%edx),%edx\n1: ret\n"
    // The game's window, asked for as "the first of the open ones" to know whether it is in front. While a window is made anew there is none.
    ".globl _BsrFocusA\n_BsrFocusA:\n call 9f\n jne 1f\n ret\n1: addl $4,%esp\n movl $1,%esi\n xorl %eax,%eax\n jmp *_bsrWinA\n"
    ".globl _BsrFocusB\n_BsrFocusB:\n call 9f\n jne 1f\n ret\n1: addl $4,%esp\n movl $1,%esi\n xorl %eax,%eax\n jmp *_bsrWinB\n"
    ".globl _BsrFocusC\n_BsrFocusC:\n call 9f\n jne 1f\n ret\n1: addl $4,%esp\n xorl %esi,%esi\n xorl %eax,%eax\n jmp *_bsrWinC\n"
    "9: testl %eax,%eax\n je 8f\n cmpl $0,0x48(%eax)\n jle 8f\n movl 0x44(%eax),%eax\n testl %eax,%eax\n je 8f\n movl (%eax),%ecx\n testl %ecx,%ecx\n je 8f\n cmpl %eax,%eax\n ret\n8: movl $1,%ecx\n testl %ecx,%ecx\n ret\n");
// tests: how often the sound asks, from which thread, and how often what it is about to read is gone
static volatile LONG s_asks = 0, s_gone = 0, s_other = 0; static volatile DWORD s_who = 0; extern DWORD g_mainThread;
void __cdecl BsrHeard(UObj* level) { InterlockedIncrement(&s_asks); s_who = GetCurrentThreadId(); if (s_who != g_mainThread) InterlockedIncrement(&s_other); const uint32_t p = level->At<volatile uint32_t>(0x44); uint32_t v = 0; MEMORY_BASIC_INFORMATION q; extern UObj* LevelInfoNow();
    if (!p || !VirtualQuery((void*)(uintptr_t)p, &q, sizeof q) || q.State != MEM_COMMIT || !ReadMem(p, &v, 4) || v != (uint32_t)(uintptr_t)LevelInfoNow()) { InterlockedIncrement(&s_gone); if (bsrWatch > 1) { /* (the read itself would end the game: wait until the list has its new place) */ for (int i = 0; i < 200000 && level->At<volatile uint32_t>(0x44) == p; ++i) YieldProcessor(); } } }

// ------------------------------------------------------------------ films: a picture that could not be made has no place to draw to
static void* (__fastcall* o_Lock2D)(void*, void*, void**, uint32_t, uint32_t, uint32_t*, uint32_t); static int g_noPicture = 0;
static void* __fastcall Hk_Lock2D(void* me, void* e, void** tex, uint32_t mip, uint32_t mode, uint32_t* pitch, uint32_t x) { if (tex && *tex) return o_Lock2D(me, e, tex, mip, mode, pitch, x); if (g_noPicture++ < 10) Log("A picture that is not there was to be written: left out"); if (pitch) *pitch = 0; return nullptr; }
static void (__fastcall* o_Unlock2D)(void*, void*, void**, uint32_t, uint32_t);
static void __fastcall Hk_Unlock2D(void* me, void* e, void** tex, uint32_t mip, uint32_t x) { if (tex && *tex) o_Unlock2D(me, e, tex, mip, x); }

// ------------------------------------------------------------------ "a fatal error": the engine writes what is wrong into its log, which nobody has, and then ends the game by writing to
// address 0. The mod's log says it now, and the game goes on: most of these are checks that are only worried. If they do not stop, the game ends as before.
extern "C" { void BsrFatal(); void __cdecl BsrFatalNote(const wchar_t* what, uint32_t from); }
__asm__(".text\n.globl _BsrFatal\n_BsrFatal:\n pushal\n pushl 4(%ebp)\n leal -0x2000(%ebp),%eax\n pushl %eax\n call _BsrFatalNote\n addl $8,%esp\n popal\n ret\n");
int g_fatal = 0;
void __cdecl BsrFatalNote(const wchar_t* what, uint32_t from) { static DWORD first = 0; const DWORD t = GetTickCount(); if (!g_fatal || t - first > 10000) { first = t; g_fatal = 0; } wchar_t w[400]; int i = 0; for (; i < 399 && what[i]; ++i) w[i] = what[i] < 32 ? ' ' : what[i]; w[i] = 0; if (g_fatal++ < 20) Log("The engine calls this a fatal error (from x%08X): %ls", from - g_delta, w); if (g_fatal > 300) { Log("... and it does not stop: the game ends"); *(volatile int*)0 = 123; } }

static bool Swap(uint32_t at, std::initializer_list<uint8_t> was, int keep, void* to, const char* what) {      // was: the bytes there; keep: how many of them come first, from where in "was"; then a call
    uint8_t now[16], n[16]; const int len = (int)was.size(); if (!ReadMem((uint32_t)(uintptr_t)G(at), now, len) || memcmp(now, was.begin(), len)) { Log("Not where it was: %s", what); return false; }
    int k = 0; if (keep >= 0) for (; k < 3; ++k) n[k] = was.begin()[keep + k]; n[k] = 0xe8; const uint32_t d = (uint32_t)(uintptr_t)to - ((uint32_t)(uintptr_t)G(at) + k + 5); memcpy(n + k + 1, &d, 4); k += 5; while (k < len) n[k++] = 0x90; return WriteMem(G(at), n, len); }
void CrashesEarly() {
    InitializeCriticalSection(&s_lock); s_ready = GameCodeHook(G(A::Realloc), (void*)&Hk_Realloc, (void**)&o_Realloc, "memory that grows");
    Swap(A::HeardList, {0x8b, 0x47, 0x44, 0x83, 0x38, 0x00}, -1, (void*)&BsrList, "the level's list, for sounds");
    Swap(A::HeardList + 0x1e, {0x8b, 0x47, 0x44, 0x83, 0xec, 0x0c, 0x8b, 0x10}, 3, (void*)&BsrFirst, "the level, for the listener"); Swap(A::HeardList + 0x57, {0x8b, 0x47, 0x44, 0x89, 0x4d, 0xc0, 0x8b, 0x10}, 3, (void*)&BsrFirst, "the level, for the sound");
    bsrWinA = (uint32_t)(uintptr_t)G(A::FocusFilm + 0x15); bsrWinB = (uint32_t)(uintptr_t)G(A::FocusTurn + 0x15); bsrWinC = (uint32_t)(uintptr_t)G(A::FocusPause + 0x15);
    Swap(A::FocusFilm, {0x8b, 0x40, 0x44, 0x8b, 0x08}, -1, (void*)&BsrFocusA, "the window, for films"); Swap(A::FocusTurn, {0x8b, 0x40, 0x44, 0x8b, 0x08}, -1, (void*)&BsrFocusB, "the window, each turn"); Swap(A::FocusPause, {0x8b, 0x40, 0x44, 0x8b, 0x08}, -1, (void*)&BsrFocusC, "the window, for the pause");
    GameCodeHook(G(A::Lock2D), (void*)&Hk_Lock2D, (void**)&o_Lock2D, "a picture to be written"); GameCodeHook(G(A::Unlock2D), (void*)&Hk_Unlock2D, (void**)&o_Unlock2D, "a picture that was written");
    for (uint32_t a : A::Fatal) Swap(a, {0xc7, 0x05, 0, 0, 0, 0, 0x7b, 0, 0, 0}, -1, (void*)&BsrFatal, "fatal errors"); }

// ------------------------------------------------------------------ tests: "soundrace <ms>": the list moves as often as it can, first as in the game, then with the old piece kept
void EngineCall(void (*)()); static volatile LONG s_moves = 0; static DWORD s_until = 0;
static void MoveList() {      // in the game's own thread: exactly what making one more thing does when the list is full
    const DWORD t0 = GetTickCount(); UObj* l = LevelNow(); void* m = GV<void*>(A::Malloc); if (!l || !m) return; typedef void* (__thiscall* Re)(void*, uint32_t, uint32_t, uint32_t); Re re = (*(Re**)m)[3];
    for (int turns = 0; turns < 24 && GetTickCount() - t0 < 12 && GetTickCount() < s_until; ++turns) { uint32_t &d = l->At<uint32_t>(0x44); const int n = l->At<int>(0x48); int& most = l->At<int>(0x4c); g_listNow = d; const int want = most > n + 9000 ? n + 64 : most + 9000 + (int)(s_moves % 7) * 1024; void* r = re(m, d, want * 4, 8); if (!r) return; for (int i = 0; i < 60; ++i) YieldProcessor(); d = (uint32_t)(uintptr_t)r; most = want; InterlockedIncrement(&s_moves); } }
void SoundRace(FILE* f, int ms, bool risk) {      // (risk: also as the game does it. That ends the game within seconds.)
    UObj* l = LevelNow(); if (!l) { fprintf(f, "no level\n"); return; } fprintf(f, "the list: %d things, room for %d, at %08X\n", l->At<int>(0x48), l->At<int>(0x4c), l->At<uint32_t>(0x44));
    for (int kept = 0; kept < 3; ++kept) { if (kept == 1 && !risk) continue; InterlockedExchange(&g_listFree, kept == 1); s_asks = s_gone = s_other = 0; s_moves = 0; const int h = g_listHeld; InterlockedExchange(&bsrWatch, 2); s_until = GetTickCount() + ms; if (!kept) Sleep(ms); else while (GetTickCount() < s_until) { EngineCall(&MoveList); Sleep(1); } Sleep(50); InterlockedExchange(&bsrWatch, 0);
        fprintf(f, "%s: %ld moves, the sound asked %ld times (%ld from another thread, the last one %lu, the game's is %lu), %ld times what it was about to read was gone, %d old pieces kept\n", !kept ? "standing still" : kept == 1 ? "as in the game" : "with the old piece kept", s_moves, s_asks, s_other, s_who, g_mainThread, s_gone, g_listHeld - h); }
    InterlockedExchange(&g_listFree, 0); }
void CrashNote(FILE* f) { fprintf(f, "the list moved %d times since the start, %d old pieces kept; %d errors the engine calls fatal; %d pictures that were not there\n", g_listMoves, g_listHeld, g_fatal, g_noPicture); }
