#ifndef _REL_M772DLL_H
#define _REL_M772DLL_H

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
#define M772_RANDF() ((1.0 / 65536) * (float)(s32)(u16)frand())
#define M772_RANDS() ((1.0 / 32768) * (float)((u16)frand() - 32768))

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

#define M772_ISNAN(x) (__fpclassifyf(x) == 1)
#define M772_ISINF(x) (__fpclassifyf(x) == 2)

void fn_800821B0(void);

/* Collision body as the game's colman returns it (only the fields used here) */
typedef struct M772ColBody_s {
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
} M772_COLBODY;

typedef struct M772ColParam_s {
    u8 pad0[0xC];
    s32 unkC;
    u8 pad10[0xC];
    void *unk1C;
    void *unk20;
    void (*hook)(M772_COLBODY *body, void *user);
    void *user;
    u8 pad2C[0x1C];
} M772_COLPARAM;

typedef struct M772ColSeg_s {
    HuVecF pos;
    s32 unkC;
    s32 valid;
    HuVecF mid;
    float len;
    float sinA;
    float cosA;
    float sinB;
    float cosB;
} M772_COLSEG;

typedef struct M772Col_s M772_COL;
typedef void (*M772_COLHOOK)(M772_COL *col, M772_COL *other);

struct M772Col_s {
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
            M772_COLHOOK hook;
            HuVecF *pos;
            HuVecF *vel;
            HuVecF oldPos;
            HuVecF oldVel;
            float radius;
            float unk4C;
            float height;
            float unk54;
            float weight;
            s32 unk5C;
            s32 unk60;
            s32 colOn;
            s32 colNo;
            M772_COLPARAM param;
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
            M772_COLSEG *seg;
            s32 segNum;
            s32 groundOn;
            HuVecF unk3C;
            HuVecF unk48;
            HuVecF unk54;
        } poly;
        struct {
            float radius;
            s32 num;
            HuVecF *pt;
            HuVecF near0;
            HuVecF near1;
        } line;
        struct {
            s32 mdlNo;
            u32 mask;
            s32 mdlId;
        } map;
    } u;
};

typedef struct M772ColWork_s {
    M772_COL *actor[90];
    M772_COL *obj[80];
} M772_COLWORK;

typedef struct M772ParamTail_s {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
} M772_PARAMTAIL;

typedef union M772Scale_u {
    s32 raw;
    float f;
} M772_SCALE;

typedef struct M772ComParam_s {
    float unk0;
    float unk4;
} M772_COMPARAM;

typedef struct M772MotSpeed_s {
    s32 mot;
    float speed;
} M772_MOTSPEED;

typedef struct M772PlayerParam_s {
    float radius; /* 0x0 */
    float height; /* 0x4 */
    float unk8;
    float unkC;
    float grav; /* 0x10 */
    s32 motIdle; /* 0x14 */
    M772_MOTSPEED move[2]; /* 0x18 */
    s32 mot[7]; /* 0x28 */
    M772_SCALE tail; /* 0x44 */
} M772_PLAYERPARAM;

typedef struct M772PlayerSub_s {
    s32 unk0;
    s32 no;
    float unk8;
    float unkC;
    HuVecF *pos;
    HuVecF *ofs;
} M772_PLAYERSUB;

typedef struct M772Player_s {
    M772_COL col; /* 0x0 */
    u8 padDC[0x18];
    u32 no; /* 0xF4 */
    u32 unkF8;
    u32 idx; /* 0xFC */
    s32 fc; /* 0x100 */
    u32 camBit; /* 0x104 */
    HuVecF pos; /* 0x108 */
    HuVecF vel; /* 0x114 */
    HuVecF rot; /* 0x120 */
    HuVecF headPos; /* 0x12C */
    u32 btnDown; /* 0x138 */
    u32 btn; /* 0x13C */
    float stickAngle; /* 0x140 */
    float stickMag; /* 0x144 */
    s32 motNo; /* 0x148 */
    s32 motTime; /* 0x14C */
    s32 motReq; /* 0x150 */
    float motSpeed; /* 0x154 */
    s32 mode; /* 0x158 */
    s32 time; /* 0x15C */
    u8 unk160[0x16C - 0x160];
    s32 com; /* 0x16C */
    s32 comDif; /* 0x170 */
    s32 comMode; /* 0x174 */
    s32 unk178;
    float comAngle; /* 0x17C */
    float comMag; /* 0x180 */
    float comCurAngle; /* 0x184 */
    float comCurMag; /* 0x188 */
    float comJumpDist; /* 0x18C */
    float comNearX; /* 0x190 */
    float comClimbY; /* 0x194 */
    float comEdgeDist; /* 0x198 */
    HuVecF comTarget; /* 0x19C */
    s32 motWait; /* 0x1A8 */
    s32 unk1AC; /* 0x1AC */
    s32 unk1B0; /* 0x1B0 */
    u8 unk1B4[0x1B8 - 0x1B4];
    s32 motEnd; /* 0x1B8 */
    s32 unk1BC; /* 0x1BC */
    s32 unk1C0; /* 0x1C0 */
    s32 unk1C4; /* 0x1C4 */
    s32 unk1C8; /* 0x1C8 */
    u32 motAttr; /* 0x1CC */
    s32 timer; /* 0x1D0 */
    s32 unk1D4; /* 0x1D4 */
    s32 unk1D8; /* 0x1D8 */
    float unk1DC; /* 0x1DC */
    float unk1E0;
    s32 unk1E4; /* 0x1E4 */
    s32 unk1E8; /* 0x1E8 */
    HuVecF unk1EC; /* 0x1EC */
    HuVecF unk1F8; /* 0x1F8 */
    M772_PLAYERPARAM param; /* 0x204 */
} M772_PLAYER;

