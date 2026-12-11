#ifndef M729DLL_H
#define M729DLL_H

#include "REL/nomath.h"
#include "dolphin.h"
#include "game/frand.h"
#include "game/mg/actman.h"
#include "humath.h"

typedef struct M729_AVOID_s M729_AVOID;
typedef struct M729_COM_s M729_COM;
typedef struct M729_PLAYER_s M729_PLAYER;
typedef struct M729_OBJ_s M729_OBJ;
typedef struct M729_OBJ2_s M729_OBJ2;
typedef struct M729_GAME_s M729_GAME;


struct M729_AVOID_s {
    u16 bit; // 0x0
    u8 unk2[0x2];
    float angle; // 0x4
    float range; // 0x8
    float min; // 0xC
    float max; // 0x10
}; // M729_AVOID size 0x14

struct M729_COM_s {
    s32 type; // 0x0
    s32 dif; // 0x4
    M729_PLAYER* player; // 0x8
    s32 stkX; // 0xC
    s32 stkY; // 0x10
    s32 oldStkX; // 0x14
    s32 oldStkY; // 0x18
    s32 btnDown; // 0x1C
    s32 btn; // 0x20
    s32 count; // 0x24
    s32 avoidNum; // 0x28
    M729_AVOID avoid[16]; // 0x2C
    s32 unk16C; // 0x16C
    s32 unk170; // 0x170
    s32 unk174; // 0x174
    s32 mode; // 0x178
    float angle; // 0x17C
    s32 stkOn; // 0x180
    s32 state; // 0x184
    s32 unk188; // 0x188
    s32 timer; // 0x18C
    s32 wanderTime; // 0x190
    u8 unk194[0x4];
    float unk198; // 0x198
    HuVecF target; // 0x19C
}; // M729_COM size 0x1A8

struct M729_PLAYER_s {
    MGPLAYER* mgp; // 0x0
    s16 no; // 0x4
    s16 charNo; // 0x6
    s32 padNo; // 0x8
    s16 mdlId; // 0xC
    u8 unkE[0x3A];
    s32 unk48; // 0x48
    M729_COM* com; // 0x4C
}; // M729_PLAYER size 0x50

struct M729_OBJ_s {
    u8 unk0[0xE];
    s16 type; // 0xE
    u8 unk10[0x14];
    float unk24; // 0x24
    float unk28; // 0x28
    u8 unk2C[0x14];
    HuVecF dir; // 0x40
    HuVecF pos; // 0x4C
    u8 unk58[0x8];
}; // M729_OBJ size 0x60

struct M729_OBJ2_s {
    u8 unk0[0xA];
    s16 type; // 0xA
    u8 unkC[0x28];
    HuVecF pos; // 0x34
    float rot; // 0x40
    u8 unk44[0x1C];
}; // M729_OBJ2 size 0x60

struct M729_GAME_s {
    u8 unk0[0xA4];
    M729_PLAYER player[4]; // 0xA4
    M729_PLAYER* unk1E4; // 0x1E4
    M729_PLAYER* unk1E8[3]; // 0x1E8
    M729_COM com[4]; // 0x1F4
    u8 unk894[0x18];
    float unk8AC; // 0x8AC
    u8 unk8B0[0x10];
    M729_OBJ2 obj2[2]; // 0x8C0
    M729_OBJ obj[2]; // 0x980
}; // M729_GAME size 0xA40

s32 fn_1_6FE8(M729_GAME *game, s32 type);

void fn_1_9328(M729_GAME *game, M729_COM *com);
void fn_1_9370(M729_GAME *game);
void fn_1_94CC(M729_COM *com, s32 stkX, s32 stkY);
void fn_1_94D8(M729_COM *com, float angle);
void fn_1_95A4(M729_COM *com, float angle);
void fn_1_95B4(M729_COM *com, HuVecF pos);
void fn_1_969C(M729_COM *com);
void fn_1_96A8(M729_COM *com, s32 value);
void fn_1_96BC(M729_COM *com);
s32 fn_1_9890(M729_COM *com);
float fn_1_98C0(float angle);
void fn_1_9918(M729_COM *com);
void fn_1_9C58(M729_GAME *game, M729_COM *com);
void fn_1_9CC4(M729_COM *com, s16 bit, float angle, float range);
void fn_1_9E34(M729_GAME *game, M729_COM *com);
void fn_1_A5DC(M729_GAME *game, M729_COM *com);
void fn_1_A900(M729_GAME *game, M729_COM *com);
void fn_1_B468(M729_GAME *game, M729_COM *com);
s32 fn_1_BDA8(M729_COM *com, u16 mask);
void fn_1_BE10(M729_COM *com, u16 mask);
s32 fn_1_BE68(M729_COM *com, float angle, float *out, u16 mask);
s32 fn_1_C140(float angle, float min, float max);
s32 fn_1_C1AC(M729_GAME *game, M729_COM *com, HuVecF *out);
void fn_1_C36C(M729_GAME *game, M729_COM *com);
void fn_1_C3F8(M729_GAME *game, M729_COM *com);
s32 fn_1_C9CC(M729_GAME *game);
void fn_1_CA34(M729_GAME *game, M729_COM *com);
void fn_1_D4F4(M729_GAME *game, M729_COM *com);
void fn_1_DB1C(M729_GAME *game, M729_COM *com);
void fn_1_DC44(M729_GAME *game, M729_COM *com);

#endif
