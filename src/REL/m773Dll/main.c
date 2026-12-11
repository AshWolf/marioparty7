#include "REL/m773Dll.h"
#include "game/audio.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/wipe.h"
#include "game/mg/seqman.h"

typedef struct M773CamParam_s {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    float unk10;
    float unk14;
    GXColor color;
    s32 unk1C;
    s32 unk20[5];
} M773_CAMPARAM;

typedef struct M773StageParam_s {
    s16 unk0;
    s16 unk2;
    s32 unk4[5];
    float unk18[3];
    s32 unk24[9];
} M773_STAGEPARAM;

void fn_1_298(s16 mode, s16 frameNo);
void fn_1_2D4(s16 mode, s16 frameNo);
void fn_1_3F0(s16 mode, s16 frameNo);
void fn_1_450(s16 mode, s16 frameNo);
void fn_1_49C(s16 mode, s16 frameNo);
void fn_1_638(s16 mode, s16 frameNo);
void fn_1_6F4(s16 mode, s16 frameNo);
void fn_1_8A4(s16 mode, s16 frameNo);
void fn_1_990(s16 mode, s16 frameNo);
void fn_1_9C8(s16 mode, s16 frameNo);
s32 fn_1_9F0(s16 mode, s16 frameNo);
void fn_1_9F8(void);
s32 fn_1_A34(void);
void fn_1_A74(void);
s32 fn_1_AA8(void);

float lbl_1_data_0[7] = { 0.0f, -400.0f, 0.0f, -10.0f, 0.0f, 0.0f, 1200.0f };
HuVecF lbl_1_data_1C = { 0.0f, 800.0f, 0.0f };
HuVecF lbl_1_data_28 = { 0.0f, 0.0f, 0.0f };
M773_CAMPARAM lbl_1_data_34 = { -1, 0, 1, 0, 20.0f, 5000.0f, { 0xC0, 0xC0, 0xC0, 0x00 }, -1 };
M773_STAGEPARAM lbl_1_data_68 = { 0, -1, { 0x28, 0x58, 0x40, 0x60, 0x7F }, { 1500.0f, 1200.0f, 1000.0f } };
MGSEQ_PARAM lbl_1_data_B0 = { 300, 0, fn_1_298, fn_1_2D4, fn_1_3F0, fn_1_49C, fn_1_638, fn_1_6F4, fn_1_8A4, fn_1_990, fn_1_9C8 };

OMOBJMAN *lbl_1_bss_6C;
s32 lbl_1_bss_68;
s32 lbl_1_bss_64;
s32 lbl_1_bss_60;
s32 lbl_1_bss_5C;
s32 lbl_1_bss_4C[4];
s32 lbl_1_bss_3C[4];
s32 lbl_1_bss_2C[4];
s32 lbl_1_bss_18[5];
HuVecF lbl_1_bss_0[2];

void ObjectSetup(void)
{
    s32 i;
    lbl_1_bss_60 = -1;
    lbl_1_bss_5C = -1;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_4C[i] = -1;
        lbl_1_bss_3C[i] = 0;
        lbl_1_bss_2C[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        lbl_1_bss_18[i] = 0;
    }
    lbl_1_bss_6C = omInitObjMan(0x50, 0x2000);
    omGameSysInit(lbl_1_bss_6C);
    MgSeqCreate(&lbl_1_data_B0);
    MgSeqModeHookAdd(4, fn_1_450);
    fn_1_E8C(lbl_1_bss_6C);
    fn_1_F54(lbl_1_bss_6C, &lbl_1_data_1C, &lbl_1_data_28, &lbl_1_data_34);
    fn_1_163C(lbl_1_bss_6C, 1, 45.0f, 20.0f, 15000.0f, 0.0f, lbl_1_data_0);
    fn_1_2340(fn_1_BA0);
    fn_1_3768(lbl_1_bss_6C, &lbl_1_data_68);
    fn_1_D164(lbl_1_bss_6C);
    fn_1_6BD8(lbl_1_bss_6C);
    fn_1_929C(lbl_1_bss_6C);
    fn_1_C158(lbl_1_bss_6C);
}

