#include "REL/nomath.h"
#include "REL/m738Dll.h"

void fn_1_C814(OMOBJMAN *objman)
{
    OMOBJ *obj;
    float *work;
    lbl_1_bss_DE4 = objman;
    obj = omAddObjEx(lbl_1_bss_DE4, 16, 2, 0, -1, fn_1_C8C8);
    lbl_1_bss_DE0 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(float), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(float));
    fn_1_C8F0(obj);
    fn_1_CE34(obj);
}

void fn_1_C8C4(void)
{
}

void fn_1_C8C8(OMOBJ *obj)
{
    fn_1_CC38(obj);
}

void fn_1_C8F0(OMOBJ *obj)
{
    s32 mdlId;
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE *particle;
    s32 i;
    float *work;
    ANIMDATA *anim;
    work = obj->data;
    *work = 0.0f;
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x74000D, HU_MEMNUM_OVL, HEAP_MODEL));
    mdlId = Hu3DParticleCreate(anim, 1024);
    obj->mdlId[0] = mdlId;
    particle = Hu3DData[mdlId].hookData;
    Hu3DParticleColSet(mdlId, 240, 240, 240);
    Hu3DParticleBlendModeSet(mdlId, 0);
    Hu3DParticleHookSet(mdlId, fn_1_CA20);
    Hu3DModelLayerSet(mdlId, 5);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

void fn_1_CA20(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 i;
    OMOBJ *obj;
    float *work;
    s32 alpha;
    s32 fade;
    float rate;
    obj = lbl_1_bss_DE0;
    work = obj->data;
    rate = *work;
    data = particle->data;
    alpha = (s32)(20.0 * rate) + 20;
    fade = (s32)(4.0 * (1.0 - rate)) + 5;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                data->time++;
                data->scale = 40.0 + 10.0 * M738_RANDF();
                data->zRot = 0.0f;
                data->color.a = alpha;
            case 1:
                data->scale += 4.0;
                data->zRot += 0.008726646192371845;
                data->color.a -= fade;
                if (data->color.a > 240) {
                    data->time = -1;
                    data->scale = 0.0f;
                    break;
                }
                data->pos.y += data->accel.y;
                data->accel.y -= 1.0;
                break;
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
    PPCSync();
}

void fn_1_CC38(OMOBJ *obj)
{
    s32 i;
    float *work;
    s32 count;
    float rate;
    float rangeX;
    float rangeZ;
    float velY;
    HuVecF pos;
    HuVecF vel;
    work = obj->data;
    rate = *work;
    rangeX = 800.0f;
    rangeZ = 500.0f;
    velY = 10.0 + 20.0 * rate;
    count = 100.0 * rate;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    vel.x = 0.0f;
    vel.y = 0.0f;
    vel.z = 0.0f;
    vel.y = velY;
    for (i = 0; i < count; i++) {
        pos.x = rangeX * M738_RANDS();
        pos.z = rangeZ * M738_RANDS();
        fn_1_D164(&pos, &vel);
    }
}

void fn_1_CE34(OMOBJ *obj)
{
    HU3D_PARTICLE_DATA *data;
    s16 mdlId;
    HU3D_PARTICLE *particle;
    s32 i;
    ANIMDATA *anim;
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x74000C, HU_MEMNUM_OVL, HEAP_MODEL));
    mdlId = Hu3DParticleCreate(anim, 128);
    obj->mdlId[1] = mdlId;
    particle = Hu3DData[mdlId].hookData;
    Hu3DParticleBlendModeSet(mdlId, 0);
    Hu3DParticleHookSet(mdlId, fn_1_CF40);
    Hu3DModelLayerSet(mdlId, 5);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

void fn_1_CF40(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 alpha;
    s32 i;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                data->time++;
                data->vel.x = 2.0 * M738_RANDS();
                data->vel.y = 5.0 + 2.0 * M738_RANDF();
                data->vel.z = 2.0 * M738_RANDS();
                data->color.r = 224;
                data->color.g = 224;
                data->color.b = 128;
                data->color.a = 128;
                data->scale = 150.0f;
            case 1:
                VECAdd(&data->vel, &data->pos, &data->pos);
                alpha = data->color.a;
                alpha -= 4;
                if (alpha < 0) {
                    alpha = 0;
                    data->scale = 0.0f;
                    data->time = -1;
                }
                data->color.a = alpha;
                break;
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
    PPCSync();
}

void fn_1_D164(HuVecF *pos, HuVecF *vel)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE *particle;
    s32 i;
    OMOBJ *obj;
    s32 mdlId;
    obj = lbl_1_bss_DE0;
    mdlId = obj->mdlId[0];
    particle = Hu3DData[mdlId].hookData;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time < 0) {
            data->time = 0;
            data->pos = *pos;
            data->accel = *vel;
            break;
        }
    }
}

void fn_1_D224(float rate)
{
    OMOBJ *obj;
    float *work;
    obj = lbl_1_bss_DE0;
    work = obj->data;
    *work = rate;
}

void fn_1_D254(HuVecF *pos, HuVecF *vel)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE *particle;
    s32 i;
    OMOBJ *obj;
    s16 mdlId;
    obj = lbl_1_bss_DE0;
    mdlId = obj->mdlId[1];
    particle = Hu3DData[mdlId].hookData;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time < 0) {
            data->time = 0;
            data->pos = *pos;
            data->accel = *vel;
            break;
        }
    }
}
