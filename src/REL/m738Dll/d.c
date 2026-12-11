#include "REL/nomath.h"
#include "REL/m738Dll.h"
#include "game/audio.h"
#include "humath.h"
#include "game/mg/seqman.h"

void fn_1_A2D8(OMOBJ *obj);
void fn_1_A304(OMOBJ *obj);
void fn_1_A33C(OMOBJMAN *objman, M738_OBJDATA *data);
void fn_1_A594(OMOBJ *obj);
OMOBJ *fn_1_A5E8(s32 kind, s32 no);
void fn_1_A670(OMOBJ *obj, s32 motNo);
s32 fn_1_A7D0(OMOBJ *obj);
void fn_1_A864(OMOBJ *obj);
void fn_1_A940(OMOBJ *obj);
void fn_1_A944(OMOBJ *obj);
void fn_1_A980(OMOBJ *obj);
void fn_1_ABF4(OMOBJ *obj);
void fn_1_AD44(OMOBJ *obj);
void fn_1_AF40(OMOBJ *obj);
void fn_1_B114(OMOBJ *obj);
void fn_1_B388(OMOBJ *obj);
void fn_1_B38C(OMOBJ *obj);
void fn_1_B430(OMOBJ *obj);
void fn_1_B434(OMOBJ *obj);
void fn_1_B57C(OMOBJ *obj);
void fn_1_C33C(M738_COL *col, M738_COL *other);
void fn_1_C3A8(OMOBJ *obj);
M738_OBJWORK *fn_1_C4A8(void *self, HuVecF *pos, float angle, float range, float maxDist, s32 nearest);

extern M738_MOTDATA lbl_1_data_6BC[];
extern M738_COL lbl_1_bss_430[8];
extern s32 lbl_1_bss_BB0[2];
extern s32 lbl_1_bss_BB8;
extern void *lbl_1_bss_BBC[2];
extern OMOBJ *lbl_1_bss_BC4[3];
extern s32 lbl_1_bss_BD0;
extern s32 lbl_1_bss_BD4;
extern OMOBJ *lbl_1_bss_BD8[128];
extern OMOBJ *lbl_1_bss_DD8;

M738_OBJDATA lbl_1_data_6E0[10] = {
    { 1, 0, 4, 0, 2, 0, 0, -1, NULL, NULL, 0.0f, fn_1_B114 },
    { 1, 0, 0, 0, 1, 0x40000001, 0, 0x740001, NULL, NULL, 0.0f, fn_1_A944 },
    { 1, 0, 0, 1, 6, 0, 0, 0x740002, NULL, NULL, 0.0f, fn_1_A940 },
    { 1, 0, 1, 0, 1, 0x40000002, 0, 0x740003, NULL, NULL, 0.0f, fn_1_ABF4 },
    { 1, 0, 1, 1, 1, 0x40000002, 0, 0x740004, NULL, NULL, 0.0f, fn_1_ABF4 },
    { 1, 0, 2, 0, 1, 0x40000002, 0, 0x740006, NULL, NULL, 0.0f, fn_1_AD44 },
    { 1, 0, 2, 1, 1, 0x40000002, 0, 0x740005, NULL, NULL, 0.0f, fn_1_AD44 },
    { 1, 0, 3, 0, 2, 0, 0, -1, NULL, NULL, 0.0f, fn_1_AF40 },
    { 3, 1, 5, 0, 2, 0, 1, 0x740007, NULL, (HuVecF *)lbl_1_data_6BC, 0.0f, fn_1_B434 },
    { -1 },
};

s32 lbl_1_data_898[2] = { 0x61A, 0x61B };