void fn_1_298(s16 mode, s16 frameNo)
{
    if (fn_1_9F0(mode, frameNo) == 0) {
        MgSeqModeNext();
    }
}

void fn_1_2D4(s16 mode, s16 frameNo)
{
    if (fn_1_9F0(mode, frameNo) == 0) {
        if (frameNo == 0) {
            lbl_1_bss_68 = 0;
        }
        if (lbl_1_bss_5C == -1) {
            lbl_1_bss_5C = HuAudFXPlay(0x74D);
        }
        switch (lbl_1_bss_68) {
            case 0:
                lbl_1_bss_68++;
                lbl_1_bss_64 = 0;
                MgSeqModeChangeOff();
                break;
            case 1:
                if (fn_1_D7C(1)) {
                    lbl_1_bss_68++;
                    lbl_1_bss_64 = 0;
                    MgSeqModeNext();
                }
                break;
        }
    }
}

void fn_1_3F0(s16 mode, s16 frameNo)
{
    if (fn_1_9F0(mode, frameNo) == 0) {
        if (lbl_1_bss_60 == -1) {
            lbl_1_bss_60 = HuAudBGMPlay(0x44);
        }
    }
}

void fn_1_450(s16 mode, s16 frameNo)
{
    if (fn_1_9F0(mode, frameNo) == 0) {
        frameNo == 0;
    }
}

void fn_1_49C(s16 mode, s16 frameNo)
{
    s32 i;
    s32 j;
    s32 no;
    s32 done;
    s32 k;
    s32 tmp;
    s32 order[2] = { 0, 1 };
    done = 0;
    if (fn_1_9F0(mode, frameNo) == 0) {
        for (i = 0; i < 10; i++) {
            for (j = 0; j < 2; j++) {
                k = 2.0 * M773_RANDF();
                tmp = order[j];
                order[j] = order[k];
                order[k] = tmp;
            }
        }
        for (i = 0; i < 2; i++) {
            no = order[i];
            if (lbl_1_bss_0[no].y >= 2650.0) {
                lbl_1_bss_4C[no] = lbl_1_bss_2C[no];
                done = 1;
                break;
            }
        }
        if (done) {
            MgSeqModeNext();
        }
    }
}

void fn_1_638(s16 mode, s16 frameNo)
{
    if (fn_1_9F0(mode, frameNo) == 0 && frameNo == 0) {
        if (lbl_1_bss_60 != -1) {
            HuAudSStreamFadeOut(lbl_1_bss_60, 1000);
            lbl_1_bss_60 = -1;
        }
        if (lbl_1_bss_5C != -1) {
            HuAudFXFadeOut(lbl_1_bss_5C, 1000);
            lbl_1_bss_5C = -1;
        }
    }
}

void fn_1_6F4(s16 mode, s16 frameNo)
{
    s32 done = 0;
    if (fn_1_9F0(mode, frameNo) == 0) {
        if (frameNo == 0) {
            lbl_1_bss_68 = 0;
        }
        switch (lbl_1_bss_68) {
            case 0:
                lbl_1_bss_68++;
                lbl_1_bss_64 = 0;
            case 1:
                fn_1_9F8();
                fn_1_D94(2);
                lbl_1_bss_68++;
            case 2:
                if (fn_1_A34()) {
                    break;
                }
                lbl_1_bss_68++;
                lbl_1_bss_64 = 0;
                fn_1_D94(3);
                break;
            case 3:
                fn_1_A74();
                lbl_1_bss_68++;
            case 4:
                if (fn_1_AA8()) {
                    break;
                }
                lbl_1_bss_68++;
                lbl_1_bss_64 = 0;
            case 5:
                lbl_1_bss_68++;
            case 6:
                done = 1;
                break;
        }
        if (done) {
            MgSeqModeNext();
        }
    }
}

