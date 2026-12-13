#ifndef M767DLL_H
#define M767DLL_H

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


typedef struct M767_CAMERA_s M767_CAMERA;
typedef struct M767_WORK_s M767_WORK;

typedef struct M767_EFFWORK_s {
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
} M767_EFFWORK; // size 0x38

typedef struct M767_STAGESUB_s {
    struct M767_STAGE_s *stage; // 0x0
    u16 mode; // 0x4
    s16 time; // 0x6
    s16 unk8; // 0x8
    s16 mdlIdA; // 0xA
    s16 mdlIdB; // 0xC
    u8 unkE[0x2];
    s32 unk10; // 0x10
    HuVecF pos; // 0x14
    HuVecF rot; // 0x20
    float vel; // 0x2C
} M767_STAGESUB; // size 0x30

typedef struct M767_STAGEOBJ_s {
    struct M767_STAGE_s *stage; // 0x0
    u16 mode; // 0x4
    s16 time; // 0x6
    s16 idx; // 0x8
    s16 mdlIdA; // 0xA
    u8 unkC[0x2];
    s16 mdlIdB; // 0xE
    s16 mdlIdC; // 0x10
    u8 unk12[0x2];
    HuVecF pos; // 0x14
    HuVecF rot; // 0x20
    float vel; // 0x2C
    s16 no; // 0x30
    u8 unk32[0x2];
} M767_STAGEOBJ; // size 0x34

typedef struct M767_STAGE_s {
    M767_WORK *work; // 0x0
    s16 unk4; // 0x4
    u8 unk6[0x2];
    s32 unk8; // 0x8
    s16 mdlId0; // 0xC
    s16 mdlId1; // 0xE
    u8 unk10[0x8];
    s16 mdlId2[2]; // 0x18
    M767_STAGESUB sub; // 0x1C
    M767_STAGEOBJ obj[5]; // 0x4C
} M767_STAGE; // size 0x150

typedef struct M767_COM_s {
    struct M767_PLAYER_s *player; // 0x0
    s32 type; // 0x4
    s16 dif; // 0x8
    u8 unkA[0x2];
    s32 padNo; // 0xC
    s16 unk10; // 0x10
    u8 unk12[0x2];
    s32 unk14; // 0x14
    u8 unk18[0x6];
    s16 unk1E; // 0x1E
    s32 unk20[5]; // 0x20
    float unk34; // 0x34
    float unk38; // 0x38
    s32 stkX; // 0x3C
    s32 stkY; // 0x40
    s32 unk44; // 0x44
    s32 btn; // 0x48
} M767_COM; // size 0x4C

typedef struct M767_PLAYER_s {
    M767_WORK *work; // 0x0
    u16 unk4; // 0x4
    u16 unk6; // 0x6
    s16 unk8; // 0x8
    s16 unkA; // 0xA
    s32 unkC; // 0xC
    s16 unk10; // 0x10
    u8 unk12[0x2];
    s32 charNo; // 0x14
    s32 grpNo; // 0x18
    OMOBJ *obj; // 0x1C
    s16 mdlId; // 0x20
    s16 motId[17]; // 0x22
    float height; // 0x44
    M767_COM com; // 0x48
    float unk94; // 0x94
    float unk98; // 0x98
    s16 unk9C; // 0x9C
    s16 motNo; // 0x9E
    s32 unkA0; // 0xA0
    HuVecF pos; // 0xA4
    HuVecF unkB0; // 0xB0
    HuVecF rot; // 0xBC
    float unkC8; // 0xC8
    float unkCC; // 0xCC
    s32 unkD0; // 0xD0
    s32 unkD4; // 0xD4
    s32 unkD8; // 0xD8
    s32 unkDC; // 0xDC
    s16 mdlId2; // 0xE0
    s16 unkE2; // 0xE2
    M767_STAGEOBJ *stageObj; // 0xE4
    s32 unkE8; // 0xE8
} M767_PLAYER; // size 0xEC

typedef struct M767_MODEL_s {
    M767_WORK *work; // 0x0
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
} M767_MODEL; // size 0x88

struct M767_CAMERA_s {
    M767_WORK *work; // 0x0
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
}; // M767_CAMERA size 0xA4

struct M767_WORK_s {
    OMOBJMAN *objman; // 0x0
    u8 unk4[0x4];
    s16 mode; // 0x8
    u8 unkA[0x2];
    s32 time; // 0xC
    s16 unk10; // 0x10
    u8 unk12[0x2];
    s32 unk14; // 0x14
    s32 mesId; // 0x18
    s32 bgmNo; // 0x1C
    s32 seNo; // 0x20
    s16 lightId; // 0x24
    u8 unk26[0x2];
    M767_PLAYER player[1]; // 0x28
    M767_STAGE stage; // 0x114
    M767_MODEL model; // 0x264
    M767_CAMERA camera; // 0x2EC
    HuVecF unk390; // 0x390
    s32 unk39C; // 0x39C
    s32 unk3A0; // 0x3A0
    s32 unk3A4; // 0x3A4
    u8 unk3A8[0x14];
    s32 unk3BC; // 0x3BC
}; // size 0x3C0

