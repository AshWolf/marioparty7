#include "REL/nomath.h"
#include "REL/m766dll.h"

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
    fn_1_D1A8((M766_PAD *)&player->unk88, player);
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
    fn_1_D29C(&player->unk88);
    Hu3DModelKill(player->mdlIdDC);
    memset(player, 0, sizeof(M766_PLAYER));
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
