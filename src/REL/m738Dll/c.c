#include "REL/nomath.h"
#include "REL/m738Dll.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/gamework.h"
#include "game/pad.h"
#include "humath.h"
#include "game/mg/seqman.h"

typedef struct M738PlayerWork_s {
    M738_PLAYER player;
    s32 playerNo; /* 0x1F0 */
    s32 charNo; /* 0x1F4 */
    s32 mode; /* 0x1F8 */
    s32 unk1FC;
    s32 unk200;
    s32 unk204;
} M738_PLAYERWORK;

typedef struct M738PlayerMot_s {
    u16 motNo;
    float shift;
    u32 attr;
} M738_PLAYERMOT;

typedef struct M738ParamTail_s {
    float ofsY;
    float ofsZ;
} M738_PARAMTAIL;

typedef struct M738CharParam_s {
    s32 charNo;
    M738_PARAMTAIL tail;
} M738_CHARPARAM;

typedef struct M738ComParam_s {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
} M738_COMPARAM;

s32 fn_1_388C(HuVecF *pos);
void fn_1_3D3C(s32 seNo, HuVecF *pos);
void fn_1_49C4(s32 seNo, s32 id, HuVecF *pos, s32 a, s32 b);
float fn_1_4E98(float a, float b);
float fn_1_4F4C(HuVecF *a, HuVecF *b);
float fn_1_50E4(HuVecF *a, HuVecF *b);
s32 fn_1_5614(void *a, void *b, HuVecF *start, HuVecF *end, void *c, HuVecF *out);
M738_OBJWORK *fn_1_C4A8(void *self, HuVecF *pos, float angle, float range, float maxDist, s32 nearest);

void fn_1_6C14(OMOBJ *obj);
void fn_1_6C64(OMOBJ *obj);
void fn_1_6D40(M738_PLAYER *player);
void fn_1_6D44(M738_PLAYER *player);
void fn_1_6E58(OMOBJ *obj);
void fn_1_7314(OMOBJ *obj);
s32 fn_1_750C(M738_PLAYER *player);
s32 fn_1_770C(M738_PLAYER *player);
s32 fn_1_7B60(M738_PLAYER *player);
s32 fn_1_7CD4(M738_PLAYER *player);
void fn_1_7DEC(OMOBJ *obj);
void fn_1_7EA8(OMOBJ *obj, s32 seNo);
void fn_1_7F1C(OMOBJ *obj);
void fn_1_7F78(M738_PLAYER *player);
void fn_1_7F94(M738_PLAYER *player, s32 motNo, float speed);
void fn_1_7FA0(M738_PLAYER *player, s32 motNo, float speed);
void fn_1_7FEC(OMOBJ *obj);
void fn_1_8054(OMOBJ *obj, s32 motNo);
s32 fn_1_81D0(OMOBJ *obj);
void fn_1_825C(M738_PLAYER *player);
void fn_1_8460(M738_PLAYER *player);
void fn_1_8BAC(M738_PLAYER *player);
void fn_1_9A78(M738_PLAYER *player, M738_PLAYER *other, void *a, void *b, void *c);
void fn_1_9BD0(M738_PLAYER *player);
void fn_1_9C04(M738_PLAYER *player, s32 mdlId);
M738_PLAYER *fn_1_9E7C(s32 no, M738_PLAYER *self, HuVecF *pos, float angle, float range, float maxDist, s32 nearest);

extern M738_PLAYER *lbl_1_bss_36C[8];
extern s32 lbl_1_bss_368;

