#include "REL/m752DLL.h"
#include "REL/m752DLL_vec.h"
#include "game/mg/score.h"
#include "game/mic.h"

/* m752: an engine REL (see lib.c). The game code below is the minigame itself: four players on
 * lanes in a pool, a pitcher at the side who throws items to one or two of them at a time, with
 * splashes, ripples, foam and drifting boats on the water, and a 30-second round timer. It was
 * sixteen files, split at the .ctors static inits, kept here in one C file. Written from the asm,
 * with helpers ported from m720, m726, m741 and other RELs where the code is the same. */


void __construct_array(void *block, void *ctor, void *dtor, u32 size, u32 num);
void __destroy_arr(void *block, void *dtor, u32 size, u32 num);

static inline void *M752_VecData(M752_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M752_VecFree(M752_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_186F0(data);
}

static inline void M752_VecInit(M752_VECTOR *vec)
{
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
}

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M752_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M752_PTMF;

#define M752_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M752_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))
#define M752_SETSTATE(obj, lbl)      \
    {                                \
        M752_PTMF next = lbl;        \
        (obj)->state = next;         \
    }
/* Virtual deleting destructor of a listener (vtable at 0x8). */
#define M752_VDEL(obj, del) ((void *(*)(void *, s16))((M752_LISTENER *)(obj))->vtbl[2])((obj), (del))
/* An absolute value written as a macro: its argument is evaluated again for the result. */
#define M752_ABS(x) ((x) < 0 ? -(x) : (x))

/* A handler that calls a member function on an object (registered with an event dispatcher). */
typedef struct M752_PTMFHANDLER_s {
    void **vtbl; /* 0x00 */
    M752_PTMF ptmf; /* 0x04 */
    void *obj; /* 0x10 */
} M752_PTMFHANDLER;

typedef struct M752_BOUND_s {
    M752_PTMF ptmf;
    void *obj;
} M752_BOUND;

/* Not declared in the actor header: stores the ground normal under the actor in normal. */
void MgActorColNormalSet(MGACTOR *actor, HuVecF *normal);

/* ---- game types ---- */

typedef struct M752_FACTORY_s {
    M752_VECTOR anims; /* 0x00: vector<ANIMDATA *> */
    M752_VECTOR spots; /* 0x0C: vector<HuVecF> */
    M752_VECTOR sizes; /* 0x18: vector<float> */
} M752_FACTORY;

typedef struct M752_WORLD_s {
    u32 events; /* 0x00: owns the event broadcaster */
    M752_GOBJMAN man; /* 0x04 */
    M752_FACTORY factory; /* 0x34 */
} M752_WORLD;

typedef struct M752_GAME_s {
    M752_MGCORE core; /* 0x000 */
    M752_THREAD thread; /* 0x030 */
    M752_EVRECV recv; /* 0x368 */
    u8 unk36C; /* 0x36C */
    u8 pad36D[3];
    M752_WORLD *world; /* 0x370 */
    u8 pad374[4];
} M752_GAME;

typedef struct M752_SIDE_s {
    MGPLAYER *player; /* 0x00 */
    HuVecF pos; /* 0x04 */
    s32 unk10; /* 0x10 */
    s32 unk14; /* 0x14 */
    s32 unk18; /* 0x18 */
    s32 unk1C; /* 0x1C */
    u8 done; /* 0x20: this side has finished */
    u8 pad21[3];
} M752_SIDE;

typedef struct M752_JUDGE_s {
    M752_LISTENER listener; /* 0x00 */
    M752_VECTOR players; /* 0x10: vector<M752_GPLAYER *> */
    M752_SIDE sides[2]; /* 0x1C */
    s32 unk64; /* 0x64 */
    s32 wins; /* 0x68 */
    s32 unk6C; /* 0x6C */
    s32 unk70; /* 0x70 */
    u8 unk74; /* 0x74 */
    u8 unk75; /* 0x75 */
    u8 unk76; /* 0x76 */
    u8 unk77[2][4]; /* 0x77 */
    u8 pad7F;
    s32 frame; /* 0x80 */
    s32 unk84; /* 0x84 */
    s32 unk88; /* 0x88 */
    u8 unk8C[4]; /* 0x8C */
    s32 unk90; /* 0x90 */
    M752_PTMF state; /* 0x94 */
} M752_JUDGE;

typedef struct M752_LANE_s {
    M752_MODEL *model; /* 0x00 */
    M752_MODEL *colModel; /* 0x04 */
    HuVecF pos; /* 0x08: y is the water level here */
    float scale; /* 0x14 */
    float bob; /* 0x18 */
    float bobMax; /* 0x1C */
    float bobAmp; /* 0x20 */
    float bobSpeed; /* 0x24 */
    float swaySpeed; /* 0x28 */
    float swayMax; /* 0x2C */
    float rippleTime; /* 0x30 */
    float sway; /* 0x34 */
    s32 under; /* 0x38: 1 while the lane is below the surface */
    s32 bobDir; /* 0x3C */
    s32 swayDir; /* 0x40 */
    s32 phase; /* 0x44: 0 up, 1 wait, 2 sinking, 3 wait, 4 rising */
    s32 speed; /* 0x48 */
    s32 ripple; /* 0x4C: next of the four ripples */
    u8 unk50; /* 0x50 */
    u8 pad51[3];
    s32 timer; /* 0x54 */
    struct M752_RIPPLE_s *ripples[4]; /* 0x58 */
    struct M752_SURFACE_s *surface; /* 0x68 */
    struct M752_SPLASH_s *splashes[3][4]; /* 0x6C */
    struct M752_MARK_s *mark; /* 0x9C */
} M752_LANE;

typedef struct M752_FIELD_s {
    M752_LISTENER listener; /* 0x000 */
    M752_EVRECV recv; /* 0x010 */
    M752_VECTOR unk14; /* 0x014 */
    M752_MODEL *stage; /* 0x020 */
    M752_MODEL *unk24; /* 0x024 */
    u8 pad28[4];
    M752_MODEL *unk2C; /* 0x02C */
    M752_LANE lanes[2][4]; /* 0x030 */
    s32 unk530[2]; /* 0x530 */
    u8 fast; /* 0x538 */
    u8 splash; /* 0x539 */
    u8 pad53A[2];
    s32 frames; /* 0x53C */
    M752_PTMF state; /* 0x540 */
} M752_FIELD;

typedef struct M752_S16X9_s {
    s16 v[9];
} M752_S16X9;

typedef struct M752_SCRCOPY_s {
    M752_LISTENER listener; /* 0x00 */
    M752_HOOKOBJ hook; /* 0x10 */
    GXTexObj tex; /* 0x18 */
    M752_VECTOR buf; /* 0x38: vector<u8> */
    s32 cam; /* 0x44 */
} M752_SCRCOPY;

typedef struct M752_WATER_s {
    M752_LISTENER listener; /* 0x00 */
    M752_MODEL model; /* 0x10 */
    u8 pad12[2];
    M752_SCRCOPY *copy; /* 0x14 */
    ANIMDATA *wave; /* 0x18 */
    ANIMDATA *wave2; /* 0x1C */
    s32 cam; /* 0x20 */
    float scroll; /* 0x24 */
    float scroll2; /* 0x28 */
} M752_WATER;

typedef struct M752_ACTOR_s {
    M752_MOTMODEL *mm; /* 0x00 */
    HuVecF pos; /* 0x04 */
    HuVecF rot; /* 0x10 */
    s32 timer; /* 0x1C */
    s32 motion; /* 0x20 */
} M752_ACTOR;

typedef struct M752_HOST_s {
    M752_LISTENER listener; /* 0x00 */
    M752_EVRECV recv; /* 0x10 */
    M752_ACTOR host; /* 0x14 */
    M752_ACTOR fans[2]; /* 0x38 */
    s32 phase; /* 0x80 */
    M752_PTMF state; /* 0x84 */
} M752_HOST;

typedef struct M752_VEC2_s {
    HuVecF v[2];
} M752_VEC2;

typedef struct M752_VIEW_s {
    M752_LISTENER listener; /* 0x00 */
    M752_EVRECV recv; /* 0x10 */
    M752_CAMERA cam; /* 0x14 */
    M752_DEBUGCAM dbg; /* 0x38 */
    s32 unk60; /* 0x60 */
    s32 modelId; /* 0x64 */
    u8 pad68[4];
    M752_PTMF state; /* 0x6C */
} M752_VIEW;

typedef struct M752_CAMQUAT2_s {
    M752_CAMQUAT q[2];
} M752_CAMQUAT2;

typedef struct M752_PADIN_s {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float mag; /* 0x08 */
    u32 btnDown; /* 0x0C */
    u32 btn; /* 0x10 */
} M752_PADIN;

typedef struct M752_CTRL_s {
    void **vtbl; /* 0x00 */
    M752_PADIN in; /* 0x04 */
    u32 unk18; /* 0x18 */
    MGPLAYER *mgPlayer; /* 0x1C */
    struct M752_GPLAYER_s *player; /* 0x20 */
    M752_COMPAD pad; /* 0x24 */
} M752_CTRL;

typedef struct M752_PADCTRL_s {
    M752_CTRL base; /* 0x00 */
    s32 padNo; /* 0x48 */
} M752_PADCTRL;

typedef struct M752_COMCTRL_s {
    M752_CTRL base; /* 0x00 */
    M752_EVRECV recv; /* 0x48 */
    HuVecF stick; /* 0x4C */
    HuVecF goal; /* 0x58 */
    s32 padNo; /* 0x64 */
    s32 side; /* 0x68 */
    s32 spot; /* 0x6C */
    u8 hasGoal; /* 0x70 */
    u8 pad71[3];
    s32 level; /* 0x74 */
    s32 unk78; /* 0x78 */
    s32 unk7C[5]; /* 0x7C */
    M752_PTMF state; /* 0x90 */
} M752_COMCTRL;

typedef struct M752_U8X4_s {
    u8 v[4];
} M752_U8X4;

typedef struct M752_VEC3_s {
    HuVecF v[3];
} M752_VEC3;

typedef struct M752_DLNODE_s {
    struct M752_DLNODE_s *prev; /* 0x00 */
    struct M752_DLNODE_s *next; /* 0x04 */
} M752_DLNODE;

typedef struct M752_DLIST_s {
    u32 size; /* 0x00 */
    M752_DLNODE head; /* 0x04 */
} M752_DLIST;

typedef struct M752_GPLAYER_s {
    M752_LISTENER listener; /* 0x00 */
    M752_EVRECV recv; /* 0x10 */
    M752_MODEL *model; /* 0x14 */
    s32 timer; /* 0x18 */
    HuVecF pos; /* 0x1C */
    HuVecF vel; /* 0x28 */
    M752_DLIST list; /* 0x34 */
    u8 pad40[4];
    s32 playerNo; /* 0x44 */
    s32 index; /* 0x48: its side */
    u8 pad4C[4];
    struct M752_SPLASH_s *splash; /* 0x50 */
    struct M752_RIPPLE_s *ripples[4]; /* 0x54 */
    struct M752_MARKER_s *marker; /* 0x64 */
    s32 ripple; /* 0x68 */
    float rippleTime; /* 0x6C */
    M752_PTMF state; /* 0x70 */
    s16 modelId; /* 0x7C */
    s16 charId; /* 0x7E */
    s32 charNo; /* 0x80 */
    s32 unk84; /* 0x84 */
    u8 pad88[8];
    float rotY; /* 0x90 */
    u8 pad94[4];
    HuVecF rot; /* 0x98 */
    u8 padA4[0xC];
    MGPLAYER *mgPlayer; /* 0xB0 */
    struct M752_CTRL_s *ctrl; /* 0xB4 */
    s32 motNo; /* 0xB8 */
    M752_VECTOR mots; /* 0xBC: vector<s16> */
} M752_GPLAYER;

typedef struct M752_PLRPARAM_s {
    float height; /* 0x00 */
    float radius; /* 0x04 */
    s32 param; /* 0x08 */
    s32 type; /* 0x0C */
    s32 narrowHook; /* 0x10 */
    u32 attr; /* 0x14 */
    s32 correctHookParam; /* 0x18 */
    s32 correctHook; /* 0x1C */
} M752_PLRPARAM;

typedef struct M752_TIMEROBJ_s {
    M752_LISTENER listener; /* 0x00 */
    M752_EVRECV recv; /* 0x10 */
    MGTIMER *timer; /* 0x14 */
    u8 started; /* 0x18 */
} M752_TIMEROBJ;

typedef struct M752_PITCHER_s {
    M752_LISTENER listener; /* 0x00 */
    M752_MOTMODEL mm; /* 0x10 */
    M752_EVRECV recv; /* 0x20 */
    HuVecF pos; /* 0x24 */
    s32 wait; /* 0x30 */
    s32 wait2; /* 0x34 */
    u8 unk38[0xC]; /* 0x38 */
    M752_MODEL *right[4]; /* 0x44 */
    M752_MODEL *left[4]; /* 0x54 */
    M752_PTMF state; /* 0x64 */
} M752_PITCHER;

typedef struct M752_ITEMNOS_s {
    u32 no[4];
} M752_ITEMNOS;

typedef struct M752_BOAT_s {
    M752_LISTENER listener; /* 0x00 */
    M752_MOTMODEL mm; /* 0x10 */
    M752_EVRECV recv; /* 0x20 */
    HuVecF pos; /* 0x24 */
    HuVecF rot; /* 0x30 */
    float unk3C; /* 0x3C */
    float unk40; /* 0x40 */
    struct M752_MARKER_s *marker; /* 0x44 */
    s32 phaseZ; /* 0x48 */
    s32 phaseX; /* 0x4C */
    float velZ; /* 0x50 */
    float distZ; /* 0x54 */
    float distX; /* 0x58 */
    float velX; /* 0x5C */
    u8 unk60[0x54]; /* 0x60 */
    M752_PTMF state; /* 0xB4 */
} M752_BOAT;

typedef struct M752_CALLER_s {
    M752_LISTENER listener; /* 0x00 */
    M752_HOOKOBJ hook; /* 0x10 */
    M752_EVRECV recv; /* 0x18 */
    HuVecF pos; /* 0x1C */
    u8 unk28[0xC]; /* 0x28 */
    s32 wait; /* 0x34 */
    M752_PTMF state; /* 0x38 */
} M752_CALLER;

typedef struct M752_SPOT_s {
    HuVecF pos; /* 0x00 */
    HuVecF rot; /* 0x0C */
} M752_SPOT;

typedef struct M752_SPOTS_s {
    M752_LISTENER listener; /* 0x00 */
    M752_HOOKOBJ hook; /* 0x10 */
    M752_EVRECV recv; /* 0x18 */
    float unk1C; /* 0x1C */
    u8 unk20[4]; /* 0x20 */
    M752_SPOT spots[2]; /* 0x24 */
    ANIMDATA *anims[4]; /* 0x54 */
    M752_PTMF state; /* 0x64 */
} M752_SPOTS;

typedef struct M752_MTXOBJ_s {
    M752_LISTENER listener; /* 0x00 */
    M752_HOOKOBJ hook; /* 0x10 */
} M752_MTXOBJ;

typedef struct M752_SPLASH_s {
    HU3D_MODELID id; /* 0x00 */
    ANIMDATA *anim; /* 0x04 */
    HU3D_PARTICLE *particle; /* 0x08 */
    HuVecF pos; /* 0x0C */
    u8 active; /* 0x18 */
    u8 stop; /* 0x19: no new drops */
    float strength; /* 0x1C: a drop's alpha goes up to 200 times this */
    float fade; /* 0x20 */
    HuVecF size; /* 0x24: how far the drops spread */
} M752_SPLASH;

typedef struct M752_FOUNTAIN_s {
    M752_LISTENER listener; /* 0x00 */
    HU3D_MODELID id; /* 0x10 */
    ANIMDATA *anim; /* 0x14 */
    HU3D_PARTICLE *particle; /* 0x18 */
    HuVecF pos; /* 0x1C */
    HuVecF rot; /* 0x28 */
    HuVecF size; /* 0x34 */
    u8 active; /* 0x40 */
    u8 stop; /* 0x41 */
    s32 kind; /* 0x44 */
} M752_FOUNTAIN;

typedef struct M752_SURFACE_s {
    M752_LISTENER listener; /* 0x00 */
    HU3D_MODELID id; /* 0x10 */
    ANIMDATA *anim; /* 0x14 */
    HU3D_PARTICLE *particle; /* 0x18 */
    HuVecF pos; /* 0x1C */
    HuVecF rot; /* 0x28 */
    HuVecF size; /* 0x34 */
    u8 active; /* 0x40 */
    u8 stop; /* 0x41 */
    u8 unk44[4]; /* 0x44 */
} M752_SURFACE;

typedef struct M752_RIPPLE_s {
    M752_LISTENER listener; /* 0x00 */
    M752_MODEL model; /* 0x10 */
    ANIMDATA *anim; /* 0x14 */
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
    u8 active; /* 0x3C */
    float time; /* 0x40 */
    float size; /* 0x44 */
} M752_RIPPLE;

typedef struct M752_RINGS_s {
    M752_LISTENER listener; /* 0x00 */
    M752_MODEL model; /* 0x10 */
    ANIMDATA *anim; /* 0x14 */
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
    s32 kind; /* 0x3C */
    float phase[3]; /* 0x40 */
} M752_RINGS;

typedef struct M752_MARKER_s {
    M752_LISTENER listener; /* 0x00 */
    M752_MODEL model; /* 0x10 */
    ANIMDATA *anim; /* 0x14 */
    HuVecF pos; /* 0x18 */
    float size; /* 0x24 */
    float alpha; /* 0x28 */
} M752_MARKER;

typedef struct M752_MARK_s {
    M752_LISTENER listener; /* 0x00 */
    M752_HOOKOBJ hook; /* 0x10 */
    ANIMDATA *anim; /* 0x18 */
    HuVecF pos; /* 0x1C */
} M752_MARK;

typedef struct M752_PIVOT_s {
    u8 op;
    s32 *pivot;
} M752_PIVOT;

/* ---- prototypes ---- */
M752_GAME *fn_1_0(M752_GAME *game);
M752_GAME *fn_1_114(M752_GAME *game, s16 del);
void fn_1_1FC(M752_GAME *game);
void fn_1_2B4(M752_GAME *game);
void fn_1_2F0(M752_GAME *game);
u8 fn_1_570(M752_GAME *game);
void fn_1_610(M752_GAME *game);
void fn_1_6B0(M752_GAME *game);
void fn_1_6B4(M752_GAME *game, M752_EVMSG *msg);
M752_WORLD **fn_1_6D4(M752_WORLD **owner, s16 del);
float fn_1_760(float sec);
void fn_1_774(void);
void fn_1_A20(M752_THREAD *thread);
M752_GAME *fn_1_A28(M752_THREAD *thread, s16 del);
void fn_1_A30(M752_EVRECV *recv, M752_EVMSG *msg);
M752_GAME *fn_1_A38(M752_EVRECV *recv, s16 del);
M752_JUDGE *fn_1_A40(M752_JUDGE *judge);
M752_VECTOR *fn_1_B84(M752_VECTOR *vec, s16 del);
M752_VECTOR *fn_1_C18(M752_VECTOR *vec, s16 del);
M752_JUDGE *fn_1_CA4(M752_JUDGE *judge, s16 del);
void fn_1_D80(M752_JUDGE *judge);
void fn_1_DBC(M752_JUDGE *judge);
M752_VECTOR *fn_1_F2C(M752_VECTOR *vec, s16 del);
M752_VECTOR *fn_1_FC0(M752_VECTOR *vec, s16 del);
void fn_1_104C(M752_JUDGE *judge);
void fn_1_10A0(M752_JUDGE *judge);
void fn_1_117C(M752_JUDGE *judge);
s32 fn_1_1180(M752_JUDGE *judge, s32 slot);
void fn_1_11C4(M752_JUDGE *judge);
void fn_1_11C8(M752_JUDGE *judge);
void fn_1_11CC(M752_JUDGE *judge);
M752_VECTOR *fn_1_11D0(M752_VECTOR *vec, s16 del);
s32 *fn_1_1254(M752_VECTOR *vec, u32 i);
void fn_1_1684(void);
M752_TREE *fn_1_1898(M752_TREE *tree, s16 del);
void ObjectSetup(void);
void fn_1_194C(void);
ANIMDATA *fn_1_19CC(u32 dataNum);
M752_FIELD *fn_1_1A10(M752_FIELD *field);
void fn_1_257C(M752_LANE *lane);
M752_VECTOR *fn_1_2588(M752_VECTOR *vec, s16 del);
M752_VECTOR *fn_1_261C(M752_VECTOR *vec, s16 del);
M752_FIELD *fn_1_26A8(M752_FIELD *field, s16 del);
void fn_1_27A0(M752_FIELD *field);
void fn_1_2A5C(M752_FIELD *field, HuVecF *pos, HuVecF *rot, float scale, s32 side, s32 j);
void fn_1_2BF4(M752_FIELD *field);
void fn_1_2BF8(M752_FIELD *field);
void fn_1_2C20(M752_FIELD *field);
void fn_1_2CC0(M752_FIELD *field);
void fn_1_2CC4(M752_FIELD *field);
void fn_1_30B4(M752_FIELD *field, M752_EVMSG *msg);
void fn_1_31A0(void *unused, M752_MODEL *model);
void fn_1_31EC(M752_FIELD *field);
void fn_1_3510(M752_FIELD *field);
void fn_1_35A8(M752_FIELD *field, M752_LANE *lane, HuVecF *pos, HuVecF *scale, s32 num);
M752_SCRCOPY *fn_1_37AC(M752_SCRCOPY *copy, s32 cam);
M752_VECTOR *fn_1_3914(M752_VECTOR *vec, s16 del);
M752_VECTOR *fn_1_39A8(M752_VECTOR *vec, s16 del);
M752_SCRCOPY *fn_1_3A34(M752_SCRCOPY *copy, s16 del);
void fn_1_3B90(M752_SCRCOPY *copy);
void fn_1_3B94(M752_SCRCOPY *copy, Mtx view);
M752_WATER *fn_1_3CCC(M752_WATER *water, s32 cam);
M752_MODEL *fn_1_3F64(M752_MODEL *model, s16 del);
M752_WATER *fn_1_3FC4(M752_WATER *water, s16 del);
void fn_1_404C(void *unused, s16 modelId, float r, float g, float b);
void fn_1_4168(M752_WATER *water);
void fn_1_41FC(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *mat);
void fn_1_423C(M752_WATER *water, HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *mat);
M752_VECTOR *fn_1_4624(M752_VECTOR *vec, s16 del);
void fn_1_46A8(M752_VECTOR *vec, u32 num, u8 *value);
void fn_1_47A0(void);
void fn_1_49CC(M752_EVRECV *recv, M752_EVMSG *msg);
M752_FIELD *fn_1_49D4(M752_EVRECV *recv, s16 del);
void *fn_1_49DC(M752_HOOKOBJ *hook, s16 del);
void fn_1_49E4(M752_HOOKOBJ *hook, Mtx view);
M752_SCRCOPY *fn_1_49EC(M752_HOOKOBJ *hook, s16 del);
M752_TREE *fn_1_49F4(M752_TREE *tree, s16 del);
void *fn_1_4A50(M752_SCRCOPY *obj, s16 del);
M752_HOST *fn_1_4AD0(M752_HOST *host);
void fn_1_4EE4(M752_ACTOR *actor);
M752_HOST *fn_1_4EF0(M752_HOST *host, s16 del);
void fn_1_4F70(M752_HOST *host);
void fn_1_4FB8(M752_HOST *host);
void fn_1_50AC(M752_HOST *host);
void fn_1_5244(M752_HOST *host);
void fn_1_53AC(M752_HOST *host, M752_EVMSG *msg);
void fn_1_5528(M752_HOST *host);
void fn_1_552C(void);
void fn_1_5740(M752_EVRECV *recv, M752_EVMSG *msg);
M752_HOST *fn_1_5748(M752_EVRECV *recv, s16 del);
ANIMDATA *fn_1_5750(u32 dataNum);
M752_VIEW *fn_1_579C(M752_VIEW *view);
M752_VIEW *fn_1_587C(M752_VIEW *view, s16 del);
void fn_1_58FC(M752_VIEW *view);
void fn_1_5950(M752_VIEW *view);
void fn_1_5954(M752_VIEW *view);
void fn_1_59C0(M752_VIEW *view);
void fn_1_59C4(M752_VIEW *view);
void fn_1_59C8(M752_VIEW *view);
void fn_1_59CC(M752_VIEW *view, M752_EVMSG *msg);
void fn_1_5B40(void);
void fn_1_5D54(M752_EVRECV *recv, M752_EVMSG *msg);
M752_VIEW *fn_1_5D5C(M752_EVRECV *recv, s16 del);
void fn_1_5D64(M752_CTRL *ctrl);
M752_PADCTRL *fn_1_5DD4(M752_PADCTRL *ctrl, struct M752_GPLAYER_s *player);
void fn_1_5E70(M752_PADCTRL *ctrl, M752_PADIN *input);
M752_COMCTRL *fn_1_60D4(M752_COMCTRL *com, struct M752_GPLAYER_s *player, s32 side, s32 unk78, s32 level);
void fn_1_6240(M752_COMCTRL *com, M752_PADIN *input);
void fn_1_6268(M752_COMCTRL *com);
void fn_1_6294(M752_COMCTRL *com);
void fn_1_6328(M752_COMCTRL *com);
void fn_1_632C(M752_COMCTRL *com);
void fn_1_64B4(M752_COMCTRL *com);
void fn_1_68F8(M752_COMCTRL *com);
void fn_1_68FC(M752_COMCTRL *com);
void fn_1_6900(M752_COMCTRL *com, M752_EVMSG *msg);
void fn_1_6AA8(M752_COMCTRL *com);
M752_VECTOR *fn_1_6D60(M752_VECTOR *vec, s16 del);
M752_VECTOR *fn_1_6DF4(M752_VECTOR *vec, s16 del);
M752_COMCTRL *fn_1_6E80(M752_COMCTRL *com, s16 del);
M752_CTRL *fn_1_6F14(M752_CTRL *ctrl, s16 del);
void fn_1_6F78(M752_CTRL *ctrl);
M752_PADCTRL *fn_1_6F7C(M752_PADCTRL *ctrl, s16 del);
void fn_1_6FF4(void);
void fn_1_7220(M752_EVRECV *recv, M752_EVMSG *msg);
M752_COMCTRL *fn_1_7228(M752_EVRECV *recv, s16 del);
ANIMDATA *fn_1_7230(u32 dataNum);
M752_FACTORY *fn_1_7274(M752_FACTORY *factory);
M752_VECTOR *fn_1_7484(M752_VECTOR *vec, s16 del);
M752_VECTOR *fn_1_7518(M752_VECTOR *vec, s16 del);
M752_VECTOR *fn_1_75A4(M752_VECTOR *vec, s16 del);
M752_VECTOR *fn_1_7604(M752_VECTOR *vec, s16 del);
M752_VECTOR *fn_1_765C(M752_VECTOR *vec, s16 del);
M752_VECTOR *fn_1_76F0(M752_VECTOR *vec, s16 del);
M752_FACTORY *fn_1_777C(M752_FACTORY *factory, s16 del);
void fn_1_7888(M752_FACTORY *factory);
void fn_1_78CC(M752_FACTORY *factory);
void fn_1_793C(M752_FACTORY *factory);
void fn_1_79B4(M752_FACTORY *factory);
void fn_1_7A70(M752_FACTORY *factory);
void fn_1_7AB4(M752_FACTORY *factory);
void fn_1_7D6C(M752_FACTORY *factory);
void fn_1_7DB0(M752_FACTORY *factory);
void fn_1_85A8(void);
M752_FACTORY *fn_1_87BC(M752_FACTORY *factory, s16 del);
M752_GPLAYER *fn_1_8818(M752_GPLAYER *player, s32 index, s32 playerNo);
M752_GPLAYER *fn_1_8D5C(M752_GPLAYER *player, s16 del);
struct M752_CTRL_s *fn_1_8F38(M752_GPLAYER *player, s32 playerNo, s32 side, MGPLAYER *mgPlayer);
void fn_1_9010(M752_GPLAYER *player, HuVecF *pos);
void fn_1_91C0(M752_GPLAYER *player);
void fn_1_9274(M752_GPLAYER *player, s32 no, u8 mode, u8 once, float shift);
void fn_1_9360(M752_GPLAYER *player, u32 dataNum);
void fn_1_93D4(M752_GPLAYER *player, M752_EVMSG *msg);
void fn_1_987C(M752_GPLAYER *player);
void fn_1_9940(M752_GPLAYER *player);
void fn_1_99B4(M752_GPLAYER *player);
void fn_1_9A6C(M752_GPLAYER *player);
void fn_1_9B84(M752_GPLAYER *player);
void fn_1_9C00(M752_GPLAYER *player);
void fn_1_9CA4(M752_GPLAYER *player);
void fn_1_9DBC(M752_GPLAYER *player);
void fn_1_9F9C(M752_GPLAYER *player);
void fn_1_A164(M752_GPLAYER *player);
void fn_1_A188(M752_GPLAYER *player);
u8 fn_1_A52C(M752_GPLAYER *player, HuVecF *pos);
void fn_1_A780(M752_GPLAYER *player);
M752_VECTOR *fn_1_A9AC(M752_VECTOR *vec, s16 del);
M752_VECTOR *fn_1_AA40(M752_VECTOR *vec, s16 del);
M752_VECTOR *fn_1_AACC(M752_VECTOR *vec, s16 del);
s16 *fn_1_AB50(M752_VECTOR *vec, u32 i);
void fn_1_ABC8(M752_VECTOR *vec, s16 *pos, s32 num, s16 *value);
M752_LISTENER **fn_1_AF78(M752_LISTENER **ptr, s16 del);
M752_DLIST *fn_1_AFF4(M752_DLIST *list, s16 del);
M752_DLIST *fn_1_B08C(M752_DLIST *list, s16 del);
M752_MODEL **fn_1_B11C(M752_MODEL **slot, s16 del);
M752_DLIST *fn_1_B198(M752_DLIST *list, s16 del);
M752_DLNODE **fn_1_B220(M752_DLNODE **result, M752_DLIST *list, M752_DLNODE **first, M752_DLNODE **last);
M752_DLIST *fn_1_B2FC(M752_DLIST *list);
void fn_1_B330(void);
void fn_1_B788(M752_GPLAYER *player);
void fn_1_B78C(M752_EVRECV *recv, M752_EVMSG *msg);
M752_GPLAYER *fn_1_B794(M752_EVRECV *recv, s16 del);
ANIMDATA *fn_1_B79C(u32 dataNum);
M752_TIMEROBJ *fn_1_B7E0(M752_TIMEROBJ *t);
M752_TIMEROBJ *fn_1_B8AC(M752_TIMEROBJ *t, s16 del);
void fn_1_B96C(M752_TIMEROBJ *t);
void fn_1_B970(M752_TIMEROBJ *t);
void fn_1_B974(M752_TIMEROBJ *t);
u8 fn_1_B9FC(M752_TIMEROBJ *t);
void fn_1_BA54(M752_TIMEROBJ *t, M752_EVMSG *msg);
M752_TIMEROBJ *fn_1_BB44(M752_TIMEROBJ *t, s16 del);
void fn_1_BBA0(void);
void fn_1_BDB4(M752_EVRECV *recv, M752_EVMSG *msg);
M752_TIMEROBJ *fn_1_BDBC(M752_EVRECV *recv, s16 del);
M752_LISTENER *fn_1_BDC4(M752_LISTENER *obj, s16 del);
M752_LINKNODE *fn_1_BE30(M752_LINKNODE *node, s16 del);
void fn_1_BE88(M752_LISTENER *obj);
ANIMDATA *fn_1_BE8C(u32 dataNum);
M752_PITCHER *fn_1_BED0(M752_PITCHER *p, HuVecF *pos);
M752_PITCHER *fn_1_C254(M752_PITCHER *p, s16 del);
void fn_1_C2E0(M752_PITCHER *p);
void fn_1_C328(M752_PITCHER *p);
void fn_1_C32C(M752_PITCHER *p);
void fn_1_C500(M752_PITCHER *p);
void fn_1_C5F8(M752_PITCHER *p);
void fn_1_C5FC(M752_PITCHER *p);
void fn_1_C6B0(M752_PITCHER *p);
void fn_1_C7AC(M752_PITCHER *p);
void fn_1_C93C(M752_PITCHER *p);
void fn_1_C940(M752_PITCHER *p);
void fn_1_C944(M752_PITCHER *p, M752_EVMSG *msg);
void fn_1_CBAC(M752_PITCHER *p);
void fn_1_CBB0(M752_PITCHER *p);
void fn_1_CC2C(M752_PITCHER *p, s32 kind);
void fn_1_D448(void);
void fn_1_D65C(M752_EVRECV *recv, M752_EVMSG *msg);
M752_PITCHER *fn_1_D664(M752_EVRECV *recv, s16 del);
M752_BOAT *fn_1_D66C(M752_BOAT *boat, HuVecF *pos, HuVecF *rot);
M752_BOAT *fn_1_D8D4(M752_BOAT *boat, s16 del);
void fn_1_D960(M752_BOAT *boat);
void fn_1_DA14(M752_BOAT *boat);
void fn_1_DA18(M752_BOAT *boat);
void fn_1_DC6C(M752_BOAT *boat);
void fn_1_DC70(M752_BOAT *boat);
void fn_1_DC74(M752_BOAT *boat, M752_EVMSG *msg);
void fn_1_DC88(M752_BOAT *boat);
void fn_1_DC8C(void);
void fn_1_DEA0(M752_EVRECV *recv, M752_EVMSG *msg);
M752_BOAT *fn_1_DEA8(M752_EVRECV *recv, s16 del);
ANIMDATA *fn_1_DEB0(u32 dataNum);
M752_CALLER *fn_1_DEF4(M752_CALLER *caller, HuVecF *pos);
M752_CALLER *fn_1_E020(M752_CALLER *caller, s16 del);
void fn_1_E0E0(M752_CALLER *caller);
void fn_1_E128(M752_CALLER *caller);
void fn_1_E12C(M752_CALLER *caller);
void fn_1_E1E0(M752_CALLER *caller);
void fn_1_E2E8(M752_CALLER *caller);
void fn_1_E32C(M752_CALLER *caller);
void fn_1_E370(M752_CALLER *caller, M752_EVMSG *msg);
void fn_1_E4DC(M752_CALLER *caller);
void fn_1_E4E0(void);
M752_CALLER *fn_1_E6F4(M752_HOOKOBJ *hook, s16 del);
void fn_1_E6FC(M752_EVRECV *recv, M752_EVMSG *msg);
M752_CALLER *fn_1_E704(M752_EVRECV *recv, s16 del);
ANIMDATA *fn_1_E70C(u32 dataNum);
M752_SPOTS *fn_1_E750(M752_SPOTS *spots);
M752_SPOTS *fn_1_E9A8(M752_SPOTS *spots, s16 del);
void fn_1_EA68(M752_SPOTS *spots);
void fn_1_EAB0(M752_SPOTS *spots);
void fn_1_EAB4(M752_SPOTS *spots);
void fn_1_EAB8(M752_SPOTS *spots, M752_EVMSG *msg);
void fn_1_EAE8(M752_SPOTS *spots);
void fn_1_EAEC(void);
void fn_1_ED00(M752_HOOKOBJ *hook);
M752_SPOTS *fn_1_ED08(M752_HOOKOBJ *hook, s16 del);
void fn_1_ED10(M752_EVRECV *recv, M752_EVMSG *msg);
M752_SPOTS *fn_1_ED18(M752_EVRECV *recv, s16 del);
M752_MTXOBJ *fn_1_ED20(M752_MTXOBJ *obj);
M752_MTXOBJ *fn_1_EDA4(M752_MTXOBJ *obj, s16 del);
void fn_1_EE48(M752_MTXOBJ *obj);
void fn_1_EE4C(M752_MTXOBJ *obj, Mtx mtx);
void fn_1_EE78(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M752_SPLASH *fn_1_EEBC(M752_SPLASH *splash, s32 unused, HuVecF *size, s32 fade);
M752_SPLASH *fn_1_F0E8(M752_SPLASH *splash, s16 del);
void fn_1_F148(M752_SPLASH *splash, HU3D_PARTICLE_DATA *data);
void fn_1_F434(M752_SPLASH *splash, Mtx mtx);
void fn_1_F8FC(M752_SPLASH *splash, HuVecF *pos, float strength);
void fn_1_F970(M752_SPLASH *splash, HuVecF *pos, HuVecF *size, s32 fade);
void fn_1_FD00(M752_SPLASH *splash);
void fn_1_FD0C(M752_SPLASH *splash, s32 camBit);
void fn_1_FD48(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M752_FOUNTAIN *fn_1_FD8C(M752_FOUNTAIN *obj, s32 kind, HuVecF *pos, HuVecF *size, HuVecF *rot);
M752_FOUNTAIN *fn_1_FFA0(M752_FOUNTAIN *obj, s16 del);
void fn_1_10018(M752_FOUNTAIN *obj);
void fn_1_1001C(M752_FOUNTAIN *obj, HU3D_PARTICLE_DATA *data);
void fn_1_1020C(M752_FOUNTAIN *obj, Mtx mtx);
void fn_1_105A8(M752_FOUNTAIN *obj, HuVecF *pos);
void fn_1_107FC(M752_FOUNTAIN *obj);
void fn_1_10808(M752_FOUNTAIN *obj, s32 camBit);
void fn_1_10844(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M752_SURFACE *fn_1_10888(M752_SURFACE *obj, HuVecF *pos, HuVecF *size, HuVecF *rot);
M752_SURFACE *fn_1_10A90(M752_SURFACE *obj, s16 del);
void fn_1_10B08(M752_SURFACE *obj);
void fn_1_10B0C(M752_SURFACE *obj, HU3D_PARTICLE_DATA *data);
void fn_1_10D3C(M752_SURFACE *obj, Mtx mtx);
void fn_1_11118(M752_SURFACE *obj, HuVecF *pos);
void fn_1_113AC(M752_SURFACE *obj);
void fn_1_113B8(HU3D_MODEL *model, Mtx mtx);
M752_RIPPLE *fn_1_113F0(M752_RIPPLE *ripple, s32 unused);
M752_RIPPLE *fn_1_114F4(M752_RIPPLE *ripple, s16 del);
void fn_1_1157C(M752_RIPPLE *ripple, HuVecF *pos, HuVecF *rot, float size, HuVecF *scale);
void fn_1_115FC(M752_RIPPLE *ripple, s32 camBit);
void fn_1_11634(M752_RIPPLE *ripple);
void fn_1_11690(M752_RIPPLE *ripple, Mtx mtx);
void fn_1_11C38(HU3D_MODEL *model, Mtx mtx);
M752_RINGS *fn_1_11C70(M752_RINGS *rings, s32 kind, HuVecF *pos, HuVecF *rot, HuVecF *scale);
M752_RINGS *fn_1_11DD0(M752_RINGS *rings, s16 del);
void fn_1_11E58(M752_RINGS *rings);
void fn_1_11EE4(M752_RINGS *rings);
void fn_1_11F50(M752_RINGS *rings);
void fn_1_11FBC(M752_RINGS *rings, Mtx mtx);
void fn_1_12478(HU3D_MODEL *model, Mtx mtx);
M752_MARKER *fn_1_124B0(M752_MARKER *marker, s32 camBit, float size, s32 layer);
M752_MARKER *fn_1_125DC(M752_MARKER *marker, s16 del);
void fn_1_12664(M752_MARKER *marker, HuVecF *pos);
void fn_1_12680(M752_MARKER *marker, s32 camBit);
void fn_1_126B8(M752_MARKER *marker, float alpha);
void fn_1_126C0(M752_MARKER *marker, s32 layer);
void fn_1_126F8(M752_MARKER *marker);
void fn_1_126FC(M752_MARKER *marker, u8 hide);
void fn_1_12750(M752_MARKER *marker, float size);
void fn_1_12758(M752_MARKER *marker, Mtx mtx);
M752_MARK *fn_1_12B40(M752_MARK *mark, HuVecF *pos);
M752_MARK *fn_1_12C18(M752_MARK *mark, s16 del);
void fn_1_12CBC(M752_MARK *mark);
void fn_1_12CC0(M752_MARK *mark, Mtx mtx);
void fn_1_1300C(void);
void fn_1_13220(M752_HOOKOBJ *hook, Mtx mtx);
M752_MTXOBJ *fn_1_13228(M752_HOOKOBJ *hook, s16 del);
void fn_1_13230(M752_HOOKOBJ *hook, Mtx mtx);
M752_MARK *fn_1_13238(M752_HOOKOBJ *hook, s16 del);
void fn_1_13240(s32 *order, s32 num);
void fn_1_132F4(s32 *out);
void fn_1_133D0(s32 *out);
void fn_1_134AC(s32 *out);
void fn_1_13588(s32 *order);
void fn_1_13644(s32 *first, s32 *last);
void fn_1_138A8(s32 *a, s32 *b, s32 *c);
s32 *fn_1_13998(s32 *first, s32 *last, M752_PIVOT *pred);
s32 *fn_1_13CC4(s32 *first, s32 *last, M752_PIVOT *pred);
void fn_1_140AC(s32 *first, s32 *last);
/* ==== File 1 (0x0-0xA04): the minigame object ==== */

/* Per-file statics of the game's shared header (each game file has its own copy, set by its
 * static init): the wait before and after the round, the camera view and the stage area. */
s32 lbl_1_bss_0;
s32 lbl_1_bss_4;
s32 lbl_1_bss_8;
float lbl_1_bss_C;
float lbl_1_bss_10;
HuVecF lbl_1_data_0[2] = { { -500.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, 500.0f } };
HuVecF lbl_1_data_18[8] = { { -500.0f, 0.0f, -500.0f }, { -200.0f, 0.0f, -500.0f }, { 100.0f, 0.0f, -500.0f },
    { 400.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, 500.0f }, { 100.0f, 0.0f, 500.0f }, { -200.0f, 0.0f, 500.0f },
    { -500.0f, 0.0f, 500.0f } };

/* The factory (lbl_1_bss_20): makes the scene's objects and keeps the shared sprites and the
 * places read from the stage layout model. */


/* The minigame: a core with a thread that runs its script and an event receiver. */

/* One of the two sides of the round, as the judge sees it. */

/* The judge (lbl_1_bss_14): the two players, their places and the result. */

M752_JUDGE *lbl_1_bss_14;
struct M752_TIMEROBJ_s *lbl_1_bss_1C;
M752_FACTORY *lbl_1_bss_20;
extern void *lbl_1_data_78[];

M752_GAME *fn_1_0(M752_GAME *game)
{
    M752_WORLD *world;
    M752_WORLD *made;

    fn_1_24520(&game->core);
    fn_1_2A308(&game->thread, 0x8000);
    fn_1_1C8CC(&game->recv);
    game->core.vtbl = lbl_1_data_78;
    game->thread.vtbl = lbl_1_data_78 + 6;
    game->recv.vtbl = lbl_1_data_78 + 10;
    game->unk36C = 0;
    world = fn_1_185F0(sizeof(M752_WORLD));
    if (world) {
        made = world;
        fn_1_1C1A0(made);
        fn_1_212D0(&made->man);
        fn_1_7274(&made->factory);
        world = made;
    }
    game->world = world;
    fn_1_1C9D4(&game->recv, 0);
    fn_1_145CC(1, 0x30, 0x50, 1.2f);
    fn_1_1459C(0x68, 0x7F, 6000.0f, 1.0f);
    return game;
}

M752_GAME *fn_1_114(M752_GAME *game, s16 del)
{
    M752_WORLD *world;

    if (game) {
        game->core.vtbl = lbl_1_data_78;
        game->thread.vtbl = lbl_1_data_78 + 6;
        game->recv.vtbl = lbl_1_data_78 + 10;
        if (&game->world) {
            world = game->world;
            if (world) {
                fn_1_777C(&world->factory, -1);
                fn_1_213E0(&world->man, -1);
                fn_1_1C274(world, -1);
                fn_1_186F0(world);
            }
        }
        fn_1_1C8E8(&game->recv, 0);
        fn_1_2A384(&game->thread, 0);
        fn_1_245A4(&game->core, 0);
        if (del > 0) {
            fn_1_186F0(game);
        }
    }
    return game;
}

/* Sets the scene up: the stage, the players and the judge. */
void fn_1_1FC(M752_GAME *game)
{
    M752_FACTORY *factory;
    M752_JUDGE *judge;

    fn_1_28D10(OSGetTick());
    factory = lbl_1_bss_20;
    fn_1_7888(factory);
    fn_1_78CC(factory);
    fn_1_793C(factory);
    fn_1_79B4(factory);
    fn_1_7A70(factory);
    fn_1_7AB4(factory);
    fn_1_7D6C(factory);
    fn_1_7DB0(factory);
    judge = fn_1_185F0(sizeof(M752_JUDGE));
    if (judge) {
        judge = fn_1_A40(judge);
    }
}

void fn_1_2B4(M752_GAME *game)
{
    fn_1_2A430(&game->thread, 0);
    fn_1_1C378();
    fn_1_21894();
    MgActorExec();
}

/* The minigame's script: intro, play until one side is done, the result, then the end. */
void fn_1_2F0(M752_GAME *game)
{
    M752_JUDGE *judge = lbl_1_bss_14;
    s32 se;
    s32 i;
    s32 stream;
    s32 j;

    fn_1_1CCEC(0, 0, 0.0f);
    se = fn_1_1454C(0x686);
    fn_1_24E3C();
    while (WipeStatGet()) {
        fn_1_2A4B4(&game->thread, 0);
    }
    for (i = 0; i < fn_1_760(4.0f); i++) {
        fn_1_2A4B4(&game->thread, 0);
    }
    fn_1_1CCEC(0, 1, 0.0f);
    fn_1_1CCEC(0, 2, 0.0f);
    fn_1_24AA0();
    stream = HuAudBGMPlay(0x3B);
    while (!fn_1_24B60()) {
        fn_1_2A4B4(&game->thread, 0);
    }
    fn_1_1CCEC(0, 3, 0.0f);
    while (!fn_1_570(game)) {
        fn_1_2A4B4(&game->thread, 0);
    }
    fn_1_1CCEC(0, 7, 0.0f);
    HuAudSStreamFadeOut(stream, 1000);
    fn_1_24B00();
    while (!fn_1_24B60()) {
        fn_1_2A4B4(&game->thread, 0);
    }
    fn_1_610(game);
    fn_1_24EBC(game ? &game->thread : NULL);
    fn_1_1CCEC(0, 8, 0.0f);
    fn_1_24F1C(game ? &game->thread : NULL);
    fn_1_1CCEC(0, 9, 0.0f);
    if (judge->wins >= 1) {
        HuAudJinglePlay(0x68);
    }
    else {
        HuAudJinglePlay(0x6A);
    }
    fn_1_24BDC();
    for (j = 0; j < lbl_1_bss_8; j++) {
        fn_1_2A4B4(&game->thread, 0);
    }
    fn_1_14574(se);
    fn_1_24E94();
    while (TRUE) {
        fn_1_2A4B4(&game->thread, -1);
    }
}

/* TRUE once either side is done or the round object says so. */
u8 fn_1_570(M752_GAME *game)
{
    M752_JUDGE *judge = lbl_1_bss_14;
    struct M752_TIMEROBJ_s *round = lbl_1_bss_1C;
    u8 done = FALSE;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (judge->sides[i].done) {
            done = TRUE;
        }
    }
    if (done) {
        return TRUE;
    }
    return fn_1_B9FC(round);
}

/* The result: each side that is not done counts as a win and is told so. */
void fn_1_610(M752_GAME *game)
{
    M752_JUDGE *judge = lbl_1_bss_14;
    s32 i;
    u8 done;

    if (judge->sides[0].done || judge->sides[1].done) {
        for (i = 0; i < 2; i++) {
            done = judge->sides[i].done;
            if (!done) {
                judge->wins++;
                fn_1_249B8(judge->sides[i].unk10);
            }
        }
    }
}

void fn_1_6B0(M752_GAME *game) { }

/* The game's event handler: nothing to do for any event. */
void fn_1_6B4(M752_GAME *game, M752_EVMSG *msg)
{
    switch (msg->p1) {
        case 3:
        case 8:
        default:
            break;
    }
}

M752_WORLD **fn_1_6D4(M752_WORLD **owner, s16 del)
{
    M752_WORLD *world;

    if (owner) {
        world = *owner;
        if (world) {
            fn_1_777C(&world->factory, -1);
            fn_1_213E0(&world->man, -1);
            fn_1_1C274(world, -1);
            fn_1_186F0(world);
        }
        if (del > 0) {
            fn_1_186F0(owner);
        }
    }
    return owner;
}

float fn_1_760(float sec)
{
    return 60.0f * sec;
}

void fn_1_774(void)
{
    lbl_1_bss_0 = fn_1_A18(2);
    lbl_1_bss_4 = fn_1_A04(3.5);
    lbl_1_bss_8 = fn_1_A04(3.5);
    lbl_1_bss_C = 0.27240694f;
    lbl_1_bss_10 = 75.0f;
    lbl_1_data_0[0].x = -500.0f;
    lbl_1_data_0[0].z = -500.0f;
    lbl_1_data_0[1].x = 400.0f;
    lbl_1_data_0[1].z = 500.0f;
    lbl_1_data_18[0].x = -500.0f;
    lbl_1_data_18[0].z = -500.0f;
    lbl_1_data_18[1].x = -200.0f;
    lbl_1_data_18[1].z = -500.0f;
    lbl_1_data_18[2].x = 100.0f;
    lbl_1_data_18[2].z = -500.0f;
    lbl_1_data_18[3].x = 400.0f;
    lbl_1_data_18[3].z = -500.0f;
    lbl_1_data_18[4].x = 400.0f;
    lbl_1_data_18[4].z = 500.0f;
    lbl_1_data_18[5].x = 100.0f;
    lbl_1_data_18[5].z = 500.0f;
    lbl_1_data_18[6].x = -200.0f;
    lbl_1_data_18[6].z = 500.0f;
    lbl_1_data_18[7].x = -500.0f;
    lbl_1_data_18[7].z = 500.0f;
}

/* ==== File 2 (0xA04-0x1898): seconds to frames, the game's thunks and the judge ==== */

double fn_1_A04(double sec)
{
    return 60.0 * sec;
}

s32 fn_1_A18(s32 sec)
{
    return sec * 60;
}

/* The game's thread and receiver methods, called with the base (0x30 and 0x368 into it). */
#ifdef __MWERKS__
asm void fn_1_A20(M752_THREAD *thread)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_2F0
}

asm M752_GAME *fn_1_A28(M752_THREAD *thread, s16 del)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_114
}

asm void fn_1_A30(M752_EVRECV *recv, M752_EVMSG *msg)
{
    nofralloc
    subi r3, r3, 0x368
    b fn_1_6B4
}

asm M752_GAME *fn_1_A38(M752_EVRECV *recv, s16 del)
{
    nofralloc
    subi r3, r3, 0x368
    b fn_1_114
}
#else
void fn_1_A20(M752_THREAD *thread)
{
    fn_1_2F0((M752_GAME *)((u8 *)thread - 0x30));
}

M752_GAME *fn_1_A28(M752_THREAD *thread, s16 del)
{
    return fn_1_114((M752_GAME *)((u8 *)thread - 0x30), del);
}

void fn_1_A30(M752_EVRECV *recv, M752_EVMSG *msg)
{
    fn_1_6B4((M752_GAME *)((u8 *)recv - 0x368), msg);
}

M752_GAME *fn_1_A38(M752_EVRECV *recv, s16 del)
{
    return fn_1_114((M752_GAME *)((u8 *)recv - 0x368), del);
}
#endif

extern void *lbl_1_data_13C[];
extern M752_PTMF lbl_1_data_130;

M752_JUDGE *fn_1_A40(M752_JUDGE *judge)
{
    s32 i;
    s32 j;

    fn_1_21188(&judge->listener, 4);
    lbl_1_bss_14 = &judge->players ? judge : NULL;
    judge->listener.vtbl = lbl_1_data_13C;
    M752_VecInit(&judge->players);
    fn_1_DBC(judge);
    fn_1_104C(judge);
    judge->unk64 = 99;
    judge->wins = 0;
    judge->unk6C = 0;
    judge->unk70 = 0;
    judge->unk75 = 0;
    judge->unk74 = 0;
    judge->unk76 = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            judge->unk77[i][j] = 0;
        }
    }
    M752_SETSTATE(judge, lbl_1_data_130);
    return judge;
}

