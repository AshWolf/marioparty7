#ifndef _REL_M773DLL_H
#define _REL_M773DLL_H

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
#define M773_RANDF() ((1.0 / 65536) * (float)(s32)(u16)frand())
#define M773_RANDS() ((1.0 / 32768) * (float)((u16)frand() - 32768))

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

#define M773_ISNAN(x) (__fpclassifyf(x) == 1)
#define M773_ISINF(x) (__fpclassifyf(x) == 2)

void fn_800821B0(void);

/* Collision body as the game's colman returns it (only the fields used here) */
typedef struct M773ColBody_s {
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
} M773_COLBODY;

typedef struct M773ColParam_s {
    u8 pad0[0xC];
    s32 unkC;
    u8 pad10[0xC];
    void *unk1C;
    void *unk20;
    void (*hook)(M773_COLBODY *body, void *user);
    void *user;
    u8 pad2C[0x1C];
} M773_COLPARAM;

typedef struct M773ColSeg_s {
    HuVecF pos;
    s32 valid;
    HuVecF mid;
    float len;
    float sinA;
    float cosA;
    float sinB;
    float cosB;
} M773_COLSEG;

typedef struct M773Col_s M773_COL;
typedef void (*M773_COLHOOK)(M773_COL *col, M773_COL *other);

struct M773Col_s {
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
            M773_COLHOOK hook;
            HuVecF *pos;
            HuVecF *vel;
            HuVecF oldPos;
            HuVecF oldVel;
            float radius;
            u8 pad4C[8];
            float weight;
            s32 unk58;
            s32 unk5C;
            s32 colOn;
            s32 colNo;
            M773_COLPARAM param;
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
            M773_COLSEG *seg;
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

typedef struct M773ColWork_s {
    M773_COL *actor[50];
    M773_COL *obj[300];
} M773_COLWORK;

typedef struct M773Line_s {
    s32 active;
    HuVecF start;
    HuVecF end;
} M773_LINE;

/* main.c */
typedef struct M773CamPos_s {
    HuVecF pos;
    HuVecF target;
    float zoom;
} M773_CAMPOS;

typedef struct M773CamView_s {
    u8 unk0[0xC];
    M773_CAMPOS pos; /* 0xC */
    HuVecF rot; /* 0x28 */
    u8 unk34[0x98 - 0x34];
    s32 mode; /* 0x98 */
    s32 time; /* 0x9C */
    u8 unkA0[0xB8 - 0xA0];
} M773_CAMVIEW;

typedef struct M773CamWork_s {
    u8 unk0[0xC];
    HuVecF target; /* 0xC */
    u8 unk18[0x20 - 0x18];
    M773_CAMVIEW view[1]; /* 0x20 */
} M773_CAMWORK;

typedef struct M773Lerp_s {
    HuVecF pos;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
} M773_LERP;

void fn_1_AE0(M773_LERP *a, M773_LERP *b, M773_LERP *out, float t);
void fn_1_BA0(OMOBJ *obj, u32 camNo, s32 viewNo);
s32 fn_1_D7C(s32 no);
void fn_1_D94(s32 no);
void fn_1_DB0(s32 no);
void fn_1_DCC(s32 no, HuVecF *pos);
void fn_1_DF8(s32 no, HuVecF *pos);
s32 fn_1_E24(void);
s32 fn_1_E44(s32 no);
void fn_1_E5C(u32 no, s32 a, s32 b);

/* b.c */
void fn_1_E8C(OMOBJMAN *objman);
void fn_1_F54(OMOBJMAN *objman, HuVecF *a, HuVecF *b, void *param);
void fn_1_163C(OMOBJMAN *objman, s32 num, float fov, float near, float far, float unk, void *param);
void fn_1_2098(u32 camNo, HuVecF *target, M773_CAMPOS *pos, float a, float b);
void fn_1_2340(void (*func)(OMOBJ *obj, u32 camNo, s32 viewNo));
void fn_1_3768(OMOBJMAN *objman, void *param);
float fn_1_500C(float a, float b, float t);

/* c.c */
void fn_1_6BD8(OMOBJMAN *objman);
void fn_1_6CD4(void);

/* d.c (more) */
void fn_1_929C(OMOBJMAN *objman);
void fn_1_9384(void);

/* d.c */
s32 fn_1_915C(s16 no);
void fn_1_91FC(s16 no, HuVecF *pos);

/* effect.c */
void fn_1_C158(OMOBJMAN *objman);
void fn_1_C210(void);
void fn_1_C214(OMOBJ *obj);
void fn_1_C218(OMOBJ *obj);
void fn_1_C320(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_C49C(OMOBJ *obj);
void fn_1_C5A4(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_C804(OMOBJ *obj);
void fn_1_C8A4(HU3D_MODEL *model, Mtx *mtx);
void fn_1_CAF4(HuVecF *pos, HuVecF *vel);
void fn_1_CBB4(s32 num, float radius, HuVecF *center);
void fn_1_CEC0(s32 parManId, s32 colorNo, s32 time);
void fn_1_CFC0(s32 parManId);
void fn_1_D0D8(M773_LINE *line);

/* b.c */
void fn_1_54E0(HuVecF *a, HuVecF *b, float c, HuVecF *d);

/* colman.c */
void fn_1_D164(OMOBJMAN *objman);
void fn_1_D1EC(void);
void fn_1_D1F0(OMOBJ *obj);
void fn_1_D22C(OMOBJ *obj);
void fn_1_D3E4(OMOBJ *obj);
s32 fn_1_DC28(M773_COL *a, M773_COL *b);
s32 fn_1_E030(M773_COL *a, M773_COL *b);
s32 fn_1_E310(M773_COL *a, M773_COL *b);
s32 fn_1_E4E8(M773_COL *a, M773_COL *b);
void fn_1_EB9C(M773_COL *col);
void fn_1_ED74(M773_COLBODY *body, void *user);
s32 fn_1_EE80(M773_COL *col);
s32 fn_1_EEF8(M773_COL *col);
void fn_1_EF70(s32 no);
M773_COL *fn_1_EFD4(s32 no);
M773_COL *fn_1_F044(u32 id, s32 no);

#endif
