#include "REL/nomath.h"
#include "REL/m774Dll.h"
#include "game/audio.h"
#include "game/hsfex.h"
#include "game/charman.h"
#include "game/gamework.h"
#include "game/mg/seqman.h"
#include "game/pad.h"
#include "humath.h"

typedef struct M774MotTbl_s {
    u16 motNo;
    float shift;
    u32 attr;
} M774_MOTTBL;

/* main.c */
s32 fn_1_1724(s32 no);
u32 fn_1_1774(u32 no);
u32 fn_1_1790(u32 no);
void fn_1_1BD8(u32 no, HuVecF *pos);
s32 fn_1_1C50(u32 no);
void fn_1_1C68(u32 no, s32 a, s32 b);
void fn_1_E80(u32 bit, float x, float y, float z, float radius);
/* b.c */
s32 fn_1_4928(HuVecF *pos);
s32 fn_1_52AC(s32 seNo, HuVecF *pos);
void fn_1_5A60(s32 seNo, s32 seId, HuVecF *pos, s32 panOn, s32 volOn);
float fn_1_5E18(float a, float b, float t);
float fn_1_5FE8(HuVecF *a, HuVecF *b);
float fn_1_6180(HuVecF *a, HuVecF *b);
/* d.c */
void fn_1_CDDC(HuVecF *pos, float x, s32 flag, HuVecF *out);
s32 fn_1_CF10(HuVecF *pos, float range);
s32 fn_1_D0E8(u32 no);

extern OMOBJ *lbl_1_bss_4E0;
extern OMOBJ *lbl_1_bss_4DC[4];
extern M774_PLAYER *lbl_1_bss_4B4[10];
extern s32 lbl_1_bss_4B0;

u32 lbl_1_data_130[6] = { 0xB00000, 0xB00001, 0xB00002, 0xAA008F, 0xB00006, 0xB00007 };

M774_MOTTBL lbl_1_data_148[6] = {
    { 0, 0.2f, 0x40000001 },
    { 1, 0.2f, 0x40000001 },
    { 2, 0.2f, 0x40000001 },
    { 3, 0.2f, 0 },
    { 4, 0.2f, 0 },
    { 5, 0.2f, 0 },
};

HuVecF lbl_1_data_190[2] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };
float lbl_1_data_1A8[2] = { 0.0f, 0.0f };
HuVecF lbl_1_data_1B0[2] = { { 150.0f, 0.0f, 10000.0f }, { -150.0f, 0.0f, 10000.0f } };
float lbl_1_data_1C8[5] = { 180.0f, 180.0f, 0.0f, 0.0f, 0.0f };

M774_PLAYERPARAM lbl_1_data_1DC = {
    50.0f, 200.0f, 10.0f, 20.0f, -1.5f, 0, { { 1, 1.8f }, { 2, 1.2f } }, { 3, 4, 5 }, { 0 }
};

M774_CHARPARAM lbl_1_data_214[1] = {
    { -1, { 0 } },
};

M774_COMPARAM lbl_1_data_21C[5] = {
    { 0.1f, 0.2f },
    { 0.12f, 0.4f },
    { 0.14f, 0.6f },
    { 0.16f, 0.8f },
    { 0.15f, 0.5f },
};

void fn_1_7B04(OMOBJ *obj);
void fn_1_7B54(OMOBJ *obj);
void fn_1_7CE4(OMOBJ *obj);
void fn_1_80F4(OMOBJ *obj);
s32 fn_1_8240(M774_PLAYER *player);
s32 fn_1_8360(M774_PLAYER *player);
s32 fn_1_8714(M774_PLAYER *player);
s32 fn_1_88AC(M774_PLAYER *player);
void fn_1_89C4(OMOBJ *obj);
void fn_1_8B24(OMOBJ *obj);
void fn_1_8BA4(M774_PLAYER *player);
void fn_1_8BC0(M774_PLAYER *player, s32 motNo, float speed);
void fn_1_8C18(OMOBJ *obj);
void fn_1_8C80(OMOBJ *obj, s32 motNo);
s32 fn_1_8E0C(OMOBJ *obj);
void fn_1_8E98(M774_PLAYER *player);
s32 fn_1_91D0(M774_COL *col, M774_COL *other);
void fn_1_91FC(M774_PLAYER *player);
void fn_1_9218(M774_PLAYER *player);
float fn_1_9678(M774_PLAYER *player);
void fn_1_9820(M774_PLAYER *player);
void fn_1_9854(M774_PLAYER *player, s32 mdlId);

