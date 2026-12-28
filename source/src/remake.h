// What the Remaster lost, made anew out of the Remaster's own textures. Nothing of the game of 2010 is in here or needed: the recipes (remake.inc) hold steps, sizes and average colors. What is made stays on the player's PC.
#pragma once
#include <stdint.h>
#include <stdio.h>
#include <string>
#include <vector>
namespace remake {
struct Paths { std::wstring game; FILE* (*open)(const std::wstring&); void (*say)(const std::string&); volatile long* stop; };
struct Source { const char *key, *from; int w, h, form; };      // a picture of the Remaster. form: 3 DXT1, 7 DXT3, 8 DXT5
struct Recipe { const char* name; int w, h, out; const char* steps; };      // out: 3 without alpha, 8 with. steps: see remake.cpp
struct Picture { int w = 0, h = 0, levels = 0; bool alpha = false; std::vector<uint8_t> data; };      // DXT1, or DXT5 with alpha, all sizes down to 4 one after the other
bool Make(const Paths& p, const Source* s, int n, const Recipe& r, bool (*done)(const char* name, const Picture&));
bool Save(FILE* f, const Picture& p); bool Load(FILE* f, Picture& p);
}
