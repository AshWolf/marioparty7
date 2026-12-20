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

/* ---- the minigame object and its script (second file) ---- */

M748_THREAD *fn_1_2379C(M748_THREAD *th, u32 stackSize);
M748_THREAD *fn_1_23818(M748_THREAD *th, s16 del);
s32 fn_1_238C4(M748_THREAD *th, s32 value);
s32 fn_1_23948(M748_THREAD *th, s32 value);
M748_TIMER *fn_1_23E44(M748_TIMER *timer, s32 type);
M748_TIMER *fn_1_23EDC(M748_TIMER *timer, s16 del);
void fn_1_23F30(M748_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime);
void fn_1_240D8(M748_TIMER *timer, s32 offType);
void fn_1_2418C(M748_TIMER *timer);
u8 fn_1_24224(M748_TIMER *timer);

extern void *lbl_1_data_18[];
s32 lbl_1_bss_20;
s32 lbl_1_bss_24;
s32 lbl_1_bss_28;

M748_GAME *fn_1_DC8(M748_GAME *game)
{
    fn_1_1F308(&game->core);
    fn_1_2379C(&game->thread, 0x8000);
    game->core.vtbl = lbl_1_data_18;
    game->thread.vtbl = lbl_1_data_18 + 6;
    fn_1_1C1C4(&game->man);
    fn_1_23E44(&game->timer, 0);
    return game;
}

M748_GAME *fn_1_E3C(M748_GAME *game, s16 del)
{
    if (game) {
        game->core.vtbl = lbl_1_data_18;
        game->thread.vtbl = lbl_1_data_18 + 6;
        fn_1_23EDC(&game->timer, -1);
        fn_1_1C2D4(&game->man, -1);
        fn_1_23818(&game->thread, 0);
        fn_1_1F38C(&game->core, 0);
        if (del > 0) {
            fn_1_1371C(game);
        }
    }
    return game;
}

static inline void *M748_New(u32 size, void *(*ctor)(void *))
{
    void *obj = fn_1_1361C(size);
    if (obj) {
        obj = ctor(obj);
    }
    return obj;
}

void fn_1_ED4(M748_GAME *game)
{
    void *obj;
    s32 i;

    fn_1_22AFC(OSGetTick());
    obj = fn_1_1361C(0x18);
    if (obj) {
        obj = fn_1_7928(obj);
    }
    obj = fn_1_1361C(0x168);
    if (obj) {
        obj = fn_1_3C20(obj);
    }
    obj = fn_1_1361C(0xC4);
    if (obj) {
        obj = fn_1_D56C(obj);
    }
    obj = fn_1_1361C(0x18);
    if (obj) {
        obj = fn_1_5DB0(obj);
    }
    for (i = 0; i < 4; i++) {
        obj = fn_1_1361C(0xC0);
        if (obj) {
            obj = fn_1_8EB8(obj, i);
        }
    }
    obj = fn_1_1361C(0x2A0);
    if (obj) {
        obj = fn_1_1FF0(obj);
    }
    obj = fn_1_1361C(0x18);
    if (obj) {
        obj = fn_1_75F0(obj);
    }
    obj = fn_1_1361C(0x1C);
    if (obj) {
        obj = fn_1_7CE8(obj);
    }
}

void fn_1_1020(M748_GAME *game)
{
    fn_1_238C4(&game->thread, 0);
    fn_1_1F110();
    fn_1_96FC();
    fn_1_1C788();
}

/* The script: channel 0 is the opening, 1 the start, 2 the race until time runs out, 3 the
 * finish and 4 the results. */
void fn_1_105C(M748_GAME *game)
{
    s32 se;
    s32 stream;

    fn_1_E3C8(1, 0x30, 0x50, 1.2f);
    se = fn_1_E348(0x66A);
    fn_1_1EFEC(0);
    fn_1_1FC24();
    while (!fn_1_1F084()) {
        fn_1_23948(&game->thread, 0);
    }
    stream = HuAudBGMPlay(0x36);
    fn_1_1EFEC(1);
    fn_1_1F888();
    while (!fn_1_1F948()) {
        fn_1_23948(&game->thread, 0);
    }
    fn_1_1EFEC(2);
    fn_1_23F30(&game->timer, fn_1_12E4(45), 0, 0);
    fn_1_240D8(&game->timer, 1);
    while (!fn_1_1290(game)) {
        fn_1_23948(&game->thread, 0);
    }
    fn_1_2418C(&game->timer);
    HuAudSStreamFadeOut(stream, 1000);
    fn_1_1190(game);
    fn_1_E370(se);
    fn_1_1FC7C();
    while (TRUE) {
        fn_1_23948(&game->thread, -1);
    }
}

void fn_1_1190(M748_GAME *game)
{
    s32 i;
    u8 win;
    s16 jingle;

    fn_1_1EFEC(3);
    fn_1_1F8E8();
    while (!fn_1_1F948()) {
        fn_1_23948(&game->thread, 0);
    }
    fn_1_97F8();
    if (_CheckFlag(0x30002)) {
        return;
    }
    fn_1_9EAC();
    fn_1_1EFEC(4);
    win = fn_1_9C50();
    if (fn_1_8C70()) {
        HuAudJinglePlay(0x69);
    }
    else {
        if (win) {
            jingle = 0x6A;
        }
        else {
            jingle = 0x68;
        }
        HuAudJinglePlay(jingle);
    }
    for (i = 0; i < lbl_1_bss_28; i++) {
        fn_1_23948(&game->thread, 0);
    }
}

u8 fn_1_1290(M748_GAME *game)
{
    return fn_1_24224(&game->timer);
}

void fn_1_12BC(M748_GAME *game) { }

void fn_1_12C0(M748_GAME *game)
{
    fn_1_8E14();
    fn_1_1F180();
}

s32 fn_1_12E4(s32 sec)
{
    return sec * 60;
}

void fn_1_12EC(void)
{
    lbl_1_bss_20 = 120;
    lbl_1_bss_24 = fn_1_1368(3.5);
    lbl_1_bss_28 = fn_1_1368(3.5);
}

double fn_1_1368(double sec)
{
    return sec * 60.0;
}

void fn_1_1384(void);

#ifdef __MWERKS__
asm void fn_1_137C(void)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_105C
}

asm void fn_1_1384(void)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_E3C
}
#else
void fn_1_137C(void) { }
void fn_1_1384(void) { }
#endif

void *lbl_1_data_18[12] = { NULL, NULL, fn_1_E3C, fn_1_ED4, fn_1_1020, fn_1_12C0, NULL, NULL, fn_1_1384, fn_1_137C,
    fn_1_12BC, fn_1_105C };

/* ---- things flying across the field (third file) ---- */


M748_DTORLINK lbl_1_bss_48;
M748_LINKNODE lbl_1_bss_54;
s8 lbl_1_bss_5C;
M748_PTMF lbl_1_data_48 = { 0, -1, fn_1_18EC };
HuVecF lbl_1_data_54 = { 0.0f, 0.0f, 0.0f };
M748_PTMF lbl_1_data_60 = { 0, -1, fn_1_1AA0 };
const HuVecF lbl_1_rodata_78 = { 0.0f, 0.0f, -21000.0f };

/* A random point on the ring the flyers start from; returns the heading toward the middle. */
float fn_1_138C(HuVecF *pos)
{
    Mtx mtx;
    float angle = 360.0f * fn_1_22BB0() - 180.0f;

    PSMTXRotRad(mtx, 'y', 0.017453292f * angle);
    PSMTXMultVec(mtx, &lbl_1_rodata_78, pos);
    pos->y = 2000.0f;
    angle += 30.0f * fn_1_22BB0() - 15.0f;
    if (angle > 180.0f) {
        angle -= 360.0f;
    }
    if (angle < -180.0f) {
        angle += 360.0f;
    }
    return angle;
}

M748_FLYER *fn_1_149C(M748_FLYER *fly, M748_MODEL *src)
{
    M748_LINKNODE *node = &fly->node;
    Mtx mtx;
    float angle;

    fn_1_1E610(node);
    fly->alive = 1;
    fly->dead = 0;
    fn_1_2025C(&fly->model, src);
    fn_1_1E6D4(&fly->node, &lbl_1_bss_54);
    fn_1_2079C(&fly->model, 3);
    fn_1_207D4(&fly->model, 0xF);
    fn_1_20408(&fly->model, 0x4000);
    fn_1_2071C(&fly->model, 2.0f);
    fn_1_20440(&fly->model, 1);
    fly->rot.z = fly->rot.x = 0.0f;
    angle = 360.0f * fn_1_22BB0() - 180.0f;
    PSMTXRotRad(mtx, 'y', 0.017453292f * angle);
    PSMTXMultVec(mtx, &lbl_1_rodata_78, &fly->pos);
    fly->pos.y = 2000.0f;
    angle += 30.0f * fn_1_22BB0() - 15.0f;
    if (angle > 180.0f) {
        angle -= 360.0f;
    }
    if (angle < -180.0f) {
        angle += 360.0f;
    }
    fly->rot.y = angle;
    fn_1_18AC(fly);
    M748_SETSTATE(fly, lbl_1_data_48);
    return fly;
}

M748_LINKNODE *fn_1_16A0(M748_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1E61C(node, 0);
        if (del > 0) {
            fn_1_1371C(node);
        }
    }
    return node;
}

static inline void M748_FlyerDelete(M748_FLYER *fly)
{
    if (&fly->model && &fly->model) {
        fn_1_203C0(&fly->model, -1);
    }
    if (fly) {
        fn_1_1E61C(&fly->node, 0);
    }
    fn_1_1371C(fly);
}

void fn_1_16F8(void)
{
    u8 empty;

    do {
        M748_LINKNODE *node = lbl_1_bss_54.next;
        M748_FLYER *fly = (M748_FLYER *)node;
        if (fly) {
            M748_FlyerDelete(fly);
        }
        empty = 0;
        if (lbl_1_bss_54.prev == &lbl_1_bss_54 && lbl_1_bss_54.prev == lbl_1_bss_54.next) {
            empty = 1;
        }
    } while (!empty);
}

void fn_1_17E4(void)
{
    fn_1_1CDC(&lbl_1_bss_54, (void (*)(void *))fn_1_1814);
}

void fn_1_1814(M748_FLYER *fly)
{
    M748_CALLPTMF1(fly->state, fly);
    if (!fly->dead) {
        fn_1_18AC(fly);
    }
    else if (fly) {
        M748_FlyerDelete(fly);
    }
}

void fn_1_18AC(M748_FLYER *fly)
{
    fn_1_205B8(&fly->model, &fly->rot);
    fn_1_20528(&fly->model, &fly->pos);
}

/* Flies forward, dropping a feather every fourth frame, until far outside the field. */
void fn_1_18EC(M748_FLYER *fly)
{
    Mtx mtx;
    void *obj;

    if (lbl_1_bss_5C == 0) {
        lbl_1_data_54.z = 6000.0f / fn_1_1CC8(1.0f);
        lbl_1_bss_5C = 1;
    }
    if ((fly->frame & 3) == 0) {
        obj = fn_1_1361C(0x10);
        if (obj) {
            obj = fn_1_6B60(obj, &fly->pos);
        }
    }
    fly->frame++;
    PSMTXRotRad(mtx, 'y', 0.017453292f * fly->rot.y);
    PSMTXMultVec(mtx, &lbl_1_data_54, &fly->vel);
    fly->pos.x += fly->vel.x;
    fly->pos.z += fly->vel.z;
    fn_1_205B8(&fly->model, &fly->rot);
    fn_1_20528(&fly->model, &fly->pos);
    if (676000000.0f < fly->pos.x * fly->pos.x + fly->pos.z * fly->pos.z) {
        fly->dead = 1;
    }
}

void fn_1_1A54(M748_FLYER *fly)
{
    fly->alive = 0;
    M748_SETSTATE(fly, lbl_1_data_60);
}

void fn_1_1AA0(M748_FLYER *fly)
{
    fly->dead = 1;
}

void fn_1_1AAC(M748_FLYER *fly) { }

static inline M748_FLYER *M748_FlyerFirst(void)
{
    M748_LINKNODE *node = lbl_1_bss_54.prev;
    M748_LINKNODE *n = node;
    return (M748_FLYER *)n;
}

/* Knocks down every flyer within 300 of from; TRUE if one was hit (its velocity in vel). */
u8 fn_1_1AB0(HuVecF *from, HuVecF *vel)
{
    M748_FLYER *it = M748_FlyerFirst();
    M748_LINKNODE *end = &lbl_1_bss_54;
    u8 hit = 0;
    void *obj;

    while ((M748_LINKNODE *)it != end) {
        if (it->alive) {
            HuVecF d;
            float dist;
            PSVECSubtract(from, &it->pos, &d);
            dist = PSVECMag(&d);
            if (dist < 300.0f) {
                it->alive = 0;
                M748_SETSTATE(it, lbl_1_data_60);
                vel->x = it->vel.x;
                vel->y = it->vel.y;
                vel->z = it->vel.z;
                hit = 1;
                obj = fn_1_1361C(0x10);
                if (obj) {
                    obj = fn_1_5FDC(obj, &it->pos);
                }
            }
        }
        {
            M748_LINKNODE *next = it->node.prev;
            it = (M748_FLYER *)next;
        }
    }
    return hit;
}

/* Knocks down every flyer. */
void fn_1_1BFC(void)
{
    M748_FLYER *it = M748_FlyerFirst();
    M748_LINKNODE *end = &lbl_1_bss_54;
    void *obj;

    while ((M748_LINKNODE *)it != end) {
        if (it->alive) {
            it->alive = 0;
            M748_SETSTATE(it, lbl_1_data_60);
            obj = fn_1_1361C(0x10);
            if (obj) {
                obj = fn_1_5FDC(obj, &it->pos);
            }
        }
        {
            M748_LINKNODE *next = it->node.prev;
            it = (M748_FLYER *)next;
        }
    }
}

float fn_1_1CC8(float sec)
{
    return 60.0f * sec;
}

void fn_1_1CDC(M748_LINKNODE *head, void (*func)(void *))
{
    M748_LINKNODE *end = head;
    M748_LINKNODE *first = head->prev;
    M748_LINKNODE *f = first;
    fn_1_1D3C(f, end, func);
}

void fn_1_1D3C(M748_LINKNODE *it, M748_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M748_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

void fn_1_1D9C(void)
{
    M748_LINKNODE *head = &lbl_1_bss_54;
    fn_1_1E610(head);
    fn_1_1344C(head, (void (*)(void *, s32))fn_1_1DF4, &lbl_1_bss_48);
}

M748_LINKNODE *fn_1_1DF4(M748_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1E61C(node, 0);
        if (del > 0) {
            fn_1_1371C(node);
        }
    }
    return node;
}

