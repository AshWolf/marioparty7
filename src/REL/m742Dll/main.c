#include "REL/m742Dll.h"
#include "REL/camlib.h"
#include "game/audio.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/wipe.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "game/hu3d.h"
#include "game/frand.h"

/* Camera fit parameters (the same as b.c's) */
typedef struct M742CamFit_s {
    HuVecF dir; /* 0x00 */
    HuVecF up; /* 0x0C */
    float fov; /* 0x18 */
    s32 w; /* 0x1C */
    s32 h; /* 0x20 */
    s32 marginX; /* 0x24 */
    s32 marginY; /* 0x28 */
} M742_CAMFIT;

typedef struct M742CamFitPt_s {
    u32 bit; /* 0x00 */
    HuVecF pos; /* 0x04 */
    float radius; /* 0x10 */
} M742_CAMFITPT;

typedef struct M742CamParam_s {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    float unk10;
    float unk14;
    GXColor color;
    s32 unk1C;
    s32 unk20[5];
} M742_CAMPARAM;

typedef struct M742StageParam_s {
    s16 unk0;
    s16 unk2;
    s32 unk4[5];
    float unk18[3];
    s32 unk24[9];
} M742_STAGEPARAM;

/* b.c */
void fn_1_2770(OMOBJMAN *objman);
void fn_1_2838(OMOBJMAN *objman, HuVecF *pos, HuVecF *target, GXColor *color);
void fn_1_2F20(OMOBJMAN *objman, u32 camBit, float fov, float near, float far, float dist, CAMLIB_CAMVIEW *view);
u32 fn_1_3B6C(void);
CAMLIB_CAM *fn_1_3B94(u32 camBit);
void fn_1_3C24(CAMLIB_CAMHOOK hook);
void fn_1_3C4C(u32 camBit, float aspect);
void fn_1_3CC0(u32 camBit, float x, float y, float w, float h);
void fn_1_3F88(float fov);
void fn_1_3FB8(HuVecF *dir);
double fn_1_464C(u32 camBit, M742_CAMFIT *fit, M742_CAMFITPT *pts, s32 num, HuVecF *out);
void fn_1_4BC4(OMOBJMAN *objman, void *param);
float fn_1_6468(float a, float b, float t);
/* c.c */
void fn_1_6D00(OMOBJMAN *objman);
void fn_1_6EE8(void);
s32 fn_1_AF18(s32 no);
/* d.c */
void fn_1_AF98(OMOBJMAN *objman);
void fn_1_B080(void);
void fn_1_ED18(s32 no, HuVecF *pos, HuVecF *rot);
void fn_1_EE00(OMOBJMAN *objman);
/* f.c */
void fn_1_FB30(OMOBJMAN *objman);
void fn_1_FBB8(void);
s32 fn_1_FEA4(void);
float fn_1_FEFC(float scale);

void fn_1_370(s16 mode, s16 frameNo);
void fn_1_3AC(s16 mode, s16 frameNo);
void fn_1_570(s16 mode, s16 frameNo);
void fn_1_5D0(s16 mode, s16 frameNo);
void fn_1_630(s16 mode, s16 frameNo);
void fn_1_85C(s16 mode, s16 frameNo);
void fn_1_928(s16 mode, s16 frameNo);
void fn_1_BF0(s16 mode, s16 frameNo);
void fn_1_CC8(s16 mode, s16 frameNo);
void fn_1_D00(void);
s32 fn_1_D2C(s16 mode, s16 frameNo);
void fn_1_D50(void);
s32 fn_1_D8C(void);
void fn_1_DCC(void);
s32 fn_1_E00(void);
void fn_1_13B0(void);
void fn_1_13D4(CAMLIB_CAMVIEW *a, CAMLIB_CAMVIEW *b, CAMLIB_CAMVIEW *out, float t);
void fn_1_1494(OMOBJ *obj, u32 camBit, s32 camNo);
s32 fn_1_2134(s32 no);
void fn_1_214C(s32 no);
void fn_1_2168(s32 no);

