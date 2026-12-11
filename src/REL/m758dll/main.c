#include "REL/m758dll.h"
#include "math.h"

s16 lbl_1_bss_151C[4];
HuVecF lbl_1_bss_1510;
HuVecF lbl_1_bss_1504;
GXColor lbl_1_bss_1500;
s32 lbl_1_bss_14F4[3];
OM_CAMERA_VIEW lbl_1_bss_14D8;
M758_PLAYER lbl_1_bss_1408[2];
s32 lbl_1_bss_1400[2];
M758_COM lbl_1_bss_1398[2];
M758_FISH lbl_1_bss_4F8[26];
s32 lbl_1_bss_4F4;
s32 lbl_1_bss_4F0;
s32 lbl_1_bss_4EC;
s32 lbl_1_bss_4E8;
s32 lbl_1_bss_4E4;
s16 lbl_1_bss_4E0;
s16 lbl_1_bss_4DE;
s16 lbl_1_bss_4DC;
s32 lbl_1_bss_4D8;
s32 lbl_1_bss_4D4;
s32 lbl_1_bss_4D0;
s32 lbl_1_bss_4CC;
s32 lbl_1_bss_4C8;
s32 lbl_1_bss_4C4;
float lbl_1_bss_4BC[2];
float lbl_1_bss_4B8;
HUSPR_GROUPID lbl_1_bss_4B4[2];
MGSCORE *lbl_1_bss_4AC[2];
s16 lbl_1_bss_4A8;
M758_CELL lbl_1_bss_30[26];
s16 lbl_1_bss_10[4][4];
s32 lbl_1_bss_C;
s32 lbl_1_bss_8;
OMOBJMAN *lbl_1_bss_4;
s32 lbl_1_bss_0;

void fn_1_D8(s16 mode, s16 frameNo);
void fn_1_27C(s16 mode, s16 frameNo);
void fn_1_2B0(s16 mode, s16 frameNo);
void fn_1_2D0(s16 mode, s16 frameNo);
void fn_1_30C(s16 mode, s16 frameNo);
void fn_1_32C(s16 mode, s16 frameNo);
void fn_1_360(s16 mode, s16 frameNo);
void fn_1_380(s16 mode, s16 frameNo);
void fn_1_3A0(s16 mode, s16 frameNo);

MGSEQ_PARAM lbl_1_data_0 = { 15, 0, fn_1_D8, fn_1_27C, fn_1_2B0, fn_1_2D0, fn_1_30C, fn_1_32C, fn_1_360, fn_1_380, fn_1_3A0 };

void ObjectSetup(void)
{
    lbl_1_bss_4 = MgActorObjectSetup();
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_D8(s16 mode, s16 frameNo)
{
    HuVecF pos = { 0.0f, 5000.0f, 1.0f };
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HuVecF target = { 0.0f, 0.0f, 0.0f };

    Hu3DCameraCreate(1);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(1, 20.0f, 20.0f, 30000.0f, 1.2f);
    omAddObjEx(lbl_1_bss_4, 0x7FDA, 0, 0, -1, omOutView);
    Hu3DShadowCreate(30.0f, 20.0f, 10000.0f);
    Hu3DShadowColSet(0, 0, 0);
    Hu3DShadowTPLvlSet(0.4f);
    Hu3DShadowPosSet(&pos, &up, &target);
    fn_1_3D8();
    lbl_1_bss_0 = 0;
    MgSeqModeNext();
}

void fn_1_27C(s16 mode, s16 frameNo)
{
    if (fn_1_4F8()) {
        MgSeqModeNext();
    }
    else {
        MgSeqModeChangeOff();
    }
}

void fn_1_2B0(s16 mode, s16 frameNo)
{
    fn_1_A34();
}

void fn_1_2D0(s16 mode, s16 frameNo)
{
    if (fn_1_46C()) {
        lbl_1_bss_0 = 0;
        MgSeqModeNext();
    }
}

void fn_1_30C(s16 mode, s16 frameNo)
{
    fn_1_BE8();
}

void fn_1_32C(s16 mode, s16 frameNo)
{
    if (fn_1_DA0()) {
        MgSeqModeNext();
    }
    else {
        MgSeqModeChangeOff();
    }
}

void fn_1_360(s16 mode, s16 frameNo)
{
    fn_1_16D0();
}

void fn_1_380(s16 mode, s16 frameNo)
{
    fn_1_1724();
}

void fn_1_3A0(s16 mode, s16 frameNo)
{
    HuAudAllStop();
    Hu3DParManAllKill();
    Hu3DModelAllKill();
    Hu3DLightAllKill();
    omOvlReturnEx(1, 1);
}