M752_VECTOR *fn_1_B84(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_186F0(vec->data);
        }
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

M752_VECTOR *fn_1_C18(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_186F0(vec->data);
        }
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

M752_JUDGE *fn_1_CA4(M752_JUDGE *judge, s16 del)
{
    if (judge) {
        judge->listener.vtbl = lbl_1_data_13C;
        if (&judge->players && &judge->players && &judge->players && judge->players.data) {
            fn_1_186F0(judge->players.data);
        }
        if (&judge->players) {
            lbl_1_bss_14 = NULL;
        }
        fn_1_21264(&judge->listener, 0);
        if (del > 0) {
            fn_1_186F0(judge);
        }
    }
    return judge;
}

void fn_1_D80(M752_JUDGE *judge)
{
    fn_1_10A0(judge);
    judge->frame++;
}

/* Finds the two players (event id 1) and records them and their starting places. */
void fn_1_DBC(M752_JUDGE *judge)
{
    M752_VECTOR list;
    s32 i;
    M752_SIDE *side;
    M752_GPLAYER *player;

    M752_VecInit(&list);
    fn_1_21DD4(1, &list);
    for (i = 0; i < 2; i++) {
        side = &judge->sides[i];
        player = ((M752_GPLAYER **)list.data)[i];
        side->player = player->mgPlayer;
        side->pos = player->pos;
        side->done = 0;
        side->unk1C = 0;
        side->unk10 = player->playerNo;
        side->unk14 = player->index;
        side->unk18 = player->charNo;
        fn_1_12CC(&judge->players, (u32 *)judge->players.data + judge->players.size, 1, (u32 *)&player);
    }
    if (list.data) {
        fn_1_186F0(list.data);
    }
}

M752_VECTOR *fn_1_F2C(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_186F0(vec->data);
        }
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

M752_VECTOR *fn_1_FC0(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_186F0(vec->data);
        }
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

void fn_1_104C(M752_JUDGE *judge)
{
    s32 i;

    judge->frame = 0;
    judge->unk84 = -1;
    judge->unk88 = -1;
    judge->unk90 = 0;
    for (i = 0; i < 4; i++) {
        judge->unk8C[i] = 0;
    }
}

/* Follows the players' places. */
void fn_1_10A0(M752_JUDGE *judge)
{
    M752_VECTOR list;
    s32 i;
    M752_SIDE *side;
    M752_GPLAYER *player;

    M752_VecInit(&list);
    fn_1_21DD4(1, &list);
    for (i = 0; i < 2; i++) {
        side = &judge->sides[i];
        player = ((M752_GPLAYER **)list.data)[i];
        side->pos = player->pos;
    }
    if (list.data) {
        fn_1_186F0(list.data);
    }
}

void fn_1_117C(M752_JUDGE *judge) { }

s32 fn_1_1180(M752_JUDGE *judge, s32 slot)
{
    return *fn_1_1254(&judge->players, slot);
}

/* The judge's states (nothing to do). */
void fn_1_11C4(M752_JUDGE *judge) { }

void fn_1_11C8(M752_JUDGE *judge) { }

void fn_1_11CC(M752_JUDGE *judge) { }

M752_VECTOR *fn_1_11D0(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M752_VecData(vec)) {
            M752_VecFree(vec);
        }
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

s32 *fn_1_1254(M752_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M752_STDERR, "vector::at index out of range");
        fn_800F6464();
    }
    return (s32 *)vec->data + i;
}

void fn_1_12CC(M752_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M752_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}

float lbl_1_bss_30;
float lbl_1_bss_34;
HuVecF lbl_1_data_B8[2] = { { -500.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, 500.0f } };
HuVecF lbl_1_data_D0[8] = { { -500.0f, 0.0f, -500.0f }, { -200.0f, 0.0f, -500.0f }, { 100.0f, 0.0f, -500.0f },
    { 400.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, 500.0f }, { 100.0f, 0.0f, 500.0f }, { -200.0f, 0.0f, 500.0f },
    { -500.0f, 0.0f, 500.0f } };

void fn_1_1684(void)
{
    lbl_1_bss_30 = 0.27240694f;
    lbl_1_bss_34 = 75.0f;
    lbl_1_data_B8[0].x = -500.0f;
    lbl_1_data_B8[0].z = -500.0f;
    lbl_1_data_B8[1].x = 400.0f;
    lbl_1_data_B8[1].z = 500.0f;
    lbl_1_data_D0[0].x = -500.0f;
    lbl_1_data_D0[0].z = -500.0f;
    lbl_1_data_D0[1].x = -200.0f;
    lbl_1_data_D0[1].z = -500.0f;
    lbl_1_data_D0[2].x = 100.0f;
    lbl_1_data_D0[2].z = -500.0f;
    lbl_1_data_D0[3].x = 400.0f;
    lbl_1_data_D0[3].z = -500.0f;
    lbl_1_data_D0[4].x = 400.0f;
    lbl_1_data_D0[4].z = 500.0f;
    lbl_1_data_D0[5].x = 100.0f;
    lbl_1_data_D0[5].z = 500.0f;
    lbl_1_data_D0[6].x = -200.0f;
    lbl_1_data_D0[6].z = 500.0f;
    lbl_1_data_D0[7].x = -500.0f;
    lbl_1_data_D0[7].z = 500.0f;
}

/* ==== File 3 (0x1898-0x19CC): ObjectSetup ==== */

M752_TREE *fn_1_1898(M752_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_14 = NULL;
        if (del > 0) {
            fn_1_186F0(tree);
        }
    }
    return tree;
}

void ObjectSetup(void)
{
    M752_GAME *game = fn_1_185F0(sizeof(M752_GAME));
    if (game) {
        game = fn_1_0(game);
    }
    fn_1_24730(&game->core);
}

s32 lbl_1_bss_38;
s32 lbl_1_bss_3C;
s32 lbl_1_bss_40;

void fn_1_194C(void)
{
    lbl_1_bss_38 = fn_1_A18(2);
    lbl_1_bss_3C = fn_1_A04(3.5);
    lbl_1_bss_40 = fn_1_A04(3.5);
}

/* Game data of files 1 and 2: the game's vtables and the judge's. */
void *lbl_1_data_78[16] = { NULL, NULL, fn_1_114, fn_1_1FC, fn_1_2B4, fn_1_6B0, NULL, NULL, fn_1_A28, fn_1_A20, NULL, NULL,
    fn_1_A38, fn_1_A30, fn_1_6B4, fn_1_2F0 };
M752_PTMF lbl_1_data_130 = { 0, -1, fn_1_11C4 };
void *lbl_1_data_13C[4] = { NULL, NULL, fn_1_CA4, fn_1_D80 };
/* ==== File 4 (0x19CC-0x49CC): the pool (two rows of four lanes), the screen copy and the
 * water surface ==== */

ANIMDATA *fn_1_19CC(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    return anim;
}

/* One lane of the pool (0xA0): a floor and its collision, a float that bobs and sways, its
 * splash effects and the ripples it leaves. */

/* The pool (event id 3, lbl_1_bss_54). */


M752_FIELD *lbl_1_bss_54;
float lbl_1_bss_48;
float lbl_1_bss_4C;
float lbl_1_bss_50;
HuVecF lbl_1_data_1A8[2] = { { -500.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, 500.0f } };
HuVecF lbl_1_data_1C0[8] = { { -500.0f, 0.0f, -500.0f }, { -200.0f, 0.0f, -500.0f }, { 100.0f, 0.0f, -500.0f },
    { 400.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, 500.0f }, { 100.0f, 0.0f, 500.0f }, { -200.0f, 0.0f, 500.0f },
    { -500.0f, 0.0f, 500.0f } };

extern void *lbl_1_data_2E4[];
extern M752_PTMF lbl_1_data_220;
extern M752_PTMF lbl_1_data_22C;
extern M752_PTMF lbl_1_data_238;
extern M752_PTMF lbl_1_data_244;

