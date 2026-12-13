#include "REL/nomath.h"
#include "REL/m766dll.h"

extern s16 lbl_1_bss_28[16];
extern M766_EFFWORK *lbl_1_bss_48;

s32 fn_1_110A4(M766_WORK *work)
{
    M766_STAGE *model = &work->stage;
    M766_EFFECT *effect = &work->effect;
    M766_CAMERA *camera = &work->camera;
    M766_PLAYER *player = &work->player[0];
    s32 i;
    s32 winNo;
    float t;
    switch (work->unk10) {
        case 0:
            if (model->time >= 1800) {
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 1:
            if (player->mode >= 43 || work->unk14 >= 180) {
                Hu3DMotionSpeedSet(effect->mdlId4E, 1.0f);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 2:
            if (work->unk14 >= 20) {
                Hu3DMotionSpeedSet(model->mdlId2[0], 1.0f);
                fn_1_5EC(0x6E5);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 3:
            if (work->unk14 == 30) {
                fn_1_5EC(0x6E6);
            }
            else if (work->unk14 == 40) {
                camera->unkC = (HuVecF) { 0.0f, 400.0f, 600.0f };
                camera->unk18 = (HuVecF) { 0.0f, 0.0f, -785.0f };
                camera->unk78 = 60.0f;
                camera->unk8 = 1;
                work->unkF68 = 1;
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 4:
            if (work->unk14 > 10) {
                model->unk6C = (HuVecF) { 0.0f, 2000.0f, 0.0f };
                Hu3DMotionShiftSet(model->mdlId5, model->motId[8], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                Hu3DModelAttrReset(model->mdlId5, HU3D_ATTR_DISPOFF);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 5:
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
                fn_1_67D4(camera, 30, 20.0f, 0.95f, 95.0f);
                fn_1_12054(camera->cameraBit, &model->unk6C);
                fn_1_5EC(0x34C);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 6:
            if (work->unk14 > 30) {
                Hu3DMotionShiftSet(model->mdlId5, model->motId[0], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 7:
            if (player->motNo == 7) {
                Hu3DMotionShiftSet(model->mdlId5, model->motId[6], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                fn_1_7C4(0x68);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 8:
            if (work->unk14 >= 240) {
                if (work->seNo >= 0) {
                    fn_1_614(work->seNo);
                    work->seNo = -1;
                }
                winNo = player->no;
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

s32 fn_1_1164C(M766_WORK *work)
{
    M766_STAGE *model = &work->stage;
    M766_EFFECT *effect = &work->effect;
    M766_CAMERA *camera = &work->camera;
    M766_PLAYER *player = &work->player[0];
    M766_EFFOBJ *obj;
    s32 i;
    s16 num;
    s16 numNeg;
    s16 numPos;
    s32 winNo;
    float t;
    HuVecF dir;
    switch (work->unk10) {
        case 0:
            numNeg = numPos = 0;
            for (i = 0; i < 16; i++) {
                obj = &effect->obj[i];
                if (obj->unk14) {
                    if (obj->pos.x < 0.0f) {
                        numNeg++;
                    }
                    else {
                        numPos++;
                    }
                    obj->mode = 60;
                    obj->time = 0;
                }
            }
            if (numNeg) {
                Hu3DMotionSpeedSet(model->mdlId3[0], 1.0f);
            }
            if (numPos) {
                Hu3DMotionSpeedSet(model->mdlId3[1], 1.0f);
            }
            fn_1_5EC(0x6EB);
            VECSubtract(&camera->unk24, &camera->unk30, &dir);
            VECNormalize(&dir, &dir);
            camera->unk18 = *player->pos;
            camera->unk18.y = 100.0f;
            VECScale(&dir, &dir, 800.0f);
            dir.y *= 0.75f;
            VECAdd(&camera->unk18, &dir, &camera->unkC);
            camera->unk78 = 120.0f;
            camera->unk8 = 1;
            work->unk10++;
            work->unk14 = 0;
            break;
        case 1:
            num = 0;
            for (i = 0; i < 16; i++) {
                obj = &effect->obj[i];
                if (obj->unk14) {
                    num++;
                }
            }
            if (num == 0 || work->unk14 > 480) {
                Hu3DModelAttrSet(model->mdlId3[0], HU3D_MOTATTR_REV);
                Hu3DModelAttrSet(model->mdlId3[1], HU3D_MOTATTR_REV);
                fn_1_5EC(0x6EB);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 2:
            if (work->unk14 > 10) {
                model->unk6C = (HuVecF) { player->pos->x, 2000.0f, player->pos->z };
                Hu3DMotionShiftSet(model->mdlId5, model->motId[8], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                Hu3DModelAttrReset(model->mdlId5, HU3D_ATTR_DISPOFF);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 3:
            model->unk78 -= 0.75f;
            if (model->unk6C.y >= 150.0f && model->unk6C.y + model->unk78 < 150.0f) {
                player->mode = 30;
                player->modeTime = 0;
                player->subMode = 0;
                player->time = 0;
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
                fn_1_67D4(camera, 30, 20.0f, 0.95f, 95.0f);
                fn_1_12054(camera->cameraBit, &model->unk6C);
                fn_1_5EC(0x34C);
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
                fn_1_7C4(0x69);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 6:
            if (work->unk14 == 3) {
                fn_1_5EC(0x34D);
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
                    fn_1_614(work->seNo);
                    work->seNo = -1;
                }
                winNo = player->no;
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

void fn_1_11E30(M766_WORK *work)
{
    M766_STAGE *stage = &work->stage;
    M766_EFFECT *effect = &work->effect;
    M766_CAMERA *camera = &work->camera;
    M766_PLAYER *player = &work->player[0];
    effect->unk4 = 0;
    effect->unk8 = 0;
    camera->unkC = camera->unk24 = camera->unk3C = (HuVecF) { 0.0f, 1120.0f, 1366.0f };
    camera->unk18 = camera->unk30 = camera->unk48 = (HuVecF) { 0.0f, 387.0f, 495.0f };
    player->unk68 = 0;
    Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
}

void fn_1_11F70(void)
{
    s32 i;
    for (i = 0; i < 16; i++) {
        lbl_1_bss_28[i] = -1;
    }
    lbl_1_bss_48 = NULL;
}

void fn_1_11FC0(void)
{
    s32 i;
    if (lbl_1_bss_48) {
        HuMemDirectFree(lbl_1_bss_48);
        lbl_1_bss_48 = NULL;
    }
    for (i = 0; i < 16; i++) {
        lbl_1_bss_28[i] = -1;
    }
    lbl_1_bss_48 = NULL;
}
