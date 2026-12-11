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

typedef struct M787_MOTATTR_s M787_MOTATTR;
typedef struct M787_FLAGS_s M787_FLAGS;
typedef struct M787_MDL_s M787_MDL;
typedef struct M787_SHIP_s M787_SHIP;
typedef struct M787_PLAYER_s M787_PLAYER;
typedef struct M787_SEA_s M787_SEA;
typedef struct M787_EFF_s M787_EFF;
typedef struct M787_STAGEPART_s M787_STAGEPART;
typedef struct M787_STAGE_s M787_STAGE;
typedef struct M787_REFL_s M787_REFL;
typedef struct M787_BLOCK_s M787_BLOCK;
typedef struct M787_WORK_s M787_WORK;


struct M787_MOTATTR_s {
    u32 dataNum; // 0x0
    u32 attr; // 0x4
}; // M787_MOTATTR size 0x8

struct M787_FLAGS_s {
    s8 flag0 : 1; // 0x0
    u8 unk1[0x1];
    s16 partId; // 0x2
    u8 unk4[0x4];
    ANIMDATA* anim; // 0x8
    u8 unkC[0x1C];
}; // M787_FLAGS size 0x28

struct M787_MDL_s {
    u8 unk0[0x2];
    s16 mdlId; // 0x2
    u8 unk4[0xC];
    float unk10; // 0x10
    float unk14; // 0x14
    float unk18; // 0x18
    u8 unk1C[0xC];
}; // M787_MDL size 0x28

struct M787_SHIP_s {
    u8 unk0[0x1];
    s8 unk1; // 0x1
    s8 unk2; // 0x2
    s8 unk3; // 0x3
    s16 mdlId; // 0x4
    s16 motId[5]; // 0x6
    M787_MOTATTR* motAttr; // 0x10
    float unk14; // 0x14
    float unk18; // 0x18
    float unk1C; // 0x1C
    HuVecF objPos; // 0x20
    HuVecF objPos2; // 0x2C
    float unk38; // 0x38
    float unk3C; // 0x3C
    float unk40; // 0x40
    float unk44; // 0x44
    float unk48; // 0x48
    float unk4C; // 0x4C
    float unk50; // 0x50
    float unk54; // 0x54
    float unk58; // 0x58
    float unk5C; // 0x5C
    float unk60; // 0x60
    float unk64; // 0x64
    float unk68; // 0x68
    float unk6C; // 0x6C
    float unk70; // 0x70
    float unk74; // 0x74
}; // M787_SHIP size 0x78

struct M787_PLAYER_s {
    s8 unk0; // 0x0
    u8 unk1[0x1];
    s16 padNo; // 0x2
    s16 charNo; // 0x4
    s16 mdlId; // 0x6
    s16 unk8; // 0x8
    s16 unkA; // 0xA
    s16 motId[6]; // 0xC
    s16 scoreBox; // 0x18
    u8 unk1A[0x2];
    MGSCORE* score; // 0x1C
    float unk20; // 0x20
    M787_MOTATTR* mot; // 0x24
}; // M787_PLAYER size 0x28

struct M787_SEA_s {
    s8 flag0 : 1; // 0x0
    u8 unk1[0x1];
    s16 mdlId; // 0x2
    u8 unk4[0x2];
    s16 lightId; // 0x6
    u8 unk8[0x8];
    float unk10; // 0x10
    float unk14; // 0x14
    float unk18; // 0x18
    float unk1C; // 0x1C
    float unk20; // 0x20
    float unk24; // 0x24
}; // M787_SEA size 0x28

struct M787_EFF_s {
    s8 flag0 : 1;
    s8 flag1 : 1;
    s8 flag2 : 1;
    s8 flag3 : 1; // 0x0
    s8 step; // 0x1
    s16 mdlId; // 0x2
    s16 partId; // 0x4
    s16 partId2; // 0x6
    ANIMDATA* anim; // 0x8
    ANIMDATA* anim2; // 0xC
    u8 unk10[0x10];
    float time; // 0x20
    float startTime; // 0x24
}; // M787_EFF size 0x28

struct M787_STAGEPART_s {
    HuVecF pos; // 0x0
    u8 unkC[0xC];
    s16 mdlId[32]; // 0x18
}; // M787_STAGEPART size 0x58

struct M787_STAGE_s {
    M787_STAGEPART part[4]; // 0x0
    s16 mdl[24]; // 0x160
    u8 unk190[0x18];
}; // M787_STAGE size 0x1A8

struct M787_REFL_s {
    s16 mdlId; // 0x0
    u8 unk2[0x2];
    void* texBuf; // 0x4
    float u; // 0x8
    float v; // 0xC
    ANIMDATA* anim; // 0x10
    ANIMDATA* anim2; // 0x14
}; // M787_REFL size 0x18

struct M787_BLOCK_s {
    s8 active; // 0x0
    u8 unk1[0x1];
    s16 mdlId; // 0x2
    float x; // 0x4
    float y; // 0x8
    float z; // 0xC
    float rotX; // 0x10
    float rotY; // 0x14
    float rotZ; // 0x18
    float radius; // 0x1C
}; // M787_BLOCK size 0x20

struct M787_WORK_s {
    s8 mode; // 0x0
    s8 playerNum; // 0x1
    s8 cur; // 0x2
    s8 flag3; // 0x3
    s8 flag4; // 0x4
    u8 unk5[0x1];
    s16 blockNum; // 0x6
    HUMC_CONTEXTID ctxId[2]; // 0x8
    s16 winId; // 0xC
    s16 scoreBox; // 0xE
    MGSCORE* score; // 0x10
    float record; // 0x14
    HUMC_CONTEXT_CALLBACK micCb[2]; // 0x18
    M787_STAGE* stage; // 0x20
    M787_SHIP* ship; // 0x24
    M787_SEA* sea; // 0x28
    M787_PLAYER* player[4]; // 0x2C
    M787_BLOCK* block[250]; // 0x3C
    M787_FLAGS* unk424; // 0x424
    M787_FLAGS* unk428; // 0x428
    M787_MDL* unk42C; // 0x42C
    M787_MDL* unk430; // 0x430
    M787_EFF* eff; // 0x434
    M787_REFL* refl; // 0x438
    OM_CAMERA_VIEW camView[3]; // 0x43C
    MGTIMER* timer; // 0x490
    OMOBJMAN* objman; // 0x494
}; // M787_WORK size 0x498

void fn_1_E8(void);
void fn_1_170C(u8 mode, s16 no);
s32 fn_1_1E6C(s32 arg);
void fn_1_2324(void);
void fn_1_23A8(void);
s32 fn_1_256C(void);
void fn_1_2CD0(u8 arg);
void fn_1_2DB8(void);
void fn_1_319C(void);
void fn_1_35F4(void);
void fn_1_377C(void);
void fn_1_38E8(void);
void fn_1_3B3C(void);
void fn_1_3C8C(void);
void fn_1_3EA8(void);
s32 fn_1_4294(void);
void fn_1_44F8(void);
void fn_1_55B0(void);
void fn_1_565C(void);
void fn_1_5810(void);
void fn_1_6340(void);
void fn_1_6918(void);
void fn_1_74D4(void);
void fn_1_147C(void);
void fn_1_19F4(void);
void fn_1_1BA8(u16 dir);
void fn_1_9FF4(void);
void fn_1_A0A8(void);
void fn_1_A6C0(void);
void fn_1_A870(s16 no);
void fn_1_A90C(void);
void fn_1_A980(void);
void fn_1_B800(void);
void fn_1_B8C4(void);

extern char lbl_1_data_28C[];
extern void (*lbl_1_data_B8[])(void);
extern u32 lbl_1_data_28[];
M787_WORK *lbl_1_bss_258C;
u16 lbl_1_bss_2588;
s32 lbl_1_bss_8[240][10];
s32 lbl_1_bss_4;
float lbl_1_bss_0;

