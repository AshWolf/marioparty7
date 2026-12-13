#include "REL/nomath.h"
#include "REL/m767dll.h"

extern HuVecF lbl_1_bss_10;

void fn_1_1B18(M767_STAGE *stage, M767_WORK *work)
{
    M767_WORK *w = work;
    M767_MODEL *model = &w->model;
    M767_CAMERA *camera = &w->camera;
    HU3D_MODELID mdlId;
    s32 i;
    s32 j;
    s16 k;
    s16 tmp;
    s16 order[5];
    memset(stage, 0, sizeof(M767_STAGE));
    stage->work = work;
    mdlId = Hu3DModelCreateData(0x910000);
    stage->mdlId0 = mdlId;
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    mdlId = Hu3DModelCreateData(0x910001);
    stage->mdlId1 = mdlId;
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelShadowMapSet(mdlId);
    for (i = 0; i < 2; i++) {
        mdlId = (i == 0) ? Hu3DModelCreateData(0x910002) : Hu3DModelLink(stage->mdlId2[0]);
        stage->mdlId2[i] = mdlId;
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DMotionSpeedSet(mdlId, 0.0f);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
    }
    Hu3DMotionTimeSet(stage->mdlId2[0], 0.0f);
    Hu3DMotionTimeSet(stage->mdlId2[1], 0.0f);
    Hu3DModelRotSet(stage->mdlId2[1], 0.0f, 180.0f, 0.0f);
    fn_1_2088(&stage->sub, stage);
    stage->sub.unk8 = 0;
    for (i = 0; i < 5; i++) {
        order[i] = i;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            k = frand() % 5;
            tmp = order[j];
            order[j] = order[k];
            order[k] = tmp;
        }
    }
    for (i = 0; i < 5; i++) {
        fn_1_9E68(&stage->obj[i], stage, i);
        stage->obj[i].no = order[i];
    }
}

void fn_1_1F4C(M767_STAGE *stage)
{
    s32 i;
    for (i = 0; i < 5; i++) {
        fn_1_A1FC(&stage->obj[i]);
    }
    fn_1_22A8(&stage->sub);
    for (i = 0; i < 2; i++) {
        Hu3DModelKill(stage->mdlId2[i]);
    }
    Hu3DModelKill(stage->mdlId1);
    Hu3DModelKill(stage->mdlId0);
    memset(stage, 0, sizeof(M767_STAGE));
}

s32 fn_1_1FEC(M767_STAGE *stage)
{
    M767_WORK *work = stage->work;
    M767_CAMERA *camera = &work->camera;
    M767_MODEL *model = &work->model;
    M767_PLAYER *player = &work->player[0];
    s32 i;
    s32 result = 0;
    fn_1_22F0(&stage->sub);
    for (i = 0; i < 5; i++) {
        fn_1_A24C(&stage->obj[i]);
    }
    stage->unk8++;
    return result;
}

void fn_1_2088(M767_STAGESUB *sub, M767_STAGE *stage)
{
    M767_STAGE *s = stage;
    M767_WORK *work = s->work;
    M767_CAMERA *camera = &work->camera;
    HU3D_MODELID mdlId;
    memset(sub, 0, sizeof(M767_STAGESUB));
    sub->stage = stage;
    sub->pos = (HuVecF) { 0.0f, 0.0f, 250.0f };
    sub->rot = (HuVecF) { 0.0f, 0.0f, 0.0f };
    mdlId = Hu3DModelCreateData(0x91000A);
    sub->mdlIdA = mdlId;
    Hu3DModelPosSetV(mdlId, &sub->pos);
    Hu3DModelRotSetV(mdlId, &sub->rot);
    Hu3DModelCameraSet(mdlId, camera->cameraBit);
    Hu3DModelScaleSet(mdlId, 0.5f, 0.5f, 0.5f);
    Hu3DModelLayerSet(mdlId, 1);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    mdlId = Hu3DModelCreateData(0x910009);
    sub->mdlIdB = mdlId;
    Hu3DModelPosSetV(mdlId, &sub->pos);
    Hu3DModelRotSetV(mdlId, &sub->rot);
    Hu3DModelCameraSet(mdlId, camera->cameraBit);
    Hu3DModelScaleSet(mdlId, 0.5f, 0.5f, 0.5f);
    Hu3DModelLayerSet(mdlId, 1);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    {
        HuVecF dir = { 0.0f, 0.0f, 1.0f };
        fn_1_1784(sub->mdlIdB, 1, &dir, -1.0f);
    }
}

