#include "REL/nomath.h"
#include "REL/m710Dll.h"

void fn_1_601C(void)
{
    ANIMDATA *anim;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 i;

    lbl_1_bss_9B0.unk8 = lbl_1_bss_9B0.unkA = 0;
    lbl_1_bss_9B0.num = 4;
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x59000F, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_9B0.work = HuMemDirectMallocNum(HEAP_HEAP, lbl_1_bss_9B0.num * 4, HU_MEMNUM_OVL);
    lbl_1_bss_9B0.mdlId = Hu3DParticleCreate(anim, lbl_1_bss_9B0.num);
    Hu3DParticleHookSet(lbl_1_bss_9B0.mdlId, fn_1_63E4);
    Hu3DParticleBlendModeSet(lbl_1_bss_9B0.mdlId, HU3D_PARTICLE_BLEND_NORMAL);
    lbl_1_bss_9B0.unkC = 100.0f;
    lbl_1_bss_9B0.unk10 = 70.0f;
    Hu3DModelLayerSet(lbl_1_bss_9B0.mdlId, 0);
    Hu3DModelCameraSet(lbl_1_bss_9B0.mdlId, 1);
    Hu3DModelAttrSet(lbl_1_bss_9B0.mdlId, HU3D_ATTR_ZWRITE_OFF);
    particle = Hu3DData[lbl_1_bss_9B0.mdlId].hookData;
    particle->emitCnt = 0;
    particle->work = lbl_1_bss_9B0.work;
    particle->count = 0;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        data->scale = 0.0f;
        data->time = 0;
    }
}

void fn_1_61FC(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        fn_1_6240(i, 1);
    }
}

void fn_1_6240(s32 parManId, s16 time)
{
    HuVecF vel = { 0.0f, 0.0f, 0.0f };
    HuVecF accel = { 0.0f, 0.0f, 0.0f };
    void *work;
    float scale = 0.0f;
    GXColor color = { 255, 255, 255, 255 };
    HU3D_MODEL *model;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 i;

    model = &Hu3DData[lbl_1_bss_9B0.mdlId];
    particle = model->hookData;
    work = particle->work;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        if (data->time == 0) {
            data->pos = accel;
            data->vel = vel;
            data->accel = accel;
            data->scaleBase = data->colorIdx = data->speedDecay = 0.0f;
            data->color = color;
            data->scale = scale;
            data->time = time;
            data->parManId = parManId;
            particle->emitCnt = i;
            break;
        }
    }
}
