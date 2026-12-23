#include "REL/m779DLL.h"
#include "REL/m779DLL_vec.h"

static inline void *M779_VecData(M779_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M779_VecFree(M779_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_13A6C(data);
}

#define M779_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M779_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))
#define M779_SETSTATE(obj, lbl)      \
    {                                \
        M779_PTMF next = lbl;        \
        (obj)->state = next;         \
    }

/* The gravity step per frame (9.80665 m/s^2 at 60 fps, in units of 1/36). */
#define M779_GRAVITY 0.27240694444444447

static inline M779_DROPPER *M779_Dropper(void)
{
    M779_DROPPER *a = lbl_1_bss_20;
    M779_DROPPER *b = a;
    return b;
}

static inline M779_JETS *M779_Jets(void)
{
    M779_JETS *a = lbl_1_bss_34;
    M779_JETS *b = a;
    return b;
}

static inline float M779_VecMag(HuVecF *v)
{
    return PSVECMag(v);
}

/* ---- falling items (first file): the item dropper hangs two item models, left and right ---- */

s32 lbl_1_bss_0;
M779_DTORLINK lbl_1_bss_4;
M779_LINKNODE lbl_1_bss_10;
M779_PTMF lbl_1_data_0 = { 0, -1, fn_1_91C };
M779_PTMF lbl_1_data_C = { 0, -1, fn_1_B74 };
void *lbl_1_data_18[5] = { NULL, NULL, fn_1_170, fn_1_378, fn_1_2A0 };
void *lbl_1_data_2C[5] = { NULL, NULL, fn_1_10F0, NULL, fn_1_11B4 };

static inline void M779_ListenerInit(M779_LISTENER *l)
{
    fn_1_1EDB8(&l->node);
    l->vtbl = lbl_1_data_2C;
    l->eventId = 0;
}

M779_DROPPER *fn_1_0(M779_DROPPER *drop)
{
    M779_LISTENER *base = &drop->listener;
    M779_MODEL *p;

    M779_ListenerInit(base);
    fn_1_1EE7C(&base->node, &lbl_1_bss_4DC);
    p = drop->models;
    if (p) {
        p = (M779_MODEL *)((u8 *)p - 0x10);
    }
    lbl_1_bss_20 = (M779_DROPPER *)p;
    drop->listener.vtbl = lbl_1_data_18;
    fn_1_20704(&drop->models[0], 0x9D0005);
    fn_1_20704(&drop->models[1], 0x9D0006);
    fn_1_20704(&drop->models[2], 0x9D0007);
    fn_1_20704(&drop->models[3], 0x9D0008);
    fn_1_20BB0(&drop->models[0], 1);
    fn_1_20BB0(&drop->models[1], 1);
    fn_1_20BB0(&drop->models[2], 1);
    fn_1_20BB0(&drop->models[3], 1);
    return drop;
}

M779_MODEL *fn_1_110(M779_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            fn_1_20B68(model, -1);
        }
        if (del > 0) {
            fn_1_13A6C(model);
        }
    }
    return model;
}

M779_DROPPER *fn_1_170(M779_DROPPER *drop, s16 del)
{
    if (drop) {
        drop->listener.vtbl = lbl_1_data_18;
        fn_1_640();
        if (&drop->models[3] && &drop->models[3]) {
            fn_1_20B68(&drop->models[3], -1);
        }
        if (&drop->models[2] && &drop->models[2]) {
            fn_1_20B68(&drop->models[2], -1);
        }
        if (&drop->models[1] && &drop->models[1]) {
            fn_1_20B68(&drop->models[1], -1);
        }
        if (&drop->models[0] && &drop->models[0]) {
            fn_1_20B68(&drop->models[0], -1);
        }
        if (&drop->models[0]) {
            lbl_1_bss_20 = NULL;
        }
        if (drop) {
            drop->listener.vtbl = lbl_1_data_2C;
            if (drop) {
                fn_1_1EDC4(&drop->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_13A6C(drop);
        }
    }
    return drop;
}

void fn_1_2A0(M779_DROPPER *drop)
{
    lbl_1_bss_0 = fn_1_1F9F0();
    fn_1_72C();
}

/* Drops an item from the left (side 1) or right hook. */
void fn_1_2D0(M779_DROPPER *drop, HuVecF *pos, u8 side)
{
    if (side) {
        M779_ITEM *item = fn_1_1396C(sizeof(M779_ITEM));
        if (item) {
            item = fn_1_3A0(item, &drop->models[0], &drop->models[2], pos, side);
        }
    } else {
        M779_ITEM *item = fn_1_1396C(sizeof(M779_ITEM));
        if (item) {
            item = fn_1_3A0(item, &drop->models[1], &drop->models[3], pos, side);
        }
    }
}

void fn_1_378(M779_LISTENER *obj, s32 ch)
{
    obj->eventId &= ~(u32)(1 << ch);
    switch (ch) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            break;
    }
}

M779_ITEM *fn_1_3A0(M779_ITEM *item, M779_MODEL *src, M779_MODEL *unused, HuVecF *pos, u8 side)
{
    M779_LINKNODE *node = &item->node;

    fn_1_1EDB8(node);
    item->alive = 1;
    item->dead = 0;
    item->side = side;
    item->pos = *pos;
    item->tpLvl = 0.0f;
    fn_1_20A04(&item->model, src);
    fn_1_1EE7C(&item->node, &lbl_1_bss_10);
    fn_1_20F44(&item->model, 5);
    fn_1_20BB0(&item->model, 0x4000);
    fn_1_20BE8(&item->model, 1);
    fn_1_21608(&item->model);
    item->pos.y = 2000.0f;
    item->vel.x = 0.0f;
    item->vel.y = 0.0f;
    item->vel.z = 0.0f;
    item->rot.x = 0.0f;
    item->rot.y = 0.0f;
    item->rot.z = 0.0f;
    item->vel.y = -M779_GRAVITY * fn_1_11CC(2.0f);
    fn_1_105CC(1, 0x78B, &item->pos);
    fn_1_7F4(item);
    M779_SETSTATE(item, lbl_1_data_0);
    return item;
}

M779_LINKNODE *fn_1_564(M779_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EDC4(node, 0);
        if (del > 0) {
            fn_1_13A6C(node);
        }
    }
    return node;
}

static inline void M779_ItemFree(M779_ITEM *item)
{
    if (&item->model && &item->model) {
        fn_1_20B68(&item->model, -1);
    }
    if (item) {
        fn_1_1EDC4(&item->node, 0);
    }
}

M779_ITEM *fn_1_5BC(M779_ITEM *item, s16 del)
{
    if (item) {
        M779_ItemFree(item);
        if (del > 0) {
            fn_1_13A6C(item);
        }
    }
    return item;
}

static inline void M779_ItemDelete(M779_ITEM *item)
{
    M779_ItemFree(item);
    fn_1_13A6C(item);
}

static inline u8 M779_ItemsEmpty(void)
{
    u8 empty = 0;
    if (lbl_1_bss_10.prev == &lbl_1_bss_10 && lbl_1_bss_10.prev == lbl_1_bss_10.next) {
        empty = 1;
    }
    return empty;
}

/* Deletes every item. */
void fn_1_640(void)
{
    while (!M779_ItemsEmpty()) {
        M779_LINKNODE *node = lbl_1_bss_10.next;
        M779_LINKNODE *n = node;
        M779_ITEM *item = (M779_ITEM *)n;
        if (item) {
            M779_ItemDelete(item);
        }
    }
}

void fn_1_72C(void)
{
    fn_1_11E0(&lbl_1_bss_10, (void (*)(void *))fn_1_75C);
}

void fn_1_75C(M779_ITEM *item)
{
    M779_CALLPTMF1(item->state, item);
    if (!item->dead) {
        fn_1_7F4(item);
    } else if (item) {
        M779_ItemDelete(item);
    }
}

/* Puts the model where the item is, swinging out from its hook as it falls. */
void fn_1_7F4(M779_ITEM *item)
{
    if (item->tpLvl > 0.0f) {
        HuVecF pos = item->pos;
        HuVecF rot = item->rot;
        float tilt = item->pos.y / 20.0;
        float ofs = item->pos.y * 0.25f;
        if (!item->side) {
            rot.z = tilt;
            pos.x -= ofs;
        } else {
            rot.z = -tilt;
            pos.x += ofs;
        }
        fn_1_20F0C(&item->model, 1.0f);
        fn_1_20D60(&item->model, &rot);
        fn_1_20CD0(&item->model, &pos);
        fn_1_20F0C(&item->model, item->tpLvl);
    }
}

static inline M779_SPLASHMAN *M779_SplashMan(void)
{
    M779_SPLASHMAN *a = lbl_1_bss_18;
    M779_SPLASHMAN *b = a;
    return b;
}

/* Falling. */
void fn_1_91C(M779_ITEM *item)
{
    item->vel.y -= M779_GRAVITY;
    item->pos.y += item->vel.y;
    if (lbl_1_bss_0 != 2) {
        item->alive = 0;
        item->tpLvl -= 1.0 / fn_1_11B8(0.5);
    } else {
        item->tpLvl = (2000.0f - item->pos.y) / 200.0f;
    }
    if (item->pos.y < 0.0f) {
        if (lbl_1_bss_0 == 2) {
            M779_SPLASH *splash = fn_1_1396C(sizeof(M779_SPLASH));
            if (splash) {
                splash = fn_1_8A9C(splash, &item->pos);
            }
            fn_1_9CEC(M779_SplashMan());
            fn_1_105CC(1, 0x78C, &item->pos);
        }
        item->pos.y = 0.0f;
        fn_1_AE0(item);
    }
    if (item->tpLvl > 1.0f) {
        item->tpLvl = 1.0f;
    }
    if (item->tpLvl < 0.0f) {
        item->tpLvl = 0.0f;
    }
}

/* Landed: bounce once and fade. */
void fn_1_AE0(M779_ITEM *item)
{
    fn_1_B9D8();
    item->vel.y = -M779_GRAVITY * fn_1_11CC(0.5f);
    item->alive = 0;
    M779_SETSTATE(item, lbl_1_data_C);
}

void fn_1_B74(M779_ITEM *item)
{
    item->vel.y += M779_GRAVITY;
    item->pos.y += item->vel.y;
    if (item->pos.y < 0.0f) {
        item->pos.y = 0.0f;
    }
    if (lbl_1_bss_0 != 2) {
        item->alive = 0;
        item->tpLvl -= 1.0 / fn_1_11B8(0.5);
    } else {
        item->tpLvl = (2000.0f - item->pos.y) / 200.0f;
    }
    if (item->tpLvl > 1.0f) {
        item->tpLvl = 1.0f;
    }
    if (item->tpLvl < 0.0f) {
        item->dead = 1;
    }
}

/* Catch test: a live item less than 120 above pos and within 180 of it sideways is caught;
   out gets the direction to push the catcher (random when straight below). */
BOOL fn_1_CB0(HuVecF *pos, HuVecF *out)
{
    M779_LINKNODE *it = lbl_1_bss_10.prev;
    M779_LINKNODE *end = &lbl_1_bss_10;
    BOOL hit = FALSE;

    while (it != end) {
        M779_ITEM *item = (M779_ITEM *)it;
        if (item->alive) {
            float dy = item->pos.y - pos->y;
            if (dy < 120.0f && dy > 0.0f) {
                HuVecF d;
                float dist;
                d.x = pos->x - item->pos.x;
                d.y = 0.0f;
                d.z = pos->z - item->pos.z;
                dist = M779_VecMag(&d);
                if (dist < 180.0f) {
                    M779_CATCHFX *fx = fn_1_1396C(sizeof(M779_CATCHFX));
                    if (fx) {
                        fx = fn_1_9074(fx, &item->pos);
                    }
                    fn_1_10B54(1, 0x789, &item->pos);
                    out->x = pos->x - item->pos.x;
                    out->z = pos->z - item->pos.z;
                    out->y = 0.0f;
                    if (fabs(out->x) < 0.1 && fabs(out->z) < 0.1) {
                        Mtx m;
                        HuVecF axis;
                        axis.x = 0.0f;
                        axis.y = 0.0f;
                        axis.z = 1.0f;
                        PSMTXRotRad(m, 'y', 0.017453292f * (360.0f * fn_1_23358() - 180.0f));
                        PSMTXMultVec(m, &axis, out);
                    } else {
                        PSVECNormalize(out, out);
                    }
                    hit = TRUE;
                }
            }
        }
        it = it->prev;
    }
    return hit;
}

/* Nearest live item within 220 sideways of pos. */
BOOL fn_1_F78(HuVecF *pos, HuVecF *out)
{
    M779_LINKNODE *it = lbl_1_bss_10.prev;
    M779_LINKNODE *end = &lbl_1_bss_10;
    BOOL found = FALSE;
    float best = 220.0f;

    while (it != end) {
        M779_ITEM *item = (M779_ITEM *)it;
        if (item->alive) {
            HuVecF d;
            float dist;
            d.x = pos->x - item->pos.x;
            d.y = 0.0f;
            d.z = pos->z - item->pos.z;
            dist = M779_VecMag(&d);
            if (best > dist) {
                best = dist;
                found = TRUE;
                out->x = item->pos.x;
                out->y = item->pos.y;
                out->z = item->pos.z;
            }
        }
        it = it->prev;
    }
    return found;
}

