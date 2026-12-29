#include "REL/m735DLL.h"
#include "REL/m735DLL_vec.h"
#include "game/mg/score.h"
#include "game/mic.h"

/* m735: an engine REL (see lib.c). The game code below is the minigame itself: two teams of two
 * on a 4x4 board of panels, each panel showing one team's color. A player who jumps onto a panel
 * turns it over to the other color, and the team with more panels of its color when the
 * 30-second timer runs out wins. A player who falls off is picked up by a flying carrier and
 * dropped on one of the middle panels; five spectators walk round the stage and cheer. It was
 * thirteen files, split at the .ctors static inits, kept here in one C file. Written from the asm,
 * with helpers ported from m752, m731, m720 and other RELs where the code is the same. */


void __construct_array(void *block, void *ctor, void *dtor, u32 size, u32 num);
void __destroy_arr(void *block, void *dtor, u32 size, u32 num);

static inline float M735_AngleWrap(M735_WRAPANGLE *a, float x)
{
    if (x < a->min) {
        return a->max - fmod(a->min - x, a->range);
    }
    else if (x >= a->max) {
        return a->min + fmod(x - a->max, a->range);
    }
    return x;
}

static inline void *M735_VecData(M735_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M735_VecFree(M735_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_173F8(data);
}

static inline void M735_VecInit(M735_VECTOR *vec)
{
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
}

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M735_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M735_PTMF;

#define M735_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M735_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))
#define M735_SETSTATE(obj, lbl)      \
    {                                \
        M735_PTMF next = lbl;        \
        (obj)->state = next;         \
    }
/* Virtual deleting destructor of a listener (vtable at 0x8). */
#define M735_VDEL(obj, del) ((void *(*)(void *, s16))((M735_LISTENER *)(obj))->vtbl[2])((obj), (del))
/* An absolute value written as a macro: its argument is evaluated again for the result. */
#define M735_ABS(x) ((x) < 0 ? -(x) : (x))

/* A handler that calls a member function on an object (registered with an event dispatcher). */
typedef struct M735_PTMFHANDLER_s {
    void **vtbl; /* 0x00 */
    M735_PTMF ptmf; /* 0x04 */
    void *obj; /* 0x10 */
} M735_PTMFHANDLER;

typedef struct M735_BOUND_s {
    M735_PTMF ptmf;
    void *obj;
} M735_BOUND;

/* Not declared in the actor header: stores the ground normal under the actor in normal. */
BOOL MgActorColNormalSet(MGACTOR *actor, HuVecF *normal);

/* ---- game types ---- */

typedef struct M735_DLNODE_s {
    struct M735_DLNODE_s *prev; /* 0x00 */
    struct M735_DLNODE_s *next; /* 0x04 */
} M735_DLNODE;

typedef struct M735_DLIST_s {
    u32 size; /* 0x00 */
    M735_DLNODE head; /* 0x04 */
} M735_DLIST;

typedef struct M735_BSIDE_s {
    MGPLAYER *mgPlayer; /* 0x00 */
    HuVecF pos; /* 0x04 */
    s32 unk10; /* 0x10: player number */
    s32 unk14; /* 0x14: slot */
    s32 owner; /* 0x18: team */
    s32 unk1C; /* 0x1C */
    s32 unk20; /* 0x20 */
    s32 target; /* 0x24 */
    s32 count; /* 0x28 */
    s32 limit; /* 0x2C */
    u8 won; /* 0x30 */
    u8 pressed; /* 0x31 */
    u8 done; /* 0x32 */
    u8 pad33;
} M735_BSIDE;

typedef struct M735_QNODE_s {
    M735_DLNODE link; /* 0x00 */
    s32 value; /* 0x08 */
} M735_QNODE;

typedef struct M735_BMARK_s {
    HuVecF pos; /* 0x00 */
    HuVecF unkC; /* 0x0C */
    s32 unk18; /* 0x18 */
    float unk1C; /* 0x1C */
} M735_BMARK;

typedef struct M735_BCELL_s {
    HuVecF pos; /* 0x00 */
    s32 unkC; /* 0x0C */
    s32 owner; /* 0x10 */
    float unk14; /* 0x14 */
} M735_BCELL;

typedef struct M735_BOARD_s {
    M735_LISTENER listener; /* 0x000 */
    M735_VECTOR players; /* 0x010: vector<M735_GPLAYER *> */
    M735_VECTOR vecB; /* 0x01C */
    M735_VECTOR markers; /* 0x028: vector<M735_CARRIER *> */
    M735_BSIDE sides[4]; /* 0x034 */
    s32 unk104; /* 0x104 */
    s32 winners; /* 0x108 */
    s32 frame; /* 0x10C */
    s32 cellOwner[16]; /* 0x110 */
    s32 unk150; /* 0x150 */
    s32 doneNum; /* 0x154 */
    u8 taken[16]; /* 0x158 */
    u8 unk168; /* 0x168 */
    u8 unk169; /* 0x169 */
    u8 pad16A[2];
    M735_BCELL cells[16]; /* 0x16C */
    M735_BMARK marks[4]; /* 0x2EC */
    s32 timer; /* 0x36C */
    M735_DLIST queue; /* 0x370: list<s32> of slots */
    s32 score[2]; /* 0x37C */
    M735_PTMF state; /* 0x384 */
} M735_BOARD;

typedef struct M735_GPLAYER_s {
    M735_LISTENER listener; /* 0x00 */
    M735_EVRECV recv; /* 0x10 */
    s16 modelId; /* 0x14 */
    s16 charId; /* 0x16 */
    s32 playerNo; /* 0x18 */
    s32 slot; /* 0x1C: place in the group order */
    s32 unk20; /* 0x20 */
    s32 team; /* 0x24 */
    s32 charNo; /* 0x28 */
    s32 pressLimit; /* 0x2C */
    s32 unk30; /* 0x30 */
    u8 unk34[8]; /* 0x34 */
    float rotY; /* 0x3C */
    u8 unk40; /* 0x40 */
    u8 pad41[3];
    HuVecF pos; /* 0x44 */
    HuVecF rot; /* 0x50 */
    u8 unk5C[0xC]; /* 0x5C */
    MGPLAYER *mgPlayer; /* 0x68 */
    struct M735_CTRL_s *ctrl; /* 0x6C */
    s32 motNo; /* 0x70 */
    M735_VECTOR mots; /* 0x74: vector<s16> */
    struct M735_MODEL_s *unk80; /* 0x80 */
    s32 timer; /* 0x84 */
    u8 unk88; /* 0x88 */
    u8 unk89; /* 0x89 */
    u8 pad8A[2];
    char *itemHook; /* 0x8C */
    s32 pressCount; /* 0x90 */
    s32 unk94; /* 0x94 */
    float unk98; /* 0x98 */
    M735_PTMF state; /* 0x9C */
} M735_GPLAYER;

typedef struct M735_CARRIER_s M735_CARRIER;

typedef struct M735_PADIN_s {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float mag; /* 0x08 */
    u32 btnDown; /* 0x0C */
    u32 btn; /* 0x10 */
} M735_PADIN;

typedef struct M735_CTRL_s {
    void **vtbl; /* 0x00 */
    M735_PADIN in; /* 0x04 */
    u32 unk18; /* 0x18 */
    MGPLAYER *mgPlayer; /* 0x1C */
    struct M735_GPLAYER_s *player; /* 0x20 */
    M735_COMPAD pad; /* 0x24 */
} M735_CTRL;

typedef struct M735_PADCTRL_s {
    M735_CTRL base; /* 0x00 */
    s32 padNo; /* 0x48 */
} M735_PADCTRL;

typedef struct M735_COMCTRL_s {
    M735_CTRL base; /* 0x00 */
    M735_EVRECV recv; /* 0x48 */
    HuVecF stick; /* 0x4C */
    s32 padNo; /* 0x58 */
    s32 side; /* 0x5C */
    s32 unk60; /* 0x60 */
    s32 unk64; /* 0x64 */
    s32 target; /* 0x68 */
    s32 level; /* 0x6C */
    HuVecF goal; /* 0x70 */
    s32 unk7C[5]; /* 0x7C */
    u8 unk90[0xC]; /* 0x90 */
    M735_PTMF state; /* 0x9C */
} M735_COMCTRL;

typedef struct M735_PLRPARAM_s {
    float height; /* 0x00 */
    float radius; /* 0x04 */
    s32 param; /* 0x08 */
    s32 type; /* 0x0C */
    BOOL (*narrowHook)(MGACTOR *actor, MGACTOR *other); /* 0x10 */
    u32 attr; /* 0x14 */
    s32 correctHookParam; /* 0x18 */
    s32 correctHook; /* 0x1C */
} M735_PLRPARAM;

typedef struct M735_VIEW_s {
    M735_LISTENER listener; /* 0x00 */
    M735_EVRECV recv; /* 0x10 */
    M735_DEBUGCAM dbg; /* 0x14 */
    s32 unk3C; /* 0x3C */
    s32 modelId; /* 0x40 */
    u8 unk44[4]; /* 0x44 */
    M735_PTMF state; /* 0x48 */
} M735_VIEW;

typedef struct M735_TIMEROBJ_s {
    M735_LISTENER listener; /* 0x00 */
    M735_EVRECV recv; /* 0x10 */
    MGTIMER *timer; /* 0x14 */
    u8 started; /* 0x18 */
} M735_TIMEROBJ;

typedef struct M735_TEAMSCORE_s {
    M735_LISTENER listener; /* 0x00 */
    M735_EVRECV recv; /* 0x10 */
    M735_SCOREBOX *boxes[2]; /* 0x14 */
    MGSCORE *scores[2]; /* 0x1C */
    M735_PTMF state; /* 0x24 */
} M735_TEAMSCORE;

typedef struct M735_PNODE_s {
    M735_DLNODE link; /* 0x00 */
    HuVecF pos; /* 0x08 */
} M735_PNODE;

typedef struct M735_PIVOT_s {
    u8 op;
    s32 *pivot;
} M735_PIVOT;

typedef struct M735_WORLD_s {
    u32 events; /* 0x00: owns the event broadcaster */
    M735_GOBJMAN man; /* 0x04 */
    u32 factory; /* 0x34 */
} M735_WORLD;

typedef struct M735_GAME_s {
    M735_MGCORE core; /* 0x000 */
    M735_THREAD thread; /* 0x030 */
    M735_EVRECV recv; /* 0x368 */
    u8 unk36C; /* 0x36C */
    u8 timing; /* 0x36D */
    u8 pad36E[2];
    s32 timer; /* 0x370 */
    M735_WORLD *world; /* 0x374 */
} M735_GAME;

typedef struct M735_WALK_s {
    HuVecF pos; /* 0x00 */
    u8 unkC[0xC]; /* 0x0C */
    float speed; /* 0x18 */
    float rotY; /* 0x1C */
    M735_DLIST points; /* 0x20 */
} M735_WALK;

typedef struct M735_SHADOW_s {
    M735_LISTENER listener; /* 0x00 */
    M735_HOOKOBJ hook; /* 0x10 */
    HuVecF pos; /* 0x18 */
    s32 index; /* 0x24 */
    ANIMDATA *anim; /* 0x28 */
} M735_SHADOW;

typedef struct M735_FAN_s {
    M735_LISTENER listener; /* 0x00 */
    M735_MOTMODEL model; /* 0x10 */
    M735_EVRECV recv; /* 0x20 */
    M735_SHADOW *shadow; /* 0x24 */
    M735_WALK walk; /* 0x28 */
    M735_WRAPANGLE rot; /* 0x54 */
    float rotY; /* 0x64 */
    float radius; /* 0x68 */
    s32 index; /* 0x6C */
    u8 stopped; /* 0x70 */
    u8 pad71[3];
    s32 timer; /* 0x74 */
    M735_VECTOR path; /* 0x78: vector<HuVecF> */
    M735_PTMF state; /* 0x84 */
} M735_FAN;

typedef struct M735_CARRIER_s {
    M735_LISTENER listener; /* 0x00 */
    M735_MOTMODEL model; /* 0x10 */
    M735_EVRECV recv; /* 0x20 */
    s32 wait; /* 0x24 */
    s32 bobTimer; /* 0x28 */
    s32 seTimer; /* 0x2C */
    u8 unk30[8]; /* 0x30 */
    s32 index; /* 0x38 */
    s32 slot; /* 0x3C */
    float rotY; /* 0x40 */
    float speed; /* 0x44 */
    float farDist; /* 0x48 */
    HuVecF pos; /* 0x4C */
    HuVecF goal; /* 0x58 */
    u8 unk64[0x1C]; /* 0x64 */
    u8 moving; /* 0x80 */
    u8 far; /* 0x81 */
    u8 rising; /* 0x82 */
    u8 pad83;
    HSF_OBJECT *hook; /* 0x84 */
    HuVecF hookPos; /* 0x88 */
    M735_PTMF state; /* 0x94 */
} M735_CARRIER;

typedef struct M735_STAGE_s {
    M735_LISTENER listener; /* 0x00 */
    M735_EVRECV recv; /* 0x10 */
    M735_VECTOR unk14; /* 0x14 */
    M735_MODEL *models[5]; /* 0x20 */
    M735_PTMF state; /* 0x34 */
} M735_STAGE;

typedef struct M735_PANELS_s {
    M735_LISTENER listener; /* 0x000 */
    M735_HOOKOBJ hook; /* 0x010 */
    M735_EVRECV recv; /* 0x018 */
    M735_PTMF state; /* 0x01C */
    M735_MODEL *models[16]; /* 0x028 */
    HuVecF cellPos[16]; /* 0x068 */
    s32 owner[16]; /* 0x128 */
    float motTime[16]; /* 0x168 */
} M735_PANELS;

/* ---- prototypes ---- */
void fn_1_0(M735_CTRL *ctrl);
M735_PADCTRL *fn_1_70(M735_PADCTRL *ctrl, struct M735_GPLAYER_s *player);
void fn_1_10C(M735_PADCTRL *ctrl, M735_PADIN *input);
M735_COMCTRL *fn_1_370(M735_COMCTRL *com, struct M735_GPLAYER_s *player, s32 side, s32 level);
void fn_1_570(M735_COMCTRL *com);
void fn_1_598(M735_COMCTRL *com);
void fn_1_5C4(M735_COMCTRL *com);
void fn_1_658(M735_COMCTRL *com);
void fn_1_65C(M735_COMCTRL *com);
void fn_1_660(M735_COMCTRL *com);
void fn_1_760(M735_COMCTRL *com);
void fn_1_BE4(M735_COMCTRL *com);
void fn_1_BE8(M735_COMCTRL *com);
void fn_1_C9C(M735_COMCTRL *com);
void fn_1_CA0(M735_COMCTRL *com, M735_EVMSG *msg);
s32 fn_1_D6C(M735_COMCTRL *com);
void fn_1_10FC(M735_COMCTRL *com);
void fn_1_119C(M735_COMCTRL *com);
M735_COMCTRL *fn_1_1264(M735_COMCTRL *com, s16 del);
M735_CTRL *fn_1_12F8(M735_CTRL *ctrl, s16 del);
void fn_1_135C(M735_CTRL *ctrl);
M735_PADCTRL *fn_1_1360(M735_PADCTRL *ctrl, s16 del);
void fn_1_13D8(void);
void fn_1_18D4(M735_EVRECV *recv, M735_EVMSG *msg);
M735_COMCTRL *fn_1_18DC(M735_EVRECV *recv, s16 del);
ANIMDATA *fn_1_18E4(u32 dataNum);
void fn_1_1928(void *obj);
void *fn_1_1938(void *obj, s16 del);
void fn_1_199C(void *factory);
void fn_1_19E0(void *factory);
void fn_1_1A4C(void *factory);
void fn_1_1ABC(void *factory);
void fn_1_1B28(void *factory);
void fn_1_1B8C(void *factory);
void *fn_1_1C3C(void *obj, s16 del);
void fn_1_1C98(void);
M735_GAME *fn_1_229C(M735_GAME *game);
M735_GAME *fn_1_23D8(M735_GAME *game, s16 del);
void fn_1_24C0(M735_GAME *game);
void fn_1_2560(M735_GAME *game);
void fn_1_25F0(M735_GAME *game);
u8 fn_1_2894(M735_GAME *game);
void fn_1_2908(M735_GAME *game);
void fn_1_290C(M735_GAME *game, M735_EVMSG *msg);
void fn_1_29D4(M735_GAME *game);
M735_WORLD **fn_1_2AF8(M735_WORLD **owner, s16 del);
float fn_1_2B84(float sec);
void fn_1_2BAC(void);
void fn_1_30FC(M735_THREAD *th);
M735_GAME *fn_1_3104(M735_THREAD *th, s16 del);
void fn_1_310C(M735_EVRECV *recv, M735_EVMSG *msg);
M735_GAME *fn_1_3114(M735_EVRECV *recv, s16 del);
ANIMDATA *fn_1_311C(u32 dataNum);
M735_FAN *fn_1_3160(M735_FAN *fan, HuVecF *pos, s32 index, float rotY);
M735_VECTOR *fn_1_3624(M735_VECTOR *vec, s16 del);
M735_VECTOR *fn_1_3684(M735_VECTOR *vec, s16 del);
M735_WALK *fn_1_36DC(M735_WALK *walk, s16 del);
M735_FAN *fn_1_3788(M735_FAN *fan, s16 del);
void fn_1_38A4(M735_FAN *fan);
void fn_1_3978(M735_FAN *fan);
void fn_1_3A40(M735_FAN *fan);
void fn_1_3BD4(M735_FAN *fan);
void fn_1_3D40(M735_FAN *fan);
void fn_1_3DEC(M735_FAN *fan);
void fn_1_3EB8(M735_FAN *fan);
void fn_1_400C(M735_FAN *fan);
void fn_1_40D0(M735_FAN *fan, M735_EVMSG *msg);
void fn_1_42AC(M735_FAN *fan, M735_VECTOR *path, float a, float b);
void fn_1_4460(M735_FAN *fan);
M735_SHADOW *fn_1_44DC(M735_SHADOW *shadow, HuVecF *pos, s32 index);
M735_SHADOW *fn_1_45DC(M735_SHADOW *shadow, s16 del);
void fn_1_4680(M735_SHADOW *shadow);
void fn_1_4684(M735_SHADOW *shadow, Mtx *view);
void fn_1_4AB4(M735_FAN *fan);
void *fn_1_4AB8(M735_SHADOW *obj, s16 del);
float fn_1_4DD8(M735_WRAPANGLE *a, float from, float to);
void fn_1_4FF0(void);
void fn_1_551C(M735_EVRECV *recv, M735_EVMSG *msg);
M735_FAN *fn_1_5524(M735_EVRECV *recv, s16 del);
void *fn_1_552C(M735_HOOKOBJ *hook, s16 del);
void fn_1_5534(M735_HOOKOBJ *hook, Mtx *view);
M735_SHADOW *fn_1_553C(M735_HOOKOBJ *hook, s16 del);
M735_DLNODE **fn_1_5C38(M735_DLNODE **result, M735_DLIST *list, M735_DLNODE **first, M735_DLNODE **last);
M735_BOARD *fn_1_5D14(M735_BOARD *board);
M735_DLIST *fn_1_5F00(M735_DLIST *list, s16 del);
M735_DLIST *fn_1_5F98(M735_DLIST *list, s16 del);
M735_BOARD *fn_1_6028(M735_BOARD *board, s16 del);
void fn_1_61D8(M735_BOARD *board);
void fn_1_622C(M735_BOARD *board);
M735_VECTOR *fn_1_6420(M735_VECTOR *vec, s16 del);
M735_VECTOR *fn_1_64B4(M735_VECTOR *vec, s16 del);
void fn_1_6540(M735_BOARD *board);
void fn_1_65F4(M735_BOARD *board);
void fn_1_67B8(M735_BOARD *board);
void fn_1_68B8(M735_BOARD *board);
void fn_1_68BC(M735_BOARD *board);
void fn_1_6970(M735_BOARD *board);
M735_GPLAYER *fn_1_6A48(M735_BOARD *board, s32 slot);
void fn_1_6A8C(M735_BOARD *board);
void fn_1_6A90(M735_BOARD *board);
void fn_1_6A94(M735_BOARD *board);
M735_DLIST *fn_1_6A98(M735_DLIST *list, s16 del);
M735_VECTOR *fn_1_6B20(M735_VECTOR *vec, s16 del);
M735_VECTOR *fn_1_6BB4(M735_VECTOR *vec, s16 del);
M735_VECTOR *fn_1_6C40(M735_VECTOR *vec, s16 del);
M735_VECTOR *fn_1_6CD4(M735_VECTOR *vec, s16 del);
M735_VECTOR *fn_1_6D60(M735_VECTOR *vec, s16 del);
M735_VECTOR *fn_1_6DF4(M735_VECTOR *vec, s16 del);
M735_DLNODE **fn_1_6E80(M735_DLNODE **result, M735_DLIST *list, M735_DLNODE **first, M735_DLNODE **last);
M735_DLNODE **fn_1_6F5C(M735_DLNODE **result, M735_DLIST *list, M735_DLNODE **pos);
M735_DLIST *fn_1_6FE4(M735_DLIST *list);
void fn_1_7018(void);
M735_VECTOR *fn_1_7514(M735_VECTOR *vec, s16 del);
void **fn_1_7598(M735_VECTOR *vec, u32 i);
void *fn_1_79C8(void *obj, s16 del);
M735_CARRIER *fn_1_7A24(M735_CARRIER *carrier, s32 index);
M735_CARRIER *fn_1_7CCC(M735_CARRIER *carrier, s16 del);
void fn_1_7D58(M735_CARRIER *carrier);
void fn_1_7E54(M735_CARRIER *carrier, M735_EVMSG *msg);
void fn_1_7F2C(M735_CARRIER *carrier, HuVecF *pos);
void fn_1_7F48(M735_CARRIER *carrier);
void fn_1_82F0(M735_CARRIER *carrier);
void fn_1_83F0(M735_CARRIER *carrier);
void fn_1_886C(M735_CARRIER *carrier);
void fn_1_896C(M735_CARRIER *carrier);
void fn_1_8A5C(M735_CARRIER *carrier);
void fn_1_8D88(M735_CARRIER *carrier);
void fn_1_8E44(M735_CARRIER *carrier);
void fn_1_8F94(M735_CARRIER *carrier);
void fn_1_9040(M735_CARRIER *carrier);
void fn_1_90B4(M735_CARRIER *carrier);
void fn_1_9178(M735_CARRIER *carrier, float rotY);
void fn_1_922C(M735_CARRIER *carrier);
void fn_1_92BC(M735_CARRIER *carrier);
void fn_1_9614(M735_CARRIER *carrier);
void fn_1_9618(void);
void fn_1_9FC4(M735_EVRECV *recv, M735_EVMSG *msg);
M735_CARRIER *fn_1_9FCC(M735_EVRECV *recv, s16 del);
void ObjectSetup(void);
void fn_1_A02C(void);
ANIMDATA *fn_1_A0AC(u32 dataNum);
M735_STAGE *fn_1_A0F0(M735_STAGE *stage);
M735_VECTOR *fn_1_A54C(M735_VECTOR *vec, s16 del);
M735_VECTOR *fn_1_A5E0(M735_VECTOR *vec, s16 del);
M735_STAGE *fn_1_A66C(M735_STAGE *stage, s16 del);
void fn_1_A764(M735_STAGE *stage);
void fn_1_A7AC(M735_STAGE *stage);
void fn_1_A7B0(M735_STAGE *stage);
void fn_1_A7B4(M735_STAGE *stage);
void fn_1_A7B8(M735_STAGE *stage, M735_EVMSG *msg);
void fn_1_A80C(void *unused, M735_MODEL *model);
void *fn_1_A858(void *obj, s16 del);
void fn_1_A8B4(void);
void fn_1_ADB0(M735_EVRECV *recv, M735_EVMSG *msg);
M735_STAGE *fn_1_ADB8(M735_EVRECV *recv, s16 del);
M735_PANELS *fn_1_ADC0(M735_PANELS *panels);
M735_PANELS *fn_1_B10C(M735_PANELS *panels, s16 del);
void fn_1_B1CC(M735_PANELS *panels);
void fn_1_B280(M735_PANELS *panels);
void fn_1_B2A8(M735_PANELS *panels);
void fn_1_B2AC(M735_PANELS *panels);
u8 fn_1_B464(M735_PANELS *panels, HuVecF *pos, HuVecF *cell);
void fn_1_B624(M735_PANELS *panels, M735_EVMSG *msg);
void fn_1_B6B8(M735_PANELS *panels);
void fn_1_B724(M735_PANELS *panels, s32 i);
void fn_1_B78C(M735_PANELS *panels, s32 i, s32 owner);
void fn_1_B834(M735_PANELS *panels);
void fn_1_B838(void);
void fn_1_BD34(M735_HOOKOBJ *hook, Mtx *view);
M735_PANELS *fn_1_BD3C(M735_HOOKOBJ *hook, s16 del);
void fn_1_BD44(M735_EVRECV *recv, M735_EVMSG *msg);
M735_PANELS *fn_1_BD4C(M735_EVRECV *recv, s16 del);
u8 fn_1_BD54(M735_BSIDE *side, HuVecF *at);
M735_GPLAYER *fn_1_BE04(M735_GPLAYER *player, s32 playerNo, s32 *order);
M735_GPLAYER *fn_1_C2DC(M735_GPLAYER *player, s16 del);
M735_CTRL *fn_1_C41C(M735_GPLAYER *player, s32 playerNo);
BOOL fn_1_C4E8(MGACTOR *actor, MGACTOR *other);
void fn_1_C55C(M735_GPLAYER *player);
void fn_1_C5F4(M735_GPLAYER *player);
void fn_1_C684(M735_GPLAYER *player, s32 no, u8 mode, u8 once, float shift);
void fn_1_C770(M735_GPLAYER *player, u32 dataNum);
void fn_1_C7E4(M735_GPLAYER *player, M735_EVMSG *msg);
void fn_1_CA54(M735_GPLAYER *player);
void fn_1_CAE4(M735_GPLAYER *player);
void fn_1_CC3C(M735_GPLAYER *player);
void fn_1_CD60(M735_GPLAYER *player);
void fn_1_CE70(M735_GPLAYER *player);
void fn_1_CFF0(M735_GPLAYER *player);
void fn_1_D098(M735_GPLAYER *player);
void fn_1_D14C(M735_GPLAYER *player);
void fn_1_D274(M735_GPLAYER *player);
void fn_1_D3D8(M735_GPLAYER *player);
void fn_1_D418(M735_GPLAYER *player);
void fn_1_D490(M735_GPLAYER *player);
void fn_1_D670(M735_GPLAYER *player);
void fn_1_D978(M735_GPLAYER *player);
void fn_1_DA0C(M735_GPLAYER *player);
void fn_1_DB58(M735_GPLAYER *player);
void fn_1_DF68(M735_GPLAYER *player);
u8 fn_1_E020(M735_GPLAYER *player);
u8 fn_1_E0C8(M735_GPLAYER *player);
u8 fn_1_E170(M735_GPLAYER *player, float rotY, float step);
void fn_1_E31C(M735_GPLAYER *player);
M735_MODEL **fn_1_E614(M735_MODEL **slot, s16 del);
M735_VECTOR *fn_1_E690(M735_VECTOR *vec, s16 del);
M735_VECTOR *fn_1_E724(M735_VECTOR *vec, s16 del);
M735_LISTENER **fn_1_E7B0(M735_LISTENER **ptr, s16 del);
M735_VECTOR *fn_1_E82C(M735_VECTOR *vec, s16 del);
s16 *fn_1_E8B0(M735_VECTOR *vec, u32 i);
void fn_1_E928(M735_VECTOR *vec, s16 *pos, s32 num, s16 *value);
void fn_1_ECD8(M735_GPLAYER *player);
void fn_1_ECDC(M735_EVRECV *recv, M735_EVMSG *msg);
M735_GPLAYER *fn_1_ECE4(M735_EVRECV *recv, s16 del);
M735_DLNODE **fn_1_ECEC(M735_DLNODE **result, M735_DLIST *list, M735_DLNODE **pos, s32 *value);
void *fn_1_EE60(void **owner, s16 del);
void fn_1_EEF8(void);
ANIMDATA *fn_1_F668(u32 dataNum);
void fn_1_F6B4(s16 cam, s16 layer, void *data);
M735_VIEW *fn_1_F7A8(M735_VIEW *view);
M735_VIEW *fn_1_F8BC(M735_VIEW *view, s16 del);
void fn_1_F940(M735_VIEW *view);
void fn_1_F988(M735_VIEW *view);
void fn_1_F98C(M735_VIEW *view);
void fn_1_F9F8(M735_VIEW *view);
void fn_1_F9FC(M735_VIEW *view);
void fn_1_FA00(M735_VIEW *view);
void fn_1_FA04(M735_VIEW *view, M735_EVMSG *msg);
void fn_1_FA08(M735_VIEW *view);
void fn_1_FA3C(void);
void fn_1_FF38(M735_EVRECV *recv, M735_EVMSG *msg);
M735_VIEW *fn_1_FF40(M735_EVRECV *recv, s16 del);
ANIMDATA *fn_1_FF48(u32 dataNum);
M735_TIMEROBJ *fn_1_FF8C(M735_TIMEROBJ *t);
M735_TIMEROBJ *fn_1_10058(M735_TIMEROBJ *t, s16 del);
void fn_1_10118(M735_TIMEROBJ *t);
void fn_1_1011C(M735_TIMEROBJ *t);
void fn_1_10120(M735_TIMEROBJ *t);
u8 fn_1_101A8(M735_TIMEROBJ *t);
void fn_1_10200(M735_TIMEROBJ *t, M735_EVMSG *msg);
M735_TEAMSCORE *fn_1_102F0(M735_TEAMSCORE *ts);
M735_TEAMSCORE *fn_1_10688(M735_TEAMSCORE *ts, s16 del);
void fn_1_1073C(M735_TEAMSCORE *ts);
void fn_1_10784(M735_TEAMSCORE *ts);
void fn_1_10788(M735_TEAMSCORE *ts);
void fn_1_107CC(M735_TEAMSCORE *ts);
void fn_1_10840(M735_TEAMSCORE *ts, M735_EVMSG *msg);
void *fn_1_10894(void *obj, s16 del);
void *fn_1_108F0(void *obj, s16 del);
M735_LISTENER *fn_1_1094C(M735_LISTENER *obj, s16 del);
M735_LINKNODE *fn_1_109B8(M735_LINKNODE *node, s16 del);
void fn_1_10A10(M735_LISTENER *obj);
M735_SCOREBOX **fn_1_10A14(M735_SCOREBOX **ptr, s16 del);
void fn_1_10A90(M735_SCOREBOX **ptr);
void fn_1_10ABC(M735_SCOREBOX **ptr, M735_SCOREBOX *obj);
void fn_1_10AC4(void);
void fn_1_10FC0(M735_EVRECV *recv, M735_EVMSG *msg);
M735_TIMEROBJ *fn_1_10FC8(M735_EVRECV *recv, s16 del);
void fn_1_10FD0(M735_EVRECV *recv, M735_EVMSG *msg);
M735_TEAMSCORE *fn_1_10FD8(M735_EVRECV *recv, s16 del);
M735_WALK *fn_1_10FE0(M735_WALK *walk);
M735_DLIST *fn_1_1107C(M735_DLIST *list, s16 del);
M735_DLIST *fn_1_11114(M735_DLIST *list, s16 del);
M735_WALK *fn_1_111A4(M735_WALK *walk, HuVecF *pos, float speed);
void fn_1_11234(M735_WALK *walk, float speed);
float fn_1_11290(M735_WALK *walk);
u8 fn_1_11298(M735_WALK *walk);
void fn_1_112BC(M735_WALK *walk, HuVecF *pos);
void fn_1_11338(M735_WALK *walk, M735_VECTOR *path);
double fn_1_113DC(HuVecF *pos, HuVecF *target, float step);
u8 fn_1_11538(M735_WALK *walk);
M735_DLIST *fn_1_117E0(M735_DLIST *list, s16 del);
void fn_1_11868(M735_DLIST *list, M735_DLNODE **pos, HuVecF *first, HuVecF *last);
M735_DLNODE **fn_1_119B8(M735_DLNODE **result, M735_DLIST *list, M735_DLNODE **pos);
void fn_1_11A40(M735_DLIST *list);
void fn_1_11A74(M735_DLIST *list, HuVecF *first, HuVecF *last);
void fn_1_11AE4(M735_DLIST *list, M735_DLNODE **pos, M735_DLIST *other);
void fn_1_11B78(M735_DLIST *list);
M735_DLNODE **fn_1_11BAC(M735_DLNODE **result, M735_DLIST *list, M735_DLNODE **pos, HuVecF *value);
float fn_1_11D30(float speed);
void fn_1_11D70(M735_VECTOR *vec, u32 num, HuVecF *value);
M735_PTROWNER *fn_1_11EB0(M735_PTROWNER *owner, s16 del);
void fn_1_11F48(s32 *order, s32 num);
void fn_1_11FFC(s32 *out);
void fn_1_120D8(s32 *out);
void fn_1_121B4(s32 *out);
void fn_1_12290(s32 *order);
void fn_1_1234C(s32 *first, s32 *last);
void fn_1_125B0(s32 *a, s32 *b, s32 *c);
s32 *fn_1_126A0(s32 *first, s32 *last, M735_PIVOT *pred);
s32 *fn_1_129CC(s32 *first, s32 *last, M735_PIVOT *pred);
void fn_1_12DB4(s32 *first, s32 *last);
/* ---- shared types (filled in as the files are written) ---- */



/* A player's entry on the board (0x34). */

/* A queued player (a list node holding a slot). */

/* A marker's entry on the board (0x20). */

/* A cell of the board (0x18). */

/* The board (0x390; lbl_1_bss_14): sixteen cells in a 4x4 grid and the four players. */

/* A player (0xA8; file 10). */


extern M735_BOARD *lbl_1_bss_14;
/* ==== File 1 (0x0-0x1928): the controllers ==== */

M735_BOARD *lbl_1_bss_14;


/* A controller: fills in its reading each frame (vtbl[3]). */

/* The pad controller (0x4C). */

/* The computer controller (0xA8): runs to a cell it picks by level, presses A there, and picks
 * again. */

extern void *lbl_1_data_148[];
extern void *lbl_1_data_170[];
extern void *lbl_1_data_184[];
extern M735_PTMF lbl_1_data_C0;
extern M735_PTMF lbl_1_data_E8;
extern M735_PTMF lbl_1_data_F4;
extern M735_PTMF lbl_1_data_100;
extern M735_PTMF lbl_1_data_10C;
extern M735_PTMF lbl_1_data_118;
extern M735_PTMF lbl_1_data_124;
extern M735_PTMF lbl_1_data_130;
extern M735_PTMF lbl_1_data_13C;
extern HuVecF lbl_1_data_0[16];

static const float lbl_1_rodata_20[16] = { 20.0f, 40.0f, 70.0f, 100.0f, 45.0f, 45.0f, 315.0f, 315.0f, 0.0f, 180.0f, 90.0f, 270.0f, 20.0f, 40.0f, 60.0f, 80.0f };

static const HuVecF lbl_1_rodata_94 = { 0.0f, 0.0f, 0.0f };
static const HuVecF lbl_1_rodata_A0 = { 0.0f, 0.0f, 0.0f };
static const HuVecF lbl_1_rodata_C0 = { 0.0f, 0.0f, 0.0f };

static inline void M735_CtrlInit(M735_CTRL *ctrl, struct M735_GPLAYER_s *player)
{
    ctrl->vtbl = lbl_1_data_184;
    ctrl->player = player;
    fn_1_17804(&ctrl->pad, 1, 0.0f);
}

/* Clears the reading and has the controller fill it in. */
void fn_1_0(M735_CTRL *ctrl)
{
    ctrl->in.x = 0.0f;
    ctrl->in.y = 0.0f;
    ctrl->in.mag = 0.0f;
    ((void (*)(M735_CTRL *, M735_PADIN *))ctrl->vtbl[3])(ctrl, &ctrl->in);
}

M735_PADCTRL *fn_1_70(M735_PADCTRL *ctrl, struct M735_GPLAYER_s *player)
{
    M735_CtrlInit(&ctrl->base, player);
    ctrl->base.vtbl = lbl_1_data_170;
    ctrl->padNo = GwPlayerConf[player->playerNo].padNo;
    return ctrl;
}

void fn_1_10C(M735_PADCTRL *ctrl, M735_PADIN *input)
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

M735_COMCTRL *fn_1_370(M735_COMCTRL *com, struct M735_GPLAYER_s *player, s32 side, s32 level)
{
    float z;
    float x;

    M735_CtrlInit(&com->base, player);
    fn_1_1C43C(&com->recv);
    com->base.vtbl = lbl_1_data_148;
    com->recv.vtbl = lbl_1_data_148 + 5;
    com->unk64 = 1;
    com->level = level;
    fn_1_1C544(&com->recv, 0);
    com->padNo = GwPlayerConf[player->playerNo].padNo;
    com->side = side;
    com->base.mgPlayer = player->mgPlayer;
    printf("pad_id = %d, game_id = %d\n", com->padNo, com->side);
    com->stick.x = 0.0f;
    com->stick.y = 0.0f;
    com->stick.z = 0.0f;
    com->unk60 = 0;
    com->target = 0;
    fn_1_598(com);
    z = fn_1_2A8BC(-500.0f, 300.0f);
    x = fn_1_2A8BC(-400.0f, 400.0f);
    com->goal.x = x;
    com->goal.y = 0.0f;
    com->goal.z = z;
    M735_SETSTATE(com, lbl_1_data_C0);
    return com;
}

void fn_1_570(M735_COMCTRL *com)
{
    fn_1_5C4(com);
}

void fn_1_598(M735_COMCTRL *com)
{
    com->unk7C[0] = 0;
    com->unk7C[1] = 0;
    com->unk7C[2] = 0;
    com->unk7C[3] = 0;
    com->unk7C[4] = 0;
}

/* Clears the buttons, steers the pad by the stick and runs the state. */
void fn_1_5C4(M735_COMCTRL *com)
{
    com->unk7C[0] = 0;
    com->unk7C[1] = 0;
    com->unk7C[2] = 0;
    com->unk7C[3] = 0;
    com->unk7C[4] = 0;
    fn_1_17BCC(&com->base.pad, com->base.mgPlayer);
    fn_1_1799C(&com->base.pad, &com->stick, 0.1f);
    if (fn_1_171B0(&com->state)) {
        M735_CALLPTMF1(com->state, com);
    }
}

void fn_1_658(M735_COMCTRL *com) { }

void fn_1_65C(M735_COMCTRL *com) { }

/* Picks the next cell and heads for it. */
void fn_1_660(M735_COMCTRL *com)
{
    M735_BOARD *board = lbl_1_bss_14;
    HuVecF goal;

    com->target = fn_1_D6C(com);
    board->sides[com->side].target = com->target;
    goal = lbl_1_rodata_94;
    goal = lbl_1_data_0[com->target];
    com->goal = goal;
    M735_SETSTATE(com, lbl_1_data_E8);
}


/* Runs to the goal; there, presses A on the cell by level, or picks again. */
void fn_1_760(M735_COMCTRL *com)
{
    M735_BOARD *board = lbl_1_bss_14;
    M735_BSIDE *side = &board->sides[com->side];
    s32 unused1 = com->side;
    s32 unused2 = side->unk14;
    HuVecF goal = com->goal;
    HuVecF pos = side->pos;
    HuVecF dir = lbl_1_rodata_A0;
    float dist = 0.0f;
    s32 roll = 0;

    dist = sqrtf(PSVECSquareDistance(&goal, &pos));
    PSVECSubtract(&goal, &pos, &dir);
    PSVECNormalize(&dir, &dir);
    PSVECScale(&dir, &com->stick, 9.333333f);
    if (dist >= 300.0f) {
        fn_1_119C(com);
    }
    if (side->pressed) {
        fn_1_1796C(&com->base.pad);
        side->pressed = 0;
    }
    if (side->pos.y <= -500.0f) {
        fn_1_10FC(com);
    }
    if (dist <= 60.0f) {
        com->stick.x = 0.0f;
        com->stick.y = 0.0f;
        com->stick.z = 0.0f;
        if (com->level <= 1) {
            roll = fn_1_2A7D8() % 100;
        }
        if (30.0f + lbl_1_rodata_20[com->level] >= roll) {
            if (board->cellOwner[side->target] != side->owner) {
                M735_SETSTATE(com, lbl_1_data_F4);
            }
            else {
                M735_SETSTATE(com, lbl_1_data_100);
            }
        }
        else {
            M735_SETSTATE(com, lbl_1_data_10C);
        }
        board->taken[side->target] = 0;
        side->target = -1;
    }
}

void fn_1_BE4(M735_COMCTRL *com) { }

/* Presses A until the player has landed on the cell. */
void fn_1_BE8(M735_COMCTRL *com)
{
    M735_BOARD *board = lbl_1_bss_14;
    M735_BSIDE *side = &board->sides[com->side];

    fn_1_1797C(&com->base.pad);
    if (MgPlayerColAttrCheck(side->mgPlayer, 0x200)) {
        fn_1_10FC(com);
        M735_SETSTATE(com, lbl_1_data_118);
    }
}

void fn_1_C9C(M735_COMCTRL *com) { }

/* The computer controller's event handler. */
void fn_1_CA0(M735_COMCTRL *com, M735_EVMSG *msg)
{
    switch (msg->p1) {
        case 3:
            M735_SETSTATE(com, lbl_1_data_124);
            break;
        case 4:
            com->stick.x = 0.0f;
            com->stick.y = 0.0f;
            com->stick.z = 0.0f;
            M735_SETSTATE(com, lbl_1_data_130);
            break;
    }
}


/* Picks a cell: the nearest free cell another team owns, by level, or any cell. */
s32 fn_1_D6C(M735_COMCTRL *com)
{
    M735_BOARD *board = lbl_1_bss_14;
    M735_BSIDE *side = &board->sides[com->side];
    s32 roll = fn_1_2A7D8() % 100;
    s32 best = 0;
    float bestDist = 10000.0f;
    float dist = 0.0f;
    HuVecF unused = lbl_1_rodata_C0;
    u8 found = 0;
    s32 i;
    M735_BCELL *cell;

    if (roll <= lbl_1_rodata_20[com->level]) {
        for (i = 0; i < 16; i++) {
            cell = &board->cells[i];
            if (side->owner != board->cellOwner[i]) {
                HuVecF at = lbl_1_data_0[i];
                dist = fabs(sqrtf(PSVECSquareDistance(&side->pos, &at)));
                if (!board->taken[i] && dist < bestDist) {
                    best = i;
                    bestDist = dist;
                    if (!found) {
                        found = 1;
                    }
                }
            }
        }
        if (found) {
            board->taken[best] = 1;
            return best;
        }
    }
    return fn_1_2A7D8() % 16;
}

/* Gives up the target cell and runs again. */
void fn_1_10FC(M735_COMCTRL *com)
{
    M735_BOARD *board = lbl_1_bss_14;
    M735_BSIDE *side = &board->sides[com->side];

    board->taken[side->target] = 0;
    side->target = -1;
    M735_SETSTATE(com, lbl_1_data_13C);
}

/* On the way, presses A now and then. */
void fn_1_119C(M735_COMCTRL *com)
{
    M735_BOARD *board = lbl_1_bss_14;
    M735_BSIDE *side = &board->sides[com->side];
    s32 unused = 0;

    side->count++;
    if (side->count >= side->limit) {
        fn_1_1797C(&com->base.pad);
        if (side->count >= side->limit + 8) {
            side->count = 0;
            side->limit = fn_1_2A7D8() % 180;
        }
    }
}

M735_COMCTRL *fn_1_1264(M735_COMCTRL *com, s16 del)
{
    if (com) {
        com->base.vtbl = lbl_1_data_148;
        com->recv.vtbl = lbl_1_data_148 + 5;
        fn_1_1C458(&com->recv, 0);
        if (com) {
            com->base.vtbl = lbl_1_data_184;
            fn_1_17898(&com->base.pad, -1);
        }
        if (del > 0) {
            fn_1_173F8(com);
        }
    }
    return com;
}

M735_CTRL *fn_1_12F8(M735_CTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->vtbl = lbl_1_data_184;
        fn_1_17898(&ctrl->pad, -1);
        if (del > 0) {
            fn_1_173F8(ctrl);
        }
    }
    return ctrl;
}

