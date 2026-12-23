#include "REL/m756DLL.h"
#include "math.h"

void __construct_array(void *block, void *ctor, void *dtor, u32 size, u32 num);
void __destroy_arr(void *block, void *dtor, u32 size, u32 num);
M756_VECTOR *fn_1_4A20(M756_VECTOR *vec, s16 del); /* game.c */
M756_VECTOR *fn_1_238A0(M756_VECTOR *vec, s16 del);
M756_VECTOR *fn_1_23964(M756_VECTOR *vec, s16 del);

static inline void *M756_SbVecData(M756_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M756_SbVecFree(M756_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_12308(data);
}

/* scene_shadow.cpp (the splitter named this unit scorebox): the shadow scene. Each bit of
   bits is one Hu3D multi-shadow camera; every frame it is framed around the tagged points
   that its tag ids and extra point list name. */

const char lbl_1_rodata_CF8[0x40] = "$Id: scene_shadow.cpp,v 1.24 2005/09/05 12:04:36 shino Exp $";

static inline HuVecF *M756_ShadowUpInl(HuVecF *dir, HuVecF *up)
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
HuVecF *fn_1_22608(HuVecF *dir, HuVecF *up)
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

static inline HuVecF *M756_VecRef(HuVecF *v)
{
    return v;
}

static inline float M756_ShadowEyeInl(HuVecF *eye, HuVecF *dir, HuVecF *target, float half, float ang)
{
    float dist = half / tan(ang);
    PSVECScale(dir, eye, dist);
    PSVECSubtract(target, M756_VecRef(eye), M756_VecRef(eye));
    return dist;
}

/* Puts eye back along dir from target, far enough for half to fill the angle; returns the distance. */
float fn_1_226A4(HuVecF *eye, HuVecF *dir, HuVecF *target, float half, float ang)
{
    float dist = half / tan(ang);
    HuVecF *p;

    PSVECScale(dir, eye, dist);
    p = M756_VecRef(eye);
    PSVECSubtract(target, p, p);
    return dist;
}

/* A fixed shadow camera looking along dir at target, covering w by h. */
void fn_1_22748(s16 bit, HuVecF *dir, HuVecF *target, float w, float h, float fov)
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
    M756_ShadowUpInl(dir, &up);
    dist = M756_ShadowEyeInl(&eye, &ndir, target, w, ang);
    Hu3DShadowMultiCreate(fov, dist - h, dist + h, bit);
    Hu3DShadowMultiPosSet(&eye, &up, target, bit);
    Hu3DShadowMultiSizeSet(480, bit);
    Hu3DShadowMultiTPLvlSet(0.4f, bit);
}

u32 lbl_1_data_820 = 0;

void *lbl_1_data_824[4] = { NULL, NULL, fn_1_22BCC, fn_1_23490 };

M756_SHADOW *fn_1_229B4(M756_SHADOW *shadow, u16 bits, HuVecF *dir, float fov)
{
    M756_FITVIEW *fit;
    s32 i;

    fn_1_1AFB4(&shadow->listener, 1001);
    shadow->listener.vtbl = lbl_1_data_824;
    fn_1_13E90(&shadow->fit);
    shadow->bits = bits;
    shadow->useTags = 1;
    __construct_array(shadow->tags, fn_1_23934, fn_1_238A0, sizeof(M756_VECTOR), 16);
    __construct_array(shadow->points, fn_1_23870, fn_1_4A20, sizeof(M756_VECTOR), 16);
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
            fn_1_5858(&shadow->tags[i], (u32 *)shadow->tags[i].data + shadow->tags[i].size, 1, &lbl_1_data_820);
        }
        shadow->points[i].size = 0;
    }
    return shadow;
}

M756_SHADOW *fn_1_22BCC(M756_SHADOW *shadow, s16 del)
{
    if (shadow) {
        shadow->listener.vtbl = lbl_1_data_824;
        __destroy_arr(shadow->points, fn_1_4A20, sizeof(M756_VECTOR), 16);
        __destroy_arr(shadow->tags, fn_1_238A0, sizeof(M756_VECTOR), 16);
        fn_1_1B090(&shadow->listener, 0);
        if (del > 0) {
            fn_1_12308(shadow);
        }
    }
    return shadow;
}

void fn_1_22C60(M756_SHADOW *shadow)
{
    shadow->useTags = 1;
}

void fn_1_22C74(M756_SHADOW *shadow)
{
    shadow->useTags = 0;
}

/* Half-size (240) or full-size (480) shadow textures. */
void fn_1_22C88(M756_SHADOW *shadow, u8 half)
{
    s32 size;

    if (half) {
        size = 240;
    } else {
        size = 480;
    }
    Hu3DShadowMultiSizeSet(size, (s16)shadow->bits);
}

