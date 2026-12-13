#include "REL/nomath.h"
#include "REL/m769Dll.h"
#include "game/audio.h"
#include "game/hsfex.h"
#include "game/charman.h"
#include "game/gamework.h"
#include "game/mg/seqman.h"
#include "game/pad.h"
#include "humath.h"

typedef struct M769MotTbl_s {
    u16 motNo;
    float shift;
    u32 attr;
} M769_MOTTBL;

/* b.c */
s32 fn_1_43C4(HuVecF *pos);
s32 fn_1_3F40(HuVecF *pos);
void fn_1_54FC(s32 seNo, s32 seId, HuVecF *pos, s32 panOn, s32 volOn);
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
s32 fn_1_11F4(s32 no);
s32 fn_1_1244(s32 no);
s32 fn_1_1708(s32 no);
s32 fn_1_1700(s32 no);
void fn_1_1720(u32 no, s32 a, s32 b);
void fn_1_1750(u32 no);
s32 fn_1_1770(void);

void fn_1_75A0(OMOBJ *obj);
void fn_1_75F0(OMOBJ *obj);
void fn_1_769C(M769_PLAYER *player);
void fn_1_76A0(M769_PLAYER *player);
void fn_1_8980(OMOBJ *obj);
s32 fn_1_9280(M769_COL *col, M769_COL *other);
s32 fn_1_1260(s32 no);
void fn_1_D260(M769_PLAYERSUB *sub);
void fn_1_77AC(OMOBJ *obj);
void fn_1_7C60(OMOBJ *obj);
s32 fn_1_7DAC(M769_PLAYER *player);
s32 fn_1_7FB8(M769_PLAYER *player);
s32 fn_1_83D8(M769_PLAYER *player);
s32 fn_1_8584(M769_PLAYER *player);
void fn_1_869C(OMOBJ *obj);
void fn_1_87D8(OMOBJ *obj);
void fn_1_C928(s32 a, HuVecF *pos, s32 b);
s32 fn_1_5DE0(HuVecF *start, HuVecF *end, float grav, float vy, HuVecF *vel);
void fn_1_120C(s32 no);
void fn_1_953C(M769_PLAYER *player, s32 mdlId);
void fn_1_16A8(s32 no, HuVecF *pos);
s32 fn_1_C820(s32 a, HuVecF *pos);
s32 fn_1_C994(s32 a, s32 b);
void fn_1_D19C(s32 no, HuVecF *pos, HuVecF *vel);
float fn_1_58B4(float a, float b, float t);
float fn_1_5A84(HuVecF *a, HuVecF *b);
s32 fn_1_C908(void);
float fn_1_C918(void);
void fn_1_DD7C(u32 no, s32 on);
void fn_1_DDD0(u32 no, s32 on);
void fn_1_DE24(u32 no, s32 on);
void fn_1_890C(OMOBJ *obj, s32 seNo);
void fn_1_8A3C(M769_PLAYER *player);
void fn_1_8A58(M769_PLAYER *player, s32 motNo, float speed);
void fn_1_8A64(M769_PLAYER *player, s32 motNo, float speed);
void fn_1_8AB0(OMOBJ *obj);
void fn_1_8B18(OMOBJ *obj, s32 motNo);
s32 fn_1_8CA4(OMOBJ *obj);
void fn_1_8D30(M769_PLAYER *player);
void fn_1_92AC(M769_PLAYER *player);
void fn_1_92B0(M769_PLAYER *player);
void fn_1_9508(M769_PLAYER *player);
void fn_1_96BC(OMOBJMAN *objman);
void fn_1_97A8(OMOBJ *obj);
void fn_1_97D4(OMOBJ *obj);
void fn_1_97E8(OMOBJMAN *objman, M769_OBJDATA *data);
void fn_1_9A40(OMOBJ *obj);
OMOBJ *fn_1_9A94(s32 kind, s32 no);
s32 fn_1_569C(s32 dataNum);
s32 fn_1_57A4(s32 mdlId, s32 dataNum);

/* d.c */
void fn_1_9FA4(OMOBJ *obj);
void fn_1_A660(OMOBJ *obj);
void fn_1_A748(OMOBJ *obj);
void fn_1_B90C(OMOBJ *obj);
void fn_1_BFFC(OMOBJ *obj);