void fn_1_79E4(OMOBJMAN *objman)
{
    OMOBJ *obj;
    s32 i;
    lbl_1_bss_4E0 = omAddObjEx(objman, 14, 0, 0, -1, fn_1_7B54);
    fn_1_7B04(lbl_1_bss_4E0);
    omMakeGroupEx(objman, 0, 1);
    for (i = 0; i < 1; i++) {
        obj = lbl_1_bss_4DC[i] = omAddObjEx(objman, 10, 1, 6, 0, fn_1_7CE4);
        obj->work[0] = i;
        obj->work[1] = i;
        obj->work[2] = i;
        fn_1_1C68(i, i, GwPlayerConf[i].charNo);
    }
}

void fn_1_7AE0(void)
{
    CharModelKill(-1);
}

void fn_1_7B04(OMOBJ *obj)
{
    s32 i;
    for (i = 0; i < 2; i++) {
        lbl_1_bss_4B4[i] = NULL;
    }
    lbl_1_bss_4B0 = 0;
}

void fn_1_7B54(OMOBJ *obj)
{
    M774_PLAYER *player;
    s32 i;
    if (!lbl_1_bss_4B0) {
        lbl_1_bss_4B0 = 1;
    }
    for (i = 0; i < 2; i++) {
        player = lbl_1_bss_4B4[i];
        if (player != NULL) {
            if (player->timer > 0) {
                player->timer--;
            }
            fn_1_91FC(player);
        }
    }
}

void fn_1_7BF8(M774_PLAYER *player)
{
    s32 i;
    s32 idx;
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_4B4[i] == NULL) {
            lbl_1_bss_4B4[i] = player;
            idx = player->idx;
            player->pos = lbl_1_data_190[idx];
            player->pos.y += player->col.u.actor.radius;
            player->col.u.actor.oldPos = player->pos;
            player->vel.x = player->vel.y = player->vel.z = 0.0f;
            player->rot.y = lbl_1_data_1A8[idx];
            break;
        }
    }
}

static inline void M774PlayerAdd(M774_PLAYER *player)
{
    s32 i;
    s32 idx;
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_4B4[i] == NULL) {
            lbl_1_bss_4B4[i] = player;
            idx = player->idx;
            player->pos = lbl_1_data_190[idx];
            player->pos.y += player->col.u.actor.radius;
            player->col.u.actor.oldPos = player->pos;
            player->vel.x = player->vel.y = player->vel.z = 0.0f;
            player->rot.y = lbl_1_data_1A8[idx];
            break;
        }
    }
}

