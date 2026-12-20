#include "REL/m748DLL.h"
#include "REL/m748DLL_vec.h"

static inline void *M748_VecData(M748_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M748_VecFree(M748_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_1371C(data);
}

#define M748_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M748_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))
#define M748_SETSTATE(obj, lbl)      \
    {                                \
        M748_PTMF next = lbl;        \
        (obj)->state = next;         \
    }

/* ---- the floating items (first file) ---- */

void *fn_1_6568(void *obj, HuVecF *pos);
void fn_1_5C44(void *cams, HuVecF *out);

M748_DTORLINK lbl_1_bss_0;
M748_LINKNODE lbl_1_bss_C;
void *lbl_1_bss_18;
M748_PTMF lbl_1_data_0 = { 0, -1, fn_1_4C8 };
M748_PTMF lbl_1_data_C = { 0, -1, fn_1_5D4 };
const u32 lbl_1_rodata_50[4] = { 1, 2, 4, 8 };

M748_ITEM *fn_1_0(M748_ITEM *item, M748_MODEL *src, HuVecF *pos, s32 kind, s32 id)
{
    M748_LINKNODE *node = &item->node;

    fn_1_1E610(node);
    item->alive = 1;
    item->dead = 0;
    item->pos = *pos;
    item->kind = kind;
    item->id = id;
    fn_1_2025C(&item->model, src);
    fn_1_1E6D4(&item->node, &lbl_1_bss_C);
    fn_1_2079C(&item->model, 3);
    fn_1_207D4(&item->model, 0xF);
    fn_1_20408(&item->model, 0x4000);
    fn_1_20408(&item->model, 0x40000002);
    fn_1_20440(&item->model, 1);
    fn_1_20528(&item->model, &item->pos);
    item->rot.x = item->rot.y = item->rot.z = 0.0f;
    item->frame = fn_1_22B2C();
    M748_SETSTATE(item, lbl_1_data_0);
    return item;
}

M748_MODEL *fn_1_150(M748_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            fn_1_203C0(model, -1);
        }
        if (del > 0) {
            fn_1_1371C(model);
        }
    }
    return model;
}

M748_LINKNODE *fn_1_1B0(M748_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1E61C(node, 0);
        if (del > 0) {
            fn_1_1371C(node);
        }
    }
    return node;
}

static inline void M748_ItemDelete(M748_ITEM *item)
{
    if (&item->model && &item->model) {
        fn_1_203C0(&item->model, -1);
    }
    if (item) {
        fn_1_1E61C(&item->node, 0);
    }
    fn_1_1371C(item);
}

/* Deletes every item. */
void fn_1_208(void)
{
    u8 empty;

    do {
        M748_LINKNODE *node = lbl_1_bss_C.next;
        M748_ITEM *item = (M748_ITEM *)node;
        if (item) {
            M748_ItemDelete(item);
        }
        empty = 0;
        if (lbl_1_bss_C.prev == &lbl_1_bss_C && lbl_1_bss_C.prev == lbl_1_bss_C.next) {
            empty = 1;
        }
    } while (!empty);
}

void fn_1_2F4(void)
{
    fn_1_C58(&lbl_1_bss_C, (void (*)(void *))fn_1_324);
}

void fn_1_324(M748_ITEM *item)
{
    M748_CALLPTMF1(item->state, item);
    if (!item->dead) {
        fn_1_3BC(item);
    }
    else if (item) {
        M748_ItemDelete(item);
    }
}

/* Bobs the item up and down. */
void fn_1_3BC(M748_ITEM *item)
{
    float angle;
    HuVecF pos;

    item->frame++;
    angle = 360.0f * ((item->frame & 0x7F) / 127.0f) - 180.0f;
    pos.x = item->pos.x;
    pos.y = item->pos.y + 100.0 * sin(3.141592653589793 * angle / 180.0);
    pos.z = item->pos.z;
    fn_1_205B8(&item->model, &item->rot);
    fn_1_20528(&item->model, &pos);
}

/* A sparkling item throws off a sparkle now and then. */
void fn_1_4C8(M748_ITEM *item)
{
    void *obj;

    if (item->kind == 1 && (fn_1_22B2C() & 0xF) == 0) {
        obj = fn_1_1361C(0x10);
        if (obj) {
            obj = fn_1_6568(obj, &item->pos);
        }
    }
}

static inline void M748_ItemTake(M748_ITEM *item)
{
    item->alive = 0;
    fn_1_20440(&item->model, 0x40000002);
    fn_1_20440(&item->model, 0x40000001);
    fn_1_212BC(&item->model, 0.0f);
    M748_SETSTATE(item, lbl_1_data_C);
}

void fn_1_538(M748_ITEM *item)
{
    M748_ItemTake(item);
}

void fn_1_5D4(M748_ITEM *item)
{
    if (fn_1_2170C(&item->model)) {
        item->dead = 1;
    }
}

void fn_1_618(M748_ITEM *item) { }

static inline M748_ITEM *M748_ItemFirst(void)
{
    M748_LINKNODE *node = lbl_1_bss_C.prev;
    M748_LINKNODE *n = node;
    return (M748_ITEM *)n;
}

