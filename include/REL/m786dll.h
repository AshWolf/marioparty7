#ifndef M786DLL_H
#define M786DLL_H

#include "REL/nomath.h"
#include "dolphin.h"
#include "game/frand.h"
#include "game/mg/actman.h"
#include "humath.h"

typedef struct M786_AVOID_s {
    u16 bit; // 0x0
    u8 unk2; // 0x2
    u8 unk3; // 0x3
    float angle; // 0x4
    float range; // 0x8
    float min; // 0xC
    float max; // 0x10
} M786_AVOID; // size 0x14

typedef struct M786_PLAYER_s {
    MGPLAYER *mgp; // 0x0
    u8 unk4[0x18];
    s32 unk1C; // 0x1C
} M786_PLAYER;

typedef struct M786_COM_s {
    s32 unk0; // 0x0
    M786_PLAYER *player; // 0x4
    s32 stkX; // 0x8
    s32 stkY; // 0xC
    s32 oldStkX; // 0x10
    s32 oldStkY; // 0x14
    s32 btnDown; // 0x18
    s32 btn; // 0x1C
    s32 count; // 0x20
    s32 ground; // 0x24
    s32 unk28; // 0x28
    s32 unk2C; // 0x2C
    s32 mode; // 0x30
    float angle; // 0x34
    s32 stkOn; // 0x38
    M786_AVOID avoid[32]; // 0x3C
    s32 avoidNum; // 0x2BC
    s32 state; // 0x2C0
    s32 unk2C4; // 0x2C4
    s32 unk2C8; // 0x2C8
    HuVecF target; // 0x2CC
    s32 unk2D8; // 0x2D8
    s32 unk2DC; // 0x2DC
    s32 unk2E0; // 0x2E0
    s32 unk2E4; // 0x2E4
} M786_COM;

typedef struct M786_OBJ_s {
    u8 unk0[0xC];
    s32 type; // 0xC
    s32 state; // 0x10
    u8 unk14[0x4];
    HuVecF pos; // 0x18
    u8 unk24[0x4];
    float rot; // 0x28
    u8 unk2C[0x3C];
} M786_OBJ; // size 0x68

typedef struct M786_OBJ2_s {
    u8 unk0[0x1C];
    HuVecF pos; // 0x1C
    u8 unk28[0x18];
    s32 type; // 0x40
    u8 unk44[0x10];
} M786_OBJ2; // size 0x54

typedef struct M786_SUB_s {
    u8 unk0[0x14];
    s32 mode; // 0x14
    u8 unk18[0x8];
    float unk20; // 0x20
} M786_SUB; // size 0x24

typedef struct M786_GAME_s {
    u8 unk0[0x140];
    s32 unk140; // 0x140
    s32 unk144; // 0x144
    u8 unk148[0x58];
    M786_SUB sub; // 0x1A0
    u8 unk1C4[0x214];
    M786_OBJ obj[12]; // 0x3D8
    M786_OBJ2 obj2[4]; // 0x8B8
    u8 unkA08[0x24];
    s32 unkA2C; // 0xA2C
} M786_GAME;

#endif
