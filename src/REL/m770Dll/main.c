#include "REL/m770Dll.h"
#include "REL/camlib.h"
#include "game/audio.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/wipe.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"

typedef struct M770CamParam_s {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    float unk10;
    float unk14;
    GXColor color;
    s32 unk1C;
    s32 unk20[5];
} M770_CAMPARAM;

typedef struct M770StageParam_s {
    s16 unk0;
    s16 unk2;
    s32 unk4[5];
    float unk18[3];
    s32 unk24[9];
} M770_STAGEPARAM;

/* b.c */
void fn_1_1090(OMOBJMAN *objman);
void fn_1_1158(OMOBJMAN *objman, HuVecF *pos, HuVecF *target, GXColor *color);
void fn_1_12B8(void);
void fn_1_1840(OMOBJMAN *objman, u32 camBit, float fov, float near, float far, float dist, CAMLIB_CAMVIEW *view);
void fn_1_229C(u32 camBit, HuVecF *dir, HuVecF *target, float fov, float dist);
u32 fn_1_248C(void);
void fn_1_2544(CAMLIB_CAMHOOK hook);
void fn_1_28D8(HuVecF *dir);
void fn_1_2DE4(u32 camBit, void *data);
void fn_1_2E9C(u32 camBit);
void fn_1_396C(OMOBJMAN *objman, void *param);
float fn_1_5210(float a, float b, float t);
/* c.c */
void fn_1_6DDC(OMOBJMAN *objman);
void fn_1_6ED8(void);
void fn_1_97F4(OMOBJMAN *objman);
void fn_1_98DC(void);
/* d.c */
s32 fn_1_D5C0(void);
s32 fn_1_D6D0(void);
void fn_1_D6E0(OMOBJMAN *objman);
void fn_1_D788(OMOBJMAN *objman);
void fn_1_D810(void);
/* e.c */
void fn_1_DD94(void);
s32 fn_1_DE64(s32 no);

void fn_1_310(s16 mode, s16 frameNo);
void fn_1_34C(s16 mode, s16 frameNo);
void fn_1_4CC(s16 mode, s16 frameNo);
void fn_1_52C(s16 mode, s16 frameNo);
void fn_1_590(s16 mode, s16 frameNo);
void fn_1_618(s16 mode, s16 frameNo);
void fn_1_6BC(s16 mode, s16 frameNo);
void fn_1_910(s16 mode, s16 frameNo);
void fn_1_A04(s16 mode, s16 frameNo);
void fn_1_A74(void);
s32 fn_1_AA0(s16 mode, s16 frameNo);
void fn_1_AA8(void);
s32 fn_1_AE4(void);
void fn_1_B24(void);
s32 fn_1_B58(void);
void fn_1_C50(OMOBJ *obj, s32 camBit, s32 camNo);
s32 fn_1_F54(s32 no);
void fn_1_F6C(s32 no);
void fn_1_F88(s32 no);

CAMLIB_CAMVIEW lbl_1_data_0 = { { 0.0f, 1600.0f, 950.0f }, { -60.0f, 0.0f, 0.0f }, 2500.0f };
HuVecF lbl_1_data_1C = { 0.0f, 800.0f, 0.0f };
HuVecF lbl_1_data_28 = { 0.0f, 0.0f, 0.0f };
M770_CAMPARAM lbl_1_data_34 = { -1, 0, 1, 0, 20.0f, 5000.0f, { 0xC0, 0xC0, 0xC0, 0x00 }, -1 };
M770_STAGEPARAM lbl_1_data_68 = { 0, -1, { 0x30, 0x50, 0x68, 0x73, 0x7F }, { 2100.0f, 1800.0f, 1500.0f } };
MGSEQ_PARAM lbl_1_data_B0 = { 0, 0, fn_1_310, fn_1_34C, fn_1_4CC, fn_1_590, fn_1_618, fn_1_6BC, fn_1_910, fn_1_A04, (MGSEQ_FUNC)fn_1_A74 };

