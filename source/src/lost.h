// What the Remaster lost, made anew out of its own textures
#pragma once
#include "engine.h"
int LostJob(const char* name);              // its number, or -1
bool LostHas(int job);                      // the player wants them, and this one is there
UObj* LostPicture(int job, UObj* by);       // as a texture of the game, for the level that thing belongs to
bool LostIs(UObj* t, int job);              // is it still that one?
void LostNewLevel(); void LostTick(); const char* LostStatus();
