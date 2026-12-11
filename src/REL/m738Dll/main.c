#include "REL/m738Dll.h"
#include "game/audio.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/mgdata.h"
#include "game/wipe.h"

void fn_1_430(s16 mode, s16 frameNo);
void fn_1_46C(s16 mode, s16 frameNo);
void fn_1_5FC(s16 mode, s16 frameNo);
void fn_1_65C(s16 mode, s16 frameNo);
void fn_1_6A8(s16 mode, s16 frameNo);
void fn_1_714(s16 mode, s16 frameNo);
void fn_1_798(s16 mode, s16 frameNo);
void fn_1_A8C(s16 mode, s16 frameNo);
void fn_1_B64(s16 mode, s16 frameNo);
void fn_1_B9C(void);

M738_CAMVIEW lbl_1_data_0[3] = {
    { { 0.0f, 400.0f, 360.0f }, { -38.0f, 0.0f, 0.0f }, 1420.0f },
    { { 0.0f, -100.0f, -200.0f }, { -50.0f, 0.0f, 0.0f }, 2500.0f },
    { { 0.0f, 200.0f, 140.0f }, { -30.0f, 0.0f, 0.0f }, 1420.0f },
};
HuVecF lbl_1_data_54 = { 0.0f, 800.0f, 0.0f };
HuVecF lbl_1_data_60 = { 0.0f, 0.0f, 0.0f };
M738_CAMPARAM lbl_1_data_6C = { -1, 0, 1, 0, 20.0f, 10000.0f, { 0xC0, 0xC0, 0xC0, 0x00 }, -1 };
M738_STAGEPARAM lbl_1_data_A0 = { 0, -1, { 0x30, 0x50, 0x68, 0x73, 0x7F }, { 2600.0f, 2300.0f, 2010.0f } };
MGSEQ_PARAM lbl_1_data_E8 = { 0, 1, fn_1_430, fn_1_46C, fn_1_5FC, fn_1_6A8, fn_1_714, fn_1_798, fn_1_A8C, fn_1_B64, (MGSEQ_FUNC)fn_1_B9C };

OMOBJ *lbl_1_bss_DF0;
s32 lbl_1_bss_DEC;
OMOBJ *lbl_1_bss_DE8;
OMOBJMAN *lbl_1_bss_DE4;
OMOBJ *lbl_1_bss_DE0;
u8 lbl_1_bss_DD8[0x8];
u8 lbl_1_bss_BD8[0x200];
u8 lbl_1_bss_BD4[0x4];
u8 lbl_1_bss_BD0[0x4];
u8 lbl_1_bss_BC4[0xC];
u8 lbl_1_bss_BBC[0x8];
u8 lbl_1_bss_BB8[0x4];
u8 lbl_1_bss_BB0[0x8];
u8 lbl_1_bss_430[0x780];
u8 lbl_1_bss_42C[0x4];
u8 lbl_1_bss_40C[0x20];
u8 lbl_1_bss_36C[0xA0];
u8 lbl_1_bss_368[0x4];
u8 lbl_1_bss_360[0x8];
u8 lbl_1_bss_35C[0x4];
u8 lbl_1_bss_358[0x4];
u8 lbl_1_bss_354[0x4];
u8 lbl_1_bss_350[0x4];
u8 lbl_1_bss_210[0x140];
u8 lbl_1_bss_D0[0x140];
s32 lbl_1_bss_CC;
OMOBJMAN *lbl_1_bss_C8;
s32 lbl_1_bss_C4;
s32 lbl_1_bss_C0;
s32 lbl_1_bss_BC;
s32 lbl_1_bss_B8;
s32 lbl_1_bss_B0[2];
s32 lbl_1_bss_8C[9];
s32 lbl_1_bss_6C[8];
s32 lbl_1_bss_4C[8];
s32 lbl_1_bss_2C[8];
s32 lbl_1_bss_8[9];
s32 lbl_1_bss_4;
s32 lbl_1_bss_0;

