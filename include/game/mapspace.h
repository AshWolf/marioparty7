#ifndef _GAME_MAPSPACE_H
#define _GAME_MAPSPACE_H

// Based on Mario Party 4's include/game/mapspace.h (mariopartyrd/marioparty4, CC0),
// with Mario Party 6 type names; signatures match mariopartyrd/marioparty6's
// src/game/mapspace.c. Hitcheck_* and AppendAddXZ are static in Mario Party 7.

#include "game/hsfformat.h"
#include "game/object.h"
#include "humath.h"

#include "dolphin.h"

void MapWall(float arg0, float arg1, float arg2, float arg3);
void MapWallCheck(float *arg0, float *arg1, HSF_MAPATTR *arg2);
float MapPos(float arg0, float arg1, float arg2, float arg3, HuVecF *arg4);
void CharRotInv(Mtx arg0, Mtx arg1, HuVecF *arg2, OMOBJ *arg3);

extern Mtx MapMT;
extern Mtx MapMTR;
extern float AddX;
extern float AddZ;
extern s32 nMap;
extern s32 nChar;
extern s32 HitFaceCount;
extern OMOBJ *MapObject[16];

#endif