static const HuVecF lbl_1_rodata_110 = { 0.0f, 3000.0f, 100.0f };
static const HuVecF lbl_1_rodata_11C = { 0.0f, 0.0f, -100.0f };
static const u32 lbl_1_rodata_100[4] = { 0x820011, 0x820012, 0x820013, 0x820014 };
static const s32 lbl_1_rodata_128[2] = { 1, -1 };
static const HuVecF lbl_1_rodata_130 = { 0.0f, 0.0f, 0.0f };
static const HuVecF lbl_1_rodata_13C = { 1.0f, 1.0f, 1.2f };
static const HuVecF lbl_1_rodata_148 = { 0.5f, 1.0f, 5.0f };
static const HuVecF lbl_1_rodata_154 = { 2.0f, 2.0f, 2.0f };
static const M752_S16X9 lbl_1_rodata_160 = { { 0, 0, 0, 0, 0, 0, 0, 0, 0 } };

void fn_1_257C(M752_LANE *lane);

M752_FIELD *fn_1_1A10(M752_FIELD *field)
{
    HuVecF eye;
    HuVecF at;
    HuVecF dir;
    HuVecF lightPos;
    HuVecF up;
    s32 dirs[2];
    s32 side;
    s32 j;
    M752_LANE *lane;
    M752_MODEL *model;
    float x;
    float y;
    float z;
    HuVecF markPos;
    HuVecF rot;
    HuVecF scaleA;
    HuVecF scaleB;
    HuVecF surfA;
    HuVecF surfB;
    HuVecF splashScale;
    s32 k;
    s32 m;
    s32 r;
    s32 i;
    M752_S16X9 ids;

    fn_1_21188(&field->listener, 3);
    lbl_1_bss_54 = &field->recv ? field : NULL;
    fn_1_1C8CC(&field->recv);
    field->listener.vtbl = lbl_1_data_2E4;
    field->recv.vtbl = lbl_1_data_2E4 + 4;
    M752_VecInit(&field->unk14);
    __construct_array(field->lanes, fn_1_257C, NULL, sizeof(M752_LANE), 8);
    field->fast = 1;
    field->splash = 1;
    field->frames = 0;
    fn_1_1C9D4(&field->recv, 0);
    eye = lbl_1_rodata_110;
    at = lbl_1_rodata_11C;
    PSVECSubtract(&at, &eye, &dir);
    PSVECNormalize(&dir, &dir);
    Hu3DShadowCreate(40.0f, 1000.0f, 8000.0f);
    PSVECScale(&dir, &lightPos, -3000.0f);
    PSVECAdd(&lightPos, &at, &lightPos);
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Hu3DShadowPosSet(&lightPos, &up, &at);
    Hu3DShadowColSet(0, 0, 0x40);
    Hu3DShadowSizeSet(0xC0);
    Hu3DShadowTPLvlSet(0.3f);
    dirs[0] = lbl_1_rodata_128[0];
    dirs[1] = lbl_1_rodata_128[1];
    model = fn_1_185F0(sizeof(M752_MODEL));
    if (model) {
        model = fn_1_25174(model, 0x820000);
    }
    field->stage = model;
    model = fn_1_185F0(sizeof(M752_MODEL));
    if (model) {
        model = fn_1_25174(model, 0x820001);
    }
    field->unk24 = model;
    model = fn_1_185F0(sizeof(M752_MODEL));
    if (model) {
        model = fn_1_25174(model, 0x820003);
    }
    field->unk2C = model;
    for (side = 0; side < 2; side++) {
        for (j = 0; j < 4; j++) {
            lane = &field->lanes[side][j];
            model = fn_1_185F0(sizeof(M752_MODEL));
            if (model) {
                model = fn_1_25174(model, lbl_1_rodata_100[j]);
            }
            lane->model = model;
            fn_1_259B4(lane->model, 2);
            fn_1_259EC(lane->model, 1);
            fn_1_261A0(lane->model);
            model = fn_1_185F0(sizeof(M752_MODEL));
            if (model) {
                model = fn_1_25174(model, 0x820004);
            }
            lane->colModel = model;
            fn_1_259B4(lane->colModel, 2);
            fn_1_259EC(lane->colModel, 1);
            fn_1_25620(lane->colModel, 1);
            lane->bob = fn_1_28E24(-5.0f, 5.0f);
            lane->bobMax = 0.0f;
            lane->bobSpeed = 0.5f;
            lane->bobAmp = 5.0f;
            lane->bobDir = 0;
            lane->swaySpeed = fn_1_28E24(0.5f, 1.0f);
            lane->swayMax = 15.0f;
            lane->sway = 0.0f;
            lane->swayDir = 0;
            lane->phase = 0;
            lane->scale = 1.0f;
            lane->speed = 1;
            lane->scale = 1.0f;
            lane->timer = 0;
            lane->unk50 = 0;
            z = lbl_1_data_1A8[side].z;
            y = lbl_1_data_1A8[side].y;
            x = lbl_1_data_1A8[side].x + (float)j * ((float)dirs[side] * 300.0f);
            lane->pos.x = x;
            lane->pos.y = y;
            lane->pos.z = z;
            fn_1_25740(lane->model, &lane->pos);
            fn_1_25740(lane->colModel, &lane->pos);
            markPos = lane->pos;
            z = markPos.z + 30.000002f;
            y = markPos.y - 200.0f;
            x = markPos.x;
            markPos.x = x;
            markPos.y = y;
            markPos.z = z;
            lane->mark = fn_1_185F0(0x28);
            if (lane->mark) {
                lane->mark = fn_1_12B40(lane->mark, &markPos);
            }
            rot = lbl_1_rodata_130;
            scaleA = lbl_1_rodata_13C;
            scaleB = lbl_1_rodata_148;
            surfA = lane->pos;
            surfB = lane->pos;
            surfA.z += 150.0f;
            surfA.y -= 50.0f;
            surfB.z += 150.0f;
            surfB.y -= 50.0f;
            lane->surface = fn_1_185F0(0x44);
            if (lane->surface) {
                lane->surface = fn_1_10888(lane->surface, &surfA, &scaleA, &rot);
            }
            lane->under = 0;
            lane->ripple = 0;
            lane->rippleTime = fn_1_28E24(0.0f, 0.3f);
            for (k = 0; k < 3; k++) {
                for (m = 0; m < 4; m++) {
                    splashScale = lbl_1_rodata_154;
                    lane->splashes[k][m] = fn_1_185F0(0x30);
                    if (lane->splashes[k][m]) {
                        lane->splashes[k][m] = fn_1_EEBC(lane->splashes[k][m], 1, &splashScale, 10);
                    }
                }
            }
            for (r = 0; r < 4; r++) {
                lane->ripples[r] = fn_1_185F0(0x48);
                if (lane->ripples[r]) {
                    lane->ripples[r] = fn_1_113F0(lane->ripples[r], 1);
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        field->unk530[i] = 0;
    }
    fn_1_259B4(field->stage, 2);
    fn_1_259EC(field->stage, 1);
    fn_1_26078(field->stage);
    fn_1_25AD8(field->stage, 0);
    fn_1_259B4(field->unk24, 1);
    fn_1_259EC(field->unk24, 1);
    fn_1_25AD8(field->unk24, 0);
    fn_1_259B4(field->unk2C, 1);
    fn_1_259EC(field->unk2C, 1);
    fn_1_25620(field->unk2C, 1);
    Hu3DModelCameraInfoSet(field->stage->id, 1);
    ids = lbl_1_rodata_160;
    ids.v[0] = field->lanes[0][0].colModel->id;
    ids.v[1] = field->lanes[0][1].colModel->id;
    ids.v[2] = field->lanes[0][2].colModel->id;
    ids.v[3] = field->lanes[0][3].colModel->id;
    ids.v[4] = field->lanes[1][0].colModel->id;
    ids.v[5] = field->lanes[1][1].colModel->id;
    ids.v[6] = field->lanes[1][2].colModel->id;
    ids.v[7] = field->lanes[1][3].colModel->id;
    ids.v[8] = field->unk2C->id;
    MgActorColMapInit(ids.v, 9, 0x28);
    for (i = 0; i < 8; i++) {
        MgActorColMapMaskSet(i, 1);
    }
    MgActorColMapMaskSet(8, 0x10);
    field->frames = fn_1_760(0.0f);
    M752_SETSTATE(field, lbl_1_data_220);
    return field;
}

void fn_1_257C(M752_LANE *lane)
{
    lane->timer = 0;
}

M752_VECTOR *fn_1_2588(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_186F0(vec->data);
        }
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

M752_VECTOR *fn_1_261C(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_186F0(vec->data);
        }
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

M752_FIELD *fn_1_26A8(M752_FIELD *field, s16 del)
{
    if (field) {
        field->listener.vtbl = lbl_1_data_2E4;
        field->recv.vtbl = lbl_1_data_2E4 + 4;
        if (&field->unk14 && &field->unk14 && &field->unk14 && M752_VecData(&field->unk14)) {
            M752_VecFree(&field->unk14);
        }
        fn_1_1C8E8(&field->recv, 0);
        if (&field->recv) {
            lbl_1_bss_54 = NULL;
        }
        fn_1_21264(&field->listener, 0);
        if (del > 0) {
            fn_1_186F0(field);
        }
    }
    return field;
}

static const HuVecF lbl_1_rodata_1C0 = { 0.0f, 180.0f, 0.0f };
static const HuVecF lbl_1_rodata_1CC = { 1.5f, 2.0f, 1.5f };
static const HuVecF lbl_1_rodata_1D8 = { 1.5f, 2.5f, 1.5f };

/* Runs the state, then each lane: its splash as it goes under or comes back up, and its
 * ripples while it is in the water. */
void fn_1_27A0(M752_FIELD *field)
{
    s32 side;
    s32 j;
    M752_LANE *lane;
    HuVecF rot;
    HuVecF pos;
    float z;
    float y;
    float x;
    HuVecF scaleDown;
    HuVecF scaleUp;

    if (fn_1_184A8(&field->state)) {
        M752_CALLPTMF1(field->state, field);
    }
    for (side = 0; side < 2; side++) {
        for (j = 0; j < 4; j++) {
            lane = &field->lanes[side][j];
            rot = lbl_1_rodata_1C0;
            pos = lane->pos;
            z = pos.z + 50.0f;
            y = -50.0;
            x = pos.x;
            pos.x = x;
            pos.y = y;
            pos.z = z;
            scaleDown = lbl_1_rodata_1CC;
            scaleUp = lbl_1_rodata_1D8;
            fn_1_25740(lane->colModel, &lane->pos);
            fn_1_25740(lane->model, &lane->pos);
            fn_1_2597C(lane->model, lane->scale);
            if (lane->pos.y >= -100.0f) {
                fn_1_2A5C(field, &lane->pos, &rot, 1.0f, side, j);
            }
            switch (lane->under) {
                case 0:
                    if (lane->pos.y <= -80.0f) {
                        fn_1_113AC(lane->surface);
                        lane->under = 1;
                        if (field->splash) {
                            fn_1_1454C(0x687);
                            fn_1_35A8(field, lane, &lane->pos, &scaleDown, 4);
                        }
                    }
                    break;
                case 1:
                    if (lane->pos.y > -80.0f) {
                        fn_1_11118(lane->surface, &lane->pos);
                        lane->under = 0;
                        if (field->splash) {
                            fn_1_1454C(0x688);
                            fn_1_35A8(field, lane, &pos, &scaleUp, 4);
                        }
                    }
                    break;
            }
        }
    }
    fn_1_31EC(field);
}

static const HuVecF lbl_1_rodata_1F8 = { 2.0f, 1.0f, 2.5f };
static const HuVecF lbl_1_rodata_204 = { 0.0f, 0.0f, -60.000004f };

/* Every 0.2 s starts the lane's next ripple just ahead of it. */
void fn_1_2A5C(M752_FIELD *field, HuVecF *pos, HuVecF *rot, float scale, s32 side, s32 j)
{
    M752_LANE *lane = &field->lanes[side][j];
    HuVecF at;
    HuVecF size;
    HuVecF vel;

    at = *pos;
    at.z += 50.0f;
    size = lbl_1_rodata_1F8;
    at.y -= 50.0f;
    at.z -= 100.0f;
    vel = lbl_1_rodata_204;
    lane->rippleTime = lane->rippleTime + 0.016666666666666666;
    if (lane->rippleTime > 0.2f) {
        fn_1_1157C(lane->ripples[lane->ripple], &at, rot, 0.5f, &size);
        lane->ripple++;
        lane->ripple = lane->ripple % 4;
        lane->rippleTime = 0.0f;
    }
}

/* The field's states. */
void fn_1_2BF4(M752_FIELD *field) { }

void fn_1_2BF8(M752_FIELD *field)
{
    fn_1_2CC4(field);
}

/* Speeds every lane up and goes back to waiting. */
void fn_1_2C20(M752_FIELD *field)
{
    s32 side;
    s32 j;
    M752_LANE *lane;

    for (side = 0; side < 2; side++) {
        for (j = 0; j < 4; j++) {
            lane = &field->lanes[side][j];
            lane->speed = 1;
        }
    }
    M752_SETSTATE(field, lbl_1_data_22C);
}

void fn_1_2CC0(M752_FIELD *field) { }

/* Moves the lanes of each column (one on each side) together: a column the judge has marked
 * sinks, waits under the water and comes back up. */
void fn_1_2CC4(M752_FIELD *field)
{
    M752_JUDGE *judge = lbl_1_bss_14;
    float wait;
    s32 j;
    M752_LANE *a;
    M752_LANE *b;
    u8 done;

    wait = 1.6f - 0.1f * (float)judge->unk70;
    if (field->fast) {
        wait = 1.0f;
    }
    for (j = 0; j < 4; j++) {
        a = &field->lanes[0][j];
        b = &field->lanes[1][j];
        switch (a->phase) {
            case 0:
                if (judge->unk8C[j]) {
                    a->timer = fn_1_760(wait);
                    a->phase = 1;
                    a->speed = 3;
                    b->timer = fn_1_760(wait);
                    b->phase = 1;
                    b->speed = 3;
                    judge->unk8C[j] = 0;
                    judge->unk77[0][j] = 1;
                    judge->unk77[1][j] = 1;
                }
                break;
            case 1:
                done = FALSE;
                if (a->timer > 0 && --a->timer == 0) {
                    done = TRUE;
                }
                if (done) {
                    a->speed = 1;
                    a->phase = 2;
                    b->speed = 1;
                    b->phase = 2;
                }
                break;
            case 2:
                if (a->pos.y >= lbl_1_bss_50) {
                    a->pos.y = a->pos.y + lbl_1_bss_50 / 30.0f;
                    b->pos.y = b->pos.y + lbl_1_bss_50 / 30.0f;
                    if (a->pos.y <= lbl_1_bss_50) {
                        a->timer = fn_1_760(1.0f);
                        a->phase = 3;
                        b->timer = fn_1_760(1.0f);
                        b->phase = 3;
                    }
                }
                break;
            case 3:
                done = FALSE;
                if (a->timer > 0 && --a->timer == 0) {
                    done = TRUE;
                }
                if (done) {
                    a->phase = 4;
                    b->phase = 4;
                }
                break;
            case 4:
                if (a->pos.y < 0.0f) {
                    a->pos.y = a->pos.y - lbl_1_bss_50 / 30.0f;
                    b->pos.y = b->pos.y - lbl_1_bss_50 / 30.0f;
                    if (a->pos.y >= 0.0f) {
                        a->timer = fn_1_760(wait);
                        a->phase = 0;
                        b->timer = fn_1_760(wait);
                        b->phase = 0;
                        judge->unk77[0][j] = 0;
                        judge->unk77[1][j] = 0;
                    }
                }
                break;
        }
    }
}

/* The field's event handler. */
void fn_1_30B4(M752_FIELD *field, M752_EVMSG *msg)
{
    switch (msg->p1) {
        case 0:
            M752_SETSTATE(field, lbl_1_data_238);
            break;
        case 3:
            field->fast = 0;
            break;
        case 7:
            M752_SETSTATE(field, lbl_1_data_244);
            break;
        case 8:
            field->splash = 0;
            fn_1_3510(field);
            break;
    }
}

/* Deletes a model the factory holds. */
void fn_1_31A0(void *unused, M752_MODEL *model)
{
    if (model) {
        if (model) {
            fn_1_255D8(model, -1);
        }
        fn_1_186F0(model);
    }
}

static const HuVecF lbl_1_rodata_230 = { 0.0f, 0.0f, 0.0f };

/* Each lane bobs up and down and sways from side to side. */
void fn_1_31EC(M752_FIELD *field)
{
    s32 side;
    s32 j;
    M752_LANE *lane;
    HuVecF pos;
    HuVecF rot;

    for (side = 0; side < 2; side++) {
        for (j = 0; j < 4; j++) {
            lane = &field->lanes[side][j];
            pos = lane->pos;
            switch (lane->bobDir) {
                case 0:
                    lane->bob = lane->bob + lane->bobSpeed * (float)lane->speed;
                    if (lane->bob > lane->bobAmp * (float)lane->speed) {
                        lane->bobDir = 1;
                        lane->bobSpeed = fn_1_28E24(0.3f, 0.6f);
                    }
                    break;
                case 1:
                    lane->bob = lane->bob - lane->bobSpeed * (float)lane->speed;
                    if (lane->bob < -lane->bobAmp * (float)lane->speed) {
                        lane->bobDir = 0;
                        lane->bobSpeed = fn_1_28E24(0.3f, 0.6f);
                    }
                    break;
            }
            rot = lbl_1_rodata_230;
            rot.z = lane->bob;
            fn_1_257D0(lane->model, &rot);
            fn_1_257D0(lane->colModel, &rot);
            switch (lane->swayDir) {
                case 0:
                    lane->sway = lane->sway + lane->swaySpeed;
                    if (lane->sway > lane->swayMax) {
                        lane->swayDir = 1;
                        lane->sway = lane->swayMax;
                        lane->swaySpeed = fn_1_28E24(0.5f, 1.0f);
                    }
                    break;
                case 1:
                    lane->sway = lane->sway - lane->swaySpeed;
                    if (lane->sway < -lane->swayMax) {
                        lane->swayDir = 0;
                        lane->sway = -lane->swayMax;
                        lane->swaySpeed = fn_1_28E24(0.5f, 1.0f);
                    }
                    break;
            }
            pos.y = pos.y + lane->sway;
            fn_1_25740(lane->model, &pos);
            fn_1_25740(lane->colModel, &pos);
        }
    }
}

/* Puts every lane back at the surface. */
void fn_1_3510(M752_FIELD *field)
{
    s32 side;
    s32 j;
    M752_LANE *lane;

    for (side = 0; side < 2; side++) {
        for (j = 0; j < 4; j++) {
            lane = &field->lanes[side][j];
            lane->pos.y = 0.0f;
        }
    }
    printf("\x8D\x82\x82\xB3\x82\xF0\x8F\x89\x8A\xFA\x8F\xF3\x91\xD4\x82\xC9\x82\xB5\x82\xDC\x82\xB5\x82\xBD\n");
}

/* Starts the lane's splash effects in a 3 by 4 grid around pos. */
void fn_1_35A8(M752_FIELD *field, M752_LANE *lane, HuVecF *pos, HuVecF *scale, s32 num)
{
    s32 k;
    s32 m;
    HuVecF at;
    float ofsZ;
    float z;
    float y;
    float ofsX;
    float x;

    for (k = 0; k < 3; k++) {
        for (m = 0; m < 4; m++) {
            at = *pos;
            ofsZ = 100.0f * (float)m;
            z = at.z - 150.0f + ofsZ;
            y = at.y;
            ofsX = 100.0f * (0.8f * (float)k);
            x = at.x - 100.0f + ofsX;
            at.x = x;
            at.y = y;
            at.z = z;
            fn_1_F8FC(lane->splashes[k][m], &at, 0.8f);
            fn_1_F970(lane->splashes[k][m], &at, scale, num);
            fn_1_FD00(lane->splashes[k][m]);
        }
    }
}

/* The screen copy (0x48; event id 3, hook vtbl at 0x14): copies the frame into a texture that
 * the water draws through. */

extern void *lbl_1_data_2A0[];
extern void *lbl_1_data_2C4[];
u8 lbl_1_data_28E = 0;

static inline void M752_ScrCopyInit(M752_SCRCOPY *copy, s32 cam)
{
    u32 size;
    M752_VECTOR *buf;

    fn_1_21188(&copy->listener, 3);
    fn_1_2371C(&copy->hook);
    copy->listener.vtbl = lbl_1_data_2C4;
    copy->hook.vtbl = lbl_1_data_2C4 + 4;
    copy->listener.vtbl = lbl_1_data_2A0;
    copy->hook.vtbl = lbl_1_data_2A0 + 4;
    size = GXGetTexBufferSize(320, 240, GX_TF_RGB565, GX_FALSE, 0);
    buf = &copy->buf;
    M752_VecInit(buf);
    fn_1_46A8(buf, size, &lbl_1_data_28E);
    copy->cam = cam;
    fn_1_259EC(&copy->hook.model, 1);
    fn_1_259B4(&copy->hook.model, 4);
    GXInitTexObj(&copy->tex, copy->buf.data, 320, 240, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&copy->tex, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
}

M752_SCRCOPY *fn_1_37AC(M752_SCRCOPY *copy, s32 cam)
{
    M752_ScrCopyInit(copy, cam);
    return copy;
}

M752_VECTOR *fn_1_3914(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_186F0(vec->data);
        }
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

M752_VECTOR *fn_1_39A8(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_186F0(vec->data);
        }
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

M752_SCRCOPY *fn_1_3A34(M752_SCRCOPY *copy, s16 del)
{
    if (copy) {
        copy->listener.vtbl = lbl_1_data_2A0;
        copy->hook.vtbl = lbl_1_data_2A0 + 4;
        GXSetNumIndStages(0);
        GXSetTevDirect(GX_TEVSTAGE0);
        GXSetTevDirect(GX_TEVSTAGE1);
        GXSetTevDirect(GX_TEVSTAGE2);
        GXSetTexCoordScaleManually(GX_TEXCOORD0, GX_FALSE, 0, 0);
        GXSetTexCoordScaleManually(GX_TEXCOORD1, GX_FALSE, 0, 0);
        GXSetTexCoordScaleManually(GX_TEXCOORD2, GX_FALSE, 0, 0);
        if (&copy->buf && &copy->buf && &copy->buf && copy->buf.data) {
            fn_1_186F0(copy->buf.data);
        }
        if (copy) {
            copy->listener.vtbl = lbl_1_data_2C4;
            copy->hook.vtbl = lbl_1_data_2C4 + 4;
            fn_1_23770(&copy->hook, 0);
            fn_1_21264(&copy->listener, 0);
        }
        if (del > 0) {
            fn_1_186F0(copy);
        }
    }
    return copy;
}

void fn_1_3B90(M752_SCRCOPY *copy) { }

static const float lbl_1_rodata_244[3] = { 1.0f, -1.0f, 0.0f };

/* Sets the projection that maps the screen onto the copy, then copies the frame. */
void fn_1_3B94(M752_SCRCOPY *copy, Mtx view)
{
    HU3D_CAMERA *cam;
    Mtx proj;
    Mtx texMtx;
    float unused[3];

    GXLoadPosMtxImm(view, GX_PNMTX0);
    cam = &Hu3DCamera[copy->cam];
    GXSetNumTexGens(1);
    C_MTXLightPerspective(proj, cam->fov, cam->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXConcat(proj, view, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX0, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    unused[0] = lbl_1_rodata_244[0];
    unused[1] = lbl_1_rodata_244[1];
    unused[2] = lbl_1_rodata_244[2];
    GXSetTexCopySrc(0, 0, 640, 480);
    GXSetTexCopyDst(320, 240, GX_TF_RGB565, GX_TRUE);
    GXCopyTex(copy->buf.data, GX_FALSE);
}

/* The water surface (0x2C; event id 3): drawn with the screen copy warped by two scrolling
 * wave maps. */

extern void *lbl_1_data_290[];
void fn_1_41FC(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *mat);

M752_WATER *fn_1_3CCC(M752_WATER *water, s32 cam)
{
    M752_SCRCOPY *copy;
    ANIMDATA *anim;

    fn_1_21188(&water->listener, 3);
    fn_1_25174(&water->model, 0x820002);
    water->listener.vtbl = lbl_1_data_290;
    copy = fn_1_185F0(sizeof(M752_SCRCOPY));
    if (copy) {
        M752_ScrCopyInit(copy, cam);
    }
    water->copy = copy;
    water->cam = cam;
    water->scroll = 0.0f;
    water->scroll2 = 0.0f;
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x82001C, 0x10000000, 2));
    water->wave = anim;
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x82001D, 0x10000000, 2));
    water->wave2 = anim;
    fn_1_259B4(&water->model, 4);
    fn_1_259EC(&water->model, 1);
    fn_1_25B60(&water->model, water);
    Hu3DModelMatHookSet((water ? &water->model : (M752_MODEL *)NULL)->id, fn_1_41FC);
    return water;
}

M752_MODEL *fn_1_3F64(M752_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            fn_1_255D8(model, -1);
        }
        if (del > 0) {
            fn_1_186F0(model);
        }
    }
    return model;
}

M752_WATER *fn_1_3FC4(M752_WATER *water, s16 del)
{
    if (water) {
        water->listener.vtbl = lbl_1_data_290;
        if (&water->model && &water->model) {
            fn_1_255D8(&water->model, -1);
        }
        fn_1_21264(&water->listener, 0);
        if (del > 0) {
            fn_1_186F0(water);
        }
    }
    return water;
}

/* Scales a model's material colours by r, g and b. */
void fn_1_404C(void *unused, s16 modelId, float r, float g, float b)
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

/* Scrolls the wave maps. */
void fn_1_4168(M752_WATER *water)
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

void fn_1_41FC(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *mat)
{
    fn_1_423C(drawObj->model->hookData, drawObj, mat);
}

static const GXColor lbl_1_rodata_264 = { 0x64, 0xC8, 0xA0, 0x50 };
static const float lbl_1_rodata_268[2][3] = { { 0.01f, 0.0f, 0.0f }, { 0.0f, 0.01f, 0.0f } };
static const float lbl_1_rodata_280[2][3] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.01f, 0.0f } };

/* The water's material: the screen copy through the two wave maps, tinted. */
void fn_1_423C(M752_WATER *water, HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *mat)
{
    M752_SCRCOPY *copy = water->copy;
    GXColor color;
    Mtx proj;
    Mtx texMtx;
    Mtx trans;
    HU3D_CAMERA *cam;

    GXLoadTexObj(&copy->tex, GX_TEXMAP0);
    HuSprTexLoad(water->wave, 0, 1, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    HuSprTexLoad(water->wave2, 0, 3, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    color = lbl_1_rodata_264;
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
    GXSetIndTexMtx(GX_ITM_1, (float(*)[3])lbl_1_rodata_268, 0);
    GXSetIndTexMtx(GX_ITM_2, (float(*)[3])lbl_1_rodata_280, 0);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_1);
    GXSetTevIndWarp(GX_TEVSTAGE1, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_2);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
}

M752_VECTOR *fn_1_4624(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M752_VecData(vec)) {
            M752_VecFree(vec);
        }
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

/* vector<u8>(num, value) */
void fn_1_46A8(M752_VECTOR *vec, u32 num, u8 *value)
{
    u8 *data;
    u8 *p;
    u32 n;

    if (num == 0) {
        return;
    }
    if (num > 0xFFFFFFFF) {
        fprintf(M752_STDERR, "vector length error\n");
        fn_800F6464();
    }
    data = fn_1_185F0(num);
    if (data == NULL) {
        fprintf(M752_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    vec->data = data;
    vec->size = num;
    vec->cap = num;
    for (n = num, p = vec->data; n != 0; n--) {
        *p++ = *value;
    }
}

void fn_1_47A0(void)
{
    lbl_1_bss_48 = 0.27240694f;
    lbl_1_bss_4C = 75.0f;
    lbl_1_data_1A8[0].x = -500.0f;
    lbl_1_data_1A8[0].z = -500.0f;
    lbl_1_data_1A8[1].x = 400.0f;
    lbl_1_data_1A8[1].z = 500.0f;
    lbl_1_data_1C0[0].x = -500.0f;
    lbl_1_data_1C0[0].z = -500.0f;
    lbl_1_data_1C0[1].x = -200.0f;
    lbl_1_data_1C0[1].z = -500.0f;
    lbl_1_data_1C0[2].x = 100.0f;
    lbl_1_data_1C0[2].z = -500.0f;
    lbl_1_data_1C0[3].x = 400.0f;
    lbl_1_data_1C0[3].z = -500.0f;
    lbl_1_data_1C0[4].x = 400.0f;
    lbl_1_data_1C0[4].z = 500.0f;
    lbl_1_data_1C0[5].x = 100.0f;
    lbl_1_data_1C0[5].z = 500.0f;
    lbl_1_data_1C0[6].x = -200.0f;
    lbl_1_data_1C0[6].z = 500.0f;
    lbl_1_data_1C0[7].x = -500.0f;
    lbl_1_data_1C0[7].z = 500.0f;
    lbl_1_bss_50 = -200.0f;
}

/* The listener and hook methods of the field, the screen copy and its base, called with the
 * receiver or the hook (0x10 into the object). */
#ifdef __MWERKS__
asm void fn_1_49CC(M752_EVRECV *recv, M752_EVMSG *msg)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_30B4
}

asm M752_FIELD *fn_1_49D4(M752_EVRECV *recv, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_26A8
}

asm void *fn_1_49DC(M752_HOOKOBJ *hook, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_4A50
}

asm void fn_1_49E4(M752_HOOKOBJ *hook, Mtx view)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_3B94
}

asm M752_SCRCOPY *fn_1_49EC(M752_HOOKOBJ *hook, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_3A34
}
#else
void fn_1_49CC(M752_EVRECV *recv, M752_EVMSG *msg)
{
    fn_1_30B4((M752_FIELD *)((u8 *)recv - 0x10), msg);
}

M752_FIELD *fn_1_49D4(M752_EVRECV *recv, s16 del)
{
    return fn_1_26A8((M752_FIELD *)((u8 *)recv - 0x10), del);
}

void *fn_1_49DC(M752_HOOKOBJ *hook, s16 del)
{
    return fn_1_4A50((u8 *)hook - 0x10, del);
}

void fn_1_49E4(M752_HOOKOBJ *hook, Mtx view)
{
    fn_1_3B94((M752_SCRCOPY *)((u8 *)hook - 0x10), view);
}

M752_SCRCOPY *fn_1_49EC(M752_HOOKOBJ *hook, s16 del)
{
    return fn_1_3A34((M752_SCRCOPY *)((u8 *)hook - 0x10), del);
}
#endif

/* Game data of file 4. */
M752_PTMF lbl_1_data_220 = { 0, -1, fn_1_2BF4 };
M752_PTMF lbl_1_data_22C = { 0, -1, fn_1_2BF4 };
M752_PTMF lbl_1_data_238 = { 0, -1, fn_1_2BF8 };
M752_PTMF lbl_1_data_244 = { 0, -1, fn_1_2C20 };
void *lbl_1_data_290[4] = { NULL, NULL, fn_1_3FC4, fn_1_4168 };
void *lbl_1_data_2A0[9] = { NULL, NULL, fn_1_3A34, fn_1_3B90, NULL, NULL, fn_1_49EC, fn_1_49E4, fn_1_3B94 };
void *lbl_1_data_2C4[8] = { NULL, NULL, fn_1_4A50, NULL, NULL, NULL, fn_1_49DC, NULL };
void *lbl_1_data_2E4[9] = { NULL, NULL, fn_1_26A8, fn_1_27A0, NULL, NULL, fn_1_49D4, fn_1_49CC, fn_1_30B4 };
/* ==== File 5 (0x49F4-0x5750): the host and the two fans by the pool ==== */

M752_TREE *fn_1_49F4(M752_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_54 = NULL;
        if (del > 0) {
            fn_1_186F0(tree);
        }
    }
    return tree;
}

