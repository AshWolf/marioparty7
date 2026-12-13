#include "REL/m772Dll.h"
#include "REL/camlib.h"
#include "game/audio.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/wipe.h"
#include "game/mg/seqman.h"
#include "game/hu3d.h"

typedef struct M772CamParam_s {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    float unk10;
    float unk14;
    GXColor color;
    s32 unk1C;
    s32 unk20[5];
} M772_CAMPARAM;

typedef struct M772StageParam_s {
    s16 unk0;
    s16 unk2;
    s32 unk4[5];
    float unk18[3];
    s32 unk24[9];
} M772_STAGEPARAM;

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
void fn_1_156C(OMOBJMAN *objman);
void fn_1_1634(OMOBJMAN *objman, HuVecF *pos, HuVecF *target, GXColor *color);
void fn_1_1794(void);
void fn_1_1D1C(OMOBJMAN *objman, u32 camBit, float fov, float near, float far, float dist, CAMLIB_CAMVIEW *view);
u32 fn_1_2968(void);
CAMLIB_CAM *fn_1_2990(u32 camBit);
void fn_1_2A20(CAMLIB_CAMHOOK hook);
void fn_1_2D84(float fov);
void fn_1_2DB4(HuVecF *dir);
void fn_1_32C0(u32 camBit, void *data);
void fn_1_3378(u32 camBit);
double fn_1_389C(u32 camBit, CAMLIB_CAMFIT *fit, CAMLIB_CAMFITPT *pts, s32 num, HuVecF *out);
void fn_1_3E48(OMOBJMAN *objman, void *param);
float fn_1_56EC(float a, float b, float t);
/* c.c */
void fn_1_72B8(OMOBJMAN *objman);
void fn_1_73B4(void);
/* d.c */
void fn_1_A6D4(OMOBJMAN *objman);
void fn_1_A7BC(void);
/* e.c */
void fn_1_DE54(OMOBJMAN *objman);

void ObjectSetup(void);
void fn_1_358(s16 mode, s16 frameNo);
void fn_1_394(s16 mode, s16 frameNo);
void fn_1_4D4(s16 mode, s16 frameNo);
void fn_1_534(s16 mode, s16 frameNo);
void fn_1_580(s16 mode, s16 frameNo);
void fn_1_664(s16 mode, s16 frameNo);
void fn_1_6E8(s16 mode, s16 frameNo);
void fn_1_8BC(s16 mode, s16 frameNo);
void fn_1_9A8(s16 mode, s16 frameNo);
void fn_1_9E0(s16 mode, s16 frameNo);
s32 fn_1_A08(s16 mode, s16 frameNo);
void fn_1_A2C(void);
s32 fn_1_A68(void);
void fn_1_AA8(void);
s32 fn_1_ADC(void);
void fn_1_B14(void);
void fn_1_B28(u32 bit, float x, float y, float z, float radius);
void fn_1_BEC(CAMLIB_CAMVIEW *a, CAMLIB_CAMVIEW *b, CAMLIB_CAMVIEW *out, float t);
void fn_1_CAC(OMOBJ *obj, u32 camBit, s32 camNo);
s32 fn_1_1218(s32 no);
void fn_1_1230(s32 no);
void fn_1_124C(s32 no);
s32 fn_1_1268(s32 camNo, HuVecF *pos);
s32 fn_1_1324(s32 camNo, HuVecF *pos, float sx, float sy, float sz);
void fn_1_1490(s32 no);
void fn_1_14AC(s32 no, HuVecF *pos);
void fn_1_14D8(s32 no, HuVecF *pos);
s32 fn_1_1504(void);
s32 fn_1_1524(s32 no);
void fn_1_153C(u32 no, s32 a, s32 b);

float lbl_1_data_0[7] = { 0.0f, -500.0f, 0.0f, -10.0f, 0.0f, 0.0f, 2000.0f };
HuVecF lbl_1_data_1C = { 0.0f, 800.0f, 0.0f };
HuVecF lbl_1_data_28 = { 0.0f, 0.0f, 0.0f };
M772_CAMPARAM lbl_1_data_34 = { -1, 0, 1, 0, 20.0f, 5000.0f, { 0xC0, 0xC0, 0xC0, 0x00 }, -1 };
M772_STAGEPARAM lbl_1_data_68 = { 0, -1, { 0x30, 0x50, 0x40, 0x60, 0x7F }, { 1800.0f, 1400.0f, 1200.0f } };
MGSEQ_PARAM lbl_1_data_B0 = { 300, 0, fn_1_358, fn_1_394, fn_1_4D4, fn_1_580, fn_1_664, fn_1_6E8, fn_1_8BC, fn_1_9A8, fn_1_9E0 };