extern OMOBJ *lbl_1_bss_3C4;
extern OMOBJ *lbl_1_bss_3B4[4];
extern M769_PLAYER *lbl_1_bss_364[20];
extern s32 lbl_1_bss_360;
extern OMOBJ *lbl_1_bss_928[128];
extern OMOBJ *lbl_1_bss_B28;

u32 lbl_1_data_150[8] = { 0xB00000, 0xB00001, 0xB00002, 0xB00003, 0xB00004, 0xAA006F, 0xB00006, 0xB00007 };
M769_MOTTBL lbl_1_data_170[8] = {
    { 0, 0.2f, 0x40000001 },
    { 1, 0.2f, 0x40000001 },
    { 2, 0.2f, 0x40000001 },
    { 3, 0.2f, 0 },
    { 4, 0.2f, 0 },
    { 5, 0.2f, 0x40000001 },
    { 6, 0.2f, 0 },
    { 7, 0.2f, 0 },
};
HuVecF lbl_1_data_1D0[4] = { { 100.0f, 2680.0f, -500.0f }, { 100.0f, 2680.0f, -500.0f }, { 100.0f, 2680.0f, -500.0f }, { 100.0f, 2680.0f, -500.0f } };
float lbl_1_data_200[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_210[4] = { { -400.0f, 2680.0f, -400.0f }, { -225.0f, 2680.0f, -400.0f }, { 225.0f, 2680.0f, -400.0f }, { 400.0f, 2680.0f, -400.0f } };
float lbl_1_data_240[7] = { 0.0f };
M769_PLAYERPARAM lbl_1_data_25C = { 50.0f, 200.0f, 10.0f, 16.666666f, -1.3333334f, { 0, 6, 7, 1, 2, 3, 4, 5 }, 0 };
M769_CHARPARAM lbl_1_data_294[1] = { { -1, 0 } };
float lbl_1_data_29C[3] = { 5.0f, -7.0f, -15.0f };
s32 lbl_1_data_2A8[7] = { 0x72D, 0x72E, 0x72F, 0x730, 0, 0, 0 };
M769_MOTDATA lbl_1_data_2C4[6] = {
    { 0x930001, 0.2f, 0x40000001 },
    { -1, 0.0f, 0 },
    { 0x930002, 0.2f, 0 },
    { 0x930003, 0.2f, 0 },
    { 0x930004, 0.2f, 0 },
    { -2, 0.0f, 0 },
};
/* This table is used by d.c, but it sits in c.c's .data. */
M769_OBJDATA lbl_1_data_30C[29] = {
    { 1, 0, 8, 0, 5, 0x0, 0, -1, NULL, NULL, 0.0f, fn_1_A748 },
    { 1, 0, 9, 0, 5, 0x40000002, 0, 0x930024, NULL, NULL, 0.0f, fn_1_B90C },
    { 1, 0, 1, 0, 1, 0x40000001, 0, 0x93000B, NULL, NULL, 0.0f, fn_1_A660 },
    { 1, 0, 2, 0, 6, 0x40000001, 0, 0x930015, NULL, NULL, 0.0f, fn_1_A660 },
    { 1, 0, 2, 1, 6, 0x40000001, 0, 0x930016, NULL, NULL, 0.0f, fn_1_A660 },
    { 1, 0, 2, 2, 6, 0x40000001, 0, 0x930017, NULL, NULL, 0.0f, fn_1_A660 },
    { 1, 0, 2, 3, 6, 0x40000001, 0, 0x930018, NULL, NULL, 0.0f, fn_1_A660 },
    { 1, 0, 0, 0, 4, 0x40000001, 0, 0x93000C, NULL, NULL, 0.0f, fn_1_9FA4 },
    { 1, 0, 0, 1, 4, 0x40000001, 0, 0x93000D, NULL, NULL, 0.0f, fn_1_9FA4 },
    { 1, 0, 0, 2, 4, 0x40000001, 0, 0x93000E, NULL, NULL, 0.0f, fn_1_9FA4 },
    { 1, 0, 0, 3, 4, 0x40000001, 0, 0x93000F, NULL, NULL, 0.0f, fn_1_9FA4 },
    { 1, 0, 0, 4, 4, 0x40000001, 0, 0x930010, NULL, NULL, 0.0f, fn_1_9FA4 },
    { 1, 0, 0, 5, 4, 0x40000001, 0, 0x930011, NULL, NULL, 0.0f, fn_1_9FA4 },
    { 1, 0, 0, 6, 4, 0x40000001, 0, 0x930012, NULL, NULL, 0.0f, fn_1_9FA4 },
    { 1, 0, 0, 7, 4, 0x40000001, 0, 0x930013, NULL, NULL, 0.0f, fn_1_9FA4 },
    { 1, 0, 0, 8, 4, 0x40000001, 0, 0x930014, NULL, NULL, 0.0f, fn_1_9FA4 },
    { 1, 0, 3, 0, 1, 0x0, 2, 0x930019, NULL, NULL, 0.0f, fn_1_9FA4 },
    { 1, 0, 3, 1, 1, 0x0, 0, 0x93001A, NULL, NULL, 0.0f, fn_1_9FA4 },
    { 1, 0, 3, 2, 1, 0x0, 0, 0x93001B, NULL, NULL, 0.0f, fn_1_9FA4 },
    { 1, 0, 3, 3, 1, 0x0, 0, 0x93001C, NULL, NULL, 0.0f, fn_1_9FA4 },
    { 1, 0, 4, 0, 3, 0x0, 0, 0x93001D, NULL, NULL, 0.0f, fn_1_9FA4 },
    { 1, 0, 4, 1, 3, 0x0, 0, 0x93001E, NULL, NULL, 0.0f, fn_1_9FA4 },
    { 1, 0, 4, 2, 3, 0x0, 0, 0x93001F, NULL, NULL, 0.0f, fn_1_9FA4 },
    { 1, 0, 4, 3, 3, 0x0, 0, 0x930020, NULL, NULL, 0.0f, fn_1_9FA4 },
    { 1, 0, 5, 0, 6, 0x0, 0, 0x930021, NULL, NULL, 0.0f, fn_1_9FA4 },
    { 1, 0, 5, 1, 6, 0x0, 0, 0x930022, NULL, NULL, 0.0f, fn_1_9FA4 },
    { 1, 0, 6, 0, 6, 0x0, 0, 0x930023, NULL, NULL, 0.0f, fn_1_9FA4 },
    { 1, 0, 10, 0, 5, 0x0, 1, 0x930000, lbl_1_data_2C4, NULL, 0.0f, fn_1_BFFC },
    { -1 },
};

void fn_1_7480(OMOBJMAN *objman)
{
    OMOBJ *obj;
    s32 i;
    lbl_1_bss_3C4 = omAddObjEx(objman, 14, 0, 0, -1, fn_1_75F0);
    fn_1_75A0(lbl_1_bss_3C4);
    omMakeGroupEx(objman, 0, 4);
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_3B4[i] = omAddObjEx(objman, 10, 1, 8, 0, fn_1_77AC);
        obj->work[0] = i;
        obj->work[1] = i;
        obj->work[2] = i;
        fn_1_1720(i, i, GwPlayerConf[i].charNo);
    }
}