CAMLIB_CAMVIEW lbl_1_data_0[3] = {
    { 0.0f, -100.0f, -5800.0f, -45.0f, 0.0f, 0.0f, 2800.0f },
    { 0.0f, -100.0f, 2300.0f, -45.0f, 0.0f, 0.0f, 2000.0f },
    { 0.0f, -100.0f, -5400.0f, -40.0f, 0.0f, 0.0f, 1700.0f },
};
HuVecF lbl_1_data_54 = { 0.0f, 800.0f, 100.0f };
HuVecF lbl_1_data_60 = { 0.0f, 0.0f, 0.0f };
M742_CAMPARAM lbl_1_data_6C = { -1, 0, 1, 0, 20.0f, 10000.0f, { 0xC0, 0xC0, 0xC0, 0x00 }, -1 };
M742_STAGEPARAM lbl_1_data_A0 = { 0, -1, { 0x30, 0x50, 0x68, 0x73, 0x7F }, { 3800.0f, 2300.0f, 1600.0f } };
MGSEQ_PARAM lbl_1_data_E8 = { 0, 1, fn_1_370, fn_1_3AC, fn_1_570, fn_1_630, fn_1_85C, fn_1_928, fn_1_BF0, fn_1_CC8, (MGSEQ_FUNC)fn_1_D00 };

OMOBJ *lbl_1_bss_FC0;
OMOBJ *lbl_1_bss_FB8[2];
OMOBJMAN *lbl_1_bss_FB4;
OMOBJ *lbl_1_bss_FB0;
OMOBJ *lbl_1_bss_FA8[2];
OMOBJ *lbl_1_bss_DA8[128];
M742_SUBCOL lbl_1_bss_668[8];
OMOBJ *lbl_1_bss_664;
OMOBJ *lbl_1_bss_654[4];
M742_PLAYER *lbl_1_bss_644[4];
s32 lbl_1_bss_640;
OMOBJ *lbl_1_bss_638[2];
OMOBJ *lbl_1_bss_634;
OMOBJ *lbl_1_bss_630;
OMOBJ *lbl_1_bss_62C;
OMOBJ *lbl_1_bss_628;
s32 lbl_1_bss_4E8[80];
s32 lbl_1_bss_3A8[80];
OMOBJMAN *lbl_1_bss_3A4;
MGTIMER *lbl_1_bss_3A0;
MGTIMER *lbl_1_bss_39C;
s32 lbl_1_bss_398;
s32 lbl_1_bss_394;
s32 lbl_1_bss_390;
s32 lbl_1_bss_38C;
s32 lbl_1_bss_388;
s32 lbl_1_bss_384;
s32 lbl_1_bss_380;
s32 lbl_1_bss_37C;
s32 lbl_1_bss_36C[4];
s32 lbl_1_bss_35C[4];
s32 lbl_1_bss_34C[4];
s32 lbl_1_bss_33C[4];
s32 lbl_1_bss_338[1];
s32 lbl_1_bss_334;
s32 lbl_1_bss_330;
float lbl_1_bss_32C;
float lbl_1_bss_328;
s32 lbl_1_bss_324;
s32 lbl_1_bss_320;
M742_CAMFITPT lbl_1_bss_190[20];
M742_CAMFITPT lbl_1_bss_0[20];