/* ---- the game's entry point (fourth file) ---- */

void ObjectSetup(void)
{
    M748_GAME *game = fn_1_1361C(0x3A0);
    M748_GAME *made;
    if (game) {
        game = fn_1_DC8(game);
    }
    made = game;
    fn_1_1F494(&made->core, 1, 0x2000);
}

s32 lbl_1_bss_60;
s32 lbl_1_bss_64;
s32 lbl_1_bss_68;

void fn_1_1EAC(void)
{
    lbl_1_bss_60 = fn_1_12E4(2);
    lbl_1_bss_64 = fn_1_1368(3.5);
    lbl_1_bss_68 = fn_1_1368(3.5);
}

/* ---- the field and the items scattered over it (fifth file) ---- */


extern M748_LINKNODE lbl_1_bss_48C;
M748_FIELD *lbl_1_bss_38;
double lbl_1_bss_70;
s8 lbl_1_bss_78;
void *lbl_1_data_80[5] = { NULL, NULL, fn_1_2394, fn_1_3A8C, fn_1_3A68 };
void *lbl_1_data_94[5] = { NULL, NULL, fn_1_3B58, NULL, fn_1_3C1C };

/* The kind of each of the 40 items: 0 to 3 pick one of four item models, 4 the sparkling one.
 * The original table has 32 entries and is read up to 40, past its end into the doubles 0.0,
 * 0.5, 3.0 and 14000.0 that follow it; the last eight entries keep those words. */
const s32 lbl_1_rodata_E8[40] = { 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3,
    3, 3, 4, 4, 4, 0, 0, 0, 0x3FE00000, 0, 0x40080000, 0, 0x40CB5800, 0 };

/* A random point inside the ring, 2000 up. */
void fn_1_1F2C(HuVecF *pos)
{
    Mtx mtx;
    HuVecF v;
    float angle = 360.0f * fn_1_22BB0() - 180.0f;

    PSMTXRotRad(mtx, 'y', 0.017453292f * angle);
    v.x = v.y = 0.0f;
    v.z = 14000.0f * fn_1_22BB0();
    PSMTXMultVec(mtx, &v, pos);
    pos->y = 2000.0f;
}

static inline void M748_ListenerInit(M748_LISTENER *listener)
{
    M748_LISTENER *l = listener;
    M748_LINKNODE *node = &l->node;
    fn_1_1E610(node);
    l->vtbl = lbl_1_data_94;
    l->eventId = 0;
    fn_1_1E6D4(&l->node, &lbl_1_bss_48C);
}

M748_FIELD *fn_1_1FF0(M748_FIELD *field)
{
    u8 *base;
    s32 i;
    s32 kind;
    Mtx mtx;
    HuVecF v;
    float angle;
    void *item;

    M748_ListenerInit(&field->listener);
    base = (u8 *)&field->model;
    if (base) {
        base -= 0x10;
    }
    lbl_1_bss_38 = (M748_FIELD *)base;
    fn_1_20040(&field->model, (HU3D_MODEL_HOOK)fn_1_3AF4);
    field->listener.vtbl = lbl_1_data_80;
    fn_1_1FF5C(&field->items[0], 0x7E0012);
    fn_1_1FF5C(&field->items[1], 0x7E0013);
    fn_1_1FF5C(&field->items[2], 0x7E0014);
    fn_1_1FF5C(&field->items[3], 0x7E0015);
    fn_1_1FF5C(&field->items[4], 0x7E0016);
    fn_1_20948(&field->model, field);
    fn_1_2079C(&field->model, 1);
    for (i = 0; i < 40; i++) {
        field->kinds[i] = lbl_1_rodata_E8[i];
        angle = 360.0f * fn_1_22BB0() - 180.0f;
        PSMTXRotRad(mtx, 'y', 0.017453292f * angle);
        v.x = v.y = 0.0f;
        v.z = 14000.0f * fn_1_22BB0();
        PSMTXMultVec(mtx, &v, &field->pos[i]);
        field->pos[i].y = 2000.0f;
    }
    fn_1_2BF4(field);
    for (i = 0; i < 40; i++) {
        switch (field->kinds[i]) {
            case 0:
                item = fn_1_1361C(sizeof(M748_ITEM));
                if (item) {
                    item = fn_1_0(item, &field->items[1], &field->pos[i], 0, i);
                }
                break;
            case 1:
                item = fn_1_1361C(sizeof(M748_ITEM));
                if (item) {
                    item = fn_1_0(item, &field->items[2], &field->pos[i], 0, i);
                }
                break;
            case 2:
                item = fn_1_1361C(sizeof(M748_ITEM));
                if (item) {
                    item = fn_1_0(item, &field->items[3], &field->pos[i], 0, i);
                }
                break;
            case 3:
                item = fn_1_1361C(sizeof(M748_ITEM));
                if (item) {
                    item = fn_1_0(item, &field->items[4], &field->pos[i], 0, i);
                }
                break;
            case 4:
                item = fn_1_1361C(sizeof(M748_ITEM));
                if (item) {
                    item = fn_1_0(item, &field->items[0], &field->pos[i], 1, i);
                }
                break;
        }
    }
    fn_1_20408(&field->items[0], 1);
    fn_1_20408(&field->items[1], 1);
    fn_1_20408(&field->items[2], 1);
    fn_1_20408(&field->items[3], 1);
    fn_1_20408(&field->items[4], 1);
    return field;
}

static inline void M748_ModelKill(M748_MODEL *model)
{
    if (model && model) {
        fn_1_203C0(model, -1);
    }
}

M748_FIELD *fn_1_2394(M748_FIELD *field, s16 del)
{
    if (field) {
        field->listener.vtbl = lbl_1_data_80;
        fn_1_208();
        M748_ModelKill(&field->items[4]);
        M748_ModelKill(&field->items[3]);
        M748_ModelKill(&field->items[2]);
        M748_ModelKill(&field->items[1]);
        M748_ModelKill(&field->items[0]);
        M748_ModelKill(&field->model);
        if (&field->model) {
            lbl_1_bss_38 = NULL;
        }
        if (field) {
            field->listener.vtbl = lbl_1_data_94;
            if (field) {
                fn_1_1E61C(&field->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_1371C(field);
        }
    }
    return field;
}

/* Pulls a point back inside the ring of radius 14000. */
void fn_1_250C(HuVecF *pos)
{
    float x = pos->x;
    float z = pos->z;
    double len = sqrt(x * x + z * z);

    if (len > 14000.0) {
        pos->x = 14000.0 * (x / len);
        pos->z = 14000.0 * (z / len);
    }
}

static inline double M748_MinDist(void)
{
    if (lbl_1_bss_78 == 0) {
        lbl_1_bss_70 = 2000.0;
        lbl_1_bss_78 = 1;
    }
    return lbl_1_bss_70;
}

/* How far to move a and b apart so they end up at least 2000 apart. */
void fn_1_2750(void *self, HuVecF *a, HuVecF *b, HuVecF *outA, HuVecF *outB)
{
    float dx;
    float dz;
    double dist;
    double k;
    float angle;
    float c;
    float s;

    M748_MinDist();
    dx = b->x - a->x;
    dz = b->z - a->z;
    dist = sqrt(dx * dx + dz * dz);
    if (dist > lbl_1_bss_70) {
        outA->x = 0.0f;
        outA->y = 0.0f;
        outA->z = 0.0f;
        outB->x = 0.0f;
        outB->y = 0.0f;
        outB->z = 0.0f;
    }
    else if (dist < 1.0) {
        angle = 360.0f * fn_1_22BB0() - 180.0f;
        c = lbl_1_bss_70 * cos(3.141592653589793 * angle / 180.0);
        s = lbl_1_bss_70 * sin(3.141592653589793 * angle / 180.0);
        outA->x = c;
        outA->z = s;
        outB->x = -c;
        outB->z = -s;
    }
    else {
        k = 0.5 * lbl_1_bss_70 / dist;
        outA->x = k * (a->x - b->x);
        outA->z = k * (a->z - b->z);
        outB->x = k * (b->x - a->x);
        outB->z = k * (b->z - a->z);
        printf("%f %f /  %f %f\n", outA->x, outA->x, outB->x, outB->x);
    }
}

/* Spreads the items out: ten passes, each pushing every item away from the four start
 * points and from every other item, then back inside the ring. */
void fn_1_2BF4(M748_FIELD *field)
{
    HuVecF starts[4];
    HuVecF outA;
    HuVecF outB;
    s32 pass;
    s32 i;
    s32 j;
    s32 k;

    fn_1_95CC(starts);
    for (pass = 0; pass < 10; pass++) {
        for (i = 0; i < 40; i++) {
            for (j = 0; j < 4; j++) {
                fn_1_2750(NULL, &field->pos[i], &starts[j], &outA, &outB);
                field->pos[i].x += outA.x;
                field->pos[i].z += outA.z;
                field->pos[i].x += outA.x;
                field->pos[i].z += outA.z;
                field->pos[i].x += outA.x;
                field->pos[i].z += outA.z;
            }
            for (k = 0; k < 40; k++) {
                fn_1_2750(NULL, &field->pos[i], &field->pos[k], &outA, &outB);
                field->pos[i].x += outA.x;
                field->pos[i].z += outA.z;
                fn_1_250C(&field->pos[i]);
            }
        }
    }
}

void fn_1_3A68(M748_FIELD *field)
{
    fn_1_2F4();
    fn_1_B28();
}

void fn_1_3A8C(M748_FIELD *field, s32 ch)
{
    field->listener.eventId &= ~(1 << ch);
    switch (ch) {
        case 0:
            break;
        case 3:
            fn_1_9F8();
            break;
        case 5:
            break;
    }
}

void fn_1_3AF4(HU3D_MODEL *model, Mtx *mtx) { }

void fn_1_3AF8(M748_FIELD *field) { }

void *fn_1_3AFC(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_38 = NULL;
        if (del > 0) {
            fn_1_1371C(obj);
        }
    }
    return obj;
}

M748_LISTENER *fn_1_3B58(M748_LISTENER *listener, s16 del)
{
    if (listener) {
        listener->vtbl = lbl_1_data_94;
        if (listener) {
            fn_1_1E61C(&listener->node, 0);
        }
        if (del > 0) {
            fn_1_1371C(listener);
        }
    }
    return listener;
}

M748_LINKNODE *fn_1_3BC4(M748_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1E61C(node, 0);
        if (del > 0) {
            fn_1_1371C(node);
        }
    }
    return node;
}

void fn_1_3C1C(M748_LISTENER *listener) { }

/* ---- the split-screen cameras ---- */

extern void *lbl_1_data_F0[];
extern M748_PTMF lbl_1_data_A8;
extern M748_PTMF lbl_1_data_B4;
extern M748_PTMF lbl_1_data_C0;
const u32 lbl_1_rodata_1A8[4] = { 1, 2, 4, 8 };
const HuVecF lbl_1_rodata_1B8 = { 0.0f, 2800.0f, 3000.0f };
const HuVecF lbl_1_rodata_1C4 = { 0.0f, 1.0f, 0.0f };
const HuVecF lbl_1_rodata_1D0 = { 0.0f, 0.0f, 200.0f };
float lbl_1_bss_80[4];
float lbl_1_bss_90;
s8 lbl_1_bss_94;

M748_CAMS *fn_1_3C20(M748_CAMS *cams)
{
    u8 *base;
    s32 i;
    s32 j;
    M748_VIEW *view;

    M748_ListenerInit(&cams->listener);
    base = (u8 *)&cams->w;
    if (base) {
        base -= 0x10;
    }
    lbl_1_bss_18 = base;
    cams->listener.vtbl = lbl_1_data_F0;
    cams->target = -1;
    for (i = 0; i < 4; i++) {
        view = &cams->views[i];
        view->cam.pos.x = lbl_1_rodata_1B8.x;
        view->cam.pos.y = lbl_1_rodata_1B8.y;
        view->cam.pos.z = lbl_1_rodata_1B8.z;
        view->cam.up.x = lbl_1_rodata_1C4.x;
        view->cam.up.y = lbl_1_rodata_1C4.y;
        view->cam.up.z = lbl_1_rodata_1C4.z;
        view->cam.target.x = lbl_1_rodata_1D0.x;
        view->cam.target.y = lbl_1_rodata_1D0.y;
        view->cam.target.z = lbl_1_rodata_1D0.z;
        view->flag = 0;
        cams->frame = 0;
        Hu3DCameraCreate(lbl_1_rodata_1A8[i]);
        Hu3DCameraPerspectiveSet(lbl_1_rodata_1A8[i], 45.0f, 100.0f, 20000.0f, 1.2f);
    }
    fn_1_1173C(2);
    for (j = 0; j < 4; j++) {
        lbl_1_bss_80[j] = 1.0f;
    }
    fn_1_403C(cams, 640.0f, 480.0f);
    cams->frame = 0;
    M748_SETSTATE(cams, lbl_1_data_A8);
    return cams;
}

static inline void M748_SetView(s32 no, float x, float y, float w, float h)
{
    if (x < 0.0f) {
        x = 0.0f;
    }
    if (y < 0.0f) {
        y = 0.0f;
    }
    if (x > 640.0f) {
        x = 640.0f;
    }
    if (y > 480.0f) {
        y = 480.0f;
    }
    if (w < 0.0f) {
        w = 0.0f;
    }
    if (h < 0.0f) {
        h = 0.0f;
    }
    if (w > 640.0f) {
        w = 640.0f;
    }
    if (h > 480.0f) {
        h = 480.0f;
    }
    fn_1_10FB8(lbl_1_rodata_1A8[no], x, x + w, y, y + h);
}

void fn_1_3E74(M748_CAMS *cams, s32 no, float x, float y, float w, float h)
{
    M748_SetView(no, x, y, w, h);
}

/* Splits the screen four ways at (w, h). */
void fn_1_403C(M748_CAMS *cams, float w, float h)
{
    cams->w = w;
    cams->h = h;
    M748_SetView(0, 0.0f, 0.0f, w - 1.0f, h - 1.0f);
    M748_SetView(1, w + 1.0f, 0.0f, 639.0f - w, h - 1.0f);
    M748_SetView(2, 0.0f, h + 1.0f, w - 1.0f, 479.0f - h);
    M748_SetView(3, w + 1.0f, h + 1.0f, 639.0f - w, 479.0f - h);
}

