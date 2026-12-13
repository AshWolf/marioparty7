#ifndef _REL_M770DLL_H
#define _REL_M770DLL_H

#include "math.h"
#include "string.h"
#include "dolphin.h"
#include "game/object.h"
#include "game/hu3d.h"
#include "game/data.h"
#include "game/memory.h"
#include "game/sprite.h"
#include "game/frand.h"

/* Random value in [0, 1) and in [-1, 1) */
#define M770_RANDF() ((1.0 / 65536) * (float)(s32)(u16)frand())
#define M770_RANDS() ((1.0 / 32768) * (float)((u16)frand() - 32768))

#include "game/mg/colman.h"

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

#define M770_ISNAN(x) (__fpclassifyf(x) == 1)
#define M770_ISINF(x) (__fpclassifyf(x) == 2)

void fn_800821B0(void);

/* Collision body as the game's colman returns it (only the fields used here) */
typedef struct M770ColBody_s {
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
} M770_COLBODY;

typedef struct M770ColParam_s {
    u8 pad0[0xC];
    s32 unkC;
    u8 pad10[0xC];
    void *unk1C;
    void *unk20;
    void (*hook)(M770_COLBODY *body, void *user);
    void *user;
    u8 pad2C[0x1C];
} M770_COLPARAM;

typedef struct M770ColSeg_s {
    HuVecF pos;
    s32 valid;
    HuVecF mid;
    float len;
    float sinA;
    float cosA;
    float sinB;
    float cosB;
} M770_COLSEG;

typedef struct M770Col_s M770_COL;
typedef void (*M770_COLHOOK)(M770_COL *col, M770_COL *other);

struct M770Col_s {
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
            M770_COLHOOK hook;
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
            M770_COLPARAM param;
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
            M770_COLSEG *seg;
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

typedef struct M770ColWork_s {
    M770_COL *actor[300];
    M770_COL *obj[10];
} M770_COLWORK;

/* b.c */
void fn_1_56E4(HuVecF *a, HuVecF *b, float t, HuVecF *out);

/* f.c (colman) */
void fn_1_DF1C(OMOBJMAN *objman);
void fn_1_DFA4(void);
void fn_1_DFA8(OMOBJ *obj);
void fn_1_DFE4(OMOBJ *obj);
void fn_1_E19C(OMOBJ *obj);
s32 fn_1_E9B8(M770_COL *a, M770_COL *b);
s32 fn_1_EDC0(M770_COL *a, M770_COL *b);
s32 fn_1_F0A0(M770_COL *a, M770_COL *b);
s32 fn_1_F278(M770_COL *a, M770_COL *b);
void fn_1_F92C(M770_COL *col);
void fn_1_FB04(M770_COLBODY *body, void *user);
s32 fn_1_FC10(M770_COL *col);
s32 fn_1_FC88(M770_COL *col);
void fn_1_FD00(s32 no);
M770_COL *fn_1_FD64(s32 no);
M770_COL *fn_1_FDD4(u32 id, s32 no);

#endif
