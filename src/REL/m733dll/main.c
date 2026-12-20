#include "REL/m733dll.h"

/* ---- globals (definitions in target order are at the end of the draft) ---- */
extern s32 lbl_1_bss_8;
extern s32 lbl_1_bss_C;
extern s32 lbl_1_bss_50;
extern s16 lbl_1_bss_84;
extern HuVecF lbl_1_bss_144[3];
extern u32 lbl_1_bss_3D8;
extern s32 lbl_1_bss_478;
extern s32 lbl_1_bss_54C[3][8];
extern s32 lbl_1_bss_5AC[3][8];
extern s32 lbl_1_bss_6AC[4];
extern s32 lbl_1_bss_6BC;
extern s16 lbl_1_bss_6D4[4];
extern s16 lbl_1_bss_6E2;
extern s16 lbl_1_bss_6E4[3];
extern s16 lbl_1_bss_6EA[3];
extern s16 lbl_1_bss_6F0[6];
extern M733_PLAYERMOT lbl_1_bss_708[4];
extern s16 lbl_1_bss_75C[3];
extern s16 lbl_1_bss_762[4];
extern s16 lbl_1_bss_77C;
extern MGACTOR *lbl_1_bss_788[3];
extern OMOBJ *lbl_1_bss_7A0;
extern OMOBJMAN *lbl_1_bss_7A4;
extern MGTIMER *lbl_1_bss_7A8;
extern s32 lbl_1_data_5C;
extern s32 lbl_1_data_188;
extern s32 lbl_1_data_198[6][3];
extern s32 lbl_1_data_1E0[3];
extern char *lbl_1_data_250[2];
extern char *lbl_1_data_4B8[34];
extern MGSEQ_PARAM lbl_1_data_550;
extern s32 lbl_1_bss_34;
extern s32 lbl_1_bss_4;
extern s32 lbl_1_bss_10;
extern s32 lbl_1_bss_14;
extern s32 lbl_1_bss_18;
extern s32 lbl_1_bss_1C;
extern s32 lbl_1_bss_24;
extern s32 lbl_1_bss_28;
extern s32 lbl_1_bss_2C;
extern float lbl_1_bss_40;
extern float lbl_1_bss_44;
extern s32 lbl_1_bss_4C;
extern s32 lbl_1_bss_54;
extern s32 lbl_1_bss_58;
extern float lbl_1_bss_64[4];
extern s32 lbl_1_bss_74[4];
extern HuVecF lbl_1_bss_46C;
extern s32 lbl_1_bss_48C[3];
extern s32 lbl_1_bss_498[4];
extern s32 lbl_1_bss_4A8[4];
extern float lbl_1_bss_4BC[3];
extern float lbl_1_bss_4C8[3];
extern s32 lbl_1_bss_60C[4];
extern s32 lbl_1_bss_61C;
extern s32 lbl_1_bss_620;
extern s32 lbl_1_bss_624[4];
extern s32 lbl_1_bss_634[3];
extern s32 lbl_1_bss_640[4];
extern s32 lbl_1_bss_650;
extern s32 lbl_1_bss_654[4];
extern s32 lbl_1_bss_664;
extern s32 lbl_1_bss_668[4];
extern s32 lbl_1_data_60;
extern s32 lbl_1_data_70[7];
extern s32 lbl_1_data_8C[3];
extern s32 lbl_1_data_98[3];
extern s32 lbl_1_data_A4[3];
extern s32 lbl_1_data_B0[3];
extern s32 lbl_1_data_BC[3];
extern s32 lbl_1_data_C8[3];
extern s32 lbl_1_data_D4[3];
extern s32 lbl_1_data_E0[3];
extern s32 lbl_1_data_EC[3];
extern s32 lbl_1_data_F8[3];
extern s32 lbl_1_data_540[4];
extern Mtx lbl_1_bss_318[4];
extern s16 lbl_1_bss_3E2[3];
extern HuVecF lbl_1_bss_424[3];
extern s32 lbl_1_bss_47C[4];
extern s32 lbl_1_bss_68C[4];
extern s32 lbl_1_bss_69C[4];
extern s16 lbl_1_bss_6CC[4];
extern s16 lbl_1_bss_6DC;
extern s16 lbl_1_bss_6DE;
extern s16 lbl_1_bss_6E0;
extern s16 lbl_1_bss_6FC;
extern s16 lbl_1_bss_6FE;
extern s16 lbl_1_bss_702[3];
extern s16 lbl_1_bss_738;
extern s16 lbl_1_bss_73A[4];
extern s16 lbl_1_bss_742;
extern s16 lbl_1_bss_744;
extern s16 lbl_1_bss_746;
extern s16 lbl_1_bss_748;
extern s16 lbl_1_bss_76A[6];
extern s16 lbl_1_bss_776[3];
extern s16 lbl_1_bss_77E;
extern s16 lbl_1_bss_780;
extern float lbl_1_data_14C[4];
extern float lbl_1_data_15C[4];
extern float lbl_1_data_16C[4];
extern char *lbl_1_data_21C[4];
extern unsigned int lbl_1_data_5B0[7];
extern char lbl_1_data_578[];