void fn_1_7CE4(OMOBJ *obj)
{
    M774_PLAYER *player;
    M774_COL *col;
    M774_PLAYERWORK *work;
    M774_PLAYERPARAM *param;
    M774_CHARPARAM *entry;
    s32 i;
    u32 charNo;
    s32 playerNo;
    s32 mdlId;
    u32 no;
    u32 idx;
    s32 motId;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M774_PLAYERWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M774_PLAYERWORK));
    obj->stat |= 0x100;
    player = &work->player;
    playerNo = work->playerNo = obj->work[0];
    charNo = work->charNo = GwPlayerConf[playerNo].charNo;
    no = player->no = obj->work[1];
    idx = player->idx = obj->work[2];
    player->unkF4 = idx & 1;
    player->fc = 1;
    player->camBit = fn_1_1774(no);
    player->com = GwPlayerConf[playerNo].type;
    player->comDif = GwPlayerConf[playerNo].comDif & 3;
    player->comMode = 0;
    mdlId = CharModelCreate(charNo, 8);
    obj->mdlId[0] = mdlId;
    Hu3DModelCameraSet(mdlId, player->camBit);
    Hu3DModelLayerSet(mdlId, 4);
    Hu3DModelShadowSet(mdlId);
    CharEffectLayerSet(6);
    for (i = 0; i < 6; i++) {
        motId = CharMotionCreate(charNo, lbl_1_data_130[i]);
        obj->mtnId[i] = motId;
    }
    CharMotionDataClose(charNo);
    player->motNo = -1;
    fn_1_8C80(obj, 0);
    param = &player->param;
    *param = lbl_1_data_1DC;
    entry = lbl_1_data_214;
    param->height = CharModelHeightGet(charNo);
    for (; entry->charNo >= 0; entry++) {
        if (entry->charNo == charNo) {
            param->tail.raw = entry->tail.raw;
            break;
        }
    }
    col = &player->col;
    col->flags = 1;
    col->mask = fn_1_1790(no) | 0x10 | 0x60;
    col->id = 0;
    col->no = playerNo;
    col->type = 0;
    col->user = obj;
    col->func = (void (*)(void *))fn_1_8B24;
    col->u.actor.hook = (M774_COLHOOK)fn_1_91D0;
    col->u.actor.pos = &player->pos;
    col->u.actor.vel = &player->vel;
    col->u.actor.oldPos = *col->u.actor.pos;
    col->u.actor.radius = 60.0f;
    col->u.actor.unk4C = 0.0f;
    col->u.actor.height = param->height;
    col->u.actor.weight = 0.0f;
    fn_1_10F84(col);
    M774PlayerAdd(player);
    player->col.u.actor.oldPos = player->pos;
    work->mode = 0;
    work->unk1F0 = 1;
    obj->objFunc = fn_1_80F4;
}