void fn_1_135C(M735_CTRL *ctrl) { }

M735_PADCTRL *fn_1_1360(M735_PADCTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.vtbl = lbl_1_data_170;
        if (ctrl) {
            ctrl->base.vtbl = lbl_1_data_184;
            fn_1_17898(&ctrl->base.pad, -1);
        }
        if (del > 0) {
            fn_1_173F8(ctrl);
        }
    }
    return ctrl;
}

float lbl_1_bss_0;
float lbl_1_bss_4;
float lbl_1_bss_8;
float lbl_1_bss_C;
float lbl_1_bss_10;
HuVecF lbl_1_data_0[16] = { { 0.0f, 0.0f, -692.3f }, { 176.7f, 0.0f, -515.5f }, { 353.5f, 0.0f, -338.7f }, { 530.3f, 0.0f, -162.0f }, { -176.7f, 0.0f, -515.5f }, { 0.0f, 0.0f, -338.7f }, { 176.7f, 0.0f, -162.0f }, { 353.5f, 0.0f, 14.7f }, { -353.5f, 0.0f, -338.7f }, { -176.7f, 0.0f, -162.0f }, { 0.0f, 0.0f, 14.7f }, { 176.7f, 0.0f, 191.5f }, { -530.3f, 0.0f, -162.0f }, { -353.5f, 0.0f, 14.7f }, { -176.7f, 0.0f, 191.5f }, { 0.0f, 0.0f, 368.30002f } };

void fn_1_13D8(void)
{
    lbl_1_bss_0 = 0.27240694f;
    lbl_1_bss_4 = 150.0f;
    lbl_1_bss_8 = 30.000002f;
    lbl_1_bss_C = 100.0f;
    lbl_1_data_0[0].x = 0.0f;
    lbl_1_data_0[0].y = 0.0f;
    lbl_1_data_0[0].z = -692.3f;
    lbl_1_data_0[1].x = 176.7f;
    lbl_1_data_0[1].y = 0.0f;
    lbl_1_data_0[1].z = -515.5f;
    lbl_1_data_0[2].x = 353.5f;
    lbl_1_data_0[2].y = 0.0f;
    lbl_1_data_0[2].z = -338.7f;
    lbl_1_data_0[3].x = 530.3f;
    lbl_1_data_0[3].y = 0.0f;
    lbl_1_data_0[3].z = -162.0f;
    lbl_1_data_0[4].x = -176.7f;
    lbl_1_data_0[4].y = 0.0f;
    lbl_1_data_0[4].z = -515.5f;
    lbl_1_data_0[5].x = 0.0f;
    lbl_1_data_0[5].y = 0.0f;
    lbl_1_data_0[5].z = -338.7f;
    lbl_1_data_0[6].x = 176.7f;
    lbl_1_data_0[6].y = 0.0f;
    lbl_1_data_0[6].z = -162.0f;
    lbl_1_data_0[7].x = 353.5f;
    lbl_1_data_0[7].y = 0.0f;
    lbl_1_data_0[7].z = 14.7f;
    lbl_1_data_0[8].x = -353.5f;
    lbl_1_data_0[8].y = 0.0f;
    lbl_1_data_0[8].z = -338.7f;
    lbl_1_data_0[9].x = -176.7f;
    lbl_1_data_0[9].y = 0.0f;
    lbl_1_data_0[9].z = -162.0f;
    lbl_1_data_0[10].x = 0.0f;
    lbl_1_data_0[10].y = 0.0f;
    lbl_1_data_0[10].z = 14.7f;
    lbl_1_data_0[11].x = 176.7f;
    lbl_1_data_0[11].y = 0.0f;
    lbl_1_data_0[11].z = 191.5f;
    lbl_1_data_0[12].x = -530.3f;
    lbl_1_data_0[12].y = 0.0f;
    lbl_1_data_0[12].z = -162.0f;
    lbl_1_data_0[13].x = -353.5f;
    lbl_1_data_0[13].y = 0.0f;
    lbl_1_data_0[13].z = 14.7f;
    lbl_1_data_0[14].x = -176.7f;
    lbl_1_data_0[14].y = 0.0f;
    lbl_1_data_0[14].z = 191.5f;
    lbl_1_data_0[15].x = 0.0f;
    lbl_1_data_0[15].y = 0.0f;
    lbl_1_data_0[15].z = 368.30002f;
    lbl_1_bss_10 = 140.0f;
}


#ifdef __MWERKS__
asm void fn_1_18D4(M735_EVRECV *recv, M735_EVMSG *msg)
{
    nofralloc
    subi r3, r3, 0x48
    b fn_1_CA0
}

asm M735_COMCTRL *fn_1_18DC(M735_EVRECV *recv, s16 del)
{
    nofralloc
    subi r3, r3, 0x48
    b fn_1_1264
}
#else
void fn_1_18D4(M735_EVRECV *recv, M735_EVMSG *msg)
{
    fn_1_CA0((M735_COMCTRL *)((u8 *)recv - 0x48), msg);
}

M735_COMCTRL *fn_1_18DC(M735_EVRECV *recv, s16 del)
{
    return fn_1_1264((M735_COMCTRL *)((u8 *)recv - 0x48), del);
}
#endif

ANIMDATA *fn_1_18E4(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    return anim;
}

M735_PTMF lbl_1_data_C0 = { 0, -1, fn_1_658 };
M735_PTMF lbl_1_data_E8 = { 0, -1, fn_1_760 };
M735_PTMF lbl_1_data_F4 = { 0, -1, fn_1_BE8 };
M735_PTMF lbl_1_data_100 = { 0, -1, fn_1_660 };
M735_PTMF lbl_1_data_10C = { 0, -1, fn_1_660 };
M735_PTMF lbl_1_data_118 = { 0, -1, fn_1_660 };
M735_PTMF lbl_1_data_124 = { 0, -1, fn_1_660 };
M735_PTMF lbl_1_data_130 = { 0, -1, fn_1_658 };
M735_PTMF lbl_1_data_13C = { 0, -1, fn_1_760 };
void *lbl_1_data_148[10] = { NULL, NULL, fn_1_1264, fn_1_570, fn_1_135C, NULL, NULL, fn_1_18DC, fn_1_18D4, fn_1_CA0 };
void *lbl_1_data_170[5] = { NULL, NULL, fn_1_1360, fn_1_10C, fn_1_135C };
void *lbl_1_data_184[5] = { NULL, NULL, fn_1_12F8, NULL, fn_1_135C };
/* ==== File 10 (0xBD54-0xF4B4): the players ==== */


extern void *lbl_1_data_CE0[];
extern M735_PTMF lbl_1_data_C20;
extern M735_PTMF lbl_1_data_C2C;
extern M735_PTMF lbl_1_data_C38;
extern M735_PTMF lbl_1_data_C44;
extern M735_PTMF lbl_1_data_C50;
extern M735_PTMF lbl_1_data_C5C;
extern M735_PTMF lbl_1_data_C68;
extern M735_PTMF lbl_1_data_C74;
extern M735_PTMF lbl_1_data_C80;
extern M735_PTMF lbl_1_data_C8C;
extern M735_PTMF lbl_1_data_C98;
extern M735_PTMF lbl_1_data_CA4;
extern M735_PTMF lbl_1_data_CB0;
extern M735_PTMF lbl_1_data_CBC;
extern M735_PTMF lbl_1_data_CC8;
extern M735_PTMF lbl_1_data_CD4;
extern HuVecF lbl_1_data_AE8[16];
extern HuVecF lbl_1_data_BC0[4];
extern float lbl_1_bss_10C;
extern float lbl_1_bss_130;

/* Whether a player's entry is inside the square of the given half size round a point. */
u8 fn_1_BD54(M735_BSIDE *side, HuVecF *at)
{
    if (side->pos.x > at->x + lbl_1_bss_10C) {
        return FALSE;
    }
    if (side->pos.x <= at->x - lbl_1_bss_10C) {
        return FALSE;
    }
    if (side->pos.z > at->z + lbl_1_bss_10C) {
        return FALSE;
    }
    if (side->pos.z <= at->z - lbl_1_bss_10C) {
        return FALSE;
    }
    return TRUE;
}

