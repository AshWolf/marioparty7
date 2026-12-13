#include "REL/nomath.h"
#include "REL/m766dll.h"

u32 lbl_1_data_70[] = { 0x00900025, 0x00900026, 0x00900027, 0x00900028, 0x00900029, 0x0090002A, 0x0090002B, 0x0090002C, 0x0090002D, 0x0090002E };
char lbl_1_data_98[10][16] = { "hook_a0", "hook_a1", "hook_a2", "hook_a3", "hook_a4", "hook_a5", "hook_a6", "hook_a7", "hook_a8", "hook_a9" };

void fn_1_5160(M766_STAGE *model, M766_WORK *work)
{
    HU3D_MODELID mdlId;
    s32 i;
    M766_WORK *w = work;
    memset(model, 0, sizeof(M766_STAGE));
    model->work = work;
    mdlId = Hu3DModelCreateData(0x900007);
    model->mdlId0 = mdlId;
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    mdlId = Hu3DModelCreateData(0x900008);
    model->mdlId1 = mdlId;
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DMotionTimeSet(model->mdlId1, Hu3DMotionMaxTimeGet(model->mdlId1));
    for (i = 0; i < 2; i++) {
        mdlId = Hu3DModelCreateData(0x900009);
        model->mdlId2[i] = mdlId;
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DMotionSpeedSet(mdlId, 0.0f);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DModelShadowMapSet(mdlId);
    }
    Hu3DMotionTimeSet(model->mdlId2[0], 0.0f);
    Hu3DMotionTimeSet(model->mdlId2[1], Hu3DMotionMaxTimeGet(model->mdlId2[1]));
    Hu3DModelRotSet(model->mdlId2[1], 0.0f, 180.0f, 0.0f);
    for (i = 0; i < 2; i++) {
        mdlId = Hu3DModelCreateData(0x90000A);
        model->mdlId3[i] = mdlId;
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DMotionSpeedSet(mdlId, 0.0f);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(model->mdlId3[i], 0.0f);
    }
    Hu3DModelRotSet(model->mdlId3[1], 0.0f, 180.0f, 0.0f);
    for (i = 0; i < 12; i++) {
        mdlId = (i == 0) ? Hu3DModelCreateData(0x900005) : Hu3DModelLink(model->mdlIdA[0]);
        model->mdlIdA[i] = mdlId;
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 2677.5f * i);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DMotionSpeedSet(mdlId, 1.0f);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    }
    for (i = 0; i < 18; i++) {
        mdlId = (i == 0) ? Hu3DModelCreateData(0x900006) : Hu3DModelLink(model->mdlIdB[0]);
        model->mdlIdB[i] = mdlId;
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 1785.0f * (i - 1));
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DMotionSpeedSet(mdlId, 1.0f);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    }
    mdlId = Hu3DModelCreateData(0x900024);
    model->mdlId5 = mdlId;
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 2);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 10; i++) {
        model->motId[i] = Hu3DJointMotionData(mdlId, lbl_1_data_70[i]);
    }
    Hu3DMotionSet(mdlId, model->motId[0]);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    model->unk84 = -1;
}

void fn_1_5940(M766_STAGE *model)
{
    s32 i;
    for (i = 0; i < 18; i++) {
        Hu3DModelKill(model->mdlIdB[i]);
    }
    for (i = 0; i < 12; i++) {
        Hu3DModelKill(model->mdlIdA[i]);
    }
    for (i = 0; i < 2; i++) {
        Hu3DModelKill(model->mdlId3[i]);
    }
    for (i = 0; i < 2; i++) {
        Hu3DModelKill(model->mdlId2[i]);
    }
    Hu3DModelKill(model->mdlId0);
    Hu3DModelKill(model->mdlId1);
    for (i = 0; i < 10; i++) {
        Hu3DMotionKill(model->motId[i]);
    }
    Hu3DModelKill(model->mdlId5);
    memset(model, 0, sizeof(M766_STAGE));
}

void fn_1_5A4C(M766_STAGE *model)
{
    s32 i;
    M766_PLAYER *player;
    M766_WORK *work;
    M766_EFFECT *effect;
    M766_CAMERA *camera;
    s32 prevTime;
    float t;
    work = model->work;
    player = &work->player[0];
    camera = &work->camera;
    effect = &work->effect;
    if (model->unk84 < 0 && work->mode == 4 && !player->unk70 && !player->unk6C) {
        model->unk84 = fn_1_5EC(0x6E7);
        fn_1_67D4(camera, 30, 20.0f, 0.95f, 95.0f);
    }
    prevTime = model->time;
    if (player->unk70) {
        model->speed = (0.1f + model->speed > 8.0f) ? 8.0f : ((0.1f + model->speed < 1.0f) ? 1.0f : 0.1f + model->speed);
        model->time += (s32)model->speed;
        if (prevTime < 1800 && model->time >= 1800) {
            fn_1_67D4(camera, 30, 20.0f, 0.95f, 95.0f);
            if (model->unk84 >= 0) {
                fn_1_614(model->unk84);
                model->unk84 = -1;
            }
            fn_1_5EC(0x6E8);
        }
    }
    else if (!player->unk6C) {
        model->time = work->unkF50;
        if (prevTime < 1800 && model->time >= 1800) {
            fn_1_67D4(camera, 10, 10.0f, 0.95f, 90.0f);
            if (model->unk84 >= 0) {
                fn_1_614(model->unk84);
                model->unk84 = -1;
            }
            fn_1_5EC(0x6E8);
        }
    }
    model->time = (model->time > 1800) ? 1800 : ((model->time < 0) ? 0 : model->time);
    t = model->time / 1800.0f;
    t = 1.0f - ((t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t));
    model->unk80 = 578.0f - 25740.0f * t;
    Hu3DModelPosSet(model->mdlId0, 0.0f, 0.0f, model->unk80);
    Hu3DModelPosSet(model->mdlId1, 0.0f, 0.0f, model->unk80);
    Hu3DModelPosSet(model->mdlId2[0], 0.0f, 0.0f, model->unk80);
    Hu3DModelPosSet(model->mdlId2[1], 0.0f, 0.0f, 24567.5f + model->unk50 + model->unk80);
    for (i = 0; i < 12; i++) {
        Hu3DModelPosSet(model->mdlIdA[i], 0.0f, 0.0f, 2677.5f * i + model->unk80);
    }
    for (i = 0; i < 18; i++) {
        Hu3DModelPosSet(model->mdlIdB[i], 0.0f, 0.0f, 1785.0f * (i - 1) + model->unk80);
    }
    t = ((model->time + 2) % 150) / 150.0f;
    Hu3DMotionTimeSet(effect->mdlId30, t * Hu3DMotionMaxTimeGet(effect->mdlId30));
    t = (t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t);
    Hu3DMotionTimeSet(effect->mdlId30, t * Hu3DMotionMaxTimeGet(effect->mdlId30));
    Hu3DModelPosSetV(model->mdlId5, &model->unk6C);
}
