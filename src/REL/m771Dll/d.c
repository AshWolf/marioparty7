#include "REL/nomath.h"

#include "REL/m771Dll.h"

#include "game/audio.h"

#include "game/hsfex.h"

#include "game/mg/seqman.h"

#include "REL/camlib.h"

#include "game/charman.h"

void fn_1_8104(M771_PLAYER *player, s32 motNo, float speed);

s32 fn_1_428C(s32 seNo, HuVecF *pos);

float fn_1_52CC(float a, float b, float t);

float fn_1_53E8(float a, float b);

s32 fn_1_1004(s32 no);

s32 fn_1_50B4(s32 dataNum);

s32 fn_1_51BC(s32 mdlId, s32 dataNum);

s32 fn_1_1054(s32 no);

s32 fn_1_1060(s32 no);

void fn_1_9158(M771_PLAYER *player, s32 mdlId);

CAMLIB_CAM *fn_1_2570(u32 camBit);

void fn_1_F674(s32 no, float *x, float *y);

void fn_1_B294(void);

void fn_1_AF08(OMOBJ *obj);

void fn_1_A43C(OMOBJ *obj);

s32 fn_1_10FC(void);

s32 fn_1_4760(s32 seNo, HuVecF *pos);





void fn_1_F5A0(s32 no, s32 value);

void fn_1_9698(void);

void fn_1_EB20(HuVecF *center, float radius, s32 num);



extern M771_PLAYERPARAM lbl_1_data_33C;

void fn_1_9124(M771_PLAYER *player);

void fn_1_80E8(M771_PLAYER *player);

void fn_1_92B0(M771_PLAYER *player);

void fn_1_9288(M771_PLAYER *player);

void fn_1_8AE4(M771_COL *col, M771_COL *other);

s32 fn_1_C994(M771_PLAYER *player);

float fn_1_5634(HuVecF *a, HuVecF *b);

float fn_1_549C(HuVecF *a, HuVecF *b);

s32 fn_1_57F8(HuVecF *start, HuVecF *end, float grav, float vy, HuVecF *vel);

void fn_1_83DC(M771_PLAYER *player);

void fn_1_101C(s32 no);

s32 fn_1_DA88(M771_PLAYER *player, float grav, float vy, s32 wait, s32 turnFirst);

void fn_1_BBF0(OMOBJ *obj);

extern OMOBJ *lbl_1_bss_49C[128];

extern OMOBJ *lbl_1_bss_69C;

extern u8 lbl_1_bss_3A8[0xF4];

extern M771_PLAYER *lbl_1_bss_394[5];

extern OMOBJ *lbl_1_bss_390;



typedef struct M771BossAct_s {
    s32 (*func)(M771_PLAYER *player, s32 param);
    s32 param;
} M771_BOSSACT;

