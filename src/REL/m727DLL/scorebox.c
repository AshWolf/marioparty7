#include "REL/m727DLL.h"
#include "REL/m727DLL_vec.h"
#include "math.h"

void __construct_array(void *block, void *ctor, void *dtor, u32 size, u32 num);
void __destroy_arr(void *block, void *dtor, u32 size, u32 num);
M727_VECTOR *fn_1_F400(M727_VECTOR *vec, s16 del); /* lib.c */
M727_VECTOR *fn_1_2343C(M727_VECTOR *vec, s16 del);

/* scene_shadow.cpp (the splitter named this unit scorebox): the shadow scene. Each bit of
   bits is one Hu3D multi-shadow camera; every frame it is framed around the tagged points
   that its tag ids and extra point list name. */

const char lbl_1_rodata_7F8[0x40] = "$Id: scene_shadow.cpp,v 1.24 2005/09/05 12:04:36 shino Exp $";

static inline HuVecF *M727_ShadowUpInl(HuVecF *dir, HuVecF *up)
{
    if (0.0f == dir->x && 0.0f == dir->z) {
        up->x = 0.0f;
        up->y = 0.0f;
        up->z = 1.0f;
    } else {
        up->x = 0.0f;
        up->y = 1.0f;
        up->z = 0.0f;
    }
    return up;
}

/* An up vector that is not parallel to dir. */
HuVecF *fn_1_221A4(HuVecF *dir, HuVecF *up)
{
    if (0.0f == dir->x && 0.0f == dir->z) {
        up->x = 0.0f;
        up->y = 0.0f;
        up->z = 1.0f;
    } else {
        up->x = 0.0f;
        up->y = 1.0f;
        up->z = 0.0f;
    }
    return up;
}

static inline HuVecF *M727_VecRef(HuVecF *v)
{
    return v;
}

static inline float M727_ShadowEyeInl(HuVecF *eye, HuVecF *dir, HuVecF *target, float half, float ang)
{
    float dist = half / tan(ang);
    PSVECScale(dir, eye, dist);
    PSVECSubtract(target, M727_VecRef(eye), M727_VecRef(eye));
    return dist;
}

/* Puts eye back along dir from target, far enough for half to fill the angle; returns the distance. */
float fn_1_22240(HuVecF *eye, HuVecF *dir, HuVecF *target, float half, float ang)
{
    float dist = half / tan(ang);
    HuVecF *p;

    PSVECScale(dir, eye, dist);
    p = M727_VecRef(eye);
    PSVECSubtract(target, p, p);
    return dist;
}

/* A fixed shadow camera looking along dir at target, covering w by h. */
void fn_1_222E4(s16 bit, HuVecF *dir, HuVecF *target, float w, float h, float fov)
{
    HuVecF up;
    HuVecF ndir;
    HuVecF eye;
    float ang;
    float dist;

    ang = M_PI * (fov * 0.5f) / 180.0;
    w *= 0.5f;
    h *= 0.5f;
    PSVECNormalize(dir, &ndir);
    M727_ShadowUpInl(dir, &up);
    dist = M727_ShadowEyeInl(&eye, &ndir, target, w, ang);
    Hu3DShadowMultiCreate(fov, dist - h, dist + h, bit);
    Hu3DShadowMultiPosSet(&eye, &up, target, bit);
    Hu3DShadowMultiSizeSet(480, bit);
    Hu3DShadowMultiTPLvlSet(0.4f, bit);
}

u32 lbl_1_data_13E8 = 0;

void *lbl_1_data_13EC[4] = { NULL, NULL, fn_1_22768, fn_1_2302C };

M727_SHADOW *fn_1_22550(M727_SHADOW *shadow, u16 bits, HuVecF *dir, float fov)
{
    M727_FITVIEW *fit;
    s32 i;

    fn_1_183C4(&shadow->listener, 1001);
    shadow->listener.vtbl = lbl_1_data_13EC;
    fn_1_1009C(&shadow->fit);
    shadow->bits = bits;
    shadow->useTags = 1;
    __construct_array(shadow->tags, fn_1_234D0, fn_1_2343C, sizeof(M727_VECTOR), 16);
    __construct_array(shadow->points, fn_1_2340C, fn_1_F400, sizeof(M727_VECTOR), 16);
    fit = &shadow->fit;
    fit->left = fit->right = fit->top = fit->bottom = 8.0f;
    fit->fov = M_PI * fov / 180.0;
    PSVECNormalize(dir, &shadow->dir);
    Hu3DShadowMultiCreate(180.0 * (fit->fov / M_PI), 0.1f, 1.0f, bits);
    Hu3DShadowMultiSizeSet(480, bits);
    Hu3DShadowMultiTPLvlSet(0.4f, bits);
    for (i = 0; i < 16; i++) {
        shadow->tags[i].size = 0;
        if (bits & (1U << i)) {
            fn_1_10434(&shadow->tags[i], (u32 *)shadow->tags[i].data + shadow->tags[i].size, 1, &lbl_1_data_13E8);
        }
        shadow->points[i].size = 0;
    }
    return shadow;
}

