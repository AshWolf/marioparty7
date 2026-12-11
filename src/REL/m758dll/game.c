#include "REL/nomath.h"
#include "REL/m758dll.h"

extern M758_CAMPOS lbl_1_data_28[1];

void fn_1_1728(void);
void fn_1_1900(void);
void fn_1_1934(s32 no);
void fn_1_1CC8(void);
void fn_1_24DC(void);
void fn_1_2B1C(void);
void fn_1_3D30(void);
void fn_1_7490(void);
s32 fn_1_74FC(HU3D_MODELID *mdlP);
void fn_1_7C80(void);

static const GXColor lbl_1_rodata_60 = { 255, 255, 255, 0 };
static const float lbl_1_rodata_64[3] = { 0.8f, 0.8f, 0.8f };

void fn_1_3D8(void)
{
    fn_1_1728();
    fn_1_1900();
    fn_1_7490();
    fn_1_1CC8();
    fn_1_2B1C();
    MgActorExec();
    lbl_1_bss_4D8 = 0;
    lbl_1_bss_4D4 = 0;
    lbl_1_bss_4CC = 0;
    lbl_1_bss_4C8 = 0;
    lbl_1_bss_4D0 = 0;
    lbl_1_bss_C = -1;
}

BOOL fn_1_46C(void)
{
    s32 i;
    BOOL ret = FALSE;

    for (i = 0; i < 2; i++) {
        MgPlayerAttrReset(lbl_1_bss_1408[i].player, 1);
    }
    fn_1_24DC();
    fn_1_3D30();
    MgActorExec();
    lbl_1_bss_4D0++;
    return ret;
}

BOOL fn_1_4F8(void)
{
    s32 i;
    s32 k;
    s32 j;
    s32 count;
    BOOL ret;
    BOOL chk;

    ret = FALSE;
    lbl_1_bss_4D4++;
    for (i = 0; i < 2; i++) {
        MgPlayerAttrSet(lbl_1_bss_1408[i].player, 1);
        if (lbl_1_bss_4D4 == 140) {
            CharMotionShiftSet(lbl_1_bss_1408[i].charNo, lbl_1_bss_1408[i].motId[5], 0.0f, 8.0f, 0);
        }
        if (lbl_1_bss_4D4 > 140 && Hu3DMotionEndCheck(lbl_1_bss_1408[i].mdlId) && lbl_1_bss_1408[i].motF == 0) {
            CharMotionShiftSet(lbl_1_bss_1408[i].charNo, lbl_1_bss_1408[i].motId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            lbl_1_bss_1408[i].motF = 1;
        }
    }
    if (lbl_1_bss_4D4 == 100) {
        for (k = 0; k < 4; k++) {
            for (j = 0; j < 4; j++) {
                Hu3DModelAttrReset(lbl_1_bss_10[k][j], HU3D_MOTATTR_PAUSE);
                Hu3DMotionTimeSet(lbl_1_bss_10[k][j], 0.0f);
            }
        }
        HuAudFXPlay(0x6AB);
    }
    if (lbl_1_bss_4D4 >= 120) {
        count = 0;
        for (i = 0; i < lbl_1_bss_4F4; i++) {
            chk = MgActorVecChaseAlways(lbl_1_bss_4F8[i].actor, &lbl_1_bss_4F8[i].target, 6.6666665f, 10.0f);
            if (chk) {
                if (lbl_1_bss_4F8[i].moveF == 0) {
                    Hu3DMotionShiftSet(lbl_1_bss_4F8[i].mdlId, lbl_1_bss_4F8[i].motId[0], frandmod(17), 8.0f, HU3D_MOTATTR_LOOP);
                    lbl_1_bss_4F8[i].moveF = 1;
                    lbl_1_bss_4F8[i].rotSpeed = frandmod(2) ? 1 : -1;
                    if (lbl_1_bss_4F8[i].actor->pos.x >= 540.0f || lbl_1_bss_4F8[i].actor->pos.x <= -540.0f || lbl_1_bss_4F8[i].actor->pos.z >= 540.0f
                        || lbl_1_bss_4F8[i].actor->pos.z <= -540.0f) {
                        lbl_1_bss_4F8[i].rotSpeed = 0.0f;
                    }
                }
                else {
                    lbl_1_bss_4F8[i].rotY += lbl_1_bss_4F8[i].rotSpeed;
                    lbl_1_bss_4F8[i].actor->rotY = lbl_1_bss_4F8[i].rotY;
                }
                count++;
                lbl_1_bss_30[lbl_1_bss_4F8[i].cellNo].unk0 = 0;
            }
        }
        if (count == lbl_1_bss_4F4) {
            lbl_1_bss_4D4 = 0;
            ret = TRUE;
        }
    }
    MgActorExec();
    return ret;
}

void fn_1_A34(void)
{
    s32 i;

    if (lbl_1_bss_4D4 <= 118) {
        for (i = 0; i < lbl_1_bss_4F4; i++) {
            lbl_1_bss_4F8[i].rotY += lbl_1_bss_4F8[i].rotSpeed;
            lbl_1_bss_4F8[i].actor->rotY = lbl_1_bss_4F8[i].rotY;
            if (lbl_1_bss_4D4 == 118) {
                lbl_1_bss_4F8[i].rotSpeed = 1.0f;
                lbl_1_bss_4F8[i].unk50 = 5;
            }
        }
    }
    if (++lbl_1_bss_4D4 >= 119) {
        for (i = 0; i < 2; i++) {
            MgPlayerAttrReset(lbl_1_bss_1408[i].player, 1);
        }
        Hu3DModelPosSet(lbl_1_bss_4E0, 0.0f, 0.0f, 0.0f);
    }
    MgActorExec();
    if (lbl_1_bss_C == -1) {
        lbl_1_bss_C = HuAudBGMPlay(0x3A);
    }
}

void fn_1_BE8(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        MgPlayerAttrSet(lbl_1_bss_1408[i].player, 1);
        MgPlayerAttrSet(lbl_1_bss_1408[i].player, 2);
        lbl_1_bss_1398[i].unk4 = 0;
        lbl_1_bss_1408[i].motF = 0;
    }
    if (lbl_1_bss_4C8 == 0) {
        Hu3DModelPosSet(lbl_1_bss_4E0, 0.0f, 150.0f, 0.0f);
        Hu3DModelPosSet(lbl_1_bss_4DC, 0.0f, -500.0f, 0.0f);
    }
    lbl_1_bss_4C8 = 1;
    lbl_1_bss_4C4 = 0;
    lbl_1_bss_4B8 = 0.0f;
    lbl_1_bss_4D8 = 0;
    lbl_1_bss_4D4 = 0;
    if (lbl_1_bss_C != -1) {
        HuAudSStreamFadeOut(lbl_1_bss_C, 1000);
        lbl_1_bss_C = -1;
    }
    fn_1_24DC();
    fn_1_3D30();
    MgActorExec();
}

