#include "REL/nomath.h"
#include "REL/m772Dll.h"
#include "game/audio.h"
#include "game/hsfex.h"
#include "game/charman.h"
#include "game/mg/seqman.h"
#include "humath.h"

void Hu3DModelShadowMapReset(HU3D_MODELID modelId);

/* main.c */
s32 fn_1_1218(s32 no);
void fn_1_153C(u32 no, s32 a, s32 b);
void fn_1_14D8(s32 no, HuVecF *pos);
s32 fn_1_1524(s32 no);
/* b.c */
s32 fn_1_54D4(s32 dataNum);
s32 fn_1_55DC(s32 mdlId, s32 dataNum);
/* d.c */
void fn_1_A7C0(OMOBJ *obj);
void fn_1_A7EC(OMOBJ *obj);
void fn_1_A800(OMOBJMAN *objman, M772_OBJDATA *data);
void fn_1_AA58(OMOBJ *obj);
void fn_1_AB34(OMOBJ *obj, s32 motNo);

void fn_1_14AC(s32 no, HuVecF *pos);
/* b.c */
void fn_1_17F8(s32 mdlId, char *name, s32 flag);
/* c.c */
void fn_1_86F8(M772_PLAYER *player, s32 motNo, float speed);
/* b.c */
float fn_1_56EC(float a, float b, float t);
s32 fn_1_4B80(s32 seNo, HuVecF *pos);
/* c.c */
void fn_1_A290(M772_PLAYER *player, s32 mdlId);
void fn_1_74CC(M772_PLAYER *player);
s32 fn_1_A494(u32 no);
s32 fn_1_A514(u32 no);
s32 fn_1_95E4(M772_COL *col, M772_COL *other);
/* e.c */
void fn_1_E950(HuVecF *pos, HuVecF *vel);
/* d.c */
void fn_1_AFD8(OMOBJ *obj);
void fn_1_B314(OMOBJ *obj);
void fn_1_B75C(OMOBJ *obj);
void fn_1_BFEC(OMOBJ *obj);
void fn_1_B630(OMOBJ *obj);
void fn_1_B298(OMOBJ *obj);
void fn_1_D37C(OMOBJ *obj);
void fn_1_D9C4(OMOBJ *obj);
/* f.c */
s32 fn_1_111AC(M772_COL *col);
s32 fn_1_11134(M772_COL *col);
M772_COL *fn_1_112F8(u32 id, s32 no);

typedef struct M772Effect_s {
    s32 time;
    s32 unk4;
    s32 unk8;
    HuVecF pos;
    HuVecF unk18;
    float unk24;
    float unk28;
    float unk2C;
    s32 mdlId;
} M772_EFFECT;

typedef struct M772ColLine_s {
    u32 flags;
    u32 mask;
    u32 id;
    s32 no;
    s32 type;
    void *user;
    void *owner;
    void (*func)(void *user);
    s32 hit;
    float radius;
    s32 num;
    HuVecF *pt;
    HuVecF near0;
    HuVecF near1;
} M772_COLLINE;

typedef struct M772ColPolyInit_s {
    u32 flags;
    u32 mask;
    u32 id;
    s32 no;
    s32 type;
    void *user;
    void *owner;
    void (*func)(void *user);
    s32 hit;
    s32 axis;
    s32 init;
    s32 closed;
    float unk30;
    M772_COLSEG *seg;
    s32 segNum;
    s32 groundOn;
    HuVecF unk3C;
    HuVecF unk48;
    HuVecF unk54;
} M772_COLPOLYINIT;

extern s32 lbl_1_bss_580[2][20];
extern OMOBJ *lbl_1_bss_4E0[2][20];
extern M772_COLINIT lbl_1_bss_620[6];
extern M772_COLINIT lbl_1_bss_BD8[14];
extern M772_COLSEG *lbl_1_data_7A4[];
extern M772_COLSEG *lbl_1_data_B1C[];
extern M772_COLSEG *lbl_1_data_1040[];
extern M772_COLSEG *lbl_1_data_10FC[];
extern HuVecF *lbl_1_data_1190[6];
extern char lbl_1_data_1244[];
extern M772_PLAYERPARAM lbl_1_data_2BC;
extern OMOBJ *lbl_1_bss_1930[128];
extern OMOBJ *lbl_1_bss_1B30;
extern M772_OBJDATA lbl_1_data_3A0[];

