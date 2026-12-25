#include "REL/m731DLL.h"
#include "REL/m731DLL_vec.h"
#include "game/mic.h"
#include "game/mg/score.h"

/* m731: an engine REL (see lib.c). The game code below is the minigame itself, eleven files
 * split at the .ctors static inits kept in one C file. Written from the asm, with helpers
 * ported from m702, m727, m756, m777, m779, m781 and m783 where the code is the same. */

static inline void *M731_VecData(M731_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M731_VecFree(M731_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_1393C(data);
}

#define M731_CALLPTMF(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M731_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M731_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))
#define M731_SETSTATE(obj, lbl)      \
    {                                \
        M731_PTMF next = lbl;        \
        (obj)->state = next;         \
    }
#define M731_VDEL(obj, del) ((void *(*)(void *, s16))((M731_LISTENER *)(obj))->vtbl[2])((obj), (del))

void __construct_array(void *block, void *ctor, void *dtor, u32 size, u32 num);
void __destroy_arr(void *block, void *dtor, u32 size, u32 num);

/* The game object list (lib.c). */
extern M731_LINKNODE lbl_1_bss_1AC;

/* ---- types ---- */

/* A handler that calls a member function on an object (registered with an event dispatcher). */
typedef struct M731_PTMFHANDLER_s {
    void **vtbl; /* 0x00 */
    M731_PTMF ptmf; /* 0x04 */
    void *obj; /* 0x10 */
} M731_PTMFHANDLER;

typedef struct M731_BOUND_s {
    M731_PTMF ptmf;
    void *obj;
} M731_BOUND;

/* An eased value: num frames from from to to. */
typedef struct M731_EASE_s {
    s32 max; /* 0x00 */
    s32 count; /* 0x04 */
    float cur; /* 0x08 */
    float from; /* 0x0C */
    float to; /* 0x10 */
} M731_EASE;

/* std::list node and list. */
typedef struct M731_DLNODE_s {
    struct M731_DLNODE_s *prev; /* 0x00 */
    struct M731_DLNODE_s *next; /* 0x04 */
} M731_DLNODE;

typedef struct M731_DLIST_s {
    u32 size; /* 0x00 */
    M731_DLNODE head; /* 0x04 */
} M731_DLIST;

/* Angles: degrees to and from 16-bit binary angles. */
#define M731_DEG2ANG 182.04444444444445
#define M731_ANG2DEG 0.0054931640625

static inline s32 M731_DegToAng(float deg)
{
    return (s32)(M731_DEG2ANG * deg);
}

static inline s32 M731_AngWrap(s32 ang)
{
    return (s32)(u16)(ang - 0x8000) - 0x8000;
}

static inline float M731_AngToDeg(s32 ang)
{
    return M731_ANG2DEG * ang;
}

static inline double M731_Dot(HuVecF *a, HuVecF *b)
{
    return (double)a->z * b->z + ((double)a->x * b->x + (double)a->y * b->y);
}

static inline double M731_Project(HuVecF *a, HuVecF *b, HuVecF *pt, HuVecF *out)
{
    HuVecF d;
    double len2;
    double t;

    PSVECSubtract(b, a, &d);
    len2 = M731_Dot(&d, &d);
    t = (M731_Dot(pt, &d) - M731_Dot(a, &d)) / len2;
    PSVECScale(&d, &d, t);
    PSVECAdd(a, &d, out);
    return t;
}

static inline u8 M731_InUnit(double t)
{
    u8 in = 0;
    if (t >= 0.0 && t <= 1.0) {
        in = 1;
    }
    return in;
}

static inline u8 M731_OnSegment(HuVecF *a, HuVecF *b, HuVecF *pt, HuVecF *out)
{
    return M731_InUnit(M731_Project(a, b, pt, out));
}

/* ---- game types ---- */

typedef struct M731_PARTICLE_s {
    HuVecF pos; /* 0x00 */
    HuVecF vel; /* 0x0C */
    M731_EASE scale; /* 0x18: cur at 0x20 */
} M731_PARTICLE;

typedef struct M731_PNODE_s {
    M731_DLNODE link; /* 0x00 */
    M731_PARTICLE p; /* 0x08 */
} M731_PNODE;

typedef struct M731_EFFECT_s {
    M731_LISTENER base; /* 0x00 */
    M731_HOOKOBJ hook; /* 0x10 */
    M731_DLIST list; /* 0x18 */
} M731_EFFECT;

typedef struct M731_SPLASH_s {
    M731_LISTENER listener; /* 0x00 */
    M731_MODEL model; /* 0x10 */
    u8 pad12[2];
} M731_SPLASH;

typedef struct M731_SPLASHSRC_s {
    M731_LISTENER listener; /* 0x00 */
    M731_MODEL model; /* 0x10 */
    u8 pad12[2];
} M731_SPLASHSRC;

typedef struct M731_HOOKED_s {
    M731_LISTENER listener; /* 0x00 */
    M731_HOOKOBJ hook; /* 0x10 */
} M731_HOOKED;

typedef struct M731_OWNER_s {
    s32 unk0; /* 0x00 */
    void *ptr; /* 0x04 */
} M731_OWNER;

typedef struct M731_GAME_s {
    M731_MGCORE core; /* 0x000 */
    M731_THREAD thread; /* 0x030 */
    M731_GOBJMAN man; /* 0x368 */
    M731_TIMER timer; /* 0x398 */
    u32 pad39C;
} M731_GAME;

typedef struct M731_WALKER_s {
    M731_LINKNODE node; /* 0x00 */
    M731_VECTOR motions; /* 0x08: vector<s16> */
    s32 motion; /* 0x14 */
    M731_MODEL model; /* 0x18 */
    u8 right; /* 0x1A: walks toward +x */
    u8 gone; /* 0x1B: off the stage (free) */
    HuVecF pos; /* 0x1C */
    float speed; /* 0x28 */
    float vy; /* 0x2C */
    float unk30; /* 0x30 */
    u8 pad34[0xC];
    HuVecF rot; /* 0x40 */
    s32 delay; /* 0x4C */
    s32 state; /* 0x50 */
    s32 count; /* 0x54 */
    s32 timer; /* 0x58 */
} M731_WALKER;

typedef struct M731_WALKERS_s {
    M731_LISTENER listener; /* 0x00 */
} M731_WALKERS;

typedef struct M731_FLYER_s {
    M731_LINKNODE node; /* 0x00 */
    M731_VECTOR motions; /* 0x08: vector<s16> */
    s32 motion; /* 0x14 */
    M731_MODEL model; /* 0x18 */
    u8 right; /* 0x1A */
    u8 gone; /* 0x1B */
    HuVecF pos; /* 0x1C */
    float speed; /* 0x28 */
    HuVecF unk2C; /* 0x2C */
    HuVecF unk38; /* 0x38 */
    HuVecF rot; /* 0x40 */
    s32 unk4C; /* 0x4C */
    s32 count; /* 0x50 */
    s32 wait; /* 0x54 */
} M731_FLYER;

typedef struct M731_FLYERS_s {
    M731_LISTENER listener; /* 0x00 */
} M731_FLYERS;

typedef struct M731_DROPPER_s {
    M731_LINKNODE node; /* 0x00 */
    M731_VECTOR motions; /* 0x08: vector<s16> */
    s32 motion; /* 0x14 */
    M731_MODEL model; /* 0x18 */
    u8 thrown; /* 0x1A */
    u8 gone; /* 0x1B */
    s32 state; /* 0x1C */
    HuVecF pos; /* 0x20 */
    HuVecF vel; /* 0x2C */
    u8 pad38[0xC];
    HuVecF rot; /* 0x44 */
    s32 count; /* 0x50 */
    s32 timer; /* 0x54 */
} M731_DROPPER;

typedef struct M731_DROPPERS_s {
    M731_LISTENER listener; /* 0x00 */
} M731_DROPPERS;

typedef struct M731_FAN_s {
    M731_LINKNODE node; /* 0x00 */
    M731_PTMF state; /* 0x08 */
    s32 motion; /* 0x14 */
    M731_MODEL model; /* 0x18 */
    u8 pad1A[6];
    HuVecF pos; /* 0x20 */
    s32 count; /* 0x2C */
    s32 wait; /* 0x30 */
    s32 claps; /* 0x34 */
} M731_FAN;

typedef struct M731_CROWD_s {
    M731_LISTENER listener; /* 0x00 */
    M731_VECTOR motions; /* 0x10: vector<s16> */
    M731_MODEL model; /* 0x1C */
    u8 pad1E[2];
} M731_CROWD;

typedef struct M731_FANPOS_s {
    HuVecF pos[5];
} M731_FANPOS;

typedef struct M731_CAMDIR_s {
    M731_LISTENER listener; /* 0x00 */
    M731_CAMERA cam; /* 0x10 */
    M731_PTMF state; /* 0x34 */
    M731_CAMMOTION mot; /* 0x40 */
    u8 pad5A[2];
    M731_DEBUGCAM dbg; /* 0x5C */
} M731_CAMDIR;

typedef struct M731_CAMPOSES_s {
    M731_CAMQUAT pose[2];
} M731_CAMPOSES;

typedef struct M731_WATER_s {
    M731_LISTENER listener; /* 0x00 */
    M731_MODEL model; /* 0x10 */
    s16 hook; /* 0x12 */
    float sine[4096]; /* 0x14 */
    float height[16][128]; /* 0x4014 */
    u32 phaseA[128]; /* 0x6014 */
    u32 phaseB[16]; /* 0x6214 */
} M731_WATER;

typedef struct M731_MIC_s {
    M731_LISTENER listener; /* 0x00 */
    u32 pads; /* 0x10 */
    s16 ctx; /* 0x14 */
    u8 pad16[2];
    s32 word; /* 0x18: -1 until heard */
} M731_MIC;

typedef struct M731_SHOT_s {
    M731_LINKNODE node; /* 0x00 */
    M731_PTMF state; /* 0x08 */
    u8 alive; /* 0x14 */
    u8 done; /* 0x15 */
    u8 pad16[2];
    HuVecF pos; /* 0x18 */
    HuVecF vel; /* 0x24 */
    HuVecF rot; /* 0x30 */
    s32 count; /* 0x3C */
    float scale; /* 0x40 */
    M731_MODEL model; /* 0x44 */
    u8 pad46[2];
} M731_SHOT;

struct M731_SHOTS_s {
    M731_LISTENER listener; /* 0x00 */
    M731_MODEL model; /* 0x10 */
    u8 pad12[2];
};

typedef struct M731_SHOTS_s M731_SHOTS;

typedef struct M731_CALLER_s {
    M731_LINKNODE node; /* 0x00 */
    M731_PLAYER player; /* 0x08 */
    M731_PTMF state; /* 0x0C */
    s32 motion; /* 0x18 */
    HuVecF pos; /* 0x1C */
    M731_MODEL chr; /* 0x28 */
    M731_MODEL mic; /* 0x2A */
    s32 timer; /* 0x2C: computer's wait */
    s32 frame; /* 0x30 */
    u8 calling; /* 0x34 */
    u8 pad35[3];
    M731_VECTOR motions; /* 0x38: vector<s16> */
} M731_CALLER;

typedef struct M731_DODGER_s {
    M731_LINKNODE node; /* 0x00 */
    M731_PTMF state; /* 0x08 */
    s32 playerNo; /* 0x14 */
    s32 charNo; /* 0x18 */
    s32 slot; /* 0x1C */
    s32 padNo; /* 0x20: -1 for the computer */
    s32 motion; /* 0x24 */
    s32 comDif; /* 0x28 */
    u8 pad2C[0xC];
    HuVecF rot; /* 0x38 */
    float pitch; /* 0x44: rot.x it leans to */
    float yaw; /* 0x48: rot.y it turns to */
    float unk4C; /* 0x4C */
    float stick; /* 0x50: stick strength */
    s32 unk54; /* 0x54 */
    M731_MODEL model; /* 0x58 */
    u8 out; /* 0x5A: knocked out */
    u8 pad5B;
    s32 comMode; /* 0x5C: 0 hold, 1 roam, 2 dodge, 3 dodge and roam */
    s32 comTimer; /* 0x60 */
    HuVecF comTarget; /* 0x64 */
    s32 frame; /* 0x70 */
    HuVecF step; /* 0x74 */
    HuVecF pos; /* 0x80 */
    HuVecF prev; /* 0x8C */
    HuVecF delta; /* 0x98 */
    u8 hidden; /* 0xA4 */
    u8 padA5[3];
    s32 vibrate; /* 0xA8 */
    M731_VECTOR motions; /* 0xAC: vector<s16> */
} M731_DODGER;

typedef struct M731_SLOTPOS_s {
    HuVecF pos[3];
} M731_SLOTPOS;

typedef struct M731_GLIDER_s {
    M731_LINKNODE node; /* 0x00 */
    M731_VECTOR motions; /* 0x08: vector<s16> */
    s32 motion; /* 0x14 */
    M731_MODEL model; /* 0x18 */
    u8 right; /* 0x1A: going toward +x */
    u8 gone; /* 0x1B */
    HuVecF pos; /* 0x1C */
    float speed; /* 0x28 */
    float unk2C; /* 0x2C */
    float unk30; /* 0x30 */
    float unk34; /* 0x34 */
    float bob; /* 0x38 */
    float unk3C; /* 0x3C */
    HuVecF rot; /* 0x40 */
    s32 unk4C; /* 0x4C */
    s32 count; /* 0x50 */
    s32 timer; /* 0x54: bob cycle */
} M731_GLIDER;

typedef struct M731_GLIDERS_s {
    M731_LISTENER listener; /* 0x00 */
} M731_GLIDERS;

/* ---- prototypes ---- */
float fn_1_0(float a, float b);
float fn_1_B8(float a, float b, float max);
double fn_1_21C(HuVecF *a, HuVecF *b);
double fn_1_24C(HuVecF *a, HuVecF *b, HuVecF *pt, HuVecF *out);
u8 fn_1_39C(HuVecF *a, HuVecF *b, HuVecF *pt, HuVecF *out);
double fn_1_58C(HuVecF *a, HuVecF *b, HuVecF *pt, HuVecF *out);
void fn_1_9F0(HuVecF *pos, s32 count);
M731_EFFECT *fn_1_A78(M731_EFFECT *effect);
M731_DLIST *fn_1_B58(M731_DLIST *list, s16 del);
M731_DLIST *fn_1_BF0(M731_DLIST *list, s16 del);
M731_EFFECT *fn_1_C80(M731_EFFECT *effect, s16 del);
void fn_1_D9C(M731_EFFECT *effect, HuVecF *pos, s32 count);
void fn_1_E28(M731_EFFECT *effect);
void fn_1_EEC(M731_EFFECT *effect, Mtx view);
void fn_1_FAC(M731_EFFECT *effect);
void fn_1_1120(M731_EFFECT *effect);
M731_PARTICLE *fn_1_114C(M731_PARTICLE *p, HuVecF *pos);
u8 fn_1_1358(M731_PARTICLE *p);
void fn_1_150C(M731_PARTICLE *p, Mtx view, Mtx inv);
void fn_1_15BC(HuVecF *pos);
M731_MODEL *fn_1_16EC(M731_MODEL *model, s16 del);
void fn_1_174C(void);
M731_SPLASH *fn_1_18D8(M731_SPLASH *splash, s16 del);
void fn_1_1960(M731_SPLASH *splash);
M731_SPLASHSRC *fn_1_19CC(M731_SPLASHSRC *src, s16 del);
void fn_1_1A6C(M731_SPLASHSRC *src);
M731_DLIST *fn_1_1A70(M731_DLIST *list, s16 del);
M731_DLNODE **fn_1_1AF8(M731_DLNODE **result, M731_DLIST *list, M731_DLNODE **first, M731_DLNODE **last);
M731_DLNODE **fn_1_1BD4(M731_DLNODE **result, M731_DLIST *list, M731_DLNODE **pos);
M731_DLNODE **fn_1_1C5C(M731_DLNODE **result, M731_DLIST *list, M731_DLNODE **pos, M731_PARTICLE *value);
M731_DLIST *fn_1_1E50(M731_DLIST *list);
void fn_1_1E84(void);
M731_HOOKED *fn_1_1ED8(M731_HOOKED *obj, s16 del);
void *fn_1_1F58(void *obj, s16 del);
void *fn_1_1FB4(void *obj, s16 del);
void fn_1_2010(M731_EASE *ease, float to, s32 num);
void fn_1_2054(M731_EASE *ease, float from, float to, s32 num);
float fn_1_2088(M731_EASE *ease);
s32 fn_1_2168(s32 n);
double fn_1_21B4(double v);
float fn_1_21C8(float speed);
M731_OWNER *fn_1_221C(M731_OWNER *owner, s16 del);
M731_MODEL *fn_1_22B4(M731_MODEL *model, s16 del);
M731_HOOKED *fn_1_230C(M731_HOOKOBJ *hook, s16 del);
void fn_1_2314(M731_HOOKOBJ *hook, Mtx view);
M731_EFFECT *fn_1_231C(M731_HOOKOBJ *hook, s16 del);
M731_GAME *fn_1_2324(M731_GAME *game);
M731_GAME *fn_1_2398(M731_GAME *game, s16 del);
void fn_1_2430(M731_GAME *game);
void fn_1_263C(M731_GAME *game);
void fn_1_267C(M731_GAME *game);
void fn_1_2798(M731_GAME *game);
u8 fn_1_2850(M731_GAME *game);
void fn_1_28AC(M731_GAME *game);
void fn_1_28DC(void);
void fn_1_2958(M731_THREAD *thread);
M731_GAME *fn_1_2960(M731_THREAD *thread, s16 del);
M731_WALKERS *fn_1_2968(M731_WALKERS *ws);
M731_WALKERS *fn_1_2A2C(M731_WALKERS *ws, s16 del);
void fn_1_2ACC(M731_WALKERS *ws);
void fn_1_2AEC(M731_WALKERS *ws, s32 ch);
M731_WALKER *fn_1_2B14(M731_WALKER *w);
M731_VECTOR *fn_1_2C68(M731_VECTOR *vec, s16 del);
M731_VECTOR *fn_1_2CFC(M731_VECTOR *vec, s16 del);
M731_WALKER *fn_1_2D88(M731_WALKER *w, s16 del);
s16 fn_1_2E68(M731_WALKER *w, u32 dataNum);
void fn_1_2F00(void);
void fn_1_3020(void);
void fn_1_3078(M731_WALKER *w);
void fn_1_30A0(M731_WALKER *w);
void fn_1_30C8(M731_WALKER *w);
u8 fn_1_30F0(HuVecF *at, HuVecF *out);
s32 fn_1_31F8(void);
u8 fn_1_326C(void);
void fn_1_33A0(M731_WALKER *w, u8 right, s32 i, float y);
void fn_1_3544(M731_WALKER *w);
void fn_1_35AC(HuVecF *pos);
void fn_1_35D8(M731_WALKER *w);
void fn_1_39F4(M731_WALKER *w, s32 motion, u8 once);
void fn_1_3AB0(M731_WALKER *w);
void *fn_1_3E68(void *obj, s16 del);
M731_LISTENER *fn_1_3EC4(M731_LISTENER *listener, s16 del);
M731_LINKNODE *fn_1_3F30(M731_LINKNODE *node, s16 del);
void fn_1_3F88(M731_LISTENER *listener);
M731_VECTOR *fn_1_3F8C(M731_VECTOR *vec, s16 del);
M731_LINKNODE *fn_1_4010(M731_LINKNODE *node, s16 del);
s16 *fn_1_4068(M731_VECTOR *vec, u32 i);
void fn_1_4490(M731_VECTOR *vec, u32 num);
void fn_1_45B8(void);
float fn_1_4674(float sec);
M731_LINKNODE *fn_1_4688(M731_LINKNODE *node, s16 del);
void fn_1_46E0(M731_LINKNODE *head, void (*func)(M731_WALKER *));
void fn_1_4740(M731_LINKNODE *it, M731_LINKNODE *end, void (*func)(M731_WALKER *));
M731_FLYERS *fn_1_47A0(M731_FLYERS *fs);
M731_FLYERS *fn_1_4850(M731_FLYERS *fs, s16 del);
void fn_1_48F0(M731_FLYERS *fs);
void fn_1_4910(M731_FLYERS *fs, s32 ch);
M731_FLYER *fn_1_4938(M731_FLYER *f);
M731_FLYER *fn_1_4AF0(M731_FLYER *f, s16 del);
s16 fn_1_4BD0(M731_FLYER *f, u32 dataNum);
void fn_1_4C68(void);
void fn_1_4D88(void);
void fn_1_4DB8(M731_FLYER *f);
u8 fn_1_4DE0(HuVecF *at, HuVecF *out);
void fn_1_4F2C(M731_FLYER *f);
void fn_1_4F88(M731_FLYER *f, s32 motion, u8 once);
u8 fn_1_5044(void);
void fn_1_50C0(M731_FLYER *f);
void fn_1_51FC(M731_FLYER *f);
void *fn_1_54A8(void *obj, s16 del);
M731_LINKNODE *fn_1_5504(M731_LINKNODE *node, s16 del);
void fn_1_555C(void);
M731_LINKNODE *fn_1_5614(M731_LINKNODE *node, s16 del);
void fn_1_566C(M731_LINKNODE *head, void (*func)(M731_FLYER *));
void fn_1_56CC(M731_LINKNODE *it, M731_LINKNODE *end, void (*func)(M731_FLYER *));
M731_DROPPERS *fn_1_572C(M731_DROPPERS *ds);
M731_DROPPERS *fn_1_57DC(M731_DROPPERS *ds, s16 del);
void fn_1_587C(M731_DROPPERS *ds);
void fn_1_589C(M731_DROPPERS *ds, s32 ch);
M731_DROPPER *fn_1_58C4(M731_DROPPER *d);
M731_DROPPER *fn_1_5A04(M731_DROPPER *d, s16 del);
s16 fn_1_5AE4(M731_DROPPER *d, u32 dataNum);
void fn_1_5B7C(void);
void fn_1_5C9C(void);
void fn_1_5CCC(M731_DROPPER *d);
void fn_1_5CF4(M731_DROPPER *d);
void fn_1_5D34(M731_DROPPER *d, s32 motion, u8 once);
u8 fn_1_5DF0(void);
void fn_1_5E6C(M731_DROPPER *d);
void fn_1_5FA4(M731_DROPPER *d);
void *fn_1_659C(void *obj, s16 del);
M731_LINKNODE *fn_1_65F8(M731_LINKNODE *node, s16 del);
void fn_1_6650(void);
M731_LINKNODE *fn_1_66DC(M731_LINKNODE *node, s16 del);
void fn_1_6734(M731_LINKNODE *head, void (*func)(M731_DROPPER *));
void fn_1_6794(M731_LINKNODE *it, M731_LINKNODE *end, void (*func)(M731_DROPPER *));
M731_CROWD *fn_1_67F4(M731_CROWD *crowd);
s16 fn_1_6958(M731_CROWD *crowd, u32 dataNum);
M731_CROWD *fn_1_69F0(M731_CROWD *crowd, s16 del);
void fn_1_6B10(M731_CROWD *crowd);
void fn_1_6B30(M731_CROWD *crowd, s32 ch);
M731_FAN *fn_1_6B58(M731_FAN *fan, M731_MODEL *src, HuVecF *pos);
M731_LINKNODE *fn_1_6CE0(M731_LINKNODE *node, s16 del);
M731_FAN *fn_1_6D38(M731_FAN *fan, s16 del);
void fn_1_6DBC(void);
void fn_1_6E20(void);
void fn_1_6F0C(void);
void fn_1_6F3C(M731_FAN *fan);
void fn_1_6F88(M731_FAN *fan);
void fn_1_7038(M731_FAN *fan, s32 motion, u8 once);
void fn_1_711C(M731_FAN *fan);
void fn_1_7228(M731_FAN *fan);
void fn_1_7344(M731_FAN *fan);
void fn_1_74C0(M731_FAN *fan);
void fn_1_7590(void);
M731_LINKNODE *fn_1_75E8(M731_LINKNODE *node, s16 del);
void *fn_1_7640(void *obj, s16 del);
void fn_1_769C(M731_LINKNODE *head, void (*func)(M731_FAN *));
void fn_1_76FC(M731_LINKNODE *it, M731_LINKNODE *end, void (*func)(M731_FAN *));
void ObjectSetup(void);
void fn_1_77BC(void);
M731_CAMDIR *fn_1_783C(M731_CAMDIR *dir);
M731_CAMDIR *fn_1_7954(M731_CAMDIR *dir, s16 del);
void fn_1_79FC(M731_CAMDIR *dir, s32 ch);
void fn_1_7B20(M731_CAMDIR *dir);
void fn_1_7B74(M731_CAMDIR *dir);
void fn_1_7B78(M731_CAMDIR *dir);
void fn_1_7BE4(M731_CAMDIR *dir);
void fn_1_7C70(M731_CAMDIR *dir);
void fn_1_7C74(M731_CAMDIR *dir);
void *fn_1_7CC4(void *obj, s16 del);
M731_WATER *fn_1_7D20(M731_WATER *water);
M731_WATER *fn_1_7E74(M731_WATER *water, s16 del);
void fn_1_7F3C(M731_WATER *water);
void fn_1_8074(M731_WATER *water, s32 ch);
void fn_1_809C(M731_WATER *water);
void fn_1_81FC(HU3D_MODEL *model, Mtx *mtx);
void fn_1_8244(M731_WATER *water, Mtx *mtx);
void fn_1_8274(M731_WATER *water, Mtx *mtx);
void *fn_1_8624(void *obj, s16 del);
M731_MIC *fn_1_8680(M731_MIC *mic, s32 padNo, u32 pads);
M731_MIC *fn_1_874C(M731_MIC *mic, s16 del);
void fn_1_87CC(M731_MIC *mic);
void fn_1_880C(M731_MIC *mic);
s32 fn_1_8830(M731_MIC *mic);
void fn_1_8838(M731_MIC *mic);
void fn_1_8844(HUMC_RESPONSE *resp);
void *fn_1_88A8(void *obj, s16 del);
M731_SHOTS *fn_1_8904(M731_SHOTS *shots);
M731_SHOTS *fn_1_89C0(M731_SHOTS *shots, s16 del);
void fn_1_8A84(M731_SHOTS *shots, HuVecF *pos, HuVecF *vel);
void fn_1_8AE4(M731_SHOTS *shots);
void fn_1_8B04(M731_SHOTS *shots, s32 ch);
M731_SHOT *fn_1_8B2C(M731_SHOT *shot, M731_MODEL *src, HuVecF *pos, HuVecF *vel);
M731_LINKNODE *fn_1_8C90(M731_LINKNODE *node, s16 del);
void fn_1_8CE8(void);
void fn_1_8DD4(void);
u8 fn_1_8E04(HuVecF *at, HuVecF *out);
void fn_1_8F00(HuVecF *pos);
void fn_1_91E8(M731_SHOT *shot);
void fn_1_928C(M731_SHOT *shot);
void fn_1_92D8(M731_SHOT *shot);
void fn_1_9518(M731_SHOT *shot);
void fn_1_9564(M731_SHOT *shot);
void fn_1_9570(M731_SHOTS *shots);
void *fn_1_9574(void *obj, s16 del);
void fn_1_95D0(M731_LINKNODE *head, void (*func)(M731_SHOT *));
void fn_1_9630(M731_LINKNODE *it, M731_LINKNODE *end, void (*func)(M731_SHOT *));
void fn_1_9690(void);
M731_LINKNODE *fn_1_96E8(M731_LINKNODE *node, s16 del);
void fn_1_9740(void);
M731_CALLER *fn_1_97E4(M731_CALLER *caller, s32 playerNo);
M731_CALLER *fn_1_9AB4(M731_CALLER *caller, s16 del);
s16 fn_1_9BB8(M731_CALLER *caller, u32 dataNum);
void fn_1_9C38(void);
void fn_1_9C7C(M731_CALLER *caller);
void fn_1_9CA4(void);
void fn_1_9D28(M731_CALLER *caller);
void fn_1_9DC4(M731_CALLER *caller);
void fn_1_9DF4(M731_CALLER *caller);
void fn_1_9E40(u8 win);
void fn_1_9ECC(M731_CALLER *caller);
void fn_1_9F10(M731_CALLER *caller);
void fn_1_9F54(M731_CALLER *caller);
void fn_1_9F84(M731_CALLER *caller);
void fn_1_9FB4(M731_CALLER *caller);
void fn_1_A00C(M731_CALLER *caller);
void fn_1_A07C(M731_CALLER *caller, s32 motion, u8 once);
void fn_1_A134(M731_CALLER *caller);
void fn_1_A234(M731_CALLER *caller);
void fn_1_A43C(M731_CALLER *caller);
s32 fn_1_A61C(M731_CALLER *caller);
M731_LINKNODE *fn_1_A83C(M731_LINKNODE *node, s16 del);
void fn_1_A894(void);
M731_LINKNODE *fn_1_A950(M731_LINKNODE *node, s16 del);
void fn_1_A9A8(M731_LINKNODE *list, void (*func)(M731_CALLER *));
void fn_1_AA08(M731_LINKNODE *it, M731_LINKNODE *end, void (*func)(M731_CALLER *));
void fn_1_AA68(HuVecF *out, s32 slot);
void fn_1_AB38(void);
M731_DODGER *fn_1_ABDC(M731_DODGER *d, s32 playerNo, s32 slot);
M731_DODGER *fn_1_AFCC(M731_DODGER *d, s16 del);
s16 fn_1_B0AC(M731_DODGER *d, u32 dataNum);
void fn_1_B128(void);
void fn_1_B1D4(M731_DODGER *d);
void fn_1_B1FC(M731_DODGER *d);
u8 fn_1_B254(void);
u8 fn_1_B2D8(void);
void fn_1_B364(void);
u8 fn_1_B404(HuVecF *out);
void fn_1_B4C0(M731_DODGER *d);
void fn_1_B4C4(M731_DODGER *d);
void fn_1_B628(M731_DODGER *d);
void fn_1_B6A4(void);
void fn_1_B71C(HuVecF *at, float radius);
void fn_1_B824(M731_DODGER *d);
void fn_1_B894(M731_DODGER *d);
void fn_1_B938(M731_DODGER *d);
void fn_1_B9B8(M731_DODGER *d);
void fn_1_BA3C(M731_DODGER *d);
void fn_1_BDE0(M731_DODGER *d);
void fn_1_BE84(M731_DODGER *d, s32 motion, u8 once);
void fn_1_BF40(M731_DODGER *d);
void fn_1_C020(M731_DODGER *d);
void fn_1_C230(M731_DODGER *d);
void fn_1_C2C8(M731_DODGER *d);
void fn_1_C5B8(M731_DODGER *d);
u8 fn_1_C5F4(M731_DODGER *d, HuVecF *stick);
void fn_1_C808(M731_DODGER *d, HuVecF *stick);
void fn_1_C91C(M731_DODGER *d);
u8 fn_1_CA10(s32 cur, HuVecF *from, HuVecF *cand, HuVecF *best);
s32 fn_1_CB00(M731_DODGER *d, HuVecF *out);
u8 fn_1_CD58(M731_DODGER *d, HuVecF *dir);
void fn_1_D5DC(M731_DODGER *d, HuVecF *dir);
M731_LINKNODE *fn_1_D818(M731_LINKNODE *node, s16 del);
void fn_1_D870(void);
M731_LINKNODE *fn_1_D92C(M731_LINKNODE *node, s16 del);
void fn_1_D984(M731_LINKNODE *list, void (*func)(M731_DODGER *));
void fn_1_D9E4(M731_LINKNODE *it, M731_LINKNODE *end, void (*func)(M731_DODGER *));
M731_GLIDERS *fn_1_DA44(M731_GLIDERS *gs);
M731_GLIDERS *fn_1_DB08(M731_GLIDERS *gs, s16 del);
void fn_1_DBA8(M731_GLIDERS *gs);
void fn_1_DBC8(M731_GLIDERS *gs, s32 ch);
M731_GLIDER *fn_1_DBF0(M731_GLIDER *g);
M731_GLIDER *fn_1_DD2C(M731_GLIDER *g, s16 del);
s16 fn_1_DE0C(M731_GLIDER *g, u32 dataNum);
void fn_1_DEA4(void);
void fn_1_DFC4(void);
void fn_1_E01C(HuVecF *p);
void fn_1_E320(M731_GLIDER *g);
void fn_1_E348(M731_GLIDER *g);
void fn_1_E370(M731_GLIDER *g);
void fn_1_E398(M731_GLIDER *g);
void fn_1_E400(M731_GLIDER *g);
void fn_1_E440(M731_GLIDER *g);
void fn_1_E940(M731_GLIDER *g, s32 motion, u8 once);
u8 fn_1_E9FC(HuVecF *at, HuVecF *out);
s32 fn_1_EB2C(void);
u8 fn_1_EBA0(void);
void fn_1_EC88(M731_GLIDER *g, s32 i);
void fn_1_EE60(M731_GLIDER *g);
void *fn_1_F110(void *obj, s16 del);
M731_LINKNODE *fn_1_F16C(M731_LINKNODE *node, s16 del);
void fn_1_F1C4(void);
M731_LINKNODE *fn_1_F280(M731_LINKNODE *node, s16 del);
void fn_1_F2D8(M731_LINKNODE *list, void (*func)(M731_GLIDER *));
void fn_1_F338(M731_LINKNODE *it, M731_LINKNODE *end, void (*func)(M731_GLIDER *));

/* ---- part 1: angle and segment helpers, the spark effect, the splash model (0-1ED8) ---- */

float fn_1_0(float a, float b)
{
    s32 angA = M731_DegToAng(a);
    s32 angB = M731_DegToAng(b);
    s32 diff = M731_AngWrap(angA - angB);
    return M731_AngToDeg(diff);
}

float fn_1_B8(float a, float b, float max)
{
    s32 angA = M731_DegToAng(a);
    s32 angB = M731_DegToAng(b);
    float diff = M731_AngToDeg(M731_AngWrap(angA - angB));
    float out;
    if (diff < -max) {
        out = -max;
    } else if (diff > max) {
        out = max;
    } else {
        out = diff;
    }
    return out;
}

double fn_1_21C(HuVecF *a, HuVecF *b)
{
    return (double)a->z * b->z + ((double)a->x * b->x + (double)a->y * b->y);
}

/* Projects pt onto the line from a through b: out is the foot, the result how far along. */
double fn_1_24C(HuVecF *a, HuVecF *b, HuVecF *pt, HuVecF *out)
{
    HuVecF d;
    double len2;
    double t;

    PSVECSubtract(b, a, &d);
    len2 = M731_Dot(&d, &d);
    t = (M731_Dot(pt, &d) - M731_Dot(a, &d)) / len2;
    PSVECScale(&d, &d, t);
    PSVECAdd(a, &d, out);
    return t;
}

/* TRUE if pt projects onto the segment a-b (the foot in out). */
u8 fn_1_39C(HuVecF *a, HuVecF *b, HuVecF *pt, HuVecF *out)
{
    return M731_InUnit(M731_Project(a, b, pt, out));
}

/* Distance from pt to the segment a-b when it projects onto it, else -1. */
double fn_1_58C(HuVecF *a, HuVecF *b, HuVecF *pt, HuVecF *out)
{
    if (M731_OnSegment(a, b, pt, out)) {
        float dx = pt->x - out->x;
        float dy = pt->y - out->y;
        float dz = pt->z - out->z;
        return sqrt((double)dz * dz + ((double)dx * dx + (double)dy * dy));
    }
    return -1.0;
}

/* effect.cpp: sparks that fly out from a point and shrink away. */



M731_EFFECT *lbl_1_bss_14;

extern void *lbl_1_data_20[];
extern void *lbl_1_data_44[];
extern char lbl_1_data_64[];

M731_EFFECT *fn_1_A78(M731_EFFECT *effect);
void fn_1_D9C(M731_EFFECT *effect, HuVecF *pos, s32 count);
M731_DLNODE **fn_1_1AF8(M731_DLNODE **result, M731_DLIST *list, M731_DLNODE **first, M731_DLNODE **last);
M731_DLNODE **fn_1_1BD4(M731_DLNODE **result, M731_DLIST *list, M731_DLNODE **pos);
M731_DLNODE **fn_1_1C5C(M731_DLNODE **result, M731_DLIST *list, M731_DLNODE **pos, M731_PARTICLE *value);
M731_DLIST *fn_1_1E50(M731_DLIST *list);
M731_PARTICLE *fn_1_114C(M731_PARTICLE *p, HuVecF *pos);
u8 fn_1_1358(M731_PARTICLE *p);
void fn_1_150C(M731_PARTICLE *p, Mtx view, Mtx inv);
void fn_1_FAC(M731_EFFECT *effect);
void fn_1_1120(M731_EFFECT *effect);
void fn_1_2010(M731_EASE *ease, float to, s32 num);
void fn_1_2054(M731_EASE *ease, float from, float to, s32 num);
float fn_1_2088(M731_EASE *ease);
s32 fn_1_2168(s32 n);
double fn_1_21B4(double v);
float fn_1_21C8(float speed);

static inline M731_EFFECT *M731_EffectInit(M731_EFFECT *effect)
{
    M731_DLNODE *first;
    M731_DLNODE *last;
    M731_DLNODE *result;

    lbl_1_bss_14 = effect;
    fn_1_1C5C8(&effect->base, 1);
    fn_1_1EB5C(&effect->hook);
    effect->base.vtbl = lbl_1_data_44;
    effect->hook.vtbl = lbl_1_data_44 + 4;
    effect->base.vtbl = lbl_1_data_20;
    effect->hook.vtbl = lbl_1_data_20 + 4;
    fn_1_1E50(&effect->list);
    fn_1_20DF4(&effect->hook.model, 5);
    last = &effect->list.head;
    first = effect->list.head.next;
    fn_1_1AF8(&result, &effect->list, &first, &last);
    return effect;
}

/* Throws out up to count sparks at pos (makes the effect the first time). */
void fn_1_9F0(HuVecF *pos, s32 count)
{
    M731_EFFECT *effect = lbl_1_bss_14;

    if (effect == NULL) {
        M731_EFFECT *made = fn_1_1383C(sizeof(M731_EFFECT));
        if (made) {
            made = fn_1_A78(made);
        }
        effect = made;
    }
    fn_1_D9C(effect, pos, count);
}

M731_EFFECT *fn_1_A78(M731_EFFECT *effect)
{
    return M731_EffectInit(effect);
}

M731_DLIST *fn_1_B58(M731_DLIST *list, s16 del)
{
    M731_DLNODE *first;
    M731_DLNODE *last;
    M731_DLNODE *result;

    if (list) {
        if (list && list) {
            last = &list->head;
            first = list->head.next;
            fn_1_1AF8(&result, list, &first, &last);
        }
        if (del > 0) {
            fn_1_1393C(list);
        }
    }
    return list;
}

M731_DLIST *fn_1_BF0(M731_DLIST *list, s16 del)
{
    M731_DLNODE *first;
    M731_DLNODE *last;
    M731_DLNODE *result;

    if (list) {
        if (list) {
            last = &list->head;
            first = list->head.next;
            fn_1_1AF8(&result, list, &first, &last);
        }
        if (del > 0) {
            fn_1_1393C(list);
        }
    }
    return list;
}

M731_EFFECT *fn_1_C80(M731_EFFECT *effect, s16 del)
{
    M731_DLNODE *first;
    M731_DLNODE *last;
    M731_DLNODE *result;

    if (effect) {
        effect->base.vtbl = lbl_1_data_20;
        effect->hook.vtbl = lbl_1_data_20 + 4;
        if (&effect->list && &effect->list && &effect->list) {
            last = &effect->list.head;
            first = effect->list.head.next;
            fn_1_1AF8(&result, &effect->list, &first, &last);
        }
        if (effect) {
            effect->base.vtbl = lbl_1_data_44;
            effect->hook.vtbl = lbl_1_data_44 + 4;
            fn_1_1EBB0(&effect->hook, 0);
            fn_1_1C6A4(&effect->base, 0);
        }
        if (effect) {
            lbl_1_bss_14 = NULL;
        }
        if (del > 0) {
            fn_1_1393C(effect);
        }
    }
    return effect;
}

/* Adds 1 to count sparks at pos. */
void fn_1_D9C(M731_EFFECT *effect, HuVecF *pos, s32 count)
{
    s32 num = fn_1_2409C(count + 1);
    M731_PARTICLE p;
    M731_DLNODE *where;
    M731_DLNODE *result;
    s32 i;

    for (i = 0; i < num; i++) {
        fn_1_114C(&p, pos);
        where = &effect->list.head;
        fn_1_1C5C(&result, &effect->list, &where, &p);
    }
}

/* Moves the sparks; drops each one once it has fallen. */
void fn_1_E28(M731_EFFECT *effect)
{
    M731_DLNODE *it;
    M731_DLNODE *pos;
    M731_DLNODE *result;

    if (effect->list.size == 0) {
        return;
    }
    it = effect->list.head.next;
    while (it != &effect->list.head) {
        if (fn_1_1358(&((M731_PNODE *)it)->p)) {
            pos = it;
            fn_1_1BD4(&result, &effect->list, &pos);
            it = result;
        } else {
            it = it->next;
        }
    }
}

/* Draws every spark, facing the camera. */
void fn_1_EEC(M731_EFFECT *effect, Mtx view)
{
    Mtx inv;
    M731_DLNODE *it;
    M731_DLNODE *end;

    if (effect->list.size == 0) {
        return;
    }
    fn_1_FAC(effect);
    PSMTXTranspose(view, inv);
    it = effect->list.head.next;
    end = &effect->list.head;
    while (it != end) {
        fn_1_150C(&((M731_PNODE *)it)->p, view, inv);
        fn_1_1120(effect);
        it = it->next;
    }
}

static const u32 lbl_1_rodata_60[] = { GX_VA_POS, GX_INDEX8, GX_VA_CLR0, GX_INDEX8, GX_VA_NULL, 0 };
static const GXVtxAttrFmtList lbl_1_rodata_78[] = {
    { GX_VA_POS, GX_POS_XYZ, GX_S16, 6 },
    { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA4, 0 },
    { GX_VA_NULL, 0, 0, 0 },
};
/* Spark vertices: s16 with 6 fraction bits. */
static const s16 lbl_1_rodata_C0[32] ATTRIBUTE_ALIGN(32) = {
    0, 0, 16384, 8247, 55, 8192, 16384, 55, -8192, 8393, 0, -16384,
    -7991, 201, -8192, -16384, 201, 8192, -8137, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
};
static const u8 lbl_1_rodata_100[32] ATTRIBUTE_ALIGN(32) = { 0, 0, 0, 0x0F };
static const u8 lbl_1_rodata_120[32] ATTRIBUTE_ALIGN(32) = {
    0xA0, 0x00, 0x0E, 0x00, 0x00, 0x01, 0x01, 0x02, 0x01, 0x03, 0x01, 0x04, 0x01, 0x05, 0x01, 0x06,
    0x01, 0x07, 0x01, 0x08, 0x01, 0x09, 0x01, 0x0A, 0x01, 0x0B, 0x01, 0x0C, 0x01, 0x01, 0x01, 0x00,
};

/* GX state for the sparks: vertex colours, blended, no textures. */
void fn_1_FAC(M731_EFFECT *effect)
{
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ONE);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, 3, GX_FALSE);
    GXSetAlphaCompare(4, 0, 0, 3, 0xFF);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)lbl_1_rodata_60);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)lbl_1_rodata_78);
    GXSetArray(GX_VA_POS, (void *)lbl_1_rodata_C0, 3);
    GXSetArray(GX_VA_CLR0, (void *)lbl_1_rodata_100, 2);
}

