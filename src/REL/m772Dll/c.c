#include "REL/nomath.h"
#include "REL/m772Dll.h"
#include "game/audio.h"
#include "game/hsfex.h"
#include "game/charman.h"
#include "game/gamework.h"
#include "game/mg/seqman.h"
#include "game/pad.h"
#include "humath.h"

typedef struct M772MotTbl_s {
    u16 motNo;
    float shift;
    u32 attr;
} M772_MOTTBL;

typedef struct M772ObjMot_s {
    s32 dataNum;
    float shift;
    u32 attr;
} M772_OBJMOT;

/* main.c */
s32 fn_1_1218(s32 no);
s32 fn_1_1524(s32 no);
void fn_1_153C(u32 no, s32 a, s32 b);
/* b.c */
s32 fn_1_41FC(HuVecF *pos);
void fn_1_5334(s32 seNo, s32 seId, HuVecF *pos, s32 panOn, s32 volOn);
/* c.c */
void fn_1_73D8(OMOBJ *obj);
void fn_1_7428(OMOBJ *obj);
void fn_1_7600(OMOBJ *obj);
void fn_1_79D4(OMOBJ *obj);
s32 fn_1_7B20(M772_PLAYER *player);
s32 fn_1_7D8C(M772_PLAYER *player);
s32 fn_1_81E8(M772_PLAYER *player);
s32 fn_1_83A8(M772_PLAYER *player);
void fn_1_84C0(OMOBJ *obj);
void fn_1_86DC(M772_PLAYER *player);
void fn_1_86F8(M772_PLAYER *player, s32 motNo, float speed);
void fn_1_8750(OMOBJ *obj);
void fn_1_87B8(OMOBJ *obj, s32 motNo);
s32 fn_1_8944(OMOBJ *obj);
void fn_1_A25C(M772_PLAYER *player);
void fn_1_74CC(M772_PLAYER *player);
void fn_1_8620(OMOBJ *obj);
s32 fn_1_95E4(M772_COL *col, M772_COL *other);
void fn_1_997C(M772_PLAYER *player);
void fn_1_14AC(s32 no, HuVecF *pos);
void fn_1_1230(s32 no);
s32 fn_1_A134(M772_PLAYER *player, HuVecF *out);
void fn_1_EA10(HuVecF *center, float radius, s32 num);
void fn_1_EF74(s32 no);
s32 fn_1_A214(M772_PLAYER *player);
float fn_1_56EC(float a, float b, float t);
void fn_1_1490(s32 no);
s32 fn_1_4B80(s32 seNo, HuVecF *pos);
void fn_1_B28(u32 bit, float x, float y, float z, float radius);
s32 fn_1_1324(s32 camNo, HuVecF *pos, float sx, float sy, float sz);
void fn_1_8C10(M772_PLAYER *player);
void fn_1_A290(M772_PLAYER *player, s32 mdlId);
void fn_1_89D0(M772_PLAYER *player);
void fn_1_9A0C(M772_PLAYER *player);
void fn_1_8FD0(M772_PLAYER *player);
/* d.c */
float fn_1_DA74(s32 no, HuVecF *pos, float angle, float range, float maxDist, HuVecF *out, s32 flag);

extern OMOBJ *lbl_1_bss_4D8;
extern OMOBJ *lbl_1_bss_4D4[4];
extern M772_PLAYER *lbl_1_bss_4AC[10];
extern s32 lbl_1_bss_4A8;
u32 lbl_1_data_110[10] = { 0xB00000, 0xB00001, 0xB00002, 0xB00003, 0xB00004, 0xB00015, 0xAA00A0, 0xAA00A1, 0xB00006, 0xB00007 };

M772_MOTTBL lbl_1_data_138[10] = {
    { 0, 0.2f, 0x40000001 },
    { 1, 0.2f, 0x40000001 },
    { 2, 0.2f, 0x40000001 },
    { 3, 0.2f, 0 },
    { 4, 0.2f, 0 },
    { 5, 0.2f, 0x40000001 },
    { 6, 0.2f, 0x40000001 },
    { 7, 0.2f, 0x40000001 },
    { 8, 0.2f, 0 },
    { 9, 0.2f, 0 },
};

HuVecF lbl_1_data_1B0[2] = { { 1100.0f, -200.0f, 160.0f }, { 1100.0f, -200.0f, -110.0f } };
float lbl_1_data_1C8[2] = { 270.0f, 270.0f };
HuVecF lbl_1_data_1D0[2] = { { -180.0f, 2680.0f, -370.0f }, { 180.0f, 2680.0f, -370.0f } };
float lbl_1_data_1E8[5] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };

