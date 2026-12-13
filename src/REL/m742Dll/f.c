#include "REL/nomath.h"
#include "REL/m742Dll.h"

/* Sprite gauge: three sprites whose x scale follows a value (f.c) */
typedef struct M742GaugePos_s {
    float x;
    float y;
    float unk8;
} M742_GAUGEPOS;

typedef struct M742Gauge_s {
    s32 unk0;
    s32 unk4;
    float scale;
    s32 grpId;
    s32 width;
    M742_GAUGEPOS pos[3];
} M742_GAUGE;

void fn_1_FBBC(OMOBJ *obj);
void fn_1_FBF8(OMOBJ *obj);
void fn_1_FC20(OMOBJ *obj);
void fn_1_FDDC(OMOBJ *obj);

extern OMOBJ *lbl_1_bss_FB8;

void fn_1_FB30(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M742_GAUGE *work;
    obj = omAddObjEx(objman, 20, 0, 0, -1, fn_1_FBBC);
    lbl_1_bss_FB8 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M742_GAUGE), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M742_GAUGE));
}

void fn_1_FBB8(void)
{
}

void fn_1_FBBC(OMOBJ *obj)
{
    fn_1_FC20(obj);
    obj->objFunc = fn_1_FBF8;
}

void fn_1_FBF8(OMOBJ *obj)
{
    fn_1_FDDC(obj);
}

void fn_1_FC20(OMOBJ *obj)
{
    M742_GAUGE *data;
    s32 grpId;
    s32 prio;
    s32 attr;
    ANIMDATA *anim;
    M742_GAUGE *work;
    M742_GAUGEPOS *pos;
    data = obj->data;
    work = data;
    work->scale = 0.0f;
    grpId = HuSprGrpCreate(3);
    work->grpId = grpId;
    HuSprGrpPosSet(grpId, 288.0f, 0.0f);
    prio = 200;
    attr = 0;
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x780015, HU_MEMNUM_OVL, HEAP_MODEL));
    work->width = anim->pat->sizeX;
    HuSprGrpMemberSet(grpId, 0, HuSprCreate(anim, prio + 1, attr));
    pos = &work->pos[0];
    pos->x = 0.0f;
    pos->y = 240.0f;
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x780016, HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprGrpMemberSet(grpId, 1, HuSprCreate(anim, prio, attr));
    pos = &work->pos[1];
    pos->x = -8.0f;
    pos->y = 360.0f;
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x780017, HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprGrpMemberSet(grpId, 2, HuSprCreate(anim, prio, attr));
    pos = &work->pos[2];
    pos->x = 8.0f;
    pos->y = 360.0f;
    obj->objFunc = fn_1_FDDC;
}

void fn_1_FDDC(OMOBJ *obj)
{
    M742_GAUGE *data;
    M742_GAUGE *work;
    M742_GAUGEPOS *pos;
    s32 grpId;
    s32 i;
    data = obj->data;
    work = data;
    grpId = work->grpId;
    for (i = 0; i < 3; i++) {
        if (0.0 == work->scale) {
            HuSprAttrSet(grpId, i, 4);
        }
        else {
            HuSprAttrReset(grpId, i, 4);
            pos = &work->pos[i];
            HuSprPosSet(grpId, i, pos->x, pos->y);
            HuSprScaleSet(grpId, i, work->scale, 1.0f);
        }
    }
}

s32 fn_1_FEA4(void)
{
    s32 width;
    OMOBJ *obj;
    M742_GAUGE *data;
    M742_GAUGE *work;
    width = 0;
    obj = lbl_1_bss_FB8;
    if (obj != NULL) {
        data = obj->data;
        work = data;
        width = work->width;
    }
    return width;
}

float fn_1_FEFC(float scale)
{
    OMOBJ *obj;
    M742_GAUGE *data;
    M742_GAUGE *work;
    obj = lbl_1_bss_FB8;
    data = obj->data;
    work = data;
    work->scale = scale;
    return work->width * scale;
}

void fn_1_FF64(s32 no, HuVecF *p)
{
    OMOBJ *obj;
    M742_GAUGE *data;
    M742_GAUGE *work;
    M742_GAUGEPOS *pos;
    float t;
    obj = lbl_1_bss_FB8;
    data = obj->data;
    work = data;
    pos = &work->pos[no + 1];
    t = (p->z - 2500.0) / -7900.0;
    pos->y = 360.0f + -240.0f * t;
}