typedef struct M787_OBJNAME {
    s32 id;
    char *name;
} M787_OBJNAME;
extern M787_OBJNAME lbl_1_data_13C[];
extern float lbl_1_data_88[];
void fn_1_B9B0(void);
s32 fn_1_7034(void);
extern u32 lbl_1_data_15C[];
extern M787_MOTATTR lbl_1_data_1FC[];
extern M787_MOTATTR lbl_1_data_22C[];
extern M787_MOTATTR lbl_1_data_24C[];
extern u32 lbl_1_data_58[];
M787_PLAYER *fn_1_3300(s16 playerNo);
void fn_1_3ED8(void);
void fn_1_5458(void);
void fn_1_5914(void);
void fn_1_5E88(void);
void fn_1_56FC(void);
void fn_1_46D4(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
void fn_1_4D60(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
void fn_1_467C(void);
void fn_1_45D0(void);
float fn_1_B974(float a, float b, float c);
void fn_1_5A98(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
int abs(int x);
void fn_1_5FD8(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
extern u32 lbl_1_data_DC[];
extern u32 lbl_1_data_F8[];
extern u32 lbl_1_data_100[];
extern u32 lbl_1_data_168[];
extern u32 lbl_1_data_16C[];
extern u32 lbl_1_data_174[];
void fn_1_6A14(void);
extern u32 lbl_1_data_178[];
extern float lbl_1_data_274[2][3];
void fn_1_6B70(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material);
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);
extern u32 lbl_1_data_104[];
void fn_1_93EC(void);
extern char lbl_1_data_2DC[];
extern char lbl_1_data_314[];
extern char lbl_1_data_34C[];
extern char lbl_1_data_384[];
extern char lbl_1_data_3BC[];
extern char lbl_1_data_3F4[];
extern char lbl_1_data_43C[];
extern char lbl_1_data_466[];
extern char lbl_1_data_4A8[];
extern char lbl_1_data_4E8[];
void fn_1_9CA8(s32 row, s32 col, s32 num);
extern char lbl_1_data_51E[];
extern char lbl_1_data_55B[];
void fn_1_7A50(void);
void fn_1_7BA4(void);
s32 fn_1_7CF8(void);
void fn_1_8234(void);
extern u32 lbl_1_data_180[];
extern u32 lbl_1_data_1E4[];
extern char lbl_1_data_58E[];
void fn_1_993C(s32 row, s32 col, s32 idx);
extern char lbl_1_data_5B3[];
extern char lbl_1_data_5BC[];
extern char lbl_1_data_5C7[];
extern char lbl_1_data_5D1[];
void fn_1_A9A4(HUMC_RESPONSE *resp);
void fn_1_AABC(HUMC_RESPONSE *resp);
extern MGSEQ_PARAM lbl_1_data_0;
extern char lbl_1_data_5DC[];
extern char lbl_1_data_617[];
extern char lbl_1_data_650[];
extern char lbl_1_data_655[];
extern char lbl_1_data_65A[];
extern char lbl_1_data_65F[];
extern char lbl_1_data_667[];
extern char lbl_1_data_66F[];
extern char lbl_1_data_677[];
extern char lbl_1_data_67F[];
extern char lbl_1_data_688[];
extern char lbl_1_data_68E[];
extern char lbl_1_data_697[];

void fn_1_1B4(void); void fn_1_2BC(void); void fn_1_534(void); void fn_1_664(void); void fn_1_760(void); void fn_1_844(void); void fn_1_B54(void); void fn_1_BF4(void); void fn_1_DC4(void);
void fn_1_AC08(s16 mode, s16 frameNo); void fn_1_ACB0(s16 mode, s16 frameNo); void fn_1_AF20(void); void fn_1_B0E4(s16 mode, s16 frameNo); void fn_1_B130(s16 mode, s16 frameNo); void fn_1_B134(s16 mode, s16 frameNo); void fn_1_B31C(s16 mode, s16 frameNo); void fn_1_B458(s16 mode, s16 frameNo); void fn_1_B45C(s16 mode, s16 frameNo);
MGSEQ_PARAM lbl_1_data_0 = { 0, 0, fn_1_AC08, fn_1_ACB0, (MGSEQ_FUNC)fn_1_AF20, fn_1_B0E4, fn_1_B130, fn_1_B134, fn_1_B31C, fn_1_B458, fn_1_B45C };
u32 lbl_1_data_28[] = { 0x00010000, 0x00010001, 0x00010002, 0x00010003, 0x00010004, 0x00010005, 0x00010006, 0x00010007, 0x00010008, 0x00010009, 0x0001000A, 0x0001000B };
u32 lbl_1_data_58[] = { 0x00A5000B, 0x00A5000C, 0x00A5000D, 0x00A5000E, 0x00A5000F, 0x00A50010, 0x00A50011, 0x00A50012, 0x00A50013, 0x00A50014, 0x00A50015, 0x00A50016 };
float lbl_1_data_88[] = { 30.0f, 30.0f, 30.0f, 30.0f, 0.0f, 30.0f, 30.0f, 30.0f, 0.0f, 30.0f, 30.0f, 30.0f };
void (*lbl_1_data_B8[])(void) = { fn_1_1B4, fn_1_2BC, fn_1_534, fn_1_664, fn_1_760, fn_1_844, fn_1_B54, fn_1_BF4, fn_1_DC4 };
u32 lbl_1_data_DC[] = { 0x00A5001C, 0x00A5001D, 0x00A5001E, 0x00A5001F, 0x00A50020, 0x00A50021, 0x00A50022 };
u32 lbl_1_data_F8[] = { 0x00A50024, 0x00A50023 };
u32 lbl_1_data_100[] = { 0x00A50025 };
u32 lbl_1_data_104[] = { 0x00A5001B };
char lbl_1_data_108[] = "fune-player1";
char lbl_1_data_115[] = "fune-player2";
char lbl_1_data_122[] = "fune-player3";
char lbl_1_data_12F[] = "fune-player4";
M787_OBJNAME lbl_1_data_13C[] = { { 0x00A50017, lbl_1_data_108 }, { 0x00A50018, lbl_1_data_115 }, { 0x00A50019, lbl_1_data_122 }, { 0x00A5001A, lbl_1_data_12F } };
u32 lbl_1_data_15C[] = { 0x00A50000, 0x00A50009, 0x00A50005 };
u32 lbl_1_data_168[] = { 0x00A50027 };
u32 lbl_1_data_16C[] = { 0x00A5002A, 0x00A5002B };
u32 lbl_1_data_174[] = { 0x00A5002C };
u32 lbl_1_data_178[] = { 0x00A50028, 0x00A50029 };
u32 lbl_1_data_180[] = { 400, 400, 390, 390, 387, 387, 387, 387, 387, 387, 387, 385, 385, 385, 385, 385, 385, 385, 381, 381, 381, 381, 381, 381, 381 };
u32 lbl_1_data_1E4[] = { 400, 400, 390, 386, 380, 380 };
M787_MOTATTR lbl_1_data_1FC[] = { { 0x00B00000, 0x40000001 }, { 0x00B00001, 0x40000001 }, { 0x00AA0028, 0x40000001 }, { 0, 0 }, { 0x00B00006, 0 }, { 0x00B00007, 0 } };
M787_MOTATTR lbl_1_data_22C[] = { { 0x00A50001, 1 }, { 0x00A50002, 0 }, { 0x00A50003, 0 }, { 0x00A50004, 0 } };
M787_MOTATTR lbl_1_data_24C[] = { { 0x00A50006, 1 }, { 0x00A50007, 0 }, { 0xFFFFFFFF, 0 }, { 0x00A50008, 0 }, { 0x00A5000A, 1 } };
float lbl_1_data_274[2][3] = { { 0.03f, 0.0f, 0.0f }, { 0.0f, 0.03f, 0.0f } };
char lbl_1_data_28C[] = "c000m1-itemhook-r";

void fn_1_A0(void)
{
    fn_1_E8();
    fn_1_A0A8();
    fn_1_9FF4();
    fn_1_6340();
    fn_1_35F4();
    fn_1_319C();
    fn_1_3B3C();
    fn_1_3EA8();
    fn_1_74D4();
    fn_1_147C();
    fn_1_B800();
}

void fn_1_E8(void)
{
    if (_CheckFlag(0x30007)) {
        lbl_1_bss_258C->flag3 = 1;
    }
    else if (_CheckFlag(0x30006)) {
        lbl_1_bss_258C->flag4 = 1;
    }
    if (HuPadBtn[0] & 0x2000) {
        lbl_1_bss_258C->flag3 = 1;
    }
    else if (HuPadBtn[0] & 0x4000) {
        lbl_1_bss_258C->flag4 = 1;
    }
}

void fn_1_1B4(void)
{
    if (!WipeCheckEnd()) {
        if (lbl_1_bss_258C->flag4 || lbl_1_bss_258C->flag3) {
            fn_1_170C(0, lbl_1_bss_258C->cur);
        }
        else {
            fn_1_170C(4, lbl_1_bss_258C->cur);
        }
        HuMCSessionSet(lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->padNo);
        fn_1_A870(0);
        lbl_1_bss_258C->mode++;
    }
    fn_1_23A8();
    fn_1_B8C4();
}

void fn_1_2BC(void)
{
    if (lbl_1_bss_258C->flag4 || lbl_1_bss_258C->flag3) {
        MgTimerParamSet(lbl_1_bss_258C->timer, 1800, 0, 0);
    }
    else {
        MgTimerParamSet(lbl_1_bss_258C->timer, 3600, 0, 0);
    }
    fn_1_23A8();
    if ((lbl_1_bss_2588 | (HuPadBtn[lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->padNo] & PAD_BUTTON_A)) || (!lbl_1_bss_258C->flag4 && !lbl_1_bss_258C->flag3)) {
        lbl_1_bss_2588 = 0;
        CharMotionShiftSet(lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->charNo, lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->motId[3], 0.0f, 0.0f, lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->mot[3].attr);
        fn_1_170C(3, lbl_1_bss_258C->cur);
        fn_1_A870(1);
        lbl_1_bss_258C->mode++;
        Hu3DModelHookObjReset(lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->unkA, lbl_1_data_28C);
    }
}

void fn_1_534(void)
{
    M787_SHIP *ship = lbl_1_bss_258C->ship;
    if (lbl_1_bss_258C->flag4 || lbl_1_bss_258C->flag3) {
        MgTimerParamSet(lbl_1_bss_258C->timer, 1800, 0, 0);
    }
    else {
        MgTimerParamSet(lbl_1_bss_258C->timer, 3600, 0, 0);
    }
    fn_1_256C();
    if (ship->unk18 - ship->unk74 <= 0.0f) {
        ship->unk6C = 0.0f;
        ship->unk54 = -0.1f;
        ship->unk1 = 1;
        fn_1_2CD0(0);
        lbl_1_bss_258C->mode++;
    }
    fn_1_2324();
}

void fn_1_664(void)
{
    M787_SHIP *ship = lbl_1_bss_258C->ship;
    fn_1_256C();
    if (ship->unk18 + ship->unk74 <= 0.0f) {
        MgTimerModeOnSet(lbl_1_bss_258C->timer, 0);
        lbl_1_bss_258C->unk424->flag0 = 1;
        fn_1_A90C();
        lbl_1_bss_258C->mode++;
    }
    else if (ship->unk18 - ship->unk74 <= 0.0f) {
        fn_1_55B0();
        ship->unk1C = 0.0f;
    }
    fn_1_A6C0();
}

void fn_1_760(void)
{
    M787_SHIP *ship = lbl_1_bss_258C->ship;
    if (Hu3DMotionEndCheck(lbl_1_bss_258C->unk42C->mdlId)) {
        fn_1_565C();
    }
    if (MgTimerDoneCheck(lbl_1_bss_258C->timer)) {
        HuMCListenerKill();
        lbl_1_bss_258C->mode++;
        ship->unk3 = 1;
    }
    fn_1_6918();
    fn_1_3C8C();
    fn_1_A6C0();
    fn_1_377C();
    if (fn_1_256C()) {
        lbl_1_bss_258C->mode++;
    }
}

void fn_1_844(void)
{
    s8 done = 0;
    M787_SHIP *ship = lbl_1_bss_258C->ship;
    if (lbl_1_bss_258C->timer->stopF == 0) {
        lbl_1_bss_258C->timer->stopF = 1;
        lbl_1_bss_258C->timer->mode = 1;
    }
    fn_1_3C8C();
    if (lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->unk0) {
        fn_1_5810();
        ship->unk54 = 0.05f;
        ship->unk48 += ship->unk54;
        if (ship->unk48 > 0.0f) {
            ship->unk48 = 0.0f;
            lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->unk20 = ship->unk68;
            done = 1;
        }
        ship->unk2 = ship->unk3 = -1;
        Hu3DModelRotSet(ship->mdlId, -45.0 * ship->unk48, 45.0f * ship->unk44, ship->unk40);
    }
    else if (ship->unk2 > 0) {
        lbl_1_bss_258C->unk424->flag0 = 0;
        ship->unk2 = fn_1_4294();
        ship->unk3 = -1;
    }
    else if (ship->unk3 > 0) {
        if (lbl_1_bss_258C->flag4 || lbl_1_bss_258C->flag3) {
            ship->unk3 = fn_1_1E6C(0);
            fn_1_2CD0(3);
            lbl_1_bss_258C->unk424->flag0 = 0;
        }
        else {
            done = fn_1_1E6C(1) ^ 1;
        }
        ship->unk2 = -1;
    }
    if ((Hu3DMotionEndCheck(ship->mdlId) && (!ship->unk2 || !ship->unk3)) || done) {
        lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->unk20 = ship->unk68;
        lbl_1_bss_258C->mode++;
    }
}

void fn_1_B54(void)
{
    fn_1_A980();
    if (lbl_1_bss_258C->cur < lbl_1_bss_258C->playerNum - 1) {
        WipeCreate(2, 0, 150);
        lbl_1_bss_258C->mode++;
    }
    else {
        lbl_1_bss_258C->mode = 8;
    }
}

void fn_1_BF4(void)
{
    s32 i = 0;
    if (!WipeCheckEnd()) {
        if (lbl_1_bss_258C->ship->unk2 == 0) {
            fn_1_44F8();
        }
        omCameraViewSet(&lbl_1_bss_258C->camView[1]);
        fn_1_170C(5, lbl_1_bss_258C->cur);
        WipeCreate(1, 0, 120);
        for (i = lbl_1_bss_258C->cur + 1; i < 4; i++) {
            if (lbl_1_bss_258C->player[i] != NULL) {
                lbl_1_bss_258C->cur = i;
                break;
            }
        }
        fn_1_B8C4();
        fn_1_170C(4, lbl_1_bss_258C->cur);
        fn_1_2DB8();
        fn_1_38E8();
        Hu3DModelPosSet(lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->mdlId, 0.0f, 0.0f, -150.0f);
        Hu3DMotionOverlaySet(lbl_1_bss_258C->player[i]->unkA, lbl_1_bss_258C->player[i]->motId[2]);
        lbl_1_bss_258C->mode = 0;
    }
}

void fn_1_DC4(void)
{
    lbl_1_bss_258C->mode = 0;
    MgSeqModeNext();
}

void fn_1_DF8(void)
{
    lbl_1_data_B8[lbl_1_bss_258C->mode]();
}

s32 fn_1_E44(void)
{
    s32 i = 0;
    M787_PLAYER *player;
    s32 endNum = 0;
    s32 doneNum = 0;

    switch (lbl_1_bss_258C->mode) {
        case 0:
            MgSeqModeChangeOff();
            WipeCreate(2, 0, 150);
            lbl_1_bss_258C->mode++;
            break;
        case 1:
            if (!WipeCheckEnd()) {
                if (lbl_1_bss_258C->ship->unk2 == 0) {
                    fn_1_44F8();
                }
                omCameraViewSet(&lbl_1_bss_258C->camView[2]);
                Hu3DModelAttrSet(lbl_1_bss_258C->ship->mdlId, 1);
                if (lbl_1_bss_258C->timer) {
                    MgTimerKill(lbl_1_bss_258C->timer);
                    lbl_1_bss_258C->timer = NULL;
                }
                lbl_1_bss_258C->mode++;
            }
            break;
        case 2:
            fn_1_38E8();
            fn_1_19F4();
            for (i = 0; i < 4; i++) {
                if (lbl_1_bss_258C->player[i] != NULL) {
                    if (lbl_1_bss_258C->flag4 || lbl_1_bss_258C->flag3) {
                        fn_1_170C(5, i);
                    }
                    else {
                        MgScoreValueSet(lbl_1_bss_258C->player[i]->score, 0.0f);
                    }
                }
            }
            WipeCreate(1, 0, 60);
            if (lbl_1_bss_258C->flag4 || lbl_1_bss_258C->flag3) {
                lbl_1_bss_258C->mode = 4;
            }
            else {
                lbl_1_bss_258C->mode = 3;
            }
            break;
        case 3:
            if (!WipeCheckEnd()) {
                lbl_1_bss_0 += 0.5f;
                for (i = 0; i < 4; i++) {
                    player = lbl_1_bss_258C->player[i];
                    if (player != NULL) {
                        if (lbl_1_bss_0 < player->unk20) {
                            MgScoreValueSet(player->score, lbl_1_bss_0);
                        }
                        else {
                            MgScoreValueSet(player->score, player->unk20);
                            doneNum++;
                        }
                    }
                }
                if (doneNum == lbl_1_bss_258C->playerNum) {
                    for (i = 0; i < 4; i++) {
                        player = lbl_1_bss_258C->player[i];
                        if (player != NULL && lbl_1_bss_258C->record < player->unk20) {
                            MgSeqRecordSet((u32)player->unk20);
                            lbl_1_bss_258C->record = player->unk20;
                            player->unk0 = 1;
                        }
                    }
                    lbl_1_bss_258C->mode = 4;
                }
            }
            break;
        case 4:
            if (!WipeCheckEnd()) {
                if (lbl_1_bss_258C->player[i] != NULL) {
                    if (lbl_1_bss_258C->player[i]->unk0) {
                        CharMotionShiftSet(lbl_1_bss_258C->player[i]->charNo, lbl_1_bss_258C->player[i]->motId[4], 0.0f, 0.0f, lbl_1_bss_258C->player[i]->mot[4].attr);
                    }
                    else {
                        CharMotionShiftSet(lbl_1_bss_258C->player[i]->charNo, lbl_1_bss_258C->player[i]->motId[5], 0.0f, 0.0f, lbl_1_bss_258C->player[i]->mot[5].attr);
                    }
                }
                lbl_1_bss_258C->mode++;
            }
            break;
        case 5:
            for (i = 0; i < 4; i++) {
                if (lbl_1_bss_258C->player[i] != NULL && Hu3DMotionEndCheck(lbl_1_bss_258C->player[i]->unkA)) {
                    endNum++;
                    if (lbl_1_bss_258C->playerNum == endNum) {
                        lbl_1_bss_258C->mode = 6;
                    }
                }
            }
            lbl_1_bss_258C->mode = 6;
            break;
        case 6:
            return 1;
    }
    return 0;
}

void fn_1_147C(void)
{
    HuVec2f size;
    HuWinMesMaxSizeGet(HuWinMesMaxNumGet(0x2A0000), &size, 0x2A0000);
    lbl_1_bss_258C->winId = HuWinCreate(-10000.0f, -10000.0f, size.x, size.y, 0);
    HuWinDispOff(lbl_1_bss_258C->winId);
    if (!lbl_1_bss_258C->flag4 && !lbl_1_bss_258C->flag3) {
        lbl_1_bss_258C->scoreBox = MgScoreBoxCreate(114, 48);
        MgScoreBoxCharColorSet(lbl_1_bss_258C->scoreBox, lbl_1_bss_258C->cur);
        MgScoreBoxTPLvlSet(lbl_1_bss_258C->scoreBox, 1.0f);
        MgScoreBoxDispSet(lbl_1_bss_258C->scoreBox, 0);
        MgScoreBoxPosSet(lbl_1_bss_258C->scoreBox, 81.0f, 61.0f);
        lbl_1_bss_258C->score = MgScoreCreate(0xBA001C, 0xBA0021, 0);
        MgScoreDigitNumSet(lbl_1_bss_258C->score, 4);
        MgScoreValueSet(lbl_1_bss_258C->score, lbl_1_bss_258C->record);
        MgScoreSpeedSet(lbl_1_bss_258C->score, 1);
        MgScoreTPLvlSet(lbl_1_bss_258C->score, 1.0f);
        MgScoreColorSet(lbl_1_bss_258C->score, 255, 255, 255);
        MgScoreDispOff(lbl_1_bss_258C->score);
        MgScorePosSet(lbl_1_bss_258C->score, 46.0f, 61.0f);
        MgScorePriSet(lbl_1_bss_258C->score, 10);
    }
}

void fn_1_170C(u8 mode, s16 no)
{
    switch (mode) {
        case 0:
            HuWinDispOn(lbl_1_bss_258C->winId);
            HuWinMesSet(lbl_1_bss_258C->winId, 0x2A0000);
            HuWinInsertMesSet(lbl_1_bss_258C->winId, lbl_1_data_28[lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->charNo], 0);
            MgScoreBoxDispSet(lbl_1_bss_258C->player[no]->scoreBox, 1);
            MgScoreDispOn(lbl_1_bss_258C->player[no]->score);
            break;
        case 1:
            HuWinDispOff(lbl_1_bss_258C->winId);
            MgScoreBoxDispSet(lbl_1_bss_258C->player[no]->scoreBox, 0);
            MgScoreDispOff(lbl_1_bss_258C->player[no]->score);
            break;
        case 2:
            HuWinDispOn(lbl_1_bss_258C->winId);
            HuWinMesSet(lbl_1_bss_258C->winId, 0x2A0000);
            break;
        case 3:
            HuWinDispOff(lbl_1_bss_258C->winId);
            break;
        case 4:
            MgScoreBoxDispSet(lbl_1_bss_258C->player[no]->scoreBox, 1);
            MgScoreDispOn(lbl_1_bss_258C->player[no]->score);
            if (!lbl_1_bss_258C->flag4 && !lbl_1_bss_258C->flag3) {
                MgScoreBoxDispSet(lbl_1_bss_258C->scoreBox, 1);
                MgScoreDispOn(lbl_1_bss_258C->score);
            }
            break;
        case 5:
            MgScoreBoxDispSet(lbl_1_bss_258C->player[no]->scoreBox, 0);
            MgScoreDispOff(lbl_1_bss_258C->player[no]->score);
            break;
    }
}

void fn_1_19F4(void)
{
    HuVecF pos;
    HuVecF out;
    s32 i = 0;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_258C->player[i] != NULL) {
            pos.x = (1000.0f / (lbl_1_bss_258C->playerNum + 1)) * lbl_1_bss_258C->player[i]->unk8 - 500.0f;
            pos.y = 0.0f;
            pos.z = -500.0f;
            Hu3D3Dto2D(&pos, 1, &out);
            MgScoreBoxPosSet(lbl_1_bss_258C->player[i]->scoreBox, out.x, out.y - 240.0f);
            MgScorePosSet(lbl_1_bss_258C->player[i]->score, out.x - 38.0f, out.y - 240.0f);
        }
    }
}

void fn_1_1BA8(u16 dir)
{
    M787_SHIP *ship = lbl_1_bss_258C->ship;
    ship->unk5C = ship->unk38;
    ship->unk60 = ship->unk3C;
    ship->unk64 = ship->unk40;
    switch (dir) {
        case 1:
            if (1.0f != ship->unk3C) {
                ship->unk6C = 0.0f;
            }
            ship->unk38 = 0.0f;
            ship->unk3C = 1.0f;
            ship->unk40 = 0.0f;
            break;
        case 2:
            if (-1.0f != ship->unk3C) {
                ship->unk6C = 0.0f;
            }
            ship->unk38 = 0.0f;
            ship->unk3C = -1.0f;
            ship->unk40 = 0.0f;
            break;
        case 3:
            if (-1.0f != ship->unk38) {
                ship->unk6C = 0.0f;
            }
            ship->unk38 = -1.0f;
            ship->unk3C = 0.0f;
            ship->unk40 = 0.0f;
            break;
        case 4:
            if (1.0f != ship->unk38) {
                ship->unk6C = 0.0f;
            }
            ship->unk38 = 1.0f;
            ship->unk3C = 0.0f;
            ship->unk40 = 0.0f;
            break;
    }
    ship->unk5C -= ship->unk38;
    ship->unk60 -= ship->unk3C;
    ship->unk64 -= ship->unk40;
    if (ship->unk5C > 0.0f) {
        ship->unk50 = -0.1f;
    }
    else if (ship->unk5C < 0.0f) {
        ship->unk50 = 0.1f;
    }
    if (ship->unk60 > 0.0f) {
        ship->unk54 = -0.1f;
    }
    else if (ship->unk60 < 0.0f) {
        ship->unk54 = 0.1f;
    }
    ship->unk1 = 1;
    lbl_1_bss_2588 = 0;
}

s32 fn_1_1E6C(s32 arg0)
{
    M787_SHIP *ship = lbl_1_bss_258C->ship;
    if (1.0f == ship->unk3C) {
        ship->unk48 -= 0.01f;
        if (arg0 == 0) {
            if (ship->unk48 < 0.5f) {
                ship->unk48 = 0.5f;
                return 0;
            }
        }
        else if (ship->unk48 < 0.0f) {
            ship->unk48 = 0.0f;
            return 0;
        }
    }
    else if (-1.0f == ship->unk3C) {
        ship->unk48 += 0.01f;
        if (arg0 == 0) {
            if (ship->unk48 > -0.5f) {
                ship->unk48 = -0.5f;
                return 0;
            }
        }
        else if (ship->unk48 > 0.0f) {
            ship->unk48 = 0.0f;
            return 0;
        }
    }
    else if (1.0f == ship->unk38) {
        ship->unk44 -= 0.01f;
        ship->unk48 -= 0.01f;
        if (arg0 == 0) {
            if (ship->unk44 < 0.5f) {
                ship->unk44 = 0.5f;
            }
            if (ship->unk48 < -0.5f) {
                ship->unk48 = -0.5f;
            }
            if (0.5f == ship->unk44 && -0.5f == ship->unk48) {
                return 0;
            }
        }
        else {
            if (ship->unk44 < 0.0f) {
                ship->unk44 = 0.0f;
            }
            if (ship->unk48 < -0.0f) {
                ship->unk48 = -0.0f;
            }
            if (0.0f == ship->unk44 && -0.0f == ship->unk48) {
                return 0;
            }
        }
    }
    else if (-1.0f == ship->unk38) {
        ship->unk44 += 0.01f;
        ship->unk48 -= 0.01f;
        if (arg0 == 0) {
            if (ship->unk44 > -0.5f) {
                ship->unk44 = -0.5f;
            }
            if (ship->unk48 < -0.5f) {
                ship->unk48 = -0.5f;
            }
            if (-0.5f == ship->unk44 && -0.5f == ship->unk48) {
                return 0;
            }
        }
        else {
            if (ship->unk44 > -0.0f) {
                ship->unk44 = -0.0f;
            }
            if (ship->unk48 < -0.0f) {
                ship->unk48 = -0.0f;
            }
            if (-0.0f == ship->unk44 && -0.0f == ship->unk48) {
                return 0;
            }
        }
    }
    Hu3DModelRotSet(ship->mdlId, -45.0f * ship->unk48, 45.0f * ship->unk44, ship->unk40);
    return 1;
}

void fn_1_22D4(void)
{
    if (lbl_1_bss_2588) {
        fn_1_1BA8(lbl_1_bss_2588);
    }
    lbl_1_bss_2588 = 0;
}

void fn_1_2324(void)
{
    M787_SHIP *ship = lbl_1_bss_258C->ship;
    if (ship->unk1C < 0.0f) {
        ship->unk1C -= -18.75f;
    }
    else if (ship->unk1C >= 0.0f) {
        ship->unk1C = 0.0f;
    }
}

void fn_1_23A8(void)
{
    M787_SHIP *ship = lbl_1_bss_258C->ship;
    Hu3DModelObjPosGet(lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->mdlId, lbl_1_data_13C[lbl_1_bss_258C->cur].name, &ship->objPos);
    Hu3DModelObjPosGet(lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->unkA, lbl_1_data_28C, &ship->objPos2);
    ship->unk14 = ship->objPos.x + ship->objPos2.x;
    ship->unk18 = ship->objPos.y + ship->objPos2.y;
    if (lbl_1_bss_258C->flag3) {
        ship->unk18 = (ship->objPos.y + ship->objPos2.y) + lbl_1_data_88[lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->charNo];
    }
    else {
        ship->unk18 = 30.0f + (ship->objPos.y + ship->objPos2.y);
    }
    ship->unk1C = ship->objPos.z + ship->objPos2.z;
    Hu3DModelPosSet(ship->mdlId, ship->unk14, ship->unk18, ship->unk1C);
    Hu3DModelRotSet(ship->mdlId, ship->unk38, ship->unk3C, ship->unk40);
}

s32 fn_1_256C(void)
{
    M787_SHIP *ship = lbl_1_bss_258C->ship;
    if (lbl_1_bss_258C->mode > 3) {
        fn_1_B9B0();
        if (lbl_1_bss_2588) {
            fn_1_1BA8(lbl_1_bss_2588);
        }
        lbl_1_bss_2588 = 0;
    }
    switch (ship->unk1) {
    case 1:
        ship->unk70 = 0.2f;
        ship->unk6C += ship->unk70;
        ship->unk44 += ship->unk50;
        ship->unk48 += ship->unk54;
        if (ship->unk44 >= 1.0f) {
            ship->unk44 = 1.0f;
        }
        else if (ship->unk44 <= -1.0f) {
            ship->unk44 = -1.0f;
        }
        else if (0.0f == ship->unk38 && ship->unk5C >= 0.0f && ship->unk44 <= 0.0f) {
            ship->unk44 = 0.0f;
        }
        else if (0.0f == ship->unk38 && ship->unk5C <= 0.0f && ship->unk44 >= 0.0f) {
            ship->unk44 = 0.0f;
        }
        if (ship->unk48 >= 1.0f) {
            ship->unk48 = 1.0f;
        }
        else if (ship->unk48 <= -1.0f) {
            ship->unk48 = -1.0f;
        }
        else if (0.0f == ship->unk3C && ship->unk60 >= 0.0f && ship->unk48 <= 0.0f) {
            ship->unk48 = 0.0f;
        }
        else if (0.0f == ship->unk3C && ship->unk60 <= 0.0f && ship->unk48 >= 0.0f) {
            ship->unk48 = 0.0f;
        }
        if (ship->unk6C >= 6.0f) {
            ship->unk6C = 6.0f;
        }
        break;
    case 2:
        ship->unk70 = 0.4f;
        ship->unk6C += ship->unk70;
        ship->unk44 += ship->unk50;
        ship->unk48 += ship->unk54;
        if (ship->unk44 >= 1.0f) {
            ship->unk44 = 1.0f;
        }
        else if (ship->unk44 <= -1.0f) {
            ship->unk44 = -1.0f;
        }
        else if (0.0f == ship->unk38 && ship->unk5C >= 0.0f && ship->unk44 <= 0.0f) {
            ship->unk44 = 0.0f;
        }
        else if (0.0f == ship->unk38 && ship->unk5C <= 0.0f && ship->unk44 >= 0.0f) {
            ship->unk44 = 0.0f;
        }
        if (ship->unk48 >= 1.0f) {
            ship->unk48 = 1.0f;
        }
        else if (ship->unk48 <= -1.0f) {
            ship->unk48 = -1.0f;
        }
        else if (0.0f == ship->unk3C && ship->unk60 >= 0.0f && ship->unk48 <= 0.0f) {
            ship->unk48 = 0.0f;
        }
        else if (0.0f == ship->unk3C && ship->unk60 <= 0.0f && ship->unk48 >= 0.0f) {
            ship->unk48 = 0.0f;
        }
        if (ship->unk6C >= 12.0f) {
            ship->unk6C = 12.0f;
        }
        break;
    }
    ship->unk14 += ship->unk6C * ship->unk38;
    ship->unk18 += ship->unk6C * ship->unk3C;
    ship->unk1C += ship->unk6C * ship->unk40;
    Hu3DModelPosSet(ship->mdlId, ship->unk14, ship->unk18, ship->unk1C);
    Hu3DModelRotSet(ship->mdlId, -45.0 * ship->unk48, 45.0f * ship->unk44, ship->unk40);
    ship->unk68 = (ship->unk18 - ship->unk74) / -100.0f;
    if (ship->unk68 >= 0.0f) {
        MgScoreValueSet(lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->score, ship->unk68);
    }
    if (lbl_1_bss_258C->mode > 3 && fn_1_7034()) {
        MgTimerModeOffSet(lbl_1_bss_258C->timer);
        return 1;
    }
    return 0;
}

void fn_1_2CD0(u8 mot)
{
    M787_SHIP *ship = lbl_1_bss_258C->ship;
    if (ship != NULL) {
        Hu3DMotionSet(ship->mdlId, ship->motId[mot]);
        if (mot == 0) {
            Hu3DModelAttrSet(ship->mdlId, HU3D_MOTATTR_LOOP);
        }
        else {
            Hu3DModelAttrReset(ship->mdlId, HU3D_MOTATTR_LOOP);
            Hu3DMotionAttrSet(ship->motId[mot], ship->motAttr[mot].attr);
        }
        Hu3DMotionTimeSet(ship->mdlId, 0.0f);
        Hu3DMotionSpeedSet(ship->mdlId, 1.0f);
    }
}

void fn_1_2DB8(void)
{
    M787_SHIP *ship = lbl_1_bss_258C->ship;
    ship->unk14 = 0.0f;
    ship->unk18 = 0.0f;
    ship->unk1C = 0.0f;
    ship->objPos.x = 0.0f;
    ship->objPos.y = 0.0f;
    ship->objPos.z = 0.0f;
    ship->objPos2.x = 0.0f;
    ship->objPos2.y = 0.0f;
    ship->objPos2.z = 0.0f;
    ship->unk38 = 0.0f;
    ship->unk3C = -1.0f;
    ship->unk40 = 0.0f;
    ship->unk6C = 12.0f;
    ship->unk1 = 2;
    ship->unk3 = 0;
    ship->unk2 = 0;
    if (lbl_1_bss_258C->flag3) {
        ship->unk74 = 45.0f;
    }
    else {
        ship->unk74 = 30.0f;
    }
    ship->unk50 = 0.0f;
    ship->unk54 = 0.0f;
    ship->unk58 = 0.0f;
    ship->unk44 = 0.0f;
    ship->unk48 = 0.0f;
    ship->unk4C = 0.0f;
    {
        M787_SHIP *ship2 = lbl_1_bss_258C->ship;
        if (ship2 != NULL) {
            Hu3DMotionSet(ship2->mdlId, ship2->motId[0]);
            Hu3DModelAttrSet(ship2->mdlId, HU3D_MOTATTR_LOOP);
            Hu3DMotionTimeSet(ship2->mdlId, 0.0f);
            Hu3DMotionSpeedSet(ship2->mdlId, 1.0f);
        }
    }
    Hu3DModelObjPosGet(lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->mdlId, lbl_1_data_13C[lbl_1_bss_258C->cur].name, &ship->objPos);
    Hu3DModelObjPosGet(lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->unkA, lbl_1_data_28C, &ship->objPos2);
    ship->unk14 = ship->objPos.x + ship->objPos2.x;
    ship->unk18 = ship->objPos.y + ship->objPos2.y;
    if (lbl_1_bss_258C->flag3) {
        ship->unk18 = (ship->objPos.y + ship->objPos2.y) + lbl_1_data_88[lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->charNo];
    }
    else {
        ship->unk18 = 30.0f + (ship->objPos.y + ship->objPos2.y);
    }
    if (lbl_1_bss_258C->flag3) {
        ship->unk1C = -105.0f;
    }
    else {
        ship->unk1C = -120.0f;
    }
    Hu3DModelPosSet(ship->mdlId, ship->unk14, ship->unk18, ship->unk1C);
    Hu3DModelRotSet(ship->mdlId, ship->unk38, ship->unk3C, ship->unk40);
}

void fn_1_319C(void)
{
    M787_PLAYER *player = lbl_1_bss_258C->player[0];
    M787_SHIP *ship;
    s32 i;
    ship = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M787_SHIP), HU_MEMNUM_OVL);
    memset(ship, 0, sizeof(M787_SHIP));
    if (lbl_1_bss_258C->flag3) {
        ship->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_15C[2], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelLayerSet(ship->mdlId, 4);
        ship->motAttr = lbl_1_data_24C;
    }
    else {
        ship->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_15C[0], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelLayerSet(ship->mdlId, 4);
        ship->motAttr = lbl_1_data_22C;
    }
    for (i = 0; i < 4; i++) {
        if (ship->motAttr[i].dataNum != -1) {
            ship->motId[i] = Hu3DJointMotion(ship->mdlId, HuDataSelHeapReadNum(ship->motAttr[i].dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
        }
    }
    lbl_1_bss_258C->ship = ship;
    fn_1_2DB8();
}

M787_PLAYER *fn_1_3300(s16 playerNo)
{
    M787_PLAYER *player;
    s32 i = 0;
    player = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M787_PLAYER), HU_MEMNUM_OVL);
    memset(player, 0, sizeof(M787_PLAYER));
    player->unk8 = lbl_1_bss_258C->playerNum;
    player->charNo = GwPlayerConf[playerNo].charNo;
    player->unkA = CharModelCreate(player->charNo, 4);
    player->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_13C[player->unk8 - 1].id, HU_MEMNUM_OVL, HEAP_MODEL));
    player->padNo = GwPlayerConf[playerNo].padNo;
    Hu3DModelLayerSet(player->unkA, 0);
    Hu3DModelAttrSet(player->mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelPosSet(player->mdlId, 0.0f, 0.0f, -150.0f);
    Hu3DModelHookSet(player->mdlId, lbl_1_data_13C[player->unk8 - 1].name, player->unkA);
    Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
    player->mot = lbl_1_data_1FC;
    player->mot[3].dataNum = lbl_1_data_58[player->charNo];
    for (i = 0; i < 6; i++) {
        player->motId[i] = CharMotionCreate(player->charNo, player->mot[i].dataNum);
    }
    CharMotionShiftSet(player->charNo, player->motId[0], 0.0f, 0.0f, player->mot[0].attr);
    player->scoreBox = MgScoreBoxCreate(0x72, 0x30);
    MgScoreBoxCharColorSet(player->scoreBox, playerNo);
    MgScoreBoxTPLvlSet(player->scoreBox, 1.0f);
    MgScoreBoxDispSet(player->scoreBox, FALSE);
    MgScoreBoxPosSet(player->scoreBox, 499.0f, 61.0f);
    player->score = MgScoreCreate(0xBA001C, 0xBA0021, FALSE);
    MgScoreDigitNumSet(player->score, 4);
    MgScoreValueIntSet(player->score, 0);
    MgScoreSpeedSet(player->score, 1);
    MgScoreTPLvlSet(player->score, 1.0f);
    MgScoreColorSet(player->score, 0xFF, 0xFF, 0xFF);
    MgScoreDispOff(player->score);
    MgScorePosSet(player->score, 462.0f, 61.0f);
    MgScorePriSet(player->score, 10);
    return player;
}