void ObjectSetup(void)
{
    s16 i;

    OSReport(lbl_1_data_578);
    lbl_1_bss_7A8 = MgTimerCreate(0);
    MgTimerParamSet(lbl_1_bss_7A8, 1800, 0, 0);
    MgTimerPosSet(lbl_1_bss_7A8, 524.0f, 61.0f);
    lbl_1_bss_7A4 = MgActorObjectSetup();
    CRot.x = -65.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = -200.0f;
    Center.z = 0.0f;
    CZoom = 3015.0f;
    Hu3DCameraCreate(1);
    {
        s32 motFile[3] = { 0x6F0016, 0x6F001D, 0x6F001E };

        for (i = 0; i < 3; i++) {
            lbl_1_bss_6EA[i] = Hu3DMotionCreate(HuDataSelHeapReadNum(motFile[i], HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_6E4[i] = Hu3DModelCameraCreate(lbl_1_bss_6EA[i], 1);
            Hu3DCameraMotionOff(lbl_1_bss_6E4[i]);
        }
    }
    {
        HuVecF pos;
        HuVecF up;
        HuVecF target;

        pos.x = 0.0f;
        pos.y = 11600.0f;
        pos.z = 0.0f;
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        target.x = 0.0f;
        target.y = 0.0f;
        target.z = -0.1f;
        Hu3DShadowCreate(8.5f, 1000.0f, 30000.0f);
        Hu3DShadowTPLvlSet(0.5f);
        Hu3DShadowPosSet(&pos, &up, &target);
        Hu3DShadowSizeSet(232);
    }
    omAddObjEx(lbl_1_bss_7A4, 0x7FDA, 0, 0, -1, fn_1_7458);
    MgSeqCreate(&lbl_1_data_550);
}

void fn_1_3C4(s16 mode, s16 frameNo)
{
    MgSeqModeNext();
}

/* Creates the players, the stage models and their collision. */
void fn_1_3E4(void)
{
    s32 slot = 1;
    s32 found = 0;
    float startPos[3][3] = { { 363.60785f, 198.70285f, -157.86974f }, { -396.52777f, 70.56192f, -61.23855f },
        { -0.002712f, 66.34689f, -422.54993f } };
    s32 mdlList[13];
    MGACTOR_PARAM unusedParam1;
    MGACTOR_PARAM unusedParam2;
    MGACTOR_PARAM param;
    s32 dataNum[6] = { 0x6F0011, 0x6F0012, 0x6F0013, 0x6F0014, 0x6F0014, 0x6F0014 };
    s16 charNo[3];
    char *hookName[2] = { "mg733h-hoping-null3", "mg733h-hoping-null1" };
    char *efName = "mg733-gomi-ef";
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 padNo;

    unusedParam1.height = 150.0f;
    unusedParam1.radius = 40.0f;
    unusedParam1.param = 0;
    unusedParam1.type = 0;
    unusedParam1.attr = 0;
    unusedParam1.correctHookParam = 0;
    unusedParam1.narrowHook = fn_1_ADFC;
    unusedParam1.correctHook = NULL;
    unusedParam2.height = 500.0f;
    unusedParam2.radius = 150.0f;
    unusedParam2.param = 5;
    unusedParam2.type = 5;
    unusedParam2.attr = 0;
    unusedParam2.correctHookParam = 0;
    unusedParam2.narrowHook = NULL;
    unusedParam2.correctHook = NULL;
    param.height = 500.0f;
    param.radius = 40.0f;
    param.param = 0;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = fn_1_ADFC;
    param.correctHook = NULL;
    for (i = 0; i < 4; i++) {
        if (!found) {
            if (GwPlayerConf[i].grpNo == 0) {
                padNo = GwPlayerConf[i].padNo;
                lbl_1_bss_6CC[i] = padNo;
                lbl_1_bss_6D4[0] = GwPlayerConf[i].charNo;
                lbl_1_bss_6AC[i] = 0;
                lbl_1_bss_69C[i] = i;
                found = 1;
                lbl_1_bss_47C[0] = i;
            }
            else {
                padNo = GwPlayerConf[i].padNo;
                lbl_1_bss_6CC[i] = padNo;
                lbl_1_bss_6D4[slot] = GwPlayerConf[i].charNo;
                lbl_1_bss_6AC[i] = GwPlayerConf[i].padNo;
                lbl_1_bss_69C[i] = i;
                lbl_1_bss_47C[slot] = i;
                slot++;
            }
        }
        else {
            padNo = GwPlayerConf[i].padNo;
            lbl_1_bss_6CC[i] = padNo;
            lbl_1_bss_6D4[slot] = GwPlayerConf[i].charNo;
            lbl_1_bss_6AC[i] = GwPlayerConf[i].padNo;
            lbl_1_bss_69C[i] = i;
            lbl_1_bss_47C[slot] = i;
            slot++;
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_6AC[i] == 0) {
            lbl_1_bss_68C[0] = i;
        }
        else if (lbl_1_bss_6AC[i] == 1) {
            lbl_1_bss_68C[1] = i;
        }
        else if (lbl_1_bss_6AC[i] == 2) {
            lbl_1_bss_68C[2] = i;
        }
        else if (lbl_1_bss_6AC[i] == 3) {
            lbl_1_bss_68C[3] = i;
        }
    }
    lbl_1_bss_77C = CharModelMotListCreate(lbl_1_bss_6D4[0], 16, lbl_1_data_5B0, lbl_1_bss_708[0].motId);
    CharMotionSet(lbl_1_bss_6D4[0], lbl_1_bss_708[0].motId[1]);
    Hu3DMotionTimeSet(lbl_1_bss_77C, 10.0f);
    Hu3DModelAttrSet(lbl_1_bss_77C, 0x40000002);
    Hu3DModelShadowSet(lbl_1_bss_77C);
    Hu3DModelPosSet(lbl_1_bss_77C, 0.0f, 50.0f, 0.0f);
    lbl_1_bss_780 = Hu3DModelCreate(HuDataSelHeapReadNum(0x6F0001, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_780, 4);
    Hu3DModelAttrSet(lbl_1_bss_780, 0x40000001);
    lbl_1_bss_77E = Hu3DModelCreate(HuDataSelHeapReadNum(0x6F0002, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_77E, 4);
    Hu3DModelAttrSet(lbl_1_bss_77E, 0x40000001);
    Hu3DModelShadowMapSet(lbl_1_bss_77E);
    Hu3DModelPosSet(lbl_1_bss_780, 0.0f, 50.0f, 0.0f);
    Hu3DModelPosSet(lbl_1_bss_77E, 0.0f, 50.0f, 0.0f);
    lbl_1_bss_6DC = Hu3DModelCreate(HuDataSelHeapReadNum(0x6F0017, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(lbl_1_bss_6DC, 0.0f, 50.0f, 0.0f);
    Hu3DModelAttrSet(lbl_1_bss_6DC, 0x40000002);
    for (i = 0; i < 3; i++) {
        charNo[i] = GwPlayerConf[lbl_1_bss_6AC[i + 1]].charNo;
        lbl_1_bss_776[i] = CharModelMotListCreate(lbl_1_bss_6D4[i + 1], 16, lbl_1_data_5B0, lbl_1_bss_708[i + 1].motId);
        CharMotionSet(lbl_1_bss_6D4[i + 1], lbl_1_bss_708[i + 1].motId[0]);
        Hu3DModelAttrSet(lbl_1_bss_776[i], 0x40000001);
        Hu3DModelShadowSet(lbl_1_bss_776[i]);
        if (charNo[i] == 7 || charNo[i] == 11 || charNo[i] == 9) {
            lbl_1_bss_702[i] = Hu3DModelCreate(HuDataSelHeapReadNum(0x6F000D, HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            lbl_1_bss_702[i] = Hu3DModelCreate(HuDataSelHeapReadNum(0x6F000C, HU_MEMNUM_OVL, HEAP_MODEL));
        }
        lbl_1_bss_75C[i] = Hu3DModelCreate(HuDataSelHeapReadNum(0x6F0010, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelShadowSet(lbl_1_bss_75C[i]);
    }
    lbl_1_bss_748 = Hu3DModelCreate(HuDataSelHeapReadNum(0x6F0000, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_748, 3);
    Hu3DModelAttrSet(lbl_1_bss_748, 0x40000001);
    Hu3DModelShadowMapSet(lbl_1_bss_748);
    lbl_1_bss_6FC = Hu3DModelCreate(HuDataSelHeapReadNum(0x6F0022, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_6FC, 3);
    Hu3DModelTPLvlSet(lbl_1_bss_6FC, 0.0f);
    lbl_1_bss_6E0 = Hu3DModelCreate(HuDataSelHeapReadNum(0x6F0004, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_6E0, 3);
    Hu3DModelAttrSet(lbl_1_bss_6E0, 0x40000002);
    lbl_1_bss_6E2 = Hu3DModelCreate(HuDataSelHeapReadNum(0x6F0006, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_6E2, 3);
    Hu3DModelAttrSet(lbl_1_bss_6E2, 0x40000002);
    Hu3DModelShadowMapSet(lbl_1_bss_6E2);
    lbl_1_bss_746 = Hu3DModelCreate(HuDataSelHeapReadNum(0x6F0003, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_746, 3);
    Hu3DModelAttrSet(lbl_1_bss_746, 0x40000001);
    lbl_1_bss_6FE = Hu3DModelCreate(HuDataSelHeapReadNum(0x6F0005, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_6FE, 3);
    Hu3DModelAttrSet(lbl_1_bss_6FE, 0x40000001);
    lbl_1_bss_744 = Hu3DModelCreate(HuDataSelHeapReadNum(0x6F0007, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_744, 2);
    Hu3DModelAttrSet(lbl_1_bss_744, 0x40000001);
    lbl_1_bss_742 = Hu3DModelCreate(HuDataSelHeapReadNum(0x6F0009, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_742, 2);
    Hu3DModelAttrSet(lbl_1_bss_742, 0x40000001);
    lbl_1_bss_738 = Hu3DModelCreate(HuDataSelHeapReadNum(0x6F0008, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_738, 2);
    Hu3DModelAttrSet(lbl_1_bss_738, 0x40000001);
    lbl_1_bss_762[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0x6F0018, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_762[0], 2);
    Hu3DModelAttrSet(lbl_1_bss_762[0], 0x40000001);
    lbl_1_bss_762[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0x6F0019, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_762[1], 2);
    Hu3DModelAttrSet(lbl_1_bss_762[1], 0x40000001);
    lbl_1_bss_762[2] = Hu3DModelCreate(HuDataSelHeapReadNum(0x6F001A, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_762[2], 2);
    Hu3DModelAttrSet(lbl_1_bss_762[2], 0x40000001);
    lbl_1_bss_762[3] = Hu3DModelCreate(HuDataSelHeapReadNum(0x6F001B, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_762[3], 2);
    Hu3DModelAttrSet(lbl_1_bss_762[3], 0x40000001);
    lbl_1_bss_6DE = Hu3DModelCreate(HuDataSelHeapReadNum(0x6F001C, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_6DE, 2);
    Hu3DModelAttrSet(lbl_1_bss_6DE, HU3D_ATTR_DISPOFF);
    lbl_1_bss_84 = Hu3DModelCreate(HuDataSelHeapReadNum(0x6F000F, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_84, HU3D_ATTR_DISPOFF);
    Hu3DModelLightInfoSet(lbl_1_bss_744, 1);
    for (i = 0; i < 4; i++) {
        lbl_1_bss_73A[i] = Hu3DModelCreate(HuDataSelHeapReadNum(0x6F000B, HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_76A[i] = Hu3DModelCreate(HuDataSelHeapReadNum(0x6F000A, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_76A[i], 0x40000001);
    }
    for (i = 0; i < 6; i++) {
        lbl_1_bss_6F0[i] = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_6F0[i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_6F0[i], 0x40000002);
    }
    lbl_1_bss_3E2[0] = lbl_1_bss_748;
    lbl_1_bss_3E2[1] = lbl_1_bss_6FC;
    MgActorColMapInit(lbl_1_bss_3E2, 2, 40);
    lbl_1_bss_3D8 = ColMapMaskGet(1);
    ColMapMaskSet(1, 0);
    lbl_1_bss_788[0] = MgActorCreate(&param, lbl_1_bss_702[0]);
    param.param++;
    param.type++;
    lbl_1_bss_788[1] = MgActorCreate(&param, lbl_1_bss_702[1]);
    param.param++;
    param.type++;
    lbl_1_bss_788[2] = MgActorCreate(&param, lbl_1_bss_702[2]);
    param.param++;
    param.type++;
    for (i = 0; i < 3; i++) {
        MgPlayerDespawnSet(lbl_1_bss_788[i]);
    }
    lbl_1_bss_478 = frandmod(6);
    for (k = 0; k < 3; k++) {
        for (i = 0; i < 3; i++) {
            if (i == 1) {
                lbl_1_bss_424[lbl_1_data_198[lbl_1_bss_478][k]].y = startPos[k][i];
            }
            else if (i == 2) {
                lbl_1_bss_424[lbl_1_data_198[lbl_1_bss_478][k]].z = startPos[k][i];
            }
            else {
                lbl_1_bss_424[lbl_1_data_198[lbl_1_bss_478][k]].x = startPos[k][i];
            }
        }
    }
    for (i = 0; i < 3; i++) {
        if (charNo[i] == 7 || charNo[i] == 11 || charNo[i] == 9) {
            Hu3DModelHookSet(lbl_1_bss_788[i]->mdlId, hookName[1], lbl_1_bss_776[i]);
        }
        else {
            Hu3DModelHookSet(lbl_1_bss_788[i]->mdlId, hookName[0], lbl_1_bss_776[i]);
        }
        MgActorPosSet(lbl_1_bss_788[0], &lbl_1_bss_424[0]);
        MgActorPosSet(lbl_1_bss_788[1], &lbl_1_bss_424[1]);
        MgActorPosSet(lbl_1_bss_788[2], &lbl_1_bss_424[2]);
        if (lbl_1_data_198[lbl_1_bss_478][i] == 0) {
            MgActorRotYSet(lbl_1_bss_788[i], -135.0f);
        }
        else if (lbl_1_data_198[lbl_1_bss_478][i] == 1) {
            MgActorRotYSet(lbl_1_bss_788[i], 135.0f);
        }
        Hu3DModelLayerSet(lbl_1_bss_788[i]->mdlId, 5);
        Hu3DModelAttrSet(lbl_1_bss_788[i]->mdlId, 0x40000002);
        Hu3DModelShadowSet(lbl_1_bss_788[i]->mdlId);
    }
    CharEffectLayerSet(5);
    for (i = 0; i < 4; i++) {
        Hu3DModelHookSet(lbl_1_bss_73A[i], efName, lbl_1_bss_76A[i]);
        Hu3DModelLayerSet(lbl_1_bss_73A[i], 6);
        Hu3DModelAttrSet(lbl_1_bss_73A[i], 0x40000002);
        Hu3DModelRotSet(lbl_1_bss_73A[i], lbl_1_data_14C[i], lbl_1_data_15C[i], lbl_1_data_16C[i]);
        PSMTXIdentity(lbl_1_bss_318[i]);
        Hu3DModelMtxSet(lbl_1_bss_73A[i], &lbl_1_bss_318[i]);
    }
    for (i = 0; i < 3; i++) {
        if (charNo[i] == 7 || charNo[i] == 11 || charNo[i] == 9) {
            Hu3DModelHookSet(lbl_1_bss_75C[lbl_1_data_198[lbl_1_bss_478][i]], lbl_1_data_250[1], lbl_1_bss_788[i]->mdlId);
        }
        else {
            Hu3DModelHookSet(lbl_1_bss_75C[lbl_1_data_198[lbl_1_bss_478][i]], lbl_1_data_250[0], lbl_1_bss_788[i]->mdlId);
        }
        Hu3DModelAttrSet(lbl_1_bss_75C[i], 0x40000001);
        Hu3DModelHookSet(lbl_1_bss_6F0[i], lbl_1_data_21C[i], lbl_1_bss_75C[i]);
        Hu3DModelLayerSet(lbl_1_bss_6F0[i], 5);
        Hu3DModelAttrReset(lbl_1_bss_6F0[i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_6F0[i], 0x40000002);
        Hu3DModelShadowSet(lbl_1_bss_6F0[i]);
    }
    lbl_1_bss_34 = 1;
    n = 0;
    for (j = 0; j < 3; j++, n++) {
        mdlList[n] = lbl_1_bss_75C[j];
    }
    for (j = 0; j < 3; j++, n++) {
        mdlList[n] = lbl_1_bss_6F0[lbl_1_data_198[lbl_1_bss_478][j]];
    }
    for (j = 0; j < 3; j++, n++) {
        mdlList[n] = lbl_1_bss_6F0[j + 3];
    }
    for (j = 0; j < 4; j++, n++) {
        mdlList[n] = lbl_1_bss_73A[j];
    }
    fn_1_CA64(lbl_1_bss_7A4, mdlList, n, charNo);
}

/* Opening: the camera motion, then the players drop onto their start pads. */
void fn_1_1C34(s16 mode, s16 frameNo)
{
    HuVecF pos[3];
    s32 i;
    s32 j;
    s32 k;

    MgSeqModeChangeOff();
    if (frameNo == 0) {
        Hu3DCameraMotionStart(lbl_1_bss_6E4[0], 1);
        for (i = 0; i < 3; i++) {
            for (k = 0; k < 8; k++) {
                lbl_1_bss_5AC[i][k] = -1;
                lbl_1_bss_54C[i][k] = -1;
            }
            Hu3DModelAttrReset(lbl_1_bss_6F0[i], 0x40000002);
        }
        if (!lbl_1_bss_50) {
            HuAudFXPlay(0x5FA);
            HuAudFXPlay(0x601);
            lbl_1_bss_50 = 1;
            HuAudFXPlay(0x5FC);
            HuAudFXPlay(0x5FD);
            HuAudFXPlay(0x5FE);
        }
    }
    else if (frameNo == 215) {
        Hu3DModelAttrSet(lbl_1_bss_762[3], HU3D_ATTR_DISPOFF);
    }
    else if (frameNo == 350) {
        float rotY[3] = { -135.0f, 135.0f, 0.0f };

        for (i = 0; i < 3; i++) {
            if (lbl_1_bss_88.type[i].type == 7 || lbl_1_bss_88.type[i].type == 11 || lbl_1_bss_88.type[i].type == 9) {
                Hu3DModelObjPosGet(lbl_1_bss_6F0[lbl_1_data_198[lbl_1_bss_478][i]], lbl_1_data_250[1], &lbl_1_bss_144[i]);
            }
            else {
                Hu3DModelObjPosGet(lbl_1_bss_6F0[lbl_1_data_198[lbl_1_bss_478][i]], lbl_1_data_250[0], &lbl_1_bss_144[i]);
            }
            pos[i].x = lbl_1_bss_144[i].x;
            pos[i].y = lbl_1_bss_144[i].y;
            pos[i].z = lbl_1_bss_144[i].z;
        }
        for (j = 0; j < 3; j++) {
            MgPlayerSpawnSet(lbl_1_bss_788[j], &lbl_1_bss_144[j]);
            Hu3DModelHookReset(lbl_1_bss_75C[j]);
            Hu3DModelPosSetV(lbl_1_bss_788[j]->mdlId, &lbl_1_bss_144[j]);
            if (lbl_1_data_198[lbl_1_bss_478][j] == 0) {
                Hu3DModelRotSet(lbl_1_bss_788[j]->mdlId, 0.0f, rotY[0], 0.0f);
                MgActorRotYSet(lbl_1_bss_788[j], rotY[0]);
            }
            else if (lbl_1_data_198[lbl_1_bss_478][j] == 1) {
                Hu3DModelRotSet(lbl_1_bss_788[j]->mdlId, 0.0f, rotY[1], 0.0f);
                MgActorRotYSet(lbl_1_bss_788[j], rotY[1]);
            }
        }
        HuAudFXStop(0x5FC);
        HuAudFXStop(0x5FD);
        HuAudFXStop(0x5FE);
    }
    else if (frameNo > 350) {
        fn_1_84E4();
        for (i = 0; i < 3; i++) {
            if (lbl_1_bss_788[i]->colMesh == 0 || lbl_1_bss_788[i]->colMesh == 1) {
                if (!lbl_1_data_1E0[i]) {
                    HuVecF sePos = lbl_1_bss_788[i]->pos;
                    HuVecF *sePosP = &sePos;

                    fn_1_C138(0x600, sePosP);
                    lbl_1_data_1E0[i] = 1;
                }
            }
            else {
                lbl_1_data_1E0[i] = 0;
            }
        }
    }
    if (frameNo != 400) {
        if (frameNo == 480) {
            HuAudFXPlay(0x5FF);
            Hu3DModelAttrReset(lbl_1_bss_6E2, 0x40000002);
            HuAudFXStop(0x601);
        }
        else if (frameNo == 540) {
            MgSeqModeNext();
        }
    }
}

/* Countdown: the players can move, the music starts on frame 17. */
void fn_1_2234(s16 mode, s16 frameNo)
{
    fn_1_84E4();
    if (lbl_1_data_188 == -1 && frameNo == 17) {
        lbl_1_data_188 = HuAudBGMPlay(0x38);
    }
}

#define M733_STAGE_ROTSET()                                                                       \
    {                                                                                             \
        Hu3DModelRotSet(lbl_1_bss_748, lbl_1_bss_46C.x, lbl_1_bss_46C.y, lbl_1_bss_46C.z);        \
        Hu3DModelRotSet(lbl_1_bss_746, lbl_1_bss_46C.x, lbl_1_bss_46C.y, lbl_1_bss_46C.z);        \
        Hu3DModelRotSet(lbl_1_bss_6E0, lbl_1_bss_46C.x, lbl_1_bss_46C.y, lbl_1_bss_46C.z);        \
        Hu3DModelRotSet(lbl_1_bss_6E2, lbl_1_bss_46C.x, lbl_1_bss_46C.y, lbl_1_bss_46C.z);        \
        Hu3DModelRotSet(lbl_1_bss_6FE, lbl_1_bss_46C.x, lbl_1_bss_46C.y, lbl_1_bss_46C.z);        \
        Hu3DModelRotSet(lbl_1_bss_84, lbl_1_bss_46C.x, lbl_1_bss_46C.y, lbl_1_bss_46C.z);         \
    }

#define M733_ARM_MTXSET(i)                                                                        \
    {                                                                                             \
        if (0.0f != lbl_1_data_16C[i]) {                                                          \
            PSMTXRotRad(lbl_1_bss_318[i], 'Z', 0.017453292f * lbl_1_data_16C[i]);                 \
        }                                                                                         \
        else {                                                                                    \
            PSMTXIdentity(lbl_1_bss_318[i]);                                                      \
        }                                                                                         \
        Hu3DModelMtxSet(lbl_1_bss_73A[i], &lbl_1_bss_318[i]);                                     \
    }

/* Main part: the crane player turns the stage, the COM players are steered, falls are checked. */
void fn_1_228C(s16 mode, s16 frameNo)
{
    s32 unused[3] = { 0, 0, 0 };
    char *nullName[14] = { "mg733-null1", "mg733-null2", "mg733-null3", "mg733-null4", "mg733-null5", "mg733-null6",
        "mg733-null7", "mg733-null8", "mg733-null9", "mg733-null10", "mg733-null11", "mg733-null12", "mg733-null13",
        "mg733-null14" };
    HuVecF objPos;
    HuVecF nullPos;
    HuVecF pos;
    s16 trig;
    s32 i;
    s32 j;
    s32 k;
    s32 r;
    float speed;
    float diag;

    lbl_1_bss_4 = 1;
    if (frameNo == 0) {
        MgTimerModeOnSet(lbl_1_bss_7A8, 0);
        Hu3DModelAttrSet(lbl_1_bss_6E2, HU3D_ATTR_DISPOFF);
        for (i = 0; i < 3; i++) {
            Hu3DModelAttrSet(lbl_1_bss_75C[i], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_6F0[i], HU3D_ATTR_DISPOFF);
            Hu3DModelHookReset(lbl_1_bss_6F0[i]);
        }
        for (i = 0; i < 4; i++) {
            if (GwPlayerConf[lbl_1_bss_47C[i]].type != 0) {
                lbl_1_bss_668[i] = 1;
                lbl_1_bss_664 = GwPlayerConf[i].comDif;
                if (lbl_1_bss_664 == 0) {
                    lbl_1_bss_654[i] = 120;
                    lbl_1_bss_640[i] = 10;
                    lbl_1_bss_624[i] = 4;
                    lbl_1_bss_60C[i] = 75;
                    lbl_1_bss_4A8[i] = 30;
                    lbl_1_bss_498[i] = 40;
                }
                else if (lbl_1_bss_664 == 1) {
                    lbl_1_bss_654[i] = 90;
                    lbl_1_bss_640[i] = 10;
                    lbl_1_bss_624[i] = 4;
                    lbl_1_bss_60C[i] = 75;
                    lbl_1_bss_4A8[i] = 25;
                    lbl_1_bss_498[i] = 50;
                }
                else if (lbl_1_bss_664 == 2) {
                    lbl_1_bss_654[i] = 45;
                    lbl_1_bss_640[i] = 7;
                    lbl_1_bss_624[i] = 5;
                    lbl_1_bss_60C[i] = 60;
                    lbl_1_bss_4A8[i] = 20;
                    lbl_1_bss_498[i] = 60;
                }
                else if (lbl_1_bss_664 == 3) {
                    lbl_1_bss_654[i] = 30;
                    lbl_1_bss_640[i] = 3;
                    lbl_1_bss_624[i] = 6;
                    lbl_1_bss_60C[i] = 30;
                    lbl_1_bss_4A8[i] = 14;
                    lbl_1_bss_498[i] = 70;
                }
            }
            else {
                lbl_1_bss_668[i] = 0;
                lbl_1_bss_664 = GwPlayerConf[i].comDif;
                if (lbl_1_bss_664 == 0) {
                    lbl_1_bss_654[i] = 120;
                    lbl_1_bss_640[i] = 10;
                    lbl_1_bss_624[i] = 4;
                    lbl_1_bss_60C[i] = 75;
                    lbl_1_bss_4A8[i] = 30;
                    lbl_1_bss_498[i] = 40;
                }
                else if (lbl_1_bss_664 == 1) {
                    lbl_1_bss_654[i] = 90;
                    lbl_1_bss_640[i] = 10;
                    lbl_1_bss_624[i] = 4;
                    lbl_1_bss_60C[i] = 75;
                    lbl_1_bss_4A8[i] = 25;
                    lbl_1_bss_498[i] = 50;
                }
                else if (lbl_1_bss_664 == 2) {
                    lbl_1_bss_654[i] = 45;
                    lbl_1_bss_640[i] = 7;
                    lbl_1_bss_624[i] = 5;
                    lbl_1_bss_60C[i] = 60;
                    lbl_1_bss_4A8[i] = 20;
                    lbl_1_bss_498[i] = 60;
                }
                else if (lbl_1_bss_664 == 3) {
                    lbl_1_bss_654[i] = 30;
                    lbl_1_bss_640[i] = 3;
                    lbl_1_bss_624[i] = 6;
                    lbl_1_bss_60C[i] = 30;
                    lbl_1_bss_4A8[i] = 14;
                    lbl_1_bss_498[i] = 70;
                }
            }
        }
        for (i = 1; i < 4; i++) {
            lbl_1_data_540[i] = fn_1_C3EC(i);
        }
    }
    Hu3DModelRotGet(lbl_1_bss_748, &lbl_1_bss_46C);
    /* The crane player tilts the arms left with one button... */
    if (!lbl_1_bss_668[0] && !lbl_1_bss_28 && (HuPadBtn[lbl_1_bss_6CC[lbl_1_bss_47C[0]]] & 0x4000)) {
        if (lbl_1_bss_24 < 30) {
            if (!lbl_1_bss_54 && !lbl_1_bss_8) {
                HuAudFXPlay(0x5FB);
                lbl_1_bss_54 = 1;
            }
            for (i = 0; i < 4; i++) {
                lbl_1_data_16C[i] -= 3.0;
                M733_ARM_MTXSET(i);
            }
            lbl_1_bss_24++;
            lbl_1_bss_2C = 1;
        }
    }
    else if (!lbl_1_bss_668[0]) {
        if (lbl_1_bss_54 == 1) {
            HuAudFXStop(0x5FB);
            lbl_1_bss_54 = 0;
        }
        lbl_1_bss_46C.y += lbl_1_bss_40;
        for (i = 0; i < 4; i++) {
            lbl_1_data_15C[i] += lbl_1_bss_40;
        }
        if (lbl_1_bss_40 > 0.0) {
            lbl_1_bss_40 -= 0.02;
        }
        M733_STAGE_ROTSET();
        for (i = 0; i < 4; i++) {
            Hu3DModelRotSet(lbl_1_bss_73A[i], 0.0f, lbl_1_data_15C[i], 0.0f);
        }
        if (lbl_1_bss_2C == 1 && lbl_1_bss_24 > 0) {
            for (i = 0; i < 4; i++) {
                lbl_1_data_16C[i] += 3.0;
                M733_ARM_MTXSET(i);
            }
            lbl_1_bss_24--;
        }
        else {
            lbl_1_bss_2C = 0;
        }
    }
    /* ...and turns the stage with the left trigger while holding it. */
    if (!lbl_1_bss_668[0] && !lbl_1_bss_28 && 0.0 == lbl_1_bss_44 && (HuPadBtn[lbl_1_bss_6CC[lbl_1_bss_47C[0]]] & 0x4000)) {
        trig = HuPadTrigR[lbl_1_bss_6CC[lbl_1_bss_47C[0]]];
        lbl_1_bss_46C.y += lbl_1_bss_40;
        for (i = 0; i < 4; i++) {
            lbl_1_data_15C[i] += lbl_1_bss_40;
        }
        if (lbl_1_bss_24 >= 10) {
            if (HuPadTrigL[lbl_1_bss_6CC[lbl_1_bss_47C[0]]] > 100 && HuPadTrigL[lbl_1_bss_6CC[lbl_1_bss_47C[0]]] <= 149) {
                if (lbl_1_bss_40 <= 0.6f) {
                    lbl_1_bss_40 += 0.02;
                }
                else if (lbl_1_bss_40 >= 0.6f) {
                    lbl_1_bss_40 -= 0.02;
                }
            }
            else if (HuPadTrigL[lbl_1_bss_6CC[lbl_1_bss_47C[0]]] > 149) {
                if (lbl_1_bss_40 <= (double)0.675f) {
                    lbl_1_bss_40 += 0.02;
                }
            }
            if (lbl_1_bss_46C.y < 90.0f) {
                lbl_1_bss_1C++;
            }
            M733_STAGE_ROTSET();
            for (i = 0; i < 4; i++) {
                Hu3DModelAttrSet(lbl_1_bss_76A[i], 0x40000001);
                Hu3DModelRotSet(lbl_1_bss_73A[i], 0.0f, lbl_1_data_15C[i], 0.0f);
            }
        }
    }
    /* The other button tilts the arms right... */
    if (!lbl_1_bss_668[0] && !lbl_1_bss_2C && (HuPadBtn[lbl_1_bss_6CC[lbl_1_bss_47C[0]]] & 0x2000)) {
        if (lbl_1_bss_24 < 30) {
            if (!lbl_1_bss_58 && !lbl_1_bss_8) {
                HuAudFXPlay(0x5FB);
                lbl_1_bss_58 = 1;
            }
            for (i = 0; i < 4; i++) {
                lbl_1_data_16C[i] += 3.0;
                M733_ARM_MTXSET(i);
            }
            lbl_1_bss_24++;
            lbl_1_bss_28 = 1;
        }
    }
    else if (!lbl_1_bss_668[0]) {
        lbl_1_bss_46C.y += lbl_1_bss_44;
        if (lbl_1_bss_58 == 1) {
            HuAudFXStop(0x5FB);
            lbl_1_bss_58 = 0;
        }
        for (i = 0; i < 4; i++) {
            lbl_1_data_15C[i] += lbl_1_bss_44;
        }
        if (lbl_1_bss_44 < 0.0) {
            lbl_1_bss_44 += 0.02;
        }
        M733_STAGE_ROTSET();
        for (i = 0; i < 4; i++) {
            Hu3DModelRotSet(lbl_1_bss_73A[i], 0.0f, lbl_1_data_15C[i], 0.0f);
        }
        if (lbl_1_bss_28 == 1 && lbl_1_bss_24 > 0) {
            for (i = 0; i < 4; i++) {
                lbl_1_data_16C[i] -= 3.0;
                M733_ARM_MTXSET(i);
            }
            lbl_1_bss_24--;
        }
        else {
            lbl_1_bss_28 = 0;
        }
    }
    /* ...and turns the stage the other way with the right trigger. */
    if (!lbl_1_bss_668[0] && !lbl_1_bss_2C && 0.0 == lbl_1_bss_40 && (HuPadBtn[lbl_1_bss_6CC[lbl_1_bss_47C[0]]] & 0x2000)) {
        lbl_1_bss_46C.y += lbl_1_bss_44;
        for (i = 0; i < 4; i++) {
            lbl_1_data_15C[i] += lbl_1_bss_44;
        }
        if (lbl_1_bss_24 >= 10) {
            if (HuPadTrigR[lbl_1_bss_6CC[lbl_1_bss_47C[0]]] > 100 && HuPadTrigR[lbl_1_bss_6CC[lbl_1_bss_47C[0]]] <= 149) {
                if (lbl_1_bss_44 >= -0.6f) {
                    lbl_1_bss_44 -= 0.02;
                }
                else if (lbl_1_bss_44 <= -0.6f) {
                    lbl_1_bss_44 += 0.02;
                }
            }
            else if (HuPadTrigR[lbl_1_bss_6CC[lbl_1_bss_47C[0]]] > 149) {
                if (lbl_1_bss_44 >= (double)-0.675f) {
                    lbl_1_bss_44 -= 0.02;
                }
            }
            M733_STAGE_ROTSET();
            for (i = 0; i < 4; i++) {
                Hu3DModelRotSet(lbl_1_bss_73A[i], 0.0f, lbl_1_data_15C[i], 0.0f);
            }
        }
    }
    /* A COM crane player picks a direction at random... */
    if (lbl_1_bss_668[0] == 1 && !lbl_1_bss_14 && !lbl_1_bss_18) {
        r = frandmod(10);
        if (!lbl_1_bss_14 && !lbl_1_bss_18) {
            if (r >= 7) {
                lbl_1_bss_14 = 1;
            }
            else if (r < 7) {
                lbl_1_bss_18 = 1;
            }
        }
    }
    /* ...and turns the stage that way for a random time. */
    if (lbl_1_bss_668[0] == 1 && !lbl_1_bss_28 && 0.0 == lbl_1_bss_44 && lbl_1_bss_14 == 1) {
        if (!lbl_1_bss_10) {
            while (!lbl_1_bss_650) {
                lbl_1_bss_650 = frandmod(lbl_1_bss_624[lbl_1_bss_68C[0]]) * 60;
                lbl_1_bss_620 = frandmod(10);
            }
            lbl_1_bss_10++;
        }
        if (lbl_1_bss_10 < lbl_1_bss_650) {
            lbl_1_bss_46C.y += lbl_1_bss_40;
            for (i = 0; i < 4; i++) {
                lbl_1_data_15C[i] += lbl_1_bss_40;
            }
            if (lbl_1_bss_24 < 30) {
                if (!lbl_1_bss_54 && !lbl_1_bss_8) {
                    HuAudFXPlay(0x5FB);
                    lbl_1_bss_54 = 1;
                }
                for (i = 0; i < 4; i++) {
                    lbl_1_data_16C[i] -= 3.0;
                    M733_ARM_MTXSET(i);
                }
                lbl_1_bss_24++;
                lbl_1_bss_2C = 1;
            }
            if (lbl_1_bss_24 >= 10) {
                if (lbl_1_bss_40 <= (double)0.675f) {
                    lbl_1_bss_40 += 0.02;
                    lbl_1_data_60 = 0;
                }
                M733_STAGE_ROTSET();
                for (i = 0; i < 4; i++) {
                    Hu3DModelRotSet(lbl_1_bss_73A[i], 0.0f, lbl_1_data_15C[i], 0.0f);
                }
                lbl_1_bss_10++;
            }
            if (lbl_1_bss_10 == 120) {
                for (k = 0; k < 4; k++) {
                    lbl_1_bss_498[k] -= 10;
                }
            }
            else if (lbl_1_bss_10 == 180) {
                for (k = 0; k < 4; k++) {
                    lbl_1_bss_498[k] -= 10;
                }
            }
            if (lbl_1_bss_48C[lbl_1_bss_4C] == 32 || lbl_1_bss_48C[lbl_1_bss_4C] == 33) {
                Hu3DModelObjPosGet(lbl_1_bss_84, lbl_1_data_4B8[lbl_1_bss_48C[lbl_1_bss_4C]], &objPos);
                if (lbl_1_bss_10 > 30) {
                    float dx = objPos.x - lbl_1_bss_788[lbl_1_bss_4C]->pos.x;

                    if (100.0 >= fabs(dx)) {
                        float dz = objPos.z - lbl_1_bss_788[lbl_1_bss_4C]->pos.z;

                        if (100.0 >= fabs(dz)) {
                            lbl_1_bss_10 += lbl_1_bss_650;
                            lbl_1_data_60 = 0;
                        }
                    }
                }
            }
        }
        else {
            if (lbl_1_bss_54 == 1) {
                HuAudFXStop(0x5FB);
                lbl_1_bss_54 = 0;
            }
            lbl_1_bss_46C.y += lbl_1_bss_40;
            for (i = 0; i < 4; i++) {
                lbl_1_data_15C[i] += lbl_1_bss_40;
            }
            if (lbl_1_bss_40 > 0.0) {
                lbl_1_bss_40 -= 0.02;
            }
            M733_STAGE_ROTSET();
            for (i = 0; i < 4; i++) {
                Hu3DModelRotSet(lbl_1_bss_73A[i], 0.0f, lbl_1_data_15C[i], 0.0f);
            }
            if (lbl_1_data_60 >= 0 && lbl_1_data_60 < lbl_1_bss_654[lbl_1_bss_68C[0]]) {
                lbl_1_data_60++;
            }
            else if (0.0f == lbl_1_bss_40 && lbl_1_data_60 >= lbl_1_bss_654[lbl_1_bss_68C[0]]) {
                if (lbl_1_bss_10 >= 180) {
                    for (k = 0; k < 4; k++) {
                        lbl_1_bss_498[k] += 20;
                    }
                }
                else if (frameNo < 180 && lbl_1_bss_10 >= 120) {
                    for (k = 0; k < 4; k++) {
                        lbl_1_bss_498[k] += 10;
                    }
                }
                lbl_1_bss_14 = 0;
                lbl_1_bss_10 = 0;
                lbl_1_data_60 = -1;
                lbl_1_bss_650 = 0;
            }
            if (lbl_1_bss_24 > 0 && lbl_1_bss_2C == 1) {
                for (i = 0; i < 4; i++) {
                    lbl_1_data_16C[i] += 3.0;
                    M733_ARM_MTXSET(i);
                }
                lbl_1_bss_24--;
            }
            else {
                lbl_1_bss_2C = 0;
            }
        }
    }
    else if (lbl_1_bss_668[0] == 1 && 0.0 == lbl_1_bss_40 && !lbl_1_bss_2C && lbl_1_bss_18 == 1) {
        if (!lbl_1_bss_10) {
            while (!lbl_1_bss_650) {
                lbl_1_bss_650 = frandmod(lbl_1_bss_624[lbl_1_bss_68C[0]]) * 60;
                lbl_1_bss_620 = frandmod(10);
            }
            lbl_1_bss_10++;
        }
        if (lbl_1_bss_10 < lbl_1_bss_650) {
            lbl_1_bss_46C.y += lbl_1_bss_44;
            for (i = 0; i < 4; i++) {
                lbl_1_data_15C[i] += lbl_1_bss_44;
            }
            if (lbl_1_bss_24 < 30) {
                if (!lbl_1_bss_58 && !lbl_1_bss_8) {
                    HuAudFXPlay(0x5FB);
                    lbl_1_bss_58 = 1;
                }
                for (i = 0; i < 4; i++) {
                    lbl_1_data_16C[i] += 3.0;
                    M733_ARM_MTXSET(i);
                }
                lbl_1_bss_24++;
                lbl_1_bss_28 = 1;
            }
            if (lbl_1_bss_24 >= 10) {
                if (lbl_1_bss_44 >= (double)-0.675f) {
                    lbl_1_bss_44 -= 0.02;
                    lbl_1_data_60 = 0;
                }
                M733_STAGE_ROTSET();
                for (i = 0; i < 4; i++) {
                    Hu3DModelRotSet(lbl_1_bss_73A[i], 0.0f, lbl_1_data_15C[i], 0.0f);
                }
                lbl_1_bss_10++;
            }
            if (lbl_1_bss_10 == 120) {
                for (k = 0; k < 4; k++) {
                    lbl_1_bss_498[k] -= 10;
                }
            }
            else if (lbl_1_bss_10 == 180) {
                for (k = 0; k < 4; k++) {
                    lbl_1_bss_498[k] -= 10;
                }
            }
            if (lbl_1_bss_48C[lbl_1_bss_4C] == 15 || lbl_1_bss_48C[lbl_1_bss_4C] == 16) {
                Hu3DModelObjPosGet(lbl_1_bss_84, lbl_1_data_4B8[lbl_1_bss_48C[lbl_1_bss_4C]], &objPos);
                if (lbl_1_bss_10 > 30) {
                    float dx = objPos.x - lbl_1_bss_788[lbl_1_bss_4C]->pos.x;

                    if (100.0 >= fabs(dx)) {
                        float dz = objPos.z - lbl_1_bss_788[lbl_1_bss_4C]->pos.z;

                        if (100.0 >= fabs(dz)) {
                            lbl_1_bss_10 += lbl_1_bss_650;
                            lbl_1_data_60 = 0;
                        }
                    }
                }
            }
        }
        else {
            if (lbl_1_bss_58 == 1) {
                HuAudFXStop(0x5FB);
                lbl_1_bss_58 = 0;
            }
            lbl_1_bss_46C.y += lbl_1_bss_44;
            for (i = 0; i < 4; i++) {
                lbl_1_data_15C[i] += lbl_1_bss_44;
            }
            if (lbl_1_bss_44 < 0.0) {
                lbl_1_bss_44 += 0.02;
            }
            M733_STAGE_ROTSET();
            for (i = 0; i < 4; i++) {
                Hu3DModelRotSet(lbl_1_bss_73A[i], 0.0f, lbl_1_data_15C[i], 0.0f);
            }
            if (lbl_1_data_60 >= 0 && lbl_1_data_60 < lbl_1_bss_654[lbl_1_bss_68C[0]]) {
                lbl_1_data_60++;
            }
            else if (0.0f == lbl_1_bss_44 && lbl_1_data_60 >= lbl_1_bss_654[lbl_1_bss_68C[0]]) {
                if (lbl_1_bss_10 >= 180) {
                    for (k = 0; k < 4; k++) {
                        lbl_1_bss_498[k] += 20;
                    }
                }
                else if (frameNo < 180 && lbl_1_bss_10 >= 120) {
                    for (k = 0; k < 4; k++) {
                        lbl_1_bss_498[k] += 10;
                    }
                }
                lbl_1_bss_18 = 0;
                lbl_1_bss_10 = 0;
                lbl_1_data_60 = -1;
                lbl_1_bss_650 = 0;
            }
            if (lbl_1_bss_24 > 0 && lbl_1_bss_28 == 1) {
                for (i = 0; i < 4; i++) {
                    lbl_1_data_16C[i] -= 3.0;
                    M733_ARM_MTXSET(i);
                }
                lbl_1_bss_24--;
            }
            else {
                lbl_1_bss_28 = 0;
            }
        }
    }
    if (lbl_1_bss_40 < 0.0) {
        lbl_1_bss_40 = 0.0f;
    }
    if (lbl_1_bss_44 > 0.0) {
        lbl_1_bss_44 = 0.0f;
    }
    /* The COM runners pick a direction now and then and move. */
    for (j = 1; j < 4; j++) {
        if (lbl_1_bss_668[j] == 1) {
            if (frameNo % lbl_1_bss_4A8[j] == 0) {
                lbl_1_bss_634[j - 1] = lbl_1_bss_74[j] = fn_1_C524(j, &lbl_1_data_540[j], &lbl_1_bss_64[j]);
            }
            lbl_1_data_8C[j - 1] = 0;
            lbl_1_bss_5AC[j - 1][lbl_1_bss_634[j - 1]] = 0;
            if (frandmod(100) < lbl_1_bss_4A8[j]) {
                lbl_1_bss_61C = frandmod(7);
            }
            else {
                lbl_1_bss_61C = lbl_1_bss_74[j];
            }
            if (lbl_1_bss_64[j] > 20.0f) {
                speed = 10.0f;
                diag = 6.0f;
                switch (lbl_1_bss_74[j]) {
                    case 0:
                        lbl_1_data_98[j - 1] = 0;
                        lbl_1_bss_4C8[j - 1] = -speed;
                        lbl_1_bss_4BC[j - 1] = 0.0f;
                        lbl_1_data_70[j - 1] = 1;
                        lbl_1_data_F8[j - 1] = 0;
                        unused[j - 1] = 0;
                        break;
                    case 1:
                        lbl_1_data_A4[j - 1] = 0;
                        lbl_1_bss_4C8[j - 1] = speed;
                        lbl_1_bss_4BC[j - 1] = 0.0f;
                        lbl_1_data_70[j - 1] = 1;
                        lbl_1_data_F8[j - 1] = 1;
                        unused[j - 1] = 0;
                        break;
                    case 2:
                        lbl_1_data_B0[j - 1] = 0;
                        lbl_1_bss_4C8[j - 1] = 0.0f;
                        lbl_1_bss_4BC[j - 1] = speed;
                        lbl_1_data_70[j - 1] = 1;
                        lbl_1_data_F8[j - 1] = 2;
                        unused[j - 1] = 0;
                        break;
                    case 3:
                        lbl_1_data_BC[j - 1] = 0;
                        lbl_1_bss_4C8[j - 1] = 0.0f;
                        lbl_1_bss_4BC[j - 1] = -speed;
                        lbl_1_data_70[j - 1] = 1;
                        lbl_1_data_F8[j - 1] = 3;
                        unused[j - 1] = 0;
                        break;
                    case 4:
                        lbl_1_data_EC[j - 1] = 0;
                        lbl_1_bss_4C8[j - 1] = diag;
                        lbl_1_bss_4BC[j - 1] = -diag;
                        lbl_1_data_70[j - 1] = 1;
                        lbl_1_data_F8[j - 1] = 4;
                        unused[j - 1] = 0;
                        break;
                    case 5:
                        lbl_1_data_D4[j - 1] = 0;
                        lbl_1_bss_4C8[j - 1] = diag;
                        lbl_1_bss_4BC[j - 1] = diag;
                        lbl_1_data_70[j - 1] = 1;
                        lbl_1_data_F8[j - 1] = 5;
                        unused[j - 1] = 0;
                        break;
                    case 6:
                        lbl_1_data_E0[j - 1] = 0;
                        lbl_1_bss_4C8[j - 1] = -diag;
                        lbl_1_bss_4BC[j - 1] = -diag;
                        lbl_1_data_70[j - 1] = 1;
                        lbl_1_data_F8[j - 1] = 6;
                        unused[j - 1] = 0;
                        break;
                    case 7:
                        lbl_1_data_C8[j - 1] = 0;
                        lbl_1_bss_4C8[j - 1] = -diag;
                        lbl_1_bss_4BC[j - 1] = diag;
                        lbl_1_data_70[j - 1] = 1;
                        lbl_1_data_F8[j - 1] = 7;
                        unused[j - 1] = 0;
                        break;
                }
            }
            if (j - 1 == 0) {
                fn_1_8F18();
            }
            if (j - 1 == 1) {
                fn_1_9974();
            }
            if (j - 1 == 2) {
                fn_1_A3B8();
            }
            pos = lbl_1_bss_788[j - 1]->pos;
            if (lbl_1_data_540[j] != -1) {
                Hu3DModelObjPosGet(lbl_1_bss_84, lbl_1_data_4B8[lbl_1_data_540[j]], &nullPos);
            }
        }
    }
    if (lbl_1_bss_788[0]->pos.y < -40.0 && lbl_1_bss_788[1]->pos.y < -40.0 && lbl_1_bss_788[2]->pos.y < -40.0) {
        lbl_1_bss_6BC = 1;
        lbl_1_bss_44 = 0.0f;
        lbl_1_bss_40 = 0.0f;
        MgSeqModeNext();
        lbl_1_bss_8 = 1;
        Hu3DModelAttrReset(lbl_1_bss_77C, 0x40000001);
        Hu3DModelAttrSet(lbl_1_bss_77C, 0x40000002);
    }
    if (lbl_1_bss_788[0]->pos.y > 0.0) {
        lbl_1_bss_4C = 0;
    }
    else if (lbl_1_bss_788[1]->pos.y > 0.0) {
        lbl_1_bss_4C = 1;
    }
    else if (lbl_1_bss_788[2]->pos.y > 0.0) {
        lbl_1_bss_4C = 2;
    }
    if (MgTimerDoneCheck(lbl_1_bss_7A8) == 1) {
        MgSeqModeNext();
    }
}
