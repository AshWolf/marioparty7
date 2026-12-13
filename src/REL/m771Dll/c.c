#include "REL/nomath.h"
#include "REL/m771Dll.h"
#include "game/audio.h"
#include "game/hsfex.h"
#include "game/charman.h"
#include "game/gamework.h"
#include "game/mg/seqman.h"
#include "game/pad.h"
#include "humath.h"

typedef struct M771MotTbl_s {
    u16 motNo;
    float shift;
    u32 attr;
} M771_MOTTBL;

typedef struct M771ComTbl_s {
    float chance[4][3];
    s32 unk30[4];
} M771_COMTBL;

/* b.c */
s32 fn_1_3DDC(HuVecF *pos);
s32 fn_1_3FFC(HuVecF *pos);
void fn_1_4F14(s32 seNo, s32 seId, HuVecF *pos, s32 panOn, s32 volOn);
s32 fn_1_57F8(HuVecF *start, HuVecF *end, float grav, float vy, HuVecF *vel);
s32 fn_1_49D4(s32 seNo, HuVecF *pos, s32 panOn, s32 volOn);
float fn_1_52CC(float a, float b, float t);
float fn_1_549C(HuVecF *a, HuVecF *b);
float fn_1_E25C(s32 no, HuVecF *pos, float dir, float range, float maxDist, HuVecF *out);
float fn_1_53E8(float a, float b);
s32 fn_1_E198(s32 no);
float fn_1_E140(s32 no);

/* d.c */
float fn_1_D2A0(HuVecF *pos, HuVecF *rot);
float fn_1_D450(void);
s32 fn_1_D460(HuVecF *pos, s32 n);
s32 fn_1_D648(void);

/* main.c */
s32 fn_1_1004(s32 no);
s32 fn_1_1054(s32 no);
s32 fn_1_1094(s32 no);
s32 fn_1_1060(s32 no);
void fn_1_10AC(u32 no, s32 a, s32 b);
void fn_1_10DC(u32 no);
s32 fn_1_10FC(void);

void fn_1_6FB8(OMOBJ *obj);
void fn_1_7008(OMOBJ *obj);
void fn_1_70B4(M771_PLAYER *player);
void fn_1_70B8(M771_PLAYER *player);
void fn_1_71A4(OMOBJ *obj);
void fn_1_75D4(OMOBJ *obj);
s32 fn_1_7728(M771_PLAYER *player);
s32 fn_1_77BC(M771_PLAYER *player);
s32 fn_1_7BE4(M771_PLAYER *player);
s32 fn_1_7DC0(M771_PLAYER *player);
void fn_1_7ED8(OMOBJ *obj);
void fn_1_8018(OMOBJ *obj, s32 seNo);
void fn_1_808C(OMOBJ *obj);
void fn_1_80E8(M771_PLAYER *player);
void fn_1_8104(M771_PLAYER *player, s32 motNo, float speed);
void fn_1_8110(M771_PLAYER *player, s32 motNo, float speed);
void fn_1_815C(OMOBJ *obj);
void fn_1_81C4(OMOBJ *obj, s32 motNo);
s32 fn_1_8350(OMOBJ *obj);
void fn_1_8260(M771_PLAYER *player);
s32 fn_1_8F5C(M771_PLAYER *player, HuVecF *target, HuVecF *vel);
s32 fn_1_90B4(M771_COL *col, M771_COL *other);
void fn_1_8AE4(M771_COL *col, M771_COL *other);
void fn_1_8AE8(M771_PLAYER *player);
void fn_1_9288(M771_PLAYER *player);
void fn_1_83DC(M771_PLAYER *player);
void fn_1_8678(M771_PLAYER *player);
void fn_1_92B0(M771_PLAYER *player);
void fn_1_92AC(M771_PLAYER *player);
void fn_1_E010(s32 no);
s32 fn_1_E088(s32 no, HuVecF *pos, HuVecF *rot);
void fn_1_E04C(s32 no, float angle, float mag);
float fn_1_53E8(float a, float b);
void fn_1_8B04(M771_PLAYER *player);
void fn_1_9124(M771_PLAYER *player);
void fn_1_9158(M771_PLAYER *player, s32 mdlId);

