#include "REL/m749DLL.h"
#include "REL/m749DLL_vec.h"
#include "game/mg/score.h"

/* m749: an engine REL (see lib.c). The game code below is the minigame itself, six files
 * split at the .ctors static inits kept in one C file. Written from the asm, with helpers
 * ported from m701, m708, m716, m731, m732, m756, m781, m782, m783 and m784 where the code
 * is the same. */

double pow(double x, double y); /* not in REL/nomath.h */

void __construct_array(void *block, void *ctor, void *dtor, u32 size, u32 num);
void __destroy_arr(void *block, void *dtor, u32 size, u32 num);

static inline void *M749_VecData(M749_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M749_VecFree(M749_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_13F2C(data);
}

static inline void M749_VecInit(M749_VECTOR *vec)
{
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
}

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M749_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M749_PTMF;

#define M749_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M749_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))
#define M749_SETSTATE(obj, lbl)      \
    {                                \
        M749_PTMF next = lbl;        \
        (obj)->state = next;         \
    }
/* Virtual deleting destructor of a listener (vtable at 0x8). */
#define M749_VDEL(obj, del) ((void *(*)(void *, s16))((M749_LISTENER *)(obj))->vtbl[2])((obj), (del))
/* An absolute value written as a macro: its argument is evaluated again for the result. */
#define M749_ABS(x) ((x) < 0 ? -(x) : (x))

/* A handler that calls a member function on an object (registered with an event dispatcher). */
typedef struct M749_PTMFHANDLER_s {
    void **vtbl; /* 0x00 */
    M749_PTMF ptmf; /* 0x04 */
    void *obj; /* 0x10 */
} M749_PTMFHANDLER;

typedef struct M749_BOUND_s {
    M749_PTMF ptmf;
    void *obj;
} M749_BOUND;

/* ---- game types ---- */

typedef struct M749_GPLAYER_s M749_GPLAYER;

typedef struct M749_STAGE_s M749_STAGE;

typedef struct M749_INPUT_s {
    u32 dir; /* 0x00: 1 left, 2 right, 4 down, 8 up */
    u32 btnDown; /* 0x04 */
    u32 btn; /* 0x08 */
} M749_INPUT;

typedef struct M749_CTRL_s {
    void **vtbl; /* 0x00 */
    M749_INPUT input; /* 0x04 */
    u8 pad10[8];
    struct M749_GPLAYER_s *player; /* 0x18 */
} M749_CTRL;

typedef struct M749_PADCTRL_s {
    M749_CTRL base; /* 0x00 */
    s32 padNo; /* 0x1C */
} M749_PADCTRL;

typedef struct M749_COMCTRL_s {
    M749_CTRL base; /* 0x00 */
    s32 comDif; /* 0x1C */
    s32 unk20; /* 0x20 */
    HuVecF target; /* 0x24: where it walks */
    s32 grabCount; /* 0x30 */
    float wait; /* 0x34: seconds */
    float timer; /* 0x38: seconds */
    s32 moves; /* 0x3C */
    s32 presses; /* 0x40 */
    M749_PTMF state; /* 0x44 */
    M749_EVDISPATCH disp; /* 0x50 */
} M749_COMCTRL;

typedef struct M749_ARR4F_s {
    float v[4];
} M749_ARR4F;

typedef struct M749_THING_s M749_THING;

typedef struct M749_FACTORY_s M749_FACTORY;

typedef struct M749_CELLLINK_s {
    s32 next[11]; /* 0x00 */
    s32 num; /* 0x2C */
} M749_CELLLINK;

typedef struct M749_DUST_s {
    M749_LISTENER listener; /* 0x00 */
    M749_PARTICLE part; /* 0x10 */
} M749_DUST;

typedef struct M749_BUBBLES_s {
    s16 id; /* 0x00 */
    u8 pad2[2];
    ANIMDATA *anim; /* 0x04 */
    HU3D_PARTICLE *particle; /* 0x08 */
    HuVecF pos; /* 0x0C */
    HuVecF unk18; /* 0x18 */
    u8 active; /* 0x24 */
    u8 stop; /* 0x25: no new bubbles */
    u8 pad26[2];
} M749_BUBBLES;

typedef struct M749_FLYER_s {
    M749_LISTENER listener; /* 0x00 */
    M749_MODEL model; /* 0x10 */
    u8 pad12[2];
    HuVecF pos; /* 0x14 */
    HuVecF rot; /* 0x20 */
    HuVecF mid; /* 0x2C */
    HuVecF goal; /* 0x38 */
    M749_BUBBLES *bubbles; /* 0x44 */
    u8 done; /* 0x48 */
    u8 pad49[3];
    float scale; /* 0x4C */
    M749_PTMF state; /* 0x50 */
} M749_FLYER;

typedef struct M749_SPARKS_s {
    M749_LISTENER listener; /* 0x00 */
    M749_PARTICLE part; /* 0x10 */
} M749_SPARKS;

typedef struct M749_SMOKE_s {
    M749_LISTENER listener; /* 0x00 */
    HuVecF pos; /* 0x10 */
    s16 id; /* 0x1C */
    u8 pad1E[2];
    ANIMDATA *anim; /* 0x20 */
    HU3D_PARTICLE *particle; /* 0x24 */
    s32 count; /* 0x28 */
} M749_SMOKE;

typedef struct M749_FACTORY_s {
    M749_LISTENER base; /* 0x00 */
    M749_EVRECV recv; /* 0x10 */
    u32 pad14;
    M749_MODEL *cells[11]; /* 0x18: the board's cells */
    M749_MODEL *lit[11]; /* 0x44: the same cells lit up, hidden until the end */
    M749_MODEL *map2; /* 0x70: the second map model, with a motion played now and then */
    float time; /* 0x74 */
    float wait; /* 0x78: seconds until the next motion */
    M749_VECTOR anims; /* 0x7C: vector<ANIMDATA *> */
    M749_VECTOR models; /* 0x88: vector<M749_MODEL *> */
} M749_FACTORY;

typedef struct M749_WORLD_s {
    u32 events; /* 0x00: owns the event broadcaster */
    M749_GOBJMAN man; /* 0x04 */
    M749_FACTORY factory; /* 0x34 */
    u32 padC8;
} M749_WORLD;

typedef struct M749_GAME_s {
    M749_MGCORE core; /* 0x000 */
    M749_THREAD thread; /* 0x030 */
    s32 noResult; /* 0x368: flag 0x30002, set when no result is shown */
    M749_WORLD *world; /* 0x36C */
    M749_TIMER *timer; /* 0x370 */
    u32 pad374;
} M749_GAME;

typedef struct M749_ROSTER_s M749_ROSTER;

typedef struct M749_RANK_s {
    s32 no; /* 0x00 */
    s32 score; /* 0x04 */
} M749_RANK;

typedef BOOL (*M749_RANKLESS)(M749_RANK *a, M749_RANK *b);

typedef struct M749_LINE_s {
    HuVecF a; /* 0x00 */
    HuVecF b; /* 0x0C */
} M749_LINE;

typedef struct M749_FENCE_s {
    M749_LISTENER base; /* 0x00 */
    M749_HOOKOBJ hook; /* 0x10 */
    M749_VECTOR lines; /* 0x18: vector<M749_LINE> */
} M749_FENCE;

struct M749_STAGE_s {
    M749_LISTENER base; /* 0x00 */
    s32 winners[4]; /* 0x10 */
    s32 winnerNum; /* 0x20 */
    M749_GPLAYER *players[4]; /* 0x24 */
    s32 order[4]; /* 0x34 */
    s32 orderNum; /* 0x44 */
    s32 orderSeed; /* 0x48 */
    M749_THING *things[3]; /* 0x4C */
    M749_VECTOR cells; /* 0x58: vector<HuVecF> */
    M749_VECTOR lines; /* 0x64: vector<M749_LINE> */
    u8 pad70[0x24];
    s32 targets[3]; /* 0x94: the player each chaser goes after */
};

typedef struct M749_STAGECAM_s {
    M749_CAMERA cam; /* 0x00 */
    HuVecF basePos; /* 0x24 */
    HuVecF baseTarget; /* 0x30 */
    u8 pad3C[0x10];
    u8 moved; /* 0x4C */
} M749_STAGECAM;

typedef struct M749_VIEW_s {
    M749_LISTENER base; /* 0x00 */
    M749_MODEL model; /* 0x10: the map, hidden, for its camera */
    M749_STAGECAM sc; /* 0x14 */
    M749_STAGECAM saved; /* 0x64 */
    float unkB4; /* 0xB4 */
    float time; /* 0xB8 */
    M749_EVDISPATCH disp; /* 0xBC */
    M749_PTMF state; /* 0xC4 */
} M749_VIEW;

struct M749_THING_s {
    M749_LISTENER base; /* 0x00 */
    M749_MOTMODEL mm; /* 0x10 */
    s32 no; /* 0x20 */
    HuVecF pos; /* 0x24 */
    HuVecF rot; /* 0x30 */
    u32 motion; /* 0x3C */
    s16 item; /* 0x40: the model hooked to its right hand */
    u8 pad42[0xE];
    s32 target; /* 0x50: the player it goes after */
    u8 hit; /* 0x54: the swing has made its sparks */
    float subTime; /* 0x58 */
    s32 sub; /* 0x5C */
    s32 mode; /* 0x60: 0 idle, 1 walking, 2 swinging */
    s32 cell; /* 0x64: the target's cell */
    s32 picks; /* 0x68 */
    float waitTime; /* 0x6C */
    s32 pushes; /* 0x70 */
    float time; /* 0x74 */
    float wait; /* 0x78 */
    M749_SPARKS *sparks; /* 0x7C */
    M749_SMOKE *smoke; /* 0x80 */
    M749_PTMF state; /* 0x84 */
    M749_EVDISPATCH disp; /* 0x90 */
};

typedef struct M749_FISH_s {
    HuVecF pos; /* 0x00 */
    HuVecF vel; /* 0x0C */
    M749_QUAT rot; /* 0x18 */
} M749_FISH;

typedef struct M749_SCHOOL_s {
    M749_LISTENER base; /* 0x00 */
    HuVecF center; /* 0x10 */
    float radius; /* 0x1C */
    M749_VECTOR models; /* 0x20: vector<M749_MODEL> */
    M749_VECTOR fish; /* 0x2C: vector<M749_FISH> */
} M749_SCHOOL;

struct M749_GPLAYER_s {
    M749_LISTENER base; /* 0x00 */
    M749_PLAYER player; /* 0x10 */
    M749_CTRL *ctrl; /* 0x28 */
    s32 playerNo; /* 0x2C */
    s32 charNo; /* 0x30 */
    HuVecF pos; /* 0x34 */
    HuVecF rot; /* 0x40 */
    HuVecF vel; /* 0x4C */
    u32 motion; /* 0x58 */
    u8 started; /* 0x5C */
    s32 score; /* 0x60: frames spent pressing */
    float knockTime; /* 0x64 */
    float introTime; /* 0x68 */
    s32 introSub; /* 0x6C */
    u8 knocked; /* 0x70 */
    s32 cell; /* 0x74 */
    s32 act; /* 0x78: 0 standing, 1 pressing, 2 letting go, 3 knocked down */
    s32 count; /* 0x7C */
    M749_MODEL *marker; /* 0x80: the ring under the player */
    M749_SPARKS *sparks; /* 0x84 */
    M749_EVDISPATCH disp; /* 0x88 */
    M749_PTMF state; /* 0x90 */
};

struct M749_ROSTER_s {
    M749_LISTENER base; /* 0x00 */
    M749_SCOREBOX *boxes[4]; /* 0x10 */
    MGTIMER *timers[4]; /* 0x20: the counters */
    s32 scores[4]; /* 0x30 */
};

/* ---- prototypes ---- */
void fn_1_0(M749_CTRL *ctrl);
M749_PADCTRL *fn_1_58(M749_PADCTRL *ctrl, M749_GPLAYER *player);
void fn_1_BC(M749_PADCTRL *ctrl, M749_INPUT *input);
M749_COMCTRL *fn_1_120(M749_COMCTRL *ctrl, M749_GPLAYER *player, s32 comDif);
M749_COMCTRL *fn_1_3C4(M749_COMCTRL *ctrl, s16 del);
void fn_1_43C(M749_COMCTRL *ctrl, M749_INPUT *input);
void fn_1_48C(M749_COMCTRL *ctrl, M749_INPUT *input);
void fn_1_490(M749_COMCTRL *ctrl, M749_INPUT *input);
void fn_1_668(M749_COMCTRL *ctrl, M749_INPUT *input);
void fn_1_7AC(M749_COMCTRL *ctrl, M749_INPUT *input);
void fn_1_898(M749_COMCTRL *ctrl, M749_INPUT *input);
void fn_1_A70(M749_COMCTRL *ctrl, M749_INPUT *input);
void fn_1_B94(M749_COMCTRL *ctrl, M749_INPUT *input);
void fn_1_C2C(M749_COMCTRL *ctrl);
void fn_1_E44(M749_COMCTRL *ctrl, M749_EVMSG *msg);
void fn_1_EAC(M749_COMCTRL *ctrl, M749_EVMSG *msg);
M749_PADCTRL *fn_1_EF0(M749_PADCTRL *ctrl, s16 del);
M749_CTRL *fn_1_F5C(M749_CTRL *ctrl, s16 del);
void fn_1_FB4(M749_EVDISPATCH *disp, M749_BOUND *bound, s32 key);
M749_PTMFHANDLER *fn_1_1064(M749_PTMFHANDLER *handler, s16 del);
M749_PTMFHANDLER *fn_1_10BC(M749_PTMFHANDLER *handler, s16 del);
void fn_1_1128(M749_PTMFHANDLER *handler, M749_EVMSG *msg);
M749_DUST *fn_1_1174(M749_DUST *dust, ANIMDATA *anim, HuVecF *pos);
M749_DUST *fn_1_13C4(M749_DUST *dust, s16 del);
void fn_1_1434(M749_DUST *dust);
void fn_1_14AC(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_15EC(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M749_BUBBLES *fn_1_1630(M749_BUBBLES *b, HuVecF *pos, s32 camBit);
M749_BUBBLES *fn_1_17F8(M749_BUBBLES *b, s16 del);
void fn_1_1858(M749_BUBBLES *b, HU3D_PARTICLE_DATA *p);
void fn_1_1978(M749_BUBBLES *b);
void fn_1_1BC0(M749_BUBBLES *b, HuVecF *pos);
void fn_1_1C28(M749_BUBBLES *b, HuVecF *drift);
void fn_1_1C44(M749_BUBBLES *b, HuVecF *pos);
void fn_1_1DA8(M749_BUBBLES *b);
M749_FLYER *fn_1_1DB4(M749_FLYER *f, u32 dataNum, HuVecF *pos);
M749_MODEL *fn_1_2138(M749_MODEL *model, s16 del);
M749_FLYER *fn_1_2198(M749_FLYER *f, s16 del);
void fn_1_2250(M749_FLYER *f);
void fn_1_2298(M749_FLYER *f);
void fn_1_22A4(M749_FLYER *f);
void fn_1_2444(M749_FLYER *f);
void fn_1_265C(M749_FLYER *f);
void fn_1_2740(M749_FLYER *f, HuVecF *from, HuVecF *goal);
void fn_1_2990(M749_SPARKS *s, HU3D_PARTICLE_DATA *p);
M749_SPARKS *fn_1_2B80(M749_SPARKS *s, ANIMDATA *anim);
M749_SPARKS *fn_1_2E70(M749_SPARKS *s, s16 del);
void fn_1_2EE0(M749_SPARKS *s);
void fn_1_2EE4(M749_SPARKS *s, HuVecF *pos);
void fn_1_3138(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_32C0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_3304(M749_SMOKE *smoke, s32 i, HU3D_PARTICLE_DATA *p, HuVecF *base, HuVecF *dir);
M749_SMOKE *fn_1_34EC(M749_SMOKE *smoke, ANIMDATA *anim);
M749_SMOKE *fn_1_3874(M749_SMOKE *smoke, s16 del);
void fn_1_38EC(M749_SMOKE *smoke);
void fn_1_38F0(M749_SMOKE *smoke, HuVecF *pos, HuVecF *dir);
void fn_1_3B44(M749_SMOKE *smoke);
void fn_1_3C58(void);
ANIMDATA *fn_1_3C98(u32 dataNum);
M749_FACTORY *fn_1_3CE4(M749_FACTORY *factory);
M749_VECTOR *fn_1_3EFC(M749_VECTOR *vec, s16 del);
M749_VECTOR *fn_1_3F90(M749_VECTOR *vec, s16 del);
M749_VECTOR *fn_1_401C(M749_VECTOR *vec, s16 del);
M749_VECTOR *fn_1_40B0(M749_VECTOR *vec, s16 del);
M749_FACTORY *fn_1_413C(M749_FACTORY *factory, s16 del);
void fn_1_42E4(M749_FACTORY *factory);
void fn_1_456C(M749_FACTORY *factory);
void fn_1_465C(M749_FACTORY *factory);
void fn_1_4738(M749_FACTORY *factory);
void fn_1_4A48(M749_FACTORY *factory);
void fn_1_4A4C(M749_FACTORY *factory);
void fn_1_4A50(M749_FACTORY *factory, M749_EVMSG *msg);
void fn_1_4AC8(M749_FACTORY *factory, M749_EVMSG *msg);
void fn_1_4B80(M749_FACTORY *factory, M749_EVMSG *msg);
M749_VECTOR *fn_1_4C00(M749_VECTOR *vec, s16 del);
void fn_1_503C(M749_EVRECV *recv, M749_EVMSG *msg);
M749_FACTORY *fn_1_5044(M749_EVRECV *recv, s16 del);
void *fn_1_504C(void *obj, s16 del);
void fn_1_50A8(M749_VECTOR *vec);
M749_GAME *fn_1_5144(M749_GAME *game);
M749_GAME *fn_1_526C(M749_GAME *game, s16 del);
void fn_1_5350(M749_GAME *game);
void fn_1_5418(M749_GAME *game);
void fn_1_5450(M749_GAME *game);
u8 fn_1_57A8(M749_GAME *game);
void fn_1_57FC(M749_GAME *game);
BOOL fn_1_5A18(M749_RANK *a, M749_RANK *b);
void fn_1_5A38(M749_GAME *game);
void fn_1_5AEC(M749_GAME *game);
BOOL fn_1_5AF0(M749_GAME *game);
M749_TIMER **fn_1_5AF8(M749_TIMER **owner, s16 del);
M749_WORLD **fn_1_5B50(M749_WORLD **owner, s16 del);
void fn_1_5BF8(M749_RANK *first, M749_RANK *last, M749_RANKLESS less);
void fn_1_6078(M749_RANK *a, M749_RANK *b, M749_RANK *c, M749_RANKLESS less);
void fn_1_6218(M749_RANK *first, M749_RANK *last, M749_RANKLESS less);
void fn_1_62F4(void);
void fn_1_6328(M749_THREAD *thread);
M749_GAME *fn_1_6330(M749_THREAD *thread, s16 del);
M749_FENCE *fn_1_6338(M749_FENCE *fence);
M749_VECTOR *fn_1_6430(M749_VECTOR *vec, s16 del);
M749_VECTOR *fn_1_6490(M749_VECTOR *vec, s16 del);
M749_FENCE *fn_1_64E8(M749_FENCE *fence, s16 del);
void fn_1_65B0(M749_FENCE *fence);
void fn_1_65B4(M749_FENCE *fence, Mtx mtx);
M749_STAGE *fn_1_6838(M749_STAGE *stage);
M749_VECTOR *fn_1_69D4(M749_VECTOR *vec, s16 del);
M749_VECTOR *fn_1_6A34(M749_VECTOR *vec, s16 del);
M749_STAGE *fn_1_6A8C(M749_STAGE *stage, s16 del);
void fn_1_6B54(M749_STAGE *stage);
void fn_1_6B58(M749_STAGE *stage, s32 no);
u8 fn_1_6B78(M749_STAGE *stage, s32 no);
void fn_1_6BC4(M749_STAGE *stage, s32 no);
s32 fn_1_6BE4(M749_STAGE *stage);
void fn_1_6C64(M749_STAGE *stage);
void fn_1_6CC8(M749_STAGE *stage, s32 no, M749_THING *thing);
s32 fn_1_6CD8(M749_STAGE *stage, HuVecF *pos);
u8 fn_1_6D5C(M749_STAGE *stage, s32 no, s32 cell);
u8 fn_1_6DD4(M749_STAGE *stage, s32 no, s32 cell);
HuVecF fn_1_6E38(M749_STAGE *stage, s32 no, HuVecF *pos);
HuVecF fn_1_700C(M749_STAGE *stage, HuVecF *pos);
HuVecF fn_1_7168(M749_STAGE *stage, HuVecF *pos, HuVecF *dir, u8 useDir);
void fn_1_746C(M749_STAGE *stage, HuVecF *pos);
u8 fn_1_75B8(M749_STAGE *stage, HuVecF *pos);
u8 fn_1_7708(M749_STAGE *stage, s32 no);
u8 fn_1_7934(M749_STAGE *stage, HuVecF *pos);
M749_FENCE *fn_1_7B84(M749_FENCE *fence, s16 del);
void *fn_1_7C04(void *obj, s16 del);
void fn_1_7C60(M749_VECTOR *vec, M749_LINE *pos, u32 num, M749_LINE *value);
M749_VECTOR *fn_1_8878(M749_VECTOR *vec, s16 del);
void fn_1_8990(M749_VECTOR *vec);
M749_FENCE *fn_1_8A48(M749_HOOKOBJ *hook, s16 del);
void fn_1_8A50(M749_HOOKOBJ *hook, Mtx mtx);
M749_FENCE *fn_1_8A58(M749_HOOKOBJ *hook, s16 del);
void ObjectSetup(void);
void fn_1_8AC0(void);
M749_VIEW *fn_1_8B40(M749_VIEW *view);
void fn_1_8F9C(M749_VIEW *view);
void fn_1_8FF0(M749_VIEW *view);
void fn_1_909C(M749_VIEW *view);
void fn_1_90A0(M749_VIEW *view);
void fn_1_90A4(M749_VIEW *view, M749_EVMSG *msg);
void fn_1_919C(M749_VIEW *view, M749_EVMSG *msg);
void fn_1_91E0(M749_VIEW *view, M749_EVMSG *msg);
void fn_1_92D8(M749_VIEW *view, float rate);
M749_VIEW *fn_1_93B0(M749_VIEW *view, s16 del);
void fn_1_9444(M749_EVDISPATCH *disp, M749_BOUND *bound, s32 key);
M749_PTMFHANDLER *fn_1_94F4(M749_PTMFHANDLER *handler, s16 del);
void fn_1_9560(M749_PTMFHANDLER *handler, M749_EVMSG *msg);
float fn_1_95AC(float from, float to, float rate);
float fn_1_96B0(HuVecF *dir);
M749_THING *fn_1_9708(M749_THING *thing, s32 no, u32 dataNum, HuVecF *pos, HuVecF *rot);
void fn_1_9D98(M749_THING *thing, u32 motion, u8 loop);
M749_THING *fn_1_9E9C(M749_THING *thing, s16 del);
void fn_1_9F28(M749_THING *thing);
void fn_1_9FE8(M749_THING *thing);
void fn_1_A23C(M749_THING *thing);
void fn_1_A240(M749_THING *thing);
void fn_1_A300(M749_THING *thing);
void fn_1_AB2C(M749_THING *thing);
void fn_1_AC40(M749_THING *thing);
void fn_1_ADF4(M749_THING *thing);
void fn_1_B0F0(M749_THING *thing);
void fn_1_B110(M749_THING *thing, M749_EVMSG *msg);
void fn_1_B224(M749_THING *thing, M749_EVMSG *msg);
void fn_1_B30C(M749_THING *thing, M749_EVMSG *msg);
void fn_1_B3DC(M749_THING *thing, M749_EVMSG *msg);
void fn_1_B4CC(M749_THING *thing, M749_EVMSG *msg);
void fn_1_B6D8(M749_THING *thing, M749_EVMSG *msg);
void fn_1_B7A0(M749_EVDISPATCH *disp, M749_BOUND *bound, s32 key);
M749_PTMFHANDLER *fn_1_B850(M749_PTMFHANDLER *handler, s16 del);
void fn_1_B8BC(M749_PTMFHANDLER *handler, M749_EVMSG *msg);
M749_SCHOOL *fn_1_B908(M749_SCHOOL *school, s32 num, float x, float z, float radius);
M749_VECTOR *fn_1_BDE0(M749_VECTOR *vec, s16 del);
M749_VECTOR *fn_1_BE40(M749_VECTOR *vec, s16 del);
M749_VECTOR *fn_1_BE98(M749_VECTOR *vec, s16 del);
M749_VECTOR *fn_1_BEF8(M749_VECTOR *vec, s16 del);
M749_SCHOOL *fn_1_BF50(M749_SCHOOL *school, s16 del);
float fn_1_BFFC(HuVecF *v, HuVecF *out, float max);
void fn_1_C0E0(M749_SCHOOL *school);
M749_MODEL *fn_1_C90C(M749_MODEL *model, s16 del);
double fn_1_C964(double x);
void fn_1_C978(M749_VECTOR *vec, u32 num, M749_MODEL *value);
void fn_1_CAB8(M749_VECTOR *vec, u32 num, M749_FISH *value);
M749_VECTOR *fn_1_CC30(M749_VECTOR *vec, s16 del);
M749_VECTOR *fn_1_CCBC(M749_VECTOR *vec, s16 del);
void fn_1_CD48(M749_VECTOR *vec);
void fn_1_CDBC(M749_VECTOR *vec);
void fn_1_CE18(void);
void fn_1_CE4C(s16 id, u8 r, u8 g, u8 b);
M749_CTRL *fn_1_CEC4(M749_GPLAYER *gp, s32 no);
M749_GPLAYER *fn_1_CF8C(M749_GPLAYER *gp, s32 no, HuVecF *pos);
M749_GPLAYER *fn_1_D6A4(M749_GPLAYER *gp, s16 del);
void fn_1_D78C(M749_GPLAYER *gp);
void fn_1_D930(M749_GPLAYER *gp, u32 motion, u8 force, u8 once, float shift);
void fn_1_DA14(M749_GPLAYER *gp, u8 win, u8 lose);
void fn_1_DBD4(M749_GPLAYER *gp);
void fn_1_DC58(M749_GPLAYER *gp);
void fn_1_DE4C(M749_GPLAYER *gp);
void fn_1_DFBC(M749_GPLAYER *gp);
void fn_1_DFC8(M749_GPLAYER *gp);
void fn_1_DFCC(M749_GPLAYER *gp);
void fn_1_E22C(M749_GPLAYER *gp);
void fn_1_E32C(M749_GPLAYER *gp);
void fn_1_E450(M749_GPLAYER *gp);
void fn_1_E55C(M749_GPLAYER *gp);
void fn_1_E630(M749_GPLAYER *gp);
void fn_1_E8D4(M749_GPLAYER *gp);
void fn_1_E8D8(M749_GPLAYER *gp);
void fn_1_E8DC(M749_GPLAYER *gp, M749_EVMSG *msg);
void fn_1_EA30(M749_GPLAYER *gp, M749_EVMSG *msg);
void fn_1_EAA0(M749_GPLAYER *gp, M749_EVMSG *msg);
void fn_1_EAE4(M749_GPLAYER *gp, M749_EVMSG *msg);
void fn_1_EE2C(M749_GPLAYER *gp, M749_EVMSG *msg);
M749_CTRL **fn_1_F108(M749_CTRL **owner, s16 del);
void fn_1_F184(M749_EVDISPATCH *disp, M749_BOUND *bound, s32 key);
M749_PTMFHANDLER *fn_1_F234(M749_PTMFHANDLER *handler, s16 del);
void fn_1_F2A0(M749_PTMFHANDLER *handler, M749_EVMSG *msg);
void fn_1_F2EC(void);
M749_ROSTER *fn_1_F36C(M749_ROSTER *roster);
M749_ROSTER *fn_1_F6C8(M749_ROSTER *roster, s16 del);
void fn_1_F78C(M749_ROSTER *roster);
void fn_1_F790(M749_ROSTER *roster);
void fn_1_F810(M749_ROSTER *roster);
void fn_1_F88C(M749_ROSTER *roster, s32 no, s32 score);
s32 fn_1_F8F4(M749_ROSTER *roster, s32 no);
M749_SCOREBOX **fn_1_F904(M749_SCOREBOX **owner, s16 del);
void fn_1_F980(M749_SCOREBOX **slot);
void fn_1_F9AC(M749_SCOREBOX **slot, M749_SCOREBOX *box);
void *fn_1_F9B4(void *obj, s16 del);

/* ---- part 1: controllers, dust, bubbles, flyers, sparks, smoke (0-3C98) ---- */

struct M749_GPLAYER_s;
struct M749_STAGE_s;

/* What a controller reads each frame: the stick as direction bits, buttons pressed and held. */

/* A controller (vtbl lbl_1_data_F0): fills input each frame (vtbl[3]). */

/* The pad controller (0x20, vtbl lbl_1_data_E0). */

/* The computer controller (0x58, vtbl lbl_1_data_D0): walks from cell to cell, now and then
 * waits, and presses A (0x100) to grab what is near. */



/* A board cell's neighbours: the cells one step away. */

/* A dust burst (0x2C, vtbl lbl_1_data_190): 32 particles spread out and fade, then it deletes
 * itself. */

/* Rising bubbles (0x28): 64 particles about a place that come and go while active. */

/* A flyer (0x5C, vtbl lbl_1_data_180): flies up to the front of the stage, spinning, then to a
 * place, where it shrinks away. Trails bubbles. */

/* A spark burst (0x2C, vtbl lbl_1_data_170): 32 sparks thrown up that fall and fade. */

/* A smoke trail (0x2C, vtbl lbl_1_data_160): 16 puffs left behind a moving place, one each
 * eighth frame. */

extern M749_PTMF lbl_1_data_0;
extern M749_PTMF lbl_1_data_C;
extern M749_PTMF lbl_1_data_18;
extern M749_PTMF lbl_1_data_24;
extern M749_PTMF lbl_1_data_30;
extern M749_PTMF lbl_1_data_3C;
extern M749_PTMF lbl_1_data_48;
extern M749_PTMF lbl_1_data_54;
extern s32 lbl_1_data_60[4];
extern M749_PTMF lbl_1_data_70;
extern M749_PTMF lbl_1_data_7C;
extern M749_PTMF lbl_1_data_88;
extern M749_PTMF lbl_1_data_94;
extern M749_PTMF lbl_1_data_A0;
extern M749_PTMF lbl_1_data_AC;
extern M749_PTMF lbl_1_data_B8;
extern M749_PTMF lbl_1_data_C4;
extern void *lbl_1_data_D0[];
extern void *lbl_1_data_E0[];
extern void *lbl_1_data_F0[];
extern void *lbl_1_data_100[];
extern void *lbl_1_data_110[];
extern float lbl_1_data_120;
extern M749_PTMF lbl_1_data_124;
extern M749_PTMF lbl_1_data_130;
extern M749_PTMF lbl_1_data_13C;
extern M749_PTMF lbl_1_data_148;
extern M749_PTMF lbl_1_data_154;
extern void *lbl_1_data_160[];
extern void *lbl_1_data_170[];
extern void *lbl_1_data_180[];
extern void *lbl_1_data_190[];

extern M749_STAGE *lbl_1_bss_0;
extern M749_FACTORY *lbl_1_bss_14;
float lbl_1_bss_10;

/* Wait between moves by level, and the random extra. */
const float lbl_1_rodata_10[4] = { 1.0f, 0.8f, 0.8f, 0.2f };
const float lbl_1_rodata_20[4] = { 0.8f, 0.5f, 0.5f, 0.4f };
/* Moves between waits by level. */
const s32 lbl_1_rodata_34[4] = { 4, 5, 6, 6 };
const float lbl_1_rodata_44[4] = { 1.0f, 0.8f, 0.8f, 0.2f };
const float lbl_1_rodata_54[4] = { 0.8f, 0.5f, 0.5f, 0.4f };
/* The cells next to each of the board's 11 cells. */
const M749_CELLLINK lbl_1_rodata_70[11] = {
    { { 2, 3 }, 2 },
    { { 2, 5 }, 2 },
    { { 0, 1, 3, 5, 6 }, 5 },
    { { 0, 2, 4, 6, 7 }, 5 },
    { { 3, 7 }, 2 },
    { { 1, 2, 6, 8, 9 }, 5 },
    { { 2, 3, 5, 7, 9 }, 5 },
    { { 3, 4, 6, 9, 10 }, 5 },
    { { 5, 9 }, 2 },
    { { 5, 6, 7, 8, 10 }, 5 },
    { { 6, 7, 9 }, 3 },
};
const GXColor lbl_1_rodata_280 = { 0xF0, 0xF0, 0xE6, 0x80 };

void fn_1_C2C(M749_COMCTRL *ctrl);
s32 fn_1_6CD8(M749_STAGE *stage, HuVecF *pos);
u8 fn_1_6D5C(M749_STAGE *stage, s32 playerNo, s32 cell);
void fn_1_FB4(M749_EVDISPATCH *disp, M749_BOUND *bound, s32 key);
void fn_1_14AC(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_15EC(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_1978(M749_BUBBLES *bubbles);
void fn_1_3138(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_32C0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_3B44(M749_SMOKE *smoke);

/* A controller's frame: clears the input and has the controller fill it. */
void fn_1_0(M749_CTRL *ctrl)
{
    ctrl->input.dir = 0;
    ctrl->input.btnDown = 0;
    ctrl->input.btn = 0;
    ((void (*)(M749_CTRL *, M749_INPUT *))ctrl->vtbl[3])(ctrl, &ctrl->input);
}

M749_PADCTRL *fn_1_58(M749_PADCTRL *ctrl, M749_GPLAYER *player)
{
    ctrl->base.vtbl = lbl_1_data_F0;
    ctrl->base.player = player;
    ctrl->base.vtbl = lbl_1_data_E0;
    ctrl->padNo = GwPlayerConf[player->playerNo].padNo;
    return ctrl;
}

void fn_1_BC(M749_PADCTRL *ctrl, M749_INPUT *input)
{
    s32 pad = ctrl->padNo;
    input->dir = HuPadDStkRep[pad];
    input->btnDown = HuPadBtnDown[pad];
    input->btn = HuPadBtn[pad];
}

static inline void M749_Bind(M749_BOUND *out, M749_PTMF *ptmf, void *obj)
{
    M749_BOUND b;
    b.ptmf = *ptmf;
    b.obj = obj;
    *out = b;
}

M749_COMCTRL *fn_1_120(M749_COMCTRL *ctrl, M749_GPLAYER *player, s32 comDif)
{
    float extra[4];
    float base[4];
    M749_BOUND bound;
    M749_PTMF ptmf;

    ctrl->base.vtbl = lbl_1_data_F0;
    ctrl->base.player = player;
    ctrl->base.vtbl = lbl_1_data_D0;
    ctrl->comDif = comDif;
    ctrl->unk20 = 0;
    ctrl->grabCount = 1;
    ctrl->presses = 0;
    fn_1_1C95C(&ctrl->disp, 0);
    ptmf = lbl_1_data_0;
    M749_Bind(&bound, &ptmf, ctrl);
    fn_1_FB4(&ctrl->disp, &bound, 2);
    ptmf = lbl_1_data_C;
    M749_Bind(&bound, &ptmf, ctrl);
    fn_1_FB4(&ctrl->disp, &bound, 3);
    ctrl->target.x = 0.0f;
    ctrl->target.y = 0.0f;
    ctrl->target.z = 0.0f;
    M749_SETSTATE(ctrl, lbl_1_data_18);
    *(M749_ARR4F *)extra = *(M749_ARR4F *)lbl_1_rodata_10;
    *(M749_ARR4F *)base = *(M749_ARR4F *)lbl_1_rodata_20;
    ctrl->wait = base[ctrl->comDif] + fn_1_26D08(extra[ctrl->comDif]);
    ctrl->timer = 0.0f;
    ctrl->moves = (u8)fn_1_26C5C() + 1;
    return ctrl;
}

M749_COMCTRL *fn_1_3C4(M749_COMCTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.vtbl = lbl_1_data_D0;
        fn_1_1C9F0(&ctrl->disp, -1);
        if (ctrl) {
            ctrl->base.vtbl = lbl_1_data_F0;
        }
        if (del > 0) {
            fn_1_13F2C(ctrl);
        }
    }
    return ctrl;
}

void fn_1_43C(M749_COMCTRL *ctrl, M749_INPUT *input)
{
    if (fn_1_13CE4(&ctrl->state)) {
        M749_CALLPTMF2(ctrl->state, ctrl, input);
    }
}

void fn_1_48C(M749_COMCTRL *ctrl, M749_INPUT *input) { }

/* Walking to the target cell: the stick points at it; once there it either waits or presses A. */
void fn_1_490(M749_COMCTRL *ctrl, M749_INPUT *input)
{
    M749_GPLAYER *player = ctrl->base.player;
    HuVecF pos;
    HuVecF d;
    u32 dir;

    {
        HuVecF p = player->pos;
        pos = p;
    }
    dir = 0;
    PSVECSubtract(&ctrl->target, &pos, &d);
    if (0.0f != d.x) {
        if (d.x < 0.0f) {
            dir |= 1;
        } else {
            dir |= 2;
        }
    }
    if (0.0f != d.z) {
        if (d.z < 0.0f) {
            dir |= 8;
        } else {
            dir |= 4;
        }
    }
    input->dir = dir;
    if (ctrl->target.x != pos.x || ctrl->target.z != pos.z) {
        return;
    }
    if (ctrl->moves % lbl_1_rodata_34[ctrl->comDif] != 0) {
        ctrl->presses = 0;
        M749_SETSTATE(ctrl, lbl_1_data_24);
    } else {
        M749_SETSTATE(ctrl, lbl_1_data_30);
    }
    ctrl->moves++;
}

/* Waiting a random time by level. */
void fn_1_668(M749_COMCTRL *ctrl, M749_INPUT *input)
{
    s32 dif;
    float r;

    ctrl->timer += 0.016666666666666666;
    if (ctrl->timer >= ctrl->wait) {
        dif = ctrl->comDif;
        r = M749_ABS(fn_1_26D08(lbl_1_rodata_44[dif]));
        ctrl->wait = lbl_1_rodata_54[dif] + r;
        ctrl->timer = 0.0f;
        ctrl->presses = 0;
        M749_SETSTATE(ctrl, lbl_1_data_3C);
    }
}

/* Pressing A up to four times; once the player grabs, watches what it holds. */
void fn_1_7AC(M749_COMCTRL *ctrl, M749_INPUT *input)
{
    input->btn |= 0x100;
    ctrl->presses++;
    if (ctrl->presses < 4) {
        if (ctrl->base.player->act == 1) {
            M749_SETSTATE(ctrl, lbl_1_data_48);
        }
    } else {
        fn_1_C2C(ctrl);
        M749_SETSTATE(ctrl, lbl_1_data_54);
    }
}

/* Holding: walks on once the cell is free, or decides about a thing in reach. */
void fn_1_898(M749_COMCTRL *ctrl, M749_INPUT *input)
{
    M749_STAGE *stage;
    s32 cell;
    s32 i;

    input->btn |= 0x100;
    stage = lbl_1_bss_0;
    cell = ctrl->base.player->cell;
    if (fn_1_6D5C(stage, ctrl->base.player->playerNo, cell) == 1) {
        fn_1_C2C(ctrl);
        M749_SETSTATE(ctrl, lbl_1_data_70);
        return;
    }
    for (i = 0; i < 3; i++) {
        M749_THING *thing = stage->things[i];
        if (cell == thing->cell && thing->mode == 2) {
            if (ctrl->grabCount % lbl_1_data_60[ctrl->comDif] != 0) {
                M749_SETSTATE(ctrl, lbl_1_data_7C);
            } else {
                M749_SETSTATE(ctrl, lbl_1_data_88);
            }
            ctrl->grabCount++;
        }
    }
}

void fn_1_A70(M749_COMCTRL *ctrl, M749_INPUT *input)
{
    M749_STAGE *stage;
    s32 cell;

    input->btn |= 0x100;
    stage = lbl_1_bss_0;
    cell = ctrl->base.player->cell;
    if (fn_1_6D5C(stage, ctrl->base.player->playerNo, cell) == 1) {
        fn_1_C2C(ctrl);
        M749_SETSTATE(ctrl, lbl_1_data_94);
    } else if (ctrl->base.player->act == 3) {
        M749_SETSTATE(ctrl, lbl_1_data_A0);
    }
}

void fn_1_B94(M749_COMCTRL *ctrl, M749_INPUT *input)
{
    if (ctrl->base.player->act != 2 && ctrl->base.player->act != 3) {
        fn_1_C2C(ctrl);
        M749_SETSTATE(ctrl, lbl_1_data_AC);
    }
}

/* Picks the next cell: a neighbour (in a random direction of the list) that some other player
 * is not on, or else any neighbour. */
void fn_1_C2C(M749_COMCTRL *ctrl)
{
    M749_STAGE *stage = lbl_1_bss_0;
    HuVecF pos = ctrl->base.player->pos;
    s32 cell = fn_1_6CD8(stage, &pos);
    s32 num = lbl_1_rodata_70[cell].num;
    s32 pick = -1;
    u8 ok = 0;
    s32 next = 0;
    s32 rev = fn_1_26C5C() & 1;
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < num; i++) {
        j = i;
        if (rev) {
            j = num - 1 - i;
        }
        next = lbl_1_rodata_70[cell].next[j];
        for (k = 0; k < 4; k++) {
            M749_GPLAYER *other = stage->players[k];
            if (k != ctrl->base.player->playerNo && next != other->cell) {
                ok = 1;
                break;
            }
        }
        if (ok == 1) {
            pick = next;
            break;
        }
    }
    if (pick == -1) {
        pick = lbl_1_rodata_70[cell].next[M749_ABS(fn_1_26C5C() % num)];
    }
    {
        HuVecF p = ((HuVecF *)stage->cells.data)[pick];
        ctrl->target.x = p.x;
        ctrl->target.y = p.y;
        ctrl->target.z = p.z;
    }
}

/* Event 2: stops and waits. */
void fn_1_E44(M749_COMCTRL *ctrl, M749_EVMSG *msg)
{
    fn_1_C2C(ctrl);
    M749_SETSTATE(ctrl, lbl_1_data_B8);
}

void fn_1_EAC(M749_COMCTRL *ctrl, M749_EVMSG *msg)
{
    M749_SETSTATE(ctrl, lbl_1_data_C4);
}

M749_PADCTRL *fn_1_EF0(M749_PADCTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.vtbl = lbl_1_data_E0;
        if (ctrl) {
            ctrl->base.vtbl = lbl_1_data_F0;
        }
        if (del > 0) {
            fn_1_13F2C(ctrl);
        }
    }
    return ctrl;
}

M749_CTRL *fn_1_F5C(M749_CTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->vtbl = lbl_1_data_F0;
        if (del > 0) {
            fn_1_13F2C(ctrl);
        }
    }
    return ctrl;
}

void fn_1_FB4(M749_EVDISPATCH *disp, M749_BOUND *bound, s32 key)
{
    M749_PTMFHANDLER *handler = fn_1_13E2C(sizeof(M749_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_110;
        handler->vtbl = lbl_1_data_100;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1CB30(disp, (M749_EVHANDLER *)handler, key);
}

M749_PTMFHANDLER *fn_1_1064(M749_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_110;
        if (del > 0) {
            fn_1_13F2C(handler);
        }
    }
    return handler;
}

M749_PTMFHANDLER *fn_1_10BC(M749_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_100;
        if (handler) {
            handler->vtbl = lbl_1_data_110;
        }
        if (del > 0) {
            fn_1_13F2C(handler);
        }
    }
    return handler;
}

void fn_1_1128(M749_PTMFHANDLER *handler, M749_EVMSG *msg)
{
    M749_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

M749_DUST *fn_1_1174(M749_DUST *dust, ANIMDATA *anim, HuVecF *pos)
{
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *p;
    HU3D_PARTICLE_DATA *end;
    float a;

    fn_1_1D62C(&dust->listener, 5);
    dust->listener.vtbl = lbl_1_data_190;
    fn_1_25428(&dust->part, fn_1_14AC, anim, 32);
    fn_1_21E58(&dust->part.model, pos);
    fn_1_22104(&dust->part.model, 1);
    fn_1_220CC(&dust->part.model, 2);
    fn_1_25684(&dust->part, 0.0f);
    fn_1_256C8(&dust->part, 0.0f);
    Hu3DParticleBlendModeSet(dust->part.model.id, 0);
    particle = fn_1_2553C(&dust->part);
    p = particle->data;
    end = particle->data + particle->maxCnt;
    for (; p != end; p++) {
        a = fn_1_26D40(-3.1415927f, 3.1415927f);
        p->vel.x = 7.0 * cos(a);
        p->vel.y = 0.33333334f;
        p->vel.z = 7.0 * sin(a);
        p->pos.x = 3.0f * p->vel.x;
        p->pos.y = 100.0f * fn_1_26D40(0.0f, 0.5f);
        p->pos.z = 2.5f * p->vel.z;
        p->color.r = lbl_1_rodata_280.r;
        p->color.g = lbl_1_rodata_280.g;
        p->color.b = lbl_1_rodata_280.b;
        p->color.a = lbl_1_rodata_280.a;
        p->time = 0;
        p->parManId = (fn_1_26C5C() & 3) + 2;
        p->scale = 75.0f;
    }
    particle->dataCnt = 1;
    return dust;
}

M749_DUST *fn_1_13C4(M749_DUST *dust, s16 del)
{
    if (dust) {
        dust->listener.vtbl = lbl_1_data_190;
        fn_1_254C4(&dust->part, 0);
        fn_1_1D708(&dust->listener, 0);
        if (del > 0) {
            fn_1_13F2C(dust);
        }
    }
    return dust;
}

/* Deletes itself once every particle has faded. */
void fn_1_1434(M749_DUST *dust)
{
    HU3D_PARTICLE *particle = fn_1_2553C(&dust->part);
    if (particle->dataCnt == 0) {
        M749_DUST *p = dust;
        if (p) {
            M749_VDEL(p, 1);
        }
    }
}

/* The dust hook: spread and slow down, fade in to 0x80, then out; dataCnt counts the live ones. */
void fn_1_14AC(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;
    s32 live = 0;
    HU3D_PARTICLE_DATA *p = particle->data;
    s32 a;

    for (; p != end; p++) {
        if (p->time >= 2) {
            continue;
        }
        PSVECAdd(&p->vel, &p->pos, &p->pos);
        p->vel.x *= 0.9f;
        p->vel.z *= 0.9f;
        p->scale += 0.16666666666666666;
        a = p->color.a;
        if (p->time == 0) {
            a += 8;
            if (a > 0x80) {
                a = 0x80;
                p->time++;
            }
        } else if (p->time == 1) {
            a -= p->parManId;
            if (a < 0) {
                a = 0;
                p->scale = 0.0f;
                p->time++;
            }
        }
        p->color.a = a;
        live++;
    }
    particle->dataCnt = live;
}

void fn_1_15EC(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M749_BUBBLES *bubbles = particle->work;
    fn_1_1978(bubbles);
}

static inline void M749_BubblesInit(M749_BUBBLES *b, HuVecF *pos, u16 camBit)
{
    s16 id;

    b->active = 0;
    b->stop = 0;
    b->anim = ((ANIMDATA **)lbl_1_bss_14->anims.data)[1];
    id = Hu3DParticleCreate(b->anim, 64);
    b->particle = Hu3DData[id].hookData;
    b->particle->work = b;
    Hu3DParticleHookSet(id, fn_1_15EC);
    Hu3DParticleColSet(id, 0xFF, 0xFF, 0xFF);
    Hu3DParticleTPLvlSet(id, 0.0f);
    Hu3DParticleBlendModeSet(id, 1);
    Hu3DParticleHookSet(id, fn_1_15EC);
    Hu3DModelLayerSet(id, 2);
    Hu3DModelCameraSet(id, camBit);
    Hu3DModelPosSet(id, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(id, 0.0f, 0.0f, 0.0f);
    b->pos.x = pos->x;
    b->pos.y = pos->y;
    b->pos.z = pos->z;
    b->unk18.x = 0.0f;
    b->unk18.y = 0.0f;
    b->unk18.z = 0.0f;
    b->id = id;
}

M749_BUBBLES *fn_1_1630(M749_BUBBLES *b, HuVecF *pos, s32 camBit)
{
    M749_BubblesInit(b, pos, camBit);
    return b;
}

M749_BUBBLES *fn_1_17F8(M749_BUBBLES *b, s16 del)
{
    if (b) {
        b->particle->work = NULL;
        Hu3DModelKill(b->id);
        if (del > 0) {
            fn_1_13F2C(b);
        }
    }
    return b;
}

/* A new bubble near the place, of a random colour. */
static inline void M749_BubbleNew(M749_BUBBLES *b, HU3D_PARTICLE_DATA *p)
{
    u32 c;

    p->time = 0;
    p->parManId = (fn_1_26C5C() & 0xF) + 4;
    p->pos.x = b->pos.x + fn_1_26D08(50.0f);
    p->pos.y = b->pos.y;
    p->pos.z = b->pos.z + fn_1_26D08(50.0f);
    p->scale = 100.0f * (0.2f + fn_1_26D08(0.2f));
    p->zRot = 0.017453292f * fn_1_26D08(360.0f);
    c = fn_1_26C5C();
    p->color.r = c;
    p->color.g = c >> 8;
    p->color.b = c >> 16;
    p->color.a = 0;
}

void fn_1_1858(M749_BUBBLES *b, HU3D_PARTICLE_DATA *p)
{
    M749_BubbleNew(b, p);
}

/* The bubbles hook: fade in, then out, spinning as they sink; once stopped and all gone, hides. */
void fn_1_1978(M749_BUBBLES *b)
{
    HU3D_MODEL *model;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *p;
    u8 allGone;
    s32 i;

    if (!b->active) {
        return;
    }
    model = &Hu3DData[b->id];
    particle = b->particle;
    allGone = 1;
    p = particle->data;
    for (i = 0; i < particle->maxCnt; i++, p++) {
        if (p->time == 0xFF) {
            if (b->stop) {
                continue;
            }
            M749_BubbleNew(b, p);
        }
        if (p->time == 0) {
            p->color.a += p->parManId;
            if (p->color.a > 0xDC) {
                p->color.a = 0xFF;
                p->time++;
            }
        } else {
            p->color.a -= p->parManId;
            if (p->color.a < 0x14) {
                p->color.a = 0;
                p->time = 0xFF;
            }
        }
        p->zRot += 0.017453292f;
        p->pos.y -= 1.6666666666666667;
        allGone = 0;
    }
    if (allGone == 1) {
        b->stop = 1;
        Hu3DModelAttrSet(b->id, 1);
    }
    (void)model;
}

static inline void M749_BubblesShow(M749_BUBBLES *b, HuVecF *pos)
{
    b->pos.x = pos->x;
    b->pos.y = pos->y;
    b->pos.z = pos->z;
    b->active = 1;
    b->stop = 0;
    Hu3DModelAttrReset(b->id, 1);
}

/* Moves the bubbles to pos and shows them. */
void fn_1_1BC0(M749_BUBBLES *b, HuVecF *pos)
{
    M749_BubblesShow(b, pos);
}

/* Sets the bubbles' drift (not called). */
void fn_1_1C28(M749_BUBBLES *b, HuVecF *drift)
{
    b->unk18.x = drift->x;
    b->unk18.y = drift->y;
    b->unk18.z = drift->z;
}

static inline void M749_BubblesStart(M749_BUBBLES *b, HuVecF *pos)
{
    HU3D_PARTICLE *particle = b->particle;
    HU3D_PARTICLE_DATA *p = particle->data;
    s32 i;

    b->active = 1;
    b->stop = 0;
    b->pos.x = pos->x;
    b->pos.y = pos->y;
    b->pos.z = pos->z;
    for (i = 0; i < particle->maxCnt; i++, p++) {
        M749_BubbleNew(b, p);
    }
}

/* Starts the bubbles at pos with every bubble new. */
void fn_1_1C44(M749_BUBBLES *b, HuVecF *pos)
{
    M749_BubblesStart(b, pos);
}

void fn_1_1DA8(M749_BUBBLES *b)
{
    b->stop = 1;
}

M749_FLYER *fn_1_1DB4(M749_FLYER *f, u32 dataNum, HuVecF *pos)
{
    M749_BUBBLES *b;

    fn_1_1D62C(&f->listener, 6);
    fn_1_2188C(&f->model, dataNum);
    f->listener.vtbl = lbl_1_data_180;
    f->pos = *pos;
    f->done = 0;
    f->scale = 1.0f;
    f->goal.x = 0.0f;
    f->goal.y = 0.0f;
    f->goal.z = 0.0f;
    b = fn_1_13E2C(sizeof(M749_BUBBLES));
    if (b) {
        M749_BubblesInit(b, &f->pos, 1);
    }
    f->bubbles = b;
    fn_1_220CC(&f->model, 7);
    fn_1_22104(&f->model, 1);
    fn_1_21D38(&f->model, 1);
    fn_1_22790(&f->model);
    f->rot.x = -90.0f;
    f->rot.y = 0.0f;
    f->rot.z = 0.0f;
    fn_1_21E58(&f->model, &f->pos);
    fn_1_21EE8(&f->model, &f->rot);
    f->mid.x = 0.0f;
    f->mid.y = 500.0f;
    f->mid.z = 400.0f;
    M749_SETSTATE(f, lbl_1_data_124);
    return f;
}

M749_MODEL *fn_1_2138(M749_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            fn_1_21CF0(model, -1);
        }
        if (del > 0) {
            fn_1_13F2C(model);
        }
    }
    return model;
}

M749_FLYER *fn_1_2198(M749_FLYER *f, s16 del)
{
    if (f) {
        M749_BUBBLES *b;
        f->listener.vtbl = lbl_1_data_180;
        b = f->bubbles;
        if (b) {
            b->particle->work = NULL;
            Hu3DModelKill(b->id);
            fn_1_13F2C(b);
        }
        if (&f->model && &f->model) {
            fn_1_21CF0(&f->model, -1);
        }
        fn_1_1D708(&f->listener, 0);
        if (del > 0) {
            fn_1_13F2C(f);
        }
    }
    return f;
}

void fn_1_2250(M749_FLYER *f)
{
    if (fn_1_13CE4(&f->state)) {
        M749_CALLPTMF1(f->state, f);
    }
}

/* Hidden: says it is done. */
void fn_1_2298(M749_FLYER *f)
{
    f->done = 1;
}

/* To the front of the stage, spinning. */
void fn_1_22A4(M749_FLYER *f)
{
    HuVecF d;
    float dist;

    f->pos.x += 0.1f * (f->mid.x - f->pos.x);
    f->pos.y += 0.1f * (f->mid.y - f->pos.y);
    f->pos.z += 0.1f * (f->mid.z - f->pos.z);
    f->rot.y += 6.0;
    PSVECSubtract(&f->mid, &f->pos, &d);
    dist = PSVECMag(&d);
    fn_1_21E58(&f->model, &f->pos);
    fn_1_21EE8(&f->model, &f->rot);
    M749_BubblesShow(f->bubbles, &f->pos);
    if (!(dist > 50.0f)) {
        M749_SETSTATE(f, lbl_1_data_130);
    }
}

/* To the goal, spinning; lands tilted there. */
void fn_1_2444(M749_FLYER *f)
{
    HuVecF d;
    float dist;
    u8 there;

    f->pos.x += 0.1f * (f->goal.x - f->pos.x);
    f->pos.y += 0.1f * (f->goal.y - f->pos.y);
    f->pos.z += 0.1f * (f->goal.z - f->pos.z);
    f->rot.y += 6.0;
    PSVECSubtract(&f->goal, &f->pos, &d);
    dist = PSVECMag(&d);
    there = 0;
    if (dist < 10.0f) {
        f->pos = f->goal;
        f->rot.x = -45.0f;
        f->rot.y = 0.0f;
        there = 1;
    }
    fn_1_21E58(&f->model, &f->pos);
    fn_1_21EE8(&f->model, &f->rot);
    M749_BubblesShow(f->bubbles, &f->pos);
    if (there) {
        f->bubbles->stop = 1;
        f->scale = 1.0f;
        M749_SETSTATE(f, lbl_1_data_13C);
    }
}

/* Shrinks away. */
void fn_1_265C(M749_FLYER *f)
{
    f->scale += -f->scale / 12.0f;
    if (f->scale < 0.3f) {
        f->done = 1;
    }
    if (f->scale < 0.1f) {
        f->scale = 0.0f;
        fn_1_21D38(&f->model, 1);
        M749_SETSTATE(f, lbl_1_data_148);
    }
    fn_1_2204C(&f->model, f->scale);
}

/* Sends it from from to goal. */
void fn_1_2740(M749_FLYER *f, HuVecF *from, HuVecF *goal)
{
    f->pos = *from;
    f->goal = *goal;
    f->rot.x = -90.0f;
    f->rot.y = 0.0f;
    f->rot.z = 0.0f;
    fn_1_21D70(&f->model, 1);
    fn_1_21E58(&f->model, &f->pos);
    fn_1_21EE8(&f->model, &f->rot);
    M749_BubblesStart(f->bubbles, &f->pos);
    f->done = 0;
    f->scale = 1.0f;
    fn_1_2204C(&f->model, f->scale);
    M749_SETSTATE(f, lbl_1_data_154);
}

/* A new spark: thrown up and out at a random angle. */
static inline void M749_SparkNew(HU3D_PARTICLE_DATA *p)
{
    float a;

    p->time = 0;
    p->parManId = (fn_1_26C5C() & 0xF) + 7;
    a = fn_1_26D40(-3.1415927f, 3.1415927f);
    p->vel.x = 0.016666666666666666 * (100.0 * (3.0 * cos(a)));
    p->vel.y = 0.016666666666666666 * (100.0f * (0.5f + fn_1_26D08(2.0f)));
    p->vel.z = 0.016666666666666666 * (100.0 * (3.0 * sin(a)));
    p->pos.x = 4.0f * p->vel.x;
    p->pos.y = 100.0f * fn_1_26D08(0.5f);
    p->pos.z = 4.0f * p->vel.z;
    p->scale = 100.0f * (0.5f + fn_1_26D08(0.5f));
    p->zRot = 0.017453292f * fn_1_26D08(360.0f);
    p->color.a = 0;
}

void fn_1_2990(M749_SPARKS *s, HU3D_PARTICLE_DATA *p)
{
    M749_SparkNew(p);
}

M749_SPARKS *fn_1_2B80(M749_SPARKS *s, ANIMDATA *anim)
{
    HuVecF pos;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *p;
    HU3D_PARTICLE_DATA *end;

    fn_1_1D62C(&s->listener, 5);
    s->listener.vtbl = lbl_1_data_170;
    fn_1_25428(&s->part, fn_1_3138, anim, 32);
    Hu3DParticleColSet(s->part.model.id, 0xF0, 0xDC, 0x64);
    Hu3DParticleBlendModeSet(s->part.model.id, 0);
    fn_1_220CC(&s->part.model, 3);
    fn_1_22104(&s->part.model, 1);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    fn_1_21E58(&s->part.model, &pos);
    particle = fn_1_2553C(&s->part);
    p = particle->data;
    end = particle->data + particle->maxCnt;
    for (; p != end; p++) {
        M749_SparkNew(p);
    }
    fn_1_21D38(&s->part.model, 1);
    return s;
}

M749_SPARKS *fn_1_2E70(M749_SPARKS *s, s16 del)
{
    if (s) {
        s->listener.vtbl = lbl_1_data_170;
        fn_1_254C4(&s->part, 0);
        fn_1_1D708(&s->listener, 0);
        if (del > 0) {
            fn_1_13F2C(s);
        }
    }
    return s;
}

void fn_1_2EE0(M749_SPARKS *s) { }

/* Bursts at pos with every spark new. */
void fn_1_2EE4(M749_SPARKS *s, HuVecF *pos)
{
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *p;
    HU3D_PARTICLE_DATA *end;

    fn_1_21D70(&s->part.model, 1);
    fn_1_21E58(&s->part.model, pos);
    particle = fn_1_2553C(&s->part);
    p = particle->data;
    end = particle->data + particle->maxCnt;
    for (; p != end; p++) {
        M749_SparkNew(p);
    }
}

/* The sparks hook: fade in, then out by 8, falling under half gravity and slowing. */
void fn_1_3138(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *p = particle->data;
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;
    s32 a;
    float vy;

    for (; p != end; p++) {
        if (p->time == 2) {
            continue;
        }
        a = p->color.a;
        if (p->time == 0) {
            a += p->parManId;
            if (a > 0xFF) {
                a = 0xFF;
                p->time++;
            }
        } else if (p->time == 1) {
            a -= 8;
            if (a < 0) {
                a = 0;
                p->time++;
            }
        }
        p->color.a = a;
        p->scale += 0.16666666666666666;
        vy = p->vel.y;
        p->vel.y += 0.5f * -lbl_1_bss_10;
        vy = 0.5f * (vy + p->vel.y);
        p->pos.y += vy;
        p->vel.x *= 0.9f;
        p->vel.z *= 0.9f;
        p->pos.x += p->vel.x;
        p->pos.z += p->vel.z;
    }
}

void fn_1_32C0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M749_SMOKE *smoke = particle->work;
    fn_1_3B44(smoke);
}

static inline void M749_VecSetD(HuVecF *v, double x, double y, double z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* A new puff at base, drifting along dir and off to one side (the other side for odd i). */
static inline void M749_PuffNew(s32 i, HU3D_PARTICLE_DATA *p, HuVecF *base, HuVecF *dir)
{
    HuVecF n;
    HuVecF side;

    p->time = 0;
    p->scale = 50.0f + 100.0f * fn_1_26D08(0.2f);
    p->vel.x = dir->x;
    p->vel.y = dir->y;
    p->vel.z = dir->z;
    PSVECScale(&p->vel, &p->vel, 0.2f);
    PSVECNormalize(dir, &n);
    side.x = 100.0f * (0.2f * n.z);
    side.z = 100.0f * (0.2f * -n.x);
    side.y = 0.0f;
    if (i & 1) {
        PSVECScale(&side, &side, -1.0f);
    }
    M749_VecSetD(&p->pos, side.x + base->x, 0.5f * p->scale, side.z + base->z);
    p->zRot = 0.017453292f * fn_1_26D08(360.0f);
    p->color.a = 0;
}

void fn_1_3304(M749_SMOKE *smoke, s32 i, HU3D_PARTICLE_DATA *p, HuVecF *base, HuVecF *dir)
{
    M749_PuffNew(i, p, base, dir);
}

M749_SMOKE *fn_1_34EC(M749_SMOKE *smoke, ANIMDATA *anim)
{
    s16 id;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *p;
    HU3D_PARTICLE_DATA *end;
    s32 i;

    fn_1_1D62C(&smoke->listener, 5);
    smoke->listener.vtbl = lbl_1_data_160;
    smoke->anim = anim;
    smoke->count = 0;
    smoke->pos.x = 0.0f;
    smoke->pos.y = 0.0f;
    smoke->pos.z = 0.0f;
    id = Hu3DParticleCreate(smoke->anim, 16);
    smoke->particle = Hu3DData[id].hookData;
    smoke->particle->work = smoke;
    Hu3DParticleHookSet(id, fn_1_32C0);
    Hu3DParticleColSet(id, 0xFA, 0xE6, 0xC8);
    Hu3DParticleBlendModeSet(id, 0);
    Hu3DModelLayerSet(id, 3);
    Hu3DModelCameraSet(id, 1);
    Hu3DModelPosSet(id, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(id, 0.0f, 0.0f, 0.0f);
    smoke->id = id;
    particle = smoke->particle;
    p = particle->data;
    end = particle->data + particle->maxCnt;
    for (i = 0; p != end; p++, i++) {
        HuVecF zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        M749_PuffNew(i, p, &smoke->pos, &zero);
        p->scale = 0.0f;
        p->time = -1;
    }
    return smoke;
}

M749_SMOKE *fn_1_3874(M749_SMOKE *smoke, s16 del)
{
    if (smoke) {
        smoke->listener.vtbl = lbl_1_data_160;
        smoke->particle->work = NULL;
        Hu3DModelKill(smoke->id);
        fn_1_1D708(&smoke->listener, 0);
        if (del > 0) {
            fn_1_13F2C(smoke);
        }
    }
    return smoke;
}

void fn_1_38EC(M749_SMOKE *smoke) { }

/* Each eighth call, a free puff starts at pos drifting along dir. */
void fn_1_38F0(M749_SMOKE *smoke, HuVecF *pos, HuVecF *dir)
{
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *p;
    HU3D_PARTICLE_DATA *end;
    s32 i;

    if (smoke->count < 7) {
        smoke->count++;
        return;
    }
    smoke->count = 0;
    smoke->pos = *pos;
    particle = smoke->particle;
    p = particle->data;
    end = particle->data + particle->maxCnt;
    for (i = 0; p != end; p++, i++) {
        if (p->time == -1) {
            M749_PuffNew(i, p, pos, dir);
            break;
        }
    }
}

/* The smoke hook: fade in fast, then out slowly while growing and drifting. */
void fn_1_3B44(M749_SMOKE *smoke)
{
    HU3D_PARTICLE *particle = smoke->particle;
    HU3D_PARTICLE_DATA *p = particle->data;
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;
    s32 a;

    for (; p != end; p++) {
        if (p->time == -1) {
            continue;
        }
        a = p->color.a;
        if (p->time == 0) {
            a += 0x20;
            if (a > 0xFF) {
                a = 0xFF;
                p->time++;
            }
        } else {
            a -= 6;
            if (a < 0) {
                a = 0xFF;
                p->scale = 0.0f;
                p->time = -1;
            }
        }
        p->color.a = a;
        p->scale += 0.5000000317891439;
        p->pos.x += p->vel.x;
        p->pos.y = 0.5f * p->scale;
        p->pos.z += p->vel.z;
    }
}

/* Gravity per frame squared (lbl_1_data_120 is in cm/s/s). */
void fn_1_3C58(void)
{
    lbl_1_bss_10 = 0.016666666666666666 * (0.016666666666666666 * lbl_1_data_120);
}

M749_PTMF lbl_1_data_0 = { 0, -1, fn_1_E44 };
M749_PTMF lbl_1_data_C = { 0, -1, fn_1_EAC };
M749_PTMF lbl_1_data_18 = { 0, -1, fn_1_48C };
M749_PTMF lbl_1_data_24 = { 0, -1, fn_1_7AC };
M749_PTMF lbl_1_data_30 = { 0, -1, fn_1_668 };
M749_PTMF lbl_1_data_3C = { 0, -1, fn_1_7AC };
M749_PTMF lbl_1_data_48 = { 0, -1, fn_1_898 };
M749_PTMF lbl_1_data_54 = { 0, -1, fn_1_490 };
/* Grabs between keeps, by level. */
s32 lbl_1_data_60[4] = { 1, 1, 2, 3 };
M749_PTMF lbl_1_data_70 = { 0, -1, fn_1_490 };
M749_PTMF lbl_1_data_7C = { 0, -1, fn_1_B94 };
M749_PTMF lbl_1_data_88 = { 0, -1, fn_1_A70 };
M749_PTMF lbl_1_data_94 = { 0, -1, fn_1_490 };
M749_PTMF lbl_1_data_A0 = { 0, -1, fn_1_490 };
M749_PTMF lbl_1_data_AC = { 0, -1, fn_1_490 };
M749_PTMF lbl_1_data_B8 = { 0, -1, fn_1_490 };
M749_PTMF lbl_1_data_C4 = { 0, -1, fn_1_48C };
void *lbl_1_data_D0[4] = { NULL, NULL, fn_1_3C4, fn_1_43C };
void *lbl_1_data_E0[4] = { NULL, NULL, fn_1_EF0, fn_1_BC };
void *lbl_1_data_F0[4] = { NULL, NULL, fn_1_F5C, NULL };
void *lbl_1_data_100[4] = { NULL, NULL, fn_1_10BC, fn_1_1128 };
void *lbl_1_data_110[4] = { NULL, NULL, fn_1_1064, NULL };
float lbl_1_data_120 = 980.665f;
M749_PTMF lbl_1_data_124 = { 0, -1, fn_1_2298 };
M749_PTMF lbl_1_data_130 = { 0, -1, fn_1_2444 };
M749_PTMF lbl_1_data_13C = { 0, -1, fn_1_265C };
M749_PTMF lbl_1_data_148 = { 0, -1, fn_1_2298 };
M749_PTMF lbl_1_data_154 = { 0, -1, fn_1_22A4 };
void *lbl_1_data_160[4] = { NULL, NULL, fn_1_3874, fn_1_38EC };
void *lbl_1_data_170[4] = { NULL, NULL, fn_1_2E70, fn_1_2EE0 };
void *lbl_1_data_180[4] = { NULL, NULL, fn_1_2198, fn_1_2250 };
void *lbl_1_data_190[4] = { NULL, NULL, fn_1_13C4, fn_1_1434 };

/* ---- part 2: the factory, the game object, its script and the ranking (3C98-6328) ---- */

/* The factory: loads the sprite animations and the board models, swaps the board for its lit
 * version on event 0 with p1 4, and makes a puff of dust on event 2 with p1 0. */


/* The minigame: a core with a thread that runs its script. */


/* A player's number and score, sorted to rank the players. */


M749_FACTORY *lbl_1_bss_14;
extern M749_ROSTER *lbl_1_bss_24;
s32 lbl_1_bss_2C;
s8 lbl_1_bss_30;

char lbl_1_data_1A0[] = "map";
/* Where the three things start. */
HuVecF lbl_1_data_1A4[3] = { { 0.0f, 0.0f, -490.0f }, { -150.0f, 0.0f, 250.0f }, { 150.0f, 0.0f, 250.0f } };
void *lbl_1_data_1C8[] = { NULL, NULL, fn_1_413C, fn_1_456C, NULL, NULL, fn_1_5044, fn_1_503C, fn_1_4A50 };
void *lbl_1_data_228[] = { NULL, NULL, fn_1_526C, fn_1_5350, fn_1_5418, fn_1_5AEC, NULL, NULL, fn_1_6330, fn_1_6328,
    fn_1_5450, NULL };

static inline ANIMDATA *M749_AnimLoad(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(anim);
    return anim;
}

static inline M749_MODEL *M749_ModelNew(u32 dataNum)
{
    M749_MODEL *model = fn_1_13E2C(sizeof(M749_MODEL));
    if (model) {
        model = fn_1_2188C(model, dataNum);
    }
    return model;
}

static inline void M749_PtrPush(M749_VECTOR *vec, void *ptr)
{
    void *value = ptr;
    fn_1_4C84(vec, (u32 *)vec->data + vec->size, 1, (u32 *)&value);
}

ANIMDATA *fn_1_3C98(u32 dataNum)
{
    return M749_AnimLoad(dataNum);
}

M749_FACTORY *fn_1_3CE4(M749_FACTORY *factory)
{
    lbl_1_bss_14 = factory;
    fn_1_1D62C(&factory->base, 0);
    fn_1_180F8(&factory->recv);
    factory->base.vtbl = lbl_1_data_1C8;
    factory->recv.vtbl = lbl_1_data_1C8 + 4;
    M749_VecInit(&factory->anims);
    M749_VecInit(&factory->models);
    M749_PtrPush(&factory->anims, M749_AnimLoad(0x7F000A));
    M749_PtrPush(&factory->anims, M749_AnimLoad(0x7F000B));
    M749_PtrPush(&factory->anims, M749_AnimLoad(0x7F000C));
    fn_1_18200(&factory->recv, 0);
    fn_1_18200(&factory->recv, 2);
    factory->wait = 3.0f + fn_1_26D08(3.0f);
    factory->time = 0.0f;
    return factory;
}

M749_VECTOR *fn_1_3EFC(M749_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M749_VecData(vec)) {
            M749_VecFree(vec);
        }
        if (del > 0) {
            fn_1_13F2C(vec);
        }
    }
    return vec;
}

M749_VECTOR *fn_1_3F90(M749_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M749_VecData(vec)) {
            M749_VecFree(vec);
        }
        if (del > 0) {
            fn_1_13F2C(vec);
        }
    }
    return vec;
}

