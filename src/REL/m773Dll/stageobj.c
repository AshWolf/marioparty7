#include "REL/nomath.h"
#include "REL/m773Dll.h"
#include "game/audio.h"
#include "game/hsfex.h"
#include "game/mg/seqman.h"

typedef struct M773MotData_s {
    s32 dataNum;
    float shift;
    u32 attr;
} M773_MOTDATA;

typedef struct M773ObjData_s {
    s32 num;
    s32 local;
    s32 kind;
    s16 noBase;
    s16 layer;
    u32 attr;
    s32 shadow;
    s32 dataNum;
    M773_MOTDATA *mot;
    HuVecF *pos;
    float rotY;
    OMOBJ_FUNC func;
} M773_OBJDATA;

typedef struct M773ObjWork_s {
    M773_PLAYER player;
    M773_OBJDATA *data; /* 0x208 */
    s32 no; /* 0x20C */
    s32 time; /* 0x210 */
    HuVecF basePos; /* 0x214 */
    u8 unk220[4];
    s32 mode; /* 0x224 */
    s32 unk228;
    s32 timer; /* 0x22C */
    u8 unk230[0x2DC - 0x230];
    void *items; /* 0x2DC */
} M773_OBJWORK;

typedef struct M773ItemA_s {
    s32 mode;
    s32 time;
    s32 side;
    s32 active;
    HuVecF pos;
    HuVecF rot;
    HuVecF vel;
    s32 mdlId;
    M773_COL col;
    u8 unk110[0x18];
    M773_LINE line;
} M773_ITEMA;

typedef struct M773ItemB_s {
    s32 mode;
    s32 time;
    s32 side;
    s32 active;
    HuVecF pos;
    HuVecF rot;
    HuVecF vel;
    s32 mdlId;
    M773_COL col;
    u8 unk110[0x18];
} M773_ITEMB;

typedef struct M773ItemC_s {
    s32 mode;
    s32 time;
    s32 active;
    HuVecF pos;
    HuVecF rot;
    HuVecF vel;
    s32 mdlId;
} M773_ITEMC;

s32 fn_1_4DF4(s32 dataNum);
s32 fn_1_4EFC(s32 mdlId, s32 dataNum);
void fn_1_1118(s32 mdlId, s32 a, s32 b);
void fn_1_278C(s32 a, s32 mdlId);

void fn_1_9388(OMOBJ *obj);
void fn_1_93D4(OMOBJ *obj);
void fn_1_9408(OMOBJMAN *objman, M773_OBJDATA *data);
void fn_1_9660(OMOBJ *obj);
void fn_1_9BC4(OMOBJ *obj);
void fn_1_9C3C(OMOBJ *obj);
void fn_1_9CB8(OMOBJ *obj);
void fn_1_9CBC(void);
void fn_1_9CFC(void);
void fn_1_9E00(OMOBJ *obj);
void fn_1_9FE0(OMOBJ *obj);
void fn_1_A67C(OMOBJ *obj);
void fn_1_A844(OMOBJ *obj);
void fn_1_AFA0(OMOBJ *obj);
void fn_1_B0C8(OMOBJ *obj);
void fn_1_B8C0(OMOBJ *obj);
void fn_1_BA48(OMOBJ *obj);
s32 fn_1_BD18(M773_PLAYER *player);
void fn_1_BE24(OMOBJ *obj);
void fn_1_BE8C(OMOBJ *obj);

M773_PLAYERPARAM lbl_1_data_26C = { 60.0f, 200.0f, 25.0f, 36.666668f, 16.666666f, -1.3333334f, 25.0f, 60.0f, 0, 4, 5, 6, 7, 1, -50.0f, 0.0f, 25.0f, 70.0f };

