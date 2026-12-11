#ifndef M789DLL_H
#define M789DLL_H

#include "string.h"
#include "dolphin.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/mg/seqman.h"

typedef struct M789_CAMERA_s {
    s32 bit;
    float fov;
    float near;
    float far;
    float aspect;
    float vpX;
    float vpY;
    float vpW;
    float vpH;
    float vpNear;
    float vpFar;
    HuVecF center;
    HuVecF rot;
    float zoom;
} M789_CAMERA;

typedef struct M789_CAMERA_WORK_s {
    M789_CAMERA *cam;
    s16 unk4;
    s16 unk6;
} M789_CAMERA_WORK;

typedef struct M789_CAMERA_POS_s {
    HuVecF pos;
    HuVecF up;
    HuVecF target;
} M789_CAMERA_POS;

typedef struct M789_SE_s {
    s32 num;
    float x[3];
    float y[3];
    s32 seNo;
} M789_SE;

#define M789_SE_ADD(no, px, py)                                    \
    if (lbl_1_bss_7C[no].num < 3) {                                 \
        lbl_1_bss_7C[no].x[lbl_1_bss_7C[no].num] = (px);             \
        lbl_1_bss_7C[no].y[lbl_1_bss_7C[no].num] = (py);             \
        lbl_1_bss_7C[no].num++;                                     \
    }

typedef struct M789_PLAYER_s {
    u8 unk0[8];
    s32 charNo;
    u8 unkC[0xC];
    s16 mdl;
    u8 unk1A[0x90 - 0x1A];
    s32 unk90;
    u8 unk94[0xCC - 0x94];
    s16 light;
    u8 unkCE[0x10C - 0xCE];
} M789_PLAYER;

typedef struct M789_STAGE_s {
    s16 mdl[2];
} M789_STAGE;

typedef struct M789_PROP_s {
    s16 mdl[3];
    s16 mot[2];
    s16 curMot;
    HuVecF pos;
    HuVecF rot;
    HuVecF end;
    HuVecF bezier[4];
    s16 bzTime;
    s16 bzMax;
    HuVecF target;
    Quaternion quatStart;
    Quaternion quatEnd;
    s16 rotTime;
    s16 rotMax;
    s32 bzF;
    s32 rotF;
    s16 time;
    s16 maxTime;
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
    s32 mode;
} M789_PROP;

extern M789_PLAYER *lbl_1_bss_8;
extern s32 lbl_1_bss_4C;
extern OMOBJMAN *lbl_1_bss_54;
extern M789_SE lbl_1_bss_7C[8];
extern OMOBJ *lbl_1_bss_234[8];
extern s16 lbl_1_bss_260;
extern OMOBJ *lbl_1_bss_264;
extern OMOBJ *lbl_1_bss_268;

void fn_1_A0(HuVecF *p0, HuVecF *p1, HuVecF *p2, HuVecF *p3, float t, HuVecF *out);

s16 fn_1_5540(HU3D_MODELID modelId);
s16 fn_1_5624(HU3D_MODELID modelId);
void fn_1_5708(HU3D_MODELID modelId, HU3D_LLIGHTID lightId);
extern OMOBJ *lbl_1_bss_258;

extern OM_CAMERA_VIEW lbl_1_data_838[5];
extern M789_CAMERA_POS lbl_1_data_8C4[5];

#endif