M738_COLSEG lbl_1_data_8A0[16] = {
    { { -1500.0f, 0.0f, -420.0f }, 1 },
    { { -806.0f, 0.0f, -420.0f }, 1 },
    { { -790.0f, 0.0f, -463.0f }, 1 },
    { { -766.0f, 0.0f, -502.0f }, 1 },
    { { -733.0f, 0.0f, -537.0f }, 1 },
    { { -695.0f, 0.0f, -561.0f }, 1 },
    { { -654.0f, 0.0f, -573.0f }, 1 },
    { { -613.0f, 0.0f, -578.0f }, 1 },
    { { 613.0f, 0.0f, -578.0f }, 1 },
    { { 654.0f, 0.0f, -573.0f }, 1 },
    { { 695.0f, 0.0f, -561.0f }, 1 },
    { { 733.0f, 0.0f, -537.0f }, 1 },
    { { 766.0f, 0.0f, -502.0f }, 1 },
    { { 790.0f, 0.0f, -463.0f }, 1 },
    { { 806.0f, 0.0f, -420.0f }, 1 },
    { { 1500.0f, 0.0f, -420.0f }, 0 },
};
M738_COLSEG lbl_1_data_BA0[16] = {
    { { 1500.0f, 0.0f, 420.0f }, 1 },
    { { 806.0f, 0.0f, 420.0f }, 1 },
    { { 790.0f, 0.0f, 463.0f }, 1 },
    { { 766.0f, 0.0f, 502.0f }, 1 },
    { { 733.0f, 0.0f, 537.0f }, 1 },
    { { 695.0f, 0.0f, 561.0f }, 1 },
    { { 654.0f, 0.0f, 573.0f }, 1 },
    { { 613.0f, 0.0f, 578.0f }, 1 },
    { { -613.0f, 0.0f, 578.0f }, 1 },
    { { -654.0f, 0.0f, 573.0f }, 1 },
    { { -695.0f, 0.0f, 561.0f }, 1 },
    { { -733.0f, 0.0f, 537.0f }, 1 },
    { { -766.0f, 0.0f, 502.0f }, 1 },
    { { -790.0f, 0.0f, 463.0f }, 1 },
    { { -806.0f, 0.0f, 420.0f }, 1 },
    { { -1500.0f, 0.0f, 420.0f }, 0 },
};
M738_COLSEG lbl_1_data_EA0[2] = {
    { { -1080.0f, 0.0f, 1000.0f }, 1 },
    { { -1080.0f, 0.0f, -1000.0f }, 0 },
};
M738_COLSEG lbl_1_data_F00[2] = {
    { { 1080.0f, 0.0f, -1000.0f }, 1 },
    { { 1080.0f, 0.0f, 1000.0f }, 0 },
};
M738_COLSEG lbl_1_data_F60[2] = {
    { { 0.0f, 0.0f, -1000.0f }, 1 },
    { { 0.0f, 0.0f, 1000.0f }, 0 },
};
M738_COLSEG lbl_1_data_FC0[2] = {
    { { -806.0f, 0.0f, 1000.0f }, 1 },
    { { -806.0f, 0.0f, -1000.0f }, 0 },
};
M738_COLSEG lbl_1_data_1020[2] = {
    { { 0.0f, 0.0f, 1000.0f }, 1 },
    { { 0.0f, 0.0f, -1000.0f }, 0 },
};
M738_COLSEG lbl_1_data_1080[2] = {
    { { 806.0f, 0.0f, -1000.0f }, 1 },
    { { 806.0f, 0.0f, 1000.0f }, 0 },
};

s32 lbl_1_data_10E0[2] = { 0x61E, 0x61D };
HuVecF lbl_1_data_10E8[2] = { { 394.0f, 75.0f, -800.0f }, { -394.0f, 75.0f, -800.0f } };
HuVecF lbl_1_data_1100[2] = { { 0.0f, 0.0f, 13.333333f }, { 0.0f, 0.0f, 13.333333f } };

void fn_1_A1D4(OMOBJMAN *objman)
{
    s32 *work;
    s32 i;
    OMOBJ **list;
    OMOBJ *obj;
    M738_OBJDATA *data;
    for (list = lbl_1_bss_BD8, i = 0; i < 128; i++, list++) {
        *list = NULL;
    }
    obj = omAddObjEx(objman, 12, 0, 0, -1, fn_1_A2D8);
    lbl_1_bss_DD8 = obj;
    obj->stat |= 0x100;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(s32), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(s32));
    for (data = lbl_1_data_6E0; data->num != -1; data++) {
        fn_1_A33C(objman, data);
    }
    lbl_1_bss_BD4 = -1;
    fn_1_B38C(obj);
}