M779_DROPPER *fn_1_1094(M779_DROPPER *drop, s16 del)
{
    if (drop) {
        lbl_1_bss_20 = NULL;
        if (del > 0) {
            fn_1_13A6C(drop);
        }
    }
    return drop;
}

M779_LISTENER *fn_1_10F0(M779_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_2C;
        if (obj) {
            fn_1_1EDC4(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_13A6C(obj);
        }
    }
    return obj;
}

M779_LINKNODE *fn_1_115C(M779_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EDC4(node, 0);
        if (del > 0) {
            fn_1_13A6C(node);
        }
    }
    return node;
}

void fn_1_11B4(void) { }

double fn_1_11B8(double sec)
{
    return sec * 60.0;
}

float fn_1_11CC(float sec)
{
    return 60.0f * sec;
}

void fn_1_11E0(M779_LINKNODE *head, void (*func)(void *))
{
    M779_LINKNODE *end = head;
    M779_LINKNODE *first = head->prev;
    M779_LINKNODE *f = first;
    fn_1_1240(f, end, func);
}

void fn_1_1240(M779_LINKNODE *it, M779_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M779_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

void fn_1_12A0(void)
{
    M779_LINKNODE *head = &lbl_1_bss_10;
    fn_1_1EDB8(head);
    {
        M779_LINKNODE *h = head;
        fn_1_1379C(h, (void (*)(void *, s32))fn_1_12F8, &lbl_1_bss_4);
    }
}

M779_LINKNODE *fn_1_12F8(M779_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EDC4(node, 0);
        if (del > 0) {
            fn_1_13A6C(node);
        }
    }
    return node;
}

/* ---- angles and line geometry, the minigame object and its script (second file) ---- */

static inline s32 M779_AngToS16(float ang)
{
    return (s32)(182.04444444444445 * ang);
}

/* Signed difference a - b of two angles in degrees, wrapped to -180..180. */
float fn_1_1350(float a, float b)
{
    s32 ia = M779_AngToS16(a);
    s32 ib = M779_AngToS16(b);
    s32 d = (u16)(ia - ib - 0x8000) - 0x8000;
    return 0.0054931640625 * d;
}

static inline float M779_AngDiff(float a, float b)
{
    s32 ia = M779_AngToS16(a);
    s32 ib = M779_AngToS16(b);
    s32 d = (u16)(ia - ib - 0x8000) - 0x8000;
    return 0.0054931640625 * d;
}

/* The angle difference a - b, clamped to -max..max. */
float fn_1_1408(float a, float b, float max)
{
    float d = M779_AngDiff(a, b);
    float r;
    if (d < -max) {
        r = -max;
    } else if (d > max) {
        r = max;
    } else {
        r = d;
    }
    return r;
}

double fn_1_156C(HuVecF *a, HuVecF *b)
{
    return (double)a->z * b->z + ((double)a->x * b->x + (double)a->y * b->y);
}

static inline double M779_Dot(HuVecF *a, HuVecF *b)
{
    return (double)a->z * b->z + ((double)a->x * b->x + (double)a->y * b->y);
}

/* Projects pt onto the line from a through b: out is the foot, the result how far along
   (0 at a, 1 at b). */
double fn_1_159C(HuVecF *a, HuVecF *b, HuVecF *pt, HuVecF *out)
{
    HuVecF d;
    double len2;
    double t;

    PSVECSubtract(b, a, &d);
    len2 = M779_Dot(&d, &d);
    t = (M779_Dot(pt, &d) - M779_Dot(a, &d)) / len2;
    PSVECScale(&d, &d, t);
    PSVECAdd(a, &d, out);
    return t;
}

static inline double M779_Project(HuVecF *a, HuVecF *b, HuVecF *pt, HuVecF *out)
{
    HuVecF d;
    double len2;
    double t;

    PSVECSubtract(b, a, &d);
    len2 = M779_Dot(&d, &d);
    t = (M779_Dot(pt, &d) - M779_Dot(a, &d)) / len2;
    PSVECScale(&d, &d, t);
    PSVECAdd(a, &d, out);
    return t;
}

static inline u8 M779_InUnit(double t)
{
    u8 in = 0;
    if (t >= 0.0 && t <= 1.0) {
        in = 1;
    }
    return in;
}

/* TRUE if pt projects onto the segment a-b (the foot in out). */
u8 fn_1_16EC(HuVecF *a, HuVecF *b, HuVecF *pt, HuVecF *out)
{
    return M779_InUnit(M779_Project(a, b, pt, out));
}

static inline u8 M779_OnSegment(HuVecF *a, HuVecF *b, HuVecF *pt, HuVecF *out)
{
    return M779_InUnit(M779_Project(a, b, pt, out));
}

/* Distance from pt to the segment a-b when it projects onto it, else -1. */
double fn_1_18DC(HuVecF *a, HuVecF *b, HuVecF *pt, HuVecF *out)
{
    if (M779_OnSegment(a, b, pt, out)) {
        float dx = pt->x - out->x;
        float dy = pt->y - out->y;
        float dz = pt->z - out->z;
        return sqrt((double)dz * dz + ((double)dx * dx + (double)dy * dy));
    }
    return -1.0;
}

void *lbl_1_data_4C[11] = { NULL, NULL, fn_1_1DB4, fn_1_1E4C, fn_1_1FD8, fn_1_229C, NULL, NULL, fn_1_234C, fn_1_2344, fn_1_2014 };
const char lbl_1_data_40[] = "test %d\n";

M779_GAME *fn_1_1D40(M779_GAME *game)
{
    fn_1_1FAB0(&game->core);
    fn_1_28144(&game->thread, 0x8000);
    game->core.vtbl = lbl_1_data_4C;
    game->thread.vtbl = lbl_1_data_4C + 6;
    fn_1_1C860(&game->man);
    fn_1_2A658(&game->timer, 0);
    return game;
}

M779_GAME *fn_1_1DB4(M779_GAME *game, s16 del)
{
    if (game) {
        game->core.vtbl = lbl_1_data_4C;
        game->thread.vtbl = lbl_1_data_4C + 6;
        fn_1_2A6F0(&game->timer, -1);
        fn_1_1C970(&game->man, -1);
        fn_1_281C0(&game->thread, 0);
        fn_1_1FB34(&game->core, 0);
        if (del > 0) {
            fn_1_13A6C(game);
        }
    }
    return game;
}

/* Builds the scene: the splash pool, the pool, the camera, the item dropper and the
   eight swimmers (two per team, ordered by fn_1_E904). */
void fn_1_1E4C(M779_GAME *game)
{
    s32 i;
    void *splashes;
    void *pool;
    void *cam;
    void *lane;
    void *dropper;
    void *fx;
    void *swimmer;
    s32 order[8];

    fn_1_221EC();
    fn_1_232A4(OSGetTick());
    splashes = fn_1_1396C(0x18);
    if (splashes) {
        splashes = fn_1_9AD8(splashes);
    }
    pool = fn_1_1396C(0x78);
    if (pool) {
        pool = fn_1_7428(pool);
    }
    cam = fn_1_1396C(0x20);
    if (cam) {
        cam = fn_1_3988(cam);
    }
    lane = fn_1_1396C(0x14);
    if (lane) {
        lane = fn_1_2354(lane);
    }
    dropper = fn_1_1396C(0x18);
    if (dropper) {
        dropper = fn_1_0(dropper);
    }
    fx = fn_1_1396C(0x18);
    if (fx) {
        fx = fn_1_82DC(fx);
    }
    fn_1_E904(order);
    for (i = 0; i < 8; i++) {
        swimmer = fn_1_1396C(0xA4);
        if (swimmer) {
            swimmer = fn_1_AF58(swimmer, order[i], i >> 1, (i & 1) == 0);
        }
        printf(lbl_1_data_40, i);
    }
    game->noResult = _CheckFlag(0x30005) != 0;
    CharEffectLayerSet(6);
}

void fn_1_1FD8(M779_GAME *game)
{
    fn_1_2826C(&game->thread, 0);
    fn_1_1F8B8();
    fn_1_B498();
    fn_1_1CE24();
}

/* The script: channel 0 is the opening, 1 the start, 2 the game until time runs out or it
   is decided, 3 the finish and 4 the results. */
void fn_1_2014(M779_GAME *game)
{
    s32 se;
    s32 stream;

    fn_1_F948(1, 0x30, 0x50, 1.2f);
    fn_1_F918(0x68, 0x7F, 2300.0f, 1250.0f);
    se = fn_1_F8C8(0x78A);
    fn_1_1F794(0);
    fn_1_203CC();
    while (!fn_1_1F82C()) {
        fn_1_282F0(&game->thread, 0);
    }
    stream = HuAudBGMPlay(0x3A);
    fn_1_1F794(1);
    fn_1_20030();
    while (!fn_1_200F0()) {
        fn_1_282F0(&game->thread, 0);
    }
    fn_1_1F794(2);
    fn_1_2A744(&game->timer, fn_1_22C0(30), 0, 0);
    fn_1_2A7FC(&game->timer, 1, 0);
    fn_1_2A8EC(&game->timer, 1);
    fn_1_27244();
    while (!fn_1_2238(game)) {
        fn_1_282F0(&game->thread, 0);
    }
    fn_1_2A9A0(&game->timer);
    HuAudSStreamFadeOut(stream, 1000);
    fn_1_2174(game);
    fn_1_20424();
    while (TRUE) {
        fn_1_282F0(&game->thread, -1);
    }
}

void fn_1_2174(M779_GAME *game)
{
    u8 win;
    s32 jingle;

    fn_1_1F794(3);
    fn_1_B930();
    fn_1_B6E0(game->noResult);
    fn_1_20090();
    while (!fn_1_200F0()) {
        fn_1_282F0(&game->thread, 0);
    }
    fn_1_1F794(4);
    win = fn_1_BEC0();
    if (win) {
        jingle = 0x6A;
    } else {
        jingle = 0x68;
    }
    HuAudJinglePlay(jingle);
    fn_1_2016C();
    while (!fn_1_200F0()) {
        fn_1_282F0(&game->thread, 0);
    }
}

/* TRUE once the timer has run out or the game is decided. */
u8 fn_1_2238(M779_GAME *game)
{
    u8 done = TRUE;
    if (!fn_1_2AA38(&game->timer) && !fn_1_B594(game->noResult)) {
        done = FALSE;
    }
    return done;
}

/* Exit: frees the swimmers, then every listener. */
void fn_1_229C(void)
{
    fn_1_AEB4();
    fn_1_1F928();
}

s32 fn_1_22C0(s32 sec)
{
    return sec * 60;
}

s32 lbl_1_bss_28;
s32 lbl_1_bss_2C;
s32 lbl_1_bss_30;

void fn_1_22C8(void)
{
    lbl_1_bss_28 = 120;
    lbl_1_bss_2C = fn_1_11B8(3.5);
    lbl_1_bss_30 = fn_1_11B8(3.5);
}

#ifdef __MWERKS__
asm void fn_1_2344(void)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_2014
}

asm void fn_1_234C(void)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_1DB4
}
#else
void fn_1_2344(void) { }
void fn_1_234C(void) { }
#endif

/* ---- water jets (third file): shot up from the pool's edge, caught like items, each with a
   ring drawn on the water below it ---- */

s16 lbl_1_bss_48;
HuVecF lbl_1_bss_4C[33];
s32 lbl_1_bss_1D8;
M779_DTORLINK lbl_1_bss_1DC;
M779_LINKNODE lbl_1_bss_1E8;
M779_PTMF lbl_1_data_78 = { 0, -1, fn_1_2D14 };
M779_PTMF lbl_1_data_84 = { 0, -1, fn_1_3008 };
M779_PTMF lbl_1_data_90 = { 0, -1, fn_1_3008 };
void *lbl_1_data_9C[5] = { NULL, NULL, fn_1_2564, fn_1_26B8, fn_1_2628 };

static inline void M779_ListenerInit2(M779_LISTENER *l)
{
    fn_1_1EDB8(&l->node);
    l->vtbl = lbl_1_data_2C;
    l->eventId = 0;
}

M779_JETS *fn_1_2354(M779_JETS *jets)
{
    M779_LISTENER *base = &jets->listener;
    M779_MODEL *p;
    s32 i;

    M779_ListenerInit2(base);
    fn_1_1EE7C(&base->node, &lbl_1_bss_4DC);
    p = &jets->model;
    if (p) {
        p = (M779_MODEL *)((u8 *)p - 0x10);
    }
    lbl_1_bss_34 = (M779_JETS *)p;
    jets->listener.vtbl = lbl_1_data_9C;
    fn_1_20704(&jets->model, 0x9D0004);
    fn_1_20BB0(&jets->model, 1);
    for (i = 0; i < 33; i++) {
        float ang = 360.0f * ((i & 31) * 0.03125f) - 180.0f;
        float rad;
        ang += 90.0f;
        if (ang > 180.0f) {
            ang -= 360.0f;
        }
        rad = 3.141592653589793 * ang / 180.0;
        lbl_1_bss_4C[i].x = 40.0 * cos(rad);
        lbl_1_bss_4C[i].y = 0.0f;
        lbl_1_bss_4C[i].z = 40.0 * sin(rad);
    }
    return jets;
}