void fn_1_35F4(void)
{
    s32 i = 0;
    for (i = 0; i < 4; i++) {
        if (!omPadDisableChk(GwPlayerConf[i].padNo)) {
            lbl_1_bss_258C->playerNum++;
            lbl_1_bss_258C->player[i] = fn_1_3300(i);
        }
        else {
            lbl_1_bss_258C->player[i] = NULL;
        }
    }
    fn_1_38E8();
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_258C->player[i] != NULL) {
            lbl_1_bss_258C->cur = i;
            Hu3DModelPosSet(lbl_1_bss_258C->player[i]->mdlId, 0.0f, 0.0f, -150.0f);
            Hu3DMotionOverlaySet(lbl_1_bss_258C->player[i]->unkA, lbl_1_bss_258C->player[i]->motId[2]);
            break;
        }
    }
}

void fn_1_377C(void)
{
    s16 motId = Hu3DMotionIDGet(lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->unkA);
    if (motId == lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->motId[3] && Hu3DMotionEndCheck(lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->unkA)) {
        Hu3DMotionOverlayReset(lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->unkA);
        Hu3DMotionOverlaySet(lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->unkA, lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->motId[0]);
    }
}

void fn_1_38E8(void)
{
    s32 i = 0;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_258C->player[i] != NULL) {
            Hu3DModelPosSet(lbl_1_bss_258C->player[i]->mdlId, (1000.0f / (lbl_1_bss_258C->playerNum + 1)) * lbl_1_bss_258C->player[i]->unk8 - 500.0f, 0.0f, -500.0f);
            Hu3DModelRotSet(lbl_1_bss_258C->player[i]->mdlId, 0.0f, 0.0f, 0.0f);
            Hu3DModelRotSet(lbl_1_bss_258C->player[i]->unkA, 0.0f, 0.0f, 0.0f);
            Hu3DMotionOverlayReset(lbl_1_bss_258C->player[i]->unkA);
            CharMotionShiftSet(lbl_1_bss_258C->player[i]->charNo, lbl_1_bss_258C->player[i]->motId[0], 0.0f, 0.0f, lbl_1_bss_258C->player[i]->mot[0].attr);
        }
    }
}