u8 lbl_1_bss_1B40[0x4];
u8 lbl_1_bss_1B3C[0x4];
u8 lbl_1_bss_1B38[0x4];
u8 lbl_1_bss_1B30[0x8];
u8 lbl_1_bss_1930[0x200];
u8 lbl_1_bss_BD8[0xD58];
u8 lbl_1_bss_620[0x5B8];
u8 lbl_1_bss_580[0xA0];
u8 lbl_1_bss_4E0[0xA0];
u8 lbl_1_bss_4D8[0x8];
u8 lbl_1_bss_4D4[0x4];
u8 lbl_1_bss_4AC[0x28];
u8 lbl_1_bss_4A8[0x4];
u8 lbl_1_bss_4A0[0x8];
u8 lbl_1_bss_49C[0x4];
u8 lbl_1_bss_498[0x4];
u8 lbl_1_bss_494[0x4];
u8 lbl_1_bss_490[0x4];
u8 lbl_1_bss_350[0x140];
u8 lbl_1_bss_210[0x140];
u8 lbl_1_bss_20C[0x4];
OMOBJMAN *lbl_1_bss_208;
s32 lbl_1_bss_204;
s32 lbl_1_bss_200;
s32 lbl_1_bss_1FC;
s32 lbl_1_bss_1F8;
s32 lbl_1_bss_1E8[4];
s32 lbl_1_bss_1D8[4];
s32 lbl_1_bss_1C8[4];
s32 lbl_1_bss_1B4[5];
HuVecF lbl_1_bss_19C[2];
s32 lbl_1_bss_194[2];
s32 lbl_1_bss_190;
CAMLIB_CAMFITPT lbl_1_bss_0[20];

void ObjectSetup(void)
{
    s32 i;
    void *data;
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
    for (i = 0; i < 2; i++) {
        lbl_1_bss_19C[i].x = 0.0f;
        lbl_1_bss_19C[i].y = 0.0f;
        lbl_1_bss_19C[i].z = 0.0f;
        lbl_1_bss_194[i] = 0;
    }
    fn_1_B14();
    lbl_1_bss_208 = omInitObjMan(0x64, 0x2000);
    omGameSysInit(lbl_1_bss_208);
    MgSeqCreate(&lbl_1_data_B0);
    MgSeqModeHookAdd(4, fn_1_534);
    fn_1_156C(lbl_1_bss_208);
    fn_1_1634(lbl_1_bss_208, &lbl_1_data_1C, &lbl_1_data_28, (GXColor *)&lbl_1_data_34);
    fn_1_1794();
    fn_1_1D1C(lbl_1_bss_208, 1, 45.0f, 20.0f, 15000.0f, 0.0f, (CAMLIB_CAMVIEW *)lbl_1_data_0);
    data = HuDataSelHeapReadNum(0x96000B, HU_MEMNUM_OVL, HEAP_MODEL);
    fn_1_32C0(fn_1_2968(), data);
    fn_1_2A20((CAMLIB_CAMHOOK)fn_1_CAC);
    fn_1_3E48(lbl_1_bss_208, &lbl_1_data_68);
    fn_1_F124(lbl_1_bss_208);
    fn_1_72B8(lbl_1_bss_208);
    fn_1_A6D4(lbl_1_bss_208);
    fn_1_DE54(lbl_1_bss_208);
}

void fn_1_358(s16 mode, s16 frameNo)
{
    if (fn_1_A08(mode, frameNo) == 0) {
        MgSeqModeNext();
    }
}

void fn_1_394(s16 mode, s16 frameNo)
{
    if (fn_1_A08(mode, frameNo) == 0) {
        if (frameNo == 0) {
            lbl_1_bss_204 = 0;
        }
        if (lbl_1_bss_1F8 == -1) {
            lbl_1_bss_1F8 = HuAudFXPlay(0x746);
        }
        switch (lbl_1_bss_204) {
            case 0:
                lbl_1_bss_204++;
                lbl_1_bss_200 = 0;
                MgSeqModeChangeOff();
                break;
            case 1:
                if (fn_1_1218(1)) {
                    if (++lbl_1_bss_200 >= 30) {
                        lbl_1_bss_204++;
                        lbl_1_bss_200 = 0;
                        MgSeqModeNext();
                    }
                }
                break;
        }
    }
}

void fn_1_4D4(s16 mode, s16 frameNo)
{
    if (fn_1_A08(mode, frameNo) == 0) {
        if (lbl_1_bss_1FC == -1) {
            lbl_1_bss_1FC = HuAudBGMPlay(0x44);
        }
    }
}

void fn_1_534(s16 mode, s16 frameNo)
{
    if (fn_1_A08(mode, frameNo) == 0) {
        frameNo == 0;
    }
}

