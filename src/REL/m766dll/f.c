/* The original passes an s32 charNo to CharFXPlay with no extsh. */
#define CharFXPlay CharFXPlay_s16
#include "REL/nomath.h"
#include "REL/m766dll.h"
#undef CharFXPlay
s32 CharFXPlay(int charNo, s16 seId);

u32 lbl_1_data_180[15] = { 0x00B00000, 0x00B00001, 0x00B00002, 0x00B00015, 0x00B00016, 0x00B00018, 0x00B0001B, 0x00B00006, 0x00AA0031, 0x00B00013, 0x00AA002A, 0x00AA0063, 0x00AA0064, 0x00AA0065, 0x00B00029 };
u32 lbl_1_data_1BC[16] = { 0x0090000C, 0x0090000D, 0x0090000E, 0x0090000F, 0x00900010, 0x00900011, 0x00900012, 0x00900013, 0x00900014, 0x00900015, 0x00900016, 0x00900017, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF };

extern MGPLAYER *lbl_1_bss_10[2];

void fn_1_7644(M766_PLAYER *player, s32 no, M766_WORK *work)
{
    M766_WORK *w = work;
    M766_CAMERA *camera = &work->camera;
    s32 i;
    s16 mdlId;
    MGACTOR_PARAM param;
    memset(player, 0, sizeof(M766_PLAYER));
    player->work = work;
    player->no = no;
    player->charNo = GwPlayerConf[player->no].charNo;
    player->unk6C = 0;
    player->unk74 = 0;
    player->unk5C = 0;
    fn_1_D1A8(&player->pad, player);
    param.height = 150.0f;
    param.radius = 40.0f;
    param.param = no;
    param.type = 0;
    param.attr = 0;
    param.narrowHook = NULL;
    param.correctHook = NULL;
    param.correctHookParam = (int)player;
    player->mgPlayer = lbl_1_bss_10[no] = MgPlayerCreate(no, &param, 2, camera->cameraBit, -0x1D, NULL);
    player->mdlId = player->mgPlayer->actor->mdlId;
    player->pos = &Hu3DData[player->mdlId].pos;
    player->rot = &Hu3DData[player->mdlId].rot;
    player->unk60 = &player->mgPlayer->actor->pos;
    player->unk64 = &player->mgPlayer->actor->rotY;
    player->mode = 0;
    player->mgPlayer->actor->velY = 0.0f;
    player->pos->x = player->unk60->x = 360.0f - 200.0f * no;
    player->pos->y = 0.0f;
    player->pos->z = player->unk60->z = 0.0f;
    player->rot->y = *player->unk64 = -90.0f;
    MgActorPosSetRaw(player->mgPlayer->actor, player->pos);
    for (i = 0; i < 15; i++) {
        player->motId[i] = CharMotionCreate(player->charNo, lbl_1_data_180[i]);
    }
    player->mdlIdDC = mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1BC[player->charNo], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_ZWRITE_OFF);
    Hu3DModelShadowSet(player->mdlId);
    MgPlayerVibrateCreate(player->mgPlayer);
}

void fn_1_79E4(M766_PLAYER *player)
{
    fn_1_D29C(&player->pad);
    Hu3DModelKill(player->mdlIdDC);
    memset(player, 0, sizeof(M766_PLAYER));
}

#define M766_CLAMP(v, lo, hi) (((v) > (hi)) ? (hi) : (((v) < (lo)) ? (lo) : (v)))

