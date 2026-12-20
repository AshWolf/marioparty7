#include "REL/m750dll.h"

/* The sparkles: two particle models (one added, one blended) that the card table spawns
 * when cards match. Each sparkle fades from one colour of its set to the other. */

/* Per colour set: the start colour, the end colour and how fast it turns. */
const M750_SPARKCOLOR lbl_1_rodata_AC8[6] = {
    { { 0xFF, 0x00, 0x00, 0xFF }, { 0xFF, 0x00, 0x00, 0xFF }, 0.02f },
    { { 0x00, 0xFF, 0x00, 0xFF }, { 0x00, 0xFF, 0x00, 0xFF }, 0.02f },
    { { 0x00, 0x00, 0xFF, 0xFF }, { 0x00, 0x00, 0xFF, 0xFF }, 0.02f },
    { { 0xFF, 0x80, 0x80, 0x80 }, { 0xFF, 0x00, 0x00, 0x80 }, 0.01f },
    { { 0x80, 0xFF, 0x80, 0x80 }, { 0x00, 0xFF, 0x00, 0x80 }, 0.01f },
    { { 0x80, 0x80, 0xFF, 0x80 }, { 0x00, 0x00, 0xFF, 0x80 }, 0.01f },
};

M750_VTBL lbl_1_data_740 = { NULL, NULL, { fn_1_F3B8 } };

M750_SPARK *fn_1_EF3C(M750_SPARK *this)
{
    fn_1_2FC(&this->base, 0x69, 0, 0);
    this->base.vtbl = &lbl_1_data_740;
    memset(&this->anim, 0, 0x14);
    fn_1_F044(this);
    return this;
}

M750_SPARK *fn_1_EFA0(M750_SPARK *this, s16 del)
{
    s32 i;

    if (this) {
        this->base.vtbl = &lbl_1_data_740;
        for (i = 0; i < 2; i++) {
            this->part[i].particle->work = NULL;
            Hu3DModelKill(this->part[i].mdlId);
        }
        fn_1_3B4(&this->base, 0);
        if (del > 0) {
            fn_1_4E58(this);
        }
    }
    return this;
}

static inline ANIMDATA *M750_GameAnimGet(M750_GAME *game, s32 no)
{
    return game->anim[no];
}

void fn_1_F044(M750_SPARK *this)
{
    s16 mdlId;
    s32 i;
    HU3D_PARTICLE *particle;

    this->anim = M750_GameAnimGet(lbl_1_bss_0.game, 0);
    for (i = 0; i < 2; i++) {
        mdlId = Hu3DParticleCreate(this->anim, 0x400);
        particle = Hu3DData[mdlId].hookData;
        particle->work = this;
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelLayerSet(mdlId, 3);
        Hu3DModelCameraSet(mdlId, 1);
        Hu3DParticleScaleSet(mdlId, 0.0f);
        Hu3DParticleTPLvlSet(mdlId, 0.0f);
        switch (i) {
            case 0:
                Hu3DParticleBlendModeSet(mdlId, 1);
                Hu3DParticleHookSet(mdlId, fn_1_F3BC);
                break;
            case 1:
                Hu3DParticleBlendModeSet(mdlId, 0);
                Hu3DParticleHookSet(mdlId, fn_1_F804);
                break;
        }
        this->part[i].mdlId = mdlId;
        this->part[i].particle = particle;
    }
}

/* Spawns one sparkle in each particle model at pos, moving at vel. */
void fn_1_F1A8(M750_SPARK *this, HuVecF *pos, HuVecF *vel, float scale)
{
    HU3D_PARTICLE_DATA *data;
    s32 i;
    s32 next;
    s32 n;
    float size;
    float scaleTbl[2] = { 1.0f, 0.5f };

    for (i = 0; i < 2; i++) {
        data = this->part[i].particle->data;
        next = this->part[i].next;
        for (n = next; n > 0; n--) {
            data++;
        }
        size = scale * scaleTbl[i];
        data->pos.x = pos->x;
        data->pos.y = pos->y;
        data->pos.z = pos->z;
        data->vel.x = vel->x;
        data->vel.y = vel->y;
        data->vel.z = vel->z;
        data->scale = 0.8f * size + (1.2f * size - 0.8f * size) * frandf();
        data->time = i * 3 + frand() % 3;
        data->parManId = 0;
        data->color.r = lbl_1_rodata_AC8[data->time].start.r;
        data->color.g = lbl_1_rodata_AC8[data->time].start.g;
        data->color.b = lbl_1_rodata_AC8[data->time].start.b;
        data->color.a = lbl_1_rodata_AC8[data->time].start.a;
        data->speedDecay = pos->x;
        data->scaleBase = data->scale;
        next++;
        next &= 0x3FF;
        this->part[i].next = (s16)next;
    }
}