/* Sets motion no unless it is playing already (or always, with mode). */
static inline void M735_PlayerMotSet(M735_GPLAYER *player, s32 no, u8 mode, u8 once, float shift)
{
    s16 *mot;
    s16 motId;
    u32 attr;

    if (player->motNo != no || mode) {
        mot = (s16 *)fn_1_E8B0(&player->mots, no);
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
static inline void M735_PlayerActorReset(M735_GPLAYER *player)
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
    player->mgPlayer->actor->terminalVelY = 0.0f;
}

/* The time before each player is let go at the start. */
static const float lbl_1_rodata_888[4] = { 45.0f, 45.0f, 315.0f, 315.0f };

static const float lbl_1_rodata_944[4] = { 1.4f, 1.0f, 1.0f, 1.4f };

/* A player (0xA8; event id 1): an actor driven by a pad or the computer that runs onto the board
 * at the start, presses A to jump onto cells, and is flown back by its carrier when it falls. */
M735_GPLAYER *fn_1_BE04(M735_GPLAYER *player, s32 playerNo, s32 *order)
{
    M735_PLRPARAM param;
    M735_CTRL *ctrl;
    M735_CTRL *old;
    HuVecF *start;
    s32 i;

    fn_1_20CF8(&player->listener, 1);
    fn_1_1C43C(&player->recv);
    player->listener.vtbl = lbl_1_data_CE0;
    player->recv.vtbl = lbl_1_data_CE0 + 4;
    player->playerNo = playerNo;
    player->pressLimit = fn_1_2A800(50);
    player->unk40 = 0;
    player->ctrl = NULL;
    player->motNo = -1;
    M735_VecInit(&player->mots);
    player->unk80 = NULL;
    player->timer = 0;
    player->unk88 = 0;
    player->unk89 = 0;
    player->itemHook = CharModelItemHookGet(GwPlayerConf[player->playerNo].charNo, 2, 0);
    player->pressCount = 0;
    player->unk94 = 0;
    player->unk98 = 0.0f;
    for (i = 0; i < 4; i++) {
        if (player->playerNo == order[i]) {
            break;
        }
    }
    player->slot = i;
    player->team = i < 2 ? 0 : 1;
    player->timer = fn_1_2B84(lbl_1_rodata_944[player->slot]);
    player->charNo = GwPlayerConf[player->playerNo].charNo;
    fn_1_1C544(&player->recv, 0);
    M735_SETSTATE(player, lbl_1_data_C20);
    param.height = 150.0f;
    param.radius = 60.000004f;
    param.param = player->slot;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = fn_1_C4E8;
    param.correctHook = 0;
    player->mgPlayer = MgPlayerCreate(playerNo, (MGACTOR_PARAM *)&param, 2, 1, -1, NULL);
    player->modelId = player->mgPlayer->actor->mdlId;
    player->charId = player->mgPlayer->charNo;
    Hu3DModelShadowSet(player->modelId);
    Hu3DModelLayerSet(player->modelId, 2);
    CharEffectLayerSet(6);
    CharModelVoiceFlagSet(player->charNo, 1);
    Hu3DModelCameraSet(player->modelId, 1);
    player->pos.x = 0.0f;
    player->pos.y = 0.0f;
    player->pos.z = 0.0f;
    player->rot.x = 0.0f;
    player->rot.y = 0.0f;
    player->rot.z = 0.0f;
    start = &lbl_1_data_BC0[player->slot];
    player->pos.x = start->x;
    player->pos.y = start->y;
    player->pos.z = start->z;
    player->rotY = lbl_1_rodata_888[player->slot];
    player->unk30 = 0;
    MgActorPosSetHit(player->mgPlayer, &player->pos);
    Hu3DModelPosSetV(player->modelId, &player->pos);
    Hu3DModelRotSet(player->modelId, 0.0f, player->rotY, 0.0f);
    MgActorRotYSet(player->mgPlayer->actor, player->rotY);
    MgPlayerVibrateCreate(player->mgPlayer);
    MgPlayerDespawnSet(player->mgPlayer->actor);
    MgPlayerAttrSet(player->mgPlayer, 1);
    ctrl = fn_1_C41C(player, player->playerNo);
    if (player->ctrl != ctrl) {
        old = player->ctrl;
        if (old) {
            old = ((M735_CTRL *(*)(M735_CTRL *, s16))old->vtbl[2])(old, 1);
        }
        player->ctrl = ctrl;
    }
    player->mots.size = 0;
    fn_1_C770(player, 0xB00000);
    fn_1_C770(player, 0xB00001);
    fn_1_C770(player, 0xB00022);
    fn_1_C770(player, 0xAA0031);
    fn_1_C770(player, 0xB0001F);
    fn_1_C770(player, 0xB00010);
    MgActorColMaskSet(player->mgPlayer->actor, 0xFFFF);
    CharMotionDataClose(player->charId);
    MgPlayerColAttrSet(player->mgPlayer, 0x200);
    MgPlayerColAttrSet(player->mgPlayer, 0x10);
    MgPlayerColAttrSet(player->mgPlayer, 2);
    MgPlayerColAttrSet(player->mgPlayer, 0x40);
    MgPlayerColAttrSet(player->mgPlayer, 0x80);
    return player;
}

M735_GPLAYER *fn_1_C2DC(M735_GPLAYER *player, s16 del)
{
    M735_MODEL *model;
    M735_CTRL *ctrl;

    if (player) {
        player->listener.vtbl = lbl_1_data_CE0;
        player->recv.vtbl = lbl_1_data_CE0 + 4;
        MgPlayerColDisable(player->mgPlayer->actor);
        if (&player->unk80) {
            model = player->unk80;
            if (model) {
                if (model) {
                    fn_1_27070(model, -1);
                }
                fn_1_173F8(model);
            }
        }
        if (&player->mots && &player->mots && &player->mots && player->mots.data) {
            fn_1_173F8(player->mots.data);
        }
        if (&player->ctrl) {
            ctrl = player->ctrl;
            if (ctrl) {
                ctrl = ((M735_CTRL *(*)(M735_CTRL *, s16))ctrl->vtbl[2])(ctrl, 1);
            }
        }
        fn_1_1C458(&player->recv, 0);
        fn_1_20DD4(&player->listener, 0);
        if (del > 0) {
            fn_1_173F8(player);
        }
    }
    return player;
}

/* Makes the player's controller: the computer's or the pad's. */
M735_CTRL *fn_1_C41C(M735_GPLAYER *player, s32 playerNo)
{
    M735_COMCTRL *com;
    M735_PADCTRL *pad;

    if (GwPlayerConf[playerNo].type) {
        com = fn_1_172F8(sizeof(M735_COMCTRL));
        if (com) {
            com = fn_1_370(com, player, player->slot, GwPlayerConf[playerNo].comDif);
        }
        return &com->base;
    }
    else {
        pad = fn_1_172F8(sizeof(M735_PADCTRL));
        if (pad) {
            pad = fn_1_70(pad, player);
        }
        return &pad->base;
    }
}

/* The actor's narrow hook: a player bumped by another player. */
BOOL fn_1_C4E8(MGACTOR *actor, MGACTOR *other)
{
    if (other->attr != 0) {
        return FALSE;
    }
    else {
        M735_BOARD *board = lbl_1_bss_14;
        M735_GPLAYER *player = fn_1_6A48(board, other->mdlId);
        fn_1_C55C(player);
        return TRUE;
    }
}

/* Bumps now and then make a computer player press A. */
void fn_1_C55C(M735_GPLAYER *player)
{
    M735_BOARD *board = lbl_1_bss_14;
    M735_BSIDE *side = &board->sides[player->slot];

    if (!side->pressed) {
        player->pressCount++;
        if (player->pressCount >= player->pressLimit) {
            player->pressLimit = fn_1_2A800(30);
            player->pressCount = 0;
            side->pressed = 1;
        }
    }
}

/* Each frame: reads the controller, runs the state and follows the actor. */
void fn_1_C5F4(M735_GPLAYER *player)
{
    M735_CTRL *ctrl = player->ctrl;

    fn_1_0(ctrl);
    if (fn_1_171B0(&player->state)) {
        M735_CALLPTMF1(player->state, player);
    }
    fn_1_E0C8(player);
    MgActorPosGet(player->mgPlayer->actor, &player->pos);
    MgActorRotYGet(player->mgPlayer->actor, &player->rotY);
}

void fn_1_C684(M735_GPLAYER *player, s32 no, u8 mode, u8 once, float shift)
{
    M735_PlayerMotSet(player, no, mode, once, shift);
}

void fn_1_C770(M735_GPLAYER *player, u32 dataNum)
{
    s16 motId = CharMotionCreate(player->charId, dataNum);
    fn_1_E928(&player->mots, (s16 *)player->mots.data + player->mots.size, 1, &motId);
}

/* The player's event handler. */
void fn_1_C7E4(M735_GPLAYER *player, M735_EVMSG *msg)
{
    M735_BOARD *board = lbl_1_bss_14;
    M735_BSIDE *side = &board->sides[player->slot];

    switch (msg->p1) {
        case 0:
            MgPlayerSpawn(player->mgPlayer, &player->pos);
            M735_SETSTATE(player, lbl_1_data_C2C);
            break;
        case 3:
            MgPlayerAttrReset(player->mgPlayer, 1);
            MgActorColMaskSet(player->mgPlayer->actor, 0xFF00FF);
            break;
        case 4:
            board->unk168 = 1;
            MgPlayerAttrSet(player->mgPlayer, 1);
            break;
        case 5:
            player->timer = fn_1_2B84(0.5f);
            M735_SETSTATE(player, lbl_1_data_C38);
            break;
        case 6:
            if (side->won) {
                M735_PlayerMotSet(player, 4, 0, 1, 8.0f);
            }
            else {
                M735_PlayerMotSet(player, 3, 0, 1, 8.0f);
            }
            break;
    }
}

/* Out of play: hidden high above. */
void fn_1_CA54(M735_GPLAYER *player)
{
    fn_1_D3D8(player);
    player->pos.x = 0.0f;
    player->pos.y = 1000.0;
    player->pos.z = 0.0f;
    fn_1_D490(player);
    Hu3DModelPosSetV(player->modelId, &player->pos);
    fn_1_D418(player);
}

static const s32 lbl_1_rodata_978[2] = { 8, 6 };

/* The start: once let go, runs onto the board. */
void fn_1_CAE4(M735_GPLAYER *player)
{
    s32 cells[2];
    u8 done;
    HuVecF at;

    cells[0] = lbl_1_rodata_978[0];
    cells[1] = lbl_1_rodata_978[1];
    done = FALSE;
    if (player->timer > 0 && --player->timer == 0) {
        done = TRUE;
    }
    if (done) {
        MgPlayerModeSet(player->mgPlayer, 1);
        player->timer = fn_1_2B84(10.0f);
    }
    at = lbl_1_data_AE8[cells[player->slot / 2]];
    if (MgActorVecChase(player->mgPlayer, &at, 10.0f, 10.0f)) {
        M735_SETSTATE(player, lbl_1_data_C44);
    }
}

static const s32 lbl_1_rodata_984[4] = { 5, 10, 9, 6 };

/* Then runs to its starting cell. */
void fn_1_CC3C(M735_GPLAYER *player)
{
    s32 cells[4];
    HuVecF at;
    M735_BOARD *board;

    cells[0] = lbl_1_rodata_984[0];
    cells[1] = lbl_1_rodata_984[1];
    cells[2] = lbl_1_rodata_984[2];
    cells[3] = lbl_1_rodata_984[3];
    at = lbl_1_data_AE8[cells[player->slot]];
    board = lbl_1_bss_14;
    if (MgActorVecChase(player->mgPlayer, &at, 10.0f, 10.0f)) {
        board->unk150++;
        M735_SETSTATE(player, lbl_1_data_C50);
    }
}

/* Waits for all four, then stands. */
void fn_1_CD60(M735_GPLAYER *player)
{
    M735_BOARD *board = lbl_1_bss_14;

    if (board->unk150 == 4) {
        MgPlayerDespawnSet(player->mgPlayer->actor);
        M735_PlayerMotSet(player, 1, 0, 0, 8.0f);
        M735_SETSTATE(player, lbl_1_data_C5C);
    }
}

static const float lbl_1_rodata_898[4] = { 0.0f, 180.0f, 90.0f, 270.0f };

/* Turns to face its way, then is put in play. */
void fn_1_CE70(M735_GPLAYER *player)
{
    M735_BOARD *board = lbl_1_bss_14;

    Hu3DModelRotSet(player->modelId, 0.0f, lbl_1_rodata_898[player->slot], 0.0f);
    if (fn_1_E170(player, lbl_1_rodata_898[player->slot], 12.0f)) {
        M735_PlayerMotSet(player, 0, 0, 0, 8.0f);
        MgPlayerSpawn(player->mgPlayer, &player->pos);
        board->unk150++;
        M735_SETSTATE(player, lbl_1_data_C68);
    }
}

/* Waits for all four to turn. */
void fn_1_CFF0(M735_GPLAYER *player)
{
    M735_BOARD *board = lbl_1_bss_14;

    if (board->unk150 == 8) {
        player->timer = fn_1_2B84(0.25f);
        M735_SETSTATE(player, lbl_1_data_C74);
    }
}

/* A short wait, then play. */
void fn_1_D098(M735_GPLAYER *player)
{
    u8 done;

    MgPlayerModeSet(player->mgPlayer, 1);
    done = FALSE;
    if (player->timer > 0 && --player->timer == 0) {
        done = TRUE;
    }
    if (done) {
        MgPlayerModeSet(player->mgPlayer, 5);
        M735_SETSTATE(player, lbl_1_data_C80);
    }
}

/* At the end: waits, then stands. */
void fn_1_D14C(M735_GPLAYER *player)
{
    u8 done = FALSE;

    if (player->timer > 0 && --player->timer == 0) {
        done = TRUE;
    }
    if (done) {
        M735_PlayerMotSet(player, 1, 0, 0, 8.0f);
        M735_SETSTATE(player, lbl_1_data_C8C);
    }
}

/* Then turns to face the camera. */
void fn_1_D274(M735_GPLAYER *player)
{
    if (player->rotY >= 180.0f) {
        if (!fn_1_E170(player, 360.0f, 3.0f)) {
            return;
        }
    }
    else if (!fn_1_E170(player, 0.0f, 3.0f)) {
        return;
    }
    M735_PlayerMotSet(player, 0, 0, 0, 8.0f);
    M735_SETSTATE(player, lbl_1_data_C98);
}

void fn_1_D3D8(M735_GPLAYER *player)
{
    MgPlayerAttrSet(player->mgPlayer, 1);
    MgPlayerDespawnSet(player->mgPlayer->actor);
}

void fn_1_D418(M735_GPLAYER *player)
{
    M735_BOARD *board = lbl_1_bss_14;

    if (!board->unk168) {
        MgPlayerAttrReset(player->mgPlayer, 1);
    }
    MgPlayerSpawn(player->mgPlayer, &player->pos);
}

static const HuVecF lbl_1_rodata_9A8 = { 0.0f, 0.0f, 0.0f };

void fn_1_D490(M735_GPLAYER *player)
{
    M735_PlayerActorReset(player);
}

/* Playing: casts a shadow only above the floor; on falling below, waits for its carrier. */
void fn_1_D670(M735_GPLAYER *player)
{
    M735_BOARD *board = lbl_1_bss_14;
    M735_BSIDE *side = &board->sides[player->slot];
    M735_DLNODE *result;
    M735_DLNODE *end;

    if (player->pos.y <= 0.0f) {
        Hu3DModelShadowReset(player->modelId);
    }
    else {
        Hu3DModelShadowSet(player->modelId);
    }
    fn_1_E31C(player);
    if (player->pos.y <= -2500.0f) {
        board->sides[player->playerNo].pos.x = player->pos.x;
        board->sides[player->playerNo].pos.y = player->pos.y;
        board->sides[player->playerNo].pos.z = player->pos.z;
        Hu3DModelPosSetV(player->modelId, &player->pos);
        MgActorPosSetHit(player->mgPlayer, &player->pos);
        M735_PlayerActorReset(player);
        MgPlayerAttrSet(player->mgPlayer, 1);
        MgPlayerDespawnSet(player->mgPlayer->actor);
        end = &board->queue.head;
        fn_1_ECEC(&result, &board->queue, &end, &player->slot);
        M735_SETSTATE(player, lbl_1_data_CA4);
    }
}

/* Fallen: waits for its turn in the queue. */
void fn_1_D978(M735_GPLAYER *player)
{
    M735_BOARD *board = lbl_1_bss_14;
    M735_BSIDE *side = &board->sides[player->slot];

    if (side->unk20 == 1) {
        M735_SETSTATE(player, lbl_1_data_CB0);
    }
}

/* Turns with its carrier until it has picked it up. */
void fn_1_DA0C(M735_GPLAYER *player)
{
    M735_BOARD *board = lbl_1_bss_14;
    M735_BMARK *mark = &board->marks[player->slot];

    player->rotY = mark->unk1C;
    Hu3DModelRotSet(player->modelId, 0.0f, player->rotY, 0.0f);
    if (board->sides[player->slot].unk20 == 2) {
        M735_PlayerMotSet(player, 2, 0, 0, 8.0f);
        M735_SETSTATE(player, lbl_1_data_CBC);
    }
}

/* Carried: hangs under the carrier's hook; when let go, falls back into play. */
void fn_1_DB58(M735_GPLAYER *player)
{
    M735_BOARD *board = lbl_1_bss_14;
    M735_BMARK *mark = &board->marks[player->slot];
    HuVecF at = mark->pos;

    PSVECAdd(&at, &mark->unkC, &at);
    at.y -= 50.0f;
    at.x += 70.0 * sin(M_PI * mark->unk1C / 180.0);
    at.z += 70.0 * cos(M_PI * mark->unk1C / 180.0);
    player->pos.x = at.x;
    player->pos.y = at.y;
    player->pos.z = at.z;
    player->rotY = mark->unk1C;
    Hu3DModelPosSetV(player->modelId, &player->pos);
    Hu3DModelRotSet(player->modelId, 0.0f, player->rotY, 0.0f);
    if (board->sides[player->slot].unk20 == 0) {
        M735_PlayerMotSet(player, 0, 0, 0, 8.0f);
        M735_PlayerActorReset(player);
        MgPlayerSpawn(player->mgPlayer, &player->pos);
        MgActorRotYSet(player->mgPlayer->actor, mark->unk1C);
        MgPlayerModeSet(player->mgPlayer, 2);
        M735_SETSTATE(player, lbl_1_data_CC8);
    }
}

/* Dropped: back in play once it has landed. */
void fn_1_DF68(M735_GPLAYER *player)
{
    M735_BOARD *board = lbl_1_bss_14;

    if (fn_1_E020(player)) {
        if (!board->unk168) {
            MgPlayerAttrReset(player->mgPlayer, 1);
        }
        M735_SETSTATE(player, lbl_1_data_CD4);
    }
}

/* Whether the player is standing on something. */
u8 fn_1_E020(M735_GPLAYER *player)
{
    M735_BOARD *board = lbl_1_bss_14;
    M735_BSIDE *side = &board->sides[player->playerNo];

    if (fn_1_E0C8(player)) {
        return TRUE;
    }
    if (MgPlayerColAttrCheck(player->mgPlayer, 2)) {
        return TRUE;
    }
    return FALSE;
}

static const HuVecF lbl_1_rodata_9D8 = { 0.0f, 0.0f, 0.0f };

/* Whether there is ground under the player; the board is told. */
u8 fn_1_E0C8(M735_GPLAYER *player)
{
    M735_BOARD *board = lbl_1_bss_14;
    M735_BSIDE *side = &board->sides[player->slot];
    HuVecF normal = lbl_1_rodata_9D8;

    if (MgActorColNormalSet(player->mgPlayer->actor, &normal)) {
        side->done = 1;
        return TRUE;
    }
    side->done = 0;
    return FALSE;
}

/* Turns toward an angle by step a frame; true once there. */
u8 fn_1_E170(M735_GPLAYER *player, float rotY, float step)
{
    float rot = player->rotY;
    s32 i = 0;
    float d;
    float ad;

    while (!(rot >= 0.0f) && rot < 360.0f) {
        if (rot < 0.0f) {
            rot += 360.0f;
        }
        else {
            rot -= 360.0f;
        }
        i++;
    }
    player->rotY = rot;
    if (player->rotY > rotY) {
        player->rotY -= step;
    }
    else {
        player->rotY += step;
    }
    Hu3DModelRotSet(player->modelId, 0.0f, player->rotY, 0.0f);
    MgActorRotYSet(player->mgPlayer->actor, player->rotY);
    d = player->rotY - rotY;
    ad = d < 0.0f ? -d : d;
    if (ad < step) {
        return TRUE;
    }
    return FALSE;
}

static const HuVecF lbl_1_rodata_9E4 = { 0.0f, 0.0f, 0.0f };

/* Pushes the player away from the carriers. */
void fn_1_E31C(M735_GPLAYER *player)
{
    M735_BOARD *board = lbl_1_bss_14;
    M735_BSIDE *side = &board->sides[player->playerNo];
    s32 i;
    M735_BMARK *mark;
    float dist;
    HuVecF dir;

    for (i = 0; i < 4; i++) {
        mark = &board->marks[i];
        dist = sqrtf(PSVECSquareDistance(&side->pos, &mark->pos));
        dir = lbl_1_rodata_9E4;
        PSVECSubtract(&side->pos, &mark->pos, &dir);
        if (dir.x != 0.0f && dir.y != 0.0f && dir.z != 0.0f) {
            PSVECNormalize(&dir, &dir);
            PSVECScale(&dir, &dir, 10.0f);
        }
        if (dist < lbl_1_bss_130) {
            player->mgPlayer->actor->velY = 0.0f;
            {
                HuVecF d = dir;
                PSVECAdd(&player->pos, &d, &player->pos);
            }
            MgActorPosSet(player->mgPlayer->actor, &player->pos);
            Hu3DModelPosSetV(player->modelId, &player->pos);
        }
    }
}

M735_MODEL **fn_1_E614(M735_MODEL **slot, s16 del)
{
    M735_MODEL *model;

    if (slot) {
        model = *slot;
        if (model) {
            if (model) {
                fn_1_27070(model, -1);
            }
            fn_1_173F8(model);
        }
        if (del > 0) {
            fn_1_173F8(slot);
        }
    }
    return slot;
}

M735_VECTOR *fn_1_E690(M735_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_173F8(vec->data);
        }
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

M735_VECTOR *fn_1_E724(M735_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_173F8(vec->data);
        }
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

M735_LISTENER **fn_1_E7B0(M735_LISTENER **ptr, s16 del)
{
    M735_LISTENER *obj;

    if (ptr) {
        obj = *ptr;
        if (obj) {
            obj = ((M735_LISTENER *(*)(M735_LISTENER *, s16))obj->vtbl[2])(obj, 1);
        }
        if (del > 0) {
            fn_1_173F8(ptr);
        }
    }
    return ptr;
}

M735_VECTOR *fn_1_E82C(M735_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M735_VecData(vec)) {
            M735_VecFree(vec);
        }
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

/* vector<s16>::at */
s16 *fn_1_E8B0(M735_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M735_STDERR, "vector::at index out of range");
        fn_800F6464();
    }
    return (s16 *)vec->data + i;
}

/* vector<s16>::insert */
void fn_1_E928(M735_VECTOR *vec, s16 *pos, s32 num, s16 *value)
{
    M735_VectorInsert(vec, pos, num, value, sizeof(s16), 0x7FFFFFFF);
}

void fn_1_ECD8(M735_GPLAYER *player) { }

/* list<s32>::insert(pos, value) */
M735_DLNODE **fn_1_ECEC(M735_DLNODE **result, M735_DLIST *list, M735_DLNODE **pos, s32 *value)
{
    M735_QNODE *node;
    M735_QNODE *held;
    M735_DLNODE *at;
    s32 *v;

    node = fn_1_172F8(sizeof(M735_QNODE));
    if (node == NULL) {
        fprintf(M735_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    held = node;
    v = &held->value;
    if (v) {
        *v = *value;
    }
    node = held;
    held = NULL;
    at = *pos;
    at->prev->next = &node->link;
    node->link.prev = at->prev;
    at->prev = &node->link;
    node->link.next = at;
    list->size++;
    *result = &node->link;
    if (held) {
        fn_1_173F8(held);
    }
    return result;
}

void *fn_1_EE60(void **owner, s16 del)
{
    if (owner) {
        if (*owner) {
            fn_1_173F8(*owner);
        }
        if (del > 0) {
            fn_1_173F8(owner);
        }
    }
    return owner;
}

float lbl_1_bss_108;
float lbl_1_bss_10C;
float lbl_1_bss_110;
float lbl_1_bss_114;
float lbl_1_bss_118;
s32 lbl_1_bss_11C;
s32 lbl_1_bss_120;
s32 lbl_1_bss_124;
float lbl_1_bss_130;
HuVecF lbl_1_data_AE8[16] = { { 0.0f, 0.0f, -692.3f }, { 176.7f, 0.0f, -515.5f }, { 353.5f, 0.0f, -338.7f }, { 530.3f, 0.0f, -162.0f }, { -176.7f, 0.0f, -515.5f }, { 0.0f, 0.0f, -338.7f }, { 176.7f, 0.0f, -162.0f }, { 353.5f, 0.0f, 14.7f }, { -353.5f, 0.0f, -338.7f }, { -176.7f, 0.0f, -162.0f }, { 0.0f, 0.0f, 14.7f }, { 176.7f, 0.0f, 191.5f }, { -530.3f, 0.0f, -162.0f }, { -353.5f, 0.0f, 14.7f }, { -176.7f, 0.0f, 191.5f }, { 0.0f, 0.0f, 368.30002f } };
/* The players' motions (unused here: the player loads them by number). */
u32 lbl_1_data_BA8[6] = { 0xB00000, 0xB00001, 0xB00022, 0xAA0031, 0xB0001F, 0xB00010 };
HuVecF lbl_1_data_BC0[4] = { { -1000.0f, 0.0f, -1000.0f }, { -850.0f, 0.0f, -850.0f }, { 850.0f, 0.0f, -850.0f }, { 1000.0f, 0.0f, -1000.0f } };
HuVecF lbl_1_data_BF0[4] = { { -1500.0f, 600.0f, -338.7f }, { 1500.0f, 600.0f, -338.7f }, { -1500.0f, 600.0f, 14.7f }, { 1500.0f, 600.0f, 14.7f } };

void fn_1_EEF8(void)
{
    lbl_1_bss_108 = 0.27240694f;
    lbl_1_bss_10C = 150.0f;
    lbl_1_bss_110 = 30.000002f;
    lbl_1_bss_114 = 100.0f;
    lbl_1_data_AE8[0].x = 0.0f;
    lbl_1_data_AE8[0].y = 0.0f;
    lbl_1_data_AE8[0].z = -692.3f;
    lbl_1_data_AE8[1].x = 176.7f;
    lbl_1_data_AE8[1].y = 0.0f;
    lbl_1_data_AE8[1].z = -515.5f;
    lbl_1_data_AE8[2].x = 353.5f;
    lbl_1_data_AE8[2].y = 0.0f;
    lbl_1_data_AE8[2].z = -338.7f;
    lbl_1_data_AE8[3].x = 530.3f;
    lbl_1_data_AE8[3].y = 0.0f;
    lbl_1_data_AE8[3].z = -162.0f;
    lbl_1_data_AE8[4].x = -176.7f;
    lbl_1_data_AE8[4].y = 0.0f;
    lbl_1_data_AE8[4].z = -515.5f;
    lbl_1_data_AE8[5].x = 0.0f;
    lbl_1_data_AE8[5].y = 0.0f;
    lbl_1_data_AE8[5].z = -338.7f;
    lbl_1_data_AE8[6].x = 176.7f;
    lbl_1_data_AE8[6].y = 0.0f;
    lbl_1_data_AE8[6].z = -162.0f;
    lbl_1_data_AE8[7].x = 353.5f;
    lbl_1_data_AE8[7].y = 0.0f;
    lbl_1_data_AE8[7].z = 14.7f;
    lbl_1_data_AE8[8].x = -353.5f;
    lbl_1_data_AE8[8].y = 0.0f;
    lbl_1_data_AE8[8].z = -338.7f;
    lbl_1_data_AE8[9].x = -176.7f;
    lbl_1_data_AE8[9].y = 0.0f;
    lbl_1_data_AE8[9].z = -162.0f;
    lbl_1_data_AE8[10].x = 0.0f;
    lbl_1_data_AE8[10].y = 0.0f;
    lbl_1_data_AE8[10].z = 14.7f;
    lbl_1_data_AE8[11].x = 176.7f;
    lbl_1_data_AE8[11].y = 0.0f;
    lbl_1_data_AE8[11].z = 191.5f;
    lbl_1_data_AE8[12].x = -530.3f;
    lbl_1_data_AE8[12].y = 0.0f;
    lbl_1_data_AE8[12].z = -162.0f;
    lbl_1_data_AE8[13].x = -353.5f;
    lbl_1_data_AE8[13].y = 0.0f;
    lbl_1_data_AE8[13].z = 14.7f;
    lbl_1_data_AE8[14].x = -176.7f;
    lbl_1_data_AE8[14].y = 0.0f;
    lbl_1_data_AE8[14].z = 191.5f;
    lbl_1_data_AE8[15].x = 0.0f;
    lbl_1_data_AE8[15].y = 0.0f;
    lbl_1_data_AE8[15].z = 368.30002f;
    lbl_1_bss_118 = 140.0f;
    lbl_1_bss_11C = fn_1_30F4(2);
    lbl_1_bss_120 = fn_1_2B98(3.5);
    lbl_1_bss_124 = fn_1_2B98(3.5);
    lbl_1_data_BC0[0].x = -1000.0f;
    lbl_1_data_BC0[0].z = -1000.0f;
    lbl_1_data_BC0[1].x = -850.0f;
    lbl_1_data_BC0[1].z = -850.0f;
    lbl_1_data_BC0[2].x = 850.0f;
    lbl_1_data_BC0[2].z = -850.0f;
    lbl_1_data_BC0[3].x = 1000.0f;
    lbl_1_data_BC0[3].z = -1000.0f;
    lbl_1_data_BF0[0].x = -1500.0f;
    lbl_1_data_BF0[0].y = 600.0f;
    lbl_1_data_BF0[0].z = -338.7f;
    lbl_1_data_BF0[1].x = 1500.0f;
    lbl_1_data_BF0[1].y = 600.0f;
    lbl_1_data_BF0[1].z = -338.7f;
    lbl_1_data_BF0[2].x = -1500.0f;
    lbl_1_data_BF0[2].y = 600.0f;
    lbl_1_data_BF0[2].z = 14.7f;
    lbl_1_data_BF0[3].x = 1500.0f;
    lbl_1_data_BF0[3].y = 600.0f;
    lbl_1_data_BF0[3].z = 14.7f;
    lbl_1_bss_130 = 100.0f;
}


#ifdef __MWERKS__
asm void fn_1_ECDC(M735_EVRECV *recv, M735_EVMSG *msg)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_C7E4
}

asm M735_GPLAYER *fn_1_ECE4(M735_EVRECV *recv, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_C2DC
}
#else
void fn_1_ECDC(M735_EVRECV *recv, M735_EVMSG *msg)
{
    fn_1_C7E4((M735_GPLAYER *)((u8 *)recv - 0x10), msg);
}

M735_GPLAYER *fn_1_ECE4(M735_EVRECV *recv, s16 del)
{
    return fn_1_C2DC((M735_GPLAYER *)((u8 *)recv - 0x10), del);
}
#endif

M735_PTMF lbl_1_data_C20 = { 0, -1, fn_1_ECD8 };
M735_PTMF lbl_1_data_C2C = { 0, -1, fn_1_CAE4 };
M735_PTMF lbl_1_data_C38 = { 0, -1, fn_1_D14C };
M735_PTMF lbl_1_data_C44 = { 0, -1, fn_1_CC3C };
M735_PTMF lbl_1_data_C50 = { 0, -1, fn_1_CD60 };
M735_PTMF lbl_1_data_C5C = { 0, -1, fn_1_CE70 };
M735_PTMF lbl_1_data_C68 = { 0, -1, fn_1_CFF0 };
M735_PTMF lbl_1_data_C74 = { 0, -1, fn_1_D098 };
M735_PTMF lbl_1_data_C80 = { 0, -1, fn_1_D670 };
M735_PTMF lbl_1_data_C8C = { 0, -1, fn_1_D274 };
M735_PTMF lbl_1_data_C98 = { 0, -1, fn_1_ECD8 };
M735_PTMF lbl_1_data_CA4 = { 0, -1, fn_1_D978 };
M735_PTMF lbl_1_data_CB0 = { 0, -1, fn_1_DA0C };
M735_PTMF lbl_1_data_CBC = { 0, -1, fn_1_DB58 };
M735_PTMF lbl_1_data_CC8 = { 0, -1, fn_1_DF68 };
M735_PTMF lbl_1_data_CD4 = { 0, -1, fn_1_D670 };
void *lbl_1_data_CE0[9] = { NULL, NULL, fn_1_C2DC, fn_1_C5F4, NULL, NULL, fn_1_ECE4, fn_1_ECDC, fn_1_C7E4 };
/* ==== File 11 (0xF668-0xFF48): the camera ==== */

/* The camera (0x54; event id 6): sets the camera and fogs the far layer. */

extern void *lbl_1_data_E38[];
extern M735_PTMF lbl_1_data_E20;
extern M735_PTMF lbl_1_data_E2C;

ANIMDATA *fn_1_F668(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    HuSprAnimLock(anim);
    return anim;
}

/* The camera layer hook: no fog on layer 0, fog on the others. */
void fn_1_F6B4(s16 cam, s16 layer, void *data)
{
    HU3D_CAMERA *camera;
    GXColor color;

    switch (layer) {
        case 0:
            Hu3DFogClear();
            break;
        default:
            Hu3DFogSet(3000.0f, 15000.0f, 0x10, 0x18, 0x28);
            break;
    }
    camera = &Hu3DCamera[cam];
    color = FogData.fogColor;
    GXSetFog(FogData.fogType, FogData.fogStart, FogData.fogEnd, camera->near, camera->far, color);
}

static const M735_CAMQUAT lbl_1_rodata_AD0 = { { 1030.7788f, 708.6407f, 1001.5154f }, { -0.19246276f, 0.37784466f, 0.08061761f, 0.902049f } };

M735_VIEW *fn_1_F7A8(M735_VIEW *view)
{
    fn_1_20CF8(&view->listener, 6);
    fn_1_1C43C(&view->recv);
    view->listener.vtbl = lbl_1_data_E38;
    view->recv.vtbl = lbl_1_data_E38 + 4;
    fn_1_1B5BC(&view->dbg);
    view->unk3C = 0;
    view->modelId = -1;
    M735_SETSTATE(view, lbl_1_data_E20);
    fn_1_1C544(&view->recv, 0);
    Hu3DCameraCreate(1);
    Hu3DBGColorSet(0, 0, 0);
    fn_1_23398();
    fn_1_23418(0, 0, fn_1_F6B4, NULL);
    fn_1_23418(0, 1, fn_1_F6B4, NULL);
    fn_1_19C40(&view->dbg.cam, (M735_CAMQUAT *)&lbl_1_rodata_AD0);
    return view;
}

M735_VIEW *fn_1_F8BC(M735_VIEW *view, s16 del)
{
    if (view) {
        view->listener.vtbl = lbl_1_data_E38;
        view->recv.vtbl = lbl_1_data_E38 + 4;
        fn_1_233DC();
        fn_1_1C458(&view->recv, 0);
        fn_1_20DD4(&view->listener, 0);
        if (del > 0) {
            fn_1_173F8(view);
        }
    }
    return view;
}

void fn_1_F940(M735_VIEW *view)
{
    if (fn_1_171B0(&view->state)) {
        M735_CALLPTMF1(view->state, view);
    }
}

void fn_1_F988(M735_VIEW *view) { }

void fn_1_F98C(M735_VIEW *view)
{
    Hu3DModelKill(view->modelId);
    M735_SETSTATE(view, lbl_1_data_E2C);
}

void fn_1_F9F8(M735_VIEW *view) { }

void fn_1_F9FC(M735_VIEW *view) { }

void fn_1_FA00(M735_VIEW *view) { }

void fn_1_FA04(M735_VIEW *view, M735_EVMSG *msg) { }

void fn_1_FA08(M735_VIEW *view)
{
    Hu3DModelKill(view->modelId);
}

float lbl_1_bss_138;
float lbl_1_bss_13C;
float lbl_1_bss_140;
float lbl_1_bss_144;
float lbl_1_bss_148;
HuVecF lbl_1_data_D60[16] = { { 0.0f, 0.0f, -692.3f }, { 176.7f, 0.0f, -515.5f }, { 353.5f, 0.0f, -338.7f }, { 530.3f, 0.0f, -162.0f }, { -176.7f, 0.0f, -515.5f }, { 0.0f, 0.0f, -338.7f }, { 176.7f, 0.0f, -162.0f }, { 353.5f, 0.0f, 14.7f }, { -353.5f, 0.0f, -338.7f }, { -176.7f, 0.0f, -162.0f }, { 0.0f, 0.0f, 14.7f }, { 176.7f, 0.0f, 191.5f }, { -530.3f, 0.0f, -162.0f }, { -353.5f, 0.0f, 14.7f }, { -176.7f, 0.0f, 191.5f }, { 0.0f, 0.0f, 368.30002f } };

void fn_1_FA3C(void)
{
    lbl_1_bss_138 = 0.27240694f;
    lbl_1_bss_13C = 150.0f;
    lbl_1_bss_140 = 30.000002f;
    lbl_1_bss_144 = 100.0f;
    lbl_1_data_D60[0].x = 0.0f;
    lbl_1_data_D60[0].y = 0.0f;
    lbl_1_data_D60[0].z = -692.3f;
    lbl_1_data_D60[1].x = 176.7f;
    lbl_1_data_D60[1].y = 0.0f;
    lbl_1_data_D60[1].z = -515.5f;
    lbl_1_data_D60[2].x = 353.5f;
    lbl_1_data_D60[2].y = 0.0f;
    lbl_1_data_D60[2].z = -338.7f;
    lbl_1_data_D60[3].x = 530.3f;
    lbl_1_data_D60[3].y = 0.0f;
    lbl_1_data_D60[3].z = -162.0f;
    lbl_1_data_D60[4].x = -176.7f;
    lbl_1_data_D60[4].y = 0.0f;
    lbl_1_data_D60[4].z = -515.5f;
    lbl_1_data_D60[5].x = 0.0f;
    lbl_1_data_D60[5].y = 0.0f;
    lbl_1_data_D60[5].z = -338.7f;
    lbl_1_data_D60[6].x = 176.7f;
    lbl_1_data_D60[6].y = 0.0f;
    lbl_1_data_D60[6].z = -162.0f;
    lbl_1_data_D60[7].x = 353.5f;
    lbl_1_data_D60[7].y = 0.0f;
    lbl_1_data_D60[7].z = 14.7f;
    lbl_1_data_D60[8].x = -353.5f;
    lbl_1_data_D60[8].y = 0.0f;
    lbl_1_data_D60[8].z = -338.7f;
    lbl_1_data_D60[9].x = -176.7f;
    lbl_1_data_D60[9].y = 0.0f;
    lbl_1_data_D60[9].z = -162.0f;
    lbl_1_data_D60[10].x = 0.0f;
    lbl_1_data_D60[10].y = 0.0f;
    lbl_1_data_D60[10].z = 14.7f;
    lbl_1_data_D60[11].x = 176.7f;
    lbl_1_data_D60[11].y = 0.0f;
    lbl_1_data_D60[11].z = 191.5f;
    lbl_1_data_D60[12].x = -530.3f;
    lbl_1_data_D60[12].y = 0.0f;
    lbl_1_data_D60[12].z = -162.0f;
    lbl_1_data_D60[13].x = -353.5f;
    lbl_1_data_D60[13].y = 0.0f;
    lbl_1_data_D60[13].z = 14.7f;
    lbl_1_data_D60[14].x = -176.7f;
    lbl_1_data_D60[14].y = 0.0f;
    lbl_1_data_D60[14].z = 191.5f;
    lbl_1_data_D60[15].x = 0.0f;
    lbl_1_data_D60[15].y = 0.0f;
    lbl_1_data_D60[15].z = 368.30002f;
    lbl_1_bss_148 = 140.0f;
}


#ifdef __MWERKS__
asm void fn_1_FF38(M735_EVRECV *recv, M735_EVMSG *msg)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_FA04
}