M727_SHADOW *fn_1_22768(M727_SHADOW *shadow, s16 del)
{
    if (shadow) {
        shadow->listener.vtbl = lbl_1_data_13EC;
        __destroy_arr(shadow->points, fn_1_F400, sizeof(M727_VECTOR), 16);
        __destroy_arr(shadow->tags, fn_1_2343C, sizeof(M727_VECTOR), 16);
        fn_1_184A0(&shadow->listener, 0);
        if (del > 0) {
            fn_1_E3F4(shadow);
        }
    }
    return shadow;
}

void fn_1_227FC(M727_SHADOW *shadow)
{
    shadow->useTags = 1;
}

void fn_1_22810(M727_SHADOW *shadow)
{
    shadow->useTags = 0;
}

/* Half-size (240) or full-size (480) shadow textures. */
void fn_1_22824(M727_SHADOW *shadow, u8 half)
{
    s32 size;

    if (half) {
        size = 240;
    } else {
        size = 480;
    }
    Hu3DShadowMultiSizeSet(size, (s16)shadow->bits);
}

void fn_1_22880(M727_SHADOW *shadow, GXColor *col)
{
    Hu3DShadowMultiColSet(col->r, col->g, col->b, (s16)shadow->bits);
    Hu3DShadowMultiTPLvlSet(col->a / 255.0, (s16)shadow->bits);
}

void fn_1_22910(M727_SHADOW *shadow, u8 r, u8 g, u8 b, u8 a)
{
    Hu3DShadowMultiColSet(r, g, b, (s16)shadow->bits);
    Hu3DShadowMultiTPLvlSet(a / 255.0, (s16)shadow->bits);
}

void fn_1_229A4(M727_SHADOW *shadow, float lvl)
{
    Hu3DShadowMultiTPLvlSet(lvl, (s16)shadow->bits);
}

void fn_1_229E0(M727_SHADOW *shadow, HuVecF *dir)
{
    PSVECNormalize(dir, &shadow->dir);
}

static inline M727_ITER M727_VecBegin(M727_VECTOR *vec)
{
    M727_ITER it;
    it.p = vec->data;
    return it;
}

static inline M727_ITER M727_VecEnd(M727_VECTOR *vec)
{
    M727_ITER it;
    it.p = (u32 *)vec->data + vec->size;
    return it;
}

u8 lbl_1_bss_AC0;
u8 lbl_1_bss_AC1;
u8 lbl_1_bss_AC2;
u8 lbl_1_bss_AC3;
u8 lbl_1_bss_AC4;
u8 lbl_1_bss_AC5[7];

/* Adds the points in src to the extra points of the cameras in mask. */
void fn_1_22A14(M727_SHADOW *shadow, M727_VECTOR *src, u16 mask)
{
    u16 bits = shadow->bits & mask;
    M727_VECTOR *vec;
    M727_ITER first;
    M727_ITER last;
    u8 tag;
    s32 i;

    if (bits == 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (bits & (1U << i)) {
            vec = &shadow->points[i];
            first = M727_VecBegin(src);
            last = M727_VecEnd(src);
            tag = lbl_1_bss_AC0;
            fn_1_2358C(vec, (u32 *)vec->data + vec->size, &first, &last, &tag);
        }
    }
}

/* Adds one point to the extra points of the cameras in mask. */
void fn_1_22BB4(M727_SHADOW *shadow, u32 point, u16 mask)
{
    u16 bits = shadow->bits & mask;
    M727_VECTOR *vec;
    s32 i;

    if (bits == 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (bits & (1U << i)) {
            vec = &shadow->points[i];
            fn_1_10434(vec, (u32 *)vec->data + vec->size, 1, &point);
        }
    }
}

/* Sets one tag id for the cameras in mask. */
void fn_1_22C64(M727_SHADOW *shadow, u32 id, u16 mask)
{
    u16 bits = shadow->bits & mask;
    M727_VECTOR *vec;
    s32 i;

    if (bits == 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (bits & (1U << i)) {
            vec = &shadow->tags[i];
            vec->size = 0;
            fn_1_10434(vec, (u32 *)vec->data + vec->size, 1, &id);
        }
    }
}

