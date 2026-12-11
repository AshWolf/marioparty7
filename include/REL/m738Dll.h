#ifndef _REL_M738DLL_H
#define _REL_M738DLL_H

#include "math.h"
#include "string.h"
#include "dolphin.h"
#include "game/object.h"
#include "game/hu3d.h"
#include "game/data.h"
#include "game/memory.h"
#include "game/sprite.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/mg/colman.h"

/* Random value in [0, 1) and in [-1, 1) */
#define M738_RANDF() ((1.0 / 65536) * (float)(s32)(u16)frand())
#define M738_RANDS() ((1.0 / 32768) * (float)((u16)frand() - 32768))

/* math.h pieces for files that include REL/nomath.h */
#ifdef _REL_NOMATH_H
extern int __float_nan[];
extern int __float_huge[];

static inline double sqrt(double x)
{
    if (x > 0.0) {
        double guess = __frsqrte(x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    }
    else if (x == 0) {
        return 0;
    }
    else if (x) {
        return *(float *)__float_nan;
    }
    return *(float *)__float_huge;
}

static inline int __fpclassifyf(float x)
{
    switch ((*(s32 *)&x) & 0x7F800000) {
        case 0x7F800000:
            if ((*(s32 *)&x) & 0x007FFFFF) {
                return 1;
            }
            else {
                return 2;
            }
        case 0:
            if ((*(s32 *)&x) & 0x007FFFFF) {
                return 5;
            }
            else {
                return 3;
            }
    }
    return 4;
}

static inline float atan2f(float y, float x)
{
    return (float)atan2(y, x);
}

#endif

#define M738_ISNAN(x) (__fpclassifyf(x) == 1)
#define M738_ISINF(x) (__fpclassifyf(x) == 2)

/* main.c (all .bss lives there) */
extern OMOBJMAN *lbl_1_bss_DE4;
extern OMOBJ *lbl_1_bss_DE0;
extern OMOBJ *lbl_1_bss_DE8;
extern OMOBJ *lbl_1_bss_DF0;
s32 fn_1_F88(void);
s32 fn_1_FD4(void);

/* d.c */
s32 fn_1_C498(void);

/* e.c: snow/smoke particles */
void fn_1_C814(OMOBJMAN *objman);
void fn_1_C8C4(void);
void fn_1_C8C8(OMOBJ *obj);
void fn_1_C8F0(OMOBJ *obj);
void fn_1_CA20(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_CC38(OMOBJ *obj);
void fn_1_CE34(OMOBJ *obj);
void fn_1_CF40(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_D164(HuVecF *pos, HuVecF *vel);
void fn_1_D224(float rate);
void fn_1_D254(HuVecF *pos, HuVecF *vel);

/* f.c: timer and per-player point counters */
typedef struct M738TimerPoint_s {
    s32 value; /* 0x00 */
    s32 timer; /* 0x04 */
    s16 animId[2]; /* 0x08 */
} M738_TIMERPOINT;

typedef struct M738TimerWork_s {
    M738_TIMERPOINT point[2]; /* 0x00 */
    s32 pointMode; /* 0x18 */
    s32 mode; /* 0x1C */
    float tpLvl; /* 0x20 */
    s32 time; /* 0x24 */
    s16 boxId; /* 0x28 */
    s16 grpId; /* 0x2A */
    MGSCORE *score[3]; /* 0x2C */
} M738_TIMERWORK;

void fn_1_D318(OMOBJMAN *objman);
void fn_1_D3A0(void);
void fn_1_D3A4(OMOBJ *obj);
void fn_1_D3E0(OMOBJ *obj);
void fn_1_D418(OMOBJ *obj);
void fn_1_D5F0(OMOBJ *obj);
void fn_1_D910(OMOBJ *obj);
void fn_1_DC1C(s32 no, s32 add);
s32 fn_1_DCA8(s32 no);
s32 fn_1_DCDC(void);

/* g.c: collision manager (same file as m773Dll colman.c) */
/* Collision body as the game's colman returns it (only the fields used here) */
typedef struct M738ColBody_s {
    u8 pad0[0xC];
    s32 unkC;
    u8 pad10[0xC];
    void *unk1C;
    void *unk20;
    u8 pad24[0xC];
    u32 attr;
    u8 pad34[0x1C];
    s16 pointNum;
    COLBODY_POINT point[5];
} M738_COLBODY;

typedef struct M738ColParam_s {
    u8 pad0[0xC];
    s32 unkC;
    u8 pad10[0xC];
    void *unk1C;
    void *unk20;
    void (*hook)(M738_COLBODY *body, void *user);
    void *user;
    u8 pad2C[0x1C];
} M738_COLPARAM;

typedef struct M738ColSeg_s {
    HuVecF pos;
    s32 valid;
    HuVecF mid;
    float len;
    float sinA;
    float cosA;
    float sinB;
    float cosB;
} M738_COLSEG;

typedef struct M738Col_s M738_COL;
typedef void (*M738_COLHOOK)(M738_COL *col, M738_COL *other);

struct M738Col_s {
    u32 flags;
    u32 mask;
    u32 id;
    s32 no;
    s32 type;
    void *user;
    void *owner;
    void (*func)(void *user);
    s32 hit;
    union {
        struct {
            M738_COLHOOK hook;
            HuVecF *pos;
            HuVecF *vel;
            HuVecF oldPos;
            HuVecF oldVel;
            float radius;
            float unk4C;
            float height;
            float weight;
            s32 unk58;
            s32 unk5C;
            s32 colOn;
            s32 colNo;
            M738_COLPARAM param;
            void *ground;
            void *oldGround;
            u16 meshNo;
            HuVecF colOfs;
            HuVecF normal;
            u32 attr;
        } actor;
        struct {
            HuVecF center;
            float radius;
            s32 inside;
        } cyl;
        struct {
            s32 axis;
            s32 init;
            s32 closed;
            float unk30;
            M738_COLSEG *seg;
            s32 segNum;
            HuVecF unk3C;
            HuVecF unk48;
            HuVecF unk54;
        } poly;
        struct {
            s32 mdlNo;
            u32 mask;
            s32 mdlId;
        } map;
    } u;
};

typedef struct M738ColWork_s {
    M738_COL *actor[11];
    M738_COL *obj[20];
} M738_COLWORK;

void fn_1_DD0C(OMOBJMAN *objman);
void fn_1_DD94(void);
void fn_1_DD98(OMOBJ *obj);
void fn_1_DDD4(OMOBJ *obj);
void fn_1_DF8C(OMOBJ *obj);
s32 fn_1_E7A8(M738_COL *a, M738_COL *b);
s32 fn_1_EB90(M738_COL *a, M738_COL *b);
s32 fn_1_EE70(M738_COL *a, M738_COL *b);
s32 fn_1_F01C(M738_COL *a, M738_COL *b);
void fn_1_F6DC(M738_COL *col);
void fn_1_F8B4(M738_COLBODY *body, void *user);
s32 fn_1_F9C0(M738_COL *col);
s32 fn_1_FA38(M738_COL *col);
void fn_1_FAB0(s32 no);
M738_COL *fn_1_FB14(s32 no);
M738_COL *fn_1_FB84(u32 id, s32 no);

#endif