asm M735_VIEW *fn_1_FF40(M735_EVRECV *recv, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_F8BC
}
#else
void fn_1_FF38(M735_EVRECV *recv, M735_EVMSG *msg)
{
    fn_1_FA04((M735_VIEW *)((u8 *)recv - 0x10), msg);
}

M735_VIEW *fn_1_FF40(M735_EVRECV *recv, s16 del)
{
    return fn_1_F8BC((M735_VIEW *)((u8 *)recv - 0x10), del);
}
#endif

M735_PTMF lbl_1_data_E20 = { 0, -1, fn_1_F988 };
M735_PTMF lbl_1_data_E2C = { 0, -1, fn_1_F988 };
void *lbl_1_data_E38[10] = { NULL, NULL, fn_1_F8BC, fn_1_F940, NULL, NULL, fn_1_FF40, fn_1_FF38, fn_1_FA04, NULL };
/* ==== File 12 (0xFF48-0x10FE0): the round timer and the team scores ==== */

/* The round timer (0x1C; lbl_1_bss_3C): a listener on the library's listener list with the
 * minigame timer. */

/* The team scores (0x30; lbl_1_bss_38): a score box with both players' faces and the number of
 * cells for each team. */

extern void *lbl_1_data_F44[];
extern void *lbl_1_data_F68[];
extern void *lbl_1_data_F90[];
extern M735_PTMF lbl_1_data_F20;
extern M735_PTMF lbl_1_data_F2C;
extern M735_PTMF lbl_1_data_F38;
extern M735_LINKNODE lbl_1_bss_1AC;

void *lbl_1_bss_3C;
M735_TEAMSCORE *lbl_1_bss_38;

ANIMDATA *fn_1_FF48(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    return anim;
}

M735_TIMEROBJ *fn_1_FF8C(M735_TIMEROBJ *t)
{
    fn_1_252C0(&t->listener.node);
    t->listener.vtbl = lbl_1_data_F90;
    t->listener.eventId = 0;
    fn_1_25384(&t->listener.node, &lbl_1_bss_1AC);
    fn_1_1C43C(&t->recv);
    lbl_1_bss_3C = &t->timer ? t : NULL;
    t->listener.vtbl = lbl_1_data_F68;
    t->recv.vtbl = lbl_1_data_F68 + 5;
    t->started = 0;
    fn_1_1C544(&t->recv, 0);
    return t;
}

M735_TIMEROBJ *fn_1_10058(M735_TIMEROBJ *t, s16 del)
{
    if (t) {
        t->listener.vtbl = lbl_1_data_F68;
        t->recv.vtbl = lbl_1_data_F68 + 5;
        MgTimerKill(t->timer);
        if (&t->timer) {
            lbl_1_bss_3C = NULL;
        }
        fn_1_1C458(&t->recv, 0);
        if (t) {
            t->listener.vtbl = lbl_1_data_F90;
            if (t) {
                fn_1_252CC(&t->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_173F8(t);
        }
    }
    return t;
}

void fn_1_10118(M735_TIMEROBJ *t) { }

void fn_1_1011C(M735_TIMEROBJ *t) { }

/* Makes the minigame timer: 30 seconds. */
static inline void M735_TimerStart(M735_TIMEROBJ *t)
{
    M735_SCOREBOX box;

    t->timer = MgTimerCreate(0);
    MgTimerParamSet(t->timer, 1800, 0, 0);
    MgTimerBackColorSet(t->timer, 0, 0, 0);
    MgTimerRecordDispOn(t->timer);
    fn_1_2B37C(&box, 50, 50);
    fn_1_2B668(&box, -1);
    t->started = 1;
}

void fn_1_10120(M735_TIMEROBJ *t)
{
    M735_TimerStart(t);
}

/* TRUE once the timer has run out. */
u8 fn_1_101A8(M735_TIMEROBJ *t)
{
    u8 done = 0;
    if (MgTimerDoneCheck(t->timer) && t->started) {
        done = 1;
    }
    return done;
}

/* The timer's event handler: start it, or stop it. */
void fn_1_10200(M735_TIMEROBJ *t, M735_EVMSG *msg)
{
    switch (msg->p1) {
        case 2:
            break;
        case 3:
            M735_TimerStart(t);
            MgTimerModeOnSet(t->timer, 1);
            break;
        case 4:
            if (!t->timer->stopF) {
                t->timer->stopF = 1;
                t->timer->mode = 1;
            }
            break;
    }
}

/* Where each team's box goes. */
static const s32 lbl_1_rodata_B90[2][2] = { { 0, 0 }, { 576, 0 } };

M735_TEAMSCORE *fn_1_102F0(M735_TEAMSCORE *ts)
{
    M735_BOARD *board;
    s32 pos[2][2];
    s32 team;
    s32 n;
    s32 i;
    M735_BSIDE *side;
    u8 chars[4];
    M735_SCOREBOX **slot;
    M735_SCOREBOX *box;
    M735_SCOREBOX *old;
    MGSCORE *score;
    float x;
    float sx;

    fn_1_20CF8(&ts->listener, 0);
    fn_1_1C43C(&ts->recv);
    lbl_1_bss_38 = ts->boxes ? ts : NULL;
    ts->listener.vtbl = lbl_1_data_F44;
    ts->recv.vtbl = lbl_1_data_F44 + 4;
    __construct_array(ts->boxes, fn_1_10A90, fn_1_10A14, sizeof(M735_SCOREBOX *), 2);
    fn_1_1C544(&ts->recv, 0);
    board = lbl_1_bss_14;
    pos[0][0] = lbl_1_rodata_B90[0][0];
    pos[0][1] = lbl_1_rodata_B90[0][1];
    pos[1][0] = lbl_1_rodata_B90[1][0];
    pos[1][1] = lbl_1_rodata_B90[1][1];
    for (team = 0; team < 2; team++) {
        n = 0;
        for (i = 0; i < 4; i++) {
            side = &board->sides[i];
            if (side->owner == team) {
                chars[n] = side->unk1C;
                n++;
            }
        }
        slot = &ts->boxes[team];
        box = fn_1_172F8(0x2C);
        if (box) {
            box = fn_1_2B4EC(box, 40, 48, chars, 2);
        }
        if (*slot != box) {
            old = *slot;
            if (old) {
                old = ((M735_SCOREBOX *(*)(M735_SCOREBOX *, s16))(*(void ***)old)[2])(old, 1);
            }
            *slot = box;
        }
        fn_1_2B868(*slot, pos[team][0], pos[team][1]);
        fn_1_2BC20(*slot, team);
        fn_1_2BC60(*slot, 1.0f);
        score = MgScoreCreate(0xBA001A, -1, 1);
        ts->scores[team] = score;
        sx = (fn_1_2B7F8(*slot) - 40) * 0.5f;
        x = score->digitW * 0.5f + (sx + fn_1_2B6D4(*slot));
        MgScoreDigitNumSet(score, 2);
        MgScoreColorSet(score, 0xFF, 0xD8, 0x15);
        MgScorePosSet(score, x, fn_1_2B6CC(*slot));
        MgScoreDispOff(score);
        MgScoreDispOn(score);
    }
    M735_SETSTATE(ts, lbl_1_data_F20);
    return ts;
}

M735_TEAMSCORE *fn_1_10688(M735_TEAMSCORE *ts, s16 del)
{
    if (ts) {
        ts->listener.vtbl = lbl_1_data_F44;
        ts->recv.vtbl = lbl_1_data_F44 + 4;
        __destroy_arr(ts->boxes, fn_1_10A14, sizeof(M735_SCOREBOX *), 2);
        if (ts->boxes) {
            lbl_1_bss_38 = NULL;
        }
        fn_1_1C458(&ts->recv, 0);
        fn_1_20DD4(&ts->listener, 0);
        if (del > 0) {
            fn_1_173F8(ts);
        }
    }
    return ts;
}

void fn_1_1073C(M735_TEAMSCORE *ts)
{
    if (fn_1_171B0(&ts->state)) {
        M735_CALLPTMF1(ts->state, ts);
    }
}

void fn_1_10784(M735_TEAMSCORE *ts) { }

void fn_1_10788(M735_TEAMSCORE *ts)
{
    M735_SETSTATE(ts, lbl_1_data_F2C);
}

/* Playing: shows each team's cell count. */
void fn_1_107CC(M735_TEAMSCORE *ts)
{
    M735_BOARD *board = lbl_1_bss_14;
    s32 i;

    for (i = 0; i < 2; i++) {
        MgScoreValueIntSet(ts->scores[i], board->score[i]);
    }
}

/* The scores' event handler: at the start of the round, starts counting. */
void fn_1_10840(M735_TEAMSCORE *ts, M735_EVMSG *msg)
{
    switch (msg->p1) {
        case 3:
            M735_SETSTATE(ts, lbl_1_data_F38);
            break;
    }
}

void *fn_1_10894(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_3C = NULL;
        if (del > 0) {
            fn_1_173F8(obj);
        }
    }
    return obj;
}

void *fn_1_108F0(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_38 = NULL;
        if (del > 0) {
            fn_1_173F8(obj);
        }
    }
    return obj;
}

/* A listener on the library's listener list (the base of the round timer). */
M735_LISTENER *fn_1_1094C(M735_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_F90;
        if (obj) {
            fn_1_252CC(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_173F8(obj);
        }
    }
    return obj;
}

M735_LINKNODE *fn_1_109B8(M735_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_252CC(node, 0);
        if (del > 0) {
            fn_1_173F8(node);
        }
    }
    return node;
}

void fn_1_10A10(M735_LISTENER *obj) { }

/* auto_ptr<score box>: deletes the box. */
M735_SCOREBOX **fn_1_10A14(M735_SCOREBOX **ptr, s16 del)
{
    M735_SCOREBOX *obj;

    if (ptr) {
        obj = *ptr;
        if (obj) {
            obj = ((M735_SCOREBOX *(*)(M735_SCOREBOX *, s16))(*(void ***)obj)[2])(obj, 1);
        }
        if (del > 0) {
            fn_1_173F8(ptr);
        }
    }
    return ptr;
}

/* auto_ptr<score box>: starts empty. */
void fn_1_10A90(M735_SCOREBOX **ptr)
{
    fn_1_10ABC(ptr, NULL);
}

void fn_1_10ABC(M735_SCOREBOX **ptr, M735_SCOREBOX *obj)
{
    *ptr = obj;
}

float lbl_1_bss_150;
float lbl_1_bss_154;
float lbl_1_bss_158;
float lbl_1_bss_15C;
float lbl_1_bss_160;
HuVecF lbl_1_data_E60[16] = { { 0.0f, 0.0f, -692.3f }, { 176.7f, 0.0f, -515.5f }, { 353.5f, 0.0f, -338.7f }, { 530.3f, 0.0f, -162.0f }, { -176.7f, 0.0f, -515.5f }, { 0.0f, 0.0f, -338.7f }, { 176.7f, 0.0f, -162.0f }, { 353.5f, 0.0f, 14.7f }, { -353.5f, 0.0f, -338.7f }, { -176.7f, 0.0f, -162.0f }, { 0.0f, 0.0f, 14.7f }, { 176.7f, 0.0f, 191.5f }, { -530.3f, 0.0f, -162.0f }, { -353.5f, 0.0f, 14.7f }, { -176.7f, 0.0f, 191.5f }, { 0.0f, 0.0f, 368.30002f } };

void fn_1_10AC4(void)
{
    lbl_1_bss_150 = 0.27240694f;
    lbl_1_bss_154 = 150.0f;
    lbl_1_bss_158 = 30.000002f;
    lbl_1_bss_15C = 100.0f;
    lbl_1_data_E60[0].x = 0.0f;
    lbl_1_data_E60[0].y = 0.0f;
    lbl_1_data_E60[0].z = -692.3f;
    lbl_1_data_E60[1].x = 176.7f;
    lbl_1_data_E60[1].y = 0.0f;
    lbl_1_data_E60[1].z = -515.5f;
    lbl_1_data_E60[2].x = 353.5f;
    lbl_1_data_E60[2].y = 0.0f;
    lbl_1_data_E60[2].z = -338.7f;
    lbl_1_data_E60[3].x = 530.3f;
    lbl_1_data_E60[3].y = 0.0f;
    lbl_1_data_E60[3].z = -162.0f;
    lbl_1_data_E60[4].x = -176.7f;
    lbl_1_data_E60[4].y = 0.0f;
    lbl_1_data_E60[4].z = -515.5f;
    lbl_1_data_E60[5].x = 0.0f;
    lbl_1_data_E60[5].y = 0.0f;
    lbl_1_data_E60[5].z = -338.7f;
    lbl_1_data_E60[6].x = 176.7f;
    lbl_1_data_E60[6].y = 0.0f;
    lbl_1_data_E60[6].z = -162.0f;
    lbl_1_data_E60[7].x = 353.5f;
    lbl_1_data_E60[7].y = 0.0f;
    lbl_1_data_E60[7].z = 14.7f;
    lbl_1_data_E60[8].x = -353.5f;
    lbl_1_data_E60[8].y = 0.0f;
    lbl_1_data_E60[8].z = -338.7f;
    lbl_1_data_E60[9].x = -176.7f;
    lbl_1_data_E60[9].y = 0.0f;
    lbl_1_data_E60[9].z = -162.0f;
    lbl_1_data_E60[10].x = 0.0f;
    lbl_1_data_E60[10].y = 0.0f;
    lbl_1_data_E60[10].z = 14.7f;
    lbl_1_data_E60[11].x = 176.7f;
    lbl_1_data_E60[11].y = 0.0f;
    lbl_1_data_E60[11].z = 191.5f;
    lbl_1_data_E60[12].x = -530.3f;
    lbl_1_data_E60[12].y = 0.0f;
    lbl_1_data_E60[12].z = -162.0f;
    lbl_1_data_E60[13].x = -353.5f;
    lbl_1_data_E60[13].y = 0.0f;
    lbl_1_data_E60[13].z = 14.7f;
    lbl_1_data_E60[14].x = -176.7f;
    lbl_1_data_E60[14].y = 0.0f;
    lbl_1_data_E60[14].z = 191.5f;
    lbl_1_data_E60[15].x = 0.0f;
    lbl_1_data_E60[15].y = 0.0f;
    lbl_1_data_E60[15].z = 368.30002f;
    lbl_1_bss_160 = 140.0f;
}


#ifdef __MWERKS__
asm void fn_1_10FC0(M735_EVRECV *recv, M735_EVMSG *msg)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_10200
}

asm M735_TIMEROBJ *fn_1_10FC8(M735_EVRECV *recv, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_10058
}

asm void fn_1_10FD0(M735_EVRECV *recv, M735_EVMSG *msg)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_10840
}

asm M735_TEAMSCORE *fn_1_10FD8(M735_EVRECV *recv, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_10688
}
#else
void fn_1_10FC0(M735_EVRECV *recv, M735_EVMSG *msg)
{
    fn_1_10200((M735_TIMEROBJ *)((u8 *)recv - 0x10), msg);
}

M735_TIMEROBJ *fn_1_10FC8(M735_EVRECV *recv, s16 del)
{
    return fn_1_10058((M735_TIMEROBJ *)((u8 *)recv - 0x10), del);
}

void fn_1_10FD0(M735_EVRECV *recv, M735_EVMSG *msg)
{
    fn_1_10840((M735_TEAMSCORE *)((u8 *)recv - 0x10), msg);
}

M735_TEAMSCORE *fn_1_10FD8(M735_EVRECV *recv, s16 del)
{
    return fn_1_10688((M735_TEAMSCORE *)((u8 *)recv - 0x10), del);
}
#endif

M735_PTMF lbl_1_data_F20 = { 0, -1, fn_1_10784 };
M735_PTMF lbl_1_data_F2C = { 0, -1, fn_1_10784 };
M735_PTMF lbl_1_data_F38 = { 0, -1, fn_1_107CC };
void *lbl_1_data_F44[9] = { NULL, NULL, fn_1_10688, fn_1_1073C, NULL, NULL, fn_1_10FD8, fn_1_10FD0, fn_1_10840 };
void *lbl_1_data_F68[10] = { NULL, NULL, fn_1_10058, fn_1_10118, fn_1_1011C, NULL, NULL, fn_1_10FC8, fn_1_10FC0, fn_1_10200 };
void *lbl_1_data_F90[6] = { NULL, NULL, fn_1_1094C, NULL, fn_1_10A10, NULL };
/* ==== File 13 (0x10FE0-0x12E54): walking a list of points, and the player order by group ==== */

/* A point on a walk (a list node holding a position). */


M735_WALK *fn_1_10FE0(M735_WALK *walk)
{
    walk->speed = 0.0f;
    walk->rotY = 0.0f;
    fn_1_11A40(&walk->points);
    walk->pos.x = 0.0f;
    walk->pos.y = 0.0f;
    walk->pos.z = 0.0f;
    return walk;
}

M735_DLIST *fn_1_1107C(M735_DLIST *list, s16 del)
{
    M735_DLNODE *first;
    M735_DLNODE *last;
    M735_DLNODE *result;

    if (list) {
        if (list && list) {
            last = &list->head;
            first = list->head.next;
            fn_1_5C38(&result, list, &first, &last);
        }
        if (del > 0) {
            fn_1_173F8(list);
        }
    }
    return list;
}

M735_DLIST *fn_1_11114(M735_DLIST *list, s16 del)
{
    M735_DLNODE *first;
    M735_DLNODE *last;
    M735_DLNODE *result;

    if (list) {
        if (list) {
            last = &list->head;
            first = list->head.next;
            fn_1_5C38(&result, list, &first, &last);
        }
        if (del > 0) {
            fn_1_173F8(list);
        }
    }
    return list;
}

M735_WALK *fn_1_111A4(M735_WALK *walk, HuVecF *pos, float speed)
{
    walk->pos = *pos;
    walk->rotY = 0.0f;
    fn_1_11A40(&walk->points);
    fn_1_11234(walk, speed);
    return walk;
}

void fn_1_11234(M735_WALK *walk, float speed)
{
    walk->speed = fn_1_11D30(100.0f * speed);
}

float fn_1_11290(M735_WALK *walk)
{
    return walk->rotY;
}

/* Whether no points are left. */
u8 fn_1_11298(M735_WALK *walk)
{
    return walk->points.size == 0;
}

/* Adds one point to walk to. */
void fn_1_112BC(M735_WALK *walk, HuVecF *pos)
{
    M735_VECTOR one;

    M735_VecInit(&one);
    fn_1_11D70(&one, 1, pos);
    fn_1_11338(walk, &one);
    fn_1_5B94(&one, 0);
}

/* Adds the points of a vector to walk to. */
void fn_1_11338(M735_WALK *walk, M735_VECTOR *path)
{
    HuVecF *last = (HuVecF *)path->data + path->size;
    HuVecF *first = path->data;
    M735_DLNODE *end = &walk->points.head;

    fn_1_11868(&walk->points, &end, first, last);
}

/* Moves pos toward target by step; returns what is left of the step. */
static inline double M735_MoveToward(HuVecF *pos, HuVecF *target, double step)
{
    HuVecF d;
    float mag;
    float s;

    PSVECSubtract(target, pos, &d);
    mag = PSVECMag(&d);
    s = step < mag ? step : mag;
    PSVECScale(&d, &d, s / mag);
    PSVECAdd(&d, pos, pos);
    return 0.0 > step - mag ? 0.0 : step - mag;
}

double fn_1_113DC(HuVecF *pos, HuVecF *target, float step)
{
    return M735_MoveToward(pos, target, step);
}

/* Walks this frame's distance along the points, dropping each one reached, and faces the way
 * it went; true once no points are left. */
u8 fn_1_11538(M735_WALK *walk)
{
    HuVecF old;
    double step;
    M735_DLNODE *result;
    M735_DLNODE *first;

    if (walk->points.size == 0) {
        return TRUE;
    }
    old = walk->pos;
    step = walk->speed;
    while (step > 0.0) {
        step = M735_MoveToward(&walk->pos, &((M735_PNODE *)walk->points.head.next)->pos, step);
        if (step > 0.0) {
            first = walk->points.head.next;
            fn_1_119B8(&result, &walk->points, &first);
        }
        if (walk->points.size == 0) {
            break;
        }
    }
    PSVECSubtract(&walk->pos, &old, &old);
    walk->rotY = 57.29578f * (float)atan2(old.x, old.z);
    return walk->points.size == 0;
}

M735_DLIST *fn_1_117E0(M735_DLIST *list, s16 del)
{
    M735_DLNODE *first;
    M735_DLNODE *last;
    M735_DLNODE *result;

    if (list) {
        last = &list->head;
        first = list->head.next;
        fn_1_5C38(&result, list, &first, &last);
        if (del > 0) {
            fn_1_173F8(list);
        }
    }
    return list;
}

/* list<HuVecF>::insert(pos, first, last): builds the nodes in a list of its own and splices it
 * in. */
void fn_1_11868(M735_DLIST *list, M735_DLNODE **pos, HuVecF *first, HuVecF *last)
{
    M735_DLIST tmp;
    M735_DLNODE *at;
    M735_DLNODE *it;
    M735_DLNODE *end;
    M735_DLNODE *tail;
    M735_DLNODE *node;

    fn_1_11B78(&tmp);
    fn_1_11A74(&tmp, first, last);
    at = *pos;
    fn_1_11AE4(list, &at, &tmp);
    end = &tmp.head;
    it = tmp.head.next;
    if (it != end) {
        tail = end->prev;
        it->prev->next = tail->next;
        tail->next->prev = it->prev;
        while (it != end) {
            node = it;
            it = it->next;
            fn_1_173F8(node);
            tmp.size--;
        }
    }
}

M735_DLNODE **fn_1_119B8(M735_DLNODE **result, M735_DLIST *list, M735_DLNODE **pos)
{
    M735_DLNODE *node = *pos;

    *pos = node->next;
    node->prev->next = node->next;
    node->next->prev = node->prev;
    fn_1_173F8(node);
    list->size--;
    *result = *pos;
    return result;
}

void fn_1_11A40(M735_DLIST *list)
{
    list->size = 0;
    list->head.next = &list->head;
    list->head.prev = &list->head;
}

/* Appends the points from first to last. */
void fn_1_11A74(M735_DLIST *list, HuVecF *first, HuVecF *last)
{
    M735_DLNODE *result;
    M735_DLNODE *end;

    for (; first != last; first++) {
        end = &list->head;
        fn_1_11BAC(&result, list, &end, first);
    }
}

/* Moves all of other's nodes in before pos. */
void fn_1_11AE4(M735_DLIST *list, M735_DLNODE **pos, M735_DLIST *other)
{
    M735_DLNODE *first;
    M735_DLNODE *tail;
    M735_DLNODE *at;

    if (other->size) {
        first = other->head.next;
        tail = other->head.prev;
        other->head.next = &other->head;
        other->head.prev = &other->head;
        at = *pos;
        at->prev->next = first;
        first->prev = at->prev;
        at->prev = tail;
        tail->next = at;
        list->size += other->size;
        other->size = 0;
    }
}

void fn_1_11B78(M735_DLIST *list)
{
    list->size = 0;
    list->head.next = &list->head;
    list->head.prev = &list->head;
}

