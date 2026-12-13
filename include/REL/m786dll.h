#ifndef M786DLL_H
#define M786DLL_H

#include "REL/nomath.h"
#include "string.h"
#include "dolphin.h"
#include "humath.h"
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
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/mg/actman.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "game/wipe.h"

#define M786_GW_ROUND (((u8 *)GwSystem.boardWork)[2])

typedef struct M786_AVOID_s {
    u16 bit; // 0x0
    u8 unk2; // 0x2
    u8 unk3; // 0x3
    float angle; // 0x4
    float range; // 0x8
    float min; // 0xC
    float max; // 0x10
} M786_AVOID; // size 0x14

typedef struct M786_COM_s M786_COM;

typedef struct M786_PLAYER_s {
    MGPLAYER *mgp; // 0x0
    s16 no; // 0x4
    s16 charNo; // 0x6
    s32 padNo; // 0x8
    s16 mdlId; // 0xC
    s16 *mot; // 0x10
    M786_COM *comWork; // 0x14
    s32 unk18; // 0x18
    s32 com; // 0x1C
    s32 mode; // 0x20
    u32 hitMask; // 0x24
    s32 unk28; // 0x28
    s32 time; // 0x2C
    HuVecF pos; // 0x30
    HuVecF endPos; // 0x3C
    HuVecF rot; // 0x48
} M786_PLAYER; // size 0x54

struct M786_COM_s {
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
}; // size 0x2E8

typedef struct M786_KOOPA_s {
    s16 no; // 0x0
    s16 mdl; // 0x2
    s16 hookMdl; // 0x4
    s16 subMdl[3]; // 0x6
    s16 parMdl; // 0xC
    s16 *mot; // 0x10
    s32 mode; // 0x14
    s32 sub; // 0x18
    float rotY; // 0x1C
    HuVecF pos; // 0x20
    HuVecF basePos; // 0x2C
    HuVecF moveStart; // 0x38
    HuVecF moveEnd; // 0x44
    HuVecF oldPos; // 0x50
    HuVecF rot; // 0x5C
    HuVecF targetRot; // 0x68
    HuVecF headPos; // 0x74
    u8 unk80[0xC]; // 0x80
    HuVecF front; // 0x8C
    float radius; // 0x98
    s32 unk9C; // 0x9C
    s32 unkA0; // 0xA0
    HuVecF recoilPos; // 0xA4
    HuVecF recoil; // 0xB0
    s32 timer; // 0xBC
    s32 unkC0; // 0xC0
    s32 unkC4; // 0xC4
    s32 unkC8; // 0xC8
    s32 unkCC; // 0xCC
    s32 unkD0; // 0xD0
    s32 unkD4; // 0xD4
    s32 moveTime2; // 0xD8
    s32 moveMax; // 0xDC
    s32 itemTime; // 0xE0
    s32 moveTime; // 0xE4
    s32 unkE8; // 0xE8
    s32 unkEC; // 0xEC
    struct M786_OBJ_s *target; // 0xF0
    s32 item; // 0xF4
    s32 nextItem; // 0xF8
    s32 dir; // 0xFC
    float speed; // 0x100
    s32 motWait; // 0x104
    s32 shakeOn; // 0x108
    s32 shakeMax; // 0x10C
    s32 shakeTime; // 0x110
    float shakeAmp; // 0x114
    u8 unk118[0x4]; // 0x118
} M786_KOOPA; // size 0x11C

typedef struct M786_OBJ_s {
    s16 no; // 0x0
    s16 mdl[3]; // 0x2
    s16 owner; // 0x8
    s32 type; // 0xC
    s32 state; // 0x10
    u32 flag; // 0x14
    HuVecF pos; // 0x18
    HuVecF rot; // 0x24
    HuVecF vel; // 0x30
    HuVecF dir; // 0x3C
    s32 time; // 0x48
    HuVecF boxMin; // 0x4C
    HuVecF boxMax; // 0x58
    s32 se; // 0x64
} M786_OBJ; // size 0x68

typedef struct M786_OBJ2_s {
    s32 no; // 0x0
    s16 mdl[10]; // 0x4
    s16 baseMdl; // 0x18
    HuVecF pos; // 0x1C
    HuVecF basePos; // 0x28
    HuVecF scale; // 0x34
    s32 type; // 0x40
    s32 time; // 0x44
    s32 num; // 0x48
    s32 oldNum; // 0x4C
    s32 se; // 0x50
} M786_OBJ2; // size 0x54