void fn_1_22CE4(M756_SHADOW *shadow, GXColor *col)
{
    Hu3DShadowMultiColSet(col->r, col->g, col->b, (s16)shadow->bits);
    Hu3DShadowMultiTPLvlSet(col->a / 255.0, (s16)shadow->bits);
}

void fn_1_22D74(M756_SHADOW *shadow, u8 r, u8 g, u8 b, u8 a)
{
    Hu3DShadowMultiColSet(r, g, b, (s16)shadow->bits);
    Hu3DShadowMultiTPLvlSet(a / 255.0, (s16)shadow->bits);
}

void fn_1_22E08(M756_SHADOW *shadow, float lvl)
{
    Hu3DShadowMultiTPLvlSet(lvl, (s16)shadow->bits);
}

void fn_1_22E44(M756_SHADOW *shadow, HuVecF *dir)
{
    PSVECNormalize(dir, &shadow->dir);
}

static inline M756_ITER M756_VecBegin(M756_VECTOR *vec)
{
    M756_ITER it;
    it.p = vec->data;
    return it;
}

static inline M756_ITER M756_VecEnd(M756_VECTOR *vec)
{
    M756_ITER it;
    it.p = (u32 *)vec->data + vec->size;
    return it;
}

u8 lbl_1_bss_DA0;
u8 lbl_1_bss_DA1;
u8 lbl_1_bss_DA2;
u8 lbl_1_bss_DA3;
u8 lbl_1_bss_DA4;
u8 lbl_1_bss_DA5[7];

/* Adds the points in src to the extra points of the cameras in mask. */
void fn_1_22E78(M756_SHADOW *shadow, M756_VECTOR *src, u16 mask)
{
    u16 bits = shadow->bits & mask;
    M756_VECTOR *vec;
    M756_ITER first;
    M756_ITER last;
    u8 tag;
    s32 i;

    if (bits == 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (bits & (1U << i)) {
            vec = &shadow->points[i];
            first = M756_VecBegin(src);
            last = M756_VecEnd(src);
            tag = lbl_1_bss_DA0;
            fn_1_239F0(vec, (u32 *)vec->data + vec->size, &first, &last, &tag);
        }
    }
}

/* Adds one point to the extra points of the cameras in mask. */
void fn_1_23018(M756_SHADOW *shadow, u32 point, u16 mask)
{
    u16 bits = shadow->bits & mask;
    M756_VECTOR *vec;
    s32 i;

    if (bits == 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (bits & (1U << i)) {
            vec = &shadow->points[i];
            fn_1_5858(vec, (u32 *)vec->data + vec->size, 1, &point);
        }
    }
}

/* Sets one tag id for the cameras in mask. */
void fn_1_230C8(M756_SHADOW *shadow, u32 id, u16 mask)
{
    u16 bits = shadow->bits & mask;
    M756_VECTOR *vec;
    s32 i;

    if (bits == 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (bits & (1U << i)) {
            vec = &shadow->tags[i];
            vec->size = 0;
            fn_1_5858(vec, (u32 *)vec->data + vec->size, 1, &id);
        }
    }
}

/* Sets the tag ids of the cameras in mask to a copy of ids. */
void fn_1_23180(M756_SHADOW *shadow, M756_VECTOR *ids, u16 mask)
{
    u16 bits = shadow->bits & mask;
    M756_VECTOR *vec;
    s32 i;

    if (bits == 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (bits & (1U << i)) {
            vec = &shadow->tags[i];
            vec->size = 0;
            fn_1_243E0(vec, ids);
        }
    }
}

/* Adds one tag id for the cameras in mask. */
void fn_1_2322C(M756_SHADOW *shadow, u32 id, u16 mask)
{
    u16 bits = shadow->bits & mask;
    s32 i;

    if (bits == 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (bits & (1U << i)) {
            fn_1_5858(&shadow->tags[i], (u32 *)shadow->tags[i].data + shadow->tags[i].size, 1, &id);
        }
    }
}

/* Adds the tag ids in ids for the cameras in mask. */
void fn_1_232F0(M756_SHADOW *shadow, M756_VECTOR *ids, u16 mask)
{
    u16 bits = shadow->bits & mask;
    M756_VECTOR *vec;
    M756_ITER first;
    M756_ITER last;
    u8 tag;
    s32 i;

    if (bits == 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (bits & (1U << i)) {
            vec = &shadow->tags[i];
            first = M756_VecBegin(ids);
            last = M756_VecEnd(ids);
            tag = lbl_1_bss_DA3;
            fn_1_23EE8(vec, (u32 *)vec->data + vec->size, &first, &last, &tag);
        }
    }
}

