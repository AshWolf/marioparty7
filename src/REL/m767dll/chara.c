#include "REL/nomath.h"
#include "REL/m767dll.h"

s32 fn_1_CFD8(M767_WORK *work)
{
    M767_MODEL *model = &work->model;
    M767_STAGE *stage = &work->stage;
    M767_CAMERA *camera = &work->camera;
    M767_PLAYER *player = &work->player[0];
    s32 i;
    s32 winNo;
    float t;
    switch (work->unk10) {
        case 0:
            if (work->unk14 >= 90) {
                for (i = 0; i < 5; i++) {
                    fn_1_AEBC(camera->cameraBit, &stage->obj[i].pos, 1);
                    stage->obj[i].mode = 50;
                    stage->obj[i].time = 0;
                }
                fn_1_590(0x703);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 1:
            if (model->time >= 1800) {
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 2:
            Hu3DMotionSpeedSet(stage->mdlId2[1], 1.0f);
            work->unk10++;
            work->unk14 = 0;
        case 3:
            if (work->unk14 >= 20) {
                fn_1_590(0x6FA);
                Hu3DMotionSpeedSet(model->mdlId2[0], 1.0f);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 4:
            if (work->unk14 == 30) {
                fn_1_590(0x6FB);
            }
            else if (work->unk14 == 40) {
                camera->unkC = (HuVecF) { 0.0f, 400.0f, 600.0f };
                camera->unk18 = (HuVecF) { 0.0f, 0.0f, -785.0f };
                camera->unk78 = 60.0f;
                camera->unk8 = 1;
                work->unk3BC = 1;
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 5:
            if (work->unk14 > 10) {
                model->unk6C = (HuVecF) { 0.0f, 2000.0f, 0.0f };
                Hu3DMotionShiftSet(model->mdlId5, model->motId[8], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                Hu3DModelAttrReset(model->mdlId5, HU3D_ATTR_DISPOFF);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 6:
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
                fn_1_46B4(camera, 30, 20.0f, 0.95f, 95.0f);
                fn_1_AEBC(camera->cameraBit, &model->unk6C, 0);
                fn_1_590(0x34C);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 7:
            if (work->unk14 > 30) {
                Hu3DMotionShiftSet(model->mdlId5, model->motId[0], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 8:
            if (player->motNo == 7) {
                Hu3DMotionShiftSet(model->mdlId5, model->motId[6], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                fn_1_768(0x68);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 9:
            if (work->unk14 >= 240) {
                if (work->seNo >= 0) {
                    fn_1_5B8(work->seNo);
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

s32 fn_1_D5E4(M767_WORK *work)
{
    M767_MODEL *model = &work->model;
    M767_STAGE *stage = &work->stage;
    M767_CAMERA *camera = &work->camera;
    M767_PLAYER *player = &work->player[0];
    s32 i;
    s32 winNo;
    float t;
    HuVecF dir;
    switch (work->unk10) {
        case 0:
            if (work->unk14 >= 120) {
                for (i = 0; i < 5; i++) {
                    fn_1_AEBC(camera->cameraBit, &stage->obj[i].pos, 1);
                    stage->obj[i].mode = 50;
                    stage->obj[i].time = 0;
                }
                if (stage->sub.mode == 20) {
                    fn_1_AEBC(camera->cameraBit, &stage->sub.pos, 1);
                }
                else {
                    fn_1_AEBC(camera->cameraBit, &stage->sub.pos, 2);
                }
                stage->sub.mode = 60;
                stage->sub.time = 0;
                fn_1_590(0x703);
                VECSubtract(&camera->unk24, &camera->unk30, &dir);
                VECNormalize(&dir, &dir);
                camera->unk18 = player->pos;
                camera->unk18.y = 100.0f;
                VECScale(&dir, &dir, 800.0f);
                dir.y *= 0.75f;
                VECAdd(&camera->unk18, &dir, &camera->unkC);
                camera->unk78 = 120.0f;
                camera->unk8 = 1;
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 1:
            if (work->unk14 > 10) {
                model->unk6C = (HuVecF) { player->pos.x, 2000.0f, player->pos.z };
                Hu3DMotionShiftSet(model->mdlId5, model->motId[8], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                Hu3DModelAttrReset(model->mdlId5, HU3D_ATTR_DISPOFF);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 2:
            model->unk78 -= 0.75f;
            if (model->unk6C.y >= 150.0f && model->unk6C.y + model->unk78 < 150.0f) {
                player->unk4 = 50;
                player->unk8 = 0;
                player->unk6 = 0;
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
                fn_1_46B4(camera, 30, 20.0f, 0.95f, 95.0f);
                fn_1_AEBC(camera->cameraBit, &model->unk6C, 0);
                fn_1_590(0x34C);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 3:
            if (work->unk14 > 30) {
                Hu3DMotionShiftSet(model->mdlId5, model->motId[0], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 4:
            if (work->unk14 > 60) {
                Hu3DMotionShiftSet(model->mdlId5, model->motId[5], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                fn_1_768(0x69);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 5:
            if (work->unk14 == 3) {
                fn_1_590(0x34D);
            }
            else if (work->unk14 >= 175) {
                WipeCreate(WIPE_MODE_OUT, 0x89, 60);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 6:
            if (!WipeCheckEnd()) {
                if (work->seNo >= 0) {
                    fn_1_5B8(work->seNo);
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

void fn_1_DD30(M767_WORK *work)
{
    M767_MODEL *model = &work->model;
    M767_STAGE *stage = &work->stage;
    M767_CAMERA *camera = &work->camera;
    M767_PLAYER *player = &work->player[0];
    stage->unk4 = 0;
    stage->unk8 = 0;
    camera->unkC = camera->unk24 = camera->unk3C = (HuVecF) { 0.0f, 1120.0f, 1366.0f };
    camera->unk18 = camera->unk30 = camera->unk48 = (HuVecF) { 0.0f, 387.0f, 495.0f };
    Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
}
