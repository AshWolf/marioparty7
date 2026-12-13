#include "REL/nomath.h"
#include "REL/m770Dll.h"
#include "game/audio.h"
#include "game/hsfex.h"
#include "game/charman.h"
#include "game/gamework.h"
#include "game/mg/seqman.h"
#include "game/pad.h"
#include "humath.h"

typedef struct M770MotTbl_s {
    u16 motNo;
    float shift;
    u32 attr;
} M770_MOTTBL;

typedef struct M770ComTbl_s {
    float chance[4][2];
    s32 unk20[4];
    M770_PLAYERPARAM param;
} M770_COMTBL;

/* b.c */
s32 fn_1_3D20(HuVecF *pos);
s32 fn_1_3F40(HuVecF *pos);
void fn_1_4E58(s32 seNo, s32 seId, HuVecF *pos, s32 panOn, s32 volOn);
s32 fn_1_573C(HuVecF *start, HuVecF *end, float grav, float vy, HuVecF *vel);
s32 fn_1_4918(s32 seNo, HuVecF *pos, s32 panOn, s32 volOn);
float fn_1_5210(float a, float b, float t);
float fn_1_532C(float a, float b);

/* d.c */
float fn_1_D2A0(HuVecF *pos, HuVecF *rot);
float fn_1_D450(void);
s32 fn_1_D460(HuVecF *pos, s32 n);
s32 fn_1_D648(void);

/* main.c */
s32 fn_1_F54(s32 no);
s32 fn_1_FA4(s32 no);
s32 fn_1_FD8(s32 no);
s32 fn_1_FB0(s32 no);
void fn_1_FF0(u32 no, s32 a, s32 b);
void fn_1_1020(u32 no);
s32 fn_1_1040(void);

void fn_1_6EFC(OMOBJ *obj);
void fn_1_6F4C(OMOBJ *obj);
void fn_1_6FF8(M770_PLAYER *player);
void fn_1_6FFC(M770_PLAYER *player);
void fn_1_7100(OMOBJ *obj);
void fn_1_74D8(OMOBJ *obj);
s32 fn_1_7624(M770_PLAYER *player);
s32 fn_1_76C0(M770_PLAYER *player);
s32 fn_1_7AE0(M770_PLAYER *player);
s32 fn_1_7C74(M770_PLAYER *player);
void fn_1_7D8C(OMOBJ *obj);
void fn_1_7E9C(OMOBJ *obj, s32 seNo);
void fn_1_7F10(OMOBJ *obj);
void fn_1_7F6C(M770_PLAYER *player);
void fn_1_7F88(M770_PLAYER *player, s32 motNo, float speed);
void fn_1_7F94(M770_PLAYER *player, s32 motNo, float speed);
void fn_1_7FE0(OMOBJ *obj);
void fn_1_8048(OMOBJ *obj, s32 motNo);
s32 fn_1_81D4(OMOBJ *obj);
void fn_1_8260(M770_PLAYER *player);
s32 fn_1_8F5C(M770_PLAYER *player, HuVecF *target, HuVecF *vel);
s32 fn_1_90B4(M770_COL *col, M770_COL *other);
void fn_1_9110(M770_PLAYER *player);
void fn_1_912C(M770_PLAYER *player);
void fn_1_96BC(M770_PLAYER *player);
void fn_1_96F0(M770_PLAYER *player, s32 mdlId);

/* d.c */
void fn_1_A0DC(OMOBJ *obj);
void fn_1_A114(OMOBJ *obj);
void fn_1_A954(OMOBJ *obj);
void fn_1_B74C(OMOBJ *obj);

extern OMOBJ *lbl_1_bss_37C;
extern OMOBJ *lbl_1_bss_36C[4];
extern M770_PLAYER *lbl_1_bss_31C[20];
extern s32 lbl_1_bss_318;

