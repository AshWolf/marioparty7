#include "REL/m771Dll.h"
#include "REL/camlib.h"
#include "game/audio.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/wipe.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"

typedef struct M771CamParam_s {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    float unk10;
    float unk14;
    GXColor color;
    s32 unk1C;
    s32 unk20[5];
} M771_CAMPARAM;

typedef struct M771StageParam_s {
    s16 unk0;
    s16 unk2;
    s32 unk4[5];
    float unk18[3];
    s32 unk24[9];
} M771_STAGEPARAM;

/* b.c */
void fn_1_114C(OMOBJMAN *objman);
void fn_1_1214(OMOBJMAN *objman, HuVecF *pos, HuVecF *target, GXColor *color);
void fn_1_1374(void);
void fn_1_18FC(OMOBJMAN *objman, u32 camBit, float fov, float near, float far, float dist, CAMLIB_CAMVIEW *view);
void fn_1_2358(u32 camBit, HuVecF *dir, HuVecF *target, float fov, float dist);
u32 fn_1_2548(void);
void fn_1_2600(CAMLIB_CAMHOOK hook);
void fn_1_2994(HuVecF *dir);
void fn_1_2EA0(u32 camBit, void *data);
void fn_1_2F58(u32 camBit);
void fn_1_3A28(OMOBJMAN *objman, void *param);
float fn_1_52CC(float a, float b, float t);
/* c.c */
void fn_1_6E98(OMOBJMAN *objman);
void fn_1_6F94(void);
void fn_1_96E4(OMOBJMAN *objman);
void fn_1_97CC(void);
/* d.c */
s32 fn_1_E1E0(void);
s32 fn_1_DFA0(void);
void fn_1_E66C(OMOBJMAN *objman);
void fn_1_EF40(OMOBJMAN *objman);
void fn_1_EFC8(void);
/* e.c */
void fn_1_F54C(void);
s32 fn_1_F61C(s32 no);

void fn_1_338(s16 mode, s16 frameNo);
void fn_1_374(s16 mode, s16 frameNo);
void fn_1_578(s16 mode, s16 frameNo);
void fn_1_5D8(s16 mode, s16 frameNo);
void fn_1_63C(s16 mode, s16 frameNo);
void fn_1_6C8(s16 mode, s16 frameNo);
void fn_1_76C(s16 mode, s16 frameNo);
void fn_1_9B0(s16 mode, s16 frameNo);
void fn_1_AA4(s16 mode, s16 frameNo);
void fn_1_B14(void);
s32 fn_1_B40(s16 mode, s16 frameNo);
void fn_1_B48(void);
s32 fn_1_B84(void);
void fn_1_BC4(void);
s32 fn_1_BF8(void);
void fn_1_CF0(OMOBJ *obj, s32 camBit, s32 camNo);
s32 fn_1_1004(s32 no);
void fn_1_101C(s32 no);
void fn_1_1038(s32 no);

CAMLIB_CAMVIEW lbl_1_data_0[4] = {
    { { 0.0f, 1600.0f, 950.0f }, { -60.0f, 0.0f, 0.0f }, 2500.0f },
    { { 0.0f, 1000.0f, 0.0f }, { -40.0f, 0.0f, 0.0f }, 1500.0f },
    { { 0.0f, 1000.0f, 200.0f }, { -50.0f, 0.0f, 0.0f }, 1600.0f },
    { { 0.0f, 250.0f, -200.0f }, { -15.0f, 0.0f, 0.0f }, 1400.0f },
};
HuVecF lbl_1_data_70 = { 0.0f, 800.0f, 0.0f };
HuVecF lbl_1_data_7C = { 0.0f, 0.0f, 0.0f };
M771_CAMPARAM lbl_1_data_88 = { -1, 0, 1, 0, 20.0f, 5000.0f, { 0xC0, 0xC0, 0xC0, 0x00 }, -1 };
M771_STAGEPARAM lbl_1_data_BC = { 0, -1, { 0x30, 0x50, 0x68, 0x73, 0x7F }, { 2900.0f, 2000.0f, 1700.0f } };
MGSEQ_PARAM lbl_1_data_104 = { 0, 3, fn_1_338, fn_1_374, fn_1_578, fn_1_63C, fn_1_6C8, fn_1_76C, fn_1_9B0, fn_1_AA4, (MGSEQ_FUNC)fn_1_B14 };

