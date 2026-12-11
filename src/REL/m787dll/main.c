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
typedef struct M787_WORK_s M787_WORK;


struct M787_MOTATTR_s {
    u32 dataNum; // 0x0
    u32 attr; // 0x4
}; // M787_MOTATTR size 0x8

struct M787_FLAGS_s {
    u8 flag0 : 1;
    u8 flag1 : 1;
    u8 flag2 : 1;
    u8 flag3 : 1;
    u8 flag4 : 1;
    u8 flag5 : 1;
    u8 flag6 : 1;
    u8 flag7 : 1; // 0x0
    u8 unk1[0x3];
}; // M787_FLAGS size 0x4

struct M787_MDL_s {
    u8 unk0[0x2];
    s16 mdlId; // 0x2
    u8 unk4[0x4];
}; // M787_MDL size 0x8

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

struct M787_WORK_s {
    s8 mode; // 0x0
    s8 playerNum; // 0x1
    s8 cur; // 0x2
    s8 flag3; // 0x3
    s8 flag4; // 0x4
    u8 unk5[0x7];
    s16 winId; // 0xC
    s16 scoreBox; // 0xE
    MGSCORE* score; // 0x10
    float record; // 0x14
    u8 unk18[0xC];
    M787_SHIP* ship; // 0x24
    u8 unk28[0x4];
    M787_PLAYER* player[4]; // 0x2C
    u8 unk3C[0x3E8];
    M787_FLAGS* unk424; // 0x424
    u8 unk428[0x4];
    M787_MDL* unk42C; // 0x42C
    u8 unk430[0x28];
    OM_CAMERA_VIEW camView; // 0x458
    OM_CAMERA_VIEW camView2; // 0x474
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
void fn_1_A870(s32 arg);
void fn_1_A90C(void);
void fn_1_A980(void);
void fn_1_B800(void);
void fn_1_B8C4(void);

float lbl_1_bss_0;
u16 lbl_1_bss_2588;
M787_WORK *lbl_1_bss_258C;
char lbl_1_data_28C[];
extern void (*lbl_1_data_B8[])(void);
extern u32 lbl_1_data_28[];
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
        omCameraViewSet(&lbl_1_bss_258C->camView);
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
                omCameraViewSet(&lbl_1_bss_258C->camView2);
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
