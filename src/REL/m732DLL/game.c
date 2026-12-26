#include "REL/m732DLL.h"
#include "REL/m732DLL_vec.h"
#include "game/mg/score.h"
#include "game/mic.h"

/* m732: game.c. Written from the asm, with helpers ported from m727, m716, m701, m711, m783
   and m782 where the code is the same. */

void __construct_array(void *block, void *ctor, void *dtor, u32 size, u32 num);
void __destroy_arr(void *block, void *dtor, u32 size, u32 num);

static inline void *M732_VecData(M732_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M732_VecFree(M732_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_12FB0(data);
}

static inline s16 *M732_VecEnd16(M732_VECTOR *vec)
{
    return (s16 *)vec->data + vec->size;
}

static inline void M732_VecInit(M732_VECTOR *vec)
{
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
}

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M732_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M732_PTMF;

#define M732_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M732_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))
#define M732_SETSTATE(obj, lbl)      \
    {                                \
        M732_PTMF next = lbl;        \
        (obj)->state = next;         \
    }
/* Virtual deleting destructor (vtbl[2], vtable at 0). */
#define M732_VDEL(obj, del) ((void *(*)(void *, s16))(*(void ***)(obj))[2])((obj), (del))

/* A handler that calls a member function on an object (registered with an event dispatcher). */
typedef struct M732_PTMFHANDLER_s {
    void **vtbl; /* 0x00 */
    M732_PTMF ptmf; /* 0x04 */
    void *obj; /* 0x10 */
} M732_PTMFHANDLER;

typedef struct M732_BOUND_s {
    M732_PTMF ptmf;
    void *obj;
} M732_BOUND;

/* What a controller reads each frame. */
typedef struct M732_INPUT_s {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float mag; /* 0x08 */
    u32 btn; /* 0x0C: pressed this frame */
    u32 btnHeld; /* 0x10 */
} M732_INPUT;

struct M732_GPLAYER_s;
typedef struct M732_GPLAYER_s M732_GPLAYER;

/* A controller (vtbl lbl_1_data_20C): fills input each frame (vtbl[3]). */
typedef struct M732_CTRL_s {
    void **vtbl; /* 0x00 */
    M732_INPUT input; /* 0x04 */
    u32 pad18; /* 0x18 */
    struct M732_GPLAYER_s *player; /* 0x1C */
} M732_CTRL;

/* The pad reader (0x24, vtbl lbl_1_data_1E8). */
typedef struct M732_PADINPUT_s {
    M732_CTRL base; /* 0x00 */
    u32 pad20;
} M732_PADINPUT;

/* A controller with a camera-relative pad (vtbl lbl_1_data_1F8). */
typedef struct M732_PADCTRLBASE_s {
    M732_CTRL base; /* 0x00 */
    M732_COMPAD pad; /* 0x20 */
} M732_PADCTRLBASE;

/* The human controller (0x48, vtbl lbl_1_data_1D4). */
typedef struct M732_PADCTRL_s {
    M732_PADCTRLBASE base; /* 0x00 */
    s32 padNo; /* 0x44 */
} M732_PADCTRL;

/* The computer controller (0x80, vtbl lbl_1_data_1C0). */
typedef struct M732_COMCTRL_s {
    M732_PADCTRLBASE base; /* 0x00 */
    s32 comDif; /* 0x44 */
    HuVecF pos; /* 0x48 */
    HuVecF move; /* 0x54 */
    u8 walking; /* 0x60 */
    float goalX; /* 0x64 */
    s32 wait; /* 0x68 */
    M732_EVDISPATCH disp; /* 0x6C */
    M732_PTMF state; /* 0x74 */
} M732_COMCTRL;

/* The computer that drops the blocks (0x40, vtbl lbl_1_data_1B0): waits a random time from
   its level's range, then drops on a side. */
typedef struct M732_DROPCTRL_s {
    M732_CTRL base; /* 0x00 */
    s32 level; /* 0x20 */
    s32 wait; /* 0x24 */
    s32 side; /* 0x28: -1 before the first drop */
    M732_EVDISPATCH disp; /* 0x2C */
    M732_PTMF state; /* 0x34 */
} M732_DROPCTRL;

/* A player (0x8C; event id 3, vtbl lbl_1_data_AC at 0x8). */
struct M732_GPLAYER_s {
    M732_LISTENER listener; /* 0x00 */
    HuVecF pos; /* 0x10 */
    HuVecF prevPos; /* 0x1C */
    HuVecF rot; /* 0x28 */
    u8 alive; /* 0x34 */
    u8 done; /* 0x35 */
    u8 pad36[2];
    s32 playerNo; /* 0x38 */
    s32 slot; /* 0x3C: 1 to 3 */
    s16 model; /* 0x40 */
    s16 charModel; /* 0x42 */
    u8 scored; /* 0x44 */
    s32 points; /* 0x48 */
    s32 motNo; /* 0x4C */
    s32 timer; /* 0x50 */
    float velY; /* 0x54 */
    u8 vibrated; /* 0x58 */
    s32 wait; /* 0x5C */
    u8 started; /* 0x60 */
    MGPLAYER *actor; /* 0x64 */
    M732_CTRL *ctrl; /* 0x68 */
    M732_EVDISPATCH disp; /* 0x6C */
    M732_PTMF state; /* 0x74 */
    M732_VECTOR mots; /* 0x80: s16 motion ids */
};

/* A sparkle (0x40; event id 7, vtbl lbl_1_data_394, hook vtbl at 0x14). */
typedef struct M732_EFFECT_s {
    M732_LISTENER listener; /* 0x00 */
    M732_HOOKOBJ hook; /* 0x10 */
    ANIMDATA *anim; /* 0x18 */
    HuVecF pos; /* 0x1C */
    HuVecF rot; /* 0x28 */
    float scale; /* 0x34 */
    float alpha; /* 0x38 */
    u8 active; /* 0x3C */
} M732_EFFECT;

/* A falling block (0x80, vtbl lbl_1_data_384): slides across from one side, sparkling, and
   falls away when a player lands on it. */
typedef struct M732_BLOCK_s {
    M732_MOTMODEL mm; /* 0x00 */
    HuVecF pos; /* 0x10 */
    HuVecF rot; /* 0x1C */
    HuVecF dir; /* 0x28 */
    float speed; /* 0x34 */
    u8 active; /* 0x38 */
    s32 side; /* 0x3C: -1 when idle */
    u8 solid; /* 0x40 */
    s32 sparkWait; /* 0x44 */
    float fade; /* 0x48 */
    M732_EFFECT *effects[10]; /* 0x4C */
    M732_PTMF state; /* 0x74 */
} M732_BLOCK;

/* The blocks (0xAC; event id 4, vtbl lbl_1_data_384; lbl_1_bss_14): twenty blocks, sent in
   from the side the dropper picks. */
typedef struct M732_BLOCKS_s {
    M732_LISTENER listener; /* 0x00 */
    s32 wait; /* 0x10 */
    u8 stopped; /* 0x14 */
    float rate; /* 0x18 */
    float fade; /* 0x1C */
    M732_BLOCK *blocks[20]; /* 0x20 */
    s32 queue[10]; /* 0x70 */
    M732_VECTOR list; /* 0x98 */
    M732_EVDISPATCH disp; /* 0xA4 */
} M732_BLOCKS;

/* A stage camera that remembers the pose it started in. */
typedef struct M732_STAGECAM_s {
    M732_CAMERA cam; /* 0x00 */
    HuVecF basePos; /* 0x24 */
    HuVecF baseTarget; /* 0x30 */
    u8 pad3C[0x10];
    u8 moved; /* 0x4C */
} M732_STAGECAM;

/* The stage camera (0xFC; event id 8, vtbl lbl_1_data_444; lbl_1_bss_10): pulls back to
   show the result. */
typedef struct M732_STAGE_s {
    M732_LISTENER listener; /* 0x00 */
    u8 allOut; /* 0x10 */
    M732_STAGECAM sc; /* 0x14 */
    M732_STAGECAM saved; /* 0x64 */
    M732_DEBUGCAM dbg; /* 0xB4 */
    HuVecF goal; /* 0xDC */
    M732_PTMF state; /* 0xE8 */
    M732_EVDISPATCH disp; /* 0xF4 */
} M732_STAGE;

/* The mic (0x48; event id 5, vtbl lbl_1_data_4B8; lbl_1_bss_4C): the dropper can say which
   side to drop on. */
typedef struct M732_MIC_s {
    M732_LISTENER listener; /* 0x00 */
    u32 pad10;
    s32 padNo; /* 0x14 */
    s32 cooldown; /* 0x18 */
    u8 ready; /* 0x1C */
    M732_EVDISPATCH disp; /* 0x20 */
    M732_EVDISPATCH disp2; /* 0x28 */
    M732_PTMF state; /* 0x30 */
    M732_VECTOR contexts; /* 0x3C: s16 */
} M732_MIC;

/* The floor (0x58; event id 1, vtbl lbl_1_data_594; lbl_1_bss_28): rises at the start and
   sinks at the end; its collision model is the players' ground. */
typedef struct M732_FLOOR_s {
    M732_LISTENER listener; /* 0x00 */
    HuVecF pos; /* 0x10 */
    HuVecF dir; /* 0x1C */
    float speed; /* 0x28 */
    s32 seUp; /* 0x2C */
    s32 seDown; /* 0x30 */
    M732_MODEL *model; /* 0x34 */
    M732_MODEL *colModel; /* 0x38 */
    M732_EVDISPATCH disp; /* 0x3C */
    M732_EVDISPATCH disp2; /* 0x44 */
    M732_PTMF state; /* 0x4C */
} M732_FLOOR;

/* The player who drops the blocks (0x90; event id 2, vtbl lbl_1_data_670): stands on a
   board at the top left and picks the side each block comes from. */
typedef struct M732_DROPPER_s {
    M732_LISTENER listener; /* 0x00 */
    M732_PLAYER player; /* 0x10 */
    s32 playerNo; /* 0x28 */
    s32 slot; /* 0x2C */
    s32 model; /* 0x30 */
    s32 charNo; /* 0x34 */
    u32 motion; /* 0x38 */
    HuVecF pos; /* 0x3C */
    float rotY; /* 0x48 */
    u8 dropped; /* 0x4C */
    s32 unk50; /* 0x50 */
    s32 com; /* 0x54 */
    float bob; /* 0x58: degrees */
    u8 done; /* 0x5C */
    s32 blink; /* 0x60 */
    s32 lastSide; /* 0x64 */
    M732_MOTMODEL *board; /* 0x68 */
    M732_MOTMODEL *arrow; /* 0x6C */
    M732_CTRL *ctrl; /* 0x70 */
    M732_EVDISPATCH disp; /* 0x74 */
    M732_EVDISPATCH disp2; /* 0x7C */
    M732_PTMF state; /* 0x84 */
} M732_DROPPER;

static inline void M732_DropMotion(M732_DROPPER *gp, u32 dataNum, u32 attr)
{
    if (gp->motion != dataNum) {
        fn_1_16D58(&gp->player.chr, dataNum, 8.0f, 0.0f, attr);
        gp->motion = dataNum;
    }
}

/* A background model that drifts in a circle (0x40; event id 6). */
typedef struct M732_CLOUD_s {
    M732_MODEL model; /* 0x00 */
    u16 pad2;
    M732_LISTENER listener; /* 0x04: vtbl at 0xC */
    HuVecF pos; /* 0x14 */
    HuVecF rot; /* 0x20 */
    float angle; /* 0x2C: degrees */
    void **vtbl; /* 0x30 */
    M732_PTMF state; /* 0x34 */
} M732_CLOUD;

/* What the game knows of its players (0x6C; event id 8, vtbl lbl_1_data_2B8; lbl_1_bss_18):
   copied from the three dodging players and the dropper every frame. */
typedef struct M732_ROSTER_s {
    M732_LISTENER listener; /* 0x00 */
    s32 slot[3]; /* 0x10 */
    HuVecF pos[3]; /* 0x1C */
    u8 alive[3]; /* 0x40 */
    u8 done[3]; /* 0x43 */
    u8 dropperCom; /* 0x46 */
    s32 dropperNo; /* 0x48 */
    s32 dropperChar; /* 0x4C */
    s32 dropperDone; /* 0x50 */
    M732_VECTOR players; /* 0x54: vector<M732_GPLAYER *> */
    M732_VECTOR droppers; /* 0x60: vector<M732_DROPPER *> */
} M732_ROSTER;

/* game.cpp: owns the stage models (0x10, vtbl lbl_1_data_240; lbl_1_bss_30). */
typedef struct M732_FACTORY_s {
    M732_EVRECV base; /* 0x00 */
    M732_VECTOR models; /* 0x04: vector<M732_MODEL *> */
} M732_FACTORY;

typedef struct M732_WORLD_s {
    u32 events; /* 0x00: owns the event broadcaster */
    M732_GOBJMAN man; /* 0x04 */
    M732_FACTORY factory; /* 0x34 */
} M732_WORLD;

/* The minigame (0x370, vtbl lbl_1_data_288). */
typedef struct M732_GAME_s {
    M732_MGCORE core; /* 0x000 */
    M732_THREAD thread; /* 0x030 */
    M732_TIMER *timer; /* 0x368 */
    struct M732_WORLD_s *world; /* 0x36C */
} M732_GAME;

void fn_1_21B0(M732_EVDISPATCH *disp, M732_BOUND *bound, s32 key);
s16 *fn_1_1CA0(M732_VECTOR *vec, u32 i);
void fn_1_1D18(M732_VECTOR *vec, s16 *pos, s32 num, s16 *value);
M732_COMCTRL *fn_1_2B74(M732_COMCTRL *com, M732_GPLAYER *player, s32 comDif);
M732_PADCTRL *fn_1_2874(M732_PADCTRL *ctrl, M732_GPLAYER *player);

/* Binds a member function to an object and registers it for an event key. */
static inline void M732_Bind(M732_EVDISPATCH *disp, M732_PTMF ptmf, void *obj, s32 key)
{
    M732_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_21B0(disp, &bound, key);
}

/* The square root the -O0 code inlines (no NaN or infinity cases). */
static inline float M732_Sqrt(float x)
{
    if (x > 0.0f) {
        double guess = __frsqrte(x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        return (float)(x * guess);
    }
    return x;
}

/* Changes the player's motion unless it is already playing. */
static inline void M732_PlayerMot(M732_GPLAYER *player, u32 motNo, u8 loop, float shift)
{
    if (player->motNo != motNo) {
        s16 motId = *fn_1_1CA0(&player->mots, motNo);
        CharModelAttrSet(player->charModel, 0x40000002);
        CharMotionShiftSet(player->charModel, motId, 0.0f, shift, loop ? 0x40000001 : 0);
        player->motNo = motNo;
    }
}

static inline void M732_PlayerMotAdd(M732_GPLAYER *player, u32 dataNum)
{
    s16 motId = CharMotionCreate(player->charModel, dataNum);
    fn_1_1D18(&player->mots, M732_VecEnd16(&player->mots), 1, &motId);
}

/* A jump off a landing: the vertical speed that reaches a fixed height. */
static inline void M732_PlayerBounce(M732_GPLAYER *player, HuVecF *pos)
{
    float vel;
    CharModelLandDustCreate(player->charModel, pos);
    if (player->actor->actor->gravity != 0.0f) {
        float s = M732_Sqrt(1.0f + 8.0f * (10000.0f / player->actor->actor->gravity));
        vel = player->actor->actor->gravity + player->actor->actor->gravity * ((-1.0f + s) * 0.5f);
    }
    else {
        vel = 0.0f;
    }
    MgActorVelYSet(player->actor->actor, vel);
    fn_1_FB98(1, 0x5F9, &player->pos);
}

static inline M732_CTRL *M732_CtrlCreate(M732_GPLAYER *player, s32 playerNo)
{
    if (GwPlayerConf[playerNo].type != 0) {
        M732_COMCTRL *com = fn_1_12EB0(sizeof(M732_COMCTRL));
        if (com) {
            com = fn_1_2B74(com, player, GwPlayerConf[playerNo].comDif);
        }
        return (M732_CTRL *)com;
    }
    else {
        M732_PADCTRL *pad = fn_1_12EB0(sizeof(M732_PADCTRL));
        if (pad) {
            pad = fn_1_2874(pad, player);
        }
        return (M732_CTRL *)pad;
    }
}

extern void *lbl_1_data_1F8[];

static inline void M732_CtrlInit(M732_PADCTRLBASE *ctrl, M732_GPLAYER *player)
{
    ctrl->base.vtbl = lbl_1_data_1F8;
    ctrl->base.player = player;
    fn_1_133BC(&ctrl->pad, 1, 0.0f);
}


/* bind2nd(less<s32>(), *pivot) and its negation for the partitions. */
typedef struct M732_PIVOT_s {
    u8 op;
    s32 *pivot;
} M732_PIVOT;

#define M732_LESS(x, pred) ((x) < *(pred)->pivot)
#define M732_NOTGREATER(x, pred) (!(*(pred)->pivot < (x)))

void fn_1_DF8C(s32 *first, s32 *last);

/* The player numbers sorted by group (group 0 first), as order[i] = player. */
static inline void M732_GroupOrder(s32 *order, s32 num)
{
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < num; i++) {
        order[i] = i | (GwPlayerConf[i].grpNo << 16);
    }
    fn_1_DF8C(order, order + num);
    for (j = 0; j < num; j++) {
        order[j] &= 7;
    }
    for (k = 0; k < num; k++) { }
}

extern s32 lbl_1_bss_0;
extern float lbl_1_bss_4;
extern float lbl_1_bss_8;
extern M732_STAGE *lbl_1_bss_10;
extern M732_BLOCKS *lbl_1_bss_14;
extern M732_ROSTER *lbl_1_bss_18;
extern M732_FLOOR *lbl_1_bss_28;
extern M732_FACTORY *lbl_1_bss_30;
extern s32 lbl_1_bss_38;
extern float lbl_1_bss_3C;
extern float lbl_1_bss_40;
extern float lbl_1_bss_44;
extern s8 lbl_1_bss_48;
extern M732_MIC *lbl_1_bss_4C;
extern s8 lbl_1_bss_50;
extern s32 lbl_1_bss_58;
extern float lbl_1_bss_5C;
extern float lbl_1_bss_60;
extern s32 lbl_1_bss_68;
extern float lbl_1_bss_6C;
extern float lbl_1_bss_70;
extern s32 lbl_1_bss_78;
extern s8 lbl_1_bss_7C;


/* The vector helpers again, with the error strings that each copy in game.cpp names. */
static inline void M732_GVecGrow(M732_VECTOR *vec, u32 newCap, u32 elemSize, char *allocMsg)
{
    u8 *data;
    data = fn_1_12EB0(newCap * elemSize);
    if (data == NULL) {
        fprintf(M732_STDERR, allocMsg);
        fn_800F6464();
    }
    if (vec->size) {
        memcpy(data, vec->data, vec->size * elemSize);
    }
    if (vec->data) {
        fn_1_12FB0(vec->data);
    }
    vec->data = data;
    vec->cap = newCap;
}

static inline void M732_GVecInsert(M732_VECTOR *vec, void *pos, u32 num, void *value, u32 elemSize, u32 maxNum, char *lenMsg, char *allocMsg)
{
    u32 index;
    u32 i;
    u8 *at;
    if (num == 0) {
        return;
    }
    if (num > maxNum || vec->size > maxNum - num) {
        fprintf(M732_STDERR, lenMsg);
        fn_800F6464();
    }
    index = ((u8 *)pos - (u8 *)vec->data) / elemSize;
    if (vec->size + num > vec->cap) {
        u32 newCap = vec->cap ? vec->cap : 1;
        while (vec->size + num > newCap) {
            if (newCap < maxNum / 2) {
                newCap *= 2;
            }
            else {
                newCap = maxNum;
            }
        }
        M732_GVecGrow(vec, newCap, elemSize, allocMsg);
    }
    at = (u8 *)vec->data + index * elemSize;
    memmove(at + num * elemSize, at, (vec->size - index) * elemSize);
    for (i = 0; i < num; i++) {
        memcpy(at + i * elemSize, value, elemSize);
    }
    vec->size += num;
}

extern M732_PTMF lbl_1_data_0;
extern M732_PTMF lbl_1_data_C;
extern M732_PTMF lbl_1_data_18;
extern M732_PTMF lbl_1_data_24;
extern M732_PTMF lbl_1_data_30;
extern M732_PTMF lbl_1_data_3C;
extern M732_PTMF lbl_1_data_48;
extern M732_PTMF lbl_1_data_54;
extern M732_PTMF lbl_1_data_60;
extern M732_PTMF lbl_1_data_6C;
extern float lbl_1_data_78;
extern M732_PTMF lbl_1_data_7C;
extern M732_PTMF lbl_1_data_88;
extern M732_PTMF lbl_1_data_94;
extern M732_PTMF lbl_1_data_A0;
extern void *lbl_1_data_AC[];
extern char lbl_1_data_BC[];
extern char lbl_1_data_DA[];
extern char lbl_1_data_F7[];
extern void *lbl_1_data_114[];
extern void *lbl_1_data_124[];
extern M732_PTMF lbl_1_data_138;
extern M732_PTMF lbl_1_data_144;
extern M732_PTMF lbl_1_data_150;
extern M732_PTMF lbl_1_data_15C;
extern M732_PTMF lbl_1_data_168;
extern M732_PTMF lbl_1_data_174;
extern M732_PTMF lbl_1_data_180;
extern M732_PTMF lbl_1_data_18C;
extern M732_PTMF lbl_1_data_198;
extern M732_PTMF lbl_1_data_1A4;
extern void *lbl_1_data_1B0[];
extern void *lbl_1_data_1C0[];
extern void *lbl_1_data_1D4[];
extern void *lbl_1_data_1E8[];
extern void *lbl_1_data_1F8[];
extern void *lbl_1_data_20C[];
extern void *lbl_1_data_21C[];
extern void *lbl_1_data_22C[];
extern void *lbl_1_data_240[];
extern char lbl_1_data_250[];
extern char lbl_1_data_26D[];
extern void *lbl_1_data_288[];
extern void *lbl_1_data_2B8[];
extern char lbl_1_data_2C8[];
extern char lbl_1_data_2E6[];
extern char lbl_1_data_303[];
extern u32 lbl_1_data_320;
extern M732_PTMF lbl_1_data_324;
extern M732_PTMF lbl_1_data_330;
extern M732_PTMF lbl_1_data_33C;
extern M732_PTMF lbl_1_data_348;
extern M732_PTMF lbl_1_data_354;
extern M732_PTMF lbl_1_data_360;
extern M732_PTMF lbl_1_data_36C;
extern M732_PTMF lbl_1_data_378;
extern void *lbl_1_data_384[];
extern void *lbl_1_data_394[];
extern void *lbl_1_data_3B8[];
extern char lbl_1_data_3D8[];
extern char lbl_1_data_3F5[];
extern void *lbl_1_data_410[];
extern M732_PTMF lbl_1_data_420;
extern M732_PTMF lbl_1_data_42C;
extern M732_PTMF lbl_1_data_438;
extern void *lbl_1_data_444[];
extern char lbl_1_data_454[];
extern void *lbl_1_data_474[];
extern M732_PTMF lbl_1_data_488;
extern M732_PTMF lbl_1_data_494;
extern M732_PTMF lbl_1_data_4A0;
extern M732_PTMF lbl_1_data_4AC;
extern void *lbl_1_data_4B8[];
extern char lbl_1_data_4C8[];
extern char lbl_1_data_4E5[];
extern void *lbl_1_data_500[];
extern M732_PTMF lbl_1_data_510;
extern M732_PTMF lbl_1_data_51C;
extern M732_PTMF lbl_1_data_528;
extern M732_PTMF lbl_1_data_534;
extern M732_PTMF lbl_1_data_540;
extern M732_PTMF lbl_1_data_54C;
extern M732_PTMF lbl_1_data_558;
extern M732_PTMF lbl_1_data_564;
extern M732_PTMF lbl_1_data_570;
extern M732_PTMF lbl_1_data_57C;
extern M732_PTMF lbl_1_data_588;
extern void *lbl_1_data_594[];
extern void *lbl_1_data_5A4[];
extern M732_PTMF lbl_1_data_5B8;
extern M732_PTMF lbl_1_data_5C4;
extern M732_PTMF lbl_1_data_5D0;
extern M732_PTMF lbl_1_data_5DC;
extern M732_PTMF lbl_1_data_5E8;
extern M732_PTMF lbl_1_data_5F4;
extern M732_PTMF lbl_1_data_600;
extern M732_PTMF lbl_1_data_60C;
extern M732_PTMF lbl_1_data_618;
extern M732_PTMF lbl_1_data_624;
extern float lbl_1_data_630;
extern M732_PTMF lbl_1_data_634;
extern M732_PTMF lbl_1_data_640;
extern M732_PTMF lbl_1_data_64C;
extern M732_PTMF lbl_1_data_658;
extern M732_PTMF lbl_1_data_664;
extern void *lbl_1_data_670[];
extern void *lbl_1_data_680[];
extern M732_PTMF lbl_1_data_690;
extern M732_PTMF lbl_1_data_69C;
extern void *lbl_1_data_6A8[];
extern void *lbl_1_data_6C8[];
M732_CTRL *fn_1_0(M732_GPLAYER *player, s32 playerNo);
M732_GPLAYER *fn_1_C8(M732_GPLAYER *player, s32 slot, s32 playerNo);
M732_VECTOR *fn_1_6F0(M732_VECTOR *vec, s16 del);
M732_VECTOR *fn_1_784(M732_VECTOR *vec, s16 del);
M732_GPLAYER *fn_1_810(M732_GPLAYER *player, s16 del);
BOOL fn_1_90C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_994(M732_GPLAYER *player);
void fn_1_9AC(M732_GPLAYER *player, u32 motNo, u8 loop, float shift);
void fn_1_A58(M732_GPLAYER *player, u32 dataNum);
void fn_1_ACC(M732_GPLAYER *player);
void fn_1_C34(M732_GPLAYER *player);
void fn_1_CB4(M732_GPLAYER *player);
void fn_1_CB8(M732_GPLAYER *player);
void fn_1_F24(M732_GPLAYER *player);
void fn_1_1358(M732_GPLAYER *player);
void fn_1_14C4(M732_GPLAYER *player);
void fn_1_16C8(M732_GPLAYER *player);
void fn_1_1838(M732_GPLAYER *player);
void fn_1_187C(M732_GPLAYER *player);
void fn_1_18E8(M732_GPLAYER *player);
void fn_1_1960(M732_GPLAYER *player, M732_EVMSG *msg);
s32 fn_1_1A18(M732_GPLAYER *player, HuVecF *pos);
M732_VECTOR *fn_1_1C1C(M732_VECTOR *vec, s16 del);
s16 *fn_1_1CA0(M732_VECTOR *vec, u32 i);
void fn_1_1D18(M732_VECTOR *vec, s16 *pos, s32 num, s16 *value);
M732_PADINPUT *fn_1_20C8(M732_PADINPUT *in, s16 del);
void **fn_1_2134(void **ptr, s16 del);
void fn_1_21B0(M732_EVDISPATCH *disp, M732_BOUND *bound, s32 key);
M732_EVRECV *fn_1_2260(M732_EVRECV *recv, s16 del);
void fn_1_22B8(M732_PTMFHANDLER *handler, M732_EVMSG *msg);
void fn_1_2304(void);
double fn_1_2384(double sec);
s32 fn_1_2398(s32 sec);
M732_CTRL *fn_1_23A0(M732_CTRL *ctrl, struct M732_GPLAYER_s *player);
M732_EVRECV *fn_1_23B4(M732_EVRECV *recv, s16 del);
void fn_1_240C(M732_CTRL *ctrl);
M732_PADCTRLBASE *fn_1_2484(M732_PADCTRLBASE *ctrl, M732_GPLAYER *player);
M732_PADCTRLBASE *fn_1_24E0(M732_PADCTRLBASE *ctrl, s16 del);
void fn_1_2544(M732_CTRL *ctrl);
M732_PADINPUT *fn_1_25BC(M732_PADINPUT *in, struct M732_GPLAYER_s *player);
void fn_1_25DC(M732_PADINPUT *in, M732_INPUT *input);
M732_PADCTRL *fn_1_2874(M732_PADCTRL *ctrl, M732_GPLAYER *player);
void fn_1_2910(M732_PADCTRL *ctrl, M732_INPUT *input);
M732_COMCTRL *fn_1_2B74(M732_COMCTRL *com, M732_GPLAYER *player, s32 comDif);
M732_COMCTRL *fn_1_2DD4(M732_COMCTRL *com, s16 del);
void fn_1_2E58(M732_COMCTRL *com);
void fn_1_2ED8(void *obj);
void fn_1_2EDC(M732_COMCTRL *com);
BOOL fn_1_3B2C(void *ai);
void fn_1_3B34(M732_COMCTRL *com);
void fn_1_3B78(M732_COMCTRL *com);
M732_DROPCTRL *fn_1_3BBC(M732_DROPCTRL *ctrl, struct M732_GPLAYER_s *player, s32 level);
M732_DROPCTRL *fn_1_3D8C(M732_DROPCTRL *ctrl, s16 del);
void fn_1_3E04(M732_DROPCTRL *ctrl, M732_INPUT *input);
void fn_1_3E54(M732_DROPCTRL *ctrl);
void fn_1_3E58(M732_DROPCTRL *ctrl);
void fn_1_3FC4(M732_DROPCTRL *ctrl);
void fn_1_40AC(M732_DROPCTRL *ctrl);
void fn_1_40F0(void *obj);
M732_PADCTRL *fn_1_40F4(M732_PADCTRL *ctrl, s16 del);
M732_PADINPUT *fn_1_416C(M732_PADINPUT *in, s16 del);
void fn_1_41D8(M732_EVDISPATCH *disp, M732_BOUND *bound, s32 key);
void fn_1_4288(M732_EVDISPATCH *disp, M732_BOUND *bound, s32 key);
M732_PADINPUT *fn_1_4338(M732_PADINPUT *in, s16 del);
M732_PADINPUT *fn_1_43A4(M732_PADINPUT *in, s16 del);
void fn_1_4410(M732_PTMFHANDLER *handler, M732_EVMSG *msg);
void fn_1_445C(M732_PTMFHANDLER *handler, M732_EVMSG *msg);
ANIMDATA *fn_1_44A8(u32 dataNum);
M732_FACTORY *fn_1_44F4(M732_FACTORY *factory);
M732_VECTOR *fn_1_45BC(M732_VECTOR *vec, s16 del);
M732_VECTOR *fn_1_4650(M732_VECTOR *vec, s16 del);
M732_FACTORY *fn_1_46DC(M732_FACTORY *factory, s16 del);
void fn_1_47BC(s16 layer);
void fn_1_47DC(M732_FACTORY *factory);
s32 fn_1_4A00(s32 playerNo);
void fn_1_4A7C(M732_FACTORY *factory);
void fn_1_4B38(M732_FACTORY *factory);
void fn_1_4BB4(void *obj);
void fn_1_4BB8(void *obj);
void fn_1_4BBC(M732_FACTORY *factory, M732_EVMSG *msg);
void fn_1_4C34(void *obj, M732_EVMSG *msg);
void fn_1_4C38(void *obj, M732_EVMSG *msg);
M732_VECTOR *fn_1_4C3C(M732_VECTOR *vec, s16 del);
void fn_1_4CC0(M732_VECTOR *vec, u32 *pos, s32 num, u32 *value);
M732_TREE *fn_1_5078(M732_TREE *tree, s16 del);
void fn_1_50D4(M732_VECTOR *vec);
M732_GAME *fn_1_5170(M732_GAME *game);
M732_GAME *fn_1_5288(M732_GAME *game, s16 del);
void fn_1_536C(M732_GAME *game);
void fn_1_5474(M732_GAME *game);
void fn_1_54B0(M732_GAME *game);
u8 fn_1_56C4(M732_GAME *game);
u8 fn_1_57D4(M732_GAME *game);
s32 fn_1_5854(M732_GAME *game);
void fn_1_58C4(void *obj);
M732_WORLD **fn_1_58C8(M732_WORLD **owner, s16 del);
M732_TIMER **fn_1_5954(M732_TIMER **owner, s16 del);
void fn_1_59AC(void);
M732_ROSTER *fn_1_5A3C(M732_ROSTER *obj);
M732_VECTOR *fn_1_5AF4(M732_VECTOR *vec, s16 del);
M732_VECTOR *fn_1_5B88(M732_VECTOR *vec, s16 del);
M732_VECTOR *fn_1_5C14(M732_VECTOR *vec, s16 del);
M732_VECTOR *fn_1_5CA8(M732_VECTOR *vec, s16 del);
M732_ROSTER *fn_1_5D34(M732_ROSTER *obj, s16 del);
void fn_1_5E44(M732_ROSTER *floater);
void fn_1_5E7C(M732_ROSTER *roster);
M732_VECTOR *fn_1_5FEC(M732_VECTOR *vec, s16 del);
M732_VECTOR *fn_1_6080(M732_VECTOR *vec, s16 del);
void fn_1_610C(M732_ROSTER *roster);
void fn_1_6224(M732_ROSTER *roster);
void fn_1_6338(M732_ROSTER *roster);
M732_GPLAYER *fn_1_63EC(M732_ROSTER *roster, s32 playerNo);
M732_GPLAYER **fn_1_6450(M732_VECTOR *vec, u32 i);
M732_TREE *fn_1_64C8(M732_TREE *tree, s16 del);
ANIMDATA *fn_1_6524(u32 dataNum);
M732_EFFECT *fn_1_6570(M732_EFFECT *effect);
M732_EFFECT *fn_1_66B8(M732_EFFECT *dbg, s16 del);
void fn_1_675C(M732_EFFECT *effect);
void fn_1_684C(M732_EFFECT *effect, Mtx *view);
void fn_1_6D4C(M732_EFFECT *effect, HuVecF *pos);
void fn_1_6EB0(M732_EFFECT *effect, float rate);
M732_BLOCK *fn_1_6ECC(M732_BLOCK *block, u32 dataNum);
M732_BLOCK *fn_1_723C(M732_BLOCK *block, s16 del);
void fn_1_72AC(M732_BLOCK *block);
void fn_1_7384(M732_BLOCK *block);
void fn_1_7388(M732_BLOCK *block);
void fn_1_7684(M732_BLOCK *block);
void fn_1_7784(M732_BLOCK *block, HuVecF *pos, s32 side);
void fn_1_7908(M732_BLOCK *block);
M732_BLOCKS *fn_1_7994(M732_BLOCKS *blocks);
M732_VECTOR *fn_1_8094(M732_VECTOR *vec, s16 del);
M732_VECTOR *fn_1_8128(M732_VECTOR *vec, s16 del);
M732_BLOCKS *fn_1_81B4(M732_BLOCKS *blocks, s16 del);
void fn_1_82B0(M732_BLOCKS *blocks);
u8 fn_1_8AAC(M732_BLOCKS *blocks, HuVecF *pos, s32 index);
u8 fn_1_8B64(M732_BLOCKS *blocks, HuVecF *dir, s32 index);
u8 fn_1_8C1C(M732_BLOCKS *blocks, u8 *solid, s32 index);
u8 fn_1_8CAC(M732_BLOCKS *blocks, s32 index);
void fn_1_8DB4(M732_BLOCKS *blocks);
void fn_1_8FCC(M732_BLOCKS *blocks);
void fn_1_8FD8(M732_BLOCKS *blocks);
M732_EFFECT *fn_1_8FF4(M732_EFFECT *race, s16 del);
void **fn_1_9074(void **ptr, s16 del);
void fn_1_90F0(M732_EFFECT **slot);
M732_BLOCK **fn_1_911C(M732_BLOCK **slot, s16 del);
void fn_1_91A8(M732_BLOCK **slot);
void fn_1_91D4(M732_BLOCK **slot, M732_BLOCK *model);
void fn_1_91DC(M732_EFFECT **slot, M732_EFFECT *model);
char **fn_1_91E4(M732_VECTOR *vec, char **pos);
M732_PADINPUT *fn_1_9274(M732_PADINPUT *in, s16 del);
M732_TREE *fn_1_92E0(M732_TREE *tree, s16 del);
void fn_1_933C(M732_EVDISPATCH *disp, M732_BOUND *bound, s32 key);
void fn_1_93EC(M732_PTMFHANDLER *handler, M732_EVMSG *msg);
void fn_1_94A8(void);
M732_STAGE *fn_1_9528(M732_STAGE *stage);
void fn_1_9848(M732_STAGE *stage);
void fn_1_989C(void *obj);
void fn_1_98A0(M732_STAGE *stage);
void fn_1_98A4(M732_STAGE *stage);
void fn_1_98CC(M732_STAGE *stage, M732_EVMSG *msg);
void fn_1_9994(M732_STAGE *stage);
void fn_1_9BD4(M732_STAGE *stage, float rate);
HuVecF fn_1_9CAC(M732_STAGE *stage);
M732_STAGE *fn_1_9CC8(M732_STAGE *stage, s16 del);
M732_TREE *fn_1_9D50(M732_TREE *tree, s16 del);
void fn_1_9DAC(M732_EVDISPATCH *disp, M732_BOUND *bound, s32 key);
void fn_1_9E5C(M732_PTMFHANDLER *handler, M732_EVMSG *msg);
M732_PADINPUT *fn_1_9EA8(M732_PADINPUT *in, s16 del);
M732_MIC *fn_1_9F14(M732_MIC *mic);
M732_MIC *fn_1_A308(M732_MIC *mic, s16 del);
void fn_1_A3FC(HUMC_RESPONSE *resp);
void fn_1_A4CC(M732_MIC *mic);
void fn_1_A538(M732_MIC *mic);
void fn_1_A53C(void *obj);
void fn_1_A540(M732_MIC *mic);
void fn_1_A5E0(M732_MIC *mic, M732_EVMSG *msg);
void fn_1_A608(M732_MIC *mic);
M732_PADINPUT *fn_1_A628(M732_PADINPUT *in, s16 del);
M732_TREE *fn_1_A694(M732_TREE *tree, s16 del);
void fn_1_A6F0(M732_EVDISPATCH *disp, M732_BOUND *bound, s32 key);
void fn_1_A7A0(M732_PTMFHANDLER *handler, M732_EVMSG *msg);
M732_FLOOR *fn_1_A7EC(M732_FLOOR *floor);
M732_FLOOR *fn_1_ACD4(M732_FLOOR *floor, s16 del);
void fn_1_ADE0(M732_FLOOR *floor);
void fn_1_AE78(M732_FLOOR *floor);
void fn_1_AE7C(M732_FLOOR *floor);
void fn_1_AF9C(M732_FLOOR *floor);
void fn_1_B0F4(M732_FLOOR *floor);
void fn_1_B294(M732_FLOOR *floor);
void fn_1_B308(M732_FLOOR *floor);
void fn_1_B34C(M732_FLOOR *floor);
void fn_1_B560(M732_FLOOR *floor, M732_EVMSG *msg);
M732_MODEL **fn_1_B68C(M732_MODEL **slot, s16 del);
M732_TREE *fn_1_B708(M732_TREE *tree, s16 del);
void fn_1_B764(M732_EVDISPATCH *disp, M732_BOUND *bound, s32 key);
M732_PADINPUT *fn_1_B814(M732_PADINPUT *in, s16 del);
void fn_1_B880(M732_PTMFHANDLER *handler, M732_EVMSG *msg);
M732_CTRL *fn_1_B8CC(M732_DROPPER *dropper, s32 playerNo);
M732_DROPPER *fn_1_B99C(M732_DROPPER *dropper, s32 slot, s32 playerNo);
M732_DROPPER *fn_1_C1E0(M732_DROPPER *dropper, s16 del);
void fn_1_C2D4(M732_DROPPER *gp, u32 dataNum, u8 loop, float shift);
void fn_1_C364(M732_DROPPER *dropper);
void fn_1_C5A8(M732_DROPPER *dropper);
void fn_1_C5AC(M732_DROPPER *dropper);
void fn_1_C638(M732_DROPPER *dropper);
void fn_1_C6E8(M732_DROPPER *dropper);
void fn_1_C830(M732_DROPPER *gp, M732_EVMSG *msg);
void fn_1_C8DC(M732_DROPPER *gp);
void fn_1_CA14(M732_DROPPER *dropper);
void fn_1_CA58(M732_DROPPER *dropper);
void fn_1_CA9C(M732_DROPPER *dropper);
void fn_1_CAA8(M732_DROPPER *dropper, M732_EVMSG *msg);
void fn_1_CB40(M732_DROPPER *dropper, M732_EVMSG *msg);
void fn_1_CC28(M732_DROPPER *dropper, M732_EVMSG *msg);
float fn_1_CCF8(HuVecF *dir);
u8 fn_1_CD50(float *angle, float *target, float *speed);
void **fn_1_D09C(void **ptr, s16 del);
M732_MOTMODEL **fn_1_D118(M732_MOTMODEL **owner, s16 del);
void fn_1_D170(M732_EVDISPATCH *disp, M732_BOUND *bound, s32 key);
M732_PADINPUT *fn_1_D220(M732_PADINPUT *in, s16 del);
void fn_1_D28C(M732_PTMFHANDLER *handler, M732_EVMSG *msg);
void fn_1_D2D8(void);
M732_CLOUD *fn_1_D358(M732_CLOUD *cloud, u32 dataNum);
M732_MODEL *fn_1_D51C(M732_MODEL *vec, s16 del);
M732_CLOUD *fn_1_D57C(M732_CLOUD *cloud, s16 del);
void fn_1_D60C(M732_CLOUD *cloud);
void fn_1_D654(void *obj);
void fn_1_D658(M732_CLOUD *cloud);
M732_CLOUD *fn_1_D738(M732_CLOUD *cloud, u32 dataNum);
M732_CLOUD *fn_1_D944(M732_CLOUD *cloud, s16 del);
void fn_1_D9D4(M732_CLOUD *cloud);
void fn_1_DA1C(void *obj);
void fn_1_DA20(M732_CLOUD *cloud);
void fn_1_DB88(s32 *order, s32 num);
void fn_1_DC3C(s32 *out);
void fn_1_DD18(s32 *out);
void fn_1_DDF4(s32 *out);
void fn_1_DED0(s32 *order);
void fn_1_DF8C(s32 *first, s32 *last);
void fn_1_E1F0(s32 *a, s32 *b, s32 *c);
s32 *fn_1_E2E0(s32 *first, s32 *last, M732_PIVOT *pred);
s32 *fn_1_E60C(s32 *first, s32 *last, M732_PIVOT *pred);
void fn_1_E9F4(s32 *first, s32 *last);

M732_CTRL *fn_1_0(M732_GPLAYER *player, s32 playerNo)
{
    return M732_CtrlCreate(player, playerNo);
}

extern M732_PTMF lbl_1_data_0;
extern M732_PTMF lbl_1_data_C;
extern M732_PTMF lbl_1_data_18;
extern M732_PTMF lbl_1_data_24;
extern M732_PTMF lbl_1_data_30;
extern void *lbl_1_data_AC[];

M732_GPLAYER *fn_1_C8(M732_GPLAYER *player, s32 slot, s32 playerNo)
{
    MGACTOR_PARAM param;
    M732_CTRL *ctrl;

    fn_1_1DDC0(&player->listener, 3);
    player->listener.vtbl = lbl_1_data_AC;
    player->alive = 1;
    player->done = 0;
    player->playerNo = playerNo;
    player->slot = slot;
    player->scored = 0;
    player->points = 0;
    player->motNo = -1;
    player->timer = 30;
    player->velY = 33.333332f;
    player->vibrated = 0;
    player->started = 0;
    player->ctrl = NULL;
    fn_1_1D0F0(&player->disp, 0);
    M732_VecInit(&player->mots);
    M732_Bind(&player->disp, lbl_1_data_0, player, 0);
    M732_Bind(&player->disp, lbl_1_data_C, player, 1);
    M732_Bind(&player->disp, lbl_1_data_18, player, 2);
    M732_Bind(&player->disp, lbl_1_data_24, player, 4);
    player->pos.x = 0.0f;
    player->pos.y = 0.0f;
    player->pos.z = 0.0f;
    player->rot.x = 0.0f;
    player->rot.y = 0.0f;
    player->rot.z = 0.0f;
    player->pos.x = 100.0f * (2.0f * (player->slot - 2));
    player->pos.y = -600.0f;
    player->prevPos = player->pos;
    if (player->slot == 1) {
        player->wait = 114;
    }
    else if (player->slot == 2) {
        player->wait = 135;
    }
    else {
        player->wait = 144;
    }
    ctrl = M732_CtrlCreate(player, playerNo);
    if (player->ctrl != ctrl) {
        M732_CTRL *old = player->ctrl;
        if (old) {
            M732_VDEL(old, 1);
        }
        player->ctrl = ctrl;
    }
    param.height = 150.0f;
    param.radius = 60.000004f;
    param.param = playerNo;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = (COL_NARROW_HOOK)fn_1_90C;
    param.correctHook = NULL;
    player->actor = MgPlayerCreate(playerNo, &param, 2, 1, 0x23, NULL);
    player->model = player->actor->actor->mdlId;
    player->charModel = player->actor->charNo;
    Hu3DModelShadowSet(player->model);
    CharEffectLayerSet(4);
    Hu3DModelLayerSet(player->model, 4);
    fn_1_ACC(player);
    Hu3DModelPosSetV(player->model, &player->pos);
    MgActorPosSet(player->actor->actor, &player->pos);
    MgPlayerVibrateCreate(player->actor);
    MgPlayerAttrSet(player->actor, 1);
    M732_SETSTATE(player, lbl_1_data_30);
    return player;
}

/* from m727DLL/lib:fn_1_F1A4 */
M732_VECTOR *fn_1_6F0(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_12FB0(vec->data);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

/* from m727DLL/lib:fn_1_F238 */
M732_VECTOR *fn_1_784(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_12FB0(vec->data);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

M732_GPLAYER *fn_1_810(M732_GPLAYER *player, s16 del)
{
    if (player) {
        player->listener.vtbl = lbl_1_data_AC;
        MgPlayerColDisable(player->actor->actor);
        if (&player->mots && &player->mots && &player->mots && M732_VecData(&player->mots)) {
            M732_VecFree(&player->mots);
        }
        fn_1_1D184(&player->disp, -1);
        if (&player->ctrl) {
            M732_CTRL *ctrl = player->ctrl;
            if (ctrl) {
                M732_VDEL(ctrl, 1);
            }
        }
        fn_1_1DE9C(&player->listener, 0);
        if (del > 0) {
            fn_1_12FB0(player);
        }
    }
    return player;
}

/* The actor's narrow-phase hook: whatever the player touches scores for it. */
BOOL fn_1_90C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    if (b->type != 0) {
        return FALSE;
    }
    else if (b->paramB == 0) {
        return FALSE;
    }
    else {
        void *world = lbl_1_bss_18;
        fn_1_994(fn_1_63EC(world, b->paramB));
        return TRUE;
    }
}

void fn_1_994(M732_GPLAYER *player)
{
    player->scored = 1;
    player->points++;
}

void fn_1_9AC(M732_GPLAYER *player, u32 motNo, u8 loop, float shift)
{
    M732_PlayerMot(player, motNo, loop, shift);
}

void fn_1_A58(M732_GPLAYER *player, u32 dataNum)
{
    M732_PlayerMotAdd(player, dataNum);
}

void fn_1_ACC(M732_GPLAYER *player)
{
    player->mots.size = 0;
    M732_PlayerMotAdd(player, 0xB00000);
    M732_PlayerMotAdd(player, 0xB00001);
    M732_PlayerMotAdd(player, 0xB0001B);
    M732_PlayerMotAdd(player, 0xB0001F);
    M732_PlayerMotAdd(player, 0xAA0031);
    CharMotionDataClose(player->charModel);
}

void fn_1_C34(M732_GPLAYER *player)
{
    fn_1_2544(player->ctrl);
    if (fn_1_12D68(&player->state)) {
        M732_CALLPTMF1(player->state, player);
    }
    player->prevPos = player->pos;
}

void fn_1_CB4(M732_GPLAYER *player) { }

/* Waits its turn, then drops in; the last player bounces off a block it lands on. */
void fn_1_CB8(M732_GPLAYER *player)
{
    MgActorPosGet(player->actor->actor, &player->pos);
    if (player->wait > 0) {
        player->wait--;
    }
    else {
        if (player->slot == 3 && fn_1_1A18(player, &player->pos) == 2) {
            M732_PlayerBounce(player, &player->pos);
        }
        if (player->started != 1) {
            player->started = 1;
            MgPlayerModeSet(player->actor, 1);
        }
    }
}

extern M732_PTMF lbl_1_data_3C;
extern M732_PTMF lbl_1_data_48;

/* Playing: falls out below the floor, is knocked out by a block from the side, or bounces off
   one from above. */
void fn_1_F24(M732_GPLAYER *player)
{
    HuVecF pos;
    float rotY;
    s32 hit;

    MgActorPosGet(player->actor->actor, &pos);
    MgActorRotYGet(player->actor->actor, &rotY);
    if (pos.y <= -1000.0f) {
        player->alive = 0;
        player->done = 1;
        MgPlayerVibrateKill(player->actor);
        MgPlayerDespawn(player->actor);
        M732_SETSTATE(player, lbl_1_data_3C);
    }
    hit = fn_1_1A18(player, &pos);
    if (hit == 1) {
        player->alive = 0;
        player->done = 1;
        Hu3DModelShadowReset(player->model);
        M732_PlayerMot(player, 2, 1, 8.0f);
        Hu3DModelAttrReset(player->model, 1);
        MgPlayerVibrateKill(player->actor);
        MgPlayerDespawn(player->actor);
        M732_SETSTATE(player, lbl_1_data_48);
    }
    else if (hit == 2) {
        M732_PlayerBounce(player, &pos);
    }
    if (pos.x > 1000.0f) {
        pos.x = 1000.0f;
    }
    if (pos.x < -1000.0f) {
        pos.x = -1000.0f;
    }
    pos.z = 0.0f;
    player->pos = pos;
    player->rot.y = rotY;
    MgActorPosSetRaw(player->actor->actor, &pos);
    MgActorRotYSet(player->actor->actor, rotY);
}

extern M732_PTMF lbl_1_data_54;

/* Knocked out: flies back and falls away. */
void fn_1_1358(M732_GPLAYER *player)
{
    HuVecF pos;

    Hu3DModelPosGet(player->model, &pos);
    if (pos.z > -300.0f) {
        pos.z = pos.z - 6.666666666666667;
    }
    if (!player->vibrated) {
        omVibrate(player->playerNo, 20, 20, 0);
        player->vibrated = 1;
    }
    if (pos.y > -1000.0f) {
        pos.y += player->velY;
        if (player->velY > -33.333333333333336) {
            player->velY = player->velY - 2.2222222222222223;
        }
    }
    else {
        Hu3DModelAttrSet(player->model, 1);
        M732_SETSTATE(player, lbl_1_data_54);
    }
    player->pos = pos;
    Hu3DModelPosSetV(player->model, &pos);
    MgActorPosSetRaw(player->actor->actor, &pos);
}

extern M732_PTMF lbl_1_data_60;
extern M732_PTMF lbl_1_data_6C;

/* The end: stops after a short wait once on the ground. */
void fn_1_14C4(M732_GPLAYER *player)
{
    HuVecF pos;
    float rotY;

    MgActorPosGet(player->actor->actor, &pos);
    MgActorRotYGet(player->actor->actor, &rotY);
    if (!MgPlayerModeAttrCheck(player->actor, 0x10)) {
        MgPlayerAttrSet(player->actor, 1);
        if (player->timer > 0) {
            player->timer--;
        }
        else {
            M732_PlayerMot(player, 1, 1, 8.0f);
            M732_SETSTATE(player, lbl_1_data_60);
        }
    }
    if (pos.y <= -1000.0f) {
        player->alive = 0;
        player->done = 1;
        MgPlayerVibrateKill(player->actor);
        MgPlayerDespawn(player->actor);
        Hu3DModelAttrSet(player->model, 1);
        M732_SETSTATE(player, lbl_1_data_6C);
    }
    pos.z = 0.0f;
    player->pos = pos;
    player->rot.y = rotY;
    MgActorPosSetRaw(player->actor->actor, &pos);
    MgActorRotYSet(player->actor->actor, rotY);
}

extern float lbl_1_data_78;
extern M732_PTMF lbl_1_data_7C;

/* Turns to face the camera. */
void fn_1_16C8(M732_GPLAYER *player)
{
    float rotY;
    float target;
    HuVecF dir;
    HuVecF camPos;
    void *stage;

    MgActorRotYGet(player->actor->actor, &rotY);
    stage = lbl_1_bss_10;
    camPos = fn_1_9CAC(stage);
    PSVECSubtract(&camPos, &player->pos, &dir);
    target = fn_1_CCF8(&dir);
    if (fn_1_CD50(&rotY, &target, &lbl_1_data_78)) {
        player->done = 1;
        M732_SETSTATE(player, lbl_1_data_7C);
        M732_PlayerMot(player, 0, 1, 8.0f);
    }
    player->rot.y = rotY;
    MgActorRotYSet(player->actor->actor, rotY);
}

extern M732_PTMF lbl_1_data_88;
extern M732_PTMF lbl_1_data_94;
extern M732_PTMF lbl_1_data_A0;

/* Event 0: start playing. */
void fn_1_1838(M732_GPLAYER *player)
{
    M732_SETSTATE(player, lbl_1_data_88);
}

/* Event 1: the game starts. */
void fn_1_187C(M732_GPLAYER *player)
{
    MgPlayerAttrReset(player->actor, 1);
    M732_SETSTATE(player, lbl_1_data_94);
}

/* Event 2: time up. */
void fn_1_18E8(M732_GPLAYER *player)
{
    if (player->alive) {
        MgPlayerAttrSet(player->actor, 1);
        M732_SETSTATE(player, lbl_1_data_A0);
    }
}

/* Event 4: the result; fewer than 3 survivors win. */
void fn_1_1960(M732_GPLAYER *player, M732_EVMSG *msg)
{
    s32 left = *(s32 *)msg->p2;
    if (left < 3) {
        if (player->alive) {
            M732_PlayerMot(player, 3, 0, 8.0f);
        }
        fn_1_212D4(player->playerNo);
    }
}

extern const HuVecF lbl_1_rodata_88;
extern const HuVecF lbl_1_rodata_94;

/* Checks the player against each falling block: 1 if hit from the side, 2 if landed on top
   (the block is then knocked away), 0 if neither. */
s32 fn_1_1A18(M732_GPLAYER *player, HuVecF *pos)
{
    HuVecF blockPos;
    HuVecF dir;
    HuVecF ofs;
    HuVecF diff;
    u8 active;
    void *blocks = lbl_1_bss_14;
    s32 result = 0;
    s32 i;

    i = 0;
    while (TRUE) {
        if (!fn_1_8AAC(blocks, &blockPos, i)) {
            break;
        }
        fn_1_8C1C(blocks, &active, i);
        if (active) {
            fn_1_8B64(blocks, &dir, i);
            PSVECScale(&dir, &ofs, 10.0f);
            PSVECAdd(&ofs, &blockPos, &blockPos);
            PSVECSubtract(pos, &blockPos, &diff);
            if (PSVECMag(&diff) <= 200.0f) {
                if (blockPos.x + lbl_1_rodata_88.z >= pos->x - lbl_1_rodata_94.x
                    && blockPos.x - lbl_1_rodata_88.z <= pos->x + lbl_1_rodata_94.x
                    && blockPos.y + lbl_1_rodata_88.y >= pos->y
                    && blockPos.y - lbl_1_rodata_88.y <= pos->y + lbl_1_rodata_94.y) {
                    if (player->prevPos.y > blockPos.y + lbl_1_rodata_88.y * 0.25f) {
                        fn_1_8CAC(blocks, i);
                        result = 2;
                    }
                    else {
                        result = 1;
                    }
                }
            }
        }
        i++;
    }
    return result;
}

/* from m727DLL/lib:fn_1_10200 */
M732_VECTOR *fn_1_1C1C(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec->data) {
            fn_1_12FB0(vec->data);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

/* from m711DLL/game:fn_1_2670 */
s16 *fn_1_1CA0(M732_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M732_STDERR, lbl_1_data_BC);
        fn_800F6464();
    }
    return (s16 *)vec->data + i;
}

/* from m727DLL/lib:fn_1_21220 */
void fn_1_1D18(M732_VECTOR *vec, s16 *pos, s32 num, s16 *value)
{
    M732_GVecInsert(vec, pos, num, value, sizeof(s16), 0x7FFFFFFF, lbl_1_data_DA, lbl_1_data_F7);
}

/* from m783DLL/game:fn_1_1C88 */
M732_PADINPUT *fn_1_20C8(M732_PADINPUT *in, s16 del)
{
    if (in) {
        in->base.vtbl = lbl_1_data_114;
        if (in) {
            in->base.vtbl = lbl_1_data_124;
        }
        if (del > 0) {
            fn_1_12FB0(in);
        }
    }
    return in;
}

/* from m727DLL/game:fn_1_FE0 */
void **fn_1_2134(void **ptr, s16 del)
{
    void *obj;
    if (ptr) {
        obj = *ptr;
        if (obj) {
            obj = M732_VDEL(obj, 1);
        }
        if (del > 0) {
            fn_1_12FB0(ptr);
        }
    }
    return ptr;
}

/* from m716DLL/game:fn_1_ABC */
void fn_1_21B0(M732_EVDISPATCH *disp, M732_BOUND *bound, s32 key)
{
    M732_PTMFHANDLER *handler = fn_1_12EB0(sizeof(M732_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_124;
        handler->vtbl = lbl_1_data_114;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1D2C4(disp, (M732_EVHANDLER *)handler, key);
}

/* from m727DLL/lib:fn_1_170F8 */
M732_EVRECV *fn_1_2260(M732_EVRECV *recv, s16 del)
{
    if (recv) {
        recv->vtbl = lbl_1_data_124;
        if (del > 0) {
            fn_1_12FB0(recv);
        }
    }
    return recv;
}

/* from m716DLL/game:fn_1_C30 */
void fn_1_22B8(M732_PTMFHANDLER *handler, M732_EVMSG *msg)
{
    M732_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* from m727DLL/game:fn_1_60 */
void fn_1_2304(void)
{
    lbl_1_bss_0 = fn_1_2398(2);
    lbl_1_bss_4 = fn_1_2384(3.5);
    lbl_1_bss_8 = fn_1_2384(3.5);
}

/* from m727DLL/game:fn_1_E0 */
double fn_1_2384(double sec)
{
    return 60.0 * sec;
}

/* from m727DLL/game:fn_1_F4 */
s32 fn_1_2398(s32 sec)
{
    return sec * 60;
}

/* from m716DLL/game:fn_1_0 */
M732_CTRL *fn_1_23A0(M732_CTRL *ctrl, struct M732_GPLAYER_s *player)
{
    ctrl->vtbl = lbl_1_data_20C;
    ctrl->player = player;
    return ctrl;
}

/* from m727DLL/lib:fn_1_170F8 */
M732_EVRECV *fn_1_23B4(M732_EVRECV *recv, s16 del)
{
    if (recv) {
        recv->vtbl = lbl_1_data_20C;
        if (del > 0) {
            fn_1_12FB0(recv);
        }
    }
    return recv;
}

/* from m716DLL/game:fn_1_6C */
void fn_1_240C(M732_CTRL *ctrl)
{
    ctrl->input.x = 0.0f;
    ctrl->input.y = 0.0f;
    ctrl->input.btn = 0;
    ctrl->input.mag = 0.0f;
    ((void (*)(M732_CTRL *, M732_INPUT *))ctrl->vtbl[3])(ctrl, &ctrl->input);
}

M732_PADCTRLBASE *fn_1_2484(M732_PADCTRLBASE *ctrl, M732_GPLAYER *player)
{
    M732_CtrlInit(ctrl, player);
    return ctrl;
}

M732_PADCTRLBASE *fn_1_24E0(M732_PADCTRLBASE *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.vtbl = lbl_1_data_1F8;
        fn_1_13450(&ctrl->pad, -1);
        if (del > 0) {
            fn_1_12FB0(ctrl);
        }
    }
    return ctrl;
}

/* from m716DLL/game:fn_1_6C */
void fn_1_2544(M732_CTRL *ctrl)
{
    ctrl->input.x = 0.0f;
    ctrl->input.y = 0.0f;
    ctrl->input.btn = 0;
    ctrl->input.mag = 0.0f;
    ((void (*)(M732_CTRL *, M732_INPUT *))ctrl->vtbl[3])(ctrl, &ctrl->input);
}

/* from m716DLL/game:fn_1_E4 */
M732_PADINPUT *fn_1_25BC(M732_PADINPUT *in, struct M732_GPLAYER_s *player)
{
    in->base.vtbl = lbl_1_data_20C;
    in->base.player = player;
    in->base.vtbl = lbl_1_data_1E8;
    return in;
}

/* Reads the pad of the player this input belongs to (its M732_PLAYER is at 0x10). */
void fn_1_25DC(M732_PADINPUT *in, M732_INPUT *input)
{
    s32 padNo = fn_1_25664((M732_PLAYER *)((u8 *)in->base.player + 0x10));
    float x = HuPadStkXf[padNo];
    float y = HuPadSubStkYf[padNo];
    input->x = x;
    input->y = y;
    input->mag = sqrtf(x * x + y * y);
    input->btn = HuPadBtnDown[padNo];
    input->btnHeld = HuPadBtn[padNo];
}

extern void *lbl_1_data_1D4[];

M732_PADCTRL *fn_1_2874(M732_PADCTRL *ctrl, M732_GPLAYER *player)
{
    M732_CtrlInit(&ctrl->base, player);
    ctrl->base.base.vtbl = lbl_1_data_1D4;
    ctrl->padNo = GwPlayerConf[player->playerNo].padNo;
    return ctrl;
}

void fn_1_2910(M732_PADCTRL *ctrl, M732_INPUT *input)
{
    s32 padNo = ctrl->padNo;
    float x = HuPadStkXf[padNo];
    float y = HuPadStkYf[padNo];
    input->x = x;
    input->y = y;
    input->mag = sqrtf(x * x + y * y);
    input->btn = HuPadBtnDown[padNo];
    input->btnHeld = HuPadBtn[padNo];
}

extern void *lbl_1_data_1C0[];
extern M732_PTMF lbl_1_data_138;
extern M732_PTMF lbl_1_data_144;
extern M732_PTMF lbl_1_data_150;

static inline void M732_ComBind(M732_EVDISPATCH *disp, M732_PTMF ptmf, void *obj, s32 key)
{
    M732_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_41D8(disp, &bound, key);
}

M732_COMCTRL *fn_1_2B74(M732_COMCTRL *com, M732_GPLAYER *player, s32 comDif)
{
    M732_CtrlInit(&com->base, player);
    com->base.base.vtbl = lbl_1_data_1C0;
    com->comDif = comDif;
    com->walking = 0;
    com->goalX = 0.0f;
    com->wait = 6;
    fn_1_1D0F0(&com->disp, 0);
    M732_ComBind(&com->disp, lbl_1_data_138, com, 1);
    M732_ComBind(&com->disp, lbl_1_data_144, com, 4);
    com->pos = com->base.base.player->pos;
    com->move.x = 0.0f;
    com->move.y = 0.0f;
    com->move.z = 0.0f;
    M732_SETSTATE(com, lbl_1_data_150);
    return com;
}

M732_COMCTRL *fn_1_2DD4(M732_COMCTRL *com, s16 del)
{
    if (com) {
        com->base.base.vtbl = lbl_1_data_1C0;
        fn_1_1D184(&com->disp, -1);
        if (com) {
            com->base.base.vtbl = lbl_1_data_1F8;
            fn_1_13450(&com->base.pad, -1);
        }
        if (del > 0) {
            fn_1_12FB0(com);
        }
    }
    return com;
}

void fn_1_2E58(M732_COMCTRL *com)
{
    fn_1_13784(&com->base.pad, com->base.base.player->actor);
    if (fn_1_12D68(&com->state)) {
        M732_CALLPTMF1(com->state, com);
    }
}

/* from m727DLL/game:fn_1_A50 */
void fn_1_2ED8(void *obj) { }

/* The computer's play: on the ground it jumps blocks coming at it and walks between them;
   in the air it steers onto or away from the block under it. */
void fn_1_2EDC(M732_COMCTRL *com)
{
    s32 marks[10];
    HuVecF far;
    HuVecF near;
    HuVecF dir;
    HuVecF p;
    HuVecF diff;
    HuVecF target;
    HuVecF move;
    u8 active;
    float nearDist;
    float farDist;
    float dy;
    float dx;
    float range;
    u8 found;
    u8 any;
    u8 jump;
    s32 kind;
    s32 i;
    void *blocks = lbl_1_bss_14;

    com->pos = com->base.base.player->pos;
    com->move.x = 0.0f;
    com->move.y = 0.0f;
    com->move.z = 0.0f;
    if (!MgPlayerModeAttrCheck(com->base.base.player->actor, 0x10)) {
        found = 0;
        nearDist = 1000.0f;
        farDist = 1000.0f;
        for (i = 0; i < 10; i++) {
            marks[i] = -1;
        }
        for (i = 0;; i++) {
            if (!fn_1_8AAC(blocks, &p, i)) {
                break;
            }
            fn_1_8C1C(blocks, &active, i);
            if (!active) {
                continue;
            }
            dy = p.y - com->pos.y;
            dx = fabs(p.x - com->pos.x);
            if (dy > 450.0f || dy < -40.0f) {
                continue;
            }
            {
                M732_FLOOR *speed = lbl_1_bss_28;
                float rate = speed->dir.y;
                range = 100.0f * ((1.0f == rate) ? 2.0f : 1.5f);
            }
            fn_1_8B64(blocks, &dir, i);
            if (dy > range) {
                if (dx > 200.0f) {
                    continue;
                }
                if (dy < farDist && dy > 150.0f) {
                    farDist = dy;
                    far = p;
                }
                marks[i] = 1;
            }
            else {
                if (dx > 300.0f) {
                    continue;
                }
                if (dx < nearDist) {
                    nearDist = dx;
                    near = p;
                }
                marks[i] = 2;
                found = 1;
            }
        }
        if (found) {
            any = 0;
            for (i = 0; i < 10; i++) {
                if (marks[i] == 1) {
                    any = 1;
                    break;
                }
            }
            if (any) {
                if (com->comDif == 0) {
                    fn_1_13534(&com->base.pad);
                }
                else if (com->pos.x > near.x && com->pos.x <= 400.0f) {
                    com->move.x = 1.0f;
                }
                else if (com->pos.x < near.x && com->pos.x >= -400.0f) {
                    com->move.x = -1.0f;
                }
                if (com->pos.x > 400.0f || com->pos.x < -400.0f) {
                    fn_1_13534(&com->base.pad);
                }
            }
            else {
                float side;
                jump = 1;
                switch (com->comDif) {
                    case 0:
                        if (fn_1_2657C() % 10 < 7) {
                            jump = 0;
                        }
                        break;
                    case 1:
                        if (fn_1_2657C() % 10 < 4) {
                            jump = 0;
                        }
                        break;
                    case 2:
                        if (fn_1_2657C() % 10 == 0) {
                            jump = 0;
                        }
                        break;
                }
                side = near.x - com->pos.x;
                if (side > 0.0f && -1.0f == dir.x) {
                    jump = 0;
                }
                if (side < 0.0f && 1.0f == dir.x) {
                    jump = 0;
                }
                if (jump) {
                    fn_1_13534(&com->base.pad);
                }
            }
            goto end;
        }
        any = 0;
        for (i = 0; i < 10; i++) {
            if (marks[i] == 1) {
                any = 1;
                break;
            }
        }
        if (any && com->comDif != 0 && com->comDif != 1) {
            if (dir.x >= 0.0f) {
                com->move.x = -1.0f;
            }
            else {
                com->move.x = 1.0f;
            }
        }
        else if (!any) {
            if (com->walking) {
                float d = fabs(com->goalX - com->pos.x);
                if (d >= 20.0f) {
                    s32 limit;
                    if (com->goalX > com->pos.x) {
                        com->move.x = 1.0f;
                    }
                    else {
                        com->move.x = -1.0f;
                    }
                    limit = 12.0f + fn_1_265A4(30);
                    if (com->base.base.player->points > limit) {
                        M732_GPLAYER *player = com->base.base.player;
                        player->scored = 0;
                        player->points = 0;
                        com->goalX = fn_1_26660(-400.0f, 400.0f);
                    }
                }
                else {
                    com->walking = 0;
                    com->wait = 60.0f + fn_1_265A4(60);
                }
            }
            else if (com->wait > 0) {
                com->wait--;
            }
            else {
                com->walking = 1;
                com->goalX = fn_1_26660(-400.0f, 400.0f);
            }
        }
        if (com->pos.x > 400.0f) {
            com->move.x = -1.0f;
        }
        if (com->pos.x < -400.0f) {
            com->move.x = 1.0f;
        }
    }
    else {
        float unused = 300.0f;
        kind = 0;
        for (i = 0;; i++) {
            if (!fn_1_8AAC(blocks, &p, i)) {
                break;
            }
            fn_1_8C1C(blocks, &active, i);
            if (active) {
                s32 dist;
                PSVECSubtract(&p, &com->pos, &diff);
                dist = 300;
                if (PSVECMag(&diff) <= dist) {
                    dy = p.y - com->pos.y;
                    if (dy <= 300.0f && dy >= -100.0f) {
                        if (dy < -50.0f) {
                            kind = 1;
                        }
                        else {
                            kind = 2;
                        }
                        dist = PSVECMag(&diff);
                        target = p;
                    }
                }
            }
        }
        if (kind == 1) {
            if (target.x > com->pos.x) {
                com->move.x = 1.0f;
            }
            else {
                com->move.x = -1.0f;
            }
        }
        else if (kind == 2) {
            if (target.x > com->pos.x) {
                com->move.x = -1.0f;
            }
            else {
                com->move.x = 1.0f;
            }
        }
        else if (com->walking) {
            float d = fabs(com->goalX - com->pos.x);
            if (d >= 20.0f) {
                if (com->goalX > com->pos.x) {
                    com->move.x = 1.0f;
                }
                else {
                    com->move.x = -1.0f;
                }
            }
            else {
                com->walking = 0;
                com->wait = 60.0f + fn_1_265A4(60);
            }
        }
        else if (com->wait > 0) {
            com->wait--;
        }
        else {
            com->walking = 1;
            com->goalX = fn_1_26660(-350.0f, 350.0f);
        }
        fn_1_13544(&com->base.pad);
    }
end:
    if (com->pos.x > 419.99997f) {
        com->move.x = -1.0f;
    }
    if (com->pos.x < -419.99997f) {
        com->move.x = 1.0f;
    }
    if (0.0f != com->move.x) {
        PSVECNormalize(&com->move, &com->move);
    }
    PSVECScale(&com->move, &move, 9.333333f);
    fn_1_13554(&com->base.pad, &move, 0.1f);
}

/* from m781DLL/game:fn_1_8430 */
BOOL fn_1_3B2C(void *ai)
{
    return FALSE;
}

extern M732_PTMF lbl_1_data_15C;
extern M732_PTMF lbl_1_data_168;

/* Event 1: the game starts. */
void fn_1_3B34(M732_COMCTRL *com)
{
    M732_SETSTATE(com, lbl_1_data_15C);
}

/* Event 4: the result. */
void fn_1_3B78(M732_COMCTRL *com)
{
    M732_SETSTATE(com, lbl_1_data_168);
}

extern void *lbl_1_data_20C[];
extern void *lbl_1_data_1B0[];
extern M732_PTMF lbl_1_data_174;
extern M732_PTMF lbl_1_data_180;
extern M732_PTMF lbl_1_data_18C;

static inline void M732_DropBind(M732_EVDISPATCH *disp, M732_PTMF ptmf, void *obj, s32 key)
{
    M732_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_4288(disp, &bound, key);
}

M732_DROPCTRL *fn_1_3BBC(M732_DROPCTRL *ctrl, struct M732_GPLAYER_s *player, s32 level)
{
    ctrl->base.vtbl = lbl_1_data_20C;
    ctrl->base.player = player;
    ctrl->base.vtbl = lbl_1_data_1B0;
    ctrl->level = level;
    ctrl->wait = 0;
    ctrl->side = -1;
    fn_1_1D0F0(&ctrl->disp, 0);
    M732_DropBind(&ctrl->disp, lbl_1_data_174, ctrl, 1);
    M732_DropBind(&ctrl->disp, lbl_1_data_180, ctrl, 2);
    M732_SETSTATE(ctrl, lbl_1_data_18C);
    return ctrl;
}

/* from m716DLL/game:fn_1_654 */
M732_DROPCTRL *fn_1_3D8C(M732_DROPCTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.vtbl = lbl_1_data_1B0;
        fn_1_1D184(&ctrl->disp, -1);
        if (ctrl) {
            ctrl->base.vtbl = lbl_1_data_20C;
        }
        if (del > 0) {
            fn_1_12FB0(ctrl);
        }
    }
    return ctrl;
}

/* from m716DLL/game:fn_1_6CC */
void fn_1_3E04(M732_DROPCTRL *ctrl, M732_INPUT *input)
{
    if (fn_1_12D68(&ctrl->state)) {
        M732_CALLPTMF2(ctrl->state, ctrl, input);
    }
}

void fn_1_3E54(M732_DROPCTRL *ctrl) { }

extern const s32 lbl_1_rodata_148[4];
extern const s32 lbl_1_rodata_158[4];

/* Dropping: after the wait, picks the other side (or a random one the first time) and
   announces the drop on channel 1. */
void fn_1_3E58(M732_DROPCTRL *ctrl)
{
    s32 prev;
    s32 range;
    void *world = lbl_1_bss_18;

    if (ctrl->wait > 0) {
        ctrl->wait--;
    }
    else if (ctrl->wait == 0) {
        prev = ctrl->side;
        if (ctrl->side == 0) {
            ctrl->side = 1;
        }
        else if (ctrl->side == 1) {
            ctrl->side = 0;
        }
        else if (fn_1_2657C() % 2 == 0) {
            prev = 1;
            ctrl->side = 0;
        }
        else {
            prev = 0;
            ctrl->side = 1;
        }
        fn_1_189E8(1, 0, (s32)&prev, 0.0f);
        range = lbl_1_rodata_148[ctrl->level] - lbl_1_rodata_158[ctrl->level];
        ctrl->wait = lbl_1_rodata_158[ctrl->level] + fn_1_265A4(range);
    }
}

extern M732_PTMF lbl_1_data_198;

/* Event 1: the game starts; the first drop comes after a wait. */
void fn_1_3FC4(M732_DROPCTRL *ctrl)
{
    s32 range = lbl_1_rodata_148[ctrl->level] - lbl_1_rodata_158[ctrl->level];
    ctrl->wait = 30.0f + fn_1_265A4(range);
    M732_SETSTATE(ctrl, lbl_1_data_198);
}

extern M732_PTMF lbl_1_data_1A4;

/* Event 2: time up. */
void fn_1_40AC(M732_DROPCTRL *ctrl)
{
    M732_SETSTATE(ctrl, lbl_1_data_1A4);
}

/* from m727DLL/game:fn_1_A50 */
void fn_1_40F0(void *obj) { }

/* from m701DLL/game:fn_1_2330 */
M732_PADCTRL *fn_1_40F4(M732_PADCTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.base.vtbl = lbl_1_data_1D4;
        if (ctrl) {
            ctrl->base.base.vtbl = lbl_1_data_1F8;
            fn_1_13450(&ctrl->base.pad, -1);
        }
        if (del > 0) {
            fn_1_12FB0(ctrl);
        }
    }
    return ctrl;
}

/* from m783DLL/game:fn_1_1C88 */
M732_PADINPUT *fn_1_416C(M732_PADINPUT *in, s16 del)
{
    if (in) {
        in->base.vtbl = lbl_1_data_1E8;
        if (in) {
            in->base.vtbl = lbl_1_data_20C;
        }
        if (del > 0) {
            fn_1_12FB0(in);
        }
    }
    return in;
}

/* from m716DLL/game:fn_1_ABC */
void fn_1_41D8(M732_EVDISPATCH *disp, M732_BOUND *bound, s32 key)
{
    M732_PTMFHANDLER *handler = fn_1_12EB0(sizeof(M732_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_124;
        handler->vtbl = lbl_1_data_22C;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1D2C4(disp, (M732_EVHANDLER *)handler, key);
}

/* from m716DLL/game:fn_1_ABC */
void fn_1_4288(M732_EVDISPATCH *disp, M732_BOUND *bound, s32 key)
{
    M732_PTMFHANDLER *handler = fn_1_12EB0(sizeof(M732_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_124;
        handler->vtbl = lbl_1_data_21C;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1D2C4(disp, (M732_EVHANDLER *)handler, key);
}

/* from m783DLL/game:fn_1_1C88 */
M732_PADINPUT *fn_1_4338(M732_PADINPUT *in, s16 del)
{
    if (in) {
        in->base.vtbl = lbl_1_data_21C;
        if (in) {
            in->base.vtbl = lbl_1_data_124;
        }
        if (del > 0) {
            fn_1_12FB0(in);
        }
    }
    return in;
}

/* from m783DLL/game:fn_1_1C88 */
M732_PADINPUT *fn_1_43A4(M732_PADINPUT *in, s16 del)
{
    if (in) {
        in->base.vtbl = lbl_1_data_22C;
        if (in) {
            in->base.vtbl = lbl_1_data_124;
        }
        if (del > 0) {
            fn_1_12FB0(in);
        }
    }
    return in;
}

/* from m716DLL/game:fn_1_C30 */
void fn_1_4410(M732_PTMFHANDLER *handler, M732_EVMSG *msg)
{
    M732_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* from m716DLL/game:fn_1_C30 */
void fn_1_445C(M732_PTMFHANDLER *handler, M732_EVMSG *msg)
{
    M732_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* from m716DLL/game:fn_1_70AC */
ANIMDATA *fn_1_44A8(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(anim);
    return anim;
}

extern void *lbl_1_data_240[];

M732_FACTORY *fn_1_44F4(M732_FACTORY *factory)
{
    s32 i;
    s32 num;

    lbl_1_bss_30 = factory;
    fn_1_1888C(&factory->base);
    factory->base.vtbl = lbl_1_data_240;
    M732_VecInit(&factory->models);
    num = factory->models.size;
    for (i = 0; i < num; i++) {
        fn_1_21F3C(((M732_MODEL **)factory->models.data)[i], 1);
    }
    fn_1_18994(&factory->base, 0);
    fn_1_18994(&factory->base, 2);
    return factory;
}

/* from m727DLL/lib:fn_1_F1A4 */
M732_VECTOR *fn_1_45BC(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_12FB0(vec->data);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

/* from m727DLL/lib:fn_1_F238 */
M732_VECTOR *fn_1_4650(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_12FB0(vec->data);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

M732_FACTORY *fn_1_46DC(M732_FACTORY *factory, s16 del)
{
    if (factory) {
        factory->base.vtbl = lbl_1_data_240;
        fn_1_50D4(&factory->models);
        if (&factory->models && &factory->models && &factory->models && M732_VecData(&factory->models)) {
            M732_VecFree(&factory->models);
        }
        fn_1_188A8(&factory->base, 0);
        if (factory) {
            lbl_1_bss_30 = NULL;
        }
        if (del > 0) {
            fn_1_12FB0(factory);
        }
    }
    return factory;
}

void fn_1_47BC(s16 layer)
{
    Hu3DZClear();
}

extern const HuVecF lbl_1_rodata_170;
extern const HuVecF lbl_1_rodata_17C;
extern const GXColor lbl_1_rodata_188;

/* Loads the stage and sets up the shadow. */
void fn_1_47DC(M732_FACTORY *factory)
{
    HuVecF pos;
    HuVecF target;
    HuVecF dir;
    HuVecF camPos;
    HuVecF up;
    GXColor color;
    M732_MODEL *model = fn_1_12EB0(sizeof(M732_MODEL));

    if (model) {
        model = fn_1_21A90(model, 0x6E0000);
    }
    fn_1_223F4(model, 0);
    fn_1_222D0(model, 4);
    fn_1_22308(model, 1);
    fn_1_4CC0(&factory->models, (u32 *)factory->models.data + factory->models.size, 1, (u32 *)&model);
    Hu3DBGColorSet(0, 0, 0);
    pos = lbl_1_rodata_170;
    target = lbl_1_rodata_17C;
    color = lbl_1_rodata_188;
    PSVECSubtract(&pos, &target, &dir);
    PSVECNormalize(&dir, &dir);
    Hu3DShadowMultiCreate(40.0f, 100.0f, 8000.0f, 1);
    PSVECScale(&dir, &camPos, -2000.0f);
    PSVECAdd(&camPos, &pos, &camPos);
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Hu3DShadowMultiPosSet(&camPos, &up, &pos, 1);
    Hu3DShadowMultiColSet(0, 0, 0x40, 1);
    Hu3DShadowMultiTPLvlSet(0.4f, 1);
    Hu3DShadowMultiSizeSet(0x80, 1);
    Hu3DLayerHookSet(5, fn_1_47BC);
}

/* The player's slot in its group: 0 for group 0, else 1 to 3 counting group-1 players. */
s32 fn_1_4A00(s32 playerNo)
{
    s32 slot = 0;
    s32 i;
    if (GwPlayerConf[playerNo].grpNo == 0) {
        slot = 0;
    }
    else {
        for (i = 0; i <= playerNo; i++) {
            if (GwPlayerConf[i].grpNo != 0) {
                slot++;
            }
        }
    }
    return slot;
}

/* Makes the players: the first in the order drops the blocks, the others dodge them. */
void fn_1_4A7C(M732_FACTORY *factory)
{
    s32 order[4];
    s32 i;

    fn_1_DD18(order);
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            void *dropper = fn_1_12EB0(0x90);
            if (dropper) {
                dropper = fn_1_B99C(dropper, i, order[i]);
            }
        }
        else {
            M732_GPLAYER *player = fn_1_12EB0(sizeof(M732_GPLAYER));
            if (player) {
                player = fn_1_C8(player, i, order[i]);
            }
        }
    }
}

void fn_1_4B38(M732_FACTORY *factory)
{
    void *obj = fn_1_12EB0(0x40);
    if (obj) {
        obj = fn_1_D358(obj, 0x6E0005);
    }
    obj = fn_1_12EB0(0x40);
    if (obj) {
        obj = fn_1_D738(obj, 0x6E0005);
    }
}

/* from m727DLL/game:fn_1_A50 */
void fn_1_4BB4(void *obj) { }

/* from m727DLL/game:fn_1_A50 */
void fn_1_4BB8(void *obj) { }

/* from m716DLL/game:fn_1_1414 */
void fn_1_4BBC(M732_FACTORY *factory, M732_EVMSG *msg)
{
    switch (msg->ch) {
        case 0:
            fn_1_4C34(factory, msg);
            break;
        case 2:
            fn_1_4C38(factory, msg);
            break;
    }
}

/* from m727DLL/game:fn_1_A50 */
void fn_1_4C34(void *obj, M732_EVMSG *msg) { }

/* from m727DLL/game:fn_1_A50 */
void fn_1_4C38(void *obj, M732_EVMSG *msg) { }

/* from m727DLL/lib:fn_1_10200 */
M732_VECTOR *fn_1_4C3C(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec->data) {
            fn_1_12FB0(vec->data);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

/* from m727DLL/lib:fn_1_10434 */
void fn_1_4CC0(M732_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M732_GVecInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF, lbl_1_data_250, lbl_1_data_26D);
}

/* from m727DLL/game:fn_1_14FC */
M732_TREE *fn_1_5078(M732_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_30 = NULL;
        if (del > 0) {
            fn_1_12FB0(tree);
        }
    }
    return tree;
}

/* from m716DLL/game:fn_1_192C */
void fn_1_50D4(M732_VECTOR *vec)
{
    M732_MODEL **it = (M732_MODEL **)vec->data;
    M732_MODEL **end = (M732_MODEL **)vec->data + vec->size;
    M732_MODEL *model;

    while (it != end) {
        model = *it++;
        if (model) {
            if (model) {
                fn_1_21EF4(model, -1);
            }
            fn_1_12FB0(model);
        }
    }
    vec->size = 0;
}

extern void *lbl_1_data_288[];

M732_GAME *fn_1_5170(M732_GAME *game)
{
    M732_TIMER *timer;
    M732_WORLD *world;

    fn_1_20E3C(&game->core);
    fn_1_271EC(&game->thread, 0x10000);
    game->core.vtbl = lbl_1_data_288;
    game->thread.vtbl = lbl_1_data_288 + 6;
    timer = fn_1_12EB0(sizeof(M732_TIMER));
    if (timer) {
        timer = fn_1_27894(timer, 0);
    }
    game->timer = timer;
    world = fn_1_12EB0(sizeof(M732_WORLD));
    if (world) {
        fn_1_18160(&world->events);
        fn_1_1DF08(&world->man);
        fn_1_44F4(&world->factory);
    }
    game->world = world;
    fn_1_279F8(game->timer, 524.0f, 62.0f);
    fn_1_2654C(OSGetTick());
    fn_1_EF14(1, 0x30, 0x50, 1.2f);
    return game;
}

/* from m782DLL/game:fn_1_1C9C */
M732_GAME *fn_1_5288(M732_GAME *game, s16 del)
{
    M732_WORLD *world;

    if (game) {
        game->core.vtbl = lbl_1_data_288;
        game->thread.vtbl = lbl_1_data_288 + 6;
        if (&game->world) {
            world = game->world;
            if (world) {
                fn_1_46DC(&world->factory, -1);
                fn_1_1E018(&world->man, -1);
                fn_1_18234(&world->events, -1);
                fn_1_12FB0(world);
            }
        }
        if (&game->timer) {
            fn_1_2792C(game->timer, 1);
        }
        fn_1_27268(&game->thread, 0);
        fn_1_20EC0(&game->core, 0);
        if (del > 0) {
            fn_1_12FB0(game);
        }
    }
    return game;
}

/* Sets up the game: stage, players, blocks and the rest. */
void fn_1_536C(M732_GAME *game)
{
    M732_FACTORY *factory = lbl_1_bss_30;
    void *obj;

    fn_1_47DC(factory);
    fn_1_4B38(factory);
    fn_1_4BB4(factory);
    fn_1_4BB8(factory);
    obj = fn_1_12EB0(sizeof(M732_FLOOR));
    if (obj) {
        obj = fn_1_A7EC(obj);
    }
    fn_1_4A7C(factory);
    obj = fn_1_12EB0(sizeof(M732_STAGE));
    if (obj) {
        obj = fn_1_9528(obj);
    }
    obj = fn_1_12EB0(sizeof(M732_ROSTER));
    if (obj) {
        obj = fn_1_5A3C(obj);
    }
    obj = fn_1_12EB0(sizeof(M732_MIC));
    if (obj) {
        obj = fn_1_9F14(obj);
    }
    obj = fn_1_12EB0(sizeof(M732_BLOCKS));
    if (obj) {
        obj = fn_1_7994(obj);
    }
}

/* from m711DLL/game:fn_1_244 */
void fn_1_5474(M732_GAME *game)
{
    fn_1_27314(&game->thread, 0);
    fn_1_18338();
    fn_1_1E4CC();
    MgActorExec();
}

/* The game's script: intro, play until time is up or everyone is out, then the result. */
void fn_1_54B0(M732_GAME *game)
{
    s32 bgm;
    s32 out;
    s32 i;

    fn_1_21758();
    fn_1_18CAC(0, 0, 0.0f);
    for (i = 0; i < 240; i++) {
        fn_1_27398(&game->thread, 0);
    }
    bgm = HuAudBGMPlay(0x37);
    fn_1_213BC();
    while (!fn_1_2147C()) {
        fn_1_27398(&game->thread, 0);
    }
    fn_1_18CAC(0, 1, 0.0f);
    fn_1_27980(game->timer, 1800, 0, 0);
    fn_1_27B28(game->timer, 1);
    while (!fn_1_56C4(game)) {
        fn_1_27398(&game->thread, 0);
    }
    HuAudSStreamFadeOut(bgm, 1000);
    fn_1_18CAC(0, 2, 0.0f);
    fn_1_27BDC(game->timer);
    fn_1_2141C();
    while (!fn_1_57D4(game)) {
        fn_1_27398(&game->thread, 0);
    }
    out = fn_1_5854(game);
    fn_1_189E8(0, 3, (s32)&out, 0.0f);
    for (i = 0; i < 120.0; i++) {
        fn_1_27398(&game->thread, 0);
    }
    HuAudJinglePlay(0x68);
    fn_1_189E8(0, 4, (s32)&out, 0.0f);
    fn_1_214F8();
    for (i = 0; i < 240; i++) {
        fn_1_27398(&game->thread, 0);
    }
    fn_1_217B0();
    while (TRUE) {
        fn_1_27398(&game->thread, -1);
    }
}

/* Play ends when the timer runs out or all three players are out. */
u8 fn_1_56C4(M732_GAME *game)
{
    M732_ROSTER *roster;
    s32 out;
    s32 i;

    if (!lbl_1_bss_48) {
        lbl_1_bss_44 = 0.0f;
        lbl_1_bss_48 = 1;
    }
    lbl_1_bss_44 = lbl_1_bss_44 + 0.016666666666666666;
    if (fn_1_27C74(game->timer)) {
        return TRUE;
    }
    out = 0;
    roster = lbl_1_bss_18;
    for (i = 0; i < 3; i++) {
        if (!roster->alive[i]) {
            out++;
        }
    }
    if (out == 3) {
        return TRUE;
    }
    return FALSE;
}

/* Everyone has finished moving once the dropper and all three players are done. */
u8 fn_1_57D4(M732_GAME *game)
{
    M732_ROSTER *roster = lbl_1_bss_18;
    u8 done = 1;
    s32 i;
    if (roster->dropperDone == 0) {
        done = 0;
    }
    for (i = 0; i < 3; i++) {
        if (!roster->done[i]) {
            done = 0;
        }
    }
    return done;
}

/* The number of players out. */
s32 fn_1_5854(M732_GAME *game)
{
    s32 out = 0;
    M732_ROSTER *roster = lbl_1_bss_18;
    s32 i;
    for (i = 0; i < 3; i++) {
        if (!roster->alive[i]) {
            out++;
        }
    }
    return out;
}

/* from m727DLL/game:fn_1_A50 */
void fn_1_58C4(void *obj) { }

/* from m716DLL/game:fn_1_2154 */
M732_WORLD **fn_1_58C8(M732_WORLD **owner, s16 del)
{
    M732_WORLD *world;

    if (owner) {
        world = *owner;
        if (world) {
            fn_1_46DC(&world->factory, -1);
            fn_1_1E018(&world->man, -1);
            fn_1_18234(&world->events, -1);
            fn_1_12FB0(world);
        }
        if (del > 0) {
            fn_1_12FB0(owner);
        }
    }
    return owner;
}

/* from m716DLL/game:fn_1_21E0 */
M732_TIMER **fn_1_5954(M732_TIMER **owner, s16 del)
{
    if (owner) {
        fn_1_2792C(*owner, 1);
        if (del > 0) {
            fn_1_12FB0(owner);
        }
    }
    return owner;
}

/* from m727DLL/game:fn_1_60 */
void fn_1_59AC(void)
{
    lbl_1_bss_38 = fn_1_2398(2);
    lbl_1_bss_3C = fn_1_2384(3.5);
    lbl_1_bss_40 = fn_1_2384(3.5);
}

/* from m727DLL/game:fn_1_12CC */
asm void fn_1_5A2C(void)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_54B0
}

/* from m727DLL/game:fn_1_12CC */
asm void fn_1_5A34(void)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_5288
}

/* from m782DLL/game:fn_1_2344 */
M732_ROSTER *fn_1_5A3C(M732_ROSTER *obj)
{
    u8 *base;
    fn_1_1DDC0(&obj->listener, 8);
    base = (u8 *)obj->slot;
    if (base) {
        base -= 0x10;
    }
    lbl_1_bss_18 = (M732_ROSTER *)base;
    obj->listener.vtbl = lbl_1_data_2B8;
    M732_VecInit(&obj->players);
    M732_VecInit(&obj->droppers);
    fn_1_5E7C(obj);
    fn_1_610C(obj);
    return obj;
}

/* from m727DLL/lib:fn_1_F1A4 */
M732_VECTOR *fn_1_5AF4(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_12FB0(vec->data);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

/* from m727DLL/lib:fn_1_F238 */
M732_VECTOR *fn_1_5B88(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_12FB0(vec->data);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

/* from m727DLL/lib:fn_1_F1A4 */
M732_VECTOR *fn_1_5C14(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_12FB0(vec->data);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

/* from m727DLL/lib:fn_1_F238 */
M732_VECTOR *fn_1_5CA8(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_12FB0(vec->data);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

/* from m782DLL/game:fn_1_263C */
M732_ROSTER *fn_1_5D34(M732_ROSTER *obj, s16 del)
{
    if (obj) {
        obj->listener.vtbl = lbl_1_data_2B8;
        if (&obj->droppers && &obj->droppers && &obj->droppers && M732_VecData(&obj->droppers)) {
            M732_VecFree(&obj->droppers);
        }
        if (&obj->players && &obj->players && &obj->players && M732_VecData(&obj->players)) {
            M732_VecFree(&obj->players);
        }
        if (&obj->players) {
            lbl_1_bss_18 = NULL;
        }
        fn_1_1DE9C(&obj->listener, 0);
        if (del > 0) {
            fn_1_12FB0(obj);
        }
    }
    return obj;
}

/* from m756DLL/game:fn_1_7BEC */
void fn_1_5E44(M732_ROSTER *floater)
{
    fn_1_6224(floater);
    fn_1_6338(floater);
}

static inline void M732_RosterPlayers(M732_ROSTER *roster, u8 add)
{
    M732_VECTOR list;
    s32 i;
    M732_VecInit(&list);
    fn_1_1EA0C(3, &list);
    for (i = 0; i < 3; i++) {
        M732_GPLAYER *player = ((M732_GPLAYER **)list.data)[i];
        roster->slot[i] = player->slot;
        roster->pos[i] = player->pos;
        roster->alive[i] = player->alive;
        roster->done[i] = player->done;
        if (add) {
            fn_1_4CC0(&roster->players, (u32 *)roster->players.data + roster->players.size, 1, (u32 *)&player);
        }
    }
    if (list.data) {
        fn_1_12FB0(list.data);
    }
}

static inline void M732_RosterDropper(M732_ROSTER *roster, u8 add)
{
    M732_VECTOR list;
    M732_DROPPER *dropper;
    M732_VecInit(&list);
    fn_1_1EA0C(2, &list);
    dropper = ((M732_DROPPER **)list.data)[0];
    roster->dropperCom = dropper->com != 0;
    roster->dropperNo = dropper->playerNo;
    roster->dropperChar = dropper->charNo;
    roster->dropperDone = dropper->done;
    if (add) {
        fn_1_4CC0(&roster->droppers, (u32 *)roster->droppers.data + roster->droppers.size, 1, (u32 *)&dropper);
    }
    if (list.data) {
        fn_1_12FB0(list.data);
    }
}

void fn_1_5E7C(M732_ROSTER *roster)
{
    M732_RosterPlayers(roster, 1);
}

/* from m727DLL/lib:fn_1_F1A4 */
M732_VECTOR *fn_1_5FEC(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_12FB0(vec->data);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

/* from m727DLL/lib:fn_1_F238 */
M732_VECTOR *fn_1_6080(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_12FB0(vec->data);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

void fn_1_610C(M732_ROSTER *roster)
{
    M732_RosterDropper(roster, 1);
}

void fn_1_6224(M732_ROSTER *roster)
{
    M732_RosterPlayers(roster, 0);
}

void fn_1_6338(M732_ROSTER *roster)
{
    M732_RosterDropper(roster, 0);
}

M732_GPLAYER *fn_1_63EC(M732_ROSTER *roster, s32 playerNo)
{
    s32 i = playerNo - 1;
    if (i >= 3) {
        return NULL;
    }
    return *fn_1_6450(&roster->players, i);
}

/* from m711DLL/game:fn_1_2670 */
M732_GPLAYER **fn_1_6450(M732_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M732_STDERR, lbl_1_data_2C8);
        fn_800F6464();
    }
    return (M732_GPLAYER **)vec->data + i;
}

/* from m727DLL/game:fn_1_14FC */
M732_TREE *fn_1_64C8(M732_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_18 = NULL;
        if (del > 0) {
            fn_1_12FB0(tree);
        }
    }
    return tree;
}

/* from m716DLL/game:fn_1_70AC */
ANIMDATA *fn_1_6524(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(anim);
    return anim;
}

extern void *lbl_1_data_394[];
extern void *lbl_1_data_3B8[];

/* A sparkle where a block breaks (event id 7): a spinning, shrinking sprite drawn by its
   model hook. */
static inline void M732_EffectInit(M732_EFFECT *effect)
{
    ANIMDATA *anim;

    fn_1_1DDC0(&effect->listener, 7);
    fn_1_20354(&effect->hook);
    effect->listener.vtbl = lbl_1_data_3B8;
    effect->hook.vtbl = lbl_1_data_3B8 + 4;
    effect->listener.vtbl = lbl_1_data_394;
    effect->hook.vtbl = lbl_1_data_394 + 4;
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x6E0007, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(anim);
    effect->anim = anim;
    effect->pos.x = 0.0f;
    effect->pos.y = 0.0f;
    effect->pos.z = 0.0f;
    effect->rot.x = 0.0f;
    effect->rot.y = 0.0f;
    effect->rot.z = 0.0f;
    effect->scale = 0.0f;
    effect->alpha = 0.0f;
    effect->active = 0;
    fn_1_222D0(&effect->hook.model, 6);
}

static inline void M732_EffectStart(M732_EFFECT *effect, HuVecF *pos)
{
    float x;
    float y;
    float z;
    float rotZ;

    effect->scale = fn_1_26660(0.8f, 1.0f);
    z = pos->z + fn_1_26660(-10.0f, 10.0f);
    y = pos->y + (1.0f / effect->scale) * fn_1_26660(-10.0f, 10.0f);
    x = pos->x;
    effect->pos.x = x;
    effect->pos.y = y;
    effect->pos.z = z;
    rotZ = fn_1_26628(360.0f);
    effect->rot.x = 0.0f;
    effect->rot.y = 0.0f;
    effect->rot.z = rotZ;
    effect->alpha = 1.0f;
    effect->active = 1;
}

static inline void M732_EffectFade(M732_EFFECT *effect, float rate)
{
    if (effect->active) {
        effect->alpha *= rate;
    }
}

M732_EFFECT *fn_1_6570(M732_EFFECT *effect)
{
    M732_EffectInit(effect);
    return effect;
}

/* from m784DLL/game:fn_1_20D8 */
M732_EFFECT *fn_1_66B8(M732_EFFECT *dbg, s16 del)
{
    if (dbg) {
        dbg->listener.vtbl = lbl_1_data_394;
        dbg->hook.vtbl = lbl_1_data_394 + 4;
        if (dbg) {
            dbg->listener.vtbl = lbl_1_data_3B8;
            dbg->hook.vtbl = lbl_1_data_3B8 + 4;
            fn_1_203A8(&dbg->hook, 0);
        }
        fn_1_1DE9C(&dbg->listener, 0);
        if (del > 0) {
            fn_1_12FB0(dbg);
        }
    }
    return dbg;
}

void fn_1_675C(M732_EFFECT *effect)
{
    if (effect->active) {
        effect->rot.z = effect->rot.z + 1.0;
        if (effect->rot.z > 360.0f) {
            effect->rot.z -= 360.0f;
        }
        effect->scale = effect->scale - 0.013333333532015483;
        if (effect->scale < 0.0f) {
            effect->scale = 0.0f;
        }
        effect->alpha = effect->alpha - 0.016666666666666666;
        if (effect->alpha <= 0.0f) {
            effect->alpha = 0.0f;
            effect->active = 0;
        }
    }
}

extern const GXColor lbl_1_rodata_208;

/* Draws the sparkle as a camera-facing textured quad. */
void fn_1_684C(M732_EFFECT *effect, Mtx *view)
{
    Mtx rot;
    Mtx mtx;
    Mtx scale;
    Mtx trans;
    Mtx inv;
    HuVecF pos;
    GXColor color;
    GXColor color2;

    if (effect->active) {
        PSMTXTranspose(*view, inv);
        GXLoadPosMtxImm(*view, GX_PNMTX0);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        HuSprTexLoad(effect->anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
        GXSetNumTevStages(1);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GXSetCullMode(GX_CULL_BACK);
        GXSetColorUpdate(GX_TRUE);
        GXSetAlphaUpdate(GX_TRUE);
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
        GXSetZCompLoc(GX_TRUE);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
        pos.x = effect->pos.x;
        pos.y = effect->pos.y;
        pos.z = effect->pos.z;
        PSMTXScale(scale, effect->scale, effect->scale, 1.0f);
        PSMTXTrans(trans, pos.x, pos.y, pos.z);
        PSMTXRotRad(rot, 'z', 0.017453292f * effect->rot.z);
        PSMTXConcat(*view, trans, mtx);
        PSMTXConcat(mtx, inv, mtx);
        PSMTXConcat(mtx, scale, mtx);
        PSMTXConcat(mtx, rot, mtx);
        color = lbl_1_rodata_208;
        color.a = 255.0f * effect->alpha;
        color2 = color;
        GXSetTevColor(GX_TEVREG0, color2);
        GXLoadPosMtxImm(mtx, GX_PNMTX0);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(-50.0f, 50.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(50.0f, 50.0f, 0.0f);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(50.0f, -50.0f, 0.0f);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(-50.0f, -50.0f, 0.0f);
        GXTexCoord2f32(0.0f, 1.0f);
    }
}

/* Starts the sparkle near pos. */
void fn_1_6D4C(M732_EFFECT *effect, HuVecF *pos)
{
    M732_EffectStart(effect, pos);
}

void fn_1_6EB0(M732_EFFECT *effect, float rate)
{
    M732_EffectFade(effect, rate);
}

static inline M732_EFFECT *M732_EffectNew(void)
{
    M732_EFFECT *effect = fn_1_12EB0(sizeof(M732_EFFECT));
    if (effect) {
        M732_EffectInit(effect);
    }
    return effect;
}

static inline void M732_EffectSet(M732_EFFECT **slot, M732_EFFECT *effect)
{
    if (*slot != effect) {
        M732_EFFECT *old = *slot;
        if (old) {
            ((void *(*)(void *, s16))old->listener.vtbl[2])(old, 1);
        }
        *slot = effect;
    }
}

static inline void M732_BlockSpark(M732_BLOCK *block)
{
    s32 i;
    for (i = 0; i < 10; i++) {
        M732_EFFECT *effect = block->effects[i];
        if (!effect->active) {
            HuVecF pos = block->pos;
            M732_EffectStart(block->effects[i], &pos);
            break;
        }
    }
}

extern u32 lbl_1_data_320;
extern M732_PTMF lbl_1_data_324;

static inline void M732_BlockInit(M732_BLOCK *block, u32 dataNum)
{
    s32 i;

    fn_1_235A0(&block->mm, dataNum);
    block->speed = 8.333333f;
    block->active = 0;
    block->side = -1;
    block->solid = 0;
    block->sparkWait = 0;
    block->fade = 1.0f;
    __construct_array(block->effects, fn_1_90F0, fn_1_9074, sizeof(M732_EFFECT *), 10);
    block->pos.x = 0.0f;
    block->pos.y = 0.0f;
    block->pos.z = 0.0f;
    block->rot.x = 0.0f;
    block->rot.y = 0.0f;
    block->rot.z = 0.0f;
    for (i = 0; i < 10; i++) {
        M732_EffectSet(&block->effects[i], M732_EffectNew());
    }
    fn_1_222D0(&block->mm.model, 6);
    fn_1_2205C(&block->mm.model, &block->pos);
    fn_1_21F3C(&block->mm.model, 1);
    if (!lbl_1_bss_50) {
        lbl_1_data_320 = dataNum;
        lbl_1_bss_50 = 1;
    }
    M732_SETSTATE(block, lbl_1_data_324);
    fn_1_23858(&block->mm, &lbl_1_data_320, 1);
    fn_1_23A10(&block->mm, dataNum, 0.0f, 8.0f, 0x40000001);
}

M732_BLOCK *fn_1_6ECC(M732_BLOCK *block, u32 dataNum)
{
    M732_BlockInit(block, dataNum);
    return block;
}

static inline void M732_BlockFree(M732_BLOCK *block)
{
    __destroy_arr(block->effects, fn_1_9074, sizeof(M732_EFFECT *), 10);
    fn_1_23730(&block->mm, 0);
    fn_1_12FB0(block);
}

M732_BLOCK *fn_1_723C(M732_BLOCK *block, s16 del)
{
    if (block) {
        __destroy_arr(block->effects, fn_1_9074, sizeof(M732_EFFECT *), 10);
        fn_1_23730(&block->mm, 0);
        if (del > 0) {
            fn_1_12FB0(block);
        }
    }
    return block;
}

static inline void M732_BlockUpdate(M732_BLOCK *block)
{
    s32 i;
    if (fn_1_12D68(&block->state)) {
        M732_CALLPTMF1(block->state, block);
    }
    if (1.0f != block->fade) {
        for (i = 0; i < 10; i++) {
            M732_EFFECT *effect = block->effects[i];
            if (effect->active) {
                M732_EffectFade(block->effects[i], block->fade);
                break;
            }
        }
    }
}

void fn_1_72AC(M732_BLOCK *block)
{
    M732_BlockUpdate(block);
}

void fn_1_7384(M732_BLOCK *block) { }

extern M732_PTMF lbl_1_data_330;
extern M732_PTMF lbl_1_data_33C;
extern M732_PTMF lbl_1_data_348;
extern M732_PTMF lbl_1_data_354;

/* Sliding: sparkles every 12 frames, stops once off the far side. */
void fn_1_7388(M732_BLOCK *block)
{
    HuVecF step;

    if (block->side != -1) {
        if (block->sparkWait > 0) {
            block->sparkWait--;
        }
        else {
            M732_BlockSpark(block);
            block->sparkWait = 12;
        }
        PSVECScale(&block->dir, &step, block->speed);
        PSVECAdd(&block->pos, &step, &block->pos);
        fn_1_2205C(&block->mm.model, &block->pos);
        if (!(fabs(block->pos.x) <= 1300.0)) {
            block->active = 0;
            block->dir.x = 0.0f;
            block->dir.y = 0.0f;
            block->dir.z = 0.0f;
            fn_1_21F3C(&block->mm.model, 1);
            M732_SETSTATE(block, lbl_1_data_330);
        }
    }
}

/* Falling after being landed on: stops below the stage. */
void fn_1_7684(M732_BLOCK *block)
{
    HuVecF step;

    PSVECScale(&block->dir, &step, block->speed);
    PSVECAdd(&block->pos, &step, &block->pos);
    fn_1_2205C(&block->mm.model, &block->pos);
    if (!(block->pos.y >= -1000.0f)) {
        block->active = 0;
        block->dir.x = 0.0f;
        block->dir.y = 0.0f;
        block->dir.z = 0.0f;
        fn_1_21F3C(&block->mm.model, 1);
        M732_SETSTATE(block, lbl_1_data_33C);
    }
}

static inline void M732_BlockLaunch(M732_BLOCK *block, HuVecF *pos, s32 side)
{
    block->pos = *pos;
    block->active = 1;
    block->side = side;
    block->solid = 1;
    block->speed = 8.333333f;
    block->sparkWait = 12;
    if (pos->x > 0.0f) {
        block->dir.x = -1.0f;
        block->dir.y = 0.0f;
        block->dir.z = 0.0f;
        block->rot.y = -90.0f;
    }
    else {
        block->dir.x = 1.0f;
        block->dir.y = 0.0f;
        block->dir.z = 0.0f;
        block->rot.y = 90.0f;
    }
    PSVECNormalize(&block->dir, &block->dir);
    fn_1_220EC(&block->mm.model, &block->rot);
    fn_1_2205C(&block->mm.model, &block->pos);
    M732_SETSTATE(block, lbl_1_data_348);
    fn_1_21F74(&block->mm.model, 1);
}

/* Launches the block from pos toward the middle. */
void fn_1_7784(M732_BLOCK *block, HuVecF *pos, s32 side)
{
    M732_BlockLaunch(block, pos, side);
}

static inline void M732_BlockKnock(M732_BLOCK *block)
{
    block->solid = 0;
    block->speed = 16.666666f;
    block->dir.x = 0.0f;
    block->dir.y = -1.0f;
    block->dir.z = 0.0f;
    M732_SETSTATE(block, lbl_1_data_354);
}

/* Landed on: falls away. */
void fn_1_7908(M732_BLOCK *block)
{
    M732_BlockKnock(block);
}

extern void *lbl_1_data_384[];
extern M732_PTMF lbl_1_data_360;
extern M732_PTMF lbl_1_data_36C;
extern M732_PTMF lbl_1_data_378;

static inline void M732_BlocksBind(M732_EVDISPATCH *disp, M732_PTMF ptmf, void *obj, s32 key)
{
    M732_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_933C(disp, &bound, key);
}

M732_BLOCKS *fn_1_7994(M732_BLOCKS *blocks)
{
    s32 i;

    lbl_1_bss_14 = blocks;
    fn_1_1DDC0(&blocks->listener, 4);
    blocks->listener.vtbl = lbl_1_data_384;
    blocks->wait = 6.0f + fn_1_265A4(24);
    blocks->stopped = 0;
    blocks->rate = 1.0f;
    blocks->fade = 1.0f;
    __construct_array(blocks->blocks, fn_1_91A8, fn_1_911C, sizeof(M732_BLOCK *), 20);
    M732_VecInit(&blocks->list);
    fn_1_1D0F0(&blocks->disp, 0);
    M732_BlocksBind(&blocks->disp, lbl_1_data_360, blocks, 0);
    M732_BlocksBind(&blocks->disp, lbl_1_data_36C, blocks, 1);
    M732_BlocksBind(&blocks->disp, lbl_1_data_378, blocks, 2);
    for (i = 0; i < 20; i++) {
        M732_BLOCK *block = fn_1_12EB0(sizeof(M732_BLOCK));
        if (block) {
            M732_BlockInit(block, 0x6E0003);
        }
        if (blocks->blocks[i] != block) {
            M732_BLOCK *old = blocks->blocks[i];
            if (old) {
                M732_BlockFree(old);
            }
            blocks->blocks[i] = block;
        }
    }
    for (i = 0; i < 10; i++) {
        blocks->queue[i] = -1;
    }
    return blocks;
}

/* from m727DLL/lib:fn_1_F1A4 */
M732_VECTOR *fn_1_8094(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_12FB0(vec->data);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

/* from m727DLL/lib:fn_1_F238 */
M732_VECTOR *fn_1_8128(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_12FB0(vec->data);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

M732_BLOCKS *fn_1_81B4(M732_BLOCKS *blocks, s16 del)
{
    if (blocks) {
        blocks->listener.vtbl = lbl_1_data_384;
        fn_1_1D184(&blocks->disp, -1);
        if (&blocks->list && &blocks->list && &blocks->list && M732_VecData(&blocks->list)) {
            M732_VecFree(&blocks->list);
        }
        __destroy_arr(blocks->blocks, fn_1_911C, sizeof(M732_BLOCK *), 20);
        fn_1_1DE9C(&blocks->listener, 0);
        if (blocks) {
            lbl_1_bss_14 = NULL;
        }
        if (del > 0) {
            fn_1_12FB0(blocks);
        }
    }
    return blocks;
}

/* Runs the blocks, drops the ones that have stopped, fades them at the end, and sends a new
   block into a free row now and then. */
void fn_1_82B0(M732_BLOCKS *blocks)
{
    M732_BLOCK **it;
    M732_BLOCK **end;
    s32 order[10];
    HuVecF pos;
    s32 i;
    s32 j;
    s32 row;

    end = (M732_BLOCK **)blocks->list.data + blocks->list.size;
    for (it = (M732_BLOCK **)blocks->list.data; it != end; it++) {
        M732_BlockUpdate(*it);
    }
    for (it = (M732_BLOCK **)blocks->list.data; it != end; it++) {
        M732_BLOCK *block = *it;
        if (!block->active) {
            row = block->side;
            if (row != -1) {
                blocks->queue[row] = -1;
                block->side = -1;
                fn_1_91E4(&blocks->list, (char **)it);
            }
        }
    }
    if (0.0f != blocks->fade) {
        blocks->rate -= blocks->fade;
        if (blocks->rate < 0.0f) {
            blocks->rate = 0.0f;
            blocks->fade = 0.0f;
        }
        end = (M732_BLOCK **)blocks->list.data + blocks->list.size;
        for (it = (M732_BLOCK **)blocks->list.data; it != end; it++) {
            M732_BLOCK *block = *it;
            float rate = blocks->rate;
            block->fade = rate;
            fn_1_22298(&block->mm.model, rate);
        }
    }
    if (!blocks->stopped) {
        return;
    }
    if (blocks->wait > 0) {
        blocks->wait--;
        return;
    }
    if (blocks->list.size >= 20) {
        blocks->wait = 30.0f + fn_1_265A4(60);
        return;
    }
    for (i = 0; i < 20; i++) {
        if (!blocks->blocks[i]->active) {
            break;
        }
    }
    for (j = 0; j < 10; j++) {
        order[j] = j;
    }
    for (j = 0; j < 20; j++) {
        s32 a = fn_1_2657C() % 10;
        s32 b = fn_1_2657C() % 10;
        s32 tmp = order[a];
        order[a] = order[b];
        order[b] = tmp;
    }
    {
        M732_FLOOR *speed = lbl_1_bss_28;
        for (row = 0; row < 10; row++) {
            s32 side;
            M732_BLOCK *block;
            if (blocks->queue[row] != -1) {
                continue;
            }
            if (row == 4 && 0.0f == speed->pos.y) {
                continue;
            }
            side = fn_1_2657C() % 2;
            blocks->queue[row] = side;
            pos.x = 1300.0f;
            pos.y = (row - 3) * 100;
            pos.z = 0.0f;
            if (side == 1) {
                pos.x *= -1.0f;
            }
            M732_BlockLaunch(blocks->blocks[i], &pos, row);
            block = blocks->blocks[i];
            fn_1_4CC0(&blocks->list, (u32 *)blocks->list.data + blocks->list.size, 1, (u32 *)&block);
            break;
        }
    }
    {
        s32 alive = 0;
        M732_ROSTER *roster = lbl_1_bss_18;
        for (j = 0; j < 3; j++) {
            if (roster->alive[j]) {
                alive++;
            }
        }
        if (alive == 1) {
            blocks->wait = fn_1_265A4(60);
        }
        else {
            blocks->wait = 30.0f + fn_1_265A4(60);
        }
    }
}

u8 fn_1_8AAC(M732_BLOCKS *blocks, HuVecF *pos, s32 index)
{
    M732_BLOCK **it = (M732_BLOCK **)blocks->list.data;
    M732_BLOCK **end = (M732_BLOCK **)blocks->list.data + blocks->list.size;
    s32 i;
    for (i = 0; it != end; it++, i++) {
        M732_BLOCK *block = *it;
        if (i == index) {
            HuVecF p = block->pos;
            *pos = p;
            return 1;
        }
    }
    return 0;
}

u8 fn_1_8B64(M732_BLOCKS *blocks, HuVecF *dir, s32 index)
{
    M732_BLOCK **it = (M732_BLOCK **)blocks->list.data;
    M732_BLOCK **end = (M732_BLOCK **)blocks->list.data + blocks->list.size;
    s32 i;
    for (i = 0; it != end; it++, i++) {
        M732_BLOCK *block = *it;
        if (i == index) {
            HuVecF d = block->dir;
            *dir = d;
            return 1;
        }
    }
    return 0;
}

u8 fn_1_8C1C(M732_BLOCKS *blocks, u8 *solid, s32 index)
{
    M732_BLOCK **it = (M732_BLOCK **)blocks->list.data;
    M732_BLOCK **end = (M732_BLOCK **)blocks->list.data + blocks->list.size;
    s32 i;
    for (i = 0; it != end; it++, i++) {
        M732_BLOCK *block = *it;
        if (i == index) {
            *solid = block->solid;
            return 1;
        }
    }
    return 0;
}

u8 fn_1_8CAC(M732_BLOCKS *blocks, s32 index)
{
    M732_BLOCK **it = (M732_BLOCK **)blocks->list.data;
    M732_BLOCK **end = (M732_BLOCK **)blocks->list.data + blocks->list.size;
    s32 i;
    for (i = 0; it != end; it++, i++) {
        M732_BLOCK *block = *it;
        if (i == index) {
            M732_BlockKnock(block);
            return 1;
        }
    }
    return 0;
}

/* Event 0: one block starts across the middle row. */
void fn_1_8DB4(M732_BLOCKS *blocks)
{
    HuVecF pos;
    M732_BLOCK *block;
    s32 row = 3;

    blocks->queue[row] = 0;
    pos.x = -1300.0f;
    pos.y = (row - 3) * 100;
    pos.z = 0.0f;
    M732_BlockLaunch(blocks->blocks[0], &pos, row);
    block = blocks->blocks[0];
    fn_1_4CC0(&blocks->list, (u32 *)blocks->list.data + blocks->list.size, 1, (u32 *)&block);
}

/* Event 1: the game starts; blocks start coming. */
void fn_1_8FCC(M732_BLOCKS *blocks)
{
    blocks->stopped = 1;
}

/* Event 2: time up; the blocks fade out. */
void fn_1_8FD8(M732_BLOCKS *blocks)
{
    blocks->fade = 0.025f;
    blocks->stopped = 0;
}

/* from m783DLL/game:fn_1_8CA0 */
M732_EFFECT *fn_1_8FF4(M732_EFFECT *race, s16 del)
{
    if (race) {
        race->listener.vtbl = lbl_1_data_3B8;
        race->hook.vtbl = lbl_1_data_3B8 + 4;
        fn_1_203A8(&race->hook, 0);
        fn_1_1DE9C(&race->listener, 0);
        if (del > 0) {
            fn_1_12FB0(race);
        }
    }
    return race;
}

/* from m727DLL/game:fn_1_FE0 */
void **fn_1_9074(void **ptr, s16 del)
{
    void *obj;
    if (ptr) {
        obj = *ptr;
        if (obj) {
            obj = M732_VDEL(obj, 1);
        }
        if (del > 0) {
            fn_1_12FB0(ptr);
        }
    }
    return ptr;
}

/* from m727DLL/game:fn_1_5620 */
void fn_1_90F0(M732_EFFECT **slot)
{
    fn_1_91DC(slot, NULL);
}

M732_BLOCK **fn_1_911C(M732_BLOCK **slot, s16 del)
{
    if (slot) {
        M732_BLOCK *block = *slot;
        if (block) {
            M732_BlockFree(block);
        }
        if (del > 0) {
            fn_1_12FB0(slot);
        }
    }
    return slot;
}

/* from m727DLL/game:fn_1_5620 */
void fn_1_91A8(M732_BLOCK **slot)
{
    fn_1_91D4(slot, NULL);
}

/* from m727DLL/game:fn_1_5680 */
void fn_1_91D4(M732_BLOCK **slot, M732_BLOCK *model)
{
    *slot = model;
}

/* from m727DLL/game:fn_1_5680 */
void fn_1_91DC(M732_EFFECT **slot, M732_EFFECT *model)
{
    *slot = model;
}

/* from m727DLL/lib:fn_1_1E040 */
char **fn_1_91E4(M732_VECTOR *vec, char **pos)
{
    u32 *end = (u32 *)vec->data + vec->size;
    u32 *dst;
    u32 *src;
    u32 n = end - (u32 *)pos - 1;
    if (n) {
        dst = (u32 *)pos;
        for (src = (u32 *)pos + 1; src < end; src++, dst++) {
            *dst = *src;
        }
    }
    vec->size--;
    return pos;
}

/* from m783DLL/game:fn_1_1C88 */
M732_PADINPUT *fn_1_9274(M732_PADINPUT *in, s16 del)
{
    if (in) {
        in->base.vtbl = lbl_1_data_410;
        if (in) {
            in->base.vtbl = lbl_1_data_124;
        }
        if (del > 0) {
            fn_1_12FB0(in);
        }
    }
    return in;
}

/* from m727DLL/game:fn_1_14FC */
M732_TREE *fn_1_92E0(M732_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_14 = NULL;
        if (del > 0) {
            fn_1_12FB0(tree);
        }
    }
    return tree;
}

/* from m716DLL/game:fn_1_ABC */
void fn_1_933C(M732_EVDISPATCH *disp, M732_BOUND *bound, s32 key)
{
    M732_PTMFHANDLER *handler = fn_1_12EB0(sizeof(M732_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_124;
        handler->vtbl = lbl_1_data_410;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1D2C4(disp, (M732_EVHANDLER *)handler, key);
}

/* from m716DLL/game:fn_1_C30 */
void fn_1_93EC(M732_PTMFHANDLER *handler, M732_EVMSG *msg)
{
    M732_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* from m727DLL/game:fn_1_12CC */
asm void fn_1_9438(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_8FF4
}

/* from m727DLL/game:fn_1_12CC */
asm void fn_1_9440(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_684C
}

/* from m727DLL/game:fn_1_12CC */
asm void fn_1_9448(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_66B8
}

void ObjectSetup(void)
{
    M732_GAME *game = fn_1_12EB0(sizeof(M732_GAME));
    if (game) {
        game = fn_1_5170(game);
    }
    fn_1_2104C(&game->core);
}

/* from m727DLL/game:fn_1_60 */
void fn_1_94A8(void)
{
    lbl_1_bss_58 = fn_1_2398(2);
    lbl_1_bss_5C = fn_1_2384(3.5);
    lbl_1_bss_60 = fn_1_2384(3.5);
}

extern void *lbl_1_data_444[];
extern M732_PTMF lbl_1_data_420;
extern M732_PTMF lbl_1_data_42C;
extern M732_PTMF lbl_1_data_438;

static inline void M732_StageBind(M732_EVDISPATCH *disp, M732_PTMF ptmf, void *obj, s32 key)
{
    M732_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_9DAC(disp, &bound, key);
}

M732_STAGE *fn_1_9528(M732_STAGE *stage)
{
    M732_FACTORY *factory;
    M732_MODEL *model;
    M732_STAGECAM *sc;

    lbl_1_bss_10 = stage;
    fn_1_1DDC0(&stage->listener, 8);
    stage->listener.vtbl = lbl_1_data_444;
    stage->allOut = 0;
    fn_1_17A0C(&stage->dbg);
    fn_1_1D0F0(&stage->disp, 0);
    M732_StageBind(&stage->disp, lbl_1_data_420, stage, 4);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    factory = lbl_1_bss_30;
    model = *(M732_MODEL **)fn_1_6450(&factory->models, 0);
    Hu3DCameraCreate(1);
    Hu3DModelCameraInfoSet(model->id, 1);
    sc = &stage->sc;
    Hu3DCameraPosGet(1, &sc->cam.pos, &sc->cam.up, &sc->cam.target);
    sc->cam.target = sc->cam.pos;
    sc->cam.target.z -= 100.0f;
    sc->basePos = sc->cam.pos;
    sc->baseTarget = sc->cam.target;
    sc->moved = 0;
    stage->saved = stage->sc;
    fn_1_14414(&stage->dbg.cam);
    Hu3DCameraMotionOff(model->id);
    M732_SETSTATE(stage, lbl_1_data_42C);
    return stage;
}

void fn_1_9848(M732_STAGE *stage)
{
    if (fn_1_12D68(&stage->state)) {
        M732_CALLPTMF1(stage->state, stage);
    }
    fn_1_145CC(&stage->sc.cam, 1);
}

/* from m727DLL/game:fn_1_A50 */
void fn_1_989C(void *obj) { }

void fn_1_98A0(M732_STAGE *stage) { }

void fn_1_98A4(M732_STAGE *stage)
{
    fn_1_9994(stage);
}

/* Event 4: the result; pulls back further when everyone is out. */
void fn_1_98CC(M732_STAGE *stage, M732_EVMSG *msg)
{
    s32 out = *(s32 *)msg->p2;
    M732_STAGECAM *sc = &stage->sc;
    stage->goal.x = 0.0f;
    stage->goal.y = 0.0f;
    stage->goal.z = 1800.0f;
    if (out == 3) {
        stage->goal.y = 550.0f;
        stage->allOut = 1;
    }
    else {
        stage->goal.y = 270.0f;
        stage->allOut = 0;
    }
    M732_SETSTATE(stage, lbl_1_data_438);
}

/* Moves the camera toward its goal, faster when far away. */
void fn_1_9994(M732_STAGE *stage)
{
    M732_STAGECAM *sc = &stage->sc;
    HuVecF pos = sc->cam.pos;
    HuVecF target = sc->cam.target;
    HuVecF goal = stage->goal;
    HuVecF dir;
    HuVecF step;
    HuVecF diff;
    float speed;

    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    goal.z += 100.0f;
    PSVECSubtract(&goal, &pos, &diff);
    speed = 133.33333333333334 * (PSVECMag(&diff) / 1000.0f);
    if (speed < 3.3333333333333335) {
        speed = 3.3333333f;
    }
    if (0.0f != PSVECMag(&diff)) {
        if (PSVECMag(&diff) > speed) {
            PSVECNormalize(&diff, &dir);
            PSVECScale(&dir, &step, speed);
            PSVECAdd(&pos, &step, &pos);
        }
        else {
            pos = goal;
        }
        target = pos;
        target.z -= 100.0f;
        sc->cam.pos = pos;
        sc->cam.target = target;
    }
}

/* Eases the camera back toward its starting pose. */
void fn_1_9BD4(M732_STAGE *stage, float rate)
{
    M732_STAGECAM *sc = &stage->sc;
    HuVecF *pos = &sc->cam.pos;
    HuVecF *target = &sc->cam.target;
    pos->x = pos->x + rate * (sc->basePos.x - pos->x);
    pos->y = pos->y + rate * (sc->basePos.y - pos->y);
    pos->z = pos->z + rate * (sc->basePos.z - pos->z);
    target->x = target->x + rate * (sc->baseTarget.x - target->x);
    target->y = target->y + rate * (sc->baseTarget.y - target->y);
    target->z = target->z + rate * (sc->baseTarget.z - target->z);
}

/* from m716DLL/game:fn_1_3EE0 */
HuVecF fn_1_9CAC(M732_STAGE *stage)
{
    return stage->sc.cam.pos;
}

/* from m716DLL/game:fn_1_96D8 */
M732_STAGE *fn_1_9CC8(M732_STAGE *stage, s16 del)
{
    if (stage) {
        stage->listener.vtbl = lbl_1_data_444;
        fn_1_1D184(&stage->disp, -1);
        fn_1_1DE9C(&stage->listener, 0);
        if (stage) {
            lbl_1_bss_10 = NULL;
        }
        if (del > 0) {
            fn_1_12FB0(stage);
        }
    }
    return stage;
}

/* from m727DLL/game:fn_1_14FC */
M732_TREE *fn_1_9D50(M732_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_10 = NULL;
        if (del > 0) {
            fn_1_12FB0(tree);
        }
    }
    return tree;
}

/* from m716DLL/game:fn_1_ABC */
void fn_1_9DAC(M732_EVDISPATCH *disp, M732_BOUND *bound, s32 key)
{
    M732_PTMFHANDLER *handler = fn_1_12EB0(sizeof(M732_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_124;
        handler->vtbl = lbl_1_data_474;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1D2C4(disp, (M732_EVHANDLER *)handler, key);
}

/* from m716DLL/game:fn_1_C30 */
void fn_1_9E5C(M732_PTMFHANDLER *handler, M732_EVMSG *msg)
{
    M732_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* from m783DLL/game:fn_1_1C88 */
M732_PADINPUT *fn_1_9EA8(M732_PADINPUT *in, s16 del)
{
    if (in) {
        in->base.vtbl = lbl_1_data_474;
        if (in) {
            in->base.vtbl = lbl_1_data_124;
        }
        if (del > 0) {
            fn_1_12FB0(in);
        }
    }
    return in;
}

extern void *lbl_1_data_4B8[];
extern M732_PTMF lbl_1_data_488;
extern M732_PTMF lbl_1_data_494;
extern M732_PTMF lbl_1_data_4A0;
extern M732_PTMF lbl_1_data_4AC;
typedef struct M732_WORDS_s {
    char str[20];
} M732_WORDS;
extern const M732_WORDS lbl_1_rodata_2C8;

static inline void M732_MicBind(M732_EVDISPATCH *disp, M732_PTMF ptmf, void *obj, s32 key)
{
    M732_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_A6F0(disp, &bound, key);
}

M732_MIC *fn_1_9F14(M732_MIC *mic)
{
    M732_WORDS words;
    s16 ctx;
    s16 result;
    M732_ROSTER *roster;

    lbl_1_bss_4C = mic;
    fn_1_1DDC0(&mic->listener, 5);
    mic->listener.vtbl = lbl_1_data_4B8;
    mic->cooldown = 0;
    mic->ready = 1;
    fn_1_1D0F0(&mic->disp, 0);
    fn_1_1D0F0(&mic->disp2, 1);
    M732_VecInit(&mic->contexts);
    M732_MicBind(&mic->disp, lbl_1_data_488, mic, 1);
    M732_MicBind(&mic->disp, lbl_1_data_494, mic, 2);
    M732_MicBind(&mic->disp2, lbl_1_data_4A0, mic, 0);
    roster = lbl_1_bss_18;
    mic->padNo = GwPlayerConf[roster->dropperNo].padNo;
    words = lbl_1_rodata_2C8;
    result = HuMCInit(0);
    HuMCSelWinCreate(-10000.0f, -10003.0f);
    ctx = HuMCContextCreate(words.str);
    fn_1_1D18(&mic->contexts, M732_VecEnd16(&mic->contexts), 1, &ctx);
    HuMCSessionSet(mic->padNo);
    HuMCSelWinItemSet(0x2D001A, 2, mic->padNo);
    M732_SETSTATE(mic, lbl_1_data_4AC);
    return mic;
}

M732_MIC *fn_1_A308(M732_MIC *mic, s16 del)
{
    if (mic) {
        mic->listener.vtbl = lbl_1_data_4B8;
        HuMCClose();
        if (&mic->contexts && &mic->contexts && &mic->contexts && M732_VecData(&mic->contexts)) {
            M732_VecFree(&mic->contexts);
        }
        fn_1_1D184(&mic->disp2, -1);
        fn_1_1D184(&mic->disp, -1);
        fn_1_1DE9C(&mic->listener, 0);
        if (mic) {
            lbl_1_bss_4C = NULL;
        }
        if (del > 0) {
            fn_1_12FB0(mic);
        }
    }
    return mic;
}

/* The word heard: "left" or "right" picks the side to drop on. */
void fn_1_A3FC(HUMC_RESPONSE *resp)
{
    s32 side;
    if (resp->result == 0 && resp->nbrWords != 0) {
        side = 0;
        if (((HuMCProbe(0) == 0 || HuMCProbe(1) == 0) && HuMCButtonGet() != 0) || HuMCButtonGet() == 0) {
            switch (*resp->itemP) {
                case 0:
                    side = 0;
                    break;
                case 1:
                    side = 1;
                    break;
            }
        }
        fn_1_189E8(1, 0, (s32)&side, 0.0f);
    }
}

void fn_1_A4CC(M732_MIC *mic)
{
    if (fn_1_12D68(&mic->state)) {
        M732_CALLPTMF1(mic->state, mic);
    }
    if (mic->cooldown > 0) {
        mic->cooldown--;
    }
    else {
        mic->ready = 1;
    }
}

void fn_1_A538(M732_MIC *mic) { }

/* from m727DLL/game:fn_1_A50 */
void fn_1_A53C(void *obj) { }

/* Event 1: starts listening unless the dropper is busy. */
void fn_1_A540(M732_MIC *mic)
{
    M732_ROSTER *roster = lbl_1_bss_18;
    if (0.0f == roster->dropperCom) {
        HuMCListenerCreate(*(s16 *)mic->contexts.data, fn_1_A3FC, (u8)mic->padNo);
    }
}

/* from m716DLL/game:fn_1_66AC */
void fn_1_A5E0(M732_MIC *mic, M732_EVMSG *msg)
{
    HuMCSessionClose();
    HuMCSelWinKill();
    HuMCListenerKill();
}

/* Channel 0: a drop was made; waits 18 frames before the next. */
void fn_1_A608(M732_MIC *mic)
{
    if (mic->ready) {
        mic->cooldown = 18;
        mic->ready = 0;
    }
}

/* from m783DLL/game:fn_1_1C88 */
M732_PADINPUT *fn_1_A628(M732_PADINPUT *in, s16 del)
{
    if (in) {
        in->base.vtbl = lbl_1_data_500;
        if (in) {
            in->base.vtbl = lbl_1_data_124;
        }
        if (del > 0) {
            fn_1_12FB0(in);
        }
    }
    return in;
}

/* from m727DLL/game:fn_1_14FC */
M732_TREE *fn_1_A694(M732_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_4C = NULL;
        if (del > 0) {
            fn_1_12FB0(tree);
        }
    }
    return tree;
}

/* from m716DLL/game:fn_1_ABC */
void fn_1_A6F0(M732_EVDISPATCH *disp, M732_BOUND *bound, s32 key)
{
    M732_PTMFHANDLER *handler = fn_1_12EB0(sizeof(M732_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_124;
        handler->vtbl = lbl_1_data_500;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1D2C4(disp, (M732_EVHANDLER *)handler, key);
}

/* from m716DLL/game:fn_1_C30 */
void fn_1_A7A0(M732_PTMFHANDLER *handler, M732_EVMSG *msg)
{
    M732_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

extern void *lbl_1_data_594[];
extern M732_PTMF lbl_1_data_510;
extern M732_PTMF lbl_1_data_51C;
extern M732_PTMF lbl_1_data_528;
extern M732_PTMF lbl_1_data_534;
extern const s16 lbl_1_rodata_2F8;

static inline void M732_FloorBind(M732_EVDISPATCH *disp, M732_PTMF ptmf, void *obj, s32 key)
{
    M732_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_B764(disp, &bound, key);
}

static inline M732_MODEL *M732_ModelNew(u32 dataNum)
{
    M732_MODEL *model = fn_1_12EB0(sizeof(M732_MODEL));
    if (model) {
        model = fn_1_21A90(model, dataNum);
    }
    return model;
}

static inline void M732_ModelSet(M732_MODEL **slot, M732_MODEL *model)
{
    if (*slot != model) {
        M732_MODEL *old = *slot;
        if (old) {
            if (old) {
                fn_1_21EF4(old, -1);
            }
            fn_1_12FB0(old);
        }
        *slot = model;
    }
}

static inline void M732_ModelDelete(M732_MODEL **slot)
{
    if (slot) {
        M732_MODEL *model = *slot;
        if (model) {
            if (model) {
                fn_1_21EF4(model, -1);
            }
            fn_1_12FB0(model);
        }
    }
}

M732_FLOOR *fn_1_A7EC(M732_FLOOR *floor)
{
    s16 ids[1];
    s32 i;

    lbl_1_bss_28 = floor;
    fn_1_1DDC0(&floor->listener, 1);
    floor->listener.vtbl = lbl_1_data_594;
    floor->model = NULL;
    floor->colModel = NULL;
    fn_1_1D0F0(&floor->disp, 0);
    fn_1_1D0F0(&floor->disp2, 1);
    M732_FloorBind(&floor->disp, lbl_1_data_510, floor, 0);
    M732_FloorBind(&floor->disp, lbl_1_data_51C, floor, 1);
    M732_FloorBind(&floor->disp, lbl_1_data_528, floor, 2);
    M732_FloorBind(&floor->disp2, lbl_1_data_534, floor, 0);
    M732_ModelSet(&floor->model, M732_ModelNew(0x6E0001));
    M732_ModelSet(&floor->colModel, M732_ModelNew(0x6E0002));
    floor->pos.x = 0.0f;
    floor->pos.y = -600.0f;
    floor->pos.z = 0.0f;
    floor->dir.x = 0.0f;
    floor->dir.y = 1.0f;
    floor->dir.z = 0.0f;
    PSVECNormalize(&floor->dir, &floor->dir);
    floor->speed = 5.0f;
    fn_1_2205C(floor->model, &floor->pos);
    fn_1_222D0(floor->model, 2);
    fn_1_2205C(floor->colModel, &floor->pos);
    fn_1_21F3C(floor->colModel, 1);
    ids[0] = lbl_1_rodata_2F8;
    ids[0] = floor->colModel->id;
    MgActorColMapInit(ids, 1, 0x28);
    for (i = 0; i < 1; i++) {
        MgActorColMapMaskSet(i, 1 << i);
    }
    floor->seUp = -1;
    floor->seDown = -1;
    return floor;
}

M732_FLOOR *fn_1_ACD4(M732_FLOOR *floor, s16 del)
{
    if (floor) {
        floor->listener.vtbl = lbl_1_data_594;
        fn_1_1D184(&floor->disp2, -1);
        fn_1_1D184(&floor->disp, -1);
        M732_ModelDelete(&floor->colModel);
        M732_ModelDelete(&floor->model);
        fn_1_1DE9C(&floor->listener, 0);
        if (floor) {
            lbl_1_bss_28 = NULL;
        }
        if (del > 0) {
            fn_1_12FB0(floor);
        }
    }
    return floor;
}

static inline void M732_SeStop(s32 *se)
{
    if (*se != -1) {
        HuAudFXStop(*se);
        *se = -1;
    }
}

static inline void M732_FloorPos(M732_FLOOR *floor)
{
    fn_1_2205C(floor->model, &floor->pos);
    fn_1_2205C(floor->colModel, &floor->pos);
}

static inline void M732_FloorMove(M732_FLOOR *floor)
{
    HuVecF step;
    PSVECScale(&floor->dir, &step, floor->speed);
    PSVECAdd(&floor->pos, &step, &floor->pos);
}

void fn_1_ADE0(M732_FLOOR *floor)
{
    if (fn_1_12D68(&floor->state)) {
        M732_CALLPTMF1(floor->state, floor);
    }
    if (0.0f == floor->dir.y) {
        M732_SeStop(&floor->seUp);
        M732_SeStop(&floor->seDown);
    }
}

void fn_1_AE78(M732_FLOOR *floor) { }

extern M732_PTMF lbl_1_data_540;
extern M732_PTMF lbl_1_data_54C;
extern M732_PTMF lbl_1_data_558;
extern M732_PTMF lbl_1_data_564;
extern M732_PTMF lbl_1_data_570;
extern M732_PTMF lbl_1_data_57C;
extern M732_PTMF lbl_1_data_588;
extern const s32 lbl_1_rodata_2F0[2];
extern const HuVecF lbl_1_rodata_314;
extern const HuVecF lbl_1_rodata_320;

/* Rising into place at the start. */
void fn_1_AE7C(M732_FLOOR *floor)
{
    M732_FloorMove(floor);
    if (floor->pos.y >= 0.0f) {
        floor->pos.y = 0.0f;
        floor->dir.x = 0.0f;
        floor->dir.y = 0.0f;
        floor->dir.z = 0.0f;
        M732_SETSTATE(floor, lbl_1_data_540);
    }
    fn_1_2205C(floor->model, &floor->pos);
    fn_1_2205C(floor->colModel, &floor->pos);
}

/* Playing: moves as the dropper says, between -400 and 500. */
void fn_1_AF9C(M732_FLOOR *floor)
{
    if (0.0f != floor->dir.y) {
        M732_FloorMove(floor);
        if (floor->pos.y < -400.0f) {
            floor->pos.y = -400.0f;
            floor->dir.x = 0.0f;
            floor->dir.y = 0.0f;
            floor->dir.z = 0.0f;
        }
        else if (floor->pos.y > 500.0f) {
            floor->pos.y = 500.0f;
            floor->dir.x = 0.0f;
            floor->dir.y = 0.0f;
            floor->dir.z = 0.0f;
        }
        fn_1_2205C(floor->model, &floor->pos);
        fn_1_2205C(floor->colModel, &floor->pos);
    }
}

/* Returning to the middle at the end. */
void fn_1_B0F4(M732_FLOOR *floor)
{
    HuVecF target = lbl_1_rodata_314;
    HuVecF diff;

    PSVECSubtract(&floor->pos, &target, &diff);
    if (PSVECMag(&diff) < floor->speed) {
        M732_SeStop(&floor->seUp);
        M732_SeStop(&floor->seDown);
        floor->pos.y = 0.0f;
        M732_SETSTATE(floor, lbl_1_data_54C);
        fn_1_2205C(floor->model, &floor->pos);
        fn_1_2205C(floor->colModel, &floor->pos);
        fn_1_2205C(floor->model, &floor->pos);
        fn_1_2205C(floor->colModel, &floor->pos);
    }
    else {
        M732_FloorMove(floor);
        fn_1_2205C(floor->model, &floor->pos);
        fn_1_2205C(floor->colModel, &floor->pos);
    }
}

/* Event 0: starts rising. */
void fn_1_B294(M732_FLOOR *floor)
{
    floor->seUp = HuAudFXPlay(lbl_1_rodata_2F0[0]);
    M732_SETSTATE(floor, lbl_1_data_558);
}

/* Event 1: the game starts. */
void fn_1_B308(M732_FLOOR *floor)
{
    M732_SETSTATE(floor, lbl_1_data_564);
}

/* Event 2: time up; heads back to the middle. */
void fn_1_B34C(M732_FLOOR *floor)
{
    HuVecF target = lbl_1_rodata_320;
    HuVecF diff;

    PSVECSubtract(&target, &floor->pos, &diff);
    if (PSVECMag(&diff) <= floor->speed) {
        floor->pos.y = 0.0f;
        M732_SETSTATE(floor, lbl_1_data_570);
        fn_1_2205C(floor->model, &floor->pos);
        fn_1_2205C(floor->colModel, &floor->pos);
    }
    else if (floor->pos.y > target.y) {
        floor->dir.y = -1.0f;
        M732_SETSTATE(floor, lbl_1_data_57C);
        M732_SeStop(&floor->seUp);
        floor->seDown = HuAudFXPlay(lbl_1_rodata_2F0[1]);
    }
    else if (floor->pos.y < target.y) {
        floor->dir.y = 1.0f;
        M732_SETSTATE(floor, lbl_1_data_588);
        M732_SeStop(&floor->seDown);
        floor->seUp = HuAudFXPlay(lbl_1_rodata_2F0[0]);
    }
}

/* Channel 1, a drop: the floor moves up for side 0 and down for side 1. */
void fn_1_B560(M732_FLOOR *floor, M732_EVMSG *msg)
{
    M732_MIC *mic = lbl_1_bss_4C;
    if (mic->ready) {
        s32 side = *(s32 *)msg->p2;
        if (side == 0) {
            if (floor->pos.y >= 500.0f) {
                return;
            }
            floor->dir.y = 1.0f;
            M732_SeStop(&floor->seDown);
            floor->seUp = HuAudFXPlay(lbl_1_rodata_2F0[0]);
        }
        else {
            if (floor->pos.y <= -400.0f) {
                return;
            }
            floor->dir.y = -1.0f;
            M732_SeStop(&floor->seUp);
            floor->seDown = HuAudFXPlay(lbl_1_rodata_2F0[1]);
        }
        PSVECNormalize(&floor->dir, &floor->dir);
    }
}

/* from m727DLL/game:fn_1_55A4 */
M732_MODEL **fn_1_B68C(M732_MODEL **slot, s16 del)
{
    M732_MODEL *model;

    if (slot) {
        model = *slot;
        if (model) {
            if (model) {
                fn_1_21EF4(model, -1);
            }
            fn_1_12FB0(model);
        }
        if (del > 0) {
            fn_1_12FB0(slot);
        }
    }
    return slot;
}

/* from m727DLL/game:fn_1_14FC */
M732_TREE *fn_1_B708(M732_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_28 = NULL;
        if (del > 0) {
            fn_1_12FB0(tree);
        }
    }
    return tree;
}

/* from m716DLL/game:fn_1_ABC */
void fn_1_B764(M732_EVDISPATCH *disp, M732_BOUND *bound, s32 key)
{
    M732_PTMFHANDLER *handler = fn_1_12EB0(sizeof(M732_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_124;
        handler->vtbl = lbl_1_data_5A4;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1D2C4(disp, (M732_EVHANDLER *)handler, key);
}

/* from m783DLL/game:fn_1_1C88 */
M732_PADINPUT *fn_1_B814(M732_PADINPUT *in, s16 del)
{
    if (in) {
        in->base.vtbl = lbl_1_data_5A4;
        if (in) {
            in->base.vtbl = lbl_1_data_124;
        }
        if (del > 0) {
            fn_1_12FB0(in);
        }
    }
    return in;
}

/* from m716DLL/game:fn_1_C30 */
void fn_1_B880(M732_PTMFHANDLER *handler, M732_EVMSG *msg)
{
    M732_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* The dropper's controller: the computer's timer, or the pad of the player. */
M732_CTRL *fn_1_B8CC(M732_DROPPER *dropper, s32 playerNo)
{
    if (GwPlayerConf[playerNo].type != 0) {
        M732_DROPCTRL *com;
        dropper->com = 1;
        com = fn_1_12EB0(sizeof(M732_DROPCTRL));
        if (com) {
            com = fn_1_3BBC(com, (M732_GPLAYER *)dropper, GwPlayerConf[playerNo].comDif);
        }
        return (M732_CTRL *)com;
    }
    else {
        M732_PADINPUT *in = fn_1_12EB0(sizeof(M732_PADINPUT));
        if (in) {
            in = fn_1_25BC(in, (M732_GPLAYER *)dropper);
        }
        return (M732_CTRL *)in;
    }
}

extern void *lbl_1_data_670[];
extern M732_PTMF lbl_1_data_5B8;
extern M732_PTMF lbl_1_data_5C4;
extern M732_PTMF lbl_1_data_5D0;
extern M732_PTMF lbl_1_data_5DC;
extern M732_PTMF lbl_1_data_5E8;
extern M732_PTMF lbl_1_data_5F4;
extern M732_PTMF lbl_1_data_600;
extern const u32 lbl_1_rodata_330[5];
extern const float lbl_1_rodata_344[];
extern const HuVecF lbl_1_rodata_380;
extern const HuVecF lbl_1_rodata_38C;

static inline void M732_DropBind2(M732_EVDISPATCH *disp, M732_PTMF ptmf, void *obj, s32 key)
{
    M732_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_D170(disp, &bound, key);
}

static inline M732_MOTMODEL *M732_MotModelNew(u32 dataNum)
{
    M732_MOTMODEL *mm = fn_1_12EB0(sizeof(M732_MOTMODEL));
    if (mm) {
        mm = fn_1_235A0(mm, dataNum);
    }
    return mm;
}

static inline void M732_MotModelSet(M732_MOTMODEL **slot, M732_MOTMODEL *mm)
{
    if (*slot != mm) {
        fn_1_23730(*slot, 1);
        *slot = mm;
    }
}

M732_DROPPER *fn_1_B99C(M732_DROPPER *dropper, s32 slot, s32 playerNo)
{
    M732_CTRL *ctrl;
    HuVecF pos;
    HuVecF boardPos;
    HuVecF arrowPos;
    s16 model;

    fn_1_1DDC0(&dropper->listener, 2);
    fn_1_2559C(&dropper->player, playerNo, 3);
    dropper->listener.vtbl = lbl_1_data_670;
    dropper->playerNo = playerNo;
    dropper->slot = slot;
    dropper->motion = -1;
    dropper->dropped = 0;
    dropper->com = 0;
    dropper->bob = 0.0f;
    dropper->done = 0;
    dropper->board = NULL;
    dropper->arrow = NULL;
    dropper->ctrl = NULL;
    fn_1_1D0F0(&dropper->disp, 0);
    fn_1_1D0F0(&dropper->disp2, 1);
    M732_DropBind2(&dropper->disp, lbl_1_data_5B8, dropper, 0);
    M732_DropBind2(&dropper->disp, lbl_1_data_5C4, dropper, 1);
    M732_DropBind2(&dropper->disp, lbl_1_data_5D0, dropper, 2);
    M732_DropBind2(&dropper->disp, lbl_1_data_5DC, dropper, 3);
    M732_DropBind2(&dropper->disp, lbl_1_data_5E8, dropper, 4);
    M732_DropBind2(&dropper->disp2, lbl_1_data_5F4, dropper, 0);
    fn_1_16BD0(&dropper->player.chr, (u32 *)lbl_1_rodata_330, 5);
    if (GwPlayerConf[playerNo].type != 0) {
        M732_DROPCTRL *com;
        dropper->com = 1;
        com = fn_1_12EB0(sizeof(M732_DROPCTRL));
        if (com) {
            com = fn_1_3BBC(com, (M732_GPLAYER *)dropper, GwPlayerConf[playerNo].comDif);
        }
        ctrl = (M732_CTRL *)com;
    }
    else {
        M732_PADINPUT *in = fn_1_12EB0(sizeof(M732_PADINPUT));
        if (in) {
            in = fn_1_25BC(in, (M732_GPLAYER *)dropper);
        }
        ctrl = (M732_CTRL *)in;
    }
    if (dropper->ctrl != ctrl) {
        M732_CTRL *old = dropper->ctrl;
        if (old) {
            M732_VDEL(old, 1);
        }
        dropper->ctrl = ctrl;
    }
    dropper->charNo = fn_1_256CC(&dropper->player);
    model = dropper->player.chr.model.id;
    dropper->model = model;
    dropper->pos.x = -1500.0f;
    dropper->pos.y = 580.0f;
    dropper->pos.z = 0.0f;
    dropper->rotY = 40.0f;
    pos = dropper->pos;
    pos.x = 50.0f;
    fn_1_2205C(&dropper->player.chr.model, &pos);
    fn_1_2217C(&dropper->player.chr.model, dropper->rotY);
    M732_MotModelSet(&dropper->board, M732_MotModelNew(0x6E0004));
    fn_1_222D0(&dropper->board->model, 4);
    fn_1_21F3C(&dropper->board->model, 0x40000001);
    boardPos = lbl_1_rodata_380;
    PSVECAdd(&dropper->pos, &boardPos, &boardPos);
    fn_1_2205C(&dropper->board->model, &boardPos);
    M732_MotModelSet(&dropper->arrow, M732_MotModelNew(0x6E0006));
    fn_1_222D0(&dropper->arrow->model, 4);
    fn_1_21F3C(&dropper->arrow->model, 0x40000001);
    fn_1_21F3C(&dropper->arrow->model, 0x40000002);
    arrowPos = lbl_1_rodata_38C;
    arrowPos.y = lbl_1_rodata_344[dropper->charNo];
    PSVECAdd(&dropper->pos, &arrowPos, &arrowPos);
    fn_1_2205C(&dropper->arrow->model, &arrowPos);
    fn_1_2217C(&dropper->arrow->model, dropper->rotY);
    dropper->lastSide = -1;
    Hu3DModelShadowSet(dropper->model);
    fn_1_222D0(&dropper->player.chr.model, 4);
    M732_SETSTATE(dropper, lbl_1_data_600);
    fn_1_C2D4(dropper, 0xB00000, 1, 8.0f);
    return dropper;
}

M732_DROPPER *fn_1_C1E0(M732_DROPPER *dropper, s16 del)
{
    if (dropper) {
        dropper->listener.vtbl = lbl_1_data_670;
        fn_1_1D184(&dropper->disp2, -1);
        fn_1_1D184(&dropper->disp, -1);
        if (&dropper->ctrl) {
            M732_CTRL *ctrl = dropper->ctrl;
            if (ctrl) {
                M732_VDEL(ctrl, 1);
            }
        }
        if (&dropper->arrow) {
            fn_1_23730(dropper->arrow, 1);
        }
        if (&dropper->board) {
            fn_1_23730(dropper->board, 1);
        }
        fn_1_25604(&dropper->player, 0);
        fn_1_1DE9C(&dropper->listener, 0);
        if (del > 0) {
            fn_1_12FB0(dropper);
        }
    }
    return dropper;
}

/* from m716DLL/game:fn_1_B85C */
void fn_1_C2D4(M732_DROPPER *gp, u32 dataNum, u8 loop, float shift)
{
    u32 attr;

    if (gp->motion != dataNum) {
        if (loop) {
            attr = 0x40000001;
        } else {
            attr = 0;
        }
        fn_1_16D58(&gp->player.chr, dataNum, shift, 0.0f, attr);
        gp->motion = dataNum;
    }
}

extern const HuVecF lbl_1_rodata_3B0;
extern const HuVecF lbl_1_rodata_3BC;
extern const HuVecF lbl_1_rodata_3C8;

/* Runs the state, bobs the dropper and its board up and down, and blinks the arrow. */
void fn_1_C364(M732_DROPPER *dropper)
{
    HuVecF bob;
    HuVecF pos;
    HuVecF charPos;
    HuVecF boardPos;
    HuVecF arrowPos;

    if (fn_1_12D68(&dropper->state)) {
        M732_CALLPTMF1(dropper->state, dropper);
    }
    bob = lbl_1_rodata_3B0;
    dropper->bob = dropper->bob + 1.5;
    if (dropper->bob >= 360.0f) {
        dropper->bob -= 360.0f;
    }
    bob.y = 100.0 * (0.20000000298023224 * sin((3.141592653589793 * dropper->bob) / 180.0));
    PSVECAdd(&dropper->pos, &bob, &pos);
    fn_1_2217C(&dropper->player.chr.model, dropper->rotY);
    charPos = pos;
    charPos.x -= 30.000002f;
    fn_1_2205C(&dropper->player.chr.model, &charPos);
    boardPos = lbl_1_rodata_3BC;
    PSVECAdd(&pos, &boardPos, &boardPos);
    fn_1_2205C(&dropper->board->model, &boardPos);
    if (dropper->blink >= 0) {
        dropper->blink--;
    }
    else {
        fn_1_21F3C(&dropper->arrow->model, 0x40000002);
    }
    arrowPos = lbl_1_rodata_3C8;
    arrowPos.y = lbl_1_rodata_344[dropper->charNo];
    PSVECAdd(&pos, &arrowPos, &arrowPos);
    fn_1_2205C(&dropper->arrow->model, &arrowPos);
}

void fn_1_C5A8(M732_DROPPER *dropper) { }

extern M732_PTMF lbl_1_data_60C;
extern M732_PTMF lbl_1_data_618;

/* Comes in from the left. */
void fn_1_C5AC(M732_DROPPER *dropper)
{
    dropper->pos.x = dropper->pos.x + 6.666666666666667;
    if (dropper->pos.x >= -800.0f) {
        dropper->pos.x = -800.0f;
        M732_SETSTATE(dropper, lbl_1_data_60C);
    }
}

/* Playing: reads its controller and goes back to standing after a call. */
void fn_1_C638(M732_DROPPER *dropper)
{
    fn_1_240C(dropper->ctrl);
    if (dropper->motion == 0xAA007B && CharMotionEndCheck(dropper->charNo)) {
        M732_DropMotion(dropper, 0xB00000, 0x40000001);
    }
}

/* Everyone is out: walks to the middle. */
void fn_1_C6E8(M732_DROPPER *dropper)
{
    float dist = fabs(-dropper->pos.x);
    if (dist >= 10.0) {
        dropper->pos.x = dropper->pos.x + 10.0;
    }
    else {
        dropper->pos.x = 0.0f;
        M732_DropMotion(dropper, 0xB00001, 0x40000001);
        M732_SETSTATE(dropper, lbl_1_data_618);
    }
}

/* from m716DLL/game:fn_1_C14C */
void fn_1_C830(M732_DROPPER *gp, M732_EVMSG *msg)
{
    M732_DropMotion(gp, 0xB00001, 0x40000001);
    M732_SETSTATE(gp, lbl_1_data_624);
}

/* from m716DLL/game:fn_1_BF2C */
void fn_1_C8DC(M732_DROPPER *gp)
{
    M732_STAGE *stage = lbl_1_bss_10;
    HuVecF at;
    HuVecF dir;
    float angle;

    at = fn_1_9CAC(stage);
    PSVECSubtract(&at, &gp->pos, &dir);
    angle = fn_1_CCF8(&dir);
    if (fn_1_CD50(&gp->rotY, &angle, &lbl_1_data_630)) {
        gp->done = 1;
        M732_SETSTATE(gp, lbl_1_data_634);
        M732_DropMotion(gp, 0xB00000, 0x40000001);
    }
}

extern M732_PTMF lbl_1_data_640;
extern M732_PTMF lbl_1_data_64C;
extern M732_PTMF lbl_1_data_658;
extern M732_PTMF lbl_1_data_664;

/* Event 0: comes in. */
void fn_1_CA14(M732_DROPPER *dropper)
{
    M732_SETSTATE(dropper, lbl_1_data_640);
}

/* Event 1: the game starts. */
void fn_1_CA58(M732_DROPPER *dropper)
{
    M732_SETSTATE(dropper, lbl_1_data_64C);
}

/* Event 2: time up. */
void fn_1_CA9C(M732_DROPPER *dropper)
{
    dropper->done = 1;
}

/* Event 3: the count of players out. */
void fn_1_CAA8(M732_DROPPER *dropper, M732_EVMSG *msg)
{
    s32 out = *(s32 *)msg->p2;
    if (out == 3) {
        M732_SETSTATE(dropper, lbl_1_data_658);
    }
    else {
        M732_SETSTATE(dropper, lbl_1_data_664);
    }
}

/* Event 4: the result; the dropper wins when all three are out. */
void fn_1_CB40(M732_DROPPER *dropper, M732_EVMSG *msg)
{
    s32 out = *(s32 *)msg->p2;
    if (out == 3) {
        M732_DropMotion(dropper, 0xB0001F, 0);
        fn_1_212D4(dropper->playerNo);
    }
    else {
        M732_DropMotion(dropper, 0xAA0031, 0);
    }
}

/* Channel 1, a drop: points the arrow at the side for a moment. */
void fn_1_CC28(M732_DROPPER *dropper, M732_EVMSG *msg)
{
    M732_MIC *mic = lbl_1_bss_4C;
    if (mic->ready) {
        s32 side = *(s32 *)msg->p2;
        if (dropper->lastSide != side) {
            dropper->lastSide = side;
            dropper->blink = 19;
            fn_1_21F74(&dropper->arrow->model, 0x40000002);
            M732_DropMotion(dropper, 0xAA007B, 0);
        }
    }
}

/* from m716DLL/game:fn_1_C93C */
float fn_1_CCF8(HuVecF *dir)
{
    return (180.0 * atan2(dir->x, dir->z)) / 3.141592653589793;
}

/* from m716DLL/game:fn_1_C994 */
u8 fn_1_CD50(float *angle, float *target, float *speed)
{
    float t;
    float diff;
    s32 dir;
    float rate;
    float step;

    *angle = fmod(*angle, 360.0);
    if (*angle > 180.0f) {
        *angle -= 360.0f;
    } else if (*angle <= -180.0f) {
        *angle += 360.0f;
    }
    t = fmod(*target, 360.0);
    if (t > 180.0f) {
        t -= 360.0f;
    } else if (t <= -180.0f) {
        t += 360.0f;
    }
    if (*angle == t) {
        return 1;
    }
    diff = fabs(*angle - t);
    dir = 1;
    if (*angle < t) {
        dir *= -1;
    }
    if (diff > 180.0f) {
        dir *= -1;
    }
    rate = 0.0f;
    if (diff > 180.0f) {
        rate = (360.0 - fabs(*angle - t)) / 180.0;
    } else {
        rate = fabs(*angle - t) / 180.0;
    }
    if (rate < 0.2f) {
        rate = 0.2f;
    }
    step = *speed * rate;
    if (diff > step) {
        *angle -= step * dir;
        return 0;
    }
    *angle = t;
    return 1;
}

/* from m727DLL/game:fn_1_FE0 */
void **fn_1_D09C(void **ptr, s16 del)
{
    void *obj;
    if (ptr) {
        obj = *ptr;
        if (obj) {
            obj = M732_VDEL(obj, 1);
        }
        if (del > 0) {
            fn_1_12FB0(ptr);
        }
    }
    return ptr;
}

/* from m716DLL/game:fn_1_21E0 */
M732_MOTMODEL **fn_1_D118(M732_MOTMODEL **owner, s16 del)
{
    if (owner) {
        fn_1_23730(*owner, 1);
        if (del > 0) {
            fn_1_12FB0(owner);
        }
    }
    return owner;
}

/* from m716DLL/game:fn_1_ABC */
void fn_1_D170(M732_EVDISPATCH *disp, M732_BOUND *bound, s32 key)
{
    M732_PTMFHANDLER *handler = fn_1_12EB0(sizeof(M732_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_124;
        handler->vtbl = lbl_1_data_680;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1D2C4(disp, (M732_EVHANDLER *)handler, key);
}

/* from m783DLL/game:fn_1_1C88 */
M732_PADINPUT *fn_1_D220(M732_PADINPUT *in, s16 del)
{
    if (in) {
        in->base.vtbl = lbl_1_data_680;
        if (in) {
            in->base.vtbl = lbl_1_data_124;
        }
        if (del > 0) {
            fn_1_12FB0(in);
        }
    }
    return in;
}

/* from m716DLL/game:fn_1_C30 */
void fn_1_D28C(M732_PTMFHANDLER *handler, M732_EVMSG *msg)
{
    M732_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* from m727DLL/game:fn_1_60 */
void fn_1_D2D8(void)
{
    lbl_1_bss_68 = fn_1_2398(2);
    lbl_1_bss_6C = fn_1_2384(3.5);
    lbl_1_bss_70 = fn_1_2384(3.5);
}

extern void *lbl_1_data_6C8[];
extern void *lbl_1_data_6A8[];
extern M732_PTMF lbl_1_data_690;
extern M732_PTMF lbl_1_data_69C;

/* A cloud that bobs up and down at the back. */
M732_CLOUD *fn_1_D358(M732_CLOUD *cloud, u32 dataNum)
{
    fn_1_21A90(&cloud->model, dataNum);
    fn_1_1DDC0(&cloud->listener, 6);
    cloud->vtbl = lbl_1_data_6C8;
    cloud->listener.vtbl = lbl_1_data_6C8 + 2;
    cloud->angle = fn_1_26628(360.0f);
    cloud->pos.x = 0.0f;
    cloud->pos.y = 0.0f;
    cloud->pos.z = 0.0f;
    cloud->rot.x = 0.0f;
    cloud->rot.y = 0.0f;
    cloud->rot.z = 0.0f;
    cloud->pos.x = 500.0f;
    cloud->pos.y = 100.0 * (5.0 * sin((3.141592653589793 * cloud->angle) / 180.0));
    cloud->pos.z = -1600.0f;
    cloud->rot.y = 90.0f;
    fn_1_222D0(&cloud->model, 4);
    fn_1_2205C(&cloud->model, &cloud->pos);
    fn_1_220EC(&cloud->model, &cloud->rot);
    fn_1_21F3C(&cloud->model, 0x40000001);
    M732_SETSTATE(cloud, lbl_1_data_690);
    return cloud;
}

/* from m727DLL/game:fn_1_105C */
M732_MODEL *fn_1_D51C(M732_MODEL *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_21EF4(vec, -1);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

M732_CLOUD *fn_1_D57C(M732_CLOUD *cloud, s16 del)
{
    if (cloud) {
        cloud->vtbl = lbl_1_data_6C8;
        cloud->listener.vtbl = lbl_1_data_6C8 + 2;
        fn_1_1DE9C(&cloud->listener, 0);
        if (cloud) {
            if (cloud) {
                fn_1_21EF4(&cloud->model, -1);
            }
        }
        if (del > 0) {
            fn_1_12FB0(cloud);
        }
    }
    return cloud;
}

/* from m716DLL/game:fn_1_3E64 */
void fn_1_D60C(M732_CLOUD *cloud)
{
    if (fn_1_12D68(&cloud->state)) {
        M732_CALLPTMF1(cloud->state, cloud);
    }
}

/* from m727DLL/game:fn_1_A50 */
void fn_1_D654(void *obj) { }

void fn_1_D658(M732_CLOUD *cloud)
{
    cloud->angle = cloud->angle + 0.5;
    if (cloud->angle >= 360.0f) {
        cloud->angle -= 360.0f;
    }
    cloud->pos.y = 100.0 * (5.0 * sin((3.141592653589793 * cloud->angle) / 180.0));
    fn_1_2205C(&cloud->model, &cloud->pos);
    fn_1_220EC(&cloud->model, &cloud->rot);
}

/* A model that circles high up. */
M732_CLOUD *fn_1_D738(M732_CLOUD *cloud, u32 dataNum)
{
    fn_1_21A90(&cloud->model, dataNum);
    fn_1_1DDC0(&cloud->listener, 6);
    cloud->vtbl = lbl_1_data_6A8;
    cloud->listener.vtbl = lbl_1_data_6A8 + 2;
    cloud->angle = fn_1_26628(360.0f);
    cloud->pos.x = 0.0f;
    cloud->pos.y = 0.0f;
    cloud->pos.z = 0.0f;
    cloud->rot.x = 0.0f;
    cloud->rot.y = 0.0f;
    cloud->rot.z = 0.0f;
    cloud->pos.x = 100.0 * (5.0 * sin((3.141592653589793 * cloud->angle) / 180.0));
    cloud->pos.y = 800.0f;
    cloud->pos.z = 100.0 * cos((3.141592653589793 * cloud->angle) / 180.0) - 2000.0;
    cloud->rot.y = 90.0f + cloud->angle;
    fn_1_222D0(&cloud->model, 4);
    fn_1_2205C(&cloud->model, &cloud->pos);
    fn_1_220EC(&cloud->model, &cloud->rot);
    fn_1_21F3C(&cloud->model, 0x40000001);
    M732_SETSTATE(cloud, lbl_1_data_69C);
    return cloud;
}

M732_CLOUD *fn_1_D944(M732_CLOUD *cloud, s16 del)
{
    if (cloud) {
        cloud->vtbl = lbl_1_data_6A8;
        cloud->listener.vtbl = lbl_1_data_6A8 + 2;
        fn_1_1DE9C(&cloud->listener, 0);
        if (cloud) {
            if (cloud) {
                fn_1_21EF4(&cloud->model, -1);
            }
        }
        if (del > 0) {
            fn_1_12FB0(cloud);
        }
    }
    return cloud;
}

/* from m716DLL/game:fn_1_3E64 */
void fn_1_D9D4(M732_CLOUD *cloud)
{
    if (fn_1_12D68(&cloud->state)) {
        M732_CALLPTMF1(cloud->state, cloud);
    }
}

/* from m727DLL/game:fn_1_A50 */
void fn_1_DA1C(void *obj) { }

void fn_1_DA20(M732_CLOUD *cloud)
{
    cloud->angle = cloud->angle + 0.5;
    if (cloud->angle >= 360.0f) {
        cloud->angle -= 360.0f;
    }
    cloud->pos.x = 100.0 * (5.0 * sin((3.141592653589793 * cloud->angle) / 180.0));
    cloud->pos.z = 100.0 * cos((3.141592653589793 * cloud->angle) / 180.0) - 2000.0;
    cloud->rot.y = 90.0f + cloud->angle;
    fn_1_2205C(&cloud->model, &cloud->pos);
    fn_1_220EC(&cloud->model, &cloud->rot);
}

/* from m727DLL/game:fn_1_12CC */
asm void fn_1_DB68(void)
{
    nofralloc
    subi r3, r3, 0x4
    b fn_1_D60C
}

/* from m727DLL/game:fn_1_12CC */
asm void fn_1_DB70(void)
{
    nofralloc
    subi r3, r3, 0x4
    b fn_1_D57C
}

/* from m727DLL/game:fn_1_12CC */
asm void fn_1_DB78(void)
{
    nofralloc
    subi r3, r3, 0x4
    b fn_1_D9D4
}

/* from m727DLL/game:fn_1_12CC */
asm void fn_1_DB80(void)
{
    nofralloc
    subi r3, r3, 0x4
    b fn_1_D944
}

/* from m727DLL/game:fn_1_9514 */
void fn_1_DB88(s32 *order, s32 num)
{
    M732_GroupOrder(order, num);
}

/* from m727DLL/game:fn_1_95C8 */
void fn_1_DC3C(s32 *out)
{
    s32 order[4];
    s32 i;

    M732_GroupOrder(order, 4);
    for (i = 0; i < 2; i++) {
        out[i] = order[i];
    }
}

/* from m727DLL/game:fn_1_95C8 */
void fn_1_DD18(s32 *out)
{
    s32 order[4];
    s32 i;

    M732_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

/* from m727DLL/game:fn_1_95C8 */
void fn_1_DDF4(s32 *out)
{
    s32 order[4];
    s32 i;

    M732_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

/* from m727DLL/game:fn_1_985C */
void fn_1_DED0(s32 *order)
{
    M732_GroupOrder(order, 8);
}

/* from m727DLL/game:fn_1_9918 */
void fn_1_DF8C(s32 *first, s32 *last)
{
    s32 num;
    s32 *a;
    s32 *b;
    s32 *c;
    s32 *mid;
    s32 tmp;
    M732_PIVOT pred;

    for (;;) {
        num = last - first;
        if (num <= 1) {
            return;
        }
        if (num <= 20) {
            fn_1_E9F4(first, last);
            return;
        }
        if (!lbl_1_bss_7C) {
            lbl_1_bss_78 = -4;
            lbl_1_bss_7C = 1;
        }
        a = first + (num / 4 + lbl_1_bss_78 % 5);
        if (++lbl_1_bss_78 >= 5) {
            lbl_1_bss_78 = -4;
        }
        b = first + (num * 3 / 4 + lbl_1_bss_78 % 5);
        if (++lbl_1_bss_78 >= 5) {
            lbl_1_bss_78 = -4;
        }
        c = last - 1;
        fn_1_E1F0(a, b, c);
        pred.pivot = c;
        mid = fn_1_E2E0(first, c, &pred);
        if (mid == first) {
            tmp = *mid;
            *mid = *c;
            *c = tmp;
            mid++;
            pred.pivot = first;
            first = fn_1_E60C(mid, last, &pred);
            continue;
        }
        if (mid - first < last - mid) {
            fn_1_DF8C(first, mid);
            first = mid;
        }
        else {
            fn_1_DF8C(mid, last);
            last = mid;
        }
    }
}

/* from m727DLL/game:fn_1_9B7C */
void fn_1_E1F0(s32 *a, s32 *b, s32 *c)
{
    u8 aLeC = *a <= *c;
    u8 cLeB = *c <= *b;
    s32 tmp;

    if (aLeC && cLeB) {
        return;
    }
    if (!aLeC && !cLeB) {
        tmp = *a;
        *a = *b;
        *b = tmp;
        return;
    }
    if (*b < *a) {
        tmp = *a;
        *a = *b;
        *b = tmp;
    }
    if (aLeC) {
        tmp = *b;
        *b = *c;
        *c = tmp;
    }
    else {
        tmp = *a;
        *a = *c;
        *c = tmp;
    }
}

/* from m727DLL/game:fn_1_9C6C */
s32 *fn_1_E2E0(s32 *first, s32 *last, M732_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M732_LESS(*first, pred);
    last--;
    outLast = !M732_LESS(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M732_LESS(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M732_LESS(*first, pred)) {
                first++;
            }
            if (first == last) {
                return first;
            }
            last--;
        }
        tmp = *first;
        *first = *last;
        *last = tmp;
    }
    j = last;
    i = first + 1;
    for (;;) {
        while (M732_LESS(*i, pred)) {
            i++;
        }
        while (!M732_LESS(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

/* from m727DLL/game:fn_1_9F98 */
s32 *fn_1_E60C(s32 *first, s32 *last, M732_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M732_NOTGREATER(*first, pred);
    last--;
    outLast = !M732_NOTGREATER(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M732_NOTGREATER(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M732_NOTGREATER(*first, pred)) {
                first++;
            }
            if (first == last) {
                return first;
            }
            last--;
        }
        tmp = *first;
        *first = *last;
        *last = tmp;
    }
    j = last;
    i = first + 1;
    for (;;) {
        while (M732_NOTGREATER(*i, pred)) {
            i++;
        }
        while (!M732_NOTGREATER(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

/* from m727DLL/game:fn_1_A380 */
void fn_1_E9F4(s32 *first, s32 *last)
{
    s32 *end;
    s32 *it;
    s32 *min;
    s32 tmp;

    if (first == last) {
        return;
    }
    for (end = last - 1; first < end; first++) {
        min = first;
        if (first != last) {
            for (it = first + 1; it != last; it++) {
                if (*it < *min) {
                    min = it;
                }
            }
        }
        if (min != first) {
            tmp = *min;
            *min = *first;
            *first = tmp;
        }
    }
}

/* ---- data ---- */
M732_PTMF lbl_1_data_0 = { 0, -1, fn_1_1838 };
M732_PTMF lbl_1_data_C = { 0, -1, fn_1_187C };
M732_PTMF lbl_1_data_18 = { 0, -1, fn_1_18E8 };
M732_PTMF lbl_1_data_24 = { 0, -1, fn_1_1960 };
M732_PTMF lbl_1_data_30 = { 0, -1, fn_1_CB4 };
M732_PTMF lbl_1_data_3C = { 0, -1, fn_1_1358 };
M732_PTMF lbl_1_data_48 = { 0, -1, fn_1_1358 };
M732_PTMF lbl_1_data_54 = { 0, -1, fn_1_CB4 };
M732_PTMF lbl_1_data_60 = { 0, -1, fn_1_16C8 };
M732_PTMF lbl_1_data_6C = { 0, -1, fn_1_1358 };
float lbl_1_data_78 = 12.0f;
M732_PTMF lbl_1_data_7C = { 0, -1, fn_1_CB4 };
M732_PTMF lbl_1_data_88 = { 0, -1, fn_1_CB8 };
M732_PTMF lbl_1_data_94 = { 0, -1, fn_1_F24 };
M732_PTMF lbl_1_data_A0 = { 0, -1, fn_1_14C4 };
void *lbl_1_data_AC[4] = { NULL, NULL, fn_1_810, fn_1_C34 };
char lbl_1_data_BC[] = "vector::at index out of range";
char lbl_1_data_DA[] = "vector::insert length error\n";
char lbl_1_data_F7[] = "Memory allocation failure";
void *lbl_1_data_114[4] = { NULL, NULL, fn_1_20C8, fn_1_22B8 };
void *lbl_1_data_124[5] = { NULL, NULL, fn_1_2260, NULL, NULL };
M732_PTMF lbl_1_data_138 = { 0, -1, fn_1_3B34 };
M732_PTMF lbl_1_data_144 = { 0, -1, fn_1_3B78 };
M732_PTMF lbl_1_data_150 = { 0, -1, fn_1_2ED8 };
M732_PTMF lbl_1_data_15C = { 0, -1, fn_1_2EDC };
M732_PTMF lbl_1_data_168 = { 0, -1, fn_1_2ED8 };
M732_PTMF lbl_1_data_174 = { 0, -1, fn_1_3FC4 };
M732_PTMF lbl_1_data_180 = { 0, -1, fn_1_40AC };
M732_PTMF lbl_1_data_18C = { 0, -1, fn_1_3E54 };
M732_PTMF lbl_1_data_198 = { 0, -1, fn_1_3E58 };
M732_PTMF lbl_1_data_1A4 = { 0, -1, fn_1_3E54 };
void *lbl_1_data_1B0[4] = { NULL, NULL, fn_1_3D8C, fn_1_3E04 };
void *lbl_1_data_1C0[5] = { NULL, NULL, fn_1_2DD4, fn_1_2E58, fn_1_40F0 };
void *lbl_1_data_1D4[5] = { NULL, NULL, fn_1_40F4, fn_1_2910, fn_1_40F0 };
void *lbl_1_data_1E8[4] = { NULL, NULL, fn_1_416C, fn_1_25DC };
void *lbl_1_data_1F8[5] = { NULL, NULL, fn_1_24E0, NULL, fn_1_40F0 };
void *lbl_1_data_20C[4] = { NULL, NULL, fn_1_23B4, NULL };
void *lbl_1_data_21C[4] = { NULL, NULL, fn_1_4338, fn_1_4410 };
void *lbl_1_data_22C[5] = { NULL, NULL, fn_1_43A4, fn_1_445C, NULL };
void *lbl_1_data_240[4] = { NULL, NULL, fn_1_46DC, fn_1_4BBC };
char lbl_1_data_250[] = "vector::insert length error\n";
char lbl_1_data_26D[] = "Memory allocation failure";
void *lbl_1_data_288[12] = { NULL, NULL, fn_1_5288, fn_1_536C, fn_1_5474, fn_1_58C4, NULL, NULL, fn_1_5A34, fn_1_5A2C, fn_1_54B0, NULL };
void *lbl_1_data_2B8[4] = { NULL, NULL, fn_1_5D34, fn_1_5E44 };
char lbl_1_data_2C8[] = "vector::at index out of range";
char lbl_1_data_2E6[] = "vector::insert length error\n";
char lbl_1_data_303[] = "Memory allocation failure";
u32 lbl_1_data_320 = 0x0;
M732_PTMF lbl_1_data_324 = { 0, -1, fn_1_7384 };
M732_PTMF lbl_1_data_330 = { 0, -1, fn_1_7384 };
M732_PTMF lbl_1_data_33C = { 0, -1, fn_1_7384 };
M732_PTMF lbl_1_data_348 = { 0, -1, fn_1_7388 };
M732_PTMF lbl_1_data_354 = { 0, -1, fn_1_7684 };
M732_PTMF lbl_1_data_360 = { 0, -1, fn_1_8DB4 };
M732_PTMF lbl_1_data_36C = { 0, -1, fn_1_8FCC };
M732_PTMF lbl_1_data_378 = { 0, -1, fn_1_8FD8 };
void *lbl_1_data_384[4] = { NULL, NULL, fn_1_81B4, fn_1_82B0 };
void *lbl_1_data_394[9] = { NULL, NULL, fn_1_66B8, fn_1_675C, NULL, NULL, fn_1_9448, fn_1_9440, fn_1_684C };
void *lbl_1_data_3B8[8] = { NULL, NULL, fn_1_8FF4, NULL, NULL, NULL, fn_1_9438, NULL };
char lbl_1_data_3D8[] = "vector::insert length error\n";
char lbl_1_data_3F5[] = "Memory allocation failure";
void *lbl_1_data_410[4] = { NULL, NULL, fn_1_9274, fn_1_93EC };
M732_PTMF lbl_1_data_420 = { 0, -1, fn_1_98CC };
M732_PTMF lbl_1_data_42C = { 0, -1, fn_1_98A0 };
M732_PTMF lbl_1_data_438 = { 0, -1, fn_1_98A4 };
void *lbl_1_data_444[4] = { NULL, NULL, fn_1_9CC8, fn_1_9848 };
char lbl_1_data_454[] = "vector::at index out of range";
void *lbl_1_data_474[5] = { NULL, NULL, fn_1_9EA8, fn_1_9E5C, NULL };
M732_PTMF lbl_1_data_488 = { 0, -1, fn_1_A540 };
M732_PTMF lbl_1_data_494 = { 0, -1, fn_1_A5E0 };
M732_PTMF lbl_1_data_4A0 = { 0, -1, fn_1_A608 };
M732_PTMF lbl_1_data_4AC = { 0, -1, fn_1_A538 };
void *lbl_1_data_4B8[4] = { NULL, NULL, fn_1_A308, fn_1_A4CC };
char lbl_1_data_4C8[] = "vector::insert length error\n";
char lbl_1_data_4E5[] = "Memory allocation failure";
void *lbl_1_data_500[4] = { NULL, NULL, fn_1_A628, fn_1_A7A0 };
M732_PTMF lbl_1_data_510 = { 0, -1, fn_1_B294 };
M732_PTMF lbl_1_data_51C = { 0, -1, fn_1_B308 };
M732_PTMF lbl_1_data_528 = { 0, -1, fn_1_B34C };
M732_PTMF lbl_1_data_534 = { 0, -1, fn_1_B560 };
M732_PTMF lbl_1_data_540 = { 0, -1, fn_1_AE78 };
M732_PTMF lbl_1_data_54C = { 0, -1, fn_1_AE78 };
M732_PTMF lbl_1_data_558 = { 0, -1, fn_1_AE7C };
M732_PTMF lbl_1_data_564 = { 0, -1, fn_1_AF9C };
M732_PTMF lbl_1_data_570 = { 0, -1, fn_1_AE78 };
M732_PTMF lbl_1_data_57C = { 0, -1, fn_1_B0F4 };
M732_PTMF lbl_1_data_588 = { 0, -1, fn_1_B0F4 };
void *lbl_1_data_594[4] = { NULL, NULL, fn_1_ACD4, fn_1_ADE0 };
void *lbl_1_data_5A4[5] = { NULL, NULL, fn_1_B814, fn_1_B880, NULL };
M732_PTMF lbl_1_data_5B8 = { 0, -1, fn_1_CA14 };
M732_PTMF lbl_1_data_5C4 = { 0, -1, fn_1_CA58 };
M732_PTMF lbl_1_data_5D0 = { 0, -1, fn_1_CA9C };
M732_PTMF lbl_1_data_5DC = { 0, -1, fn_1_CAA8 };
M732_PTMF lbl_1_data_5E8 = { 0, -1, fn_1_CB40 };
M732_PTMF lbl_1_data_5F4 = { 0, -1, fn_1_CC28 };
M732_PTMF lbl_1_data_600 = { 0, -1, fn_1_C5A8 };
M732_PTMF lbl_1_data_60C = { 0, -1, fn_1_C5A8 };
M732_PTMF lbl_1_data_618 = { 0, -1, fn_1_C8DC };
M732_PTMF lbl_1_data_624 = { 0, -1, fn_1_C8DC };
float lbl_1_data_630 = 12.0f;
M732_PTMF lbl_1_data_634 = { 0, -1, fn_1_C5A8 };
M732_PTMF lbl_1_data_640 = { 0, -1, fn_1_C5AC };
M732_PTMF lbl_1_data_64C = { 0, -1, fn_1_C638 };
M732_PTMF lbl_1_data_658 = { 0, -1, fn_1_C6E8 };
M732_PTMF lbl_1_data_664 = { 0, -1, fn_1_C830 };
void *lbl_1_data_670[4] = { NULL, NULL, fn_1_C1E0, fn_1_C364 };
void *lbl_1_data_680[4] = { NULL, NULL, fn_1_D220, fn_1_D28C };
M732_PTMF lbl_1_data_690 = { 0, -1, fn_1_D658 };
M732_PTMF lbl_1_data_69C = { 0, -1, fn_1_DA20 };
void *lbl_1_data_6A8[8] = { NULL, NULL, NULL, NULL, fn_1_DB80, fn_1_DB78, fn_1_D9D4, fn_1_D944 };
void *lbl_1_data_6C8[8] = { NULL, NULL, NULL, NULL, fn_1_DB70, fn_1_DB68, fn_1_D60C, fn_1_D57C };

/* ---- rodata ---- */
const HuVecF lbl_1_rodata_88 = { 0.0f, 40.0f, 70.0f };
const HuVecF lbl_1_rodata_94 = { 60.000004f, 150.0f, 0.0f };
const s32 lbl_1_rodata_148[4] = { 480, 360, 300, 228 };
const s32 lbl_1_rodata_158[4] = { 300, 240, 210, 60 };
const HuVecF lbl_1_rodata_170 = { 0.0f, 4500.0f, 0.1f };
const HuVecF lbl_1_rodata_17C = { 0.0f, 0.0f, 0.0f };
const GXColor lbl_1_rodata_188 = { 0xFF, 0xFF, 0xFF, 0xFF };
const GXColor lbl_1_rodata_208 = { 0xFF, 0xFF, 0xFF, 0x00 };
const s32 lbl_1_rodata_270 = 0x100000; /* heap size */
const M732_WORDS lbl_1_rodata_2C8 = { "/mic/ctx/m732_words" };
const s32 lbl_1_rodata_2F0[2] = { 0x5F7, 0x5F8 };
const s16 lbl_1_rodata_2F8 = 0;
const HuVecF lbl_1_rodata_314 = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_320 = { 0.0f, 0.0f, 0.0f };
const u32 lbl_1_rodata_330[5] = { 0xB00000, 0xB00001, 0xAA007B, 0xB0001F, 0xAA0031 };
const float lbl_1_rodata_344[15] = { -40.0f, -25.0f, -5.0f, -45.0f, -45.0f, -5.0f, 5.0f, -75.0f, -75.0f, -75.0f, -35.0f, -65.0f, -35.0f, -35.0f, -35.0f };
const HuVecF lbl_1_rodata_380 = { 0.0f, 30.0f, 30.0f };
const HuVecF lbl_1_rodata_38C = { 0.0f, 0.0f, 50.0f };
const HuVecF lbl_1_rodata_3B0 = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_3BC = { 0.0f, 30.0f, 30.0f };
const HuVecF lbl_1_rodata_3C8 = { 0.0f, 0.0f, 50.0f };

/* ---- bss ---- */
s32 lbl_1_bss_0;
float lbl_1_bss_4;
float lbl_1_bss_8;
M732_STAGE *lbl_1_bss_10;
M732_BLOCKS *lbl_1_bss_14;
M732_ROSTER *lbl_1_bss_18;
u32 lbl_1_bss_1C;
u32 lbl_1_bss_20[2];
M732_FLOOR *lbl_1_bss_28;
M732_FACTORY *lbl_1_bss_30;
s32 lbl_1_bss_38;
float lbl_1_bss_3C;
float lbl_1_bss_40;
float lbl_1_bss_44;
s8 lbl_1_bss_48;
M732_MIC *lbl_1_bss_4C;
s8 lbl_1_bss_50;
s32 lbl_1_bss_58;
float lbl_1_bss_5C;
float lbl_1_bss_60;
s32 lbl_1_bss_68;
float lbl_1_bss_6C;
float lbl_1_bss_70;
s32 lbl_1_bss_78;
s8 lbl_1_bss_7C;

/* The static initialisers of the game's files. */
__declspec(section ".ctors") static void (*const lbl_1_ctors[])(void) = { fn_1_2304, fn_1_59AC, fn_1_94A8, fn_1_D2D8 };