s32 fn_1_7A2C(M766_PLAYER *player)
{
    M766_WORK *work;
    M766_CAMERA *camera;
    M766_PAD *pad;
    M766_STAGE *stage;
    M766_EFFECT *effect;
    M766_EFFSUB *sub;
    M766_EFFOBJ *obj;
    MtxPtr mtxP;
    s32 ret;
    s32 i;
    s32 j;
    float t;
    float dist;
    float scale;
    float pan;
    float vol;
    float shift;
    Mtx mtxQ;
    Mtx mtx;
    HuVecF dir;
    HuVecF target;
    HuVecF up;
    HuVecF axis;
    HuVecF out;
    Quaternion q;
    Quaternion qCur;
    Quaternion qNew;

    work = player->work;
    camera = &work->camera;
    effect = &work->effect;
    stage = &work->stage;
    sub = &effect->sub;
    pad = &player->pad;
    Hu3D3Dto2D(player->pos, camera->cameraBit, &out);
    t = 2.0f * ((out.x / 576.0f) - 0.5f);
    t = M766_CLAMP(t, -1.0f, 1.0f);
    pan = 64.0f + (16.0f * t);
    CharModelVoicePanSet(player->charNo, pan);
    t = out.y / 480.0f;
    t = M766_CLAMP(t, 0.0f, 1.0f);
    vol = 104.0f + (23.0f * t);
    CharModelVoiceVolSet(player->charNo, vol);
    ret = 0;
    if (pad->type && !player->unk6C) {
        fn_1_D2CC(pad);
        MgPlayerPadSet(player->mgPlayer, pad->stkX, pad->stkY, pad->btnDown, pad->btn);
    }
    if (player->mode != 30 && player->unk68) {
        if (player->unk68 & 1) {
            Hu3DModelAttrSet(player->mdlId, HU3D_ATTR_DISPOFF);
        }
        else {
            Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
        }
        player->unk68--;
        if (player->unk68 == 0) {
            Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
        }
    }
    switch (player->mode) {
        case 0:
            break;
        case 10:
            if (fn_1_8FE4(player)) {
                player->mode = 0;
                player->modeTime = 0;
            }
            break;
        case 20:
            Hu3DModelAttrSet(player->mdlId, HU3D_ATTR_DISPOFF);
            break;
        case 30:
            if (fn_1_9374(player)) {
                player->mode = 60;
                player->modeTime = 0;
            }
            break;
        case 40:
            for (i = 0; i < 16; i++) {
                obj = &effect->obj[i];
                if (obj->unk14) {
                    obj->mode = 40;
                    obj->time = 0;
                    for (j = 0; j < 15; j++) {
                        if (!effect->timer[j]) {
                            target = obj->pos;
                            target.z -= 10.0f;
                            Hu3DModelPosSetV(effect->mdlId7D4[j], &target);
                            Hu3DMotionTimeSet(effect->mdlId7D4[j], 0.0f);
                            Hu3DModelAttrReset(effect->mdlId7D4[j], HU3D_ATTR_DISPOFF);
                            effect->timer[j] = 1;
                            break;
                        }
                    }
                }
            }
            fn_1_9AE0(player, 0, 0);
            player->unk68 = 0;
            player->mode++;
            player->modeTime = 0;
            ret = 1;
        case 41:
            if (sub->mode >= 20) {
                VECSubtract(&sub->pos, player->pos, &dir);
                dir.y = 0.0f;
                dist = VECMag(&dir);
                if (dist != 0.0f) {
                    VECNormalize(&dir, &dir);
                }
                else {
                    dir.z = 1.0f;
                }
                if (fn_1_9E78(player, &dir, 0.9f) && dist <= 120.0f) {
                    player->motNo = 0;
                    player->motLoop = 1;
                    player->mode++;
                    player->modeTime = 0;
                }
                else if (dist > 120.0f) {
                    player->motNo = 2;
                    player->motLoop = 1;
                    VECScale(&dir, &dir, 20.0f);
                    VECAdd(player->pos, &dir, player->pos);
                }
            }
            break;
        case 42:
            player->motNo = 10;
            player->motLoop = 0;
            if (player->modeTime == 25) {
                player->unk80 = 1;
            }
            else if (player->modeTime >= 30) {
                player->motNo = 11;
                player->motLoop = 1;
                player->mode++;
                player->modeTime = 0;
            }
            break;
        case 43:
            if (player->modeTime >= 30) {
                player->mode++;
                player->modeTime = 0;
            }
            break;
        case 44:
            target = (HuVecF) { 0.0f, 0.0f, -550.0f };
            VECSubtract(&target, player->pos, &dir);
            dir.y = 0.0f;
            dist = VECMag(&dir);
            if (dist < 20.0f) {
                player->mode++;
                player->modeTime = 0;
            }
            else {
                VECNormalize(&dir, &dir);
                fn_1_9E78(player, &dir, 0.94f);
                player->motNo = 13;
                player->motLoop = 1;
                VECScale(&dir, &dir, 12.0f);
                VECAdd(player->pos, &dir, player->pos);
            }
            break;
        case 45:
            dir = (HuVecF) { 0.0f, 0.0f, -1.0f };
            if (fn_1_9E78(player, &dir, 0.9f)) {
                player->motNo = 11;
                player->motLoop = 1;
                player->mode++;
                player->modeTime = 0;
            }
            else {
                player->motNo = 12;
                player->motLoop = 1;
            }
            break;
        case 46:
            if (work->unkF68) {
                player->mode++;
                player->modeTime = 0;
            }
            break;
        case 47:
            target = (HuVecF) { 0.0f, 0.0f, -1250.0f };
            VECSubtract(&target, player->pos, &dir);
            dir.y = 0.0f;
            dist = VECMag(&dir);
            if (dist < 20.0f) {
                player->motNo = 14;
                player->motLoop = 0;
                player->mode++;
                player->modeTime = 0;
            }
            else {
                VECNormalize(&dir, &dir);
                fn_1_9E78(player, &dir, 0.94f);
                player->motNo = 13;
                player->motLoop = 1;
                VECScale(&dir, &dir, 12.0f);
                VECAdd(player->pos, &dir, player->pos);
            }
            break;
        case 48:
            if (player->modeTime == 14) {
                player->motNo = 0;
                player->motLoop = 1;
                player->unk80 = 0;
                sub->mode = 30;
                fn_1_5EC(0x6E1);
                player->mode++;
                player->modeTime = 0;
            }
            break;
        case 49:
            t = player->modeTime / 45.0f;
            t = M766_CLAMP(t, 0.0f, 1.0f);
            sub->rot.z = 180.0f + (630.0f * t);
            target = (HuVecF) { 0.0f, 460.0f, -1600.0f };
            VECSubtract(&target, &sub->pos, &dir);
            dist = VECMag(&dir);
            if (player->modeTime > 60) {
                sub->pos = target;
                player->mode++;
                player->modeTime = 0;
            }
            else {
                VECNormalize(&dir, &dir);
                VECScale(&dir, &dir, 10.0f);
                VECAdd(&sub->pos, &dir, &sub->pos);
                if (player->modeTime > 30) {
                    mtxP = Hu3DData[sub->mdlId].mtx;
                    axis.x = mtxP[0][1];
                    axis.y = mtxP[1][1];
                    axis.z = mtxP[2][1];
                    up = (HuVecF) { 0.0f, 0.0f, -1.0f };
                    q = fn_1_EC0(&axis, &up);
                    C_QUATMtx(&qCur, mtxP);
                    PSQUATMultiply(&q, &qCur, &qNew);
                    C_QUATSlerp(&qCur, &qNew, &qNew, 0.1f);
                    MTXQuat(mtxQ, &qNew);
                    MTXCopy(mtxQ, mtxP);
                }
                scale = 0.25f + (0.75f * t);
                Hu3DModelScaleSet(sub->mdlId, scale, scale, scale);
            }
            break;
        case 50:
            t = player->modeTime / 30.0f;
            t = M766_CLAMP(t, 0.0f, 1.0f);
            sub->pos.z = -1600.0f + (-300.0f * t);
            dir = (HuVecF) { 0.0f, 0.0f, 1.0f };
            fn_1_9E78(player, &dir, 0.9f);
            if (player->modeTime > 60) {
                player->motNo = 7;
                player->motLoop = 0;
                player->mode++;
                player->modeTime = 0;
            }
            break;
        case 51:
            sub->rot.z = M766_CLAMP(sub->rot.z - 10.0f, -90.0f, 90.0f);
            if (player->modeTime > 45) {
                fn_1_5EC(0x6E2);
                player->mode++;
                player->modeTime = 0;
            }
            break;
        case 52:
            t = player->modeTime / 30.0f;
            t = M766_CLAMP(t, 0.0f, 1.0f);
            scale = 1.0f - t;
            Hu3DModelScaleSet(sub->mdlId, scale, scale, scale);
            if (player->modeTime > 45) {
                sub->mode = 0;
                Hu3DModelAttrSet(stage->mdlId1, HU3D_MOTATTR_REV);
                Hu3DMotionSpeedSet(stage->mdlId1, 1.0f);
                fn_1_5EC(0x6E3);
                player->mode++;
                player->modeTime = 0;
            }
            break;
        case 53:
            if (player->modeTime == 22) {
                fn_1_5EC(0x6DF);
            }
            else if (player->modeTime > 90) {
                if (player->charNo == 0) {
                    player->motNoNext = player->motNo = 1;
                    Hu3DModelAttrReset(player->mdlId, HU3D_MOTATTR_LOOP);
                    Hu3DMotionSet(player->mdlId, player->motId[player->motNoNext]);
                    CharMotionSet(player->charNo, lbl_1_data_180[player->motNoNext]);
                }
                player->mode++;
                player->modeTime = 0;
            }
            break;
        case 54:
            dir = (HuVecF) { 0.0f, 0.0f, -1.0f };
            fn_1_9E78(player, &dir, 0.9f);
            target = (HuVecF) { 0.0f, 0.0f, -4000.0f };
            VECSubtract(&target, player->pos, &dir);
            dir.y = 0.0f;
            dist = VECMag(&dir);
            if (dist < 20.0f) {
                player->motNo = 0;
                player->motLoop = 1;
                player->mode = 60;
                player->modeTime = 0;
            }
            else {
                VECNormalize(&dir, &dir);
                player->motNo = 2;
                player->motLoop = 1;
                VECScale(&dir, &dir, 12.0f);
                VECAdd(player->pos, &dir, player->pos);
            }
            break;
        case 60:
            break;
    }
    if (!player->unk74 || player->unk6C) {
        MgPlayerPadSet(player->mgPlayer, 0, 0, 0, 0);
    }
    if (!player->unk5C && (s16)player->motNoNext != player->motNo && Hu3DMotionShiftIDGet(player->mdlId) < 0) {
        shift = 4.0f;
        player->motNoNext = player->motNo;
        Hu3DModelAttrReset(player->mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionShiftSet(player->mdlId, player->motId[player->motNoNext], 0.0f, shift, player->motLoop ? HU3D_MOTATTR_LOOP : HU3D_MOTATTR_NONE);
    }
    if (player->unk80) {
        Hu3DModelObjMtxGet(player->mdlId, CharModelItemHookGet(player->charNo, 2, 0), mtx);
        target.x = mtx[0][3];
        target.y = mtx[1][3];
        target.z = mtx[2][3];
        VECSubtract(&target, &sub->pos, &dir);
        dist = VECMag(&dir);
        if (!player->unk84 && dist > 10.0f) {
            VECScale(&dir, &dir, 0.2f);
        }
        else {
            player->unk84 = 1;
        }
        VECAdd(&sub->pos, &dir, &sub->pos);
        if (sub->pos.y <= 70.0f) {
            sub->pos.y = 70.0f;
        }
        if (player->unk84) {
            sub->rot.y = player->rot->y;
            sub->rot.z = 180.0f;
        }
        else {
            sub->rot.y = fn_1_1750(player->rot->y, sub->rot.y, 0.2f);
            sub->rot.z = fn_1_1750(180.0f, sub->rot.z, 0.8f);
        }
    }
    if (player->unk60->y < -500.0f) {
        player->unk60->y = 1000.0f;
        player->mgPlayer->actor->velY = 0.0f;
        pad->unkC = pad->unk14 = 0;
    }
    player->pos->x = M766_CLAMP(player->pos->x, -600.0f, 600.0f);
    player->unk60->x = M766_CLAMP(player->unk60->x, -600.0f, 600.0f);
    if (work->mode == 4) {
        player->pos->z = M766_CLAMP(player->pos->z, -600.0f, 600.0f);
        player->unk60->z = M766_CLAMP(player->unk60->z, -600.0f, 600.0f);
    }
    player->modeTime++;
    return ret;
}

s32 fn_1_8FE4(M766_PLAYER *player)
{
    s32 ret = 0;
    switch (player->subMode) {
        case 0:
            omVibrate(player->no, 30, 7, 3);
            fn_1_9AE0(player, 0, 9);
            CharFXPlay(player->charNo, 0x1FE);
            player->motNo = 9;
            player->motLoop = 1;
            player->velY = sqrtf(1200.0f);
            player->subMode++;
            player->time = 0;
        case 1:
            player->velY -= 1.5f;
            player->pos->y += player->velY;
            if (player->velY < 0.0f && player->pos->y <= 0.0f) {
                player->pos->y = 0.0f;
                player->velY = 0.0f;
                player->motNo = 3;
                player->motLoop = 1;
                player->subMode++;
                player->time = 0;
            }
            break;
        case 2:
            if (player->pos->y > 0.0f) {
                player->velY -= 1.5f;
                player->pos->y += player->velY;
            }
            else {
                player->velY = 0.0f;
                player->pos->y = 0.0f;
            }
            if (player->time >= 60) {
                player->motNo = 4;
                player->motLoop = 0;
                player->subMode++;
                player->time = 0;
            }
            break;
        case 3:
            if (player->motNoNext == 4 && Hu3DMotionTimeGet(player->mdlId) >= Hu3DMotionMaxTimeGet(player->mdlId)) {
                fn_1_9AE0(player, 1, 0);
                player->mgPlayer->actor->velY = 0.0f;
                player->time = 0;
                player->subMode = 0;
                player->unk68 = 90;
                ret = 1;
            }
            break;
    }
    player->time++;
    return ret;
}

#define CLAMP01(x) (((x) > 1.0f) ? 1.0f : (((x) < 0.0f) ? 0.0f : (x)))

s32 fn_1_9374(M766_PLAYER *player)
{
    float t;
    float sx;
    float sy;
    switch (player->subMode) {
        case 0:
            omVibrate(player->no, 30, 20, 0);
            CharFXPlay(player->charNo, 0x204);
            Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
            fn_1_9AE0(player, 0, 0);
            player->subMode++;
            player->time = 0;
        case 1:
            t = player->time / 15.0f;
            t = CLAMP01(t);
            sx = 1.0f + 0.5f * t;
            sy = 0.05f + 0.95f * (1.0f - t);
            Hu3DModelScaleSet(player->mdlId, sx, sy, sx);
            if (player->time >= 15) {
                Hu3DMotionClusterSpeedSet(player->mdlIdDC, 0, 2.0f);
                Hu3DMotionClusterTimeSet(player->mdlIdDC, 0, 0.0f);
                Hu3DModelClusterAttrReset(player->mdlIdDC, 0, 0xC0000001);
                Hu3DModelClusterAttrSet(player->mdlIdDC, 0, 0xC0000002);
                Hu3DModelAttrReset(player->mdlIdDC, HU3D_ATTR_DISPOFF);
                Hu3DModelScaleSet(player->mdlIdDC, 0.0f, 1.0f, 0.0f);
                Hu3DModelScaleSet(player->mdlId, 1.05f, 0.05f, 1.05f);
                Hu3DModelPosSet(player->mdlIdDC, player->pos->x, 10.0f + player->pos->y, player->pos->z);
                Hu3DModelRotSet(player->mdlIdDC, 0.0f, *player->unk64, 0.0f);
                player->unk6C = 1;
                player->subMode++;
                player->time = 0;
            }
            break;
        case 2:
            t = player->time / 4.0f;
            t = CLAMP01(t);
            Hu3DModelScaleSet(player->mdlIdDC, t, 0.1f, t);
            t = player->time / 8.0f;
            t = 1.0f - CLAMP01(t);
            Hu3DModelScaleSet(player->mdlId, 1.05f * t, 0.05f, 1.05f * t);
            if (player->pos->x < -520.0f) {
                player->pos->x += 10.0f;
            }
            if (player->pos->x > 520.0f) {
                player->pos->x = player->pos->x - 10.0f;
            }
            if (player->pos->z < -520.0f) {
                player->pos->z += 10.0f;
            }
            if (player->pos->z > 520.0f) {
                player->pos->z -= 10.0f;
            }
            Hu3DModelPosSet(player->mdlIdDC, player->pos->x, 10.0f + player->pos->y, player->pos->z);
            if (player->time >= 15) {
                Hu3DModelAttrSet(player->mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
                player->velY = sqrtf(150.0f);
                player->subMode++;
                player->time = 0;
            }
            break;
        case 3:
            break;
    }
    player->time++;
    return 0;
}

void fn_1_9AE0(M766_PLAYER *player, s32 spawn, s16 motNo)
{
    if (spawn) {
        MgPlayerPadSet(player->mgPlayer, 0, 0, 0, 0);
        MgPlayerSpawn(player->mgPlayer, player->pos);
        MgPlayerModeSet(player->mgPlayer, 0);
        MgPlayerModeAttrReset(player->mgPlayer, 2);
        MgPlayerAttrReset(player->mgPlayer, 0x300);
    }
    else {
        MgPlayerVibrateKill(player->mgPlayer);
        MgPlayerDespawn(player->mgPlayer);
        if (motNo >= 0) {
            player->motNoNext = player->motNo = motNo;
        }
        else {
            player->motNoNext = player->motNo = 0;
        }
        player->motLoop = 1;
        Hu3DModelAttrReset(player->mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionShiftSet(player->mdlId, player->motId[player->motNoNext], 0.0f, 4.0f, player->motLoop ? HU3D_MOTATTR_LOOP : HU3D_MOTATTR_NONE);
    }
    player->unk5C = spawn;
}

void fn_1_9C1C(HuVecF *pos, s16 cameraBit, HuVecF *out)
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

#define ABS(x) (((x) >= 0.0f) ? (x) : -(x))

s32 fn_1_9E78(M766_PLAYER *player, HuVecF *dir, float rate)
{
    s32 ret = 0;
    float yaw;
    float angle;
    float dot;
    float ac;
    HuVecF fwd;
    HuVecF d;
    fwd.x = sin(M_PI * player->rot->y / 180.0);
    fwd.y = 0.0f;
    fwd.z = cos(M_PI * player->rot->y / 180.0);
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
    if (ABS(angle) > 3.0f) {
        player->motNo = 1;
        player->motLoop = 1;
        player->rot->y = fn_1_1750(yaw, player->rot->y, rate);
    }
    else {
        player->motNo = 0;
        player->motLoop = 1;
        ret = 1;
    }
    return ret;
}

void fn_1_A164(s16 mdlId, float alpha)
{
    HSF_MATERIAL *material = Hu3DData[mdlId].hsf->material;
    s32 num = Hu3DData[mdlId].hsf->materialNum;
    s32 i;
    for (i = 0; i < num; material++, i++) {
        material->color[0] = material->color[1] = material->color[2] = 255;
        material->invAlpha = alpha;
    }
}
