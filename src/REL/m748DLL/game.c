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
void *fn_1_7928(void *obj);
void *fn_1_3C20(void *obj);
void *fn_1_D56C(void *obj);
void *fn_1_5DB0(void *obj);
void *fn_1_8EB8(void *obj, s32 no);
void *fn_1_1FF0(void *obj);
void *fn_1_75F0(void *obj);
void *fn_1_7CE8(void *obj);
void fn_1_96FC(void);
void fn_1_97F8(void);
void fn_1_9EAC(void);
u8 fn_1_9C50(void);
u8 fn_1_8C70(void);
void fn_1_8E14(void);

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

void *fn_1_6B60(void *obj, HuVecF *pos);
void *fn_1_5FDC(void *obj, HuVecF *pos);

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
