#define CharFXPlay CharFXPlay_s16Proto
#define Hu3D3Dto2D Hu3D3Dto2D_s16Proto
#include "REL/nomath.h"
#include "REL/m767dll.h"
#undef CharFXPlay
#undef Hu3D3Dto2D
/* This file passes CharFXPlay's character number and Hu3D3Dto2D's camera bits as unextended
   32-bit values: it saw int prototypes for both. */
s32 CharFXPlay(s32 charNo, s32 seId);
void Hu3D3Dto2D(HuVecF *src, s32 cameraBit, HuVecF *dst);

u32 lbl_1_data_278[16] = { 0xB00000, 0xB00001, 0xB00002, 0xB00015, 0xB00016, 0xB00018, 0xB0001B, 0xB00006, 0xAA0031, 0xB00013, 0xAA002A, 0xAA0063,
    0xAA0064, 0xAA0065, 0xB00029, 0xAA0066 };
u32 lbl_1_data_2B8[16] = { 0x91000E, 0x91000F, 0x910010, 0x910011, 0x910012, 0x910013, 0x910014, 0x910015, 0x910016, 0x910017, 0x910018, 0x910019,
    0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF };

void fn_1_7878(M767_PLAYER *player);
s32 fn_1_7F18(M767_PLAYER *player);
void fn_1_8B78(M767_COM *com, M767_PLAYER *player);
void fn_1_8C90(M767_COM *com);
void fn_1_8CC0(M767_COM *com);
s32 fn_1_889C(M767_PLAYER *player, HuVecF *dir, float rate);

#define M767_CLAMP(v, lo, hi) (((v) > (hi)) ? (hi) : (((v) < (lo)) ? (lo) : (v)))
#define M767_ABS(x) (((x) >= 0.0f) ? (x) : -(x))

void fn_1_5520(M767_PLAYER *player, s16 no, M767_WORK *work)
{
    M767_WORK *work2;
    M767_CAMERA *camera;
    OMOBJ *obj;
    s16 mdlId;
    u16 i;

    work2 = work;
    camera = &work2->camera;
    obj = NULL;
    memset(player, 0, sizeof(M767_PLAYER));
    player->work = work;
    player->unk10 = no;
    player->grpNo = GwPlayerConf[player->unk10].grpNo;
    player->charNo = GwPlayerConf[player->unk10].charNo;
    obj = omAddObjEx(work2->objman, 100, 1, 16, -1, NULL);
    player->obj = obj;
    player->height = CharModelHeightGet(player->charNo);
    player->unkC = 1;
    mdlId = CharModelCreate(player->charNo, 2);
    player->mdlId = mdlId;
    obj->mdlId[0] = mdlId;
    Hu3DModelShadowSet(mdlId);
    CharModelStepSet(player->charNo, 0);
    CharEffectLayerSet(2);
    for (i = 0; i < 16; i++) {
        obj->mtnId[i] = CharMotionCreate(player->charNo, lbl_1_data_278[i]);
        CharMotionSet(player->charNo, obj->mtnId[i]);
    }
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 1);
    Hu3DMotionSet(mdlId, obj->mtnId[0]);
    Hu3DModelCameraSet(mdlId, camera->cameraBit);
    Hu3DMotionShiftSet(mdlId, player->obj->mtnId[0], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
    player->motNo = player->unk9C = 0;
    player->unkA0 = 1;
    player->pos = (HuVecF) { 0.0f, 0.0f, 0.0f };
    player->rot = (HuVecF) { 0.0f, 0.0f, 0.0f };
    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2B8[player->charNo], HU_MEMNUM_OVL, HEAP_MODEL));
    player->mdlId2 = mdlId;
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, work2->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, 2);
    Hu3DModelShadowSet(player->mdlId);
    fn_1_8B78(&player->com, player);
}

void fn_1_58F0(M767_PLAYER *player)
{
    M767_WORK *work = player->work;

    fn_1_8C90(&player->com);
    if (player->obj) {
        CharModelKill(player->charNo);
        omDelObjEx(work->objman, player->obj);
        player->obj = NULL;
    }
    memset(player, 0, sizeof(M767_PLAYER));
}

