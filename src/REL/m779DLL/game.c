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
    obj->eventId &= ~(1 << ch);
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

static inline float M779_VecMag(HuVecF *v)
{
    return PSVECMag(v);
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
