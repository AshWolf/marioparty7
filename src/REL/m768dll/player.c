#include "REL/m768dll.h"

u32 lbl_1_data_E0[16] = { 0xB00000, 0xB00001, 0xB00002, 0xB00015, 0xB00016, 0xB00018, 0xB0001B, 0xB00006, 0xAA0031, 0xAA0059, 0xAA002A, 0xAA0063,
    0xAA0064, 0xAA0065, 0xB00029, 0xAA0066 };
u32 lbl_1_data_120[16] = { 0x920013, 0x920014, 0x920015, 0x920016, 0x920017, 0x920018, 0x920019, 0x92001A, 0x92001B, 0x92001C, 0x92001D, 0x92001E,
    0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF };

void fn_1_72C8(M768_PLAYER *player);
s32 fn_1_7958(M768_PLAYER *player);
void fn_1_85B8(M768_COM *com, M768_PLAYER *player);
void fn_1_8774(M768_COM *com);
void fn_1_87A4(M768_COM *com);
void fn_1_AA88(M768_OBJECT *object, s16 no);

void fn_1_4A50(M768_PLAYER *player, s16 no, M768_WORK *work)
{
    M768_WORK *work2;
    M768_CAMERA *camera;
    OMOBJ *obj;
    s16 mdlId;
    u16 i;

    work2 = work;
    camera = &work2->camera;
    obj = NULL;
    memset(player, 0, sizeof(M768_PLAYER));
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
        obj->mtnId[i] = CharMotionCreate(player->charNo, lbl_1_data_E0[i]);
        CharMotionSet(player->charNo, obj->mtnId[i]);
    }
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 1);
    Hu3DMotionSet(mdlId, obj->mtnId[0]);
    Hu3DModelCameraSet(mdlId, camera->cameraBit);
    Hu3DMotionShiftSet(mdlId, player->obj->mtnId[0], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
    player->motNo = player->unk8C = 0;
    player->unk90 = 1;
    player->pos = (HuVecF) { lbl_1_data_190[0].x, 0.0f, -150.0f };
    player->rot = (HuVecF) { 0.0f, 180.0f, 0.0f };
    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_120[player->charNo], HU_MEMNUM_OVL, HEAP_MODEL));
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
    fn_1_85B8(&player->com, player);
}

void fn_1_4E30(M768_PLAYER *player)
{
    M768_WORK *work = player->work;

    fn_1_8774(&player->com);
    if (player->obj) {
        CharModelKill(player->charNo);
        omDelObjEx(work->objman, player->obj);
        player->obj = NULL;
    }
    memset(player, 0, sizeof(M768_PLAYER));
}

void fn_1_85B8(M768_COM *com, M768_PLAYER *player)
{
    M768_PLAYER *player2 = player;

    memset(com, 0, sizeof(M768_COM));
    com->player = player;
    com->type = GwPlayerConf[player2->unk10].type;
    com->dif = (GwPlayerConf[player2->unk10].comDif == 3) ? 0 : (GwPlayerConf[player2->unk10].comDif == 2) ? 1 : (GwPlayerConf[player2->unk10].comDif == 1) ? 2 : 3;
    com->padNo = GwPlayerConf[player2->unk10].padNo;
    com->unk1E = 0;
    com->unk1C = (com->dif == 3) ? (frand() % 60) + 90 : (com->dif == 2) ? (frand() % 30) + 60 : (com->dif == 1) ? (frand() % 15) + 15 : 0;
}

void fn_1_8774(M768_COM *com)
{
    memset(com, 0, sizeof(M768_COM));
}

#define M768_CLAMP(v, lo, hi) (((v) > (hi)) ? (hi) : (((v) < (lo)) ? (lo) : (v)))
#define M768_WRAP(a) (((a) > 180.0f) ? ((a) - 360.0f) : (((a) <= -180.0f) ? (360.0f + (a)) : (a)))