u32 lbl_1_data_148[4] = { 0x00B00000, 0x00AA001F, 0x00B00006, 0x00B00007 };
M738_PLAYERMOT lbl_1_data_158[4] = {
    { 0, 0.2f, 0x40000001 },
    { 1, 0.2f, 0x40000001 },
    { 2, 0.2f, 0 },
    { 3, 0.2f, 0 },
};
HuVecF lbl_1_data_188[1] = { { -500.0f, 1500.0f, 0.0f } };
HuVecF lbl_1_data_194[2] = { { -500.0f, 1500.0f, 300.0f }, { -500.0f, 1500.0f, -300.0f } };
HuVecF lbl_1_data_1AC[3] = { { -300.0f, 1500.0f, 0.0f }, { -500.0f, 1500.0f, 350.0f }, { -500.0f, 1500.0f, -350.0f } };
HuVecF lbl_1_data_1D0[4] = { { -250.0f, 1500.0f, 320.0f }, { -250.0f, 1500.0f, -320.0f }, { -550.0f, 1500.0f, 200.0f }, { -550.0f, 1500.0f, -200.0f } };
HuVecF lbl_1_data_200[5] = { { -250.0f, 1500.0f, 200.0f }, { -250.0f, 1500.0f, -200.0f }, { -550.0f, 1500.0f, 0.0f }, { -550.0f, 1500.0f, 320.0f }, { -550.0f, 1500.0f, -320.0f } };
HuVecF lbl_1_data_23C[6] = { { -300.0f, 1500.0f, 0.0f }, { -250.0f, 1500.0f, 350.0f }, { -250.0f, 1500.0f, -350.0f }, { -600.0f, 1500.0f, 0.0f }, { -550.0f, 1500.0f, 350.0f }, { -550.0f, 1500.0f, -350.0f } };
HuVecF lbl_1_data_284[7] = { { -300.0f, 1500.0f, 0.0f }, { -250.0f, 1500.0f, 320.0f }, { -250.0f, 1500.0f, -320.0f }, { -600.0f, 1500.0f, 130.0f }, { -600.0f, 1500.0f, -130.0f }, { -550.0f, 1500.0f, 390.0f }, { -550.0f, 1500.0f, -390.0f } };
HuVecF *lbl_1_data_2D8[8] = { lbl_1_data_188, lbl_1_data_188, lbl_1_data_194, lbl_1_data_1AC, lbl_1_data_1D0, lbl_1_data_200, lbl_1_data_23C, lbl_1_data_284 };
HuVecF lbl_1_data_2F8[1] = { { -320.0f, 0.0f, 300.0f } };
HuVecF lbl_1_data_304[2] = { { -450.0f, 0.0f, 300.0f }, { -230.0f, 0.0f, 300.0f } };
HuVecF lbl_1_data_31C[3] = { { -500.0f, 0.0f, 300.0f }, { -350.0f, 0.0f, 300.0f }, { -200.0f, 0.0f, 300.0f } };
HuVecF lbl_1_data_340[7] = { { -500.0f, 0.0f, 300.0f }, { -350.0f, 0.0f, 300.0f }, { -200.0f, 0.0f, 300.0f }, { -540.0f, 0.0f, 100.0f }, { -410.0f, 0.0f, 100.0f }, { -280.0f, 0.0f, 100.0f }, { -150.0f, 0.0f, 100.0f } };
HuVecF *lbl_1_data_394[8] = { lbl_1_data_2F8, lbl_1_data_2F8, lbl_1_data_304, lbl_1_data_31C, lbl_1_data_340, lbl_1_data_340, lbl_1_data_340, lbl_1_data_340 };
HuVecF lbl_1_data_3B4[1] = { { 320.0f, 0.0f, 300.0f } };
HuVecF lbl_1_data_3C0[2] = { { 230.0f, 0.0f, 300.0f }, { 450.0f, 0.0f, 300.0f } };
HuVecF lbl_1_data_3D8[3] = { { 200.0f, 0.0f, 300.0f }, { 350.0f, 0.0f, 300.0f }, { 500.0f, 0.0f, 300.0f } };
HuVecF lbl_1_data_3FC[7] = { { 200.0f, 0.0f, 300.0f }, { 350.0f, 0.0f, 300.0f }, { 500.0f, 0.0f, 300.0f }, { 150.0f, 0.0f, 100.0f }, { 280.0f, 0.0f, 100.0f }, { 410.0f, 0.0f, 100.0f }, { 540.0f, 0.0f, 100.0f } };
HuVecF *lbl_1_data_450[8] = { lbl_1_data_3B4, lbl_1_data_3B4, lbl_1_data_3C0, lbl_1_data_3D8, lbl_1_data_3FC, lbl_1_data_3FC, lbl_1_data_3FC, lbl_1_data_3FC };
HuVecF **lbl_1_data_470[2] = { lbl_1_data_394, lbl_1_data_450 };
HuVecF lbl_1_data_478[1] = { { -400.0f, 0.0f, -200.0f } };
HuVecF lbl_1_data_484[7] = { { -580.0f, 0.0f, -200.0f }, { -270.0f, 0.0f, -200.0f }, { -2000.0f, 0.0f, 0.0f }, { -2500.0f, 0.0f, 0.0f }, { -3000.0f, 0.0f, 0.0f }, { -3500.0f, 0.0f, 0.0f }, { -4000.0f, 0.0f, 0.0f } };
HuVecF *lbl_1_data_4D8[8] = { lbl_1_data_478, lbl_1_data_478, lbl_1_data_484, lbl_1_data_484, lbl_1_data_484, lbl_1_data_484, lbl_1_data_484, lbl_1_data_484 };
HuVecF lbl_1_data_4F8[1] = { { 400.0f, 0.0f, -200.0f } };
HuVecF lbl_1_data_504[7] = { { 270.0f, 0.0f, -200.0f }, { 580.0f, 0.0f, -200.0f }, { 2000.0f, 0.0f, 0.0f }, { 2500.0f, 0.0f, 0.0f }, { 3000.0f, 0.0f, 0.0f }, { 3500.0f, 0.0f, 0.0f }, { 4000.0f, 0.0f, 0.0f } };
HuVecF *lbl_1_data_558[8] = { lbl_1_data_4F8, lbl_1_data_4F8, lbl_1_data_504, lbl_1_data_504, lbl_1_data_504, lbl_1_data_504, lbl_1_data_504, lbl_1_data_504 };
HuVecF **lbl_1_data_578[5] = { lbl_1_data_4D8, lbl_1_data_558, NULL, NULL, NULL };
M738_PLAYERPARAM lbl_1_data_58C = { 50.0f, 200.0f, 10.0f, -1.5f, 33.333332f, 0, 1, 2, 3, 0.0f, 0.0f };
M738_CHARPARAM lbl_1_data_5B8[6] = {
    { 3, { 0.0f, -5.0f } },
    { 4, { -5.0f, -15.0f } },
    { 6, { -5.0f, -15.0f } },
    { 10, { 5.0f, -10.0f } },
    { 11, { 5.0f, 5.0f } },
    { -1, { 0.0f, 0.0f } },
};
s32 lbl_1_data_600[2] = { 0x740008, 0x740009 };
s32 lbl_1_data_608[2] = { 0x74000A, 0x74000B };
s32 *lbl_1_data_610[2] = { lbl_1_data_600, lbl_1_data_608 };
u32 lbl_1_data_618[2] = { 2, 2 };
M738_COMPARAM lbl_1_data_620[4] = {
    { 0.15f, 0.2f, 0.0f, 0.2f },
    { 0.2f, 0.4f, 0.15f, 0.5f },
    { 0.25f, 0.6f, 0.3f, 0.7f },
    { 0.3f, 0.8f, 0.5f, 0.9f },
};
HuVecF lbl_1_data_660[6] = {
    { -650.0f, 0.0f, -500.0f }, { -650.0f, 0.0f, 0.0f }, { -650.0f, 0.0f, 500.0f },
    { 650.0f, 0.0f, -500.0f }, { 650.0f, 0.0f, 0.0f }, { 650.0f, 0.0f, 500.0f },
};
float lbl_1_data_6A8[5] = { 90.0f, 270.0f, 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_6BC[3] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -1500.0f }, { 1250.0f, 0.0f, 3500.0f } };