void fn_1_22A8(M767_STAGESUB *sub)
{
    Hu3DModelKill(sub->mdlIdB);
    Hu3DModelKill(sub->mdlIdA);
    memset(sub, 0, sizeof(M767_STAGESUB));
}

#define M767_CLAMP01(t) (((t) > 1.0f) ? 1.0f : (((t) < 0.0f) ? 0.0f : (t)))
#define M767_WRAP180(a) (((a) > 180.0f) ? ((a) - 360.0f) : (((a) <= -180.0f) ? (360.0f + (a)) : (a)))

static inline void fn_1_22F0_Pan(s32 seNo, HuVecF pos)
{
    HuVecF *p = &pos;
    fn_1_7C0(seNo, p, 0, 1);
}

void fn_1_22F0(M767_STAGESUB *sub)
{
    M767_WORK *work;
    M767_CAMERA *camera;
    M767_STAGE *stage = sub->stage;
    M767_PLAYER *player;
    float t;
    float scale;
    HuVecF dir;
    s32 seNo1;
    s32 seNo2;
    HuVecF pos2D1;
    HuVecF pos2D2;
    work = stage->work;
    player = &work->player[0];
    camera = &work->camera;
    switch (sub->mode) {
        case 0:
            Hu3DModelAttrSet(sub->mdlIdA, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(sub->mdlIdB, HU3D_ATTR_DISPOFF);
            break;
        case 10:
            sub->pos.y = 3000.0f;
            sub->vel = 0.0f;
            sub->mode++;
            sub->time = 0;
        case 11:
            sub->vel -= 1.5f;
            sub->pos.y += sub->vel;
            if (sub->pos.y <= 10.0f) {
                Hu3DModelShadowSet(sub->mdlIdA);
                Hu3DModelShadowSet(sub->mdlIdB);
                sub->pos.y = 10.0f;
                sub->mode = 20;
                sub->time = 0;
            }
            break;
        case 20:
            lbl_1_bss_10.x = 0.5f;
            if (player->unkD8) {
                lbl_1_bss_10.x = 0.3f;
                sub->mode = 30;
                sub->time = 0;
            }
            break;
        case 30:
            t = sub->time / 5.0f;
            if (sub->unk10) {
                scale = 0.5f + -0.25f * t;
                Hu3DModelScaleSet(sub->mdlIdA, scale, scale, scale);
            }
            else {
                scale = 0.5f + -0.19999999f * t;
                Hu3DModelScaleSet(sub->mdlIdB, scale, scale, scale);
            }
            if (sub->time > 5) {
                sub->mode++;
                sub->time = 0;
            }
            break;
        case 40:
            t = sub->time / 5.0f;
            t = M767_CLAMP01(t);
            scale = 0.3f * (1.0f - t);
            Hu3DModelScaleSet(sub->mdlIdB, scale, scale, scale);
            if (sub->time > 30) {
                sub->pos = player->stageObj->pos;
                sub->pos.y += 40.0f;
                sub->rot = (HuVecF) { 0.0f, 0.0f, 0.0f };
                sub->unk8++;
                seNo1 = fn_1_590(0x701);
                Hu3D3Dto2D(&player->stageObj->pos, camera->cameraBit, &pos2D1);
                fn_1_22F0_Pan(seNo1, pos2D1);
                if (sub->unk8 == 5) {
                    seNo2 = fn_1_590(0x6FF);
                    Hu3D3Dto2D(&sub->pos, camera->cameraBit, &pos2D2);
                    fn_1_22F0_Pan(seNo2, pos2D2);
                    sub->unk10 = 1;
                    player->unkD4 = 1;
                }
                dir = (HuVecF) { 0.0f, 1.0f, 0.1f };
                PSVECNormalize(&dir, &dir);
                fn_1_1784(sub->mdlIdB, 1, &dir, 1.0f);
                fn_1_1784(sub->mdlIdA, 1, &dir, 1.0f);
                sub->mode++;
                sub->time = 0;
            }
            break;
        case 41:
            if (sub->unk10) {
                t = sub->time / 40.0f;
                t = M767_CLAMP01(t);
                scale = 0.5f * t;
                Hu3DModelScaleSet(sub->mdlIdA, scale, scale, scale);
                sub->pos.y = 40.0f + 500.0f * t;
                sub->rot.y = M767_WRAP180(1440.0f * t);
                if (sub->time == 80) {
                    player->unkD8 = 1;
                }
                else if (sub->time >= 90) {
                    player->unkD8 = 1;
                    sub->mode++;
                    sub->time = 0;
                }
            }
            else {
                t = sub->time / 20.0f;
                t = M767_CLAMP01(t);
                scale = 0.5f * t;
                Hu3DModelScaleSet(sub->mdlIdB, scale, scale, scale);
                sub->pos.y = 40.0f + 300.0f * t;
                sub->rot.y = M767_WRAP180(720.0f * t);
                if (sub->time == 20) {
                    player->unkD8 = 1;
                }
                else if (sub->time >= 30) {
                    sub->mode++;
                    sub->time = 0;
                }
            }
            break;
        case 42:
            t = sub->time / 10.0f;
            t = M767_CLAMP01(t);
            if (sub->unk10) {
                scale = 0.5f + -0.25f * t;
                Hu3DModelScaleSet(sub->mdlIdA, scale, scale, scale);
            }
            else {
                scale = 0.5f + -0.19999999f * t;
                Hu3DModelScaleSet(sub->mdlIdB, scale, scale, scale);
            }
            if (sub->time >= 10) {
                sub->mode++;
                sub->time = 0;
            }
            break;
        case 50:
            break;
        case 60:
            t = sub->time / 30.0f;
            sub->rot.y = M767_WRAP180(1080.0f * t);
            Hu3DModelScaleSet(sub->mdlIdB, lbl_1_bss_10.x * (1.0f - t), lbl_1_bss_10.x * (1.0f + t), lbl_1_bss_10.x * (1.0f - t));
            if (sub->time >= 30) {
                player->unkD8 = player->unkDC = 0;
                player->motNo = 0;
                player->unkA0 = 1;
                sub->mode = 0;
                sub->time = 0;
            }
            break;
    }
    if (!player->unkD8 && work->mode == 4) {
        sub->pos.x = (sub->pos.x > 600.0f) ? 600.0f : ((sub->pos.x < -600.0f) ? -600.0f : sub->pos.x);
        sub->pos.z = (sub->pos.z > 600.0f) ? 600.0f : ((sub->pos.z < -600.0f) ? -600.0f : sub->pos.z);
    }
    if (sub->mode >= 10) {
        if (sub->unk10) {
            Hu3DModelAttrReset(sub->mdlIdA, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(sub->mdlIdB, HU3D_ATTR_DISPOFF);
            if (work->unk3A0 % 10 == 0) {
                CharEffectCoinGlowCreate(camera->cameraBit, &sub->pos);
            }
        }
        else {
            Hu3DModelAttrSet(sub->mdlIdA, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(sub->mdlIdB, HU3D_ATTR_DISPOFF);
        }
    }
    Hu3DModelPosSetV(sub->mdlIdA, &sub->pos);
    Hu3DModelRotSetV(sub->mdlIdA, &sub->rot);
    Hu3DModelPosSetV(sub->mdlIdB, &sub->pos);
    Hu3DModelRotSetV(sub->mdlIdB, &sub->rot);
    sub->time++;
}