void fn_1_3B3C(void)
{
    M787_SEA *sea = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M787_SEA), HU_MEMNUM_OVL);
    lbl_1_bss_258C->sea = sea;
    memset(sea, 0, sizeof(M787_SEA));
    sea->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_15C[1], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(sea->mdlId, 0);
    sea->unk10 = 0.0f;
    sea->unk14 = 0.0f;
    sea->unk18 = 0.0f;
    sea->unk1C = 0.0f;
    sea->unk20 = 0.0f;
    sea->unk24 = 0.0f;
    Hu3DModelPosSet(sea->mdlId, sea->unk10, sea->unk14, sea->unk18);
    Hu3DModelRotSet(sea->mdlId, sea->unk20, sea->unk1C, sea->unk24);
    Hu3DModelAttrSet(sea->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(sea->mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DMotionTimeSet(sea->mdlId, 0.0f);
    Hu3DMotionSpeedSet(sea->mdlId, 1.0f);
}

void fn_1_3C8C(void)
{
    M787_SHIP *ship = lbl_1_bss_258C->ship;
    M787_SEA *sea = lbl_1_bss_258C->sea;
    if (sea->flag0 == 0 && ship->unk18 < -3000.0f) {
        Hu3DModelAttrReset(sea->mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(sea->mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DMotionTimeSet(sea->mdlId, 0.0f);
        Hu3DMotionSpeedSet(sea->mdlId, 1.0f);
        sea->flag0 = 1;
    }
}

void fn_1_3D5C(s16 mdlId)
{
    HuVecF pos = { -2000.0f, 10000.0f, -400.0f };
    HuVecF dir = { -0.4f, -0.8f, -0.8f };
    GXColor color = { 0x00, 0xFF, 0xFF, 0x00 };
    lbl_1_bss_258C->sea->lightId = Hu3DLLightCreateV(mdlId, &pos, &dir, &color);
    Hu3DLLightSpotSet(mdlId, lbl_1_bss_258C->sea->lightId, 45.0f, GX_SP_COS);
    Hu3DLLightStaticSet(mdlId, lbl_1_bss_258C->sea->lightId, TRUE);
    Hu3DLLightInfinitytSet(mdlId, lbl_1_bss_258C->sea->lightId);
    Hu3DModelAmbSet(mdlId, 0.0f, 1.0f, 1.0f);
}

void fn_1_3EA8(void)
{
    fn_1_3ED8();
    fn_1_5458();
    fn_1_5914();
    fn_1_5E88();
    fn_1_56FC();
}

void fn_1_3ED8(void)
{
    M787_EFF *eff = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M787_EFF), HU_MEMNUM_OVL);
    memset(eff, 0, sizeof(M787_EFF));
    eff->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0xA5002E, HU_MEMNUM_OVL, HEAP_MODEL));
    if (lbl_1_bss_258C->flag3) {
        Hu3DModelScaleSet(eff->mdlId, 1.5f, 1.5f, 1.5f);
    }
    else {
        Hu3DModelScaleSet(eff->mdlId, 1.0f, 1.0f, 1.0f);
    }
    Hu3DModelLayerSet(eff->mdlId, 5);
    Hu3DModelPosSet(eff->mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelTPLvlSet(eff->mdlId, 1.0f);
    Hu3DMotionSpeedSet(eff->mdlId, 0.3f);
    Hu3DModelAttrSet(eff->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(eff->mdlId, HU3D_MOTATTR_LOOP);
    if (!lbl_1_bss_258C->flag3) {
        eff->anim = HuSprAnimRead(HuDataRead(0xA50032));
    }
    else {
        eff->anim = HuSprAnimRead(HuDataRead(0xA50033));
    }
    eff->partId = Hu3DParticleCreate(eff->anim, 10);
    Hu3DModelPosSet(eff->partId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(eff->partId, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(eff->partId, 5);
    Hu3DParticleColSet(eff->partId, 0xFF, 0xFF, 0xFF);
    Hu3DParticleTPLvlSet(eff->partId, 0.0f);
    if (lbl_1_bss_258C->flag3) {
        Hu3DParticleScaleSet(eff->partId, 40.0f);
    }
    else {
        Hu3DParticleScaleSet(eff->partId, 20.0f);
    }
    Hu3DParticleAttrSet(eff->partId, 1);
    Hu3DModelCameraSet(eff->partId, 1);
    Hu3DParticleHookSet(eff->partId, fn_1_46D4);
    eff->anim2 = HuSprAnimRead(HuDataRead(0xA50030));
    eff->partId2 = Hu3DParticleCreate(eff->anim2, 400);
    Hu3DModelPosSet(eff->partId2, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(eff->partId2, 5);
    Hu3DParticleColSet(eff->partId2, 0xFF, 0xFF, 0xFF);
    Hu3DParticleTPLvlSet(eff->partId2, 1.0f);
    if (lbl_1_bss_258C->flag3) {
        Hu3DParticleScaleSet(eff->partId2, 40.0f);
    }
    else {
        Hu3DParticleScaleSet(eff->partId2, 20.0f);
    }
    Hu3DParticleAttrSet(eff->partId2, 1);
    Hu3DModelCameraSet(eff->partId2, 1);
    Hu3DParticleBlendModeSet(eff->partId2, 1);
    Hu3DParticleHookSet(eff->partId2, fn_1_4D60);
    lbl_1_bss_258C->eff = eff;
}

s32 fn_1_4294(void)
{
    M787_EFF *eff = lbl_1_bss_258C->eff;
    switch (eff->step) {
        case 0:
            eff->flag0 = 0;
            eff->flag1 = 0;
            eff->time = 0.0f;
            eff->flag2 = 1;
            eff->flag3 = 1;
            fn_1_467C();
            eff->step++;
            break;
        case 1:
            eff->flag0 = 1;
            eff->step++;
            break;
        case 2:
            if (eff->time > 3.0f) {
                fn_1_45D0();
                eff->step++;
            }
            break;
        case 3:
            if (eff->time > 20.0f) {
                M787_SHIP *ship = lbl_1_bss_258C->ship;
                if (ship != NULL) {
                    Hu3DMotionSet(ship->mdlId, ship->motId[1]);
                    Hu3DModelAttrReset(ship->mdlId, HU3D_MOTATTR_LOOP);
                    Hu3DMotionAttrSet(ship->motId[1], ship->motAttr[1].attr);
                    Hu3DMotionTimeSet(ship->mdlId, 0.0f);
                    Hu3DMotionSpeedSet(ship->mdlId, 1.0f);
                }
                eff->step++;
            }
            break;
        case 4:
            if (eff->time > 50.0f) {
                eff->flag1 = 1;
                eff->step++;
            }
            break;
        case 5:
            if (!fn_1_1E6C(0)) {
                eff->step++;
            }
            break;
        case 6:
            if (eff->time > 150.0f) {
                eff->step++;
            }
            break;
        case 7:
            return 0;
    }
    if (eff->step > 0) {
        eff->time += 1.0f;
    }
    return 1;
}

char lbl_1_data_2DC[] = "******** 0: Block Position Error x = %d, y = %d*******\n";
char lbl_1_data_314[] = "******** 1: Block Position Error x = %d, y = %d*******\n";
char lbl_1_data_34C[] = "******** 2: Block Position Error x = %d, y = %d*******\n";
char lbl_1_data_384[] = "******** 3: Block Position Error x = %d, y = %d*******\n";
char lbl_1_data_3BC[] = "******** 4: Block Position Error x = %d, y = %d*******\n";
char lbl_1_data_3F4[] = "******** 5: Block Position Error left = %d, right = %d Max = %d*******\n";
char lbl_1_data_43C[] = "******** left : %f ,right : %f *********\n";
char lbl_1_data_466[] = "******** 6: Block Position Error Width = %d, Height = %d *******\n";
char lbl_1_data_4A8[] = "******** 7: Block Position Over Width = %d,Height = %d *******\n";
char lbl_1_data_4E8[] = "******** : Block ReSet : %d Square, num =  %d*******\n";
char lbl_1_data_51E[] = "-------- Block Postion Error!! x = %d, y = %d--------------\n";
char lbl_1_data_55B[] = "-------- %dm Block Postion Clear!! --------------\n";
char lbl_1_data_58E[] = "******** : Block Max = %d : *******\n";
char lbl_1_data_5B3[] = " RESET \n";
char lbl_1_data_5BC[] = ": %d,%d :\n";
char lbl_1_data_5C7[] = "POS SET \n";
char lbl_1_data_5D1[] = "Result %d\n";
char lbl_1_data_5DC[] = "----------------M787_MINIGAMEDLLSTART--------------------\n";
char lbl_1_data_617[] = "----------------M787_MINIGAMEDLLEND--------------------\n";
char lbl_1_data_650[] = "X:%f";
char lbl_1_data_655[] = "Y:%f";
char lbl_1_data_65A[] = "Z:%f";
char lbl_1_data_65F[] = "Zoom:%f";
char lbl_1_data_667[] = "posX:%f";
char lbl_1_data_66F[] = "posY:%f";
char lbl_1_data_677[] = "posZ:%f";
char lbl_1_data_67F[] = "score:%f";
char lbl_1_data_688[] = "MC_GP";
char lbl_1_data_68E[] = "MC_KOOPA";
char lbl_1_data_697[] = "MC_MINIGAME";

void fn_1_44F8(void)
{
    lbl_1_bss_258C->eff->flag0 = 0;
    lbl_1_bss_258C->eff->flag1 = 0;
    lbl_1_bss_258C->eff->flag2 = 1;
    lbl_1_bss_258C->eff->flag3 = 1;
    lbl_1_bss_258C->eff->time = 0.0f;
    lbl_1_bss_258C->eff->step = 0;
    fn_1_467C();
}

void fn_1_45D0(void)
{
    Hu3DModelPosSet(lbl_1_bss_258C->eff->mdlId, lbl_1_bss_258C->ship->unk14, lbl_1_bss_258C->ship->unk18, lbl_1_bss_258C->ship->unk1C);
    Hu3DModelAttrReset(lbl_1_bss_258C->eff->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_258C->eff->mdlId, HU3D_MOTATTR_PAUSE);
}

void fn_1_467C(void)
{
    Hu3DModelAttrSet(lbl_1_bss_258C->eff->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_258C->eff->mdlId, HU3D_MOTATTR_PAUSE);
}

void fn_1_46D4(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 i = 0;
    float t;
    if (lbl_1_bss_258C->eff->flag2 != 0 || particleP->count == 0) {
        data = particleP->data;
        lbl_1_bss_258C->eff->flag2 = 0;
        for (i = 0; i < particleP->maxCnt; i++, data++) {
            data->time = 0;
            if (lbl_1_bss_258C->flag3) {
                data->scale = 60.0f;
            }
            else {
                data->scale = 40.0f;
            }
            data->zRot = 0.0f;
        }
    }
    data = particleP->data;
    if (data->time == 1) {
        lbl_1_bss_258C->eff->startTime = lbl_1_bss_258C->eff->time;
    }
    for (i = 0; i < particleP->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                if (lbl_1_bss_258C->eff->flag0 != 0) {
                    data->time++;
                }
                data->vel.x = 0.0f;
                data->vel.y = 0.0f;
                data->vel.z = 0.0f;
                data->accel.x = 0.0f;
                data->accel.y = 0.0f;
                data->accel.z = 0.0f;
                data->speedDecay = 0.0f;
                data->colorIdx = 0.0f;
                data->scaleBase = 0.0f;
                data->pos.x = lbl_1_bss_258C->ship->unk14;
                data->pos.y = lbl_1_bss_258C->ship->unk18;
                data->pos.z = 50.0f + lbl_1_bss_258C->ship->unk1C;
                break;
            case 1:
                data->color.r = 0xFF;
                data->color.g = 0xFF;
                data->color.b = 0xFF;
                data->parManId = frandmod(360);
                if (lbl_1_bss_258C->flag3) {
                    data->accel.x = 1.0f + 1.3f * (s32)(frand() & 0x18);
                    data->accel.z = 1.0f + 1.5f * (s32)(frand() & 5);
                }
                else {
                    data->accel.x = 1.0f + (s32)(frand() & 0x18);
                    data->accel.z = (s32)((frand() & 5) + 1);
                }
                data->accel.y = data->accel.x;
                data->accel.z /= 10.0f;
                data->time++;
                break;
            case 2:
                t = lbl_1_bss_258C->eff->time - lbl_1_bss_258C->eff->startTime;
                if (t <= 45.0f) {
                    data->accel.x = data->accel.y * fn_1_B974(0.0f, t, 45.0f);
                }
                else if (t > 45.0f) {
                    data->accel.x = 0.0f;
                    data->accel.y = 0.0f;
                }
                data->vel.x = data->accel.x * sin(M_PI * data->parManId / 180.0);
                data->vel.y = data->accel.x * cos(M_PI * data->parManId / 180.0);
                PSVECAdd(&data->vel, &data->pos, &data->pos);
                data->zRot += data->accel.z;
                if (particleP->dataCnt <= 0) {
                    data->time++;
                }
                break;
            case 3:
                break;
        }
    }
    data = particleP->data;
    if (data->time == 2) {
        particleP->dataCnt--;
    }
    else if (data->time == 1) {
        particleP->dataCnt = 100;
    }
    else if (data->time < 1 || data->time > 2 || particleP->dataCnt <= 0) {
        particleP->dataCnt = 0;
    }
    Hu3DParticleTPLvlSet(lbl_1_bss_258C->eff->partId, particleP->dataCnt / 100.0f);
}

void fn_1_4D60(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 i = 0;
    float scaleSpeed;
    float angle;
    float speed;
    float fade;
    if (lbl_1_bss_258C->eff->flag3 != 0 || particleP->count == 0) {
        data = particleP->data;
        lbl_1_bss_258C->eff->flag3 = 0;
        for (i = 0; i < particleP->maxCnt; i++, data++) {
            data->time = 0;
            data->scale = 0.0f;
        }
    }
    data = particleP->data;
    if (lbl_1_bss_258C->flag3) {
        scaleSpeed = 0.125f;
    }
    else {
        scaleSpeed = 1.0f / 12.0f;
    }
    fade = 2.0f;
    for (i = 0; i < particleP->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                if (lbl_1_bss_258C->eff->flag1 != 0) {
                    if (particleP->count > i - 1) {
                        data->time = 1;
                    }
                }
                else {
                    particleP->count = 0;
                }
                data->scale = 0.0f;
                data->vel.x = 0.0f;
                data->vel.y = 0.0f;
                data->vel.z = 0.0f;
                data->color.r = 0xFF;
                data->color.g = 0xFF;
                data->color.b = 0xFF;
                data->color.a = 0xFF;
                if (lbl_1_bss_258C->flag3) {
                    data->pos.x = lbl_1_bss_258C->ship->unk14 + (s32)(frand() & 0x2D) - 22.0f;
                    data->pos.y = lbl_1_bss_258C->ship->unk18 + (s32)(frand() & 0x2D) - 45.0f;
                    data->pos.z = 10.0f;
                }
                else {
                    data->pos.x = lbl_1_bss_258C->ship->unk14 + (s32)(frand() & 0x1E) - 15.0f;
                    data->pos.y = lbl_1_bss_258C->ship->unk18 + (s32)(frand() & 0x1E) - 30.0f;
                }
                if (i % 2) {
                    data->pos.z = 60.0f + lbl_1_bss_258C->ship->unk1C;
                }
                else {
                    data->pos.z = lbl_1_bss_258C->ship->unk1C - 20.0f;
                }
                break;
            case 1:
                data->vel.y = (s32)(frand() & 3);
                data->vel.y = 1.5f + data->vel.y / 10.0f;
                if (lbl_1_bss_258C->flag3) {
                    data->scale = 30.0f + (s32)(frand() & 0x10);
                }
                else {
                    data->scale = 20.0f + (s32)(frand() & 0x10);
                }
                data->time = 2;
                break;
            case 2:
                data->scale += scaleSpeed;
                speed = (s32)(frand() & 3);
                angle = (s32)(frand() & 0x168);
                data->vel.x = speed * sin(M_PI * angle / 180.0);
                PSVECAdd(&data->vel, &data->pos, &data->pos);
                data->vel.x *= 0.999f;
                data->color.a -= fade;
                if (data->color.a <= 3.0f) {
                    data->color.r = 0;
                    data->color.g = 0;
                    data->color.b = 0;
                    data->color.a = 0;
                    data->scale = 0.0f;
                    data->time = 3;
                }
                break;
            case 3:
                data->color.a = 0;
                data->scale = 0.0f;
                break;
        }
        if (data->pos.y >= 0.0f) {
            data->pos.z = -3000.0f;
        }
    }
}

void fn_1_5458(void)
{
    M787_MDL *mdl = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M787_MDL), HU_MEMNUM_OVL);
    memset(mdl, 0, sizeof(M787_MDL));
    mdl->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0xA5002D, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(mdl->mdlId, 5);
    if (lbl_1_bss_258C->flag3) {
        Hu3DModelScaleSet(mdl->mdlId, 2.25f, 1.0f, 2.25f);
    }
    else {
        Hu3DModelScaleSet(mdl->mdlId, 1.5f, 1.0f, 1.5f);
    }
    Hu3DModelAttrSet(mdl->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdl->mdlId, HU3D_MOTATTR_PAUSE);
    mdl->unk10 = 0.0f;
    mdl->unk14 = 0.0f;
    mdl->unk18 = 20.0f;
    Hu3DModelPosSet(mdl->mdlId, mdl->unk10, mdl->unk14, mdl->unk18);
    lbl_1_bss_258C->unk42C = mdl;
}

