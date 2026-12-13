#include "REL/m769Dll.h"
#include "REL/camlib.h"
#include "game/audio.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/wipe.h"
#include "game/mg/seqman.h"
#include "game/hu3d.h"
#include "game/hsfex.h"

typedef struct M769CamParam_s {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    float unk10;
    float unk14;
    GXColor color;
    s32 unk1C;
    s32 unk20[5];
} M769_CAMPARAM;

typedef struct M769StageParam_s {
    s16 unk0;
    s16 unk2;
    s32 unk4[5];
    float unk18[3];
    s32 unk24[9];
} M769_STAGEPARAM;

/* b.c */
void fn_1_17C0(OMOBJMAN *objman);
void fn_1_1888(OMOBJMAN *objman, HuVecF *pos, HuVecF *target, GXColor *color);
void fn_1_19E8(void);
void fn_1_1F70(OMOBJMAN *objman, u32 camBit, float fov, float near, float far, float dist, CAMLIB_CAMVIEW *view);
void fn_1_2940(u32 camBit, HuVecF *dir, HuVecF *target, float near, float dist);
u32 fn_1_2B30(void);
CAMLIB_CAM *fn_1_2B58(u32 camBit);
void fn_1_2BE8(CAMLIB_CAMHOOK hook);
void fn_1_2F7C(HuVecF *dir);
void fn_1_3488(u32 camBit, void *data);
void fn_1_3540(u32 camBit);
void fn_1_4010(OMOBJMAN *objman, void *param);
float fn_1_58B4(float a, float b, float t);
/* c.c */
void fn_1_7480(OMOBJMAN *objman);
void fn_1_96BC(OMOBJMAN *objman);
/* d.c */
/* e.c */
void fn_1_D304(OMOBJMAN *objman);
/* f.c */
void fn_1_DE78(OMOBJMAN *objman);
void fn_1_DBF4(void);
s32 fn_1_DCC4(s32 no);
/* h.c */
s32 fn_1_109FC(s32 no);
s32 fn_1_10CDC(void);
void fn_1_10DAC(s32 *x, s32 num);
/* d.c */
s32 fn_1_C820(s32 a, s32 b);
s32 fn_1_C908(void);
float fn_1_C918(void);
void fn_1_C928(s32 a, s32 b, HuVecF *out);
void fn_1_C9CC(OMOBJMAN *objman);

void ObjectSetup(void);
void fn_1_368(s16 mode, s16 frameNo);
void fn_1_3A4(s16 mode, s16 frameNo);
void fn_1_5D0(s16 mode, s16 frameNo);
void fn_1_630(s16 mode, s16 frameNo);
void fn_1_680(s16 mode, s16 frameNo);
void fn_1_7E8(s16 mode, s16 frameNo);
void fn_1_86C(s16 mode, s16 frameNo);
void fn_1_AF8(s16 mode, s16 frameNo);
void fn_1_BEC(s16 mode, s16 frameNo);
void fn_1_C5C(void);
s32 fn_1_C88(s16 mode, s16 frameNo);
void fn_1_C90(void);
s32 fn_1_CCC(void);
void fn_1_D0C(void);
s32 fn_1_D40(void);
void fn_1_E38(OMOBJ *obj, u32 camBit, s32 camNo);
s32 fn_1_11F4(s32 no);
void fn_1_120C(s32 no);
void fn_1_1228(s32 no);

CAMLIB_CAMVIEW lbl_1_data_0 = { { 0.0f, 2000.0f, 0.0f }, { -20.0f, 0.0f, 0.0f }, 2500.0f };
s32 lbl_1_data_1C = 2;
HuVecF lbl_1_data_20 = { 0.0f, 800.0f, 0.0f };
HuVecF lbl_1_data_2C = { 0.0f, 0.0f, 0.0f };
M769_CAMPARAM lbl_1_data_38 = { -1, 0, 1, 0, 20.0f, 5000.0f, { 0xC0, 0xC0, 0xC0, 0x00 }, -1 };
M769_STAGEPARAM lbl_1_data_6C = { 0, -1, { 0x30, 0x50, 0x40, 0x60, 0x7F }, { 2400.0f, 2100.0f, 1900.0f } };
MGSEQ_PARAM lbl_1_data_B4 = { 0, 1, fn_1_368, fn_1_3A4, fn_1_5D0, fn_1_680, fn_1_7E8, fn_1_86C, fn_1_AF8, fn_1_BEC, (MGSEQ_FUNC)fn_1_C5C };

