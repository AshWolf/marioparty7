#include "REL/m737DLL.h"

/* sub2.cpp: 2D sprites drawn in one sprite-group function, sorted by priority, with a global fade. */

M737_EASE lbl_1_bss_A78;
M737_DTORLINK lbl_1_bss_A8C;
M737_VECTOR lbl_1_bss_A98; /* vector<M737_SPR2D *> */
M737_SPRMAN *lbl_1_bss_AA4;
s32 lbl_1_bss_AA8;
s8 lbl_1_bss_AAC;

const GXColor lbl_1_rodata_B0C = { 0xFF, 0xFF, 0xFF, 0xFF };
const GXVtxDescList lbl_1_rodata_B20[3] = {
    { GX_VA_POS, GX_DIRECT },
    { GX_VA_TEX0, GX_DIRECT },
    { GX_VA_NULL, GX_NONE },
};
const GXVtxAttrFmtList lbl_1_rodata_B38[3] = {
    { GX_VA_POS, GX_POS_XY, GX_F32, 0 },
    { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 },
    { GX_VA_NULL, GX_POS_XY, GX_U8, 0 },
};
const GXColor lbl_1_rodata_B68 = { 0, 0, 0, 0 };

M737_PTMF lbl_1_data_C90 = { 0, -1, fn_1_2D598 };
M737_PTMF lbl_1_data_C9C = { 0, -1, fn_1_2D714 };
void *lbl_1_data_CA8[4] = { NULL, NULL, fn_1_2C9E4, fn_1_2CA84 };

#define M737_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)

#define M737_SWAP(a, b)   \
    do {                  \
        void *t_ = *(a);  \
        *(a) = *(b);      \
        *(b) = t_;        \
    } while (0)

static inline M737_SPR2D **M737_SprBegin(void)
{
    return (M737_SPR2D **)lbl_1_bss_A98.data;
}

static inline M737_SPR2D **M737_SprEnd(void)
{
    return (M737_SPR2D **)lbl_1_bss_A98.data + lbl_1_bss_A98.size;
}

static inline void M737_SprManInit(M737_SPRMAN *man)
{
    lbl_1_bss_AA4 = man;
    fn_1_21CB4(&man->listener, 0x3EB);
    man->listener.vtbl = lbl_1_data_CA8;
    man->grp = HuSprGrpCreate(1);
    HuSprGrpMemberSet(man->grp, 0, HuSprFuncCreate((HUSPR_FUNC)fn_1_2CB9C, 99));
    fn_1_169B8();
    lbl_1_bss_A98.size = 0;
    fn_1_2D4D4(0.0f, 0.0f);
}

M737_SPRMAN *fn_1_2C938(M737_SPRMAN *man)
{
    M737_SprManInit(man);
    return man;
}

M737_SPRMAN *fn_1_2C9E4(M737_SPRMAN *man, s16 del)
{
    if (man) {
        M737_VECTOR *vec;
        man->listener.vtbl = lbl_1_data_CA8;
        vec = &lbl_1_bss_A98;
        fn_1_2DCAC(vec);
        HuSprGrpKill(man->grp);
        fn_1_16A38();
        fn_1_21D90(&man->listener, 0);
        if (man) {
            lbl_1_bss_AA4 = NULL;
        }
        if (del > 0) {
            fn_1_1812C(man);
        }
    }
    return man;
}

/* Fades: the global one and each sprite's. */
void fn_1_2CA84(M737_SPRMAN *man)
{
    M737_SPR2D **it;
    M737_SPR2D **end;
    M737_PTMF func;

    fn_1_2DBCC(&lbl_1_bss_A78);
    func = lbl_1_data_C90;
    end = M737_SprEnd();
    for (it = M737_SprBegin(); it != end; it++) {
        M737_CALLPTMF1(func, *it);
    }
}

/* The sprite group's function: sorts the sprites by priority and draws them. */
void fn_1_2CB9C(HUSPRITE *sp)
{
    float cur = lbl_1_bss_A78.cur;
    float *pc = &cur;

    if (*pc > 0.0f && lbl_1_bss_A98.size != 0) {
        M737_SPR2D **it;
        M737_SPR2D **end;
        M737_PTMF func;
        fn_1_2DF28(M737_SprBegin(), M737_SprEnd(), fn_1_2D5C4);
        fn_1_2D5E4();
        func = lbl_1_data_C9C;
        end = M737_SprEnd();
        for (it = M737_SprBegin(); it != end; it++) {
            M737_CALLPTMF1(func, *it);
        }
    }
}

