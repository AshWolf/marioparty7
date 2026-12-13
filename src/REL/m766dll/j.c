#include "REL/m766dll.h"

M766_EFFWORK lbl_1_data_588 = { 0, { 0xE0, 0xE0, 0xE0, 0x7F }, { 0x00, 0x00, 0x00, 0x7F }, { 0.0f, 2.0f, 1.0f }, { 0.95f, 0.99f, 0.95f }, 0.0f, 0.0f, 1.0f, -4.0f, 0.0f };
extern s16 lbl_1_bss_28[16];
extern M766_EFFWORK *lbl_1_bss_48;

void fn_1_12054(s16 cameraBit, HuVecF *pos)
{
    s16 i;
    float s;
    s = 4.5f;
    for (i = 0; i < 6; i++) {
        lbl_1_data_588.vel.x = s * (4.0 * sin(M_PI * (270.0f + 60.0f * i) / 180.0));
        lbl_1_data_588.vel.y = 2.0f;
        lbl_1_data_588.vel.z = s * (4.0 * cos(M_PI * (270.0f + 60.0f * i) / 180.0));
        fn_1_123BC(cameraBit, pos->x, pos->y, pos->z, 100.0f, &lbl_1_data_588);
    }
    for (i = 0; i < 6; i++) {
        lbl_1_data_588.vel.x = s * (3.95f * sin(M_PI * (270.0f + (30.0f + 60.0f * i)) / 180.0));
        lbl_1_data_588.vel.y = 2.0f;
        lbl_1_data_588.vel.z = s * (3.95f * cos(M_PI * (270.0f + (30.0f + 60.0f * i)) / 180.0));
        fn_1_123BC(cameraBit, pos->x, pos->y, pos->z, 90.0f, &lbl_1_data_588);
    }
}

s16 fn_1_123BC(s16 cameraBit, float x, float y, float z, float scale, M766_EFFWORK *param)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE *particle;
    s16 j;
    s16 i;
    s16 bit;
    s16 result;
    HU3D_MODEL *model;
    M766_EFFWORK *work;
    s16 mdlId;
    fn_1_12664();
    result = -1;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (!(bit & cameraBit)) {
            continue;
        }
        if (Hu3DCamera[i].fov == -1.0f) {
            continue;
        }
        mdlId = lbl_1_bss_28[i];
        if (mdlId == -1) {
            return -1;
        }
        model = &Hu3DData[mdlId];
        particle = model->hookData;
        work = particle->work;
        data = &particle->data[particle->emitCnt];
        for (j = particle->emitCnt; j < particle->maxCnt; j++, data++) {
            if (!data->scale) {
                break;
            }
        }
        if (j >= particle->maxCnt) {
            data = particle->data;
            for (j = 0; j < particle->maxCnt; j++, data++) {
                if (!data->scale) {
                    break;
                }
            }
        }
        if (j != particle->maxCnt) {
            work[j] = *param;
            data->cameraBit = cameraBit;
            data->pos.x = x;
            data->pos.y = y;
            data->pos.z = z;
            data->vel = param->vel;
            data->color.r = param->color.r;
            data->color.g = param->color.g;
            data->color.b = param->color.b;
            data->color.a = param->color.a;
            data->scaleBase = scale;
            data->scale = scale;
            data->time = 0;
            data->parManId = -1;
            particle->emitCnt = j;
            result = j;
        }
    }
    return result;
}

