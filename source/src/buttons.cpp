// The prompts' buttons. The game has one picture for every button of an Xbox controller; where it would show one of these, it gets the
// mod's picture of the button that does that job on the controller in the player's hands, after any change of the layout.
#include "gfx.h"
#include "buttons_png.h"
#include <SDL3/SDL.h>
#include <unordered_map>
#include <mutex>
int PadStyleShown(); int PadButtonFor(int job);
static std::unordered_map<ID3D11Resource*, int> s_tex; static std::unordered_map<ID3D11ShaderResourceView*, int> s_srv; static std::mutex s_m; static ID3D11ShaderResourceView* s_pic[4][23][5]; static bool s_tried[4][23][5]; static volatile LONG s_any = 0;
static thread_local int s_next = -1;      // the film's picture whose texture is being made right now is this button
// The job of a picture of the films, from its pixels: 0 to 15 a button, 16 the whole direction pad, 17 and 18 the sticks. +32: the picture has room beside the direction pad for a long arrow.
static uint32_t Hash(const uint8_t* p, uint32_t n) { uint32_t a = 2166136261u; for (uint32_t x = 0; x < n; ++x) a = (a ^ p[x]) * 16777619u; return a; }
#include "buttons_known.inc"
int ButtonOf(const uint8_t* p, uint32_t w, uint32_t h, uint32_t n) { if (!p || n != w * h * 4 || !((w == 64 && h == 64) || (w == 66 && h == 80) || (w == 80 && h == 66))) return -1; const uint32_t k = Hash(p, n); for (auto& q : kKnown) if (q.hash == k || q.bgra == k) return q.job; if (g_cfg.dbgLog) Log("Texture %ux%u hash %08x of a film is no button", w, h, k); return -1; }
void ButtonNext(int job) { s_next = job; }
void ButtonTexture(ID3D11Texture2D* t, const D3D11_TEXTURE2D_DESC* q, const D3D11_SUBRESOURCE_DATA*) {
    if (!s_any && s_next < 0) return; std::lock_guard<std::mutex> l(s_m); if (!s_tex.empty()) s_tex.erase(t); if (s_next >= 0 && (q->Width == 64 || q->Width == 66 || q->Width == 80)) { s_tex[t] = s_next; InterlockedExchange(&s_any, 1); } }
void ButtonView(ID3D11Resource* t, ID3D11ShaderResourceView* v) { if (!s_any) return; std::lock_guard<std::mutex> l(s_m); s_srv.erase(v); auto i = s_tex.find(t); if (i != s_tex.end()) s_srv[v] = i->second; }
// b: the button; at: 0 a square picture, 1 to 4 one with room above, below, to the left or to the right of the square
static ID3D11ShaderResourceView* Picture(ID3D11Device* d, ID3D11DeviceContext* c, int style, int b, int at) {
    if (s_tried[style][b][at]) return s_pic[style][b][at]; s_tried[style][b][at] = true; const uint32_t* w = kButtonAt[style][b]; SDL_Surface* a = SDL_LoadPNG_IO(SDL_IOFromConstMem(kButtonPng + w[0], w[1]), true); SDL_Surface* s = a ? SDL_ConvertSurface(a, SDL_PIXELFORMAT_RGBA32) : nullptr; if (a) SDL_DestroySurface(a); if (!s) { Log("A button's picture could not be read: %s", SDL_GetError()); return nullptr; }
    if (at && s->w == s->h) { const int k = s->w / 64; if (SDL_Surface* o = SDL_CreateSurface((at > 2 ? 80 : 66) * k, (at > 2 ? 66 : 80) * k, SDL_PIXELFORMAT_RGBA32)) { SDL_ClearSurface(o, 0, 0, 0, 0); SDL_SetSurfaceBlendMode(s, SDL_BLENDMODE_NONE); SDL_Rect r = {at == 3 ? 16 * k : at == 4 ? 0 : k, at == 1 ? 16 * k : at == 2 ? 0 : k, s->w, s->h}; SDL_BlitSurface(s, nullptr, o, &r); SDL_DestroySurface(s); s = o; } }
    SDL_PremultiplySurfaceAlpha(s, false); D3D11_TEXTURE2D_DESC q = {(UINT)s->w, (UINT)s->h, 0, 1, DXGI_FORMAT_R8G8B8A8_UNORM, {1, 0}, D3D11_USAGE_DEFAULT, D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET, 0, D3D11_RESOURCE_MISC_GENERATE_MIPS}; const bool was = g_mine; g_mine = true; ID3D11Texture2D* t = nullptr;
    if (SUCCEEDED(d->CreateTexture2D(&q, nullptr, &t))) { c->UpdateSubresource(t, 0, nullptr, s->pixels, s->pitch, 0); if (SUCCEEDED(d->CreateShaderResourceView(t, nullptr, &s_pic[style][b][at]))) c->GenerateMips(s_pic[style][b][at]); t->Release(); } g_mine = was; SDL_DestroySurface(s); return s_pic[style][b][at]; }
ID3D11ShaderResourceView* ButtonSwap(ID3D11DeviceContext* c, ID3D11ShaderResourceView* v) {
    if (!s_any || !v || !g_cfg.pad) return v; int job; { std::lock_guard<std::mutex> l(s_m); auto i = s_srv.find(v); if (i == s_srv.end()) return v; job = i->second; } const int at = job & 32 ? (job & 31) - 11 : 0; job &= 31; int b = job > 15 ? job : PadButtonFor(job); if (at && b == job) b += 7; ID3D11ShaderResourceView* p = Picture(g_dev, c, PadStyleShown(), b, at); return p ? p : v; }
