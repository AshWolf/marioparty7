#include "REL/nomath.h"
#include "REL/m769Dll.h"
#include "game/audio.h"
#include "game/hsfex.h"
#include "game/charman.h"
#include "game/mg/seqman.h"
#include "humath.h"

/* main.c */
s32 fn_1_11F4(s32 no);
s32 fn_1_1244(s32 no);
s32 fn_1_1260(s32 no);
s32 fn_1_1338(s32 camNo, HuVecF *pos, float sx, float sy, float sz);
void fn_1_120C(s32 no);
s32 fn_1_1770(void);
/* c.c */
void fn_1_8A3C(M769_PLAYER *player);
void fn_1_9508(M769_PLAYER *player);
void fn_1_953C(M769_PLAYER *player, s32 mdlId);
void fn_1_8A58(M769_PLAYER *player, s32 motNo, float speed);
/* f.c */
void fn_1_DC48(s32 no, s32 value);
void fn_1_DD1C(s32 no, float *x, float *y);
/* g.c */
s32 fn_1_FB6C(M769_COL *col);
/* b.c */
void fn_1_1A4C(s32 mdlId, char *name, s32 on);
u32 fn_1_2B30(void);
CAMLIB_CAM *fn_1_2B58(u32 camBit);
s32 fn_1_569C(s32 dataNum);
void fn_1_5D88(HuVecF *a, HuVecF *b, float t, HuVecF *out);
s32 fn_1_4D48(s32 seNo, HuVecF *pos);
s32 fn_1_5DE0(HuVecF *start, HuVecF *end, float grav, float vy, HuVecF *vel);
/* d.c */
void fn_1_A308(OMOBJ *obj);
void fn_1_A6C0(OMOBJ *obj);
void fn_1_A744(OMOBJ *obj);
void fn_1_AB20(OMOBJ *obj);
void fn_1_B3E0(OMOBJ *obj);
void fn_1_BCA4(OMOBJ *obj);
void fn_1_C0A0(OMOBJ *obj);
void fn_1_C1C4(OMOBJ *obj);
s32 fn_1_C298(M769_PLAYER *player);
s32 fn_1_C52C(M769_PLAYER *player);
s32 fn_1_C574(M769_PLAYER *player);
void fn_1_C6D0(OMOBJ *obj);
s32 fn_1_C994(s32 a, s32 b);
void fn_1_CA80(OMOBJ *obj);
/* e.c */
void fn_1_CA84(OMOBJ *obj);
void fn_1_CD78(OMOBJ *obj);
s32 fn_1_C820(s32 a, HuVecF *pos);
void fn_1_C928(s32 no, HuVecF *a, HuVecF *b);
s32 fn_1_B1C0(M769_COL *col, M769_COL *other);

extern OMOBJ *lbl_1_bss_924;
extern HuVecF lbl_1_bss_3C8[13][4];
extern s32 lbl_1_bss_638[13][4];
extern HSF_OBJECT *lbl_1_bss_8DC[13];
extern HuVecF lbl_1_bss_840[13];
extern HuVecF lbl_1_bss_7A4[13];
extern HuVecF lbl_1_bss_708[13];
extern s32 lbl_1_bss_910;
extern s32 lbl_1_bss_914;
extern float lbl_1_bss_918;
extern s32 lbl_1_bss_91C;
extern s32 lbl_1_bss_920;
extern OMOBJMAN *lbl_1_bss_B34;
extern OMOBJ *lbl_1_bss_B30;

typedef struct M769VisArea_s {
    s32 kind;
    s32 no;
    float y0;
    float y1;
    float z0;
    float z1;
} M769_VISAREA;

M769_VISAREA lbl_1_data_808[17] = {
    { 0, 0, 3750.0f, 2650.0f, -360.0f, -1550.0f },
    { 0, 1, 2830.0f, 1260.0f, 0.0f, -1520.0f },
    { 0, 2, 1900.0f, 210.0f, -260.0f, -1600.0f },
    { 0, 3, 520.0f, -700.0f, -200.0f, -1600.0f },
    { 0, 5, 4100.0f, 1500.0f, 300.0f, -1800.0f },
    { 0, 6, 2900.0f, 1500.0f, -100.0f, -1800.0f },
    { 0, 7, 2070.0f, 300.0f, -500.0f, -1300.0f },
    { 0, 8, 350.0f, -680.0f, -50.0f, -1260.0f },
    { 3, 0, 2800.0f, 1800.0f, 840.0f, -300.0f },
    { 3, 1, 1920.0f, 840.0f, 1780.0f, 720.0f },
    { 3, 2, 930.0f, -80.0f, 2700.0f, 1680.0f },
    { 3, 3, 40.0f, -680.0f, 3500.0f, 2590.0f },
    { 4, 0, 2800.0f, 1800.0f, 840.0f, -300.0f },
    { 4, 1, 1920.0f, 840.0f, 1780.0f, 720.0f },
    { 4, 2, 930.0f, -80.0f, 2700.0f, 1680.0f },
    { 4, 3, 40.0f, -680.0f, 3500.0f, 2590.0f },
    { -1, 0, 0.0f, 0.0f, 0.0f, 0.0f },
};
M769_VISAREA lbl_1_data_9A0[4] = {
    { 0, 4, 0.0f, 0.0f, 0.0f, 0.0f },
    { 0, 5, 0.0f, 0.0f, 0.0f, 0.0f },
    { 0, 6, 0.0f, 0.0f, 0.0f, 0.0f },
    { -1, 0, 0.0f, 0.0f, 0.0f, 0.0f },
};
s32 lbl_1_data_A00[4] = { 0x722, 0x723, 0x724, 0x725 };
s32 lbl_1_data_A10[4] = { 0x726, 0x727, 0x728, 0x729 };


