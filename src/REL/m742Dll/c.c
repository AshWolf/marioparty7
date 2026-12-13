#include "REL/nomath.h"
#include "REL/m742Dll.h"
#include "game/audio.h"
#include "game/hsfex.h"
#include "game/charman.h"
#include "game/gamework.h"
#include "game/mg/seqman.h"
#include "game/pad.h"
#include "game/frand.h"
#include "humath.h"

typedef struct M742MotTbl_s {
    u16 motNo;
    float shift;
    u32 attr;
} M742_MOTTBL;

/* main.c */
void fn_1_E38(u32 bit, float x, float y, float z, float radius);
void fn_1_F5C(u32 bit, float x, float y, float z, float radius);
s32 fn_1_2134(s32 no);
s32 fn_1_2184(void);
u32 fn_1_2194(u32 no);
u32 fn_1_21B0(u32 no);
u32 fn_1_23F4(u32 camBit, HuVecF *pos, HuVecF *ofs, float sx, float sy, float sz);
s32 fn_1_2614(u32 no);
void fn_1_26D0(u32 no, s32 a, s32 b);
void fn_1_2700(u32 no);
s32 fn_1_2720(void);
/* b.c */
s32 fn_1_4F78(HuVecF *pos);
s32 fn_1_5198(HuVecF *pos);
void fn_1_60B0(s32 seNo, s32 seId, HuVecF *pos, s32 panOn, s32 volOn);
s32 fn_1_6250(s32 dataNum);
float fn_1_6468(float a, float b, float t);
float fn_1_6584(float a, float b);
float fn_1_6638(HuVecF *a, HuVecF *b);
float fn_1_67D0(HuVecF *a, HuVecF *b);
/* d.c */
void fn_1_ED18(s32 no, HuVecF *pos, HuVecF *dir);

/* c.c */
void fn_1_6D00(OMOBJMAN *objman);
void fn_1_6EE8(void);
void fn_1_6F0C(OMOBJ *obj);
void fn_1_6F5C(OMOBJ *obj);
void fn_1_700C(OMOBJ *obj);
void fn_1_713C(M742_PLAYER *player);
void fn_1_7140(M742_PLAYER *player);
void fn_1_7224(OMOBJ *obj);
void fn_1_7854(OMOBJ *obj);
s32 fn_1_799C(M742_PLAYER *player);
s32 fn_1_7A34(M742_PLAYER *player);
s32 fn_1_7E94(M742_PLAYER *player);
s32 fn_1_808C(M742_PLAYER *player);
void fn_1_81A4(OMOBJ *obj);
void fn_1_875C(OMOBJ *obj, s32 seNo);
void fn_1_87D0(OMOBJ *obj);
void fn_1_88B8(M742_PLAYER *player);
void fn_1_88D4(M742_PLAYER *player, s32 motNo, float speed);
void fn_1_88E0(M742_PLAYER *player, s32 motNo, float speed);
void fn_1_892C(OMOBJ *obj);
void fn_1_8994(OMOBJ *obj, s32 motNo);
s32 fn_1_8B30(OMOBJ *obj);
void fn_1_8BBC(M742_PLAYER *player);
void fn_1_9148(M742_PLAYER *player);
s32 fn_1_958C(M742_COL *col, M742_COL *other);
s32 fn_1_A26C(HuVecF *pos);
s32 fn_1_A2B4(HuVecF *pos);
void fn_1_A2DC(HuVecF *pos, HuVecF *out, s32 fwd, u32 no);
void fn_1_A3B0(HuVecF *pos, HuVecF *out, s32 fwd, u32 no);
s32 fn_1_A520(M742_PLAYER *player);
float fn_1_A5C0(M742_PLAYER *player, HuVecF *target);
s32 fn_1_A660(M742_PLAYER *player);
M742_PLAYER *fn_1_ABC4(u32 no, M742_PLAYER *self, HuVecF *pos, float dir, float range, float maxDist, s32 nearest);
void fn_1_96B4(M742_PLAYER *player);
s32 fn_1_A804(M742_PLAYER *player);
void fn_1_A9D8(M742_PLAYER *player);
void fn_1_AA0C(M742_PLAYER *player, s32 mdlId);
s32 fn_1_AF18(u32 no);

extern s32 lbl_1_bss_640;
extern M742_PLAYER *lbl_1_bss_644[4];
extern OMOBJ *lbl_1_bss_654[4];
extern OMOBJ *lbl_1_bss_664;

