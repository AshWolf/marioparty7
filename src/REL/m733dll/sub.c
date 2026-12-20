#include "REL/nomath.h"
#include "REL/m733dll.h"

/* The stage's arms and fires. */

const M733_SUBMDL lbl_1_rodata_2B8[6] = {
    { 0x6F001F, -1, 3, { 0.0f, 0.0f, 0.0f } },
    { 0, 0, 3, { 0.0f, 0.0f, 0.0f } },
    { 0, 0, 3, { 0.0f, 0.0f, 0.0f } },
    { 0x6F0020, -1, 3, { 0.0f, 0.0f, 0.0f } },
    { 0, 3, 3, { 0.0f, 0.0f, 0.0f } },
    { 0, 3, 3, { 0.0f, 0.0f, 0.0f } },
};
/* Offset of the right arm's nulls from the left arm's in lbl_1_data_77C. */
const s32 lbl_1_rodata_348[2] = { 0, 5 };
/* First arm null for each type. */
const s32 lbl_1_rodata_350[12] = { 2, 2, 2, 2, 3, 2, 2, 2, 2, 2, 2, 2 };

char lbl_1_data_6D0[] = "mg733-null-armL1";
char lbl_1_data_6E1[] = "mg733-null-armL2";
char lbl_1_data_6F2[] = "mg733-null-armL3";
char lbl_1_data_703[] = "mg733-null-armL4";
char lbl_1_data_714[] = "mg733-null-armL5";
char lbl_1_data_725[] = "mg733-null-armR1";
char lbl_1_data_736[] = "mg733-null-armR2";
char lbl_1_data_747[] = "mg733-null-armR3";
char lbl_1_data_758[] = "mg733-null-armR4";
char lbl_1_data_769[] = "mg733-null-armR5";
char *lbl_1_data_77C[] = { lbl_1_data_6D0, lbl_1_data_6E1, lbl_1_data_6F2, lbl_1_data_703, lbl_1_data_714,
    lbl_1_data_725, lbl_1_data_736, lbl_1_data_747, lbl_1_data_758, lbl_1_data_769 };
