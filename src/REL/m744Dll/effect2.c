#include "REL/m744Dll.h"

void fn_1_CE78(M744_EFFECT *eff, ANIMDATA *anim)
{
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 i;
    eff->mdlId = Hu3DParticleCreate(anim, 60);
    particle = Hu3DData[eff->mdlId].hookData;
    particle->work = eff;
    data = particle->data;
    for (i = 0; i < 60; i++, data++) {
        data->scale = 0.0f;
        data->time = 0;
        data->parManId = 0;
    }
    particle->dataCnt = 0;
    particle->emitCnt = 0;
    eff->pos.x = 0.0f;
    eff->pos.y = 0.0f;
    eff->pos.z = 0.0f;
    eff->rot.x = 0.0f;
    eff->rot.y = 0.0f;
    eff->rot.z = 0.0f;
    Hu3DParticleHookSet(eff->mdlId, fn_1_D04C);
    Hu3DParticleBlendModeSet(eff->mdlId, 0);
    Hu3DParticleColSet(eff->mdlId, 255, 255, 255);
    Hu3DModelPosSet(eff->mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(eff->mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(eff->mdlId, 1.0f, 1.0f, 1.0f);
}

void fn_1_D04C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M744_EFFECT *eff;
    HU3D_PARTICLE_DATA *data;
    s32 i;
    s32 alpha;
    float t;
    eff = particle->work;
    data = particle->data;
    for (i = 0; i < 60; i++, data++) {
        if (data->time) {
            data->parManId++;
            t = fn_1_A9A4(data->parManId, 60);
            data->scale = 50.0f + 25.0f * t;
            data->pos.x += data->vel.x;
            data->pos.y += data->vel.y;
            data->pos.z += data->vel.z;
            data->vel.x *= 0.99f;
            data->vel.y *= 0.99f;
            data->vel.z *= 0.99f;
            alpha = 255.0f * (1.0f - t);
            if (alpha > 255) {
                alpha = 255;
            }
            if (alpha < 0) {
                alpha = 0;
            }
            data->color.a = alpha;
            data->zRot += 0.01f;
            while (data->zRot > 180.0f) {
                data->zRot -= 360.0f;
            }
            if (data->parManId >= 60) {
                data->scale = 0.0f;
                data->time = 0;
            }
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_D250(M744_EFFECT *eff, HuVecF *pos, HuVecF *vel)
{
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 j;
    s32 i;
    float radius;
    float angle;
    eff->unk1C++;
    if (eff->unk1C > 6) {
        eff->unk1C = 0;
        particle = Hu3DData[eff->mdlId].hookData;
        data = particle->data;
        for (i = 0; i < 1; i++) {
            for (j = 0; j < 60; j++, data++) {
                if (data->time == 0) {
                    data->time = 1;
                    data->parManId = 0;
                    data->pos = *pos;
                    radius = 25.0 * sin(M_PI * M744_RAND());
                    angle = M_PI * (2.0f * M744_RAND());
                    data->pos.x += radius * sin(angle);
                    data->pos.y = 10.0f;
                    data->pos.z += radius * cos(angle);
                    data->scale = 50.0f;
                    data->vel = *vel;
                    data->zRot = 360.0f * M744_RAND();
                    break;
                }
            }
        }
    }
}