u32 lbl_1_data_168[8] = { 0xB00000, 0xB00001, 0xB00002, 0xAA0053, 0xB00003, 0xB00004, 0xB00006, 0xAA0031 };
M742_MOTTBL lbl_1_data_188[8] = {
    { 0, 0.2f, 0x40000001 },
    { 1, 0.2f, 0x40000001 },
    { 2, 0.2f, 0x40000001 },
    { 3, 0.2f, 0x40000001 },
    { 4, 0.2f, 0 },
    { 5, 0.2f, 0 },
    { 6, 0.2f, 0 },
    { 7, 0.2f, 0 },
};
HuVecF lbl_1_data_1E8[4] = {
    { -200.0f, 0.0f, 2800.0f },
    { 200.0f, 0.0f, 2800.0f },
    { -200.0f, 0.0f, 2800.0f },
    { 200.0f, 0.0f, 2800.0f },
};
float lbl_1_data_218[4] = { 180.0f, 180.0f, 180.0f, 180.0f };
HuVecF lbl_1_data_228[4] = {
    { -250.0f, 0.0f, -5050.0f },
    { 250.0f, 0.0f, -5050.0f },
    { -250.0f, 0.0f, -5050.0f },
    { 250.0f, 0.0f, -5050.0f },
};
HuVecF lbl_1_data_258[4] = {
    { -110.0f, 0.0f, -5050.0f },
    { 110.0f, 0.0f, -5050.0f },
    { -110.0f, 0.0f, -5050.0f },
    { 110.0f, 0.0f, -5050.0f },
};
float lbl_1_data_288[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
M742_PLAYERPARAM lbl_1_data_298 = {
    50.0f, 200.0f, 10.0f, 20.833334f, -1.5f, 1.0f, 0.5f, 1.25f, 1.0f, 0,
    { { 1, 2.0f }, { 2, 1.0f } }, 3, { { 3, 2.0f }, { 3, 1.0f } }, { 4, 5, 6, 7 }, { 80.0f, 20.0f }
};
M742_CHARPARAM lbl_1_data_2FC[3] = {
    { 2, { 120.0f, 25.0f } },
    { 5, { 120.0f, 25.0f } },
    { -1, { 0.0f, 0.0f } },
};
HuVecF lbl_1_data_320 = { 0.0f, 80.0f, 0.0f };
float lbl_1_data_32C[4][4] = {
    { 0.7f, 0.05f, 0.05f, 0.15f },
    { 0.75f, 0.3f, 0.3f, 0.4f },
    { 0.8f, 0.8f, 0.7f, 0.7f },
    { 0.9f, 0.99f, 0.9f, 0.98f },
};

static inline float M742Absf(float x)
{
    return (float)fabs(x);
}

static inline double M742Absf2(float x)
{
    return fabs(x);
}

static inline double M742Absd(double x)
{
    return fabs(x);
}

void fn_1_6D00(OMOBJMAN *objman)
{
    s32 grp[4];
    s32 cnt[2] = { 0, 0 };
    s32 num[2] = { 0, 0 };
    OMOBJ *obj;
    s32 i;
    s32 g;
    s32 flag;
    flag = 0;
    lbl_1_bss_664 = omAddObjEx(objman, 14, 0, 0, -1, fn_1_6F5C);
    fn_1_6F0C(lbl_1_bss_664);
    for (i = 0; i < 4; i++) {
        g = grp[i] = GwPlayerConf[i].grpNo;
        if (g >= 2) {
            flag = 1;
        }
        else {
            cnt[g]++;
        }
    }
    if (cnt[0] != 2 || cnt[1] != 2) {
        flag = 1;
    }
    if (flag) {
        for (i = 0; i < 4; i++) {
            grp[i] = i >> 1;
        }
    }
    omMakeGroupEx(objman, 0, 4);
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_654[i] = omAddObjEx(objman, 10, 2, 8, 0, fn_1_7224);
        obj->work[0] = i;
        g = grp[i];
        obj->work[1] = g;
        obj->work[2] = num[g]++;
        fn_1_26D0(i, g, GwPlayerConf[i].charNo);
    }
}

void fn_1_6EE8(void)
{
    CharModelKill(-1);
}

void fn_1_6F0C(OMOBJ *obj)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_644[i] = NULL;
    }
    lbl_1_bss_640 = 0;
}

void fn_1_6F5C(OMOBJ *obj)
{
    M742_PLAYER *player;
    s32 i;
    if (!lbl_1_bss_640) {
        fn_1_700C(obj);
        lbl_1_bss_640 = 1;
    }
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_644[i];
        if (player != NULL) {
            fn_1_713C(player);
            if (player->timer > 0) {
                player->timer--;
            }
        }
    }
}

void fn_1_700C(OMOBJ *obj)
{
    M742_PLAYER *pair[2][2];
    s32 i;
    M742_PLAYER *player;
    s32 j;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            pair[i][j] = NULL;
        }
    }
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_644[i];
        if (player != NULL && player->side < 2) {
            pair[player->no & 1][player->side] = player;
        }
    }
    for (i = 0; i < 2; i++) {
        player = pair[i][0];
        if (player != NULL) {
            player->partner = pair[i][1];
        }
        player = pair[i][1];
        if (player != NULL) {
            player->partner = pair[i][0];
        }
    }
}

void fn_1_713C(M742_PLAYER *player)
{
}

void fn_1_7140(M742_PLAYER *player)
{
    s32 i;
    s32 idx;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_644[i] == NULL) {
            lbl_1_bss_644[i] = player;
            idx = player->idx;
            player->pos = lbl_1_data_1E8[idx];
            player->pos.y += player->col[0].col.u.actor.radius;
            player->vel.x = player->vel.y = player->vel.z = 0.0f;
            player->rot.y = lbl_1_data_218[idx];
            player->unk380 = 1.0f;
            break;
        }
    }
}

static inline void M742PlayerAdd(M742_PLAYER *player)
{
    s32 i;
    s32 idx;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_644[i] == NULL) {
            lbl_1_bss_644[i] = player;
            idx = player->idx;
            player->pos = lbl_1_data_1E8[idx];
            player->pos.y += player->col[0].col.u.actor.radius;
            player->vel.x = player->vel.y = player->vel.z = 0.0f;
            player->rot.y = lbl_1_data_218[idx];
            player->unk380 = 1.0f;
            break;
        }
    }
}

