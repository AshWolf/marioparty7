#include "REL/m726DLL.h"
#include "REL/m726DLL_vec.h"
#include "game/mg/score.h"

/* m726: game.c. */


void __construct_array(void *block, void *ctor, void *dtor, u32 size, u32 num);
void __destroy_arr(void *block, void *dtor, u32 size, u32 num);
static inline void *M726_VecData(M726_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M726_VecFree(M726_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_16F68(data);
}

static inline void M726_VecInit(M726_VECTOR *vec)
{
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
}

static inline float M726_Clamp(float v, float max)
{
    float r;
    if (fabs(v) > max) {
        r = max * (v / fabs(v));
    }
    else {
        r = v;
    }
    return r;
}

#define M726_CALLPTMF(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M726_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M726_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))
#define M726_SETSTATE(obj, lbl)      \
    {                                \
        M726_PTMF next = lbl;        \
        (obj)->state = next;         \
    }

#define M726_SETMOVE(obj, lbl)       \
    {                                \
        M726_PTMF next = lbl;        \
        (obj)->move = next;          \
    }

/* ---- types ---- */

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M726_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M726_PTMF;

/* A handler that calls a member function on an object (registered with an event dispatcher). */
typedef struct M726_PTMFHANDLER_s {
    void **vtbl; /* 0x00 */
    M726_PTMF ptmf; /* 0x04 */
    void *obj; /* 0x10 */
} M726_PTMFHANDLER;

typedef struct M726_BOUND_s {
    M726_PTMF ptmf;
    void *obj;
} M726_BOUND;

extern void *lbl_1_data_188[];
extern void *lbl_1_data_160[];
extern void *lbl_1_data_174[];
extern void *lbl_1_data_14C[];

/* What a controller reads each frame. */
typedef struct M726_PADIN_s {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float mag; /* 0x08 */
    u32 btnDown; /* 0x0C */
    u32 btn; /* 0x10 */
} M726_PADIN;

struct M726_GPLAYER_s;

/* A controller: fills in its reading each frame (vtbl[3]). */
typedef struct M726_CTRL_s {
    void **vtbl; /* 0x00 */
    M726_PADIN in; /* 0x04 */
    u32 unk18; /* 0x18 */
    struct M726_GPLAYER_s *player; /* 0x1C */
    M726_COMPAD pad; /* 0x20 */
} M726_CTRL;

/* The pad controller (0x48). */
typedef struct M726_PADCTRL_s {
    M726_CTRL base; /* 0x00 */
    s32 padNo; /* 0x44 */
} M726_PADCTRL;

/* The computer controller for a walker (0xB8, vtbl lbl_1_data_160). */
typedef struct M726_COMCTRL_s {
    M726_CTRL base; /* 0x00 */
    s32 dif; /* 0x44 */
    HuVecF pos; /* 0x48 */
    HuVecF goal; /* 0x54 */
    HuVecF moveDir; /* 0x60 */
    HuVecF dir; /* 0x6C */
    float speed; /* 0x78 */
    float range; /* 0x7C */
    float unk80; /* 0x80 */
    s32 step; /* 0x84 */
    s32 target; /* 0x88 */
    s32 last; /* 0x8C */
    float wait; /* 0x90 */
    u8 busy; /* 0x94 */
    M726_EVDISPATCH disp; /* 0x98 */
    M726_PTMF state; /* 0xA0 */
    M726_PTMF move; /* 0xAC */
} M726_COMCTRL;

/* The computer controller for the other role (0xE8, vtbl lbl_1_data_14C). */
typedef struct M726_COMCTRL2_s {
    M726_CTRL base; /* 0x00 */
    s32 dif; /* 0x44 */
    HuVecF pos; /* 0x48 */
    HuVecF goal; /* 0x54 */
    HuVecF moveDir; /* 0x60 */
    HuVecF home; /* 0x6C: its spot on the board */
    HuVecF away; /* 0x78: from the spot to the player */
    HuVecF dest; /* 0x84: the node it picked */
    HuVecF via; /* 0x90: the neighbouring node on the way */
    float speed; /* 0x9C */
    float range; /* 0xA0 */
    s32 spot; /* 0xA4 */
    float wait; /* 0xA8 */
    u8 hasVia; /* 0xAC */
    float wanderWait; /* 0xB0 */
    u8 wander; /* 0xB4 */
    s32 unkB8; /* 0xB8 */
    u8 first; /* 0xBC: the first pick goes to a side node */
    s32 wanderTime; /* 0xC0 */
    s32 lastNode; /* 0xC4 */
    M726_EVDISPATCH disp; /* 0xC8 */
    M726_PTMF state; /* 0xD0 */
    M726_PTMF move; /* 0xDC */
} M726_COMCTRL2;

/* A flash shown over a player (0x48, vtbl lbl_1_data_228, hook vtbl at 0x14): grows in,
   holds 24 frames, then shrinks away. */
typedef struct M726_EFFECT_s {
    M726_LISTENER listener; /* 0x00 */
    M726_HOOKOBJ hook; /* 0x10 */
    ANIMDATA *anim; /* 0x18 */
    HuVecF pos; /* 0x1C */
    HuVecF rot; /* 0x28 */
    float scale; /* 0x34 */
    u8 active; /* 0x38 */
    float time; /* 0x3C */
    s32 phase; /* 0x40 */
    float lift; /* 0x44 */
} M726_EFFECT;

/* A chaser (0xD0; event id 2, vtbl lbl_1_data_384 at 0xB8): one of three, numbered 1 to 3. */
typedef struct M726_CHASER_s {
    M726_MOTMODEL mm; /* 0x00 */
    M726_LISTENER listener; /* 0x10 */
    HuVecF pos; /* 0x20 */
    HuVecF vel; /* 0x2C */
    HuVecF rot; /* 0x38 */
    HuVecF rot2; /* 0x44 */
    float f50; /* 0x50 */
    float f54; /* 0x54 */
    float f58; /* 0x58 */
    float f5C; /* 0x5C */
    float f60; /* 0x60 */
    s32 s64; /* 0x64 */
    HuVecF v68; /* 0x68 */
    HuVecF v74; /* 0x74 */
    HuVecF v80; /* 0x80 */
    HuVecF v8C; /* 0x8C */
    s32 no; /* 0x98 */
    s32 s9C; /* 0x9C */
    s32 motion; /* 0xA0 */
    u8 bA4; /* 0xA4 */
    s16 light; /* 0xA6 */
    float fA8; /* 0xA8 */
    float fAC; /* 0xAC */
    float fB0; /* 0xB0 */
    float fB4; /* 0xB4 */
    void **vtbl; /* 0xB8 */
    M726_EVDISPATCH disp; /* 0xBC */
    M726_PTMF state; /* 0xC4 */
} M726_CHASER;

/* The board (0xB0; event id 4, lbl_1_bss_0): the four players with their start spots,
   headings and roles, and the chasers' places. */
typedef struct M726_BOARD_s {
    M726_LISTENER listener; /* 0x00 */
    M726_VECTOR players; /* 0x10: vector<M726_GPLAYER *> */
    HuVecF spots[4]; /* 0x1C */
    float rotY[4]; /* 0x4C */
    s32 roles[4]; /* 0x5C */
    u8 present[4]; /* 0x6C */
    M726_VECTOR chasers; /* 0x70 */
    HuVecF chPos[3]; /* 0x7C */
    u8 chActive[4]; /* 0xA0 */
    s32 chEntry[3]; /* 0xA4 */
} M726_BOARD;

extern M726_BOARD *lbl_1_bss_0;

/* A point of the spotlight's path (0x18). */
typedef struct M726_PATHPT_s {
    HuVecF pos; /* 0x00 */
    HuVecF base; /* 0x0C */
} M726_PATHPT;

/* The spotlight (0x80, lbl_1_bss_10; vtbl lbl_1_data_49C, hook vtbl at 0x14): a point light
   that follows a loop of 17 points. */
typedef struct M726_SPOT_s {
    M726_LISTENER listener; /* 0x00 */
    M726_HOOKOBJ hook; /* 0x10 */
    s16 light; /* 0x18 */
    HuVecF pos; /* 0x1C */
    float f28; /* 0x28 */
    float f2C; /* 0x2C */
    float f30; /* 0x30 */
    s32 s34; /* 0x34 */
    s32 s38; /* 0x38 */
    u8 pad3C[4];
    u8 b40; /* 0x40 */
    ANIMDATA *anim; /* 0x44 */
    HuVecF v48; /* 0x48 */
    u8 b54; /* 0x54 */
    M726_VECTOR path; /* 0x58: vector<M726_PATHPT> */
    M726_PTMF state; /* 0x64 */
    M726_EVDISPATCH disp; /* 0x70 */
    M726_EVDISPATCH disp2; /* 0x78 */
} M726_SPOT;

/* The lamp (0x3C, vtbl lbl_1_data_48C): a point light over the board that fades. */
typedef struct M726_LAMP_s {
    M726_LISTENER listener; /* 0x00 */
    s16 light; /* 0x10 */
    HuVecF pos; /* 0x14 */
    float power; /* 0x20 */
    s32 time; /* 0x24 */
    M726_PTMF state; /* 0x28 */
    M726_EVDISPATCH disp; /* 0x34 */
} M726_LAMP;

/* The camera place the stage keeps (0x50). */
typedef struct M726_STAGECAM_s {
    M726_CAMERA cam; /* 0x00 */
    HuVecF basePos; /* 0x24 */
    HuVecF baseTarget; /* 0x30 */
    u8 pad3C[0x10];
    u8 moved; /* 0x4C */
    u8 pad4D[3];
} M726_STAGECAM;

/* The stage camera (0xF4; event id 4, vtbl lbl_1_data_55C): plays the intro camera motion,
   then holds its last place. */
typedef struct M726_STAGE_s {
    M726_LISTENER listener; /* 0x00 */
    s32 motId; /* 0x10 */
    s32 camModel; /* 0x14 */
    M726_STAGECAM sc; /* 0x18 */
    M726_STAGECAM sc2; /* 0x68 */
    M726_DEBUGCAM dbg; /* 0xB8 */
    M726_EVDISPATCH disp; /* 0xE0 */
    M726_PTMF state; /* 0xE8 */
} M726_STAGE;

/* The fanfare (0x2C; vtbl lbl_1_data_580 at 0x28, listener at 4): plays two sounds early in
   the game. */
typedef struct M726_FANFARE_s {
    M726_MODEL model; /* 0x00 */
    u8 pad2[2];
    M726_LISTENER listener; /* 0x04 */
    HuVecF pos; /* 0x14 */
    s32 time; /* 0x20 */
    u8 played1; /* 0x24 */
    u8 played2; /* 0x25 */
    u8 pad26[2];
    void **vtbl; /* 0x28 */
} M726_FANFARE;

/* A placed model (0x10). */
typedef struct M726_PROP_s {
    M726_MODEL model; /* 0x00 */
    u8 pad2[2];
    HuVecF pos; /* 0x04 */
} M726_PROP;

typedef struct M726_MOTTBL_s {
    u32 mot[17];
} M726_MOTTBL;

/* The players' entry path (4; bss_8): a motion model with one object per player. */
typedef struct M726_PATH_s {
    M726_MODEL *model; /* 0x00 */
} M726_PATH;

/* A player (0x9C; event id 1, vtbl lbl_1_data_68C). role 0 is the one being chased. */
typedef struct M726_GPLAYER_s {
    M726_LISTENER listener; /* 0x00 */
    s16 model; /* 0x10 */
    s16 charNo; /* 0x12 */
    s32 playerNo; /* 0x14 */
    s32 role; /* 0x18 */
    s32 target; /* 0x1C */
    u8 caught; /* 0x20 */
    u8 pad21[3];
    MGPLAYER *actor; /* 0x24 */
    M726_CTRL *ctrl; /* 0x28 */
    HuVecF pos; /* 0x2C */
    HuVecF rot; /* 0x38 */
    u8 active; /* 0x44 */
    u8 pad45[3];
    s32 unk48; /* 0x48 */
    s32 unk4C; /* 0x4C */
    s32 unk50; /* 0x50 */
    s32 wait; /* 0x54 */
    M726_MODEL *prop; /* 0x58 */
    HuVecF propPos; /* 0x5C */
    u8 hasProp; /* 0x68 */
    u8 unk69; /* 0x69 */
    u8 pad6A[2];
    float unk6C; /* 0x6C */
    s32 unk70; /* 0x70 */
    M726_EFFECT *effect; /* 0x74 */
    M726_EVDISPATCH disp; /* 0x78 */
    M726_PTMF state; /* 0x80 */
    s32 motNo; /* 0x8C */
    M726_VECTOR mots; /* 0x90 */
} M726_GPLAYER;

s16 *fn_1_F830(M726_VECTOR *vec, u32 i);





/* The heat haze (event id 3, vtbl lbl_1_data_740): copies the screen and draws it back
   through a scrolling warp texture. */
typedef struct M726_HAZE_s {
    M726_LISTENER listener; /* 0x00 */
    M726_MODEL model; /* 0x10 */
    u8 pad12[2];
    GXTexObj texObj; /* 0x14 */
    u8 pad34[0xC];
    u8 tex[640 * 480 * 2]; /* 0x40 */
    ANIMDATA *anim; /* 0x96040 */
    ANIMDATA *warp; /* 0x96044 */
    float scrollX; /* 0x96048 */
    float scrollY; /* 0x9604C */
    float scrollZ; /* 0x96050 */
    float time; /* 0x96054 */
} M726_HAZE;

/* A steam emitter (0x20; event id 3, vtbl lbl_1_data_730): a particle model whose puffs
   rise, drift and fade. */
typedef struct M726_STEAM_s {
    M726_LISTENER listener; /* 0x00 */
    s16 model; /* 0x10 */
    u8 pad12[6];
    HU3D_PARTICLE *particle; /* 0x18 */
    u8 pad1C[4];
} M726_STEAM;




/* game.cpp: owns the sprites and models the objects load. */
typedef struct M726_FACTORY_s {
    M726_EVRECV base; /* 0x00 */
    M726_MODEL *bg0; /* 0x04 */
    M726_MODEL *bg1; /* 0x08 */
    M726_VECTOR anims; /* 0x0C: vector<ANIMDATA *> */
    M726_VECTOR models; /* 0x18: vector<M726_MODEL *> */
    s16 lights[2]; /* 0x24 */
} M726_FACTORY;

typedef struct M726_WORLD_s {
    u32 events; /* 0x00: owns the event broadcaster */
    M726_GOBJMAN man; /* 0x04 */
    M726_FACTORY factory; /* 0x34 */
} M726_WORLD;

M726_PATH;

/* The minigame (0x378, vtbl lbl_1_data_2D8): a core with a thread that runs its script. */
typedef struct M726_GAME_s {
    M726_MGCORE core; /* 0x000 */
    M726_THREAD thread; /* 0x030 */
    M726_PATH *gtimer; /* 0x368 */
    M726_TIMER *timer; /* 0x36C */
    M726_WORLD *world; /* 0x370 */
    s32 unk374; /* 0x374 */
} M726_GAME;

/* bind2nd(less<s32>(), *pivot) and its negation for the partitions. */
typedef struct M726_PIVOT_s {
    u8 op;
    s32 *pivot;
} M726_PIVOT;

#define M726_LESS(x, pred) ((x) < *(pred)->pivot)
#define M726_NOTGREATER(x, pred) (!(*(pred)->pivot < (x)))
extern M726_BOARD *lbl_1_bss_0;
extern M726_GOBJMAN *lbl_1_bss_4;
extern M726_PATH *lbl_1_bss_8;
extern void *lbl_1_bss_C;
extern M726_SPOT *lbl_1_bss_10;
extern M726_FACTORY *lbl_1_bss_14;
extern s32 lbl_1_bss_18;
extern s32 lbl_1_bss_1C;
extern s32 lbl_1_bss_20;
extern float lbl_1_bss_24;
extern s8 lbl_1_bss_28;
extern M726_MGCORE *lbl_1_bss_2C;
extern s32 lbl_1_bss_30;
extern s32 lbl_1_bss_34;
extern s32 lbl_1_bss_38;
extern s32 lbl_1_bss_40;
extern s32 lbl_1_bss_44;
extern s32 lbl_1_bss_48;
extern s32 lbl_1_bss_50;
extern u8 lbl_1_bss_54;
extern const M726_PTMF lbl_1_rodata_B20; /* lib.c */
extern const HuVecF lbl_1_rodata_58[];
extern const s32 lbl_1_rodata_160[][7];
extern const s32 lbl_1_rodata_3C8[][6];
extern const float lbl_1_rodata_440[];
extern const s32 lbl_1_rodata_450[];
extern const float lbl_1_rodata_470[];
extern const float lbl_1_rodata_480[];
extern const float lbl_1_rodata_490[];
extern const HuVecF lbl_1_rodata_510;
extern const HuVecF lbl_1_rodata_560;
extern const HuVecF lbl_1_rodata_56C;
extern const GXColor lbl_1_rodata_578;
extern const s16 lbl_1_rodata_57C[];
extern const HuVecF lbl_1_rodata_580[];
extern const HuVecF lbl_1_rodata_598[];
extern const HuVecF lbl_1_rodata_5B0[];
extern const HuVecF lbl_1_rodata_5F0[];
extern const GXColor lbl_1_rodata_620;
extern const HuVecF lbl_1_rodata_624;
extern const HuVecF lbl_1_rodata_630;
extern const u32 lbl_1_rodata_678[];
extern const HuVecF lbl_1_rodata_684[];
extern const HuVecF lbl_1_rodata_708;
extern const HuVecF lbl_1_rodata_714;
extern const GXColor lbl_1_rodata_720;
extern const HuVecF lbl_1_rodata_724;
extern const HuVecF lbl_1_rodata_7F8;
extern const GXColor lbl_1_rodata_804;
extern const HuVecF lbl_1_rodata_808;
extern const HuVecF lbl_1_rodata_860;
extern const HuVecF lbl_1_rodata_86C;
extern const GXColor lbl_1_rodata_8A8;
extern const HuVecF lbl_1_rodata_8AC;
extern const M726_MOTTBL lbl_1_rodata_920;
extern const HuVecF lbl_1_rodata_A28[];
extern const GXColor lbl_1_rodata_A40;
extern const GXColor lbl_1_rodata_A44[];
extern const GXColor lbl_1_rodata_A88[];
extern M726_PTMF lbl_1_data_0;
extern M726_PTMF lbl_1_data_C;
extern M726_PTMF lbl_1_data_18;
extern M726_PTMF lbl_1_data_24;
extern M726_PTMF lbl_1_data_30;
extern M726_PTMF lbl_1_data_3C;
extern M726_PTMF lbl_1_data_48;
extern M726_PTMF lbl_1_data_54;
extern M726_PTMF lbl_1_data_60;
extern M726_PTMF lbl_1_data_6C;
extern M726_PTMF lbl_1_data_78;
extern M726_PTMF lbl_1_data_84;
extern M726_PTMF lbl_1_data_90;
extern M726_PTMF lbl_1_data_9C;
extern M726_PTMF lbl_1_data_A8;
extern M726_PTMF lbl_1_data_B4;
extern M726_PTMF lbl_1_data_C0;
extern M726_PTMF lbl_1_data_CC;
extern M726_PTMF lbl_1_data_110;
extern M726_PTMF lbl_1_data_11C;
extern M726_PTMF lbl_1_data_128;
extern M726_PTMF lbl_1_data_134;
extern M726_PTMF lbl_1_data_140;
extern void *lbl_1_data_14C[];
extern void *lbl_1_data_160[];
extern void *lbl_1_data_174[];
extern void *lbl_1_data_188[];
extern char lbl_1_data_19C[];
extern char lbl_1_data_1BA[];
extern char lbl_1_data_1D7[];
extern void *lbl_1_data_1F4[];
extern void *lbl_1_data_204[];
extern void *lbl_1_data_214[];
extern void *lbl_1_data_228[];
extern void *lbl_1_data_24C[];
extern char lbl_1_data_270[];
extern char lbl_1_data_275[];
extern char lbl_1_data_27B[];
extern void *lbl_1_data_290[];
extern void *lbl_1_data_2D8[];
extern M726_PTMF lbl_1_data_308;
extern M726_PTMF lbl_1_data_314;
extern M726_PTMF lbl_1_data_320;
extern M726_PTMF lbl_1_data_32C;
extern M726_PTMF lbl_1_data_354;
extern M726_PTMF lbl_1_data_360;
extern M726_PTMF lbl_1_data_36C;
extern M726_PTMF lbl_1_data_378;
extern void *lbl_1_data_384[];
extern void *lbl_1_data_3C4[];
extern void *lbl_1_data_3D8[];
extern M726_PTMF lbl_1_data_420;
extern M726_PTMF lbl_1_data_42C;
extern M726_PTMF lbl_1_data_438;
extern HuVecF lbl_1_data_444;
extern M726_PTMF lbl_1_data_450;
extern M726_PTMF lbl_1_data_45C;
extern M726_PTMF lbl_1_data_468;
extern M726_PTMF lbl_1_data_474;
extern M726_PTMF lbl_1_data_480;
extern void *lbl_1_data_48C[];
extern void *lbl_1_data_49C[];
extern char lbl_1_data_4C0[];
extern char lbl_1_data_4DE[];
extern char lbl_1_data_4FB[];
extern void *lbl_1_data_518[];
extern void *lbl_1_data_528[];
extern M726_PTMF lbl_1_data_538;
extern M726_PTMF lbl_1_data_544;
extern M726_PTMF lbl_1_data_550;
extern void *lbl_1_data_55C[];
extern void *lbl_1_data_56C[];
extern void *lbl_1_data_580[];
extern M726_PTMF lbl_1_data_5A0;
extern M726_PTMF lbl_1_data_5AC;
extern M726_PTMF lbl_1_data_5B8;
extern M726_PTMF lbl_1_data_5C4;
extern M726_PTMF lbl_1_data_5D0;
extern M726_PTMF lbl_1_data_5DC;
extern M726_PTMF lbl_1_data_5E8;
extern M726_PTMF lbl_1_data_5F4;
extern M726_PTMF lbl_1_data_600;
extern M726_PTMF lbl_1_data_60C;
extern M726_PTMF lbl_1_data_618;
extern M726_PTMF lbl_1_data_624;
extern M726_PTMF lbl_1_data_630;
extern M726_PTMF lbl_1_data_63C;
extern M726_PTMF lbl_1_data_648;
extern M726_PTMF lbl_1_data_654;
extern char lbl_1_data_660[];
extern char lbl_1_data_667[];
extern char lbl_1_data_66E[];
extern char lbl_1_data_675[];
extern char *lbl_1_data_67C[];
extern void *lbl_1_data_68C[];
extern char lbl_1_data_69C[];
extern char lbl_1_data_6BA[];
extern char lbl_1_data_6D7[];
extern void *lbl_1_data_6F4[];
extern float lbl_1_data_708[2][3];
extern void *lbl_1_data_720[];
extern void *lbl_1_data_730[];
extern void *lbl_1_data_740[];
u8 fn_1_0(HuVecF *v);
float fn_1_84(HuVecF *a, HuVecF *b);
float fn_1_C0(HuVecF *dir);
float fn_1_118(HuVecF *dir);
HuVecF *fn_1_21C(HuVecF *out, float *deg);
HuVecF *fn_1_3A4(HuVecF *out, float *deg);
u8 fn_1_52C(float *angle, float *target, float *speed);
void fn_1_878(M726_CTRL *ctrl);
M726_PADCTRL *fn_1_8E8(M726_PADCTRL *ctrl, M726_GPLAYER *player);
void fn_1_984(M726_PADCTRL *ctrl, M726_PADIN *input);
M726_COMCTRL *fn_1_BE8(M726_COMCTRL *ctrl, M726_GPLAYER *player, s32 dif);
M726_COMCTRL *fn_1_FC8(M726_COMCTRL *com, s16 del);
void fn_1_104C(M726_COMCTRL *ctrl, M726_PADIN *in);
void fn_1_10CC(M726_COMCTRL *ctrl);
void fn_1_10D0(M726_COMCTRL *ctrl);
HuVecF fn_1_1234(M726_COMCTRL *ctrl);
void fn_1_1304(M726_COMCTRL *ctrl);
void fn_1_1308(M726_COMCTRL *ctrl);
void fn_1_18BC(M726_COMCTRL *ctrl);
void fn_1_1A10(M726_COMCTRL *ctrl);
void fn_1_1BF0(M726_COMCTRL *ctrl);
void fn_1_1BF4(M726_COMCTRL *ctrl, M726_EVMSG *msg);
void fn_1_1E1C(M726_COMCTRL *ctrl, M726_EVMSG *msg);
M726_COMCTRL2 *fn_1_1E98(M726_COMCTRL2 *ctrl, M726_GPLAYER *player, s32 dif, s32 no);
M726_COMCTRL2 *fn_1_2308(M726_COMCTRL2 *com, s16 del);
void fn_1_238C(M726_COMCTRL2 *ctrl, M726_PADIN *in);
void fn_1_240C(M726_COMCTRL2 *ctrl);
void fn_1_2410(M726_COMCTRL2 *ctrl);
HuVecF fn_1_256C(M726_COMCTRL2 *ctrl);
void fn_1_26A8(M726_COMCTRL2 *ctrl);
s32 fn_1_26AC(s32 n);
void fn_1_26D4(M726_COMCTRL2 *ctrl, M726_EVMSG *msg);
M726_VECTOR *fn_1_2AB8(M726_VECTOR *vec, s16 del);
M726_VECTOR *fn_1_2B4C(M726_VECTOR *vec, s16 del);
void fn_1_2BD8(M726_COMCTRL2 *ctrl);
void fn_1_2CD0(M726_COMCTRL2 *ctrl);
void fn_1_30FC(M726_COMCTRL2 *ctrl);
u8 fn_1_3554(M726_COMCTRL2 *ctrl, s32 node, s32 homeNode);
u8 fn_1_38B0(M726_COMCTRL2 *ctrl, s32 node, s32 homeNode);
void fn_1_3C78(M726_COMCTRL2 *ctrl);
void fn_1_3E90(M726_COMCTRL2 *ctrl, M726_EVMSG *msg);
void fn_1_3F00(M726_COMCTRL2 *ctrl, M726_EVMSG *msg);
void fn_1_3FD4(M726_COMCTRL2 *ctrl, M726_EVMSG *msg);
s32 fn_1_4050(HuVecF *pos);
s32 fn_1_4110(HuVecF *pos, HuVecF *near);
M726_CTRL *fn_1_42C8(M726_CTRL *ctrl, s16 del);
void fn_1_432C(M726_CTRL *ctrl);
M726_PADCTRL *fn_1_4330(M726_PADCTRL *ctrl, s16 del);
M726_VECTOR *fn_1_43A8(M726_VECTOR *vec, s16 del);
s32 *fn_1_442C(M726_VECTOR *vec, u32 i);
void fn_1_44A4(M726_VECTOR *vec, u32 *pos, s32 num, u32 *value);
M726_PTMFHANDLER *fn_1_485C(M726_PTMFHANDLER *in, s16 del);
M726_PTMFHANDLER *fn_1_48C8(M726_PTMFHANDLER *in, s16 del);
void fn_1_4934(M726_EVDISPATCH *disp, M726_BOUND *bound, s32 key);
M726_EVHANDLER *fn_1_49E4(M726_EVHANDLER *in, s16 del);
void fn_1_4A3C(M726_EVDISPATCH *disp, M726_BOUND *bound, s32 key);
void fn_1_4AEC(M726_PTMFHANDLER *handler, M726_EVMSG *msg);
void fn_1_4B38(M726_PTMFHANDLER *handler, M726_EVMSG *msg);
ANIMDATA *fn_1_4B84(u32 dataNum);
M726_EFFECT *fn_1_4BD0(M726_EFFECT *effect);
M726_EFFECT *fn_1_4D3C(M726_EFFECT *dbg, s16 del);
void fn_1_4DE0(M726_EFFECT *effect);
void fn_1_4F7C(M726_EFFECT *effect, Mtx *view);
void fn_1_53C4(M726_EFFECT *effect);
M726_EFFECT *fn_1_5450(M726_EFFECT *sp, s16 del);
ANIMDATA *fn_1_54D0(u32 dataNum);
M726_FACTORY *fn_1_551C(M726_FACTORY *factory);
M726_VECTOR *fn_1_588C(M726_VECTOR *vec, s16 del);
M726_VECTOR *fn_1_5920(M726_VECTOR *vec, s16 del);
M726_VECTOR *fn_1_59AC(M726_VECTOR *vec, s16 del);
M726_VECTOR *fn_1_5A40(M726_VECTOR *vec, s16 del);
M726_FACTORY *fn_1_5ACC(M726_FACTORY *factory, s16 del);
void fn_1_5C58(M726_FACTORY *factory);
void fn_1_6448(M726_FACTORY *factory);
void fn_1_64D0(M726_FACTORY *factory);
void fn_1_656C(M726_FACTORY *factory);
void fn_1_6570(M726_FACTORY *factory);
void fn_1_6574(M726_FACTORY *factory, M726_EVMSG *msg);
void fn_1_65EC(M726_FACTORY *factory, M726_EVMSG *msg);
void fn_1_6818(M726_FACTORY *factory, M726_EVMSG *msg);
void *fn_1_681C(void *tree, s16 del);
void fn_1_6878(M726_VECTOR *vec);
M726_GAME *fn_1_6914(M726_GAME *game);
M726_GAME *fn_1_6A10(M726_GAME *game, s16 del);
void fn_1_6B0C(M726_GAME *game);
void fn_1_6BB4(M726_GAME *game);
void fn_1_6BF0(M726_GAME *game);
u8 fn_1_6E94(M726_GAME *game);
M726_VECTOR *fn_1_700C(M726_VECTOR *vec, s16 del);
M726_VECTOR *fn_1_70A0(M726_VECTOR *vec, s16 del);
void fn_1_712C(void *obj);
u8 fn_1_7130(M726_GAME *game);
s32 fn_1_7138(M726_GAME *game);
M726_WORLD **fn_1_7200(M726_WORLD **owner, s16 del);
M726_TIMER **fn_1_728C(M726_TIMER **ptr, s16 del);
M726_PATH **fn_1_72E4(M726_PATH **ptr, s16 del);
void fn_1_733C(void);
double fn_1_73BC(double sec);
s32 fn_1_73D0(s32 sec);
M726_CHASER *fn_1_73E8(M726_CHASER *ch, u32 dataNum, s32 no);
void fn_1_7A04(M726_CHASER *ch, u32 motion, u8 loop, float start);
M726_CHASER *fn_1_7A94(M726_CHASER *ch, s16 del);
void fn_1_7B3C(M726_CHASER *ch);
void fn_1_7B84(void *obj);
void fn_1_7B88(M726_CHASER *ch);
void fn_1_89BC(M726_CHASER *ch);
void fn_1_8BAC(M726_CHASER *ch, M726_EVMSG *msg);
void fn_1_90A4(M726_CHASER *ch, M726_EVMSG *msg);
void fn_1_9378(M726_EVDISPATCH *disp, M726_BOUND *bound, s32 key);
void fn_1_9428(M726_PTMFHANDLER *handler, M726_EVMSG *msg);
M726_PTMFHANDLER *fn_1_9484(M726_PTMFHANDLER *in, s16 del);
M726_BOARD *fn_1_94F0(M726_BOARD *board);
M726_VECTOR *fn_1_95A0(M726_VECTOR *vec, s16 del);
M726_VECTOR *fn_1_9634(M726_VECTOR *vec, s16 del);
M726_VECTOR *fn_1_96C0(M726_VECTOR *vec, s16 del);
M726_VECTOR *fn_1_9754(M726_VECTOR *vec, s16 del);
M726_BOARD *fn_1_97E0(M726_BOARD *obj, s16 del);
void fn_1_98F0(M726_BOARD *board);
void fn_1_9A28(M726_BOARD *board);
void fn_1_9B28(M726_BOARD *obj);
void fn_1_9B60(M726_BOARD *board);
void fn_1_9C60(M726_BOARD *board);
s32 fn_1_9D60(M726_BOARD *board, s32 role);
void *fn_1_9DA0(void *tree, s16 del);
M726_SPOT *fn_1_9DFC(M726_SPOT *spot);
M726_VECTOR *fn_1_A3FC(M726_VECTOR *vec, s16 del);
M726_VECTOR *fn_1_A45C(M726_VECTOR *vec, s16 del);
M726_SPOT *fn_1_A4B4(M726_SPOT *spot, s16 del);
void fn_1_A5C0(M726_SPOT *spot);
void fn_1_A8C8(M726_SPOT *spot, Mtx *mtx);
void fn_1_ACB4(M726_SPOT *spot, M726_EVMSG *msg);
void fn_1_ACF0(M726_SPOT *spot, M726_EVMSG *msg);
void fn_1_AD64(void *obj);
void fn_1_AD68(void *obj);
HuVecF fn_1_AD6C(M726_SPOT *spot, s32 i);
M726_LAMP *fn_1_ADFC(M726_LAMP *lamp);
M726_LAMP *fn_1_AFF4(M726_LAMP *lamp, s16 del);
void fn_1_B06C(M726_LAMP *lamp);
void fn_1_B128(void *obj);
void fn_1_B12C(M726_LAMP *lamp);
void fn_1_B1F4(M726_LAMP *lamp, M726_EVMSG *msg);
void *fn_1_B238(void *tree, s16 del);
M726_PATHPT *fn_1_B294(M726_VECTOR *vec, u32 i);
void fn_1_B30C(M726_VECTOR *vec, M726_PATHPT *pos, s32 num, M726_PATHPT *value);
M726_PATHPT *fn_1_B9B8(M726_VECTOR *vec, u32 i);
void fn_1_BA30(M726_VECTOR *vec);
M726_VECTOR *fn_1_BA8C(M726_VECTOR *vec, s16 del);
M726_PTMFHANDLER *fn_1_BB30(M726_PTMFHANDLER *in, s16 del);
M726_PTMFHANDLER *fn_1_BB9C(M726_PTMFHANDLER *in, s16 del);
void fn_1_BC08(M726_EVDISPATCH *disp, M726_BOUND *bound, s32 key);
void fn_1_BCB8(M726_EVDISPATCH *disp, M726_BOUND *bound, s32 key);
void fn_1_BD68(M726_PTMFHANDLER *handler, M726_EVMSG *msg);
void fn_1_BDB4(M726_PTMFHANDLER *handler, M726_EVMSG *msg);
void fn_1_BE68(void);
M726_STAGE *fn_1_BEE8(M726_STAGE *stage);
void fn_1_C0CC(M726_STAGE *stage);
void fn_1_C114(M726_STAGE *stage);
void fn_1_C2E0(M726_STAGE *stage);
void fn_1_C310(M726_STAGE *stage, M726_EVMSG *msg);
void fn_1_C388(M726_STAGE *stage, float rate);
M726_STAGE *fn_1_C460(M726_STAGE *stage, s16 del);
void fn_1_C4D0(M726_EVDISPATCH *disp, M726_BOUND *bound, s32 key);
M726_PTMFHANDLER *fn_1_C580(M726_PTMFHANDLER *in, s16 del);
void fn_1_C5EC(M726_PTMFHANDLER *handler, M726_EVMSG *msg);
M726_FANFARE *fn_1_C638(M726_FANFARE *ff, u32 dataNum);
M726_MODEL *fn_1_C6FC(M726_MODEL *vec, s16 del);
M726_FANFARE *fn_1_C75C(M726_FANFARE *ff, s16 del);
void fn_1_C7EC(M726_FANFARE *ff);
M726_PROP *fn_1_C8D0(M726_PROP *prop, u32 dataNum);
M726_MODEL *fn_1_C954(M726_MODEL *model, s16 del);
M726_CTRL *fn_1_C9CC(M726_GPLAYER *player, s32 playerNo);
M726_GPLAYER *fn_1_CAD4(M726_GPLAYER *player, s32 role, const HuVecF *pos, s32 playerNo);
M726_GPLAYER *fn_1_D4BC(M726_GPLAYER *player, s16 del);
void fn_1_D620(M726_GPLAYER *player);
void fn_1_D7AC(void *obj);
void fn_1_D7B0(M726_GPLAYER *player);
void fn_1_DB70(M726_GPLAYER *player);
void fn_1_DFE8(M726_GPLAYER *player);
void fn_1_E0D0(M726_GPLAYER *player);
void fn_1_E130(void *obj);
void fn_1_E134(M726_GPLAYER *player);
void fn_1_E194(M726_GPLAYER *player);
void fn_1_E2FC(M726_GPLAYER *player);
void fn_1_E3E0(M726_GPLAYER *player, u32 dataNum);
void fn_1_E454(M726_GPLAYER *player, u32 motNo, u8 loop, float shift);
void fn_1_E514(M726_GPLAYER *player);
void fn_1_E708(M726_GPLAYER *player);
void fn_1_E8F4(M726_GPLAYER *player, M726_EVMSG *msg);
void fn_1_E9F4(M726_GPLAYER *player);
void fn_1_EB80(M726_GPLAYER *player, M726_EVMSG *msg);
void fn_1_EF7C(M726_GPLAYER *player, M726_EVMSG *msg);
int fn_1_F09C(COL_NARROW_PARAM *self, COL_NARROW_PARAM *other);
void fn_1_F120(MGACTOR *actor, int param);
void fn_1_F15C(M726_GPLAYER *player, HuVecF *pos);
void fn_1_F1CC(M726_GPLAYER *player, HuVecF *pos);
void fn_1_F224(M726_GPLAYER *player);
void fn_1_F234(M726_GPLAYER *player, MGACTOR *actor);
M726_PATH *fn_1_F2B0(M726_PATH *path);
void fn_1_F390(M726_PATH *path, s16 del);
float fn_1_F42C(M726_PATH *path);
u8 fn_1_F478(M726_PATH *path, s32 no, HuVecF *pos, HuVecF *rot);
float fn_1_F558(HuVecF *p, HuVecF *a, HuVecF *b);
M726_VECTOR *fn_1_F68C(M726_VECTOR *vec, s16 del);
M726_VECTOR *fn_1_F720(M726_VECTOR *vec, s16 del);
M726_VECTOR *fn_1_F7AC(M726_VECTOR *vec, s16 del);
s16 *fn_1_F830(M726_VECTOR *vec, u32 i);
void fn_1_F8A8(M726_VECTOR *vec, s16 *pos, s32 num, s16 *value);
M726_PTMFHANDLER *fn_1_FC58(M726_PTMFHANDLER *in, s16 del);
M726_LISTENER **fn_1_FCC4(M726_LISTENER **ptr, s16 del);
M726_MODEL **fn_1_FD40(M726_MODEL **slot, s16 del);
M726_CTRL **fn_1_FDBC(M726_CTRL **ptr, s16 del);
void *fn_1_FE38(void *tree, s16 del);
void fn_1_FE94(M726_EVDISPATCH *disp, M726_BOUND *bound, s32 key);
void fn_1_FF44(M726_PTMFHANDLER *handler, M726_EVMSG *msg);
void fn_1_FF90(void);
M726_HAZE *fn_1_10010(M726_HAZE *haze, ANIMDATA *anim, ANIMDATA *warp);
void fn_1_10150(M726_HAZE *haze);
void fn_1_101C0(M726_HAZE *haze, Mtx *mtx);
void fn_1_10300(HU3D_MODEL *model, Mtx *mtx);
void fn_1_10338(M726_HAZE *haze, Mtx *mtx);
void fn_1_10A10(M726_STEAM *steam, HU3D_PARTICLE_DATA *data);
M726_STEAM *fn_1_10BC0(M726_STEAM *steam, ANIMDATA *anim, HuVecF *pos, HuVecF *rot);
M726_STEAM *fn_1_10EAC(M726_STEAM *steam, s16 del);
void fn_1_10F24(void *obj);
void fn_1_10F28(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_10F78(M726_STEAM *steam, HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_1127C(M726_STEAM *dust, HU3D_PARTICLE_DATA *data);
M726_STEAM *fn_1_1142C(M726_STEAM *dust, ANIMDATA *anim, HuVecF *pos);
M726_STEAM *fn_1_116CC(M726_STEAM *steam, s16 del);
void fn_1_11744(void *obj);
void fn_1_11748(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_11798(M726_STEAM *dust, HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M726_HAZE *fn_1_11AB8(M726_HAZE *peeker, s16 del);
void fn_1_11B40(s32 *order, s32 num);
void fn_1_11BF4(s32 *out);
void fn_1_11CD0(s32 *out);
void fn_1_11DAC(s32 *out);
void fn_1_11E88(s32 *order);
void fn_1_11F44(s32 *first, s32 *last);
void fn_1_121A8(s32 *a, s32 *b, s32 *c);
s32 *fn_1_12298(s32 *first, s32 *last, M726_PIVOT *pred);
s32 *fn_1_125C4(s32 *first, s32 *last, M726_PIVOT *pred);
void fn_1_129AC(s32 *first, s32 *last);

/* Change to motion no, unless it is already playing. */
static inline void M726_PlayerMot(M726_GPLAYER *player, u32 no, u8 loop, float shift)
{
    if (player->motNo != no) {
        s16 mot = *fn_1_F830(&player->mots, no);
        Hu3DModelAttrSet(player->model, HU3D_MOTATTR_PAUSE);
        CharMotionShiftSet(player->charNo, mot, 0.0f, shift, loop ? HU3D_MOTATTR_LOOP : 0);
        CharMotionSpeedSet(player->charNo, 1.0f);
        player->motNo = no;
    }
}

static inline s16 *M726_VecEnd16(M726_VECTOR *vec)
{
    return (s16 *)vec->data + vec->size;
}

/* The controller for a player: the pad, or a computer of the kind its role needs. */
static inline M726_CTRL *M726_CtrlCreate(M726_GPLAYER *player, s32 playerNo)
{
    if (GwPlayerConf[playerNo].type != 0) {
        if (player->role == 0) {
            M726_COMCTRL *com = fn_1_16E68(sizeof(M726_COMCTRL));
            if (com) {
                com = fn_1_BE8(com, player, GwPlayerConf[playerNo].comDif);
            }
            return (M726_CTRL *)com;
        }
        else {
            M726_COMCTRL2 *com = fn_1_16E68(sizeof(M726_COMCTRL2));
            if (com) {
                com = fn_1_1E98(com, player, GwPlayerConf[playerNo].comDif, playerNo);
            }
            return (M726_CTRL *)com;
        }
    }
    else {
        M726_PADCTRL *pad = fn_1_16E68(sizeof(M726_PADCTRL));
        if (pad) {
            pad = fn_1_8E8(pad, player);
        }
        return (M726_CTRL *)pad;
    }
}

static inline void M726_Bind(M726_EVDISPATCH *disp, M726_PTMF ptmf, void *obj, s32 key)
{
    M726_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_FE94(disp, &bound, key);
}

/* Start a puff over again. */
static inline void M726_SteamPuff(HU3D_PARTICLE_DATA *data)
{
    data->time = 0;
    data->vel.x = (1.0 / 60.0) * fn_1_28540(-20.0f, 20.0f);
    data->vel.y = (1.0 / 60.0) * -(20.0f + fn_1_28508(180.0f));
    data->vel.z = (1.0 / 60.0) * (100.0f * (0.5f + fn_1_28508(0.5f)));
    data->pos.x = 0.0f;
    data->pos.y = 0.0f;
    data->pos.z = 0.0f;
    data->scale = 100.0f * (0.2f + fn_1_28508(0.1f));
    data->zRot = 0.017453292f * fn_1_28508(360.0f);
    data->color = lbl_1_rodata_A44[fn_1_2845C() & 3];
}

/* Start a dust puff over again: it rises from a random spot within 50. */
static inline void M726_DustPuff(HU3D_PARTICLE_DATA *data)
{
    float velY;
    float z;
    float x;

    data->time = 0;
    velY = (1.0 / 60.0) * (20.0f + fn_1_28508(180.0f));
    data->vel.x = 0.0f;
    data->vel.y = velY;
    data->vel.z = 0.0f;
    z = fn_1_28540(-50.0f, 50.0f);
    x = fn_1_28540(-50.0f, 50.0f);
    data->pos.x = x;
    data->pos.y = 0.0f;
    data->pos.z = z;
    data->scale = 100.0f * (0.4f + fn_1_28508(0.2f));
    data->zRot = 0.017453292f * fn_1_28508(360.0f);
    data->color = lbl_1_rodata_A88[fn_1_2845C() & 3];
}

static inline void M726_CtrlInit(M726_CTRL *ctrl, struct M726_GPLAYER_s *player)
{
    ctrl->vtbl = lbl_1_data_188;
    ctrl->player = player;
    fn_1_17374(&ctrl->pad, 1, 0.0f);
}

/* The player numbers sorted by group (group 0 first), as order[i] = player. */
static inline void M726_GroupOrder(s32 *order, s32 num)
{
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < num; i++) {
        order[i] = i | (GwPlayerConf[i].grpNo << 16);
    }
    fn_1_11F44(order, order + num);
    for (j = 0; j < num; j++) {
        order[j] &= 7;
    }
    for (k = 0; k < num; k++) { }
}

/* vector<M726_PATHPT>::clear: destroy the points from the back (no work), size 0. */
static inline void M726_PathClear(M726_VECTOR *vec)
{
    M726_PATHPT *first = vec->data;
    M726_PATHPT *p = first + vec->size;
    M726_PATHPT *e;
    while (p > first) {
        e = --p;
    }
    vec->size = 0;
}

/* Whether a vector is (0, 0, 0). */
u8 fn_1_0(HuVecF *v)
{
    u8 zero = FALSE;
    u8 xy = FALSE;
    if (0.0f == v->x && 0.0f == v->y) {
        xy = TRUE;
    }
    if (xy && 0.0f == v->z) {
        zero = TRUE;
    }
    return zero;
}

/* The distance between two points. */
float fn_1_84(HuVecF *a, HuVecF *b)
{
    HuVecF d;
    PSVECSubtract(a, b, &d);
    return PSVECMag(&d);
}

/* from m716DLL/game:fn_1_C93C */
float fn_1_C0(HuVecF *dir)
{
    return (180.0 * atan2(dir->x, dir->z)) / 3.141592653589793;
}

/* A direction's pitch in degrees: the angle between its height and its length along the
   ground. */
float fn_1_118(HuVecF *dir)
{
    HuVecF flat;
    HuVecF t;
    float len;

    flat.x = dir->x;
    flat.y = 0.0f;
    flat.z = dir->z;
    len = PSVECMag(&flat);
    t.x = 0.0f;
    t.y = dir->y;
    t.z = len;
    return (180.0 * atan2(t.z, t.y)) / 3.141592653589793;
}

/* The unit direction on the ground for a heading in degrees (wrapped to -180..180). */
HuVecF *fn_1_21C(HuVecF *out, float *deg)
{
    float a = *deg;
    HuVecF v;
    s32 sign = 1;

    if (a < 0.0f) {
        sign *= -1;
    }
    while (fabs(a) > 180.0 || fabs(a) <= -180.0) {
        a -= 360.0f * sign;
    }
    v.x = sin(3.141592653589793 * a / 180.0);
    v.y = 0.0f;
    v.z = cos(3.141592653589793 * a / 180.0);
    PSVECNormalize(&v, &v);
    *out = v;
    return out;
}

/* The unit direction in the y-z plane for a pitch in degrees (wrapped to -180..180). */
HuVecF *fn_1_3A4(HuVecF *out, float *deg)
{
    float a = *deg;
    HuVecF v;
    s32 sign = 1;

    if (a < 0.0f) {
        sign *= -1;
    }
    while (fabs(a) > 180.0 || fabs(a) <= -180.0) {
        a -= 360.0f * sign;
    }
    v.x = 0.0f;
    v.y = cos(3.141592653589793 * a / 180.0);
    v.z = sin(3.141592653589793 * a / 180.0);
    PSVECNormalize(&v, &v);
    *out = v;
    return out;
}

/* from m716DLL/game:fn_1_C994 */
u8 fn_1_52C(float *angle, float *target, float *speed)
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

/* from m701DLL/game:fn_1_0 */
void fn_1_878(M726_CTRL *ctrl)
{
    ctrl->in.x = 0.0f;
    ctrl->in.y = 0.0f;
    ctrl->in.mag = 0.0f;
    ((void (*)(M726_CTRL *, M726_PADIN *))ctrl->vtbl[3])(ctrl, &ctrl->in);
}

/* from m701DLL/game:fn_1_70 */
M726_PADCTRL *fn_1_8E8(M726_PADCTRL *ctrl, M726_GPLAYER *player)
{
    M726_CtrlInit(&ctrl->base, player);
    ctrl->base.vtbl = lbl_1_data_174;
    ctrl->padNo = GwPlayerConf[player->playerNo].padNo;
    return ctrl;
}

/* from m732DLL/game:fn_1_2910 */
void fn_1_984(M726_PADCTRL *ctrl, M726_PADIN *input)
{
    s32 padNo = ctrl->padNo;
    float x = HuPadStkXf[padNo];
    float y = HuPadStkYf[padNo];
    input->x = x;
    input->y = y;
    input->mag = sqrtf(x * x + y * y);
    input->btnDown = HuPadBtnDown[padNo];
    input->btn = HuPadBtn[padNo];
}

/* The computer controller for a walker (role 0): plans moves on a timer that depends on
   its level. */
M726_COMCTRL *fn_1_BE8(M726_COMCTRL *ctrl, M726_GPLAYER *player, s32 dif)
{
    M726_BOUND bound;

    M726_CtrlInit(&ctrl->base, player);
    ctrl->base.vtbl = lbl_1_data_160;
    ctrl->dif = dif;
    ctrl->speed = 0.0f;
    ctrl->range = lbl_1_rodata_440[dif];
    ctrl->step = 0;
    ctrl->target = -1;
    ctrl->last = -1;
    ctrl->wait = lbl_1_rodata_470[ctrl->dif] * fn_1_28540(0.8f, 1.2f);
    ctrl->busy = FALSE;
    fn_1_1FEF0(&ctrl->disp, 0);
    bound.ptmf = lbl_1_data_0;
    bound.obj = ctrl;
    fn_1_4934(&ctrl->disp, &bound, 0);
    bound.ptmf = lbl_1_data_C;
    bound.obj = ctrl;
    fn_1_4934(&ctrl->disp, &bound, 2);
    bound.ptmf = lbl_1_data_18;
    bound.obj = ctrl;
    fn_1_4934(&ctrl->disp, &bound, 4);
    ctrl->pos.x = 0.0f;
    ctrl->pos.y = 0.0f;
    ctrl->pos.z = 0.0f;
    ctrl->goal.x = 0.0f;
    ctrl->goal.y = 0.0f;
    ctrl->goal.z = 0.0f;
    ctrl->moveDir.x = 0.0f;
    ctrl->moveDir.y = 0.0f;
    ctrl->moveDir.z = 0.0f;
    ctrl->dir.x = 0.0f;
    ctrl->dir.y = 0.0f;
    ctrl->dir.z = 0.0f;
    ctrl->state = lbl_1_data_24;
    ctrl->move = lbl_1_data_30;
    return ctrl;
}

/* from m732DLL/game:fn_1_2DD4 */
M726_COMCTRL *fn_1_FC8(M726_COMCTRL *com, s16 del)
{
    if (com) {
        com->base.vtbl = lbl_1_data_160;
        fn_1_1FF84(&com->disp, -1);
        if (com) {
            com->base.vtbl = lbl_1_data_188;
            fn_1_17408(&com->base.pad, -1);
        }
        if (del > 0) {
            fn_1_16F68(com);
        }
    }
    return com;
}

/* Reads the pad helper for the player, then runs the current state. */
void fn_1_104C(M726_COMCTRL *ctrl, M726_PADIN *in)
{
    fn_1_1773C(&ctrl->base.pad, ctrl->base.player->actor);
    if (fn_1_16D20(&ctrl->state)) {
        M726_CALLPTMF2(ctrl->state, ctrl, in);
    }
}

void fn_1_10CC(M726_COMCTRL *ctrl) { }

/* Steers toward the planned spot: full speed (10) while there is a way to go, then slows
   by a twelfth a frame and stops below 1. */
void fn_1_10D0(M726_COMCTRL *ctrl)
{
    HuVecF d;
    HuVecF t;

    d.x = 0.0f;
    d.y = 0.0f;
    d.z = 0.0f;
    t = fn_1_1234(ctrl);
    d = t;
    if (!fn_1_0(&d)) {
        PSVECNormalize(&d, &ctrl->moveDir);
        ctrl->speed = 10.0f;
    }
    else if (!fn_1_0(&ctrl->moveDir)) {
        PSVECNormalize(&ctrl->moveDir, &ctrl->moveDir);
        ctrl->speed += -ctrl->speed / 12.0f;
        if (ctrl->speed <= 1.0f) {
            ctrl->speed = 0.0f;
        }
    }
    else {
        return;
    }
    PSVECScale(&ctrl->moveDir, &ctrl->moveDir, ctrl->speed);
    fn_1_1750C(&ctrl->base.pad, &ctrl->moveDir, 0.1f);
}

/* The way to go this frame: the move handler fills it in from the player's place on the
   ground. */
HuVecF fn_1_1234(M726_COMCTRL *ctrl)
{
    ctrl->goal.x = 0.0f;
    ctrl->goal.y = 0.0f;
    ctrl->goal.z = 0.0f;
    ctrl->pos = ctrl->base.player->pos;
    ctrl->pos.y = 0.0f;
    if (fn_1_16D20(&ctrl->move)) {
        M726_CALLPTMF1(ctrl->move, ctrl);
    }
    return ctrl->goal;
}

void fn_1_1304(M726_COMCTRL *ctrl) { }

/* The walker's plan: head for its spot on the board; on the way, take the neighbouring
   node that turns least from the heading (not the one it came from). When its timer runs
   out it wanders to a random neighbour for a while, by its level. */
void fn_1_1308(M726_COMCTRL *ctrl)
{
    M726_BOARD *board = lbl_1_bss_0;
    HuVecF goal;
    HuVecF a;
    HuVecF b;
    HuVecF d;
    HuVecF e;
    HuVecF p;
    float heading;
    float best;
    float ang;
    float diff;
    float wait;
    s32 node;
    s32 goalNode;
    s32 n;
    s32 i;

    goal = board->spots[ctrl->step];
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
    b.x = 0.0f;
    b.y = 0.0f;
    b.z = 0.0f;
    node = fn_1_4110(&ctrl->pos, &a);
    goalNode = fn_1_4110(&goal, &b);
    PSVECSubtract(&goal, &ctrl->pos, &d);
    if (PSVECMag(&d) <= 150.0f) {
        ctrl->dir = goal;
        return;
    }
    heading = 180.0f + fn_1_C0(&d);
    best = 180.0f;
    n = 0;
    for (i = 0; lbl_1_rodata_160[node][i] != -1; i++) {
        n++;
    }
    if (ctrl->busy == TRUE) {
        PSVECSubtract(&ctrl->dir, &ctrl->pos, &e);
        if (PSVECMag(&e) > 100.0f) {
            return;
        }
        if (fn_1_2845C() % 10 > lbl_1_rodata_450[ctrl->dif]) {
            ctrl->busy = FALSE;
            ctrl->wait = lbl_1_rodata_470[ctrl->dif] * fn_1_28540(0.8f, 1.2f);
        }
        else {
            ctrl->dir = lbl_1_rodata_58[lbl_1_rodata_160[node][fn_1_28484(n)]];
        }
    }
    for (i = 0; lbl_1_rodata_160[node][i] != -1; i++) {
        p = lbl_1_rodata_58[lbl_1_rodata_160[node][i]];
        PSVECSubtract(&p, &ctrl->pos, &e);
        ang = 180.0f + fn_1_C0(&e);
        diff = fabs(heading - ang);
        if (diff > 180.0f) {
            diff = 360.0f - diff;
        }
        if (!(best <= diff) && ctrl->last != lbl_1_rodata_160[node][i]) {
            best = diff;
            ctrl->dir = p;
        }
    }
    if ((*(M726_GPLAYER **)fn_1_442C(&board->players, ctrl->base.player->playerNo))->unk70 > 72.0f) {
        (void)lbl_1_rodata_160[node][fn_1_2845C() % n];
    }
    if (ctrl->target != node) {
        ctrl->last = ctrl->target;
        ctrl->target = node;
    }
    if (ctrl->busy != TRUE) {
        wait = ctrl->wait;
        ctrl->wait = wait - 1.0f;
        if (!(wait >= 0.0f)) {
            ctrl->busy = TRUE;
            ctrl->dir = lbl_1_rodata_58[lbl_1_rodata_160[node][fn_1_28484(n)]];
        }
    }
}

/* Aims at the spot of the nearest other player still in the game. */
static inline void M726_PickSpot(M726_COMCTRL *ctrl)
{
    M726_BOARD *board = lbl_1_bss_0;
    M726_GPLAYER *gp;
    HuVecF spot;
    HuVecF d;
    float best = 5000.0f;
    s32 i;

    for (i = 0; i < 4; i++) {
        gp = *(M726_GPLAYER **)fn_1_442C(&board->players, i);
        if (gp->playerNo != ctrl->base.player->playerNo && gp->active) {
            spot = board->spots[i];
            spot.y = 0.0f;
            PSVECSubtract(&spot, &ctrl->pos, &d);
            if (!(PSVECMag(&d) > best)) {
                best = PSVECMag(&d);
                ctrl->step = i;
            }
        }
    }
}

void fn_1_18BC(M726_COMCTRL *ctrl)
{
    M726_PickSpot(ctrl);
}

/* A chaser's move: aim at the nearest other player's spot, plan the way there, and go
   toward the chosen node. */
void fn_1_1A10(M726_COMCTRL *ctrl)
{
    HuVecF d;

    M726_PickSpot(ctrl);
    fn_1_1308(ctrl);
    PSVECSubtract(&ctrl->dir, &ctrl->pos, &d);
    if (!fn_1_0(&d)) {
        PSVECNormalize(&d, &ctrl->goal);
    }
}

void fn_1_1BF0(M726_COMCTRL *ctrl) { }

/* Event: start chasing (from the player's place): aim, plan, and switch to the chase
   states. */
void fn_1_1BF4(M726_COMCTRL *ctrl, M726_EVMSG *msg)
{
    ctrl->pos = ctrl->base.player->pos;
    M726_PickSpot(ctrl);
    fn_1_1308(ctrl);
    ctrl->state = lbl_1_data_3C;
    ctrl->move = lbl_1_data_48;
}

/* Event: stop (both states idle). */
void fn_1_1E1C(M726_COMCTRL *ctrl, M726_EVMSG *msg)
{
    M726_SETSTATE(ctrl, lbl_1_data_54);
    M726_SETMOVE(ctrl, lbl_1_data_60);
}

/* The computer controller for the other role. */
M726_COMCTRL2 *fn_1_1E98(M726_COMCTRL2 *ctrl, M726_GPLAYER *player, s32 dif, s32 no)
{
    M726_BOUND bound;

    M726_CtrlInit(&ctrl->base, player);
    ctrl->base.vtbl = lbl_1_data_14C;
    ctrl->dif = dif;
    ctrl->speed = 0.0f;
    ctrl->range = lbl_1_rodata_490[dif];
    ctrl->spot = -1;
    ctrl->wait = 0.0f;
    ctrl->hasVia = FALSE;
    ctrl->wanderWait = 0.0f;
    ctrl->wander = FALSE;
    ctrl->unkB8 = 0;
    ctrl->first = TRUE;
    ctrl->wanderTime = 0;
    ctrl->lastNode = 0;
    fn_1_1FEF0(&ctrl->disp, 0);
    bound.ptmf = lbl_1_data_6C;
    bound.obj = ctrl;
    fn_1_4A3C(&ctrl->disp, &bound, 0);
    bound.ptmf = lbl_1_data_78;
    bound.obj = ctrl;
    fn_1_4A3C(&ctrl->disp, &bound, 2);
    bound.ptmf = lbl_1_data_84;
    bound.obj = ctrl;
    fn_1_4A3C(&ctrl->disp, &bound, 4);
    ctrl->pos.x = 0.0f;
    ctrl->pos.y = 0.0f;
    ctrl->pos.z = 0.0f;
    ctrl->goal.x = 0.0f;
    ctrl->goal.y = 0.0f;
    ctrl->goal.z = 0.0f;
    ctrl->moveDir.x = 0.0f;
    ctrl->moveDir.y = 0.0f;
    ctrl->moveDir.z = 0.0f;
    ctrl->home.x = 0.0f;
    ctrl->home.y = 0.0f;
    ctrl->home.z = 0.0f;
    ctrl->away.x = 0.0f;
    ctrl->away.y = 0.0f;
    ctrl->away.z = 0.0f;
    ctrl->dest.x = 0.0f;
    ctrl->dest.y = 0.0f;
    ctrl->dest.z = 0.0f;
    ctrl->via.x = 0.0f;
    ctrl->via.y = 0.0f;
    ctrl->via.z = 0.0f;
    ctrl->state = lbl_1_data_90;
    ctrl->move = lbl_1_data_9C;
    return ctrl;
}

/* from m732DLL/game:fn_1_2DD4 */
M726_COMCTRL2 *fn_1_2308(M726_COMCTRL2 *com, s16 del)
{
    if (com) {
        com->base.vtbl = lbl_1_data_14C;
        fn_1_1FF84(&com->disp, -1);
        if (com) {
            com->base.vtbl = lbl_1_data_188;
            fn_1_17408(&com->base.pad, -1);
        }
        if (del > 0) {
            fn_1_16F68(com);
        }
    }
    return com;
}

/* Runs the current state, then reads the pad helper for the player. */
void fn_1_238C(M726_COMCTRL2 *ctrl, M726_PADIN *in)
{
    if (fn_1_16D20(&ctrl->state)) {
        M726_CALLPTMF2(ctrl->state, ctrl, in);
    }
    fn_1_1773C(&ctrl->base.pad, ctrl->base.player->actor);
}

void fn_1_240C(M726_COMCTRL2 *ctrl) { }

/* Steers the way the move handler gives: full speed (10) while there is a way to go, then slows
   by a twelfth a frame and stops below 1. */
void fn_1_2410(M726_COMCTRL2 *ctrl)
{
    HuVecF d;
    HuVecF t;

    d.x = 0.0f;
    d.y = 0.0f;
    d.z = 0.0f;
    t = fn_1_256C(ctrl);
    d = t;
    if (!fn_1_0(&d)) {
        PSVECNormalize(&d, &ctrl->moveDir);
        ctrl->speed = 10.0f;
    }
    else if (!fn_1_0(&ctrl->moveDir)) {
        PSVECNormalize(&ctrl->moveDir, &ctrl->moveDir);
        ctrl->speed += -ctrl->speed / 12.0f;
        if (ctrl->speed <= 1.0f) {
            ctrl->speed = 0.0f;
        }
    }
    else {
        return;
    }
    PSVECScale(&ctrl->moveDir, &ctrl->moveDir, ctrl->speed);
    fn_1_1750C(&ctrl->base.pad, &ctrl->moveDir, 0.1f);
}

/* The way to go this frame: the move handler fills it in, knowing the player's place and
   where it stands from its spot (both on the ground). */
HuVecF fn_1_256C(M726_COMCTRL2 *ctrl)
{
    M726_BOARD *board = lbl_1_bss_0;

    ctrl->pos = ctrl->base.player->pos;
    ctrl->home = board->spots[ctrl->spot];
    ctrl->pos.y = 0.0f;
    ctrl->home.y = 0.0f;
    PSVECSubtract(&ctrl->pos, &ctrl->home, &ctrl->away);
    ctrl->goal.x = 0.0f;
    ctrl->goal.y = 0.0f;
    ctrl->goal.z = 0.0f;
    if (fn_1_16D20(&ctrl->move)) {
        M726_CALLPTMF1(ctrl->move, ctrl);
    }
    return ctrl->goal;
}

void fn_1_26A8(M726_COMCTRL2 *ctrl) { }

/* The random generator for random_shuffle: 0 to n-1. */
s32 fn_1_26AC(s32 n)
{
    return fn_1_28484(n);
}

/* Event: pick a node to go to. Nodes are tried in random order: the first pick is a side
   node (4 left of centre, 5 right); after that, a node in a zone no other player's spot is
   in and at least range from its own spot. With none, it stays where it is. */
void fn_1_26D4(M726_COMCTRL2 *ctrl, M726_EVMSG *msg)
{
    M726_BOARD *board = lbl_1_bss_0;
    M726_VECTOR order;
    M726_GPLAYER *gp;
    HuVecF spot;
    HuVecF d;
    s32 *first;
    s32 *last;
    s32 *p;
    s32 tmp;
    s32 n;
    s32 i;
    s32 j;
    s32 zone;
    u8 taken;

    order.cap = 0;
    order.size = 0;
    order.data = NULL;
    for (i = 0; i < 22; i++) {
        fn_1_44A4(&order, (u32 *)order.data + order.size, 1, (u32 *)&i);
    }
    last = (s32 *)order.data + order.size;
    first = order.data;
    n = last - first;
    if (n > 1) {
        for (last--; first < last; first++, n--) {
            p = first + fn_1_28484(n);
            tmp = *first;
            *first = *p;
            *p = tmp;
        }
    }
    for (i = 0; i < 22; i++) {
        ctrl->dest = lbl_1_rodata_58[((s32 *)order.data)[i]];
        zone = fn_1_4050(&ctrl->dest);
        taken = FALSE;
        if (ctrl->first == TRUE) {
            if (ctrl->pos.x < 0.0f) {
                ctrl->dest = lbl_1_rodata_58[4];
                break;
            }
            if (ctrl->pos.x > 0.0f) {
                ctrl->dest = lbl_1_rodata_58[5];
                break;
            }
            if (zone == 1) {
                break;
            }
            if (zone == 2) {
                break;
            }
            continue;
        }
        for (j = 0; j < 4; j++) {
            gp = *(M726_GPLAYER **)fn_1_442C(&board->players, j);
            if (gp->playerNo != ctrl->base.player->playerNo && gp->active) {
                spot = board->spots[j];
                if (fn_1_4050(&spot) == zone) {
                    taken = TRUE;
                    break;
                }
            }
        }
        if (taken != TRUE) {
            PSVECSubtract(&ctrl->dest, &ctrl->home, &d);
            if (!(PSVECMag(&d) < ctrl->range)) {
                break;
            }
        }
    }
    if (i == 22) {
        ctrl->dest = ctrl->pos;
    }
    ctrl->base.player->unk48 = 0;
    ctrl->hasVia = FALSE;
    if (order.data) {
        fn_1_16F68(order.data);
    }
}

/* from m727DLL/scorebox:fn_1_2343C */
M726_VECTOR *fn_1_2AB8(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M726_VecData(vec)) {
            M726_VecFree(vec);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

/* from m727DLL/scorebox:fn_1_23500 */
M726_VECTOR *fn_1_2B4C(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M726_VecData(vec)) {
            M726_VecFree(vec);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

/* Move state: back near its spot, wait; once the wait is over, pick a node and go. */
void fn_1_2BD8(M726_COMCTRL2 *ctrl)
{
    float wait;

    if (PSVECMag(&ctrl->away) < ctrl->range) {
        M726_SETMOVE(ctrl, lbl_1_data_A8);
        return;
    }
    wait = ctrl->wait;
    ctrl->wait = wait - 1.0f;
    if (!(wait > 0.0f)) {
        fn_1_26D4(ctrl, NULL);
        M726_SETMOVE(ctrl, lbl_1_data_B4);
    }
}

/* Move state: walk to the picked node by way of the neighbour that turns least from the
   heading. Back near its spot (on the first walk, or at node 15 or 18) it waits; after six
   hits it picks again; at the node it waits 1 to 2 seconds. */
void fn_1_2CD0(M726_COMCTRL2 *ctrl)
{
    HuVecF a;
    HuVecF b;
    HuVecF d;
    HuVecF e;
    HuVecF f;
    HuVecF p;
    float heading;
    float best;
    float ang;
    float diff;
    s32 node;
    s32 homeNode;
    s32 i;

    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
    b.x = 0.0f;
    b.y = 0.0f;
    b.z = 0.0f;
    node = fn_1_4110(&ctrl->pos, &a);
    homeNode = fn_1_4110(&ctrl->home, &b);
    if (PSVECMag(&ctrl->away) < ctrl->range && (!ctrl->first || homeNode == 15 || homeNode == 18)) {
        ctrl->first = FALSE;
        M726_SETMOVE(ctrl, lbl_1_data_C0);
        return;
    }
    if (ctrl->base.player->unk48 >= 6.0f) {
        fn_1_26D4(ctrl, NULL);
        ctrl->hasVia = FALSE;
        return;
    }
    PSVECSubtract(&ctrl->dest, &ctrl->pos, &d);
    heading = 180.0f + fn_1_C0(&d);
    best = 180.0f;
    if (!ctrl->hasVia) {
        for (i = 0; lbl_1_rodata_160[node][i] != -1; i++) {
            p = lbl_1_rodata_58[lbl_1_rodata_160[node][i]];
            PSVECSubtract(&p, &ctrl->pos, &e);
            ang = 180.0f + fn_1_C0(&e);
            diff = fabs(heading - ang);
            if (diff > 180.0f) {
                diff = 360.0f - diff;
            }
            if (!(best <= diff)) {
                best = diff;
                ctrl->via = p;
                ctrl->hasVia = TRUE;
            }
        }
    }
    PSVECSubtract(&ctrl->via, &ctrl->pos, &f);
    if (PSVECMag(&f) < 100.0f) {
        ctrl->hasVia = FALSE;
    }
    if (!fn_1_0(&f)) {
        PSVECNormalize(&f, &ctrl->goal);
    }
    if (!(PSVECMag(&d) > 100.0f)) {
        ctrl->hasVia = FALSE;
        ctrl->wait = fn_1_28540(60.0f, 120.0f);
        M726_SETMOVE(ctrl, lbl_1_data_CC);
        if (ctrl->first) {
            ctrl->first = FALSE;
        }
    }
}

/* Move state: head away from its spot by the neighbour that turns least (never back to the
   spot's node). Levels 2 and 3 first try the two escape checks; lower levels don't turn
   back at nodes 6, 11, 16 and 21. Now and then (by level) it wanders to a random neighbour
   for up to a second. */
void fn_1_30FC(M726_COMCTRL2 *ctrl)
{
    HuVecF a;
    HuVecF b;
    HuVecF e;
    HuVecF f;
    HuVecF p;
    float heading;
    float best;
    float ang;
    float diff;
    float wait;
    s32 node;
    s32 homeNode;
    s32 n;
    s32 i;
    u8 ok;

    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
    b.x = 0.0f;
    b.y = 0.0f;
    b.z = 0.0f;
    if (ctrl->wander == TRUE) {
        PSVECSubtract(&ctrl->via, &ctrl->pos, &f);
        if (PSVECMag(&f) > 100.0f && --ctrl->wanderTime > 0.0f) {
            return;
        }
        ctrl->wander = FALSE;
        ctrl->wanderWait = lbl_1_rodata_480[ctrl->dif] * fn_1_28540(0.8f, 1.2f);
    }
    node = fn_1_4110(&ctrl->pos, &a);
    homeNode = fn_1_4110(&ctrl->home, &b);
    heading = 180.0f + fn_1_C0(&ctrl->away);
    best = 180.0f;
    n = 0;
    for (i = 0; lbl_1_rodata_160[node][i] != -1; i++) {
        n++;
        p = lbl_1_rodata_58[lbl_1_rodata_160[node][i]];
        PSVECSubtract(&p, &ctrl->pos, &e);
        ang = 180.0f + fn_1_C0(&e);
        diff = fabs(heading - ang);
        if (diff > 180.0f) {
            diff = 360.0f - diff;
        }
        if (homeNode == lbl_1_rodata_160[node][i]) {
            continue;
        }
        if (ctrl->dif == 2 || ctrl->dif == 3) {
            ok = fn_1_3554(ctrl, node, homeNode);
            if (!ok) {
                ok = fn_1_38B0(ctrl, node, homeNode);
            }
            if (ok) {
                break;
            }
        }
        else if (node == 6 || node == 11 || node == 16 || node == 21) {
            if (ctrl->lastNode == lbl_1_rodata_160[node][i]) {
                continue;
            }
        }
        if (!(best <= diff)) {
            best = diff;
            ctrl->via = p;
        }
    }
    ctrl->lastNode = node;
    if (ctrl->wander != TRUE) {
        wait = ctrl->wanderWait;
        ctrl->wanderWait = wait - 1.0f;
        if (!(wait >= 0.0f)) {
            ctrl->wander = TRUE;
            ctrl->via = lbl_1_rodata_58[lbl_1_rodata_160[node][fn_1_28484(n - 1)]];
            ctrl->wanderTime = 60;
        }
    }
}

/* An escape check by the spot's node: from certain nodes next to it, the way out is a
   set node. Returns whether one applies. */
u8 fn_1_3554(M726_COMCTRL2 *ctrl, s32 node, s32 homeNode)
{
    u8 ok = FALSE;

    switch (homeNode) {
        case 7:
            if (node == 6) {
                ctrl->via = lbl_1_rodata_58[8];
                ok = TRUE;
            }
            break;
        case 8:
            if (node == 6) {
                ctrl->via = lbl_1_rodata_58[7];
                ok = TRUE;
            }
            break;
        case 9:
            if (node == 8 || node == 7) {
                ctrl->via = lbl_1_rodata_58[6];
                ok = TRUE;
            }
            break;
        case 10:
            if (node == 11) {
                ctrl->via = lbl_1_rodata_58[13];
                ok = TRUE;
            }
            break;
        case 12:
            if (node == 10 || node == 13) {
                ctrl->via = lbl_1_rodata_58[11];
                ok = TRUE;
            }
            break;
        case 13:
            if (node == 11) {
                ctrl->via = lbl_1_rodata_58[10];
                ok = TRUE;
            }
            break;
        case 14:
            if (node == 16) {
                ctrl->via = lbl_1_rodata_58[17];
                ok = TRUE;
            }
            break;
        case 15:
            if (node == 14 || node == 17) {
                ctrl->via = lbl_1_rodata_58[16];
                ok = TRUE;
            }
            break;
        case 17:
            if (node == 16) {
                ctrl->via = lbl_1_rodata_58[14];
                ok = TRUE;
            }
            break;
        case 18:
            if (node == 19 || node == 20) {
                ctrl->via = lbl_1_rodata_58[21];
                ok = TRUE;
            }
            break;
        case 19:
            if (node == 21) {
                ctrl->via = lbl_1_rodata_58[20];
                ok = TRUE;
            }
            break;
        case 20:
            if (node == 21) {
                ctrl->via = lbl_1_rodata_58[19];
                ok = TRUE;
            }
            break;
    }
    return ok;
}

/* The other escape check, by the node it stands on: next to a corner or a centre node, the
   way out depends on where its spot is. Returns whether one applies. */
u8 fn_1_38B0(M726_COMCTRL2 *ctrl, s32 node, s32 homeNode)
{
    u8 ok = FALSE;

    if (node == 9) {
        if (homeNode == 1 || homeNode == 0 || homeNode == 7) {
            ctrl->via = lbl_1_rodata_58[4];
            ok = TRUE;
        }
        else if (homeNode == 4 || homeNode == 8) {
            ctrl->via = lbl_1_rodata_58[0];
            ok = TRUE;
        }
    }
    else if (node == 12) {
        if (homeNode == 1 || homeNode == 0 || homeNode == 10) {
            ctrl->via = lbl_1_rodata_58[5];
            ok = TRUE;
        }
        else if (homeNode == 5 || homeNode == 13) {
            ctrl->via = lbl_1_rodata_58[0];
            ok = TRUE;
        }
    }
    else if (node == 15) {
        if (homeNode == 1 || homeNode == 2 || homeNode == 17) {
            ctrl->via = lbl_1_rodata_58[4];
            ok = TRUE;
        }
        else if (homeNode == 4 || homeNode == 14) {
            ctrl->via = lbl_1_rodata_58[2];
            ok = TRUE;
        }
    }
    else if (node == 18) {
        if (homeNode == 1 || homeNode == 2 || homeNode == 20) {
            ctrl->via = lbl_1_rodata_58[5];
            ok = TRUE;
        }
        else if (homeNode == 5 || homeNode == 19) {
            ctrl->via = lbl_1_rodata_58[2];
            ok = TRUE;
        }
    }
    else if (node == 4) {
        if (homeNode == 9 || homeNode == 8) {
            ctrl->via = lbl_1_rodata_58[15];
            ok = TRUE;
        }
        else if (homeNode == 14 || homeNode == 15) {
            ctrl->via = lbl_1_rodata_58[9];
            ok = TRUE;
        }
    }
    else if (node == 5) {
        if (homeNode == 13 || homeNode == 12) {
            ctrl->via = lbl_1_rodata_58[18];
            ok = TRUE;
        }
        else if (homeNode == 18 || homeNode == 19) {
            ctrl->via = lbl_1_rodata_58[12];
            ok = TRUE;
        }
    }
    return ok;
}

/* Move state: flee its spot until range away, then wait half a second to a second and a
   half. While the spot's owner is about to hit (over 72) it stands still; over 60 it heads
   straight away. */
void fn_1_3C78(M726_COMCTRL2 *ctrl)
{
    M726_BOARD *board;
    M726_GPLAYER *gp;
    HuVecF d;
    s32 count;

    if (PSVECMag(&ctrl->away) >= ctrl->range) {
        M726_SETMOVE(ctrl, lbl_1_data_110);
        ctrl->wanderWait = lbl_1_rodata_480[ctrl->dif] * fn_1_28540(0.8f, 1.2f);
        ctrl->wait = fn_1_28540(30.0f, 90.0f);
        return;
    }
    fn_1_30FC(ctrl);
    PSVECSubtract(&ctrl->via, &ctrl->pos, &d);
    if (!fn_1_0(&d)) {
        PSVECNormalize(&d, &ctrl->goal);
    }
    board = lbl_1_bss_0;
    gp = *(M726_GPLAYER **)fn_1_442C(&board->players, ctrl->spot);
    count = gp->unk70;
    if (count > 72.0f) {
        ctrl->goal.x = 0.0f;
        ctrl->goal.y = 0.0f;
        ctrl->goal.z = 0.0f;
    }
    else if (count > 60.0f) {
        PSVECNormalize(&ctrl->away, &ctrl->goal);
    }
}

/* Event: take the first free spot on the board as its own. */
void fn_1_3E90(M726_COMCTRL2 *ctrl, M726_EVMSG *msg)
{
    M726_BOARD *board = lbl_1_bss_0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (board->roles[i] == 0) {
            ctrl->spot = i;
            break;
        }
    }
}

/* Event: start (run and flee states). */
void fn_1_3F00(M726_COMCTRL2 *ctrl, M726_EVMSG *msg)
{
    M726_SETSTATE(ctrl, lbl_1_data_11C);
    M726_SETMOVE(ctrl, lbl_1_data_128);
    ctrl->wanderWait = lbl_1_rodata_480[ctrl->dif] * fn_1_28540(0.8f, 1.2f);
}

/* Event: stop (both states idle). */
void fn_1_3FD4(M726_COMCTRL2 *ctrl, M726_EVMSG *msg)
{
    M726_SETSTATE(ctrl, lbl_1_data_134);
    M726_SETMOVE(ctrl, lbl_1_data_140);
}

/* The zone (0 to 4) of the node nearest a point. */
s32 fn_1_4050(HuVecF *pos)
{
    HuVecF near = lbl_1_rodata_510;
    s32 zone = 0;
    s32 node = fn_1_4110(pos, &near);
    s32 n = 5;
    s32 i;
    s32 j;

    for (i = 0; i < n; i++) {
        for (j = 0; j < 6; j++) {
            if (node == lbl_1_rodata_3C8[i][j]) {
                zone = i;
                break;
            }
        }
    }
    return zone;
}

/* The board node nearest a point: its index, and its position in near. Node 1 if none. */
s32 fn_1_4110(HuVecF *pos, HuVecF *near)
{
    HuVecF d;
    HuVecF e;
    s32 i;
    s32 node;

    near->x = 5000.0f;
    near->y = 0.0f;
    near->z = 5000.0f;
    PSVECSubtract(pos, near, &d);
    for (i = 0; i < 22; i++) {
        PSVECSubtract(pos, &lbl_1_rodata_58[i], &e);
        if (!(PSVECMag(&e) > PSVECMag(&d))) {
            near->x = lbl_1_rodata_58[i].x;
            near->y = lbl_1_rodata_58[i].y;
            near->z = lbl_1_rodata_58[i].z;
            node = i;
            PSVECSubtract(pos, near, &d);
        }
    }
    if (5000.0f == near->x && 5000.0f == near->z) {
        *near = lbl_1_rodata_58[1];
        node = 1;
    }
    return node;
}

/* M726_CTRL destructor */
M726_CTRL *fn_1_42C8(M726_CTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->vtbl = lbl_1_data_188;
        fn_1_17408(&ctrl->pad, -1);
        if (del > 0) {
            fn_1_16F68(ctrl);
        }
    }
    return ctrl;
}

void fn_1_432C(M726_CTRL *ctrl) { }

/* from m701DLL/game:fn_1_2330 */
M726_PADCTRL *fn_1_4330(M726_PADCTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.vtbl = lbl_1_data_174;
        if (ctrl) {
            ctrl->base.vtbl = lbl_1_data_188;
            fn_1_17408(&ctrl->base.pad, -1);
        }
        if (del > 0) {
            fn_1_16F68(ctrl);
        }
    }
    return ctrl;
}

/* from m777DLL/game:fn_1_F54 */
M726_VECTOR *fn_1_43A8(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M726_VecData(vec)) {
            M726_VecFree(vec);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

/* from m716DLL/game:fn_1_5820 */
s32 *fn_1_442C(M726_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M726_STDERR, "vector::at index out of range");
        fn_800F6464();
    }
    return (s32 *)vec->data + i;
}

/* from m777DLL/game:fn_1_2D58 */
void fn_1_44A4(M726_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M726_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}

/* from m777DLL/game:fn_1_183C */
M726_PTMFHANDLER *fn_1_485C(M726_PTMFHANDLER *in, s16 del)
{
    if (in) {
        in->vtbl = lbl_1_data_1F4;
        if (in) {
            in->vtbl = lbl_1_data_214;
        }
        if (del > 0) {
            fn_1_16F68(in);
        }
    }
    return in;
}

/* from m777DLL/game:fn_1_183C */
M726_PTMFHANDLER *fn_1_48C8(M726_PTMFHANDLER *in, s16 del)
{
    if (in) {
        in->vtbl = lbl_1_data_204;
        if (in) {
            in->vtbl = lbl_1_data_214;
        }
        if (del > 0) {
            fn_1_16F68(in);
        }
    }
    return in;
}

/* from m716DLL/game:fn_1_ABC */
void fn_1_4934(M726_EVDISPATCH *disp, M726_BOUND *bound, s32 key)
{
    M726_PTMFHANDLER *handler = fn_1_16E68(sizeof(M726_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_214;
        handler->vtbl = lbl_1_data_204;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_200C4(disp, (M726_EVHANDLER *)handler, key);
}

/* from m777DLL/game:fn_1_1DCC */
M726_EVHANDLER *fn_1_49E4(M726_EVHANDLER *in, s16 del)
{
    if (in) {
        in->vtbl = lbl_1_data_214;
        if (del > 0) {
            fn_1_16F68(in);
        }
    }
    return in;
}

/* from m716DLL/game:fn_1_ABC */
void fn_1_4A3C(M726_EVDISPATCH *disp, M726_BOUND *bound, s32 key)
{
    M726_PTMFHANDLER *handler = fn_1_16E68(sizeof(M726_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_214;
        handler->vtbl = lbl_1_data_1F4;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_200C4(disp, (M726_EVHANDLER *)handler, key);
}

/* from m716DLL/game:fn_1_C30 */
void fn_1_4AEC(M726_PTMFHANDLER *handler, M726_EVMSG *msg)
{
    M726_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* from m716DLL/game:fn_1_C30 */
void fn_1_4B38(M726_PTMFHANDLER *handler, M726_EVMSG *msg)
{
    M726_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* from m716DLL/game:fn_1_70AC */
ANIMDATA *fn_1_4B84(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(anim);
    return anim;
}

M726_EFFECT *fn_1_4BD0(M726_EFFECT *effect)
{
    ANIMDATA *anim;

    fn_1_20BC0(&effect->listener, 3);
    fn_1_23154(&effect->hook);
    effect->listener.vtbl = lbl_1_data_24C;
    effect->hook.vtbl = lbl_1_data_24C + 4;
    effect->listener.vtbl = lbl_1_data_228;
    effect->hook.vtbl = lbl_1_data_228 + 4;
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x680014, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(anim);
    effect->anim = anim;
    effect->scale = 0.0f;
    effect->active = FALSE;
    effect->time = 0.0f;
    effect->phase = 0;
    effect->lift = 0.0f;
    effect->pos.x = 0.0f;
    effect->pos.y = 0.0f;
    effect->pos.z = 0.0f;
    effect->rot.x = 0.0f;
    effect->rot.y = 0.0f;
    effect->rot.z = 0.0f;
    fn_1_24D3C(&effect->hook.model, 1);
    fn_1_250D0(&effect->hook.model, 5);
    return effect;
}

/* from m784DLL/game:fn_1_20D8 */
M726_EFFECT *fn_1_4D3C(M726_EFFECT *dbg, s16 del)
{
    if (dbg) {
        dbg->listener.vtbl = lbl_1_data_228;
        dbg->hook.vtbl = lbl_1_data_228 + 4;
        if (dbg) {
            dbg->listener.vtbl = lbl_1_data_24C;
            dbg->hook.vtbl = lbl_1_data_24C + 4;
            fn_1_231A8(&dbg->hook, 0);
        }
        fn_1_20C9C(&dbg->listener, 0);
        if (del > 0) {
            fn_1_16F68(dbg);
        }
    }
    return dbg;
}

void fn_1_4DE0(M726_EFFECT *effect)
{
    if (!effect->active) {
        return;
    }
    switch (effect->phase) {
        case 0:
            if (effect->scale <= 1.0f) {
                effect->scale += 0.08333333333333333;
                if (effect->lift <= 100.0f) {
                    effect->lift += 50.0;
                }
            }
            else {
                effect->scale = 1.0f;
                effect->phase++;
            }
            break;
        case 1:
            if ((effect->time += 1.0f) > 24.0f) {
                effect->phase++;
            }
            break;
        case 2:
            if (effect->scale >= 0.0f) {
                effect->scale -= 0.16666666666666666;
            }
            else {
                fn_1_24D3C(&effect->hook.model, 1);
                effect->scale = 0.0f;
                effect->time = 0.0f;
                effect->active = FALSE;
            }
            break;
    }
}

/* Draw the effect: a 100x100 billboard over its position, lifted by its height, scaled. */
void fn_1_4F7C(M726_EFFECT *effect, Mtx *view)
{
    Mtx inv;
    Mtx scale;
    Mtx trans;
    Mtx mtx;
    HuVecF pos;

    PSMTXTranspose(*view, inv);
    GXLoadPosMtxImm(*view, GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    HuSprTexLoad(effect->anim, 0, GX_TEXMAP0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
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
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    pos.x = effect->pos.x;
    pos.y = effect->pos.y + effect->lift;
    pos.z = effect->pos.z;
    PSMTXScale(scale, effect->scale, effect->scale, 1.0f);
    PSMTXTrans(trans, pos.x, pos.y, pos.z);
    PSMTXConcat(*view, trans, mtx);
    PSMTXConcat(mtx, inv, mtx);
    PSMTXConcat(mtx, scale, mtx);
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

/* Starts the flash. */
void fn_1_53C4(M726_EFFECT *effect)
{
    effect->lift = 0.0f;
    effect->scale = 0.5f;
    fn_1_24D74(&effect->hook.model, 1);
    effect->phase = 0;
    effect->time = 0.0f;
    effect->active = TRUE;
}

asm void fn_1_5438(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_5450
}

asm void fn_1_5440(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_4F7C
}

asm void fn_1_5448(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_4D3C
}

/* from m777DLL/game:fn_1_3184 */
M726_EFFECT *fn_1_5450(M726_EFFECT *sp, s16 del)
{
    if (sp) {
        sp->listener.vtbl = lbl_1_data_24C;
        sp->hook.vtbl = lbl_1_data_24C + 4;
        fn_1_231A8(&sp->hook, 0);
        fn_1_20C9C(&sp->listener, 0);
        if (del > 0) {
            fn_1_16F68(sp);
        }
    }
    return sp;
}

/* from m716DLL/game:fn_1_70AC */
ANIMDATA *fn_1_54D0(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(anim);
    return anim;
}

static inline void M726_AnimAdd(M726_FACTORY *factory, u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(anim);
    fn_1_44A4(&factory->anims, (u32 *)factory->anims.data + factory->anims.size, 1, (u32 *)&anim);
}

/* The factory: loads the effect sprites (0x68000D to 0x680011 and 0x680013), hides its
   models and listens for events 0 and 2. */
M726_FACTORY *fn_1_551C(M726_FACTORY *factory)
{
    s32 i;

    lbl_1_bss_14 = factory;
    fn_1_1B68C(&factory->base);
    factory->base.vtbl = lbl_1_data_290;
    M726_VecInit(&factory->anims);
    M726_VecInit(&factory->models);
    M726_AnimAdd(factory, 0x68000D);
    M726_AnimAdd(factory, 0x68000E);
    M726_AnimAdd(factory, 0x68000F);
    M726_AnimAdd(factory, 0x680010);
    M726_AnimAdd(factory, 0x680011);
    M726_AnimAdd(factory, 0x680013);
    for (i = 0; i < factory->models.size; i++) {
        fn_1_24D3C(((M726_MODEL **)factory->models.data)[i], 1);
    }
    fn_1_1B794(&factory->base, 0);
    fn_1_1B794(&factory->base, 2);
    return factory;
}

/* from m727DLL/scorebox:fn_1_2343C */
M726_VECTOR *fn_1_588C(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M726_VecData(vec)) {
            M726_VecFree(vec);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

/* from m727DLL/scorebox:fn_1_23500 */
M726_VECTOR *fn_1_5920(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M726_VecData(vec)) {
            M726_VecFree(vec);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

/* from m727DLL/scorebox:fn_1_2343C */
M726_VECTOR *fn_1_59AC(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M726_VecData(vec)) {
            M726_VecFree(vec);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

/* from m727DLL/scorebox:fn_1_23500 */
M726_VECTOR *fn_1_5A40(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M726_VecData(vec)) {
            M726_VecFree(vec);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

/* from m716DLL/game:fn_1_FA4 */
M726_FACTORY *fn_1_5ACC(M726_FACTORY *factory, s16 del)
{
    void (*kill)(ANIMDATA *);
    ANIMDATA **it;
    ANIMDATA **end;

    if (factory) {
        factory->base.vtbl = lbl_1_data_290;
        kill = HuSprAnimKill;
        end = (ANIMDATA **)factory->anims.data + factory->anims.size;
        for (it = (ANIMDATA **)factory->anims.data; it != end; it++) {
            kill(*it);
        }
        fn_1_6878(&factory->models);
        if (&factory->models && &factory->models && &factory->models && M726_VecData(&factory->models)) {
            M726_VecFree(&factory->models);
        }
        if (&factory->anims && &factory->anims && &factory->anims && M726_VecData(&factory->anims)) {
            M726_VecFree(&factory->anims);
        }
        fn_1_1B6A8(&factory->base, 0);
        if (factory) {
            lbl_1_bss_14 = NULL;
        }
        if (del > 0) {
            fn_1_16F68(factory);
        }
    }
    return factory;
}

static inline M726_MODEL *M726_ModelNew(u32 dataNum)
{
    M726_MODEL *model = fn_1_16E68(sizeof(M726_MODEL));
    if (model) {
        model = fn_1_24890(model, dataNum);
    }
    return model;
}

static inline void M726_ModelAdd(M726_FACTORY *factory, M726_MODEL **model)
{
    fn_1_44A4(&factory->models, (u32 *)factory->models.data + factory->models.size, 1, (u32 *)model);
}

/* Builds the stage: the floor (yuka and hashi objects shown), the walls and sky, the
   shadow light, the collision map, the two fences, the two signs, the water and the
   board. */
void fn_1_5C58(M726_FACTORY *factory)
{
    M726_MODEL *m0;
    M726_MODEL *m3;
    M726_MODEL *m1;
    HuVecF pos;
    HuVecF target;
    HuVecF dir;
    HuVecF eye;
    HuVecF up;
    GXColor color;
    s16 col[2];
    COL_ATTRPARAM attr;
    HuVecF fencePos[2];
    HuVecF fenceRot[2];
    HuVecF signPos[2];
    M726_SPOT *view;
    void *obj;
    s32 i;

    factory->bg0 = M726_ModelNew(0x680002);
    m0 = M726_ModelNew(0x680000);
    factory->bg1 = M726_ModelNew(0x680005);
    m3 = M726_ModelNew(0x680003);
    m1 = M726_ModelNew(0x680001);
    view = fn_1_16E68(0x80);
    if (view) {
        view = fn_1_9DFC(view);
    }
    fn_1_250D0(factory->bg0, 2);
    fn_1_24D3C(factory->bg0, 0x40000001);
    fn_1_258EC(factory->bg0, lbl_1_data_270);
    fn_1_258EC(factory->bg0, lbl_1_data_275);
    fn_1_24D3C(m0, 1);
    fn_1_24D3C(m1, 1);
    fn_1_25794(factory->bg1);
    fn_1_250D0(m3, 0);
    fn_1_25108(factory->bg0, 1);
    fn_1_25108(factory->bg1, 1);
    fn_1_25108(m3, 1);
    M726_ModelAdd(factory, &factory->bg0);
    M726_ModelAdd(factory, &m0);
    M726_ModelAdd(factory, &factory->bg1);
    M726_ModelAdd(factory, &m3);
    M726_ModelAdd(factory, &m1);
    Hu3DBGColorSet(0, 0, 0);
    Hu3DModelAmbSet(factory->bg0->id, 0.6f, 0.7f, 0.9f);
    Hu3DModelAmbSet(factory->bg1->id, 0.6f, 0.7f, 0.9f);
    Hu3DModelAmbSet(m3->id, 0.6f, 0.7f, 0.9f);
    pos = lbl_1_rodata_560;
    target = lbl_1_rodata_56C;
    color = lbl_1_rodata_578;
    PSVECSubtract(&target, &pos, &dir);
    PSVECNormalize(&dir, &dir);
    Hu3DShadowMultiCreate(30.0f, 1000.0f, 8000.0f, 1);
    PSVECScale(&dir, &eye, -4000.0f);
    PSVECAdd(&eye, &target, &eye);
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Hu3DShadowMultiPosSet(&eye, &up, &target, 1);
    Hu3DShadowMultiColSet(0, 0, 0x40, 1);
    Hu3DShadowMultiTPLvlSet(0.4f, 1);
    Hu3DShadowMultiSizeSet(0x80, 1);
    *(u32 *)col = *(u32 *)lbl_1_rodata_57C;
    col[0] = m0->id;
    col[1] = m1->id;
    MgActorColMapInit(col, 2, 0x28);
    for (i = 0; i < 2; i++) {
        MgActorColMapMaskSet(i, 1 << i);
    }
    attr.type = 1;
    attr.speed = 1.0f;
    attr.yDeviate = 0.0f;
    attr.maxDot = 1.0f;
    attr.attr = 0;
    MgActorColMapAttrParamSet(&attr, 2);
    fencePos[0] = lbl_1_rodata_580[0];
    fencePos[1] = lbl_1_rodata_580[1];
    fenceRot[0] = lbl_1_rodata_598[0];
    fenceRot[1] = lbl_1_rodata_598[1];
    for (i = 0; i < 2; i++) {
        obj = fn_1_16E68(0x1C);
        if (obj) {
            obj = fn_1_10BC0(obj, ((ANIMDATA **)factory->anims.data)[4], &fencePos[i], &fenceRot[i]);
        }
    }
    signPos[0] = lbl_1_rodata_5B0[0];
    signPos[1] = lbl_1_rodata_5B0[1];
    for (i = 0; i < 2; i++) {
        obj = fn_1_16E68(0x1C);
        if (obj) {
            obj = fn_1_1142C(obj, ((ANIMDATA **)factory->anims.data)[3], &signPos[i]);
        }
    }
    obj = fn_1_16E68(0x96060);
    if (obj) {
        obj = fn_1_10010(obj, ((ANIMDATA **)factory->anims.data)[1], ((ANIMDATA **)factory->anims.data)[0]);
    }
    obj = fn_1_16E68(0x3C);
    if (obj) {
        obj = fn_1_ADFC(obj);
    }
}

/* Event: make the four players at their start places, in a shuffled order of colours. */
void fn_1_6448(M726_FACTORY *factory)
{
    s32 order[4];
    M726_GPLAYER *gp;
    s32 i;

    fn_1_11CD0(order);
    for (i = 0; i < 4; i++) {
        gp = fn_1_16E68(sizeof(M726_GPLAYER));
        if (gp) {
            gp = fn_1_CAD4(gp, i, &lbl_1_rodata_5F0[i], order[i]);
        }
    }
}

/* Event: make the three goal markers (1 to 3) and the arrow. */
void fn_1_64D0(M726_FACTORY *factory)
{
    void *obj;
    s32 i;

    for (i = 0; i < 3; i++) {
        obj = fn_1_16E68(0xD0);
        if (obj) {
            obj = fn_1_73E8(obj, 0x680009, i + 1);
        }
    }
    obj = fn_1_16E68(0x2C);
    if (obj) {
        obj = fn_1_C638(obj, 0x680006);
    }
}

void fn_1_656C(M726_FACTORY *factory) { }

void fn_1_6570(M726_FACTORY *factory) { }

/* from m716DLL/game:fn_1_1414 */
void fn_1_6574(M726_FACTORY *factory, M726_EVMSG *msg)
{
    switch (msg->ch) {
        case 0:
            fn_1_65EC(factory, msg);
            break;
        case 2:
            fn_1_6818(factory, msg);
            break;
    }
}

/* Event 0: at stage 5 the floor and walls go to layer 6; from the third round the floor
   lights up (its light turned blue-grey and aimed down) and the shadow light moves. */
void fn_1_65EC(M726_FACTORY *factory, M726_EVMSG *msg)
{
    GXColor color = lbl_1_rodata_620;
    HuVecF pos;
    HuVecF target;
    HuVecF dir;
    HuVecF up;
    HuVecF eye;
    s16 id;
    s16 light;

    if (msg->p1 == 5) {
        fn_1_250D0(factory->bg0, 6);
        fn_1_250D0(factory->bg1, 6);
        if (*(s32 *)msg->p2 >= 3) {
            fn_1_251F4(factory->bg0, 0);
            id = factory->bg0->id;
            Hu3DModelAmbSet(id, 0.9f, 0.9f, 0.9f);
            id = factory->bg0->id;
            light = Hu3DModelLightIdGet(id, lbl_1_data_27B);
            Hu3DGLightColorSet(light, color.r, color.g, color.b, color.a);
            Hu3DGLightPosSet(light, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, -1.0f);
            pos = lbl_1_rodata_624;
            target = lbl_1_rodata_630;
            PSVECSubtract(&target, &pos, &dir);
            PSVECNormalize(&dir, &dir);
            PSVECScale(&dir, &eye, -2500.0f);
            PSVECAdd(&eye, &target, &eye);
            up.x = 0.0f;
            up.y = 1.0f;
            up.z = 0.0f;
            Hu3DShadowMultiPosSet(&eye, &up, &target, 1);
        }
    }
}

void fn_1_6818(M726_FACTORY *factory, M726_EVMSG *msg) { }

/* from m727DLL/game:fn_1_14FC */
void *fn_1_681C(void *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_14 = NULL;
        if (del > 0) {
            fn_1_16F68(tree);
        }
    }
    return tree;
}

/* from m716DLL/game:fn_1_192C */
void fn_1_6878(M726_VECTOR *vec)
{
    M726_MODEL **it = (M726_MODEL **)vec->data;
    M726_MODEL **end = (M726_MODEL **)vec->data + vec->size;
    M726_MODEL *model;

    while (it != end) {
        model = *it++;
        if (model) {
            if (model) {
                fn_1_24CF4(model, -1);
            }
            fn_1_16F68(model);
        }
    }
    vec->size = 0;
}

/* The minigame: core, script thread, the round timer and the world (events, objects and
   the factory). */
M726_GAME *fn_1_6914(M726_GAME *game)
{
    M726_TIMER *timer;
    M726_WORLD *world;

    fn_1_23C3C(&game->core);
    fn_1_290CC(&game->thread, 0x10000);
    game->core.vtbl = lbl_1_data_2D8;
    game->thread.vtbl = lbl_1_data_2D8 + 6;
    game->gtimer = NULL;
    timer = fn_1_16E68(sizeof(M726_TIMER));
    if (timer) {
        timer = fn_1_29774(timer, 0);
    }
    game->timer = timer;
    world = fn_1_16E68(sizeof(M726_WORLD));
    if (world) {
        fn_1_1AF60(&world->events);
        fn_1_20D08(&world->man);
        fn_1_551C(&world->factory);
    }
    game->world = world;
    fn_1_2842C(OSGetTick());
    fn_1_12ECC(1, 0x30, 0x50, 1.2f);
    return game;
}

/* M726_GAME destructor */
M726_GAME *fn_1_6A10(M726_GAME *game, s16 del)
{
    M726_WORLD *world;

    if (game) {
        game->core.vtbl = lbl_1_data_2D8;
        game->thread.vtbl = lbl_1_data_2D8 + 6;
        if (&game->world) {
            world = game->world;
            if (world) {
                fn_1_5ACC(&world->factory, -1);
                fn_1_20E18(&world->man, -1);
                fn_1_1B034(&world->events, -1);
                fn_1_16F68(world);
            }
        }
        if (&game->timer) {
            fn_1_2980C(game->timer, 1);
        }
        if (&game->gtimer) {
            fn_1_F390(game->gtimer, 1);
        }
        fn_1_29148(&game->thread, 0);
        fn_1_23CC0(&game->core, 0);
        if (del > 0) {
            fn_1_16F68(game);
        }
    }
    return game;
}

/* Game start: the camera, then the factory builds the stage, the players and the markers;
   then the roster. */
void fn_1_6B0C(M726_GAME *game)
{
    void *obj;
    M726_FACTORY *factory;

    obj = fn_1_16E68(0xF4);
    if (obj) {
        obj = fn_1_BEE8(obj);
    }
    factory = lbl_1_bss_14;
    fn_1_5C58(factory);
    fn_1_6448(factory);
    fn_1_64D0(factory);
    fn_1_656C(factory);
    fn_1_6570(factory);
    obj = fn_1_16E68(0xB0);
    if (obj) {
        obj = fn_1_94F0(obj);
    }
}

/* from m716DLL/game:fn_1_1DDC */
void fn_1_6BB4(M726_GAME *game)
{
    fn_1_291F4(&game->thread, 0);
    fn_1_1B138();
    fn_1_212CC();
    MgActorExec();
}

static inline void M726_GTimerSet(M726_GAME *game, M726_PATH *gt)
{
    if (game->gtimer != gt) {
        fn_1_F390(game->gtimer, 1);
        game->gtimer = gt;
    }
}

/* The game's script: three seconds of intro, the start sign, 30 seconds of play (or until
   the game ends), the result for two seconds, then the winners and the exit. */
void fn_1_6BF0(M726_GAME *game)
{
    M726_PATH *gt;
    M726_THREAD *th;
    s32 stream;
    s32 winner;
    s32 i;

    gt = fn_1_16E68(4);
    if (gt) {
        gt = fn_1_F2B0(gt);
    }
    M726_GTimerSet(game, gt);
    fn_1_24558();
    fn_1_1BAAC(0, 0, 0.0f);
    for (i = 0; i < 180; i++) {
        fn_1_29278(&game->thread, 0);
    }
    Hu3DZClearLayerSet(5);
    stream = HuAudBGMPlay(0x39);
    fn_1_241BC();
    fn_1_1BAAC(0, 1, 0.0f);
    while (!fn_1_2427C()) {
        fn_1_29278(&game->thread, 0);
    }
    fn_1_1BAAC(0, 2, 0.0f);
    fn_1_29860(game->timer, 1800, 0, 0);
    fn_1_29A08(game->timer, 1);
    if (game->gtimer != NULL) {
        fn_1_F390(game->gtimer, 1);
        game->gtimer = NULL;
    }
    while (!fn_1_6E94(game)) {
        fn_1_29278(&game->thread, 0);
    }
    HuAudSStreamFadeOut(stream, 1000);
    fn_1_1BAAC(0, 4, 0.0f);
    fn_1_29ABC(game->timer);
    fn_1_2421C();
    winner = fn_1_7138(game);
    for (i = 0; i < 120.0; i++) {
        fn_1_29278(&game->thread, 0);
    }
    th = game ? &game->thread : NULL;
    fn_1_245D8(th);
    fn_1_1B7E8(0, 5, (s32)&winner, 0.0f);
    th = game ? &game->thread : NULL;
    fn_1_24638(th);
    HuAudJinglePlay(0x68);
    fn_1_1B7E8(0, 6, (s32)&winner, 0.0f);
    fn_1_242F8();
    for (i = 0; i < 240; i++) {
        fn_1_29278(&game->thread, 0);
    }
    fn_1_245B0();
    while (TRUE) {
        fn_1_29278(&game->thread, -1);
    }
}

/* Whether the game is over: time is up, or only one player is left. */
u8 fn_1_6E94(M726_GAME *game)
{
    M726_VECTOR players;
    s32 n;
    s32 out;
    s32 i;

    if (!lbl_1_bss_28) {
        lbl_1_bss_24 = 0.0f;
        lbl_1_bss_28 = TRUE;
    }
    lbl_1_bss_24 += 0.016666666666666666;
    if (fn_1_29B54(game->timer)) {
        return TRUE;
    }
    M726_VecInit(&players);
    fn_1_2180C(1, &players);
    n = players.size;
    out = 0;
    for (i = 0; i < n; i++) {
        if (!((M726_GPLAYER **)players.data)[i]->active) {
            out++;
        }
    }
    if (out == 3) {
        if (players.data) {
            fn_1_16F68(players.data);
        }
        return TRUE;
    }
    if (players.data) {
        fn_1_16F68(players.data);
    }
    return FALSE;
}

/* from m727DLL/scorebox:fn_1_2343C */
M726_VECTOR *fn_1_700C(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M726_VecData(vec)) {
            M726_VecFree(vec);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

/* from m727DLL/scorebox:fn_1_23500 */
M726_VECTOR *fn_1_70A0(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M726_VecData(vec)) {
            M726_VecFree(vec);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

void fn_1_712C(void *obj) { }

u8 fn_1_7130(M726_GAME *game)
{
    return TRUE;
}

/* The result: how many runners (role 1) are out. */
s32 fn_1_7138(M726_GAME *game)
{
    M726_VECTOR players;
    M726_GPLAYER *gp;
    s32 n;
    s32 out;
    s32 i;

    M726_VecInit(&players);
    fn_1_2180C(1, &players);
    n = players.size;
    out = 0;
    for (i = 0; i < n; i++) {
        gp = ((M726_GPLAYER **)players.data)[i];
        if (gp->role != 0 && !gp->active) {
            out++;
        }
    }
    if (players.data) {
        fn_1_16F68(players.data);
    }
    return out;
}

/* from m716DLL/game:fn_1_2154 */
M726_WORLD **fn_1_7200(M726_WORLD **owner, s16 del)
{
    M726_WORLD *world;

    if (owner) {
        world = *owner;
        if (world) {
            fn_1_5ACC(&world->factory, -1);
            fn_1_20E18(&world->man, -1);
            fn_1_1B034(&world->events, -1);
            fn_1_16F68(world);
        }
        if (del > 0) {
            fn_1_16F68(owner);
        }
    }
    return owner;
}

/* from m777DLL/game:fn_1_6F88 */
M726_TIMER **fn_1_728C(M726_TIMER **ptr, s16 del)
{
    if (ptr) {
        fn_1_2980C(*ptr, 1);
        if (del > 0) {
            fn_1_16F68(ptr);
        }
    }
    return ptr;
}

/* from m777DLL/game:fn_1_6F88 */
M726_PATH **fn_1_72E4(M726_PATH **ptr, s16 del)
{
    if (ptr) {
        fn_1_F390(*ptr, 1);
        if (del > 0) {
            fn_1_16F68(ptr);
        }
    }
    return ptr;
}

/* from m727DLL/game:fn_1_60 */
void fn_1_733C(void)
{
    lbl_1_bss_18 = fn_1_73D0(2);
    lbl_1_bss_1C = fn_1_73BC(3.5);
    lbl_1_bss_20 = fn_1_73BC(3.5);
}

/* from m727DLL/game:fn_1_E0 */
double fn_1_73BC(double sec)
{
    return 60.0 * sec;
}

s32 fn_1_73D0(s32 sec)
{
    return sec * 60;
}

asm void fn_1_73D8(void)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_6BF0
}

asm void fn_1_73E0(void)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_6A10
}

/* A chaser: its model, events 7 and 5, its pace by number (48, 78, 90), its motions, and a
   light of its own. */
M726_CHASER *fn_1_73E8(M726_CHASER *ch, u32 dataNum, s32 no)
{
    M726_BOUND bound;
    M726_FACTORY *factory;
    HuVecF pos;
    HuVecF dir;
    HuVecF amb;
    GXColor color;
    s16 id;
    s32 i;

    fn_1_26430(&ch->mm, dataNum);
    fn_1_20BC0(&ch->listener, 2);
    ch->vtbl = lbl_1_data_384;
    ch->listener.vtbl = lbl_1_data_384 + 2;
    ch->f50 = 16.666666f;
    ch->f60 = 1.01f;
    ch->s64 = -1;
    ch->no = no;
    ch->s9C = 0;
    ch->motion = -1;
    ch->bA4 = FALSE;
    ch->fB4 = 0.0f;
    fn_1_1FEF0(&ch->disp, 0);
    bound.ptmf = lbl_1_data_308;
    bound.obj = ch;
    fn_1_9378(&ch->disp, &bound, 7);
    bound.ptmf = lbl_1_data_314;
    bound.obj = ch;
    fn_1_9378(&ch->disp, &bound, 5);
    ch->pos.x = 0.0f;
    ch->pos.y = 0.0f;
    ch->pos.z = 0.0f;
    ch->vel.x = 0.0f;
    ch->vel.y = 0.0f;
    ch->vel.z = 0.0f;
    ch->rot.x = 0.0f;
    ch->rot.y = 0.0f;
    ch->rot.z = 0.0f;
    ch->f54 = 0.0f;
    ch->f58 = 0.0f;
    ch->f5C = 0.0f;
    ch->v68.x = 0.0f;
    ch->v68.y = 0.0f;
    ch->v68.z = 0.0f;
    ch->v74.x = 0.0f;
    ch->v74.y = 0.0f;
    ch->v74.z = 0.0f;
    ch->v80.x = 0.0f;
    ch->v80.y = 0.0f;
    ch->v80.z = 0.0f;
    ch->v8C.x = 0.0f;
    ch->v8C.y = 0.0f;
    ch->v8C.z = 0.0f;
    ch->f54 = 12.0f;
    ch->f58 = 12.0f;
    fn_1_24D3C(&ch->mm.model, 1);
    fn_1_25794(&ch->mm.model);
    fn_1_250D0(&ch->mm.model, 6);
    fn_1_24E5C(&ch->mm.model, &ch->pos);
    fn_1_24EEC(&ch->mm.model, &ch->rot);
    fn_1_24EEC(&ch->mm.model, &ch->rot2);
    ch->fA8 = 0.0f;
    switch (ch->no) {
        case 1:
            ch->fAC = 48.0f;
            break;
        case 2:
            ch->fAC = 78.0f;
            break;
        case 3:
            ch->fAC = 90.0f;
            break;
        default:
            ch->fAC = 0.0f;
            break;
    }
    ch->fB0 = 1.6666666f;
    ch->state = lbl_1_data_320;
    fn_1_266E8(&ch->mm, (u32 *)lbl_1_rodata_678, 3);
    fn_1_7A04(ch, 0x68000A, TRUE, 8.0f);
    ch->motion = -1;
    fn_1_7A04(ch, 0x68000A, TRUE, 8.0f);
    factory = lbl_1_bss_14;
    for (i = 0; i < 2; i++) {
        id = ch->mm.model.id;
        Hu3DModelLightBitReset(id, factory->lights[i]);
    }
    pos = lbl_1_rodata_708;
    dir = lbl_1_rodata_714;
    color = lbl_1_rodata_720;
    id = ch->mm.model.id;
    ch->light = Hu3DLLightCreateV(id, &pos, &dir, &color);
    Hu3DLLightStaticSet(id, ch->light, TRUE);
    Hu3DLLightInfinitytSet(id, ch->light);
    amb = lbl_1_rodata_724;
    fn_1_25238(&ch->mm.model, &amb);
    return ch;
}

/* Plays a motion unless it is already playing. */
void fn_1_7A04(M726_CHASER *ch, u32 motion, u8 loop, float start)
{
    u32 attr;

    if (ch->motion != motion) {
        if (!loop) {
            attr = 0;
        } else {
            attr = 0x40000001;
        }
        fn_1_268A0(&ch->mm, motion, start, 8.0f, attr);
        ch->motion = motion;
    }
}

/* M726_CHASER destructor */
M726_CHASER *fn_1_7A94(M726_CHASER *ch, s16 del)
{
    s16 id;

    if (ch) {
        ch->vtbl = lbl_1_data_384;
        ch->listener.vtbl = lbl_1_data_384 + 2;
        id = ch->mm.model.id;
        Hu3DLLightKill(id, ch->light);
        fn_1_1FF84(&ch->disp, -1);
        fn_1_20C9C(&ch->listener, 0);
        fn_1_265C0(&ch->mm, 0);
        if (del > 0) {
            fn_1_16F68(ch);
        }
    }
    return ch;
}

void fn_1_7B3C(M726_CHASER *ch)
{
    if (fn_1_16D20(&ch->state)) {
        M726_CALLPTMF1(ch->state, ch);
    }
}

void fn_1_7B84(void *obj) { }

/* The chaser's work: 0 fly in until over the board, 1 home in above its target player, 2
   turn to face it and lower the player onto its own spot, 3 level out and carry the player
   back inside the board, 4-6 carry the player as the round goes. */
void fn_1_7B88(M726_CHASER *ch)
{
    M726_BOARD *board = lbl_1_bss_0;
    M726_GPLAYER *gp;
    HuVecF d;
    HuVecF target;
    HuVecF ang;
    HuVecF step;
    HuVecF off;
    HuVecF g;
    HuVecF e;
    HuVecF r;
    HuVecF p;
    HuVecF q;
    Mtx m;
    Mtx mx;
    float zero;
    float x;
    float z;
    s32 idx;

    idx = fn_1_9D60(board, ch->no);
    gp = *(M726_GPLAYER **)fn_1_442C(&board->players, idx);
    PSVECSubtract(&ch->v80, &ch->pos, &d);
    target = ch->v80;
    if (ch->s9C == 0 || ch->s9C == 1) {
        ang.x = 0.0f;
        ang.y = 0.0f;
        ang.z = 0.0f;
        ang.y = fn_1_C0(&d);
        ang.x = fabs(fn_1_118(&d)) - 90.0;
        if (!fn_1_52C(&ch->rot.y, &ang.y, &ch->f58)) {
            ch->f58 *= ch->f60;
        }
        fn_1_52C(&ch->rot.x, &ang.x, &ch->f54);
        step.x = 0.0f;
        step.y = 0.0f;
        step.z = ch->f50;
        PSMTXRotRad(m, 'y', 0.017453292f * ch->rot.y);
        PSMTXRotRad(mx, 'x', 0.017453292f * ch->rot.x);
        PSMTXConcat(m, mx, m);
        PSMTXMultVec(m, &step, &step);
        PSVECAdd(&ch->pos, &step, &ch->pos);
    }
    if (ch->s9C == 4) {
        if (!fn_1_0(&d)) {
            PSVECNormalize(&d, &step);
        }
        PSVECScale(&step, &step, ch->f50);
        PSVECAdd(&ch->pos, &step, &ch->pos);
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = 0.0f;
        off.y -= 100.0f;
        fn_1_F15C(gp, &g);
        PSVECAdd(&ch->pos, &off, &off);
        PSVECSubtract(&off, &g, &off);
        gp->pos = off;
    }
    if (ch->s9C == 6) {
        step.x = 0.0f;
        step.y = 0.0f;
        step.z = ch->f50;
        PSMTXRotRad(m, 'y', 0.017453292f * ch->rot.y);
        PSMTXMultVec(m, &step, &step);
        PSVECAdd(&ch->pos, &step, &ch->pos);
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = 0.0f;
        off.y -= 100.0f;
        PSMTXMultVec(m, &off, &off);
        fn_1_F15C(gp, &g);
        PSVECAdd(&ch->pos, &off, &off);
        PSVECSubtract(&off, &g, &off);
        r = ch->rot;
        r.x = 0.0f;
        gp->pos = off;
        gp->rot = r;
    }
    switch (ch->s9C) {
        case 0:
            if (fabs(ch->pos.x) <= 675.0 && fabs(ch->pos.z) <= 500.0) {
                ch->v80 = ch->v68;
                ch->v68.y = 170.0f;
                ch->s9C++;
            }
            break;
        case 1:
            ch->v68 = gp->pos;
            ch->v80.x = ch->v68.x;
            ch->v80.y = 170.0f;
            ch->v80.z = ch->v68.z;
            PSVECSubtract(&ch->pos, &ch->v80, &e);
            if (ch->f50 > 8.333333333333334 && PSVECMag(&e) <= 1000.0f) {
                ch->f50 = 16.666666666666668 * (PSVECMag(&e) / 1000.0f);
            }
            if (PSVECMag(&d) <= 30.000002f) {
                ch->f58 = 12.0f;
                ch->s9C++;
                ch->f50 = 16.666666f;
                fn_1_1B7E8(0, 8, (s32)&ch->no, 0.0f);
            }
            break;
        case 2:
            if (fn_1_52C(&ch->rot.y, &ch->v8C.y, &ch->f58)) {
                off.x = 0.0f;
                off.y = 0.0f;
                off.z = 0.0f;
                fn_1_F15C(gp, &g);
                p = gp->pos;
                PSVECAdd(&p, &g, &q);
                off.y -= 100.0f;
                PSVECAdd(&off, &ch->pos, &off);
                PSVECSubtract(&off, &q, &e);
                if (!fn_1_0(&e)) {
                    PSVECNormalize(&e, &step);
                }
                PSVECScale(&step, &step, 5.0f);
                PSVECAdd(&p, &step, &p);
                gp->pos = p;
                if (!(PSVECMag(&e) > 5.0f)) {
                    if (ch->motion != 0x68000C) {
                        fn_1_268A0(&ch->mm, 0x68000C, 8.0f, 0.0f, 0x40000001);
                        ch->motion = 0x68000C;
                    }
                    ch->s9C++;
                }
            }
            break;
        case 3:
            zero = 0.0f;
            if (ch->rot.x > 30.0f) {
                ch->rot.x = 30.0f;
            }
            if (ch->rot.x < -30.0f) {
                ch->rot.x = -30.0f;
            }
            if (fn_1_52C(&ch->rot.x, &zero, &ch->f54)) {
                off.x = 0.0f;
                off.y = 0.0f;
                off.z = 0.0f;
                off.y -= 100.0f;
                PSMTXRotRad(m, 'y', 0.017453292f * ch->rot.y);
                PSMTXMultVec(m, &off, &off);
                fn_1_F15C(gp, &g);
                PSVECAdd(&ch->pos, &off, &off);
                PSVECSubtract(&off, &g, &off);
                gp->pos = off;
                z = M726_Clamp(ch->pos.z, 500.0f);
                x = M726_Clamp(ch->pos.x, 675.0f);
                ch->v80.x = x;
                ch->v80.y = 1500.0f;
                ch->v80.z = z;
                ch->s9C++;
            }
            break;
        case 4:
            if (ch->pos.y >= 1500.0f) {
                HuVecF sum;
                HuVecF other;
                s32 n = 0;
                s32 k;

                sum.x = 0.0f;
                sum.y = 0.0f;
                sum.z = 0.0f;
                for (k = 1; k < 4; k++) {
                    if (ch->no != k && board->chActive[k - 1]) {
                        other = board->chPos[k - 1];
                        PSVECAdd(&sum, &other, &sum);
                        n++;
                    }
                }
                if (n > 0) {
                    double sz = sum.z / n;
                    double sx = sum.x / n;
                    sum.x = sx;
                    sum.y = 1500.0f;
                    sum.z = sz;
                }
                else {
                    sum.x = 0.0f;
                    sum.y = 1500.0f;
                    sum.z = 0.0f;
                }
                PSVECSubtract(&ch->pos, &sum, &e);
                ch->fB4 = fn_1_C0(&e);
                ch->s9C++;
            }
            break;
        case 5:
            if (!fn_1_52C(&ch->rot.y, &ch->fB4, &ch->f58)) {
                gp->rot = ch->rot;
            }
            else {
                ch->s9C++;
            }
            break;
        case 6:
            if (fabs(ch->pos.x) >= 1500.0 || fabs(ch->pos.z) >= 1500.0) {
                M726_SETSTATE(ch, lbl_1_data_32C);
                fn_1_24D3C(&ch->mm.model, 1);
                ch->bA4 = FALSE;
            }
            break;
    }
    r = ch->rot;
    if (r.x > 30.0f) {
        r.x = 30.0f;
    }
    if (r.x < -30.0f) {
        r.x = -30.0f;
    }
    fn_1_24E5C(&ch->mm.model, &ch->pos);
    fn_1_24EEC(&ch->mm.model, &r);
}

/* The chaser's lift: after its delay (by number) it rises, faster each frame, carrying its
   player, until 700 up; then it is gone. */
void fn_1_89BC(M726_CHASER *ch)
{
    M726_BOARD *board = lbl_1_bss_0;
    M726_GPLAYER *gp;
    HuVecF off;
    HuVecF g;
    s32 idx;

    idx = fn_1_9D60(board, ch->no);
    gp = *(M726_GPLAYER **)fn_1_442C(&board->players, idx);
    if (ch->fA8 > ch->fAC) {
        if (ch->pos.y <= 700.0f) {
            ch->pos.y += ch->fB0;
            fn_1_24E5C(&ch->mm.model, &ch->pos);
            if (ch->fB0 <= 10.0) {
                ch->fB0 *= 1.1f;
            }
        }
        else {
            M726_SETSTATE(ch, lbl_1_data_354);
            fn_1_24D3C(&ch->mm.model, 1);
        }
    }
    else {
        ch->fA8 += 1.0f;
    }
    off.x = 0.0f;
    off.y = 0.0f;
    off.z = 0.0f;
    off.z += 20.0f;
    off.y -= 20.0f;
    fn_1_F15C(gp, &g);
    PSVECAdd(&ch->pos, &off, &off);
    PSVECSubtract(&off, &g, &off);
    gp->pos = off;
}

/* Event 7 (a player hit for this chaser): it enters from the nearest free entry point to
   the target's spot and starts flying in. */
void fn_1_8BAC(M726_CHASER *ch, M726_EVMSG *msg)
{
    M726_BOARD *board;
    HuVecF e;
    float best;
    float x;
    float z;
    s32 idx;
    s32 i;
    s32 k;
    u8 ok;

    if (ch->no != *(s32 *)msg->p2) {
        return;
    }
    board = lbl_1_bss_0;
    idx = fn_1_9D60(board, ch->no);
    ch->v68 = board->spots[idx];
    ch->v8C.y = board->rotY[idx];
    ch->v68.y = 1500.0f;
    best = 5000.0f;
    for (i = 0; i < 11; i++) {
        ok = TRUE;
        PSVECSubtract(&ch->v68, &lbl_1_rodata_684[i], &e);
        if (!(PSVECMag(&e) > best)) {
            for (k = 1; k < 4; k++) {
                if (ch->no != k && i == board->chEntry[k - 1]) {
                    break;
                }
            }
            if (k == 4) {
                best = PSVECMag(&e);
                ch->pos.x = lbl_1_rodata_684[i].x;
                ch->pos.y = lbl_1_rodata_684[i].y;
                ch->pos.z = lbl_1_rodata_684[i].z;
                ch->s64 = i;
            }
        }
    }
    z = M726_Clamp(ch->pos.z, 500.0f);
    x = M726_Clamp(ch->pos.x, 675.0f);
    ch->v74.x = x;
    ch->v74.y = ch->pos.y;
    ch->v74.z = z;
    ch->v68.y = 170.0f;
    if (ch->pos.x >= 1500.0f) {
        ch->rot.y = -90.0f;
    }
    else if (ch->pos.x <= -1500.0f) {
        ch->rot.y = 90.0f;
    }
    else if (ch->pos.z >= 1500.0f) {
        ch->rot.y = 180.0f;
    }
    else {
        ch->rot.y = 0.0f;
    }
    ch->v80 = ch->v74;
    fn_1_24E5C(&ch->mm.model, &ch->pos);
    fn_1_24EEC(&ch->mm.model, &ch->rot);
    ch->bA4 = TRUE;
    fn_1_24D74(&ch->mm.model, 1);
    M726_SETSTATE(ch, lbl_1_data_360);
    if (ch->motion != 0x68000B) {
        fn_1_268A0(&ch->mm, 0x68000B, 8.0f, 0.0f, 0x40000001);
        ch->motion = 0x68000B;
    }
}

/* Event 5 (the round's end): with the result 3 each chaser lines up in front (x = 200 by
   number) holding its player, then waits; otherwise it is hidden. */
void fn_1_90A4(M726_CHASER *ch, M726_EVMSG *msg)
{
    M726_BOARD *board;
    M726_GPLAYER *gp;
    HuVecF off;
    HuVecF g;
    s32 result;
    s32 idx;

    result = *(s32 *)msg->p2;
    board = lbl_1_bss_0;
    idx = fn_1_9D60(board, ch->no);
    gp = *(M726_GPLAYER **)fn_1_442C(&board->players, idx);
    if (result == 3) {
        ch->pos.x = 100.0f * (2.0f * (ch->no - 2));
        ch->pos.y = 170.0f;
        ch->pos.z = -460.0f;
        ch->rot.x = 0.0f;
        ch->rot.y = 0.0f;
        ch->rot.z = 0.0f;
        fn_1_24E5C(&ch->mm.model, &ch->pos);
        fn_1_24EEC(&ch->mm.model, &ch->rot);
        if (ch->motion != 0x68000C) {
            fn_1_268A0(&ch->mm, 0x68000C, 0.0f, 0.0f, 0x40000001);
            ch->motion = 0x68000C;
        }
        fn_1_24D74(&ch->mm.model, 1);
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = 0.0f;
        off.z += 20.0f;
        off.y -= 20.0f;
        fn_1_F15C(gp, &g);
        PSVECAdd(&ch->pos, &off, &off);
        PSVECSubtract(&off, &g, &off);
        gp->pos = off;
        M726_SETSTATE(ch, lbl_1_data_36C);
    }
    else {
        fn_1_24D3C(&ch->mm.model, 1);
        fn_1_250D0(&ch->mm.model, 6);
        M726_SETSTATE(ch, lbl_1_data_378);
    }
}

/* from m716DLL/game:fn_1_ABC */
void fn_1_9378(M726_EVDISPATCH *disp, M726_BOUND *bound, s32 key)
{
    M726_PTMFHANDLER *handler = fn_1_16E68(sizeof(M726_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_214;
        handler->vtbl = lbl_1_data_3C4;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_200C4(disp, (M726_EVHANDLER *)handler, key);
}

/* from m716DLL/game:fn_1_C30 */
void fn_1_9428(M726_PTMFHANDLER *handler, M726_EVMSG *msg)
{
    M726_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

asm void fn_1_9474(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_7B3C
}

asm void fn_1_947C(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_7A94
}

/* from m777DLL/game:fn_1_183C */
M726_PTMFHANDLER *fn_1_9484(M726_PTMFHANDLER *in, s16 del)
{
    if (in) {
        in->vtbl = lbl_1_data_3C4;
        if (in) {
            in->vtbl = lbl_1_data_214;
        }
        if (del > 0) {
            fn_1_16F68(in);
        }
    }
    return in;
}

/* The board (0xB0; event id 4, vtbl lbl_1_data_3D8): the players, their spots and the
   chasers' places. */
M726_BOARD *fn_1_94F0(M726_BOARD *board)
{
    u8 *base;

    fn_1_20BC0(&board->listener, 4);
    base = (u8 *)&board->players;
    if (base) {
        base -= 0x10;
    }
    lbl_1_bss_0 = (M726_BOARD *)base;
    board->listener.vtbl = lbl_1_data_3D8;
    M726_VecInit(&board->players);
    M726_VecInit(&board->chasers);
    fn_1_98F0(board);
    return board;
}

/* from m727DLL/scorebox:fn_1_2343C */
M726_VECTOR *fn_1_95A0(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M726_VecData(vec)) {
            M726_VecFree(vec);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

/* from m727DLL/scorebox:fn_1_23500 */
M726_VECTOR *fn_1_9634(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M726_VecData(vec)) {
            M726_VecFree(vec);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

/* from m727DLL/scorebox:fn_1_2343C */
M726_VECTOR *fn_1_96C0(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M726_VecData(vec)) {
            M726_VecFree(vec);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

/* from m727DLL/scorebox:fn_1_23500 */
M726_VECTOR *fn_1_9754(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M726_VecData(vec)) {
            M726_VecFree(vec);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

/* M726_BOARD destructor */
M726_BOARD *fn_1_97E0(M726_BOARD *obj, s16 del)
{
    if (obj) {
        obj->listener.vtbl = lbl_1_data_3D8;
        if (&obj->chasers && &obj->chasers && &obj->chasers && M726_VecData(&obj->chasers)) {
            M726_VecFree(&obj->chasers);
        }
        if (&obj->players && &obj->players && &obj->players && M726_VecData(&obj->players)) {
            M726_VecFree(&obj->players);
        }
        if (&obj->players) {
            lbl_1_bss_0 = NULL;
        }
        fn_1_20C9C(&obj->listener, 0);
        if (del > 0) {
            fn_1_16F68(obj);
        }
    }
    return obj;
}

/* Takes in the players (event id 1): their places, headings and roles become their spots. */
void fn_1_98F0(M726_BOARD *board)
{
    M726_VECTOR list;
    M726_GPLAYER *gp;
    s32 i;

    M726_VecInit(&list);
    fn_1_2180C(1, &list);
    for (i = 0; i < 4; i++) {
        gp = ((M726_GPLAYER **)list.data)[i];
        board->spots[i].x = gp->pos.x;
        board->spots[i].y = gp->pos.y;
        board->spots[i].z = gp->pos.z;
        board->rotY[i] = gp->rot.y;
        board->roles[i] = gp->role;
        board->present[i] = TRUE;
        fn_1_44A4(&board->players, (u32 *)board->players.data + board->players.size, 1, (u32 *)&gp);
    }
    if (list.data) {
        fn_1_16F68(list.data);
    }
}

/* Takes in the chasers' places (the loop starts past its end here). */
void fn_1_9A28(M726_BOARD *board)
{
    M726_VECTOR list;
    M726_CHASER *ch;
    s32 entry;
    s32 i;

    M726_VecInit(&list);
    fn_1_2180C(2, &list);
    for (i = 3; i < 3; i++) {
        ch = (M726_CHASER *)((u8 *)((M726_LISTENER **)list.data)[i] ? (u8 *)((M726_LISTENER **)list.data)[i] - 0x10 : NULL);
        board->chPos[i].x = ch->pos.x;
        board->chPos[i].y = ch->pos.y;
        board->chPos[i].z = ch->pos.z;
        board->chActive[i] = ch->bA4;
        entry = board->chEntry[i];
        entry = ch->s64;
    }
    if (list.data) {
        fn_1_16F68(list.data);
    }
}

/* Update: refresh the players and the chasers. */
void fn_1_9B28(M726_BOARD *obj)
{
    fn_1_9B60(obj);
    fn_1_9C60(obj);
}

/* Takes in the players' places, headings, roles and whether each is still in. */
void fn_1_9B60(M726_BOARD *board)
{
    M726_VECTOR list;
    M726_GPLAYER *gp;
    s32 i;

    M726_VecInit(&list);
    fn_1_2180C(1, &list);
    for (i = 0; i < 4; i++) {
        gp = ((M726_GPLAYER **)list.data)[i];
        board->spots[i].x = gp->pos.x;
        board->spots[i].y = gp->pos.y;
        board->spots[i].z = gp->pos.z;
        board->rotY[i] = gp->rot.y;
        board->roles[i] = gp->role;
        board->present[i] = gp->active;
    }
    if (list.data) {
        fn_1_16F68(list.data);
    }
}

/* Takes in the chasers' places and whether each is out. */
void fn_1_9C60(M726_BOARD *board)
{
    M726_VECTOR list;
    M726_CHASER *ch;
    s32 entry;
    s32 i;

    M726_VecInit(&list);
    fn_1_2180C(2, &list);
    for (i = 0; i < 3; i++) {
        ch = (M726_CHASER *)((u8 *)((M726_LISTENER **)list.data)[i] ? (u8 *)((M726_LISTENER **)list.data)[i] - 0x10 : NULL);
        board->chPos[i].x = ch->pos.x;
        board->chPos[i].y = ch->pos.y;
        board->chPos[i].z = ch->pos.z;
        board->chActive[i] = ch->bA4;
        entry = board->chEntry[i];
        entry = ch->s64;
    }
    if (list.data) {
        fn_1_16F68(list.data);
    }
}

/* The player slot with a role. */
s32 fn_1_9D60(M726_BOARD *board, s32 role)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (board->roles[i] == role) {
            break;
        }
    }
    return i;
}

/* from m727DLL/game:fn_1_14FC */
void *fn_1_9DA0(void *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_0 = NULL;
        if (del > 0) {
            fn_1_16F68(tree);
        }
    }
    return tree;
}

static inline void M726_PathAdd(M726_SPOT *spot, HuVecF *p)
{
    M726_PATHPT pt;
    pt.base = *p;
    pt.pos = pt.base;
    fn_1_B30C(&spot->path, (M726_PATHPT *)spot->path.data + spot->path.size, 1, &pt);
}

/* The spotlight: a point light (radius 100) and a loop path of 16 points on an ellipse
   around (0, 0, 200) after its start point. */
M726_SPOT *fn_1_9DFC(M726_SPOT *spot)
{
    M726_BOUND bound;
    GXColor color;
    HuVecF aim;
    HuVecF dir;
    HuVecF p;
    float step;
    float a;
    u8 *base;
    s32 i;

    fn_1_20BC0(&spot->listener, 0);
    fn_1_23154(&spot->hook);
    spot->listener.vtbl = lbl_1_data_24C;
    spot->hook.vtbl = lbl_1_data_24C + 4;
    base = (u8 *)&spot->light;
    if (base) {
        base -= 0x18;
    }
    lbl_1_bss_10 = (M726_SPOT *)base;
    spot->listener.vtbl = lbl_1_data_49C;
    spot->hook.vtbl = lbl_1_data_49C + 4;
    spot->b40 = TRUE;
    spot->b54 = FALSE;
    M726_VecInit(&spot->path);
    fn_1_1FEF0(&spot->disp, 0);
    fn_1_1FEF0(&spot->disp2, 1);
    color = lbl_1_rodata_804;
    aim = lbl_1_rodata_808;
    spot->pos.x = 0.0f;
    spot->pos.y = 0.0f;
    spot->pos.z = 0.0f;
    spot->v48.x = 0.0f;
    spot->v48.y = 0.0f;
    spot->v48.z = 0.0f;
    spot->light = Hu3DGLightCreateV(&spot->pos, &aim, &color);
    Hu3DGLightPointSet(spot->light, 100.0f, 0.6f, 3);
    Hu3DGLightPosAimSetV(spot->light, &spot->pos, &aim);
    Hu3DGLightStaticSet(spot->light, TRUE);
    bound.ptmf = lbl_1_data_420;
    bound.obj = spot;
    fn_1_BC08(&spot->disp, &bound, 5);
    bound.ptmf = lbl_1_data_42C;
    bound.obj = spot;
    fn_1_BC08(&spot->disp, &bound, 2);
    spot->f30 = 0.0f;
    spot->s34 = 0;
    spot->s38 = 0;
    spot->f28 = 0.0f;
    dir = lbl_1_rodata_7F8;
    spot->f2C = fn_1_118(&dir) - 90.0f;
    spot->anim = *(ANIMDATA **)fn_1_442C(&lbl_1_bss_14->anims, 5);
    fn_1_BA30(&spot->path);
    p.x = 0.0f;
    p.y = 0.0f;
    p.z = 0.0f;
    M726_PathAdd(spot, &p);
    step = 12.0f;
    for (i = 0; i < 16; i++) {
        a = 3.141592653589793 * (step * i) / 180.0;
        p.x = 100.0 * (1.399999976158142 * cos(a));
        p.y = 100.0 * (0.699999988079071 * sin(a));
        p.z = 200.0 + 100.0 * sin(a);
        M726_PathAdd(spot, &p);
    }
    fn_1_250D0(&spot->hook.model, 7);
    spot->state = lbl_1_data_438;
    return spot;
}

/* from m727DLL/game:fn_1_105C */
M726_VECTOR *fn_1_A3FC(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_BA8C(vec, 0);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

/* from m727DLL/game:fn_1_27A4 */
M726_VECTOR *fn_1_A45C(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_BA8C(vec, 0);
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

/* M726_SPOT destructor */
M726_SPOT *fn_1_A4B4(M726_SPOT *spot, s16 del)
{
    if (spot) {
        spot->listener.vtbl = lbl_1_data_49C;
        spot->hook.vtbl = lbl_1_data_49C + 4;
        fn_1_BA30(&spot->path);
        Hu3DGLightKill(spot->light);
        fn_1_1FF84(&spot->disp2, -1);
        fn_1_1FF84(&spot->disp, -1);
        if (&spot->path && &spot->path) {
            fn_1_BA8C(&spot->path, 0);
        }
        if (&spot->light) {
            lbl_1_bss_10 = NULL;
        }
        if (spot) {
            spot->listener.vtbl = lbl_1_data_24C;
            spot->hook.vtbl = lbl_1_data_24C + 4;
            fn_1_231A8(&spot->hook, 0);
            fn_1_20C9C(&spot->listener, 0);
        }
        if (del > 0) {
            fn_1_16F68(spot);
        }
    }
    return spot;
}

/* Update: run the state, move the light above its place (turned by its heading), scroll
   the texture, and place the path's points in front of it, cut short by the walls. */
void fn_1_A5C0(M726_SPOT *spot)
{
    HuVecF off;
    HuVecF lp;
    HuVecF q;
    HuVecF w;
    MGACTOR_COLMAP_POLY hit;
    Mtx m;
    Mtx mx;
    Mtx my;
    M726_PATHPT *pt;
    s32 i;

    if (!spot->b40) {
        return;
    }
    if (fn_1_16D20(&spot->state)) {
        M726_CALLPTMF1(spot->state, spot);
    }
    off = lbl_1_rodata_860;
    lp.x = spot->pos.x;
    lp.y = 50.0f;
    lp.z = spot->pos.z;
    PSMTXRotRad(m, 'y', 0.017453292f * spot->f28);
    PSMTXMultVec(m, &off, &off);
    PSVECAdd(&lp, &off, &lp);
    Hu3DGLightPosSetV(spot->light, &lp, &lbl_1_data_444);
    q = lbl_1_rodata_86C;
    if (spot->v48.x > 1.0f) {
        spot->v48.x = 0.0f;
    }
    else {
        spot->v48.x += 0.0012500000496705372;
    }
    if (spot->v48.y > 1.0f) {
        spot->v48.y = 0.0f;
    }
    else {
        spot->v48.y += 0.0004999999888241291;
    }
    for (i = 0; i < 17; i++) {
        pt = fn_1_B294(&spot->path, i);
        PSMTXTrans(m, 0.0f, 25.0f, 55.0f);
        PSMTXRotRad(mx, 'x', 0.017453292f * spot->f2C);
        PSMTXRotRad(my, 'y', 0.017453292f * spot->f28);
        PSMTXConcat(m, mx, mx);
        PSMTXConcat(my, mx, mx);
        PSMTXMultVec(mx, &pt->base, &pt->pos);
        PSVECAdd(&pt->pos, &spot->pos, &w);
        if (MgActorColMapPolyGet(&spot->pos, &w, 2, &hit) == 1 && spot->b54 == TRUE) {
            w = hit.pos;
            PSVECSubtract(&w, &spot->pos, &pt->pos);
        }
    }
    spot->s38++;
}

/* Draw hook: the light's beam as a fan of the 17 path points (the first white, the rest
   pale yellow and clear), with the scrolling texture. */
void fn_1_A8C8(M726_SPOT *spot, Mtx *mtx)
{
    M726_FACTORY *factory;
    M726_PATHPT pt;
    Mtx tex;
    Mtx m;
    s32 i;

    if (!spot->b40) {
        return;
    }
    factory = lbl_1_bss_14;
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    HuSprTexLoad(spot->anim, 0, GX_TEXMAP0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetNumTexGens(1);
    PSMTXTrans(tex, spot->v48.x, spot->v48.y, spot->v48.z);
    GXLoadTexMtxImm(tex, GX_TEXMTX1, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_BACK);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    PSMTXTrans(m, spot->pos.x, spot->pos.y, spot->pos.z);
    PSMTXConcat(*mtx, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 17);
    for (i = 0; i < 17; i++) {
        pt = *fn_1_B9B8(&spot->path, i);
        GXPosition3f32(pt.pos.x, pt.pos.y, pt.pos.z);
        if (i == 0) {
            GXColor4u8(0xFF, 0xFF, 0xC4, 0xFF);
            GXTexCoord2f32(0.0f, 0.0f);
        }
        else {
            GXColor4u8(0xE0, 0xE0, 0x80, 0x00);
            GXTexCoord2f32(0.0125f * i, 0.2f);
        }
    }
}

/* Event 2: the walls start to cut the beam; the beam goes to layer 2. */
void fn_1_ACB4(M726_SPOT *spot, M726_EVMSG *msg)
{
    spot->b54 = TRUE;
    fn_1_250D0(&spot->hook.model, 2);
}

/* Event 5: the light goes out. */
void fn_1_ACF0(M726_SPOT *spot, M726_EVMSG *msg)
{
    Hu3DGLightKill(spot->light);
    M726_SETSTATE(spot, lbl_1_data_450);
    fn_1_250D0(&spot->hook.model, 7);
}

void fn_1_AD64(void *obj) { }

void fn_1_AD68(void *obj) { }

/* A point of the beam (0 to 16), or the light's place. */
HuVecF fn_1_AD6C(M726_SPOT *spot, s32 i)
{
    if (i > 16 || i < 0) {
        return spot->pos;
    }
    return fn_1_B294(&spot->path, i)->pos;
}

M726_LAMP *fn_1_ADFC(M726_LAMP *lamp)
{
    M726_BOUND bound;
    GXColor color;
    HuVecF aim;

    fn_1_20BC0(&lamp->listener, 0);
    lamp->listener.vtbl = lbl_1_data_48C;
    fn_1_1FEF0(&lamp->disp, 0);
    color = lbl_1_rodata_8A8;
    aim = lbl_1_rodata_8AC;
    lamp->pos.x = 0.0f;
    lamp->pos.y = 200.0f;
    lamp->pos.z = 1200.0f;
    lamp->power = 1.0f;
    lamp->time = 0;
    lamp->light = Hu3DGLightCreateV(&lamp->pos, &aim, &color);
    Hu3DGLightPointSet(lamp->light, 500.0f, lamp->power, 2);
    Hu3DGLightPosAimSetV(lamp->light, &lamp->pos, &aim);
    Hu3DGLightStaticSet(lamp->light, TRUE);
    bound.ptmf = lbl_1_data_45C;
    bound.obj = lamp;
    fn_1_BCB8(&lamp->disp, &bound, 0);
    lamp->state = lbl_1_data_468;
    return lamp;
}

/* M726_LAMP destructor */
M726_LAMP *fn_1_AFF4(M726_LAMP *lamp, s16 del)
{
    if (lamp) {
        lamp->listener.vtbl = lbl_1_data_48C;
        Hu3DGLightKill(lamp->light);
        fn_1_1FF84(&lamp->disp, -1);
        fn_1_20C9C(&lamp->listener, 0);
        if (del > 0) {
            fn_1_16F68(lamp);
        }
    }
    return lamp;
}

/* Update: run the state; while it has power the light keeps its strength, else the lamp
   deletes itself. */
void fn_1_B06C(M726_LAMP *lamp)
{
    if (fn_1_16D20(&lamp->state)) {
        M726_CALLPTMF1(lamp->state, lamp);
    }
    if (lamp->power > 0.0f) {
        Hu3DGLightPointSet(lamp->light, 500.0f, lamp->power, 2);
        lamp->time++;
    }
    else if (lamp) {
        ((void *(*)(M726_LAMP *, s16))lamp->listener.vtbl[2])(lamp, 1);
    }
}

void fn_1_B128(void *obj) { }

/* State: after three seconds the lamp fades out by 0.05 a frame. */
void fn_1_B12C(M726_LAMP *lamp)
{
    if (!(lamp->time <= 180.0f)) {
        lamp->power -= 0.05;
        if (!(lamp->power > 0.0f)) {
            lamp->power = 0.0f;
            M726_SETSTATE(lamp, lbl_1_data_474);
        }
    }
}

/* Event 0: start fading. */
void fn_1_B1F4(M726_LAMP *lamp, M726_EVMSG *msg)
{
    M726_SETSTATE(lamp, lbl_1_data_480);
}

/* from m727DLL/game:fn_1_14FC */
void *fn_1_B238(void *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_10 = NULL;
        if (del > 0) {
            fn_1_16F68(tree);
        }
    }
    return tree;
}

/* from m783DLL/game:fn_1_3E18 */
M726_PATHPT *fn_1_B294(M726_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M726_STDERR, lbl_1_data_4C0);
        fn_800F6464();
    }
    return (M726_PATHPT *)vec->data + i;
}

/* from m783DLL/game:fn_1_4470 */
void fn_1_B30C(M726_VECTOR *vec, M726_PATHPT *pos, s32 num, M726_PATHPT *value)
{
    M726_VectorInsert(vec, pos, num, value, sizeof(M726_PATHPT), 0x15555555);
}

/* from m783DLL/game:fn_1_3E18 */
M726_PATHPT *fn_1_B9B8(M726_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M726_STDERR, lbl_1_data_4C0);
        fn_800F6464();
    }
    return (M726_PATHPT *)vec->data + i;
}

/* vector<M726_PATHPT>::clear */
void fn_1_BA30(M726_VECTOR *vec)
{
    M726_PathClear(vec);
}

/* vector<M726_PATHPT> destructor */
M726_VECTOR *fn_1_BA8C(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        M726_PathClear(vec);
        if (M726_VecData(vec)) {
            M726_VecFree(vec);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

/* from m777DLL/game:fn_1_183C */
M726_PTMFHANDLER *fn_1_BB30(M726_PTMFHANDLER *in, s16 del)
{
    if (in) {
        in->vtbl = lbl_1_data_518;
        if (in) {
            in->vtbl = lbl_1_data_214;
        }
        if (del > 0) {
            fn_1_16F68(in);
        }
    }
    return in;
}

/* from m777DLL/game:fn_1_183C */
M726_PTMFHANDLER *fn_1_BB9C(M726_PTMFHANDLER *in, s16 del)
{
    if (in) {
        in->vtbl = lbl_1_data_528;
        if (in) {
            in->vtbl = lbl_1_data_214;
        }
        if (del > 0) {
            fn_1_16F68(in);
        }
    }
    return in;
}

/* from m716DLL/game:fn_1_ABC */
void fn_1_BC08(M726_EVDISPATCH *disp, M726_BOUND *bound, s32 key)
{
    M726_PTMFHANDLER *handler = fn_1_16E68(sizeof(M726_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_214;
        handler->vtbl = lbl_1_data_528;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_200C4(disp, (M726_EVHANDLER *)handler, key);
}

/* from m716DLL/game:fn_1_ABC */
void fn_1_BCB8(M726_EVDISPATCH *disp, M726_BOUND *bound, s32 key)
{
    M726_PTMFHANDLER *handler = fn_1_16E68(sizeof(M726_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_214;
        handler->vtbl = lbl_1_data_518;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_200C4(disp, (M726_EVHANDLER *)handler, key);
}

/* from m716DLL/game:fn_1_C30 */
void fn_1_BD68(M726_PTMFHANDLER *handler, M726_EVMSG *msg)
{
    M726_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* from m716DLL/game:fn_1_C30 */
void fn_1_BDB4(M726_PTMFHANDLER *handler, M726_EVMSG *msg)
{
    M726_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

asm void fn_1_BE00(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_A8C8
}

asm void fn_1_BE08(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_A4B4
}

/* from m716DLL/game:ObjectSetup */
void ObjectSetup(void)
{
    M726_GAME *game = fn_1_16E68(0x380);
    M726_GAME *made;
    if (game) {
        game = fn_1_6914(game);
    }
    made = game;
    fn_1_23E4C(&made->core);
}

/* from m727DLL/game:fn_1_60 */
void fn_1_BE68(void)
{
    lbl_1_bss_30 = fn_1_73D0(2);
    lbl_1_bss_34 = fn_1_73BC(3.5);
    lbl_1_bss_38 = fn_1_73BC(3.5);
}

/* The stage camera: camera 1 full screen, playing the intro motion 0x680004. */
M726_STAGE *fn_1_BEE8(M726_STAGE *stage)
{
    M726_BOUND bound;
    s16 motId;

    fn_1_20BC0(&stage->listener, 4);
    stage->listener.vtbl = lbl_1_data_55C;
    fn_1_1A80C(&stage->dbg);
    fn_1_1FEF0(&stage->disp, 0);
    bound.ptmf = lbl_1_data_538;
    bound.obj = stage;
    fn_1_C4D0(&stage->disp, &bound, 5);
    Hu3DCameraCreate(1);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    motId = Hu3DMotionCreate(HuDataSelHeapReadNum(0x680004, 0x10000000, HEAP_MODEL));
    stage->camModel = Hu3DModelCameraCreate(motId, 1);
    Hu3DCameraMotionStart(stage->camModel, 1);
    stage->motId = motId;
    fn_1_183CC(&stage->dbg.cam);
    stage->state = lbl_1_data_544;
    return stage;
}

/* from m716DLL/game:fn_1_3E64 */
void fn_1_C0CC(M726_STAGE *stage)
{
    if (fn_1_16D20(&stage->state)) {
        M726_CALLPTMF1(stage->state, stage);
    }
}

/* State: once the intro motion ends, keep camera 1's last place and drop the motion. */
void fn_1_C114(M726_STAGE *stage)
{
    HU3D_CAMERA *cam;
    M726_STAGECAM *sc;

    if (Hu3DMotionEndCheck(stage->camModel)) {
        cam = &Hu3DCamera[0];
        sc = &stage->sc;
        sc->basePos = *(HuVecF *)&cam->pos;
        sc->cam.pos = sc->basePos;
        sc->cam.up = *(HuVecF *)&cam->up;
        sc->baseTarget = *(HuVecF *)&cam->target;
        sc->cam.target = sc->baseTarget;
        sc->moved = FALSE;
        stage->sc2 = stage->sc;
        Hu3DModelKill(stage->motId);
        M726_SETSTATE(stage, lbl_1_data_550);
    }
}

/* State: show camera 1 from the kept place. */
void fn_1_C2E0(M726_STAGE *stage)
{
    fn_1_18584(&stage->sc.cam, 1);
}

/* Event 5: the result view, from (0, 350, 800). */
void fn_1_C310(M726_STAGE *stage, M726_EVMSG *msg)
{
    M726_STAGECAM *sc = &stage->sc;

    sc->cam.pos.x = 0.0f;
    sc->cam.pos.y = 350.0f;
    sc->cam.pos.z = 800.0f;
    sc->cam.target.x = 0.0f;
    sc->cam.target.y = 50.0f;
    sc->cam.target.z = 0.0f;
}

/* from m732DLL/game:fn_1_9BD4 */
void fn_1_C388(M726_STAGE *stage, float rate)
{
    M726_STAGECAM *sc = &stage->sc;
    HuVecF *pos = &sc->cam.pos;
    HuVecF *target = &sc->cam.target;
    pos->x = pos->x + rate * (sc->basePos.x - pos->x);
    pos->y = pos->y + rate * (sc->basePos.y - pos->y);
    pos->z = pos->z + rate * (sc->basePos.z - pos->z);
    target->x = target->x + rate * (sc->baseTarget.x - target->x);
    target->y = target->y + rate * (sc->baseTarget.y - target->y);
    target->z = target->z + rate * (sc->baseTarget.z - target->z);
}

/* M726_STAGE destructor */
M726_STAGE *fn_1_C460(M726_STAGE *stage, s16 del)
{
    if (stage) {
        stage->listener.vtbl = lbl_1_data_55C;
        fn_1_1FF84(&stage->disp, -1);
        fn_1_20C9C(&stage->listener, 0);
        if (del > 0) {
            fn_1_16F68(stage);
        }
    }
    return stage;
}

/* from m716DLL/game:fn_1_ABC */
void fn_1_C4D0(M726_EVDISPATCH *disp, M726_BOUND *bound, s32 key)
{
    M726_PTMFHANDLER *handler = fn_1_16E68(sizeof(M726_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_214;
        handler->vtbl = lbl_1_data_56C;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_200C4(disp, (M726_EVHANDLER *)handler, key);
}

/* from m777DLL/game:fn_1_183C */
M726_PTMFHANDLER *fn_1_C580(M726_PTMFHANDLER *in, s16 del)
{
    if (in) {
        in->vtbl = lbl_1_data_56C;
        if (in) {
            in->vtbl = lbl_1_data_214;
        }
        if (del > 0) {
            fn_1_16F68(in);
        }
    }
    return in;
}

/* from m716DLL/game:fn_1_C30 */
void fn_1_C5EC(M726_PTMFHANDLER *handler, M726_EVMSG *msg)
{
    M726_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

M726_FANFARE *fn_1_C638(M726_FANFARE *ff, u32 dataNum)
{
    fn_1_24890(&ff->model, dataNum);
    fn_1_20BC0(&ff->listener, 0);
    ff->vtbl = lbl_1_data_580;
    ff->listener.vtbl = lbl_1_data_580 + 2;
    ff->time = 0;
    ff->played1 = FALSE;
    ff->played2 = FALSE;
    ff->pos.x = 0.0f;
    ff->pos.y = 0.0f;
    ff->pos.z = 0.0f;
    fn_1_24E5C(&ff->model, &ff->pos);
    fn_1_250D0(&ff->model, 4);
    return ff;
}

/* from m727DLL/game:fn_1_105C */
M726_MODEL *fn_1_C6FC(M726_MODEL *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_24CF4(vec, -1);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

/* M726_FANFARE destructor */
M726_FANFARE *fn_1_C75C(M726_FANFARE *ff, s16 del)
{
    if (ff) {
        ff->vtbl = lbl_1_data_580;
        ff->listener.vtbl = lbl_1_data_580 + 2;
        fn_1_20C9C(&ff->listener, 0);
        if (ff && ff) {
            fn_1_24CF4(&ff->model, -1);
        }
        if (del > 0) {
            fn_1_16F68(ff);
        }
    }
    return ff;
}

/* Update: a sound after 6 frames and another after 195. */
void fn_1_C7EC(M726_FANFARE *ff)
{
    ff->time++;
    if (ff->time > 6.0f && !ff->played1) {
        HuAudFXPlay(0x5BD);
        ff->played1 = TRUE;
    }
    if (ff->time > 195.0f && !ff->played2) {
        HuAudFXPlay(0x5C0);
        ff->played2 = TRUE;
    }
}

M726_PROP *fn_1_C8D0(M726_PROP *prop, u32 dataNum)
{
    fn_1_24890(&prop->model, dataNum);
    prop->pos.x = 0.0f;
    prop->pos.y = 0.0f;
    prop->pos.z = 0.0f;
    fn_1_24E5C(&prop->model, &prop->pos);
    fn_1_250D0(&prop->model, 4);
    return prop;
}

/* from m777DLL/game:fn_1_C4 */
M726_MODEL *fn_1_C954(M726_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            if (model) {
                fn_1_24CF4(model, -1);
            }
        }
        if (del > 0) {
            fn_1_16F68(model);
        }
    }
    return model;
}

asm void fn_1_C9BC(void)
{
    nofralloc
    subi r3, r3, 0x4
    b fn_1_C7EC
}

asm void fn_1_C9C4(void)
{
    nofralloc
    subi r3, r3, 0x4
    b fn_1_C75C
}

/* The controller factory. */
M726_CTRL *fn_1_C9CC(M726_GPLAYER *player, s32 playerNo)
{
    return M726_CtrlCreate(player, playerNo);
}

/* A player: its controller (pad, or one of two computer kinds), its actor and its start. */
M726_GPLAYER *fn_1_CAD4(M726_GPLAYER *player, s32 role, const HuVecF *pos, s32 playerNo)
{
    M726_CTRL *ctrl;
    MGACTOR_PARAM param;
    u32 mots[17];

    fn_1_20BC0(&player->listener, 1);
    player->listener.vtbl = lbl_1_data_68C;
    player->playerNo = playerNo;
    player->role = role;
    player->caught = FALSE;
    player->ctrl = NULL;
    player->active = TRUE;
    player->unk48 = 0;
    player->unk4C = 0;
    player->unk50 = 0;
    player->prop = NULL;
    player->hasProp = FALSE;
    player->unk69 = FALSE;
    player->unk6C = 0.0f;
    player->unk70 = 0;
    player->effect = NULL;
    fn_1_1FEF0(&player->disp, 0);
    player->state = lbl_1_rodata_B20;
    player->motNo = -1;
    M726_VecInit(&player->mots);
    M726_Bind(&player->disp, lbl_1_data_5A0, player, 0);
    M726_Bind(&player->disp, lbl_1_data_5AC, player, 2);
    M726_Bind(&player->disp, lbl_1_data_5B8, player, 8);
    M726_Bind(&player->disp, lbl_1_data_5C4, player, 4);
    M726_Bind(&player->disp, lbl_1_data_5D0, player, 5);
    M726_Bind(&player->disp, lbl_1_data_5DC, player, 6);
    ctrl = M726_CtrlCreate(player, player->playerNo);
    if (player->ctrl != ctrl) {
        M726_CTRL *old = player->ctrl;
        if (old) {
            ((void *(*)(M726_CTRL *, s16))old->vtbl[2])(old, 1);
        }
        player->ctrl = ctrl;
    }
    param.height = 150.0f;
    param.radius = 60.000004f;
    param.param = player->playerNo;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = (int)player;
    param.narrowHook = (COL_NARROW_HOOK)fn_1_F09C;
    param.correctHook = (MGACTOR_CORRECT_HOOK)fn_1_F120;
    *(M726_MOTTBL *)mots = lbl_1_rodata_920;
    if (player->role != 0) {
        mots[0] = 0xB00000;
        mots[1] = 0xB00001;
        mots[2] = 0xB00002;
    }
    player->actor = MgPlayerCreate(player->playerNo, &param, 8, 1, 1, (unsigned int *)mots);
    player->model = player->actor->actor->mdlId;
    player->charNo = player->actor->charNo;
    CharEffectLayerSet(4);
    CharModelStepSet(player->charNo, 2);
    MgActorColMaskSet(player->actor->actor, 1);
    Hu3DModelShadowSet(player->model);
    Hu3DModelLayerSet(player->model, 4);
    MgPlayerAttrSet(player->actor, 1);
    player->pos.x = 0.0f;
    player->pos.y = 0.0f;
    player->pos.z = 2000.0f;
    player->rot.x = 0.0f;
    player->rot.y = 0.0f;
    player->rot.z = 0.0f;
    player->propPos.x = 0.0f;
    player->propPos.y = 0.0f;
    player->propPos.z = 0.0f;
    fn_1_E2FC(player);
    if (player->role == 0) {
        M726_MODEL *prop;
        player->rot.y = 180.0f;
        player->wait = 140;
        fn_1_E454(player, 5, 1, 8.0f);
        player->hasProp = TRUE;
        prop = fn_1_16E68(sizeof(M726_MODEL));
        if (prop) {
            prop = fn_1_24890(prop, 0x680012);
        }
        if (player->prop != prop) {
            M726_MODEL *old = player->prop;
            if (old) {
                if (old) {
                    fn_1_24CF4(old, -1);
                }
                fn_1_16F68(old);
            }
            player->prop = prop;
        }
        fn_1_250D0(player->prop, 2);
        fn_1_24D3C(player->prop, 1);
        fn_1_24E5C(player->prop, &player->propPos);
        fn_1_24EEC(player->prop, &player->rot);
    }
    else {
        M726_EFFECT *effect;
        player->wait = 210;
        fn_1_E454(player, 1, 1, 8.0f);
        effect = fn_1_16E68(sizeof(M726_EFFECT));
        if (effect) {
            effect = fn_1_4BD0(effect);
        }
        if (player->effect != effect) {
            M726_EFFECT *old = player->effect;
            if (old) {
                ((void *(*)(M726_EFFECT *, s16))old->listener.vtbl[2])(old, 1);
            }
            player->effect = effect;
        }
    }
    CharMotionUpdateSet(player->charNo, 0xB00018, 0);
    Hu3DModelPosSetV(player->model, &player->pos);
    Hu3DModelRotSet(player->model, 0.0f, player->rot.y, 0.0f);
    MgActorPosSet(player->actor->actor, &player->pos);
    MgActorRotYSet(player->actor->actor, player->rot.y);
    M726_SETSTATE(player, lbl_1_data_5E8);
    return player;
}

/* M726_GPLAYER destructor */
M726_GPLAYER *fn_1_D4BC(M726_GPLAYER *player, s16 del)
{
    if (player) {
        player->listener.vtbl = lbl_1_data_68C;
        MgPlayerColDisable(player->actor->actor);
        if (&player->mots && &player->mots && &player->mots && M726_VecData(&player->mots)) {
            M726_VecFree(&player->mots);
        }
        fn_1_1FF84(&player->disp, -1);
        if (&player->effect) {
            M726_EFFECT *effect = player->effect;
            if (effect) {
                ((void *(*)(M726_EFFECT *, s16))effect->listener.vtbl[2])(effect, 1);
            }
        }
        if (&player->prop) {
            M726_MODEL *prop = player->prop;
            if (prop) {
                if (prop) {
                    fn_1_24CF4(prop, -1);
                }
                fn_1_16F68(prop);
            }
        }
        if (&player->ctrl) {
            M726_CTRL *ctrl = player->ctrl;
            if (ctrl) {
                ((void *(*)(M726_CTRL *, s16))ctrl->vtbl[2])(ctrl, 1);
            }
        }
        fn_1_20C9C(&player->listener, 0);
        if (del > 0) {
            fn_1_16F68(player);
        }
    }
    return player;
}

/* Update: read the controller, run the state, and keep the chaser's effect over its head or
   the chased one's prop (and the spot) with it. */
void fn_1_D620(M726_GPLAYER *player)
{
    fn_1_878(player->ctrl);
    if (fn_1_16D20(&player->state)) {
        M726_CALLPTMF1(player->state, player);
    }
    if (player->role != 0) {
        float y = 50.0f + CharModelHeightGet(player->charNo);
        HuVecF pos;
        pos.x = player->pos.x;
        pos.y = player->pos.y + y;
        pos.z = player->pos.z;
        player->effect->pos = pos;
    }
    else if (player->hasProp) {
        M726_SPOT *spot;
        fn_1_F1CC(player, &player->propPos);
        fn_1_24E5C(player->prop, &player->propPos);
        fn_1_24EEC(player->prop, &player->rot);
        spot = lbl_1_bss_10;
        spot->f28 = player->rot.y;
        spot->pos = player->propPos;
    }
}

void fn_1_D7AC(void *obj) { }

/* State: walk in along the entry path, then turn to face the board. */
void fn_1_D7B0(M726_GPLAYER *player)
{
    HuVecF pos;
    HuVecF rot;
    float target;
    float speed;
    M726_PATH *path;

    MgActorPosGet(player->actor->actor, &pos);
    MgActorRotYGet(player->actor->actor, &rot.y);
    if (player->unk4C == 0) {
        path = lbl_1_bss_8;
        if (fn_1_F42C(path) < player->wait) {
            fn_1_F478(path, player->role, &pos, &rot);
            if (player->role == 0 || player->role == 2) {
                CharModelStepSet(player->charNo, 0);
            }
            else if ((fabs(pos.z) < 520.0 && fabs(pos.z) > 380.0) || fabs(pos.z) < 250.0) {
                CharModelStepSet(player->charNo, 0);
            }
            else {
                CharModelStepSet(player->charNo, 2);
            }
        }
        else if (player->role == 0) {
            fn_1_E454(player, 3, 1, 8.0f);
            M726_SETSTATE(player, lbl_1_data_5F4);
        }
        else {
            fn_1_E454(player, 1, 1, 8.0f);
            player->unk4C = 1;
        }
    }
    else if (player->unk4C == 1) {
        target = 0.0f;
        speed = 12.0f;
        rot = player->rot;
        if (fn_1_52C(&rot.y, &target, &speed)) {
            fn_1_E454(player, 0, 1, 8.0f);
            M726_SETSTATE(player, lbl_1_data_600);
        }
    }
    player->pos = pos;
    rot.x = rot.z = 0.0f;
    player->rot = rot;
    MgActorPosSetRaw(player->actor->actor, &pos);
    MgActorRotYSet(player->actor->actor, rot.y);
    Hu3DModelPosSetV(player->model, &pos);
    Hu3DModelRotSetV(player->model, &rot);
}

/* State: playing. A chaser catches its target when the target's light (its spot's path)
   reaches it from in front; the chased one counts the frames it stands still. */
void fn_1_DB70(M726_GPLAYER *player)
{
    HuVecF pos;
    HuVecF rot;
    HuVecF otherPos;
    HuVecF dir;
    HuVecF from;
    HuVecF at;
    HuVecF point;
    HuVecF move;
    float otherRot;
    float diff;
    float dist;
    M726_BOARD *board;
    M726_GPLAYER *other;
    M726_SPOT *spot;
    u8 hit;
    s32 i;

    MgActorPosGet(player->actor->actor, &pos);
    MgActorRotYGet(player->actor->actor, &rot.y);
    if (player->role != 0) {
        board = lbl_1_bss_0;
        player->pos = pos;
        player->rot.y = rot.y;
        other = *(M726_GPLAYER **)fn_1_442C(&board->players, player->target);
        otherPos = other->pos;
        otherRot = other->rot.y;
        if (fn_1_84(&otherPos, &pos) >= 300.0f) {
            return;
        }
        PSVECSubtract(&pos, &otherPos, &otherPos);
        dir = otherPos;
        diff = fabs(fn_1_C0(&dir) - otherRot);
        if (diff > 20.0f && diff < 340.0f) {
            return;
        }
        spot = lbl_1_bss_10;
        from = spot->pos;
        at = pos;
        from.y = 0.0f;
        at.y = 0.0f;
        hit = FALSE;
        for (i = 0; i < 16; i++) {
            point = fn_1_AD6C(spot, i);
            PSVECAdd(&from, &point, &point);
            point.y = 0.0f;
            dist = fn_1_F558(&at, &from, &point);
            if (dist != -1.0f && dist <= 60.000004f) {
                hit = TRUE;
                break;
            }
        }
        if (!hit) {
            return;
        }
        omVibrate(player->playerNo, 45, 7, 3);
        CharFXPlay(player->charNo, 0x203);
        fn_1_13B50(1, 0x5BE, &pos);
        MgPlayerAttrSet(player->actor, 1);
        player->active = FALSE;
        fn_1_1B7E8(0, 7, (s32)&player->role, 0.0f);
        M726_SETSTATE(player, lbl_1_data_60C);
        fn_1_53C4(player->effect);
    }
    else {
        PSVECSubtract(&pos, &player->pos, &move);
        if (PSVECMag(&move) < 1.0 / 6.0) {
            player->unk70++;
        }
        else {
            player->unk70 = 0;
        }
    }
    player->pos = pos;
    rot.x = rot.z = 0.0f;
    player->rot = rot;
    MgActorPosSetRaw(player->actor->actor, &pos);
    MgActorRotYSet(player->actor->actor, rot.y);
    Hu3DModelPosSetV(player->model, &pos);
    Hu3DModelRotSetV(player->model, &rot);
}

/* State: the win pose, then its loop. */
void fn_1_DFE8(M726_GPLAYER *player)
{
    HuVecF pos;

    MgActorPosGet(player->actor->actor, &pos);
    switch (player->unk50) {
        case 0:
            fn_1_E454(player, 6, 0, 8.0f);
            if (!CharMotionEndCheck(player->charNo)) {
                break;
            }
            player->unk50++;
        case 1:
            fn_1_E454(player, 7, 1, 8.0f);
            player->unk50++;
            break;
    }
    player->pos = pos;
    MgActorPosSetRaw(player->actor->actor, &pos);
    Hu3DModelPosSetV(player->model, &pos);
}

/* State: stand where it is. */
void fn_1_E0D0(M726_GPLAYER *player)
{
    MgActorPosSetRaw(player->actor->actor, &player->pos);
    MgActorRotYSet(player->actor->actor, player->rot.y);
    Hu3DModelPosSetV(player->model, &player->pos);
    Hu3DModelRotSetV(player->model, &player->rot);
}

void fn_1_E130(void *obj) { }

/* State: stand where it is. */
void fn_1_E134(M726_GPLAYER *player)
{
    MgActorPosSetRaw(player->actor->actor, &player->pos);
    MgActorRotYSet(player->actor->actor, player->rot.y);
    Hu3DModelPosSetV(player->model, &player->pos);
    Hu3DModelRotSetV(player->model, &player->rot);
}

/* State: the end. After a second the chased one shows its result pose (or, still free,
   walks off toward the camera); a caught chaser too. */
void fn_1_E194(M726_GPLAYER *player)
{
    if (player->unk6C >= 60.0f) {
        if (player->role == 0 && !player->unk69) {
            player->pos.z += 2.5;
        }
    }
    else {
        player->unk6C += 1.0f;
        if (player->unk6C >= 60.0f) {
            if (player->role == 0) {
                if (player->unk69) {
                    fn_1_E454(player, 9, 0, 8.0f);
                }
                else {
                    fn_1_E454(player, 4, 1, 8.0f);
                }
            }
            else if (player->unk69) {
                fn_1_E454(player, 9, 0, 8.0f);
            }
        }
    }
    MgActorPosSetRaw(player->actor->actor, &player->pos);
    MgActorRotYSet(player->actor->actor, player->rot.y);
    Hu3DModelPosSetV(player->model, &player->pos);
    Hu3DModelRotSetV(player->model, &player->rot);
}

/* Load the player's motions (in the order fn_1_E454 indexes them). */
void fn_1_E2FC(M726_GPLAYER *player)
{
    player->mots.size = 0;
    fn_1_E3E0(player, 0xB00000);
    fn_1_E3E0(player, 0xB00001);
    fn_1_E3E0(player, 0xB00002);
    fn_1_E3E0(player, 0xAA0070);
    fn_1_E3E0(player, 0xAA0071);
    fn_1_E3E0(player, 0xAA0072);
    fn_1_E3E0(player, 0xB00018);
    fn_1_E3E0(player, 0xAA003C);
    fn_1_E3E0(player, 0xB00022);
    fn_1_E3E0(player, 0xB00006);
    fn_1_E3E0(player, 0xB00007);
    CharMotionDataClose(player->charNo);
}

/* from m701DLL/game:fn_1_C26C */
void fn_1_E3E0(M726_GPLAYER *player, u32 dataNum)
{
    s16 motId = CharMotionCreate(player->charNo, dataNum);
    fn_1_F8A8(&player->mots, M726_VecEnd16(&player->mots), 1, &motId);
}

/* from m732DLL/game:fn_1_9AC */
void fn_1_E454(M726_GPLAYER *player, u32 motNo, u8 loop, float shift)
{
    M726_PlayerMot(player, motNo, loop, shift);
}

/* State: the game is over. The chased one holds up its prop; a chaser turns to the one it
   was after. Players stop colliding. */
void fn_1_E514(M726_GPLAYER *player)
{
    M726_BOARD *board = lbl_1_bss_0;
    s32 i;

    if (player->role == 0) {
        player->target = player->playerNo;
        M726_PlayerMot(player, 5, 1, 8.0f);
        fn_1_F1CC(player, &player->propPos);
        fn_1_24E5C(player->prop, &player->propPos);
        fn_1_24EEC(player->prop, &player->rot);
        fn_1_24D74(player->prop, 1);
    }
    else {
        for (i = 0; i < 4; i++) {
            if (board->roles[i] == 0) {
                player->target = i;
            }
            M726_PlayerMot(player, 2, 1, 8.0f);
        }
    }
    MgPlayerDespawn(player->actor);
    M726_SETSTATE(player, lbl_1_data_618);
}

/* Event: back into play where it stands. */
void fn_1_E708(M726_GPLAYER *player)
{
    HuVecF pos = player->pos;
    HuVecF rot = player->rot;

    MgPlayerSpawn(player->actor, &pos);
    MgActorPosSetHit(player->actor, &pos);
    MgActorRotYSet(player->actor->actor, rot.y);
    Hu3DModelPosSetV(player->model, &pos);
    Hu3DModelRotSetV(player->model, &rot);
    MgPlayerAttrReset(player->actor, 1);
    player->motNo = -1;
    if (player->role == 0) {
        M726_PlayerMot(player, 3, 1, 8.0f);
    }
    else {
        M726_PlayerMot(player, 0, 1, 8.0f);
    }
    M726_SETSTATE(player, lbl_1_data_624);
}

/* Event: when the message names this player's role, it is out. */
void fn_1_E8F4(M726_GPLAYER *player, M726_EVMSG *msg)
{
    s32 role = *(s32 *)msg->p2;

    if (role == player->role) {
        MgPlayerDespawn(player->actor);
        M726_PlayerMot(player, 8, 1, 8.0f);
        M726_SETSTATE(player, lbl_1_data_630);
    }
}

/* Event: the start. Active players stand at their place and wait. */
void fn_1_E9F4(M726_GPLAYER *player)
{
    MgPlayerAttrSet(player->actor, 1);
    if (player->active) {
        MgActorPosSetHit(player->actor, &player->pos);
        if (player->role == 0) {
            M726_PlayerMot(player, 3, 1, 8.0f);
        }
        else {
            M726_PlayerMot(player, 0, 1, 8.0f);
        }
        M726_SETSTATE(player, lbl_1_data_63C);
    }
}

/* Event: line up for the result. The chased one stands in front; when all three chasers
   were caught it has won and drops its prop. Chasers stand in a row behind. */
void fn_1_EB80(M726_GPLAYER *player, M726_EVMSG *msg)
{
    s32 caught = *(s32 *)msg->p2;

    MgPlayerDespawn(player->actor);
    if (player->role == 0) {
        player->pos.x = 0.0f;
        player->pos.y = 0.0f;
        player->pos.z = 300.0f;
        if (caught == 3) {
            M726_PlayerMot(player, 0, 1, 0.0f);
            player->hasProp = FALSE;
            fn_1_24D3C(player->prop, 1);
            lbl_1_bss_10->b40 = FALSE;
            player->unk69 = TRUE;
        }
        else {
            M726_PlayerMot(player, 3, 1, 0.0f);
            fn_1_250D0(player->prop, 6);
        }
    }
    else {
        player->pos.x = 100.0f * (2.0f * (player->role - 2));
        player->pos.y = 0.0f;
        player->pos.z = -300.0f;
        if (caught < 3) {
            M726_PlayerMot(player, 0, 1, 0.0f);
        }
        else {
            M726_PlayerMot(player, 8, 1, 0.0f);
        }
    }
    M726_SETSTATE(player, lbl_1_data_648);
    player->rot.x = 0.0f;
    player->rot.y = 0.0f;
    player->rot.z = 0.0f;
    Hu3DModelLayerSet(player->model, 6);
    MgActorPosSetRaw(player->actor->actor, &player->pos);
    MgActorRotYSet(player->actor->actor, player->rot.y);
    Hu3DModelPosSetV(player->model, &player->pos);
    Hu3DModelRotSetV(player->model, &player->rot);
}

/* Event: the winners are named: the chased one if all three were caught, else the chasers. */
void fn_1_EF7C(M726_GPLAYER *player, M726_EVMSG *msg)
{
    s32 caught = *(s32 *)msg->p2;

    M726_SETSTATE(player, lbl_1_data_654);
    if (player->role == 0) {
        if (caught == 3) {
            fn_1_240D4(player->playerNo);
            M726_PlayerMot(player, 9, 0, 8.0f);
        }
    }
    else if (caught < 3) {
        player->unk69 = TRUE;
        fn_1_240D4(player->playerNo);
    }
}

/* The players' narrow collision hook: touching another player (type 0) counts a bump for it. */
int fn_1_F09C(COL_NARROW_PARAM *self, COL_NARROW_PARAM *other)
{
    M726_BOARD *board;
    M726_GPLAYER *player;

    if (other->type != 0) {
        return 0;
    }
    board = lbl_1_bss_0;
    player = *(M726_GPLAYER **)fn_1_442C(&board->players, other->paramB);
    fn_1_F224(player);
    return 1;
}

/* The players' correct hook: the footstep sound for the ground. */
void fn_1_F120(MGACTOR *actor, int param)
{
    fn_1_F234((M726_GPLAYER *)param, actor);
}

/* Where the player holds an item, relative to the player. */
void fn_1_F15C(M726_GPLAYER *player, HuVecF *pos)
{
    char *hook = CharModelItemHookGet(player->charNo, 0x10, 4);
    Hu3DModelObjPosGet(player->model, hook, pos);
    PSVECSubtract(pos, &player->pos, pos);
}

/* Where the player holds an item (hook 0x10). */
void fn_1_F1CC(M726_GPLAYER *player, HuVecF *pos)
{
    char *hook = CharModelItemHookGet(player->charNo, 0x10, 0);
    Hu3DModelObjPosGet(player->model, hook, pos);
}

/* One more bump. */
void fn_1_F224(M726_GPLAYER *player)
{
    player->unk48++;
}

/* Footstep sound by the ground under the actor. */
void fn_1_F234(M726_GPLAYER *player, MGACTOR *actor)
{
    u32 code = 0;

    MgActorColCodeSet(actor, &code);
    if (code & 1) {
        CharModelStepSet(player->charNo, 2);
    }
    else if (code & 2) {
        CharModelStepSet(player->charNo, 0);
    }
}

/* from m716DLL/game:fn_1_C694 */
M726_PATH *fn_1_F2B0(M726_PATH *path)
{
    M726_MODEL *model;
    s16 id;

    lbl_1_bss_8 = path;
    path->model = NULL;
    model = fn_1_16E68(sizeof(M726_MODEL));
    if (model) {
        model = fn_1_24890(model, 0x680007);
    }
    if (path->model != model) {
        M726_MODEL *old = path->model;
        if (old) {
            if (old) {
                fn_1_24CF4(old, -1);
            }
            fn_1_16F68(old);
        }
        path->model = model;
    }
    id = path->model->id;
    Hu3DMotionCalc(id);
    Hu3DModelTPLvlSet(id, 0.0f);
    return path;
}

/* from m716DLL/game:fn_1_C774 */
void fn_1_F390(M726_PATH *path, s16 del)
{
    if (path) {
        if (path) {
            M726_MODEL *model = path->model;
            if (model) {
                if (model) {
                    fn_1_24CF4(model, -1);
                }
                fn_1_16F68(model);
            }
        }
        if (path) {
            lbl_1_bss_8 = NULL;
        }
        if (del > 0) {
            fn_1_16F68(path);
        }
    }
}

/* from m716DLL/game:fn_1_C810 */
float fn_1_F42C(M726_PATH *path)
{
    s16 id = path->model->id;
    return Hu3DMotionTimeGet(id);
}

/* from m716DLL/game:fn_1_C85C */
u8 fn_1_F478(M726_PATH *path, s32 no, HuVecF *pos, HuVecF *rot)
{
    s16 id = path->model->id;
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(id, lbl_1_data_67C[no]);

    if (obj) {
        pos->x = obj->mesh.curr.pos.x;
        pos->y = obj->mesh.curr.pos.y;
        pos->z = obj->mesh.curr.pos.z;
        rot->x = obj->mesh.curr.rot.x;
        rot->y = obj->mesh.curr.rot.y;
        rot->z = obj->mesh.curr.rot.z;
        rot->y += 90.0f;
    }
    return Hu3DMotionEndCheck(id) != 0;
}

/* The distance from p to the segment a-b, or -1 when p is beside neither end's span. */
float fn_1_F558(HuVecF *p, HuVecF *a, HuVecF *b)
{
    HuVecF ab;
    HuVecF ap;
    HuVecF proj;
    HuVecF d;
    float dist = -1.0f;
    float len;
    float dot;
    float t;

    PSVECSubtract(b, a, &ab);
    PSVECSubtract(p, a, &ap);
    len = PSVECDotProduct(&ab, &ab);
    dot = PSVECDotProduct(&ab, &ap);
    t = dot / len;
    if (t < 0.0 || t > 1.0) {
        return dist;
    }
    PSVECScale(&ab, &proj, t);
    PSVECSubtract(&proj, &ap, &d);
    dist = PSVECMag(&d);
    return dist;
}

/* from m727DLL/scorebox:fn_1_2343C */
M726_VECTOR *fn_1_F68C(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M726_VecData(vec)) {
            M726_VecFree(vec);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

/* from m727DLL/scorebox:fn_1_23500 */
M726_VECTOR *fn_1_F720(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M726_VecData(vec)) {
            M726_VecFree(vec);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

/* from m777DLL/game:fn_1_F54 */
M726_VECTOR *fn_1_F7AC(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M726_VecData(vec)) {
            M726_VecFree(vec);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

/* from m716DLL/game:fn_1_5820 */
s16 *fn_1_F830(M726_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M726_STDERR, "vector::at index out of range");
        fn_800F6464();
    }
    return (s16 *)vec->data + i;
}

/* from m783DLL/game:fn_1_40C0 */
void fn_1_F8A8(M726_VECTOR *vec, s16 *pos, s32 num, s16 *value)
{
    M726_VectorInsert(vec, pos, num, value, sizeof(s16), 0x7FFFFFFF);
}

/* from m777DLL/game:fn_1_183C */
M726_PTMFHANDLER *fn_1_FC58(M726_PTMFHANDLER *in, s16 del)
{
    if (in) {
        in->vtbl = lbl_1_data_6F4;
        if (in) {
            in->vtbl = lbl_1_data_214;
        }
        if (del > 0) {
            fn_1_16F68(in);
        }
    }
    return in;
}

/* auto_ptr of a listener object (vtbl at 8) */
M726_LISTENER **fn_1_FCC4(M726_LISTENER **ptr, s16 del)
{
    M726_LISTENER *obj;
    if (ptr) {
        obj = *ptr;
        if (obj) {
            obj = ((M726_LISTENER *(*)(M726_LISTENER *, s16))obj->vtbl[2])(obj, 1);
        }
        if (del > 0) {
            fn_1_16F68(ptr);
        }
    }
    return ptr;
}

/* from m727DLL/game:fn_1_55A4 */
M726_MODEL **fn_1_FD40(M726_MODEL **slot, s16 del)
{
    M726_MODEL *model;

    if (slot) {
        model = *slot;
        if (model) {
            if (model) {
                fn_1_24CF4(model, -1);
            }
            fn_1_16F68(model);
        }
        if (del > 0) {
            fn_1_16F68(slot);
        }
    }
    return slot;
}

/* auto_ptr of a controller (vtbl at 0) */
M726_CTRL **fn_1_FDBC(M726_CTRL **ptr, s16 del)
{
    M726_CTRL *obj;
    if (ptr) {
        obj = *ptr;
        if (obj) {
            obj = ((M726_CTRL *(*)(M726_CTRL *, s16))obj->vtbl[2])(obj, 1);
        }
        if (del > 0) {
            fn_1_16F68(ptr);
        }
    }
    return ptr;
}

/* from m727DLL/game:fn_1_14FC */
void *fn_1_FE38(void *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_8 = NULL;
        if (del > 0) {
            fn_1_16F68(tree);
        }
    }
    return tree;
}

/* from m716DLL/game:fn_1_ABC */
void fn_1_FE94(M726_EVDISPATCH *disp, M726_BOUND *bound, s32 key)
{
    M726_PTMFHANDLER *handler = fn_1_16E68(sizeof(M726_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_214;
        handler->vtbl = lbl_1_data_6F4;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_200C4(disp, (M726_EVHANDLER *)handler, key);
}

/* from m716DLL/game:fn_1_C30 */
void fn_1_FF44(M726_PTMFHANDLER *handler, M726_EVMSG *msg)
{
    M726_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* from m727DLL/game:fn_1_60 */
void fn_1_FF90(void)
{
    lbl_1_bss_40 = fn_1_73D0(2);
    lbl_1_bss_44 = fn_1_73BC(3.5);
    lbl_1_bss_48 = fn_1_73BC(3.5);
}

M726_HAZE *fn_1_10010(M726_HAZE *haze, ANIMDATA *anim, ANIMDATA *warp)
{
    fn_1_20BC0(&haze->listener, 3);
    fn_1_24974(&haze->model, fn_1_10300);
    haze->listener.vtbl = lbl_1_data_740;
    haze->anim = anim;
    haze->warp = warp;
    haze->time = 0.0f;
    fn_1_2527C(&haze->model, haze);
    fn_1_250D0(&haze->model, 1);
    GXInitTexObj(&haze->texObj, haze->tex, 640, 480, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&haze->texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    haze->scrollX = 0.0f;
    haze->scrollY = 0.0f;
    haze->scrollZ = 0.0f;
    return haze;
}

/* Update: scroll the warp. */
void fn_1_10150(M726_HAZE *haze)
{
    haze->scrollY += 0.001f;
    if (haze->scrollY > 1.0f) {
        haze->scrollY = 0.0f;
    }
    haze->time += 1.0 / 60.0;
}

/* The start of the haze's draw: copy the screen and load the textures. */
void fn_1_101C0(M726_HAZE *haze, Mtx *mtx)
{
    HU3D_CAMERA *camera = &Hu3DCamera[0];
    Mtx lightMtx;
    Mtx texMtx;

    GXSetNumTexGens(2);
    C_MTXLightPerspective(lightMtx, camera->fov, camera->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
    MTXConcat(lightMtx, *mtx, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX0, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCopySrc(0, 0, 640, 480);
    GXSetTexCopyDst(640, 480, GX_TF_RGB565, GX_FALSE);
    GXCopyTex(haze->tex, GX_FALSE);
    GXLoadTexObj(&haze->texObj, GX_TEXMAP0);
    HuSprTexLoad(haze->anim, 0, GX_TEXMAP1, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    HuSprTexLoad(haze->warp, 0, GX_TEXMAP2, GX_REPEAT, GX_REPEAT, GX_LINEAR);
}

/* The haze's model hook. */
void fn_1_10300(HU3D_MODEL *model, Mtx *mtx)
{
    fn_1_10338(model->hookData, mtx);
}

/* Draw the haze: the copied screen, warped by the scrolling texture, on a quad over the
   board's far edge. */
void fn_1_10338(M726_HAZE *haze, Mtx *mtx)
{
    HU3D_CAMERA *camera;
    GXColor color;
    Mtx lightMtx;
    Mtx texMtx;
    Mtx scrollMtx;

    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    camera = &Hu3DCamera[0];
    GXSetNumTexGens(2);
    C_MTXLightPerspective(lightMtx, camera->fov, camera->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
    MTXConcat(lightMtx, *mtx, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX0, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCopySrc(0, 0, 640, 480);
    GXSetTexCopyDst(640, 480, GX_TF_RGB565, GX_FALSE);
    GXCopyTex(haze->tex, GX_FALSE);
    GXLoadTexObj(&haze->texObj, GX_TEXMAP0);
    HuSprTexLoad(haze->anim, 0, GX_TEXMAP1, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    HuSprTexLoad(haze->warp, 0, GX_TEXMAP2, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT0, GX_DF_CLAMP, GX_AF_SPOT);
    GXSetNumTevStages(2);
    color = lbl_1_rodata_A40;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP2, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    MTXTrans(scrollMtx, haze->scrollX, haze->scrollY, 0.0f);
    GXLoadTexMtxImm(scrollMtx, GX_TEXMTX1, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
    GXSetNumIndStages(1);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_1);
    GXSetTevIndWarp(GX_TEVSTAGE1, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_1);
    GXSetIndTexMtx(GX_ITM_1, lbl_1_data_708, 0);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_COPY);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(lbl_1_rodata_A28[0].x, lbl_1_rodata_A28[0].y, lbl_1_rodata_A28[0].z);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(lbl_1_rodata_A28[1].x, lbl_1_rodata_A28[0].y, lbl_1_rodata_A28[0].z);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(lbl_1_rodata_A28[1].x, lbl_1_rodata_A28[1].y, lbl_1_rodata_A28[1].z);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(lbl_1_rodata_A28[0].x, lbl_1_rodata_A28[1].y, lbl_1_rodata_A28[1].z);
    GXTexCoord2f32(1.0f, 0.0f);
    GXSetNumIndStages(0);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevDirect(GX_TEVSTAGE1);
    GXSetTevDirect(GX_TEVSTAGE2);
    GXSetTexCoordScaleManually(GX_TEXCOORD0, GX_FALSE, 0, 0);
    GXSetTexCoordScaleManually(GX_TEXCOORD1, GX_FALSE, 0, 0);
    GXSetTexCoordScaleManually(GX_TEXCOORD2, GX_FALSE, 0, 0);
}

void fn_1_10A10(M726_STEAM *steam, HU3D_PARTICLE_DATA *data)
{
    M726_SteamPuff(data);
}

M726_STEAM *fn_1_10BC0(M726_STEAM *steam, ANIMDATA *anim, HuVecF *pos, HuVecF *rot)
{
    s16 model;
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *end;
    s32 i;

    fn_1_20BC0(&steam->listener, 3);
    steam->listener.vtbl = lbl_1_data_730;
    model = Hu3DParticleCreate(anim, 64);
    steam->particle = Hu3DData[model].hookData;
    steam->particle->work = steam;
    Hu3DParticleHookSet(model, fn_1_10F28);
    Hu3DParticleColSet(model, 0xD0, 0xFF, 0xFF);
    Hu3DParticleBlendModeSet(model, 0);
    Hu3DModelLayerSet(model, 2);
    Hu3DModelCameraSet(model, 1);
    Hu3DModelPosSetV(model, pos);
    Hu3DModelRotSetV(model, rot);
    steam->model = model;
    data = steam->particle->data;
    end = steam->particle->data + steam->particle->maxCnt;
    for (i = 0; data != end; data++, i++) {
        M726_SteamPuff(data);
        data->pos.y = 12.0f * -i;
    }
    return steam;
}

/* M726_STEAM destructor (vtbl lbl_1_data_730) */
M726_STEAM *fn_1_10EAC(M726_STEAM *steam, s16 del)
{
    if (steam) {
        steam->listener.vtbl = lbl_1_data_730;
        steam->particle->work = NULL;
        Hu3DModelKill(steam->model);
        fn_1_20C9C(&steam->listener, 0);
        if (del > 0) {
            fn_1_16F68(steam);
        }
    }
    return steam;
}

void fn_1_10F24(void *obj) { }

/* The steam's particle hook. */
void fn_1_10F28(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M726_STEAM *steam = particle->work;
    fn_1_10F78(steam, model, particle, mtx);
}

/* Move the puffs: rise (slowing) until 300 up, then fade out and start again. */
void fn_1_10F78(M726_STEAM *steam, HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particle->data;
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;
    float velY;
    float move;
    s32 alpha;

    for (; data != end; data++) {
        if (data->time == 0) {
            if (data->pos.y > -300.0f) {
                velY = data->vel.y;
                data->vel.y += -0.27240694f;
                move = 0.5f * (velY + data->vel.y);
                data->zRot += 0.017453292f;
                data->scale += 1.0f;
                data->pos.x += data->vel.x;
                data->pos.y += move;
                data->pos.z += data->vel.z;
            }
            else {
                data->time++;
            }
        }
        else if (data->time == 1) {
            alpha = data->color.a - 16;
            if (alpha < 0) {
                alpha = 0;
                data->time++;
            }
            data->color.a = alpha;
        }
        else {
            M726_SteamPuff(data);
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_1127C(M726_STEAM *dust, HU3D_PARTICLE_DATA *data)
{
    M726_DustPuff(data);
}

/* The dust emitter (same layout as the steam; vtbl lbl_1_data_720). */
M726_STEAM *fn_1_1142C(M726_STEAM *dust, ANIMDATA *anim, HuVecF *pos)
{
    s16 model;
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *end;
    s32 i;

    fn_1_20BC0(&dust->listener, 3);
    dust->listener.vtbl = lbl_1_data_720;
    model = Hu3DParticleCreate(anim, 64);
    dust->particle = Hu3DData[model].hookData;
    dust->particle->work = dust;
    Hu3DParticleHookSet(model, fn_1_11748);
    Hu3DParticleColSet(model, 0xFF, 0xFF, 0xFF);
    Hu3DParticleBlendModeSet(model, 0);
    Hu3DModelLayerSet(model, 2);
    Hu3DModelCameraSet(model, 1);
    Hu3DModelPosSetV(model, pos);
    dust->model = model;
    data = dust->particle->data;
    end = dust->particle->data + dust->particle->maxCnt;
    for (i = 0; data != end; data++, i++) {
        M726_DustPuff(data);
    }
    return dust;
}

/* M726_STEAM destructor (vtbl lbl_1_data_720) */
M726_STEAM *fn_1_116CC(M726_STEAM *steam, s16 del)
{
    if (steam) {
        steam->listener.vtbl = lbl_1_data_720;
        steam->particle->work = NULL;
        Hu3DModelKill(steam->model);
        fn_1_20C9C(&steam->listener, 0);
        if (del > 0) {
            fn_1_16F68(steam);
        }
    }
    return steam;
}

void fn_1_11744(void *obj) { }

/* The dust's particle hook. */
void fn_1_11748(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M726_STEAM *dust = particle->work;
    fn_1_11798(dust, model, particle, mtx);
}

/* Move the dust: rise (slowing), grow and fade in up to 40 high, then fade out and start
   again. */
void fn_1_11798(M726_STEAM *dust, HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particle->data;
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;
    float velY;
    float move;
    s32 alpha;

    for (; data != end; data++) {
        if (data->time == 0) {
            if (data->pos.y < 40.0f) {
                velY = data->vel.y;
                data->vel.y += 0.27240694f;
                move = 0.5f * (velY + data->vel.y);
                data->zRot += 0.017453292f;
                data->scale += 2.0f;
                data->pos.x += data->vel.x;
                data->pos.y += move;
                data->pos.z += data->vel.z;
                alpha = data->color.a + 8;
                if (alpha > 160) {
                    alpha = 160;
                }
                data->color.a = alpha;
            }
            else {
                data->time++;
            }
        }
        else if (data->time == 1) {
            alpha = data->color.a - 16;
            if (alpha < 0) {
                alpha = 0;
                data->time++;
            }
            data->color.a = alpha;
        }
        else {
            M726_DustPuff(data);
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

/* from m783DLL/game:fn_1_DF68 */
M726_HAZE *fn_1_11AB8(M726_HAZE *peeker, s16 del)
{
    if (peeker) {
        peeker->listener.vtbl = lbl_1_data_740;
        if (&peeker->model && &peeker->model) {
            fn_1_24CF4(&peeker->model, -1);
        }
        fn_1_20C9C(&peeker->listener, 0);
        if (del > 0) {
            fn_1_16F68(peeker);
        }
    }
    return peeker;
}

/* from m727DLL/game:fn_1_9514 */
void fn_1_11B40(s32 *order, s32 num)
{
    M726_GroupOrder(order, num);
}

/* from m727DLL/game:fn_1_95C8 */
void fn_1_11BF4(s32 *out)
{
    s32 order[4];
    s32 i;

    M726_GroupOrder(order, 4);
    for (i = 0; i < 2; i++) {
        out[i] = order[i];
    }
}

/* from m727DLL/game:fn_1_95C8 */
void fn_1_11CD0(s32 *out)
{
    s32 order[4];
    s32 i;

    M726_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

/* from m727DLL/game:fn_1_95C8 */
void fn_1_11DAC(s32 *out)
{
    s32 order[4];
    s32 i;

    M726_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

/* from m727DLL/game:fn_1_985C */
void fn_1_11E88(s32 *order)
{
    M726_GroupOrder(order, 8);
}

/* from m727DLL/game:fn_1_9918 */
void fn_1_11F44(s32 *first, s32 *last)
{
    s32 num;
    s32 *a;
    s32 *b;
    s32 *c;
    s32 *mid;
    s32 tmp;
    M726_PIVOT pred;

    for (;;) {
        num = last - first;
        if (num <= 1) {
            return;
        }
        if (num <= 20) {
            fn_1_129AC(first, last);
            return;
        }
        if (!lbl_1_bss_54) {
            lbl_1_bss_50 = -4;
            lbl_1_bss_54 = 1;
        }
        a = first + (num / 4 + lbl_1_bss_50 % 5);
        if (++lbl_1_bss_50 >= 5) {
            lbl_1_bss_50 = -4;
        }
        b = first + (num * 3 / 4 + lbl_1_bss_50 % 5);
        if (++lbl_1_bss_50 >= 5) {
            lbl_1_bss_50 = -4;
        }
        c = last - 1;
        fn_1_121A8(a, b, c);
        pred.pivot = c;
        mid = fn_1_12298(first, c, &pred);
        if (mid == first) {
            tmp = *mid;
            *mid = *c;
            *c = tmp;
            mid++;
            pred.pivot = first;
            first = fn_1_125C4(mid, last, &pred);
            continue;
        }
        if (mid - first < last - mid) {
            fn_1_11F44(first, mid);
            first = mid;
        }
        else {
            fn_1_11F44(mid, last);
            last = mid;
        }
    }
}

/* from m727DLL/game:fn_1_9B7C */
void fn_1_121A8(s32 *a, s32 *b, s32 *c)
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
s32 *fn_1_12298(s32 *first, s32 *last, M726_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M726_LESS(*first, pred);
    last--;
    outLast = !M726_LESS(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M726_LESS(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M726_LESS(*first, pred)) {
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
        while (M726_LESS(*i, pred)) {
            i++;
        }
        while (!M726_LESS(*--j, pred)) { }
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
s32 *fn_1_125C4(s32 *first, s32 *last, M726_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M726_NOTGREATER(*first, pred);
    last--;
    outLast = !M726_NOTGREATER(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M726_NOTGREATER(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M726_NOTGREATER(*first, pred)) {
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
        while (M726_NOTGREATER(*i, pred)) {
            i++;
        }
        while (!M726_NOTGREATER(*--j, pred)) { }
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
void fn_1_129AC(s32 *first, s32 *last)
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

const HuVecF lbl_1_rodata_58[22] = {
    { 0.0f, 0.0f, -400.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 300.0f },
    { 0.0f, 0.0f, 700.0f },
    { -650.0f, 0.0f, 0.0f },
    { 650.0f, 0.0f, 0.0f },
    { -830.0f, 0.0f, -690.0f },
    { -450.0f, 0.0f, -690.0f },
    { -780.0f, 0.0f, -350.0f },
    { -500.0f, 0.0f, -350.0f },
    { 450.0f, 0.0f, -690.0f },
    { 830.0f, 0.0f, -690.0f },
    { 500.0f, 0.0f, -350.0f },
    { 780.0f, 0.0f, -350.0f },
    { -780.0f, 0.0f, 350.0f },
    { -400.0f, 0.0f, 350.0f },
    { -830.0f, 0.0f, 690.0f },
    { -400.0f, 0.0f, 690.0f },
    { 400.0f, 0.0f, 350.0f },
    { 780.0f, 0.0f, 350.0f },
    { 400.0f, 0.0f, 690.0f },
    { 830.0f, 0.0f, 690.0f },
};
const s32 lbl_1_rodata_160[22][7] = {
    { 9, 12, 1, -1, -1, -1, -1 },
    { 0, 2, 9, 12, 15, 18, -1 },
    { 15, 18, 1, 3, 17, 20, -1 },
    { 17, 20, 2, -1, -1, -1, -1 },
    { 8, 9, 14, 15, -1, -1, -1 },
    { 12, 13, 18, 19, -1, -1, -1 },
    { 7, 8, -1, -1, -1, -1, -1 },
    { 6, 9, 0, -1, -1, -1, 0 },
    { 6, 9, 4, -1, -1, -1, -1 },
    { 7, 8, 4, 0, 1, -1, -1 },
    { 11, 12, 0, -1, -1, -1, 0 },
    { 10, 13, -1, -1, -1, -1, -1 },
    { 10, 13, 5, 0, 1, -1, -1 },
    { 12, 11, 5, -1, -1, -1, -1 },
    { 4, 15, 16, -1, -1, -1, -1 },
    { 4, 1, 14, 2, 17, 3, -1 },
    { 14, 17, -1, -1, -1, -1, -1 },
    { 15, 16, 3, -1, -1, -1, -1 },
    { 1, 5, 2, 19, 3, 20, -1 },
    { 5, 18, 21, -1, -1, -1, -1 },
    { 18, 3, 21, -1, -1, -1, -1 },
    { 20, 19, -1, -1, -1, -1, -1 },
};
const s32 lbl_1_rodata_3C8[5][6] = {
    { 0, 1, 2, 3, 4, 5 },
    { 6, 7, 8, 9, -1, -1 },
    { 10, 11, 12, 13, -1, -1 },
    { 14, 15, 16, 17, -1, -1 },
    { 18, 19, 20, 21, -1, -1 },
};
const float lbl_1_rodata_440[4] = { 300.0f, 650.0f, 800.0f, 1000.0f };
const s32 lbl_1_rodata_450[8] = { 5, 3, 1, 0, 1123024896, 1135869952, 1139802112, 1142292480 };
const float lbl_1_rodata_470[4] = { 180.0f, 300.0f, 600.0f, 720.0f };
const float lbl_1_rodata_480[4] = { 600.0f, 900.0f, 1200.0f, 3600.0f };
const float lbl_1_rodata_490[4] = { 700.0f, 750.0f, 800.0f, 850.0f };
const HuVecF lbl_1_rodata_510 = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_560 = { 0.0f, 4500.0f, 2000.0f };
const HuVecF lbl_1_rodata_56C = { 0.0f, 0.0f, 0.0f };
const GXColor lbl_1_rodata_578 = { 0xFF, 0xFF, 0xFF, 0xFF };
const s16 lbl_1_rodata_57C[2] = { 0, 0 };
const HuVecF lbl_1_rodata_580[2] = {
    { -970.0f, 240.000015f, 0.0f },
    { 970.0f, 240.000015f, 0.0f },
};
const HuVecF lbl_1_rodata_598[2] = {
    { 0.0f, 90.0f, 0.0f },
    { 0.0f, -90.0f, 0.0f },
};
const HuVecF lbl_1_rodata_5B0[2] = {
    { -900.0f, -50.0f, 0.0f },
    { 900.0f, -50.0f, 0.0f },
};
const HuVecF lbl_1_rodata_5F0[4] = {
    { 0.0f, 0.0f, 600.0f },
    { -300.0f, 0.0f, -500.0f },
    { 0.0f, 0.0f, -500.0f },
    { 300.0f, 0.0f, -500.0f },
};
const GXColor lbl_1_rodata_620 = { 0x40, 0x40, 0x80, 0x80 };
const HuVecF lbl_1_rodata_624 = { 0.0f, 4500.0f, 2000.0f };
const HuVecF lbl_1_rodata_630 = { 0.0f, 0.0f, 0.0f };
const u32 lbl_1_rodata_678[3] = { 0x68000A, 0x68000B, 0x68000C };
const HuVecF lbl_1_rodata_684[11] = {
    { -675.0f, 1500.0f, -1500.0f },
    { 675.0f, 1500.0f, -1500.0f },
    { -1500.0f, 1500.0f, -500.0f },
    { -1500.0f, 1500.0f, 0.0f },
    { -1500.0f, 1500.0f, 500.0f },
    { 1500.0f, 1500.0f, -500.0f },
    { 1500.0f, 1500.0f, 0.0f },
    { 1500.0f, 1500.0f, 500.0f },
    { -675.0f, 1500.0f, 1500.0f },
    { 0.0f, 1500.0f, 1500.0f },
    { 675.0f, 1500.0f, 1500.0f },
};
const HuVecF lbl_1_rodata_708 = { 0.0f, 0.0f, 100.0f };
const HuVecF lbl_1_rodata_714 = { 0.0f, 1.0f, -1.0f };
const GXColor lbl_1_rodata_720 = { 0x80, 0x80, 0xFF, 0xFF };
const HuVecF lbl_1_rodata_724 = { 0.699999988f, 0.699999988f, 0.699999988f };
const HuVecF lbl_1_rodata_7F8 = { 0.0f, -0.300000012f, 1.0f };
const GXColor lbl_1_rodata_804 = { 0xFF, 0xFF, 0xFF, 0xFF };
const HuVecF lbl_1_rodata_808 = { 0.0f, 1.0f, 0.0f };
const HuVecF lbl_1_rodata_860 = { 0.0f, 100.0f, 180.0f };
const HuVecF lbl_1_rodata_86C = { 0.0f, 0.0f, 0.0f };
const GXColor lbl_1_rodata_8A8 = { 0xFF, 0xFF, 0x80, 0xFF };
const HuVecF lbl_1_rodata_8AC = { 0.0f, 1.0f, 0.0f };
const M726_MOTTBL lbl_1_rodata_920 = { { 0xAA0070, 0xAA0071, 0xAA0072, 0xB00003, 0xB00004, 0xB00006, 0xB00007, 0xB00008, 0xB0000A, 0xB00009, 0xB0000D, 0xB0000E, 0xB00010, 0xB00011, 0xB00015, 0xB00015, 0x0 } };
const HuVecF lbl_1_rodata_A28[2] = {
    { -1200.0f, -40.0f, -150.0f },
    { 1200.0f, -40.0f, 150.0f },
};
const GXColor lbl_1_rodata_A40 = { 0x28, 0x28, 0x50, 0xE0 };
const GXColor lbl_1_rodata_A44[4] = { { 0x78, 0x78, 0xC4, 0x80 }, { 0x82, 0x82, 0xC4, 0x80 }, { 0x8C, 0x8C, 0xC4, 0x80 }, { 0x96, 0x96, 0xC4, 0x80 } };
const GXColor lbl_1_rodata_A88[4] = { { 0x78, 0x78, 0xC4, 0x00 }, { 0x82, 0x82, 0xC4, 0x00 }, { 0x8C, 0x8C, 0xC4, 0x00 }, { 0x96, 0x96, 0xC4, 0x00 } };

M726_PTMF lbl_1_data_0 = { 0, -1, fn_1_1BF0 };
M726_PTMF lbl_1_data_C = { 0, -1, fn_1_1BF4 };
M726_PTMF lbl_1_data_18 = { 0, -1, fn_1_1E1C };
M726_PTMF lbl_1_data_24 = { 0, -1, fn_1_10D0 };
M726_PTMF lbl_1_data_30 = { 0, -1, fn_1_1A10 };
M726_PTMF lbl_1_data_3C = { 0, -1, fn_1_10D0 };
M726_PTMF lbl_1_data_48 = { 0, -1, fn_1_1A10 };
M726_PTMF lbl_1_data_54 = { 0, -1, fn_1_10CC };
M726_PTMF lbl_1_data_60 = { 0, -1, fn_1_1304 };
M726_PTMF lbl_1_data_6C = { 0, -1, fn_1_3E90 };
M726_PTMF lbl_1_data_78 = { 0, -1, fn_1_3F00 };
M726_PTMF lbl_1_data_84 = { 0, -1, fn_1_3FD4 };
M726_PTMF lbl_1_data_90 = { 0, -1, fn_1_240C };
M726_PTMF lbl_1_data_9C = { 0, -1, fn_1_26A8 };
M726_PTMF lbl_1_data_A8 = { 0, -1, fn_1_3C78 };
M726_PTMF lbl_1_data_B4 = { 0, -1, fn_1_2CD0 };
M726_PTMF lbl_1_data_C0 = { 0, -1, fn_1_3C78 };
M726_PTMF lbl_1_data_CC = { 0, -1, fn_1_2BD8 };
M726_PTMF lbl_1_data_110 = { 0, -1, fn_1_2BD8 };
M726_PTMF lbl_1_data_11C = { 0, -1, fn_1_2410 };
M726_PTMF lbl_1_data_128 = { 0, -1, fn_1_2BD8 };
M726_PTMF lbl_1_data_134 = { 0, -1, fn_1_240C };
M726_PTMF lbl_1_data_140 = { 0, -1, fn_1_26A8 };
void *lbl_1_data_14C[5] = { NULL, NULL, fn_1_2308, fn_1_238C, fn_1_432C };
void *lbl_1_data_160[5] = { NULL, NULL, fn_1_FC8, fn_1_104C, fn_1_432C };
void *lbl_1_data_174[5] = { NULL, NULL, fn_1_4330, fn_1_984, fn_1_432C };
void *lbl_1_data_188[5] = { NULL, NULL, fn_1_42C8, NULL, fn_1_432C };
char lbl_1_data_19C[] = "vector::at index out of range";
char lbl_1_data_1BA[] = "vector::insert length error\n";
char lbl_1_data_1D7[] = "Memory allocation failure";
void *lbl_1_data_1F4[4] = { NULL, NULL, fn_1_485C, fn_1_4AEC };
void *lbl_1_data_204[4] = { NULL, NULL, fn_1_48C8, fn_1_4B38 };
void *lbl_1_data_214[5] = { NULL, NULL, fn_1_49E4, NULL, NULL };
void *lbl_1_data_228[9] = { NULL, NULL, fn_1_4D3C, fn_1_4DE0, NULL, NULL, fn_1_5448, fn_1_5440, fn_1_4F7C };
void *lbl_1_data_24C[9] = { NULL, NULL, fn_1_5450, NULL, NULL, NULL, fn_1_5438, NULL, NULL };
char lbl_1_data_270[] = "yuka";
char lbl_1_data_275[] = "hashi";
char lbl_1_data_27B[] = "004-inf_light4_3_1_1";
void *lbl_1_data_290[4] = { NULL, NULL, fn_1_5ACC, fn_1_6574 };
void *lbl_1_data_2D8[12] = { NULL, NULL, fn_1_6A10, fn_1_6B0C, fn_1_6BB4, fn_1_712C, NULL, NULL, fn_1_73E0, fn_1_73D8, fn_1_6BF0, NULL };
M726_PTMF lbl_1_data_308 = { 0, -1, fn_1_8BAC };
M726_PTMF lbl_1_data_314 = { 0, -1, fn_1_90A4 };
M726_PTMF lbl_1_data_320 = { 0, -1, fn_1_7B84 };
M726_PTMF lbl_1_data_32C = { 0, -1, fn_1_7B84 };
M726_PTMF lbl_1_data_354 = { 0, -1, fn_1_7B84 };
M726_PTMF lbl_1_data_360 = { 0, -1, fn_1_7B88 };
M726_PTMF lbl_1_data_36C = { 0, -1, fn_1_89BC };
M726_PTMF lbl_1_data_378 = { 0, -1, fn_1_7B84 };
void *lbl_1_data_384[8] = { NULL, NULL, NULL, NULL, fn_1_947C, fn_1_9474, fn_1_7B3C, fn_1_7A94 };
void *lbl_1_data_3C4[5] = { NULL, NULL, fn_1_9484, fn_1_9428, NULL };
void *lbl_1_data_3D8[4] = { NULL, NULL, fn_1_97E0, fn_1_9B28 };
M726_PTMF lbl_1_data_420 = { 0, -1, fn_1_ACF0 };
M726_PTMF lbl_1_data_42C = { 0, -1, fn_1_ACB4 };
M726_PTMF lbl_1_data_438 = { 0, -1, fn_1_AD64 };
HuVecF lbl_1_data_444 = { 0.0f, 1.0f, 0.0f };
M726_PTMF lbl_1_data_450 = { 0, -1, fn_1_AD68 };
M726_PTMF lbl_1_data_45C = { 0, -1, fn_1_B1F4 };
M726_PTMF lbl_1_data_468 = { 0, -1, fn_1_B128 };
M726_PTMF lbl_1_data_474 = { 0, -1, fn_1_B128 };
M726_PTMF lbl_1_data_480 = { 0, -1, fn_1_B12C };
void *lbl_1_data_48C[4] = { NULL, NULL, fn_1_AFF4, fn_1_B06C };
void *lbl_1_data_49C[9] = { NULL, NULL, fn_1_A4B4, fn_1_A5C0, NULL, NULL, fn_1_BE08, fn_1_BE00, fn_1_A8C8 };
char lbl_1_data_4C0[] = "vector::at index out of range";
char lbl_1_data_4DE[] = "vector::insert length error\n";
char lbl_1_data_4FB[] = "Memory allocation failure";
void *lbl_1_data_518[4] = { NULL, NULL, fn_1_BB30, fn_1_BD68 };
void *lbl_1_data_528[4] = { NULL, NULL, fn_1_BB9C, fn_1_BDB4 };
M726_PTMF lbl_1_data_538 = { 0, -1, fn_1_C310 };
M726_PTMF lbl_1_data_544 = { 0, -1, fn_1_C114 };
M726_PTMF lbl_1_data_550 = { 0, -1, fn_1_C2E0 };
void *lbl_1_data_55C[4] = { NULL, NULL, fn_1_C460, fn_1_C0CC };
void *lbl_1_data_56C[5] = { NULL, NULL, fn_1_C580, fn_1_C5EC, NULL };
void *lbl_1_data_580[8] = { NULL, NULL, NULL, NULL, fn_1_C9C4, fn_1_C9BC, fn_1_C7EC, fn_1_C75C };
M726_PTMF lbl_1_data_5A0 = { 0, -1, fn_1_E514 };
M726_PTMF lbl_1_data_5AC = { 0, -1, fn_1_E708 };
M726_PTMF lbl_1_data_5B8 = { 0, -1, fn_1_E8F4 };
M726_PTMF lbl_1_data_5C4 = { 0, -1, fn_1_E9F4 };
M726_PTMF lbl_1_data_5D0 = { 0, -1, fn_1_EB80 };
M726_PTMF lbl_1_data_5DC = { 0, -1, fn_1_EF7C };
M726_PTMF lbl_1_data_5E8 = { 0, -1, fn_1_D7AC };
M726_PTMF lbl_1_data_5F4 = { 0, -1, fn_1_D7AC };
M726_PTMF lbl_1_data_600 = { 0, -1, fn_1_D7AC };
M726_PTMF lbl_1_data_60C = { 0, -1, fn_1_DFE8 };
M726_PTMF lbl_1_data_618 = { 0, -1, fn_1_D7B0 };
M726_PTMF lbl_1_data_624 = { 0, -1, fn_1_DB70 };
M726_PTMF lbl_1_data_630 = { 0, -1, fn_1_E0D0 };
M726_PTMF lbl_1_data_63C = { 0, -1, fn_1_E130 };
M726_PTMF lbl_1_data_648 = { 0, -1, fn_1_E134 };
M726_PTMF lbl_1_data_654 = { 0, -1, fn_1_E194 };
char lbl_1_data_660[] = "chara1";
char lbl_1_data_667[] = "chara2";
char lbl_1_data_66E[] = "chara3";
char lbl_1_data_675[] = "chara4";
char *lbl_1_data_67C[] = { lbl_1_data_660, lbl_1_data_667, lbl_1_data_66E, lbl_1_data_675 };
void *lbl_1_data_68C[4] = { NULL, NULL, fn_1_D4BC, fn_1_D620 };
char lbl_1_data_69C[] = "vector::at index out of range";
char lbl_1_data_6BA[] = "vector::insert length error\n";
char lbl_1_data_6D7[] = "Memory allocation failure";
void *lbl_1_data_6F4[5] = { NULL, NULL, fn_1_FC58, fn_1_FF44, NULL };
float lbl_1_data_708[2][3] = { { 0.01f, 0.0f, 0.0f }, { 0.0f, 0.05f, 0.0f } };
void *lbl_1_data_720[4] = { NULL, NULL, fn_1_116CC, fn_1_11744 };
void *lbl_1_data_730[4] = { NULL, NULL, fn_1_10EAC, fn_1_10F24 };
void *lbl_1_data_740[4] = { NULL, NULL, fn_1_11AB8, fn_1_10150 };

M726_BOARD *lbl_1_bss_0;
M726_GOBJMAN *lbl_1_bss_4;
M726_PATH *lbl_1_bss_8;
void *lbl_1_bss_C;
M726_SPOT *lbl_1_bss_10;
M726_FACTORY *lbl_1_bss_14;
s32 lbl_1_bss_18;
s32 lbl_1_bss_1C;
s32 lbl_1_bss_20;
float lbl_1_bss_24;
s8 lbl_1_bss_28;
M726_MGCORE *lbl_1_bss_2C;
s32 lbl_1_bss_30;
s32 lbl_1_bss_34;
s32 lbl_1_bss_38;
s32 lbl_1_bss_40;
s32 lbl_1_bss_44;
s32 lbl_1_bss_48;
s32 lbl_1_bss_50;
u8 lbl_1_bss_54;

__declspec(section ".ctors") static void (*const lbl_1_ctors[])(void) = { fn_1_733C, fn_1_BE68, fn_1_FF90 };
