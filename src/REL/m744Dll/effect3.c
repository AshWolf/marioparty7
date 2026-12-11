#include "REL/m744Dll.h"

static inline float fn_1_sqrtf(float x)
{
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}

s16 fn_1_D4D0(M744_EFFECT3 *eff, ANIMDATA *anim)
{
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 i;
    eff->mdlId = Hu3DParticleCreate(anim, 1024);
    particle = Hu3DData[eff->mdlId].hookData;
    particle->work = eff;
    data = particle->data;
    for (i = 0; i < 1024; i++, data++) {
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
    eff->unk4 = 0;
    eff->unk6 = 0;
    Hu3DParticleHookSet(eff->mdlId, fn_1_D6F0);
    Hu3DParticleBlendModeSet(eff->mdlId, 0);
    Hu3DParticleColSet(eff->mdlId, 255, 255, 255);
    Hu3DModelAttrReset(eff->mdlId, 1);
    Hu3DModelPosSet(eff->mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(eff->mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(eff->mdlId, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(eff->mdlId, 7);
    eff->unk20 = 0;
    eff->unk28 = 0.0f;
    return eff->mdlId;
}

void fn_1_D6F0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M744_EFFECT3 *eff;
    HU3D_PARTICLE_DATA *data;
    s32 i;
    float h;
    float r;
    float angle;
    float distSq;
    eff = particle->work;
    if (eff->on) {
        if ((s16)eff->unk6 < eff->unk4) {
            eff->unk6++;
        }
        if ((s16)eff->unk6 > eff->unk4) {
            eff->unk6--;
        }
        for (i = 0; i < eff->unk6; i++) {
            data = &particle->data[eff->unk20];
            eff->unk20++;
            if (eff->unk20 >= 1024) {
                eff->on = 0;
                break;
            }
            data->time = 1;
            data->scale = 3.0f;
            r = sin(0.5 * (M_PI * M744_RAND()));
            angle = M_PI * (2.0f * M744_RAND());
            data->pos.x = 5.0f * r * sin(angle);
            data->pos.y = 1500.0f + 50.0f * M744_RAND();
            data->pos.z = 5.0f * r * cos(angle);
            data->vel.x = 0.0f;
            data->vel.y = -0.03f;
            data->vel.z = 0.0f;
        }
    }
    else if (eff->unk4 > 0) {
        eff->unk4--;
    }
    data = particle->data;
    for (i = 0; i < 1024; i++, data++) {
        if (data->time) {
            data->pos.x += data->vel.x;
            data->pos.y += data->vel.y;
            data->pos.z += data->vel.z;
            data->vel.y -= 0.1f;
            data->vel.x *= 0.995f;
            data->vel.z *= 0.9955f;
            distSq = data->pos.x * data->pos.x + data->pos.z * data->pos.z;
            angle = fn_1_sqrtf(distSq);
            h = (25.0f - angle) / 25.0f;
            h = eff->unk28 * h;
            if (h < 0.1f) {
                h = 0.1f;
            }
            if (data->pos.y < h) {
                data->vel.y *= -0.1f;
                data->pos.y = h;
                r = M744_RAND();
                angle = M_PI * (2.0f * M744_RAND());
                data->vel.x = r * sin(angle);
                data->vel.z = r * cos(angle);
                if (fabsf(data->vel.y) < 0.2f) {
                    data->time = 0;
                    if (eff->unk28 < 10.0f) {
                        eff->unk28 += 0.1f;
                    }
                }
            }
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

s16 fn_1_DD50(M744_EFFECT3 *eff)
{
    return eff->mdlId;
}

void fn_1_DD58(M744_EFFECT3 *eff, s16 on)
{
    eff->on = on;
}
