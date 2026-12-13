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
void fn_1_A25C(M772_PLAYER *player);
void fn_1_86DC(M772_PLAYER *player);
s32 fn_1_7B20(M772_PLAYER *player);
s32 fn_1_7D8C(M772_PLAYER *player);
s32 fn_1_81E8(M772_PLAYER *player);
/* e.c */
void fn_1_E950(HuVecF *pos, HuVecF *vel);
void fn_1_F08C(M772_SHADOW *line);
/* d.c */
void fn_1_AFD8(OMOBJ *obj);
void fn_1_B314(OMOBJ *obj);
void fn_1_B75C(OMOBJ *obj);
void fn_1_BFEC(OMOBJ *obj);
void fn_1_B630(OMOBJ *obj);
void fn_1_B298(OMOBJ *obj);
void fn_1_D37C(OMOBJ *obj);
void fn_1_D9C4(OMOBJ *obj);
void fn_1_C82C(OMOBJ *obj);
void fn_1_CD0C(OMOBJ *obj);
void fn_1_C484(OMOBJ *obj, s32 no, HuVecF *pos, float speed);
void fn_1_CDC0(OMOBJ *obj);
void fn_1_CF38(OMOBJ *obj);
s32 fn_1_D188(M772_COL *col, M772_COL *other);
s32 fn_1_D5EC(M772_PLAYER *player);
void fn_1_D6F8(OMOBJ *obj);
void fn_1_D95C(OMOBJ *obj);
/* f.c */
s32 fn_1_111AC(M772_COL *col);
s32 fn_1_11134(M772_COL *col);
M772_COL *fn_1_112F8(u32 id, s32 no);

