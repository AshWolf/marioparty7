#include "REL/nomath.h"
#include "REL/m719Dll.h"

HU3D_PARMAN_PARAM lbl_1_data_2D0 = {
    15, 0, 1.5f, 0.0f, 10.0f,
    { 0.0f, -0.05f, 0.0f },
    10.0f, 1.0f, 50.0f, 1.05f,
    1,
    { { 64, 64, 128, 16 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 64, 64, 64, 255 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }
};

HU3D_PARMAN_PARAM lbl_1_data_320 = {
    180, 0, 12.5f, 10.0f, 36.0f,
    { 0.0f, -0.75f, 0.0f },
    50.0f, 0.9f, 30.0f, 0.99f,
    4,
    { { 255, 16, 0, 255 }, { 255, 32, 0, 255 }, { 255, 64, 0, 255 }, { 255, 128, 0, 255 } },
    { { 255, 16, 0, 0 }, { 255, 32, 0, 0 }, { 255, 64, 0, 0 }, { 255, 128, 0, 0 } }
};

HU3D_PARMANID fn_1_74EC(void)
{
    HU3D_PARMANID parManId = 0;

    parManId = Hu3DParManCreate(HuSprAnimRead(HuDataSelHeapReadNum(0x61000C, HU_MEMNUM_OVL, HEAP_MODEL)), 300, &lbl_1_data_2D0);
    Hu3DParManAttrSet(parManId, 0x109);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(parManId), 1);
    Hu3DParManLayerSet(parManId, 4);
    Hu3DParManVecSet(parManId, 0.0f, 6.0f, 6.0f);
    lbl_1_bss_158[parManId] = Hu3DParManCreate(HuSprAnimRead(HuDataSelHeapReadNum(0x61000E, HU_MEMNUM_OVL, HEAP_MODEL)), 50, &lbl_1_data_320);
    Hu3DParManAttrSet(lbl_1_bss_158[parManId], 0x149);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(lbl_1_bss_158[parManId]), 1);
    Hu3DParManRotSet(lbl_1_bss_158[parManId], 0.0f, 0.0f, 0.0f);
    Hu3DParManVecSet(lbl_1_bss_158[parManId], 0.0f, 1.0f, 1.0f);
    return parManId;
}

void fn_1_769C(HU3D_PARMANID parManId)
{
    Hu3DParManAttrReset(parManId, 1);
    Hu3DParManAttrReset(lbl_1_bss_158[parManId], 1);
}

void fn_1_76F0(HU3D_PARMANID parManId, float posX, float posY, float posZ)
{
    Hu3DParManPosSet(parManId, posX, posY, posZ);
    Hu3DParManPosSet(lbl_1_bss_158[parManId], posX, posY, posZ);
}

void fn_1_7778(HU3D_PARMANID parManId)
{
    Hu3DParManAttrSet(parManId, 1);
    Hu3DParManAttrSet(lbl_1_bss_158[parManId], 1);
}
