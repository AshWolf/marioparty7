/* The original passes an s32 charNo to CharFXPlay with no extsh. */
#define CharFXPlay CharFXPlay_s16
#include "REL/nomath.h"
#include "REL/m763dll.h"
#undef CharFXPlay
s32 CharFXPlay(int charNo, s16 seId);

u32 lbl_1_data_E0[12] = { 0x00B00000, 0x00B00001, 0x00B00002, 0x00B0000A, 0x00B00015, 0x00B00016, 0x00B00018, 0x00B0001B, 0x00B00006, 0x00AA0031, 0x00AA0035, 0x00B00013 };
s32 lbl_1_data_110[16] = { 0x008D001A, 0x008D001B, 0x008D001C, 0x008D001D, 0x008D001E, 0x008D001F, 0x008D0020, 0x008D0021, 0x008D0022, 0x008D0023, 0x008D0024, 0x008D0025, -1, -1, -1, -1 };

extern MGPLAYER *lbl_1_bss_10[4];

void fn_1_2B74(M763_PLAYER *player, s32 no, M763_WORK *work)
{
    M763_WORK *w = work;
    M763_CAMERA *camera = &work->camera;
    s32 i;
    s16 mdlId;
    MGACTOR_PARAM param;
    memset(player, 0, sizeof(M763_PLAYER));
    player->work = work;
    player->no = no;
    player->charNo = GwPlayerConf[player->no].charNo;
    player->unk64 = 0;
    player->unk6C = 0;
    player->unk50 = 0;
    fn_1_4B34(&player->pad, player);
    param.height = 150.0f;
    param.radius = 40.0f;
    param.param = no;
    param.type = 0;
    param.attr = 0;
    param.narrowHook = NULL;
    param.correctHook = fn_1_4A6C;
    param.correctHookParam = (int)player;
    player->mgPlayer = lbl_1_bss_10[no] = MgPlayerCreate(no, &param, 2, camera->cameraBit, -0x1D, NULL);
    player->mdlId = player->mgPlayer->actor->mdlId;
    player->pos = &Hu3DData[player->mdlId].pos;
    player->rot = &Hu3DData[player->mdlId].rot;
    player->unk54 = &player->mgPlayer->actor->pos;
    player->unk58 = &player->mgPlayer->actor->rotY;
    player->mode = 0;
    player->mgPlayer->actor->velY = 0.0f;
    player->pos->x = 0.0f;
    player->pos->y = 0.0f;
    player->pos->z = player->unk54->z = 360.0f - 200.0f * no;
    player->rot->y = *player->unk58 = -90.0f;
    MgActorPosSetRaw(player->mgPlayer->actor, player->pos);
    for (i = 0; i < 12; i++) {
        player->motId[i] = CharMotionCreate(player->charNo, lbl_1_data_E0[i]);
    }
    Hu3DModelShadowReset(player->mdlId);
    MgPlayerVibrateCreate(player->mgPlayer);
    player->mdlId7C = mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_110[player->charNo], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    fn_1_48E0(player, 0, 0);
}

void fn_1_2F14(M763_PLAYER *player)
{
    Hu3DModelKill(player->mdlId7C);
    fn_1_4C24(&player->pad);
    memset(player, 0, sizeof(M763_PLAYER));
}

s32 fn_1_3AB0(M763_PLAYER *player)
{
    switch (player->subMode) {
        case 0:
            omVibrate(player->no, 30, 20, 0);
            fn_1_48E0(player, 0, 11);
            Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
            Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
            player->velY = sqrtf(1200.0f);
            player->unk64 = 1;
            player->subMode++;
            player->time = 0;
        case 1:
            player->velY -= 1.5f;
            player->pos->y += player->velY;
            player->pos->z += (player->pos->z < 0.0f) ? -20.0f : 20.0f;
            if (player->time >= 120) {
                Hu3DModelShadowReset(player->mdlId);
                player->motNo = 0;
                player->motLoop = 1;
                return 1;
            }
            break;
    }
    player->time++;
    return 0;
}