/* list<HuVecF>::insert(pos, value) */
M735_DLNODE **fn_1_11BAC(M735_DLNODE **result, M735_DLIST *list, M735_DLNODE **pos, HuVecF *value)
{
    M735_PNODE *node;
    M735_PNODE *held;
    M735_DLNODE *at;
    HuVecF *v;

    node = fn_1_172F8(sizeof(M735_PNODE));
    if (node == NULL) {
        fprintf(M735_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    held = node;
    v = &held->pos;
    if (v) {
        *v = *value;
    }
    node = held;
    held = NULL;
    at = *pos;
    at->prev->next = &node->link;
    node->link.prev = at->prev;
    at->prev = &node->link;
    node->link.next = at;
    list->size++;
    *result = &node->link;
    if (held) {
        fn_1_173F8(held);
    }
    return result;
}

/* Units a second to units a frame (speeds are kept per hundredth of a second). */
float fn_1_11D30(float speed)
{
    float perSec = 100.0f * speed;
    return (1.0 / 60.0) * perSec;
}

/* vector<HuVecF>(num, value) */
void fn_1_11D70(M735_VECTOR *vec, u32 num, HuVecF *value)
{
    HuVecF *it;
    HuVecF *end;
    if (num == 0) {
        return;
    }
    if (num > 0x15555555) {
        fprintf(M735_STDERR, "vector length error\n");
        fn_800F6464();
    }
    vec->data = fn_1_172F8(num * sizeof(HuVecF));
    if (vec->data == NULL) {
        fprintf(M735_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    vec->cap = num;
    end = (HuVecF *)vec->data + num;
    for (it = vec->data; it < end; it++) {
        *it = *value;
        vec->size++;
    }
}

M735_PTROWNER *fn_1_11EB0(M735_PTROWNER *owner, s16 del)
{
    if (owner) {
        if (owner->ptr) {
            fn_1_173F8(owner->ptr);
        }
        if (del > 0) {
            fn_1_173F8(owner);
        }
    }
    return owner;
}


/* bind2nd(less<s32>(), *pivot) and its negation for the partitions. */

#define M735_LESS(x, pred) ((x) < *(pred)->pivot)
#define M735_NOTGREATER(x, pred) (!(*(pred)->pivot < (x)))

s32 lbl_1_bss_170;
u8 lbl_1_bss_174;

void fn_1_1234C(s32 *first, s32 *last);

/* The player numbers sorted by group (group 0 first), as order[i] = player. */
static inline void M735_GroupOrder(s32 *order, s32 num)
{
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < num; i++) {
        order[i] = i | (GwPlayerConf[i].grpNo << 16);
    }
    fn_1_1234C(order, order + num);
    for (j = 0; j < num; j++) {
        order[j] &= 7;
    }
    for (k = 0; k < num; k++) { }
}

void fn_1_11F48(s32 *order, s32 num)
{
    M735_GroupOrder(order, num);
}

void fn_1_11FFC(s32 *out)
{
    s32 order[4];
    s32 i;

    M735_GroupOrder(order, 4);
    for (i = 0; i < 2; i++) {
        out[i] = order[i];
    }
}

void fn_1_120D8(s32 *out)
{
    s32 order[4];
    s32 i;

    M735_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

void fn_1_121B4(s32 *out)
{
    s32 order[4];
    s32 i;

    M735_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

void fn_1_12290(s32 *order)
{
    M735_GroupOrder(order, 8);
}

void fn_1_1234C(s32 *first, s32 *last)
{
    s32 num;
    s32 *a;
    s32 *b;
    s32 *c;
    s32 *mid;
    s32 tmp;
    M735_PIVOT pred;

    for (;;) {
        num = last - first;
        if (num <= 1) {
            return;
        }
        if (num <= 20) {
            fn_1_12DB4(first, last);
            return;
        }
        if (!lbl_1_bss_174) {
            lbl_1_bss_170 = -4;
            lbl_1_bss_174 = 1;
        }
        a = first + (num / 4 + lbl_1_bss_170 % 5);
        if (++lbl_1_bss_170 >= 5) {
            lbl_1_bss_170 = -4;
        }
        b = first + (num * 3 / 4 + lbl_1_bss_170 % 5);
        if (++lbl_1_bss_170 >= 5) {
            lbl_1_bss_170 = -4;
        }
        c = last - 1;
        fn_1_125B0(a, b, c);
        pred.pivot = c;
        mid = fn_1_126A0(first, c, &pred);
        if (mid == first) {
            tmp = *mid;
            *mid = *c;
            *c = tmp;
            mid++;
            pred.pivot = first;
            first = fn_1_129CC(mid, last, &pred);
            continue;
        }
        if (mid - first < last - mid) {
            fn_1_1234C(first, mid);
            first = mid;
        }
        else {
            fn_1_1234C(mid, last);
            last = mid;
        }
    }
}

void fn_1_125B0(s32 *a, s32 *b, s32 *c)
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

s32 *fn_1_126A0(s32 *first, s32 *last, M735_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M735_LESS(*first, pred);
    last--;
    outLast = !M735_LESS(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M735_LESS(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M735_LESS(*first, pred)) {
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
        while (M735_LESS(*i, pred)) {
            i++;
        }
        while (!M735_LESS(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

s32 *fn_1_129CC(s32 *first, s32 *last, M735_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M735_NOTGREATER(*first, pred);
    last--;
    outLast = !M735_NOTGREATER(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M735_NOTGREATER(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M735_NOTGREATER(*first, pred)) {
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
        while (M735_NOTGREATER(*i, pred)) {
            i++;
        }
        while (!M735_NOTGREATER(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

void fn_1_12DB4(s32 *first, s32 *last)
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


__declspec(section ".ctors") static void (*const lbl_1_ctors[])(void) = {
    fn_1_13D8,
    fn_1_1C98,
    fn_1_2BAC,
    fn_1_4FF0,
    fn_1_7018,
    fn_1_9618,
    fn_1_A02C,
    fn_1_A8B4,
    fn_1_B838,
    fn_1_EEF8,
    fn_1_FA3C,
    fn_1_10AC4,
};
/* ==== File 2 (0x1928-0x229C): the factory that makes the game's objects ==== */

void *lbl_1_bss_40;

void fn_1_1928(void *obj)
{
    lbl_1_bss_40 = obj;
}

void *fn_1_1938(void *obj, s16 del)
{
    if (obj) {
        if (obj) {
            lbl_1_bss_40 = NULL;
        }
        if (del > 0) {
            fn_1_173F8(obj);
        }
    }
    return obj;
}

/* Makes the camera. */
void fn_1_199C(void *factory)
{
    void *view = fn_1_172F8(0x54);
    if (view) {
        view = fn_1_F7A8(view);
    }
}

/* Makes the stage and its border. */
void fn_1_19E0(void *factory)
{
    void *stage = fn_1_172F8(0x40);
    void *border;
    if (stage) {
        stage = fn_1_A0F0(stage);
    }
    border = fn_1_172F8(0x1A8);
    if (border) {
        border = fn_1_ADC0(border);
    }
}

/* Makes the four players, in the order of their groups. */
void fn_1_1A4C(void *factory)
{
    s32 order[4];
    s32 i;
    void *player;

    fn_1_121B4(order);
    for (i = 0; i < 4; i++) {
        player = fn_1_172F8(0xA8);
        if (player) {
            player = fn_1_BE04(player, i, order);
        }
    }
}

/* Makes the round timer and its screen. */
void fn_1_1ABC(void *factory)
{
    void *a = fn_1_172F8(0x1C);
    void *b;
    if (a) {
        a = fn_1_FF8C(a);
    }
    b = fn_1_172F8(0x30);
    if (b) {
        b = fn_1_102F0(b);
    }
}

/* Makes the four player markers. */
void fn_1_1B28(void *factory)
{
    s32 i;
    void *obj;

    for (i = 0; i < 4; i++) {
        obj = fn_1_172F8(0xA0);
        if (obj) {
            obj = fn_1_7A24(obj, i);
        }
    }
}

extern HuVecF lbl_1_data_258[];

static const float lbl_1_rodata_168[5] = { 30.0f, 0.0f, -30.0f, 40.0f, -40.0f };

/* Makes the five background objects. */
void fn_1_1B8C(void *factory)
{
    s32 i;
    void *obj;
    HuVecF pos;

    for (i = 0; i < 5; i++) {
        obj = fn_1_172F8(0x90);
        if (obj) {
            pos = lbl_1_data_258[i];
            obj = fn_1_3160(obj, &pos, i, lbl_1_rodata_168[i]);
        }
    }
}

void *fn_1_1C3C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_40 = NULL;
        if (del > 0) {
            fn_1_173F8(obj);
        }
    }
    return obj;
}

float lbl_1_bss_20;
float lbl_1_bss_24;
float lbl_1_bss_28;
float lbl_1_bss_2C;
float lbl_1_bss_30;
HuVecF lbl_1_data_198[16] = { { 0.0f, 0.0f, -692.3f }, { 176.7f, 0.0f, -515.5f }, { 353.5f, 0.0f, -338.7f }, { 530.3f, 0.0f, -162.0f }, { -176.7f, 0.0f, -515.5f }, { 0.0f, 0.0f, -338.7f }, { 176.7f, 0.0f, -162.0f }, { 353.5f, 0.0f, 14.7f }, { -353.5f, 0.0f, -338.7f }, { -176.7f, 0.0f, -162.0f }, { 0.0f, 0.0f, 14.7f }, { 176.7f, 0.0f, 191.5f }, { -530.3f, 0.0f, -162.0f }, { -353.5f, 0.0f, 14.7f }, { -176.7f, 0.0f, 191.5f }, { 0.0f, 0.0f, 368.30002f } };
HuVecF lbl_1_data_258[5] = { { -1350.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -1350.0f }, { 1350.0f, 0.0f, 0.0f }, { -1350.0f, -970.0f, 0.0f }, { 1350.0f, -1940.0f, 0.0f } };

void fn_1_1C98(void)
{
    lbl_1_bss_20 = 0.27240694f;
    lbl_1_bss_24 = 150.0f;
    lbl_1_bss_28 = 30.000002f;
    lbl_1_bss_2C = 100.0f;
    lbl_1_data_198[0].x = 0.0f;
    lbl_1_data_198[0].y = 0.0f;
    lbl_1_data_198[0].z = -692.3f;
    lbl_1_data_198[1].x = 176.7f;
    lbl_1_data_198[1].y = 0.0f;
    lbl_1_data_198[1].z = -515.5f;
    lbl_1_data_198[2].x = 353.5f;
    lbl_1_data_198[2].y = 0.0f;
    lbl_1_data_198[2].z = -338.7f;
    lbl_1_data_198[3].x = 530.3f;
    lbl_1_data_198[3].y = 0.0f;
    lbl_1_data_198[3].z = -162.0f;
    lbl_1_data_198[4].x = -176.7f;
    lbl_1_data_198[4].y = 0.0f;
    lbl_1_data_198[4].z = -515.5f;
    lbl_1_data_198[5].x = 0.0f;
    lbl_1_data_198[5].y = 0.0f;
    lbl_1_data_198[5].z = -338.7f;
    lbl_1_data_198[6].x = 176.7f;
    lbl_1_data_198[6].y = 0.0f;
    lbl_1_data_198[6].z = -162.0f;
    lbl_1_data_198[7].x = 353.5f;
    lbl_1_data_198[7].y = 0.0f;
    lbl_1_data_198[7].z = 14.7f;
    lbl_1_data_198[8].x = -353.5f;
    lbl_1_data_198[8].y = 0.0f;
    lbl_1_data_198[8].z = -338.7f;
    lbl_1_data_198[9].x = -176.7f;
    lbl_1_data_198[9].y = 0.0f;
    lbl_1_data_198[9].z = -162.0f;
    lbl_1_data_198[10].x = 0.0f;
    lbl_1_data_198[10].y = 0.0f;
    lbl_1_data_198[10].z = 14.7f;
    lbl_1_data_198[11].x = 176.7f;
    lbl_1_data_198[11].y = 0.0f;
    lbl_1_data_198[11].z = 191.5f;
    lbl_1_data_198[12].x = -530.3f;
    lbl_1_data_198[12].y = 0.0f;
    lbl_1_data_198[12].z = -162.0f;
    lbl_1_data_198[13].x = -353.5f;
    lbl_1_data_198[13].y = 0.0f;
    lbl_1_data_198[13].z = 14.7f;
    lbl_1_data_198[14].x = -176.7f;
    lbl_1_data_198[14].y = 0.0f;
    lbl_1_data_198[14].z = 191.5f;
    lbl_1_data_198[15].x = 0.0f;
    lbl_1_data_198[15].y = 0.0f;
    lbl_1_data_198[15].z = 368.30002f;
    lbl_1_bss_30 = 140.0f;
    lbl_1_data_258[0].x = -1350.0f;
    lbl_1_data_258[0].z = 0.0f;
    lbl_1_data_258[1].z = -1350.0f;
    lbl_1_data_258[2].x = 1350.0f;
    lbl_1_data_258[2].z = 0.0f;
    lbl_1_data_258[3].x = -1350.0f;
    lbl_1_data_258[3].y = -970.0f;
    lbl_1_data_258[3].z = 0.0f;
    lbl_1_data_258[4].x = 1350.0f;
    lbl_1_data_258[4].y = -1940.0f;
    lbl_1_data_258[4].z = 0.0f;
}

/* ==== File 3 (0x229C-0x311C): the minigame and its script ==== */


/* The minigame: a core with a thread that runs its script and an event receiver. */

extern void *lbl_1_data_358[];
extern void *lbl_1_bss_3C;
extern s32 lbl_1_bss_50;

M735_GAME *fn_1_229C(M735_GAME *game)
{
    M735_WORLD *world;
    M735_WORLD *made;

    fn_1_25FB8(&game->core);
    fn_1_2BDA0(&game->thread, 0x8000);
    fn_1_1C43C(&game->recv);
    game->core.vtbl = lbl_1_data_358;
    game->thread.vtbl = lbl_1_data_358 + 6;
    game->recv.vtbl = lbl_1_data_358 + 10;
    game->unk36C = 0;
    game->timing = 0;
    game->timer = fn_1_2B84(0.0f);
    world = fn_1_172F8(sizeof(M735_WORLD));
    if (world) {
        made = world;
        fn_1_1BD10(made);
        fn_1_20E40(&made->man);
        fn_1_1928(&made->factory);
        world = made;
    }
    game->world = world;
    fn_1_1C544(&game->recv, 0);
    fn_1_132D4(1, 0x30, 0x50, 1.2f);
    fn_1_132A4(0x68, 0x7F, 6000.0f, 1.0f);
    return game;
}

M735_GAME *fn_1_23D8(M735_GAME *game, s16 del)
{
    M735_WORLD *world;

    if (game) {
        game->core.vtbl = lbl_1_data_358;
        game->thread.vtbl = lbl_1_data_358 + 6;
        game->recv.vtbl = lbl_1_data_358 + 10;
        if (&game->world) {
            world = game->world;
            if (world) {
                fn_1_1938(&world->factory, -1);
                fn_1_20F50(&world->man, -1);
                fn_1_1BDE4(world, -1);
                fn_1_173F8(world);
            }
        }
        fn_1_1C458(&game->recv, 0);
        fn_1_2BE1C(&game->thread, 0);
        fn_1_2603C(&game->core, 0);
        if (del > 0) {
            fn_1_173F8(game);
        }
    }
    return game;
}

/* Sets up the game: the camera, the stage, the players, the markers, the background and the
 * board. */
void fn_1_24C0(M735_GAME *game)
{
    void *factory;

    fn_1_2A7A8(OSGetTick());
    factory = lbl_1_bss_40;
    fn_1_199C(factory);
    fn_1_19E0(factory);
    fn_1_1A4C(factory);
    fn_1_1B28(factory);
    fn_1_1B8C(factory);
    {
        M735_BOARD *board = fn_1_172F8(sizeof(M735_BOARD));
        if (board) {
            board = fn_1_5D14(board);
        }
    }
}

/* Each frame: wakes the script, runs the objects and counts down the end delay. */
void fn_1_2560(M735_GAME *game)
{
    u8 done;

    fn_1_2BEC8(&game->thread, 0);
    fn_1_1BEE8();
    fn_1_21404();
    MgActorExec();
    if (game->timing) {
        done = FALSE;
        if (game->timer > 0 && --game->timer == 0) {
            done = TRUE;
        }
        if (done) {
            game->timing = 0;
        }
    }
}

/* The script: the start, the round until the timer runs out, the scoring and the end. */
void fn_1_25F0(M735_GAME *game)
{
    M735_BOARD *board = lbl_1_bss_14;
    s32 i;
    s32 stream;
    s32 j;
    s32 k;

    fn_1_268D4();
    while (WipeStatGet()) {
        fn_1_2BF4C(&game->thread, 0);
    }
    fn_1_1C85C(0, 0, 0.0f);
    for (i = 0; i < fn_1_2B84(4.0f); i++) {
        fn_1_2BF4C(&game->thread, 0);
    }
    fn_1_1C85C(0, 1, 0.0f);
    fn_1_1C85C(0, 2, 0.0f);
    fn_1_26538();
    stream = HuAudBGMPlay(0x3B);
    while (!fn_1_265F8()) {
        fn_1_2BF4C(&game->thread, 0);
    }
    fn_1_1C85C(0, 3, 0.0f);
    while (!fn_1_2894(game)) {
        fn_1_2BF4C(&game->thread, 0);
    }
    fn_1_1C85C(0, 4, 0.0f);
    HuAudSStreamFadeOut(stream, 1000);
    fn_1_26598();
    while (!fn_1_265F8()) {
        fn_1_2BF4C(&game->thread, 0);
    }
    while (board->doneNum != 4) {
        fn_1_2BF4C(&game->thread, 0);
    }
    fn_1_1C85C(0, 5, 0.0f);
    for (j = 0; j < fn_1_2B98(2.0); j++) {
        fn_1_2BF4C(&game->thread, 0);
    }
    fn_1_1C85C(0, 6, 0.0f);
    if (board->winners == 2) {
        HuAudJinglePlay(0x68);
    }
    else {
        HuAudJinglePlay(0x6A);
    }
    fn_1_26674();
    for (k = 0; k < lbl_1_bss_50; k++) {
        fn_1_2BF4C(&game->thread, 0);
    }
    fn_1_2692C();
    while (TRUE) {
        fn_1_2BF4C(&game->thread, -1);
    }
}

/* The round ends when the timer has run out. */
u8 fn_1_2894(M735_GAME *game)
{
    M735_BOARD *board = lbl_1_bss_14;
    void *timer = lbl_1_bss_3C;
    u8 skip = FALSE;

    if (skip) {
        return TRUE;
    }
    return fn_1_101A8(timer);
}

void fn_1_2908(M735_GAME *game) { }

/* The minigame's event handler. */
void fn_1_290C(M735_GAME *game, M735_EVMSG *msg)
{
    void *factory;

    switch (msg->p1) {
        case 0:
            game->timer = fn_1_2B84(2.0f);
            game->timing = 1;
            break;
        case 1:
            break;
        case 2:
            fn_1_13254(0x609);
            break;
        case 3:
            factory = lbl_1_bss_40;
            fn_1_1ABC(factory);
            break;
        case 5:
            fn_1_29D4(game);
            break;
    }
}

/* Scores the round: the team with more cells wins (each of its players). */
void fn_1_29D4(M735_GAME *game)
{
    M735_BOARD *board = lbl_1_bss_14;
    s32 i;
    M735_BSIDE *side;

    board->unk169 = 0;
    if (board->score[0] > board->score[1]) {
        for (i = 0; i < 4; i++) {
            side = &board->sides[i];
            if (side->unk14 < 2) {
                board->sides[side->unk14].won = 1;
                board->unk169 = 1;
                board->winners++;
                fn_1_26450(side->unk10);
            }
        }
    }
    else if (board->score[0] < board->score[1]) {
        for (i = 0; i < 4; i++) {
            side = &board->sides[i];
            if (side->unk14 >= 2) {
                board->sides[side->unk14].won = 1;
                board->unk169 = 1;
                board->winners++;
                fn_1_26450(side->unk10);
            }
        }
    }
}

M735_WORLD **fn_1_2AF8(M735_WORLD **owner, s16 del)
{
    M735_WORLD *world;

    if (owner) {
        world = *owner;
        if (world) {
            fn_1_1938(&world->factory, -1);
            fn_1_20F50(&world->man, -1);
            fn_1_1BDE4(world, -1);
            fn_1_173F8(world);
        }
        if (del > 0) {
            fn_1_173F8(owner);
        }
    }
    return owner;
}

/* Seconds to frames. */
float fn_1_2B84(float sec)
{
    return 60.0f * sec;
}

double fn_1_2B98(double sec)
{
    return 60.0 * sec;
}

s32 lbl_1_bss_48;
s32 lbl_1_bss_4C;
s32 lbl_1_bss_50;
float lbl_1_bss_54;
float lbl_1_bss_58;
float lbl_1_bss_5C;
float lbl_1_bss_60;
float lbl_1_bss_64;
HuVecF lbl_1_data_298[16] = { { 0.0f, 0.0f, -692.3f }, { 176.7f, 0.0f, -515.5f }, { 353.5f, 0.0f, -338.7f }, { 530.3f, 0.0f, -162.0f }, { -176.7f, 0.0f, -515.5f }, { 0.0f, 0.0f, -338.7f }, { 176.7f, 0.0f, -162.0f }, { 353.5f, 0.0f, 14.7f }, { -353.5f, 0.0f, -338.7f }, { -176.7f, 0.0f, -162.0f }, { 0.0f, 0.0f, 14.7f }, { 176.7f, 0.0f, 191.5f }, { -530.3f, 0.0f, -162.0f }, { -353.5f, 0.0f, 14.7f }, { -176.7f, 0.0f, 191.5f }, { 0.0f, 0.0f, 368.30002f } };

void fn_1_2BAC(void)
{
    lbl_1_bss_48 = fn_1_30F4(2);
    lbl_1_bss_4C = 210;
    lbl_1_bss_50 = 210;
    lbl_1_bss_54 = 0.27240694f;
    lbl_1_bss_58 = 150.0f;
    lbl_1_bss_5C = 30.000002f;
    lbl_1_bss_60 = 100.0f;
    lbl_1_data_298[0].x = 0.0f;
    lbl_1_data_298[0].y = 0.0f;
    lbl_1_data_298[0].z = -692.3f;
    lbl_1_data_298[1].x = 176.7f;
    lbl_1_data_298[1].y = 0.0f;
    lbl_1_data_298[1].z = -515.5f;
    lbl_1_data_298[2].x = 353.5f;
    lbl_1_data_298[2].y = 0.0f;
    lbl_1_data_298[2].z = -338.7f;
    lbl_1_data_298[3].x = 530.3f;
    lbl_1_data_298[3].y = 0.0f;
    lbl_1_data_298[3].z = -162.0f;
    lbl_1_data_298[4].x = -176.7f;
    lbl_1_data_298[4].y = 0.0f;
    lbl_1_data_298[4].z = -515.5f;
    lbl_1_data_298[5].x = 0.0f;
    lbl_1_data_298[5].y = 0.0f;
    lbl_1_data_298[5].z = -338.7f;
    lbl_1_data_298[6].x = 176.7f;
    lbl_1_data_298[6].y = 0.0f;
    lbl_1_data_298[6].z = -162.0f;
    lbl_1_data_298[7].x = 353.5f;
    lbl_1_data_298[7].y = 0.0f;
    lbl_1_data_298[7].z = 14.7f;
    lbl_1_data_298[8].x = -353.5f;
    lbl_1_data_298[8].y = 0.0f;
    lbl_1_data_298[8].z = -338.7f;
    lbl_1_data_298[9].x = -176.7f;
    lbl_1_data_298[9].y = 0.0f;
    lbl_1_data_298[9].z = -162.0f;
    lbl_1_data_298[10].x = 0.0f;
    lbl_1_data_298[10].y = 0.0f;
    lbl_1_data_298[10].z = 14.7f;
    lbl_1_data_298[11].x = 176.7f;
    lbl_1_data_298[11].y = 0.0f;
    lbl_1_data_298[11].z = 191.5f;
    lbl_1_data_298[12].x = -530.3f;
    lbl_1_data_298[12].y = 0.0f;
    lbl_1_data_298[12].z = -162.0f;
    lbl_1_data_298[13].x = -353.5f;
    lbl_1_data_298[13].y = 0.0f;
    lbl_1_data_298[13].z = 14.7f;
    lbl_1_data_298[14].x = -176.7f;
    lbl_1_data_298[14].y = 0.0f;
    lbl_1_data_298[14].z = 191.5f;
    lbl_1_data_298[15].x = 0.0f;
    lbl_1_data_298[15].y = 0.0f;
    lbl_1_data_298[15].z = 368.30002f;
    lbl_1_bss_64 = 140.0f;
}


s32 fn_1_30F4(s32 sec)
{
    return sec * 60;
}

#ifdef __MWERKS__
asm void fn_1_30FC(M735_THREAD *th)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_25F0
}

asm M735_GAME *fn_1_3104(M735_THREAD *th, s16 del)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_23D8
}

asm void fn_1_310C(M735_EVRECV *recv, M735_EVMSG *msg)
{
    nofralloc
    subi r3, r3, 0x368
    b fn_1_290C
}

asm M735_GAME *fn_1_3114(M735_EVRECV *recv, s16 del)
{
    nofralloc
    subi r3, r3, 0x368
    b fn_1_23D8
}
#else
void fn_1_30FC(M735_THREAD *th)
{
    fn_1_25F0((M735_GAME *)((u8 *)th - 0x30));
}

M735_GAME *fn_1_3104(M735_THREAD *th, s16 del)
{
    return fn_1_23D8((M735_GAME *)((u8 *)th - 0x30), del);
}

void fn_1_310C(M735_EVRECV *recv, M735_EVMSG *msg)
{
    fn_1_290C((M735_GAME *)((u8 *)recv - 0x368), msg);
}

M735_GAME *fn_1_3114(M735_EVRECV *recv, s16 del)
{
    return fn_1_23D8((M735_GAME *)((u8 *)recv - 0x368), del);
}
#endif

void *lbl_1_data_358[16] = { NULL, NULL, fn_1_23D8, fn_1_24C0, fn_1_2560, fn_1_2908, NULL, NULL, fn_1_3104, fn_1_30FC, NULL, NULL, fn_1_3114, fn_1_310C, fn_1_290C, fn_1_25F0 };
/* ==== File 4 (0x311C-0x5544): the five spectators who walk round the stage ==== */

/* Walks a list of points (0x2C): position, speed and the points left. */

/* A spectator's shadow (0x2C; event id 2): a sprite drawn under it by its model hook. */

/* A spectator (0x90; event id 2): walks arcs round the stage, now and then stops to face the
 * middle and cheer, and cheers at the end if a team won. */

extern void *lbl_1_data_4E8[];
extern void *lbl_1_data_50C[];
extern void *lbl_1_data_52C[];
extern M735_PTMF lbl_1_data_464;
extern M735_PTMF lbl_1_data_470;
extern M735_PTMF lbl_1_data_47C;
extern M735_PTMF lbl_1_data_488;
extern M735_PTMF lbl_1_data_494;
extern M735_PTMF lbl_1_data_4A0;
extern M735_PTMF lbl_1_data_4AC;
extern M735_PTMF lbl_1_data_4B8;
extern M735_PTMF lbl_1_data_4C4;
extern M735_PTMF lbl_1_data_4D0;
extern M735_PTMF lbl_1_data_4DC;
extern float lbl_1_bss_84;
extern float lbl_1_bss_88;
extern HuVecF lbl_1_data_458;

ANIMDATA *fn_1_311C(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    return anim;
}

static const u32 lbl_1_rodata_2F8[7] = { 0x710006, 0x710007, 0x710008, 0x710009, 0x71000A, 0x71000B, 0x71000C };
/* The arcs each spectator walks: two pairs of angles from and to. */
static const float lbl_1_rodata_314[5][4] = { { -180.0f, -130.0f, 230.0f, 180.0f }, { -90.0f, -60.0f, 300.0f, 270.0f }, { 0.0f, -60.0f, 300.0f, 360.0f },
    { -180.0f, 0.0f, 360.0f, 180.0f }, { 360.0f, 180.0f, -180.0f, 0.0f } };
static const float lbl_1_rodata_364[5] = { 0.01f, 0.01f, 0.01f, 0.04f, 0.05f };
static const HuVecF lbl_1_rodata_378 = { 0.0f, 0.0f, 0.0f };

M735_FAN *fn_1_3160(M735_FAN *fan, HuVecF *pos, s32 index, float rotY)
{
    M735_SHADOW *shadow;
    HuVecF rot;
    s32 r;

    fn_1_20CF8(&fan->listener, 2);
    fn_1_287AC(&fan->model, 0x710005);
    fn_1_1C43C(&fan->recv);
    fan->listener.vtbl = lbl_1_data_52C;
    fan->recv.vtbl = lbl_1_data_52C + 4;
    shadow = fn_1_172F8(sizeof(M735_SHADOW));
    if (shadow) {
        HuVecF at = *pos;
        shadow = fn_1_44DC(shadow, &at, index);
    }
    fan->shadow = shadow;
    fn_1_111A4(&fan->walk, pos, 0.0f);
    fn_1_4C38(&fan->rot, 0.0f, 360.0f, 180.0f);
    fan->rotY = 180.0f;
    fan->radius = lbl_1_bss_84;
    fan->index = index;
    fan->stopped = 0;
    fan->timer = 0;
    M735_VecInit(&fan->path);
    rot = lbl_1_rodata_378;
    rot.y = rotY;
    fn_1_1C544(&fan->recv, 0);
    if (fan->index >= 3) {
        fan->radius -= 100.0f;
    }
    fn_1_5B38(&fan->path);
    fan->rotY = rotY;
    fn_1_28A64(&fan->model, (u32 *)lbl_1_rodata_2F8, 7);
    fn_1_270F0(&fan->model.model, 0x40000002);
    fn_1_270B8(&fan->model.model, 0x40000001);
    fn_1_28B28(&fan->model, 0x710006, 0x40000001);
    fn_1_2744C(&fan->model.model, 2);
    fn_1_11234(&fan->walk, lbl_1_rodata_364[fan->index]);
    fn_1_271D8(&fan->model.model, &fan->walk.pos);
    fn_1_27268(&fan->model.model, &rot);
    if (fan->index == 1) {
        r = fn_1_2A7D8() % 2;
        switch (r) {
            case 0:
                fn_1_42AC(fan, &fan->path, 270.0f, 240.0f);
                fn_1_42AC(fan, &fan->path, -120.0f, -90.0f);
                fn_1_42AC(fan, &fan->path, lbl_1_rodata_314[fan->index][0], lbl_1_rodata_314[fan->index][1]);
                fn_1_42AC(fan, &fan->path, lbl_1_rodata_314[fan->index][2], lbl_1_rodata_314[fan->index][3]);
                break;
            default:
                fn_1_42AC(fan, &fan->path, lbl_1_rodata_314[fan->index][0], lbl_1_rodata_314[fan->index][1]);
                fn_1_42AC(fan, &fan->path, lbl_1_rodata_314[fan->index][2], lbl_1_rodata_314[fan->index][3]);
                fn_1_42AC(fan, &fan->path, 270.0f, 240.0f);
                fn_1_42AC(fan, &fan->path, -120.0f, -90.0f);
                break;
        }
    }
    else {
        fn_1_42AC(fan, &fan->path, lbl_1_rodata_314[fan->index][0], lbl_1_rodata_314[fan->index][1]);
        fn_1_42AC(fan, &fan->path, lbl_1_rodata_314[fan->index][2], lbl_1_rodata_314[fan->index][3]);
    }
    M735_SETSTATE(fan, lbl_1_data_464);
    return fan;
}

M735_VECTOR *fn_1_3624(M735_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_5B94(vec, 0);
        }
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

M735_VECTOR *fn_1_3684(M735_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_5B94(vec, 0);
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

static inline void M735_DListClear(M735_DLIST *list)
{
    M735_DLNODE *result;
    M735_DLNODE *last = &list->head;
    M735_DLNODE *first = list->head.next;

    fn_1_5C38(&result, list, &first, &last);
}

M735_WALK *fn_1_36DC(M735_WALK *walk, s16 del)
{
    if (walk) {
        if (&walk->points && &walk->points && &walk->points) {
            M735_DListClear(&walk->points);
        }
        if (del > 0) {
            fn_1_173F8(walk);
        }
    }
    return walk;
}

M735_FAN *fn_1_3788(M735_FAN *fan, s16 del)
{
    if (fan) {
        fan->listener.vtbl = lbl_1_data_52C;
        fan->recv.vtbl = lbl_1_data_52C + 4;
        if (&fan->path && &fan->path) {
            fn_1_5B94(&fan->path, 0);
        }
        if (&fan->walk && &fan->walk.points && &fan->walk.points && &fan->walk.points) {
            M735_DListClear(&fan->walk.points);
        }
        fn_1_1C458(&fan->recv, 0);
        fn_1_2893C(&fan->model, 0);
        fn_1_20DD4(&fan->listener, 0);
        if (del > 0) {
            fn_1_173F8(fan);
        }
    }
    return fan;
}

static const HuVecF lbl_1_rodata_3A4 = { 0.0f, 0.0f, 0.0f };

/* Each frame: runs the state, moves and turns the model and puts the shadow under it. */
void fn_1_38A4(M735_FAN *fan)
{
    HuVecF pos = lbl_1_rodata_3A4;

    pos.x = fan->walk.pos.x;
    pos.y = fan->walk.pos.y + 10.0f;
    pos.z = fan->walk.pos.z;
    if (fn_1_171B0(&fan->state)) {
        M735_CALLPTMF1(fan->state, fan);
    }
    fn_1_4460(fan);
    fan->shadow->pos = pos;
}

static inline u8 M735_CountDown(s32 *timer)
{
    u8 done = FALSE;
    if (*timer > 0 && --*timer == 0) {
        done = TRUE;
    }
    return done;
}

/* Walking: starts the path again when it runs out; the first three stop when the timer runs
 * out. */
void fn_1_3978(M735_FAN *fan)
{
    if (fn_1_11298(&fan->walk)) {
        fn_1_11338(&fan->walk, &fan->path);
    }
    if (fan->index < 3) {
        if (M735_CountDown(&fan->timer)) {
            M735_SETSTATE(fan, lbl_1_data_470);
        }
    }
}

static const HuVecF lbl_1_rodata_3B4 = { 0.0f, 0.0f, 0.0f };

/* Stops and turns to face the middle. */
void fn_1_3A40(M735_FAN *fan)
{
    HuVecF dir = fan->walk.pos;
    HuVecF center = lbl_1_rodata_3B4;
    float rotY = 0.0f;

    PSVECSubtract(&center, &dir, &dir);
    if (dir.x != 0.0f || dir.y != 0.0f || dir.z != 0.0f) {
        PSVECNormalize(&dir, &dir);
    }
    rotY = 180.0 * (atan2(dir.x, dir.z) / M_PI);
    fan->rotY = rotY;
    fan->stopped = 1;
    fan->timer = fn_1_2B84(1.0f);
    fn_1_28B28(&fan->model, 0x710006, 0x40000001);
    M735_SETSTATE(fan, lbl_1_data_47C);
}

/* Waits, then cheers one of two ways for two to three seconds. */
void fn_1_3BD4(M735_FAN *fan)
{
    if (M735_CountDown(&fan->timer)) {
        switch (fn_1_2A7D8() % 2) {
            case 0:
                fn_1_28C1C(&fan->model, 0x710009, 8.0f, 8.0f, 0x40000001);
                break;
            case 1:
                fn_1_28C1C(&fan->model, 0x71000A, 8.0f, 8.0f, 0x40000001);
                break;
        }
        fan->timer = fn_1_2B84(fn_1_2A8BC(2.0f, 3.0f));
        M735_SETSTATE(fan, lbl_1_data_488);
    }
}

/* Ends the cheer: stops looping the motion. */
void fn_1_3D40(M735_FAN *fan)
{
    if (M735_CountDown(&fan->timer)) {
        fn_1_270F0(&fan->model.model, 0x40000001);
        M735_SETSTATE(fan, lbl_1_data_494);
    }
}

/* When the cheer has ended, walks on for three to five seconds. */
void fn_1_3DEC(M735_FAN *fan)
{
    if (fn_1_283BC(&fan->model.model)) {
        fan->timer = fn_1_2B84(fn_1_2A8BC(3.0f, 5.0f));
        fan->stopped = 0;
        fn_1_28B28(&fan->model, 0x710007, 0x40000001);
        M735_SETSTATE(fan, lbl_1_data_4A0);
    }
}

static const HuVecF lbl_1_rodata_3E4 = { 0.0f, 0.0f, 0.0f };

/* At the end of the round: stops and faces the middle. */
void fn_1_3EB8(M735_FAN *fan)
{
    HuVecF dir = fan->walk.pos;
    HuVecF center = lbl_1_rodata_3E4;
    float rotY = 0.0f;

    PSVECSubtract(&center, &dir, &dir);
    if (dir.x != 0.0f || dir.y != 0.0f || dir.z != 0.0f) {
        PSVECNormalize(&dir, &dir);
    }
    rotY = 180.0 * (atan2(dir.x, dir.z) / M_PI);
    fan->rotY = rotY;
    fan->stopped = 1;
    M735_SETSTATE(fan, lbl_1_data_4AC);
}

/* After the scores: cheers if a team won. */
void fn_1_400C(M735_FAN *fan)
{
    M735_BOARD *board = lbl_1_bss_14;

    if (board->unk169) {
        fn_1_28C1C(&fan->model, 0x71000B, 8.0f, 8.0f, 0);
    }
    M735_SETSTATE(fan, lbl_1_data_4B8);
}

/* A spectator's event handler. */
void fn_1_40D0(M735_FAN *fan, M735_EVMSG *msg)
{
    switch (msg->p1) {
        case 3:
            if (fan->index <= 2) {
                fn_1_28B28(&fan->model, 0x710007, 0x40000001);
            }
            else {
                fn_1_28B28(&fan->model, 0x710008, 0x40000001);
            }
            fan->timer = fn_1_2B84(fn_1_2A8BC(3.0f, 5.0f));
            fn_1_11338(&fan->walk, &fan->path);
            M735_SETSTATE(fan, lbl_1_data_4C4);
            break;
        case 4:
            if (fan->index <= 2) {
                fn_1_28C1C(&fan->model, 0x710006, 8.0f, 8.0f, 0x40000001);
                M735_SETSTATE(fan, lbl_1_data_4D0);
            }
            break;
        case 5:
            break;
        case 6:
            if (fan->index <= 2) {
                M735_SETSTATE(fan, lbl_1_data_4DC);
            }
            break;
    }
}

/* Adds an arc of 65 points round the middle, from angle a to angle b (degrees). */
void fn_1_42AC(M735_FAN *fan, M735_VECTOR *path, float a, float b)
{
    HuVecF pos;
    s32 i;
    float t;
    float ang;

    pos = fan->walk.pos;
    for (i = 0; i <= 64; i++) {
        t = (1.0 - i * 0.015625) * a + i * 0.015625 * b;
        ang = M_PI * t / 180.0;
        pos.x = lbl_1_data_458.x + fan->radius * cos(ang);
        pos.z = lbl_1_data_458.z + fan->radius * sin(ang);
        fn_1_5544(path, (HuVecF *)path->data + path->size, 1, &pos);
    }
}

/* Moves along the path (unless stopped) and turns the model smoothly. */
void fn_1_4460(M735_FAN *fan)
{
    if (!fan->stopped) {
        fn_1_11538(&fan->walk);
        fan->rotY = fn_1_11290(&fan->walk);
    }
    fn_1_4B38(&fan->rot, fan->rotY, 0.1);
    fn_1_271D8(&fan->model.model, &fan->walk.pos);
    fn_1_272F8(&fan->model.model, fn_1_4C30(&fan->rot));
}

M735_SHADOW *fn_1_44DC(M735_SHADOW *shadow, HuVecF *pos, s32 index)
{
    M735_HOOKOBJ *hook;

    fn_1_20CF8(&shadow->listener, 2);
    fn_1_2328C(&shadow->hook);
    shadow->listener.vtbl = lbl_1_data_50C;
    shadow->hook.vtbl = lbl_1_data_50C + 4;
    shadow->listener.vtbl = lbl_1_data_4E8;
    shadow->hook.vtbl = lbl_1_data_4E8 + 4;
    shadow->pos = *pos;
    shadow->index = index;
    shadow->anim = HuSprAnimRead(HuDataSelHeapReadNum(0x710012, 0x10000000, 2));
    hook = shadow ? &shadow->hook : NULL;
    Hu3DModelLayerSet(hook->model.id, 2);
    return shadow;
}

M735_SHADOW *fn_1_45DC(M735_SHADOW *shadow, s16 del)
{
    if (shadow) {
        shadow->listener.vtbl = lbl_1_data_4E8;
        shadow->hook.vtbl = lbl_1_data_4E8 + 4;
        if (shadow) {
            shadow->listener.vtbl = lbl_1_data_50C;
            shadow->hook.vtbl = lbl_1_data_50C + 4;
            fn_1_232E0(&shadow->hook, 0);
            fn_1_20DD4(&shadow->listener, 0);
        }
        if (del > 0) {
            fn_1_173F8(shadow);
        }
    }
    return shadow;
}

void fn_1_4680(M735_SHADOW *shadow) { }

static const GXColor lbl_1_rodata_410 = { 0x00, 0x00, 0x20, 0xA0 };

/* Draws the shadow: a dark square on the floor. */
void fn_1_4684(M735_SHADOW *shadow, Mtx *view)
{
    Mtx trans;
    Mtx mtx;
    GXColor color;

        PSMTXTrans(trans, shadow->pos.x, shadow->pos.y, shadow->pos.z);
    PSMTXRotRad(mtx, 'x', 0.0f);
    PSMTXConcat(trans, mtx, mtx);
    PSMTXConcat(*view, mtx, mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    HuSprTexLoad(shadow->anim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    {
        GXColor c = lbl_1_rodata_410;
        color = c;
    }
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-lbl_1_bss_88, 0.0f, lbl_1_bss_88);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(lbl_1_bss_88, 0.0f, lbl_1_bss_88);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(lbl_1_bss_88, 0.0f, -lbl_1_bss_88);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(-lbl_1_bss_88, 0.0f, -lbl_1_bss_88);
    GXTexCoord2f32(0.0f, 1.0f);
}

void fn_1_4AB4(M735_FAN *fan) { }

void *fn_1_4AB8(M735_SHADOW *obj, s16 del)
{
    if (obj) {
        obj->listener.vtbl = lbl_1_data_50C;
        obj->hook.vtbl = lbl_1_data_50C + 4;
        fn_1_232E0(&obj->hook, 0);
        fn_1_20DD4(&obj->listener, 0);
        if (del > 0) {
            fn_1_173F8(obj);
        }
    }
    return obj;
}

/* Turns the angle toward x at the given rate. */
void fn_1_4B38(M735_WRAPANGLE *a, float x, double rate)
{
    float d = fn_1_4D9C(a, x);
    a->value = fn_1_4B94(a, a->value + rate * d);
}

float fn_1_4B94(M735_WRAPANGLE *a, float x)
{
    return M735_AngleWrap(a, x);
}

float fn_1_4C30(M735_WRAPANGLE *a)
{
    return a->value;
}

M735_WRAPANGLE *fn_1_4C38(M735_WRAPANGLE *a, float lo, float hi, float x)
{
    a->min = lo < hi ? lo : hi;
    a->max = lo > hi ? lo : hi;
    a->range = a->max - a->min;
    a->value = M735_AngleWrap(a, x);
    return a;
}

float fn_1_4D9C(M735_WRAPANGLE *a, float x)
{
    return fn_1_4DD8(a, a->value, x);
}

/* The shortest turn from one angle to another. */
float fn_1_4DD8(M735_WRAPANGLE *a, float from, float to)
{
    float t = M735_AngleWrap(a, to);
    float f = M735_AngleWrap(a, from);
    float d = t - f;
    float ad = d < 0.0f ? -d : d;

    if (ad < a->range * 0.5f) {
        return d;
    }
    return (a->range - ad) * (d < 0.0f ? 1 : -1);
}

float lbl_1_bss_70;
float lbl_1_bss_74;
float lbl_1_bss_78;
float lbl_1_bss_7C;
float lbl_1_bss_80;
float lbl_1_bss_84;
float lbl_1_bss_88;
HuVecF lbl_1_data_398[16] = { { 0.0f, 0.0f, -692.3f }, { 176.7f, 0.0f, -515.5f }, { 353.5f, 0.0f, -338.7f }, { 530.3f, 0.0f, -162.0f }, { -176.7f, 0.0f, -515.5f }, { 0.0f, 0.0f, -338.7f }, { 176.7f, 0.0f, -162.0f }, { 353.5f, 0.0f, 14.7f }, { -353.5f, 0.0f, -338.7f }, { -176.7f, 0.0f, -162.0f }, { 0.0f, 0.0f, 14.7f }, { 176.7f, 0.0f, 191.5f }, { -530.3f, 0.0f, -162.0f }, { -353.5f, 0.0f, 14.7f }, { -176.7f, 0.0f, 191.5f }, { 0.0f, 0.0f, 368.30002f } };

void fn_1_4FF0(void)
{
    lbl_1_bss_70 = 0.27240694f;
    lbl_1_bss_74 = 150.0f;
    lbl_1_bss_78 = 30.000002f;
    lbl_1_bss_7C = 100.0f;
    lbl_1_data_398[0].x = 0.0f;
    lbl_1_data_398[0].y = 0.0f;
    lbl_1_data_398[0].z = -692.3f;
    lbl_1_data_398[1].x = 176.7f;
    lbl_1_data_398[1].y = 0.0f;
    lbl_1_data_398[1].z = -515.5f;
    lbl_1_data_398[2].x = 353.5f;
    lbl_1_data_398[2].y = 0.0f;
    lbl_1_data_398[2].z = -338.7f;
    lbl_1_data_398[3].x = 530.3f;
    lbl_1_data_398[3].y = 0.0f;
    lbl_1_data_398[3].z = -162.0f;
    lbl_1_data_398[4].x = -176.7f;
    lbl_1_data_398[4].y = 0.0f;
    lbl_1_data_398[4].z = -515.5f;
    lbl_1_data_398[5].x = 0.0f;
    lbl_1_data_398[5].y = 0.0f;
    lbl_1_data_398[5].z = -338.7f;
    lbl_1_data_398[6].x = 176.7f;
    lbl_1_data_398[6].y = 0.0f;
    lbl_1_data_398[6].z = -162.0f;
    lbl_1_data_398[7].x = 353.5f;
    lbl_1_data_398[7].y = 0.0f;
    lbl_1_data_398[7].z = 14.7f;
    lbl_1_data_398[8].x = -353.5f;
    lbl_1_data_398[8].y = 0.0f;
    lbl_1_data_398[8].z = -338.7f;
    lbl_1_data_398[9].x = -176.7f;
    lbl_1_data_398[9].y = 0.0f;
    lbl_1_data_398[9].z = -162.0f;
    lbl_1_data_398[10].x = 0.0f;
    lbl_1_data_398[10].y = 0.0f;
    lbl_1_data_398[10].z = 14.7f;
    lbl_1_data_398[11].x = 176.7f;
    lbl_1_data_398[11].y = 0.0f;
    lbl_1_data_398[11].z = 191.5f;
    lbl_1_data_398[12].x = -530.3f;
    lbl_1_data_398[12].y = 0.0f;
    lbl_1_data_398[12].z = -162.0f;
    lbl_1_data_398[13].x = -353.5f;
    lbl_1_data_398[13].y = 0.0f;
    lbl_1_data_398[13].z = 14.7f;
    lbl_1_data_398[14].x = -176.7f;
    lbl_1_data_398[14].y = 0.0f;
    lbl_1_data_398[14].z = 191.5f;
    lbl_1_data_398[15].x = 0.0f;
    lbl_1_data_398[15].y = 0.0f;
    lbl_1_data_398[15].z = 368.30002f;
    lbl_1_bss_80 = 140.0f;
    lbl_1_bss_84 = 1400.0f;
    lbl_1_bss_88 = 60.000004f;
}


#ifdef __MWERKS__
asm void fn_1_551C(M735_EVRECV *recv, M735_EVMSG *msg)
{
    nofralloc
    subi r3, r3, 0x20
    b fn_1_40D0
}

asm M735_FAN *fn_1_5524(M735_EVRECV *recv, s16 del)
{
    nofralloc
    subi r3, r3, 0x20
    b fn_1_3788
}

asm void *fn_1_552C(M735_HOOKOBJ *hook, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_4AB8
}

asm void fn_1_5534(M735_HOOKOBJ *hook, Mtx *view)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_4684
}

asm M735_SHADOW *fn_1_553C(M735_HOOKOBJ *hook, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_45DC
}
#else
void fn_1_551C(M735_EVRECV *recv, M735_EVMSG *msg)
{
    fn_1_40D0((M735_FAN *)((u8 *)recv - 0x20), msg);
}

M735_FAN *fn_1_5524(M735_EVRECV *recv, s16 del)
{
    return fn_1_3788((M735_FAN *)((u8 *)recv - 0x20), del);
}

void *fn_1_552C(M735_HOOKOBJ *hook, s16 del)
{
    return fn_1_4AB8((M735_SHADOW *)((u8 *)hook - 0x10), del);
}

void fn_1_5534(M735_HOOKOBJ *hook, Mtx *view)
{
    fn_1_4684((M735_SHADOW *)((u8 *)hook - 0x10), view);
}

M735_SHADOW *fn_1_553C(M735_HOOKOBJ *hook, s16 del)
{
    return fn_1_45DC((M735_SHADOW *)((u8 *)hook - 0x10), del);
}
#endif

HuVecF lbl_1_data_458 = { 0.0f, 0.0f, 0.0f };
M735_PTMF lbl_1_data_464 = { 0, -1, fn_1_4AB4 };
M735_PTMF lbl_1_data_470 = { 0, -1, fn_1_3A40 };
M735_PTMF lbl_1_data_47C = { 0, -1, fn_1_3BD4 };
M735_PTMF lbl_1_data_488 = { 0, -1, fn_1_3D40 };
M735_PTMF lbl_1_data_494 = { 0, -1, fn_1_3DEC };
M735_PTMF lbl_1_data_4A0 = { 0, -1, fn_1_3978 };
M735_PTMF lbl_1_data_4AC = { 0, -1, fn_1_4AB4 };
M735_PTMF lbl_1_data_4B8 = { 0, -1, fn_1_4AB4 };
M735_PTMF lbl_1_data_4C4 = { 0, -1, fn_1_3978 };
M735_PTMF lbl_1_data_4D0 = { 0, -1, fn_1_3EB8 };
M735_PTMF lbl_1_data_4DC = { 0, -1, fn_1_400C };
void *lbl_1_data_4E8[9] = { NULL, NULL, fn_1_45DC, fn_1_4680, NULL, NULL, fn_1_553C, fn_1_5534, fn_1_4684 };
void *lbl_1_data_50C[8] = { NULL, NULL, fn_1_4AB8, NULL, NULL, NULL, fn_1_552C, NULL };
void *lbl_1_data_52C[9] = { NULL, NULL, fn_1_3788, fn_1_38A4, NULL, NULL, fn_1_5524, fn_1_551C, fn_1_40D0 };
/* ==== File 5 (0x5544-0x7514): the board ==== */

extern void *lbl_1_data_654[];
extern M735_PTMF lbl_1_data_648;
extern HuVecF lbl_1_data_588[16];

void fn_1_5544(M735_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    M735_VectorInsert(vec, pos, num, value, sizeof(HuVecF), 0x15555555);
}

/* vector<HuVecF>::clear */
void fn_1_5B38(M735_VECTOR *vec)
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

void *fn_1_5B94(M735_VECTOR *vec, s16 del)
{
    if (vec) {
        HuVecF *begin = vec->data;
        HuVecF *p = begin + vec->size;
        HuVecF *q;

        while (p > begin) {
            p--;
            q = p;
        }
        vec->size = 0;
        if (vec->data) {
            fn_1_173F8(vec->data);
        }
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

M735_DLNODE **fn_1_5C38(M735_DLNODE **result, M735_DLIST *list, M735_DLNODE **first, M735_DLNODE **last)
{
    M735_DLNODE *tail;
    M735_DLNODE *head;
    M735_DLNODE *node;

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
        fn_1_173F8(node);
        list->size--;
    }
    *result = *last;
    return result;
}

static inline void M735_QueueClear(M735_DLIST *list)
{
    M735_DLNODE *result;
    M735_DLNODE *last = &list->head;
    M735_DLNODE *first = list->head.next;

    fn_1_6E80(&result, list, &first, &last);
}

/* The board (event id 4): keeps where each player and marker is, owns the cells and runs the
 * queue of players whose turn comes up. */
M735_BOARD *fn_1_5D14(M735_BOARD *board)
{
    s32 i;

    fn_1_20CF8(&board->listener, 4);
    lbl_1_bss_14 = board;
    board->listener.vtbl = lbl_1_data_654;
    M735_VecInit(&board->players);
    M735_VecInit(&board->vecB);
    M735_VecInit(&board->markers);
    board->timer = 0;
    fn_1_6FE4(&board->queue);
    fn_1_622C(board);
    fn_1_6540(board);
    fn_1_65F4(board);
    board->unk104 = 99;
    board->winners = 0;
    board->frame = 0;
    board->unk150 = 0;
    board->doneNum = 0;
    board->timer = fn_1_2B84(1.0f);
    M735_QueueClear(&board->queue);
    board->unk169 = 0;
    board->unk168 = 0;
    for (i = 0; i < 2; i++) {
        board->score[i] = 8;
    }
    M735_SETSTATE(board, lbl_1_data_648);
    return board;
}

M735_DLIST *fn_1_5F00(M735_DLIST *list, s16 del)
{
    if (list) {
        if (list && list) {
            M735_QueueClear(list);
        }
        if (del > 0) {
            fn_1_173F8(list);
        }
    }
    return list;
}

M735_DLIST *fn_1_5F98(M735_DLIST *list, s16 del)
{
    if (list) {
        if (list) {
            M735_QueueClear(list);
        }
        if (del > 0) {
            fn_1_173F8(list);
        }
    }
    return list;
}

M735_BOARD *fn_1_6028(M735_BOARD *board, s16 del)
{
    if (board) {
        board->listener.vtbl = lbl_1_data_654;
        if (&board->queue && &board->queue && &board->queue) {
            M735_QueueClear(&board->queue);
        }
        if (&board->markers && &board->markers && &board->markers && board->markers.data) {
            fn_1_173F8(board->markers.data);
        }
        if (&board->vecB && &board->vecB && &board->vecB && board->vecB.data) {
            fn_1_173F8(board->vecB.data);
        }
        if (&board->players && &board->players && &board->players && board->players.data) {
            fn_1_173F8(board->players.data);
        }
        if (&board->players) {
            lbl_1_bss_14 = NULL;
        }
        fn_1_20DD4(&board->listener, 0);
        if (del > 0) {
            fn_1_173F8(board);
        }
    }
    return board;
}

/* Each frame: follows the players and markers and runs the queue. */
void fn_1_61D8(M735_BOARD *board)
{
    fn_1_67B8(board);
    fn_1_68B8(board);
    fn_1_68BC(board);
    fn_1_6970(board);
    board->frame++;
}

/* Fills in the four players' entries from the player objects (event id 1). */
void fn_1_622C(M735_BOARD *board)
{
    M735_VECTOR list;
    s32 i;
    M735_GPLAYER *player;
    M735_BSIDE *side;

    M735_VecInit(&list);
    fn_1_21944(1, &list);
    for (i = 0; i < 4; i++) {
        player = ((M735_GPLAYER **)list.data)[i];
        side = &board->sides[player->slot];
        side->mgPlayer = player->mgPlayer;
        side->pos = player->pos;
        side->won = 0;
        side->pressed = player->unk40;
        side->unk10 = player->playerNo;
        side->owner = player->team;
        side->unk14 = player->slot;
        side->unk1C = player->charNo;
        side->target = -1;
        side->unk20 = player->unk94;
        side->count = 0;
        side->done = 0;
        side->limit = fn_1_2A7D8() % 180;
        fn_1_7610(&board->players, (u32 *)board->players.data + board->players.size, 1, (u32 *)&player);
    }
    if (list.data) {
        fn_1_173F8(list.data);
    }
}

M735_VECTOR *fn_1_6420(M735_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_173F8(vec->data);
        }
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

M735_VECTOR *fn_1_64B4(M735_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_173F8(vec->data);
        }
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

/* The starting colors of the sixteen cells. */
static const u8 lbl_1_rodata_468[16] = { 0, 1, 0, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 0, 1, 0 };

void fn_1_6540(M735_BOARD *board)
{
    s32 i;
    M735_BCELL *cell;

    for (i = 0; i < 16; i++) {
        cell = &board->cells[i];
        cell->pos.x = lbl_1_data_588[i].x;
        cell->pos.y = lbl_1_data_588[i].y;
        cell->pos.z = lbl_1_data_588[i].z;
        cell->unk14 = 0.0f;
        cell->owner = lbl_1_rodata_468[i];
        board->taken[i] = 0;
    }
}

/* Fills in the four markers' entries from the marker objects (event id 5). */
void fn_1_65F4(M735_BOARD *board)
{
    M735_VECTOR list;
    s32 i;
    M735_BMARK *mark;
    M735_CARRIER *marker;
    float f;

    M735_VecInit(&list);
    fn_1_21944(5, &list);
    for (i = 0; i < 4; i++) {
        mark = &board->marks[i];
        marker = ((M735_CARRIER **)list.data)[i];
        board->marks[i].pos.x = 0.0f;
        board->marks[i].pos.y = 0.0f;
        board->marks[i].pos.z = 0.0f;
        mark->pos = marker->pos;
        mark->unkC = marker->hookPos;
        f = marker->rotY;
        mark->unk1C = f;
        mark->unk18 = 0;
        fn_1_7610(&board->markers, (u32 *)board->markers.data + board->markers.size, 1, (u32 *)&marker);
    }
    if (list.data) {
        fn_1_173F8(list.data);
    }
}

/* Follows the players and counts those who are done. */
void fn_1_67B8(M735_BOARD *board)
{
    M735_VECTOR list;
    s32 i;
    M735_GPLAYER *player;
    M735_BSIDE *side;

    M735_VecInit(&list);
    fn_1_21944(1, &list);
    board->doneNum = 0;
    for (i = 0; i < 4; i++) {
        player = ((M735_GPLAYER **)list.data)[i];
        side = &board->sides[player->slot];
        side->pos = player->pos;
        if (side->done) {
            board->doneNum++;
        }
    }
    if (list.data) {
        fn_1_173F8(list.data);
    }
}

void fn_1_68B8(M735_BOARD *board) { }

void fn_1_68BC(M735_BOARD *board)
{
    M735_VECTOR list;
    s32 i;
    M735_BMARK *mark;
    M735_CARRIER *marker;

    M735_VecInit(&list);
    fn_1_21944(5, &list);
    for (i = 0; i < 4; i++) {
        mark = &board->marks[i];
        marker = ((M735_CARRIER **)list.data)[i];
    }
    if (list.data) {
        fn_1_173F8(list.data);
    }
}

/* Every second, gives the turn to the next player in the queue. */
void fn_1_6970(M735_BOARD *board)
{
    u8 done;
    M735_BSIDE *side;
    M735_QNODE *node;
    M735_DLNODE *result;
    M735_DLNODE *first;

    if (board->queue.size) {
        done = FALSE;
        if (board->timer > 0 && --board->timer == 0) {
            done = TRUE;
        }
        if (done) {
            node = (M735_QNODE *)board->queue.head.next;
            side = &board->sides[node->value];
            side->unk20 = 1;
            board->timer = fn_1_2B84(1.0f);
            first = board->queue.head.next;
            fn_1_6F5C(&result, &board->queue, &first);
        }
    }
}

M735_GPLAYER *fn_1_6A48(M735_BOARD *board, s32 slot)
{
    return *fn_1_7598(&board->players, slot);
}

void fn_1_6A8C(M735_BOARD *board) { }

void fn_1_6A90(M735_BOARD *board) { }

void fn_1_6A94(M735_BOARD *board) { }

M735_DLIST *fn_1_6A98(M735_DLIST *list, s16 del)
{
    if (list) {
        M735_QueueClear(list);
        if (del > 0) {
            fn_1_173F8(list);
        }
    }
    return list;
}

M735_VECTOR *fn_1_6B20(M735_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_173F8(vec->data);
        }
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

M735_VECTOR *fn_1_6BB4(M735_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_173F8(vec->data);
        }
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

M735_VECTOR *fn_1_6C40(M735_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_173F8(vec->data);
        }
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

M735_VECTOR *fn_1_6CD4(M735_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_173F8(vec->data);
        }
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

M735_VECTOR *fn_1_6D60(M735_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_173F8(vec->data);
        }
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

M735_VECTOR *fn_1_6DF4(M735_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_173F8(vec->data);
        }
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

M735_DLNODE **fn_1_6E80(M735_DLNODE **result, M735_DLIST *list, M735_DLNODE **first, M735_DLNODE **last)
{
    M735_DLNODE *tail;
    M735_DLNODE *head;
    M735_DLNODE *node;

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
        fn_1_173F8(node);
        list->size--;
    }
    *result = *last;
    return result;
}

M735_DLNODE **fn_1_6F5C(M735_DLNODE **result, M735_DLIST *list, M735_DLNODE **pos)
{
    M735_DLNODE *node = *pos;

    *pos = node->next;
    node->prev->next = node->next;
    node->next->prev = node->prev;
    fn_1_173F8(node);
    list->size--;
    *result = *pos;
    return result;
}

M735_DLIST *fn_1_6FE4(M735_DLIST *list)
{
    list->size = 0;
    list->head.next = &list->head;
    list->head.prev = &list->head;
    return list;
}

float lbl_1_bss_90;
float lbl_1_bss_94;
float lbl_1_bss_98;
float lbl_1_bss_9C;
float lbl_1_bss_A0;
HuVecF lbl_1_data_588[16] = { { 0.0f, 0.0f, -692.3f }, { 176.7f, 0.0f, -515.5f }, { 353.5f, 0.0f, -338.7f }, { 530.3f, 0.0f, -162.0f }, { -176.7f, 0.0f, -515.5f }, { 0.0f, 0.0f, -338.7f }, { 176.7f, 0.0f, -162.0f }, { 353.5f, 0.0f, 14.7f }, { -353.5f, 0.0f, -338.7f }, { -176.7f, 0.0f, -162.0f }, { 0.0f, 0.0f, 14.7f }, { 176.7f, 0.0f, 191.5f }, { -530.3f, 0.0f, -162.0f }, { -353.5f, 0.0f, 14.7f }, { -176.7f, 0.0f, 191.5f }, { 0.0f, 0.0f, 368.30002f } };

void fn_1_7018(void)
{
    lbl_1_bss_90 = 0.27240694f;
    lbl_1_bss_94 = 150.0f;
    lbl_1_bss_98 = 30.000002f;
    lbl_1_bss_9C = 100.0f;
    lbl_1_data_588[0].x = 0.0f;
    lbl_1_data_588[0].y = 0.0f;
    lbl_1_data_588[0].z = -692.3f;
    lbl_1_data_588[1].x = 176.7f;
    lbl_1_data_588[1].y = 0.0f;
    lbl_1_data_588[1].z = -515.5f;
    lbl_1_data_588[2].x = 353.5f;
    lbl_1_data_588[2].y = 0.0f;
    lbl_1_data_588[2].z = -338.7f;
    lbl_1_data_588[3].x = 530.3f;
    lbl_1_data_588[3].y = 0.0f;
    lbl_1_data_588[3].z = -162.0f;
    lbl_1_data_588[4].x = -176.7f;
    lbl_1_data_588[4].y = 0.0f;
    lbl_1_data_588[4].z = -515.5f;
    lbl_1_data_588[5].x = 0.0f;
    lbl_1_data_588[5].y = 0.0f;
    lbl_1_data_588[5].z = -338.7f;
    lbl_1_data_588[6].x = 176.7f;
    lbl_1_data_588[6].y = 0.0f;
    lbl_1_data_588[6].z = -162.0f;
    lbl_1_data_588[7].x = 353.5f;
    lbl_1_data_588[7].y = 0.0f;
    lbl_1_data_588[7].z = 14.7f;
    lbl_1_data_588[8].x = -353.5f;
    lbl_1_data_588[8].y = 0.0f;
    lbl_1_data_588[8].z = -338.7f;
    lbl_1_data_588[9].x = -176.7f;
    lbl_1_data_588[9].y = 0.0f;
    lbl_1_data_588[9].z = -162.0f;
    lbl_1_data_588[10].x = 0.0f;
    lbl_1_data_588[10].y = 0.0f;
    lbl_1_data_588[10].z = 14.7f;
    lbl_1_data_588[11].x = 176.7f;
    lbl_1_data_588[11].y = 0.0f;
    lbl_1_data_588[11].z = 191.5f;
    lbl_1_data_588[12].x = -530.3f;
    lbl_1_data_588[12].y = 0.0f;
    lbl_1_data_588[12].z = -162.0f;
    lbl_1_data_588[13].x = -353.5f;
    lbl_1_data_588[13].y = 0.0f;
    lbl_1_data_588[13].z = 14.7f;
    lbl_1_data_588[14].x = -176.7f;
    lbl_1_data_588[14].y = 0.0f;
    lbl_1_data_588[14].z = 191.5f;
    lbl_1_data_588[15].x = 0.0f;
    lbl_1_data_588[15].y = 0.0f;
    lbl_1_data_588[15].z = 368.30002f;
    lbl_1_bss_A0 = 140.0f;
}


M735_PTMF lbl_1_data_648 = { 0, -1, fn_1_6A8C };
void *lbl_1_data_654[4] = { NULL, NULL, fn_1_6028, fn_1_61D8 };
/* ==== File 6 (0x7514-0x9FD4): the four carriers who fly fallen players back ==== */

/* A carrier (0xA0; event id 5): waits off the side; when its player falls, it comes up under
 * them, flies them to a middle cell, drops them there and flies away. */

extern void *lbl_1_data_8C4[];
extern M735_PTMF lbl_1_data_840;
extern M735_PTMF lbl_1_data_858;
extern M735_PTMF lbl_1_data_864;
extern M735_PTMF lbl_1_data_870;
extern M735_PTMF lbl_1_data_87C;
extern M735_PTMF lbl_1_data_888;
extern M735_PTMF lbl_1_data_894;
extern M735_PTMF lbl_1_data_8A0;
extern M735_PTMF lbl_1_data_8AC;
extern M735_PTMF lbl_1_data_8B8;
extern HuVecF lbl_1_data_780[4];
extern HuVecF lbl_1_data_7B0[4];
extern HuVecF lbl_1_data_810[4];
extern float lbl_1_bss_B4;
extern float lbl_1_bss_BC;
extern float lbl_1_bss_C0;

M735_VECTOR *fn_1_7514(M735_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M735_VecData(vec)) {
            M735_VecFree(vec);
        }
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

/* vector<T *>::at */
void **fn_1_7598(M735_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M735_STDERR, "vector::at index out of range");
        fn_800F6464();
    }
    return (void **)vec->data + i;
}

/* vector<T *>::insert */
void fn_1_7610(M735_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M735_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}

void *fn_1_79C8(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_14 = NULL;
        if (del > 0) {
            fn_1_173F8(obj);
        }
    }
    return obj;
}

static const u32 lbl_1_rodata_560[3] = { 0x71000E, 0x71000F, 0x710010 };

M735_CARRIER *fn_1_7A24(M735_CARRIER *carrier, s32 index)
{
    HuVecF *at;

    fn_1_20CF8(&carrier->listener, 5);
    fn_1_287AC(&carrier->model, 0x71000D);
    fn_1_1C43C(&carrier->recv);
    carrier->listener.vtbl = lbl_1_data_8C4;
    carrier->recv.vtbl = lbl_1_data_8C4 + 4;
    carrier->wait = fn_1_2B84(1.0f);
    carrier->bobTimer = lbl_1_bss_BC;
    carrier->seTimer = fn_1_2B84(0.0f);
    carrier->index = index;
    carrier->rotY = 0.0f;
    carrier->speed = 3.0f;
    carrier->farDist = 300.0f;
    carrier->moving = 0;
    carrier->far = 1;
    fn_1_1C544(&carrier->recv, 0);
    fn_1_28A64(&carrier->model, (u32 *)lbl_1_rodata_560, 3);
    fn_1_270F0(&carrier->model.model, 0x40000002);
    fn_1_270B8(&carrier->model.model, 0x40000001);
    fn_1_28B28(&carrier->model, 0x71000E, 0x40000001);
    fn_1_2744C(&carrier->model.model, 2);
    at = &lbl_1_data_780[carrier->index];
    carrier->pos.x = at->x;
    carrier->pos.y = at->y;
    carrier->pos.z = at->z;
    carrier->slot = 0;
    fn_1_271D8(&carrier->model.model, &carrier->pos);
    fn_1_2744C(&carrier->model.model, 2);
    fn_1_270B8(&carrier->model.model, 1);
    fn_1_270F0(&carrier->model.model, 0x40000002);
    fn_1_270B8(&carrier->model.model, 0x40000001);
    carrier->hook = fn_1_276E4(&carrier->model.model, "itemhook_C");
    carrier->hookPos.x = carrier->hook->mesh.base.pos.x;
    carrier->hookPos.y = carrier->hook->mesh.base.pos.y;
    carrier->hookPos.z = carrier->hook->mesh.base.pos.z;
    carrier->goal.x = 0.0f;
    carrier->goal.y = 0.0f;
    carrier->goal.z = 0.0f;
    M735_SETSTATE(carrier, lbl_1_data_840);
    return carrier;
}

M735_CARRIER *fn_1_7CCC(M735_CARRIER *carrier, s16 del)
{
    if (carrier) {
        carrier->listener.vtbl = lbl_1_data_8C4;
        carrier->recv.vtbl = lbl_1_data_8C4 + 4;
        fn_1_1C458(&carrier->recv, 0);
        fn_1_2893C(&carrier->model, 0);
        fn_1_20DD4(&carrier->listener, 0);
        if (del > 0) {
            fn_1_173F8(carrier);
        }
    }
    return carrier;
}

/* Each frame: runs the state, flies, and tells the board where it and its hook are. */
void fn_1_7D58(M735_CARRIER *carrier)
{
    M735_BOARD *board = lbl_1_bss_14;
    HuVecF *p;

    if (fn_1_171B0(&carrier->state)) {
        M735_CALLPTMF1(carrier->state, carrier);
    }
    if (carrier->moving) {
        fn_1_7F48(carrier);
    }
    fn_1_9040(carrier);
    fn_1_92BC(carrier);
    carrier->hookPos.x = carrier->hook->mesh.base.pos.x;
    carrier->hookPos.y = carrier->hook->mesh.base.pos.y;
    carrier->hookPos.z = carrier->hook->mesh.base.pos.z;
    p = &board->marks[carrier->slot].pos;
    p->x = carrier->pos.x;
    p->y = carrier->pos.y;
    p->z = carrier->pos.z;
    p = &board->marks[carrier->slot].unkC;
    p->x = carrier->hookPos.x;
    p->y = carrier->hookPos.y;
    p->z = carrier->hookPos.z;
}

/* A carrier's event handler. */
void fn_1_7E54(M735_CARRIER *carrier, M735_EVMSG *msg)
{
    M735_BOARD *board = lbl_1_bss_14;
    HuVecF *at;

    switch (msg->p1) {
        case 0:
            carrier->slot = board->sides[carrier->index].unk14;
            at = &lbl_1_data_780[carrier->slot];
            carrier->pos.x = at->x;
            carrier->pos.y = at->y;
            carrier->pos.z = at->z;
            break;
        case 3:
            M735_SETSTATE(carrier, lbl_1_data_858);
            break;
    }
}

void fn_1_7F2C(M735_CARRIER *carrier, HuVecF *pos)
{
    carrier->goal.x = pos->x;
    carrier->goal.y = pos->y;
    carrier->goal.z = pos->z;
}

static const HuVecF lbl_1_rodata_57C = { 0.0f, 0.0f, 0.0f };
static const HuVecF lbl_1_rodata_588 = { 0.0f, 0.0f, 0.0f };
static const HuVecF lbl_1_rodata_594 = { 0.0f, 0.0f, 0.0f };

/* Flies toward the goal, turning to face it; stops within 50. */
void fn_1_7F48(M735_CARRIER *carrier)
{
    HuVecF pos = carrier->pos;
    HuVecF goal = carrier->goal;
    HuVecF dir = lbl_1_rodata_57C;
    HuVecF face = lbl_1_rodata_588;
    HuVecF rot = lbl_1_rodata_594;
    float dist = sqrtf(PSVECSquareDistance(&pos, &goal));
    M735_BOARD *board = lbl_1_bss_14;

    if (dist >= carrier->farDist) {
        carrier->far = 1;
    }
    else {
        carrier->far = 0;
    }
    PSVECSubtract(&goal, &pos, &dir);
    if (dir.x != 0.0f || dir.y != 0.0f || dir.z != 0.0f) {
        PSVECNormalize(&dir, &dir);
    }
    face.y = 180.0 * (atan2(dir.x, dir.z) / M_PI);
    fn_1_9178(carrier, face.y);
    rot.y = carrier->rotY;
    PSVECScale(&dir, &dir, carrier->speed);
    PSVECAdd(&carrier->pos, &dir, &carrier->pos);
    fn_1_90B4(carrier);
    fn_1_271D8(&carrier->model.model, &carrier->pos);
    fn_1_27268(&carrier->model.model, &rot);
    carrier->rotY = rot.y;
    board->marks[carrier->slot].unk1C = rot.y;
    if (dist <= 50.0f) {
        carrier->moving = 0;
    }
}

static const HuVecF lbl_1_rodata_5CC = { 0.0f, 0.0f, 0.0f };

/* Picks a random goal over the stage. */
void fn_1_82F0(M735_CARRIER *carrier)
{
    HuVecF goal = lbl_1_rodata_5CC;

    goal.x = fn_1_2A8BC(-1500.0f, 1500.0f);
    goal.y = 300.0f;
    goal.z = fn_1_2A8BC(-1500.0f, 1500.0f);
    {
        HuVecF g = goal;
        carrier->goal.x = g.x;
        carrier->goal.y = g.y;
        carrier->goal.z = g.z;
    }
    M735_SETSTATE(carrier, lbl_1_data_864);
}

static const HuVecF lbl_1_rodata_5E0 = { 0.0f, 0.0f, 0.0f };

/* Waiting: when its player has fallen and it is their turn, comes up under them (a little
 * further out if they fell away from the edge) and starts rising. */
void fn_1_83F0(M735_CARRIER *carrier)
{
    M735_BOARD *board = lbl_1_bss_14;
    M735_BSIDE *side = &board->sides[carrier->slot];
    HuVecF at;
    float dist;
    s32 quad;
    HuVecF dir;

    if (board->sides[carrier->slot].unk20 == 1) {
        at = side->pos;
        dist = sqrtf(PSVECSquareDistance(&at, &carrier->pos));
        quad = 0;
        dir = lbl_1_rodata_5E0;
        if (dist >= 100.0f) {
            if (at.x >= 0.0f && at.z <= -150.0f) {
                quad = 0;
            }
            if (at.x < 0.0f && at.z <= -150.0f) {
                quad = 1;
            }
            if (at.x < 0.0f && at.z > -150.0f) {
                quad = 2;
            }
            if (at.x >= 0.0f && at.z > -150.0f) {
                quad = 3;
            }
            PSVECSubtract(&lbl_1_data_810[quad], &at, &dir);
            if (dir.x != 0.0f && dir.y != 0.0f && dir.z != 0.0f) {
                PSVECNormalize(&dir, &dir);
            }
            PSVECScale(&dir, &dir, 100.0f);
            PSVECAdd(&at, &dir, &at);
        }
        fn_1_270F0(&carrier->model.model, 1);
        carrier->rising = 1;
        carrier->bobTimer = lbl_1_bss_BC;
        carrier->pos.x = at.x;
        carrier->pos.y = at.y;
        carrier->pos.z = at.z;
        carrier->farDist = 1000.0f;
        fn_1_28C1C(&carrier->model, 0x710010, 8.0f, 8.0f, 0x40000001);
        fn_1_271D8(&carrier->model.model, &carrier->pos);
        M735_SETSTATE(carrier, lbl_1_data_870);
    }
}

/* Rises straight up with the player. */
void fn_1_886C(M735_CARRIER *carrier)
{
    M735_BOARD *board = lbl_1_bss_14;
    HuVecF goal = carrier->pos;

    goal.y = 500.0f;
    {
        HuVecF g = goal;
        carrier->goal.x = g.x;
        carrier->goal.y = g.y;
        carrier->goal.z = g.z;
    }
    carrier->moving = 1;
    carrier->seTimer = lbl_1_bss_C0;
    board->sides[carrier->slot].unk20 = 2;
    M735_SETSTATE(carrier, lbl_1_data_87C);
}

/* When it has risen, flies back over the player's position. */
void fn_1_896C(M735_CARRIER *carrier)
{
    if (!carrier->moving) {
        M735_BOARD *board = lbl_1_bss_14;
        HuVecF goal = board->sides[carrier->slot].pos;
        {
            HuVecF g = goal;
            carrier->goal.x = g.x;
            carrier->goal.y = g.y;
            carrier->goal.z = g.z;
        }
        carrier->moving = 1;
        board->sides[carrier->slot].unk20 = 3;
        M735_SETSTATE(carrier, lbl_1_data_888);
    }
}

static const u8 lbl_1_rodata_600[4] = { 5, 6, 9, 10 };

/* When it has risen, flies to the nearest of the four middle cells. */
void fn_1_8A5C(M735_CARRIER *carrier)
{
    if (!carrier->moving) {
        M735_BOARD *board = lbl_1_bss_14;
        u8 cells[4];
        s32 best;
        float bestDist;
        s32 i;
        M735_BCELL *cell;
        float dist;
        HuVecF goal;

        *(u32 *)cells = *(u32 *)lbl_1_rodata_600;
        best = 0;
        bestDist = 10000.0f;
        carrier->farDist = 300.0f;
        for (i = 0; i < 4; i++) {
            cell = &board->cells[cells[i]];
            dist = sqrtf(PSVECSquareDistance(&cell->pos, &carrier->pos));
            if (bestDist > dist) {
                bestDist = dist;
                best = cells[i];
            }
        }
        goal = board->cells[best].pos;
        goal.y = 500.0f;
        {
            HuVecF g = goal;
            carrier->goal.x = g.x;
            carrier->goal.y = g.y;
            carrier->goal.z = g.z;
        }
        carrier->moving = 1;
        carrier->far = 1;
        carrier->speed = 3.0f;
        board->sides[carrier->slot].unk20 = 4;
        M735_SETSTATE(carrier, lbl_1_data_894);
    }
}

/* Over the cell: lets the player go. */
void fn_1_8D88(M735_CARRIER *carrier)
{
    if (!carrier->moving) {
        M735_BOARD *board = lbl_1_bss_14;
        board->sides[carrier->slot].unk20 = 0;
        carrier->wait = fn_1_2B84(0.2f);
        M735_SETSTATE(carrier, lbl_1_data_8A0);
    }
}

/* Flies away up into the sky. */
void fn_1_8E44(M735_CARRIER *carrier)
{
    M735_BOARD *board = lbl_1_bss_14;
    HuVecF goal = carrier->pos;

    goal = lbl_1_data_7B0[carrier->slot];
    {
        HuVecF g = goal;
        carrier->goal.x = g.x;
        carrier->goal.y = g.y;
        carrier->goal.z = g.z;
    }
    carrier->moving = 1;
    carrier->far = 1;
    carrier->speed = 3.0f;
    fn_1_28C1C(&carrier->model, 0x71000E, 8.0f, 8.0f, 0x40000001);
    M735_SETSTATE(carrier, lbl_1_data_8AC);
}

/* Gone: goes back to its waiting place, hidden. */
void fn_1_8F94(M735_CARRIER *carrier)
{
    HuVecF *at;

    if (!carrier->moving) {
        at = &lbl_1_data_780[carrier->slot];
        carrier->pos.x = at->x;
        carrier->pos.y = at->y;
        carrier->pos.z = at->z;
        fn_1_270B8(&carrier->model.model, 1);
        M735_SETSTATE(carrier, lbl_1_data_8B8);
    }
}

/* Speeds up while far from the goal and slows down near it. */
void fn_1_9040(M735_CARRIER *carrier)
{
    if (carrier->far) {
        if (carrier->speed < 30.0f) {
            carrier->speed += 0.3f;
        }
    }
    else if (carrier->speed > 3.0f) {
        carrier->speed -= 0.5f;
    }
}

/* Bobs up and down. */
void fn_1_90B4(M735_CARRIER *carrier)
{
    u8 done;

    if (carrier->rising) {
        carrier->pos.y += 1.0f;
    }
    else {
        carrier->pos.y -= 1.0f;
    }
    done = FALSE;
    if (carrier->bobTimer > 0 && --carrier->bobTimer == 0) {
        done = TRUE;
    }
    if (done) {
        if (carrier->rising) {
            carrier->rising = 0;
        }
        else {
            carrier->rising = 1;
        }
        carrier->bobTimer = lbl_1_bss_BC;
    }
}

/* Turns toward an angle at 12 degrees a frame. */
void fn_1_9178(M735_CARRIER *carrier, float rotY)
{
    float d = carrier->rotY - rotY;
    float ad = d < 0.0f ? -d : d;

    if (ad < 12.0f) {
        carrier->rotY = rotY;
    }
    else if (carrier->rotY >= rotY) {
        carrier->rotY -= 12.0f;
    }
    else {
        carrier->rotY += 12.0f;
    }
}

/* Plays the wing flap now and then. */
void fn_1_922C(M735_CARRIER *carrier)
{
    u8 done = FALSE;

    if (carrier->seTimer > 0 && --carrier->seTimer == 0) {
        done = TRUE;
    }
    if (done) {
        carrier->seTimer = lbl_1_bss_C0;
        fn_1_144E0(1, 0x60A, &carrier->pos);
    }
}

static const HuVecF lbl_1_rodata_61C = { 0.0f, 0.0f, 0.0f };
static const HuVecF lbl_1_rodata_628 = { 0.0f, 0.0f, 0.0f };

/* Keeps the carriers apart: the model is drawn pushed away from the others that are too near. */
void fn_1_92BC(M735_CARRIER *carrier)
{
    M735_BOARD *board = lbl_1_bss_14;
    HuVecF push = lbl_1_rodata_61C;
    HuVecF pos = carrier->pos;
    s32 i;
    M735_BMARK *other;
    HuVecF d;
    float amount;
    float rate;
    float dist;

    for (i = 0; i < 4; i++) {
        if (i != carrier->index) {
            other = &board->marks[i];
            d = lbl_1_rodata_628;
            amount = 0.0f;
            rate = 0.5f;
            dist = sqrtf(PSVECSquareDistance(&board->marks[carrier->index].pos, &other->pos));
            if (!(dist >= 2.0f * lbl_1_bss_B4) && !(dist <= 1.0)) {
                amount = (2.0f * lbl_1_bss_B4 - dist) * 0.5f;
                PSVECSubtract(&board->marks[carrier->index].pos, &other->pos, &d);
                PSVECNormalize(&d, &d);
                PSVECScale(&d, &d, amount * rate);
                PSVECAdd(&d, &push, &push);
            }
        }
    }
    PSVECAdd(&pos, &push, &pos);
    fn_1_271D8(&carrier->model.model, &pos);
}

void fn_1_9614(M735_CARRIER *carrier) { }

float lbl_1_bss_A8;
float lbl_1_bss_AC;
float lbl_1_bss_B0;
float lbl_1_bss_B4;
float lbl_1_bss_B8;
float lbl_1_bss_BC;
float lbl_1_bss_C0;
HuVecF lbl_1_data_6C0[16] = { { 0.0f, 0.0f, -692.3f }, { 176.7f, 0.0f, -515.5f }, { 353.5f, 0.0f, -338.7f }, { 530.3f, 0.0f, -162.0f }, { -176.7f, 0.0f, -515.5f }, { 0.0f, 0.0f, -338.7f }, { 176.7f, 0.0f, -162.0f }, { 353.5f, 0.0f, 14.7f }, { -353.5f, 0.0f, -338.7f }, { -176.7f, 0.0f, -162.0f }, { 0.0f, 0.0f, 14.7f }, { 176.7f, 0.0f, 191.5f }, { -530.3f, 0.0f, -162.0f }, { -353.5f, 0.0f, 14.7f }, { -176.7f, 0.0f, 191.5f }, { 0.0f, 0.0f, 368.30002f } };
HuVecF lbl_1_data_780[4] = { { -1500.0f, 500.0f, -338.7f }, { 1500.0f, 500.0f, -338.7f }, { -1500.0f, 500.0f, 14.7f }, { 1500.0f, 500.0f, 14.7f } };
HuVecF lbl_1_data_7B0[4] = { { -1500.0f, 2000.0f, -338.7f }, { 1500.0f, 2000.0f, -338.7f }, { -1500.0f, 2000.0f, 14.7f }, { 1500.0f, 2000.0f, 14.7f } };
HuVecF lbl_1_data_7E0[4] = { { -276.69998f, 500.0f, -338.7f }, { 276.69998f, 500.0f, -338.7f }, { -276.69998f, 500.0f, 14.7f }, { 276.69998f, 500.0f, 14.7f } };
HuVecF lbl_1_data_810[4] = { { 500.0f, -2500.0f, -600.0f }, { -600.0f, -2500.0f, -600.0f }, { -600.0f, -2500.0f, 300.0f }, { 500.0f, -2500.0f, 300.0f } };

void fn_1_9618(void)
{
    lbl_1_bss_A8 = 0.27240694f;
    lbl_1_bss_AC = 150.0f;
    lbl_1_bss_B0 = 30.000002f;
    lbl_1_bss_B4 = 100.0f;
    lbl_1_data_6C0[0].x = 0.0f;
    lbl_1_data_6C0[0].y = 0.0f;
    lbl_1_data_6C0[0].z = -692.3f;
    lbl_1_data_6C0[1].x = 176.7f;
    lbl_1_data_6C0[1].y = 0.0f;
    lbl_1_data_6C0[1].z = -515.5f;
    lbl_1_data_6C0[2].x = 353.5f;
    lbl_1_data_6C0[2].y = 0.0f;
    lbl_1_data_6C0[2].z = -338.7f;
    lbl_1_data_6C0[3].x = 530.3f;
    lbl_1_data_6C0[3].y = 0.0f;
    lbl_1_data_6C0[3].z = -162.0f;
    lbl_1_data_6C0[4].x = -176.7f;
    lbl_1_data_6C0[4].y = 0.0f;
    lbl_1_data_6C0[4].z = -515.5f;
    lbl_1_data_6C0[5].x = 0.0f;
    lbl_1_data_6C0[5].y = 0.0f;
    lbl_1_data_6C0[5].z = -338.7f;
    lbl_1_data_6C0[6].x = 176.7f;
    lbl_1_data_6C0[6].y = 0.0f;
    lbl_1_data_6C0[6].z = -162.0f;
    lbl_1_data_6C0[7].x = 353.5f;
    lbl_1_data_6C0[7].y = 0.0f;
    lbl_1_data_6C0[7].z = 14.7f;
    lbl_1_data_6C0[8].x = -353.5f;
    lbl_1_data_6C0[8].y = 0.0f;
    lbl_1_data_6C0[8].z = -338.7f;
    lbl_1_data_6C0[9].x = -176.7f;
    lbl_1_data_6C0[9].y = 0.0f;
    lbl_1_data_6C0[9].z = -162.0f;
    lbl_1_data_6C0[10].x = 0.0f;
    lbl_1_data_6C0[10].y = 0.0f;
    lbl_1_data_6C0[10].z = 14.7f;
    lbl_1_data_6C0[11].x = 176.7f;
    lbl_1_data_6C0[11].y = 0.0f;
    lbl_1_data_6C0[11].z = 191.5f;
    lbl_1_data_6C0[12].x = -530.3f;
    lbl_1_data_6C0[12].y = 0.0f;
    lbl_1_data_6C0[12].z = -162.0f;
    lbl_1_data_6C0[13].x = -353.5f;
    lbl_1_data_6C0[13].y = 0.0f;
    lbl_1_data_6C0[13].z = 14.7f;
    lbl_1_data_6C0[14].x = -176.7f;
    lbl_1_data_6C0[14].y = 0.0f;
    lbl_1_data_6C0[14].z = 191.5f;
    lbl_1_data_6C0[15].x = 0.0f;
    lbl_1_data_6C0[15].y = 0.0f;
    lbl_1_data_6C0[15].z = 368.30002f;
    lbl_1_bss_B8 = 140.0f;
    lbl_1_bss_BC = 18.0f;
    lbl_1_bss_C0 = 12.0f;
    lbl_1_data_780[0].x = -1500.0f;
    lbl_1_data_780[0].y = 500.0f;
    lbl_1_data_780[0].z = -338.7f;
    lbl_1_data_780[1].x = 1500.0f;
    lbl_1_data_780[1].y = 500.0f;
    lbl_1_data_780[1].z = -338.7f;
    lbl_1_data_780[2].x = -1500.0f;
    lbl_1_data_780[2].y = 500.0f;
    lbl_1_data_780[2].z = 14.7f;
    lbl_1_data_780[3].x = 1500.0f;
    lbl_1_data_780[3].y = 500.0f;
    lbl_1_data_780[3].z = 14.7f;
    lbl_1_data_7B0[0].x = -1500.0f;
    lbl_1_data_7B0[0].y = 2000.0f;
    lbl_1_data_7B0[0].z = -338.7f;
    lbl_1_data_7B0[1].x = 1500.0f;
    lbl_1_data_7B0[1].y = 2000.0f;
    lbl_1_data_7B0[1].z = -338.7f;
    lbl_1_data_7B0[2].x = -1500.0f;
    lbl_1_data_7B0[2].y = 2000.0f;
    lbl_1_data_7B0[2].z = 14.7f;
    lbl_1_data_7B0[3].x = 1500.0f;
    lbl_1_data_7B0[3].y = 2000.0f;
    lbl_1_data_7B0[3].z = 14.7f;
    lbl_1_data_7E0[0].x = -276.69998f;
    lbl_1_data_7E0[0].y = 500.0f;
    lbl_1_data_7E0[0].z = -338.7f;
    lbl_1_data_7E0[1].x = 276.69998f;
    lbl_1_data_7E0[1].y = 500.0f;
    lbl_1_data_7E0[1].z = -338.7f;
    lbl_1_data_7E0[2].x = -276.69998f;
    lbl_1_data_7E0[2].y = 500.0f;
    lbl_1_data_7E0[2].z = 14.7f;
    lbl_1_data_7E0[3].x = 276.69998f;
    lbl_1_data_7E0[3].y = 500.0f;
    lbl_1_data_7E0[3].z = 14.7f;
    lbl_1_data_810[0].x = 500.0f;
    lbl_1_data_810[0].y = -2500.0f;
    lbl_1_data_810[0].z = -600.0f;
    lbl_1_data_810[1].x = -600.0f;
    lbl_1_data_810[1].y = -2500.0f;
    lbl_1_data_810[1].z = -600.0f;
    lbl_1_data_810[2].x = -600.0f;
    lbl_1_data_810[2].y = -2500.0f;
    lbl_1_data_810[2].z = 300.0f;
    lbl_1_data_810[3].x = 500.0f;
    lbl_1_data_810[3].y = -2500.0f;
    lbl_1_data_810[3].z = 300.0f;
}


#ifdef __MWERKS__
asm void fn_1_9FC4(M735_EVRECV *recv, M735_EVMSG *msg)
{
    nofralloc
    subi r3, r3, 0x20
    b fn_1_7E54
}

asm M735_CARRIER *fn_1_9FCC(M735_EVRECV *recv, s16 del)
{
    nofralloc
    subi r3, r3, 0x20
    b fn_1_7CCC
}
#else
void fn_1_9FC4(M735_EVRECV *recv, M735_EVMSG *msg)
{
    fn_1_7E54((M735_CARRIER *)((u8 *)recv - 0x20), msg);
}

M735_CARRIER *fn_1_9FCC(M735_EVRECV *recv, s16 del)
{
    return fn_1_7CCC((M735_CARRIER *)((u8 *)recv - 0x20), del);
}
#endif

M735_PTMF lbl_1_data_840 = { 0, -1, fn_1_9614 };
M735_PTMF lbl_1_data_858 = { 0, -1, fn_1_83F0 };
M735_PTMF lbl_1_data_864 = { 0, -1, fn_1_7F48 };
M735_PTMF lbl_1_data_870 = { 0, -1, fn_1_886C };
M735_PTMF lbl_1_data_87C = { 0, -1, fn_1_8A5C };
M735_PTMF lbl_1_data_888 = { 0, -1, fn_1_8A5C };
M735_PTMF lbl_1_data_894 = { 0, -1, fn_1_8D88 };
M735_PTMF lbl_1_data_8A0 = { 0, -1, fn_1_8E44 };
M735_PTMF lbl_1_data_8AC = { 0, -1, fn_1_8F94 };
M735_PTMF lbl_1_data_8B8 = { 0, -1, fn_1_83F0 };
void *lbl_1_data_8C4[9] = { NULL, NULL, fn_1_7CCC, fn_1_7D58, NULL, NULL, fn_1_9FCC, fn_1_9FC4, fn_1_7E54 };
/* ==== File 7 (0x9FD4-0xA0AC): ObjectSetup ==== */

/* The heap size the library gives the minigame. */
const s32 lbl_1_rodata_6A0 = 0x40000;

void ObjectSetup(void)
{
    M735_GAME *game = fn_1_172F8(sizeof(M735_GAME));
    if (game) {
        game = fn_1_229C(game);
    }
    fn_1_261C8(&game->core);
}

s32 lbl_1_bss_C8;
s32 lbl_1_bss_CC;
s32 lbl_1_bss_D0;

void fn_1_A02C(void)
{
    lbl_1_bss_C8 = fn_1_30F4(2);
    lbl_1_bss_CC = fn_1_2B98(3.5);
    lbl_1_bss_D0 = fn_1_2B98(3.5);
}
/* ==== File 8 (0xA0AC-0xADC0): the stage ==== */

/* The stage (0x40; event id 3): five models, the shadow light and the collision map. */

extern void *lbl_1_data_9B4[];
extern M735_PTMF lbl_1_data_9A8;

M735_STAGE *lbl_1_bss_34;

ANIMDATA *fn_1_A0AC(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    return anim;
}

static const HuVecF lbl_1_rodata_708 = { 0.0f, 3000.0f, 0.0f };
static const HuVecF lbl_1_rodata_714 = { 0.0f, 0.0f, -300.0f };
static const s16 lbl_1_rodata_720[3] = { 0, 0, 0 };

M735_STAGE *fn_1_A0F0(M735_STAGE *stage)
{
    M735_MODEL *model;
    HuVecF eye;
    HuVecF at;
    HuVecF dir;
    HuVecF lightPos;
    HuVecF up;
    s16 ids[3];

    fn_1_20CF8(&stage->listener, 3);
    lbl_1_bss_34 = &stage->recv ? stage : NULL;
    fn_1_1C43C(&stage->recv);
    stage->listener.vtbl = lbl_1_data_9B4;
    stage->recv.vtbl = lbl_1_data_9B4 + 4;
    M735_VecInit(&stage->unk14);
    fn_1_1C544(&stage->recv, 0);
    model = fn_1_172F8(sizeof(M735_MODEL));
    if (model) {
        model = fn_1_26C0C(model, 0x710000);
    }
    stage->models[0] = model;
    model = fn_1_172F8(sizeof(M735_MODEL));
    if (model) {
        model = fn_1_26C0C(model, 0x710001);
    }
    stage->models[1] = model;
    model = fn_1_172F8(sizeof(M735_MODEL));
    if (model) {
        model = fn_1_26C0C(model, 0x710002);
    }
    stage->models[2] = model;
    model = fn_1_172F8(sizeof(M735_MODEL));
    if (model) {
        model = fn_1_26C0C(model, 0x710003);
    }
    stage->models[3] = model;
    model = fn_1_172F8(sizeof(M735_MODEL));
    if (model) {
        model = fn_1_26C0C(model, 0x710004);
    }
    stage->models[4] = model;
    fn_1_2744C(stage->models[0], 1);
    fn_1_2744C(stage->models[1], 0);
    fn_1_2744C(stage->models[2], 1);
    fn_1_2744C(stage->models[3], 1);
    fn_1_2744C(stage->models[4], 1);
    fn_1_27484(stage->models[0], 1);
    fn_1_27484(stage->models[1], 1);
    fn_1_27484(stage->models[2], 1);
    fn_1_27484(stage->models[3], 1);
    fn_1_27484(stage->models[4], 1);
    fn_1_270B8(stage->models[2], 1);
    fn_1_270B8(stage->models[3], 1);
    fn_1_270B8(stage->models[4], 1);
    fn_1_27570(stage->models[0], 1);
    fn_1_270B8(stage->models[0], 0x40000002);
    Hu3DModelCameraInfoSet(stage->models[0]->id, 1);
    eye = lbl_1_rodata_708;
    at = lbl_1_rodata_714;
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
    ids[0] = lbl_1_rodata_720[0];
    ids[1] = lbl_1_rodata_720[1];
    ids[2] = lbl_1_rodata_720[2];
    ids[0] = stage->models[2]->id;
    ids[1] = stage->models[3]->id;
    ids[2] = stage->models[4]->id;
    MgActorColMapInit(ids, 3, 0x28);
    MgActorColMapMaskSet(0, 0xFF00);
    MgActorColMapMaskSet(1, 0xFF);
    MgActorColMapMaskSet(2, 0xFF0000);
    M735_SETSTATE(stage, lbl_1_data_9A8);
    return stage;
}

M735_VECTOR *fn_1_A54C(M735_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_173F8(vec->data);
        }
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

M735_VECTOR *fn_1_A5E0(M735_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_173F8(vec->data);
        }
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

M735_STAGE *fn_1_A66C(M735_STAGE *stage, s16 del)
{
    if (stage) {
        stage->listener.vtbl = lbl_1_data_9B4;
        stage->recv.vtbl = lbl_1_data_9B4 + 4;
        if (&stage->unk14 && &stage->unk14 && &stage->unk14 && M735_VecData(&stage->unk14)) {
            M735_VecFree(&stage->unk14);
        }
        fn_1_1C458(&stage->recv, 0);
        if (&stage->recv) {
            lbl_1_bss_34 = NULL;
        }
        fn_1_20DD4(&stage->listener, 0);
        if (del > 0) {
            fn_1_173F8(stage);
        }
    }
    return stage;
}

void fn_1_A764(M735_STAGE *stage)
{
    if (fn_1_171B0(&stage->state)) {
        M735_CALLPTMF1(stage->state, stage);
    }
}

void fn_1_A7AC(M735_STAGE *stage) { }

void fn_1_A7B0(M735_STAGE *stage) { }

void fn_1_A7B4(M735_STAGE *stage) { }

/* The stage's event handler: at the start, stops the stage model's motion looping. */
void fn_1_A7B8(M735_STAGE *stage, M735_EVMSG *msg)
{
    switch (msg->p1) {
        case 1:
            fn_1_270F0(stage->models[0], 0x40000002);
            break;
    }
}

void fn_1_A80C(void *unused, M735_MODEL *model)
{
    if (model) {
        if (model) {
            fn_1_27070(model, -1);
        }
        fn_1_173F8(model);
    }
}

void *fn_1_A858(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_34 = NULL;
        if (del > 0) {
            fn_1_173F8(obj);
        }
    }
    return obj;
}

float lbl_1_bss_D8;
float lbl_1_bss_DC;
float lbl_1_bss_E0;
float lbl_1_bss_E4;
float lbl_1_bss_E8;
HuVecF lbl_1_data_8E8[16] = { { 0.0f, 0.0f, -692.3f }, { 176.7f, 0.0f, -515.5f }, { 353.5f, 0.0f, -338.7f }, { 530.3f, 0.0f, -162.0f }, { -176.7f, 0.0f, -515.5f }, { 0.0f, 0.0f, -338.7f }, { 176.7f, 0.0f, -162.0f }, { 353.5f, 0.0f, 14.7f }, { -353.5f, 0.0f, -338.7f }, { -176.7f, 0.0f, -162.0f }, { 0.0f, 0.0f, 14.7f }, { 176.7f, 0.0f, 191.5f }, { -530.3f, 0.0f, -162.0f }, { -353.5f, 0.0f, 14.7f }, { -176.7f, 0.0f, 191.5f }, { 0.0f, 0.0f, 368.30002f } };

void fn_1_A8B4(void)
{
    lbl_1_bss_D8 = 0.27240694f;
    lbl_1_bss_DC = 150.0f;
    lbl_1_bss_E0 = 30.000002f;
    lbl_1_bss_E4 = 100.0f;
    lbl_1_data_8E8[0].x = 0.0f;
    lbl_1_data_8E8[0].y = 0.0f;
    lbl_1_data_8E8[0].z = -692.3f;
    lbl_1_data_8E8[1].x = 176.7f;
    lbl_1_data_8E8[1].y = 0.0f;
    lbl_1_data_8E8[1].z = -515.5f;
    lbl_1_data_8E8[2].x = 353.5f;
    lbl_1_data_8E8[2].y = 0.0f;
    lbl_1_data_8E8[2].z = -338.7f;
    lbl_1_data_8E8[3].x = 530.3f;
    lbl_1_data_8E8[3].y = 0.0f;
    lbl_1_data_8E8[3].z = -162.0f;
    lbl_1_data_8E8[4].x = -176.7f;
    lbl_1_data_8E8[4].y = 0.0f;
    lbl_1_data_8E8[4].z = -515.5f;
    lbl_1_data_8E8[5].x = 0.0f;
    lbl_1_data_8E8[5].y = 0.0f;
    lbl_1_data_8E8[5].z = -338.7f;
    lbl_1_data_8E8[6].x = 176.7f;
    lbl_1_data_8E8[6].y = 0.0f;
    lbl_1_data_8E8[6].z = -162.0f;
    lbl_1_data_8E8[7].x = 353.5f;
    lbl_1_data_8E8[7].y = 0.0f;
    lbl_1_data_8E8[7].z = 14.7f;
    lbl_1_data_8E8[8].x = -353.5f;
    lbl_1_data_8E8[8].y = 0.0f;
    lbl_1_data_8E8[8].z = -338.7f;
    lbl_1_data_8E8[9].x = -176.7f;
    lbl_1_data_8E8[9].y = 0.0f;
    lbl_1_data_8E8[9].z = -162.0f;
    lbl_1_data_8E8[10].x = 0.0f;
    lbl_1_data_8E8[10].y = 0.0f;
    lbl_1_data_8E8[10].z = 14.7f;
    lbl_1_data_8E8[11].x = 176.7f;
    lbl_1_data_8E8[11].y = 0.0f;
    lbl_1_data_8E8[11].z = 191.5f;
    lbl_1_data_8E8[12].x = -530.3f;
    lbl_1_data_8E8[12].y = 0.0f;
    lbl_1_data_8E8[12].z = -162.0f;
    lbl_1_data_8E8[13].x = -353.5f;
    lbl_1_data_8E8[13].y = 0.0f;
    lbl_1_data_8E8[13].z = 14.7f;
    lbl_1_data_8E8[14].x = -176.7f;
    lbl_1_data_8E8[14].y = 0.0f;
    lbl_1_data_8E8[14].z = 191.5f;
    lbl_1_data_8E8[15].x = 0.0f;
    lbl_1_data_8E8[15].y = 0.0f;
    lbl_1_data_8E8[15].z = 368.30002f;
    lbl_1_bss_E8 = 140.0f;
}


#ifdef __MWERKS__
asm void fn_1_ADB0(M735_EVRECV *recv, M735_EVMSG *msg)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_A7B8
}

asm M735_STAGE *fn_1_ADB8(M735_EVRECV *recv, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_A66C
}
#else
void fn_1_ADB0(M735_EVRECV *recv, M735_EVMSG *msg)
{
    fn_1_A7B8((M735_STAGE *)((u8 *)recv - 0x10), msg);
}

M735_STAGE *fn_1_ADB8(M735_EVRECV *recv, s16 del)
{
    return fn_1_A66C((M735_STAGE *)((u8 *)recv - 0x10), del);
}
#endif

M735_PTMF lbl_1_data_9A8 = { 0, -1, fn_1_A7AC };
void *lbl_1_data_9B4[9] = { NULL, NULL, fn_1_A66C, fn_1_A764, NULL, NULL, fn_1_ADB8, fn_1_ADB0, fn_1_A7B8 };
/* ==== File 9 (0xADC0-0xBD54): the sixteen panels ==== */

/* The panels (0x1A8; event id 3): one model per cell that turns over between the two colors when
 * a player lands on it, keeping the teams' cell counts. */

extern void *lbl_1_data_AB0[];
extern M735_PTMF lbl_1_data_A98;
extern M735_PTMF lbl_1_data_AA4;
extern HuVecF lbl_1_data_9D8[16];

static const u8 lbl_1_rodata_790[16] = { 0, 1, 0, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 0, 1, 0 };
/* The motion time of each color. */
static const float lbl_1_rodata_7E0[2] = { 0.0f, 120.0f };
static const HuVecF lbl_1_rodata_7E8 = { 0.0f, 0.0f, 0.0f };

M735_PANELS *fn_1_ADC0(M735_PANELS *panels)
{
    HuVecF unused;
    HuVecF pos;
    s32 i;
    M735_MODEL *model;

    fn_1_20CF8(&panels->listener, 3);
    fn_1_2328C(&panels->hook);
    panels->listener.vtbl = lbl_1_data_50C;
    panels->hook.vtbl = lbl_1_data_50C + 4;
    fn_1_1C43C(&panels->recv);
    panels->listener.vtbl = lbl_1_data_AB0;
    panels->hook.vtbl = lbl_1_data_AB0 + 4;
    panels->recv.vtbl = lbl_1_data_AB0 + 8;
    unused = lbl_1_rodata_7E8;
    unused.x = 0.0f;
    unused.y = 5.0f;
    unused.z = -692.3f;
    for (i = 0; i < 16; i++) {
        pos = lbl_1_data_9D8[i];
        panels->cellPos[i].x = pos.x;
        panels->cellPos[i].y = pos.y;
        panels->cellPos[i].z = pos.z;
        panels->cellPos[i].y += 5.0f;
        panels->owner[i] = lbl_1_rodata_790[i];
        model = fn_1_172F8(sizeof(M735_MODEL));
        if (model) {
            model = fn_1_26C0C(model, 0x710011);
        }
        panels->models[i] = model;
        fn_1_27C38(panels->models[i]);
        fn_1_271D8(panels->models[i], &pos);
        Hu3DMotionShiftStartEndSet(panels->models[i]->id, lbl_1_rodata_7E0[0], lbl_1_rodata_7E0[1]);
        Hu3DMotionTimeSet(panels->models[i]->id, lbl_1_rodata_7E0[panels->owner[i]]);
        Hu3DMotionSpeedSet(panels->models[i]->id, 3.0f);
        panels->motTime[i] = Hu3DMotionTimeGet(panels->models[i]->id);
        fn_1_270B8(panels->models[i], 0x40000002);
        fn_1_2744C(panels->models[i], 1);
    }
    fn_1_1C544(&panels->recv, 0);
    fn_1_27484(&panels->hook.model, 1);
    fn_1_2744C(&panels->hook.model, 4);
    M735_SETSTATE(panels, lbl_1_data_A98);
    return panels;
}

M735_PANELS *fn_1_B10C(M735_PANELS *panels, s16 del)
{
    if (panels) {
        panels->listener.vtbl = lbl_1_data_AB0;
        panels->hook.vtbl = lbl_1_data_AB0 + 4;
        panels->recv.vtbl = lbl_1_data_AB0 + 8;
        fn_1_1C458(&panels->recv, 0);
        if (panels) {
            panels->listener.vtbl = lbl_1_data_50C;
            panels->hook.vtbl = lbl_1_data_50C + 4;
            fn_1_232E0(&panels->hook, 0);
            fn_1_20DD4(&panels->listener, 0);
        }
        if (del > 0) {
            fn_1_173F8(panels);
        }
    }
    return panels;
}

/* Each frame: runs the state and gives the board each panel's motion time. */
void fn_1_B1CC(M735_PANELS *panels)
{
    M735_BOARD *board = lbl_1_bss_14;
    s32 i;
    M735_BCELL *cell;
    float t;

    if (fn_1_171B0(&panels->state)) {
        M735_CALLPTMF1(panels->state, panels);
    }
    for (i = 0; i < 16; i++) {
        cell = &board->cells[i];
        t = Hu3DMotionTimeGet(panels->models[i]->id);
        panels->motTime[i] = t;
        cell->unk14 = t;
    }
}

/* Playing: turns the panels the players land on. */
void fn_1_B280(M735_PANELS *panels)
{
    fn_1_B2AC(panels);
}

void fn_1_B2A8(M735_PANELS *panels) { }

/* Turns over each panel a player has just landed on, and moves a cell from one team's count to
 * the other's. */
void fn_1_B2AC(M735_PANELS *panels)
{
    M735_BOARD *board = lbl_1_bss_14;
    s32 i;
    s32 j;
    M735_BSIDE *side;

    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            side = &board->sides[j];
            if (MgPlayerColAttrCheck(side->mgPlayer, 0x200) && fn_1_B464(panels, &side->pos, &panels->cellPos[i])) {
                fn_1_144E0(1, 0x608, &side->pos);
                fn_1_B78C(panels, i, panels->owner[i]);
                board->cellOwner[i] = panels->owner[i] = (panels->owner[i] + 1) % 2;
                if (side->owner == panels->owner[i]) {
                    board->score[side->owner]++;
                    board->score[(side->owner + 1) % 2]--;
                }
                else {
                    board->score[side->owner]--;
                    board->score[(side->owner + 1) % 2]++;
                }
            }
        }
    }
}

/* Whether a point is within 180 of a cell's middle. */
u8 fn_1_B464(M735_PANELS *panels, HuVecF *pos, HuVecF *cell)
{
    float dist = sqrtf(PSVECSquareDistance(pos, cell));

    if (dist >= 180.0f) {
        return FALSE;
    }
    return TRUE;
}

/* The panels' event handler: at the start, gives the board the starting colors and starts
 * playing. */
void fn_1_B624(M735_PANELS *panels, M735_EVMSG *msg)
{
    switch (msg->p1) {
        case 0:
            fn_1_B6B8(panels);
            M735_SETSTATE(panels, lbl_1_data_AA4);
            break;
        case 5:
            break;
    }
}

void fn_1_B6B8(M735_PANELS *panels)
{
    M735_BOARD *board = lbl_1_bss_14;
    s32 i;

    for (i = 0; i < 16; i++) {
        board->cellOwner[i] = panels->owner[i];
    }
}

/* Stops a panel's motion once it has played. */
void fn_1_B724(M735_PANELS *panels, s32 i)
{
    if (fn_1_283BC(panels->models[i])) {
        fn_1_270B8(panels->models[i], 0x40000002);
    }
}

/* Turns a panel over: plays its motion forward from one color, backward from the other. */
void fn_1_B78C(M735_PANELS *panels, s32 i, s32 owner)
{
    fn_1_270B8(panels->models[i], 0x40000002);
    fn_1_270F0(panels->models[i], 0x40000002);
    if (owner == 1) {
        fn_1_270B8(panels->models[i], 0x40000004);
    }
    else {
        fn_1_270F0(panels->models[i], 0x40000004);
    }
}

void fn_1_B834(M735_PANELS *panels) { }

float lbl_1_bss_F0;
float lbl_1_bss_F4;
float lbl_1_bss_F8;
float lbl_1_bss_FC;
float lbl_1_bss_100;
HuVecF lbl_1_data_9D8[16] = { { 0.0f, 0.0f, -692.3f }, { 176.7f, 0.0f, -515.5f }, { 353.5f, 0.0f, -338.7f }, { 530.3f, 0.0f, -162.0f }, { -176.7f, 0.0f, -515.5f }, { 0.0f, 0.0f, -338.7f }, { 176.7f, 0.0f, -162.0f }, { 353.5f, 0.0f, 14.7f }, { -353.5f, 0.0f, -338.7f }, { -176.7f, 0.0f, -162.0f }, { 0.0f, 0.0f, 14.7f }, { 176.7f, 0.0f, 191.5f }, { -530.3f, 0.0f, -162.0f }, { -353.5f, 0.0f, 14.7f }, { -176.7f, 0.0f, 191.5f }, { 0.0f, 0.0f, 368.30002f } };

void fn_1_B838(void)
{
    lbl_1_bss_F0 = 0.27240694f;
    lbl_1_bss_F4 = 150.0f;
    lbl_1_bss_F8 = 30.000002f;
    lbl_1_bss_FC = 100.0f;
    lbl_1_data_9D8[0].x = 0.0f;
    lbl_1_data_9D8[0].y = 0.0f;
    lbl_1_data_9D8[0].z = -692.3f;
    lbl_1_data_9D8[1].x = 176.7f;
    lbl_1_data_9D8[1].y = 0.0f;
    lbl_1_data_9D8[1].z = -515.5f;
    lbl_1_data_9D8[2].x = 353.5f;
    lbl_1_data_9D8[2].y = 0.0f;
    lbl_1_data_9D8[2].z = -338.7f;
    lbl_1_data_9D8[3].x = 530.3f;
    lbl_1_data_9D8[3].y = 0.0f;
    lbl_1_data_9D8[3].z = -162.0f;
    lbl_1_data_9D8[4].x = -176.7f;
    lbl_1_data_9D8[4].y = 0.0f;
    lbl_1_data_9D8[4].z = -515.5f;
    lbl_1_data_9D8[5].x = 0.0f;
    lbl_1_data_9D8[5].y = 0.0f;
    lbl_1_data_9D8[5].z = -338.7f;
    lbl_1_data_9D8[6].x = 176.7f;
    lbl_1_data_9D8[6].y = 0.0f;
    lbl_1_data_9D8[6].z = -162.0f;
    lbl_1_data_9D8[7].x = 353.5f;
    lbl_1_data_9D8[7].y = 0.0f;
    lbl_1_data_9D8[7].z = 14.7f;
    lbl_1_data_9D8[8].x = -353.5f;
    lbl_1_data_9D8[8].y = 0.0f;
    lbl_1_data_9D8[8].z = -338.7f;
    lbl_1_data_9D8[9].x = -176.7f;
    lbl_1_data_9D8[9].y = 0.0f;
    lbl_1_data_9D8[9].z = -162.0f;
    lbl_1_data_9D8[10].x = 0.0f;
    lbl_1_data_9D8[10].y = 0.0f;
    lbl_1_data_9D8[10].z = 14.7f;
    lbl_1_data_9D8[11].x = 176.7f;
    lbl_1_data_9D8[11].y = 0.0f;
    lbl_1_data_9D8[11].z = 191.5f;
    lbl_1_data_9D8[12].x = -530.3f;
    lbl_1_data_9D8[12].y = 0.0f;
    lbl_1_data_9D8[12].z = -162.0f;
    lbl_1_data_9D8[13].x = -353.5f;
    lbl_1_data_9D8[13].y = 0.0f;
    lbl_1_data_9D8[13].z = 14.7f;
    lbl_1_data_9D8[14].x = -176.7f;
    lbl_1_data_9D8[14].y = 0.0f;
    lbl_1_data_9D8[14].z = 191.5f;
    lbl_1_data_9D8[15].x = 0.0f;
    lbl_1_data_9D8[15].y = 0.0f;
    lbl_1_data_9D8[15].z = 368.30002f;
    lbl_1_bss_100 = 140.0f;
}


#ifdef __MWERKS__
asm void fn_1_BD34(M735_HOOKOBJ *hook, Mtx *view)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_B2A8
}

asm M735_PANELS *fn_1_BD3C(M735_HOOKOBJ *hook, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_B10C
}

asm void fn_1_BD44(M735_EVRECV *recv, M735_EVMSG *msg)
{
    nofralloc
    subi r3, r3, 0x18
    b fn_1_B624
}

asm M735_PANELS *fn_1_BD4C(M735_EVRECV *recv, s16 del)
{
    nofralloc
    subi r3, r3, 0x18
    b fn_1_B10C
}
#else
void fn_1_BD34(M735_HOOKOBJ *hook, Mtx *view)
{
    fn_1_B2A8((M735_PANELS *)((u8 *)hook - 0x10));
}

M735_PANELS *fn_1_BD3C(M735_HOOKOBJ *hook, s16 del)
{
    return fn_1_B10C((M735_PANELS *)((u8 *)hook - 0x10), del);
}

void fn_1_BD44(M735_EVRECV *recv, M735_EVMSG *msg)
{
    fn_1_B624((M735_PANELS *)((u8 *)recv - 0x18), msg);
}

M735_PANELS *fn_1_BD4C(M735_EVRECV *recv, s16 del)
{
    return fn_1_B10C((M735_PANELS *)((u8 *)recv - 0x18), del);
}
#endif

M735_PTMF lbl_1_data_A98 = { 0, -1, fn_1_B834 };
M735_PTMF lbl_1_data_AA4 = { 0, -1, fn_1_B280 };
void *lbl_1_data_AB0[14] = { NULL, NULL, fn_1_B10C, fn_1_B1CC, NULL, NULL, fn_1_BD3C, fn_1_BD34, NULL, NULL, fn_1_BD4C, fn_1_BD44, fn_1_B2A8, fn_1_B624 };