u8 lbl_1_bss_B48[0x2];
u8 lbl_1_bss_B40[0x8];
u8 lbl_1_bss_B38[0x8];
u8 lbl_1_bss_B34[0x4];
u8 lbl_1_bss_B30[0x4];
u8 lbl_1_bss_B28[0x8];
u8 lbl_1_bss_928[0x200];
u8 lbl_1_bss_924[0x4];
u8 lbl_1_bss_920[0x4];
u8 lbl_1_bss_91C[0x4];
u8 lbl_1_bss_918[0x4];
u8 lbl_1_bss_914[0x4];
u8 lbl_1_bss_910[0x4];
u8 lbl_1_bss_8DC[0x34];
u8 lbl_1_bss_840[0x9C];
u8 lbl_1_bss_7A4[0x9C];
u8 lbl_1_bss_708[0x9C];
u8 lbl_1_bss_638[0xD0];
u8 lbl_1_bss_3C8[0x270];
u8 lbl_1_bss_3C4[0x4];
u8 lbl_1_bss_3B4[0x10];
u8 lbl_1_bss_364[0x50];
u8 lbl_1_bss_360[0x4];
u8 lbl_1_bss_358[0x8];
u8 lbl_1_bss_354[0x4];
u8 lbl_1_bss_350[0x4];
u8 lbl_1_bss_34C[0x4];
u8 lbl_1_bss_348[0x4];
u8 lbl_1_bss_208[0x140];
u8 lbl_1_bss_C8[0x140];
s32 lbl_1_bss_C4;
OMOBJMAN *lbl_1_bss_C0;
s32 lbl_1_bss_BC;
s32 lbl_1_bss_B8;
s32 lbl_1_bss_B4;
s32 lbl_1_bss_B0;
s32 lbl_1_bss_AC;
s32 lbl_1_bss_9C[4];
s32 lbl_1_bss_8C[4];
s32 lbl_1_bss_7C[4];
s32 lbl_1_bss_6C[4];
s32 lbl_1_bss_3C[12];
void *lbl_1_bss_38;
void *lbl_1_bss_34;
float lbl_1_bss_30;
HuVecF lbl_1_bss_0[4];