/* The base of the hook objects (a listener with a hook). */
void *fn_1_4A50(M752_SCRCOPY *obj, s16 del)
{
    if (obj) {
        obj->listener.vtbl = lbl_1_data_2C4;
        obj->hook.vtbl = lbl_1_data_2C4 + 4;
        fn_1_23770(&obj->hook, 0);
        fn_1_21264(&obj->listener, 0);
        if (del > 0) {
            fn_1_186F0(obj);
        }
    }
    return obj;
}

/* A character beside the pool (0x24). */

/* The host and the two fans (0x90; event id 2). */


extern void *lbl_1_data_3F8[];
extern M752_PTMF lbl_1_data_3B0;
extern M752_PTMF lbl_1_data_3BC;
extern M752_PTMF lbl_1_data_3C8;
extern M752_PTMF lbl_1_data_3D4;
extern M752_PTMF lbl_1_data_3E0;
extern M752_PTMF lbl_1_data_3EC;

static const u32 lbl_1_rodata_2D8[3] = { 0x82000B, 0x82000C, 0x82000D };
static const u32 lbl_1_rodata_2E4[2] = { 0x82000F, 0x820010 };
static const M752_VEC2 lbl_1_rodata_2EC = { { { 1000.0f, 0.0f, -300.0f }, { 900.0f, 0.0f, 250.0f } } };

void fn_1_4EE4(M752_ACTOR *actor);

M752_HOST *fn_1_4AD0(M752_HOST *host)
{
    M752_ACTOR *fans[2];
    M752_ACTOR *actor;
    M752_VEC2 pos;
    M752_MOTMODEL *mm;
    s32 i;

    fn_1_21188(&host->listener, 2);
    fn_1_1C8CC(&host->recv);
    host->listener.vtbl = lbl_1_data_3F8;
    host->recv.vtbl = lbl_1_data_3F8 + 4;
    host->host.timer = 0;
    __construct_array(host->fans, fn_1_4EE4, NULL, sizeof(M752_ACTOR), 2);
    host->phase = 0;
    actor = &host->host;
    for (i = 0; i < 2; i++) {
        fans[i] = &host->fans[i];
    }
    mm = fn_1_185F0(sizeof(M752_MOTMODEL));
    if (mm) {
        mm = fn_1_26D14(mm, 0x820006);
    }
    actor->mm = mm;
    fn_1_259B4(&actor->mm->model, 3);
    actor->pos.x = 900.0f;
    actor->pos.y = 0.0f;
    actor->pos.z = 250.0f;
    actor->rot.x = 0.0f;
    actor->rot.y = -60.0f;
    actor->rot.z = 0.0f;
    fn_1_25740(&actor->mm->model, &actor->pos);
    fn_1_257D0(&actor->mm->model, &actor->rot);
    actor->motion = 0;
    fn_1_25620(&actor->mm->model, 1);
    fn_1_26FCC(actor->mm, (u32 *)lbl_1_rodata_2D8, 3);
    fn_1_27090(actor->mm, 0x82000B, 0x40000001);
    fn_1_26078(&actor->mm->model);
    pos = lbl_1_rodata_2EC;
    for (i = 0; i < 2; i++) {
        mm = fn_1_185F0(sizeof(M752_MOTMODEL));
        if (mm) {
            mm = fn_1_26D14(mm, 0x82000E);
        }
        fans[i]->mm = mm;
        fn_1_259B4(&fans[i]->mm->model, 3);
        fans[i]->pos.x = 900.0f;
        fans[i]->pos.y = 0.0f;
        fans[i]->pos.z = 300.0f;
        fans[i]->pos.x = pos.v[i].x;
        fans[i]->pos.y = pos.v[i].y;
        fans[i]->pos.z = pos.v[i].z;
        fans[i]->rot.x = 0.0f;
        fans[i]->rot.y = -90.0f;
        fans[i]->rot.z = 0.0f;
        fn_1_25740(&fans[i]->mm->model, &fans[i]->pos);
        fn_1_257D0(&fans[i]->mm->model, &fans[i]->rot);
        fans[i]->motion = 0;
        fn_1_26FCC(fans[i]->mm, (u32 *)lbl_1_rodata_2E4, 2);
        fn_1_27090(fans[i]->mm, 0x82000F, 0x40000001);
        fn_1_26078(&fans[i]->mm->model);
    }
    fn_1_1C9D4(&host->recv, 0);
    M752_SETSTATE(host, lbl_1_data_3B0);
    return host;
}

void fn_1_4EE4(M752_ACTOR *actor)
{
    actor->timer = 0;
}

M752_HOST *fn_1_4EF0(M752_HOST *host, s16 del)
{
    if (host) {
        host->listener.vtbl = lbl_1_data_3F8;
        host->recv.vtbl = lbl_1_data_3F8 + 4;
        fn_1_1C8E8(&host->recv, 0);
        fn_1_21264(&host->listener, 0);
        if (del > 0) {
            fn_1_186F0(host);
        }
    }
    return host;
}

void fn_1_4F70(M752_HOST *host)
{
    if (fn_1_184A8(&host->state)) {
        M752_CALLPTMF1(host->state, host);
    }
}

/* The fans cheer now and then while the round runs. */
void fn_1_4FB8(M752_HOST *host)
{
    s32 i;
    M752_ACTOR *fan;
    u8 done;

    for (i = 0; i < 2; i++) {
        fan = &host->fans[i];
        done = FALSE;
        if (fan->timer > 0 && --fan->timer == 0) {
            done = TRUE;
        }
        if (done) {
            fn_1_27184(fan->mm, 0x820010, 8.0f, 8.0f, 0);
            fan->timer = fn_1_760(fn_1_28E24(1.0f, 3.0f));
        }
    }
}

static const M752_VEC2 lbl_1_rodata_328 = { { { 950.0f, 0.0f, -400.0f }, { 900.0f, 0.0f, -200.0f } } };
static const M752_VEC2 lbl_1_rodata_340 = { { { 0.0f, -40.0f, 0.0f }, { 0.0f, -40.0f, 0.0f } } };

/* At the end the host steps away and the fans move to watch the result. */
void fn_1_50AC(M752_HOST *host)
{
    M752_VEC2 pos;
    M752_VEC2 rot;
    M752_ACTOR *host_ = &host->host;
    M752_ACTOR *fans[2];
    s32 i;

    pos = lbl_1_rodata_328;
    rot = lbl_1_rodata_340;
    fn_1_25658(&host_->mm->model, 1);
    for (i = 0; i < 2; i++) {
        fans[i] = &host->fans[i];
        fn_1_25740(&fans[i]->mm->model, &pos.v[i]);
        fn_1_257D0(&fans[i]->mm->model, &rot.v[i]);
        fans[i] = &host->fans[i];
        fn_1_27090(fans[i]->mm, 0x82000F, 0x40000001);
    }
    M752_SETSTATE(host, lbl_1_data_3BC);
}

/* The result: the host cheers (and the fans with it) when a side has won, else is
 * disappointed, then goes back to standing. */
void fn_1_5244(M752_HOST *host)
{
    M752_JUDGE *judge = lbl_1_bss_14;
    M752_ACTOR *actor = &host->host;
    M752_ACTOR *fans[2];
    s32 i;

    switch (host->phase) {
        case 0:
            if (judge->wins == 1) {
                fn_1_27090(actor->mm, 0x82000C, 0x40000001);
                for (i = 0; i < 2; i++) {
                    fans[i] = &host->fans[i];
                    fn_1_27090(fans[i]->mm, 0x820010, 0x40000001);
                }
            }
            else {
                fn_1_27090(actor->mm, 0x82000D, 0);
            }
            host->phase = 1;
            break;
        case 1:
            if (fn_1_26924(&actor->mm->model)) {
                fn_1_27090(actor->mm, 0x82000B, 0x40000001);
                host->phase = 2;
                M752_SETSTATE(host, lbl_1_data_3C8);
            }
            break;
    }
}

/* The host's event handler: start the cheering, the end and the result. */
void fn_1_53AC(M752_HOST *host, M752_EVMSG *msg)
{
    switch (msg->p1) {
        case 3:
            host->fans[0].timer = fn_1_760(fn_1_28E24(1.0f, 3.0f));
            host->fans[1].timer = fn_1_760(fn_1_28E24(1.0f, 3.0f));
            M752_SETSTATE(host, lbl_1_data_3D4);
            break;
        case 8:
            M752_SETSTATE(host, lbl_1_data_3E0);
            break;
        case 9:
            M752_SETSTATE(host, lbl_1_data_3EC);
            break;
    }
}

void fn_1_5528(M752_HOST *host) { }

float lbl_1_bss_58;
float lbl_1_bss_5C;
HuVecF lbl_1_data_338[2] = { { -500.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, 500.0f } };
HuVecF lbl_1_data_350[8] = { { -500.0f, 0.0f, -500.0f }, { -200.0f, 0.0f, -500.0f }, { 100.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, 500.0f }, { 100.0f, 0.0f, 500.0f }, { -200.0f, 0.0f, 500.0f }, { -500.0f, 0.0f, 500.0f } };

void fn_1_552C(void)
{
    lbl_1_bss_58 = 0.27240694f;
    lbl_1_bss_5C = 75.0f;
    lbl_1_data_338[0].x = -500.0f;
    lbl_1_data_338[0].z = -500.0f;
    lbl_1_data_338[1].x = 400.0f;
    lbl_1_data_338[1].z = 500.0f;
    lbl_1_data_350[0].x = -500.0f;
    lbl_1_data_350[0].z = -500.0f;
    lbl_1_data_350[1].x = -200.0f;
    lbl_1_data_350[1].z = -500.0f;
    lbl_1_data_350[2].x = 100.0f;
    lbl_1_data_350[2].z = -500.0f;
    lbl_1_data_350[3].x = 400.0f;
    lbl_1_data_350[3].z = -500.0f;
    lbl_1_data_350[4].x = 400.0f;
    lbl_1_data_350[4].z = 500.0f;
    lbl_1_data_350[5].x = 100.0f;
    lbl_1_data_350[5].z = 500.0f;
    lbl_1_data_350[6].x = -200.0f;
    lbl_1_data_350[6].z = 500.0f;
    lbl_1_data_350[7].x = -500.0f;
    lbl_1_data_350[7].z = 500.0f;
}


#ifdef __MWERKS__
asm void fn_1_5740(M752_EVRECV *recv, M752_EVMSG *msg)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_53AC
}

asm M752_HOST *fn_1_5748(M752_EVRECV *recv, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_4EF0
}
#else
void fn_1_5740(M752_EVRECV *recv, M752_EVMSG *msg)
{
    fn_1_53AC((M752_HOST *)((u8 *)recv - 0x10), msg);
}

M752_HOST *fn_1_5748(M752_EVRECV *recv, s16 del)
{
    return fn_1_4EF0((M752_HOST *)((u8 *)recv - 0x10), del);
}
#endif

M752_PTMF lbl_1_data_3B0 = { 0, -1, fn_1_5528 };
M752_PTMF lbl_1_data_3BC = { 0, -1, fn_1_5528 };
M752_PTMF lbl_1_data_3C8 = { 0, -1, fn_1_5528 };
M752_PTMF lbl_1_data_3D4 = { 0, -1, fn_1_4FB8 };
M752_PTMF lbl_1_data_3E0 = { 0, -1, fn_1_50AC };
M752_PTMF lbl_1_data_3EC = { 0, -1, fn_1_5244 };
void *lbl_1_data_3F8[10] = { NULL, NULL, fn_1_4EF0, fn_1_4F70, NULL, NULL, fn_1_5748, fn_1_5740, fn_1_53AC, NULL };

/* ==== File 6 (0x5750-0x5D54): the camera ==== */

ANIMDATA *fn_1_5750(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(anim);
    return anim;
}

/* The camera (0x78; event id 5). */


extern void *lbl_1_data_4B0[];
extern M752_PTMF lbl_1_data_498;
extern M752_PTMF lbl_1_data_4A4;

static const M752_CAMQUAT2 lbl_1_rodata_398 = { {
    { { 1030.7788f, 708.6407f, 1001.5154f }, { -0.19246276f, 0.37784466f, 0.08061761f, 0.902049f } },
    { { -833.52814f, 1430.2928f, 1654.5376f }, { -0.28178126f, -0.3072674f, -0.09578878f, 0.90388644f } },
} };

M752_VIEW *fn_1_579C(M752_VIEW *view)
{
    fn_1_21188(&view->listener, 5);
    fn_1_1C8CC(&view->recv);
    view->listener.vtbl = lbl_1_data_4B0;
    view->recv.vtbl = lbl_1_data_4B0 + 4;
    fn_1_1BA4C(&view->dbg);
    view->unk60 = 0;
    view->modelId = -1;
    M752_SETSTATE(view, lbl_1_data_498);
    fn_1_1C9D4(&view->recv, 0);
    Hu3DCameraCreate(1);
    Hu3DBGColorSet(0, 0, 0);
    fn_1_1B2E8(&view->dbg.cam, (M752_CAMQUAT *)&lbl_1_rodata_398);
    return view;
}

M752_VIEW *fn_1_587C(M752_VIEW *view, s16 del)
{
    if (view) {
        view->listener.vtbl = lbl_1_data_4B0;
        view->recv.vtbl = lbl_1_data_4B0 + 4;
        fn_1_1C8E8(&view->recv, 0);
        fn_1_21264(&view->listener, 0);
        if (del > 0) {
            fn_1_186F0(view);
        }
    }
    return view;
}

void fn_1_58FC(M752_VIEW *view)
{
    if (fn_1_184A8(&view->state)) {
        M752_CALLPTMF1(view->state, view);
    }
    fn_1_19D4C(&view->dbg.cam, 0);
}

void fn_1_5950(M752_VIEW *view) { }

/* Removes the camera's model and waits. */
void fn_1_5954(M752_VIEW *view)
{
    Hu3DModelKill(view->modelId);
    M752_SETSTATE(view, lbl_1_data_4A4);
}

void fn_1_59C0(M752_VIEW *view) { }

void fn_1_59C4(M752_VIEW *view) { }

void fn_1_59C8(M752_VIEW *view) { }

static const HuVecF lbl_1_rodata_3D0 = { 0.0f, 0.0f, 0.0f };
static const HuVecF lbl_1_rodata_3DC = { 0.0f, 1.0f, 0.0f };
static const HuVecF lbl_1_rodata_3E8 = { 0.0f, 0.0f, 0.0f };

/* At the end the camera is made again and looks at the result. */
void fn_1_59CC(M752_VIEW *view, M752_EVMSG *msg)
{
    HuVecF pos;
    HuVecF up;
    HuVecF target;

    switch (msg->p1) {
        case 8:
            pos = lbl_1_rodata_3D0;
            pos.x = 0.0f;
            pos.y = 900.0f;
            pos.z = 800.0f;
            up = lbl_1_rodata_3DC;
            target = lbl_1_rodata_3E8;
            target.x = 500.0f;
            target.y = 0.0f;
            target.z = -100.0f;
            Hu3DCameraKill(1);
            Hu3DCameraCreate(1);
            fn_1_19B54(&view->cam);
            Hu3DBGColorSet(0, 0, 0);
            Hu3DCameraPerspectiveSet(1, 45.0f, 1.0f, 8000.0f, 1.2f);
            Hu3DCameraPosSetV(1, &pos, &up, &target);
            break;
    }
}

float lbl_1_bss_60;
float lbl_1_bss_64;
HuVecF lbl_1_data_420[2] = { { -500.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, 500.0f } };
HuVecF lbl_1_data_438[8] = { { -500.0f, 0.0f, -500.0f }, { -200.0f, 0.0f, -500.0f }, { 100.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, 500.0f }, { 100.0f, 0.0f, 500.0f }, { -200.0f, 0.0f, 500.0f }, { -500.0f, 0.0f, 500.0f } };

void fn_1_5B40(void)
{
    lbl_1_bss_60 = 0.27240694f;
    lbl_1_bss_64 = 75.0f;
    lbl_1_data_420[0].x = -500.0f;
    lbl_1_data_420[0].z = -500.0f;
    lbl_1_data_420[1].x = 400.0f;
    lbl_1_data_420[1].z = 500.0f;
    lbl_1_data_438[0].x = -500.0f;
    lbl_1_data_438[0].z = -500.0f;
    lbl_1_data_438[1].x = -200.0f;
    lbl_1_data_438[1].z = -500.0f;
    lbl_1_data_438[2].x = 100.0f;
    lbl_1_data_438[2].z = -500.0f;
    lbl_1_data_438[3].x = 400.0f;
    lbl_1_data_438[3].z = -500.0f;
    lbl_1_data_438[4].x = 400.0f;
    lbl_1_data_438[4].z = 500.0f;
    lbl_1_data_438[5].x = 100.0f;
    lbl_1_data_438[5].z = 500.0f;
    lbl_1_data_438[6].x = -200.0f;
    lbl_1_data_438[6].z = 500.0f;
    lbl_1_data_438[7].x = -500.0f;
    lbl_1_data_438[7].z = 500.0f;
}


#ifdef __MWERKS__
asm void fn_1_5D54(M752_EVRECV *recv, M752_EVMSG *msg)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_59CC
}

asm M752_VIEW *fn_1_5D5C(M752_EVRECV *recv, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_587C
}
#else
void fn_1_5D54(M752_EVRECV *recv, M752_EVMSG *msg)
{
    fn_1_59CC((M752_VIEW *)((u8 *)recv - 0x10), msg);
}

M752_VIEW *fn_1_5D5C(M752_EVRECV *recv, s16 del)
{
    return fn_1_587C((M752_VIEW *)((u8 *)recv - 0x10), del);
}
#endif

M752_PTMF lbl_1_data_498 = { 0, -1, fn_1_5950 };
M752_PTMF lbl_1_data_4A4 = { 0, -1, fn_1_5950 };
void *lbl_1_data_4B0[10] = { NULL, NULL, fn_1_587C, fn_1_58FC, NULL, NULL, fn_1_5D5C, fn_1_5D54, fn_1_59CC, NULL };
/* ==== File 7 (0x5D64-0x7230): the controllers ==== */


/* A controller: fills in its reading each frame (vtbl[3]). */

/* The pad controller (0x4C). */

/* The computer controller (0x9C): picks a corner of its side that the lanes leave free and
 * runs to it, jumping across the gaps. */


extern void *lbl_1_data_5CC[];
extern void *lbl_1_data_5F4[];
extern void *lbl_1_data_608[];
extern M752_PTMF lbl_1_data_550;
extern M752_PTMF lbl_1_data_55C;
extern M752_PTMF lbl_1_data_568;
extern M752_PTMF lbl_1_data_574;
extern M752_PTMF lbl_1_data_580;
extern M752_PTMF lbl_1_data_58C;
float lbl_1_bss_68;
float lbl_1_bss_6C;
float lbl_1_bss_70;
HuVecF lbl_1_data_4D8[2] = { { -500.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, 500.0f } };
HuVecF lbl_1_data_4F0[8] = { { -500.0f, 0.0f, -500.0f }, { -200.0f, 0.0f, -500.0f }, { 100.0f, 0.0f, -500.0f },
    { 400.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, 500.0f }, { 100.0f, 0.0f, 500.0f }, { -200.0f, 0.0f, 500.0f },
    { -500.0f, 0.0f, 500.0f } };

static inline void M752_CtrlInit(M752_CTRL *ctrl, struct M752_GPLAYER_s *player)
{
    ctrl->vtbl = lbl_1_data_608;
    ctrl->player = player;
    fn_1_18AFC(&ctrl->pad, 1, 0.0f);
}

/* Clears the reading and has the controller fill it in. */
void fn_1_5D64(M752_CTRL *ctrl)
{
    ctrl->in.x = 0.0f;
    ctrl->in.y = 0.0f;
    ctrl->in.mag = 0.0f;
    ((void (*)(M752_CTRL *, M752_PADIN *))ctrl->vtbl[3])(ctrl, &ctrl->in);
}

M752_PADCTRL *fn_1_5DD4(M752_PADCTRL *ctrl, struct M752_GPLAYER_s *player)
{
    M752_CtrlInit(&ctrl->base, player);
    ctrl->base.vtbl = lbl_1_data_5F4;
    ctrl->padNo = GwPlayerConf[player->playerNo].padNo;
    return ctrl;
}

void fn_1_5E70(M752_PADCTRL *ctrl, M752_PADIN *input)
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

M752_COMCTRL *fn_1_60D4(M752_COMCTRL *com, struct M752_GPLAYER_s *player, s32 side, s32 unk78, s32 level)
{
    M752_CtrlInit(&com->base, player);
    fn_1_1C8CC(&com->recv);
    com->base.vtbl = lbl_1_data_5CC;
    com->recv.vtbl = lbl_1_data_5CC + 5;
    com->side = side;
    com->spot = -1;
    com->hasGoal = 0;
    com->level = level;
    com->unk78 = unk78;
    fn_1_1C9D4(&com->recv, 0);
    com->padNo = GwPlayerConf[player->playerNo].padNo;
    com->base.mgPlayer = player->mgPlayer;
    com->stick.x = 0.0f;
    com->stick.y = 0.0f;
    com->stick.z = 0.0f;
    fn_1_6268(com);
    M752_SETSTATE(com, lbl_1_data_550);
    return com;
}

void fn_1_6240(M752_COMCTRL *com, M752_PADIN *input)
{
    fn_1_6294(com);
}

void fn_1_6268(M752_COMCTRL *com)
{
    com->unk7C[0] = 0;
    com->unk7C[1] = 0;
    com->unk7C[2] = 0;
    com->unk7C[3] = 0;
    com->unk7C[4] = 0;
}

/* Runs the state and steers the player with the computer pad. */
void fn_1_6294(M752_COMCTRL *com)
{
    com->unk7C[0] = 0;
    com->unk7C[1] = 0;
    com->unk7C[2] = 0;
    com->unk7C[3] = 0;
    com->unk7C[4] = 0;
    fn_1_18EC4(&com->base.pad, com->base.mgPlayer);
    fn_1_18C94(&com->base.pad, &com->stick, 0.1f);
    if (fn_1_184A8(&com->state)) {
        M752_CALLPTMF1(com->state, com);
    }
}

/* The computer controller's states. */
void fn_1_6328(M752_COMCTRL *com) { }

static const s32 lbl_1_rodata_474[2] = { -1, 1 };

/* Picks where to run to: a free corner of its side, a little to one side. */
void fn_1_632C(M752_COMCTRL *com)
{
    M752_JUDGE *judge = lbl_1_bss_14;
    M752_SIDE *side = &judge->sides[com->side];
    HuVecF pos;
    s32 dirs[2];
    s32 spot;
    float z;
    float x;

    pos = side->pos;
    dirs[0] = lbl_1_rodata_474[0];
    dirs[1] = lbl_1_rodata_474[1];
    fn_1_6AA8(com);
    if (!com->hasGoal) {
        spot = com->spot + (com->side << 2);
        z = lbl_1_data_4F0[spot].z + fn_1_28E24(-30.000002f, 30.000002f);
        x = lbl_1_data_4F0[spot].x;
        pos.x = x;
        pos.y = 0.0f;
        pos.z = z;
        com->goal = pos;
        com->hasGoal = 1;
    }
    M752_SETSTATE(com, lbl_1_data_55C);
}

static const HuVecF lbl_1_rodata_484 = { 0.0f, 0.0f, 0.0f };
static const HuVecF lbl_1_rodata_490 = { 0.0f, 0.0f, 0.0f };

/* Runs to the goal, jumping when the ground ahead slopes away or a gap is near, and stops
 * there. */
void fn_1_64B4(M752_COMCTRL *com)
{
    M752_JUDGE *judge = lbl_1_bss_14;
    M752_SIDE *side = &judge->sides[com->side];
    float dist = 0.0f;
    HuVecF goal;
    HuVecF pos;
    HuVecF dir;
    HuVecF normal;
    float z;
    float x;

    goal = com->goal;
    pos = side->pos;
    dir = lbl_1_rodata_484;
    normal = lbl_1_rodata_490;
    z = goal.z;
    x = goal.x;
    goal.x = x;
    goal.y = 0.0f;
    goal.z = z;
    z = pos.z;
    x = pos.x;
    pos.x = x;
    pos.y = 0.0f;
    pos.z = z;
    MgActorColNormalSet(com->base.mgPlayer->actor, &normal);
    dist = sqrtf(PSVECSquareDistance(&goal, &pos));
    PSVECSubtract(&goal, &pos, &dir);
    PSVECNormalize(&dir, &dir);
    PSVECScale(&dir, &com->stick, 9.333333f);
    if (com->level >= 1 && judge->unk6C >= fn_1_760(15.0f)) {
        if (normal.y < cos(0.7853981633974483) || (dist <= 300.0f && dist >= 100.0f)) {
            fn_1_18C74(&com->base.pad);
        }
    }
    if (dist < lbl_1_bss_70) {
        com->stick.x = 0.0f;
        com->stick.y = 0.0f;
        com->stick.z = 0.0f;
        M752_SETSTATE(com, lbl_1_data_568);
        com->hasGoal = 0;
    }
}

void fn_1_68F8(M752_COMCTRL *com) { }

void fn_1_68FC(M752_COMCTRL *com) { }

/* The computer controller's event handler. */
void fn_1_6900(M752_COMCTRL *com, M752_EVMSG *msg)
{
    M752_JUDGE *judge = lbl_1_bss_14;
    HuVecF *pos;

    switch (msg->p1) {
        case 0:
            pos = &judge->sides[com->side].pos;
            com->goal.x = pos->x;
            com->goal.y = pos->y;
            com->goal.z = pos->z;
            break;
        case 3:
            M752_SETSTATE(com, lbl_1_data_574);
            break;
        case 5:
            com->stick.x = 0.0f;
            com->stick.y = 0.0f;
            com->stick.z = 0.0f;
            com->hasGoal = 0;
            M752_SETSTATE(com, lbl_1_data_580);
            break;
        case 7:
            com->stick.x = 0.0f;
            com->stick.y = 0.0f;
            com->stick.z = 0.0f;
            M752_SETSTATE(com, lbl_1_data_58C);
            break;
    }
}

static const s32 lbl_1_rodata_430[4] = { 60, 70, 80, 90 };
static const s32 lbl_1_rodata_440[4] = { 1, 3, 6, 9 };
static const M752_U8X4 lbl_1_rodata_4C0 = { { 0, 0, 0, 0 } };

/* Picks a corner: one the lanes leave free, or (later in the round and by chance, more often
 * for a stronger computer) one they do not. */
void fn_1_6AA8(M752_COMCTRL *com)
{
    M752_JUDGE *judge = lbl_1_bss_14;
    M752_VECTOR list;
    M752_U8X4 free;
    s32 num = 0;
    s32 spot;
    s32 risk = 0;
    s32 mask;
    s32 i;
    s32 k;
    s32 pick;

    M752_VecInit(&list);
    free = lbl_1_rodata_4C0;
    spot = fn_1_28D40() % 4;
    mask = judge->unk90;
    mask = ~judge->unk90;
    if (judge->unk70 > lbl_1_rodata_440[com->level] && lbl_1_rodata_430[com->level] <= fn_1_28D40() % 100) {
        risk = 1;
    }
    switch (risk) {
        case 0:
            for (i = 0; i < 4; i++) {
                if (mask & (1 << i)) {
                    free.v[i] = 1;
                    fn_1_12CC(&list, (u32 *)list.data + list.size, 1, (u32 *)&i);
                    num++;
                }
                else {
                    free.v[i] = 0;
                }
            }
            break;
        case 1:
            for (k = 0; k < 4; k++) {
                if (mask & (1 << k)) {
                    free.v[k] = 0;
                }
                else {
                    free.v[k] = 1;
                    fn_1_12CC(&list, (u32 *)list.data + list.size, 1, (u32 *)&k);
                    num++;
                }
            }
            break;
    }
    if (num != 0) {
        pick = fn_1_28D40() % num;
        spot = ((s32 *)list.data)[pick];
        printf("\x93\xA6\x82\xB0\x90\xE6\x82\xCD %2d\x82\xC5\x82\xB7\n", spot);
    }
    com->spot = spot;
    if (list.data) {
        fn_1_186F0(list.data);
    }
}

M752_VECTOR *fn_1_6D60(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_186F0(vec->data);
        }
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

M752_VECTOR *fn_1_6DF4(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_186F0(vec->data);
        }
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

M752_COMCTRL *fn_1_6E80(M752_COMCTRL *com, s16 del)
{
    if (com) {
        com->base.vtbl = lbl_1_data_5CC;
        com->recv.vtbl = lbl_1_data_5CC + 5;
        fn_1_1C8E8(&com->recv, 0);
        if (com) {
            com->base.vtbl = lbl_1_data_608;
            fn_1_18B90(&com->base.pad, -1);
        }
        if (del > 0) {
            fn_1_186F0(com);
        }
    }
    return com;
}

