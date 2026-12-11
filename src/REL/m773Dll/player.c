#include "REL/nomath.h"
#include "REL/m773Dll.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/gamework.h"
#include "game/pad.h"
#include "game/mg/seqman.h"

typedef struct M773MotTbl_s {
    u16 motNo;
    float shift;
    u32 attr;
} M773_MOTTBL;

typedef struct M773ParamTail_s {
    float unk38;
    float unk3C;
    float unk40;
    float unk44;
} M773_PARAMTAIL;

typedef struct M773CharParam_s {
    s32 charNo;
    M773_PARAMTAIL tail;
} M773_CHARPARAM;

typedef struct M773ComParam_s {
    float height;
    float time;
} M773_COMPARAM;

u32 lbl_1_data_110[6] = {
    0x00B00000,
    0x00AA00A0,
    0x00AA00A1,
    0x00AA00A2,
    0x00B00006,
    0x00B00007,
};
M773_MOTTBL lbl_1_data_128[6] = {
    { 0, 0.2f, 0x40000001 },
    { 1, 0.2f, 0x40000001 },
    { 2, 0.2f, 0x40000001 },
    { 3, 0.2f, 0x40000001 },
    { 4, 0.2f, 0 },
    { 5, 0.2f, 0 },
};
HuVecF lbl_1_data_170[2] = { { -250.0f, -400.0f, 0.0f }, { 250.0f, -400.0f, 0.0f } };
float lbl_1_data_188[2] = { 180.0f, 180.0f };
HuVecF lbl_1_data_190[2] = { { -180.0f, 2680.0f, -370.0f }, { 180.0f, 2680.0f, -370.0f } };
float lbl_1_data_1A8[5] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
M773_PLAYERPARAM lbl_1_data_1BC = { 50.0f, 200.0f, 25.0f, 36.666668f, 16.666666f, -1.3333334f, 25.0f, 60.0f, 0, 4, 5, 1, 2, 3, 0.0f, 0.0f, 0.0f, 50.0f };
M773_CHARPARAM lbl_1_data_204[1] = { { -1, { 0.0f, 0.0f, 0.0f, 0.0f } } };
float lbl_1_data_218[4] = { 130.0f, 250.0f, 110.0f, 230.0f };
float lbl_1_data_228[4] = { 130.0f, 250.0f, 110.0f, 230.0f };
M773_COMPARAM lbl_1_data_238[5] = { { 0.18f, 0.07f }, { 0.45f, 0.25f }, { 0.6f, 0.3f }, { 0.8f, 0.4f }, { 0.33f, 0.11f } };
s32 lbl_1_data_260[3] = { 0, 0, 0 };

OMOBJ *lbl_1_bss_338;
OMOBJ *lbl_1_bss_334[1];
M773_PLAYER *lbl_1_bss_30C[10];
s32 lbl_1_bss_308;

void fn_1_6BD8(OMOBJMAN *objman)
{
    s32 i;
    OMOBJ *obj;
    lbl_1_bss_338 = omAddObjEx(objman, 14, 0, 0, -1, fn_1_6D48);
    fn_1_6CF8(lbl_1_bss_338);
    omMakeGroupEx(objman, 0, 1);
    for (i = 0; i < 1; i++) {
        obj = lbl_1_bss_334[i] = omAddObjEx(objman, 10, 1, 6, 0, fn_1_6EFC);
        obj->work[0] = i;
        obj->work[1] = i;
        obj->work[2] = i;
        fn_1_E5C(i, i, GwPlayerConf[i].charNo);
    }
}

void fn_1_6CD4(void)
{
    CharModelKill(-1);
}

void fn_1_6CF8(OMOBJ *obj)
{
    s32 i;
    for (i = 0; i < 2; i++) {
        lbl_1_bss_30C[i] = NULL;
    }
    lbl_1_bss_308 = 0;
}