typedef struct M786_METER_s {
    s16 mdl[10]; // 0x0
    s16 baseMdl; // 0x14
    s16 topMdl; // 0x16
    s16 ropeMdl; // 0x18
    s16 wallMdl[2]; // 0x1A
    s32 state; // 0x20
    s32 count; // 0x24
    float pos; // 0x28
    float target; // 0x2C
    s32 mode; // 0x30
    s32 add; // 0x34
    float rest; // 0x38
    float speed; // 0x3C
    float brake; // 0x40
    float time; // 0x44
    s32 timer; // 0x48
    float camX; // 0x4C
    float camY; // 0x50
    HuVecF corner[4]; // 0x54
    s16 grp; // 0x84
    s16 spr[3]; // 0x86
    s32 markOn; // 0x8C
    s32 markTime; // 0x90
    float markPos; // 0x94
    float markTarget; // 0x98
    s32 se; // 0x9C
} M786_METER; // size 0xA0

typedef struct M786_BLOCK_s {
    s32 on; // 0x0
    s32 no; // 0x4
    s32 unk8; // 0x8
    s16 mdl[3]; // 0xC
    s16 parMdl; // 0x12
    HuVecF pos; // 0x14
    HuVecF rot; // 0x20
    s32 time; // 0x2C
    float scale; // 0x30
    HuVecF start; // 0x34
    HuVecF end; // 0x40
    float rotSpeed; // 0x4C
    s32 unk50; // 0x50
    s32 unk54; // 0x54
    float unk58; // 0x58
    float unk5C; // 0x5C
    s32 unk60; // 0x60
    HuVecF unk64; // 0x64
    s32 unk70; // 0x70
    s32 unk74; // 0x74
    HuVecF unk78; // 0x78
    s32 se; // 0x84
} M786_BLOCK; // size 0x88

typedef struct M786_STAGE_s {
    s32 unk0; // 0x0
    s32 step; // 0x4
    s32 time; // 0x8
    s32 time2; // 0xC
    s32 count; // 0x10
    s32 unk14; // 0x14
    HuVecF camPos; // 0x18
    HuVecF camPos2; // 0x24
    HuVecF camCurPos; // 0x30
    HuVecF camTarget; // 0x3C
    HuVecF camTarget2; // 0x48
    HuVecF camCurTarget; // 0x54
    HuVecF playerStart; // 0x60
    HuVecF playerEnd; // 0x6C
    s16 mdl[3]; // 0x78
    M786_BLOCK block[7]; // 0x80
    s32 unk438; // 0x438
    s32 se; // 0x43C
} M786_STAGE; // size 0x440

typedef struct M786_CTRL_s {
    s32 mode; // 0x0
    s32 time; // 0x4
    s32 timer; // 0x8
    s32 num; // 0xC
    s32 cnt; // 0x10
    s32 wait; // 0x14
    s32 unk18; // 0x18
    s32 unk1C; // 0x1C
    s32 unk20; // 0x20
    s32 start; // 0x24
    s32 koopaNo; // 0x28
    s32 step; // 0x2C
} M786_CTRL; // size 0x30

typedef struct M786_SLOT_s {
    s16 no; // 0x0
    s16 mdl[3]; // 0x2
} M786_SLOT; // size 0x8

typedef struct M786_WORK_s {
    OMOBJMAN *objman; // 0x0
    s16 light; // 0x4
    HuVecF lightPos; // 0x8
    HuVecF lightDir; // 0x14
    GXColor lightCol; // 0x20
    OM_CAMERA_VIEW cam; // 0x24
    s16 model[45]; // 0x40
    s16 koopaMot[9]; // 0x9A
    s16 mot[9]; // 0xAC
    s16 colMdl[5]; // 0xBE
    M786_SLOT slot[14]; // 0xC8
    ANIMDATA *anim[2]; // 0x138
    s32 practice; // 0x140
    s32 round; // 0x144
    s32 end; // 0x148
    M786_PLAYER player; // 0x14C
    M786_KOOPA koopa[2]; // 0x1A0
    M786_OBJ obj[12]; // 0x3D8
    M786_OBJ2 obj2[4]; // 0x8B8
    M786_METER meter; // 0xA08
    M786_STAGE stage; // 0xAA8
    M786_CTRL ctrl; // 0xEE8
    M786_COM com; // 0xF18
    s32 unk1200; // 0x1200
    s32 unk1204; // 0x1204
} M786_WORK; // size 0x1208