M749_VECTOR *fn_1_401C(M749_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M749_VecData(vec)) {
            M749_VecFree(vec);
        }
        if (del > 0) {
            fn_1_13F2C(vec);
        }
    }
    return vec;
}

M749_VECTOR *fn_1_40B0(M749_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M749_VecData(vec)) {
            M749_VecFree(vec);
        }
        if (del > 0) {
            fn_1_13F2C(vec);
        }
    }
    return vec;
}

M749_FACTORY *fn_1_413C(M749_FACTORY *factory, s16 del)
{
    void (*kill)(ANIMDATA *);
    ANIMDATA **it;
    ANIMDATA **end;

    if (factory) {
        factory->base.vtbl = lbl_1_data_1C8;
        factory->recv.vtbl = lbl_1_data_1C8 + 4;
        kill = HuSprAnimKill;
        end = (ANIMDATA **)factory->anims.data + factory->anims.size;
        for (it = (ANIMDATA **)factory->anims.data; it != end; it++) {
            kill(*it);
        }
        fn_1_50A8(&factory->models);
        if (&factory->models && &factory->models && &factory->models && M749_VecData(&factory->models)) {
            M749_VecFree(&factory->models);
        }
        if (&factory->anims && &factory->anims && &factory->anims && M749_VecData(&factory->anims)) {
            M749_VecFree(&factory->anims);
        }
        fn_1_18114(&factory->recv, 0);
        fn_1_1D708(&factory->base, 0);
        if (factory) {
            lbl_1_bss_14 = NULL;
        }
        if (del > 0) {
            fn_1_13F2C(factory);
        }
    }
    return factory;
}