M772_PLAYERPARAM lbl_1_data_1FC = {
    50.0f, 200.0f, 10.0f, 20.0f, -1.5f, 0, { { 1, 1.8f }, { 2, 1.2f } }, { 3, 4, 5, 6, 7, 8, 9 }, { 0x3F800000 }
};

M772_CHARPARAM lbl_1_data_244[8] = {
    { 1, { 0x3F666666 } },
    { 2, { 0x3F4CCCCD } },
    { 3, { 0x3F666666 } },
    { 4, { 0x3F666666 } },
    { 5, { 0x3F4CCCCD } },
    { 6, { 0x3F400000 } },
    { 10, { 0x3F666666 } },
    { -1, { 0 } },
};

M772_COMPARAM lbl_1_data_284[7] = {
    { 0.05f, 0.2f },
    { 0.4f, 0.5f },
    { 0.6f, 0.6f },
    { 0.9f, 0.8f },
    { 0.22f, 0.35f },
    { 0.0f, 0.0f },
    { 0.0f, 0.0f },
};

M772_PLAYERPARAM lbl_1_data_2BC = {
    50.0f, 200.0f, 10.0f, 20.0f, -1.5f, 0, { { 3, 1.8f }, { 4, 1.2f } }, { 5, 6, 7, 8, 9, 10, 11 }, { 0x3F666666 }
};

M772_OBJMOT lbl_1_data_304[13] = {
    { 0x960001, 0.2f, 0x40000001 },
    { -1, 0.0f, 0 },
    { -1, 0.0f, 0 },
    { 0x960002, 0.2f, 0x40000001 },
    { 0x960003, 0.2f, 0x40000001 },
    { 0x960004, 0.2f, 0 },
    { 0x960005, 0.2f, 0 },
    { 0x960008, 0.2f, 0x40000001 },
    { 0x960009, 0.2f, 0x40000001 },
    { 0x96000A, 0.2f, 0x40000001 },
    { 0x960006, 0.2f, 0 },
    { 0x960007, 0.2f, 0 },
    { -2, 0.0f, 0 },
};

void fn_1_72B8(OMOBJMAN *objman)
{
    OMOBJ *obj;
    s32 i;
    lbl_1_bss_4D8 = omAddObjEx(objman, 14, 0, 0, -1, fn_1_7428);
    fn_1_73D8(lbl_1_bss_4D8);
    omMakeGroupEx(objman, 0, 1);
    for (i = 0; i < 1; i++) {
        obj = lbl_1_bss_4D4[i] = omAddObjEx(objman, 10, 1, 10, 0, fn_1_7600);
        obj->work[0] = i;
        obj->work[1] = i;
        obj->work[2] = i;
        fn_1_153C(i, i, GwPlayerConf[i].charNo);
    }
}

void fn_1_73B4(void)
{
    CharModelKill(-1);
}

void fn_1_73D8(OMOBJ *obj)
{
    s32 i;
    for (i = 0; i < 2; i++) {
        lbl_1_bss_4AC[i] = NULL;
    }
    lbl_1_bss_4A8 = 0;
}

void fn_1_7428(OMOBJ *obj)
{
    M772_PLAYER *player;
    s32 i;
    if (!lbl_1_bss_4A8) {
        lbl_1_bss_4A8 = 1;
    }
    for (i = 0; i < 2; i++) {
        player = lbl_1_bss_4AC[i];
        if (player != NULL) {
            if (player->timer > 0) {
                player->timer--;
            }
            fn_1_997C(player);
        }
    }
}

void fn_1_74CC(M772_PLAYER *player)
{
    s32 i;
    s32 idx;
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_4AC[i] == NULL) {
            lbl_1_bss_4AC[i] = player;
            idx = player->idx;
            player->pos = lbl_1_data_1B0[idx];
            player->pos.y += player->col.u.actor.radius;
            player->col.u.actor.oldPos = player->pos;
            player->pos.y -= 200.0;
            player->vel.x = player->vel.z = 0.0f;
            player->vel.y = player->param.grav;
            player->rot.y = lbl_1_data_1C8[idx];
            fn_1_14AC(player->no, &player->pos);
            break;
        }
    }
}

static inline void M772PlayerAdd(M772_PLAYER *player)
{
    s32 i;
    s32 idx;
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_4AC[i] == NULL) {
            lbl_1_bss_4AC[i] = player;
            idx = player->idx;
            player->pos = lbl_1_data_1B0[idx];
            player->pos.y += player->col.u.actor.radius;
            player->col.u.actor.oldPos = player->pos;
            player->pos.y -= 200.0;
            player->vel.x = player->vel.z = 0.0f;
            player->vel.y = player->param.grav;
            player->rot.y = lbl_1_data_1C8[idx];
            fn_1_14AC(player->no, &player->pos);
            break;
        }
    }
}