M773_MOTDATA lbl_1_data_2B4[9] = {
    { 0x970001, 0.2f, 0x40000001 },
    { 0x970006, 0.2f, 0x40000001 },
    { -1, 0.0f, 0 },
    { -1, 0.0f, 0 },
    { 0x970002, 0.2f, 0 },
    { 0x970003, 0.2f, 0 },
    { 0x970004, 0.2f, 0x40000001 },
    { 0x970005, 0.2f, 0x40000001 },
    { -2, 0.0f, 0 },
};

M773_OBJDATA lbl_1_data_320[9] = {
    { 1, 0, 0, 0, 1, 0x40000001, 0, 0x970007, NULL, NULL, 0.0f, fn_1_9BC4 },
    { 1, 0, 0, 1, 2, 0x40000001, 0, 0x970008, NULL, NULL, 0.0f, fn_1_9BC4 },
    { 1, 0, 0, 2, 2, 0x40000001, 0, 0x970009, NULL, NULL, 0.0f, fn_1_9BC4 },
    { 1, 0, 0, 3, 7, 0x40000001, 0, 0x97000A, NULL, NULL, 0.0f, fn_1_9BC4 },
    { 1, 0, 2, 0, 5, 0, 0, -1, NULL, NULL, 0.0f, fn_1_9E00 },
    { 1, 0, 3, 0, 5, 0, 0, -1, NULL, NULL, 0.0f, fn_1_A67C },
    { 1, 0, 4, 0, 7, 0, 0, -1, NULL, NULL, 0.0f, fn_1_AFA0 },
    { 1, 0, 5, 0, 3, 0, 0, 0x970000, lbl_1_data_2B4, NULL, 0.0f, fn_1_B8C0 },
    { -1 },
};

HuVecF lbl_1_data_4AC[4] = { { -350.0f, 3650.0f, 20.0f }, { -150.0f, 3650.0f, 20.0f }, { 150.0f, 3650.0f, 20.0f }, { 350.0f, 3650.0f, 20.0f } };
HuVecF lbl_1_data_4DC[4] = { { -350.0f, 3650.0f, 20.0f }, { -150.0f, 3650.0f, 20.0f }, { 150.0f, 3650.0f, 20.0f }, { 350.0f, 3650.0f, 20.0f } };
float lbl_1_data_50C[4] = { -13.333333f, 13.333333f, -13.333333f, 13.333333f };

OMOBJ *lbl_1_bss_550;
OMOBJ *lbl_1_bss_350[128];
s32 lbl_1_bss_340[4];

void fn_1_929C(OMOBJMAN *objman)
{
    s32 *work;
    s32 i;
    OMOBJ **list;
    OMOBJ *obj;
    M773_OBJDATA *data;
    for (list = lbl_1_bss_350, i = 0; i < 128; i++, list++) {
        *list = NULL;
    }
    obj = omAddObjEx(objman, 12, 0, 0, -1, fn_1_9388);
    lbl_1_bss_550 = obj;
    obj->stat |= 0x100;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(s32), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(s32));
    for (data = lbl_1_data_320; data->num != -1; data++) {
        fn_1_9408(objman, data);
    }
}

void fn_1_9384(void) { }

void fn_1_9388(OMOBJ *obj)
{
    s32 *work = obj->data;
    *work = 0;
    fn_1_9CBC();
    obj->objFunc = fn_1_93D4;
}

void fn_1_93D4(OMOBJ *obj)
{
    s32 *work = obj->data;
    fn_1_9CFC();
}