u32 lbl_1_data_110[9] = { 0xB00000, 0xB00001, 0xB00002, 0xB00003, 0xB00004, 0xAA004B, 0xB00015, 0xB0001F, 0xAA0031 };
M770_MOTTBL lbl_1_data_134[9] = {
    { 0, 0.2f, 0x40000001 },
    { 1, 0.2f, 0x40000001 },
    { 2, 0.2f, 0x40000001 },
    { 3, 0.2f, 0 },
    { 4, 0.2f, 0 },
    { 5, 0.2f, 0 },
    { 6, 0.2f, 0x40000001 },
    { 7, 0.2f, 0 },
    { 8, 0.2f, 0 },
};
HuVecF lbl_1_data_1A0[4] = { { -425.0f, 175.0f, -425.0f }, { 425.0f, 175.0f, -425.0f }, { -425.0f, 175.0f, 425.0f }, { 425.0f, 175.0f, 425.0f } };
float lbl_1_data_1D0[4] = { 45.0f, 315.0f, 135.0f, 225.0f };
float lbl_1_data_1E0[4] = { 225.0f, 135.0f, 315.0f, 45.0f };
HuVecF lbl_1_data_1F0[4] = { { -155.0f, 78.0f, -155.0f }, { 155.0f, 78.0f, -155.0f }, { -155.0f, 78.0f, 155.0f }, { 155.0f, 78.0f, 155.0f } };
float lbl_1_data_220[7] = { 0.0f };
M770_PLAYERPARAM lbl_1_data_23C = { 50.0f, 200.0f, 10.0f, 20.0f, -1.5f, 0, 1, 1.8f, 2, 1.2f, { 3, 4, 5, 6, 7, 8 }, { 0.0f, 0.0f, 0.0f, 0.0f } };
M770_CHARPARAM lbl_1_data_28C[4] = {
    { 6, { 0.0f, 40.0f, 30.0f, 30.0f } },
    { 2, { 0.0f, 0.0f, 10.0f, 0.0f } },
    { 5, { 0.0f, 0.0f, 10.0f, 0.0f } },
    { -1, { 0.0f, 0.0f, 0.0f, 0.0f } },
};
M770_COMTBL lbl_1_data_2DC = {
    { { 0.1f, 0.1f }, { 0.3f, 0.3f }, { 0.6f, 0.6f }, { 0.95f, 0.95f } },
    { 0, 0, 0, 0 },
    { 60.0f, 200.0f, 11.666667f, 23.333334f, -1.3333334f, 0, 3, 1.8f, 4, 1.2f, { 5, 6, 0, 0, 8, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f } },
};
M770_MOTDATA lbl_1_data_35C[10] = {
    { 0x940001, 0.2f, 0x40000001 },
    { 0x940006, 0.2f, 0 },
    { 0x940007, 0.2f, 0 },
    { 0x940002, 0.2f, 0x40000001 },
    { 0x940003, 0.2f, 0x40000001 },
    { 0x940004, 0.2f, 0 },
    { 0x940005, 0.2f, 0 },
    { 0x940008, 0.2f, 0 },
    { 0x940009, 0.2f, 0 },
    { -2, 0.0f, 0 },
};
/* This table is used by d.c, but it sits in c.c's .data: d.c's .data has to start on an
   8-byte boundary (0x508). */
M770_OBJDATA lbl_1_data_3D4[7] = {
    { 1, 0, 2, 0, 4, 0, 0, -1, NULL, NULL, 0.0f, fn_1_A954 },
    { 1, 0, 0, 0, 1, 0x40000001, 2, 0x940011, NULL, NULL, 0.0f, fn_1_A0DC },
    { 1, 0, 0, 1, 1, 0, 0, 0x940012, NULL, NULL, 0.0f, fn_1_A0DC },
    { 1, 0, 0, 2, 6, 0x40000001, 0, 0x940013, NULL, NULL, 0.0f, fn_1_A0DC },
    { 1, 0, 0, 3, 2, 0x40000001, 2, 0x940014, NULL, NULL, 0.0f, fn_1_A114 },
    { 1, 0, 4, 0, 4, 0, 1, 0x940000, lbl_1_data_35C, NULL, 0.0f, fn_1_B74C },
    { -1 },
};