void fn_1_6D48(OMOBJ *obj)
{
    M773_PLAYER *player;
    s32 i;
    if (!lbl_1_bss_308) {
        lbl_1_bss_308 = 1;
    }
    for (i = 0; i < 2; i++) {
        player = lbl_1_bss_30C[i];
        if (player != NULL) {
            if (player->timer > 0) {
                player->timer--;
            }
            fn_1_8B4C(player);
        }
    }
}

static inline void M773PlayerAdd(M773_PLAYER *player)
{
    s32 i;
    s32 idx;
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_30C[i] == NULL) {
            lbl_1_bss_30C[i] = player;
            idx = player->idx;
            player->pos = lbl_1_data_170[idx];
            player->pos.y += player->col.u.actor.radius;
            player->colPos = player->pos;
            player->col.u.actor.oldPos = player->colPos;
            player->vel.x = player->vel.y = player->vel.z = 0.0f;
            player->rot.y = lbl_1_data_188[idx];
            player->side = player->no & 1;
            break;
        }
    }
}

void fn_1_6DEC(M773_PLAYER *player)
{
    s32 i;
    s32 idx;
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_30C[i] == NULL) {
            lbl_1_bss_30C[i] = player;
            idx = player->idx;
            player->pos = lbl_1_data_170[idx];
            player->pos.y += player->col.u.actor.radius;
            player->colPos = player->pos;
            player->col.u.actor.oldPos = player->colPos;
            player->vel.x = player->vel.y = player->vel.z = 0.0f;
            player->rot.y = lbl_1_data_188[idx];
            player->side = player->no & 1;
            break;
        }
    }
}

void fn_1_6EFC(OMOBJ *obj)
{
    M773_PLAYER *player;
    M773_COL *col;
    M773_PLAYERWORK *work;
    M773_PLAYERPARAM *param;
    M773_CHARPARAM *entry;
    s32 i;
    u32 charNo;
    s32 playerNo;
    s32 mdlId;
    s32 idx;
    s32 motId;
    s32 no;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M773_PLAYERWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M773_PLAYERWORK));
    obj->stat |= 0x100;
    player = &work->player;
    playerNo = work->playerNo = obj->work[0];
    charNo = work->charNo = GwPlayerConf[playerNo].charNo;
    no = player->no = obj->work[1];
    idx = player->idx = obj->work[2];
    player->unkF4 = idx & 1;
    player->fc = 1;
    player->camBit = 0xFFFF;
    player->com = GwPlayerConf[playerNo].type;
    player->comDif = GwPlayerConf[playerNo].comDif & 3;
    player->comMode = 0;
    mdlId = CharModelCreate(charNo, 2);
    obj->mdlId[0] = mdlId;
    Hu3DModelCameraSet(mdlId, player->camBit);
    Hu3DModelLayerSet(mdlId, 3);
    CharEffectLayerSet(4);
    for (i = 0; i < 6; i++) {
        motId = CharMotionCreate(charNo, lbl_1_data_110[i]);
        obj->mtnId[i] = motId;
    }
    CharMotionDataClose(charNo);
    player->motNo = -1;
    fn_1_80B8(obj, 0);
    param = &player->param;
    *param = lbl_1_data_1BC;
    entry = lbl_1_data_204;
    param->height = CharModelHeightGet(charNo);
    for (; entry->charNo >= 0; entry++) {
        if (entry->charNo == charNo) {
            *(M773_PARAMTAIL *)&param->unk38 = entry->tail;
            break;
        }
    }
    col = &player->col;
    col->flags = 1;
    col->mask = 0x1DF;
    col->id = 0;
    col->no = playerNo;
    col->type = 0;
    col->user = obj;
    col->func = (void (*)(void *))fn_1_7EEC;
    col->u.actor.hook = (M773_COLHOOK)fn_1_8808;
    col->u.actor.pos = &player->colPos;
    col->u.actor.vel = &player->vel;
    col->u.actor.oldPos = *col->u.actor.pos;
    col->u.actor.radius = 50.0f;
    col->u.actor.unk4C = 0.0f;
    col->u.actor.height = param->height;
    col->u.actor.weight = 0.0f;
    fn_1_EE80(col);
    M773PlayerAdd(player);
    player->col.u.actor.oldPos = player->pos;
    work->mode = 0;
    work->unk21C = 1;
    obj->objFunc = fn_1_72EC;
}