M779_JETS *fn_1_2564(M779_JETS *jets, s16 del)
{
    if (jets) {
        jets->listener.vtbl = lbl_1_data_9C;
        fn_1_2A90();
        if (&jets->model && &jets->model) {
            fn_1_20B68(&jets->model, -1);
        }
        if (&jets->model) {
            lbl_1_bss_34 = NULL;
        }
        if (jets) {
            jets->listener.vtbl = lbl_1_data_2C;
            if (jets) {
                fn_1_1EDC4(&jets->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_13A6C(jets);
        }
    }
    return jets;
}

void fn_1_2628(M779_JETS *jets)
{
    lbl_1_bss_1D8 = fn_1_1F9F0();
    fn_1_2B84();
}

/* Shoots a jet from pos in direction ang (degrees about y). */
void fn_1_2658(M779_JETS *jets, HuVecF *pos, float ang)
{
    M779_JET *jet = fn_1_1396C(sizeof(M779_JET));
    if (jet) {
        jet = fn_1_2720(jet, &jets->model, pos, ang);
    }
}

void fn_1_26B8(M779_LISTENER *obj, s32 ch)
{
    obj->eventId &= ~(u32)(1 << ch);
    switch (ch) {
        case 0:
        case 1:
        case 2:
            break;
        case 3:
            fn_1_3400();
            break;
        case 4:
            break;
    }
}

M779_JET *fn_1_2720(M779_JET *jet, M779_MODEL *src, HuVecF *pos, float ang)
{
    M779_LINKNODE *node = &jet->node;
    s32 mdlId;
    HuVecF vel;
    float frames;
    Mtx rotY;
    Mtx m;

    fn_1_1EDB8(node);
    jet->alive = 1;
    jet->dead = 0;
    jet->pos = *pos;
    jet->tpLvl = 1.0f;
    jet->scale = 1.0f;
    fn_1_20A04(&jet->model, src);
    fn_1_1EE7C(&jet->node, &lbl_1_bss_1E8);
    mdlId = jet->model.id;
    Hu3DMotionSet(mdlId, lbl_1_bss_48);
    fn_1_20F44(&jet->model, 5);
    fn_1_20BB0(&jet->model, 0x4000);
    fn_1_20BE8(&jet->model, 1);
    fn_1_20BE8(&jet->model, 0x40000);
    fn_1_20BE8(&jet->model, 0x40000002);
    fn_1_20BE8(&jet->model, 0x40000080);
    fn_1_20F0C(&jet->model, jet->tpLvl);
    fn_1_20EC4(&jet->model, jet->scale);
    vel.y = vel.x = 0.0f;
    frames = fn_1_11CC(1.0f);
    vel.z = (400.0f + 600.0f * fn_1_23358()) / frames;
    PSMTXRotRad(m, 'X', -1.0471976f);
    PSMTXRotRad(rotY, 'Y', 0.017453292f * ang);
    PSMTXConcat(rotY, m, m);
    PSMTXMultVec(m, &vel, &jet->vel);
    jet->hookMdl = Hu3DHookFuncCreate(fn_1_34A8);
    Hu3DModelLayerSet(jet->hookMdl, 2);
    Hu3DData[jet->hookMdl].hookData = jet;
    jet->rot.z = jet->rot.x = 0.0f;
    jet->rot.y = ang;
    fn_1_2C54(jet);
    M779_SETSTATE(jet, lbl_1_data_78);
    return jet;
}

M779_LINKNODE *fn_1_29AC(M779_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EDC4(node, 0);
        if (del > 0) {
            fn_1_13A6C(node);
        }
    }
    return node;
}

static inline void M779_JetFree(M779_JET *jet)
{
    Hu3DModelKill(jet->hookMdl);
    if (&jet->model && &jet->model) {
        fn_1_20B68(&jet->model, -1);
    }
    if (jet) {
        fn_1_1EDC4(&jet->node, 0);
    }
}

M779_JET *fn_1_2A04(M779_JET *jet, s16 del)
{
    if (jet) {
        M779_JetFree(jet);
        if (del > 0) {
            fn_1_13A6C(jet);
        }
    }
    return jet;
}

static inline void M779_JetDelete(M779_JET *jet)
{
    M779_JetFree(jet);
    fn_1_13A6C(jet);
}

static inline u8 M779_JetsEmpty(void)
{
    u8 empty = 0;
    if (lbl_1_bss_1E8.prev == &lbl_1_bss_1E8 && lbl_1_bss_1E8.prev == lbl_1_bss_1E8.next) {
        empty = 1;
    }
    return empty;
}

/* Deletes every jet. */
void fn_1_2A90(void)
{
    while (!M779_JetsEmpty()) {
        M779_LINKNODE *node = lbl_1_bss_1E8.next;
        M779_LINKNODE *n = node;
        M779_JET *jet = (M779_JET *)n;
        if (jet) {
            M779_JetDelete(jet);
        }
    }
}

void fn_1_2B84(void)
{
    fn_1_3818(&lbl_1_bss_1E8, (void (*)(void *))fn_1_2BB4);
}

void fn_1_2BB4(M779_JET *jet)
{
    M779_CALLPTMF1(jet->state, jet);
    if (!jet->dead) {
        fn_1_2C54(jet);
    } else if (jet) {
        M779_JetDelete(jet);
    }
}

/* Spins the jet's model and puts it in place. */
void fn_1_2C54(M779_JET *jet)
{
    if (jet->tpLvl > 0.0f) {
        jet->rot.x += 1000.0f / fn_1_11CC(1.0f);
        if (jet->rot.x > 180.0f) {
            jet->rot.x -= 360.0f;
        }
        fn_1_20F0C(&jet->model, jet->tpLvl);
        fn_1_20D60(&jet->model, &jet->rot);
        fn_1_20CD0(&jet->model, &jet->pos);
    }
}

/* Flying: grows to double size; inside the pool (radius 600) it splashes down at the water,
   outside it falls away. */
void fn_1_2D14(M779_JET *jet)
{
    jet->scale += 1.0f / fn_1_11CC(0.5f);
    if (jet->scale > 2.0f) {
        jet->scale = 2.0f;
    }
    fn_1_20EC4(&jet->model, jet->scale);
    jet->vel.y -= M779_GRAVITY;
    jet->pos.x += jet->vel.x;
    jet->pos.y += jet->vel.y;
    jet->pos.z += jet->vel.z;
    if (lbl_1_bss_1D8 != 2) {
        jet->alive = 0;
        jet->tpLvl -= 1.0 / fn_1_11B8(0.5);
    }
    {
        float x = jet->pos.x;
        float z = jet->pos.z;
        if ((double)x * x + (double)z * z < 360000.0) {
            if (jet->pos.y < 0.0f) {
                fn_1_2F1C(jet);
                if (jet->tpLvl > 0.0f) {
                    M779_SPLASH2 *fx;
                    jet->tpLvl = 0.0f;
                    fx = fn_1_1396C(sizeof(M779_SPLASH2));
                    if (fx) {
                        fx = fn_1_850C(fx, &jet->pos);
                    }
                }
                jet->dead = 1;
            }
        } else if (jet->pos.y < -2000.0f) {
            fn_1_2FBC(jet);
        }
    }
}

/* Bounces off: half speed, upwards, then fades. */
void fn_1_2F1C(M779_JET *jet)
{
    jet->alive = 0;
    jet->vel.x *= 0.5;
    jet->vel.y *= -0.5;
    jet->vel.z *= 0.5;
    M779_SETSTATE(jet, lbl_1_data_84);
}

void fn_1_2FBC(M779_JET *jet)
{
    jet->alive = 0;
    M779_SETSTATE(jet, lbl_1_data_90);
}

/* Fading out while falling. */
void fn_1_3008(M779_JET *jet)
{
    jet->vel.y -= M779_GRAVITY;
    jet->pos.x += jet->vel.x;
    jet->pos.y += jet->vel.y;
    jet->pos.z += jet->vel.z;
    jet->tpLvl -= 1.0 / fn_1_11B8(0.5);
    if (jet->tpLvl < 0.0f) {
        jet->dead = 1;
    }
}

void fn_1_30CC(void) { }

/* Catch test for jets: within 75 sideways and less than 120 above pos; the jet bounces off
   and out gets its new velocity. */
BOOL fn_1_30D0(HuVecF *pos, HuVecF *out)
{
    M779_LINKNODE *first = lbl_1_bss_1E8.prev;
    M779_LINKNODE *f = first;
    M779_JET *jet = (M779_JET *)f;
    M779_LINKNODE *end = &lbl_1_bss_1E8;
    BOOL hit = FALSE;

    while ((M779_LINKNODE *)jet != end) {
        if (jet->alive) {
            float dy = jet->pos.y - pos->y;
            if (dy < 120.0f && dy > 0.0f) {
                HuVecF d;
                float dist;
                d.x = pos->x - jet->pos.x;
                d.y = 0.0f;
                d.z = pos->z - jet->pos.z;
                dist = M779_VecMag(&d);
                if (dist < 75.0f) {
                    M779_CATCHFX *fx = fn_1_1396C(sizeof(M779_CATCHFX));
                    if (fx) {
                        fx = fn_1_9074(fx, &jet->pos);
                    }
                    fn_1_10B54(1, 0x789, &jet->pos);
                    jet->alive = 0;
                    jet->vel.x *= 0.5;
                    jet->vel.y *= -0.5;
                    jet->vel.z *= 0.5;
                    M779_SETSTATE(jet, lbl_1_data_84);
                    out->x = jet->vel.x;
                    out->y = jet->vel.y;
                    out->z = jet->vel.z;
                    hit = TRUE;
                }
            }
        }
        {
            M779_LINKNODE *next = jet->node.prev;
            jet = (M779_JET *)next;
        }
    }
    return hit;
}

/* Nearest live jet within 150 sideways of pos. */
BOOL fn_1_32E4(HuVecF *pos, HuVecF *out)
{
    M779_LINKNODE *first = lbl_1_bss_1E8.prev;
    M779_LINKNODE *f = first;
    M779_JET *jet = (M779_JET *)f;
    M779_LINKNODE *end = &lbl_1_bss_1E8;
    BOOL found = FALSE;
    float best = 150.0f;

    while ((M779_LINKNODE *)jet != end) {
        if (jet->alive) {
            HuVecF d;
            float dist;
            d.x = pos->x - jet->pos.x;
            d.y = 0.0f;
            d.z = pos->z - jet->pos.z;
            dist = M779_VecMag(&d);
            if (best > dist) {
                best = dist;
                found = TRUE;
                out->x = jet->pos.x;
                out->y = jet->pos.y;
                out->z = jet->pos.z;
            }
        }
        {
            M779_LINKNODE *next = jet->node.prev;
            jet = (M779_JET *)next;
        }
    }
    return found;
}

/* Time up: every jet still flying falls away. */
void fn_1_3400(void)
{
    M779_LINKNODE *first = lbl_1_bss_1E8.prev;
    M779_LINKNODE *f = first;
    M779_JET *jet = (M779_JET *)f;
    M779_LINKNODE *end = &lbl_1_bss_1E8;

    while ((M779_LINKNODE *)jet != end) {
        if (jet->alive) {
            jet->alive = 0;
            M779_SETSTATE(jet, lbl_1_data_90);
        }
        {
            M779_LINKNODE *next = jet->node.prev;
            jet = (M779_JET *)next;
        }
    }
}

void fn_1_34A8(HU3D_MODEL *model, Mtx *mtx)
{
    M779_JET *jet;
    Hu3DModelObjDrawInit();
    jet = model->hookData;
    fn_1_34F0(jet, mtx);
}

void fn_1_34F0(M779_JET *jet, Mtx *mtx)
{
    fn_1_3520(jet, mtx);
}

/* Draws the ring on the water under the jet, as a fan around its centre. */
void fn_1_3520(M779_JET *jet, Mtx *mtx)
{
    if (!(jet->tpLvl < 0.0f)) {
        s32 alpha;
        s32 i;
        GXLoadPosMtxImm(*mtx, GX_PNMTX0);
        GXSetNumTevStages(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        GXSetNumChans(1);
        GXSetNumTexGens(0);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
        GXSetCullMode(GX_CULL_NONE);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
        GXSetZMode(GX_TRUE, GX_GEQUAL, GX_FALSE);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        alpha = 128.0f * jet->tpLvl;
        GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 34);
        {
            float x;
            float z;
            z = jet->pos.z;
            x = jet->pos.x;
            GXPosition3f32(x, -2.0f, z);
            GXColor4u8(0, 0, 0, alpha);
        }
        for (i = 0; i < 33; i++) {
            float x;
            float z;
            z = jet->pos.z + lbl_1_bss_4C[i].z;
            x = jet->pos.x + lbl_1_bss_4C[i].x;
            GXPosition3f32(x, -2.0f, z);
            GXColor4u8(0, 0, 0, 0);
        }
    }
}

M779_JETS *fn_1_37BC(M779_JETS *jets, s16 del)
{
    if (jets) {
        lbl_1_bss_34 = NULL;
        if (del > 0) {
            fn_1_13A6C(jets);
        }
    }
    return jets;
}

void fn_1_3818(M779_LINKNODE *head, void (*func)(void *))
{
    M779_LINKNODE *end = head;
    M779_LINKNODE *first = head->prev;
    M779_LINKNODE *f = first;
    fn_1_3878(f, end, func);
}

void fn_1_3878(M779_LINKNODE *it, M779_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M779_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

void fn_1_38D8(void)
{
    M779_LINKNODE *head = &lbl_1_bss_1E8;
    fn_1_1EDB8(head);
    {
        M779_LINKNODE *h = head;
        fn_1_1379C(h, (void (*)(void *, s32))fn_1_3930, &lbl_1_bss_1DC);
    }
}

M779_LINKNODE *fn_1_3930(M779_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EDC4(node, 0);
        if (del > 0) {
            fn_1_13A6C(node);
        }
    }
    return node;
}

/* ---- the four hooks (fourth file): cranes at the pool's corners that swing out over the
   water and drop an item pair from their left and right hooks, with a ring on the water ---- */

HuVecF lbl_1_bss_1FC[33];
u8 lbl_1_bss_388[4]; /* per hook: told to drop a pair */
u8 lbl_1_bss_38C[4]; /* per hook: back in place */
M779_DTORLINK lbl_1_bss_390;
M779_LINKNODE lbl_1_bss_39C;
M779_PTMF lbl_1_data_B0 = { 0, -1, fn_1_5674 };
char lbl_1_data_BC[] = "itemhook_L";
char lbl_1_data_C7[] = "itemhook_R";
M779_PTMF lbl_1_data_D4 = { 0, -1, fn_1_5C58 };
M779_PTMF lbl_1_data_E0 = { 0, -1, fn_1_65F8 };
M779_PTMF lbl_1_data_EC = { 0, -1, fn_1_5E48 };
M779_PTMF lbl_1_data_F8 = { 0, -1, fn_1_6308 };
M779_PTMF lbl_1_data_104 = { 0, -1, fn_1_5C58 };
M779_PTMF lbl_1_data_110 = { 0, -1, fn_1_5D14 };
M779_PTMF lbl_1_data_11C = { 0, -1, fn_1_65F8 };
M779_PTMF lbl_1_data_128 = { 0, -1, fn_1_60C4 };
M779_PTMF lbl_1_data_134 = { 0, -1, fn_1_65F8 };
void *lbl_1_data_140[5] = { NULL, NULL, fn_1_3CA8, fn_1_4B24, fn_1_43B4 };
const HuVecF lbl_1_rodata_198[4] = { { -490.0f, 1085.0f, 630.0f }, { 490.0f, 1085.0f, 630.0f }, { -490.0f, 1085.0f, -630.0f },
    { 490.0f, 1085.0f, -630.0f } };

static inline void M779_ListenerInit3(M779_LISTENER *l)
{
    fn_1_1EDB8(&l->node);
    l->vtbl = lbl_1_data_2C;
    l->eventId = 0;
}

M779_HOOKS *fn_1_3988(M779_HOOKS *hooks)
{
    M779_LISTENER *base = &hooks->listener;
    M779_MODEL *p;
    s32 i;
    s32 j;

    M779_ListenerInit3(base);
    fn_1_1EE7C(&base->node, &lbl_1_bss_4DC);
    p = &hooks->model;
    if (p) {
        p = (M779_MODEL *)((u8 *)p - 0x10);
    }
    lbl_1_bss_38 = (M779_HOOKS *)p;
    hooks->listener.vtbl = lbl_1_data_140;
    fn_1_20704(&hooks->model, 0x9D0003);
    fn_1_20BB0(&hooks->model, 1);
    for (i = 0; i < 33; i++) {
        float ang = 360.0f * ((i & 31) * 0.03125f) - 180.0f;
        float rad;
        ang += 90.0f;
        if (ang > 180.0f) {
            ang -= 360.0f;
        }
        rad = 3.141592653589793 * ang / 180.0;
        lbl_1_bss_1FC[i].x = 50.0 * cos(rad);
        lbl_1_bss_1FC[i].y = 0.0f;
        lbl_1_bss_1FC[i].z = 50.0 * sin(rad);
    }
    for (j = 0; j < 4; j++) {
        M779_HOOK *hook = fn_1_1396C(sizeof(M779_HOOK));
        if (hook) {
            hook = fn_1_4B4C(hook, &hooks->model, &lbl_1_rodata_198[j], j);
        }
    }
    hooks->state = 0;
    hooks->timer = 0;
    hooks->wait = fn_1_11CC(2.0f) + fn_1_23358() * fn_1_11CC(5.0f);
    lbl_1_bss_38C[3] = lbl_1_bss_38C[2] = lbl_1_bss_38C[1] = lbl_1_bss_38C[0] = lbl_1_bss_388[3] = lbl_1_bss_388[2] = lbl_1_bss_388[1]
        = lbl_1_bss_388[0] = 0;
    return hooks;
}

M779_HOOKS *fn_1_3CA8(M779_HOOKS *hooks, s16 del)
{
    if (hooks) {
        hooks->listener.vtbl = lbl_1_data_140;
        fn_1_51BC();
        if (&hooks->model && &hooks->model) {
            fn_1_20B68(&hooks->model, -1);
        }
        if (&hooks->model) {
            lbl_1_bss_38 = NULL;
        }
        if (hooks) {
            hooks->listener.vtbl = lbl_1_data_2C;
            if (hooks) {
                fn_1_1EDC4(&hooks->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_13A6C(hooks);
        }
    }
    return hooks;
}

/* A random point in the pool: up to 440 from the centre. */
void fn_1_3D6C(HuVecF *out)
{
    HuVecF v;
    Mtx m;

    v.y = v.x = 0.0f;
    v.z = 440.0 * fn_1_23358();
    PSMTXRotRad(m, 'Y', 0.017453292f * ((float)(fn_1_232D4() * 360) - 180.0f));
    PSMTXMultVec(m, &v, out);
}

static inline void M779_RandomPoint(HuVecF *out)
{
    HuVecF v;
    Mtx m;

    v.y = v.x = 0.0f;
    v.z = 440.0 * fn_1_23358();
    PSMTXRotRad(m, 'Y', 0.017453292f * ((float)(fn_1_232D4() * 360) - 180.0f));
    PSMTXMultVec(m, &v, out);
}

/* Moves a and b apart to at least 400 (in x and z) about their midpoint. */
static inline void M779_SpreadPair(HuVecF *a, HuVecF *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;
    double dist = sqrt((double)dx * dx + (double)dz * dz);
    if (dist < 400.0) {
        double nx = 400.0 * dx / dist;
        double nz = 400.0 * dz / dist;
        double mx = 0.5 * (a->x + b->x);
        double mz = 0.5 * (a->z + b->z);
        nx *= 0.5;
        nz *= 0.5;
        b->x = mx - nx;
        b->z = mz - nz;
        a->x = mx + nx;
        a->z = mz + nz;
    }
}

/* Drops a pair of items: a on the left half (x < 0) from the right hook, b on the right. */
void fn_1_3E24(void)
{
    HuVecF b;
    HuVecF a;

    M779_RandomPoint(&a);
    M779_RandomPoint(&b);
    a.x = -fabs(a.x);
    b.x = fabs(b.x);
    if (a.x > -1.0f) {
        a.x = -1.0f;
    }
    if (b.x < 1.0f) {
        b.x = 1.0f;
    }
    M779_SpreadPair(&a, &b);
    fn_1_2D0(M779_Dropper(), &a, 0);
    fn_1_2D0(M779_Dropper(), &b, 1);
}

/* The hook cycle while the game runs: wait, tell every hook to drop, wait for all to finish,
   wait for all to return, drop a pair from the sky, then rest two seconds. */
void fn_1_43B4(M779_HOOKS *hooks)
{
    s32 ch = fn_1_1F9F0();
    if (ch == 2) {
        switch (hooks->state) {
            case 0:
                hooks->timer++;
                if (hooks->timer > hooks->wait) {
                    lbl_1_bss_388[3] = lbl_1_bss_388[2] = lbl_1_bss_388[1] = lbl_1_bss_388[0] = 1;
                    hooks->state = 1;
                }
                break;
            case 1:
                if (!lbl_1_bss_388[0] && !lbl_1_bss_388[1] && !lbl_1_bss_388[2] && !lbl_1_bss_388[3]) {
                    hooks->state = 2;
                }
                break;
            case 2:
                if (lbl_1_bss_38C[0] && lbl_1_bss_38C[1] && lbl_1_bss_38C[2] && lbl_1_bss_38C[3]) {
                    HuVecF b;
                    HuVecF a;
                    hooks->timer = 0;
                    hooks->state = 3;
                    M779_RandomPoint(&a);
                    M779_RandomPoint(&b);
                    a.x = -fabs(a.x);
                    b.x = fabs(b.x);
                    if (a.x > -1.0f) {
                        a.x = -1.0f;
                    }
                    if (b.x < 1.0f) {
                        b.x = 1.0f;
                    }
                    M779_SpreadPair(&a, &b);
                    fn_1_2D0(M779_Dropper(), &a, 0);
                    fn_1_2D0(M779_Dropper(), &b, 1);
                }
                break;
            case 3:
                hooks->timer++;
                if (hooks->timer > fn_1_11CC(2.0f)) {
                    hooks->state = 0;
                    hooks->timer = 0;
                    hooks->wait = fn_1_11CC(5.0f) + fn_1_23358() * fn_1_11CC(5.0f);
                    lbl_1_bss_38C[3] = lbl_1_bss_38C[2] = lbl_1_bss_38C[1] = lbl_1_bss_38C[0] = 0;
                }
                break;
        }
    }
    fn_1_5350();
}

void fn_1_4B24(M779_LISTENER *obj, s32 ch)
{
    obj->eventId &= ~(u32)(1 << ch);
    switch (ch) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            break;
    }
}

const u32 lbl_1_rodata_240[4] = { 0x9D000B, 0x9D000C, 0x9D0009, 0x9D000A };

static inline void M779_HookMotSet(M779_HOOK *hook, s32 no, u8 once)
{
    if (hook->motNo != no) {
        s32 mdlId = hook->base.id;
        s32 m = mdlId;
        s16 *mot = fn_1_6C54(&hook->mots, no);
        s16 motId = *mot;
        u32 attr;
        Hu3DModelAttrReset(m, HU3D_MOTATTR_PAUSE);
        if (!once) {
            attr = HU3D_MOTATTR_LOOP;
        } else {
            attr = 0;
        }
        Hu3DMotionShiftSet(m, motId, 0.0f, 8.0f, attr);
        hook->motNo = no;
    }
}

M779_HOOK *fn_1_4B4C(M779_HOOK *hook, M779_MODEL *item, const HuVecF *pos, s32 index)
{
    M779_LINKNODE *node = &hook->node;
    M779_VECTOR *vec;
    float ang;

    fn_1_1EDB8(node);
    vec = &hook->mots;
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
    fn_1_20704(&hook->base, 0x9D000D);
    fn_1_20A04(&hook->itemL, item);
    fn_1_20A04(&hook->itemR, item);
    fn_1_20704(&hook->arm, lbl_1_rodata_240[index]);
    hook->index = index;
    hook->pos = *pos;
    hook->bob = index * 90;
    hook->frame = 0;
    hook->showItems = 1;
    hook->itemTp = 1.0f;
    fn_1_1EE7C(&hook->node, &lbl_1_bss_39C);
    hook->motNo = -1;
    fn_1_20F44(&hook->base, 4);
    fn_1_20BE8(&hook->base, 1);
    fn_1_20BE8(&hook->base, 0x40000);
    fn_1_20F44(&hook->itemL, 4);
    fn_1_20BE8(&hook->itemL, 1);
    fn_1_20F44(&hook->itemR, 4);
    fn_1_20BE8(&hook->itemR, 1);
    fn_1_20F44(&hook->arm, 1);
    fn_1_20BB0(&hook->arm, 0x40000001);
    fn_1_20BB0(&hook->arm, 0x40000040);
    {
        s32 l = hook->itemL.id;
        s32 b = hook->base.id;
        Hu3DModelHookSet(b, (char *)lbl_1_data_BC, l);
    }
    {
        s32 r = hook->itemR.id;
        s32 b = hook->base.id;
        Hu3DModelHookSet(b, (char *)lbl_1_data_C7, r);
    }
    hook->mots.size = 0;
    fn_1_707C(&hook->mots, 3);
    fn_1_5124(hook, 0x9D000E);
    fn_1_5124(hook, 0x9D000F);
    fn_1_5124(hook, 0x9D0010);
    hook->ringMdl = Hu3DHookFuncCreate(fn_1_6818);
    Hu3DModelLayerSet(hook->ringMdl, 2);
    Hu3DData[hook->ringMdl].hookData = hook;
    ang = 180.0 * (atan2(hook->pos.x, -hook->pos.z) / 3.141592653589793);
    hook->rot.x = 0.0f;
    hook->rot.y = -ang;
    hook->rot.z = 0.0f;
    hook->baseAng = -ang;
    hook->ofs.x = 0.0f;
    hook->ofs.y = 0.0f;
    hook->ofs.z = 0.0f;
    fn_1_55B8(hook, 0, 0);
    M779_SETSTATE(hook, lbl_1_data_B0);
    return hook;
}

M779_VECTOR *fn_1_4EB0(M779_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M779_VecData(vec)) {
            M779_VecFree(vec);
        }
        if (del > 0) {
            fn_1_13A6C(vec);
        }
    }
    return vec;
}