/* A sprite of the image dataNum, at priority prio. */
M737_SPR2D *fn_1_2CD48(M737_SPR2D *spr, u32 dataNum, s32 prio)
{
    spr->prio = prio;
    spr->sx = 1.0f;
    spr->sy = 1.0f;
    spr->color = lbl_1_rodata_B0C;
    fn_1_2DB54(&spr->fade, 1.0f, 0);
    fn_1_2D008(spr);
    fn_1_2D288(spr, dataNum, 1);
    return spr;
}

/* A plain w by h rectangle of color. */
M737_SPR2D *fn_1_2CDFC(M737_SPR2D *spr, GXColor *color, float w, float h, s32 prio)
{
    spr->dataNum = -1;
    spr->prio = prio;
    spr->bmpNum = 0;
    spr->bmpNo = 0;
    spr->u0 = 0.0f;
    spr->u1 = 1.0f;
    spr->v0 = 0.0f;
    spr->v1 = 1.0f;
    spr->w = w;
    spr->h = h;
    spr->sx = 1.0f;
    spr->sy = 1.0f;
    spr->color.r = color->r;
    spr->color.g = color->g;
    spr->color.b = color->b;
    spr->color.a = color->a;
    fn_1_2DB54(&spr->fade, 1.0f, 0);
    fn_1_2D008(spr);
    return spr;
}

/* Copy constructor. */
M737_SPR2D *fn_1_2CF10(M737_SPR2D *spr, M737_SPR2D *src)
{
    spr->dataNum = src->dataNum;
    spr->prio = src->prio;
    spr->bmpNum = src->bmpNum;
    spr->bmpNo = src->bmpNo;
    spr->u0 = src->u0;
    spr->u1 = src->u1;
    spr->v0 = src->v0;
    spr->v1 = src->v1;
    spr->w = src->w;
    spr->h = src->h;
    spr->x = src->x;
    spr->y = src->y;
    spr->sx = src->sx;
    spr->sy = src->sy;
    spr->color.r = src->color.r;
    spr->color.g = src->color.g;
    spr->color.b = src->color.b;
    spr->color.a = src->color.a;
    spr->fade.max = src->fade.max;
    spr->fade.count = src->fade.count;
    spr->fade.cur = src->fade.cur;
    spr->fade.from = src->fade.from;
    spr->fade.to = src->fade.to;
    fn_1_2D008(spr);
    return spr;
}

/* Adds the sprite to the manager's list, making the manager on first use. */
void fn_1_2D008(M737_SPR2D *spr)
{
    if (lbl_1_bss_AA4 == NULL) {
        M737_SPRMAN *man = fn_1_1802C(sizeof(M737_SPRMAN));
        if (man) {
            M737_SprManInit(man);
        }
    }
    fn_1_54BC(&lbl_1_bss_A98, (u32 *)M737_SprEnd(), 1, (u32 *)&spr);
}

M737_SPR2D *fn_1_2D124(M737_SPR2D *spr, s16 del)
{
    if (spr) {
        M737_SPR2D **end = M737_SprEnd();
        M737_SPR2D **last = M737_SprEnd();
        M737_SPR2D **it = M737_SprBegin();
        M737_SPR2D **newEnd;
        while (it != last && *it != spr) {
            it++;
        }
        if (it == last) {
            newEnd = it;
        }
        else {
            newEnd = fn_1_2DEB0(it + 1, last, it, &spr);
        }
        fn_1_2E6FC(&lbl_1_bss_A98, newEnd, end);
        if (del > 0) {
            fn_1_1812C(spr);
        }
    }
    return spr;
}

float fn_1_2D258(M737_SPR2D *spr)
{
    return spr->w * spr->sx;
}

float fn_1_2D268(M737_SPR2D *spr)
{
    return spr->h * spr->sy;
}

float fn_1_2D278(M737_SPR2D *spr)
{
    return spr->fade.cur;
}

s32 fn_1_2D280(M737_SPR2D *spr)
{
    return spr->bmpNum;
}