void fn_1_55B0(void)
{
    Hu3DModelPosSet(lbl_1_bss_258C->unk42C->mdlId, lbl_1_bss_258C->unk42C->unk10, lbl_1_bss_258C->unk42C->unk14, lbl_1_bss_258C->unk42C->unk18);
    Hu3DModelAttrReset(lbl_1_bss_258C->unk42C->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_258C->unk42C->mdlId, HU3D_MOTATTR_PAUSE);
}

void fn_1_565C(void)
{
    Hu3DModelAttrSet(lbl_1_bss_258C->unk42C->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_258C->unk42C->mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DMotionTimeSet(lbl_1_bss_258C->unk42C->mdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_258C->unk42C->mdlId, 1.0f);
}

void fn_1_56FC(void)
{
    M787_MDL *mdl = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M787_MDL), HU_MEMNUM_OVL);
    memset(mdl, 0, sizeof(M787_MDL));
    mdl->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0xA5002F, HU_MEMNUM_OVL, HEAP_MODEL));
    if (lbl_1_bss_258C->flag3) {
        Hu3DModelScaleSet(mdl->mdlId, 1.5f, 1.5f, 1.5f);
    }
    else {
        Hu3DModelScaleSet(mdl->mdlId, 1.0f, 1.0f, 1.0f);
    }
    Hu3DModelLayerSet(mdl->mdlId, 5);
    Hu3DModelAttrSet(mdl->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdl->mdlId, HU3D_MOTATTR_PAUSE);
    lbl_1_bss_258C->unk430 = mdl;
}

void fn_1_5810(void)
{
    Hu3DModelPosSet(lbl_1_bss_258C->unk430->mdlId, lbl_1_bss_258C->ship->unk14, lbl_1_bss_258C->ship->unk18, lbl_1_bss_258C->ship->unk1C);
    Hu3DModelAttrReset(lbl_1_bss_258C->unk430->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_258C->unk430->mdlId, HU3D_MOTATTR_PAUSE);
}

void fn_1_58BC(void)
{
    Hu3DModelAttrSet(lbl_1_bss_258C->unk430->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_258C->unk430->mdlId, HU3D_MOTATTR_PAUSE);
}

void fn_1_5914(void)
{
    M787_FLAGS *obj = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M787_FLAGS), HU_MEMNUM_OVL);
    memset(obj, 0, sizeof(M787_FLAGS));
    obj->anim = HuSprAnimRead(HuDataRead(0xA50030));
    obj->partId = Hu3DParticleCreate(obj->anim, 5);
    Hu3DModelPosSet(obj->partId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->partId, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(obj->partId, 5);
    Hu3DParticleColSet(obj->partId, 0xFF, 0xFF, 0xFF);
    Hu3DParticleTPLvlSet(obj->partId, 1.0f);
    if (lbl_1_bss_258C->flag3) {
        Hu3DParticleScaleSet(obj->partId, 30.0f);
    }
    else {
        Hu3DParticleScaleSet(obj->partId, 20.0f);
    }
    Hu3DParticleAttrSet(obj->partId, 1);
    Hu3DModelCameraSet(obj->partId, 1);
    Hu3DParticleBlendModeSet(obj->partId, 1);
    Hu3DParticleHookSet(obj->partId, fn_1_5A98);
    lbl_1_bss_258C->unk424 = obj;
}

void fn_1_5A98(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 i = 0;
    float scaleSpeed;
    float angle;
    float speed;
    if (particleP->count == 0) {
        data = particleP->data;
        for (i = 0; i < particleP->maxCnt; i++, data++) {
            data->time = 0;
            data->scale = 0.0f;
        }
    }
    data = particleP->data;
    if (lbl_1_bss_258C->flag3) {
        scaleSpeed = -0.125f;
    }
    else {
        scaleSpeed = -1.0f / 12.0f;
    }
    for (i = 0; i < particleP->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                data->scale = 0.0f;
                data->vel.x = 0.0f;
                data->vel.y = 0.0f;
                data->vel.z = 0.0f;
                data->color.r = 0xFF;
                data->color.g = 0xFF;
                data->color.b = 0xFF;
                data->pos.x = lbl_1_bss_258C->ship->unk14;
                data->pos.y = lbl_1_bss_258C->ship->unk18;
                data->pos.z = lbl_1_bss_258C->ship->unk1C;
                if (abs(frandmod(400)) >= 395 && lbl_1_bss_258C->unk424->flag0 != 0) {
                    data->time = 1;
                }
                break;
            case 1:
                data->vel.y = 5.0f;
                if (lbl_1_bss_258C->flag3) {
                    data->scale = 30.0f * (s32)frandmod(2);
                }
                else {
                    data->scale = 20.0f * (s32)frandmod(2);
                }
                data->time = 2;
                break;
            case 2:
                data->scale += scaleSpeed;
                speed = (s32)frandmod(3);
                angle = (s32)frandmod(360);
                data->vel.x = speed * sin(M_PI * angle / 180.0);
                PSVECAdd(&data->vel, &data->pos, &data->pos);
                data->vel.x *= 0.999f;
                if (data->scale <= 0.0f) {
                    data->time = 3;
                }
                break;
            case 3:
                data->time = 0;
                break;
        }
        if (data->pos.y >= 0.0f) {
            data->pos.z = -3000.0f;
        }
    }
}

void fn_1_5E88(void)
{
    M787_FLAGS *obj = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M787_FLAGS), HU_MEMNUM_OVL);
    memset(obj, 0, sizeof(M787_FLAGS));
    obj->anim = HuSprAnimRead(HuDataRead(0xA50031));
    obj->partId = Hu3DParticleCreate(obj->anim, 300);
    Hu3DModelPosSet(obj->partId, 0.0f, -22000.0f, 0.0f);
    Hu3DModelScaleSet(obj->partId, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(obj->partId, 5);
    Hu3DParticleColSet(obj->partId, 0, 0, 0);
    Hu3DParticleTPLvlSet(obj->partId, 1.0f);
    Hu3DParticleScaleSet(obj->partId, 40.0f);
    Hu3DParticleAttrSet(obj->partId, 1);
    Hu3DModelCameraSet(obj->partId, 1);
    Hu3DParticleBlendModeSet(obj->partId, 1);
    Hu3DParticleHookSet(obj->partId, fn_1_5FD8);
    lbl_1_bss_258C->unk428 = obj;
}

void fn_1_5FD8(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 i = 0;
    float colorStep;
    float scaleSpeed;
    if (particleP->count == 0) {
        data = particleP->data;
        for (i = 0; i < particleP->maxCnt; i++, data++) {
            data->time = 0;
            data->scale = 0.0f;
        }
    }
    data = particleP->data;
    scaleSpeed = -1.0f / 24.0f;
    colorStep = 5.6666665f;
    for (i = 0; i < particleP->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                data->scale = 0.0f;
                data->vel.x = 0.0f;
                data->vel.y = 0.0f;
                data->vel.z = 0.0f;
                data->color.r = 0;
                data->color.g = 0;
                data->color.b = 0;
                data->pos.x = (s32)frandmod(1000) - 500.0f;
                data->pos.y = (s32)frandmod(6000) - 500.0f;
                data->pos.z = 0.0f;
                if (abs(frandmod(400)) >= 395) {
                    data->time = 1;
                }
                break;
            case 1:
                data->vel.y = -1.25f;
                data->scale = 20.0f * (s32)frandmod(2);
                data->time = 2;
                break;
            case 2:
                data->scale += scaleSpeed;
                PSVECAdd(&data->vel, &data->pos, &data->pos);
                if (data->color.r < 240) {
                    data->color.r += colorStep;
                    data->color.g += colorStep;
                    data->color.b += colorStep;
                }
                if (data->scale <= 0.0f) {
                    data->time = 3;
                }
                break;
            case 3:
                data->time = 0;
                break;
        }
    }
}