void fn_1_6DDC(OMOBJMAN *objman)
{
    OMOBJ *obj;
    s32 i;
    lbl_1_bss_37C = omAddObjEx(objman, 14, 0, 0, -1, fn_1_6F4C);
    fn_1_6EFC(lbl_1_bss_37C);
    omMakeGroupEx(objman, 0, 4);
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_36C[i] = omAddObjEx(objman, 10, 1, 9, 0, fn_1_7100);
        obj->work[0] = i;
        obj->work[1] = i;
        obj->work[2] = i;
        fn_1_FF0(i, i, GwPlayerConf[i].charNo);
    }
}

void fn_1_6ED8(void)
{
    CharModelKill(-1);
}

void fn_1_6EFC(OMOBJ *obj)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_31C[i] = NULL;
    }
    lbl_1_bss_318 = 0;
}

void fn_1_6F4C(OMOBJ *obj)
{
    M770_PLAYER *player;
    s32 i;
    if (!lbl_1_bss_318) {
        lbl_1_bss_318 = 1;
    }
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_31C[i];
        if (player != NULL) {
            fn_1_6FF8(player);
            if (player->timer > 0) {
                player->timer--;
            }
            fn_1_9110(player);
        }
    }
}

void fn_1_6FF8(M770_PLAYER *player)
{
}

static inline void M770PlayerAdd(M770_PLAYER *player)
{
    s32 i;
    s32 idx;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_31C[i] == NULL) {
            lbl_1_bss_31C[i] = player;
            idx = player->idx;
            player->pos = lbl_1_data_1A0[idx];
            player->pos.y += player->col.u.actor.radius;
            player->col.u.actor.oldPos = player->pos;
            player->vel.x = player->vel.y = player->vel.z = 0.0f;
            player->rot.y = lbl_1_data_1D0[idx];
            player->unk1C4 = lbl_1_data_1E0[idx];
            break;
        }
    }
}

void fn_1_6FFC(M770_PLAYER *player)
{
    s32 i;
    s32 idx;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_31C[i] == NULL) {
            lbl_1_bss_31C[i] = player;
            idx = player->idx;
            player->pos = lbl_1_data_1A0[idx];
            player->pos.y += player->col.u.actor.radius;
            player->col.u.actor.oldPos = player->pos;
            player->vel.x = player->vel.y = player->vel.z = 0.0f;
            player->rot.y = lbl_1_data_1D0[idx];
            player->unk1C4 = lbl_1_data_1E0[idx];
            break;
        }
    }
}

void fn_1_7100(OMOBJ *obj)
{
    M770_PLAYER *player;
    M770_COL *col;
    M770_PLAYERWORK *work;
    M770_PLAYERPARAM *param;
    M770_CHARPARAM *entry;
    s32 i;
    u32 charNo;
    s32 playerNo;
    s32 mdlId;
    u32 no;
    u32 idx;
    s32 motId;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M770_PLAYERWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M770_PLAYERWORK));
    obj->stat |= 0x100;
    player = &work->player;
    playerNo = work->playerNo = obj->work[0];
    charNo = work->charNo = GwPlayerConf[playerNo].charNo;
    no = player->no = obj->work[1];
    idx = player->idx = obj->work[2];
    player->unkF4 = idx & 1;
    player->fc = 1;
    player->camBit = fn_1_FA4(no);
    player->com = GwPlayerConf[playerNo].type;
    player->comDif = GwPlayerConf[playerNo].comDif & 3;
    player->comMode = 0;
    mdlId = CharModelCreate(charNo, 2);
    obj->mdlId[0] = mdlId;
    Hu3DModelCameraSet(mdlId, player->camBit);
    Hu3DModelLayerSet(mdlId, 3);
    Hu3DModelShadowSet(mdlId);
    CharEffectLayerSet(5);
    for (i = 0; i < 9; i++) {
        motId = CharMotionCreate(charNo, lbl_1_data_110[i]);
        obj->mtnId[i] = motId;
    }
    CharMotionDataClose(charNo);
    player->motNo = -1;
    fn_1_8048(obj, 0);
    param = &player->param;
    *param = lbl_1_data_23C;
    entry = lbl_1_data_28C;
    param->height = CharModelHeightGet(charNo);
    for (; entry->charNo >= 0; entry++) {
        if (entry->charNo == charNo) {
            param->tail = entry->tail;
            break;
        }
    }
    col = &player->col;
    col->flags = 1;
    col->mask = fn_1_FB0(no);
    col->id = 0;
    col->no = playerNo;
    col->type = 0;
    col->user = obj;
    col->func = (void (*)(void *))fn_1_7F10;
    col->u.actor.hook = (M770_COLHOOK)fn_1_90B4;
    col->u.actor.pos = &player->pos;
    col->u.actor.vel = &player->vel;
    col->u.actor.oldPos = *col->u.actor.pos;
    col->u.actor.radius = 50.0f;
    col->u.actor.unk4C = 0.0f;
    col->u.actor.height = param->height;
    col->u.actor.weight = 0.0f;
    col->u.actor.unk5C = no;
    fn_1_FC10(col);
    M770PlayerAdd(player);
    work->mode = 0;
    work->unk258 = 1;
    obj->objFunc = fn_1_74D8;
}