/* Sets the image; with setSize the sprite takes the first bitmap's size. */
void fn_1_2D288(M737_SPR2D *spr, u32 dataNum, u8 setSize)
{
    spr->dataNum = dataNum;
    spr->bmpNum = fn_1_16BC4(dataNum)->bmpNum;
    spr->bmpNo = 0;
    spr->u0 = 0.0f;
    spr->u1 = 1.0f;
    spr->v0 = 0.0f;
    spr->v1 = 1.0f;
    if (setSize) {
        spr->w = fn_1_16BC4(dataNum)->bmp->sizeX;
        spr->h = fn_1_16BC4(dataNum)->bmp->sizeY;
    }
}

void fn_1_2D398(M737_SPR2D *spr, s32 bmpNo)
{
    spr->bmpNo = bmpNo;
}

void fn_1_2D3A0(M737_SPR2D *spr, float u0, float u1, float v0, float v1)
{
    spr->u0 = u0;
    spr->u1 = u1;
    spr->v0 = v0;
    spr->v1 = v1;
}

void fn_1_2D3B4(M737_SPR2D *spr, GXColor *color)
{
    spr->color.r = color->r;
    spr->color.g = color->g;
    spr->color.b = color->b;
    spr->color.a = color->a;
}

void fn_1_2D3D8(M737_SPR2D *spr, u8 r, u8 g, u8 b, u8 a)
{
    spr->color.r = r;
    spr->color.g = g;
    spr->color.b = b;
    spr->color.a = a;
}

void fn_1_2D3EC(M737_SPR2D *spr, float x, float y)
{
    spr->x = x;
    spr->y = y;
}

void fn_1_2D3F8(M737_SPR2D *spr, float w, float h)
{
    spr->w = w;
    spr->h = h;
}

void fn_1_2D404(M737_SPR2D *spr, float scale)
{
    spr->sx = scale;
    spr->sy = scale;
}

void fn_1_2D410(M737_SPR2D *spr, float sx, float sy)
{
    spr->sx = sx;
    spr->sy = sy;
}

static inline float M737_Clamp01(float v)
{
    float c;
    if (v < 0.0f) {
        c = 0.0f;
    }
    else if (v > 1.0f) {
        c = 1.0f;
    }
    else {
        c = v;
    }
    return c;
}

/* Fades the sprite to alpha (0 to 1) over sec seconds. */
void fn_1_2D41C(M737_SPR2D *spr, float alpha, float sec)
{
    float a;
    if (alpha < 0.0f) {
        a = 0.0f;
    }
    else if (alpha > 1.0f) {
        a = 1.0f;
    }
    else {
        a = alpha;
    }
    fn_1_2DB54(&spr->fade, a, fn_1_1174C(sec));
}

/* Fades every sprite to alpha over sec seconds. */
void fn_1_2D4D4(float alpha, float sec)
{
    float a;
    if (alpha < 0.0f) {
        a = 0.0f;
    }
    else if (alpha > 1.0f) {
        a = 1.0f;
    }
    else {
        a = alpha;
    }
    fn_1_2DB54(&lbl_1_bss_A78, a, fn_1_1174C(sec));
}

float fn_1_2D588(void)
{
    return lbl_1_bss_A78.cur;
}

void fn_1_2D598(M737_SPR2D *spr)
{
    fn_1_2DBCC(&spr->fade);
}

BOOL fn_1_2D5C4(M737_SPR2D *a, M737_SPR2D *b)
{
    return a->prio > b->prio;
}

/* The GX state for the sprites: screen space, texture times color. */
void fn_1_2D5E4(void)
{
    Mtx m;
    MtxPtr pm;

    PSMTXIdentity(m);
    pm = m;
    GXLoadPosMtxImm(pm, GX_PNMTX0);
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)lbl_1_rodata_B20);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)lbl_1_rodata_B38);
}

void fn_1_2D714(M737_SPR2D *spr)
{
    GXColor color;
    float gfade;
    float fade;
    float hw;
    float hh;
    float x0;
    float x1;
    float y0;
    float y1;

    if (spr->sx == 0.0f || spr->sy == 0.0f) {
        return;
    }
    {
        float cur = spr->fade.cur;
        if (cur <= 0.0 || spr->color.a == 0) {
            return;
        }
    }
    color = lbl_1_rodata_B68;
    color.r = spr->color.r;
    color.g = spr->color.g;
    color.b = spr->color.b;
    gfade = lbl_1_bss_A78.cur;
    fade = spr->fade.cur;
    color.a = spr->color.a * fade * gfade;
    GXSetTevColor(GX_TEVREG0, color);
    if (spr->bmpNum > 0) {
        fn_1_16CA0(spr->dataNum, spr->bmpNo, 0, 0, 0);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    }
    else {
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
    }
    hw = 0.5 * (spr->w * spr->sx);
    hh = 0.5 * (spr->h * spr->sy);
    x0 = spr->x - hw;
    x1 = spr->x + hw;
    y0 = spr->y - hh;
    y1 = spr->y + hh;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition2f32(x0, y0);
    GXTexCoord2f32(spr->u0, spr->v0);
    GXPosition2f32(x1, y0);
    GXTexCoord2f32(spr->u1, spr->v0);
    GXPosition2f32(x1, y1);
    GXTexCoord2f32(spr->u1, spr->v1);
    GXPosition2f32(x0, y1);
    GXTexCoord2f32(spr->u0, spr->v1);
}