char lbl_1_data_7A4[] = "mg733-null-fireA";
char lbl_1_data_7B5[] = "mg733-null-fireB";
char *lbl_1_data_7C8[] = { lbl_1_data_7A4, lbl_1_data_7B5 };
HU3D_PARMAN_PARAM lbl_1_data_7D0[4] = {
    { 6, 0, 14.0f, 40.0f, 10.0f, { 0.0f, 0.0f, 0.0f }, 100.0f, 1.11f, 300.0f, 0.99f, 2,
      { { 48, 48, 8, 255 }, { 64, 48, 8, 255 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
      { { 4, 4, 0, 64 }, { 8, 4, 0, 64 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } } },
    { 6, 0, 14.0f, 40.0f, 10.0f, { 0.0f, 0.0f, 0.0f }, 100.0f, 1.11f, 300.0f, 0.99f, 2,
      { { 48, 48, 8, 255 }, { 64, 48, 8, 255 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
      { { 4, 4, 0, 64 }, { 8, 4, 0, 64 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } } },
    { 6, 0, 14.0f, 40.0f, 10.0f, { 0.0f, 0.0f, 0.0f }, 100.0f, 1.11f, 300.0f, 0.99f, 2,
      { { 48, 48, 8, 255 }, { 64, 48, 8, 255 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
      { { 4, 4, 0, 64 }, { 8, 4, 0, 64 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } } },
    { 6, 0, 14.0f, 40.0f, 10.0f, { 0.0f, 0.0f, 0.0f }, 100.0f, 1.11f, 300.0f, 0.99f, 2,
      { { 48, 48, 8, 255 }, { 64, 48, 8, 255 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
      { { 4, 4, 0, 64 }, { 8, 4, 0, 64 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } } },
};

/* Makes the arm and fire models and the two objects that move them. */
void fn_1_CA64(OMOBJMAN *om, s32 *mdlList, s32 num, s16 *typeTbl)
{
    s32 i;
    s32 j;
    s16 mdlId;
    s16 parMan;
    ANIMDATA *anim;
    s16 linkMdl;
    HuVecF dir;
    HuVecF pos[2];

    memset(&lbl_1_bss_88, 0, sizeof(M733_SUBWORK));
    for (i = 0; i < 6; i++) {
        if (lbl_1_rodata_2B8[i].linkNo == -1) {
            mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_2B8[i].dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            mdlId = Hu3DModelLink(lbl_1_bss_88.mdl[lbl_1_rodata_2B8[i].linkNo]);
        }
        Hu3DModelLayerSet(mdlId, lbl_1_rodata_2B8[i].layer);
        Hu3DModelPosSetV(mdlId, (HuVecF *)&lbl_1_rodata_2B8[i].pos);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        lbl_1_bss_88.mdl[i] = mdlId;
    }
    for (i = 0; i < num; i++) {
        lbl_1_bss_88.mdlList[i] = mdlList[i];
    }
    {
        s32 armOfs[2] = { 3, 6 };
        s32 linkOfs[2] = { 0, 3 };

        for (i = 0; i < 3; i++) {
            for (j = 0; j < 2; j++) {
                lbl_1_bss_88.arm[i].motMdl[j] = mdlList[i + armOfs[j]];
            }
            for (j = 0; j < 2; j++) {
                lbl_1_bss_88.arm[i].linkMdl[j] = lbl_1_bss_88.mdl[i + linkOfs[j]];
            }
            lbl_1_bss_88.arm[i].objNo = lbl_1_rodata_350[typeTbl[i]];
            lbl_1_bss_88.type[i].type = typeTbl[i];
        }
    }
    lbl_1_bss_88.armObj = omAddObjEx(om, 0x2000, 0, 0, -1, fn_1_CF38);
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x6F0021, HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 0; i < 4; i++) {
        linkMdl = lbl_1_bss_88.mdlList[i + 9];
        parMan = Hu3DParManCreate(anim, 500, &lbl_1_data_7D0[i]);
        mdlId = Hu3DParManModelIDGet(parMan);
        Hu3DParManAttrSet(parMan, 100);
        Hu3DParManAttrReset(parMan, 1);
        Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(parMan), 1);
        for (j = 0; j < 2; j++) {
            Hu3DModelObjPosGet(linkMdl, lbl_1_data_7C8[j], &pos[j]);
        }
        Hu3DParManPosSet(parMan, pos[0].x, pos[0].y, pos[0].z);
        Hu3DParManRotSet(parMan, 0.0f, 0.0f, 0.0f);
        Hu3DParManVecSet(parMan, 0.0f, -1.0f, 0.0f);
        PSVECSubtract(&pos[1], &pos[0], &dir);
        PSVECNormalize(&dir, &dir);
        lbl_1_data_7D0[i].gravity = dir;
        Hu3DModelLayerSet(mdlId, 7);
        lbl_1_bss_88.fire[i].mdlId = linkMdl;
        lbl_1_bss_88.fire[i].parMan = parMan;
        lbl_1_bss_88.fire[i].parMdl = mdlId;
    }
    lbl_1_bss_88.fireAnim = anim;
    lbl_1_bss_88.fireObj = omAddObjEx(om, 0x2001, 0, 0, -1, fn_1_D124);
}

/* Moves the arm models with their motion models while the stage is shown. */
void fn_1_CF38(OMOBJ *obj)
{
    Mtx mtx;
    s32 i;
    s32 j;
    s16 mdlId;
    s16 linkMdl;
    s32 objNo;
    s32 shownF;

    mdlId = lbl_1_bss_88.mdlList[0];
    if (!(Hu3DModelAttrGet(mdlId) & HU3D_ATTR_DISPOFF)) {
        shownF = lbl_1_bss_88.armShowF;
        for (i = 0; i < 3; i++) {
            objNo = lbl_1_bss_88.arm[i].objNo;
            switch (MgSeqModeGet()) {
                case 2:
                case 3:
                case 5:
                    mdlId = lbl_1_bss_88.arm[i].motMdl[0];
                    break;
                default:
                    mdlId = lbl_1_bss_88.arm[i].motMdl[1];
                    break;
            }
            Hu3DMotionCalc(mdlId);
            for (j = 0; j < 2; j++) {
                Hu3DModelObjMtxGet(mdlId, lbl_1_data_77C[objNo + lbl_1_rodata_348[j]], mtx);
                linkMdl = lbl_1_bss_88.arm[i].linkMdl[j];
                Hu3DModelMtxSet(linkMdl, &mtx);
                if (!shownF) {
                    Hu3DModelAttrReset(linkMdl, HU3D_ATTR_DISPOFF);
                }
            }
        }
        lbl_1_bss_88.armShowF = TRUE;
    }
    else if (lbl_1_bss_88.armShowF) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 2; j++) {
                linkMdl = lbl_1_bss_88.arm[i].linkMdl[j];
                Hu3DModelAttrSet(linkMdl, HU3D_ATTR_DISPOFF);
            }
        }
        lbl_1_bss_88.armShowF = FALSE;
    }
}

/* Keeps each fire's particles on its model and pointing along it. */
void fn_1_D124(OMOBJ *obj)
{
    HuVecF dir;
    HuVecF pos[2];
    s32 i;
    s32 j;
    s16 parMan;
    s16 mdlId;

    for (i = 0; i < 4; i++) {
        mdlId = lbl_1_bss_88.fire[i].mdlId;
        parMan = lbl_1_bss_88.fire[i].parMan;
        for (j = 0; j < 2; j++) {
            Hu3DModelObjPosGet(mdlId, lbl_1_data_7C8[j], &pos[j]);
        }
        Hu3DParManPosSet(parMan, pos[0].x, pos[0].y, pos[0].z);
        PSVECSubtract(&pos[1], &pos[0], &dir);
        PSVECNormalize(&dir, &dir);
        lbl_1_data_7D0[i].gravity = dir;
        Hu3DParManVecSet(parMan, dir.x, dir.y, dir.z);
    }
}
