#ifndef M766DLL_H
#define M766DLL_H

#include "math.h"
#include "string.h"
#include "dolphin.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/mic.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"
#include "game/wipe.h"
#include "game/mg/actman.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"

typedef struct M766_PLAYER_s M766_PLAYER;
typedef struct M766_WORK_s M766_WORK;
typedef struct M766_EFFECT_s M766_EFFECT;
typedef struct M766_STAGE_s M766_STAGE;
typedef struct M766_CAMERA_s M766_CAMERA;

typedef struct M766_EFFWORK_s {
    u32 flag; // 0x0
    GXColor color; // 0x4
    GXColor colorEnd; // 0x8
    HuVecF vel; // 0xC
    HuVecF decay; // 0x18
    float gravity; // 0x24
    float unk28; // 0x28
    float scaleSpeed; // 0x2C
    float alphaSpeed; // 0x30
    float colorSpeed; // 0x34
} M766_EFFWORK; // size 0x38

typedef struct M766_PAD_s {
    M766_PLAYER *player; // 0x0
    s32 type; // 0x4
    s16 dif; // 0x8
    s16 mode; // 0xA
    u8 unkC[0x4];
    s32 time; // 0x10
    u8 unk14[0x4];
    s16 wait; // 0x18
    u8 unk1A[0x2];
    float target; // 0x1C
    u8 unk20[0x10];
    s32 near; // 0x30
    u8 unk34[0x8];
    s32 stkX; // 0x3C
    s32 stkY; // 0x40
    s32 btn; // 0x44
    s32 btnDown; // 0x48
} M766_PAD; // size 0x4C

struct M766_PLAYER_s {
    M766_WORK *work; // 0x0
    s16 mode; // 0x4
    s16 subMode; // 0x6
    s32 modeTime; // 0x8
    s32 time; // 0xC
    struct MgPlayer_s *mgPlayer; // 0x10
    s16 no; // 0x14
    u8 unk16[0x2];
    s32 charNo; // 0x18
    s16 mdlId; // 0x1C
    s16 motId[15]; // 0x1E
    HuVecF *pos; // 0x3C
    HuVecF *rot; // 0x40
    s16 motNoNext; // 0x44
    s16 motNo; // 0x46
    s32 motLoop; // 0x48
    u8 unk4C[0x10];
    s32 unk5C; // 0x5C
    HuVecF *unk60; // 0x60
    float *unk64; // 0x64
    s16 unk68; // 0x68
    u8 unk6A[0x2];
    s32 unk6C; // 0x6C
    s32 unk70; // 0x70
    s32 unk74; // 0x74
    u8 unk78[0x10];
    u8 unk88[0x4]; // 0x88
    s32 unk8C; // 0x8C
    u8 unk90[0x4C];
    s16 mdlIdDC; // 0xDC
    u8 unkDE[0x2];
}; // M766_PLAYER size 0xE0


// size 0x44



struct M766_CAMERA_s {
    M766_WORK *work; // 0x0
    s32 cameraBit; // 0x4
    s16 unk8; // 0x8
    u8 unkA[0x2];
    HuVecF unkC; // 0xC
    HuVecF unk18; // 0x18
    HuVecF unk24; // 0x24
    HuVecF unk30; // 0x30
    HuVecF unk3C; // 0x3C
    HuVecF unk48; // 0x48
    HuVecF unk54; // 0x54
    HuVecF unk60; // 0x60
    HuVecF unk6C; // 0x6C
    float unk78; // 0x78
    float unk7C; // 0x7C
    float unk80; // 0x80
    s32 unk84; // 0x84
    s32 unk88; // 0x88
    u16 unk8C; // 0x8C
    u8 unk8E[0x2];
    s32 unk90; // 0x90
    float unk94; // 0x94
    float unk98; // 0x98
    float unk9C; // 0x9C
    float unkA0; // 0xA0
}; // M766_CAMERA size 0xA4

typedef struct M766_EFFOBJ_s {
    u8 unk0[0x4];
    s16 mode; // 0x4
    u8 unk6[0x2];
    s32 time; // 0x8
    u8 unkC[0x8];
    s32 unk14; // 0x14
    u8 unk18[0x18];
    s32 unk30; // 0x30
    float unk34; // 0x34
    u8 unk38[0x40];
} M766_EFFOBJ; // size 0x78

struct M766_EFFECT_s {
    M766_WORK *work; // 0x0
    s16 unk4; // 0x4
    u8 unk6[0x2];
    s32 unk8; // 0x8
    u8 unkC[0x24];
    s16 mdlId30; // 0x30
    u8 unk32[0x2];
    s16 mdlId34; // 0x34
    u8 unk36[0x16];
    s16 mdlId4C; // 0x4C
    s16 mdlId4E; // 0x4E
    u8 unk50[0x4];
    M766_EFFOBJ obj[16]; // 0x54
    u8 unk7D4[0x534];
}; // M766_EFFECT size 0xD08