void fn_1_1120(M731_EFFECT *effect)
{
    GXCallDisplayList((void *)lbl_1_rodata_120, 0x20);
}

/* A new spark at pos: a random size that shrinks to nothing in a tenth of a second, and a
 * random direction and speed. */
M731_PARTICLE *fn_1_114C(M731_PARTICLE *p, HuVecF *pos)
{
    HuVecF dir;
    Mtx rot;
    float size;
    float speed;

    p->pos = *pos;
    fn_1_2010(&p->scale, 0.0f, 0);
    size = 100.0f * fn_1_24158(0.02f, 0.08f);
    fn_1_2054(&p->scale, 0.0f, size, fn_1_2208(0.1));
    dir.x = 1.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    PSMTXRotRad(rot, 'y', fn_1_24120(6.2831855f));
    PSMTXMultVecSR(rot, &dir, &dir);
    PSMTXRotRad(rot, 'x', fn_1_24120(6.2831855f));
    PSMTXMultVecSR(rot, &dir, &dir);
    speed = fn_1_21C8(fn_1_24158(0.5f, 1.0f));
    PSVECScale(&dir, &p->vel, speed);
    PSVECScale(&dir, &dir, 40.0f);
    PSVECAdd(&dir, &p->pos, &p->pos);
    return p;
}

/* Moves a spark (gravity, a random tilt, half the speed each frame); TRUE once its size has
 * run out. */
u8 fn_1_1358(M731_PARTICLE *p)
{
    HuVecF g = { 0.0f, 0.0f, 0.0f };
    Mtx rot;

    g.y = fn_1_21C8(fn_1_24158(1.6f, 2.4f));
    PSMTXRotRad(rot, 'x', fn_1_24120(fn_1_21B4(0.3)));
    PSMTXMultVecSR(rot, &g, &g);
    PSMTXRotRad(rot, 'y', fn_1_24120(fn_1_2168(2)));
    PSMTXMultVecSR(rot, &g, &g);
    PSVECAdd(&g, &p->vel, &p->vel);
    PSVECScale(&p->vel, &p->vel, 0.5f);
    PSVECAdd(&p->vel, &p->pos, &p->pos);
    fn_1_2088(&p->scale);
    return p->pos.y >= 850.0;
}

/* Loads the spark's matrix: at its place, facing the camera, at its size. */
void fn_1_150C(M731_PARTICLE *p, Mtx view, Mtx inv)
{
    Mtx m;
    Mtx scale;
    float s = p->scale.cur;

    PSMTXTransApply(inv, m, p->pos.x, p->pos.y, p->pos.z);
    PSMTXScale(scale, s, s, s);
    PSMTXConcat(m, scale, m);
    PSMTXConcat(view, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
}

/* A splash model played once where something lands (0x14). */

/* The splash model the others are copied from (lbl_1_bss_10). */

M731_SPLASHSRC *lbl_1_bss_10;

extern void *lbl_1_data_0[];
extern void *lbl_1_data_10[];

static inline M731_SPLASHSRC *M731_SplashSrc(void)
{
    M731_SPLASHSRC *src = lbl_1_bss_10;

    if (src == NULL) {
        src = fn_1_1383C(sizeof(M731_SPLASHSRC));
        if (src) {
            lbl_1_bss_10 = src;
            fn_1_1C5C8(&src->listener, 1);
            fn_1_205B4(&src->model, 0x6D0014);
            src->listener.vtbl = lbl_1_data_10;
            fn_1_20A60(&src->model, 1);
        }
    }
    return src;
}

/* Plays a splash at pos. */
void fn_1_15BC(HuVecF *pos)
{
    M731_SPLASH *splash;

    M731_SplashSrc();
    splash = fn_1_1383C(sizeof(M731_SPLASH));
    if (splash) {
        fn_1_1C5C8(&splash->listener, 1);
        fn_1_208B4(&splash->model, &lbl_1_bss_10->model);
        splash->listener.vtbl = lbl_1_data_0;
        fn_1_20A98(&splash->model, 1);
        fn_1_21914(&splash->model, 0.0f);
        fn_1_20DF4(&splash->model, 5);
        fn_1_20B80(&splash->model, pos);
    }
}

M731_MODEL *fn_1_16EC(M731_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            fn_1_20A18(model, -1);
        }
        if (del > 0) {
            fn_1_1393C(model);
        }
    }
    return model;
}

/* Makes the spark effect and the splash model up front. */
void fn_1_174C(void)
{
    if (lbl_1_bss_14 == NULL) {
        M731_EFFECT *effect = fn_1_1383C(sizeof(M731_EFFECT));
        if (effect) {
            M731_EffectInit(effect);
        }
    }
    M731_SplashSrc();
}

M731_SPLASH *fn_1_18D8(M731_SPLASH *splash, s16 del)
{
    if (splash) {
        splash->listener.vtbl = lbl_1_data_0;
        if (&splash->model && &splash->model) {
            fn_1_20A18(&splash->model, -1);
        }
        fn_1_1C6A4(&splash->listener, 0);
        if (del > 0) {
            fn_1_1393C(splash);
        }
    }
    return splash;
}

/* Deletes the splash once its motion has played. */
void fn_1_1960(M731_SPLASH *splash)
{
    M731_SPLASH *p;

    if (fn_1_21D64(&splash->model)) {
        p = splash;
        if (p) {
            p = M731_VDEL(p, 1);
        }
    }
}

