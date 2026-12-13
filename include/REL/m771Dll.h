#ifndef _REL_M771DLL_H
#define _REL_M771DLL_H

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
#define M771_RANDF() ((1.0 / 65536) * (float)(s32)(u16)frand())
#define M771_RANDS() ((1.0 / 32768) * (float)((u16)frand() - 32768))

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

#define M771_ISNAN(x) (__fpclassifyf(x) == 1)
#define M771_ISINF(x) (__fpclassifyf(x) == 2)

void fn_800821B0(void);

/* Collision body as the game's colman returns it (only the fields used here) */
typedef struct M771ColBody_s {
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
} M771_COLBODY;

typedef struct M771ColParam_s {
    float unk0;
    float unk4;
    float unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    void *unk1C;
    void *unk20;
    void (*hook)(M771_COLBODY *body, void *user);
    void *user;
    s32 unk2C;
    u8 pad30[0x18];
} M771_COLPARAM;

typedef struct M771ColSeg_s {
    HuVecF pos;
    s32 valid;
    HuVecF mid;
    float len;
    float sinA;
    float cosA;
    float sinB;
    float cosB;
} M771_COLSEG;

typedef struct M771Col_s M771_COL;
typedef void (*M771_COLHOOK)(M771_COL *col, M771_COL *other);