void fn_1_A6D4(OMOBJMAN *objman)
{
    s32 *work;
    s32 i;
    OMOBJ **list;
    OMOBJ *obj;
    M772_OBJDATA *data;
    for (list = lbl_1_bss_1930, i = 0; i < 128; i++, list++) {
        *list = NULL;
    }
    obj = omAddObjEx(objman, 12, 0, 0, -1, fn_1_A7C0);
    lbl_1_bss_1B30 = obj;
    obj->stat |= 0x100;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(s32), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(s32));
    for (data = lbl_1_data_3A0; data->num != -1; data++) {
        fn_1_A800(objman, data);
    }
}

void fn_1_A7BC(void) { }

void fn_1_A7C0(OMOBJ *obj)
{
    s32 *work = obj->data;
    *work = 0;
    obj->objFunc = fn_1_A7EC;
}

void fn_1_A7EC(OMOBJ *obj)
{
    s32 *work = obj->data;
}

void fn_1_A800(OMOBJMAN *objman, M772_OBJDATA *data)
{
    s32 motId;
    s32 i;
    M772_MOTDATA *mot;
    M772_PLAYER *player;
    s32 mdlId;
    M772_OBJWORK *work;
    OMOBJ *obj;
    s32 j;
    for (i = 0; i < data->num; i++) {
        obj = omAddObjEx(objman, 12, 1, 12, 0, data->func);
        fn_1_AA58(obj);
        work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M772_OBJWORK), HU_MEMNUM_OVL);
        obj->data = work;
        memset(work, 0, sizeof(M772_OBJWORK));
        obj->stat |= 0x100;
        player = &work->player;
        work->data = data;
        work->no = data->noBase + i;
        player->motNo = -1;
        for (j = 0; j < 1; j++) {
            obj->mdlId[j] = -1;
        }
        for (j = 0; j < 12; j++) {
            obj->mtnId[j] = -1;
        }
        if (data->dataNum >= 0) {
            if (data->local) {
                mdlId = fn_1_54D4(data->dataNum);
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
            for (j = 0; j < 12; j++, mot++) {
                motId = mot->dataNum;
                if (motId == -2) {
                    break;
                }
                if (motId != -1) {
                    obj->mtnId[j] = fn_1_55DC(mdlId, motId);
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

void fn_1_AA58(OMOBJ *obj)
{
    s32 i;
    OMOBJ **list;
    for (list = lbl_1_bss_1930, i = 0; i < 128; i++, list++) {
        if (*list == NULL) {
            *list = obj;
            break;
        }
    }
}

OMOBJ *fn_1_AAAC(s32 kind, s32 no)
{
    s32 i;
    OMOBJ *obj;
    OMOBJ **list;
    M772_OBJWORK *work;
    for (list = lbl_1_bss_1930, i = 0; i < 128; i++, list++) {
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
void fn_1_AB34(OMOBJ *obj, s32 motNo)
{
    M772_PLAYER *player;
    M772_MOTDATA *mot;
    u32 attr;
    M772_OBJWORK *work;
    s32 mdlId;
    s32 motId;
    work = obj->data;
    player = &work->player;
    if (motNo == -1) {
        player->motNo = -1;
    }
    else if (player->motNo != motNo && motNo < 12) {
        motId = obj->mtnId[motNo];
        work->time = 0;
        player->motTime = 0;
        if (motId == -1) {
            player->motNo = -1;
        }
        else {
            mdlId = obj->mdlId[0];
            mot = &work->data->mot[motNo];
            attr = mot->attr;
            player->motAttr = attr;
            if (player->motNo < 0 || 0.0 == mot->shift || fn_1_1218(4)) {
                Hu3DMotionSet(mdlId, motId);
                Hu3DModelAttrSet(mdlId, attr);
            }
            else {
                attr &= ~0x40000001;
                Hu3DMotionShiftSet(mdlId, motId, 0.0f, 60.0f * mot->shift, attr);
            }
            if (attr & 0x40000004) {
                Hu3DMotionTimeSet(mdlId, Hu3DMotionMotionMaxTimeGet(motId));
            }
            player->motNo = motNo;
        }
    }
}

s32 fn_1_AC9C(OMOBJ *obj)
{
    M772_PLAYER *player;
    s32 mdlId;
    M772_OBJWORK *work;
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

static inline s32 M772ObjMotEndCheck(OMOBJ *obj)
{
    M772_PLAYER *player;
    s32 mdlId;
    M772_OBJWORK *work;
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

void fn_1_AD30(OMOBJ *obj)
{
    M772_PLAYER *player;
    s32 mdlId;
    M772_OBJWORK *work;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    if ((player->motAttr & 0x40000001) && Hu3DMotionShiftIDGet(mdlId) < 0) {
        Hu3DModelAttrSet(mdlId, 0x40000001);
        player->motAttr &= ~0x40000001;
    }
    if (player->motWait) {
        if (M772ObjMotEndCheck(obj)) {
            player->motWait = 0;
        }
    }
}

static inline void M772ObjModelSet(OMOBJ *obj)
{
    M772_OBJWORK *work;
    M772_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    Hu3DModelPosSetV(mdlId, &player->pos);
    Hu3DModelRotSetV(mdlId, &player->rot);
    work->time++;
}

void fn_1_AE30(OMOBJ *obj)
{
    M772_OBJWORK *work;
    M772_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    Hu3DModelPosSetV(mdlId, &player->pos);
    Hu3DModelRotSetV(mdlId, &player->rot);
    work->time++;
}

void fn_1_AEA4(s32 mdlId, char *name, HuVecF *pos, HuVecF *rot)
{
    HSF_OBJECT *hsfObj = Hu3DModelObjPtrGet(mdlId, name);
    if (hsfObj != NULL) {
        if (pos != NULL) {
            pos->x = hsfObj->mesh.base.pos.x;
            pos->y = hsfObj->mesh.base.pos.y;
            pos->z = hsfObj->mesh.base.pos.z;
        }
        if (rot != NULL) {
            rot->x = hsfObj->mesh.base.rot.x;
            rot->y = hsfObj->mesh.base.rot.y;
            rot->z = hsfObj->mesh.base.rot.z;
        }
    }
}

void fn_1_AF50(OMOBJ *obj) { }

void fn_1_B298(OMOBJ *obj) { }

void fn_1_D95C(OMOBJ *obj)
{
    M772_OBJWORK *work;
    M772_PLAYER *player;
    work = obj->data;
    player = &work->player;
    if (player->motReq != -1) {
        fn_1_AB34(obj, player->motReq);
        Hu3DMotionSpeedSet(obj->mdlId[0], player->motSpeed);
    }
}

void fn_1_AF54(OMOBJ *obj)
{
    M772_OBJWORK *work;
    M772_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    if (work->no == 0) {
        fn_1_17F8(mdlId, NULL, 1);
    }
    if (work->no == 1) {
        Hu3DModelShadowMapReset(mdlId);
    }
    obj->objFunc = fn_1_AFD8;
}

void fn_1_AFD8(OMOBJ *obj)
{
    M772_OBJWORK *work;
    M772_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    if (work->no == 1 && fn_1_1218(3)) {
        Hu3DModelShadowMapSet(mdlId);
    }
}

void fn_1_B044(OMOBJ *obj)
{
    static const M772_COLPOLYINIT colInit0 = { 1, 0xCF, 2, 0, 11, NULL, NULL, NULL, 0, 2, 0, 0, 0.5f };
    static const M772_COLPOLYINIT colInit1 = { 1, 0xCF, 3, 0, 11, NULL, NULL, NULL, 0, 2, 0, 0, 0.5f };
    static const M772_COLPOLYINIT colInit2 = { 1, 0x4F, 1, 0, 11, NULL, NULL, NULL, 0, 2, 0, 0, 0.5f };
    static const M772_COLPOLYINIT colInit3 = { 1, 0x42, 1, 0, 11, NULL, NULL, NULL, 0, 2, 0, 0, 0.5f };
    M772_COLINIT *col;
    s32 i;
    col = lbl_1_bss_BD8;
    memset(col, 0, sizeof(lbl_1_bss_BD8));
    for (i = 0; i < 1; i++) {
        *(M772_COLPOLYINIT *)col = colInit0;
        col->col.user = obj;
        col->col.no += i;
        col->col.u.poly.seg = lbl_1_data_7A4[i];
        fn_1_111AC(&(col++)->col);
    }
    for (i = 0; i < 4; i++) {
        *(M772_COLPOLYINIT *)col = colInit1;
        col->col.user = obj;
        col->col.no += i;
        col->col.u.poly.seg = lbl_1_data_B1C[i];
        fn_1_111AC(&(col++)->col);
    }
    for (i = 0; i < 8; i++) {
        *(M772_COLPOLYINIT *)col = colInit2;
        col->col.user = obj;
        col->col.no += i + 4;
        col->col.u.poly.seg = lbl_1_data_1040[i];
        fn_1_111AC(&(col++)->col);
    }
    for (i = 0; i < 1; i++) {
        *(M772_COLPOLYINIT *)col = colInit3;
        col->col.user = obj;
        col->col.no += i + 12;
        col->col.u.poly.seg = lbl_1_data_10FC[i];
        fn_1_111AC(&(col++)->col);
    }
    obj->objFunc = fn_1_B298;
}

void fn_1_B29C(OMOBJ *obj)
{
    M772_OBJWORK *work;
    s32 mdlId;
    work = obj->data;
    mdlId = obj->mdlId[0];
    if (work->no != 4) {
        work->unk268 = 0;
    }
    else {
        work->unk268 = 1;
        Hu3DModelShadowMapSet(mdlId);
    }
    obj->objFunc = fn_1_B314;
}

void fn_1_B314(OMOBJ *obj)
{
    M772_OBJWORK *work;
    M772_COLSEG *seg;
    M772_COL *col;
    s32 on;
    float *mid;
    float *p;
    s32 no;
    s32 i;
    s32 mdlId;
    s32 a;
    s32 b;
    float top;
    float ofs;
    float dx;
    float dy;
    float cross;
    HuVecF pos;
    work = obj->data;
    if (work->no != 4) {
        if (work->unk324 == NULL) {
            work->unk324 = fn_1_112F8(3, work->no);
        }
        if (work->unk324 != NULL) {
            col = work->unk324;
            if (!col->u.poly.init) {
                return;
            }
            mdlId = obj->mdlId[0];
            no = work->data->kind - 1;
            on = 0;
            a = 0;
            b = 1;
            top = -10000.0f;
            seg = col->u.poly.seg;
            fn_1_14D8(no, &pos);
            for (p = (float *)&pos, i = 0; i < col->u.poly.segNum; i++, seg++) {
                if (top < seg->pos.y) {
                    top = seg->pos.y;
                }
                mid = (float *)&seg->mid;
                dx = p[a] - mid[a];
                dy = p[b] - mid[b];
                cross = dx * seg->cosA - dy * seg->sinA;
                if (cross >= 0.0) {
                    on = 1;
                }
            }
            top += fn_1_A514(no) ? 800.0 : 600.0;
            if (pos.y > top) {
                on = 0;
            }
            if (work->no == 3 && fn_1_A494(no)) {
                on = 0;
            }
            if (work->unk268 != on) {
                work->unk268 = on;
                if (on) {
                    Hu3DModelShadowMapSet(mdlId);
                }
                else {
                    Hu3DModelShadowMapReset(mdlId);
                }
            }
        }
    }
}

void fn_1_B53C(OMOBJ *obj)
{
    static const M772_COLLINE colInit = { 1, 0x100, 4, 0, 12, NULL, NULL, NULL, 0, 40.0f, 2 };
    M772_COLINIT *col;
    s32 i;
    col = lbl_1_bss_620;
    memset(col, 0, sizeof(lbl_1_bss_620));
    for (i = 0; i < 6; i++) {
        *(M772_COLLINE *)col = colInit;
        if (i < 3) {
            col->col.mask |= 1;
        }
        else {
            col->col.mask |= 2;
        }
        col->col.user = obj;
        col->col.no += i;
        col->col.u.line.pt = lbl_1_data_1190[i];
        fn_1_111AC(&(col++)->col);
    }
    obj->objFunc = fn_1_B630;
}

void fn_1_B630(OMOBJ *obj) { }

void fn_1_B634(OMOBJ *obj)
{
    M772_EFFECT *effect;
    M772_OBJWORK *work;
    s32 i;
    s32 size;
    s32 mdlId;
    work = obj->data;
    size = 60 * sizeof(M772_EFFECT);
    effect = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    work->unk324 = effect;
    memset(effect, 0, size);
    for (i = 0; i < 60; i++, effect++) {
        effect->mdlId = mdlId = fn_1_54D4(0x96001B);
        Hu3DModelLayerSet(mdlId, 7);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    }
    obj->objFunc = fn_1_B75C;
}

void fn_1_B6E4(OMOBJ *obj, HuVecF *pos)
{
    M772_OBJWORK *work;
    M772_EFFECT *effect;
    s32 i;
    work = obj->data;
    effect = work->unk324;
    for (i = 0; i < 60; i++, effect++) {
        if (effect->time == 0) {
            effect->time++;
            effect->pos = *pos;
            break;
        }
    }
}

void fn_1_BF54(OMOBJ *obj)
{
    M772_OBJWORK *work;
    s32 i;
    s32 j;
    work = obj->data;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 20; j++) {
            lbl_1_bss_580[i][j] = 0;
            lbl_1_bss_4E0[i][j] = 0;
        }
    }
    obj->objFunc = fn_1_BFEC;
}

void fn_1_C484(OMOBJ *obj, s32 no, HuVecF *pos, float speed)
{
    M772_OBJWORK *work;
    s32 i;
    OMOBJ *ball;
    M772_OBJWORK *ballWork;
    M772_PLAYER *player;
    work = obj->data;
    for (i = 0; i < 20; i++) {
        if (!lbl_1_bss_580[no][i]) {
            ball = lbl_1_bss_4E0[no][i];
            ballWork = ball->data;
            player = &ballWork->player;
            ballWork->unk26C++;
            ballWork->unk330 = speed;
            player->pos = *pos;
            lbl_1_bss_580[no][i] = 1;
            break;
        }
    }
}

void fn_1_CD0C(OMOBJ *obj)
{
    M772_OBJWORK *work;
    M772_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    work->unk26C = 0;
    work->unk32C = 0;
    work->unk344 = 0;
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    player->col.flags &= ~1;
    work->col.col.flags &= ~1;
    lbl_1_bss_580[player->no][work->no] = 0;
}

static inline float M772Absf(float x)
{
    return fabs(x);
}

void fn_1_CDC0(OMOBJ *obj)
{
    M772_OBJWORK *work;
    M772_PLAYER *player;
    float dx;
    float dy;
    work = obj->data;
    player = &work->player;
    if (work->unk26C) {
        dx = player->pos.x - player->col.u.actor.oldPos.x;
        dy = player->pos.y - player->col.u.actor.oldPos.y;
        if (0.0 != dx) {
            player->rot.x += 57.29578f * (dx / (2.0 * player->col.u.actor.radius));
        }
        if (0.0 != dy) {
            dy = work->unk330 * M772Absf(dy);
            player->rot.x += 57.29578f * (dy / (2.0 * player->col.u.actor.radius));
        }
        M772ObjModelSet(obj);
    }
}

void fn_1_CF38(OMOBJ *obj)
{
    M772_OBJWORK *work;
    M772_PLAYER *player;
    float t;
    float dx;
    float sign;
    float top;
    float bottom;
    float dy;
    float angle;
    s32 dir;
    work = obj->data;
    player = &work->player;
    if (work->unk26C && work->unk344) {
        top = player->pos.y - player->col.u.actor.radius;
        bottom = work->unk450.y - work->col.col.u.actor.radius;
        dx = work->unk450.x - work->col.col.u.actor.oldPos.x;
        dy = work->unk450.y - work->col.col.u.actor.oldPos.y;
        if (dx > 0.0f) {
            dir = 1;
        }
        else {
            dir = -1;
        }
        sign = dir;
        angle = -HuAtan(sign * dx, sign * dy) - 90.0;
        t = top - bottom;
        t /= 500.0;
        if (t < 0.0) {
            t = 0.0f;
        }
        if (t > 1.0) {
            t = 1.0f;
        }
        work->unk34C = 1.0 - t;
        work->unk338 = work->unk450;
        work->unk338.y = work->unk338.y - (10.0 + work->col.col.u.actor.radius);
        work->unk354 = fn_1_56EC(work->unk354, angle, 0.3f);
    }
}

s32 fn_1_D188(M772_COL *col, M772_COL *other)
{
    OMOBJ *obj;
    M772_OBJWORK *work;
    M772_PLAYER *player;
    obj = col->user;
    work = obj->data;
    player = &work->player;
    if (other->type == 0 && other->u.actor.unk60) {
        work->unk32C = 1;
    }
    other->type == 11;
    return 1;
}

void fn_1_D1E8(OMOBJ *obj)
{
    M772_OBJWORK *work;
    M772_PLAYER *player;
    M772_PLAYERPARAM *param;
    M772_COL *col;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    param = &player->param;
    mdlId = obj->mdlId[0];
    obj->work[0] = 1;
    player->no = 1;
    player->unkF8 = 0;
    player->idx = 1;
    player->com = 1;
    player->comDif = 4;
    player->camBit = 0xFFFF;
    player->param = lbl_1_data_2BC;
    col = &player->col;
    col->flags = 1;
    col->mask = 0x2742;
    col->id = 9;
    col->no = 0;
    col->type = 0;
    col->user = obj;
    col->func = (void (*)(void *))fn_1_D9C4;
    col->u.actor.hook = (M772_COLHOOK)fn_1_95E4;
    col->u.actor.pos = &player->pos;
    col->u.actor.radius = param->radius;
    col->u.actor.unk4C = 10.0f;
    col->u.actor.height = -col->u.actor.radius;
    col->u.actor.unk54 = player->param.height * player->param.tail.f;
    col->u.actor.weight = 1.0f;
    fn_1_11134(col);
    fn_1_74CC(player);
    work->basePos = player->pos;
    fn_1_153C(obj->work[0], player->no, 15);
    fn_1_AB34(obj, 0);
    obj->objFunc = fn_1_D37C;
}

s32 fn_1_D5EC(M772_PLAYER *player)
{
    M772_PLAYERPARAM *param;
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
            player->mode++;
            player->time = 0;
        case 1:
            if (fn_1_1524(player->no) >= 0 && player->time == 78) {
                fn_1_4B80(0x32D, &player->pos);
            }
            if (++player->time < 120) {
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

void fn_1_D6F8(OMOBJ *obj)
{
    M772_OBJWORK *work;
    M772_PLAYER *player;
    float dist;
    float angle;
    HuVecF pos;
    HuVecF vel;
    work = obj->data;
    player = &work->player;
    dist = 75.0f;
    if (!player->unk1B0 && !player->unk1E4 && !player->unk1C4) {
        player->unk1E0 += PSVECMag(&player->vel);
        if (player->unk1E0 > dist) {
            player->unk1E0 -= dist;
            if (player->unk1E0 > dist) {
                player->unk1E0 = dist;
            }
            dist = 75.0 + 15.0 * M772_RANDS();
            angle = (180.0 + player->rot.y) + 30.0 * M772_RANDS();
            pos.x = player->pos.x + dist * HuSin(angle);
            pos.y = player->pos.y - 5.0;
            pos.z = player->pos.z + dist * HuCos(angle);
            vel.x = 0.0f;
            vel.y = 2.0f;
            vel.z = 0.0f;
            fn_1_E950(&pos, &vel);
        }
    }
}

void fn_1_D9C4(OMOBJ *obj)
{
    M772_OBJWORK *work;
    M772_PLAYER *player;
    s32 mdlId;
    HuVecF pos;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    fn_1_A290(player, mdlId);
    pos = player->pos;
    fn_1_14AC(player->no, &pos);
    Hu3DModelObjPosGet(mdlId, lbl_1_data_1244, &player->headPos);
    player->headPos.y += 100.0;
}