void fn_1_757C(void)
{
    CharModelKill(-1);
}

void fn_1_75A0(OMOBJ *obj)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_364[i] = NULL;
    }
    lbl_1_bss_360 = 0;
}

void fn_1_75F0(OMOBJ *obj)
{
    M769_PLAYER *player;
    s32 i;
    if (!lbl_1_bss_360) {
        lbl_1_bss_360 = 1;
    }
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_364[i];
        if (player != NULL) {
            fn_1_769C(player);
            if (player->timer > 0) {
                player->timer--;
            }
            fn_1_92AC(player);
        }
    }
}

void fn_1_769C(M769_PLAYER *player)
{
}

static inline void M769PlayerAdd(M769_PLAYER *player)
{
    s32 i;
    s32 idx;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_364[i] == NULL) {
            lbl_1_bss_364[i] = player;
            idx = player->idx;
            player->pos = lbl_1_data_1D0[idx];
            player->col.u.actor.oldPos = player->pos;
            player->vel.x = player->vel.y = player->vel.z = 0.0f;
            player->rot.y = lbl_1_data_200[idx];
            player->unk188 = 0.0f;
            player->unk1C4 = 0.0f;
            player->unk1C8 = 0.0f;
            break;
        }
    }
}

void fn_1_76A0(M769_PLAYER *player)
{
    s32 i;
    s32 idx;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_364[i] == NULL) {
            lbl_1_bss_364[i] = player;
            idx = player->idx;
            player->pos = lbl_1_data_1D0[idx];
            player->col.u.actor.oldPos = player->pos;
            player->vel.x = player->vel.y = player->vel.z = 0.0f;
            player->rot.y = lbl_1_data_200[idx];
            player->unk188 = 0.0f;
            player->unk1C4 = 0.0f;
            player->unk1C8 = 0.0f;
            break;
        }
    }
}

