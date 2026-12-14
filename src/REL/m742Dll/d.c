#include "REL/nomath.h"
#include "REL/m742Dll.h"
#include "game/audio.h"
#include "game/hsfex.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/mg/seqman.h"
#include "game/frand.h"
#include "humath.h"

void fn_800A7FB0(Quaternion *src, Quaternion *dst);

/* main.c */
void fn_1_E38(u32 bit, float x, float y, float z, float radius);
void fn_1_F5C(u32 bit, float x, float y, float z, float radius);
s32 fn_1_2134(s32 no);
s32 fn_1_2184(void);
u32 fn_1_2194(u32 no);
u32 fn_1_21B0(u32 no);
u32 fn_1_23F4(u32 camBit, HuVecF *pos, HuVecF *ofs, float sx, float sy, float sz);
s32 fn_1_2614(u32 no);
void fn_1_29FC(s32 mdlId, char *name, s32 flag);
/* b.c */
s32 fn_1_545C(u32 camBit, s32 seNo, HuVecF *pos);
s32 fn_1_6250(s32 dataNum);
s32 fn_1_6358(s32 mdlId, s32 dataNum);
float fn_1_6468(float a, float b, float t);
float fn_1_6584(float a, float b);
float fn_1_6638(HuVecF *a, HuVecF *b);
float fn_1_67D0(HuVecF *a, HuVecF *b);
/* e.c */
void fn_1_F6B0(s32 no, HuVecF *center, float range, float base, float height, s32 num);
void fn_1_FA88(M742_PLAYERSUB *sub);
void fn_1_FF64(s32 no, HuVecF *p);
void fn_1_EEB8(OMOBJ *obj);
void fn_1_F218(OMOBJ *obj);
/* d.c */
void fn_1_AF98(OMOBJMAN *objman);
void fn_1_B080(void);
void fn_1_B084(OMOBJ *obj);
void fn_1_B0B0(OMOBJ *obj);
void fn_1_B0C4(OMOBJMAN *objman, M742_OBJDATA *data);
void fn_1_B31C(OMOBJ *obj);
OMOBJ *fn_1_B370(s32 kind, s32 no);
void fn_1_B3F8(OMOBJ *obj, s32 motNo);
s32 fn_1_B570(OMOBJ *obj);
void fn_1_B604(OMOBJ *obj);
void fn_1_B704(OMOBJ *obj);
void fn_1_B840(OMOBJ *obj);
void fn_1_B844(OMOBJ *obj);
void fn_1_B8AC(OMOBJ *obj);
void fn_1_B8B0(OMOBJ *obj);
void fn_1_BBF0(OMOBJ *obj);
void fn_1_BC28(OMOBJ *obj);
void fn_1_BE3C(OMOBJ *obj);
void fn_1_C320(OMOBJ *obj);
void fn_1_C324(OMOBJ *obj);
void fn_1_C770(OMOBJ *obj);
void fn_1_C9C0(OMOBJ *obj);
void fn_1_D5C4(OMOBJ *obj);
void fn_1_D728(OMOBJ *obj);
void fn_1_D8A0(OMOBJ *obj);
void fn_1_DFE8(OMOBJ *obj);
void fn_1_E130(OMOBJ *obj);
void fn_1_E2E4(OMOBJ *obj);
void fn_1_E450(OMOBJ *obj);
void fn_1_E7DC(OMOBJ *obj);
void fn_1_ED18(s32 no, HuVecF *pos, HuVecF *dir);
void fn_1_EE00(OMOBJMAN *objman);
void fn_1_EEB0(OMOBJ *obj);
void fn_1_EEB4(OMOBJ *obj);

extern M742_SUBCOL lbl_1_bss_668[8];
extern OMOBJ *lbl_1_bss_DA8[128];
extern OMOBJ *lbl_1_bss_FA8;
extern OMOBJ *lbl_1_bss_FB0;
extern OMOBJMAN *lbl_1_bss_FB4;

extern M742_MOTDATA lbl_1_data_580[];
extern M742_MOTDATA lbl_1_data_5D4[];
extern M742_MOTDATA lbl_1_data_628[];
extern HuVecF lbl_1_data_688;
extern HuVecF lbl_1_data_694;
extern HuVecF lbl_1_data_6A0;

M742_OBJDATA lbl_1_data_6AC[] = {
    { 1, 0, 1, 0, 1, 0x40000002, 0, -1, NULL, NULL, 0.0f, fn_1_B8B0 },
    { 1, 0, 0, 0, 1, 0x40000001, 0, 0x780001, NULL, NULL, 0.0f, fn_1_B844 },
    { 1, 0, 0, 1, 1, 0x40000001, 2, 0x780003, NULL, NULL, 0.0f, fn_1_B840 },
    { 1, 0, 2, 0, 6, 0x0, 1, 0x780004, NULL, &lbl_1_data_688, 0.0f, fn_1_BC28 },
    { 1, 0, 2, 1, 6, 0x0, 1, 0x780005, NULL, &lbl_1_data_688, 0.0f, fn_1_BC28 },
    { 8, 0, 3, 0, 4, 0x0, 0, 0x780008, lbl_1_data_580, &lbl_1_data_694, 0.0f, fn_1_C770 },
    { 6, 1, 4, 0, 4, 0x0, 1, 0x78000E, lbl_1_data_5D4, NULL, 0.0f, fn_1_D728 },
    { 1, 0, 5, 0, 4, 0x0, 0, 0x780011, lbl_1_data_628, &lbl_1_data_6A0, 0.0f, fn_1_E2E4 },
    { -1, 0, 0, 0, 0, 0x0, 0, 0, NULL, NULL, 0.0f, NULL },
};