M731_SPLASHSRC *fn_1_19CC(M731_SPLASHSRC *src, s16 del)
{
    if (src) {
        src->listener.vtbl = lbl_1_data_10;
        if (&src->model && &src->model) {
            fn_1_20A18(&src->model, -1);
        }
        fn_1_1C6A4(&src->listener, 0);
        if (src) {
            lbl_1_bss_10 = NULL;
        }
        if (del > 0) {
            fn_1_1393C(src);
        }
    }
    return src;
}

void fn_1_1A6C(M731_SPLASHSRC *src) { }

M731_DLIST *fn_1_1A70(M731_DLIST *list, s16 del)
{
    M731_DLNODE *first;
    M731_DLNODE *last;
    M731_DLNODE *result;

    if (list) {
        last = &list->head;
        first = list->head.next;
        fn_1_1AF8(&result, list, &first, &last);
        if (del > 0) {
            fn_1_1393C(list);
        }
    }
    return list;
}

M731_DLNODE **fn_1_1AF8(M731_DLNODE **result, M731_DLIST *list, M731_DLNODE **first, M731_DLNODE **last)
{
    M731_DLNODE *tail;
    M731_DLNODE *head;
    M731_DLNODE *node;

    if (*first == *last) {
        *result = *last;
        return result;
    }
    tail = (*last)->prev;
    head = *first;
    head->prev->next = tail->next;
    tail->next->prev = head->prev;
    while (*first != *last) {
        node = *first;
        *first = node->next;
        fn_1_1393C(node);
        list->size--;
    }
    *result = *last;
    return result;
}

M731_DLNODE **fn_1_1BD4(M731_DLNODE **result, M731_DLIST *list, M731_DLNODE **pos)
{
    M731_DLNODE *node = *pos;

    *pos = node->next;
    node->prev->next = node->next;
    node->next->prev = node->prev;
    fn_1_1393C(node);
    list->size--;
    *result = *pos;
    return result;
}

/* list::insert(pos, value). */
M731_DLNODE **fn_1_1C5C(M731_DLNODE **result, M731_DLIST *list, M731_DLNODE **pos, M731_PARTICLE *value)
{
    M731_PNODE *node;
    M731_DLNODE *at;

    node = fn_1_1383C(sizeof(M731_PNODE));
    if (node == NULL) {
        fprintf(M731_STDERR, lbl_1_data_64);
        fn_800F6464();
    }
    node->p = *value;
    at = *pos;
    at->prev->next = &node->link;
    node->link.prev = at->prev;
    at->prev = &node->link;
    node->link.next = at;
    list->size++;
    *result = &node->link;
    return result;
}

M731_DLIST *fn_1_1E50(M731_DLIST *list)
{
    list->size = 0;
    list->head.next = &list->head;
    list->head.prev = &list->head;
    return list;
}

M731_DTORLINK lbl_1_bss_0;
s16 lbl_1_bss_C;
u8 lbl_1_bss_E;

void fn_1_1E84(void)
{
    lbl_1_bss_C = -1;
    fn_1_1366C(&lbl_1_bss_C, (void (*)(void *, s32))fn_1_22B4, &lbl_1_bss_0);
}

void *lbl_1_data_0[4] = { NULL, NULL, fn_1_18D8, fn_1_1960 };
void *lbl_1_data_10[4] = { NULL, NULL, fn_1_19CC, fn_1_1A6C };
void *lbl_1_data_20[9] = { NULL, NULL, fn_1_C80, fn_1_E28, NULL, NULL, fn_1_231C, fn_1_2314, fn_1_EEC };
void *lbl_1_data_44[8] = { NULL, NULL, fn_1_1ED8, NULL, NULL, NULL, fn_1_230C, NULL };
char lbl_1_data_64[] = "Memory allocation failure";

/* ---- part 2: shared helpers and the game object (1ED8-2958) ---- */

/* The base of the hooked objects (a listener with a draw hook). */

M731_HOOKED *fn_1_1ED8(M731_HOOKED *obj, s16 del)
{
    if (obj) {
        obj->listener.vtbl = lbl_1_data_44;
        obj->hook.vtbl = lbl_1_data_44 + 4;
        fn_1_1EBB0(&obj->hook, 0);
        fn_1_1C6A4(&obj->listener, 0);
        if (del > 0) {
            fn_1_1393C(obj);
        }
    }
    return obj;
}

void *fn_1_1F58(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_14 = NULL;
        if (del > 0) {
            fn_1_1393C(obj);
        }
    }
    return obj;
}

void *fn_1_1FB4(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_10 = NULL;
        if (del > 0) {
            fn_1_1393C(obj);
        }
    }
    return obj;
}

void fn_1_2010(M731_EASE *ease, float to, s32 num)
{
    fn_1_2054(ease, ease->cur, to, num);
}

void fn_1_2054(M731_EASE *ease, float from, float to, s32 num)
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

float fn_1_2088(M731_EASE *ease)
{
    float cur = ease->cur;
    if (ease->count <= ease->max) {
        double t = (double)++ease->count / (double)(ease->max + 1);
        cur = ease->from * (1.0 - t) + ease->to * t;
        ease->cur = cur;
    }
    return cur;
}

/* n half turns, as a whole number. */
s32 fn_1_2168(s32 n)
{
    return 3.141592653589793 * n;
}

/* v half turns, in radians. */
double fn_1_21B4(double v)
{
    return 3.141592653589793 * v;
}

float fn_1_21C8(float speed)
{
    float perSec = 100.0f * speed;
    return (1.0 / 60.0) * perSec;
}

double fn_1_2208(double sec)
{
    return 60.0 * sec;
}

/* An owned buffer (the pointer at 0x4). */

M731_OWNER *fn_1_221C(M731_OWNER *owner, s16 del)
{
    if (owner) {
        if (owner->ptr) {
            fn_1_1393C(owner->ptr);
        }
        if (del > 0) {
            fn_1_1393C(owner);
        }
    }
    return owner;
}

M731_MODEL *fn_1_22B4(M731_MODEL *model, s16 del)
{
    if (model) {
        fn_1_20A18(model, -1);
        if (del > 0) {
            fn_1_1393C(model);
        }
    }
    return model;
}

#ifdef __MWERKS__
asm M731_HOOKED *fn_1_230C(M731_HOOKOBJ *hook, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_1ED8
}

asm void fn_1_2314(M731_HOOKOBJ *hook, Mtx view)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_EEC
}

asm M731_EFFECT *fn_1_231C(M731_HOOKOBJ *hook, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_C80
}
#else
M731_HOOKED *fn_1_230C(M731_HOOKOBJ *hook, s16 del)
{
    return fn_1_1ED8((M731_HOOKED *)((u8 *)hook - 0x10), del);
}

void fn_1_2314(M731_HOOKOBJ *hook, Mtx view)
{
    fn_1_EEC((M731_EFFECT *)((u8 *)hook - 0x10), view);
}

M731_EFFECT *fn_1_231C(M731_HOOKOBJ *hook, s16 del)
{
    return fn_1_C80((M731_EFFECT *)((u8 *)hook - 0x10), del);
}
#endif

/* The minigame: a core with a thread that runs its script. */

extern void *lbl_1_data_80[];

M731_GAME *fn_1_2324(M731_GAME *game)
{
    fn_1_1F960(&game->core);
    fn_1_24CE4(&game->thread, 0x8000);
    game->core.vtbl = lbl_1_data_80;
    game->thread.vtbl = lbl_1_data_80 + 6;
    fn_1_1C710(&game->man);
    fn_1_2538C(&game->timer, 0);
    return game;
}

M731_GAME *fn_1_2398(M731_GAME *game, s16 del)
{
    if (game) {
        game->core.vtbl = lbl_1_data_80;
        game->thread.vtbl = lbl_1_data_80 + 6;
        fn_1_25424(&game->timer, -1);
        fn_1_1C820(&game->man, -1);
        fn_1_24D60(&game->thread, 0);
        fn_1_1F9E4(&game->core, 0);
        if (del > 0) {
            fn_1_1393C(game);
        }
    }
    return game;
}

/* Builds the scene. The first player of group 0 is the one at the mic; the other three
 * play the other side (the last of them through the same object as the mic player). */
void fn_1_2430(M731_GAME *game)
{
    void *obj;
    s32 other;
    u8 soloMade;
    s32 i;

    fn_1_24044(OSGetTick());
    obj = fn_1_1383C(0x6254);
    if (obj) {
        obj = fn_1_7D20(obj);
    }
    obj = fn_1_1383C(0x84);
    if (obj) {
        obj = fn_1_783C(obj);
    }
    obj = fn_1_1383C(0x10);
    if (obj) {
        obj = fn_1_47A0(obj);
    }
    obj = fn_1_1383C(0x14);
    if (obj) {
        obj = fn_1_8904(obj);
    }
    obj = fn_1_1383C(0x10);
    if (obj) {
        obj = fn_1_572C(obj);
    }
    obj = fn_1_1383C(0x10);
    if (obj) {
        obj = fn_1_2968(obj);
    }
    obj = fn_1_1383C(0x10);
    if (obj) {
        obj = fn_1_DA44(obj);
    }
    obj = fn_1_1383C(0x20);
    if (obj) {
        obj = fn_1_67F4(obj);
    }
    fn_1_174C();
    other = 0;
    soloMade = 0;
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].grpNo == 0 && !soloMade) {
            obj = fn_1_1383C(0x44);
            if (obj) {
                obj = fn_1_97E4(obj, i);
            }
            soloMade = 1;
        } else {
            if (other == 3) {
                obj = fn_1_1383C(0x44);
                if (obj) {
                    obj = fn_1_97E4(obj, i);
                }
            } else {
                obj = fn_1_1383C(0xB8);
                if (obj) {
                    obj = fn_1_ABDC(obj, i, other);
                }
            }
            other++;
        }
    }
    CharEffectLayerSet(5);
}

void fn_1_263C(M731_GAME *game)
{
    fn_1_24E0C(&game->thread, 0);
    fn_1_1F768();
    fn_1_9C38();
    fn_1_B128();
    fn_1_1CCD4();
}

u8 fn_1_2850(M731_GAME *game);
void fn_1_2798(M731_GAME *game);

/* The script: event 0 with p1 0..4 marks each stage of the game. */
void fn_1_267C(M731_GAME *game)
{
    s32 stream;

    fn_1_F818(1, 0x30, 0x50, 1.2f);
    fn_1_1F644(0);
    fn_1_2027C();
    while (!fn_1_1F6DC()) {
        fn_1_24E90(&game->thread, 0);
    }
    stream = HuAudBGMPlay(0x33);
    fn_1_1F644(1);
    fn_1_1FEE0();
    while (!fn_1_1FFA0()) {
        fn_1_24E90(&game->thread, 0);
    }
    fn_1_1F644(2);
    fn_1_25478(&game->timer, fn_1_28D4(30), 0, 0);
    fn_1_25620(&game->timer, 1);
    while (!fn_1_2850(game)) {
        fn_1_24E90(&game->thread, 0);
    }
    fn_1_256D4(&game->timer);
    HuAudSStreamFadeOut(stream, 1000);
    fn_1_2798(game);
    fn_1_202D4();
    while (TRUE) {
        fn_1_24E90(&game->thread, -1);
    }
}

/* The end: event 3, then the result and event 4. */
void fn_1_2798(M731_GAME *game)
{
    u8 won;

    fn_1_1F644(3);
    fn_1_1FF40();
    fn_1_9CA4();
    fn_1_B364();
    while (!fn_1_1FFA0()) {
        fn_1_24E90(&game->thread, 0);
    }
    won = fn_1_B2D8();
    fn_1_1F644(4);
    HuAudJinglePlay(0x68);
    fn_1_9E40(won);
    if (!won) {
        fn_1_B6A4();
    }
    fn_1_2001C();
    while (!fn_1_1FFA0()) {
        fn_1_24E90(&game->thread, 0);
    }
}

/* TRUE once the timer has run out or the round is over. */
u8 fn_1_2850(M731_GAME *game)
{
    u8 done = 1;
    if (!fn_1_2576C(&game->timer) && !fn_1_B254()) {
        done = 0;
    }
    return done;
}

void fn_1_28AC(M731_GAME *game)
{
    fn_1_9740();
    fn_1_AB38();
    fn_1_1F7D8();
}

s32 fn_1_28D4(s32 sec)
{
    return sec * 60;
}

s32 lbl_1_bss_18;
s32 lbl_1_bss_1C;
s32 lbl_1_bss_20;

void fn_1_28DC(void)
{
    lbl_1_bss_18 = 120;
    lbl_1_bss_1C = fn_1_2208(3.5);
    lbl_1_bss_20 = fn_1_2208(3.5);
}

void *lbl_1_data_80[12] = { NULL, NULL, fn_1_2398, fn_1_2430, fn_1_263C, fn_1_28AC, NULL, NULL, fn_1_2960, fn_1_2958, fn_1_267C, NULL };

/* ---- part 3: the walkers (2958-4674) ---- */

#ifdef __MWERKS__
asm void fn_1_2958(M731_THREAD *thread)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_267C
}

asm M731_GAME *fn_1_2960(M731_THREAD *thread, s16 del)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_2398
}
#else
void fn_1_2958(M731_THREAD *thread)
{
    fn_1_267C((M731_GAME *)((u8 *)thread - 0x30));
}

M731_GAME *fn_1_2960(M731_THREAD *thread, s16 del)
{
    return fn_1_2398((M731_GAME *)((u8 *)thread - 0x30), del);
}
#endif

/* A walker (0x5C): walks across the stage in hops, in a list of its own (lbl_1_bss_68). */

/* The walkers' owner (0x10, lbl_1_bss_38): a listener on the game's object list. */

M731_WALKERS *lbl_1_bss_38;
M731_DTORLINK lbl_1_bss_5C;
M731_LINKNODE lbl_1_bss_68;
float lbl_1_bss_70;
s8 lbl_1_bss_74;

extern void *lbl_1_data_B0[];
extern void *lbl_1_data_C4[];

M731_WALKER *fn_1_2B14(M731_WALKER *w);
void fn_1_2F00(void);
void fn_1_3020(void);
s16 fn_1_2E68(M731_WALKER *w, u32 dataNum);
void fn_1_39F4(M731_WALKER *w, s32 motion, u8 once);
void fn_1_4490(M731_VECTOR *vec, u32 num);
s16 *fn_1_4068(M731_VECTOR *vec, u32 i);
float fn_1_4674(float sec);
void fn_1_46E0(M731_LINKNODE *list, void (*func)(M731_WALKER *));

M731_WALKERS *fn_1_2968(M731_WALKERS *ws)
{
    s32 i;

    fn_1_1EC68(&ws->listener.node);
    ws->listener.vtbl = lbl_1_data_C4;
    ws->listener.eventId = 0;
    fn_1_1ED2C(&ws->listener.node, &lbl_1_bss_1AC);
    lbl_1_bss_38 = ws;
    ws->listener.vtbl = lbl_1_data_B0;
    for (i = 0; i < 6; i++) {
        M731_WALKER *w = fn_1_1383C(sizeof(M731_WALKER));
        if (w) {
            fn_1_2B14(w);
        }
    }
    return ws;
}

M731_WALKERS *fn_1_2A2C(M731_WALKERS *ws, s16 del)
{
    if (ws) {
        ws->listener.vtbl = lbl_1_data_B0;
        fn_1_2F00();
        if (ws) {
            lbl_1_bss_38 = NULL;
        }
        if (ws) {
            ws->listener.vtbl = lbl_1_data_C4;
            if (ws) {
                fn_1_1EC74(&ws->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_1393C(ws);
        }
    }
    return ws;
}

void fn_1_2ACC(M731_WALKERS *ws)
{
    fn_1_3020();
}

void fn_1_2AEC(M731_WALKERS *ws, s32 ch)
{
    ws->listener.eventId &= ~(1 << ch);
    switch (ch) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            break;
    }
}

M731_WALKER *fn_1_2B14(M731_WALKER *w)
{
    fn_1_1EC68(&w->node);
    w->motions.cap = 0;
    w->motions.size = 0;
    w->motions.data = NULL;
    fn_1_205B4(&w->model, 0x6D0010);
    w->gone = 1;
    w->delay = 0;
    w->count = 0;
    fn_1_1ED2C(&w->node, &lbl_1_bss_68);
    w->motions.size = 0;
    fn_1_4490(&w->motions, 2);
    fn_1_2E68(w, 0x6D0011);
    fn_1_2E68(w, 0x6D0012);
    w->pos.x = w->pos.y = w->pos.z = 0.0f;
    w->rot.x = w->rot.y = w->rot.z = 0.0f;
    w->motion = -1;
    fn_1_20DF4(&w->model, 2);
    fn_1_20E2C(&w->model, 1);
    fn_1_20A60(&w->model, 1);
    fn_1_20A60(&w->model, 0x4000);
    fn_1_39F4(w, 0, 0);
    return w;
}

M731_VECTOR *fn_1_2C68(M731_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M731_VecData(vec)) {
            M731_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1393C(vec);
        }
    }
    return vec;
}

M731_VECTOR *fn_1_2CFC(M731_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M731_VecData(vec)) {
            M731_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1393C(vec);
        }
    }
    return vec;
}

static inline void M731_WalkerFree(M731_WALKER *w)
{
    if (&w->model && &w->model) {
        fn_1_20A18(&w->model, -1);
    }
    if (&w->motions && &w->motions && &w->motions && w->motions.data) {
        fn_1_1393C(w->motions.data);
    }
    if (w) {
        fn_1_1EC74(&w->node, 0);
    }
}

M731_WALKER *fn_1_2D88(M731_WALKER *w, s16 del)
{
    if (w) {
        M731_WalkerFree(w);
        if (del > 0) {
            fn_1_1393C(w);
        }
    }
    return w;
}

s16 fn_1_2E68(M731_WALKER *w, u32 dataNum)
{
    s16 id = w->model.id;
    s16 mot = Hu3DJointMotion(id, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    s16 *end = (s16 *)w->motions.data + w->motions.size;
    fn_1_40E0(&w->motions, end, 1, &mot);
    return mot;
}

/* Deletes every walker. */
void fn_1_2F00(void)
{
    u8 empty;

    do {
        empty = 0;
        if (lbl_1_bss_68.prev == &lbl_1_bss_68 && lbl_1_bss_68.prev == lbl_1_bss_68.next) {
            empty = 1;
        }
        if (!empty) {
            M731_WALKER *w = (M731_WALKER *)lbl_1_bss_68.next;
            if (w) {
                M731_WalkerFree(w);
                fn_1_1393C(w);
            }
        }
    } while (!empty);
}

void fn_1_3078(M731_WALKER *w);
void fn_1_30A0(M731_WALKER *w);
void fn_1_30C8(M731_WALKER *w);

/* Moves the walkers, keeps them apart, then places their models. */
void fn_1_3020(void)
{
    fn_1_46E0(&lbl_1_bss_68, fn_1_3078);
    fn_1_46E0(&lbl_1_bss_68, fn_1_30A0);
    fn_1_46E0(&lbl_1_bss_68, fn_1_30C8);
}

void fn_1_3AB0(M731_WALKER *w);
void fn_1_35D8(M731_WALKER *w);
void fn_1_3544(M731_WALKER *w);

void fn_1_3078(M731_WALKER *w)
{
    fn_1_3AB0(w);
}

void fn_1_30A0(M731_WALKER *w)
{
    fn_1_35D8(w);
}

void fn_1_30C8(M731_WALKER *w)
{
    fn_1_3544(w);
}

/* The walker nearest at (in x and y), within about 283; TRUE if there is one, its place in out. */
u8 fn_1_30F0(HuVecF *at, HuVecF *out)
{
    M731_WALKER *w = (M731_WALKER *)lbl_1_bss_68.prev;
    M731_LINKNODE *end = &lbl_1_bss_68;
    u8 found = 0;
    double best = 80000.0;

    while ((M731_LINKNODE *)w != end) {
        if (!w->gone) {
            float dx = w->pos.x - at->x;
            float dy = w->pos.y - at->y;
            double d2 = (double)dx * dx + (double)dy * dy;
            if (best > d2) {
                best = d2;
                *out = w->pos;
                found = 1;
            }
        }
        w = (M731_WALKER *)w->node.prev;
    }
    return found;
}

/* How many walkers are free. */
s32 fn_1_31F8(void)
{
    M731_WALKER *w = (M731_WALKER *)lbl_1_bss_68.prev;
    M731_LINKNODE *end = &lbl_1_bss_68;
    s32 n = 0;

    while ((M731_LINKNODE *)w != end) {
        if (w->gone) {
            n++;
        }
        w = (M731_WALKER *)w->node.prev;
    }
    return n;
}

void fn_1_33A0(M731_WALKER *w, u8 right, s32 i, float y);

/* Sends three walkers in from a random side at a random height; FALSE if fewer than three
 * are free. */
u8 fn_1_326C(void)
{
    M731_WALKER *w = (M731_WALKER *)lbl_1_bss_68.prev;
    M731_LINKNODE *end = &lbl_1_bss_68;
    s32 n = 0;
    s32 i;
    u8 right;
    float y;

    while ((M731_LINKNODE *)w != end) {
        if (w->gone) {
            n++;
        }
        w = (M731_WALKER *)w->node.prev;
    }
    if (n < 3) {
        return 0;
    }
    w = (M731_WALKER *)lbl_1_bss_68.prev;
    i = 0;
    right = (fn_1_24074() & 1) == 0;
    y = fn_1_24158(300.0f, 540.0f);
    while ((M731_LINKNODE *)w != end) {
        if (w->gone) {
            fn_1_33A0(w, right, i, y);
            i++;
            if (i > 2) {
                break;
            }
        }
        w = (M731_WALKER *)w->node.prev;
    }
    return 1;
}

/* Starts a walker at one side, the i-th of a line (each starts later and higher). */
void fn_1_33A0(M731_WALKER *w, u8 right, s32 i, float y)
{
    w->gone = 0;
    if (right) {
        w->right = 1;
        w->pos.x = -1200.0f;
        w->delay = i * fn_1_4674(2.0f);
        fn_1_F798(0x5F1);
    } else {
        w->right = 0;
        w->pos.x = 1200.0f;
        w->delay = i * fn_1_4674(2.0f);
        fn_1_F798(0x5F2);
    }
    w->pos.y = y - 100.0f * (2.5f * i);
    w->pos.z = 0.0f;
    w->unk30 = w->vy = w->speed = 0.0f;
    w->state = 0;
}

/* Places the model, with a spark now and then. */
void fn_1_3544(M731_WALKER *w)
{
    if (!w->gone) {
        if ((fn_1_24074() & 0x1F) == 0) {
            fn_1_9F0(&w->pos, 3);
        }
        fn_1_20C10(&w->model, &w->rot);
        fn_1_20B80(&w->model, &w->pos);
    }
}

void fn_1_35AC(HuVecF *pos)
{
    if (pos->y > 840.0) {
        pos->y = 840.0f;
    }
}

/* Pushes this walker and any other within 100 apart, then lets the players and the board
 * push it too. */
void fn_1_35D8(M731_WALKER *w)
{
    M731_WALKER *o;
    M731_LINKNODE *end;
    float dx;
    float dy;
    float dist;
    double px;
    double py;
    double mx;
    double my;

    if (w->gone) {
        return;
    }
    o = (M731_WALKER *)lbl_1_bss_68.prev;
    end = &lbl_1_bss_68;
    while ((M731_LINKNODE *)o != end) {
        if (w != o && !o->gone) {
            dx = o->pos.x - w->pos.x;
            dy = o->pos.y - w->pos.y;
            dist = sqrtf(dx * dx + dy * dy);
            if (!(dist > 100.0) && 0.0 != dist) {
                px = 100.0 * dx / dist;
                py = 100.0 * dy / dist;
                mx = 0.5 * (o->pos.x + w->pos.x);
                my = 0.5 * (o->pos.y + w->pos.y);
                px *= 0.5;
                py *= 0.5;
                w->pos.x = mx - px;
                w->pos.y = my - py;
                o->pos.x = mx + px;
                o->pos.y = my + py;
                if (w->pos.y > 840.0) {
                    w->pos.y = 840.0f;
                }
                if (o->pos.y > 840.0) {
                    o->pos.y = 840.0f;
                }
            }
        }
        o = (M731_WALKER *)o->node.prev;
    }
    fn_1_8F00(&w->pos);
    fn_1_E01C(&w->pos);
    if (w->pos.y > 840.0) {
        w->pos.y = 840.0f;
    }
}

/* Plays motion (looped unless once), if it isn't already playing. */
void fn_1_39F4(M731_WALKER *w, s32 motion, u8 once)
{
    s16 id = w->model.id;
    s16 mot = *fn_1_4068(&w->motions, motion);
    u32 attr;

    if (w->motion != motion) {
        Hu3DModelAttrReset(id, 0x40000002);
        if (!once) {
            attr = 0x40000001;
        } else {
            attr = 0;
        }
        Hu3DMotionShiftSet(id, mot, 0.0f, 8.0f, attr);
        w->motion = motion;
    }
}

static inline void M731_WalkerMotion(M731_WALKER *w, s32 motion)
{
    s16 id = w->model.id;
    s16 mot = *fn_1_4068(&w->motions, motion);

    if (w->motion != motion) {
        Hu3DModelAttrReset(id, 0x40000002);
        Hu3DMotionShiftSet(id, mot, 0.0f, 8.0f, 0x40000001);
        w->motion = motion;
    }
}

/* Walks in hops: up, down, a rest, then again; off the stage past 1000. */
void fn_1_3AB0(M731_WALKER *w)
{
    if (w->gone) {
        fn_1_20A60(&w->model, 1);
        return;
    }
    if (--w->delay > 0) {
        return;
    }
    fn_1_20A98(&w->model, 1);
    if (!lbl_1_bss_74) {
        lbl_1_bss_70 = 100.0f / fn_1_4674(1.0f);
        lbl_1_bss_74 = 1;
    }
    switch (w->state) {
        case 0:
            w->vy = 6.0 * lbl_1_bss_70;
            w->state = 1;
        case 1:
            w->vy -= 0.1f * lbl_1_bss_70;
            if (w->vy < 0.0f) {
                w->vy = -1.0 * lbl_1_bss_70;
                w->state = 2;
                w->timer = 0;
            }
            M731_WalkerMotion(w, 1);
            break;
        case 2:
            if (++w->timer > fn_1_4674(3.0f)) {
                w->state = 0;
            }
            M731_WalkerMotion(w, 0);
            break;
    }
    w->pos.y += w->vy;
    if (w->vy > 0.0f) {
        w->speed = w->vy;
    } else {
        w->speed = -w->vy;
    }
    if (w->right) {
        w->pos.x += w->speed;
        if (w->pos.x > 1000.0f) {
            w->gone = 1;
        }
    } else {
        w->pos.x -= w->speed;
        if (w->pos.x < -1000.0f) {
            w->gone = 1;
        }
    }
    if (w->pos.y > 840.0) {
        w->pos.y = 840.0f;
    }
    fn_1_B71C(&w->pos, 30.0f);
    w->count++;
}

void *fn_1_3E68(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_38 = NULL;
        if (del > 0) {
            fn_1_1393C(obj);
        }
    }
    return obj;
}

