#ifndef M740DLL_H
#define M740DLL_H

#include "math.h"
#include "string.h"
#include "dolphin.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/mg/actman.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "game/wipe.h"

typedef struct M740_MAIN_s {
    u8 unk0[8];
    s16 time; // 0x08
    u8 unkA[2];
} M740_MAIN; // size 0xC

typedef struct M740_CAMERA_s {
    HuVecF pos[2]; // 0x00
    HuVecF target[2]; // 0x18
    HuVecF center[2]; // 0x30
    float z[2]; // 0x48
    float zoom[2]; // 0x50
    s32 time; // 0x58
} M740_CAMERA; // size 0x5C

#endif
