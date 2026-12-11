#ifndef M710DLL_H
#define M710DLL_H

#include "string.h"
#include "dolphin.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/mg/seqman.h"
#include "game/mg/score.h"

typedef struct M710_PARTICLE_s {
    HU3D_MODELID mdlId;
    s16 num;
    void *work;
    s16 unk8;
    s16 unkA;
    float unkC;
    float unk10;
    s32 unk14;
} M710_PARTICLE;

typedef struct M710_PLAYER_s {
    s32 unk0;
    s32 charNo;
    u8 unk8[8];
    HU3D_MODELID mdlId;
    u8 unk12[0x16];
    HuVecF pos;
    u8 unk34[0x18];
    HuVecF unk4C;
    u8 unk58[0x2A];
    HU3D_MODELID unk82;
    HU3D_MODELID unk84;
    s16 unk86;
    s32 score;
    s32 unk8C;
    MGSCORE *scoreP;
    u8 unk94[0x28];
    s32 unkBC;
    s32 mode;
} M710_PLAYER;

typedef struct M710_GAME_s {
    s32 mode;
    s32 unk4[3];
    s32 state;
} M710_GAME;

typedef struct M710_HOOKDATA_s {
    HuVecF pos[10];
    float dist[10][10];
} M710_HOOKDATA;

typedef struct M710_SE_s {
    s32 num;
    float x[3];
    float z[3];
    s32 seId;
} M710_SE;

extern M710_PARTICLE lbl_1_bss_9B0;
extern M710_SE lbl_1_bss_5C[4];
extern OMOBJMAN *lbl_1_bss_F8;
extern OMOBJ *lbl_1_bss_F4;
extern OMOBJ *lbl_1_bss_E0[4];
extern OMOBJ *lbl_1_bss_9D0;
extern OMOBJ *lbl_1_bss_9C8;
extern s32 lbl_1_bss_58;
extern s32 lbl_1_bss_4;
extern HuVecF lbl_1_data_3BC;
extern OMOBJ *lbl_1_bss_A54;
extern s16 lbl_1_bss_9D8;
extern M710_HOOKDATA lbl_1_data_5A8;
extern s16 lbl_1_data_7B0;
extern HuVecF lbl_1_bss_9DC[10];
extern OMOBJ *lbl_1_bss_100;
extern HuVecF lbl_1_bss_104[185];

#define M710SeAdd(se, posX, posZ)               \
    if ((se)->num < 3) {                          \
        (se)->x[(se)->num] = (posX);              \
        (se)->z[(se)->num] = (posZ);              \
        (se)->num++;                              \
    }

void fn_1_5FAC(void);

void fn_1_601C(void);
void fn_1_61FC(void);
void fn_1_6240(s32 parManId, s16 time);
void fn_1_63E4(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);

void fn_1_6634(OMOBJ *obj);
void fn_1_681C(OMOBJ *obj);
void fn_1_6E4C(void);
void fn_1_6EBC(OMOBJ *obj);
void fn_1_72FC(OMOBJ *obj);
void fn_1_7544(OMOBJ *obj);
void fn_1_7F08(void);
void fn_1_7108(OMOBJ *obj);
void fn_1_728C(void);

#endif