/* d.c */
void fn_1_A060(OMOBJ *obj);
void fn_1_A114(OMOBJ *obj);
void fn_1_A954(OMOBJ *obj);
void fn_1_B74C(OMOBJ *obj);

extern OMOBJ *lbl_1_bss_38C;
extern OMOBJ *lbl_1_bss_37C[4];
extern M771_PLAYER *lbl_1_bss_32C[20];
extern s32 lbl_1_bss_328;

u32 lbl_1_data_168[10] = { 0xB00000, 0xB00001, 0xB00002, 0xAA004E, 0xAA004F, 0xB00003, 0xB00004, 0xB00015, 0xB00006, 0xB00007 };
M771_MOTTBL lbl_1_data_190[11] = {
    { 0, 0.2f, 0x40000001 },
    { 1, 0.2f, 0x40000001 },
    { 2, 0.2f, 0x40000001 },
    { 0, 0.2f, 0x40000001 },
    { 3, 0.2f, 0x40000001 },
    { 4, 0.2f, 0x40000001 },
    { 5, 0.2f, 0 },
    { 6, 0.2f, 0 },
    { 7, 0.2f, 0x40000001 },
    { 8, 0.2f, 0 },
    { 9, 0.2f, 0 },
};
HuVecF lbl_1_data_214[4] = { { -300.0f, 0.0f, -300.0f }, { 300.0f, 0.0f, -300.0f }, { -300.0f, 0.0f, 300.0f }, { 300.0f, 0.0f, 300.0f } };
float lbl_1_data_244[4] = { 45.0f, 315.0f, 135.0f, 225.0f };
HuVecF lbl_1_data_254[4] = { { -300.0f, 0.0f, 150.0f }, { -100.0f, 0.0f, 150.0f }, { 100.0f, 0.0f, 150.0f }, { 300.0f, 0.0f, 150.0f } };
float lbl_1_data_284[7] = { 0.0f };
M771_PLAYERPARAM lbl_1_data_2A0 = { 50.0f, 200.0f, 6.6666665f, 20.0f, -1.5f, 0, 1, 1.8f, 2, 1.2f, 3, 4, 1.8f, 5, 1.2f, { 6, 7, 8, 9, 10 }, 0 };
M771_CHARPARAM lbl_1_data_2F4[1] = { { -1, 0 } };
M771_COMTBL lbl_1_data_2FC = {
    { { 0.1f, 0.2f, 0.3f }, { 0.3f, 0.3f, 0.45f }, { 0.6f, 0.7f, 0.7f }, { 0.9f, 1.0f, 1.0f } },
    { 0, 0, 0, 0 },
};
M771_PLAYERPARAM lbl_1_data_33C = { 60.0f, 200.0f, 11.666667f, 23.333334f, -1.3333334f, 0, 3, 1.8f, 4, 1.2f, 5, 6, 1.8f, 7, 1.2f, { 8, 9, 0, 11, 0 }, 0 };

void fn_1_6E98(OMOBJMAN *objman)
{
    OMOBJ *obj;
    s32 i;
    lbl_1_bss_38C = omAddObjEx(objman, 14, 0, 0, -1, fn_1_7008);
    fn_1_6FB8(lbl_1_bss_38C);
    omMakeGroupEx(objman, 0, 4);
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_37C[i] = omAddObjEx(objman, 10, 1, 10, 0, fn_1_71A4);
        obj->work[0] = i;
        obj->work[1] = i;
        obj->work[2] = i;
        fn_1_10AC(i, i, GwPlayerConf[i].charNo);
    }
}

void fn_1_6F94(void)
{
    CharModelKill(-1);
}

void fn_1_6FB8(OMOBJ *obj)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_32C[i] = NULL;
    }
    lbl_1_bss_328 = 0;
}

void fn_1_7008(OMOBJ *obj)
{
    M771_PLAYER *player;
    s32 i;
    if (!lbl_1_bss_328) {
        lbl_1_bss_328 = 1;
    }
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_32C[i];
        if (player != NULL) {
            fn_1_70B4(player);
            if (player->timer > 0) {
                player->timer--;
            }
            fn_1_8AE8(player);
        }
    }
}

void fn_1_70B4(M771_PLAYER *player)
{
}