void fn_1_9408(OMOBJMAN *objman, M773_OBJDATA *data)
{
    s32 j;
    OMOBJ *obj;
    s32 mdlId;
    M773_OBJWORK *work;
    M773_PLAYER *player;
    M773_MOTDATA *mot;
    s32 i;
    s32 motId;
    for (i = 0; i < data->num; i++) {
        obj = omAddObjEx(objman, 12, 1, 8, 0, data->func);
        fn_1_9660(obj);
        work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M773_OBJWORK), HU_MEMNUM_OVL);
        obj->data = work;
        memset(work, 0, sizeof(M773_OBJWORK));
        obj->stat |= 0x100;
        player = &work->player;
        work->data = data;
        work->no = data->noBase + i;
        player->motNo = -1;
        for (j = 0; j < 1; j++) {
            obj->mdlId[j] = -1;
        }
        for (j = 0; j < 8; j++) {
            obj->mtnId[j] = -1;
        }
        if (data->dataNum >= 0) {
            if (data->local) {
                mdlId = fn_1_4DF4(data->dataNum);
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
            for (j = 0; j < 8; j++, mot++) {
                motId = mot->dataNum;
                if (motId == -2) {
                    break;
                }
                if (motId != -1) {
                    obj->mtnId[j] = (s16)fn_1_4EFC(mdlId, motId);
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

void fn_1_9660(OMOBJ *obj)
{
    s32 i;
    OMOBJ **list;
    for (list = lbl_1_bss_350, i = 0; i < 128; i++, list++) {
        if (*list == NULL) {
            *list = obj;
            break;
        }
    }
}

OMOBJ *fn_1_96B4(s32 kind, s32 no)
{
    s32 i;
    OMOBJ *obj;
    OMOBJ **list;
    M773_OBJWORK *work;
    for (list = lbl_1_bss_350, i = 0; i < 128; i++, list++) {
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

void fn_1_973C(OMOBJ *obj, s32 motNo)
{
    M773_PLAYER *player;
    M773_MOTDATA *mot;
    u32 attr;
    M773_OBJWORK *work;
    s32 mdlId;
    s32 motId;
    work = obj->data;
    player = &work->player;
    if (motNo == -1) {
        player->motNo = -1;
    }
    else if (player->motNo != motNo && motNo < 8) {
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
        if (player->motNo < 0 || 0.0 == mot->shift || fn_1_D7C(4)) {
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

s32 fn_1_98A4(OMOBJ *obj)
{
    M773_PLAYER *player;
    s32 mdlId;
    M773_OBJWORK *work;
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

void fn_1_9938(OMOBJ *obj)
{
    s32 mdlId;
    M773_OBJWORK *work;
    M773_PLAYER *player;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    if ((player->motAttr & 0x40000001) && Hu3DMotionShiftIDGet(mdlId) < 0) {
        Hu3DModelAttrSet(mdlId, 0x40000001);
        player->motAttr &= ~0x40000001;
    }
    if (player->unk17C && fn_1_98A4(obj)) {
        player->unk17C = 0;
    }
}

void fn_1_9A38(OMOBJ *obj)
{
    s32 mdlId;
    M773_OBJWORK *work;
    M773_PLAYER *player;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    player->rot.y = fmodf(player->rot.y, 360);
    player->rot.x = player->rot.z = 0.0f;
    Hu3DModelPosSetV(mdlId, &player->pos);
    Hu3DModelRotSetV(mdlId, &player->rot);
    work->time++;
}

void fn_1_9B14(s32 mdlId, char *name, HuVecF *pos, HuVecF *rot)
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

void fn_1_9BC0(OMOBJ *obj) { }

void fn_1_9BC4(OMOBJ *obj)
{
    M773_OBJWORK *work;
    s32 mdlId;
    work = obj->data;
    mdlId = obj->mdlId[0];
    if (work->no == 0) {
        fn_1_1118(mdlId, 0, 1);
        fn_1_278C(1, mdlId);
    }
    obj->objFunc = fn_1_9C3C;
}

void fn_1_9C3C(OMOBJ *obj)
{
    s32 mdlId;
    M773_OBJWORK *work;
    work = obj->data;
    mdlId = obj->mdlId[0];
    if (work->no == 1 && fn_1_D7C(3)) {
        Hu3DModelAttrSet(mdlId, 1);
    }
}

void fn_1_9CA8(OMOBJ *obj)
{
    obj->objFunc = fn_1_9CB8;
}

void fn_1_9CB8(OMOBJ *obj) { }

void fn_1_9CBC(void)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_340[i] = 0;
    }
}

void fn_1_9CFC(void)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_340[i] > 0) {
            lbl_1_bss_340[i]--;
        }
    }
}

s32 fn_1_9D5C(s32 no)
{
    s32 other = no ^ 1;
    s32 time = 90;
    s32 add = 45;
    if (lbl_1_bss_340[no] > 0) {
        return 0;
    }
    lbl_1_bss_340[no] = time;
    if (lbl_1_bss_340[other] < add) {
        lbl_1_bss_340[other] += add;
    }
    return 1;
}

void fn_1_9E00(OMOBJ *obj)
{
    M773_COL *col;
    M773_ITEMA *item;
    s32 i;
    s32 mdlId;
    M773_OBJWORK *work;
    s32 size;
    work = obj->data;
    size = 20 * sizeof(M773_ITEMA);
    item = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    work->items = item;
    memset(item, 0, size);
    for (i = 0; i < 20; i++, item++) {
        mdlId = fn_1_4DF4(0x97000B);
        item->mdlId = mdlId;
        Hu3DModelLayerSet(mdlId, 5);
        Hu3DModelAttrSet(mdlId, 0x40000001);
        Hu3DModelAttrSet(mdlId, 1);
        col = &item->col;
        col->flags = 0;
        col->mask = 0x8F;
        col->id = 3;
        col->no = i;
        col->type = 0;
        col->user = obj;
        col->owner = obj;
        col->func = NULL;
        col->u.actor.hook = NULL;
        col->u.actor.pos = &item->pos;
        col->u.actor.vel = &item->vel;
        col->u.actor.oldPos = *col->u.actor.pos;
        col->u.actor.radius = 75.0f;
        col->u.actor.unk4C = 0.0f;
        col->u.actor.height = 50.0f;
        col->u.actor.weight = 1.0f;
        fn_1_EE80(col);
        fn_1_D0D8(&item->line);
    }
    obj->objFunc = fn_1_9FE0;
}

void fn_1_9F7C(OMOBJ *obj, s32 side)
{
    M773_OBJWORK *work;
    s32 i;
    M773_ITEMA *item;
    work = obj->data;
    item = work->items;
    for (i = 0; i < 20; i++, item++) {
        if (item->mode == 0) {
            item->mode++;
            item->side = side;
            break;
        }
    }
}

void fn_1_9FE0(OMOBJ *obj)
{
    float max;
    s32 inView;
    s32 i;
    s32 side;
    M773_ITEMA *item;
    M773_OBJWORK *work;
    HuVecF *vec;
    HuVecF pos;
    work = obj->data;
    switch (work->mode) {
        case 0:
            work->mode++;
        case 1:
            work->mode++;
        case 2:
            if (!fn_1_D7C(1)) {
                break;
            }
            work->mode++;
            work->timer = 120.0 + (s32)(60.0 * M773_RANDF());
        case 3:
            if (MgSeqModeGet() == 6) {
                work->mode++;
                break;
            }
            if (--work->timer > 0) {
                break;
            }
            side = 4.0 * M773_RANDF();
            if (fn_1_9D5C(side)) {
                fn_1_DF8(side >> 1, &pos);
                if (pos.y < 2350.0) {
                    fn_1_9F7C(obj, side);
                }
                work->timer = 30.0 + (s32)(120.0 * M773_RANDF());
            }
            break;
        case 4:
            if (fn_1_D7C(3)) {
                work->mode++;
                for (i = 0, item = work->items; i < 20; i++, item++) {
                    item->mode = 0;
                    item->active = 0;
                    Hu3DModelAttrSet(item->mdlId, 1);
                    item->col.flags &= ~1;
                    item->line.active = 0;
                }
            }
            break;
    }
    for (i = 0, item = work->items; i < 20; i++, item++) {
        inView = TRUE;
        switch (item->mode) {
            case 0:
                break;
            case 1:
                item->mode++;
                item->time = 0;
                item->pos = lbl_1_data_4AC[item->side];
                vec = &item->rot;
                vec->x = vec->y = vec->z = 0.0f;
                vec = &item->vel;
                vec->x = vec->z = 0.0f;
                vec->y = -15.833333f;
                item->active = TRUE;
                Hu3DModelAttrReset(item->mdlId, 1);
                item->col.flags |= 1;
                item->line.active = TRUE;
                item->line.end = item->pos;
            case 2:
                Hu3D3Dto2D(&item->pos, 1, &pos);
                if (pos.y < 0.0 || pos.y > 480.0f) {
                    inView = FALSE;
                }
                if (inView) {
                    item->mode++;
                    HuAudFXPlay(item->pos.x < 0.0 ? 0x747 : 0x748);
                }
            case 3:
                if (item->col.hit) {
                    item->col.flags &= ~1;
                }
                fn_1_DF8(item->side >> 1, &pos);
                if (item->pos.y > 150.0 + pos.y) {
                    break;
                }
                item->mode = 4;
                break;
            case 4:
                if (item->col.hit) {
                    item->col.flags &= ~1;
                }
                item->vel.y += 2.5;
                max = 66.666664f;
                if (item->vel.y > max) {
                    item->vel.y = max;
                }
                if (item->pos.y < item->line.end.y) {
                    break;
                }
                item->mode = 0;
                item->active = 0;
                Hu3DModelAttrSet(item->mdlId, 1);
                item->col.flags &= ~1;
                item->line.active = 0;
                break;
        }
        if (item->active) {
            VECAdd(&item->pos, &item->vel, &item->pos);
            Hu3DModelPosSetV(item->mdlId, &item->pos);
            Hu3DModelRotSetV(item->mdlId, &item->rot);
            item->line.start = item->pos;
        }
    }
}

void fn_1_A67C(OMOBJ *obj)
{
    s32 mdlId;
    M773_COL *col;
    M773_ITEMB *item;
    s32 i;
    s32 size;
    M773_OBJWORK *work;
    work = obj->data;
    size = 20 * sizeof(M773_ITEMB);
    item = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    work->items = item;
    memset(item, 0, size);
    for (i = 0; i < 20; i++, item++) {
        mdlId = fn_1_4DF4(0x97000C);
        item->mdlId = mdlId;
        Hu3DModelLayerSet(mdlId, 5);
        Hu3DModelAttrSet(mdlId, 1);
        col = &item->col;
        col->flags = 0;
        col->mask = 0x10F;
        col->id = 4;
        col->no = i;
        col->type = 0;
        col->user = obj;
        col->owner = obj;
        col->func = NULL;
        col->u.actor.hook = NULL;
        col->u.actor.pos = &item->pos;
        col->u.actor.vel = &item->vel;
        col->u.actor.oldPos = *col->u.actor.pos;
        col->u.actor.radius = 75.0f;
        col->u.actor.unk4C = 0.0f;
        col->u.actor.height = 50.0f;
        col->u.actor.weight = 1.0f;
        fn_1_EE80(col);
    }
    obj->objFunc = fn_1_A844;
}

void fn_1_A7E0(OMOBJ *obj, s32 side)
{
    M773_OBJWORK *work;
    s32 i;
    M773_ITEMB *item;
    work = obj->data;
    item = work->items;
    for (i = 0; i < 20; i++, item++) {
        if (item->mode == 0) {
            item->mode++;
            item->side = side;
            break;
        }
    }
}

void fn_1_A844(OMOBJ *obj)
{
    float max;
    s32 inView;
    s32 i;
    s32 side;
    M773_ITEMB *item;
    M773_OBJWORK *work;
    HuVecF *vec;
    HuVecF pos;
    work = obj->data;
    switch (work->mode) {
        case 0:
            work->mode++;
        case 1:
            if (!fn_1_D7C(0)) {
                break;
            }
            fn_1_A7E0(obj, 0);
            fn_1_A7E0(obj, 3);
            work->mode++;
        case 2:
            if (!fn_1_D7C(1)) {
                break;
            }
            work->mode++;
            work->timer = 180.0 + (s32)(60.0 * M773_RANDF());
        case 3:
            if (MgSeqModeGet() == 6) {
                work->mode++;
                break;
            }
            if (--work->timer > 0) {
                break;
            }
            side = 4.0 * M773_RANDF();
            if (fn_1_9D5C(side)) {
                fn_1_DF8(side >> 1, &pos);
                if (pos.y < 2350.0) {
                    fn_1_A7E0(obj, side);
                }
                work->timer = 30.0 + (s32)(120.0 * M773_RANDF());
            }
            break;
        case 4:
            if (fn_1_D7C(3)) {
                work->mode++;
                for (i = 0, item = work->items; i < 20; i++, item++) {
                    item->mode = 0;
                    item->active = 0;
                    Hu3DModelAttrSet(item->mdlId, 1);
                    item->col.flags &= ~1;
                }
            }
            break;
    }
    for (i = 0, item = work->items; i < 20; i++, item++) {
        inView = TRUE;
        switch (item->mode) {
            case 0:
                break;
            case 1:
                item->mode++;
                item->time = 0;
                item->pos = lbl_1_data_4DC[item->side];
                vec = &item->rot;
                vec->x = 180.0f;
                vec->y = vec->z = 0.0f;
                vec = &item->vel;
                vec->x = vec->z = 0.0f;
                vec->y = -15.833333f;
                item->active = TRUE;
                Hu3DModelAttrReset(item->mdlId, 1);
                item->col.flags |= 1;
            case 2:
                Hu3D3Dto2D(&item->pos, 1, &pos);
                if (pos.y < 0.0 || pos.y > 480.0f) {
                    inView = FALSE;
                }
                if (inView) {
                    item->mode++;
                    HuAudFXPlay(item->pos.x < 0.0 ? 0x749 : 0x74A);
                }
            case 3:
                if (inView) {
                    item->rot.x += 4.0;
                }
                if (item->col.hit) {
                    item->mode = 4;
                    item->col.flags &= ~1;
                    item->vel.x = lbl_1_data_50C[item->side];
                    item->vel.y = 13.333333f;
            case 4:
                    item->vel.x *= 0.92;
                    item->vel.y -= 2.0;
                    max = -25.0f;
                    if (item->vel.y < max) {
                        item->vel.y = max;
                    }
                }
                if (item->pos.y > -500.0) {
                    break;
                }
                item->mode = 0;
                item->active = 0;
                Hu3DModelAttrSet(item->mdlId, 1);
                item->col.flags &= ~1;
                break;
        }
        if (item->active) {
            VECAdd(&item->pos, &item->vel, &item->pos);
            Hu3DModelPosSetV(item->mdlId, &item->pos);
            Hu3DModelRotSetV(item->mdlId, &item->rot);
        }
    }
}

void fn_1_AFA0(OMOBJ *obj)
{
    M773_ITEMC *item;
    s32 i;
    s32 mdlId;
    s32 size;
    M773_OBJWORK *work;
    work = obj->data;
    size = 60 * sizeof(M773_ITEMC);
    item = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    work->items = item;
    memset(item, 0, size);
    for (i = 0; i < 60; i++, item++) {
        mdlId = fn_1_4DF4(0x97000D);
        item->mdlId = mdlId;
        Hu3DModelLayerSet(mdlId, 7);
        Hu3DModelAttrSet(mdlId, 1);
    }
    obj->objFunc = fn_1_B0C8;
}

void fn_1_B050(OMOBJ *obj, HuVecF *pos)
{
    M773_OBJWORK *work;
    s32 i;
    M773_ITEMC *item;
    work = obj->data;
    item = work->items;
    for (i = 0; i < 60; i++, item++) {
        if (item->mode == 0) {
            item->mode++;
            item->pos = *pos;
            break;
        }
    }
}

void fn_1_B0C8(OMOBJ *obj)
{
    float max;
    s32 i;
    M773_ITEMC *item;
    M773_OBJWORK *work;
    HuVecF *vec;
    s32 j;
    HuVecF camPos;
    HuVecF pos;
    work = obj->data;
    fn_1_DF8(0, &camPos);
    switch (work->mode) {
        case 0:
            work->mode++;
            work->timer = 30.0 + (s32)(30.0 * M773_RANDF());
            for (j = 0; j < 20; j++) {
                pos.x = 800.0 * M773_RANDS();
                pos.y = 2650.0 * M773_RANDF();
                pos.z = 300.0f;
                fn_1_B050(obj, &pos);
            }
        case 1:
            if (fn_1_D7C(3)) {
                work->mode++;
                for (i = 0, item = work->items; i < 60; i++, item++) {
                    item->mode = 0;
                    item->active = 0;
                    Hu3DModelAttrSet(item->mdlId, 1);
                }
            }
            else if (--work->timer <= 0) {
                pos.x = 800.0 * M773_RANDS();
                pos.y = 1500.0 + camPos.y;
                pos.z = 300.0f;
                fn_1_B050(obj, &pos);
                work->timer = 30.0 + (s32)(30.0 * M773_RANDF());
            }
            break;
    }
    for (i = 0, item = work->items; i < 60; i++, item++) {
        switch (item->mode) {
            case 0:
                break;
            case 1:
                item->mode++;
                item->time = 0;
                item->rot.x = 360.0 * M773_RANDF();
                item->rot.y = 360.0 * M773_RANDF();
                item->rot.z = 360.0 * M773_RANDF();
                vec = &item->vel;
                vec->x = vec->z = 0.0f;
                vec->y = -2.5f;
                item->active = TRUE;
                Hu3DModelAttrReset(item->mdlId, 1);
            case 2:
                item->rot.x += 3.0 * M773_RANDF();
                item->rot.y += 3.0 * M773_RANDF();
                item->rot.z += 3.0 * M773_RANDF();
                item->vel.x += 0.03 * sin(M_PI * item->rot.x / 180.0);
                item->vel.y += 0.2 * M773_RANDS();
                max = -0.8333333f;
                if (item->vel.y > max) {
                    item->vel.y = max;
                }
                if (item->pos.y > -500.0) {
                    break;
                }
                item->mode = 0;
                item->active = 0;
                Hu3DModelAttrSet(item->mdlId, 1);
                break;
        }
        if (item->active) {
            VECAdd(&item->pos, &item->vel, &item->pos);
            Hu3DModelPosSetV(item->mdlId, &item->pos);
            Hu3DModelRotSetV(item->mdlId, &item->rot);
        }
    }
}

#pragma dont_inline on
void fn_1_B8C0(OMOBJ *obj)
{
    M773_COL *col;
    M773_OBJWORK *work;
    M773_PLAYERPARAM *param;
    M773_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    param = &player->param;
    mdlId = obj->mdlId[0];
    obj->work[0] = 1;
    player->no = 1;
    player->unkF4 = 0;
    player->idx = 1;
    player->com = 1;
    player->comDif = 4;
    player->camBit = 0xFFFF;
    player->param = lbl_1_data_26C;
    col = &player->col;
    col->flags = 1;
    col->mask = 0x3CF;
    col->id = 5;
    col->no = 0;
    col->type = 0;
    col->user = obj;
    col->func = (void (*)(void *))fn_1_BE8C;
    col->u.actor.hook = (M773_COLHOOK)fn_1_8808;
    col->u.actor.pos = &player->colPos;
    col->u.actor.vel = &player->vel;
    col->u.actor.radius = param->unk0;
    col->u.actor.unk4C = 0.0f;
    col->u.actor.height = player->param.height;
    col->u.actor.weight = 0.0f;
    fn_1_EE80(col);
    fn_1_6DEC(player);
    work->basePos = player->pos;
    fn_1_E5C(obj->work[0], player->no, 15);
    fn_1_973C(obj, 0);
    obj->objFunc = fn_1_BA48;
}
#pragma dont_inline reset

void fn_1_BA48(OMOBJ *obj)
{
    float limit;
    s32 side;
    s32 mdlId;
    M773_OBJWORK *work;
    M773_PLAYER *player;
    HuVecF camPos;
    work = obj->data;
    player = &work->player;
    side = work->no & 1;
    mdlId = obj->mdlId[0];
    fn_1_8F78(player);
    fn_1_7FDC(player);
    player->motEnd = fn_1_98A4(obj);
    switch (work->mode) {
        case 0:
            if (fn_1_7438(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 1:
            if (fn_1_7638(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 2:
            if (fn_1_7AAC(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 3:
            if (fn_1_BD18(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
    }
    fn_1_BE24(obj);
    VECAdd(&player->pos, &player->vel, &player->pos);
    fn_1_DF8(0, &camPos);
    limit = camPos.y - 500.0;
    if (player->pos.y < limit) {
        player->pos.y += 0.1 * (limit - player->pos.y);
    }
    fn_1_9938(obj);
}

s32 fn_1_BD18(M773_PLAYER *player)
{
    s32 done;
    M773_PLAYERPARAM *param;
    param = &player->param;
    done = 0;
    switch (player->mode) {
        case 0:
            if (fn_1_E44(player->no) >= 0) {
                fn_1_7FF8(player, param->motWin2, 1.0f);
            }
            else {
                fn_1_7FF8(player, param->motLose, 1.0f);
            }
            player->mode++;
            player->time = 0;
        case 1:
            if (fn_1_E44(player->no) >= 0 && player->time == 78) {
                fn_1_44A0(0x32D, &player->pos);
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

#pragma dont_inline on
void fn_1_BE24(OMOBJ *obj)
{
    M773_OBJWORK *work;
    M773_PLAYER *player;
    work = obj->data;
    player = &work->player;
    if (player->motReq != -1) {
        fn_1_973C(obj, player->motReq);
        Hu3DMotionSpeedSet(obj->mdlId[0], player->motSpeed);
    }
}
#pragma dont_inline reset

void fn_1_BE8C(OMOBJ *obj)
{
    M773_PLAYER *player;
    M773_OBJWORK *work;
    s32 mdlId;
    HuVecF pos;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    fn_1_8FAC(player, mdlId);
    pos = player->pos;
    pos.x = work->basePos.x;
    fn_1_DCC(player->no, &pos);
    Hu3DModelObjPosGet(mdlId, "c005m1-root_head", &player->camPos);
    player->camPos.y += 100.0;
    if (fn_1_D7C(3)) {
        Hu3DModelShadowSet(mdlId);
    }
}

float fn_1_BF5C(s32 no, float y)
{
    float min;
    float itemY;
    OMOBJ *obj;
    min = 12650.0f;
    obj = fn_1_96B4(2, 0);
    if (obj != NULL) {
        M773_OBJWORK *work = obj->data;
        M773_ITEMA *item = work->items;
        s32 i;
        for (i = 0; i < 20; i++, item++) {
            if (item->mode != 0 && item->active && item->side == no) {
                itemY = item->pos.y;
                if (itemY > y && itemY < min) {
                    min = itemY;
                }
            }
        }
    }
    obj = fn_1_96B4(3, 0);
    if (obj != NULL) {
        M773_OBJWORK *work = obj->data;
        M773_ITEMB *item = work->items;
        s32 i;
        for (i = 0; i < 20; i++, item++) {
            if (item->mode != 0 && item->active && item->side == no) {
                itemY = item->pos.y;
                if (itemY > y && itemY < min) {
                    min = itemY;
                }
            }
        }
    }
    return min - y;
}