/* Loads the map and sets up the shadow. */
void fn_1_42E4(M749_FACTORY *factory)
{
    M749_MODEL *map;
    M749_MODEL *map2;
    HuVecF target = { 0.0f, 3000.0f, 1.0f };
    HuVecF center = { 0.0f, 0.0f, 0.0f };
    GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
    HuVecF dir;
    HuVecF eye;
    HuVecF up;

    Hu3DBGColorSet(0, 0, 0);
    map = M749_ModelNew(0x7F0000);
    map2 = M749_ModelNew(0x7F0010);
    fn_1_221F0(map, 0);
    fn_1_220CC(map, 1);
    fn_1_22104(map, 1);
    fn_1_228E8(map, lbl_1_data_1A0);
    fn_1_22104(map2, 1);
    fn_1_220CC(map2, 1);
    factory->map2 = map2;
    fn_1_4C84(&factory->models, (u32 *)factory->models.data + factory->models.size, 1, (u32 *)&map);
    fn_1_4C84(&factory->models, (u32 *)factory->models.data + factory->models.size, 1, (u32 *)&map2);
    PSVECSubtract(&center, &target, &dir);
    PSVECNormalize(&dir, &dir);
    Hu3DShadowMultiCreate(45.0f, 100.0f, 10000.0f, 1);
    PSVECScale(&dir, &eye, -1500.0f);
    PSVECAdd(&eye, &center, &eye);
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Hu3DShadowMultiPosSet(&eye, &up, &center, 1);
    Hu3DShadowMultiSizeSet(224, 1);
    Hu3DShadowMultiColSet(0, 0, 64, 1);
    Hu3DShadowMultiTPLvlSet(0.45f, 1);
}