M779_VECTOR *fn_1_4F44(M779_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M779_VecData(vec)) {
            M779_VecFree(vec);
        }
        if (del > 0) {
            fn_1_13A6C(vec);
        }
    }
    return vec;
}

static inline void M779_HookFree(M779_HOOK *hook)
{
    Hu3DModelKill(hook->ringMdl);
    if (&hook->arm && &hook->arm) {
        fn_1_20B68(&hook->arm, -1);
    }
    if (&hook->itemR && &hook->itemR) {
        fn_1_20B68(&hook->itemR, -1);
    }
    if (&hook->itemL && &hook->itemL) {
        fn_1_20B68(&hook->itemL, -1);
    }
    if (&hook->base && &hook->base) {
        fn_1_20B68(&hook->base, -1);
    }
    if (&hook->mots && &hook->mots && &hook->mots && M779_VecData(&hook->mots)) {
        M779_VecFree(&hook->mots);
    }
    if (hook) {
        fn_1_1EDC4(&hook->node, 0);
    }
}

M779_HOOK *fn_1_4FD0(M779_HOOK *hook, s16 del)
{
    if (hook) {
        M779_HookFree(hook);
        if (del > 0) {
            fn_1_13A6C(hook);
        }
    }
    return hook;
}

/* Loads a joint motion for the hook's base model and keeps its id. */
s16 fn_1_5124(M779_HOOK *hook, u32 dataNum)
{
    s32 mdlId = hook->base.id;
    s16 motId = Hu3DJointMotion(mdlId, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_6CCC(&hook->mots, (s16 *)hook->mots.data + hook->mots.size, 1, &motId);
    return motId;
}

static inline u8 M779_HooksEmpty(void)
{
    u8 empty = 0;
    if (lbl_1_bss_39C.prev == &lbl_1_bss_39C && lbl_1_bss_39C.prev == lbl_1_bss_39C.next) {
        empty = 1;
    }
    return empty;
}

/* Deletes every hook. */
void fn_1_51BC(void)
{
    while (!M779_HooksEmpty()) {
        M779_LINKNODE *node = lbl_1_bss_39C.next;
        M779_LINKNODE *n = node;
        M779_HOOK *hook = (M779_HOOK *)n;
        if (hook) {
            M779_HookFree(hook);
            fn_1_13A6C(hook);
        }
    }
}

void fn_1_5350(void)
{
    fn_1_71FC(&lbl_1_bss_39C, (void (*)(void *))fn_1_5380);
}

void fn_1_5380(M779_HOOK *hook)
{
    M779_CALLPTMF1(hook->state, hook);
    fn_1_53CC(hook);
    hook->frame++;
}

/* Bobs the base, places the models and fades the items back in. */
void fn_1_53CC(M779_HOOK *hook)
{
    HuVecF armPos;
    float rad;

    hook->drawPos.x = hook->pos.x;
    hook->drawPos.y = hook->pos.y;
    hook->drawPos.z = hook->pos.z;
    hook->bob += 90.0f / fn_1_11CC(1.0f);
    if (hook->bob > 180.0f) {
        hook->bob -= 360.0f;
    }
    rad = 3.141592653589793 * hook->bob / 180.0;
    hook->drawPos.y += 50.0 * sin(rad);
    hook->drawPos.x += hook->ofs.x;
    hook->drawPos.z += hook->ofs.z;
    fn_1_20D60(&hook->base, &hook->rot);
    fn_1_20CD0(&hook->base, &hook->drawPos);
    armPos = hook->ofs;
    armPos.y = hook->drawPos.y - 85.0f;
    fn_1_20CD0(&hook->arm, &armPos);
    if (hook->showItems) {
        hook->itemTp += 1.0 / fn_1_11B8(0.2);
        if (hook->itemTp > 1.0f) {
            hook->itemTp = 1.0f;
        }
        fn_1_20F0C(&hook->itemL, hook->itemTp);
        fn_1_20F0C(&hook->itemR, hook->itemTp);
    }
}

void fn_1_55B8(M779_HOOK *hook, s32 no, u8 once)
{
    M779_HookMotSet(hook, no, once);
}

/* Lowering into place at the start. */
void fn_1_5674(M779_HOOK *hook)
{
    s32 ch;

    hook->pos.y -= 1000.0 / fn_1_11B8(4.0);
    if (hook->pos.y < 85.0) {
        hook->pos.y = 85.0f;
    }
    ch = fn_1_1F9F0();
    if (ch == 2) {
        hook->mode = 1;
        hook->timer = fn_1_11CC(0.25f) + fn_1_23358() * fn_1_11CC(1.0f);
        M779_SETSTATE(hook, lbl_1_data_D4);
    }
    M779_HookMotSet(hook, 0, 0);
}

/* Picks what to do next: at the end, go home; when told, swing out and drop; otherwise
   wait, turn towards an item or the nearest swimmer, or turn at random. */
void fn_1_580C(M779_HOOK *hook)
{
    s32 ch = fn_1_1F9F0();

    if (ch == 3) {
        fn_1_20BE8(&hook->itemL, 1);
        fn_1_20BE8(&hook->itemR, 1);
        hook->itemTp = 1.0f;
        M779_SETSTATE(hook, lbl_1_data_E0);
        return;
    }
    if (lbl_1_bss_388[hook->index]) {
        hook->timer = 0;
        lbl_1_bss_388[hook->index] = 0;
        M779_SETSTATE(hook, lbl_1_data_EC);
        return;
    }
    switch (hook->mode) {
        case 0:
            hook->mode = (fn_1_232D4() & 1) + 1;
            break;
        case 1:
            hook->mode = (fn_1_232D4() & 1) * 2;
            break;
        case 2:
            hook->mode = fn_1_232D4() & 1;
            break;
    }
    switch (hook->mode) {
        case 0:
            hook->timer = 0;
            hook->dropStep = 0;
            M779_SETSTATE(hook, lbl_1_data_F8);
            break;
        case 1:
            hook->timer = fn_1_11CC(0.5f) + fn_1_23358() * fn_1_11CC(0.75f);
            M779_SETSTATE(hook, lbl_1_data_104);
            break;
        case 2: {
            HuVecF target;
            if (fn_1_BB14(&target, &hook->pos)) {
                float dx = target.x - hook->pos.x;
                float dz = target.z - hook->pos.z;
                hook->targetAng = 180.0 * (atan2(dx, dz) / 3.141592653589793);
            } else if ((fn_1_232D4() & 3) == 0) {
                float dx;
                float dz;
                fn_1_BA60(&target);
                dx = target.x - hook->pos.x;
                dz = target.z - hook->pos.z;
                hook->targetAng = 180.0 * (atan2(dx, dz) / 3.141592653589793);
            } else {
                hook->targetAng = hook->baseAng + (70.0f * fn_1_23358() - 35.0f);
            }
            hook->timer = fn_1_11CC(0.25f) + fn_1_23358() * fn_1_11CC(1.0f);
            hook->turnSpeed = 0.016666666666666666 * (50.0 + 400.0 * fn_1_23358());
            M779_SETSTATE(hook, lbl_1_data_110);
            break;
        }
    }
}

/* Waiting. */
void fn_1_5C58(M779_HOOK *hook)
{
    if (--hook->timer < 0) {
        fn_1_580C(hook);
    }
    M779_HookMotSet(hook, 0, 0);
}

/* Turning towards targetAng. */
void fn_1_5D14(M779_HOOK *hook)
{
    float d;
    hook->rot.y += fn_1_1408(hook->targetAng, hook->rot.y, hook->turnSpeed);
    d = fn_1_1350(hook->targetAng, hook->rot.y);
    if (fabs(d) < 1.0 || --hook->timer < 0) {
        fn_1_580C(hook);
    }
    M779_HookMotSet(hook, 0, 0);
}

const HuVecF lbl_1_rodata_2A8[4] = { { -1.0f, 0.0f, 1.0f }, { 1.0f, 0.0f, 1.0f }, { -1.0f, 0.0f, -1.0f }, { 1.0f, 0.0f, -1.0f } };

/* Swinging out over the water, faster and faster, until 1000 out. */
void fn_1_5E48(M779_HOOK *hook)
{
    s32 ch = fn_1_1F9F0();

    if (ch == 3) {
        fn_1_20BE8(&hook->itemL, 1);
        fn_1_20BE8(&hook->itemR, 1);
        hook->itemTp = 1.0f;
        M779_SETSTATE(hook, lbl_1_data_11C);
    } else {
        if (fabs(hook->ofs.x) < 1000.0f) {
            float step;
            hook->timer++;
            step = 100.0f * hook->timer / fn_1_11B8(1.0);
            hook->ofs.x += step * lbl_1_rodata_2A8[hook->index].x;
            hook->ofs.z += step * lbl_1_rodata_2A8[hook->index].z;
        } else {
            lbl_1_bss_38C[hook->index] = 1;
            M779_SETSTATE(hook, lbl_1_data_128);
        }
        M779_HookMotSet(hook, 0, 0);
    }
}

/* Out over the water, waiting until every hook is out; then coming back in. */
void fn_1_60C4(M779_HOOK *hook)
{
    s32 ch = fn_1_1F9F0();

    if (ch == 3) {
        fn_1_20BE8(&hook->itemL, 1);
        fn_1_20BE8(&hook->itemR, 1);
        hook->itemTp = 1.0f;
        M779_SETSTATE(hook, lbl_1_data_134);
    } else if (!lbl_1_bss_38C[hook->index]) {
        hook->ofs.x -= hook->ofs.x / fn_1_11CC(0.25f);
        hook->ofs.z -= hook->ofs.z / fn_1_11CC(0.25f);
        if (fabs(hook->ofs.x) < 1.0f && fabs(hook->ofs.z) < 1.0f) {
            hook->ofs.z = hook->ofs.x = 0.0f;
            fn_1_580C(hook);
        }
        M779_HookMotSet(hook, 0, 0);
    }
}

/* Dropping: the right item at 1/3 s, the left at 17/30 s, as jets towards rot.y. */
void fn_1_6308(M779_HOOK *hook)
{
    HuVecF posL;
    HuVecF posR;

    fn_1_22088(&hook->base);
    fn_1_21A14(&hook->base, lbl_1_data_BC, &posL);
    fn_1_21A14(&hook->base, lbl_1_data_C7, &posR);
    switch (hook->dropStep) {
        case 0:
            hook->hookL0 = posL;
            hook->hookR0 = posR;
            hook->flag8D = hook->flag8C = 0;
            hook->dropStep++;
            break;
        case 1:
            if (hook->timer > fn_1_11B8(0.3333333333333333)) {
                fn_1_20BB0(&hook->itemR, 1);
                fn_1_2658(M779_Jets(), &posR, hook->rot.y);
                fn_1_10B54(1, 0x788, &posR);
                hook->dropStep++;
            }
            break;
        case 2:
            if (hook->timer > fn_1_11B8(0.5666666666666667)) {
                fn_1_20BB0(&hook->itemL, 1);
                fn_1_2658(M779_Jets(), &posL, hook->rot.y);
                fn_1_10B54(1, 0x788, &posL);
                hook->dropStep++;
            }
            break;
        case 3: {
            s32 mdlId = hook->base.id;
            if (Hu3DMotionEndCheck(mdlId)) {
                fn_1_20BE8(&hook->itemL, 1);
                fn_1_20BE8(&hook->itemR, 1);
                hook->itemTp = 1.0f;
                hook->itemTp = 0.0f;
                fn_1_580C(hook);
            }
            break;
        }
    }
    hook->hookL = posL;
    hook->hookR = posR;
    hook->timer++;
    M779_HookMotSet(hook, 1, 1);
}

/* Coming home at the end. */
void fn_1_65F8(M779_HOOK *hook)
{
    hook->ofs.x -= hook->ofs.x / fn_1_11CC(0.25f);
    hook->ofs.z -= hook->ofs.z / fn_1_11CC(0.25f);
    if (fabs(hook->ofs.x) < 1.0f && fabs(hook->ofs.z) < 1.0f) {
        hook->ofs.z = hook->ofs.x = 0.0f;
        M779_HookMotSet(hook, 2, 0);
    } else {
        M779_HookMotSet(hook, 0, 0);
    }
}

void fn_1_6818(HU3D_MODEL *model, Mtx *mtx)
{
    M779_HOOK *hook;
    Hu3DModelObjDrawInit();
    hook = model->hookData;
    fn_1_6860(hook, mtx);
}

void fn_1_6860(M779_HOOK *hook, Mtx *mtx)
{
    fn_1_6890(hook, mtx);
}

/* Draws the ring under the hook's base, 15 above it. */
void fn_1_6890(M779_HOOK *hook, Mtx *mtx)
{
    s32 i;
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 34);
    {
        float x;
        float y;
        float z;
        z = hook->drawPos.z;
        y = 15.0f + hook->drawPos.y;
        x = hook->drawPos.x;
        GXPosition3f32(x, y, z);
        GXColor4u8(0, 0, 0, 0xA0);
    }
    for (i = 0; i < 33; i++) {
        float x;
        float y;
        float z;
        z = hook->drawPos.z + lbl_1_bss_1FC[i].z;
        y = 15.0f + hook->drawPos.y;
        x = hook->drawPos.x + lbl_1_bss_1FC[i].x;
        GXPosition3f32(x, y, z);
        GXColor4u8(0, 0, 0, 0);
    }
}