void fn_1_77AC(OMOBJ *obj)
{
    M769_PLAYER *player;
    M769_COL *col;
    M769_PLAYERWORK *work;
    M769_PLAYERPARAM *param;
    M769_CHARPARAM *entry;
    s32 i;
    u32 charNo;
    s32 playerNo;
    s32 mdlId;
    u32 no;
    u32 idx;
    s32 motId;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M769_PLAYERWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M769_PLAYERWORK));
    obj->stat |= 0x100;
    player = &work->player;
    playerNo = work->playerNo = obj->work[0];
    charNo = work->charNo = GwPlayerConf[playerNo].charNo;
    no = player->no = obj->work[1];
    idx = player->idx = obj->work[2];
    player->unkF4 = idx & 1;
    player->fc = 1;
    player->camBit = fn_1_1244(no);
    player->com = GwPlayerConf[playerNo].type;
    player->comDif = GwPlayerConf[playerNo].comDif & 3;
    player->comMode = 0;
    mdlId = CharModelCreate(charNo, 16);
    obj->mdlId[0] = mdlId;
    Hu3DModelCameraSet(mdlId, player->camBit);
    Hu3DModelLayerSet(mdlId, 5);
    Hu3DModelShadowSet(mdlId);
    CharEffectLayerSet(5);
    for (i = 0; i < 8; i++) {
        motId = CharMotionCreate(charNo, lbl_1_data_150[i]);
        obj->mtnId[i] = motId;
    }
    CharMotionDataClose(charNo);
    player->motNo = -1;
    fn_1_8B18(obj, 0);
    param = &player->param;
    *param = lbl_1_data_25C;
    entry = lbl_1_data_294;
    param->height = CharModelHeightGet(charNo);
    for (; entry->charNo >= 0; entry++) {
        if (entry->charNo == charNo) {
            param->tail = entry->tail;
            break;
        }
    }
    col = &player->col;
    col->flags = 1;
    col->mask = fn_1_1260(no) | 0x10 | 0x80;
    col->id = 0;
    col->no = playerNo;
    col->type = 0;
    col->user = obj;
    col->func = (void (*)(void *))fn_1_8980;
    col->u.actor.hook = (M769_COLHOOK)fn_1_9280;
    col->u.actor.pos = &player->pos;
    col->u.actor.vel = &player->vel;
    col->u.actor.oldPos = *col->u.actor.pos;
    col->u.actor.radius = 37.5f;
    col->u.actor.unk4C = 0.0f;
    col->u.actor.height = param->height;
    col->u.actor.weight = 0.0f;
    fn_1_FB6C(col);
    player->sub.unk0 = 0;
    player->sub.no = player->no;
    player->sub.unk8 = 25.0f;
    player->sub.unkC = 20.0f;
    player->sub.pos = &player->savePos;
    player->sub.data = lbl_1_data_29C;
    fn_1_D260(&player->sub);
    M769PlayerAdd(player);
    player->col.u.actor.oldPos = player->pos;
    player->savePos = player->pos;
    work->mode = 0;
    work->unk248 = 1;
    player->unk1BC = 0;
    player->unk1D0 = -1;
    player->unk1B4 = 0;
    player->unk1D4 = player->unk1BC;
    obj->objFunc = fn_1_7C60;
}