/* Plays the second map model's motion every few seconds, at a random speed. */
void fn_1_456C(M749_FACTORY *factory)
{
    float speed;

    factory->time += 1.0 / 60.0;
    if (factory->time >= factory->wait) {
        fn_1_22C5C(factory->map2, 0.0f);
        speed = 0.2f + fn_1_26D08(0.5f);
        fn_1_22F9C(factory->map2, speed, 1);
        factory->wait = 2.0f * (1.0f / speed) + fn_1_26D08(1.0f);
        factory->time = 0.0f;
    }
}

/* Makes the four players on cells 0, 1, 4 and 9. */
void fn_1_465C(M749_FACTORY *factory)
{
    s32 start[4] = { 0, 1, 4, 9 };
    M749_STAGE *stage = lbl_1_bss_0;
    s32 i;
    void *obj;
    HuVecF pos;

    for (i = 0; i < 4; i++) {
        obj = fn_1_13E2C(0x9C);
        if (obj) {
            pos = ((HuVecF *)stage->cells.data)[start[i]];
            obj = fn_1_CF8C(obj, i, &pos);
        }
    }
}

/* Makes the three things, a model for each cell and its lit version, and three more objects. */
void fn_1_4738(M749_FACTORY *factory)
{
    HuVecF zero;
    HuVecF pos;
    HuVecF place[3] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };
    M749_STAGE *stage;
    M749_MODEL *model;
    void *obj;
    s32 i;

    for (i = 0; i < 3; i++) {
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        obj = fn_1_13E2C(0x98);
        if (obj) {
            obj = fn_1_9708(obj, i, 0x7F0001, &lbl_1_data_1A4[i], &zero);
        }
    }
    stage = lbl_1_bss_0;
    for (i = 0; i < 11; i++) {
        model = M749_ModelNew(0x7F000D);
        pos = ((HuVecF *)stage->cells.data)[i];
        fn_1_21E58(model, &pos);
        fn_1_220CC(model, 2);
        fn_1_228B8(model);
        factory->cells[i] = model;
        model = M749_ModelNew(0x7F000E);
        pos = ((HuVecF *)stage->cells.data)[i];
        fn_1_21E58(model, &pos);
        fn_1_220CC(model, 2);
        fn_1_21D38(model, HU3D_ATTR_DISPOFF);
        fn_1_228B8(model);
        factory->lit[i] = model;
    }
    place[0].x = -600.0f;
    place[0].z = 200.0f;
    place[1].x = -200.0f;
    place[1].z = 800.0f;
    place[2].x = 200.0f;
    place[2].z = 800.0f;
    for (i = 0; i < 3; i++) {
        obj = fn_1_13E2C(0x38);
        if (obj) {
            obj = fn_1_B908(obj, 3, place[i].x, place[i].z, 200.0f);
        }
    }
}

void fn_1_4A48(M749_FACTORY *factory) { }

void fn_1_4A4C(M749_FACTORY *factory) { }

void fn_1_4A50(M749_FACTORY *factory, M749_EVMSG *msg)
{
    switch (msg->ch) {
        case 0:
            fn_1_4AC8(factory, msg);
            break;
        case 2:
            fn_1_4B80(factory, msg);
            break;
    }
}

/* Event 0 with p1 4: lights up every cell. */
void fn_1_4AC8(M749_FACTORY *factory, M749_EVMSG *msg)
{
    s32 i;

    if (msg->p1 == 4) {
        for (i = 0; i < 11; i++) {
            HuVecF scale = { 1.0f, 0.5f, 1.0f };
            fn_1_21D38(factory->cells[i], HU3D_ATTR_DISPOFF);
            fn_1_22004(factory->lit[i], &scale);
            fn_1_21D70(factory->lit[i], HU3D_ATTR_DISPOFF);
        }
    }
}

/* Event 2 with p1 0: a puff of dust at the position in p2. */
void fn_1_4B80(M749_FACTORY *factory, M749_EVMSG *msg)
{
    HuVecF *pos;
    M749_DUST *dust;

    switch (msg->p1) {
        case 0:
            pos = (HuVecF *)msg->p2;
            dust = fn_1_13E2C(sizeof(M749_DUST));
            if (dust) {
                dust = fn_1_1174(dust, *(ANIMDATA **)factory->anims.data, pos);
            }
            break;
    }
}

M749_VECTOR *fn_1_4C00(M749_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M749_VecData(vec)) {
            M749_VecFree(vec);
        }
        if (del > 0) {
            fn_1_13F2C(vec);
        }
    }
    return vec;
}

void fn_1_4C84(M749_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M749_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}

#ifdef __MWERKS__
asm void fn_1_503C(M749_EVRECV *recv, M749_EVMSG *msg)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_4A50
}

asm M749_FACTORY *fn_1_5044(M749_EVRECV *recv, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_413C
}
#else
void fn_1_503C(M749_EVRECV *recv, M749_EVMSG *msg)
{
    fn_1_4A50((M749_FACTORY *)((u8 *)recv - 0x10), msg);
}

M749_FACTORY *fn_1_5044(M749_EVRECV *recv, s16 del)
{
    return fn_1_413C((M749_FACTORY *)((u8 *)recv - 0x10), del);
}
#endif

void *fn_1_504C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_14 = NULL;
        if (del > 0) {
            fn_1_13F2C(obj);
        }
    }
    return obj;
}

/* Deletes the models in a vector<M749_MODEL *> and empties it. */
void fn_1_50A8(M749_VECTOR *vec)
{
    M749_MODEL **it = (M749_MODEL **)vec->data;
    M749_MODEL **end = (M749_MODEL **)vec->data + vec->size;
    M749_MODEL *model;

    while (it != end) {
        model = *it++;
        if (model) {
            if (model) {
                fn_1_21CF0(model, -1);
            }
            fn_1_13F2C(model);
        }
    }
    vec->size = 0;
}

M749_GAME *fn_1_5144(M749_GAME *game)
{
    M749_WORLD *world;
    M749_TIMER *timer;

    fn_1_206A8(&game->core);
    fn_1_28224(&game->thread, 0x10000);
    game->core.vtbl = lbl_1_data_228;
    game->thread.vtbl = lbl_1_data_228 + 6;
    world = fn_1_13E2C(sizeof(M749_WORLD));
    if (world) {
        fn_1_179CC(&world->events);
        fn_1_1D774(&world->man);
        fn_1_3CE4(&world->factory);
    }
    game->world = world;
    timer = fn_1_13E2C(sizeof(M749_TIMER));
    if (timer) {
        timer = fn_1_288CC(timer, 0);
    }
    game->timer = timer;
    game->noResult = _CheckFlag(0x30002);
    fn_1_26C2C(OSGetTick());
    fn_1_FE90(1, 0x30, 0x50, 1.2f);
    fn_1_FE60(0x68, 0x7F, 3000.0f, 1.0f);
    return game;
}

M749_GAME *fn_1_526C(M749_GAME *game, s16 del)
{
    M749_WORLD *world;

    if (game) {
        game->core.vtbl = lbl_1_data_228;
        game->thread.vtbl = lbl_1_data_228 + 6;
        if (&game->timer) {
            fn_1_28964(game->timer, 1);
        }
        if (&game->world) {
            world = game->world;
            if (world) {
                fn_1_413C(&world->factory, -1);
                fn_1_1D884(&world->man, -1);
                fn_1_17AA0(&world->events, -1);
                fn_1_13F2C(world);
            }
        }
        fn_1_282A0(&game->thread, 0);
        fn_1_2072C(&game->core, 0);
        if (del > 0) {
            fn_1_13F2C(game);
        }
    }
    return game;
}

/* Builds the objects. */
void fn_1_5350(M749_GAME *game)
{
    M749_FACTORY *factory = lbl_1_bss_14;
    void *obj;

    obj = fn_1_13E2C(0xD0);
    if (obj) {
        obj = fn_1_8B40(obj);
    }
    obj = fn_1_13E2C(0xA0);
    if (obj) {
        obj = fn_1_6838(obj);
    }
    fn_1_42E4(factory);
    fn_1_4738(factory);
    fn_1_465C(factory);
    fn_1_4A48(factory);
    fn_1_4A4C(factory);
    obj = fn_1_13E2C(0x40);
    if (obj) {
        obj = fn_1_F36C(obj);
    }
}

void fn_1_5418(M749_GAME *game)
{
    fn_1_2834C(&game->thread, 0);
    fn_1_17BA4();
    fn_1_1DD38();
}

/* The script: event 0 with p1 0..5 marks each stage of the game. */
void fn_1_5450(M749_GAME *game)
{
    s32 stream;
    s32 i;
    M749_ROSTER *roster;
    M749_STAGE *stage;
    u8 won;

    fn_1_20FC4();
    fn_1_18518(0, 0, 0.0f);
    for (i = 0; i < fn_1_5BDC(3.0); i++) {
        fn_1_283D0(&game->thread, 0);
    }
    stream = HuAudBGMPlay(0x3B);
    fn_1_20C28();
    fn_1_18518(0, 1, 0.0f);
    while (!fn_1_20CE8()) {
        fn_1_283D0(&game->thread, 0);
    }
    fn_1_18518(0, 2, 0.0f);
    fn_1_289B8(game->timer, fn_1_5BF0(30), 0, 0);
    fn_1_28B60(game->timer, 1);
    roster = lbl_1_bss_24;
    fn_1_F790(roster);
    while (!fn_1_57A8(game)) {
        fn_1_283D0(&game->thread, 0);
    }
    HuAudSStreamFadeOut(stream, 1000);
    fn_1_28C14(game->timer);
    fn_1_18518(0, 3, 0.0f);
    fn_1_20C88();
    for (i = 0; i < fn_1_5BF0(2); i++) {
        fn_1_283D0(&game->thread, 0);
    }
    while (!fn_1_5AF0(game)) {
        fn_1_283D0(&game->thread, 0);
    }
    fn_1_57FC(game);
    fn_1_5A38(game);
    if (!game->noResult) {
        fn_1_21044(game ? &game->thread : NULL);
        fn_1_18518(0, 4, 0.0f);
        fn_1_210A4(game ? &game->thread : NULL);
        roster = lbl_1_bss_24;
        stage = lbl_1_bss_0;
        won = TRUE;
        if (stage->winnerNum == 4) {
            won = fn_1_F8F4(roster, 0) > 0 ? TRUE : FALSE;
        }
        HuAudJinglePlay(won == TRUE ? 0x68 : 0x69);
        fn_1_18518(0, 5, 0.0f);
        for (i = 0; i < fn_1_5BDC(3.5); i++) {
            fn_1_283D0(&game->thread, 0);
        }
    }
    fn_1_2101C();
    while (TRUE) {
        fn_1_283D0(&game->thread, -1);
    }
}

/* TRUE once the timer has run out. */
u8 fn_1_57A8(M749_GAME *game)
{
    M749_TIMER *timer = game->timer;

    if (fn_1_28CAC(timer)) {
        return TRUE;
    }
    return FALSE;
}

/* Marks the players with the best score and sets everyone's rank. */
void fn_1_57FC(M749_GAME *game)
{
    s32 best = 0;
    M749_ROSTER *roster = lbl_1_bss_24;
    M749_STAGE *stage = lbl_1_bss_0;
    M749_RANK rank[4];
    M749_RANK end;
    s32 score;
    s32 i;
    s32 place;

    for (i = 0; i < 4; i++) {
        score = fn_1_F8F4(roster, i);
        if (score >= best) {
            best = score;
        }
    }
    for (i = 0; i < 4; i++) {
        score = fn_1_F8F4(roster, i);
        if (best == score) {
            fn_1_6B58(stage, i);
        }
    }
    for (i = 0; i < 4; i++) {
        rank[i].no = i;
        rank[i].score = fn_1_F8F4(roster, i);
    }
    fn_1_5BF8(rank, &rank[4], fn_1_5A18);
    if (rank[0].score <= 0.0f) {
        for (i = 0; i < 4; i++) {
            if (!_CheckFlag(0x10010)) {
                GwPlayer[i].unk32 = 3;
            }
        }
    }
    else {
        place = 0;
        for (i = 0; i < 4; i++) {
            if (i > 0 && rank[i].score < rank[i - 1].score) {
                place++;
            }
            if (!_CheckFlag(0x10010)) {
                GwPlayer[rank[i].no].unk32 = place;
            }
        }
    }
}

/* Sorts the ranks by score, highest first. */
BOOL fn_1_5A18(M749_RANK *a, M749_RANK *b)
{
    return a->score > b->score;
}

/* Stores each player's score in its game work slot (written as a word at 0x34). */
void fn_1_5A38(M749_GAME *game)
{
    M749_ROSTER *roster;
    M749_STAGE *stage;
    M749_GPLAYER *gp;
    s32 score;
    s32 i;

    if (game->noResult) {
        roster = lbl_1_bss_24;
        stage = lbl_1_bss_0;
        for (i = 0; i < 4; i++) {
            gp = stage->players[i];
            score = fn_1_F8F4(roster, i);
            *(s32 *)&GwPlayer[gp->playerNo].capsuleUseNum = score;
        }
    }
}

void fn_1_5AEC(M749_GAME *game) { }

BOOL fn_1_5AF0(M749_GAME *game)
{
    return TRUE;
}

M749_TIMER **fn_1_5AF8(M749_TIMER **owner, s16 del)
{
    if (owner) {
        fn_1_28964(*owner, 1);
        if (del > 0) {
            fn_1_13F2C(owner);
        }
    }
    return owner;
}

M749_WORLD **fn_1_5B50(M749_WORLD **owner, s16 del)
{
    M749_WORLD *world;

    if (owner) {
        world = *owner;
        if (world) {
            fn_1_413C(&world->factory, -1);
            fn_1_1D884(&world->man, -1);
            fn_1_17AA0(&world->events, -1);
            fn_1_13F2C(world);
        }
        if (del > 0) {
            fn_1_13F2C(owner);
        }
    }
    return owner;
}

double fn_1_5BDC(double sec)
{
    return 60.0 * sec;
}

s32 fn_1_5BF0(s32 sec)
{
    return sec * 60;
}

#define M749_RANKSWAP(a, b)        \
    do {                           \
        M749_RANK t_ = *(a);       \
        *(a) = *(b);               \
        *(b) = t_;                 \
    } while (0)

/* std::sort: quicksort with a jittered median of three, selection sort below 21. */
void fn_1_5BF8(M749_RANK *first, M749_RANK *last, M749_RANKLESS less)
{
    M749_RANK *a;
    M749_RANK *b;
    M749_RANK *pivot;
    M749_RANK *i;
    M749_RANK *j;
    s32 n;

    while (TRUE) {
        n = last - first;
        if (n <= 1) {
            return;
        }
        if (n <= 20) {
            fn_1_6218(first, last, less);
            return;
        }
        if (!lbl_1_bss_30) {
            lbl_1_bss_2C = -4;
            lbl_1_bss_30 = 1;
        }
        a = first + (n / 4 + lbl_1_bss_2C % 5);
        if (++lbl_1_bss_2C >= 5) {
            lbl_1_bss_2C = -4;
        }
        b = first + ((n * 3) / 4 + lbl_1_bss_2C % 5);
        if (++lbl_1_bss_2C >= 5) {
            lbl_1_bss_2C = -4;
        }
        pivot = last - 1;
        fn_1_6078(a, b, pivot, less);
        i = first;
        j = pivot;
        while (less(i, pivot)) {
            i++;
        }
        while (--j != i && !less(j, pivot)) { }
        if (i < j) {
            M749_RANKSWAP(i, j);
            i++;
            while (TRUE) {
                while (less(i, pivot)) {
                    i++;
                }
                do {
                    j--;
                } while (!less(j, pivot));
                if (i >= j) {
                    break;
                }
                M749_RANKSWAP(i, j);
                i++;
            }
        }
        if (i == first) {
            M749_RANKSWAP(i, pivot);
            i++;
            j = last;
            if (!less(first, --j)) {
                while (i != last && !less(first, i)) {
                    i++;
                }
                if (i < j) {
                    M749_RANKSWAP(i, j);
                }
            }
            if (i < j) {
                while (TRUE) {
                    while (!less(first, i)) {
                        i++;
                    }
                    do {
                        j--;
                    } while (less(first, j));
                    if (i >= j) {
                        break;
                    }
                    M749_RANKSWAP(i, j);
                    i++;
                }
            }
            first = i;
            continue;
        }
        if (i - first < last - i) {
            fn_1_5BF8(first, i, less);
            first = i;
        }
        else {
            fn_1_5BF8(i, last, less);
            last = i;
        }
    }
}

void fn_1_6078(M749_RANK *a, M749_RANK *b, M749_RANK *c, M749_RANKLESS less)
{
    BOOL ca = !less(c, a);
    BOOL bc = !less(b, c);

    if (ca && bc) {
        return;
    }
    if (!ca && !bc) {
        M749_RANKSWAP(a, b);
        return;
    }
    if (less(b, a)) {
        M749_RANKSWAP(a, b);
    }
    if (ca) {
        M749_RANKSWAP(b, c);
    }
    else {
        M749_RANKSWAP(a, c);
    }
}

void fn_1_6218(M749_RANK *first, M749_RANK *last, M749_RANKLESS less)
{
    M749_RANK *it;
    M749_RANK *min;

    if (first == last) {
        return;
    }
    for (; first < last - 1; first++) {
        it = first;
        min = it;
        if (it != last) {
            for (it++; it != last; it++) {
                if (less(it, min)) {
                    min = it;
                }
            }
        }
        if (min != first) {
            M749_RANKSWAP(min, first);
        }
    }
}

s32 lbl_1_bss_18;
s32 lbl_1_bss_1C;
s32 lbl_1_bss_20;

void fn_1_62F4(void)
{
    lbl_1_bss_18 = 120;
    lbl_1_bss_1C = 210;
    lbl_1_bss_20 = 210;
}

#ifdef __MWERKS__
asm void fn_1_6328(M749_THREAD *thread)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_5450
}

asm M749_GAME *fn_1_6330(M749_THREAD *thread, s16 del)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_526C
}
#else
void fn_1_6328(M749_THREAD *thread)
{
    fn_1_5450((M749_GAME *)((u8 *)thread - 0x30));
}