void fn_1_7600(OMOBJ *obj)
{
    M772_PLAYER *player;
    M772_COL *col;
    M772_PLAYERWORK *work;
    M772_PLAYERPARAM *param;
    M772_CHARPARAM *entry;
    s32 i;
    u32 charNo;
    s32 playerNo;
    s32 mdlId;
    u32 no;
    u32 idx;
    s32 motId;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M772_PLAYERWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M772_PLAYERWORK));
    obj->stat |= 0x100;
    player = &work->player;
    playerNo = work->playerNo = obj->work[0];
    charNo = work->charNo = GwPlayerConf[playerNo].charNo;
    no = player->no = obj->work[1];
    idx = player->idx = obj->work[2];
    player->unkF8 = idx & 1;
    player->fc = 1;
    player->camBit = 0xFFFF;
    player->com = GwPlayerConf[playerNo].type;
    player->comDif = GwPlayerConf[playerNo].comDif & 3;
    player->comMode = 0;
    mdlId = CharModelCreate(charNo, 2);
    obj->mdlId[0] = mdlId;
    Hu3DModelCameraSet(mdlId, player->camBit);
    Hu3DModelLayerSet(mdlId, 3);
    Hu3DModelShadowSet(mdlId);
    CharEffectLayerSet(6);
    for (i = 0; i < 10; i++) {
        motId = CharMotionCreate(charNo, lbl_1_data_110[i]);
        obj->mtnId[i] = motId;
    }
    CharMotionDataClose(charNo);
    player->motNo = -1;
    fn_1_87B8(obj, 0);
    param = &player->param;
    *param = lbl_1_data_1FC;
    entry = lbl_1_data_244;
    param->height = CharModelHeightGet(charNo);
    for (; entry->charNo >= 0; entry++) {
        if (entry->charNo == charNo) {
            param->tail.raw = entry->tail.raw;
            break;
        }
    }
    col = &player->col;
    col->flags = 1;
    col->mask = 0x751;
    col->id = 0;
    col->no = playerNo;
    col->type = 0;
    col->user = obj;
    col->func = (void (*)(void *))fn_1_8620;
    col->u.actor.hook = (M772_COLHOOK)fn_1_95E4;
    col->u.actor.pos = &player->pos;
    col->u.actor.oldPos = *col->u.actor.pos;
    col->u.actor.radius = param->radius;
    col->u.actor.unk4C = 10.0f;
    col->u.actor.height = -col->u.actor.radius;
    col->u.actor.unk54 = param->height * param->tail.f;
    col->u.actor.weight = 1.0f;
    fn_1_11134(col);
    M772PlayerAdd(player);
    work->mode = 0;
    work->unk260 = 1;
    obj->objFunc = fn_1_79D4;
}

