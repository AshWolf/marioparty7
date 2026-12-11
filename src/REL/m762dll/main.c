#include "dolphin.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/mg/actman.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "game/wipe.h"
#include "game/flag.h"
#include "math.h"

typedef struct M762_PLAYER_s {
    MGPLAYER *player; // 0x00
    s16 charNo; // 0x04
    s16 mdlId; // 0x06
    s16 motId[6]; // 0x08
    s16 motF; // 0x14
    s16 unk16; // 0x16
    s32 playerNo; // 0x18
    s32 unk1C; // 0x1C
    u8 unk20[0x74 - 0x20];
    s16 unk74; // 0x74
    s16 unk76; // 0x76
    u8 unk78[0x8C - 0x78];
    s32 winF; // 0x8C
    s32 unk90; // 0x90
} M762_PLAYER; // size 0x94

typedef struct M762_UNK15C_s {
    s32 unk0;
    s32 unk4;
    u8 unk8[0x48 - 0x8];
} M762_UNK15C; // size 0x48

typedef struct M762_UNK64_s {
    s16 mdlId;
    u8 unk2[0x2C - 0x2];
} M762_UNK64; // size 0x2C

extern MGSEQ_PARAM lbl_1_data_0;
extern s32 lbl_1_data_28[2];
extern HuVecF lbl_1_data_54C[];

extern s32 lbl_1_bss_0;
extern OMOBJMAN *lbl_1_bss_4;
extern s32 lbl_1_bss_8[4];
extern s32 lbl_1_bss_18;
extern s32 lbl_1_bss_1C;
extern s16 lbl_1_bss_34;
extern s16 lbl_1_bss_36[7];
extern float lbl_1_bss_44[2];
extern s32 lbl_1_bss_4C;
extern s32 lbl_1_bss_50;
extern s32 lbl_1_bss_54;
extern s32 lbl_1_bss_58;
extern s32 lbl_1_bss_5C;
extern s32 lbl_1_bss_60;
extern M762_UNK64 lbl_1_bss_64[3];
extern s16 lbl_1_bss_EC[28][2];
extern M762_UNK15C lbl_1_bss_15C[2];
extern M762_PLAYER lbl_1_bss_1EC[2];
extern float lbl_1_bss_314;
extern OM_CAMERA_VIEW lbl_1_bss_318[2];
extern s32 lbl_1_bss_350[3];
extern GXColor lbl_1_bss_35C;
extern HuVecF lbl_1_bss_360;
extern HuVecF lbl_1_bss_36C;
extern HU3D_LIGHTID lbl_1_bss_378;
extern MGTIMER *lbl_1_bss_37C;
extern HUPROCESS *lbl_1_bss_380;

void fn_1_2B0(void);
BOOL fn_1_3C0(void);
BOOL fn_1_53C(void);
void fn_1_8E4(void);
void fn_1_9BC(void);
BOOL fn_1_B00(void);
void fn_1_1604(void);
void fn_1_1608(void);
void fn_1_1638(void);
void fn_1_1664(void);
void fn_1_183C(void);
void fn_1_18AC(void);
void fn_1_19B0(void);
void fn_1_1A20(void);
void fn_1_1B1C(s32 mode, s32 playerNo);
BOOL fn_1_24BC(s32 mode);
void fn_1_2AEC(void);
void fn_1_338C(void);
void fn_1_518C(void);
void fn_1_51D8(void);
void fn_1_9480(void);

void ObjectSetup(void)
{
    lbl_1_bss_4 = MgActorObjectSetup();
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_D8(s16 mode, s16 frameNo)
{
    OMOBJ *obj;

    Hu3DCameraCreate(3);
    obj = omAddObjEx(lbl_1_bss_4, 0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 2;
    fn_1_2B0();
    lbl_1_bss_0 = 0;
    MgSeqModeNext();
}

void fn_1_150(s16 mode, s16 frameNo)
{
    if (fn_1_53C()) {
        MgSeqModeNext();
    }
    else {
        MgSeqModeChangeOff();
    }
}

void fn_1_184(s16 mode, s16 frameNo)
{
    fn_1_8E4();
}

void fn_1_1A4(s16 mode, s16 frameNo)
{
    if (fn_1_3C0()) {
        lbl_1_bss_0 = 0;
        MgSeqModeNext();
    }
}

void fn_1_1E0(s16 mode, s16 frameNo)
{
    fn_1_9BC();
}

void fn_1_200(s16 mode, s16 frameNo)
{
    if (fn_1_B00()) {
        MgSeqModeNext();
    }
    else {
        MgSeqModeChangeOff();
    }
}

void fn_1_234(s16 mode, s16 frameNo)
{
    fn_1_1604();
}

void fn_1_254(s16 mode, s16 frameNo)
{
    fn_1_1608();
}

void fn_1_274(s16 mode, s16 frameNo)
{
    fn_1_1638();
    HuAudAllStop();
    Hu3DParManAllKill();
    Hu3DModelAllKill();
    Hu3DLightAllKill();
    omOvlReturnEx(1, 1);
}

void fn_1_2B0(void)
{
    fn_1_1664();
    fn_1_183C();
    fn_1_18AC();
    Hu3DBGColorSet(0, 0, 0);
    lbl_1_bss_314 = 0.0f;
    fn_1_24BC(0);
    fn_1_19B0();
    fn_1_518C();
    fn_1_2AEC();
    lbl_1_bss_60 = 0;
    lbl_1_bss_5C = 0;
    lbl_1_bss_54 = 0;
    lbl_1_bss_50 = 0;
    lbl_1_bss_58 = 0;
    lbl_1_bss_37C = 0;
    lbl_1_bss_18 = -1;
    lbl_1_bss_1C = -1;
    lbl_1_bss_380 = HuPrcChildCreate(fn_1_9480, 100, 0x2000, 0, HuPrcCurrentGet());
}

BOOL fn_1_3C0(void)
{
    s32 i;
    BOOL ret = FALSE;

    if (lbl_1_bss_58 == 0x3F48) {
        lbl_1_bss_37C = MgTimerCreate(0);
        MgTimerParamSet(lbl_1_bss_37C, 1800, 0, 0);
        MgTimerModeOnSet(lbl_1_bss_37C, 0);
    }
    for (i = 0; i < 2; i++) {
        MgPlayerAttrReset(lbl_1_bss_1EC[i].player, 1);
    }
    fn_1_338C();
    fn_1_1A20();
    fn_1_18AC();
    fn_1_51D8();
    MgActorExec();
    lbl_1_bss_58++;
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_1EC[i].winF) {
            ret = TRUE;
        }
    }
    if (lbl_1_bss_37C) {
        if (MgTimerDoneCheck(lbl_1_bss_37C)) {
            HuPrcVSleep();
            ret = TRUE;
        }
        if (ret) {
            MgTimerModeOffSet(lbl_1_bss_37C);
            MgTimerRecordDispOff(lbl_1_bss_37C);
        }
    }
    return ret;
}

