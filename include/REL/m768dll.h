#ifndef M768DLL_H
#define M764DLL_H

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

typedef struct M768_PLAYER_s M768_PLAYER;
typedef struct M768_STAGESUB_s M768_STAGESUB;
typedef struct M768_STAGE_s M768_STAGE;
typedef struct M768_MODEL_s M768_MODEL;
typedef struct M768_CAMERA_s M768_CAMERA;
typedef struct M768_OBJECT_s M768_OBJECT;
typedef struct M768_WORK_s M768_WORK;
typedef struct M768_EFFWORK_s M768_EFFWORK;


typedef struct M768_COM_s {
    M768_PLAYER *player; // 0x0
    s32 type; // 0x4
    s16 dif; // 0x8
    u8 unkA[0x2];
    s32 padNo; // 0xC
    s16 unk10; // 0x10
    u8 unk12[0x2];
    s32 unk14; // 0x14
    u8 unk18[0x4];
    s16 unk1C; // 0x1C
    s16 unk1E; // 0x1E
    s16 unk20; // 0x20
    u8 unk22[0x2];
    float unk24; // 0x24
    float unk28; // 0x28
    s32 stkX; // 0x2C
    s32 stkY; // 0x30
    s32 unk34; // 0x34
    s32 btn; // 0x38
} M768_COM; // size 0x3C

struct M768_PLAYER_s {
    M768_WORK *work; // 0x0
    u16 unk4; // 0x4
    s16 unk6; // 0x6
    u16 unk8; // 0x8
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
    M768_COM com; // 0x48
    float unk84; // 0x84
    float unk88; // 0x88
    s16 unk8C; // 0x8C
    s16 motNo; // 0x8E
    s32 unk90; // 0x90
    HuVecF pos; // 0x94
    HuVecF rot; // 0xA0
    float unkAC; // 0xAC
    float unkB0; // 0xB0
    s32 unkB4; // 0xB4
    s32 unkB8; // 0xB8
    s32 unkBC; // 0xBC
    s32 unkC0; // 0xC0
    s16 mdlId2; // 0xC4
    s16 unkC6; // 0xC6
}; // M768_PLAYER size 0xC8

struct M768_STAGESUB_s {
    M768_STAGE* stage; // 0x0
    u16 mode; // 0x4
    s16 time; // 0x6
    u8 unk8[0x2];
    s16 mdlId; // 0xA
    HuVecF pos; // 0xC
    HuVecF rot; // 0x18
    u8 unk24[0x4];
}; // M768_STAGESUB size 0x28

struct M768_STAGE_s {
    M768_WORK* work; // 0x0
    s16 unk4; // 0x4
    u8 unk6[0x2];
    s32 unk8; // 0x8
    s16 mdlId0; // 0xC
    s16 mdlId1; // 0xE
    u8 unk10[0x4];
    s16 mdlId2[2]; // 0x14
    M768_STAGESUB sub; // 0x18
}; // M768_STAGE size 0x40

struct M768_MODEL_s {
    M768_WORK* work; // 0x0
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
}; // M768_MODEL size 0x88

struct M768_CAMERA_s {
    M768_WORK* work; // 0x0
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
}; // M768_CAMERA size 0xA4

struct M768_OBJECT_s {
    M768_WORK *work; // 0x0
    s16 mode; // 0x4
    u8 unk6[0x2];
    s32 time; // 0x8
    s16 unkC[3]; // 0xC
    u8 unk12[0x2];
    s32 unk14[3]; // 0x14
    s32 unk20[3]; // 0x20
    s16 mdlId0; // 0x2C
    s16 mdlId1[3]; // 0x2E
    s16 mdlId2[3]; // 0x34
    s16 mdlId3[3]; // 0x3A
    s16 mdlId4; // 0x40
    s16 mdlId; // 0x42
    s16 mdlId5; // 0x44
    s16 mdlId6[3]; // 0x46
    float unk4C[3]; // 0x4C
    s32 unk58[3]; // 0x58
}; // M768_OBJECT size 0x64