void ObjectSetup(void)
{
    s32 i;
    for (i = 0; i < 1; i++) {
        lbl_1_bss_338[i] = 0;
    }
    lbl_1_bss_380 = 0;
    lbl_1_bss_37C = -1;
    lbl_1_bss_390 = 0;
    lbl_1_bss_38C = -1;
    lbl_1_bss_388 = -1;
    lbl_1_bss_334 = 0;
    lbl_1_bss_330 = 0;
    lbl_1_bss_32C = 640.0f;
    lbl_1_bss_328 = 640.0f;
    fn_1_13B0();
    for (i = 0; i < 4; i++) {
        lbl_1_bss_36C[i] = 0;
        lbl_1_bss_35C[i] = -1;
    }
    lbl_1_bss_3A4 = omInitObjMan(120, 0x2000);
    omGameSysInit(lbl_1_bss_3A4);
    MgSeqCreate(&lbl_1_data_E8);
    MgSeqModeHookAdd(4, fn_1_5D0);
    lbl_1_bss_3A0 = NULL;
    lbl_1_bss_39C = MgTimerCreate(1);
    lbl_1_bss_384 = GWMgRecordGet(8);
    MgTimerParamSet(lbl_1_bss_39C, 0, 18000, lbl_1_bss_384);
    fn_1_2770(lbl_1_bss_3A4);
    fn_1_2838(lbl_1_bss_3A4, &lbl_1_data_54, &lbl_1_data_60, (GXColor *)&lbl_1_data_6C);
    fn_1_2F20(lbl_1_bss_3A4, 3, 45.0f, 20.0f, 20000.0f, 0.0f, lbl_1_data_0);
    fn_1_3C24((CAMLIB_CAMHOOK)fn_1_1494);
    fn_1_4BC4(lbl_1_bss_3A4, &lbl_1_data_A0);
    fn_1_FB30(lbl_1_bss_3A4);
    fn_1_10010(lbl_1_bss_3A4);
    fn_1_6D00(lbl_1_bss_3A4);
    fn_1_AF98(lbl_1_bss_3A4);
    fn_1_EE00(lbl_1_bss_3A4);
}

void fn_1_370(s16 mode, s16 frameNo)
{
    if (fn_1_D2C(mode, frameNo) == 0) {
        MgSeqModeNext();
    }
}

void fn_1_3AC(s16 mode, s16 frameNo)
{
    if (fn_1_D2C(mode, frameNo) != 0) {
        return;
    }
    if (frameNo == 0) {
        lbl_1_bss_398 = 0;
    }
    switch (lbl_1_bss_398) {
        case 0:
            lbl_1_bss_398++;
            lbl_1_bss_394 = 0;
            MgTimerRecordDispOn(lbl_1_bss_39C);
            MgSeqModeChangeOff();
            break;
        case 1:
            if (++lbl_1_bss_394 < 60) {
                break;
            }
            lbl_1_bss_398++;
            lbl_1_bss_394 = 0;
            lbl_1_bss_334 = 1;
            if (lbl_1_bss_388 == -1) {
                lbl_1_bss_388 = HuAudFXPlay(0x643);
            }
        case 2:
            if (lbl_1_bss_330 == 0) {
                break;
            }
            lbl_1_bss_398++;
            lbl_1_bss_394 = 0;
        case 3:
            if (++lbl_1_bss_394 < 30) {
                break;
            }
            MgSeqModeNext();
            break;
    }
}

void fn_1_570(s16 mode, s16 frameNo)
{
    if (fn_1_D2C(mode, frameNo) == 0 && lbl_1_bss_38C == -1) {
        lbl_1_bss_38C = HuAudBGMPlay(60);
    }
}

void fn_1_5D0(s16 mode, s16 frameNo)
{
    if (fn_1_D2C(mode, frameNo) == 0 && frameNo == 0) {
        MgTimerModeOnSet(lbl_1_bss_39C, 0);
    }
}