u8 lbl_1_bss_6B0[0x4];
u8 lbl_1_bss_6A8[0x8];
u8 lbl_1_bss_6A4[0x4];
u8 lbl_1_bss_6A0[0x4];
u8 lbl_1_bss_69C[0x4];
u8 lbl_1_bss_49C[0x200];
u8 lbl_1_bss_3A8[0xF4];
u8 lbl_1_bss_394[0x14];
u8 lbl_1_bss_390[0x4];
u8 lbl_1_bss_38C[0x4];
u8 lbl_1_bss_37C[0x10];
u8 lbl_1_bss_32C[0x50];
u8 lbl_1_bss_328[0x4];
u8 lbl_1_bss_320[0x8];
u8 lbl_1_bss_31C[0x4];
u8 lbl_1_bss_318[0x4];
u8 lbl_1_bss_314[0x4];
u8 lbl_1_bss_310[0x4];
u8 lbl_1_bss_1D0[0x140];
u8 lbl_1_bss_90[0x140];
s32 lbl_1_bss_8C;
OMOBJMAN *lbl_1_bss_88;
MGTIMER *lbl_1_bss_84;
s32 lbl_1_bss_80;
s32 lbl_1_bss_7C;
s32 lbl_1_bss_78;
s32 lbl_1_bss_74;
s32 lbl_1_bss_64[4];
s32 lbl_1_bss_54[4];
s32 lbl_1_bss_44[4];
s32 lbl_1_bss_34[4];
s32 lbl_1_bss_4[12];
void *lbl_1_bss_0;