/* Sets the tag ids of the cameras in mask to a copy of ids. */
void fn_1_22D1C(M727_SHADOW *shadow, M727_VECTOR *ids, u16 mask)
{
    u16 bits = shadow->bits & mask;
    M727_VECTOR *vec;
    s32 i;

    if (bits == 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (bits & (1U << i)) {
            vec = &shadow->tags[i];
            vec->size = 0;
            fn_1_23F7C(vec, ids);
        }
    }
}

/* Adds one tag id for the cameras in mask. */
void fn_1_22DC8(M727_SHADOW *shadow, u32 id, u16 mask)
{
    u16 bits = shadow->bits & mask;
    s32 i;

    if (bits == 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (bits & (1U << i)) {
            fn_1_10434(&shadow->tags[i], (u32 *)shadow->tags[i].data + shadow->tags[i].size, 1, &id);
        }
    }
}

/* Adds the tag ids in ids for the cameras in mask. */
void fn_1_22E8C(M727_SHADOW *shadow, M727_VECTOR *ids, u16 mask)
{
    u16 bits = shadow->bits & mask;
    M727_VECTOR *vec;
    M727_ITER first;
    M727_ITER last;
    u8 tag;
    s32 i;

    if (bits == 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (bits & (1U << i)) {
            vec = &shadow->tags[i];
            first = M727_VecBegin(ids);
            last = M727_VecEnd(ids);
            tag = lbl_1_bss_AC3;
            fn_1_23A84(vec, (u32 *)vec->data + vec->size, &first, &last, &tag);
        }
    }
}

/* Every frame: frames each shadow camera around its points, then clears the extra points. */
void fn_1_2302C(M727_SHADOW *shadow)
{
    M727_VECTOR *tags;
    M727_VECTOR *points;
    M727_VECTOR pts;
    M727_CAMERA cam;
    M727_ITER first;
    M727_ITER last;
    HU3D_SHADOW *buf;
    float dist;
    u8 tag;
    s32 num;
    s32 i;
    s32 j;

    if (shadow->bits == 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (!(shadow->bits & (1 << i))) {
            continue;
        }
        tags = &shadow->tags[i];
        points = &shadow->points[i];
        pts.cap = 0;
        pts.size = 0;
        pts.data = NULL;
        if (shadow->useTags) {
            num = tags->size;
            for (j = 0; j < num; j++) {
                fn_1_11964(&pts, ((u32 *)tags->data)[j]);
            }
        }
        first = M727_VecBegin(points);
        last = M727_VecEnd(points);
        tag = lbl_1_bss_AC0;
        fn_1_2358C(&pts, (u32 *)pts.data + pts.size, &first, &last, &tag);
        if (pts.size == 0) {
            if (pts.data) {
                fn_1_E3F4(pts.data);
            }
            continue;
        }
        cam.pos.x = 0.0f;
        cam.pos.y = 0.0f;
        cam.pos.z = 0.0f;
        cam.target = shadow->dir;
        M727_ShadowUpInl(&shadow->dir, &cam.up);
        dist = fn_1_F00C(&cam, &shadow->fit, &pts);
        buf = &Hu3DShadowBuf[i];
        buf->far = dist;
        buf->camPos = cam.pos;
        buf->camTarget = cam.target;
        buf->camUp = cam.up;
        points->size = 0;
        if (pts.data) {
            fn_1_E3F4(pts.data);
        }
    }
}

void fn_1_23408(void *unused) { }

M727_VECTOR *fn_1_2340C(M727_VECTOR *vec)
{
    M727_VECTOR *p = vec;

    p->cap = 0;
    p->size = 0;
    p->data = NULL;
    return vec;
}

M727_VECTOR *fn_1_2343C(M727_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M727_VecData(vec)) {
            M727_VecFree(vec);
        }
        if (del > 0) {
            fn_1_E3F4(vec);
        }
    }
    return vec;
}

M727_VECTOR *fn_1_234D0(M727_VECTOR *vec)
{
    M727_VECTOR *p = vec;

    p->cap = 0;
    p->size = 0;
    p->data = NULL;
    return vec;
}

M727_VECTOR *fn_1_23500(M727_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M727_VecData(vec)) {
            M727_VecFree(vec);
        }
        if (del > 0) {
            fn_1_E3F4(vec);
        }
    }
    return vec;
}

u8 lbl_1_bss_ACC;
u8 lbl_1_bss_ACD;