void fn_1_6340(void)
{
    M787_STAGE *stage;
    s32 i = 0;
    s16 link2;
    s16 link;
    stage = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M787_STAGE), HU_MEMNUM_OVL);
    lbl_1_bss_258C->stage = stage;
    memset(lbl_1_bss_258C->stage, 0, sizeof(M787_STAGE));
    for (i = 0; i < 7; i++) {
        stage->part[0].mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_DC[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(stage->part[0].mdlId[i], HU3D_MOTATTR_LOOP);
        Hu3DModelCameraSet(stage->part[0].mdlId[i], 1);
    }
    Hu3DModelLayerSet(stage->part[0].mdlId[0], 2);
    Hu3DModelLayerSet(stage->part[0].mdlId[1], 3);
    Hu3DModelLayerSet(stage->part[0].mdlId[2], 3);
    Hu3DModelLayerSet(stage->part[0].mdlId[3], 4);
    Hu3DModelLayerSet(stage->part[0].mdlId[4], 4);
    Hu3DModelLayerSet(stage->part[0].mdlId[5], 4);
    Hu3DModelLayerSet(stage->part[0].mdlId[6], 4);
    for (i = 0; i < 2; i++) {
        stage->part[1].mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_F8[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(stage->part[1].mdlId[i], HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(stage->part[1].mdlId[i], 0);
        Hu3DModelCameraSet(stage->part[1].mdlId[i], 1);
    }
    for (i = 0; i < 1; i++) {
        stage->part[2].mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_100[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(stage->part[2].mdlId[i], HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(stage->part[2].mdlId[i], 0);
        Hu3DModelCameraSet(stage->part[2].mdlId[i], 1);
    }
    if (!lbl_1_bss_258C->flag4 && !lbl_1_bss_258C->flag3) {
        stage->mdl[1] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_16C[1], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(stage->mdl[1], 1);
        Hu3DModelLayerSet(stage->mdl[1], 1);
    }
    else {
        stage->mdl[1] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_16C[0], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(stage->mdl[1], 1);
        Hu3DModelLayerSet(stage->mdl[1], 1);
    }
    if (!lbl_1_bss_258C->flag4 && !lbl_1_bss_258C->flag3) {
        for (i = 0; i < 30; i++) {
            if (i == 0) {
                link = Hu3DModelCreate(HuDataSelHeapReadNum(0xA50026, HU_MEMNUM_OVL, HEAP_MODEL));
                stage->part[3].mdlId[0] = link;
                Hu3DModelPosSet(stage->part[3].mdlId[0], 0.0f, -21000.0f, 0.0f);
            }
            else {
                stage->part[3].mdlId[i] = Hu3DModelLink(link);
                Hu3DModelLayerSet(stage->part[3].mdlId[i], 2);
                Hu3DModelPosSet(stage->part[3].mdlId[i], 0.0f, -21000.0f - (i * 500), 0.0f);
            }
        }
    }
    stage->mdl[0] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_168[0], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(stage->mdl[0], 1);
    Hu3DModelLayerSet(stage->mdl[0], 4);
    link2 = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_174[0], HU_MEMNUM_OVL, HEAP_MODEL));
    stage->mdl[2] = link2;
    Hu3DModelPosSet(stage->mdl[2], 0.0f, -1000.0f, 0.0f);
    Hu3DModelCameraSet(stage->mdl[2], 1);
    Hu3DModelLayerSet(stage->mdl[2], 4);
    Hu3DModelAttrSet(stage->mdl[2], HU3D_MOTATTR_LOOP);
    for (i = 0; i < 22; i++) {
        if (stage->mdl[i + 2] == 0) {
            stage->mdl[i + 2] = Hu3DModelLink(link2);
            Hu3DModelPosSet(stage->mdl[i + 2], 0.0f, -1000.0f * i - 2000.0f, 0.0f);
            Hu3DModelCameraSet(stage->mdl[i + 2], 1);
            Hu3DModelAttrSet(stage->mdl[i + 2], HU3D_MOTATTR_LOOP);
            Hu3DModelLayerSet(stage->mdl[i + 2], 4);
        }
    }
    fn_1_6A14();
}

void fn_1_6918(void)
{
    M787_STAGE *stage = lbl_1_bss_258C->stage;
    M787_SHIP *ship = lbl_1_bss_258C->ship;
    stage->part[1].pos.y = ship->unk18 / 4.0f;
    if (stage->part[1].pos.y >= 0.0f) {
        stage->part[1].pos.y = 0.0f;
    }
    stage->part[2].pos.y = ship->unk18 / 2.0f;
    if (stage->part[2].pos.y >= 0.0f) {
        stage->part[2].pos.y = 0.0f;
    }
    Hu3DModelPosSet(stage->part[1].mdlId[0], stage->part[1].pos.x, stage->part[1].pos.y, stage->part[1].pos.z);
    Hu3DModelPosSet(stage->part[2].mdlId[0], stage->part[2].pos.x, stage->part[2].pos.y, stage->part[2].pos.z);
}

void fn_1_6A14(void)
{
    lbl_1_bss_258C->refl = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M787_REFL), HU_MEMNUM_OVL);
    memset(lbl_1_bss_258C->refl, 0, sizeof(M787_REFL));
    lbl_1_bss_258C->refl->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_178[0], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_258C->refl->mdlId, 7);
    Hu3DModelMatHookSet(lbl_1_bss_258C->refl->mdlId, fn_1_6B70);
    lbl_1_bss_258C->refl->texBuf = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(640, 480, GX_TF_RGB565, GX_FALSE, 0), HU_MEMNUM_OVL);
    lbl_1_bss_258C->refl->anim = HuSprAnimRead(HuDataSelHeapReadNum(0x2B000A, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_258C->refl->anim2 = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_178[1], HU_MEMNUM_OVL, HEAP_MODEL));
}

