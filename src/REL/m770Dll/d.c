#include "REL/nomath.h"
#include "REL/m770Dll.h"
#include "game/audio.h"
#include "game/hsfex.h"
#include "game/mg/seqman.h"
#include "REL/camlib.h"
#include "game/charman.h"

void fn_1_98E0(OMOBJ *obj);
void fn_1_990C(OMOBJ *obj);
void fn_1_9920(OMOBJMAN *objman, M770_OBJDATA *data);
void fn_1_9B78(OMOBJ *obj);
OMOBJ *fn_1_9BCC(s32 kind, s32 no);
void fn_1_9C54(OMOBJ *obj, s32 motNo);
s32 fn_1_9DBC(OMOBJ *obj);
void fn_1_9E50(OMOBJ *obj);
void fn_1_9F50(OMOBJ *obj);
void fn_1_A0DC(OMOBJ *obj);
void fn_1_A110(OMOBJ *obj);
void fn_1_A114(OMOBJ *obj);
void fn_1_A184(OMOBJ *obj);
void fn_1_A954(OMOBJ *obj);
void fn_1_B74C(OMOBJ *obj);
void fn_1_A3C0(OMOBJ *obj);
void fn_1_A3D0(OMOBJ *obj);
void fn_1_A3D4(s32 type, s32 owner, s32 slot, HuVecF *pos);
void fn_1_A508(void);
void fn_1_AAE4(s32 no, HuVecF *out);
void fn_1_AC40(OMOBJ *obj);
s32 fn_1_B6BC(M770_COL *col, M770_COL *other);

/* main.c */
s32 fn_1_F54(s32 no);
void fn_1_F6C(s32 no);
s32 fn_1_FA4(s32 no);
s32 fn_1_FB0(s32 no);
/* b.c */
CAMLIB_CAM *fn_1_24B4(u32 camBit);
/* e.c */
void fn_1_DEBC(s32 no, float *x, float *y);

extern M770_MOTDATA lbl_1_data_35C[];
/* c.c */
void fn_1_7F6C(M770_PLAYER *player);
s32 fn_1_90B4(M770_COL *col, M770_COL *other);
void fn_1_96BC(M770_PLAYER *player);
void fn_1_96F0(M770_PLAYER *player, s32 mdlId);
/* d.c */
void fn_1_B8E8(OMOBJ *obj);
void fn_1_BACC(OMOBJ *obj);
s32 fn_1_BBA0(M770_PLAYER *player);
s32 fn_1_C014(M770_PLAYER *player);
s32 fn_1_C188(M770_PLAYER *player);
s32 fn_1_C344(M770_PLAYER *player, s32 param);
s32 fn_1_C648(M770_PLAYER *player, s32 param);
s32 fn_1_C814(M770_PLAYER *player, float speed);
s32 fn_1_CE1C(M770_PLAYER *player, float grav, float vy, s32 a, s32 b);
void fn_1_7F88(M770_PLAYER *player, s32 motNo, float speed);
float fn_1_5210(float a, float b, float t);
float fn_1_532C(float a, float b);
float fn_1_53E0(HuVecF *a, HuVecF *b);
s32 fn_1_C980(M770_PLAYER *player, float speed);
s32 fn_1_46A4(s32 seNo, HuVecF *pos);
s32 fn_1_1040(void);
void fn_1_D150(OMOBJ *obj);
/* b.c */
s32 fn_1_41D0(s32 seNo, HuVecF *pos);
s32 fn_1_573C(HuVecF *start, HuVecF *end, float grav, float vy, HuVecF *vel);
/* e.c */
void fn_1_DDE8(s32 no, s32 value);
extern OMOBJ *lbl_1_bss_3D4[128];
extern float lbl_1_bss_3C8;
extern float lbl_1_bss_3CC;
extern float lbl_1_bss_3D0;
extern OMOBJ *lbl_1_bss_5D4;
extern OMOBJ *lbl_1_bss_3C4;
extern s32 lbl_1_bss_3C0;
extern s32 lbl_1_bss_380[16];

extern M770_OBJDATA lbl_1_data_3D4[7];

s32 lbl_1_data_508[4] = { 0x733, 0x734, 0x733, 0x734 };



void fn_1_97F4(OMOBJMAN *objman)
{
    s32 *work;
    s32 i;
    OMOBJ **list;
    OMOBJ *obj;
    M770_OBJDATA *data;
    for (list = lbl_1_bss_3D4, i = 0; i < 128; i++, list++) {
        *list = NULL;
    }
    obj = omAddObjEx(objman, 12, 0, 0, -1, fn_1_98E0);
    lbl_1_bss_5D4 = obj;
    obj->stat |= 0x100;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(s32), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(s32));
    for (data = lbl_1_data_3D4; data->num != -1; data++) {
        fn_1_9920(objman, data);
    }
}

void fn_1_98DC(void) { }

void fn_1_98E0(OMOBJ *obj)
{
    s32 *work = obj->data;
    *work = 0;
    obj->objFunc = fn_1_990C;
}

void fn_1_990C(OMOBJ *obj)
{
    s32 *work = obj->data;
}

