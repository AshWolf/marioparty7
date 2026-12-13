#ifndef M729DLL_H
#define M729DLL_H

#include "game/mic.h"
#include "game/object.h"
#include "game/hu3d.h"
#include "game/sprite.h"
#include "dolphin.h"
#include "game/frand.h"
#include "game/mg/actman.h"
#include "humath.h"

typedef struct M729_AVOID_s M729_AVOID;
typedef struct M729_COM_s M729_COM;
typedef struct M729_PLAYER_s M729_PLAYER;
typedef struct M729_OBJ_s M729_OBJ;
typedef struct M729_OBJ2_s M729_OBJ2;
typedef struct M729_STAGE_s M729_STAGE;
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
    u8 unkE[0x2];
    s16 *mot; // 0x10
    s32 unk14; // 0x14
    s32 unk18; // 0x18
    s32 unk1C; // 0x1C
    s32 unk20; // 0x20
    HuVecF unk24; // 0x24
    HuVecF unk30; // 0x30
    float unk3C; // 0x3C
    float unk40; // 0x40
    float unk44; // 0x44
    s32 unk48; // 0x48
    M729_COM* com; // 0x4C
}; // M729_PLAYER size 0x50

struct M729_OBJ_s {
    MGACTOR *actor2; // 0x0
    MGACTOR *actor; // 0x4
    ANIMDATA *anim; // 0x8
    s16 idx; // 0xC
    s16 type; // 0xE
    s16 mdlId; // 0x10
    s16 mdlId2; // 0x12
    s16 mdlId3; // 0x14
    s16 mdlIdSub[2]; // 0x16
    u8 unk1A[0x2];
    s16 *mot; // 0x1C
    s32 flag; // 0x20
    float rot; // 0x24
    float rotOfs; // 0x28
    float rotVel; // 0x2C
    HuVecF basePos; // 0x30
    s32 timer; // 0x3C
    HuVecF dir; // 0x40
    HuVecF pos; // 0x4C
    s16 parMdl; // 0x58
    u8 unk5A[0x2];
    s32 unk5C; // 0x5C
}; // M729_OBJ size 0x60

struct M729_OBJ2_s {
    MGACTOR *actor; // 0x0
    ANIMDATA *anim; // 0x4
    s16 idx; // 0x8
    s16 type; // 0xA
    s16 mdlId; // 0xC
    u8 unkE[0x2];
    s16 *mot; // 0x10
    s16 mdlId2; // 0x14
    u8 unk16[0x2];
    s32 mode; // 0x18
    HuVecF start; // 0x1C
    HuVecF end; // 0x28
    HuVecF pos; // 0x34
    float rot; // 0x40
    HuVecF vel; // 0x44
    s32 timer; // 0x50
    s16 parMdl; // 0x54
    u8 unk56[0x6];
    s32 unk5C; // 0x5C
}; // M729_OBJ2 size 0x60

struct M729_STAGE_s {
    s16 mdlId[4]; // 0x0
    s16 mode; // 0x8
    s16 mdlIdA; // 0xA
    s16 *mot; // 0xC
    s16 mdlIdB; // 0x10
    s16 mdlIdC; // 0x12
    s32 flag; // 0x14
    float rot; // 0x18
    s32 wait; // 0x1C
    float rotVel; // 0x20
    s32 unk24; // 0x24
    MGACTOR *actor; // 0x28
}; // M729_STAGE size 0x2C

typedef struct M729_SEQ_s {
    s32 mode; // 0x0
    s32 time; // 0x4
    float scale[3]; // 0x8
    s16 motNo[3]; // 0x14
    u8 unk1A[0x2];
} M729_SEQ; // size 0x1C

struct M729_GAME_s {
    OMOBJMAN *objman; // 0x0
    s16 light[2]; // 0x4
    u8 unk8[0x4];
    HuVecF lightPos; // 0xC
    HuVecF lightDir; // 0x18
    GXColor lightColor; // 0x24
    OM_CAMERA_VIEW camera; // 0x28
    s16 mdlId[14]; // 0x44
    s16 charMot[4][6]; // 0x60
    s16 mot[8]; // 0x90
    s16 colMdlId[2]; // 0xA0
    M729_PLAYER player[4]; // 0xA4
    M729_PLAYER* unk1E4; // 0x1E4
    M729_PLAYER* unk1E8[3]; // 0x1E8
    M729_COM com[4]; // 0x1F4
    M729_STAGE stage; // 0x894
    M729_OBJ2 obj2[2]; // 0x8C0
    M729_OBJ obj[2]; // 0x980
    s32 mcInit; // 0xA40
    s16 ctxId; // 0xA44
    u8 unkA46[0x2];
    M729_SEQ seq; // 0xA48
    s32 winF; // 0xA64
}; // M729_GAME size 0xA68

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
