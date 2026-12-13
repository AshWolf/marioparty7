#include "REL/nomath.h"
#include "REL/m766dll.h"

u32 lbl_1_data_2F0[9] = { 0x900019, 0x90001A, 0x90001B, 0x90001C, 0x90001D, 0x90001E, 0x90001F, 0x900020, 0x900021 };

void fn_1_C86C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);

void fn_1_A1F4(M766_EFFOBJ *obj, s16 no, M766_EFFECT *effect)
{
    M766_EFFECT *e = effect;
    M766_WORK *work = e->work;
    M766_CAMERA *camera = &work->camera;
    HU3D_MODELID mdlId;
    s32 i;
    HSF_MATERIAL *mat;
    s32 matNum;
    s32 j;
    memset(obj, 0, sizeof(M766_EFFOBJ));
    obj->effect = effect;
    obj->no = no;
    obj->mdlId = mdlId = (no == 0) ? Hu3DModelCreateData(0x900018) : Hu3DModelLink(e->obj[0].mdlId);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, camera->cameraBit);
    Hu3DModelLayerSet(mdlId, 1);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 9; i++) {
        obj->motId[i] = (no == 0) ? Hu3DJointMotionData(mdlId, lbl_1_data_2F0[i]) : e->obj[0].motId[i];
    }
    Hu3DMotionSet(mdlId, obj->motId[0]);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    obj->unk60 = obj->unk62 = 0;
    obj->unk64 = 1;
    obj->mdlId2 = mdlId = (no == 0) ? Hu3DModelCreateData(0x900023) : Hu3DModelLink(e->obj[0].mdlId2);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, camera->cameraBit);
    Hu3DModelLayerSet(mdlId, 1);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    mat = Hu3DData[mdlId].hsf->material;
    matNum = Hu3DData[mdlId].hsf->materialNum;
    for (j = 0; j < matNum; mat++, j++) {
        mat->color[0] = mat->color[1] = mat->color[2] = 0xFF;
        mat->invAlpha = 0.3f;
    }
    obj->unk14 = 1;
    obj->mode = 70;
    obj->unk10 = 0;
    obj->unk30 = 1;
}

void fn_1_A504(M766_EFFOBJ *obj)
{
    s32 i;
    Hu3DModelKill(obj->mdlId2);
    if (obj->no == 0) {
        for (i = 0; i < 9; i++) {
            Hu3DMotionKill(obj->motId[i]);
        }
    }
    Hu3DModelKill(obj->mdlId);
    memset(obj, 0, sizeof(M766_EFFOBJ));
}

void fn_1_C644(M766_EFFOBJ *obj)
{
    M766_EFFECT *effect = obj->effect;
    M766_WORK *work = effect->work;
    M766_PLAYER *player = &work->player[0];
    M766_EFFB *b;
    if (obj->unk30 || (obj->mode != 10 && obj->mode != 20 && obj->mode != 30)) {
        if (obj->b) {
            obj->b->unk8 = 0;
            obj->b = NULL;
        }
        obj->bMode = 0;
        obj->bTime = 0;
        return;
    }
    switch (obj->bMode) {
        case 0:
            if (obj->unk68) {
                obj->bTime = 0;
                obj->bMode++;
            }
            break;
        case 1:
            obj->unk62 = 6;
            obj->unk64 = 1;
            if (obj->bTime > 30) {
                b = fn_1_3130(effect, obj);
                if (!b) {
                    obj->bTime = 0;
                    obj->bMode = 0;
                }
                else {
                    obj->b = b;
                    obj->bTime = 0;
                    obj->bMode++;
                }
            }
            break;
        case 2:
            if (!obj->b) {
                obj->bTime = 0;
                obj->bMode = 0;
            }
            else {
                obj->unk62 = 7;
                obj->unk64 = 1;
                if (!obj->unk68) {
                    obj->b->unk8 = 0;
                    obj->bMode++;
                    obj->bTime = 0;
                }
            }
            break;
        case 3:
            if (!obj->b) {
                obj->bTime = 0;
                obj->bMode = 0;
            }
            else if (obj->bTime > 60) {
                obj->unk62 = 2;
                obj->unk64 = 1;
                obj->bMode = 0;
                obj->bTime = 0;
                obj->b = NULL;
            }
            break;
    }
    obj->bTime++;
}

void fn_1_C86C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particle->data;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_C8AC(M766_EFFB *b, M766_EFFECT *effect)
{
    s32 i;
    M766_EFFECT *e = effect;
    M766_WORK *work = e->work;
    M766_CAMERA *camera = &work->camera;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s16 mdlId;
    memset(b, 0, sizeof(M766_EFFB));
    b->effect = effect;
    b->unk8 = 0;
    b->unkC = 0;
    b->unk14 = 0;
    b->unk18 = 0;
    b->mdlId = mdlId = Hu3DParticleCreate(e->anim, 12);
    Hu3DModelLayerSet(mdlId, 2);
    Hu3DModelCameraSet(mdlId, camera->cameraBit);
    Hu3DParticleHookSet(mdlId, fn_1_C86C);
    Hu3DParticleBlendModeSet(mdlId, 1);
    Hu3DParticleAnimModeSet(mdlId, 0);
    particle = Hu3DData[mdlId].hookData;
    particle->emitCnt = 0;
    particle->work = NULL;
    particle->count = 1;
    for (data = particle->data, i = 0; i < particle->maxCnt; data++, i++) {
        b->cnt[i] = 0;
        data->cameraBit = camera->cameraBit;
        data->scale = 0.0f;
    }
}