void fn_1_9920(OMOBJMAN *objman, M770_OBJDATA *data)
{
    s32 motId;
    s32 i;
    M770_MOTDATA *mot;
    M770_PLAYER *player;
    s32 mdlId;
    M770_OBJWORK *work;
    OMOBJ *obj;
    s32 j;
    for (i = 0; i < data->num; i++) {
        obj = omAddObjEx(objman, 12, 1, 9, 0, data->func);
        fn_1_9B78(obj);
        work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M770_OBJWORK), HU_MEMNUM_OVL);
        obj->data = work;
        memset(work, 0, sizeof(M770_OBJWORK));
        obj->stat |= 0x100;
        player = &work->player;
        work->data = data;
        work->no = data->noBase + i;
        player->motNo = -1;
        for (j = 0; j < 1; j++) {
            obj->mdlId[j] = -1;
        }
        for (j = 0; j < 9; j++) {
            obj->mtnId[j] = -1;
        }
        if (data->dataNum >= 0) {
            if (data->local) {
                mdlId = fn_1_4FF8(data->dataNum);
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
            for (j = 0; j < 9; j++, mot++) {
                motId = mot->dataNum;
                if (motId == -2) {
                    break;
                }
                if (motId != -1) {
                    obj->mtnId[j] = fn_1_5100(mdlId, motId);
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

void fn_1_9B78(OMOBJ *obj)
{
    s32 i;
    OMOBJ **list;
    for (list = lbl_1_bss_3D4, i = 0; i < 128; i++, list++) {
        if (*list == NULL) {
            *list = obj;
            break;
        }
    }
}

OMOBJ *fn_1_9BCC(s32 kind, s32 no)
{
    s32 i;
    OMOBJ *obj;
    OMOBJ **list;
    M770_OBJWORK *work;
    for (list = lbl_1_bss_3D4, i = 0; i < 128; i++, list++) {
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

void fn_1_9C54(OMOBJ *obj, s32 motNo)
{
    M770_PLAYER *player;
    M770_MOTDATA *mot;
    u32 attr;
    M770_OBJWORK *work;
    s32 mdlId;
    s32 motId;
    work = obj->data;
    player = &work->player;
    if (motNo == -1) {
        player->motNo = -1;
    }
    else if (player->motNo != motNo && motNo < 9) {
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
            if (player->motNo < 0 || 0.0 == mot->shift || fn_1_F54(7)) {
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

s32 fn_1_9DBC(OMOBJ *obj)
{
    M770_PLAYER *player;
    s32 mdlId;
    M770_OBJWORK *work;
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

static inline s32 fn_1_9DBC_inline(OMOBJ *obj)
{
    M770_PLAYER *player;
    s32 mdlId;
    M770_OBJWORK *work;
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

void fn_1_9E50(OMOBJ *obj)
{
    M770_PLAYER *player;
    s32 mdlId;
    M770_OBJWORK *work;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    if ((player->motAttr & 0x40000001) && Hu3DMotionShiftIDGet(mdlId) < 0) {
        Hu3DModelAttrSet(mdlId, 0x40000001);
        player->motAttr &= ~0x40000001;
    }
    if (player->motWait) {
        if (fn_1_9DBC_inline(obj)) {
            player->motWait = 0;
        }
    }
}

void fn_1_9F50(OMOBJ *obj)
{
    s32 mdlId;
    M770_OBJWORK *work;
    M770_PLAYER *player;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    player->rot.y = fmodf(player->rot.y, 360);
    player->rot.x = player->rot.z = 0.0f;
    Hu3DModelPosSetV(mdlId, &player->pos);
    Hu3DModelRotSetV(mdlId, &player->rot);
    work->time++;
}

static inline void fn_1_9E50_inline(OMOBJ *obj)
{
    M770_PLAYER *player;
    s32 mdlId;
    M770_OBJWORK *work;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    if ((player->motAttr & 0x40000001) && Hu3DMotionShiftIDGet(mdlId) < 0) {
        Hu3DModelAttrSet(mdlId, 0x40000001);
        player->motAttr &= ~0x40000001;
    }
    if (player->motWait) {
        if (fn_1_9DBC_inline(obj)) {
            player->motWait = 0;
        }
    }
}

static inline void fn_1_9F50_inline(OMOBJ *obj)
{
    s32 mdlId;
    M770_OBJWORK *work;
    M770_PLAYER *player;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    player->rot.y = fmodf(player->rot.y, 360);
    player->rot.x = player->rot.z = 0.0f;
    Hu3DModelPosSetV(mdlId, &player->pos);
    Hu3DModelRotSetV(mdlId, &player->rot);
    work->time++;
}


void fn_1_A02C(s32 mdlId, char *name, HuVecF *pos, HuVecF *rot)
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

void fn_1_A0D8(OMOBJ *obj) { }

void fn_1_A0DC(OMOBJ *obj)
{
    M770_OBJWORK *work;
    M770_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    obj->objFunc = fn_1_A110;
}

void fn_1_A110(OMOBJ *obj) { }

void fn_1_A114(OMOBJ *obj)
{
    M770_OBJWORK *work;
    M770_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    lbl_1_bss_3D0 = 0.0f;
    lbl_1_bss_3CC = lbl_1_bss_3C8 = 0.0f;
    obj->objFunc = fn_1_A184;
}

void fn_1_A184(OMOBJ *obj)
{
    M770_OBJWORK *work;
    M770_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    lbl_1_bss_3C8 = lbl_1_bss_3CC;
    lbl_1_bss_3CC = fmodf(lbl_1_bss_3CC + lbl_1_bss_3D0, 360);
    player->rot.y = lbl_1_bss_3CC;
    Hu3DModelRotSetV(mdlId, &player->rot);
    switch (work->mode) {
        case 0:
            work->mode++;
            work->seNo = -1;
        case 1:
            if (!fn_1_F54(3)) {
                break;
            }
            work->mode++;
            work->seNo = HuAudFXPlay(0x735);
        case 2:
            if ((lbl_1_bss_3D0 += 0.05) < 3.0) {
                break;
            }
            lbl_1_bss_3D0 = 3.0f;
            fn_1_F6C(4);
            work->mode++;
        case 3:
            if (!fn_1_F54(5)) {
                break;
            }
            work->mode++;
            if (work->seNo != -1) {
                HuAudFXStop(work->seNo);
                work->seNo = -1;
            }
        case 4:
            if (!fn_1_F54(6)) {
                break;
            }
            lbl_1_bss_3D0 = 0.0f;
            work->mode++;
            break;
    }
}

void fn_1_A3C0(OMOBJ *obj)
{
    obj->objFunc = fn_1_A3D0;
}

void fn_1_A3D0(OMOBJ *obj) { }

static inline void fn_1_A3D4_inline(s32 type, s32 owner, s32 slot, HuVecF *pos)
{
    OMOBJ *obj;
    M770_OBJWORK *work;
    M770_ITEM *item;
    s32 kind;
    s32 i;
    M770_COL *col;
    obj = lbl_1_bss_3C4;
    work = obj->data;
    item = work->items;
    kind = type;
    if (kind == 2) {
        kind = 0;
    }
    if (kind == 4) {
        kind = 3;
    }
    for (i = 0; i < 36; i++, item++) {
        if (item->kind == kind && item->mode == 0) {
            item->mode++;
            item->kind = type;
            item->owner = owner;
            item->slot = slot;
            item->spin = 0;
            item->pos = *pos;
            item->pos2 = *pos;
            if (type != 2) {
                col = &item->col;
                col->flags |= 1;
                col->mask = fn_1_FB0(owner) | 0x80;
            }
            if (slot >= 0) {
                lbl_1_bss_380[slot] = type;
            }
            break;
        }
    }
}

void fn_1_A3D4(s32 type, s32 owner, s32 slot, HuVecF *pos)
{
    OMOBJ *obj;
    M770_OBJWORK *work;
    M770_ITEM *item;
    s32 kind;
    s32 i;
    M770_COL *col;
    obj = lbl_1_bss_3C4;
    work = obj->data;
    item = work->items;
    kind = type;
    if (kind == 2) {
        kind = 0;
    }
    if (kind == 4) {
        kind = 3;
    }
    for (i = 0; i < 36; i++, item++) {
        if (item->kind == kind && item->mode == 0) {
            item->mode++;
            item->kind = type;
            item->owner = owner;
            item->slot = slot;
            item->spin = 0;
            item->pos = *pos;
            item->pos2 = *pos;
            if (type != 2) {
                col = &item->col;
                col->flags |= 1;
                col->mask = fn_1_FB0(owner) | 0x80;
            }
            if (slot >= 0) {
                lbl_1_bss_380[slot] = type;
            }
            break;
        }
    }
}

void fn_1_A508(void)
{
    s32 tbl[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 3, 3 };
    HuVecF pos;
    s32 owner = 0;
    s32 i;
    s32 j;
    s32 k;
    s32 type;
    s32 tmp;
    float angle;
    for (i = 0; i < 16; i++) {
        lbl_1_bss_380[i] = tbl[i];
    }
    for (i = 0; i < 50; i++) {
        for (j = 0; j < 16; j++) {
            k = 16.0 * M770_RANDF();
            tmp = lbl_1_bss_380[j];
            lbl_1_bss_380[j] = lbl_1_bss_380[k];
            lbl_1_bss_380[k] = tmp;
        }
    }
    k = 1;
    tmp = 0;
    if (lbl_1_bss_380[k] != 0) {
        for (j = 0; j < 16; j++) {
            if (tmp == lbl_1_bss_380[j]) {
                lbl_1_bss_380[j] = lbl_1_bss_380[k];
                lbl_1_bss_380[k] = tmp;
            }
        }
    }
    for (i = 0; i < 16; i++) {
        type = lbl_1_bss_380[i];
        angle = 22.5 * (0.5 + (float)i);
        pos.x = 405.0 * sin(M_PI * angle / 180.0);
        pos.z = 405.0 * cos(M_PI * angle / 180.0);
        pos.y = 70.0f;
        fn_1_A3D4_inline(type, owner, i, &pos);
    }
}

void fn_1_A954(OMOBJ *obj)
{
    static const M770_COLINIT colInit = { { 2, 0x80, 2, 0, 0, NULL, NULL, NULL, 0, { { NULL, NULL, NULL, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 50.0f, 0.0f, 0.0f, 1.0f } } } };
    M770_OBJWORK *work;
    M770_ITEM *item;
    s32 size;
    s32 i;
    s32 mdlId;
    M770_COL *col;
    work = obj->data;
    lbl_1_bss_3C4 = obj;
    lbl_1_bss_3C0 = 0;
    size = 36 * sizeof(M770_ITEM);
    item = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    work->items = item;
    memset(item, 0, size);
    for (i = 0; i < 36; i++, item++) {
        if (i < 30) {
            item->kind = 0;
            mdlId = fn_1_4FF8(0x94000B);
        } else if (i < 33) {
            item->kind = 1;
            mdlId = fn_1_4FF8(0x94000C);
        } else {
            item->kind = 3;
            mdlId = fn_1_4FF8(0x94000D);
        }
        item->mdlId = mdlId;
        Hu3DModelShadowSet(mdlId);
        Hu3DModelLayerSet(mdlId, 4);
        Hu3DModelAttrSet(mdlId, 1);
        col = &item->col;
        *(M770_COLINIT *)col = colInit;
        col->no += i;
        col->user = obj;
        col->owner = obj;
        col->u.actor.hook = (M770_COLHOOK)fn_1_B6BC;
        col->u.actor.pos = &item->pos2;
        col->u.actor.unk5C = item->kind;
        fn_1_FC10(col);
    }
    fn_1_A508();
    obj->objFunc = fn_1_AC40;
}

void fn_1_AAE4(s32 no, HuVecF *out)
{
    s32 camBit;
    CAMLIB_CAM *cam;
    float vpX;
    float vpW;
    float scale;
    HuVecF pos;
    float x;
    camBit = fn_1_FA4(no);
    cam = fn_1_24B4(camBit);
    vpX = cam->vpX;
    vpW = cam->vpW;
    scale = vpW / 640.0;
    fn_1_DEBC(no, &pos.x, &pos.y);
    x = 1.1111111111111112 * pos.x - (vpX + vpW / 2.0f);
    pos.x = 288.0 + 576.0f * scale * (x / vpW);
    pos.y += 15.0;
    pos.z = 750.0f;
    Hu3D2Dto3D(&pos, camBit, out);
}


static inline void fn_1_AAE4_inline(s32 no, HuVecF *out)
{
    s32 camBit;
    CAMLIB_CAM *cam;
    float vpX;
    float vpW;
    float scale;
    HuVecF pos;
    float x;
    camBit = fn_1_FA4(no);
    cam = fn_1_24B4(camBit);
    vpX = cam->vpX;
    vpW = cam->vpW;
    scale = vpW / 640.0;
    fn_1_DEBC(no, &pos.x, &pos.y);
    x = 1.1111111111111112 * pos.x - (vpX + vpW / 2.0f);
    pos.x = 288.0 + 576.0f * scale * (x / vpW);
    pos.y += 15.0;
    pos.z = 750.0f;
    Hu3D2Dto3D(&pos, camBit, out);
}


static inline void fn_1_VecZero(HuVecF *v)
{
    v->x = v->y = v->z = 0.0f;
}

void fn_1_AC40(OMOBJ *obj)
{
    M770_OBJWORK *work;
    M770_ITEM *item;
    HuVecF *vec;
    s32 i;
    s32 done;
    float s;
    float c;
    float floorY;
    float angle;
    float scale;
    HuVecF pos;
    work = obj->data;
    item = work->items;
    lbl_1_bss_3C0 = 0;
    s = sin(M_PI * -lbl_1_bss_3CC / 180.0);
    c = cos(M_PI * -lbl_1_bss_3CC / 180.0);
    for (i = 0; i < 36; i++, item++) {
        done = 0;
        switch (item->mode) {
            case 1:
                vec = &item->rot;
                vec->x = vec->y = vec->z = 0.0f;
                vec = &item->vel;
                vec->x = vec->y = vec->z = 0.0f;
                if (item->kind < 3) {
                    item->scale = 1.0f;
                } else {
                    item->scale = 0.8f;
                }
                item->disp = 1;
                Hu3DModelAttrReset(item->mdlId, 1);
                if (item->kind == 2) {
                    lbl_1_bss_3C0 = 1;
                    item->mode = 30;
                    item->rot.y = 180.0f;
                    break;
                }
                if (item->kind == 4) {
                    item->mode = 45;
                    break;
                }
                item->mode = 10;
                item->spin = 1;
            case 10:
                if (item->hit == 0) {
                    break;
                }
                lbl_1_bss_3C0 = 1;
                if (item->owner >= 4) {
                    item->mode = 40;
                    break;
                }
                if (item->kind != 3) {
                    fn_1_41D0(0x732, &item->pos2);
                    item->mode = 20;
                    break;
                }
                item->mode++;
                item->vel.y = 23.333334f;
            case 11:
                lbl_1_bss_3C0 = 1;
                item->pos.x *= 0.982;
                item->pos.z *= 0.982;
                item->vel.y -= 1.3333333333333333;
                if (item->vel.y > 0.0) {
                    break;
                }
                floorY = 108.0f;
                if (item->pos2.y > floorY) {
                    break;
                }
                item->pos2.y = floorY;
                item->vel.y = 0.0f;
                item->spin = 0;
                item->mode++;
                item->timer = 48;
                break;
            case 12:
                lbl_1_bss_3C0 = 1;
                if ((item->timer & 1) == 0) {
                    Hu3DModelAttrSet(item->mdlId, 1);
                } else {
                    Hu3DModelAttrReset(item->mdlId, 1);
                }
                if (--item->timer > 0) {
                    break;
                }
                done = 1;
                break;
            case 20:
                lbl_1_bss_3C0 = 1;
                item->scale += 0.1;
                item->pos2.y += 50.0;
                if (item->scale < 1.5) {
                    break;
                }
                item->mode++;
            case 21:
                lbl_1_bss_3C0 = 1;
                item->scale -= 0.15;
                if (item->scale > 1.0) {
                    break;
                }
                item->scale = 1.0f;
                if (item->kind == 0) {
                    item->mode = 30;
                    break;
                }
                item->mode++;
                item->timer = 5;
                item->timer2 = 2;
            case 22:
                lbl_1_bss_3C0 = 1;
                if (--item->timer2 > 0) {
                    break;
                }
                item->scale -= 0.05;
                item->timer2 = 8;
                fn_1_A3D4_inline(2, item->owner, -1, &item->pos2);
                if (--item->timer > 0) {
                    break;
                }
                done = 1;
                break;
            case 30:
                lbl_1_bss_3C0 = 1;
                item->mode++;
                item->t = 0.0f;
                item->startPos = item->pos2;
                item->spin = 0;
            case 31:
                lbl_1_bss_3C0 = 1;
                item->rot.y += 10.0;
                item->t += 0.04;
                fn_1_AAE4_inline(item->owner, &item->endPos);
                fn_1_56E4(&item->startPos, &item->endPos, item->t, &item->pos2);
                if (item->t < 1.0) {
                    break;
                }
                fn_1_DDE8(item->owner, 1);
                HuAudFXPlay(lbl_1_data_508[item->owner]);
                done = 1;
                break;
            case 40:
                done = 1;
                break;
            case 45:
                item->mode++;
                item->spin = 0;
                angle = 33.75f;
                item->pos.x = 405.0 * sin(M_PI * angle / 180.0);
                item->pos.z = 405.0 * cos(M_PI * angle / 180.0);
                item->pos.y = 40.0f;
                item->timer = fn_1_573C(&item->pos2, &item->pos, 1.0896277f, 2000.0f, &item->vel);
            case 46:
                item->vel.y -= 1.0896277777777779;
                if (--item->timer > 0) {
                    break;
                }
                item->mode = 10;
                item->kind = 3;
                item->spin = 1;
                item->vel.x = 0.0f;
                item->vel.y = 0.0f;
                item->vel.z = 0.0f;
                if (item->slot >= 0) {
                    lbl_1_bss_380[item->slot] = item->kind;
                }
                fn_1_F6C(3);
                break;
        }
        if (done) {
            item->mode = 0;
            item->disp = 0;
            Hu3DModelAttrSet(item->mdlId, 1);
            if (item->kind == 2) {
                item->kind = 0;
            }
        }
        if (item->mode != 0) {
            PSVECAdd(&item->pos2, &item->vel, &item->pos2);
            if (item->spin) {
                item->pos2.x = item->pos.x * c - item->pos.z * s;
                item->pos2.z = item->pos.x * s + item->pos.z * c;
                item->rot.y = lbl_1_bss_3CC;
            }
        }
        if (item->disp) {
            pos = item->pos2;
            Hu3DModelPosSetV(item->mdlId, &pos);
            Hu3DModelRotSetV(item->mdlId, &item->rot);
            scale = item->scale;
            Hu3DModelScaleSet(item->mdlId, scale, scale, scale);
        }
    }
}

s32 fn_1_B6BC(M770_COL *col, M770_COL *other)
{
    OMOBJ *obj;
    M770_OBJWORK *work;
    M770_ITEM *item;
    if (other->type == 0) {
        obj = col->user;
        work = obj->data;
        item = work->items;
        item += col->no;
        item->hit = 1;
        item->owner = other->u.actor.unk5C;
        col->flags &= ~1;
        if (item->slot >= 0) {
            lbl_1_bss_380[item->slot] = -1;
        }
    }
    return 1;
}

HuVecF lbl_1_data_5D4[2] = { { 0.0f, 78.0f, 15.0f }, { 400.0f, 78.0f, 800.0f } };

void fn_1_B74C(OMOBJ *obj)
{
    M770_OBJWORK *work;
    M770_PLAYER *player;
    M770_PLAYERPARAM *param;
    s32 mdlId;
    M770_COL *col;
    work = obj->data;
    player = &work->player;
    param = &player->param;
    mdlId = obj->mdlId[0];
    work->basePos = lbl_1_data_5D4[0];
    player->pos = lbl_1_data_5D4[1];
    player->no = 4;
    work->mdlId = mdlId;
    fn_1_9C54(obj, 0);
    player->hookMdlId = fn_1_4FF8(0x94000A);
    Hu3DModelHookSet(mdlId, "c005m1-itemhook-r", player->hookMdlId);
    Hu3DModelLayerSet(player->hookMdlId, 4);
    Hu3DModelAttrSet(player->hookMdlId, 0x40000002);
    Hu3DModelAttrSet(player->hookMdlId, 1);
    col = &player->col;
    col->flags = 1;
    col->mask = 0x18F;
    col->id = 3;
    col->no = 0;
    col->type = 0;
    col->user = obj;
    col->func = (void (*)(void *))fn_1_BACC;
    col->u.actor.hook = (M770_COLHOOK)fn_1_90B4;
    col->u.actor.pos = &player->pos;
    col->u.actor.vel = &player->vel;
    col->u.actor.radius = param->radius;
    col->u.actor.unk4C = 0.0f;
    col->u.actor.height = player->param.height;
    col->u.actor.weight = 0.0f;
    col->u.actor.unk5C = player->no;
    fn_1_FC10(col);
    obj->objFunc = fn_1_B8E8;
}

void fn_1_B8E8(OMOBJ *obj)
{
    M770_OBJWORK *work;
    M770_PLAYER *player;
    work = obj->data;
    player = &work->player;
    fn_1_96BC(player);
    fn_1_7F6C(player);
    switch (work->mode) {
        case 0:
            work->mode++;
            player->mode = 0;
        case 1:
            if (fn_1_BBA0(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 2:
            if (fn_1_C014(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 3:
            if (fn_1_C188(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
    }
    fn_1_D150(obj);
    PSVECAdd(&player->pos, &player->vel, &player->pos);
    fn_1_9E50_inline(obj);
}

void fn_1_BACC(OMOBJ *obj)
{
    M770_OBJWORK *work;
    s32 i;
    work = obj->data;
    i = (s32)work;
    fn_1_9F50_inline(obj);
}

s32 fn_1_BBA0(M770_PLAYER *player)
{
    M770_OBJWORK *work;
    HuVecF pos;
    float angle;
    s32 ret;
    work = (M770_OBJWORK *)player;
    ret = 0;
    switch (player->mode) {
        case 0:
            player->mode++;
            player->time = 0;
        case 1:
            if (!fn_1_F54(1)) {
                break;
            }
            player->mode++;
            player->time = 0;
            player->turnMode = 0;
            player->targetPos = work->basePos;
            angle = 33.75f;
            player->targetPos.x = 405.0 * sin(M_PI * angle / 180.0);
            player->targetPos.z = 405.0 * cos(M_PI * angle / 180.0);
            player->targetPos.y = 40.0f;
        case 2:
            if (!fn_1_CE1C(player, 2.1792555f, 1400.0f, 6, 1)) {
                break;
            }
            player->mode++;
            player->time = 0;
            player->turnMode = 0;
            player->targetPos = work->basePos;
        case 3:
            if (!fn_1_CE1C(player, 2.1792555f, 800.0f, 12, 1)) {
                break;
            }
            player->mode++;
            player->time = 0;
            player->turnMode = 0;
            player->rotTarget = 0.0f;
        case 4:
            if (!fn_1_C814(player, 0.3f)) {
                break;
            }
            player->mode++;
            player->time = 0;
            player->col.flags &= ~1;
        case 5:
            if (++player->time < 6) {
                break;
            }
            player->mode++;
            player->time = 0;
            fn_1_7F88(player, 7, 1.0f);
            Hu3DModelAttrReset(player->hookMdlId, 1);
            Hu3DModelAttrReset(player->hookMdlId, 0x40000002);
            player->motWait = 1;
        case 6:
            if (++player->time < 140) {
                break;
            }
            player->mode++;
            player->time = 0;
            Hu3DModelAttrSet(player->hookMdlId, 1);
            Hu3DModelObjPosGet(work->mdlId, "c005m1-itemhook-r", &pos);
            fn_1_A3D4_inline(4, 0, 1, &pos);
            fn_1_46A4(0x736, &player->pos);
        case 7:
            if (player->motWait) {
                break;
            }
            player->mode++;
            player->time = 0;
            fn_1_7F88(player, 0, 1.0f);
            fn_1_F6C(2);
        case 8:
            if (MgSeqModeGet() != 5) {
                break;
            }
            player->mode++;
            player->time = 0;
        default:
            ret = 1;
            break;
    }
    return ret;
}

typedef struct M770Orbit_s {
    HuVecF center;
    float unkC;
} M770_ORBIT;

typedef struct M770BossAct_s {
    s32 (*func)(M770_PLAYER *player, s32 param);
    s32 param;
} M770_BOSSACT;

M770_BOSSACT lbl_1_data_624[4] = { { fn_1_C344, 0 }, { fn_1_C648, 0 }, { fn_1_C344, 0 }, { fn_1_C648, 1 } };

HuVecF lbl_1_data_644 = { 0.0f, 78.0f, 15.0f };

M770_ORBIT lbl_1_data_650 = { { 0.0f, 78.0f, 15.0f }, 0.0f };

s32 fn_1_C014(M770_PLAYER *player)
{
    M770_OBJWORK *work;
    s32 next;
    s32 ret;
    s32 num;
    work = (M770_OBJWORK *)player;
    ret = 0;
    num = 4;
    switch (player->mode) {
        case 0:
            player->mode++;
            player->time = 0;
            player->orbitAngle = 0.0f;
            work->unk270 = num - 1;
        case 1:
            player->mode++;
            player->subMode = 0;
            next = work->unk270 + 1;
            if (next >= num) {
                next = 0;
            }
            work->unk270 = next;
        case 2:
            next = work->unk270;
            if (lbl_1_data_624[next].func(player, lbl_1_data_624[next].param)) {
                player->mode--;
            }
        case 3:
            if (MgSeqModeGet() == 5 || player->motNo == 5) {
                break;
            }
            player->vel.x = 0.0f;
            player->vel.y = 0.0f;
            player->vel.z = 0.0f;
            fn_1_7F88(player, 0, 1.0f);
        default:
            ret = 1;
            break;
    }
    return ret;
}

s32 fn_1_C188(M770_PLAYER *player)
{
    M770_OBJWORK *work;
    s32 ret;
    work = (M770_OBJWORK *)player;
    ret = 0;
    switch (player->mode) {
        case 0:
            player->mode++;
        case 1:
            if (!fn_1_F54(6)) {
                break;
            }
            player->pos = lbl_1_data_644;
            player->rot.x = 0.0f;
            player->rot.y = 0.0f;
            player->rot.z = 0.0f;
            player->vel.x = 0.0f;
            player->vel.y = 0.0f;
            player->vel.z = 0.0f;
            Hu3DModelAttrReset(work->mdlId, 1);
            fn_1_7F88(player, 0, 1.0f);
            player->mode++;
        case 2:
            if (MgSeqModeGet() != 8 || !fn_1_1040()) {
                break;
            }
            fn_1_7F88(player, 8, 1.0f);
            player->mode++;
            player->time = 0;
        case 3:
            if (++player->time < 78) {
                break;
            }
            player->mode++;
            player->time = 0;
            fn_1_46A4(0x32D, &player->pos);
        default:
            ret = 1;
            break;
    }
    return ret;
}

s32 fn_1_C344(M770_PLAYER *player, s32 param)
{
    s32 ret;
    ret = 0;
    switch (player->subMode) {
        case 0:
            player->subMode++;
            player->subTime = 0;
            player->turnMode = 0;
            player->rotTarget = 0.0f;
            player->targetPos = lbl_1_data_650.center;
            player->turnSpeed = (((s32)frand() & 1) == 0) ? -1.5 : 1.5;
            player->orbitAngle += 20.0 * player->turnSpeed;
        case 1:
            player->orbitAngle = fmodf(player->orbitAngle + player->turnSpeed, 360);
            player->targetPos.x = lbl_1_data_650.center.x + 100.0 * sin(M_PI * player->orbitAngle / 180.0);
            player->targetPos.y = lbl_1_data_650.center.y;
            player->targetPos.z = lbl_1_data_650.center.z + 100.0 * (0.9 * cos(M_PI * player->orbitAngle / 180.0));
            fn_1_C980(player, 4.1666665f);
            if (++player->subTime < 180) {
                break;
            }
            player->subMode++;
            player->subTime = 0;
            player->turnMode = 0;
            player->rotTarget = 0.0f;
            player->vel.x = 0.0f;
            player->vel.y = 0.0f;
            player->vel.z = 0.0f;
            fn_1_7F88(player, 0, 1.0f);
        case 2:
            fn_1_C814(player, 0.2f);
            if (++player->subTime < 30) {
                break;
            }
            player->subMode++;
        default:
            ret = 1;
            break;
    }
    return ret;
}

s32 fn_1_C648(M770_PLAYER *player, s32 param)
{
    s32 ret;
    s32 motNo;
    ret = 0;
    switch (player->subMode) {
        case 0:
            player->subMode++;
            player->turnMode = 0;
            player->rotTarget = 0.0f;
        case 1:
            if (!fn_1_C814(player, 0.2f)) {
                break;
            }
            player->subMode++;
            player->subTime = 0;
        case 2:
            if (++player->subTime < 30) {
                break;
            }
            player->subMode++;
            player->subTime = 0;
            player->motWait = 0;
        case 3:
            if (player->motWait) {
                break;
            }
            if (++player->subTime <= 2) {
                player->motWait = 1;
                player->motNo = 5;
                motNo = (param == 0) ? 1 : 2;
                fn_1_7F88(player, motNo, 1.0f);
                fn_1_41D0(0x32D, &player->pos);
                break;
            }
            player->subMode++;
            player->subTime = 0;
            fn_1_7F88(player, 0, 1.0f);
        case 4:
            if (++player->subTime < 30) {
                break;
            }
            player->subMode++;
            player->subTime = 0;
        default:
            ret = 1;
            break;
    }
    return ret;
}

s32 fn_1_C814(M770_PLAYER *player, float speed)
{
    s32 ret;
    ret = 0;
    switch (player->turnMode) {
        case 0:
            player->turnMode++;
            if (fabs(fn_1_532C(player->rot.y, player->rotTarget)) > 30.0) {
                fn_1_7F88(player, 3, 1.0f);
            }
        case 1:
            player->rot.y = fn_1_5210(player->rot.y, player->rotTarget, speed);
            if (fabs(fn_1_532C(player->rot.y, player->rotTarget)) > 3.0) {
                break;
            }
            player->rot.y = player->rotTarget;
            fn_1_7F88(player, 0, 1.0f);
        default:
            ret = 1;
            break;
    }
    return ret;
}

s32 fn_1_C980(M770_PLAYER *player, float speed)
{
    s32 idleMot;
    s32 walkMot;
    float dx;
    float dz;
    float dist;
    float angle;
    float vx;
    float vz;
    idleMot = 0;
    walkMot = 3;
    dx = player->targetPos.x - player->pos.x;
    dz = player->targetPos.z - player->pos.z;
    dist = sqrtf(dx * dx + dz * dz);
    if (dist < 30.0) {
        player->vel.x *= 0.8;
        player->vel.z *= 0.8;
        player->rot.y = fn_1_5210(player->rot.y, player->rotTarget, 0.2f);
        if (fabs(fn_1_532C(player->rot.y, player->rotTarget)) > 3.0) {
            return 0;
        }
        fn_1_7F88(player, idleMot, 1.0f);
        player->rot.y = player->rotTarget;
        player->vel.x = 0.0f;
        player->vel.y = 0.0f;
        player->vel.z = 0.0f;
        return 1;
    }
    angle = 180.0 * (atan2(dx, dz) / M_PI);
    player->rot.y = fn_1_5210(player->rot.y, angle, 0.3f);
    if (dist < 50.0) {
        speed *= 0.5;
    }
    vx = speed * sin(M_PI * angle / 180.0);
    player->vel.x += 0.3 * (vx - player->vel.x);
    vz = speed * cos(M_PI * angle / 180.0);
    player->vel.z += 0.3 * (vz - player->vel.z);
    player->stepDist += speed;
    if (player->stepDist > 100.0) {
        player->stepDist -= 100.0;
        fn_1_41D0(0x32B, &player->pos);
    }
    fn_1_7F88(player, walkMot, 1.0f);
    return 0;
}

s32 fn_1_CE1C(M770_PLAYER *player, float grav, float vy, s32 wait, s32 turnFirst)
{
    s32 ret;
    HuVecF pos;
    ret = 0;
    switch (player->turnMode) {
        case 0:
            player->turnMode++;
            player->jumpTime = 0;
            player->rotTarget = fn_1_53E0(&player->pos, &player->targetPos);
        case 1:
            if (turnFirst) {
                player->rot.y = fn_1_5210(player->rot.y, player->rotTarget, 0.2f);
                if (fabs(fn_1_532C(player->rot.y, player->rotTarget)) > 3.0) {
                    break;
                }
                player->rot.y = player->rotTarget;
            }
            player->turnMode++;
            player->jumpTime = 7;
            fn_1_7F88(player, 5, 1.0f);
        case 2:
            if (!turnFirst) {
                player->rot.y = fn_1_5210(player->rot.y, player->rotTarget, 0.2f);
            }
            if (--player->jumpTime > 0) {
                break;
            }
            player->turnMode++;
            player->jumpTime = fn_1_573C(&player->pos, &player->targetPos, grav, vy, &player->vel);
            player->jumping = 1;
            fn_1_41D0(0x36C, &player->pos);
        case 3:
            if (!turnFirst) {
                player->rot.y = fn_1_5210(player->rot.y, player->rotTarget, 0.2f);
            }
            player->vel.y -= grav;
            if (player->jumpTime == 7) {
                fn_1_7F88(player, 6, 1.0f);
            }
            if (--player->jumpTime > 0) {
                break;
            }
            player->turnMode++;
            player->jumpTime = 0;
            player->jumping = 0;
            player->pos = player->targetPos;
            player->vel.x = 0.0f;
            player->vel.y = 0.0f;
            player->vel.z = 0.0f;
            fn_1_7F88(player, 6, 1.0f);
            pos = player->pos;
            pos.y += 10.0;
            CharEffectDustCreate(-1, 1.0f, &pos);
        case 4:
            if (++player->jumpTime < wait) {
                break;
            }
            player->turnMode++;
        default:
            ret = 1;
            break;
    }
    return ret;
}

void fn_1_D150(OMOBJ *obj)
{
    M770_OBJWORK *work;
    M770_PLAYER *player;
    work = obj->data;
    player = &work->player;
    if (player->motReq != -1) {
        fn_1_9C54(obj, player->motReq);
        Hu3DMotionSpeedSet(obj->mdlId[0], player->motSpeed);
    }
}

void fn_1_D1B8(OMOBJ *obj)
{
    M770_OBJWORK *work;
    M770_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    fn_1_96F0(player, mdlId);
    fn_1_9F50_inline(obj);
}

float fn_1_D2A0(HuVecF *pos, HuVecF *rot)
{
    float x;
    float z;
    float d;
    float s;
    float c;
    if (pos != NULL) {
        x = pos->x;
        z = pos->z;
        d = lbl_1_bss_3C8 - lbl_1_bss_3CC;
        s = sin(M_PI * d / 180.0);
        c = cos(M_PI * d / 180.0);
        pos->x = x * c - z * s;
        pos->z = x * s + z * c;
    }
    if (rot != NULL) {
        rot->y = fmodf(rot->y + (lbl_1_bss_3CC - lbl_1_bss_3C8), 360);
    }
    return lbl_1_bss_3CC;
}

float fn_1_D450(void)
{
    return lbl_1_bss_3D0;
}

s32 fn_1_D460(HuVecF *pos, s32 n)
{
    float angle;
    s32 slot;
    angle = 180.0 * (atan2(pos->x, pos->z) / M_PI);
    angle -= lbl_1_bss_3CC + lbl_1_bss_3D0 * (float)(n + 1);
    angle = fmodf(angle, 360);
    if (angle < 0.0) {
        angle += 360.0;
    }
    slot = angle / 22.5;
    if (slot < 0) {
        slot = 0;
    }
    if (slot >= 16) {
        slot = 15;
    }
    return lbl_1_bss_380[slot];
}

s32 fn_1_D5C0(void)
{
    s32 count;
    OMOBJ *obj;
    M770_OBJWORK *work;
    M770_ITEM *item;
    s32 i;
    count = 0;
    obj = lbl_1_bss_3C4;
    if (obj != NULL) {
        work = obj->data;
        item = work->items;
        for (i = 0; i < 36; i++, item++) {
            if (item->mode != 0 && item->kind < 2) {
                count++;
            }
        }
    }
    return count;
}

s32 fn_1_D648(void)
{
    s32 count;
    OMOBJ *obj;
    M770_OBJWORK *work;
    M770_ITEM *item;
    s32 i;
    count = 0;
    obj = lbl_1_bss_3C4;
    if (obj != NULL) {
        work = obj->data;
        item = work->items;
        for (i = 0; i < 36; i++, item++) {
            if (item->mode != 0 && item->kind == 1) {
                count++;
            }
        }
    }
    return count;
}

s32 fn_1_D6D0(void)
{
    return lbl_1_bss_3C0;
}