void *fn_1_2DAF8(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_AA4 = NULL;
        if (del > 0) {
            fn_1_1812C(obj);
        }
    }
    return obj;
}

/* The ease (m708 had these in its game as fn_1_D44 and fn_1_D88). */
void fn_1_2DB98(M737_EASE *ease, float from, float to, s32 num);

void fn_1_2DB54(M737_EASE *ease, float to, s32 num)
{
    fn_1_2DB98(ease, ease->cur, to, num);
}

void fn_1_2DB98(M737_EASE *ease, float from, float to, s32 num)
{
    ease->max = num;
    ease->count = 0;
    if (num == 0) {
        ease->cur = to;
        ease->from = to;
        ease->to = to;
    }
    else {
        ease->cur = from;
        ease->from = from;
        ease->to = to;
    }
}

float fn_1_2DBCC(M737_EASE *ease)
{
    float cur = ease->cur;
    if (ease->count <= ease->max) {
        double t = (double)++ease->count / (double)(ease->max + 1);
        cur = ease->from * (1.0 - t) + ease->to * t;
        ease->cur = cur;
    }
    return cur;
}

/* Deletes every sprite in vec. */
void fn_1_2DCAC(M737_VECTOR *vec)
{
    M737_SPR2D **it = (M737_SPR2D **)vec->data;
    M737_SPR2D **stop = (M737_SPR2D **)vec->data + vec->size;

    while (it != stop) {
        M737_SPR2D *spr = *it++;
        if (spr) {
            M737_SPR2D **end = M737_SprEnd();
            M737_SPR2D **last = M737_SprEnd();
            M737_SPR2D **f = M737_SprBegin();
            M737_SPR2D **newEnd;
            while (f != last && *f != spr) {
                f++;
            }
            if (f == last) {
                newEnd = f;
            }
            else {
                newEnd = fn_1_2DEB0(f + 1, last, f, &spr);
            }
            if (newEnd != end) {
                M737_SPR2D **realEnd = M737_SprEnd();
                if (realEnd - end) {
                    fn_1_2DEE4(end, realEnd, newEnd);
                }
                lbl_1_bss_A98.size -= end - newEnd;
            }
            fn_1_1812C(spr);
        }
    }
    vec->size = 0;
}

/* remove_copy(first, last, out, *value) */
M737_SPR2D **fn_1_2DEB0(M737_SPR2D **first, M737_SPR2D **last, M737_SPR2D **out, M737_SPR2D **value)
{
    for (; first != last; first++) {
        if (*first != *value) {
            *out++ = *first;
        }
    }
    return out;
}

/* copy(first, last, out) */
M737_SPR2D **fn_1_2DEE4(M737_SPR2D **first, M737_SPR2D **last, M737_SPR2D **out)
{
    while (first < last) {
        *out++ = *first++;
    }
    return out;
}

