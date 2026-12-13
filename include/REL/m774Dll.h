#ifndef _REL_M774DLL_H
#define _REL_M774DLL_H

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
#define M774_RANDF() ((1.0 / 65536) * (float)(s32)(u16)frand())
#define M774_RANDS() ((1.0 / 32768) * (float)((u16)frand() - 32768))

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

#define M774_ISNAN(x) (__fpclassifyf(x) == 1)
#define M774_ISINF(x) (__fpclassifyf(x) == 2)

void fn_800821B0(void);

/* Collision body as the game's colman returns it (only the fields used here) */
typedef struct M774ColBody_s {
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
} M774_COLBODY;

typedef struct M774ColParam_s {
    u8 pad0[0xC];
    s32 unkC;
    u8 pad10[0xC];
    void *unk1C;
    void *unk20;
    void (*hook)(M774_COLBODY *body, void *user);
    void *user;
    u8 pad2C[0x1C];
} M774_COLPARAM;

typedef struct M774ColSeg_s {
    HuVecF pos;
    s32 valid;
    HuVecF mid;
    float len;
    float sinA;
    float cosA;
    float sinB;
    float cosB;
} M774_COLSEG;

typedef struct M774Col_s M774_COL;
typedef void (*M774_COLHOOK)(M774_COL *col, M774_COL *other);

struct M774Col_s {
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
            M774_COLHOOK hook;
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
            M774_COLPARAM param;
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
            M774_COLSEG *seg;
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

typedef struct M774ColWork_s {
    M774_COL *actor[20];
    M774_COL *obj[80];
} M774_COLWORK;

typedef struct M774ParamTail_s {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
} M774_PARAMTAIL;

typedef union M774Scale_u {
    s32 raw;
    float f;
} M774_SCALE;

typedef struct M774ComParam_s {
    float unk0;
    float unk4;
} M774_COMPARAM;

typedef struct M774MotSpeed_s {
    s32 mot;
    float speed;
} M774_MOTSPEED;

typedef struct M774PlayerParam_s {
    float radius; /* 0x0 */
    float height; /* 0x4 */
    float unk8;
    float unkC;
    float grav; /* 0x10 */
    s32 motIdle; /* 0x14 */
    M774_MOTSPEED move[2]; /* 0x18 */
    s32 mot[3]; /* 0x28 */
    M774_SCALE tail; /* 0x34 */
} M774_PLAYERPARAM;

typedef struct M774PlayerSub_s {
    s32 unk0;
    s32 no;
    float unk8;
    float unkC;
    HuVecF *pos;
    HuVecF *ofs;
} M774_PLAYERSUB;

typedef struct M774Player_s {
    M774_COL col; /* 0x0 */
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
    s32 unk1A0;
    M774_PLAYERPARAM param; /* 0x1A4 */
} M774_PLAYER;

typedef struct M774PlayerWork_s {
    M774_PLAYER player;
    s32 playerNo; /* 0x1DC */
    s32 charNo; /* 0x1E0 */
    s32 mode; /* 0x1E4 */
    s32 unk1E8;
    s32 unk1EC;
    s32 unk1F0; /* 0x1F0 */
} M774_PLAYERWORK;

typedef struct M774CharParam_s {
    s32 charNo;
    M774_SCALE tail;
} M774_CHARPARAM;

typedef struct M774MotData_s {
    s32 dataNum;
    float shift;
    u32 attr;
} M774_MOTDATA;

typedef struct M774ObjData_s {
    s32 num;
    s32 local;
    s32 kind;
    s16 noBase;
    s16 layer;
    u32 attr;
    s32 shadow;
    s32 dataNum;
    M774_MOTDATA *mot;
    HuVecF *pos;
    float rotY;
    OMOBJ_FUNC func;
} M774_OBJDATA;

typedef struct M774Shadow_s {
    s32 active;
    s32 unk4;
    float alpha;
    float radius;
    float rot;
    HuVecF *pos;
} M774_SHADOW;

/* A collision entry with the 0x18 bytes that follow it in every owner */
typedef struct M774ColInit_s {
    M774_COL col;
    u8 pad[0x18];
} M774_COLINIT;

typedef struct M774ObjWork_s {
    M774_PLAYER player;
    M774_OBJDATA *data; /* 0x24C */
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
    void *unk334;
    HuVecF unk338;
    M774_SHADOW shadow; /* 0x344 */
    M774_COLINIT col; /* 0x35C */
    HuVecF unk450;
} M774_OBJWORK;

typedef struct M774Item_s {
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
    M774_COL col; /* 0x58 */
    u8 pad130[0x18];
} M774_ITEM;


/* b.c */

/* f.c (colman) */



#include "game/mg/score.h"

typedef struct M774ScorePlayer_s {
    s32 value;
    float x;
    float y;
    s32 boxId;
    s32 grpId;
    MGSCORE *score;
    s32 mode;
    float scale;
} M774_SCOREPLAYER;

typedef struct M774ScoreBtn_s {
    s32 on;
    s32 unk4;
    s32 unk8;
    s32 grpId;
    float x;
    float y;
} M774_SCOREBTN;

typedef struct M774ScoreWork_s {
    s32 mode;
    M774_SCOREPLAYER player[4];
    s32 unk84;
    M774_SCOREBTN btn[4];
} M774_SCOREWORK;

void fn_1_F268(OMOBJMAN *objman);
void fn_1_F2F0(void);
void fn_1_F2F4(OMOBJ *obj);
void fn_1_F330(OMOBJ *obj);
void fn_1_F4E8(OMOBJ *obj);
s32 fn_1_FD2C(M774_COL *a, M774_COL *b);
s32 fn_1_10134(M774_COL *a, M774_COL *b);
s32 fn_1_10414(M774_COL *a, M774_COL *b);
s32 fn_1_105EC(M774_COL *a, M774_COL *b);
void fn_1_10CA0(M774_COL *col);
void fn_1_10E78(M774_COLBODY *body, void *user);
s32 fn_1_10F84(M774_COL *col);
s32 fn_1_10FFC(M774_COL *col);
void fn_1_11074(s32 no);
M774_COL *fn_1_110D8(s32 no);
M774_COL *fn_1_11148(u32 id, s32 no);
/* b.c */
void fn_1_62EC(HuVecF *a, HuVecF *b, float t, HuVecF *out);

#endif
