#include "REL/m741DLL.h"
#include "math.h"

void __construct_array(void *block, void *ctor, void *dtor, u32 size, u32 num);
void __destroy_arr(void *block, void *dtor, u32 size, u32 num);
M741_VECTOR *fn_1_263D8(M741_VECTOR *vec, s16 del);
M741_VECTOR *fn_1_2649C(M741_VECTOR *vec, s16 del);

static inline void *M741_SbVecData(M741_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M741_SbVecFree(M741_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_10E5C(data);
}

/* scene_shadow.cpp (the splitter named this unit scorebox): the shadow scene. Each bit of
   bits is one Hu3D multi-shadow camera; every frame it is framed around the tagged points
   that its tag ids and extra point list name. */

const char lbl_1_rodata_B40[0x40] = "$Id: scene_shadow.cpp,v 1.24 2005/09/05 12:04:36 shino Exp $";

static inline HuVecF *M741_ShadowUpInl(HuVecF *dir, HuVecF *up)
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
HuVecF *fn_1_25140(HuVecF *dir, HuVecF *up)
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

static inline HuVecF *M741_VecRef(HuVecF *v)
{
    return v;
}

static inline float M741_ShadowEyeInl(HuVecF *eye, HuVecF *dir, HuVecF *target, float half, float ang)
{
    float dist = half / tan(ang);
    PSVECScale(dir, eye, dist);
    PSVECSubtract(target, M741_VecRef(eye), M741_VecRef(eye));
    return dist;
}

/* Puts eye back along dir from target, far enough for half to fill the angle; returns the distance. */
float fn_1_251DC(HuVecF *eye, HuVecF *dir, HuVecF *target, float half, float ang)
{
    float dist = half / tan(ang);
    HuVecF *p;

    PSVECScale(dir, eye, dist);
    p = M741_VecRef(eye);
    PSVECSubtract(target, p, p);
    return dist;
}

/* A fixed shadow camera looking along dir at target, covering w by h. */
void fn_1_25280(s16 bit, HuVecF *dir, HuVecF *target, float w, float h, float fov)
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
    M741_ShadowUpInl(dir, &up);
    dist = M741_ShadowEyeInl(&eye, &ndir, target, w, ang);
    Hu3DShadowMultiCreate(fov, dist - h, dist + h, bit);
    Hu3DShadowMultiPosSet(&eye, &up, target, bit);
    Hu3DShadowMultiSizeSet(480, bit);
    Hu3DShadowMultiTPLvlSet(0.4f, bit);
}

u32 lbl_1_data_1230 = 0;

void *lbl_1_data_1234[4] = { NULL, NULL, fn_1_25704, fn_1_25FC8 };

M741_SHADOW *fn_1_254EC(M741_SHADOW *shadow, u16 bits, HuVecF *dir, float fov)
{
    M741_FITVIEW *fit;
    s32 i;

    fn_1_1B060(&shadow->listener, 1001);
    shadow->listener.vtbl = lbl_1_data_1234;
    fn_1_129E4(&shadow->fit);
    shadow->bits = bits;
    shadow->useTags = 1;
    __construct_array(shadow->tags, fn_1_2646C, fn_1_2649C, sizeof(M741_VECTOR), 16);
    __construct_array(shadow->points, fn_1_263A8, fn_1_263D8, sizeof(M741_VECTOR), 16);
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
            fn_1_12CF8(&shadow->tags[i], (u32 *)shadow->tags[i].data + shadow->tags[i].size, 1, &lbl_1_data_1230);
        }
        shadow->points[i].size = 0;
    }
    return shadow;
}

M741_SHADOW *fn_1_25704(M741_SHADOW *shadow, s16 del)
{
    if (shadow) {
        shadow->listener.vtbl = lbl_1_data_1234;
        __destroy_arr(shadow->points, fn_1_263D8, sizeof(M741_VECTOR), 16);
        __destroy_arr(shadow->tags, fn_1_2649C, sizeof(M741_VECTOR), 16);
        fn_1_1B13C(&shadow->listener, 0);
        if (del > 0) {
            fn_1_10E5C(shadow);
        }
    }
    return shadow;
}

void fn_1_25798(M741_SHADOW *shadow)
{
    shadow->useTags = 1;
}

void fn_1_257AC(M741_SHADOW *shadow)
{
    shadow->useTags = 0;
}

/* Half-size (240) or full-size (480) shadow textures. */
void fn_1_257C0(M741_SHADOW *shadow, u8 half)
{
    s32 size;

    if (half) {
        size = 240;
    } else {
        size = 480;
    }
    Hu3DShadowMultiSizeSet(size, (s16)shadow->bits);
}

