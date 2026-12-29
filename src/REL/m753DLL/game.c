#include "REL/m753DLL.h"
#include "REL/m753DLL_vec.h"
#include "game/mg/score.h"
#include "game/mic.h"

/* m753: an engine REL (see lib.c). The game code below is the minigame itself: two players ride
 * a river on fifteen rafts that tip when something lands on them. Balls fly along the river,
 * bouncing off the rafts; some of them jump across at the players, and a player who is hit by a
 * jumping ball or falls into the water is out, and the round ends then or when the 30-second
 * timer runs out. A host and spectators watch from the bank and a camera director follows the
 * play. It was fourteen files, split at the .ctors static inits, kept here in one C file. Written
 * from the asm, with helpers ported from m752, m735, m726, m761 and other RELs where the code is
 * the same. */


void __construct_array(void *block, void *ctor, void *dtor, u32 size, u32 num);
void __destroy_arr(void *block, void *dtor, u32 size, u32 num);

static inline float M753_AngleWrap(M753_WRAPANGLE *a, float x)
{
    if (x < a->min) {
        return a->max - fmod(a->min - x, a->range);
    }
    else if (x >= a->max) {
        return a->min + fmod(x - a->max, a->range);
    }
    return x;
}

/* An angle that turns from one angle toward another by a fraction of the shorter way. */
static inline float M753_AngleLerp(float from, float to, float rate)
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
static inline float M753_Heading(HuVecF *dir)
{
    return (180.0 * atan2(dir->x, dir->z)) / 3.141592653589793;
}

/* fpclassify as MSL has it: 1 NaN, 2 infinite, 3 zero, 4 normal, 5 subnormal. */
static inline int M753_FpClass(float x)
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

static inline void *M753_VecData(M753_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M753_VecFree(M753_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_1A83C(data);
}

static inline void M753_VecInit(M753_VECTOR *vec)
{
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
}

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M753_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M753_PTMF;

#define M753_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M753_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))
#define M753_SETSTATE(obj, lbl)      \
    {                                \
        M753_PTMF next = lbl;        \
        (obj)->state = next;         \
    }
/* Virtual deleting destructor of a listener (vtable at 0x8). */
#define M753_VDEL(obj, del) ((void *(*)(void *, s16))((M753_LISTENER *)(obj))->vtbl[2])((obj), (del))
/* An absolute value written as a macro: its argument is evaluated again for the result. */
#define M753_ABS(x) ((x) < 0 ? -(x) : (x))

/* A handler that calls a member function on an object (registered with an event dispatcher). */
typedef struct M753_PTMFHANDLER_s {
    void **vtbl; /* 0x00 */
    M753_PTMF ptmf; /* 0x04 */
    void *obj; /* 0x10 */
} M753_PTMFHANDLER;

typedef struct M753_BOUND_s {
    M753_PTMF ptmf;
    void *obj;
} M753_BOUND;

/* Not declared in the actor header: stores the ground normal under the actor in normal. */
BOOL MgActorColNormalSet(MGACTOR *actor, HuVecF *normal);

/* ---- game types ---- */

typedef struct M753_DLNODE_s {
    struct M753_DLNODE_s *prev; /* 0x00 */
    struct M753_DLNODE_s *next; /* 0x04 */
} M753_DLNODE;

typedef struct M753_DLIST_s {
    u32 size; /* 0x00 */
    M753_DLNODE head; /* 0x04 */
} M753_DLIST;

typedef struct M753_FACTORY_s {
    M753_VECTOR anims; /* 0x00: vector<ANIMDATA *> */
    M753_VECTOR spots; /* 0x0C: vector<HuVecF> */
    M753_VECTOR sizes; /* 0x18: vector<float> */
} M753_FACTORY;

typedef struct M753_GPLAYER_s {
    M753_LISTENER listener; /* 0x00 */
    M753_EVRECV recv; /* 0x10 */
    M753_MODEL *model; /* 0x14 */
    s32 timer; /* 0x18 */
    HuVecF pos; /* 0x1C */
    M753_DLIST list; /* 0x28 */
    u8 pad34[4];
    s32 playerNo; /* 0x38 */
    s32 index; /* 0x3C: its side */
    s32 phase; /* 0x40: the step of its walk to the start */
    s32 dir; /* 0x44: the way it is blown away, 1 or -1 */
    s32 trail; /* 0x48: frames of wake left when it falls in */
    u8 pad4C;
    u8 onRafts; /* 0x4D */
    u8 safe; /* 0x4E: the round is over and it is still in */
    u8 pad4F;
    s32 wait; /* 0x50 */
    void *wakes[3]; /* 0x54 */
    s32 wake; /* 0x60 */
    float wakeTime; /* 0x64 */
    M753_PTMF state; /* 0x68 */
    s16 modelId; /* 0x74 */
    s16 charId; /* 0x76 */
    s32 charNo; /* 0x78 */
    s32 unk7C; /* 0x7C */
    u8 pad80[8];
    float rotY; /* 0x88 */
    u8 pad8C[4];
    HuVecF rot; /* 0x90 */
    u8 pad9C[0xC];
    MGPLAYER *mgPlayer; /* 0xA8 */
    struct M753_CTRL_s *ctrl; /* 0xAC */
    s32 motNo; /* 0xB0 */
    M753_VECTOR mots; /* 0xB4: vector<s16> */
} M753_GPLAYER;

typedef struct M753_JSIDE_s {
    MGPLAYER *player; /* 0x00 */
    HuVecF pos; /* 0x04 */
    s32 playerNo; /* 0x10 */
    s32 charNo; /* 0x14 */
    s32 index; /* 0x18 */
    s32 bumps; /* 0x1C: times it bumped the other player */
    s32 unk20; /* 0x20: the coin its computer goes for */
    u8 out; /* 0x24: this side has fallen out */
    u8 bumped; /* 0x25: it bumped the other player often enough to turn away */
    u8 pad26[2];
} M753_JSIDE;

typedef struct M753_JUDGE_s {
    M753_LISTENER listener; /* 0x00 */
    M753_VECTOR players; /* 0x10: vector<M753_GPLAYER *> */
    M753_JSIDE sides[2]; /* 0x1C */
    s32 unk6C; /* 0x6C */
    s32 frame; /* 0x70 */
    s32 unk74; /* 0x74 */
    s32 winners; /* 0x78 */
    u8 over; /* 0x7C: the round is over */
    u8 someoneOut; /* 0x7D */
    u8 pad7E[2];
    M753_PTMF state; /* 0x80 */
} M753_JUDGE;

typedef struct M753_WORLD_s {
    u32 events; /* 0x00: owns the event broadcaster */
    M753_GOBJMAN man; /* 0x04 */
    M753_FACTORY factory; /* 0x34 */
} M753_WORLD;

typedef struct M753_GAME_s {
    M753_MGCORE core; /* 0x000 */
    M753_THREAD thread; /* 0x030 */
    M753_EVRECV recv; /* 0x368 */
    u8 unk36C; /* 0x36C */
    u8 pad36D[3];
    M753_WORLD *world; /* 0x370 */
    s32 winner; /* 0x374: the side that won, or -1 */
} M753_GAME;

typedef struct M753_HOST_s {
    M753_LISTENER listener; /* 0x00 */
    M753_MOTMODEL model; /* 0x10 */
    HuVecF pos; /* 0x20 */
    HuVecF rot; /* 0x2C */
    u32 mot; /* 0x38 */
    float time; /* 0x3C */
    float wait; /* 0x40 */
    void *shadow; /* 0x44 */
    u8 turning; /* 0x48 */
    u8 pad49[3];
    M753_EVDISPATCH disp; /* 0x4C */
    M753_PTMF state; /* 0x54 */
} M753_HOST;

typedef struct M753_VEC2_s {
    HuVecF v[2];
} M753_VEC2;

typedef struct M753_F2_s {
    float v[2];
} M753_F2;

typedef struct M753_VEC3_s {
    HuVecF v[3];
} M753_VEC3;

typedef struct M753_STAGE_s {
    M753_LISTENER listener; /* 0x00 */
    M753_MODEL *model; /* 0x10 */
    M753_VECTOR poss; /* 0x14: vector<HuVecF> */
    M753_VECTOR rots; /* 0x20: vector<HuVecF> */
} M753_STAGE;

typedef struct M753_FAN_s {
    M753_LISTENER listener; /* 0x00 */
    M753_MOTMODEL model; /* 0x10 */
    HuVecF pos; /* 0x20 */
    HuVecF rot; /* 0x2C */
    s32 index; /* 0x38 */
    u32 mot; /* 0x3C */
    u8 unk40[4];
    void *shadow; /* 0x44 */
    float wait; /* 0x48 */
    float time; /* 0x4C */
    u8 turning; /* 0x50 */
    u8 walker; /* 0x51 */
    u8 pad52[2];
    M753_EVDISPATCH disp; /* 0x54 */
    M753_PTMF state; /* 0x5C */
} M753_FAN;

typedef struct M753_FIELD_s {
    M753_LISTENER listener; /* 0x00 */
    M753_EVRECV recv; /* 0x10 */
    M753_MODEL *stage; /* 0x14 */
    M753_MODEL *river; /* 0x18 */
    M753_MODEL *rafts; /* 0x1C */
    M753_MODEL *unk20; /* 0x20 */
    M753_MODEL *col1; /* 0x24 */
    M753_MODEL *col2; /* 0x28 */
    M753_VECTOR basePos; /* 0x2C: vector<HuVecF>, each raft where it rests */
    M753_VECTOR lastPos; /* 0x38: vector<HuVecF>, each raft where it was last frame */
    M753_VECTOR unk44; /* 0x44: vector<HuVecF> */
    M753_VECTOR objs; /* 0x50: vector<HSF_OBJECT *>, the rafts in the scene file */
    M753_PTMF state; /* 0x5C */
} M753_FIELD;

typedef struct M753_SCRCOPY_s {
    M753_LISTENER listener; /* 0x00 */
    M753_HOOKOBJ hook; /* 0x10 */
    GXTexObj tex; /* 0x18 */
    M753_VECTOR buf; /* 0x38: vector<u8> */
    s32 cam; /* 0x44 */
} M753_SCRCOPY;

typedef struct M753_WATER_s {
    M753_LISTENER listener; /* 0x00 */
    M753_MODEL model; /* 0x10 */
    u8 pad12[2];
    M753_SCRCOPY *copy; /* 0x14 */
    ANIMDATA *wave; /* 0x18 */
    ANIMDATA *wave2; /* 0x1C */
    s32 cam; /* 0x20 */
    float scroll; /* 0x24 */
    float scroll2; /* 0x28 */
} M753_WATER;

typedef struct M753_S16X2_s {
    s16 v[2];
} M753_S16X2;

typedef struct M753_EASE_s {
    s32 max; /* 0x00 */
    s32 count; /* 0x04 */
    float cur; /* 0x08 */
    float from; /* 0x0C */
    float to; /* 0x10 */
} M753_EASE;

typedef struct M753_CAMDIR_s {
    M753_LISTENER listener; /* 0x00 */
    M753_EVRECV recv; /* 0x10 */
    M753_CAMERA cam; /* 0x14 */
    M753_CAMERA view; /* 0x38 */
    M753_DEBUGCAM dbg; /* 0x5C */
    s32 unk84; /* 0x84 */
    s32 unk88; /* 0x88 */
    u8 unk8C[4];
    s32 delay; /* 0x90 */
    M753_EASE ease; /* 0x94 */
    M753_CAMQUAT pose0; /* 0xA8: where the move starts */
    M753_CAMQUAT pose1; /* 0xC4: where it ends */
    u8 moving; /* 0xE0 */
    u8 padE1[3];
    M753_PTMF state; /* 0xE4 */
} M753_CAMDIR;

typedef struct M753_CAMQUAT3_s {
    M753_CAMQUAT v[3];
} M753_CAMQUAT3;

typedef struct M753_PADIN_s {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float mag; /* 0x08 */
    u32 btnDown; /* 0x0C */
    u32 btn; /* 0x10 */
} M753_PADIN;

typedef struct M753_CTRL_s {
    void **vtbl; /* 0x00 */
    M753_PADIN in; /* 0x04 */
    u32 unk18; /* 0x18 */
    MGPLAYER *mgPlayer; /* 0x1C */
    struct M753_GPLAYER_s *player; /* 0x20 */
    M753_COMPAD pad; /* 0x24 */
} M753_CTRL;

typedef struct M753_PADCTRL_s {
    M753_CTRL base; /* 0x00 */
    s32 padNo; /* 0x48 */
} M753_PADCTRL;

typedef struct M753_COMCTRL_s {
    M753_CTRL base; /* 0x00 */
    M753_EVRECV recv; /* 0x48 */
    HuVecF stick; /* 0x4C */
    HuVecF home; /* 0x58: where its player started */
    HuVecF wander; /* 0x64: where it wanders to */
    s32 padNo; /* 0x70 */
    s32 side; /* 0x74 */
    u8 unk78[4];
    s32 unk7C; /* 0x7C */
    s32 unk80; /* 0x80 */
    u8 unk84; /* 0x84 */
    u8 wandering; /* 0x85 */
    u8 giveUp; /* 0x86: it stopped watching for balls */
    u8 pad87;
    s32 level; /* 0x88 */
    s32 wait; /* 0x8C */
    s32 target; /* 0x90 */
    s32 unk94[5]; /* 0x94 */
    M753_PTMF state; /* 0xA8 */
} M753_COMCTRL;

typedef struct M753_ITEMINFO_s {
    s32 kind; /* 0x00: 2 while it jumps across the rafts */
    float radius; /* 0x04 */
    float absX; /* 0x08 */
    s32 index; /* 0x0C */
    HuVecF pos; /* 0x10 */
} M753_ITEMINFO;

typedef struct M753_BOX_s {
    float minZ;
    float minX;
    float maxZ;
    float maxX;
} M753_BOX;

typedef struct M753_PLRPARAM_s {
    float height; /* 0x00 */
    float radius; /* 0x04 */
    s32 param; /* 0x08 */
    s32 type; /* 0x0C */
    BOOL (*narrowHook)(MGACTOR *actor, MGACTOR *other); /* 0x10 */
    u32 attr; /* 0x14 */
    s32 correctHookParam; /* 0x18 */
    s32 correctHook; /* 0x1C */
} M753_PLRPARAM;

typedef struct M753_ROUND_s {
    M753_EVRECV recv; /* 0x00 */
    M753_TIMER timer; /* 0x04 */
    u8 unk8; /* 0x08 */
} M753_ROUND;

typedef struct M753_BALL_s {
    M753_LISTENER listener; /* 0x00 */
    M753_MOTMODEL model; /* 0x10 */
    HuVecF pos; /* 0x20 */
    HuVecF rot; /* 0x2C */
    HuVecF tilt; /* 0x38: the rot.x it leans toward */
    HuVecF vel; /* 0x44 */
    float scale; /* 0x50 */
    u32 mot; /* 0x54 */
    float time; /* 0x58 */
    float wait; /* 0x5C */
    float jumpTime; /* 0x60 */
    void *shadow; /* 0x64 */
    s32 index; /* 0x68 */
    u8 active; /* 0x6C */
    u8 pad6D[3];
    s32 side; /* 0x70 */
    s32 rounds; /* 0x74 */
    float speedScale; /* 0x78 */
    s32 odd; /* 0x7C */
    s32 phase; /* 0x80 */
    u8 splashed; /* 0x84 */
    u8 drift; /* 0x85 */
    u8 pad86[2];
    float speed; /* 0x88 */
    float radius; /* 0x8C */
    s32 count; /* 0x90 */
    float jumpWait; /* 0x94 */
    void *sparks[6]; /* 0x98 */
    s32 spark; /* 0xB0 */
    float sparkTime; /* 0xB4 */
    void *trail; /* 0xB8 */
    void *splash; /* 0xBC */
    M753_PTMF state; /* 0xC0 */
    M753_PTMF move; /* 0xCC */
    M753_EVDISPATCH disp; /* 0xD8 */
} M753_BALL;

typedef struct M753_BALLS_s {
    M753_LISTENER listener; /* 0x00 */
    M753_MODEL model; /* 0x10 */
    u8 pad12[2];
    M753_VECTOR balls; /* 0x14: vector<M753_BALL *> */
    M753_VECTOR infos; /* 0x20: vector<M753_ITEMINFO> */
} M753_BALLS;

typedef struct M753_PTMF2_s {
    M753_PTMF v[2];
} M753_PTMF2;

typedef struct M753_MTXOBJ_s {
    M753_LISTENER listener; /* 0x00 */
    M753_HOOKOBJ hook; /* 0x10 */
} M753_MTXOBJ;

typedef struct M753_TRAIL_s {
    HU3D_MODELID id; /* 0x00 */
    ANIMDATA *anim; /* 0x04 */
    HU3D_PARTICLE *particle; /* 0x08 */
    HuVecF pos; /* 0x0C */
    u8 active; /* 0x18 */
    u8 stop; /* 0x19 */
    float strength; /* 0x1C: how opaque the drops get */
} M753_TRAIL;

typedef struct M753_FOUNTAIN_s {
    M753_LISTENER listener; /* 0x00 */
    HU3D_MODELID id; /* 0x10 */
    ANIMDATA *anim; /* 0x14 */
    HU3D_PARTICLE *particle; /* 0x18 */
    HuVecF pos; /* 0x1C */
    HuVecF rot; /* 0x28 */
    HuVecF size; /* 0x34 */
    u8 active; /* 0x40 */
    u8 stop; /* 0x41 */
    s32 kind; /* 0x44 */
} M753_FOUNTAIN;

typedef struct M753_WAKE_s {
    M753_LISTENER listener; /* 0x00 */
    M753_MODEL model; /* 0x10 */
    ANIMDATA *anim; /* 0x14 */
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    u8 active; /* 0x30 */
    float time; /* 0x34 */
    float size; /* 0x38: how opaque it starts */
} M753_WAKE;

typedef struct M753_RINGS_s {
    M753_LISTENER listener; /* 0x00 */
    M753_MODEL model; /* 0x10 */
    ANIMDATA *anim; /* 0x14 */
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
    s32 kind; /* 0x3C */
    float phase[3]; /* 0x40 */
} M753_RINGS;

typedef struct M753_SPARKS_s {
    M753_LISTENER listener; /* 0x00 */
    M753_MODEL model; /* 0x10 */
    ANIMDATA *anim; /* 0x14 */
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    float size; /* 0x30 */
    u8 active; /* 0x34 */
    float time; /* 0x38 */
    float alpha; /* 0x3C */
    u8 enabled; /* 0x40 */
} M753_SPARKS;

typedef struct M753_SPLASH_s {
    HU3D_MODELID id; /* 0x00 */
    ANIMDATA *anim; /* 0x04 */
    HU3D_PARTICLE *particle; /* 0x08 */
    HuVecF pos; /* 0x0C */
    u8 active; /* 0x18 */
    float scale; /* 0x1C: at most 2 */
} M753_SPLASH;

typedef struct M753_SHADOW_s {
    M753_LISTENER listener; /* 0x00 */
    M753_MODEL model; /* 0x10 */
    ANIMDATA *anim; /* 0x14 */
    HuVecF pos; /* 0x18 */
    float size; /* 0x24 */
    float alpha; /* 0x28 */
    u8 zTest; /* 0x2C: drawn behind what is nearer when 1 */
} M753_SHADOW;

typedef struct M753_PIVOT_s {
    u8 op;
    s32 *pivot;
} M753_PIVOT;

/* ---- prototypes ---- */
M753_GAME *fn_1_0(M753_GAME *game);
M753_GAME *fn_1_11C(M753_GAME *game, s16 del);
void fn_1_204(M753_GAME *game);
void fn_1_2AC(M753_GAME *game);
void fn_1_2E8(M753_GAME *game);
u8 fn_1_5D8(M753_GAME *game);
void fn_1_678(M753_GAME *game);
void fn_1_74C(M753_GAME *game);
void fn_1_750(M753_GAME *game, M753_EVMSG *msg);
M753_WORLD **fn_1_770(M753_WORLD **owner, s16 del);
float fn_1_7FC(float sec);
void fn_1_824(void);
void fn_1_9CC(M753_THREAD *th);
M753_GAME *fn_1_9D4(M753_THREAD *th, s16 del);
void fn_1_9DC(M753_EVRECV *recv, M753_EVMSG *msg);
M753_GAME *fn_1_9E4(M753_EVRECV *recv, s16 del);
float fn_1_9EC(float from, float to, float rate);
float fn_1_AF0(HuVecF *dir);
M753_HOST *fn_1_B48(M753_HOST *host, HuVecF *pos, HuVecF *rot);
void fn_1_E74(M753_HOST *host, u32 mot, u8 loop, float start, float shift);
M753_HOST *fn_1_F00(M753_HOST *host, s16 del);
void fn_1_F7C(M753_HOST *host);
void fn_1_1224(M753_HOST *host);
void fn_1_1228(M753_HOST *host);
void fn_1_1370(M753_HOST *host);
void fn_1_1460(M753_HOST *host);
void fn_1_156C(M753_HOST *host);
void fn_1_1720(M753_HOST *host, M753_EVMSG *msg);
void fn_1_17F0(M753_EVDISPATCH *disp, M753_BOUND *bound, s32 key);
M753_EVRECV *fn_1_18A0(M753_EVRECV *recv, s16 del);
M753_PTMFHANDLER *fn_1_18F8(M753_PTMFHANDLER *in, s16 del);
void fn_1_1964(M753_PTMFHANDLER *handler, M753_EVMSG *msg);
void fn_1_19B0(void);
M753_JUDGE *fn_1_1B04(M753_JUDGE *judge);
M753_VECTOR *fn_1_1C0C(M753_VECTOR *vec, s16 del);
M753_VECTOR *fn_1_1CA0(M753_VECTOR *vec, s16 del);
M753_JUDGE *fn_1_1D2C(M753_JUDGE *judge, s16 del);
void fn_1_1E08(M753_JUDGE *judge);
void fn_1_1E44(M753_JUDGE *judge);
M753_VECTOR *fn_1_1FC4(M753_VECTOR *vec, s16 del);
M753_VECTOR *fn_1_2058(M753_VECTOR *vec, s16 del);
void fn_1_20E4(M753_JUDGE *judge);
M753_GPLAYER *fn_1_21C0(M753_JUDGE *judge, s32 slot);
void fn_1_2204(M753_JUDGE *judge);
void fn_1_2208(M753_JUDGE *judge);
void fn_1_220C(M753_JUDGE *judge);
M753_VECTOR *fn_1_2210(M753_VECTOR *vec, s16 del);
void **fn_1_2294(M753_VECTOR *vec, u32 i);
void fn_1_26C4(void);
void *fn_1_2818(void *obj, s16 del);
float fn_1_2874(float from, float to, float rate);
float fn_1_2978(HuVecF *dir);
M753_STAGE *fn_1_29D0(M753_STAGE *stage);
M753_VECTOR *fn_1_2DAC(M753_VECTOR *vec, s16 del);
M753_VECTOR *fn_1_2E0C(M753_VECTOR *vec, s16 del);
M753_STAGE *fn_1_2E64(M753_STAGE *stage, s16 del);
void fn_1_2F28(M753_STAGE *stage);
HuVecF fn_1_2F2C(M753_STAGE *stage, s32 i);
HuVecF fn_1_2F70(M753_STAGE *stage, s32 i);
M753_FAN *fn_1_2FB4(M753_FAN *fan, M753_MODEL *src, s32 index, HuVecF *pos, HuVecF *rot, u8 walker);
void fn_1_3348(M753_FAN *fan, u32 mot, u8 loop, float start, float shift);
M753_FAN *fn_1_33D4(M753_FAN *fan, s16 del);
void fn_1_3450(M753_FAN *fan);
void fn_1_3680(M753_FAN *fan);
void fn_1_3684(M753_FAN *fan);
void fn_1_37C4(M753_FAN *fan);
void fn_1_38EC(M753_FAN *fan);
void fn_1_39F8(M753_FAN *fan);
void fn_1_3C04(M753_FAN *fan, M753_EVMSG *msg);
void *fn_1_3CFC(void *obj, s16 del);
void fn_1_3D58(M753_EVDISPATCH *disp, M753_BOUND *bound, s32 key);
void fn_1_3E08(M753_PTMFHANDLER *handler, M753_EVMSG *msg);
M753_PTMFHANDLER *fn_1_4490(M753_PTMFHANDLER *in, s16 del);
void fn_1_4558(void);
void ObjectSetup(void);
void fn_1_4704(void);
ANIMDATA *fn_1_4784(u32 dataNum);
M753_FIELD *fn_1_47C8(M753_FIELD *field);
M753_VECTOR *fn_1_4CB8(M753_VECTOR *vec, s16 del);
M753_VECTOR *fn_1_4D4C(M753_VECTOR *vec, s16 del);
M753_FIELD *fn_1_4DD8(M753_FIELD *field, s16 del);
void fn_1_4F3C(M753_FIELD *field);
void fn_1_4F94(M753_FIELD *field);
void fn_1_4F98(M753_FIELD *field);
void fn_1_4F9C(M753_FIELD *field);
void fn_1_513C(M753_FIELD *field);
void fn_1_5140(M753_FIELD *field, M753_EVMSG *msg);
void fn_1_5194(M753_FIELD *field);
BOOL fn_1_531C(M753_FIELD *field, HuVecF *pos, float radius, HuVecF *out, u8 land);
void fn_1_577C(M753_FIELD *field);
void fn_1_5844(M753_FIELD *field);
M753_SCRCOPY *fn_1_591C(M753_SCRCOPY *copy, s32 cam);
M753_VECTOR *fn_1_5A84(M753_VECTOR *vec, s16 del);
M753_VECTOR *fn_1_5B18(M753_VECTOR *vec, s16 del);
M753_SCRCOPY *fn_1_5BA4(M753_SCRCOPY *copy, s16 del);
void fn_1_5D00(M753_SCRCOPY *copy);
void fn_1_5D04(M753_SCRCOPY *copy, Mtx view);
M753_WATER *fn_1_5E1C(M753_WATER *water, s32 cam);
M753_MODEL *fn_1_60B4(M753_MODEL *model, s16 del);
M753_WATER *fn_1_6114(M753_WATER *water, s16 del);
void fn_1_619C(void *unused, s16 modelId, float r, float g, float b);
void fn_1_62B8(M753_WATER *water);
void fn_1_634C(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *mat);
void fn_1_638C(M753_WATER *water, HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *mat);
M753_VECTOR *fn_1_6774(M753_VECTOR *vec, s16 del);
void fn_1_67F8(M753_VECTOR *vec, u32 num, u8 *value);
void fn_1_68F0(void);
void fn_1_6A44(M753_EVRECV *recv, M753_EVMSG *msg);
M753_FIELD *fn_1_6A4C(M753_EVRECV *recv, s16 del);
void *fn_1_6A54(M753_HOOKOBJ *hook, s16 del);
void fn_1_6A5C(M753_HOOKOBJ *hook, Mtx view);
M753_SCRCOPY *fn_1_6A64(M753_HOOKOBJ *hook, s16 del);
void *fn_1_6A6C(void *obj, s16 del);
void *fn_1_6AC8(M753_SCRCOPY *obj, s16 del);
ANIMDATA *fn_1_6B48(u32 dataNum);
M753_CAMDIR *fn_1_6B94(M753_CAMDIR *dir);
M753_CAMDIR *fn_1_6DE0(M753_CAMDIR *dir, s16 del);
void fn_1_6E78(M753_CAMDIR *dir);
void fn_1_6ED4(M753_CAMDIR *dir);
void fn_1_6ED8(M753_CAMDIR *dir);
void fn_1_6EDC(M753_CAMDIR *dir);
void fn_1_6FA4(M753_CAMDIR *dir, const M753_CAMQUAT *target, float sec);
void fn_1_7054(M753_CAMDIR *dir, s32 no, float sec);
BOOL fn_1_7124(M753_CAMDIR *dir);
void fn_1_7144(M753_CAMDIR *dir);
void fn_1_7280(M753_CAMDIR *dir);
void fn_1_7284(M753_CAMDIR *dir);
void fn_1_7310(M753_CAMDIR *dir, M753_EVMSG *msg);
float fn_1_7454(M753_CAMDIR *dir, HuVecF *pos);
void *fn_1_74C8(void *obj, s16 del);
float fn_1_7524(M753_EASE *ease);
void fn_1_7604(M753_EASE *ease, float to, s32 num);
void fn_1_7648(M753_EASE *ease, float from, float to, s32 num);
void fn_1_767C(void);
void fn_1_77D0(M753_EVRECV *recv, M753_EVMSG *msg);
M753_CAMDIR *fn_1_77D8(M753_EVRECV *recv, s16 del);
void fn_1_77E0(M753_CTRL *ctrl);
M753_PADCTRL *fn_1_7850(M753_PADCTRL *ctrl, struct M753_GPLAYER_s *player);
void fn_1_78EC(M753_PADCTRL *ctrl, M753_PADIN *input);
M753_COMCTRL *fn_1_7B50(M753_COMCTRL *com, struct M753_GPLAYER_s *player, s32 side, s32 level);
void fn_1_7CD8(M753_COMCTRL *com);
void fn_1_7D00(M753_COMCTRL *com);
void fn_1_7D2C(M753_COMCTRL *com);
void fn_1_7DC0(M753_COMCTRL *com);
void fn_1_7DC4(M753_COMCTRL *com);
void fn_1_7E90(M753_COMCTRL *com);
void fn_1_7E94(M753_COMCTRL *com);
void fn_1_7E98(M753_COMCTRL *com);
void fn_1_7E9C(M753_COMCTRL *com, M753_EVMSG *msg);
void fn_1_7FF8(M753_COMCTRL *com);
s32 fn_1_89BC(M753_COMCTRL *com, HuVecF *vel);
M753_COMCTRL *fn_1_8B4C(M753_COMCTRL *com, s16 del);
M753_CTRL *fn_1_8BE0(M753_CTRL *ctrl, s16 del);
void fn_1_8C44(M753_CTRL *ctrl);
M753_PADCTRL *fn_1_8C48(M753_PADCTRL *ctrl, s16 del);
void fn_1_8CC0(void);
void fn_1_8E44(M753_EVRECV *recv, M753_EVMSG *msg);
M753_COMCTRL *fn_1_8E4C(M753_EVRECV *recv, s16 del);
ANIMDATA *fn_1_8E54(u32 dataNum);
M753_FACTORY *fn_1_8E98(M753_FACTORY *factory);
M753_VECTOR *fn_1_9044(M753_VECTOR *vec, s16 del);
M753_VECTOR *fn_1_90D8(M753_VECTOR *vec, s16 del);
M753_VECTOR *fn_1_9164(M753_VECTOR *vec, s16 del);
M753_VECTOR *fn_1_91F8(M753_VECTOR *vec, s16 del);
M753_FACTORY *fn_1_9284(M753_FACTORY *factory, s16 del);
void fn_1_9390(M753_FACTORY *factory);
void fn_1_93D4(M753_FACTORY *factory);
void fn_1_947C(M753_FACTORY *factory);
void fn_1_94F4(M753_FACTORY *factory);
void fn_1_95D0(M753_FACTORY *factory);
void fn_1_9614(M753_FACTORY *factory);
HuVecF fn_1_993C(M753_FACTORY *factory, s32 i);
float fn_1_9980(M753_FACTORY *factory, s32 i);
s32 fn_1_99BC(M753_FACTORY *factory);
void fn_1_99D8(void);
void *fn_1_9B2C(void *obj, s16 del);
M753_GPLAYER *fn_1_9B88(M753_GPLAYER *player, s32 index, s32 playerNo);
M753_GPLAYER *fn_1_A084(M753_GPLAYER *player, s16 del);
struct M753_CTRL_s *fn_1_A260(M753_GPLAYER *player, s32 playerNo);
void fn_1_A32C(M753_GPLAYER *player, HuVecF *pos);
void fn_1_A474(M753_GPLAYER *player);
void fn_1_A598(M753_GPLAYER *player, s32 no, u8 mode, u8 once, float shift);
void fn_1_A684(M753_GPLAYER *player, u32 dataNum);
void fn_1_A6F8(M753_GPLAYER *player, M753_EVMSG *msg);
void fn_1_AB68(M753_GPLAYER *player);
void fn_1_AF6C(M753_GPLAYER *player);
void fn_1_AF70(M753_GPLAYER *player);
void fn_1_B0F4(M753_GPLAYER *player);
void fn_1_B25C(M753_GPLAYER *player);
void fn_1_B424(M753_GPLAYER *player);
void fn_1_B448(M753_GPLAYER *player);
u8 fn_1_BAB4(M753_GPLAYER *player, HuVecF *pos);
BOOL fn_1_BD7C(MGACTOR *actor, MGACTOR *other);
void fn_1_BDF0(M753_GPLAYER *player);
M753_VECTOR *fn_1_BE74(M753_VECTOR *vec, s16 del);
M753_VECTOR *fn_1_BF08(M753_VECTOR *vec, s16 del);
M753_VECTOR *fn_1_BF94(M753_VECTOR *vec, s16 del);
s16 *fn_1_C018(M753_VECTOR *vec, u32 i);
void fn_1_C090(M753_VECTOR *vec, s16 *pos, s32 num, s16 *value);
M753_LISTENER **fn_1_C440(M753_LISTENER **ptr, s16 del);
M753_DLIST *fn_1_C4BC(M753_DLIST *list, s16 del);
M753_DLIST *fn_1_C554(M753_DLIST *list, s16 del);
M753_MODEL **fn_1_C5E4(M753_MODEL **slot, s16 del);
M753_DLIST *fn_1_C660(M753_DLIST *list, s16 del);
M753_DLNODE **fn_1_C6E8(M753_DLNODE **result, M753_DLIST *list, M753_DLNODE **first, M753_DLNODE **last);
M753_DLIST *fn_1_C7C4(M753_DLIST *list);
void fn_1_C7F8(void);
void fn_1_CB90(M753_GPLAYER *player);
void fn_1_CB94(M753_EVRECV *recv, M753_EVMSG *msg);
M753_GPLAYER *fn_1_CB9C(M753_EVRECV *recv, s16 del);
ANIMDATA *fn_1_CBA4(u32 dataNum);
M753_ROUND *fn_1_CBE8(M753_ROUND *round);
M753_ROUND *fn_1_CC98(M753_ROUND *round, s16 del);
u8 fn_1_CD24(M753_ROUND *round);
void fn_1_CD50(M753_ROUND *round, M753_EVMSG *msg);
void *fn_1_CDC0(void *obj, s16 del);
void fn_1_CE1C(void);
float fn_1_CF70(float from, float to, float rate);
float fn_1_D074(HuVecF *dir);
M753_BALLS *fn_1_D0CC(M753_BALLS *keeper);
M753_VECTOR *fn_1_D498(M753_VECTOR *vec, s16 del);
M753_VECTOR *fn_1_D4F8(M753_VECTOR *vec, s16 del);
M753_VECTOR *fn_1_D550(M753_VECTOR *vec, s16 del);
M753_VECTOR *fn_1_D5E4(M753_VECTOR *vec, s16 del);
M753_BALLS *fn_1_D670(M753_BALLS *keeper, s16 del);
void fn_1_D790(M753_BALLS *keeper);
void fn_1_D794(M753_BALLS *keeper, s32 i, M753_ITEMINFO *src);
M753_ITEMINFO fn_1_D804(M753_BALLS *keeper, s32 i);
HuVecF fn_1_D868(M753_BALLS *keeper, s32 i);
void fn_1_D8D4(M753_BALLS *keeper, s32 i);
void fn_1_DC60(M753_BALLS *keeper, s32 i);
u8 fn_1_DF5C(M753_BALLS *keeper, M753_GPLAYER *player, M753_ITEMINFO *hit);
u8 fn_1_E0E8(M753_BALLS *keeper, M753_BALL *ball, M753_GPLAYER *player);
M753_BALL *fn_1_E420(M753_BALL *ball, M753_MODEL *src, s32 index, s32 side, s32 odd);
u8 fn_1_E964(M753_BALL *ball);
void fn_1_EC28(M753_BALL *ball, u32 mot, u8 loop);
M753_BALL *fn_1_ECBC(M753_BALL *ball, s16 del);
void fn_1_ED8C(M753_BALL *ball);
void fn_1_EF94(M753_BALL *ball);
u8 fn_1_EF98(M753_BALL *ball);
void fn_1_F04C(M753_BALL *ball, s32 side);
void fn_1_F3E4(M753_BALL *ball);
void fn_1_F430(M753_BALL *ball);
void fn_1_F508(M753_BALL *ball);
void fn_1_FEAC(M753_BALL *ball);
void fn_1_FFBC(M753_BALL *ball);
void fn_1_10340(M753_BALL *ball);
void fn_1_1079C(M753_BALL *ball);
void fn_1_107EC(M753_BALL *ball);
void fn_1_10904(M753_BALL *ball, HuVecF *pos, HuVecF *rot, float scale);
void fn_1_10A90(M753_VECTOR *vec, M753_ITEMINFO *pos, s32 num, M753_ITEMINFO *value);
void *fn_1_11144(M753_VECTOR *vec, s16 del);
M753_PTMFHANDLER *fn_1_111D0(M753_PTMFHANDLER *in, s16 del);
void fn_1_1123C(M753_VECTOR *vec);
void fn_1_11298(void);
void *fn_1_113EC(void *obj, s16 del);
void fn_1_11448(M753_EVDISPATCH *disp, M753_BOUND *bound, s32 key);
void fn_1_114F8(M753_PTMFHANDLER *handler, M753_EVMSG *msg);
M753_MTXOBJ *fn_1_11544(M753_MTXOBJ *obj);
M753_MTXOBJ *fn_1_115C8(M753_MTXOBJ *obj, s16 del);
void fn_1_1166C(M753_MTXOBJ *obj);
void fn_1_11670(M753_HOOKOBJ *hook, Mtx mtx);
void fn_1_1169C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M753_TRAIL *fn_1_116E0(M753_TRAIL *trail, s32 unused);
M753_TRAIL *fn_1_11890(M753_TRAIL *trail, s16 del);
void fn_1_118F0(M753_TRAIL *trail, HU3D_PARTICLE_DATA *data);
void fn_1_11AA0(M753_TRAIL *trail, Mtx mtx);
void fn_1_11E24(M753_TRAIL *trail, HuVecF *pos, float strength);
void fn_1_11E98(M753_TRAIL *trail, HuVecF *pos);
void fn_1_120A0(M753_TRAIL *trail);
void fn_1_120AC(M753_TRAIL *trail, s32 camBit);
void fn_1_120E8(M753_TRAIL *trail, float strength);
void fn_1_120F0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M753_FOUNTAIN *fn_1_12134(M753_FOUNTAIN *obj, s32 kind, HuVecF *pos, HuVecF *size, HuVecF *rot);
M753_FOUNTAIN *fn_1_12348(M753_FOUNTAIN *obj, s16 del);
void fn_1_123C0(M753_FOUNTAIN *obj);
void fn_1_123C4(M753_FOUNTAIN *obj, HU3D_PARTICLE_DATA *data);
void fn_1_125B4(M753_FOUNTAIN *obj, Mtx mtx);
void fn_1_12950(M753_FOUNTAIN *obj, HuVecF *pos);
void fn_1_12BA4(M753_FOUNTAIN *obj);
void fn_1_12BB0(M753_FOUNTAIN *obj, s32 camBit);
void fn_1_12BEC(HU3D_MODEL *model, Mtx mtx);
M753_WAKE *fn_1_12C24(M753_WAKE *wake, s32 unused);
M753_WAKE *fn_1_12CF8(M753_WAKE *wake, s16 del);
void fn_1_12D80(M753_WAKE *wake, HuVecF *pos, HuVecF *rot, float size);
void fn_1_12DD8(M753_WAKE *wake, s32 camBit);
void fn_1_12E10(M753_WAKE *wake);
void fn_1_12E6C(M753_WAKE *wake, Mtx mtx);
void fn_1_13364(HU3D_MODEL *model, Mtx mtx);
M753_RINGS *fn_1_1339C(M753_RINGS *rings, s32 kind, HuVecF *pos, HuVecF *rot, HuVecF *scale);
M753_RINGS *fn_1_134FC(M753_RINGS *rings, s16 del);
void fn_1_13584(M753_RINGS *rings);
void fn_1_13610(M753_RINGS *rings);
void fn_1_1367C(M753_RINGS *rings);
void fn_1_136E8(M753_RINGS *rings, Mtx mtx);
void fn_1_13BA4(HU3D_MODEL *model, Mtx mtx);
M753_SPARKS *fn_1_13BDC(M753_SPARKS *sparks);
M753_SPARKS *fn_1_13CC8(M753_SPARKS *sparks, s16 del);
void fn_1_13D50(M753_SPARKS *sparks, HuVecF *pos, HuVecF *rot, float alpha);
void fn_1_13DB4(M753_SPARKS *sparks, s32 camBit);
void fn_1_13DEC(M753_SPARKS *sparks, float size);
void fn_1_13DF4(M753_SPARKS *sparks);
void fn_1_13E00(M753_SPARKS *sparks, float alpha);
void fn_1_13E08(M753_SPARKS *sparks);
void fn_1_13E64(M753_SPARKS *sparks, Mtx mtx);
void fn_1_14344(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M753_SPLASH *fn_1_14388(M753_SPLASH *splash);
M753_SPLASH *fn_1_14530(M753_SPLASH *splash, s16 del);
void fn_1_14590(M753_SPLASH *splash, HU3D_PARTICLE_DATA *data);
void fn_1_1475C(M753_SPLASH *splash, Mtx mtx);
void fn_1_14968(M753_SPLASH *splash, HuVecF *pos, float scale);
void fn_1_14BC4(HU3D_MODEL *model, Mtx mtx);
M753_SHADOW *fn_1_14BFC(M753_SHADOW *shadow, s32 camBit, float size, s32 layer);
M753_SHADOW *fn_1_14D24(M753_SHADOW *shadow, s16 del);
void fn_1_14DAC(M753_SHADOW *shadow, HuVecF *pos);
void fn_1_14DC8(M753_SHADOW *shadow, s32 camBit);
void fn_1_14E00(M753_SHADOW *shadow, float alpha);
void fn_1_14E08(M753_SHADOW *shadow, s32 layer);
void fn_1_14E40(M753_SHADOW *shadow, u8 zTest);
void fn_1_14E48(M753_SHADOW *shadow);
void fn_1_14E4C(M753_SHADOW *shadow, u8 hide);
void fn_1_14EA0(M753_SHADOW *shadow, float size);
void fn_1_14EA8(M753_SHADOW *shadow, Mtx mtx);
void fn_1_152B0(void);
void fn_1_15404(M753_HOOKOBJ *hook, Mtx mtx);
void fn_1_1540C(M753_HOOKOBJ *hook, s16 del);
void fn_1_15414(s32 *order, s32 num);
void fn_1_154C8(s32 *out);
void fn_1_155A4(s32 *out);
void fn_1_15680(s32 *out);
void fn_1_1575C(s32 *order);
void fn_1_15818(s32 *first, s32 *last);
void fn_1_15A7C(s32 *a, s32 *b, s32 *c);
s32 *fn_1_15B6C(s32 *first, s32 *last, M753_PIVOT *pred);
s32 *fn_1_15E98(s32 *first, s32 *last, M753_PIVOT *pred);
void fn_1_16280(s32 *first, s32 *last);
/* ---- shared types (filled in as the files are written) ---- */



/* The factory (0x24; lbl_1_bss_28): makes the game's objects, and keeps the sprites they share,
 * the two places where the players start and how far apart each pair stands. */

/* A player (0xC0; event id 1): a minigame actor that runs on the rafts. */

/* A side as the judge keeps it (0x28). */

/* The judge (0x8C; lbl_1_bss_1C): the two sides and how the round stands. */

extern M753_JUDGE *lbl_1_bss_1C;
extern M753_FACTORY *lbl_1_bss_28;
/* ==== File 1 (0x0-0x9C4): the minigame and its script ==== */


/* The minigame: a core with a thread that runs its script and an event receiver. */

extern void *lbl_1_data_54[];
extern char lbl_1_data_28[];
extern struct M753_ROUND_s *lbl_1_bss_24;
extern s32 lbl_1_bss_8;

static const float lbl_1_rodata_20 = 1.2f;

M753_GAME *fn_1_0(M753_GAME *game)
{
    M753_WORLD *world;
    M753_WORLD *made;

    fn_1_26FC8(&game->core);
    fn_1_2C458(&game->thread, 0x8000);
    fn_1_1EA18(&game->recv);
    game->core.vtbl = lbl_1_data_54;
    game->thread.vtbl = lbl_1_data_54 + 6;
    game->recv.vtbl = lbl_1_data_54 + 10;
    game->unk36C = 0;
    world = fn_1_1A73C(sizeof(M753_WORLD));
    if (world) {
        made = world;
        fn_1_1E2EC(made);
        fn_1_24094(&made->man);
        fn_1_8E98(&made->factory);
        world = made;
    }
    game->world = world;
    game->winner = -1;
    fn_1_1EB20(&game->recv, 0);
    fn_1_167A0(1, 0x30, 0x50, 1.2f);
    fn_1_16770(0x68, 0x7F, 6000.0f, 1.0f);
    return game;
}

M753_GAME *fn_1_11C(M753_GAME *game, s16 del)
{
    M753_WORLD *world;

    if (game) {
        game->core.vtbl = lbl_1_data_54;
        game->thread.vtbl = lbl_1_data_54 + 6;
        game->recv.vtbl = lbl_1_data_54 + 10;
        if (&game->world) {
            world = game->world;
            if (world) {
                fn_1_9284(&world->factory, -1);
                fn_1_241A4(&world->man, -1);
                fn_1_1E3C0(world, -1);
                fn_1_1A83C(world);
            }
        }
        fn_1_1EA34(&game->recv, 0);
        fn_1_2C4D4(&game->thread, 0);
        fn_1_2704C(&game->core, 0);
        if (del > 0) {
            fn_1_1A83C(game);
        }
    }
    return game;
}

/* Sets up the game: the objects the factory makes, then the judge. */
void fn_1_204(M753_GAME *game)
{
    M753_FACTORY *factory;
    M753_JUDGE *judge;

    fn_1_2B7B8(OSGetTick());
    factory = lbl_1_bss_28;
    fn_1_9390(factory);
    fn_1_93D4(factory);
    fn_1_947C(factory);
    fn_1_94F4(factory);
    fn_1_95D0(factory);
    fn_1_9614(factory);
    judge = fn_1_1A73C(sizeof(M753_JUDGE));
    if (judge) {
        judge = fn_1_1B04(judge);
    }
}

/* Each frame: wakes the script and runs the objects. */
void fn_1_2AC(M753_GAME *game)
{
    fn_1_2C580(&game->thread, 0);
    fn_1_1E4C4();
    fn_1_24658();
    MgActorExec();
}

/* The script: the start, the round until a side is out or time is up, the winner and the end. */
void fn_1_2E8(M753_GAME *game)
{
    M753_JUDGE *judge = lbl_1_bss_1C;
    s32 se;
    s32 i;
    s32 j;
    s32 stream;
    s32 k;

    se = fn_1_16720(0x68B);
    fn_1_278E4();
    while (WipeStatGet()) {
        fn_1_2C604(&game->thread, 0);
    }
    fn_1_1EE38(0, 0, 0.0f);
    for (i = 0; i < fn_1_810(2.0); i++) {
        fn_1_2C604(&game->thread, 0);
    }
    fn_1_1EE38(0, 2, 0.0f);
    for (j = 0; j < fn_1_7FC(2.0f); j++) {
        fn_1_2C604(&game->thread, 0);
    }
    fn_1_1EE38(0, 1, 0.0f);
    fn_1_1EE38(0, 3, 0.0f);
    fn_1_27548();
    stream = HuAudBGMPlay(0x3A);
    while (!fn_1_27608()) {
        fn_1_2C604(&game->thread, 0);
    }
    fn_1_1EE38(0, 4, 0.0f);
    while (!fn_1_5D8(game)) {
        fn_1_2C604(&game->thread, 0);
    }
    fn_1_1EE38(0, 8, 0.0f);
    HuAudSStreamFadeOut(stream, 1000);
    fn_1_275A8();
    while (!fn_1_27608()) {
        fn_1_2C604(&game->thread, 0);
    }
    fn_1_27964(game ? &game->thread : NULL);
    fn_1_1EE38(0, 9, 0.0f);
    fn_1_279C4(game ? &game->thread : NULL);
    fn_1_678(game);
    fn_1_1EB74(0, 10, (s32)&game->winner, 0.0f);
    if (judge->winners == 1) {
        HuAudJinglePlay(0x68);
    }
    else {
        HuAudJinglePlay(0x6A);
    }
    fn_1_27684();
    for (k = 0; k < lbl_1_bss_8; k++) {
        fn_1_2C604(&game->thread, 0);
    }
    fn_1_16748(se);
    fn_1_2793C();
    while (TRUE) {
        fn_1_2C604(&game->thread, -1);
    }
}

/* The round ends when a side is out or the timer has run out. */
u8 fn_1_5D8(M753_GAME *game)
{
    M753_JUDGE *judge = lbl_1_bss_1C;
    struct M753_ROUND_s *round = lbl_1_bss_24;
    u8 done = FALSE;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (judge->sides[i].out) {
            done = TRUE;
        }
    }
    if (done) {
        return TRUE;
    }
    return fn_1_CD24(round);
}

/* Picks the winner: the side still in, if only one is. */
void fn_1_678(M753_GAME *game)
{
    s32 left = 0;
    M753_JUDGE *judge = lbl_1_bss_1C;
    s32 i;
    M753_JSIDE *side;

    for (i = 0; i < 2; i++) {
        if (!judge->sides[i].out) {
            left++;
        }
    }
    if (left != 2) {
        printf(lbl_1_data_28);
        for (i = 0; i < 2; i++) {
            side = &judge->sides[i];
            if (!side->out) {
                fn_1_27460(side->playerNo);
                game->winner = i;
                judge->winners++;
                break;
            }
        }
    }
}

void fn_1_74C(M753_GAME *game) { }

void fn_1_750(M753_GAME *game, M753_EVMSG *msg)
{
    switch (msg->p1) {
        case 3:
        case 8:
        default:
            break;
    }
}

M753_WORLD **fn_1_770(M753_WORLD **owner, s16 del)
{
    M753_WORLD *world;

    if (owner) {
        world = *owner;
        if (world) {
            fn_1_9284(&world->factory, -1);
            fn_1_241A4(&world->man, -1);
            fn_1_1E3C0(world, -1);
            fn_1_1A83C(world);
        }
        if (del > 0) {
            fn_1_1A83C(owner);
        }
    }
    return owner;
}

/* Seconds to frames. */
float fn_1_7FC(float sec)
{
    return 60.0f * sec;
}

double fn_1_810(double sec)
{
    return 60.0 * sec;
}

s32 lbl_1_bss_0;
s32 lbl_1_bss_4;
s32 lbl_1_bss_8;
float lbl_1_bss_C;
float lbl_1_bss_10;
float lbl_1_bss_14;
float lbl_1_bss_18;
HuVecF lbl_1_data_0[2] = { { 0.0f, 500.0f, -200.0f }, { 0.0f, 500.0f, 200.0f } };
float lbl_1_data_18[4] = { 500.0f, 700.0f, 1000.0f, 1500.0f };

void fn_1_824(void)
{
    lbl_1_bss_0 = fn_1_9C4(2);
    lbl_1_bss_4 = 210;
    lbl_1_bss_8 = 210;
    lbl_1_bss_C = 0.27240694f;
    lbl_1_bss_10 = 60.000004f;
    lbl_1_bss_14 = -1000.0f;
    lbl_1_bss_18 = 300.0f;
    lbl_1_data_0[0].x = 0.0f;
    lbl_1_data_0[0].y = 500.0f;
    lbl_1_data_0[0].z = -200.0f;
    lbl_1_data_0[1].x = 0.0f;
    lbl_1_data_0[1].y = 500.0f;
    lbl_1_data_0[1].z = 200.0f;
    lbl_1_data_18[0] = 500.0f;
    lbl_1_data_18[1] = 700.0f;
    lbl_1_data_18[2] = 1000.0f;
    lbl_1_data_18[3] = 1500.0f;
}

s32 fn_1_9C4(s32 sec)
{
    return sec * 60;
}

#ifdef __MWERKS__
asm void fn_1_9CC(M753_THREAD *th)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_2E8
}