void fn_1_5520(M767_PLAYER *player, s16 no, M767_WORK *work);
void fn_1_58F0(M767_PLAYER *player);
s32 fn_1_5968(M767_PLAYER *player);
void fn_1_9E68(M767_STAGEOBJ *obj, M767_STAGE *stage, s16 no);
void fn_1_A1FC(M767_STAGEOBJ *obj);
void fn_1_A24C(M767_STAGEOBJ *obj);
void fn_1_30C8(M767_MODEL *model, M767_WORK *work);
void fn_1_38A8(M767_MODEL *model);
void fn_1_39B4(M767_MODEL *model);
void fn_1_3F58(M767_CAMERA *camera, M767_WORK *work);
void fn_1_40AC(M767_CAMERA *camera, s32 cameraBit);
void fn_1_417C(M767_CAMERA *camera);
void fn_1_41AC(M767_CAMERA *camera);
void fn_1_4508(M767_CAMERA *camera);
void fn_1_46B4(M767_CAMERA *camera, s32 time, float a, float b, float c);
void fn_1_46E0(M767_CAMERA *camera);
void fn_1_ADD8(void);
void fn_1_AE28(void);
void fn_1_AEBC(s16 cameraBit, HuVecF *pos, s16 type);
s16 fn_1_B888(s16 cameraBit, float x, float y, float z, float scale, M767_EFFWORK *param);
void fn_1_BB30(void);
void fn_1_BD9C(void);
void fn_1_BFC4(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_C484(M767_WORK *work);
s32 fn_1_C724(M767_WORK *work);
void fn_1_CF2C(M767_WORK *work);
s32 fn_1_CF84(M767_WORK *work);
s32 fn_1_CFD8(M767_WORK *work);
s32 fn_1_D5E4(M767_WORK *work);
void fn_1_DD30(M767_WORK *work);

void fn_1_E8(s16 mode, s16 frameNo);
void fn_1_184(s16 mode, s16 frameNo);
void fn_1_1E4(s16 mode, s16 frameNo);
void fn_1_258(s16 mode, s16 frameNo);
void fn_1_2DC(s16 mode, s16 frameNo);
void fn_1_36C(s16 mode, s16 frameNo);
void fn_1_3C8(s16 mode, s16 frameNo);
void fn_1_450(s16 mode, s16 frameNo);
void fn_1_4A4(s16 mode, s16 frameNo);
void fn_1_548(s16 mode, s16 frameNo);
s32 fn_1_590(int seNo);
void fn_1_5B8(int seNo);
void fn_1_5E0(int seNo, s32 speed);
void fn_1_610(int seNo, s16 pan);
void fn_1_640(int seNo, s16 vol);
void fn_1_670(Vec *pos, Vec *heading, float sndDist, float sndSpeed, float startDis, float frontSurDis, float backSurDis);
s32 fn_1_6C8(s16 streamId);
void fn_1_6F0(s32 streamNo, s32 speed);
void fn_1_720(void);
s32 fn_1_740(s16 streamId);
s32 fn_1_768(s16 streamId);
s32 fn_1_790(s16 streamId, s16 chanNo);
void fn_1_7C0(int seNo, HuVecF *pos, s32 vol, s32 pan);
void fn_1_968(M767_WORK *work, OMOBJMAN *objman);
void fn_1_BF0(M767_WORK *work);
s32 fn_1_C98(M767_WORK *work, s32 arg1);
Quaternion fn_1_DD8(HuVecF *a, HuVecF *b);
HuVecF fn_1_1148(HuVecF *a, HuVecF *b);
void fn_1_11C4(HuVecF *a, HuVecF *b);
void fn_1_12BC(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *out);
s32 fn_1_14A4(HuVecF *n, float d, HuVecF *a, HuVecF *b, u16 *flag);
float fn_1_1668(float a, float b, float t);
void fn_1_1784(s16 mdlId, s16 axis, HuVecF *dir, float t);
void fn_1_1B18(M767_STAGE *stage, M767_WORK *work);
void fn_1_1F4C(M767_STAGE *stage);
s32 fn_1_1FEC(M767_STAGE *stage);
void fn_1_2088(M767_STAGESUB *sub, M767_STAGE *stage);
void fn_1_22A8(M767_STAGESUB *sub);
void fn_1_22F0(M767_STAGESUB *sub);
#endif