static inline void M771PlayerAdd(M771_PLAYER *player)
{
    s32 i;
    s32 idx;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_32C[i] == NULL) {
            lbl_1_bss_32C[i] = player;
            idx = player->idx;
            player->pos = lbl_1_data_214[idx];
            player->pos.y += player->col.u.actor.radius;
            player->col.u.actor.oldPos = player->pos;
            player->vel.x = player->vel.y = player->vel.z = 0.0f;
            player->rot.y = lbl_1_data_244[idx];
            break;
        }
    }
}

void fn_1_70B8(M771_PLAYER *player)
{
    s32 i;
    s32 idx;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_32C[i] == NULL) {
            lbl_1_bss_32C[i] = player;
            idx = player->idx;
            player->pos = lbl_1_data_214[idx];
            player->pos.y += player->col.u.actor.radius;
            player->col.u.actor.oldPos = player->pos;
            player->vel.x = player->vel.y = player->vel.z = 0.0f;
            player->rot.y = lbl_1_data_244[idx];
            break;
        }
    }
}

void fn_1_71A4(OMOBJ *obj)
{
    M771_PLAYER *player;
    M771_COL *col;
    M771_PLAYERWORK *work;
    M771_PLAYERPARAM *param;
    M771_CHARPARAM *entry;
    s32 i;
    s32 playerNo;
    u32 charNo;
    s32 mdlId;
    u32 no;
    u32 idx;
    s32 motId;
    M771_COLPARAM *colParam;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M771_PLAYERWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M771_PLAYERWORK));
    obj->stat |= 0x100;
    player = &work->player;
    playerNo = work->playerNo = obj->work[0];
    charNo = work->charNo = GwPlayerConf[playerNo].charNo;
    no = player->no = obj->work[1];
    idx = player->idx = obj->work[2];
    player->unkF4 = 0;
    player->fc = 1;
    player->camBit = fn_1_1054(no);
    player->com = GwPlayerConf[playerNo].type;
    player->comDif = GwPlayerConf[playerNo].comDif & 3;
    player->comMode = 0;
    mdlId = CharModelCreate(charNo, 0x10);
    obj->mdlId[0] = mdlId;
    Hu3DModelCameraSet(mdlId, player->camBit);
    Hu3DModelLayerSet(mdlId, 3);
    Hu3DModelShadowSet(mdlId);
    Hu3DModelAttrSet(mdlId, 1);
    CharEffectLayerSet(4);
    for (i = 0; i < 10; i++) {
        motId = CharMotionCreate(charNo, lbl_1_data_168[i]);
        obj->mtnId[i] = motId;
    }
    CharMotionDataClose(charNo);
    player->motNo = -1;
    fn_1_81C4(obj, 3);
    param = &player->param;
    *param = lbl_1_data_2A0;
    entry = lbl_1_data_2F4;
    param->height = CharModelHeightGet(charNo);
    for (; entry->charNo >= 0; entry++) {
        if (entry->charNo == charNo) {
            param->unk50 = entry->unk4;
            break;
        }
    }
    col = &player->col;
    col->flags = 0;
    col->mask = fn_1_1060(no) | 0x10 | 0x80;
    col->id = 0;
    col->no = playerNo;
    col->type = 0;
    col->user = obj;
    col->func = (void (*)(void *))fn_1_808C;
    col->u.actor.hook = (M771_COLHOOK)fn_1_8AE4;
    col->u.actor.pos = &player->pos;
    col->u.actor.vel = &player->vel;
    col->u.actor.oldPos = *col->u.actor.pos;
    col->u.actor.radius = 75.0f;
    col->u.actor.unk4C = 0.0f;
    col->u.actor.height = param->height;
    col->u.actor.weight = 1.0f;
    col->u.actor.unk5C = player->no;
    col->u.actor.colOn = 1;
    col->u.actor.unk64 = 1;
    colParam = &col->u.actor.param;
    colParam->unk0 = col->u.actor.height;
    colParam->unk4 = col->u.actor.radius;
    colParam->unk10 = 0;
    colParam->unk14 = playerNo;
    colParam->unk18 = -1;
    colParam->unk8 = 0.2f;
    colParam->unk2C = 0x1000005;
    fn_1_113E0(col);
    M771PlayerAdd(player);
    player->unk1C4 = 1;
    fn_1_9288(player);
    work->mode = 0;
    work->unk264 = 1;
    obj->objFunc = fn_1_75D4;
}

