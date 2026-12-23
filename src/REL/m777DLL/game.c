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
extern void *lbl_1_data_AC[];
extern void *lbl_1_data_D0[];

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