void fn_1_16D0(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        Hu3DModelAttrReset(lbl_1_bss_1408[i].mdlId, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_1724(void) { }

void fn_1_1728(void)
{
    HuVecF *posP;
    HuVecF *dirP;

    Hu3DAmbColorSet(lbl_1_rodata_64[0], lbl_1_rodata_64[1], lbl_1_rodata_64[2]);
    {
        HuVecF pos = { 0.0f, 3000.0f, 0.1f };
        posP = &pos;
        lbl_1_bss_1510 = *posP;
    }
    {
        HuVecF dir = { 0.0f, -1.0f, -0.1f };
        dirP = &dir;
        lbl_1_bss_1504 = *dirP;
    }
    lbl_1_bss_1500.r = lbl_1_rodata_60.r;
    lbl_1_bss_1500.g = lbl_1_rodata_60.g;
    lbl_1_bss_1500.b = lbl_1_rodata_60.b;
    lbl_1_bss_1500.a = 255;
    lbl_1_bss_151C[0] = Hu3DGLightCreateV(&lbl_1_bss_1510, &lbl_1_bss_1504, &lbl_1_bss_1500);
    lbl_1_bss_14F4[0] = lbl_1_bss_1500.r;
    lbl_1_bss_14F4[1] = lbl_1_bss_1500.g;
    lbl_1_bss_14F4[2] = lbl_1_bss_1500.b;
    Hu3DGLightStaticSet(lbl_1_bss_151C[0], TRUE);
    Hu3DGLightInfinitytSet(lbl_1_bss_151C[0]);
}

void fn_1_18FC(void) { }

void fn_1_1900(void)
{
    fn_1_1934(0);
    omCameraViewSet(&lbl_1_bss_14D8);
}

void fn_1_1930(void) { }

void fn_1_1934(s32 no)
{
    HuVecF eye;
    HuVecF target;
    HuVecF d;
    HuVecF rot;
    float zoom;

    eye = lbl_1_data_28[no].eye;
    target = lbl_1_data_28[no].target;
    d.x = eye.x - target.x;
    d.y = eye.y - target.y;
    d.z = eye.z - target.z;
    rot.x = 180.0 * (atan2(-d.y, sqrtf(d.x * d.x + d.z * d.z)) / M_PI);
    rot.y = 180.0 * (atan2(d.x, d.z) / M_PI);
    rot.z = 0.0f;
    zoom = sqrtf(d.z * d.z + (d.x * d.x + d.y * d.y));
    lbl_1_bss_14D8.center = target;
    lbl_1_bss_14D8.rot = rot;
    lbl_1_bss_14D8.zoom = zoom;
}

void fn_1_7490(void)
{
    s32 num = 0;
    HU3D_MODELID mdl[16];

    num += fn_1_74FC(&mdl[num]);
    MgActorColMapInit(mdl, num, num + 30);
}

void fn_1_74DC(void)
{
    fn_1_7C80();
}

s32 fn_1_74FC(HU3D_MODELID *mdlP)
{
    s32 i;
    HU3D_MODELID mdlId;
    s32 j;
    s32 num = 0;
    HU3D_MODELID hookMdlId;
    float speed;
    HuVecF posTbl[4][4] = {
        { { -555.0f, 0.0f, -730.0f }, { -185.0f, 0.0f, -730.0f }, { 185.0f, 0.0f, -730.0f }, { 555.0f, 0.0f, -730.0f } },
        { { -740.0f, 0.0f, 645.0f }, { -740.0f, 0.0f, 255.0f }, { -740.0f, 0.0f, -155.0f }, { -740.0f, 0.0f, -545.0f } },
        { { 555.0f, 0.0f, 830.0f }, { 185.0f, 0.0f, 830.0f }, { -185.0f, 0.0f, 830.0f }, { -555.0f, 0.0f, 830.0f } },
        { { 740.0f, 0.0f, -545.0f }, { 740.0f, 0.0f, -155.0f }, { 740.0f, 0.0f, 255.0f }, { 740.0f, 0.0f, 645.0f } },
    };

    for (i = 0; i < 4; i++) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(i + 0x880000, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(mdlId, 1);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelLayerSet(mdlId, 4);
        if (i == 1) {
            Hu3DModelShadowMapSet(mdlId);
        }
        if (i >= 2) {
            Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (j == 0) {
                lbl_1_bss_10[i][j] = Hu3DModelCreate(HuDataSelHeapReadNum(0x880005, HU_MEMNUM_OVL, HEAP_MODEL));
            }
            else if (j == 1) {
                lbl_1_bss_10[i][j] = Hu3DModelCreate(HuDataSelHeapReadNum(0x880004, HU_MEMNUM_OVL, HEAP_MODEL));
                if (i == 1 || i == 3) {
                    Hu3DModelScaleSet(lbl_1_bss_10[i][j], 1.1081f, 1.0f, 1.0f);
                }
            }
            else if (j == 2) {
                lbl_1_bss_10[i][j] = Hu3DModelCreate(HuDataSelHeapReadNum(0x880004, HU_MEMNUM_OVL, HEAP_MODEL));
                if (i == 1 || i == 3) {
                    Hu3DModelScaleSet(lbl_1_bss_10[i][j], 1.1081f, 1.0f, 1.0f);
                }
            }
            else if (j == 3) {
                lbl_1_bss_10[i][j] = Hu3DModelCreate(HuDataSelHeapReadNum(0x880006, HU_MEMNUM_OVL, HEAP_MODEL));
            }
            Hu3DModelPosSetV(lbl_1_bss_10[i][j], &posTbl[i][j]);
            Hu3DModelRotSet(lbl_1_bss_10[i][j], 0.0f, 90.0f * i, 0.0f);
            Hu3DModelCameraSet(lbl_1_bss_10[i][j], 1);
            Hu3DModelLayerSet(lbl_1_bss_10[i][j], 3);
            Hu3DModelAttrSet(lbl_1_bss_10[i][j], HU3D_MOTATTR_PAUSE);
        }
    }
    for (i = 0; i < 3; i++) {
        if (i < 2) {
            mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(i + 0x880007, HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
            if (i != 0) {
                lbl_1_bss_4DC = mdlId;
            }
        }
        else {
            mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x880009, HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelPosSet(mdlId, 0.0f, 150.0f, 0.0f);
            lbl_1_bss_4E0 = mdlId;
        }
        Hu3DModelCameraSet(mdlId, 1);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        *mdlP = mdlId;
        mdlP++;
        num++;
    }
    for (i = 0; i < 2; i++) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x88000A, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(mdlId, 1);
        if (i == 0) {
            Hu3DModelPosSet(mdlId, -733.379f, 0.0f, -663.62f);
        }
        else {
            Hu3DModelPosSet(mdlId, -636.62f, 0.0f, -733.379f);
        }
        Hu3DMotionTimeSet(mdlId, frandmod(180));
        speed = 1.0f + frandmod(2);
        Hu3DMotionSpeedSet(mdlId, speed);
        Hu3DModelRotSet(mdlId, 0.0f, 45.0f, 0.0f);
        Hu3DModelLayerSet(mdlId, 4);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        hookMdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x88000B, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelHookSet(mdlId, "itemhook", hookMdlId);
        Hu3DMotionSpeedSet(hookMdlId, speed);
        Hu3DModelAttrSet(hookMdlId, HU3D_MOTATTR_LOOP);
    }
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x88000D, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(mdlId, 1);
    Hu3DModelPosSet(mdlId, 700.0f, 300.0f, -680.0f);
    Hu3DModelScaleSet(mdlId, 1.5f, 1.5f, 1.5f);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x88000C, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(mdlId, 1);
    Hu3DModelPosSet(mdlId, 730.0f, 300.0f, -540.0f);
    Hu3DModelScaleSet(mdlId, 1.3f, 1.3f, 1.3f);
    return num;
}