typedef struct M772PlayerWork_s {
    M772_PLAYER player;
    s32 playerNo; /* 0x234 */
    s32 charNo; /* 0x238 */
    s32 mode; /* 0x254 */
    s32 unk258;
    s32 unk25C;
    s32 unk260; /* 0x260 */
} M772_PLAYERWORK;

typedef struct M772CharParam_s {
    s32 charNo;
    M772_SCALE tail;
} M772_CHARPARAM;

typedef struct M772MotData_s {
    s32 dataNum;
    float shift;
    u32 attr;
} M772_MOTDATA;

typedef struct M772ObjData_s {
    s32 num;
    s32 local;
    s32 kind;
    s16 noBase;
    s16 layer;
    u32 attr;
    s32 shadow;
    s32 dataNum;
    M772_MOTDATA *mot;
    HuVecF *pos;
    float rotY;
    OMOBJ_FUNC func;
} M772_OBJDATA;

/* A collision entry with the 0x18 bytes that follow it in every owner */
typedef struct M772ColInit_s {
    M772_COL col;
    u8 pad[0x18];
} M772_COLINIT;

typedef struct M772ObjWork_s {
    M772_PLAYER player;
    M772_OBJDATA *data; /* 0x24C */
    s32 no; /* 0x250 */
    s32 time; /* 0x254 */
    HuVecF basePos; /* 0x258 */
    s32 unk264;
    s32 unk268;
    s32 unk26C;
    s32 unk270;
    s32 unk274;
    s32 unk278;
    s32 unk27C;
    s32 unk280;
    float unk284;
    u8 unk288[0x324 - 0x288];
    void *unk324;
    s32 unk328;
    s32 unk32C;
    float unk330;
    s32 unk334;
    HuVecF unk338;
    s32 unk344;
    s32 unk348;
    float unk34C;
    float unk350;
    float unk354;
    s32 unk358;
    M772_COLINIT col; /* 0x35C */
    HuVecF unk450;
} M772_OBJWORK;

typedef struct M772Item_s {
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
    M772_COL col; /* 0x58 */
    u8 pad130[0x18];
} M772_ITEM;

typedef struct M772Shadow_s {
    s32 active;
    s32 unk4;
    float alpha;
    float radius;
    float rot;
    HuVecF *pos;
} M772_SHADOW;

/* b.c */
void fn_1_5BC0(HuVecF *a, HuVecF *b, float t, HuVecF *out);
s32 fn_1_5F84(HuVecF *p0, HuVecF *p1, HuVecF *q0, HuVecF *q1, HuVecF *out0, HuVecF *out1);

/* f.c (colman) */
void fn_1_F124(OMOBJMAN *objman);
void fn_1_F1AC(void);
void fn_1_F1B0(OMOBJ *obj);
void fn_1_F1EC(OMOBJ *obj);
void fn_1_F3A4(OMOBJ *obj);
s32 fn_1_FC14(M772_COL *a, M772_COL *b);
s32 fn_1_FFE8(M772_COL *a, M772_COL *b);
s32 fn_1_102C8(M772_COL *a, M772_COL *b);
s32 fn_1_104AC(M772_COL *a, M772_COL *b);
void fn_1_10B68(M772_COL *col);
void fn_1_11028(M772_COLBODY *body, void *user);
s32 fn_1_11134(M772_COL *col);
s32 fn_1_111AC(M772_COL *col);
void fn_1_11224(s32 no);
M772_COL *fn_1_11288(s32 no);
M772_COL *fn_1_112F8(u32 id, s32 no);
s32 fn_1_10D40(M772_COL *a, M772_COL *b);



#include "game/mg/score.h"

typedef struct M772ScorePlayer_s {
    s32 value;
    float x;
    float y;
    s32 boxId;
    s32 grpId;
    MGSCORE *score;
    s32 mode;
    float scale;
} M772_SCOREPLAYER;

typedef struct M772ScoreBtn_s {
    s32 on;
    s32 unk4;
    s32 unk8;
    s32 grpId;
    float x;
    float y;
} M772_SCOREBTN;

typedef struct M772ScoreWork_s {
    s32 mode;
    M772_SCOREPLAYER player[4];
    s32 unk84;
    M772_SCOREBTN btn[4];
} M772_SCOREWORK;

#endif
