#ifndef _REL_M706DLL_H
#define _REL_M706DLL_H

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
#define M706_RANDF() ((1.0 / 65536) * (float)(s32)(u16)frand())
#define M706_RANDS() ((1.0 / 32768) * (float)((u16)frand() - 32768))

#include "game/mg/colman.h"
#include "REL/camlib.h"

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

#define M706_ISNAN(x) (__fpclassifyf(x) == 1)
#define M706_ISINF(x) (__fpclassifyf(x) == 2)

void fn_800821B0(void);

/* Collision body as the game's colman returns it (only the fields used here) */
typedef struct M706ColBody_s {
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
} M706_COLBODY;

typedef struct M706ColParam_s {
    u8 pad0[0xC];
    s32 unkC;
    u8 pad10[0xC];
    void *unk1C;
    void *unk20;
    void (*hook)(M706_COLBODY *body, void *user);
    void *user;
    u8 pad2C[0x1C];
} M706_COLPARAM;

typedef struct M706ColSeg_s {
    HuVecF pos;
    s32 valid;
    HuVecF mid;
    float len;
    float sinA;
    float cosA;
    float sinB;
    float cosB;
} M706_COLSEG;

typedef struct M706Col_s M706_COL;
typedef void (*M706_COLHOOK)(M706_COL *col, M706_COL *other);