void fn_1_2581C(M741_SHADOW *shadow, GXColor *col)
{
    Hu3DShadowMultiColSet(col->r, col->g, col->b, (s16)shadow->bits);
    Hu3DShadowMultiTPLvlSet(col->a / 255.0, (s16)shadow->bits);
}

void fn_1_258AC(M741_SHADOW *shadow, u8 r, u8 g, u8 b, u8 a)
{
    Hu3DShadowMultiColSet(r, g, b, (s16)shadow->bits);
    Hu3DShadowMultiTPLvlSet(a / 255.0, (s16)shadow->bits);
}

void fn_1_25940(M741_SHADOW *shadow, float lvl)
{
    Hu3DShadowMultiTPLvlSet(lvl, (s16)shadow->bits);
}

void fn_1_2597C(M741_SHADOW *shadow, HuVecF *dir)
{
    PSVECNormalize(dir, &shadow->dir);
}

static inline M741_ITER M741_VecBegin(M741_VECTOR *vec)
{
    M741_ITER it;
    it.p = vec->data;
    return it;
}

static inline M741_ITER M741_VecEnd(M741_VECTOR *vec)
{
    M741_ITER it;
    it.p = (u32 *)vec->data + vec->size;
    return it;
}

u8 lbl_1_bss_AF0;
u8 lbl_1_bss_AF1;
u8 lbl_1_bss_AF2;
u8 lbl_1_bss_AF3;
u8 lbl_1_bss_AF4;
u8 lbl_1_bss_AF5[7];

/* Adds the points in src to the extra points of the cameras in mask. */
void fn_1_259B0(M741_SHADOW *shadow, M741_VECTOR *src, u16 mask)
{
    u16 bits = shadow->bits & mask;
    M741_VECTOR *vec;
    M741_ITER first;
    M741_ITER last;
    u8 tag;
    s32 i;

    if (bits == 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (bits & (1U << i)) {
            vec = &shadow->points[i];
            first = M741_VecBegin(src);
            last = M741_VecEnd(src);
            tag = lbl_1_bss_AF0;
            fn_1_26528(vec, (u32 *)vec->data + vec->size, &first, &last, &tag);
        }
    }
}

/* Adds one point to the extra points of the cameras in mask. */
void fn_1_25B50(M741_SHADOW *shadow, u32 point, u16 mask)
{
    u16 bits = shadow->bits & mask;
    M741_VECTOR *vec;
    s32 i;

    if (bits == 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (bits & (1U << i)) {
            vec = &shadow->points[i];
            fn_1_12CF8(vec, (u32 *)vec->data + vec->size, 1, &point);
        }
    }
}

/* Sets one tag id for the cameras in mask. */
void fn_1_25C00(M741_SHADOW *shadow, u32 id, u16 mask)
{
    u16 bits = shadow->bits & mask;
    M741_VECTOR *vec;
    s32 i;

    if (bits == 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (bits & (1U << i)) {
            vec = &shadow->tags[i];
            vec->size = 0;
            fn_1_12CF8(vec, (u32 *)vec->data + vec->size, 1, &id);
        }
    }
}

/* Sets the tag ids of the cameras in mask to a copy of ids. */
void fn_1_25CB8(M741_SHADOW *shadow, M741_VECTOR *ids, u16 mask)
{
    u16 bits = shadow->bits & mask;
    M741_VECTOR *vec;
    s32 i;

    if (bits == 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (bits & (1U << i)) {
            vec = &shadow->tags[i];
            vec->size = 0;
            fn_1_26F18(vec, ids);
        }
    }
}

/* Adds one tag id for the cameras in mask. */
void fn_1_25D64(M741_SHADOW *shadow, u32 id, u16 mask)
{
    u16 bits = shadow->bits & mask;
    s32 i;

    if (bits == 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (bits & (1U << i)) {
            fn_1_12CF8(&shadow->tags[i], (u32 *)shadow->tags[i].data + shadow->tags[i].size, 1, &id);
        }
    }
}

/* Adds the tag ids in ids for the cameras in mask. */
void fn_1_25E28(M741_SHADOW *shadow, M741_VECTOR *ids, u16 mask)
{
    u16 bits = shadow->bits & mask;
    M741_VECTOR *vec;
    M741_ITER first;
    M741_ITER last;
    u8 tag;
    s32 i;

    if (bits == 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (bits & (1U << i)) {
            vec = &shadow->tags[i];
            first = M741_VecBegin(ids);
            last = M741_VecEnd(ids);
            tag = lbl_1_bss_AF3;
            fn_1_26A20(vec, (u32 *)vec->data + vec->size, &first, &last, &tag);
        }
    }
}