M752_CTRL *fn_1_6F14(M752_CTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->vtbl = lbl_1_data_608;
        fn_1_18B90(&ctrl->pad, -1);
        if (del > 0) {
            fn_1_186F0(ctrl);
        }
    }
    return ctrl;
}

void fn_1_6F78(M752_CTRL *ctrl) { }

M752_PADCTRL *fn_1_6F7C(M752_PADCTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.vtbl = lbl_1_data_5F4;
        if (ctrl) {
            ctrl->base.vtbl = lbl_1_data_608;
            fn_1_18B90(&ctrl->base.pad, -1);
        }
        if (del > 0) {
            fn_1_186F0(ctrl);
        }
    }
    return ctrl;
}

void fn_1_6FF4(void)
{
    lbl_1_bss_68 = 0.27240694f;
    lbl_1_bss_6C = 75.0f;
    lbl_1_data_4D8[0].x = -500.0f;
    lbl_1_data_4D8[0].z = -500.0f;
    lbl_1_data_4D8[1].x = 400.0f;
    lbl_1_data_4D8[1].z = 500.0f;
    lbl_1_data_4F0[0].x = -500.0f;
    lbl_1_data_4F0[0].z = -500.0f;
    lbl_1_data_4F0[1].x = -200.0f;
    lbl_1_data_4F0[1].z = -500.0f;
    lbl_1_data_4F0[2].x = 100.0f;
    lbl_1_data_4F0[2].z = -500.0f;
    lbl_1_data_4F0[3].x = 400.0f;
    lbl_1_data_4F0[3].z = -500.0f;
    lbl_1_data_4F0[4].x = 400.0f;
    lbl_1_data_4F0[4].z = 500.0f;
    lbl_1_data_4F0[5].x = 100.0f;
    lbl_1_data_4F0[5].z = 500.0f;
    lbl_1_data_4F0[6].x = -200.0f;
    lbl_1_data_4F0[6].z = 500.0f;
    lbl_1_data_4F0[7].x = -500.0f;
    lbl_1_data_4F0[7].z = 500.0f;
    lbl_1_bss_70 = 100.0f;
}

#ifdef __MWERKS__
asm void fn_1_7220(M752_EVRECV *recv, M752_EVMSG *msg)
{
    nofralloc
    subi r3, r3, 0x48
    b fn_1_6900
}

asm M752_COMCTRL *fn_1_7228(M752_EVRECV *recv, s16 del)
{
    nofralloc
    subi r3, r3, 0x48
    b fn_1_6E80
}
#else
void fn_1_7220(M752_EVRECV *recv, M752_EVMSG *msg)
{
    fn_1_6900((M752_COMCTRL *)((u8 *)recv - 0x48), msg);
}

M752_COMCTRL *fn_1_7228(M752_EVRECV *recv, s16 del)
{
    return fn_1_6E80((M752_COMCTRL *)((u8 *)recv - 0x48), del);
}
#endif

M752_PTMF lbl_1_data_550 = { 0, -1, fn_1_6328 };
M752_PTMF lbl_1_data_55C = { 0, -1, fn_1_64B4 };
M752_PTMF lbl_1_data_568 = { 0, -1, fn_1_6328 };
M752_PTMF lbl_1_data_574 = { 0, -1, fn_1_632C };
M752_PTMF lbl_1_data_580 = { 0, -1, fn_1_632C };
M752_PTMF lbl_1_data_58C = { 0, -1, fn_1_6328 };
void *lbl_1_data_5CC[10] = { NULL, NULL, fn_1_6E80, fn_1_6240, fn_1_6F78, NULL, NULL, fn_1_7228, fn_1_7220, fn_1_6900 };
void *lbl_1_data_5F4[5] = { NULL, NULL, fn_1_6F7C, fn_1_5E70, fn_1_6F78 };
void *lbl_1_data_608[5] = { NULL, NULL, fn_1_6F14, NULL, fn_1_6F78 };
/* ==== File 8 (0x7230-0x87BC): the factory ==== */

ANIMDATA *fn_1_7230(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    return anim;
}

static inline void M752_FactoryAnimAdd(M752_FACTORY *factory, u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    fn_1_12CC(&factory->anims, (u32 *)factory->anims.data + factory->anims.size, 1, (u32 *)&anim);
}

M752_FACTORY *fn_1_7274(M752_FACTORY *factory)
{
    lbl_1_bss_20 = factory;
    M752_VecInit(&factory->anims);
    M752_VecInit(&factory->spots);
    M752_VecInit(&factory->sizes);
    M752_FactoryAnimAdd(factory, 0x82001E);
    M752_FactoryAnimAdd(factory, 0x82001F);
    M752_FactoryAnimAdd(factory, 0x820020);
    M752_FactoryAnimAdd(factory, 0x820021);
    return factory;
}

M752_VECTOR *fn_1_7484(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_186F0(vec->data);
        }
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

M752_VECTOR *fn_1_7518(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_186F0(vec->data);
        }
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

M752_VECTOR *fn_1_75A4(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_84C0(vec, 0);
        }
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

M752_VECTOR *fn_1_7604(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_84C0(vec, 0);
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

M752_VECTOR *fn_1_765C(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_186F0(vec->data);
        }
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

M752_VECTOR *fn_1_76F0(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_186F0(vec->data);
        }
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

M752_FACTORY *fn_1_777C(M752_FACTORY *factory, s16 del)
{
    if (factory) {
        if (&factory->sizes && &factory->sizes && &factory->sizes && factory->sizes.data) {
            fn_1_186F0(factory->sizes.data);
        }
        if (&factory->spots && &factory->spots) {
            fn_1_84C0(&factory->spots, 0);
        }
        if (factory && factory && factory && factory->anims.data) {
            fn_1_186F0(factory->anims.data);
        }
        if (factory) {
            lbl_1_bss_20 = NULL;
        }
        if (del > 0) {
            fn_1_186F0(factory);
        }
    }
    return factory;
}

/* The factory's makers, called once each by the game's setup. */
void fn_1_7888(M752_FACTORY *factory)
{
    M752_VIEW *view = fn_1_185F0(sizeof(M752_VIEW));
    if (view) {
        view = fn_1_579C(view);
    }
}

void fn_1_78CC(M752_FACTORY *factory)
{
    M752_FIELD *field;
    M752_WATER *water;

    field = fn_1_185F0(sizeof(M752_FIELD));
    if (field) {
        field = fn_1_1A10(field);
    }
    water = fn_1_185F0(sizeof(M752_WATER));
    if (water) {
        water = fn_1_3CCC(water, 0);
    }
}

void fn_1_793C(M752_FACTORY *factory)
{
    s32 order[2];
    M752_GPLAYER *player;
    s32 i;

    fn_1_132F4(order);
    for (i = 0; i < 2; i++) {
        player = fn_1_185F0(sizeof(M752_GPLAYER));
        if (player) {
            player = fn_1_8818(player, i, order[i]);
        }
    }
}

static const HuVecF lbl_1_rodata_500 = { 0.0f, 0.0f, 0.0f };

void fn_1_79B4(M752_FACTORY *factory)
{
    HuVecF pos;
    HuVecF arg;
    void *obj;

    pos = lbl_1_rodata_500;
    pos.x = 100.0f;
    pos.y = 60.000004f;
    pos.z = 0.0f;
    obj = fn_1_185F0(0x70);
    if (obj) {
        arg = pos;
        obj = fn_1_BED0(obj, &arg);
    }
}

void fn_1_7A70(M752_FACTORY *factory)
{
    void *obj = fn_1_185F0(0x1C);
    if (obj) {
        obj = fn_1_B7E0(obj);
    }
}

/* Reads the places in the stage layout model: each one off the centre gets two objects, and
 * its place and size are kept. */
void fn_1_7AB4(M752_FACTORY *factory)
{
    M752_MODEL *layout;
    HU3D_MODEL *model;
    HSF_DATA *hsf;
    HSF_OBJECT *obj;
    s32 i;
    HuVecF pos;
    HuVecF scale;
    HuVecF rot;
    float size;
    void *a;
    void *b;

    layout = fn_1_185F0(sizeof(M752_MODEL));
    if (layout) {
        layout = fn_1_25174(layout, 0x820005);
    }
    model = &Hu3DData[layout->id];
    hsf = model->hsf;
    obj = hsf->object;
    for (i = 0; i < hsf->objectNum; i++, obj++) {
        if (0.0f != obj->mesh.base.pos.x || 0.0f != obj->mesh.base.pos.z) {
            pos = obj->mesh.base.pos;
            scale = obj->mesh.base.scale;
            rot = obj->mesh.base.rot;
            fn_1_7F10(&factory->spots, (HuVecF *)factory->spots.data + factory->spots.size, 1, &pos);
            size = 100.0f * scale.z;
            fn_1_12CC(&factory->sizes, (u32 *)factory->sizes.data + factory->sizes.size, 1, (u32 *)&size);
            a = fn_1_185F0(0x48);
            if (a) {
                a = fn_1_FD8C(a, 0, &pos, &scale, &rot);
            }
            b = fn_1_185F0(0x4C);
            if (b) {
                b = fn_1_11C70(b, 0, &pos, &rot, &scale);
            }
        }
    }
    if (layout) {
        if (layout) {
            fn_1_255D8(layout, -1);
        }
        fn_1_186F0(layout);
    }
}

void fn_1_7D6C(M752_FACTORY *factory)
{
    M752_HOST *host = fn_1_185F0(sizeof(M752_HOST));
    if (host) {
        host = fn_1_4AD0(host);
    }
}


static const M752_VEC3 lbl_1_rodata_518 = { { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } } };
static const HuVecF lbl_1_rodata_53C = { 0.0f, 0.0f, 0.0f };

/* Three objects around the pool. */
void fn_1_7DB0(M752_FACTORY *factory)
{
    M752_VEC3 pos;
    HuVecF rot;
    void *obj;
    s32 i;

    pos = lbl_1_rodata_518;
    pos.v[0].x = 0.0f;
    pos.v[0].y = -50.0f;
    pos.v[0].z = 1000.0f;
    pos.v[1].x = -300.0f;
    pos.v[1].y = -50.0f;
    pos.v[2].x = 200.0f;
    pos.v[2].y = -50.0f;
    pos.v[2].z = -1000.0f;
    rot = lbl_1_rodata_53C;
    for (i = 0; i < 3; i++) {
        obj = fn_1_185F0(0xC0);
        if (obj) {
            obj = fn_1_D66C(obj, &pos.v[i], &rot);
        }
    }
}

void fn_1_7F10(M752_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    M752_VectorInsert(vec, pos, num, value, sizeof(HuVecF), 0x15555555);
}

void *fn_1_84C0(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_854C(vec);
        if (vec->data) {
            fn_1_186F0(vec->data);
        }
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

/* vector<HuVecF>::clear */
void fn_1_854C(M752_VECTOR *vec)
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

float lbl_1_bss_78;
float lbl_1_bss_7C;
HuVecF lbl_1_data_658[2] = { { -500.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, 500.0f } };
HuVecF lbl_1_data_670[8] = { { -500.0f, 0.0f, -500.0f }, { -200.0f, 0.0f, -500.0f }, { 100.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, 500.0f }, { 100.0f, 0.0f, 500.0f }, { -200.0f, 0.0f, 500.0f }, { -500.0f, 0.0f, 500.0f } };

void fn_1_85A8(void)
{
    lbl_1_bss_78 = 0.27240694f;
    lbl_1_bss_7C = 75.0f;
    lbl_1_data_658[0].x = -500.0f;
    lbl_1_data_658[0].z = -500.0f;
    lbl_1_data_658[1].x = 400.0f;
    lbl_1_data_658[1].z = 500.0f;
    lbl_1_data_670[0].x = -500.0f;
    lbl_1_data_670[0].z = -500.0f;
    lbl_1_data_670[1].x = -200.0f;
    lbl_1_data_670[1].z = -500.0f;
    lbl_1_data_670[2].x = 100.0f;
    lbl_1_data_670[2].z = -500.0f;
    lbl_1_data_670[3].x = 400.0f;
    lbl_1_data_670[3].z = -500.0f;
    lbl_1_data_670[4].x = 400.0f;
    lbl_1_data_670[4].z = 500.0f;
    lbl_1_data_670[5].x = 100.0f;
    lbl_1_data_670[5].z = 500.0f;
    lbl_1_data_670[6].x = -200.0f;
    lbl_1_data_670[6].z = 500.0f;
    lbl_1_data_670[7].x = -500.0f;
    lbl_1_data_670[7].z = 500.0f;
}

/* ==== File 9 (0x87BC-0xB78C): the players ==== */



/* A player (0xC8; event id 1): a minigame actor that runs on the lanes and drops into the
 * water when a lane sinks under it. */


s16 *fn_1_AB50(M752_VECTOR *vec, u32 i);

extern void *lbl_1_data_8BC[];
extern M752_PTMF lbl_1_data_7F0;
extern M752_PTMF lbl_1_data_810;
extern M752_PTMF lbl_1_data_81C;
extern M752_PTMF lbl_1_data_828;
extern M752_PTMF lbl_1_data_85C;
extern M752_PTMF lbl_1_data_868;
extern M752_PTMF lbl_1_data_874;
extern M752_PTMF lbl_1_data_880;
extern M752_PTMF lbl_1_data_88C;
extern M752_PTMF lbl_1_data_898;
extern M752_PTMF lbl_1_data_8A4;
extern M752_PTMF lbl_1_data_8B0;
float lbl_1_bss_80;
float lbl_1_bss_84;
s32 lbl_1_bss_88;
s32 lbl_1_bss_8C;
s32 lbl_1_bss_90;
float lbl_1_bss_9C;
HuVecF lbl_1_data_708[2] = { { -500.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, 500.0f } };
HuVecF lbl_1_data_720[8] = { { -500.0f, 0.0f, -500.0f }, { -200.0f, 0.0f, -500.0f }, { 100.0f, 0.0f, -500.0f },
    { 400.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, 500.0f }, { 100.0f, 0.0f, 500.0f }, { -200.0f, 0.0f, 500.0f },
    { -500.0f, 0.0f, 500.0f } };
/* Where the players start, walk to and stand after the round. */
HuVecF lbl_1_data_7A8[2] = { { 600.0f, 50.0f, 0.0f }, { 800.0f, 50.0f, 0.0f } };
HuVecF lbl_1_data_7C0[2] = { { 450.0f, 0.0f, -500.0f }, { 450.0f, 0.0f, 500.0f } };
HuVecF lbl_1_data_7D8[2] = { { 300.0f, 50.0f, 0.0f }, { 600.0f, 50.0f, 0.0f } };

/* Sets motion no unless it is playing already (or always, with mode). */
static inline void M752_PlayerMotSet(M752_GPLAYER *player, s32 no, u8 mode, u8 once, float shift)
{
    s16 *mot;
    s16 motId;
    u32 attr;

    if (player->motNo != no || mode) {
        mot = fn_1_AB50(&player->mots, no);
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
static inline void M752_PlayerActorReset(M752_GPLAYER *player)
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

static const HuVecF lbl_1_rodata_640 = { 1.0f, 1.0f, 1.0f };
static const HuVecF lbl_1_rodata_64C = { 0.0f, 0.0f, -60.000004f };

/* Leaves a ripple behind the player every 0.2 s. */
static inline void M752_PlayerRipple(M752_GPLAYER *player, HuVecF *base)
{
    HuVecF scale;
    HuVecF at;
    HuVecF ofs;
    HuVecF pos;
    Mtx m;

    pos = *base;
    scale = lbl_1_rodata_640;
    at = pos;
    PSVECAdd(&at, &player->vel, &at);
    at.y -= 80.0f;
    fn_1_12664(player->marker, &at);
    ofs = lbl_1_rodata_64C;
    PSMTXRotRad(m, 'y', 0.017453292f * player->rot.y);
    PSMTXMultVec(m, &ofs, &ofs);
    PSVECAdd(&pos, &ofs, &ofs);
    player->rippleTime = player->rippleTime + 0.016666666666666666;
    if (player->rippleTime > 0.2f) {
        fn_1_1157C(player->ripples[player->ripple], &ofs, &player->rot, 1.0f, &scale);
        player->ripple++;
        player->ripple = player->ripple % 4;
        player->rippleTime = 0.0f;
    }
}

M752_FACTORY *fn_1_87BC(M752_FACTORY *factory, s16 del)
{
    if (factory) {
        lbl_1_bss_20 = NULL;
        if (del > 0) {
            fn_1_186F0(factory);
        }
    }
    return factory;
}

static const HuVecF lbl_1_rodata_624 = { 2.0f, 2.0f, 2.0f };

M752_GPLAYER *fn_1_8818(M752_GPLAYER *player, s32 index, s32 playerNo)
{
    M752_PLRPARAM param;
    struct M752_CTRL_s *ctrl;
    struct M752_CTRL_s *old;
    HuVecF *start;
    s32 i;
    HuVecF scale;

    fn_1_21188(&player->listener, 1);
    fn_1_1C8CC(&player->recv);
    player->listener.vtbl = lbl_1_data_8BC;
    player->recv.vtbl = lbl_1_data_8BC + 4;
    player->model = NULL;
    player->timer = 0;
    fn_1_B2FC(&player->list);
    player->playerNo = playerNo;
    player->index = index;
    player->ctrl = NULL;
    player->motNo = -1;
    M752_VecInit(&player->mots);
    player->charNo = GwPlayerConf[player->playerNo].charNo;
    fn_1_1C9D4(&player->recv, 0);
    M752_SETSTATE(player, lbl_1_data_7F0);
    param.height = 150.0f;
    param.radius = 60.000004f;
    param.param = player->index;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = 0;
    param.correctHook = 0;
    player->mgPlayer = MgPlayerCreate(playerNo, (MGACTOR_PARAM *)&param, 4, 1, 3, NULL);
    player->modelId = player->mgPlayer->actor->mdlId;
    player->charId = player->mgPlayer->charNo;
    Hu3DModelShadowSet(player->modelId);
    Hu3DModelLayerSet(player->modelId, 3);
    CharEffectLayerSet(7);
    CharModelVoiceFlagSet(player->charNo, 1);
    Hu3DModelCameraSet(player->modelId, 1);
    player->rot.x = 0.0f;
    player->rot.y = 0.0f;
    player->rot.z = 0.0f;
    start = &lbl_1_data_7A8[player->index];
    player->pos.x = start->x;
    player->pos.y = start->y;
    player->pos.z = start->z;
    player->rotY = -90.0f;
    player->unk84 = 0;
    MgActorPosSetHit(player->mgPlayer, &player->pos);
    Hu3DModelPosSetV(player->modelId, &player->pos);
    Hu3DModelRotSet(player->modelId, 0.0f, player->rotY, 0.0f);
    MgActorRotYSet(player->mgPlayer->actor, player->rotY);
    MgPlayerVibrateCreate(player->mgPlayer);
    MgPlayerDespawnSet(player->mgPlayer->actor);
    MgPlayerAttrSet(player->mgPlayer, 1);
    ctrl = fn_1_8F38(player, playerNo, player->index, player->mgPlayer);
    if (player->ctrl != ctrl) {
        old = player->ctrl;
        if (old) {
            old = ((struct M752_CTRL_s *(*)(struct M752_CTRL_s *, s16))old->vtbl[2])(old, 1);
        }
        player->ctrl = ctrl;
    }
    printf("p_id = %d, no = %d\n", playerNo, player->index);
    player->mots.size = 0;
    fn_1_9360(player, 0xB00000);
    fn_1_9360(player, 0xB00001);
    fn_1_9360(player, 0xB00002);
    fn_1_9360(player, 0xB00003);
    fn_1_9360(player, 0xB00004);
    fn_1_9360(player, 0xAA0020);
    fn_1_9360(player, 0xB00022);
    fn_1_9360(player, 0xAA0031);
    fn_1_9360(player, 0xB0001F);
    fn_1_9360(player, 0xB00010);
    MgActorColMaskSet(player->mgPlayer->actor, 1);
    CharMotionDataClose(player->charId);
    MgPlayerColAttrSet(player->mgPlayer, 0x200);
    MgPlayerColAttrSet(player->mgPlayer, 0x10);
    MgPlayerColAttrSet(player->mgPlayer, 2);
    MgPlayerColAttrSet(player->mgPlayer, 0x40);
    MgPlayerColAttrSet(player->mgPlayer, 0x80);
    for (i = 0; i < 4; i++) {
        player->ripples[i] = fn_1_185F0(0x48);
        if (player->ripples[i]) {
            player->ripples[i] = fn_1_113F0(player->ripples[i], 1);
        }
    }
    scale = lbl_1_rodata_624;
    player->splash = fn_1_185F0(0x30);
    if (player->splash) {
        player->splash = fn_1_EEBC(player->splash, 1, &scale, 10);
    }
    player->marker = fn_1_185F0(0x2C);
    if (player->marker) {
        player->marker = fn_1_124B0(player->marker, 1, 60.000004f, 1);
    }
    player->vel.x = 0.0f;
    player->vel.y = 0.0f;
    player->vel.z = 0.0f;
    player->ripple = 0;
    player->rippleTime = 0.0f;
    return player;
}

M752_GPLAYER *fn_1_8D5C(M752_GPLAYER *player, s16 del)
{
    s32 i;
    M752_LISTENER *ripple;
    struct M752_CTRL_s *ctrl;
    M752_DLNODE *first;
    M752_DLNODE *last;
    M752_DLNODE *result;
    M752_MODEL *model;

    if (player) {
        player->listener.vtbl = lbl_1_data_8BC;
        player->recv.vtbl = lbl_1_data_8BC + 4;
        for (i = 0; i < 4; i++) {
            ripple = (M752_LISTENER *)player->ripples[i];
            if (ripple) {
                ripple = ((M752_LISTENER *(*)(M752_LISTENER *, s16))ripple->vtbl[2])(ripple, 1);
            }
        }
        MgPlayerColDisable(player->mgPlayer->actor);
        if (&player->mots && &player->mots && &player->mots && player->mots.data) {
            fn_1_186F0(player->mots.data);
        }
        if (&player->ctrl) {
            ctrl = player->ctrl;
            if (ctrl) {
                ctrl = ((struct M752_CTRL_s *(*)(struct M752_CTRL_s *, s16))ctrl->vtbl[2])(ctrl, 1);
            }
        }
        if (&player->list && &player->list && &player->list) {
            first = player->list.head.next;
            last = &player->list.head;
            fn_1_B220(&result, &player->list, &first, &last);
        }
        if (&player->model) {
            model = player->model;
            if (model) {
                if (model) {
                    fn_1_255D8(model, -1);
                }
                fn_1_186F0(model);
            }
        }
        fn_1_1C8E8(&player->recv, 0);
        fn_1_21264(&player->listener, 0);
        if (del > 0) {
            fn_1_186F0(player);
        }
    }
    return player;
}

/* The player's controller: the pad, or a computer of the player's strength. */
struct M752_CTRL_s *fn_1_8F38(M752_GPLAYER *player, s32 playerNo, s32 side, MGPLAYER *mgPlayer)
{
    M752_COMCTRL *com;
    M752_PADCTRL *pad;

    if (GwPlayerConf[playerNo].type != 0) {
        com = fn_1_185F0(sizeof(M752_COMCTRL));
        if (com) {
            com = fn_1_60D4(com, player, side, (s32)mgPlayer, GwPlayerConf[playerNo].comDif);
        }
        return &com->base;
    }
    pad = fn_1_185F0(sizeof(M752_PADCTRL));
    if (pad) {
        pad = fn_1_5DD4(pad, player);
    }
    return &pad->base;
}

void fn_1_9010(M752_GPLAYER *player, HuVecF *pos)
{
    M752_PlayerRipple(player, pos);
}

/* Reads the controller, runs the state and follows the actor while the player is in play. */
void fn_1_91C0(M752_GPLAYER *player)
{
    M752_JUDGE *judge = lbl_1_bss_14;
    struct M752_CTRL_s *ctrl = player->ctrl;

    fn_1_5D64(ctrl);
    if (fn_1_184A8(&player->state)) {
        M752_CALLPTMF1(player->state, player);
    }
    if (!judge->sides[player->index].done) {
        MgActorPosGet(player->mgPlayer->actor, &player->pos);
    }
    MgActorRotYGet(player->mgPlayer->actor, &player->rotY);
    fn_1_A780(player);
}

void fn_1_9274(M752_GPLAYER *player, s32 no, u8 mode, u8 once, float shift)
{
    M752_PlayerMotSet(player, no, mode, once, shift);
}

void fn_1_9360(M752_GPLAYER *player, u32 dataNum)
{
    s16 motId = CharMotionCreate(player->charId, dataNum);
    fn_1_ABC8(&player->mots, (s16 *)player->mots.data + player->mots.size, 1, &motId);
}

/* The player's event handler. */
void fn_1_93D4(M752_GPLAYER *player, M752_EVMSG *msg)
{
    M752_JUDGE *judge = lbl_1_bss_14;
    M752_SIDE *side = &judge->sides[player->index];
    HuVecF pos;

    switch (msg->p1) {
        case 0:
            MgPlayerSpawn(player->mgPlayer, &player->pos);
            MgPlayerComStkOn(player->mgPlayer);
            M752_PlayerMotSet(player, 2, 0, 0, 8.0f);
            M752_SETSTATE(player, lbl_1_data_810);
            break;
        case 3:
            MgPlayerSpawn(player->mgPlayer, &player->pos);
            MgPlayerAttrReset(player->mgPlayer, 1);
            MgActorColMaskSet(player->mgPlayer->actor, 0x11);
            M752_SETSTATE(player, lbl_1_data_81C);
            break;
        case 7:
            judge->unk74 = 1;
            if (side->done) {
                M752_PlayerMotSet(player, 5, 0, 0, 8.0f);
            }
            else {
                MgPlayerAttrSet(player->mgPlayer, 1);
            }
            break;
        case 8:
            pos = lbl_1_data_7D8[player->index];
            player->timer = fn_1_760(1.0f);
            MgPlayerDespawnSet(player->mgPlayer->actor);
            Hu3DModelPosSetV(player->modelId, &pos);
            Hu3DModelRotSet(player->modelId, 0.0f, -30.0f, 0.0f);
            M752_PlayerMotSet(player, 0, 0, 0, 0.0f);
            M752_SETSTATE(player, lbl_1_data_828);
            break;
        case 9:
            if (!side->done && judge->wins == 1) {
                M752_PlayerMotSet(player, 8, 0, 1, 8.0f);
            }
            else {
                M752_PlayerMotSet(player, 7, 0, 1, 8.0f);
            }
            break;
    }
}

static const HuVecF lbl_1_rodata_678 = { 0.0f, 0.5f, 0.0f };

/* The player's states before the round: walk in, stop, walk to its side, then to its first
 * place, wait for the start. */
void fn_1_987C(M752_GPLAYER *player)
{
    HuVecF goal;

    goal = lbl_1_rodata_678;
    goal.x = 450.0f;
    fn_1_A164(player);
    if (MgActorVecChase(player->mgPlayer, &goal, 9.333333f, 50.0f)) {
        M752_SETSTATE(player, lbl_1_data_85C);
    }
}

void fn_1_9940(M752_GPLAYER *player)
{
    fn_1_A164(player);
    MgPlayerModeSet(player->mgPlayer, 1);
    M752_SETSTATE(player, lbl_1_data_868);
}

void fn_1_99B4(M752_GPLAYER *player)
{
    HuVecF goal;

    goal = lbl_1_data_7C0[player->index];
    if (MgActorVecChase(player->mgPlayer, &goal, 9.333333f, 50.0f)) {
        M752_SETSTATE(player, lbl_1_data_874);
    }
}

static const HuVecF lbl_1_rodata_690 = { 0.0f, 0.0f, 0.0f };

void fn_1_9A6C(M752_GPLAYER *player)
{
    HuVecF goal;

    goal = lbl_1_rodata_690;
    goal.x = 300.0f;
    goal.y = 0.0f;
    goal.z = -500.0f + (float)player->index * 1000.0f;
    if (MgActorVecChase(player->mgPlayer, &goal, 9.333333f, 50.0f)) {
        M752_SETSTATE(player, lbl_1_data_880);
    }
}

void fn_1_9B84(M752_GPLAYER *player)
{
    M752_JUDGE *judge = lbl_1_bss_14;

    if (judge->unk76) {
        M752_SETSTATE(player, lbl_1_data_88C);
    }
}

void fn_1_9C00(M752_GPLAYER *player)
{
    M752_JUDGE *judge = lbl_1_bss_14;

    if (!judge->unk76) {
        MgPlayerModeSet(player->mgPlayer, 1);
        M752_SETSTATE(player, lbl_1_data_898);
    }
}

static const HuVecF lbl_1_rodata_6B0 = { 0.0f, 0.0f, 0.0f };

void fn_1_9CA4(M752_GPLAYER *player)
{
    HuVecF goal;

    goal = lbl_1_rodata_6B0;
    goal.x = 0.0f;
    goal.y = 0.0f;
    goal.z = -500.0f + (float)player->index * 1000.0f;
    if (MgActorVecChase(player->mgPlayer, &goal, 9.333333f, 50.0f)) {
        M752_SETSTATE(player, lbl_1_data_8A4);
    }
}

/* In the water: bobs back up towards the surface, leaving ripples. */
void fn_1_9DBC(M752_GPLAYER *player)
{
    player->pos.y = player->pos.y + 0.05f * (-60.0f - player->pos.y);
    M752_PlayerRipple(player, &player->pos);
    Hu3DModelPosSetV(player->modelId, &player->pos);
}

static const HuVecF lbl_1_rodata_6C4 = { 0.0f, 0.0f, 0.0f };

void fn_1_9F9C(M752_GPLAYER *player)
{
    M752_PlayerActorReset(player);
}

void fn_1_A164(M752_GPLAYER *player)
{
    player->mgPlayer->actor->velY += player->mgPlayer->actor->gravity;
}

static const HuVecF lbl_1_rodata_6D0 = { 1.0f, 1.0f, 1.0f };

/* In play: once the player falls below the lanes it splashes into the water and its side is
 * done. */
void fn_1_A188(M752_GPLAYER *player)
{
    M752_JUDGE *judge = lbl_1_bss_14;
    HuVecF pos;
    HuVecF scale;

    if (player->pos.y <= -150.0f) {
        omVibrate(player->playerNo, 0x14, 0x14, 0);
        fn_1_157D8(1, 0x689, &player->pos);
        judge->sides[player->index].done = 1;
        pos = player->pos;
        scale = lbl_1_rodata_6D0;
        pos.y += 100.0f;
        fn_1_F8FC(player->splash, &pos, 1.0f);
        fn_1_F970(player->splash, &pos, &scale, 10);
        fn_1_FD00(player->splash);
        fn_1_126FC(player->marker, 1);
        MgActorColMaskSet(player->mgPlayer->actor, 0);
        MgPlayerDespawnSet(player->mgPlayer->actor);
        MgPlayerAttrSet(player->mgPlayer, 1);
        M752_PlayerActorReset(player);
        Hu3DModelLayerSet(player->modelId, 3);
        M752_PlayerMotSet(player, 5, 0, 0, 8.0f);
        M752_SETSTATE(player, lbl_1_data_8B0);
    }
}

/* Moves the player 9.3 units towards pos; TRUE once it is within 50. */
u8 fn_1_A52C(M752_GPLAYER *player, HuVecF *pos)
{
    HuVecF dir;

    if (sqrtf(PSVECSquareDistance(pos, &player->pos)) < 50.0) {
        return TRUE;
    }
    dir = player->pos;
    PSVECSubtract(pos, &dir, &dir);
    if (0.0f == PSVECSquareMag(&dir)) {
        return FALSE;
    }
    PSVECNormalize(&dir, &dir);
    PSVECScale(&dir, &dir, 9.333333f);
    PSVECAdd(&player->pos, &dir, &player->pos);
    MgActorPosSetRaw(player->mgPlayer->actor, &player->pos);
    Hu3DModelPosSetV(player->modelId, &player->pos);
    return FALSE;
}

/* Records which of its side's four corners the player is nearest. */
void fn_1_A780(M752_GPLAYER *player)
{
    M752_JUDGE *judge = lbl_1_bss_14;
    M752_SIDE *side = &judge->sides[player->index];
    s32 nearest = 0;
    float best = 10000.0f;
    s32 i;
    float dist;

    for (i = 0; i < 4; i++) {
        dist = sqrtf(PSVECSquareDistance(&player->pos, &lbl_1_data_720[i + (player->index << 2)]));
        if (dist < best) {
            best = dist;
            nearest = i;
        }
    }
    side->unk1C = nearest;
}

M752_VECTOR *fn_1_A9AC(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_186F0(vec->data);
        }
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

M752_VECTOR *fn_1_AA40(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_186F0(vec->data);
        }
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

M752_VECTOR *fn_1_AACC(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M752_VecData(vec)) {
            M752_VecFree(vec);
        }
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

s16 *fn_1_AB50(M752_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M752_STDERR, "vector::at index out of range");
        fn_800F6464();
    }
    return (s16 *)vec->data + i;
}

void fn_1_ABC8(M752_VECTOR *vec, s16 *pos, s32 num, s16 *value)
{
    M752_VectorInsert(vec, pos, num, value, sizeof(s16), 0x7FFFFFFF);
}

M752_LISTENER **fn_1_AF78(M752_LISTENER **ptr, s16 del)
{
    M752_LISTENER *obj;

    if (ptr) {
        obj = *ptr;
        if (obj) {
            obj = ((M752_LISTENER *(*)(M752_LISTENER *, s16))obj->vtbl[2])(obj, 1);
        }
        if (del > 0) {
            fn_1_186F0(ptr);
        }
    }
    return ptr;
}

M752_DLIST *fn_1_AFF4(M752_DLIST *list, s16 del)
{
    M752_DLNODE *first;
    M752_DLNODE *last;
    M752_DLNODE *result;

    if (list) {
        if (list && list) {
            last = &list->head;
            first = list->head.next;
            fn_1_B220(&result, list, &first, &last);
        }
        if (del > 0) {
            fn_1_186F0(list);
        }
    }
    return list;
}

M752_DLIST *fn_1_B08C(M752_DLIST *list, s16 del)
{
    M752_DLNODE *first;
    M752_DLNODE *last;
    M752_DLNODE *result;

    if (list) {
        if (list) {
            last = &list->head;
            first = list->head.next;
            fn_1_B220(&result, list, &first, &last);
        }
        if (del > 0) {
            fn_1_186F0(list);
        }
    }
    return list;
}

M752_MODEL **fn_1_B11C(M752_MODEL **slot, s16 del)
{
    M752_MODEL *model;

    if (slot) {
        model = *slot;
        if (model) {
            if (model) {
                fn_1_255D8(model, -1);
            }
            fn_1_186F0(model);
        }
        if (del > 0) {
            fn_1_186F0(slot);
        }
    }
    return slot;
}

M752_DLIST *fn_1_B198(M752_DLIST *list, s16 del)
{
    M752_DLNODE *first;
    M752_DLNODE *last;
    M752_DLNODE *result;

    if (list) {
        last = &list->head;
        first = list->head.next;
        fn_1_B220(&result, list, &first, &last);
        if (del > 0) {
            fn_1_186F0(list);
        }
    }
    return list;
}

/* list::erase(first, last) */
M752_DLNODE **fn_1_B220(M752_DLNODE **result, M752_DLIST *list, M752_DLNODE **first, M752_DLNODE **last)
{
    M752_DLNODE *tail;
    M752_DLNODE *head;
    M752_DLNODE *node;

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
        fn_1_186F0(node);
        list->size--;
    }
    *result = *last;
    return result;
}