/* std::sort: quicksort with a jittered median of three, selection sort below 21. */
void fn_1_2DF28(M737_SPR2D **first, M737_SPR2D **last, M737_SPRLESS less)
{
    M737_SPR2D **a;
    M737_SPR2D **b;
    M737_SPR2D **pivot;
    M737_SPR2D **i;
    M737_SPR2D **j;
    s32 n;

    while (TRUE) {
        n = last - first;
        if (n <= 1) {
            return;
        }
        if (n <= 20) {
            fn_1_2E428(first, last, less);
            return;
        }
        if (!lbl_1_bss_AAC) {
            lbl_1_bss_AA8 = -4;
            lbl_1_bss_AAC = 1;
        }
        a = first + (n / 4 + lbl_1_bss_AA8 % 5);
        if (++lbl_1_bss_AA8 >= 5) {
            lbl_1_bss_AA8 = -4;
        }
        b = first + ((n * 3) / 4 + lbl_1_bss_AA8 % 5);
        if (++lbl_1_bss_AA8 >= 5) {
            lbl_1_bss_AA8 = -4;
        }
        pivot = last - 1;
        fn_1_2E308(a, b, pivot, less);
        i = first;
        j = pivot;
        while (less(*i, *pivot)) {
            i++;
        }
        while (--j != i && !less(*j, *pivot)) { }
        if (i < j) {
            M737_SWAP(i, j);
            i++;
            while (TRUE) {
                while (less(*i, *pivot)) {
                    i++;
                }
                do {
                    j--;
                } while (!less(*j, *pivot));
                if (i >= j) {
                    break;
                }
                M737_SWAP(i, j);
                i++;
            }
        }
        if (i == first) {
            M737_SWAP(i, pivot);
            i++;
            j = last;
            if (!less(*first, *--j)) {
                while (i != last && !less(*first, *i)) {
                    i++;
                }
                if (i < j) {
                    M737_SWAP(i, j);
                }
            }
            if (i < j) {
                while (TRUE) {
                    while (!less(*first, *i)) {
                        i++;
                    }
                    do {
                        j--;
                    } while (less(*first, *j));
                    if (i >= j) {
                        break;
                    }
                    M737_SWAP(i, j);
                    i++;
                }
            }
            first = i;
            continue;
        }
        if (i - first < last - i) {
            fn_1_2DF28(first, i, less);
            first = i;
        }
        else {
            fn_1_2DF28(i, last, less);
            last = i;
        }
    }
}

void fn_1_2E308(M737_SPR2D **a, M737_SPR2D **b, M737_SPR2D **c, M737_SPRLESS less)
{
    BOOL ca = !less(*c, *a);
    BOOL bc = !less(*b, *c);

    if (ca && bc) {
        return;
    }
    if (!ca && !bc) {
        M737_SWAP(a, b);
        return;
    }
    if (less(*b, *a)) {
        M737_SWAP(a, b);
    }
    if (ca) {
        M737_SWAP(b, c);
    }
    else {
        M737_SWAP(a, c);
    }
}

void fn_1_2E428(M737_SPR2D **first, M737_SPR2D **last, M737_SPRLESS less)
{
    M737_SPR2D **it;
    M737_SPR2D **min;

    if (first == last) {
        return;
    }
    for (; first < last - 1; first++) {
        it = first;
        min = it;
        if (it != last) {
            for (it++; it != last; it++) {
                if (less(*it, *min)) {
                    min = it;
                }
            }
        }
        if (min != first) {
            M737_SWAP(min, first);
        }
    }
}

void fn_1_2E4E4(void)
{
    float unused = lbl_1_bss_A78.cur;
    M737_VECTOR *vec;

    lbl_1_bss_A78.max = 0;
    lbl_1_bss_A78.count = 0;
    lbl_1_bss_A78.cur = 0.0f;
    lbl_1_bss_A78.from = 0.0f;
    lbl_1_bss_A78.to = 0.0f;
    vec = &lbl_1_bss_A98;
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
    fn_1_17E5C(&lbl_1_bss_A98, (void (*)(void *, s32))fn_1_2E5DC, &lbl_1_bss_A8C);
}

static inline void *M737_VecData2(M737_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

M737_VECTOR *fn_1_2E5DC(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M737_VecData2(vec)) {
            fn_1_1812C(M737_VecData2(vec));
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

M737_VECTOR *fn_1_2E670(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M737_VecData2(vec)) {
            fn_1_1812C(M737_VecData2(vec));
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* erase(first, last) */
M737_SPR2D **fn_1_2E6FC(M737_VECTOR *vec, M737_SPR2D **first, M737_SPR2D **last)
{
    M737_SPR2D **end;
    M737_SPR2D **dst;
    M737_SPR2D **src;

    if (first == last) {
        return first;
    }
    end = (M737_SPR2D **)vec->data + vec->size;
    if (end - last) {
        dst = first;
        src = last;
        while (src < end) {
            *dst++ = *src++;
        }
    }
    vec->size -= last - first;
    return first;
}

__declspec(section ".ctors") static void (*const lbl_1_sub2_ctors[])(void) = {
    fn_1_2E4E4,
};