/* Every frame: frames each shadow camera around its points, then clears the extra points. */
void fn_1_25FC8(M741_SHADOW *shadow)
{
    M741_VECTOR *tags;
    M741_VECTOR *points;
    M741_VECTOR pts;
    M741_CAMERA cam;
    M741_ITER first;
    M741_ITER last;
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
                fn_1_14228(&pts, ((u32 *)tags->data)[j]);
            }
        }
        first = M741_VecBegin(points);
        last = M741_VecEnd(points);
        tag = lbl_1_bss_AF0;
        fn_1_26528(&pts, (u32 *)pts.data + pts.size, &first, &last, &tag);
        if (pts.size == 0) {
            if (pts.data) {
                fn_1_10E5C(pts.data);
            }
            continue;
        }
        cam.pos.x = 0.0f;
        cam.pos.y = 0.0f;
        cam.pos.z = 0.0f;
        cam.target = shadow->dir;
        M741_ShadowUpInl(&shadow->dir, &cam.up);
        dist = fn_1_11A74(&cam, &shadow->fit, &pts);
        buf = &Hu3DShadowBuf[i];
        buf->far = dist;
        buf->camPos = cam.pos;
        buf->camTarget = cam.target;
        buf->camUp = cam.up;
        points->size = 0;
        if (pts.data) {
            fn_1_10E5C(pts.data);
        }
    }
}

void fn_1_263A4(void *unused) { }

M741_VECTOR *fn_1_263A8(M741_VECTOR *vec)
{
    M741_VECTOR *p = vec;

    p->cap = 0;
    p->size = 0;
    p->data = NULL;
    return vec;
}

M741_VECTOR *fn_1_263D8(M741_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_10E5C(vec->data);
        }
        if (del > 0) {
            fn_1_10E5C(vec);
        }
    }
    return vec;
}

M741_VECTOR *fn_1_2646C(M741_VECTOR *vec)
{
    M741_VECTOR *p = vec;

    p->cap = 0;
    p->size = 0;
    p->data = NULL;
    return vec;
}

M741_VECTOR *fn_1_2649C(M741_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_10E5C(vec->data);
        }
        if (del > 0) {
            fn_1_10E5C(vec);
        }
    }
    return vec;
}

u8 lbl_1_bss_AFC;
u8 lbl_1_bss_AFD;

static inline void M741_VecInsertRange(M741_VECTOR *vec, u32 *pos, M741_ITER *firstp, M741_ITER *lastp)
{
    M741_ITER first = *firstp;
    M741_ITER last = *lastp;
    u32 num = last.p - first.p;
    u32 max;
    u32 *src;
    u32 *dst;

    if (num == 0) {
        return;
    }
    max = 0x3FFFFFFF;
    if (num > max || vec->size > max - num) {
        fprintf(M741_STDERR, "vector::insert length error\n");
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
        data = fn_1_10D5C(cap * 4);
        if (data == NULL) {
            fprintf(M741_STDERR, "Memory allocation failure");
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
            fn_1_10E5C(old);
        }
        for (dst = (u32 *)vec->data + off; first.p != last.p; first.p++) {
            *dst++ = *first.p;
        }
        vec->size = size;
        vec->cap = cap;
    }
}

/* vector<u32>::insert(pos, first, last) */
void fn_1_26528(M741_VECTOR *vec, u32 *pos, M741_ITER *first, M741_ITER *last, u8 *tag)
{
    M741_VecInsertRange(vec, pos, first, last);
}

/* The same insert, instantiated for vector<s32> (the tag ids). */
void fn_1_26A20(M741_VECTOR *vec, u32 *pos, M741_ITER *first, M741_ITER *last, u8 *tag)
{
    M741_VecInsertRange(vec, pos, first, last);
}

/* vector<s32>::operator= */
M741_VECTOR *fn_1_26F18(M741_VECTOR *vec, M741_VECTOR *src)
{
    u8 tag;

    if (vec != src) {
        fn_1_26F94(vec, src->data, (u32 *)src->data + src->size, &tag);
    }
    return vec;
}

/* vector<s32>::assign(first, last) */
void fn_1_26F94(M741_VECTOR *vec, u32 *first, u32 *last, u8 *tag)
{
    u32 num = last - first;
    u32 *dst;
    u32 *src;

    if (num > vec->cap) {
        if (num > 0x3FFFFFFF) {
            fprintf(M741_STDERR, "vector::assign length error\n");
            fn_800F6464();
        }
        vec->size = 0;
        if (vec->data) {
            fn_1_10E5C(vec->data);
            vec->data = NULL;
            vec->cap = 0;
        }
        vec->data = fn_1_10D5C(num * 4);
        if (vec->data == NULL) {
            fprintf(M741_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        vec->cap = num;
    }
    for (dst = vec->data, src = first; src < last;) {
        *dst++ = *src++;
    }
    vec->size = num;
}