void fn_1_6B70(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material)
{
    Mtx tmpMtx;
    Mtx resultMtx;
    Mtx lightMtx;
    Mtx invMtx;
    HU3D_CAMERA *camera = &Hu3DCamera[Hu3DCameraNo];
    GXColor color = { 0xFF, 0xFF, 0xFF, 0x00 };
    Hu3DFbCopyExec(0, 0, 640, 480, GX_TF_RGB565, 0, lbl_1_bss_258C->refl->texBuf);
    GXPixModeSync();
    Hu3DTexLoad(lbl_1_bss_258C->refl->texBuf, 640, 480, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, TRUE, GX_TEXMAP0);
    HuSprTexLoad(lbl_1_bss_258C->refl->anim, 0, GX_TEXMAP1, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    HuSprTexLoad(lbl_1_bss_258C->refl->anim2, 0, GX_TEXMAP2, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    C_MTXLightPerspective(lightMtx, camera->fov, camera->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXInverse(Hu3DCameraMtx, invMtx);
    PSMTXConcat(invMtx, drawObj->matrix, tmpMtx);
    PSMTXConcat(lightMtx, Hu3DCameraMtx, resultMtx);
    PSMTXConcat(resultMtx, tmpMtx, resultMtx);
    GXLoadTexMtxImm(resultMtx, GX_TEXMTX0, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTexCoordGen2(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD2, GX_TEXMAP2, GX_COLOR0);
    GXSetTevColor(GX_TEVREG0, color);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_CPREV, GX_CC_C0, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    PSMTXIdentity(resultMtx);
    mtxTransCat(resultMtx, lbl_1_bss_258C->refl->u, lbl_1_bss_258C->refl->v, 0.0f);
    lbl_1_bss_258C->refl->u += 0.0005f;
    lbl_1_bss_258C->refl->v += 0.0005f;
    mtxScaleCat(resultMtx, 0.5f, 0.5f, 0.5f);
    GXLoadTexMtxImm(resultMtx, GX_TEXMTX1, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetIndTexMtx(GX_ITM_0, lbl_1_data_274, -1);
    GXSetNumIndStages(1);
    GXSetNumTexGens(3);
    GXSetNumTevStages(2);
    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
}

s32 fn_1_7034(void)
{
    M787_SHIP *ship;
    s32 i = 0;
    float dx;
    float dy;
    float dist;
    ship = lbl_1_bss_258C->ship;
    if (ship->unk14 + ship->unk74 >= 500.0f || ship->unk14 - ship->unk74 <= -500.0f) {
        ship->unk2 = 1;
        return 1;
    }
    if (ship->unk18 + ship->unk74 >= 0.0f) {
        ship->unk18 = -ship->unk74;
        ship->unk54 = -0.05f;
        if (ship->unk48 < 0.0f) {
            ship->unk48 = 0.0f;
        }
    }
    if ((lbl_1_bss_258C->flag4 || lbl_1_bss_258C->flag3) && ship->unk18 - ship->unk74 <= -5000.0f) {
        ship->unk18 = -5000.0f;
        ship->unk54 = 0.05f;
        if (ship->unk48 > 0.0f) {
            ship->unk48 = 0.0f;
        }
        lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->unk0 = 1;
        return 1;
    }
    for (i = 0; i < 250; i++) {
        if (lbl_1_bss_258C->block[i] != NULL && lbl_1_bss_258C->block[i]->active) {
            dx = ship->unk14 - lbl_1_bss_258C->block[i]->x;
            dy = ship->unk18 - lbl_1_bss_258C->block[i]->y;
            dist = sqrt(dx * dx + dy * dy);
            if (dist <= ship->unk74 + lbl_1_bss_258C->block[i]->radius) {
                ship->unk2 = 1;
                return 1;
            }
        }
    }
    return 0;
}

void fn_1_74D4(void)
{
    s32 i = 0;
    s16 link;
    if (!lbl_1_bss_258C->flag4 && !lbl_1_bss_258C->flag3) {
        lbl_1_bss_4 = 240;
    }
    else {
        lbl_1_bss_4 = 50;
    }
    for (i = 0; i < 250; i++) {
        lbl_1_bss_258C->block[i] = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M787_BLOCK), HU_MEMNUM_OVL);
        memset(lbl_1_bss_258C->block[i], 0, sizeof(M787_BLOCK));
        if (i == 0) {
            link = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_104[0], HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_258C->block[i]->mdlId = link;
            Hu3DModelLayerSet(lbl_1_bss_258C->block[i]->mdlId, 0);
        }
        else {
            lbl_1_bss_258C->block[i]->mdlId = Hu3DModelLink(link);
            Hu3DModelLayerSet(lbl_1_bss_258C->block[i]->mdlId, 0);
        }
    }
    fn_1_93EC();
}

void fn_1_7678(void)
{
    s32 row;
    s32 col;
    s32 lastCol = 0;
    s32 lastRow = 0;
    s32 count = 0;
    for (row = 0; row < lbl_1_bss_4; row++) {
        for (col = 0; col < 10; col++) {
            if (lbl_1_bss_8[row][col] == 0) {
                lastCol = col;
                lastRow = row;
                count++;
            }
        }
        if (count == 0 || count == 1) {
            switch (count) {
                case 0:
                    count = abs(frandmod(8));
                    lbl_1_bss_8[row][count] = 0;
                    lbl_1_bss_8[row][count + 1] = 0;
                    lbl_1_bss_258C->blockNum -= 2;
                    OSReport(lbl_1_data_2DC, count, row + 1);
                    break;
                case 1:
                    count = (lastCol == 0) ? lastCol + 1 : lastCol - 1;
                    lbl_1_bss_8[row][count] = 0;
                    lbl_1_bss_258C->blockNum -= 1;
                    OSReport(lbl_1_data_314, count, row + 1);
                    break;
            }
        }
        lastCol = 0;
        lastRow = 0;
        count = 0;
    }
}

void fn_1_7838(void)
{
    s32 lastCol = 0;
    s32 lastRow = 0;
    s32 count = 0;
    s32 row;
    s32 col;
    for (row = 0; row < lbl_1_bss_4; row++) {
        for (col = 0; col < 10; col++) {
            if (col - 1 >= 0 && col + 1 <= 9 && count >= 0) {
                if (lbl_1_bss_8[row][col - 1] == 1 && lbl_1_bss_8[row][col] == 0 && lbl_1_bss_8[row][col + 1] == 1) {
                    lastCol = col;
                    lastRow = row;
                    count++;
                }
                else if ((lbl_1_bss_8[row][col - 1] == 0 && lbl_1_bss_8[row][col] == 0) || (lbl_1_bss_8[row][col + 1] == 0 && lbl_1_bss_8[row][col] == 0)) {
                    count = -1;
                    break;
                }
            }
        }
        if (count > 0) {
            lbl_1_bss_8[row][lastCol + 1] = 0;
            lbl_1_bss_258C->blockNum -= 1;
            OSReport(lbl_1_data_34C, lastCol + 1, row + 1);
        }
        lastCol = 0;
        lastRow = 0;
        count = 0;
    }
}

#pragma auto_inline on
void fn_1_7A50(void)
{
    s32 row;
    s32 col;
    for (row = 0; row < lbl_1_bss_4; row++) {
        for (col = 0; col < 10; col++) {
            if (col >= 3 && lbl_1_bss_8[row][col - 3] == 1 && lbl_1_bss_8[row][col - 2] == 1 && lbl_1_bss_8[row][col - 1] == 1 && lbl_1_bss_8[row][col] == 1) {
                lbl_1_bss_8[row][col] = 0;
                lbl_1_bss_258C->blockNum -= 1;
                OSReport(lbl_1_data_384, col + 1, row + 1);
            }
        }
    }
}
#pragma auto_inline reset

#pragma auto_inline on
void fn_1_7BA4(void)
{
    s32 col;
    s32 row;
    for (col = 0; col < 10; col++) {
        for (row = 0; row < lbl_1_bss_4; row++) {
            if (row >= 3 && lbl_1_bss_8[row - 3][col] == 1 && lbl_1_bss_8[row - 2][col] == 1 && lbl_1_bss_8[row - 1][col] == 1 && lbl_1_bss_8[row][col] == 1) {
                lbl_1_bss_8[row][col] = 0;
                lbl_1_bss_258C->blockNum -= 1;
                OSReport(lbl_1_data_3BC, col + 1, row + 1);
            }
        }
    }
}
#pragma auto_inline reset

#pragma auto_inline on
s32 fn_1_7CF8(void)
{
    s32 col;
    s32 left;
    s32 row;
    s32 right;
    float pctL;
    float pctR;
    right = 0;
    left = 0;
    pctL = 0.0f;
    pctR = 0.0f;
    for (col = 0; col < 10; col++) {
        for (row = 0; row < lbl_1_bss_4; row++) {
            if (lbl_1_bss_8[row][col] != 0) {
                if (col < 5) {
                    left++;
                }
                else if (col >= 5) {
                    right++;
                }
            }
        }
    }
    pctL = 100.0f * (left / lbl_1_bss_258C->blockNum);
    pctR = 100.0f * (right / lbl_1_bss_258C->blockNum);
    OSReport(lbl_1_data_3F4, left, right, lbl_1_bss_258C->blockNum);
    OSReport(lbl_1_data_43C, pctL, pctR);
    if (pctR >= 40.0f && pctR <= 60.0f) {
        return 0;
    }
    if ((float)left / (lbl_1_bss_258C->blockNum / 10) >= 4.0f && (float)left / (lbl_1_bss_258C->blockNum / 10) <= 6.0f) {
        return 0;
    }
    return 1;
}
#pragma auto_inline reset

void fn_1_8014(void)
{
    s8 found = 0;
    s32 col;
    s32 row;
    s32 pick;
    for (col = 0; col < 10; col++, found = 0) {
        for (row = 0; row < lbl_1_bss_4; row++) {
            if (lbl_1_bss_8[row][col] != 0) {
                found = 1;
                break;
            }
        }
        if (!found) {
            pick = abs(frandmod((s32)(lbl_1_bss_4 / 1.5f) - 11)) + 10;
            lbl_1_bss_8[pick][col] = 1;
            lbl_1_bss_258C->blockNum += 1;
            OSReport(lbl_1_data_466, col, pick);
        }
    }
    for (col = 4; col <= 5; col++, found = 0) {
        for (row = 10; row < 20; row++) {
            if (lbl_1_bss_8[row][col] != 0) {
                found = 1;
                break;
            }
        }
        if (!found) {
            pick = abs(frandmod(10)) + 10;
            lbl_1_bss_8[pick][col] = 1;
            lbl_1_bss_258C->blockNum += 1;
            OSReport(lbl_1_data_466, col, pick);
        }
    }
}

#pragma auto_inline on
void fn_1_8234(void)
{
    s32 col;
    s32 band;
    s32 row;
    s8 found;
    s32 pick;
    found = 0;
    for (band = 1; band < 8; band++) {
        for (col = 0; col < 10; col++, found = 0) {
            for (row = 0; row < (band + 1) * 25; row++) {
                if (lbl_1_bss_8[row + band * 25][col] != 0) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                pick = abs(frandmod((s32)(((band + 1) * 25) / 1.5f) - 11)) + 10;
                lbl_1_bss_8[pick][col] = 1;
                lbl_1_bss_258C->blockNum += 1;
                OSReport(lbl_1_data_466, col, pick);
            }
        }
    }
}
#pragma auto_inline reset

void fn_1_8394(void)
{
    s32 col;
    s32 row;
    s32 i;
    s32 j;
    s32 pick;
    s32 count;
    count = 0;
    for (col = 0; col < 10; col++) {
        for (row = 0; row < lbl_1_bss_4 && (col == 0 || col == 9); row++) {
            if (lbl_1_bss_8[row][col] != 0) {
                count++;
            }
            if (count > 1) {
                for (i = 0; i < lbl_1_bss_4; i++) {
                    lbl_1_bss_8[i][col] = 0;
                }
                for (j = 0; j < 1; j++) {
                    pick = abs(frandmod(lbl_1_bss_4 - 16) + 10);
                    OSReport(lbl_1_data_4A8, col, pick);
                    if (lbl_1_bss_8[pick][row] == 0) {
                        lbl_1_bss_8[pick][col] = 1;
                        lbl_1_bss_258C->blockNum += 1;
                    }
                }
                break;
            }
        }
    }
}

void fn_1_8524(void)
{
    s32 row;
    s32 count;
    s32 col;
    count = 0;
    for (row = 10; row < lbl_1_bss_4; row++) {
        for (col = 0; col < 10; col++) {
            if (lbl_1_bss_8[row][col] == 1) {
                count++;
            }
        }
        if (row % 10 == 9) {
            switch (row / 10) {
                case 1:
                    if (count < 1 || count >= 3) {
                        OSReport(lbl_1_data_4E8, row / 10, count);
                        fn_1_9CA8(row, col, 9);
                        row -= 10;
                    }
                    break;
                case 2:
                case 3:
                    if (count < 5 || count > 7) {
                        OSReport(lbl_1_data_4E8, row / 10, count);
                        fn_1_9CA8(row, col, 9);
                        row -= 10;
                    }
                    break;
                case 4:
                    if (count <= 3 || count > 5) {
                        OSReport(lbl_1_data_4E8, row / 10, count);
                        fn_1_9CA8(row, col, 9);
                        row -= 10;
                    }
                    break;
            }
            count = 0;
        }
    }
}

s32 fn_1_8710(void)
{
    s32 stackA[100][2];
    s32 stackB[100][2];
    s32 x;
    s32 y;
    s32 numA;
    s32 numB;
    s32 band;
    s32 i;
    numA = 0;
    numB = 0;
    for (band = 10; band < lbl_1_bss_4; band += 10) {
        for (i = 0; i < 10; i++) {
            if (lbl_1_bss_8[band][i] == 0) {
                break;
            }
        }
        y = band;
        x = i;
        while (TRUE) {
            if (y > band + 11) {
                break;
            }
            if (y + 1 >= lbl_1_bss_4) {
                continue;
            }
            if (lbl_1_bss_8[y + 1][x] == 0 && (lbl_1_bss_8[y][x + 1] == 1 || x + 1 <= 10) && (lbl_1_bss_8[y][x - 1] == 1 || x - 1 >= 0) && y <= band + 11) {
                y++;
            }
            else if (x - 1 >= 0 && lbl_1_bss_8[y][x - 1] == 0 && lbl_1_bss_8[y + 1][x] == 1 && lbl_1_bss_8[y][x + 1] == 1) {
                x--;
            }
            else if (x + 1 <= 10 && lbl_1_bss_8[y][x + 1] == 0 && lbl_1_bss_8[y + 1][x] == 1 && lbl_1_bss_8[y][x - 1] == 1) {
                x++;
            }
            else if (x - 1 >= 0 && x + 1 <= 10 && lbl_1_bss_8[y][x - 1] == 0 && lbl_1_bss_8[y + 1][x] == 1 && lbl_1_bss_8[y][x + 1] == 0) {
                stackA[numA][0] = x;
                stackA[numA][1] = y;
                numA++;
                x--;
            }
            else if (x - 1 >= 0 && lbl_1_bss_8[y][x - 1] == 0 && lbl_1_bss_8[y + 1][x] == 0 && lbl_1_bss_8[y][x + 1] == 1) {
                stackB[numB][0] = x;
                stackB[numB][1] = y;
                numB++;
                y++;
            }
            else if (x + 1 <= 10 && lbl_1_bss_8[y][x + 1] == 0 && lbl_1_bss_8[y + 1][x] == 0 && lbl_1_bss_8[y][x - 1] == 1) {
                stackA[numA][0] = x;
                stackA[numA][1] = y;
                y++;
            }
            else if (lbl_1_bss_8[y + 1][x] == 1 && lbl_1_bss_8[y][x + 1] == 1 && lbl_1_bss_8[y][x - 1] == 1) {
                if (numB != 0) {
                    x = stackB[numB][0];
                    y = stackB[numB][1];
                    numB--;
                }
                else if (numA != 0) {
                    x = stackA[numA][0];
                    y = stackA[numA][1];
                    numA--;
                    x++;
                }
                else {
                    OSReport(lbl_1_data_51E, x + 1, y + 1);
                    return 1;
                }
            }
        }
        OSReport(lbl_1_data_55B, band + 10);
        memset(stackA, 0, sizeof(stackA));
        memset(stackB, 0, sizeof(stackB));
        numA = 0;
        numB = 0;
    }
    return 0;
}

s32 fn_1_8CC4(void)
{
    if (lbl_1_bss_258C->flag4 || lbl_1_bss_258C->flag3) {
        fn_1_8524();
    }
    fn_1_7A50();
    fn_1_7678();
    fn_1_7838();
    fn_1_7BA4();
    if (lbl_1_bss_258C->flag4 || lbl_1_bss_258C->flag3) {
        fn_1_8014();
    }
    else {
        fn_1_8234();
    }
    if (fn_1_7CF8()) {
        return 1;
    }
    else {
        return 0;
    }
}

void fn_1_93EC(void)
{
    s32 row;
    s32 i;
    s32 col;
    s32 unused;
    row = 0;
    col = 0;
    i = 0;
    unused = 0;
    for (i = 0; i < 250; i++) {
        if (lbl_1_bss_258C->block[i] != NULL) {
            lbl_1_bss_258C->block[i]->x = 0.0f;
            lbl_1_bss_258C->block[i]->y = 0.0f;
            lbl_1_bss_258C->block[i]->z = 0.0f;
            lbl_1_bss_258C->block[i]->radius = 0.0f;
            lbl_1_bss_258C->block[i]->active = 0;
            Hu3DModelPosSet(lbl_1_bss_258C->block[i]->mdlId, lbl_1_bss_258C->block[i]->x, lbl_1_bss_258C->block[i]->y, lbl_1_bss_258C->block[i]->z);
            Hu3DModelRotSet(lbl_1_bss_258C->block[i]->mdlId, 0.0f, 0.0f, 0.0f);
            Hu3DModelAttrSet(lbl_1_bss_258C->block[i]->mdlId, HU3D_ATTR_DISPOFF);
        }
    }
    do {
        lbl_1_bss_258C->blockNum = 0;
        for (row = 0; row < lbl_1_bss_4 - 5; row++) {
            for (col = 0; col < 10; col++) {
                if (!lbl_1_bss_258C->flag4 && !lbl_1_bss_258C->flag3) {
                    lbl_1_bss_8[row][col] = abs(frandmod(lbl_1_data_180[0]));
                    lbl_1_bss_8[row][col] = (lbl_1_bss_8[row][col] >= lbl_1_data_180[row / 10 + 1]) ? 1 : 0;
                }
                else {
                    lbl_1_bss_8[row][col] = abs(frandmod(lbl_1_data_1E4[0]));
                    lbl_1_bss_8[row][col] = (lbl_1_bss_8[row][col] >= lbl_1_data_1E4[row / 10 + 1]) ? 1 : 0;
                }
                if (lbl_1_bss_8[row][col] != 0) {
                    lbl_1_bss_258C->blockNum += 1;
                }
            }
        }
    } while (fn_1_8CC4() != 0);
    OSReport(lbl_1_data_58E, lbl_1_bss_258C->blockNum);
    for (row = 0, i = 0; row < lbl_1_bss_4; row++) {
        for (col = 0; col < 10; col++) {
            if (i >= 250) {
                break;
            }
            if (lbl_1_bss_8[row][col] != 0) {
                fn_1_993C(row, col, i);
                i++;
            }
        }
    }
    for (row = i; row < 250; row++) {
        if (lbl_1_bss_258C->block[row] != NULL) {
            lbl_1_bss_258C->block[row]->active = 0;
            Hu3DModelAttrSet(lbl_1_bss_258C->block[row]->mdlId, HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_993C(s32 row, s32 col, s32 idx)
{
    lbl_1_bss_258C->block[idx]->x = 50.0f + 100.0f * col - 500.0f;
    lbl_1_bss_258C->block[idx]->y = -1.0f * (50.0f + 100.0f * row);
    lbl_1_bss_258C->block[idx]->z = 0.0f;
    lbl_1_bss_258C->block[idx]->radius = 30.0f;
    lbl_1_bss_258C->block[idx]->active = 1;
    lbl_1_bss_258C->block[idx]->rotX = (s32)frandmod(360);
    lbl_1_bss_258C->block[idx]->rotY = (s32)frandmod(360);
    lbl_1_bss_258C->block[idx]->rotZ = (s32)frandmod(360);
    Hu3DModelPosSet(lbl_1_bss_258C->block[idx]->mdlId, lbl_1_bss_258C->block[idx]->x, lbl_1_bss_258C->block[idx]->y, lbl_1_bss_258C->block[idx]->z);
    Hu3DModelRotSet(lbl_1_bss_258C->block[idx]->mdlId, lbl_1_bss_258C->block[idx]->rotX, lbl_1_bss_258C->block[idx]->rotY, lbl_1_bss_258C->block[idx]->rotZ);
    Hu3DModelAttrReset(lbl_1_bss_258C->block[idx]->mdlId, HU3D_ATTR_DISPOFF);
}

void fn_1_9CA8(s32 row, s32 col, s32 num)
{
    s32 i;
    s32 j;
    s32 end;
    i = row - num;
    end = row;
    if (row - num < 10) {
        i = 10;
    }
    if (end >= lbl_1_bss_4 - 5) {
        end = lbl_1_bss_4 - 5;
    }
    OSReport(lbl_1_data_5B3);
    for (; i <= end; i++) {
        for (j = 0; j < 10; j++) {
            if (lbl_1_bss_8[i][j] != 0) {
                lbl_1_bss_258C->blockNum -= 1;
                lbl_1_bss_8[i][j] = 0;
                OSReport(lbl_1_data_5BC, i, j);
            }
        }
    }
    i = row - num;
    if (row - num < 10) {
        i = 10;
    }
    OSReport(lbl_1_data_5C7);
    for (; i <= end; i++) {
        for (j = 0; j < 10; j++) {
            if (!lbl_1_bss_258C->flag4 && !lbl_1_bss_258C->flag3) {
                lbl_1_bss_8[i][j] = abs(frandmod(lbl_1_data_180[0]));
                lbl_1_bss_8[i][j] = (lbl_1_bss_8[i][j] >= lbl_1_data_180[i / 10 + 1]) ? 1 : 0;
            }
            else {
                lbl_1_bss_8[i][j] = abs(frandmod(lbl_1_data_1E4[0]));
                lbl_1_bss_8[i][j] = (lbl_1_bss_8[i][j] >= lbl_1_data_1E4[i / 10 + 1]) ? 1 : 0;
            }
            if (lbl_1_bss_8[i][j] != 0) {
                lbl_1_bss_258C->blockNum += 1;
                OSReport(lbl_1_data_5BC, i, j);
            }
        }
    }
}

void fn_1_9FF4(void)
{
    HuVecF pos = { -2000.0f, 10000.0f, -400.0f };
    HuVecF dir = { -0.4f, -0.8f, -0.8f };
    GXColor color = { 0xA0, 0xA0, 0xA0, 0x00 };
    HU3D_LIGHTID lightId;
    lightId = Hu3DGLightCreateV(&pos, &dir, &color);
    Hu3DGLightStaticSet(lightId, TRUE);
    Hu3DGLightInfinitytSet(lightId);
}

static inline void fn_1_CameraViewSet(s32 no, HuVecF center, HuVecF rot, float zoom)
{
    if (lbl_1_bss_258C != NULL) {
        lbl_1_bss_258C->camView[no].center.x = center.x;
        lbl_1_bss_258C->camView[no].center.y = center.y;
        lbl_1_bss_258C->camView[no].center.z = center.z;
        lbl_1_bss_258C->camView[no].rot.x = rot.x;
        lbl_1_bss_258C->camView[no].rot.y = rot.y;
        lbl_1_bss_258C->camView[no].rot.z = rot.z;
        lbl_1_bss_258C->camView[no].zoom = zoom;
    }
}

void fn_1_A0A8(void)
{
    HuVecF center;
    HuVecF rot;
    Hu3DCameraCreate(1);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(1, 45.0f, 60.0f, 25000.0f, 1.2f);
    omAddObjEx(lbl_1_bss_258C->objman, OM_OUTVIEW_PRIO, 0, 0, -1, omOutView);
    if (!lbl_1_bss_258C->flag4 && !lbl_1_bss_258C->flag3) {
        center.x = 0.0f;
        center.y = -150.0f;
        center.z = 250.0f;
        rot.x = -10.0f;
        rot.y = 0.0f;
        rot.z = 0.0f;
        fn_1_CameraViewSet(0, center, rot, 1000.0f);
    }
    else {
        center.x = 0.0f;
        center.y = -4550.0f;
        center.z = 250.0f;
        rot.x = -10.0f;
        rot.y = 0.0f;
        rot.z = 0.0f;
        fn_1_CameraViewSet(0, center, rot, 1000.0f);
    }
    center.x = 0.0f;
    center.y = -150.0f;
    center.z = 250.0f;
    rot.x = -10.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    fn_1_CameraViewSet(1, center, rot, 1000.0f);
    center.x = 0.0f;
    center.y = 150.0f;
    center.z = -900.0f;
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    fn_1_CameraViewSet(2, center, rot, 1000.0f);
    omCameraViewSet(&lbl_1_bss_258C->camView[0]);
}

void fn_1_A6C0(void)
{
    M787_SHIP *ship = lbl_1_bss_258C->ship;
    if (ship->unk18 <= 0.0f) {
        Center.y = -150.0f + ship->unk18;
    }
    if ((lbl_1_bss_258C->flag4 || lbl_1_bss_258C->flag3) && Center.y <= -4550.0f) {
        Center.y = -4550.0f;
    }
}

#pragma auto_inline on
void fn_1_A794(void)
{
    HuMCInit(0);
    HuMCConfThresholdSet(100);
    lbl_1_bss_258C->ctxId[0] = HuMCContextCreate(NULL);
    lbl_1_bss_258C->ctxId[1] = HuMCContextCreate(NULL);
    lbl_1_bss_258C->micCb[0] = fn_1_AABC;
    lbl_1_bss_258C->micCb[1] = fn_1_A9A4;
}
#pragma auto_inline reset

#pragma auto_inline on
void fn_1_A820(void)
{
    HuMCSessionClose();
    HuMCResponseGet();
    HuMCContextKill(lbl_1_bss_258C->ctxId[0]);
    HuMCContextKill(lbl_1_bss_258C->ctxId[1]);
    HuMCClose();
}
#pragma auto_inline reset

void fn_1_A870(s16 no)
{
    HuMCListenerKill();
    HuMCListenerCreate(lbl_1_bss_258C->ctxId[no], lbl_1_bss_258C->micCb[no], lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->padNo);
}

void fn_1_A90C(void)
{
    HuMCSelWinCreate(HUMC_SEL_POS_LEFT, HUMC_SEL_POS_TOP);
    HuMCSelWinItemSet(0, 4, lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->padNo);
}

void fn_1_A980(void)
{
    HuMCSelWinKill();
    HuMCListenerKill();
}

void fn_1_A9A4(HUMC_RESPONSE *resp)
{
    if (resp->result != 0 || resp->nbrWords == 0) {
        return;
    }
    if (resp->conf < 3000) {
        lbl_1_bss_2588 = 100;
        return;
    }
    lbl_1_bss_2588 = 0;
    switch (resp->itemP[0]) {
        case 0:
            lbl_1_bss_2588 = 1;
            break;
        case 1:
            lbl_1_bss_2588 = 2;
            break;
        case 2:
            lbl_1_bss_2588 = 3;
            break;
        case 3:
            lbl_1_bss_2588 = 4;
            break;
        default:
            lbl_1_bss_2588 = 0;
            break;
    }
    OSReport(lbl_1_data_5D1, resp->val);
}

void fn_1_AABC(HUMC_RESPONSE *resp)
{
    if (resp->result != 0 || resp->nbrWords == 0) {
        return;
    }
    if (resp->conf < 3000) {
        lbl_1_bss_2588 = 100;
        return;
    }
    lbl_1_bss_2588 = 0;
    switch (resp->itemP[0]) {
        case 0:
            lbl_1_bss_2588 = 0x100;
            break;
        default:
            lbl_1_bss_2588 = 0;
            break;
    }
    OSReport(lbl_1_data_5D1, resp->val);
}

void ObjectSetup(void)
{
    lbl_1_bss_258C = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M787_WORK), HU_MEMNUM_OVL);
    memset(lbl_1_bss_258C, 0, sizeof(M787_WORK));
    lbl_1_bss_258C->objman = omInitObjMan(0x100, 0x2000);
    omGameSysInit(lbl_1_bss_258C->objman);
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_AC08(s16 mode, s16 frameNo)
{
    OSReport(lbl_1_data_5DC);
    MgSeqModeChangeOff();
    fn_1_A794();
    fn_1_A0();
    MgSeqModeNext();
}

void fn_1_ACB0(s16 mode, s16 frameNo)
{
    M787_SHIP *ship;
    MgSeqModeChangeOff();
    ship = lbl_1_bss_258C->ship;
    Hu3DModelObjPosGet(lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->mdlId, lbl_1_data_13C[lbl_1_bss_258C->cur].name, &ship->objPos);
    Hu3DModelObjPosGet(lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->unkA, lbl_1_data_28C, &ship->objPos2);
    ship->unk14 = ship->objPos.x + ship->objPos2.x;
    ship->unk18 = ship->objPos.y + ship->objPos2.y;
    if (lbl_1_bss_258C->flag3) {
        ship->unk18 = ship->objPos.y + ship->objPos2.y + lbl_1_data_88[lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->charNo];
    }
    else {
        ship->unk18 = 30.0f + (ship->objPos.y + ship->objPos2.y);
    }
    ship->unk1C = ship->objPos.z + ship->objPos2.z;
    Hu3DModelPosSet(ship->mdlId, ship->unk14, ship->unk18, ship->unk1C);
    Hu3DModelRotSet(ship->mdlId, ship->unk38, ship->unk3C, ship->unk40);
    if (frameNo == 120.0f) {
        omCameraViewMove(&lbl_1_bss_258C->camView[1], 90, 3);
    }
    if (frameNo >= 300.0f) {
        MgSeqModeNext();
    }
}

void fn_1_AF20(void)
{
    M787_SHIP *ship = lbl_1_bss_258C->ship;
    Hu3DModelObjPosGet(lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->mdlId, lbl_1_data_13C[lbl_1_bss_258C->cur].name, &ship->objPos);
    Hu3DModelObjPosGet(lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->unkA, lbl_1_data_28C, &ship->objPos2);
    ship->unk14 = ship->objPos.x + ship->objPos2.x;
    ship->unk18 = ship->objPos.y + ship->objPos2.y;
    if (lbl_1_bss_258C->flag3) {
        ship->unk18 = ship->objPos.y + ship->objPos2.y + lbl_1_data_88[lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->charNo];
    }
    else {
        ship->unk18 = 30.0f + (ship->objPos.y + ship->objPos2.y);
    }
    ship->unk1C = ship->objPos.z + ship->objPos2.z;
    Hu3DModelPosSet(ship->mdlId, ship->unk14, ship->unk18, ship->unk1C);
    Hu3DModelRotSet(ship->mdlId, ship->unk38, ship->unk3C, ship->unk40);
}

void fn_1_B0E4(s16 mode, s16 frameNo)
{
    lbl_1_data_B8[lbl_1_bss_258C->mode]();
}

void fn_1_B130(s16 mode, s16 frameNo)
{
}

void fn_1_B134(s16 mode, s16 frameNo)
{
    s32 i = 0;
    M787_PLAYER *player;
    if (frameNo == 0) {
        lbl_1_bss_258C->unk424->flag0 = 0;
        while (fn_1_E44() == 0) {
            HuPrcVSleep();
        }
    }
    if (frameNo == 90.0f && !lbl_1_bss_258C->flag4 && !lbl_1_bss_258C->flag3) {
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_258C->player[i];
            if (player != NULL && player->unk0) {
                MgScoreValueSet(lbl_1_bss_258C->score, lbl_1_bss_258C->record);
                MgScoreBoxDispSet(lbl_1_bss_258C->player[(s16)i]->scoreBox, FALSE);
                MgScoreDispOff(lbl_1_bss_258C->player[(s16)i]->score);
            }
        }
    }
    if (frameNo > 180.0f) {
        MgSeqModeNext();
    }
}

void fn_1_B31C(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        MgSeqModeChangeOff();
    }
    if (frameNo == 45.0f) {
        if (lbl_1_bss_258C->flag4) {
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 120);
        }
        else if (lbl_1_bss_258C->flag3) {
            WipeCreate(WIPE_MODE_OUT, 0x89, 120);
        }
        else {
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 120);
        }
    }
    if (!WipeCheckEnd() && frameNo > 45.0f) {
        MgSeqModeChangeOn();
        MgSeqModeSet(MGSEQ_MODE_CLOSE);
    }
}

void fn_1_B458(s16 mode, s16 frameNo)
{
}

void fn_1_B45C(s16 mode, s16 frameNo)
{
    s32 i = 0;
    OSReport(lbl_1_data_617);
    Hu3DModelAllKill();
    Hu3DLightAllKill();
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_258C->player[i]) {
            HuMemDirectFree(lbl_1_bss_258C->player[i]);
            lbl_1_bss_258C->player[i] = NULL;
        }
    }
    for (i = 0; i < 250; i++) {
        if (lbl_1_bss_258C->block[i]) {
            HuMemDirectFree(lbl_1_bss_258C->block[i]);
            lbl_1_bss_258C->block[i] = NULL;
        }
    }
    if (lbl_1_bss_258C->sea) {
        HuMemDirectFree(lbl_1_bss_258C->sea);
        lbl_1_bss_258C->sea = NULL;
    }
    if (lbl_1_bss_258C->refl) {
        HuMemDirectFree(lbl_1_bss_258C->refl);
        lbl_1_bss_258C->refl = NULL;
    }
    Hu3DModelKill(lbl_1_bss_258C->unk424->partId);
    if (lbl_1_bss_258C->eff) {
        HuMemDirectFree(lbl_1_bss_258C->eff);
        lbl_1_bss_258C->eff = NULL;
    }
    if (lbl_1_bss_258C->unk424) {
        HuMemDirectFree(lbl_1_bss_258C->unk424);
        lbl_1_bss_258C->unk424 = NULL;
    }
    if (lbl_1_bss_258C->unk428) {
        HuMemDirectFree(lbl_1_bss_258C->unk428);
        lbl_1_bss_258C->unk428 = NULL;
    }
    if (lbl_1_bss_258C->unk42C) {
        HuMemDirectFree(lbl_1_bss_258C->unk42C);
        lbl_1_bss_258C->unk42C = NULL;
    }
    if (lbl_1_bss_258C->unk430) {
        HuMemDirectFree(lbl_1_bss_258C->unk430);
        lbl_1_bss_258C->unk430 = NULL;
    }
    if (lbl_1_bss_258C->ship) {
        HuMemDirectFree(lbl_1_bss_258C->ship);
        lbl_1_bss_258C->ship = NULL;
    }
    fn_1_A820();
    if (lbl_1_bss_258C) {
        HuMemDirectFree(lbl_1_bss_258C);
        lbl_1_bss_258C = NULL;
    }
    omOvlReturnEx(1, TRUE);
}