void fn_1_A2D4(void) { }

void fn_1_A2D8(OMOBJ *obj)
{
    s32 *work = obj->data;
    *work = 0;
    obj->objFunc = fn_1_A304;
}

void fn_1_A304(OMOBJ *obj)
{
    s32 *work = obj->data;
    fn_1_B430(obj);
}

void fn_1_A33C(OMOBJMAN *objman, M738_OBJDATA *data)
{
    s32 motId;
    s32 i;
    M738_MOTDATA *mot;
    M738_PLAYER *player;
    s32 mdlId;
    M738_OBJWORK *work;
    OMOBJ *obj;
    s32 j;
    for (i = 0; i < data->num; i++) {
        obj = omAddObjEx(objman, 12, 1, 6, 0, data->func);
        fn_1_A594(obj);
        work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M738_OBJWORK), HU_MEMNUM_OVL);
        obj->data = work;
        memset(work, 0, sizeof(M738_OBJWORK));
        obj->stat |= 0x100;
        player = &work->player;
        work->data = data;
        work->no = data->noBase + i;
        player->motNo = -1;
        for (j = 0; j < 1; j++) {
            obj->mdlId[j] = -1;
        }
        for (j = 0; j < 6; j++) {
            obj->mtnId[j] = -1;
        }
        if (data->dataNum >= 0) {
            if (data->local) {
                mdlId = fn_1_4B64(data->dataNum);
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
            for (j = 0; j < 6; j++, mot++) {
                motId = mot->dataNum;
                if (motId == -2) {
                    break;
                }
                if (motId != -1) {
                    obj->mtnId[j] = fn_1_4C6C(mdlId, motId);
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

void fn_1_A594(OMOBJ *obj)
{
    s32 i;
    OMOBJ **list;
    for (list = lbl_1_bss_BD8, i = 0; i < 128; i++, list++) {
        if (*list == NULL) {
            *list = obj;
            break;
        }
    }
}

OMOBJ *fn_1_A5E8(s32 kind, s32 no)
{
    s32 i;
    OMOBJ *obj;
    OMOBJ **list;
    M738_OBJWORK *work;
    for (list = lbl_1_bss_BD8, i = 0; i < 128; i++, list++) {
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

void fn_1_A670(OMOBJ *obj, s32 motNo)
{
    M738_PLAYER *player;
    M738_MOTDATA *mot;
    u32 attr;
    M738_OBJWORK *work;
    s32 mdlId;
    s32 motId;
    work = obj->data;
    player = &work->player;
    if (motNo == -1) {
        player->motNo = -1;
    }
    else if (player->motNo != motNo && motNo < 6) {
        motId = obj->mtnId[motNo];
        work->time = 0;
        player->motTime = 0;
        if (motId == -1) {
            player->motNo = -1;
        }
        else {
            mot = &work->data->mot[motNo];
            attr = mot->attr;
            mdlId = obj->mdlId[0];
            if (player->motNo < 0 || 0.0 == mot->shift || fn_1_F24(8)) {
                Hu3DMotionSet(mdlId, motId);
                if (attr != 0) {
                    Hu3DModelAttrSet(mdlId, attr);
                }
            }
            else {
                Hu3DMotionShiftSet(mdlId, motId, 0.0f, 60.0f * mot->shift, attr);
            }
            if (attr & 0x40000004) {
                Hu3DMotionTimeSet(mdlId, Hu3DMotionMotionMaxTimeGet(motId));
            }
            player->motNo = motNo;
        }
    }
}

s32 fn_1_A7D0(OMOBJ *obj)
{
    M738_PLAYER *player;
    s32 mdlId;
    M738_OBJWORK *work;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    if (player->motNo == -1) {
        return 1;
    }
    if (Hu3DMotionEndCheck(mdlId) && Hu3DMotionShiftIDGet(mdlId) < 0) {
        return 1;
    }
    return 0;
}

void fn_1_A864(OMOBJ *obj)
{
    s32 mdlId;
    M738_OBJWORK *work;
    M738_PLAYER *player;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    player->rot.y = fmodf(player->rot.y, 360);
    player->rot.x = player->rot.z = 0.0f;
    Hu3DModelPosSetV(mdlId, &player->pos);
    Hu3DModelRotSetV(mdlId, &player->rot);
    work->time++;
}

void fn_1_A940(OMOBJ *obj) { }

void fn_1_A944(OMOBJ *obj)
{
    M738_OBJWORK *work = obj->data;
    s32 mdlId = obj->mdlId[0];
    lbl_1_bss_BD4 = mdlId;
    obj->objFunc = fn_1_A980;
}

void fn_1_A980(OMOBJ *obj)
{
    M738_OBJWORK *work;
    s32 mdlId;
    float start;
    float time;
    float end;
    work = obj->data;
    mdlId = obj->mdlId[0];
    if (fn_1_F24(7)) {
        Hu3DModelAttrSet(mdlId, 0x40000002);
        Hu3DMotionTimeSet(mdlId, 0.0f);
    }
    else if (!work->unk21C) {
        start = 240.0f;
        time = Hu3DMotionTimeGet(mdlId);
        if (time >= start) {
            end = 357.0f;
            Hu3DMotionStartEndSet(mdlId, start, end);
            work->unk21C = 1;
        }
    }
    switch (work->mode) {
        case 0:
            work->mode++;
            work->timer = 0;
            work->seNo = HuAudFXPlay(0x614);
        case 1:
            if (Hu3DMotionTimeGet(mdlId) < 180.0) {
                break;
            }
            work->mode++;
            work->timer = 0;
            fn_1_F3C(0);
        case 2:
            if (++work->timer < 6.0) {
                break;
            }
            work->mode++;
            work->timer = 0;
            fn_1_F3C(1);
        case 3:
            if (++work->timer < 18.0) {
                break;
            }
            work->mode++;
            work->timer = 0;
            fn_1_F3C(3);
        case 4:
            if (fn_1_F24(6) && work->seNo != -1) {
                HuAudFXStop(work->seNo);
                work->seNo = -1;
            }
            break;
    }
}

void fn_1_ABF4(OMOBJ *obj)
{
    M738_OBJWORK *work;
    s32 mdlId;
    work = obj->data;
    mdlId = obj->mdlId[0];
    switch (work->mode) {
        case 0:
            work->mode++;
            Hu3DModelAttrSet(mdlId, 0x40000002);
            Hu3DMotionTimeSet(mdlId, 0.0f);
        case 1:
            if (!lbl_1_bss_BB0[work->no]) {
                break;
            }
            work->mode++;
            Hu3DModelAttrReset(mdlId, 0x40000002);
            HuAudFXPlay(lbl_1_data_898[work->no]);
        case 2:
            if (!Hu3DMotionEndCheck(mdlId)) {
                break;
            }
            work->mode--;
            lbl_1_bss_BB0[work->no] = 0;
            Hu3DModelAttrSet(mdlId, 0x40000002);
            Hu3DMotionTimeSet(mdlId, 0.0f);
            break;
    }
}

void fn_1_AD44(OMOBJ *obj)
{
    M738_OBJWORK *work;
    s32 mdlId;
    work = obj->data;
    mdlId = obj->mdlId[0];
    switch (work->mode) {
        case 0:
            work->mode++;
            Hu3DModelAttrSet(mdlId, 0x40000002);
            Hu3DMotionTimeSet(mdlId, 0.0f);
        case 1:
            if (lbl_1_bss_BBC[work->no] == NULL) {
                break;
            }
            work->mode++;
            work->timer = 0;
        case 2:
            if (++work->timer < 48.0) {
                break;
            }
            work->mode++;
            Hu3DModelAttrReset(mdlId, 0x40000002);
        case 3:
            if (!fn_1_F24(7) && !Hu3DMotionEndCheck(mdlId)) {
                break;
            }
            Hu3DModelAttrSet(mdlId, 0x40000002);
            Hu3DMotionTimeSet(mdlId, 0.0f);
            work->mode++;
        case 4:
            if (fn_1_F98() < 120.0) {
                break;
            }
            if (fn_1_F24(7)) {
                break;
            }
            lbl_1_bss_BBC[work->no] = NULL;
            work->mode = 1;
            break;
    }
}

void fn_1_AF40(OMOBJ *obj)
{
    M738_OBJWORK *work;
    work = obj->data;
    switch (work->mode) {
        case 0:
            work->mode++;
            work->timer = 0;
            work->rate = 0.0f;
            work->seNo = -1;
        case 1:
            if (!fn_1_F24(0)) {
                break;
            }
            work->mode++;
            work->timer = 0;
            work->seNo = HuAudFXPlay(0x615);
        case 2:
            work->rate += 0.1;
            if (work->rate > 1.0) {
                work->rate = 1.0f;
            }
            if (++work->timer < 30.0) {
                break;
            }
            work->mode++;
        case 3:
            work->rate += 0.02 * (0.5 - work->rate);
            if (fn_1_F24(6)) {
                work->mode++;
                work->rate = 0.0f;
                if (work->seNo != -1) {
                    HuAudFXStop(work->seNo);
                    work->seNo = -1;
                }
            }
            break;
    }
    fn_1_D224(work->rate);
}

void fn_1_B114(OMOBJ *obj)
{
    static const M738_COLPOLYINIT wall0 = { 1, 0x4F, 2, 0, 11, NULL, NULL, NULL, 0, 1, 0, 0, 1.0f, lbl_1_data_8A0 };
    static const M738_COLPOLYINIT wall1 = { 1, 0x4F, 3, 0, 11, NULL, NULL, NULL, 0, 1, 0, 0, 0.0f, lbl_1_data_EA0 };
    static const M738_COLPOLYINIT wall2 = { 1, 0x8F, 3, 2, 11, NULL, NULL, NULL, 0, 1, 0, 0, 0.0f, lbl_1_data_F60 };
    static const M738_COLPOLYINIT wall3 = { 1, 0x10F, 3, 4, 11, NULL, NULL, NULL, 0, 1, 0, 0, 0.0f, lbl_1_data_1020 };
    M738_COL *col = lbl_1_bss_430;
    memset(col, 0, sizeof(lbl_1_bss_430));
    *(M738_COLPOLYINIT *)col = wall0;
    fn_1_FA38(col++);
    *(M738_COLPOLYINIT *)col = wall0;
    col->no++;
    col->u.poly.seg = lbl_1_data_BA0;
    fn_1_FA38(col++);
    *(M738_COLPOLYINIT *)col = wall1;
    fn_1_FA38(col++);
    *(M738_COLPOLYINIT *)col = wall1;
    col->no++;
    col->u.poly.seg = lbl_1_data_F00;
    fn_1_FA38(col++);
    *(M738_COLPOLYINIT *)col = wall2;
    fn_1_FA38(col++);
    *(M738_COLPOLYINIT *)col = wall2;
    col->no++;
    col->u.poly.seg = lbl_1_data_FC0;
    fn_1_FA38(col++);
    *(M738_COLPOLYINIT *)col = wall3;
    fn_1_FA38(col++);
    *(M738_COLPOLYINIT *)col = wall3;
    col->no++;
    col->u.poly.seg = lbl_1_data_1080;
    fn_1_FA38(col++);
    obj->objFunc = fn_1_B388;
}

void fn_1_B388(OMOBJ *obj) { }

void fn_1_B38C(OMOBJ *obj)
{
    s32 i;
    lbl_1_bss_BD0 = -1;
    lbl_1_bss_BB8 = 1;
    for (i = 0; i < 3; i++) {
        lbl_1_bss_BC4[i] = NULL;
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_BBC[i] = NULL;
        lbl_1_bss_BB0[i] = 0;
    }
}

void fn_1_B430(OMOBJ *obj) { }

void fn_1_B434(OMOBJ *obj)
{
    M738_COL *col;
    M738_PLAYER *player;
    M738_OBJWORK *work;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    lbl_1_bss_BC4[work->no] = obj;
    player->camBit = fn_1_F74(0);
    col = &player->col;
    col->flags = 0;
    col->mask = fn_1_F80(0) | 0x200 | 0x40;
    col->id = 1;
    col->no = work->no;
    col->type = 0;
    col->user = obj;
    col->func = (void (*)(void *))fn_1_C3A8;
    col->u.actor.hook = fn_1_C33C;
    col->u.actor.pos = &player->pos;
    col->u.actor.vel = &player->vel;
    col->u.actor.oldPos = player->pos;
    col->u.actor.radius = 80.0f;
    col->u.actor.unk4C = 0.0f;
    col->u.actor.height = 30.0f;
    col->u.actor.weight = 1.0f;
    fn_1_F9C0(col);
    obj->objFunc = fn_1_B57C;
}

void fn_1_B57C(OMOBJ *obj)
{
    M738_OBJWORK *work;
    M738_PLAYER *player;
    s32 mdlId;
    s32 maxTime;
    s32 height;
    float t;
    float vx;
    float vz;
    float speed;
    HuVecF pos;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    maxTime = 60;
    height = 250;
    switch (work->mode) {
        case 0:
            work->timer = 0;
            work->rate = 0.0f;
            work->dir = 1.0f;
            work->ang1 = 0.0f;
            work->ang2 = 0.0f;
            work->active = 0;
            if (work->no == 0) {
                work->mode = 2;
                work->spin = 1;
                player->col.flags = 1;
            }
            else {
                work->mode++;
                Hu3DModelAttrSet(mdlId, 1);
                work->spin = 0;
            }
            break;
        case 1:
            if (work->no >= lbl_1_bss_BB8) {
                break;
            }
            if (lbl_1_bss_BD0 == -1) {
                work->unk21C = frand() & 1;
            }
            else {
                work->unk21C = (lbl_1_bss_BD0 + 1) & 1;
            }
            work->mode = 5;
            break;
        case 2:
            if (!fn_1_F24(1)) {
                break;
            }
            work->mode++;
            work->timer = 0;
        case 3:
            t = (float)player->time * (1.0 / (float)maxTime);
            if (t < 0.5) {
                if (work->rate < 25.0) {
                    work->rate += 2.0;
                }
                t = HuSin(180.0 * t);
            }
            else {
                t = 2.0 * (t - 0.5);
                t = 0.5 * (1.0 + HuCos(180.0 * t));
            }
            player->pos.y = t * height;
            if (++player->time < maxTime) {
                break;
            }
            work->mode++;
            work->timer = 0;
            player->vel.y = -21.792555f;
            fn_1_F3C(2);
            work->active = 1;
        case 4:
            if (fn_1_F24(7)) {
                player->pos.x = 0.0f;
                player->pos.y = 0.0f;
                player->pos.z = 0.0f;
                player->vel.x = player->vel.y = player->vel.z = 0.0f;
                player->col.flags = 0;
                if (work->no != 0) {
                    Hu3DModelAttrSet(mdlId, 1);
                }
            }
            else if (MgSeqModeGet() != 5) {
                player->vel.x *= 0.9;
                player->vel.z *= 0.9;
            }
            else {
                if (fabs(player->pos.x) > 806.0) {
                    speed = 0.16666667f;
                    player->vel.x += (player->pos.x >= 0.0) ? speed : -speed;
                }
                if (fabs(player->pos.x) > 980.0000000000001) {
                    lbl_1_bss_BD0 = work->unk21C = (player->pos.x >= 0.0) ? 0 : 1;
                    fn_1_DC1C(work->unk21C, 1);
                    lbl_1_bss_BB0[lbl_1_bss_BD0] = 1;
                    work->mode++;
                    work->timer = 0;
                    work->active = 0;
                    player->col.flags &= ~1;
                    Hu3DModelAttrSet(mdlId, 1);
                    work->spin = 0;
                    HuAudFXPlay(0x61C);
                }
            }
            break;
        case 5:
            if (fn_1_F98() < 120.0) {
                break;
            }
            if (fn_1_F24(7)) {
                break;
            }
            if (lbl_1_bss_BBC[work->unk21C] != NULL) {
                break;
            }
            lbl_1_bss_BBC[work->unk21C] = work;
            work->mode++;
            work->timer = 0;
        case 6:
            if (fn_1_F24(7)) {
                break;
            }
            if (++work->timer < 90) {
                break;
            }
            work->mode++;
            player->pos = lbl_1_data_10E8[work->unk21C];
            player->vel = lbl_1_data_1100[work->unk21C];
            player->col.mask &= ~0x40;
            player->col.u.actor.oldPos = player->pos;
            player->col.u.actor.weight = 0.0f;
            player->col.flags |= 1;
            Hu3DModelAttrReset(mdlId, 1);
            work->spin = 1;
            HuAudFXPlay(lbl_1_data_10E0[work->unk21C]);
            break;
        case 7:
            player->vel.y = 1.0896277f;
            if (player->pos.z - 80.0 < -578.0) {
                break;
            }
            work->mode = 4;
            player->col.mask |= 0x40;
            player->col.u.actor.weight = 1.0f;
            work->active = 1;
            break;
    }
    if (work->spin) {
        player->rot.x = work->rate * HuSin(work->ang1);
        player->rot.z = work->rate * HuSin(work->ang2);
        work->rate *= 0.95;
        work->ang1 = fmodf(3.0 + work->ang1, 360);
        work->ang2 = fmodf(5.0 + work->ang2, 360);
        vx = player->vel.x;
        vz = player->vel.z;
        speed = sqrtf(vx * vx + vz * vz);
        player->rot.y += 0.03 * speed * work->dir;
        if (fn_1_F24(2)) {
            player->vel.x *= 0.995;
            player->vel.y -= 1.0896277777777779;
            player->vel.z *= 0.995;
            if (!fn_1_F24(7)) {
                speed = 0.05f;
                vx = speed * M738_RANDS();
                vz = speed * M738_RANDS();
                if (fabs(player->pos.x) > 80.0) {
                    speed *= 0.02;
                    vx += (player->pos.x < 0.0) ? speed : -speed;
                }
                player->vel.x += vx;
                player->vel.z += vz;
            }
            PSVECAdd(&player->pos, &player->vel, &player->pos);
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
        if (PSVECMag(&player->vel) > 25.0) {
            pos = player->pos;
            speed = 56.0f;
            pos.x += speed * M738_RANDS();
            pos.z += speed * M738_RANDS();
            fn_1_D254(&pos, &player->vel);
        }
    }
    fn_1_8B40(player);
}

void fn_1_C33C(M738_COL *col, M738_COL *other)
{
    OMOBJ *obj = col->user;
    M738_OBJWORK *work = obj->data;
    work->dir *= -1.0;
    fn_1_856C(col, other);
}

void fn_1_C3A8(OMOBJ *obj)
{
    M738_OBJWORK *work;
    s32 mdlId;
    M738_PLAYER *player;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    player->rot.y = fmodf(player->rot.y, 360);
    if (player->rot.y < 0.0) {
        player->rot.y += 360.0;
    }
    Hu3DModelPosSetV(mdlId, &player->pos);
    Hu3DModelRotSetV(mdlId, &player->rot);
}

s32 fn_1_C498(void)
{
    return lbl_1_bss_BD4;
}

M738_OBJWORK *fn_1_C4A8(void *self, HuVecF *pos, float angle, float range, float maxDist, s32 nearest)
{
    OMOBJ *obj;
    M738_OBJWORK *work;
    s32 i;
    M738_OBJWORK *player;
    M738_OBJWORK *nearObj;
    M738_OBJWORK *farObj;
    float dx;
    float dz;
    float dist;
    float minDist;
    float maxFound;
    nearObj = NULL;
    farObj = NULL;
    minDist = 100000.0f;
    maxFound = 0.0f;
    for (i = 0; i < 3; i++) {
        obj = lbl_1_bss_BC4[i];
        if (obj == NULL) {
            continue;
        }
        work = obj->data;
        if (work == NULL) {
            continue;
        }
        if (!work->active) {
            continue;
        }
        player = work;
        if (player == NULL || player == self) {
            continue;
        }
        dx = player->player.pos.x - pos->x;
        dz = player->player.pos.z - pos->z;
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
            nearObj = player;
        }
        if (dist > maxFound) {
            maxFound = dist;
            farObj = player;
        }
    }
    if (nearest) {
        return nearObj;
    }
    else {
        return farObj;
    }
}