M752_DLIST *fn_1_B2FC(M752_DLIST *list)
{
    list->size = 0;
    list->head.next = &list->head;
    list->head.prev = &list->head;
    return list;
}

void fn_1_B330(void)
{
    lbl_1_bss_80 = 0.27240694f;
    lbl_1_bss_84 = 75.0f;
    lbl_1_data_708[0].x = -500.0f;
    lbl_1_data_708[0].z = -500.0f;
    lbl_1_data_708[1].x = 400.0f;
    lbl_1_data_708[1].z = 500.0f;
    lbl_1_data_720[0].x = -500.0f;
    lbl_1_data_720[0].z = -500.0f;
    lbl_1_data_720[1].x = -200.0f;
    lbl_1_data_720[1].z = -500.0f;
    lbl_1_data_720[2].x = 100.0f;
    lbl_1_data_720[2].z = -500.0f;
    lbl_1_data_720[3].x = 400.0f;
    lbl_1_data_720[3].z = -500.0f;
    lbl_1_data_720[4].x = 400.0f;
    lbl_1_data_720[4].z = 500.0f;
    lbl_1_data_720[5].x = 100.0f;
    lbl_1_data_720[5].z = 500.0f;
    lbl_1_data_720[6].x = -200.0f;
    lbl_1_data_720[6].z = 500.0f;
    lbl_1_data_720[7].x = -500.0f;
    lbl_1_data_720[7].z = 500.0f;
    lbl_1_bss_88 = fn_1_A18(2);
    lbl_1_bss_8C = fn_1_A04(3.5);
    lbl_1_bss_90 = fn_1_A04(3.5);
    lbl_1_data_7A8[0].x = 600.0f;
    lbl_1_data_7A8[0].y = 50.0f;
    lbl_1_data_7A8[0].z = 0.0f;
    lbl_1_data_7A8[1].x = 800.0f;
    lbl_1_data_7A8[1].y = 50.0f;
    lbl_1_data_7A8[1].z = 0.0f;
    lbl_1_data_7C0[0].x = 450.0f;
    lbl_1_data_7C0[0].y = 0.0f;
    lbl_1_data_7C0[0].z = -500.0f;
    lbl_1_data_7C0[1].x = 450.0f;
    lbl_1_data_7C0[1].y = 0.0f;
    lbl_1_data_7C0[1].z = 500.0f;
    lbl_1_data_7D8[0].x = 300.0f;
    lbl_1_data_7D8[0].y = 50.0f;
    lbl_1_data_7D8[0].z = 0.0f;
    lbl_1_data_7D8[1].x = 600.0f;
    lbl_1_data_7D8[1].y = 50.0f;
    lbl_1_data_7D8[1].z = 0.0f;
    lbl_1_bss_9C = 100.0f;
}


void fn_1_B788(M752_GPLAYER *player) { }

#ifdef __MWERKS__
asm void fn_1_B78C(M752_EVRECV *recv, M752_EVMSG *msg)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_93D4
}

asm M752_GPLAYER *fn_1_B794(M752_EVRECV *recv, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_8D5C
}
#else
void fn_1_B78C(M752_EVRECV *recv, M752_EVMSG *msg)
{
    fn_1_93D4((M752_GPLAYER *)((u8 *)recv - 0x10), msg);
}

M752_GPLAYER *fn_1_B794(M752_EVRECV *recv, s16 del)
{
    return fn_1_8D5C((M752_GPLAYER *)((u8 *)recv - 0x10), del);
}
#endif

M752_PTMF lbl_1_data_7F0 = { 0, -1, fn_1_B788 };
M752_PTMF lbl_1_data_810 = { 0, -1, fn_1_987C };
M752_PTMF lbl_1_data_81C = { 0, -1, fn_1_A188 };
M752_PTMF lbl_1_data_828 = { 0, -1, fn_1_B788 };
M752_PTMF lbl_1_data_85C = { 0, -1, fn_1_9940 };
M752_PTMF lbl_1_data_868 = { 0, -1, fn_1_99B4 };
M752_PTMF lbl_1_data_874 = { 0, -1, fn_1_9A6C };
M752_PTMF lbl_1_data_880 = { 0, -1, fn_1_9B84 };
M752_PTMF lbl_1_data_88C = { 0, -1, fn_1_9C00 };
M752_PTMF lbl_1_data_898 = { 0, -1, fn_1_9CA4 };
M752_PTMF lbl_1_data_8A4 = { 0, -1, fn_1_B788 };
M752_PTMF lbl_1_data_8B0 = { 0, -1, fn_1_9DBC };
void *lbl_1_data_8BC[9] = { NULL, NULL, fn_1_8D5C, fn_1_91C0, NULL, NULL, fn_1_B794, fn_1_B78C, fn_1_93D4 };
/* ==== File 10 (0xB79C-0xBDC4): the round timer ==== */

ANIMDATA *fn_1_B79C(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    return anim;
}

/* The round timer (0x1C; lbl_1_bss_1C): a listener on the library's listener list with the
 * minigame timer. */

extern void *lbl_1_data_9B0[];
extern void *lbl_1_data_9D8[];
extern M752_LINKNODE lbl_1_bss_104;

M752_TIMEROBJ *fn_1_B7E0(M752_TIMEROBJ *t)
{
    fn_1_23828(&t->listener.node);
    t->listener.vtbl = lbl_1_data_9D8;
    t->listener.eventId = 0;
    fn_1_238EC(&t->listener.node, &lbl_1_bss_104);
    fn_1_1C8CC(&t->recv);
    lbl_1_bss_1C = &t->timer ? t : NULL;
    t->listener.vtbl = lbl_1_data_9B0;
    t->recv.vtbl = lbl_1_data_9B0 + 5;
    t->started = 0;
    fn_1_1C9D4(&t->recv, 0);
    return t;
}

M752_TIMEROBJ *fn_1_B8AC(M752_TIMEROBJ *t, s16 del)
{
    if (t) {
        t->listener.vtbl = lbl_1_data_9B0;
        t->recv.vtbl = lbl_1_data_9B0 + 5;
        MgTimerKill(t->timer);
        if (&t->timer) {
            lbl_1_bss_1C = NULL;
        }
        fn_1_1C8E8(&t->recv, 0);
        if (t) {
            t->listener.vtbl = lbl_1_data_9D8;
            if (t) {
                fn_1_23834(&t->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_186F0(t);
        }
    }
    return t;
}

void fn_1_B96C(M752_TIMEROBJ *t) { }

void fn_1_B970(M752_TIMEROBJ *t) { }

/* Makes the minigame timer: 30 seconds. */
static inline void M752_TimerStart(M752_TIMEROBJ *t)
{
    M752_SCOREBOX box;

    t->timer = MgTimerCreate(0);
    MgTimerParamSet(t->timer, 1800, 0, 0);
    MgTimerBackColorSet(t->timer, 0, 0, 0);
    MgTimerRecordDispOn(t->timer);
    fn_1_298E4(&box, 50, 50);
    fn_1_29BD0(&box, -1);
    t->started = 1;
}

void fn_1_B974(M752_TIMEROBJ *t)
{
    M752_TimerStart(t);
}

/* TRUE once the timer has run out. */
u8 fn_1_B9FC(M752_TIMEROBJ *t)
{
    u8 done = 0;
    if (MgTimerDoneCheck(t->timer) && t->started) {
        done = 1;
    }
    return done;
}

/* The timer's event handler: start it, or stop it. */
void fn_1_BA54(M752_TIMEROBJ *t, M752_EVMSG *msg)
{
    switch (msg->p1) {
        case 2:
            break;
        case 3:
            M752_TimerStart(t);
            MgTimerModeOnSet(t->timer, 1);
            break;
        case 7:
            if (!t->timer->stopF) {
                t->timer->stopF = 1;
                t->timer->mode = 1;
            }
            break;
    }
}

M752_TIMEROBJ *fn_1_BB44(M752_TIMEROBJ *t, s16 del)
{
    if (t) {
        lbl_1_bss_1C = NULL;
        if (del > 0) {
            fn_1_186F0(t);
        }
    }
    return t;
}

float lbl_1_bss_A0;
float lbl_1_bss_A4;
HuVecF lbl_1_data_938[2] = { { -500.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, 500.0f } };
HuVecF lbl_1_data_950[8] = { { -500.0f, 0.0f, -500.0f }, { -200.0f, 0.0f, -500.0f }, { 100.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, 500.0f }, { 100.0f, 0.0f, 500.0f }, { -200.0f, 0.0f, 500.0f }, { -500.0f, 0.0f, 500.0f } };

void fn_1_BBA0(void)
{
    lbl_1_bss_A0 = 0.27240694f;
    lbl_1_bss_A4 = 75.0f;
    lbl_1_data_938[0].x = -500.0f;
    lbl_1_data_938[0].z = -500.0f;
    lbl_1_data_938[1].x = 400.0f;
    lbl_1_data_938[1].z = 500.0f;
    lbl_1_data_950[0].x = -500.0f;
    lbl_1_data_950[0].z = -500.0f;
    lbl_1_data_950[1].x = -200.0f;
    lbl_1_data_950[1].z = -500.0f;
    lbl_1_data_950[2].x = 100.0f;
    lbl_1_data_950[2].z = -500.0f;
    lbl_1_data_950[3].x = 400.0f;
    lbl_1_data_950[3].z = -500.0f;
    lbl_1_data_950[4].x = 400.0f;
    lbl_1_data_950[4].z = 500.0f;
    lbl_1_data_950[5].x = 100.0f;
    lbl_1_data_950[5].z = 500.0f;
    lbl_1_data_950[6].x = -200.0f;
    lbl_1_data_950[6].z = 500.0f;
    lbl_1_data_950[7].x = -500.0f;
    lbl_1_data_950[7].z = 500.0f;
}


#ifdef __MWERKS__
asm void fn_1_BDB4(M752_EVRECV *recv, M752_EVMSG *msg)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_BA54
}

asm M752_TIMEROBJ *fn_1_BDBC(M752_EVRECV *recv, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_B8AC
}
#else
void fn_1_BDB4(M752_EVRECV *recv, M752_EVMSG *msg)
{
    fn_1_BA54((M752_TIMEROBJ *)((u8 *)recv - 0x10), msg);
}

M752_TIMEROBJ *fn_1_BDBC(M752_EVRECV *recv, s16 del)
{
    return fn_1_B8AC((M752_TIMEROBJ *)((u8 *)recv - 0x10), del);
}
#endif

/* A listener on the library's listener list (the base of the round timer). */
M752_LISTENER *fn_1_BDC4(M752_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_9D8;
        if (obj) {
            fn_1_23834(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_186F0(obj);
        }
    }
    return obj;
}

M752_LINKNODE *fn_1_BE30(M752_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_23834(node, 0);
        if (del > 0) {
            fn_1_186F0(node);
        }
    }
    return node;
}

void fn_1_BE88(M752_LISTENER *obj) { }

void *lbl_1_data_9B0[10] = { NULL, NULL, fn_1_B8AC, fn_1_B96C, fn_1_B970, NULL, NULL, fn_1_BDBC, fn_1_BDB4, fn_1_BA54 };
void *lbl_1_data_9D8[6] = { NULL, NULL, fn_1_BDC4, NULL, fn_1_BE88, NULL };
/* ==== File 11 (0xBDC4-0xD65C): the pitcher, who hands the items out ==== */

ANIMDATA *fn_1_BE8C(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    return anim;
}

/* The pitcher (0x70; event 2): holds an item in each hand and throws them to the players. */

extern void *lbl_1_data_B38[];
extern M752_PTMF lbl_1_data_A68;
extern M752_PTMF lbl_1_data_A8C;
extern M752_PTMF lbl_1_data_A98;
extern M752_PTMF lbl_1_data_AA4;
extern M752_PTMF lbl_1_data_AB0;
extern M752_PTMF lbl_1_data_ABC;
extern M752_PTMF lbl_1_data_AC8;
extern M752_PTMF lbl_1_data_AD4;
extern M752_PTMF lbl_1_data_AE0;
extern M752_PTMF lbl_1_data_B14;
extern M752_PTMF lbl_1_data_B20;
extern M752_PTMF lbl_1_data_B2C;
extern char lbl_1_data_A74[];
extern char lbl_1_data_A7F[];

static const u32 lbl_1_rodata_7A0[4] = { 0x820007, 0x820008, 0x820009, 0x82000A };

static const M752_ITEMNOS lbl_1_rodata_7B0 = { { 0x820022, 0x820023, 0x820024, 0x820025 } };
static const HuVecF lbl_1_rodata_7C0 = { 0.0f, 270.0f, 0.0f };

/* Counts down one of the pitcher's waits; TRUE on the frame it runs out. */
static inline u8 M752_PitcherWait(s32 *wait)
{
    u8 fire = 0;
    if (*wait > 0 && --*wait == 0) {
        fire = 1;
    }
    return fire;
}

static inline void M752_PitcherHook(M752_PITCHER *p, char *name, M752_MODEL *item)
{
    s16 itemId = item->id;
    Hu3DModelHookSet(p->mm.model.id, name, itemId);
}

M752_PITCHER *fn_1_BED0(M752_PITCHER *p, HuVecF *pos)
{
    M752_ITEMNOS items;
    HuVecF rot;
    M752_MODEL *model;
    s32 i;

    fn_1_21188(&p->listener, 2);
    fn_1_26D14(&p->mm, 0x820006);
    fn_1_1C8CC(&p->recv);
    p->listener.vtbl = lbl_1_data_B38;
    p->recv.vtbl = lbl_1_data_B38 + 4;
    p->pos = *pos;
    p->wait = fn_1_760(0.0f);
    p->wait2 = 0;
    fn_1_1C9D4(&p->recv, 0);
    items = lbl_1_rodata_7B0;
    for (i = 0; i < 4; i++) {
        model = fn_1_185F0(2);
        if (model) {
            model = fn_1_25174(model, items.no[i]);
        }
        p->right[i] = model;
        model = fn_1_185F0(2);
        if (model) {
            model = fn_1_25174(model, items.no[i]);
        }
        p->left[i] = model;
    }
    rot = lbl_1_rodata_7C0;
    fn_1_26FCC(&p->mm, (u32 *)lbl_1_rodata_7A0, 4);
    fn_1_25658(&p->mm.model, 0x40000002);
    fn_1_25620(&p->mm.model, 0x40000001);
    fn_1_27090(&p->mm, 0x820007, 0x40000001);
    fn_1_259B4(&p->mm.model, 3);
    fn_1_26078(&p->mm.model);
    Hu3DMotionStartEndSet(8, 0.0f, 9.0f);
    Hu3DMotionStartEndSet(9, 0.0f, 9.0f);
    Hu3DMotionSpeedSet(p->mm.model.id, 0.5f);
    for (i = 0; i < 4; i++) {
        M752_PitcherHook(p, lbl_1_data_A74, p->right[i]);
        M752_PitcherHook(p, lbl_1_data_A7F, p->left[i]);
    }
    fn_1_25740(&p->mm.model, &p->pos);
    fn_1_257D0(&p->mm.model, &rot);
    M752_SETSTATE(p, lbl_1_data_A68);
    return p;
}

M752_PITCHER *fn_1_C254(M752_PITCHER *p, s16 del)
{
    if (p) {
        p->listener.vtbl = lbl_1_data_B38;
        p->recv.vtbl = lbl_1_data_B38 + 4;
        fn_1_1C8E8(&p->recv, 0);
        fn_1_26EA4(&p->mm, 0);
        fn_1_21264(&p->listener, 0);
        if (del > 0) {
            fn_1_186F0(p);
        }
    }
    return p;
}

void fn_1_C2E0(M752_PITCHER *p)
{
    if (fn_1_184A8(&p->state)) {
        M752_CALLPTMF1(p->state, p);
    }
}

void fn_1_C328(M752_PITCHER *p) { }

/* The first throw of the round: the pitcher throws to players 1 and 4. */
void fn_1_C32C(M752_PITCHER *p)
{
    M752_JUDGE *judge = lbl_1_bss_14;
    if (M752_PitcherWait(&p->wait)) {
        fn_1_1454C(0x68A);
        judge->unk84 = 0;
        judge->unk88 = 3;
        judge->unk8C[0] = 1;
        judge->unk8C[3] = 1;
        M752_PitcherHook(p, lbl_1_data_A74, p->right[0]);
        M752_PitcherHook(p, lbl_1_data_A7F, p->right[3]);
        fn_1_25658(&p->mm.model, 0x40000004);
        fn_1_27184(&p->mm, 0x82000A, 8.0f, 8.0f, 0);
        p->wait = fn_1_760(1.0f);
        judge->unk76 = 1;
        M752_SETSTATE(p, lbl_1_data_A8C);
    }
}

void fn_1_C500(M752_PITCHER *p)
{
    M752_JUDGE *judge = lbl_1_bss_14;
    if (M752_PitcherWait(&p->wait)) {
        judge->unk76 = 0;
        fn_1_25620(&p->mm.model, 0x40000004);
        fn_1_27184(&p->mm, 0x820007, 8.0f, 8.0f, 0x40000001);
        M752_SETSTATE(p, lbl_1_data_A98);
    }
}

void fn_1_C5F8(M752_PITCHER *p) { }

void fn_1_C5FC(M752_PITCHER *p)
{
    if (M752_PitcherWait(&p->wait2)) {
        fn_1_1CCEC(0, 5, 0.0f);
        M752_SETSTATE(p, lbl_1_data_AA4);
    }
}

/* Picks the next throw: one hand, or both once three rounds have gone. */
void fn_1_C6B0(M752_PITCHER *p)
{
    M752_JUDGE *judge = lbl_1_bss_14;
    s32 unused1 = fn_1_28D40() % 4;
    s32 unused2 = fn_1_28D40() % 3 + 1;
    s32 kind = fn_1_28D40() % 2;

    if (judge->unk70 >= 3) {
        kind = fn_1_28D40() % 5;
    }
    if (kind >= 2) {
        kind = 2;
    }
    fn_1_CC2C(p, kind);
    fn_1_1454C(0x68A);
}

void fn_1_C7AC(M752_PITCHER *p)
{
    M752_JUDGE *judge = lbl_1_bss_14;
    float time;

    if (M752_PitcherWait(&p->wait2)) {
        time = 2.4 - 0.2 * judge->unk70;
        if (time <= 0.6f) {
            time = 0.6f;
        }
        judge->unk90 = 0;
        fn_1_25620(&p->mm.model, 0x40000004);
        fn_1_27184(&p->mm, 0x820007, 8.0f, 8.0f, 0x40000001);
        p->wait2 = fn_1_760(time);
        M752_SETSTATE(p, lbl_1_data_AB0);
    }
}

void fn_1_C93C(M752_PITCHER *p) { }

void fn_1_C940(M752_PITCHER *p) { }

/* The pitcher's event handler. */
void fn_1_C944(M752_PITCHER *p, M752_EVMSG *msg)
{
    M752_JUDGE *judge = lbl_1_bss_14;

    switch (msg->p1) {
        case 0:
            p->wait = fn_1_760(1.5f);
            M752_SETSTATE(p, lbl_1_data_ABC);
            break;
        case 3:
            p->wait2 = fn_1_760(1.0f);
            M752_SETSTATE(p, lbl_1_data_AC8);
            break;
        case 4:
            p->wait2 = fn_1_760(2.0f - 0.2f * judge->unk70);
            if (p->wait2 <= fn_1_760(0.2f)) {
                p->wait2 = fn_1_760(0.2f);
            }
            M752_SETSTATE(p, lbl_1_data_AD4);
            break;
        case 7:
            M752_SETSTATE(p, lbl_1_data_AE0);
            break;
        case 8:
            fn_1_25620(&p->mm.model, 1);
            break;
    }
}

void fn_1_CBAC(M752_PITCHER *p) { }

void fn_1_CBB0(M752_PITCHER *p)
{
    M752_JUDGE *judge = lbl_1_bss_14;
    s32 *res = &judge->frame;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (res[i + 1] != -1) {
            if (i < 2) {
                if (i == 0) { }
            }
        }
    }
}

/* Throws to one free player (kind 0 right hand, 1 left hand) or two (kind 2 both hands). */
void fn_1_CC2C(M752_PITCHER *p, s32 kind)
{
    M752_JUDGE *judge = lbl_1_bss_14;
    M752_VECTOR free;
    s32 unused;
    s32 num;
    s32 a;
    s32 b;
    s32 i;
    s32 *list;
    float time;

    free.cap = 0;
    free.size = 0;
    free.data = NULL;
    unused = 0;
    num = 0;
    a = 0;
    b = 0;
    for (i = 0; i < 4; i++) {
        if (!judge->unk77[0][i]) {
            fn_1_12CC(&free, (u32 *)free.data + free.size, 1, (u32 *)&i);
            num++;
        }
    }
    if (num == 0) {
        M752_SETSTATE(p, lbl_1_data_B14);
        if (free.data) {
            fn_1_186F0(free.data);
        }
        return;
    }
    if (num == 4) {
        a = judge->sides[fn_1_28D40() % 2].unk1C;
    } else {
        a = fn_1_28D40() % num;
    }
    if (num >= 2) {
        b = (fn_1_28D40() % (num - 1) + a + 1) % num;
    }
    list = free.data;
    switch (kind) {
        case 0:
            judge->unk84 = list[a];
            judge->unk88 = -1;
            judge->unk90 = 1 << list[a];
            judge->unk8C[list[a]] = 1;
            M752_PitcherHook(p, lbl_1_data_A74, p->right[list[a]]);
            fn_1_25658(&p->mm.model, 0x40000004);
            fn_1_27184(&p->mm, 0x820008, 8.0f, 8.0f, 0);
            break;
        case 1:
            judge->unk84 = -1;
            judge->unk88 = list[a];
            judge->unk90 = 1 << list[a];
            judge->unk8C[list[a]] = 1;
            M752_PitcherHook(p, lbl_1_data_A7F, p->left[list[a]]);
            fn_1_25658(&p->mm.model, 0x40000004);
            fn_1_27184(&p->mm, 0x820009, 8.0f, 8.0f, 0);
            break;
        case 2:
        case 3:
        case 4:
            if (num <= 1) {
                M752_SETSTATE(p, lbl_1_data_B20);
                if (free.data) {
                    fn_1_186F0(free.data);
                }
                return;
            }
            judge->unk84 = list[a];
            judge->unk88 = list[b];
            judge->unk8C[list[a]] = 1;
            judge->unk8C[list[b]] = 1;
            judge->unk90 = 1 << list[a];
            judge->unk90 += 1 << list[b];
            M752_PitcherHook(p, lbl_1_data_A74, p->right[list[a]]);
            M752_PitcherHook(p, lbl_1_data_A7F, p->left[list[b]]);
            fn_1_25658(&p->mm.model, 0x40000004);
            fn_1_27184(&p->mm, 0x82000A, 8.0f, 8.0f, 0);
            break;
    }
    judge->unk70++;
    time = 2.4f - 0.2f * judge->unk70;
    if (time <= 0.6f) {
        time = 0.6f;
    }
    p->wait2 = fn_1_760(time);
    fn_1_1CCEC(0, 5, 0.0f);
    M752_SETSTATE(p, lbl_1_data_B2C);
    if (free.data) {
        fn_1_186F0(free.data);
    }
}

float lbl_1_bss_A8;
float lbl_1_bss_AC;
HuVecF lbl_1_data_9F0[2] = { { -500.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, 500.0f } };
HuVecF lbl_1_data_A08[8] = { { -500.0f, 0.0f, -500.0f }, { -200.0f, 0.0f, -500.0f }, { 100.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, 500.0f }, { 100.0f, 0.0f, 500.0f }, { -200.0f, 0.0f, 500.0f }, { -500.0f, 0.0f, 500.0f } };

void fn_1_D448(void)
{
    lbl_1_bss_A8 = 0.27240694f;
    lbl_1_bss_AC = 75.0f;
    lbl_1_data_9F0[0].x = -500.0f;
    lbl_1_data_9F0[0].z = -500.0f;
    lbl_1_data_9F0[1].x = 400.0f;
    lbl_1_data_9F0[1].z = 500.0f;
    lbl_1_data_A08[0].x = -500.0f;
    lbl_1_data_A08[0].z = -500.0f;
    lbl_1_data_A08[1].x = -200.0f;
    lbl_1_data_A08[1].z = -500.0f;
    lbl_1_data_A08[2].x = 100.0f;
    lbl_1_data_A08[2].z = -500.0f;
    lbl_1_data_A08[3].x = 400.0f;
    lbl_1_data_A08[3].z = -500.0f;
    lbl_1_data_A08[4].x = 400.0f;
    lbl_1_data_A08[4].z = 500.0f;
    lbl_1_data_A08[5].x = 100.0f;
    lbl_1_data_A08[5].z = 500.0f;
    lbl_1_data_A08[6].x = -200.0f;
    lbl_1_data_A08[6].z = 500.0f;
    lbl_1_data_A08[7].x = -500.0f;
    lbl_1_data_A08[7].z = 500.0f;
}