M749_GAME *fn_1_6330(M749_THREAD *thread, s16 del)
{
    return fn_1_526C((M749_GAME *)((u8 *)thread - 0x30), del);
}
#endif

/* ---- part 3: the board (6338-8B40) ---- */

/* A segment of the fence around the board. */

/* Draws the fence as lines (event id 1; made by nothing in this minigame). */

/* The board (event id 7): its eleven cells and the fence, who is on which cell, the players
 * who won and a shuffled order of players. */

M749_STAGE *lbl_1_bss_0;


/* The fence: ten segments around the eleven cells. */
M749_LINE lbl_1_data_258[10] = {
    { { 0.0f, 0.0f, -660.0f }, { 200.0f, 0.0f, -230.0f } },
    { { 200.0f, 0.0f, -230.0f }, { 680.0f, 0.0f, -160.0f } },
    { { 680.0f, 0.0f, -160.0f }, { 330.0f, 0.0f, 150.0f } },
    { { 330.0f, 0.0f, 150.0f }, { 410.0f, 0.0f, 620.0f } },
    { { 410.0f, 0.0f, 620.0f }, { 0.0f, 0.0f, 419.99997f } },
    { { 0.0f, 0.0f, 419.99997f }, { -410.0f, 0.0f, 620.0f } },
    { { -410.0f, 0.0f, 620.0f }, { -330.0f, 0.0f, 150.0f } },
    { { -330.0f, 0.0f, 150.0f }, { -680.0f, 0.0f, -160.0f } },
    { { -680.0f, 0.0f, -160.0f }, { -200.0f, 0.0f, -230.0f } },
    { { -200.0f, 0.0f, -230.0f }, { 0.0f, 0.0f, -660.0f } },
};
void *lbl_1_data_348[] = { NULL, NULL, fn_1_6A8C, fn_1_6B54 };
void *lbl_1_data_358[] = { NULL, NULL, fn_1_64E8, fn_1_65B0, NULL, NULL, fn_1_8A58, fn_1_8A50, fn_1_65B4 };
void *lbl_1_data_37C[] = { NULL, NULL, fn_1_7B84, NULL, NULL, NULL, fn_1_8A48, NULL };

#define M749_CELL(stage, i) (((HuVecF *)(stage)->cells.data)[i])
#define M749_STAGELINE(stage, i) (((M749_LINE *)(stage)->lines.data)[i])

M749_FENCE *fn_1_6338(M749_FENCE *fence)
{
    s32 i;

    fn_1_1D62C(&fence->base, 1);
    fn_1_1FBC0(&fence->hook);
    fence->base.vtbl = lbl_1_data_37C;
    fence->hook.vtbl = lbl_1_data_37C + 4;
    fence->base.vtbl = lbl_1_data_358;
    fence->hook.vtbl = lbl_1_data_358 + 4;
    M749_VecInit(&fence->lines);
    fn_1_220CC(&fence->hook.model, 2);
    for (i = 0; i < 10; i++) {
        fn_1_7C60(&fence->lines, (M749_LINE *)fence->lines.data + fence->lines.size, 1, &lbl_1_data_258[i]);
    }
    return fence;
}

M749_VECTOR *fn_1_6430(M749_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_8878(vec, 0);
        }
        if (del > 0) {
            fn_1_13F2C(vec);
        }
    }
    return vec;
}

M749_VECTOR *fn_1_6490(M749_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_8878(vec, 0);
        if (del > 0) {
            fn_1_13F2C(vec);
        }
    }
    return vec;
}

M749_FENCE *fn_1_64E8(M749_FENCE *fence, s16 del)
{
    if (fence) {
        fence->base.vtbl = lbl_1_data_358;
        fence->hook.vtbl = lbl_1_data_358 + 4;
        if (&fence->lines && &fence->lines) {
            fn_1_8878(&fence->lines, 0);
        }
        if (fence) {
            fence->base.vtbl = lbl_1_data_37C;
            fence->hook.vtbl = lbl_1_data_37C + 4;
            fn_1_1FC14(&fence->hook, 0);
            fn_1_1D708(&fence->base, 0);
        }
        if (del > 0) {
            fn_1_13F2C(fence);
        }
    }
    return fence;
}

void fn_1_65B0(M749_FENCE *fence) { }

/* Draws the fence's segments as red lines. */
void fn_1_65B4(M749_FENCE *fence, Mtx mtx)
{
    GXColor color = { 0xFF, 0x00, 0x00, 0x00 };
    M749_LINE line;
    s32 num;
    s32 i;

    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    num = fence->lines.size;
    for (i = 0; i < num; i++) {
        line = ((M749_LINE *)fence->lines.data)[i];
        GXBegin(GX_LINES, GX_VTXFMT0, 2);
        GXPosition3f32(line.a.x, line.a.y, line.a.z);
        GXPosition3f32(line.b.x, line.b.y, line.b.z);
    }
}

M749_STAGE *fn_1_6838(M749_STAGE *stage)
{
    HuVecF cells[11] = {
        { 0.0f, 0.0f, -280.0f },
        { -360.0f, 0.0f, -50.0f },
        { -130.0f, 0.0f, -90.0f },
        { 130.0f, 0.0f, -90.0f },
        { 360.0f, 0.0f, -50.0f },
        { -220.0f, 0.0f, 150.0f },
        { 0.0f, 0.0f, 100.0f },
        { 220.0f, 0.0f, 150.0f },
        { -250.0f, 0.0f, 400.0f },
        { 0.0f, 0.0f, 360.0f },
        { 250.0f, 0.0f, 400.0f },
    };
    s32 i;

    fn_1_1D62C(&stage->base, 7);
    lbl_1_bss_0 = &stage->winners ? stage : NULL;
    stage->base.vtbl = lbl_1_data_348;
    M749_VecInit(&stage->cells);
    M749_VecInit(&stage->lines);
    for (i = 0; i < 11; i++) {
        fn_1_82C8(&stage->cells, (HuVecF *)stage->cells.data + stage->cells.size, 1, &cells[i]);
    }
    for (i = 0; i < 10; i++) {
        fn_1_7C60(&stage->lines, (M749_LINE *)stage->lines.data + stage->lines.size, 1, &lbl_1_data_258[i]);
    }
    for (i = 0; i < 3; i++) {
        stage->targets[i] = -1;
    }
    fn_1_6C64(stage);
    stage->winnerNum = 0;
    return stage;
}

M749_VECTOR *fn_1_69D4(M749_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_8904(vec, 0);
        }
        if (del > 0) {
            fn_1_13F2C(vec);
        }
    }
    return vec;
}

M749_VECTOR *fn_1_6A34(M749_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_8904(vec, 0);
        if (del > 0) {
            fn_1_13F2C(vec);
        }
    }
    return vec;
}

M749_STAGE *fn_1_6A8C(M749_STAGE *stage, s16 del)
{
    if (stage) {
        stage->base.vtbl = lbl_1_data_348;
        if (&stage->lines && &stage->lines) {
            fn_1_8878(&stage->lines, 0);
        }
        if (&stage->cells && &stage->cells) {
            fn_1_8904(&stage->cells, 0);
        }
        if (&stage->winners) {
            lbl_1_bss_0 = NULL;
        }
        fn_1_1D708(&stage->base, 0);
        if (del > 0) {
            fn_1_13F2C(stage);
        }
    }
    return stage;
}

void fn_1_6B54(M749_STAGE *stage) { }

/* Adds a player to the winners. */
void fn_1_6B58(M749_STAGE *stage, s32 no)
{
    stage->winners[stage->winnerNum] = no;
    stage->winnerNum++;
}

u8 fn_1_6B78(M749_STAGE *stage, s32 no)
{
    s32 i;

    for (i = 0; i < stage->winnerNum; i++) {
        if (stage->winners[i] == no) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_6BC4(M749_STAGE *stage, s32 no)
{
    stage->order[stage->orderNum] = no;
    stage->orderNum++;
}

/* A player picked from the order list by the random seed, or -1 if it is empty. */
s32 fn_1_6BE4(M749_STAGE *stage)
{
    s32 i;

    if (stage->orderNum == 0) {
        return -1;
    }
    i = M749_ABS(stage->orderSeed % stage->orderNum);
    return stage->order[i];
}

void fn_1_6C64(M749_STAGE *stage)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        stage->order[i] = -1;
        stage->orderNum = 0;
    }
    stage->orderSeed = fn_1_26C5C();
}

void fn_1_6CC8(M749_STAGE *stage, s32 no, M749_THING *thing)
{
    stage->things[no] = thing;
}

/* The cell at the position (11 if none). */
s32 fn_1_6CD8(M749_STAGE *stage, HuVecF *pos)
{
    HuVecF cell;
    s32 i;

    for (i = 0; i < 11; i++) {
        cell = M749_CELL(stage, i);
        if (cell.x == pos->x && cell.z == pos->z) {
            break;
        }
    }
    return i;
}

/* TRUE if another player who is busy stands on the cell. */
u8 fn_1_6D5C(M749_STAGE *stage, s32 no, s32 cell)
{
    M749_GPLAYER *gp;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (i != no) {
            gp = stage->players[i];
            if (gp->act != 0 && cell == gp->cell) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

/* TRUE if another player stands on the cell. */
u8 fn_1_6DD4(M749_STAGE *stage, s32 no, s32 cell)
{
    M749_GPLAYER *gp;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (i != no) {
            gp = stage->players[i];
            if (cell == gp->cell) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

/* Where a player stands on its cell: players sharing a cell stand side by side. */
HuVecF fn_1_6E38(M749_STAGE *stage, s32 no, HuVecF *pos)
{
    s32 num = 0;
    s32 cell = stage->players[no]->cell;
    HuVecF out = *pos;
    s32 list[4];
    float start;
    s32 i;

    out.z = 1.0f;
    for (i = 0; i < 4; i++) {
        if (cell == stage->players[i]->cell) {
            list[num] = i;
            num++;
        }
    }
    start = 0.5f * -(32.0f * (num - 1));
    for (i = 0; i < num; i++) {
        if (no == list[i]) {
            out.x = out.x + (start + 32.0f * i);
            out.z = 1.1f + 0.3f * i;
        }
    }
    return out;
}

/* The first cell within 1000 of the position. */
HuVecF fn_1_700C(M749_STAGE *stage, HuVecF *pos)
{
    HuVecF from = *pos;
    float best = 1000.0f;
    s32 none = -1;
    s32 found = -1;
    HuVecF cell;
    HuVecF dir;
    float dist;
    s32 i;
    s32 j;

    for (i = 0; i < 11; i++) {
        cell = M749_CELL(stage, i);
        for (j = 0; j < 4; j++) {
            if (i == stage->players[j]->cell) {
                break;
            }
        }
        PSVECSubtract(pos, &cell, &dir);
        dist = PSVECMag(&dir);
        if (!(dist > best)) {
            best = dist;
            found = i;
            break;
        }
    }
    return M749_CELL(stage, found);
}

/* The nearest cell to the position, or with a direction the nearest other cell that way
 * (the cells at the board's edges only lead inwards). */
HuVecF fn_1_7168(M749_STAGE *stage, HuVecF *pos, HuVecF *dir, u8 useDir)
{
    HuVecF out = *pos;
    float best = 1000.0f;
    s32 found = -1;
    HuVecF from = *pos;
    HuVecF cell;
    HuVecF diff;
    HuVecF *at;
    float dist;
    s32 cur;
    s32 i;

    from.y = 0.0f;
    if (useDir == TRUE) {
        PSVECAdd(&from, dir, &from);
    }
    cur = -1;
    for (i = 0; i < 11; i++) {
        cell = M749_CELL(stage, i);
        if (pos->x == cell.x && pos->z == cell.z) {
            cur = i;
            break;
        }
    }
    for (i = 0; i < 11; i++) {
        cell = M749_CELL(stage, i);
        if (useDir == TRUE) {
            if (cell.x == pos->x && cell.z == pos->z) {
                continue;
            }
            if (cur == 0 && dir->z < 0.0f) {
                continue;
            }
            if (cur == 1 && dir->x < 0.0f) {
                continue;
            }
            if (cur == 4 && dir->x > 0.0f) {
                continue;
            }
            if (cur == 8 && (dir->x < 0.0f || dir->z > 0.0f)) {
                continue;
            }
            if (cur == 10 && (dir->x > 0.0f || dir->z > 0.0f)) {
                continue;
            }
        }
        PSVECSubtract(&from, &cell, &diff);
        dist = PSVECMag(&diff);
        if (!(dist > best)) {
            best = dist;
            found = i;
        }
    }
    if (found != -1) {
        at = &M749_CELL(stage, found);
        out.x = at->x;
        out.y = at->y;
        out.z = at->z;
        out.y = pos->y;
    }
    return out;
}

/* Knocks down every player within 90 of the position. */
void fn_1_746C(M749_STAGE *stage, HuVecF *pos)
{
    M749_GPLAYER *gp;
    HuVecF at;
    HuVecF diff;
    float dist;
    s32 i;

    for (i = 0; i < 4; i++) {
        gp = stage->players[i];
        {
            HuVecF p = gp->pos;
            at = p;
        }
        at.y += fn_1_2669C(&gp->player) - 20.0f;
        PSVECSubtract(pos, &at, &diff);
        if (0.0f != diff.x || 0.0f != diff.z) {
            dist = PSVECMag(&diff);
            if (!(dist >= 90.00001f)) {
                fn_1_DC58(gp);
            }
        }
    }
}

/* Pushes the position out of every cell it is within 80 of; TRUE if it moved. */
u8 fn_1_75B8(M749_STAGE *stage, HuVecF *pos)
{
    u8 moved = FALSE;
    HuVecF cell;
    HuVecF diff;
    HuVecF push;
    float dist;
    s32 i;

    for (i = 0; i < 11; i++) {
        cell = M749_CELL(stage, i);
        PSVECSubtract(pos, &cell, &diff);
        if (0.0f != diff.x || 0.0f != diff.z) {
            dist = PSVECMag(&diff);
            if (!(dist >= 80.0f)) {
                PSVECScale(&diff, &diff, (80.0f - dist) / dist);
                PSVECScale(&diff, &push, 1.0f);
                PSVECAdd(&push, pos, pos);
                moved = TRUE;
            }
        }
    }
    return moved;
}

/* Pushes the three things apart when closer than 100; TRUE if any moved. */
u8 fn_1_7708(M749_STAGE *stage, s32 no)
{
    u8 moved = FALSE;
    HuVecF a;
    HuVecF b;
    HuVecF diff;
    HuVecF pushA;
    HuVecF pushB;
    float dist;
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        {
            HuVecF p = stage->things[i]->pos;
            a = p;
        }
        for (j = 0; j < 3; j++) {
            if (i == j) {
                continue;
            }
            {
                HuVecF p = stage->things[j]->pos;
                b = p;
            }
            PSVECSubtract(&a, &b, &diff);
            if (0.0f != diff.x || 0.0f != diff.z) {
                dist = PSVECMag(&diff);
                if (!(dist >= 100.0f)) {
                    PSVECScale(&diff, &diff, (100.0f - dist) / dist);
                    PSVECScale(&diff, &pushA, 0.5f);
                    PSVECScale(&diff, &pushB, -0.5f);
                    PSVECAdd(&pushA, &a, &a);
                    stage->things[i]->pos.x = a.x;
                    stage->things[i]->pos.y = a.y;
                    stage->things[i]->pos.z = a.z;
                    PSVECAdd(&pushB, &b, &b);
                    stage->things[j]->pos.x = b.x;
                    stage->things[j]->pos.y = b.y;
                    stage->things[j]->pos.z = b.z;
                    moved = TRUE;
                }
            }
        }
    }
    return moved;
}

/* Keeps the position at least 20 from each segment of the fence; TRUE if it moved. */
u8 fn_1_7934(M749_STAGE *stage, HuVecF *pos)
{
    u8 moved = FALSE;
    HuVecF p;
    HuVecF a;
    HuVecF b;
    HuVecF ab;
    HuVecF n;
    HuVecF ap;
    HuVecF proj;
    HuVecF off;
    HuVecF out;
    float len2;
    float t;
    float dist;
    s32 i;

    for (i = 0; i < 10; i++) {
        p = *pos;
        a = M749_STAGELINE(stage, i).a;
        b = M749_STAGELINE(stage, i).b;
        PSVECSubtract(&b, &a, &ab);
        PSVECNormalize(&ab, &n);
        PSVECScale(&n, &n, 20.0f);
        PSVECAdd(&b, &n, &b);
        PSVECScale(&n, &n, -1.0f);
        PSVECAdd(&a, &n, &a);
        PSVECSubtract(&p, &a, &ap);
        len2 = PSVECDotProduct(&ab, &ab);
        t = PSVECDotProduct(&ab, &ap) / len2;
        if (t < 0.0 || t > 1.0) {
            continue;
        }
        PSVECScale(&ab, &proj, t);
        PSVECSubtract(&proj, &ap, &off);
        dist = PSVECMag(&off);
        if (dist > 20.0f) {
            continue;
        }
        PSVECScale(&off, &off, (dist - 20.0f) / dist);
        PSVECScale(&off, &out, 1.0f);
        PSVECAdd(&out, &p, &out);
        pos->x = out.x;
        pos->y = out.y;
        pos->z = out.z;
        moved = TRUE;
    }
    return moved;
}

M749_FENCE *fn_1_7B84(M749_FENCE *fence, s16 del)
{
    if (fence) {
        fence->base.vtbl = lbl_1_data_37C;
        fence->hook.vtbl = lbl_1_data_37C + 4;
        fn_1_1FC14(&fence->hook, 0);
        fn_1_1D708(&fence->base, 0);
        if (del > 0) {
            fn_1_13F2C(fence);
        }
    }
    return fence;
}

void *fn_1_7C04(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_0 = NULL;
        if (del > 0) {
            fn_1_13F2C(obj);
        }
    }
    return obj;
}

/* vector<T>::insert(pos, num, value) for a T that is copied with placement new: grows into
   a new vector that is swapped in, and the old one is cleared and freed. */
#define M749_OBJ_INSERT(T, vec, pos, num, value, maxNum, clear)                \
    {                                                                          \
        T *end;                                                                \
        T *dst;                                                                \
        T *src;                                                                \
        T *v;                                                                  \
        u32 after;                                                             \
        if (num == 0) {                                                        \
            return;                                                            \
        }                                                                      \
        if (num > maxNum || vec->size > maxNum - num) {                        \
            fprintf(M749_STDERR, "vector::insert length error\n");             \
            fn_800F6464();                                                     \
        }                                                                      \
        if (vec->size + num <= vec->cap) {                                     \
            end = (T *)vec->data + vec->size;                                  \
            after = end - pos;                                                 \
            v = value;                                                         \
            if (num > after) {                                                 \
                dst = end;                                                     \
                for (; num > after; num--) {                                   \
                    M749_PLACE(T, dst, value);                                 \
                    dst++;                                                     \
                    vec->size++;                                               \
                }                                                              \
                for (src = pos; src < end; src++) {                            \
                    M749_PLACE(T, dst, src);                                   \
                    dst++;                                                     \
                    vec->size++;                                               \
                }                                                              \
            }                                                                  \
            else {                                                             \
                dst = end;                                                     \
                for (src = end - num; src < end; src++) {                      \
                    M749_PLACE(T, dst, src);                                   \
                    dst++;                                                     \
                    vec->size++;                                               \
                }                                                              \
                if (end - (after - num) <= v && v < end) {                     \
                    v += num;                                                  \
                }                                                              \
                dst = end;                                                     \
                src = pos + (after - num);                                     \
                while (src > pos) {                                            \
                    *--dst = *--src;                                           \
                }                                                              \
            }                                                                  \
            for (dst = pos; num != 0; num--) {                                 \
                *dst++ = *v;                                                   \
            }                                                                  \
        }                                                                      \
        else {                                                                 \
            M749_VECTOR tmp;                                                   \
            u32 newCap;                                                        \
            u32 need = vec->size + num;                                        \
            T *out;                                                            \
            newCap = vec->cap ? vec->cap : 1;                                  \
            while (need > newCap) {                                            \
                if (newCap < maxNum / 2) {                                     \
                    newCap *= 2;                                               \
                }                                                              \
                else {                                                         \
                    newCap = maxNum;                                           \
                }                                                              \
            }                                                                  \
            tmp.data = fn_1_13E2C(newCap * sizeof(T));                         \
            if (tmp.data == NULL) {                                            \
                fprintf(M749_STDERR, "Memory allocation failure");             \
                fn_800F6464();                                                 \
            }                                                                  \
            tmp.cap = newCap;                                                  \
            tmp.size = 0;                                                      \
            out = tmp.data;                                                    \
            end = (T *)vec->data + vec->size;                                  \
            for (src = vec->data; src < pos; src++) {                          \
                M749_PLACE(T, out, src);                                       \
                out++;                                                         \
                tmp.size++;                                                    \
            }                                                                  \
            for (; num != 0; num--) {                                          \
                M749_PLACE(T, out, value);                                     \
                out++;                                                         \
                tmp.size++;                                                    \
            }                                                                  \
            for (src = pos; src < end; src++) {                                \
                M749_PLACE(T, out, src);                                       \
                out++;                                                         \
                tmp.size++;                                                    \
            }                                                                  \
            if (&tmp != vec) {                                                 \
                M749_VECTOR old = *vec;                                        \
                *vec = tmp;                                                    \
                tmp = old;                                                     \
            }                                                                  \
            clear(&tmp);                                                       \
            if (tmp.data) {                                                    \
                fn_1_13F2C(tmp.data);                                          \
            }                                                                  \
        }                                                                      \
    }

/* Placement new of a copy (skipped for a null address). */
#define M749_PLACE(T, dst, src)  \
    {                            \
        T *p_ = (dst);           \
        if (p_) {                \
            *p_ = *(src);        \
        }                        \
    }

void fn_1_7C60(M749_VECTOR *vec, M749_LINE *pos, u32 num, M749_LINE *value)
{
    M749_OBJ_INSERT(M749_LINE, vec, pos, num, value, 0x0AAAAAAA, fn_1_8990);
}

void fn_1_82C8(M749_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    u32 n = num;

    M749_OBJ_INSERT(HuVecF, vec, pos, n, value, 0x15555555, fn_1_89EC);
}

M749_VECTOR *fn_1_8878(M749_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_8990(vec);
        if (M749_VecData(vec)) {
            M749_VecFree(vec);
        }
        if (del > 0) {
            fn_1_13F2C(vec);
        }
    }
    return vec;
}

void *fn_1_8904(M749_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_89EC(vec);
        if (M749_VecData(vec)) {
            M749_VecFree(vec);
        }
        if (del > 0) {
            fn_1_13F2C(vec);
        }
    }
    return vec;
}

/* clear() of a vector<M749_LINE>: the elements need no destructor. */
void fn_1_8990(M749_VECTOR *vec)
{
    M749_LINE *first = vec->data;
    M749_LINE *it = first + vec->size;

    while (it > first) {
        it--;
    }
    vec->size = 0;
}

/* clear() of a vector<HuVecF>. */
void fn_1_89EC(M749_VECTOR *vec)
{
    HuVecF *first = vec->data;
    HuVecF *it = first + vec->size;

    while (it > first) {
        it--;
    }
    vec->size = 0;
}

#ifdef __MWERKS__
asm M749_FENCE *fn_1_8A48(M749_HOOKOBJ *hook, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_7B84
}

asm void fn_1_8A50(M749_HOOKOBJ *hook, Mtx mtx)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_65B4
}

