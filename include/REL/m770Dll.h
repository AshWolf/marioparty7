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

typedef struct M770ParamTail_s {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
} M770_PARAMTAIL;

typedef struct M770PlayerParam_s {
    float radius; /* 0x0 */
    float height; /* 0x4 */
    float unk8;
    float unkC;
    float grav; /* 0x10 */
    s32 motIdle; /* 0x14 */
    s32 motWalk; /* 0x18 */
    float walkSpeed; /* 0x1C */
    s32 motRun; /* 0x20 */
    float runSpeed; /* 0x24 */
    s32 mot[6]; /* 0x28 */
    M770_PARAMTAIL tail; /* 0x40 */
} M770_PLAYERPARAM;

typedef struct M770Player_s {
    M770_COL col;
    u8 padD8[0x18];
    u32 no; /* 0xF0 */
    u32 unkF4;
    u32 idx; /* 0xF8 */
    s32 fc; /* 0xFC */
    u32 camBit; /* 0x100 */
    HuVecF pos; /* 0x104 */
    HuVecF vel; /* 0x110 */
    HuVecF rot; /* 0x11C */
    u32 btnDown; /* 0x128 */
    u32 btn; /* 0x12C */
    float stickAngle; /* 0x130 */
    float stickMag; /* 0x134 */
    s32 motNo; /* 0x138 */
    s32 motTime; /* 0x13C */
    s32 motReq; /* 0x140 */
    float motSpeed; /* 0x144 */
    s32 mode; /* 0x148 */
    s32 time; /* 0x14C */
    u8 unk150[0x160 - 0x150];
    float rotTarget; /* 0x160 */
    float orbitAngle; /* 0x164 */
    HuVecF targetPos; /* 0x168 */
    s32 subMode; /* 0x174 */
    s32 subTime; /* 0x178 */
    float turnSpeed; /* 0x17C */
    s32 turnMode; /* 0x180 */
    s32 jumpTime; /* 0x184 */
    u8 unk188[4];
    float stepDist; /* 0x18C */
    s32 com; /* 0x190 */
    s32 comDif; /* 0x194 */
    s32 comMode; /* 0x198 */
    s32 comTime; /* 0x19C */
    float comDir; /* 0x1A0 */
    s32 motWait; /* 0x1A4 */
    s32 unk1A8;
    s32 jumping; /* 0x1AC */
    s32 toBoss; /* 0x1B0 */
    s32 onBoss; /* 0x1B4 */
    s32 hit; /* 0x1B8 */
    s32 motEnd; /* 0x1BC */
    u32 motAttr; /* 0x1C0 */
    float unk1C4; /* 0x1C4 */
    float ofsR; /* 0x1C8 */
    float spin; /* 0x1CC */
    float ofsY; /* 0x1D0 */
    s32 flyTime; /* 0x1D4 */
    s32 hookMdlId; /* 0x1D8 */
    s32 hitNo; /* 0x1DC */
    s32 timer; /* 0x1E0 */
    s32 timer2; /* 0x1E4 */
    HuVecF savePos; /* 0x1E8 */
    M770_PLAYERPARAM param; /* 0x1F4 */
} M770_PLAYER;

typedef struct M770PlayerWork_s {
    M770_PLAYER player;
    s32 playerNo; /* 0x244 */
    s32 charNo; /* 0x248 */
    s32 mode; /* 0x24C */
    s32 unk250;
    s32 unk254;
    s32 unk258; /* 0x258 */
} M770_PLAYERWORK;

typedef struct M770CharParam_s {
    s32 charNo;
    M770_PARAMTAIL tail;
} M770_CHARPARAM;

typedef struct M770MotData_s {
    s32 dataNum;
    float shift;
    u32 attr;
} M770_MOTDATA;

typedef struct M770ObjData_s {
    s32 num;
    s32 local;
    s32 kind;
    s16 noBase;
    s16 layer;
    u32 attr;
    s32 shadow;
    s32 dataNum;
    M770_MOTDATA *mot;
    HuVecF *pos;
    float rotY;
    OMOBJ_FUNC func;
} M770_OBJDATA;

typedef struct M770ObjWork_s {
    M770_PLAYER player;
    M770_OBJDATA *data; /* 0x244 */
    s32 no; /* 0x248 */
    s32 time; /* 0x24C */
    HuVecF basePos; /* 0x250 */
    float unk25C;
    s32 mode; /* 0x260 */
    s32 timer; /* 0x264 */
    u8 unk268[0x270 - 0x268];
    s32 unk270; /* 0x270 */
    u8 unk274[0x318 - 0x274];
    struct M770Item_s *items; /* 0x318 */
    s32 seNo; /* 0x31C */
    s32 mdlId; /* 0x320 */
} M770_OBJWORK;

/* A collision entry with the 0x18 bytes that follow it in every owner */
typedef struct M770ColInit_s {
    M770_COL col;
    u8 pad[0x18];
} M770_COLINIT;

typedef struct M770Item_s {
    s32 kind; /* 0x0 */
    s32 slot; /* 0x4 */
    s32 mode; /* 0x8 */
    s32 timer; /* 0xC */
    s32 timer2; /* 0x10 */
    float t; /* 0x14 */
    s32 owner; /* 0x18 */
    s32 disp; /* 0x1C */
    s32 hit; /* 0x20 */
    s32 spin; /* 0x24 */
    HuVecF pos; /* 0x28 */
    HuVecF pos2; /* 0x34 */
    HuVecF rot; /* 0x40 */
    float scale; /* 0x4C */
    HuVecF vel; /* 0x50 */
    HuVecF startPos; /* 0x5C */
    HuVecF endPos; /* 0x68 */
    s32 mdlId; /* 0x74 */
    M770_COL col; /* 0x78 */
    u8 pad150[0x18];
} M770_ITEM;

/* b.c */
void fn_1_56E4(HuVecF *a, HuVecF *b, float t, HuVecF *out);
s32 fn_1_4FF8(s32 dataNum);
s32 fn_1_5100(s32 mdlId, s32 dataNum);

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