void fn_1_80F4(OMOBJ *obj)
{
    M774_PLAYERWORK *work;
    M774_PLAYER *player;
    M774_PLAYERPARAM *param;
    work = obj->data;
    player = &work->player;
    param = &player->param;
    fn_1_9820(player);
    fn_1_8BA4(player);
    player->motEnd = fn_1_8E0C(obj);
    switch (work->mode) {
        case 0:
            if (fn_1_8240(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 1:
            if (fn_1_8360(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 2:
            if (fn_1_8714(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 3:
            if (fn_1_88AC(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
    }
    fn_1_8C18(obj);
    VECAdd(&player->pos, &player->vel, &player->pos);
    fn_1_89C4(obj);
}

s32 fn_1_8240(M774_PLAYER *player)
{
    M774_PLAYERPARAM *param;
    s32 done;
    param = &player->param;
    done = 0;
    switch (player->mode) {
        case 0:
            player->mode++;
            player->time = 0;
            player->startPos = player->pos;
            player->pos.z -= 500.0;
        case 1:
            player->stickAngle = 0.0f;
            player->stickMag = 0.4f;
            if (player->pos.z < player->startPos.z) {
                break;
            }
            player->mode++;
            player->time = 0;
        case 2:
            if (MgSeqModeGet() != 5) {
                break;
            }
            player->mode++;
            player->time = 0;
        default:
            done = 1;
            break;
    }
    fn_1_8E98(player);
    return done;
}

s32 fn_1_8360(M774_PLAYER *player)
{
    s32 padNo;
    s32 done;
    M774_PLAYERWORK *work;
    M774_PLAYERPARAM *param;
    float stkX;
    float stkY;
    param = &player->param;
    done = 0;
    switch (player->mode) {
        case 0:
            player->mode++;
            player->time = 0;
        case 1:
            if (MgSeqModeGet() == 6) {
                player->mode++;
                player->time = 0;
                done = 1;
                break;
            }
            if (player->com) {
                fn_1_9218(player);
            }
            else if (player->fc) {
                work = (M774_PLAYERWORK *)player;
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
        default:
            done = 1;
            break;
    }
    fn_1_8E98(player);
    return done;
}

s32 fn_1_8714(M774_PLAYER *player)
{
    M774_PLAYERPARAM *param;
    s32 done;
    s32 idx;
    M774_PLAYERWORK *work;
    param = &player->param;
    done = 0;
    switch (player->mode) {
        case 0:
            player->mode++;
            player->time = 0;
        case 1:
            fn_1_8E98(player);
            if (!fn_1_1724(3)) {
                break;
            }
            player->mode++;
            player->time = 0;
            idx = player->idx;
            player->pos = lbl_1_data_1B0[idx];
            player->pos.y += player->col.u.actor.radius;
            player->vel.x = player->vel.y = player->vel.z = 0.0f;
            player->rot.y = lbl_1_data_1C8[idx];
            player->rot.x = player->rot.z = 0.0f;
            player->motWait = 0;
            player->hitTime = 0;
            player->col.flags = 0;
            fn_1_8BC0(player, param->motIdle, 1.0f);
            if (player->fc) {
                work = (M774_PLAYERWORK *)player;
            }
        case 2:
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

s32 fn_1_88AC(M774_PLAYER *player)
{
    M774_PLAYERPARAM *param;
    M774_PLAYERWORK *work;
    s32 done;
    param = &player->param;
    done = 0;
    switch (player->mode) {
        case 0:
            if (fn_1_1C50(player->no) >= 0) {
                fn_1_8BC0(player, param->mot[1], 1.0f);
            }
            else {
                fn_1_8BC0(player, param->mot[2], 1.0f);
            }
            if (player->fc) {
                work = (M774_PLAYERWORK *)player;
                work->unk1F0 = 0;
                CharModelVoiceVolSet(work->charNo, 127);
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

void fn_1_89C4(OMOBJ *obj)
{
    M774_PLAYERWORK *work;
    M774_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    work->unk1EC++;
    if (player->motAttr & 0x40000001) {
        if (CharMotionShiftIDGet(work->charNo) < 0) {
            CharModelAttrSet(work->charNo, 0x40000001);
            player->motAttr &= ~0x40000001;
        }
    }
    if (player->motWait && fn_1_8E0C(obj)) {
        player->motWait = 0;
    }
    CharModelVoicePanSet(work->charNo, fn_1_4928(&player->pos));
}

void fn_1_8AB0(OMOBJ *obj, s32 seNo)
{
    M774_PLAYERWORK *work;
    M774_PLAYER *player;
    s32 id;
    work = obj->data;
    player = &work->player;
    id = CharFXPlayPan(work->charNo, seNo, fn_1_4928(&player->pos));
    fn_1_5A60(seNo, id, &player->pos, 1, 0);
}

void fn_1_8B24(OMOBJ *obj)
{
    M774_PLAYERWORK *work;
    M774_PLAYER *player;
    s32 mdlId;
    HuVecF pos;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    fn_1_9854(player, mdlId);
    pos = player->pos;
    fn_1_1BD8(player->no, &pos);
}

void fn_1_8BA4(M774_PLAYER *player)
{
    player->motReq = -1;
    player->motSpeed = 1.0f;
}

void fn_1_8BC0(M774_PLAYER *player, s32 motNo, float speed)
{
    player->motReq = motNo;
    player->motSpeed = speed;
}

void fn_1_8BCC(M774_PLAYER *player, s32 motNo, float speed)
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

void fn_1_8C18(OMOBJ *obj)
{
    M774_PLAYERWORK *work;
    M774_PLAYER *player;
    work = obj->data;
    player = &work->player;
    if (player->motReq != -1) {
        fn_1_8C80(obj, player->motReq);
        Hu3DMotionSpeedSet(obj->mdlId[0], player->motSpeed);
    }
}

void fn_1_8C80(OMOBJ *obj, s32 motNo)
{
    M774_PLAYERWORK *work;
    M774_PLAYER *player;
    s32 motId;
    s32 mdlId;
    float shift;
    u32 attr;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    if (motNo == -1) {
        player->motNo = -1;
    }
    else if (player->motNo != motNo && motNo < 6) {
        if (player->motNo < 0 || fn_1_1724(4)) {
            shift = 0.0f;
        }
        else {
            shift = 60.0f * lbl_1_data_148[motNo].shift;
        }
        player->motNo = motNo;
        player->motTime = 0;
        motId = obj->mtnId[lbl_1_data_148[motNo].motNo];
        if (motId == -1) {
            player->motNo = -1;
        }
        attr = lbl_1_data_148[motNo].attr;
        player->motAttr = attr;
        attr &= ~0x40000001;
        CharMotionShiftSet(work->charNo, motId, 0.0f, shift, attr);
        CharMotionSpeedSet(work->charNo, 1.0f);
        if (attr & 0x40000004) {
            Hu3DMotionTimeSet(mdlId, Hu3DMotionMotionMaxTimeGet(motId));
        }
    }
}

s32 fn_1_8E0C(OMOBJ *obj)
{
    M774_PLAYERWORK *work;
    M774_PLAYER *player;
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

static inline void M774PlayerMotSet(M774_PLAYER *player, s32 motNo, float speed)
{
    player->motReq = motNo;
    player->motSpeed = speed;
}

void fn_1_8E98(M774_PLAYER *player)
{
    M774_PLAYERPARAM *param;
    float mag;
    float speed;
    float walkSpeed;
    float runSpeed;
    s32 motIdle;
    s32 motWalk;
    s32 motRun;
    s32 wait;
    s32 run;
    M774_PLAYERWORK *work;
    s32 seNo;
    param = &player->param;
    mag = player->stickMag;
    if (fn_1_D0E8(player->no)) {
        player->hitTime = 60;
        player->motWait = 1;
        M774PlayerMotSet(player, param->mot[0], 1.0f);
        if (player->fc) {
            work = (M774_PLAYERWORK *)player;
            omVibrate(work->playerNo, 12, 4, 4);
        }
    }
    if (player->hitTime) {
        if (!player->motWait) {
            M774PlayerMotSet(player, param->motIdle, 1.0f);
        }
        player->vel.x = player->vel.z = 0.0f;
        return;
    }
    walkSpeed = param->move[0].speed;
    runSpeed = param->move[1].speed;
    motIdle = param->motIdle;
    motWalk = param->move[0].mot;
    motRun = param->move[1].mot;
    if (motWalk == -1) {
        if (motRun == -1) {
            motWalk = motRun = motIdle;
        }
        else {
            motWalk = motRun;
        }
    }
    else if (motRun == -1) {
        motRun = motWalk;
    }
    wait = player->motWait;
    if (mag >= 0.15f && !player->timer) {
        player->motWait = 0;
        speed = mag * param->unk8;
        player->vel.x = speed * sin(M_PI * player->stickAngle / 180.0);
        player->vel.z = speed * cos(M_PI * player->stickAngle / 180.0);
        player->rot.y = fn_1_5E18(player->rot.y, player->stickAngle, 0.5f);
        run = 0;
        if (!wait) {
            if (mag < (player->motNo == motRun ? 0.45 : 0.5)) {
                player->motReq = motWalk;
                player->motSpeed = mag * walkSpeed;
            }
            else {
                player->motReq = motRun;
                player->motSpeed = mag * runSpeed;
                run = 1;
            }
        }
        if (!player->fc) {
            player->stepDist += VECMag(&player->vel);
            speed = 180.0f;
            if (player->stepDist > speed) {
                player->stepDist -= speed;
                if (player->stepDist > speed) {
                    player->stepDist = speed;
                }
                seNo = !run ? 0x32B : 0x32C;
                fn_1_52AC(seNo, &player->pos);
            }
        }
    }
    else {
        if (!wait) {
            player->motReq = motIdle;
            player->motSpeed = 1.0f;
        }
        player->vel.x = player->vel.z = 0.0f;
    }
}

s32 fn_1_91D0(M774_COL *col, M774_COL *other)
{
    OMOBJ *obj;
    M774_PLAYERWORK *work;
    M774_PLAYER *player;
    obj = col->user;
    work = obj->data;
    player = &work->player;
    return 1;
}

void fn_1_91FC(M774_PLAYER *player)
{
    if (player->hitTime > 0) {
        player->hitTime--;
    }
}

void fn_1_9218(M774_PLAYER *player)
{
    M774_COMPARAM *comParam;
    float rate;
    float mag;
    float angle;
    comParam = &lbl_1_data_21C[player->comDif];
    rate = 1.0 - comParam->unk4;
    angle = 0.0f;
    mag = 1.0f;
    switch (player->comMode) {
        case 0:
            player->comMode++;
            player->comAngle = 0.0f;
            player->comMag = 0.0f;
            player->comTarget = player->pos;
        case 1:
            fn_1_CDDC(&player->pos, M774_RANDS(), 1, &player->comTarget);
            player->comMode++;
        case 2:
            angle = fn_1_9678(player);
            if (fn_1_6180(&player->pos, &player->comTarget) < 50.0) {
                player->comMode++;
                player->comTime = 48.0 * rate + 48.0 * (rate * M774_RANDF());
                break;
            }
            if (fn_1_D0E8(player->no) || fn_1_CF10(&player->pos, 205.0f)) {
                player->comMode = 4;
                player->comTime = 48.0 * rate + 48.0 * (rate * M774_RANDF());
            }
            break;
        case 3:
            mag = 0.0f;
            if (--player->comTime > 0) {
                break;
            }
            player->comMode = 1;
            break;
        case 4:
            mag = 0.0f;
            if (--player->comTime > 0) {
                break;
            }
            player->comMode++;
            fn_1_CDDC(&player->pos, player->pos.x, 0, &player->comTarget);
        case 5:
            angle = fn_1_9678(player);
            if (fn_1_6180(&player->pos, &player->comTarget) > 50.0) {
                break;
            }
            player->comMode++;
            player->comTime = 48.0 * rate + 48.0 * (rate * M774_RANDF());
        case 6:
            mag = 0.0f;
            if (--player->comTime > 0) {
                break;
            }
            player->comMode = 2;
            fn_1_CDDC(&player->pos, -player->pos.x, 1, &player->comTarget);
            break;
    }
    player->comAngle = fn_1_5E18(player->comAngle, angle, comParam->unk0);
    player->stickAngle = player->comAngle;
    player->comMag += comParam->unk0 * (mag - player->comMag);
    player->stickMag = player->comMag;
}

static inline double M774Absd(float x)
{
    return fabs(x);
}

float fn_1_9678(M774_PLAYER *player)
{
    HuVecF target;
    float angle0;
    float angle1;
    float tz;
    float tx;
    target = player->comTarget;
    angle0 = fn_1_5FE8(&player->pos, &target);
    target.z = player->pos.z;
    angle1 = fn_1_5FE8(&player->pos, &target);
    tz = M774Absd(player->pos.z - player->comTarget.z) / 300.0;
    if (tz > 1.0) {
        tz = 1.0f;
    }
    tx = M774Absd(player->pos.x - player->comTarget.x) / 150.0;
    if (tx > 1.0) {
        tx = 1.0f;
    }
    return fn_1_5E18(angle0, angle1, tz * tx);
}

void fn_1_9820(M774_PLAYER *player)
{
    player->btnDown = 0;
    player->btn = 0;
    player->stickAngle = 0.0f;
    player->stickMag = 0.0f;
}

void fn_1_9854(M774_PLAYER *player, s32 mdlId)
{
    float y;
    player->rot.y = fmodf(player->rot.y, 360);
    if (player->rot.y < 0.0) {
        player->rot.y += 360.0;
    }
    y = player->pos.y - player->col.u.actor.radius;
    Hu3DModelPosSet(mdlId, player->pos.x, y, player->pos.z);
    Hu3DModelRotSetV(mdlId, &player->rot);
    fn_1_E80(player->camBit, player->pos.x, player->pos.y, player->pos.z, 300.0f);
    player->motTime++;
}

float fn_1_9978(u32 no)
{
    M774_PLAYER *player;
    s32 i;
    float mag;
    mag = 0.0f;
    for (i = 0; i < 2; i++) {
        player = lbl_1_bss_4B4[i];
        if (player != NULL && player->no == no) {
            mag = VECMag(&player->vel);
            break;
        }
    }
    return mag;
}
