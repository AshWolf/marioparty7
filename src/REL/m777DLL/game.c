#include "REL/m777DLL.h"
#include "REL/m777DLL_vec.h"

#define M777_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M777_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))
#define M777_SETSTATE(obj, lbl)      \
    {                                \
        M777_PTMF next = lbl;        \
        (obj)->state = next;         \
    }

static inline void *M777_VecData(M777_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M777_VecFree(M777_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_E7E0(data);
}

typedef struct M777_BOAT_s M777_BOAT;
typedef struct M777_SPLASHES_s M777_SPLASHES;

/* An eased value: num frames from from to to. */
typedef struct M777_EASE_s {
    s32 max; /* 0x00 */
    s32 count; /* 0x04 */
    float cur; /* 0x08 */
    float from; /* 0x0C */
    float to; /* 0x10 */
} M777_EASE;

/* The flag model with its motions; maxTime at 0x10. */
typedef struct M777_FLAG_s {
    M777_MOTMODEL mm; /* 0x00 */
    float maxTime; /* 0x10 */
} M777_FLAG;

/* The camera director (lbl_1_bss_20). */
typedef struct M777_CAMDIR_s {
    M777_LISTENER listener; /* 0x00 */
    M777_EVRECV recv; /* 0x10 */
    M777_CAMERA cam; /* 0x14 */
    M777_PTMF state; /* 0x38 */
    M777_CAMQUAT pose0; /* 0x44 */
    M777_CAMQUAT pose1; /* 0x60 */
    M777_EASE ease; /* 0x7C */
    M777_DEBUGCAM dbg; /* 0x90 */
} M777_CAMDIR;

typedef u8 (*M777_LESSFN)(void *a, void *b);

/* A rowing input source (vtbl: dtor, reset, get). */
typedef struct M777_INPUT_s {
    void **vtbl; /* 0x00 */
    void *player; /* 0x04 */
    struct M777_BOAT_s *boat; /* 0x08 */
} M777_INPUT;

/* A human player's stick: two players share one pad, the lower player number on the
   main stick and the other on the C stick. */
typedef struct M777_PADINPUT_s {
    M777_INPUT base; /* 0x00 */
    u8 mainStick; /* 0x0C */
    s32 padNo; /* 0x10 */
} M777_PADINPUT;

/* A computer player's rowing. */
typedef struct M777_COMINPUT_s {
    M777_INPUT base; /* 0x00 */
    s32 level; /* 0x0C: row of lbl_1_rodata_FC */
    float lastTime; /* 0x10 */
    s32 strokes; /* 0x14 */
    s32 wait; /* 0x18 */
    float startPos; /* 0x1C */
    s32 frames; /* 0x20 */
} M777_COMINPUT;

/* Computer rowing per level: rest length range, strokes before a rest, target time. */
typedef struct M777_COMLEVEL_s {
    float restMin; /* 0x00 */
    float restMax; /* 0x04 */
    s32 strokes; /* 0x08 */
    s32 sec; /* 0x0C */
} M777_COMLEVEL;

/* A splash drop: drifts sideways and fades. */
typedef struct M777_DROP_s {
    HuVecF pos; /* 0x00 */
    float vel; /* 0x0C */
    float life; /* 0x10 */
    float decay; /* 0x14 */
} M777_DROP;

/* The splashes (lbl_1_bss_54): a model hook drawing the splash drops. */
struct M777_SPLASHES_s {
    M777_LISTENER listener; /* 0x00 */
    M777_HOOKOBJ hook; /* 0x10 */
    M777_VECTOR drops; /* 0x18: M777_DROP */
};

/* PROVISIONAL until the boat class is written. */
struct M777_BOAT_s {
    u8 pad0[0x2C];
    float pos; /* 0x2C: distance along the course */
};

/* Holds the minigame's textures while it exists (lbl_1_bss_5C). */
typedef struct M777_TEXHOLD_s {
    u32 unused; /* 0x00 */
} M777_TEXHOLD;

/* The game's systems: event broadcaster owner, object manager, timer and textures. */
typedef struct M777_GAMESYS_s {
    void *owner; /* 0x00 */
    M777_GOBJMAN objMan; /* 0x04 */
    s32 time; /* 0x34 */
    M777_TIMER timer; /* 0x38 */
    M777_TEXHOLD tex; /* 0x3C */
    s32 unk40; /* 0x40 */
    u8 unk44; /* 0x44 */
} M777_GAMESYS;

/* The minigame (vtbl: lbl_1_data_128). */
typedef struct M777_GAME_s {
    M777_MGCORE core; /* 0x000 */
    M777_THREAD thread; /* 0x030 */
    M777_EVRECV recv; /* 0x368 */
    M777_GAMESYS *sys; /* 0x36C */
} M777_GAME;

/* Prototypes of this file's functions. */
M777_MODEL *fn_1_0(M777_MODEL *model, s32 no);
M777_MODEL *fn_1_64(M777_MODEL *model, s16 del);
M777_MODEL *fn_1_C4(M777_MODEL *model, s16 del);
M777_FLAG *fn_1_12C(M777_FLAG *flag);
M777_FLAG *fn_1_1A8(M777_FLAG *flag, s16 del);
void fn_1_200(M777_FLAG *flag);
void fn_1_270(M777_FLAG *flag, float time);
double fn_1_2CC(double sec);
void fn_1_2E0(void);
s32 fn_1_354(s32 min);
s32 fn_1_380(s32 sec);
M777_CAMDIR *fn_1_388(M777_CAMDIR *dir);
M777_CAMDIR *fn_1_524(M777_CAMDIR *dir, s16 del);
HuVecF *fn_1_5BC(M777_CAMDIR *dir, HuVecF *out);
void fn_1_5DC(M777_CAMDIR *dir);
void fn_1_630(M777_CAMDIR *dir, M777_EVMSG *msg);
void fn_1_6A0(M777_CAMDIR *dir);
void fn_1_6A4(M777_CAMDIR *dir);
void fn_1_734(M777_CAMDIR *dir);
void fn_1_7E4(M777_CAMDIR *dir);
void fn_1_83C(M777_CAMDIR *dir);
void fn_1_8D4(M777_CAMDIR *dir);
void fn_1_984(M777_CAMDIR *dir);
BOOL fn_1_9F8(M777_TAGPT *a, M777_TAGPT *b);
void fn_1_A10(M777_CAMDIR *dir, const M777_CAMQUAT *base, M777_CAMQUAT *out, float alignX);
M777_VECTOR *fn_1_C30(M777_VECTOR *vec, s16 del);
M777_VECTOR *fn_1_CC4(M777_VECTOR *vec, s16 del);
void fn_1_D50(M777_CAMDIR *dir, const M777_CAMQUAT *target, float sec);
u8 fn_1_E00(M777_CAMDIR *dir);
void *fn_1_EF8(void *obj, s16 del);
M777_VECTOR *fn_1_F54(M777_VECTOR *vec, s16 del);
float fn_1_FD8(M777_EASE *ease);
void fn_1_10B8(M777_EASE *ease, float to, s32 num);
void fn_1_10FC(M777_EASE *ease, float from, float to, s32 num);
double fn_1_1130(double x);
float fn_1_1144(float sec);
void fn_1_1168(void **first, void **last, M777_LESSFN comp);
void fn_1_1548(void **a, void **b, void **c, M777_LESSFN comp);
void fn_1_1668(void **first, void **last, M777_LESSFN comp);
void fn_1_1724(void);
M777_PADINPUT *fn_1_1798(M777_PADINPUT *in, s32 *player, s32 *partner, M777_BOAT *boat);
M777_PADINPUT *fn_1_183C(M777_PADINPUT *in, s16 del);
float fn_1_18A8(M777_PADINPUT *in);
M777_COMINPUT *fn_1_1994(M777_COMINPUT *in, M777_PLAYER *player, M777_PLAYER *partner, M777_BOAT *boat);
M777_COMINPUT *fn_1_1A5C(M777_COMINPUT *in, s16 del);
void fn_1_1AC8(M777_COMINPUT *in);
float fn_1_1B00(M777_COMINPUT *in);
M777_INPUT *fn_1_1DCC(M777_INPUT *in, s16 del);
void fn_1_1E24(M777_INPUT *in);
void fn_1_1E28(void);
M777_DROP *fn_1_1E98(M777_DROP *drop, HuVecF *pos, float vel);
BOOL fn_1_1F3C(M777_DROP *drop);
M777_SPLASHES *fn_1_2038(M777_SPLASHES *sp);
M777_SPLASHES *fn_1_20F8(M777_SPLASHES *sp, s16 del);
BOOL fn_1_2254(HuVecF *pos, float vel);
void fn_1_2378(M777_SPLASHES *sp);
void fn_1_24E0(M777_SPLASHES *sp, Mtx *mtx);
void fn_1_28C8(M777_DROP *drop);
M777_VECTOR *fn_1_2AD4(M777_VECTOR *vec, s16 del);
M777_VECTOR *fn_1_2BA8(M777_VECTOR *vec, s16 del);
M777_VECTOR *fn_1_2C3C(M777_VECTOR *vec, s16 del);
char **fn_1_2CC8(M777_VECTOR *vec, char **pos);
void fn_1_2D58(M777_VECTOR *vec, u32 *pos, s32 num, u32 *value);
void fn_1_3110(void);
M777_SPLASHES *fn_1_3184(M777_SPLASHES *sp, s16 del);
void *fn_1_3204(void *obj, s16 del);
M777_TEXHOLD *fn_1_32AC(M777_TEXHOLD *tex);
M777_TEXHOLD *fn_1_32F8(M777_TEXHOLD *tex, s16 del);
void fn_1_3360(void);
void fn_1_33A4(void);
void fn_1_3410(void);
void fn_1_3454(void);
M777_TEXHOLD *fn_1_3474(M777_TEXHOLD *tex, s16 del);
M777_GAME *fn_1_34D0(M777_GAME *game);
/* This file's globals. */
extern const u32 lbl_1_rodata_10[];
extern s32 lbl_1_bss_0;
extern s32 lbl_1_bss_4;
extern float lbl_1_bss_8;
extern float lbl_1_bss_C;
extern M777_CAMDIR * lbl_1_bss_20;
extern float lbl_1_bss_18;
extern M777_PTMF lbl_1_data_0;
extern M777_PTMF lbl_1_data_C;
extern M777_PTMF lbl_1_data_18;
extern M777_PTMF lbl_1_data_24;
extern M777_PTMF lbl_1_data_30;
extern void * lbl_1_data_3C[];
extern const M777_CAMQUAT lbl_1_rodata_40[];
extern s32 lbl_1_bss_28;
extern s8 lbl_1_bss_2C;
extern s32 lbl_1_bss_10;
extern s32 lbl_1_bss_14;
extern float lbl_1_bss_1C;
extern void * lbl_1_data_60[];
extern void * lbl_1_data_74[];
extern void * lbl_1_data_88[];
extern const M777_COMLEVEL lbl_1_rodata_FC[];
extern s32 lbl_1_bss_30;
extern s32 lbl_1_bss_34;
extern float lbl_1_bss_38;
extern float lbl_1_bss_3C;
extern M777_PTMF lbl_1_data_A0;
extern const float lbl_1_rodata_1B0[][3];
extern const GXVtxDescList lbl_1_rodata_1C8[];
extern const GXVtxAttrFmtList lbl_1_rodata_1E8[];
extern s32 lbl_1_bss_40;
extern s32 lbl_1_bss_44;
extern float lbl_1_bss_48;
extern float lbl_1_bss_4C;
extern void * lbl_1_data_AC[];
extern void * lbl_1_data_D0[];
extern M777_TEXHOLD * lbl_1_bss_5C;
extern const u32 lbl_1_rodata_258[];

/* Functions used before their definition. */
#ifdef __MWERKS__
void fn_1_1158(void);
void fn_1_1160(void);
#else
void fn_1_1158(M777_EVRECV *recv, M777_EVMSG *msg);
M777_CAMDIR *fn_1_1160(M777_EVRECV *recv, s16 del);
#endif
double fn_1_3260(double x);
extern M777_SPLASHES *lbl_1_bss_54;
#ifdef __MWERKS__
void fn_1_3294(void);
void fn_1_329C(void);
void fn_1_32A4(void);
#else
M777_SPLASHES *fn_1_3294(M777_HOOKOBJ *hook, s16 del);
void fn_1_329C(M777_HOOKOBJ *hook, Mtx *mtx);
M777_SPLASHES *fn_1_32A4(M777_HOOKOBJ *hook, s16 del);
#endif
typedef struct M777_WATER_s M777_WATER;
extern M777_WATER *lbl_1_bss_50;
void fn_1_88B8(M777_WATER *water, s32 texMap, s32 texMtx, Mtx *mtx);
void *fn_1_3D54(void *stage);
void *fn_1_80D8(void *boats);
void fn_1_507C(void);
extern void *lbl_1_data_128[];
extern s32 lbl_1_bss_6C;
extern s32 lbl_1_bss_70;

/* ==== the stage models and global timings ==== */

/* Model data numbers of the four stage pieces. */
const u32 lbl_1_rodata_10[4] = { 0x9B000B, 0x9B000C, 0x9B000D, 0x9B000E };

M777_MODEL *fn_1_0(M777_MODEL *model, s32 no)
{
    fn_1_1CC48(model, lbl_1_rodata_10[no]);
    fn_1_1D488(model, 1);
    fn_1_1DB4C(model);
    return model;
}

M777_MODEL *fn_1_64(M777_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            fn_1_1D0AC(model, -1);
        }
        if (del > 0) {
            fn_1_E7E0(model);
        }
    }
    return model;
}

