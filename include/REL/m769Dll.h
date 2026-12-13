#ifndef _REL_M769DLL_H
#define _REL_M769DLL_H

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
#define M769_RANDF() ((1.0 / 65536) * (float)(s32)(u16)frand())
#define M769_RANDS() ((1.0 / 32768) * (float)((u16)frand() - 32768))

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

#define M769_ISNAN(x) (__fpclassifyf(x) == 1)
#define M769_ISINF(x) (__fpclassifyf(x) == 2)

void fn_800821B0(void);

/* Collision body as the game's colman returns it (only the fields used here) */
typedef struct M769ColBody_s {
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
} M769_COLBODY;

typedef struct M769ColParam_s {
    u8 pad0[0xC];
    s32 unkC;
    u8 pad10[0xC];
    void *unk1C;
    void *unk20;
    void (*hook)(M769_COLBODY *body, void *user);
    void *user;
    u8 pad2C[0x1C];
} M769_COLPARAM;

typedef struct M769ColSeg_s {
    HuVecF pos;
    s32 valid;
    HuVecF mid;
    float len;
    float sinA;
    float cosA;
    float sinB;
    float cosB;
} M769_COLSEG;

typedef struct M769Col_s M769_COL;
typedef void (*M769_COLHOOK)(M769_COL *col, M769_COL *other);

struct M769Col_s {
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
            M769_COLHOOK hook;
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
            M769_COLPARAM param;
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
            M769_COLSEG *seg;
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

typedef struct M769ColWork_s {
    M769_COL *actor[300];
    M769_COL *obj[10];
} M769_COLWORK;

typedef struct M769ParamTail_s {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
} M769_PARAMTAIL;

typedef struct M769PlayerParam_s {
    float radius; /* 0x0 */
    float height; /* 0x4 */
    float unk8;
    float unkC;
    float grav; /* 0x10 */
    s32 mot[8]; /* 0x14 */
    s32 tail; /* 0x34 */
} M769_PLAYERPARAM;

typedef struct M769PlayerSub_s {
    s32 unk0;
    s32 no;
    float unk8;
    float unkC;
    HuVecF *pos;
    HuVecF *ofs;
} M769_PLAYERSUB;

typedef struct M769Player_s {
    M769_COL col;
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
    float unk188; /* 0x188 */
    s32 com; /* 0x18C */
    s32 comDif; /* 0x190 */
    s32 comMode; /* 0x194 */
    s32 unk198;
    float unk19C;
    s32 unk1A0;
    s32 unk1A4;
    s32 unk1A8;
    s32 motEnd; /* 0x1AC */
    s32 unk1B0;
    s32 unk1B4;
    u32 motAttr; /* 0x1B8 */
    s32 unk1BC;
    s32 unk1C0;
    float unk1C4; /* 0x1C4 */
    float unk1C8; /* 0x1C8 */
    s32 timer; /* 0x1CC */
    s32 unk1D0;
    s32 unk1D4;
    HuVecF savePos; /* 0x1D8 */
    M769_PLAYERSUB sub; /* 0x1E4 */
    M769_PLAYERPARAM param; /* 0x1FC */
} M769_PLAYER;

typedef struct M769PlayerWork_s {
    M769_PLAYER player;
    s32 playerNo; /* 0x234 */
    s32 charNo; /* 0x238 */
    s32 mode; /* 0x23C */
    s32 unk240;
    s32 unk244;
    s32 unk248; /* 0x248 */
} M769_PLAYERWORK;

typedef struct M769CharParam_s {
    s32 charNo;
    s32 tail;
} M769_CHARPARAM;

typedef struct M769MotData_s {
    s32 dataNum;
    float shift;
    u32 attr;
} M769_MOTDATA;

typedef struct M769ObjData_s {
    s32 num;
    s32 local;
    s32 kind;
    s16 noBase;
    s16 layer;
    u32 attr;
    s32 shadow;
    s32 dataNum;
    M769_MOTDATA *mot;
    HuVecF *pos;
    float rotY;
    OMOBJ_FUNC func;
} M769_OBJDATA;

typedef struct M769ObjWork_s {
    M769_PLAYER player;
    M769_OBJDATA *data; /* 0x234 */
    s32 no; /* 0x238 */
    s32 time; /* 0x23C */
    HuVecF basePos; /* 0x240 */
    float unk24C;
    s32 mode; /* 0x250 */
    s32 timer; /* 0x254 */
    u8 unk258[0x260 - 0x258];
    s32 unk260; /* 0x260 */
    u8 unk264[0x308 - 0x264];
    struct M769Item_s *items; /* 0x308 */
    s32 seNo; /* 0x30C */
} M769_OBJWORK;

/* A collision entry with the 0x18 bytes that follow it in every owner */
typedef struct M769ColInit_s {
    M769_COL col;
    u8 pad[0x18];
} M769_COLINIT;

typedef struct M769Item_s {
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
    M769_COL col; /* 0x78 */
    u8 pad150[0x18];
} M769_ITEM;

/* b.c */

/* f.c (colman) */

s32 fn_1_E914(M769_COL *a, M769_COL *b);
s32 fn_1_ED1C(M769_COL *a, M769_COL *b);
s32 fn_1_EFFC(M769_COL *a, M769_COL *b);
s32 fn_1_F1D4(M769_COL *a, M769_COL *b);
void fn_1_F888(M769_COL *col);
void fn_1_FA60(M769_COLBODY *body, void *user);
s32 fn_1_FB6C(M769_COL *col);
s32 fn_1_FBE4(M769_COL *col);
void fn_1_FC5C(s32 no);
M769_COL *fn_1_FCC0(s32 no);
M769_COL *fn_1_FD30(u32 id, s32 no);

void fn_1_5D88(HuVecF *a, HuVecF *b, float t, HuVecF *out);

#include "game/mg/score.h"

typedef struct M769ScorePlayer_s {
    s32 value;
    float x;
    float y;
    s32 boxId;
    s32 grpId;
    MGSCORE *score;
    s32 mode;
    float scale;
} M769_SCOREPLAYER;

typedef struct M769ScoreBtn_s {
    s32 on;
    s32 unk4;
    s32 unk8;
    s32 grpId;
    float x;
    float y;
} M769_SCOREBTN;

typedef struct M769ScoreWork_s {
    s32 mode;
    M769_SCOREPLAYER player[4];
    s32 unk84;
    M769_SCOREBTN btn[4];
} M769_SCOREWORK;

#endif
