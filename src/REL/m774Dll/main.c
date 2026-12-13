#include "REL/m774Dll.h"
#include "REL/camlib.h"
#include "game/audio.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/wipe.h"
#include "game/mg/seqman.h"
#include "game/hu3d.h"

typedef struct M774CamParam_s {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    float unk10;
    float unk14;
    GXColor color;
    s32 unk1C;
    s32 unk20[5];
} M774_CAMPARAM;

typedef struct M774StageParam_s {
    s16 unk0;
    s16 unk2;
    s32 unk4[5];
    float unk18[3];
    s32 unk24[9];
} M774_STAGEPARAM;

typedef struct CamLibCamFit_s {
    HuVecF dir; /* 0x00 */
    HuVecF up; /* 0x0C */
    float fov; /* 0x18 */
    s32 w; /* 0x1C */
    s32 h; /* 0x20 */
    s32 marginX; /* 0x24 */
    s32 marginY; /* 0x28 */
} CAMLIB_CAMFIT;

typedef struct CamLibCamFitPt_s {
    u32 bit; /* 0x00 */
    HuVecF pos; /* 0x04 */
    float radius; /* 0x10 */
} CAMLIB_CAMFITPT;

/* b.c */
void fn_1_1C98(OMOBJMAN *objman);
void fn_1_1D60(OMOBJMAN *objman, HuVecF *pos, HuVecF *target, GXColor *color);
void fn_1_2448(OMOBJMAN *objman, u32 camBit, float fov, float near, float far, float dist, CAMLIB_CAMVIEW *view);
u32 fn_1_3094(void);
CAMLIB_CAM *fn_1_30BC(u32 camBit);
void fn_1_314C(CAMLIB_CAMHOOK hook);
void fn_1_3174(u32 camBit, float aspect);
void fn_1_31E8(u32 camBit, float x, float y, float w, float h);
void fn_1_34E0(HuVecF *dir);
void fn_1_39EC(u32 camBit, void *data);
s32 fn_1_3F44(u32 camBit);
double fn_1_3FC8(u32 camBit, CAMLIB_CAMFIT *fit, CAMLIB_CAMFITPT *pts, s32 num, HuVecF *out);
void fn_1_4574(OMOBJMAN *objman, void *param);
float fn_1_5E18(float a, float b, float t);
void fn_1_62EC(HuVecF *a, HuVecF *b, float t, HuVecF *out);
/* c.c */
void fn_1_79E4(OMOBJMAN *objman);
void fn_1_7AE0(void);
/* d.c */
void fn_1_9A1C(OMOBJMAN *objman);
void fn_1_9B04(void);
/* e.c */
void fn_1_D100(OMOBJMAN *objman);
/* f.c */
void fn_1_F268(OMOBJMAN *objman);
void fn_1_F2F0(void);

void ObjectSetup(void);
void fn_1_390(s16 mode, s16 frameNo);
void fn_1_3CC(s16 mode, s16 frameNo);
void fn_1_6EC(s16 mode, s16 frameNo);
void fn_1_74C(s16 mode, s16 frameNo);
void fn_1_798(s16 mode, s16 frameNo);
void fn_1_934(s16 mode, s16 frameNo);
void fn_1_9EC(s16 mode, s16 frameNo);
void fn_1_BDC(s16 mode, s16 frameNo);
void fn_1_CC8(s16 mode, s16 frameNo);
void fn_1_D38(void);
s32 fn_1_D60(s16 mode, s16 frameNo);
void fn_1_D84(void);
s32 fn_1_DC0(void);
void fn_1_E00(void);
s32 fn_1_E34(void);
void fn_1_E6C(void);
void fn_1_E80(u32 bit, float x, float y, float z, float radius);
void fn_1_F44(CAMLIB_CAMVIEW *a, CAMLIB_CAMVIEW *b, CAMLIB_CAMVIEW *out, float t);
void fn_1_1004(OMOBJ *obj, u32 camBit, s32 camNo);
s32 fn_1_1724(s32 no);
void fn_1_173C(s32 no);
void fn_1_1758(s32 no);
u32 fn_1_1774(u32 no);
u32 fn_1_1790(u32 no);
s32 fn_1_17AC(s32 camNo, HuVecF *pos);
s32 fn_1_1868(s32 camNo, HuVecF *pos, float sx, float sy, float sz);
u32 fn_1_19D4(u32 camBit, HuVecF *pos, HuVecF *ofs, float sx, float sy, float sz);
void fn_1_1BD8(s32 no, HuVecF *pos);
void fn_1_1C04(s32 no, HuVecF *pos);
s32 fn_1_1C30(void);
s32 fn_1_1C50(s32 no);
void fn_1_1C68(u32 no, s32 a, s32 b);