void fn_1_630(s16 mode, s16 frameNo)
{
    s32 i;
    s32 time;
    s32 done;
    HuVecF pos;
    done = 0;
    if (fn_1_D2C(mode, frameNo) != 0) {
        return;
    }
    for (i = 0; i < 2; i++) {
        fn_1_ED18(i, &pos, NULL);
        if (pos.z < -5400.0) {
            done = 1;
            lbl_1_bss_37C = i;
            MgTimerModeOffSet(lbl_1_bss_39C);
            if (fn_1_AF18(lbl_1_bss_37C)) {
                time = MgTimerValueGet(lbl_1_bss_39C);
                if (time < lbl_1_bss_384) {
                    lbl_1_bss_384 = time;
                    lbl_1_bss_380 = 1;
                    MgSeqRecordSet(time);
                    GWMgRecordSet(8, time);
                }
            }
            break;
        }
    }
    if (lbl_1_bss_3A0 != NULL && MgTimerDoneCheck(lbl_1_bss_3A0)) {
        done = 1;
    }
    if (done) {
        if (lbl_1_bss_3A0 != NULL) {
            MgTimerModeOffSet(lbl_1_bss_3A0);
        }
        MgSeqModeNext();
    }
    else if (lbl_1_bss_3A0 == NULL && 18000 - frameNo == 1800) {
        lbl_1_bss_3A0 = MgTimerCreate(0);
        MgTimerParamSet(lbl_1_bss_3A0, 1800, 0, 0);
        MgTimerPosSet(lbl_1_bss_3A0, 288.0f, 419.0f);
        MgTimerModeOnSet(lbl_1_bss_3A0, 0);
    }
}

void fn_1_85C(s16 mode, s16 frameNo)
{
    if (fn_1_D2C(mode, frameNo) == 0 && frameNo == 0) {
        MgTimerModeOffSet(lbl_1_bss_39C);
        if (lbl_1_bss_3A0 != NULL) {
            MgTimerModeOffSet(lbl_1_bss_3A0);
            MgTimerRecordDispOff(lbl_1_bss_3A0);
        }
        if (lbl_1_bss_38C != -1) {
            HuAudSStreamFadeOut(lbl_1_bss_38C, 1000);
            lbl_1_bss_38C = -1;
        }
    }
}

void fn_1_928(s16 mode, s16 frameNo)
{
    s32 i;
    s32 next;
    u16 winner;
    next = 0;
    if (fn_1_D2C(mode, frameNo) != 0) {
        return;
    }
    if (frameNo == 0) {
        lbl_1_bss_398 = 0;
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_37C == lbl_1_bss_34C[i]) {
                lbl_1_bss_35C[i] = lbl_1_bss_33C[i];
            }
        }
        winner = MgSeqWinSet(lbl_1_bss_35C[0], lbl_1_bss_35C[1], lbl_1_bss_35C[2], lbl_1_bss_35C[3]);
    }
    switch (lbl_1_bss_398) {
        case 0:
            lbl_1_bss_398++;
            lbl_1_bss_394 = 0;
        case 1:
            lbl_1_bss_398++;
            fn_1_D50();
        case 2:
            if (fn_1_D8C() != 0) {
                break;
            }
            lbl_1_bss_398++;
            lbl_1_bss_394 = 0;
            lbl_1_bss_390 = 1;
            break;
        case 3:
            fn_1_DCC();
            lbl_1_bss_398++;
        case 4:
            if (fn_1_E00() != 0) {
                break;
            }
            lbl_1_bss_398++;
            lbl_1_bss_394 = 0;
        case 5:
            if (lbl_1_bss_380 != 0) {
                break;
            }
            lbl_1_bss_398++;
            next = 1;
            break;
        case 6:
            break;
    }
    if (frameNo == 90 && lbl_1_bss_380 != 0 && !_CheckFlag(0x10010)) {
        MgTimerRecordSet(lbl_1_bss_39C, lbl_1_bss_384);
    }
    if (next) {
        MgSeqModeNext();
    }
}