typedef struct M772Effect_s {
    s32 mode;
    s32 time;
    s32 disp;
    HuVecF pos;
    HuVecF rot;
    HuVecF vel;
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

typedef struct M772BallLine_s {
    s32 num;
    u32 mask;
    float speed;
    HuVecF start;
    HuVecF end;
} M772_BALLLINE;

extern s32 lbl_1_bss_580[2][20];
extern OMOBJ *lbl_1_bss_4E0[2][20];
extern M772_COLINIT lbl_1_bss_620[6];
extern M772_COLINIT lbl_1_bss_BD8[14];
extern M772_PLAYERPARAM lbl_1_data_2BC;
extern M772_MOTDATA lbl_1_data_304[];
extern OMOBJ *lbl_1_bss_1930[128];
extern OMOBJ *lbl_1_bss_1B30;

void fn_1_AF54(OMOBJ *obj);
void fn_1_B044(OMOBJ *obj);
void fn_1_B29C(OMOBJ *obj);
void fn_1_B53C(OMOBJ *obj);
void fn_1_B634(OMOBJ *obj);
void fn_1_BF54(OMOBJ *obj);
void fn_1_C560(OMOBJ *obj);
void fn_1_D1E8(OMOBJ *obj);

M772_OBJDATA lbl_1_data_3A0[] = {
    { 1, 0, 9, 0, 4, 0x0, 1, 0x960000, lbl_1_data_304, NULL, 0.0f, fn_1_D1E8 },
    { 1, 0, 3, 0, 4, 0x0, 0, -1, NULL, NULL, 0.0f, fn_1_B044 },
    { 1, 0, 4, 0, 4, 0x0, 0, -1, NULL, NULL, 0.0f, fn_1_B53C },
    { 1, 0, 0, 0, 2, 0x40000001, 0, 0x96000C, NULL, NULL, 0.0f, fn_1_AF54 },
    { 1, 0, 0, 1, 2, 0x40000001, 0, 0x96000E, NULL, NULL, 0.0f, fn_1_AF54 },
    { 1, 0, 0, 2, 7, 0x40000001, 0, 0x96000D, NULL, NULL, 0.0f, fn_1_AF54 },
    { 1, 0, 5, 0, 7, 0x0, 0, -1, NULL, NULL, 0.0f, fn_1_B634 },
    { 1, 0, 1, 0, 0, 0x0, 0, 0x96000F, NULL, NULL, 0.0f, fn_1_B29C },
    { 1, 0, 1, 1, 0, 0x0, 0, 0x960010, NULL, NULL, 0.0f, fn_1_B29C },
    { 1, 0, 1, 2, 0, 0x0, 0, 0x960011, NULL, NULL, 0.0f, fn_1_B29C },
    { 1, 0, 1, 3, 0, 0x0, 0, 0x960012, NULL, NULL, 0.0f, fn_1_B29C },
    { 1, 0, 1, 4, 0, 0x0, 0, 0x960013, NULL, NULL, 0.0f, fn_1_B29C },
    { 1, 0, 2, 0, 0, 0x0, 0, 0x960014, NULL, NULL, 0.0f, fn_1_B29C },
    { 1, 0, 2, 1, 0, 0x0, 0, 0x960015, NULL, NULL, 0.0f, fn_1_B29C },
    { 1, 0, 2, 2, 0, 0x0, 0, 0x960016, NULL, NULL, 0.0f, fn_1_B29C },
    { 1, 0, 2, 3, 0, 0x0, 0, 0x960017, NULL, NULL, 0.0f, fn_1_B29C },
    { 1, 0, 2, 4, 0, 0x0, 0, 0x960018, NULL, NULL, 0.0f, fn_1_B29C },
    { 1, 0, 6, 0, 4, 0x0, 0, -1, NULL, NULL, 0.0f, fn_1_BF54 },
    { 20, 1, 7, 0, 4, 0x0, 0, 0x960019, NULL, NULL, 0.0f, fn_1_C560 },
    { 20, 1, 8, 0, 4, 0x0, 0, 0x96001A, NULL, NULL, 0.0f, fn_1_C560 },
    { -1, 0, 0, 0, 0, 0x0, 0, 0x0, NULL, NULL, 0.0f, NULL },
};

M772_COLSEG lbl_1_data_73C[] = {
    { { 432.0f, 2323.0f, 0.0f }, 1, 1 },
    { { 867.0f, 2323.0f, 0.0f }, 1, 0 },
};

M772_COLSEG *lbl_1_data_7A4[] = { lbl_1_data_73C };

M772_COLSEG lbl_1_data_7A8[] = {
    { { -750.0f, -91.0f, 0.0f }, 1, 1 },
    { { -367.0f, -91.0f, 0.0f }, 1, 1 },
    { { 630.0f, -297.0f, 0.0f }, 1, 1 },
    { { 1200.0f, -297.0f, 0.0f }, 1, 0 },
};

M772_COLSEG lbl_1_data_878[] = {
    { { -375.0f, 522.0f, 0.0f }, 1, 1 },
    { { -234.0f, 522.0f, 0.0f }, 1, 1 },
    { { 355.0f, 656.0f, 0.0f }, 1, 1 },
    { { 662.0f, 656.0f, 0.0f }, 1, 0 },
};

M772_COLSEG lbl_1_data_948[] = {
    { { -660.0f, 1393.0f, 0.0f }, 1, 1 },
    { { -356.0f, 1393.0f, 0.0f }, 1, 1 },
    { { 233.0f, 1269.0f, 0.0f }, 1, 1 },
    { { 375.0f, 1269.0f, 0.0f }, 1, 0 },
};

M772_COLSEG lbl_1_data_A18[] = {
    { { -383.0f, 2005.0f, 0.0f }, 1, 1 },
    { { -232.0f, 2005.0f, 0.0f }, 1, 1 },
    { { 412.0f, 2120.0f, 0.0f }, 1, 1 },
    { { 716.0f, 2120.0f, 0.0f }, 1, 1 },
    { { 1354.0f, 2233.0f, 0.0f }, 1, 0 },
};

M772_COLSEG *lbl_1_data_B1C[] = { lbl_1_data_7A8, lbl_1_data_878, lbl_1_data_948, lbl_1_data_A18 };

M772_COLSEG lbl_1_data_B2C[] = {
    { { -650.0f, 3000.0f, 0.0f }, 0, 1 },
    { { -650.0f, -500.0f, 0.0f }, 0, 0 },
};

M772_COLSEG lbl_1_data_B94[] = {
    { { 650.0f, -500.0f, 0.0f }, 0, 1 },
    { { 650.0f, 3000.0f, 0.0f }, 0, 0 },
};

M772_COLSEG lbl_1_data_BFC[] = {
    { { 360.0f, 2120.0f, 0.0f }, 0, 1 },
    { { 380.0f, 2280.0f, 0.0f }, 0, 1 },
    { { 432.0f, 2323.0f, 0.0f }, 0, 0 },
};

M772_COLSEG lbl_1_data_C98[] = {
    { { 550.0f, 2320.0f, 0.0f }, 0, 1 },
    { { 550.0f, 2600.0f, 0.0f }, 0, 0 },
};

M772_COLSEG lbl_1_data_D00[] = {
    { { 662.0f, 322.0f, 0.0f }, 0, 1 },
    { { -345.0f, 322.0f, 0.0f }, 0, 1 },
    { { -375.0f, 522.0f, 0.0f }, 0, 0 },
};

M772_COLSEG lbl_1_data_D9C[] = {
    { { 375.0f, 1269.0f, 0.0f }, 0, 1 },
    { { 345.0f, 1069.0f, 0.0f }, 0, 1 },
    { { 233.0f, 1069.0f, 0.0f }, 0, 1 },
    { { -356.0f, 1193.0f, 0.0f }, 0, 1 },
    { { -660.0f, 1193.0f, 0.0f }, 0, 0 },
};

M772_COLSEG lbl_1_data_EA0[] = {
    { { 800.0f, 1800.0f, 0.0f }, 0, 1 },
    { { 412.0f, 1800.0f, 0.0f }, 0, 1 },
    { { -232.0f, 1805.0f, 0.0f }, 0, 1 },
    { { -353.0f, 1805.0f, 0.0f }, 0, 1 },
    { { -383.0f, 2005.0f, 0.0f }, 0, 0 },
};

M772_COLSEG lbl_1_data_FA4[] = {
    { { 550.0f, 2600.0f, 0.0f }, 0, 1 },
    { { -200.0f, 2600.0f, 0.0f }, 0, 1 },
    { { -650.0f, 2300.0f, 0.0f }, 0, 0 },
};

M772_COLSEG *lbl_1_data_1040[] = { lbl_1_data_B2C, lbl_1_data_B94, lbl_1_data_BFC, lbl_1_data_C98, lbl_1_data_D00, lbl_1_data_D9C, lbl_1_data_EA0, lbl_1_data_FA4 };

M772_COLSEG lbl_1_data_1060[] = {
    { { 0.0f, 2600.0f, 0.0f }, 0, 1 },
    { { -300.0f, 2250.0f, 0.0f }, 0, 1 },
    { { -650.0f, 2200.0f, 0.0f }, 0, 0 },
};

M772_COLSEG *lbl_1_data_10FC[] = { lbl_1_data_1060 };

HuVecF lbl_1_data_1100[] = { { -580.0f, 1250.0f, 160.0f }, { -580.0f, 265.0f, 160.0f } };

HuVecF lbl_1_data_1118[] = { { 580.0f, 1995.0f, 160.0f }, { 580.0f, 1011.0f, 160.0f } };

HuVecF lbl_1_data_1130[] = { { -580.0f, 2543.0f, 160.0f }, { -580.0f, 1748.0f, 160.0f } };

HuVecF lbl_1_data_1148[] = { { -580.0f, 1250.0f, -110.0f }, { -580.0f, 265.0f, -110.0f } };

HuVecF lbl_1_data_1160[] = { { 580.0f, 1995.0f, -110.0f }, { 580.0f, 1011.0f, -110.0f } };

HuVecF lbl_1_data_1178[] = { { -580.0f, 2543.0f, -110.0f }, { -580.0f, 1748.0f, -110.0f } };

HuVecF *lbl_1_data_1190[6] = { lbl_1_data_1100, lbl_1_data_1118, lbl_1_data_1130, lbl_1_data_1148, lbl_1_data_1160, lbl_1_data_1178 };

HuVecF lbl_1_data_11A8[] = { { 1100.0f, 2500.0f, 160.0f }, { 1100.0f, 2500.0f, -110.0f } };

M772_BALLLINE lbl_1_data_11C0[] = {
    { 1, 1, -1.0f, { -300.0f, 550.0f, 0.0f }, { -300.0f, 550.0f, 0.0f } },
    { 1, 2, -1.0f, { -250.0f, 550.0f, 0.0f }, { -250.0f, 550.0f, 0.0f } },
    { 1, 3, -1.0f, { -200.0f, 2100.0f, 0.0f }, { 0.0f, 2300.0f, 0.0f } },
};

HuVecF lbl_1_data_122C[] = { { 0.0f, 50.0f / 3.0f, 10.0f }, { 0.0f, 50.0f / 3.0f, -10.0f } };

char lbl_1_data_1244[] = "c005m1-root_head";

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

void fn_1_B298(OMOBJ *obj) { }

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
        if (effect->mode == 0) {
            effect->mode++;
            effect->pos = *pos;
            break;
        }
    }
}

