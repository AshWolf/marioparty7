#include "REL/nomath.h"
#include "REL/m767dll.h"

u32 lbl_1_data_168[] = { 0x0091001B, 0x0091001C, 0x0091001D, 0x0091001E, 0x0091001F, 0x00910020, 0x00910021, 0x00910022, 0x00910023, 0x00910024 };
char lbl_1_data_190[10][16] = { "hook_a0", "hook_a1", "hook_a2", "hook_a3", "hook_a4", "hook_a5", "hook_a6", "hook_a7", "hook_a8", "hook_a9" };

void fn_1_30C8(M767_MODEL *model, M767_WORK *work)
{
    HU3D_MODELID mdlId;
    s32 i;
    M767_WORK *w = work;
    memset(model, 0, sizeof(M767_MODEL));
    model->work = work;
    mdlId = Hu3DModelCreateData(0x910005);
    model->mdlId0 = mdlId;
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    mdlId = Hu3DModelCreateData(0x910006);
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
        mdlId = Hu3DModelCreateData(0x910007);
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
        mdlId = Hu3DModelCreateData(0x910008);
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
        mdlId = (i == 0) ? Hu3DModelCreateData(0x910003) : Hu3DModelLink(model->mdlIdA[0]);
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
        mdlId = (i == 0) ? Hu3DModelCreateData(0x910004) : Hu3DModelLink(model->mdlIdB[0]);
        model->mdlIdB[i] = mdlId;
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 1785.0f * (i - 1));
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DMotionSpeedSet(mdlId, 1.0f);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    }
    mdlId = Hu3DModelCreateData(0x91001A);
    model->mdlId5 = mdlId;
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 2);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 10; i++) {
        model->motId[i] = Hu3DJointMotionData(mdlId, lbl_1_data_168[i]);
    }
    Hu3DMotionSet(mdlId, model->motId[0]);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    model->unk84 = -1;
}

void fn_1_38A8(M767_MODEL *model)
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
    memset(model, 0, sizeof(M767_MODEL));
}

void fn_1_39B4(M767_MODEL *model)
{
    s32 i;
    M767_PLAYER *player;
    M767_WORK *work;
    M767_STAGE *stage;
    M767_CAMERA *camera;
    s32 prevTime;
    float t;
    work = model->work;
    player = &work->player[0];
    camera = &work->camera;
    stage = &work->stage;
    if (model->unk84 < 0 && work->mode == 4 && !player->unkD4 && !player->unkD0) {
        model->unk84 = fn_1_590(0x6FC);
        fn_1_46B4(camera, 30, 20.0f, 0.95f, 95.0f);
    }
    prevTime = model->time;
    if (player->unkD4) {
        model->speed = (0.1f + model->speed > 8.0f) ? 8.0f : ((0.1f + model->speed < 1.0f) ? 1.0f : 0.1f + model->speed);
        model->time += (s32)model->speed;
        if (prevTime < 1800 && model->time >= 1800) {
            fn_1_46B4(camera, 30, 20.0f, 0.95f, 95.0f);
            if (model->unk84 >= 0) {
                fn_1_5B8(model->unk84);
                model->unk84 = -1;
            }
            fn_1_590(0x6FD);
        }
    }
    else if (!player->unkD0) {
        model->time = work->unk3A4;
        if (prevTime < 1800 && model->time >= 1800) {
            fn_1_46B4(camera, 10, 10.0f, 0.95f, 90.0f);
            if (model->unk84 >= 0) {
                fn_1_5B8(model->unk84);
                model->unk84 = -1;
            }
            fn_1_590(0x6FD);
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
    Hu3DMotionTimeSet(stage->mdlId0, t * Hu3DMotionMaxTimeGet(stage->mdlId0));
    Hu3DModelPosSetV(model->mdlId5, &model->unk6C);
}