void ObjectSetup(void)
{
    s32 i;
    lbl_1_bss_B0 = -1;
    lbl_1_bss_AC = -1;
    lbl_1_bss_30 = 640.0 + lbl_1_data_1C;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_9C[i] = 0;
        lbl_1_bss_8C[i] = -1;
    }
    for (i = 0; i < 12; i++) {
        lbl_1_bss_3C[i] = 0;
    }
    lbl_1_bss_C0 = omInitObjMan(0x50, 0x2000);
    omGameSysInit(lbl_1_bss_C0);
    MgSeqCreate(&lbl_1_data_B4);
    MgSeqModeHookAdd(4, fn_1_630);
    fn_1_17C0(lbl_1_bss_C0);
    fn_1_1888(lbl_1_bss_C0, &lbl_1_data_20, &lbl_1_data_2C, (GXColor *)&lbl_1_data_38);
    fn_1_19E8();
    fn_1_1F70(lbl_1_bss_C0, 15, 20.0f, 20.0f, 20000.0f, 0.0f, &lbl_1_data_0);
    lbl_1_bss_34 = HuDataSelHeapReadNum(0x930009, HU_MEMNUM_OVL, HEAP_MODEL);
    lbl_1_bss_38 = HuDataSelHeapReadNum(0x930008, HU_MEMNUM_OVL, HEAP_MODEL);
    fn_1_3488(1, HuDataSelHeapReadNum(0x93000A, HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_2BE8((CAMLIB_CAMHOOK)fn_1_E38);
    fn_1_109FC(3);
    lbl_1_data_1C = fn_1_10CDC() / 2;
    fn_1_4010(lbl_1_bss_C0, &lbl_1_data_6C);
    fn_1_D304(lbl_1_bss_C0);
    fn_1_DE78(lbl_1_bss_C0);
    fn_1_7480(lbl_1_bss_C0);
    fn_1_96BC(lbl_1_bss_C0);
    fn_1_C9CC(lbl_1_bss_C0);
}

void fn_1_368(s16 mode, s16 frameNo)
{
    if (fn_1_C88(mode, frameNo) == 0) {
        MgSeqModeNext();
    }
}

void fn_1_3A4(s16 mode, s16 frameNo)
{
    if (fn_1_C88(mode, frameNo) == 0) {
        if (frameNo == 0) {
            lbl_1_bss_B8 = 0;
        }
        switch (lbl_1_bss_B8) {
            case 0:
                lbl_1_bss_B8++;
                lbl_1_bss_B4 = 0;
                lbl_1_bss_AC = HuAudFXPlay(0x731);
                MgSeqModeChangeOff();
                break;
            case 1:
                if (!fn_1_11F4(3)) {
                    break;
                }
                lbl_1_bss_B8++;
                lbl_1_bss_B4 = 0;
            case 2:
                lbl_1_bss_B8++;
                fn_1_C90();
                fn_1_120C(6);
            case 3:
                if (fn_1_CCC()) {
                    break;
                }
                lbl_1_bss_B8++;
                lbl_1_bss_B4 = 0;
                lbl_1_bss_30 = 160.0f;
                fn_1_3488(fn_1_2B30(), lbl_1_bss_38);
                fn_1_120C(0);
                fn_1_120C(7);
                fn_1_120C(8);
                break;
            case 4:
                fn_1_D0C();
                lbl_1_bss_B8++;
            case 5:
                if (fn_1_D40()) {
                    break;
                }
                lbl_1_bss_B8++;
                lbl_1_bss_B4 = 0;
            case 6:
                lbl_1_bss_B8++;
                MgSeqModeNext();
                break;
        }
    }
}

void fn_1_5D0(s16 mode, s16 frameNo)
{
    if (fn_1_C88(mode, frameNo) == 0) {
        if (lbl_1_bss_B0 == -1) {
            lbl_1_bss_B0 = HuAudBGMPlay(0x45);
        }
    }
}

void fn_1_630(s16 mode, s16 frameNo)
{
    if (fn_1_C88(mode, frameNo) == 0) {
        if (frameNo == 0) {
            fn_1_DBF4();
        }
    }
}

void fn_1_680(s16 mode, s16 frameNo)
{
    s32 done = 0;
    if (fn_1_C88(mode, frameNo) == 0) {
        if (frameNo == 0) {
            lbl_1_bss_B8 = 0;
        }
        switch (lbl_1_bss_B8) {
            case 0:
                if (fn_1_C918() > 180.0f) {
                    break;
                }
                lbl_1_bss_B8++;
                lbl_1_bss_B4 = 0;
            case 1:
                if (!fn_1_C820(0, 0)) {
                    break;
                }
                if (!fn_1_C908()) {
                    lbl_1_bss_B8--;
                    lbl_1_bss_B4 = 0;
                    break;
                }
                lbl_1_bss_B8++;
                lbl_1_bss_B4 = 0;
            case 2:
                done = 1;
                break;
        }
        if (done) {
            MgSeqModeNext();
        }
    }
}

void fn_1_7E8(s16 mode, s16 frameNo)
{
    if (fn_1_C88(mode, frameNo) == 0) {
        if (frameNo == 0) {
            if (lbl_1_bss_B0 != -1) {
                HuAudSStreamFadeOut(lbl_1_bss_B0, 1000);
                lbl_1_bss_B0 = -1;
            }
        }
    }
}

void fn_1_86C(s16 mode, s16 frameNo)
{
    s32 i;
    s32 done = 0;
    if (fn_1_C88(mode, frameNo) == 0) {
        if (frameNo == 0) {
            lbl_1_bss_B8 = 0;
            for (i = 0; i < 4; i++) {
                if (fn_1_DCC4(i)) {
                    lbl_1_bss_8C[i] = lbl_1_bss_6C[i];
                }
                else {
                    lbl_1_bss_8C[i] = -1;
                }
            }
        }
        switch (lbl_1_bss_B8) {
            case 0:
                lbl_1_bss_B8++;
                lbl_1_bss_B4 = 0;
            case 1:
                lbl_1_bss_B8++;
                fn_1_C90();
                fn_1_120C(9);
            case 2:
                if (fn_1_CCC()) {
                    break;
                }
                lbl_1_bss_B8++;
                lbl_1_bss_B4 = 0;
                lbl_1_bss_30 = (float)(lbl_1_data_1C + 640);
                fn_1_3488(1, lbl_1_bss_34);
                fn_1_1228(0);
                fn_1_120C(10);
                break;
            case 3:
                fn_1_D0C();
                lbl_1_bss_B8++;
            case 4:
                if (fn_1_D40()) {
                    break;
                }
                lbl_1_bss_B8++;
                lbl_1_bss_B4 = 0;
            case 5:
                lbl_1_bss_B8++;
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

void fn_1_AF8(s16 mode, s16 frameNo)
{
    s32 i;
    s32 win;
    s16 coin;
    s32 oldCoin;
    if (fn_1_C88(mode, frameNo) == 0 && frameNo == 0) {
        win = 0;
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_8C[i] >= 0) {
                oldCoin = GwPlayer[i].unk32;
                coin = oldCoin + fn_1_DCC4(i);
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

void fn_1_BEC(s16 mode, s16 frameNo)
{
    if (fn_1_C88(mode, frameNo) == 0) {
        if (lbl_1_bss_AC != -1) {
            HuAudFXFadeOut(lbl_1_bss_AC, 1000);
            lbl_1_bss_AC = -1;
        }
    }
}

void fn_1_C5C(void)
{
    fn_1_97A4();
    fn_1_757C();
    fn_1_DF00();
    fn_1_D38C();
}

s32 fn_1_C88(s16 mode, s16 frameNo)
{
    return 0;
}

void fn_1_C90(void)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
}

s32 fn_1_CCC(void)
{
    if (WipeCheckEnd()) {
        return 1;
    }
    fn_1_120C(11);
    return 0;
}

void fn_1_D0C(void)
{
    WipeCreate(WIPE_MODE_IN, 5, 60);
    fn_1_1228(11);
}

s32 fn_1_D40(void)
{
    if (WipeCheckEnd()) {
        return 1;
    }
    return 0;
}

void fn_1_D78(CAMLIB_CAMVIEW *a, CAMLIB_CAMVIEW *b, CAMLIB_CAMVIEW *out, float t)
{
    fn_1_5D88(&a->pos, &b->pos, t, &out->pos);
    out->rot.x = fn_1_58B4(a->rot.x, b->rot.x, t);
    out->rot.y = fn_1_58B4(a->rot.y, b->rot.y, t);
    out->rot.z = fn_1_58B4(a->rot.z, b->rot.z, t);
    out->zoom = a->zoom + t * (b->zoom - a->zoom);
}

float lbl_1_data_114[3] = { 0.3f, -1.0f, -0.3f };

void fn_1_E38(OMOBJ *obj, u32 camBit, s32 camNo)
{
    HuVecF pos;
    HuVecF tmp;
    s32 scissor[3];
    float ofs;
    float limit;
    CAMLIB_CAM *cam;
    CAMLIB_CAMVIEW *view;
    CAMLIB_CAMWORK *work;
    CAMLIB_CAMVIEW *view2;
    work = obj->data;
    cam = &work->cam[camNo];
    view = &cam->view;
    view2 = &cam->view2;
    switch (cam->mode) {
        case 0:
            cam->mode++;
            cam->time = 0;
            fn_1_2F7C((HuVecF *)lbl_1_data_114);
        case 1:
            fn_1_3540(camBit);
            cam->mode++;
            cam->time = 0;
            if (camBit == 1) {
                fn_1_2940(camBit, &work->lightDir, &view->pos, 20.0f, 800.0f);
                Hu3DShadowMultiTPLvlSet(0.5f, camBit);
                Hu3DShadowMultiColSet(0, 0, 0, camBit);
            }
        case 2:
            if (!fn_1_11F4(8)) {
                break;
            }
            cam->mode++;
            cam->time = 0;
            cam->speed = 0.02f;
            if (camBit == 1) {
                Hu3DShadowMultiCreate(20.0f, 1.0f, 2.0f, 0);
            }
        case 3:
            if (fn_1_11F4(10)) {
                cam->mode++;
                cam->time = 0;
                if (camBit == 1) {
                    fn_1_2940(camBit, &work->lightDir, &view->pos, 20.0f, 800.0f);
                    Hu3DShadowMultiTPLvlSet(0.5f, camBit);
                    Hu3DShadowMultiColSet(0, 0, 0, camBit);
                }
            }
            else {
                pos = lbl_1_bss_0[camNo];
                fn_1_C928(7, 0, &tmp);
                limit = 200.0 + tmp.y;
                if (pos.y < limit) {
                    pos.y = limit;
                }
                fn_1_5D88(&view->pos, &pos, cam->speed, &view->pos);
                cam->speed += 0.05 * (0.2 - cam->speed);
            }
            break;
    }
    if (camBit == 1) {
        ofs = (640.0 - lbl_1_bss_30) / 3.0;
        if (ofs < 0.0f) {
            ofs = 0.0f;
        }
        scissor[0] = lbl_1_bss_30;
        scissor[1] = (float)scissor[0] + ofs;
        scissor[2] = (float)scissor[1] + ofs;
        fn_1_10DAC(scissor, 3);
    }
}

s32 fn_1_11F4(s32 no)
{
    return lbl_1_bss_3C[no];
}

void fn_1_120C(s32 no)
{
    lbl_1_bss_3C[no] = 1;
}

void fn_1_1228(s32 no)
{
    lbl_1_bss_3C[no] = 0;
}

s32 lbl_1_data_120[4] = { 1, 2, 4, 8 };

s32 fn_1_1244(s32 no)
{
    return lbl_1_data_120[no & 3];
}

s32 lbl_1_data_130[4] = { 1, 2, 4, 8 };

s32 fn_1_1260(s32 no)
{
    return lbl_1_data_130[no & 3];
}

static inline s32 fn_1_127C_inline(s32 camNo, HuVecF *pos)
{
    HuVecF out;
    Hu3D3Dto2D(pos, camNo, &out);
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

s32 fn_1_127C(s32 camNo, HuVecF *pos)
{
    HuVecF out;
    Hu3D3Dto2D(pos, camNo, &out);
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

static const HuVecF lbl_1_rodata_80[4] = { { -1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f }, { -1.0f, -1.0f, -1.0f }, { 1.0f, -1.0f, -1.0f } };

static inline s32 fn_1_1338_inline(s32 camNo, HuVecF *pos, float sx, float sy, float sz)
{
    HuVecF p;
    const HuVecF *ofs;
    s32 i;
    CAMLIB_CAM *cam;
    s32 num;
    cam = fn_1_2B58(camNo);
    ofs = lbl_1_rodata_80;
    num = 4;
    if (cam != NULL) {
        for (i = 0; i < num; i++, ofs++) {
            p.x = pos->x + ofs->x * sx;
            p.y = pos->y + ofs->y * sy;
            p.z = pos->z + ofs->z * sz;
            if (fn_1_127C_inline(camNo, &p)) {
                return 1;
            }
        }
    }
    return 0;
}

s32 fn_1_1338(s32 camNo, HuVecF *pos, float sx, float sy, float sz)
{
    HuVecF p;
    const HuVecF *ofs;
    s32 i;
    CAMLIB_CAM *cam;
    s32 num;
    cam = fn_1_2B58(camNo);
    ofs = lbl_1_rodata_80;
    num = 4;
    if (cam != NULL) {
        for (i = 0; i < num; i++, ofs++) {
            p.x = pos->x + ofs->x * sx;
            p.y = pos->y + ofs->y * sy;
            p.z = pos->z + ofs->z * sz;
            if (fn_1_127C_inline(camNo, &p)) {
                return 1;
            }
        }
    }
    return 0;
}

u32 fn_1_14A4(u32 camBit, HuVecF *pos, HuVecF *ofs, float sx, float sy, float sz)
{
    HuVecF p;
    s32 i;
    u32 bit = 1;
    if (lbl_1_bss_3C[0]) {
        camBit &= fn_1_2B30();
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
            if (!fn_1_1338_inline(bit, &p, sx, sy, sz)) {
                camBit &= ~bit;
            }
        }
    }
    return camBit;
}

void fn_1_16A8(s32 no, HuVecF *pos)
{
    lbl_1_bss_0[no] = *pos;
}

void fn_1_16D4(s32 no, HuVecF *pos)
{
    *pos = lbl_1_bss_0[no];
}

s32 fn_1_1700(s32 no)
{
    return 0;
}

s32 fn_1_1708(s32 no)
{
    return lbl_1_bss_8C[no];
}

void fn_1_1720(u32 no, s32 a, s32 b)
{
    no &= 3;
    lbl_1_bss_7C[no] = a;
    lbl_1_bss_6C[no] = b;
}

void fn_1_1750(u32 no)
{
    no &= 3;
    lbl_1_bss_9C[no] = 1;
}

s32 fn_1_1770(void)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        if (!lbl_1_bss_9C[i]) {
            return 0;
        }
    }
    return 1;
}
