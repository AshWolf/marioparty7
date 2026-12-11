#include "REL/nomath.h"
#include "REL/m768dll.h"

s32 fn_1_B954(M768_WORK *work)
{
    M768_MODEL *model = &work->model;
    M768_STAGE *stage = &work->stage;
    M768_OBJECT *object = &work->object;
    M768_STAGESUB *sub = &stage->sub;
    M768_CAMERA *camera = &work->camera;
    M768_PLAYER *player = &work->player[0];
    s32 winNo;
    float t;
    switch (work->unk10) {
        case 0:
            if (model->time >= 1800) {
                camera->unkC = (HuVecF) { 0.0f, 1170.0f, 635.0f };
                camera->unk18 = (HuVecF) { 0.0f, 965.0f, -250.0f };
                camera->unk78 = 30.0f;
                camera->unk8 = 1;
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 1:
            if (work->unk14 == 30) {
                Hu3DMotionSpeedSet(object->mdlId, 1.0f);
                fn_1_59C(0x71F);
            }
            else if (work->unk14 >= 50) {
                sub->mode = 20;
                sub->time = 0;
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 2:
            if (work->unk14 >= 50) {
                Hu3DModelAttrSet(object->mdlId, HU3D_MOTATTR_REV);
                fn_1_59C(0x720);
                camera->unkC = (HuVecF) { 0.0f, 300.0f, 1315.0f };
                camera->unk18 = (HuVecF) { 0.0f, 450.0f, 178.0f };
                camera->unk78 = 30.0f;
                camera->unk8 = 1;
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 3:
            if (work->unk14 == 30) {
                object->mode = 60;
                object->time = 0;
            }
            else if (work->unk14 == 60) {
                fn_1_59C(0x715);
            }
            else if (work->unk14 >= 120) {
                player->unk6 = 0;
                player->unk4 = 120;
                player->unkA = 0;
                player->unk8 = 0;
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 4:
            if (object->mode >= 0 && object->mode < 20) {
                Hu3DMotionSpeedSet(stage->mdlId2[1], 1.0f);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 5:
            if (work->unk14 >= 20) {
                Hu3DMotionSpeedSet(model->mdlId2[0], 1.0f);
                fn_1_59C(0x70D);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 6:
            if (work->unk14 == 30) {
                fn_1_59C(0x70E);
            }
            else if (work->unk14 == 40) {
                camera->unkC = (HuVecF) { 0.0f, 400.0f, 600.0f };
                camera->unk18 = (HuVecF) { 0.0f, 0.0f, -785.0f };
                camera->unk78 = 60.0f;
                camera->unk8 = 1;
                work->unk2E0 = 1;
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 7:
            if (work->unk14 > 10) {
                model->unk6C = (HuVecF) { 0.0f, 2000.0f, 0.0f };
                Hu3DMotionShiftSet(model->mdlId5, model->motId[8], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                Hu3DModelAttrReset(model->mdlId5, HU3D_ATTR_DISPOFF);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 8:
            model->unk78 -= 0.75f;
            if (model->unk6C.y >= 500.0f && model->unk6C.y + model->unk78 < 500.0f) {
                Hu3DModelShadowSet(model->mdlId5);
                Hu3DShadowTPLvlSet(0.1f);
            }
            if (model->unk6C.y < 500.0f) {
                t = (model->unk6C.y - 200.0f) / 300.0f;
                t = 1.0f - ((t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t));
                Hu3DShadowTPLvlSet(0.1f + 0.5f * t);
            }
            model->unk6C.y += model->unk78;
            if (model->unk6C.y <= 5.0f) {
                model->unk6C.y = 5.0f;
                Hu3DMotionShiftSet(model->mdlId5, model->motId[9], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                fn_1_3BE4(camera, 30, 20.0f, 0.95f, 95.0f);
                fn_1_CA2C(camera->cameraBit, &model->unk6C, 0);
                fn_1_59C(0x34C);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 9:
            if (work->unk14 > 30) {
                Hu3DMotionShiftSet(model->mdlId5, model->motId[0], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 10:
            if (player->motNo == 7) {
                Hu3DMotionShiftSet(model->mdlId5, model->motId[6], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                fn_1_744(0x68);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 11:
            if (work->unk14 >= 240) {
                if (work->seNo >= 0) {
                    fn_1_5C4(work->seNo);
                    work->seNo = -1;
                }
                winNo = player->unk10;
                if (!_CheckFlag(FLAG_MG_CIRCUIT)) {
                    GwPlayer[winNo].unk32 = 10;
                }
                return 1;
            }
            break;
    }
    work->unk14++;
    return 0;
}

s32 fn_1_C140(M768_WORK *work)
{
    M768_MODEL *model = &work->model;
    M768_STAGE *stage = &work->stage;
    M768_CAMERA *camera = &work->camera;
    M768_PLAYER *player = &work->player[0];
    M768_OBJECT *object = &work->object;
    s32 winNo;
    float t;
    HuVecF dir;
    switch (work->unk10) {
        case 0:
            object->mode = 60;
            object->time = 0;
            work->unk10++;
            work->unk14 = 0;
        case 1:
            if (work->unk14 >= 30) {
                if (work->unk14 == 30) {
                    fn_1_59C(0x715);
                }
                if (object->mode >= 0 && object->mode < 20) {
                    VECSubtract(&camera->unk24, &camera->unk30, &dir);
                    VECNormalize(&dir, &dir);
                    camera->unk18 = player->pos;
                    camera->unk18.y = 100.0f;
                    VECScale(&dir, &dir, 800.0f);
                    dir.y = 250.0f;
                    VECAdd(&camera->unk18, &dir, &camera->unkC);
                    camera->unk78 = 120.0f;
                    camera->unk8 = 1;
                    work->unk10++;
                    work->unk14 = 0;
                }
            }
            break;
        case 2:
            if (work->unk14 > 10) {
                model->unk6C = (HuVecF) { player->pos.x, 2000.0f, player->pos.z };
                Hu3DMotionShiftSet(model->mdlId5, model->motId[8], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                Hu3DModelAttrReset(model->mdlId5, HU3D_ATTR_DISPOFF);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 3:
            model->unk78 -= 0.75f;
            if (model->unk6C.y >= 150.0f && model->unk6C.y + model->unk78 < 150.0f) {
                player->unk4 = 100;
                player->unk6 = 0;
                player->unk8 = 0;
                player->unkA = 0;
            }
            if (model->unk6C.y >= 500.0f && model->unk6C.y + model->unk78 < 500.0f) {
                Hu3DModelShadowSet(model->mdlId5);
                Hu3DShadowTPLvlSet(0.1f);
            }
            if (model->unk6C.y < 500.0f) {
                t = (model->unk6C.y - 200.0f) / 300.0f;
                t = 1.0f - ((t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t));
                Hu3DShadowTPLvlSet(0.1f + 0.5f * t);
            }
            model->unk6C.y += model->unk78;
            if (model->unk6C.y <= 15.0f) {
                model->unk6C.y = 15.0f;
                Hu3DMotionShiftSet(model->mdlId5, model->motId[9], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                fn_1_3BE4(camera, 30, 20.0f, 0.95f, 95.0f);
                fn_1_CA2C(camera->cameraBit, &model->unk6C, 0);
                fn_1_59C(0x34C);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 4:
            if (work->unk14 > 30) {
                Hu3DMotionShiftSet(model->mdlId5, model->motId[0], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 5:
            if (work->unk14 > 60) {
                Hu3DMotionShiftSet(model->mdlId5, model->motId[5], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                fn_1_744(0x69);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 6:
            if (work->unk14 == 3) {
                fn_1_59C(0x34D);
            }
            else if (work->unk14 >= 175) {
                WipeCreate(WIPE_MODE_OUT, 0x89, 60);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 7:
            if (!WipeCheckEnd()) {
                if (work->seNo >= 0) {
                    fn_1_5C4(work->seNo);
                    work->seNo = -1;
                }
                winNo = player->unk10;
                if (!_CheckFlag(FLAG_MG_CIRCUIT)) {
                    GwPlayer[winNo].unk32 = 0;
                }
                MgSeqModeSet(10);
                return 1;
            }
            break;
    }
    model->unk6C.x = (model->unk6C.x > 500.0f) ? 500.0f : ((model->unk6C.x < -500.0f) ? -500.0f : model->unk6C.x);
    model->unk6C.z = (model->unk6C.z > 500.0f) ? 500.0f : ((model->unk6C.z < -500.0f) ? -500.0f : model->unk6C.z);
    work->unk14++;
    return 0;
}

void fn_1_C83C(M768_WORK *work)
{
    M768_MODEL *model = &work->model;
    M768_STAGE *stage = &work->stage;
    M768_CAMERA *camera = &work->camera;
    M768_PLAYER *player = &work->player[0];
    stage->unk4 = 0;
    stage->unk8 = 0;
    player->unk4 = 140;
    player->unk6 = 0;
    if (!player->unkB8) {
        camera->unkC = (HuVecF) { 0.0f, 300.0f, 1315.0f };
        camera->unk18 = (HuVecF) { 0.0f, 450.0f, 178.0f };
        camera->unk78 = 30.0f;
        camera->unk8 = 1;
    }
    Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
}