void fn_1_6C14(OMOBJ *obj)
{
    s32 i;
    for (i = 0; i < 8; i++) {
        lbl_1_bss_36C[i] = NULL;
    }
    lbl_1_bss_368 = 0;
}

void fn_1_6C64(OMOBJ *obj)
{
    M738_PLAYER *player;
    s32 i;
    if (!lbl_1_bss_368) {
        lbl_1_bss_368 = 1;
    }
    for (i = 0; i < 8; i++) {
        player = lbl_1_bss_36C[i];
        if (player != NULL) {
            fn_1_6D40(player);
            if (player->timer > 0) {
                player->timer--;
            }
            if (player->dashTime > 0) {
                player->dashTime--;
            }
            if (player->dashWait > 0) {
                player->dashWait--;
            }
            fn_1_8B40(player);
        }
    }
}

void fn_1_6D40(M738_PLAYER *player)
{
}

static inline void M738PlayerAdd(M738_PLAYER *player)
{
    s32 i;
    s32 idx;
    for (i = 0; i < 8; i++) {
        if (lbl_1_bss_36C[i] == NULL) {
            lbl_1_bss_36C[i] = player;
            idx = player->idx;
            player->pos = lbl_1_data_2D8[fn_1_F0C(player->no)][player->unkF4];
            if (player->no != 0) {
                player->pos.x *= -1.0;
            }
            player->vel.x = player->vel.y = player->vel.z = 0.0f;
            player->rot.y = 0.0f;
            break;
        }
    }
}

void fn_1_6D44(M738_PLAYER *player)
{
    s32 i;
    s32 idx;
    for (i = 0; i < 8; i++) {
        if (lbl_1_bss_36C[i] == NULL) {
            lbl_1_bss_36C[i] = player;
            idx = player->idx;
            player->pos = lbl_1_data_2D8[fn_1_F0C(player->no)][player->unkF4];
            if (player->no != 0) {
                player->pos.x *= -1.0;
            }
            player->vel.x = player->vel.y = player->vel.z = 0.0f;
            player->rot.y = 0.0f;
            break;
        }
    }
}