M779_HOOKS *fn_1_6B1C(M779_HOOKS *hooks, s16 del)
{
    if (hooks) {
        lbl_1_bss_38 = NULL;
        if (del > 0) {
            fn_1_13A6C(hooks);
        }
    }
    return hooks;
}

M779_VECTOR *fn_1_6B78(M779_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M779_VecData(vec)) {
            M779_VecFree(vec);
        }
        if (del > 0) {
            fn_1_13A6C(vec);
        }
    }
    return vec;
}

M779_LINKNODE *fn_1_6BFC(M779_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EDC4(node, 0);
        if (del > 0) {
            fn_1_13A6C(node);
        }
    }
    return node;
}

s16 *fn_1_6C54(M779_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M779_STDERR, "vector::at index out of range");
        fn_800F6464();
    }
    return (s16 *)M779_VecData(vec) + i;
}

void fn_1_6CCC(M779_VECTOR *vec, s16 *pos, s32 num, s16 *value)
{
    M779_VectorInsert(vec, pos, num, value, sizeof(s16), 0x7FFFFFFF);
}

void fn_1_707C(M779_VECTOR *vec, u32 num)
{
    M779_VectorReserve(vec, num, sizeof(s16), 0x7FFFFFFF);
}

M779_LINKNODE *fn_1_71A4(M779_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EDC4(node, 0);
        if (del > 0) {
            fn_1_13A6C(node);
        }
    }
    return node;
}