M777_MODEL *fn_1_C4(M777_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            if (model) {
                fn_1_1D0AC(model, -1);
            }
        }
        if (del > 0) {
            fn_1_E7E0(model);
        }
    }
    return model;
}

/* The flag model: idle motion 0x9B0010 blended in, wave motion 0x9B0011 played on demand. */
M777_FLAG *fn_1_12C(M777_FLAG *flag)
{
    fn_1_1E758(&flag->mm, 0x9B000F);
    flag->maxTime = fn_1_1E1B4(&flag->mm.model);
    fn_1_1E974(&flag->mm, 0x9B0010);
    fn_1_1E974(&flag->mm, 0x9B0011);
    fn_1_1D488(&flag->mm.model, 1);
    fn_1_200(flag);
    return flag;
}

M777_FLAG *fn_1_1A8(M777_FLAG *flag, s16 del)
{
    if (flag) {
        fn_1_1E8E8(&flag->mm, 0);
        if (del > 0) {
            fn_1_E7E0(flag);
        }
    }
    return flag;
}

void fn_1_200(M777_FLAG *flag)
{
    fn_1_1D12C(&flag->mm.model, HU3D_MOTATTR | 2);
    fn_1_1EBC8(&flag->mm, 0x9B0010, fn_1_2CC(0.1), 0.0f, HU3D_MOTATTR | 1);
}