void fn_1_7224(OMOBJ *obj)
{
    M742_COL *col;
    M742_PLAYER *player;
    M742_COLPARAM *colParam;
    M742_PLAYERWORK *work;
    M742_PLAYERPARAM *param;
    M742_CHARPARAM *entry;
    s32 playerNo;
    s32 shadowId;
    s32 i;
    u32 charNo;
    s32 mdlId;
    u32 no;
    u32 idx;
    s32 motId;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M742_PLAYERWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M742_PLAYERWORK));
    obj->stat |= 0x100;
    player = &work->player;
    playerNo = work->playerNo = obj->work[0];
    charNo = work->charNo = GwPlayerConf[playerNo].charNo;
    no = player->no = obj->work[1];
    idx = player->idx = obj->work[2];
    player->side = idx & 1;
    player->fc = 1;
    player->camBit = fn_1_2194(no);
    player->com = GwPlayerConf[playerNo].type;
    player->comDif = GwPlayerConf[playerNo].comDif & 3;
    player->comMode = 0;
    mdlId = CharModelCreate(charNo, 4);
    obj->mdlId[0] = mdlId;
    Hu3DModelCameraSet(mdlId, player->camBit);
    Hu3DModelLayerSet(mdlId, 4);
    Hu3DModelShadowSet(mdlId);
    Hu3DModelShadowDispOff(mdlId);
    CharEffectLayerSet(5);
    for (i = 0; i < 8; i++) {
        motId = CharMotionCreate(charNo, lbl_1_data_168[i]);
        obj->mtnId[i] = motId;
    }
    CharMotionDataClose(charNo);
    player->motNo = -1;
    fn_1_8994(obj, 0);
    shadowId = fn_1_6250(0x780004);
    obj->mdlId[1] = shadowId;
    Hu3DModelCameraSet(shadowId, player->camBit);
    Hu3DModelLayerSet(shadowId, 4);
    Hu3DModelShadowSet(shadowId);
    Hu3DModelAttrSet(shadowId, 8);
    Hu3DModelScaleSet(shadowId, 0.9f, 0.1f, 0.9f);
    Hu3DModelTPLvlSet(shadowId, 0.9f);
    player->unk34C = 1;
    param = &player->param;
    *param = lbl_1_data_298;
    entry = lbl_1_data_2FC;
    param->height = CharModelHeightGet(charNo);
    for (; entry->charNo >= 0; entry++) {
        if (entry->charNo == charNo) {
            param->sub = entry->sub;
            break;
        }
    }
    col = &player->col[0].col;
    col->flags = 0;
    col->mask = fn_1_21B0(no) | 0x10 | 0x40 | 0x100;
    col->id = 0;
    col->no = playerNo;
    col->type = 0;
    col->user = obj;
    col->owner = obj;
    col->func = (void (*)(void *))fn_1_87D0;
    col->u.actor.hook = (M742_COLHOOK)fn_1_958C;
    col->u.actor.pos = &player->pos;
    col->u.actor.vel = &player->vel;
    col->u.actor.radius = 60.0f;
    col->u.actor.unk4C = 0.0f;
    col->u.actor.height = param->height;
    col->u.actor.weight = 1.0f;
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
    fn_1_11FCC(col);
    player->subOfs[0] = 60.0f;
    col = &player->col[1].col;
    col->flags = 0;
    col->mask = fn_1_21B0(no) | 0x100;
    col->id = 0;
    col->no = playerNo;
    col->type = 0;
    col->user = obj;
    col->owner = obj;
    col->u.actor.hook = (M742_COLHOOK)fn_1_958C;
    col->u.actor.pos = &player->subPos[0];
    col->u.actor.vel = NULL;
    col->u.actor.radius = player->param.sub.radius;
    col->u.actor.weight = 1.0f;
    fn_1_11FCC(col);
    player->subOfs[1] = -60.0f;
    col = &player->col[2].col;
    col->flags = 0;
    col->mask = fn_1_21B0(no) | 0x100;
    col->id = 0;
    col->no = playerNo;
    col->type = 0;
    col->user = obj;
    col->owner = obj;
    col->u.actor.hook = (M742_COLHOOK)fn_1_958C;
    col->u.actor.pos = &player->subPos[1];
    col->u.actor.vel = NULL;
    col->u.actor.radius = player->param.sub.radius;
    col->u.actor.weight = 1.0f;
    fn_1_11FCC(col);
    M742PlayerAdd(player);
    player->col[0].col.u.actor.oldPos = player->pos;
    player->subPos[0] = player->pos;
    player->col[1].col.u.actor.oldPos = player->pos;
    player->subPos[1] = player->pos;
    player->col[2].col.u.actor.oldPos = player->pos;
    work->mode = 0;
    work->unk40C = 1;
    player->unk38C = player->unk390 = -1;
    obj->objFunc = fn_1_7854;
}