void fn_1_71FC(M779_LINKNODE *head, void (*func)(void *))
{
    M779_LINKNODE *end = head;
    M779_LINKNODE *first = head->prev;
    M779_LINKNODE *f = first;
    fn_1_725C(f, end, func);
}

void fn_1_725C(M779_LINKNODE *it, M779_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M779_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

s32 lbl_1_bss_1F0;
s32 lbl_1_bss_1F4;
s32 lbl_1_bss_1F8;

void fn_1_72BC(void)
{
    M779_LINKNODE *head;

    lbl_1_bss_1F0 = fn_1_22C0(2);
    lbl_1_bss_1F4 = 210;
    lbl_1_bss_1F8 = 210;
    head = &lbl_1_bss_39C;
    fn_1_1EDB8(head);
    {
        M779_LINKNODE *h = head;
        fn_1_1379C(h, (void (*)(void *, s32))fn_1_71A4, &lbl_1_bss_390);
    }
}

/* ---- the camera (fifth file): the opening camera motion, then a fixed view eased into
   place, with a shadow scene framing the pool ---- */

void ObjectSetup(void)
{
    M779_GAME *game = fn_1_1396C(0x3A0);
    M779_GAME *made;
    if (game) {
        game = fn_1_1D40(game);
    }
    made = game;
    fn_1_1FC3C(&made->core, 1, 0x2000);
}

s32 lbl_1_bss_3A8;
s32 lbl_1_bss_3AC;
s32 lbl_1_bss_3B0;

void fn_1_73A8(void)
{
    lbl_1_bss_3A8 = fn_1_22C0(2);
    lbl_1_bss_3AC = fn_1_11B8(3.5);
    lbl_1_bss_3B0 = fn_1_11B8(3.5);
}

M779_FITTARGET lbl_1_bss_3B8[8];
M779_PTMF lbl_1_data_1C8 = { 0, -1, fn_1_7964 };
M779_PTMF lbl_1_data_1D4 = { 0, -1, fn_1_7964 };
M779_PTMF lbl_1_data_1E0 = { 0, -1, fn_1_796C };
M779_PTMF lbl_1_data_1EC = { 0, -1, fn_1_7628 };
M779_PTMF lbl_1_data_1F8 = { 0, -1, fn_1_7968 };
void *lbl_1_data_204[5] = { NULL, NULL, fn_1_755C, fn_1_7AA8, fn_1_7BE0 };
const M779_CAMQUAT lbl_1_rodata_310 = { { 0.0f, 2998.0291f, 2868.291f }, { -0.4094f, 0.0f, -0.0f, 0.9124f } };
const HuVecF lbl_1_rodata_32C = { 0.0f, -1.0f, -0.0f };

static inline void M779_ListenerInit4(M779_LISTENER *l)
{
    fn_1_1EDB8(&l->node);
    l->vtbl = lbl_1_data_2C;
    l->eventId = 0;
}

M779_CAMOBJ *fn_1_7428(M779_CAMOBJ *cam)
{
    M779_LISTENER *base = &cam->listener;
    M779_CAMERA *p;
    M779_SHADOW *shadow;

    M779_ListenerInit4(base);
    fn_1_1EE7C(&base->node, &lbl_1_bss_4DC);
    p = &cam->cam;
    if (p) {
        p = (M779_CAMERA *)((u8 *)p - 0x10);
    }
    lbl_1_bss_3C = (M779_CAMOBJ *)p;
    cam->listener.vtbl = lbl_1_data_204;
    cam->unk34 = 0;
    cam->state = lbl_1_data_1C8;
    cam->unk44 = 0;
    cam->motion = -1;
    fn_1_16FDC(&cam->debug);
    Hu3DCameraCreate(1);
    Hu3DBGColorSet(0, 0, 0);
    fn_1_16354(&cam->debug.cam, (M779_CAMQUAT *)&lbl_1_rodata_310);
    shadow = fn_1_1396C(0x1C4);
    if (shadow) {
        shadow = fn_1_24224(shadow, 1, (HuVecF *)&lbl_1_rodata_32C, 5.0f);
    }
    cam->shadow = shadow;
    return cam;
}

M779_CAMOBJ *fn_1_755C(M779_CAMOBJ *cam, s16 del)
{
    if (cam) {
        cam->listener.vtbl = lbl_1_data_204;
        if (cam->shadow) {
            ((M779_SHADOW * (*)(M779_SHADOW *, s16)) cam->shadow->listener.vtbl[2])(cam->shadow, 1);
        }
        if (&cam->cam) {
            lbl_1_bss_3C = NULL;
        }
        if (cam) {
            cam->listener.vtbl = lbl_1_data_2C;
            if (cam) {
                fn_1_1EDC4(&cam->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_13A6C(cam);
        }
    }
    return cam;
}

/* Waits for the opening camera motion to end. */
void fn_1_7628(M779_CAMOBJ *cam)
{
    if (Hu3DMotionEndCheck(cam->motion)) {
        fn_1_7DCC(cam);
        fn_1_1460C(&cam->cam, 1);
        cam->cam.up.x = 0.0f;
        cam->cam.up.y = 1.0f;
        cam->cam.up.z = 0.0f;
        cam->state = lbl_1_data_1D4;
        cam->listener.eventId &= ~1;
    }
}

const HuVecF lbl_1_rodata_344[8] = { { 700.0f, 0.0f, 0.0f }, { -700.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -700.0f }, { 0.0f, 0.0f, 700.0f },
    { 700.0f, 2500.0f, 0.0f }, { -700.0f, 2500.0f, 0.0f }, { 0.0f, 2500.0f, -700.0f }, { 0.0f, 2500.0f, 700.0f } };

typedef struct M779_PTS8_s {
    HuVecF p[8];
} M779_PTS8;

/* Frames the shadow on the pool and the air above it. */
void fn_1_76E8(M779_CAMOBJ *cam)
{
    M779_VECTOR targets;
    M779_FITVIEW view;
    M779_PTS8 pts;
    s32 i;

    fn_1_155F4(&view);
    fn_1_15700(&view, 1);
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    pts = *(M779_PTS8 *)lbl_1_rodata_344;
    for (i = 0; i < 8; i++) {
        M779_FITTARGET *t = &lbl_1_bss_3B8[i];
        t->pos.x = pts.p[i].x;
        t->pos.y = pts.p[i].y;
        t->pos.z = pts.p[i].z;
        t->radius = 300.0f;
        fn_1_7EE4(&targets, (u32 *)targets.data + targets.size, 1, (u32 *)&t);
    }
    fn_1_246E8(cam->shadow, &targets, 1);
    if (targets.data) {
        fn_1_13A6C(targets.data);
    }
}

M779_VECTOR *fn_1_7844(M779_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M779_VecData(vec)) {
            M779_VecFree(vec);
        }
        if (del > 0) {
            fn_1_13A6C(vec);
        }
    }
    return vec;
}

M779_VECTOR *fn_1_78D8(M779_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M779_VecData(vec)) {
            M779_VecFree(vec);
        }
        if (del > 0) {
            fn_1_13A6C(vec);
        }
    }
    return vec;
}

void fn_1_7964(M779_CAMOBJ *cam) { }

void fn_1_7968(M779_CAMOBJ *cam) { }

const HuVecF lbl_1_rodata_3A8 = { 0.0f, 900.0f, 1200.0f };
const HuVecF lbl_1_rodata_3B4 = { 0.0f, 0.0f, 0.0f };

/* Eases the camera 10% of the way towards the fixed view each frame. */
void fn_1_796C(M779_CAMOBJ *cam)
{
    M779_CAMQUAT to;
    M779_CAMQUAT from;
    M779_CAMERA view;

    view.pos = lbl_1_rodata_3A8;
    view.target = lbl_1_rodata_3B4;
    view.up.x = 0.0f;
    view.up.y = 1.0f;
    view.up.z = 0.0f;
    fn_1_163F4(&cam->cam, &from);
    fn_1_163F4(&view, &to);
    fn_1_16458(&cam->cam, &from, &to, 0.1f);
    fn_1_145CC(&cam->cam, 1);
}

void fn_1_7A64(M779_CAMOBJ *cam)
{
    M779_SETSTATE(cam, lbl_1_data_1E0);
}

void fn_1_7AA8(M779_CAMOBJ *cam, s32 ch)
{
    switch (ch) {
        case 0:
            fn_1_7D58(cam);
            cam->state = lbl_1_data_1EC;
            break;
        case 1:
            cam->listener.eventId &= ~(u32)(1 << ch);
            break;
        case 2:
            cam->state = lbl_1_data_1F8;
            cam->listener.eventId &= ~(u32)(1 << ch);
            break;
        case 3:
            cam->listener.eventId &= ~(u32)(1 << ch);
            break;
        case 4:
            cam->listener.eventId &= ~(u32)(1 << ch);
            break;
    }
}

static inline void M779_CamShadowFit(M779_CAMOBJ *cam)
{
    M779_VECTOR targets;
    M779_FITVIEW view;
    M779_PTS8 pts;
    s32 i;

    fn_1_155F4(&view);
    fn_1_15700(&view, 1);
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    pts = *(M779_PTS8 *)lbl_1_rodata_344;
    for (i = 0; i < 8; i++) {
        M779_FITTARGET *t = &lbl_1_bss_3B8[i];
        HuVecF *p = &pts.p[i];
        t->pos.x = p->x;
        t->pos.y = p->y;
        t->pos.z = p->z;
        t->radius = 300.0f;
        fn_1_7EE4(&targets, (u32 *)targets.data + targets.size, 1, (u32 *)&t);
    }
    fn_1_246E8(cam->shadow, &targets, 1);
    if (targets.data) {
        fn_1_13A6C(targets.data);
    }
}

void fn_1_7BE0(M779_CAMOBJ *cam)
{
    M779_CamShadowFit(cam);
    if (fn_1_13824(&cam->state)) {
        M779_CALLPTMF1(cam->state, cam);
    }
    fn_1_17040(&cam->debug, 0, 1);
}