void fn_1_6E58(OMOBJ *obj)
{
    M738_PLAYER *player;
    M738_COL *col;
    M738_PLAYERWORK *work;
    M738_CHARPARAM *entry;
    M738_PLAYERPARAM *param;
    s32 i;
    u32 charNo;
    u32 num;
    s32 playerNo;
    u32 idx;
    s32 mdlId;
    s32 motId;
    u32 no;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M738_PLAYERWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M738_PLAYERWORK));
    obj->stat |= 0x100;
    player = &work->player;
    playerNo = work->playerNo = obj->work[0];
    charNo = work->charNo = GwPlayerConf[playerNo].charNo;
    no = player->no = obj->work[1];
    idx = player->idx = obj->work[2];
    num = fn_1_F0C(0);
    player->unkF4 = (idx < num) ? idx : idx - num;
    player->fc = 1;
    player->camBit = fn_1_F74(no);
    player->com = GwPlayerConf[playerNo].type;
    player->comDif = GwPlayerConf[playerNo].comDif & 3;
    player->comMode = 0;
    mdlId = CharModelCreate(charNo, 2);
    obj->mdlId[0] = mdlId;
    Hu3DModelCameraSet(mdlId, player->camBit);
    Hu3DModelLayerSet(mdlId, 3);
    CharEffectLayerSet(4);
    for (i = 0; i < 4; i++) {
        motId = CharMotionCreate(charNo, lbl_1_data_148[i]);
        obj->mtnId[i] = motId;
    }
    CharMotionDataClose(charNo);
    num = player->unkF4 % lbl_1_data_618[no];
    player->effMdlId = fn_1_4B64(lbl_1_data_610[no][num]);
    Hu3DModelLayerSet(player->effMdlId, 3);
    Hu3DModelAttrSet(player->effMdlId, 0x40000001);
    Hu3DModelShadowSet(player->effMdlId);
    player->motNo = -1;
    fn_1_8054(obj, 1);
    param = &player->param;
    *param = lbl_1_data_58C;
    entry = lbl_1_data_5B8;
    param->height = CharModelHeightGet(charNo);
    for (; entry->charNo >= 0; entry++) {
        if (entry->charNo == charNo) {
            *(M738_PARAMTAIL *)&param->ofsY = entry->tail;
            break;
        }
    }
    col = &player->col;
    col->flags = 0;
    col->mask = fn_1_F80(no) | 0x10 | 0x40 | 0x200;
    if (no == 0) {
        col->mask |= 0x80;
    }
    else {
        col->mask |= 0x100;
    }
    col->id = 0;
    col->no = playerNo;
    col->type = 0;
    col->user = obj;
    col->func = (void (*)(void *))fn_1_7F1C;
    col->u.actor.hook = (M738_COLHOOK)fn_1_856C;
    col->u.actor.pos = &player->pos;
    col->u.actor.vel = &player->vel;
    col->u.actor.oldPos = *col->u.actor.pos;
    col->u.actor.radius = 110.0f;
    col->u.actor.unk4C = 0.0f;
    col->u.actor.height = param->height;
    col->u.actor.weight = 1.0f;
    fn_1_F9C0(col);
    M738PlayerAdd(player);
    work->mode = 0;
    work->unk204 = 1;
    obj->objFunc = fn_1_7314;
}