struct M766_STAGE_s {
    M766_WORK *work; // 0x0
    s32 time; // 0x4
    float speed; // 0x8
    s16 mdlIdA[12]; // 0xC
    s16 mdlIdB[18]; // 0x24
    s16 mdlId0; // 0x48
    s16 mdlId1; // 0x4A
    s16 mdlId2[2]; // 0x4C
    float unk50; // 0x50
    s16 mdlId5; // 0x54
    s16 motId[10]; // 0x56
    u8 unk6A[0x2];
    HuVecF unk6C; // 0x6C
    float unk78; // 0x78
    s16 mdlId3[2]; // 0x7C
    float unk80; // 0x80
    s32 unk84; // 0x84
}; // M766_STAGE size 0x88

struct M766_WORK_s {
    OMOBJMAN *objman; // 0x0
    u8 unk4[0x4];
    s16 mode; // 0x8
    u8 unkA[0x2];
    s32 unkC; // 0xC
    s16 unk10; // 0x10
    u8 unk12[0x2];
    s32 unk14; // 0x14
    s32 mesId; // 0x18
    s32 bgmNo; // 0x1C
    s32 seNo; // 0x20
    s16 lightId; // 0x24
    u8 unk26[0x2];
    M766_PLAYER player[1]; // 0x28
    M766_EFFECT effect; // 0x108
    M766_STAGE stage; // 0xE10
    M766_CAMERA camera; // 0xE98
    HuVecF unkF3C; // 0xF3C
    s32 unkF48; // 0xF48
    s32 unkF4C; // 0xF4C
    s32 unkF50; // 0xF50
    s16 colList[8]; // 0xF54
    s16 colNum; // 0xF64
    u8 unkF66[0x2];
    s32 unkF68; // 0xF68
}; // M766_WORK size 0xF6C

extern M766_WORK *lbl_1_bss_0;
extern OMOBJMAN *lbl_1_bss_4;





void fn_1_E8(s16 mode, s16 frameNo);
void fn_1_180(s16 mode, s16 frameNo);
void fn_1_1DC(s16 mode, s16 frameNo);
void fn_1_248(s16 mode, s16 frameNo);
void fn_1_2CC(s16 mode, s16 frameNo);
void fn_1_36C(s16 mode, s16 frameNo);
void fn_1_3C8(s16 mode, s16 frameNo);
void fn_1_4AC(s16 mode, s16 frameNo);
void fn_1_500(s16 mode, s16 frameNo);
void fn_1_5A4(s16 mode, s16 frameNo);
s32 fn_1_5EC(int seNo);
void fn_1_614(int seNo);
void fn_1_63C(int seNo, s32 speed);
void fn_1_66C(int seNo, s16 pan);
void fn_1_69C(int seNo, s16 vol);
void fn_1_6CC(Vec *pos, Vec *heading, float sndDist, float sndSpeed, float startDis, float frontSurDis, float backSurDis);
s32 fn_1_724(s16 streamId);
void fn_1_74C(s32 streamNo, s32 speed);
void fn_1_77C(void);
s32 fn_1_79C(s16 streamId);
s32 fn_1_7C4(s16 streamId);
s32 fn_1_7EC(s16 streamId, s16 chanNo);
void fn_1_81C(int seNo, HuVecF *pos, s32 vol, s32 pan);
void fn_1_9C4(M766_WORK *work, OMOBJMAN *objman);
void fn_1_C80(M766_WORK *work);
s32 fn_1_D28(M766_WORK *work, s32 arg1);
s32 fn_1_FDF8(M766_WORK *work);

void fn_1_186C(M766_EFFECT *effect, M766_WORK *work);
void fn_1_2034(M766_EFFECT *effect);
void fn_1_213C(M766_EFFECT *effect);
void fn_1_7A2C(M766_PLAYER *player);

void fn_1_6078(M766_CAMERA *camera, M766_WORK *work);
void fn_1_61CC(M766_CAMERA *camera, s32 cameraBit);
void fn_1_629C(M766_CAMERA *camera);
void fn_1_62CC(M766_CAMERA *camera);
void fn_1_6628(M766_CAMERA *camera);
void fn_1_67D4(M766_CAMERA *camera, s32 time, float a, float b, float c);
void fn_1_6800(M766_CAMERA *camera);
void fn_1_5160(M766_STAGE *model, M766_WORK *work);
void fn_1_5940(M766_STAGE *model);
void fn_1_5A4C(M766_STAGE *model);
void fn_1_12054(s16 cameraBit, HuVecF *pos);
s16 fn_1_123BC(s16 cameraBit, float x, float y, float z, float scale, M766_EFFWORK *param);
void fn_1_12664(void);
void fn_1_128D0(void);
void fn_1_12AF8(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
s32 fn_1_110A4(M766_WORK *work);
void fn_1_11E30(M766_WORK *work);
void fn_1_11F70(void);
void fn_1_11FC0(void);
void fn_1_FB0C(M766_WORK *work);
void fn_1_10FF8(M766_WORK *work);
s32 fn_1_11050(M766_WORK *work);
void fn_1_D1A8(void *pad, M766_PLAYER *player);
void fn_1_D29C(void *pad);
void fn_1_7644(M766_PLAYER *player, s32 no, M766_WORK *work);
void fn_1_79E4(M766_PLAYER *player);
void fn_1_9AE0(M766_PLAYER *player, s32 spawn, s16 motNo);
void fn_1_9C1C(HuVecF *pos, s16 cameraBit, HuVecF *out);
void fn_1_A164(s16 mdlId, float alpha);
#endif