void fn_1_72EC(OMOBJ *obj)
{
    M773_PLAYER *player;
    M773_PLAYERWORK *work;
    M773_PLAYERPARAM *param;
    work = obj->data;
    player = &work->player;
    param = &player->param;
    fn_1_8F78(player);
    fn_1_7FDC(player);
    player->motEnd = fn_1_8244(obj);
    switch (work->mode) {
        case 0:
            if (fn_1_7438(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 1:
            if (fn_1_7638(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 2:
            if (fn_1_7AAC(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 3:
            if (fn_1_7C74(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
    }
    fn_1_8050(obj);
    VECAdd(&player->pos, &player->vel, &player->pos);
    fn_1_7D8C(obj);
}

s32 fn_1_7438(M773_PLAYER *player)
{
    M773_PLAYERPARAM *param;
    s32 done;
    s32 no;
    float h;
    param = &player->param;
    done = 0;
    switch (player->mode) {
        case 0:
            player->mode++;
            player->time = 0;
            player->startPos = player->pos;
            fn_1_DCC(player->no, &player->pos);
            fn_1_D94(0);
        case 1:
            if (player->pos.y < 0.0) {
                if ((++player->time & 7) == 0) {
                    player->btn |= 0x100;
                    player->btnDown |= 0x100;
                }
            }
            no = (player->no << 1) + player->side;
            h = fn_1_BF5C(no, player->pos.y);
            if (h > 400.0) {
                break;
            }
            player->mode++;
            player->time = 0;
            player->stickAngle = (player->side == 0) ? 90.0 : 270.0;
            player->stickMag = 1.0f;
        case 2:
            if (++player->time < 60) {
                break;
            }
            player->mode++;
            player->time = 0;
            fn_1_D94(1);
        case 3:
            if (MgSeqModeGet() != 5) {
                break;
            }
            player->mode++;
            player->time = 0;
        default:
            done = 1;
            break;
    }
    fn_1_82D0(player);
    return done;
}

s32 fn_1_7638(M773_PLAYER *player)
{
    s32 padNo;
    s32 done;
    M773_PLAYERWORK *work;
    M773_PLAYERPARAM *param;
    float stkX;
    float stkY;
    param = &player->param;
    done = 0;
    switch (player->mode) {
        case 0:
            player->mode++;
            player->time = 0;
            player->pushCnt = 0;
            player->pushSpd = 0.0f;
            player->motRate = 1.0f;
        case 1:
            if (MgSeqModeGet() == 6) {
                player->mode++;
                player->time = 0;
                break;
            }
            if (player->com) {
                fn_1_8BBC(player);
            }
            else if (player->fc) {
                work = (M773_PLAYERWORK *)player;
                padNo = GwPlayerConf[work->playerNo].padNo;
                stkX = HuPadStkX[padNo];
                stkY = -HuPadStkY[padNo];
                player->btn = HuPadBtn[padNo];
                player->btnDown = HuPadBtnDown[padNo];
                player->stickAngle = 180.0 * (atan2(stkX, stkY) / M_PI);
                player->stickMag = 0.017857144f * sqrtf(stkX * stkX + stkY * stkY);
                if (player->stickMag > 1.0f) {
                    player->stickMag = 1.0f;
                }
                player->stickAngle = fmodf(player->stickAngle + CRotM[0].y, 360.0);
            }
            break;
        case 2:
            if (MgSeqModeGet() == 5) {
                player->vel.x *= 0.98;
                player->vel.z *= 0.98;
                break;
            }
            player->mode++;
            player->time = 0;
            player->timer = 6000;
        case 3:
            if (++player->time < 10) {
                break;
            }
            player->mode++;
            player->time = 0;
        default:
            done = 1;
            break;
    }
    fn_1_82D0(player);
    return done;
}

inline void fn_1_7FF8(M773_PLAYER *player, s32 motNo, float speed);

s32 fn_1_7AAC(M773_PLAYER *player)
{
    M773_PLAYERPARAM *param;
    s32 done;
    s32 idx;
    M773_PLAYERWORK *work;
    param = &player->param;
    done = 0;
    switch (player->mode) {
        case 0:
            player->mode++;
            player->time = 0;
            player->timer = 6000;
        case 1:
            fn_1_82D0(player);
            if (!fn_1_D7C(3)) {
                break;
            }
            player->mode++;
            player->time = 0;
            idx = player->idx;
            player->pos = lbl_1_data_190[idx];
            player->pos.y += player->col.u.actor.radius;
            player->colPos = player->pos;
            player->vel.x = player->vel.y = player->vel.z = 0.0f;
            player->rot.y = lbl_1_data_1A8[idx];
            player->rot.x = player->rot.z = 0.0f;
            player->hitTime = 0;
            player->blinkTime = 0;
            player->col.flags = 0;
            fn_1_7FF8(player, param->motWin, 1.0f);
            if (player->fc) {
                work = (M773_PLAYERWORK *)player;
            }
        case 2:
            player->hitTime = 0;
            player->blinkTime = 0;
            if (MgSeqModeGet() != 8) {
                break;
            }
            player->mode++;
            player->time = 0;
        default:
            done = 1;
            break;
    }
    return done;
}

s32 fn_1_7C74(M773_PLAYER *player)
{
    M773_PLAYERPARAM *param;
    M773_PLAYERWORK *work;
    s32 done;
    param = &player->param;
    done = 0;
    switch (player->mode) {
        case 0:
            if (fn_1_E44(player->no) >= 0) {
                fn_1_7FF8(player, param->motWin2, 1.0f);
            }
            else {
                fn_1_7FF8(player, param->motLose, 1.0f);
            }
            if (player->fc) {
                work = (M773_PLAYERWORK *)player;
                work->unk21C = 0;
                CharModelVoiceVolSet(work->charNo, 0x7F);
            }
            player->mode++;
            player->time = 0;
            break;
        case 1:
            if (++player->time < 90) {
                break;
            }
            player->mode++;
            player->time = 0;
        default:
            done = 1;
            break;
    }
    return done;
}

void fn_1_7D8C(OMOBJ *obj)
{
    M773_PLAYERWORK *work;
    M773_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    work->unk218++;
    if (player->motAttr & 0x40000001) {
        if (CharMotionShiftIDGet(work->charNo) < 0) {
            CharModelAttrSet(work->charNo, 0x40000001);
            player->motAttr &= ~0x40000001;
        }
    }
    if (player->unk17C) {
        if (fn_1_8244(obj)) {
            player->unk17C = 0;
        }
    }
    CharModelVoicePanSet(work->charNo, fn_1_3B1C(&player->pos));
}

static inline void M773PlayerSE(OMOBJ *obj, s32 seNo)
{
    M773_PLAYERWORK *work;
    M773_PLAYER *player;
    s32 id;
    work = obj->data;
    player = &work->player;
    id = CharFXPlayPan(work->charNo, seNo, fn_1_3B1C(&player->pos));
    fn_1_4C54(seNo, id, &player->pos, 1, 0);
}

void fn_1_7E78(OMOBJ *obj, s32 seNo)
{
    M773_PLAYERWORK *work;
    M773_PLAYER *player;
    s32 id;
    work = obj->data;
    player = &work->player;
    id = CharFXPlayPan(work->charNo, seNo, fn_1_3B1C(&player->pos));
    fn_1_4C54(seNo, id, &player->pos, 1, 0);
}

void fn_1_7EEC(OMOBJ *obj)
{
    M773_PLAYER *player;
    s32 mdlId;
    M773_PLAYERWORK *work;
    HuVecF pos;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    fn_1_8FAC(player, mdlId);
    pos = lbl_1_data_170[player->idx];
    pos.y = player->pos.y;
    fn_1_DCC(player->no, &pos);
    player->camPos = player->pos;
    player->camPos.y = player->camPos.y + 0.85 * player->param.height;
    if (fn_1_D7C(3)) {
        Hu3DModelShadowSet(mdlId);
    }
}

void fn_1_7FDC(M773_PLAYER *player)
{
    player->motReq = -1;
    player->motSpeed = 1.0f;
}

inline void fn_1_7FF8(M773_PLAYER *player, s32 motNo, float speed)
{
    player->motReq = motNo;
    player->motSpeed = speed;
}

void fn_1_8004(M773_PLAYER *player, s32 motNo, float speed)
{
    if (speed < 0.8) {
        speed = 0.8f;
    }
    if (speed > 2.0) {
        speed = 2.0f;
    }
    player->motReq = motNo;
    player->motSpeed = speed;
}

void fn_1_8050(OMOBJ *obj)
{
    M773_PLAYER *player;
    M773_PLAYERWORK *work;
    work = obj->data;
    player = &work->player;
    if (player->motReq != -1) {
        fn_1_80B8(obj, player->motReq);
        Hu3DMotionSpeedSet(obj->mdlId[0], player->motSpeed);
    }
}

void fn_1_80B8(OMOBJ *obj, s32 motNo)
{
    M773_PLAYER *player;
    M773_PLAYERWORK *work;
    u32 attr;
    s32 motId;
    s32 mdlId;
    float shift;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    if (motNo == -1) {
        player->motNo = -1;
    }
    else if (player->motNo != motNo && motNo < 6) {
        if (player->motNo < 0 || fn_1_D7C(4)) {
            shift = 0.0f;
        }
        else {
            shift = 60.0f * lbl_1_data_128[motNo].shift;
        }
        player->motNo = motNo;
        player->motTime = 0;
        motId = obj->mtnId[lbl_1_data_128[motNo].motNo];
        if (motId == -1) {
            player->motNo = -1;
        }
        attr = lbl_1_data_128[motNo].attr;
        player->motAttr = attr;
        attr &= ~0x40000001;
        CharMotionShiftSet(work->charNo, motId, 0.0f, shift, attr);
        CharMotionSpeedSet(work->charNo, 1.0f);
        if (attr & 0x40000004) {
            Hu3DMotionTimeSet(mdlId, Hu3DMotionMotionMaxTimeGet(motId));
        }
    }
}

s32 fn_1_8244(OMOBJ *obj)
{
    M773_PLAYERWORK *work;
    M773_PLAYER *player;
    work = obj->data;
    player = &work->player;
    if (player->motNo == -1) {
        return 1;
    }
    if (CharMotionEndCheck(work->charNo) && CharMotionShiftIDGet(work->charNo) < 0) {
        return 1;
    }
    return 0;
}

void fn_1_82D0(M773_PLAYER *player)
{
    M773_PLAYERPARAM *param;
    s32 side;
    s32 walk;
    s32 idx;
    s32 push;
    HuVecF *base;
    float s;
    float max;
    float spd;
    float mag;
    float angle;
    param = &player->param;
    mag = player->stickMag;
    angle = player->stickAngle;
    if (player->turnTime == 0 && mag > 0.5) {
        s = sin(M_PI * player->stickAngle / 180.0);
        if (fabs(s) > 0.25) {
            side = (s < 0.0) ? 0 : 1;
            if (side != player->side) {
                player->side = side;
                player->turnTime = 18;
            }
        }
    }
    push = (player->btnDown & 0x100) != 0;
    side = 30;
    if (player->pushCnt > side) {
        player->pushCnt = side;
    }
    player->pushCnt++;
    if (push) {
        s = (60.0f / player->pushCnt) / 6.0;
        player->pushSpd = player->pushSpd + 0.3 * (s - player->pushSpd);
        player->pushCnt = 0;
    }
    s = player->pushSpd;
    if (s < 0.7) {
        s = 0.7f;
    }
    if (s > 1.5) {
        s = 1.5f;
    }
    player->motRate = player->motRate + 0.2 * (s - player->motRate);
    player->pushSpd *= 0.95;
    if (player->hitTime == 0) {
        walk = (player->pushSpd < 0.1) ? 0 : 1;
        if (push) {
            walk = 1;
        }
        if (!walk && player->motNo == param->motPush && player->motTime < 30) {
            walk = 1;
        }
        if (walk) {
            spd = 5.0 * player->pushSpd;
            max = 3.0f;
            if (spd > max) {
                spd = max + 0.2 * (spd - max);
            }
            player->pos.y += spd;
            fn_1_7FF8(player, param->motPush, player->motRate);
        }
        else {
            fn_1_7FF8(player, param->motIdle, 1.0f);
        }
        idx = (player->no << 1) + player->side;
        s = lbl_1_data_218[idx];
        player->rot.y = fn_1_500C(player->rot.y, s, 0.15f);
    }
    else {
        fn_1_7FF8(player, param->motHit, 1.0f);
        if (!player->fc && !player->effOn) {
            fn_1_44A0(0x36F, &player->pos);
            fn_1_CFC0(player->no);
            player->effOn = 1;
        }
    }
    s = player->rot.y;
    idx = player->idx;
    base = &lbl_1_data_170[idx];
    player->pos.x = base->x - param->unk3C * sin(M_PI * s / 180.0);
    player->pos.z = base->z - param->unk3C * cos(M_PI * s / 180.0);
    player->colPos.x = base->x - param->unk44 * sin(M_PI * s / 180.0);
    player->colPos.z = base->z - param->unk44 * cos(M_PI * s / 180.0);
    max = 2655.0f;
    if (player->pos.y >= max) {
        player->pos.y = max;
    }
    player->colPos.y = player->pos.y + param->unk40;
}

s32 fn_1_8808(M773_COL *col, M773_COL *other)
{
    M773_PLAYER *player;
    M773_PLAYERWORK *work;
    OMOBJ *obj;
    s32 hit;
    float angle;
    float dist;
    float dx;
    float dy;
    HuVecF pos;
    HuVecF rot;
    M773_COL *self;
    obj = col->user;
    work = obj->data;
    player = &work->player;
    hit = 0;
    if (fn_1_D7C(3)) {
        return 0;
    }
    if (other->type == 0) {
        self = col;
        if (player->fc) {
            if (other->id == 3) {
                omVibrate(work->playerNo, 20, 4, 4);
            }
            if (other->id == 4) {
                omVibrate(work->playerNo, 20, 4, 4);
            }
        }
        hit = 1;
        dx = other->u.actor.pos->x - col->u.actor.pos->x;
        dy = other->u.actor.pos->y - col->u.actor.pos->y;
        angle = 180.0 * (atan2(dx, dy) / M_PI);
        if (player->hitTime == 0) {
            player->effOn = 0;
            player->hitTime = 48;
            player->col.flags &= ~1;
        }
        if (player->fc) {
            M773PlayerSE(obj, 0x206);
        }
        else {
            fn_1_44A0(0x32F, &player->pos);
        }
        HuAudFXPlay((player->pos.x < 0.0) ? 0x74B : 0x74C);
    }
    if (hit) {
        dist = 1.2 * col->u.actor.radius;
        pos.x = col->u.actor.pos->x + dist * sin(M_PI * angle / 180.0);
        pos.y = col->u.actor.pos->y + dist * cos(M_PI * angle / 180.0);
        pos.y = pos.y + (30.0 + player->param.unk38);
        pos.z = 80.0 + player->pos.z;
        rot.x = 30.0f;
        rot.y = lbl_1_data_228[(player->no << 1) + player->side];
        rot.z = 0.0f;
        CharEffectHitCreate(player->camBit, &pos, &rot);
    }
    return 1;
}

void fn_1_8B4C(M773_PLAYER *player)
{
    if (player->turnTime > 0) {
        player->turnTime--;
    }
    if (player->blinkTime > 0) {
        if (--player->blinkTime == 0) {
            player->col.flags |= 1;
        }
    }
    if (player->hitTime > 0) {
        if (--player->hitTime == 0) {
            player->blinkTime = 60;
        }
    }
}

void fn_1_8BBC(M773_PLAYER *player)
{
    M773_COMPARAM *dif;
    s32 idx;
    float val;
    float max;
    float h;
    dif = &lbl_1_data_238[player->comDif];
    idx = (player->no << 1) + player->side;
    max = 500.0f;
    switch (player->comMode) {
        case 0:
            player->comMode++;
            val = 3.0 + 12.0 * (1.0 - dif->time) * M773_RANDF();
            player->comTime = val;
            val = 100.0 + 100.0 * dif->height;
            val = val + 300.0 * dif->height * M773_RANDF();
            if (val > max) {
                val = max;
            }
            player->comHeight = val;
        case 1:
            h = fn_1_BF5C(idx, player->pos.y);
            if (h < player->comHeight) {
                player->stickAngle = (player->side == 0) ? 90.0 : 270.0;
                player->stickMag = 1.0f;
                val = 100.0 + 70.0 * dif->height;
                val = val + 300.0 * dif->height * M773_RANDF();
                if (val > max) {
                    val = max;
                }
                player->comHeight = val;
            }
            if (--player->comTime <= 0) {
                player->btn |= 0x100;
                player->btnDown |= 0x100;
                val = 3.0 + 3.0 * (1.0 - dif->time);
                val = val + 9.0 * (1.0 - dif->time) * M773_RANDF();
                player->comTime = val;
            }
            break;
    }
}

void fn_1_8F78(M773_PLAYER *player)
{
    player->btnDown = 0;
    player->btn = 0;
    player->stickAngle = 0.0f;
    player->stickMag = 0.0f;
}

void fn_1_8FAC(M773_PLAYER *player, s32 mdlId)
{
    float y;
    player->rot.y = fmodf(player->rot.y, 360.0);
    if (player->rot.y < 0.0) {
        player->rot.y += 360.0;
    }
    y = player->pos.y - player->col.u.actor.radius;
    if (!fn_1_D7C(3)) {
        y += player->param.unk38;
    }
    Hu3DModelPosSet(mdlId, player->pos.x, y, player->pos.z);
    Hu3DModelRotSetV(mdlId, &player->rot);
    if (!(player->blinkTime & 1)) {
        Hu3DModelAttrReset(mdlId, 1);
    }
    else {
        Hu3DModelAttrSet(mdlId, 1);
    }
    player->motTime++;
}

static inline M773_PLAYER *M773PlayerFind(u32 no)
{
    M773_PLAYER *player;
    s32 i;
    for (i = 0; i < 2; i++) {
        player = lbl_1_bss_30C[i];
        if (player != NULL && player->no == no) {
            return player;
        }
    }
    return NULL;
}

M773_PLAYER *fn_1_90F4(u32 no)
{
    M773_PLAYER *player;
    s32 i;
    for (i = 0; i < 2; i++) {
        player = lbl_1_bss_30C[i];
        if (player != NULL && player->no == no) {
            return player;
        }
    }
    return NULL;
}

s32 fn_1_915C(u32 no)
{
    M773_PLAYER *player;
    s32 ret;
    player = M773PlayerFind(no);
    ret = 0;
    if (player != NULL && player->hitTime) {
        ret = 1;
    }
    return ret;
}

void fn_1_91FC(u32 no, HuVecF *pos)
{
    M773_PLAYER *player;
    player = M773PlayerFind(no);
    if (player != NULL) {
        *pos = player->camPos;
    }
}