void fn_1_F3B8(M750_SPARK *this) { }

/* The added sparkles: they slow down, turn from the start colour to the end one, fade out
 * and grow. */
void fn_1_F3BC(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s16 value;
    HU3D_PARTICLE_DATA *data0;
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];

    if (particle->count == 0) {
        for (data0 = particle->data; data0 != end; data0++) {
            data0->scale = 0.0f;
        }
    }
    for (data = particle->data; data != end; data++) {
        if (data->scale <= 0.0f) {
            continue;
        }
        data->vel.x *= 0.95f;
        data->vel.y *= 0.95f;
        data->vel.z *= 0.95f;
        PSVECAdd(&data->vel, &data->pos, &data->pos);
        value = data->color.r + lbl_1_rodata_AC8[data->time].speed * (lbl_1_rodata_AC8[data->time].end.r - lbl_1_rodata_AC8[data->time].start.r);
        if (value < 0) {
            value = 0;
        }
        else if (value > 255) {
            value = 255;
        }
        data->color.r = value;
        value = data->color.g + lbl_1_rodata_AC8[data->time].speed * (lbl_1_rodata_AC8[data->time].end.g - lbl_1_rodata_AC8[data->time].start.g);
        if (value < 0) {
            value = 0;
        }
        else if (value > 255) {
            value = 255;
        }
        data->color.g = value;
        value = data->color.b + lbl_1_rodata_AC8[data->time].speed * (lbl_1_rodata_AC8[data->time].end.b - lbl_1_rodata_AC8[data->time].start.b);
        if (value < 0) {
            value = 0;
        }
        else if (value > 255) {
            value = 255;
        }
        data->color.b = value;
        value = fn_1_25EC(255.0f, 0.0f, ++data->parManId, 60);
        if (value < 1) {
            data->scale = 0.0f;
        }
        data->color.a = value;
        if (data->scale) {
            data->scale = data->scaleBase;
            data->scaleBase += 0.01f;
            if (data->scaleBase <= 0.01f) {
                data->scale = 0.0f;
            }
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

/* The blended sparkles: like fn_1_F3BC, from the end colour back to the start one. */
void fn_1_F804(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s16 value;
    HU3D_PARTICLE_DATA *data0;
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];

    if (particle->count == 0) {
        for (data0 = particle->data; data0 != end; data0++) {
            data0->scale = 0.0f;
        }
    }
    for (data = particle->data; data != end; data++) {
        if (data->scale <= 0.0f) {
            continue;
        }
        data->vel.x *= 0.95f;
        data->vel.y *= 0.95f;
        data->vel.z *= 0.95f;
        PSVECAdd(&data->vel, &data->pos, &data->pos);
        value = data->color.r + lbl_1_rodata_AC8[data->time].speed * (lbl_1_rodata_AC8[data->time].start.r - lbl_1_rodata_AC8[data->time].end.r);
        if (value < 0) {
            value = 0;
        }
        else if (value > 255) {
            value = 255;
        }
        data->color.r = value;
        value = data->color.g + lbl_1_rodata_AC8[data->time].speed * (lbl_1_rodata_AC8[data->time].start.g - lbl_1_rodata_AC8[data->time].end.g);
        if (value < 0) {
            value = 0;
        }
        else if (value > 255) {
            value = 255;
        }
        data->color.g = value;
        value = data->color.b + lbl_1_rodata_AC8[data->time].speed * (lbl_1_rodata_AC8[data->time].start.b - lbl_1_rodata_AC8[data->time].end.b);
        if (value < 0) {
            value = 0;
        }
        else if (value > 255) {
            value = 255;
        }
        data->color.b = value;
        value = fn_1_25EC(255.0f, 0.0f, ++data->parManId, 60);
        if (value < 1) {
            data->scale = 0.0f;
        }
        data->color.a = value;
        if (data->scale) {
            data->scale = data->scaleBase;
            data->scaleBase += 0.01f;
            if (data->scaleBase <= 0.01f) {
                data->scale = 0.0f;
            }
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}