void fn_1_D8(s16 mode, s16 time);
void fn_1_20C(s16 mode, s16 time);
void fn_1_274(s16 mode, s16 time);
void fn_1_3F4(s16 mode, s16 time);
void fn_1_4BC(s16 mode, s16 time);
void fn_1_594(s16 mode, s16 time);
void fn_1_90C(s16 mode, s16 time);
void fn_1_A50(s16 mode, s16 time);
void fn_1_AAC(s16 mode, s16 time);
void fn_1_B20(M786_WORK *work);
void fn_1_E48(M786_WORK *work, HuVecF *pos, HuVecF *target);
void fn_1_102C(M786_WORK *work);
void fn_1_1154(M786_WORK *work);
void fn_1_12C4(M786_WORK *work);
void fn_1_1530(M786_WORK *work);
void fn_1_1A4C(M786_METER *meter, float pos);
void fn_1_1D8C(M786_WORK *work, M786_METER *meter, s32 add);
void fn_1_1F04(M786_WORK *work);
void fn_1_1FD0(M786_WORK *work, M786_METER *meter);
void fn_1_24EC(M786_WORK *work, s32 add);
void fn_1_257C(M786_WORK *work);
void fn_1_2880(M786_WORK *work);
void fn_1_2B1C(M786_WORK *work, M786_OBJ2 *obj, s32 num);
s32 fn_1_2BCC(M786_WORK *work);
s32 fn_1_2C20(M786_WORK *work);
void fn_1_2C68(M786_WORK *work);
void fn_1_2CEC(M786_WORK *work, M786_OBJ2 *obj);
void fn_1_2D38(M786_WORK *work);
void fn_1_2DD4(M786_WORK *work, M786_OBJ2 *obj);
void fn_1_2EAC(M786_WORK *work, s32 no);
void fn_1_2FDC(M786_WORK *work, M786_OBJ2 *obj);
void fn_1_317C(M786_WORK *work);
void fn_1_3430(M786_WORK *work, M786_OBJ2 *obj);
void fn_1_36A8(M786_WORK *work);
void fn_1_3B58(M786_WORK *work);
void fn_1_3BB0(M786_WORK *work, M786_KOOPA *koopa);
void fn_1_3C2C(M786_WORK *work, M786_KOOPA *koopa);
void fn_1_3DB4(M786_KOOPA *koopa);
void fn_1_3E60(M786_WORK *work, M786_KOOPA *koopa);
void fn_1_4018(M786_WORK *work, M786_KOOPA *koopa);
void fn_1_4204(M786_WORK *work);
void fn_1_425C(M786_WORK *work, M786_KOOPA *koopa);
void fn_1_429C(M786_WORK *work, M786_KOOPA *koopa);
void fn_1_4574(M786_WORK *work, M786_KOOPA *koopa, s32 a, s32 b);
void fn_1_45AC(M786_WORK *work, M786_KOOPA *koopa);
void fn_1_49F8(M786_WORK *work);
void fn_1_4A50(M786_WORK *work, M786_KOOPA *koopa);
void fn_1_4A80(M786_WORK *work, M786_KOOPA *koopa);
void fn_1_4EA8(M786_WORK *work, M786_KOOPA *koopa, s32 a, s32 b);
void fn_1_4EE0(M786_WORK *work, M786_KOOPA *koopa);
void fn_1_52E8(M786_WORK *work, HuVecF *target);
void fn_1_5514(M786_WORK *work, M786_KOOPA *koopa);
void fn_1_573C(M786_WORK *work, s32 item);
void fn_1_579C(M786_WORK *work, M786_KOOPA *koopa, s32 item);
void fn_1_57E4(M786_WORK *work, M786_KOOPA *koopa);
void fn_1_5C54(M786_WORK *work);
void fn_1_5C8C(M786_WORK *work, M786_KOOPA *koopa);
void fn_1_5D10(M786_KOOPA *koopa, s32 max, float amp);
HuVecF fn_1_5D2C(M786_KOOPA *koopa);
void fn_1_5F20(M786_WORK *work, M786_KOOPA *koopa);
void fn_1_5F84(M786_WORK *work, M786_KOOPA *koopa);
void fn_1_60DC(M786_WORK *work, M786_KOOPA *koopa);
void fn_1_616C(M786_WORK *work, M786_KOOPA *koopa);
void fn_1_633C(M786_WORK *work, M786_KOOPA *koopa);
void fn_1_64DC(M786_WORK *work, M786_KOOPA *koopa);
void fn_1_6690(M786_WORK *work);
void fn_1_7884(M786_WORK *work, M786_KOOPA *koopa);
void fn_1_79A0(M786_WORK *work, M786_KOOPA *koopa, HuVecF *pos);
void fn_1_7CD8(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_7E3C(M786_WORK *work);
M786_OBJ *fn_1_8094(M786_WORK *work, s32 type);
void fn_1_81D8(M786_WORK *work, M786_OBJ *obj);
void fn_1_8234(M786_WORK *work);
s32 fn_1_82B8(M786_WORK *work, M786_KOOPA *koopa);
void fn_1_886C(M786_WORK *work, M786_OBJ *obj);
u32 fn_1_8BC8(M786_WORK *work, M786_OBJ *obj);
M786_OBJ *fn_1_8F5C(M786_WORK *work, M786_KOOPA *koopa);
u32 fn_1_9104(M786_WORK *work, M786_OBJ *obj);
s32 fn_1_9840(HuVecF a, HuVecF b, HuVecF pos, float r);
void fn_1_9A40(M786_WORK *work, M786_OBJ *obj);
s32 fn_1_9DF0(M786_WORK *work, M786_KOOPA *koopa);
void fn_1_A33C(M786_WORK *work, M786_OBJ *obj);
u32 fn_1_A8F0(M786_WORK *work, M786_OBJ *obj);
void fn_1_AE74(M786_WORK *work, M786_OBJ *obj);
void fn_1_AF24(M786_WORK *work);
HU3D_MODELID fn_1_AFD4(M786_WORK *work);
void fn_1_B0FC(M786_OBJ *obj);
void fn_1_B168(M786_OBJ *obj);
void fn_1_B1A0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_B4C8(M786_WORK *work);
void fn_1_B5B0(M786_WORK *work);
void fn_1_B7C4(M786_WORK *work, M786_CTRL *ctrl);
s32 fn_1_B85C(M786_WORK *work, M786_CTRL *ctrl);
void fn_1_B9A0(M786_WORK *work, M786_CTRL *ctrl);
void fn_1_BD00(M786_WORK *work, M786_CTRL *ctrl);
void fn_1_C230(M786_WORK *work, M786_CTRL *ctrl);
void fn_1_C594(M786_WORK *work);
void fn_1_C830(M786_WORK *work, M786_OBJ *obj);
void fn_1_C988(M786_WORK *work);
void fn_1_CA08(M786_WORK *work);
void fn_1_CD1C(M786_WORK *work);
void fn_1_D13C(M786_WORK *work, s16 start);
void fn_1_E2E4(M786_STAGE *stage);
void fn_1_E33C(M786_WORK *work, s16 time);
void fn_1_E750(M786_WORK *work);
void fn_1_E7C8(M786_WORK *work, s16 frame);
void fn_1_FCE4(M786_WORK *work, s16 time);
void fn_1_FEF0(M786_BLOCK *block);
void fn_1_FFA4(M786_STAGE *stage);
void fn_1_102A4(M786_WORK *work, HuVecF *pos);
void fn_1_10324(M786_WORK *work);
s32 fn_1_1038C(M786_WORK *work);
void fn_1_108DC(M786_STAGE *stage);
void fn_1_10944(M786_WORK *work, M786_BLOCK *block);
void fn_1_10A70(M786_BLOCK *block);
void fn_1_10AA0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
float fn_1_10DD4(float angle);
void fn_1_10E2C(float *time, HuVecF *pos, HuVecF *out, s32 num);
HuVecF fn_1_11458(float t, float *time, HuVecF *pos, HuVecF *coef, s32 num);
float fn_1_11750(s32 time, s32 max);
float fn_1_117A8(s32 time, s32 max);
float fn_1_11858(s32 time, s32 max);
float fn_1_118F8(s32 time, s32 max);
HuVecF fn_1_119B8(float t, HuVecF *a, HuVecF *b);
s32 fn_1_11F80(s32 seNo, s16 mdlId, s16 camNo);
s32 fn_1_12110(s32 seNo, s16 mdlId, s16 camNo);
void fn_1_11A30(M786_WORK *work);
void fn_1_12358(s32 seId, s16 mdlId, s16 camNo);
void fn_1_12588(M786_WORK *work);
#endif