void fn_1_7314(OMOBJ *obj)
{
    M738_PLAYERWORK *work;
    M738_PLAYER *player;
    work = obj->data;
    player = &work->player;
    player->col.u.actor.weight = 1.0f;
    fn_1_9BD0(player);
    fn_1_7F78(player);
    switch (work->mode) {
        case 0:
            if (fn_1_750C(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 1:
            if (fn_1_770C(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 2:
            if (fn_1_7B60(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 3:
            if (fn_1_7CD4(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
    }
    fn_1_7FEC(obj);
    if (fn_1_F24(4)) {
        player->vel.y -= 1.0896277777777779;
        VECAdd(&player->pos, &player->vel, &player->pos);
        if (player->pos.y < 10.0) {
            player->pos.y = 10.0f;
            if (player->vel.y < 0.0) {
                player->vel.y = -0.3 * player->vel.y;
                if (player->vel.y < 1.6666666666666667) {
                    player->vel.y = 0.0f;
                }
            }
        }
    }
    fn_1_7DEC(obj);
}

s32 fn_1_750C(M738_PLAYER *player)
{
    M738_PLAYERPARAM *param;
    s32 maxTime;
    s32 done;
    float t;
    param = &player->param;
    maxTime = 48;
    done = 0;
    switch (player->mode) {
        case 0:
            player->mode++;
            player->time = 0;
            player->startPos = player->pos;
        case 1:
            if (!fn_1_F24(3)) {
                break;
            }
            player->mode++;
            player->time = 0;
        case 2:
            t = (float)player->time * (1.0 / (float)maxTime);
            t = 1.0 - HuSin(90.0 * t);
            player->pos.y = t * player->startPos.y;
            if (++player->time < maxTime) {
                break;
            }
            player->mode++;
            player->time = 0;
            player->vel.y = -16.344418f;
            fn_1_F3C(4);
        case 3:
            if (MgSeqModeGet() != 5) {
                break;
            }
            player->mode++;
            player->time = 0;
            player->col.flags |= 1;
        default:
            done = 1;
            break;
    }
    return done;
}

s32 fn_1_770C(M738_PLAYER *player)
{
    s32 padNo;
    s32 done;
    M738_PLAYERWORK *work;
    M738_PLAYERPARAM *param;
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
                fn_1_8BAC(player);
            }
            else if (player->fc) {
                work = (M738_PLAYERWORK *)player;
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
    fn_1_825C(player);
    fn_1_8460(player);
    return done;
}

s32 fn_1_7B60(M738_PLAYER *player)
{
    M738_PLAYERPARAM *param;
    s32 done;
    param = &player->param;
    done = 0;
    switch (player->mode) {
        case 0:
            player->mode++;
            player->time = 0;
            player->timer = 6000;
        case 1:
            fn_1_825C(player);
            if (!fn_1_F24(7)) {
                break;
            }
            player->mode++;
            player->time = 0;
            player->pos = lbl_1_data_470[player->no][fn_1_F0C(player->no)][player->unkF4];
            player->vel.x = player->vel.y = player->vel.z = 0.0f;
            player->rot.y = 0.0f;
            player->col.flags = 0;
            fn_1_7F94(player, param->motWin, 1.0f);
            player->shadowOn = 1;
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

s32 fn_1_7CD4(M738_PLAYER *player)
{
    M738_PLAYERPARAM *param;
    M738_PLAYERWORK *work;
    s32 done;
    param = &player->param;
    done = 0;
    switch (player->mode) {
        case 0:
            if (fn_1_1000(player->no) > 0) {
                fn_1_7F94(player, param->motWin2, 1.0f);
            }
            else {
                fn_1_7F94(player, param->motLose, 1.0f);
            }
            if (player->fc) {
                work = (M738_PLAYERWORK *)player;
                work->unk204 = 0;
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

void fn_1_7DEC(OMOBJ *obj)
{
    M738_PLAYERWORK *work;
    M738_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    work->unk200++;
    CharModelVoicePanSet(work->charNo, fn_1_388C(&player->pos));
    if (player->shadowOn && !player->shadowOld) {
        Hu3DModelShadowSet(mdlId);
    }
    if (!player->shadowOn && player->shadowOld) {
        Hu3DModelShadowReset(mdlId);
    }
    player->shadowOld = player->shadowOn;
}

void fn_1_7EA8(OMOBJ *obj, s32 seNo)
{
    M738_PLAYERWORK *work;
    M738_PLAYER *player;
    s32 id;
    work = obj->data;
    player = &work->player;
    id = CharFXPlayPan(work->charNo, seNo, fn_1_388C(&player->pos));
    fn_1_49C4(seNo, id, &player->pos, 1, 0);
}

void fn_1_7F1C(OMOBJ *obj)
{
    M738_PLAYERWORK *work;
    M738_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    fn_1_9C04(player, mdlId);
}

void fn_1_7F78(M738_PLAYER *player)
{
    player->motReq = -1;
    player->motSpeed = 1.0f;
}

void fn_1_7F94(M738_PLAYER *player, s32 motNo, float speed)
{
    player->motReq = motNo;
    player->motSpeed = speed;
}

void fn_1_7FA0(M738_PLAYER *player, s32 motNo, float speed)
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

void fn_1_7FEC(OMOBJ *obj)
{
    M738_PLAYERWORK *work;
    M738_PLAYER *player;
    work = obj->data;
    player = &work->player;
    if (player->motReq != -1) {
        fn_1_8054(obj, player->motReq);
        Hu3DMotionSpeedSet(obj->mdlId[0], player->motSpeed);
    }
}

void fn_1_8054(OMOBJ *obj, s32 motNo)
{
    M738_PLAYERWORK *work;
    M738_PLAYER *player;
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
    else if (player->motNo != motNo && motNo < 4) {
        if (player->motNo < 0 || fn_1_F24(8)) {
            shift = 0.0f;
        }
        else {
            shift = 60.0f * lbl_1_data_158[motNo].shift;
        }
        player->motNo = motNo;
        player->motTime = 0;
        motId = obj->mtnId[lbl_1_data_158[motNo].motNo];
        if (motId == -1) {
            player->motNo = -1;
        }
        attr = lbl_1_data_158[motNo].attr;
        CharMotionShiftSet(work->charNo, motId, 0.0f, shift, attr);
        CharMotionSpeedSet(work->charNo, 1.0f);
        if (attr & 0x40000004) {
            Hu3DMotionTimeSet(mdlId, Hu3DMotionMotionMaxTimeGet(motId));
        }
    }
}

s32 fn_1_81D0(OMOBJ *obj)
{
    M738_PLAYERWORK *work;
    M738_PLAYER *player;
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

void fn_1_825C(M738_PLAYER *player)
{
    M738_PLAYERPARAM *param;
    float mag;
    float spd;
    float vx;
    float vz;
    param = &player->param;
    mag = player->stickMag;
    if (MgSeqModeGet() != 5) {
        player->vel.x *= 0.9;
        player->vel.z *= 0.9;
    }
    else if (mag >= 0.05f && player->timer == 0) {
        player->rot.y = fn_1_4D7C(player->rot.y, player->stickAngle, 0.3f);
        spd = mag * param->speed;
        vx = spd * HuSin(player->stickAngle);
        vz = spd * HuCos(player->stickAngle);
        if (player->dashTime == 0) {
            spd = 0.15f;
        }
        else {
            spd = 0.03f;
        }
        player->vel.x += spd * (vx - player->vel.x);
        player->vel.z += spd * (vz - player->vel.z);
    }
    else {
        if (player->dashTime == 0) {
            spd = 0.98f;
        }
        else {
            spd = 0.8f;
        }
        player->vel.x *= spd;
        player->vel.z *= spd;
    }
}

void fn_1_8460(M738_PLAYER *player)
{
    M738_PLAYERPARAM *param;
    float speed;
    float angle;
    param = &player->param;
    if (player->dashWait == 0 && player->dashTime == 0 && (player->btnDown & 0x100)) {
        player->dashTime = 12;
    }
    if (player->dashTime == 6) {
        speed = param->dashSpeed;
        angle = player->rot.y;
        player->vel.x = speed * HuSin(angle);
        player->vel.z = speed * HuCos(angle);
        player->dashWait = 30;
        fn_1_3D3C(0x617, &player->pos);
    }
}

s32 fn_1_856C(M738_COL *col, M738_COL *other)
{
    OMOBJ *obj;
    M738_PLAYERWORK *work;
    M738_PLAYER *player;
    s32 hitEff;
    M738_COL *self;
    OMOBJ *otherObj;
    M738_PLAYERWORK *otherWork;
    M738_PLAYER *otherPlayer;
    M738_COL *o;
    float angle;
    float mag;
    float rate;
    float velAngle;
    float vx;
    float vz;
    float effAngle;
    float radius;
    HuVecF pos;
    HuVecF rot;
    obj = col->user;
    work = obj->data;
    player = &work->player;
    hitEff = 0;
    if (other->type == 0) {
        self = col;
        otherObj = other->user;
        otherWork = otherObj->data;
        otherPlayer = &otherWork->player;
        if (other->id != 0) {
            player->hit = 1;
        }
        if (0.0 != self->u.actor.weight) {
            o = other;
            angle = 180.0 * (atan2(self->u.actor.pos->x - o->u.actor.pos->x, self->u.actor.pos->z - o->u.actor.pos->z) / M_PI);
            mag = VECMag(&o->u.actor.oldVel);
            if (mag > 0.8333333333333334) {
                rate = mag / 50.0;
                if (rate > 0.3) {
                    rate = 0.3f;
                }
                velAngle = 180.0 * (atan2(o->u.actor.oldVel.x, o->u.actor.oldVel.z) / M_PI);
                angle = fn_1_4D7C(angle, velAngle, rate);
            }
            if (mag < 11.666666666666666) {
                mag = 11.666667f;
            }
            vx = mag * HuSin(angle);
            vz = mag * HuCos(angle);
            if (col->id == 0) {
                if (other->id == 0) {
                    rate = 0.5f;
                }
                else {
                    rate = 0.3f;
                }
            }
            else if (other->id == 0) {
                rate = 1.2f;
            }
            else {
                rate = 0.9f;
            }
            self->u.actor.vel->x = self->u.actor.vel->x + rate * (vx - self->u.actor.vel->x);
            self->u.actor.vel->z += rate * (vz - self->u.actor.vel->z);
        }
        if (player->hitTime == 0) {
            if (player->fc) {
                if (other->id == 0) {
                    omVibrate(work->playerNo, 12, 4, 4);
                }
                else {
                    omVibrate(work->playerNo, 12, 4, 4);
                }
            }
            hitEff = 1;
            effAngle = fn_1_4F4C(&player->pos, other->u.actor.pos);
            player->hitTime = 6;
        }
        if (player->hitTime == 1) {
            player->hitTime++;
        }
        if (player->seTime == 0) {
            if (col->id == 0) {
                if (other->id == 0) {
                    fn_1_3D3C(0x618, &player->pos);
                }
                else {
                    fn_1_3D3C(0x619, &player->pos);
                }
            }
            else if (other->id != 0) {
                fn_1_3D3C(0x619, &player->pos);
            }
            player->seTime = 6;
            otherPlayer->seTime = 6;
        }
        if (player->seTime == 1) {
            player->seTime++;
        }
    }
    if (other->type == 11 && other->id == 2) {
        if (player->hitTime2 == 0) {
            if (player->fc) {
                omVibrate(work->playerNo, 12, 4, 4);
            }
            hitEff = 1;
            effAngle = fn_1_4F4C(&player->pos, &other->u.poly.unk3C);
            player->hitTime2 = 6;
        }
        if (player->hitTime2 == 1) {
            player->hitTime2++;
        }
        if (player->seTime2 == 0) {
            if (col->id == 0) {
                fn_1_3D3C(0x618, &player->pos);
            }
            else {
                fn_1_3D3C(0x619, &player->pos);
            }
            player->seTime2 = 6;
        }
        if (player->seTime2 == 1) {
            player->seTime2++;
        }
    }
    if (hitEff) {
        radius = col->u.actor.radius;
        pos.x = player->pos.x + radius * HuSin(effAngle);
        pos.y = 30.0 + player->pos.y;
        pos.z = player->pos.z + radius * HuCos(effAngle);
        rot.x = 0.0f;
        rot.y = 0.0f;
        rot.z = 0.0f;
        CharEffectHitCreate(player->camBit, &pos, &rot);
    }
    return 1;
}

void fn_1_8B40(M738_PLAYER *player)
{
    player->hit = 0;
    if (player->hitTime > 0) {
        player->hitTime--;
    }
    if (player->hitTime2 > 0) {
        player->hitTime2--;
    }
    if (player->seTime > 0) {
        player->seTime--;
    }
    if (player->seTime2 > 0) {
        player->seTime2--;
    }
}

void fn_1_8BAC(M738_PLAYER *player)
{
    M738_COMPARAM *comParam;
    M738_PLAYER *other;
    u32 side;
    u32 otherSide;
    HuVecF *goal;
    float goalAngle;
    float stickAngle;
    float mag;
    M738_PLAYER *mate;
    M738_OBJWORK *ball;
    float tmp;
    s32 go;
    float prob;
    float angMax;
    float range;
    float maxDist;
    float myDist;
    float mateDist;
    float val;
    float angle;
    float mateBall;
    float otherBall;
    HuVecF target;
    comParam = &lbl_1_data_620[player->comDif];
    side = player->no & 1;
    otherSide = (player->no ^ 1) & 1;
    goal = &lbl_1_data_660[side * 3];
    goalAngle = lbl_1_data_6A8[side];
    stickAngle = 0.0f;
    mag = 1.0f;
    mate = fn_1_9E7C(side, player, &player->pos, player->rot.y, 180.0f, 10000.0f, 1);
    ball = fn_1_C4A8(NULL, &player->pos, player->rot.y, 180.0f, 10000.0f, 1);
    switch (player->comMode) {
        case 0:
            player->comMode++;
            player->unk190 = 0.0f;
            player->unk194 = 0.0f;
            player->comBoredom = 100.0 * M738_RANDF();
            player->comAngOfs = 0.0f;
            player->comTime = 0;
            player->comPos = player->pos;
        case 1:
            if (player->comWait > 0) {
                mag = 0.0f;
                break;
            }
            if (ball == NULL) {
                mag = 0.0f;
                break;
            }
            tmp = 1.0 - comParam->unkC;
            player->comBoredom += tmp * M738_RANDF();
            if (player->comBoredom > 200.0) {
                tmp = 1.0 - comParam->unk0;
                player->comWait = 60.0 * tmp + 42.0 * (tmp * M738_RANDF());
                player->comBoredom = 30.0 * M738_RANDF();
                mag = 0.0f;
                break;
            }
            go = 1;
            if (mate != NULL && fabs(player->pos.x) >= fabs(mate->pos.x)) {
                go = 0;
            }
            if (go) {
                if (player->comDash == 0) {
                    prob = 0.5 * comParam->unk8;
                    angMax = 50.0f;
                    range = 30.0f;
                    maxDist = 250.0f;
                    if (mate == NULL) {
                        prob = 0.7 * comParam->unk8;
                        angMax = 60.0f;
                        range = 40.0f;
                        maxDist = 400.0f;
                    }
                    if (M738_RANDF() < prob && fabs(fn_1_4E98(player->rot.y, goalAngle)) < angMax
                        && fn_1_C4A8(NULL, &player->pos, player->rot.y, range, maxDist, 1) != NULL) {
                        player->btnDown |= 0x100;
                        player->comDash = 90.0 + 150.0 * (1.0 - comParam->unk8);
                    }
                }
                if (mate != NULL && player->comTime == 0 && VECMag(&mate->vel) > 5.0
                    && fn_1_C4A8(NULL, &mate->pos, player->rot.y, 60.0f, 250.0f, 1) != NULL) {
                    player->comPos = player->pos;
                    tmp = 450.0f;
                    player->comPos.z = (mate->pos.z < 0.0) ? tmp : -tmp;
                    player->comTime = 30.0 * (1.0 - comParam->unk4);
                    player->comAngOfs = 0.0f;
                    break;
                }
            }
            if (player->comTime > 0) {
                break;
            }
            VECScale(&ball->player.vel, &target, 5.0f);
            VECAdd(&ball->player.pos, &target, &target);
            target.y = 0.0f;
            go = 1;
            if (mate != NULL) {
                myDist = fn_1_50E4(&player->pos, &target);
                mateDist = fn_1_50E4(&mate->pos, &target);
                if (myDist >= mateDist) {
                    go = 0;
                }
            }
            else if (fabs(ball->player.pos.x) > 100.0 && player->pos.x * target.x < 0.0) {
                go = 0;
            }
            if (go) {
                val = 150.0f;
                target.x += (player->pos.x < 0.0) ? -val : val;
                angle = fn_1_4F4C(&player->pos, &target);
                player->comAngOfs = 0.0f;
                if (player->pos.x * (player->pos.x - target.x) < 0.0
                    && fn_1_C4A8(NULL, &player->pos, angle, 45.0f, 300.0f, 1) != NULL) {
                    if (fn_1_4E98(angle, fn_1_4F4C(&player->pos, &ball->player.pos)) < 0.0) {
                        player->comAngOfs = 60.0f;
                    }
                    else {
                        player->comAngOfs = -60.0f;
                    }
                }
                target.x += 200.0 * HuSin(angle);
                target.z += 200.0 * HuCos(angle);
                tmp = player->unk178;
                if (fabs(player->pos.z) < 300.0) {
                    if (player->pos.z < 0.0) {
                        tmp = -tmp;
                    }
                }
                else if (player->pos.z > 0.0) {
                    tmp = -tmp;
                }
                target.z += 400.0 * tmp;
                tmp = player->unk178;
                if (player->pos.x < 0.0) {
                    tmp = -tmp;
                }
                target.x += 300.0 * tmp;
                player->comPos = target;
                player->comTime = 30.0 * (1.0 - comParam->unk4);
                break;
            }
            other = fn_1_9E7C(otherSide, NULL, &ball->player.pos, 0.0f, 180.0f, 10000.0f, 1);
            if (other == NULL) {
                break;
            }
            fn_1_9A78(&ball->player, other, goal, &goal[2], &target);
            target.x = goal[0].x;
            target.y = goal[0].y;
            val = 550.0f;
            if (target.z > val) {
                target.z = val;
            }
            if (target.z < -val) {
                target.z = -val;
            }
            if (mate != NULL) {
                mateBall = fn_1_50E4(&mate->pos, &ball->player.pos);
                otherBall = fn_1_50E4(&other->pos, &ball->player.pos);
                if (mateBall > otherBall) {
                    target.z = -1.0 * target.z;
                }
            }
            if (fn_1_50E4(&player->comPos, &target) > 100.0) {
                player->comPos = target;
            }
            player->comTime = 30.0 * (1.0 - comParam->unk4);
            player->comAngOfs = 0.0f;
            break;
    }
    val = fn_1_50E4(&player->pos, &player->comPos);
    if (val < 150.0) {
        mag *= 0.8;
    }
    if (val < 100.0) {
        mag *= 0.7;
    }
    if (val > 200.0) {
        stickAngle = player->comAngOfs + fn_1_4F4C(&player->pos, &player->comPos);
    }
    else {
        mag = 0.0f;
    }
    if (val > 400.0 && mag > 0.1 && M738_RANDF() < 0.05 * comParam->unk8) {
        player->btnDown |= 0x100;
        player->comDash = 180.0 + 180.0 * (1.0 - comParam->unk8);
    }
    player->unk190 = fn_1_4D7C(player->unk190, stickAngle, comParam->unk0);
    player->stickAngle = player->unk190;
    player->unk194 += comParam->unk0 * (mag - player->unk194);
    player->stickMag = player->unk194;
    if (player->comWait > 0) {
        player->comWait--;
    }
    if (player->comDash > 0) {
        player->comDash--;
    }
    if (player->comTime > 0) {
        player->comTime--;
    }
    if (player->hit) {
        if ((player->unk178 += 0.5) > 1.0) {
            player->unk178 = 1.0f;
        }
    }
    else if ((player->unk178 -= 0.01) < 0.0) {
        player->unk178 = 0.0f;
    }
}

void fn_1_9A78(M738_PLAYER *player, M738_PLAYER *other, void *a, void *b, void *c)
{
    float dist;
    float angle;
    float dx;
    float y;
    float dz;
    HuVecF start;
    HuVecF end;
    HuVecF out;
    dist = 5000.0f;
    angle = fn_1_4F4C(&player->pos, &other->pos);
    dx = dist * HuSin(angle);
    y = player->pos.y;
    dz = dist * HuCos(angle);
    start.x = player->pos.x + dx;
    start.y = y;
    start.z = player->pos.z + dz;
    end.x = player->pos.x - dx;
    end.y = y;
    end.z = player->pos.z - dz;
    fn_1_5614(a, b, &start, &end, c, &out);
}

void fn_1_9BD0(M738_PLAYER *player)
{
    player->btnDown = 0;
    player->btn = 0;
    player->stickAngle = 0.0f;
    player->stickMag = 0.0f;
}

void fn_1_9C04(M738_PLAYER *player, s32 mdlId)
{
    float angle;
    float ofs;
    HuVecF pos;
    HuVecF effPos;
    player->rot.y = fmodf(player->rot.y, 360.0);
    if (player->rot.y < 0.0) {
        player->rot.y += 360.0;
    }
    if (!fn_1_F24(7)) {
        if (player->pos.y < 10.0) {
            player->pos.y = 10.0f;
        }
        pos = player->pos;
        effPos = pos;
        angle = player->rot.y;
        ofs = player->param.ofsZ;
        pos.x += ofs * HuSin(angle);
        pos.y += player->param.ofsY;
        pos.z += ofs * HuCos(angle);
    }
    else {
        pos = player->pos;
        effPos = lbl_1_data_578[player->no][fn_1_F0C(player->no)][player->unkF4];
    }
    Hu3DModelPosSetV(mdlId, &pos);
    Hu3DModelRotSetV(mdlId, &player->rot);
    Hu3DModelPosSetV(player->effMdlId, &effPos);
    Hu3DModelRotSetV(player->effMdlId, &player->rot);
    player->motTime++;
}

M738_PLAYER *fn_1_9E7C(s32 no, M738_PLAYER *self, HuVecF *pos, float angle, float range, float maxDist, s32 nearest)
{
    s32 i;
    M738_PLAYER *player;
    M738_PLAYER *nearPlayer;
    M738_PLAYER *farPlayer;
    float dx;
    float dz;
    float dist;
    float minDist;
    float maxFound;
    nearPlayer = NULL;
    farPlayer = NULL;
    minDist = 100000.0f;
    maxFound = 0.0f;
    for (i = 0; i < 8; i++) {
        player = lbl_1_bss_36C[i];
        if (player == NULL || player == self) {
            continue;
        }
        if (no != -1 && player->no != no) {
            continue;
        }
        dx = player->pos.x - pos->x;
        dz = player->pos.z - pos->z;
        if (range < 180.0) {
            dist = 180.0 * (atan2(dx, dz) / M_PI);
            dist = fmodf(dist - angle, 360);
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
        if (dist < minDist) {
            minDist = dist;
            nearPlayer = player;
        }
        if (dist > maxFound) {
            maxFound = dist;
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