/* The nearest item closer than maxDist: its position and id, or -1. */
s32 fn_1_61C(HuVecF *out, HuVecF *from, float maxDist)
{
    float best = 28000.0f;
    s32 id = -1;
    M748_ITEM *it = M748_ItemFirst();
    M748_LINKNODE *end = &lbl_1_bss_C;

    while ((M748_LINKNODE *)it != end) {
        if (it->alive) {
            HuVecF d;
            float dist;
            PSVECSubtract(from, &it->pos, &d);
            dist = PSVECMag(&d);
            if (best > dist && dist < maxDist) {
                best = dist;
                out->x = it->pos.x;
                out->y = it->pos.y;
                out->z = it->pos.z;
                id = it->id;
            }
        }
        {
            M748_LINKNODE *next = it->node.prev;
            it = (M748_ITEM *)next;
        }
    }
    return id;
}

/* A random item still out: its position and id, or -1. */
s32 fn_1_728(HuVecF *out)
{
    M748_ITEM *it = M748_ItemFirst();
    M748_LINKNODE *end = &lbl_1_bss_C;
    s32 count = 0;
    s32 id = -1;
    s32 n;

    while ((M748_LINKNODE *)it != end) {
        if (it->alive) {
            count++;
        }
        {
            M748_LINKNODE *next = it->node.prev;
            it = (M748_ITEM *)next;
        }
    }
    n = (count * (u16)fn_1_22B2C()) >> 16;
    it = M748_ItemFirst();
    end = &lbl_1_bss_C;
    while ((M748_LINKNODE *)it != end) {
        if (it->alive && --n < 0) {
            out->x = it->pos.x;
            out->y = it->pos.y;
            out->z = it->pos.z;
            id = it->id;
            break;
        }
        {
            M748_LINKNODE *next = it->node.prev;
            it = (M748_ITEM *)next;
        }
    }
    return id;
}

/* Takes every item within 600 of from; returns the kind of the last one. */
s32 fn_1_81C(HuVecF *from)
{
    M748_ITEM *it = M748_ItemFirst();
    M748_LINKNODE *end = &lbl_1_bss_C;
    s32 kind = -1;

    while ((M748_LINKNODE *)it != end) {
        if (it->alive) {
            HuVecF d;
            float dist;
            PSVECSubtract(from, &it->pos, &d);
            dist = PSVECMag(&d);
            if (dist < 600.0f) {
                M748_ItemTake(it);
                kind = it->kind;
            }
        }
        {
            M748_LINKNODE *next = it->node.prev;
            it = (M748_ITEM *)next;
        }
    }
    return kind;
}

/* The position of the item with this id. */
BOOL fn_1_95C(HuVecF *out, s32 id)
{
    BOOL found = FALSE;
    M748_ITEM *it;
    M748_LINKNODE *end;

    if (id < 0) {
        return found;
    }
    it = M748_ItemFirst();
    end = &lbl_1_bss_C;
    while ((M748_LINKNODE *)it != end) {
        if (it->id == id) {
            out->x = it->pos.x;
            out->y = it->pos.y;
            out->z = it->pos.z;
            found = TRUE;
        }
        {
            M748_LINKNODE *next = it->node.prev;
            it = (M748_ITEM *)next;
        }
    }
    return found;
}

/* Takes every item. */
void fn_1_9F8(void)
{
    M748_ITEM *it = M748_ItemFirst();
    M748_LINKNODE *end = &lbl_1_bss_C;

    while ((M748_LINKNODE *)it != end) {
        if (it->alive) {
            M748_ItemTake(it);
        }
        {
            M748_LINKNODE *next = it->node.prev;
            it = (M748_ITEM *)next;
        }
    }
}

BOOL fn_1_AD4(HuVecF *a, HuVecF *b)
{
    float dx = b->x - a->x;
    double dz = b->z - a->z;
    return dx * dx < 36000000.0;
}

static inline void *M748_GetCams(void)
{
    void *cams = lbl_1_bss_18;
    return cams;
}

/* Shows each item only in the views of players near it. */
void fn_1_B28(void)
{
    HuVecF pos[4];
    M748_ITEM *it;
    M748_LINKNODE *end;
    s32 i;
    u32 mask;

    fn_1_5C44(M748_GetCams(), pos);
    it = M748_ItemFirst();
    end = &lbl_1_bss_C;
    while ((M748_LINKNODE *)it != end) {
        mask = 0;
        for (i = 0; i < 4; i++) {
            float dx = it->pos.x - pos[i].x;
            double dz = it->pos.z - pos[i].z;
            if (dx * dx < 36000000.0) {
                mask |= lbl_1_rodata_50[i];
            }
        }
        if (mask == 0) {
            fn_1_20408(&it->model, 1);
        }
        else {
            fn_1_207D4(&it->model, mask);
            fn_1_20440(&it->model, 1);
        }
        {
            M748_LINKNODE *next = it->node.prev;
            it = (M748_ITEM *)next;
        }
    }
}

void fn_1_C58(M748_LINKNODE *head, void (*func)(void *))
{
    M748_LINKNODE *end = head;
    M748_LINKNODE *first = head->prev;
    M748_LINKNODE *f = first;
    fn_1_CB8(f, end, func);
}

void fn_1_CB8(M748_LINKNODE *it, M748_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M748_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

void fn_1_D18(void)
{
    M748_LINKNODE *head = &lbl_1_bss_C;
    fn_1_1E610(head);
    fn_1_1344C(head, (void (*)(void *, s32))fn_1_D70, &lbl_1_bss_0);
}

M748_LINKNODE *fn_1_D70(M748_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1E61C(node, 0);
        if (del > 0) {
            fn_1_1371C(node);
        }
    }
    return node;
}
