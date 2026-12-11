#include "REL/m744Dll.h"

s16 fn_1_C89C(M744_EFFECT *eff, ANIMDATA *anim)
{
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 i;
    eff->mdlId = Hu3DParticleCreate(anim, 30);
    particle = Hu3DData[eff->mdlId].hookData;
    particle->work = eff;
    data = particle->data;
    for (i = 0; i < 30; i++, data++) {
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
    eff->on = 0;
    eff->unk1C = frandmod(12);
    eff->unk1E = 0;
    Hu3DParticleHookSet(eff->mdlId, fn_1_CAA0);
    Hu3DParticleBlendModeSet(eff->mdlId, 1);
    Hu3DParticleColSet(eff->mdlId, 255, 255, 255);
    Hu3DModelAttrSet(eff->mdlId, 1);
    Hu3DModelPosSet(eff->mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(eff->mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(eff->mdlId, 1.0f, 1.0f, 1.0f);
    return eff->mdlId;
}

void fn_1_CAA0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M744_EFFECT *eff;
    HU3D_PARTICLE_DATA *data;
    s32 i;
    s32 alpha;
    float t;
    float speed;
    float angle;
    eff = particle->work;
    if (eff->on) {
        eff->unk1E++;
        if (eff->unk1E > 2) {
            eff->unk1E = 0;
            data = particle->data;
            for (i = 0; i < 30; i++, data++) {
                if (data->time == 0) {
                    data->parManId = 0;
                    data->pos.x = 0.0f;
                    data->pos.y = 0.0f;
                    data->pos.z = 0.0f;
                    data->time = 1;
                    data->scale = 100.0f;
                    eff->unk1C += frandmod(4) + 1;
                    if (eff->unk1C >= 12) {
                        eff->unk1C -= 12;
                    }
                    speed = 0.5f + 0.1f * M744_RAND();
                    angle = M_PI * (30.0f * eff->unk1C) / 180.0;
                    data->vel.x = speed * sin(angle);
                    data->vel.z = speed * cos(angle);
                    data->vel.y = 7.0f + M744_RAND();
                    data->pos.x = 5.0 * sin(angle);
                    data->pos.z = 5.0 * cos(angle);
                    break;
                }
            }
        }
    }
    data = particle->data;
    for (i = 0; i < 30; i++, data++) {
        if (data->time) {
            data->parManId++;
            t = fn_1_A8F4(data->parManId, 15);
            data->scale = 100.0f + -75.0f * t;
            data->pos.x += data->vel.x;
            data->pos.y += data->vel.y;
            data->pos.z += data->vel.z;
            alpha = 255.0f * (1.0f - t);
            if (alpha > 255) {
                alpha = 255;
            }
            if (alpha < 0) {
                alpha = 0;
            }
            data->color.a = alpha;
            if (data->parManId >= 15) {
                data->scale = 0.0f;
                data->time = 0;
            }
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

s16 fn_1_CE68(M744_EFFECT *eff)
{
    return eff->mdlId;
}

void fn_1_CE70(M744_EFFECT *eff, s16 on)
{
    eff->on = on;
}