M731_LISTENER *fn_1_3EC4(M731_LISTENER *listener, s16 del)
{
    if (listener) {
        listener->vtbl = lbl_1_data_C4;
        if (listener) {
            fn_1_1EC74(&listener->node, 0);
        }
        if (del > 0) {
            fn_1_1393C(listener);
        }
    }
    return listener;
}

M731_LINKNODE *fn_1_3F30(M731_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EC74(node, 0);
        if (del > 0) {
            fn_1_1393C(node);
        }
    }
    return node;
}

void fn_1_3F88(M731_LISTENER *listener) { }

M731_VECTOR *fn_1_3F8C(M731_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M731_VecData(vec)) {
            M731_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1393C(vec);
        }
    }
    return vec;
}

M731_LINKNODE *fn_1_4010(M731_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EC74(node, 0);
        if (del > 0) {
            fn_1_1393C(node);
        }
    }
    return node;
}

s16 *fn_1_4068(M731_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M731_STDERR, "vector::at index out of range");
        fn_800F6464();
    }
    return (s16 *)vec->data + i;
}

void fn_1_40E0(M731_VECTOR *vec, s16 *pos, s32 num, s16 *value)
{
    M731_VectorInsert(vec, pos, num, value, sizeof(s16), 0x7FFFFFFF);
}