#define M767_WRAP(a) (((a) > 180.0f) ? ((a) - 360.0f) : (((a) <= -180.0f) ? (360.0f + (a)) : (a)))

s32 fn_1_5968(M767_PLAYER *player)
{
    M767_WORK *work;
    M767_CAMERA *camera;
    M767_STAGE *stage;
    M767_MODEL *model;
    M767_COM *com;
    M767_STAGESUB *sub;
    M767_STAGEOBJ *obj;
    M767_STAGEOBJ *nearest;
    float pan;
    float vol;
    float shift;
    HuVecF *posP;
    HuVecF *dirP;
    s32 ret;
    s32 okF;
    s32 flag;
    s32 hookF;
    s32 i;
    float t;
    float dist;
    float minDist;
    float dx;
    float dz;
    float scale;
    Mtx mtx;
    HuVecF target;
    HuVecF dir;
    HuVecF out;
    HuVecF pos2;

    work = player->work;
    camera = &work->camera;
    stage = &work->stage;
    model = &work->model;
    com = &player->com;
    sub = &stage->sub;
    pos2 = player->pos;
    posP = &pos2;
    Hu3D3Dto2D(posP, camera->cameraBit, &out);
    t = 2.0f * ((out.x / 576.0f) - 0.5f);
    t = M767_CLAMP(t, -1.0f, 1.0f);
    pan = 64.0f + (16.0f * t);
    CharModelVoicePanSet(player->charNo, pan);
    t = out.y / 480.0f;
    t = M767_CLAMP(t, 0.0f, 1.0f);
    vol = 104.0f + (23.0f * t);
    CharModelVoiceVolSet(player->charNo, vol);
    ret = 0;
    minDist = 99999.99f;
    nearest = NULL;
    for (i = 0; i < 5; i++) {
        obj = &stage->obj[i];
        VECSubtract(&player->pos, &obj->pos, &dir);
        dir.y = 0.0f;
        dist = VECMag(&dir);
        if (dist < minDist) {
            nearest = obj;
            minDist = dist;
        }
    }
    player->stageObj = nearest;
    if (!player->stageObj) {
        return 0;
    }
    if (!player->unkD0 && !player->unkD4) {
        fn_1_8CC0(&player->com);
    }
    flag = TRUE;
    hookF = FALSE;
    switch (player->unk4) {
        case 0:
            fn_1_7878(player);
            if (work->mode == 4) {
                if (!player->unkD8) {
                    VECSubtract(&sub->pos, &player->pos, &dir);
                    dir.y = 0.0f;
                    dist = VECMag(&dir);
                    if (dist < 150.0f) {
                        player->rot.y = player->unk94;
                        player->unk4 = 10;
                        player->unk8 = 0;
                    }
                }
                else if (com->btn & 0x100) {
                    dx = player->pos.x - player->stageObj->pos.x;
                    dz = player->pos.z - player->stageObj->pos.z;
                    if (M767_ABS(M767_WRAP(180.0f - player->unk94)) < 45.0f && M767_ABS(dx) < 100.0f && dz >= 0.0f && dz < 250.0f
                        && player->stageObj->mode == 20) {
                        player->rot.y = player->unk94;
                        player->unk4 = 20;
                        player->unk8 = 0;
                    }
                }
            }
            break;
        case 10:
            if (sub->mode >= 20) {
                VECSubtract(&sub->pos, &player->pos, &dir);
                dir.y = 0.0f;
                dist = VECMag(&dir);
                if (dist != 0.0f) {
                    VECNormalize(&dir, &dir);
                }
                else {
                    dir.z = 1.0f;
                }
                if (fn_1_889C(player, &dir, 0.9f)) {
                    player->motNo = 0;
                    player->unkA0 = 1;
                    player->unk4++;
                    player->unk8 = 0;
                }
            }
            break;
        case 11:
            player->motNo = 10;
            player->unkA0 = 0;
            if (player->unk8 == 25) {
                player->unkD8 = 1;
            }
            else if (player->unk8 >= 30) {
                player->motNo = 11;
                player->unkA0 = 1;
                player->unk4++;
                player->unk8 = 0;
            }
            break;
        case 12:
            if (player->unk8 >= 30) {
                player->unk94 = player->unk98 = player->rot.y;
                player->unk4 = 0;
                player->unk8 = 0;
            }
            break;
        case 20:
            okF = TRUE;
            dx = player->pos.x - (player->stageObj->pos.x - 18.0f);
            dz = player->pos.z - player->stageObj->pos.z;
            if (M767_ABS(dx) > 8.0f) {
                okF = FALSE;
                player->pos.x += (dx < 0.0f) ? 4.0f : -4.0f;
            }
            if (dz > 170.0f) {
                okF = FALSE;
                player->pos.z -= 8.0f;
            }
            {
                HuVecF back = { 0.0f, 0.0f, -1.0f };
                dirP = &back;
                dir = *dirP;
            }
            if (!fn_1_889C(player, &dir, 0.9f)) {
                okF = FALSE;
            }
            player->motNo = 12;
            player->unkA0 = 1;
            if (okF) {
                player->pos.x = player->stageObj->pos.x - 18.0f;
                player->pos.z = 170.0f + player->stageObj->pos.z;
                player->rot.y = 180.0f;
                player->motNo = 15;
                player->unkA0 = 0;
                player->unk4++;
                player->unk8 = 0;
            }
            break;
        case 21:
            flag = FALSE;
            if (player->unk8 == 20) {
                Hu3DModelAttrSet(player->mdlId, HU3D_MOTATTR_PAUSE);
                if (player->stageObj->mode == 20) {
                    if (sub->unk8 == player->stageObj->no) {
                        sub->mode = 40;
                        sub->time = 0;
                        player->unk4 = 30;
                        player->unk8 = 0;
                        break;
                    }
                    player->stageObj->mode = 30;
                    player->stageObj->time = 0;
                }
            }
            if (player->unk8 == 40) {
                Hu3DModelAttrReset(player->mdlId, HU3D_MOTATTR_PAUSE);
            }
            if (player->unk8 < 20) {
                sub->rot.z = fn_1_1668(-90.0f, sub->rot.z, 0.5f);
            }
            else if (player->unk8 < 40) {
                sub->rot.z = fn_1_1668(90.0f, sub->rot.z, 0.5f);
            }
            if (player->unk8 < 20) {
                sub->rot.x = fn_1_1668(-90.0f, sub->rot.x, 0.7f);
            }
            else if (player->unk8 > 40) {
                sub->rot.x = fn_1_1668(0.0f, sub->rot.x, 0.7f);
                sub->rot.z = fn_1_1668(0.0f, sub->rot.z, 0.5f);
            }
            if (player->unk8 > 15 && player->unk8 < 40) {
                hookF = TRUE;
            }
            if (player->unk8 > 50) {
                player->motNo = 11;
                player->unkA0 = 1;
                player->unk4++;
                player->unk8 = 0;
            }
            break;
        case 22:
            flag = FALSE;
            if (player->unk8 > 5) {
                player->unk94 = player->unk98 = player->rot.y;
                player->unk4 = 0;
                player->unk8 = 0;
            }
            break;
        case 30:
            player->unk4++;
            player->unk8 = 0;
        case 31:
            flag = FALSE;
            hookF = TRUE;
            if (player->unk8 > 5) {
                player->stageObj->mode = 40;
                player->stageObj->time = 0;
                player->unkDC = player->unkD8 = 0;
                player->motNo = 0;
                player->unkA0 = 1;
                player->unk4++;
                player->unk8 = 0;
            }
            break;
        case 32:
            if (player->unk8 > 45) {
                player->motNo = 11;
                player->unkA0 = 1;
                player->unk4++;
                player->unk8 = 0;
            }
            break;
        case 33:
            if (player->unk8 > 30) {
                player->unk94 = player->unk98 = player->rot.y;
                if (!player->unkD4) {
                    player->unk4 = 0;
                    player->unk8 = 0;
                }
                else {
                    player->unk4 = 60;
                    player->unk8 = 0;
                }
            }
            break;
        case 40:
            Hu3DModelAttrSet(player->mdlId, HU3D_ATTR_DISPOFF);
            break;
        case 50:
            if (fn_1_7F18(player)) {
                player->unk4 = 90;
                player->unk8 = 0;
            }
            break;
        case 60:
            if (player->unkD8 && player->unkDC) {
                ret = 1;
                player->unk4++;
                player->unk8 = 0;
            }
            break;
        case 61:
            if (player->unk8 >= 40) {
                ret = 1;
                player->unk4++;
                player->unk8 = 0;
            }
            break;
        case 62:
            target = (HuVecF) { 0.0f, 0.0f, -550.0f };
            VECSubtract(&target, &player->pos, &dir);
            dir.y = 0.0f;
            dist = VECMag(&dir);
            if (dist < 20.0f) {
                player->unk4++;
                player->unk8 = 0;
            }
            else {
                VECNormalize(&dir, &dir);
                fn_1_889C(player, &dir, 0.94f);
                player->motNo = 13;
                player->unkA0 = 1;
                VECScale(&dir, &dir, 12.0f);
                VECAdd(&player->pos, &dir, &player->pos);
            }
            break;
        case 63:
            dir = (HuVecF) { 0.0f, 0.0f, -1.0f };
            if (fn_1_889C(player, &dir, 0.9f)) {
                player->motNo = 11;
                player->unkA0 = 1;
                player->unk4++;
                player->unk8 = 0;
            }
            else {
                player->motNo = 12;
                player->unkA0 = 1;
            }
            break;
        case 64:
            if (work->unk3BC) {
                player->unk4++;
                player->unk8 = 0;
            }
            break;
        case 65:
            target = (HuVecF) { 0.0f, 0.0f, -1250.0f };
            VECSubtract(&target, &player->pos, &dir);
            dir.y = 0.0f;
            dist = VECMag(&dir);
            if (dist < 20.0f) {
                player->motNo = 14;
                player->unkA0 = 0;
                player->unk4++;
                player->unk8 = 0;
            }
            else {
                VECNormalize(&dir, &dir);
                fn_1_889C(player, &dir, 0.94f);
                player->motNo = 13;
                player->unkA0 = 1;
                VECScale(&dir, &dir, 12.0f);
                VECAdd(&player->pos, &dir, &player->pos);
            }
            break;
        case 66:
            if (player->unk8 == 14) {
                player->motNo = 0;
                player->unkA0 = 1;
                player->unkDC = player->unkD8 = 0;
                sub->mode = 50;
                fn_1_590(0x6F6);
                player->unk4++;
                player->unk8 = 0;
            }
            break;
        case 67:
            t = player->unk8 / 45.0f;
            t = M767_CLAMP(t, 0.0f, 1.0f);
            sub->rot.z = 630.0f * t;
            target = (HuVecF) { 0.0f, 460.0f, -1600.0f };
            VECSubtract(&target, &sub->pos, &dir);
            dist = VECMag(&dir);
            if (player->unk8 > 60) {
                sub->pos = target;
                player->unk4++;
                player->unk8 = 0;
            }
            else {
                VECNormalize(&dir, &dir);
                VECScale(&dir, &dir, 10.0f);
                VECAdd(&sub->pos, &dir, &sub->pos);
                if (player->unk8 > 30) {
                    dir = (HuVecF) { 0.0f, 0.0f, 1.0f };
                    fn_1_1784(sub->mdlIdA, 1, &dir, 0.1f);
                }
                scale = 0.25f + (0.75f * t);
                Hu3DModelScaleSet(sub->mdlIdA, scale, scale, scale);
            }
            break;
        case 68:
            t = player->unk8 / 30.0f;
            t = M767_CLAMP(t, 0.0f, 1.0f);
            sub->pos.z = -1600.0f + (-300.0f * t);
            dir = (HuVecF) { 0.0f, 0.0f, 1.0f };
            fn_1_889C(player, &dir, 0.9f);
            if (player->unk8 > 60) {
                player->motNo = 7;
                player->unkA0 = 0;
                player->unk4++;
                player->unk8 = 0;
            }
            break;
        case 69:
            sub->rot.z = M767_CLAMP(sub->rot.z - 10.0f, -90.0f, 90.0f);
            if (player->unk8 > 45) {
                fn_1_590(0x6F7);
                player->unk4++;
                player->unk8 = 0;
            }
            break;
        case 70:
            t = player->unk8 / 30.0f;
            t = M767_CLAMP(t, 0.0f, 1.0f);
            scale = 1.0f - t;
            Hu3DModelScaleSet(sub->mdlIdA, scale, scale, scale);
            if (player->unk8 > 45) {
                sub->mode = 0;
                Hu3DModelAttrSet(model->mdlId1, HU3D_MOTATTR_REV);
                Hu3DMotionSpeedSet(model->mdlId1, 1.0f);
                fn_1_590(0x6F8);
                player->unk4++;
                player->unk8 = 0;
            }
            break;
        case 71:
            if (player->unk8 == 22) {
                fn_1_590(0x6F4);
            }
            else if (player->unk8 > 90) {
                if (player->charNo == 0) {
                    player->unk9C = player->motNo = 1;
                    Hu3DModelAttrReset(player->mdlId, HU3D_MOTATTR_LOOP);
                    Hu3DMotionSet(player->mdlId, player->motId[player->unk9C]);
                    CharMotionSet(player->charNo, player->obj->mtnId[player->unk9C]);
                }
                player->unk4++;
                player->unk8 = 0;
            }
            break;
        case 72:
            dir = (HuVecF) { 0.0f, 0.0f, -1.0f };
            fn_1_889C(player, &dir, 0.9f);
            target = (HuVecF) { 0.0f, 0.0f, -4000.0f };
            VECSubtract(&target, &player->pos, &dir);
            dir.y = 0.0f;
            dist = VECMag(&dir);
            if (dist < 20.0f) {
                player->motNo = 0;
                player->unkA0 = 1;
                player->unk4 = 90;
                player->unk8 = 0;
            }
            else {
                VECNormalize(&dir, &dir);
                player->motNo = 2;
                player->unkA0 = 1;
                VECScale(&dir, &dir, 12.0f);
                VECAdd(&player->pos, &dir, &player->pos);
            }
            break;
        case 90:
            break;
    }
    if ((s16)player->unk9C != player->motNo && Hu3DMotionShiftIDGet(player->mdlId) < 0) {
        shift = 4.0f;
        player->unk9C = player->motNo;
        Hu3DModelAttrReset(player->mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionShiftSet(player->mdlId, player->obj->mtnId[player->unk9C], 0.0f, shift, player->unkA0 ? HU3D_MOTATTR_LOOP : HU3D_MOTATTR_NONE);
    }
    if (player->unkD8 && sub->mode != 0 && sub->mode != 60) {
        if (!hookF) {
            Hu3DModelObjMtxGet(player->mdlId, CharModelItemHookGet(player->charNo, 2, 0), mtx);
            target.x = mtx[0][3];
            target.y = mtx[1][3];
            target.z = mtx[2][3];
            VECSubtract(&target, &sub->pos, &dir);
            dist = VECMag(&dir);
            if (!player->unkDC && dist > 20.0f) {
                VECScale(&dir, &dir, 0.2f);
            }
            else if (!player->unkDC) {
                player->unkDC = 1;
                dir = (HuVecF) { 0.0f, -1.0f, 0.0f };
                if (sub->unk10) {
                    fn_1_1784(sub->mdlIdA, 1, &dir, 1.0f);
                }
                else {
                    fn_1_1784(sub->mdlIdB, 1, &dir, 1.0f);
                }
            }
            VECAdd(&sub->pos, &dir, &sub->pos);
            if (sub->pos.y <= 70.0f) {
                sub->pos.y = 70.0f;
            }
        }
        else {
            target.x = player->stageObj->pos.x;
            target.y = 78.0f + player->stageObj->pos.y;
            target.z = 100.0f + player->stageObj->pos.z;
            VECSubtract(&target, &sub->pos, &dir);
            dist = VECMag(&dir);
            VECScale(&dir, &dir, 0.2f);
            VECAdd(&sub->pos, &dir, &sub->pos);
        }
        if (flag) {
            if (player->unkDC) {
                sub->rot.y = M767_WRAP(180.0f + player->rot.y);
            }
            else {
                s32 fastF;
                dir = (HuVecF) { 0.0f, -1.0f, 0.0f };
                fastF = FALSE;
                if (player->unk4 >= 20 && player->unk4 < 30) {
                    fastF = TRUE;
                }
                t = fastF ? 0.4f : 0.1f;
                if (sub->unk10) {
                    fn_1_1784(sub->mdlIdA, 1, &dir, t);
                }
                else {
                    fn_1_1784(sub->mdlIdB, 1, &dir, t);
                }
                sub->rot.y = fn_1_1668(M767_WRAP(180.0f + player->rot.y), sub->rot.y, 0.9f);
            }
        }
    }
    player->pos.x = M767_CLAMP(player->pos.x, -600.0f, 600.0f);
    if (work->mode == 4) {
        player->pos.z = M767_CLAMP(player->pos.z, -600.0f, 600.0f);
    }
    omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
    omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
    player->unkB0 = player->pos;
    player->unk8++;
    return ret;
}

#define M767_STKDEG(com) (180.0 * (atan2((com)->stkX, -(com)->stkY) / M_PI))

void fn_1_7878(M767_PLAYER *player)
{
    M767_WORK *work;
    M767_COM *com;
    float angle;
    float speed;
    HuVecF dir;

    work = player->work;
    com = &player->com;
    player->unkC8 = 10.0f * (sqrtf(((float)com->stkX * (float)com->stkX) + ((float)com->stkY * (float)com->stkY)) / 56.0f);
    angle = 0.0f;
    if (player->unkC8 >= 0.001f) {
        angle = (M767_STKDEG(com) > 180.0) ? M767_STKDEG(com) - 360.0 : ((M767_STKDEG(com) <= -180.0) ? 360.0 + M767_STKDEG(com) : M767_STKDEG(com));
    }
    if (work->mode != 4) {
        player->unkC8 = 0.0f;
    }
    player->motNo = player->unkD8 ? 11 : 0;
    player->unkA0 = 1;
    if (player->unkC8 >= 0.001f) {
        if (player->unkC8 > 6.0f) {
            player->motNo = player->unkD8 ? 13 : 2;
            player->unkA0 = 1;
        }
        else {
            player->motNo = player->unkD8 ? 12 : 1;
            player->unkA0 = 1;
        }
        player->unk98 = angle;
    }
    player->unk94 = fn_1_1668(player->unk98, player->unk94, 0.4f);
    speed = 1.0f;
    dir.x = speed * (player->unkC8 * HuSin(player->unk94));
    dir.z = speed * (player->unkC8 * HuCos(player->unk94));
    player->pos.x += dir.x;
    player->pos.z += dir.z;
    player->rot.y = player->unk94;
}


s32 fn_1_7F18(M767_PLAYER *player)
{
    float t;
    float scaleXZ;
    float scaleY;

    switch (player->unk6) {
        case 0:
            omVibrate(player->unk10, 30, 20, 0);
            CharFXPlay(player->charNo, 0x204);
            player->motNo = 0;
            player->unkA0 = 1;
            Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
            player->unk6++;
            player->unkA = 0;
        case 1:
            t = player->unkA / 15.0f;
            t = M767_CLAMP(t, 0.0f, 1.0f);
            scaleXZ = 1.0f + (0.5f * t);
            scaleY = 0.05f + (0.95f * (1.0f - t));
            Hu3DModelScaleSet(player->mdlId, scaleXZ, scaleY, scaleXZ);
            if (player->unkA >= 15) {
                Hu3DMotionClusterSpeedSet(player->mdlId2, 0, 2.0f);
                Hu3DMotionClusterTimeSet(player->mdlId2, 0, 0.0f);
                Hu3DModelClusterAttrReset(player->mdlId2, 0, HU3D_CLUSTER_ATTR_LOOP);
                Hu3DModelClusterAttrSet(player->mdlId2, 0, HU3D_CLUSTER_ATTR_PAUSE);
                Hu3DModelAttrReset(player->mdlId2, HU3D_ATTR_DISPOFF);
                Hu3DModelScaleSet(player->mdlId2, 0.0f, 1.0f, 0.0f);
                Hu3DModelScaleSet(player->mdlId, 1.05f, 0.05f, 1.05f);
                Hu3DModelPosSet(player->mdlId2, player->pos.x, 10.0f + player->pos.y, player->pos.z);
                Hu3DModelRotSet(player->mdlId2, 0.0f, player->rot.y, 0.0f);
                player->unkD0 = 1;
                player->unk6++;
                player->unkA = 0;
            }
            break;
        case 2:
            t = player->unkA / 4.0f;
            t = M767_CLAMP(t, 0.0f, 1.0f);
            Hu3DModelScaleSet(player->mdlId2, t, 1.0f, t);
            t = player->unkA / 8.0f;
            t = 1.0f - M767_CLAMP(t, 0.0f, 1.0f);
            Hu3DModelScaleSet(player->mdlId, 1.05f * t, 0.05f, 1.05f * t);
            if (player->pos.x < -520.0f) {
                player->pos.x += 10.0f;
            }
            if (player->pos.x > 520.0f) {
                player->pos.x -= 10.0f;
            }
            if (player->pos.z < -520.0f) {
                player->pos.z += 10.0f;
            }
            if (player->pos.z > 520.0f) {
                player->pos.z -= 10.0f;
            }
            Hu3DModelPosSet(player->mdlId2, player->pos.x, 10.0f + player->pos.y, player->pos.z);
            if (player->unkA >= 15) {
                Hu3DModelAttrSet(player->mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
                player->unkCC = sqrtf(150.0f);
                player->unk6++;
                player->unkA = 0;
            }
            break;
        case 3:
            break;
    }
    player->unkA++;
    return 0;
}

void fn_1_8640(HuVecF *pos, s16 cameraBit, HuVecF *out)
{
    s16 i;
    HU3D_CAMERA *camera;
    float x;
    float y;
    Mtx mtx;
    HuVecF v;
    for (i = 0; i < 16; i++) {
        if (cameraBit & (1 << i)) {
            break;
        }
    }
    camera = &Hu3DCamera[i];
    MTXLookAt(mtx, &camera->pos, &camera->up, &camera->target);
    MTXMultVec(mtx, pos, &v);
    x = 1.2f * (v.z * (sin(M_PI * (camera->fov / 2.0f) / 180.0) / cos(M_PI * (camera->fov / 2.0f) / 180.0)));
    y = v.z * (sin(M_PI * (camera->fov / 2.0f) / 180.0) / cos(M_PI * (camera->fov / 2.0f) / 180.0));
    out->x = 288.0f + v.x * (288.0f / -x);
    out->y = 240.0f + v.y * (240.0f / y);
    out->z = -v.z;
}

s32 fn_1_889C(M767_PLAYER *player, HuVecF *dir, float rate)
{
    s32 ret = 0;
    float yaw;
    float angle;
    float dot;
    float ac;
    HuVecF fwd;
    HuVecF d;
    fwd.x = sin(M_PI * player->rot.y / 180.0);
    fwd.y = 0.0f;
    fwd.z = cos(M_PI * player->rot.y / 180.0);
    d.x = dir->x;
    d.y = 0.0f;
    d.z = dir->z;
    if (d.x || d.z) {
        PSVECNormalize(&d, &d);
    }
    else {
        d.z = 1.0f;
    }
    dot = PSVECDotProduct(&fwd, &d);
    ac = acos(dot);
    angle = 180.0 * (ac / M_PI);
    yaw = 180.0 * (atan2(d.x, d.z) / M_PI);
    yaw = (yaw > 180.0f) ? yaw - 360.0f : (yaw <= -180.0f) ? 360.0f + yaw : yaw;
    if (M767_ABS(angle) > 3.0f) {
        player->motNo = 1;
        player->unkA0 = 1;
        player->rot.y = fn_1_1668(yaw, player->rot.y, rate);
    }
    else {
        player->motNo = 0;
        player->unkA0 = 1;
        ret = 1;
    }
    return ret;
}

void fn_1_8B78(M767_COM *com, M767_PLAYER *player)
{
    M767_PLAYER *player2 = player;

    memset(com, 0, sizeof(M767_COM));
    com->player = player;
    com->type = GwPlayerConf[player2->unk10].type;
    com->dif = (GwPlayerConf[player2->unk10].comDif == 3) ? 0 : (GwPlayerConf[player2->unk10].comDif == 2) ? 1 : (GwPlayerConf[player2->unk10].comDif == 1) ? 2 : 3;
    com->padNo = GwPlayerConf[player2->unk10].padNo;
    com->unk10 = 0;
}

void fn_1_8C90(M767_COM *com)
{
    memset(com, 0, sizeof(M767_COM));
}