void fn_1_BF0(s16 mode, s16 frameNo)
{
    s32 i;
    s16 coin;
    s32 oldCoin;
    if (fn_1_D2C(mode, frameNo) == 0) {
        if (frameNo == 0) {
            for (i = 0; i < 4; i++) {
                if (lbl_1_bss_35C[i] < 0) {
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

void fn_1_CC8(s16 mode, s16 frameNo)
{
    if (fn_1_D2C(mode, frameNo) != 0) {
        return;
    }
}

void fn_1_D00(void)
{
    fn_1_B080();
    fn_1_6EE8();
    fn_1_10098();
    fn_1_FBB8();
}

s32 fn_1_D2C(s16 mode, s16 frameNo)
{
    fn_1_13B0();
    return 0;
}

void fn_1_D50(void)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
}

s32 fn_1_D8C(void)
{
    if (WipeCheckEnd()) {
        return 1;
    }
    fn_1_214C(0);
    return 0;
}

void fn_1_DCC(void)
{
    WipeCreate(WIPE_MODE_IN, 5, 60);
    fn_1_2168(0);
}

s32 fn_1_E00(void)
{
    if (WipeCheckEnd()) {
        return 1;
    }
    return 0;
}

void fn_1_E38(u32 bit, float x, float y, float z, float radius)
{
    M742_CAMFITPT *pt;
    if (lbl_1_bss_324 < 20) {
        pt = &lbl_1_bss_190[lbl_1_bss_324++];
        pt->bit = bit;
        pt->pos.x = x;
        pt->pos.y = y;
        pt->pos.z = z;
        pt->radius = radius;
    }
}

static inline s32 M742OnScreen(s32 camNo, HuVecF *pos)
{
    HuVecF out;
    Hu3D3Dto2D(pos, (s16)camNo, &out);
    if (out.x < 0.0) {
        return 0;
    }
    if (out.x > 576.0f) {
        return 0;
    }
    if (out.y < 0.0) {
        return 0;
    }
    if (out.y > 480.0f) {
        return 0;
    }
    return 1;
}

s32 fn_1_EA0(s32 camNo, s32 unused, HuVecF *pos)
{
    HuVecF out;
    Hu3D3Dto2D(pos, (s16)camNo, &out);
    if (out.x < 0.0) {
        return 0;
    }
    if (out.x > 576.0f) {
        return 0;
    }
    if (out.y < 0.0) {
        return 0;
    }
    if (out.y > 480.0f) {
        return 0;
    }
    return 1;
}

void fn_1_F5C(u32 bit, float x, float y, float z, float radius)
{
    CAMLIB_CAM *cam;
    s32 add;
    HuVecF pos;
    M742_CAMFITPT *pt;
    if (lbl_1_bss_320 < 20) {
        cam = fn_1_3B94(bit);
        if (cam != NULL) {
            add = 1;
            pos.y = y;
            pos.x = x;
            pos.z = z;
            if (!M742OnScreen(bit, &pos)) {
                pos.x = x - radius;
                pos.z = z - radius;
                if (!M742OnScreen(bit, &pos)) {
                    pos.x = x + radius;
                    pos.z = z - radius;
                    if (!M742OnScreen(bit, &pos)) {
                        pos.x = x - radius;
                        pos.z = z + radius;
                        if (!M742OnScreen(bit, &pos)) {
                            pos.x = x + radius;
                            pos.z = z + radius;
                            if (!M742OnScreen(bit, &pos)) {
                                add = 0;
                            }
                        }
                    }
                }
            }
            if (add) {
                pt = &lbl_1_bss_0[lbl_1_bss_320++];
                pt->bit = bit;
                pt->pos.x = x;
                pt->pos.y = y;
                pt->pos.z = z;
                pt->radius = radius;
            }
        }
    }
}

void fn_1_13B0(void)
{
    lbl_1_bss_324 = 0;
    lbl_1_bss_320 = 0;
}

void fn_1_13D4(CAMLIB_CAMVIEW *a, CAMLIB_CAMVIEW *b, CAMLIB_CAMVIEW *out, float t)
{
    fn_1_693C(&a->pos, &b->pos, t, &out->pos);
    out->rot.x = fn_1_6468(a->rot.x, b->rot.x, t);
    out->rot.y = fn_1_6468(a->rot.y, b->rot.y, t);
    out->rot.z = fn_1_6468(a->rot.z, b->rot.z, t);
    out->zoom = a->zoom + t * (b->zoom - a->zoom);
}

HuVecF lbl_1_data_12C = { 0.0f, -1.0f, 0.0f };

static const M742_CAMFIT lbl_1_rodata_48 = { { 0.0f, 0.0f, -1.0f }, { 0.0f, 1.0f, 0.0f }, 45.0f, 320, 480, 16, 40 };
static const M742_CAMFIT lbl_1_rodata_74 = { { 0.0f, 0.0f, -1.0f }, { 0.0f, 1.0f, 0.0f }, 10.0f, 320, 480, 0, 0 };

void fn_1_1494(OMOBJ *obj, u32 camBit, s32 camNo)
{
    float screenW;
    float w;
    float t;
    float h;
    float half;
    float x;
    float fitW;
    float fitH;
    float dist;
    float screenH;
    float y;
    float ofs;
    float dist2;
    s32 fitOn;
    s32 maxTime;
    CAMLIB_CAMWORK *work;
    CAMLIB_CAM *cam;
    CAMLIB_CAMVIEW *view;
    CAMLIB_CAMVIEW *view2;
    M742_CAMFIT fit;
    Mtx mtx;
    Mtx rotX;
    Mtx rotY;
    Mtx rotZ;
    M742_CAMFIT fit2;
    Mtx mtx2;
    Mtx rotX2;
    Mtx rotY2;
    Mtx rotZ2;
    HuVecF target;
    HuVecF move;
    HuVecF rot;
    HuVecF target2;
    HuVecF pos2;
    fitOn = 0;
    screenW = 640.0f;
    screenH = 480.0f;
    maxTime = 240;
    work = obj->data;
    cam = &work->cam[camNo];
    view = &cam->view;
    view2 = &cam->view2;
    x = 0.0f;
    y = 0.0f;
    w = screenW;
    h = screenH;
    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = 0;
            fn_1_3FB8(&lbl_1_data_12C);
            fn_1_3F88(5.0f);
            Hu3DShadowMultiCreate(work->shadowFov, 1.0f, 150000.0f, work->camBit);
            Hu3DShadowMultiSizeSet(480, work->camBit);
            Hu3DShadowMultiTPLvlSet(0.5f, work->camBit);
            Hu3DShadowMultiColSet(work->shadowCol.r, work->shadowCol.g, work->shadowCol.b, work->camBit);
            break;
    }
    switch (cam->mode) {
        case 0:
            cam->mode++;
            cam->time = 0;
            cam->speed = 0.01f;
        case 1:
            if (lbl_1_bss_334 == 0) {
                break;
            }
            cam->mode++;
            cam->time = 0;
        case 2:
            t = (float)cam->time * (1.0 / (float)maxTime);
            t = 0.5 + -0.5 * cos(M_PI * (180.0 * t) / 180.0);
            fn_1_693C(&view2->pos, &lbl_1_data_0[1].pos, t, &view->pos);
            view->rot.x = fn_1_6468(view2->rot.x, lbl_1_data_0[1].rot.x, t);
            view->rot.y = fn_1_6468(view2->rot.y, lbl_1_data_0[1].rot.y, t);
            view->rot.z = fn_1_6468(view2->rot.z, lbl_1_data_0[1].rot.z, t);
            view->zoom = view2->zoom + t * (lbl_1_data_0[1].zoom - view2->zoom);
            if (++cam->time < maxTime) {
                break;
            }
            cam->mode++;
            cam->time = 0;
        case 3:
            lbl_1_bss_32C -= 4.0;
            lbl_1_bss_328 -= 4.0;
            if (lbl_1_bss_32C > 0.5 * screenW) {
                break;
            }
            lbl_1_bss_32C = 0.5 * screenW;
            lbl_1_bss_328 = 0.5 * screenW;
            cam->mode++;
            cam->time = 0;
            cam->unkA8 = 0.0f;
        case 4:
            if ((cam->unkA8 += 0.05) >= 1.0) {
                cam->unkA8 = 1.0f;
                cam->mode++;
                cam->time = 0;
                lbl_1_bss_330 = 1;
            }
            half = 0.5 * fn_1_FEFC(cam->unkA8);
            half = half - 0.5;
            lbl_1_bss_32C = 0.5 * screenW - half;
            lbl_1_bss_328 = 0.5 * screenW + half;
            break;
        case 5:
            if (lbl_1_bss_390 == 0) {
                fitOn = 1;
                break;
            }
            cam->mode++;
            cam->time = 0;
            *view = lbl_1_data_0[2];
            switch (lbl_1_bss_37C) {
                case 0:
                    lbl_1_bss_32C = lbl_1_bss_328 = screenW;
                    fn_1_FEFC(0.0f);
                    break;
                case 1:
                    lbl_1_bss_32C = lbl_1_bss_328 = 0.0f;
                    fn_1_FEFC(0.0f);
                    break;
            }
            break;
    }
    switch (camBit) {
        case 1:
            w = lbl_1_bss_32C;
            break;
        case 2:
            x = (s32)lbl_1_bss_328;
            w = screenW - x;
            break;
    }
    fn_1_3CC0(camBit, x, y, w, h);
    if (w > 0.0) {
        if (camBit == 1 || lbl_1_bss_390 != 0) {
            fitW = 0.9f * w;
            fitH = h;
        }
        else {
            ofs = 640.0 - (float)(s32)(320.0 + 0.5 * fn_1_FEA4());
            fitW = 0.9f * ofs;
            fitH = 480.0f;
        }
        fn_1_3C4C(camBit, fitW / fitH);
        if (fitOn && lbl_1_bss_324 > 0) {
            fit = lbl_1_rodata_48;
            fit.fov = 0.017453292f * cam->fov;
            fit.w = w;
            fit.h = h;
            MTXRotRad(rotX, 'x', 0.017453292f * view->rot.x);
            MTXRotRad(rotY, 'y', 0.017453292f * view->rot.y);
            MTXRotRad(rotZ, 'z', 0.017453292f * view->rot.z);
            MTXConcat(rotY, rotX, rotX);
            MTXConcat(rotX, rotZ, mtx);
            MTXMultVecSR(mtx, &fit.dir, &fit.dir);
            MTXMultVecSR(mtx, &fit.up, &fit.up);
            dist = fn_1_464C(camBit, &fit, lbl_1_bss_190, lbl_1_bss_324, &target);
            VECScale(&fit.dir, &move, dist);
            VECAdd(&target, &move, &target);
            view->pos.x += 0.2 * cam->speed * (target.x - view->pos.x);
            view->pos.y += 0.2 * cam->speed * (target.y - view->pos.y);
            view->pos.z += 0.2 * cam->speed * (target.z - view->pos.z);
            view->zoom += 0.2 * cam->speed * (dist - view->zoom);
            if ((cam->speed += 0.01) > 1.0) {
                cam->speed = 1.0f;
            }
        }
        if (lbl_1_bss_320 > 0) {
            fit2 = lbl_1_rodata_74;
            rot.x = 90.0f;
            rot.y = 0.0f;
            rot.z = 0.0f;
            fit2.fov = 0.017453292f * work->shadowFov;
            fit2.w = w;
            fit2.h = h;
            MTXRotRad(rotX2, 'x', 0.017453292f * rot.x);
            MTXRotRad(rotY2, 'y', 0.017453292f * rot.y);
            MTXRotRad(rotZ2, 'z', 0.017453292f * rot.z);
            MTXConcat(rotY2, rotX2, rotX2);
            MTXConcat(rotX2, rotZ2, mtx2);
            MTXMultVecSR(mtx2, &fit2.dir, &fit2.dir);
            MTXMultVecSR(mtx2, &fit2.up, &fit2.up);
            dist2 = fn_1_464C(camBit, &fit2, lbl_1_bss_0, lbl_1_bss_320, &target2);
            VECAdd(&target2, &fit2.dir, &pos2);
            Hu3DShadowMultiPosSet(&target2, &fit2.up, &pos2, camBit);
        }
    }
}

s32 fn_1_2134(s32 no)
{
    return lbl_1_bss_338[no];
}

void fn_1_214C(s32 no)
{
    lbl_1_bss_338[no] = 1;
}

void fn_1_2168(s32 no)
{
    lbl_1_bss_338[no] = 0;
}

s32 fn_1_2184(void)
{
    return lbl_1_bss_390;
}

u32 lbl_1_data_138[4] = { 1, 2, 4, 8 };
u32 lbl_1_data_148[4] = { 1, 2, 4, 8 };

u32 fn_1_2194(u32 no)
{
    return lbl_1_data_138[no & 3];
}

u32 fn_1_21B0(u32 no)
{
    return lbl_1_data_148[no & 3];
}

s32 fn_1_21CC(s32 camNo, HuVecF *pos)
{
    HuVecF out;
    Hu3D3Dto2D(pos, (s16)camNo, &out);
    if (out.x < 0.0) {
        return 0;
    }
    if (out.x > 576.0f) {
        return 0;
    }
    if (out.y < 0.0) {
        return 0;
    }
    if (out.y > 480.0f) {
        return 0;
    }
    return 1;
}

static const float lbl_1_rodata_130[16] = { 0.0f, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, -1.0f, -1.0f, -1.0f, 1.0f, -1.0f, -1.0f, 0.0f };

static inline s32 M742InView(s32 camNo, HuVecF *pos, float sx, float sy, float sz)
{
    HuVecF p;
    const HuVecF *ofs;
    s32 i;
    CAMLIB_CAM *cam;
    s32 num;
    cam = fn_1_3B94(camNo);
    ofs = (const HuVecF *)lbl_1_rodata_130;
    num = 5;
    if (cam != NULL) {
        for (i = 0; i < num; i++, ofs++) {
            p.x = pos->x + ofs->x * sx;
            p.y = pos->y + ofs->y * sy;
            p.z = pos->z + ofs->z * sz;
            if (M742OnScreen(camNo, &p)) {
                return 1;
            }
        }
    }
    return 0;
}

s32 fn_1_2288(s32 camNo, HuVecF *pos, float sx, float sy, float sz)
{
    HuVecF p;
    const HuVecF *ofs;
    s32 i;
    CAMLIB_CAM *cam;
    s32 num;
    cam = fn_1_3B94(camNo);
    ofs = (const HuVecF *)lbl_1_rodata_130;
    num = 5;
    if (cam != NULL) {
        for (i = 0; i < num; i++, ofs++) {
            p.x = pos->x + ofs->x * sx;
            p.y = pos->y + ofs->y * sy;
            p.z = pos->z + ofs->z * sz;
            if (M742OnScreen(camNo, &p)) {
                return 1;
            }
        }
    }
    return 0;
}

u32 fn_1_23F4(u32 camBit, HuVecF *pos, HuVecF *ofs, float sx, float sy, float sz)
{
    HuVecF p;
    s32 i;
    u32 bit = 1;
    camBit &= fn_1_3B6C();
    if (ofs == NULL) {
        p = *pos;
    }
    else {
        PSVECAdd(pos, ofs, &p);
    }
    for (i = 0; i < 16; i++, bit <<= 1) {
        if (bit & camBit) {
            if (!M742InView(bit, &p, sx, sy, sz)) {
                camBit &= ~bit;
            }
        }
    }
    return camBit;
}

s32 fn_1_25DC(void)
{
    return MgSeqTimerValueGet();
}

s32 fn_1_25FC(s32 no)
{
    return lbl_1_bss_35C[no];
}

s32 fn_1_2614(u32 no)
{
    s32 i;
    s32 result;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_35C[i] >= 0) {
            break;
        }
    }
    if (i >= 4) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (no == lbl_1_bss_34C[i]) {
            if (lbl_1_bss_35C[i] >= 0) {
                result = 1;
            }
            else {
                result = -1;
            }
            return result;
        }
    }
}

void fn_1_26D0(u32 no, s32 a, s32 b)
{
    no &= 3;
    lbl_1_bss_34C[no] = a;
    lbl_1_bss_33C[no] = b;
}

void fn_1_2700(u32 no)
{
    no &= 3;
    lbl_1_bss_36C[no] = 1;
}

s32 fn_1_2720(void)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        if (!lbl_1_bss_36C[i]) {
            return 0;
        }
    }
    return 1;
}
