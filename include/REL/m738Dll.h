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

/* Camera view: position, rotation and zoom distance (0x1C) */
typedef struct M738CamView_s {
    HuVecF pos;
    HuVecF rot;
    float zoom;
} M738_CAMVIEW;

typedef struct M738CamParam_s {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    float unk10;
    float unk14;
    GXColor color;
    s32 unk1C;
    s32 unk20[5];
} M738_CAMPARAM;

typedef struct M738StageParam_s {
    s16 unk0;
    s16 unk2;
    s32 unk4[5];
    float unk18[3];
    s32 unk24[9];
} M738_STAGEPARAM;

/* One camera of the camera object (0xB8) */
typedef struct M738Cam_s {
    s32 animOn; /* 0x00 */
    s32 unk4; /* 0x04 */
    s32 mdlId; /* 0x08 */
    M738_CAMVIEW view; /* 0x0C */
    M738_CAMVIEW view2; /* 0x28 */
    HuVecF pos; /* 0x44 */
    HuVecF up; /* 0x50 */
    HuVecF target; /* 0x5C */
    float fov; /* 0x68 */
    float near; /* 0x6C */
    float far; /* 0x70 */
    float aspect; /* 0x74 */
    float vpX; /* 0x78 */
    float vpY; /* 0x7C */
    float vpW; /* 0x80 */
    float vpH; /* 0x84 */
    float scX; /* 0x88 */
    float scY; /* 0x8C */
    float scW; /* 0x90 */
    float scH; /* 0x94 */
    s32 mode; /* 0x98 */
    s32 time; /* 0x9C */
    float speed; /* 0xA0 */
    u8 padA4[0x14];
} M738_CAM;

typedef struct M738CamWork_s {
    u32 camBit; /* 0x00 */
    float shadowDist; /* 0x04 */
    float shadowFov; /* 0x08 */
    HuVecF lightDir; /* 0x0C */
    GXColor shadowCol; /* 0x18 */
    void (*hook)(OMOBJ *obj, s32 bit, s32 camNo); /* 0x1C */
    M738_CAM cam[16]; /* 0x20 */
    u8 padBA0[8];
} M738_CAMWORK;

typedef void (*M738_CAMHOOK)(OMOBJ *obj, s32 arg, s32 camNo);

/* main.c (all .bss lives there) */
extern OMOBJMAN *lbl_1_bss_DE4;
extern OMOBJ *lbl_1_bss_DE0;
extern OMOBJ *lbl_1_bss_DE8;
extern OMOBJ *lbl_1_bss_DF0;
s32 fn_1_BC8(s16 mode, s16 frameNo);
void fn_1_BD0(void);
s32 fn_1_C0C(void);
void fn_1_C4C(void);
s32 fn_1_C80(void);
void fn_1_CB8(M738_CAMVIEW *a, M738_CAMVIEW *b, M738_CAMVIEW *out, float t);
void fn_1_D78(OMOBJ *obj, s32 arg, s32 camNo);
s32 fn_1_EFC(void);
s32 fn_1_F0C(s32 team);
s32 fn_1_F24(s32 no);
void fn_1_F3C(s32 no);
void fn_1_F58(s32 no);
s32 fn_1_F74(s32 no);
s32 fn_1_F80(s32 no);
s32 fn_1_F88(void);
s32 fn_1_F98(void);
s32 fn_1_FD4(void);
s32 fn_1_FE8(s32 no);
s32 fn_1_1000(u32 team);
void fn_1_10DC(s32 no, s32 team, s32 charNo);

/* b.c */
void fn_1_1108(OMOBJMAN *objman);
void fn_1_11D0(OMOBJMAN *objman, HuVecF *pos, HuVecF *target, GXColor *color);
void fn_1_1330(void);
void fn_1_18B8(OMOBJMAN *objman, u32 camBit, float fov, float near, float far, float dist, M738_CAMVIEW *view);
void fn_1_2504(M738_CAMHOOK hook);
void fn_1_2950(u32 camBit, void *data);
s32 fn_1_2EA8(u32 camBit);
void fn_1_34D8(OMOBJMAN *objman, void *param);
float fn_1_4D7C(float a, float b, float t);
void fn_1_5250(HuVecF *a, HuVecF *b, float t, HuVecF *out);
void fn_1_6948(OMOBJMAN *objman);
void fn_1_6BF0(void);