void fn_1_75D4(OMOBJ *obj)
{
    M771_PLAYERWORK *work;
    M771_PLAYER *player;
    M771_PLAYERPARAM *param;
    work = obj->data;
    player = &work->player;
    param = &player->param;
    fn_1_9124(player);
    fn_1_80E8(player);
    player->motEnd = fn_1_8350(obj);
    switch (work->mode) {
        case 0:
            if (fn_1_7728(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 1:
            if (fn_1_77BC(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 2:
            if (fn_1_7BE4(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 3:
            if (fn_1_7DC0(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
    }
    fn_1_815C(obj);
    VECAdd(&player->pos, &player->vel, &player->pos);
    fn_1_92B0(player);
    fn_1_7ED8(obj);
}

s32 fn_1_7728(M771_PLAYER *player)
{
    M771_PLAYERPARAM *param;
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
    return done;
}

s32 fn_1_77BC(M771_PLAYER *player)
{
    s32 padNo;
    s32 done;
    M771_PLAYERWORK *work;
    M771_PLAYERPARAM *param;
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
                fn_1_8B04(player);
            }
            else if (player->fc) {
                work = (M771_PLAYERWORK *)player;
                if (fn_1_1094(work->playerNo) < 0) {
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
    fn_1_83DC(player);
    fn_1_8678(player);
    return done;
}

s32 fn_1_7BE4(M771_PLAYER *player)
{
    M771_PLAYERPARAM *param;
    s32 done;
    s32 idx;
    M771_PLAYERWORK *work;
    param = &player->param;
    done = 0;
    switch (player->mode) {
        case 0:
            player->mode++;
            player->time = 0;
            player->timer = 6000;
        case 1:
            fn_1_83DC(player);
            fn_1_8678(player);
            if (!fn_1_1004(10)) {
                break;
            }
            player->mode++;
            player->time = 0;
            idx = player->idx;
            player->pos = lbl_1_data_254[idx];
            player->pos.y += player->col.u.actor.radius;
            player->unk1D4 = 0;
            fn_1_E010(player->no);
            player->vel.x = player->vel.y = player->vel.z = 0.0f;
            player->rot.y = lbl_1_data_284[idx];
            player->rot.x = player->rot.z = 0.0f;
            player->col.flags = 0;
            player->col.u.actor.oldPos = player->pos;
            player->col.u.actor.colOn = 0;
            player->col.u.actor.param.unk2C = 0;
            player->motWait = 0;
            fn_1_8104(player, param->motIdle, 1.0f);
            if (player->fc) {
                work = (M771_PLAYERWORK *)player;
                fn_1_10DC(work->playerNo);
            }
        case 2:
            if (MgSeqModeGet() != 8 || !fn_1_10FC()) {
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

s32 fn_1_7DC0(M771_PLAYER *player)
{
    M771_PLAYERPARAM *param;
    M771_PLAYERWORK *work;
    s32 done;
    param = &player->param;
    done = 0;
    switch (player->mode) {
        case 0:
            if (fn_1_1094(player->no) >= 0) {
                fn_1_8104(player, param->mot[3], 1.0f);
            }
            else {
                fn_1_8104(player, param->mot[4], 1.0f);
            }
            if (player->fc) {
                work = (M771_PLAYERWORK *)player;
                work->unk264 = 0;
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

void fn_1_7ED8(OMOBJ *obj)
{
    M771_PLAYERWORK *work;
    M771_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    work->unk260++;
    if (player->motAttr & 0x40000001) {
        if (CharMotionShiftIDGet(work->charNo) < 0) {
            CharModelAttrSet(work->charNo, 0x40000001);
            player->motAttr &= ~0x40000001;
        }
    }
    if (!fn_1_1004(8) && fn_1_1004(7)) {
        Hu3DModelAttrReset(mdlId, 1);
    }
    if (player->motWait && fn_1_8350(obj)) {
        player->motWait = 0;
    }
    CharModelVoicePanSet(work->charNo, fn_1_3DDC(&player->pos));
    if (work->unk264) {
        CharModelVoiceVolSet(work->charNo, fn_1_3FFC(&player->pos));
    }
}

void fn_1_8018(OMOBJ *obj, s32 seNo)
{
    M771_PLAYERWORK *work;
    M771_PLAYER *player;
    s32 id;
    work = obj->data;
    player = &work->player;
    id = CharFXPlayPan(work->charNo, seNo, fn_1_3DDC(&player->pos));
    fn_1_4F14(seNo, id, &player->pos, 1, 0);
}

void fn_1_808C(OMOBJ *obj)
{
    M771_PLAYERWORK *work;
    M771_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    fn_1_9158(player, mdlId);
}

void fn_1_80E8(M771_PLAYER *player)
{
    player->motReq = -1;
    player->motSpeed = 1.0f;
}

void fn_1_8104(M771_PLAYER *player, s32 motNo, float speed)
{
    player->motReq = motNo;
    player->motSpeed = speed;
}

void fn_1_8110(M771_PLAYER *player, s32 motNo, float speed)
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

void fn_1_815C(OMOBJ *obj)
{
    M771_PLAYERWORK *work;
    M771_PLAYER *player;
    work = obj->data;
    player = &work->player;
    if (player->motReq != -1) {
        fn_1_81C4(obj, player->motReq);
        Hu3DMotionSpeedSet(obj->mdlId[0], player->motSpeed);
    }
}

void fn_1_81C4(OMOBJ *obj, s32 motNo)
{
    M771_PLAYERWORK *work;
    M771_PLAYER *player;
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
    else if (player->motNo != motNo && motNo < 11) {
        if (player->motNo < 0 || fn_1_1004(11)) {
            shift = 0.0f;
        }
        else {
            shift = 60.0f * lbl_1_data_190[motNo].shift;
        }
        player->motNo = motNo;
        player->motTime = 0;
        motId = obj->mtnId[lbl_1_data_190[motNo].motNo];
        if (motId == -1) {
            player->motNo = -1;
        }
        attr = lbl_1_data_190[motNo].attr;
        player->motAttr = attr;
        attr &= ~0x40000001;
        CharMotionShiftSet(work->charNo, motId, 0.0f, shift, attr);
        CharMotionSpeedSet(work->charNo, 1.0f);
        if (attr & 0x40000004) {
            Hu3DMotionTimeSet(mdlId, Hu3DMotionMotionMaxTimeGet(motId));
        }
    }
}

s32 fn_1_8350(OMOBJ *obj)
{
    M771_PLAYERWORK *work;
    M771_PLAYER *player;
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

static inline float M771Absf0(float x)
{
    return (float)fabs(x);
}

static inline float M771Absf(float x)
{
    return fabs(x);
}

static inline void M771PlayerMotSet(M771_PLAYER *player, s32 motNo, float speed)
{
    player->motReq = motNo;
    player->motSpeed = speed;
}




static inline float M771AngleClamp(float a, float b)
{
    float limit = 15.0f;
    float diff = fn_1_53E8(a, b);
    if (M771Absf(diff) < limit) {
        a += (diff > 0.0) ? -limit : limit;
    }
    return a;
}

void fn_1_83DC(M771_PLAYER *player)
{
    M771_PLAYERPARAM *param;
    float mag;
    float walkSpeed;
    float runSpeed;
    s32 motIdle;
    s32 motWalk;
    s32 motRun;
    M771_PLAYERWORK *work;
    param = &player->param;
    if (player->unk1D4 == 0) {
        if (player->unk1C4 == 0) {
            if (player->motWait == 0) {
                M771PlayerMotSet(player, param->motIdle, 1.0f);
            }
            return;
        }
        else {
            if (fn_1_E198(player->no)) {
                if (player->timer2 == 0) {
                    if (player->fc) {
                        work = (M771_PLAYERWORK *)player;
                        omVibrate(work->playerNo, 12, 4, 4);
                    }
                    player->timer2 = 30;
                }
                else {
                    player->timer2++;
                }
            }
            walkSpeed = param->walkSpeed2;
            runSpeed = param->runSpeed2;
            motIdle = param->motIdle2;
            motWalk = param->motWalk2;
            motRun = param->motRun2;
            player->unk1EC = fn_1_E140(player->no);
            mag = 0.1 * player->unk1EC;
            if (mag >= 0.03) {
                if (mag < (player->motNo == motRun ? 0.45 : 0.5)) {
                    player->motReq = motWalk;
                    player->motSpeed = mag * walkSpeed;
                }
                else {
                    player->motReq = motRun;
                    player->motSpeed = mag * runSpeed;
                }
            }
            else {
                player->motReq = motIdle;
                player->motSpeed = 1.0f;
            }
        }
    }
}

float fn_1_85A0(float a, float b)
{
    float limit = 15.0f;
    float diff = fn_1_53E8(a, b);
    if (M771Absf(diff) < limit) {
        a += (diff > 0.0) ? -limit : limit;
    }
    return a;
}

void fn_1_8678(M771_PLAYER *player)
{
    float floorY;
    void *ground;
    M771_PLAYERPARAM *param;
    M771_PLAYERWORK *work;
    float angle;
    float speed;
    HuVecF pos;
    floorY = -500.0f;
    ground = player->col.u.actor.ground;
    param = &player->param;
    if (player->unk1C4 == 0) {
        if (player->unk1D4 == 0) {
            if (ground == NULL) {
                if (player->unk1CC) {
                    player->pos.y -= 10.0;
                }
                else {
                    player->col.flags |= 1;
                    speed = 9.166667f;
                    angle = 180.0 * (atan2(player->pos.x, player->pos.z) / M_PI);
                    angle = M771AngleClamp(angle, 135.0f);
                    angle = M771AngleClamp(angle, 220.0f);
                    player->vel.x = speed * sin(M_PI * angle / 180.0);
                    player->vel.z = speed * cos(M_PI * angle / 180.0);
                    player->vel.y = 10.0f;
                    player->unk1D4 = 1;
                    fn_1_E04C(player->no, angle, 1.0f);
                }
            }
        }
        else {
            player->vel.y -= 1.6666666666666667;
            if (player->vel.y < 0.0) {
                if (player->pos.y <= floorY || ground != NULL) {
                    M771PlayerMotSet(player, param->mot[2], 1.0f);
                    player->unk1CC = 1;
                    player->motWait = 1;
                    if (player->fc) {
                        work = (M771_PLAYERWORK *)player;
                        omVibrate(work->playerNo, 20, 20, 0);
                    }
                    if (!player->fc) {
                        pos = player->pos;
                        pos.y += 10.0;
                        CharEffectDustCreate(-1, 1.0f, &pos);
                    }
                    player->vel.x = player->vel.y = player->vel.z = 0.0f;
                    player->unk1D4 = 0;
                }
            }
        }
    }
}

void fn_1_8AE4(M771_COL *col, M771_COL *other)
{
}

void fn_1_8AE8(M771_PLAYER *player)
{
    if (player->timer2 > 0) {
        player->timer2--;
    }
}

static inline s32 M771PlayerJumpCalc(M771_PLAYER *player, HuVecF *target, HuVecF *vel)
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
    return fn_1_57F8(&player->pos, target, -player->param.grav, 1200.0f, vel);
}

void fn_1_8B04(M771_PLAYER *player)
{
    float *chance;
    float range;
    float dir;
    float angle;
    float x;
    float z;
    float dist;
    float centerAngle;
    HuVecF target;
    chance = lbl_1_data_2FC.chance[player->comDif];
    range = 200.0 + 800.0 * chance[1];
    dir = fn_1_E25C(-1, &player->pos, player->rot.y, 180.0f, range, &target);
    angle = fn_1_549C(&player->pos, &target);
    x = player->pos.x;
    z = player->pos.z;
    dist = sqrtf(x * x + z * z);
    centerAngle = 180.0 * (atan2(-player->pos.x, -player->pos.z) / M_PI);
    switch (player->comMode) {
        case 0:
            player->comMode++;
            player->comDir = player->comAngle = player->rot.y;
            player->comMag = player->comCurMag = 0.0f;
        case 1:
            player->comMode++;
            player->comTime = 60.0 + (s32)(60.0 * M771_RANDF());
            player->comDist = 410.0f;
            player->comDist -= 75.0 * chance[0];
            range = 100.0 * chance[0];
            player->comDist -= range * M771_RANDF();
            range = 1.0 - chance[1];
            player->comOfs = range * M771_RANDS();
            player->comRate = 0.0f;
            player->comRate += 0.1 * chance[1];
            range = 0.15 * chance[1];
            player->comRate += range * M771_RANDF();
        case 2:
            if (player->unk1C4 == 0) {
                player->comMode++;
                player->comMag = 0.0f;
                break;
            }
            angle += 20.0 * player->comOfs;
            if (dist < player->comDist) {
                player->comDir = angle;
                player->comMag = 1.0f;
            }
            else {
                player->comDir = fn_1_52CC(centerAngle, angle, player->comRate);
                player->comMag = 1.0f;
            }
            if (--player->comTime <= 0) {
                player->comMode--;
            }
            break;
    }
    player->comAngle = fn_1_52CC(player->comAngle, player->comDir, 0.4 * chance[2]);
    player->comCurMag += chance[2] * (0.4 * (player->comMag - player->comCurMag));
    player->stickAngle = player->comAngle;
    player->stickMag = player->comCurMag;
}

void fn_1_9124(M771_PLAYER *player)
{
    player->btnDown = 0;
    player->btn = 0;
    player->stickAngle = 0.0f;
    player->stickMag = 0.0f;
}

void fn_1_9158(M771_PLAYER *player, s32 mdlId)
{
    float y;
    player->rot.y = fmodf(player->rot.y, 360);
    if (player->rot.y < 0.0) {
        player->rot.y += 360.0;
    }
    fn_1_92AC(player);
    y = player->pos.y - player->col.u.actor.radius;
    Hu3DModelPosSet(mdlId, player->pos.x, y, player->pos.z);
    Hu3DModelRotSetV(mdlId, &player->rot);
    Hu3DModelScaleSet(mdlId, 1.0f, player->scaleY, 1.0f);
    player->motTime++;
}

void fn_1_9288(M771_PLAYER *player)
{
    player->unk1E8 = 0.0f;
    player->scaleY = 1.0f;
}

void fn_1_92AC(M771_PLAYER *player)
{
}

void fn_1_92B0(M771_PLAYER *player)
{
    HuVecF pos;
    HuVecF rot;
    if (player->unk1C4 = fn_1_E088(player->no, &pos, &rot)) {
        player->pos = pos;
        player->pos.y += player->col.u.actor.radius;
        player->rot.y = rot.y;
        fn_1_E04C(player->no, player->stickAngle, player->stickMag);
    }
}

M771_PLAYER *fn_1_9334(s32 no, M771_PLAYER *self, HuVecF *pos, float dir, float range, float maxDist, s32 nearest)
{
    M771_PLAYER *nearPlayer;
    M771_PLAYER *farPlayer;
    float nearDist;
    float farDist;
    s32 i;
    M771_PLAYER *player;
    float dx;
    float dz;
    float dist;
    nearPlayer = NULL;
    farPlayer = NULL;
    nearDist = 100000.0f;
    farDist = 0.0f;
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_32C[i];
        if (player == NULL || player == self) {
            continue;
        }
        if (no != -1 && player->no != no) {
            continue;
        }
        if (!player->unk1C4) {
            continue;
        }
        dx = player->pos.x - pos->x;
        dz = player->pos.z - pos->z;
        if (range < 180.0) {
            dist = 180.0 * (atan2(dx, dz) / M_PI);
            dist = fmodf(dist - dir, 360.0);
            if (dist < 0.0f) {
                dist += 360.0f;
            }
            if (dist > range && dist < 360.0f - range) {
                continue;
            }
        }
        dist = sqrtf(dx * dx + dz * dz);
        if (dist > maxDist) {
            continue;
        }
        if (dist < nearDist) {
            nearDist = dist;
            nearPlayer = player;
        }
        if (dist > farDist) {
            farDist = dist;
            farPlayer = player;
        }
    }
    if (nearest) {
        return nearPlayer;
    }
    else {
        return farPlayer;
    }
}

void fn_1_9698(void)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        omVibrate(i, 12, 4, 4);
    }
}
