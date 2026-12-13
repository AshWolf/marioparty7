#include "REL/nomath.h"
#include "REL/m768dll.h"

HuVecF lbl_1_data_1C0 = { 0.0f, 2000.0f, -25987.5f };
HuVecF lbl_1_data_1CC = { 0.0f, 0.0f, -26087.5f };
HuVecF lbl_1_data_1D8 = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_1E4 = { 0.0f, 2000.0f, 100.0f };
HuVecF lbl_1_data_1F0 = { 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_1FC = { 0.0f, 1.0f, 0.0f };

void fn_1_AB3C(M768_WORK *work)
{
    M768_MODEL *model = &work->model;
    M768_STAGE *stage = &work->stage;
    M768_CAMERA *camera = &work->camera;
    M768_PLAYER *player = &work->player[0];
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
    player->unk4 = 140;
    Hu3DModelAttrSet(player->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DShadowPosSet(&lbl_1_data_1C0, &lbl_1_data_1D8, &lbl_1_data_1CC);
    Hu3DModelShadowSet(model->mdlId5);
    work->unk10 = 0;
    work->unk14 = 0;
    if (work->seNo < 0) {
        work->seNo = fn_1_59C(0x713);
    }
}

s32 fn_1_ADDC(M768_WORK *work)
{
    M768_MODEL *model = &work->model;
    M768_STAGE *stage = &work->stage;
    M768_CAMERA *camera = &work->camera;
    M768_PLAYER *player = &work->player[0];
    M768_STAGESUB *sub = &stage->sub;
    float mag;
    HuVecF dir;
    HuVecF target;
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
                fn_1_59C(0x34F);
            }
            else if (work->unk14 == 47) {
                Hu3DMotionSpeedSet(model->mdlId1, 1.0f);
                fn_1_59C(0x706);
            }
            else if (work->unk14 == 67) {
                fn_1_3BE4(camera, 30, 20.0f, 0.95f, 95.0f);
            }
            else if (work->unk14 == 90) {
                fn_1_59C(0x708);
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
                fn_1_59C(0x34D);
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
                Hu3DShadowPosSet(&lbl_1_data_1E4, &lbl_1_data_1FC, &lbl_1_data_1F0);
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
            if (work->unk14 > 45) {
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 15:
            Hu3DModelAttrSet(model->mdlId2[1], HU3D_MOTATTR_REV);
            Hu3DMotionSpeedSet(model->mdlId2[1], 0.5f);
            fn_1_59C(0x70C);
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
            else if (work->unk14 > 40) {
                camera->unkC = (HuVecF) { 0.0f, 300.0f, 1315.0f };
                camera->unk18 = (HuVecF) { 0.0f, 450.0f, 178.0f };
                camera->unk78 = 30.0f;
                camera->unk8 = 1;
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 17:
            if (work->unk14 == 10) {
                fn_1_59C(0x721);
            }
            if (work->unk14 > 60) {
                work->object.mode = 20;
                work->object.time = 0;
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 18:
            if (work->unk14 == 10) {
                fn_1_59C(0x714);
            }
            else if (work->unk14 == 240) {
                player->motNo = 5;
                player->unk90 = 0;
            }
            else if (work->unk14 > 270) {
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 19:
            target = (HuVecF) { lbl_1_data_190[0].x, 0.0f, -150.0f };
            VECSubtract(&target, &player->pos, &dir);
            dir.y = 0.0f;
            mag = VECMag(&dir);
            if (mag < 15.0f) {
                player->pos = target;
                dir = (HuVecF) { 0.0f, 0.0f, 1.0f };
                if (fn_1_82DC(player, &dir, 0.5f)) {
                    work->unk10++;
                    work->unk14 = 0;
                }
            }
            else {
                fn_1_82DC(player, &dir, 0.5f);
                VECNormalize(&dir, &dir);
                VECScale(&dir, &dir, 10.0f);
                VECAdd(&player->pos, &dir, &player->pos);
                player->motNo = 2;
                player->unk90 = 1;
            }
            if (work->unk14 == 20) {
                camera->unkC = (HuVecF) { 0.0f, 480.0f, 1350.0f };
                camera->unk18 = (HuVecF) { 0.0f, 480.0f, -100.0f };
                camera->unk78 = 30.0f;
                camera->unk8 = 1;
            }
            break;
        case 20:
            if (work->unk14 > 20) {
                player->motNo = 0;
                player->unk90 = 1;
                player->unk84 = player->unk88 = player->rot.y;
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
    if (work->unk10 >= 14 && work->unk10 <= 17) {
        if (player->pos.z > -150.0f) {
            player->motNo = 2;
            player->unk90 = 1;
            player->pos.z -= 10.0f;
        }
        else {
            player->motNo = 0;
            player->unk90 = 1;
            player->pos.z = -150.0f;
        }
    }
    work->unk14++;
    return 0;
}



void fn_1_B8A8(M768_WORK *work)
{
    M768_MODEL *model = &work->model;
    M768_STAGE *stage = &work->stage;
    M768_CAMERA *camera = &work->camera;
    fn_1_C83C(work);
    work->unk10 = 0;
    work->unk14 = 0;
}

s32 fn_1_B900(M768_WORK *work)
{
    M768_PLAYER *player = &work->player[0];
    if (player->unkB8) {
        return fn_1_B954(work);
    }
    else {
        return fn_1_C140(work);
    }
}

s32 lbl_1_data_25C[1] = { 0 };