void fn_1_4490(M731_VECTOR *vec, u32 num)
{
    if (num > vec->cap) {
        void *old;
        s16 *data;
        if (num > 0x7FFFFFFF) {
            fprintf(M731_STDERR, "vector::reserve length error\n");
            fn_800F6464();
        }
        old = vec->data;
        data = fn_1_1383C(num * sizeof(s16));
        if (data == NULL) {
            fprintf(M731_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        vec->data = data;
        if (old) {
            memcpy(vec->data, old, ((s16 *)old + vec->size - (s16 *)old) * sizeof(s16));
            fn_1_1393C(old);
        }
        vec->cap = num;
    }
}

s32 lbl_1_bss_50;
s32 lbl_1_bss_54;
s32 lbl_1_bss_58;

void fn_1_45B8(void)
{
    lbl_1_bss_50 = fn_1_28D4(2);
    lbl_1_bss_54 = fn_1_2208(3.5);
    lbl_1_bss_58 = fn_1_2208(3.5);
    fn_1_1EC68(&lbl_1_bss_68);
    fn_1_1366C(&lbl_1_bss_68, (void (*)(void *, s32))fn_1_4688, &lbl_1_bss_5C);
}

void *lbl_1_data_B0[5] = { NULL, NULL, fn_1_2A2C, fn_1_2AEC, fn_1_2ACC };
void *lbl_1_data_C4[5] = { NULL, NULL, fn_1_3EC4, NULL, fn_1_3F88 };

/* ---- part 4: the flyers (4674-5614) ---- */

float fn_1_4674(float sec)
{
    return 60.0f * sec;
}

M731_LINKNODE *fn_1_4688(M731_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EC74(node, 0);
        if (del > 0) {
            fn_1_1393C(node);
        }
    }
    return node;
}

void fn_1_4740(M731_LINKNODE *it, M731_LINKNODE *end, void (*func)(M731_WALKER *));

/* Calls func on every node of the list. */
void fn_1_46E0(M731_LINKNODE *head, void (*func)(M731_WALKER *))
{
    M731_LINKNODE *end = head;
    M731_LINKNODE *first = head->prev;
    M731_LINKNODE *f = first;
    fn_1_4740(f, end, func);
}

void fn_1_4740(M731_LINKNODE *it, M731_LINKNODE *end, void (*func)(M731_WALKER *))
{
    while (it != end) {
        func((M731_WALKER *)it);
        {
            M731_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

/* A flyer (0x58): crosses the stage in a straight line, speeding up, in its list
 * (lbl_1_bss_90). The layout follows the walker's. */

/* The flyers' owner (0x10, lbl_1_bss_34). */

M731_FLYERS *lbl_1_bss_34;
M731_DTORLINK lbl_1_bss_84;
M731_LINKNODE lbl_1_bss_90;

extern void *lbl_1_data_150[];

M731_FLYER *fn_1_4938(M731_FLYER *f);
void fn_1_4C68(void);
void fn_1_4D88(void);
s16 fn_1_4BD0(M731_FLYER *f, u32 dataNum);
void fn_1_4F88(M731_FLYER *f, s32 motion, u8 once);
void fn_1_566C(M731_LINKNODE *head, void (*func)(M731_FLYER *));

M731_FLYERS *fn_1_47A0(M731_FLYERS *fs)
{
    M731_FLYER *f;

    fn_1_1EC68(&fs->listener.node);
    fs->listener.vtbl = lbl_1_data_C4;
    fs->listener.eventId = 0;
    fn_1_1ED2C(&fs->listener.node, &lbl_1_bss_1AC);
    lbl_1_bss_34 = fs;
    fs->listener.vtbl = lbl_1_data_150;
    f = fn_1_1383C(sizeof(M731_FLYER));
    if (f) {
        fn_1_4938(f);
    }
    return fs;
}

M731_FLYERS *fn_1_4850(M731_FLYERS *fs, s16 del)
{
    if (fs) {
        fs->listener.vtbl = lbl_1_data_150;
        fn_1_4C68();
        if (fs) {
            lbl_1_bss_34 = NULL;
        }
        if (fs) {
            fs->listener.vtbl = lbl_1_data_C4;
            if (fs) {
                fn_1_1EC74(&fs->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_1393C(fs);
        }
    }
    return fs;
}

void fn_1_48F0(M731_FLYERS *fs)
{
    fn_1_4D88();
}

void fn_1_4910(M731_FLYERS *fs, s32 ch)
{
    fs->listener.eventId &= ~(1 << ch);
    switch (ch) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            break;
    }
}

M731_FLYER *fn_1_4938(M731_FLYER *f)
{
    float base;

    fn_1_1EC68(&f->node);
    f->motions.cap = 0;
    f->motions.size = 0;
    f->motions.data = NULL;
    fn_1_205B4(&f->model, 0x6D000D);
    f->gone = 1;
    f->count = 0;
    fn_1_1ED2C(&f->node, &lbl_1_bss_90);
    f->motions.size = 0;
    fn_1_4490(&f->motions, 2);
    fn_1_4BD0(f, 0x6D000E);
    fn_1_4BD0(f, 0x6D000F);
    f->pos.x = f->pos.y = f->pos.z = 0.0f;
    f->rot.x = f->rot.y = f->rot.z = 0.0f;
    f->motion = -1;
    fn_1_20DF4(&f->model, 4);
    fn_1_20E2C(&f->model, 1);
    fn_1_20A60(&f->model, 1);
    fn_1_20A60(&f->model, 0x4000);
    fn_1_20D74(&f->model, 1.5f);
    base = fn_1_28D4(1);
    f->wait = fn_1_4674(fn_1_240F8()) + base;
    fn_1_4F88(f, 0, 0);
    return f;
}

static inline void M731_FlyerFree(M731_FLYER *f)
{
    if (&f->model && &f->model) {
        fn_1_20A18(&f->model, -1);
    }
    if (&f->motions && &f->motions && &f->motions && f->motions.data) {
        fn_1_1393C(f->motions.data);
    }
    if (f) {
        fn_1_1EC74(&f->node, 0);
    }
}

M731_FLYER *fn_1_4AF0(M731_FLYER *f, s16 del)
{
    if (f) {
        M731_FlyerFree(f);
        if (del > 0) {
            fn_1_1393C(f);
        }
    }
    return f;
}

s16 fn_1_4BD0(M731_FLYER *f, u32 dataNum)
{
    s16 id = f->model.id;
    s16 mot = Hu3DJointMotion(id, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    s16 *end = (s16 *)f->motions.data + f->motions.size;
    fn_1_40E0(&f->motions, end, 1, &mot);
    return mot;
}

/* Deletes every flyer. */
void fn_1_4C68(void)
{
    u8 empty;

    do {
        empty = 0;
        if (lbl_1_bss_90.prev == &lbl_1_bss_90 && lbl_1_bss_90.prev == lbl_1_bss_90.next) {
            empty = 1;
        }
        if (!empty) {
            M731_FLYER *f = (M731_FLYER *)lbl_1_bss_90.next;
            if (f) {
                M731_FlyerFree(f);
                fn_1_1393C(f);
            }
        }
    } while (!empty);
}

void fn_1_4DB8(M731_FLYER *f);

void fn_1_4D88(void)
{
    fn_1_566C(&lbl_1_bss_90, fn_1_4DB8);
}

void fn_1_51FC(M731_FLYER *f);

void fn_1_4DB8(M731_FLYER *f)
{
    fn_1_51FC(f);
}

/* The flyer nearest at, within 200 up or down and about 990 across; TRUE if there is one. */
u8 fn_1_4DE0(HuVecF *at, HuVecF *out)
{
    M731_FLYER *f = (M731_FLYER *)lbl_1_bss_90.prev;
    M731_LINKNODE *end = &lbl_1_bss_90;
    u8 found = 0;
    double best = 980000.0;

    while ((M731_LINKNODE *)f != end) {
        if (!f->gone) {
            float dx = f->pos.x - at->x;
            float dy = f->pos.y - at->y;
            double ady = dy < 0.0 ? -dy : dy;
            if (ady < 200.0) {
                double d2 = (double)dx * dx + (double)dy * dy;
                if (best > d2) {
                    best = d2;
                    *out = f->pos;
                    found = 1;
                }
            }
        }
        f = (M731_FLYER *)f->node.prev;
    }
    return found;
}

/* Places the model, with a spark now and then. */
void fn_1_4F2C(M731_FLYER *f)
{
    if ((fn_1_24074() & 1) == 0) {
        fn_1_9F0(&f->pos, 3);
    }
    fn_1_20C10(&f->model, &f->rot);
    fn_1_20B80(&f->model, &f->pos);
}

void fn_1_4F88(M731_FLYER *f, s32 motion, u8 once)
{
    s16 id = f->model.id;
    s16 mot = *fn_1_4068(&f->motions, motion);
    u32 attr;

    if (f->motion != motion) {
        Hu3DModelAttrReset(id, 0x40000002);
        if (!once) {
            attr = 0x40000001;
        } else {
            attr = 0;
        }
        Hu3DMotionShiftSet(id, mot, 0.0f, 8.0f, attr);
        f->motion = motion;
    }
}

void fn_1_50C0(M731_FLYER *f);

/* Sends a free flyer; FALSE if none is free. */
u8 fn_1_5044(void)
{
    M731_FLYER *f = (M731_FLYER *)lbl_1_bss_90.prev;
    M731_LINKNODE *end = &lbl_1_bss_90;

    while ((M731_LINKNODE *)f != end) {
        if (f->gone) {
            fn_1_50C0(f);
            return 1;
        }
        f = (M731_FLYER *)f->node.prev;
    }
    return 0;
}

/* Starts a flyer from a random side, at a player's height now and then, else at random. */
void fn_1_50C0(M731_FLYER *f)
{
    HuVecF at;

    f->gone = 0;
    if ((fn_1_24074() & 1) != 0) {
        f->right = 1;
        f->pos.x = -1200.0f;
        fn_1_F798(0x5F3);
    } else {
        f->right = 0;
        f->pos.x = 1200.0f;
        fn_1_F798(0x5F4);
    }
    if (fn_1_B404(&at) && (fn_1_24074() & 7) == 0) {
        f->pos.y = at.y;
    } else {
        f->pos.y = fn_1_24158(0.0f, 840.0f);
    }
    f->pos.z = 0.0f;
    f->unk38.x = f->unk38.y = f->unk38.z = 0.0f;
    f->unk2C.y = f->unk2C.x = 0.0f;
    f->unk4C = 0;
    f->speed = 500.0f / fn_1_4674(1.0f);
}

/* Flies across, faster each frame; while the game runs it knocks back anything in its way,
 * otherwise it sinks. */
void fn_1_51FC(M731_FLYER *f)
{
    HuVecF p;

    if (f->gone) {
        fn_1_20A60(&f->model, 1);
        return;
    }
    fn_1_20A98(&f->model, 1);
    f->speed += 10.0f / fn_1_4674(2.0f);
    if (f->right) {
        f->pos.x += f->speed;
        if (f->pos.x > 1200.0f) {
            f->gone = 1;
        }
        f->rot.y = 90.0f;
    } else {
        f->pos.x -= f->speed;
        if (f->pos.x < -1200.0f) {
            f->gone = 1;
        }
        f->rot.y = -90.0f;
    }
    if (fn_1_1F8A0() == 2) {
        fn_1_B71C(&f->pos, 50.0f);
        p = f->pos;
        p.x += 100.0f;
        fn_1_B71C(&p, 50.0f);
        p.x -= 200.0f;
        fn_1_B71C(&p, 50.0f);
    } else {
        f->pos.z -= 100.0f / fn_1_4674(1.0f);
        if (f->pos.z < -50.0f) {
            f->pos.z = -50.0f;
        }
    }
    {
        s16 id = f->model.id;
        s16 mot = *fn_1_4068(&f->motions, 1);
        if (f->motion != 1) {
            Hu3DModelAttrReset(id, 0x40000002);
            Hu3DMotionShiftSet(id, mot, 0.0f, 8.0f, 0x40000001);
            f->motion = 1;
        }
    }
    if ((fn_1_24074() & 1) == 0) {
        fn_1_9F0(&f->pos, 3);
    }
    fn_1_20C10(&f->model, &f->rot);
    fn_1_20B80(&f->model, &f->pos);
    f->count++;
}

void *fn_1_54A8(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_34 = NULL;
        if (del > 0) {
            fn_1_1393C(obj);
        }
    }
    return obj;
}

M731_LINKNODE *fn_1_5504(M731_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EC74(node, 0);
        if (del > 0) {
            fn_1_1393C(node);
        }
    }
    return node;
}

s32 lbl_1_bss_78;
s32 lbl_1_bss_7C;
s32 lbl_1_bss_80;

void fn_1_555C(void)
{
    lbl_1_bss_78 = 120;
    lbl_1_bss_7C = fn_1_2208(3.5);
    lbl_1_bss_80 = fn_1_2208(3.5);
    fn_1_1EC68(&lbl_1_bss_90);
    fn_1_1366C(&lbl_1_bss_90, (void (*)(void *, s32))fn_1_5614, &lbl_1_bss_84);
}

void *lbl_1_data_150[5] = { NULL, NULL, fn_1_4850, fn_1_4910, fn_1_48F0 };

/* ---- part 5: the droppers (5614-66DC) ---- */

M731_LINKNODE *fn_1_5614(M731_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EC74(node, 0);
        if (del > 0) {
            fn_1_1393C(node);
        }
    }
    return node;
}

/* A dropper (0x58): comes down from above at one side, claps its hands three times
 * (throwing something at the stage each time) and goes back up, in its list (lbl_1_bss_B0). */


M731_DROPPERS *lbl_1_bss_2C;
M731_DTORLINK lbl_1_bss_A4;
M731_LINKNODE lbl_1_bss_B0;
s8 lbl_1_bss_B8;
extern struct M731_SHOTS_s *lbl_1_bss_28;


extern void *lbl_1_data_210[];
extern float lbl_1_data_1D8[3];
extern char lbl_1_data_1E4[];
extern char lbl_1_data_1E9[];

void fn_1_56CC(M731_LINKNODE *it, M731_LINKNODE *end, void (*func)(M731_FLYER *));
M731_DROPPER *fn_1_58C4(M731_DROPPER *d);
void fn_1_5B7C(void);
void fn_1_5C9C(void);
s16 fn_1_5AE4(M731_DROPPER *d, u32 dataNum);
void fn_1_5D34(M731_DROPPER *d, s32 motion, u8 once);
void fn_1_6734(M731_LINKNODE *head, void (*func)(M731_DROPPER *));

void fn_1_566C(M731_LINKNODE *head, void (*func)(M731_FLYER *))
{
    M731_LINKNODE *end = head;
    M731_LINKNODE *first = head->prev;
    M731_LINKNODE *f = first;
    fn_1_56CC(f, end, func);
}

void fn_1_56CC(M731_LINKNODE *it, M731_LINKNODE *end, void (*func)(M731_FLYER *))
{
    while (it != end) {
        func((M731_FLYER *)it);
        {
            M731_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

M731_DROPPERS *fn_1_572C(M731_DROPPERS *ds)
{
    M731_DROPPER *d;

    fn_1_1EC68(&ds->listener.node);
    ds->listener.vtbl = lbl_1_data_C4;
    ds->listener.eventId = 0;
    fn_1_1ED2C(&ds->listener.node, &lbl_1_bss_1AC);
    lbl_1_bss_2C = ds;
    ds->listener.vtbl = lbl_1_data_210;
    d = fn_1_1383C(sizeof(M731_DROPPER));
    if (d) {
        fn_1_58C4(d);
    }
    return ds;
}

M731_DROPPERS *fn_1_57DC(M731_DROPPERS *ds, s16 del)
{
    if (ds) {
        ds->listener.vtbl = lbl_1_data_210;
        fn_1_5B7C();
        if (ds) {
            lbl_1_bss_2C = NULL;
        }
        if (ds) {
            ds->listener.vtbl = lbl_1_data_C4;
            if (ds) {
                fn_1_1EC74(&ds->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_1393C(ds);
        }
    }
    return ds;
}

void fn_1_587C(M731_DROPPERS *ds)
{
    fn_1_5C9C();
}

void fn_1_589C(M731_DROPPERS *ds, s32 ch)
{
    ds->listener.eventId &= ~(1 << ch);
    switch (ch) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            break;
    }
}

M731_DROPPER *fn_1_58C4(M731_DROPPER *d)
{
    fn_1_1EC68(&d->node);
    d->motions.cap = 0;
    d->motions.size = 0;
    d->motions.data = NULL;
    fn_1_205B4(&d->model, 0x6D0007);
    d->gone = 1;
    d->count = 0;
    fn_1_1ED2C(&d->node, &lbl_1_bss_B0);
    d->motions.size = 0;
    fn_1_4490(&d->motions, 2);
    fn_1_5AE4(d, 0x6D0008);
    fn_1_5AE4(d, 0x6D0009);
    d->pos.x = d->pos.y = d->pos.z = 0.0f;
    d->rot.x = d->rot.y = d->rot.z = 0.0f;
    d->motion = -1;
    fn_1_20DF4(&d->model, 2);
    fn_1_20A60(&d->model, 1);
    fn_1_20A60(&d->model, 0x4000);
    fn_1_5D34(d, 0, 0);
    return d;
}

static inline void M731_DropperFree(M731_DROPPER *d)
{
    if (&d->model && &d->model) {
        fn_1_20A18(&d->model, -1);
    }
    if (&d->motions && &d->motions && &d->motions && d->motions.data) {
        fn_1_1393C(d->motions.data);
    }
    if (d) {
        fn_1_1EC74(&d->node, 0);
    }
}

M731_DROPPER *fn_1_5A04(M731_DROPPER *d, s16 del)
{
    if (d) {
        M731_DropperFree(d);
        if (del > 0) {
            fn_1_1393C(d);
        }
    }
    return d;
}

s16 fn_1_5AE4(M731_DROPPER *d, u32 dataNum)
{
    s16 id = d->model.id;
    s16 mot = Hu3DJointMotion(id, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    s16 *end = (s16 *)d->motions.data + d->motions.size;
    fn_1_40E0(&d->motions, end, 1, &mot);
    return mot;
}

/* Deletes every dropper. */
void fn_1_5B7C(void)
{
    u8 empty;

    do {
        empty = 0;
        if (lbl_1_bss_B0.prev == &lbl_1_bss_B0 && lbl_1_bss_B0.prev == lbl_1_bss_B0.next) {
            empty = 1;
        }
        if (!empty) {
            M731_DROPPER *d = (M731_DROPPER *)lbl_1_bss_B0.next;
            if (d) {
                M731_DropperFree(d);
                fn_1_1393C(d);
            }
        }
    } while (!empty);
}

void fn_1_5CCC(M731_DROPPER *d);

void fn_1_5C9C(void)
{
    fn_1_6734(&lbl_1_bss_B0, fn_1_5CCC);
}

void fn_1_5FA4(M731_DROPPER *d);

void fn_1_5CCC(M731_DROPPER *d)
{
    fn_1_5FA4(d);
}

void fn_1_5CF4(M731_DROPPER *d)
{
    fn_1_20C10(&d->model, &d->rot);
    fn_1_20B80(&d->model, &d->pos);
}

void fn_1_5D34(M731_DROPPER *d, s32 motion, u8 once)
{
    s16 id = d->model.id;
    s16 mot = *fn_1_4068(&d->motions, motion);
    u32 attr;

    if (d->motion != motion) {
        Hu3DModelAttrReset(id, 0x40000002);
        if (!once) {
            attr = 0x40000001;
        } else {
            attr = 0;
        }
        Hu3DMotionShiftSet(id, mot, 0.0f, 8.0f, attr);
        d->motion = motion;
    }
}

void fn_1_5E6C(M731_DROPPER *d);

/* Sends the free dropper; FALSE if it is busy. */
u8 fn_1_5DF0(void)
{
    M731_DROPPER *d = (M731_DROPPER *)lbl_1_bss_B0.prev;
    M731_LINKNODE *end = &lbl_1_bss_B0;

    while ((M731_LINKNODE *)d != end) {
        if (d->gone) {
            fn_1_5E6C(d);
            return 1;
        }
        d = (M731_DROPPER *)d->node.prev;
    }
    return 0;
}

/* Starts the dropper above a random spot at either side, drifting toward the middle. */
void fn_1_5E6C(M731_DROPPER *d)
{
    d->gone = 0;
    d->pos.x = fn_1_24158(800.0f, 1500.0f);
    if ((fn_1_24074() & 1) == 0) {
        d->pos.x = -d->pos.x;
    }
    d->pos.z = -50.0f;
    d->pos.y = 1500.0f;
    d->state = 0;
    fn_1_1049C(1, 0x343, &d->pos);
    d->vel.x = 0.0f;
    d->vel.y = 0.0f;
    d->vel.z = 0.0f;
    if (d->pos.x > 0.0f) {
        d->vel.x = -500.0f / fn_1_4674(1.0f);
    } else {
        d->vel.x = 500.0f / fn_1_4674(1.0f);
    }
}

static inline void M731_DropperMotion(M731_DROPPER *d, s32 motion, u32 attr)
{
    s16 id = d->model.id;
    s16 mot = *fn_1_4068(&d->motions, motion);

    if (d->motion != motion) {
        Hu3DModelAttrReset(id, 0x40000002);
        Hu3DMotionShiftSet(id, mot, 0.0f, 8.0f, attr);
        d->motion = motion;
    }
}

/* Comes down to 880, claps three times with rests between, then goes back up; goes up at
 * once when the round is not running. */
void fn_1_5FA4(M731_DROPPER *d)
{
    HuVecF l;
    HuVecF r;
    HuVecF mid;
    float vy;

    if (d->gone) {
        fn_1_20A60(&d->model, 1);
        return;
    }
    fn_1_20A98(&d->model, 1);
    if (fn_1_1F8A0() != 2) {
        d->state = 7;
    }
    switch (d->state) {
        case 0:
            d->vel.y = (880.0 - d->pos.y) / fn_1_4674(0.25f);
            d->pos.y += d->vel.y;
            vy = d->vel.y;
            if ((vy < 0.0f ? -vy : vy) < 1.0f) {
                d->state = 1;
                d->timer = 0;
                d->thrown = 0;
            }
            M731_DropperMotion(d, 0, 0x40000001);
            break;
        case 1:
        case 3:
        case 5:
            d->timer++;
            if (d->timer > 0.5833333f * fn_1_4674(1.0f) && !d->thrown) {
                d->thrown = 1;
                fn_1_21F38(&d->model);
                fn_1_218C4(&d->model, lbl_1_data_1E4, &l);
                fn_1_218C4(&d->model, lbl_1_data_1E9, &r);
                mid.x = 0.5f * (l.x + r.x);
                mid.y = 0.5f * (l.y + r.y);
                mid.z = 50.0 + 0.5f * (l.z + r.z);
                if (!lbl_1_bss_B8) {
                    lbl_1_data_1D8[1] = 0.27240694444444447 * fn_1_4674(0.5f);
                    lbl_1_bss_B8 = 1;
                }
                fn_1_1049C(1, 0x5F6, &mid);
                fn_1_8A84(lbl_1_bss_28, &mid, (HuVecF *)lbl_1_data_1D8);
            }
            if (d->timer > fn_1_2208(0.66)) {
                d->timer = 0;
                d->state++;
            }
            M731_DropperMotion(d, 1, 0);
            break;
        case 2:
        case 4:
        case 6:
            if (d->timer++ > fn_1_4674(0.15f)) {
                d->state++;
                d->timer = 0;
                d->thrown = 0;
            }
            M731_DropperMotion(d, 0, 0x40000001);
            break;
        case 7:
            d->vel.y += 100.0f / fn_1_4674(1.0f);
            d->pos.y += d->vel.y;
            if (d->pos.y > 1500.0f) {
                d->state = -1;
                d->gone = 1;
            }
            M731_DropperMotion(d, 0, 0x40000001);
            break;
    }
    d->pos.x += d->vel.x;
    fn_1_20C10(&d->model, &d->rot);
    fn_1_20B80(&d->model, &d->pos);
}

void *fn_1_659C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_2C = NULL;
        if (del > 0) {
            fn_1_1393C(obj);
        }
    }
    return obj;
}

M731_LINKNODE *fn_1_65F8(M731_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EC74(node, 0);
        if (del > 0) {
            fn_1_1393C(node);
        }
    }
    return node;
}

s32 lbl_1_bss_98;
s32 lbl_1_bss_9C;
s32 lbl_1_bss_A0;

void fn_1_6650(void)
{
    lbl_1_bss_98 = fn_1_28D4(2);
    lbl_1_bss_9C = 210;
    lbl_1_bss_A0 = 210;
    fn_1_1EC68(&lbl_1_bss_B0);
    fn_1_1366C(&lbl_1_bss_B0, (void (*)(void *, s32))fn_1_66DC, &lbl_1_bss_A4);
}

float lbl_1_data_1D8[3] = { 0.0f, 0.0f, 0.0f };
char lbl_1_data_1E4[] = "l_te";
char lbl_1_data_1E9[] = "r_te";
void *lbl_1_data_210[5] = { NULL, NULL, fn_1_57DC, fn_1_589C, fn_1_587C };

/* ---- part 6: the cheering crowd (66DC-75E8) ---- */

M731_LINKNODE *fn_1_66DC(M731_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EC74(node, 0);
        if (del > 0) {
            fn_1_1393C(node);
        }
    }
    return node;
}

/* A cheering fan (0x38) in the front row, in its list (lbl_1_bss_CC); copies the model of
 * the crowd (lbl_1_bss_24), which holds the three motions. */



M731_CROWD *lbl_1_bss_24;
M731_DTORLINK lbl_1_bss_C0;
M731_LINKNODE lbl_1_bss_CC;

extern void *lbl_1_data_2D4[];
extern M731_PTMF lbl_1_data_298;
extern M731_PTMF lbl_1_data_2A4;
extern M731_PTMF lbl_1_data_2B0;
extern M731_PTMF lbl_1_data_2BC;
extern M731_PTMF lbl_1_data_2C8;

const M731_FANPOS lbl_1_rodata_368 = { { { -900.0f, 50.0f, -1590.0f }, { -740.0f, 50.0f, -1590.0f }, { -80.0f, 50.0f, -1590.0f }, { 80.0f, 50.0f, -1590.0f }, { 700.0f, 50.0f, -1590.0f } } };

void fn_1_6794(M731_LINKNODE *it, M731_LINKNODE *end, void (*func)(M731_DROPPER *));
s16 fn_1_6958(M731_CROWD *crowd, u32 dataNum);
M731_FAN *fn_1_6B58(M731_FAN *fan, M731_MODEL *src, HuVecF *pos);
void fn_1_6E20(void);
void fn_1_6F0C(void);
void fn_1_6F88(M731_FAN *fan);
void fn_1_7038(M731_FAN *fan, s32 motion, u8 once);
void fn_1_769C(M731_LINKNODE *head, void (*func)(M731_FAN *));

void fn_1_6734(M731_LINKNODE *head, void (*func)(M731_DROPPER *))
{
    M731_LINKNODE *end = head;
    M731_LINKNODE *first = head->prev;
    M731_LINKNODE *f = first;
    fn_1_6794(f, end, func);
}

void fn_1_6794(M731_LINKNODE *it, M731_LINKNODE *end, void (*func)(M731_DROPPER *))
{
    while (it != end) {
        func((M731_DROPPER *)it);
        {
            M731_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

M731_CROWD *fn_1_67F4(M731_CROWD *crowd)
{
    s16 id;
    s32 i;

    fn_1_1EC68(&crowd->listener.node);
    crowd->listener.vtbl = lbl_1_data_C4;
    crowd->listener.eventId = 0;
    fn_1_1ED2C(&crowd->listener.node, &lbl_1_bss_1AC);
    lbl_1_bss_24 = crowd;
    crowd->listener.vtbl = lbl_1_data_2D4;
    crowd->motions.cap = 0;
    crowd->motions.size = 0;
    crowd->motions.data = NULL;
    fn_1_205B4(&crowd->model, 0x6D0003);
    id = crowd->model.id;
    Hu3DModelAttrSet(id, 1);
    crowd->motions.size = 0;
    fn_1_4490(&crowd->motions, 3);
    fn_1_6958(crowd, 0x6D0004);
    fn_1_6958(crowd, 0x6D0005);
    fn_1_6958(crowd, 0x6D0006);
    for (i = 0; i < 5; i++) {
        M731_FAN *fan = fn_1_1383C(sizeof(M731_FAN));
        if (fan) {
            fn_1_6B58(fan, &crowd->model, (HuVecF *)&lbl_1_rodata_368.pos[i]);
        }
    }
    return crowd;
}

s16 fn_1_6958(M731_CROWD *crowd, u32 dataNum)
{
    s16 id = crowd->model.id;
    s16 mot = Hu3DJointMotion(id, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    s16 *end = (s16 *)crowd->motions.data + crowd->motions.size;
    fn_1_40E0(&crowd->motions, end, 1, &mot);
    return mot;
}

M731_CROWD *fn_1_69F0(M731_CROWD *crowd, s16 del)
{
    if (crowd) {
        crowd->listener.vtbl = lbl_1_data_2D4;
        fn_1_6E20();
        if (&crowd->model && &crowd->model) {
            fn_1_20A18(&crowd->model, -1);
        }
        if (&crowd->motions && &crowd->motions && &crowd->motions && crowd->motions.data) {
            fn_1_1393C(crowd->motions.data);
        }
        if (&crowd->motions) {
            lbl_1_bss_24 = NULL;
        }
        if (crowd) {
            crowd->listener.vtbl = lbl_1_data_C4;
            if (crowd) {
                fn_1_1EC74(&crowd->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_1393C(crowd);
        }
    }
    return crowd;
}

void fn_1_6B10(M731_CROWD *crowd)
{
    fn_1_6F0C();
}

void fn_1_6B30(M731_CROWD *crowd, s32 ch)
{
    crowd->listener.eventId &= ~(1 << ch);
    switch (ch) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            break;
    }
}

M731_FAN *fn_1_6B58(M731_FAN *fan, M731_MODEL *src, HuVecF *pos)
{
    s16 id;
    float base;

    fn_1_1EC68(&fan->node);
    fn_1_208B4(&fan->model, src);
    fan->pos = *pos;
    fan->count = 0;
    fn_1_1ED2C(&fan->node, &lbl_1_bss_CC);
    fan->motion = -1;
    id = fan->model.id;
    Hu3DModelAttrReset(id, 1);
    Hu3DModelAttrSet(id, 0x4000);
    Hu3DModelLayerSet(id, 0);
    Hu3DModelScaleSet(id, 1.2f, 1.2f, 1.2f);
    base = fn_1_28D4(1);
    fan->wait = fn_1_4674(fn_1_240F8()) + base;
    fn_1_7038(fan, 0, 0);
    M731_SETSTATE(fan, lbl_1_data_298);
    return fan;
}

M731_LINKNODE *fn_1_6CE0(M731_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EC74(node, 0);
        if (del > 0) {
            fn_1_1393C(node);
        }
    }
    return node;
}

static inline void M731_FanFree(M731_FAN *fan)
{
    if (&fan->model && &fan->model) {
        fn_1_20A18(&fan->model, -1);
    }
    if (fan) {
        fn_1_1EC74(&fan->node, 0);
    }
}

M731_FAN *fn_1_6D38(M731_FAN *fan, s16 del)
{
    if (fan) {
        M731_FanFree(fan);
        if (del > 0) {
            fn_1_1393C(fan);
        }
    }
    return fan;
}

void fn_1_711C(M731_FAN *fan);

/* Every fan claps. */
void fn_1_6DBC(void)
{
    M731_FAN *fan = (M731_FAN *)lbl_1_bss_CC.prev;
    M731_LINKNODE *end = &lbl_1_bss_CC;

    while ((M731_LINKNODE *)fan != end) {
        fn_1_711C(fan);
        fan = (M731_FAN *)fan->node.prev;
    }
}

/* Deletes every fan. */
void fn_1_6E20(void)
{
    u8 empty;

    do {
        empty = 0;
        if (lbl_1_bss_CC.prev == &lbl_1_bss_CC && lbl_1_bss_CC.prev == lbl_1_bss_CC.next) {
            empty = 1;
        }
        if (!empty) {
            M731_FAN *fan = (M731_FAN *)lbl_1_bss_CC.next;
            if (fan) {
                M731_FanFree(fan);
                fn_1_1393C(fan);
            }
        }
    } while (!empty);
}

void fn_1_6F3C(M731_FAN *fan);

void fn_1_6F0C(void)
{
    fn_1_769C(&lbl_1_bss_CC, fn_1_6F3C);
}

void fn_1_6F3C(M731_FAN *fan)
{
    M731_CALLPTMF1(fan->state, fan);
    fn_1_6F88(fan);
    fan->count++;
}

/* Turns the fan to face the middle of the stage and places it. */
void fn_1_6F88(M731_FAN *fan)
{
    HuVecF rot;
    float ang = 180.0 * (atan2(fan->pos.x, -fan->pos.z) / 3.141592653589793);

    rot.x = 0.0f;
    rot.y = -ang;
    rot.z = 0.0f;
    fn_1_20C10(&fan->model, &rot);
    fn_1_20B80(&fan->model, &fan->pos);
}

static inline void M731_FanMotion(M731_FAN *fan, s32 motion, u32 attr)
{
    M731_CROWD *crowd = lbl_1_bss_24;
    s16 id = fan->model.id;
    s16 mot = *fn_1_4068(&crowd->motions, motion);

    if (fn_1_21D64(&fan->model) || fan->motion != motion) {
        Hu3DModelAttrReset(id, 0x40000002);
        Hu3DMotionShiftSet(id, mot, 0.0f, 8.0f, attr);
        fan->motion = motion;
    }
}

/* Plays motion (looped unless once); starts it again once it has ended. */
void fn_1_7038(M731_FAN *fan, s32 motion, u8 once)
{
    M731_CROWD *crowd = lbl_1_bss_24;
    s16 id = fan->model.id;
    s16 mot = *fn_1_4068(&crowd->motions, motion);
    u32 attr;

    if (fn_1_21D64(&fan->model) || fan->motion != motion) {
        Hu3DModelAttrReset(id, 0x40000002);
        if (!once) {
            attr = 0x40000001;
        } else {
            attr = 0;
        }
        Hu3DMotionShiftSet(id, mot, 0.0f, 8.0f, attr);
        fan->motion = motion;
    }
}

/* Claps three times. */
void fn_1_711C(M731_FAN *fan)
{
    fan->claps = 0;
    M731_FanMotion(fan, 1, 0);
    M731_SETSTATE(fan, lbl_1_data_2A4);
}

/* Idle; cheers once the game ends (event 3). */
void fn_1_7228(M731_FAN *fan)
{
    if (fn_1_1F8A0() == 3) {
        M731_SETSTATE(fan, lbl_1_data_2B0);
    } else {
        M731_FanMotion(fan, 0, 0x40000001);
    }
}

/* Clapping: after the third clap, idle again. */
void fn_1_7344(M731_FAN *fan)
{
    if (fn_1_1F8A0() == 3) {
        M731_SETSTATE(fan, lbl_1_data_2BC);
    } else if (fn_1_21D64(&fan->model)) {
        if (++fan->claps >= 3) {
            M731_SETSTATE(fan, lbl_1_data_2C8);
        } else {
            M731_FanMotion(fan, 1, 0);
        }
    }
}

/* Cheering. */
void fn_1_74C0(M731_FAN *fan)
{
    M731_FanMotion(fan, 2, 0x40000001);
}

void fn_1_7590(void)
{
    fn_1_1EC68(&lbl_1_bss_CC);
    fn_1_1366C(&lbl_1_bss_CC, (void (*)(void *, s32))fn_1_75E8, &lbl_1_bss_C0);
}

M731_PTMF lbl_1_data_298 = { 0, -1, fn_1_7228 };
M731_PTMF lbl_1_data_2A4 = { 0, -1, fn_1_7344 };
M731_PTMF lbl_1_data_2B0 = { 0, -1, fn_1_74C0 };
M731_PTMF lbl_1_data_2BC = { 0, -1, fn_1_74C0 };
M731_PTMF lbl_1_data_2C8 = { 0, -1, fn_1_7228 };
void *lbl_1_data_2D4[5] = { NULL, NULL, fn_1_69F0, fn_1_6B30, fn_1_6B10 };

/* ---- part 7: list helpers, setup (75E8-783C) ---- */

M731_LINKNODE *fn_1_75E8(M731_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EC74(node, 0);
        if (del > 0) {
            fn_1_1393C(node);
        }
    }
    return node;
}

void *fn_1_7640(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_24 = NULL;
        if (del > 0) {
            fn_1_1393C(obj);
        }
    }
    return obj;
}

void fn_1_76FC(M731_LINKNODE *it, M731_LINKNODE *end, void (*func)(M731_FAN *));

void fn_1_769C(M731_LINKNODE *head, void (*func)(M731_FAN *))
{
    M731_LINKNODE *end = head;
    M731_LINKNODE *first = head->prev;
    M731_LINKNODE *f = first;
    fn_1_76FC(f, end, func);
}

void fn_1_76FC(M731_LINKNODE *it, M731_LINKNODE *end, void (*func)(M731_FAN *))
{
    while (it != end) {
        func((M731_FAN *)it);
        {
            M731_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

void ObjectSetup(void)
{
    M731_GAME *game = fn_1_1383C(sizeof(M731_GAME));
    M731_GAME *p;

    if (game) {
        game = fn_1_2324(game);
    }
    p = game;
    fn_1_1FAEC(&p->core, 1, 0x2000);
}

s32 lbl_1_bss_D8;
s32 lbl_1_bss_DC;
s32 lbl_1_bss_E0;

void fn_1_77BC(void)
{
    lbl_1_bss_D8 = fn_1_28D4(2);
    lbl_1_bss_DC = fn_1_2208(3.5);
    lbl_1_bss_E0 = fn_1_2208(3.5);
}

/* ---- part 8: camera director, water, mic, thrown balls (783C-96E8) ---- */

/* The camera director (0x84, lbl_1_bss_40): a fixed camera that plays a camera motion for
 * the opening, then holds. */


M731_CAMDIR *lbl_1_bss_40;

extern void *lbl_1_data_3A8[];
extern M731_PTMF lbl_1_data_360;
extern M731_PTMF lbl_1_data_36C;
extern M731_PTMF lbl_1_data_378;
extern M731_PTMF lbl_1_data_384;
extern M731_PTMF lbl_1_data_390;
extern M731_PTMF lbl_1_data_39C;

const M731_CAMPOSES lbl_1_rodata_3E8 = { {
    { { 3.903316f, 687.54138f, 1420.5344f }, { -0.057182886f, 0.0f, -0.0f, 0.99836373f } },
    { { 3.903316f, 687.54138f, 1909.0111f }, { -0.043948635f, 0.0f, -0.0f, 0.99903381f } },
} };

void fn_1_7B78(M731_CAMDIR *dir);

M731_CAMDIR *fn_1_783C(M731_CAMDIR *dir)
{
    fn_1_1EC68(&dir->listener.node);
    dir->listener.vtbl = lbl_1_data_C4;
    dir->listener.eventId = 0;
    fn_1_1ED2C(&dir->listener.node, &lbl_1_bss_1AC);
    lbl_1_bss_40 = dir;
    dir->listener.vtbl = lbl_1_data_3A8;
    M731_SETSTATE(dir, lbl_1_data_360);
    fn_1_16B04(&dir->mot, 0x6D0002, 1);
    fn_1_16E8C(&dir->dbg);
    Hu3DCameraCreate(1);
    Hu3DBGColorSet(0, 0, 0);
    fn_1_16780(&dir->cam, (M731_CAMQUAT *)&lbl_1_rodata_3E8.pose[0]);
    fn_1_16780(&dir->dbg.cam, (M731_CAMQUAT *)&lbl_1_rodata_3E8.pose[1]);
    return dir;
}

M731_CAMDIR *fn_1_7954(M731_CAMDIR *dir, s16 del)
{
    if (dir) {
        dir->listener.vtbl = lbl_1_data_3A8;
        fn_1_16B9C(&dir->mot, -1);
        if (&dir->cam) {
            lbl_1_bss_40 = NULL;
        }
        if (dir) {
            dir->listener.vtbl = lbl_1_data_C4;
            if (dir) {
                fn_1_1EC74(&dir->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_1393C(dir);
        }
    }
    return dir;
}

/* Events: 0 plays the opening motion, 2 holds, 3 for the end. */
void fn_1_79FC(M731_CAMDIR *dir, s32 ch)
{
    switch (ch) {
        case 0:
            fn_1_7B78(dir);
            break;
        case 1:
            dir->listener.eventId &= ~(1 << ch);
            break;
        case 2:
            M731_SETSTATE(dir, lbl_1_data_36C);
            dir->listener.eventId &= ~(1 << ch);
            break;
        case 3:
            M731_SETSTATE(dir, lbl_1_data_378);
            break;
        case 4:
            dir->listener.eventId &= ~(1 << ch);
            break;
    }
}

void fn_1_7B20(M731_CAMDIR *dir)
{
    M731_CALLPTMF1(dir->state, dir);
    fn_1_1449C(&dir->cam, 1);
    fn_1_16EF0(&dir->dbg, 0, 1);
}

void fn_1_7B74(M731_CAMDIR *dir) { }

void fn_1_7B78(M731_CAMDIR *dir)
{
    fn_1_16C2C(&dir->mot, 1);
    M731_SETSTATE(dir, lbl_1_data_384);
}

/* Playing the opening camera motion; event 0 is done when it ends. */
void fn_1_7BE4(M731_CAMDIR *dir)
{
    fn_1_144DC(&dir->cam, 1);
    if (!fn_1_16D68(&dir->mot)) {
        dir->listener.eventId &= ~1;
        M731_SETSTATE(dir, lbl_1_data_390);
    }
}

void fn_1_7C70(M731_CAMDIR *dir) { }

void fn_1_7C74(M731_CAMDIR *dir)
{
    dir->listener.eventId &= ~8;
    M731_SETSTATE(dir, lbl_1_data_39C);
}

void *fn_1_7CC4(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_40 = NULL;
        if (del > 0) {
            fn_1_1393C(obj);
        }
    }
    return obj;
}

/* The water at the bottom of the stage (0x6254, lbl_1_bss_3C): 16 rows of 128 heights, made
 * of two sets of sine waves, drawn by a hook. */

M731_WATER *lbl_1_bss_3C;

extern void *lbl_1_data_3C0[];

void fn_1_809C(M731_WATER *water);
void fn_1_81FC(HU3D_MODEL *model, Mtx *mtx);
void fn_1_8244(M731_WATER *water, Mtx *mtx);
void fn_1_8274(M731_WATER *water, Mtx *mtx);

M731_WATER *fn_1_7D20(M731_WATER *water)
{
    HU3D_MODEL *model;

    fn_1_1EC68(&water->listener.node);
    water->listener.vtbl = lbl_1_data_C4;
    water->listener.eventId = 0;
    fn_1_1ED2C(&water->listener.node, &lbl_1_bss_1AC);
    lbl_1_bss_3C = water;
    water->listener.vtbl = lbl_1_data_3C0;
    fn_1_205B4(&water->model, 0x6D0000);
    fn_1_20DF4(&water->model, 1);
    fn_1_20F18(&water->model, 0);
    fn_1_20A60(&water->model, 0x40000040);
    water->hook = Hu3DHookFuncCreate(fn_1_81FC);
    Hu3DModelLayerSet(water->hook, 6);
    Hu3DModelCameraSet(water->hook, 1);
    Hu3DModelPosSet(water->hook, 0.0f, 0.0f, 0.0f);
    model = &Hu3DData[water->hook];
    model->hookData = water;
    fn_1_809C(water);
    Hu3DZClearLayerSet(2);
    Hu3DZClearLayerSet(3);
    Hu3DZClearLayerSet(4);
    return water;
}

M731_WATER *fn_1_7E74(M731_WATER *water, s16 del)
{
    if (water) {
        water->listener.vtbl = lbl_1_data_3C0;
        Hu3DModelKill(water->hook);
        if (&water->model && &water->model) {
            fn_1_20A18(&water->model, -1);
        }
        if (&water->model) {
            lbl_1_bss_3C = NULL;
        }
        if (water) {
            water->listener.vtbl = lbl_1_data_C4;
            if (water) {
                fn_1_1EC74(&water->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_1393C(water);
        }
    }
    return water;
}

/* Moves the waves one step. */
void fn_1_7F3C(M731_WATER *water)
{
    u32 p;
    s32 i;
    s32 j;

    for (i = 0; i < 16; i++) {
        p = water->phaseB[i];
        for (j = 0; j < 128; j++) {
            water->height[i][j] = 850.0 + water->sine[p & 0xFFF];
            p += 0x100;
        }
        water->phaseB[i] += 0x20;
    }
    for (j = 0; j < 128; j++) {
        p = water->phaseA[j];
        for (i = 0; i < 16; i++) {
            water->height[i][j] += water->sine[p & 0xFFF] * 0.5f;
            p += 0x80;
        }
        water->phaseA[j] += 0x20;
    }
}

void fn_1_8074(M731_WATER *water, s32 ch)
{
    water->listener.eventId &= ~(1 << ch);
    switch (ch) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            break;
    }
}

/* Random phases and the sine table (amplitude 5). */
void fn_1_809C(M731_WATER *water)
{
    s32 i;

    for (i = 0; i < 128; i++) {
        water->phaseA[i] = fn_1_24074() & 0xFFF;
    }
    for (i = 0; i < 16; i++) {
        water->phaseB[i] = fn_1_24074() & 0xFFF;
    }
    for (i = 0; i < 4096; i++) {
        float deg = (360.0f * i) / 4096.0 - 180.0;
        water->sine[i] = 100.0 * (0.05000000074505806 * sin((3.141592653589793 * deg) / 180.0));
    }
}

void fn_1_81FC(HU3D_MODEL *model, Mtx *mtx)
{
    M731_WATER *water;
    Hu3DModelObjDrawInit();
    water = model->hookData;
    fn_1_8244(water, mtx);
}

void fn_1_8244(M731_WATER *water, Mtx *mtx)
{
    fn_1_8274(water, mtx);
}

/* Draws the front row of the water: a light edge strip, then a strip that fades down. */
void fn_1_8274(M731_WATER *water, Mtx *mtx)
{
    float z;
    float x;
    float y;
    s32 i;

    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetNumTevStages(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    z = -1350.0f;
    z += 1500.0;
    x = -1270.0f;
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 256);
    for (i = 0; i < 128; i++) {
        y = water->height[15][i];
        GXPosition3f32(x, y, z);
        GXColor4u8(0xFF, 0xFF, 0xFF, 0xC0);
        y = water->height[15][i] - 20.0;
        GXPosition3f32(x, y, z);
        GXColor4u8(0x80, 0xC0, 0xFF, 0x40);
        x += 20.0f;
    }
    x = -1270.0f;
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 256);
    for (i = 0; i < 128; i++) {
        y = water->height[15][i] - 20.0;
        GXPosition3f32(x, y, z);
        GXColor4u8(0x80, 0xC0, 0xFF, 0x40);
        GXPosition3f32(x, -500.0f, z);
        GXColor4u8(0x00, 0x00, 0xFF, 0x20);
        x += 20.0f;
    }
}

void *fn_1_8624(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_3C = NULL;
        if (del > 0) {
            fn_1_1393C(obj);
        }
    }
    return obj;
}

/* The mic (0x1C, lbl_1_bss_E8): listens for the one word of the mic player. */

M731_MIC *lbl_1_bss_E8;

extern void *lbl_1_data_3EC[];
extern char lbl_1_data_3D8[];

M731_MIC *fn_1_8680(M731_MIC *mic, s32 padNo, u32 pads)
{
    lbl_1_bss_E8 = mic;
    fn_1_1C5C8(&mic->listener, 0);
    mic->listener.vtbl = lbl_1_data_3EC;
    mic->pads = pads;
    mic->word = -1;
    HuMCInit(0);
    mic->ctx = HuMCContextCreate(lbl_1_data_3D8);
    HuMCSessionSet(padNo);
    HuMCSelWinCreate(-10000.0f, -10002.0f);
    HuMCSelWinItemSet(0x2D0015, 4, pads);
    return mic;
}

M731_MIC *fn_1_874C(M731_MIC *mic, s16 del)
{
    if (mic) {
        mic->listener.vtbl = lbl_1_data_3EC;
        HuMCClose();
        fn_1_1C6A4(&mic->listener, 0);
        if (mic) {
            lbl_1_bss_E8 = NULL;
        }
        if (del > 0) {
            fn_1_1393C(mic);
        }
    }
    return mic;
}

void fn_1_8844(HUMC_RESPONSE *resp);

/* Starts listening. */
void fn_1_87CC(M731_MIC *mic)
{
    HuMCListenerCreate(mic->ctx, fn_1_8844, mic->pads);
}

/* Stops listening. */
void fn_1_880C(M731_MIC *mic)
{
    HuMCSessionClose();
    HuMCListenerKill();
}

/* The word heard (-1 for none). */
s32 fn_1_8830(M731_MIC *mic)
{
    return mic->word;
}

void fn_1_8838(M731_MIC *mic)
{
    mic->word = -1;
}

void fn_1_8844(HUMC_RESPONSE *resp)
{
    M731_MIC *mic = lbl_1_bss_E8;

    if (mic) {
        if (resp->result != 0 || resp->nbrWords <= 0) {
            mic->word = -1;
        } else {
            mic->word = *resp->itemP;
        }
    }
}

void *fn_1_88A8(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_E8 = NULL;
        if (del > 0) {
            fn_1_1393C(obj);
        }
    }
    return obj;
}

/* A thrown ball (0x48): falls under gravity, splashes into the water and grows as it sinks,
 * in its list (lbl_1_bss_FC). Copies the model of the shots owner (lbl_1_bss_28). */


M731_SHOTS *lbl_1_bss_28;
M731_DTORLINK lbl_1_bss_F0;
M731_LINKNODE lbl_1_bss_FC;

extern void *lbl_1_data_418[];
extern M731_PTMF lbl_1_data_400;
extern M731_PTMF lbl_1_data_40C;

const HuVecF lbl_1_rodata_4C8 = { 0.0f, 850.0f, 0.0f };

M731_SHOT *fn_1_8B2C(M731_SHOT *shot, M731_MODEL *src, HuVecF *pos, HuVecF *vel);
void fn_1_8CE8(void);
void fn_1_8DD4(void);
void fn_1_928C(M731_SHOT *shot);
void fn_1_95D0(M731_LINKNODE *head, void (*func)(M731_SHOT *));

M731_SHOTS *fn_1_8904(M731_SHOTS *shots)
{
    fn_1_1EC68(&shots->listener.node);
    shots->listener.vtbl = lbl_1_data_C4;
    shots->listener.eventId = 0;
    fn_1_1ED2C(&shots->listener.node, &lbl_1_bss_1AC);
    lbl_1_bss_28 = shots;
    shots->listener.vtbl = lbl_1_data_418;
    fn_1_205B4(&shots->model, 0x6D000A);
    fn_1_20A60(&shots->model, 1);
    return shots;
}

M731_SHOTS *fn_1_89C0(M731_SHOTS *shots, s16 del)
{
    if (shots) {
        shots->listener.vtbl = lbl_1_data_418;
        fn_1_8CE8();
        if (&shots->model) {
            if (&shots->model) {
                fn_1_20A18(&shots->model, -1);
            }
        }
        if (&shots->model) {
            lbl_1_bss_28 = NULL;
        }
        if (shots) {
            shots->listener.vtbl = lbl_1_data_C4;
            if (shots) {
                fn_1_1EC74(&shots->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_1393C(shots);
        }
    }
    return shots;
}

/* Throws a ball from pos with velocity vel. */
void fn_1_8A84(M731_SHOTS *shots, HuVecF *pos, HuVecF *vel)
{
    M731_SHOT *shot = fn_1_1383C(sizeof(M731_SHOT));
    if (shot) {
        fn_1_8B2C(shot, &shots->model, pos, vel);
    }
}

void fn_1_8AE4(M731_SHOTS *shots)
{
    fn_1_8DD4();
}

void fn_1_8B04(M731_SHOTS *shots, s32 ch)
{
    shots->listener.eventId &= ~(1 << ch);
    switch (ch) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            break;
    }
}

M731_SHOT *fn_1_8B2C(M731_SHOT *shot, M731_MODEL *src, HuVecF *pos, HuVecF *vel)
{
    fn_1_1EC68(&shot->node);
    shot->alive = 1;
    shot->done = 0;
    shot->pos = *pos;
    shot->vel = *vel;
    shot->count = 0;
    shot->scale = 0.0f;
    fn_1_208B4(&shot->model, src);
    fn_1_1ED2C(&shot->node, &lbl_1_bss_FC);
    fn_1_20DF4(&shot->model, 2);
    fn_1_20A60(&shot->model, 0x4000);
    fn_1_20A98(&shot->model, 1);
    shot->rot.x = 0.0f;
    shot->rot.y = 0.0f;
    shot->rot.z = 0.0f;
    fn_1_928C(shot);
    M731_SETSTATE(shot, lbl_1_data_400);
    return shot;
}

M731_LINKNODE *fn_1_8C90(M731_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EC74(node, 0);
        if (del > 0) {
            fn_1_1393C(node);
        }
    }
    return node;
}

static inline void M731_ShotFree(M731_SHOT *shot)
{
    if (&shot->model && &shot->model) {
        fn_1_20A18(&shot->model, -1);
    }
    if (shot) {
        fn_1_1EC74(&shot->node, 0);
    }
}

/* Deletes every ball. */
void fn_1_8CE8(void)
{
    u8 empty;

    do {
        empty = 0;
        if (lbl_1_bss_FC.prev == &lbl_1_bss_FC && lbl_1_bss_FC.prev == lbl_1_bss_FC.next) {
            empty = 1;
        }
        if (!empty) {
            M731_SHOT *shot = (M731_SHOT *)lbl_1_bss_FC.next;
            if (shot) {
                M731_ShotFree(shot);
                fn_1_1393C(shot);
            }
        }
    } while (!empty);
}

void fn_1_91E8(M731_SHOT *shot);

void fn_1_8DD4(void)
{
    fn_1_95D0(&lbl_1_bss_FC, fn_1_91E8);
}

/* The ball nearest at (in x and y); TRUE if there is one, its place in out. */
u8 fn_1_8E04(HuVecF *at, HuVecF *out)
{
    M731_SHOT *shot = (M731_SHOT *)lbl_1_bss_FC.prev;
    M731_LINKNODE *end = &lbl_1_bss_FC;
    u8 found = 0;
    double best = 80000.0;

    while ((M731_LINKNODE *)shot != end) {
        float dx = shot->pos.x - at->x;
        float dy = shot->pos.y - at->y;
        double d2 = (double)dx * dx + (double)dy * dy;
        if (best > d2) {
            best = d2;
            *out = shot->pos;
            found = 1;
        }
        shot = (M731_SHOT *)shot->node.prev;
    }
    return found;
}

/* Pushes pos out to 100 from every ball. */
void fn_1_8F00(HuVecF *pos)
{
    M731_SHOT *shot = (M731_SHOT *)lbl_1_bss_FC.prev;
    M731_LINKNODE *end = &lbl_1_bss_FC;
    float dx;
    float dy;
    float dist;

    while ((M731_LINKNODE *)shot != end) {
        dx = pos->x - shot->pos.x;
        dy = pos->y - shot->pos.y;
        dist = sqrtf(dx * dx + dy * dy);
        if (!(dist > 100.0) && 0.0 != dist) {
            pos->x = 100.0 * dx / dist + shot->pos.x;
            pos->y = 100.0 * dy / dist + shot->pos.y;
        }
        shot = (M731_SHOT *)shot->node.prev;
    }
}

void fn_1_91E8(M731_SHOT *shot)
{
    M731_CALLPTMF1(shot->state, shot);
    if (!shot->done) {
        fn_1_928C(shot);
        shot->count++;
    } else if (shot) {
        M731_ShotFree(shot);
        fn_1_1393C(shot);
    }
}

void fn_1_928C(M731_SHOT *shot)
{
    fn_1_20D74(&shot->model, shot->scale);
    fn_1_20C10(&shot->model, &shot->rot);
    fn_1_20B80(&shot->model, &shot->pos);
}

/* Falls (slowed in the water), splashes once going under 950, knocks back what it hits;
 * grows to full size in a tenth of a second; gone below -500. */
void fn_1_92D8(M731_SHOT *shot)
{
    float y;
    HuVecF splash;

    shot->vel.y -= 0.27240694444444447;
    y = shot->pos.y;
    if (shot->pos.y < 850.0) {
        shot->vel.y -= 0.05 * shot->vel.y;
    }
    PSVECAdd(&shot->pos, &shot->vel, &shot->pos);
    if (y > 950.0f && shot->pos.y <= 950.0f) {
        splash = lbl_1_rodata_4C8;
        splash.x = shot->pos.x;
        splash.z = shot->pos.z;
        fn_1_1049C(1, 0x5EE, &splash);
        fn_1_15BC(&splash);
    }
    if (y > 850.0 && shot->pos.y <= 850.0) {
        shot->vel.y *= 0.1;
    }
    if (shot->pos.y > 0.0f) {
        fn_1_9F0(&shot->pos, 1);
    }
    fn_1_B71C(&shot->pos, 30.0f);
    shot->scale = 0.5 + shot->count / fn_1_2208(0.1);
    if (shot->scale > 1.0f) {
        shot->scale = 1.0f;
    }
    if (shot->pos.y < -500.0f) {
        shot->done = 1;
    }
}

void fn_1_9518(M731_SHOT *shot)
{
    shot->alive = 0;
    M731_SETSTATE(shot, lbl_1_data_40C);
}

void fn_1_9564(M731_SHOT *shot)
{
    shot->done = 1;
}

void fn_1_9570(M731_SHOTS *shots) { }

void *fn_1_9574(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_28 = NULL;
        if (del > 0) {
            fn_1_1393C(obj);
        }
    }
    return obj;
}

void fn_1_9630(M731_LINKNODE *it, M731_LINKNODE *end, void (*func)(M731_SHOT *));

void fn_1_95D0(M731_LINKNODE *head, void (*func)(M731_SHOT *))
{
    M731_LINKNODE *end = head;
    M731_LINKNODE *first = head->prev;
    M731_LINKNODE *f = first;
    fn_1_9630(f, end, func);
}

void fn_1_9630(M731_LINKNODE *it, M731_LINKNODE *end, void (*func)(M731_SHOT *))
{
    while (it != end) {
        func((M731_SHOT *)it);
        {
            M731_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

void fn_1_9690(void)
{
    fn_1_1EC68(&lbl_1_bss_FC);
    fn_1_1366C(&lbl_1_bss_FC, (void (*)(void *, s32))fn_1_96E8, &lbl_1_bss_F0);
}

M731_PTMF lbl_1_data_360 = { 0, -1, fn_1_7B74 };
M731_PTMF lbl_1_data_36C = { 0, -1, fn_1_7C70 };
M731_PTMF lbl_1_data_378 = { 0, -1, fn_1_7C74 };
M731_PTMF lbl_1_data_384 = { 0, -1, fn_1_7BE4 };
M731_PTMF lbl_1_data_390 = { 0, -1, fn_1_7B74 };
M731_PTMF lbl_1_data_39C = { 0, -1, fn_1_7B74 };
void *lbl_1_data_3A8[6] = { NULL, NULL, fn_1_7954, fn_1_79FC, fn_1_7B20, NULL };
void *lbl_1_data_3C0[6] = { NULL, NULL, fn_1_7E74, fn_1_8074, fn_1_7F3C, NULL };
char lbl_1_data_3D8[] = "/mic/ctx/m731_words";
void *lbl_1_data_3EC[5] = { NULL, NULL, fn_1_874C, fn_1_8838, NULL };
M731_PTMF lbl_1_data_400 = { 0, -1, fn_1_92D8 };
M731_PTMF lbl_1_data_40C = { 0, -1, fn_1_9564 };
void *lbl_1_data_418[6] = { NULL, NULL, fn_1_89C0, fn_1_8B04, fn_1_8AE4, NULL };

/* ---- part 9: the players at the front (96E8-A950) ---- */

M731_LINKNODE *fn_1_96E8(M731_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EC74(node, 0);
        if (del > 0) {
            fn_1_1393C(node);
        }
    }
    return node;
}

/* A player (0x44) at the front of the stage, in its list (lbl_1_bss_120): calls one of five
 * words into the mic (a computer player picks one now and then), and each word sends in
 * something from the stage. */

s32 lbl_1_bss_108;
s32 lbl_1_bss_10C;
s32 lbl_1_bss_110;
M731_DTORLINK lbl_1_bss_114;
M731_LINKNODE lbl_1_bss_120;
s8 lbl_1_bss_128;
s8 lbl_1_bss_129;

extern M731_PTMF lbl_1_data_430;
extern char lbl_1_data_43C[];
extern M731_PTMF lbl_1_data_444;
extern M731_PTMF lbl_1_data_450;
extern M731_PTMF lbl_1_data_45C;
extern M731_PTMF lbl_1_data_468;
extern float lbl_1_data_474[4];
extern s32 lbl_1_data_484[4];
extern s32 lbl_1_data_494[8];

/* Display scale of each character's head joint. */
const float lbl_1_rodata_520[15] = { 45.0f, 60.0f, 80.0f, 40.0f, 40.0f, 80.0f, 90.0f, 10.0f, 10.0f,
    10.0f, 50.0f, 20.0f, 50.0f, 50.0f, 50.0f };
const HuVecF lbl_1_rodata_55C = { 835.0f, 1006.0f, -691.0f };
const HuVecF lbl_1_rodata_568 = { 0.0f, 45.0f, 0.0f };

M731_CALLER *fn_1_9AB4(M731_CALLER *caller, s16 del);
s16 fn_1_9BB8(M731_CALLER *caller, u32 dataNum);
void fn_1_9D28(M731_CALLER *caller);
void fn_1_9ECC(M731_CALLER *caller);
void fn_1_9F10(M731_CALLER *caller);
void fn_1_9FB4(M731_CALLER *caller);
void fn_1_A00C(M731_CALLER *caller);
void fn_1_A07C(M731_CALLER *caller, s32 motion, u8 once);
void fn_1_A134(M731_CALLER *caller);
s32 fn_1_A61C(M731_CALLER *caller);
void fn_1_A9A8(M731_LINKNODE *list, void (*func)(M731_CALLER *));

static inline u8 M731_CallerListEmpty(void)
{
    u8 empty = 0;
    if (lbl_1_bss_120.prev == &lbl_1_bss_120 && lbl_1_bss_120.prev == lbl_1_bss_120.next) {
        empty = 1;
    }
    return empty;
}

/* Deletes every player. */
void fn_1_9740(void)
{
    while (!M731_CallerListEmpty()) {
        M731_LINKNODE *node = lbl_1_bss_120.next;
        fn_1_9AB4((M731_CALLER *)node, 1);
    }
}

M731_CALLER *fn_1_97E4(M731_CALLER *caller, s32 playerNo)
{
    HSF_OBJECT *head;
    HuVecF *motPos;

    fn_1_1EC68(&caller->node);
    fn_1_23154(&caller->player, playerNo);
    fn_1_207A0(&caller->chr, fn_1_231C4(&caller->player), 1);
    fn_1_205B4(&caller->mic, 0x6D0013);
    caller->timer = 0;
    caller->frame = 0;
    caller->calling = 0;
    caller->motions.cap = 0;
    caller->motions.size = 0;
    caller->motions.data = NULL;
    fn_1_1ED2C(&caller->node, &lbl_1_bss_120);
    caller->motion = -1;
    caller->motions.size = 0;
    fn_1_4490(&caller->motions, 4);
    fn_1_9BB8(caller, 0xB00000);
    fn_1_9BB8(caller, 0xAA007B);
    fn_1_9BB8(caller, 0xB0001F);
    fn_1_9BB8(caller, 0xAA0031);
    CharMotionDataClose(fn_1_231C4(&caller->player));
    caller->pos.x = 965.0f;
    caller->pos.y = 1006.0f;
    caller->pos.z = -831.0f;
    fn_1_20DF4(&caller->chr, 1);
    fn_1_20E2C(&caller->chr, 1);
    fn_1_20B80(&caller->chr, &caller->pos);
    fn_1_20D74(&caller->chr, 1.2f);
    fn_1_20DF4(&caller->mic, 1);
    fn_1_20E2C(&caller->mic, 1);
    fn_1_20A98(&caller->mic, 0x40000001);
    fn_1_20A98(&caller->mic, 0x40000040);
    fn_1_20A60(&caller->mic, 0x40000002);
    fn_1_20A60(&caller->mic, 0x40000080);
    head = fn_1_2108C(&caller->mic, lbl_1_data_43C);
    ((float *)head)[8] = lbl_1_rodata_520[fn_1_231C4(&caller->player)];
    fn_1_20B80(&caller->mic, (HuVecF *)&lbl_1_rodata_55C);
    fn_1_20D74(&caller->mic, 1.2f);
    fn_1_20C10(&caller->mic, (HuVecF *)&lbl_1_rodata_568);
    if (!fn_1_231FC(&caller->player)) {
        M731_MIC *mic = fn_1_1383C(sizeof(M731_MIC));
        if (mic) {
            s32 padNo = *(s32 *)&caller->player;
            fn_1_8680(mic, padNo, fn_1_2315C(&caller->player));
        }
    }
    M731_SETSTATE(caller, lbl_1_data_430);
    (void)motPos;
    return caller;
}

M731_CALLER *fn_1_9AB4(M731_CALLER *caller, s16 del)
{
    if (caller) {
        if (&caller->motions && &caller->motions && &caller->motions) {
            if (caller->motions.data) {
                fn_1_1393C(caller->motions.data);
            }
        }
        if (&caller->mic && &caller->mic) {
            fn_1_20A18(&caller->mic, -1);
        }
        if (&caller->chr && &caller->chr) {
            fn_1_20A18(&caller->chr, -1);
        }
        if (caller) {
            fn_1_1EC74(&caller->node, 0);
        }
        if (del > 0) {
            fn_1_1393C(caller);
        }
    }
    return caller;
}

/* Loads a character motion into the list. */
s16 fn_1_9BB8(M731_CALLER *caller, u32 dataNum)
{
    s16 mot = CharMotionCreate(fn_1_231C4(&caller->player), dataNum);
    s16 *end = (s16 *)caller->motions.data + caller->motions.size;
    fn_1_40E0(&caller->motions, end, 1, &mot);
    return mot;
}

void fn_1_9C38(void)
{
    fn_1_A9A8(&lbl_1_bss_120, fn_1_9FB4);
    fn_1_A9A8(&lbl_1_bss_120, (void (*)(M731_CALLER *))fn_1_9C7C);
}

void fn_1_9C7C(M731_CALLER *caller)
{
    fn_1_A00C(caller);
}

/* Game over: everyone stops calling and the mic shuts. */
void fn_1_9CA4(void)
{
    M731_LINKNODE *it = lbl_1_bss_120.prev;
    M731_LINKNODE *end = &lbl_1_bss_120;
    M731_MIC *mic;

    while (it != end) {
        fn_1_9D28((M731_CALLER *)it);
        it = it->prev;
    }
    mic = lbl_1_bss_E8;
    if (mic) {
        fn_1_880C(mic);
    }
}

void fn_1_9D28(M731_CALLER *caller)
{
    if (!fn_1_231FC(&caller->player)) {
        fn_1_880C(lbl_1_bss_E8);
    }
    M731_SETSTATE(caller, lbl_1_data_444);
}

void fn_1_9DC4(M731_CALLER *caller)
{
    fn_1_A07C(caller, 4, 0);
}

/* Waiting for the start. */
void fn_1_9DF4(M731_CALLER *caller)
{
    if (fn_1_1F8A0() == 2) {
        fn_1_A134(caller);
    }
    fn_1_A07C(caller, 0, 0);
}

/* The result: the winners cheer (and are recorded), the others are sad. */
void fn_1_9E40(u8 win)
{
    M731_LINKNODE *it = lbl_1_bss_120.prev;
    M731_LINKNODE *end = &lbl_1_bss_120;

    while (it != end) {
        M731_CALLER *caller = (M731_CALLER *)it;
        if (win) {
            fn_1_9F10(caller);
            fn_1_1FDF8(*(s32 *)&caller->player);
        } else {
            fn_1_9ECC(caller);
        }
        it = it->prev;
    }
}

void fn_1_9ECC(M731_CALLER *caller)
{
    M731_SETSTATE(caller, lbl_1_data_450);
}

void fn_1_9F10(M731_CALLER *caller)
{
    M731_SETSTATE(caller, lbl_1_data_45C);
}

void fn_1_9F54(M731_CALLER *caller)
{
    fn_1_A07C(caller, 4, 0);
}

void fn_1_9F84(M731_CALLER *caller)
{
    fn_1_A07C(caller, 4, 0);
}

void fn_1_9FB4(M731_CALLER *caller)
{
    M731_CALLPTMF1(caller->state, caller);
    fn_1_1F8A0() == 2;
    caller->frame++;
}

void fn_1_A00C(M731_CALLER *caller)
{
    HuVecF rot;

    rot.x = 0.0f;
    rot.y = -45.0f;
    rot.z = 0.0f;
    fn_1_20C10(&caller->chr, &rot);
    fn_1_20B80(&caller->chr, &caller->pos);
}

void fn_1_A07C(M731_CALLER *caller, s32 motion, u8 once)
{
    s16 mot = *fn_1_4068(&caller->motions, motion);
    u32 attr;

    if (caller->motion != motion) {
        fn_1_20A98(&caller->chr, 0x40000002);
        if (!once) {
            attr = 0x40000001;
        } else {
            attr = 0;
        }
        CharMotionShiftSet(fn_1_231C4(&caller->player), mot, 0.0f, 8.0f, attr);
        caller->motion = motion;
    }
}

static inline void M731_CallerIdle(M731_CALLER *caller)
{
    s16 mot = *fn_1_4068(&caller->motions, 0);
    if (caller->motion != 0) {
        fn_1_20A98(&caller->chr, 0x40000002);
        CharMotionShiftSet(fn_1_231C4(&caller->player), mot, 0.0f, 8.0f, 0x40000001);
        caller->motion = 0;
    }
}

/* The game starts: the mic starts listening. */
void fn_1_A134(M731_CALLER *caller)
{
    if (!fn_1_231FC(&caller->player)) {
        fn_1_87CC(lbl_1_bss_E8);
    }
    M731_CallerIdle(caller);
    M731_SETSTATE(caller, lbl_1_data_468);
}

/* Playing: on a word, plays the calling motion and the mic's motion, and sends in the one
 * the word names; then waits for the call to end. */
void fn_1_A234(M731_CALLER *caller)
{
    s32 word = -1;

    if (caller->calling) {
        if (fn_1_21D64(&caller->chr)) {
            caller->calling = 0;
            M731_CallerIdle(caller);
        }
        return;
    }
    if (fn_1_231FC(&caller->player)) {
        word = fn_1_A61C(caller);
    } else {
        word = fn_1_8830(lbl_1_bss_E8);
    }
    if (word < 0) {
        return;
    }
    caller->calling = 1;
    {
        s16 mot = *fn_1_4068(&caller->motions, 1);
        if (caller->motion != 1) {
            fn_1_20A98(&caller->chr, 0x40000002);
            CharMotionShiftSet(fn_1_231C4(&caller->player), mot, 0.0f, 8.0f, 0);
            caller->motion = 1;
        }
    }
    fn_1_21914(&caller->mic, 0.0f);
    fn_1_20A98(&caller->mic, 0x40000002);
    fn_1_20A98(&caller->mic, 0x40000080);
    switch (word) {
        case 0:
            fn_1_5DF0();
            break;
        case 1:
            fn_1_EBA0();
            break;
        case 2:
            fn_1_326C();
            break;
        case 3:
            fn_1_5044();
            break;
        case 4:
            fn_1_6DBC();
            break;
    }
}

/* The computer's call timing for each level: a random wait plus a minimum (made once). */
static inline void M731_ComWaitSet(M731_CALLER *caller)
{
    s16 level;
    float r;

    if (lbl_1_bss_128 == 0) {
        lbl_1_data_474[0] = fn_1_4674(4.0f);
        lbl_1_data_474[1] = fn_1_4674(3.0f);
        lbl_1_data_474[2] = fn_1_4674(2.0f);
        lbl_1_data_474[3] = fn_1_4674(1.0f);
        lbl_1_bss_128 = 1;
    }
    if (lbl_1_bss_129 == 0) {
        lbl_1_data_484[0] = fn_1_4674(2.0f);
        lbl_1_data_484[1] = fn_1_4674(1.5f);
        lbl_1_data_484[2] = fn_1_4674(1.0f);
        lbl_1_data_484[3] = fn_1_4674(1.0f);
        lbl_1_bss_129 = 1;
    }
    level = fn_1_23228(&caller->player);
    r = fn_1_240F8();
    caller->timer = lbl_1_data_484[level] + (s32)(lbl_1_data_474[level] * r);
}

void fn_1_A43C(M731_CALLER *caller)
{
    M731_ComWaitSet(caller);
}

/* The computer's word: one of the table at random once its wait runs out (-1 before). */
s32 fn_1_A61C(M731_CALLER *caller)
{
    s32 word = -1;

    if (--caller->timer < 0) {
        M731_ComWaitSet(caller);
        word = lbl_1_data_494[fn_1_24074() & 7];
    }
    return word;
}

M731_LINKNODE *fn_1_A83C(M731_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EC74(node, 0);
        if (del > 0) {
            fn_1_1393C(node);
        }
    }
    return node;
}

void fn_1_A894(void)
{
    lbl_1_bss_108 = fn_1_28D4(2);
    lbl_1_bss_10C = fn_1_2208(3.5);
    lbl_1_bss_110 = fn_1_2208(3.5);
    fn_1_1EC68(&lbl_1_bss_120);
    fn_1_1366C(&lbl_1_bss_120, (void (*)(void *, s32))fn_1_A950, &lbl_1_bss_114);
}

M731_PTMF lbl_1_data_430 = { 0, -1, fn_1_9DF4 };
char lbl_1_data_43C[8] = "ashi2";
M731_PTMF lbl_1_data_444 = { 0, -1, fn_1_9DC4 };
M731_PTMF lbl_1_data_450 = { 0, -1, fn_1_9F84 };
M731_PTMF lbl_1_data_45C = { 0, -1, fn_1_9F54 };
M731_PTMF lbl_1_data_468 = { 0, -1, fn_1_A234 };
float lbl_1_data_474[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
s32 lbl_1_data_484[4] = { 0, 0, 0, 0 };
s32 lbl_1_data_494[8] = { 0, 0, 1, 1, 2, 3, 3, 4 };

/* ---- part 10: the players in the air (A950-D92C) ---- */

M731_LINKNODE *fn_1_A950(M731_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EC74(node, 0);
        if (del > 0) {
            fn_1_1393C(node);
        }
    }
    return node;
}

void fn_1_AA08(M731_LINKNODE *it, M731_LINKNODE *end, void (*func)(M731_CALLER *));

void fn_1_A9A8(M731_LINKNODE *list, void (*func)(M731_CALLER *))
{
    M731_LINKNODE *end = list;
    M731_LINKNODE *first = list->prev;
    fn_1_AA08(first, end, func);
}

void fn_1_AA08(M731_LINKNODE *it, M731_LINKNODE *end, void (*func)(M731_CALLER *))
{
    while (it != end) {
        func((M731_CALLER *)it);
        it = it->prev;
    }
}

/* A dodger (0xB8): one of the three players flying over the water, steered with the stick
 * (or by the computer); a ball, a walker or a flyer that touches it knocks it out, and it
 * falls into the water. In its list (lbl_1_bss_148). */


s32 lbl_1_bss_130;
s32 lbl_1_bss_134;
s32 lbl_1_bss_138;
M731_DTORLINK lbl_1_bss_13C;
M731_LINKNODE lbl_1_bss_148;
float lbl_1_bss_150;
s8 lbl_1_bss_154;
float lbl_1_bss_158;
s8 lbl_1_bss_15C;

extern M731_PTMF lbl_1_data_528;
extern M731_PTMF lbl_1_data_534;
extern M731_PTMF lbl_1_data_540;
extern M731_PTMF lbl_1_data_54C;
extern M731_PTMF lbl_1_data_558;
extern M731_PTMF lbl_1_data_564;
extern M731_PTMF lbl_1_data_570;
extern M731_PTMF lbl_1_data_57C;
extern s32 lbl_1_data_588[4][16];

/* Where the three start. */
const M731_SLOTPOS lbl_1_rodata_5B8 = { { { -400.0f, 400.0f, 0.0f }, { 0.0f, 200.0f, 0.0f }, { 400.0f, 400.0f, 0.0f } } };
const HuVecF lbl_1_rodata_690 = { 0.0f, 0.0f, 0.0f };

M731_DODGER *fn_1_AFCC(M731_DODGER *d, s16 del);
s16 fn_1_B0AC(M731_DODGER *d, u32 dataNum);
void fn_1_B1D4(M731_DODGER *d);
void fn_1_B1FC(M731_DODGER *d);
void fn_1_B824(M731_DODGER *d);
void fn_1_B938(M731_DODGER *d);
void fn_1_B9B8(M731_DODGER *d);
void fn_1_BA3C(M731_DODGER *d);
void fn_1_BDE0(M731_DODGER *d);
void fn_1_BE84(M731_DODGER *d, s32 motion, u8 once);
void fn_1_C230(M731_DODGER *d);
u8 fn_1_C5F4(M731_DODGER *d, HuVecF *stick);
void fn_1_C808(M731_DODGER *d, HuVecF *stick);
void fn_1_C91C(M731_DODGER *d);
u8 fn_1_CD58(M731_DODGER *d, HuVecF *dir);
void fn_1_D5DC(M731_DODGER *d, HuVecF *dir);
void fn_1_D984(M731_LINKNODE *list, void (*func)(M731_DODGER *));
u8 fn_1_E9FC(HuVecF *at, HuVecF *out);

static inline void M731_VecSetD(HuVecF *v, double x, double y, double z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* The start of slot. */
void fn_1_AA68(HuVecF *out, s32 slot)
{
    M731_SLOTPOS pos = lbl_1_rodata_5B8;
    M731_VecSetD(out, pos.pos[slot].x, pos.pos[slot].y, pos.pos[slot].z);
}

static inline u8 M731_DodgerListEmpty(void)
{
    u8 empty = 0;
    if (lbl_1_bss_148.prev == &lbl_1_bss_148 && lbl_1_bss_148.prev == lbl_1_bss_148.next) {
        empty = 1;
    }
    return empty;
}

/* Deletes every dodger. */
void fn_1_AB38(void)
{
    while (!M731_DodgerListEmpty()) {
        M731_LINKNODE *node = lbl_1_bss_148.next;
        fn_1_AFCC((M731_DODGER *)node, 1);
    }
}

static inline void M731_DodgerMotion(M731_DODGER *d, s32 motion, u32 attr)
{
    s16 mot = *fn_1_4068(&d->motions, motion);
    if (d->motion != motion) {
        fn_1_20A98(&d->model, 0x40000002);
        CharMotionShiftSet(d->charNo, mot, 0.0f, fn_1_4674(0.4f), attr);
        d->motion = motion;
    }
}

M731_DODGER *fn_1_ABDC(M731_DODGER *d, s32 playerNo, s32 slot)
{
    s32 padNo;
    s32 i;

    fn_1_1EC68(&d->node);
    d->playerNo = playerNo;
    d->slot = slot;
    d->unk54 = 0;
    fn_1_207A0(&d->model, GwPlayerConf[playerNo].charNo, 1);
    d->out = 0;
    d->comTimer = 0;
    d->frame = 0;
    d->hidden = 0;
    d->vibrate = 0;
    d->motions.cap = 0;
    d->motions.size = 0;
    d->motions.data = NULL;
    fn_1_1ED2C(&d->node, &lbl_1_bss_148);
    d->charNo = GwPlayerConf[playerNo].charNo;
    d->comDif = GwPlayerConf[playerNo].comDif;
    if (GwPlayerConf[playerNo].type != 0) {
        padNo = -1;
    } else {
        padNo = GwPlayerConf[playerNo].padNo;
    }
    d->padNo = padNo;
    d->motion = 0;
    d->motions.size = 0;
    fn_1_4490(&d->motions, 4);
    fn_1_B0AC(d, 0xAA0020);
    fn_1_B0AC(d, 0xAA0021);
    fn_1_B0AC(d, 0xB0001B);
    fn_1_B0AC(d, 0xAA0022);
    CharMotionDataClose(d->charNo);
    i = d->slot;
    {
        M731_SLOTPOS pos = lbl_1_rodata_5B8;
        M731_VecSetD(&d->pos, pos.pos[i].x, pos.pos[i].y, pos.pos[i].z);
    }
    fn_1_20DF4(&d->model, 3);
    fn_1_20E2C(&d->model, 1);
    fn_1_20B80(&d->model, &d->pos);
    fn_1_20D74(&d->model, 1.2f);
    fn_1_20A60(&d->model, 0x40000001);
    d->prev = d->pos;
    d->rot.x = 0.0f;
    d->rot.y = 0.0f;
    d->rot.z = 0.0f;
    d->pitch = 0.0f;
    d->yaw = 0.0f;
    d->unk4C = 0.0f;
    d->step.x = 0.0f;
    d->step.y = 0.0f;
    d->step.z = 0.0f;
    d->delta.x = 0.0f;
    d->delta.y = 0.0f;
    d->delta.z = 0.0f;
    fn_1_C91C(d);
    M731_SETSTATE(d, lbl_1_data_528);
    CharMotionSet(d->charNo, *fn_1_4068(&d->motions, 0));
    return d;
}

M731_DODGER *fn_1_AFCC(M731_DODGER *d, s16 del)
{
    if (d) {
        if (&d->motions && &d->motions && &d->motions) {
            if (d->motions.data) {
                fn_1_1393C(d->motions.data);
            }
        }
        if (&d->model && &d->model) {
            fn_1_20A18(&d->model, -1);
        }
        if (d) {
            fn_1_1EC74(&d->node, 0);
        }
        if (del > 0) {
            fn_1_1393C(d);
        }
    }
    return d;
}

/* Loads a character motion into the list. */
s16 fn_1_B0AC(M731_DODGER *d, u32 dataNum)
{
    s16 mot = CharMotionCreate(d->charNo, dataNum);
    s16 *end = (s16 *)d->motions.data + d->motions.size;
    fn_1_40E0(&d->motions, end, 1, &mot);
    return mot;
}

/* Updates the dodgers, then moves the first to the end so that none is always first. */
void fn_1_B128(void)
{
    M731_LINKNODE *first;

    fn_1_D984(&lbl_1_bss_148, fn_1_B938);
    fn_1_D984(&lbl_1_bss_148, fn_1_B1D4);
    fn_1_D984(&lbl_1_bss_148, fn_1_B1FC);
    first = lbl_1_bss_148.prev;
    if (first != &lbl_1_bss_148) {
        fn_1_1ECD8(first);
        fn_1_1ED2C(first, &lbl_1_bss_148);
    }
}

void fn_1_B1D4(M731_DODGER *d)
{
    fn_1_BA3C(d);
}

void fn_1_B1FC(M731_DODGER *d)
{
    fn_1_B9B8(d);
    PSVECSubtract(&d->pos, &d->prev, &d->delta);
    d->prev = d->pos;
}

/* TRUE once all three are out. */
u8 fn_1_B254(void)
{
    M731_LINKNODE *it = lbl_1_bss_148.prev;
    M731_LINKNODE *end = &lbl_1_bss_148;
    s32 count = 0;

    while (it != end) {
        if (((M731_DODGER *)it)->out) {
            count++;
        }
        it = it->prev;
    }
    return count >= 3;
}

u8 fn_1_B2D8(void)
{
    M731_LINKNODE *it = lbl_1_bss_148.prev;
    M731_LINKNODE *end = &lbl_1_bss_148;
    s32 count = 0;

    while (it != end) {
        M731_LINKNODE *cur;
        if (((M731_DODGER *)it)->out) {
            count++;
        }
        cur = it;
        it = cur->prev;
    }
    return count >= 3;
}

/* Time up: the ones still flying turn to face front. */
void fn_1_B364(void)
{
    M731_LINKNODE *it = lbl_1_bss_148.prev;
    M731_LINKNODE *end = &lbl_1_bss_148;

    while (it != end) {
        M731_DODGER *d = (M731_DODGER *)it;
        if (!d->out) {
            M731_SETSTATE(d, lbl_1_data_534);
        }
        it = it->prev;
    }
}

/* The place of the first one still flying; FALSE (and zero) if none is. */
u8 fn_1_B404(HuVecF *out)
{
    M731_LINKNODE *it = lbl_1_bss_148.prev;
    M731_LINKNODE *end = &lbl_1_bss_148;

    while (it != end) {
        M731_DODGER *d = (M731_DODGER *)it;
        if (!d->out) {
            *out = d->pos;
            return 1;
        }
        it = it->prev;
    }
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    return 0;
}

void fn_1_B4C0(M731_DODGER *d) { }

/* Turns to face front, then waits. */
void fn_1_B4C4(M731_DODGER *d)
{
    float dy;
    float dx;
    float ady;
    float adx;

    dy = fn_1_B8(0.0f, d->rot.y, 5.3333335f);
    d->rot.y += dy;
    dx = fn_1_B8(0.0f, d->rot.x, 5.3333335f);
    d->rot.x += dx;
    if (dy < 0.0f) {
        ady = -dy;
    } else {
        ady = dy;
    }
    if (ady < 0.01f) {
        if (dx < 0.0f) {
            adx = -dx;
        } else {
            adx = dx;
        }
        if (adx < 0.01f) {
            fn_1_BE84(d, 0, 0);
            goto done;
        }
    }
    fn_1_BE84(d, 1, 0);
done:
    d->stick = 0.0f;
}

/* Waiting for the start. */
void fn_1_B628(M731_DODGER *d)
{
    if (fn_1_1F8A0() == 2) {
        M731_SETSTATE(d, lbl_1_data_540);
    }
    fn_1_BE84(d, 0, 0);
}

/* The result: the ones still flying cheer; everyone is recorded. */
void fn_1_B6A4(void)
{
    M731_LINKNODE *it = lbl_1_bss_148.prev;
    M731_LINKNODE *end = &lbl_1_bss_148;

    while (it != end) {
        M731_DODGER *d = (M731_DODGER *)it;
        if (!d->out) {
            fn_1_B824(d);
        }
        fn_1_1FDF8(d->playerNo);
        it = it->prev;
    }
}

/* Knocks out every one still flying within 35 + radius of at (in x and y). */
void fn_1_B71C(HuVecF *at, float radius)
{
    M731_LINKNODE *it;
    M731_LINKNODE *end;
    double r;

    if (fn_1_1F8A0() == 2) {
        it = lbl_1_bss_148.prev;
        end = &lbl_1_bss_148;
        r = 35.0 + radius;
        while (it != end) {
            M731_DODGER *d = (M731_DODGER *)it;
            if (!d->out) {
                float dx = at->x - d->pos.x;
                float dy = at->y - d->pos.y;
                double d2 = (double)dx * dx + (double)dy * dy;
                if (d2 < r * r) {
                    fn_1_C230(d);
                }
            }
            it = it->prev;
        }
    }
}

void fn_1_B824(M731_DODGER *d)
{
    fn_1_BE84(d, 3, 1);
    M731_SETSTATE(d, lbl_1_data_54C);
}

/* Cheering: once the motion ends, loops its last part. */
void fn_1_B894(M731_DODGER *d)
{
    if (fn_1_21D64(&d->model)) {
        fn_1_219BC(&d->model, 35.0f, 75.0f);
        fn_1_20A60(&d->model, 0x40000001);
        M731_SETSTATE(d, lbl_1_data_558);
    }
}

void fn_1_B938(M731_DODGER *d)
{
    M731_CALLPTMF1(d->state, d);
    if (fn_1_1F8A0() == 2 && d->vibrate > 0) {
        d->vibrate--;
        omVibrate(d->playerNo, 20, 20, 0);
    }
    d->frame++;
}

/* Sparkles (always once out, now and then while flying), then the model. */
void fn_1_B9B8(M731_DODGER *d)
{
    if (!d->hidden) {
        if (d->out) {
            fn_1_9F0(&d->pos, 3);
        } else if ((fn_1_24074() & 0x1F) == 0) {
            fn_1_9F0(&d->pos, 3);
        }
    }
    fn_1_20C10(&d->model, &d->rot);
    fn_1_20B80(&d->model, &d->pos);
}

/* Pushes two flying dodgers apart to 200 between them. */
void fn_1_BA3C(M731_DODGER *d)
{
    M731_LINKNODE *it;
    M731_LINKNODE *end;

    if (d->out) {
        return;
    }
    it = lbl_1_bss_148.prev;
    end = &lbl_1_bss_148;
    while (it != end) {
        M731_DODGER *o = (M731_DODGER *)it;
        if (d != o && !o->out) {
            float dx = o->pos.x - d->pos.x;
            float dy = o->pos.y - d->pos.y;
            double dist = sqrtf(dx * dx + dy * dy);
            if (!(dist > 200.0) && 0.0 != dist) {
                double px = 200.0 * dx / dist;
                double py = 200.0 * dy / dist;
                double mx = 0.5 * (o->pos.x + d->pos.x);
                double my = 0.5 * (o->pos.y + d->pos.y);
                px *= 0.5;
                py *= 0.5;
                d->pos.x = mx - px;
                d->pos.y = my - py;
                o->pos.x = mx + px;
                o->pos.y = my + py;
                fn_1_BDE0(d);
                fn_1_BDE0(o);
            }
        }
        it = it->prev;
    }
}

static inline void M731_DodgerClamp(M731_DODGER *d)
{
    if (d->pos.y < 0.0f) {
        d->pos.y = 0.0f;
    }
    if (d->pos.y > 840.0) {
        d->pos.y = 840.0f;
    }
    if (d->pos.x < -800.0f) {
        d->pos.x = -800.0f;
    }
    if (d->pos.x > 800.0f) {
        d->pos.x = 800.0f;
    }
}

/* Keeps it inside the stage. */
void fn_1_BDE0(M731_DODGER *d)
{
    M731_DodgerClamp(d);
}

void fn_1_BE84(M731_DODGER *d, s32 motion, u8 once)
{
    s16 mot = *fn_1_4068(&d->motions, motion);
    u32 attr;

    if (d->motion != motion) {
        fn_1_20A98(&d->model, 0x40000002);
        if (!once) {
            attr = 0x40000001;
        } else {
            attr = 0;
        }
        CharMotionShiftSet(d->charNo, mot, 0.0f, fn_1_4674(0.4f), attr);
        d->motion = motion;
    }
}

void fn_1_BF40(M731_DODGER *d)
{
    M731_DodgerMotion(d, 0, 0x40000001);
    M731_SETSTATE(d, lbl_1_data_564);
}

/* Flying: steers by the stick, with the flying motion while it moves. */
void fn_1_C020(M731_DODGER *d)
{
    u8 unused = 0;
    HuVecF stick;

    fn_1_C808(d, &stick);
    if (fn_1_C5F4(d, &stick)) {
        if (CharMotionShiftIDGet(d->charNo) < 0) {
            M731_DodgerMotion(d, 1, 0x40000001);
        }
    } else {
        if (CharMotionShiftIDGet(d->charNo) < 0) {
            M731_DodgerMotion(d, 0, 0x40000001);
        }
    }
    M731_DodgerClamp(d);
    (void)unused;
}

/* Hit: knocked out, with a sound and a short rumble. */
void fn_1_C230(M731_DODGER *d)
{
    fn_1_1049C(1, 0x5F5, &d->pos);
    d->vibrate = fn_1_4674(0.2f);
    d->out = 1;
    M731_SETSTATE(d, lbl_1_data_570);
}

/* Knocked out: spins and is thrown off the side it is on, falling. */
void fn_1_C2C8(M731_DODGER *d)
{
    float side;

    d->rot.x += fn_1_B8(0.0f, d->rot.x, 2.0f);
    d->rot.y += 320.0 / fn_1_4674(1.0f);
    if (d->rot.y > 180.0) {
        d->rot.y -= 360.0f;
    }
    if (lbl_1_bss_154 == 0) {
        lbl_1_bss_150 = 20.0 / fn_1_4674(1.0f);
        lbl_1_bss_154 = 1;
    }
    side = 1.0f;
    if (d->pos.x < 0.0f) {
        side = -side;
    }
    d->step.x = d->delta.x + lbl_1_bss_150 * side;
    d->step.y = d->delta.y - lbl_1_bss_150;
    d->step.x -= 0.05 * d->delta.x;
    d->step.y -= 0.05 * d->delta.y;
    d->pos.x += d->step.x;
    d->pos.y += d->step.y;
    if (d->pos.y < -500.0) {
        d->pos.y = -500.0f;
    }
    if (d->pos.x > 1100.0f || d->pos.x < -1100.0f) {
        M731_SETSTATE(d, lbl_1_data_57C);
    }
    M731_DodgerMotion(d, 2, 0x40000001);
}

/* Gone off the side. */
void fn_1_C5B8(M731_DODGER *d)
{
    d->hidden = 1;
    fn_1_20A60(&d->model, 1);
}

/* Moves by the stick, leaning and turning with it; TRUE if the stick is pushed. */
u8 fn_1_C5F4(M731_DODGER *d, HuVecF *stick)
{
    float maxStep;

    d->stick = PSVECMag(stick);
    maxStep = 2.0f;
    d->pitch = -50.0f * stick->y;
    if (stick->y < 0.01f) {
        maxStep = 2.0f;
    }
    d->rot.x += fn_1_B8(d->pitch, d->rot.x, maxStep);
    d->yaw = 90.0f * stick->x;
    d->rot.y += fn_1_B8(d->yaw, d->rot.y, 2.0f);
    if (lbl_1_bss_15C == 0) {
        lbl_1_bss_158 = 20.0 / fn_1_4674(1.0f);
        lbl_1_bss_15C = 1;
    }
    d->step.x = d->delta.x + lbl_1_bss_158 * stick->x;
    d->step.y = d->delta.y + lbl_1_bss_158 * stick->y;
    d->step.x -= 0.05 * d->delta.x;
    d->step.y -= 0.05 * d->delta.y;
    d->pos.x += d->step.x;
    d->pos.y += d->step.y;
    if (d->stick < 0.01f) {
        return 0;
    }
    return 1;
}

/* The stick, or the computer's steering, while the game is on. */
void fn_1_C808(M731_DODGER *d, HuVecF *stick)
{
    double x;
    double y;

    stick->x = 0.0f;
    stick->y = 0.0f;
    stick->z = 0.0f;
    if (fn_1_1F8A0() == 2) {
        x = 0.0f;
        y = 0.0f;
        if (d->padNo < 0) {
            fn_1_D5DC(d, stick);
        } else {
            x = HuPadStkXf[d->padNo];
            y = HuPadStkYf[d->padNo];
            stick->x = x;
            stick->y = y;
            stick->z = 0.0f;
        }
    }
}

/* The computer picks a new way to play (by its level), for a random time; roaming picks a
 * place to go. */
static inline void M731_ComModeSet(M731_DODGER *d)
{
    float r;

    d->comMode = lbl_1_data_588[d->comDif][fn_1_24074() & 0xF];
    r = fn_1_240F8();
    r = fn_1_4674(2.0f) * r;
    d->comTimer = fn_1_4674(0.5f) + r;
    if (d->comMode & 1) {
        d->comTarget.x = fn_1_24158(-800.0f, 800.0f);
        d->comTarget.y = fn_1_24158(0.0f, 840.0f);
    }
}

void fn_1_C91C(M731_DODGER *d)
{
    M731_ComModeSet(d);
}

static inline u8 M731_NearerSet(s32 cur, HuVecF *from, HuVecF *cand, HuVecF *best)
{
    u8 set = 0;
    if (cur < 0) {
        *best = *cand;
        set = 1;
    } else {
        float bx = best->x - from->x;
        float by = best->y - from->y;
        float cx = cand->x - from->x;
        float cy = cand->y - from->y;
        if ((double)bx * bx + (double)by * by > (double)cx * cx + (double)cy * cy) {
            *best = *cand;
            set = 1;
        }
    }
    return set;
}

/* Puts cand in best if there is none yet (cur < 0) or it is nearer to from. */
u8 fn_1_CA10(s32 cur, HuVecF *from, HuVecF *cand, HuVecF *best)
{
    return M731_NearerSet(cur, from, cand, best);
}

static inline s32 M731_NearestThreat(M731_DODGER *d, HuVecF *best)
{
    s32 kind = -1;
    HuVecF ball;
    HuVecF other;

    if (fn_1_30F0(&d->pos, best)) {
        kind = 0;
    }
    if (fn_1_8E04(&d->pos, &ball)) {
        if (M731_NearerSet(kind, &d->pos, &ball, best)) {
            kind = 1;
        }
    }
    if (fn_1_E9FC(&d->pos, &other)) {
        if (M731_NearerSet(kind, &d->pos, &other, best)) {
            kind = 2;
        }
    }
    return kind;
}

/* The nearest danger: 0 a walker, 1 a ball, 2 the other; -1 for none. */
s32 fn_1_CB00(M731_DODGER *d, HuVecF *out)
{
    return M731_NearestThreat(d, out);
}

/* The computer's steering toward its target (dodging away from the nearest danger, and
 * keeping clear of a flyer at its height on harder levels); TRUE once it is there. */
u8 fn_1_CD58(M731_DODGER *d, HuVecF *dir)
{
    HuVecF best;
    HuVecF up;
    HuVecF flyer;
    Mtx rot;
    float dy;
    float ady;
    double len;

    if (d->comMode >= 2) {
        best = lbl_1_rodata_690;
        if (M731_NearestThreat(d, &best) >= 0) {
            dir->x = d->pos.x - best.x;
            dir->y = d->pos.y - best.y;
            if (fabs(dir->x) < 0.1 && fabs(dir->y) < 0.1) {
                up.x = 0.0f;
                up.y = 1.0f;
                up.z = 0.0f;
                PSMTXRotRad(rot, 'z', 0.017453292f * (360.0f * fn_1_240F8() - 180.0f));
                PSMTXMultVec(rot, &up, dir);
            } else {
                PSVECNormalize(dir, dir);
            }
            d->comTarget.x = d->pos.x + 200.0 * dir->x;
            d->comTarget.y = d->pos.y + 200.0 * dir->y;
            if (d->comTarget.x < -800.0f) {
                d->comTarget.x = 100.0f + best.x;
            }
            if (d->comTarget.x > 800.0f) {
                d->comTarget.x = best.x - 100.0f;
            }
            if (d->comTarget.y < 0.0f) {
                d->comTarget.y = 0.0f;
            }
            if (d->comTarget.y > 840.0) {
                d->comTarget.y = 840.0f;
            }
            d->comMode = 3;
        }
    }
    if (d->comDif > 0 && fn_1_4DE0(&d->pos, &flyer)) {
        dy = flyer.y - d->pos.y;
        if (dy < 0.0f) {
            ady = -dy;
        } else {
            ady = dy;
        }
        if (ady < 150.0) {
            if (flyer.y - d->pos.y > 0.0f) {
                d->comTarget.y = flyer.y - 200.0f;
                if (d->comTarget.y < 0.0f) {
                    d->comTarget.y = 200.0f + flyer.y;
                }
            } else {
                d->comTarget.y = 200.0f + flyer.y;
                if (d->comTarget.y > 840.0) {
                    d->comTarget.y = flyer.y - 200.0f;
                }
            }
        }
    }
    dir->x = d->comTarget.x - d->pos.x;
    dir->y = d->comTarget.y - d->pos.y;
    dir->z = 0.0f;
    if (fabs(dir->x) < 10.0 && fabs(dir->y) < 10.0) {
        dir->x = 0.0f;
        dir->y = 0.0f;
        dir->z = 0.0f;
        return 1;
    }
    len = sqrtf(dir->x * dir->x + dir->y * dir->y);
    PSVECNormalize(dir, dir);
    if (len < 25.0) {
        len /= 25.0;
        dir->x *= len;
        dir->y *= len;
    }
    return 0;
}

/* The computer: picks a new way to play when its time is up; holding or dodging stays where
 * it is, roaming picks a new way once there. */
void fn_1_D5DC(M731_DODGER *d, HuVecF *dir)
{
    if (--d->comTimer < 0) {
        M731_ComModeSet(d);
    }
    switch (d->comMode) {
        case 0:
        case 2:
            d->comTarget = d->pos;
            fn_1_CD58(d, dir);
            break;
        case 1:
        case 3:
            if (fn_1_CD58(d, dir)) {
                M731_ComModeSet(d);
            }
            break;
    }
}

M731_LINKNODE *fn_1_D818(M731_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EC74(node, 0);
        if (del > 0) {
            fn_1_1393C(node);
        }
    }
    return node;
}

void fn_1_D870(void)
{
    lbl_1_bss_130 = fn_1_28D4(2);
    lbl_1_bss_134 = fn_1_2208(3.5);
    lbl_1_bss_138 = fn_1_2208(3.5);
    fn_1_1EC68(&lbl_1_bss_148);
    fn_1_1366C(&lbl_1_bss_148, (void (*)(void *, s32))fn_1_D92C, &lbl_1_bss_13C);
}

M731_PTMF lbl_1_data_528 = { 0, -1, fn_1_B628 };
M731_PTMF lbl_1_data_534 = { 0, -1, fn_1_B4C4 };
M731_PTMF lbl_1_data_540 = { 0, -1, fn_1_C020 };
M731_PTMF lbl_1_data_54C = { 0, -1, fn_1_B894 };
M731_PTMF lbl_1_data_558 = { 0, -1, fn_1_B4C0 };
M731_PTMF lbl_1_data_564 = { 0, -1, fn_1_C020 };
M731_PTMF lbl_1_data_570 = { 0, -1, fn_1_C2C8 };
M731_PTMF lbl_1_data_57C = { 0, -1, fn_1_C5B8 };
s32 lbl_1_data_588[4][16] = {
    { 0, 0, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3 },
    { 0, 1, 2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3 },
    { 1, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3 },
    { 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3 },
};

/* ---- part 11: the gliders (D92C-F398) ---- */

M731_LINKNODE *fn_1_D92C(M731_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EC74(node, 0);
        if (del > 0) {
            fn_1_1393C(node);
        }
    }
    return node;
}

void fn_1_D9E4(M731_LINKNODE *it, M731_LINKNODE *end, void (*func)(M731_DODGER *));

void fn_1_D984(M731_LINKNODE *list, void (*func)(M731_DODGER *))
{
    M731_LINKNODE *end = list;
    M731_LINKNODE *first = list->prev;
    fn_1_D9E4(first, end, func);
}

void fn_1_D9E4(M731_LINKNODE *it, M731_LINKNODE *end, void (*func)(M731_DODGER *))
{
    while (it != end) {
        func((M731_DODGER *)it);
        it = it->prev;
    }
}

/* A glider (0x58): crosses the stage from one side to the other, bobbing up and down, and
 * knocks out the dodgers it touches. Up to three are sent in at a time; in their list
 * (lbl_1_bss_178). */

/* The gliders' owner (0x10, lbl_1_bss_30). */

M731_GLIDERS *lbl_1_bss_30;
s32 lbl_1_bss_160;
s32 lbl_1_bss_164;
s32 lbl_1_bss_168;
M731_DTORLINK lbl_1_bss_16C;
M731_LINKNODE lbl_1_bss_178;

extern void *lbl_1_data_700[];

M731_GLIDER *fn_1_DBF0(M731_GLIDER *g);
s16 fn_1_DE0C(M731_GLIDER *g, u32 dataNum);
void fn_1_DEA4(void);
void fn_1_DFC4(void);
void fn_1_E320(M731_GLIDER *g);
void fn_1_E348(M731_GLIDER *g);
void fn_1_E370(M731_GLIDER *g);
void fn_1_E398(M731_GLIDER *g);
void fn_1_E440(M731_GLIDER *g);
void fn_1_E940(M731_GLIDER *g, s32 motion, u8 once);
void fn_1_EC88(M731_GLIDER *g, s32 i);
void fn_1_EE60(M731_GLIDER *g);
void fn_1_F2D8(M731_LINKNODE *list, void (*func)(M731_GLIDER *));

M731_GLIDERS *fn_1_DA44(M731_GLIDERS *gs)
{
    s32 i;
    u8 *base;

    fn_1_1EC68(&gs->listener.node);
    gs->listener.vtbl = lbl_1_data_C4;
    gs->listener.eventId = 0;
    fn_1_1ED2C(&gs->listener.node, &lbl_1_bss_1AC);
    base = (u8 *)gs + 0x10;
    if (base) {
        base -= 0x10;
    }
    lbl_1_bss_30 = (M731_GLIDERS *)base;
    gs->listener.vtbl = lbl_1_data_700;
    for (i = 0; i < 6; i++) {
        M731_GLIDER *g = fn_1_1383C(sizeof(M731_GLIDER));
        if (g) {
            fn_1_DBF0(g);
        }
    }
    return gs;
}

M731_GLIDERS *fn_1_DB08(M731_GLIDERS *gs, s16 del)
{
    if (gs) {
        gs->listener.vtbl = lbl_1_data_700;
        fn_1_DEA4();
        if ((u8 *)gs + 0x10) {
            lbl_1_bss_30 = NULL;
        }
        if (gs) {
            gs->listener.vtbl = lbl_1_data_C4;
            if (gs) {
                fn_1_1EC74(&gs->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_1393C(gs);
        }
    }
    return gs;
}

void fn_1_DBA8(M731_GLIDERS *gs)
{
    fn_1_DFC4();
}

void fn_1_DBC8(M731_GLIDERS *gs, s32 ch)
{
    gs->listener.eventId &= ~(1 << ch);
    switch (ch) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            break;
    }
}

M731_GLIDER *fn_1_DBF0(M731_GLIDER *g)
{
    fn_1_1EC68(&g->node);
    g->motions.cap = 0;
    g->motions.size = 0;
    g->motions.data = NULL;
    fn_1_205B4(&g->model, 0x6D000B);
    g->gone = 1;
    g->count = 0;
    fn_1_1ED2C(&g->node, &lbl_1_bss_178);
    g->motions.size = 0;
    fn_1_4490(&g->motions, 1);
    fn_1_DE0C(g, 0x6D000C);
    g->pos.x = g->pos.y = g->pos.z = 0.0f;
    g->rot.x = g->rot.y = g->rot.z = 0.0f;
    g->motion = -1;
    fn_1_20DF4(&g->model, 2);
    fn_1_20E2C(&g->model, 1);
    fn_1_20A60(&g->model, 1);
    fn_1_20A60(&g->model, 0x4000);
    fn_1_E940(g, 0, 0);
    return g;
}

static inline void M731_GliderFree(M731_GLIDER *g)
{
    if (&g->model && &g->model) {
        fn_1_20A18(&g->model, -1);
    }
    if (&g->motions && &g->motions && &g->motions) {
        if (g->motions.data) {
            fn_1_1393C(g->motions.data);
        }
    }
    if (g) {
        fn_1_1EC74(&g->node, 0);
    }
}

M731_GLIDER *fn_1_DD2C(M731_GLIDER *g, s16 del)
{
    if (g) {
        M731_GliderFree(g);
        if (del > 0) {
            fn_1_1393C(g);
        }
    }
    return g;
}

/* Loads a motion into the list. */
s16 fn_1_DE0C(M731_GLIDER *g, u32 dataNum)
{
    s16 id = g->model.id;
    s16 mot = Hu3DJointMotion(id, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    s16 *end = (s16 *)g->motions.data + g->motions.size;
    fn_1_40E0(&g->motions, end, 1, &mot);
    return mot;
}

/* Deletes every glider. */
void fn_1_DEA4(void)
{
    u8 empty;

    do {
        empty = 0;
        if (lbl_1_bss_178.prev == &lbl_1_bss_178 && lbl_1_bss_178.prev == lbl_1_bss_178.next) {
            empty = 1;
        }
        if (!empty) {
            M731_GLIDER *g = (M731_GLIDER *)lbl_1_bss_178.next;
            if (g) {
                M731_GliderFree(g);
                fn_1_1393C(g);
            }
        }
    } while (!empty);
}

void fn_1_DFC4(void)
{
    fn_1_F2D8(&lbl_1_bss_178, fn_1_E320);
    fn_1_F2D8(&lbl_1_bss_178, fn_1_E348);
    fn_1_F2D8(&lbl_1_bss_178, fn_1_E370);
}

/* Pushes p out to 100 from every glider on the stage. */
void fn_1_E01C(HuVecF *p)
{
    M731_LINKNODE *it = lbl_1_bss_178.prev;
    M731_LINKNODE *end = &lbl_1_bss_178;

    while (it != end) {
        M731_GLIDER *g = (M731_GLIDER *)it;
        if (!g->gone) {
            float dx = p->x - g->pos.x;
            float dy = p->y - (g->pos.y + g->bob);
            double dist = sqrtf(dx * dx + dy * dy);
            if (!(dist > 100.0) && 0.0 != dist) {
                double px = 100.0 * dx / dist;
                double py = 100.0 * dy / dist;
                p->x = px + g->pos.x;
                p->y = py + (g->pos.y + g->bob);
            }
        }
        it = it->prev;
    }
}

void fn_1_E320(M731_GLIDER *g)
{
    fn_1_EE60(g);
}

void fn_1_E348(M731_GLIDER *g)
{
    fn_1_E440(g);
}

void fn_1_E370(M731_GLIDER *g)
{
    fn_1_E398(g);
}

void fn_1_E398(M731_GLIDER *g)
{
    HuVecF pos = g->pos;
    pos.y += g->bob;
    fn_1_20C10(&g->model, &g->rot);
    fn_1_20B80(&g->model, &pos);
}

static inline void M731_GliderClamp(M731_GLIDER *g)
{
    if (g->pos.y + g->bob > 840.0) {
        g->pos.y = 840.0 - g->bob;
    }
}

/* Keeps it below the top. */
void fn_1_E400(M731_GLIDER *g)
{
    M731_GliderClamp(g);
}

/* Pushes two gliders apart to 100 between them, and out from the balls. */
void fn_1_E440(M731_GLIDER *g)
{
    M731_LINKNODE *it;
    M731_LINKNODE *end;
    HuVecF p;
    HuVecF before;

    if (g->gone) {
        return;
    }
    it = lbl_1_bss_178.prev;
    end = &lbl_1_bss_178;
    while (it != end) {
        M731_GLIDER *o = (M731_GLIDER *)it;
        if (g != o && !o->gone) {
            double oy = o->pos.y + o->bob;
            double gy = g->pos.y + g->bob;
            float dx = o->pos.x - g->pos.x;
            double dy = oy - gy;
            double dist = sqrt(dx * dx + dy * dy);
            if (!(dist > 100.0) && 0.0 != dist) {
                double px = 100.0 * dx / dist;
                double py = 100.0 * dy / dist;
                double mx = 0.5 * (o->pos.x + g->pos.x);
                double my = 0.5 * (oy + gy);
                px *= 0.5;
                py *= 0.5;
                g->pos.x = mx - px;
                g->pos.y += (my - py) - gy;
                o->pos.x = mx + px;
                o->pos.y += (my + py) - oy;
                M731_GliderClamp(g);
                M731_GliderClamp(o);
            }
        }
        it = it->prev;
    }
    p = g->pos;
    p.y += g->bob;
    before = p;
    fn_1_8F00(&p);
    g->pos.x += p.x - before.x;
    g->pos.y += p.y - before.y;
    M731_GliderClamp(g);
}

void fn_1_E940(M731_GLIDER *g, s32 motion, u8 once)
{
    s16 id = g->model.id;
    s16 mot = *fn_1_4068(&g->motions, motion);
    u32 attr;

    if (g->motion != motion) {
        Hu3DModelAttrReset(id, 0x40000002);
        if (!once) {
            attr = 0x40000001;
        } else {
            attr = 0;
        }
        Hu3DMotionShiftSet(id, mot, 0.0f, 8.0f, attr);
        g->motion = motion;
    }
}

/* The nearest glider on the stage (in x and y); TRUE if there is one, its place in out. */
u8 fn_1_E9FC(HuVecF *at, HuVecF *out)
{
    M731_LINKNODE *it = lbl_1_bss_178.prev;
    M731_LINKNODE *end = &lbl_1_bss_178;
    u8 found = 0;
    double best = 80000.0;

    while (it != end) {
        M731_GLIDER *g = (M731_GLIDER *)it;
        if (!g->gone) {
            HuVecF pos = g->pos;
            float dx;
            float dy;
            double d2;
            pos.y += g->bob;
            dx = pos.x - at->x;
            dy = pos.y - at->y;
            d2 = (double)dx * dx + (double)dy * dy;
            if (best > d2) {
                best = d2;
                *out = pos;
                found = 1;
            }
        }
        it = it->prev;
    }
    return found;
}

/* How many are off the stage. */
s32 fn_1_EB2C(void)
{
    M731_LINKNODE *it = lbl_1_bss_178.prev;
    M731_LINKNODE *end = &lbl_1_bss_178;
    s32 count = 0;

    while (it != end) {
        if (((M731_GLIDER *)it)->gone) {
            count++;
        }
        it = it->prev;
    }
    return count;
}

/* Sends in three gliders, if three are free; TRUE if it did. */
u8 fn_1_EBA0(void)
{
    M731_LINKNODE *it = lbl_1_bss_178.prev;
    M731_LINKNODE *end = &lbl_1_bss_178;
    s32 count = 0;
    s32 i;

    while (it != end) {
        M731_LINKNODE *cur;
        if (((M731_GLIDER *)it)->gone) {
            count++;
        }
        cur = it;
        it = cur->prev;
    }
    if (count < 3) {
        return 0;
    }
    it = lbl_1_bss_178.prev;
    end = &lbl_1_bss_178;
    i = 0;
    while (it != end) {
        if (((M731_GLIDER *)it)->gone) {
            fn_1_EC88((M731_GLIDER *)it, i);
            i++;
            if (i > 2) {
                break;
            }
        }
        it = it->prev;
    }
    return 1;
}

/* Sends one in from a random side, spaced by i, at a random height. */
void fn_1_EC88(M731_GLIDER *g, s32 i)
{
    g->gone = 0;
    if (fn_1_24074() & 1) {
        g->right = 1;
        g->pos.x = -1000.0 - 100.0 * (1.5 * i);
        fn_1_F798(0x5EF);
    } else {
        g->right = 0;
        g->pos.x = 1000.0 + 100.0 * (1.5 * i);
        fn_1_F798(0x5F0);
    }
    g->pos.y = fn_1_24158(100.0f, 740.0f);
    g->pos.z = 0.0f;
    g->unk34 = g->bob = g->unk3C = 0.0f;
    g->unk2C = g->unk30 = 0.0f;
    g->unk4C = 0;
    g->speed = 350.0f / fn_1_4674(1.0f);
    g->timer = fn_1_4674(2.0f * fn_1_240F8());
}

/* Crosses, bobbing on a 2-second cycle, and knocks out the dodgers it touches. */
void fn_1_EE60(M731_GLIDER *g)
{
    float t;
    float ang;
    HuVecF pos;

    if (g->gone) {
        fn_1_20A60(&g->model, 1);
        return;
    }
    fn_1_20A98(&g->model, 1);
    if (g->right) {
        g->pos.x += g->speed;
        if (g->pos.x > 1000.0f) {
            g->gone = 1;
        }
        g->rot.y = 90.0f;
    } else {
        g->pos.x -= g->speed;
        if (g->pos.x < -1000.0f) {
            g->gone = 1;
        }
        g->rot.y = -90.0f;
    }
    g->timer++;
    if ((float)g->timer > fn_1_4674(2.0f)) {
        g->timer = 0;
    }
    t = (float)g->timer / fn_1_4674(2.0f);
    ang = 360.0 * (t - 0.5);
    g->bob = 100.0 * sin((3.141592653589793 * ang) / 180.0);
    {
        s16 id = g->model.id;
        s16 mot = *fn_1_4068(&g->motions, 0);
        if (g->motion != 0) {
            Hu3DModelAttrReset(id, 0x40000002);
            Hu3DMotionShiftSet(id, mot, 0.0f, 8.0f, 0x40000001);
            g->motion = 0;
        }
    }
    pos = g->pos;
    pos.y += g->bob;
    fn_1_B71C(&pos, 30.0f);
    g->count++;
}

void *fn_1_F110(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_30 = NULL;
        if (del > 0) {
            fn_1_1393C(obj);
        }
    }
    return obj;
}

M731_LINKNODE *fn_1_F16C(M731_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EC74(node, 0);
        if (del > 0) {
            fn_1_1393C(node);
        }
    }
    return node;
}

void fn_1_F1C4(void)
{
    lbl_1_bss_160 = fn_1_28D4(2);
    lbl_1_bss_164 = fn_1_2208(3.5);
    lbl_1_bss_168 = fn_1_2208(3.5);
    fn_1_1EC68(&lbl_1_bss_178);
    fn_1_1366C(&lbl_1_bss_178, (void (*)(void *, s32))fn_1_F280, &lbl_1_bss_16C);
}

M731_LINKNODE *fn_1_F280(M731_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EC74(node, 0);
        if (del > 0) {
            fn_1_1393C(node);
        }
    }
    return node;
}

void fn_1_F338(M731_LINKNODE *it, M731_LINKNODE *end, void (*func)(M731_GLIDER *));

void fn_1_F2D8(M731_LINKNODE *list, void (*func)(M731_GLIDER *))
{
    M731_LINKNODE *end = list;
    M731_LINKNODE *first = list->prev;
    fn_1_F338(first, end, func);
}

void fn_1_F338(M731_LINKNODE *it, M731_LINKNODE *end, void (*func)(M731_GLIDER *))
{
    while (it != end) {
        func((M731_GLIDER *)it);
        it = it->prev;
    }
}

void *lbl_1_data_700[5] = { NULL, NULL, fn_1_DB08, fn_1_DBC8, fn_1_DBA8 };

__declspec(section ".ctors") static void (*const lbl_1_ctors[])(void) = {
    fn_1_1E84,
    fn_1_28DC,
    fn_1_45B8,
    fn_1_555C,
    fn_1_6650,
    fn_1_7590,
    fn_1_77BC,
    fn_1_9690,
    fn_1_A894,
    fn_1_D870,
    fn_1_F1C4,
};