/* Eases target and pos a tenth and a twentieth of the way toward the view's own. */
static inline void M748_Ease(M748_VIEW *view, HuVecF *target, HuVecF *pos)
{
    PSVECSubtract(target, &view->cam.target, target);
    PSVECScale(target, target, 0.1f);
    PSVECAdd(target, &view->cam.target, target);
    PSVECSubtract(pos, &view->cam.pos, pos);
    PSVECScale(pos, pos, 0.05f);
    PSVECAdd(pos, &view->cam.pos, pos);
}

void fn_1_484C(M748_CAMS *cams, s32 no, HuVecF *target, HuVecF *pos)
{
    M748_VIEW *view = &cams->views[no];
    M748_Ease(view, target, pos);
}

static inline void M748_Follow(M748_CAMS *cams, s32 no, HuVecF *target, HuVecF *pos)
{
    fn_1_9F14(no, target, pos);
    M748_Ease(&cams->views[no], target, pos);
}

void fn_1_4914(M748_CAMS *cams, s32 no, HuVecF *target, HuVecF *pos)
{
    HuVecF t;
    HuVecF p;
    M748_Follow(cams, no, &t, &p);
    target->x = t.x;
    target->y = t.y;
    target->z = t.z;
    pos->x = p.x;
    pos->y = p.y;
    pos->z = p.z;
}

void fn_1_4A20(M748_CAMS *cams, s32 no, HuVecF *target, HuVecF *pos)
{
    HuVecF t;
    HuVecF p;
    M748_Follow(cams, no, &t, &p);
    target->x = t.x;
    target->y = t.y;
    target->z = t.z;
    pos->x = p.x;
    pos->y = p.y;
    pos->z = p.z;
}

static inline void M748_FollowAll(M748_CAMS *cams)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        M748_VIEW *view = &cams->views[i];
        HuVecF t;
        HuVecF p;
        M748_Follow(cams, i, &t, &p);
        view->cam.target.x = t.x;
        view->cam.target.y = t.y;
        view->cam.target.z = t.z;
        view->cam.pos.x = p.x;
        view->cam.pos.y = p.y;
        view->cam.pos.z = p.z;
        fn_1_1427C(&view->cam, lbl_1_rodata_1A8[i]);
    }
}

void fn_1_4B2C(M748_CAMS *cams)
{
    M748_FollowAll(cams);
}

void fn_1_4C68(M748_CAMS *cams)
{
    M748_FollowAll(cams);
}

/* The debug camera, on the Z button. */
void fn_1_4DA4(M748_CAMS *cams)
{
    ((void (*)(M748_CAMERA *, s32))fn_1_1693C)(&cams->free, 0);
    if (HuPadBtnDown[0] & PAD_TRIGGER_Z) {
        M748_SETSTATE(cams, lbl_1_data_B4);
        fn_1_1427C(&cams->free, 1);
    }
}

/* The opening: the four views grow from the corner over a second. */
void fn_1_4E34(M748_CAMS *cams)
{
    float t;

    if (lbl_1_bss_94 == 0) {
        lbl_1_bss_90 = fn_1_1CC8(1.0f);
        lbl_1_bss_94 = 1;
    }
    t = cams->frame++;
    if (t > lbl_1_bss_90) {
        t = lbl_1_bss_90;
        M748_SETSTATE(cams, lbl_1_data_C0);
        cams->listener.eventId &= ~1;
    }
    fn_1_403C(cams, 640.0f - 320.0f * t / lbl_1_bss_90, 480.0f - 240.0f * t / lbl_1_bss_90);
    M748_FollowAll(cams);
}

extern M748_PTMF lbl_1_data_CC;
const float lbl_1_rodata_220[4] = { 0.0f, 270.0f, 90.0f, 180.0f };
const HuVecF lbl_1_rodata_258 = { 0.0f, 1.0f, 0.0f };
const HuVecF lbl_1_rodata_264 = { 0.0f, 2000.0f, -2000.0f };
float lbl_1_bss_98;
s8 lbl_1_bss_9C;
float lbl_1_bss_A0;
s8 lbl_1_bss_A4;

static inline float M748_StartPos(HuVecF *out, s32 no)
{
    float angles[4] = { 0.0f, 270.0f, 90.0f, 180.0f };
    float r = 10000.0f;
    float a = angles[no] - 45.0f;
    float rad;
    double s;
    double c;

    if (a > 180.0) {
        a -= 360.0;
    }
    rad = 3.141592653589793 * a / 180.0;
    s = r * sin(rad);
    c = r * -cos(rad);
    out->x = c;
    out->y = 2000.0f;
    out->z = s;
    a += 90.0f;
    if (a > 180.0) {
        a -= 360.0;
    }
    return a;
}

/* Where player no starts, on a ring of 10000; returns the heading. */
float fn_1_50CC(HuVecF *out, s32 no)
{
    return M748_StartPos(out, no);
}

/* The opening: each view swings round its player's start point over 2.5 seconds. */
void fn_1_5260(M748_CAMS *cams)
{
    s32 i;
    Mtx mtx;

    if (lbl_1_bss_9C == 0) {
        lbl_1_bss_98 = fn_1_1368(2.5);
        lbl_1_bss_9C = 1;
    }
    cams->frame++;
    if (cams->frame < lbl_1_bss_98) {
        HuVecF up = lbl_1_rodata_258;
        for (i = 0; i < 4; i++) {
            HuVecF start;
            HuVecF eye;
            float angle;
            M748_VIEW *view;

            M748_StartPos(&start, i);
            angle = -180.0f + 180.0f * cams->frame / lbl_1_bss_98;
            PSMTXRotRad(mtx, 'y', 0.017453292f * angle);
            PSMTXMultVec(mtx, &lbl_1_rodata_264, &eye);
            eye.x += start.x;
            eye.y += start.y;
            eye.z += start.z;
            view = &cams->views[i];
            view->cam.pos.x = eye.x;
            view->cam.pos.y = eye.y;
            view->cam.pos.z = eye.z;
            view->cam.up.x = up.x;
            view->cam.up.y = up.y;
            view->cam.up.z = up.z;
            view->cam.target.x = start.x;
            view->cam.target.y = start.y;
            view->cam.target.z = start.z;
            fn_1_1427C(&view->cam, lbl_1_rodata_1A8[i]);
        }
    }
    else {
        cams->frame = 0;
        M748_SETSTATE(cams, lbl_1_data_CC);
        fn_1_403C(cams, 640.0f, 480.0f);
    }
}

/* Follows the players; once a winner is known, that player's view grows to fill the screen
 * over two seconds while the others fade. */
void fn_1_5674(M748_CAMS *cams)
{
    float t;
    float w;
    float h;
    s32 i;

    M748_FollowAll(cams);
    if (cams->target < 0) {
        return;
    }
    if (lbl_1_bss_A4 == 0) {
        lbl_1_bss_A0 = fn_1_1CC8(2.0f);
        lbl_1_bss_A4 = 1;
    }
    t = cams->frame++;
    if (t > lbl_1_bss_A0) {
        t = lbl_1_bss_A0;
    }
    t /= lbl_1_bss_A0;
    w = 320.0f;
    h = 240.0f;
    fn_1_11878(FALSE);
    switch (cams->target) {
        case 0:
            w = 320.0 + 320.0 * t;
            h = 240.0 + 240.0 * t;
            fn_1_118B4(1);
            break;
        case 1:
            w = 320.0 - 320.0 * t;
            h = 240.0 + 240.0 * t;
            fn_1_118B4(2);
            break;
        case 2:
            w = 320.0 + 320.0 * t;
            h = 240.0 - 240.0 * t;
            fn_1_118B4(4);
            break;
        case 3:
            w = 320.0 - 320.0 * t;
            h = 240.0 - 240.0 * t;
            fn_1_118B4(8);
            break;
    }
    fn_1_403C(cams, w, h);
    for (i = 0; i < 4; i++) {
        lbl_1_bss_80[i] = 1.0 - t;
        if (lbl_1_bss_80[i] < 0.0f) {
            lbl_1_bss_80[i] = 0.0f;
        }
    }
    lbl_1_bss_80[cams->target] = 1.0f;
}

M748_PTMF lbl_1_data_A8 = { 0, -1, fn_1_5260 };
M748_PTMF lbl_1_data_B4 = { 0, -1, fn_1_4C68 };
M748_PTMF lbl_1_data_C0 = { 0, -1, fn_1_4C68 };
M748_PTMF lbl_1_data_CC = { 0, -1, fn_1_4E34 };
M748_PTMF lbl_1_data_D8 = { 0, -1, fn_1_5674 };
M748_PTMF lbl_1_data_E4 = { 0, -1, fn_1_4C68 };

/* Zooms in on the winner's view. */
void fn_1_5AE0(M748_CAMS *cams, s32 target)
{
    cams->target = target;
    M748_SETSTATE(cams, lbl_1_data_D8);
    cams->frame = 0;
}

void fn_1_5B30(M748_CAMS *cams, s32 ch)
{
    switch (ch) {
        case 0:
            break;
        case 1:
            cams->listener.eventId &= ~(1 << ch);
            break;
        case 2:
            M748_SETSTATE(cams, lbl_1_data_E4);
            cams->listener.eventId &= ~(1 << ch);
            break;
        case 3:
            cams->listener.eventId &= ~(1 << ch);
            break;
        case 4:
            cams->listener.eventId &= ~(1 << ch);
            break;
    }
}

void fn_1_5BFC(M748_CAMS *cams)
{
    if (fn_1_134D4(&cams->state)) {
        M748_CALLPTMF1(cams->state, cams);
    }
}

/* Each view's target (the player it follows). */
void fn_1_5C44(M748_CAMS *cams, HuVecF *out)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        out[i].x = cams->views[i].cam.target.x;
        out[i].y = cams->views[i].cam.target.y;
        out[i].z = cams->views[i].cam.target.z;
    }
}

M748_CAMS *fn_1_5CB8(M748_CAMS *cams, s16 del)
{
    if (cams) {
        cams->listener.vtbl = lbl_1_data_F0;
        if (&cams->w) {
            lbl_1_bss_18 = NULL;
        }
        if (cams) {
            cams->listener.vtbl = lbl_1_data_94;
            if (cams) {
                fn_1_1E61C(&cams->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_1371C(cams);
        }
    }
    return cams;
}

void *fn_1_5D54(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_18 = NULL;
        if (del > 0) {
            fn_1_1371C(obj);
        }
    }
    return obj;
}

void *lbl_1_data_F0[6] = { NULL, NULL, fn_1_5CB8, fn_1_5B30, fn_1_5BFC, NULL };

/* ---- the particle sprites and effects ---- */

extern void *lbl_1_data_108[];

M748_SPRITES *lbl_1_bss_14;
M748_DTORLINK lbl_1_bss_A8;
M748_LINKNODE lbl_1_bss_B4;
float lbl_1_bss_BC;
s8 lbl_1_bss_C0;
M748_DTORLINK lbl_1_bss_C4;
M748_LINKNODE lbl_1_bss_D0;
M748_DTORLINK lbl_1_bss_D8;
M748_LINKNODE lbl_1_bss_E4;
const u32 lbl_1_rodata_2B0[2] = { 0x7E0018, 0x7E0019 };

/* The colour of a burst particle by age: white through yellow and red to clear. */
const u32 lbl_1_rodata_2C0[53] = { 0xFFFFFFFF, 0xFFFFF0FF, 0xFFFFE0FF, 0xFFFFD0FF, 0xFFFFC0FF, 0xFFFFB0FF,
    0xFFFFA0FF, 0xFFFF90FF, 0xFFFF80FF, 0xFFFF70FF, 0xFFFF60FF, 0xFFFF50FF, 0xFFFF40FF, 0xFFFF30FF, 0xFFFF20FF,
    0xFFFF10FF, 0xFFFF00FF, 0xFFF000FF, 0xFFE000FF, 0xFFD000FF, 0xFFC000FF, 0xFFB000FF, 0xFFA000FF, 0xFF9000FF,
    0xFF8000FF, 0xFF7000FF, 0xFF6000FF, 0xFF5000FF, 0xFF4000FF, 0xFF3000FF, 0xFF2000FF, 0xFF1000FF, 0xFF0000FF,
    0xF00000FF, 0xE00000FF, 0xD00000FF, 0xC00000FF, 0xB00000FF, 0xA00000F0, 0x900000E0, 0x800000D0, 0x700000C0,
    0x600000B0, 0x500000A0, 0x40000080, 0x30000070, 0x20000060, 0x10000050, 0x00000040, 0x00000030, 0x00000020,
    0x00000010, 0x00000000 };
const HuVecF lbl_1_rodata_3B4 = { 0.0f, 0.0f, 300.0f };
const u32 lbl_1_rodata_3C0[8] = { 0xFFFFFFFF, 0xFFFFC0FF, 0xFFC0FFFF, 0xFFC0C0FF, 0xC0FFFFFF, 0xC0FFC0FF, 0xC0C0FFFF,
    0xFFFFFFFF };

M748_SPRITES *fn_1_5DB0(M748_SPRITES *spr)
{
    u8 *base;
    s32 i;

    M748_ListenerInit(&spr->listener);
    base = (u8 *)spr->anims;
    if (base) {
        base -= 0x10;
    }
    lbl_1_bss_14 = (M748_SPRITES *)base;
    spr->listener.vtbl = lbl_1_data_108;
    for (i = 0; i < 2; i++) {
        spr->anims[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_rodata_2B0[i], 0x10000000, 2));
        HuSprAnimLock(spr->anims[i]);
    }
    return spr;
}