#ifdef __MWERKS__
asm void fn_1_D65C(M752_EVRECV *recv, M752_EVMSG *msg)
{
    nofralloc
    subi r3, r3, 0x20
    b fn_1_C944
}

asm M752_PITCHER *fn_1_D664(M752_EVRECV *recv, s16 del)
{
    nofralloc
    subi r3, r3, 0x20
    b fn_1_C254
}
#else
void fn_1_D65C(M752_EVRECV *recv, M752_EVMSG *msg)
{
    fn_1_C944((M752_PITCHER *)((u8 *)recv - 0x20), msg);
}

M752_PITCHER *fn_1_D664(M752_EVRECV *recv, s16 del)
{
    return fn_1_C254((M752_PITCHER *)((u8 *)recv - 0x20), del);
}
#endif

M752_PTMF lbl_1_data_A68 = { 0, -1, fn_1_C328 };
char lbl_1_data_A74[] = "itemhook_R";
char lbl_1_data_A7F[] = "itemhook_L";
M752_PTMF lbl_1_data_A8C = { 0, -1, fn_1_C500 };
M752_PTMF lbl_1_data_A98 = { 0, -1, fn_1_C328 };
M752_PTMF lbl_1_data_AA4 = { 0, -1, fn_1_C6B0 };
M752_PTMF lbl_1_data_AB0 = { 0, -1, fn_1_C5FC };
M752_PTMF lbl_1_data_ABC = { 0, -1, fn_1_C32C };
M752_PTMF lbl_1_data_AC8 = { 0, -1, fn_1_C5FC };
M752_PTMF lbl_1_data_AD4 = { 0, -1, fn_1_C5FC };
M752_PTMF lbl_1_data_AE0 = { 0, -1, fn_1_C328 };
M752_PTMF lbl_1_data_B14 = { 0, -1, fn_1_C6B0 };
M752_PTMF lbl_1_data_B20 = { 0, -1, fn_1_C6B0 };
M752_PTMF lbl_1_data_B2C = { 0, -1, fn_1_C7AC };
void *lbl_1_data_B38[9] = { NULL, NULL, fn_1_C254, fn_1_C2E0, NULL, NULL, fn_1_D664, fn_1_D65C, fn_1_C944 };
/* ==== File 12 (0xD66C-0xDEB0): the boats that drift around the pool ==== */

/* A drifting boat (0xC0; event 2) with its marker on the water. */

extern void *lbl_1_data_C1C[];
extern M752_PTMF lbl_1_data_C10;

static const u32 lbl_1_rodata_850[2] = { 0x820016, 0x820017 };

M752_BOAT *fn_1_D66C(M752_BOAT *boat, HuVecF *pos, HuVecF *rot)
{
    struct M752_MARKER_s *marker;

    fn_1_21188(&boat->listener, 2);
    fn_1_26D14(&boat->mm, 0x820015);
    fn_1_1C8CC(&boat->recv);
    boat->listener.vtbl = lbl_1_data_C1C;
    boat->recv.vtbl = lbl_1_data_C1C + 4;
    boat->pos = *pos;
    boat->rot = *rot;
    boat->phaseZ = 0;
    boat->phaseX = 0;
    boat->velZ = fn_1_28E24(1.0f, 2.0f);
    boat->distZ = 0.0f;
    boat->distX = 0.0f;
    boat->velX = fn_1_28E24(-0.1f, -0.05f);
    fn_1_1C9D4(&boat->recv, 0);
    fn_1_25658(&boat->mm.model, 1);
    fn_1_25620(&boat->mm.model, 0x4000);
    fn_1_259B4(&boat->mm.model, 4);
    fn_1_25740(&boat->mm.model, &boat->pos);
    fn_1_257D0(&boat->mm.model, &boat->rot);
    fn_1_259EC(&boat->mm.model, 1);
    fn_1_26FCC(&boat->mm, (u32 *)lbl_1_rodata_850, 2);
    fn_1_27090(&boat->mm, 0x820017, 0x40000001);
    fn_1_2677C(&boat->mm.model, 3.0f, 1);
    boat->unk3C = 0.0f;
    boat->unk40 = 2.0f + fn_1_28DEC(4.0f);
    marker = fn_1_185F0(0x2C);
    if (marker) {
        marker = fn_1_124B0(marker, 1, 60.000004f, 1);
    }
    boat->marker = marker;
    M752_SETSTATE(boat, lbl_1_data_C10);
    return boat;
}

M752_BOAT *fn_1_D8D4(M752_BOAT *boat, s16 del)
{
    if (boat) {
        boat->listener.vtbl = lbl_1_data_C1C;
        boat->recv.vtbl = lbl_1_data_C1C + 4;
        fn_1_1C8E8(&boat->recv, 0);
        fn_1_26EA4(&boat->mm, 0);
        fn_1_21264(&boat->listener, 0);
        if (del > 0) {
            fn_1_186F0(boat);
        }
    }
    return boat;
}

/* Runs the boat's state, then places it below its position and its marker below that. */
void fn_1_D960(M752_BOAT *boat)
{
    HuVecF pos;

    if (fn_1_184A8(&boat->state)) {
        M752_CALLPTMF1(boat->state, boat);
    }
    pos = boat->pos;
    pos.y -= 150.0f;
    fn_1_25740(&boat->mm.model, &pos);
    pos.y -= 50.0f;
    fn_1_12664(boat->marker, &pos);
    fn_1_257D0(&boat->mm.model, &boat->rot);
}

void fn_1_DA14(M752_BOAT *boat) { }

/* Drifts back and forth along z between -200 and 200, and along x between -100 and 100. */
void fn_1_DA18(M752_BOAT *boat)
{
    switch (boat->phaseZ) {
        case 0:
            boat->distZ += boat->velZ;
            if (boat->distZ >= 200.0f) {
                boat->distZ = 200.0f;
                boat->velZ = fn_1_28E24(-1.0f, -0.5f);
                fn_1_2677C(&boat->mm.model, 1.0f, 1);
                boat->phaseZ = 1;
            }
            break;
        case 1:
            boat->distZ += boat->velZ;
            if (boat->distZ <= -200.0f) {
                boat->distZ = -200.0f;
                boat->velZ = fn_1_28E24(1.0f, 2.0f);
                fn_1_2677C(&boat->mm.model, 3.0f, 1);
                boat->phaseZ = 0;
            }
            break;
    }
    switch (boat->phaseX) {
        case 0:
            boat->distX += boat->velX;
            if (boat->distX >= 100.0f) {
                boat->distX = 100.0f;
                boat->velX = fn_1_28E24(0.05f, 0.1f);
                boat->phaseX = 1;
            }
            break;
        case 1:
            boat->distX += boat->velX;
            if (boat->distX <= -100.0f) {
                boat->distX = -100.0f;
                boat->velX = fn_1_28E24(-0.1f, -0.05f);
                boat->phaseX = 0;
            }
            break;
    }
    boat->pos.x += boat->velX;
    boat->pos.z += boat->velZ;
    fn_1_25740(&boat->mm.model, &boat->pos);
}

void fn_1_DC6C(M752_BOAT *boat) { }

void fn_1_DC70(M752_BOAT *boat) { }

void fn_1_DC74(M752_BOAT *boat, M752_EVMSG *msg)
{
    switch (msg->p1) {
        case 0:
            break;
    }
}

void fn_1_DC88(M752_BOAT *boat) { }

float lbl_1_bss_B0;
float lbl_1_bss_B4;
HuVecF lbl_1_data_B98[2] = { { -500.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, 500.0f } };
HuVecF lbl_1_data_BB0[8] = { { -500.0f, 0.0f, -500.0f }, { -200.0f, 0.0f, -500.0f }, { 100.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, 500.0f }, { 100.0f, 0.0f, 500.0f }, { -200.0f, 0.0f, 500.0f }, { -500.0f, 0.0f, 500.0f } };

void fn_1_DC8C(void)
{
    lbl_1_bss_B0 = 0.27240694f;
    lbl_1_bss_B4 = 75.0f;
    lbl_1_data_B98[0].x = -500.0f;
    lbl_1_data_B98[0].z = -500.0f;
    lbl_1_data_B98[1].x = 400.0f;
    lbl_1_data_B98[1].z = 500.0f;
    lbl_1_data_BB0[0].x = -500.0f;
    lbl_1_data_BB0[0].z = -500.0f;
    lbl_1_data_BB0[1].x = -200.0f;
    lbl_1_data_BB0[1].z = -500.0f;
    lbl_1_data_BB0[2].x = 100.0f;
    lbl_1_data_BB0[2].z = -500.0f;
    lbl_1_data_BB0[3].x = 400.0f;
    lbl_1_data_BB0[3].z = -500.0f;
    lbl_1_data_BB0[4].x = 400.0f;
    lbl_1_data_BB0[4].z = 500.0f;
    lbl_1_data_BB0[5].x = 100.0f;
    lbl_1_data_BB0[5].z = 500.0f;
    lbl_1_data_BB0[6].x = -200.0f;
    lbl_1_data_BB0[6].z = 500.0f;
    lbl_1_data_BB0[7].x = -500.0f;
    lbl_1_data_BB0[7].z = 500.0f;
}


#ifdef __MWERKS__
asm void fn_1_DEA0(M752_EVRECV *recv, M752_EVMSG *msg)
{
    nofralloc
    subi r3, r3, 0x20
    b fn_1_DC74
}

asm M752_BOAT *fn_1_DEA8(M752_EVRECV *recv, s16 del)
{
    nofralloc
    subi r3, r3, 0x20
    b fn_1_D8D4
}
#else
void fn_1_DEA0(M752_EVRECV *recv, M752_EVMSG *msg)
{
    fn_1_DC74((M752_BOAT *)((u8 *)recv - 0x20), msg);
}

M752_BOAT *fn_1_DEA8(M752_EVRECV *recv, s16 del)
{
    return fn_1_D8D4((M752_BOAT *)((u8 *)recv - 0x20), del);
}
#endif

M752_PTMF lbl_1_data_C10 = { 0, -1, fn_1_DA18 };
void *lbl_1_data_C1C[9] = { NULL, NULL, fn_1_D8D4, fn_1_D960, NULL, NULL, fn_1_DEA8, fn_1_DEA0, fn_1_DC74 };
/* ==== File 13 (0xDEB0-0xE70C): a caller that picks the players (unused in this game) ==== */

ANIMDATA *fn_1_DEB0(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    return anim;
}

/* The caller (0x44; event 2): picks one player, or two from round 5 on, and cues the next call. */

extern void *lbl_1_data_D00[];
extern void *lbl_1_data_2C4[];
extern M752_PTMF lbl_1_data_CB8;
extern M752_PTMF lbl_1_data_CC4;
extern M752_PTMF lbl_1_data_CD0;
extern M752_PTMF lbl_1_data_CDC;
extern M752_PTMF lbl_1_data_CE8;
extern M752_PTMF lbl_1_data_CF4;

static const HuVecF lbl_1_rodata_8D8 = { 0.0f, 0.0f, 0.0f };

M752_CALLER *fn_1_DEF4(M752_CALLER *caller, HuVecF *pos)
{
    HuVecF unused;

    fn_1_21188(&caller->listener, 2);
    fn_1_2371C(&caller->hook);
    caller->listener.vtbl = lbl_1_data_2C4;
    caller->hook.vtbl = lbl_1_data_2C4 + 4;
    fn_1_1C8CC(&caller->recv);
    caller->listener.vtbl = lbl_1_data_D00;
    caller->hook.vtbl = lbl_1_data_D00 + 4;
    caller->recv.vtbl = lbl_1_data_D00 + 8;
    caller->pos = *pos;
    caller->wait = 0;
    fn_1_1C9D4(&caller->recv, 0);
    unused = lbl_1_rodata_8D8;
    M752_SETSTATE(caller, lbl_1_data_CB8);
    return caller;
}

M752_CALLER *fn_1_E020(M752_CALLER *caller, s16 del)
{
    if (caller) {
        caller->listener.vtbl = lbl_1_data_D00;
        caller->hook.vtbl = lbl_1_data_D00 + 4;
        caller->recv.vtbl = lbl_1_data_D00 + 8;
        fn_1_1C8E8(&caller->recv, 0);
        if (caller) {
            caller->listener.vtbl = lbl_1_data_2C4;
            caller->hook.vtbl = lbl_1_data_2C4 + 4;
            fn_1_23770(&caller->hook, 0);
            fn_1_21264(&caller->listener, 0);
        }
        if (del > 0) {
            fn_1_186F0(caller);
        }
    }
    return caller;
}

void fn_1_E0E0(M752_CALLER *caller)
{
    if (fn_1_184A8(&caller->state)) {
        M752_CALLPTMF1(caller->state, caller);
    }
}

void fn_1_E128(M752_CALLER *caller) { }

void fn_1_E12C(M752_CALLER *caller)
{
    u8 fire = 0;
    if (caller->wait > 0 && --caller->wait == 0) {
        fire = 1;
    }
    if (fire) {
        fn_1_1CCEC(0, 5, 0.0f);
        M752_SETSTATE(caller, lbl_1_data_CC4);
    }
}

void fn_1_E1E0(M752_CALLER *caller)
{
    M752_JUDGE *judge = lbl_1_bss_14;
    s32 first = fn_1_28D40() % 4;
    s32 step = fn_1_28D40() % 3 + 1;

    judge->unk84 = first;
    if (judge->unk70 >= 5) {
        judge->unk88 = (first + step) % 4;
    }
    judge->unk70++;
    fn_1_1CCEC(0, 6, 0.0f);
    M752_SETSTATE(caller, lbl_1_data_CD0);
}

void fn_1_E2E8(M752_CALLER *caller)
{
    M752_SETSTATE(caller, lbl_1_data_CDC);
}

void fn_1_E32C(M752_CALLER *caller)
{
    M752_SETSTATE(caller, lbl_1_data_CE8);
}

void fn_1_E370(M752_CALLER *caller, M752_EVMSG *msg)
{
    M752_JUDGE *judge = lbl_1_bss_14;

    switch (msg->p1) {
        case 3:
        case 4:
            caller->wait = fn_1_760(2.0f - 0.2f * judge->unk70);
            if (caller->wait <= fn_1_760(0.2f)) {
                caller->wait = fn_1_760(0.2f);
            }
            M752_SETSTATE(caller, lbl_1_data_CF4);
            break;
        case 8:
            break;
        case 10:
            break;
    }
}

void fn_1_E4DC(M752_CALLER *caller) { }

float lbl_1_bss_B8;
float lbl_1_bss_BC;
HuVecF lbl_1_data_C40[2] = { { -500.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, 500.0f } };
HuVecF lbl_1_data_C58[8] = { { -500.0f, 0.0f, -500.0f }, { -200.0f, 0.0f, -500.0f }, { 100.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, 500.0f }, { 100.0f, 0.0f, 500.0f }, { -200.0f, 0.0f, 500.0f }, { -500.0f, 0.0f, 500.0f } };

void fn_1_E4E0(void)
{
    lbl_1_bss_B8 = 0.27240694f;
    lbl_1_bss_BC = 75.0f;
    lbl_1_data_C40[0].x = -500.0f;
    lbl_1_data_C40[0].z = -500.0f;
    lbl_1_data_C40[1].x = 400.0f;
    lbl_1_data_C40[1].z = 500.0f;
    lbl_1_data_C58[0].x = -500.0f;
    lbl_1_data_C58[0].z = -500.0f;
    lbl_1_data_C58[1].x = -200.0f;
    lbl_1_data_C58[1].z = -500.0f;
    lbl_1_data_C58[2].x = 100.0f;
    lbl_1_data_C58[2].z = -500.0f;
    lbl_1_data_C58[3].x = 400.0f;
    lbl_1_data_C58[3].z = -500.0f;
    lbl_1_data_C58[4].x = 400.0f;
    lbl_1_data_C58[4].z = 500.0f;
    lbl_1_data_C58[5].x = 100.0f;
    lbl_1_data_C58[5].z = 500.0f;
    lbl_1_data_C58[6].x = -200.0f;
    lbl_1_data_C58[6].z = 500.0f;
    lbl_1_data_C58[7].x = -500.0f;
    lbl_1_data_C58[7].z = 500.0f;
}


#ifdef __MWERKS__
asm M752_CALLER *fn_1_E6F4(M752_HOOKOBJ *hook, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_E020
}

asm void fn_1_E6FC(M752_EVRECV *recv, M752_EVMSG *msg)
{
    nofralloc
    subi r3, r3, 0x18
    b fn_1_E370
}

asm M752_CALLER *fn_1_E704(M752_EVRECV *recv, s16 del)
{
    nofralloc
    subi r3, r3, 0x18
    b fn_1_E020
}
#else
M752_CALLER *fn_1_E6F4(M752_HOOKOBJ *hook, s16 del)
{
    return fn_1_E020((M752_CALLER *)((u8 *)hook - 0x10), del);
}

void fn_1_E6FC(M752_EVRECV *recv, M752_EVMSG *msg)
{
    fn_1_E370((M752_CALLER *)((u8 *)recv - 0x18), msg);
}

M752_CALLER *fn_1_E704(M752_EVRECV *recv, s16 del)
{
    return fn_1_E020((M752_CALLER *)((u8 *)recv - 0x18), del);
}
#endif

M752_PTMF lbl_1_data_CB8 = { 0, -1, fn_1_E128 };
M752_PTMF lbl_1_data_CC4 = { 0, -1, fn_1_E1E0 };
M752_PTMF lbl_1_data_CD0 = { 0, -1, fn_1_E128 };
M752_PTMF lbl_1_data_CDC = { 0, -1, fn_1_E128 };
M752_PTMF lbl_1_data_CE8 = { 0, -1, fn_1_E128 };
M752_PTMF lbl_1_data_CF4 = { 0, -1, fn_1_E12C };
void *lbl_1_data_D00[14] = { NULL, NULL, fn_1_E020, fn_1_E0E0, NULL, NULL, fn_1_E6F4, NULL, NULL, NULL, fn_1_E704, fn_1_E6FC, fn_1_E370, NULL };
/* ==== File 14 (0xE70C-0xED20): a pair of sprite spots (unused in this game) ==== */

ANIMDATA *fn_1_E70C(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    return anim;
}


/* Two spots with four sprite animations (0x70; event 2). */

extern void *lbl_1_data_DBC[];
extern float lbl_1_bss_C4;
extern M752_PTMF lbl_1_data_DB0;

static const u32 lbl_1_rodata_938[4] = { 0x820018, 0x820019, 0x82001A, 0x82001B };

M752_SPOTS *fn_1_E750(M752_SPOTS *spots)
{
    s32 i;

    fn_1_21188(&spots->listener, 2);
    fn_1_2371C(&spots->hook);
    spots->listener.vtbl = lbl_1_data_2C4;
    spots->hook.vtbl = lbl_1_data_2C4 + 4;
    fn_1_1C8CC(&spots->recv);
    spots->listener.vtbl = lbl_1_data_DBC;
    spots->hook.vtbl = lbl_1_data_DBC + 4;
    spots->recv.vtbl = lbl_1_data_DBC + 8;
    spots->unk1C = 0.0f;
    fn_1_1C9D4(&spots->recv, 0);
    for (i = 0; i < 4; i++) {
        spots->anims[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_rodata_938[i], 0x10000000, 2));
    }
    for (i = 0; i < 2; i++) {
        float z = -100.0f + i * 200.0f;
        double y = 400.0;
        spots->spots[i].pos.x = 0.0f;
        spots->spots[i].pos.y = y;
        spots->spots[i].pos.z = z;
        spots->spots[i].rot.x = 0.0f;
        spots->spots[i].rot.y = 0.0f;
        spots->spots[i].rot.z = 0.0f;
    }
    M752_SETSTATE(spots, lbl_1_data_DB0);
    return spots;
}

M752_SPOTS *fn_1_E9A8(M752_SPOTS *spots, s16 del)
{
    if (spots) {
        spots->listener.vtbl = lbl_1_data_DBC;
        spots->hook.vtbl = lbl_1_data_DBC + 4;
        spots->recv.vtbl = lbl_1_data_DBC + 8;
        fn_1_1C8E8(&spots->recv, 0);
        if (spots) {
            spots->listener.vtbl = lbl_1_data_2C4;
            spots->hook.vtbl = lbl_1_data_2C4 + 4;
            fn_1_23770(&spots->hook, 0);
            fn_1_21264(&spots->listener, 0);
        }
        if (del > 0) {
            fn_1_186F0(spots);
        }
    }
    return spots;
}

void fn_1_EA68(M752_SPOTS *spots)
{
    if (fn_1_184A8(&spots->state)) {
        M752_CALLPTMF1(spots->state, spots);
    }
}

void fn_1_EAB0(M752_SPOTS *spots) { }

void fn_1_EAB4(M752_SPOTS *spots) { }

void fn_1_EAB8(M752_SPOTS *spots, M752_EVMSG *msg)
{
    switch (msg->p1) {
        case 0:
            break;
        case 3:
            spots->unk1C = lbl_1_bss_C4;
            break;
    }
}

void fn_1_EAE8(M752_SPOTS *spots) { }

float lbl_1_bss_C0;
float lbl_1_bss_C4;
HuVecF lbl_1_data_D38[2] = { { -500.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, 500.0f } };
HuVecF lbl_1_data_D50[8] = { { -500.0f, 0.0f, -500.0f }, { -200.0f, 0.0f, -500.0f }, { 100.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, 500.0f }, { 100.0f, 0.0f, 500.0f }, { -200.0f, 0.0f, 500.0f }, { -500.0f, 0.0f, 500.0f } };

void fn_1_EAEC(void)
{
    lbl_1_bss_C0 = 0.27240694f;
    lbl_1_bss_C4 = 75.0f;
    lbl_1_data_D38[0].x = -500.0f;
    lbl_1_data_D38[0].z = -500.0f;
    lbl_1_data_D38[1].x = 400.0f;
    lbl_1_data_D38[1].z = 500.0f;
    lbl_1_data_D50[0].x = -500.0f;
    lbl_1_data_D50[0].z = -500.0f;
    lbl_1_data_D50[1].x = -200.0f;
    lbl_1_data_D50[1].z = -500.0f;
    lbl_1_data_D50[2].x = 100.0f;
    lbl_1_data_D50[2].z = -500.0f;
    lbl_1_data_D50[3].x = 400.0f;
    lbl_1_data_D50[3].z = -500.0f;
    lbl_1_data_D50[4].x = 400.0f;
    lbl_1_data_D50[4].z = 500.0f;
    lbl_1_data_D50[5].x = 100.0f;
    lbl_1_data_D50[5].z = 500.0f;
    lbl_1_data_D50[6].x = -200.0f;
    lbl_1_data_D50[6].z = 500.0f;
    lbl_1_data_D50[7].x = -500.0f;
    lbl_1_data_D50[7].z = 500.0f;
}


#ifdef __MWERKS__
asm void fn_1_ED00(M752_HOOKOBJ *hook)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_EAE8
}

asm M752_SPOTS *fn_1_ED08(M752_HOOKOBJ *hook, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_E9A8
}

asm void fn_1_ED10(M752_EVRECV *recv, M752_EVMSG *msg)
{
    nofralloc
    subi r3, r3, 0x18
    b fn_1_EAB8
}

asm M752_SPOTS *fn_1_ED18(M752_EVRECV *recv, s16 del)
{
    nofralloc
    subi r3, r3, 0x18
    b fn_1_E9A8
}
#else
void fn_1_ED00(M752_HOOKOBJ *hook)
{
    fn_1_EAE8((M752_SPOTS *)((u8 *)hook - 0x10));
}

M752_SPOTS *fn_1_ED08(M752_HOOKOBJ *hook, s16 del)
{
    return fn_1_E9A8((M752_SPOTS *)((u8 *)hook - 0x10), del);
}

void fn_1_ED10(M752_EVRECV *recv, M752_EVMSG *msg)
{
    fn_1_EAB8((M752_SPOTS *)((u8 *)recv - 0x18), msg);
}

M752_SPOTS *fn_1_ED18(M752_EVRECV *recv, s16 del)
{
    return fn_1_E9A8((M752_SPOTS *)((u8 *)recv - 0x18), del);
}
#endif

M752_PTMF lbl_1_data_DB0 = { 0, -1, fn_1_EAB0 };
void *lbl_1_data_DBC[15] = { NULL, NULL, fn_1_E9A8, fn_1_EA68, NULL, NULL, fn_1_ED08, fn_1_ED00, NULL, NULL, fn_1_ED18, fn_1_ED10, fn_1_EAE8, fn_1_EAB8, NULL };
/* ==== File 15 (0xED20-0x13220): the water effects: splashes, surfaces, ripples and markers ==== */

/* An object that loads the camera matrix when drawn (0x18; event 7). */

extern void *lbl_1_data_EE4[];

M752_MTXOBJ *fn_1_ED20(M752_MTXOBJ *obj)
{
    fn_1_21188(&obj->listener, 7);
    fn_1_2371C(&obj->hook);
    obj->listener.vtbl = lbl_1_data_2C4;
    obj->hook.vtbl = lbl_1_data_2C4 + 4;
    obj->listener.vtbl = lbl_1_data_EE4;
    obj->hook.vtbl = lbl_1_data_EE4 + 4;
    return obj;
}

M752_MTXOBJ *fn_1_EDA4(M752_MTXOBJ *obj, s16 del)
{
    if (obj) {
        obj->listener.vtbl = lbl_1_data_EE4;
        obj->hook.vtbl = lbl_1_data_EE4 + 4;
        if (obj) {
            obj->listener.vtbl = lbl_1_data_2C4;
            obj->hook.vtbl = lbl_1_data_2C4 + 4;
            fn_1_23770(&obj->hook, 0);
            fn_1_21264(&obj->listener, 0);
        }
        if (del > 0) {
            fn_1_186F0(obj);
        }
    }
    return obj;
}

void fn_1_EE48(M752_MTXOBJ *obj) { }

void fn_1_EE4C(M752_MTXOBJ *obj, Mtx mtx)
{
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
}

/* A splash (0x30): a particle model of up to 24 drops that fly up from pos and fade. */

extern float lbl_1_bss_C8;

void fn_1_F434(M752_SPLASH *splash, Mtx mtx);

void fn_1_EE78(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M752_SPLASH *splash = particle->work;
    fn_1_F434(splash, mtx);
}

M752_SPLASH *fn_1_EEBC(M752_SPLASH *splash, s32 unused, HuVecF *size, s32 fade)
{
    HU3D_MODELID id;

    splash->active = 0;
    splash->stop = 0;
    splash->strength = 0.0f;
    splash->fade = fade;
    splash->size = *size;
    splash->anim = ((ANIMDATA **)lbl_1_bss_20->anims.data)[0];
    id = Hu3DParticleCreate(splash->anim, 24);
    splash->particle = Hu3DData[id].hookData;
    splash->particle->work = splash;
    Hu3DParticleHookSet(id, fn_1_EE78);
    Hu3DParticleColSet(id, 0xE0, 0xFF, 0xFF);
    Hu3DParticleTPLvlSet(id, 0.0f);
    Hu3DParticleBlendModeSet(id, 0);
    Hu3DParticleHookSet(id, fn_1_EE78);
    Hu3DModelLayerSet(id, 6);
    Hu3DModelCameraSet(id, 1);
    Hu3DModelPosSet(id, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(id, 0.0f, 0.0f, 0.0f);
    splash->pos.x = 0.0f;
    splash->pos.y = 0.0f;
    splash->pos.z = 0.0f;
    splash->size.x = 0.0f;
    splash->size.y = 0.0f;
    splash->size.z = 0.0f;
    splash->id = id;
    return splash;
}

M752_SPLASH *fn_1_F0E8(M752_SPLASH *splash, s16 del)
{
    if (splash) {
        splash->particle->work = NULL;
        Hu3DModelKill(splash->id);
        if (del > 0) {
            fn_1_186F0(splash);
        }
    }
    return splash;
}

/* Starts one drop: up and out from pos, at a random angle and size. */
static inline void M752_SplashDrop(M752_SPLASH *splash, HU3D_PARTICLE_DATA *data)
{
    s32 unused;

    data->time = 0;
    data->parManId = splash->fade + fn_1_28E24(0.0f, splash->fade);
    data->vel.x = (1.0 / 60.0) * fn_1_28E24(100.0f * -splash->size.x, 100.0f * splash->size.x);
    data->vel.y = (1.0 / 60.0) * (fn_1_28DEC(100.0f * splash->size.y) + 100.0f * splash->size.y);
    data->vel.z = -2.5f;
    data->accel.x = 200.0f * splash->strength;
    data->pos.x = splash->pos.x;
    data->pos.y = splash->pos.y;
    data->pos.z = splash->pos.z;
    data->pos.x += 100.0f * fn_1_28E24(-1.0f, 1.0f);
    data->pos.z += 100.0f * fn_1_28E24(-1.0f, 1.0f);
    data->scale = 100.0f * (0.2f + fn_1_28DEC(0.2f));
    data->zRot = 0.017453292f * fn_1_28DEC(360.0f);
    unused = fn_1_28D40();
    data->color.a = 0;
}

void fn_1_F148(M752_SPLASH *splash, HU3D_PARTICLE_DATA *data)
{
    M752_SplashDrop(splash, data);
}

/* Moves the drops: each fades in at twice its speed up to its alpha, then out, and falls. */
void fn_1_F434(M752_SPLASH *splash, Mtx mtx)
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
            if (splash->stop) {
                continue;
            }
            M752_SplashDrop(splash, data);
        }
        alpha = data->color.a;
        if (data->time == 0) {
            alpha += data->parManId * 2;
            if (alpha > data->accel.x) {
                alpha = data->accel.x;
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
        data->vel.y -= lbl_1_bss_C8;
        dy = 0.5f * (velY + data->vel.y);
        data->zRot += 0.008726646f;
        data->scale += 3.0f;
        data->pos.x += data->vel.x;
        data->pos.y += dy;
        data->pos.z += data->vel.z;
        done = 0;
    }
    if (done == 1) {
        splash->stop = 1;
        Hu3DModelAttrSet(splash->id, HU3D_ATTR_DISPOFF);
    }
}

