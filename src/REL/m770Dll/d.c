#include "REL/nomath.h"
#include "REL/m770Dll.h"
#include "game/audio.h"
#include "game/hsfex.h"
#include "game/mg/seqman.h"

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

/* main.c */
s32 fn_1_F54(s32 no);

extern M770_MOTDATA lbl_1_data_35C[];
extern OMOBJ *lbl_1_bss_3D4[128];
extern float lbl_1_bss_3C8;
extern float lbl_1_bss_3CC;
extern float lbl_1_bss_3D0;
extern OMOBJ *lbl_1_bss_5D4;

M770_OBJDATA lbl_1_data_3D4[7] = {
    { 1, 0, 2, 0, 4, 0, 0, -1, NULL, NULL, 0.0f, fn_1_A954 },
    { 1, 0, 0, 0, 1, 0x40000001, 2, 0x940011, NULL, NULL, 0.0f, fn_1_A0DC },
    { 1, 0, 0, 1, 1, 0, 0, 0x940012, NULL, NULL, 0.0f, fn_1_A0DC },
    { 1, 0, 0, 2, 6, 0x40000001, 0, 0x940013, NULL, NULL, 0.0f, fn_1_A0DC },
    { 1, 0, 0, 3, 2, 0x40000001, 2, 0x940014, NULL, NULL, 0.0f, fn_1_A114 },
    { 1, 0, 4, 0, 4, 0, 1, 0x940000, lbl_1_data_35C, NULL, 0.0f, fn_1_B74C },
    { -1 },
};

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