float lbl_1_data_0[7] = { 0.0f, 0.0f, 0.0f, -10.0f, 0.0f, 0.0f, 1200.0f };
HuVecF lbl_1_data_1C = { 0.0f, 800.0f, 0.0f };
HuVecF lbl_1_data_28 = { 0.0f, 0.0f, 0.0f };
M774_CAMPARAM lbl_1_data_34 = { -1, 0, 1, 0, 20.0f, 5000.0f, { 0xC0, 0xC0, 0xC0, 0x00 }, -1 };
M774_STAGEPARAM lbl_1_data_68 = { 0, -1, { 0x30, 0x50, 0x68, 0x73, 0x7F }, { 3800.0f, 2400.0f, 1800.0f } };
MGSEQ_PARAM lbl_1_data_B0 = { 300, 0, fn_1_390, fn_1_3CC, fn_1_6EC, fn_1_798, fn_1_934, fn_1_9EC, fn_1_BDC, fn_1_CC8, (MGSEQ_FUNC)fn_1_D38 };

u8 lbl_1_bss_1600[0x4];
u8 lbl_1_bss_15FC[0x4];
u8 lbl_1_bss_15F8[0x4];
u8 lbl_1_bss_15F0[0x8];
u8 lbl_1_bss_13F0[0x200];
u8 lbl_1_bss_4F0[0xF00];
u8 lbl_1_bss_4E8[0x8];
u8 lbl_1_bss_4E0[0x8];
u8 lbl_1_bss_4DC[0x4];
u8 lbl_1_bss_4B4[0x28];
u8 lbl_1_bss_4B0[0x4];
u8 lbl_1_bss_4A8[0x8];
u8 lbl_1_bss_4A4[0x4];
u8 lbl_1_bss_4A0[0x4];
u8 lbl_1_bss_49C[0x4];
u8 lbl_1_bss_498[0x4];
u8 lbl_1_bss_358[0x140];
u8 lbl_1_bss_218[0x140];
u8 lbl_1_bss_214[0x4];
OMOBJMAN *lbl_1_bss_210;
s32 lbl_1_bss_20C;
s32 lbl_1_bss_208;
s32 lbl_1_bss_204;
s32 lbl_1_bss_200;
s32 lbl_1_bss_1FC;
s32 lbl_1_bss_1F8;
s32 lbl_1_bss_1E8[4];
s32 lbl_1_bss_1D8[4];
s32 lbl_1_bss_1C8[4];
s32 lbl_1_bss_1B4[5];
void *lbl_1_bss_1B0;
float lbl_1_bss_1AC;
HuVecF lbl_1_bss_194[2];
s32 lbl_1_bss_190;
CAMLIB_CAMFITPT lbl_1_bss_0[20];

void ObjectSetup(void)
{
    s32 i;
    void *data;
    lbl_1_bss_204 = -1;
    lbl_1_bss_200 = -1;
    lbl_1_bss_1FC = -1;
    lbl_1_bss_1F8 = -1;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_1E8[i] = -1;
        lbl_1_bss_1D8[i] = 0;
        lbl_1_bss_1C8[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        lbl_1_bss_1B4[i] = 0;
    }
    lbl_1_bss_1AC = 641.0f;
    fn_1_E6C();
    lbl_1_bss_210 = omInitObjMan(0x32, 0x2000);
    omGameSysInit(lbl_1_bss_210);
    MgSeqCreate(&lbl_1_data_B0);
    MgSeqModeHookAdd(4, fn_1_74C);
    fn_1_1C98(lbl_1_bss_210);
    fn_1_1D60(lbl_1_bss_210, &lbl_1_data_1C, &lbl_1_data_28, (GXColor *)&lbl_1_data_34);
    fn_1_2448(lbl_1_bss_210, 3, 45.0f, 20.0f, 20000.0f, 0.0f, (CAMLIB_CAMVIEW *)lbl_1_data_0);
    lbl_1_bss_1B0 = HuDataSelHeapReadNum(0x980008, HU_MEMNUM_OVL, HEAP_MODEL);
    data = HuDataSelHeapReadNum(0x980007, HU_MEMNUM_OVL, HEAP_MODEL);
    fn_1_39EC(fn_1_3094(), data);
    fn_1_314C((CAMLIB_CAMHOOK)fn_1_1004);
    fn_1_31E8(1, 0.0f, 0.0f, 320.0f, 480.0f);
    fn_1_31E8(2, 320.0f, 0.0f, 320.0f, 480.0f);
    fn_1_4574(lbl_1_bss_210, &lbl_1_data_68);
    fn_1_F268(lbl_1_bss_210);
    fn_1_79E4(lbl_1_bss_210);
    fn_1_9A1C(lbl_1_bss_210);
    fn_1_D100(lbl_1_bss_210);
}