u8 lbl_1_bss_5E8[0x4];
u8 lbl_1_bss_5E0[0x8];
u8 lbl_1_bss_5DC[0x4];
u8 lbl_1_bss_5D8[0x4];
u8 lbl_1_bss_5D4[0x4];
u8 lbl_1_bss_3D4[0x200];
u8 lbl_1_bss_3D0[0x4];
u8 lbl_1_bss_3CC[0x4];
u8 lbl_1_bss_3C8[0x4];
u8 lbl_1_bss_3C4[0x4];
u8 lbl_1_bss_3C0[0x4];
u8 lbl_1_bss_380[0x40];
u8 lbl_1_bss_37C[0x4];
u8 lbl_1_bss_36C[0x10];
u8 lbl_1_bss_31C[0x50];
u8 lbl_1_bss_318[0x4];
u8 lbl_1_bss_310[0x8];
u8 lbl_1_bss_30C[0x4];
u8 lbl_1_bss_308[0x4];
u8 lbl_1_bss_304[0x4];
u8 lbl_1_bss_300[0x4];
u8 lbl_1_bss_1C0[0x140];
u8 lbl_1_bss_80[0x140];
s32 lbl_1_bss_7C;
OMOBJMAN *lbl_1_bss_78;
MGTIMER *lbl_1_bss_74;
s32 lbl_1_bss_70;
s32 lbl_1_bss_6C;
s32 lbl_1_bss_68;
s32 lbl_1_bss_64;
s32 lbl_1_bss_54[4];
s32 lbl_1_bss_44[4];
s32 lbl_1_bss_34[4];
s32 lbl_1_bss_24[4];
s32 lbl_1_bss_4[8];
void *lbl_1_bss_0;