struct M771Col_s {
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
            M771_COLHOOK hook;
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
            s32 unk64;
            s32 colNo;
            M771_COLPARAM param;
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
            M771_COLSEG *seg;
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

typedef struct M771ColWork_s {
    M771_COL *actor[300];
    M771_COL *obj[10];
} M771_COLWORK;

typedef struct M771ParamTail_s {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
} M771_PARAMTAIL;

typedef struct M771PlayerParam_s {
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
    s32 motIdle2; /* 0x28 */
    s32 motWalk2; /* 0x2C */
    float walkSpeed2; /* 0x30 */
    s32 motRun2; /* 0x34 */
    float runSpeed2; /* 0x38 */
    s32 mot[5]; /* 0x3C */
    s32 unk50; /* 0x50 */
} M771_PLAYERPARAM;

typedef struct M771Player_s {
    M771_COL col;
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
    float comDir; /* 0x1A4 */
    float comMag; /* 0x1A8 */
    float comAngle; /* 0x1AC */
    float comCurMag; /* 0x1B0 */
    float comDist; /* 0x1B4 */
    float comOfs; /* 0x1B8 */
    float comRate; /* 0x1BC */
    s32 motWait; /* 0x1C0 */
    s32 unk1C4_; /* 0x1C4 */
    s32 unk1C4; /* 0x1C8 */
    s32 unk1CC; /* 0x1CC */
    s32 spin; /* 0x1D0 */
    s32 unk1D4; /* 0x1D4 */
    s32 flyTime; /* 0x1D8 */
    s32 motEnd; /* 0x1DC */
    u32 motAttr; /* 0x1E0 */
    s32 hookMdlId; /* 0x1E4 */
    float unk1E8; /* 0x1E8 */
    float unk1EC; /* 0x1EC */
    float scaleY; /* 0x1F0 */
    s32 timer; /* 0x1F4 */
    s32 timer2; /* 0x1F8 */
    M771_PLAYERPARAM param; /* 0x1F4 */
} M771_PLAYER;

typedef struct M771PlayerWork_s {
    M771_PLAYER player;
    s32 playerNo; /* 0x244 */
    s32 charNo; /* 0x248 */
    s32 mode; /* 0x258 */
    s32 unk25C;
    s32 unk260;
    s32 unk264;
} M771_PLAYERWORK;

typedef struct M771CharParam_s {
    s32 charNo;
    s32 unk4;
} M771_CHARPARAM;

typedef struct M771MotData_s {
    s32 dataNum;
    float shift;
    u32 attr;
} M771_MOTDATA;

typedef struct M771ObjData_s {
    s32 num;
    s32 local;
    s32 kind;
    s16 noBase;
    s16 layer;
    u32 attr;
    s32 shadow;
    s32 dataNum;
    M771_MOTDATA *mot;
    HuVecF *pos;
    float rotY;
    OMOBJ_FUNC func;
} M771_OBJDATA;

typedef struct M771ObjWork_s {
    M771_PLAYER player;
    M771_OBJDATA *data; /* 0x244 */
    s32 no; /* 0x248 */
    s32 time; /* 0x24C */
    HuVecF basePos; /* 0x250 */
    float unk25C;
    s32 mode; /* 0x260 */
    s32 timer; /* 0x264 */
    u8 unk268[0x270 - 0x268];
    s32 unk270; /* 0x270 */
    u8 unk274[0x318 - 0x274];
    struct M771Item_s *items; /* 0x318 */
    s32 seNo; /* 0x31C */
    s32 hit; /* 0x32C */
    s32 unk330;
    s32 unk334;
    float unk338;
    s32 mdlId; /* 0x33C */
} M771_OBJWORK;

/* A collision entry with the 0x18 bytes that follow it in every owner */
typedef struct M771ColInit_s {
    M771_COL col;
    u8 pad[0x18];
} M771_COLINIT;

typedef struct M771Item_s {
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
    HuVecF vel; /* 0x3C */
    HuVecF startPos; /* 0x48 */
    HuVecF endPos; /* 0x54 */
    s32 mdlId; /* 0x60 */
    M771_COL col; /* 0x64 */
    u8 pad140[0x18];
} M771_ITEM;

/* b.c */

/* f.c (colman) */

void fn_1_57A0(HuVecF *a, HuVecF *b, float t, HuVecF *out);
void fn_1_F6D4(OMOBJMAN *objman);
void fn_1_F75C(void);
void fn_1_F760(OMOBJ *obj);
void fn_1_F79C(OMOBJ *obj);
void fn_1_F954(OMOBJ *obj);
s32 fn_1_10188(M771_COL *a, M771_COL *b);
s32 fn_1_10590(M771_COL *a, M771_COL *b);
s32 fn_1_10870(M771_COL *a, M771_COL *b);
s32 fn_1_10A48(M771_COL *a, M771_COL *b);
void fn_1_110FC(M771_COL *col);
void fn_1_112D4(M771_COLBODY *body, void *user);
s32 fn_1_113E0(M771_COL *col);
s32 fn_1_11458(M771_COL *col);
void fn_1_114D0(s32 no);
M771_COL *fn_1_11534(s32 no);
M771_COL *fn_1_115A4(u32 id, s32 no);
void fn_1_96E4(OMOBJMAN *objman);
void fn_1_97CC(void);
void fn_1_97D0(OMOBJ *obj);
void fn_1_97FC(OMOBJ *obj);
void fn_1_9810(OMOBJMAN *objman, M771_OBJDATA *data);
void fn_1_9A68(OMOBJ *obj);
OMOBJ *fn_1_9ABC(s32 kind, s32 no);
void fn_1_9B44(OMOBJ *obj, s32 motNo);
s32 fn_1_9CAC(OMOBJ *obj);
void fn_1_9D40(OMOBJ *obj);
void fn_1_9E40(OMOBJ *obj);
void fn_1_9FB0(s32 mdlId, char *name, HuVecF *pos, HuVecF *rot);
void fn_1_A05C(OMOBJ *obj);
void fn_1_A060(OMOBJ *obj);
void fn_1_A094(OMOBJ *obj);
void fn_1_A108(OMOBJ *obj);
void fn_1_A1F4(OMOBJ *obj);
void fn_1_C4AC(OMOBJ *obj);
void fn_1_C68C(OMOBJ *obj);
s32 fn_1_C444(M771_COL *col, M771_COL *other);
void fn_1_C878(OMOBJ *obj);
s32 fn_1_CE1C(M771_PLAYER *player);
s32 fn_1_C994(M771_PLAYER *player);
s32 fn_1_CCA8(M771_PLAYER *player);
s32 fn_1_CFA0(M771_PLAYER *player, s32 param);
s32 fn_1_D2B4(M771_PLAYER *player, s32 param);
s32 fn_1_D480(M771_PLAYER *player, float speed);
s32 fn_1_D5EC(M771_PLAYER *player, float speed);
s32 fn_1_DA88(M771_PLAYER *player, float grav, float vy, s32 wait, s32 turnFirst);
void fn_1_DDC4(OMOBJ *obj);
s32 fn_1_DFA0(void);
void fn_1_E010(s32 no);
void fn_1_E04C(s32 no, float angle, float mag);
s32 fn_1_E088(s32 no, HuVecF *pos, HuVecF *rot);
float fn_1_E140(s32 no);
s32 fn_1_E198(s32 no);
s32 fn_1_E1E0(void);
void fn_1_A1F8(OMOBJ *obj);
void fn_1_A43C(OMOBJ *obj);
void fn_1_AF08(OMOBJ *obj);
s32 fn_1_AEBC(M771_COL *col, M771_COL *other);
void fn_1_B188(s32 type, s32 owner, HuVecF *pos);
void fn_1_B940(OMOBJ *obj);
void fn_1_BA94(s32 no, HuVecF *out);
void fn_1_DE2C(OMOBJ *obj);
float fn_1_E25C(s32 kind, HuVecF *pos, float dir, float range, float maxDist, HuVecF *out);
void fn_1_B294(void);
void fn_1_BBF0(OMOBJ *obj);
#endif