void fn_1_8A4(s16 mode, s16 frameNo)
{
    s32 i;
    s32 win;
    s16 star;
    s16 oldStar;
    if (fn_1_9F0(mode, frameNo) == 0 && frameNo == 0) {
        win = 0;
        for (i = 0; i < 1; i++) {
            if (lbl_1_bss_4C[i] >= 0) {
                oldStar = GwPlayer[i].unk32;
                star = oldStar + 10;
                if (!_CheckFlag(FLAG_MG_CIRCUIT)) {
                    GwPlayer[i].unk32 = star;
                }
                win = 1;
            }
        }
        if (win) {
            HuAudJinglePlay(0x68);
        }
        else {
            HuAudJinglePlay(0x69);
        }
    }
}

void fn_1_990(s16 mode, s16 frameNo)
{
    if (fn_1_9F0(mode, frameNo)) {
        return;
    }
}

void fn_1_9C8(s16 mode, s16 frameNo)
{
    fn_1_9384();
    fn_1_6CD4();
    fn_1_D1EC();
}

s32 fn_1_9F0(s16 mode, s16 frameNo)
{
    return 0;
}

void fn_1_9F8(void)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0, 60);
}

s32 fn_1_A34(void)
{
    if (WipeCheckEnd()) {
        return 1;
    }
    fn_1_D94(4);
    return 0;
}

void fn_1_A74(void)
{
    WipeCreate(1, 5, 60);
    fn_1_DB0(4);
}

s32 fn_1_AA8(void)
{
    if (WipeCheckEnd()) {
        return 1;
    }
    return 0;
}

void fn_1_AE0(M773_LERP *a, M773_LERP *b, M773_LERP *out, float t)
{
    fn_1_54E0(&a->pos, &b->pos, t, &out->pos);
    out->unkC = fn_1_500C(a->unkC, b->unkC, t);
    out->unk10 = fn_1_500C(a->unk10, b->unk10, t);
    out->unk14 = fn_1_500C(a->unk14, b->unk14, t);
    out->unk18 = a->unk18 + t * (b->unk18 - a->unk18);
}

void fn_1_BA0(OMOBJ *obj, u32 camNo, s32 viewNo)
{
    float y;
    float ofs;
    float max;
    float min;
    M773_CAMVIEW *view;
    M773_CAMPOS *pos;
    M773_CAMWORK *work;
    HuVecF *rot;
    ofs = 250.0f;
    max = 2650.0 + ofs;
    min = 0.0 + ofs;
    work = obj->data;
    view = &work->view[viewNo];
    pos = &view->pos;
    rot = &view->rot;
    switch (view->mode) {
        case 0:
            view->mode++;
            view->time = 0;
        case 1:
            if (fn_1_D7C(3)) {
                if (camNo == 1) {
                    pos->pos.y = 2950.0f;
                    pos->zoom = 650.0f;
                    fn_1_2098(camNo, &work->target, pos, 20.0f, 600.0f);
                    Hu3DShadowMultiTPLvlSet(0.5f, camNo);
                    Hu3DShadowMultiColSet(0, 0, 0, camNo);
                }
                view->mode++;
                view->time = 0;
                break;
            }
            y = lbl_1_bss_0[0].y + ofs;
            if (y > max) {
                y = max;
            }
            if (y < min) {
                y = min;
            }
            pos->pos.y = pos->pos.y + 0.1 * (y - pos->pos.y);
            break;
    }
}

s32 fn_1_D7C(s32 no)
{
    return lbl_1_bss_18[no];
}

void fn_1_D94(s32 no)
{
    lbl_1_bss_18[no] = 1;
}

void fn_1_DB0(s32 no)
{
    lbl_1_bss_18[no] = 0;
}

void fn_1_DCC(s32 no, HuVecF *pos)
{
    lbl_1_bss_0[no] = *pos;
}

void fn_1_DF8(s32 no, HuVecF *pos)
{
    *pos = lbl_1_bss_0[no];
}

s32 fn_1_E24(void)
{
    return MgSeqTimerValueGet();
}

s32 fn_1_E44(s32 no)
{
    return lbl_1_bss_4C[no];
}

void fn_1_E5C(u32 no, s32 a, s32 b)
{
    no &= 3;
    lbl_1_bss_3C[no] = a;
    lbl_1_bss_2C[no] = b;
}

float lbl_1_data_F4[3] = { 0.5f, -1.0f, -0.5f };