/* d.c */
void fn_1_A1D4(OMOBJMAN *objman);
void fn_1_A2D4(void);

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
    u8 unkD8[0xF0 - 0xD8];
};

typedef struct M738ColWork_s {
    M738_COL *actor[11];
    M738_COL *obj[20];
} M738_COLWORK;


/* Player body shared by c.c (players) and d.c (stage objects); fields named from use */
typedef struct M738PlayerParam_s {
    float unk0;
    float height; /* 0x4 */
    float speed; /* 0x8 */
    float unkC;
    float dashSpeed; /* 0x10 */
    s32 motWin; /* 0x14 */
    s32 unk18;
    s32 motWin2; /* 0x1C */
    s32 motLose; /* 0x20 */
    float ofsY; /* 0x24 */
    float ofsZ; /* 0x28 */
} M738_PLAYERPARAM;

typedef struct M738Player_s {
    M738_COL col;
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
    s32 unk168;
    s32 comWait; /* 0x16C */
    s32 comDash; /* 0x170 */
    float comBoredom; /* 0x174 */
    float unk178;
    float comAngOfs; /* 0x17C */
    s32 comTime; /* 0x180 */
    HuVecF comPos; /* 0x184 */
    float unk190;
    float unk194;
    s32 shadowOn; /* 0x198 */
    s32 shadowOld; /* 0x19C */
    s32 hit; /* 0x1A0 */
    s32 effMdlId; /* 0x1A4 */
    s32 timer; /* 0x1A8 */
    s32 dashTime; /* 0x1AC */
    s32 dashWait; /* 0x1B0 */
    s32 hitTime; /* 0x1B4 */
    s32 hitTime2; /* 0x1B8 */
    s32 seTime; /* 0x1BC */
    s32 seTime2; /* 0x1C0 */
    M738_PLAYERPARAM param; /* 0x1C4 */
} M738_PLAYER;

typedef struct M738MotData_s {
    s32 dataNum;
    float shift;
    u32 attr;
} M738_MOTDATA;

typedef struct M738ObjData_s {
    s32 num;
    s32 local;
    s32 kind;
    s16 noBase;
    s16 layer;
    u32 attr;
    s32 shadow;
    s32 dataNum;
    M738_MOTDATA *mot;
    HuVecF *pos;
    float rotY;
    OMOBJ_FUNC func;
} M738_OBJDATA;

typedef struct M738ObjWork_s {
    M738_PLAYER player;
    M738_OBJDATA *data; /* 0x1F0 */
    s32 no; /* 0x1F4 */
    s32 time; /* 0x1F8 */
    HuVecF basePos; /* 0x1FC */
    s32 spin; /* 0x208 */
    s32 mode; /* 0x20C */
    s32 timer; /* 0x210 */
    s32 unk214;
    s32 unk218;
    s32 unk21C;
    s32 unk220;
    float rate; /* 0x224 */
    float dir; /* 0x228 */
    float ang1; /* 0x22C */
    float unk230;
    float ang2; /* 0x234 */
    u8 unk238[0x2C8 - 0x238];
    s32 seNo; /* 0x2C8 */
    s32 active; /* 0x2CC */
} M738_OBJWORK;

/* Collision header plus its poly part, used to set up the stage walls */
typedef struct M738ColPolyInit_s {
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
    float unk30;
    M738_COLSEG *seg;
    s32 segNum;
    HuVecF unk3C;
    HuVecF unk48;
    HuVecF unk54;
} M738_COLPOLYINIT;

s32 fn_1_4B64(s32 dataNum);
s32 fn_1_4C6C(s32 mdlId, s32 dataNum);
s32 fn_1_856C(M738_COL *col, M738_COL *other);
void fn_1_8B40(M738_PLAYER *player);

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