M742_COLSEG lbl_1_data_838[12] = {
    { { -920.0f, 0.0f, 3550.0f }, 1 },
    { { -920.0f, 0.0f, -2000.0f }, 1 },
    { { -900.0f, 0.0f, -2793.0f }, 1 },
    { { -900.0f, 0.0f, -4480.0f }, 1 },
    { { -920.0f, 0.0f, -5000.0f }, 1 },
    { { -920.0f, 0.0f, -7100.0f }, 1 },
    { { 920.0f, 0.0f, -7100.0f }, 1 },
    { { 920.0f, 0.0f, -5000.0f }, 1 },
    { { 900.0f, 0.0f, -4480.0f }, 1 },
    { { 900.0f, 0.0f, -2793.0f }, 1 },
    { { 920.0f, 0.0f, -2000.0f }, 1 },
    { { 920.0f, 0.0f, 3550.0f }, 0 },
};
M742_COLSEG lbl_1_data_AA8[15] = {
    { { 0.0f, 0.0f, 4000.0f }, 1 },
    { { 0.0f, 0.0f, -1357.0f }, 1 },
    { { 0.0f, 0.0f, -2793.0f }, 1, 0.24f },
    { { 0.0f, -83.0f, -2893.0f }, 1, 0.25f },
    { { 0.0f, -162.0f, -3003.0f }, 1, 0.26f },
    { { 0.0f, -251.0f, -3151.0f }, 1, 0.27f },
    { { 0.0f, -322.0f, -3337.0f }, 1, 0.27f },
    { { 0.0f, -360.0f, -3584.0f }, 1, 0.27f },
    { { 0.0f, -322.0f, -3827.0f }, 1, 0.27f },
    { { 0.0f, -251.0f, -4018.0f }, 1, 0.27f },
    { { 0.0f, -162.0f, -4149.0f }, 1, 0.25f },
    { { 0.0f, -83.0f, -4259.0f }, 1, 0.22f },
    { { 0.0f, -21.0f, -4364.0f }, 1, 0.17f },
    { { 0.0f, 0.0f, -4480.0f }, 1, 0.15f },
    { { 0.0f, 0.0f, -8000.0f }, 0 },
};
M742_COLSEG lbl_1_data_DB4[4] = {
    { { 1200.0f, 0.0f, 768.0f }, 1 },
    { { -23.0f, 0.0f, 768.0f }, 1 },
    { { -23.0f, 0.0f, 865.0f }, 1 },
    { { 1200.0f, 0.0f, 865.0f }, 0 },
};
M742_COLSEG lbl_1_data_E84[4] = {
    { { -1200.0f, 0.0f, 371.0f }, 1 },
    { { 490.0f, 0.0f, 371.0f }, 1 },
    { { 490.0f, 0.0f, 282.0f }, 1 },
    { { -1200.0f, 0.0f, 282.0f }, 0 },
};
M742_COLSEG lbl_1_data_F54[4] = {
    { { 1200.0f, 0.0f, -238.0f }, 1 },
    { { -392.0f, 0.0f, -238.0f }, 1 },
    { { -392.0f, 0.0f, -144.0f }, 1 },
    { { 1200.0f, 0.0f, -144.0f }, 0 },
};
HuVecF lbl_1_data_1024 = { 0.0f, 150.0f, 0.0f };
HuVecF lbl_1_data_1030[4] = { { -600.0f, -350.0f, -5150.0f }, { -450.0f, -350.0f, -4850.0f }, { 450.0f, -350.0f, -4850.0f }, { 600.0f, -350.0f, -5150.0f } };
HuVecF lbl_1_data_1060[4] = { { -300.0f, -350.0f, -5150.0f }, { -200.0f, -350.0f, -4850.0f }, { 200.0f, -350.0f, -4850.0f }, { 300.0f, -350.0f, -5150.0f } };
s32 lbl_1_data_1090[4] = { 12, 24, 30, 18 };
void fn_1_AF98(OMOBJMAN *objman)
{
    s32 *work;
    s32 i;
    OMOBJ **list;
    OMOBJ *obj;
    M742_OBJDATA *data;
    for (list = lbl_1_bss_DA8, i = 0; i < 128; i++, list++) {
        *list = NULL;
    }
    obj = omAddObjEx(objman, 12, 0, 0, -1, fn_1_B084);
    lbl_1_bss_FA8 = obj;
    obj->stat |= 0x100;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(s32), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(s32));
    for (data = lbl_1_data_6AC; data->num != -1; data++) {
        fn_1_B0C4(objman, data);
    }
}

void fn_1_B080(void) { }

void fn_1_B084(OMOBJ *obj)
{
    s32 *work = obj->data;
    *work = 0;
    obj->objFunc = fn_1_B0B0;
}

void fn_1_B0B0(OMOBJ *obj)
{
    s32 *work = obj->data;
}