void ObjectSetup(void)
{
    s32 i;
    lbl_1_bss_78 = -1;
    lbl_1_bss_74 = -1;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_64[i] = 0;
        lbl_1_bss_54[i] = -1;
    }
    for (i = 0; i < 12; i++) {
        lbl_1_bss_4[i] = 0;
    }
    lbl_1_bss_88 = omInitObjMan(0x50, 0x2000);
    omGameSysInit(lbl_1_bss_88);
    lbl_1_bss_84 = MgTimerCreate(0);
    MgTimerParamSet(lbl_1_bss_84, 900, 0, 0);
    MgTimerPosSet(lbl_1_bss_84, 52.0f, 61.0f);
    MgSeqCreate(&lbl_1_data_104);
    MgSeqModeHookAdd(4, fn_1_5D8);
    fn_1_114C(lbl_1_bss_88);
    fn_1_1214(lbl_1_bss_88, &lbl_1_data_70, &lbl_1_data_7C, (GXColor *)&lbl_1_data_88);
    fn_1_1374();
    fn_1_18FC(lbl_1_bss_88, 1, 20.0f, 20.0f, 20000.0f, 0.0f, lbl_1_data_0);
    lbl_1_bss_0 = HuDataSelHeapReadNum(0x950011, HU_MEMNUM_OVL, HEAP_MODEL);
    fn_1_2EA0(fn_1_2548(), HuDataSelHeapReadNum(0x950010, HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_2600(fn_1_CF0);
    fn_1_3A28(lbl_1_bss_88, &lbl_1_data_BC);
    fn_1_EF40(lbl_1_bss_88);
    fn_1_F6D4(lbl_1_bss_88);
    fn_1_6E98(lbl_1_bss_88);
    fn_1_96E4(lbl_1_bss_88);
    fn_1_E66C(lbl_1_bss_88);
}

void fn_1_338(s16 mode, s16 frameNo)
{
    if (fn_1_B40(mode, frameNo) == 0) {
        MgSeqModeNext();
    }
}

void fn_1_374(s16 mode, s16 frameNo)
{
    if (fn_1_B40(mode, frameNo) == 0) {
        if (frameNo == 0) {
            lbl_1_bss_80 = 0;
        }
        switch (lbl_1_bss_80) {
            case 0:
                lbl_1_bss_80++;
                lbl_1_bss_7C = 0;
                lbl_1_bss_74 = HuAudFXPlay(0x741);
                MgSeqModeChangeOff();
                break;
            case 1:
                lbl_1_bss_80++;
                lbl_1_bss_7C = 0;
                fn_1_101C(1);
            case 2:
                if (!fn_1_1004(2)) {
                    break;
                }
                lbl_1_bss_80++;
                lbl_1_bss_7C = 0;
            case 3:
                lbl_1_bss_80++;
                lbl_1_bss_7C = 0;
                fn_1_101C(5);
                fn_1_101C(7);
            case 4:
                if (!fn_1_1004(6)) {
                    break;
                }
                if (!fn_1_1004(8)) {
                    break;
                }
                lbl_1_bss_80++;
                lbl_1_bss_7C = 0;
            case 5:
                if (++lbl_1_bss_7C < 30) {
                    break;
                }
                MgSeqModeNext();
                break;
        }
    }
}

void fn_1_578(s16 mode, s16 frameNo)
{
    if (fn_1_B40(mode, frameNo) == 0) {
        if (lbl_1_bss_78 == -1) {
            lbl_1_bss_78 = HuAudBGMPlay(0x45);
        }
    }
}

void fn_1_5D8(s16 mode, s16 frameNo)
{
    if (fn_1_B40(mode, frameNo) == 0) {
        if (frameNo == 0) {
            MgTimerModeOnSet(lbl_1_bss_84, 0);
            fn_1_F54C();
        }
    }
}

void fn_1_63C(s16 mode, s16 frameNo)
{
    s32 done = 0;
    if (fn_1_B40(mode, frameNo) == 0) {
        if (MgTimerDoneCheck(lbl_1_bss_84)) {
            done = 1;
        }
        if (fn_1_DFA0() == 0) {
            done = 1;
        }
        if (fn_1_E1E0() == 0) {
            done = 1;
        }
        if (done) {
            MgSeqModeNext();
        }
    }
}

void fn_1_6C8(s16 mode, s16 frameNo)
{
    if (fn_1_B40(mode, frameNo) == 0) {
        if (frameNo == 0) {
            MgTimerModeOffSet(lbl_1_bss_84);
            MgTimerRecordDispOff(lbl_1_bss_84);
            if (lbl_1_bss_78 != -1) {
                HuAudSStreamFadeOut(lbl_1_bss_78, 1000);
                lbl_1_bss_78 = -1;
            }
        }
    }
}

void fn_1_76C(s16 mode, s16 frameNo)
{
    s32 i;
    s32 done = 0;
    if (fn_1_B40(mode, frameNo) == 0) {
        if (frameNo == 0) {
            lbl_1_bss_80 = 0;
            for (i = 0; i < 4; i++) {
                if (fn_1_F61C(i)) {
                    lbl_1_bss_54[i] = lbl_1_bss_34[i];
                }
                else {
                    lbl_1_bss_54[i] = -1;
                }
            }
        }
        switch (lbl_1_bss_80) {
            case 0:
                lbl_1_bss_80++;
                lbl_1_bss_7C = 0;
            case 1:
                lbl_1_bss_80++;
                fn_1_B48();
                fn_1_101C(9);
            case 2:
                if (fn_1_B84()) {
                    break;
                }
                lbl_1_bss_80++;
                lbl_1_bss_7C = 0;
                fn_1_2EA0(1, lbl_1_bss_0);
                fn_1_101C(10);
                break;
            case 3:
                fn_1_BC4();
                lbl_1_bss_80++;
            case 4:
                if (fn_1_BF8()) {
                    break;
                }
                lbl_1_bss_80++;
                lbl_1_bss_7C = 0;
            case 5:
                lbl_1_bss_80++;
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

void fn_1_9B0(s16 mode, s16 frameNo)
{
    s32 i;
    s32 win;
    s16 coin;
    s32 oldCoin;
    if (fn_1_B40(mode, frameNo) == 0 && frameNo == 0) {
        win = 0;
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_54[i] >= 0) {
                oldCoin = GwPlayer[i].unk32;
                coin = oldCoin + fn_1_F61C(i);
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

void fn_1_AA4(s16 mode, s16 frameNo)
{
    if (fn_1_B40(mode, frameNo) == 0) {
        if (lbl_1_bss_74 != -1) {
            HuAudFXFadeOut(lbl_1_bss_74, 1000);
            lbl_1_bss_74 = -1;
        }
    }
}

void fn_1_B14(void)
{
    fn_1_97CC();
    fn_1_6F94();
    fn_1_F75C();
    fn_1_EFC8();
}

s32 fn_1_B40(s16 mode, s16 frameNo)
{
    return 0;
}

void fn_1_B48(void)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
}

s32 fn_1_B84(void)
{
    if (WipeCheckEnd()) {
        return 1;
    }
    fn_1_101C(11);
    return 0;
}

void fn_1_BC4(void)
{
    WipeCreate(WIPE_MODE_IN, 5, 60);
    fn_1_1038(11);
}

s32 fn_1_BF8(void)
{
    if (WipeCheckEnd()) {
        return 1;
    }
    return 0;
}

void fn_1_C30(CAMLIB_CAMVIEW *a, CAMLIB_CAMVIEW *b, CAMLIB_CAMVIEW *out, float t)
{
    fn_1_57A0(&a->pos, &b->pos, t, &out->pos);
    out->rot.x = fn_1_52CC(a->rot.x, b->rot.x, t);
    out->rot.y = fn_1_52CC(a->rot.y, b->rot.y, t);
    out->rot.z = fn_1_52CC(a->rot.z, b->rot.z, t);
    out->zoom = a->zoom + t * (b->zoom - a->zoom);
}

float lbl_1_data_148[4] = { 0.3f, -1.0f, -0.3f, 0.0f };

void fn_1_CF0(OMOBJ *obj, s32 camBit, s32 camNo)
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
    ofsX = 300.0f;
    ofsZ = -300.0f;
    ofsZoom = -500.0f;
    work = obj->data;
    cam = &work->cam[camNo];
    view = &cam->view;
    view2 = &cam->view2;
    switch (cam->mode) {
        case 0:
            cam->mode++;
            cam->time = 0;
            cam->speed = 0.05f;
            fn_1_2994((HuVecF *)lbl_1_data_148);
        case 1:
            fn_1_2F58(camBit);
            cam->mode++;
            cam->time = 0;
            view->pos.x += ofsX;
            view->pos.z += ofsZ;
            view->zoom += ofsZoom;
            fn_1_2358(camBit, &work->lightDir, &view->pos, 20.0f, 1200.0f);
            Hu3DShadowMultiTPLvlSet(0.5f, camBit);
            Hu3DShadowMultiColSet(0, 0, 0, camBit);
        case 2:
            if (!fn_1_1004(0)) {
                break;
            }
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

s32 fn_1_1004(s32 no)
{
    return lbl_1_bss_4[no];
}

void fn_1_101C(s32 no)
{
    lbl_1_bss_4[no] = 1;
}

void fn_1_1038(s32 no)
{
    lbl_1_bss_4[no] = 0;
}

s32 fn_1_1054(s32 no)
{
    return 0xFFFF;
}

s32 fn_1_1060(s32 no)
{
    return 15;
}

s32 fn_1_1068(void)
{
    return MgTimerValueGet(lbl_1_bss_84);
}

s32 fn_1_1094(s32 no)
{
    return lbl_1_bss_54[no];
}

void fn_1_10AC(u32 no, s32 a, s32 b)
{
    no &= 3;
    lbl_1_bss_44[no] = a;
    lbl_1_bss_34[no] = b;
}

void fn_1_10DC(u32 no)
{
    no &= 3;
    lbl_1_bss_64[no] = 1;
}

s32 fn_1_10FC(void)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        if (!lbl_1_bss_64[i]) {
            return 0;
        }
    }
    return 1;
}
