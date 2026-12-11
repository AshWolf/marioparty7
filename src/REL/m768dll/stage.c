#include "REL/nomath.h"
#include "REL/m768dll.h"

void fn_1_187C(M768_STAGE *stage, M768_WORK *work)
{
    M768_WORK *w = work;
    M768_MODEL *model = &w->model;
    M768_CAMERA *camera = &w->camera;
    HU3D_MODELID mdlId;
    s32 i;
    memset(stage, 0, sizeof(M768_STAGE));
    stage->work = work;
    mdlId = Hu3DModelCreateData(0x920000);
    stage->mdlId0 = mdlId;
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    mdlId = Hu3DModelCreateData(0x920001);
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
        mdlId = (i == 0) ? Hu3DModelCreateData(0x920002) : Hu3DModelLink(stage->mdlId2[0]);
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
    fn_1_1CAC(&stage->sub, stage);
}

void fn_1_1BC0(M768_STAGE *stage)
{
    s32 i;
    fn_1_1DA8(&stage->sub);
    for (i = 0; i < 2; i++) {
        Hu3DModelKill(stage->mdlId2[i]);
    }
    Hu3DModelKill(stage->mdlId1);
    Hu3DModelKill(stage->mdlId0);
    memset(stage, 0, sizeof(M768_STAGE));
}

s32 fn_1_1C3C(M768_STAGE *stage)
{
    M768_WORK *work = stage->work;
    M768_CAMERA *camera = &work->camera;
    M768_MODEL *model = &work->model;
    M768_PLAYER *player = &work->player[0];
    s32 result = 0;
    fn_1_1DE8(&stage->sub);
    stage->unk8++;
    return result;
}

void fn_1_1CAC(M768_STAGESUB *sub, M768_STAGE *stage)
{
    M768_STAGE *s = stage;
    M768_WORK *work = s->work;
    M768_CAMERA *camera = &work->camera;
    HU3D_MODELID mdlId;
    memset(sub, 0, sizeof(M768_STAGESUB));
    sub->stage = stage;
    mdlId = Hu3DModelCreateData(0x92000A);
    sub->mdlId = mdlId;
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, camera->cameraBit);
    Hu3DModelLayerSet(mdlId, 1);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowSet(mdlId);
}

void fn_1_1DA8(M768_STAGESUB *sub)
{
    Hu3DModelKill(sub->mdlId);
    memset(sub, 0, sizeof(M768_STAGESUB));
}

void fn_1_1DE8(M768_STAGESUB *sub)
{
    M768_WORK *work;
    M768_CAMERA *camera;
    M768_STAGE *stage = sub->stage;
    M768_PLAYER *player;
    float t;
    float scale;
    work = stage->work;
    player = &work->player[0];
    camera = &work->camera;
    switch (sub->mode) {
        case 0:
            Hu3DModelAttrSet(sub->mdlId, HU3D_ATTR_DISPOFF);
            break;
        case 20:
            Hu3DModelScaleSet(sub->mdlId, 0.0f, 0.0f, 0.0f);
            Hu3DModelAttrReset(sub->mdlId, HU3D_ATTR_DISPOFF);
            fn_1_59C(0x712);
            sub->pos = (HuVecF) { 0.0f, 920.0f, -650.0f };
            sub->mode++;
            sub->time = 0;
        case 21:
            sub->rot.y += 30.0f;
            t = sub->time / 15.0f;
            t = (t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t);
            Hu3DModelScaleSet(sub->mdlId, 0.5f * t, 0.5f * t, 0.5f * t);
            sub->pos.y = 920.0 + 360.0 * sin(M_PI * (90.0f * t) / 180.0);
            if (sub->time >= 15) {
                sub->mode++;
                sub->time = 0;
            }
            if (work->unk2C4 % 6 == 0) {
                CharEffectCoinGlowCreate(camera->cameraBit, &sub->pos);
            }
            break;
        case 22:
            sub->rot.y += 30.0f;
            if (sub->time >= 30) {
                sub->mode++;
                sub->time = 0;
            }
            if (work->unk2C4 % 6 == 0) {
                CharEffectCoinGlowCreate(camera->cameraBit, &sub->pos);
            }
            break;
        case 23:
            sub->rot.y += 30.0f;
            t = sub->time / 30.0f;
            t = (t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t);
            sub->pos.y = 70.0 + 1210.0 * sin(M_PI * (90.0f + 90.0f * t) / 180.0);
            if (sub->pos.z < 150.0f) {
                sub->pos.z += 50.0f;
            }
            else {
                sub->pos.z = 150.0f;
            }
            if (sub->time >= 20) {
                t = (sub->time - 20) / 10.0f;
                t = (t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t);
                scale = 0.25f + 0.25f * (1.0f - t);
                Hu3DModelScaleSet(sub->mdlId, scale, scale, scale);
            }
            if (sub->time >= 30) {
                sub->pos.y = 70.0f;
                sub->rot.y = 0.0f;
                sub->mode = 40;
                sub->time = 0;
            }
            if (work->unk2C4 % 6 == 0) {
                CharEffectCoinGlowCreate(camera->cameraBit, &sub->pos);
            }
            break;
        case 40:
            if (work->unk2C4 % 24 == 0) {
                CharEffectCoinGlowCreate(camera->cameraBit, &sub->pos);
            }
            break;
        case 100:
            if (work->unk2C4 % 12 == 0) {
                CharEffectCoinGlowCreate(camera->cameraBit, &sub->pos);
            }
            break;
    }
    if (!player->unkBC && work->mode == 4) {
        sub->pos.x = (sub->pos.x > 600.0f) ? 600.0f : ((sub->pos.x < -600.0f) ? -600.0f : sub->pos.x);
        sub->pos.z = (sub->pos.z > 600.0f) ? 600.0f : ((sub->pos.z < -600.0f) ? -600.0f : sub->pos.z);
    }
    Hu3DModelPosSetV(sub->mdlId, &sub->pos);
    Hu3DModelRotSetV(sub->mdlId, &sub->rot);
    sub->time++;
}