void fn_1_270(M777_FLAG *flag, float time)
{
    fn_1_1D0F4(&flag->mm.model, HU3D_MOTATTR | 2);
    fn_1_1EAD4(&flag->mm, 0x9B0011, 0);
    fn_1_1DFA8(&flag->mm.model, time);
}

/* Seconds to frames. */
double fn_1_2CC(double sec)
{
    return 60.0 * sec;
}

s32 lbl_1_bss_0; /* game length in frames */
s32 lbl_1_bss_4; /* end wait in frames */
float lbl_1_bss_8;
float lbl_1_bss_C;

void fn_1_2E0(void)
{
    lbl_1_bss_0 = fn_1_354(5);
    lbl_1_bss_4 = fn_1_380(30);
    lbl_1_bss_8 = 5700.0f;
    lbl_1_bss_C = 0.27240694f;
}

/* Minutes to frames. */
s32 fn_1_354(s32 min)
{
    return fn_1_380(min * 60);
}

/* Seconds to frames. */
s32 fn_1_380(s32 sec)
{
    return sec * 60;
}

/* ==== the camera director: eases the camera between three poses ==== */

M777_CAMDIR *lbl_1_bss_20;
float lbl_1_bss_18;

M777_PTMF lbl_1_data_0 = { 0, -1, fn_1_6A0 };
M777_PTMF lbl_1_data_C = { 0, -1, fn_1_734 };
M777_PTMF lbl_1_data_18 = { 0, -1, fn_1_7E4 };
M777_PTMF lbl_1_data_24 = { 0, -1, fn_1_8D4 };
M777_PTMF lbl_1_data_30 = { 0, -1, fn_1_984 };
void *lbl_1_data_3C[9] = { NULL, NULL, fn_1_524, fn_1_5DC, NULL, NULL, fn_1_1160, fn_1_1158, fn_1_630 };

/* Camera poses: start, framing the players, the finish. */
const M777_CAMQUAT lbl_1_rodata_40[3] = {
    { { 1448.09423828125f, 243.56007385253906f, 998.2820434570312f }, { -0.029458288103342056f, 0.48662269115448f, 0.016421202570199966f, 0.8729611039161682f } },
    { { 2221.12646484375f, 3708.4140625f, 3668.7216796875f }, { -0.32377004623413086f, -0.10736141353845596f, -0.037006866186857224f, 0.9392960071563721f } },
    { { 4909.900390625f, 575.8321533203125f, -315.2288818359375f }, { -0.07988397777080536f, -0.5551601648330688f, -0.0536804124712944f, 0.8261563181877136f } },
};

M777_CAMDIR *fn_1_388(M777_CAMDIR *dir)
{
    lbl_1_bss_20 = dir;
    fn_1_1854C(&dir->listener, 2);
    fn_1_13C90(&dir->recv);
    dir->listener.vtbl = lbl_1_data_3C;
    dir->recv.vtbl = lbl_1_data_3C + 4;
    dir->state = lbl_1_data_0;
    dir->pose0 = lbl_1_rodata_40[0];
    dir->pose1 = dir->pose0;
    fn_1_10B8(&dir->ease, 0.0f, 0);
    fn_1_12E10(&dir->dbg);
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 10.0f, 50000.0f, 1.2f);
    Hu3DBGColorSet(0x31, 0x52, 0x84);
    fn_1_10FD0(&dir->cam, &dir->pose0);
    fn_1_10FD0(&dir->dbg.cam, (M777_CAMQUAT *)&lbl_1_rodata_40[1]);
    fn_1_13D98(&dir->recv, 0);
    return dir;
}

M777_CAMDIR *fn_1_524(M777_CAMDIR *dir, s16 del)
{
    if (dir) {
        dir->listener.vtbl = lbl_1_data_3C;
        dir->recv.vtbl = lbl_1_data_3C + 4;
        fn_1_13CAC(&dir->recv, 0);
        fn_1_18628(&dir->listener, 0);
        if (dir) {
            lbl_1_bss_20 = NULL;
        }
        if (del > 0) {
            fn_1_E7E0(dir);
        }
    }
    return dir;
}

