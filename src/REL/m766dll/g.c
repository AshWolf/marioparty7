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

#define M766_ANGLE(x, z) (180.0 * (atan2((x), (z)) / M_PI))
#define M766_WRAPD(x, z) ((M766_ANGLE(x, z) > 180.0) ? (M766_ANGLE(x, z) - 360.0) : ((M766_ANGLE(x, z) <= -180.0) ? (360.0 + M766_ANGLE(x, z)) : M766_ANGLE(x, z)))
#define M766_WRAPF(a) (((a) > 180.0f) ? ((a) - 360.0f) : (((a) <= -180.0f) ? (360.0f + (a)) : (a)))
#define M766_ABS(x) (((x) >= 0.0f) ? (x) : -(x))

void fn_1_A584(M766_EFFOBJ *obj)
{
    M766_EFFECT *effect;
    M766_WORK *work;
    M766_CAMERA *camera;
    M766_PLAYER *player;
    M766_EFFOBJ *other;
    M766_EFFOBJ *cur;
    HSF_MATERIAL *matA;
    HSF_MATERIAL *matB;
    s32 i;
    s32 iA;
    s32 iB;
    s32 numA;
    s32 numB;
    s32 seNo;
    s16 mdlIdA;
    s16 mdlIdB;
    s16 mdlId;
    float t;
    float dist;
    float minDist;
    float ang;
    HuVecF center;
    HuVecF dir;
    HuVecF target;
    HuVecF pos;
    HuVecF scr;

    effect = obj->effect;
    work = effect->work;
    camera = &work->camera;
    player = &work->player[0];
    if (!obj->unk14) {
        obj->mode = 0;
        obj->time = 0;
        Hu3DModelAttrSet(obj->mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(obj->mdlId2, HU3D_ATTR_DISPOFF);
        return;
    }
    Hu3DModelAttrReset(obj->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(obj->mdlId2, HU3D_ATTR_DISPOFF);
    center = (HuVecF) { 0.0f, 0.0f, 0.0f };
    VECSubtract(&obj->pos, &center, &dir);
    dir.y = 0.0f;
    dist = VECMag(&dir);
    if (dist != 0.0f) {
        VECNormalize(&dir, &dir);
        obj->unk5C = M766_WRAPD(dir.x, dir.z);
    }
    else {
        obj->unk5C = 0.0f;
    }
    if (obj->mode >= 60) {
        other = 0;
        minDist = 99999.99f;
        for (i = 0; i < 16; i++) {
            cur = &effect->obj[i];
            if (cur != obj && cur->unk14) {
                VECSubtract(&obj->pos, &cur->pos, &dir);
                dir.y = 0.0f;
                dist = VECMag(&dir);
                if (dist < minDist) {
                    other = cur;
                    minDist = dist;
                }
            }
        }
    }
    pos = obj->pos;
    switch (obj->mode) {
        case 0:
            Hu3DModelAttrSet(obj->mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(obj->mdlId2, HU3D_ATTR_DISPOFF);
            obj->unk14 = 0;
            break;
        case 10:
            obj->unk62 = 2;
            obj->unk64 = 1;
            t = (work->unkF50 % 300) / 300.0f;
            t = 0.5 * (1.0 + sin((M_PI * (360.0f * t)) / 180.0));
            dist = 250.0f + (300.0f * t);
            t = (effect->unk14 % 480) / 480.0f;
            ang = M766_WRAPF((360.0f * t) + (22.5f * obj->no));
            dir.x = dist * sin((M_PI * ang) / 180.0);
            dir.y = 0.0f;
            dir.z = dist * cos((M_PI * ang) / 180.0);
            VECAdd(&dir, &center, &pos);
            break;
        case 20:
            obj->unk62 = 2;
            obj->unk64 = 1;
            t = (work->unkF50 % 240) / 240.0f;
            t = 0.5 * (1.0 + sin((M_PI * (360.0f * t)) / 180.0));
            dist = 250.0f + (300.0f * t);
            t = (effect->unk14 % 480) / 480.0f;
            ang = M766_WRAPF((360.0f * t) + (22.5f * obj->no));
            dir.x = dist * sin((M_PI * ang) / 180.0);
            dir.y = 0.0f;
            dir.z = dist * cos((M_PI * ang) / 180.0);
            VECAdd(&dir, &center, &pos);
            break;
        case 30:
            obj->unk62 = 2;
            obj->unk64 = 1;
            t = (effect->unk20 + 30) / 60.0f;
            dist = 250.0f + (300.0f * t);
            t = (effect->unk14 % 480) / 480.0f;
            ang = M766_WRAPF((360.0f * t) + (22.5f * obj->no));
            dir.x = dist * sin((M_PI * ang) / 180.0);
            dir.y = 0.0f;
            dir.z = dist * cos((M_PI * ang) / 180.0);
            VECAdd(&dir, &center, &pos);
            break;
        case 40:
            obj->unk68 = 0;
            if (obj->b != 0) {
                obj->b->unk8 = 0;
                obj->b = 0;
            }
            obj->unk62 = 5;
            obj->unk64 = 0;
            if (obj->time == 0 && player->unk70 == 0) {
                seNo = fn_1_5EC(0x6EF);
                Hu3D3Dto2D(&obj->pos, camera->cameraBit, &scr);
                fn_1_81C(seNo, &(HuVecF) { scr.x, scr.y, scr.z }, 0, 1);
            }
            if (obj->no == effect->unkD00 && effect->sub.mode == 0) {
                effect->sub.pos = obj->pos;
                effect->sub.mode = 10;
                player->unk70 = 1;
            }
            t = obj->time / 15.0f;
            t = 0.3f + (0.7f * t);
            mdlIdA = obj->mdlId2;
            matA = Hu3DData[mdlIdA].hsf->material;
            numA = Hu3DData[mdlIdA].hsf->materialNum;
            for (iA = 0; iA < numA; matA++, iA++) {
                matA->color[0] = matA->color[1] = matA->color[2] = 0xFF;
                matA->invAlpha = t;
            }
            pos = obj->pos;
            if (obj->time > 15) {
                obj->unk14 = 0;
                Hu3DModelAttrSet(obj->mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(obj->mdlId2, HU3D_ATTR_DISPOFF);
                mdlIdB = obj->mdlId2;
                matB = Hu3DData[mdlIdB].hsf->material;
                numB = Hu3DData[mdlIdB].hsf->materialNum;
                for (iB = 0; iB < numB; matB++, iB++) {
                    matB->color[0] = matB->color[1] = matB->color[2] = 0xFF;
                    matB->invAlpha = 0.3f;
                }
                return;
            }
            break;
        case 50:
            t = (work->unkF50 % 300) / 300.0f;
            t = 0.5 * (1.0 + sin((M_PI * (360.0f * t)) / 180.0));
            dist = 250.0f + (300.0f * t);
            t = (effect->unk14 % 480) / 480.0f;
            ang = M766_WRAPF((360.0f * t) + (22.5f * obj->no));
            dir.x = dist * sin((M_PI * ang) / 180.0);
            dir.y = 0.0f;
            dir.z = dist * cos((M_PI * ang) / 180.0);
            VECAdd(&dir, &center, &target);
            VECSubtract(&target, &obj->pos, &dir);
            dir.y = 0.0f;
            dist = VECMag(&dir);
            if (dist != 0.0f) {
                VECNormalize(&dir, &dir);
            }
            if (dist > 25.0f) {
                obj->unk62 = 2;
                obj->unk64 = 1;
                obj->unk30 = 0;
                VECScale(&dir, &dir, 20.0f);
                VECAdd(&obj->pos, &dir, &obj->pos);
                VECNormalize(&dir, &dir);
                ang = M766_WRAPD(dir.x, dir.z);
            }
            else {
                obj->pos = target;
                obj->unk62 = 0;
                obj->unk64 = 1;
                obj->unk30 = 1;
            }
            if (obj->pos.x > 600.0f) {
                obj->pos.z = 0.0f;
            }
            pos = obj->pos;
            break;
        case 60:
            obj->unk30 = 0;
            obj->unk62 = 2;
            obj->unk64 = 1;
            if (obj->pos.x < 0.0f) {
                target = (HuVecF) { -550.0f, 0.0f, 0.0f };
                ang = -90.0f;
            }
            else {
                target = (HuVecF) { 550.0f, 0.0f, 0.0f };
                ang = 90.0f;
            }
            VECSubtract(&target, &obj->pos, &dir);
            dir.y = 0.0f;
            dist = VECMag(&dir);
            if (dist < 30.0f) {
                obj->mode = 65;
                obj->time = 0;
            }
            else {
                VECNormalize(&dir, &dir);
                VECScale(&dir, &dir, 15.0f);
                VECAdd(&obj->pos, &dir, &pos);
                obj->pos = pos;
            }
            break;
        case 61:
            ang = obj->rot.y;
            obj->unk62 = 0;
            obj->unk64 = 1;
            if (obj->time > obj->unkC) {
                obj->mode = 60;
                obj->time = 0;
            }
        case 65:
            obj->unk62 = 2;
            obj->unk64 = 1;
            if (other != 0 && minDist < 80.0f && M766_ABS(other->pos.x) > M766_ABS(obj->pos.x)) {
                obj->mode = 66;
                obj->time = 0;
                obj->unkC = (frand() % 5) + 5;
                break;
            }
            if (obj->pos.x < 0.0f) {
                target = (HuVecF) { -800.0f, 0.0f, 0.0f };
                ang = -90.0f;
            }
            else {
                target = (HuVecF) { 800.0f, 0.0f, 0.0f };
                ang = 90.0f;
            }
            VECSubtract(&target, &obj->pos, &dir);
            dir.y = 0.0f;
            dist = VECMag(&dir);
            if (dist < 30.0f) {
                obj->unk14 = 0;
                obj->mode = 67;
                obj->time = 0;
            }
            else {
                VECNormalize(&dir, &dir);
                VECScale(&dir, &dir, 15.0f);
                VECAdd(&obj->pos, &dir, &pos);
                obj->pos = pos;
            }
            break;
        case 66:
            ang = obj->rot.y;
            obj->unk62 = 0;
            obj->unk64 = 1;
            if (obj->time > obj->unkC) {
                obj->mode = 65;
                obj->time = 0;
            }
            break;
        case 70:
            ang = obj->rot.y;
            break;
    }
    if (obj->unk30) {
        obj->unk62 = 0;
        obj->unk64 = 1;
    }
    fn_1_C644(obj);
    VECSubtract(&pos, &obj->pos, &dir);
    dist = VECMag(&dir);
    VECScale(&dir, &dir, 0.1f);
    VECAdd(&obj->pos, &dir, &obj->pos);
    obj->rot.y = M766_WRAPF(obj->rot.y + (0.1f * M766_WRAPF(ang - obj->rot.y)));
    if (obj->unk10 == 0 && obj->mode != 0) {
        obj->pos = pos;
        obj->rot.y = ang;
    }
    mdlId = obj->mdlId;
    if ((s16)obj->unk60 != obj->unk62 && Hu3DMotionShiftIDGet(mdlId) < 0) {
        obj->unk60 = obj->unk62;
        Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionShiftSet(mdlId, obj->motId[obj->unk60], 0.0f, 4.0f, obj->unk64 ? HU3D_MOTATTR_LOOP : HU3D_MOTATTR_NONE);
    }
    if (obj->b != 0) {
        obj->b->pos = obj->pos;
        obj->b->unk2C = obj->unk5C;
    }
    Hu3DModelPosSetV(mdlId, &obj->pos);
    Hu3DModelRotSetV(mdlId, &obj->rot);
    Hu3DModelPosSet(obj->mdlId2, obj->pos.x, 5.0f, obj->pos.z);
    obj->unk10 = obj->mode;
    obj->time++;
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