void fn_1_12664(void)
{
    ANIMDATA *anim = NULL;
    s16 i;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s16 j;
    void *file;
    for (i = 0; i < 16; i++) {
        if (Hu3DCamera[i].fov == -1.0f) {
            continue;
        }
        if (lbl_1_bss_28[i] != -1) {
            particle = Hu3DData[lbl_1_bss_28[i]].hookData;
            if (particle->anim) {
                anim = particle->anim;
            }
            continue;
        }
        if (!anim) {
            file = HuDataSelHeapReadNum(0x900030, HU_MEMNUM_OVL, HEAP_MODEL);
            anim = HuSprAnimRead(file);
        }
        lbl_1_bss_28[i] = Hu3DParticleCreate(anim, 150);
        Hu3DModelLayerSet(lbl_1_bss_28[i], 1);
        Hu3DParticleHookSet(lbl_1_bss_28[i], fn_1_12AF8);
        Hu3DModelCameraSet(lbl_1_bss_28[i], (u16)(1 << i));
        if (!lbl_1_bss_48) {
            lbl_1_bss_48 = HuMemDirectMallocNum(HEAP_HEAP, 150 * sizeof(M766_EFFWORK), HU_MEMNUM_OVL);
        }
        Hu3DParticleBlendModeSet(lbl_1_bss_28[i], 0);
        particle = Hu3DData[lbl_1_bss_28[i]].hookData;
        particle->emitCnt = 0;
        particle->work = lbl_1_bss_48;
        particle->count = 1;
        for (data = particle->data, j = 0; j < particle->maxCnt; j++, data++) {
            data->scale = 0.0f;
        }
    }
}

void fn_1_128D0(void)
{
    ANIMDATA *anim = NULL;
    s16 i;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s16 j;
    void *file;
    for (i = 0; i < 16; i++) {
        if (Hu3DCamera[i].fov == -1.0f) {
            continue;
        }
        if (lbl_1_bss_28[i] != -1) {
            continue;
        }
        if (!anim) {
            file = HuDataSelHeapReadNum(0x900030, HU_MEMNUM_OVL, HEAP_MODEL);
            anim = HuSprAnimRead(file);
        }
        lbl_1_bss_28[i] = Hu3DParticleCreate(anim, 150);
        Hu3DModelLayerSet(lbl_1_bss_28[i], 1);
        Hu3DParticleHookSet(lbl_1_bss_28[i], fn_1_12AF8);
        Hu3DModelCameraSet(lbl_1_bss_28[i], (u16)(1 << i));
        if (!lbl_1_bss_48) {
            lbl_1_bss_48 = HuMemDirectMallocNum(HEAP_HEAP, 150 * sizeof(M766_EFFWORK), HU_MEMNUM_OVL);
        }
        Hu3DParticleBlendModeSet(lbl_1_bss_28[i], 0);
        particle = Hu3DData[lbl_1_bss_28[i]].hookData;
        particle->emitCnt = 0;
        particle->work = lbl_1_bss_48;
        particle->count = 1;
        for (data = particle->data, j = 0; j < particle->maxCnt; j++, data++) {
            data->scale = 0.0f;
        }
    }
}

void fn_1_12AF8(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M766_EFFWORK *work = particle->work;
    HU3D_PARTICLE_DATA *data;
    s16 i;
    s16 c;
    if (particle->count == 0) {
        for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
            data->scale = 0.0f;
        }
    }
    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        if (data->scale) {
        data->vel.x *= work[i].decay.x;
        data->vel.y *= work[i].decay.y;
        data->vel.z *= work[i].decay.z;
        VECAdd(&data->vel, &data->pos, &data->pos);
        data->vel.y += work[i].gravity;
        c = data->color.r + work[i].colorSpeed * (work[i].colorEnd.r - work[i].color.r);
        if (c < 0) {
            c = 0;
        }
        else if (c > 255) {
            c = 255;
        }
        data->color.r = c;
        c = data->color.g + work[i].colorSpeed * (work[i].colorEnd.g - work[i].color.g);
        if (c < 0) {
            c = 0;
        }
        else if (c > 255) {
            c = 255;
        }
        data->color.g = c;
        c = data->color.b + work[i].colorSpeed * (work[i].colorEnd.b - work[i].color.b);
        if (c < 0) {
            c = 0;
        }
        else if (c > 255) {
            c = 255;
        }
        data->color.b = c;
        c = data->color.a + work[i].alphaSpeed;
        if (c < 1) {
            data->scale = 0.0f;
        }
        data->color.a = c;
        if (data->scale) {
            if (work[i].flag & 1) {
                data->scale = data->scaleBase * (((data->time + i) & 1) ? 1.0 : 0.5);
            }
            else {
                data->scale = data->scaleBase;
            }
            data->scaleBase += work[i].scaleSpeed;
            if (data->scaleBase <= 0.01f) {
                data->scale = 0.0f;
            }
        }
        data->time++;
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}