HuVecF *fn_1_5BC(M777_CAMDIR *dir, HuVecF *out)
{
    out->x = dir->cam.pos.x;
    out->y = dir->cam.pos.y;
    out->z = dir->cam.pos.z;
    return out;
}

void fn_1_5DC(M777_CAMDIR *dir)
{
    M777_CALLPTMF1(dir->state, dir);
    fn_1_F340(&dir->cam, 1);
    fn_1_12E74(&dir->dbg, 0, 1);
}

void fn_1_630(M777_CAMDIR *dir, M777_EVMSG *msg)
{
    switch (msg->p1) {
        case 0:
            fn_1_6A4(dir);
            break;
        case 2:
            fn_1_83C(dir);
            break;
    }
}

void fn_1_6A0(M777_CAMDIR *dir) { }

/* Start: ease from the opening pose to the player view over three seconds. */
void fn_1_6A4(M777_CAMDIR *dir)
{
    fn_1_D50(dir, &dir->pose1, 3.0f);
    fn_1_140B0(1, 5, 0.0f);
    M777_SETSTATE(dir, lbl_1_data_C);
}

void fn_1_734(M777_CAMDIR *dir)
{
    fn_1_A10(dir, &lbl_1_rodata_40[1], &dir->pose1, -1.0f);
    if (fn_1_E00(dir)) {
        fn_1_140B0(1, 6, 0.0f);
        M777_SETSTATE(dir, lbl_1_data_18);
    }
}

void fn_1_7E4(M777_CAMDIR *dir)
{
    M777_CAMQUAT pose;
    fn_1_A10(dir, &lbl_1_rodata_40[1], &pose, -1.0f);
    fn_1_10FD0(&dir->cam, &pose);
}

/* Finish: ease to the finish pose over four seconds. */
void fn_1_83C(M777_CAMDIR *dir)
{
    fn_1_D50(dir, &lbl_1_rodata_40[2], 4.0f);
    fn_1_140B0(1, 5, 0.0f);
    M777_SETSTATE(dir, lbl_1_data_24);
}

void fn_1_8D4(M777_CAMDIR *dir)
{
    fn_1_A10(dir, &lbl_1_rodata_40[2], &dir->pose1, 0.5f);
    if (fn_1_E00(dir)) {
        fn_1_140B0(1, 6, 0.0f);
        M777_SETSTATE(dir, lbl_1_data_30);
    }
}

void fn_1_984(M777_CAMDIR *dir)
{
    M777_CAMQUAT cur;
    M777_CAMQUAT pose;
    fn_1_11070(&dir->cam, &cur);
    fn_1_A10(dir, &lbl_1_rodata_40[2], &pose, 0.5f);
    fn_1_110D4(&dir->cam, &cur, &pose, 0.1f);
}

/* Sort order: larger x first. */
BOOL fn_1_9F8(M777_TAGPT *a, M777_TAGPT *b)
{
    return a->v[0] > b->v[0];
}

/* Frames the tagged points with id 0 from the pose base; alignX < 0 aligns by the lead point's
   progress along the course (lbl_1_bss_18 is the course length). */
void fn_1_A10(M777_CAMDIR *dir, const M777_CAMQUAT *base, M777_CAMQUAT *out, float alignX)
{
    M777_VECTOR targets;
    M777_CAMERA cam;
    M777_FITVIEW view;

    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_1163C(&targets, 0);
    if (targets.size == 0) {
        *out = *base;
        if (targets.data) {
            fn_1_E7E0(targets.data);
        }
        return;
    }
    fn_1_10368(&view);
    fn_1_10474(&view, 1);
    view.alignY = 0.0f;
    if (alignX < 0.0f) {
        M777_TAGPT **first = targets.data;
        M777_TAGPT **last = (M777_TAGPT **)targets.data + targets.size;
        float t;
        fn_1_1168((void **)first, (void **)last, (M777_LESSFN)fn_1_9F8);
        t = ((M777_TAGPT **)targets.data)[0]->v[0] / lbl_1_bss_18;
        view.alignX = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
    } else {
        view.alignX = alignX;
    }
    fn_1_10FD0(&cam, (M777_CAMQUAT *)base);
    fn_1_F3F8(&cam, &view, &targets);
    fn_1_11070(&cam, out);
    if (targets.data) {
        fn_1_E7E0(targets.data);
    }
}