static inline void M772EffectAdd(OMOBJ *obj, HuVecF *pos)
{
    M772_OBJWORK *work;
    M772_EFFECT *effect;
    s32 i;
    work = obj->data;
    effect = work->unk324;
    for (i = 0; i < 60; i++, effect++) {
        if (effect->mode == 0) {
            effect->mode++;
            effect->pos = *pos;
            break;
        }
    }
}

void fn_1_B75C(OMOBJ *obj)
{
    M772_OBJWORK *work;
    M772_EFFECT *effect;
    HuVecF *v;
    s32 i;
    s32 j;
    float t;
    HuVecF playerPos;
    HuVecF pos;
    work = obj->data;
    fn_1_14D8(0, &playerPos);
    switch (work->unk26C) {
        case 0:
            work->unk26C++;
            work->unk274 = 30.0 + (s32)(30.0 * M772_RANDF());
            for (j = 0; j < 20; j++) {
                pos.x = 800.0 * M772_RANDS();
                pos.y = 2650.0 * M772_RANDF();
                pos.z = 300.0f;
                M772EffectAdd(obj, &pos);
            }
        case 1:
            if (fn_1_1218(3)) {
                work->unk26C++;
                for (i = 0, effect = work->unk324; i < 60; i++, effect++) {
                    effect->mode = 0;
                    effect->disp = 0;
                    Hu3DModelAttrSet(effect->mdlId, HU3D_ATTR_DISPOFF);
                }
                break;
            }
            if (--work->unk274 > 0) {
                break;
            }
            pos.x = 800.0 * M772_RANDS();
            pos.y = 1500.0 + playerPos.y;
            pos.z = 300.0f;
            M772EffectAdd(obj, &pos);
            work->unk274 = 30.0 + (s32)(30.0 * M772_RANDF());
            break;
    }
    for (i = 0, effect = work->unk324; i < 60; i++, effect++) {
        switch (effect->mode) {
            case 0:
                break;
            case 1:
                effect->mode++;
                effect->time = 0;
                effect->rot.x = 360.0 * M772_RANDF();
                effect->rot.y = 360.0 * M772_RANDF();
                effect->rot.z = 360.0 * M772_RANDF();
                v = &effect->vel;
                v->x = v->z = 0.0f;
                v->y = -2.5f;
                effect->disp = 1;
                Hu3DModelAttrReset(effect->mdlId, HU3D_ATTR_DISPOFF);
            case 2:
                effect->rot.x += 3.0 * M772_RANDF();
                effect->rot.y += 3.0 * M772_RANDF();
                effect->rot.z += 3.0 * M772_RANDF();
                effect->vel.x += 0.03 * HuSin(effect->rot.x);
                effect->vel.y += 0.2 * M772_RANDS();
                t = -0.8333333f;
                if (effect->vel.y > t) {
                    effect->vel.y = t;
                }
                if (effect->pos.y > -500.0) {
                    break;
                }
                effect->mode = 0;
                effect->disp = 0;
                Hu3DModelAttrSet(effect->mdlId, HU3D_ATTR_DISPOFF);
                break;
        }
        if (effect->disp) {
            PSVECAdd(&effect->pos, &effect->vel, &effect->pos);
            Hu3DModelPosSetV(effect->mdlId, &effect->pos);
            Hu3DModelRotSetV(effect->mdlId, &effect->rot);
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

void fn_1_BFEC(OMOBJ *obj)
{
    M772_OBJWORK *work;
    M772_BALLLINE *line;
    s32 lineNum;
    s32 i;
    s32 side;
    s32 j;
    s32 bit;
    float t;
    float step;
    float jitter;
    float tmp;
    HuVecF pos;
    work = obj->data;
    line = lbl_1_data_11C0;
    lineNum = 3;
    switch (work->unk26C) {
        case 0:
            work->unk26C++;
            work->unk27C = 0;
            work->unk284 = 48.0f;
            work->unk328 = -1;
        case 1:
            for (i = 0; i < lineNum; i++, line++) {
                if (line->num > 0) {
                    for (side = 0, bit = 1; side < 2; side++, bit <<= 1) {
                        if (bit & line->mask) {
                            t = M772_RANDF();
                            step = 1.0 / line->num;
                            jitter = 0.15 * step;
                            for (j = 0; j < line->num; j++) {
                                fn_1_5BC0(&line->start, &line->end, t, &pos);
                                pos.z = lbl_1_data_11A8[side].z;
                                fn_1_C484(obj, side, &pos, line->speed);
                                t += step + jitter * M772_RANDS();
                                tmp = fmod(t, 1.0);
                                t = tmp;
                                if (t < 0.0) {
                                    t += 1.0;
                                }
                            }
                        }
                    }
                }
            }
            work->unk26C++;
            work->unk274 = 24.0 + (s32)(24.0 * M772_RANDF());
            work->unk328 = HuAudFXPlay(0x742);
        case 2:
            if (MgSeqModeGet() == 6) {
                work->unk26C++;
                break;
            }
            if (--work->unk274 > 0) {
                break;
            }
            side = work->unk27C;
            fn_1_C484(obj, side, &lbl_1_data_11A8[side], -1.0f);
            work->unk274 = work->unk284 + work->unk284 * M772_RANDF();
            work->unk27C = (work->unk27C + 1) & 1;
            work->unk284 -= 1.5;
            step = 24.0f;
            if (work->unk284 < step) {
                work->unk284 = step;
            }
            break;
        case 3:
            if (fn_1_1218(2)) {
                work->unk26C++;
                if (work->unk328 != -1) {
                    HuAudFXFadeOut(work->unk328, 100);
                    work->unk328 = -1;
                }
            }
            break;
    }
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

void fn_1_C560(OMOBJ *obj)
{
    M772_COL *col;
    M772_OBJWORK *work;
    M772_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    player->no = work->data->kind - 7;
    lbl_1_bss_4E0[player->no][work->no] = obj;
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    col = &player->col;
    col->flags = 0;
    if (player->no == 0) {
        col->mask = 0x281;
        col->id = 5;
    }
    else {
        col->mask = 0x482;
        col->id = 6;
    }
    col->no = work->no;
    col->type = 0;
    col->user = obj;
    col->func = (void (*)(void *))fn_1_CDC0;
    col->u.actor.hook = (M772_COLHOOK)fn_1_D188;
    col->u.actor.pos = &player->pos;
    col->u.actor.vel = &player->vel;
    col->u.actor.oldPos = *col->u.actor.pos;
    col->u.actor.radius = 58.0f;
    col->u.actor.height = -col->u.actor.radius;
    col->u.actor.unk54 = 2.0 * col->u.actor.radius;
    col->u.actor.weight = 0.0f;
    fn_1_11134(col);
    work->shadow.active = 0;
    work->shadow.unk4 = player->no;
    work->shadow.alpha = 1.0f;
    work->shadow.radius = 65.0f;
    work->shadow.rot = 0.0f;
    work->unk338 = player->pos;
    work->shadow.pos = &work->unk338;
    fn_1_F08C(&work->shadow);
    col = &work->col.col;
    col->flags = 0;
    if (player->no == 0) {
        col->mask = 0x884;
        col->id = 7;
    }
    else {
        col->mask = 0x1084;
        col->id = 8;
    }
    col->flags = 0;
    col->no = work->no;
    col->type = 0;
    col->user = obj;
    col->func = (void (*)(void *))fn_1_CF38;
    col->u.actor.hook = NULL;
    work->unk450 = player->pos;
    col->u.actor.pos = &work->unk450;
    col->u.actor.vel = NULL;
    col->u.actor.oldPos = *col->u.actor.pos;
    col->u.actor.radius = 50.0f;
    col->u.actor.height = -col->u.actor.radius;
    col->u.actor.unk54 = 5.0f;
    col->u.actor.weight = 0.0f;
    fn_1_11134(col);
    obj->objFunc = fn_1_C82C;
}

void fn_1_C82C(OMOBJ *obj)
{
    M772_OBJWORK *work;
    M772_PLAYER *player;
    HuVecF *v;
    s32 mdlId;
    float t;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    switch (work->unk26C) {
        case 0:
            break;
        case 1:
            work->unk26C++;
            v = &player->rot;
            v->x = 0.0f;
            v->y = 90.0f;
            v->z = 0.0f;
            v = &player->vel;
            v->x = 0.0f;
            v->y = -25.0f;
            v->z = 0.0f;
            if (0.0 == work->unk330) {
                work->unk330 = player->pos.x > 0.0 ? -1.0 : 1.0;
            }
            work->unk334 = NULL;
            work->shadow.active = 1;
            Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
            player->col.flags |= 1;
            work->unk450 = player->pos;
            work->col.col.u.actor.oldPos = work->unk450;
            work->col.col.flags |= 1;
        case 2:
            if (player->col.u.actor.ground == NULL) {
                break;
            }
            work->unk26C++;
            work->unk334 = player->col.u.actor.ground;
        case 3:
            if (work->unk32C) {
                work->unk26C++;
                v = &lbl_1_data_122C[player->no];
                player->vel.y = v->y;
                player->vel.z = v->z;
                player->col.flags &= ~1;
                break;
            }
            if (player->col.u.actor.ground == NULL) {
                player->vel.y -= 0.8333333333333334;
                t = -25.0f;
                if (player->vel.y < t) {
                    player->vel.y = t;
                }
                player->vel.x *= 0.7;
                break;
            }
            if (work->unk334 == NULL) {
                work->unk330 = player->pos.x > 0.0 ? -1.0 : 1.0;
                HuAudFXPlay(player->pos.x < 0.0 ? 0x743 : 0x744);
            }
            t = 6.666666666666667 * work->unk330;
            player->vel.x += 0.1 * (t - player->vel.x);
            player->vel.y = -3.3333333f;
            break;
        case 4:
            if (player->pos.y < work->unk450.y) {
                work->shadow.active = 0;
                work->col.col.flags &= ~1;
            }
            player->vel.y -= 1.6666666666666667;
            t = -25.0f;
            if (player->vel.y < t) {
                player->vel.y = t;
            }
            player->vel.x *= 0.99;
            player->vel.z *= 0.97;
            break;
    }
    if (work->unk26C) {
        if (fn_1_1218(3) || player->pos.y < -1000.0) {
            fn_1_CD0C(obj);
        }
    }
    if (work->unk26C) {
        PSVECAdd(&player->pos, &player->vel, &player->pos);
        work->unk334 = player->col.u.actor.ground;
        if (work->col.col.u.actor.ground == NULL) {
            work->shadow.active = 0;
            work->unk450.y -= 100.0;
            work->shadow.rot = 180.0f;
        }
        else {
            work->shadow.active = 1;
            work->unk450.y -= 5.0;
        }
        work->unk450.x = player->pos.x;
        work->unk450.z = player->pos.z;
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
    work->shadow.active = 0;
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
    if (work->unk26C && work->shadow.active) {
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
        work->shadow.alpha = 1.0 - t;
        work->unk338 = work->unk450;
        work->unk338.y = work->unk338.y - (10.0 + work->col.col.u.actor.radius);
        work->shadow.rot = fn_1_56EC(work->shadow.rot, angle, 0.3f);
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

static inline void M772ObjMotUpdate(OMOBJ *obj)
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

void fn_1_D37C(OMOBJ *obj)
{
    M772_OBJWORK *work;
    M772_PLAYER *player;
    s32 idx;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    idx = work->no & 1;
    mdlId = obj->mdlId[0];
    fn_1_A25C(player);
    fn_1_86DC(player);
    player->motEnd = M772ObjMotEndCheck(obj);
    switch (work->unk26C) {
        case 0:
            if (fn_1_7B20(player)) {
                work->unk26C++;
                player->mode = 0;
            }
            break;
        case 1:
            if (fn_1_7D8C(player)) {
                work->unk26C++;
                player->mode = 0;
            }
            break;
        case 2:
            if (fn_1_81E8(player)) {
                work->unk26C++;
                player->mode = 0;
            }
            break;
        case 3:
            if (fn_1_D5EC(player)) {
                work->unk26C++;
                player->mode = 0;
            }
            break;
    }
    fn_1_D95C(obj);
    PSVECAdd(&player->pos, &player->vel, &player->pos);
    M772ObjMotUpdate(obj);
    fn_1_D6F8(obj);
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

float fn_1_DA74(s32 no, HuVecF *pos, float angle, float range, float maxDist, HuVecF *out, HuVecF *outVel)
{
    M772_PLAYER *best;
    OMOBJ *obj;
    M772_OBJWORK *work;
    M772_PLAYER *player;
    s32 i;
    float dx;
    float dy;
    float t;
    float bestDist;
    float a;
    best = NULL;
    bestDist = 100000.0f;
    for (i = 0; i < 20; i++) {
        if (lbl_1_bss_580[no][i]) {
            obj = lbl_1_bss_4E0[no][i];
            work = obj->data;
            player = &work->player;
            dx = player->pos.x - pos->x;
            dy = player->pos.y - pos->y;
            if (range < 180.0) {
                a = HuAtan(dx, dy);
                t = fmod(a - angle, 360.0);
                a = t;
                if (a < 0.0f) {
                    a += 360.0f;
                }
                if (a > range && a < 360.0f - range) {
                    continue;
                }
            }
            a = HuMagPoint2D(dx, dy);
            if (a > maxDist) {
                continue;
            }
            if (a < bestDist) {
                bestDist = a;
                best = player;
            }
        }
    }
    if (best != NULL) {
        if (out != NULL) {
            *out = best->pos;
        }
        if (outVel != NULL) {
            *outVel = best->vel;
        }
    }
    else {
        if (out != NULL) {
            *out = *pos;
            out->x += bestDist;
        }
        if (outVel != NULL) {
            outVel->x = 0.0f;
            outVel->y = 0.0f;
            outVel->z = 0.0f;
        }
    }
    return bestDist;
}