void fn_1_390(s16 mode, s16 frameNo)
{
    if (fn_1_D60(mode, frameNo) == 0) {
        MgSeqModeNext();
    }
}

void fn_1_3CC(s16 mode, s16 frameNo)
{
    float t;
    s32 maxTime = 90;
    if (fn_1_D60(mode, frameNo) == 0) {
        if (frameNo == 0) {
            lbl_1_bss_20C = 0;
        }
        switch (lbl_1_bss_20C) {
            case 0:
                lbl_1_bss_20C++;
                lbl_1_bss_208 = 0;
                lbl_1_bss_200 = HuAudFXPlay(0x74E);
                lbl_1_bss_1FC = HuAudFXPlay(0x74F);
                MgSeqModeChangeOff();
                break;
            case 1:
                lbl_1_bss_20C++;
                lbl_1_bss_208 = 0;
            case 2:
                if (!fn_1_1724(0)) {
                    break;
                }
                lbl_1_bss_20C++;
                lbl_1_bss_208 = 0;
                if (lbl_1_bss_1FC != -1) {
                    HuAudFXFadeOut(lbl_1_bss_1FC, 1000);
                    lbl_1_bss_1FC = -1;
                }
            case 3:
                t = (float)lbl_1_bss_208 * (1.0 / (float)maxTime);
                t = sin(M_PI * (90.0 * t) / 180.0);
                lbl_1_bss_1AC = 641.0 - 321.0 * t;
                if (++lbl_1_bss_208 <= maxTime) {
                    break;
                }
                lbl_1_bss_20C++;
                lbl_1_bss_208 = 0;
                lbl_1_bss_1AC = 320.0f;
            case 4:
                if (!fn_1_1724(1)) {
                    break;
                }
                if (++lbl_1_bss_208 < 30) {
                    break;
                }
                MgSeqModeNext();
                break;
        }
    }
}

void fn_1_6EC(s16 mode, s16 frameNo)
{
    if (fn_1_D60(mode, frameNo) == 0) {
        if (lbl_1_bss_204 == -1) {
            lbl_1_bss_204 = HuAudBGMPlay(0x44);
        }
    }
}

void fn_1_74C(s16 mode, s16 frameNo)
{
    if (fn_1_D60(mode, frameNo) == 0) {
        frameNo == 0;
    }
}

void fn_1_798(s16 mode, s16 frameNo)
{
    s32 i;
    s32 j;
    s32 no;
    s32 done;
    s32 k;
    s32 tmp;
    s32 order[2] = { 0, 1 };
    done = 0;
    if (fn_1_D60(mode, frameNo) == 0) {
        for (i = 0; i < 10; i++) {
            for (j = 0; j < 2; j++) {
                k = 2.0 * M774_RANDF();
                tmp = order[j];
                order[j] = order[k];
                order[k] = tmp;
            }
        }
        for (i = 0; i < 2; i++) {
            no = order[i];
            if (lbl_1_bss_194[no].z >= 10450.0) {
                lbl_1_bss_1E8[no] = lbl_1_bss_1C8[no];
                done = 1;
                break;
            }
        }
        if (done) {
            MgSeqModeNext();
        }
    }
}