M748_SPRITES *fn_1_5E94(M748_SPRITES *spr, s16 del)
{
    s32 i;

    if (spr) {
        spr->listener.vtbl = lbl_1_data_108;
        fn_1_617C();
        fn_1_6720();
        for (i = 0; i < 2; i++) {
            HuSprAnimKill(spr->anims[i]);
        }
        if (spr->anims) {
            lbl_1_bss_14 = NULL;
        }
        if (spr) {
            spr->listener.vtbl = lbl_1_data_94;
            if (spr) {
                fn_1_1E61C(&spr->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_1371C(spr);
        }
    }
    return spr;
}

static inline M748_SPRITES *M748_GetSprites(void)
{
    M748_SPRITES *spr = lbl_1_bss_14;
    return spr;
}

ANIMDATA *fn_1_5F64(s32 no)
{
    M748_SPRITES *spr = M748_GetSprites();
    return spr->anims[no];
}

void fn_1_5F9C(M748_SPRITES *spr, s32 ch)
{
    spr->listener.eventId &= ~(1 << ch);
}

void fn_1_5FB4(M748_SPRITES *spr)
{
    fn_1_624C();
    fn_1_67F0();
    fn_1_6DE8();
}

/* A burst of 30 sparks (the first effect list). */
M748_EFFECT *fn_1_5FDC(M748_EFFECT *eff, HuVecF *pos)
{
    M748_LINKNODE *node = &eff->node;
    ANIMDATA *anim;

    fn_1_1E610(node);
    fn_1_1E6D4(&eff->node, &lbl_1_bss_B4);
    anim = M748_GetSprites()->anims[0];
    eff->model = Hu3DParticleCreate(anim, 30);
    Hu3DModelPosSetV(eff->model, pos);
    Hu3DModelLayerSet(eff->model, 4);
    Hu3DParticleScaleSet(eff->model, 300.0f);
    Hu3DParticleHookSet(eff->model, fn_1_6300);
    Hu3DParticleTPLvlSet(eff->model, 0.0f);
    Hu3DParticleBlendModeSet(eff->model, 0);
    eff->unkC = 0;
    return eff;
}

M748_LINKNODE *fn_1_60BC(M748_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1E61C(node, 0);
        if (del > 0) {
            fn_1_1371C(node);
        }
    }
    return node;
}

M748_EFFECT *fn_1_6114(M748_EFFECT *eff, s16 del)
{
    if (eff) {
        Hu3DModelKill(eff->model);
        if (eff) {
            fn_1_1E61C(&eff->node, 0);
        }
        if (del > 0) {
            fn_1_1371C(eff);
        }
    }
    return eff;
}

static inline void M748_EffectDelete(M748_EFFECT *eff)
{
    Hu3DModelKill(eff->model);
    if (eff) {
        fn_1_1E61C(&eff->node, 0);
    }
    fn_1_1371C(eff);
}

static inline void M748_EffectKillAll(M748_LINKNODE *head)
{
    u8 empty;

    do {
        M748_LINKNODE *node = head->next;
        M748_EFFECT *eff = (M748_EFFECT *)node;
        if (eff) {
            M748_EffectDelete(eff);
        }
        empty = 0;
        if (head->prev == head && head->prev == head->next) {
            empty = 1;
        }
    } while (!empty);
}

void fn_1_617C(void)
{
    M748_EffectKillAll(&lbl_1_bss_B4);
}

void fn_1_624C(void)
{
    fn_1_71BC(&lbl_1_bss_B4, (void (*)(void *))fn_1_627C);
}

/* Deletes the effect once its particles are gone. */
void fn_1_627C(M748_EFFECT *eff)
{
    HU3D_PARTICLE *particle = Hu3DData[eff->model].hookData;
    if (particle->dataCnt < 0 && eff) {
        M748_EffectDelete(eff);
    }
}

static inline u8 M748_ColByte(u32 col, s32 shift)
{
    return col >> shift;
}

void fn_1_6300(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;
    HU3D_PARTICLE_DATA *data;
    u32 col;
    u32 r;
    u32 g;
    u32 b;
    u32 a;
    s32 alive;

    if (particle->count == 0) {
        for (data = particle->data; data != end; data++) {
            if (lbl_1_bss_C0 == 0) {
                lbl_1_bss_BC = 4000.0f / fn_1_1CC8(1.0f);
                lbl_1_bss_C0 = 1;
            }
            data->vel.x = lbl_1_bss_BC * fn_1_22C10(-1.0f, 1.0f);
            data->vel.y = lbl_1_bss_BC * fn_1_22C10(-1.0f, 1.0f);
            data->vel.z = lbl_1_bss_BC * fn_1_22C10(-1.0f, 1.0f);
            data->pos.x = data->pos.y = data->pos.z = 0.0f;
            data->color.r = 0xFF;
            data->color.g = 0xFF;
            data->color.b = 0xFF;
            data->color.a = 0xFF;
        }
    }
    col = lbl_1_rodata_2C0[particle->count];
    r = col >> 24;
    g = (col >> 16) & 0xFF;
    b = (col >> 8) & 0xFF;
    a = (col & 0xFF) >> 1;
    if (col == 0) {
        particle->dataCnt = -1;
    }
    alive = 0;
    for (data = particle->data; data != end; data++) {
        data->vel.y -= 0.27240694444444447;
        PSVECScale(&data->vel, &data->vel, 0.9f);
        PSVECAdd(&data->vel, &data->pos, &data->pos);
        data->color.r = r;
        data->color.g = g;
        data->color.b = b;
        if (a == 0) {
            data->scale = 0.0f;
        }
        data->color.a = a;
        alive++;
    }
    particle->emitCnt = alive;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

/* A single spark that flies off (the second effect list). */
M748_EFFECT *fn_1_6568(M748_EFFECT *eff, HuVecF *pos)
{
    M748_LINKNODE *node = &eff->node;
    ANIMDATA *anim;

    fn_1_1E610(node);
    fn_1_1E6D4(&eff->node, &lbl_1_bss_D0);
    anim = M748_GetSprites()->anims[1];
    eff->model = Hu3DParticleCreate(anim, 1);
    Hu3DModelPosSetV(eff->model, pos);
    Hu3DModelLayerSet(eff->model, 4);
    Hu3DParticleScaleSet(eff->model, 100.0f + 200.0f * fn_1_22BB0());
    Hu3DParticleHookSet(eff->model, fn_1_68A4);
    Hu3DParticleTPLvlSet(eff->model, 0.0f);
    Hu3DParticleBlendModeSet(eff->model, 0);
    eff->unkC = 0;
    return eff;
}

M748_LINKNODE *fn_1_6660(M748_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1E61C(node, 0);
        if (del > 0) {
            fn_1_1371C(node);
        }
    }
    return node;
}

M748_EFFECT *fn_1_66B8(M748_EFFECT *eff, s16 del)
{
    if (eff) {
        Hu3DModelKill(eff->model);
        if (eff) {
            fn_1_1E61C(&eff->node, 0);
        }
        if (del > 0) {
            fn_1_1371C(eff);
        }
    }
    return eff;
}

void fn_1_6720(void)
{
    M748_EffectKillAll(&lbl_1_bss_D0);
}

void fn_1_67F0(void)
{
    fn_1_721C(&lbl_1_bss_D0, (void (*)(void *))fn_1_6820);
}

void fn_1_6820(M748_EFFECT *eff)
{
    HU3D_PARTICLE *particle = Hu3DData[eff->model].hookData;
    if (particle->dataCnt < 0 && eff) {
        M748_EffectDelete(eff);
    }
}

void fn_1_68A4(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;
    HU3D_PARTICLE_DATA *data;
    Mtx rotX;
    Mtx rotY;
    HuVecF dir;
    float speed;
    const u8 *col;
    s32 a;

    if (particle->count == 0) {
        for (data = particle->data; data != end; data++) {
            speed = 1.0 / fn_1_1368(1.0);
            PSMTXRotRad(rotX, 'X', 0.017453292f * (180.0f * fn_1_22BB0() - 90.0f));
            PSMTXRotRad(rotY, 'Y', 0.017453292f * (360.0f * fn_1_22BB0() - 180.0f));
            PSMTXConcat(rotY, rotX, rotX);
            PSMTXMultVec(rotX, &lbl_1_rodata_3B4, &dir);
            data->vel.x = dir.x * speed;
            data->vel.y = dir.y * speed;
            data->vel.z = dir.z * speed;
            data->pos.x = dir.x;
            data->pos.y = dir.y;
            data->pos.z = dir.z;
            col = (const u8 *)&lbl_1_rodata_3C0[fn_1_22B2C() & 7];
            data->color.r = col[0];
            data->color.g = col[1];
            data->color.b = col[2];
            data->color.a = col[3];
            data->zRot = 3.141592653589793 * (360.0f * fn_1_22BB0()) / 180.0;
        }
    }
    for (data = particle->data; data != end; data++) {
        PSVECAdd(&data->vel, &data->pos, &data->pos);
        a = data->color.a - particle->emitCnt;
        if (a < 0) {
            a = 0;
            data->scale = 0.0f;
            particle->dataCnt = -1;
        }
        data->color.a = a;
        data->zRot = 3.141592653589793 * (5.0 + 180.0 * (data->zRot / 3.141592653589793)) / 180.0;
    }
    particle->emitCnt++;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void *lbl_1_data_108[6] = { NULL, NULL, fn_1_5E94, fn_1_5F9C, fn_1_5FB4, NULL };

/* A soft white puff that drifts out (the third effect list). */
M748_EFFECT *fn_1_6B60(M748_EFFECT *eff, HuVecF *pos)
{
    M748_LINKNODE *node = &eff->node;
    ANIMDATA *anim;

    fn_1_1E610(node);
    fn_1_1E6D4(&eff->node, &lbl_1_bss_E4);
    anim = M748_GetSprites()->anims[0];
    eff->model = Hu3DParticleCreate(anim, 1);
    Hu3DModelPosSetV(eff->model, pos);
    Hu3DModelLayerSet(eff->model, 4);
    Hu3DParticleScaleSet(eff->model, 100.0f + 200.0f * fn_1_22BB0());
    Hu3DParticleHookSet(eff->model, fn_1_6E9C);
    Hu3DParticleTPLvlSet(eff->model, 0.0f);
    Hu3DParticleBlendModeSet(eff->model, 0);
    eff->unkC = 0;
    return eff;
}

M748_LINKNODE *fn_1_6C58(M748_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1E61C(node, 0);
        if (del > 0) {
            fn_1_1371C(node);
        }
    }
    return node;
}

M748_EFFECT *fn_1_6CB0(M748_EFFECT *eff, s16 del)
{
    if (eff) {
        Hu3DModelKill(eff->model);
        if (eff) {
            fn_1_1E61C(&eff->node, 0);
        }
        if (del > 0) {
            fn_1_1371C(eff);
        }
    }
    return eff;
}

void fn_1_6D18(void)
{
    M748_EffectKillAll(&lbl_1_bss_E4);
}

void fn_1_6DE8(void)
{
    fn_1_727C(&lbl_1_bss_E4, (void (*)(void *))fn_1_6E18);
}

void fn_1_6E18(M748_EFFECT *eff)
{
    HU3D_PARTICLE *particle = Hu3DData[eff->model].hookData;
    if (particle->dataCnt < 0 && eff) {
        M748_EffectDelete(eff);
    }
}

const HuVecF lbl_1_rodata_410 = { 0.0f, 0.0f, 50.0f };
const u32 lbl_1_rodata_41C = 0xFFFFFFC0;

void fn_1_6E9C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;
    HU3D_PARTICLE_DATA *data;
    Mtx rotX;
    Mtx rotY;
    HuVecF dir;
    float speed;
    s32 a;

    if (particle->count == 0) {
        for (data = particle->data; data != end; data++) {
            speed = 1.0 / fn_1_1368(1.0);
            PSMTXRotRad(rotX, 'X', 0.017453292f * (180.0f * fn_1_22BB0() - 90.0f));
            PSMTXRotRad(rotY, 'Y', 0.017453292f * (360.0f * fn_1_22BB0() - 180.0f));
            PSMTXConcat(rotY, rotX, rotX);
            PSMTXMultVec(rotX, &lbl_1_rodata_410, &dir);
            data->vel.x = 0.0f;
            data->vel.y = 0.0f;
            data->vel.z = 0.0f;
            data->pos.x = dir.x;
            data->pos.y = dir.y;
            data->pos.z = dir.z;
            data->color.r = ((const u8 *)&lbl_1_rodata_41C)[0];
            data->color.g = ((const u8 *)&lbl_1_rodata_41C)[1];
            data->color.b = ((const u8 *)&lbl_1_rodata_41C)[2];
            data->color.a = ((const u8 *)&lbl_1_rodata_41C)[3];
            data->zRot = 3.141592653589793 * (360.0f * fn_1_22BB0()) / 180.0;
        }
    }
    for (data = particle->data; data != end; data++) {
        PSVECAdd(&data->vel, &data->pos, &data->pos);
        a = data->color.a - particle->emitCnt;
        if (a < 0) {
            a = 0;
            data->scale = 0.0f;
            particle->dataCnt = -1;
        }
        data->color.a = a;
        data->zRot = 3.141592653589793 * (5.0 + 180.0 * (data->zRot / 3.141592653589793)) / 180.0;
    }
    particle->emitCnt++;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void *fn_1_7160(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_14 = NULL;
        if (del > 0) {
            fn_1_1371C(obj);
        }
    }
    return obj;
}


void fn_1_71BC(M748_LINKNODE *head, void (*func)(void *))
{
    M748_LINKNODE *end = head;
    M748_LINKNODE *first = head->prev;
    M748_LINKNODE *f = first;
    fn_1_739C(f, end, func);
}

void fn_1_721C(M748_LINKNODE *head, void (*func)(void *))
{
    M748_LINKNODE *end = head;
    M748_LINKNODE *first = head->prev;
    M748_LINKNODE *f = first;
    fn_1_733C(f, end, func);
}

void fn_1_727C(M748_LINKNODE *head, void (*func)(void *))
{
    M748_LINKNODE *end = head;
    M748_LINKNODE *first = head->prev;
    M748_LINKNODE *f = first;
    fn_1_72DC(f, end, func);
}

void fn_1_72DC(M748_LINKNODE *it, M748_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M748_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

void fn_1_733C(M748_LINKNODE *it, M748_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M748_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

void fn_1_739C(M748_LINKNODE *it, M748_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M748_LINKNODE *next = it->prev;
            it = next;
        }
    }
}


void fn_1_73FC(void)
{
    M748_LINKNODE *head;

    head = &lbl_1_bss_B4;
    fn_1_1E610(head);
    fn_1_1344C(head, (void (*)(void *, s32))fn_1_755C, &lbl_1_bss_A8);
    head = &lbl_1_bss_D0;
    fn_1_1E610(head);
    fn_1_1344C(head, (void (*)(void *, s32))fn_1_7504, &lbl_1_bss_C4);
    head = &lbl_1_bss_E4;
    fn_1_1E610(head);
    fn_1_1344C(head, (void (*)(void *, s32))fn_1_74AC, &lbl_1_bss_D8);
}

M748_LINKNODE *fn_1_74AC(M748_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1E61C(node, 0);
        if (del > 0) {
            fn_1_1371C(node);
        }
    }
    return node;
}

M748_LINKNODE *fn_1_7504(M748_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1E61C(node, 0);
        if (del > 0) {
            fn_1_1371C(node);
        }
    }
    return node;
}

M748_LINKNODE *fn_1_755C(M748_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1E61C(node, 0);
        if (del > 0) {
            fn_1_1371C(node);
        }
    }
    return node;
}

/* ---- part 6: the flyer spawner, the backdrop and the rest of the game ---- */