void fn_1_B0C4(OMOBJMAN *objman, M742_OBJDATA *data)
{
    s32 motId;
    s32 i;
    M742_MOTDATA *mot;
    M742_PLAYER *player;
    s32 mdlId;
    M742_OBJWORK *work;
    OMOBJ *obj;
    s32 j;
    for (i = 0; i < data->num; i++) {
        obj = omAddObjEx(objman, 12, 1, 6, 0, data->func);
        fn_1_B31C(obj);
        work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M742_OBJWORK), HU_MEMNUM_OVL);
        obj->data = work;
        memset(work, 0, sizeof(M742_OBJWORK));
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
                mdlId = fn_1_6250(data->dataNum);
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
                motId = mot->motNo;
                if (motId == -2) {
                    break;
                }
                if (motId != -1) {
                    obj->mtnId[j] = fn_1_6358(mdlId, motId);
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

void fn_1_B31C(OMOBJ *obj)
{
    s32 i;
    OMOBJ **list;
    for (list = lbl_1_bss_DA8, i = 0; i < 128; i++, list++) {
        if (*list == NULL) {
            *list = obj;
            break;
        }
    }
}

OMOBJ *fn_1_B370(s32 kind, s32 no)
{
    s32 i;
    OMOBJ *obj;
    OMOBJ **list;
    M742_OBJWORK *work;
    for (list = lbl_1_bss_DA8, i = 0; i < 128; i++, list++) {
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

static inline OMOBJ *M742ObjFind(s32 kind, s32 no)
{
    s32 i;
    OMOBJ *obj;
    OMOBJ **list;
    M742_OBJWORK *work;
    for (list = lbl_1_bss_DA8, i = 0; i < 128; i++, list++) {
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

void fn_1_B3F8(OMOBJ *obj, s32 motNo)
{
    M742_PLAYER *player;
    M742_MOTDATA *mot;
    u32 attr;
    M742_OBJWORK *work;
    s32 mdlId;
    s32 motId;
    work = obj->data;
    player = &work->player;
    if (motNo == -1) {
        player->motNo = -1;
        player->unk334 = 0;
    }
    else if (player->motNo != motNo && motNo < 6) {
        motId = obj->mtnId[motNo];
        work->time = 0;
        player->motTime = 0;
        if (motId == -1) {
            player->motNo = -1;
            player->unk334 = 0;
        }
        else {
            mdlId = obj->mdlId[0];
            mot = &work->data->mot[motNo];
            attr = mot->attr;
            player->unk350 = attr;
            if (player->motNo < 0 || 0.0 == mot->shift || fn_1_2134(0)) {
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

s32 fn_1_B570(OMOBJ *obj)
{
    M742_PLAYER *player;
    s32 mdlId;
    M742_OBJWORK *work;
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

static inline s32 M742ObjMotEndCheck(OMOBJ *obj)
{
    M742_PLAYER *player;
    s32 mdlId;
    M742_OBJWORK *work;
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

void fn_1_B604(OMOBJ *obj)
{
    M742_PLAYER *player;
    s32 mdlId;
    M742_OBJWORK *work;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    if ((player->unk350 & 0x40000001) && Hu3DMotionShiftIDGet(mdlId) < 0) {
        Hu3DModelAttrSet(mdlId, 0x40000001);
        player->unk350 &= ~0x40000001;
    }
    if (player->unk334) {
        if (M742ObjMotEndCheck(obj)) {
            player->unk334 = 0;
        }
    }
}

static inline void M742ObjUpdate(OMOBJ *obj)
{
    M742_OBJWORK *work;
    M742_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    player->rot.y = fmodf(player->rot.y, 360);
    player->rot.x = player->rot.z = 0.0f;
    Hu3DModelPosSetV(mdlId, &player->pos);
    Hu3DModelRotSetV(mdlId, &player->rot);
    if (player->unk334) {
        if (M742ObjMotEndCheck(obj)) {
            player->unk334 = 0;
        }
    }
    work->time++;
}

static inline void M742ObjMotUpdate(OMOBJ *obj)
{
    M742_PLAYER *player;
    s32 mdlId;
    M742_OBJWORK *work;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    if ((player->unk350 & 0x40000001) && Hu3DMotionShiftIDGet(mdlId) < 0) {
        Hu3DModelAttrSet(mdlId, 0x40000001);
        player->unk350 &= ~0x40000001;
    }
    if (player->unk334) {
        if (M742ObjMotEndCheck(obj)) {
            player->unk334 = 0;
        }
    }
}

/* fn_1_C9C0's copy of the motion update: its end check keeps work below player on the stack. */
static inline s32 M742ObjMotEndCheck2(OMOBJ *obj)
{
    M742_OBJWORK *work;
    M742_PLAYER *player;
    s32 mdlId;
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

static inline void M742ObjMotUpdate2(OMOBJ *obj)
{
    M742_PLAYER *player;
    s32 mdlId;
    M742_OBJWORK *work;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    if ((player->unk350 & 0x40000001) && Hu3DMotionShiftIDGet(mdlId) < 0) {
        Hu3DModelAttrSet(mdlId, 0x40000001);
        player->unk350 &= ~0x40000001;
    }
    if (player->unk334) {
        if (M742ObjMotEndCheck2(obj)) {
            player->unk334 = 0;
        }
    }
}

void fn_1_B704(OMOBJ *obj)
{
    M742ObjUpdate(obj);
}

void fn_1_B840(OMOBJ *obj) { }

void fn_1_B844(OMOBJ *obj)
{
    M742_OBJWORK *work;
    s32 mdlId;
    work = obj->data;
    mdlId = obj->mdlId[0];
    fn_1_29FC(mdlId, NULL, 1);
    Hu3DModelAttrSet(mdlId, 0x4000);
    obj->objFunc = fn_1_B8AC;
}

void fn_1_B8AC(OMOBJ *obj) { }

void fn_1_B8B0(OMOBJ *obj)
{
    static const M742_COLMAPINIT mapInit = { 1, 0x40, 4, 0, 12, NULL, NULL, NULL, 0, 0, -1, 0 };
    static const M742_COLCYLINIT cylInit0 = { 1, 0x4F, 4, 1, 10, NULL, NULL, NULL, 0, { 450.0f, 0.0f, 1800.0f }, 140.0f, 0 };
    static const M742_COLCYLINIT cylInit1 = { 1, 0x4F, 4, 2, 10, NULL, NULL, NULL, 0, { -400.0f, 0.0f, 1450.0f }, 140.0f, 0 };
    static const M742_COLPOLYINIT polyInit0 = { 1, 0x4F, 4, 3, 11, NULL, NULL, NULL, 0, 1, 0, 1, lbl_1_data_838 };
    static const M742_COLPOLYINIT polyInit1 = { 1, 0x4F, 5, 0, 11, NULL, NULL, NULL, 0, 0, 0, 0, lbl_1_data_AA8 };
    static const M742_COLPOLYINIT polyInit2 = { 1, 0x4F, 6, 0, 11, NULL, NULL, NULL, 0, 1, 0, 0, lbl_1_data_DB4 };
    M742_SUBCOL *col;
    col = lbl_1_bss_668;
    memset(col, 0, sizeof(lbl_1_bss_668));
    *(M742_COLMAPINIT *)col = mapInit;
    col->col.user = obj;
    col->col.u.map.mdlId = fn_1_6250(0x780002);
    Hu3DModelAttrSet(col->col.u.map.mdlId, 1);
    fn_1_12044(&(col++)->col);
    *(M742_COLCYLINIT *)col = cylInit0;
    fn_1_12044(&(col++)->col);
    *(M742_COLCYLINIT *)col = cylInit1;
    fn_1_12044(&(col++)->col);
    *(M742_COLPOLYINIT *)col = polyInit0;
    fn_1_12044(&(col++)->col);
    *(M742_COLPOLYINIT *)col = polyInit1;
    col->col.user = obj;
    fn_1_12044(&(col++)->col);
    *(M742_COLPOLYINIT *)col = polyInit2;
    fn_1_12044(&(col++)->col);
    *(M742_COLPOLYINIT *)col = polyInit2;
    col->col.no++;
    col->col.u.poly.seg = lbl_1_data_E84;
    fn_1_12044(&(col++)->col);
    *(M742_COLPOLYINIT *)col = polyInit2;
    col->col.no += 2;
    col->col.u.poly.seg = lbl_1_data_F54;
    fn_1_12044(&(col++)->col);
    obj->objFunc = fn_1_BBF0;
}

void fn_1_BBF0(OMOBJ *obj)
{
    M742_OBJWORK *work = obj->data;
    M742_PLAYER *player = &work->player;
    switch (work->mode) {
        case 0:
            work->mode++;
            break;
    }
}

void fn_1_BC28(OMOBJ *obj)
{
    M742_COL *col;
    M742_OBJWORK *work;
    M742_PLAYER *player;
    M742_COLPARAM *colParam;
    s32 linkId;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    player->camBit = fn_1_2194(work->no);
    Hu3DModelCameraSet(mdlId, player->camBit);
    linkId = Hu3DModelLink(mdlId);
    work->unk4D0 = linkId;
    Hu3DModelCameraSet(linkId, player->camBit);
    Hu3DModelAttrSet(linkId, 0x800000);
    Hu3DModelLayerSet(linkId, 5);
    Hu3DModelShadowReset(linkId);
    work->quat.x = 0.0f;
    work->quat.y = 0.0f;
    work->quat.z = 0.0f;
    work->quat.w = 1.0f;
    col = &player->col[0].col;
    col->flags = 1;
    col->mask = fn_1_21B0(work->no) | 0x100 | 0x40;
    col->id = 1;
    col->no = work->no;
    col->type = 0;
    col->user = obj;
    col->func = (void (*)(void *))fn_1_C324;
    col->u.actor.hook = (M742_COLHOOK)fn_1_C320;
    col->u.actor.pos = &player->pos;
    col->u.actor.vel = &player->vel;
    col->u.actor.oldPos = player->pos;
    col->u.actor.radius = 150.0f;
    col->u.actor.unk4C = -150.0f;
    col->u.actor.height = 150.0f;
    col->u.actor.weight = 1.0f;
    player->pos.y += player->col[0].col.u.actor.radius;
    col->u.actor.colOn = 1;
    col->u.actor.unk64 = 1;
    colParam = &col->u.actor.param;
    colParam->unk0 = col->u.actor.height;
    colParam->unk4 = col->u.actor.radius;
    colParam->unk10 = 1;
    colParam->unk14 = work->no;
    colParam->unk18 = -1;
    colParam->unk8 = 0.2f;
    colParam->unk2C = 0x1000005;
    fn_1_11FCC(col);
    obj->objFunc = fn_1_BE3C;
}

static inline double M742Absd(float x)
{
    return fabs(x);
}

void fn_1_BE3C(OMOBJ *obj)
{
    M742_OBJWORK *work;
    M742_PLAYER *player;
    s32 mdlId;
    float vx;
    float vz;
    float maxSpd;
    float angle;
    float mag;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    switch (work->mode) {
        case 0:
            work->mode++;
        case 1:
            if (fn_1_2184()) {
                work->mode++;
                player->pos.x = 0.0f;
                player->pos.y = player->col[0].col.u.actor.radius;
                player->pos.z = -5400.0f;
                player->vel.x = player->vel.y = player->vel.z = 0.0f;
                player->col[0].col.flags = 0;
                player->col[0].col.u.actor.colOn = 0;
                player->col[0].col.u.actor.param.unk2C = 0;
                player->col[0].col.u.actor.oldPos = player->pos;
                work->quat.x = 0.0f;
                work->quat.y = 0.0f;
                work->quat.z = 0.0f;
                work->quat.w = 1.0f;
                break;
            }
            player->vel.x *= 0.98;
            player->vel.z *= 0.98;
            if (player->col[0].col.u.actor.ground == NULL) {
                player->vel.y -= 1.0896277777777779;
            }
            else {
                player->vel.y = -5.4481387f;
            }
            if (player->pos.y > 75.0) {
                vx = player->vel.x;
                vz = player->vel.z;
                mag = sqrtf(vx * vx + vz * vz);
                maxSpd = 20.0f;
                if (mag > maxSpd) {
                    angle = 180.0 * (atan2(vx, vz) / M_PI);
                    vx = maxSpd * sin(M_PI * angle / 180.0);
                    vz = maxSpd * cos(M_PI * angle / 180.0);
                    player->vel.x = player->vel.x + 0.2 * (vx - player->vel.x);
                    player->vel.z = player->vel.z + 0.2 * (vz - player->vel.z);
                }
            }
            PSVECAdd(&player->pos, &player->vel, &player->pos);
            if (player->pos.y <= -1000.0 + player->col[0].col.u.actor.radius) {
                player->pos.y = -1000.0 + player->col[0].col.u.actor.radius;
            }
            player->col[0].col.u.actor.unk64 = M742Absd(player->pos.x) < 200.0;
            break;
    }
}

void fn_1_C320(OMOBJ *obj) { }

void fn_1_C324(OMOBJ *obj)
{
    float dx;
    float dz;
    float x;
    float limit;
    float dist;
    float y;
    float z;
    M742_OBJWORK *work;
    M742_PLAYER *player;
    s32 mdlId;
    s32 linkId;
    u32 camBit;
    Quaternion q;
    HuVecF axis;
    HuVecF up;
    HuVecF dir;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    linkId = work->unk4D0;
    camBit = fn_1_23F4(player->camBit, &player->pos, &lbl_1_data_1024, 225.0f, 300.0f, 300.0f);
    Hu3DModelCameraSet(mdlId, camBit);
    Hu3DModelCameraSet(linkId, camBit);
    dx = player->pos.x - player->col[0].col.u.actor.oldPos.x;
    dz = player->pos.z - player->col[0].col.u.actor.oldPos.z;
    dist = sqrtf(dx * dx + dz * dz);
    if (dist > 0.0) {
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        dir.x = dx;
        dir.y = 0.0f;
        dir.z = dz;
        PSVECNormalize(&dir, &dir);
        PSVECCrossProduct(&up, &dir, &axis);
        C_QUATRotAxisRad(&q, &axis, dist / 300.0);
        PSQUATMultiply(&q, &work->quat, &work->quat);
        fn_800A7FB0(&work->quat, &work->quat);
    }
    PSMTXQuat(work->mtx, &work->quat);
    PSMTXCopy(work->mtx, Hu3DData[mdlId].mtx);
    PSMTXCopy(work->mtx, Hu3DData[linkId].mtx);
    Hu3DModelPosSetV(mdlId, &player->pos);
    Hu3DModelScaleSet(mdlId, 3.0f, 3.0f, 3.0f);
    Hu3DModelPosSetV(linkId, &player->pos);
    Hu3DModelScaleSet(linkId, 3.0f, 3.0f, 3.0f);
    fn_1_FF64(work->no, &player->pos);
    if (MgSeqModeGet() == 5) {
        x = player->pos.x;
        y = 150.0f;
        z = player->pos.z;
        limit = 1100.0f;
        if (x < -limit) {
            x = -limit;
        }
        if (x > limit) {
            x = limit;
        }
        fn_1_E38(player->camBit, x, y, z, 350.0f);
    }
    fn_1_F5C(player->camBit, player->pos.x, player->pos.y, player->pos.z, 200.0f);
}

void fn_1_C770(OMOBJ *obj)
{
    M742_OBJWORK *work;
    M742_PLAYER *player;
    M742_COL *col;
    s32 mdlId;
    s32 layer;
    s32 linkId;
    s32 linkId2;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    layer = work->data->layer;
    player->no = work->no & 1;
    player->camBit = fn_1_2194(player->no);
    Hu3DModelCameraSet(mdlId, player->camBit);
    fn_1_B3F8(obj, 0);
    Hu3DModelAttrSet(mdlId, 1);
    player->pos.y = -350.0f;
    player->pos.z -= 250.0 * (float)(work->no >> 1);
    linkId = Hu3DModelCreateData(0x78000C);
    work->unk4D0 = linkId;
    Hu3DModelCameraSet(linkId, player->camBit);
    Hu3DModelLayerSet(linkId, layer);
    Hu3DModelAttrSet(linkId, 1);
    Hu3DModelShadowMapSet(linkId);
    linkId2 = Hu3DModelCreateData(0x78000D);
    work->unk4D4 = linkId2;
    Hu3DModelCameraSet(linkId2, player->camBit);
    Hu3DModelLayerSet(linkId2, layer);
    Hu3DModelAttrSet(linkId2, 1);
    Hu3DModelShadowMapSet(linkId2);
    col = &player->col[0].col;
    col->flags = 1;
    col->mask = fn_1_21B0(work->no & 1) | 0x100;
    col->id = 2;
    col->no = work->no;
    col->type = 0;
    col->user = obj;
    col->func = (void (*)(void *))fn_1_D5C4;
    col->u.actor.hook = NULL;
    col->u.actor.pos = &player->pos;
    col->u.actor.vel = &player->vel;
    col->u.actor.oldPos = player->pos;
    col->u.actor.radius = 80.0f;
    col->u.actor.unk4C = -100.0f;
    col->u.actor.height = 100.0f;
    col->u.actor.weight = 0.0f;
    fn_1_11FCC(col);
    obj->objFunc = fn_1_C9C0;
}


void fn_1_C9C0(OMOBJ *obj)
{
    M742_OBJWORK *work;
    M742_PLAYER *player;
    s32 mdlId;
    s32 linkId;
    s32 linkId2;
    s32 idx;
    s32 result;
    float dz;
    HuVecF p;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    linkId = work->unk4D0;
    linkId2 = work->unk4D4;
    switch (work->mode) {
        case 0:
            work->mode++;
            work->unk420 = 90.0 + 6.0 * work->no;
            break;
        case 1:
            if (--work->unk420 > 0) {
                break;
            }
            work->mode = 3;
            work->unk41C = 10;
            player->pos.x = 800.0 * M742_RANDS();
            break;
        case 2:
            if (!work->unk410 && MgSeqModeGet() == 6) {
                work->unk410 = 1;
                work->mode = 12;
                player->vel.x = 0.0f;
                player->vel.y = 0.0f;
                player->vel.z = 0.0f;
                fn_1_B3F8(obj, 0);
            }
            fn_1_ED18(player->no, &p, NULL);
            dz = p.z - player->pos.z;
            if (dz > 1200.0 || dz < -400.0) {
                break;
            }
            if (--work->unk420 > 0) {
                break;
            }
            work->mode++;
            work->unk41C = 10;
            player->pos.x = 600.0 * M742_RANDS();
        case 3:
            if (!(work->unk41C & 1)) {
                p = player->pos;
                p.y = 0.0f;
                fn_1_F6B0(player->no, &p, 40.0f, 20.0f, 5.0f, 1);
            }
            if (--work->unk41C > 0) {
                break;
            }
            work->mode++;
            player->pos.y = -480.0f;
            work->unk434.y = 20.0f;
            player->vel.y = 5.0f;
            work->unk41C = (work->unk434.y - player->pos.y) / player->vel.y;
            fn_1_B3F8(obj, 1);
            Hu3DModelAttrReset(mdlId, 1);
            Hu3DModelAttrReset(mdlId, 0x40000001);
            Hu3DModelAttrReset(mdlId, 0x40000004);
            Hu3DModelAttrSet(mdlId, 0x40000002);
            Hu3DMotionTimeSet(mdlId, 0.0f);
            Hu3DModelAttrReset(linkId, 1);
            Hu3DModelAttrReset(linkId, 0x40000002);
            Hu3DMotionTimeSet(linkId, 0.0f);
            break;
        case 4:
            if (!(work->unk41C & 3)) {
                p = player->pos;
                p.y = 0.0f;
                fn_1_F6B0(player->no, &p, 40.0f, 20.0f, 5.0f, 1);
            }
            if (--work->unk41C <= 9) {
                Hu3DModelAttrReset(mdlId, 0x40000002);
            }
            if ((player->pos.y += player->vel.y) >= work->unk434.y) {
                player->vel.y = 0.0f;
            }
            if (Hu3DMotionEndCheck(linkId)) {
                Hu3DModelAttrSet(linkId, 1);
                Hu3DModelAttrReset(linkId2, 1);
                Hu3DModelAttrSet(linkId2, 0x40000002);
                Hu3DMotionTimeSet(linkId2, 0.0f);
                work->mode++;
                work->unk4D8 = 0;
            }
            break;
        case 5:
            if (!(work->unk41C & 1)) {
                p = player->pos;
                p.y = 0.0f;
                fn_1_F6B0(player->no, &p, 40.0f, 20.0f, 5.0f, 1);
            }
            if (--work->unk41C <= 9) {
                Hu3DModelAttrReset(mdlId, 0x40000002);
                if (!work->unk4D8 && MgSeqModeGet() != 2 && (player->camBit & work->unk4DC)) {
                    fn_1_545C(player->camBit, 0x641, &player->pos);
                    work->unk4D8 = 1;
                }
            }
            if ((player->pos.y += player->vel.y) < work->unk434.y) {
                break;
            }
            Hu3DModelAttrReset(mdlId, 0x40000002);
            work->mode++;
            break;
        case 6:
            if (!M742ObjMotEndCheck(obj)) {
                break;
            }
            fn_1_B3F8(obj, 0);
            work->mode++;
            work->unk420 = (s32)(60.0 * M742_RANDF()) + 60;
        case 7:
            if (work->unk410) {
                break;
            }
            if (MgSeqModeGet() == 6 && work->unk420 > 15) {
                work->unk420 = 15;
            }
            if (--work->unk420 > 0) {
                break;
            }
            work->mode++;
            work->unk41C = 15;
            fn_1_B3F8(obj, 2);
            Hu3DModelAttrReset(mdlId, 0x40000001);
            break;
        case 8:
            if (!(work->unk41C & 1)) {
                p = player->pos;
                p.y = 0.0f;
                fn_1_F6B0(player->no, &p, 30.0f, 10.0f, 10.0f, 1);
            }
            if (--work->unk41C > 0) {
                break;
            }
            work->mode++;
            work->unk41C = 0;
        case 9:
            if (!(work->unk41C & 1)) {
                p = player->pos;
                p.y = 0.0f;
                fn_1_F6B0(player->no, &p, 40.0f, 20.0f, 5.0f, 1);
            }
            if (++work->unk41C < 9) {
                break;
            }
            work->mode++;
            work->unk41C = 0;
            if (MgSeqModeGet() != 2 && (player->camBit & work->unk4DC)) {
                fn_1_545C(player->camBit, 0x642, &player->pos);
            }
        case 10:
            if (!(work->unk41C & 1)) {
                p = player->pos;
                p.y = 0.0f;
                fn_1_F6B0(player->no, &p, 40.0f, 20.0f, 5.0f, 1);
            }
            if ((player->pos.y -= 5.0) > -40.0) {
                break;
            }
            work->mode++;
            work->unk41C = 0;
            Hu3DModelAttrReset(linkId2, 0x40000002);
            break;
        case 11:
            if ((player->pos.y -= 5.0) > -200.0) {
                break;
            }
            work->mode = 2;
            work->unk420 = (s32)(30.0 * M742_RANDF()) + 30;
            Hu3DModelAttrSet(mdlId, 1);
            Hu3DModelAttrSet(linkId2, 1);
            break;
        case 12:
            if (!fn_1_2184()) {
                break;
            }
            player->col[0].col.flags = 0;
            result = fn_1_2614(0);
            if (!result) {
                break;
            }
            idx = work->no >> 1;
            work->unk420 = lbl_1_data_1090[idx];
            if (result) {
                player->pos = lbl_1_data_1030[idx];
            } else {
                player->pos = lbl_1_data_1060[idx];
            }
            work->mode++;
        case 13:
            if (--work->unk420 > 0) {
                break;
            }
            work->mode = 3;
            work->unk41C = 2;
            break;
    }
    M742ObjMotUpdate2(obj);
}
HuVecF lbl_1_data_10D8 = { 0.0f, 100.0f, 0.0f };
M742_COLSEG lbl_1_data_10E4[4] = {
    { { 160.0f, 0.0f, -50.0f }, 1 },
    { { -160.0f, 0.0f, -50.0f }, 1 },
    { { -160.0f, 0.0f, 50.0f }, 1 },
    { { 160.0f, 0.0f, 50.0f }, 0 },
};
HuVecF lbl_1_data_11B4[3] = { { -700.0f, 0.0f, -1000.0f }, { -100.0f, 0.0f, -1200.0f }, { 600.0f, 0.0f, -700.0f } };
float lbl_1_data_11D8[3] = { 0.0f, 30.0f, 180.0f };
HuVecF lbl_1_data_11E4[3] = { { -600.0f, 0.0f, -6000.0f }, { 0.0f, 0.0f, -6100.0f }, { 600.0f, 0.0f, -6000.0f } };
HuVecF lbl_1_data_1208[3] = { { -400.0f, 0.0f, -6000.0f }, { 0.0f, 0.0f, -6100.0f }, { 400.0f, 0.0f, -6000.0f } };
float lbl_1_data_122C[3] = { 15.0f, 0.0f, 345.0f };
void fn_1_D5C4(OMOBJ *obj)
{
    M742_OBJWORK *work;
    M742_PLAYER *player;
    s32 mdlId;
    s32 linkId;
    s32 linkId2;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    linkId = work->unk4D0;
    linkId2 = work->unk4D4;
    work->unk4DC = fn_1_23F4(player->camBit, &player->pos, &lbl_1_data_10D8, 300.0f, 300.0f, 300.0f);
    Hu3DModelCameraSet(mdlId, work->unk4DC);
    player->rot.y = fmodf(player->rot.y, 360);
    player->rot.x = player->rot.z = 0.0f;
    Hu3DModelPosSetV(mdlId, &player->pos);
    Hu3DModelRotSetV(mdlId, &player->rot);
    Hu3DModelPosSet(linkId, player->pos.x, 0.0f, player->pos.z);
    Hu3DModelRotSetV(linkId, &player->rot);
    Hu3DModelPosSet(linkId2, player->pos.x, 0.0f, player->pos.z);
    Hu3DModelRotSetV(linkId2, &player->rot);
}

void fn_1_D728(OMOBJ *obj)
{
    M742_OBJWORK *work;
    M742_PLAYER *player;
    M742_COL *col;
    M742_COLSEG *seg;
    s32 mdlId;
    s32 idx;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    player->no = work->no & 1;
    player->camBit = fn_1_2194(player->no);
    Hu3DModelCameraSet(mdlId, player->camBit);
    idx = work->no >> 1;
    player->pos = lbl_1_data_11B4[idx];
    work->basePos = player->pos;
    player->rot.y = lbl_1_data_11D8[idx];
    work->unk430 = player->rot.y;
    fn_1_B3F8(obj, 0);
    col = &player->col[0].col;
    col->flags = 1;
    col->mask = fn_1_21B0(work->no & 1) | 0x100;
    col->id = 3;
    col->no = work->no;
    col->type = 11;
    col->user = obj;
    col->u.poly.axis = 1;
    col->u.poly.init = 0;
    col->u.poly.closed = 1;
    seg = HuMemDirectMallocNum(HEAP_HEAP, sizeof(lbl_1_data_10E4), HU_MEMNUM_OVL);
    col->u.poly.seg = seg;
    memcpy(seg, lbl_1_data_10E4, sizeof(lbl_1_data_10E4));
    fn_1_DFE8(obj);
    fn_1_12044(col);
    obj->objFunc = fn_1_D8A0;
}

void fn_1_D8A0(OMOBJ *obj)
{
    float angle;
    float speed;
    float dist;
    M742_OBJWORK *work;
    M742_PLAYER *player;
    s32 mdlId;
    s32 idx;
    s32 frames;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    speed = 2.5f;
    dist = 500.0f;
    frames = dist / speed;
    if (!work->unk410 && MgSeqModeGet() == 6) {
        work->unk410 = 1;
        work->mode = 6;
        player->vel.x = 0.0f;
        player->vel.y = 0.0f;
        player->vel.z = 0.0f;
        fn_1_B3F8(obj, 4);
    }
    switch (work->mode) {
        case 0:
            work->mode++;
            work->unk424 = 0;
            work->unk42C = work->unk430;
            work->unk434 = work->basePos;
            break;
        case 1:
            player->pos.x = player->pos.x + 0.01 * (work->unk434.x - player->pos.x);
            player->pos.z = player->pos.z + 0.01 * (work->unk434.z - player->pos.z);
            player->rot.y = fn_1_6468(player->rot.y, work->unk42C, 0.02f);
            if (M742Absd(fn_1_6584(player->rot.y, work->unk42C)) > 3.0) {
                break;
            }
            player->rot.y = work->unk42C;
            work->mode++;
            work->unk420 = (s32)(30.0 * M742_RANDF()) + 30;
            fn_1_B3F8(obj, 0);
        case 2:
            if (--work->unk420 > 0) {
                break;
            }
            work->mode++;
            work->unk41C = 0;
            fn_1_B3F8(obj, 4);
            angle = player->rot.y;
            player->vel.x = speed * sin(M_PI * angle / 180.0);
            player->vel.z = speed * cos(M_PI * angle / 180.0);
            break;
        case 3:
            if (++work->unk41C < frames) {
                break;
            }
            work->mode++;
            work->unk420 = (s32)(30.0 * M742_RANDF()) + 60;
            fn_1_B3F8(obj, 0);
            player->vel.x = player->vel.z = 0.0f;
        case 4:
            if (--work->unk420 > 0) {
                break;
            }
            work->mode++;
            work->unk420 = 12;
            fn_1_B3F8(obj, 4);
        case 5:
            if (--work->unk420 > 0) {
                break;
            }
            work->mode = 1;
            work->unk420 = (s32)(30.0 * M742_RANDF()) + 30;
            work->unk424++;
            work->unk42C = work->unk430;
            work->unk434 = work->basePos;
            if (work->unk424 & 1) {
                work->unk42C = angle = fmodf(180.0 + work->unk42C, 360);
                work->unk434.x -= dist * sin(M_PI * angle / 180.0);
                work->unk434.z -= dist * cos(M_PI * angle / 180.0);
            }
            break;
        case 6:
            if (fn_1_2184()) {
                work->mode++;
                player->col[0].col.flags = 0;
                idx = work->no >> 1;
                player->rot.y = lbl_1_data_122C[idx];
                if (fn_1_2614(0)) {
                    player->pos = lbl_1_data_11E4[idx];
                }
                else {
                    player->pos = lbl_1_data_1208[idx];
                }
            }
            break;
    }
    PSVECAdd(&player->pos, &player->vel, &player->pos);
    M742ObjMotUpdate(obj);
    fn_1_DFE8(obj);
    fn_1_E130(obj);
}

HuVecF lbl_1_data_1254 = { 0.0f, 150.0f, 0.0f };
HuVecF lbl_1_data_1260 = { 5.0f, 3.0f, -5.0f };
HuVecF lbl_1_data_126C = { 5.0f, -145.0f, -5.0f };
HuVecF lbl_1_data_1278[7] = { { 1600.0f, 0.0f, 3200.0f }, { 1400.0f, 0.0f, 0.0f }, { 1800.0f, 0.0f, -4200.0f }, { 1400.0f, 0.0f, -7000.0f }, { 1600.0f, 0.0f, -7500.0f }, { 1800.0f, 0.0f, -4000.0f }, { 1400.0f, 0.0f, 3000.0f } };
HuVecF lbl_1_data_12CC = { 0.0f, 100.0f, 0.0f };
void fn_1_DFE8(OMOBJ *obj)
{
    M742_OBJWORK *work;
    M742_PLAYER *player;
    M742_COL *col;
    M742_COLSEG *seg;
    M742_COLSEG *tbl;
    float angle;
    float s;
    float c;
    float x;
    float z;
    work = obj->data;
    player = &work->player;
    col = &player->col[0].col;
    seg = col->u.poly.seg;
    tbl = lbl_1_data_10E4;
    col->u.poly.init = 0;
    angle = -player->rot.y;
    s = sin(M_PI * angle / 180.0);
    c = cos(M_PI * angle / 180.0);
    while (1) {
        x = tbl->pos.x;
        z = tbl->pos.z;
        seg->pos.x = player->pos.x + x * c - z * s;
        seg->pos.z = player->pos.z + x * s + z * c;
        if (!tbl->valid) {
            break;
        }
        tbl++;
        seg++;
    }
}

void fn_1_E130(OMOBJ *obj)
{
    M742_OBJWORK *work;
    M742_PLAYER *player;
    s32 mdlId;
    u32 camBit;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    camBit = fn_1_23F4(player->camBit, &player->pos, &lbl_1_data_1254, 300.0f, 300.0f, 300.0f);
    Hu3DModelCameraSet(mdlId, camBit);
    fn_1_F5C(player->camBit, player->pos.x, player->pos.y, player->pos.z, 300.0f);
    M742ObjUpdate(obj);
}

void fn_1_E2E4(OMOBJ *obj)
{
    M742_OBJWORK *work;
    M742_PLAYER *player;
    M742_PLAYERSUB *sub;
    work = obj->data;
    player = &work->player;
    player->camBit = 0xFFFF;
    fn_1_B3F8(obj, 1);
    work->unk4D0 = fn_1_6250(0x780006);
    Hu3DModelLayerSet(work->unk4D0, 4);
    work->quat.x = 0.0f;
    work->quat.y = 0.0f;
    work->quat.z = 0.0f;
    work->quat.w = 1.0f;
    sub = &work->sub[0];
    sub->on = 1;
    sub->radius = 60.0f;
    sub->pos = &player->pos;
    sub->ofs = &lbl_1_data_1260;
    sub->no = 0;
    fn_1_FA88(sub);
    sub->no = 1;
    fn_1_FA88(sub);
    sub = &work->sub[1];
    sub->on = 1;
    sub->radius = 150.0f;
    sub->pos = &work->unk434;
    sub->ofs = &lbl_1_data_126C;
    sub->no = 0;
    fn_1_FA88(sub);
    sub->no = 1;
    fn_1_FA88(sub);
    obj->objFunc = fn_1_E450;
}

void fn_1_E450(OMOBJ *obj)
{
    float speed;
    float angle;
    float dist;
    M742_OBJWORK *work;
    M742_PLAYER *player;
    HuVecF *target;
    s32 mdlId;
    s32 linkId;
    s32 num;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    linkId = work->unk4D0;
    num = 7;
    speed = 1.6666666f;
    switch (work->mode) {
        case 0:
            work->mode++;
            player->rot.y = 180.0f;
            work->unk424 = 1;
            work->unk434 = player->pos;
            work->unk440 = work->unk434;
        case 1:
            if (fn_1_2184()) {
                Hu3DModelAttrSet(mdlId, 1);
                Hu3DModelAttrSet(linkId, 1);
                work->mode++;
                speed = 0.0f;
                break;
            }
            target = &lbl_1_data_1278[work->unk424];
            angle = fn_1_6638(&player->pos, target);
            dist = fn_1_67D0(&player->pos, target);
            if (M742Absd(fn_1_6584(player->rot.y, angle)) > 15.0) {
                speed *= 0.5;
            }
            player->rot.y = fn_1_6468(player->rot.y, angle, 0.02f);
            if (dist < 20.0) {
                if (++work->unk424 >= num) {
                    work->unk424 = 0;
                }
            }
            break;
        case 2:
            speed = 0.0f;
            break;
    }
    angle = player->rot.y;
    player->vel.x = speed * sin(M_PI * angle / 180.0);
    player->vel.z = speed * cos(M_PI * angle / 180.0);
    PSVECAdd(&player->pos, &player->vel, &player->pos);
    M742ObjMotUpdate(obj);
    fn_1_E7DC(obj);
}

void fn_1_E7DC(OMOBJ *obj)
{
    float dx;
    float dz;
    float scale;
    float radius;
    float angle;
    float dist;
    M742_OBJWORK *work;
    M742_PLAYER *player;
    s32 mdlId;
    s32 linkId;
    u32 camBit;
    Quaternion q;
    HuVecF axis;
    HuVecF up;
    HuVecF dir;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    linkId = work->unk4D0;
    scale = 3.0f;
    radius = 50.0 * scale;
    angle = player->rot.y;
    work->unk434.x = player->pos.x + radius * sin(M_PI * angle / 180.0);
    work->unk434.y = player->pos.y + radius;
    work->unk434.z = player->pos.z + radius * cos(M_PI * angle / 180.0);
    Hu3DModelPosSetV(linkId, &work->unk434);
    Hu3DModelScaleSet(linkId, scale, scale, scale);
    dx = work->unk434.x - work->unk440.x;
    dz = work->unk434.z - work->unk440.z;
    work->unk440 = work->unk434;
    dist = sqrtf(dx * dx + dz * dz);
    if (dist > 0.0) {
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        dir.x = dx;
        dir.y = 0.0f;
        dir.z = dz;
        PSVECNormalize(&dir, &dir);
        PSVECCrossProduct(&up, &dir, &axis);
        C_QUATRotAxisRad(&q, &axis, dist / (2.0 * radius));
        PSQUATMultiply(&q, &work->quat, &work->quat);
        fn_800A7FB0(&work->quat, &work->quat);
        PSMTXQuat(work->mtx, &work->quat);
        PSMTXCopy(work->mtx, Hu3DData[linkId].mtx);
    }
    camBit = fn_1_23F4(player->camBit, &player->pos, &lbl_1_data_12CC, 300.0f, 300.0f, 300.0f);
    Hu3DModelCameraSet(mdlId, camBit);
    camBit = fn_1_23F4(player->camBit, &work->unk434, &lbl_1_data_12CC, 300.0f, 300.0f, 300.0f);
    Hu3DModelCameraSet(linkId, camBit);
    M742ObjUpdate(obj);
}

void fn_1_ED18(s32 no, HuVecF *pos, HuVecF *dir)
{
    OMOBJ *obj;
    M742_OBJWORK *work;
    M742_PLAYER *player;
    obj = M742ObjFind(2, no);
    if (obj != NULL) {
        work = obj->data;
        player = &work->player;
        if (pos != NULL) {
            *pos = player->pos;
        }
        if (dir != NULL) {
            *dir = player->vel;
        }
    }
}

void fn_1_EE00(OMOBJMAN *objman)
{
    OMOBJ *obj;
    s32 *work;
    lbl_1_bss_FB4 = objman;
    obj = omAddObjEx(lbl_1_bss_FB4, 16, 4, 0, -1, fn_1_EEB4);
    lbl_1_bss_FB0 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, 4, HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, 4);
    fn_1_EEB8(obj);
    fn_1_F218(obj);
}

void fn_1_EEB0(OMOBJ *obj) { }

void fn_1_EEB4(OMOBJ *obj) { }
