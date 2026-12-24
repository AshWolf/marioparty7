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
void * fn_1_5614();
void * fn_1_56CC();
void * fn_1_572C();
void * fn_1_57DC();
void * fn_1_587C();
void * fn_1_589C();
void * fn_1_58C4();
void * fn_1_5A04();
void * fn_1_5AE4();
void * fn_1_5B7C();
void * fn_1_5C9C();
void * fn_1_5CCC();
void * fn_1_5CF4();
void * fn_1_5D34();
void * fn_1_5DF0();
void * fn_1_5E6C();
void * fn_1_5FA4();
void * fn_1_659C();
void * fn_1_65F8();
void * fn_1_6650();
void * fn_1_66DC();
void * fn_1_6734();
void * fn_1_6794();
void * fn_1_67F4();
void * fn_1_6958();
void * fn_1_69F0();
void * fn_1_6B10();
void * fn_1_6B30();
void * fn_1_6B58();
void * fn_1_6CE0();
void * fn_1_6D38();
void * fn_1_6DBC();
void * fn_1_6E20();
void * fn_1_6F0C();
void * fn_1_6F3C();
void * fn_1_6F88();
void * fn_1_7038();
void * fn_1_711C();
void * fn_1_7228();
void * fn_1_7344();
void * fn_1_74C0();
void * fn_1_7590();
void * fn_1_75E8();
void * fn_1_7640();
void * fn_1_769C();
void * fn_1_76FC();
void * ObjectSetup();
void * fn_1_77BC();
void * fn_1_783C();
void * fn_1_7954();
void * fn_1_79FC();
void * fn_1_7B20();
void * fn_1_7B74();
void * fn_1_7B78();
void * fn_1_7BE4();
void * fn_1_7C70();
void * fn_1_7C74();
void * fn_1_7CC4();
void * fn_1_7D20();
void * fn_1_7E74();
void * fn_1_7F3C();
void * fn_1_8074();
void * fn_1_809C();
void * fn_1_81FC();
void * fn_1_8244();
void * fn_1_8274();
void * fn_1_8624();
void * fn_1_8680();
void * fn_1_874C();
void * fn_1_87CC();
void * fn_1_880C();
void * fn_1_8830();
void * fn_1_8838();
void * fn_1_8844();
void * fn_1_88A8();
void * fn_1_8904();
void * fn_1_89C0();
void * fn_1_8A84();
void * fn_1_8AE4();
void * fn_1_8B04();
void * fn_1_8B2C();
void * fn_1_8C90();
void * fn_1_8CE8();
void * fn_1_8DD4();
void * fn_1_8E04();
void * fn_1_8F00();
void * fn_1_91E8();
void * fn_1_928C();
void * fn_1_92D8();
void * fn_1_9518();
void * fn_1_9564();
void * fn_1_9570();
void * fn_1_9574();
void * fn_1_95D0();
void * fn_1_9630();
void * fn_1_9690();
void * fn_1_96E8();
void * fn_1_9740();
void * fn_1_97E4();
void * fn_1_9AB4();
void * fn_1_9BB8();
void * fn_1_9C38();
void * fn_1_9C7C();
void * fn_1_9CA4();
void * fn_1_9D28();
void * fn_1_9DC4();
void * fn_1_9DF4();
void * fn_1_9E40();
void * fn_1_9ECC();
void * fn_1_9F10();
void * fn_1_9F54();
void * fn_1_9F84();
void * fn_1_9FB4();
void * fn_1_A00C();
void * fn_1_A07C();
void * fn_1_A134();
void * fn_1_A234();
void * fn_1_A43C();
void * fn_1_A61C();
void * fn_1_A83C();
void * fn_1_A894();
void * fn_1_A950();
void * fn_1_A9A8();
void * fn_1_AA08();
void * fn_1_AA68();
void * fn_1_AB38();
void * fn_1_ABDC();
void * fn_1_AFCC();
void * fn_1_B0AC();
void * fn_1_B128();
void * fn_1_B1D4();
void * fn_1_B1FC();
u8 fn_1_B254();
u8 fn_1_B2D8();
void * fn_1_B364();
u8 fn_1_B404();
void * fn_1_B4C0();
void * fn_1_B4C4();
void * fn_1_B628();
void * fn_1_B6A4();
void * fn_1_B71C();
void * fn_1_B824();
void * fn_1_B894();
void * fn_1_B938();
void * fn_1_B9B8();
void * fn_1_BA3C();
void * fn_1_BDE0();
void * fn_1_BE84();
void * fn_1_BF40();
void * fn_1_C020();
void * fn_1_C230();
void * fn_1_C2C8();
void * fn_1_C5B8();
void * fn_1_C5F4();
void * fn_1_C808();
void * fn_1_C91C();
void * fn_1_CA10();
void * fn_1_CB00();
void * fn_1_CD58();
void * fn_1_D5DC();
void * fn_1_D818();
void * fn_1_D870();
void * fn_1_D92C();
void * fn_1_D984();
void * fn_1_D9E4();
void * fn_1_DA44();
void * fn_1_DB08();
void * fn_1_DBA8();
void * fn_1_DBC8();
void * fn_1_DBF0();
void * fn_1_DD2C();
void * fn_1_DE0C();
void * fn_1_DEA4();
void * fn_1_DFC4();
void * fn_1_E01C();
void * fn_1_E320();
void * fn_1_E348();
void * fn_1_E370();
void * fn_1_E398();
void * fn_1_E400();
void * fn_1_E440();
void * fn_1_E940();
void * fn_1_E9FC();
void * fn_1_EB2C();
void * fn_1_EBA0();
void * fn_1_EC88();
void * fn_1_EE60();
void * fn_1_F110();
void * fn_1_F16C();
void * fn_1_F1C4();
void * fn_1_F280();
void * fn_1_F2D8();
void * fn_1_F338();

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