void fn_1_934(s16 mode, s16 frameNo)
{
    if (fn_1_D60(mode, frameNo) == 0 && frameNo == 0) {
        if (lbl_1_bss_204 != -1) {
            HuAudSStreamFadeOut(lbl_1_bss_204, 1000);
            lbl_1_bss_204 = -1;
        }
        if (lbl_1_bss_200 != -1) {
            HuAudFXStop(lbl_1_bss_200);
            lbl_1_bss_200 = -1;
        }
    }
}

void fn_1_9EC(s16 mode, s16 frameNo)
{
    s32 done = 0;
    if (fn_1_D60(mode, frameNo) == 0) {
        if (frameNo == 0) {
            lbl_1_bss_20C = 0;
        }
        switch (lbl_1_bss_20C) {
            case 0:
                lbl_1_bss_20C++;
                lbl_1_bss_208 = 0;
            case 1:
                fn_1_D84();
                fn_1_173C(2);
                lbl_1_bss_20C++;
            case 2:
                if (fn_1_DC0()) {
                    break;
                }
                lbl_1_bss_20C++;
                lbl_1_bss_208 = 0;
                lbl_1_bss_1AC = 641.0f;
                fn_1_39EC(1, lbl_1_bss_1B0);
                fn_1_173C(3);
                break;
            case 3:
                fn_1_E00();
                lbl_1_bss_1F8 = HuAudFXPlay(0x74F);
                lbl_1_bss_20C++;
            case 4:
                if (fn_1_E34()) {
                    break;
                }
                lbl_1_bss_20C++;
                lbl_1_bss_208 = 0;
            case 5:
                lbl_1_bss_20C++;
            case 6:
                done = 1;
                break;
        }
        if (done) {
            MgSeqModeNext();
        }
    }
}