void fn_1_7C60(OMOBJ *obj)
{
    M769_PLAYERWORK *work;
    M769_PLAYER *player;
    M769_PLAYERPARAM *param;
    work = obj->data;
    player = &work->player;
    param = &player->param;
    fn_1_9508(player);
    fn_1_8A3C(player);
    player->motEnd = fn_1_8CA4(obj);
    switch (work->mode) {
        case 0:
            if (fn_1_7DAC(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 1:
            if (fn_1_7FB8(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 2:
            if (fn_1_83D8(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 3:
            if (fn_1_8584(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
    }
    fn_1_8AB0(obj);
    VECAdd(&player->pos, &player->vel, &player->pos);
    fn_1_869C(obj);
}

s32 fn_1_7DAC(M769_PLAYER *player)
{
    M769_PLAYERPARAM *param;
    s32 done;
    HuVecF pos;
    param = &player->param;
    done = 0;
    switch (player->mode) {
        case 0:
            player->mode++;
            player->time = 0;
        case 1:
            if (!fn_1_11F4(4)) {
                break;
            }
            player->mode++;
            player->time = 0;
            fn_1_8A58(player, param->mot[5], 1.0f);
        case 2:
            if (++player->time < 2) {
                break;
            }
            player->mode++;
            fn_1_C928(0, &pos, 0);
            player->time = fn_1_5DE0(&player->pos, &pos, 0.27240694f, param->unkC, &player->vel);
            player->unk1A4 = 1;
        case 3:
            player->vel.y -= 0.27240694444444447;
            if (player->time == 5) {
                fn_1_8A58(player, param->mot[7], 1.0f);
            }
            if (--player->time > 0) {
                break;
            }
            player->mode++;
            player->time = 0;
            fn_1_C928(0, &player->pos, 0);
            player->vel.x = 0.0f;
            player->vel.y = 0.0f;
            player->vel.z = 0.0f;
            player->unk1A4 = 0;
            player->sub.unk0 = 1;
            fn_1_120C(5);
            fn_1_120C(3);
        case 4:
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

s32 fn_1_7FB8(M769_PLAYER *player)
{
    s32 padNo;
    s32 done;
    M769_PLAYERWORK *work;
    M769_PLAYERPARAM *param;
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
                fn_1_92B0(player);
            }
            else if (player->fc) {
                work = (M769_PLAYERWORK *)player;
                if (fn_1_1708(work->playerNo) < 0) {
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
    fn_1_8D30(player);
    return done;
}

s32 fn_1_83D8(M769_PLAYER *player)
{
    M769_PLAYERPARAM *param;
    s32 done;
    s32 idx;
    M769_PLAYERWORK *work;
    param = &player->param;
    done = 0;
    switch (player->mode) {
        case 0:
            player->mode++;
            player->time = 0;
            player->timer = 6000;
        case 1:
            fn_1_8D30(player);
            if (!fn_1_11F4(10)) {
                break;
            }
            player->mode++;
            player->time = 0;
            idx = player->idx;
            player->pos = lbl_1_data_210[idx];
            player->vel.x = player->vel.y = player->vel.z = 0.0f;
            player->rot.y = lbl_1_data_240[idx];
            player->rot.x = player->rot.z = 0.0f;
            player->unk1C4 = 0.0f;
            player->unk1C8 = 0.0f;
            player->col.flags = 0;
            player->sub.unk0 = 0;
            fn_1_8A58(player, param->mot[0], 1.0f);
            if (player->fc) {
                work = (M769_PLAYERWORK *)player;
                fn_1_1750(work->playerNo);
            }
        case 2:
            if (MgSeqModeGet() != 8 || !fn_1_1770()) {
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

s32 fn_1_8584(M769_PLAYER *player)
{
    M769_PLAYERPARAM *param;
    M769_PLAYERWORK *work;
    s32 done;
    param = &player->param;
    done = 0;
    switch (player->mode) {
        case 0:
            if (fn_1_1708(player->no) >= 0) {
                fn_1_8A58(player, param->mot[1], 1.0f);
            }
            else {
                fn_1_8A58(player, param->mot[2], 1.0f);
            }
            if (player->fc) {
                work = (M769_PLAYERWORK *)player;
                work->unk248 = 0;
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

void fn_1_869C(OMOBJ *obj)
{
    M769_PLAYERWORK *work;
    M769_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    work->unk244++;
    if (player->motAttr & 0x40000001) {
        if (CharMotionShiftIDGet(work->charNo) < 0) {
            CharModelAttrSet(work->charNo, 0x40000001);
            player->motAttr &= ~0x40000001;
        }
    }
    if (player->unk1A0 && fn_1_8CA4(obj)) {
        player->unk1A0 = 0;
    }
    if (!player->unk1A4) {
        player->savePos = player->pos;
        player->savePos.x += player->unk1C4;
    }
    else {
        player->savePos.x = player->pos.x;
        player->savePos.z = player->pos.z;
    }
    fn_1_87D8(obj);
    CharModelVoicePanSet(work->charNo, fn_1_43C4(&player->pos));
}

void fn_1_87D8(OMOBJ *obj)
{
    M769_PLAYERWORK *work;
    M769_PLAYER *player;
    work = obj->data;
    player = &work->player;
    if (fn_1_C908() || fn_1_C918() > 90.0) {
        fn_1_DD7C(player->no, 0);
        player->unk1B4 = 0;
        player->unk1D4 = player->unk1BC;
        return;
    }
    if (!player->unk1B4) {
        player->unk1B4 = 1;
        player->unk1D4 = player->unk1BC;
        if (player->no == 0) {
            HuAudFXPlay(0x72C);
        }
    }
    if (player->unk1D4 != player->unk1BC) {
        player->unk1D4 = player->unk1BC;
        HuAudFXPlay(lbl_1_data_2A8[player->no]);
    }
    fn_1_DD7C(player->no, 1);
    if (player->unk1BC == 0) {
        fn_1_DDD0(player->no, 1);
        fn_1_DE24(player->no, 0);
    }
    else {
        fn_1_DDD0(player->no, 0);
        fn_1_DE24(player->no, 1);
    }
}

void fn_1_890C(OMOBJ *obj, s32 seNo)
{
    M769_PLAYERWORK *work;
    M769_PLAYER *player;
    s32 id;
    work = obj->data;
    player = &work->player;
    id = CharFXPlayPan(work->charNo, seNo, fn_1_43C4(&player->pos));
    fn_1_54FC(seNo, id, &player->pos, 1, 0);
}

void fn_1_8980(OMOBJ *obj)
{
    M769_PLAYERWORK *work;
    M769_PLAYER *player;
    s32 mdlId;
    HuVecF pos;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    fn_1_953C(player, mdlId);
    if (fn_1_11F4(10)) {
        Hu3DModelCameraSet(mdlId, 1);
    }
    if (player->sub.unk0) {
        Hu3DModelShadowDispOff(mdlId);
    }
    else {
        Hu3DModelShadowDispOn(mdlId);
    }
    pos = player->pos;
    fn_1_16A8(player->no, &pos);
}

void fn_1_8A3C(M769_PLAYER *player)
{
    player->motReq = -1;
    player->motSpeed = 1.0f;
}

void fn_1_8A58(M769_PLAYER *player, s32 motNo, float speed)
{
    player->motReq = motNo;
    player->motSpeed = speed;
}

void fn_1_8A64(M769_PLAYER *player, s32 motNo, float speed)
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

void fn_1_8AB0(OMOBJ *obj)
{
    M769_PLAYERWORK *work;
    M769_PLAYER *player;
    work = obj->data;
    player = &work->player;
    if (player->motReq != -1) {
        fn_1_8B18(obj, player->motReq);
        Hu3DMotionSpeedSet(obj->mdlId[0], player->motSpeed);
    }
}

void fn_1_8B18(OMOBJ *obj, s32 motNo)
{
    M769_PLAYERWORK *work;
    M769_PLAYER *player;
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
    else if (player->motNo != motNo && motNo < 8) {
        if (player->motNo < 0 || fn_1_11F4(11)) {
            shift = 0.0f;
        }
        else {
            shift = 60.0f * lbl_1_data_170[motNo].shift;
        }
        player->motNo = motNo;
        player->motTime = 0;
        motId = obj->mtnId[lbl_1_data_170[motNo].motNo];
        if (motId == -1) {
            player->motNo = -1;
        }
        attr = lbl_1_data_170[motNo].attr;
        player->motAttr = attr;
        attr &= ~0x40000001;
        CharMotionShiftSet(work->charNo, motId, 0.0f, shift, attr);
        CharMotionSpeedSet(work->charNo, 1.0f);
        if (attr & 0x40000004) {
            Hu3DMotionTimeSet(mdlId, Hu3DMotionMotionMaxTimeGet(motId));
        }
    }
}

s32 fn_1_8CA4(OMOBJ *obj)
{
    M769_PLAYERWORK *work;
    M769_PLAYER *player;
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

static inline double M769Absd(float x)
{
    return fabs(x);
}

static inline void M769PlayerMotSet(M769_PLAYER *player, s32 motNo, float speed)
{
    player->motReq = motNo;
    player->motSpeed = speed;
}

void fn_1_8D30(M769_PLAYER *player)
{
    float dist;
    float rotY;
    float tilt;
    float s;
    float velZ;
    float velX;
    float mag;
    float dy;
    float dz;
    float angle;
    M769_PLAYERPARAM *param;
    HuVecF pos;
    HuVecF vel;
    param = &player->param;
    mag = player->stickMag;
    angle = player->stickAngle;
    if (player->no == 0 && !player->unk1B0) {
        player->unk1D0 = HuAudFXPlay(0x72A);
        player->unk1B0 = 1;
    }
    velX = 0.0f;
    velZ = 0.0f;
    s = mag * sin(M_PI * player->stickAngle / 180.0);
    if (fabs(s) > 0.1) {
        if (!fn_1_C908() || fn_1_C918() < 180.0) {
            velX = 11.0 * s;
            velZ = 20.0 * s;
        }
    }
    player->unk1C4 = player->unk1C4 + 0.1 * (velX - player->unk1C4);
    player->unk1C8 = fn_1_58B4(player->unk1C8, velZ, 0.25f);
    if (M769Absd(player->unk1C4) > 1.5) {
        if (player->unk1C4 < 0.0) {
            player->unk1BC = 0;
        }
        else {
            player->unk1BC = 1;
        }
    }
    if (fn_1_C820(player->unk1C0, &player->pos)) {
        if (!fn_1_C908()) {
            player->unk1C0 = fn_1_C994(player->unk1C0, player->unk1BC);
        }
        else {
            M769PlayerMotSet(player, param->mot[0], 1.0f);
            if (player->unk1D0 != -1) {
                HuAudFXFadeOut(player->unk1D0, 100);
                player->unk1D0 = -1;
            }
        }
    }
    dist = M769Absd(player->col.u.actor.oldPos.z - player->pos.z);
    player->unk188 += dist;
    if (dist < 0.5) {
        rotY = 0.0f;
        tilt = 0.0f;
    }
    else {
        rotY = fn_1_5A84(&player->col.u.actor.oldPos, &player->pos);
        dy = player->pos.y - player->col.u.actor.oldPos.y;
        dz = player->pos.z - player->col.u.actor.oldPos.z;
        tilt = (180.0 * (atan2(dz, dy) / M_PI)) - 90.0;
    }
    player->rot.y = fn_1_58B4(player->rot.y, rotY, 0.1f);
    rotY = tilt;
    if (rotY >= 180.0 || rotY < 0.0) {
        rotY = 0.0f;
    }
    player->rot.x = fn_1_58B4(player->rot.x, 0.7 * rotY, 0.1f);
    if (tilt >= 180.0 || tilt < 20.0) {
        tilt = 20.0f;
    }
    player->sub.unkC = fn_1_58B4(player->sub.unkC, tilt, 0.2f);
    dist = 30.0f;
    if (player->unk188 > dist) {
        if ((player->unk188 -= dist) > dist) {
            player->unk188 = dist;
        }
        pos = player->pos;
        pos.y += 30.0;
        pos.z -= 25.0;
        vel.x = vel.z = 0.0f;
        vel.y = 3.0f;
        fn_1_D19C(player->no, &pos, &vel);
    }
}

s32 fn_1_9280(M769_COL *col, M769_COL *other)
{
    OMOBJ *obj;
    M769_PLAYERWORK *work;
    M769_PLAYER *player;
    obj = col->user;
    work = obj->data;
    player = &work->player;
    return 1;
}

void fn_1_92AC(M769_PLAYER *player) { }

void fn_1_92B0(M769_PLAYER *player)
{
    switch (player->comMode) {
        case 0:
            player->comMode++;
            player->unk198 = (s32)(30.0 * M769_RANDF()) + 20;
        case 1:
            if (--player->unk198 > 0) {
                break;
            }
            player->comMode++;
            player->unk198 = (s32)(30.0 * M769_RANDF()) + 10;
            if ((s32)(2.0 * M769_RANDF()) == 0) {
                player->unk19C = 270.0f;
            }
            else {
                player->unk19C = 90.0f;
            }
        case 2:
            player->stickMag = 0.8f;
            player->stickAngle = player->unk19C;
            if (--player->unk198 > 0) {
                break;
            }
            player->comMode--;
            player->unk198 = (s32)(30.0 * M769_RANDF()) + 20;
            break;
    }
}

void fn_1_9508(M769_PLAYER *player)
{
    player->btnDown = 0;
    player->btn = 0;
    player->stickAngle = 0.0f;
    player->stickMag = 0.0f;
}

void fn_1_953C(M769_PLAYER *player, s32 mdlId)
{
    float scale;
    HuVecF pos;
    HuVecF rot;
    if (fn_1_11F4(0)) {
        scale = 0.5f;
    }
    else {
        scale = 1.0f;
    }
    player->rot.y = fmodf(player->rot.y, 360);
    if (player->rot.y < 0.0) {
        player->rot.y += 360.0;
    }
    pos = player->pos;
    pos.x += player->unk1C4;
    rot = player->rot;
    rot.y += player->unk1C8;
    Hu3DModelPosSetV(mdlId, &pos);
    Hu3DModelRotSetV(mdlId, &rot);
    Hu3DModelScaleSet(mdlId, scale, scale, scale);
    player->motTime++;
}

void fn_1_96BC(OMOBJMAN *objman)
{
    s32 *work;
    s32 i;
    OMOBJ **list;
    OMOBJ *obj;
    M769_OBJDATA *data;
    for (list = lbl_1_bss_928, i = 0; i < 128; i++, list++) {
        *list = NULL;
    }
    obj = omAddObjEx(objman, 12, 0, 0, -1, fn_1_97A8);
    lbl_1_bss_B28 = obj;
    obj->stat |= 0x100;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(s32), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(s32));
    for (data = lbl_1_data_30C; data->num != -1; data++) {
        fn_1_97E8(objman, data);
    }
}

void fn_1_97A4(void) { }

void fn_1_97A8(OMOBJ *obj)
{
    s32 *work = obj->data;
    *work = 0;
    obj->objFunc = fn_1_97D4;
}

void fn_1_97D4(OMOBJ *obj)
{
    s32 *work = obj->data;
}

void fn_1_97E8(OMOBJMAN *objman, M769_OBJDATA *data)
{
    s32 motId;
    s32 i;
    M769_MOTDATA *mot;
    M769_PLAYER *player;
    s32 mdlId;
    M769_OBJWORK *work;
    OMOBJ *obj;
    s32 j;
    for (i = 0; i < data->num; i++) {
        obj = omAddObjEx(objman, 12, 1, 5, 0, data->func);
        fn_1_9A40(obj);
        work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M769_OBJWORK), HU_MEMNUM_OVL);
        obj->data = work;
        memset(work, 0, sizeof(M769_OBJWORK));
        obj->stat |= 0x100;
        player = &work->player;
        work->data = data;
        work->no = data->noBase + i;
        player->motNo = -1;
        for (j = 0; j < 1; j++) {
            obj->mdlId[j] = -1;
        }
        for (j = 0; j < 5; j++) {
            obj->mtnId[j] = -1;
        }
        if (data->dataNum >= 0) {
            if (data->local) {
                mdlId = fn_1_569C(data->dataNum);
            }
            else {
                mdlId = Hu3DModelCreateData(data->dataNum);
            }
        }
        else {
            mdlId = -1;
        }
        obj->mdlId[0] = mdlId;
        mot = data->mot;
        if (mot != NULL) {
            for (j = 0; j < 5; j++, mot++) {
                motId = mot->dataNum;
                if (motId == -2) {
                    break;
                }
                if (motId != -1) {
                    obj->mtnId[j] = fn_1_57A4(mdlId, motId);
                }
            }
        }
        if (data->pos != NULL) {
            player->pos = *data->pos;
        }
        work->basePos = player->pos;
        player->rot.y = data->rotY;
        if (mdlId >= 0) {
            Hu3DModelLayerSet(mdlId, data->layer);
            Hu3DModelAttrSet(mdlId, data->attr);
            switch (data->shadow) {
                case 1:
                    Hu3DModelShadowSet(mdlId);
                    break;
                case 2:
                    Hu3DModelShadowMapSet(mdlId);
                    break;
            }
        }
    }
}

void fn_1_9A40(OMOBJ *obj)
{
    s32 i;
    OMOBJ **list;
    for (list = lbl_1_bss_928, i = 0; i < 128; i++, list++) {
        if (*list == NULL) {
            *list = obj;
            break;
        }
    }
}

OMOBJ *fn_1_9A94(s32 kind, s32 no)
{
    s32 i;
    OMOBJ *obj;
    OMOBJ **list;
    M769_OBJWORK *work;
    for (list = lbl_1_bss_928, i = 0; i < 128; i++, list++) {
        obj = *list;
        if (obj != NULL) {
            work = obj->data;
            if (work->data->kind == kind && work->no == no) {
                return obj;
            }
        }
    }
    return NULL;
}