M748_SPAWNER *lbl_1_bss_34;
M748_BACKDROP *lbl_1_bss_3C;

extern void *lbl_1_data_120[];
extern void *lbl_1_data_138[];

s32 fn_1_75B4(void)
{
    return fn_1_22B54(fn_1_1CC8(1.5f));
}

M748_SPAWNER *fn_1_75F0(M748_SPAWNER *spawner)
{
    u8 *base;

    M748_ListenerInit(&spawner->listener);
    base = (u8 *)&spawner->model;
    if (base) {
        base -= 0x10;
    }
    lbl_1_bss_34 = (M748_SPAWNER *)base;
    spawner->listener.vtbl = lbl_1_data_120;
    fn_1_1FF5C(&spawner->model, 0x7E0017);
    fn_1_20408(&spawner->model, 1);
    spawner->timer = fn_1_22B54(fn_1_1CC8(1.5f));
    return spawner;
}

M748_SPAWNER *fn_1_76C4(M748_SPAWNER *spawner, s16 del)
{
    if (spawner) {
        spawner->listener.vtbl = lbl_1_data_120;
        fn_1_16F8();
        if (&spawner->model) {
            if (&spawner->model) {
                fn_1_203C0(&spawner->model, -1);
            }
        }
        if (&spawner->model) {
            lbl_1_bss_34 = NULL;
        }
        if (spawner) {
            spawner->listener.vtbl = lbl_1_data_94;
            if (spawner) {
                fn_1_1E61C(&spawner->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_1371C(spawner);
        }
    }
    return spawner;
}

void fn_1_7788(M748_SPAWNER *spawner)
{
    M748_FLYER *fly;

    if (fn_1_1F248() == 2) {
        if (++spawner->timer > fn_1_1CC8(2.0f)) {
            spawner->timer = fn_1_22B54(fn_1_1CC8(1.5f));
            fly = fn_1_1361C(sizeof(M748_FLYER));
            if (fly) {
                fly = fn_1_149C(fly, &spawner->model);
            }
            fn_1_17E4();
        }
    }
}

void fn_1_7864(M748_SPAWNER *spawner, s32 ch)
{
    spawner->listener.eventId &= ~(1 << ch);
    switch (ch) {
        case 0:
        case 1:
        case 2:
        case 4:
            break;
        case 3:
            fn_1_1BFC();
            break;
    }
}

void *fn_1_78CC(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_34 = NULL;
        if (del > 0) {
            fn_1_1371C(obj);
        }
    }
    return obj;
}


M748_BACKDROP *fn_1_7928(M748_BACKDROP *back)
{
    u8 *base;

    M748_ListenerInit(&back->listener);
    base = (u8 *)&back->model;
    if (base) {
        base -= 0x10;
    }
    lbl_1_bss_3C = (M748_BACKDROP *)base;
    back->listener.vtbl = lbl_1_data_138;
    fn_1_1FF5C(&back->model, 0x7E0000);
    fn_1_1FF5C(&back->anim, 0x7E0001);
    Hu3DModelLightInfoSet(back->model.id, 1);
    fn_1_2079C(&back->model, 0);
    fn_1_20408(&back->model, HU3D_MOTATTR_LOOP);
    fn_1_20408(&back->model, 0x40000040);
    fn_1_20408(&back->model, 0x4000);
    fn_1_207D4(&back->model, 15);
    fn_1_2079C(&back->anim, 0);
    fn_1_20408(&back->anim, 0x4000);
    fn_1_207D4(&back->anim, 15);
    fn_1_7B40(back);
    return back;
}

M748_BACKDROP *fn_1_7A5C(M748_BACKDROP *back, s16 del)
{
    if (back) {
        back->listener.vtbl = lbl_1_data_138;
        if (&back->anim) {
            if (&back->anim) {
                fn_1_203C0(&back->anim, -1);
            }
        }
        if (&back->model) {
            if (&back->model) {
                fn_1_203C0(&back->model, -1);
            }
        }
        if (&back->model) {
            lbl_1_bss_3C = NULL;
        }
        if (back) {
            back->listener.vtbl = lbl_1_data_94;
            if (back) {
                fn_1_1E61C(&back->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_1371C(back);
        }
    }
    return back;
}

void fn_1_7B40(M748_BACKDROP *back)
{
    fn_1_20440(&back->anim, 0x40000002);
    fn_1_20440(&back->anim, HU3D_MOTATTR_LOOP);
    fn_1_20440(&back->anim, 0x40000040);
    fn_1_212BC(&back->anim, 0.0f);
    back->playing = 1;
}

void fn_1_7BB4(M748_BACKDROP *back)
{
    if (back->playing) {
        if (fn_1_2170C(&back->anim)) {
            back->playing = 0;
        }
    } else if ((fn_1_22B2C() & 0x7F) == 0) {
        fn_1_20440(&back->anim, 0x40000002);
        fn_1_20440(&back->anim, HU3D_MOTATTR_LOOP);
        fn_1_20440(&back->anim, 0x40000040);
        fn_1_212BC(&back->anim, 0.0f);
        back->playing = 1;
    }
}

void fn_1_7C64(M748_BACKDROP *back, s32 ch)
{
    back->listener.eventId &= ~(1 << ch);
    switch (ch) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            break;
    }
}

void *fn_1_7C8C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_3C = NULL;
        if (del > 0) {
            fn_1_1371C(obj);
        }
    }
    return obj;
}


M748_PIE *lbl_1_bss_30;
float lbl_1_bss_F0[66];
float lbl_1_bss_1F8[66];
float lbl_1_bss_300[28];
float lbl_1_bss_370[28];
float lbl_1_bss_3E0;
s8 lbl_1_bss_3E4;

extern void *lbl_1_data_150[];

M748_PIE *fn_1_7CE8(M748_PIE *pie)
{
    u8 *base;
    s32 n;
    s32 i;
    s32 j;
    s32 k;
    float angle;
    float rad;
    float y;
    float x;

    M748_ListenerInit(&pie->listener);
    base = (u8 *)&pie->group;
    if (base) {
        base -= 0x10;
    }
    lbl_1_bss_30 = (M748_PIE *)base;
    pie->listener.vtbl = lbl_1_data_150;
    pie->group = HuSprGrpCreate(1);
    pie->shown = 0;
    pie->alpha = 0.0f;
    pie->func = HuSprFuncCreate(fn_1_84D4, 99);
    HuSprGrpMemberSet(pie->group, 0, pie->func);
    HuSprData[pie->func].data3D = (HUSPR_3DDATA *)pie;
    n = 0;
    for (i = 0; i < 33; i++) {
        angle = 360.0f * ((i & 31) * 0.03125f) - 180.0f;
        angle += 90.0f;
        if (angle > 180.0f) {
            angle -= 360.0f;
        }
        rad = 3.141592653589793 * angle / 180.0;
        lbl_1_bss_F0[n] = 1.2000000476837158 * cos(rad);
        lbl_1_bss_1F8[n] = 1.2000000476837158 * sin(rad);
        n++;
        lbl_1_bss_F0[n] = cos(rad);
        lbl_1_bss_1F8[n] = sin(rad);
        n++;
    }
    for (j = 0; j < 7; j++) {
        y = 40.0 * ((j - 3) * 0.25);
        x = sqrt(1600.0 - y * y);
        lbl_1_bss_300[j * 2] = -x;
        lbl_1_bss_300[j * 2 + 1] = x;
        lbl_1_bss_370[j * 2] = y;
        lbl_1_bss_370[j * 2 + 1] = y;
    }
    for (k = 0; k < 14; k++) {
        lbl_1_bss_300[k + 14] = lbl_1_bss_370[k];
        lbl_1_bss_370[k + 14] = lbl_1_bss_300[k];
    }
    return pie;
}

M748_PIE *fn_1_82C8(M748_PIE *pie, s16 del)
{
    if (pie) {
        pie->listener.vtbl = lbl_1_data_150;
        HuSprGrpKill(pie->group);
        if (&pie->group) {
            lbl_1_bss_30 = NULL;
        }
        if (pie) {
            pie->listener.vtbl = lbl_1_data_94;
            if (pie) {
                fn_1_1E61C(&pie->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_1371C(pie);
        }
    }
    return pie;
}

void fn_1_836C(M748_PIE *pie, s32 ch)
{
    pie->listener.eventId &= ~(1 << ch);
    switch (ch) {
        case 0:
        case 1:
        case 4:
            break;
        case 2:
            pie->shown = 1;
            break;
        case 3:
            pie->shown = 0;
            break;
    }
    pie->listener.eventId &= ~(1 << ch);
}

/* Fades the pie in or out over half a second. */
void fn_1_83D0(M748_PIE *pie)
{
    if (lbl_1_bss_3E4 == 0) {
        lbl_1_bss_3E0 = 255.0f / fn_1_1CC8(0.5f);
        lbl_1_bss_3E4 = 1;
    }
    if (pie->shown) {
        if ((pie->alpha += lbl_1_bss_3E0) > 255.0f) {
            pie->alpha = 255.0f;
        }
    } else {
        if ((pie->alpha -= lbl_1_bss_3E0) < 0.0f) {
            pie->alpha = 0.0f;
        }
    }
}


void fn_1_84D4(HUSPRITE *sp)
{
    M748_PIE *pie = (M748_PIE *)sp->data3D;
    fn_1_8510(pie);
}

void fn_1_8510(M748_PIE *pie)
{
    float share[4];
    HuVecF center[4];
    s32 alpha;

    fn_1_8AF8(pie);
    alpha = pie->alpha;
    fn_1_87A0(pie, alpha);
    fn_1_965C(center, share);
    fn_1_85F0(pie, &center[0], share[0], 255, 0, 0, alpha);
    fn_1_85F0(pie, &center[1], share[1], 128, 128, 255, alpha);
    fn_1_85F0(pie, &center[2], share[2], 0, 255, 0, alpha);
    fn_1_85F0(pie, &center[3], share[3], 255, 255, 0, alpha);
}

/* One quad pointing the way the share points, used as a marker. */
const HuVecF lbl_1_rodata_4C0[4] = { { 0.0f, 4.0f, 0.0f }, { 3.0f, -4.0f, 0.0f }, { 0.0f, -1.0f, 0.0f },
    { -3.0f, -4.0f, 0.0f } };

void fn_1_85F0(M748_PIE *pie, HuVecF *center, float share, u8 r, u8 g, u8 b, s32 alpha)
{
    Mtx rot;
    HuVecF v;
    float ox;
    float oy;
    float x;
    float y;
    s32 i;

    PSMTXRotRad(rot, 'z', 0.017453292f * -share);
    ox = 288.0f + 40.0f * center->x / 16000.0f;
    oy = 240.0f + 40.0f * center->z / 16000.0f;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    for (i = 0; i < 4; i++) {
        PSMTXMultVec(rot, &lbl_1_rodata_4C0[i], &v);
        y = v.y + oy;
        x = v.x + ox;
        GXPosition2f32(x, y);
        GXColor4u8(r, g, b, alpha);
    }
}

void fn_1_87A0(M748_PIE *pie, s32 alpha)
{
    float x;
    float y;
    s32 i;
    s32 j;
    s32 k;

    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 66);
    for (i = 0; i < 66; i++) {
        x = 40.0f * lbl_1_bss_F0[i];
        y = 40.0f * lbl_1_bss_1F8[i];
        GXPosition2f32(288.0f + x, 240.0f + y);
        GXColor4u8(0, 128, 0, alpha);
    }
    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 34);
    GXPosition2f32(288.0f, 240.0f);
    GXColor4u8(64, 64, 128, alpha);
    for (j = 0; j < 33; j++) {
        x = 40.0f * lbl_1_bss_F0[j * 2 + 1];
        y = 40.0f * lbl_1_bss_1F8[j * 2 + 1];
        GXPosition2f32(288.0f + x, 240.0f + y);
        GXColor4u8(64, 64, 64, alpha);
    }
    GXBegin(GX_LINES, GX_VTXFMT0, 28);
    for (k = 0; k < 28; k++) {
        y = 240.0f + lbl_1_bss_370[k];
        x = 288.0f + lbl_1_bss_300[k];
        GXPosition2f32(x, y);
        GXColor4u8(0, 128, 0, alpha / 2);
    }
}

void fn_1_8AF8(M748_PIE *pie)
{
    Mtx mtx;

    PSMTXIdentity(mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
}

/* ---- the four players ---- */

M748_SCORES *lbl_1_bss_2C;
M748_RACER *lbl_1_bss_3F4;
u8 lbl_1_bss_3F8;
M748_LINKNODE lbl_1_bss_408;

extern M748_PTMF lbl_1_data_168;
extern M748_PTMF lbl_1_data_190;
extern M748_PTMF lbl_1_data_19C;

void *fn_1_8C14(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_30 = NULL;
        if (del > 0) {
            fn_1_1371C(obj);
        }
    }
    return obj;
}

u8 fn_1_8C70(void)
{
    return lbl_1_bss_3F8;
}

/* Each player starts on its own side of the field, facing the middle. */
typedef struct M748_F4_s {
    float v[4];
} M748_F4;

typedef struct M748_S4_s {
    s32 v[4];
} M748_S4;

const M748_F4 lbl_1_rodata_508 = { 0.0f, 270.0f, 90.0f, 180.0f };

static inline float M748_RacerStart(HuVecF *pos, s32 no)
{
    M748_F4 angles = lbl_1_rodata_508;
    float dist = 10000.0f;
    float angle = angles.v[no] - 45.0f;
    float rad;
    double z;
    double x;

    if (angle > 180.0) {
        angle -= 360.0;
    }
    rad = 3.141592653589793 * angle / 180.0;
    z = dist * sin(rad);
    x = dist * -cos(rad);
    pos->x = x;
    pos->y = 2000.0f;
    pos->z = z;
    angle += 90.0f;
    if (angle > 180.0) {
        angle -= 360.0;
    }
    return angle;
}

float fn_1_8C80(HuVecF *pos, s32 no)
{
    return M748_RacerStart(pos, no);
}

void fn_1_8E14(void)
{
    u8 empty;

    do {
        fn_1_94C8((M748_RACER *)lbl_1_bss_408.next, 1);
        empty = 0;
        if (lbl_1_bss_408.prev == &lbl_1_bss_408 && lbl_1_bss_408.prev == lbl_1_bss_408.next) {
            empty = 1;
        }
    } while (!empty);
}

const u32 lbl_1_rodata_540[4] = { 0x7E000E, 0x7E000F, 0x7E0011, 0x7E0010 };
const u32 lbl_1_rodata_550[15] = { 0x7E0002, 0x7E0003, 0x7E0004, 0x7E0005, 0x7E0006, 0x7E0007, 0x7E0008,
    0x7E0009, 0x7E000A, 0x7E000B, 0x7E000C, 0x7E000D, 0x7E000D, 0x7E000D, 0x7E000D };