void fn_1_7854(OMOBJ *obj)
{
    M742_PLAYERWORK *work;
    M742_PLAYER *player;
    work = obj->data;
    player = &work->player;
    player->col[0].col.u.actor.weight = 1.0f;
    fn_1_A9D8(player);
    fn_1_88B8(player);
    switch (work->mode) {
        case 0:
            if (fn_1_799C(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 1:
            if (fn_1_7A34(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 2:
            if (fn_1_7E94(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 3:
            if (fn_1_808C(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
    }
    fn_1_892C(obj);
    PSVECAdd(&player->pos, &player->vel, &player->pos);
    fn_1_81A4(obj);
}

s32 fn_1_799C(M742_PLAYER *player)
{
    s32 done;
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
            player->col[0].col.flags |= 1;
        default:
            done = 1;
            break;
    }
    return done;
}

s32 fn_1_7A34(M742_PLAYER *player)
{
    s32 padNo;
    M742_PLAYERPARAM *param;
    s32 done;
    M742_PLAYERWORK *work;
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
                fn_1_96B4(player);
            }
            else if (player->fc) {
                work = (M742_PLAYERWORK *)player;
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
            fn_1_88D4(player, param->motIdle, 1.0f);
        default:
            player->unk33C = 0;
            done = 1;
            break;
    }
    fn_1_8BBC(player);
    fn_1_9148(player);
    return done;
}

s32 fn_1_7E94(M742_PLAYER *player)
{
    M742_PLAYERPARAM *param;
    s32 done;
    s32 idx;
    M742_PLAYERWORK *work;
    param = &player->param;
    done = 0;
    switch (player->mode) {
        case 0:
            player->mode++;
            player->time = 0;
            player->timer = 6000;
        case 1:
            fn_1_8BBC(player);
            fn_1_9148(player);
            if (!fn_1_2184()) {
                break;
            }
            player->mode++;
            player->time = 0;
            idx = player->idx;
            if (fn_1_2614(0)) {
                player->pos = lbl_1_data_228[idx];
            }
            else {
                player->pos = lbl_1_data_258[idx];
            }
            player->pos.y += player->col[0].col.u.actor.radius;
            player->vel.x = player->vel.y = player->vel.z = 0.0f;
            player->rot.y = lbl_1_data_288[idx];
            player->col[0].col.flags = 0;
            player->col[0].col.u.actor.colOn = 0;
            player->col[0].col.u.actor.param.unk2C = 0;
            player->unk33C = 0;
            player->unk334 = 0;
            fn_1_88D4(player, param->motIdle, 1.0f);
            player->unk34C = 0;
            player->unk38C = 2;
            if (player->fc) {
                work = (M742_PLAYERWORK *)player;
                fn_1_2700(work->playerNo);
            }
        case 2:
            if (MgSeqModeGet() != 8 || !fn_1_2720()) {
                break;
            }
            player->mode++;
            player->time = 0;
            player->unk33C = 0;
        default:
            done = 1;
            break;
    }
    return done;
}

s32 fn_1_808C(M742_PLAYER *player)
{
    M742_PLAYERPARAM *param;
    M742_PLAYERWORK *work;
    s32 done;
    param = &player->param;
    done = 0;
    switch (player->mode) {
        case 0:
            if (fn_1_2614(player->no) > 0) {
                fn_1_88D4(player, param->mot[2], 1.0f);
            }
            else {
                fn_1_88D4(player, param->mot[3], 1.0f);
            }
            if (player->fc) {
                work = (M742_PLAYERWORK *)player;
                work->unk40C = 0;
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

void fn_1_81A4(OMOBJ *obj)
{
    M742_PLAYERWORK *work;
    M742_PLAYER *player;
    M742_PLAYER *partner;
    s32 mdlId;
    s32 inside;
    float ofsL;
    float ofsR;
    float dist;
    float angleA;
    float angleB;
    HuVecF target;
    HuVecF stage;
    work = obj->data;
    player = &work->player;
    partner = player->partner;
    mdlId = obj->mdlId[0];
    work->unk408++;
    if (((u32)player->unk350 & 0x40000001) && CharMotionShiftIDGet(work->charNo) < 0) {
        CharModelAttrSet(work->charNo, 0x40000001);
        player->unk350 &= ~0x40000001;
    }
    if (player->unk334 && fn_1_8B30(obj)) {
        player->unk334 = 0;
    }
    CharModelVoicePanSet(work->charNo, fn_1_4F78(&player->pos));
    if (work->unk40C) {
        CharModelVoiceVolSet(work->charNo, fn_1_5198(&player->pos));
    }
    if (player->unk38C != player->unk390) {
        CharModelStepSet(work->charNo, player->unk38C);
        player->unk390 = player->unk38C;
    }
    dist = 40.0f;
    ofsL = 60.0f;
    ofsR = -60.0f;
    if (partner->unk388 > 0) {
        fn_1_ED18(player->no, &stage, NULL);
        angleA = fn_1_6638(&stage, &player->pos);
        angleB = fn_1_6638(&stage, &partner->pos);
        if (fn_1_6584(angleA, angleB) < 0.0) {
            ofsL += 40.0;
            ofsR += 20.0;
        }
        else {
            ofsL -= 20.0;
            ofsR -= 40.0;
        }
    }
    player->subOfs[0] = fn_1_6468(player->subOfs[0], ofsL, 0.1f);
    player->subOfs[1] = fn_1_6468(player->subOfs[1], ofsR, 0.1f);
    inside = fn_1_A804(player);
    if (inside) {
        player->rot.y = fmodf(player->rot.y, 360.0);
        if (player->rot.y < 0.0) {
            player->rot.y += 360.0;
        }
        if (player->rot.y < 90.0) {
            inside = 0;
        }
        if (player->rot.y > 270.0) {
            inside = 0;
        }
    }
    if (inside) {
        player->col[1].col.flags = player->col[0].col.flags | 2;
        player->col[2].col.flags = player->col[0].col.flags | 2;
        ofsL = player->rot.y + player->subOfs[0];
        target.x = player->pos.x + dist * sin(M_PI * ofsL / 180.0);
        target.y = player->pos.y + player->param.sub.unk0;
        target.z = player->pos.z + dist * cos(M_PI * ofsL / 180.0);
        fn_1_693C(&player->subPos[0], &target, 0.25f, &player->subPos[0]);
        ofsR = player->rot.y + player->subOfs[1];
        target.x = player->pos.x + dist * sin(M_PI * ofsR / 180.0);
        target.y = player->pos.y + player->param.sub.unk0;
        target.z = player->pos.z + dist * cos(M_PI * ofsR / 180.0);
        fn_1_693C(&player->subPos[1], &target, 0.25f, &player->subPos[1]);
    }
    else {
        player->col[1].col.flags = 0;
        player->col[2].col.flags = 0;
        player->subPos[0] = player->pos;
        player->subPos[1] = player->pos;
    }
    if (player->unk344) {
        player->unk388 = 4;
    }
    if (player->unk388 > 0) {
        player->unk388--;
    }
    player->col[0].col.u.actor.unk64 = M742Absf2(player->pos.x) < 250.0;
    player->unk358 = 0;
    player->unk344 = 0;
    player->unk348 = 0;
}

void fn_1_875C(OMOBJ *obj, s32 seNo)
{
    M742_PLAYERWORK *work;
    M742_PLAYER *player;
    s32 id;
    work = obj->data;
    player = &work->player;
    id = CharFXPlayPan(work->charNo, seNo, fn_1_4F78(&player->pos));
    fn_1_60B0(seNo, id, &player->pos, 1, 0);
}

void fn_1_87D0(OMOBJ *obj)
{
    M742_PLAYER *player;
    s32 mdlId;
    s32 shadowId;
    M742_PLAYERWORK *work;
    u32 camBit;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    shadowId = obj->mdlId[1];
    camBit = fn_1_23F4(player->camBit, &player->pos, &lbl_1_data_320, 200.0f, 200.0f, 200.0f);
    Hu3DModelCameraSet(mdlId, camBit);
    fn_1_AA0C(player, mdlId);
    Hu3DModelPosSet(shadowId, player->pos.x, player->pos.y - player->col[0].col.u.actor.radius, player->pos.z);
    if (player->unk34C) {
        Hu3DModelShadowDispOff(mdlId);
        Hu3DModelShadowDispOn(shadowId);
    }
    else {
        Hu3DModelShadowDispOn(mdlId);
        Hu3DModelShadowDispOff(shadowId);
    }
}

void fn_1_88B8(M742_PLAYER *player)
{
    player->motReq = -1;
    player->motSpeed = 1.0f;
}

void fn_1_88D4(M742_PLAYER *player, s32 motNo, float speed)
{
    player->motReq = motNo;
    player->motSpeed = speed;
}

void fn_1_88E0(M742_PLAYER *player, s32 motNo, float speed)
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

void fn_1_892C(OMOBJ *obj)
{
    M742_PLAYERWORK *work;
    M742_PLAYER *player;
    work = obj->data;
    player = &work->player;
    if (player->motReq != -1) {
        fn_1_8994(obj, player->motReq);
        Hu3DMotionSpeedSet(obj->mdlId[0], player->motSpeed);
    }
}

void fn_1_8994(OMOBJ *obj, s32 motNo)
{
    M742_PLAYERWORK *work;
    M742_PLAYER *player;
    s32 motId;
    s32 mdlId;
    float shift;
    u32 attr;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    if (motNo == -1) {
        player->motNo = -1;
        player->unk334 = 0;
    }
    else if (player->motNo != motNo && motNo < 8) {
        if (player->motNo < 0 || fn_1_2134(0)) {
            shift = 0.0f;
        }
        else {
            shift = 60.0f * lbl_1_data_188[motNo].shift;
        }
        player->motNo = motNo;
        player->motTime = 0;
        motId = obj->mtnId[lbl_1_data_188[motNo].motNo];
        if (motId == -1) {
            player->motNo = -1;
            player->unk334 = 0;
        }
        attr = lbl_1_data_188[motNo].attr;
        player->unk350 = attr;
        attr &= ~0x40000001;
        CharMotionShiftSet(work->charNo, motId, 0.0f, shift, attr);
        CharMotionSpeedSet(work->charNo, 1.0f);
        if (attr & 0x40000004) {
            Hu3DMotionTimeSet(mdlId, Hu3DMotionMotionMaxTimeGet(motId));
        }
    }
}

s32 fn_1_8B30(OMOBJ *obj)
{
    M742_PLAYERWORK *work;
    M742_PLAYER *player;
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

static inline void M742MotSet(M742_PLAYER *player, s32 motNo, float speed)
{
    player->motReq = motNo;
    player->motSpeed = speed;
}

static inline void M742MotSetClamp(M742_PLAYER *player, s32 motNo, float speed)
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

void fn_1_8BBC(M742_PLAYER *player)
{
    M742_PLAYERPARAM *param;
    float mag;
    float speed;
    float walkSpeed;
    float runSpeed;
    float vx;
    float vz;
    float dist;
    float angle;
    float diff;
    s32 motIdle;
    s32 motWalk;
    s32 motRun;
    s32 wait;
    HuVecF stage;
    param = &player->param;
    mag = player->stickMag * player->unk380;
    if (player->unk33C) {
        return;
    }
    if (player->unk340) {
        if (mag > 0.05f && !player->unk338) {
            player->rot.y = fn_1_6468(player->rot.y, player->stickAngle, 0.5f);
        }
        return;
    }
    if (mag < 0.05 && player->unk388 > 0) {
        player->unk384++;
    }
    else {
        player->unk384 = 0;
    }
    if (player->unk384 < 60.0 && player->unk388 > 0) {
        fn_1_ED18(player->no, &stage, NULL);
        angle = fn_1_6638(&player->pos, &stage);
        dist = fn_1_67D0(&player->pos, &stage);
        if (dist < 20.0 + (150.0 + player->col[0].col.u.actor.radius)) {
            diff = fn_1_6584(player->rot.y, angle);
            if (M742Absf(diff) < 70.0 && fn_1_A804(player)) {
                player->unk344 = 1;
            }
        }
    }
    if (!player->unk388) {
        walkSpeed = param->move[0].speed;
        runSpeed = param->move[1].speed;
        motIdle = param->motIdle;
        motWalk = param->move[0].mot;
        motRun = param->move[1].mot;
    }
    else {
        if (!player->partner->unk388) {
            mag *= 0.25;
        }
        else {
            mag *= 0.5;
        }
        if (fn_1_A520(player)) {
            mag *= 0.5;
        }
        walkSpeed = param->move2[0].speed;
        runSpeed = param->move2[1].speed;
        motIdle = param->motIdle2;
        motWalk = param->move2[0].mot;
        motRun = param->move2[1].mot;
    }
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
    wait = player->unk334;
    if (player->motNo == param->mot[1]) {
        wait = 0;
    }
    if (mag >= 0.05 && !player->timer) {
        player->unk334 = 0;
        speed = mag * param->unk8;
        vx = speed * sin(M_PI * player->stickAngle / 180.0);
        vz = speed * cos(M_PI * player->stickAngle / 180.0);
        player->vel.x += 0.5 * (vx - player->vel.x);
        player->vel.z += 0.5 * (vz - player->vel.z);
        if (!player->unk338) {
            player->rot.y = fn_1_6468(player->rot.y, player->stickAngle, 0.5f);
        }
        if (!wait) {
            if (mag < (player->motNo == motRun ? 0.45 : 0.5)) {
                M742MotSetClamp(player, motWalk, mag * walkSpeed);
            }
            else {
                M742MotSetClamp(player, motRun, mag * runSpeed);
            }
        }
    }
    else {
        if (!wait) {
            M742MotSet(player, motIdle, 1.0f);
        }
        player->vel.x = player->vel.z = 0.0f;
    }
}

void fn_1_9148(M742_PLAYER *player)
{
    M742_PLAYERPARAM *param;
    s32 lock;
    void *ground;
    float speed;
    float angle;
    float rate;
    float vx;
    float vz;
    param = &player->param;
    ground = player->col[0].col.u.actor.ground;
    lock = 0;
    if (MgSeqModeGet() != 5) {
        lock = 1;
    }
    if (player->unk33C) {
        lock = 1;
    }
    if (player->timer > 0) {
        lock = 1;
    }
    speed = 0.7 * (player->stickMag * param->unk8);
    speed *= player->unk380;
    angle = player->stickAngle;
    if (!player->unk340) {
        if (!player->unk340) {
            player->vel.y = param->grav;
            if (player->pos.y <= -1000.0 + player->col[0].col.u.actor.radius) {
                player->pos.y = -1000.0 + player->col[0].col.u.actor.radius;
            }
            else if (ground == NULL) {
                player->vel.y = 5.0 * param->grav;
                player->unk340 = 1;
                M742MotSet(player, param->mot[0], 1.0f);
            }
        }
    }
    else {
        if (lock) {
            if (player->pos.y > -1000.0 + player->col[0].col.u.actor.radius) {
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
            rate = player->stickMag;
            player->vel.x += rate * (vx - player->vel.x);
            player->vel.z += rate * (vz - player->vel.z);
            player->vel.x *= 0.98;
            player->vel.z *= 0.98;
            if (player->pos.y > -1000.0) {
                if ((player->btn & 0x100) && player->vel.y >= 0.0f) {
                    player->vel.y += 0.55 * param->grav;
                }
                else {
                    player->vel.y += param->grav;
                }
            }
        }
        if (player->vel.y < 0.0f) {
            if (player->pos.y <= -1000.0 + player->col[0].col.u.actor.radius || ground != NULL) {
                if (player->pos.y < -1000.0 + player->col[0].col.u.actor.radius) {
                    player->pos.y = -1000.0 + player->col[0].col.u.actor.radius;
                }
                player->vel.x = player->vel.z = 0.0f;
                player->vel.y = param->grav;
                player->unk340 = 0;
                if (player->unk380 != 0.0f) {
                    M742MotSet(player, param->mot[1], 1.0f);
                    player->unk334 = 1;
                }
            }
        }
    }
}

s32 fn_1_958C(M742_COL *col, M742_COL *other)
{
    OMOBJ *obj;
    M742_PLAYERWORK *work;
    M742_PLAYER *player;
    float angle;
    float diff;
    obj = col->user;
    work = obj->data;
    player = &work->player;
    if (other->type == 0 && other->id == 1) {
        angle = fn_1_6638(&player->pos, other->u.actor.pos);
        diff = fn_1_6584(player->rot.y, angle);
        if (M742Absf(diff) < 60.0) {
            player->unk344 = 1;
        }
    }
    if (other->type == 11) {
        if (other->id == 6) {
            player->unk348 = 1;
        }
        if (other->id == 5) {
            player->unk38C = 2;
        }
    }
    if (other->type == 12) {
        player->unk38C = 1;
    }
    return 1;
}
#define M742_FRAND ((1.0 / 65536.0) * (float)(s32)(frand() & 0xFFFF))

void fn_1_96B4(M742_PLAYER *player)
{
    float rate;
    float diff;
    float angle;
    float mag;
    float targetAngle;
    float dist;
    float moveAngle;
    float limit;
    float delta;
    float step;
    float partnerAngle;
    float partnerDist;
    float *tbl;
    M742_PLAYER *partner;
    s32 flag;
    HuVecF pos;
    HuVecF target;
    HuVecF tmp;
    HuVecF dir;

    tbl = lbl_1_data_32C[player->comDif];
    partner = player->partner;
    flag = 0;
    angle = 0.0f;
    mag = 1.0f;
    if (partner->com == 0 && player->pos.z < -3500.0) {
        flag = 1;
    }
    fn_1_ED18(player->no, &pos, &dir);
    pos.y -= 145.0;
    switch (player->comMode) {
        case 0:
            player->comMode++;
            player->unk330 = 180.0f;
            player->unk32C = 100.0 * M742_FRAND;
        case 1:
            if (player->unk348 != 0) {
                diff = player->pos.z - pos.z;
                if (fabs(diff) > 250.0) {
                    player->comMode = 7;
                    break;
                }
            }
            if (fn_1_A520(player) == 0 && flag == 0) {
                rate = 1.0 - tbl[3];
                player->unk32C += rate * M742_FRAND;
                if (player->unk32C > 300.0) {
                    player->comMode++;
                    rate = 1.0 - tbl[2];
                    player->unk324 = 72.0 * rate + 30.0 * (rate * M742_FRAND);
                    player->unk32C = 30.0 * M742_FRAND;
                    mag = 0.0f;
                    break;
                }
            }
            fn_1_A3B0(&pos, &target, 1, player->comDif);
            targetAngle = fn_1_6638(&pos, &target);
            dist = 100.0f;
            tmp.x = pos.x - dist * sin(3.141592653589793 * targetAngle / 180.0);
            tmp.y = pos.y;
            tmp.z = pos.z - dist * cos(3.141592653589793 * targetAngle / 180.0);
            moveAngle = fn_1_6638(&player->pos, &tmp);
            if ((flag != 0 || fn_1_A520(player) != 0) && player->unk388 > 0 && partner->unk388 > 0) {
                step = 60.0f;
                if (player->pos.x < partner->pos.x) {
                    step = -step;
                }
                tmp.x = pos.x + step;
                tmp.z = 100.0 + pos.z;
                if (0.2 * player->param.sub.unk0 + fn_1_A5C0(player, &tmp) > 50.0) {
                    moveAngle = fn_1_6638(&player->pos, &tmp);
                }
                else {
                    moveAngle = 180.0f;
                }
            }
            else {
                if (partner->unk388 > 0 && fn_1_67D0(&player->pos, &tmp) < 200.0) {
                    partnerAngle = fn_1_6638(&partner->pos, &tmp);
                    if (player->unk388 > 1) {
                        partnerDist = fn_1_A5C0(partner, &target);
                        if (fn_1_A5C0(player, &target) < partnerDist) {
                            mag *= 0.85 + 0.15 * (1.0 - tbl[0]);
                        }
                    }
                    if (fn_1_6584(moveAngle, partnerAngle) > 0.0) {
                        moveAngle += 15.0;
                    }
                    else {
                        moveAngle -= 15.0;
                    }
                }
                if (fn_1_A520(player) != 0) {
                    limit = 120.0f;
                }
                else {
                    limit = 80.0f;
                }
                delta = fn_1_6584(moveAngle, targetAngle);
                if (fabs(delta) > limit) {
                    if (player->unk328 == 0 && fn_1_A520(player) == 0) {
                        player->comMode++;
                        rate = 1.0 - tbl[2];
                        player->unk324 = 90.0 * rate + 18.0 * (rate * M742_FRAND);
                        mag = 0.0f;
                        break;
                    }
                    step = 50.0f;
                    moveAngle += (delta <= 0.0) ? step : -step;
                }
            }
            angle = moveAngle;
            if (fn_1_A660(player) != 0) {
                player->comMode = 3;
                rate = 1.0 - tbl[2];
                player->unk324 = 120.0 * rate + 30.0 * (rate * M742_FRAND);
            }
            break;
        case 2:
            mag = 0.0f;
            if (--player->unk324 <= 0) {
                player->comMode--;
                player->unk328 = 180;
            }
            break;
        case 3:
            mag = 0.0f;
            if (--player->unk324 > 0) {
                break;
            }
            player->comMode++;
        case 4:
            if (player->pos.x > 0.0) {
                angle = 5.0f;
            }
            else {
                angle = 355.0f;
            }
            if (fn_1_A2B4(&pos) == 0 && fn_1_A660(player) == 0) {
                player->comMode = 1;
                break;
            }
            if (player->pos.z < -2500.0) {
                break;
            }
            player->comMode++;
            break;
        case 5:
            diff = player->pos.x - pos.x;
            angle = (diff < 0.0) ? 70.0 : 290.0;
            if (fabs(diff) > 30.0) {
                break;
            }
            if (pos.y > 0.0) {
                player->comMode++;
            }
            else {
                player->comMode = 1;
            }
            break;
        case 6:
            diff = player->pos.z - pos.z;
            if (diff > 200.0) {
                fn_1_A2DC(&player->pos, &target, 1, 3);
                angle = fn_1_6638(&player->pos, &target);
            }
            else {
                player->comMode = 1;
            }
            break;
        case 7:
            diff = player->pos.z - pos.z;
            if (fabs(diff) > 200.0) {
                if (diff > 0.0) {
                    fn_1_A2DC(&player->pos, &target, 1, player->comDif);
                }
                else {
                    fn_1_A2DC(&player->pos, &target, 0, player->comDif);
                }
                angle = fn_1_6638(&player->pos, &target);
            }
            else {
                player->comMode = 1;
            }
            break;
    }
    if (player->unk328 > 0) {
        player->unk328--;
    }
    if (flag == 0) {
        rate = 1.0 - tbl[1];
        angle += 5.0 * (rate * ((1.0 / 32768.0) * (float)(s32)((frand() & 0xFFFF) - 0x8000)));
        player->unk330 = fn_1_6468(player->unk330, angle, 0.2f);
    }
    else {
        player->unk330 = fn_1_6468(player->unk330, angle, 0.3f);
    }
    player->stickAngle = player->unk330;
    player->stickMag = mag;
}
HuVecF lbl_1_data_38C[12] = {
    { 0.0f, 0.0f, 5000.0f },
    { 400.0f, 0.0f, 1250.0f },
    { -700.0f, 0.0f, 750.0f },
    { 750.0f, 0.0f, 250.0f },
    { -750.0f, 0.0f, -250.0f },
    { 0.0f, 0.0f, -500.0f },
    { 650.0f, 0.0f, -1000.0f },
    { -500.0f, 0.0f, -1500.0f },
    { 200.0f, 0.0f, -2000.0f },
    { 600.0f, 0.0f, -2700.0f },
    { 600.0f, 0.0f, -4500.0f },
    { 600.0f, 0.0f, -6000.0f },
};
HuVecF lbl_1_data_41C[9] = {
    { 0.0f, 0.0f, 5000.0f },
    { -600.0f, 0.0f, 750.0f },
    { 650.0f, 0.0f, 250.0f },
    { -650.0f, 0.0f, -250.0f },
    { -300.0f, 0.0f, -1500.0f },
    { 400.0f, 0.0f, -2000.0f },
    { 400.0f, 0.0f, -2700.0f },
    { 400.0f, 0.0f, -4500.0f },
    { 400.0f, 0.0f, -6000.0f },
};
HuVecF lbl_1_data_488[9] = {
    { 0.0f, 0.0f, 5000.0f },
    { -500.0f, 0.0f, 750.0f },
    { 550.0f, 0.0f, 250.0f },
    { -600.0f, 0.0f, -250.0f },
    { -300.0f, 0.0f, -1500.0f },
    { -100.0f, 0.0f, -2000.0f },
    { 0.0f, 0.0f, -2700.0f },
    { 0.0f, 0.0f, -4500.0f },
    { 0.0f, 0.0f, -6000.0f },
};
HuVecF lbl_1_data_4F4[9] = {
    { 0.0f, 0.0f, 5000.0f },
    { -350.0f, 0.0f, 750.0f },
    { 550.0f, 0.0f, 250.0f },
    { -550.0f, 0.0f, -250.0f },
    { -300.0f, 0.0f, -1500.0f },
    { -100.0f, 0.0f, -2000.0f },
    { 0.0f, 0.0f, -2700.0f },
    { 0.0f, 0.0f, -4500.0f },
    { 0.0f, 0.0f, -6000.0f },
};
HuVecF *lbl_1_data_560[4] = { lbl_1_data_38C, lbl_1_data_41C, lbl_1_data_488, lbl_1_data_4F4 };
s32 lbl_1_data_570[4] = { 12, 9, 9, 9 };
M742_MOTDATA lbl_1_data_580[7] = {
    { 0x780009, 0.1f, 0x40000001 },
    { 0x78000A, 0.0f, 0x0 },
    { 0x78000B, 0.1f, 0x0 },
    { -2, 0.0f, 0x0 },
    { 0x0, 0.0f, 0x0 },
    { 0x0, 0.0f, 0x0 },
    { 0x0, 0.0f, 0x0 },
};
M742_MOTDATA lbl_1_data_5D4[7] = {
    { 0x78000F, 0.2f, 0x40000001 },
    { -1, 0.0f, 0x0 },
    { -1, 0.0f, 0x0 },
    { -1, 0.0f, 0x0 },
    { 0x780010, 0.2f, 0x40000001 },
    { -2, 0.0f, 0x0 },
    { 0x0, 0.0f, 0x0 },
};
M742_MOTDATA lbl_1_data_628[8] = {
    { -1, 0.2f, 0x40000001 },
    { 0x780012, 0.2f, 0x40000001 },
    { -2, 0.0f, 0x0 },
    { 0x0, 0.0f, 0x0 },
    { 0x0, 0.0f, 0x0 },
    { 0x0, 0.0f, 0x0 },
    { 0x0, 0.0f, 0x0 },
    { 0x0, 0.0f, 0x0 },
};
HuVecF lbl_1_data_688 = { 0.0f, 300.0f, 2500.0f };
HuVecF lbl_1_data_694 = { 0.0f, 0.0f, -1500.0f };
HuVecF lbl_1_data_6A0 = { 1250.0f, 0.0f, 3500.0f };

s32 fn_1_A26C(HuVecF *pos)
{
    if (pos->z > -2800.0) {
        return 0;
    }
    if (pos->z < -4400.0) {
        return 0;
    }
    return 1;
}

s32 fn_1_A2B4(HuVecF *pos)
{
    if (pos->y < 0.0) {
        return 0;
    }
    return 1;
}

void fn_1_A2DC(HuVecF *pos, HuVecF *out, s32 fwd, u32 no)
{
    HuVecF *tbl;
    s32 i;
    s32 num;
    num = lbl_1_data_570[no & 3];
    tbl = lbl_1_data_560[no & 3];
    if (fwd) {
        for (i = 0; i < num; i++) {
            if (pos->z > tbl->z) {
                break;
            }
            tbl++;
        }
    }
    else {
        tbl += num - 1;
        for (i = 0; i < num; i++) {
            if (pos->z < tbl->z) {
                break;
            }
            tbl--;
        }
    }
    *out = *tbl;
}

static inline s32 M742InZone(HuVecF *pos)
{
    if (pos->z > -2800.0) {
        return 0;
    }
    if (pos->z < -4400.0) {
        return 0;
    }
    return 1;
}

static inline s32 M742Above(HuVecF *pos)
{
    if (pos->y < 0.0) {
        return 0;
    }
    return 1;
}

static inline void M742PathGet(HuVecF *pos, HuVecF *out, s32 fwd, u32 no)
{
    HuVecF *tbl;
    s32 i;
    s32 num;
    num = lbl_1_data_570[no & 3];
    tbl = lbl_1_data_560[no & 3];
    if (fwd) {
        for (i = 0; i < num; i++) {
            if (pos->z > tbl->z) {
                break;
            }
            tbl++;
        }
    }
    else {
        tbl += num - 1;
        for (i = 0; i < num; i++) {
            if (pos->z < tbl->z) {
                break;
            }
            tbl--;
        }
    }
    *out = *tbl;
}

void fn_1_A3B0(HuVecF *pos, HuVecF *out, s32 fwd, u32 no)
{
    M742PathGet(pos, out, fwd, no);
    if (!M742Above(pos) || out->z < -4000.0) {
        if (pos->x > 200.0) {
            out->x = 550.0f;
        }
        if (pos->x < -200.0) {
            out->x = -550.0f;
        }
    }
}

s32 fn_1_A520(M742_PLAYER *player)
{
    float y;
    float top;
    HuVecF stage;
    fn_1_ED18(player->no, &stage, NULL);
    y = player->pos.y - player->col[0].col.u.actor.radius;
    top = stage.y - 150.0;
    if (y < top - 5.0) {
        return 1;
    }
    return 0;
}

float fn_1_A5C0(M742_PLAYER *player, HuVecF *target)
{
    float d;
    HuVecF mid;
    fn_1_693C(&player->subPos[0], &player->subPos[1], 0.5f, &mid);
    d = fn_1_67D0(&mid, target) - player->param.sub.radius - 0.1 * player->param.sub.unk0;
    return fabs(d);
}

s32 fn_1_A660(M742_PLAYER *player)
{
    s32 b;
    s32 a;
    HuVecF pos;
    HuVecF stage;
    fn_1_ED18(player->no, &stage, NULL);
    stage.y -= 145.0;
    if (player->unk388) {
        return 0;
    }
    if (!M742InZone(&stage)) {
        return 0;
    }
    pos = player->pos;
    pos.y -= player->col[0].col.u.actor.radius - 5.0;
    a = M742Above(&pos);
    b = M742Above(&stage);
    if (a && b) {
        return 0;
    }
    if (b) {
        return 1;
    }
    if (pos.x * stage.x < 0.0f) {
        return 2;
    }
    return 0;
}

s32 fn_1_A804(M742_PLAYER *player)
{
    HuVecF pos;
    HuVecF stage;
    pos = player->pos;
    pos.y -= player->col[0].col.u.actor.radius - 5.0;
    if (!M742InZone(&pos)) {
        return 1;
    }
    if (M742Above(&pos)) {
        return 1;
    }
    fn_1_ED18(player->no, &stage, NULL);
    stage.y -= 145.0;
    if (!M742InZone(&stage)) {
        return 1;
    }
    if (!M742Above(&stage)) {
        return 1;
    }
    if (pos.y > stage.y - 80.0) {
        return 1;
    }
    return 0;
}

void fn_1_A9D8(M742_PLAYER *player)
{
    player->btnDown = 0;
    player->btn = 0;
    player->stickAngle = 0.0f;
    player->stickMag = 0.0f;
}

void fn_1_AA0C(M742_PLAYER *player, s32 mdlId)
{
    M742_PLAYERPARAM *param;
    float x;
    float lim;
    float y;
    float z;
    param = &player->param;
    player->rot.y = fmodf(player->rot.y, 360.0);
    if (player->rot.y < 0.0) {
        player->rot.y += 360.0;
    }
    y = player->pos.y - player->col[0].col.u.actor.radius;
    Hu3DModelPosSet(mdlId, player->pos.x, y, player->pos.z);
    Hu3DModelRotSetV(mdlId, &player->rot);
    player->motTime++;
    x = player->pos.x;
    y = 250.0f;
    z = player->pos.z;
    lim = 1100.0f;
    if (x < -lim) {
        x = -lim;
    }
    if (x > lim) {
        x = lim;
    }
    fn_1_E38(player->camBit, x, y, z, 250.0f);
    fn_1_F5C(player->camBit, player->pos.x, player->pos.y, player->pos.z, 200.0f);
}

M742_PLAYER *fn_1_ABC4(u32 no, M742_PLAYER *self, HuVecF *pos, float dir, float range, float maxDist, s32 nearest)
{
    M742_PLAYER *nearPlayer;
    M742_PLAYER *farPlayer;
    float nearDist;
    float farDist;
    s32 i;
    M742_PLAYER *player;
    float dx;
    float dz;
    float dist;
    nearPlayer = NULL;
    farPlayer = NULL;
    nearDist = 100000.0f;
    farDist = 0.0f;
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_644[i];
        if (player == NULL || player == self) {
            continue;
        }
        if (player->no != no) {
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

s32 fn_1_AF18(u32 no)
{
    M742_PLAYER *player;
    s32 i;
    OMOBJ *obj;
    M742_PLAYERWORK *work;
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_654[i];
        work = obj->data;
        player = &work->player;
        if (player->no == no && !player->com) {
            return 1;
        }
    }
    return 0;
}