static inline void M727_VecInsertRange(M727_VECTOR *vec, u32 *pos, M727_ITER *firstp, M727_ITER *lastp)
{
    M727_ITER first = *firstp;
    M727_ITER last = *lastp;
    u32 num = last.p - first.p;
    u32 max;
    u32 *src;
    u32 *dst;

    if (num == 0) {
        return;
    }
    max = 0x3FFFFFFF;
    if (num > max || vec->size > max - num) {
        fprintf(M727_STDERR, "vector::insert length error\n");
        fn_800F6464();
    }
    if (vec->size + num <= vec->cap) {
        u32 *end = (u32 *)vec->data + vec->size;
        if (end - pos) {
            for (dst = end + num, src = end; src > pos;) {
                *--dst = *--src;
            }
        }
        for (dst = pos; first.p != last.p; first.p++) {
            *dst++ = *first.p;
        }
        vec->size += num;
    } else {
        u32 off = pos - (u32 *)vec->data;
        u32 *old = vec->data;
        u32 size = vec->size + num;
        u32 cap = vec->cap ? vec->cap : 1;
        u32 *data;

        while (size > cap) {
            if (cap < max / 2) {
                cap *= 2;
            } else {
                cap = max;
            }
        }
        data = fn_1_E2F4(cap * 4);
        if (data == NULL) {
            fprintf(M727_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        vec->data = data;
        if (old) {
            for (dst = vec->data, src = old; src < old + off;) {
                *dst++ = *src++;
            }
            for (dst = (u32 *)vec->data + off + num, src = old + off; src < old + vec->size;) {
                *dst++ = *src++;
            }
            fn_1_E3F4(old);
        }
        for (dst = (u32 *)vec->data + off; first.p != last.p; first.p++) {
            *dst++ = *first.p;
        }
        vec->size = size;
        vec->cap = cap;
    }
}

/* vector<u32>::insert(pos, first, last) */
void fn_1_2358C(M727_VECTOR *vec, u32 *pos, M727_ITER *first, M727_ITER *last, u8 *tag)
{
    M727_VecInsertRange(vec, pos, first, last);
}

/* The same insert, instantiated for vector<s32> (the tag ids). */
void fn_1_23A84(M727_VECTOR *vec, u32 *pos, M727_ITER *first, M727_ITER *last, u8 *tag)
{
    M727_VecInsertRange(vec, pos, first, last);
}

/* vector<s32>::operator= */
M727_VECTOR *fn_1_23F7C(M727_VECTOR *vec, M727_VECTOR *src)
{
    u8 tag;

    if (vec != src) {
        fn_1_23FF8(vec, src->data, (u32 *)src->data + src->size, &tag);
    }
    return vec;
}

/* vector<s32>::assign(first, last) */
void fn_1_23FF8(M727_VECTOR *vec, u32 *first, u32 *last, u8 *tag)
{
    u32 num = last - first;
    u32 *dst;
    u32 *src;

    if (num > vec->cap) {
        if (num > 0x3FFFFFFF) {
            fprintf(M727_STDERR, "vector::assign length error\n");
            fn_800F6464();
        }
        vec->size = 0;
        if (vec->data) {
            fn_1_E3F4(vec->data);
            vec->data = NULL;
            vec->cap = 0;
        }
        vec->data = fn_1_E2F4(num * 4);
        if (vec->data == NULL) {
            fprintf(M727_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        vec->cap = num;
    }
    for (dst = vec->data, src = first; src < last;) {
        *dst++ = *src++;
    }
    vec->size = num;
}

/* $Id strings of three files whose code is elsewhere in the REL. */
static const char M727_StartupId[0x38] = "$Id: startup.cpp,v 1.22 2005/09/05 12:04:36 shino Exp $";
static const char M727_SubthreadId[0x40] = "$Id: subthread.cpp,v 1.22 2005/09/05 12:04:36 shino Exp $";
static const char M727_ThreadId[0x38] = "$Id: thread.cpp,v 1.22 2005/09/05 12:04:36 shino Exp $";

/* ---- scorebox.cpp (as m782): a score box sprite group that stays inside its bounds ---- */

/* scorebox.cpp: a score box (MgScoreBox) with optional character icons, kept inside bounds. */

void *lbl_1_data_1450[4] = { NULL, NULL, fn_1_24480, NULL };

static inline s32 M727_IconsWidth(s32 chars)
{
    return chars <= 0 ? 0 : chars * 34 + 5;
}

static inline u32 M727_BoxSize(u32 size)
{
    return size < 0x30 ? 0x30 : size;
}

M727_SCOREBOX *fn_1_24194(M727_SCOREBOX *box, s32 w, s32 h)
{
    box->vtbl = lbl_1_data_1450;
    box->gid = MgScoreBoxCreate(w + 16, h);
    box->chars = 0;
    box->w = M727_BoxSize((w + 0x1F) & ~0xF);
    box->h = M727_BoxSize((h + 0xF) & ~0xF);
    fn_1_243E8(box);
    return box;
}

M727_SCOREBOX *fn_1_24250(M727_SCOREBOX *box, s32 w, s32 unused, s32 charNo)
{
    box->vtbl = lbl_1_data_1450;
    box->gid = MgScoreBoxCreateChar(w + 0x2F, 0x30, charNo);
    box->chars = 1;
    box->w = M727_BoxSize((w + 0x3E) & ~0xF);
    box->h = 0x30;
    fn_1_243E8(box);
    return box;
}

M727_SCOREBOX *fn_1_24304(M727_SCOREBOX *box, s32 w, s32 unused, u8 *charTbl, s32 num)
{
    box->vtbl = lbl_1_data_1450;
    box->gid = MgScoreBoxCreateCharMulti(w + M727_IconsWidth(num) + 8, 0x30, num, charTbl);
    box->chars = num;
    box->w = M727_BoxSize((w + M727_IconsWidth(num) + 0x17) & ~0xF);
    box->h = 0x30;
    fn_1_243E8(box);
    return box;
}

void fn_1_243E8(M727_SCOREBOX *box)
{
    fn_1_24A78(box, 0.0f);
    fn_1_248D4(box, 16, 560, 40, 440);
    box->x = 0.0f;
    box->y = 0.0f;
    MgScoreBoxPosSet(box->gid, 0.0f, 0.0f);
}

M727_SCOREBOX *fn_1_24480(M727_SCOREBOX *box, s16 del)
{
    if (box) {
        box->vtbl = lbl_1_data_1450;
        MgScoreBoxKill(box->gid);
        if (del > 0) {
            fn_1_E3F4(box);
        }
    }
    return box;
}

float fn_1_244E4(M727_SCOREBOX *box)
{
    return box->y;
}

/* Left edge of the text, after the icons. */
float fn_1_244EC(M727_SCOREBOX *box)
{
    s32 ofs = box->chars <= 0 ? 8 : M727_IconsWidth(box->chars);
    return box->x - box->w / 2 + ofs;
}

/* Right edge of the text. */
float fn_1_245B8(M727_SCOREBOX *box)
{
    return box->x + box->w / 2 - 8.0f;
}

/* Width left for the text. */
s32 fn_1_24610(M727_SCOREBOX *box)
{
    s32 ofs = box->chars <= 0 ? 16 : M727_IconsWidth(box->chars) + 8;
    return box->w - ofs;
}

void fn_1_24680(M727_SCOREBOX *box, float x, float y)
{
    float xmin = box->xmin < 0 ? x : box->xmin;
    float xmax = box->xmax < 0 ? x : box->xmax;
    float ymin = box->ymin < 0 ? y : box->ymin;
    float ymax = box->ymax < 0 ? y : box->ymax;

    box->x = x < xmin ? xmin : (x > xmax ? xmax : x);
    box->y = y < ymin ? ymin : (y > ymax ? ymax : y);
    MgScoreBoxPosSet(box->gid, box->x, box->y);
}

void fn_1_248D4(M727_SCOREBOX *box, s32 x0, s32 x1, s32 y0, s32 y1)
{
    fn_1_2493C(box, x0);
    fn_1_24978(box, x1);
    fn_1_249B8(box, y0);
    fn_1_249F8(box, y1);
}

void fn_1_2493C(M727_SCOREBOX *box, s32 x)
{
    box->xmin = x < 0 ? -1 : x + box->w / 2;
}

void fn_1_24978(M727_SCOREBOX *box, s32 x)
{
    box->xmax = x < 0 ? -1 : x - box->w / 2 + 2;
}

void fn_1_249B8(M727_SCOREBOX *box, s32 y)
{
    box->ymin = y < 0 ? -1 : y + (box->h / 2 - 4);
}

void fn_1_249F8(M727_SCOREBOX *box, s32 y)
{
    box->ymax = y < 0 ? -1 : y - box->h / 2 + 5;
}

void fn_1_24A38(M727_SCOREBOX *box, s32 charNo)
{
    MgScoreBoxCharColorSet(box->gid, charNo);
}

void fn_1_24A78(M727_SCOREBOX *box, float tpLvl)
{
    MgScoreBoxTPLvlSet(box->gid, tpLvl);
    MgScoreBoxDispSet(box->gid, tpLvl > 0.0f);
}