asm M749_FENCE *fn_1_8A58(M749_HOOKOBJ *hook, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_64E8
}
#else
M749_FENCE *fn_1_8A48(M749_HOOKOBJ *hook, s16 del)
{
    return fn_1_7B84((M749_FENCE *)((u8 *)hook - 0x10), del);
}

void fn_1_8A50(M749_HOOKOBJ *hook, Mtx mtx)
{
    fn_1_65B4((M749_FENCE *)((u8 *)hook - 0x10), mtx);
}

M749_FENCE *fn_1_8A58(M749_HOOKOBJ *hook, s16 del)
{
    return fn_1_64E8((M749_FENCE *)((u8 *)hook - 0x10), del);
}
#endif

void ObjectSetup(void)
{
    M749_GAME *game = fn_1_13E2C(sizeof(M749_GAME));

    if (game) {
        game = fn_1_5144(game);
    }
    fn_1_20834(&game->core, 1, 0x2000);
}

s32 lbl_1_bss_38;
s32 lbl_1_bss_3C;
s32 lbl_1_bss_40;

void fn_1_8AC0(void)
{
    lbl_1_bss_38 = fn_1_5BF0(2);
    lbl_1_bss_3C = fn_1_5BDC(3.5);
    lbl_1_bss_40 = fn_1_5BDC(3.5);
}

/* ---- part 4: the camera, the three chasers and the school of fish (8B40-CE4C) ---- */

/* A stage camera that remembers the pose it started in. */

/* The camera (0xD0; event id 7, vtbl lbl_1_data_42C): moves in close at the start, eases
 * back after 2.5 seconds and pulls away for the result. */

/* A chaser (0x98; event id 4, vtbl lbl_1_data_540): walks after a player and swings at the
 * cell the player stands on. Chaser 0 also opens and closes the game. */

/* A fish in the school. */

/* A school of fish (0x38; event id 9, vtbl lbl_1_data_560) swimming inside a circle. */

#define M749_THINGMDL(t) ((M749_MODEL *)((t) ? &(t)->mm.model : NULL))
#define M749_FISHAT(school, i) (((M749_FISH *)(school)->fish.data)[i])
#define M749_FISHMDL(school, i) (&((M749_MODEL *)(school)->models.data)[i])
#define M749_CLAMP(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))

extern void *lbl_1_data_110[];

M749_PTMF lbl_1_data_3D8 = { 0, -1, fn_1_90A4 };
M749_PTMF lbl_1_data_3E4 = { 0, -1, fn_1_919C };
M749_PTMF lbl_1_data_3F0 = { 0, -1, fn_1_91E0 };
M749_PTMF lbl_1_data_3FC = { 0, -1, fn_1_909C };
M749_PTMF lbl_1_data_408 = { 0, -1, fn_1_8FF0 };
M749_PTMF lbl_1_data_414 = { 0, -1, fn_1_909C };
M749_PTMF lbl_1_data_420 = { 0, -1, fn_1_90A0 };
void *lbl_1_data_42C[] = { NULL, NULL, fn_1_93B0, fn_1_8F9C };
void *lbl_1_data_43C[] = { NULL, NULL, fn_1_94F4, fn_1_9560, NULL };
M749_PTMF lbl_1_data_450 = { 0, -1, fn_1_B110 };
M749_PTMF lbl_1_data_45C = { 0, -1, fn_1_B224 };
M749_PTMF lbl_1_data_468 = { 0, -1, fn_1_B30C };
M749_PTMF lbl_1_data_474 = { 0, -1, fn_1_B3DC };
M749_PTMF lbl_1_data_480 = { 0, -1, fn_1_B4CC };
M749_PTMF lbl_1_data_48C = { 0, -1, fn_1_B6D8 };
M749_PTMF lbl_1_data_498 = { 0, -1, fn_1_A23C };
char lbl_1_data_4A4[] = "itemhook_R";
M749_PTMF lbl_1_data_4B0 = { 0, -1, fn_1_A300 };
M749_PTMF lbl_1_data_4BC = { 0, -1, fn_1_A240 };
M749_PTMF lbl_1_data_4C8 = { 0, -1, fn_1_A240 };
M749_PTMF lbl_1_data_4D4 = { 0, -1, fn_1_AC40 };
M749_PTMF lbl_1_data_4E0 = { 0, -1, fn_1_AB2C };
M749_PTMF lbl_1_data_4EC = { 0, -1, fn_1_A300 };
M749_PTMF lbl_1_data_4F8 = { 0, -1, fn_1_A300 };
M749_PTMF lbl_1_data_504 = { 0, -1, fn_1_9FE8 };
M749_PTMF lbl_1_data_510 = { 0, -1, fn_1_A23C };
M749_PTMF lbl_1_data_51C = { 0, -1, fn_1_A300 };
M749_PTMF lbl_1_data_528 = { 0, -1, fn_1_A23C };
M749_PTMF lbl_1_data_534 = { 0, -1, fn_1_B0F0 };
void *lbl_1_data_540[] = { NULL, NULL, fn_1_9E9C, fn_1_9F28 };
void *lbl_1_data_550[] = { NULL, NULL, fn_1_B850, fn_1_B8BC };
void *lbl_1_data_560[] = { NULL, NULL, fn_1_BF50, fn_1_C0E0 };

/* The chaser's motions. */
const u32 lbl_1_rodata_568[8] = { 0x7F0002, 0x7F0003, 0x7F0004, 0x7F0005, 0x7F0006, 0x7F0007, 0x7F0008, 0 };
/* Where a swing lands, in front of the chaser. */
const HuVecF lbl_1_rodata_5FC = { 0.0f, 40.0f, 100.0f };

float lbl_1_bss_48; /* the lowest a fish swims */
float lbl_1_bss_4C; /* the highest a fish swims */
M749_FISH lbl_1_bss_50; /* a fish as made by default, copied into the school */