asm M753_GAME *fn_1_9D4(M753_THREAD *th, s16 del)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_11C
}

asm void fn_1_9DC(M753_EVRECV *recv, M753_EVMSG *msg)
{
    nofralloc
    subi r3, r3, 0x368
    b fn_1_750
}

asm M753_GAME *fn_1_9E4(M753_EVRECV *recv, s16 del)
{
    nofralloc
    subi r3, r3, 0x368
    b fn_1_11C
}
#else
void fn_1_9CC(M753_THREAD *th)
{
    fn_1_2E8((M753_GAME *)((u8 *)th - 0x30));
}

M753_GAME *fn_1_9D4(M753_THREAD *th, s16 del)
{
    return fn_1_11C((M753_GAME *)((u8 *)th - 0x30), del);
}

void fn_1_9DC(M753_EVRECV *recv, M753_EVMSG *msg)
{
    fn_1_750((M753_GAME *)((u8 *)recv - 0x368), msg);
}

M753_GAME *fn_1_9E4(M753_EVRECV *recv, s16 del)
{
    return fn_1_11C((M753_GAME *)((u8 *)recv - 0x368), del);
}
#endif

/* "Both still in: this should not be reached" (Shift-JIS). */
char lbl_1_data_28[] = "\x82\x51\x90\x6C\x82\xC6\x82\xE0\x8E\x63\x82\xC1\x82\xC4\x82\xA2\x82\xE9\x8F\xEA\x8D\x87\x82\xCD\x82\xB1\x82\xB1\x82\xCD\x92\xCA\x82\xE7\x82\xC8\x82\xA2\x82\xCD\x82\xB8\x0A";
void *lbl_1_data_54[16] = { NULL, NULL, fn_1_11C, fn_1_204, fn_1_2AC, fn_1_74C, NULL, NULL, fn_1_9D4, fn_1_9CC, NULL, NULL, fn_1_9E4, fn_1_9DC, fn_1_750, fn_1_2E8 };
/* ==== File 2 (0x9C4-0x1B04): the host beside the stage ==== */

float fn_1_9EC(float from, float to, float rate)
{
    return M753_AngleLerp(from, to, rate);
}

float fn_1_AF0(HuVecF *dir)
{
    return M753_Heading(dir);
}

/* The host (0x60): walks in, then faces the middle of the two sides and cheers now and then. */

extern M753_PTMF lbl_1_data_C0;
extern M753_PTMF lbl_1_data_CC;
extern M753_PTMF lbl_1_data_D8;
extern M753_PTMF lbl_1_data_E4;
extern M753_PTMF lbl_1_data_F0;
extern M753_PTMF lbl_1_data_FC;
extern M753_PTMF lbl_1_data_108;
extern M753_PTMF lbl_1_data_114;
extern void *lbl_1_data_120[];
extern void *lbl_1_data_130[];
extern void *lbl_1_data_140[];
extern const HuVecF lbl_1_rodata_FC;
extern const HuVecF lbl_1_rodata_108;

/* The host's motions. */
const u32 lbl_1_rodata_90[4] = { 0x83000A, 0x83000B, 0x83000C, 0x83000D };

/* Plays a motion on the host unless it is already playing. */
static inline void M753_HostMotion(M753_HOST *host, u32 mot, u8 loop, float start, float shift)
{
    u32 attr;

    if (host->mot != mot) {
        if (!loop) {
            attr = 0;
        }
        else {
            attr = 0x40000001;
        }
        fn_1_29C2C(&host->model, mot, shift, start, attr);
        host->mot = mot;
    }
}

M753_HOST *fn_1_B48(M753_HOST *host, HuVecF *pos, HuVecF *rot)
{
    M753_BOUND bound;
    void *shadow;

    fn_1_23F4C(&host->listener, 2);
    fn_1_297BC(&host->model, 0x830009);
    host->listener.vtbl = lbl_1_data_120;
    host->pos = *pos;
    host->rot = *rot;
    host->mot = -1;
    host->turning = FALSE;
    fn_1_2327C(&host->disp, 0);
    bound.ptmf = lbl_1_data_C0;
    bound.obj = host;
    fn_1_17F0(&host->disp, &bound, 9);
    bound.ptmf = lbl_1_data_CC;
    bound.obj = host;
    fn_1_17F0(&host->disp, &bound, 10);
    fn_1_280C8(&host->model.model, 0x4000);
    fn_1_2845C(&host->model.model, 7);
    fn_1_281E8(&host->model.model, &host->pos);
    fn_1_28278(&host->model.model, &host->rot);
    fn_1_28494(&host->model.model, 1);
    fn_1_29A74(&host->model, (u32 *)lbl_1_rodata_90, 4);
    fn_1_E74(host, 0x83000A, TRUE, 0.0f, 8.0f);
    fn_1_E74(host, 0x83000B, TRUE, 0.0f, 8.0f);
    shadow = fn_1_1A73C(0x30);
    if (shadow) {
        shadow = fn_1_14BFC(shadow, 1, 60.000004f, 0);
    }
    host->shadow = shadow;
    fn_1_14DAC(host->shadow, &host->pos);
    fn_1_14E08(host->shadow, 5);
    host->time = 0.0f;
    host->wait = 1.0f + fn_1_2B894(5.0f);
    M753_SETSTATE(host, lbl_1_data_D8);
    return host;
}

void fn_1_E74(M753_HOST *host, u32 mot, u8 loop, float start, float shift)
{
    M753_HostMotion(host, mot, loop, start, shift);
}

M753_HOST *fn_1_F00(M753_HOST *host, s16 del)
{
    if (host) {
        host->listener.vtbl = lbl_1_data_120;
        fn_1_23310(&host->disp, -1);
        fn_1_2994C(&host->model, 0);
        fn_1_24028(&host->listener, 0);
        if (del > 0) {
            fn_1_1A83C(host);
        }
    }
    return host;
}

/* Each frame: runs the state, then turns toward the point between the two players. */
void fn_1_F7C(M753_HOST *host)
{
    HuVecF mid;
    HuVecF dir;
    M753_JUDGE *judge;
    M753_GPLAYER *player;
    HuVecF pos;
    s32 i;

    if (fn_1_1A5F4(&host->state)) {
        M753_CALLPTMF1(host->state, host);
    }
    if (host->turning == TRUE) {
        mid.x = 0.0f;
        mid.y = 0.0f;
        mid.z = 0.0f;
        judge = lbl_1_bss_1C;
        for (i = 0; i < 2; i++) {
            player = fn_1_21C0(judge, i);
            pos = player->pos;
            pos.y = 0.0f;
            PSVECAdd(&mid, &pos, &mid);
        }
        PSVECScale(&mid, &mid, 0.5f);
        PSVECSubtract(&mid, &host->pos, &dir);
        PSVECNormalize(&dir, &dir);
        host->rot.y = M753_AngleLerp(host->rot.y, M753_Heading(&dir), 0.1f);
    }
    fn_1_14DAC(host->shadow, &host->pos);
    fn_1_281E8(&host->model.model, &host->pos);
    fn_1_28278(&host->model.model, &host->rot);
}

/* Standing still. */
void fn_1_1224(M753_HOST *host) { }

/* Walking in, until the host reaches its place. */
void fn_1_1228(M753_HOST *host)
{
    float start;

    host->pos.z += 1.3333333333333333;
    if (host->pos.z >= -1180.0f) {
        host->turning = TRUE;
        host->pos.z = -1180.0f;
        host->time = 0.0f;
        host->wait = 1.0f + fn_1_2B894(5.0f);
        start = fn_1_2B894(40.0f);
        M753_HostMotion(host, 0x83000A, TRUE, start, 8.0f);
        M753_SETSTATE(host, lbl_1_data_E4);
    }
}

/* Idle for two seconds. */
void fn_1_1370(M753_HOST *host)
{
    host->time += 0.016666666666666666;
    if (host->time >= 2.0f) {
        host->time = 0.0f;
        M753_HostMotion(host, 0x83000A, TRUE, 0.0f, 8.0f);
        M753_SETSTATE(host, lbl_1_data_F0);
    }
}

/* Idle for a random time, then a cheer. */
void fn_1_1460(M753_HOST *host)
{
    host->time += 0.016666666666666666;
    if (host->time >= host->wait) {
        host->time = 0.0f;
        host->wait = 1.0f + fn_1_2B894(5.0f);
        M753_HostMotion(host, 0x83000D, TRUE, 0.0f, 8.0f);
        M753_SETSTATE(host, lbl_1_data_FC);
    }
}

/* Event 9: back to its place facing the stage. */
void fn_1_156C(M753_HOST *host)
{
    HuVecF pos = lbl_1_rodata_FC;
    HuVecF at = lbl_1_rodata_108;
    HuVecF dir;
    float heading;

    host->pos.x = pos.x;
    host->pos.y = pos.y;
    host->pos.z = pos.z;
    PSVECSubtract(&at, &host->pos, &dir);
    PSVECNormalize(&dir, &dir);
    heading = M753_Heading(&dir);
    host->rot.x = 0.0f;
    host->rot.y = heading;
    host->rot.z = 0.0f;
    fn_1_281E8(&host->model.model, &host->pos);
    fn_1_28278(&host->model.model, &host->rot);
    fn_1_14DAC(host->shadow, &host->pos);
    host->turning = FALSE;
    M753_HostMotion(host, 0x83000A, TRUE, 0.0f, 0.0f);
    M753_SETSTATE(host, lbl_1_data_108);
}

/* Event 10: the result; cheers when there is a winner. */
void fn_1_1720(M753_HOST *host, M753_EVMSG *msg)
{
    s32 winner = *(s32 *)msg->p2;

    if (winner != -1) {
        M753_HostMotion(host, 0x83000D, TRUE, 0.0f, 8.0f);
        M753_SETSTATE(host, lbl_1_data_114);
    }
}