M748_RACER *fn_1_8EB8(M748_RACER *racer, s32 no)
{
    M748_VECTOR *path;
    s32 padNo;

    fn_1_1E610(&racer->node);
    racer->unk30 = 0;
    racer->unk34 = 0;
    racer->unk44 = 0.0f;
    racer->jump = 0;
    racer->unk7C.x = 0.0f;
    racer->unk7C.y = 0.0f;
    racer->unk7C.z = 0.0f;
    fn_1_1FF5C(&racer->model, lbl_1_rodata_540[no]);
    fn_1_1FF5C(&racer->chr, lbl_1_rodata_550[GwPlayerConf[no].charNo]);
    racer->winner = 0;
    racer->score = 0;
    racer->unk94 = 0;
    racer->unk98 = 0;
    racer->target = -1;
    racer->unkAC = 0;
    racer->unkB0 = 0;
    path = &racer->path;
    path->cap = 0;
    path->size = 0;
    path->data = NULL;
    fn_1_1E6D4(&racer->node, &lbl_1_bss_408);
    racer->no = no;
    racer->charNo = GwPlayerConf[no].charNo;
    racer->dif = GwPlayerConf[no].comDif;
    if (GwPlayerConf[no].type != 0) {
        padNo = -1;
    } else {
        padNo = GwPlayerConf[no].padNo;
    }
    racer->padNo = padNo;
    racer->rotY = M748_RacerStart(&racer->pos, racer->no);
    racer->speed = 0.0f;
    racer->move.x = 0.0f;
    racer->move.y = 0.0f;
    racer->move.z = 0.0f;
    racer->tilt.x = 0.0f;
    racer->tilt.y = 0.0f;
    racer->tilt.z = 0.0f;
    fn_1_2079C(&racer->model, 2);
    fn_1_207D4(&racer->model, 15);
    fn_1_20528(&racer->model, &racer->pos);
    fn_1_20408(&racer->model, 0x4000);
    fn_1_20408(&racer->model, HU3D_MOTATTR_LOOP);
    fn_1_20408(&racer->model, 0x40000040);
    fn_1_2071C(&racer->model, 1.5f);
    fn_1_2079C(&racer->chr, 1);
    fn_1_207D4(&racer->chr, 15);
    fn_1_20528(&racer->chr, &racer->pos);
    fn_1_20408(&racer->chr, 0x4000);
    fn_1_20408(&racer->chr, HU3D_MOTATTR_LOOP);
    fn_1_20408(&racer->chr, 0x40000040);
    fn_1_2071C(&racer->chr, 1.5f);
    fn_1_D854(lbl_1_bss_2C, racer->no, racer->charNo);
    fn_1_DB90(lbl_1_bss_2C, racer->no, 0);
    fn_1_CC90(racer);
    M748_SETSTATE(racer, lbl_1_data_168);
    return racer;
}

M748_VECTOR *fn_1_93A8(M748_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            if (vec) {
                if (vec->data) {
                    fn_1_1371C(vec->data);
                }
            }
        }
        if (del > 0) {
            fn_1_1371C(vec);
        }
    }
    return vec;
}

M748_VECTOR *fn_1_943C(M748_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            if (vec->data) {
                fn_1_1371C(vec->data);
            }
        }
        if (del > 0) {
            fn_1_1371C(vec);
        }
    }
    return vec;
}

void fn_1_94C8(M748_RACER *racer, s16 del)
{
    if (racer) {
        if (&racer->path) {
            if (&racer->path) {
                if (&racer->path) {
                    if (racer->path.data) {
                        fn_1_1371C(racer->path.data);
                    }
                }
            }
        }
        if (&racer->chr) {
            if (&racer->chr) {
                fn_1_203C0(&racer->chr, -1);
            }
        }
        if (&racer->model) {
            if (&racer->model) {
                fn_1_203C0(&racer->model, -1);
            }
        }
        if (racer) {
            fn_1_1E61C(&racer->node, 0);
        }
        if (del > 0) {
            fn_1_1371C(racer);
        }
    }
}

void fn_1_95CC(HuVecF *pos)
{
    M748_LINKNODE *head = &lbl_1_bss_408;
    M748_RACER *racer = (M748_RACER *)lbl_1_bss_408.prev;
    s32 i;

    for (i = 0; (M748_LINKNODE *)racer != head; i++) {
        pos[i].x = racer->pos.x;
        pos[i].y = racer->pos.y;
        pos[i].z = racer->pos.z;
        racer = (M748_RACER *)racer->node.prev;
    }
}

void fn_1_965C(HuVecF *pos, float *rot)
{
    M748_LINKNODE *head = &lbl_1_bss_408;
    M748_RACER *racer = (M748_RACER *)lbl_1_bss_408.prev;
    s32 no;
    s32 i;

    for (i = 0; (M748_LINKNODE *)racer != head; i++) {
        no = racer->no;
        pos[no].x = racer->pos.x;
        pos[no].y = racer->pos.y;
        pos[no].z = racer->pos.z;
        rot[no] = racer->rotY;
        racer = (M748_RACER *)racer->node.prev;
    }
}

/* Moves every player, then puts the first one at the back of the list. */
void fn_1_96FC(void)
{
    M748_LINKNODE *first;

    fn_1_D420(&lbl_1_bss_408, (void (*)(void *))fn_1_97A8);
    fn_1_D420(&lbl_1_bss_408, (void (*)(void *))fn_1_A1CC);
    fn_1_D420(&lbl_1_bss_408, (void (*)(void *))fn_1_97C4);
    first = lbl_1_bss_408.prev;
    if (first != &lbl_1_bss_408) {
        fn_1_1E680(first);
        fn_1_1E6D4(first, &lbl_1_bss_408);
    }
}

void fn_1_97A8(M748_RACER *racer)
{
    racer->oldPos.x = racer->pos.x;
    racer->oldPos.y = racer->pos.y;
    racer->oldPos.z = racer->pos.z;
}

void fn_1_97C4(M748_RACER *racer)
{
    racer->move.x = racer->pos.x - racer->oldPos.x;
    racer->move.y = racer->pos.y - racer->oldPos.y;
    racer->move.z = racer->pos.z - racer->oldPos.z;
}

const M748_S4 lbl_1_rodata_594 = { 0, 1, 2, 3 };

/* Ranks the players by score and records the result for the board. */
void fn_1_97F8(void)
{
    M748_RACER *racers[4];
    s32 scores[4];
    M748_S4 ord = lbl_1_rodata_594;
    s32 *order = ord.v;
    M748_LINKNODE *head = &lbl_1_bss_408;
    M748_RACER *racer = (M748_RACER *)lbl_1_bss_408.prev;
    s32 tmp;
    s32 no;
    s32 rank;
    s32 ties;
    s32 i;
    s32 j;
    s32 k;

    lbl_1_bss_3F4 = NULL;
    for (i = 0; (M748_LINKNODE *)racer != head; i++) {
        racers[i] = racer;
        scores[i] = racer->score;
        racer = (M748_RACER *)racer->node.prev;
    }
    for (j = 0; j < 3; j++) {
        for (k = 0; k < 3; k++) {
            if (scores[k] < scores[k + 1]) {
                tmp = scores[k];
                scores[k] = scores[k + 1];
                scores[k + 1] = tmp;
                tmp = order[k];
                order[k] = order[k + 1];
                order[k + 1] = tmp;
            }
        }
    }
    if (!_CheckFlag(0x30002)) {
        ties = 1;
        for (i = 1; i < 4; i++) {
            if (scores[0] == scores[i]) {
                ties++;
            }
        }
        lbl_1_bss_3F8 = 0;
        if (ties == 4 && scores[0] == 0) {
            lbl_1_bss_3F8 = 1;
            for (i = 0; i < 4; i++) {
                no = racers[order[i]]->no;
                if (!_CheckFlag(0x10010)) {
                    GwPlayer[no].unk32 = 3;
                }
            }
            return;
        }
        if (ties == 1) {
            lbl_1_bss_3F4 = racers[order[0]];
        }
        fn_1_DBB4(lbl_1_bss_2C);
        for (i = 0; i < ties; i++) {
            racers[order[i]]->winner = 1;
            fn_1_1F7A0(racers[order[i]]->no);
            fn_1_DBA0(lbl_1_bss_2C, racers[order[i]]->no);
        }
    } else {
        for (i = 0; i < 4; i++) {
            /* Mario Party 7 keeps a 32-bit score at 0x34 of the player record. */
            *(s32 *)&GwPlayer[racers[order[i]]->no].capsuleUseNum = scores[i];
        }
    }
    rank = 0;
    for (i = 0; i < 4; i++) {
        no = racers[order[i]]->no;
        if (!_CheckFlag(0x10010)) {
            GwPlayer[no].unk32 = rank;
        }
        printf("player %d rank %d test %d\n", racers[order[i]]->no, rank, scores[i]);
        if (i < 3 && scores[i] != scores[i + 1]) {
            rank++;
        }
    }
}

/* Sets every player to the end state; returns TRUE when nobody won. */
BOOL fn_1_9C50(void)
{
    M748_LINKNODE *head = &lbl_1_bss_408;
    M748_RACER *racer = (M748_RACER *)lbl_1_bss_408.prev;
    s16 chars[4];
    BOOL none = TRUE;
    s32 i = 0;

    while ((M748_LINKNODE *)racer != head) {
        chars[i++] = racer->charNo;
        if (racer->winner) {
            fn_1_9CF8(racer);
            none = FALSE;
        } else {
            fn_1_9DE8(racer);
        }
        racer = (M748_RACER *)racer->node.prev;
    }
    return none;
}

void fn_1_9CF8(M748_RACER *racer)
{
    M748_SETSTATE(racer, lbl_1_data_190);
}

/* The winner's celebration: hop up and down. */
void fn_1_9D3C(M748_RACER *racer)
{
    HuVecF dir;

    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    if (racer->jump) {
        fn_1_BA34(racer, &dir);
    } else {
        dir.x = 0.3f;
        dir.y = 1.0f;
        fn_1_BBC4(racer, &dir);
    }
    racer->jump = fn_1_D0AC(racer);
}

void fn_1_9DE8(M748_RACER *racer)
{
    M748_SETSTATE(racer, lbl_1_data_19C);
}

/* The losers sink below the field. */
void fn_1_9E2C(M748_RACER *racer)
{
    if (racer->pos.y > 1600.0f) {
        racer->pos.y -= 400.0f / fn_1_1CC8(1.0f);
    } else {
        racer->pos.y = 1600.0f;
    }
}

void fn_1_9EAC(void)
{
    if (lbl_1_bss_3F4) {
        fn_1_5AE0((M748_CAMS *)lbl_1_bss_18, lbl_1_bss_3F4->no);
    }
}

const HuVecF lbl_1_rodata_5B4 = { 300.0f, 0.0f, 800.0f };
const HuVecF lbl_1_rodata_5C0 = { 1200.0f, 1500.0f, 2200.0f };
const HuVecF lbl_1_rodata_5CC = { 0.0f, 500.0f, 200.0f };
const HuVecF lbl_1_rodata_5D8 = { 0.0f, 2800.0f, -2000.0f };

/* The camera position and target behind a player (further back for the winner). */
void fn_1_9F14(s32 no, HuVecF *pos, HuVecF *target)
{
    M748_LINKNODE *head = &lbl_1_bss_408;
    M748_RACER *racer = (M748_RACER *)lbl_1_bss_408.prev;
    Mtx rot;

    while ((M748_LINKNODE *)racer != head) {
        PSMTXRotRad(rot, 'y', 0.017453292f * racer->rotY);
        if (racer->no == no) {
            if (racer->winner) {
                PSMTXMultVec(rot, &lbl_1_rodata_5B4, pos);
                PSMTXMultVec(rot, &lbl_1_rodata_5C0, target);
            } else {
                PSMTXMultVec(rot, &lbl_1_rodata_5CC, pos);
                PSMTXMultVec(rot, &lbl_1_rodata_5D8, target);
            }
            pos->x += racer->pos.x;
            pos->y += racer->pos.y;
            pos->z += racer->pos.z;
            target->x += racer->pos.x;
            target->y += racer->pos.y;
            target->z += racer->pos.z;
            return;
        }
        racer = (M748_RACER *)racer->node.prev;
    }
}

const HuVecF lbl_1_rodata_5E8 = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_5F4 = { 800.0f, 1500.0f, 800.0f };

/* The camera position and target for a player's view from above. */
void fn_1_A070(s32 no, HuVecF *pos, HuVecF *target)
{
    M748_LINKNODE *head = &lbl_1_bss_408;
    M748_RACER *racer = (M748_RACER *)lbl_1_bss_408.prev;
    Mtx rot;
    HuVecF ofsPos;
    HuVecF ofsTarget;

    while ((M748_LINKNODE *)racer != head) {
        PSMTXRotRad(rot, 'y', 0.017453292f * racer->rotY);
        if (racer->no == no) {
            ofsPos = lbl_1_rodata_5E8;
            ofsTarget = lbl_1_rodata_5F4;
            PSMTXMultVec(rot, &ofsPos, pos);
            PSMTXMultVec(rot, &ofsTarget, target);
            pos->x += racer->pos.x;
            pos->y += racer->pos.y;
            pos->z += racer->pos.z;
            target->x += racer->pos.x;
            target->y += racer->pos.y;
            target->z += racer->pos.z;
            return;
        }
        racer = (M748_RACER *)racer->node.prev;
    }
}

void fn_1_A1CC(M748_RACER *racer)
{
    M748_CALLPTMF1(racer->state, racer);
    fn_1_A2E4(racer);
    if (fn_1_1F248() == 2) {
        fn_1_A234(racer);
        fn_1_A44C(racer);
        racer->unkB0++;
    }
}

/* Shakes a human player's controller while it is hit or bumped. */
void fn_1_A234(M748_RACER *racer)
{
    if (racer->padNo >= 0) {
        if (racer->unk94 > 0) {
            racer->unk94--;
        }
        if (racer->unk98 > 0) {
            racer->unk98--;
        }
        if (racer->unk94 != 0) {
            omVibrate(racer->no, 20, 7, 3);
        } else if (racer->unk98 != 0) {
            omVibrate(racer->no, 20, 20, 0);
        }
    }
}

void fn_1_A2E4(M748_RACER *racer)
{
    u8 *jump;

    racer->jump = 0;
    fn_1_AAE8(racer);
    jump = &racer->jump;
    *jump |= fn_1_D0AC(racer);
}

