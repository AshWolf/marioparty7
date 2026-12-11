#include "REL/m768dll.h"

M768_EFFWORK lbl_1_data_2B0 = { 0, { 0xE0, 0xE0, 0xE0, 0x7F }, { 0x00, 0x00, 0x00, 0x7F }, { 0.0f, 2.0f, 1.0f }, { 0.95f, 0.99f, 0.95f }, 0.0f, 0.0f, 1.0f, -4.0f, 0.0f };
s16 lbl_1_bss_10[16];
M768_EFFWORK *lbl_1_bss_30;

void fn_1_C948(void)
{
    s32 i;
    for (i = 0; i < 16; i++) {
        lbl_1_bss_10[i] = -1;
    }
    lbl_1_bss_30 = NULL;
}

void fn_1_C998(void)
{
    s32 i;
    if (lbl_1_bss_30) {
        HuMemDirectFree(lbl_1_bss_30);
        lbl_1_bss_30 = NULL;
    }
    for (i = 0; i < 16; i++) {
        lbl_1_bss_10[i] = -1;
    }
    lbl_1_bss_30 = NULL;
}

void fn_1_CA2C(s16 cameraBit, HuVecF *pos, s16 type)
{
    s16 i;
    float s;
    if (type == 0) {
        s = 4.5f;
        for (i = 0; i < 6; i++) {
            lbl_1_data_2B0.vel.x = s * (4.0 * sin(M_PI * (270.0f + 60.0f * i) / 180.0));
            lbl_1_data_2B0.vel.y = 2.0f;
            lbl_1_data_2B0.vel.z = s * (4.0 * cos(M_PI * (270.0f + 60.0f * i) / 180.0));
            fn_1_D0D8(cameraBit, pos->x, pos->y, pos->z, 100.0f, &lbl_1_data_2B0);
        }
        for (i = 0; i < 6; i++) {
            lbl_1_data_2B0.vel.x = s * (3.95f * sin(M_PI * (270.0f + (30.0f + 60.0f * i)) / 180.0));
            lbl_1_data_2B0.vel.y = 2.0f;
            lbl_1_data_2B0.vel.z = s * (3.95f * cos(M_PI * (270.0f + (30.0f + 60.0f * i)) / 180.0));
            fn_1_D0D8(cameraBit, pos->x, pos->y, pos->z, 90.0f, &lbl_1_data_2B0);
        }
    }
    else if (type == 1) {
        s = 1.0f;
        for (i = 0; i < 6; i++) {
            lbl_1_data_2B0.vel.x = s * (4.0 * sin(M_PI * (270.0f + 60.0f * i) / 180.0));
            lbl_1_data_2B0.vel.y = 2.0f;
            lbl_1_data_2B0.vel.z = s * (4.0 * cos(M_PI * (270.0f + 60.0f * i) / 180.0));
            fn_1_D0D8(cameraBit, pos->x, pos->y, pos->z, 80.0f, &lbl_1_data_2B0);
        }
        for (i = 0; i < 6; i++) {
            lbl_1_data_2B0.vel.x = s * (3.95f * sin(M_PI * (270.0f + (30.0f + 60.0f * i)) / 180.0));
            lbl_1_data_2B0.vel.y = 2.5f;
            lbl_1_data_2B0.vel.z = s * (3.95f * cos(M_PI * (270.0f + (30.0f + 60.0f * i)) / 180.0));
            fn_1_D0D8(cameraBit, pos->x, pos->y, pos->z, 70.0f, &lbl_1_data_2B0);
        }
    }
}

s16 fn_1_D0D8(s16 cameraBit, float x, float y, float z, float scale, M768_EFFWORK *param)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE *particle;
    s16 j;
    s16 i;
    s16 bit;
    s16 result;
    HU3D_MODEL *model;
    M768_EFFWORK *work;
    s16 mdlId;
    fn_1_D380();
    result = -1;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (!(bit & cameraBit)) {
            continue;
        }
        if (Hu3DCamera[i].fov == -1.0f) {
            continue;
        }
        mdlId = lbl_1_bss_10[i];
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

void fn_1_D380(void)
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
        if (lbl_1_bss_10[i] != -1) {
            particle = Hu3DData[lbl_1_bss_10[i]].hookData;
            if (particle->anim) {
                anim = particle->anim;
            }
            continue;
        }
        if (!anim) {
            file = HuDataSelHeapReadNum(0x92002A, HU_MEMNUM_OVL, HEAP_MODEL);
            anim = HuSprAnimRead(file);
        }
        lbl_1_bss_10[i] = Hu3DParticleCreate(anim, 150);
        Hu3DModelLayerSet(lbl_1_bss_10[i], 1);
        Hu3DParticleHookSet(lbl_1_bss_10[i], fn_1_D814);
        Hu3DModelCameraSet(lbl_1_bss_10[i], (u16)(1 << i));
        if (!lbl_1_bss_30) {
            lbl_1_bss_30 = HuMemDirectMallocNum(HEAP_HEAP, 150 * sizeof(M768_EFFWORK), HU_MEMNUM_OVL);
        }
        Hu3DParticleBlendModeSet(lbl_1_bss_10[i], 0);
        particle = Hu3DData[lbl_1_bss_10[i]].hookData;
        particle->emitCnt = 0;
        particle->work = lbl_1_bss_30;
        particle->count = 1;
        for (data = particle->data, j = 0; j < particle->maxCnt; j++, data++) {
            data->scale = 0.0f;
        }
    }
}

void fn_1_D5EC(void)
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
        if (lbl_1_bss_10[i] != -1) {
            continue;
        }
        if (!anim) {
            file = HuDataSelHeapReadNum(0x92002A, HU_MEMNUM_OVL, HEAP_MODEL);
            anim = HuSprAnimRead(file);
        }
        lbl_1_bss_10[i] = Hu3DParticleCreate(anim, 150);
        Hu3DModelLayerSet(lbl_1_bss_10[i], 1);
        Hu3DParticleHookSet(lbl_1_bss_10[i], fn_1_D814);
        Hu3DModelCameraSet(lbl_1_bss_10[i], (u16)(1 << i));
        if (!lbl_1_bss_30) {
            lbl_1_bss_30 = HuMemDirectMallocNum(HEAP_HEAP, 150 * sizeof(M768_EFFWORK), HU_MEMNUM_OVL);
        }
        Hu3DParticleBlendModeSet(lbl_1_bss_10[i], 0);
        particle = Hu3DData[lbl_1_bss_10[i]].hookData;
        particle->emitCnt = 0;
        particle->work = lbl_1_bss_30;
        particle->count = 1;
        for (data = particle->data, j = 0; j < particle->maxCnt; j++, data++) {
            data->scale = 0.0f;
        }
    }
}

void fn_1_D814(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M768_EFFWORK *work = particle->work;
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