/* An angle that turns from one angle toward another by a fraction of the shorter way. */
static inline float M749_AngleLerp(float from, float to, float rate)
{
    float diff;
    float angle;

    diff = fmod(to - from, 360.0);
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    if (diff > 180.0f) {
        diff -= 360.0f;
    }
    angle = fmod(from + rate * diff, 360.0);
    if (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

/* The heading of a direction, in degrees. */
static inline float M749_Heading(HuVecF *dir)
{
    return (180.0 * atan2(dir->x, dir->z)) / 3.141592653589793;
}

/* Plays a motion on a chaser unless it is already playing. */
static inline void M749_ThingMotion(M749_THING *thing, u32 motion, u8 loop)
{
    if (thing->motion != motion) {
        fn_1_2389C(&thing->mm, motion, 8.0f, 0.0f, loop ? 0x40000001 : 0);
        if (motion == 0x7F0008) {
            Hu3DMotionShiftSpeedSet(M749_THINGMDL(thing)->id, 1.5f);
        }
        else {
            Hu3DMotionShiftSpeedSet(M749_THINGMDL(thing)->id, 1.0f);
        }
        thing->motion = motion;
    }
}

/* Clamps a vector's length; returns the length it had. */
static inline float M749_VecClamp(HuVecF *v, HuVecF *out, float max)
{
    float len = PSVECMag(v);

    if (len < 0.000001f) {
        *out = *v;
        return len;
    }
    if (len > max) {
        PSVECScale(v, out, max / len);
    }
    else {
        *out = *v;
    }
    return len;
}

M749_VIEW *fn_1_8B40(M749_VIEW *view)
{
    HU3D_CAMERA *cam;
    M749_STAGECAM *sc;
    HuVecF *p;
    M749_BOUND bound;
    M749_PTMF ptmf;

    fn_1_1D62C(&view->base, 7);
    view->base.vtbl = lbl_1_data_42C;
    fn_1_2188C(&view->model, 0x7F0000);
    view->time = 0.0f;
    fn_1_1C95C(&view->disp, 0);
    Hu3DCameraCreate(1);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    fn_1_21D38(&view->model, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraInfoSet(view->model.id, 1);
    cam = Hu3DCamera;
    sc = &view->sc;
    sc->basePos.x = cam->pos.x;
    sc->basePos.y = cam->pos.y;
    sc->basePos.z = cam->pos.z;
    p = &sc->basePos;
    sc->cam.pos.x = p->x;
    sc->cam.pos.y = p->y;
    sc->cam.pos.z = p->z;
    sc->cam.up.x = cam->up.x;
    sc->cam.up.y = cam->up.y;
    sc->cam.up.z = cam->up.z;
    sc->baseTarget.x = cam->target.x;
    sc->baseTarget.y = cam->target.y;
    sc->baseTarget.z = cam->target.z;
    p = &sc->baseTarget;
    sc->cam.target.x = p->x;
    sc->cam.target.y = p->y;
    sc->cam.target.z = p->z;
    sc->moved = 0;
    fn_1_14A8C(&view->sc.cam, 1);
    view->saved = view->sc;
    view->unkB4 = 0.0f;
    ptmf = lbl_1_data_3D8;
    M749_Bind(&bound, &ptmf, view);
    fn_1_9444(&view->disp, &bound, 0);
    ptmf = lbl_1_data_3E4;
    M749_Bind(&bound, &ptmf, view);
    fn_1_9444(&view->disp, &bound, 1);
    ptmf = lbl_1_data_3F0;
    M749_Bind(&bound, &ptmf, view);
    fn_1_9444(&view->disp, &bound, 4);
    M749_SETSTATE(view, lbl_1_data_3FC);
    return view;
}

void fn_1_8F9C(M749_VIEW *view)
{
    if (fn_1_13CE4(&view->state)) {
        M749_CALLPTMF1(view->state, view);
    }
    fn_1_14A8C(&view->sc.cam, 1);
}

/* After 2.5 seconds, eases back toward the pose the camera started in. */
void fn_1_8FF0(M749_VIEW *view)
{
    M749_STAGECAM *sc;

    view->time += 1.0 / 60.0;
    if (view->time >= 2.5f) {
        sc = &view->sc;
        sc->basePos.x = view->saved.cam.pos.x;
        sc->basePos.y = view->saved.cam.pos.y;
        sc->basePos.z = view->saved.cam.pos.z;
        sc->baseTarget.x = view->saved.cam.target.x;
        sc->baseTarget.y = view->saved.cam.target.y;
        sc->baseTarget.z = view->saved.cam.target.z;
        fn_1_92D8(view, 0.1f);
    }
}

void fn_1_909C(M749_VIEW *view) { }

void fn_1_90A0(M749_VIEW *view) { }

/* Event 0: the start; the camera moves in close. */
void fn_1_90A4(M749_VIEW *view, M749_EVMSG *msg)
{
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HuVecF pos = { 0.0f, 300.0f, 200.0f };
    HuVecF target = { 0.0f, 50.0f, -250.0f };
    M749_STAGECAM *sc = &view->sc;

    sc->cam.pos.x = pos.x;
    sc->cam.pos.y = pos.y;
    sc->cam.pos.z = pos.z;
    sc->cam.up.x = up.x;
    sc->cam.up.y = up.y;
    sc->cam.up.z = up.z;
    sc->cam.target.x = target.x;
    sc->cam.target.y = target.y;
    sc->cam.target.z = target.z;
    M749_SETSTATE(view, lbl_1_data_408);
}

/* Event 1: the game starts; the camera stays. */
void fn_1_919C(M749_VIEW *view, M749_EVMSG *msg)
{
    M749_SETSTATE(view, lbl_1_data_414);
}

/* Event 4: the result; the camera pulls away. */
void fn_1_91E0(M749_VIEW *view, M749_EVMSG *msg)
{
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HuVecF pos = { 0.0f, 600.0f, 800.0f };
    HuVecF target = { 0.0f, 150.0f, 200.0f };
    M749_STAGECAM *sc = &view->sc;

    sc->cam.pos.x = pos.x;
    sc->cam.pos.y = pos.y;
    sc->cam.pos.z = pos.z;
    sc->cam.up.x = up.x;
    sc->cam.up.y = up.y;
    sc->cam.up.z = up.z;
    sc->cam.target.x = target.x;
    sc->cam.target.y = target.y;
    sc->cam.target.z = target.z;
    M749_SETSTATE(view, lbl_1_data_420);
}

/* Eases the camera toward its base pose. */
void fn_1_92D8(M749_VIEW *view, float rate)
{
    M749_STAGECAM *sc = &view->sc;
    HuVecF *pos = &sc->cam.pos;
    HuVecF *target = &sc->cam.target;

    pos->x = pos->x + rate * (sc->basePos.x - pos->x);
    pos->y = pos->y + rate * (sc->basePos.y - pos->y);
    pos->z = pos->z + rate * (sc->basePos.z - pos->z);
    target->x = target->x + rate * (sc->baseTarget.x - target->x);
    target->y = target->y + rate * (sc->baseTarget.y - target->y);
    target->z = target->z + rate * (sc->baseTarget.z - target->z);
}

M749_VIEW *fn_1_93B0(M749_VIEW *view, s16 del)
{
    if (view) {
        view->base.vtbl = lbl_1_data_42C;
        fn_1_1C9F0(&view->disp, -1);
        if (&view->model && &view->model) {
            fn_1_21CF0(&view->model, -1);
        }
        fn_1_1D708(&view->base, 0);
        if (del > 0) {
            fn_1_13F2C(view);
        }
    }
    return view;
}

void fn_1_9444(M749_EVDISPATCH *disp, M749_BOUND *bound, s32 key)
{
    M749_PTMFHANDLER *handler = fn_1_13E2C(sizeof(M749_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_110;
        handler->vtbl = lbl_1_data_43C;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1CB30(disp, (M749_EVHANDLER *)handler, key);
}

M749_PTMFHANDLER *fn_1_94F4(M749_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_43C;
        if (handler) {
            handler->vtbl = lbl_1_data_110;
        }
        if (del > 0) {
            fn_1_13F2C(handler);
        }
    }
    return handler;
}

void fn_1_9560(M749_PTMFHANDLER *handler, M749_EVMSG *msg)
{
    M749_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

float fn_1_95AC(float from, float to, float rate)
{
    return M749_AngleLerp(from, to, rate);
}

float fn_1_96B0(HuVecF *dir)
{
    return M749_Heading(dir);
}

M749_THING *fn_1_9708(M749_THING *thing, s32 no, u32 dataNum, HuVecF *pos, HuVecF *rot)
{
    M749_BOUND bound;
    M749_PTMF ptmf;
    M749_FACTORY *factory;
    M749_SPARKS *sparks;
    M749_SMOKE *smoke;
    s16 id;

    fn_1_1D62C(&thing->base, 4);
    fn_1_2342C(&thing->mm, dataNum);
    thing->base.vtbl = lbl_1_data_540;
    thing->no = no;
    thing->pos = *pos;
    thing->rot = *rot;
    thing->motion = -1;
    thing->target = -1;
    thing->hit = 0;
    thing->cell = -1;
    thing->picks = 0;
    thing->waitTime = 0.0f;
    thing->pushes = 0;
    fn_1_1C95C(&thing->disp, 0);
    ptmf = lbl_1_data_450;
    M749_Bind(&bound, &ptmf, thing);
    fn_1_B7A0(&thing->disp, &bound, 0);
    ptmf = lbl_1_data_45C;
    M749_Bind(&bound, &ptmf, thing);
    fn_1_B7A0(&thing->disp, &bound, 1);
    ptmf = lbl_1_data_468;
    M749_Bind(&bound, &ptmf, thing);
    fn_1_B7A0(&thing->disp, &bound, 2);
    ptmf = lbl_1_data_474;
    M749_Bind(&bound, &ptmf, thing);
    fn_1_B7A0(&thing->disp, &bound, 3);
    ptmf = lbl_1_data_480;
    M749_Bind(&bound, &ptmf, thing);
    fn_1_B7A0(&thing->disp, &bound, 4);
    ptmf = lbl_1_data_48C;
    M749_Bind(&bound, &ptmf, thing);
    fn_1_B7A0(&thing->disp, &bound, 5);
    fn_1_22790(&thing->mm.model);
    fn_1_220CC(&thing->mm.model, 2);
    fn_1_21E58(&thing->mm.model, &thing->pos);
    fn_1_21EE8(&thing->mm.model, &thing->rot);
    fn_1_22104(&thing->mm.model, 1);
    fn_1_236E4(&thing->mm, (u32 *)lbl_1_rodata_568, 7);
    fn_1_9D98(thing, 0x7F0005, TRUE);
    thing->item = Hu3DModelCreate(HuDataSelHeapReadNum(0x7F0009, 0x10000000, HEAP_MODEL));
    id = M749_THINGMDL(thing)->id;
    Hu3DModelHookSet(id, lbl_1_data_4A4, thing->item);
    Hu3DModelShadowSet(thing->item);
    M749_SETSTATE(thing, lbl_1_data_498);
    fn_1_6CC8(lbl_1_bss_0, thing->no, thing);
    factory = lbl_1_bss_14;
    sparks = fn_1_13E2C(0x1C);
    if (sparks) {
        sparks = fn_1_2B80(sparks, ((ANIMDATA **)factory->anims.data)[0]);
    }
    thing->sparks = sparks;
    smoke = fn_1_13E2C(0x2C);
    if (smoke) {
        smoke = fn_1_34EC(smoke, ((ANIMDATA **)factory->anims.data)[2]);
    }
    thing->smoke = smoke;
    thing->mode = 0;
    thing->time = 0.0f;
    thing->wait = 1.0f + fn_1_26D08(1.0f);
    return thing;
}

void fn_1_9D98(M749_THING *thing, u32 motion, u8 loop)
{
    M749_ThingMotion(thing, motion, loop);
}

M749_THING *fn_1_9E9C(M749_THING *thing, s16 del)
{
    if (thing) {
        thing->base.vtbl = lbl_1_data_540;
        Hu3DModelHookReset(thing->item);
        Hu3DModelKill(thing->item);
        fn_1_1C9F0(&thing->disp, -1);
        fn_1_235BC(&thing->mm, 0);
        fn_1_1D708(&thing->base, 0);
        if (del > 0) {
            fn_1_13F2C(thing);
        }
    }
    return thing;
}

/* Runs the state, places the model and kicks up smoke while moving. */
void fn_1_9F28(M749_THING *thing)
{
    HuVecF old = thing->pos;
    HuVecF moved;
    float dist;

    if (fn_1_13CE4(&thing->state)) {
        M749_CALLPTMF1(thing->state, thing);
    }
    fn_1_21E58(&thing->mm.model, &thing->pos);
    fn_1_21EE8(&thing->mm.model, &thing->rot);
    PSVECSubtract(&old, &thing->pos, &moved);
    dist = PSVECMag(&moved);
    if (!(dist < 1.0 / 3.0)) {
        fn_1_38F0(thing->smoke, &thing->pos, &moved);
    }
}

/* Chaser 0 at the start: walks in to z -400, stamps and waits a moment. */
void fn_1_9FE8(M749_THING *thing)
{
    switch (thing->sub) {
        case 0:
            thing->pos.z += 0.75;
            if (thing->pos.z < -400.0f) {
                break;
            }
            thing->pos.z = -400.0f;
            fn_1_11494(1, 0x672, &thing->pos, 10);
            M749_ThingMotion(thing, 0x7F0008, FALSE);
            thing->sub++;
        case 1:
            if (!Hu3DMotionEndCheck(M749_THINGMDL(thing)->id)) {
                break;
            }
            thing->subTime = 0.0f;
            thing->sub++;
        case 2:
            thing->subTime += 1.0 / 60.0;
            if (thing->subTime < 0.2f) {
                break;
            }
            M749_ThingMotion(thing, 0x7F0005, TRUE);
            thing->sub++;
            break;
    }
}

void fn_1_A23C(M749_THING *thing) { }

/* Waits a random second or two, then starts walking. */
void fn_1_A240(M749_THING *thing)
{
    thing->time += 1.0 / 60.0;
    if (thing->time >= thing->wait) {
        thing->time = 0.0f;
        thing->wait = 1.0f + fn_1_26D08(1.0f);
        M749_SETSTATE(thing, lbl_1_data_4B0);
    }
}

/* Walks after the target; swings when close to a busy player, gives up after being pushed
 * around too long. */
void fn_1_A300(M749_THING *thing)
{
    M749_STAGE *stage;
    M749_GPLAYER *gp;
    HuVecF target;
    HuVecF dir;
    HuVecF step;
    float dist;
    float speed;
    u32 motion;
    u8 busy;
    s32 i;

    thing->mode = 1;
    stage = lbl_1_bss_0;
    gp = stage->players[thing->target];
    thing->cell = gp->cell;
    {
        HuVecF p = gp->pos;
        target = p;
    }
    target.y = thing->pos.y;
    PSVECSubtract(&target, &thing->pos, &dir);
    PSVECNormalize(&dir, &step);
    dist = PSVECMag(&dir);
    speed = 8.333333f;
    motion = 0x7F0007;
    if (dist < 150.0f) {
        if (dist <= 100.0f) {
            motion = 0x7F0005;
        }
        else {
            motion = 0x7F0006;
        }
    }
    PSVECScale(&step, &step, speed);
    PSVECAdd(&thing->pos, &step, &thing->pos);
    thing->rot.y = M749_AngleLerp(thing->rot.y, M749_Heading(&dir), 0.2f);
    M749_ThingMotion(thing, motion, TRUE);
    if (fn_1_7708(stage, thing->no)) {
        thing->pushes++;
    }
    if (fn_1_75B8(stage, &thing->pos)) {
        thing->pushes++;
    }
    if (thing->pushes > thing->no * 8 + 16) {
        fn_1_ADF4(thing);
        if ((fn_1_26C5C() & 3) == 0) {
            thing->time = 0.0f;
            thing->wait = 1.0f + fn_1_26D08(1.0f);
            M749_ThingMotion(thing, 0x7F0005, TRUE);
            M749_SETSTATE(thing, lbl_1_data_4BC);
        }
    }
    else if (!(dist > 200.0f)) {
        busy = FALSE;
        for (i = 0; i < 4; i++) {
            gp = stage->players[i];
            if (thing->cell == gp->cell && gp->act == 1) {
                busy = TRUE;
            }
        }
        if (!busy) {
            thing->waitTime += 1.0 / 60.0;
            if (thing->waitTime > 0.5f) {
                fn_1_ADF4(thing);
                if ((fn_1_26C5C() & 3) == 0) {
                    thing->time = 0.0f;
                    thing->wait = 1.0f + fn_1_26D08(1.0f);
                    M749_ThingMotion(thing, 0x7F0005, TRUE);
                    M749_SETSTATE(thing, lbl_1_data_4C8);
                }
            }
        }
        else if (!(dist > 100.0f)) {
            thing->hit = 0;
            M749_ThingMotion(thing, 0x7F0008, FALSE);
            if (fn_1_26C5C() & 7) {
                fn_1_11494(1, 0x672, &thing->pos, 10);
                M749_SETSTATE(thing, lbl_1_data_4D4);
            }
            else {
                M749_SETSTATE(thing, lbl_1_data_4E0);
            }
        }
    }
}

/* A feint: walks on once the swing motion reaches frame 15. */
void fn_1_AB2C(M749_THING *thing)
{
    if (!(fn_1_22D0C(&thing->mm.model) < 15.0f)) {
        M749_ThingMotion(thing, 0x7F0005, TRUE);
        thing->waitTime = 0.0f;
        M749_SETSTATE(thing, lbl_1_data_4EC);
    }
}

/* A swing: knocks down players in front of it after frame 23, makes sparks at frame 25, and
 * picks a new target when the motion ends. */
void fn_1_AC40(M749_THING *thing)
{
    M749_STAGE *stage;
    HuVecF pos;
    HuVecF off;
    Mtx mtx;

    thing->mode = 2;
    stage = lbl_1_bss_0;
    pos = thing->pos;
    if (fn_1_22D0C(&thing->mm.model) > 23.0f) {
        PSMTXRotRad(mtx, 'y', 0.017453292f * thing->rot.y);
        PSMTXMultVec(mtx, (Vec *)&lbl_1_rodata_5FC, &off);
        PSVECAdd(&off, &pos, &pos);
        fn_1_746C(stage, &pos);
    }
    if (!thing->hit && fn_1_22D0C(&thing->mm.model) > 25.0f) {
        HuVecF at = pos;
        at.y = 0.0f;
        fn_1_2EE4(thing->sparks, &at);
        thing->hit = 1;
    }
    if (Hu3DMotionEndCheck(M749_THINGMDL(thing)->id)) {
        fn_1_ADF4(thing);
        thing->waitTime = 0.0f;
        M749_SETSTATE(thing, lbl_1_data_4F8);
    }
}

/* Picks the next player to go after: chaser 0 the nearest, chaser 1 the farthest and chaser 2
 * each in turn, skipping players another chaser is after; a random one if none is free. */
void fn_1_ADF4(M749_THING *thing)
{
    M749_STAGE *stage;
    M749_GPLAYER *gp;
    s32 target = -1;
    float dist[4];
    s32 used[4];
    s32 order[4];
    HuVecF diff;
    float min;
    s32 best;
    s32 no;
    u8 taken;
    s32 i;
    s32 j;

    thing->pushes = 0;
    stage = lbl_1_bss_0;
    for (i = 0; i < 4; i++) {
        gp = stage->players[i];
        {
            HuVecF p = gp->pos;
            HuVecF q = p;
            PSVECSubtract(&q, &thing->pos, &diff);
        }
        dist[i] = PSVECMag(&diff);
        used[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        best = 0;
        min = 9900.0f;
        for (j = 0; j < 4; j++) {
            if (used[j] != 1 && !(dist[j] > min)) {
                min = dist[j];
                best = j;
            }
        }
        order[i] = best;
        used[best] = 1;
    }
    for (i = 0; i < 4; i++) {
        no = order[i];
        switch (thing->no) {
            case 0:
                no = order[i];
                break;
            case 1:
                no = order[3 - i];
                break;
            case 2:
                no = (i + thing->picks) & 3;
                break;
        }
        taken = FALSE;
        gp = stage->players[no];
        if (gp->act != 3 && gp->act == 1) {
            for (j = 0; j < 3; j++) {
                if (stage->targets[j] == no) {
                    taken = TRUE;
                }
            }
            if (!taken) {
                target = no;
                break;
            }
        }
    }
    if (target == -1) {
        target = M749_ABS((s32)(fn_1_26C5C() & 3));
    }
    thing->target = target;
    stage->targets[thing->no] = target;
    thing->picks++;
}

/* Chaser 0 at the end: walks off to the side. */
void fn_1_B0F0(M749_THING *thing)
{
    thing->pos.x += -10.0;
}

/* Event 0: chaser 0 walks in. */
void fn_1_B110(M749_THING *thing, M749_EVMSG *msg)
{
    if (thing->no == 0) {
        thing->mode = 0;
        thing->sub = 0;
        thing->subTime = 0.0f;
        M749_ThingMotion(thing, 0x7F0006, TRUE);
        M749_SETSTATE(thing, lbl_1_data_504);
    }
}

/* Event 1: stands still. */
void fn_1_B224(M749_THING *thing, M749_EVMSG *msg)
{
    M749_ThingMotion(thing, 0x7F0005, TRUE);
    M749_SETSTATE(thing, lbl_1_data_510);
}

/* Event 2: the game starts; picks a first target and walks. */
void fn_1_B30C(M749_THING *thing, M749_EVMSG *msg)
{
    M749_STAGE *stage = lbl_1_bss_0;
    s32 target;
    s32 no;

    if (thing->no == 0) {
        target = (fn_1_26C5C() & 1) + 1;
        thing->target = target;
        no = thing->no;
        stage->targets[no] = target;
        thing->picks++;
    }
    else {
        fn_1_ADF4(thing);
    }
    thing->waitTime = 0.0f;
    M749_SETSTATE(thing, lbl_1_data_51C);
}

/* Event 3: time is up; stands still. */
void fn_1_B3DC(M749_THING *thing, M749_EVMSG *msg)
{
    thing->mode = 0;
    M749_ThingMotion(thing, 0x7F0005, TRUE);
    M749_SETSTATE(thing, lbl_1_data_528);
}

/* Event 4: the result; chaser 0 stands to the side of the winners, the others hide. */
void fn_1_B4CC(M749_THING *thing, M749_EVMSG *msg)
{
    M749_STAGE *stage = lbl_1_bss_0;
    M749_ROSTER *roster = lbl_1_bss_24;
    s32 num = stage->winnerNum;
    s32 slot = 4 - num;

    if (num == 4) {
        if (fn_1_F8F4(roster, 0) > 0) {
            fn_1_21D38(&thing->mm.model, HU3D_ATTR_DISPOFF);
            return;
        }
        slot = 4;
    }
    thing->mode = 0;
    if (thing->no == 0) {
        thing->rot.y = -90.0f;
        thing->pos.x = 600.0f + 100.0f * (2.0f * slot);
        thing->pos.y = 0.0f;
        thing->pos.z = 0.0f;
        M749_ThingMotion(thing, 0x7F0007, TRUE);
        Hu3DMotionShiftSpeedSet(M749_THINGMDL(thing)->id, 1.5f);
    }
    else {
        fn_1_21D38(&thing->mm.model, HU3D_ATTR_DISPOFF);
    }
}

/* Event 5: chaser 0 walks off, unless everyone won with points. */
void fn_1_B6D8(M749_THING *thing, M749_EVMSG *msg)
{
    M749_STAGE *stage = lbl_1_bss_0;
    M749_ROSTER *roster = lbl_1_bss_24;
    s32 num = stage->winnerNum;

    if (num == 4 && fn_1_F8F4(roster, 0) > 0) {
        return;
    }
    thing->mode = 0;
    if (thing->no == 0) {
        M749_SETSTATE(thing, lbl_1_data_534);
    }
}

void fn_1_B7A0(M749_EVDISPATCH *disp, M749_BOUND *bound, s32 key)
{
    M749_PTMFHANDLER *handler = fn_1_13E2C(sizeof(M749_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_110;
        handler->vtbl = lbl_1_data_550;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1CB30(disp, (M749_EVHANDLER *)handler, key);
}

M749_PTMFHANDLER *fn_1_B850(M749_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_550;
        if (handler) {
            handler->vtbl = lbl_1_data_110;
        }
        if (del > 0) {
            fn_1_13F2C(handler);
        }
    }
    return handler;
}

void fn_1_B8BC(M749_PTMFHANDLER *handler, M749_EVMSG *msg)
{
    M749_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* A school of num fish around (x, z), within radius. */
M749_SCHOOL *fn_1_B908(M749_SCHOOL *school, s32 num, float x, float z, float radius)
{
    M749_MODEL none;
    M749_FISH fish;
    HuVecF pos;
    M749_FISH *f;
    M749_MODEL *model;
    float angle;
    float dist; /* left unset before its first use, as in the original */
    float max;
    s32 i;

    fn_1_1D62C(&school->base, 9);
    school->base.vtbl = lbl_1_data_560;
    school->radius = radius;
    M749_VecInit(&school->models);
    none.id = -1;
    fn_1_C978(&school->models, num, &none);
    fn_1_21CF0(&none, -1);
    M749_VecInit(&school->fish);
    fish = lbl_1_bss_50;
    fn_1_CAB8(&school->fish, num, &fish);
    school->center.x = x;
    school->center.z = z;
    school->center.y = 0.0f;
    for (i = 0; i < num; i++) {
        max = fn_1_C964(1.0);
        angle = fn_1_26D40(-fn_1_C964(1.0), max);
        dist = fn_1_26D40(0.1f * dist, dist);
        pos.x = dist * cos(angle);
        pos.y = fn_1_26D40(lbl_1_bss_48, lbl_1_bss_4C);
        pos.z = dist * sin(angle);
        PSVECAdd(&school->center, &pos, &pos);
        fn_1_218D0(M749_FISHMDL(school, i), 0x7F000F);
        fn_1_21D38(M749_FISHMDL(school, i), 0x40000001);
        model = M749_FISHMDL(school, i);
        fn_1_22BEC(model, fn_1_26D40(0.0f, 20.0f));
        f = &M749_FISHAT(school, i);
        f->pos.x = pos.x;
        f->pos.y = pos.y;
        f->pos.z = pos.z;
        M749_FISHAT(school, i).vel.x = (1.0 / 60.0) * fn_1_26D40(-100.0f, 100.0f);
        M749_FISHAT(school, i).vel.y = (1.0 / 60.0) * fn_1_26D40(-100.0f, 100.0f);
        f = &M749_FISHAT(school, i);
        f->vel.z = (1.0 / 60.0) * fn_1_26D40(-100.0f, 100.0f);
        {
            M749_QUAT *q = &M749_FISHAT(school, i).rot;
            q->x = 0.0f;
            q->y = 0.0f;
            q->z = 0.0f;
            q->w = 1.0f;
        }
        fn_1_21E58(M749_FISHMDL(school, i), &pos);
        fn_1_220CC(M749_FISHMDL(school, i), 2);
        fn_1_2204C(M749_FISHMDL(school, i), 1.2f);
    }
    return school;
}

M749_VECTOR *fn_1_BDE0(M749_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_CCBC(vec, 0);
        }
        if (del > 0) {
            fn_1_13F2C(vec);
        }
    }
    return vec;
}

M749_VECTOR *fn_1_BE40(M749_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_CCBC(vec, 0);
        if (del > 0) {
            fn_1_13F2C(vec);
        }
    }
    return vec;
}

M749_VECTOR *fn_1_BE98(M749_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_CC30(vec, 0);
        }
        if (del > 0) {
            fn_1_13F2C(vec);
        }
    }
    return vec;
}

M749_VECTOR *fn_1_BEF8(M749_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_CC30(vec, 0);
        if (del > 0) {
            fn_1_13F2C(vec);
        }
    }
    return vec;
}

M749_SCHOOL *fn_1_BF50(M749_SCHOOL *school, s16 del)
{
    if (school) {
        school->base.vtbl = lbl_1_data_560;
        if (&school->fish && &school->fish) {
            fn_1_CCBC(&school->fish, 0);
        }
        if (&school->models && &school->models) {
            fn_1_CC30(&school->models, 0);
        }
        fn_1_1D708(&school->base, 0);
        if (del > 0) {
            fn_1_13F2C(school);
        }
    }
    return school;
}

float fn_1_BFFC(HuVecF *v, HuVecF *out, float max)
{
    return M749_VecClamp(v, out, max);
}

/* Swims the school: the fish turn back near the edge of the circle, keep their distance from
 * each other, and turn to face the way they swim. */
void fn_1_C0E0(M749_SCHOOL *school)
{
    s32 num = school->fish.size;
    M749_FISH *a;
    M749_FISH *b;
    HuVecF *vel;
    HuVecF diff;
    HuVecF step;
    HuVecF row;
    M749_QUAT turn;
    Mtx mtx;
    float radius;
    float inner;
    float dist;
    double gap;
    double k;
    float y;
    float max;
    s32 i;
    s32 j;

    for (i = 0; i < num; i++) {
        a = &M749_FISHAT(school, i);
        vel = &M749_FISHAT(school, i).vel;
        radius = school->radius;
        inner = 0.8f * school->radius;
        PSVECSubtract(&a->pos, &school->center, &diff);
        diff.y = 0.0f;
        dist = PSVECMag(&diff);
        if (dist > inner) {
            gap = radius - dist;
            if (gap < 10.0) {
                gap = 10.0;
            }
            k = 0.05 / pow(gap / 100.0, 2.0) + -0.0 / pow(gap / 100.0, 0.0);
            PSVECScale(&diff, &diff, -k / dist);
            PSVECAdd(&diff, vel, vel);
        }
    }
    for (i = 0; i < num; i++) {
        a = &M749_FISHAT(school, i);
        vel = &M749_FISHAT(school, i).vel;
        for (j = 0; j < num; j++) {
            if (i == j) {
                continue;
            }
            b = &M749_FISHAT(school, j);
            PSVECSubtract(&a->pos, &b->pos, &diff);
            dist = PSVECMag(&diff);
            PSVECScale(&diff, &diff, 1.0 / dist);
            k = 1.8 / pow(dist / 150.0, 3.0) + -1.8 / pow(dist / 150.0, 1.3);
            PSVECScale(&diff, &diff, k);
            PSVECAdd(&diff, vel, vel);
        }
    }
    for (i = 0; i < num; i++) {
        a = &M749_FISHAT(school, i);
        y = M749_FISHAT(school, i).pos.y;
        a->pos.y = M749_CLAMP(y, lbl_1_bss_48, lbl_1_bss_4C);
        a = &M749_FISHAT(school, i);
        y = M749_FISHAT(school, i).vel.y;
        a->vel.y = M749_CLAMP(y, -10.0f, 10.0f);
        max = 2.1666667f;
        M749_VecClamp(&M749_FISHAT(school, i).vel, &step, max);
        a = &M749_FISHAT(school, i);
        PSVECAdd(&step, &a->pos, &a->pos);
        fn_1_211E4(&row, &M749_FISHAT(school, i).rot, -90);
        fn_1_21418(&turn, &row, &step);
        PSQUATMultiply((Quaternion *)&turn, (Quaternion *)&M749_FISHAT(school, i).rot,
            (Quaternion *)&M749_FISHAT(school, i).rot);
        max = 21.666666f;
        M749_VecClamp(&M749_FISHAT(school, i).vel, &M749_FISHAT(school, i).vel, max);
        fn_1_21E58(M749_FISHMDL(school, i), &M749_FISHAT(school, i).pos);
        PSMTXQuat(mtx, (Quaternion *)&M749_FISHAT(school, i).rot);
        fn_1_222B8(M749_FISHMDL(school, i), mtx);
    }
}

M749_MODEL *fn_1_C90C(M749_MODEL *model, s16 del)
{
    if (model) {
        fn_1_21CF0(model, -1);
        if (del > 0) {
            fn_1_13F2C(model);
        }
    }
    return model;
}

double fn_1_C964(double x)
{
    return 3.141592653589793 * x;
}

/* vector<M749_MODEL>(num, value) */
void fn_1_C978(M749_VECTOR *vec, u32 num, M749_MODEL *value)
{
    M749_MODEL *it;
    M749_MODEL *end;
    M749_MODEL *p;

    if (num == 0) {
        return;
    }
    if (num > 0x7FFFFFFF) {
        fprintf(M749_STDERR, "vector length error\n");
        fn_800F6464();
    }
    vec->data = fn_1_13E2C(num * sizeof(M749_MODEL));
    if (vec->data == NULL) {
        fprintf(M749_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    vec->cap = num;
    end = (M749_MODEL *)vec->data + num;
    for (it = vec->data; it < end; it++) {
        p = it;
        if (p) {
            p->id = value->id;
        }
        vec->size++;
    }
}

/* vector<M749_FISH>(num, value) */
void fn_1_CAB8(M749_VECTOR *vec, u32 num, M749_FISH *value)
{
    M749_FISH *it;
    M749_FISH *end;
    M749_FISH *p;

    if (num == 0) {
        return;
    }
    if (num > 0x6666666) {
        fprintf(M749_STDERR, "vector length error\n");
        fn_800F6464();
    }
    vec->data = fn_1_13E2C(num * sizeof(M749_FISH));
    if (vec->data == NULL) {
        fprintf(M749_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    vec->cap = num;
    end = (M749_FISH *)vec->data + num;
    for (it = vec->data; it < end; it++) {
        p = it;
        if (p) {
            *p = *value;
        }
        vec->size++;
    }
}

M749_VECTOR *fn_1_CC30(M749_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_CD48(vec);
        if (M749_VecData(vec)) {
            M749_VecFree(vec);
        }
        if (del > 0) {
            fn_1_13F2C(vec);
        }
    }
    return vec;
}

M749_VECTOR *fn_1_CCBC(M749_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_CDBC(vec);
        if (M749_VecData(vec)) {
            M749_VecFree(vec);
        }
        if (del > 0) {
            fn_1_13F2C(vec);
        }
    }
    return vec;
}

/* clear() of a vector<M749_MODEL>: the models are destroyed last to first. */
void fn_1_CD48(M749_VECTOR *vec)
{
    M749_MODEL *first = vec->data;
    M749_MODEL *it = first + vec->size;
    M749_MODEL *model;

    while (it > first) {
        model = --it;
        if (model) {
            fn_1_21CF0(model, -1);
        }
    }
    vec->size = 0;
}

/* clear() of a vector<M749_FISH>. */
void fn_1_CDBC(M749_VECTOR *vec)
{
    M749_FISH *first = vec->data;
    M749_FISH *it = first + vec->size;

    while (it > first) {
        it--;
    }
    vec->size = 0;
}

void fn_1_CE18(void)
{
    lbl_1_bss_48 = 200.0f;
    lbl_1_bss_4C = 280.0f;
}

/* ---- part 5: the players (CE4C-F36C) ---- */

/* A player (0x9C; event id 2, vtbl lbl_1_data_69C): steps from cell to cell and holds A to
 * press a cell's button while no chaser swings at it. */

M749_PTMF lbl_1_data_5A0 = { 0, -1, fn_1_E8DC };
M749_PTMF lbl_1_data_5AC = { 0, -1, fn_1_EA30 };
M749_PTMF lbl_1_data_5B8 = { 0, -1, fn_1_EAA0 };
M749_PTMF lbl_1_data_5C4 = { 0, -1, fn_1_EAE4 };
M749_PTMF lbl_1_data_5D0 = { 0, -1, fn_1_EE2C };
M749_PTMF lbl_1_data_5DC = { 0, -1, fn_1_DFC8 };
M749_PTMF lbl_1_data_5E8 = { 0, -1, fn_1_DBD4 };
M749_PTMF lbl_1_data_5F4 = { 0, -1, fn_1_DE4C };
M749_PTMF lbl_1_data_600 = { 0, -1, fn_1_DFCC };
M749_PTMF lbl_1_data_60C = { 0, -1, fn_1_E22C };
M749_PTMF lbl_1_data_618 = { 0, -1, fn_1_E32C };
M749_PTMF lbl_1_data_624 = { 0, -1, fn_1_DFCC };
M749_PTMF lbl_1_data_630 = { 0, -1, fn_1_E32C };
M749_PTMF lbl_1_data_63C = { 0, -1, fn_1_DFCC };
M749_PTMF lbl_1_data_648 = { 0, -1, fn_1_E450 };
M749_PTMF lbl_1_data_654 = { 0, -1, fn_1_E55C };
M749_PTMF lbl_1_data_660 = { 0, -1, fn_1_DFCC };
M749_PTMF lbl_1_data_66C = { 0, -1, fn_1_DFC8 };
M749_PTMF lbl_1_data_678 = { 0, -1, fn_1_E630 };
M749_PTMF lbl_1_data_684 = { 0, -1, fn_1_DFCC };
M749_PTMF lbl_1_data_690 = { 0, -1, fn_1_E8D4 };
void *lbl_1_data_69C[] = { NULL, NULL, fn_1_D6A4, fn_1_D78C };
void *lbl_1_data_6AC[] = { NULL, NULL, fn_1_F234, fn_1_F2A0, NULL };

/* The player's motions. */
const u32 lbl_1_rodata_6E8[9] = { 0xB00000, 0xB00003, 0xB00004, 0xB00014, 0xB00017, 0xB00018, 0xB0001C, 0xB0001F,
    0xAA0031 };
/* How far down each character stands, by character number. */
const float lbl_1_rodata_70C[15] = { -70.0f, -80.0f, -110.0f, -80.0f, -75.0f, -110.0f, -130.0f, -50.0f, -75.0f,
    -50.0f, -65.0f, -75.0f, -70.0f, -70.0f, -70.0f };

s32 lbl_1_bss_78;
s32 lbl_1_bss_7C;
s32 lbl_1_bss_80;
s32 lbl_1_bss_84; /* players placed at the side for the result */
s8 lbl_1_bss_88;
s32 lbl_1_bss_8C; /* winners placed in front for the result */
s8 lbl_1_bss_90;

/* Plays a motion on a player unless it is already playing (or force is set); once plays it
 * one time instead of looping. */
static inline void M749_GPMotion(M749_GPLAYER *gp, u32 motion, u8 force, u8 once, float shift)
{
    if (gp->motion != motion || force) {
        fn_1_21D38(&gp->player.chr.model, 0x40000002);
        if (!force) {
            fn_1_16694(&gp->player.chr, motion, shift, 0.0f, once ? 0 : 0x40000001);
        }
        else {
            fn_1_165C4(&gp->player.chr, motion, once ? 0 : 0x40000001);
        }
        gp->motion = motion;
    }
}

/* The result: a winner cheers, the others walk off (or are shown losing). */
static inline void M749_GPResult(M749_GPLAYER *gp, u8 win, u8 lose)
{
    gp->count = 0;
    if (win) {
        M749_GPMotion(gp, 0xB0001F, FALSE, TRUE, 8.0f);
        fn_1_20B40(gp->playerNo);
    }
    else if (!lose) {
        gp->rot.y = -90.0f;
        M749_GPMotion(gp, 0xB0001C, FALSE, FALSE, 8.0f);
        M749_SETSTATE(gp, lbl_1_data_5E8);
    }
    else {
        M749_GPMotion(gp, 0xAA0031, FALSE, TRUE, 8.0f);
    }
}

static inline M749_CTRL *M749_CtrlNew(M749_GPLAYER *gp, s32 no)
{
    if (GwPlayerConf[no].type != 0) {
        M749_COMCTRL *com = fn_1_13E2C(0x58);
        if (com) {
            com = fn_1_120(com, gp, GwPlayerConf[no].comDif);
        }
        return (M749_CTRL *)com;
    }
    else {
        M749_PADCTRL *pad = fn_1_13E2C(0x20);
        if (pad) {
            pad = fn_1_58(pad, gp);
        }
        return (M749_CTRL *)pad;
    }
}

#define M749_CTRLDEL(ctrl, del) ((void *(*)(M749_CTRL *, s16))(ctrl)->vtbl[2])((ctrl), (del))

/* Sets the color of every material of a model. */
void fn_1_CE4C(s16 id, u8 r, u8 g, u8 b)
{
    HU3D_MODEL *model = &Hu3DData[id];
    HSF_MATERIAL *mat = model->hsf->material;
    s16 num = model->hsf->materialNum;
    s32 i;

    for (i = 0; i < num; i++) {
        mat->color[0] = r;
        mat->color[1] = g;
        mat->color[2] = b;
        mat++;
    }
}

M749_CTRL *fn_1_CEC4(M749_GPLAYER *gp, s32 no)
{
    return M749_CtrlNew(gp, no);
}

M749_GPLAYER *fn_1_CF8C(M749_GPLAYER *gp, s32 no, HuVecF *pos)
{
    M749_BOUND bound;
    M749_PTMF ptmf;
    M749_CTRL *ctrl;
    M749_CTRL *old;
    M749_STAGE *stage;
    M749_MODEL *marker;
    M749_FACTORY *factory;
    M749_SPARKS *sparks;
    HuVecF at;

    fn_1_1D62C(&gp->base, 2);
    fn_1_25728(&gp->player, no, 1);
    gp->base.vtbl = lbl_1_data_69C;
    gp->ctrl = NULL;
    gp->playerNo = no;
    gp->charNo = GwPlayerConf[no].charNo;
    gp->motion = -1;
    gp->started = 0;
    gp->score = 0;
    gp->knocked = 0;
    fn_1_1C95C(&gp->disp, 0);
    fn_1_1650C(&gp->player.chr, (u32 *)lbl_1_rodata_6E8, 9);
    fn_1_220CC(&gp->player.chr.model, 2);
    fn_1_22888(&gp->player.chr.model);
    CharEffectLayerSet(3);
    CharModelVoiceFlagSet(gp->charNo, 0);
    CharModelStepSet(gp->charNo, 2);
    ptmf = lbl_1_data_5A0;
    M749_Bind(&bound, &ptmf, gp);
    fn_1_F184(&gp->disp, &bound, 0);
    ptmf = lbl_1_data_5AC;
    M749_Bind(&bound, &ptmf, gp);
    fn_1_F184(&gp->disp, &bound, 2);
    ptmf = lbl_1_data_5B8;
    M749_Bind(&bound, &ptmf, gp);
    fn_1_F184(&gp->disp, &bound, 3);
    ptmf = lbl_1_data_5C4;
    M749_Bind(&bound, &ptmf, gp);
    fn_1_F184(&gp->disp, &bound, 4);
    ptmf = lbl_1_data_5D0;
    M749_Bind(&bound, &ptmf, gp);
    fn_1_F184(&gp->disp, &bound, 5);
    ctrl = M749_CtrlNew(gp, no);
    if (gp->ctrl != ctrl) {
        old = gp->ctrl;
        if (old) {
            M749_CTRLDEL(old, 1);
        }
        gp->ctrl = ctrl;
    }
    fn_1_D930(gp, 0xB00000, FALSE, FALSE, 8.0f);
    stage = lbl_1_bss_0;
    stage->players[gp->playerNo] = gp;
    gp->rot.x = 0.0f;
    gp->rot.y = 0.0f;
    gp->rot.z = 0.0f;
    gp->vel.x = 0.0f;
    gp->vel.y = 0.0f;
    gp->vel.z = 0.0f;
    gp->pos.x = pos->x;
    gp->pos.y = pos->y;
    gp->pos.z = pos->z;
    gp->pos.y = lbl_1_rodata_70C[gp->charNo];
    fn_1_21E58(&gp->player.chr.model, &gp->pos);
    fn_1_21EE8(&gp->player.chr.model, &gp->rot);
    marker = fn_1_13E2C(sizeof(M749_MODEL));
    if (marker) {
        marker = fn_1_2188C(marker, gp->playerNo + 0x7F0011);
    }
    fn_1_220CC(marker, 3);
    at = gp->pos;
    at.y = 0.0f;
    fn_1_21E58(marker, &at);
    fn_1_21EE8(marker, &gp->rot);
    fn_1_228B8(marker);
    gp->marker = marker;
    factory = lbl_1_bss_14;
    sparks = fn_1_13E2C(0x1C);
    if (sparks) {
        sparks = fn_1_2B80(sparks, ((ANIMDATA **)factory->anims.data)[0]);
    }
    gp->sparks = sparks;
    gp->act = 0;
    gp->cell = fn_1_6CD8(stage, &gp->pos);
    M749_SETSTATE(gp, lbl_1_data_5DC);
    return gp;
}

M749_GPLAYER *fn_1_D6A4(M749_GPLAYER *gp, s16 del)
{
    M749_MODEL *marker;
    M749_CTRL *ctrl;

    if (gp) {
        gp->base.vtbl = lbl_1_data_69C;
        marker = gp->marker;
        if (marker) {
            if (marker) {
                fn_1_21CF0(marker, -1);
            }
            fn_1_13F2C(marker);
        }
        fn_1_1C9F0(&gp->disp, -1);
        if (&gp->ctrl) {
            ctrl = gp->ctrl;
            if (ctrl) {
                M749_CTRLDEL(ctrl, 1);
            }
        }
        fn_1_25790(&gp->player, 0);
        fn_1_1D708(&gp->base, 0);
        if (del > 0) {
            fn_1_13F2C(gp);
        }
    }
    return gp;
}

/* Runs the state, places the model and its ring, and reports the score. */
void fn_1_D78C(M749_GPLAYER *gp)
{
    HuVecF top;
    HuVecF screen;
    HuVecF at;
    HuVecF ring;
    HuVecF scale;
    M749_STAGE *stage;
    M749_ROSTER *roster;

    if (fn_1_13CE4(&gp->state)) {
        M749_CALLPTMF1(gp->state, gp);
    }
    fn_1_21E58(&gp->player.chr.model, &gp->pos);
    fn_1_21EE8(&gp->player.chr.model, &gp->rot);
    top = gp->pos;
    top.y = 200.0f;
    top.x = top.x * 0.95f;
    Hu3D3Dto2D(&top, 1, &screen);
    stage = lbl_1_bss_0;
    at = fn_1_6E38(stage, gp->playerNo, &screen);
    ring = gp->pos;
    ring.y = 0.0f;
    M749_VecSetD(&scale, at.z, 1.0, at.z);
    fn_1_21E58(gp->marker, &ring);
    fn_1_22004(gp->marker, &scale);
    roster = lbl_1_bss_24;
    fn_1_F88C(roster, gp->playerNo, gp->score);
}

void fn_1_D930(M749_GPLAYER *gp, u32 motion, u8 force, u8 once, float shift)
{
    M749_GPMotion(gp, motion, force, once, shift);
}

void fn_1_DA14(M749_GPLAYER *gp, u8 win, u8 lose)
{
    M749_GPResult(gp, win, lose);
}

/* Walks off to the side, crying now and then. */
void fn_1_DBD4(M749_GPLAYER *gp)
{
    gp->pos.x += -10.0;
    gp->count++;
    if ((gp->count & 3) == 0) {
        CharModelCryCreate(gp->charNo, 30.0f, 0.8f);
    }
}

/* Knocked down by a swing (unless already down or sunk into the cell). */
void fn_1_DC58(M749_GPLAYER *gp)
{
    HuVecF at;
    HuVecF rot;
    s16 pan;
    s16 vol;

    if (gp->knocked == 1) {
        return;
    }
    if (gp->pos.y < lbl_1_rodata_70C[gp->charNo] - 10.0f) {
        return;
    }
    gp->act = 3;
    at = gp->pos;
    at.y += fn_1_2669C(&gp->player);
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    CharEffectHitCreate(1, &at, &rot);
    gp->knockTime = 0.0f;
    omVibrate(gp->playerNo, 20, 7, 3);
    M749_GPMotion(gp, 0xB00014, FALSE, FALSE, 8.0f);
    fn_1_1109C(1, 0x673, &gp->pos);
    pan = fn_1_1049C(1, &gp->pos);
    vol = fn_1_10318(1, &gp->pos);
    CharFXPlayVolPan(gp->charNo, 0x204, vol, pan);
    M749_SETSTATE(gp, lbl_1_data_5F4);
}

/* Lies down for 1.5 seconds, then gets up and can move again after 2. */
void fn_1_DE4C(M749_GPLAYER *gp)
{
    float y;

    gp->act = 3;
    gp->knocked = 1;
    gp->knockTime += 1.0 / 60.0;
    if (gp->knockTime < 1.5f) {
        return;
    }
    M749_GPMotion(gp, 0xB00000, FALSE, FALSE, 8.0f);
    y = -(100.0f + fn_1_2669C(&gp->player));
    gp->pos.y = gp->pos.y + 0.13333333333333333 * (y - gp->pos.y);
    if (gp->knockTime < 2.0f) {
        return;
    }
    gp->knocked = 0;
    M749_SETSTATE(gp, lbl_1_data_600);
}

void fn_1_DFBC(M749_GPLAYER *gp)
{
    gp->started = 1;
}

void fn_1_DFC8(M749_GPLAYER *gp) { }

/* Standing: the stick steps to the next cell that way; A presses the cell (or waits for its
 * turn when someone else is on it). */
void fn_1_DFCC(M749_GPLAYER *gp)
{
    M749_CTRL *ctrl = gp->ctrl;
    M749_STAGE *stage;
    HuVecF dir;
    HuVecF next;
    u32 btn;
    u32 stick;
    u8 shared;
    float y;

    fn_1_0(ctrl);
    btn = ctrl->input.btn;
    stick = ctrl->input.dir;
    stage = lbl_1_bss_0;
    if (!(btn & PAD_BUTTON_A) && stick) {
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
        if (stick & PAD_BUTTON_UP) {
            dir.z = -150.0f;
        }
        if (stick & PAD_BUTTON_DOWN) {
            dir.z = 150.0f;
        }
        if (stick & PAD_BUTTON_LEFT) {
            dir.x = -150.0f;
        }
        if (stick & PAD_BUTTON_RIGHT) {
            dir.x = 150.0f;
        }
        next = fn_1_7168(stage, &gp->pos, &dir, TRUE);
        gp->pos.x = next.x;
        gp->pos.y = next.y;
        gp->pos.z = next.z;
    }
    gp->act = 0;
    gp->cell = fn_1_6CD8(stage, &gp->pos);
    shared = fn_1_6DD4(stage, gp->playerNo, gp->cell);
    if (btn & PAD_BUTTON_A) {
        if (shared == TRUE) {
            fn_1_6BC4(stage, gp->playerNo);
            M749_SETSTATE(gp, lbl_1_data_60C);
        }
        else {
            M749_SETSTATE(gp, lbl_1_data_618);
        }
    }
    else {
        y = -(100.0f + fn_1_2669C(&gp->player));
        gp->pos.y = gp->pos.y + 0.06666666666666667 * (y - gp->pos.y);
    }
}

/* Sharing a cell: presses only when picked from the order list and no one else is pressing. */
void fn_1_E22C(M749_GPLAYER *gp)
{
    M749_STAGE *stage = lbl_1_bss_0;
    u8 busy = fn_1_6D5C(stage, gp->playerNo, gp->cell);
    s32 next = fn_1_6BE4(stage);

    if (next == gp->playerNo && next != -1 && busy != TRUE) {
        fn_1_6C64(stage);
        M749_SETSTATE(gp, lbl_1_data_630);
    }
    else {
        M749_SETSTATE(gp, lbl_1_data_624);
    }
}

/* Starts pressing the cell, unless someone else already is. */
void fn_1_E32C(M749_GPLAYER *gp)
{
    M749_STAGE *stage = lbl_1_bss_0;
    u8 busy = fn_1_6D5C(stage, gp->playerNo, gp->cell);
    HuVecF at;

    if (busy == TRUE) {
        M749_SETSTATE(gp, lbl_1_data_63C);
    }
    else {
        at = gp->pos;
        at.y = 0.0f;
        gp->act = 1;
        fn_1_2EE4(gp->sparks, &at);
        fn_1_1109C(1, 0x674, &gp->pos);
        M749_SETSTATE(gp, lbl_1_data_648);
    }
}

/* Pressing: sinks into the cell and scores each frame A is held. */
void fn_1_E450(M749_GPLAYER *gp)
{
    M749_CTRL *ctrl = gp->ctrl;
    u32 btn;
    float y;

    fn_1_0(ctrl);
    btn = ctrl->input.btn;
    y = lbl_1_rodata_70C[gp->charNo];
    gp->pos.y = gp->pos.y + 0.13333333333333333 * (y - gp->pos.y);
    gp->score++;
    if (!(btn & PAD_BUTTON_A)) {
        gp->act = 2;
        fn_1_1109C(1, 0x675, &gp->pos);
        M749_SETSTATE(gp, lbl_1_data_654);
    }
}

/* Letting go: rises back up out of the cell. */
void fn_1_E55C(M749_GPLAYER *gp)
{
    float y = -(100.0f + fn_1_2669C(&gp->player));

    gp->pos.y = gp->pos.y + 0.13333333333333333 * (y - gp->pos.y);
    if (gp->pos.y > 10.0f + -y) {
        return;
    }
    M749_SETSTATE(gp, lbl_1_data_660);
}

/* Player 0's entrance: waits, shouts, lands with sparks and rises out of the cell. */
void fn_1_E630(M749_GPLAYER *gp)
{
    float y;

    switch (gp->introSub) {
        case 0:
            if (gp->introTime < 1.5f) {
                break;
            }
            gp->introTime = 0.0f;
            CharModelVoiceFlagSet(gp->charNo, 1);
            CharEffectWarnCreate(gp->charNo, fn_1_2669C(&gp->player) - 30.000002f);
            CharFXPlay(gp->charNo, 0x204);
            M749_GPMotion(gp, 0xB00000, FALSE, FALSE, 8.0f);
            gp->introSub++;
        case 1:
            if (gp->introTime < 0.5f) {
                break;
            }
            M749_GPMotion(gp, 0xB00000, FALSE, FALSE, 8.0f);
            {
                HuVecF at = gp->pos;
                at.y = 0.0f;
                fn_1_2EE4(gp->sparks, &at);
            }
            gp->introSub++;
        case 2:
            y = -(100.0f + fn_1_2669C(&gp->player));
            gp->pos.y = gp->pos.y + 0.5333333333333333 * (y - gp->pos.y);
            if (gp->pos.y > 10.0f + -y) {
                break;
            }
            M749_SETSTATE(gp, lbl_1_data_66C);
            gp->introSub++;
            break;
    }
    gp->introTime += 1.0 / 60.0;
}

void fn_1_E8D4(M749_GPLAYER *gp) { }

void fn_1_E8D8(M749_GPLAYER *gp) { }

/* Event 0: player 0 stands on the first cell for the entrance. */
void fn_1_E8DC(M749_GPLAYER *gp, M749_EVMSG *msg)
{
    M749_STAGE *stage;

    if (gp->playerNo == 0) {
        stage = lbl_1_bss_0;
        {
            HuVecF c = M749_CELL(stage, 0);
            gp->pos.x = c.x;
            gp->pos.y = c.y;
            gp->pos.z = c.z;
        }
        gp->introTime = 0.0f;
        gp->introSub = 0;
        gp->pos.y = lbl_1_rodata_70C[gp->charNo];
        M749_GPMotion(gp, 0xB00017, FALSE, FALSE, 8.0f);
        M749_SETSTATE(gp, lbl_1_data_678);
    }
}

/* Event 2: the game starts. */
void fn_1_EA30(M749_GPLAYER *gp, M749_EVMSG *msg)
{
    CharModelVoiceFlagSet(gp->charNo, 1);
    M749_SETSTATE(gp, lbl_1_data_684);
}

/* Event 3: time is up. */
void fn_1_EAA0(M749_GPLAYER *gp, M749_EVMSG *msg)
{
    M749_SETSTATE(gp, lbl_1_data_690);
}

/* Event 4: the result; winners line up in front, the others at the side. */
void fn_1_EAE4(M749_GPLAYER *gp, M749_EVMSG *msg)
{
    M749_STAGE *stage;
    M749_ROSTER *roster;
    s32 num;
    u8 won;
    float start;

    if (!lbl_1_bss_88) {
        lbl_1_bss_84 = 0;
        lbl_1_bss_88 = 1;
    }
    if (!lbl_1_bss_90) {
        lbl_1_bss_8C = 0;
        lbl_1_bss_90 = 1;
    }
    stage = lbl_1_bss_0;
    roster = lbl_1_bss_24;
    num = stage->winnerNum;
    won = FALSE;
    if (num != 4) {
        won = fn_1_6B78(stage, gp->playerNo);
    }
    else {
        won = fn_1_F8F4(roster, 0) > 0 ? TRUE : FALSE;
    }
    if (won == TRUE) {
        start = 0.5f * (100.0f * (1.5f * -(num - 1)));
        M749_VecSetD(&gp->pos, start + 100.0f * (1.5f * lbl_1_bss_8C), 0.0, 220.0);
        lbl_1_bss_8C++;
    }
    else {
        CharModelVoiceFlagSet(gp->charNo, 1);
        M749_VecSetD(&gp->pos, 600.0f + 100.0f * (2.0f * lbl_1_bss_84), 0.0, 0.0);
        lbl_1_bss_84++;
    }
    M749_GPMotion(gp, 0xB00000, TRUE, FALSE, 8.0f);
    fn_1_21D38(gp->marker, HU3D_ATTR_DISPOFF);
    fn_1_22790(&gp->player.chr.model);
}

/* Event 5: winners cheer, the others walk off. */
void fn_1_EE2C(M749_GPLAYER *gp, M749_EVMSG *msg)
{
    M749_STAGE *stage = lbl_1_bss_0;
    s32 num = stage->winnerNum;
    M749_ROSTER *roster = lbl_1_bss_24;
    u8 won;

    if (num != 4) {
        won = fn_1_6B78(stage, gp->playerNo);
        M749_GPResult(gp, won == TRUE, FALSE);
    }
    else {
        M749_GPResult(gp, fn_1_F8F4(roster, 0) > 0, FALSE);
    }
}

M749_CTRL **fn_1_F108(M749_CTRL **owner, s16 del)
{
    M749_CTRL *ctrl;

    if (owner) {
        ctrl = *owner;
        if (ctrl) {
            M749_CTRLDEL(ctrl, 1);
        }
        if (del > 0) {
            fn_1_13F2C(owner);
        }
    }
    return owner;
}

void fn_1_F184(M749_EVDISPATCH *disp, M749_BOUND *bound, s32 key)
{
    M749_PTMFHANDLER *handler = fn_1_13E2C(sizeof(M749_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_110;
        handler->vtbl = lbl_1_data_6AC;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1CB30(disp, (M749_EVHANDLER *)handler, key);
}

M749_PTMFHANDLER *fn_1_F234(M749_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_6AC;
        if (handler) {
            handler->vtbl = lbl_1_data_110;
        }
        if (del > 0) {
            fn_1_13F2C(handler);
        }
    }
    return handler;
}

void fn_1_F2A0(M749_PTMFHANDLER *handler, M749_EVMSG *msg)
{
    M749_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

void fn_1_F2EC(void)
{
    lbl_1_bss_78 = fn_1_5BF0(2);
    lbl_1_bss_7C = fn_1_5BDC(3.5);
    lbl_1_bss_80 = fn_1_5BDC(3.5);
}

/* ---- part 6: the score boxes (F36C-FA10) ---- */

/* The score boxes (0x40; event id 0, vtbl lbl_1_data_6C0; lbl_1_bss_24): a character box and
 * a counter in each corner of the screen. */

M749_ROSTER *lbl_1_bss_24;
/* Not referenced by the code. */
u32 lbl_1_bss_4;
u32 lbl_1_bss_8[2];
u32 lbl_1_bss_28;

void *lbl_1_data_6C0[] = { NULL, NULL, fn_1_F6C8, fn_1_F78C };

#define M749_BOXDEL(box, del) ((void *(*)(M749_SCOREBOX *, s16))(box)->vtbl[2])((box), (del))

M749_ROSTER *fn_1_F36C(M749_ROSTER *roster)
{
    M749_STAGE *stage;
    M749_GPLAYER *gp;
    M749_SCOREBOX **slot;
    M749_SCOREBOX *box;
    M749_SCOREBOX *old;
    float x;
    float y;
    float w;
    float tx;
    s32 i;

    fn_1_1D62C(&roster->base, 0);
    lbl_1_bss_24 = roster->boxes ? roster : NULL;
    roster->base.vtbl = lbl_1_data_6C0;
    __construct_array(roster->boxes, fn_1_F980, fn_1_F904, sizeof(M749_SCOREBOX *), 4);
    stage = lbl_1_bss_0;
    for (i = 0; i < 4; i++) {
        gp = stage->players[i];
        slot = &roster->boxes[i];
        box = fn_1_13E2C(0x2C);
        if (box) {
            box = fn_1_278BC(box, 0x58, 0x30, gp->charNo);
        }
        if (*slot != box) {
            old = *slot;
            if (old) {
                M749_BOXDEL(old, 1);
            }
            *slot = box;
        }
        x = (i % 2) ? 576.0f : 0.0f;
        y = (i / 2) ? 480.0f : 0.0f;
        fn_1_27CEC(*slot, x, y);
        fn_1_280A4(*slot, i);
        box = *slot;
        w = (fn_1_27C7C(box) - 0x58) * 0.5f;
        box = *slot;
        tx = 12.0f + (40.0f + (w + fn_1_27B58(box)));
        roster->timers[i] = MgTimerCreate(2);
        MgTimerParamSet(roster->timers[i], 0, 0, 0);
        box = *slot;
        MgTimerPosSet(roster->timers[i], tx, 8.0f + fn_1_27B50(box));
        MgTimerColorSet(roster->timers[i], 0xFF, 0xD8, 0x15);
        MgScoreBoxDispSet(roster->timers[i]->winGrpId, FALSE);
        roster->timers[i]->winDispF = FALSE;
        roster->scores[i] = 0;
    }
    fn_1_F810(roster);
    return roster;
}

M749_ROSTER *fn_1_F6C8(M749_ROSTER *roster, s16 del)
{
    s32 i;

    if (roster) {
        roster->base.vtbl = lbl_1_data_6C0;
        for (i = 0; i < 4; i++) {
            MgTimerKill(roster->timers[i]);
        }
        __destroy_arr(roster->boxes, fn_1_F904, sizeof(M749_SCOREBOX *), 4);
        if (roster->boxes) {
            lbl_1_bss_24 = NULL;
        }
        fn_1_1D708(&roster->base, 0);
        if (del > 0) {
            fn_1_13F2C(roster);
        }
    }
    return roster;
}

void fn_1_F78C(M749_ROSTER *roster) { }

/* The game starts: shows the boxes and starts the counters. */
void fn_1_F790(M749_ROSTER *roster)
{
    M749_SCOREBOX *box;
    s32 i;

    for (i = 0; i < 4; i++) {
        box = roster->boxes[i];
        fn_1_280E4(box, 1.0f);
        MgTimerModeOnSet(roster->timers[i], 0);
    }
}

/* Hides the boxes and the counters' records. */
void fn_1_F810(M749_ROSTER *roster)
{
    M749_SCOREBOX *box;
    s32 i;

    for (i = 0; i < 4; i++) {
        box = roster->boxes[i];
        fn_1_280E4(box, 0.0f);
        MgTimerRecordDispOff(roster->timers[i]);
    }
}

void fn_1_F88C(M749_ROSTER *roster, s32 no, s32 score)
{
    MgTimerParamSet(roster->timers[no], score, 0, 0);
    roster->scores[no] = score;
}

s32 fn_1_F8F4(M749_ROSTER *roster, s32 no)
{
    return roster->scores[no];
}

M749_SCOREBOX **fn_1_F904(M749_SCOREBOX **owner, s16 del)
{
    M749_SCOREBOX *box;

    if (owner) {
        box = *owner;
        if (box) {
            M749_BOXDEL(box, 1);
        }
        if (del > 0) {
            fn_1_13F2C(owner);
        }
    }
    return owner;
}

void fn_1_F980(M749_SCOREBOX **slot)
{
    fn_1_F9AC(slot, NULL);
}

void fn_1_F9AC(M749_SCOREBOX **slot, M749_SCOREBOX *box)
{
    *slot = box;
}

void *fn_1_F9B4(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_24 = NULL;
        if (del > 0) {
            fn_1_13F2C(obj);
        }
    }
    return obj;
}

/* The game's static initialisers, in target order. */
__declspec(section ".ctors") static void (*const lbl_1_ctors[])(void) = {
    fn_1_3C58, fn_1_62F4, fn_1_8AC0, fn_1_CE18, fn_1_F2EC,
};
