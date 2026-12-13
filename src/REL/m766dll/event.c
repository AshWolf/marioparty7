#include "REL/nomath.h"
#include "REL/m766dll.h"

extern s32 lbl_1_bss_24;

HuVecF lbl_1_data_490 = { 0.0f, 2000.0f, -25987.5f };
HuVecF lbl_1_data_49C = { 0.0f, 0.0f, -26087.5f };
HuVecF lbl_1_data_4A8 = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_4B4 = { 0.0f, 2000.0f, 100.0f };
HuVecF lbl_1_data_4C0 = { 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_4CC = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_4D8 = { 0.0f, 0.0f, 0.0f };

void fn_1_FB0C(M766_WORK *work)
{
    M766_STAGE *model = &work->stage;
    M766_EFFECT *effect = &work->effect;
    M766_CAMERA *camera = &work->camera;
    M766_PLAYER *player = &work->player[0];
    s32 i;
    Hu3DMotionSet(model->mdlId5, model->motId[0]);
    Hu3DModelRotSet(model->mdlId5, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(model->mdlId5, HU3D_ATTR_DISPOFF);
    model->unk6C = (HuVecF) { 0.0f, 0.0f, -26807.5f };
    Hu3DMotionTimeSet(model->mdlId2[0], Hu3DMotionMaxTimeGet(model->mdlId2[0]));
    Hu3DMotionTimeSet(model->mdlId1, 0.0f);
    Hu3DMotionTimeSet(effect->mdlId4C, Hu3DMotionMaxTimeGet(effect->mdlId4C));
    Hu3DMotionTimeSet(model->mdlId2[1], Hu3DMotionMaxTimeGet(model->mdlId2[1]));
    camera->unkC = camera->unk24 = camera->unk3C = (HuVecF) { 0.0f, 205.0f, -26087.5f };
    camera->unk18 = camera->unk30 = camera->unk48 = (HuVecF) { 0.0f, 200.0f, -27237.5f };
    camera->unk78 = 40.0f;
    camera->unk8 = 1;
    fn_1_9AE0(player, 0, 0);
    *player->pos = (HuVecF) { 0.0f, 0.0f, 0.0f };
    player->rot->y = *player->unk64 = 0.0f;
    Hu3DModelAttrSet(player->mdlId, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 16; i++) {
        effect->obj[i].unk14 = 0;
    }
    Hu3DShadowPosSet(&lbl_1_data_490, &lbl_1_data_4A8, &lbl_1_data_49C);
    Hu3DModelShadowSet(model->mdlId5);
    work->unk10 = 0;
    work->unk14 = 0;
    if (work->seNo < 0) {
        work->seNo = fn_1_5EC(0x6F1);
    }
    lbl_1_bss_24 = -1;
}

#define M766_CLAMP(v, lo, hi) (((v) > (hi)) ? (hi) : (((v) < (lo)) ? (lo) : (v)))
#define M766_ANGLE(x, z) (180.0 * (atan2((x), (z)) / M_PI))
#define M766_WRAPD(x, z) ((M766_ANGLE(x, z) > 180.0) ? (M766_ANGLE(x, z) - 360.0) : ((M766_ANGLE(x, z) <= -180.0) ? (360.0 + M766_ANGLE(x, z)) : M766_ANGLE(x, z)))

extern s16 lbl_1_bss_20;

s32 fn_1_FDF8(M766_WORK *work)
{
    M766_STAGE *model = &work->stage;
    M766_EFFECT *effect = &work->effect;
    M766_CAMERA *camera = &work->camera;
    M766_PLAYER *player = &work->player[0];
    M766_EFFOBJ *obj = &effect->obj[0];
    M766_EFFSUB *sub = &effect->sub;
    float scale;
    float mag;
    float t;
    HuVecF dir;
    HuVecF target;
    HuVecF scr;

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
                fn_1_5EC(0x34F);
            }
            else if (work->unk14 == 47) {
                Hu3DMotionSpeedSet(model->mdlId1, 1.0f);
                fn_1_5EC(0x6DE);
            }
            else if (work->unk14 == 67) {
                fn_1_67D4(camera, 30, 20.0f, 0.95f, 95.0f);
            }
            else if (work->unk14 == 90) {
                fn_1_5EC(0x6E0);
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
                fn_1_5EC(0x34D);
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
                camera->unkC = camera->unk24 = camera->unk3C = (HuVecF) { 0.0f, 310.0f, 330.0f };
                camera->unk18 = camera->unk30 = camera->unk48 = (HuVecF) { 0.0f, 40.0f, 0.0f };
                sub->mode = 30;
                sub->pos = (HuVecF) { 0.0f, 0.0f, 0.0f };
                sub->rot = (HuVecF) { 90.0f, 225.0f, 0.0f };
                Hu3DModelAttrReset(sub->mdlId, HU3D_ATTR_DISPOFF);
                scale = 0.25f;
                Hu3DModelScaleSet(sub->mdlId, scale, scale, scale);
                obj->unk14 = 1;
                obj->pos = (HuVecF) { 50.0f, 0.0f, 0.0f };
                obj->rot = (HuVecF) { 0.0f, -45.0f, 0.0f };
                obj->mode = 70;
                obj->unk30 = 0;
                Hu3DModelAttrSet(model->mdlId5, HU3D_ATTR_DISPOFF);
                Hu3DMotionTimeSet(model->mdlId2[0], 0.0f);
                Hu3DShadowPosSet(&lbl_1_data_4B4, &lbl_1_data_4CC, &lbl_1_data_4C0);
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
                obj->unk62 = 8;
                obj->unk64 = 0;
                Hu3DMotionSpeedSet(model->mdlId3[1], 1.0f);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 13:
            if (work->unk14 > 20) {
                t = (work->unk14 - 20) / 20.0f;
                t = M766_CLAMP(t, 0.0f, 1.0f);
                target = obj->pos;
                target.y = 40.0f;
                VECSubtract(&target, &sub->pos, &dir);
                VECScale(&dir, &dir, 0.1f);
                VECAdd(&sub->pos, &dir, &sub->pos);
                scale = 0.25f * (1.0f - t);
                Hu3DModelScaleSet(sub->mdlId, scale, scale, scale);
                if (work->unk14 == 25) {
                    fn_1_5EC(0x6EC);
                }
                else if (work->unk14 == 40) {
                    sub->mode = 0;
                    sub->pos = (HuVecF) { 0.0f, 0.0f, 0.0f };
                    sub->rot = (HuVecF) { 0.0f, 0.0f, 0.0f };
                }
            }
            if (work->unk14 > 60) {
                obj->unk62 = 2;
                obj->unk64 = 1;
                lbl_1_data_4D8 = (HuVecF) { -10.0f, 0.0f, 10.0f };
                camera->unkC = (HuVecF) { 0.0f, 1120.0f, 1366.0f };
                camera->unk18 = (HuVecF) { 0.0f, 387.0f, 495.0f };
                camera->unk78 = 30.0f;
                camera->unk8 = 1;
                *player->pos = *player->unk60 = (HuVecF) { 0.0f, 0.0f, 1000.0f };
                player->rot->y = *player->unk64 = 180.0f;
                Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 14:
            if (lbl_1_bss_24 < 0) {
                lbl_1_bss_24 = fn_1_5EC(0x6ED);
            }
            else {
                Hu3D3Dto2D(&obj->pos, camera->cameraBit, &scr);
                fn_1_81C(lbl_1_bss_24, &(HuVecF) { scr.x, scr.y, scr.z }, 0, 1);
            }
            target = (HuVecF) { 900.0f, 0.0f, -30.0f };
            VECSubtract(&target, &obj->pos, &dir);
            dir.y = 0.0f;
            mag = VECMag(&dir);
            if (mag < 50.0f) {
                work->unk10++;
                work->unk14 = 0;
                if (lbl_1_bss_24 >= 0) {
                    fn_1_614(lbl_1_bss_24);
                    lbl_1_bss_24 = -1;
                }
                fn_1_5EC(0x6EB);
                obj->unk14 = 0;
                Hu3DModelAttrSet(model->mdlId3[0], HU3D_MOTATTR_REV);
                Hu3DModelAttrSet(model->mdlId3[1], HU3D_MOTATTR_REV);
                break;
            }
            if (mag != 0.0f) {
                VECNormalize(&dir, &dir);
            }
            VECScale(&dir, &dir, 1.8f);
            VECAdd(&lbl_1_data_4D8, &dir, &lbl_1_data_4D8);
            mag = VECMag(&lbl_1_data_4D8);
            if (mag > 15.0f) {
                VECScale(&lbl_1_data_4D8, &lbl_1_data_4D8, 15.0f / mag);
            }
            VECAdd(&obj->pos, &lbl_1_data_4D8, &obj->pos);
            if (mag != 0.0f) {
                VECNormalize(&lbl_1_data_4D8, &dir);
            }
            obj->rot.y = M766_WRAPD(dir.x, dir.z);
            break;
        case 15:
            if (work->unk14 > 45) {
                Hu3DMotionSpeedSet(model->mdlId3[1], 0.0f);
                Hu3DModelAttrReset(model->mdlId3[1], HU3D_MOTATTR_REV);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 16:
            Hu3DMotionSpeedSet(model->mdlId3[1], 1.0f);
            fn_1_5EC(0x6EB);
            Hu3DModelAttrSet(model->mdlId2[1], HU3D_MOTATTR_REV);
            Hu3DMotionSpeedSet(model->mdlId2[1], 0.5f);
            fn_1_5EC(0x6E4);
            lbl_1_bss_20 = 0;
            work->unk10++;
            work->unk14 = 0;
            break;
        case 17:
            if (work->unk14 < 30) {
                model->unk50 += 10.0f;
                if (work->unk14 == 15) {
                    Hu3DModelAttrSet(effect->mdlId4C, HU3D_MOTATTR_REV);
                    Hu3DMotionSpeedSet(effect->mdlId4C, 1.0f);
                }
            }
            else if (work->unk14 > 30) {
                if (lbl_1_bss_24 < 0) {
                    lbl_1_bss_24 = fn_1_5EC(0x6EE);
                }
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 18:
            if (work->unk14 == 10) {
                fn_1_5EC(0x6F2);
            }
            if (work->unk14 % 4 == 0) {
                effect->obj[lbl_1_bss_20].pos = (HuVecF) { 900.0f, 0.0f, 0.0f };
                effect->obj[lbl_1_bss_20].unk14 = 1;
                effect->obj[lbl_1_bss_20].mode = 50;
                effect->obj[lbl_1_bss_20].time = 0;
                effect->obj[lbl_1_bss_20].unk30 = 0;
                lbl_1_bss_20++;
                if (lbl_1_bss_20 >= 16) {
                    Hu3DModelAttrSet(model->mdlId3[0], HU3D_MOTATTR_REV);
                    Hu3DModelAttrSet(model->mdlId3[1], HU3D_MOTATTR_REV);
                    fn_1_5EC(0x6EB);
                    work->unk10++;
                    work->unk14 = 0;
                }
            }
            break;
        case 19:
            if (work->unk14 == 30) {
                if (lbl_1_bss_24 >= 0) {
                    fn_1_614(lbl_1_bss_24);
                    lbl_1_bss_24 = -1;
                }
            }
            else if (work->unk14 > 60) {
                Hu3DMotionSpeedSet(model->mdlId3[1], 0.0f);
                Hu3DModelAttrReset(model->mdlId3[0], HU3D_MOTATTR_REV);
                Hu3DModelAttrReset(model->mdlId3[1], HU3D_MOTATTR_REV);
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 20:
            if (work->unk14 > 10) {
                player->motNo = 5;
                player->motLoop = 0;
                work->unk10++;
                work->unk14 = 0;
            }
            break;
        case 21:
            if (work->unk14 > 45) {
                player->motNo = 0;
                player->motLoop = 1;
                Hu3DModelAttrReset(effect->mdlId4C, HU3D_MOTATTR_REV);
                Hu3DModelAttrReset(model->mdlId2[1], HU3D_MOTATTR_REV);
                Hu3DMotionSpeedSet(effect->mdlId4C, 0.0f);
                Hu3DMotionSpeedSet(model->mdlId2[1], 0.0f);
                work->unk10 = 0;
                work->unk14 = 0;
                return 1;
            }
            break;
    }
    if (work->unk10 >= 14 && work->unk10 <= 15) {
        if (player->pos->z > 600.0f) {
            player->motNo = 2;
            player->motLoop = 1;
            player->pos->z -= 8.0f;
        }
        else {
            player->motNo = 0;
            player->motLoop = 1;
            player->pos->z = 600.0f;
        }
    }
    work->unk14++;
    return 0;
}

void fn_1_10FF8(M766_WORK *work)
{
    M766_STAGE *model = &work->stage;
    M766_EFFECT *effect = &work->effect;
    M766_CAMERA *camera = &work->camera;
    fn_1_11E30(work);
    work->unk10 = 0;
    work->unk14 = 0;
}

s32 fn_1_11050(M766_WORK *work)
{
    M766_PLAYER *player = &work->player[0];
    if (player->unk70) {
        return fn_1_110A4(work);
    }
    else {
        return fn_1_1164C(work);
    }
}
