#include "REL/nomath.h"
#include "REL/m772Dll.h"
#include "game/audio.h"
#include "game/hsfex.h"
#include "game/charman.h"
#include "game/mg/seqman.h"
#include "humath.h"

/* main.c */
s32 fn_1_1218(s32 no);
/* b.c */
s32 fn_1_54D4(s32 dataNum);
s32 fn_1_55DC(s32 mdlId, s32 dataNum);
/* d.c */
void fn_1_A7C0(OMOBJ *obj);
void fn_1_A7EC(OMOBJ *obj);
void fn_1_A800(OMOBJMAN *objman, M772_OBJDATA *data);
void fn_1_AA58(OMOBJ *obj);
void fn_1_AB34(OMOBJ *obj, s32 motNo);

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