void fn_1_BDC(s16 mode, s16 frameNo)
{
    s32 i;
    s32 win;
    s16 star;
    s16 oldStar;
    if (fn_1_D60(mode, frameNo) == 0 && frameNo == 0) {
        win = 0;
        for (i = 0; i < 1; i++) {
            if (lbl_1_bss_1E8[i] >= 0) {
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

void fn_1_CC8(s16 mode, s16 frameNo)
{
    if (fn_1_D60(mode, frameNo) == 0) {
        if (lbl_1_bss_1F8 != -1) {
            HuAudFXFadeOut(lbl_1_bss_1F8, 1000);
            lbl_1_bss_1F8 = -1;
        }
    }
}

void fn_1_D38(void)
{
    fn_1_9B04();
    fn_1_7AE0();
    fn_1_F2F0();
}

s32 fn_1_D60(s16 mode, s16 frameNo)
{
    fn_1_E6C();
    return 0;
}

void fn_1_D84(void)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
}

s32 fn_1_DC0(void)
{
    if (WipeCheckEnd()) {
        return 1;
    }
    fn_1_173C(4);
    return 0;
}

void fn_1_E00(void)
{
    WipeCreate(WIPE_MODE_IN, 5, 60);
    fn_1_1758(4);
}

s32 fn_1_E34(void)
{
    if (WipeCheckEnd()) {
        return 1;
    }
    return 0;
}

void fn_1_E6C(void)
{
    lbl_1_bss_190 = 0;
}

void fn_1_E80(u32 bit, float x, float y, float z, float radius)
{
    CAMLIB_CAMFITPT *pt;
    CAMLIB_CAM *cam;
    if (lbl_1_bss_190 >= 20) {
        return;
    }
    cam = fn_1_30BC(bit);
    if (cam != NULL) {
        pt = &lbl_1_bss_0[lbl_1_bss_190++];
        pt->bit = bit;
        pt->pos.x = x;
        pt->pos.y = y;
        pt->pos.z = z;
        pt->radius = radius;
    }
}

void fn_1_F44(CAMLIB_CAMVIEW *a, CAMLIB_CAMVIEW *b, CAMLIB_CAMVIEW *out, float t)
{
    fn_1_62EC(&a->pos, &b->pos, t, &out->pos);
    out->rot.x = fn_1_5E18(a->rot.x, b->rot.x, t);
    out->rot.y = fn_1_5E18(a->rot.y, b->rot.y, t);
    out->rot.z = fn_1_5E18(a->rot.z, b->rot.z, t);
    out->zoom = a->zoom + t * (b->zoom - a->zoom);
}

static const CAMLIB_CAMFIT lbl_1_rodata_88 = { { 0.0f, 0.0f, -1.0f }, { 0.0f, 1.0f, 0.0f }, 45.0f, 320, 480, 0, 0 };

float lbl_1_data_F4[3] = { 0.5f, -1.0f, -0.5f };

void fn_1_1004(OMOBJ *obj, u32 camBit, s32 camNo)
{
    CAMLIB_CAMFIT fit;
    Mtx m;
    Mtx mx;
    Mtx my;
    Mtx mz;
    HuVecF target;
    HuVecF rot;
    HuVecF pos;
    HuVecF up;
    float dist;
    float minY;
    float t;
    float ofs;
    float aw;
    float ah;
    float x;
    float y;
    float w;
    float h;
    s32 maxTime;
    CAMLIB_CAMWORK *work;
    CAMLIB_CAM *cam;
    CAMLIB_CAMVIEW *view;
    CAMLIB_CAMVIEW *view2;
    maxTime = 30;
    ofs = -100.0f;
    work = obj->data;
    cam = &work->cam[camNo];
    view = &cam->view;
    view2 = &cam->view2;
    x = 0.0f;
    y = 0.0f;
    w = 640.0f;
    h = 480.0f;
    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = 0;
            fn_1_34E0((HuVecF *)lbl_1_data_F4);
            Hu3DShadowMultiCreate(work->shadowFov, 1.0f, 50000.0f, work->camBit);
            Hu3DShadowMultiSizeSet(240, work->camBit);
            Hu3DShadowMultiTPLvlSet(0.6f, work->camBit);
            Hu3DShadowMultiColSet(0, 0, 0, work->camBit);
            break;
    }
    switch (cam->mode) {
        case 0:
            cam->mode++;
            cam->time = 0;
            cam->speed = 0.01f;
        case 1:
            if (++cam->time < 120) {
                break;
            }
            cam->mode++;
            cam->time = 0;
            fn_1_173C(0);
        case 2:
            if (fn_1_3F44(camBit)) {
                break;
            }
            cam->mode++;
            cam->time = 0;
            fn_1_173C(1);
        case 3:
            t = (float)cam->time * (1.0 / (float)maxTime);
            target = lbl_1_bss_194[camNo];
            target.y = view2->pos.y;
            target.z += ofs;
            minY = view2->pos.z;
            if (target.z < minY) {
                target.z = minY;
            }
            fn_1_62EC(&view2->pos, &target, t, &view->pos);
            if (++cam->time < maxTime) {
                break;
            }
            cam->mode++;
            cam->time = 0;
        case 4:
            if (fn_1_1724(3)) {
                cam->mode++;
                cam->time = 0;
            }
            else {
                target = lbl_1_bss_194[camNo];
                target.y = view2->pos.y;
                target.z += ofs;
                minY = view2->pos.z;
                if (target.z < minY) {
                    target.z = minY;
                }
                fn_1_62EC(&view->pos, &target, 0.1f, &view->pos);
            }
            break;
    }
    switch (camBit) {
        case 1:
            x = 0.0f;
            y = 0.0f;
            w = lbl_1_bss_1AC - 1.0;
            h = 480.0f;
            break;
        case 2:
            x = (s32)(1.0 + lbl_1_bss_1AC);
            y = 0.0f;
            w = 640.0 - x;
            h = 480.0f;
            break;
    }
    fn_1_31E8(camBit, x, y, w, h);
    if (w > 0.0) {
        if (camBit == 1) {
            aw = 0.9f * w;
            ah = h;
        }
        else {
            float sw = 319.0f;
            aw = 0.9f * sw;
            ah = 480.0f;
        }
        fn_1_3174(camBit, aw / ah);
        if (lbl_1_bss_190 > 0) {
            fit = lbl_1_rodata_88;
            rot.x = 90.0f;
            rot.y = 0.0f;
            rot.z = 0.0f;
            fit.fov = 0.017453292f * work->shadowFov;
            fit.w = w;
            fit.h = h;
            MTXRotRad(mx, 'x', 0.017453292f * rot.x);
            MTXRotRad(my, 'y', 0.017453292f * rot.y);
            MTXRotRad(mz, 'z', 0.017453292f * rot.z);
            MTXConcat(my, mx, mx);
            MTXConcat(mx, mz, m);
            MTXMultVecSR(m, &fit.dir, &fit.dir);
            MTXMultVecSR(m, &fit.up, &fit.up);
            dist = fn_1_3FC8(camBit, &fit, lbl_1_bss_0, lbl_1_bss_190, &pos);
            VECAdd(&pos, &fit.dir, &up);
            Hu3DShadowMultiPosSet(&pos, &fit.up, &up, camBit);
        }
    }
}

s32 fn_1_1724(s32 no)
{
    return lbl_1_bss_1B4[no];
}

void fn_1_173C(s32 no)
{
    lbl_1_bss_1B4[no] = 1;
}

void fn_1_1758(s32 no)
{
    lbl_1_bss_1B4[no] = 0;
}

u32 lbl_1_data_100[4] = { 1, 2, 4, 8 };
u32 lbl_1_data_110[4] = { 1, 2, 4, 8 };

u32 fn_1_1774(u32 no)
{
    return lbl_1_data_100[no & 3];
}

u32 fn_1_1790(u32 no)
{
    return lbl_1_data_110[no & 3];
}

static inline s32 M774OnScreen(s32 camNo, HuVecF *pos)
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

s32 fn_1_17AC(s32 camNo, HuVecF *pos)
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

static const HuVecF lbl_1_rodata_F4[5] = { { 0.0f, 0.0f, 0.0f }, { -1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f }, { -1.0f, -1.0f, -1.0f }, { 1.0f, -1.0f, -1.0f } };

static inline s32 M774InView(s32 camNo, HuVecF *pos, float sx, float sy, float sz)
{
    HuVecF p;
    const HuVecF *ofs;
    s32 i;
    CAMLIB_CAM *cam;
    s32 num;
    cam = fn_1_30BC(camNo);
    ofs = lbl_1_rodata_F4;
    num = 5;
    if (cam != NULL) {
        for (i = 0; i < num; i++, ofs++) {
            p.x = pos->x + ofs->x * sx;
            p.y = pos->y + ofs->y * sy;
            p.z = pos->z + ofs->z * sz;
            if (M774OnScreen(camNo, &p)) {
                return 1;
            }
        }
    }
    return 0;
}

s32 fn_1_1868(s32 camNo, HuVecF *pos, float sx, float sy, float sz)
{
    HuVecF p;
    const HuVecF *ofs;
    s32 i;
    CAMLIB_CAM *cam;
    s32 num;
    cam = fn_1_30BC(camNo);
    ofs = lbl_1_rodata_F4;
    num = 5;
    if (cam != NULL) {
        for (i = 0; i < num; i++, ofs++) {
            p.x = pos->x + ofs->x * sx;
            p.y = pos->y + ofs->y * sy;
            p.z = pos->z + ofs->z * sz;
            if (M774OnScreen(camNo, &p)) {
                return 1;
            }
        }
    }
    return 0;
}

u32 fn_1_19D4(u32 camBit, HuVecF *pos, HuVecF *ofs, float sx, float sy, float sz)
{
    HuVecF p;
    s32 i;
    u32 bit = 1;
    if (lbl_1_bss_1B4[3] == 0) {
        camBit &= fn_1_3094();
    }
    else {
        camBit &= 1;
    }
    if (ofs == NULL) {
        p = *pos;
    }
    else {
        PSVECAdd(pos, ofs, &p);
    }
    for (i = 0; i < 16; i++, bit <<= 1) {
        if (bit & camBit) {
            if (!M774InView(bit, &p, sx, sy, sz)) {
                camBit &= ~bit;
            }
        }
    }
    return camBit;
}

void fn_1_1BD8(s32 no, HuVecF *pos)
{
    lbl_1_bss_194[no] = *pos;
}

void fn_1_1C04(s32 no, HuVecF *pos)
{
    *pos = lbl_1_bss_194[no];
}

s32 fn_1_1C30(void)
{
    return MgSeqTimerValueGet();
}

s32 fn_1_1C50(s32 no)
{
    return lbl_1_bss_1E8[no];
}

void fn_1_1C68(u32 no, s32 a, s32 b)
{
    no &= 3;
    lbl_1_bss_1D8[no] = a;
    lbl_1_bss_1C8[no] = b;
}
