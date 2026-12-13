#ifndef _REL_M742DLL_H
#define _REL_M742DLL_H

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
#define M742_RANDF() ((1.0 / 65536) * (float)(s32)(u16)frand())
#define M742_RANDS() ((1.0 / 32768) * (float)((u16)frand() - 32768))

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

#define M742_ISNAN(x) (__fpclassifyf(x) == 1)
#define M742_ISINF(x) (__fpclassifyf(x) == 2)

void fn_800821B0(void);

/* Collision body as the game's colman returns it (only the fields used here) */
typedef struct M742ColBody_s {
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
} M742_COLBODY;

typedef struct M742ColParam_s {
    float unk0;
    float unk4;
    float unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    void *unk1C;
    void *unk20;
    void (*hook)(M742_COLBODY *body, void *user);
    void *user;
    s32 unk2C;
    u8 pad30[0x18];
} M742_COLPARAM;

typedef struct M742ColSeg_s {
    HuVecF pos;
    s32 valid;
    float unk10;
    HuVecF mid;
    float len;
    float sinA;
    float cosA;
    float sinB;
    float cosB;
} M742_COLSEG;

typedef struct M742Col_s M742_COL;
typedef void (*M742_COLHOOK)(M742_COL *col, M742_COL *other);

struct M742Col_s {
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
            M742_COLHOOK hook;
            HuVecF *pos;
            HuVecF *vel;
            HuVecF oldPos;
            float radius;
            float unk4C;
            float height;
            float weight;
            s32 unk58;
            s32 unk5C;
            s32 colOn;
            s32 unk64;
            s32 colNo;
            M742_COLPARAM param;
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
            M742_COLSEG *seg;
            M742_COLSEG *hitSeg;
            s32 segNum;
            HuVecF move;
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

typedef struct M742ColWork_s {
    M742_COL *actor[30];
    M742_COL *obj[20];
} M742_COLWORK;

typedef struct M742MotSpeed_s {
    s32 mot;
    float speed;
} M742_MOTSPEED;

typedef struct M742SubParam_s {
    float unk0;
    float radius;
} M742_SUBPARAM;

typedef struct M742PlayerParam_s {
    float radius; /* 0x0 */
    float height; /* 0x4 */
    float unk8; /* 0x8 */
    float unkC; /* 0xC */
    float grav; /* 0x10 */
    float unk14; /* 0x14 */
    float unk18; /* 0x18 */
    float unk1C; /* 0x1C */
    float unk20; /* 0x20 */
    s32 motIdle; /* 0x24 */
    M742_MOTSPEED move[2]; /* 0x28 */
    s32 motIdle2; /* 0x38 */
    M742_MOTSPEED move2[2]; /* 0x3C */
    s32 mot[4]; /* 0x4C */
    M742_SUBPARAM sub; /* 0x5C */
} M742_PLAYERPARAM;

typedef struct M742CharParam_s {
    s32 charNo;
    M742_SUBPARAM sub;
} M742_CHARPARAM;

/* Shadow disc drawn under a player (e.c fn_1_F2DC) */
typedef struct M742PlayerSub_s {
    s32 on;
    s32 no;
    float radius;
    HuVecF *pos;
    HuVecF *ofs;
} M742_PLAYERSUB;

typedef struct M742SubCol_s {
    M742_COL col;
    u8 pad[0xE8 - sizeof(M742_COL)];
} M742_SUBCOL;

typedef struct M742Player_s M742_PLAYER;

struct M742Player_s {
    M742_SUBCOL col[3]; /* 0x0 */
    u32 no; /* 0x2B8 */
    u32 side; /* 0x2BC */
    u32 idx; /* 0x2C0 */
    s32 fc; /* 0x2C4 */
    u32 camBit; /* 0x2C8 */
    HuVecF pos; /* 0x2CC */
    HuVecF vel; /* 0x2D8 */
    HuVecF rot; /* 0x2E4 */
    u32 btnDown; /* 0x2F0 */
    u32 btn; /* 0x2F4 */
    float stickAngle; /* 0x2F8 */
    float stickMag; /* 0x2FC */
    s32 motNo; /* 0x300 */
    s32 motTime; /* 0x304 */
    s32 motReq; /* 0x308 */
    float motSpeed; /* 0x30C */
    s32 mode; /* 0x310 */
    s32 time; /* 0x314 */
    s32 com; /* 0x318 */
    s32 comDif; /* 0x31C */
    s32 comMode; /* 0x320 */
    s32 unk324; /* 0x324 */
    s32 unk328; /* 0x328 */
    float unk32C; /* 0x32C */
    float unk330; /* 0x330 */
    s32 unk334; /* 0x334 */
    s32 unk338; /* 0x338 */
    s32 unk33C; /* 0x33C */
    s32 unk340; /* 0x340 */
    s32 unk344; /* 0x344 */
    s32 unk348; /* 0x348 */
    s32 unk34C; /* 0x34C */
    u32 unk350; /* 0x350 */
    M742_PLAYER *partner; /* 0x354 */
    s32 unk358; /* 0x358 */
    HuVecF subPos[2]; /* 0x35C */
    float subOfs[2]; /* 0x374 */
    s32 timer; /* 0x37C */
    float unk380; /* 0x380 */
    s32 unk384; /* 0x384 */
    s32 unk388; /* 0x388 */
    s32 unk38C; /* 0x38C */
    s32 unk390; /* 0x390 */
    M742_PLAYERPARAM param; /* 0x394 */
};

typedef struct M742PlayerWork_s {
    M742_PLAYER player;
    s32 playerNo; /* 0x3F8 */
    s32 charNo; /* 0x3FC */
    s32 mode; /* 0x400 */
    s32 unk404; /* 0x404 */
    s32 unk408; /* 0x408 */
    s32 unk40C; /* 0x40C */
} M742_PLAYERWORK;

typedef struct M742MotData_s {
    s32 motNo;
    float shift;
    u32 attr;
} M742_MOTDATA;

typedef struct M742ObjData_s {
    s32 num;
    s32 local;
    s32 kind;
    s16 noBase;
    s16 layer;
    u32 attr;
    s32 shadow;
    s32 dataNum;
    M742_MOTDATA *mot;
    HuVecF *pos;
    float rotY;
    OMOBJ_FUNC func;
} M742_OBJDATA;

typedef struct M742ObjWork_s {
    M742_PLAYER player;
    M742_OBJDATA *data; /* 0x3F8 */
    s32 no; /* 0x3FC */
    s32 time; /* 0x400 */
    HuVecF basePos; /* 0x404 */
    s32 unk410;
    s32 mode; /* 0x414 */
    s32 unk418;
    s32 unk41C;
    s32 unk420;
    s32 unk424;
    s32 unk428;
    float unk42C;
    float unk430;
    HuVecF unk434;
    HuVecF unk440;
    Mtx mtx; /* 0x44C */
    Mtx unk47C;
    Quaternion quat; /* 0x4AC */
    u8 pad4BC[0x4D0 - 0x4BC];
    s32 unk4D0;
    s32 unk4D4;
    s32 unk4D8;
    s32 unk4DC;
    M742_PLAYERSUB sub[2]; /* 0x4E0 */
} M742_OBJWORK;

/* Collision templates: the first bytes of a M742_COL, copied in before registering */
typedef struct M742ColMapInit_s {
    u32 flags;
    u32 mask;
    u32 id;
    s32 no;
    s32 type;
    void *user;
    void *owner;
    void (*func)(void *user);
    s32 hit;
    s32 mdlNo;
    u32 mdlMask;
    s32 mdlId;
} M742_COLMAPINIT;

typedef struct M742ColCylInit_s {
    u32 flags;
    u32 mask;
    u32 id;
    s32 no;
    s32 type;
    void *user;
    void *owner;
    void (*func)(void *user);
    s32 hit;
    HuVecF center;
    float radius;
    s32 inside;
} M742_COLCYLINIT;

typedef struct M742ColPolyInit_s {
    u32 flags;
    u32 mask;
    u32 id;
    s32 no;
    s32 type;
    void *user;
    void *owner;
    void (*func)(void *user);
    s32 hit;
    s32 axis;
    s32 init;
    s32 closed;
    M742_COLSEG *seg;
    M742_COLSEG *hitSeg;
    s32 segNum;
    HuVecF move;
} M742_COLPOLYINIT;


/* b.c */
void fn_1_693C(HuVecF *a, HuVecF *b, float t, HuVecF *out);

/* f.c (colman) */
void fn_1_10010(OMOBJMAN *objman);
void fn_1_10098(void);
void fn_1_1009C(OMOBJ *obj);
void fn_1_100D8(OMOBJ *obj);
void fn_1_10290(OMOBJ *obj);
s32 fn_1_10AC4(M742_COL *a, M742_COL *b);
s32 fn_1_10F14(M742_COL *a, M742_COL *b);
s32 fn_1_111F4(M742_COL *a, M742_COL *b);
s32 fn_1_11728(M742_COL *a, M742_COL *b);
void fn_1_11CBC(M742_COL *col);
void fn_1_11E94(M742_COLBODY *body, void *user);
s32 fn_1_11FCC(M742_COL *col);
s32 fn_1_12044(M742_COL *col);
void fn_1_120BC(s32 no);
M742_COL *fn_1_12120(s32 no);
M742_COL *fn_1_12190(u32 id, s32 no);



#include "game/mg/score.h"

typedef struct M742ScorePlayer_s {
    s32 value;
    float x;
    float y;
    s32 boxId;
    s32 grpId;
    MGSCORE *score;
    s32 mode;
    float scale;
} M742_SCOREPLAYER;

typedef struct M742ScoreBtn_s {
    s32 on;
    s32 unk4;
    s32 unk8;
    s32 grpId;
    float x;
    float y;
} M742_SCOREBTN;

typedef struct M742ScoreWork_s {
    s32 mode;
    M742_SCOREPLAYER player[4];
    s32 unk84;
    M742_SCOREBTN btn[4];
} M742_SCOREWORK;

#endif