void fn_1_79D4(OMOBJ *obj)
{
    M772_PLAYERWORK *work;
    M772_PLAYER *player;
    M772_PLAYERPARAM *param;
    work = obj->data;
    player = &work->player;
    param = &player->param;
    fn_1_A25C(player);
    fn_1_86DC(player);
    player->motEnd = fn_1_8944(obj);
    switch (work->mode) {
        case 0:
            if (fn_1_7B20(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 1:
            if (fn_1_7D8C(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 2:
            if (fn_1_81E8(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 3:
            if (fn_1_83A8(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
    }
    fn_1_8750(obj);
    VECAdd(&player->pos, &player->vel, &player->pos);
    fn_1_84C0(obj);
}

s32 fn_1_7B20(M772_PLAYER *player)
{
    M772_PLAYERPARAM *param;
    s32 done;
    float dist;
    HuVecF pos;
    param = &player->param;
    done = 0;
    switch (player->mode) {
        case 0:
            player->mode++;
            player->time = 0;
            player->col.mask &= ~0x40;
            player->col.mask |= 0x80;
        case 1:
            dist = fn_1_DA74(player->no, &player->pos, 270.0f, 45.0f, 1500.0f, &pos, 0);
            if (dist > 1200.0) {
                break;
            }
            player->mode++;
            player->time = 0;
        case 2:
            player->stickAngle = 270.0f;
            player->stickMag = 1.0f;
            dist = fn_1_DA74(player->no, &player->pos, 270.0f, 45.0f, 1500.0f, &pos, 0);
            if (dist > 300.0) {
                break;
            }
            player->mode++;
            player->time = 0;
            player->btn |= 0x100;
            player->btnDown |= 0x100;
            break;
        case 3:
            player->stickAngle = 270.0f;
            player->stickMag = 0.7f;
            player->btn |= 0x100;
            if (player->unk1B0) {
                break;
            }
            player->mode++;
            player->time = 0;
            player->col.mask &= ~0x80;
            player->col.mask |= 0x40;
        case 4:
            player->mode++;
            player->time = 0;
            fn_1_1230(1);
        case 5:
            if (MgSeqModeGet() != 5) {
                break;
            }
            player->mode++;
            player->time = 0;
        default:
            done = 1;
            break;
    }
    fn_1_8FD0(player);
    fn_1_8C10(player);
    return done;
}

s32 fn_1_7D8C(M772_PLAYER *player)
{
    s32 padNo;
    s32 done;
    M772_PLAYERWORK *work;
    M772_PLAYERPARAM *param;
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
                break;
            }
            if (player->com) {
                fn_1_9A0C(player);
            }
            else if (player->fc) {
                work = (M772_PLAYERWORK *)player;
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
    fn_1_89D0(player);
    fn_1_8FD0(player);
    fn_1_8C10(player);
    return done;
}

s32 fn_1_81E8(M772_PLAYER *player)
{
    M772_PLAYERPARAM *param;
    s32 done;
    s32 idx;
    M772_PLAYERWORK *work;
    param = &player->param;
    done = 0;
    switch (player->mode) {
        case 0:
            player->mode++;
            player->time = 0;
            player->timer = 6000;
        case 1:
            fn_1_89D0(player);
            fn_1_8FD0(player);
            fn_1_8C10(player);
            if (!fn_1_1218(3)) {
                break;
            }
            player->mode++;
            player->time = 0;
            idx = player->idx;
            player->pos = lbl_1_data_1D0[idx];
            player->pos.y += player->col.u.actor.radius;
            player->vel.x = player->vel.y = player->vel.z = 0.0f;
            player->rot.y = lbl_1_data_1E8[idx];
            player->rot.x = player->rot.z = 0.0f;
            player->unk1D8 = 0;
            player->unk1D4 = 0;
            player->col.flags = 0;
            fn_1_86F8(player, param->motIdle, 1.0f);
            if (player->fc) {
                work = (M772_PLAYERWORK *)player;
            }
        case 2:
            player->unk1D8 = 0;
            player->unk1D4 = 0;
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

s32 fn_1_83A8(M772_PLAYER *player)
{
    M772_PLAYERPARAM *param;
    M772_PLAYERWORK *work;
    s32 done;
    param = &player->param;
    done = 0;
    switch (player->mode) {
        case 0:
            if (fn_1_1524(player->no) >= 0) {
                fn_1_86F8(player, param->mot[5], 1.0f);
            }
            else {
                fn_1_86F8(player, param->mot[6], 1.0f);
            }
            if (player->fc) {
                work = (M772_PLAYERWORK *)player;
                work->unk260 = 0;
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

void fn_1_84C0(OMOBJ *obj)
{
    M772_PLAYERWORK *work;
    M772_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    work->unk25C++;
    if (player->motAttr & 0x40000001) {
        if (CharMotionShiftIDGet(work->charNo) < 0) {
            CharModelAttrSet(work->charNo, 0x40000001);
            player->motAttr &= ~0x40000001;
        }
    }
    if (player->motWait && fn_1_8944(obj)) {
        player->motWait = 0;
    }
    CharModelVoicePanSet(work->charNo, fn_1_41FC(&player->pos));
}

void fn_1_85AC(OMOBJ *obj, s32 seNo)
{
    M772_PLAYERWORK *work;
    M772_PLAYER *player;
    s32 id;
    work = obj->data;
    player = &work->player;
    id = CharFXPlayPan(work->charNo, seNo, fn_1_41FC(&player->pos));
    fn_1_5334(seNo, id, &player->pos, 1, 0);
}

void fn_1_8620(OMOBJ *obj)
{
    M772_PLAYERWORK *work;
    M772_PLAYER *player;
    s32 mdlId;
    HuVecF pos;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    fn_1_A290(player, mdlId);
    pos = player->pos;
    fn_1_14AC(player->no, &pos);
    pos.y += 0.85 * player->param.height;
    player->headPos = pos;
}

void fn_1_86DC(M772_PLAYER *player)
{
    player->motReq = -1;
    player->motSpeed = 1.0f;
}

void fn_1_86F8(M772_PLAYER *player, s32 motNo, float speed)
{
    player->motReq = motNo;
    player->motSpeed = speed;
}

void fn_1_8704(M772_PLAYER *player, s32 motNo, float speed)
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

void fn_1_8750(OMOBJ *obj)
{
    M772_PLAYERWORK *work;
    M772_PLAYER *player;
    work = obj->data;
    player = &work->player;
    if (player->motReq != -1) {
        fn_1_87B8(obj, player->motReq);
        Hu3DMotionSpeedSet(obj->mdlId[0], player->motSpeed);
    }
}

void fn_1_87B8(OMOBJ *obj, s32 motNo)
{
    M772_PLAYERWORK *work;
    M772_PLAYER *player;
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
    else if (player->motNo != motNo && motNo < 10) {
        if (player->motNo < 0 || fn_1_1218(4)) {
            shift = 0.0f;
        }
        else {
            shift = 60.0f * lbl_1_data_138[motNo].shift;
        }
        player->motNo = motNo;
        player->motTime = 0;
        motId = obj->mtnId[lbl_1_data_138[motNo].motNo];
        if (motId == -1) {
            player->motNo = -1;
        }
        attr = lbl_1_data_138[motNo].attr;
        player->motAttr = attr;
        attr &= ~0x40000001;
        CharMotionShiftSet(work->charNo, motId, 0.0f, shift, attr);
        CharMotionSpeedSet(work->charNo, 1.0f);
        if (attr & 0x40000004) {
            Hu3DMotionTimeSet(mdlId, Hu3DMotionMotionMaxTimeGet(motId));
        }
    }
}

s32 fn_1_8944(OMOBJ *obj)
{
    M772_PLAYERWORK *work;
    M772_PLAYER *player;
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

static inline void M772PlayerMotSet(M772_PLAYER *player, s32 motNo, float speed)
{
    player->motReq = motNo;
    player->motSpeed = speed;
}

void fn_1_89D0(M772_PLAYER *player)
{
    M772_PLAYERPARAM *param;
    float mag;
    float t;
    param = &player->param;
    mag = player->stickMag;
    if (player->unk1E4) {
        if (mag >= 0.1 && !player->timer) {
            t = 0.4 * (mag * param->unk8);
            player->vel.y = t * -cos(M_PI * player->stickAngle / 180.0);
            player->vel.x = player->vel.z = 0.0f;
            t = (player->vel.y >= 0.0) ? 1.0 : -1.0;
            M772PlayerMotSet(player, param->mot[4], t);
        }
        else {
            M772PlayerMotSet(player, param->mot[3], 1.0f);
            player->vel.x = player->vel.y = player->vel.z = 0.0f;
        }
        player->pos.x += 0.2 * (player->unk1EC.x - player->pos.x);
        t = player->unk1EC.y - (param->height - player->col.u.actor.radius);
        if (player->pos.y > t) {
            player->pos.y = t;
        }
        t = (player->pos.x < 0.0) ? 150.0 : 210.0;
        player->rot.y = fn_1_56EC(player->rot.y, t, 0.2f);
    }
}

void fn_1_8C10(M772_PLAYER *player)
{
    M772_PLAYERPARAM *param;
    float mag;
    float speed;
    float walkSpeed;
    float runSpeed;
    s32 motIdle;
    s32 motWalk;
    s32 motRun;
    s32 wait;
    s32 run;
    s32 seNo;
    param = &player->param;
    mag = player->stickMag;
    if (player->unk1D8 > 0) {
        player->vel.x *= 0.8;
        player->vel.z = 0.0f;
        if (!player->unk1B0) {
            player->motWait = 0;
            M772PlayerMotSet(player, param->mot[2], 1.0f);
            if (!player->fc && !player->unk1BC) {
                fn_1_4B80(0x36F, &player->pos);
                fn_1_EF74(player->no);
                player->unk1BC = 1;
            }
        }
        return;
    }
    if (!player->unk1E4) {
        if (player->unk1B0) {
            if (mag > 0.05f && !player->unk1AC) {
                player->rot.y = fn_1_56EC(player->rot.y, player->stickAngle, 0.5f);
            }
            return;
        }
        else {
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
            if (player->motNo == param->mot[1]) {
                wait = 0;
            }
            if (mag >= 0.1 && !player->timer) {
                player->motWait = 0;
                speed = mag * param->unk8;
                player->vel.x = speed * sin(M_PI * player->stickAngle / 180.0);
                if (!player->unk1AC) {
                    player->rot.y = fn_1_56EC(player->rot.y, player->stickAngle, 0.5f);
                }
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
                    player->unk1DC += VECMag(&player->vel);
                    speed = 180.0f;
                    if (player->unk1DC > speed) {
                        player->unk1DC -= speed;
                        if (player->unk1DC > speed) {
                            player->unk1DC = speed;
                        }
                        seNo = !run ? 0x32B : 0x32C;
                        fn_1_4B80(seNo, &player->pos);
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
            if (fn_1_A214(player)) {
                player->vel.x *= 0.3;
                player->vel.y += 2.5 * param->grav;
            }
        }
    }
}

static inline double M772Absd(float x)
{
    return fabs(x);
}

void fn_1_8FD0(M772_PLAYER *player)
{
    M772_PLAYERPARAM *param;
    void *ground;
    s32 jump;
    s32 hurt;
    float speed;
    float angle;
    float mag;
    float vx;
    float vz;
    HuVecF pos;
    param = &player->param;
    ground = player->col.u.actor.ground;
    jump = 0;
    hurt = 0;
    if (player->timer > 0) {
        hurt = 1;
    }
    speed = 0.7 * (player->stickMag * param->unk8);
    angle = player->stickAngle;
    if (!player->unk1B0) {
        if (!hurt) {
            if (!player->unk1C8 && !player->unk1C4 && !fn_1_A214(player) && !player->unk1D8 && (player->btnDown & 0x100)) {
                jump = 1;
            }
            if (player->unk1D8 > 0 && player->vel.y > 0.2 * param->unkC) {
                jump = 1;
            }
            if (jump) {
                if (!player->unk1D8) {
                    if (speed < 0.2) {
                        angle = player->rot.y;
                    }
                    player->vel.x = speed * sin(M_PI * angle / 180.0);
                    player->vel.y = param->unkC;
                    M772PlayerMotSet(player, param->mot[0], 1.0f);
                    if (!player->fc) {
                        fn_1_4B80(0x36C, &player->pos);
                    }
                }
                player->unk1B0 = 1;
                if (player->unk1E4) {
                    player->unk1E4 = 0;
                    player->unk1E8 = 45;
                }
            }
        }
        if (!player->unk1B0 && !player->unk1E4) {
            player->vel.y = -M772Absd(player->vel.x);
            if (player->pos.y <= -750.0 + player->col.u.actor.radius) {
                player->pos.y = -750.0 + player->col.u.actor.radius;
            }
            else if (MgSeqModeGet() != 2 && ground == NULL) {
                player->vel.y = 5.0 * param->grav;
                player->unk1B0 = 1;
                M772PlayerMotSet(player, param->mot[0], 1.0f);
            }
        }
    }
    else {
        if (player->unk1D8 > 0) {
            player->unk1D8++;
            hurt = 1;
        }
        if (hurt) {
            if (player->pos.y > -750.0 + player->col.u.actor.radius) {
                player->vel.y += param->grav;
                player->vel.x *= 0.98;
                player->vel.z *= 0.98;
            }
        }
        else {
            if (speed < 0.2) {
                angle = player->rot.y;
            }
            vx = speed * sin(M_PI * angle / 180.0);
            vz = speed * cos(M_PI * angle / 180.0);
            mag = player->stickMag;
            player->vel.x += mag * (vx - player->vel.x);
            player->vel.x *= 0.98;
            if (player->pos.y > -750.0) {
                if (player->vel.y >= 0.0) {
                    if (player->btn & 0x100) {
                        player->vel.y += 0.55 * param->grav;
                    }
                    else {
                        player->vel.y += 3.0 * param->grav;
                    }
                }
                else {
                    player->vel.y += param->grav;
                }
            }
        }
        if (player->vel.y < 0.0f) {
            if (player->pos.y <= -750.0 + player->col.u.actor.radius || ground != NULL) {
                if (player->pos.y < -750.0 + player->col.u.actor.radius) {
                    player->pos.y = -750.0 + player->col.u.actor.radius;
                }
                if (!player->unk1D8) {
                    player->vel.x = 0.0f;
                }
                player->vel.y = param->grav;
                player->vel.z = 0.0f;
                player->unk1B0 = 0;
                M772PlayerMotSet(player, param->mot[1], 1.0f);
                player->motWait = 1;
                if (!player->fc) {
                    pos = player->pos;
                    pos.y += 5.0 + player->col.u.actor.height;
                    fn_1_EA10(&pos, 75.0f, 20);
                }
            }
        }
    }
}

s32 fn_1_95E4(M772_COL *col, M772_COL *other)
{
    M772_PLAYERWORK *work;
    OMOBJ *obj;
    s32 flag;
    M772_PLAYERWORK *work2;
    M772_COL *line;
    M772_PLAYER *player;
    float x;
    float top;
    float y;
    HuVecF dir;
    obj = col->user;
    work = obj->data;
    player = &work->player;
    if (other->id == 2) {
        x = other->u.poly.seg->pos.x;
        top = other->u.poly.seg->pos.y;
        y = 5.0 + (player->pos.y - col->u.actor.radius);
        player->unk1C8 = 1;
        if (y >= top) {
            if (player->vel.x < 0.0) {
                player->vel.x = 0.0f;
            }
            player->vel.y = player->param.grav;
            if (player->pos.x < x) {
                player->pos.x += 3.0;
            }
            if (!player->unk1C4 && player->pos.x >= x) {
                player->unk1C4 = 1;
                fn_1_1490(player->no);
            }
        }
        else {
            if (player->vel.x > 0.0) {
                player->vel.x = 0.0f;
            }
            player->pos.x -= 2.0;
        }
    }
    if (other->id == 3) {
        player->unk1C0 = 1;
    }
    if (other->mask & 0x600) {
        if (!player->unk1D8) {
            flag = 0;
            if (other->type == 0) {
                dir.x = player->pos.x - other->u.actor.pos->x;
                dir.y = 50.0 + (player->pos.y - other->u.actor.pos->y);
                dir.z = 0.0f;
                if (0.0 != dir.x || 0.0 != dir.y) {
                    VECNormalize(&dir, &dir);
                    if (player->unk1B0 && dir.y > 0.5) {
                        flag = 1;
                    }
                    VECScale(&dir, &dir, 25.0f);
                    fn_1_5BC0(&player->vel, &dir, 0.75f, &player->vel);
                }
            }
            if (!flag) {
                col->u.actor.unk60 = 1;
                if (!player->unk1D4) {
                    player->unk1D8 = 60;
                    player->unk1BC = 0;
                    player->unk1E4 = 0;
                }
                if (player->fc) {
                    work2 = (M772_PLAYERWORK *)player;
                    omVibrate(work2->playerNo, 20, 4, 4);
                }
            }
        }
        else {
            col->u.actor.unk60 = 1;
        }
        fn_1_4B80(0x745, &player->pos);
    }
    if (!player->unk1E8 && !player->unk1D8 && other->type == 12) {
        line = other;
        player->unk1E4 = 1;
        player->unk1EC = line->u.line.pt[0];
        player->unk1F8 = line->u.line.pt[1];
        player->unk1B0 = 0;
    }
    return 1;
}

void fn_1_997C(M772_PLAYER *player)
{
    if (player->unk1D4 > 0 && --player->unk1D4 == 0) {
        player->col.mask |= 0x600;
    }
    if (player->unk1D8 > 0 && --player->unk1D8 == 0) {
        player->unk1D4 = 60;
    }
    if (player->unk1E8 > 0) {
        player->unk1E8--;
    }
    player->unk1E4 = 0;
    player->unk1C8 = 0;
    player->unk1C0 = 0;
    player->col.u.actor.unk60 = 0;
}

static inline float M772Absf(float x)
{
    return fabs(x);
}

void fn_1_9A0C(M772_PLAYER *player)
{
    M772_COMPARAM *com;
    float dx;
    float dir;
    float dist;
    HuVecF pos;
    com = &lbl_1_data_284[player->comDif];
    dir = (sin(M_PI * player->rot.y / 180.0) < 0.0) ? 270.0 : 90.0;
    dist = fn_1_DA74(player->no, &player->pos, dir, 45.0f, 1200.0f, &pos, 0);
    switch (player->comMode) {
        case 0:
            player->comMode++;
            player->comAngle = player->comCurAngle = 270.0f;
            player->comMag = player->comCurMag = 0.0f;
        case 1:
            player->comMode++;
            dx = 150.0f;
            player->comJumpDist = 200.0 * com->unk0 + dx * M772_RANDF();
            dx = 100.0f;
            player->comNearX = 150.0 * com->unk0 + dx * M772_RANDF();
            dx = 150.0 * com->unk0;
            player->comClimbY = 400.0 - dx * M772_RANDF();
            dx = 150.0f;
            player->comEdgeDist = 300.0 * com->unk0 + dx * M772_RANDF();
        case 2:
            if (player->unk1E4) {
                player->comMode = 4;
                break;
            }
            if (player->unk1B0) {
                player->btn |= 0x100;
                player->comMode = 3;
                break;
            }
            if (!player->unk1C0) {
                player->btnDown |= 0x100;
                player->btn |= 0x100;
            }
            if (dist < player->comJumpDist) {
                player->btnDown |= 0x100;
                player->btn |= 0x100;
            }
            fn_1_A134(player, &player->comTarget);
            dx = player->comTarget.x - player->pos.x;
            player->comAngle = (dx < 0.0) ? 270.0 : 90.0;
            player->comMag = 1.0f;
            if (player->pos.x > 0.0 && player->pos.y > 1900.0) {
                player->comNearX = 300.0f;
            }
            if (M772Absf(dx) < player->comNearX) {
                player->btnDown |= 0x100;
                player->btn |= 0x100;
            }
            break;
        case 3:
            if (!player->unk1B0) {
                player->comMode = 1;
                break;
            }
            dx = player->comTarget.x - player->pos.x;
            player->comMag = M772Absf(dx) / 150.0;
            if (player->comMag < 0.5) {
                player->comMag = 0.5f;
            }
            if (player->comMag > 1.0) {
                player->comMag = 1.0f;
            }
            player->btn |= 0x100;
            break;
        case 4:
            if (!player->unk1E4) {
                player->btn |= 0x100;
                player->comMode = 1;
                break;
            }
            dx = player->unk1F8.y + player->comClimbY;
            if (player->pos.y < dx) {
                player->comAngle = 180.0f;
                player->comMag = 1.0f;
                break;
            }
            if (player->pos.x < 0.0) {
                player->comAngle = 90.0f;
                dir = 100.0f;
            }
            else {
                player->comAngle = 270.0f;
                dir = 260.0f;
            }
            dist = fn_1_DA74(player->no, &player->pos, dir, 30.0f, 800.0f, &pos, 0);
            if (dist > player->comEdgeDist) {
                player->comMag = 1.0f;
                player->btnDown |= 0x100;
                player->btn |= 0x100;
                fn_1_A134(player, &player->comTarget);
            }
            else {
                player->comMag = 0.0f;
            }
            break;
    }
    player->comCurAngle = fn_1_56EC(player->comCurAngle, player->comAngle, 0.4 * com->unk4);
    player->comCurMag += com->unk4 * (0.4 * (player->comMag - player->comCurMag));
    player->stickAngle = player->comCurAngle;
    player->stickMag = player->comCurMag;
}

static const HuVecF lbl_1_rodata_374[4] = {
    { -580.0f, 300.0f, 0.0f },
    { 580.0f, 1100.0f, 0.0f },
    { -580.0f, 1893.0f, 0.0f },
    { 450.0f, 2500.0f, 0.0f },
};

s32 fn_1_A134(M772_PLAYER *player, HuVecF *out)
{
    M772_COL *col;
    s32 i;
    const HuVecF *point;
    point = lbl_1_rodata_374;
    for (i = 0; i < 3; i++, point++) {
        if (player->pos.y < point->y) {
            break;
        }
    }
    *out = *point;
    if (i == 3) {
        col = fn_1_112F8(2, 0);
        if (col != NULL) {
            out->x = 100.0 + col->u.poly.seg->pos.x;
            out->y = 100.0 + col->u.poly.seg->pos.y;
        }
    }
}

s32 fn_1_A214(M772_PLAYER *player)
{
    if (player->pos.y < 2200.0) {
        return 0;
    }
    if (player->pos.x < 0.0) {
        return 0;
    }
    return 1;
}

void fn_1_A25C(M772_PLAYER *player)
{
    player->btnDown = 0;
    player->btn = 0;
    player->stickAngle = 0.0f;
    player->stickMag = 0.0f;
}

void fn_1_A290(M772_PLAYER *player, s32 mdlId)
{
    float y;
    player->rot.y = fmodf(player->rot.y, 360);
    if (player->rot.y < 0.0) {
        player->rot.y += 360.0;
    }
    y = player->pos.y - player->col.u.actor.radius;
    Hu3DModelPosSet(mdlId, player->pos.x, y, player->pos.z);
    Hu3DModelRotSetV(mdlId, &player->rot);
    fn_1_B28(player->camBit, player->pos.x, player->pos.y, player->pos.z, 300.0f);
    if (fn_1_1324(player->camBit, &player->pos, 300.0f, 300.0f, 200.0f)) {
        Hu3DModelShadowDispOn(mdlId);
    }
    else {
        Hu3DModelShadowDispOff(mdlId);
    }
    if (!(player->unk1D4 & 1)) {
        Hu3DModelAttrReset(mdlId, 1);
    }
    else {
        Hu3DModelAttrSet(mdlId, 1);
    }
    player->motTime++;
}

M772_PLAYER *fn_1_A42C(u32 no)
{
    M772_PLAYER *player;
    s32 i;
    for (i = 0; i < 2; i++) {
        player = lbl_1_bss_4AC[i];
        if (player != NULL && player->no == no) {
            return player;
        }
    }
    return NULL;
}

static inline M772_PLAYER *M772PlayerFind(u32 no)
{
    M772_PLAYER *player;
    s32 i;
    for (i = 0; i < 2; i++) {
        player = lbl_1_bss_4AC[i];
        if (player != NULL && player->no == no) {
            return player;
        }
    }
    return NULL;
}

s32 fn_1_A494(u32 no)
{
    M772_PLAYER *player = M772PlayerFind(no);
    return player->unk1C4;
}

s32 fn_1_A514(u32 no)
{
    M772_PLAYER *player = M772PlayerFind(no);
    return player->unk1E4;
}

s32 fn_1_A594(u32 no)
{
    M772_PLAYER *player = M772PlayerFind(no);
    s32 ret = 0;
    if (player != NULL && player->unk1D8) {
        ret = 1;
    }
    return ret;
}

void fn_1_A634(u32 no, HuVecF *out)
{
    M772_PLAYER *player = M772PlayerFind(no);
    if (player != NULL) {
        *out = player->headPos;
    }
}
