#include "REL/nomath.h"
#include "REL/m765dll.h"

u32 lbl_1_data_848[12] = { 0x00B00000, 0x00B00001, 0x00B00002, 0x00B0000A, 0x00B00015, 0x00B00016, 0x00B00018, 0x00B0001B, 0x00B00006, 0x00AA0031, 0x00AA0035, 0x00B00013 };

extern MGPLAYER *lbl_1_bss_180[4];

void fn_1_9A88(MGACTOR *actor, int param);
void fn_1_E350(void *pad, M765_PLAYER *player);
void fn_1_E4E4(void *pad);

void fn_1_8810(M765_PLAYER *player, s32 no, M765_WORK *work)
{
    M765_WORK *w = work;
    M765_CAMERA *camera = &work->camera;
    s32 i;
    MGACTOR_PARAM param;
    memset(player, 0, sizeof(M765_PLAYER));
    player->work = work;
    player->no = no;
    player->charNo = GwPlayerConf[player->no].charNo;
    player->unk74 = 0;
    player->unk7C = 0;
    player->unk5C = 0;
    fn_1_E350(&player->unk8C, player);
    param.height = 150.0f;
    param.radius = 40.0f;
    param.param = no;
    param.type = 0;
    param.attr = 0x100;
    param.narrowHook = NULL;
    param.correctHook = fn_1_9A88;
    param.correctHookParam = (int)player;
    player->mgPlayer = lbl_1_bss_180[no] = MgPlayerCreate(no, &param, 2, camera->cameraBit, -0x1D, NULL);
    player->mdlId = player->mgPlayer->actor->mdlId;
    player->pos = &Hu3DData[player->mdlId].pos;
    player->rot = &Hu3DData[player->mdlId].rot;
    player->unk60 = &player->mgPlayer->actor->pos;
    player->unk64 = &player->mgPlayer->actor->rotY;
    player->mode = 0;
    player->unk70 = -1;
    player->unk72 = -1;
    player->mgPlayer->actor->velY = 0.0f;
    player->pos->x = player->unk60->x = 360.0f - 200.0f * no;
    player->pos->y = 0.0f;
    player->pos->z = player->unk60->z = 4400.0f;
    player->rot->y = *player->unk64 = -90.0f;
    MgActorPosSetRaw(player->mgPlayer->actor, player->pos);
    for (i = 0; i < 12; i++) {
        player->motId[i] = CharMotionCreate(player->charNo, lbl_1_data_848[i]);
    }
    Hu3DModelShadowSet(player->mdlId);
    MgPlayerVibrateCreate(player->mgPlayer);
}

void fn_1_8AD4(M765_PLAYER *player)
{
    fn_1_E4E4(&player->unk8C);
    memset(player, 0, sizeof(M765_PLAYER));
}

void fn_1_8B14(M765_PLAYER *player)
{
}

#define ABS(x) (((x) >= 0.0f) ? (x) : -(x))

s32 fn_1_9504(M765_PLAYER *player)
{
    M765_WORK *work = player->work;
    M765_CAMERA *camera = &work->camera;
    M765_EFFECT *effect = &work->effect;
    s32 i;
    M765_CPU *cpu;
    float dist;
    HuVecF dir;
    HuVecF old;
    switch (player->subMode) {
        case 0:
            omVibrate(player->no, 30, 20, 0);
            fn_1_5DC(0x6DD);
            fn_1_98FC(player, 0, 11);
            Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
            Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
            player->velY = sqrtf(2700.0f);
            VECSubtract(&camera->unk30, player->pos, &dir);
            dir.y = 0.0f;
            if (dir.x || dir.z) {
                VECNormalize(&dir, &dir);
                dir.z = -ABS(dir.z);
                VECScale(&dir, &dir, 40.0f);
                player->vel = dir;
            }
            else {
                player->vel = (HuVecF) { 0.0f, 0.0f, -40.0f };
            }
            player->unk74 = 1;
            player->subMode++;
            player->time = 0;
        case 1:
            player->velY += 0.75f;
            player->pos->y += player->velY;
            old = *player->pos;
            VECAdd(player->pos, &player->vel, player->pos);
            for (i = 0; i < 3; i++) {
                cpu = &effect->cpu[i];
                VECSubtract(player->pos, &cpu->pos, &dir);
                dist = VECMag(&dir);
                if (dist < 400.0f && dist > 0.0f) {
                    player->pos->y = old.y;
                    break;
                }
            }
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

void fn_1_98FC(M765_PLAYER *player, s32 spawn, s16 motNo)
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
    player->unk5C = spawn;
}

void fn_1_9A18(M765_PLAYER *player, float angle, s32 knockback)
{
    if (knockback) {
        MgPlayerStunSet(player->mgPlayer, MGPLAYER_STUN_KNOCKBACK, angle, -1);
    }
    else {
        MgPlayerStunSet(player->mgPlayer, MGPLAYER_STUN_HIT, angle, -1);
    }
}

void fn_1_9A88(MGACTOR *actor, int param)
{
    M765_PLAYER *player = (M765_PLAYER *)actor->correctHookParam;
    M765_WORK *work = player->work;
    M765_EFFECT *effect = &work->effect;
    s32 i;
    s16 colMesh = actor->colMesh;
    if (work->mode == 4) {
        for (i = 0; i < 12; i++) {
            if (effect->mdlIdD[i] >= 0 && work->colList[colMesh] == effect->mdlIdA[i]) {
                if (player->unk70 != effect->mdlIdD[i]) {
                    player->unk72 = player->unk70;
                    player->unk70 = effect->mdlIdD[i];
                }
                break;
            }
        }
        for (i = 0; i < 12; i++) {
            if (effect->mdlIdE[i] >= 0 && work->colList[colMesh] == effect->mdlIdB[i]) {
                if (player->unk70 != effect->mdlIdE[i] + 100) {
                    player->unk72 = player->unk70;
                    player->unk70 = effect->mdlIdE[i] + 100;
                }
                break;
            }
        }
        player->unk88 = 0;
        if (work->colList[colMesh] == effect->mdlIdC) {
            player->unk88 = 1;
        }
    }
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