/* Every frame: frames each shadow camera around its points, then clears the extra points. */
void fn_1_23490(M756_SHADOW *shadow)
{
    M756_VECTOR *tags;
    M756_VECTOR *points;
    M756_VECTOR pts;
    M756_CAMERA cam;
    M756_ITER first;
    M756_ITER last;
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
                fn_1_1531C(&pts, ((u32 *)tags->data)[j]);
            }
        }
        first = M756_VecBegin(points);
        last = M756_VecEnd(points);
        tag = lbl_1_bss_DA0;
        fn_1_239F0(&pts, (u32 *)pts.data + pts.size, &first, &last, &tag);
        if (pts.size == 0) {
            if (pts.data) {
                fn_1_12308(pts.data);
            }
            continue;
        }
        cam.pos.x = 0.0f;
        cam.pos.y = 0.0f;
        cam.pos.z = 0.0f;
        cam.target = shadow->dir;
        M756_ShadowUpInl(&shadow->dir, &cam.up);
        dist = fn_1_12F20(&cam, &shadow->fit, &pts);
        buf = &Hu3DShadowBuf[i];
        buf->far = dist;
        buf->camPos = cam.pos;
        buf->camTarget = cam.target;
        buf->camUp = cam.up;
        points->size = 0;
        if (pts.data) {
            fn_1_12308(pts.data);
        }
    }
}

void fn_1_2386C(void *unused) { }

M756_VECTOR *fn_1_23870(M756_VECTOR *vec)
{
    M756_VECTOR *p = vec;

    p->cap = 0;
    p->size = 0;
    p->data = NULL;
    return vec;
}

M756_VECTOR *fn_1_238A0(M756_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M756_SbVecData(vec)) {
            M756_SbVecFree(vec);
        }
        if (del > 0) {
            fn_1_12308(vec);
        }
    }
    return vec;
}

M756_VECTOR *fn_1_23934(M756_VECTOR *vec)
{
    M756_VECTOR *p = vec;

    p->cap = 0;
    p->size = 0;
    p->data = NULL;
    return vec;
}

M756_VECTOR *fn_1_23964(M756_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M756_SbVecData(vec)) {
            M756_SbVecFree(vec);
        }
        if (del > 0) {
            fn_1_12308(vec);
        }
    }
    return vec;
}

u8 lbl_1_bss_DAC;
u8 lbl_1_bss_DAD;

static inline void M756_VecInsertRange(M756_VECTOR *vec, u32 *pos, M756_ITER *firstp, M756_ITER *lastp)
{
    M756_ITER first = *firstp;
    M756_ITER last = *lastp;
    u32 num = last.p - first.p;
    u32 max;
    u32 *src;
    u32 *dst;

    if (num == 0) {
        return;
    }
    max = 0x3FFFFFFF;
    if (num > max || vec->size > max - num) {
        fprintf(M756_STDERR, "vector::insert length error\n");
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
        data = fn_1_12208(cap * 4);
        if (data == NULL) {
            fprintf(M756_STDERR, "Memory allocation failure");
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
            fn_1_12308(old);
        }
        for (dst = (u32 *)vec->data + off; first.p != last.p; first.p++) {
            *dst++ = *first.p;
        }
        vec->size = size;
        vec->cap = cap;
    }
}

/* vector<u32>::insert(pos, first, last) */
void fn_1_239F0(M756_VECTOR *vec, u32 *pos, M756_ITER *first, M756_ITER *last, u8 *tag)
{
    M756_VecInsertRange(vec, pos, first, last);
}

/* The same insert, instantiated for vector<s32> (the tag ids). */
void fn_1_23EE8(M756_VECTOR *vec, u32 *pos, M756_ITER *first, M756_ITER *last, u8 *tag)
{
    M756_VecInsertRange(vec, pos, first, last);
}

/* vector<s32>::operator= */
M756_VECTOR *fn_1_243E0(M756_VECTOR *vec, M756_VECTOR *src)
{
    u8 tag;

    if (vec != src) {
        fn_1_2445C(vec, src->data, (u32 *)src->data + src->size, &tag);
    }
    return vec;
}

/* vector<s32>::assign(first, last) */
void fn_1_2445C(M756_VECTOR *vec, u32 *first, u32 *last, u8 *tag)
{
    u32 num = last - first;
    u32 *dst;
    u32 *src;

    if (num > vec->cap) {
        if (num > 0x3FFFFFFF) {
            fprintf(M756_STDERR, "vector::assign length error\n");
            fn_800F6464();
        }
        vec->size = 0;
        if (vec->data) {
            fn_1_12308(vec->data);
            vec->data = NULL;
            vec->cap = 0;
        }
        vec->data = fn_1_12208(num * 4);
        if (vec->data == NULL) {
            fprintf(M756_STDERR, "Memory allocation failure");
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
const char lbl_1_rodata_D78[0x38] = "$Id: startup.cpp,v 1.22 2005/09/05 12:04:36 shino Exp $";
const char lbl_1_rodata_DB0[0x40] = "$Id: subthread.cpp,v 1.22 2005/09/05 12:04:36 shino Exp $";
const char lbl_1_rodata_DF0[0x38] = "$Id: thread.cpp,v 1.22 2005/09/05 12:04:36 shino Exp $";