void ObjectSetup(void)
{
    s32 i;
    lbl_1_bss_68 = -1;
    lbl_1_bss_64 = -1;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_54[i] = 0;
        lbl_1_bss_44[i] = -1;
    }
    for (i = 0; i < 8; i++) {
        lbl_1_bss_4[i] = 0;
    }
    lbl_1_bss_78 = omInitObjMan(0x50, 0x2000);
    omGameSysInit(lbl_1_bss_78);
    lbl_1_bss_74 = MgTimerCreate(0);
    MgTimerParamSet(lbl_1_bss_74, 900, 0, 0);
    MgSeqCreate(&lbl_1_data_B0);
    MgSeqModeHookAdd(4, fn_1_52C);
    fn_1_1090(lbl_1_bss_78);
    fn_1_1158(lbl_1_bss_78, &lbl_1_data_1C, &lbl_1_data_28, (GXColor *)&lbl_1_data_34);
    fn_1_12B8();
    fn_1_1840(lbl_1_bss_78, 1, 20.0f, 20.0f, 20000.0f, 1000.0f, &lbl_1_data_0);
    lbl_1_bss_0 = HuDataSelHeapReadNum(0x940010, HU_MEMNUM_OVL, HEAP_MODEL);
    fn_1_2DE4(fn_1_248C(), HuDataSelHeapReadNum(0x94000F, HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_2544(fn_1_C50);
    fn_1_396C(lbl_1_bss_78, &lbl_1_data_68);
    fn_1_D788(lbl_1_bss_78);
    fn_1_DF1C(lbl_1_bss_78);
    fn_1_6DDC(lbl_1_bss_78);
    fn_1_97F4(lbl_1_bss_78);
    fn_1_D6E0(lbl_1_bss_78);
}

void fn_1_310(s16 mode, s16 frameNo)
{
    if (fn_1_AA0(mode, frameNo) == 0) {
        MgSeqModeNext();
    }
}

void fn_1_34C(s16 mode, s16 frameNo)
{
    if (fn_1_AA0(mode, frameNo) == 0) {
        if (frameNo == 0) {
            lbl_1_bss_70 = 0;
        }
        switch (lbl_1_bss_70) {
            case 0:
                lbl_1_bss_70++;
                lbl_1_bss_6C = 0;
                lbl_1_bss_64 = HuAudFXPlay(0x738);
                MgSeqModeChangeOff();
                break;
            case 1:
                lbl_1_bss_70++;
                lbl_1_bss_6C = 0;
                fn_1_F6C(1);
            case 2:
                if (!fn_1_F54(2)) {
                    break;
                }
                if (!fn_1_F54(4)) {
                    break;
                }
                lbl_1_bss_70++;
                lbl_1_bss_6C = 0;
            case 3:
                if (++lbl_1_bss_6C < 30) {
                    break;
                }
                MgSeqModeNext();
                break;
        }
    }
}

void fn_1_4CC(s16 mode, s16 frameNo)
{
    if (fn_1_AA0(mode, frameNo) == 0) {
        if (lbl_1_bss_68 == -1) {
            lbl_1_bss_68 = HuAudBGMPlay(0x45);
        }
    }
}

void fn_1_52C(s16 mode, s16 frameNo)
{
    if (fn_1_AA0(mode, frameNo) == 0) {
        if (frameNo == 0) {
            MgTimerModeOnSet(lbl_1_bss_74, 0);
            fn_1_DD94();
        }
    }
}

void fn_1_590(s16 mode, s16 frameNo)
{
    s32 done = 0;
    if (fn_1_AA0(mode, frameNo) == 0) {
        if (MgTimerDoneCheck(lbl_1_bss_74)) {
            done = 1;
        }
        if (fn_1_D5C0() == 0 && fn_1_D6D0() == 0) {
            done = 1;
        }
        if (done) {
            MgSeqModeNext();
        }
    }
}

void fn_1_618(s16 mode, s16 frameNo)
{
    if (fn_1_AA0(mode, frameNo) == 0) {
        if (frameNo == 0) {
            MgTimerModeOffSet(lbl_1_bss_74);
            MgTimerRecordDispOff(lbl_1_bss_74);
            if (lbl_1_bss_68 != -1) {
                HuAudSStreamFadeOut(lbl_1_bss_68, 1000);
                lbl_1_bss_68 = -1;
            }
        }
    }
}

void fn_1_6BC(s16 mode, s16 frameNo)
{
    s32 i;
    s32 done = 0;
    if (fn_1_AA0(mode, frameNo) == 0) {
        if (frameNo == 0) {
            lbl_1_bss_70 = 0;
            for (i = 0; i < 4; i++) {
                if (fn_1_DE64(i)) {
                    lbl_1_bss_44[i] = lbl_1_bss_24[i];
                }
                else {
                    lbl_1_bss_44[i] = -1;
                }
            }
        }
        switch (lbl_1_bss_70) {
            case 0:
                lbl_1_bss_70++;
                lbl_1_bss_6C = 0;
                MgSeqModeChangeOff();
            case 1:
                if (fn_1_D6D0()) {
                    break;
                }
                lbl_1_bss_70++;
                fn_1_AA8();
                fn_1_F6C(5);
            case 2:
                if (fn_1_AE4()) {
                    break;
                }
                lbl_1_bss_70++;
                lbl_1_bss_6C = 0;
                fn_1_2DE4(1, lbl_1_bss_0);
                fn_1_F6C(6);
                break;
            case 3:
                fn_1_B24();
                lbl_1_bss_70++;
            case 4:
                if (fn_1_B58()) {
                    break;
                }
                lbl_1_bss_70++;
                lbl_1_bss_6C = 0;
            case 5:
                lbl_1_bss_70++;
            case 6:
                done = 1;
                break;
        }
        if (frameNo >= 120) {
            done = 1;
        }
        if (done) {
            MgSeqModeNext();
        }
    }
}

void fn_1_910(s16 mode, s16 frameNo)
{
    s32 i;
    s32 win;
    s16 coin;
    s32 oldCoin;
    if (fn_1_AA0(mode, frameNo) == 0 && frameNo == 0) {
        win = 0;
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_44[i] >= 0) {
                oldCoin = GwPlayer[i].unk32;
                coin = oldCoin + fn_1_DE64(i);
                if (!_CheckFlag(FLAG_MG_CIRCUIT)) {
                    GwPlayer[i].unk32 = coin;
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

void fn_1_A04(s16 mode, s16 frameNo)
{
    if (fn_1_AA0(mode, frameNo) == 0) {
        if (lbl_1_bss_64 != -1) {
            HuAudFXFadeOut(lbl_1_bss_64, 1000);
            lbl_1_bss_64 = -1;
        }
    }
}

void fn_1_A74(void)
{
    fn_1_98DC();
    fn_1_6ED8();
    fn_1_DFA4();
    fn_1_D810();
}

s32 fn_1_AA0(s16 mode, s16 frameNo)
{
    return 0;
}

void fn_1_AA8(void)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
}

s32 fn_1_AE4(void)
{
    if (WipeCheckEnd()) {
        return 1;
    }
    fn_1_F6C(7);
    return 0;
}

void fn_1_B24(void)
{
    WipeCreate(WIPE_MODE_IN, 5, 60);
    fn_1_F88(7);
}

s32 fn_1_B58(void)
{
    if (WipeCheckEnd()) {
        return 1;
    }
    return 0;
}

void fn_1_B90(CAMLIB_CAMVIEW *a, CAMLIB_CAMVIEW *b, CAMLIB_CAMVIEW *out, float t)
{
    fn_1_56E4(&a->pos, &b->pos, t, &out->pos);
    out->rot.x = fn_1_5210(a->rot.x, b->rot.x, t);
    out->rot.y = fn_1_5210(a->rot.y, b->rot.y, t);
    out->rot.z = fn_1_5210(a->rot.z, b->rot.z, t);
    out->zoom = a->zoom + t * (b->zoom - a->zoom);
}

float lbl_1_data_F4[3] = { 0.1f, -1.0f, -0.1f };

void fn_1_C50(OMOBJ *obj, s32 camBit, s32 camNo)
{
    float t;
    float ofsX;
    float ofsZ;
    float ofsZoom;
    float x;
    float z;
    float zoom;
    s32 time = 60;
    CAMLIB_CAMWORK *work;
    CAMLIB_CAM *cam;
    CAMLIB_CAMVIEW *view;
    CAMLIB_CAMVIEW *view2;
    ofsX = 0.0f;
    ofsZ = 0.0f;
    ofsZoom = 0.0f;
    work = obj->data;
    cam = &work->cam[camNo];
    view = &cam->view;
    view2 = &cam->view2;
    switch (cam->mode) {
        case 0:
            cam->mode++;
            cam->time = 0;
            cam->speed = 0.05f;
            fn_1_28D8((HuVecF *)lbl_1_data_F4);
        case 1:
            fn_1_2E9C(camBit);
            cam->mode++;
            cam->time = 0;
            view->pos.x += ofsX;
            view->pos.z += ofsZ;
            view->zoom += ofsZoom;
            fn_1_229C(camBit, &work->lightDir, &view->pos, 20.0f, 800.0f);
            Hu3DShadowMultiTPLvlSet(0.5f, camBit);
            Hu3DShadowMultiColSet(0, 0, 0, camBit);
        case 2:
            cam->mode++;
            cam->time = 0;
        case 3:
            t = (float)cam->time * (1.0 / (float)time);
            t = sin((M_PI * (90.0 * t)) / 180.0);
            x = view2->pos.x + ofsX;
            z = view2->pos.z + ofsZ;
            zoom = view2->zoom + ofsZoom;
            view->pos.x = x + t * (view2->pos.x - x);
            view->pos.z = z + t * (view2->pos.z - z);
            view->zoom = zoom + t * (view2->zoom - zoom);
            if (++cam->time >= time) {
                cam->mode++;
                cam->time = 0;
            }
            break;
    }
}

s32 fn_1_F54(s32 no)
{
    return lbl_1_bss_4[no];
}

void fn_1_F6C(s32 no)
{
    lbl_1_bss_4[no] = 1;
}

void fn_1_F88(s32 no)
{
    lbl_1_bss_4[no] = 0;
}

s32 fn_1_FA4(s32 no)
{
    return 0xFFFF;
}

s32 fn_1_FB0(s32 no)
{
    return 15;
}

s32 fn_1_FB8(void)
{
    return MgSeqTimerValueGet();
}

s32 fn_1_FD8(s32 no)
{
    return lbl_1_bss_44[no];
}

void fn_1_FF0(u32 no, s32 a, s32 b)
{
    no &= 3;
    lbl_1_bss_34[no] = a;
    lbl_1_bss_24[no] = b;
}

void fn_1_1020(u32 no)
{
    no &= 3;
    lbl_1_bss_54[no] = 1;
}

s32 fn_1_1040(void)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        if (!lbl_1_bss_54[i]) {
            return 0;
        }
    }
    return 1;
}