void fn_1_74D8(OMOBJ *obj)
{
    M770_PLAYERWORK *work;
    M770_PLAYER *player;
    M770_PLAYERPARAM *param;
    work = obj->data;
    player = &work->player;
    param = &player->param;
    fn_1_96BC(player);
    fn_1_7F6C(player);
    player->motEnd = fn_1_81D4(obj);
    switch (work->mode) {
        case 0:
            if (fn_1_7624(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 1:
            if (fn_1_76C0(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 2:
            if (fn_1_7AE0(player)) {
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
    fn_1_7FE0(obj);
    VECAdd(&player->pos, &player->vel, &player->pos);
    fn_1_7D8C(obj);
}

s32 fn_1_7624(M770_PLAYER *player)
{
    M770_PLAYERPARAM *param;
    s32 done;
    param = &player->param;
    done = 0;
    switch (player->mode) {
        case 0:
            player->mode++;
            player->time = 0;
        case 1:
            if (MgSeqModeGet() != 5) {
                break;
            }
            player->mode++;
            player->time = 0;
        default:
            done = 1;
            break;
    }
    fn_1_8260(player);
    return done;
}

s32 fn_1_76C0(M770_PLAYER *player)
{
    s32 padNo;
    s32 done;
    M770_PLAYERWORK *work;
    M770_PLAYERPARAM *param;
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
                fn_1_912C(player);
            }
            else if (player->fc) {
                work = (M770_PLAYERWORK *)player;
                if (fn_1_FD8(work->playerNo) < 0) {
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
            }
            break;
        case 2:
            if (MgSeqModeGet() == 5) {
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
    fn_1_8260(player);
    return done;
}

s32 fn_1_7AE0(M770_PLAYER *player)
{
    M770_PLAYERPARAM *param;
    s32 done;
    s32 idx;
    M770_PLAYERWORK *work;
    param = &player->param;
    done = 0;
    switch (player->mode) {
        case 0:
            player->mode++;
            player->time = 0;
            player->timer = 6000;
        case 1:
            fn_1_8260(player);
            if (!fn_1_F54(6)) {
                break;
            }
            player->mode++;
            player->time = 0;
            idx = player->idx;
            player->pos = lbl_1_data_1F0[idx];
            player->pos.y += player->col.u.actor.radius;
            player->vel.x = player->vel.y = player->vel.z = 0.0f;
            player->rot.y = lbl_1_data_220[idx];
            player->rot.x = player->rot.z = 0.0f;
            player->col.flags = 0;
            fn_1_7F88(player, param->motIdle, 1.0f);
            if (player->fc) {
                work = (M770_PLAYERWORK *)player;
                fn_1_1020(work->playerNo);
            }
        case 2:
            if (MgSeqModeGet() != 8 || !fn_1_1040()) {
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

s32 fn_1_7C74(M770_PLAYER *player)
{
    M770_PLAYERPARAM *param;
    M770_PLAYERWORK *work;
    s32 done;
    param = &player->param;
    done = 0;
    switch (player->mode) {
        case 0:
            if (fn_1_FD8(player->no) >= 0) {
                fn_1_7F88(player, param->mot[4], 1.0f);
            }
            else {
                fn_1_7F88(player, param->mot[5], 1.0f);
            }
            if (player->fc) {
                work = (M770_PLAYERWORK *)player;
                work->unk258 = 0;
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

void fn_1_7D8C(OMOBJ *obj)
{
    M770_PLAYERWORK *work;
    M770_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    work->unk254++;
    if (player->motAttr & 0x40000001) {
        if (CharMotionShiftIDGet(work->charNo) < 0) {
            CharModelAttrSet(work->charNo, 0x40000001);
            player->motAttr &= ~0x40000001;
        }
    }
    if (player->motWait && fn_1_81D4(obj)) {
        player->motWait = 0;
    }
    CharModelVoicePanSet(work->charNo, fn_1_3D20(&player->pos));
    if (work->unk258) {
        CharModelVoiceVolSet(work->charNo, fn_1_3F40(&player->pos));
    }
}

void fn_1_7E9C(OMOBJ *obj, s32 seNo)
{
    M770_PLAYERWORK *work;
    M770_PLAYER *player;
    s32 id;
    work = obj->data;
    player = &work->player;
    id = CharFXPlayPan(work->charNo, seNo, fn_1_3D20(&player->pos));
    fn_1_4E58(seNo, id, &player->pos, 1, 0);
}

void fn_1_7F10(OMOBJ *obj)
{
    M770_PLAYERWORK *work;
    M770_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    fn_1_96F0(player, mdlId);
}

void fn_1_7F6C(M770_PLAYER *player)
{
    player->motReq = -1;
    player->motSpeed = 1.0f;
}

void fn_1_7F88(M770_PLAYER *player, s32 motNo, float speed)
{
    player->motReq = motNo;
    player->motSpeed = speed;
}

void fn_1_7F94(M770_PLAYER *player, s32 motNo, float speed)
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

void fn_1_7FE0(OMOBJ *obj)
{
    M770_PLAYERWORK *work;
    M770_PLAYER *player;
    work = obj->data;
    player = &work->player;
    if (player->motReq != -1) {
        fn_1_8048(obj, player->motReq);
        Hu3DMotionSpeedSet(obj->mdlId[0], player->motSpeed);
    }
}

void fn_1_8048(OMOBJ *obj, s32 motNo)
{
    M770_PLAYERWORK *work;
    M770_PLAYER *player;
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
    else if (player->motNo != motNo && motNo < 9) {
        if (player->motNo < 0 || fn_1_F54(7)) {
            shift = 0.0f;
        }
        else {
            shift = 60.0f * lbl_1_data_134[motNo].shift;
        }
        player->motNo = motNo;
        player->motTime = 0;
        motId = obj->mtnId[lbl_1_data_134[motNo].motNo];
        if (motId == -1) {
            player->motNo = -1;
        }
        attr = lbl_1_data_134[motNo].attr;
        player->motAttr = attr;
        attr &= ~0x40000001;
        CharMotionShiftSet(work->charNo, motId, 0.0f, shift, attr);
        CharMotionSpeedSet(work->charNo, 1.0f);
        if (attr & 0x40000004) {
            Hu3DMotionTimeSet(mdlId, Hu3DMotionMotionMaxTimeGet(motId));
        }
    }
}

s32 fn_1_81D4(OMOBJ *obj)
{
    M770_PLAYERWORK *work;
    M770_PLAYER *player;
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

static inline float M770Absf0(float x)
{
    return (float)fabs(x);
}

static inline float M770Absf(float x)
{
    return fabs(x);
}

static inline void M770PlayerMotSet(M770_PLAYER *player, s32 motNo, float speed)
{
    player->motReq = motNo;
    player->motSpeed = speed;
}

void fn_1_8260(M770_PLAYER *player)
{
    M770_PLAYERPARAM *param;
    s32 seg;
    s32 motWait;
    s32 motRun;
    M770_PLAYERWORK *work;
    s32 motIdle;
    s32 motWalk;
    float angle;
    float ofsR;
    float limit;
    float ofsY;
    float speed;
    float stickMag;
    float stickAngle;
    float rate;
    float x;
    float z;
    double thr;
    float walkSpeed;
    float runSpeed;
    param = &player->param;
    stickMag = player->stickMag;
    stickAngle = player->stickAngle;
    if (!player->onBoss) {
        if (!player->jumping) {
            if (player->btnDown & PAD_BUTTON_A) {
                player->flyTime = fn_1_8F5C(player, &player->targetPos, &player->vel);
                player->jumping = 1;
                player->toBoss = 1;
                player->hit = 0;
                player->hitNo = -1;
                player->ofsR = 0.0f;
                player->ofsY = 0.0f;
                player->savePos = player->pos;
                player->col.u.actor.weight = 1.0f;
                player->col.mask |= 0x10;
                M770PlayerMotSet(player, param->mot[0], 1.0f);
            }
            else {
                walkSpeed = param->walkSpeed;
                runSpeed = param->runSpeed;
                motIdle = param->motIdle;
                motWalk = param->motWalk;
                motRun = param->motRun;
                motWait = player->motWait;
                if (player->motNo == param->mot[1]) {
                    motWait = 0;
                }
                if (stickMag >= 0.05f && player->timer == 0) {
                    player->motWait = 0;
                    speed = stickMag * param->unk8;
                    player->vel.x = speed * sin(M_PI * stickAngle / 180.0);
                    player->vel.z = speed * cos(M_PI * stickAngle / 180.0);
                    player->rot.y = fn_1_5210(player->rot.y, player->stickAngle, 0.5f);
                    if (!motWait) {
                        if (player->motNo == motRun) {
                            thr = 0.45;
                        }
                        else {
                            thr = 0.5;
                        }
                        if (stickMag < thr) {
                            player->motReq = motWalk;
                            player->motSpeed = stickMag * walkSpeed;
                        }
                        else {
                            player->motReq = motRun;
                            player->motSpeed = stickMag * runSpeed;
                        }
                    }
                }
                else {
                    if (!motWait) {
                        player->motReq = motIdle;
                        player->motSpeed = 1.0f;
                    }
                    player->vel.x = player->vel.z = 0.0f;
                }
                angle = 180.0 * (atan2(player->pos.x, player->pos.z) / M_PI);
                angle = fmodf(angle, 360);
                if (angle < 0.0) {
                    angle += 360.0;
                }
                limit = player->unk1C4 - 30.0;
                if (angle < limit) {
                    angle = limit;
                }
                limit = 30.0 + player->unk1C4;
                if (angle > limit) {
                    angle = limit;
                }
                player->pos.x = 610.0 * sin(M_PI * angle / 180.0);
                player->pos.z = 610.0 * cos(M_PI * angle / 180.0);
                player->pos.y = 175.0 + player->col.u.actor.radius;
            }
        }
        else {
            if (player->hit) {
                player->hit = 0;
                player->toBoss = 0;
                player->col.mask &= ~0x10;
                player->flyTime = fn_1_573C(&player->pos, &player->savePos, -param->grav, 1200.0f, &player->vel);
            }
            if (player->toBoss) {
                angle = 180.0 * (atan2(-player->pos.x, -player->pos.z) / M_PI);
            }
            else {
                angle = 180.0 * (atan2(player->pos.x, player->pos.z) / M_PI);
            }
            player->rot.y = fn_1_5210(player->rot.y, angle, 0.3f);
            player->vel.y += param->grav;
            if (--player->flyTime <= 0) {
                player->vel.x = 0.0f;
                player->vel.y = 0.0f;
                player->vel.z = 0.0f;
                player->jumping = 0;
                player->motWait = 1;
                M770PlayerMotSet(player, param->mot[1], 1.0f);
                if (player->toBoss) {
                    player->onBoss = 1;
                    player->spin = 0.0f;
                    player->col.u.actor.weight = 0.0f;
                    player->col.mask |= 0x80;
                }
                else {
                    player->col.mask &= ~0x80;
                }
            }
            if (player->flyTime < 3 && player->toBoss) {
                speed = 22.5f;
                limit = fn_1_D2A0(NULL, NULL);
                rate = fn_1_D450();
                angle = 180.0 * (atan2(player->pos.x, player->pos.z) / M_PI);
                angle -= limit + rate * (player->flyTime + 1);
                angle = fmodf(angle, 360);
                if (angle < 0.0) {
                    angle += 360.0;
                }
                seg = angle / speed;
                if (seg < 0) {
                    seg = 0;
                }
                if (seg >= 16) {
                    seg = 15;
                }
                angle = (0.5 * speed + speed * seg) + (limit + rate);
                x = 405.0 * sin(M_PI * angle / 180.0);
                z = 405.0 * cos(M_PI * angle / 180.0);
                if (player->flyTime <= 0) {
                    player->pos.x = x;
                    player->pos.z = z;
                }
                else {
                    player->pos.x += 0.4 * (x - player->pos.x);
                    player->pos.z += 0.4 * (z - player->pos.z);
                }
            }
        }
    }
    else {
        player->spin += M770Absf(fn_1_D450());
        angle = fn_1_D2A0(&player->pos, &player->rot);
        if (player->hitNo == 3) {
            player->hitNo = -1;
            player->motWait = 1;
            player->timer2 = 150;
            M770PlayerMotSet(player, param->mot[2], 1.0f);
            if (player->fc) {
                work = (M770_PLAYERWORK *)player;
                omVibrate(work->playerNo, 20, 4, 4);
            }
            fn_1_4918(0x737, &player->pos, 1, 1);
        }
        if (player->timer2 == 120) {
            player->motWait = 0;
            M770PlayerMotSet(player, param->mot[3], 1.0f);
        }
        if (!player->motWait && !player->timer2) {
            M770PlayerMotSet(player, param->motIdle, 1.0f);
            if (player->spin > 180.0) {
                angle = 180.0 * (atan2(player->pos.x, player->pos.z) / M_PI);
                if (fabs(fn_1_532C(angle, player->unk1C4)) < 5.0) {
                    angle = player->unk1C4;
                    player->targetPos.x = 610.0 * sin(M_PI * angle / 180.0);
                    player->targetPos.z = 610.0 * cos(M_PI * angle / 180.0);
                    player->targetPos.y = 175.0 + player->col.u.actor.radius;
                    player->flyTime = fn_1_573C(&player->pos, &player->targetPos, -param->grav, 1200.0f, &player->vel);
                    player->jumping = 1;
                    player->toBoss = 0;
                    player->onBoss = 0;
                    M770PlayerMotSet(player, param->mot[0], 1.0f);
                }
            }
        }
        ofsR = 0.0f;
        ofsY = 0.0f;
        if (player->motNo == param->mot[2]) {
            ofsR = param->tail.unk0;
            ofsY = param->tail.unk4;
        }
        if (player->motNo == param->mot[3]) {
            ofsR = param->tail.unk8;
            ofsY = param->tail.unkC;
        }
        if (0.0 != ofsR) {
            player->ofsR += 0.5 * (ofsR - player->ofsR);
        }
        else {
            player->ofsR += 0.2 * (ofsR - player->ofsR);
        }
        if (0.0 != ofsY) {
            player->ofsY += 0.5 * (ofsY - player->ofsY);
        }
        else {
            player->ofsY += 0.1 * (ofsY - player->ofsY);
        }
        angle = 180.0 * (atan2(player->pos.x, player->pos.z) / M_PI);
        ofsR = 405.0 + player->ofsR;
        ofsY = 40.0 + player->ofsY;
        player->pos.x = ofsR * sin(M_PI * angle / 180.0);
        player->pos.y = ofsY + player->col.u.actor.radius;
        player->pos.z = ofsR * cos(M_PI * angle / 180.0);
    }
}

s32 fn_1_8F5C(M770_PLAYER *player, HuVecF *target, HuVecF *vel)
{
    HuVecF targetBuf;
    HuVecF velBuf;
    float angle;
    if (target == NULL) {
        target = &targetBuf;
    }
    if (vel == NULL) {
        vel = &velBuf;
    }
    angle = 180.0 * (atan2(player->pos.x, player->pos.z) / M_PI);
    target->x = 405.0 * sin(M_PI * angle / 180.0);
    target->z = 405.0 * cos(M_PI * angle / 180.0);
    target->y = 40.0 + player->col.u.actor.radius;
    return fn_1_573C(&player->pos, target, -player->param.grav, 1200.0f, vel);
}

s32 fn_1_90B4(M770_COL *col, M770_COL *other)
{
    OMOBJ *obj;
    M770_PLAYERWORK *work;
    M770_PLAYER *player;
    obj = col->user;
    work = obj->data;
    player = &work->player;
    if (other->id == 0) {
        player->hit = 1;
    }
    if (other->id == 2) {
        player->hitNo = other->u.actor.unk5C;
    }
    return 1;
}

void fn_1_9110(M770_PLAYER *player)
{
    if (player->timer2 > 0) {
        player->timer2--;
    }
}

static inline s32 M770PlayerJumpCalc(M770_PLAYER *player, HuVecF *target, HuVecF *vel)
{
    HuVecF targetBuf;
    HuVecF velBuf;
    float angle;
    if (target == NULL) {
        target = &targetBuf;
    }
    if (vel == NULL) {
        vel = &velBuf;
    }
    angle = 180.0 * (atan2(player->pos.x, player->pos.z) / M_PI);
    target->x = 405.0 * sin(M_PI * angle / 180.0);
    target->z = 405.0 * cos(M_PI * angle / 180.0);
    target->y = 40.0 + player->col.u.actor.radius;
    return fn_1_573C(&player->pos, target, -player->param.grav, 1200.0f, vel);
}

void fn_1_912C(M770_PLAYER *player)
{
    float *chance;
    float skill;
    s32 res;
    chance = lbl_1_data_2DC.chance[player->comDif];
    skill = 1.0 - chance[0];
    switch (player->comMode) {
        case 0:
            player->comMode++;
        case 1:
            player->comMode++;
            player->comTime = 10.0 * skill + (20.0 * skill) * M770_RANDF();
            player->comDir = ((s32)(2.0 * M770_RANDF()) == 0) ? -1.0 : 1.0;
        case 2:
            player->stickMag = 0.8f;
            player->stickAngle = player->unk1C4 + 110.0 * player->comDir;
            if (--player->comTime > 0) {
                break;
            }
            player->comMode++;
            player->comTime = 3;
        case 3:
            player->stickMag = 0.8f;
            player->stickAngle = 180.0 + player->unk1C4;
            if (--player->comTime > 0) {
                break;
            }
            player->comMode++;
            player->comTime = 60.0 * chance[1] + (60.0 * chance[1]) * M770_RANDF();
        case 4:
            if (M770_RANDF() > chance[1]) {
                if (M770_RANDF() > chance[1]) {
                    player->comTime = 0;
                }
            }
            else {
                res = fn_1_D460(&player->pos, M770PlayerJumpCalc(player, NULL, NULL));
                if (M770_RANDF() < chance[1] && fn_1_D648()) {
                    if (res == 1) {
                        player->comTime = 0;
                    }
                }
                else if (res == 0 || res == 1) {
                    player->comTime = 0;
                }
            }
            if (--player->comTime > 0) {
                break;
            }
            player->btn |= PAD_BUTTON_A;
            player->btnDown |= PAD_BUTTON_A;
            player->comMode++;
        case 5:
            if (!player->onBoss && !player->jumping) {
                player->comMode = 1;
            }
            break;
    }
}

void fn_1_96BC(M770_PLAYER *player)
{
    player->btnDown = 0;
    player->btn = 0;
    player->stickAngle = 0.0f;
    player->stickMag = 0.0f;
}

void fn_1_96F0(M770_PLAYER *player, s32 mdlId)
{
    float y;
    player->rot.y = fmodf(player->rot.y, 360);
    if (player->rot.y < 0.0) {
        player->rot.y += 360.0;
    }
    y = player->pos.y - player->col.u.actor.radius;
    Hu3DModelPosSet(mdlId, player->pos.x, y, player->pos.z);
    Hu3DModelRotSetV(mdlId, &player->rot);
    player->motTime++;
}