static inline void M748_RotZXY(Mtx mtx, HuVecF *rot)
{
    Mtx tmp;

    if (0.0f != rot->z) {
        PSMTXRotRad(tmp, 'Z', 0.017453292f * rot->z);
        PSMTXConcat(tmp, mtx, mtx);
    }
    if (0.0f != rot->x) {
        PSMTXRotRad(tmp, 'X', 0.017453292f * rot->x);
        PSMTXConcat(tmp, mtx, mtx);
    }
    if (0.0f != rot->y) {
        PSMTXRotRad(tmp, 'Y', 0.017453292f * rot->y);
        PSMTXConcat(tmp, mtx, mtx);
    }
}

void fn_1_A340(Mtx mtx, HuVecF *rot)
{
    M748_RotZXY(mtx, rot);
}

/* Tilts the ride by its steering and wobbles it after a hit, then places both models. */
void fn_1_A44C(M748_RACER *racer)
{
    HuVecF rot;
    Mtx mtx;
    float angle;
    float amp;

    racer->tilt.y = racer->rotY;
    racer->tilt.x = 20.0f * racer->unk44;
    racer->tilt.z = 20.0f * -racer->speed;
    rot = racer->tilt;
    angle = 360.0f * (racer->unk30 & 31) * 0.03125f - 180.0f;
    amp = racer->unk30 / 10.0f;
    rot.x += amp * cos(3.141592653589793 * angle / 180.0);
    rot.z += amp * sin(3.141592653589793 * angle / 180.0);
    PSMTXIdentity(mtx);
    M748_RotZXY(mtx, &rot);
    fn_1_20988(&racer->model, mtx);
    fn_1_20528(&racer->model, &racer->pos);
    fn_1_20988(&racer->chr, mtx);
    fn_1_20528(&racer->chr, &racer->pos);
}

double lbl_1_bss_410;
s8 lbl_1_bss_418;

/* Pushes two points apart when they are closer than 400; returns TRUE if they were. */
static inline BOOL M748_PushApart(HuVecF *a, HuVecF *b, HuVecF *pushA, HuVecF *pushB)
{
    double dx;
    double dz;
    double dist;
    double nx;
    double nz;
    double mx;
    double mz;

    if (lbl_1_bss_418 == 0) {
        lbl_1_bss_410 = 400.0;
        lbl_1_bss_418 = 1;
    }
    dx = b->x - a->x;
    dz = b->z - a->z;
    dist = sqrt(dx * dx + dz * dz);
    if (dist > lbl_1_bss_410 || 0.0 == dist) {
        pushA->x = 0.0f;
        pushA->y = 0.0f;
        pushA->z = 0.0f;
        pushB->x = 0.0f;
        pushB->y = 0.0f;
        pushB->z = 0.0f;
        return FALSE;
    }
    nx = dx * lbl_1_bss_410 / dist;
    nz = dz * lbl_1_bss_410 / dist;
    mx = 0.5 * (b->x + a->x);
    mz = 0.5 * (b->z + a->z);
    nx *= 0.5;
    nz *= 0.5;
    pushA->x = mx - nx - a->x;
    pushA->z = mz - nz - a->z;
    pushB->x = mx + nx - b->x;
    pushB->z = mz + nz - b->z;
    return TRUE;
}

BOOL fn_1_A6FC(M748_RACER *racer, HuVecF *a, HuVecF *b, HuVecF *pushA, HuVecF *pushB)
{
    return M748_PushApart(a, b, pushA, pushB);
}

/* Three hit points along each ride: front, back and tail. */
typedef struct M748_HITPTS_s {
    HuVecF pt[3];
} M748_HITPTS;

const M748_HITPTS lbl_1_rodata_640 = { { { 0.0f, 0.0f, 100.0f }, { 0.0f, 0.0f, -100.0f }, { 0.0f, 0.0f, -300.0f } } };
double lbl_1_bss_420;
s8 lbl_1_bss_428;

/* Bumps: keeps the rides from overlapping and knocks both players back. */
void fn_1_AAE8(M748_RACER *racer)
{
    M748_LINKNODE *head = &lbl_1_bss_408;
    M748_RACER *other = (M748_RACER *)lbl_1_bss_408.prev;
    M748_HITPTS ofs = lbl_1_rodata_640;
    Mtx rotA;
    Mtx rotB;
    HuVecF ptsA[3];
    HuVecF ptsB[3];
    HuVecF pushA;
    HuVecF pushB;
    double kx;
    double kz;
    double dist;
    double dx;
    double dz;
    s32 i;
    s32 a;
    s32 b;
    s32 k;
    u8 hit;
    u8 sound;
    s32 t;

    for (; (M748_LINKNODE *)other != head; other = (M748_RACER *)other->node.prev) {
        if (racer == other) {
            continue;
        }
        if (fabs(other->pos.y - racer->pos.y) > 300.0) {
            continue;
        }
        dx = other->pos.x - racer->pos.x;
        dz = other->pos.z - racer->pos.z;
        dist = sqrt(dx * dx + dz * dz);
        if (dist > 1000.0 || 0.0 == dist) {
            continue;
        }
        PSMTXRotRad(rotA, 'y', 0.017453292f * racer->rotY);
        PSMTXRotRad(rotB, 'y', 0.017453292f * other->rotY);
        for (i = 0; i < 3; i++) {
            PSMTXMultVec(rotA, &ofs.pt[i], &ptsA[i]);
            PSMTXMultVec(rotB, &ofs.pt[i], &ptsB[i]);
            ptsA[i].x += racer->pos.x;
            ptsA[i].z += racer->pos.z;
            ptsB[i].x += other->pos.x;
            ptsB[i].z += other->pos.z;
        }
        for (a = 0; a < 3; a++) {
            for (b = 0; b < 3; b++) {
                hit = M748_PushApart(&ptsA[a], &ptsB[b], &pushA, &pushB);
                racer->pos.x += pushA.x;
                racer->pos.z += pushA.z;
                other->pos.x += pushB.x;
                other->pos.z += pushB.z;
                for (k = 0; k < 3; k++) {
                    ptsA[k].x += pushA.x;
                    ptsA[k].z += pushA.z;
                    ptsB[k].x += pushB.x;
                    ptsB[k].z += pushB.z;
                }
                if (hit) {
                    sound = 0;
                    if (racer->unk94 == 0) {
                        racer->unk94 = fn_1_1CC8(0.25f);
                        sound = 1;
                    }
                    if (other->unk94 == 0) {
                        other->unk94 = fn_1_1CC8(0.25f);
                        sound = 1;
                    }
                    if (sound) {
                        HuAudFXPlay(0x671);
                    }
                    other->unkAC = racer->unkAC = fn_1_1CC8(0.25f);
                    other->unk34 = racer->unk34 = other->unk30 = racer->unk34 = fn_1_1CC8(0.5f);
                    dx = racer->pos.x - other->pos.x;
                    dz = racer->pos.z - other->pos.z;
                    dist = sqrt(dx * dx + dz * dz);
                    if (lbl_1_bss_428 == 0) {
                        lbl_1_bss_420 = 100.0 / fn_1_1CC8(1.0f);
                        lbl_1_bss_428 = 1;
                    }
                    kx = lbl_1_bss_420 * dx / dist;
                    kz = lbl_1_bss_420 * dz / dist;
                    racer->knock.x = kx;
                    racer->knock.z = kz;
                    other->knock.x = -kx;
                    other->knock.z = -kz;
                }
            }
        }
    }
}

extern M748_PTMF lbl_1_data_1A8;

/* Waits for the game to start, then lets the player drive. */
void fn_1_B76C(M748_RACER *racer)
{
    if (fn_1_1F248() == 2) {
        M748_SETSTATE(racer, lbl_1_data_1A8);
    }
}

/* Driving: steer by stick or by the computer, pick up items and take hits from flyers. */
void fn_1_B7D8(M748_RACER *racer)
{
    HuVecF knock;
    HuVecF dir;
    s32 t;

    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    if (racer->jump) {
        fn_1_BA34(racer, &dir);
    } else if (--racer->unkAC < 0) {
        racer->unkAC = 0;
        fn_1_CFC8(racer, &dir);
    }
    fn_1_BBC4(racer, &dir);
    switch (fn_1_81C(&racer->pos)) {
        case 0:
            racer->score++;
            fn_1_DB90(lbl_1_bss_2C, racer->no, racer->score);
            if ((racer->no & 1) == 0) {
                fn_1_E348(0x66B);
            } else {
                fn_1_E348(0x66C);
            }
            break;
        case 1:
            racer->score += 3;
            fn_1_DB90(lbl_1_bss_2C, racer->no, racer->score);
            if ((racer->no & 1) == 0) {
                fn_1_E348(0x66D);
            } else {
                fn_1_E348(0x66E);
            }
            break;
    }
    if (fn_1_1AB0(&racer->pos, &knock)) {
        racer->unk94 = fn_1_1CC8(0.5f);
        racer->unkAC = fn_1_1CC8(0.5f);
        racer->unk34 = racer->unk30 = fn_1_1CC8(0.5f);
        racer->knock.x = knock.x;
        racer->knock.y = knock.y;
        racer->knock.z = knock.z;
        racer->knock.x *= 0.05f;
        racer->knock.z *= 0.05f;
        if ((racer->no & 1) == 0) {
            fn_1_E348(0x66F);
        } else {
            fn_1_E348(0x670);
        }
    }
}

/* Steers back toward the middle of the field after falling off. */
void fn_1_BA34(M748_RACER *racer, HuVecF *dir)
{
    float angle = 180.0 * (atan2(-racer->pos.x, -racer->pos.z) / 3.141592653589793);
    float diff = angle - racer->tilt.y;

    if (diff > 180.0f) {
        diff -= 360.0f;
    }
    if (diff < -180.0f) {
        diff += 360.0f;
    }
    dir->x = -diff / 90.0f;
    if (dir->x > 1.0f) {
        dir->x = 1.0f;
    }
    if (dir->x < -1.0f) {
        dir->x = -1.0f;
    }
    if (fabs(diff) < 90.0) {
        dir->y = 1.0f;
    } else {
        dir->y = -1.0f;
    }
}

/* Turns the ride by the stick's x and drives by its y. */
void fn_1_BBC4(M748_RACER *racer, HuVecF *dir)
{
    racer->speed += (-dir->x - racer->speed) / fn_1_1368(0.2);
    racer->rotY += 90.0f * racer->speed / fn_1_1368(1.0);
    if (racer->rotY > 180.0f) {
        racer->rotY -= 360.0f;
    }
    if (racer->rotY < -180.0f) {
        racer->rotY += 360.0f;
    }
    fn_1_BCD8(racer, dir->y);
    fn_1_BD64(racer);
}

void fn_1_BCD8(M748_RACER *racer, float lean)
{
    if (lean < 0.0f) {
        lean *= 0.0f;
    }
    racer->unk44 += (lean - racer->unk44) / fn_1_1CC8(0.5f);
}

double lbl_1_bss_430;
s8 lbl_1_bss_438;
double lbl_1_bss_440;
s8 lbl_1_bss_448;

/* Moves the ride: keeps most of last frame's motion, adds thrust, brakes sideways and applies knocks. */
void fn_1_BD64(M748_RACER *racer)
{
    HuVecF in;
    HuVecF out;
    HuVecF drag;
    HuVecF last;
    Mtx rot;
    Mtx inv;
    double vx;
    double vy;
    double vz;
    double speed;
    float angle;
    float grip;
    float thrust;
    float part;

    if (lbl_1_bss_438 == 0) {
        lbl_1_bss_430 = fn_1_1CC8(1.0f);
        lbl_1_bss_438 = 1;
    }
    vx = lbl_1_bss_430 * racer->move.x / 100.0;
    vy = lbl_1_bss_430 * racer->move.y / 100.0;
    vz = lbl_1_bss_430 * racer->move.z / 100.0;
    speed = sqrt(vx * vx + vz * vz);
    in.x = 0.0f;
    in.y = 0.0f;
    in.z = speed;
    PSMTXRotRad(rot, 'y', 0.017453292f * racer->rotY);
    PSMTXMultVec(rot, &in, &out);
    vx = 0.01 * (99.0 * vx + out.x);
    vy = 0.01 * (99.0 * vy + out.y);
    vz = 0.01 * (99.0 * vz + out.z);
    thrust = 1.0f;
    in.x = 0.0f;
    in.y = 0.0f;
    in.z = 2.0 * (0.002 * (racer->unk44 * thrust));
    angle = racer->rotY + 0.05 * racer->speed;
    if (racer->rotY > 180.0f) {
        racer->rotY -= 360.0f;
    }
    if (racer->rotY < -180.0f) {
        racer->rotY += 360.0f;
    }
    PSMTXRotRad(rot, 'y', 0.017453292f * angle);
    PSMTXMultVec(rot, &in, &out);
    if (lbl_1_bss_448 == 0) {
        lbl_1_bss_440 = 10000.0 / lbl_1_bss_430;
        lbl_1_bss_448 = 1;
    }
    vx += lbl_1_bss_440 * out.x;
    vy += lbl_1_bss_440 * out.y;
    vz += lbl_1_bss_440 * out.z;
    grip = 1.0f;
    in.x = vx;
    in.y = vy;
    in.z = vz;
    PSMTXInverse(rot, inv);
    PSMTXMultVec(inv, &in, &out);
    if (racer->jump) {
        grip *= 3.0f;
    }
    drag.z = out.z - 0.015 * (out.z * grip);
    drag.x = out.x - 0.03 * (out.x * grip);
    drag.y = 0.0f;
    last.x = out.x;
    PSMTXMultVec(rot, &drag, &out);
    racer->unk30--;
    if (racer->unk30 < 0) {
        racer->unk30 = 0;
    } else {
        part = (float)racer->unk30 / (float)racer->unk34;
        racer->pos.x += racer->knock.x * part;
        racer->pos.z += racer->knock.z * part;
    }
    racer->pos.x += 100.0 * (out.x / lbl_1_bss_430);
    racer->pos.z += 100.0 * (out.z / lbl_1_bss_430);
    racer->jump = 0;
}

/* How far ahead a computer player looks for items, and how hard it steers, by difficulty. */
const float lbl_1_rodata_6F8[4] = { 1000.0f, 1250.0f, 1500.0f, 1750.0f };
const float lbl_1_rodata_708[4] = { 0.6f, 0.7f, 0.8f, 0.9f };