struct M706Col_s {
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
            M706_COLHOOK hook;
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
            M706_COLPARAM param;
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
            M706_COLSEG *seg;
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

typedef struct M706ColWork_s {
    M706_COL *actor[20];
    M706_COL *obj[300];
} M706_COLWORK;

typedef struct M706ParamTail_s {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
} M706_PARAMTAIL;

typedef union M706Scale_u {
    s32 raw;
    float f;
} M706_SCALE;

typedef struct M706ComParam_s {
    float unk0;
    float unk4;
} M706_COMPARAM;

typedef struct M706MotSpeed_s {
    s32 mot;
    float speed;
} M706_MOTSPEED;

typedef struct M706PlayerParam_s {
    float radius; /* 0x0 */
    float height; /* 0x4 */
    float unk8;
    float unkC;
    float grav; /* 0x10 */
    s32 motIdle; /* 0x14 */
    M706_MOTSPEED move[2]; /* 0x18 */
    s32 mot[3]; /* 0x28 */
    M706_SCALE tail; /* 0x34 */
} M706_PLAYERPARAM;

typedef struct M706PlayerSub_s {
    s32 unk0;
    s32 no;
    float unk8;
    float unkC;
    HuVecF *pos;
    HuVecF *ofs;
} M706_PLAYERSUB;

typedef struct M706Player_s {
    M706_COL col; /* 0x0 */
    u8 padD8[0xF0 - 0xD8];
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
    HuVecF startPos; /* 0x150 */
    s32 com; /* 0x15C */
    s32 comDif; /* 0x160 */
    s32 comMode; /* 0x164 */
    s32 comTime; /* 0x168 */
    float comAngle; /* 0x16C */
    float comMag; /* 0x170 */
    HuVecF comTarget; /* 0x174 */
    s32 motWait; /* 0x180 */
    s32 unk184;
    s32 unk188;
    s32 motEnd; /* 0x18C */
    u32 motAttr; /* 0x190 */
    s32 timer; /* 0x194 */
    s32 hitTime; /* 0x198 */
    float stepDist; /* 0x19C */
    float unk1A0;
    M706_PLAYERPARAM param; /* 0x1A4 */
} M706_PLAYER;

typedef struct M706PlayerWork_s {
    M706_PLAYER player;
    s32 playerNo; /* 0x1DC */
    s32 charNo; /* 0x1E0 */
    s32 mode; /* 0x1E4 */
    s32 unk1E8;
    s32 unk1EC;
    s32 unk1F0; /* 0x1F0 */
} M706_PLAYERWORK;

typedef struct M706CharParam_s {
    s32 charNo;
    M706_SCALE tail;
} M706_CHARPARAM;

typedef struct M706MotData_s {
    s32 dataNum;
    float shift;
    u32 attr;
} M706_MOTDATA;

typedef struct M706ObjData_s {
    s32 num;
    s32 local;
    s32 kind;
    s16 noBase;
    s16 layer;
    u32 attr;
    s32 shadow;
    s32 dataNum;
    M706_MOTDATA *mot;
    HuVecF *pos;
    float rotY;
    OMOBJ_FUNC func;
} M706_OBJDATA;

typedef struct M706Shadow_s {
    s32 active;
    s32 unk4;
    float alpha;
    float radius;
    float rot;
    HuVecF *pos;
} M706_SHADOW;

/* A collision entry with the 0x18 bytes that follow it in every owner */
typedef struct M706ColInit_s {
    M706_COL col;
    u8 pad[0x18];
} M706_COLINIT;

typedef struct M706ObjWork_s {
    M706_PLAYER player;
    M706_OBJDATA *data; /* 0x1DC */
    s32 no; /* 0x1E0 */
    s32 time; /* 0x1E4 */
    HuVecF basePos; /* 0x1E8 */
    s32 unk1F4;
    s32 seq; /* 0x1F8 */
    s32 unk1FC;
    s32 timer; /* 0x200 */
    u8 unk204[0x218 - 0x204];
    float wave1; /* 0x218 */
    float unk21C;
    float wave2; /* 0x220 */
    u8 unk224[0x2B0 - 0x224];
    void *blocks; /* 0x2B0 */
    s32 shadowOn; /* 0x2B4 */
} M706_OBJWORK;

typedef struct M706Item_s {
    s32 kind; /* 0x0 */
    s32 mode; /* 0x4 */
    s32 timer; /* 0x8 */
    s32 timer2; /* 0xC */
    float t; /* 0x10 */
    s32 owner; /* 0x14 */
    s32 disp; /* 0x18 */
    s32 hit; /* 0x1C */
    HuVecF pos; /* 0x20 */
    HuVecF rot; /* 0x2C */
    float scale; /* 0x38 */
    HuVecF startPos; /* 0x3C */
    HuVecF endPos; /* 0x48 */
    s32 mdlId; /* 0x54 */
    M706_COL col; /* 0x58 */
    u8 pad130[0x18];
} M706_ITEM;


/* b.c */

/* f.c (colman) */



#include "game/mg/score.h"

typedef struct M706ScorePlayer_s {
    s32 value;
    float x;
    float y;
    s32 boxId;
    s32 grpId;
    MGSCORE *score;
    s32 mode;
    float scale;
} M706_SCOREPLAYER;

typedef struct M706ScoreBtn_s {
    s32 on;
    s32 unk4;
    s32 unk8;
    s32 grpId;
    float x;
    float y;
} M706_SCOREBTN;

typedef struct M706ScoreWork_s {
    s32 mode;
    M706_SCOREPLAYER player[4];
    s32 unk84;
    M706_SCOREBTN btn[4];
} M706_SCOREWORK;

void fn_1_FF70(OMOBJMAN *objman);
void fn_1_FFF8(void);
void fn_1_FFFC(OMOBJ *obj);
void fn_1_10038(OMOBJ *obj);
void fn_1_101F0(OMOBJ *obj);
s32 fn_1_10A0C(M706_COL *a, M706_COL *b);
s32 fn_1_10E14(M706_COL *a, M706_COL *b);
s32 fn_1_110F4(M706_COL *a, M706_COL *b);
s32 fn_1_112CC(M706_COL *a, M706_COL *b);
void fn_1_11980(M706_COL *col);
void fn_1_11B58(M706_COLBODY *body, void *user);
s32 fn_1_11C64(M706_COL *col);
s32 fn_1_11CDC(M706_COL *col);
void fn_1_11D54(s32 no);
M706_COL *fn_1_11DB8(s32 no);
M706_COL *fn_1_11E28(u32 id, s32 no);
/* b.c */
void fn_1_6848(HuVecF *a, HuVecF *b, float t, HuVecF *out);

#endif