void fn_1_17F0(M753_EVDISPATCH *disp, M753_BOUND *bound, s32 key)
{
    M753_PTMFHANDLER *handler = fn_1_1A73C(sizeof(M753_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_140;
        handler->vtbl = lbl_1_data_130;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_23450(disp, (M753_EVHANDLER *)handler, key);
}

M753_EVRECV *fn_1_18A0(M753_EVRECV *recv, s16 del)
{
    if (recv) {
        recv->vtbl = lbl_1_data_140;
        if (del > 0) {
            fn_1_1A83C(recv);
        }
    }
    return recv;
}

M753_PTMFHANDLER *fn_1_18F8(M753_PTMFHANDLER *in, s16 del)
{
    if (in) {
        in->vtbl = lbl_1_data_130;
        if (in) {
            in->vtbl = lbl_1_data_140;
        }
        if (del > 0) {
            fn_1_1A83C(in);
        }
    }
    return in;
}

void fn_1_1964(M753_PTMFHANDLER *handler, M753_EVMSG *msg)
{
    M753_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* The host's place and the point it faces. */
const HuVecF lbl_1_rodata_FC = { 0.0f, 500.0f, 550.0f };
const HuVecF lbl_1_rodata_108 = { 0.0f, 500.0f, 1500.0f };

/* Copies of file 1's settings (this file's own static init; unused here). */
float lbl_1_bss_38;
float lbl_1_bss_3C;
float lbl_1_bss_40;
float lbl_1_bss_44;
HuVecF lbl_1_data_98[2] = { { 0.0f, 500.0f, -200.0f }, { 0.0f, 500.0f, 200.0f } };
float lbl_1_data_B0[4] = { 500.0f, 700.0f, 1000.0f, 1500.0f };

void fn_1_19B0(void)
{
    lbl_1_bss_38 = 0.27240694f;
    lbl_1_bss_3C = 60.000004f;
    lbl_1_bss_40 = -1000.0f;
    lbl_1_bss_44 = 300.0f;
    lbl_1_data_98[0].x = 0.0f;
    lbl_1_data_98[0].y = 500.0f;
    lbl_1_data_98[0].z = -200.0f;
    lbl_1_data_98[1].x = 0.0f;
    lbl_1_data_98[1].y = 500.0f;
    lbl_1_data_98[1].z = 200.0f;
    lbl_1_data_B0[0] = 500.0f;
    lbl_1_data_B0[1] = 700.0f;
    lbl_1_data_B0[2] = 1000.0f;
    lbl_1_data_B0[3] = 1500.0f;
}

M753_PTMF lbl_1_data_C0 = { 0, -1, fn_1_156C };
M753_PTMF lbl_1_data_CC = { 0, -1, fn_1_1720 };
M753_PTMF lbl_1_data_D8 = { 0, -1, fn_1_1228 };
M753_PTMF lbl_1_data_E4 = { 0, -1, fn_1_1370 };
M753_PTMF lbl_1_data_F0 = { 0, -1, fn_1_1460 };
M753_PTMF lbl_1_data_FC = { 0, -1, fn_1_1370 };
M753_PTMF lbl_1_data_108 = { 0, -1, fn_1_1224 };
M753_PTMF lbl_1_data_114 = { 0, -1, fn_1_1224 };
void *lbl_1_data_120[4] = { NULL, NULL, fn_1_F00, fn_1_F7C };
void *lbl_1_data_130[4] = { NULL, NULL, fn_1_18F8, fn_1_1964 };
void *lbl_1_data_140[4] = { NULL, NULL, fn_1_18A0, NULL };
/* ==== File 3 (0x1B04-0x2818): the judge ==== */

extern M753_PTMF lbl_1_data_178;
extern void *lbl_1_data_184[];

M753_JUDGE *fn_1_1B04(M753_JUDGE *judge)
{
    fn_1_23F4C(&judge->listener, 4);
    lbl_1_bss_1C = &judge->players ? judge : NULL;
    judge->listener.vtbl = lbl_1_data_184;
    M753_VecInit(&judge->players);
    fn_1_1E44(judge);
    judge->unk6C = 99;
    judge->frame = 0;
    judge->unk74 = 0;
    judge->winners = 0;
    judge->someoneOut = 0;
    judge->over = 0;
    M753_SETSTATE(judge, lbl_1_data_178);
    return judge;
}

M753_VECTOR *fn_1_1C0C(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1A83C(vec->data);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

M753_VECTOR *fn_1_1CA0(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1A83C(vec->data);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

M753_JUDGE *fn_1_1D2C(M753_JUDGE *judge, s16 del)
{
    if (judge) {
        judge->listener.vtbl = lbl_1_data_184;
        if (&judge->players && &judge->players && &judge->players && judge->players.data) {
            fn_1_1A83C(judge->players.data);
        }
        if (&judge->players) {
            lbl_1_bss_1C = NULL;
        }
        fn_1_24028(&judge->listener, 0);
        if (del > 0) {
            fn_1_1A83C(judge);
        }
    }
    return judge;
}

void fn_1_1E08(M753_JUDGE *judge)
{
    fn_1_20E4(judge);
    judge->frame++;
}

/* Fills in the two sides from the players. */
void fn_1_1E44(M753_JUDGE *judge)
{
    M753_VECTOR list;
    s32 i;
    M753_JSIDE *side;
    M753_GPLAYER *player;

    M753_VecInit(&list);
    fn_1_24B98(1, &list);
    for (i = 0; i < 2; i++) {
        side = &judge->sides[i];
        player = ((M753_GPLAYER **)list.data)[i];
        side->player = player->mgPlayer;
        side->pos = player->pos;
        side->out = 0;
        side->playerNo = player->playerNo;
        side->index = player->index;
        side->charNo = player->charNo;
        side->bumped = 0;
        side->bumps = 0;
        side->unk20 = 0;
        fn_1_230C(&judge->players, (u32 *)judge->players.data + judge->players.size, 1, (u32 *)&player);
    }
    if (list.data) {
        fn_1_1A83C(list.data);
    }
}

M753_VECTOR *fn_1_1FC4(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1A83C(vec->data);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

M753_VECTOR *fn_1_2058(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1A83C(vec->data);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

/* Each frame: copies where each player is. */
void fn_1_20E4(M753_JUDGE *judge)
{
    M753_VECTOR list;
    s32 i;
    M753_JSIDE *side;
    M753_GPLAYER *player;

    M753_VecInit(&list);
    fn_1_24B98(1, &list);
    for (i = 0; i < 2; i++) {
        side = &judge->sides[i];
        player = ((M753_GPLAYER **)list.data)[i];
        side->pos = player->pos;
    }
    if (list.data) {
        fn_1_1A83C(list.data);
    }
}

M753_GPLAYER *fn_1_21C0(M753_JUDGE *judge, s32 slot)
{
    return *(M753_GPLAYER **)fn_1_2294(&judge->players, slot);
}

void fn_1_2204(M753_JUDGE *judge) { }

void fn_1_2208(M753_JUDGE *judge) { }

void fn_1_220C(M753_JUDGE *judge) { }

M753_VECTOR *fn_1_2210(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M753_VecData(vec)) {
            M753_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

void **fn_1_2294(M753_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M753_STDERR, "vector::at index out of range");
        fn_800F6464();
    }
    return (void **)vec->data + i;
}

void fn_1_230C(M753_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M753_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}

float lbl_1_bss_50;
float lbl_1_bss_54;
float lbl_1_bss_58;
float lbl_1_bss_5C;
HuVecF lbl_1_data_150[2] = { { 0.0f, 500.0f, -200.0f }, { 0.0f, 500.0f, 200.0f } };
float lbl_1_data_168[4] = { 500.0f, 700.0f, 1000.0f, 1500.0f };

void fn_1_26C4(void)
{
    lbl_1_bss_50 = 0.27240694f;
    lbl_1_bss_54 = 60.000004f;
    lbl_1_bss_58 = -1000.0f;
    lbl_1_bss_5C = 300.0f;
    lbl_1_data_150[0].x = 0.0f;
    lbl_1_data_150[0].y = 500.0f;
    lbl_1_data_150[0].z = -200.0f;
    lbl_1_data_150[1].x = 0.0f;
    lbl_1_data_150[1].y = 500.0f;
    lbl_1_data_150[1].z = 200.0f;
    lbl_1_data_168[0] = 500.0f;
    lbl_1_data_168[1] = 700.0f;
    lbl_1_data_168[2] = 1000.0f;
    lbl_1_data_168[3] = 1500.0f;
}

M753_PTMF lbl_1_data_178 = { 0, -1, fn_1_2204 };
void *lbl_1_data_184[4] = { NULL, NULL, fn_1_1D2C, fn_1_1E08 };
/* ==== File 4 (0x2818-0x46AC): the stage and the spectators ==== */

void *fn_1_2818(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_1C = NULL;
        if (del > 0) {
            fn_1_1A83C(obj);
        }
    }
    return obj;
}

float fn_1_2874(float from, float to, float rate)
{
    return M753_AngleLerp(from, to, rate);
}

float fn_1_2978(HuVecF *dir)
{
    return M753_Heading(dir);
}

/* A few positions copied as one block. */



/* The stage (0x2C; lbl_1_bss_78): its model, and where the spectators in its scene file stand. */

/* A spectator (0x68): stands and cheers, or walks in and then watches the players. */

extern M753_STAGE *lbl_1_bss_78;
extern M753_PTMF lbl_1_data_218;
extern M753_PTMF lbl_1_data_224;
extern M753_PTMF lbl_1_data_230;
extern M753_PTMF lbl_1_data_23C;
extern M753_PTMF lbl_1_data_248;
extern M753_PTMF lbl_1_data_254;
extern M753_PTMF lbl_1_data_260;
extern M753_PTMF lbl_1_data_26C;
extern M753_PTMF lbl_1_data_278;
extern void *lbl_1_data_284[];
extern void *lbl_1_data_294[];
extern void *lbl_1_data_2DC[];
extern const M753_VEC3 lbl_1_rodata_21C;
extern const HuVecF lbl_1_rodata_240;

/* The spectators' motions. */
const u32 lbl_1_rodata_188[4] = { 0x83000F, 0x830010, 0x830011, 0 };
/* The two spectators who walk in, and the way they face. */
const M753_VEC2 lbl_1_rodata_1C0 = { { { -100.0f, 500.0f, 1200.0f }, { 100.0f, 500.0f, 1300.0f } } };
const HuVecF lbl_1_rodata_1D8 = { 0.0f, 180.0f, 0.0f };

/* Plays a motion on a spectator unless it is already playing. */
static inline void M753_FanMotion(M753_FAN *fan, u32 mot, u8 loop, float start, float shift)
{
    u32 attr;

    if (fan->mot != mot) {
        if (!loop) {
            attr = 0;
        }
        else {
            attr = 0x40000001;
        }
        fn_1_29C2C(&fan->model, mot, shift, start, attr);
        fan->mot = mot;
    }
}

M753_STAGE *fn_1_29D0(M753_STAGE *stage)
{
    M753_MODEL *model;
    M753_MODEL *scene;
    HSF_DATA *hsf;
    HSF_OBJECT *obj;
    s32 index;
    M753_VEC2 walkPos;
    HuVecF walkRot;
    s32 i;
    s32 j;
    HuVecF pos;
    HuVecF scale;
    HuVecF rot;

    lbl_1_bss_78 = stage;
    fn_1_23F4C(&stage->listener, 3);
    stage->listener.vtbl = lbl_1_data_294;
    M753_VecInit(&stage->poss);
    M753_VecInit(&stage->rots);
    model = fn_1_1A73C(sizeof(M753_MODEL));
    if (model) {
        model = fn_1_27C1C(model, 0x83000E);
    }
    stage->model = model;
    fn_1_280C8(stage->model, 1);
    model = fn_1_1A73C(sizeof(M753_MODEL));
    if (model) {
        model = fn_1_27C1C(model, 0x830008);
    }
    scene = model;
    hsf = Hu3DData[scene->id].hsf;
    obj = hsf->object;
    index = 0;
    walkPos = lbl_1_rodata_1C0;
    walkRot = lbl_1_rodata_1D8;
    for (i = 0; i < 2; i++) {
        M753_FAN *fan = fn_1_1A73C(sizeof(M753_FAN));
        if (fan) {
            fan = fn_1_2FB4(fan, stage->model, index, &walkPos.v[i], &walkRot, TRUE);
        }
        index++;
    }
    for (j = 0; j < hsf->objectNum; j++, obj++) {
        if (0.0f != obj->mesh.base.pos.x || 0.0f != obj->mesh.base.pos.z) {
            pos.x = obj->mesh.base.pos.x;
            pos.y = obj->mesh.base.pos.y;
            pos.z = obj->mesh.base.pos.z;
            scale.x = obj->mesh.base.scale.x;
            scale.y = obj->mesh.base.scale.y;
            scale.z = obj->mesh.base.scale.z;
            rot.x = obj->mesh.base.rot.x;
            rot.y = obj->mesh.base.rot.y;
            rot.z = obj->mesh.base.rot.z;
            fn_1_3E54(&stage->poss, (HuVecF *)stage->poss.data + stage->poss.size, 1, &pos);
            fn_1_3E54(&stage->rots, (HuVecF *)stage->rots.data + stage->rots.size, 1, &rot);
            {
                M753_FAN *fan = fn_1_1A73C(sizeof(M753_FAN));
                if (fan) {
                    fan = fn_1_2FB4(fan, stage->model, index, &pos, &rot, FALSE);
                }
            }
            index++;
        }
    }
    if (scene) {
        if (scene) {
            fn_1_28080(scene, -1);
        }
        fn_1_1A83C(scene);
    }
    return stage;
}

M753_VECTOR *fn_1_2DAC(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_4404(vec, 0);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

M753_VECTOR *fn_1_2E0C(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_4404(vec, 0);
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

M753_STAGE *fn_1_2E64(M753_STAGE *stage, s16 del)
{
    if (stage) {
        stage->listener.vtbl = lbl_1_data_294;
        if (&stage->rots && &stage->rots) {
            fn_1_4404(&stage->rots, 0);
        }
        if (&stage->poss && &stage->poss) {
            fn_1_4404(&stage->poss, 0);
        }
        fn_1_24028(&stage->listener, 0);
        if (stage) {
            lbl_1_bss_78 = NULL;
        }
        if (del > 0) {
            fn_1_1A83C(stage);
        }
    }
    return stage;
}

void fn_1_2F28(M753_STAGE *stage) { }

/* Where spectator place i in the scene file is, and how it is turned. */
HuVecF fn_1_2F2C(M753_STAGE *stage, s32 i)
{
    return ((HuVecF *)stage->poss.data)[i];
}

HuVecF fn_1_2F70(M753_STAGE *stage, s32 i)
{
    return ((HuVecF *)stage->rots.data)[i];
}

M753_FAN *fn_1_2FB4(M753_FAN *fan, M753_MODEL *src, s32 index, HuVecF *pos, HuVecF *rot, u8 walker)
{
    M753_BOUND bound;
    void *shadow;

    fn_1_23F4C(&fan->listener, 2);
    fn_1_298E0(&fan->model, src);
    fan->listener.vtbl = lbl_1_data_284;
    fan->pos = *pos;
    fan->rot = *rot;
    fan->index = index;
    fan->mot = -1;
    fan->walker = walker;
    fn_1_2327C(&fan->disp, 0);
    bound.ptmf = lbl_1_data_218;
    bound.obj = fan;
    fn_1_3D58(&fan->disp, &bound, 9);
    bound.ptmf = lbl_1_data_224;
    bound.obj = fan;
    fn_1_3D58(&fan->disp, &bound, 10);
    fn_1_28100(&fan->model.model, 1);
    fn_1_28494(&fan->model.model, 1);
    fn_1_2845C(&fan->model.model, 7);
    fn_1_281E8(&fan->model.model, &fan->pos);
    fn_1_28278(&fan->model.model, &fan->rot);
    fn_1_29A74(&fan->model, (u32 *)lbl_1_rodata_188, 3);
    shadow = fn_1_1A73C(0x30);
    if (shadow) {
        shadow = fn_1_14BFC(shadow, 1, 60.000004f, 7);
    }
    fan->shadow = shadow;
    fn_1_14DAC(fan->shadow, &fan->pos);
    fn_1_14E08(fan->shadow, 5);
    fan->time = 0.0f;
    fan->wait = 1.0f + fn_1_2B894(5.0f);
    if (!fan->walker) {
        fan->turning = FALSE;
        fn_1_3348(fan, 0x83000F, TRUE, fn_1_2B894(40.0f), 8.0f);
        M753_SETSTATE(fan, lbl_1_data_230);
    }
    else {
        fn_1_3348(fan, 0x830010, TRUE, fn_1_2B894(40.0f), 8.0f);
        M753_SETSTATE(fan, lbl_1_data_23C);
    }
    return fan;
}

void fn_1_3348(M753_FAN *fan, u32 mot, u8 loop, float start, float shift)
{
    M753_FanMotion(fan, mot, loop, start, shift);
}

M753_FAN *fn_1_33D4(M753_FAN *fan, s16 del)
{
    if (fan) {
        fan->listener.vtbl = lbl_1_data_284;
        fn_1_23310(&fan->disp, -1);
        fn_1_2994C(&fan->model, 0);
        fn_1_24028(&fan->listener, 0);
        if (del > 0) {
            fn_1_1A83C(fan);
        }
    }
    return fan;
}

/* Each frame: runs the state; a spectator who walked in turns toward its player. */
void fn_1_3450(M753_FAN *fan)
{
    M753_JUDGE *judge;
    M753_GPLAYER *player;
    HuVecF at;
    HuVecF dir;

    if (fn_1_1A5F4(&fan->state)) {
        M753_CALLPTMF1(fan->state, fan);
    }
    if (fan->turning == TRUE && fan->walker == TRUE) {
        judge = lbl_1_bss_1C;
        player = fn_1_21C0(judge, fan->index & 1);
        at = player->pos;
        PSVECSubtract(&at, &fan->pos, &dir);
        fan->rot.y = M753_AngleLerp(fan->rot.y, M753_Heading(&dir), 0.1f);
    }
    fn_1_14DAC(fan->shadow, &fan->pos);
    fn_1_281E8(&fan->model.model, &fan->pos);
    fn_1_28278(&fan->model.model, &fan->rot);
}

/* Standing still. */
void fn_1_3680(M753_FAN *fan) { }

/* Walking in, until the spectator reaches the front. */
void fn_1_3684(M753_FAN *fan)
{
    float start;

    fan->pos.z += -1.6666666666666667;
    if (fan->pos.z <= 550.0f) {
        fan->pos.z = 550.0f;
        fan->time = 0.0f;
        fan->wait = 1.0f + fn_1_2B894(5.0f);
        start = fn_1_2B894(40.0f);
        M753_FanMotion(fan, 0x83000F, TRUE, start, 8.0f);
        M753_SETSTATE(fan, lbl_1_data_248);
    }
}

/* Idle for a random time, then a cheer. */
void fn_1_37C4(M753_FAN *fan)
{
    float start;

    fan->time += 0.016666666666666666;
    if (fan->time >= fan->wait) {
        fan->time = 0.0f;
        fan->wait = 1.0f + fn_1_2B894(5.0f);
        start = fn_1_2B894(40.0f);
        M753_FanMotion(fan, 0x830011, TRUE, start, 8.0f);
        M753_SETSTATE(fan, lbl_1_data_254);
    }
}

/* Cheering for four seconds, then idle. */
void fn_1_38EC(M753_FAN *fan)
{
    float start;

    fan->time += 0.016666666666666666;
    if (fan->time >= 4.0f) {
        fan->time = 0.0f;
        start = fn_1_2B894(40.0f);
        M753_FanMotion(fan, 0x83000F, TRUE, start, 8.0f);
        M753_SETSTATE(fan, lbl_1_data_260);
    }
}

/* Event 9: the first three spectators go to their places for the result. */
void fn_1_39F8(M753_FAN *fan)
{
    M753_VEC3 places = lbl_1_rodata_21C;
    HuVecF at = lbl_1_rodata_240;
    HuVecF dir;
    float heading;
    float start;
    HuVecF *place;

    if (fan->index < 3) {
        place = &places.v[fan->index];
        fan->pos.x = place->x;
        fan->pos.y = place->y;
        fan->pos.z = place->z;
        PSVECSubtract(&at, &fan->pos, &dir);
        PSVECNormalize(&dir, &dir);
        heading = M753_Heading(&dir);
        fan->rot.x = 0.0f;
        fan->rot.y = heading;
        fan->rot.z = 0.0f;
        fn_1_14DAC(fan->shadow, &fan->pos);
        fan->turning = FALSE;
        start = fn_1_2B894(40.0f);
        M753_FanMotion(fan, 0x83000F, TRUE, start, 0.0f);
        M753_SETSTATE(fan, lbl_1_data_26C);
    }
}

/* Event 10: the result; those three cheer when there is a winner. */
void fn_1_3C04(M753_FAN *fan, M753_EVMSG *msg)
{
    s32 winner = *(s32 *)msg->p2;
    float start;

    if (winner != -1 && fan->index < 3) {
        start = fn_1_2B894(40.0f);
        M753_FanMotion(fan, 0x830011, TRUE, start, 8.0f);
        M753_SETSTATE(fan, lbl_1_data_278);
    }
}

void *fn_1_3CFC(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_78 = NULL;
        if (del > 0) {
            fn_1_1A83C(obj);
        }
    }
    return obj;
}

void fn_1_3D58(M753_EVDISPATCH *disp, M753_BOUND *bound, s32 key)
{
    M753_PTMFHANDLER *handler = fn_1_1A73C(sizeof(M753_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_140;
        handler->vtbl = lbl_1_data_2DC;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_23450(disp, (M753_EVHANDLER *)handler, key);
}

void fn_1_3E08(M753_PTMFHANDLER *handler, M753_EVMSG *msg)
{
    M753_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

void fn_1_3E54(M753_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    M753_VectorInsert(vec, pos, num, value, sizeof(HuVecF), 0x15555555);
}

void *fn_1_4404(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_44FC(vec);
        if (vec->data) {
            fn_1_1A83C(vec->data);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

M753_PTMFHANDLER *fn_1_4490(M753_PTMFHANDLER *in, s16 del)
{
    if (in) {
        in->vtbl = lbl_1_data_2DC;
        if (in) {
            in->vtbl = lbl_1_data_140;
        }
        if (del > 0) {
            fn_1_1A83C(in);
        }
    }
    return in;
}

void fn_1_44FC(M753_VECTOR *vec)
{
    HuVecF *begin = vec->data;
    HuVecF *p = begin + vec->size;
    HuVecF *q;

    while (p > begin) {
        p--;
        q = p;
    }
    vec->size = 0;
}

/* Where the first three spectators stand for the result, and the point they face. */
const M753_VEC3 lbl_1_rodata_21C = { { { -300.0f, 500.0f, 700.0f }, { 300.0f, 500.0f, 700.0f }, { 300.0f, 500.0f, 900.0f } } };
const HuVecF lbl_1_rodata_240 = { 0.0f, 500.0f, 1500.0f };

float lbl_1_bss_68;
float lbl_1_bss_6C;
float lbl_1_bss_70;
float lbl_1_bss_74;
M753_STAGE *lbl_1_bss_78;
HuVecF lbl_1_data_1F0[2] = { { 0.0f, 500.0f, -200.0f }, { 0.0f, 500.0f, 200.0f } };
float lbl_1_data_208[4] = { 500.0f, 700.0f, 1000.0f, 1500.0f };

void fn_1_4558(void)
{
    lbl_1_bss_68 = 0.27240694f;
    lbl_1_bss_6C = 60.000004f;
    lbl_1_bss_70 = -1000.0f;
    lbl_1_bss_74 = 300.0f;
    lbl_1_data_1F0[0].x = 0.0f;
    lbl_1_data_1F0[0].y = 500.0f;
    lbl_1_data_1F0[0].z = -200.0f;
    lbl_1_data_1F0[1].x = 0.0f;
    lbl_1_data_1F0[1].y = 500.0f;
    lbl_1_data_1F0[1].z = 200.0f;
    lbl_1_data_208[0] = 500.0f;
    lbl_1_data_208[1] = 700.0f;
    lbl_1_data_208[2] = 1000.0f;
    lbl_1_data_208[3] = 1500.0f;
}

M753_PTMF lbl_1_data_218 = { 0, -1, fn_1_39F8 };
M753_PTMF lbl_1_data_224 = { 0, -1, fn_1_3C04 };
M753_PTMF lbl_1_data_230 = { 0, -1, fn_1_37C4 };
M753_PTMF lbl_1_data_23C = { 0, -1, fn_1_3684 };
M753_PTMF lbl_1_data_248 = { 0, -1, fn_1_38EC };
M753_PTMF lbl_1_data_254 = { 0, -1, fn_1_38EC };
M753_PTMF lbl_1_data_260 = { 0, -1, fn_1_37C4 };
M753_PTMF lbl_1_data_26C = { 0, -1, fn_1_3680 };
M753_PTMF lbl_1_data_278 = { 0, -1, fn_1_3680 };
void *lbl_1_data_284[4] = { NULL, NULL, fn_1_33D4, fn_1_3450 };
void *lbl_1_data_294[4] = { NULL, NULL, fn_1_2E64, fn_1_2F28 };
void *lbl_1_data_2DC[5] = { NULL, NULL, fn_1_4490, fn_1_3E08, NULL };
/* ==== File 5 (0x46AC-0x4784): ObjectSetup ==== */

/* The heap size the library gives the minigame. */
const s32 lbl_1_rodata_270 = 0x200000;

void ObjectSetup(void)
{
    M753_GAME *game = fn_1_1A73C(sizeof(M753_GAME));
    if (game) {
        game = fn_1_0(game);
    }
    fn_1_271D8(&game->core);
}

s32 lbl_1_bss_80;
s32 lbl_1_bss_84;
s32 lbl_1_bss_88;

void fn_1_4704(void)
{
    lbl_1_bss_80 = fn_1_9C4(2);
    lbl_1_bss_84 = fn_1_810(3.5);
    lbl_1_bss_88 = fn_1_810(3.5);
}
/* ==== File 6 (0x4784-0x6A44): the floor of tilting rafts, the screen copy and the water ==== */

ANIMDATA *fn_1_4784(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    return anim;
}

/* The field (0x68; event id 3, lbl_1_bss_A0): the stage models, and 15 rafts that tip when a
 * player lands at one end and sink a little under a player standing on them. */

/* The screen copy (0x48; event id 3, hook vtbl at 0x14): copies the frame into a texture that
 * the water draws through. */

/* The water surface (0x2C; event id 3): drawn with the screen copy warped by two scrolling
 * wave maps. */


extern M753_FIELD *lbl_1_bss_A0;
extern M753_PTMF lbl_1_data_318;
extern M753_PTMF lbl_1_data_324;
extern char lbl_1_data_330[];
extern M753_PTMF lbl_1_data_33C;
extern u8 lbl_1_data_348;
extern void *lbl_1_data_34C[];
extern void *lbl_1_data_35C[];
extern void *lbl_1_data_380[];
extern void *lbl_1_data_3A0[];

static const HuVecF lbl_1_rodata_298 = { 0.0f, 3000.0f, 0.0f };
static const HuVecF lbl_1_rodata_2A4 = { 0.0f, 0.0f, -400.0f };
static const M753_S16X2 lbl_1_rodata_2B0 = { { 0, 0 } };

M753_FIELD *fn_1_47C8(M753_FIELD *field)
{
    HuVecF eye;
    HuVecF at;
    HuVecF dir;
    HuVecF lightPos;
    HuVecF up;
    M753_MODEL *model;
    M753_S16X2 ids;
    COL_ATTRPARAM param;
    s32 i;

    fn_1_23F4C(&field->listener, 3);
    fn_1_1EA18(&field->recv);
    lbl_1_bss_A0 = &field->stage ? field : NULL;
    field->listener.vtbl = lbl_1_data_3A0;
    field->recv.vtbl = lbl_1_data_3A0 + 4;
    M753_VecInit(&field->basePos);
    M753_VecInit(&field->lastPos);
    M753_VecInit(&field->unk44);
    M753_VecInit(&field->objs);
    eye = lbl_1_rodata_298;
    at = lbl_1_rodata_2A4;
    PSVECSubtract(&at, &eye, &dir);
    PSVECNormalize(&dir, &dir);
    Hu3DShadowCreate(40.0f, 1000.0f, 8000.0f);
    PSVECScale(&dir, &lightPos, -3200.0f);
    PSVECAdd(&lightPos, &at, &lightPos);
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Hu3DShadowPosSet(&lightPos, &up, &at);
    Hu3DShadowColSet(0, 0, 0x40);
    Hu3DShadowSizeSet(0xC0);
    Hu3DShadowTPLvlSet(0.3f);
    fn_1_1EB20(&field->recv, 0);
    model = fn_1_1A73C(sizeof(M753_MODEL));
    if (model) {
        model = fn_1_27C1C(model, 0x830000);
    }
    field->stage = model;
    fn_1_2845C(field->stage, 0);
    fn_1_28494(field->stage, 1);
    fn_1_28580(field->stage, 0);
    model = fn_1_1A73C(sizeof(M753_MODEL));
    if (model) {
        model = fn_1_27C1C(model, 0x830001);
    }
    field->river = model;
    fn_1_2845C(field->river, 4);
    fn_1_28494(field->river, 1);
    model = fn_1_1A73C(sizeof(M753_MODEL));
    if (model) {
        model = fn_1_27C1C(model, 0x830003);
    }
    field->rafts = model;
    fn_1_2845C(field->rafts, 5);
    fn_1_28494(field->rafts, 1);
    fn_1_28C48(field->rafts);
    fn_1_280C8(field->rafts, 0x40000001);
    fn_1_5194(field);
    model = fn_1_1A73C(sizeof(M753_MODEL));
    if (model) {
        model = fn_1_27C1C(model, 0x830004);
    }
    field->unk20 = model;
    fn_1_2845C(field->unk20, 7);
    fn_1_28494(field->unk20, 1);
    fn_1_280C8(field->unk20, 0x4000);
    model = fn_1_1A73C(sizeof(M753_MODEL));
    if (model) {
        model = fn_1_27C1C(model, 0x830005);
    }
    field->col1 = model;
    fn_1_280C8(field->col1, 1);
    model = fn_1_1A73C(sizeof(M753_MODEL));
    if (model) {
        model = fn_1_27C1C(model, 0x830006);
    }
    field->col2 = model;
    fn_1_280C8(field->col2, 1);
    ids = lbl_1_rodata_2B0;
    ids.v[0] = field->col1->id;
    ids.v[1] = field->col2->id;
    MgActorColMapInit(ids.v, 2, 40);
    for (i = 0; i < 2; i++) {
        MgActorColMapMaskSet(i, 0x1F);
    }
    param.type = 1;
    param.speed = 1.0f;
    param.yDeviate = 0.0f;
    param.maxDot = 1.0f;
    param.attr = 0;
    MgActorColMapAttrParamSet(&param, 1);
    M753_SETSTATE(field, lbl_1_data_318);
    return field;
}

M753_VECTOR *fn_1_4CB8(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1A83C(vec->data);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

M753_VECTOR *fn_1_4D4C(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1A83C(vec->data);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

M753_FIELD *fn_1_4DD8(M753_FIELD *field, s16 del)
{
    if (field) {
        field->listener.vtbl = lbl_1_data_3A0;
        field->recv.vtbl = lbl_1_data_3A0 + 4;
        if (&field->objs && &field->objs && &field->objs && field->objs.data) {
            fn_1_1A83C(field->objs.data);
        }
        if (&field->unk44 && &field->unk44) {
            fn_1_4404(&field->unk44, 0);
        }
        if (&field->lastPos && &field->lastPos) {
            fn_1_4404(&field->lastPos, 0);
        }
        if (&field->basePos && &field->basePos) {
            fn_1_4404(&field->basePos, 0);
        }
        if (&field->stage) {
            lbl_1_bss_A0 = NULL;
        }
        fn_1_1EA34(&field->recv, 0);
        fn_1_24028(&field->listener, 0);
        if (del > 0) {
            fn_1_1A83C(field);
        }
    }
    return field;
}

/* Each frame: keeps where the rafts were, runs the state, then lets the rafts settle. */
void fn_1_4F3C(M753_FIELD *field)
{
    fn_1_577C(field);
    if (fn_1_1A5F4(&field->state)) {
        M753_CALLPTMF1(field->state, field);
    }
    fn_1_5844(field);
}

void fn_1_4F94(M753_FIELD *field) { }

void fn_1_4F98(M753_FIELD *field) { }

static const HuVecF lbl_1_rodata_2D0 = { 0.0f, 3000.0f, 0.0f };
static const HuVecF lbl_1_rodata_2DC = { 0.0f, 0.0f, 700.0f };

/* For the result: the shadow light moves over the winners' stand, and the stage shows it. */
void fn_1_4F9C(M753_FIELD *field)
{
    HuVecF eye;
    HuVecF at;
    HuVecF dir;
    HuVecF lightPos;
    HuVecF up;

    eye = lbl_1_rodata_2D0;
    at = lbl_1_rodata_2DC;
    PSVECSubtract(&at, &eye, &dir);
    PSVECNormalize(&dir, &dir);
    Hu3DShadowCreate(40.0f, 1000.0f, 8000.0f);
    PSVECScale(&dir, &lightPos, -2500.0f);
    PSVECAdd(&lightPos, &at, &lightPos);
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Hu3DShadowPosSet(&lightPos, &up, &at);
    Hu3DShadowColSet(0, 0, 0x40);
    Hu3DShadowSizeSet(0xC0);
    Hu3DShadowTPLvlSet(0.3f);
    fn_1_28C48(field->stage);
    fn_1_28CE0(field->stage, lbl_1_data_330);
    fn_1_28C48(field->river);
    fn_1_2845C(field->river, 0);
    M753_SETSTATE(field, lbl_1_data_324);
}

void fn_1_513C(M753_FIELD *field) { }

void fn_1_5140(M753_FIELD *field, M753_EVMSG *msg)
{
    switch (msg->p1) {
        case 9:
            M753_SETSTATE(field, lbl_1_data_33C);
            break;
    }
}

/* Lists the 15 rafts of the raft model and where they rest. */
void fn_1_5194(M753_FIELD *field)
{
    s16 id = field->rafts->id;
    HSF_DATA *hsf = Hu3DData[id].hsf;
    HSF_OBJECT *obj = hsf->object;
    void *unused = obj->constData;
    HuVecF pos;
    s32 i;

    Hu3DMotionCalc(id);
    for (i = 0; i < 15; i++) {
        pos.x = obj->mesh.curr.pos.x;
        pos.y = obj->mesh.curr.pos.y;
        pos.z = obj->mesh.curr.pos.z;
        fn_1_3E54(&field->basePos, (HuVecF *)field->basePos.data + field->basePos.size, 1, &pos);
        fn_1_3E54(&field->lastPos, (HuVecF *)field->lastPos.data + field->lastPos.size, 1, &pos);
        fn_1_230C(&field->objs, (u32 *)field->objs.data + field->objs.size, 1, (u32 *)&obj);
        Hu3DMotionNoMotSet(id, obj->name, 0x220);
        obj++;
    }
}

/* The rafts that tip with each raft (0 for none). */
const s32 lbl_1_rodata_2EC[15][2] = {
    { 0, 0 }, { 0, 0 }, { 0, 7 }, { 1, 4 }, { 3, 5 }, { 4, 6 }, { 0, 0 }, { 2, 8 },
    { 7, 9 }, { 8, 10 }, { 9, 11 }, { 10, 12 }, { 11, 13 }, { 12, 14 }, { 13, 3 },
};

/* Finds the raft under pos (rafts 1 and 6 do not move). When the player lands (land FALSE) the
 * raft and the two beside it tip toward that end; when the player stands on it (land TRUE) they
 * sink a little and out gets how far the raft moved. out also gets the height to stand at.
 * Returns TRUE if pos is over a raft. */
BOOL fn_1_531C(M753_FIELD *field, HuVecF *pos, float radius, HuVecF *out, u8 land)
{
    s32 num;
    HSF_OBJECT *first;
    s32 i;
    s32 j;
    s32 k;
    s32 link;
    HSF_OBJECT *obj;
    HuVecF base;
    HuVecF rot;
    HuVecF d;
    Mtx rotMtx;
    Mtx invMtx;
    HuVecF linkBase;
    HuVecF last;

    *out = *pos;
    num = field->objs.size;
    first = ((HSF_OBJECT **)field->objs.data)[0];
    for (i = 0; i < num; i++) {
        if (i == 1 || i == 6) {
            continue;
        }
        obj = ((HSF_OBJECT **)field->objs.data)[i];
        base = ((HuVecF *)field->basePos.data)[i];
        rot.x = obj->mesh.curr.rot.x;
        rot.y = obj->mesh.curr.rot.y;
        rot.z = obj->mesh.curr.rot.z;
        PSVECSubtract(&base, pos, &d);
        if (fabs(d.y) >= 50.0) {
            continue;
        }
        PSMTXRotRad(rotMtx, 'Y', 0.017453292f * rot.y);
        PSMTXTranspose(rotMtx, invMtx);
        PSMTXMultVec(invMtx, &d, &d);
        if (!(fabs(d.z) <= 60.000004f + radius)) {
            continue;
        }
        if (!(fabs(d.x) <= 300.0f + radius)) {
            continue;
        }
        if (!land) {
            if (d.x < 0.0f) {
                obj->mesh.curr.rot.z = -5.0f;
            }
            else {
                obj->mesh.curr.rot.z = 5.0f;
            }
            for (j = 0; j < 2; j++) {
                link = lbl_1_rodata_2EC[i][j];
                if (link != 0) {
                    first[link].mesh.curr.rot.z = 0.5f * obj->mesh.curr.rot.z;
                }
            }
        }
        else {
            obj->mesh.curr.pos.y = base.y - 10.0f;
            for (k = 0; k < 2; k++) {
                link = lbl_1_rodata_2EC[i][k];
                if (link != 0) {
                    linkBase = ((HuVecF *)field->basePos.data)[link];
                    first[link].mesh.curr.pos.y = linkBase.y - 5.0f;
                }
            }
            last = ((HuVecF *)field->lastPos.data)[i];
            out->x = obj->mesh.curr.pos.x - last.x;
        }
        out->y = 60.000004f + obj->mesh.curr.pos.y;
        return TRUE;
    }
    return FALSE;
}

/* Keeps where each raft is before this frame moves it. */
void fn_1_577C(M753_FIELD *field)
{
    s32 num = field->lastPos.size;
    s32 i;
    HSF_OBJECT *obj;
    HuVecF *last;

    for (i = 0; i < num; i++) {
        obj = ((HSF_OBJECT **)field->objs.data)[i];
        last = &((HuVecF *)field->lastPos.data)[i];
        last->x = obj->mesh.curr.pos.x;
        last->y = obj->mesh.curr.pos.y;
        last->z = obj->mesh.curr.pos.z;
    }
}

/* Lets each raft level out and rise back to where it rests. */
void fn_1_5844(M753_FIELD *field)
{
    s32 num = field->objs.size;
    s32 i;
    HSF_OBJECT *obj;
    HuVecF base;

    for (i = 0; i < num; i++) {
        obj = ((HSF_OBJECT **)field->objs.data)[i];
        obj->mesh.curr.rot.z += 0.05f * -obj->mesh.curr.rot.z;
        base = ((HuVecF *)field->basePos.data)[i];
        obj->mesh.curr.pos.y += 0.02f * (base.y - obj->mesh.curr.pos.y);
    }
}

u8 lbl_1_data_348 = 0;

static inline void M753_ScrCopyInit(M753_SCRCOPY *copy, s32 cam)
{
    u32 size;
    M753_VECTOR *buf;

    fn_1_23F4C(&copy->listener, 3);
    fn_1_264E0(&copy->hook);
    copy->listener.vtbl = lbl_1_data_380;
    copy->hook.vtbl = lbl_1_data_380 + 4;
    copy->listener.vtbl = lbl_1_data_35C;
    copy->hook.vtbl = lbl_1_data_35C + 4;
    size = GXGetTexBufferSize(320, 240, GX_TF_RGB565, GX_FALSE, 0);
    buf = &copy->buf;
    M753_VecInit(buf);
    fn_1_67F8(buf, size, &lbl_1_data_348);
    copy->cam = cam;
    fn_1_28494(&copy->hook.model, 1);
    fn_1_2845C(&copy->hook.model, 3);
    GXInitTexObj(&copy->tex, copy->buf.data, 320, 240, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&copy->tex, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
}

M753_SCRCOPY *fn_1_591C(M753_SCRCOPY *copy, s32 cam)
{
    M753_ScrCopyInit(copy, cam);
    return copy;
}

M753_VECTOR *fn_1_5A84(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1A83C(vec->data);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

M753_VECTOR *fn_1_5B18(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1A83C(vec->data);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

M753_SCRCOPY *fn_1_5BA4(M753_SCRCOPY *copy, s16 del)
{
    if (copy) {
        copy->listener.vtbl = lbl_1_data_35C;
        copy->hook.vtbl = lbl_1_data_35C + 4;
        GXSetNumIndStages(0);
        GXSetTevDirect(GX_TEVSTAGE0);
        GXSetTevDirect(GX_TEVSTAGE1);
        GXSetTevDirect(GX_TEVSTAGE2);
        GXSetTexCoordScaleManually(GX_TEXCOORD0, GX_FALSE, 0, 0);
        GXSetTexCoordScaleManually(GX_TEXCOORD1, GX_FALSE, 0, 0);
        GXSetTexCoordScaleManually(GX_TEXCOORD2, GX_FALSE, 0, 0);
        if (&copy->buf && &copy->buf && &copy->buf && copy->buf.data) {
            fn_1_1A83C(copy->buf.data);
        }
        if (copy) {
            copy->listener.vtbl = lbl_1_data_380;
            copy->hook.vtbl = lbl_1_data_380 + 4;
            fn_1_26534(&copy->hook, 0);
            fn_1_24028(&copy->listener, 0);
        }
        if (del > 0) {
            fn_1_1A83C(copy);
        }
    }
    return copy;
}

void fn_1_5D00(M753_SCRCOPY *copy) { }

/* Sets the projection that maps the screen onto the copy, then copies the frame. */
void fn_1_5D04(M753_SCRCOPY *copy, Mtx view)
{
    HU3D_CAMERA *cam;
    Mtx proj;
    Mtx texMtx;

    GXLoadPosMtxImm(view, GX_PNMTX0);
    cam = &Hu3DCamera[copy->cam];
    GXSetNumTexGens(1);
    C_MTXLightPerspective(proj, cam->fov, cam->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXConcat(proj, view, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX0, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCopySrc(0, 0, 640, 480);
    GXSetTexCopyDst(320, 240, GX_TF_RGB565, GX_TRUE);
    GXCopyTex(copy->buf.data, GX_FALSE);
}

M753_WATER *fn_1_5E1C(M753_WATER *water, s32 cam)
{
    M753_SCRCOPY *copy;
    ANIMDATA *anim;

    fn_1_23F4C(&water->listener, 3);
    fn_1_27C1C(&water->model, 0x830002);
    water->listener.vtbl = lbl_1_data_34C;
    copy = fn_1_1A73C(sizeof(M753_SCRCOPY));
    if (copy) {
        M753_ScrCopyInit(copy, cam);
    }
    water->copy = copy;
    water->cam = cam;
    water->scroll = 0.0f;
    water->scroll2 = 0.0f;
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x830015, 0x10000000, 2));
    water->wave = anim;
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x830016, 0x10000000, 2));
    water->wave2 = anim;
    fn_1_2845C(&water->model, 3);
    fn_1_28494(&water->model, 1);
    fn_1_28608(&water->model, water);
    Hu3DModelMatHookSet((water ? &water->model : (M753_MODEL *)NULL)->id, fn_1_634C);
    return water;
}

M753_MODEL *fn_1_60B4(M753_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            fn_1_28080(model, -1);
        }
        if (del > 0) {
            fn_1_1A83C(model);
        }
    }
    return model;
}

M753_WATER *fn_1_6114(M753_WATER *water, s16 del)
{
    if (water) {
        water->listener.vtbl = lbl_1_data_34C;
        if (&water->model && &water->model) {
            fn_1_28080(&water->model, -1);
        }
        fn_1_24028(&water->listener, 0);
        if (del > 0) {
            fn_1_1A83C(water);
        }
    }
    return water;
}

/* Scales a model's material colours by r, g and b. */
void fn_1_619C(void *unused, s16 modelId, float r, float g, float b)
{
    HU3D_MODEL *model = &Hu3DData[modelId];
    HSF_MATERIAL *mat = model->hsf->material;
    s32 num = model->hsf->materialNum;
    s32 i;

    for (i = 0; i < num; i++, mat++) {
        mat->color[0] = mat->color[0] * r;
        mat->color[1] = mat->color[1] * g;
        mat->color[2] = mat->color[2] * b;
    }
    model->ambR = r;
    model->ambG = g;
    model->ambB = b;
}

void fn_1_62B8(M753_WATER *water)
{
    water->scroll = water->scroll - 0.01f;
    if (water->scroll < 0.0f) {
        water->scroll = water->scroll + 1.0f;
    }
    water->scroll2 = water->scroll2 - 0.01f;
    if (water->scroll2 < 0.0f) {
        water->scroll2 = water->scroll2 + 1.0f;
    }
}

void fn_1_634C(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *mat)
{
    fn_1_638C(drawObj->model->hookData, drawObj, mat);
}

static const GXColor lbl_1_rodata_3A4 = { 0x64, 0xC8, 0xA0, 0x50 };
static const float lbl_1_rodata_3A8[2][3] = { { 0.01f, 0.0f, 0.0f }, { 0.0f, 0.01f, 0.0f } };
static const float lbl_1_rodata_3C0[2][3] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.01f, 0.0f } };

void fn_1_638C(M753_WATER *water, HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *mat)
{
    M753_SCRCOPY *copy = water->copy;
    GXColor color;
    Mtx proj;
    Mtx texMtx;
    Mtx trans;
    HU3D_CAMERA *cam;

    GXLoadTexObj(&copy->tex, GX_TEXMAP0);
    HuSprTexLoad(water->wave, 0, 1, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    HuSprTexLoad(water->wave2, 0, 3, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    color = lbl_1_rodata_3A4;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetCullMode(GX_CULL_BACK);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetNumTevStages(2);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_CPREV, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumTexGens(3);
    cam = Hu3DCamera;
    C_MTXLightPerspective(proj, cam->fov, cam->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXConcat(proj, drawObj->matrix, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX0, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    PSMTXTrans(trans, 0.0f, water->scroll, 0.0f);
    GXLoadTexMtxImm(trans, GX_TEXMTX1, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
    PSMTXTrans(trans, water->scroll2, water->scroll2, 0.0f);
    GXLoadTexMtxImm(trans, GX_TEXMTX2, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX2, GX_FALSE, GX_PTIDENTITY);
    GXSetNumIndStages(1);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD2, GX_TEXMAP3);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetIndTexMtx(GX_ITM_1, (float(*)[3])lbl_1_rodata_3A8, 0);
    GXSetIndTexMtx(GX_ITM_2, (float(*)[3])lbl_1_rodata_3C0, 0);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_1);
    GXSetTevIndWarp(GX_TEVSTAGE1, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_2);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
}

M753_VECTOR *fn_1_6774(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M753_VecData(vec)) {
            M753_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

void fn_1_67F8(M753_VECTOR *vec, u32 num, u8 *value)
{
    u8 *data;
    u8 *p;
    u32 n;

    if (num == 0) {
        return;
    }
    if (num > 0xFFFFFFFF) {
        fprintf(M753_STDERR, "vector length error\n");
        fn_800F6464();
    }
    data = fn_1_1A73C(num);
    if (data == NULL) {
        fprintf(M753_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    vec->data = data;
    vec->size = num;
    vec->cap = num;
    for (n = num, p = vec->data; n != 0; n--) {
        *p++ = *value;
    }
}

float lbl_1_bss_90;
float lbl_1_bss_94;
float lbl_1_bss_98;
float lbl_1_bss_9C;
M753_FIELD *lbl_1_bss_A0;
HuVecF lbl_1_data_2F0[2] = { { 0.0f, 500.0f, -200.0f }, { 0.0f, 500.0f, 200.0f } };
float lbl_1_data_308[4] = { 500.0f, 700.0f, 1000.0f, 1500.0f };

void fn_1_68F0(void)
{
    lbl_1_bss_90 = 0.27240694f;
    lbl_1_bss_94 = 60.000004f;
    lbl_1_bss_98 = -1000.0f;
    lbl_1_bss_9C = 300.0f;
    lbl_1_data_2F0[0].x = 0.0f;
    lbl_1_data_2F0[0].y = 500.0f;
    lbl_1_data_2F0[0].z = -200.0f;
    lbl_1_data_2F0[1].x = 0.0f;
    lbl_1_data_2F0[1].y = 500.0f;
    lbl_1_data_2F0[1].z = 200.0f;
    lbl_1_data_308[0] = 500.0f;
    lbl_1_data_308[1] = 700.0f;
    lbl_1_data_308[2] = 1000.0f;
    lbl_1_data_308[3] = 1500.0f;
}

M753_PTMF lbl_1_data_318 = { 0, -1, fn_1_4F94 };
M753_PTMF lbl_1_data_324 = { 0, -1, fn_1_4F94 };
/* The stage object shown for the result: the river bed. */
char lbl_1_data_330[12] = "kawasoko";
M753_PTMF lbl_1_data_33C = { 0, -1, fn_1_4F9C };
void *lbl_1_data_34C[4] = { NULL, NULL, fn_1_6114, fn_1_62B8 };
void *lbl_1_data_35C[9] = { NULL, NULL, fn_1_5BA4, fn_1_5D00, NULL, NULL, fn_1_6A64, fn_1_6A5C, fn_1_5D04 };
void *lbl_1_data_380[8] = { NULL, NULL, fn_1_6AC8, NULL, NULL, NULL, fn_1_6A54, NULL };
void *lbl_1_data_3A0[9] = { NULL, NULL, fn_1_4DD8, fn_1_4F3C, NULL, NULL, fn_1_6A4C, fn_1_6A44, fn_1_5140 };
/* ==== File 7 (0x6A44-0x77D0): the game's thunks and the camera director ==== */

#ifdef __MWERKS__
asm void fn_1_6A44(M753_EVRECV *recv, M753_EVMSG *msg)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_5140
}

asm M753_FIELD *fn_1_6A4C(M753_EVRECV *recv, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_4DD8
}

asm void *fn_1_6A54(M753_HOOKOBJ *hook, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_6AC8
}

asm void fn_1_6A5C(M753_HOOKOBJ *hook, Mtx view)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_5D04
}

asm M753_SCRCOPY *fn_1_6A64(M753_HOOKOBJ *hook, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_5BA4
}
#else
void fn_1_6A44(M753_EVRECV *recv, M753_EVMSG *msg)
{
    fn_1_5140((M753_FIELD *)((u8 *)recv - 0x10), msg);
}

M753_FIELD *fn_1_6A4C(M753_EVRECV *recv, s16 del)
{
    return fn_1_4DD8((M753_FIELD *)((u8 *)recv - 0x10), del);
}

void *fn_1_6A54(M753_HOOKOBJ *hook, s16 del)
{
    return fn_1_6AC8((M753_SCRCOPY *)((u8 *)hook - 0x10), del);
}

void fn_1_6A5C(M753_HOOKOBJ *hook, Mtx view)
{
    fn_1_5D04((M753_SCRCOPY *)((u8 *)hook - 0x10), view);
}

M753_SCRCOPY *fn_1_6A64(M753_HOOKOBJ *hook, s16 del)
{
    return fn_1_5BA4((M753_SCRCOPY *)((u8 *)hook - 0x10), del);
}
#endif

void *fn_1_6A6C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_A0 = NULL;
        if (del > 0) {
            fn_1_1A83C(obj);
        }
    }
    return obj;
}

/* The base destructor of the screen copy: a listener with a model drawn by its own hook. */
void *fn_1_6AC8(M753_SCRCOPY *obj, s16 del)
{
    if (obj) {
        obj->listener.vtbl = lbl_1_data_380;
        obj->hook.vtbl = lbl_1_data_380 + 4;
        fn_1_26534(&obj->hook, 0);
        fn_1_24028(&obj->listener, 0);
        if (del > 0) {
            fn_1_1A83C(obj);
        }
    }
    return obj;
}

ANIMDATA *fn_1_6B48(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    HuSprAnimLock(anim);
    return anim;
}

/* A value eased from one number to another over a number of steps. */

/* The camera director (0xF0; event id 5, lbl_1_bss_48): eases the camera between the three
 * views below. */


extern M753_CAMDIR *lbl_1_bss_48;
extern M753_PTMF lbl_1_data_438;
extern M753_PTMF lbl_1_data_444;
extern M753_PTMF lbl_1_data_450;
extern M753_PTMF lbl_1_data_45C;
extern M753_PTMF lbl_1_data_468;
extern M753_PTMF lbl_1_data_474;
extern void *lbl_1_data_480[];

/* The views: the opening view, the view over the rafts and the view of the winners' stand. */
const M753_CAMQUAT lbl_1_rodata_408[3] = {
    { { 674.0955f, 1637.2776f, 366.0095f }, { -0.41119015f, 0.34579366f, 0.17221285f, 0.8256466f } },
    { { -26.7165f, 2507.275f, 1240.4832f }, { -0.44511425f, -0.00536721f, -0.002667945f, 0.8954538f } },
    { { -10.732941f, 1237.4281f, 1482.9017f }, { -0.28370193f, -0.0007275678f, -0.0002152568f, 0.95891225f } },
};

M753_CAMDIR *fn_1_6B94(M753_CAMDIR *dir)
{
    lbl_1_bss_48 = dir;
    fn_1_23F4C(&dir->listener, 5);
    fn_1_1EA18(&dir->recv);
    dir->listener.vtbl = lbl_1_data_480;
    dir->recv.vtbl = lbl_1_data_480 + 4;
    fn_1_1DB98(&dir->dbg);
    dir->unk84 = 0;
    dir->unk88 = -1;
    dir->delay = 0;
    fn_1_7604(&dir->ease, 0.0f, 0);
    dir->pose0 = lbl_1_rodata_408[0];
    dir->pose1 = dir->pose0;
    dir->moving = TRUE;
    M753_SETSTATE(dir, lbl_1_data_438);
    fn_1_1EB20(&dir->recv, 0);
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 10.0f, 5000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    Hu3DBGColorSet(0, 0, 0);
    fn_1_1D434(&dir->view, (M753_CAMQUAT *)&lbl_1_rodata_408[0]);
    fn_1_1D434(&dir->dbg.cam, (M753_CAMQUAT *)&lbl_1_rodata_408[1]);
    fn_1_1BE58(&dir->view, 1);
    return dir;
}

M753_CAMDIR *fn_1_6DE0(M753_CAMDIR *dir, s16 del)
{
    if (dir) {
        dir->listener.vtbl = lbl_1_data_480;
        dir->recv.vtbl = lbl_1_data_480 + 4;
        fn_1_1EA34(&dir->recv, 0);
        fn_1_24028(&dir->listener, 0);
        if (dir) {
            lbl_1_bss_48 = NULL;
        }
        if (del > 0) {
            fn_1_1A83C(dir);
        }
    }
    return dir;
}

/* Each frame: runs the state, then moves the camera while a move is on. */
void fn_1_6E78(M753_CAMDIR *dir)
{
    if (fn_1_1A5F4(&dir->state)) {
        M753_CALLPTMF1(dir->state, dir);
    }
    if (dir->moving) {
        fn_1_6EDC(dir);
    }
}

void fn_1_6ED4(M753_CAMDIR *dir) { }

void fn_1_6ED8(M753_CAMDIR *dir) { }

/* Moves the camera between the two poses along an eased curve. */
void fn_1_6EDC(M753_CAMDIR *dir)
{
    float t = fn_1_7524(&dir->ease);
    double s = 1.0 - cos(3.141592653589793 * t);
    double sq = s * s;

    fn_1_1D538(&dir->cam, &dir->pose0, &dir->pose1, sq * 0.25);
    fn_1_1BE58(&dir->cam, 1);
}

/* Starts a move from where the camera is to target over sec seconds. */
void fn_1_6FA4(M753_CAMDIR *dir, const M753_CAMQUAT *target, float sec)
{
    fn_1_1D4D4(&dir->cam, &dir->pose0);
    dir->pose1.pos = target->pos;
    dir->pose1.rot = target->rot;
    fn_1_7648(&dir->ease, 0.0f, 1.0f, fn_1_7FC(sec));
}

/* Starts a move from where the camera is to view no over sec seconds. */
void fn_1_7054(M753_CAMDIR *dir, s32 no, float sec)
{
    fn_1_1D4D4(&dir->cam, &dir->pose0);
    dir->pose1.pos = lbl_1_rodata_408[no].pos;
    dir->pose1.rot = lbl_1_rodata_408[no].rot;
    fn_1_7648(&dir->ease, 0.0f, 1.0f, fn_1_7FC(sec));
}

/* Whether the move has finished. */
BOOL fn_1_7124(M753_CAMDIR *dir)
{
    return dir->ease.count > dir->ease.max;
}

/* After the start signal's delay, moves to the view over the rafts. */
void fn_1_7144(M753_CAMDIR *dir)
{
    u8 go = FALSE;

    if (dir->delay > 0 && --dir->delay == 0) {
        go = TRUE;
    }
    if (go) {
        fn_1_1D4D4(&dir->cam, &dir->pose0);
        dir->pose1.pos = lbl_1_rodata_408[1].pos;
        dir->pose1.rot = lbl_1_rodata_408[1].rot;
        fn_1_7648(&dir->ease, 0.0f, 1.0f, fn_1_7FC(1.2f));
        if (dir->ease.count > dir->ease.max) {
            M753_SETSTATE(dir, lbl_1_data_444);
        }
    }
}

void fn_1_7280(M753_CAMDIR *dir) { }

/* The result: jumps to the view of the winners' stand. */
void fn_1_7284(M753_CAMDIR *dir)
{
    dir->pose1.pos = lbl_1_rodata_408[2].pos;
    dir->pose1.rot = lbl_1_rodata_408[2].rot;
    M753_SETSTATE(dir, lbl_1_data_450);
}

void fn_1_7310(M753_CAMDIR *dir, M753_EVMSG *msg)
{
    switch (msg->p1) {
        case 0:
            dir->delay = fn_1_7FC(2.8f);
            M753_SETSTATE(dir, lbl_1_data_45C);
            break;
        case 4:
            dir->moving = FALSE;
            M753_SETSTATE(dir, lbl_1_data_468);
            break;
        case 9:
            dir->moving = TRUE;
            M753_SETSTATE(dir, lbl_1_data_474);
            break;
    }
}

/* The heading from a point toward the camera. */
float fn_1_7454(M753_CAMDIR *dir, HuVecF *pos)
{
    HuVecF d;

    PSVECSubtract(&dir->view.pos, pos, &d);
    PSVECNormalize(&d, &d);
    return M753_Heading(&d);
}

void *fn_1_74C8(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_48 = NULL;
        if (del > 0) {
            fn_1_1A83C(obj);
        }
    }
    return obj;
}

float fn_1_7524(M753_EASE *ease)
{
    float cur = ease->cur;
    if (ease->count <= ease->max) {
        double t = (double)++ease->count / (double)(ease->max + 1);
        cur = ease->from * (1.0 - t) + ease->to * t;
        ease->cur = cur;
    }
    return cur;
}

void fn_1_7604(M753_EASE *ease, float to, s32 num)
{
    fn_1_7648(ease, ease->cur, to, num);
}

void fn_1_7648(M753_EASE *ease, float from, float to, s32 num)
{
    ease->max = num;
    ease->count = 0;
    if (num == 0) {
        ease->cur = to;
        ease->from = to;
        ease->to = to;
    }
    else {
        ease->cur = from;
        ease->from = from;
        ease->to = to;
    }
}

float lbl_1_bss_A8;
float lbl_1_bss_AC;
float lbl_1_bss_B0;
float lbl_1_bss_B4;
M753_CAMDIR *lbl_1_bss_48;
HuVecF lbl_1_data_410[2] = { { 0.0f, 500.0f, -200.0f }, { 0.0f, 500.0f, 200.0f } };
float lbl_1_data_428[4] = { 500.0f, 700.0f, 1000.0f, 1500.0f };

void fn_1_767C(void)
{
    lbl_1_bss_A8 = 0.27240694f;
    lbl_1_bss_AC = 60.000004f;
    lbl_1_bss_B0 = -1000.0f;
    lbl_1_bss_B4 = 300.0f;
    lbl_1_data_410[0].x = 0.0f;
    lbl_1_data_410[0].y = 500.0f;
    lbl_1_data_410[0].z = -200.0f;
    lbl_1_data_410[1].x = 0.0f;
    lbl_1_data_410[1].y = 500.0f;
    lbl_1_data_410[1].z = 200.0f;
    lbl_1_data_428[0] = 500.0f;
    lbl_1_data_428[1] = 700.0f;
    lbl_1_data_428[2] = 1000.0f;
    lbl_1_data_428[3] = 1500.0f;
}

M753_PTMF lbl_1_data_438 = { 0, -1, fn_1_6ED4 };
M753_PTMF lbl_1_data_444 = { 0, -1, fn_1_6ED4 };
M753_PTMF lbl_1_data_450 = { 0, -1, fn_1_6ED4 };
M753_PTMF lbl_1_data_45C = { 0, -1, fn_1_7144 };
M753_PTMF lbl_1_data_468 = { 0, -1, fn_1_6ED4 };
M753_PTMF lbl_1_data_474 = { 0, -1, fn_1_7284 };
void *lbl_1_data_480[10] = { NULL, NULL, fn_1_6DE0, fn_1_6E78, NULL, NULL, fn_1_77D8, fn_1_77D0, fn_1_7310, NULL };
/* ==== File 8 (0x77D0-0x8E44): the camera thunks and the controllers ==== */

#ifdef __MWERKS__
asm void fn_1_77D0(M753_EVRECV *recv, M753_EVMSG *msg)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_7310
}

asm M753_CAMDIR *fn_1_77D8(M753_EVRECV *recv, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_6DE0
}
#else
void fn_1_77D0(M753_EVRECV *recv, M753_EVMSG *msg)
{
    fn_1_7310((M753_CAMDIR *)((u8 *)recv - 0x10), msg);
}

M753_CAMDIR *fn_1_77D8(M753_EVRECV *recv, s16 del)
{
    return fn_1_6DE0((M753_CAMDIR *)((u8 *)recv - 0x10), del);
}
#endif

/* A controller's reading for the frame. */

/* A controller: fills in its reading each frame (vtbl[3]). */

/* The pad controller (0x4C). */

/* The computer controller (0xB4): runs from the nearest jumping ball and jumps, until a time
 * set by its level; otherwise it wanders. */

/* How a ball stands, as the ball keeper lists it (0x1C). */

/* Bounds of the rafts (min z, min x, max z, max x). */

extern void *lbl_1_data_558[];
extern void *lbl_1_data_580[];
extern void *lbl_1_data_594[];
extern M753_PTMF lbl_1_data_50C;
extern M753_PTMF lbl_1_data_518;
extern M753_PTMF lbl_1_data_524;
extern HuVecF lbl_1_data_4D0[5];
extern struct M753_BALLS_s *lbl_1_bss_64;

static inline void M753_CtrlInit(M753_CTRL *ctrl, struct M753_GPLAYER_s *player)
{
    ctrl->vtbl = lbl_1_data_594;
    ctrl->player = player;
    fn_1_1AC48(&ctrl->pad, 1, 0.0f);
}

void fn_1_77E0(M753_CTRL *ctrl)
{
    ctrl->in.x = 0.0f;
    ctrl->in.y = 0.0f;
    ctrl->in.mag = 0.0f;
    ((void (*)(M753_CTRL *, M753_PADIN *))ctrl->vtbl[3])(ctrl, &ctrl->in);
}

M753_PADCTRL *fn_1_7850(M753_PADCTRL *ctrl, struct M753_GPLAYER_s *player)
{
    M753_CtrlInit(&ctrl->base, player);
    ctrl->base.vtbl = lbl_1_data_580;
    ctrl->padNo = GwPlayerConf[player->playerNo].padNo;
    return ctrl;
}

void fn_1_78EC(M753_PADCTRL *ctrl, M753_PADIN *input)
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

M753_COMCTRL *fn_1_7B50(M753_COMCTRL *com, struct M753_GPLAYER_s *player, s32 side, s32 level)
{
    M753_CtrlInit(&com->base, player);
    fn_1_1EA18(&com->recv);
    com->base.vtbl = lbl_1_data_558;
    com->recv.vtbl = lbl_1_data_558 + 5;
    com->unk7C = 0;
    com->unk80 = 0;
    com->unk84 = 1;
    com->wandering = 0;
    com->giveUp = 0;
    com->level = level;
    com->wait = 0;
    com->target = 0;
    fn_1_1EB20(&com->recv, 0);
    com->padNo = GwPlayerConf[player->playerNo].padNo;
    com->side = side;
    com->base.mgPlayer = player->mgPlayer;
    com->stick.x = 0.0f;
    com->stick.y = 0.0f;
    com->stick.z = 0.0f;
    fn_1_7D00(com);
    M753_SETSTATE(com, lbl_1_data_50C);
    return com;
}

void fn_1_7CD8(M753_COMCTRL *com)
{
    fn_1_7D2C(com);
}

void fn_1_7D00(M753_COMCTRL *com)
{
    com->unk94[0] = 0;
    com->unk94[1] = 0;
    com->unk94[2] = 0;
    com->unk94[3] = 0;
    com->unk94[4] = 0;
}

/* Each frame: runs the state and steers the pad toward the stick it chose. */
void fn_1_7D2C(M753_COMCTRL *com)
{
    com->unk94[0] = 0;
    com->unk94[1] = 0;
    com->unk94[2] = 0;
    com->unk94[3] = 0;
    com->unk94[4] = 0;
    fn_1_1B010(&com->base.pad, com->base.mgPlayer);
    if (fn_1_1A5F4(&com->state)) {
        M753_CALLPTMF1(com->state, com);
    }
    fn_1_1ADE0(&com->base.pad, &com->stick, 0.1f);
}

void fn_1_7DC0(M753_COMCTRL *com) { }

static const HuVecF lbl_1_rodata_514 = { 0.0f, 0.0f, 0.0f };
static const HuVecF lbl_1_rodata_520 = { 0.0f, 0.0f, 0.0f };
static const HuVecF lbl_1_rodata_52C = { 0.0f, 0.0f, 0.0f };

/* Playing: picks the stick for the frame. */
void fn_1_7DC4(M753_COMCTRL *com)
{
    M753_JUDGE *judge = lbl_1_bss_1C;
    M753_JSIDE *side = &judge->sides[com->side];
    HuVecF a = lbl_1_rodata_514;
    HuVecF b = lbl_1_rodata_520;
    HuVecF c;

    b.x = side->pos.x;
    b.z = side->pos.z;
    c = lbl_1_rodata_52C;
    fn_1_7FF8(com);
}

void fn_1_7E90(M753_COMCTRL *com) { }

void fn_1_7E94(M753_COMCTRL *com) { }

void fn_1_7E98(M753_COMCTRL *com) { }

void fn_1_7E9C(M753_COMCTRL *com, M753_EVMSG *msg)
{
    M753_JUDGE *judge = lbl_1_bss_1C;

    switch (msg->p1) {
        case 0:
            com->home = judge->sides[com->side].pos;
            break;
        case 4:
            com->wait = fn_1_7FC(1.0f);
            M753_SETSTATE(com, lbl_1_data_518);
            break;
        case 9:
            com->stick.x = 0.0f;
            com->stick.y = 0.0f;
            com->stick.z = 0.0f;
            M753_SETSTATE(com, lbl_1_data_524);
            break;
    }
}

/* How long each level keeps watching for balls, in seconds. */
const float lbl_1_rodata_4E0[4] = { 12.0f, 20.0f, 28.0f, 100.0f };
static const HuVecF lbl_1_rodata_53C = { 0.0f, 0.0f, 0.0f };
static const HuVecF lbl_1_rodata_548 = { 0.0f, 0.0f, 0.0f };
static const HuVecF lbl_1_rodata_554 = { 0.0f, 0.0f, 0.0f };
static const HuVecF lbl_1_rodata_560 = { 0.0f, 0.0f, 0.0f };

/* Picks the stick: away from the nearest jumping ball within reach (and a jump), kept on the
 * rafts, until the level's time is up; otherwise toward a random point near the middle, picking
 * a new one on arrival. */
void fn_1_7FF8(M753_COMCTRL *com)
{
    M753_JUDGE *judge = lbl_1_bss_1C;
    M753_JSIDE *side = &judge->sides[com->side];
    float best = 10000.0f;
    float unused = 300.0f;
    s32 target = 0;
    s32 count = 0;
    u8 found = FALSE;
    HuVecF stick = lbl_1_rodata_53C;
    HuVecF unused2 = lbl_1_rodata_548;
    s32 i;
    M753_ITEMINFO info;
    float dist;
    s32 k;
    HuVecF dir;
    HuVecF from;
    float x;
    float z;

    if (!com->giveUp && judge->frame * 0.016666666666666666 >= lbl_1_rodata_4E0[com->level]) {
        found = FALSE;
        com->giveUp = TRUE;
    }
    if (!com->giveUp) {
        for (i = 0; i < 14; i++) {
            info = fn_1_D804(lbl_1_bss_64, i);
            dist = sqrtf(PSVECSquareDistance(&info.pos, &side->pos));
            if (info.kind == 2 && !(dist >= 500.0f)) {
                count++;
                if (best > dist) {
                    best = dist;
                    target = i;
                    side->unk20 = target;
                    com->target = i;
                    found = TRUE;
                    com->unk84 = 0;
                    com->wandering = 0;
                }
            }
        }
    }
    if (found) {
        k = 0;
        info = fn_1_D804(lbl_1_bss_64, target);
        PSVECSubtract(&side->pos, &info.pos, &stick);
        PSVECAdd(&stick, &lbl_1_data_4D0[k], &stick);
        PSVECNormalize(&stick, &stick);
        if (info.pos.z > side->pos.z) {
            if (side->pos.z < -800.0f) {
                stick.z += 1.0f;
            }
            else {
                stick.z -= 1.0f;
            }
        }
        else if (side->pos.z > 250.0f) {
            stick.z -= 1.0f;
        }
        else {
            stick.z += 1.0f;
        }
        if (side->pos.x + stick.x >= 150.0f) {
            stick.x = -1.0f;
        }
        if (side->pos.x + stick.x <= -150.0f) {
            stick.x = 1.0f;
        }
        PSVECNormalize(&stick, &stick);
        PSVECScale(&stick, &stick, 9.333333f);
    }
    else {
        dir = lbl_1_rodata_554;
        from = lbl_1_rodata_560;
        from.x = side->pos.x;
        from.z = side->pos.z;
        if (side->bumped) {
            z = 100.0f * fn_1_2B8CC(-9.0f, 2.0f);
            x = 100.0f * fn_1_2B8CC(-2.0f, 2.0f);
            com->wander.x = x;
            com->wander.y = 0.0f;
            com->wander.z = z;
            side->bumped = 0;
            com->wandering = 1;
        }
        if (!com->wandering) {
            z = 100.0f * fn_1_2B8CC(-9.0f, 2.0f);
            x = 100.0f * fn_1_2B8CC(-2.0f, 2.0f);
            com->wander.x = x;
            com->wander.y = 0.0f;
            com->wander.z = z;
            com->wandering = 1;
        }
        else {
            PSVECSubtract(&com->wander, &from, &dir);
            PSVECNormalize(&dir, &dir);
            PSVECScale(&dir, &dir, 9.333333f);
            dist = sqrtf(PSVECSquareDistance(&from, &com->wander));
            if (dist < 100.0) {
                dir.x = 0.0f;
                dir.y = 0.0f;
                dir.z = 0.0f;
                com->wandering = 0;
            }
            stick = dir;
        }
    }
    if (found && count >= 1) {
        fn_1_1ADC0(&com->base.pad);
    }
    com->stick = stick;
}

static const M753_BOX lbl_1_rodata_5C0 = { 0.0f, 0.0f, 0.0f, 0.0f };

/* Which edge of the rafts a step of vel would cross: 1 front, 2 left, 3 back, 4 right, or 0. */
s32 fn_1_89BC(M753_COMCTRL *com, HuVecF *vel)
{
    M753_JUDGE *judge = lbl_1_bss_1C;
    M753_JSIDE *side = &judge->sides[com->side];
    HuVecF step = *vel;
    HuVecF pos = side->pos;
    s32 edge = 0;
    M753_BOX box = lbl_1_rodata_5C0;

    box.minZ = -1050.0f;
    box.minX = -200.0f;
    box.maxZ = 370.0f;
    box.maxX = 200.0f;
    PSVECScale(&step, &step, 60.0f);
    PSVECAdd(&pos, &step, &pos);
    if (pos.z < box.minZ) {
        edge = 1;
        return edge;
    }
    if (pos.x < box.minX) {
        edge = 2;
        return edge;
    }
    if (pos.z > box.maxZ) {
        edge = 3;
        return edge;
    }
    if (pos.x > box.maxX) {
        edge = 4;
        return edge;
    }
    return edge;
}

M753_COMCTRL *fn_1_8B4C(M753_COMCTRL *com, s16 del)
{
    if (com) {
        com->base.vtbl = lbl_1_data_558;
        com->recv.vtbl = lbl_1_data_558 + 5;
        fn_1_1EA34(&com->recv, 0);
        if (com) {
            com->base.vtbl = lbl_1_data_594;
            fn_1_1ACDC(&com->base.pad, -1);
        }
        if (del > 0) {
            fn_1_1A83C(com);
        }
    }
    return com;
}

M753_CTRL *fn_1_8BE0(M753_CTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->vtbl = lbl_1_data_594;
        fn_1_1ACDC(&ctrl->pad, -1);
        if (del > 0) {
            fn_1_1A83C(ctrl);
        }
    }
    return ctrl;
}

void fn_1_8C44(M753_CTRL *ctrl) { }

M753_PADCTRL *fn_1_8C48(M753_PADCTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.vtbl = lbl_1_data_580;
        if (ctrl) {
            ctrl->base.vtbl = lbl_1_data_594;
            fn_1_1ACDC(&ctrl->base.pad, -1);
        }
        if (del > 0) {
            fn_1_1A83C(ctrl);
        }
    }
    return ctrl;
}

float lbl_1_bss_B8;
float lbl_1_bss_BC;
float lbl_1_bss_C0;
float lbl_1_bss_C4;
float lbl_1_bss_C8;
float lbl_1_bss_CC;
HuVecF lbl_1_data_4A8[2] = { { 0.0f, 500.0f, -200.0f }, { 0.0f, 500.0f, 200.0f } };
float lbl_1_data_4C0[4] = { 500.0f, 700.0f, 1000.0f, 1500.0f };

void fn_1_8CC0(void)
{
    lbl_1_bss_B8 = 0.27240694f;
    lbl_1_bss_BC = 60.000004f;
    lbl_1_bss_C0 = -1000.0f;
    lbl_1_bss_C4 = 300.0f;
    lbl_1_data_4A8[0].x = 0.0f;
    lbl_1_data_4A8[0].y = 500.0f;
    lbl_1_data_4A8[0].z = -200.0f;
    lbl_1_data_4A8[1].x = 0.0f;
    lbl_1_data_4A8[1].y = 500.0f;
    lbl_1_data_4A8[1].z = 200.0f;
    lbl_1_data_4C0[0] = 500.0f;
    lbl_1_data_4C0[1] = 700.0f;
    lbl_1_data_4C0[2] = 1000.0f;
    lbl_1_data_4C0[3] = 1500.0f;
    lbl_1_bss_C8 = 100.0f;
    lbl_1_bss_CC = 1000.0f;
}

/* Small nudges added to the way away from a ball (the first one is used). */
HuVecF lbl_1_data_4D0[5] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -1.0f }, { -1.0f, 0.0f, 0.0f } };
M753_PTMF lbl_1_data_50C = { 0, -1, fn_1_7DC0 };
M753_PTMF lbl_1_data_518 = { 0, -1, fn_1_7DC4 };
M753_PTMF lbl_1_data_524 = { 0, -1, fn_1_7DC0 };
void *lbl_1_data_558[10] = { NULL, NULL, fn_1_8B4C, fn_1_7CD8, fn_1_8C44, NULL, NULL, fn_1_8E4C, fn_1_8E44, fn_1_7E9C };
void *lbl_1_data_580[5] = { NULL, NULL, fn_1_8C48, fn_1_78EC, fn_1_8C44 };
void *lbl_1_data_594[5] = { NULL, NULL, fn_1_8BE0, NULL, fn_1_8C44 };
/* ==== File 9 (0x8E44-0x9B2C): the controller thunks and the factory ==== */

#ifdef __MWERKS__
asm void fn_1_8E44(M753_EVRECV *recv, M753_EVMSG *msg)
{
    nofralloc
    subi r3, r3, 0x48
    b fn_1_7E9C
}

asm M753_COMCTRL *fn_1_8E4C(M753_EVRECV *recv, s16 del)
{
    nofralloc
    subi r3, r3, 0x48
    b fn_1_8B4C
}
#else
void fn_1_8E44(M753_EVRECV *recv, M753_EVMSG *msg)
{
    fn_1_7E9C((M753_COMCTRL *)((u8 *)recv - 0x48), msg);
}

M753_COMCTRL *fn_1_8E4C(M753_EVRECV *recv, s16 del)
{
    return fn_1_8B4C((M753_COMCTRL *)((u8 *)recv - 0x48), del);
}
#endif

ANIMDATA *fn_1_8E54(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    return anim;
}


static inline void M753_FactoryAnimAdd(M753_FACTORY *factory, u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    fn_1_230C(&factory->anims, (u32 *)factory->anims.data + factory->anims.size, 1, (u32 *)&anim);
}

M753_FACTORY *fn_1_8E98(M753_FACTORY *factory)
{
    lbl_1_bss_28 = factory;
    M753_VecInit(&factory->anims);
    M753_VecInit(&factory->spots);
    M753_VecInit(&factory->sizes);
    M753_FactoryAnimAdd(factory, 0x830017);
    M753_FactoryAnimAdd(factory, 0x830018);
    M753_FactoryAnimAdd(factory, 0x830019);
    return factory;
}

M753_VECTOR *fn_1_9044(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1A83C(vec->data);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

M753_VECTOR *fn_1_90D8(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1A83C(vec->data);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

M753_VECTOR *fn_1_9164(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1A83C(vec->data);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

M753_VECTOR *fn_1_91F8(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1A83C(vec->data);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

M753_FACTORY *fn_1_9284(M753_FACTORY *factory, s16 del)
{
    if (factory) {
        if (&factory->sizes && &factory->sizes && &factory->sizes && factory->sizes.data) {
            fn_1_1A83C(factory->sizes.data);
        }
        if (&factory->spots && &factory->spots) {
            fn_1_4404(&factory->spots, 0);
        }
        if (factory && factory && factory && factory->anims.data) {
            fn_1_1A83C(factory->anims.data);
        }
        if (factory) {
            lbl_1_bss_28 = NULL;
        }
        if (del > 0) {
            fn_1_1A83C(factory);
        }
    }
    return factory;
}

/* Makes the camera director. */
void fn_1_9390(M753_FACTORY *factory)
{
    M753_CAMDIR *dir = fn_1_1A73C(sizeof(M753_CAMDIR));
    if (dir) {
        dir = fn_1_6B94(dir);
    }
}

/* Makes the field and the water. */
void fn_1_93D4(M753_FACTORY *factory)
{
    M753_FIELD *field;
    M753_WATER *water;

    Hu3DBGColorSet(0, 0, 0);
    Hu3DFogSet(3200.0f, 12000.0f, 255, 255, 255);
    field = fn_1_1A73C(sizeof(M753_FIELD));
    if (field) {
        field = fn_1_47C8(field);
    }
    water = fn_1_1A73C(sizeof(M753_WATER));
    if (water) {
        water = fn_1_5E1C(water, 0);
    }
}

/* Makes the two players, in the order of their groups. */
void fn_1_947C(M753_FACTORY *factory)
{
    s32 order[2];
    M753_GPLAYER *player;
    s32 i;

    fn_1_154C8(order);
    for (i = 0; i < 2; i++) {
        player = fn_1_1A73C(sizeof(M753_GPLAYER));
        if (player) {
            player = fn_1_9B88(player, i, order[i]);
        }
    }
}

static const HuVecF lbl_1_rodata_618 = { 0.0f, 500.0f, -1700.0f };
static const HuVecF lbl_1_rodata_624 = { 0.0f, 0.0f, 0.0f };

/* Makes the stage with its spectators, the ball keeper and the host. */
void fn_1_94F4(M753_FACTORY *factory)
{
    M753_STAGE *stage;
    M753_BALLS *balls;
    HuVecF pos;
    HuVecF rot;
    M753_HOST *host;

    stage = fn_1_1A73C(sizeof(M753_STAGE));
    if (stage) {
        stage = fn_1_29D0(stage);
    }
    balls = fn_1_1A73C(sizeof(M753_BALLS));
    if (balls) {
        balls = fn_1_D0CC(balls);
    }
    pos = lbl_1_rodata_618;
    rot = lbl_1_rodata_624;
    host = fn_1_1A73C(sizeof(M753_HOST));
    if (host) {
        host = fn_1_B48(host, &pos, &rot);
    }
}

/* Makes the round timer. */
void fn_1_95D0(M753_FACTORY *factory)
{
    M753_ROUND *timer = fn_1_1A73C(sizeof(M753_ROUND));
    if (timer) {
        timer = fn_1_CBE8(timer);
    }
}

/* Where the two players start, and how far each may stray from it. */
static const M753_VEC2 lbl_1_rodata_630 = { { { -870.0f, 0.0f, -1050.0f }, { 800.0f, 0.0f, 450.0f } } };
static const M753_F2 lbl_1_rodata_648 = { { 300.0f, 300.0f } };

/* Makes the effects at each place of the effects scene file (two of each kind per place), and
 * lists the two start places. */
void fn_1_9614(M753_FACTORY *factory)
{
    M753_MODEL *model;
    M753_MODEL *scene;
    s16 id;
    HSF_DATA *hsf;
    HSF_OBJECT *obj;
    s32 j;
    HuVecF pos;
    HuVecF scale;
    HuVecF rot;
    s32 k;
    M753_VEC2 spots;
    M753_F2 sizes;
    s32 i;

    model = fn_1_1A73C(sizeof(M753_MODEL));
    if (model) {
        model = fn_1_27C1C(model, 0x830007);
    }
    scene = model;
    id = scene->id;
    hsf = Hu3DData[id].hsf;
    obj = hsf->object;
    for (j = 0; j < hsf->objectNum; j++, obj++) {
        if (0.0f != obj->mesh.base.pos.x || 0.0f != obj->mesh.base.pos.z) {
            pos.x = obj->mesh.base.pos.x;
            pos.y = obj->mesh.base.pos.y;
            pos.z = obj->mesh.base.pos.z;
            scale.x = obj->mesh.base.scale.x;
            scale.y = obj->mesh.base.scale.y;
            scale.z = obj->mesh.base.scale.z;
            rot.x = obj->mesh.base.rot.x;
            rot.y = obj->mesh.base.rot.y;
            rot.z = obj->mesh.base.rot.z;
            for (k = 0; k < 2; k++) {
                void *a = fn_1_1A73C(0x48);
                void *b;
                if (a) {
                    a = fn_1_12134(a, k, &pos, &scale, &rot);
                }
                b = fn_1_1A73C(0x4C);
                if (b) {
                    b = fn_1_1339C(b, k, &pos, &rot, &scale);
                }
            }
        }
    }
    if (scene) {
        if (scene) {
            fn_1_28080(scene, -1);
        }
        fn_1_1A83C(scene);
    }
    spots = lbl_1_rodata_630;
    sizes = lbl_1_rodata_648;
    for (i = 0; i < 2; i++) {
        fn_1_3E54(&factory->spots, (HuVecF *)factory->spots.data + factory->spots.size, 1, &spots.v[i]);
        fn_1_230C(&factory->sizes, (u32 *)factory->sizes.data + factory->sizes.size, 1, (u32 *)&sizes.v[i]);
    }
}

HuVecF fn_1_993C(M753_FACTORY *factory, s32 i)
{
    return ((HuVecF *)factory->spots.data)[i];
}

float fn_1_9980(M753_FACTORY *factory, s32 i)
{
    return ((float *)factory->sizes.data)[i];
}

s32 fn_1_99BC(M753_FACTORY *factory)
{
    return factory->spots.size;
}

float lbl_1_bss_D0;
float lbl_1_bss_D4;
float lbl_1_bss_D8;
float lbl_1_bss_DC;
M753_FACTORY *lbl_1_bss_28;
HuVecF lbl_1_data_5A8[2] = { { 0.0f, 500.0f, -200.0f }, { 0.0f, 500.0f, 200.0f } };
float lbl_1_data_5C0[4] = { 500.0f, 700.0f, 1000.0f, 1500.0f };

void fn_1_99D8(void)
{
    lbl_1_bss_D0 = 0.27240694f;
    lbl_1_bss_D4 = 60.000004f;
    lbl_1_bss_D8 = -1000.0f;
    lbl_1_bss_DC = 300.0f;
    lbl_1_data_5A8[0].x = 0.0f;
    lbl_1_data_5A8[0].y = 500.0f;
    lbl_1_data_5A8[0].z = -200.0f;
    lbl_1_data_5A8[1].x = 0.0f;
    lbl_1_data_5A8[1].y = 500.0f;
    lbl_1_data_5A8[1].z = 200.0f;
    lbl_1_data_5C0[0] = 500.0f;
    lbl_1_data_5C0[1] = 700.0f;
    lbl_1_data_5C0[2] = 1000.0f;
    lbl_1_data_5C0[3] = 1500.0f;
}
/* ==== File 10 (0x9B2C-0xCB90): the players ==== */



extern void *lbl_1_data_734[];
extern M753_PTMF lbl_1_data_6A8;
extern M753_PTMF lbl_1_data_6B4;
extern M753_PTMF lbl_1_data_6C0;
extern M753_PTMF lbl_1_data_6CC;
extern M753_PTMF lbl_1_data_704;
extern M753_PTMF lbl_1_data_710;
extern M753_PTMF lbl_1_data_71C;
extern M753_PTMF lbl_1_data_728;
extern float lbl_1_bss_E4;
extern HuVecF lbl_1_data_660[2];
extern HuVecF lbl_1_data_678[2];
extern HuVecF lbl_1_data_690[2];

void *fn_1_9B2C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_28 = NULL;
        if (del > 0) {
            fn_1_1A83C(obj);
        }
    }
    return obj;
}

/* Sets motion no unless it is playing already (or always, with mode). */
static inline void M753_PlayerMotSet(M753_GPLAYER *player, s32 no, u8 mode, u8 once, float shift)
{
    s16 *mot;
    s16 motId;
    u32 attr;

    if (player->motNo != no || mode) {
        mot = fn_1_C018(&player->mots, no);
        motId = *mot;
        CharModelAttrSet(player->charId, 0x40000002);
        if (mode == 1) {
            CharMotionSet(player->charId, motId);
        }
        else {
            if (!once) {
                attr = 0x40000001;
            }
            else {
                attr = 0;
            }
            CharMotionShiftSet(player->charId, motId, 0.0f, shift, attr);
        }
        CharMotionSpeedSet(player->charId, 1.0f);
        player->motNo = no;
    }
}

/* Puts the actor back at the player's place, standing still. */
static inline void M753_PlayerActorReset(M753_GPLAYER *player)
{
    HuVecF zero = { 0.0f, 0.0f, 0.0f };
    MGACTOR *actor;

    MgActorPosSetHit(player->mgPlayer, &player->pos);
    MgActorPosSet(player->mgPlayer->actor, &player->pos);
    Hu3DModelPosSetV(player->modelId, &player->pos);
    Hu3DModelRotSet(player->modelId, 0.0f, player->rotY, 0.0f);
    MgActorRotYSet(player->mgPlayer->actor, player->rotY);
    MgPlayerModeAttrReset(player->mgPlayer, 0x1F);
    MgPlayerAttrReset(player->mgPlayer, 0x304);
    Hu3DModelScaleSet(player->modelId, 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrReset(player->modelId, 1);
    player->mgPlayer->stunType = 0;
    player->mgPlayer->stunAngle = 0.0f;
    player->mgPlayer->stunTime = 0.0f;
    player->mgPlayer->actor->rotY = 0.0f;
    player->mgPlayer->actor->velY = 0.0f;
    player->mgPlayer->actor->terminalVelY = 0.0f;
    actor = player->mgPlayer->actor;
    actor->forceA = zero;
    actor = player->mgPlayer->actor;
    actor->forceB = zero;
}

static const HuVecF lbl_1_rodata_738 = { 0.0f, 0.0f, -60.000004f };

/* Leaves a wake ring at the player every 0.2 s. */
static inline void M753_PlayerWake(M753_GPLAYER *player, HuVecF *base)
{
    HuVecF pos = *base;
    HuVecF ofs = lbl_1_rodata_738;
    HuVecF at;
    Mtx m;

    PSMTXRotRad(m, 'y', 0.017453292f * player->rot.y);
    PSMTXMultVec(m, &ofs, &at);
    PSVECAdd(&pos, &at, &at);
    player->wakeTime = player->wakeTime + 0.016666666666666666;
    if (player->wakeTime > 0.2f) {
        fn_1_12D80(player->wakes[player->wake], &pos, &player->rot, 1.0f);
        player->wake++;
        player->wake = player->wake % 3;
        player->wakeTime = 0.0f;
    }
}

M753_GPLAYER *fn_1_9B88(M753_GPLAYER *player, s32 index, s32 playerNo)
{
    M753_PLRPARAM param;
    struct M753_CTRL_s *ctrl;
    struct M753_CTRL_s *old;
    HuVecF *start;
    s32 i;
    void *wake;

    fn_1_23F4C(&player->listener, 1);
    fn_1_1EA18(&player->recv);
    player->listener.vtbl = lbl_1_data_734;
    player->recv.vtbl = lbl_1_data_734 + 4;
    player->model = NULL;
    player->timer = 0;
    fn_1_C7C4(&player->list);
    player->playerNo = playerNo;
    player->index = index;
    player->phase = 0;
    player->dir = 1;
    player->trail = 30;
    player->onRafts = TRUE;
    player->safe = FALSE;
    player->wait = 0;
    player->ctrl = NULL;
    player->motNo = -1;
    M753_VecInit(&player->mots);
    player->charNo = GwPlayerConf[player->playerNo].charNo;
    fn_1_1EB20(&player->recv, 0);
    M753_SETSTATE(player, lbl_1_data_6A8);
    param.height = 150.0f;
    param.radius = lbl_1_bss_E4;
    param.param = player->index;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = fn_1_BD7C;
    param.correctHook = 0;
    player->mgPlayer = MgPlayerCreate(playerNo, (MGACTOR_PARAM *)&param, 4, 1, 0x23, NULL);
    player->modelId = player->mgPlayer->actor->mdlId;
    player->charId = player->mgPlayer->charNo;
    Hu3DModelShadowSet(player->modelId);
    Hu3DModelLayerSet(player->modelId, 7);
    CharEffectLayerSet(7);
    CharModelVoiceFlagSet(player->charNo, 1);
    Hu3DModelCameraSet(player->modelId, 1);
    player->rot.x = 0.0f;
    player->rot.y = 0.0f;
    player->rot.z = 0.0f;
    start = &lbl_1_data_660[player->index];
    player->pos.x = start->x;
    player->pos.y = start->y;
    player->pos.z = start->z;
    player->rotY = -180.0 * player->index;
    player->unk7C = 0;
    MgActorPosSetHit(player->mgPlayer, &player->pos);
    Hu3DModelPosSetV(player->modelId, &player->pos);
    Hu3DModelRotSet(player->modelId, 0.0f, player->rotY, 0.0f);
    MgActorRotYSet(player->mgPlayer->actor, player->rotY);
    MgPlayerVibrateCreate(player->mgPlayer);
    MgPlayerDespawnSet(player->mgPlayer->actor);
    MgPlayerAttrSet(player->mgPlayer, 1);
    ctrl = fn_1_A260(player, playerNo);
    if (player->ctrl != ctrl) {
        old = player->ctrl;
        if (old) {
            old = ((struct M753_CTRL_s *(*)(struct M753_CTRL_s *, s16))old->vtbl[2])(old, 1);
        }
        player->ctrl = ctrl;
    }
    player->mots.size = 0;
    fn_1_A684(player, 0xB00000);
    fn_1_A684(player, 0xB00001);
    fn_1_A684(player, 0xB00002);
    fn_1_A684(player, 0xB00003);
    fn_1_A684(player, 0xB00004);
    fn_1_A684(player, 0xB00017);
    fn_1_A684(player, 0xAA0020);
    fn_1_A684(player, 0xB00022);
    fn_1_A684(player, 0xAA0031);
    fn_1_A684(player, 0xB0001F);
    fn_1_A684(player, 0xB00018);
    fn_1_A684(player, 0xB0001B);
    MgActorColMaskSet(player->mgPlayer->actor, 0x1F);
    CharMotionDataClose(player->charId);
    MgPlayerColAttrSet(player->mgPlayer, 0x200);
    MgPlayerColAttrSet(player->mgPlayer, 0x10);
    MgPlayerColAttrSet(player->mgPlayer, 2);
    MgPlayerColAttrSet(player->mgPlayer, 0x40);
    MgPlayerColAttrSet(player->mgPlayer, 0x80);
    for (i = 0; i < 3; i++) {
        wake = fn_1_1A73C(0x3C);
        if (wake) {
            wake = fn_1_12C24(wake, 1);
        }
        player->wakes[i] = wake;
    }
    player->wake = 0;
    player->wakeTime = 0.0f;
    CharModelStepSet(player->charId, 1);
    return player;
}

M753_GPLAYER *fn_1_A084(M753_GPLAYER *player, s16 del)
{
    s32 i;
    M753_LISTENER *wake;
    struct M753_CTRL_s *ctrl;
    M753_DLNODE *first;
    M753_DLNODE *last;
    M753_DLNODE *result;
    M753_MODEL *model;

    if (player) {
        player->listener.vtbl = lbl_1_data_734;
        player->recv.vtbl = lbl_1_data_734 + 4;
        for (i = 0; i < 3; i++) {
            wake = (M753_LISTENER *)player->wakes[i];
            if (wake) {
                wake = ((M753_LISTENER *(*)(M753_LISTENER *, s16))wake->vtbl[2])(wake, 1);
            }
        }
        MgPlayerColDisable(player->mgPlayer->actor);
        if (&player->mots && &player->mots && &player->mots && player->mots.data) {
            fn_1_1A83C(player->mots.data);
        }
        if (&player->ctrl) {
            ctrl = player->ctrl;
            if (ctrl) {
                ctrl = ((struct M753_CTRL_s *(*)(struct M753_CTRL_s *, s16))ctrl->vtbl[2])(ctrl, 1);
            }
        }
        if (&player->list && &player->list && &player->list) {
            first = player->list.head.next;
            last = &player->list.head;
            fn_1_C6E8(&result, &player->list, &first, &last);
        }
        if (&player->model) {
            model = player->model;
            if (model) {
                if (model) {
                    fn_1_28080(model, -1);
                }
                fn_1_1A83C(model);
            }
        }
        fn_1_1EA34(&player->recv, 0);
        fn_1_24028(&player->listener, 0);
        if (del > 0) {
            fn_1_1A83C(player);
        }
    }
    return player;
}

/* The player's controller: the pad, or a computer of the player's strength. */
struct M753_CTRL_s *fn_1_A260(M753_GPLAYER *player, s32 playerNo)
{
    M753_COMCTRL *com;
    M753_PADCTRL *pad;

    if (GwPlayerConf[playerNo].type) {
        com = fn_1_1A73C(sizeof(M753_COMCTRL));
        if (com) {
            com = fn_1_7B50(com, player, player->index, GwPlayerConf[playerNo].comDif);
        }
        return &com->base;
    }
    else {
        pad = fn_1_1A73C(sizeof(M753_PADCTRL));
        if (pad) {
            pad = fn_1_7850(pad, player);
        }
        return &pad->base;
    }
}

void fn_1_A32C(M753_GPLAYER *player, HuVecF *pos)
{
    M753_PlayerWake(player, pos);
}

/* Reads the controller, runs the state, follows the actor and rides the raft under it. */
void fn_1_A474(M753_GPLAYER *player)
{
    M753_JUDGE *judge = lbl_1_bss_1C;
    struct M753_CTRL_s *ctrl = player->ctrl;
    M753_FIELD *field;
    HuVecF ride;

    fn_1_77E0(ctrl);
    if (fn_1_1A5F4(&player->state)) {
        M753_CALLPTMF1(player->state, player);
    }
    if (!judge->sides[player->index].out) {
        MgActorPosGet(player->mgPlayer->actor, &player->pos);
    }
    MgActorRotYGet(player->mgPlayer->actor, &player->rotY);
    field = lbl_1_bss_A0;
    if (player->onRafts && fn_1_531C(field, &player->pos, 60.000004f, &ride, TRUE)) {
        player->pos.x += ride.x;
        MgActorPosSetRaw(player->mgPlayer->actor, &player->pos);
        Hu3DModelPosSetV(player->modelId, &player->pos);
    }
}

void fn_1_A598(M753_GPLAYER *player, s32 no, u8 mode, u8 once, float shift)
{
    M753_PlayerMotSet(player, no, mode, once, shift);
}

void fn_1_A684(M753_GPLAYER *player, u32 dataNum)
{
    s16 motId = CharMotionCreate(player->charId, dataNum);
    fn_1_C090(&player->mots, (s16 *)player->mots.data + player->mots.size, 1, &motId);
}

void fn_1_A6F8(M753_GPLAYER *player, M753_EVMSG *msg)
{
    M753_JUDGE *judge = lbl_1_bss_1C;
    M753_JSIDE *side = &judge->sides[player->index];
    HuVecF pos;

    switch (msg->p1) {
        case 0:
            M753_PlayerMotSet(player, 5, 0, FALSE, 8.0f);
            player->wait = fn_1_7FC(2.0f);
            M753_SETSTATE(player, lbl_1_data_6B4);
            break;
        case 4:
            MgPlayerSpawn(player->mgPlayer, &player->pos);
            MgPlayerAttrReset(player->mgPlayer, 1);
            MgActorColMaskSet(player->mgPlayer->actor, 0xFF00FF);
            M753_SETSTATE(player, lbl_1_data_6C0);
            break;
        case 8:
            judge->over = TRUE;
            MgPlayerAttrSet(player->mgPlayer, 1);
            if (!judge->sides[player->index].out) {
                player->safe = TRUE;
            }
            break;
        case 9:
            pos = lbl_1_data_690[player->index];
            player->timer = fn_1_7FC(1.0f);
            player->onRafts = FALSE;
            MgPlayerDespawnSet(player->mgPlayer->actor);
            fn_1_B25C(player);
            Hu3DModelLayerSet(player->modelId, 7);
            Hu3DModelPosSetV(player->modelId, &pos);
            Hu3DModelRotSet(player->modelId, 0.0f, 0.0f, 0.0f);
            Hu3DModelShadowSet(player->modelId);
            M753_PlayerMotSet(player, 0, 0, FALSE, 0.0f);
            M753_SETSTATE(player, lbl_1_data_6CC);
            break;
        case 10:
            if (!side->out && judge->someoneOut) {
                M753_PlayerMotSet(player, 9, 0, TRUE, 8.0f);
            }
            else {
                M753_PlayerMotSet(player, 8, 0, TRUE, 8.0f);
            }
            break;
    }
}

/* The angle each player faces once at its start. */
static const M753_F2 lbl_1_rodata_764 = { { 0.0f, 180.0f } };

/* Before the start: a pause, a cheer, the walk to its place and the turn to face the rafts. */
void fn_1_AB68(M753_GPLAYER *player)
{
    u8 go;
    HuVecF target;
    M753_F2 angles;
    s32 diff;

    switch (player->phase) {
        case 0:
            go = FALSE;
            if (player->wait > 0 && --player->wait == 0) {
                go = TRUE;
            }
            if (go) {
                omVibrate(player->playerNo, 20, 7, 3);
                M753_PlayerMotSet(player, 10, 0, TRUE, 8.0f);
                player->wait = fn_1_7FC(0.8f);
                player->phase = 1;
            }
            break;
        case 1:
            go = FALSE;
            if (player->wait > 0 && --player->wait == 0) {
                go = TRUE;
            }
            if (go) {
                M753_PlayerMotSet(player, 2, 0, FALSE, 8.0f);
                player->phase = 2;
            }
            break;
        case 2:
            target = lbl_1_data_678[player->index];
            if (fn_1_BAB4(player, &target)) {
                player->phase = 3;
            }
            break;
        case 3:
            angles = lbl_1_rodata_764;
            diff = angles.v[player->index] - player->rotY;
            if (M753_ABS(diff) >= 6) {
                if (diff > 0) {
                    player->rotY += 6.0f;
                }
                if (diff < 0) {
                    player->rotY -= 6.0f;
                }
                Hu3DModelRotSet(player->modelId, 0.0f, player->rotY, 0.0f);
                MgActorRotYSet(player->mgPlayer->actor, player->rotY);
            }
            else {
                player->rotY = angles.v[player->index];
                player->phase = 4;
                M753_PlayerMotSet(player, 0, 0, FALSE, 8.0f);
                MgPlayerDespawnSet(player->mgPlayer->actor);
                M753_SETSTATE(player, lbl_1_data_704);
            }
            break;
    }
}

void fn_1_AF6C(M753_GPLAYER *player) { }

/* In the water: sinks to the surface and leaves a wake for a while. */
void fn_1_AF70(M753_GPLAYER *player)
{
    player->pos.y += 0.05f * -player->pos.y;
    Hu3DModelPosSetV(player->modelId, &player->pos);
    if (player->trail > 0) {
        M753_PlayerWake(player, &player->pos);
        player->trail--;
    }
}

/* Hit by a ball: spins and flies off the stage. */
void fn_1_B0F4(M753_GPLAYER *player)
{
    player->rotY += 3.0;
    player->pos.y += 25.0;
    player->pos.x += 0.016666666666666666 * (100.0f * (3.0f * player->dir));
    MgActorPosSetRaw(player->mgPlayer->actor, &player->pos);
    Hu3DModelPosSetV(player->modelId, &player->pos);
    MgActorRotYSet(player->mgPlayer->actor, player->rotY);
    Hu3DModelRotSet(player->modelId, 0.0f, player->rotY, 0.0f);
    if (player->pos.y >= 4000.0f) {
        M753_SETSTATE(player, lbl_1_data_710);
    }
}

void fn_1_B25C(M753_GPLAYER *player)
{
    M753_PlayerActorReset(player);
}

void fn_1_B424(M753_GPLAYER *player)
{
    player->mgPlayer->actor->velY += player->mgPlayer->actor->gravity;
}

/* Playing: out when it falls in the water or a ball hits it. */
void fn_1_B448(M753_GPLAYER *player)
{
    M753_JUDGE *judge = lbl_1_bss_1C;
    HuVecF at;
    M753_ITEMINFO hit;
    HuVecF away;
    HuVecF from;
    M753_BALLS *balls;

    if (player->pos.y <= 0.0f) {
        omVibrate(player->playerNo, 20, 20, 0);
        fn_1_179AC(1, 0x697, &player->pos);
        judge->sides[player->index].out = TRUE;
        at = player->pos;
        MgPlayerDespawnSet(player->mgPlayer->actor);
        M753_PlayerActorReset(player);
        M753_PlayerMotSet(player, 6, 0, FALSE, 8.0f);
        judge->someoneOut = TRUE;
        Hu3DModelLayerSet(player->modelId, 3);
        M753_SETSTATE(player, lbl_1_data_71C);
    }
    if (player->pos.y <= 400.0f) {
        Hu3DModelShadowReset(player->modelId);
    }
    balls = lbl_1_bss_64;
    if (fn_1_DF5C(balls, player, &hit) && !player->safe) {
        away = hit.pos;
        PSVECSubtract(&player->pos, &away, &away);
        from = hit.pos;
        if (player->pos.x < from.x) {
            player->dir = -1;
        }
        omVibrate(player->playerNo, 20, 20, 0);
        judge->sides[player->index].out = TRUE;
        MgPlayerDespawnSet(player->mgPlayer->actor);
        MgPlayerAttrSet(player->mgPlayer, 1);
        M753_PlayerActorReset(player);
        Hu3DModelLayerSet(player->modelId, 2);
        judge->someoneOut = TRUE;
        M753_PlayerMotSet(player, 11, 0, FALSE, 8.0f);
        M753_SETSTATE(player, lbl_1_data_728);
    }
}

/* Walks toward pos; TRUE once it is there. */
u8 fn_1_BAB4(M753_GPLAYER *player, HuVecF *pos)
{
    HuVecF dir;
    float heading;

    if (sqrtf(PSVECSquareDistance(pos, &player->pos)) < 50.0) {
        return TRUE;
    }
    dir = player->pos;
    PSVECSubtract(pos, &dir, &dir);
    if (0.0f == PSVECSquareMag(&dir)) {
        return FALSE;
    }
    PSVECNormalize(&dir, &dir);
    heading = 180.0 * (atan2(dir.x, dir.z) / 3.141592653589793);
    PSVECScale(&dir, &dir, 9.333333f);
    PSVECAdd(&player->pos, &dir, &player->pos);
    MgActorPosSetRaw(player->mgPlayer->actor, &player->pos);
    Hu3DModelPosSetV(player->modelId, &player->pos);
    MgActorRotYSet(player->mgPlayer->actor, heading);
    Hu3DModelRotSet(player->modelId, 0.0f, heading, 0.0f);
    return FALSE;
}

/* The actors' narrow-hit hook: a bump between the two players. */
BOOL fn_1_BD7C(MGACTOR *actor, MGACTOR *other)
{
    if (other->attr != 0) {
        return FALSE;
    }
    else {
        M753_JUDGE *judge = lbl_1_bss_1C;
        M753_GPLAYER *player = fn_1_21C0(judge, other->mdlId);
        fn_1_BDF0(player);
        return TRUE;
    }
}

/* Counts a bump; after 20 the side is marked so its computer picks a new place. */
void fn_1_BDF0(M753_GPLAYER *player)
{
    M753_JUDGE *judge = lbl_1_bss_1C;
    M753_JSIDE *side = &judge->sides[player->index];

    if (!side->bumped) {
        if (++side->bumps >= 20) {
            side->bumps = 0;
            side->bumped = TRUE;
        }
    }
}

M753_VECTOR *fn_1_BE74(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1A83C(vec->data);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

M753_VECTOR *fn_1_BF08(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1A83C(vec->data);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

M753_VECTOR *fn_1_BF94(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M753_VecData(vec)) {
            M753_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

s16 *fn_1_C018(M753_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M753_STDERR, "vector::at index out of range");
        fn_800F6464();
    }
    return (s16 *)vec->data + i;
}

void fn_1_C090(M753_VECTOR *vec, s16 *pos, s32 num, s16 *value)
{
    M753_VectorInsert(vec, pos, num, value, sizeof(s16), 0x7FFFFFFF);
}

M753_LISTENER **fn_1_C440(M753_LISTENER **ptr, s16 del)
{
    M753_LISTENER *obj;

    if (ptr) {
        obj = *ptr;
        if (obj) {
            obj = ((M753_LISTENER *(*)(M753_LISTENER *, s16))obj->vtbl[2])(obj, 1);
        }
        if (del > 0) {
            fn_1_1A83C(ptr);
        }
    }
    return ptr;
}

static inline void M753_ListClear(M753_DLIST *list)
{
    M753_DLNODE *result;
    M753_DLNODE *last = &list->head;
    M753_DLNODE *first = list->head.next;

    fn_1_C6E8(&result, list, &first, &last);
}

M753_DLIST *fn_1_C4BC(M753_DLIST *list, s16 del)
{
    if (list) {
        if (list && list) {
            M753_ListClear(list);
        }
        if (del > 0) {
            fn_1_1A83C(list);
        }
    }
    return list;
}

M753_DLIST *fn_1_C554(M753_DLIST *list, s16 del)
{
    if (list) {
        if (list) {
            M753_ListClear(list);
        }
        if (del > 0) {
            fn_1_1A83C(list);
        }
    }
    return list;
}

M753_MODEL **fn_1_C5E4(M753_MODEL **slot, s16 del)
{
    M753_MODEL *model;

    if (slot) {
        model = *slot;
        if (model) {
            if (model) {
                fn_1_28080(model, -1);
            }
            fn_1_1A83C(model);
        }
        if (del > 0) {
            fn_1_1A83C(slot);
        }
    }
    return slot;
}

M753_DLIST *fn_1_C660(M753_DLIST *list, s16 del)
{
    if (list) {
        M753_ListClear(list);
        if (del > 0) {
            fn_1_1A83C(list);
        }
    }
    return list;
}

M753_DLNODE **fn_1_C6E8(M753_DLNODE **result, M753_DLIST *list, M753_DLNODE **first, M753_DLNODE **last)
{
    M753_DLNODE *tail;
    M753_DLNODE *head;
    M753_DLNODE *node;

    if (*first == *last) {
        *result = *last;
        return result;
    }
    tail = (*last)->prev;
    head = *first;
    head->prev->next = tail->next;
    tail->next->prev = head->prev;
    while (*first != *last) {
        node = *first;
        *first = node->next;
        fn_1_1A83C(node);
        list->size--;
    }
    *result = *last;
    return result;
}

M753_DLIST *fn_1_C7C4(M753_DLIST *list)
{
    list->size = 0;
    list->head.next = &list->head;
    list->head.prev = &list->head;
    return list;
}

float lbl_1_bss_E0;
float lbl_1_bss_E4;
float lbl_1_bss_E8;
float lbl_1_bss_EC;
s32 lbl_1_bss_F0;
s32 lbl_1_bss_F4;
s32 lbl_1_bss_F8;
float lbl_1_bss_104;
HuVecF lbl_1_data_608[2] = { { 0.0f, 500.0f, -200.0f }, { 0.0f, 500.0f, 200.0f } };
float lbl_1_data_620[4] = { 500.0f, 700.0f, 1000.0f, 1500.0f };
/* The players' motions. */
u32 lbl_1_data_630[12] = { 0xB00000, 0xB00001, 0xB00002, 0xB00003, 0xB00004, 0xB00017, 0xAA0020, 0xB00022, 0xAA0031, 0xB0001F, 0xB0001B, 0xB00018 };
/* Where the players start, where they walk to, and where they stand for the result. */
HuVecF lbl_1_data_660[2] = { { 0.0f, 450.0f, -400.0f }, { 0.0f, 450.0f, -200.0f } };
HuVecF lbl_1_data_678[2] = { { 0.0f, 469.99997f, -700.0f }, { 0.0f, 485.0f, 100.0f } };
HuVecF lbl_1_data_690[2] = { { -150.0f, 500.0f, 700.0f }, { 150.0f, 500.0f, 700.0f } };

void fn_1_C7F8(void)
{
    lbl_1_bss_E0 = 0.27240694f;
    lbl_1_bss_E4 = 60.000004f;
    lbl_1_bss_E8 = -1000.0f;
    lbl_1_bss_EC = 300.0f;
    lbl_1_data_608[0].x = 0.0f;
    lbl_1_data_608[0].y = 500.0f;
    lbl_1_data_608[0].z = -200.0f;
    lbl_1_data_608[1].x = 0.0f;
    lbl_1_data_608[1].y = 500.0f;
    lbl_1_data_608[1].z = 200.0f;
    lbl_1_data_620[0] = 500.0f;
    lbl_1_data_620[1] = 700.0f;
    lbl_1_data_620[2] = 1000.0f;
    lbl_1_data_620[3] = 1500.0f;
    lbl_1_bss_F0 = fn_1_9C4(2);
    lbl_1_bss_F4 = fn_1_810(3.5);
    lbl_1_bss_F8 = fn_1_810(3.5);
    lbl_1_data_660[0].x = 0.0f;
    lbl_1_data_660[0].y = 450.0f;
    lbl_1_data_660[0].z = -400.0f;
    lbl_1_data_660[1].x = 0.0f;
    lbl_1_data_660[1].y = 450.0f;
    lbl_1_data_660[1].z = -200.0f;
    lbl_1_data_678[0].x = 0.0f;
    lbl_1_data_678[0].y = 469.99997f;
    lbl_1_data_678[0].z = -700.0f;
    lbl_1_data_678[1].x = 0.0f;
    lbl_1_data_678[1].y = 485.0f;
    lbl_1_data_678[1].z = 100.0f;
    lbl_1_data_690[0].x = -150.0f;
    lbl_1_data_690[0].y = 500.0f;
    lbl_1_data_690[0].z = 700.0f;
    lbl_1_data_690[1].x = 150.0f;
    lbl_1_data_690[1].y = 500.0f;
    lbl_1_data_690[1].z = 700.0f;
    lbl_1_bss_104 = 100.0f;
}

M753_PTMF lbl_1_data_6A8 = { 0, -1, fn_1_CB90 };
M753_PTMF lbl_1_data_6B4 = { 0, -1, fn_1_AB68 };
M753_PTMF lbl_1_data_6C0 = { 0, -1, fn_1_B448 };
M753_PTMF lbl_1_data_6CC = { 0, -1, fn_1_CB90 };
M753_PTMF lbl_1_data_704 = { 0, -1, fn_1_CB90 };
M753_PTMF lbl_1_data_710 = { 0, -1, fn_1_CB90 };
M753_PTMF lbl_1_data_71C = { 0, -1, fn_1_AF70 };
M753_PTMF lbl_1_data_728 = { 0, -1, fn_1_B0F4 };
void *lbl_1_data_734[9] = { NULL, NULL, fn_1_A084, fn_1_A474, NULL, NULL, fn_1_CB9C, fn_1_CB94, fn_1_A6F8 };
/* ==== File 11 (0xCB90-0xCF70): the player thunks and the round timer ==== */

void fn_1_CB90(M753_GPLAYER *player) { }

#ifdef __MWERKS__
asm void fn_1_CB94(M753_EVRECV *recv, M753_EVMSG *msg)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_A6F8
}

asm M753_GPLAYER *fn_1_CB9C(M753_EVRECV *recv, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_A084
}
#else
void fn_1_CB94(M753_EVRECV *recv, M753_EVMSG *msg)
{
    fn_1_A6F8((M753_GPLAYER *)((u8 *)recv - 0x10), msg);
}

M753_GPLAYER *fn_1_CB9C(M753_EVRECV *recv, s16 del)
{
    return fn_1_A084((M753_GPLAYER *)((u8 *)recv - 0x10), del);
}
#endif

ANIMDATA *fn_1_CBA4(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    return anim;
}

/* The round timer (0xC; lbl_1_bss_24): 30 seconds, shown on event 4 and stopped on event 8. */

extern void *lbl_1_data_7D8[];

M753_ROUND *fn_1_CBE8(M753_ROUND *round)
{
    fn_1_1EA18(&round->recv);
    lbl_1_bss_24 = &round->timer ? round : NULL;
    round->recv.vtbl = lbl_1_data_7D8;
    fn_1_2CB00(&round->timer, 0);
    round->unk8 = 0;
    fn_1_1EB20(&round->recv, 0);
    fn_1_2CBEC(&round->timer, fn_1_9C4(30), 0, 0);
    fn_1_2CCA4(&round->timer, 1, 0);
    return round;
}

M753_ROUND *fn_1_CC98(M753_ROUND *round, s16 del)
{
    if (round) {
        round->recv.vtbl = lbl_1_data_7D8;
        fn_1_2CB98(&round->timer, -1);
        if (&round->timer) {
            lbl_1_bss_24 = NULL;
        }
        fn_1_1EA34(&round->recv, 0);
        if (del > 0) {
            fn_1_1A83C(round);
        }
    }
    return round;
}

/* Whether the time is up. */
u8 fn_1_CD24(M753_ROUND *round)
{
    return fn_1_2CEE0(&round->timer);
}

void fn_1_CD50(M753_ROUND *round, M753_EVMSG *msg)
{
    switch (msg->p1) {
        case 3:
            break;
        case 4:
            fn_1_2CD94(&round->timer, 1);
            break;
        case 8:
            fn_1_2CE48(&round->timer);
            break;
    }
}

void *fn_1_CDC0(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_24 = NULL;
        if (del > 0) {
            fn_1_1A83C(obj);
        }
    }
    return obj;
}

float lbl_1_bss_108;
float lbl_1_bss_10C;
float lbl_1_bss_110;
float lbl_1_bss_114;
M753_ROUND *lbl_1_bss_24;
HuVecF lbl_1_data_7B0[2] = { { 0.0f, 500.0f, -200.0f }, { 0.0f, 500.0f, 200.0f } };
float lbl_1_data_7C8[4] = { 500.0f, 700.0f, 1000.0f, 1500.0f };

void fn_1_CE1C(void)
{
    lbl_1_bss_108 = 0.27240694f;
    lbl_1_bss_10C = 60.000004f;
    lbl_1_bss_110 = -1000.0f;
    lbl_1_bss_114 = 300.0f;
    lbl_1_data_7B0[0].x = 0.0f;
    lbl_1_data_7B0[0].y = 500.0f;
    lbl_1_data_7B0[0].z = -200.0f;
    lbl_1_data_7B0[1].x = 0.0f;
    lbl_1_data_7B0[1].y = 500.0f;
    lbl_1_data_7B0[1].z = 200.0f;
    lbl_1_data_7C8[0] = 500.0f;
    lbl_1_data_7C8[1] = 700.0f;
    lbl_1_data_7C8[2] = 1000.0f;
    lbl_1_data_7C8[3] = 1500.0f;
}

void *lbl_1_data_7D8[4] = { NULL, NULL, fn_1_CC98, fn_1_CD50 };
/* ==== File 12 (0xCF70-0x113EC): the balls thrown across the rafts ==== */

float fn_1_CF70(float from, float to, float rate)
{
    return M753_AngleLerp(from, to, rate);
}

float fn_1_D074(HuVecF *dir)
{
    return M753_Heading(dir);
}

/* A ball (0xE0; event id 2): flies along the river past the rafts, bouncing off them and tipping
 * them where it lands. Balls of sides 0 and 1 fly by; those of sides 2 and 3 (one of them
 * from the start, the rest after the start signal) jump across and knock a player off. */

/* The ball keeper (0x2C; lbl_1_bss_64): the ball model, the 14 balls and how each one stands. */


extern M753_PTMF lbl_1_data_810;
extern M753_PTMF lbl_1_data_81C;
extern M753_PTMF lbl_1_data_828;
extern M753_PTMF lbl_1_data_834;
extern M753_PTMF lbl_1_data_840;
extern M753_PTMF lbl_1_data_84C;
extern M753_PTMF lbl_1_data_858;
extern M753_PTMF2 lbl_1_data_864;
extern s32 lbl_1_data_87C[3];
extern M753_PTMF lbl_1_data_888;
extern s32 lbl_1_data_894[3];
extern s32 lbl_1_data_8A0[3];
extern M753_PTMF lbl_1_data_8AC;
extern M753_PTMF lbl_1_data_8B8;
extern void *lbl_1_data_8C4[];
extern void *lbl_1_data_8D4[];
extern void *lbl_1_data_91C[];
extern float lbl_1_bss_118;
extern u8 lbl_1_bss_128;
extern s8 lbl_1_bss_129;
extern s8 lbl_1_bss_12A;

/* Where a ball of side 0 or 1 starts: past one end of the river, at a random spot. */
static inline void M753_BallStartPos(M753_BALL *ball, s32 side)
{
    float z;
    float x;

    if (!(side & 1)) {
        z = 100.0f * fn_1_2B8CC(-11.0f, 4.0f);
        x = 2200.0f + 100.0f * fn_1_2B894(2.0f);
        ball->pos.x = x;
        ball->pos.y = 0.0f;
        ball->pos.z = z;
    }
    else {
        z = 100.0f * fn_1_2B8CC(-11.0f, 4.0f);
        x = -2200.0f - 100.0f * fn_1_2B894(2.0f);
        ball->pos.x = x;
        ball->pos.y = 0.0f;
        ball->pos.z = z;
    }
}

/* Starts a pass of the ball: how it moves, where it starts and, now and then, the lane of a
 * player. */
static inline void M753_BallLaunch(M753_BALL *ball, s32 side)
{
    M753_JUDGE *judge;
    M753_GPLAYER *player;
    HuVecF at;
    s32 k;

    if (!lbl_1_bss_12A) {
        lbl_1_data_864.v[0] = lbl_1_data_84C;
        lbl_1_data_864.v[1] = lbl_1_data_858;
        lbl_1_bss_12A = TRUE;
    }
    ball->move = lbl_1_data_864.v[side / 2];
    switch (side) {
        case 0:
        case 1:
            break;
        case 2:
        case 3:
            ball->vel.y = 20.0f * ball->speedScale;
            ball->jumpWait = 1.4f;
            if (side == 3) {
                ball->jumpWait = 1.8f;
            }
            break;
    }
    ball->jumpTime = 0.0f;
    ball->phase = 0;
    M753_BallStartPos(ball, side);
    ball->count++;
    if (ball->drift && ball->rounds) {
        k = (s32)(0.5f * ball->count) % 14;
        if (k == ball->index) {
            judge = lbl_1_bss_1C;
            player = fn_1_21C0(judge, ball->index & 1);
            at = player->pos;
            ball->pos.z = at.z;
        }
    }
}

/* Rises back to the surface. */
static inline void M753_BallRise(M753_BALL *ball)
{
    if (ball->pos.y < 0.0f) {
        ball->pos.y += 3.3333333333333335;
    }
    else {
        ball->pos.y = 0.0f;
    }
}

/* Keeps the ball inside the river's banks; TRUE if it touched one. */
static inline u8 M753_BallBanks(M753_BALL *ball)
{
    u8 hit = FALSE;

    if (ball->pos.z < -1000.0f + ball->radius) {
        ball->pos.z = -1000.0f + ball->radius;
        hit = TRUE;
    }
    if (ball->pos.z > 400.0f - ball->radius) {
        ball->pos.z = 400.0f - ball->radius;
        hit = TRUE;
    }
    if (ball->pos.y < -ball->radius) {
        ball->pos.y = -ball->radius;
    }
    return hit;
}

/* Pushes a ball out of the two players' start places. */
static inline void M753_BallPushOut(M753_BALLS *keeper, s32 i)
{
    M753_FACTORY *factory = lbl_1_bss_28;
    s32 num = fn_1_99BC(factory);
    M753_BALL *ball = ((M753_BALL **)keeper->balls.data)[i];
    float r;
    HuVecF pos;
    s32 j;
    float r2;
    HuVecF spot;
    HuVecF a;
    HuVecF b;
    HuVecF d;
    float dist;
    float sum;

    if (ball->active) {
        r = 40.0f * ball->scale;
        pos = ball->pos;
        for (j = 0; j < num; j++) {
            r2 = fn_1_9980(factory, j);
            spot = fn_1_993C(factory, j);
            a = pos;
            b = spot;
            PSVECSubtract(&a, &b, &d);
            dist = PSVECMag(&d);
            sum = r + r2;
            if (M753_FpClass(dist) == 1) {
                continue;
            }
            if (M753_FpClass(dist) == 2) {
                continue;
            }
            if (dist >= sum) {
                continue;
            }
            PSVECScale(&d, &d, (sum - dist) / dist);
            PSVECAdd(&d, &pos, &pos);
            ball->pos.x = pos.x;
            ball->pos.y = pos.y;
            ball->pos.z = pos.z;
        }
    }
}

static const u32 lbl_1_rodata_8A0[2] = { 0x830013, 0x830014 };

M753_BALLS *fn_1_D0CC(M753_BALLS *keeper)
{
    s32 n;
    s32 i;
    s32 side;
    M753_BALL *ball;
    HuVecF rot;
    HuVecF pos;
    float z;
    float x;
    float scale;
    M753_ITEMINFO info;

    lbl_1_bss_64 = keeper;
    fn_1_23F4C(&keeper->listener, 2);
    keeper->listener.vtbl = lbl_1_data_8D4;
    fn_1_27C1C(&keeper->model, 0x830012);
    M753_VecInit(&keeper->balls);
    M753_VecInit(&keeper->infos);
    fn_1_280C8(&keeper->model, 1);
    n = 0;
    for (i = 0; i < 14; i++) {
        side = (i < 5) ? 0 : 1;
        ball = fn_1_1A73C(sizeof(M753_BALL));
        if (ball) {
            ball = fn_1_E420(ball, &keeper->model, i, side, n & 1);
        }
        n++;
        if (side == 0) {
            rot.x = 0.0f;
            rot.y = -90.0f;
            rot.z = 0.0f;
            z = 100.0f * fn_1_2B8CC(-11.0f, 4.0f);
            x = 2200.0f + 100.0f * fn_1_2B894(2.0f);
            pos.x = x;
            pos.y = 0.0f;
            pos.z = z;
        }
        else {
            rot.x = 0.0f;
            rot.y = 90.0f;
            rot.z = 0.0f;
            z = 100.0f * fn_1_2B8CC(-11.0f, 4.0f);
            x = -2200.0f - 100.0f * fn_1_2B894(2.0f);
            pos.x = x;
            pos.y = 0.0f;
            pos.z = z;
        }
        scale = 1.5f + (float)(i % 3);
        fn_1_10904(ball, &pos, &rot, scale);
        fn_1_230C(&keeper->balls, (u32 *)keeper->balls.data + keeper->balls.size, 1, (u32 *)&ball);
        info.kind = 0;
        info.pos = pos;
        info.radius = 40.0f * scale;
        info.absX = 0.0f;
        fn_1_10A90(&keeper->infos, (M753_ITEMINFO *)keeper->infos.data + keeper->infos.size, 1, &info);
    }
    return keeper;
}

M753_VECTOR *fn_1_D498(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_11144(vec, 0);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

M753_VECTOR *fn_1_D4F8(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_11144(vec, 0);
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

M753_VECTOR *fn_1_D550(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1A83C(vec->data);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

M753_VECTOR *fn_1_D5E4(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1A83C(vec->data);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

M753_BALLS *fn_1_D670(M753_BALLS *keeper, s16 del)
{
    if (keeper) {
        keeper->listener.vtbl = lbl_1_data_8D4;
        if (&keeper->infos && &keeper->infos) {
            fn_1_11144(&keeper->infos, 0);
        }
        if (&keeper->balls && &keeper->balls && &keeper->balls && keeper->balls.data) {
            fn_1_1A83C(keeper->balls.data);
        }
        if (&keeper->model && &keeper->model) {
            fn_1_28080(&keeper->model, -1);
        }
        fn_1_24028(&keeper->listener, 0);
        if (keeper) {
            lbl_1_bss_64 = NULL;
        }
        if (del > 0) {
            fn_1_1A83C(keeper);
        }
    }
    return keeper;
}

void fn_1_D790(M753_BALLS *keeper) { }

/* Stores how ball i stands. */
void fn_1_D794(M753_BALLS *keeper, s32 i, M753_ITEMINFO *src)
{
    M753_ITEMINFO *info = &((M753_ITEMINFO *)keeper->infos.data)[i];

    info->kind = src->kind;
    info->pos.x = src->pos.x;
    info->pos.y = src->pos.y;
    info->pos.z = src->pos.z;
    info->radius = src->radius;
    info->absX = src->absX;
    info->index = src->index;
}

M753_ITEMINFO fn_1_D804(M753_BALLS *keeper, s32 i)
{
    return ((M753_ITEMINFO *)keeper->infos.data)[i];
}

HuVecF fn_1_D868(M753_BALLS *keeper, s32 i)
{
    M753_BALL *ball = ((M753_BALL **)keeper->balls.data)[i];
    return ball->pos;
}

/* Pushes ball i and the balls it overlaps apart. */
void fn_1_D8D4(M753_BALLS *keeper, s32 i)
{
    M753_BALL *ball = ((M753_BALL **)keeper->balls.data)[i];
    float r;
    HuVecF pos;
    s32 j;
    M753_BALL *other;
    float r2;
    HuVecF opos;
    HuVecF a;
    HuVecF b;
    HuVecF d;
    float dist;
    float sum;
    HuVecF da;
    HuVecF db;

    if (ball->active) {
        r = 40.0f * ball->scale;
        pos = ball->pos;
        for (j = 0; j < 14; j++) {
            if (i == j) {
                continue;
            }
            other = ((M753_BALL **)keeper->balls.data)[j];
            if (!other->active) {
                continue;
            }
            r2 = 40.0f * other->scale;
            opos = other->pos;
            a = pos;
            b = opos;
            PSVECSubtract(&a, &b, &d);
            dist = PSVECMag(&d);
            sum = r + r2;
            if (M753_FpClass(dist) == 1) {
                continue;
            }
            if (M753_FpClass(dist) == 2) {
                continue;
            }
            if (dist >= sum) {
                continue;
            }
            PSVECScale(&d, &d, (sum - dist) / dist);
            PSVECScale(&d, &da, 0.5f);
            PSVECScale(&d, &db, -0.5f);
            PSVECAdd(&da, &pos, &pos);
            PSVECAdd(&db, &opos, &opos);
            ball->pos.x = pos.x;
            ball->pos.y = pos.y;
            ball->pos.z = pos.z;
            other->pos.x = opos.x;
            other->pos.y = opos.y;
            other->pos.z = opos.z;
        }
    }
}

void fn_1_DC60(M753_BALLS *keeper, s32 i)
{
    M753_BallPushOut(keeper, i);
}

/* Whether a jumping ball over the rafts hits player; hit gets how that ball stands. */
u8 fn_1_DF5C(M753_BALLS *keeper, M753_GPLAYER *player, M753_ITEMINFO *hit)
{
    s32 i;
    M753_BALL *ball;
    M753_ITEMINFO info;
    M753_ITEMINFO *src;

    for (i = 0; i < 14; i++) {
        ball = ((M753_BALL **)keeper->balls.data)[i];
        if (!ball->active) {
            continue;
        }
        info = ((M753_ITEMINFO *)keeper->infos.data)[i];
        if (info.kind != 2) {
            continue;
        }
        if (fabs(info.pos.x) > 500.0) {
            continue;
        }
        if (fn_1_E0E8(keeper, ball, player)) {
            src = &((M753_ITEMINFO *)keeper->infos.data)[i];
            hit->kind = src->kind;
            hit->radius = src->radius;
            hit->absX = src->absX;
            hit->index = src->index;
            hit->pos = src->pos;
            return TRUE;
        }
    }
    return FALSE;
}

/* Whether ball touches player; a player who is safe pushes the ball aside instead. */
u8 fn_1_E0E8(M753_BALLS *keeper, M753_BALL *ball, M753_GPLAYER *player)
{
    float r = 40.0f * (0.7f * ball->scale);
    float sum = 60.000004f + r;
    HuVecF ppos = player->pos;
    HuVecF a = ppos;
    HuVecF bpos = ball->pos;
    HuVecF b = bpos;
    HuVecF d;
    float dist;

    a.y += 60.000004f;
    PSVECSubtract(&a, &b, &d);
    dist = PSVECMag(&d);
    if (M753_FpClass(dist) == 1 || M753_FpClass(dist) == 2) {
        return FALSE;
    }
    if (dist >= sum) {
        return FALSE;
    }
    if (player->safe == TRUE) {
        PSVECScale(&d, &d, -((sum - dist) / dist));
        PSVECAdd(&d, &b, &b);
        if (fabs(d.z) < 5.0) {
            b.z += 100.0f * fn_1_2B8CC(-0.05f, 0.05f);
        }
        ball->pos.x = b.x;
        ball->pos.y = b.y;
        ball->pos.z = b.z;
    }
    return TRUE;
}

M753_BALL *fn_1_E420(M753_BALL *ball, M753_MODEL *src, s32 index, s32 side, s32 odd)
{
    M753_BOUND bound;
    void *obj;
    s32 i;

    fn_1_23F4C(&ball->listener, 2);
    fn_1_298E0(&ball->model, src);
    ball->listener.vtbl = lbl_1_data_8C4;
    ball->mot = -1;
    ball->index = index;
    ball->active = FALSE;
    ball->side = side;
    ball->rounds = 0;
    ball->odd = odd;
    ball->splashed = FALSE;
    ball->drift = FALSE;
    ball->count = 0;
    fn_1_2327C(&ball->disp, 0);
    bound.ptmf = lbl_1_data_810;
    bound.obj = ball;
    fn_1_11448(&ball->disp, &bound, 2);
    bound.ptmf = lbl_1_data_81C;
    bound.obj = ball;
    fn_1_11448(&ball->disp, &bound, 9);
    ball->pos.x = 0.0f;
    ball->pos.y = 0.0f;
    ball->pos.z = 0.0f;
    ball->rot.x = 0.0f;
    ball->rot.y = 0.0f;
    ball->rot.z = 0.0f;
    ball->tilt.x = 0.0f;
    ball->tilt.y = 0.0f;
    ball->tilt.z = 0.0f;
    ball->vel.x = 0.0f;
    ball->vel.y = 0.0f;
    ball->vel.z = 0.0f;
    ball->scale = 1.0f;
    ball->radius = 40.0f * ball->scale;
    fn_1_28100(&ball->model.model, 1);
    fn_1_28B20(&ball->model.model);
    fn_1_2845C(&ball->model.model, 1);
    fn_1_281E8(&ball->model.model, &ball->pos);
    fn_1_28278(&ball->model.model, &ball->rot);
    fn_1_28494(&ball->model.model, 1);
    fn_1_29A74(&ball->model, (u32 *)lbl_1_rodata_8A0, 2);
    fn_1_EC28(ball, 0x830014, TRUE);
    fn_1_28F7C(&ball->model.model, fn_1_2B894(30.0f));
    ball->time = 0.0f;
    ball->wait = ball->index;
    ball->jumpTime = 0.0f;
    ball->speedScale = 1.0f;
    ball->jumpWait = 1.4f;
    obj = fn_1_1A73C(0x20);
    if (obj) {
        obj = fn_1_116E0(obj, 0);
    }
    ball->trail = obj;
    fn_1_11E98(ball->trail, &ball->pos);
    obj = fn_1_1A73C(0x30);
    if (obj) {
        obj = fn_1_14BFC(obj, 1, 60.000004f, 0);
    }
    ball->shadow = obj;
    fn_1_14E00(ball->shadow, 0.0f);
    for (i = 0; i < 6; i++) {
        obj = fn_1_1A73C(0x44);
        if (obj) {
            obj = fn_1_13BDC(obj);
        }
        ball->sparks[i] = obj;
        fn_1_13DF4(ball->sparks[i]);
    }
    ball->spark = 0;
    ball->sparkTime = 0.0f;
    obj = fn_1_1A73C(0x20);
    if (obj) {
        obj = fn_1_14388(obj);
    }
    ball->splash = obj;
    if (side == 0) {
        ball->speed = -11.666667f;
    }
    else {
        ball->speed = 10.0f;
    }
    fn_1_280C8(&ball->model.model, 1);
    M753_SETSTATE(ball, lbl_1_data_828);
    if (!fn_1_E964(ball)) {
        fn_1_F04C(ball, ball->side);
    }
    return ball;
}

/* The first ball of side 1 jumps across from the start (side 3). */
u8 fn_1_E964(M753_BALL *ball)
{
    HuVecF sp;
    float s;
    s32 i;

    if (!lbl_1_bss_129) {
        lbl_1_bss_128 = FALSE;
        lbl_1_bss_129 = TRUE;
    }
    if (lbl_1_bss_128 == TRUE) {
        return FALSE;
    }
    if (ball->side != 1) {
        return FALSE;
    }
    lbl_1_bss_128 = TRUE;
    ball->side = 3;
    ball->vel.y = 20.0f * ball->speedScale;
    ball->time = 0.0f;
    ball->wait = fn_1_2B894(0.5f);
    ball->active = TRUE;
    ball->rounds = 2;
    ball->pos.x = -2300.0f;
    ball->pos.y = 0.0f;
    ball->pos.z = -300.0f;
    fn_1_28100(&ball->model.model, 1);
    ball->jumpTime = 0.0f;
    ball->phase = 0;
    ball->jumpWait = 1.5f;
    ball->scale = 1.5f;
    ball->radius = 40.0f * ball->scale;
    ball->speedScale = 1.0f;
    fn_1_283DC(&ball->model.model, ball->scale);
    fn_1_14EA0(ball->shadow, 60.000004f * ball->scale);
    sp = ball->pos;
    sp.y -= 50.0f;
    fn_1_14DAC(ball->shadow, &sp);
    s = 40.0f * ball->scale;
    if (s > 100.0f) {
        s = 100.0f;
    }
    for (i = 0; i < 6; i++) {
        fn_1_13DEC(ball->sparks[i], s);
    }
    ball->move = lbl_1_data_834;
    M753_SETSTATE(ball, lbl_1_data_840);
    return TRUE;
}

void fn_1_EC28(M753_BALL *ball, u32 mot, u8 loop)
{
    u32 attr;

    if (ball->mot != mot) {
        if (!loop) {
            attr = 0;
        }
        else {
            attr = 0x40000001;
        }
        fn_1_29C2C(&ball->model, mot, 8.0f, 0.0f, attr);
        ball->mot = mot;
    }
}

M753_BALL *fn_1_ECBC(M753_BALL *ball, s16 del)
{
    s32 i;
    M753_LISTENER *spark;

    if (ball) {
        ball->listener.vtbl = lbl_1_data_8C4;
        for (i = 0; i < 6; i++) {
            spark = ball->sparks[i];
            if (spark) {
                spark = ((M753_LISTENER *(*)(M753_LISTENER *, s16))spark->vtbl[2])(spark, 1);
            }
        }
        fn_1_23310(&ball->disp, -1);
        fn_1_2994C(&ball->model, 0);
        fn_1_24028(&ball->listener, 0);
        if (del > 0) {
            fn_1_1A83C(ball);
        }
    }
    return ball;
}

/* Each frame: runs the state and tells the keeper how the ball stands. */
void fn_1_ED8C(M753_BALL *ball)
{
    s32 kind;
    M753_ITEMINFO info;
    M753_BALLS *keeper;
    M753_ITEMINFO copy;
    M753_ITEMINFO *dst;

    if (fn_1_1A5F4(&ball->state)) {
        M753_CALLPTMF1(ball->state, ball);
    }
    kind = 0;
    switch (ball->side) {
        case 0:
        case 1:
            kind = 1;
            break;
        case 2:
            if (ball->pos.x > -500.0f) {
                kind = 2;
            }
            else {
                kind = 1;
            }
            break;
        case 3:
            if (ball->pos.x < 500.0f) {
                kind = 2;
            }
            else {
                kind = 1;
            }
            break;
    }
    info.kind = kind;
    info.pos.x = ball->pos.x;
    info.pos.y = ball->pos.y;
    info.pos.z = ball->pos.z;
    info.radius = 40.0f * ball->scale;
    info.absX = fabs(ball->pos.x);
    info.index = ball->index;
    keeper = lbl_1_bss_64;
    copy = info;
    dst = &((M753_ITEMINFO *)keeper->infos.data)[ball->index];
    dst->kind = copy.kind;
    dst->pos.x = copy.pos.x;
    dst->pos.y = copy.pos.y;
    dst->pos.z = copy.pos.z;
    dst->radius = copy.radius;
    dst->absX = copy.absX;
    dst->index = copy.index;
    fn_1_281E8(&ball->model.model, &ball->pos);
    fn_1_28278(&ball->model.model, &ball->rot);
}

void fn_1_EF94(M753_BALL *ball) { }

u8 fn_1_EF98(M753_BALL *ball)
{
    return M753_BallBanks(ball);
}

void fn_1_F04C(M753_BALL *ball, s32 side)
{
    M753_BallLaunch(ball, side);
}

void fn_1_F3E4(M753_BALL *ball)
{
    M753_BallRise(ball);
}

/* Bounces off a raft it falls on, tipping it. */
void fn_1_F430(M753_BALL *ball)
{
    M753_FIELD *field = lbl_1_bss_A0;
    HuVecF out;
    s32 n;
    s32 se;

    if (fn_1_531C(field, &ball->pos, ball->radius, &out, FALSE) == TRUE) {
        ball->vel.y = 0.7f * -ball->vel.y;
        ball->pos.y = out.y;
        n = ball->scale - 1.5f;
        se = fn_1_16720(lbl_1_data_87C[n]);
        fn_1_18734(1, se, &ball->pos);
    }
}

/* Flying: moves, bounces on the rafts, keeps clear of the other balls and the start places,
 * leaves sparks and a trail, and stops past the far end. */
void fn_1_F508(M753_BALL *ball)
{
    HuVecF prev = ball->pos;
    M753_BALLS *keeper = lbl_1_bss_64;
    M753_FIELD *field;
    HuVecF out;
    s32 n;
    s32 se;
    HuVecF d;
    HuVecF sp;
    float a;
    float b;
    HuVecF p;

    fn_1_D8D4(keeper, ball->index);
    if (fn_1_1A5F4(&ball->move)) {
        M753_CALLPTMF1(ball->move, ball);
    }
    if (fabs(ball->pos.x) < 600.0 && ball->pos.y > 400.0f) {
        field = lbl_1_bss_A0;
        if (fn_1_531C(field, &ball->pos, ball->radius, &out, FALSE) == TRUE) {
            ball->vel.y = 0.7f * -ball->vel.y;
            ball->pos.y = out.y;
            n = ball->scale - 1.5f;
            se = fn_1_16720(lbl_1_data_87C[n]);
            fn_1_18734(1, se, &ball->pos);
        }
        fn_1_28B20(&ball->model.model);
    }
    else {
        fn_1_28C18(&ball->model.model);
    }
    M753_BallPushOut(keeper, ball->index);
    PSVECSubtract(&ball->pos, &prev, &d);
    ball->rot.y = M753_AngleLerp(ball->rot.y, M753_Heading(&d), 0.1f);
    sp = ball->pos;
    if (ball->pos.y <= 50.0f) {
        sp.y = ball->pos.y - 50.0f;
        fn_1_14E08(ball->shadow, 0);
        fn_1_2845C(&ball->model.model, 1);
    }
    else {
        sp.y = 0.0f;
        fn_1_14E08(ball->shadow, 4);
        fn_1_2845C(&ball->model.model, 7);
    }
    fn_1_14DAC(ball->shadow, &sp);
    a = 1.0f - ball->pos.y / 100.0f;
    if (a < 0.0f) {
        a = 0.0f;
    }
    if (a > 1.0f) {
        a = 1.0f;
    }
    if (fabs(ball->pos.x) > 2000.0) {
        a = 0.0f;
    }
    b = 1.0f - ball->pos.y / 500.0f;
    if (b < 0.0f) {
        b = 0.0f;
    }
    if (b > 1.0f) {
        b = 1.0f;
    }
    if (fabs(ball->pos.x) > 2000.0) {
        b = 0.0f;
    }
    fn_1_14E00(ball->shadow, b);
    ball->sparkTime += 0.016666666666666666;
    if (ball->sparkTime > 0.2f) {
        fn_1_13D50(ball->sparks[ball->spark], &ball->pos, &ball->rot, a);
        ball->spark++;
        ball->spark = ball->spark % 6;
        ball->sparkTime = 0.0f;
    }
    p = ball->pos;
    p.x += 100.0f * fn_1_2B8CC(-0.4f, 0.4f);
    fn_1_11E24(ball->trail, &p, 1.0f);
    fn_1_120E8(ball->trail, a);
    if (!(ball->side & 1)) {
        if (ball->pos.x > -2000.0f) {
            return;
        }
    }
    else if (ball->pos.x < 2000.0f) {
        return;
    }
    ball->active = FALSE;
    fn_1_280C8(&ball->model.model, 1);
    M753_SETSTATE(ball, lbl_1_data_888);
}

/* Side 0 and 1: floats along the river. */
void fn_1_FEAC(M753_BALL *ball)
{
    ball->pos.x += ball->speed * ball->speedScale;
    M753_BallRise(ball);
    M753_BallBanks(ball);
}

/* Side 2 and 3: waits, then jumps along, splashing where it comes down. */
void fn_1_FFBC(M753_BALL *ball)
{
    float old;
    float dy;
    s32 n;

    if (ball->drift == TRUE) {
        ball->pos.x += ball->speed * ball->speedScale;
        return;
    }
    switch (ball->phase) {
        case 0:
            M753_BallRise(ball);
            ball->jumpTime += 0.016666666666666666;
            if (ball->jumpTime < ball->jumpWait) {
                break;
            }
            n = ball->scale - 1.5f;
            fn_1_179AC(1, lbl_1_data_894[n], &ball->pos);
            ball->phase++;
        case 1:
            old = ball->vel.y;
            ball->vel.y -= lbl_1_bss_118;
            dy = 0.5f * (ball->vel.y + old);
            ball->pos.y += dy;
            if (ball->vel.y > 0.0f) {
                ball->tilt.x = -30.0f;
            }
            else {
                ball->tilt.x = 30.0f;
            }
            if (!ball->splashed && ball->pos.y < 0.0f) {
                fn_1_14968(ball->splash, &ball->pos, ball->scale);
                ball->splashed = TRUE;
            }
            if (!(ball->pos.y > -ball->radius)) {
                n = ball->scale - 1.5f;
                fn_1_179AC(1, lbl_1_data_8A0[n], &ball->pos);
                ball->tilt.x = 0.0f;
                ball->splashed = FALSE;
                ball->vel.y = 20.0f * ball->speedScale;
                ball->jumpTime = 0.0f;
                ball->phase = 0;
            }
            break;
    }
    ball->rot.x += 0.1f * (ball->tilt.x - ball->rot.x);
    ball->pos.x += ball->speed * ball->speedScale;
    M753_BallBanks(ball);
}

/* Off the river: after a random pause it comes in again for another pass. */
void fn_1_10340(M753_BALL *ball)
{
    ball->time += 0.016666666666666666;
    if (ball->time >= ball->wait) {
        ball->time = 0.0f;
        ball->wait = fn_1_2B894(0.5f);
        ball->active = TRUE;
        fn_1_28100(&ball->model.model, 1);
        if (ball->rounds == 1) {
            ball->side += 2;
        }
        ball->rounds++;
        M753_BallLaunch(ball, ball->side);
        M753_SETSTATE(ball, lbl_1_data_8AC);
    }
}

/* Event 2, the start: a ball that has not had a pass yet starts. */
void fn_1_1079C(M753_BALL *ball)
{
    if (ball->rounds == 0) {
        M753_SETSTATE(ball, lbl_1_data_8B8);
    }
}

/* Event 9, the result: the balls float off, at a random size. */
void fn_1_107EC(M753_BALL *ball)
{
    float s;
    s32 i;

    ball->side -= 2;
    ball->pos.y = 0.0f;
    ball->rot.x = 0.0f;
    ball->rot.y = 0.0f;
    ball->rot.z = 0.0f;
    s = 1.0f + fn_1_2B894(0.5f);
    fn_1_14EA0(ball->shadow, 60.000004f * s);
    fn_1_14E40(ball->shadow, 1);
    for (i = 0; i < 6; i++) {
        fn_1_13DEC(ball->sparks[i], 40.0f * s);
    }
    fn_1_283DC(&ball->model.model, s);
    ball->drift = TRUE;
}

/* Places a ball that has not had a pass yet, at a size. */
void fn_1_10904(M753_BALL *ball, HuVecF *pos, HuVecF *rot, float scale)
{
    HuVecF sp;
    float s;
    s32 i;

    if (ball->rounds == 0) {
        ball->pos.x = pos->x;
        ball->pos.y = pos->y;
        ball->pos.z = pos->z;
        ball->rot.x = rot->x;
        ball->rot.y = rot->y;
        ball->rot.z = rot->z;
        ball->scale = scale;
        ball->radius = 40.0f * ball->scale;
        ball->speedScale = 1.0f;
        fn_1_283DC(&ball->model.model, scale);
        fn_1_14EA0(ball->shadow, 60.000004f * scale);
        sp = ball->pos;
        sp.y -= 50.0f;
        fn_1_14DAC(ball->shadow, &sp);
        s = 40.0f * scale;
        if (s > 100.0f) {
            s = 100.0f;
        }
        for (i = 0; i < 6; i++) {
            fn_1_13DEC(ball->sparks[i], s);
        }
    }
}

void fn_1_10A90(M753_VECTOR *vec, M753_ITEMINFO *pos, s32 num, M753_ITEMINFO *value)
{
    M753_VectorInsert(vec, pos, num, value, sizeof(M753_ITEMINFO), 0x9249249);
}

void *fn_1_11144(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1123C(vec);
        if (vec->data) {
            fn_1_1A83C(vec->data);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

M753_PTMFHANDLER *fn_1_111D0(M753_PTMFHANDLER *in, s16 del)
{
    if (in) {
        in->vtbl = lbl_1_data_91C;
        if (in) {
            in->vtbl = lbl_1_data_140;
        }
        if (del > 0) {
            fn_1_1A83C(in);
        }
    }
    return in;
}

void fn_1_1123C(M753_VECTOR *vec)
{
    M753_ITEMINFO *begin = vec->data;
    M753_ITEMINFO *p = begin + vec->size;
    M753_ITEMINFO *q;

    while (p > begin) {
        p--;
        q = p;
    }
    vec->size = 0;
}

float lbl_1_bss_118;
float lbl_1_bss_11C;
float lbl_1_bss_120;
float lbl_1_bss_124;
u8 lbl_1_bss_128;
s8 lbl_1_bss_129;
s8 lbl_1_bss_12A;
M753_BALLS *lbl_1_bss_64;
HuVecF lbl_1_data_7E8[2] = { { 0.0f, 500.0f, -200.0f }, { 0.0f, 500.0f, 200.0f } };
float lbl_1_data_800[4] = { 500.0f, 700.0f, 1000.0f, 1500.0f };

void fn_1_11298(void)
{
    lbl_1_bss_118 = 0.27240694f;
    lbl_1_bss_11C = 60.000004f;
    lbl_1_bss_120 = -1000.0f;
    lbl_1_bss_124 = 300.0f;
    lbl_1_data_7E8[0].x = 0.0f;
    lbl_1_data_7E8[0].y = 500.0f;
    lbl_1_data_7E8[0].z = -200.0f;
    lbl_1_data_7E8[1].x = 0.0f;
    lbl_1_data_7E8[1].y = 500.0f;
    lbl_1_data_7E8[1].z = 200.0f;
    lbl_1_data_800[0] = 500.0f;
    lbl_1_data_800[1] = 700.0f;
    lbl_1_data_800[2] = 1000.0f;
    lbl_1_data_800[3] = 1500.0f;
}

M753_PTMF lbl_1_data_810 = { 0, -1, fn_1_1079C };
M753_PTMF lbl_1_data_81C = { 0, -1, fn_1_107EC };
M753_PTMF lbl_1_data_828 = { 0, -1, fn_1_EF94 };
M753_PTMF lbl_1_data_834 = { 0, -1, fn_1_FFBC };
M753_PTMF lbl_1_data_840 = { 0, -1, fn_1_F508 };
M753_PTMF lbl_1_data_84C = { 0, -1, fn_1_FEAC };
M753_PTMF lbl_1_data_858 = { 0, -1, fn_1_FFBC };
/* How each kind of ball moves, filled in on first use. */
M753_PTMF2 lbl_1_data_864;
/* The sounds of a ball, by size: bouncing on a raft, jumping and coming down. */
s32 lbl_1_data_87C[3] = { 0x68D, 0x68E, 0x68F };
M753_PTMF lbl_1_data_888 = { 0, -1, fn_1_10340 };
s32 lbl_1_data_894[3] = { 0x690, 0x691, 0x692 };
s32 lbl_1_data_8A0[3] = { 0x693, 0x694, 0x695 };
M753_PTMF lbl_1_data_8AC = { 0, -1, fn_1_F508 };
M753_PTMF lbl_1_data_8B8 = { 0, -1, fn_1_10340 };
void *lbl_1_data_8C4[4] = { NULL, NULL, fn_1_ECBC, fn_1_ED8C };
void *lbl_1_data_8D4[4] = { NULL, NULL, fn_1_D670, fn_1_D790 };
/* ==== File 13 (0x113EC-0x15404): the effects ==== */

extern float lbl_1_bss_130;
extern void *lbl_1_data_91C[];
extern void *lbl_1_data_958[];
extern void *lbl_1_data_968[];
extern void *lbl_1_data_978[];
extern void *lbl_1_data_988[];
extern void *lbl_1_data_998[];
extern void *lbl_1_data_9A8[];

/* The ball keeper's destructor body: forgets the keeper. */
void *fn_1_113EC(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_64 = NULL;
        if (del > 0) {
            fn_1_1A83C(obj);
        }
    }
    return obj;
}

/* Adds a handler that calls a bound member function to an event dispatcher under key. */
void fn_1_11448(M753_EVDISPATCH *disp, M753_BOUND *bound, s32 key)
{
    M753_PTMFHANDLER *handler = fn_1_1A73C(sizeof(M753_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_140;
        handler->vtbl = lbl_1_data_91C;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_23450(disp, (M753_EVHANDLER *)handler, key);
}

void fn_1_114F8(M753_PTMFHANDLER *handler, M753_EVMSG *msg)
{
    M753_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* A drawing hook (0x18; event id 7) that only loads the view matrix. Not used by the game. */

M753_MTXOBJ *fn_1_11544(M753_MTXOBJ *obj)
{
    fn_1_23F4C(&obj->listener, 7);
    fn_1_264E0(&obj->hook);
    obj->listener.vtbl = lbl_1_data_380;
    obj->hook.vtbl = lbl_1_data_380 + 4;
    obj->listener.vtbl = lbl_1_data_9A8;
    obj->hook.vtbl = lbl_1_data_9A8 + 4;
    return obj;
}

M753_MTXOBJ *fn_1_115C8(M753_MTXOBJ *obj, s16 del)
{
    if (obj) {
        obj->listener.vtbl = lbl_1_data_9A8;
        obj->hook.vtbl = lbl_1_data_9A8 + 4;
        if (obj) {
            obj->listener.vtbl = lbl_1_data_380;
            obj->hook.vtbl = lbl_1_data_380 + 4;
            fn_1_26534(&obj->hook, 0);
            fn_1_24028(&obj->listener, 0);
        }
        if (del > 0) {
            fn_1_1A83C(obj);
        }
    }
    return obj;
}

void fn_1_1166C(M753_MTXOBJ *obj) { }

void fn_1_11670(M753_HOOKOBJ *hook, Mtx mtx)
{
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
}

/* A ball's trail (0x20): drops of spray that rise off the water behind it. */

void fn_1_11AA0(M753_TRAIL *trail, Mtx mtx);
void fn_1_125B4(struct M753_FOUNTAIN_s *obj, Mtx mtx);
void fn_1_1475C(struct M753_SPLASH_s *splash, Mtx mtx);

void fn_1_1169C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M753_TRAIL *trail = particle->work;
    fn_1_11AA0(trail, mtx);
}

M753_TRAIL *fn_1_116E0(M753_TRAIL *trail, s32 unused)
{
    HU3D_MODELID id;

    trail->active = 0;
    trail->stop = 0;
    trail->strength = 0.0f;
    trail->anim = ((ANIMDATA **)lbl_1_bss_28->anims.data)[0];
    id = Hu3DParticleCreate(trail->anim, 0x30);
    trail->particle = Hu3DData[id].hookData;
    trail->particle->work = trail;
    Hu3DParticleHookSet(id, fn_1_1169C);
    Hu3DParticleColSet(id, 0xE0, 0xFF, 0xFF);
    Hu3DParticleTPLvlSet(id, 0.0f);
    Hu3DParticleBlendModeSet(id, 0);
    Hu3DParticleHookSet(id, fn_1_1169C);
    Hu3DModelLayerSet(id, 5);
    Hu3DModelCameraSet(id, 1);
    Hu3DModelPosSet(id, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(id, 0.0f, 0.0f, 0.0f);
    trail->pos.x = 0.0f;
    trail->pos.y = 0.0f;
    trail->pos.z = 0.0f;
    trail->id = id;
    return trail;
}

M753_TRAIL *fn_1_11890(M753_TRAIL *trail, s16 del)
{
    if (trail) {
        trail->particle->work = NULL;
        Hu3DModelKill(trail->id);
        if (del > 0) {
            fn_1_1A83C(trail);
        }
    }
    return trail;
}

/* Starts a drop near the trail: up at 150 to 350 a second, as opaque as the strength allows. */
static inline void M753_TrailDrop(M753_TRAIL *trail, HU3D_PARTICLE_DATA *data)
{
    s32 unused;

    data->time = 0;
    data->parManId = (fn_1_2B7E8() & 0xF) + 10;
    data->vel.x = 0.0f;
    data->vel.y = (1.0 / 60.0) * (150.0f + fn_1_2B894(200.0f));
    data->vel.z = 0.0f;
    data->accel.x = 200.0f * trail->strength;
    data->pos = trail->pos;
    data->pos.x += 100.0f * fn_1_2B8CC(-0.2f, 0.2f);
    data->pos.z += 100.0f * fn_1_2B8CC(-0.2f, 0.2f);
    data->scale = 100.0f * (0.2f + fn_1_2B894(0.2f));
    data->zRot = 0.017453292f * fn_1_2B894(360.0f);
    unused = fn_1_2B7E8();
    data->color.a = 0;
}

void fn_1_118F0(M753_TRAIL *trail, HU3D_PARTICLE_DATA *data)
{
    M753_TrailDrop(trail, data);
}

void fn_1_11AA0(M753_TRAIL *trail, Mtx mtx)
{
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    u8 done;
    s32 i;
    s32 alpha;
    float velY;
    float dy;

    if (!trail->active) {
        return;
    }
    particle = trail->particle;
    done = 1;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        if (data->time == 255) {
            if (trail->stop) {
                continue;
            }
            M753_TrailDrop(trail, data);
        }
        alpha = data->color.a;
        if (data->time == 0) {
            alpha += 0x20;
            if ((float)alpha > data->accel.x) {
                alpha = data->accel.x;
                data->time++;
            }
        }
        else {
            alpha -= data->parManId;
            if (alpha < 0) {
                data->time = 255;
                data->scale = 0.0f;
                continue;
            }
        }
        data->color.a = alpha;
        velY = data->vel.y;
        data->vel.y -= lbl_1_bss_130;
        dy = 0.5f * (velY + data->vel.y);
        data->zRot += 0.008726646f;
        data->scale += 2.0f;
        data->pos.x += data->vel.x;
        data->pos.y += dy;
        data->pos.z += data->vel.z;
        done = 0;
    }
    if (done == 1) {
        trail->stop = 1;
        Hu3DModelAttrSet(trail->id, HU3D_ATTR_DISPOFF);
    }
}

/* Starts the trail at pos with the given strength. */
void fn_1_11E24(M753_TRAIL *trail, HuVecF *pos, float strength)
{
    trail->pos.x = pos->x;
    trail->pos.y = pos->y;
    trail->pos.z = pos->z;
    trail->active = 1;
    trail->stop = 0;
    trail->strength = strength;
    Hu3DModelAttrReset(trail->id, HU3D_ATTR_DISPOFF);
}

/* Starts the trail at pos with every drop under way. */
void fn_1_11E98(M753_TRAIL *trail, HuVecF *pos)
{
    HU3D_PARTICLE *particle = trail->particle;
    HU3D_PARTICLE_DATA *data = particle->data;
    s32 i;

    trail->active = 1;
    trail->stop = 0;
    trail->pos.x = pos->x;
    trail->pos.y = pos->y;
    trail->pos.z = pos->z;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        M753_TrailDrop(trail, data);
        data->color.a = fn_1_2B7E8();
    }
}

void fn_1_120A0(M753_TRAIL *trail)
{
    trail->stop = 1;
}

void fn_1_120AC(M753_TRAIL *trail, s32 camBit)
{
    Hu3DModelCameraSet(trail->id, camBit);
}

void fn_1_120E8(M753_TRAIL *trail, float strength)
{
    trail->strength = strength;
}

/* A fountain (0x48; event id 7): spray rising in a ring round a spot of the scene, which keeps
 * going. Two are put at each spot (kind 0 and 1). */

void fn_1_120F0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M753_FOUNTAIN *obj = particle->work;
    fn_1_125B4(obj, mtx);
}

void fn_1_12950(M753_FOUNTAIN *obj, HuVecF *pos);

M753_FOUNTAIN *fn_1_12134(M753_FOUNTAIN *obj, s32 kind, HuVecF *pos, HuVecF *size, HuVecF *rot)
{
    HU3D_MODELID id;
    s32 num;

    fn_1_23F4C(&obj->listener, 7);
    obj->listener.vtbl = lbl_1_data_998;
    obj->pos = *pos;
    obj->rot = *rot;
    obj->size = *size;
    obj->active = 0;
    obj->stop = 0;
    obj->kind = kind;
    num = 32.0f * obj->size.z;
    if (num > 64) {
        num = 64;
    }
    obj->anim = ((ANIMDATA **)lbl_1_bss_28->anims.data)[0];
    id = Hu3DParticleCreate(obj->anim, num);
    obj->id = id;
    obj->particle = Hu3DData[id].hookData;
    obj->particle->work = obj;
    Hu3DParticleHookSet(id, fn_1_120F0);
    Hu3DParticleColSet(id, 0xE0, 0xFF, 0xFF);
    Hu3DParticleTPLvlSet(id, 0.0f);
    Hu3DParticleBlendModeSet(id, 0);
    Hu3DParticleHookSet(id, fn_1_120F0);
    Hu3DModelLayerSet(id, 5);
    Hu3DModelCameraSet(id, 1);
    Hu3DModelPosSetV(id, &obj->pos);
    Hu3DModelRotSetV(id, &obj->rot);
    obj->active = 1;
    obj->stop = 0;
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    obj->rot.x = rot->x;
    obj->rot.y = rot->y;
    obj->rot.z = rot->z;
    fn_1_12950(obj, pos);
    return obj;
}

M753_FOUNTAIN *fn_1_12348(M753_FOUNTAIN *obj, s16 del)
{
    if (obj) {
        obj->listener.vtbl = lbl_1_data_998;
        obj->particle->work = NULL;
        Hu3DModelKill(obj->id);
        fn_1_24028(&obj->listener, 0);
        if (del > 0) {
            fn_1_1A83C(obj);
        }
    }
    return obj;
}

void fn_1_123C0(M753_FOUNTAIN *obj) { }

/* Starts a drop on a ring of radius 100 * size.z, in a 120-degree arc from 30 degrees. */
static inline void M753_FountainDrop(M753_FOUNTAIN *obj, HU3D_PARTICLE_DATA *data)
{
    float radius;
    float angle;
    s32 unused;

    data->time = 0;
    data->parManId = (fn_1_2B7E8() & 0xF) + 10;
    data->vel.x = 0.0f;
    data->vel.y = (1.0 / 60.0) * (150.0f + fn_1_2B894(200.0f));
    data->vel.z = (1.0 / 60.0) * fn_1_2B894(100.0f);
    radius = 100.0f * obj->size.z;
    angle = (M_PI * (30.0f + fn_1_2B894(120.0f))) / 180.0;
    data->pos.x = radius * cos(angle);
    data->pos.y = 0.0f;
    data->pos.z = radius * sin(angle);
    data->scale = 0.5f * obj->size.z * (100.0f * (0.4f + fn_1_2B894(0.2f)));
    data->zRot = 0.017453292f * fn_1_2B894(360.0f);
    unused = fn_1_2B7E8();
    data->color.a = 0;
}

void fn_1_123C4(M753_FOUNTAIN *obj, HU3D_PARTICLE_DATA *data)
{
    M753_FountainDrop(obj, data);
}

void fn_1_125B4(M753_FOUNTAIN *obj, Mtx mtx)
{
    HU3D_MODEL *model;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    u8 done;
    s32 i;
    s32 alpha;
    float velY;
    float dy;

    if (!obj->active) {
        return;
    }
    model = &Hu3DData[obj->id];
    particle = obj->particle;
    done = 1;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        if (data->time == 255) {
            if (obj->stop) {
                continue;
            }
            M753_FountainDrop(obj, data);
        }
        alpha = data->color.a;
        if (data->time == 0) {
            alpha += data->parManId;
            if (alpha > 200) {
                alpha = 200;
                data->time++;
            }
        }
        else {
            alpha -= data->parManId;
            if (alpha < 0) {
                alpha = 0;
                data->time = 255;
                data->scale = 0.0f;
                continue;
            }
        }
        data->color.a = alpha;
        velY = data->vel.y;
        data->vel.y -= lbl_1_bss_130;
        dy = 0.5f * (velY + data->vel.y);
        data->zRot += 0.008726646f;
        data->scale += 3.0f;
        data->vel.z *= 0.9f;
        data->pos.y += dy;
        data->pos.z += data->vel.z;
        done = 0;
    }
    if (done == 1) {
        obj->stop = 1;
        Hu3DModelAttrSet(obj->id, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_12950(M753_FOUNTAIN *obj, HuVecF *pos)
{
    HU3D_PARTICLE *particle = obj->particle;
    HU3D_PARTICLE_DATA *data = particle->data;
    s32 i;

    obj->active = 1;
    obj->stop = 0;
    obj->pos.x = pos->x;
    obj->pos.y = pos->y;
    obj->pos.z = pos->z;
    Hu3DModelAttrReset(obj->id, HU3D_ATTR_DISPOFF);
    for (i = 0; i < particle->maxCnt; i++, data++) {
        M753_FountainDrop(obj, data);
        data->color.a = fn_1_2B7E8();
    }
}

void fn_1_12BA4(M753_FOUNTAIN *obj)
{
    obj->stop = 1;
}

void fn_1_12BB0(M753_FOUNTAIN *obj, s32 camBit)
{
    Hu3DModelCameraSet(obj->id, camBit);
}

/* A player's wake (0x3C; event id 7): a white ring that spreads out on the water and fades in a
 * second. */

void fn_1_12E6C(M753_WAKE *wake, Mtx mtx);

void fn_1_12BEC(HU3D_MODEL *model, Mtx mtx)
{
    fn_1_12E6C(model->hookData, mtx);
}

M753_WAKE *fn_1_12C24(M753_WAKE *wake, s32 unused)
{
    fn_1_23F4C(&wake->listener, 7);
    fn_1_27D00(&wake->model, (HU3D_MODEL_HOOK)fn_1_12BEC);
    wake->listener.vtbl = lbl_1_data_988;
    wake->active = 0;
    wake->time = 0.0f;
    wake->size = 0.0f;
    wake->anim = ((ANIMDATA **)lbl_1_bss_28->anims.data)[1];
    fn_1_28608(&wake->model, wake);
    fn_1_2845C(&wake->model, 1);
    fn_1_28494(&wake->model, 1);
    return wake;
}

M753_WAKE *fn_1_12CF8(M753_WAKE *wake, s16 del)
{
    if (wake) {
        wake->listener.vtbl = lbl_1_data_988;
        if (&wake->model && &wake->model) {
            fn_1_28080(&wake->model, -1);
        }
        fn_1_24028(&wake->listener, 0);
        if (del > 0) {
            fn_1_1A83C(wake);
        }
    }
    return wake;
}

/* Starts the wake just under pos, turned like rot. */
void fn_1_12D80(M753_WAKE *wake, HuVecF *pos, HuVecF *rot, float size)
{
    wake->pos = *pos;
    wake->pos.y -= 20.0f;
    wake->rot = *rot;
    wake->size = size;
    wake->active = 1;
}

void fn_1_12DD8(M753_WAKE *wake, s32 camBit)
{
    fn_1_28494(&wake->model, camBit);
}

void fn_1_12E10(M753_WAKE *wake)
{
    if (wake->active) {
        wake->time += 1.0 / 60.0;
        if (wake->time >= 1.0f) {
            wake->time = 0.0f;
            wake->active = 0;
        }
    }
}

static const GXColor lbl_1_rodata_A24 = { 0xFF, 0xFF, 0xFF, 0x00 };

void fn_1_12E6C(M753_WAKE *wake, Mtx mtx)
{
    Mtx trans;
    Mtx rot;
    Mtx scale;
    GXColor color;
    float alpha;
    float s;

    if (!wake->active) {
        return;
    }
    alpha = 255.0f * (1.0f - wake->time) * wake->size;
    if (alpha <= 0.0f) {
        return;
    }
    PSMTXTrans(trans, wake->pos.x, wake->pos.y, wake->pos.z);
    s = 1.0f + 1.5f * wake->time;
    PSMTXScale(scale, s, 1.0f, s);
    PSMTXRotRad(rot, 'y', 0.017453292f * (180.0f + wake->rot.y));
    PSMTXConcat(mtx, trans, trans);
    PSMTXConcat(trans, rot, rot);
    PSMTXConcat(rot, scale, scale);
    GXLoadPosMtxImm(scale, GX_PNMTX0);
    HuSprTexLoad(wake->anim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR_NULL, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    color = lbl_1_rodata_A24;
    color.a = alpha;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-100.0f, 0.0f, -100.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(100.0f, 0.0f, -100.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(100.0f, 0.0f, 100.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(-100.0f, 0.0f, 100.0f);
    GXTexCoord2f32(0.0f, 1.0f);
}

/* Rings (0x4C; event id 7): three rings spreading from a spot of the scene, over and over. */

void fn_1_136E8(M753_RINGS *rings, Mtx mtx);

void fn_1_13364(HU3D_MODEL *model, Mtx mtx)
{
    fn_1_136E8(model->hookData, mtx);
}

M753_RINGS *fn_1_1339C(M753_RINGS *rings, s32 kind, HuVecF *pos, HuVecF *rot, HuVecF *scale)
{
    s32 i;

    fn_1_23F4C(&rings->listener, 7);
    fn_1_27D00(&rings->model, (HU3D_MODEL_HOOK)fn_1_13364);
    rings->listener.vtbl = lbl_1_data_978;
    rings->pos = *pos;
    rings->rot = *rot;
    rings->scale = *scale;
    rings->kind = kind;
    rings->anim = ((ANIMDATA **)lbl_1_bss_28->anims.data)[1];
    fn_1_28608(&rings->model, rings);
    fn_1_2845C(&rings->model, 5);
    fn_1_28494(&rings->model, 1);
    for (i = 0; i < 3; i++) {
        rings->phase[i] = 0.33333334f * i;
    }
    return rings;
}

M753_RINGS *fn_1_134FC(M753_RINGS *rings, s16 del)
{
    if (rings) {
        rings->listener.vtbl = lbl_1_data_978;
        if (&rings->model && &rings->model) {
            fn_1_28080(&rings->model, -1);
        }
        fn_1_24028(&rings->listener, 0);
        if (del > 0) {
            fn_1_1A83C(rings);
        }
    }
    return rings;
}

void fn_1_13584(M753_RINGS *rings)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        rings->phase[i] += 1.0 / 120.0;
        if (rings->phase[i] > 1.0f) {
            rings->phase[i] -= 1.0f;
        }
    }
}

void fn_1_13610(M753_RINGS *rings)
{
    M753_MODEL *model = rings ? &rings->model : NULL;
    Hu3DModelAttrReset(model->id, HU3D_ATTR_DISPOFF);
}

void fn_1_1367C(M753_RINGS *rings)
{
    M753_MODEL *model = rings ? &rings->model : NULL;
    Hu3DModelAttrSet(model->id, HU3D_ATTR_DISPOFF);
}

static const GXColor lbl_1_rodata_A48 = { 0xE0, 0xFF, 0xFF, 0x00 };

void fn_1_136E8(M753_RINGS *rings, Mtx mtx)
{
    Mtx trans;
    Mtx rot;
    Mtx m;
    GXColor color;
    float alpha;
    float half;
    float ofs;
    s32 i;

    PSMTXTrans(trans, rings->pos.x, rings->pos.y, rings->pos.z);
    PSMTXRotRad(rot, 'y', 0.017453292f * rings->rot.y);
    HuSprTexLoad(rings->anim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR_NULL, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    for (i = 0; i < 3; i++) {
        alpha = 255.0f * (1.0f - rings->phase[i]);
        color = lbl_1_rodata_A48;
        color.a = alpha;
        GXSetTevColor(GX_TEVREG0, color);
        PSMTXConcat(mtx, trans, m);
        PSMTXConcat(m, rot, m);
        GXLoadPosMtxImm(m, GX_PNMTX0);
        half = 100.0f * (1.5f * (rings->phase[i] * rings->scale.z));
        ofs = 100.0f * (-rings->phase[i] * rings->scale.z);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(-half, 0.0f, -half + ofs);
        GXTexCoord2f32(0.0f, 1.0f);
        GXPosition3f32(half, 0.0f, -half + ofs);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(half, 0.0f, half + ofs);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(-half, 0.0f, half + ofs);
        GXTexCoord2f32(0.0f, 0.0f);
    }
}

/* A ball's sparks (0x44; event id 7): a flash that moves off ahead of a ball and grows and fades
 * in a second. */

void fn_1_13E64(M753_SPARKS *sparks, Mtx mtx);

void fn_1_13BA4(HU3D_MODEL *model, Mtx mtx)
{
    fn_1_13E64(model->hookData, mtx);
}

M753_SPARKS *fn_1_13BDC(M753_SPARKS *sparks)
{
    fn_1_23F4C(&sparks->listener, 7);
    fn_1_27D00(&sparks->model, (HU3D_MODEL_HOOK)fn_1_13BA4);
    sparks->listener.vtbl = lbl_1_data_968;
    sparks->size = 80.0f;
    sparks->active = 0;
    sparks->time = 0.0f;
    sparks->alpha = 0.0f;
    sparks->enabled = 0;
    sparks->anim = ((ANIMDATA **)lbl_1_bss_28->anims.data)[1];
    fn_1_28608(&sparks->model, sparks);
    fn_1_2845C(&sparks->model, 5);
    fn_1_28494(&sparks->model, 1);
    return sparks;
}

M753_SPARKS *fn_1_13CC8(M753_SPARKS *sparks, s16 del)
{
    if (sparks) {
        sparks->listener.vtbl = lbl_1_data_968;
        if (&sparks->model && &sparks->model) {
            fn_1_28080(&sparks->model, -1);
        }
        fn_1_24028(&sparks->listener, 0);
        if (del > 0) {
            fn_1_1A83C(sparks);
        }
    }
    return sparks;
}

/* Starts the sparks just under pos, turned like rot, if they are enabled. */
void fn_1_13D50(M753_SPARKS *sparks, HuVecF *pos, HuVecF *rot, float alpha)
{
    if (sparks->enabled) {
        sparks->pos = *pos;
        sparks->pos.y -= 20.0f;
        sparks->rot = *rot;
        sparks->alpha = alpha;
        sparks->active = 1;
    }
}

void fn_1_13DB4(M753_SPARKS *sparks, s32 camBit)
{
    fn_1_28494(&sparks->model, camBit);
}

void fn_1_13DEC(M753_SPARKS *sparks, float size)
{
    sparks->size = size;
}

void fn_1_13DF4(M753_SPARKS *sparks)
{
    sparks->enabled = 1;
}

void fn_1_13E00(M753_SPARKS *sparks, float alpha)
{
    sparks->alpha = alpha;
}

void fn_1_13E08(M753_SPARKS *sparks)
{
    if (sparks->active) {
        sparks->time += 1.0 / 60.0;
        if (sparks->time >= 1.0f) {
            sparks->time = 0.0f;
            sparks->active = 0;
        }
    }
}

static const GXColor lbl_1_rodata_A50 = { 0xE0, 0xFF, 0xFF, 0x00 };

void fn_1_13E64(M753_SPARKS *sparks, Mtx mtx)
{
    Mtx trans;
    Mtx rot;
    Mtx scale;
    GXColor color;
    float alpha;
    float ofs;
    float s;
    float size;

    if (!sparks->enabled || !sparks->active) {
        return;
    }
    alpha = 255.0f * (1.0f - sparks->time) * sparks->alpha;
    if (alpha <= 0.0f) {
        return;
    }
    ofs = 100.0f * sparks->time;
    PSMTXTrans(trans, sparks->pos.x, sparks->pos.y, sparks->pos.z + ofs);
    s = 1.0f + 1.5f * sparks->time;
    PSMTXScale(scale, s, 1.0f, s);
    PSMTXRotRad(rot, 'y', 0.017453292f * sparks->rot.y);
    PSMTXConcat(mtx, trans, trans);
    PSMTXConcat(trans, rot, rot);
    PSMTXConcat(rot, scale, scale);
    GXLoadPosMtxImm(scale, GX_PNMTX0);
    HuSprTexLoad(sparks->anim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR_NULL, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    color = lbl_1_rodata_A50;
    color.a = alpha;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    size = sparks->size;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-size, 0.0f, -size);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(size, 0.0f, -size);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(size, 0.0f, size);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(-size, 0.0f, size);
    GXTexCoord2f32(0.0f, 0.0f);
}

/* A splash (0x20): spray thrown up where a ball lands in the water, once. */

void fn_1_14344(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M753_SPLASH *splash = particle->work;
    fn_1_1475C(splash, mtx);
}

M753_SPLASH *fn_1_14388(M753_SPLASH *splash)
{
    HU3D_MODELID id;

    splash->active = 0;
    splash->anim = ((ANIMDATA **)lbl_1_bss_28->anims.data)[0];
    id = Hu3DParticleCreate(splash->anim, 0x20);
    splash->particle = Hu3DData[id].hookData;
    splash->particle->work = splash;
    Hu3DParticleHookSet(id, fn_1_14344);
    Hu3DParticleColSet(id, 0xE0, 0xFF, 0xFF);
    Hu3DParticleTPLvlSet(id, 0.0f);
    Hu3DParticleBlendModeSet(id, 0);
    Hu3DParticleHookSet(id, fn_1_14344);
    Hu3DModelLayerSet(id, 5);
    Hu3DModelCameraSet(id, 1);
    Hu3DModelPosSet(id, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(id, 0.0f, 0.0f, 0.0f);
    splash->pos.x = 0.0f;
    splash->pos.y = 0.0f;
    splash->pos.z = 0.0f;
    splash->scale = 1.0f;
    splash->id = id;
    return splash;
}

M753_SPLASH *fn_1_14530(M753_SPLASH *splash, s16 del)
{
    if (splash) {
        splash->particle->work = NULL;
        Hu3DModelKill(splash->id);
        if (del > 0) {
            fn_1_1A83C(splash);
        }
    }
    return splash;
}

/* Starts a drop thrown out from the splash at the water's surface, faster for a bigger splash. */
static inline void M753_SplashDrop(M753_SPLASH *splash, HU3D_PARTICLE_DATA *data)
{
    float scale;
    s32 unused;

    data->time = 0;
    data->parManId = (fn_1_2B7E8() & 7) + 3;
    data->vel.x = (1.0 / 60.0) * (100.0f * fn_1_2B8CC(-2.0f, 2.0f));
    data->vel.y = (1.0 / 60.0) * (150.0f + fn_1_2B894(200.0f));
    data->vel.z = (1.0 / 60.0) * (100.0f * fn_1_2B8CC(-2.0f, 2.0f));
    scale = splash->scale;
    PSVECScale(&data->vel, &data->vel, scale);
    data->pos.x = splash->pos.x;
    data->pos.y = splash->pos.y;
    data->pos.z = splash->pos.z;
    data->pos.y = 0.0f;
    data->scale = splash->scale * (100.0f * (0.4f + fn_1_2B894(0.4f)));
    data->zRot = 0.017453292f * fn_1_2B894(360.0f);
    unused = fn_1_2B7E8();
    data->color.a = 0;
}

void fn_1_14590(M753_SPLASH *splash, HU3D_PARTICLE_DATA *data)
{
    M753_SplashDrop(splash, data);
}

void fn_1_1475C(M753_SPLASH *splash, Mtx mtx)
{
    HU3D_MODEL *model;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    u8 done;
    s32 i;
    s32 alpha;
    float velY;
    float dy;

    if (!splash->active) {
        return;
    }
    model = &Hu3DData[splash->id];
    particle = splash->particle;
    done = 1;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        if (data->time == 255) {
            continue;
        }
        alpha = data->color.a;
        if (data->time == 0) {
            alpha += data->parManId;
            if (alpha > 200) {
                alpha = 200;
                data->time++;
            }
        }
        else {
            alpha -= 8;
            if (alpha < 0) {
                alpha = 0;
                data->time = 255;
                data->scale = 0.0f;
                continue;
            }
        }
        data->color.a = alpha;
        velY = data->vel.y;
        data->vel.y += 2.0f * -lbl_1_bss_130;
        dy = 0.5f * (velY + data->vel.y);
        data->zRot += 0.008726646f;
        data->scale += 2.0f;
        data->pos.x += data->vel.x;
        data->pos.y += dy;
        data->pos.z += data->vel.z;
        data->vel.x *= 0.99f;
        data->vel.z *= 0.99f;
        done = 0;
    }
    if (done == 1) {
        splash->active = 0;
        Hu3DModelAttrSet(splash->id, HU3D_ATTR_DISPOFF);
    }
}

/* Throws the splash up at pos; scale sets its size, up to 2. */
void fn_1_14968(M753_SPLASH *splash, HuVecF *pos, float scale)
{
    HU3D_PARTICLE *particle = splash->particle;
    HU3D_PARTICLE_DATA *data = particle->data;
    s32 i;

    splash->active = 1;
    splash->pos.x = pos->x;
    splash->pos.y = pos->y;
    splash->pos.z = pos->z;
    splash->scale = scale;
    if (splash->scale > 2.0f) {
        splash->scale = 2.0f;
    }
    Hu3DModelAttrReset(splash->id, HU3D_ATTR_DISPOFF);
    for (i = 0; i < particle->maxCnt; i++, data++) {
        M753_SplashDrop(splash, data);
        data->color.a = fn_1_2B7E8();
    }
}

/* A shadow (0x30; event id 7): a dark square drawn on the water under something. */

void fn_1_14EA8(M753_SHADOW *shadow, Mtx mtx);

void fn_1_14BC4(HU3D_MODEL *model, Mtx mtx)
{
    fn_1_14EA8(model->hookData, mtx);
}

M753_SHADOW *fn_1_14BFC(M753_SHADOW *shadow, s32 camBit, float size, s32 layer)
{
    fn_1_23F4C(&shadow->listener, 7);
    fn_1_27D00(&shadow->model, (HU3D_MODEL_HOOK)fn_1_14BC4);
    shadow->listener.vtbl = lbl_1_data_958;
    shadow->size = size;
    shadow->alpha = 1.0f;
    shadow->zTest = 0;
    shadow->anim = ((ANIMDATA **)lbl_1_bss_28->anims.data)[2];
    fn_1_28100(&shadow->model, 1);
    fn_1_280C8(&shadow->model, 0x4000);
    shadow->pos.x = 0.0f;
    shadow->pos.y = 0.0f;
    shadow->pos.z = 0.0f;
    fn_1_28608(&shadow->model, shadow);
    fn_1_2845C(&shadow->model, layer);
    fn_1_28494(&shadow->model, camBit);
    return shadow;
}

M753_SHADOW *fn_1_14D24(M753_SHADOW *shadow, s16 del)
{
    if (shadow) {
        shadow->listener.vtbl = lbl_1_data_958;
        if (&shadow->model && &shadow->model) {
            fn_1_28080(&shadow->model, -1);
        }
        fn_1_24028(&shadow->listener, 0);
        if (del > 0) {
            fn_1_1A83C(shadow);
        }
    }
    return shadow;
}

void fn_1_14DAC(M753_SHADOW *shadow, HuVecF *pos)
{
    shadow->pos.x = pos->x;
    shadow->pos.y = pos->y;
    shadow->pos.z = pos->z;
}

void fn_1_14DC8(M753_SHADOW *shadow, s32 camBit)
{
    fn_1_28494(&shadow->model, camBit);
}

void fn_1_14E00(M753_SHADOW *shadow, float alpha)
{
    shadow->alpha = alpha;
}

void fn_1_14E08(M753_SHADOW *shadow, s32 layer)
{
    fn_1_2845C(&shadow->model, layer);
}

void fn_1_14E40(M753_SHADOW *shadow, u8 zTest)
{
    shadow->zTest = zTest;
}

void fn_1_14E48(M753_SHADOW *shadow) { }

/* Hides the shadow when hide is 1, or shows it. */
void fn_1_14E4C(M753_SHADOW *shadow, u8 hide)
{
    if (hide == 1) {
        fn_1_28100(&shadow->model, 1);
    }
    else {
        fn_1_280C8(&shadow->model, 1);
    }
}

void fn_1_14EA0(M753_SHADOW *shadow, float size)
{
    shadow->size = size;
}

static const GXColor lbl_1_rodata_A5C = { 0x00, 0x00, 0x40, 0xC8 };

void fn_1_14EA8(M753_SHADOW *shadow, Mtx mtx)
{
    Mtx m;
    GXColor color;
    float size;

    PSMTXTrans(m, shadow->pos.x, shadow->pos.y, shadow->pos.z);
    PSMTXConcat(mtx, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    HuSprTexLoad(shadow->anim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    if (!shadow->zTest) {
        GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    }
    else {
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    }
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR_NULL, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    color = lbl_1_rodata_A5C;
    color.a = color.a * shadow->alpha;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    size = shadow->size;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-size, 0.0f, -size);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(size, 0.0f, -size);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(size, 0.0f, size);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(-size, 0.0f, size);
    GXTexCoord2f32(0.0f, 1.0f);
}

float lbl_1_bss_130;
float lbl_1_bss_134;
float lbl_1_bss_138;
float lbl_1_bss_13C;
/* Two spots in front of the rafts and their heights, set by the static init (not used here). */
float lbl_1_data_930[6] = { 0.0f, 500.0f, -200.0f, 0.0f, 500.0f, 200.0f };
float lbl_1_data_948[4] = { 500.0f, 700.0f, 1000.0f, 1500.0f };

void fn_1_152B0(void)
{
    lbl_1_bss_130 = 0.27240694f;
    lbl_1_bss_134 = 60.000004f;
    lbl_1_bss_138 = -1000.0f;
    lbl_1_bss_13C = 300.0f;
    lbl_1_data_930[0] = 0.0f;
    lbl_1_data_930[1] = 500.0f;
    lbl_1_data_930[2] = -200.0f;
    lbl_1_data_930[3] = 0.0f;
    lbl_1_data_930[4] = 500.0f;
    lbl_1_data_930[5] = 200.0f;
    lbl_1_data_948[0] = 500.0f;
    lbl_1_data_948[1] = 700.0f;
    lbl_1_data_948[2] = 1000.0f;
    lbl_1_data_948[3] = 1500.0f;
}

void *lbl_1_data_91C[5] = { NULL, NULL, fn_1_111D0, fn_1_114F8, NULL };
void *lbl_1_data_958[4] = { NULL, NULL, fn_1_14D24, fn_1_14E48 };
void *lbl_1_data_968[4] = { NULL, NULL, fn_1_13CC8, fn_1_13E08 };
void *lbl_1_data_978[4] = { NULL, NULL, fn_1_134FC, fn_1_13584 };
void *lbl_1_data_988[4] = { NULL, NULL, fn_1_12CF8, fn_1_12E10 };
void *lbl_1_data_998[4] = { NULL, NULL, fn_1_12348, fn_1_123C0 };
void *lbl_1_data_9A8[10] = { NULL, NULL, fn_1_115C8, fn_1_1166C, NULL, NULL, fn_1_1540C, fn_1_15404, fn_1_11670, NULL };
/* ==== File 14 (0x15404-0x16320): this-adjusting thunks and the player order by group ==== */

#ifdef __MWERKS__
asm void fn_1_15404(M753_HOOKOBJ *hook, Mtx mtx)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_11670
}

asm void fn_1_1540C(M753_HOOKOBJ *hook, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_115C8
}
#else
void fn_1_15404(M753_HOOKOBJ *hook, Mtx mtx)
{
    fn_1_11670((M753_HOOKOBJ *)((u8 *)hook - 0x10), mtx);
}

void fn_1_1540C(M753_HOOKOBJ *hook, s16 del)
{
    fn_1_115C8((M753_MTXOBJ *)((u8 *)hook - 0x10), del);
}
#endif


/* bind2nd(less<s32>(), *pivot) and its negation for the partitions. */
#define M753_LESS(x, pred) ((x) < *(pred)->pivot)
#define M753_NOTGREATER(x, pred) (!(*(pred)->pivot < (x)))

extern s32 lbl_1_bss_140;
extern u8 lbl_1_bss_144;

void fn_1_15818(s32 *first, s32 *last);
void fn_1_15A7C(s32 *a, s32 *b, s32 *c);
s32 *fn_1_15B6C(s32 *first, s32 *last, M753_PIVOT *pred);
s32 *fn_1_15E98(s32 *first, s32 *last, M753_PIVOT *pred);
void fn_1_16280(s32 *first, s32 *last);

/* The player numbers sorted by group (group 0 first), as order[i] = player. */
static inline void M753_GroupOrder(s32 *order, s32 num)
{
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < num; i++) {
        order[i] = i | (GwPlayerConf[i].grpNo << 16);
    }
    fn_1_15818(order, order + num);
    for (j = 0; j < num; j++) {
        order[j] &= 7;
    }
    for (k = 0; k < num; k++) { }
}

void fn_1_15414(s32 *order, s32 num)
{
    M753_GroupOrder(order, num);
}

void fn_1_154C8(s32 *out)
{
    s32 order[4];
    s32 i;

    M753_GroupOrder(order, 4);
    for (i = 0; i < 2; i++) {
        out[i] = order[i];
    }
}

void fn_1_155A4(s32 *out)
{
    s32 order[4];
    s32 i;

    M753_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

void fn_1_15680(s32 *out)
{
    s32 order[4];
    s32 i;

    M753_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

void fn_1_1575C(s32 *order)
{
    M753_GroupOrder(order, 8);
}

void fn_1_15818(s32 *first, s32 *last)
{
    s32 num;
    s32 *a;
    s32 *b;
    s32 *c;
    s32 *mid;
    s32 tmp;
    M753_PIVOT pred;

    for (;;) {
        num = last - first;
        if (num <= 1) {
            return;
        }
        if (num <= 20) {
            fn_1_16280(first, last);
            return;
        }
        if (!lbl_1_bss_144) {
            lbl_1_bss_140 = -4;
            lbl_1_bss_144 = 1;
        }
        a = first + (num / 4 + lbl_1_bss_140 % 5);
        if (++lbl_1_bss_140 >= 5) {
            lbl_1_bss_140 = -4;
        }
        b = first + (num * 3 / 4 + lbl_1_bss_140 % 5);
        if (++lbl_1_bss_140 >= 5) {
            lbl_1_bss_140 = -4;
        }
        c = last - 1;
        fn_1_15A7C(a, b, c);
        pred.pivot = c;
        mid = fn_1_15B6C(first, c, &pred);
        if (mid == first) {
            tmp = *mid;
            *mid = *c;
            *c = tmp;
            mid++;
            pred.pivot = first;
            first = fn_1_15E98(mid, last, &pred);
            continue;
        }
        if (mid - first < last - mid) {
            fn_1_15818(first, mid);
            first = mid;
        }
        else {
            fn_1_15818(mid, last);
            last = mid;
        }
    }
}

void fn_1_15A7C(s32 *a, s32 *b, s32 *c)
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

s32 *fn_1_15B6C(s32 *first, s32 *last, M753_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M753_LESS(*first, pred);
    last--;
    outLast = !M753_LESS(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M753_LESS(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M753_LESS(*first, pred)) {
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
        while (M753_LESS(*i, pred)) {
            i++;
        }
        while (!M753_LESS(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

s32 *fn_1_15E98(s32 *first, s32 *last, M753_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M753_NOTGREATER(*first, pred);
    last--;
    outLast = !M753_NOTGREATER(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M753_NOTGREATER(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M753_NOTGREATER(*first, pred)) {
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
        while (M753_NOTGREATER(*i, pred)) {
            i++;
        }
        while (!M753_NOTGREATER(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

void fn_1_16280(s32 *first, s32 *last)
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

s32 lbl_1_bss_140;
u8 lbl_1_bss_144;

__declspec(section ".ctors") static void (*const lbl_1_ctors[])(void) = {
    fn_1_824,
    fn_1_19B0,
    fn_1_26C4,
    fn_1_4558,
    fn_1_4704,
    fn_1_68F0,
    fn_1_767C,
    fn_1_8CC0,
    fn_1_99D8,
    fn_1_C7F8,
    fn_1_CE1C,
    fn_1_11298,
    fn_1_152B0,
};