void fn_1_580(s16 mode, s16 frameNo)
{
    s32 i;
    s32 no;
    s32 done;
    s32 order[2] = { 0, 1 };
    done = 0;
    if (fn_1_A08(mode, frameNo) == 0) {
        for (i = 0; i < 2; i++) {
            no = order[i];
            if (lbl_1_bss_194[no]) {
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

void fn_1_664(s16 mode, s16 frameNo)
{
    if (fn_1_A08(mode, frameNo) == 0 && frameNo == 0) {
        if (lbl_1_bss_1FC != -1) {
            HuAudSStreamFadeOut(lbl_1_bss_1FC, 1000);
            lbl_1_bss_1FC = -1;
        }
    }
}

void fn_1_6E8(s16 mode, s16 frameNo)
{
    s32 done = 0;
    if (fn_1_A08(mode, frameNo) == 0) {
        if (frameNo == 0) {
            lbl_1_bss_204 = 0;
        }
        switch (lbl_1_bss_204) {
            case 0:
                lbl_1_bss_204++;
                lbl_1_bss_200 = 0;
            case 1:
                fn_1_A2C();
                fn_1_1230(2);
                lbl_1_bss_204++;
            case 2:
                if (fn_1_A68()) {
                    break;
                }
                lbl_1_bss_204++;
                lbl_1_bss_200 = 0;
                fn_1_1230(3);
                break;
            case 3:
                if (++lbl_1_bss_200 < 12) {
                    break;
                }
                fn_1_AA8();
                lbl_1_bss_204++;
            case 4:
                if (fn_1_ADC()) {
                    break;
                }
                lbl_1_bss_204++;
                lbl_1_bss_200 = 0;
            case 5:
                lbl_1_bss_204++;
            case 6:
                done = 1;
                break;
        }
        if (done) {
            MgSeqModeNext();
        }
    }
}

void fn_1_8BC(s16 mode, s16 frameNo)
{
    s32 i;
    s32 win;
    s16 star;
    s16 oldStar;
    if (fn_1_A08(mode, frameNo) == 0 && frameNo == 0) {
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

void fn_1_9A8(s16 mode, s16 frameNo)
{
    if (fn_1_A08(mode, frameNo)) {
        return;
    }
}

void fn_1_9E0(s16 mode, s16 frameNo)
{
    fn_1_A7BC();
    fn_1_73B4();
    fn_1_F1AC();
}

s32 fn_1_A08(s16 mode, s16 frameNo)
{
    fn_1_B14();
    return 0;
}

void fn_1_A2C(void)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
}

s32 fn_1_A68(void)
{
    if (WipeCheckEnd()) {
        return 1;
    }
    fn_1_1230(4);
    return 0;
}

void fn_1_AA8(void)
{
    WipeCreate(WIPE_MODE_IN, 5, 60);
    fn_1_124C(4);
}

s32 fn_1_ADC(void)
{
    if (WipeCheckEnd()) {
        return 1;
    }
    return 0;
}

void fn_1_B14(void)
{
    lbl_1_bss_190 = 0;
}

void fn_1_B28(u32 bit, float x, float y, float z, float radius)
{
    CAMLIB_CAMFITPT *pt;
    CAMLIB_CAM *cam;
    if (lbl_1_bss_190 >= 20) {
        return;
    }
    cam = fn_1_2990(bit);
    if (cam != NULL) {
        pt = &lbl_1_bss_0[lbl_1_bss_190++];
        pt->bit = bit;
        pt->pos.x = x;
        pt->pos.y = y;
        pt->pos.z = z;
        pt->radius = radius;
    }
}

void fn_1_BEC(CAMLIB_CAMVIEW *a, CAMLIB_CAMVIEW *b, CAMLIB_CAMVIEW *out, float t)
{
    fn_1_5BC0(&a->pos, &b->pos, t, &out->pos);
    out->rot.x = fn_1_56EC(a->rot.x, b->rot.x, t);
    out->rot.y = fn_1_56EC(a->rot.y, b->rot.y, t);
    out->rot.z = fn_1_56EC(a->rot.z, b->rot.z, t);
    out->zoom = a->zoom + t * (b->zoom - a->zoom);
}

static const CAMLIB_CAMFIT lbl_1_rodata_28 = { { 0.0f, 0.0f, -1.0f }, { 0.0f, 1.0f, 0.0f }, 10.0f, 640, 480, 0, 0 };

float lbl_1_data_F4[3] = { 0.5f, -1.0f, 0.0f };

void fn_1_CAC(OMOBJ *obj, u32 camBit, s32 camNo)
{
    CAMLIB_CAMFIT fit;
    Mtx m;
    Mtx mx;
    Mtx my;
    Mtx mz;
    HuVecF rot;
    HuVecF target;
    HuVecF pos;
    float unused0;
    float unused1;
    float dist;
    float t;
    float y;
    float ofs;
    float w;
    float h;
    s32 maxTime;
    CAMLIB_CAMWORK *work;
    CAMLIB_CAM *cam;
    CAMLIB_CAMVIEW *view;
    CAMLIB_CAMVIEW *view2;
    maxTime = 120;
    unused0 = 0.0f;
    unused1 = 0.0f;
    w = 640.0f;
    h = 480.0f;
    ofs = 200.0f;
    work = obj->data;
    cam = &work->cam[camNo];
    view = &cam->view;
    view2 = &cam->view2;
    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = 0;
            fn_1_2DB4((HuVecF *)lbl_1_data_F4);
            fn_1_2D84(10.0f);
            Hu3DShadowMultiCreate(work->shadowFov, 1.0f, 50000.0f, work->camBit);
            Hu3DShadowMultiSizeSet(480, work->camBit);
            Hu3DShadowMultiTPLvlSet(0.6f, work->camBit);
            Hu3DShadowMultiColSet(0, 0, 0, work->camBit);
            break;
    }
    switch (cam->mode) {
        case 0:
            cam->mode++;
            cam->time = 0;
        case 1:
            fn_1_3378(camBit);
            cam->mode++;
            cam->time = 0;
            view->pos.y = view2->pos.y = 3500.0f;
        case 2:
            cam->mode++;
            cam->time = 0;
        case 3:
            t = (float)cam->time * (1.0 / (float)maxTime);
            t = sin(M_PI * (90.0 * t) / 180.0);
            y = lbl_1_bss_19C[0].y + ofs;
            view->pos.y = view2->pos.y + t * (y - view2->pos.y);
            if (++cam->time < maxTime) {
                break;
            }
            cam->mode++;
            cam->time = 0;
        case 4:
            if (fn_1_1218(3)) {
                if (camBit == 1) {
                    view->pos.y = 2950.0f;
                    view->pos.z = -10.86f;
                    view->zoom = 650.0f;
                }
                cam->mode++;
                cam->time = 0;
            }
            else {
                y = lbl_1_bss_19C[0].y + ofs;
                view->pos.y = view->pos.y + 0.1 * (y - view->pos.y);
            }
            break;
    }
    if (lbl_1_bss_190 > 0) {
        fit = lbl_1_rodata_28;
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
        dist = fn_1_389C(camBit, &fit, lbl_1_bss_0, lbl_1_bss_190, &target);
        VECAdd(&target, &fit.dir, &pos);
        Hu3DShadowMultiPosSet(&target, &fit.up, &pos, camBit);
    }
}

s32 fn_1_1218(s32 no)
{
    return lbl_1_bss_1B4[no];
}

void fn_1_1230(s32 no)
{
    lbl_1_bss_1B4[no] = 1;
}

void fn_1_124C(s32 no)
{
    lbl_1_bss_1B4[no] = 0;
}

static inline s32 M772OnScreen(s32 camNo, HuVecF *pos)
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

s32 fn_1_1268(s32 camNo, HuVecF *pos)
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

static const HuVecF lbl_1_rodata_CC[5] = { { 0.0f, 0.0f, 0.0f }, { -1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f }, { -1.0f, -1.0f, -1.0f }, { 1.0f, -1.0f, -1.0f } };

s32 fn_1_1324(s32 camNo, HuVecF *pos, float sx, float sy, float sz)
{
    HuVecF p;
    const HuVecF *ofs;
    s32 i;
    CAMLIB_CAM *cam;
    s32 num;
    cam = fn_1_2990(camNo);
    ofs = lbl_1_rodata_CC;
    num = 5;
    if (cam != NULL) {
        for (i = 0; i < num; i++, ofs++) {
            p.x = pos->x + ofs->x * sx;
            p.y = pos->y + ofs->y * sy;
            p.z = pos->z + ofs->z * sz;
            if (M772OnScreen(camNo, &p)) {
                return 1;
            }
        }
    }
    return 0;
}

void fn_1_1490(s32 no)
{
    lbl_1_bss_194[no] = 1;
}

void fn_1_14AC(s32 no, HuVecF *pos)
{
    lbl_1_bss_19C[no] = *pos;
}

void fn_1_14D8(s32 no, HuVecF *pos)
{
    *pos = lbl_1_bss_19C[no];
}

s32 fn_1_1504(void)
{
    return MgSeqTimerValueGet();
}

s32 fn_1_1524(s32 no)
{
    return lbl_1_bss_1E8[no];
}

void fn_1_153C(u32 no, s32 a, s32 b)
{
    no &= 3;
    lbl_1_bss_1D8[no] = a;
    lbl_1_bss_1C8[no] = b;
}