void fn_1_9B1C(OMOBJ *obj, s32 motNo)
{
    M769_PLAYER *player;
    M769_MOTDATA *mot;
    u32 attr;
    M769_OBJWORK *work;
    s32 mdlId;
    s32 motId;
    work = obj->data;
    player = &work->player;
    if (motNo == -1) {
        player->motNo = -1;
    }
    else if (player->motNo != motNo && motNo < 5) {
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
            if (player->motNo < 0 || 0.0 == mot->shift || fn_1_11F4(11)) {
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

s32 fn_1_9C84(OMOBJ *obj)
{
    M769_PLAYER *player;
    s32 mdlId;
    M769_OBJWORK *work;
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

static inline s32 M769ObjMotEndCheck(OMOBJ *obj)
{
    M769_PLAYER *player;
    s32 mdlId;
    M769_OBJWORK *work;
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

void fn_1_9D18(OMOBJ *obj)
{
    M769_PLAYER *player;
    s32 mdlId;
    M769_OBJWORK *work;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    if ((player->motAttr & 0x40000001) && Hu3DMotionShiftIDGet(mdlId) < 0) {
        Hu3DModelAttrSet(mdlId, 0x40000001);
        player->motAttr &= ~0x40000001;
    }
    if (player->unk1A0) {
        if (M769ObjMotEndCheck(obj)) {
            player->unk1A0 = 0;
        }
    }
}

static inline void M769ObjUpdate(OMOBJ *obj)
{
    s32 mdlId;
    M769_OBJWORK *work;
    M769_PLAYER *player;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    player->rot.y = fmodf(player->rot.y, 360);
    player->rot.x = player->rot.z = 0.0f;
    Hu3DModelPosSetV(mdlId, &player->pos);
    Hu3DModelRotSetV(mdlId, &player->rot);
    work->time++;
}

void fn_1_9E18(OMOBJ *obj)
{
    s32 mdlId;
    M769_OBJWORK *work;
    M769_PLAYER *player;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    player->rot.y = fmodf(player->rot.y, 360);
    player->rot.x = player->rot.z = 0.0f;
    Hu3DModelPosSetV(mdlId, &player->pos);
    Hu3DModelRotSetV(mdlId, &player->rot);
    work->time++;
}

void fn_1_9EF4(s32 mdlId, char *name, HuVecF *pos, HuVecF *rot)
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

void fn_1_9FA0(OMOBJ *obj) { }

void fn_1_9FA4(OMOBJ *obj)
{
    M769_OBJWORK *work;
    M769_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    if (work->data->kind == 0 && work->no == 0) {
        fn_1_1A4C(mdlId, NULL, 1);
    }
    Hu3DModelAttrSet(mdlId, 0x4000);
    Hu3DModelCameraSet(mdlId, 1);
    Hu3DModelAttrSet(mdlId, 1);
    obj->objFunc = fn_1_A308;
}

static inline s32 M769OnScreen(s32 bit, HuVecF *pos)
{
    HuVecF out;
    Hu3D3Dto2D(pos, bit, &out);
    if (out.y < 0.0) {
        return 0;
    }
    if (out.y > 480.0f) {
        return 0;
    }
    return 1;
}

s32 fn_1_A048(s32 bit, HuVecF *pos)
{
    HuVecF out;
    Hu3D3Dto2D(pos, bit, &out);
    if (out.y < 0.0) {
        return 0;
    }
    if (out.y > 480.0f) {
        return 0;
    }
    return 1;
}

static const HuVecF lbl_1_rodata_29C[5] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.4f, 0.0f }, { 0.0f, -0.4f, 0.0f }, { 0.0f, 1.0f, -1.0f }, { 0.0f, -1.0f, -1.0f } };

static inline s32 M769OnScreenAny(s32 bit, HuVecF *pos, float a, float b)
{
    const HuVecF *ofs;
    s32 num;
    s32 i;
    HuVecF tmp;
    for (ofs = lbl_1_rodata_29C, num = 5, i = 0; i < num; i++, ofs++) {
        tmp.x = pos->x;
        tmp.y = pos->y + ofs->y * a;
        tmp.z = pos->z + ofs->z * b;
        if (M769OnScreen(bit, &tmp)) {
            return 1;
        }
    }
    return 0;
}

s32 fn_1_A0C4(s32 bit, HuVecF *pos, float a, float b)
{
    const HuVecF *ofs;
    s32 num;
    s32 i;
    HuVecF tmp;
    for (ofs = lbl_1_rodata_29C, num = 5, i = 0; i < num; i++, ofs++) {
        tmp.x = pos->x;
        tmp.y = pos->y + ofs->y * a;
        tmp.z = pos->z + ofs->z * b;
        if (M769OnScreen(bit, &tmp)) {
            return 1;
        }
    }
    return 0;
}

u32 fn_1_A1C8(u32 bits, HuVecF *pos, float a, float b)
{
    u32 bit;
    s32 i;
    bit = 1;
    bits &= fn_1_2B30();
    for (i = 0; i < 16; i++, bit <<= 1) {
        if (bit & bits) {
            if (!M769OnScreenAny(bit, pos, a, b)) {
                bits &= ~bit;
            }
        }
    }
    return bits;
}

static inline u32 M769CamBitsVisible(u32 bits, HuVecF *pos, float a, float b)
{
    u32 bit;
    s32 i;
    bit = 1;
    bits &= fn_1_2B30();
    for (i = 0; i < 16; i++, bit <<= 1) {
        if (bit & bits) {
            if (!M769OnScreenAny(bit, pos, a, b)) {
                bits &= ~bit;
            }
        }
    }
    return bits;
}

void fn_1_A308(OMOBJ *obj)
{
    M769_OBJWORK *work;
    M769_PLAYER *player;
    s32 mdlId;
    M769_VISAREA *area;
    HuVecF pos;
    float a;
    float b;
    u32 bits;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    if (!fn_1_11F4(0)) {
        for (area = lbl_1_data_9A0; area->kind >= 0; area++) {
            if (work->data->kind == area->kind && work->no == area->no) {
                Hu3DModelCameraSet(mdlId, 1);
                Hu3DModelAttrReset(mdlId, 1);
                return;
            }
        }
        Hu3DModelAttrSet(mdlId, 1);
        return;
    }
    Hu3DModelAttrReset(mdlId, 1);
    switch (work->mode) {
        case 0:
            work->mode++;
        case 1:
            if (!fn_1_11F4(3)) {
                break;
            }
            Hu3DModelCameraSet(mdlId, 0xFFFF);
            work->mode++;
        case 2:
            if (fn_1_11F4(10)) {
                Hu3DModelCameraSet(mdlId, 1);
                work->mode++;
                break;
            }
            for (area = lbl_1_data_808; area->kind >= 0; area++) {
                if (work->data->kind == area->kind && work->no == area->no) {
                    pos.x = 0.0f;
                    pos.y = (area->y0 + area->y1) / 2;
                    pos.z = (area->z0 + area->z1) / 2;
                    a = (area->y0 - area->y1) / 2;
                    b = (area->z0 - area->z1) / 2;
                    bits = M769CamBitsVisible(0xFFFF, &pos, a, b);
                    Hu3DModelCameraSet(mdlId, bits);
                    break;
                }
            }
            break;
    }
}

void fn_1_A660(OMOBJ *obj)
{
    M769_OBJWORK *work;
    M769_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    Hu3DModelCameraSet(mdlId, 1);
    obj->objFunc = fn_1_A6C0;
}

void fn_1_A6C0(OMOBJ *obj)
{
    M769_OBJWORK *work;
    M769_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    if (fn_1_11F4(0)) {
        Hu3DModelAttrSet(mdlId, 1);
    }
    else {
        Hu3DModelAttrReset(mdlId, 1);
    }
}

void fn_1_A734(OMOBJ *obj)
{
    obj->objFunc = fn_1_A744;
}

void fn_1_A744(OMOBJ *obj) { }

void fn_1_A748(OMOBJ *obj)
{
    static const M769_COLINIT colInit = { { 2, 0x80, 4, 0, 0, NULL, NULL, NULL, 0, { { NULL, NULL, NULL, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 25.0f, 0.0f, 0.0f, 1.0f } } } };
    M769_COL *col;
    M769_OBJWORK *work;
    M769_ITEM *item;
    s32 size;
    s32 i;
    s32 mdlId;
    work = obj->data;
    lbl_1_bss_924 = obj;
    size = 132 * sizeof(M769_ITEM);
    item = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    work->items = item;
    memset(item, 0, size);
    for (i = 0; i < 132; i++, item++) {
        if (i < 128) {
            item->kind = 0;
            mdlId = fn_1_569C(0x930005);
        }
        else {
            item->kind = 1;
            mdlId = fn_1_569C(0x930006);
        }
        item->mdlId = mdlId;
        Hu3DModelLayerSet(mdlId, 5);
        Hu3DModelAttrSet(mdlId, 1);
        col = &item->col;
        *(M769_COLINIT *)col = colInit;
        col->no += i;
        col->user = obj;
        col->owner = obj;
        col->u.actor.hook = (M769_COLHOOK)fn_1_B1C0;
        col->u.actor.pos = &item->pos;
        fn_1_FB6C(col);
    }
    obj->objFunc = fn_1_AB20;
}

static inline void M769ItemSpawn(s32 type, s32 owner, HuVecF *pos)
{
    OMOBJ *obj;
    M769_OBJWORK *work;
    M769_ITEM *item;
    s32 i;
    s32 kind;
    M769_COL *col;
    obj = lbl_1_bss_924;
    work = obj->data;
    item = work->items;
    kind = type;
    if (kind == 2) {
        kind = 0;
    }
    for (i = 0; i < 132; i++, item++) {
        if (item->kind == kind && item->mode == 0) {
            item->mode++;
            item->kind = type;
            item->owner = owner;
            item->pos = *pos;
            Hu3DModelCameraSet(item->mdlId, fn_1_1244(owner));
            if (type != 2) {
                col = &item->col;
                col->flags |= 1;
                col->mask = fn_1_1260(owner) | 0x80;
            }
            break;
        }
    }
}

void fn_1_A894(s32 type, s32 owner, HuVecF *pos)
{
    OMOBJ *obj;
    M769_OBJWORK *work;
    M769_ITEM *item;
    s32 i;
    s32 kind;
    M769_COL *col;
    obj = lbl_1_bss_924;
    work = obj->data;
    item = work->items;
    kind = type;
    if (kind == 2) {
        kind = 0;
    }
    for (i = 0; i < 132; i++, item++) {
        if (item->kind == kind && item->mode == 0) {
            item->mode++;
            item->kind = type;
            item->owner = owner;
            item->pos = *pos;
            Hu3DModelCameraSet(item->mdlId, fn_1_1244(owner));
            if (type != 2) {
                col = &item->col;
                col->flags |= 1;
                col->mask = fn_1_1260(owner) | 0x80;
            }
            break;
        }
    }
}

static inline void M769ScorePos(s32 no, HuVecF *out)
{
    s32 bit;
    CAMLIB_CAM *cam;
    float x0;
    float w;
    float scale;
    float dx;
    HuVecF pos;
    bit = fn_1_1244(no);
    cam = fn_1_2B58(bit);
    x0 = 160.0 * no;
    w = 160.0f;
    scale = w / 640.0;
    fn_1_DD1C(no, &pos.x, &pos.y);
    dx = 1.1111111111111112 * pos.x - (x0 + w / 2);
    pos.x = 288.0 + 576.0f * scale * (dx / w);
    pos.y += 15.0;
    pos.z = 2000.0f;
    Hu3D2Dto3D(&pos, bit, out);
}

void fn_1_A990(s32 no, HuVecF *out)
{
    s32 bit;
    CAMLIB_CAM *cam;
    float x0;
    float w;
    float scale;
    float dx;
    HuVecF pos;
    bit = fn_1_1244(no);
    cam = fn_1_2B58(bit);
    x0 = 160.0 * no;
    w = 160.0f;
    scale = w / 640.0;
    fn_1_DD1C(no, &pos.x, &pos.y);
    dx = 1.1111111111111112 * pos.x - (x0 + w / 2);
    pos.x = 288.0 + 576.0f * scale * (dx / w);
    pos.y += 15.0;
    pos.z = 2000.0f;
    Hu3D2Dto3D(&pos, bit, out);
}

void fn_1_AB20(OMOBJ *obj)
{
    M769_OBJWORK *work;
    M769_ITEM *item;
    s32 i;
    s32 size;
    HuVecF *rot;
    HuVecF pos;
    float scale;
    s32 bit;
    work = obj->data;
    item = work->items;
    size = 40;
    for (i = 0; i < 132; i++, item++) {
        switch (item->mode) {
            case 0:
                break;
            case 1:
                rot = &item->rot;
                rot->x = rot->y = rot->z = 0.0f;
                item->scale = 1.0f;
                item->disp = 1;
                Hu3DModelAttrReset(item->mdlId, 1);
                if (item->kind == 2) {
                    item->mode = 6;
                    item->rot.y = 180.0f;
                    break;
                }
                item->mode++;
            case 2:
                if (!item->hit) {
                    break;
                }
                item->mode++;
                HuAudFXPlay(lbl_1_data_A00[item->owner]);
            case 3:
                item->scale += 0.1;
                item->pos.y += 10.0;
                if (item->scale < 1.5) {
                    break;
                }
                item->mode++;
            case 4:
                item->scale -= 0.15;
                if (item->scale > 1.0) {
                    break;
                }
                item->scale = 1.0f;
                if (item->kind == 0) {
                    item->mode = 6;
                    break;
                }
                item->mode++;
                item->timer = 5;
                item->timer2 = 2;
            case 5:
                if (--item->timer2 > 0) {
                    break;
                }
                item->scale -= 0.05;
                item->timer2 = 8;
                M769ItemSpawn(2, item->owner, &item->pos);
                if (--item->timer > 0) {
                    break;
                }
                goto end;
            case 6:
                item->mode++;
                item->t = 0.0f;
                item->startPos = item->pos;
            case 7:
                item->rot.y += 10.0;
                item->t += 0.05;
                M769ScorePos(item->owner, &item->endPos);
                fn_1_5D88(&item->startPos, &item->endPos, item->t, &item->pos);
                if (item->t < 1.0) {
                    break;
                }
                fn_1_DC48(item->owner, 1);
                HuAudFXPlay(lbl_1_data_A10[item->owner]);
            end:
                item->mode = 0;
                item->disp = 0;
                Hu3DModelAttrSet(item->mdlId, 1);
                if (item->kind == 2) {
                    item->kind = 0;
                }
                break;
        }
        if (item->disp) {
            bit = fn_1_1244(item->owner);
            if (fn_1_1338(bit, &item->pos, size, size, size)) {
                Hu3DModelAttrReset(item->mdlId, 1);
                pos = item->pos;
                if (item->kind == 1) {
                    pos.y -= 15.0;
                }
                Hu3DModelPosSetV(item->mdlId, &pos);
                Hu3DModelRotSetV(item->mdlId, &item->rot);
                scale = 0.5 * item->scale;
                Hu3DModelScaleSet(item->mdlId, scale, scale, scale);
            }
            else {
                Hu3DModelAttrSet(item->mdlId, 1);
            }
        }
    }
}

float lbl_1_data_A40[5] = { 2.0f, 1.0f, 1.0f, 1.0f, 0.0f };

s32 fn_1_B1C0(M769_COL *col, M769_COL *other)
{
    OMOBJ *obj;
    M769_OBJWORK *work;
    M769_ITEM *item;
    obj = col->user;
    work = obj->data;
    item = work->items;
    item += col->no;
    item->hit = 1;
    col->flags &= ~1;
    return 1;
}

static inline void M769TreePosSet(OMOBJ *obj)
{
    HSF_OBJECT *hsfObj;
    s32 mdlId;
    HuVecF *pos;
    s32 i;
    s32 j;
    M769_OBJWORK *work;
    float maxTime;
    float t;
    work = obj->data;
    mdlId = obj->mdlId[0];
    Hu3DModelAttrReset(mdlId, 0x40000002);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    maxTime = Hu3DMotionMaxTimeGet(mdlId);
    for (i = 0; i < 4; i++) {
        t = 0.4 + (0.7 - 0.4) * (i / 3.0f);
        Hu3DMotionTimeSet(mdlId, maxTime * t);
        Hu3DMotionCalc(mdlId);
        for (j = 0; j < 13; j++) {
            lbl_1_bss_638[j][i] = -1;
            hsfObj = lbl_1_bss_8DC[j];
            if (hsfObj != NULL) {
                pos = &lbl_1_bss_3C8[j][i];
                pos->x = hsfObj->mesh.curr.pos.x;
                pos->y = 25.0 + hsfObj->mesh.curr.pos.y;
                pos->z = hsfObj->mesh.curr.pos.z;
            }
        }
    }
    Hu3DModelAttrSet(mdlId, 0x40000002);
    Hu3DMotionTimeSet(mdlId, 0.0f);
}

void fn_1_B214(OMOBJ *obj)
{
    HSF_OBJECT *hsfObj;
    s32 mdlId;
    HuVecF *pos;
    s32 i;
    s32 j;
    M769_OBJWORK *work;
    float maxTime;
    float t;
    work = obj->data;
    mdlId = obj->mdlId[0];
    Hu3DModelAttrReset(mdlId, 0x40000002);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    maxTime = Hu3DMotionMaxTimeGet(mdlId);
    for (i = 0; i < 4; i++) {
        t = 0.4 + (0.7 - 0.4) * (i / 3.0f);
        Hu3DMotionTimeSet(mdlId, maxTime * t);
        Hu3DMotionCalc(mdlId);
        for (j = 0; j < 13; j++) {
            lbl_1_bss_638[j][i] = -1;
            hsfObj = lbl_1_bss_8DC[j];
            if (hsfObj != NULL) {
                pos = &lbl_1_bss_3C8[j][i];
                pos->x = hsfObj->mesh.curr.pos.x;
                pos->y = 25.0 + hsfObj->mesh.curr.pos.y;
                pos->z = hsfObj->mesh.curr.pos.z;
            }
        }
    }
    Hu3DModelAttrSet(mdlId, 0x40000002);
    Hu3DMotionTimeSet(mdlId, 0.0f);
}

void fn_1_B3E0(OMOBJ *obj)
{
    M769_OBJWORK *work;
    s32 col;
    s32 row;
    s32 owner;
    s32 kind;
    s32 count;
    s32 max;
    s32 n;
    s32 limit;
    work = obj->data;
    for (col = 0; col < 4; col++) {
        lbl_1_bss_638[0][col] = -2;
    }
    for (row = 7; row < 13; row++) {
        lbl_1_bss_638[row][3] = -2;
    }
    row = 0;
    count = 0;
    max = 10;
    for (n = 1; n < 4; n++) {
        row = fn_1_C994(row, (s32)(2.0 * M769_RANDF()));
        for (col = 0; col < 4; col++) {
            if (lbl_1_bss_638[row][col] == -1) {
                kind = (count == max) ? 1 : 0;
                for (owner = 0; owner < 4; owner++) {
                    M769ItemSpawn(kind, owner, &lbl_1_bss_3C8[row][col]);
                    lbl_1_bss_638[row][col] = kind;
                    if (row == 4) {
                        lbl_1_bss_638[5][col] = -2;
                    }
                    if (row == 5) {
                        lbl_1_bss_638[4][col] = -2;
                    }
                }
                count++;
            }
        }
    }
    kind = 0;
    limit = 32;
    limit -= 5;
    count--;
    while (count < limit) {
        row = (s32)(12.0 * M769_RANDF()) + 1;
        col = (s32)(4.0 * M769_RANDF());
        if (lbl_1_bss_638[row][col] == -1) {
            for (owner = 0; owner < 4; owner++) {
                M769ItemSpawn(kind, owner, &lbl_1_bss_3C8[row][col]);
                lbl_1_bss_638[row][col] = kind;
                if (row == 4) {
                    lbl_1_bss_638[5][col] = -2;
                }
                if (row == 5) {
                    lbl_1_bss_638[4][col] = -2;
                }
            }
            count++;
        }
    }
}

void fn_1_B90C(OMOBJ *obj)
{
    M769_OBJWORK *work;
    s32 mdlId;
    s32 i;
    HSF_OBJECT *hsfObj;
    HuVecF *pos;
    char name[8];
    work = obj->data;
    mdlId = obj->mdlId[0];
    lbl_1_bss_920 = 0;
    lbl_1_bss_91C = 0;
    lbl_1_bss_918 = 3600.0f;
    lbl_1_bss_914 = 0;
    lbl_1_bss_910 = 0;
    for (i = 0; i < 13; i++) {
        sprintf(name, "null%c", 'A' + i);
        hsfObj = Hu3DModelObjPtrGet(mdlId, name);
        lbl_1_bss_8DC[i] = hsfObj;
        if (hsfObj != NULL) {
            pos = &lbl_1_bss_840[i];
            pos->x = hsfObj->mesh.curr.pos.x;
            pos->y = hsfObj->mesh.curr.pos.y;
            pos->z = hsfObj->mesh.curr.pos.z;
            lbl_1_bss_7A4[i] = *pos;
        }
    }
    Hu3DModelAttrReset(mdlId, 0x40000002);
    Hu3DMotionTimeSet(mdlId, Hu3DMotionMaxTimeGet(mdlId));
    Hu3DMotionCalc(mdlId);
    for (i = 0; i < 13; i++) {
        hsfObj = lbl_1_bss_8DC[i];
        if (hsfObj != NULL) {
            pos = &lbl_1_bss_708[i];
            pos->x = hsfObj->mesh.curr.pos.x;
            pos->y = hsfObj->mesh.curr.pos.y;
            pos->z = hsfObj->mesh.curr.pos.z;
        }
    }
    Hu3DModelAttrSet(mdlId, 0x40000002);
    Hu3DMotionTimeSet(mdlId, 0.0f);
    M769TreePosSet(obj);
    fn_1_B3E0(obj);
    obj->objFunc = fn_1_BCA4;
}

HuVecF lbl_1_data_A5C = { 0.0f, 2680.0f, -500.0f };
HuVecF lbl_1_data_A68 = { 0.0f, 2680.0f, -400.0f };
s32 lbl_1_data_A74[13] = { 1, 3, 5, 7, 9, 9, 11 };
s32 lbl_1_data_AA8[14] = { 2, 4, 6, 8, 10, 10, 12 };

void fn_1_BCA4(OMOBJ *obj)
{
    HSF_OBJECT *hsfObj;
    HuVecF *pos;
    s32 mdlId;
    M769_OBJWORK *work;
    s32 i;
    float speed;
    float time;
    work = obj->data;
    mdlId = obj->mdlId[0];
    lbl_1_bss_914 = lbl_1_bss_910;
    switch (work->mode) {
        case 0:
            work->mode++;
            Hu3DModelAttrSet(mdlId, 0x40000002);
            Hu3DMotionTimeSet(mdlId, 0.0f);
        case 1:
            if (!fn_1_11F4(1)) {
                break;
            }
            Hu3DModelAttrReset(mdlId, 0x40000002);
            work->mode++;
        case 2:
            speed = 4.0f;
            Hu3DMotionSpeedSet(mdlId, speed);
            hsfObj = lbl_1_bss_8DC[0];
            if (hsfObj != NULL) {
                pos = &lbl_1_bss_840[0];
                pos->x = hsfObj->mesh.curr.pos.x;
                pos->y = hsfObj->mesh.curr.pos.y;
                pos->z = hsfObj->mesh.curr.pos.z;
            }
            if (Hu3DMotionEndCheck(mdlId)) {
                lbl_1_bss_91C = 1;
            }
            if (!fn_1_11F4(2)) {
                break;
            }
            Hu3DModelAttrSet(mdlId, 0x40000002);
            Hu3DMotionTimeSet(mdlId, 0.0f);
            lbl_1_bss_91C = 0;
            work->mode++;
        case 3:
            if (MgSeqModeGet() != 5) {
                break;
            }
            work->mode++;
            Hu3DModelAttrReset(mdlId, 0x40000002);
        case 4:
            speed = lbl_1_data_A40[lbl_1_bss_920];
            Hu3DMotionSpeedSet(mdlId, speed);
            for (i = 0; i < 13; i++) {
                hsfObj = lbl_1_bss_8DC[i];
                if (hsfObj != NULL) {
                    pos = &lbl_1_bss_840[i];
                    pos->x = hsfObj->mesh.curr.pos.x;
                    pos->y = hsfObj->mesh.curr.pos.y;
                    pos->z = hsfObj->mesh.curr.pos.z;
                }
            }
            speed = lbl_1_data_A40[lbl_1_bss_920];
            if (speed <= 0.0) {
                lbl_1_bss_918 = 0.0f;
            }
            else {
                time = Hu3DMotionTimeGet(mdlId);
                lbl_1_bss_918 = (Hu3DMotionMaxTimeGet(mdlId) - time) / speed;
            }
            if (Hu3DMotionEndCheck(mdlId)) {
                lbl_1_bss_91C = 1;
                if (lbl_1_bss_914) {
                    work->mode++;
                }
                else {
                    Hu3DMotionTimeSet(mdlId, 0.0f);
                }
            }
            else {
                lbl_1_bss_91C = 0;
            }
            break;
    }
}

void fn_1_BFFC(OMOBJ *obj)
{
    M769_OBJWORK *work;
    M769_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    work->mdlId = mdlId;
    player->pos = lbl_1_data_A5C;
    player->camBit = 1;
    Hu3DModelCameraSet(mdlId, player->camBit);
    fn_1_9B1C(obj, 0);
    obj->objFunc = fn_1_C0A0;
}

void fn_1_C0A0(OMOBJ *obj)
{
    M769_OBJWORK *work;
    M769_PLAYER *player;
    work = obj->data;
    player = &work->player;
    fn_1_9508(player);
    fn_1_8A3C(player);
    switch (work->mode) {
        case 0:
            work->mode++;
            player->mode = 0;
        case 1:
            if (fn_1_C298(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 2:
            if (fn_1_C52C(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
        case 3:
            if (fn_1_C574(player)) {
                work->mode++;
                player->mode = 0;
            }
            break;
    }
    fn_1_C6D0(obj);
    PSVECAdd(&player->pos, &player->vel, &player->pos);
    fn_1_C1C4(obj);
}

void fn_1_C1C4(OMOBJ *obj)
{
    M769_OBJWORK *work;
    s32 i;
    work = obj->data;
    i = (s32)work;
    M769ObjUpdate(obj);
}

s32 fn_1_C298(M769_PLAYER *player)
{
    M769_OBJWORK *work;
    s32 ret;
    float size;
    HuVecF target;
    work = (M769_OBJWORK *)player;
    ret = 0;
    size = 250.0f;
    switch (player->mode) {
        case 0:
            player->mode++;
            player->time = 0;
        case 1:
            if (++player->time < 48) {
                break;
            }
            player->mode++;
            fn_1_C928(0, &target, 0);
            player->time = fn_1_5DE0(&player->pos, &target, 0.5448139f, 500.0f, &player->vel);
            player->unk1A4 = 1;
            fn_1_8A58(player, 2, 1.0f);
            fn_1_4D48(0x36C, &player->pos);
        case 2:
            player->vel.y -= 0.5448138888888889;
            if (player->time == 5) {
                fn_1_8A58(player, 3, 1.0f);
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
            HuAudFXPlay(0x72B);
        case 3:
            player->mode++;
            player->time = 0;
            fn_1_120C(1);
        case 4:
            if (!fn_1_C820(0, &player->pos) && fn_1_1338(player->camBit, &player->pos, size, size, size)) {
                break;
            }
            player->mode++;
            player->time = 0;
            Hu3DModelAttrSet(work->mdlId, 1);
            fn_1_120C(2);
            fn_1_120C(4);
        case 5:
            if (MgSeqModeGet() != 5) {
                break;
            }
            player->mode++;
            player->time = 0;
        default:
            ret = 1;
    }
    return ret;
}

s32 fn_1_C52C(M769_PLAYER *player)
{
    M769_OBJWORK *work;
    s32 ret;
    work = (M769_OBJWORK *)player;
    ret = 0;
    if (MgSeqModeGet() != 5) {
        ret = 1;
    }
    return ret;
}

s32 fn_1_C574(M769_PLAYER *player)
{
    M769_OBJWORK *work;
    s32 ret;
    work = (M769_OBJWORK *)player;
    ret = 0;
    switch (player->mode) {
        case 0:
            player->mode++;
        case 1:
            if (!fn_1_11F4(10)) {
                break;
            }
            player->pos = lbl_1_data_A68;
            Hu3DModelAttrReset(work->mdlId, 1);
            fn_1_8A58(player, 0, 1.0f);
            player->mode++;
        case 2:
            if (MgSeqModeGet() != 8) {
                break;
            }
            if (!fn_1_1770()) {
                break;
            }
            fn_1_8A58(player, 4, 1.0f);
            player->mode++;
            player->time = 0;
        case 3:
            if (++player->time < 78) {
                break;
            }
            player->mode++;
            player->time = 0;
            fn_1_4D48(0x32D, &player->pos);
        default:
            ret = 1;
    }
    return ret;
}

void fn_1_C6D0(OMOBJ *obj)
{
    M769_OBJWORK *work;
    M769_PLAYER *player;
    work = obj->data;
    player = &work->player;
    if (player->motReq != -1) {
        fn_1_9B1C(obj, player->motReq);
        Hu3DMotionSpeedSet(obj->mdlId[0], player->motSpeed);
    }
}

void fn_1_C738(OMOBJ *obj)
{
    M769_OBJWORK *work;
    M769_PLAYER *player;
    s32 mdlId;
    work = obj->data;
    player = &work->player;
    mdlId = obj->mdlId[0];
    fn_1_953C(player, mdlId);
    M769ObjUpdate(obj);
}

s32 fn_1_C820(s32 no, HuVecF *pos)
{
    if (no < 13) {
        if (pos != NULL) {
            *pos = lbl_1_bss_840[no];
        }
        if (no >= 7) {
            lbl_1_bss_910 = 1;
        }
        if (lbl_1_bss_920 < 1 && no >= 1) {
            lbl_1_bss_920 = 1;
        }
        if (lbl_1_bss_920 < 2 && no >= 3) {
            lbl_1_bss_920 = 2;
        }
        if (lbl_1_bss_920 < 3 && no >= 7) {
            lbl_1_bss_920 = 3;
        }
    }
    return lbl_1_bss_91C;
}

s32 fn_1_C908(void)
{
    return lbl_1_bss_914;
}

float fn_1_C918(void)
{
    return lbl_1_bss_918;
}

void fn_1_C928(s32 no, HuVecF *a, HuVecF *b)
{
    if (a != NULL) {
        *a = lbl_1_bss_7A4[no];
    }
    if (b != NULL) {
        *b = lbl_1_bss_708[no];
    }
}

s32 fn_1_C994(s32 row, s32 side)
{
    if (side == 0) {
        return lbl_1_data_A74[row];
    }
    else {
        return lbl_1_data_AA8[row];
    }
}

void fn_1_C9CC(OMOBJMAN *objman)
{
    OMOBJ *obj;
    s32 *work;
    lbl_1_bss_B34 = objman;
    obj = omAddObjEx(lbl_1_bss_B34, 16, 8, 0, -1, fn_1_CA80);
    lbl_1_bss_B30 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, 4, HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, 4);
    fn_1_CA84(obj);
    fn_1_CD78(obj);
}

void fn_1_CA7C(OMOBJ *obj) { }

void fn_1_CA80(OMOBJ *obj) { }