BOOL fn_1_53C(void)
{
    s32 i;
    BOOL ret = FALSE;

    if (lbl_1_bss_5C == 0 && lbl_1_bss_18 == -1) {
        lbl_1_bss_18 = HuAudFXPlay(0x6C2);
    }
    if (WipeCheckEnd()) {
        return FALSE;
    }
    lbl_1_bss_5C++;
    for (i = 0; i < 2; i++) {
        MgPlayerAttrSet(lbl_1_bss_1EC[i].player, 1);
    }
    if (!lbl_1_bss_60) {
        if (lbl_1_bss_5C == 60) {
            for (i = 0; i < 2; i++) {
                fn_1_1B1C(1, i);
                omCameraViewMoveSimpleMulti(lbl_1_data_28[i], &lbl_1_bss_318[i], 330);
            }
        }
        if (lbl_1_bss_5C > 60 && lbl_1_bss_5C >= 325) {
            if (lbl_1_bss_5C == 325) {
                HuAudFXFadeOut(lbl_1_bss_18, 1000);
            }
            if (fn_1_24BC(1) && omCameraViewCheck(3)) {
                lbl_1_bss_5C = 0;
                lbl_1_bss_60 = 1;
            }
        }
    }
    else {
        for (i = 0; i < 2; i++) {
            MgPlayerComStkOn(lbl_1_bss_1EC[i].player);
            if (MgActorVecChase(lbl_1_bss_1EC[i].player->actor, &lbl_1_data_54C[0], 8.0f, 3.0f)) {
                Hu3DModelAttrReset(lbl_1_bss_1EC[i].unk74, 0x40000002);
                lbl_1_bss_5C = 0;
                lbl_1_bss_60 = 0;
                ret = TRUE;
                HuAudFXPlay(0x6BC);
            }
        }
    }
    if (lbl_1_bss_5C == 140) {
        Hu3DModelAttrReset(lbl_1_bss_36[0], 1);
        Hu3DModelAttrSet(lbl_1_bss_36[2], 1);
        for (i = 0; i < 28; i++) {
            Hu3DModelAttrReset(lbl_1_bss_EC[i][0], 1);
            Hu3DModelAttrReset(lbl_1_bss_EC[i][1], 1);
        }
        for (i = 0; i < 3; i++) {
            Hu3DModelAttrSet(lbl_1_bss_64[i].mdlId, 1);
        }
    }
    else if (lbl_1_bss_5C == 320) {
        Hu3DModelAttrReset(lbl_1_bss_36[3], 1);
        Hu3DModelAttrReset(lbl_1_bss_36[4], 1);
        Hu3DModelAttrSet(lbl_1_bss_34, 1);
    }
    fn_1_18AC();
    MgActorExec();
    return ret;
}

void fn_1_8E4(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        MgPlayerAttrSet(lbl_1_bss_1EC[i].player, 1);
    }
    if (++lbl_1_bss_5C >= 119) {
        for (i = 0; i < 2; i++) {
            MgPlayerAttrReset(lbl_1_bss_1EC[i].player, 1);
        }
    }
    fn_1_18AC();
    MgActorExec();
    if (lbl_1_bss_1C == -1) {
        lbl_1_bss_1C = HuAudBGMPlay(0x3C);
    }
}

void fn_1_9BC(void)
{
    s32 i;

    !lbl_1_bss_50;
    lbl_1_bss_50 = 1;
    lbl_1_bss_4C = 0;
    lbl_1_bss_60 = 0;
    lbl_1_bss_5C = 0;
    if (lbl_1_bss_1C != -1) {
        HuAudSStreamFadeOut(lbl_1_bss_1C, 1000);
        lbl_1_bss_1C = -1;
    }
    fn_1_338C();
    fn_1_1A20();
    fn_1_18AC();
    fn_1_51D8();
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_1EC[i].unk1C == -1 || lbl_1_bss_1EC[i].unk1C > 5) {
            MgPlayerAttrSet(lbl_1_bss_1EC[i].player, 1);
        }
        lbl_1_bss_15C[i].unk4 = 0;
    }
    MgActorExec();
}