static inline s32 fn_1_9DBC_inline(OMOBJ *obj)
{
    M771_PLAYER *player;
    s32 mdlId;
    M771_OBJWORK *work;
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

static inline void fn_1_9E50_inline(OMOBJ *obj)
{
    M771_PLAYER *player;
    s32 mdlId;
    M771_OBJWORK *work;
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

static inline void fn_1_9E40_inline(OMOBJ *obj)
{
    s32 mdlId;
    M771_OBJWORK *work;
    M771_PLAYER *player;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    player->rot.x = fmodf(player->rot.x, 360);
    player->rot.y = fmodf(player->rot.y, 360);
    player->rot.z = fmodf(player->rot.z, 360);
    Hu3DModelPosSetV(mdlId, &player->pos);
    Hu3DModelRotSetV(mdlId, &player->rot);
    work->time++;
}

typedef struct M771ColMapInit_s {
    u32 flags;
    u32 mask;
    u32 id;
    s32 no;
    s32 type;
    void *user;
    void *owner;
    void (*func)(void *user);
    s32 hit;
    s32 mdlNo;
    u32 mdlMask;
    s32 mdlId;
} M771_COLMAPINIT;

static inline float M771Absf(float x)
{
    return fabs(x);
}

static inline void fn_1_B188_inline(s32 type, s32 owner, HuVecF *pos)
{
    OMOBJ *obj;
    M771_OBJWORK *work;
    M771_ITEM *item;
    s32 i;
    s32 kind;
    M771_COL *col;
    obj = lbl_1_bss_390;
    work = obj->data;
    item = work->items;
    kind = type;
    if (kind == 2) {
        kind = 0;
    }
    for (i = 0; i < 52; i++, item++) {
        if (item->kind == kind && item->mode == 0) {
            item->mode++;
            item->kind = type;
            item->owner = owner;
            item->pos = *pos;
            Hu3DModelCameraSet(item->mdlId, fn_1_1054(owner));
            Hu3DModelLayerSet(item->mdlId, 2);
            if (type != 2) {
                col = &item->col;
                col->flags |= 1;
                col->mask = fn_1_1060(owner) | 0x80;
            }
            break;
        }
    }
}

static inline void fn_1_BA94_inline(s32 no, HuVecF *out)
{
    s32 camBit;
    CAMLIB_CAM *cam;
    float vpX;
    float vpW;
    float scale;
    HuVecF pos;
    float x;
    camBit = fn_1_1054(no);
    cam = fn_1_2570(camBit);
    vpX = cam->vpX;
    vpW = cam->vpW;
    scale = vpW / 640.0;
    fn_1_F674(no, &pos.x, &pos.y);
    x = 1.1111111111111112 * pos.x - (vpX + vpW / 2.0f);
    pos.x = 288.0 + 576.0f * scale * (x / vpW);
    pos.y -= 10.0;
    pos.z = 750.0f;
    Hu3D2Dto3D(&pos, camBit, out);
}

M771_MOTDATA lbl_1_data_390[] = {
    {0x950001,0.2f,0x40000001},
    {0x950008,0.2f,0},
    {0x950009,0.2f,0},
    {0x950002,0.2f,0x40000001},
    {0x950003,0.2f,0x40000001},
    {0x950006,0.2f,0x40000002},
    {0x950006,0.2f,0x40000001},
    {0x950007,0.2f,0x40000001},
    {0x950004,0.2f,0},
    {0x950005,0.2f,0},
    {0x95000A,0.2f,0},
    {0x95000B,0.2f,0},
    {-2,0,0},
};

M771_OBJDATA lbl_1_data_42C[] = {
    { 1, 0, 1, 0, 2, 0, 0, -1, NULL, NULL, 0, fn_1_A108 },
    { 1, 0, 3, 0, 2, 0, 0, -1, NULL, NULL, 0, fn_1_B940 },
    { 1, 0, 0, 0, 1, 0x40000001, 2, 0x950012, NULL, NULL, 0, fn_1_A060 },
    { 1, 0, 0, 1, 6, 0x40000001, 0, 0x950013, NULL, NULL, 0, fn_1_A060 },
    { 1, 1, 2, 0, 3, 0, 1, 0x950015, NULL, NULL, 0, fn_1_A1F8 },
    { 1, 1, 2, 1, 3, 0, 1, 0x950016, NULL, NULL, 0, fn_1_A1F8 },
    { 1, 1, 2, 2, 3, 0, 1, 0x950017, NULL, NULL, 0, fn_1_A1F8 },
    { 1, 1, 2, 3, 3, 0, 1, 0x950018, NULL, NULL, 0, fn_1_A1F8 },
    { 1, 1, 2, 4, 3, 0, 1, 0x950019, NULL, NULL, 0, fn_1_A1F8 },
    { 1, 0, 4, 0, 3, 0, 1, 0x950000, lbl_1_data_390, NULL, 0, fn_1_C4AC },
    { -1, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, 0, NULL },
};

void fn_1_96E4(OMOBJMAN *objman)
{
    s32 *work;
    s32 i;
    OMOBJ **list;
    OMOBJ *obj;
    M771_OBJDATA *data;
    for (list = lbl_1_bss_49C, i = 0; i < 128; i++, list++) {
        *list = NULL;
    }
    obj = omAddObjEx(objman, 12, 0, 0, -1, fn_1_97D0);
    lbl_1_bss_69C = obj;
    obj->stat |= 0x100;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(s32), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(s32));
    for (data = lbl_1_data_42C; data->num != -1; data++) {
        fn_1_9810(objman, data);
    }
}

void fn_1_97CC(void) { }

void fn_1_97D0(OMOBJ *obj)
{
    s32 *work = obj->data;
    *work = 0;
    obj->objFunc = fn_1_97FC;
}

void fn_1_97FC(OMOBJ *obj)
{
    s32 *work = obj->data;
}

void fn_1_9810(OMOBJMAN *objman, M771_OBJDATA *data)
{
    s32 motId;
    s32 i;
    M771_MOTDATA *mot;
    M771_PLAYER *player;
    s32 mdlId;
    M771_OBJWORK *work;
    OMOBJ *obj;
    s32 j;
    for (i = 0; i < data->num; i++) {
        obj = omAddObjEx(objman, 12, 1, 12, 0, data->func);
        fn_1_9A68(obj);
        work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M771_OBJWORK), HU_MEMNUM_OVL);
        obj->data = work;
        memset(work, 0, sizeof(M771_OBJWORK));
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
                mdlId = fn_1_50B4(data->dataNum);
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
                    obj->mtnId[j] = fn_1_51BC(mdlId, motId);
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

void fn_1_9A68(OMOBJ *obj)
{
    s32 i;
    OMOBJ **list;
    for (list = lbl_1_bss_49C, i = 0; i < 128; i++, list++) {
        if (*list == NULL) {
            *list = obj;
            break;
        }
    }
}

OMOBJ *fn_1_9ABC(s32 kind, s32 no)
{
    s32 i;
    OMOBJ *obj;
    OMOBJ **list;
    M771_OBJWORK *work;
    for (list = lbl_1_bss_49C, i = 0; i < 128; i++, list++) {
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

void fn_1_9B44(OMOBJ *obj, s32 motNo)
{
    M771_PLAYER *player;
    M771_MOTDATA *mot;
    u32 attr;
    M771_OBJWORK *work;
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
            if (player->motNo < 0 || 0.0 == mot->shift || fn_1_1004(11)) {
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

s32 fn_1_9CAC(OMOBJ *obj)
{
    M771_PLAYER *player;
    s32 mdlId;
    M771_OBJWORK *work;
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

void fn_1_9D40(OMOBJ *obj)
{
    M771_PLAYER *player;
    s32 mdlId;
    M771_OBJWORK *work;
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

void fn_1_9E40(OMOBJ *obj)
{
    s32 mdlId;
    M771_OBJWORK *work;
    M771_PLAYER *player;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    player->rot.x = fmodf(player->rot.x, 360);
    player->rot.y = fmodf(player->rot.y, 360);
    player->rot.z = fmodf(player->rot.z, 360);
    Hu3DModelPosSetV(mdlId, &player->pos);
    Hu3DModelRotSetV(mdlId, &player->rot);
    work->time++;
}

void fn_1_9FB0(s32 mdlId, char *name, HuVecF *pos, HuVecF *rot)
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

void fn_1_A05C(OMOBJ *obj) { }

void fn_1_A060(OMOBJ *obj)
{
    M771_OBJWORK *work;
    M771_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    obj->objFunc = fn_1_A094;
}

void fn_1_A094(OMOBJ *obj)
{
    M771_OBJWORK *work;
    M771_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    switch (work->mode) {
        case 0:
            work->mode++;
        case 1:
            work->mode++;
        case 2:
            work->mode++;
            break;
    }
}

void fn_1_A108(OMOBJ *obj)
{
    static const M771_COLMAPINIT colInit = { 1, 0x40, 3, 0, 12, NULL, NULL, NULL, 0, 0, 0xFFFFFFFF, 0 };
    M771_COLINIT *col;
    col = (M771_COLINIT *)lbl_1_bss_3A8;
    memset(col, 0, sizeof(M771_COLINIT));
    *(M771_COLMAPINIT *)col = colInit;
    col->col.user = obj;
    col->col.u.map.mdlId = fn_1_50B4(0x950014);
    Hu3DModelAttrSet(col->col.u.map.mdlId, 1);
    fn_1_11458(&(col++)->col);
    obj->objFunc = fn_1_A1F4;
}

void fn_1_A1F4(OMOBJ *obj) { }

static const HuVecF lbl_1_rodata_2B0[5] = { { -300.0f, 200.0f, -300.0f }, { 300.0f, 200.0f, -300.0f }, { -300.0f, 200.0f, 300.0f }, { 300.0f, 200.0f, 300.0f }, { -300.0f, 200.0f, 300.0f } };
static const HuVecF lbl_1_rodata_2EC[5] = { { -500.0f, -275.0f, -1050.0f }, { -300.0f, -275.0f, -1050.0f }, { -100.0f, -275.0f, -1050.0f }, { 100.0f, -275.0f, -1050.0f }, { 300.0f, -275.0f, -1050.0f } };
static const float lbl_1_rodata_328[5] = { 45.0f, 315.0f, 135.0f, 225.0f, 135.0f };
static const s32 lbl_1_rodata_33C[5] = { 0x95001A, 0x95001B, 0x95001C, 0x95001D, 0x95001E };

void fn_1_A1F8(OMOBJ *obj)
{
    M771_COL *col;
    M771_OBJWORK *work;
    M771_PLAYER *player;
    M771_COLPARAM *param;
    s32 hookMdlId;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    player->unk1C4 = 1;
    Hu3DModelAttrSet(mdlId, 1);
    player->no = work->no;
    lbl_1_bss_394[work->no] = player;
    player->pos = lbl_1_rodata_2B0[work->no];
    work->basePos = player->pos;
    player->rot.y = lbl_1_rodata_328[work->no];
    work->unk330 = 0;
    hookMdlId = fn_1_50B4(lbl_1_rodata_33C[work->no]);
    work->unk334 = hookMdlId;
    Hu3DModelLayerSet(hookMdlId, 3);
    Hu3DModelAttrSet(hookMdlId, 0x40000002);
    Hu3DModelAttrSet(hookMdlId, 1);
    col = &player->col;
    col->flags = 0;
    col->mask = fn_1_1060(player->no) | 0x100 | 0x10 | 0x40 | 0x80;
    col->id = 1;
    col->no = work->no;
    col->type = 0;
    col->user = obj;
    col->func = (void (*)(void *))fn_1_AF08;
    col->u.actor.hook = (M771_COLHOOK)fn_1_AEBC;
    col->u.actor.pos = &player->pos;
    col->u.actor.vel = &player->vel;
    col->u.actor.oldPos = *col->u.actor.pos;
    col->u.actor.radius = 75.0f;
    col->u.actor.weight = 0.0f;
    col->u.actor.unk5C = player->no;
    col->u.actor.colOn = 1;
    col->u.actor.unk64 = 1;
    param = &col->u.actor.param;
    param->unk0 = col->u.actor.height;
    param->unk4 = col->u.actor.radius;
    param->unk10 = 1;
    param->unk14 = work->no;
    param->unk18 = -1;
    param->unk8 = 0.2f;
    param->unk2C = 0x1000005;
    fn_1_113E0(col);
    obj->objFunc = fn_1_A43C;
}

void fn_1_A43C(OMOBJ *obj)
{
    float vx;
    float vz;
    float a;
    float b;
    float mag;
    float spd;
    float spdMax;
    float spinAdd;
    HuVecF p;
    M771_OBJWORK *work;
    M771_PLAYER *player;
    s32 mdlId;
    s32 hookMdlId;
    s32 landed;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    hookMdlId = work->unk334;
    landed = 0;
    spdMax = 6.6666665f;
    spinAdd = 0.0f;
    player->spin = work->hit;
    work->hit = 0;
    switch (work->mode) {
        case 0:
            if (player->no >= 4) {
                work->mode = 2;
                player->pos.y -= 200.0;
                player->col.flags |= 1;
                Hu3DModelAttrReset(mdlId, 1);
                break;
            }
            work->mode++;
            player->pos.y += 1000.0;
        case 1:
            if (!fn_1_1004(7)) {
                break;
            }
            work->mode++;
            player->vel.y = -16.666666f;
            Hu3DModelAttrReset(mdlId, 1);
        case 2:
            work->mode++;
            player->col.flags |= 1;
        case 3:
            if (work->unk330) {
                player->vel.x *= 0.97;
                player->vel.z *= 0.97;
                if (Hu3DMotionEndCheck(hookMdlId) || fn_1_1004(10)) {
                    work->mode++;
                    player->col.flags = 0;
                    player->col.u.actor.colOn = 0;
                    player->col.u.actor.param.unk2C = 0;
                    player->col.u.actor.oldPos = player->pos;
                    Hu3DModelAttrSet(hookMdlId, 1);
                }
            }
            else if (fn_1_1004(10)) {
                work->mode++;
                player->vel.x = player->vel.y = player->vel.z = 0.0f;
                if (player->no < 4) {
                    player->pos = lbl_1_rodata_2EC[work->no];
                    player->pos.y += player->col.u.actor.radius;
                    player->rot.x = player->rot.y = 0.0f;
                    player->rot.z = 90.0f;
                }
                player->col.flags = 0;
                player->col.u.actor.colOn = 0;
                player->col.u.actor.param.unk2C = 0;
                player->col.u.actor.oldPos = player->pos;
                break;
            }
            mag = player->stickMag;
            vx = player->vel.x;
            vz = player->vel.z;
            spd = sqrtf(vx * vx + vz * vz) / spdMax;
            if (spd < mag) {
                spd = mag;
            }
            if (spd >= 0.05) {
                if (mag >= 0.05) {
                    b = 0.02 * spd;
                    a = fn_1_52CC(player->rot.y, player->stickAngle, b);
                    spinAdd = M771Absf(fn_1_53E8(a, player->rot.y)) / 3.0;
                    player->rot.y = a;
                }
                b = player->rot.y;
                a = mag * spdMax;
                vx = a * sin(M_PI * b / 180.0);
                vz = a * cos(M_PI * b / 180.0);
                player->vel.x += 0.05 * (vx - player->vel.x);
                player->vel.z += 0.05 * (vz - player->vel.z);
            }
            else {
                player->vel.x *= 0.98;
                player->vel.z *= 0.98;
            }
            if (player->col.u.actor.ground == NULL) {
                player->vel.y -= 1.0896277777777779;
            }
            else if (player->col.u.actor.oldGround != NULL) {
                player->vel.y = -8.717022f;
                landed = 1;
            }
            else {
                if (!work->unk330 && !player->unk1C4 && player->pos.y < -50.0) {
                    work->unk330 = 1;
                    player->vel.y = -1.0896277f;
                    landed = 1;
                    p = player->pos;
                    p.y += 45.0;
                    fn_1_EB20(&p, 75.0f, 15);
                    Hu3DModelAttrSet(mdlId, 1);
                    Hu3DModelAttrReset(hookMdlId, 1);
                    Hu3DModelAttrReset(hookMdlId, 0x40000002);
                    fn_1_428C(0x73E, &player->pos);
                }
                if (!landed && player->vel.y < 0.0) {
                    player->vel.y = -0.3 * player->vel.y;
                    if (player->vel.y < 1.6666666666666667) {
                        player->vel.y = 0.0f;
                        landed = 1;
                    }
                    if (player->no == 0) {
                        HuAudFXPlay(0x740);
                        if (!work->seNo) {
                            fn_1_9698();
                            work->seNo = 1;
                        }
                    }
                }
            }
            vx = player->vel.x;
            vz = player->vel.z;
            b = sqrtf(vx * vx + vz * vz) / 120.0;
            player->unk1EC = 57.29578f * b;
            player->unk1EC += spinAdd;
            player->rot.x += player->unk1EC;
            work->unk338 += M771Absf(player->unk1EC);
            a = 90.0f;
            if (work->unk338 >= a) {
                if ((work->unk338 -= a) >= a) {
                    work->unk338 = a;
                }
                fn_1_428C(0x73F, &player->pos);
            }
            if (player->unk1C4 == 0) {
                player->stickMag *= 0.95;
            }
            if (player->no < 4 && landed) {
                fn_1_101C(8);
            }
            PSVECAdd(&player->pos, &player->vel, &player->pos);
            if (player->pos.y <= -300.0 + player->col.u.actor.radius) {
                player->pos.y = -300.0 + player->col.u.actor.radius;
            }
            break;
    }
}

s32 fn_1_AEBC(M771_COL *col, M771_COL *other)
{
    M771_OBJWORK *work;
    OMOBJ *obj;
    M771_PLAYER *player;
    obj = col->user;
    work = obj->data;
    player = &work->player;
    if (other->id == 1) {
        player->spin = work->hit = 1;
    }
    return 1;
}

void fn_1_AF08(OMOBJ *obj)
{
    float y;
    M771_OBJWORK *work;
    M771_PLAYER *player;
    s32 mdlId;
    s32 hookMdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    hookMdlId = work->unk334;
    player->rot.x = fmodf(player->rot.x, 360);
    player->rot.y = fmodf(player->rot.y, 360);
    player->rot.z = fmodf(player->rot.z, 360);
    y = player->pos.y - player->col.u.actor.radius;
    if (y < -50.0) {
        player->unk1C4 = 0;
    }
    if (M771Absf(fn_1_53E8(player->rot.z, 0.0f)) < 45.0) {
        y += 60.0;
    }
    else {
        y += 85.0;
    }
    Hu3DModelPosSet(mdlId, player->pos.x, y, player->pos.z);
    Hu3DModelRotSetV(mdlId, &player->rot);
    Hu3DModelPosSet(hookMdlId, player->pos.x, y, player->pos.z);
    Hu3DModelRotSet(hookMdlId, 0.0f, player->rot.y, 0.0f);
    work->time++;
}

void fn_1_B188(s32 type, s32 owner, HuVecF *pos)
{
    OMOBJ *obj;
    M771_OBJWORK *work;
    M771_ITEM *item;
    s32 i;
    s32 kind;
    M771_COL *col;
    obj = lbl_1_bss_390;
    work = obj->data;
    item = work->items;
    kind = type;
    if (kind == 2) {
        kind = 0;
    }
    for (i = 0; i < 52; i++, item++) {
        if (item->kind == kind && item->mode == 0) {
            item->mode++;
            item->kind = type;
            item->owner = owner;
            item->pos = *pos;
            Hu3DModelCameraSet(item->mdlId, fn_1_1054(owner));
            Hu3DModelLayerSet(item->mdlId, 2);
            if (type != 2) {
                col = &item->col;
                col->flags |= 1;
                col->mask = fn_1_1060(owner) | 0x80;
            }
            break;
        }
    }
}

void fn_1_B294(void)
{
    HuVecF pos;
    float angle;
    float radius;
    s32 i;
    s32 num;
    s32 type;
    s32 owner;
    owner = 0;
    type = 0;
    num = 15;
    pos.y = 1000.0f;
    radius = 260.0f;
    for (i = 0; i < num; i++) {
        angle = (360.0 / (float)num) * (0.5 + (float)i);
        pos.x = radius * sin(M_PI * angle / 180.0);
        pos.z = radius * cos(M_PI * angle / 180.0);
        fn_1_B188_inline(type, owner, &pos);
    }
    owner = 0;
    type = 0;
    num = 20;
    radius = 480.0f;
    for (i = 0; i < num; i++) {
        if (num / 8 == i % (num / 4)) {
            continue;
        }
        angle = (360.0 / (float)num) * (0.5 + (float)i);
        pos.x = radius * sin(M_PI * angle / 180.0);
        pos.z = radius * cos(M_PI * angle / 180.0);
        fn_1_B188_inline(type, owner, &pos);
    }
    type = 1;
    pos.x = 0.0f;
    pos.z = 0.0f;
    fn_1_B188_inline(type, owner, &pos);
    owner = 4;
    type = 0;
    pos.x = 0.0f;
    pos.y = 100.0f;
    pos.z = 0.0f;
    fn_1_B188_inline(type, owner, &pos);
}

void fn_1_B940(OMOBJ *obj)
{
    static const M771_COLINIT colInit = { { 2, 0x80, 4, 0, 0, NULL, NULL, NULL, 0, { { NULL, NULL, NULL, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 50.0f, 0.0f, 0.0f, 1.0f } } } };
    M771_COL *col;
    M771_OBJWORK *work;
    M771_ITEM *item;
    s32 size;
    s32 i;
    s32 mdlId;
    work = obj->data;
    lbl_1_bss_390 = obj;
    size = 52 * sizeof(M771_ITEM);
    item = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    work->items = item;
    memset(item, 0, size);
    for (i = 0; i < 52; i++, item++) {
        if (i < 50) {
            item->kind = 0;
            mdlId = fn_1_50B4(0x95000D);
        } else {
            item->kind = 1;
            mdlId = fn_1_50B4(0x95000E);
        }
        item->mdlId = mdlId;
        Hu3DModelLayerSet(mdlId, 2);
        Hu3DModelAttrSet(mdlId, 1);
        col = &item->col;
        *(M771_COLINIT *)col = colInit;
        col->no += i;
        col->user = obj;
        col->owner = obj;
        col->u.actor.hook = (M771_COLHOOK)fn_1_C444;
        col->u.actor.pos = &item->pos;
        fn_1_113E0(col);
    }
    fn_1_B294();
    obj->objFunc = fn_1_BBF0;
}

void fn_1_BA94(s32 no, HuVecF *out)
{
    s32 camBit;
    CAMLIB_CAM *cam;
    float vpX;
    float vpW;
    float scale;
    HuVecF pos;
    float x;
    camBit = fn_1_1054(no);
    cam = fn_1_2570(camBit);
    vpX = cam->vpX;
    vpW = cam->vpW;
    scale = vpW / 640.0;
    fn_1_F674(no, &pos.x, &pos.y);
    x = 1.1111111111111112 * pos.x - (vpX + vpW / 2.0f);
    pos.x = 288.0 + 576.0f * scale * (x / vpW);
    pos.y -= 10.0;
    pos.z = 750.0f;
    Hu3D2Dto3D(&pos, camBit, out);
}

s32 lbl_1_data_610[4] = { 0x73A, 0x73B, 0x73C, 0x73D };
HuVecF lbl_1_data_620 = { 725.0f, 0.0f, -800.0f };

void fn_1_BBF0(OMOBJ *obj)
{
    M771_OBJWORK *work;
    M771_ITEM *item;
    HuVecF *vec;
    s32 i;
    s32 done;
    float floorY;
    float scale;
    HuVecF pos;
    work = obj->data;
    item = work->items;
    floorY = 100.0f;
    if (fn_1_1004(10)) {
        for (i = 0; i < 52; i++, item++) {
            item->col.flags &= ~1;
            Hu3DModelAttrSet(item->mdlId, 1);
        }
        return;
    }
    for (i = 0; i < 52; i++, item++) {
        done = 0;
        switch (item->mode) {
            case 1:
                vec = &item->rot;
                vec->x = vec->y = vec->z = 0.0f;
                vec = &item->vel;
                vec->x = vec->y = vec->z = 0.0f;
                item->scale = 1.0f;
                if (item->kind == 2) {
                    item->mode = 30;
                    item->rot.y = 180.0f;
                    item->disp = 1;
                    Hu3DModelAttrReset(item->mdlId, 1);
                    break;
                }
                if (item->owner >= 4) {
                    item->mode = 10;
                    item->disp = 1;
                    item->col.u.actor.radius += 40.0;
                    Hu3DModelAttrReset(item->mdlId, 1);
                    break;
                }
                item->mode++;
            case 2:
                if (!fn_1_1004(5)) {
                    break;
                }
                item->mode++;
                item->vel.y = -16.666666f;
                item->disp = 1;
                Hu3DModelAttrReset(item->mdlId, 1);
            case 3:
                item->vel.y -= 1.0896277777777779;
                if (item->pos.y > floorY) {
                    break;
                }
                item->pos.y = floorY;
                if (item->vel.y > 0.0) {
                    break;
                }
                item->vel.y = -0.3 * item->vel.y;
                if (item->vel.y > 1.6666666666666667) {
                    break;
                }
                item->mode = 10;
                item->vel.y = 0.0f;
                fn_1_101C(6);
            case 10:
                if (item->hit == 0) {
                    break;
                }
                fn_1_428C(0x739, &item->pos);
                if (item->owner >= 4) {
                    item->mode = 40;
                    break;
                }
                item->mode = 20;
                break;
            case 20:
                item->scale += 0.1;
                item->pos.y += 30.0;
                if (item->scale < 1.5) {
                    break;
                }
                item->mode++;
            case 21:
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
                if (--item->timer2 > 0) {
                    break;
                }
                item->scale -= 0.05;
                item->timer2 = 8;
                fn_1_B188_inline(2, item->owner, &item->pos);
                if (--item->timer > 0) {
                    break;
                }
                done = 1;
                break;
            case 30:
                item->mode++;
                item->t = 0.0f;
                item->startPos = item->pos;
                Hu3DModelLayerSet(item->mdlId, 7);
            case 31:
                item->rot.y += 10.0;
                item->t += 0.035;
                fn_1_BA94_inline(item->owner, &item->endPos);
                fn_1_57A0(&item->startPos, &item->endPos, item->t, &item->pos);
                if (item->t < 1.0) {
                    break;
                }
                fn_1_F5A0(item->owner, 1);
                HuAudFXPlay(lbl_1_data_610[item->owner]);
                done = 1;
                break;
            case 40:
                item->mode++;
                item->timer = fn_1_57F8(&item->pos, &lbl_1_data_620, 0.27240694f, 3000.0f, &item->vel);
            case 41:
                item->vel.y -= 0.27240694444444447;
                if (item->timer < 25) {
                    fn_1_101C(3);
                }
                if (--item->timer > 0) {
                    break;
                }
                fn_1_101C(4);
                done = 1;
                break;
        }
        if (done) {
            item->mode = 0;
            item->disp = 0;
            Hu3DModelAttrSet(item->mdlId, 1);
            if (item->kind == 2) {
                item->kind = 0;
            }
            if (item->owner >= 4) {
                item->col.u.actor.radius -= 40.0;
            }
        }
        if (item->mode != 0) {
            PSVECAdd(&item->pos, &item->vel, &item->pos);
        }
        if (item->disp) {
            pos = item->pos;
            if (item->kind != 0) {
                pos.y -= 30.0;
            }
            Hu3DModelPosSetV(item->mdlId, &pos);
            Hu3DModelRotSetV(item->mdlId, &item->rot);
            scale = item->scale;
            Hu3DModelScaleSet(item->mdlId, scale, scale, scale);
        }
    }
}

s32 fn_1_C444(M771_COL *col, M771_COL *other)
{
    OMOBJ *obj;
    M771_OBJWORK *work;
    M771_ITEM *item;
    if (other->type == 0) {
        obj = col->user;
        work = obj->data;
        item = work->items;
        item += col->no;
        item->hit = 1;
        item->owner = other->u.actor.unk5C;
        col->flags &= ~1;
    }
    return 1;
}

HuVecF lbl_1_data_6D4 = { 820.0f, -133.0f, -850.0f };

void fn_1_C4AC(OMOBJ *obj)
{
    M771_OBJWORK *work;
    M771_PLAYER *player;
    M771_PLAYERPARAM *param;
    s32 mdlId;
    M771_COL *col;
    work = obj->data;
    player = &work->player;
    param = &player->param;
    mdlId = obj->mdlId[0];
    work->mdlId = mdlId;
    work->basePos = lbl_1_data_6D4;
    player->rot.y = 135.0f;
    player->no = 4;
    player->hookMdlId = fn_1_50B4(0x95000C);
    Hu3DModelHookSet(mdlId, "c005m1-itemhook-r", player->hookMdlId);
    Hu3DModelLayerSet(player->hookMdlId, 3);
    Hu3DModelAttrSet(player->hookMdlId, 0x40000002);
    Hu3DModelAttrSet(player->hookMdlId, 1);
    player->param = lbl_1_data_33C;
    col = &player->col;
    col->flags = 0;
    col->mask = 0x24F;
    col->id = 5;
    col->no = 0;
    col->type = 0;
    col->user = obj;
    col->func = (void (*)(void *))fn_1_C878;
    col->u.actor.hook = fn_1_8AE4;
    col->u.actor.pos = &player->pos;
    col->u.actor.vel = &player->vel;
    col->u.actor.radius = param->radius;
    col->u.actor.unk4C = 0.0f;
    col->u.actor.height = player->param.height;
    col->u.actor.weight = 0.0f;
    col->u.actor.unk5C = player->no;
    fn_1_113E0(col);
    player->unk1C4 = 1;
    work->basePos.y += player->col.u.actor.radius;
    fn_1_9288(player);
    fn_1_9B44(obj, 5);
    obj->objFunc = fn_1_C68C;
}

void fn_1_C68C(OMOBJ *obj)
{
    M771_OBJWORK *work;
    M771_PLAYER *player;
    work = obj->data;
    player = &work->player;
    fn_1_9124(player);
    fn_1_80E8(player);
    switch (work->mode) {
        case 0:
            work->mode++;
            player->mode = 0;
        case 1:
            if (fn_1_C994(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 2:
            if (fn_1_CCA8(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 3:
            if (fn_1_CE1C(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
    }
    fn_1_DDC4(obj);
    PSVECAdd(&player->pos, &player->vel, &player->pos);
    fn_1_92B0(player);
    fn_1_9E50_inline(obj);
}

void fn_1_C878(OMOBJ *obj)
{
    M771_OBJWORK *work;
    M771_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    fn_1_9E50_inline(obj);
    fn_1_9158(player, mdlId);
}

s32 fn_1_C994(M771_PLAYER *player)
{
    M771_OBJWORK *work;
    float dist;
    s32 ret;
    work = (M771_OBJWORK *)player;
    ret = 0;
    switch (player->mode) {
        case 0:
            player->mode++;
            player->time = 0;
        case 1:
            if (!fn_1_1004(1)) {
                break;
            }
            player->mode++;
            player->time = 0;
        case 2:
            player->stickAngle = player->rot.y;
            player->stickMag = 1.0f;
            fn_1_83DC(player);
            dist = fn_1_5634(&player->pos, &work->basePos);
            if (dist > 750.0) {
                break;
            }
            player->mode++;
            player->time = 0;
            player->turnMode = 0;
            player->targetPos = work->basePos;
        case 3:
            player->stickAngle = player->rot.y;
            player->stickMag = 1.0f;
            if (!fn_1_DA88(player, 2.1792555f, 1000.0f, 6, 1)) {
                break;
            }
            player->mode++;
            player->time = 0;
            player->turnMode = 0;
            player->rotTarget = 0.0f;
        case 4:
            if (!fn_1_D480(player, 0.3f)) {
                break;
            }
            player->mode++;
            player->time = 0;
        case 5:
            if (!fn_1_1004(3)) {
                break;
            }
            player->mode++;
            player->time = 0;
            fn_1_8104(player, 10, 1.0f);
            player->motWait = 1;
        case 6:
            player->time++;
            if (!fn_1_1004(4)) {
                break;
            }
            Hu3DModelAttrReset(player->hookMdlId, 1);
            Hu3DModelAttrReset(player->hookMdlId, 0x40000002);
            Hu3DMotionTimeSet(work->mdlId, player->time);
            player->mode++;
            player->time = 0;
        case 7:
            if (player->motWait) {
                break;
            }
            player->mode++;
            player->time = 0;
            fn_1_8104(player, 0, 1.0f);
            fn_1_101C(2);
            fn_1_101C(0);
            Hu3DModelAttrSet(player->hookMdlId, 1);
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

M771_BOSSACT lbl_1_data_718[4] = { { fn_1_CFA0, 0 }, { fn_1_D2B4, 0 }, { fn_1_CFA0, 0 }, { fn_1_D2B4, 1 } };

s32 fn_1_CCA8(M771_PLAYER *player)
{
    M771_OBJWORK *work;
    s32 next;
    s32 ret;
    s32 num;
    work = (M771_OBJWORK *)player;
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
            if (lbl_1_data_718[next].func(player, lbl_1_data_718[next].param)) {
                player->mode--;
            }
        case 3:
            if (MgSeqModeGet() == 5 || player->motNo == 8) {
                break;
            }
            player->vel.x = 0.0f;
            player->vel.y = 0.0f;
            player->vel.z = 0.0f;
            fn_1_8104(player, 0, 1.0f);
        default:
            ret = 1;
            break;
    }
    return ret;
}

HuVecF lbl_1_data_738 = { 0.0f, 0.0f, -150.0f };

s32 fn_1_CE1C(M771_PLAYER *player)
{
    M771_OBJWORK *work;
    s32 ret;
    work = (M771_OBJWORK *)player;
    ret = 0;
    switch (player->mode) {
        case 0:
            player->mode++;
        case 1:
            if (!fn_1_1004(10)) {
                break;
            }
            player->pos = lbl_1_data_738;
            player->pos.y += player->col.u.actor.radius;
            player->rot.y = 0.0f;
            fn_1_E010(player->no);
            Hu3DModelAttrReset(work->mdlId, 1);
            fn_1_8104(player, 0, 1.0f);
            player->mode++;
        case 2:
            if (MgSeqModeGet() != 8 || !fn_1_10FC()) {
                break;
            }
            fn_1_8104(player, 11, 1.0f);
            player->mode++;
            player->time = 0;
        case 3:
            if (++player->time < 78) {
                break;
            }
            player->mode++;
            player->time = 0;
            fn_1_4760(0x32D, &player->pos);
        default:
            ret = 1;
            break;
    }
    return ret;
}

HuVecF lbl_1_data_744 = { 820.0f, -133.0f, -850.0f };

s32 fn_1_CFA0(M771_PLAYER *player, s32 param)
{
    s32 ret;
    ret = 0;
    switch (player->subMode) {
        case 0:
            player->subMode++;
            player->subTime = 0;
            player->turnMode = 0;
            player->rotTarget = 0.0f;
            player->targetPos = lbl_1_data_744;
            player->turnSpeed = (((s32)frand() & 1) == 0) ? -1.5 : 1.5;
            player->orbitAngle += 20.0 * player->turnSpeed;
        case 1:
            player->orbitAngle = fmodf(player->orbitAngle + player->turnSpeed, 360);
            player->targetPos.x = lbl_1_data_744.x + 100.0 * (0.75 * sin(M_PI * player->orbitAngle / 180.0));
            player->targetPos.y = lbl_1_data_744.y;
            player->targetPos.z = lbl_1_data_744.z + 100.0 * (0.75 * cos(M_PI * player->orbitAngle / 180.0));
            fn_1_D5EC(player, 2.0f);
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
            fn_1_8104(player, 0, 1.0f);
        case 2:
            fn_1_D480(player, 0.2f);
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

s32 fn_1_D2B4(M771_PLAYER *player, s32 param)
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
            if (!fn_1_D480(player, 0.2f)) {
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
                player->motNo = 8;
                motNo = (param == 0) ? 1 : 2;
                fn_1_8104(player, motNo, 1.0f);
                fn_1_428C(0x32D, &player->pos);
                break;
            }
            player->subMode++;
            player->subTime = 0;
            fn_1_8104(player, 0, 1.0f);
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

s32 fn_1_D480(M771_PLAYER *player, float speed)
{
    s32 ret;
    ret = 0;
    switch (player->turnMode) {
        case 0:
            player->turnMode++;
            if (fabs(fn_1_53E8(player->rot.y, player->rotTarget)) > 30.0) {
                fn_1_8104(player, 3, 1.0f);
            }
        case 1:
            player->rot.y = fn_1_52CC(player->rot.y, player->rotTarget, speed);
            if (fabs(fn_1_53E8(player->rot.y, player->rotTarget)) > 3.0) {
                break;
            }
            player->rot.y = player->rotTarget;
            fn_1_8104(player, 0, 1.0f);
        default:
            ret = 1;
            break;
    }
    return ret;
}

s32 fn_1_D5EC(M771_PLAYER *player, float speed)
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
        player->rot.y = fn_1_52CC(player->rot.y, player->rotTarget, 0.2f);
        if (fabs(fn_1_53E8(player->rot.y, player->rotTarget)) > 3.0) {
            return 0;
        }
        fn_1_8104(player, idleMot, 1.0f);
        player->rot.y = player->rotTarget;
        player->vel.x = 0.0f;
        player->vel.y = 0.0f;
        player->vel.z = 0.0f;
        return 1;
    }
    angle = 180.0 * (atan2(dx, dz) / M_PI);
    player->rot.y = fn_1_52CC(player->rot.y, angle, 0.3f);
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
        fn_1_428C(0x32B, &player->pos);
    }
    fn_1_8104(player, walkMot, 1.0f);
    return 0;
}

s32 fn_1_DA88(M771_PLAYER *player, float grav, float vy, s32 wait, s32 turnFirst)
{
    s32 ret;
    HuVecF pos;
    ret = 0;
    switch (player->turnMode) {
        case 0:
            player->turnMode++;
            player->jumpTime = 0;
            player->rotTarget = fn_1_549C(&player->pos, &player->targetPos);
        case 1:
            if (turnFirst) {
                player->rot.y = fn_1_52CC(player->rot.y, player->rotTarget, 0.2f);
                if (fabs(fn_1_53E8(player->rot.y, player->rotTarget)) > 3.0) {
                    break;
                }
                player->rot.y = player->rotTarget;
            }
            player->turnMode++;
            player->jumpTime = 7;
            fn_1_8104(player, 8, 1.0f);
        case 2:
            if (!turnFirst) {
                player->rot.y = fn_1_52CC(player->rot.y, player->rotTarget, 0.2f);
            }
            if (--player->jumpTime > 0) {
                break;
            }
            player->turnMode++;
            player->jumpTime = fn_1_57F8(&player->pos, &player->targetPos, grav, vy, &player->vel);
            player->unk1D4 = 1;
            fn_1_E010(player->no);
            fn_1_428C(0x36C, &player->pos);
        case 3:
            if (!turnFirst) {
                player->rot.y = fn_1_52CC(player->rot.y, player->rotTarget, 0.2f);
            }
            player->vel.y -= grav;
            if (player->jumpTime == 7) {
                fn_1_8104(player, 9, 1.0f);
            }
            if (--player->jumpTime > 0) {
                break;
            }
            player->turnMode++;
            player->jumpTime = 0;
            player->unk1D4 = 0;
            player->pos = player->targetPos;
            player->vel.x = 0.0f;
            player->vel.y = 0.0f;
            player->vel.z = 0.0f;
            fn_1_8104(player, 9, 1.0f);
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

void fn_1_DDC4(OMOBJ *obj)
{
    M771_OBJWORK *work;
    M771_PLAYER *player;
    work = obj->data;
    player = &work->player;
    if (player->motReq != -1) {
        fn_1_9B44(obj, player->motReq);
        Hu3DMotionSpeedSet(obj->mdlId[0], player->motSpeed);
    }
}

void fn_1_DE2C(OMOBJ *obj)
{
    M771_OBJWORK *work;
    M771_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    fn_1_9E40_inline(obj);
}

s32 fn_1_DFA0(void)
{
    s32 i;
    M771_PLAYER *player;
    s32 count;
    count = 0;
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_394[i];
        if (player != NULL && player->unk1C4) {
            count++;
        }
    }
    return count;
}

void fn_1_E010(s32 no)
{
    M771_PLAYER *player;
    player = lbl_1_bss_394[no];
    if (player != NULL) {
        player->unk1C4 = 0;
    }
}

void fn_1_E04C(s32 no, float angle, float mag)
{
    M771_PLAYER *player;
    player = lbl_1_bss_394[no];
    if (player != NULL) {
        player->stickAngle = angle;
        player->stickMag = mag;
    }
}

s32 fn_1_E088(s32 no, HuVecF *pos, HuVecF *rot)
{
    M771_PLAYER *player;
    s32 ret;
    player = lbl_1_bss_394[no];
    ret = 0;
    if (player != NULL) {
        if (pos != NULL) {
            *pos = player->pos;
            pos->y += 120.0 + -player->col.u.actor.radius;
        }
        if (rot != NULL) {
            *rot = player->rot;
        }
        ret = player->unk1C4;
    }
    return ret;
}

float fn_1_E140(s32 no)
{
    M771_PLAYER *player;
    float ret;
    player = lbl_1_bss_394[no];
    ret = 0.0f;
    if (player != NULL) {
        ret = player->unk1EC;
    }
    return ret;
}

s32 fn_1_E198(s32 no)
{
    M771_PLAYER *player;
    s32 ret;
    player = lbl_1_bss_394[no];
    ret = 0;
    if (player != NULL) {
        ret = player->spin;
    }
    return ret;
}

s32 fn_1_E1E0(void)
{
    M771_ITEM *item;
    s32 count;
    OMOBJ *obj;
    s32 i;
    M771_OBJWORK *work;
    count = 0;
    obj = lbl_1_bss_390;
    if (obj != NULL) {
        work = obj->data;
        item = work->items;
        for (i = 0; i < 52; i++, item++) {
            if (item->mode) {
                count++;
            }
        }
    }
    return count;
}

float fn_1_E25C(s32 kind, HuVecF *pos, float dir, float range, float maxDist, HuVecF *out)
{
    float dx;
    float dz;
    float dist;
    float minDist;
    M771_ITEM *item;
    M771_ITEM *best;
    OMOBJ *obj;
    s32 i;
    M771_OBJWORK *work;
    best = NULL;
    minDist = 100000.0f;
    obj = lbl_1_bss_390;
    if (obj != NULL) {
        work = obj->data;
        item = work->items;
        for (i = 0; i < 52; i++, item++) {
            if (item->mode == 0) {
                continue;
            }
            if (!(item->col.flags & 1)) {
                continue;
            }
            if (item->kind < 0 || item->kind > 1) {
                continue;
            }
            if (item->kind != kind && kind != -1) {
                continue;
            }
            dx = item->pos.x - pos->x;
            dz = item->pos.z - pos->z;
            if (range < 180.0) {
                dist = 180.0 * (atan2(dx, dz) / M_PI);
                dist = fmodf(dist - dir, 360);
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
                best = item;
            }
        }
    }
    if (best != NULL) {
        if (out != NULL) {
            *out = best->pos;
        }
    }
    else if (out != NULL) {
        *out = *pos;
        out->x += minDist * sin(M_PI * dir / 180.0);
        out->z += minDist * cos(M_PI * dir / 180.0);
    }
    return minDist;
}