/* Splashes again at pos with the given strength. */
void fn_1_F8FC(M752_SPLASH *splash, HuVecF *pos, float strength)
{
    splash->pos.x = pos->x;
    splash->pos.y = pos->y;
    splash->pos.z = pos->z;
    splash->active = 1;
    splash->stop = 0;
    splash->strength = strength;
    Hu3DModelAttrReset(splash->id, HU3D_ATTR_DISPOFF);
}

/* Starts every drop at once at pos, with the given spread and fade. */
void fn_1_F970(M752_SPLASH *splash, HuVecF *pos, HuVecF *size, s32 fade)
{
    HU3D_PARTICLE *particle = splash->particle;
    HU3D_PARTICLE_DATA *data = particle->data;
    s32 i;

    splash->active = 1;
    splash->stop = 0;
    splash->pos.x = pos->x;
    splash->pos.y = pos->y;
    splash->pos.z = pos->z;
    splash->size.x = size->x;
    splash->size.y = size->y;
    splash->size.z = size->z;
    splash->fade = fade;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        M752_SplashDrop(splash, data);
        data->color.a = fn_1_28D40();
    }
}

void fn_1_FD00(M752_SPLASH *splash)
{
    splash->stop = 1;
}

void fn_1_FD0C(M752_SPLASH *splash, s32 camBit)
{
    Hu3DModelCameraSet(splash->id, camBit);
}

/* A fountain or a lane's surface foam (0x48; event 7): a particle model of drops thrown up from pos. */


extern void *lbl_1_data_ED4[];
extern void *lbl_1_data_EC4[];

void fn_1_1020C(M752_FOUNTAIN *obj, Mtx mtx);
void fn_1_105A8(M752_FOUNTAIN *obj, HuVecF *pos);
void fn_1_10D3C(M752_SURFACE *obj, Mtx mtx);
void fn_1_11118(M752_SURFACE *obj, HuVecF *pos);

void fn_1_FD48(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M752_FOUNTAIN *obj = particle->work;
    fn_1_1020C(obj, mtx);
}

M752_FOUNTAIN *fn_1_FD8C(M752_FOUNTAIN *obj, s32 kind, HuVecF *pos, HuVecF *size, HuVecF *rot)
{
    HU3D_MODELID id;
    s32 num;

    fn_1_21188(&obj->listener, 7);
    obj->listener.vtbl = lbl_1_data_ED4;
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
    obj->anim = ((ANIMDATA **)lbl_1_bss_20->anims.data)[0];
    id = Hu3DParticleCreate(obj->anim, num);
    obj->id = id;
    obj->particle = Hu3DData[id].hookData;
    obj->particle->work = obj;
    Hu3DParticleHookSet(id, fn_1_FD48);
    Hu3DParticleColSet(id, 0xE0, 0xFF, 0xFF);
    Hu3DParticleTPLvlSet(id, 0.0f);
    Hu3DParticleBlendModeSet(id, 0);
    Hu3DParticleHookSet(id, fn_1_FD48);
    Hu3DModelLayerSet(id, 6);
    Hu3DModelCameraSet(id, 1);
    Hu3DModelPosSetV(id, &obj->pos);
    Hu3DModelRotSetV(id, &obj->rot);
    obj->active = 1;
    obj->stop = 0;
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    obj->rot.x = rot->x;
    obj->rot.y = rot->y;
    obj->rot.z = rot->z;
    fn_1_105A8(obj, pos);
    return obj;
}

M752_FOUNTAIN *fn_1_FFA0(M752_FOUNTAIN *obj, s16 del)
{
    if (obj) {
        obj->listener.vtbl = lbl_1_data_ED4;
        obj->particle->work = NULL;
        Hu3DModelKill(obj->id);
        fn_1_21264(&obj->listener, 0);
        if (del > 0) {
            fn_1_186F0(obj);
        }
    }
    return obj;
}

void fn_1_10018(M752_FOUNTAIN *obj) { }

/* Starts one drop of foam: up, and out from the middle at 30 to 150 degrees. */
static inline void M752_FountainDrop(M752_FOUNTAIN *obj, HU3D_PARTICLE_DATA *data)
{
    float dist;
    float angle;
    s32 unused;

    data->time = 0;
    data->parManId = (fn_1_28D40() & 0xF) + 10;
    data->vel.x = 0.0f;
    data->vel.y = (1.0 / 60.0) * (150.0f + fn_1_28DEC(200.0f));
    data->vel.z = (1.0 / 60.0) * fn_1_28DEC(100.0f);
    dist = 100.0f * obj->size.z;
    angle = M_PI * (30.0f + fn_1_28DEC(120.0f)) / 180.0;
    data->pos.x = dist * cos(angle);
    data->pos.y = 0.0f;
    data->pos.z = dist * sin(angle);
    data->scale = 0.5f * obj->size.z * (100.0f * (0.4f + fn_1_28DEC(0.2f)));
    data->zRot = 0.017453292f * fn_1_28DEC(360.0f);
    unused = fn_1_28D40();
    data->color.a = 0;
}

void fn_1_1001C(M752_FOUNTAIN *obj, HU3D_PARTICLE_DATA *data)
{
    M752_FountainDrop(obj, data);
}

void fn_1_1020C(M752_FOUNTAIN *obj, Mtx mtx)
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
            M752_FountainDrop(obj, data);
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
        data->vel.y -= lbl_1_bss_C8;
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

/* Starts every drop at once at pos. */
void fn_1_105A8(M752_FOUNTAIN *obj, HuVecF *pos)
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
        M752_FountainDrop(obj, data);
        data->color.a = fn_1_28D40();
    }
}

void fn_1_107FC(M752_FOUNTAIN *obj)
{
    obj->stop = 1;
}

void fn_1_10808(M752_FOUNTAIN *obj, s32 camBit)
{
    Hu3DModelCameraSet(obj->id, camBit);
}

void fn_1_10844(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M752_SURFACE *obj = particle->work;
    fn_1_10D3C(obj, mtx);
}

M752_SURFACE *fn_1_10888(M752_SURFACE *obj, HuVecF *pos, HuVecF *size, HuVecF *rot)
{
    HU3D_MODELID id;
    s32 num;

    fn_1_21188(&obj->listener, 7);
    obj->listener.vtbl = lbl_1_data_EC4;
    obj->pos = *pos;
    obj->rot = *rot;
    obj->size = *size;
    obj->active = 0;
    obj->stop = 0;
    num = 32.0f * obj->size.z;
    if (num > 64) {
        num = 64;
    }
    obj->anim = ((ANIMDATA **)lbl_1_bss_20->anims.data)[0];
    id = Hu3DParticleCreate(obj->anim, num);
    obj->particle = Hu3DData[id].hookData;
    obj->particle->work = obj;
    obj->id = id;
    Hu3DParticleHookSet(id, fn_1_10844);
    Hu3DParticleColSet(id, 0xE0, 0xFF, 0xFF);
    Hu3DParticleTPLvlSet(id, 0.0f);
    Hu3DParticleBlendModeSet(id, 0);
    Hu3DParticleHookSet(id, fn_1_10844);
    Hu3DModelLayerSet(id, 6);
    Hu3DModelCameraSet(id, 1);
    Hu3DModelPosSetV(id, &obj->pos);
    Hu3DModelRotSetV(id, &obj->rot);
    obj->active = 1;
    obj->stop = 0;
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    obj->rot.x = rot->x;
    obj->rot.y = rot->y;
    obj->rot.z = rot->z;
    fn_1_11118(obj, pos);
    return obj;
}

M752_SURFACE *fn_1_10A90(M752_SURFACE *obj, s16 del)
{
    if (obj) {
        obj->listener.vtbl = lbl_1_data_EC4;
        obj->particle->work = NULL;
        Hu3DModelKill(obj->id);
        fn_1_21264(&obj->listener, 0);
        if (del > 0) {
            fn_1_186F0(obj);
        }
    }
    return obj;
}

void fn_1_10B08(M752_SURFACE *obj) { }

/* Starts one drop of the surface foam: anywhere along x, out at 25 to 35 degrees. */
static inline void M752_SurfaceDrop(M752_SURFACE *obj, HU3D_PARTICLE_DATA *data)
{
    float dist;
    float angle;
    float x;
    float unusedf;
    s32 unused;

    data->time = 0;
    data->parManId = (fn_1_28D40() & 0xF) + 10;
    data->vel.x = 0.0f;
    data->vel.y = (1.0 / 60.0) * (150.0f + fn_1_28DEC(200.0f));
    data->vel.z = (1.0 / 60.0) * fn_1_28DEC(100.0f);
    dist = 100.0f * obj->size.z;
    angle = M_PI * (25.0f + fn_1_28DEC(10.0f)) / 180.0;
    x = fn_1_28E24(-200.0f, 200.0f);
    unusedf = fn_1_28E24(-10.0f, 10.0f);
    data->pos.x = x;
    data->pos.y = 0.0f;
    data->pos.z = dist * sin(angle);
    data->scale = 0.5f * obj->size.z * (100.0f * (0.4f + fn_1_28DEC(0.2f)));
    data->zRot = 0.017453292f * fn_1_28DEC(360.0f);
    unused = fn_1_28D40();
    data->color.a = 0;
}

void fn_1_10B0C(M752_SURFACE *obj, HU3D_PARTICLE_DATA *data)
{
    M752_SurfaceDrop(obj, data);
}

void fn_1_10D3C(M752_SURFACE *obj, Mtx mtx)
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
            M752_SurfaceDrop(obj, data);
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
        data->vel.y -= lbl_1_bss_C8;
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

/* Starts every drop at once at pos. */
void fn_1_11118(M752_SURFACE *obj, HuVecF *pos)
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
        M752_SurfaceDrop(obj, data);
        data->color.a = fn_1_28D40();
    }
}

void fn_1_113AC(M752_SURFACE *obj)
{
    obj->stop = 1;
}
/* A ripple (0x48; event 7): a ring texture on the water that grows and fades over a second. */

extern void *lbl_1_data_EB4[];

void fn_1_11690(M752_RIPPLE *ripple, Mtx mtx);

void fn_1_113B8(HU3D_MODEL *model, Mtx mtx)
{
    fn_1_11690(model->hookData, mtx);
}

M752_RIPPLE *fn_1_113F0(M752_RIPPLE *ripple, s32 unused)
{
    fn_1_21188(&ripple->listener, 7);
    fn_1_25258(&ripple->model, (HU3D_MODEL_HOOK)fn_1_113B8);
    ripple->listener.vtbl = lbl_1_data_EB4;
    ripple->active = 0;
    ripple->time = 0.0f;
    ripple->size = 0.0f;
    ripple->anim = ((ANIMDATA **)lbl_1_bss_20->anims.data)[1];
    ripple->scale.x = 1.0f;
    ripple->scale.y = 1.0f;
    ripple->scale.z = 1.0f;
    fn_1_25B60(&ripple->model, ripple);
    fn_1_259B4(&ripple->model, 2);
    fn_1_259EC(&ripple->model, 1);
    return ripple;
}

M752_RIPPLE *fn_1_114F4(M752_RIPPLE *ripple, s16 del)
{
    if (ripple) {
        ripple->listener.vtbl = lbl_1_data_EB4;
        if (&ripple->model && &ripple->model) {
            fn_1_255D8(&ripple->model, -1);
        }
        fn_1_21264(&ripple->listener, 0);
        if (del > 0) {
            fn_1_186F0(ripple);
        }
    }
    return ripple;
}

/* Starts the ripple 20 below pos. */
void fn_1_1157C(M752_RIPPLE *ripple, HuVecF *pos, HuVecF *rot, float size, HuVecF *scale)
{
    ripple->pos.x = pos->x;
    ripple->pos.y = pos->y;
    ripple->pos.z = pos->z;
    ripple->pos.y -= 20.0f;
    ripple->rot.x = rot->x;
    ripple->rot.y = rot->y;
    ripple->rot.z = rot->z;
    ripple->size = size;
    ripple->time = 0.0f;
    ripple->active = 1;
    ripple->scale.x = scale->x;
    ripple->scale.y = scale->y;
    ripple->scale.z = scale->z;
}

void fn_1_115FC(M752_RIPPLE *ripple, s32 camBit)
{
    fn_1_259EC(&ripple->model, camBit);
}

void fn_1_11634(M752_RIPPLE *ripple)
{
    if (ripple->active) {
        ripple->time += 1.0 / 60.0;
        if (ripple->time >= 1.0f) {
            ripple->time = 0.0f;
            ripple->active = 0;
        }
    }
}

static const GXColor lbl_1_rodata_A2C = { 0xE0, 0xFF, 0xFF, 0x00 };

void fn_1_11690(M752_RIPPLE *ripple, Mtx mtx)
{
    Mtx rot;
    Mtx scale;
    Mtx trans;
    GXColor color;
    float alpha;
    float s;
    float x;
    float z;

    if (!ripple->active) {
        return;
    }
    alpha = 200.0f * (1.0f - ripple->time) * ripple->size;
    if (alpha <= 0.0f) {
        return;
    }
    PSMTXTrans(trans, ripple->pos.x, ripple->pos.y, ripple->pos.z);
    s = 1.0f + 1.5f * ripple->time;
    PSMTXScale(scale, s, 1.0f, s);
    PSMTXRotRad(rot, 'y', 0.017453292f * ripple->rot.y);
    PSMTXConcat(mtx, trans, trans);
    PSMTXConcat(trans, rot, rot);
    PSMTXConcat(rot, scale, scale);
    GXLoadPosMtxImm(scale, GX_PNMTX0);
    HuSprTexLoad(ripple->anim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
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
    color = lbl_1_rodata_A2C;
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
    z = -80.0f * ripple->scale.z;
    x = -80.0f * ripple->scale.x;
    GXPosition3f32(x, 0.0f, z);
    GXTexCoord2f32(0.0f, 0.0f);
    z = -80.0f * ripple->scale.z;
    x = 80.0f * ripple->scale.x;
    GXPosition3f32(x, 0.0f, z);
    GXTexCoord2f32(1.0f, 0.0f);
    z = 80.0f * ripple->scale.z;
    x = 80.0f * ripple->scale.x;
    GXPosition3f32(x, 0.0f, z);
    GXTexCoord2f32(1.0f, 1.0f);
    z = 80.0f * ripple->scale.z;
    x = -80.0f * ripple->scale.x;
    GXPosition3f32(x, 0.0f, z);
    GXTexCoord2f32(0.0f, 1.0f);
}

/* Rings (0x4C; event 7): three rings that keep spreading out from pos and fading. */

extern void *lbl_1_data_EA4[];

void fn_1_11FBC(M752_RINGS *rings, Mtx mtx);

void fn_1_11C38(HU3D_MODEL *model, Mtx mtx)
{
    fn_1_11FBC(model->hookData, mtx);
}

M752_RINGS *fn_1_11C70(M752_RINGS *rings, s32 kind, HuVecF *pos, HuVecF *rot, HuVecF *scale)
{
    s32 i;

    fn_1_21188(&rings->listener, 7);
    fn_1_25258(&rings->model, (HU3D_MODEL_HOOK)fn_1_11C38);
    rings->listener.vtbl = lbl_1_data_EA4;
    rings->pos = *pos;
    rings->rot = *rot;
    rings->scale = *scale;
    rings->kind = kind;
    rings->anim = ((ANIMDATA **)lbl_1_bss_20->anims.data)[1];
    fn_1_25B60(&rings->model, rings);
    fn_1_259B4(&rings->model, 2);
    fn_1_259EC(&rings->model, 1);
    for (i = 0; i < 3; i++) {
        rings->phase[i] = 0.33333334f * i;
    }
    return rings;
}

M752_RINGS *fn_1_11DD0(M752_RINGS *rings, s16 del)
{
    if (rings) {
        rings->listener.vtbl = lbl_1_data_EA4;
        if (&rings->model && &rings->model) {
            fn_1_255D8(&rings->model, -1);
        }
        fn_1_21264(&rings->listener, 0);
        if (del > 0) {
            fn_1_186F0(rings);
        }
    }
    return rings;
}

void fn_1_11E58(M752_RINGS *rings)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        rings->phase[i] += 1.0 / 120.0;
        if (rings->phase[i] > 1.0f) {
            rings->phase[i] -= 1.0f;
        }
    }
}

void fn_1_11EE4(M752_RINGS *rings)
{
    Hu3DModelAttrReset(rings->model.id, HU3D_ATTR_DISPOFF);
}

void fn_1_11F50(M752_RINGS *rings)
{
    Hu3DModelAttrSet(rings->model.id, HU3D_ATTR_DISPOFF);
}

static const GXColor lbl_1_rodata_A48 = { 0xE0, 0xFF, 0xFF, 0x00 };

void fn_1_11FBC(M752_RINGS *rings, Mtx mtx)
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
        half = 100.0f * (1.5f * (rings->phase[i] * rings->scale.x));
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

/* A marker (0x2C; event 7): a dark square shadow drawn on the water under something. */

extern void *lbl_1_data_E94[];

void fn_1_12758(M752_MARKER *marker, Mtx mtx);

void fn_1_12478(HU3D_MODEL *model, Mtx mtx)
{
    fn_1_12758(model->hookData, mtx);
}

M752_MARKER *fn_1_124B0(M752_MARKER *marker, s32 camBit, float size, s32 layer)
{
    fn_1_21188(&marker->listener, 7);
    fn_1_25258(&marker->model, (HU3D_MODEL_HOOK)fn_1_12478);
    marker->listener.vtbl = lbl_1_data_E94;
    marker->size = size;
    marker->alpha = 1.0f;
    marker->anim = ((ANIMDATA **)lbl_1_bss_20->anims.data)[2];
    fn_1_25658(&marker->model, 1);
    fn_1_25620(&marker->model, 0x4000);
    fn_1_25620(&marker->model, 1);
    marker->pos.x = 0.0f;
    marker->pos.y = 0.0f;
    marker->pos.z = 0.0f;
    fn_1_25B60(&marker->model, marker);
    fn_1_259B4(&marker->model, layer);
    fn_1_259EC(&marker->model, camBit);
    return marker;
}

M752_MARKER *fn_1_125DC(M752_MARKER *marker, s16 del)
{
    if (marker) {
        marker->listener.vtbl = lbl_1_data_E94;
        if (&marker->model && &marker->model) {
            fn_1_255D8(&marker->model, -1);
        }
        fn_1_21264(&marker->listener, 0);
        if (del > 0) {
            fn_1_186F0(marker);
        }
    }
    return marker;
}

void fn_1_12664(M752_MARKER *marker, HuVecF *pos)
{
    marker->pos.x = pos->x;
    marker->pos.y = pos->y;
    marker->pos.z = pos->z;
}

void fn_1_12680(M752_MARKER *marker, s32 camBit)
{
    fn_1_259EC(&marker->model, camBit);
}

void fn_1_126B8(M752_MARKER *marker, float alpha)
{
    marker->alpha = alpha;
}

void fn_1_126C0(M752_MARKER *marker, s32 layer)
{
    fn_1_259B4(&marker->model, layer);
}

void fn_1_126F8(M752_MARKER *marker) { }

/* Hides the marker when hide is 1, or shows it. */
void fn_1_126FC(M752_MARKER *marker, u8 hide)
{
    if (hide == 1) {
        fn_1_25658(&marker->model, 1);
    }
    else {
        fn_1_25620(&marker->model, 1);
    }
}

void fn_1_12750(M752_MARKER *marker, float size)
{
    marker->size = size;
}

static const GXColor lbl_1_rodata_A50 = { 0x00, 0x00, 0x40, 0xC8 };

void fn_1_12758(M752_MARKER *marker, Mtx mtx)
{
    Mtx m;
    GXColor color;
    float size;

    PSMTXTrans(m, marker->pos.x, marker->pos.y, marker->pos.z);
    PSMTXConcat(mtx, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    HuSprTexLoad(marker->anim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR_NULL, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    color = lbl_1_rodata_A50;
    color.a = color.a * marker->alpha;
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
    size = marker->size;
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

/* A lane's mark (0x28; event 7): a flat square drawn at pos. */

extern void *lbl_1_data_E70[];

M752_MARK *fn_1_12B40(M752_MARK *mark, HuVecF *pos)
{
    fn_1_21188(&mark->listener, 7);
    fn_1_2371C(&mark->hook);
    mark->listener.vtbl = lbl_1_data_2C4;
    mark->hook.vtbl = lbl_1_data_2C4 + 4;
    mark->listener.vtbl = lbl_1_data_E70;
    mark->hook.vtbl = lbl_1_data_E70 + 4;
    mark->pos = *pos;
    mark->anim = ((ANIMDATA **)lbl_1_bss_20->anims.data)[3];
    fn_1_259B4(&mark->hook.model, 1);
    return mark;
}

M752_MARK *fn_1_12C18(M752_MARK *mark, s16 del)
{
    if (mark) {
        mark->listener.vtbl = lbl_1_data_E70;
        mark->hook.vtbl = lbl_1_data_E70 + 4;
        if (mark) {
            mark->listener.vtbl = lbl_1_data_2C4;
            mark->hook.vtbl = lbl_1_data_2C4 + 4;
            fn_1_23770(&mark->hook, 0);
            fn_1_21264(&mark->listener, 0);
        }
        if (del > 0) {
            fn_1_186F0(mark);
        }
    }
    return mark;
}

void fn_1_12CBC(M752_MARK *mark) { }

static const GXColor lbl_1_rodata_A60 = { 0x00, 0x00, 0x40, 0x40 };

void fn_1_12CC0(M752_MARK *mark, Mtx mtx)
{
    Mtx trans;
    Mtx m;
    GXColor color;

    PSMTXTrans(trans, mark->pos.x, mark->pos.y, mark->pos.z);
    PSMTXRotRad(m, 'z', 0.0f);
    PSMTXConcat(trans, m, m);
    PSMTXConcat(mtx, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    HuSprTexLoad(mark->anim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR_NULL, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    color = lbl_1_rodata_A60;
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
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-150.0f, 0.0f, -200.0f);
    GXPosition3f32(150.0f, 0.0f, -200.0f);
    GXPosition3f32(150.0f, 0.0f, 200.0f);
    GXPosition3f32(-150.0f, 0.0f, 200.0f);
}

float lbl_1_bss_C8; /* gravity for the drops */
float lbl_1_bss_CC;
HuVecF lbl_1_data_DF8[2] = { { -500.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, 500.0f } };
HuVecF lbl_1_data_E10[8] = { { -500.0f, 0.0f, -500.0f }, { -200.0f, 0.0f, -500.0f }, { 100.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, -500.0f }, { 400.0f, 0.0f, 500.0f }, { 100.0f, 0.0f, 500.0f }, { -200.0f, 0.0f, 500.0f }, { -500.0f, 0.0f, 500.0f } };

void fn_1_1300C(void)
{
    lbl_1_bss_C8 = 0.27240694f;
    lbl_1_bss_CC = 75.0f;
    lbl_1_data_DF8[0].x = -500.0f;
    lbl_1_data_DF8[0].z = -500.0f;
    lbl_1_data_DF8[1].x = 400.0f;
    lbl_1_data_DF8[1].z = 500.0f;
    lbl_1_data_E10[0].x = -500.0f;
    lbl_1_data_E10[0].z = -500.0f;
    lbl_1_data_E10[1].x = -200.0f;
    lbl_1_data_E10[1].z = -500.0f;
    lbl_1_data_E10[2].x = 100.0f;
    lbl_1_data_E10[2].z = -500.0f;
    lbl_1_data_E10[3].x = 400.0f;
    lbl_1_data_E10[3].z = -500.0f;
    lbl_1_data_E10[4].x = 400.0f;
    lbl_1_data_E10[4].z = 500.0f;
    lbl_1_data_E10[5].x = 100.0f;
    lbl_1_data_E10[5].z = 500.0f;
    lbl_1_data_E10[6].x = -200.0f;
    lbl_1_data_E10[6].z = 500.0f;
    lbl_1_data_E10[7].x = -500.0f;
    lbl_1_data_E10[7].z = 500.0f;
}


#ifdef __MWERKS__
asm void fn_1_13220(M752_HOOKOBJ *hook, Mtx mtx)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_EE4C
}

asm M752_MTXOBJ *fn_1_13228(M752_HOOKOBJ *hook, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_EDA4
}

asm void fn_1_13230(M752_HOOKOBJ *hook, Mtx mtx)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_12CC0
}

asm M752_MARK *fn_1_13238(M752_HOOKOBJ *hook, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_12C18
}
#else
void fn_1_13220(M752_HOOKOBJ *hook, Mtx mtx)
{
    fn_1_EE4C((M752_MTXOBJ *)((u8 *)hook - 0x10), mtx);
}

M752_MTXOBJ *fn_1_13228(M752_HOOKOBJ *hook, s16 del)
{
    return fn_1_EDA4((M752_MTXOBJ *)((u8 *)hook - 0x10), del);
}

void fn_1_13230(M752_HOOKOBJ *hook, Mtx mtx)
{
    fn_1_12CC0((M752_MARK *)((u8 *)hook - 0x10), mtx);
}

M752_MARK *fn_1_13238(M752_HOOKOBJ *hook, s16 del)
{
    return fn_1_12C18((M752_MARK *)((u8 *)hook - 0x10), del);
}
#endif

void *lbl_1_data_E70[9] = { NULL, NULL, fn_1_12C18, fn_1_12CBC, NULL, NULL, fn_1_13238, fn_1_13230, fn_1_12CC0 };
void *lbl_1_data_E94[4] = { NULL, NULL, fn_1_125DC, fn_1_126F8 };
void *lbl_1_data_EA4[4] = { NULL, NULL, fn_1_11DD0, fn_1_11E58 };
void *lbl_1_data_EB4[4] = { NULL, NULL, fn_1_114F4, fn_1_11634 };
void *lbl_1_data_EC4[4] = { NULL, NULL, fn_1_10A90, fn_1_10B08 };
void *lbl_1_data_ED4[4] = { NULL, NULL, fn_1_FFA0, fn_1_10018 };
void *lbl_1_data_EE4[9] = { NULL, NULL, fn_1_EDA4, fn_1_EE48, NULL, NULL, fn_1_13228, fn_1_13220, fn_1_EE4C };
/* ==== File 16 (0x13240-0x1414C): the player order by group, and its sort ==== */

/* bind2nd(less<s32>(), *pivot) and its negation for the partitions. */

#define M752_LESS(x, pred) ((x) < *(pred)->pivot)
#define M752_NOTGREATER(x, pred) (!(*(pred)->pivot < (x)))

s32 lbl_1_bss_D0;
u8 lbl_1_bss_D4;

void fn_1_13644(s32 *first, s32 *last);

/* The player numbers sorted by group (group 0 first), as order[i] = player. */
static inline void M752_GroupOrder(s32 *order, s32 num)
{
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < num; i++) {
        order[i] = i | (GwPlayerConf[i].grpNo << 16);
    }
    fn_1_13644(order, order + num);
    for (j = 0; j < num; j++) {
        order[j] &= 7;
    }
    for (k = 0; k < num; k++) { }
}

void fn_1_13240(s32 *order, s32 num)
{
    M752_GroupOrder(order, num);
}

void fn_1_132F4(s32 *out)
{
    s32 order[4];
    s32 i;

    M752_GroupOrder(order, 4);
    for (i = 0; i < 2; i++) {
        out[i] = order[i];
    }
}

void fn_1_133D0(s32 *out)
{
    s32 order[4];
    s32 i;

    M752_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

void fn_1_134AC(s32 *out)
{
    s32 order[4];
    s32 i;

    M752_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

void fn_1_13588(s32 *order)
{
    M752_GroupOrder(order, 8);
}

void fn_1_13644(s32 *first, s32 *last)
{
    s32 num;
    s32 *a;
    s32 *b;
    s32 *c;
    s32 *mid;
    s32 tmp;
    M752_PIVOT pred;

    for (;;) {
        num = last - first;
        if (num <= 1) {
            return;
        }
        if (num <= 20) {
            fn_1_140AC(first, last);
            return;
        }
        if (!lbl_1_bss_D4) {
            lbl_1_bss_D0 = -4;
            lbl_1_bss_D4 = 1;
        }
        a = first + (num / 4 + lbl_1_bss_D0 % 5);
        if (++lbl_1_bss_D0 >= 5) {
            lbl_1_bss_D0 = -4;
        }
        b = first + (num * 3 / 4 + lbl_1_bss_D0 % 5);
        if (++lbl_1_bss_D0 >= 5) {
            lbl_1_bss_D0 = -4;
        }
        c = last - 1;
        fn_1_138A8(a, b, c);
        pred.pivot = c;
        mid = fn_1_13998(first, c, &pred);
        if (mid == first) {
            tmp = *mid;
            *mid = *c;
            *c = tmp;
            mid++;
            pred.pivot = first;
            first = fn_1_13CC4(mid, last, &pred);
            continue;
        }
        if (mid - first < last - mid) {
            fn_1_13644(first, mid);
            first = mid;
        }
        else {
            fn_1_13644(mid, last);
            last = mid;
        }
    }
}

void fn_1_138A8(s32 *a, s32 *b, s32 *c)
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

s32 *fn_1_13998(s32 *first, s32 *last, M752_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M752_LESS(*first, pred);
    last--;
    outLast = !M752_LESS(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M752_LESS(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M752_LESS(*first, pred)) {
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
        while (M752_LESS(*i, pred)) {
            i++;
        }
        while (!M752_LESS(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

s32 *fn_1_13CC4(s32 *first, s32 *last, M752_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M752_NOTGREATER(*first, pred);
    last--;
    outLast = !M752_NOTGREATER(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M752_NOTGREATER(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M752_NOTGREATER(*first, pred)) {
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
        while (M752_NOTGREATER(*i, pred)) {
            i++;
        }
        while (!M752_NOTGREATER(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

void fn_1_140AC(s32 *first, s32 *last)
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

/* The size of the heap that lib.c sets up for the game. */
const s32 lbl_1_rodata_C8 = 0x200000;

__declspec(section ".ctors") static void (*const lbl_1_ctors[])(void) = {
    fn_1_774,
    fn_1_1684,
    fn_1_194C,
    fn_1_47A0,
    fn_1_552C,
    fn_1_5B40,
    fn_1_6FF4,
    fn_1_85A8,
    fn_1_B330,
    fn_1_BBA0,
    fn_1_D448,
    fn_1_DC8C,
    fn_1_E4E0,
    fn_1_EAEC,
    fn_1_1300C,
};
