#include "REL/nomath.h"
#include "REL/m765dll.h"

extern char lbl_1_data_920[];

/* Near-match: the nested ternary temps take r25/r26 and posP r27; the target has posP in r25. */
void fn_1_9E78(M765_CPU *cpu, s16 no, M765_EFFECT *effect)
{
    M765_EFFECT *eff = effect;
    M765_WORK *work = eff->work;
    M765_CAMERA *camera = &work->camera;
    s16 mdlId;
    memset(cpu, 0, sizeof(M765_CPU));
    cpu->effect = effect;
    cpu->no = no;
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x8F0011, HU_MEMNUM_OVL, HEAP_MODEL));
    cpu->mdlId0 = mdlId;
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, camera->cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x8F0012, HU_MEMNUM_OVL, HEAP_MODEL));
    cpu->mdlId1 = mdlId;
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, camera->cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    cpu->unk16 = -1;
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum((no == 0) ? 0x8F001D : ((no == 1) ? 0x8F001E : 0x8F001F), HU_MEMNUM_OVL, HEAP_MODEL));
    cpu->mdlId2 = mdlId;
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, camera->cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelHookSet(cpu->mdlId1, lbl_1_data_920, mdlId);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x8F001C, HU_MEMNUM_OVL, HEAP_MODEL));
    cpu->mdlId3 = mdlId;
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, -90.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdlId, 0.3f, 0.3f, 0.3f);
    Hu3DModelCameraSet(mdlId, 1);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_ZCMP_OFF);
    {
        HuVecF pos = { 0.0f, 0.0f, 0.0f };
        HuVecF *posP = &pos;
        cpu->pos2 = *posP;
    }
    cpu->unk8C = -1;
}

void fn_1_A2B0(M765_CPU *cpu)
{
    Hu3DModelKill(cpu->mdlId3);
    Hu3DModelKill(cpu->mdlId2);
    Hu3DModelKill(cpu->mdlId1);
    Hu3DModelKill(cpu->mdlId0);
    memset(cpu, 0, sizeof(M765_CPU));
}

void fn_1_B8B4(M765_CPU *cpu, s16 no, char *name)
{
    cpu->unk16 = no;
    strcpy(cpu->name, name);
    Hu3DModelAttrReset(cpu->mdlId0, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(cpu->mdlId1, HU3D_ATTR_DISPOFF);
    cpu->unk30 = 0.5f;
    cpu->mode = 20;
}