void ObjectSetup(void)
{
    s32 i;
    s32 mgType;
    mgType = GwSystem.masuCapsule[2]; /* 0x42 in MP7's GW_SYSTEM */
    if (mgType == 1) {
        lbl_1_bss_B0[0] = 1;
        lbl_1_bss_B0[1] = 1;
    }
    else {
        lbl_1_bss_B0[0] = 2;
        lbl_1_bss_B0[1] = 2;
    }
    lbl_1_bss_B8 = lbl_1_bss_B0[0] + lbl_1_bss_B0[1];
    lbl_1_bss_BC = -1;
    for (i = 0; i < 8; i++) {
        lbl_1_bss_8C[i] = 0;
        lbl_1_bss_6C[i] = -1;
    }
    for (i = 0; i < 9; i++) {
        lbl_1_bss_8[i] = 0;
    }
    if (!_CheckFlag(0x30004)) {
        lbl_1_bss_4 = 0;
        lbl_1_bss_0 = 60;
    }
    else {
        lbl_1_bss_4 = 1;
        switch (MgGameNo) {
            case 1:
                lbl_1_bss_0 = 60;
                break;
            case 2:
                lbl_1_bss_0 = 180;
                break;
            case 3:
                lbl_1_bss_0 = 300;
                break;
            default:
                lbl_1_bss_0 = 60;
                break;
        }
    }
    if (lbl_1_bss_4) {
        lbl_1_data_E8.maxTime = 0;
    }
    else {
        lbl_1_data_E8.maxTime = lbl_1_bss_0;
    }
    lbl_1_bss_C8 = omInitObjMan(120, 0x2000);
    omGameSysInit(lbl_1_bss_C8);
    MgSeqCreate(&lbl_1_data_E8);
    MgSeqModeHookAdd(4, fn_1_65C);
    fn_1_1108(lbl_1_bss_C8);
    fn_1_11D0(lbl_1_bss_C8, &lbl_1_data_54, &lbl_1_data_60, (GXColor *)&lbl_1_data_6C);
    fn_1_1330();
    fn_1_18B8(lbl_1_bss_C8, 1, 45.0f, 20.0f, 20000.0f, 1000.0f, lbl_1_data_0);
    fn_1_2950(1, HuDataSelHeapReadNum(0x740000, HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_2504(fn_1_D78);
    fn_1_34D8(lbl_1_bss_C8, &lbl_1_data_A0);
    fn_1_D318(lbl_1_bss_C8);
    fn_1_DD0C(lbl_1_bss_C8);
    fn_1_6948(lbl_1_bss_C8);
    fn_1_A1D4(lbl_1_bss_C8);
    fn_1_C814(lbl_1_bss_C8);
}

void fn_1_430(s16 mode, s16 frameNo)
{
    if (fn_1_BC8(mode, frameNo) == 0) {
        MgSeqModeNext();
    }
}

void fn_1_46C(s16 mode, s16 frameNo)
{
    if (fn_1_BC8(mode, frameNo) == 0) {
        if (frameNo == 0) {
            lbl_1_bss_C4 = 0;
        }
        switch (lbl_1_bss_C4) {
            case 0:
                lbl_1_bss_C4++;
                lbl_1_bss_C0 = 0;
                MgSeqModeChangeOff();
                break;
            case 1:
                if (!fn_1_F24(1)) {
                    break;
                }
                if (++lbl_1_bss_C0 < 60) {
                    break;
                }
                lbl_1_bss_C4++;
                lbl_1_bss_C0 = 0;
                fn_1_F3C(5);
            case 2:
                if (!fn_1_F24(4)) {
                    break;
                }
                lbl_1_bss_C4++;
                lbl_1_bss_C0 = 0;
            case 3:
                if (++lbl_1_bss_C0 < 30) {
                    break;
                }
                MgSeqModeNext();
                break;
        }
    }
}

void fn_1_5FC(s16 mode, s16 frameNo)
{
    if (fn_1_BC8(mode, frameNo) == 0) {
        if (lbl_1_bss_BC == -1) {
            lbl_1_bss_BC = HuAudBGMPlay(0x48);
        }
    }
}

void fn_1_65C(s16 mode, s16 frameNo)
{
    if (fn_1_BC8(mode, frameNo) == 0) {
        frameNo == 0;
    }
}

void fn_1_6A8(s16 mode, s16 frameNo)
{
    s32 done = 0;
    if (fn_1_BC8(mode, frameNo) == 0) {
        if (fn_1_F88() && !fn_1_F98()) {
            done = 1;
        }
        if (done) {
            MgSeqModeNext();
        }
    }
}

void fn_1_714(s16 mode, s16 frameNo)
{
    if (fn_1_BC8(mode, frameNo) == 0) {
        if (frameNo == 0) {
            if (lbl_1_bss_BC != -1) {
                HuAudSStreamFadeOut(lbl_1_bss_BC, 1000);
                lbl_1_bss_BC = -1;
            }
        }
    }
}

void fn_1_798(s16 mode, s16 frameNo)
{
    s32 i;
    s32 done;
    s32 point0;
    s32 point1;
    s32 num;
    u16 winner;
    done = 0;
    if (fn_1_BC8(mode, frameNo) == 0) {
        if (frameNo == 0) {
            lbl_1_bss_C4 = 0;
            point0 = fn_1_DCA8(0);
            point1 = fn_1_DCA8(1);
            num = fn_1_EFC();
            for (i = 0; i < num; i++) {
                if ((point0 > point1 && lbl_1_bss_4C[i] == 0) || (point0 < point1 && lbl_1_bss_4C[i] == 1)) {
                    lbl_1_bss_6C[i] = lbl_1_bss_2C[i];
                }
            }
            winner = MgSeqWinSet(lbl_1_bss_6C[0], lbl_1_bss_6C[1], lbl_1_bss_6C[2], lbl_1_bss_6C[3]);
        }
        switch (lbl_1_bss_C4) {
            case 0:
                if (fn_1_1000(0) == 0) {
                    lbl_1_bss_C4 = 5;
                    lbl_1_bss_C0 = 120;
                    break;
                }
                lbl_1_bss_C4++;
                lbl_1_bss_C0 = 0;
            case 1:
                lbl_1_bss_C4++;
                fn_1_BD0();
                fn_1_F3C(6);
            case 2:
                if (fn_1_C0C()) {
                    break;
                }
                lbl_1_bss_C4++;
                lbl_1_bss_C0 = 0;
                fn_1_F3C(7);
                break;
            case 3:
                fn_1_C4C();
                lbl_1_bss_C4++;
            case 4:
                if (fn_1_C80()) {
                    break;
                }
                lbl_1_bss_C4++;
                lbl_1_bss_C0 = 0;
            case 5:
                if (--lbl_1_bss_C0 > 0) {
                    break;
                }
                lbl_1_bss_C4++;
            case 6:
                done = 1;
                break;
        }
        if (done) {
            MgSeqModeNext();
        }
    }
}

void fn_1_A8C(s16 mode, s16 frameNo)
{
    s32 i;
    s16 coin;
    s32 oldCoin;
    if (fn_1_BC8(mode, frameNo) == 0) {
        if (frameNo == 0) {
            for (i = 0; i < 8; i++) {
                if (lbl_1_bss_6C[i] < 0) {
                    continue;
                }
                oldCoin = GwPlayer[i].unk32;
                coin = oldCoin + 10;
                if (!_CheckFlag(0x10010)) {
                    GwPlayer[i].unk32 = coin;
                }
            }
        }
    }
}

void fn_1_B64(s16 mode, s16 frameNo)
{
    if (fn_1_BC8(mode, frameNo) != 0) {
        return;
    }
}

void fn_1_B9C(void)
{
    fn_1_A2D4();
    fn_1_6BF0();
    fn_1_DD94();
    fn_1_D3A0();
}

s32 fn_1_BC8(s16 mode, s16 frameNo)
{
    return 0;
}

void fn_1_BD0(void)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
}

s32 fn_1_C0C(void)
{
    if (WipeCheckEnd()) {
        return 1;
    }
    fn_1_F3C(8);
    return 0;
}

void fn_1_C4C(void)
{
    WipeCreate(WIPE_MODE_IN, 5, 60);
    fn_1_F58(8);
}

s32 fn_1_C80(void)
{
    if (WipeCheckEnd()) {
        return 1;
    }
    return 0;
}

void fn_1_CB8(M738_CAMVIEW *a, M738_CAMVIEW *b, M738_CAMVIEW *out, float t)
{
    fn_1_5250(&a->pos, &b->pos, t, &out->pos);
    out->rot.x = fn_1_4D7C(a->rot.x, b->rot.x, t);
    out->rot.y = fn_1_4D7C(a->rot.y, b->rot.y, t);
    out->rot.z = fn_1_4D7C(a->rot.z, b->rot.z, t);
    out->zoom = a->zoom + t * (b->zoom - a->zoom);
}

void fn_1_D78(OMOBJ *obj, s32 arg, s32 camNo)
{
    s32 time = 60;
    M738_CAMWORK *work = obj->data;
    M738_CAM *cam = &work->cam[camNo];
    M738_CAMVIEW *view = &cam->view;
    M738_CAMVIEW *view2 = &cam->view2;
    switch (cam->mode) {
        case 0:
            cam->mode++;
            cam->time = 0;
            cam->speed = 0.01f;
        case 1:
            if (fn_1_2EA8(arg)) {
                break;
            }
            cam->mode++;
            cam->time = 0;
        case 2:
            if (!fn_1_F24(5)) {
                break;
            }
            cam->mode++;
            cam->time = 0;
        case 3:
            cam->mode++;
            cam->time = 0;
        case 4:
            if (!fn_1_F24(7)) {
                break;
            }
            cam->mode++;
            cam->time = 0;
            *view = lbl_1_data_0[2];
            break;
    }
}

s32 fn_1_EFC(void)
{
    return lbl_1_bss_B8;
}

s32 fn_1_F0C(s32 team)
{
    return lbl_1_bss_B0[team];
}

s32 fn_1_F24(s32 no)
{
    return lbl_1_bss_8[no];
}

void fn_1_F3C(s32 no)
{
    lbl_1_bss_8[no] = 1;
}

void fn_1_F58(s32 no)
{
    lbl_1_bss_8[no] = 0;
}

s32 fn_1_F74(s32 no)
{
    return 0xFFFF;
}

s32 fn_1_F80(s32 no)
{
    return 15;
}

s32 fn_1_F88(void)
{
    return lbl_1_bss_4;
}

s32 fn_1_F98(void)
{
    if (lbl_1_bss_4) {
        return fn_1_DCDC();
    }
    else {
        return MgSeqTimerValueGet();
    }
}

s32 fn_1_FD4(void)
{
    return lbl_1_bss_0 * 60;
}

s32 fn_1_FE8(s32 no)
{
    return lbl_1_bss_6C[no];
}

s32 fn_1_1000(u32 team)
{
    s32 i;
    s32 num;
    s32 max;
    max = lbl_1_bss_B8;
    num = max;
    for (i = 0; i < num; i++) {
        if (lbl_1_bss_6C[i] >= 0) {
            break;
        }
    }
    if (i >= num) {
        return 0;
    }
    for (i = 0; i < num; i++) {
        if (team == lbl_1_bss_4C[i]) {
            return (lbl_1_bss_6C[i] >= 0) ? 1 : -1;
        }
    }
}

void fn_1_10DC(s32 no, s32 team, s32 charNo)
{
    lbl_1_bss_4C[no] = team;
    lbl_1_bss_2C[no] = charNo;
}

HuVecF lbl_1_data_12C = { 0.0f, -1.0f, 0.0f };