s32 fn_1_4EA8(M768_PLAYER *player)
{
    M768_WORK *work;
    M768_CAMERA *camera;
    M768_STAGE *stage;
    M768_MODEL *model;
    M768_COM *com;
    M768_STAGESUB *sub;
    HuVecF *posP;
    s32 ret;
    s32 flag;
    s32 hookF;
    float t;
    float dist;
    float scale;
    float pan;
    float vol;
    float shift;
    HuVecF pos2;
    HuVecF out;
    HuVecF dir;
    HuVecF target;
    Mtx mtx;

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
    t = M768_CLAMP(t, -1.0f, 1.0f);
    pan = 64.0f + (16.0f * t);
    CharModelVoicePanSet(player->charNo, pan);
    t = out.y / 480.0f;
    t = M768_CLAMP(t, 0.0f, 1.0f);
    vol = 104.0f + (23.0f * t);
    CharModelVoiceVolSet(player->charNo, vol);
    ret = 0;
    if (!player->unkB4 && !player->unkB8) {
        fn_1_87A4(&player->com);
    }
    flag = TRUE;
    hookF = FALSE;
    switch (player->unk4) {
        case 0:
            fn_1_72C8(player);
            break;
        case 80:
            Hu3DModelAttrSet(player->mdlId, HU3D_ATTR_DISPOFF);
            break;
        case 100:
            if (fn_1_7958(player)) {
                player->unk4 = 160;
                player->unk6 = 0;
            }
            break;
        case 120:
            if (sub->mode >= 40) {
                VECSubtract(&sub->pos, &player->pos, &dir);
                dir.y = 0.0f;
                dist = VECMag(&dir);
                if (dist != 0.0f) {
                    VECNormalize(&dir, &dir);
                }
                else {
                    dir.z = 1.0f;
                }
                if (fn_1_82DC(player, &dir, 0.9f) && dist <= 120.0f) {
                    player->motNo = 0;
                    player->unk90 = 1;
                    player->unk4++;
                    player->unk6 = 0;
                }
                else if (dist > 120.0f) {
                    player->motNo = 2;
                    player->unk90 = 1;
                    VECScale(&dir, &dir, 20.0f);
                    VECAdd(&player->pos, &dir, &player->pos);
                }
            }
            break;
        case 121:
            player->motNo = 10;
            player->unk90 = 0;
            if (player->unk6 == 25) {
                player->unkBC = 1;
            }
            else if (player->unk6 >= 30) {
                player->motNo = 11;
                player->unk90 = 1;
                player->unk4++;
                player->unk6 = 0;
            }
            break;
        case 122:
            if (player->unk6 >= 30) {
                player->unk4++;
                player->unk6 = 0;
            }
            break;
        case 123:
            target = (HuVecF) { 0.0f, 0.0f, -550.0f };
            VECSubtract(&target, &player->pos, &dir);
            dir.y = 0.0f;
            dist = VECMag(&dir);
            if (dist < 20.0f) {
                player->unk4++;
                player->unk6 = 0;
            }
            else {
                VECNormalize(&dir, &dir);
                fn_1_82DC(player, &dir, 0.94f);
                player->motNo = 13;
                player->unk90 = 1;
                VECScale(&dir, &dir, 12.0f);
                VECAdd(&player->pos, &dir, &player->pos);
            }
            break;
        case 124:
            dir = (HuVecF) { 0.0f, 0.0f, -1.0f };
            if (fn_1_82DC(player, &dir, 0.9f)) {
                player->motNo = 11;
                player->unk90 = 1;
                player->unk4++;
                player->unk6 = 0;
            }
            else {
                player->motNo = 12;
                player->unk90 = 1;
            }
            break;
        case 125:
            if (work->unk2E0) {
                player->unk4++;
                player->unk6 = 0;
            }
            break;
        case 126:
            target = (HuVecF) { 0.0f, 0.0f, -1250.0f };
            VECSubtract(&target, &player->pos, &dir);
            dir.y = 0.0f;
            dist = VECMag(&dir);
            if (dist < 20.0f) {
                player->motNo = 14;
                player->unk90 = 0;
                player->unk4++;
                player->unk6 = 0;
            }
            else {
                VECNormalize(&dir, &dir);
                fn_1_82DC(player, &dir, 0.94f);
                player->motNo = 13;
                player->unk90 = 1;
                VECScale(&dir, &dir, 12.0f);
                VECAdd(&player->pos, &dir, &player->pos);
            }
            break;
        case 127:
            if (player->unk6 == 14) {
                player->motNo = 0;
                player->unk90 = 1;
                player->unkBC = player->unkC0 = 0;
                sub->mode = 100;
                fn_1_59C(0x709);
                player->unk4++;
                player->unk6 = 0;
            }
            break;
        case 128:
            t = player->unk6 / 45.0f;
            t = M768_CLAMP(t, 0.0f, 1.0f);
            sub->rot.z = 630.0f * t;
            target = (HuVecF) { 0.0f, 460.0f, -1600.0f };
            VECSubtract(&target, &sub->pos, &dir);
            dist = VECMag(&dir);
            if (player->unk6 > 60) {
                sub->pos = target;
                player->unk4++;
                player->unk6 = 0;
            }
            else {
                VECNormalize(&dir, &dir);
                VECScale(&dir, &dir, 10.0f);
                VECAdd(&sub->pos, &dir, &sub->pos);
                if (player->unk6 > 30) {
                    dir = (HuVecF) { 0.0f, 0.0f, 1.0f };
                    fn_1_BE4(sub->mdlId, 1, &dir, 0.1f);
                }
                scale = 0.25f + (0.75f * t);
                Hu3DModelScaleSet(sub->mdlId, scale, scale, scale);
            }
            break;
        case 129:
            t = player->unk6 / 30.0f;
            t = M768_CLAMP(t, 0.0f, 1.0f);
            sub->pos.z = -1600.0f + (-300.0f * t);
            dir = (HuVecF) { 0.0f, 0.0f, 1.0f };
            fn_1_82DC(player, &dir, 0.9f);
            if (player->unk6 > 60) {
                player->motNo = 7;
                player->unk90 = 0;
                player->unk4++;
                player->unk6 = 0;
            }
            break;
        case 130:
            sub->rot.z = M768_CLAMP(sub->rot.z - 10.0f, -90.0f, 90.0f);
            if (player->unk6 > 45) {
                fn_1_59C(0x70A);
                player->unk4++;
                player->unk6 = 0;
            }
            break;
        case 131:
            t = player->unk6 / 30.0f;
            t = M768_CLAMP(t, 0.0f, 1.0f);
            scale = 1.0f - t;
            Hu3DModelScaleSet(sub->mdlId, scale, scale, scale);
            if (player->unk6 > 45) {
                sub->mode = 0;
                Hu3DModelAttrSet(model->mdlId1, HU3D_MOTATTR_REV);
                Hu3DMotionSpeedSet(model->mdlId1, 1.0f);
                fn_1_59C(0x70B);
                player->unk4++;
                player->unk6 = 0;
            }
            break;
        case 132:
            if (player->unk6 == 22) {
                fn_1_59C(0x707);
            }
            else if (player->unk6 > 90) {
                if (player->charNo == 0) {
                    player->unk8C = player->motNo = 1;
                    Hu3DModelAttrReset(player->mdlId, HU3D_MOTATTR_LOOP);
                    Hu3DMotionSet(player->mdlId, player->motId[player->unk8C]);
                    CharMotionSet(player->charNo, player->obj->mtnId[player->unk8C]);
                }
                player->unk4++;
                player->unk6 = 0;
            }
            break;
        case 133:
            dir = (HuVecF) { 0.0f, 0.0f, -1.0f };
            fn_1_82DC(player, &dir, 0.9f);
            target = (HuVecF) { 0.0f, 0.0f, -4000.0f };
            VECSubtract(&target, &player->pos, &dir);
            dir.y = 0.0f;
            dist = VECMag(&dir);
            if (dist < 20.0f) {
                player->motNo = 0;
                player->unk90 = 1;
                player->unk4 = 160;
                player->unk6 = 0;
            }
            else {
                VECNormalize(&dir, &dir);
                player->motNo = 2;
                player->unk90 = 1;
                VECScale(&dir, &dir, 12.0f);
                VECAdd(&player->pos, &dir, &player->pos);
            }
            break;
        case 140:
        case 160:
            break;
    }
    if ((s16)player->unk8C != player->motNo && Hu3DMotionShiftIDGet(player->mdlId) < 0) {
        shift = 4.0f;
        player->unk8C = player->motNo;
        Hu3DModelAttrReset(player->mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionShiftSet(player->mdlId, player->obj->mtnId[player->unk8C], 0.0f, shift, player->unk90 ? HU3D_MOTATTR_LOOP : HU3D_MOTATTR_NONE);
    }
    if (player->unkBC && sub->mode != 0 && sub->mode != 120) {
        if (!hookF) {
            Hu3DModelObjMtxGet(player->mdlId, CharModelItemHookGet(player->charNo, 2, 0), mtx);
            target.x = mtx[0][3];
            target.y = mtx[1][3];
            target.z = mtx[2][3];
            VECSubtract(&target, &sub->pos, &dir);
            dist = VECMag(&dir);
            if (!player->unkC0 && dist > 20.0f) {
                VECScale(&dir, &dir, 0.2f);
            }
            else if (!player->unkC0) {
                player->unkC0 = 1;
                dir = (HuVecF) { 0.0f, -1.0f, 0.0f };
                fn_1_BE4(sub->mdlId, 1, &dir, 1.0f);
            }
            VECAdd(&sub->pos, &dir, &sub->pos);
            if (sub->pos.y <= 70.0f) {
                sub->pos.y = 70.0f;
            }
        }
        if (flag) {
            if (player->unkC0) {
                sub->rot.y = M768_WRAP(180.0f + player->rot.y);
            }
            else {
                s32 fastF;
                HuVecF *dirP;
                dirP = &(HuVecF) { 0.0f, -1.0f, 0.0f };
                dir = *dirP;
                fastF = FALSE;
                if (player->unk4 >= 40 && player->unk4 < 50) {
                    fastF = TRUE;
                }
                t = fastF ? 0.4f : 0.1f;
                fn_1_BE4(sub->mdlId, 1, &dir, t);
                sub->rot.y = fn_1_1760(M768_WRAP(180.0f + player->rot.y), sub->rot.y, 0.9f);
            }
        }
    }
    player->pos.x = M768_CLAMP(player->pos.x, -400.0f, 400.0f);
    if (work->mode == 4) {
        player->pos.z = M768_CLAMP(player->pos.z, -200.0f, -150.0f);
    }
    omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
    omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
    player->unk6++;
    return ret;
}

#define M768_STKDEG(com) (180.0 * (atan2((com)->stkX, -(com)->stkY) / M_PI))
#define M768_OBJV(object, player) ((object)->unkC[(player)->unkC6])

void fn_1_63D4(M768_PLAYER *player)
{
    M768_WORK *work;
    M768_COM *com;
    M768_OBJECT *object;
    s32 i;
    s16 idx;
    float angle;
    float dx;
    float dz;
    float speed;
    float scaleY;
    HuVecF dir;

    work = player->work;
    com = &player->com;
    object = &work->object;
    player->unkAC = 10.0f * (sqrtf(((float)com->stkX * (float)com->stkX) + ((float)com->stkY * (float)com->stkY)) / 56.0f);
    angle = 0.0f;
    if (work->mode != 4) {
        player->unkAC = 0.0f;
        player->motNo = player->unkBC ? 11 : 0;
        player->unk90 = 1;
        return;
    }
    idx = -1;
    for (i = 0; i < 3; i++) {
        dx = player->pos.x - lbl_1_data_190[i].x;
        dz = player->pos.z - lbl_1_data_190[i].z;
        if (((dx >= 0.0f) ? dx : -dx) < 100.0f && dz < 0.0f && dz > -180.0f) {
            idx = i;
        }
    }
    if (idx >= 0) {
        player->unkC6 = idx;
    }
    switch (player->unk8) {
        case 0:
            player->motNo = player->unkBC ? 11 : 0;
            player->unk90 = 1;
            if (player->unkAC >= 0.001f) {
                if (player->unkAC > 6.0f) {
                    player->motNo = player->unkBC ? 13 : 2;
                    player->unk90 = 1;
                }
                else {
                    player->motNo = player->unkBC ? 12 : 1;
                    player->unk90 = 1;
                }
                angle = (M768_STKDEG(com) > 180.0) ? M768_STKDEG(com) - 360.0 : ((M768_STKDEG(com) <= -180.0) ? 360.0 + M768_STKDEG(com) : M768_STKDEG(com));
                player->unk88 = angle;
            }
            else if (idx >= 0) {
                if (M768_OBJV(object, player) < 100 || M768_OBJV(object, player) >= 120) {
                    player->unk8 = 20;
                    player->unkA = 0;
                }
            }
            if (idx >= 0 && M768_OBJV(object, player) >= 40 && M768_OBJV(object, player) < 60 && (com->btn & 0x100) && work->mode == 4) {
                player->unk8 = 40;
                player->unkA = 0;
            }
            player->unk84 = fn_1_1760(player->unk88, player->unk84, 0.4f);
            speed = 1.0f;
            dir.x = speed * (player->unkAC * HuSin(player->unk84));
            dir.z = speed * (player->unkAC * HuCos(player->unk84));
            player->pos.x += dir.x;
            player->pos.z += dir.z;
            player->rot.y = player->unk84;
            break;
        case 20:
            if (player->unkAC >= 0.001f || (M768_OBJV(object, player) >= 100 && M768_OBJV(object, player) < 120)) {
                player->unk88 = player->unk84 = player->rot.y;
                player->unk8 = 0;
                player->unkA = 0;
            }
            else {
                dir = (HuVecF) { 0.0f, 0.0f, 1.0f };
                if (fn_1_82DC(player, &dir, 0.5f)) {
                    player->unk8++;
                    player->unkA = 0;
                }
            }
            break;
        case 21:
            player->motNo = player->unk8C = 9;
            player->unk90 = 0;
            Hu3DModelAttrReset(player->mdlId, HU3D_MOTATTR_LOOP);
            Hu3DMotionShiftSet(player->mdlId, player->obj->mtnId[player->unk8C], 0.0f, 15.0f, HU3D_MOTATTR_NONE);
            Hu3DMotionTimeSet(player->mdlId, 0.0f);
            Hu3DMotionSpeedSet(player->mdlId, 0.0f);
            player->unk8++;
            player->unkA = 0;
        case 22:
            if (player->unkAC >= 0.001f || (M768_OBJV(object, player) >= 100 && M768_OBJV(object, player) < 120)) {
                Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
                Hu3DMotionSpeedSet(player->mdlId, 1.0f);
                player->unk88 = player->unk84 = player->rot.y;
                player->unk8 = 0;
                player->unkA = 0;
            }
            else {
                float s = HuSin(360.0f * ((player->unkA % 120) / 120.0f));
                scaleY = 0.97f + (0.03f * (0.5f * (1.0f + s)));
                Hu3DModelScaleSet(player->mdlId, 1.0f, scaleY, 1.0f);
                if (idx >= 0) {
                    if (M768_OBJV(object, player) >= 40 && M768_OBJV(object, player) < 60 && (com->btn & 0x100) && work->mode == 4) {
                        Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
                        Hu3DMotionSpeedSet(player->mdlId, 1.0f);
                        player->unk8 = 40;
                        player->unkA = 0;
                    }
                }
                else {
                    player->unk88 = player->unk84 = player->rot.y;
                    player->unk8 = 0;
                    player->unkA = 0;
                }
            }
            break;
        case 40:
            dir = (HuVecF) { 0.0f, 0.0f, 1.0f };
            if (fn_1_82DC(player, &dir, 0.5f)) {
                player->motNo = 9;
                player->unk8C = 0;
                player->unk90 = 0;
                player->unk8++;
                player->unkA = 0;
            }
            break;
        case 41:
            if (player->unkA >= 15) {
                player->motNo = 0;
                player->unk90 = 0;
                player->unk8++;
                player->unkA = 0;
            }
            else if (player->unkA == 7) {
                fn_1_AA88(&work->object, player->unkC6);
            }
            break;
        case 42:
            if (player->unkAC >= 0.001f) {
                Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
                Hu3DMotionSpeedSet(player->mdlId, 1.0f);
                player->unk88 = player->unk84 = player->rot.y;
                player->unk8 = 0;
                player->unkA = 0;
            }
            else if (M768_OBJV(object, player) >= 80 && M768_OBJV(object, player) < 100) {
                player->unk8 = 20;
                player->unkA = 0;
            }
            else if (M768_OBJV(object, player) >= 100 && M768_OBJV(object, player) < 120) {
                if (object->unkC[0] >= 100 && object->unkC[0] < 120 && object->unkC[1] >= 100 && object->unkC[1] < 120 && object->unkC[2] >= 100
                    && object->unkC[2] < 120) {
                    player->unk8 = 60;
                    player->unkA = 0;
                }
                else {
                    player->unk8 = 20;
                    player->unkA = 0;
                }
            }
            break;
        case 60:
            break;
    }
    player->unkA++;
}

void fn_1_72C8(M768_PLAYER *player)
{
    M768_WORK *work;
    M768_OBJECT *object;
    M768_COM *com;
    float s;
    float scaleY;
    float dist;
    HuVecF target;
    HuVecF dir;

    work = player->work;
    object = &work->object;
    com = &player->com;
    if (work->mode != 4) {
        player->motNo = player->unkBC ? 11 : 0;
        player->unk90 = 1;
        return;
    }
    switch (player->unk8) {
        case 0:
            player->pos = (HuVecF) { lbl_1_data_190[player->unkC6].x, 0.0f, -150.0f };
            player->rot = (HuVecF) { 0.0f, 0.0f, 0.0f };
            player->motNo = player->unk8C = 9;
            player->unk90 = 0;
            Hu3DModelAttrReset(player->mdlId, HU3D_MOTATTR_LOOP);
            Hu3DMotionShiftSet(player->mdlId, player->obj->mtnId[player->unk8C], 0.0f, 15.0f, HU3D_MOTATTR_NONE);
            Hu3DMotionTimeSet(player->mdlId, 0.0f);
            Hu3DMotionSpeedSet(player->mdlId, 0.0f);
            player->unk8++;
            player->unkA = 0;
        case 1:
            s = HuSin(360.0f * ((player->unkA % 120) / 120.0f));
            scaleY = 0.97f + (0.03f * (0.5f * (1.0f + s)));
            Hu3DModelScaleSet(player->mdlId, 1.0f, scaleY, 1.0f);
            if (M768_OBJV(object, player) >= 40 && M768_OBJV(object, player) < 60 && (com->btn & 0x100) && work->mode == 4) {
                player->motNo = 9;
                player->unk8C = 0;
                player->unk90 = 0;
                Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
                Hu3DMotionSpeedSet(player->mdlId, 1.0f);
                player->unk8 = 20;
                player->unkA = 0;
            }
            break;
        case 20:
            if (player->unkA >= 15) {
                player->motNo = 0;
                player->unk90 = 0;
                player->unk8++;
                player->unkA = 0;
            }
            else if (player->unkA == 7) {
                fn_1_AA88(&work->object, player->unkC6);
                omVibrate(player->unk10, 30, 4, 4);
            }
            break;
        case 21:
            if (M768_OBJV(object, player) >= 80 && M768_OBJV(object, player) < 100) {
                player->unk8 = 0;
                player->unkA = 0;
            }
            else if (M768_OBJV(object, player) >= 100 && M768_OBJV(object, player) < 120) {
                player->unkC6++;
                if (player->unkC6 >= 3) {
                    player->unk8 = 60;
                    player->unkA = 0;
                }
                else {
                    player->unk8 = 40;
                    player->unkA = 0;
                }
            }
            break;
        case 40:
            target = (HuVecF) { lbl_1_data_190[player->unkC6].x, 0.0f, -150.0f };
            VECSubtract(&target, &player->pos, &dir);
            dir.y = 0.0f;
            dist = VECMag(&dir);
            if (dist < 15.0f) {
                player->pos = target;
                player->unk8++;
                player->unkA = 0;
            }
            else {
                fn_1_82DC(player, &dir, 0.5f);
                VECNormalize(&dir, &dir);
                VECScale(&dir, &dir, 10.0f);
                VECAdd(&player->pos, &dir, &player->pos);
                player->motNo = 2;
                player->unk90 = 1;
            }
            break;
        case 41:
            dir = (HuVecF) { 0.0f, 0.0f, 1.0f };
            if (fn_1_82DC(player, &dir, 0.5f)) {
                player->unk8 = 0;
                player->unkA = 0;
            }
            break;
        case 60:
            break;
    }
    player->unkA++;
}

void fn_1_8080(HuVecF *pos, s16 cameraBit, HuVecF *out)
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

#define M768_ABS(x) (((x) >= 0.0f) ? (x) : -(x))

s32 fn_1_82DC(M768_PLAYER *player, HuVecF *dir, float rate)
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
    if (M768_ABS(angle) > 3.0f) {
        player->motNo = 1;
        player->unk90 = 1;
        player->rot.y = fn_1_1760(yaw, player->rot.y, rate);
    }
    else {
        player->motNo = 0;
        player->unk90 = 1;
        ret = 1;
    }
    return ret;
}

s32 fn_1_7958(M768_PLAYER *player)
{
    float t;
    float scaleXZ;
    float scaleY;

    switch (player->unk8) {
        case 0:
            omVibrate(player->unk10, 30, 20, 0);
            CharFXPlay(player->charNo, 0x204);
            player->motNo = 0;
            player->unk90 = 1;
            Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
            player->unk8++;
            player->unkA = 0;
        case 1:
            t = player->unkA / 15.0f;
            t = M768_CLAMP(t, 0.0f, 1.0f);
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
                player->unkB4 = 1;
                player->unk8++;
                player->unkA = 0;
            }
            break;
        case 2:
            t = 0.25f * player->unkA;
            t = M768_CLAMP(t, 0.0f, 1.0f);
            Hu3DModelScaleSet(player->mdlId2, t, 1.0f, t);
            t = 0.125f * player->unkA;
            t = 1.0f - M768_CLAMP(t, 0.0f, 1.0f);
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
                player->unkB0 = sqrtf(150.0f);
                player->unk8++;
                player->unkA = 0;
            }
            break;
        case 4:
            break;
    }
    player->unkA++;
    return 0;
}
