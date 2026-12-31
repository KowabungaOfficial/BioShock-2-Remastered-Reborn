// "Textures: Original 2010", out of the player's own copy of that game
#pragma once
#include "engine.h"
#include <string>
void OriginalEarly(); void OriginalNewLevel(); void OriginalTexture(UObj* t); const char* OriginalStatus(); void OriginalSaid(FILE* f); std::wstring OriginalFile(const wchar_t* path); std::wstring OriginalLevel(const wchar_t* file);      // original.cpp: where that game is, and the large sizes of its textures
void WholeEarly(); void WholeNewLevel(); void WholeSaid(FILE* f); bool WholeOn(); bool WholeFrom(UObj* o);      // whole.cpp: is that choice on? does a thing hold what the original's file says?
void ProgramsEarly(); void ProgramsSaid(FILE* f); void ProgramsTree(UObj* o, bool then);      // programs.cpp: the programs for the graphics card its materials need