s32 fn_1_3D24(M763_PLAYER *player)
{
    float t;
    float scale;
    float scaleY;
    HuVecF pos;
    switch (player->subMode) {
        case 0:
            omVibrate(player->no, 30, 20, 0);
            CharFXPlay(player->charNo, 0x204);
            Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
            fn_1_48E0(player, 0, 0);
            fn_1_5EC(0x6CC);
            player->subMode++;
            player->time = 0;
        case 1:
            t = player->time / 15.0f;
            t = (t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t);
            scale = 1.0f + 0.5f * t;
            scaleY = 0.05f + 0.95f * (1.0f - t);
            Hu3DModelScaleSet(player->mdlId, scale, scaleY, scale);
            if (player->time >= 15) {
                Hu3DMotionClusterSpeedSet(player->mdlId7C, 0, 2.0f);
                Hu3DMotionClusterTimeSet(player->mdlId7C, 0, 0.0f);
                Hu3DModelClusterAttrSet(player->mdlId7C, 0, HU3D_CLUSTER_ATTR_LOOP);
                Hu3DModelClusterAttrReset(player->mdlId7C, 0, HU3D_CLUSTER_ATTR_PAUSE);
                Hu3DModelAttrReset(player->mdlId7C, HU3D_ATTR_DISPOFF);
                Hu3DModelScaleSet(player->mdlId7C, 0.0f, 1.0f, 0.0f);
                Hu3DModelScaleSet(player->mdlId, 1.05f, 0.05f, 1.05f);
                Hu3DModelPosSet(player->mdlId7C, player->pos->x, 10.0f + player->pos->y, player->pos->z);
                Hu3DModelRotSet(player->mdlId7C, 0.0f, *player->unk58, 0.0f);
                player->unk64 = 1;
                player->subMode++;
                player->time = 0;
            }
            break;
        case 2:
            t = player->time / 4.0f;
            t = (t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t);
            Hu3DModelScaleSet(player->mdlId7C, t, 1.0f, t);
            t = player->time / 8.0f;
            t = 1.0f - ((t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t));
            Hu3DModelScaleSet(player->mdlId, 1.05f * t, 0.05f, 1.05f * t);
            if (player->time >= 15) {
                Hu3DModelAttrSet(player->mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
                player->velY = sqrtf(150.0f);
                player->subMode++;
                player->time = 0;
            }
            break;
        case 3:
            player->velY -= 0.3f;
            player->pos->y += player->velY;
            player->pos->z += (player->pos->z < 0.0f) ? -10.0f : 10.0f;
            t = (player->time % 90) / 90.0f;
            t = sin(M_PI * (360.0f * t) / 180.0);
            pos.x = player->pos->x + 150.0f * t;
            pos.y = player->pos->y;
            pos.z = player->pos->z;
            Hu3DModelPosSetV(player->mdlId7C, &pos);
            if (player->time >= 600) {
                Hu3DModelShadowReset(player->mdlId);
                player->motNo = 0;
                player->motLoop = 1;
                return 1;
            }
            break;
    }
    player->time++;
    return 0;
}

s32 fn_1_4510(M763_PLAYER *player)
{
    switch (player->subMode) {
        case 0:
            omVibrate(player->no, 30, 20, 0);
            fn_1_48E0(player, 0, 7);
            Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
            Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
            player->velY = -6.0f;
            Hu3DModelShadowReset(player->mdlId);
            player->unk64 = 1;
            player->subMode++;
            player->time = 0;
        case 1:
            player->velY -= 1.5f;
            player->pos->y += player->velY;
            if (player->time >= 120) {
                player->motNo = 0;
                player->motLoop = 1;
                return 1;
            }
            break;
    }
    player->time++;
    return 0;
}

s32 fn_1_4644(M763_PLAYER *player)
{
    switch (player->subMode) {
        case 0:
            omVibrate(player->no, 30, 20, 0);
            CharFXPlay(player->charNo, 0x1FE);
            fn_1_48E0(player, 0, 0);
            Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
            Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
            player->velY = sqrtf(900.0f);
            player->unk64 = 1;
            player->subMode++;
            player->time = 0;
        case 1:
            player->velY -= 1.5f;
            player->pos->y += player->velY;
            player->pos->z += (player->pos->z < 0.0f) ? -20.0f : 20.0f;
            player->rot->y += 30.0f;
            if (player->time >= 120) {
                Hu3DModelShadowReset(player->mdlId);
                player->motNo = 0;
                player->motLoop = 1;
                return 1;
            }
            break;
    }
    player->time++;
    return 0;
}

void fn_1_48E0(M763_PLAYER *player, s32 spawn, s16 motNo)
{
    if (spawn) {
        MgPlayerPadSet(player->mgPlayer, 0, 0, 0, 0);
        MgPlayerSpawn(player->mgPlayer, player->pos);
        MgPlayerModeSet(player->mgPlayer, 0);
    }
    else {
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
    player->unk50 = spawn;
}

void fn_1_49FC(M763_PLAYER *player, float angle, s32 knockback)
{
    if (knockback) {
        MgPlayerStunSet(player->mgPlayer, MGPLAYER_STUN_KNOCKBACK, angle, -1);
    }
    else {
        MgPlayerStunSet(player->mgPlayer, MGPLAYER_STUN_HIT, angle, -1);
    }
}

void fn_1_4A6C(MGACTOR *actor, int param)
{
    M763_PLAYER *player = (M763_PLAYER *)actor->correctHookParam;
    M763_WORK *work = player->work;
    M763_EFFECT *effect = &work->effect;
    M763_EFFOBJB *obj;
    s32 i;
    s16 colMesh = actor->colMesh;
    if (work->mode == 4) {
        for (i = 0; i < 5; i++) {
            obj = &effect->objB[i];
            if (obj->unk1C && work->colList[colMesh] == obj->mdlIdE && player->mode == 0) {
                player->modeTime = 0;
                player->mode = 20;
                player->time = 0;
                player->subMode = 0;
                break;
            }
        }
    }
}

void fn_1_4B34(M763_PAD *pad, M763_PLAYER *player)
{
    memset(pad, 0, sizeof(M763_PAD));
    pad->player = player;
    pad->type = GwPlayerConf[player->no].type;
    pad->dif = (GwPlayerConf[player->no].comDif == 3) ? 0 : (GwPlayerConf[player->no].comDif == 2) ? 1 : (GwPlayerConf[player->no].comDif == 1) ? 2 : 3;
}

void fn_1_4C24(M763_PAD *pad)
{
    memset(pad, 0, sizeof(M763_PAD));
}