struct M768_WORK_s {
    OMOBJMAN* objman; // 0x0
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
    M768_PLAYER player[1]; // 0x28
    M768_STAGE stage; // 0xF0
    M768_MODEL model; // 0x130
    M768_CAMERA camera; // 0x1B8
    M768_OBJECT object; // 0x25C
    s32 unk2C0; // 0x2C0
    s32 unk2C4; // 0x2C4
    s32 unk2C8; // 0x2C8
    u8 unk2CC[0x14];
    s32 unk2E0; // 0x2E0
    u8 unk2E4[0x4];
}; // M768_WORK size 0x2E8

struct M768_EFFWORK_s {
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
}; // M768_EFFWORK size 0x38

void fn_1_79C(M768_WORK *work, OMOBJMAN *objman);
void fn_1_9EC(M768_WORK *work);
s32 fn_1_A9C(M768_WORK *work, s32 arg1);
s32 fn_1_59C(int seNo);
void fn_1_5C4(int seNo);
void fn_1_6CC(s32 streamNo, s32 speed);
void fn_1_6FC(void);
s32 fn_1_71C(s16 streamId);
void fn_1_187C(M768_STAGE *stage, M768_WORK *work);
void fn_1_1BC0(M768_STAGE *stage);
s32 fn_1_1C3C(M768_STAGE *stage);
void fn_1_25F8(M768_MODEL *model, M768_WORK *work);
void fn_1_2DD8(M768_MODEL *model);
void fn_1_2EE4(M768_MODEL *model);
void fn_1_3488(M768_CAMERA *camera, M768_WORK *work);
void fn_1_36AC(M768_CAMERA *camera);
void fn_1_36DC(M768_CAMERA *camera);
void fn_1_4A50(M768_PLAYER *player, s16 no, M768_WORK *work);
void fn_1_4E30(M768_PLAYER *player);
s32 fn_1_4EA8(M768_PLAYER *player);
void fn_1_8EC8(M768_OBJECT *object, M768_WORK *work);
void fn_1_9610(M768_OBJECT *object);
void fn_1_96C4(M768_OBJECT *object);
void fn_1_AB3C(M768_WORK *work);
s32 fn_1_ADDC(M768_WORK *work);
void fn_1_B8A8(M768_WORK *work);
s32 fn_1_B900(M768_WORK *work);
void fn_1_C948(void);
void fn_1_C998(void);
void fn_1_D5EC(void);
void fn_1_BE4(s16 mdlId, s16 axis, HuVecF *dir, float t);
Quaternion fn_1_CFC(HuVecF *from, HuVecF *to);
Quaternion fn_1_FB0(HuVecF *a, HuVecF *b, float dot);
void fn_1_12BC(HuVecF *a, HuVecF *b);
void fn_1_13B4(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *out);
s32 fn_1_159C(HuVecF *n, float d, HuVecF *a, HuVecF *b, u16 *flag);
float fn_1_1760(float a, float b, float t);
void fn_1_1CAC(M768_STAGESUB *sub, M768_STAGE *stage);
void fn_1_1DA8(M768_STAGESUB *sub);
void fn_1_1DE8(M768_STAGESUB *sub);
void fn_1_3BE4(M768_CAMERA *camera, s32 time, float a, float b, float c);
void fn_1_35DC(M768_CAMERA *camera, s32 cameraBit);
void fn_1_3A38(M768_CAMERA *camera);
void fn_1_3C10(M768_CAMERA *camera);
s32 fn_1_82DC(M768_PLAYER *player, HuVecF *dir, float speed);
extern HuVecF lbl_1_data_190[3];
s32 fn_1_B954(M768_WORK *work);
s32 fn_1_C140(M768_WORK *work);
void fn_1_C83C(M768_WORK *work);
void fn_1_CA2C(s16 cameraBit, HuVecF *pos, s16 type);
s32 fn_1_744(s16 streamId);
s16 fn_1_D0D8(s16 cameraBit, float x, float y, float z, float scale, M768_EFFWORK *param);
void fn_1_D380(void);
void fn_1_D814(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);

#endif