/* A computer player heads for the nearest item, or wanders to a random spot. */
void fn_1_C4C4(M748_RACER *racer, HuVecF *dir)
{
    double dx;
    double dz;
    double dist;
    float angle;
    float diff;
    float adiff;

    if (racer->target < 0) {
        racer->target = fn_1_61C(&racer->goal, &racer->pos, lbl_1_rodata_6F8[racer->dif]);
    } else if (!fn_1_95C(&racer->goal, racer->target)) {
        fn_1_CC90(racer);
    }
    dx = racer->goal.x - racer->pos.x;
    dz = racer->goal.z - racer->pos.z;
    dist = sqrt(dx * dx + dz * dz);
    if (dist < 500.0) {
        fn_1_CC90(racer);
        dx = racer->goal.x - racer->pos.x;
        dz = racer->goal.z - racer->pos.z;
        dist = sqrt(dx * dx + dz * dz);
    }
    angle = 180.0 * (atan2(dx, dz) / 3.141592653589793);
    diff = angle - racer->tilt.y;
    if (diff > 180.0f) {
        diff -= 360.0f;
    }
    if (diff < -180.0f) {
        diff += 360.0f;
    }
    adiff = fabs(diff);
    if (adiff < 90.0 || dist > 2500.0) {
        if (adiff < 45.0f) {
            dir->y = 100.0 * (dist / 15.0);
        }
        dir->x = -diff / 10.0f;
    } else {
        if (adiff > 135.0f) {
            dir->y = 100.0 * (-dist / 5.0);
        }
        dir->x = (180.0 - diff) / 10.0;
    }
    if (dir->x > 1.0f) {
        dir->x = 1.0f;
    }
    if (dir->x < -1.0f) {
        dir->x = -1.0f;
    }
    if (dir->y > 1.0f) {
        dir->y = 1.0f;
    }
    if (dir->y < -1.0f) {
        dir->y = -1.0f;
    }
    dir->x *= lbl_1_rodata_708[racer->dif];
    dir->y *= lbl_1_rodata_708[racer->dif];
}

/* A random spot on the field. */
void fn_1_CBCC(HuVecF *pos)
{
    float angle = 360.0f * fn_1_22BB0() - 180.0f;
    Mtx rot;
    HuVecF ofs;

    PSMTXRotRad(rot, 'y', 0.017453292f * angle);
    ofs.x = ofs.y = 0.0f;
    ofs.z = 14000.0f * fn_1_22BB0();
    PSMTXMultVec(rot, &ofs, pos);
    pos->y = 2000.0f;
}

/* For a wandering computer player: which corners of the field to try, by the corner it is in. */
const s32 lbl_1_rodata_74C[4][3] = { { 1, 2, 3 }, { 0, 2, 3 }, { 1, 0, 3 }, { 1, 2, 0 } };
const HuVecF lbl_1_rodata_77C[4] = { { -1.0f, 0.0f, -1.0f }, { 1.0f, 0.0f, -1.0f }, { -1.0f, 0.0f, 1.0f },
    { 1.0f, 0.0f, 1.0f } };

/* Picks a computer player's next goal; better players go for items more often. */
void fn_1_CC90(M748_RACER *racer)
{
    Mtx rot;
    HuVecF ofs;
    float angle;
    s32 corner;
    s32 side;
    s32 half;
    s32 pick;
    s32 r;

    switch (racer->dif) {
        case 0:
            angle = 360.0f * fn_1_22BB0() - 180.0f;
            PSMTXRotRad(rot, 'y', 0.017453292f * angle);
            ofs.x = ofs.y = 0.0f;
            ofs.z = 14000.0f * fn_1_22BB0();
            PSMTXMultVec(rot, &ofs, &racer->goal);
            racer->goal.y = 2000.0f;
            racer->target = -1;
            break;
        case 3:
            if (fn_1_22B2C() & 1) {
                racer->target = fn_1_61C(&racer->goal, &racer->pos, 5000.0f);
                if (racer->target >= 0) {
                    break;
                }
            }
        case 2:
            if (fn_1_22B2C() & 1) {
                racer->target = fn_1_728(&racer->goal);
                if (racer->target >= 0) {
                    break;
                }
            }
        case 1:
            if (racer->pos.y < 0.0f) {
                half = 0;
            } else {
                half = 2;
            }
            if (racer->pos.x < 0.0f) {
                side = 0;
            } else {
                side = 1;
            }
            corner = side + half;
            r = ((fn_1_22B2C() & 0xFFFF) * 3) >> 16;
            pick = lbl_1_rodata_74C[corner][r];
            angle = 360.0f * fn_1_22BB0() - 180.0f;
            PSMTXRotRad(rot, 'y', 0.017453292f * angle);
            ofs.x = ofs.y = 0.0f;
            ofs.z = 14000.0f * fn_1_22BB0();
            PSMTXMultVec(rot, &ofs, &racer->goal);
            racer->goal.y = 2000.0f;
            racer->target = -1;
            racer->goal.x = lbl_1_rodata_77C[pick].x * fabs(racer->goal.x);
            racer->goal.z = lbl_1_rodata_77C[pick].z * fabs(racer->goal.z);
            break;
    }
}

/* Reads the stick, or lets the computer steer. */
void fn_1_CFC8(M748_RACER *racer, HuVecF *dir)
{
    double x;
    double y;

    if (fn_1_1F248() == 2) {
        x = 0.0f;
        y = 0.0f;
        if (racer->padNo < 0) {
            fn_1_C4C4(racer, dir);
        } else {
            x = HuPadStkXf[racer->padNo];
            y = HuPadStkYf[racer->padNo];
            dir->x = x;
            dir->y = y;
            dir->z = 0.0f;
        }
    }
}

/* Past the edge of the field (16000), slides the player back in; returns TRUE if it did. */
u8 fn_1_D0AC(M748_RACER *racer)
{
    double x = racer->pos.x;
    double z = racer->pos.z;
    double d2 = x * x + z * z;
    double d;

    if (d2 > 256000000.0) {
        d = sqrt(d2);
        racer->pos.x = racer->pos.x - 0.001 * (racer->pos.x - 16000.0 * (x / d));
        racer->pos.z = racer->pos.z - 0.001 * (racer->pos.z - 16000.0 * (z / d));
        return 1;
    }
    return 0;
}

M748_VECTOR *fn_1_D2EC(M748_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec->data) {
            fn_1_1371C(vec->data);
        }
        if (del > 0) {
            fn_1_1371C(vec);
        }
    }
    return vec;
}

M748_LINKNODE *fn_1_D370(M748_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1E61C(node, 0);
        if (del > 0) {
            fn_1_1371C(node);
        }
    }
    return node;
}

M748_LINKNODE *fn_1_D3C8(M748_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1E61C(node, 0);
        if (del > 0) {
            fn_1_1371C(node);
        }
    }
    return node;
}


void fn_1_D420(M748_LINKNODE *head, void (*func)(void *))
{
    M748_LINKNODE *end = head;
    M748_LINKNODE *first = head->prev;
    M748_LINKNODE *f = first;
    fn_1_D480(f, end, func);
}

void fn_1_D480(M748_LINKNODE *it, M748_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M748_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

s32 lbl_1_bss_3E8;
s32 lbl_1_bss_3EC;
s32 lbl_1_bss_3F0;
M748_DTORLINK lbl_1_bss_3FC;

void fn_1_D4E0(void)
{
    M748_LINKNODE *head;

    lbl_1_bss_3E8 = fn_1_12E4(2);
    lbl_1_bss_3EC = 210;
    lbl_1_bss_3F0 = 210;
    head = &lbl_1_bss_408;
    fn_1_1E610(head);
    fn_1_1344C(head, (void (*)(void *, s32))fn_1_D3C8, &lbl_1_bss_3FC);
}

extern void *lbl_1_data_1B8[];

M748_SCORES *fn_1_D56C(M748_SCORES *scores)
{
    u8 *base;
    s32 i;

    M748_ListenerInit(&scores->listener);
    base = (u8 *)&scores->shown;
    if (base) {
        base -= 0x10;
    }
    lbl_1_bss_2C = (M748_SCORES *)base;
    scores->listener.vtbl = lbl_1_data_1B8;
    scores->shown = 0;
    scores->slide = 0;
    scores->ended = 0;
    for (i = 0; i < 4; i++) {
        M748_SCOREENT *ent = &scores->ent[i];
        ent->unkC = 0.0f;
    }
    return scores;
}

/* Lays out a score box of the given size at (x, y), kept on screen. */
static inline void M748_ScoreLayout(M748_SCORES *scores, s32 no, u8 icon, float x, float y, float w, float h)
{
    M748_SCOREENT *ent = &scores->ent[no];
    float boxH = h - 6.0f;
    float iconW = 0.0f;
    float width;
    float halfW;
    float halfH;
    float numX;

    if (icon) {
        iconW = 48.0f;
    }
    width = ((s32)(iconW + w) + 15) & 0xFFF0;
    halfW = width * 0.5f;
    halfH = boxH * 0.5f;
    if (x + halfW > 562.0f) {
        x = 562.0f - halfW;
    }
    if (x - halfW < 16.0f) {
        x = 16.0f + halfW;
    }
    if (y + halfH > 442.0f) {
        y = 442.0f - halfH;
    }
    if (y - halfH < 39.0f) {
        y = 39.0f + halfH;
    }
    numX = x - halfW;
    numX += iconW + (width - iconW) * 0.5f - 0.5f * w;
    ent->width = width;
    ent->boxX = x;
    ent->boxY = y;
    ent->numX = numX;
    ent->numY = y;
}

void fn_1_D644(M748_SCORES *scores, s32 no, u8 icon, float x, float y, float w, float h)
{
    M748_ScoreLayout(scores, no, icon, x, y, w, h);
}

const HuVec2f lbl_1_rodata_800[4] = { { 0.0f, 220.0f }, { 640.0f, 220.0f }, { 0.0f, 480.0f }, { 640.0f, 480.0f } };

void fn_1_D854(M748_SCORES *scores, s32 no, s32 charNo)
{
    float y = lbl_1_rodata_800[no].y;
    float x = lbl_1_rodata_800[no].x;
    M748_SCOREENT *ent;
    MGSCORE *score;

    M748_ScoreLayout(scores, no, 1, x, y, 40.0f, 48.0f);
    ent = &scores->ent[no];
    ent->win = 0;
    ent->box = MgScoreBoxCreateChar(ent->width, 48, charNo);
    MgScoreBoxTPLvlSet(ent->box, 0.0f);
    MgScoreBoxDispSet(ent->box, FALSE);
    MgScoreBoxCharColorSet(ent->box, no);
    MgScoreBoxPosSet(ent->box, ent->boxX, ent->boxY);
    ent->score = score = MgScoreCreate(0xBA001A, -1, TRUE);
    MgScoreDigitNumSet(score, 2);
    MgScoreDispOff(score);
    MgScorePosSet(score, ent->numX, ent->numY);
    MgScoreColorSet(score, 255, 216, 21);
    ent->charNo = charNo;
    ent->value = 0;
}

void fn_1_DB90(M748_SCORES *scores, s32 no, s32 value)
{
    scores->ent[no].value = value;
}

void fn_1_DBA0(M748_SCORES *scores, s32 no)
{
    scores->ent[no].win = 1;
}

void fn_1_DBB4(M748_SCORES *scores)
{
    scores->ended = 1;
}

static inline void M748_ScoreShow(M748_SCOREENT *ent)
{
    MgScoreBoxPosSet(ent->box, ent->boxX, ent->boxY);
    MgScoreBoxDispSet(ent->box, TRUE);
    MgScoreBoxTPLvlSet(ent->box, 1.0f);
    MgScorePosSet(ent->score, ent->numX, ent->numY);
    MgScoreValueIntSet(ent->score, ent->value);
    MgScoreDispOn(ent->score);
    MgScoreTPLvlSet(ent->score, 1.0f);
}

void fn_1_DBC0(M748_SCORES *scores, M748_SCOREENT *ent)
{
    M748_ScoreShow(ent);
}

float lbl_1_bss_450;
s8 lbl_1_bss_454;

/* Shows the scores, sliding them off the sides once the game ends. */
void fn_1_DC50(M748_SCORES *scores)
{
    M748_SCOREENT *ent;
    s32 i;

    if (scores->shown) {
        for (i = 0; i < 4; i++) {
            ent = &scores->ent[i];
            if (lbl_1_bss_454 == 0) {
                lbl_1_bss_450 = 200.0 / fn_1_1CC8(0.5f);
                lbl_1_bss_454 = 1;
            }
            if (scores->slide) {
                if (i & 1) {
                    ent->boxX += lbl_1_bss_450;
                    ent->numX += lbl_1_bss_450;
                } else {
                    ent->boxX -= lbl_1_bss_450;
                    ent->numX -= lbl_1_bss_450;
                }
            }
            M748_ScoreShow(ent);
        }
    }
}

void fn_1_DDF0(M748_SCORES *scores, s32 ch)
{
    scores->listener.eventId &= ~(1 << ch);
    switch (ch) {
        case 0:
        case 1:
            break;
        case 2:
            scores->shown = 1;
            break;
        case 3:
            break;
        case 4:
            if (scores->ended) {
                scores->slide = 1;
            }
            break;
    }
}

M748_SCORES *fn_1_DE50(M748_SCORES *scores, s16 del)
{
    if (scores) {
        scores->listener.vtbl = lbl_1_data_1B8;
        if (&scores->shown) {
            lbl_1_bss_2C = NULL;
        }
        if (scores) {
            scores->listener.vtbl = lbl_1_data_94;
            if (scores) {
                fn_1_1E61C(&scores->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_1371C(scores);
        }
    }
    return scores;
}

void *fn_1_DEEC(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_2C = NULL;
        if (del > 0) {
            fn_1_1371C(obj);
        }
    }
    return obj;
}


/* ---- data for part 6 ---- */

void *lbl_1_data_120[6] = { NULL, NULL, fn_1_76C4, fn_1_7864, fn_1_7788, NULL };
void *lbl_1_data_138[6] = { NULL, NULL, fn_1_7A5C, fn_1_7C64, fn_1_7BB4, NULL };
void *lbl_1_data_150[6] = { NULL, NULL, fn_1_82C8, fn_1_836C, fn_1_83D0, NULL };
M748_PTMF lbl_1_data_168 = { 0, -1, fn_1_B76C };
M748_PTMF lbl_1_data_190 = { 0, -1, fn_1_9D3C };
M748_PTMF lbl_1_data_19C = { 0, -1, fn_1_9E2C };
M748_PTMF lbl_1_data_1A8 = { 0, -1, fn_1_B7D8 };
void *lbl_1_data_1B8[6] = { NULL, NULL, fn_1_DE50, fn_1_DDF0, fn_1_DC50, NULL };