void fn_1_7D58(M779_CAMOBJ *cam)
{
    s16 mot = Hu3DMotionCreate(HuDataSelHeapReadNum(0x9D0002, HU_MEMNUM_OVL, HEAP_MODEL));
    cam->motion = Hu3DModelCameraCreate(mot, 1);
    Hu3DModelLayerSet(cam->motion, 0);
    Hu3DCameraMotionStart(cam->motion, 1);
}

void fn_1_7DCC(M779_CAMOBJ *cam)
{
    Hu3DModelKill(cam->motion);
    cam->motion = -1;
}

M779_CAMOBJ *fn_1_7E04(M779_CAMOBJ *cam, s16 del)
{
    if (cam) {
        lbl_1_bss_3C = NULL;
        if (del > 0) {
            fn_1_13A6C(cam);
        }
    }
    return cam;
}

M779_VECTOR *fn_1_7E60(M779_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M779_VecData(vec)) {
            M779_VecFree(vec);
        }
        if (del > 0) {
            fn_1_13A6C(vec);
        }
    }
    return vec;
}

void fn_1_7EE4(M779_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M779_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}

void fn_1_829C(void)
{
    __construct_array(lbl_1_bss_3B8, fn_1_82D8, NULL, sizeof(M779_FITTARGET), 8);
}

M779_FITTARGET *fn_1_82D8(M779_FITTARGET *t)
{
    return t;
}
/* ---- effects (sixth file): the sprite bank and three particle effects ---- */

M779_SPRITES *lbl_1_bss_1C;
M779_DTORLINK lbl_1_bss_438;
M779_LINKNODE lbl_1_bss_444;
s8 lbl_1_bss_44C;
M779_DTORLINK lbl_1_bss_450;
M779_LINKNODE lbl_1_bss_45C;
s8 lbl_1_bss_464;
M779_DTORLINK lbl_1_bss_468;
M779_LINKNODE lbl_1_bss_474;
s8 lbl_1_bss_47C;

const u32 lbl_1_rodata_3C8[2] = { 0x9D0011, 0x9D0012 };
const GXColor lbl_1_rodata_418[8] = {
    { 0xFF, 0xFF, 0xFF, 0xFF }, { 0xFF, 0xFF, 0xC0, 0xFF }, { 0xFF, 0xFF, 0x80, 0xFF }, { 0xFF, 0xF4, 0xFF, 0xFF },
    { 0xFF, 0xE0, 0xC0, 0xFF }, { 0xFF, 0xE0, 0x7E, 0xFF }, { 0xE0, 0xFF, 0xFF, 0xFF }, { 0xE0, 0xFF, 0xC0, 0xFF },
};