void fn_1_B800(void)
{
    MGTIMER *timer = MgTimerCreate(0);
    if (lbl_1_bss_258C->flag4 || lbl_1_bss_258C->flag3) {
        MgTimerParamSet(timer, 1800, 0, 0);
    }
    else {
        MgTimerParamSet(timer, 3600, 0, 0);
    }
    MgTimerPosSet(timer, 288.0f, 61.0f);
    lbl_1_bss_258C->timer = timer;
}

void fn_1_B8C4(void)
{
    MgTimerModeOnSet(lbl_1_bss_258C->timer, FALSE);
    if (lbl_1_bss_258C->flag4 || lbl_1_bss_258C->flag3) {
        MgTimerParamSet(lbl_1_bss_258C->timer, 1800, 0, 0);
    }
    else {
        MgTimerParamSet(lbl_1_bss_258C->timer, 3600, 0, 0);
    }
}

float fn_1_B974(float a, float b, float c)
{
    float t = (b - a) / (c - a);
    t = 1.0f - t;
    return t * t;
}

void fn_1_B9B0(void)
{
    M787_SHIP *ship = lbl_1_bss_258C->ship;
    if (HuPadBtnDown[lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->padNo] & PAD_BUTTON_UP) {
        fn_1_1BA8(1);
    }
    if (HuPadBtnDown[lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->padNo] & PAD_BUTTON_DOWN) {
        fn_1_1BA8(2);
    }
    if (HuPadBtnDown[lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->padNo] & PAD_BUTTON_LEFT) {
        fn_1_1BA8(3);
    }
    if (HuPadBtnDown[lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->padNo] & PAD_BUTTON_RIGHT) {
        fn_1_1BA8(4);
    }
}

void fn_1_BB40(void)
{
    s32 i = 0;
    if (HuPadBtn[lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->padNo] & PAD_BUTTON_X) {
        CZoom += 5.0f;
    }
    if (HuPadBtn[lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->padNo] & PAD_BUTTON_Y) {
        CZoom -= 5.0f;
    }
    if (HuPadSubStkY[lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->padNo] > 32) {
        CRot.x += 1.0f;
    }
    if (HuPadSubStkY[lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->padNo] < -32) {
        CRot.x -= 1.0f;
    }
    if (HuPadSubStkX[lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->padNo] > 32) {
        CRot.y += 1.0f;
    }
    if (HuPadSubStkX[lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->padNo] < -32) {
        CRot.y -= 1.0f;
    }
    if (HuPadStkX[lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->padNo] > 5 || HuPadStkX[lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->padNo] < -5) {
        Center.x += HuPadStkX[lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->padNo];
    }
    if (HuPadStkY[lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->padNo] > 5 || HuPadStkY[lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->padNo] < -5) {
        Center.z -= HuPadStkY[lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->padNo];
    }
    if (HuPadBtn[lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->padNo] & PAD_BUTTON_UP) {
        Center.y += 10.0f;
    }
    if (HuPadBtn[lbl_1_bss_258C->player[lbl_1_bss_258C->cur]->padNo] & PAD_BUTTON_DOWN) {
        Center.y -= 10.0f;
    }
    print8(100, 300, 1.8f, lbl_1_data_650, Center.x);
    print8(100, 316, 1.8f, lbl_1_data_655, Center.y);
    print8(100, 332, 1.8f, lbl_1_data_65A, Center.z);
    print8(100, 348, 1.8f, lbl_1_data_65F, CZoom);
    print8(100, 364, 1.8f, lbl_1_data_667, lbl_1_bss_258C->ship->unk14);
    print8(100, 380, 1.8f, lbl_1_data_66F, lbl_1_bss_258C->ship->unk18);
    print8(100, 396, 1.8f, lbl_1_data_677, lbl_1_bss_258C->ship->unk1C);
    print8(200, 100, 1.8f, lbl_1_data_67F, lbl_1_bss_258C->ship->unk68);
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_258C->player[i] != NULL) {
            print8(200, (i * 16) + 116, 1.8f, lbl_1_data_67F, lbl_1_bss_258C->player[i]->unk20);
        }
    }
    if (lbl_1_bss_258C->flag4) {
        print8(50, 100, 1.8f, lbl_1_data_688);
    }
    else if (lbl_1_bss_258C->flag3) {
        print8(50, 100, 1.8f, lbl_1_data_68E);
    }
    else {
        print8(50, 50, 1.8f, lbl_1_data_697);
    }
}