void fn_1_C9F8(M766_EFFB *b)
{
    memset(b, 0, sizeof(M766_EFFB));
}

void fn_1_CA28(M766_EFFB *b)
{
    M766_EFFECT *effect = b->effect;
    M766_WORK *work = effect->work;
    M766_PLAYER *player = &work->player[0];
    M766_STAGE *stage = &work->stage;
    M766_CAMERA *camera = &work->camera;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 i;
    s16 mdlId;
    s16 num;
    s32 emit;
    float t;
    float dist;
    HuVecF pos;
    HuVecF dir;
    b->unk48 = 0;
    if (b->unk14 && !b->unk18) {
        b->unk18 = 1;
    }
    else if (!b->unk14 && b->unk18) {
        particle = Hu3DData[b->mdlId].hookData;
        for (data = particle->data, i = 0; i < particle->maxCnt; data++, i++) {
            data->scale = 0.0f;
        }
        b->unk18 = 0;
    }
    if (!b->unk18) {
        return;
    }
    if (b->unk10) {
        return;
    }
    if (!b->unkC) {
        if (b->unk8) {
            b->unkC = 1;
        }
        else {
            return;
        }
    }
    mdlId = b->mdlId;
    particle = Hu3DData[mdlId].hookData;
    data = particle->data;
    emit = 0;
    num = 0;
    for (i = 0; i < particle->maxCnt; data++, i++) {
        if (b->cnt[i] != 0) {
            t = b->cnt[i] / 30.0f;
            pos.x = b->pos.x + (30.0f + 100.0f * t) * sin(M_PI * b->unk2C / 180.0);
            pos.y = 40.0f + b->pos.y + 10.0f * ((1.0f - t) * (1.0f - t));
            pos.z = b->pos.z + (30.0f + 100.0f * t) * cos(M_PI * b->unk2C / 180.0);
            data->cameraBit = camera->cameraBit;
            data->scale = 20.0f + 60.0f * (t * t) + 10.0f * ((frand() % 10000) / 10000.0f);
            data->color.r = 96.0f + 32.0f * (1.0f - t);
            data->color.g = 64.0f + 64.0f * (1.0f - t);
            data->color.b = 64.0f + 64.0f * (1.0f - t);
            data->color.a = 255;
            data->pos.x = pos.x;
            data->pos.y = pos.y;
            data->pos.z = pos.z;
            pos.y = b->pos.y;
            PSVECSubtract(player->pos, &pos, &dir);
            dist = PSVECMag(&dir);
            if (dist < 40.0f) {
                b->cnt[i] = 30;
                data->color.r = data->color.g = data->color.b = 0;
                data->scale = 0.0f;
            }
            if (b->cnt[i]++ > 30) {
                b->cnt[i] = 0;
                data->scale = 0.0f;
            }
            num++;
        }
        else {
            if (b->unk8 && !emit && b->time % 3 == 0) {
                b->cnt[i] = 1;
                emit = 1;
            }
            data->scale = 0.0f;
        }
    }
    if (num) {
        fn_1_CFE0(b);
    }
    b->unk48 = num;
    if (!num && !b->unk8 && b->unkC) {
        b->unkC = 0;
    }
    b->time++;
}

void fn_1_CFE0(M766_EFFB *b)
{
    M766_EFFECT *effect = b->effect;
    M766_WORK *work = effect->work;
    M766_PLAYER *player = &work->player[0];
    HuVecF diff;
    HuVecF norm;
    HuVecF dir;
    float dist;
    float dot;
    if (player->unk68 == 0) {
        PSVECSubtract(player->unk60, &b->pos, &diff);
        dist = PSVECMag(&diff);
        if (dist < 170.0f) {
            if (!diff.x && !diff.z) {
                diff.z = 1.0f;
            }
            PSVECNormalize(&diff, &norm);
            dir.x = sin(M_PI * b->unk2C / 180.0);
            dir.y = 0.0f;
            dir.z = cos(M_PI * b->unk2C / 180.0);
            dot = PSVECDotProduct(&norm, &dir);
            if (dot >= cos(0.5235987755982988) && player->mode == 0 && player->unk68 == 0) {
                player->time = 0;
                player->subMode = 0;
                player->modeTime = 0;
                player->mode = 10;
            }
        }
    }
}

void fn_1_D1A8(M766_PAD *pad, M766_PLAYER *player)
{
    M766_PLAYER *pl = player;
    memset(pad, 0, 0x48);
    pad->player = player;
    pad->type = GwPlayerConf[pl->no].type;
    pad->dif = (GwPlayerConf[pl->no].comDif == 3) ? 0 : (GwPlayerConf[pl->no].comDif == 2) ? 1 : (GwPlayerConf[pl->no].comDif == 1) ? 2 : 3;
}

void fn_1_D29C(void *pad)
{
    memset(pad, 0, 0x48);
}