/* The particles' start speeds; z is set on first use from the frame rate. */
HuVecF lbl_1_data_250 = { 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_25C = { 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_268 = { 0.0f, 0.0f, 0.0f };
void *lbl_1_data_274[5] = { NULL, NULL, fn_1_83C0, fn_1_84CC, fn_1_84E4 };

static inline M779_SPRITES *M779_GetSprites(void)
{
    return lbl_1_bss_1C;
}

static inline ANIMDATA *M779_SprAnim(s32 no)
{
    M779_SPRITES *spr = M779_GetSprites();
    return spr->anims[no];
}

static inline void M779_NodeInit(M779_LINKNODE *node)
{
    M779_LINKNODE *n = node;
    fn_1_1EDB8(n);
}

static inline void M779_EffectDelete(M779_EFFECT *eff)
{
    Hu3DModelKill(eff->model);
    if (eff) {
        fn_1_1EDC4(&eff->node, 0);
    }
}

M779_SPRITES *fn_1_82DC(M779_SPRITES *spr)
{
    M779_SPRITES *self = spr;
    M779_LISTENER *base = &self->listener;
    ANIMDATA **p;
    s32 i;

    M779_ListenerInit(base);
    fn_1_1EE7C(&base->node, &lbl_1_bss_4DC);
    p = spr->anims;
    if (p) {
        p = (ANIMDATA **)((u8 *)p - 0x10);
    }
    lbl_1_bss_1C = (M779_SPRITES *)p;
    spr->listener.vtbl = lbl_1_data_274;
    for (i = 0; i < 2; i++) {
        spr->anims[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_rodata_3C8[i], HU_MEMNUM_OVL, HEAP_MODEL));
        HuSprAnimLock(spr->anims[i]);
    }
    return spr;
}

M779_SPRITES *fn_1_83C0(M779_SPRITES *spr, s16 del)
{
    s32 i;

    if (spr) {
        spr->listener.vtbl = lbl_1_data_274;
        fn_1_86C0();
        fn_1_8C50();
        fn_1_922C();
        for (i = 0; i < 2; i++) {
            HuSprAnimKill(spr->anims[i]);
        }
        if (spr->anims) {
            lbl_1_bss_1C = NULL;
        }
        if (spr) {
            spr->listener.vtbl = lbl_1_data_2C;
            if (spr) {
                fn_1_1EDC4(&spr->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_13A6C(spr);
        }
    }
    return spr;
}

ANIMDATA *fn_1_8494(s32 no)
{
    M779_SPRITES *spr = M779_GetSprites();
    return spr->anims[no];
}

void fn_1_84CC(M779_SPRITES *spr, s32 ch)
{
    spr->listener.eventId &= ~(u32)(1 << ch);
}

void fn_1_84E4(M779_SPRITES *spr)
{
    fn_1_8790();
    fn_1_8D20();
    fn_1_92FC();
}

/* ---- spray: thirty drops thrown out of a jet ---- */

M779_SPLASH2 *fn_1_850C(M779_SPLASH2 *fx, HuVecF *pos)
{
    HuVecF p;

    M779_NodeInit(&fx->node);
    fn_1_1EE7C(&fx->node, &lbl_1_bss_444);
    fx->model = Hu3DParticleCreate(M779_SprAnim(0), 30);
    p = *pos;
    p.y = 0.0f;
    Hu3DModelPosSetV(fx->model, pos);
    Hu3DModelLayerSet(fx->model, 6);
    Hu3DParticleHookSet(fx->model, fn_1_8844);
    Hu3DParticleTPLvlSet(fx->model, 0.0f);
    Hu3DParticleBlendModeSet(fx->model, 0);
    fx->unkC = 0;
    return fx;
}

M779_LINKNODE *fn_1_8600(M779_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EDC4(node, 0);
        if (del > 0) {
            fn_1_13A6C(node);
        }
    }
    return node;
}

M779_EFFECT *fn_1_8658(M779_EFFECT *eff, s16 del)
{
    if (eff) {
        M779_EffectDelete(eff);
        if (del > 0) {
            fn_1_13A6C(eff);
        }
    }
    return eff;
}

static inline u8 M779_SpraysEmpty(void)
{
    u8 empty = 0;
    if (lbl_1_bss_444.prev == &lbl_1_bss_444 && lbl_1_bss_444.prev == lbl_1_bss_444.next) {
        empty = 1;
    }
    return empty;
}

void fn_1_86C0(void)
{
    while (!M779_SpraysEmpty()) {
        M779_LINKNODE *node = lbl_1_bss_444.next;
        M779_LINKNODE *n = node;
        M779_EFFECT *eff = (M779_EFFECT *)n;
        if (eff) {
            M779_EffectDelete(eff);
            fn_1_13A6C(eff);
        }
    }
}

void fn_1_8790(void)
{
    fn_1_96E0(&lbl_1_bss_444, (void (*)(void *))fn_1_87C0);
}

void fn_1_87C0(M779_EFFECT *eff)
{
    HU3D_PARTICLE *particle = Hu3DData[eff->model].hookData;
    if (particle->dataCnt < 0 && eff) {
        M779_EffectDelete(eff);
        fn_1_13A6C(eff);
    }
}

void fn_1_8844(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *d;
    s32 cnt;

    if (particle->count == 0) {
        for (data = particle->data; data != end; data++) {
            Mtx rotX;
            Mtx rotY;
            HuVecF v;
            if (!lbl_1_bss_44C) {
                lbl_1_data_250.z = 400.0 / fn_1_11B8(1.0);
                lbl_1_bss_44C = 1;
            }
            PSMTXRotRad(rotX, 'X', 0.017453292f * (90.0f * -fn_1_23358()));
            PSMTXRotRad(rotY, 'Y', 0.017453292f * (360.0f * fn_1_23358() - 180.0f));
            PSMTXConcat(rotY, rotX, rotX);
            PSMTXMultVec(rotX, &lbl_1_data_250, &v);
            data->vel.x = v.x;
            data->vel.y = v.y;
            data->vel.z = v.z;
            data->pos.x = data->pos.y = data->pos.z = 0.0f;
            data->color.r = 0xFF;
            data->color.g = 0xFF;
            data->color.b = 0xFF;
            data->color.a = 0x80;
            data->scale = 20.0f + 30.0f * fn_1_23358();
        }
    }
    cnt = 0;
    for (d = particle->data; d != end; d++) {
        s32 alpha;
        PSVECScale(&d->vel, &d->vel, 0.9f);
        PSVECAdd(&d->vel, &d->pos, &d->pos);
        alpha = d->color.a - 5;
        if (alpha <= 0) {
            d->scale = 0.0f;
            particle->dataCnt = -1;
            alpha = 0;
        }
        d->color.a = alpha;
        cnt++;
    }
    particle->emitCnt = cnt;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

/* ---- splash: thirty drops where an item lands in the water ---- */

M779_SPLASH *fn_1_8A9C(M779_SPLASH *fx, HuVecF *pos)
{
    HuVecF p;

    M779_NodeInit(&fx->node);
    fn_1_1EE7C(&fx->node, &lbl_1_bss_45C);
    fx->model = Hu3DParticleCreate(M779_SprAnim(0), 30);
    p = *pos;
    p.y = 0.0f;
    Hu3DModelPosSetV(fx->model, pos);
    Hu3DModelLayerSet(fx->model, 6);
    Hu3DParticleHookSet(fx->model, fn_1_8DD4);
    Hu3DParticleTPLvlSet(fx->model, 0.0f);
    Hu3DParticleBlendModeSet(fx->model, 0);
    fx->unkC = 0;
    return fx;
}

M779_LINKNODE *fn_1_8B90(M779_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EDC4(node, 0);
        if (del > 0) {
            fn_1_13A6C(node);
        }
    }
    return node;
}

M779_EFFECT *fn_1_8BE8(M779_EFFECT *eff, s16 del)
{
    if (eff) {
        M779_EffectDelete(eff);
        if (del > 0) {
            fn_1_13A6C(eff);
        }
    }
    return eff;
}

static inline u8 M779_SplashesEmpty(void)
{
    u8 empty = 0;
    if (lbl_1_bss_45C.prev == &lbl_1_bss_45C && lbl_1_bss_45C.prev == lbl_1_bss_45C.next) {
        empty = 1;
    }
    return empty;
}

void fn_1_8C50(void)
{
    while (!M779_SplashesEmpty()) {
        M779_LINKNODE *node = lbl_1_bss_45C.next;
        M779_LINKNODE *n = node;
        M779_EFFECT *eff = (M779_EFFECT *)n;
        if (eff) {
            M779_EffectDelete(eff);
            fn_1_13A6C(eff);
        }
    }
}

void fn_1_8D20(void)
{
    fn_1_9740(&lbl_1_bss_45C, (void (*)(void *))fn_1_8D50);
}

void fn_1_8D50(M779_EFFECT *eff)
{
    HU3D_PARTICLE *particle = Hu3DData[eff->model].hookData;
    if (particle->dataCnt < 0 && eff) {
        M779_EffectDelete(eff);
        fn_1_13A6C(eff);
    }
}

void fn_1_8DD4(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *d;
    s32 cnt;

    if (particle->count == 0) {
        for (data = particle->data; data != end; data++) {
            Mtx rotX;
            Mtx rotY;
            HuVecF v;
            if (!lbl_1_bss_464) {
                lbl_1_data_25C.z = 400.0 / fn_1_11B8(1.0);
                lbl_1_bss_464 = 1;
            }
            PSMTXRotRad(rotX, 'X', 0.017453292f * (30.0f * -fn_1_23358()));
            PSMTXRotRad(rotY, 'Y', 0.017453292f * (360.0f * fn_1_23358() - 180.0f));
            PSMTXConcat(rotY, rotX, rotX);
            PSMTXMultVec(rotX, &lbl_1_data_25C, &v);
            data->vel.x = v.x;
            data->vel.y = v.y;
            data->vel.z = v.z;
            data->pos.x = v.x * fn_1_11B8(0.5);
            data->pos.y = v.y * fn_1_11B8(0.5);
            data->pos.z = v.z * fn_1_11B8(0.5);
            data->color.r = 0xFF;
            data->color.g = 0xFF;
            data->color.b = 0xFF;
            data->color.a = 0x80;
            data->scale = 50.0f + 100.0f * fn_1_23358();
        }
    }
    cnt = 0;
    for (d = particle->data; d != end; d++) {
        s32 alpha;
        PSVECScale(&d->vel, &d->vel, 0.9f);
        PSVECAdd(&d->vel, &d->pos, &d->pos);
        alpha = d->color.a - 5;
        if (alpha <= 0) {
            d->scale = 0.0f;
            particle->dataCnt = -1;
            alpha = 0;
        }
        d->color.a = alpha;
        cnt++;
    }
    particle->emitCnt = cnt;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

/* ---- sparkles: ten coloured stars spinning out where an item is caught ---- */

M779_CATCHFX *fn_1_9074(M779_CATCHFX *fx, HuVecF *pos)
{
    M779_NodeInit(&fx->node);
    fn_1_1EE7C(&fx->node, &lbl_1_bss_474);
    fx->model = Hu3DParticleCreate(M779_SprAnim(1), 10);
    Hu3DModelPosSetV(fx->model, pos);
    Hu3DModelLayerSet(fx->model, 6);
    Hu3DParticleScaleSet(fx->model, 20.0f + 30.0f * fn_1_23358());
    Hu3DParticleHookSet(fx->model, fn_1_93B0);
    Hu3DParticleTPLvlSet(fx->model, 0.0f);
    Hu3DParticleBlendModeSet(fx->model, 0);
    fx->unkC = 0;
    return fx;
}

M779_LINKNODE *fn_1_916C(M779_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EDC4(node, 0);
        if (del > 0) {
            fn_1_13A6C(node);
        }
    }
    return node;
}

M779_EFFECT *fn_1_91C4(M779_EFFECT *eff, s16 del)
{
    if (eff) {
        M779_EffectDelete(eff);
        if (del > 0) {
            fn_1_13A6C(eff);
        }
    }
    return eff;
}

static inline u8 M779_SparklesEmpty(void)
{
    u8 empty = 0;
    if (lbl_1_bss_474.prev == &lbl_1_bss_474 && lbl_1_bss_474.prev == lbl_1_bss_474.next) {
        empty = 1;
    }
    return empty;
}

void fn_1_922C(void)
{
    while (!M779_SparklesEmpty()) {
        M779_LINKNODE *node = lbl_1_bss_474.next;
        M779_LINKNODE *n = node;
        M779_EFFECT *eff = (M779_EFFECT *)n;
        if (eff) {
            M779_EffectDelete(eff);
            fn_1_13A6C(eff);
        }
    }
}

void fn_1_92FC(void)
{
    fn_1_97A0(&lbl_1_bss_474, (void (*)(void *))fn_1_932C);
}

void fn_1_932C(M779_EFFECT *eff)
{
    HU3D_PARTICLE *particle = Hu3DData[eff->model].hookData;
    if (particle->dataCnt < 0 && eff) {
        M779_EffectDelete(eff);
        fn_1_13A6C(eff);
    }
}

void fn_1_93B0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *d;

    if (particle->count == 0) {
        for (data = particle->data; data != end; data++) {
            Mtx rotX;
            Mtx rotY;
            HuVecF v;
            GXColor *color;
            if (!lbl_1_bss_47C) {
                lbl_1_data_268.z = 300.0 / fn_1_11B8(1.0);
                lbl_1_bss_47C = 1;
            }
            PSMTXRotRad(rotX, 'X', 0.017453292f * (180.0f * fn_1_23358() - 90.0f));
            PSMTXRotRad(rotY, 'Y', 0.017453292f * (360.0f * fn_1_23358() - 180.0f));
            PSMTXConcat(rotY, rotX, rotX);
            PSMTXMultVec(rotX, &lbl_1_data_268, &v);
            data->vel.x = v.x;
            data->vel.y = v.y;
            data->vel.z = v.z;
            data->pos.x = data->pos.y = data->pos.z = 0.0f;
            color = (GXColor *)&lbl_1_rodata_418[fn_1_232D4() & 7];
            data->color.r = color->r;
            data->color.g = color->g;
            data->color.b = color->b;
            data->color.a = color->a;
            data->zRot = 3.141592653589793 * (360.0f * fn_1_23358()) / 180.0;
        }
    }
    for (d = particle->data; d != end; d++) {
        s32 alpha;
        PSVECAdd(&d->vel, &d->pos, &d->pos);
        alpha = d->color.a;
        alpha -= particle->emitCnt;
        if (alpha < 0) {
            alpha = 0;
            d->scale = 0.0f;
            particle->dataCnt = -1;
        }
        d->color.a = alpha;
        d->zRot = 3.141592653589793 * (5.0 + 180.0 * (d->zRot / 3.141592653589793)) / 180.0;
    }
    particle->emitCnt++;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void *fn_1_9684(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_1C = NULL;
        if (del > 0) {
            fn_1_13A6C(obj);
        }
    }
    return obj;
}

void fn_1_96E0(M779_LINKNODE *head, void (*func)(void *))
{
    M779_LINKNODE *end = head;
    M779_LINKNODE *first = head->prev;
    M779_LINKNODE *f = first;
    fn_1_98C0(f, end, func);
}

void fn_1_9740(M779_LINKNODE *head, void (*func)(void *))
{
    M779_LINKNODE *end = head;
    M779_LINKNODE *first = head->prev;
    M779_LINKNODE *f = first;
    fn_1_9860(f, end, func);
}

void fn_1_97A0(M779_LINKNODE *head, void (*func)(void *))
{
    M779_LINKNODE *end = head;
    M779_LINKNODE *first = head->prev;
    M779_LINKNODE *f = first;
    fn_1_9800(f, end, func);
}

void fn_1_9800(M779_LINKNODE *it, M779_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M779_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

void fn_1_9860(M779_LINKNODE *it, M779_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M779_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

void fn_1_98C0(M779_LINKNODE *it, M779_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M779_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

void fn_1_9920(void)
{
    M779_LINKNODE *sprays = &lbl_1_bss_444;
    M779_LINKNODE *splashes;
    M779_LINKNODE *sparkles;

    fn_1_1EDB8(sprays);
    {
        M779_LINKNODE *h = sprays;
        fn_1_1379C(h, (void (*)(void *, s32))fn_1_9A80, &lbl_1_bss_438);
    }
    splashes = &lbl_1_bss_45C;
    fn_1_1EDB8(splashes);
    {
        M779_LINKNODE *h = splashes;
        fn_1_1379C(h, (void (*)(void *, s32))fn_1_9A28, &lbl_1_bss_450);
    }
    sparkles = &lbl_1_bss_474;
    fn_1_1EDB8(sparkles);
    {
        M779_LINKNODE *h = sparkles;
        fn_1_1379C(h, (void (*)(void *, s32))fn_1_99D0, &lbl_1_bss_468);
    }
}

M779_LINKNODE *fn_1_99D0(M779_LINKNODE *head, s16 del)
{
    if (head) {
        fn_1_1EDC4(head, 0);
        if (del > 0) {
            fn_1_13A6C(head);
        }
    }
    return head;
}

M779_LINKNODE *fn_1_9A28(M779_LINKNODE *head, s16 del)
{
    if (head) {
        fn_1_1EDC4(head, 0);
        if (del > 0) {
            fn_1_13A6C(head);
        }
    }
    return head;
}

M779_LINKNODE *fn_1_9A80(M779_LINKNODE *head, s16 del)
{
    if (head) {
        fn_1_1EDC4(head, 0);
        if (del > 0) {
            fn_1_13A6C(head);
        }
    }
    return head;
}
M779_LINKNODE *fn_1_E4A4(M779_LINKNODE *head, s16 del)
{
    if (head) {
        fn_1_1EDC4(head, 0);
        if (del > 0) {
            fn_1_13A6C(head);
        }
    }
    return head;
}

void fn_1_E4FC(M779_LINKNODE *head, void (*func)(void *))
{
    M779_LINKNODE *end = head;
    M779_LINKNODE *first = head->prev;
    M779_LINKNODE *f = first;
    fn_1_E55C(f, end, func);
}

void fn_1_E55C(M779_LINKNODE *it, M779_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M779_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

/* ---- player order by group (ported from m777, same code) ---- */


s32 lbl_1_bss_4A0;
s8 lbl_1_bss_4A4;


static inline void M779_GroupOrder(s32 *order, s32 num)
{
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < num; i++) {
        order[i] = i | (GwPlayerConf[i].grpNo << 16);
    }
    fn_1_E9C0(order, order + num);
    for (j = 0; j < num; j++) {
        order[j] &= 7;
    }
    for (k = 0; k < num; k++) { }
}

/* The first num player slots, ordered by their group. */
void fn_1_E5BC(s32 *order, s32 num)
{
    M779_GroupOrder(order, num);
}

void fn_1_E670(s32 *out)
{
    s32 order[4];
    s32 i;

    M779_GroupOrder(order, 4);
    for (i = 0; i < 2; i++) {
        out[i] = order[i];
    }
}

void fn_1_E74C(s32 *out)
{
    s32 order[4];
    s32 i;

    M779_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

void fn_1_E828(s32 *out)
{
    s32 order[4];
    s32 i;

    M779_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

/* All eight player slots ordered by their group: which two rowers share each boat. */
void fn_1_E904(s32 *order)
{
    M779_GroupOrder(order, 8);
}

/* Quicksort with a jittered median of three; short runs go to a selection sort. */
void fn_1_E9C0(s32 *first, s32 *last)
{
    s32 num;
    s32 *a;
    s32 *b;
    s32 *c;
    s32 *mid;
    s32 tmp;
    M779_PIVOT pred;

    for (;;) {
        num = last - first;
        if (num <= 1) {
            return;
        }
        if (num <= 20) {
            fn_1_F428(first, last);
            return;
        }
        if (!lbl_1_bss_4A4) {
            lbl_1_bss_4A0 = -4;
            lbl_1_bss_4A4 = 1;
        }
        a = first + (num / 4 + lbl_1_bss_4A0 % 5);
        if (++lbl_1_bss_4A0 >= 5) {
            lbl_1_bss_4A0 = -4;
        }
        b = first + (num * 3 / 4 + lbl_1_bss_4A0 % 5);
        if (++lbl_1_bss_4A0 >= 5) {
            lbl_1_bss_4A0 = -4;
        }
        c = last - 1;
        fn_1_EC24(a, b, c);
        pred.pivot = c;
        mid = fn_1_ED14(first, c, &pred);
        if (mid == first) {
            tmp = *mid;
            *mid = *c;
            *c = tmp;
            mid++;
            pred.pivot = first;
            first = fn_1_F040(mid, last, &pred);
            continue;
        }
        if (mid - first < last - mid) {
            fn_1_E9C0(first, mid);
            first = mid;
        }
        else {
            fn_1_E9C0(mid, last);
            last = mid;
        }
    }
}

/* Puts the median of *a, *b and *c into *c. */
void fn_1_EC24(s32 *a, s32 *b, s32 *c)
{
    u8 aLeC = *a <= *c;
    u8 cLeB = *c <= *b;
    s32 tmp;

    if (aLeC && cLeB) {
        return;
    }
    if (!aLeC && !cLeB) {
        tmp = *a;
        *a = *b;
        *b = tmp;
        return;
    }
    if (*b < *a) {
        tmp = *a;
        *a = *b;
        *b = tmp;
    }
    if (aLeC) {
        tmp = *b;
        *b = *c;
        *c = tmp;
    }
    else {
        tmp = *a;
        *a = *c;
        *c = tmp;
    }
}

#define M779_LESS(x, pred) ((x) < *(pred)->pivot)
#define M779_NOTGREATER(x, pred) (!(*(pred)->pivot < (x)))

/* partition(first, last, x < pivot) */
s32 *fn_1_ED14(s32 *first, s32 *last, M779_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M779_LESS(*first, pred);
    last--;
    outLast = !M779_LESS(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M779_LESS(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M779_LESS(*first, pred)) {
                first++;
            }
            if (first == last) {
                return first;
            }
            last--;
        }
        tmp = *first;
        *first = *last;
        *last = tmp;
    }
    j = last;
    i = first + 1;
    for (;;) {
        while (M779_LESS(*i, pred)) {
            i++;
        }
        while (!M779_LESS(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

/* partition(first, last, !(pivot < x)) */
s32 *fn_1_F040(s32 *first, s32 *last, M779_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M779_NOTGREATER(*first, pred);
    last--;
    outLast = !M779_NOTGREATER(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M779_NOTGREATER(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M779_NOTGREATER(*first, pred)) {
                first++;
            }
            if (first == last) {
                return first;
            }
            last--;
        }
        tmp = *first;
        *first = *last;
        *last = tmp;
    }
    j = last;
    i = first + 1;
    for (;;) {
        while (M779_NOTGREATER(*i, pred)) {
            i++;
        }
        while (!M779_NOTGREATER(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

/* Selection sort. */
void fn_1_F428(s32 *first, s32 *last)
{
    s32 *end;
    s32 *it;
    s32 *min;
    s32 tmp;

    if (first == last) {
        return;
    }
    for (end = last - 1; first < end; first++) {
        min = first;
        if (first != last) {
            for (it = first + 1; it != last; it++) {
                if (*it < *min) {
                    min = it;
                }
            }
        }
        if (min != first) {
            tmp = *min;
            *min = *first;
            *first = tmp;
        }
    }
}