M777_VECTOR *fn_1_C30(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M777_VecData(vec)) {
            M777_VecFree(vec);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

M777_VECTOR *fn_1_CC4(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M777_VecData(vec)) {
            M777_VecFree(vec);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

/* Starts easing from the current camera to target over sec seconds. */
void fn_1_D50(M777_CAMDIR *dir, const M777_CAMQUAT *target, float sec)
{
    fn_1_11070(&dir->cam, &dir->pose0);
    dir->pose1.pos = target->pos;
    dir->pose1.rot = target->rot;
    fn_1_10FC(&dir->ease, 0.0f, 1.0f, fn_1_1144(sec));
}

/* One step of the ease (cosine in and out); TRUE once it has finished. */
u8 fn_1_E00(M777_CAMDIR *dir)
{
    double pi = fn_1_1130(1.0);
    double c = 1.0 - cos(pi * fn_1_FD8(&dir->ease));
    double t = c * c;
    double frac = t * 0.25;
    fn_1_110D4(&dir->cam, &dir->pose0, &dir->pose1, frac);
    fn_1_EF74(&dir->cam);
    return dir->ease.max < dir->ease.count;
}

void *fn_1_EF8(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_20 = NULL;
        if (del > 0) {
            fn_1_E7E0(obj);
        }
    }
    return obj;
}

M777_VECTOR *fn_1_F54(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M777_VecData(vec)) {
            M777_VecFree(vec);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

/* Steps the ease and returns its value. */
float fn_1_FD8(M777_EASE *ease)
{
    float cur = ease->cur;
    if (ease->count <= ease->max) {
        double t = (double)++ease->count / (double)(ease->max + 1);
        cur = ease->from * (1.0 - t) + ease->to * t;
        ease->cur = cur;
    }
    return cur;
}

/* Eases from the current value to to over num frames. */
void fn_1_10B8(M777_EASE *ease, float to, s32 num)
{
    fn_1_10FC(ease, ease->cur, to, num);
}

void fn_1_10FC(M777_EASE *ease, float from, float to, s32 num)
{
    ease->max = num;
    ease->count = 0;
    if (num == 0) {
        ease->cur = to;
        ease->from = to;
        ease->to = to;
    } else {
        ease->cur = from;
        ease->from = from;
        ease->to = to;
    }
}

double fn_1_1130(double x)
{
    return M_PI * x;
}

float fn_1_1144(float sec)
{
    return 60.0f * sec;
}

/* Thunks for the event receiver at 0x10. */
#ifdef __MWERKS__
asm void fn_1_1158(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_630
}

asm void fn_1_1160(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_524
}
#else
void fn_1_1158(M777_EVRECV *recv, M777_EVMSG *msg)
{
    fn_1_630((M777_CAMDIR *)((u8 *)recv - 0x10), msg);
}

M777_CAMDIR *fn_1_1160(M777_EVRECV *recv, s16 del)
{
    return fn_1_524((M777_CAMDIR *)((u8 *)recv - 0x10), del);
}
#endif

/* std::sort(first, last, comp) on pointers: quicksort with a jittered median of three,
   short runs by selection sort. */
s32 lbl_1_bss_28;
s8 lbl_1_bss_2C;

void fn_1_1168(void **first, void **last, M777_LESSFN comp)
{
    s32 num;
    void **a;
    void **b;
    void **c;
    void **i;
    void **j;
    void *tmp;

    for (;;) {
        num = last - first;
        if (num <= 1) {
            return;
        }
        if (num <= 20) {
            fn_1_1668(first, last, comp);
            return;
        }
        if (!lbl_1_bss_2C) {
            lbl_1_bss_28 = -4;
            lbl_1_bss_2C = 1;
        }
        a = first + (num / 4 + lbl_1_bss_28 % 5);
        if (++lbl_1_bss_28 >= 5) {
            lbl_1_bss_28 = -4;
        }
        b = first + (num * 3 / 4 + lbl_1_bss_28 % 5);
        if (++lbl_1_bss_28 >= 5) {
            lbl_1_bss_28 = -4;
        }
        c = last - 1;
        fn_1_1548(a, b, c, comp);
        i = first;
        j = c;
        while (comp(*i, *c)) {
            i++;
        }
        while (--j != i && !comp(*j, *c)) { }
        if (i < j) {
            tmp = *i;
            *i = *j;
            *j = tmp;
            i++;
            for (;;) {
                while (comp(*i, *c)) {
                    i++;
                }
                while (!comp(*--j, *c)) { }
                if (i >= j) {
                    break;
                }
                tmp = *i;
                *i = *j;
                *j = tmp;
                i++;
            }
        }
        if (i == first) {
            /* Everything was >= the pivot: split off the run equal to it. */
            tmp = *i;
            *i = *c;
            *c = tmp;
            i++;
            j = last;
            if (!comp(*first, *--j)) {
                while (i != last && !comp(*first, *i)) {
                    i++;
                }
                if (i < j) {
                    tmp = *i;
                    *i = *j;
                    *j = tmp;
                }
            }
            if (i < j) {
                for (;;) {
                    while (!comp(*first, *i)) {
                        i++;
                    }
                    while (comp(*first, *--j)) { }
                    if (i >= j) {
                        break;
                    }
                    tmp = *i;
                    *i = *j;
                    *j = tmp;
                    i++;
                }
            }
            first = i;
            continue;
        }
        if (i - first < last - i) {
            fn_1_1168(first, i, comp);
            first = i;
        } else {
            fn_1_1168(i, last, comp);
            last = i;
        }
    }
}

/* Puts the median of *a, *b and *c into *c. */
void fn_1_1548(void **a, void **b, void **c, M777_LESSFN comp)
{
    u8 aLeC = !comp(*c, *a);
    u8 cLeB = !comp(*b, *c);
    void *tmp;

    if (aLeC && cLeB) {
        return;
    }
    if (!aLeC && !cLeB) {
        tmp = *a;
        *a = *b;
        *b = tmp;
        return;
    }
    if (comp(*b, *a)) {
        tmp = *a;
        *a = *b;
        *b = tmp;
    }
    if (aLeC) {
        tmp = *b;
        *b = *c;
        *c = tmp;
    } else {
        tmp = *a;
        *a = *c;
        *c = tmp;
    }
}

/* Selection sort. */
void fn_1_1668(void **first, void **last, M777_LESSFN comp)
{
    void **end;
    void **it;
    void **min;
    void *tmp;

    if (first == last) {
        return;
    }
    for (end = last - 1; first < end; first++) {
        min = first;
        if (min != last) {
            for (it = min + 1; it != last; it++) {
                if (comp(*it, *min)) {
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

s32 lbl_1_bss_10;
s32 lbl_1_bss_14;
float lbl_1_bss_1C;

void fn_1_1724(void)
{
    lbl_1_bss_10 = fn_1_354(5);
    lbl_1_bss_14 = fn_1_380(30);
    lbl_1_bss_18 = 5700.0f;
    lbl_1_bss_1C = 0.27240694f;
}

/* ==== rowing input: the players' sticks and the computer ==== */

void *lbl_1_data_60[5] = { NULL, NULL, fn_1_1A5C, fn_1_1AC8, fn_1_1B00 };
void *lbl_1_data_74[5] = { NULL, NULL, fn_1_183C, fn_1_1E24, fn_1_18A8 };
void *lbl_1_data_88[6] = { NULL, NULL, fn_1_1DCC, fn_1_1E24, NULL, NULL };

M777_PADINPUT *fn_1_1798(M777_PADINPUT *in, s32 *player, s32 *partner, M777_BOAT *boat)
{
    s32 padPlayer;
    in->base.vtbl = lbl_1_data_88;
    in->base.player = player;
    in->base.boat = boat;
    in->base.vtbl = lbl_1_data_74;
    in->mainStick = *player < *partner;
    if (in->mainStick) {
        padPlayer = *player;
    } else {
        padPlayer = *partner;
    }
    in->padNo = GwPlayerConf[padPlayer].padNo;
    return in;
}

M777_PADINPUT *fn_1_183C(M777_PADINPUT *in, s16 del)
{
    if (in) {
        in->base.vtbl = lbl_1_data_74;
        if (in) {
            in->base.vtbl = lbl_1_data_88;
        }
        if (del > 0) {
            fn_1_E7E0(in);
        }
    }
    return in;
}

/* -1, 0 or 1 from the stick's x. */
float fn_1_18A8(M777_PADINPUT *in)
{
    float x;
    float stk;
    float dir;

    if (in->mainStick) {
        stk = HuPadStkXf[in->padNo];
    } else {
        stk = HuPadSubStkXf[in->padNo];
    }
    x = stk;
    if (0.0f == x) {
        dir = 0.0f;
    } else {
        dir = x < 0.0f ? -1.0f : 1.0f;
    }
    return dir;
}

M777_COMINPUT *fn_1_1994(M777_COMINPUT *in, M777_PLAYER *player, M777_PLAYER *partner, M777_BOAT *boat)
{
    s32 ofs;
    in->base.vtbl = lbl_1_data_88;
    in->base.player = player;
    in->base.boat = boat;
    in->base.vtbl = lbl_1_data_60;
    if (fn_1_208BC(partner)) {
        ofs = 0;
    } else {
        ofs = 2;
    }
    in->level = fn_1_208E8(player) + ofs;
    in->lastTime = 0.0f;
    in->wait = 0;
    in->startPos = boat->pos;
    in->frames = 0;
    return in;
}

M777_COMINPUT *fn_1_1A5C(M777_COMINPUT *in, s16 del)
{
    if (in) {
        in->base.vtbl = lbl_1_data_60;
        if (in) {
            in->base.vtbl = lbl_1_data_88;
        }
        if (del > 0) {
            fn_1_E7E0(in);
        }
    }
    return in;
}

void fn_1_1AC8(M777_COMINPUT *in)
{
    in->lastTime = 0.0f;
    in->wait = 0;
    in->strokes = 2;
    in->startPos = in->base.boat->pos;
    in->frames = 0;
}

/* Computer rowing per level. */
const M777_COMLEVEL lbl_1_rodata_FC[6] = {
    { 1.1f, 1.2f, 1, 35 },
    { 1.0f, 1.1f, 1, 25 },
    { 0.8f, 1.0f, 1, 20 },
    { 0.5f, 0.8f, 3, 16 },
    { 0.2f, 0.5f, 4, 10 },
    { 0.0f, 0.2f, 8, 10 },
};

/* The computer pulls on its oar on the rowing motion's down stroke, keeps to the level's
   pace for the course and rests between groups of strokes. */
float fn_1_1B00(M777_COMINPUT *in)
{
    const M777_COMLEVEL *lv = &lbl_1_rodata_FC[in->level];
    M777_PLAYER *player;
    u8 restEnd;
    float pace;
    float speed;
    float maxTime;
    float pull;
    float time;
    s32 strokes;

    in->frames++;
    restEnd = FALSE;
    if (in->wait > 0 && --in->wait == 0) {
        restEnd = TRUE;
    }
    if (in->wait > 0) {
        return 0.0f;
    }
    pace = (lbl_1_bss_38 - in->startPos) / fn_1_380(lv->sec);
    speed = (in->base.boat->pos - in->startPos) / in->frames;
    if (speed > pace) {
        return 0.0f;
    }
    player = in->base.player;
    if (fn_1_1D164(&player->chr.model) & (HU3D_MOTATTR | 1)) {
        return 1.0f;
    }
    maxTime = fn_1_12330(&player->chr);
    pull = 0.24 * maxTime;
    time = fn_1_122C4(&player->chr);
    if (in->lastTime > pull && time <= pull && --in->strokes <= 0) {
        in->wait = fn_1_1144(fn_1_21D6C(lv->restMin, lv->restMax));
        strokes = fn_1_21CB0(lv->strokes);
        in->strokes = strokes < 1 ? 1 : strokes;
        in->lastTime = pull;
        return 0.0f;
    }
    in->lastTime = time;
    return time <= maxTime * 0.5f ? 1 : -1;
}

M777_INPUT *fn_1_1DCC(M777_INPUT *in, s16 del)
{
    if (in) {
        in->vtbl = lbl_1_data_88;
        if (del > 0) {
            fn_1_E7E0(in);
        }
    }
    return in;
}

void fn_1_1E24(M777_INPUT *in) { }

s32 lbl_1_bss_30;
s32 lbl_1_bss_34;
float lbl_1_bss_38; /* course length */
float lbl_1_bss_3C;

void fn_1_1E28(void)
{
    lbl_1_bss_30 = fn_1_354(5);
    lbl_1_bss_34 = 1800;
    lbl_1_bss_38 = 5700.0f;
    lbl_1_bss_3C = 0.27240694f;
}

/* ==== splash drops ==== */

M777_DROP *fn_1_1E98(M777_DROP *drop, HuVecF *pos, float vel)
{
    drop->pos = *pos;
    drop->vel = vel;
    drop->life = 1.0f;
    drop->decay = 1.0 / fn_1_1144(fn_1_21D6C(2.0f, 3.0f));
    return drop;
}

/* TRUE once the drop has faded. */
BOOL fn_1_1F3C(M777_DROP *drop)
{
    float sign;
    float s;
    if (0.0f == drop->vel) {
        sign = 0.0f;
    } else {
        s = drop->vel < 0.0f ? -1.0f : 1.0f;
        sign = s;
    }
    drop->vel += sign * fn_1_3260(2.5);
    drop->life -= drop->decay;
    return drop->life <= 0.0f;
}

/* ==== the splashes (lbl_1_bss_54) ==== */

M777_SPLASHES *fn_1_2038(M777_SPLASHES *sp)
{
    M777_SPLASHES *base;
    lbl_1_bss_54 = sp;
    base = sp;
    fn_1_1854C(&base->listener, 6);
    fn_1_1AAE0(&base->hook);
    base->listener.vtbl = lbl_1_data_D0;
    base->hook.vtbl = lbl_1_data_D0 + 4;
    sp->listener.vtbl = lbl_1_data_AC;
    sp->hook.vtbl = lbl_1_data_AC + 4;
    sp->drops.cap = 0;
    sp->drops.size = 0;
    sp->drops.data = NULL;
    fn_1_1D488(&sp->hook.model, 6);
    return sp;
}

M777_SPLASHES *fn_1_20F8(M777_SPLASHES *sp, s16 del)
{
    M777_DROP **it;
    if (sp) {
        sp->listener.vtbl = lbl_1_data_AC;
        sp->hook.vtbl = lbl_1_data_AC + 4;
        if (&sp->drops) {
            for (it = sp->drops.data; it != (M777_DROP **)sp->drops.data + sp->drops.size;) {
                fn_1_E7E0(*it++);
            }
            sp->drops.size = 0;
            if (&sp->drops && &sp->drops && &sp->drops && M777_VecData(&sp->drops)) {
                M777_VecFree(&sp->drops);
            }
        }
        if (sp) {
            sp->listener.vtbl = lbl_1_data_D0;
            sp->hook.vtbl = lbl_1_data_D0 + 4;
            fn_1_1AB34(&sp->hook, 0);
            fn_1_18628(&sp->listener, 0);
        }
        if (sp) {
            lbl_1_bss_54 = NULL;
        }
        if (del > 0) {
            fn_1_E7E0(sp);
        }
    }
    return sp;
}

/* Adds a splash drop at pos; FALSE when there are already 40. */
BOOL fn_1_2254(HuVecF *pos, float vel)
{
    M777_SPLASHES *sp = lbl_1_bss_54;
    M777_DROP *drop;

    if (sp == NULL) {
        return FALSE;
    }
    if (sp->drops.size >= 40) {
        return FALSE;
    }
    drop = fn_1_E6E0(sizeof(M777_DROP));
    if (drop) {
        drop->pos = *pos;
        drop->vel = vel;
        drop->life = 1.0f;
        drop->decay = 1.0 / fn_1_1144(fn_1_21D6C(2.0f, 3.0f));
    }
    fn_1_2D58(&sp->drops, (u32 *)sp->drops.data + sp->drops.size, 1, (u32 *)&drop);
    return TRUE;
}

/* Moves the drops and removes the faded ones. */
void fn_1_2378(M777_SPLASHES *sp)
{
    M777_DROP **it;
    M777_DROP *drop;
    float sign;
    float s;

    if (sp->drops.size == 0) {
        return;
    }
    for (it = sp->drops.data; it != (M777_DROP **)sp->drops.data + sp->drops.size; it++) {
        drop = *it;
        if (0.0f == drop->vel) {
            sign = 0.0f;
        } else {
            s = drop->vel < 0.0f ? -1.0f : 1.0f;
            sign = s;
        }
        drop->vel += sign * fn_1_3260(2.5);
        drop->life -= drop->decay;
        if (drop->life <= 0.0f) {
            fn_1_E7E0(*it);
            it = (M777_DROP **)fn_1_2CC8(&sp->drops, (char **)it) - 1;
        }
    }
}

M777_PTMF lbl_1_data_A0 = { 0, -1, fn_1_28C8 };

const float lbl_1_rodata_1B0[2][3] = { { 0.0f, -0.2f, 0.0f }, { 0.2f, 0.0f, 0.0f } };
const GXVtxDescList lbl_1_rodata_1C8[4] = {
    { GX_VA_POS, GX_DIRECT },
    { GX_VA_CLR0, GX_DIRECT },
    { GX_VA_TEX0, GX_DIRECT },
    { GX_VA_NULL, GX_NONE },
};
const GXVtxAttrFmtList lbl_1_rodata_1E8[4] = {
    { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 },
    { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0 },
    { GX_VA_TEX0, GX_TEX_ST, GX_U8, 0 },
    { GX_VA_NULL, GX_POS_XY, GX_U8, 0 },
};

/* Draw hook: every drop as a quad, its splash texture warped by the water ripple. */
void fn_1_24E0(M777_SPLASHES *sp, Mtx *mtx)
{
    M777_WATER *water;
    M777_PTMF draw;
    M777_DROP **it;
    M777_DROP **end;

    if (sp->drops.size == 0) {
        return;
    }
    water = lbl_1_bss_50;
    if (water == NULL) {
        return;
    }
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    fn_1_88B8(water, GX_TEXMAP0, GX_TEXMTX0, mtx);
    fn_1_D354(0x9B0015, 0, GX_TEXMAP1, GX_REPEAT, GX_CLAMP);
    fn_1_D354(0x9B0014, 0, GX_TEXMAP2, GX_CLAMP, GX_CLAMP);
    GXSetNumTexGens(2);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetIndTexMtx(GX_ITM_0, (f32(*)[3])lbl_1_rodata_1B0, 0);
    GXSetNumIndStages(1);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetNumTevStages(2);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP2, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_RASC, GX_CC_RASA, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetAlphaCompare(GX_GEQUAL, 0, GX_AOP_AND, GX_ALWAYS, 255);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)lbl_1_rodata_1C8);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)lbl_1_rodata_1E8);
    GXBegin(GX_QUADS, GX_VTXFMT0, sp->drops.size * 4);
    draw = lbl_1_data_A0;
    end = (M777_DROP **)sp->drops.data + sp->drops.size;
    for (it = sp->drops.data; it != end; it++) {
        M777_CALLPTMF1(draw, *it);
    }
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetNumIndStages(0);
}

/* One drop's quad: 0.2 of its sideways speed to the left, 0.8 to the right, faded by life. */
void fn_1_28C8(M777_DROP *drop)
{
    float x0 = drop->pos.x - 0.2 * drop->vel;
    float x1 = drop->pos.x + 0.8 * drop->vel;
    float z0 = drop->pos.z - 0.2 * drop->vel;
    float z1 = drop->pos.z + 0.2 * drop->vel;
    float y = drop->pos.y;
    s32 alpha = 128.0f * drop->life;
    u32 color = (alpha & 0xFF) | 0xFFFFFF00;

    GXPosition3f32(x0, y, z0);
    GXColor1u32(color);
    GXWGFifo.u8 = 0;
    GXWGFifo.u8 = 0;
    GXPosition3f32(x1, y, z0);
    GXColor1u32(0x00FFFF00);
    GXWGFifo.u8 = 1;
    GXWGFifo.u8 = 0;
    GXPosition3f32(x1, y, z1);
    GXColor1u32(0x00FFFF00);
    GXWGFifo.u8 = 1;
    GXWGFifo.u8 = 1;
    GXPosition3f32(x0, y, z1);
    GXColor1u32(color);
    GXWGFifo.u8 = 0;
    GXWGFifo.u8 = 1;
}

/* vector<owned pointer> destructor. */
M777_VECTOR *fn_1_2AD4(M777_VECTOR *vec, s16 del)
{
    void **it;
    if (vec) {
        for (it = vec->data; it != (void **)vec->data + vec->size;) {
            fn_1_E7E0(*it++);
        }
        vec->size = 0;
        if (vec && vec && vec && M777_VecData(vec)) {
            M777_VecFree(vec);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

M777_VECTOR *fn_1_2BA8(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M777_VecData(vec)) {
            M777_VecFree(vec);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

M777_VECTOR *fn_1_2C3C(M777_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M777_VecData(vec)) {
            M777_VecFree(vec);
        }
        if (del > 0) {
            fn_1_E7E0(vec);
        }
    }
    return vec;
}

/* vector<u32>::erase(pos) */
char **fn_1_2CC8(M777_VECTOR *vec, char **pos)
{
    u32 *end = (u32 *)vec->data + vec->size;
    u32 *dst;
    u32 *src;
    if (end - (u32 *)pos - 1) {
        dst = (u32 *)pos;
        for (src = (u32 *)pos + 1; src < end; src++, dst++) {
            *dst = *src;
        }
    }
    vec->size--;
    return pos;
}

/* vector<u32>::insert(pos, num, value) */
void fn_1_2D58(M777_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M777_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}

s32 lbl_1_bss_40;
s32 lbl_1_bss_44;
float lbl_1_bss_48;
float lbl_1_bss_4C;

void fn_1_3110(void)
{
    lbl_1_bss_40 = fn_1_354(5);
    lbl_1_bss_44 = fn_1_380(30);
    lbl_1_bss_48 = 5700.0f;
    lbl_1_bss_4C = 0.27240694f;
}

void *lbl_1_data_AC[9] = { NULL, NULL, fn_1_20F8, fn_1_2378, NULL, NULL, fn_1_32A4, fn_1_329C, fn_1_24E0 };
void *lbl_1_data_D0[8] = { NULL, NULL, fn_1_3184, NULL, NULL, NULL, fn_1_3294, NULL };

/* Base destructor of the splashes. */
M777_SPLASHES *fn_1_3184(M777_SPLASHES *sp, s16 del)
{
    if (sp) {
        sp->listener.vtbl = lbl_1_data_D0;
        sp->hook.vtbl = lbl_1_data_D0 + 4;
        fn_1_1AB34(&sp->hook, 0);
        fn_1_18628(&sp->listener, 0);
        if (del > 0) {
            fn_1_E7E0(sp);
        }
    }
    return sp;
}

void *fn_1_3204(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_54 = NULL;
        if (del > 0) {
            fn_1_E7E0(obj);
        }
    }
    return obj;
}

/* Per second (in hundredths) to per frame. */
double fn_1_3260(double x)
{
    double v = 100.0 * x;
    return 0.016666666666666666 * v;
}

/* Thunks for the hook at 0x10. */
#ifdef __MWERKS__
asm void fn_1_3294(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_3184
}

asm void fn_1_329C(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_24E0
}

asm void fn_1_32A4(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_20F8
}
#else
M777_SPLASHES *fn_1_3294(M777_HOOKOBJ *hook, s16 del)
{
    return fn_1_3184((M777_SPLASHES *)((u8 *)hook - 0x10), del);
}

void fn_1_329C(M777_HOOKOBJ *hook, Mtx *mtx)
{
    fn_1_24E0((M777_SPLASHES *)((u8 *)hook - 0x10), mtx);
}

M777_SPLASHES *fn_1_32A4(M777_HOOKOBJ *hook, s16 del)
{
    return fn_1_20F8((M777_SPLASHES *)((u8 *)hook - 0x10), del);
}
#endif

/* ==== the minigame's textures (lbl_1_bss_5C) ==== */

M777_TEXHOLD *lbl_1_bss_5C;

const u32 lbl_1_rodata_258[4] = { 0x9B0012, 0x9B0013, 0x9B0014, 0x9B0015 };

M777_TEXHOLD *fn_1_32AC(M777_TEXHOLD *tex)
{
    lbl_1_bss_5C = tex;
    fn_1_D06C();
    fn_1_D188((u32 *)lbl_1_rodata_258, 4);
    return tex;
}

M777_TEXHOLD *fn_1_32F8(M777_TEXHOLD *tex, s16 del)
{
    if (tex) {
        fn_1_D0EC();
        if (tex) {
            lbl_1_bss_5C = NULL;
        }
        if (del > 0) {
            fn_1_E7E0(tex);
        }
    }
    return tex;
}

/* ==== object factories ==== */

void fn_1_3360(void)
{
    M777_CAMDIR *dir = fn_1_E6E0(sizeof(M777_CAMDIR));
    if (dir) {
        dir = fn_1_388(dir);
    }
}

void fn_1_33A4(void)
{
    void *stage = fn_1_E6E0(0x30);
    void *boats;
    if (stage) {
        stage = fn_1_3D54(stage);
    }
    boats = fn_1_E6E0(0x138);
    if (boats) {
        boats = fn_1_80D8(boats);
    }
}

void fn_1_3410(void)
{
    M777_SPLASHES *sp = fn_1_E6E0(sizeof(M777_SPLASHES));
    if (sp) {
        sp = fn_1_2038(sp);
    }
}

void fn_1_3454(void)
{
    fn_1_507C();
}

M777_TEXHOLD *fn_1_3474(M777_TEXHOLD *tex, s16 del)
{
    if (tex) {
        lbl_1_bss_5C = NULL;
        if (del > 0) {
            fn_1_E7E0(tex);
        }
    }
    return tex;
}

/* ==== the minigame ==== */

M777_GAME *fn_1_34D0(M777_GAME *game)
{
    M777_GAMESYS *sys;
    M777_GAMESYS *p;

    fn_1_1B784(&game->core);
    fn_1_247C8(&game->thread, 0x18000);
    fn_1_13C90(&game->recv);
    game->core.vtbl = lbl_1_data_128;
    game->thread.vtbl = lbl_1_data_128 + 6;
    game->recv.vtbl = lbl_1_data_128 + 10;
    sys = fn_1_E6E0(sizeof(M777_GAMESYS));
    if (sys) {
        p = sys;
        fn_1_13564(p);
        fn_1_18694(&p->objMan);
        p->time = lbl_1_bss_6C - lbl_1_bss_70;
        fn_1_24E70(&p->timer, 0);
        fn_1_32AC(&p->tex);
        p->unk40 = 0;
        p->unk44 = 0;
        fn_1_24F5C(&p->timer, lbl_1_bss_70, 0, 0);
        sys = p;
    }
    game->sys = sys;
    fn_1_13D98(&game->recv, 0);
    fn_1_13D98(&game->recv, 1);
    return game;
}

