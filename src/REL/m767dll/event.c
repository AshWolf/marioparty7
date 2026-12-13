#include "REL/nomath.h"
#include "REL/m767dll.h"

HuVecF lbl_1_data_5F8 = { 0.0f, 2000.0f, -25987.5f };
HuVecF lbl_1_data_604 = { 0.0f, 0.0f, -26087.5f };
HuVecF lbl_1_data_610 = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_61C = { 0.0f, 2000.0f, 100.0f };
HuVecF lbl_1_data_628 = { 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_634 = { 0.0f, 1.0f, 0.0f };

void fn_1_C484(M767_WORK *work)
{
    M767_MODEL *model = &work->model;
    M767_STAGE *stage = &work->stage;
    M767_CAMERA *camera = &work->camera;
    M767_PLAYER *player = &work->player[0];
    Hu3DMotionSet(model->mdlId5, model->motId[0]);
    Hu3DModelRotSet(model->mdlId5, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(model->mdlId5, HU3D_ATTR_DISPOFF);
    model->unk6C = (HuVecF) { 0.0f, 0.0f, -26807.5f };
    Hu3DMotionTimeSet(model->mdlId2[0], Hu3DMotionMaxTimeGet(model->mdlId2[0]));
    Hu3DMotionTimeSet(model->mdlId1, 0.0f);
    Hu3DMotionTimeSet(stage->mdlId2[0], Hu3DMotionMaxTimeGet(stage->mdlId2[0]));
    Hu3DMotionTimeSet(model->mdlId2[1], Hu3DMotionMaxTimeGet(model->mdlId2[1]));
    camera->unkC = camera->unk24 = camera->unk3C = (HuVecF) { 0.0f, 205.0f, -26087.5f };
    camera->unk18 = camera->unk30 = camera->unk48 = (HuVecF) { 0.0f, 200.0f, -27237.5f };
    camera->unk78 = 40.0f;
    camera->unk8 = 1;
    player->pos = (HuVecF) { 0.0f, 0.0f, 1000.0f };
    player->rot.y = 180.0f;
    player->unk4 = 80;
    Hu3DModelAttrSet(player->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DShadowPosSet(&lbl_1_data_5F8, &lbl_1_data_610, &lbl_1_data_604);
    Hu3DModelShadowSet(model->mdlId5);
    if (work->seNo < 0) {
        work->seNo = fn_1_590(0x704);
    }
    work->unk10 = 0;
    work->unk14 = 0;
}

s32 fn_1_C724(M767_WORK *work)
{
    M767_MODEL *model = &work->model;
    M767_STAGE *stage = &work->stage;
    M767_CAMERA *camera = &work->camera;
    M767_PLAYER *player = &work->player[0];
    M767_STAGESUB *sub = &stage->sub;
    s32 i;
    switch (work->unk10) {
        case 0:
            if (work->unk14 > 60) {
                Hu3DMotionShiftSet(model->mdlId5, model->motId[4], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 1:
            if (work->unk14 == 10) {
                fn_1_590(0x34F);
            }
            else if (work->unk14 == 47) {
                Hu3DMotionSpeedSet(model->mdlId1, 1.0f);
                fn_1_590(0x6F3);
            }
            else if (work->unk14 == 67) {
                fn_1_46B4(camera, 30, 20.0f, 0.95f, 95.0f);
            }
            else if (work->unk14 == 90) {
                fn_1_590(0x6F5);
            }
            if (work->unk14 == 140) {
                Hu3DModelAttrSet(model->mdlId5, HU3D_MOTATTR_REV);
                camera->unkC = (HuVecF) { 0.0f, 205.0f, -24087.5f };
                camera->unk18 = (HuVecF) { 0.0f, 200.0f, -27237.5f };
                camera->unk78 = 360.0f;
                camera->unk8 = 1;
            }
            if (work->unk14 == 187) {
                Hu3DModelAttrReset(model->mdlId5, HU3D_MOTATTR_REV);
                Hu3DMotionShiftSet(model->mdlId5, model->motId[3], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 2:
            if (work->unk14 == 10) {
                fn_1_590(0x34D);
            }
            else if (work->unk14 > 50) {
                WipeColorSet(0, 0, 0);
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
                work->unk10 = 10;
                work->unk14 = 0;
            }
            break;
        case 10:
            if (!WipeCheckEnd()) {
                WipeCreate(WIPE_MODE_IN, 5, 60);
                camera->unkC = camera->unk24 = camera->unk3C = (HuVecF) { 0.0f, 1120.0f, 1366.0f };
                camera->unk18 = camera->unk30 = camera->unk48 = (HuVecF) { 0.0f, 387.0f, 495.0f };
                Hu3DModelAttrSet(model->mdlId5, HU3D_ATTR_DISPOFF);
                Hu3DMotionTimeSet(model->mdlId2[0], 0.0f);
                Hu3DShadowPosSet(&lbl_1_data_61C, &lbl_1_data_634, &lbl_1_data_628);
                Hu3DModelShadowReset(model->mdlId5);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 11:
            if (!WipeCheckEnd()) {
                WipeColorSet(0, 0, 0);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 12:
            if (work->unk14 > 20) {
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 13:
            camera->unkC = (HuVecF) { 0.0f, 1120.0f, 1366.0f };
            camera->unk18 = (HuVecF) { 0.0f, 387.0f, 495.0f };
            camera->unk78 = 30.0f;
            camera->unk8 = 1;
            player->pos = (HuVecF) { 0.0f, 0.0f, 1000.0f };
            player->rot.y = 180.0f;
            Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
            work->unk10++;
            work->unk14 = 0;
            break;
        case 14:
            if (work->unk14 > 60) {
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 15:
            Hu3DModelAttrSet(model->mdlId2[1], HU3D_MOTATTR_REV);
            Hu3DMotionSpeedSet(model->mdlId2[1], 0.5f);
            fn_1_590(0x6F9);
            work->unk10++;
            work->unk14 = 0;
            break;
        case 16:
            if (work->unk14 < 30) {
                model->unk50 += 10.0f;
                if (work->unk14 == 15) {
                    Hu3DModelAttrSet(stage->mdlId2[0], HU3D_MOTATTR_REV);
                    Hu3DMotionSpeedSet(stage->mdlId2[0], 1.0f);
                }
            }
            else if (work->unk14 > 30) {
                for (i = 0; i < 5; i++) {
                    stage->obj[i].mode = 10;
                }
                stage->sub.mode = 10;
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 17:
            if (work->unk14 == 10) {
                fn_1_590(0x705);
            }
            else if (work->unk14 == 55) {
                fn_1_590(0x700);
            }
            if (work->unk14 > 60) {
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 18:
            if (work->unk14 > 10) {
                player->motNo = 5;
                player->unkA0 = 0;
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 19:
            if (work->unk14 > 45) {
                player->motNo = 0;
                player->unkA0 = 1;
                player->unk94 = player->unk98 = player->rot.y;
                Hu3DModelAttrReset(stage->mdlId2[0], HU3D_MOTATTR_REV);
                Hu3DModelAttrReset(model->mdlId2[1], HU3D_MOTATTR_REV);
                Hu3DMotionSpeedSet(stage->mdlId2[0], 0.0f);
                Hu3DMotionSpeedSet(model->mdlId2[1], 0.0f);
                work->unk10 = 0;
                work->unk14 = 0;
                return 1;
            }
            break;
    }
    if (work->unk10 >= 14 && work->unk10 <= 15) {
        if (player->pos.z > 600.0f) {
            player->motNo = 2;
            player->unkA0 = 1;
            player->pos.z -= 8.0f;
        }
        else {
            player->motNo = 0;
            player->unkA0 = 1;
            player->pos.z = 600.0f;
        }
    }
    work->unk14++;
    return 0;
}

void fn_1_CF2C(M767_WORK *work)
{
    M767_MODEL *model = &work->model;
    M767_STAGE *stage = &work->stage;
    M767_CAMERA *camera = &work->camera;
    fn_1_DD30(work);
    work->unk10 = 0;
    work->unk14 = 0;
}

s32 fn_1_CF84(M767_WORK *work)
{
    M767_PLAYER *player = &work->player[0];
    if (player->unkD4) {
        return fn_1_CFD8(work);
    }
    else {
        return fn_1_D5E4(work);
    }
}
