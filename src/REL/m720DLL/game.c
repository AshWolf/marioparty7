#include "REL/m720DLL.h"
#include "REL/m720DLL_vec.h"
#include "game/mg/score.h"
#include "game/mic.h"

/* m720: an engine REL (see lib.c). The game code below is the minigame itself: crushers drop
 * on a 3x3 stage of cells, picked by a fourth player (by pad, by voice or as the computer), and
 * the other three dodge them. It was five files, split at the .ctors static inits, kept here in
 * one C file. Written from the asm, with helpers ported from m716, m732 and m779 where the code
 * is the same. */


void __construct_array(void *block, void *ctor, void *dtor, u32 size, u32 num);
void __destroy_arr(void *block, void *dtor, u32 size, u32 num);

static inline void *M720_VecData(M720_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M720_VecFree(M720_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_15080(data);
}

static inline void M720_VecInit(M720_VECTOR *vec)
{
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
}

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M720_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M720_PTMF;

#define M720_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M720_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))
#define M720_SETSTATE(obj, lbl)      \
    {                                \
        M720_PTMF next = lbl;        \
        (obj)->state = next;         \
    }
/* Virtual deleting destructor of a listener (vtable at 0x8). */
#define M720_VDEL(obj, del) ((void *(*)(void *, s16))((M720_LISTENER *)(obj))->vtbl[2])((obj), (del))
/* An absolute value written as a macro: its argument is evaluated again for the result. */
#define M720_ABS(x) ((x) < 0 ? -(x) : (x))

/* A handler that calls a member function on an object (registered with an event dispatcher). */
typedef struct M720_PTMFHANDLER_s {
    void **vtbl; /* 0x00 */
    M720_PTMF ptmf; /* 0x04 */
    void *obj; /* 0x10 */
} M720_PTMFHANDLER;

typedef struct M720_BOUND_s {
    M720_PTMF ptmf;
    void *obj;
} M720_BOUND;

/* ---- game types ---- */

typedef struct M720_INPUT_s {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float mag; /* 0x08 */
    u32 btn; /* 0x0C: pressed this frame */
    u32 btnHeld; /* 0x10 */
} M720_INPUT;

typedef struct M720_GPLAYER_s M720_GPLAYER;

typedef struct M720_CTRL_s {
    void **vtbl; /* 0x00 */
    M720_INPUT input; /* 0x04 */
    u32 pad18; /* 0x18 */
    struct M720_GPLAYER_s *player; /* 0x1C */
} M720_CTRL;

struct M720_GPLAYER_s {
    M720_LISTENER listener; /* 0x00 */
    HuVecF pos; /* 0x10 */
    HuVecF modelRot; /* 0x1C: read from the model when it is crushed */
    HuVecF rot; /* 0x28 */
    u8 alive; /* 0x34 */
    u8 done; /* 0x35 */
    u8 pad36[2];
    s32 wait; /* 0x38 */
    float speed; /* 0x3C */
    s32 turn; /* 0x40: 1 or -1 */
    s32 playerNo; /* 0x44 */
    s32 slot; /* 0x48 */
    s16 model; /* 0x4C */
    s16 charModel; /* 0x4E */
    u8 scored; /* 0x50 */
    s32 points; /* 0x54 */
    s32 motNo; /* 0x58 */
    s32 cell; /* 0x5C: the crusher that landed on it */
    struct M720_FLAG_s *flag; /* 0x60: the flattened player that flies off when it is crushed */
    MGPLAYER *actor; /* 0x64 */
    M720_CTRL *ctrl; /* 0x68 */
    M720_EVDISPATCH disp; /* 0x6C */
    M720_EVDISPATCH disp2; /* 0x74 */
    M720_PTMF state; /* 0x7C */
    M720_VECTOR mots; /* 0x88: s16 motion ids */
};

typedef struct M720_CRUSHER_s {
    M720_MOTMODEL mm; /* 0x00 */
    M720_LISTENER listener; /* 0x10: vtbl at 0x18 */
    HuVecF pos; /* 0x20 */
    HuVecF rot; /* 0x2C */
    float tpLvl; /* 0x38 */
    float speed; /* 0x3C */
    float vel; /* 0x40 */
    float rise; /* 0x44 */
    s32 no; /* 0x48: its cell */
    s32 unk4C; /* 0x4C */
    s32 phase; /* 0x50 */
    u32 motion; /* 0x54 */
    u32 pad58;
    s32 timer; /* 0x5C */
    s32 count; /* 0x60 */
    s32 frames; /* 0x64 */
    float animSpeed; /* 0x68 */
    u8 done; /* 0x6C */
    void **vtbl; /* 0x70 */
    M720_EVDISPATCH disp; /* 0x74 */
    M720_EVDISPATCH disp2; /* 0x7C */
    M720_PTMF state; /* 0x84 */
} M720_CRUSHER;

typedef struct M720_PADCTRLBASE_s {
    M720_CTRL base; /* 0x00 */
    M720_COMPAD pad; /* 0x20 */
} M720_PADCTRLBASE;

typedef struct M720_PADCTRL_s {
    M720_PADCTRLBASE base; /* 0x00 */
    s32 padNo; /* 0x44 */
} M720_PADCTRL;

typedef struct M720_COMCTRL_s {
    M720_PADCTRLBASE base; /* 0x00 */
    s32 comDif; /* 0x44 */
    HuVecF pos; /* 0x48 */
    HuVecF move; /* 0x54 */
    HuVecF goal; /* 0x60 */
    s32 goalCell; /* 0x6C */
    u8 moving; /* 0x70 */
    s32 wait; /* 0x74: how far into a crusher's fall it starts to run */
    s32 delay; /* 0x78 */
    s32 time; /* 0x7C: frames left in the game */
    M720_EVDISPATCH disp; /* 0x80 */
    M720_PTMF state; /* 0x88 */
} M720_COMCTRL;

typedef struct M720_DROPCTRL_s {
    M720_CTRL base; /* 0x00 */
    s32 wait; /* 0x20 */
    s32 level; /* 0x24 */
    s32 last; /* 0x28: -1 before the first pick */
    M720_EVDISPATCH disp; /* 0x2C */
    M720_PTMF state; /* 0x34 */
} M720_DROPCTRL;

typedef struct M720_FACTORY_s {
    M720_EVRECV base; /* 0x00 */
    M720_VECTOR anims; /* 0x04: vector<ANIMDATA *> */
    M720_VECTOR models; /* 0x10: vector<M720_MODEL *> */
} M720_FACTORY;

typedef struct M720_WORLD_s {
    u32 events; /* 0x00: owns the event broadcaster */
    M720_GOBJMAN man; /* 0x04 */
    M720_FACTORY factory; /* 0x34 */
} M720_WORLD;

typedef struct M720_GAME_s {
    M720_MGCORE core; /* 0x000 */
    M720_THREAD thread; /* 0x030 */
    u8 lastSecs; /* 0x368: set when the last seconds start */
    u8 pad369[3];
    struct M720_SHOT_s *shot; /* 0x36C */
    M720_TIMER *timer; /* 0x370 */
    M720_WORLD *world; /* 0x374 */
} M720_GAME;

typedef struct M720_BOARD_s {
    M720_LISTENER listener; /* 0x00 */
    s32 slot[3]; /* 0x10 */
    HuVecF pos[3]; /* 0x1C */
    u8 alive[3]; /* 0x40 */
    u8 done[3]; /* 0x43 */
    u8 dropperCom; /* 0x46 */
    s32 dropperNo; /* 0x48 */
    s32 dropperChar; /* 0x4C */
    u8 dropperDone; /* 0x50 */
    HuVecF crushPos[9]; /* 0x54 */
    s32 crushUnk[9]; /* 0xC0 */
    s32 crushPhase[9]; /* 0xE4: 0 up, 1 starting, 2 falling, 3 down, 4 rising, 5 fading */
    s32 crushFrames[9]; /* 0x108: frames since it started */
    M720_VECTOR players; /* 0x12C: vector<M720_GPLAYER *> */
    M720_VECTOR droppers; /* 0x138: vector<M720_DROPPER *> */
    M720_VECTOR crushers; /* 0x144: vector<M720_CRUSHER *> */
} M720_BOARD;

typedef struct M720_SHADOW_s {
    M720_LISTENER listener; /* 0x00 */
    M720_HOOKOBJ hook; /* 0x10 */
    ANIMDATA *anim; /* 0x18 */
    HuVecF pos; /* 0x1C */
    float alpha; /* 0x28 */
    float scale; /* 0x2C */
} M720_SHADOW;

typedef struct M720_WATER_s {
    M720_LISTENER listener; /* 0x00000 */
    M720_MODEL model; /* 0x00010: drawn by its hook */
    u16 pad12;
    GXTexObj tex; /* 0x00014 */
    u8 pad34[0xC];
    u8 screen[640 * 480 * 2]; /* 0x00040: RGB565 */
    ANIMDATA *anim; /* 0x96040: the warp */
    float scrollX; /* 0x96044 */
    float scrollY; /* 0x96048 */
    float unk9604C; /* 0x9604C */
    u8 pad96050[0x10];
} M720_WATER;

typedef struct M720_BOX_s {
    HuVecF min;
    HuVecF max;
} M720_BOX;

typedef struct M720_STAGECAM_s {
    M720_CAMERA cam; /* 0x00 */
    HuVecF basePos; /* 0x24 */
    HuVecF baseTarget; /* 0x30 */
    u8 pad3C[0x10];
    u8 moved; /* 0x4C */
} M720_STAGECAM;

typedef struct M720_STAGE_s {
    M720_LISTENER listener; /* 0x00 */
    M720_STAGECAM sc; /* 0x10 */
    M720_STAGECAM saved; /* 0x60 */
    M720_DEBUGCAM dbg; /* 0xB0 */
    float shake; /* 0xD8 */
    M720_PTMF state; /* 0xDC */
    M720_EVDISPATCH disp; /* 0xE8 */
} M720_STAGE;

typedef struct M720_MIC_s {
    M720_LISTENER listener; /* 0x00 */
    u32 pad10;
    s32 padNo; /* 0x14 */
    M720_EVDISPATCH disp; /* 0x18 */
    M720_PTMF state; /* 0x20 */
    M720_VECTOR contexts; /* 0x2C: s16 */
} M720_MIC;

typedef struct M720_WORDS_s {
    char str[20];
} M720_WORDS;

typedef struct M720_COLS_s {
    M720_LISTENER listener; /* 0x00 */
    M720_MODEL *cols[9]; /* 0x10 */
    M720_MODEL *floor; /* 0x34 */
} M720_COLS;

typedef struct M720_SIGN_s {
    M720_LISTENER listener; /* 0x00 */
    M720_MOTMODEL mm; /* 0x10 */
    HuVecF pos; /* 0x20 */
    s32 timer; /* 0x2C */
    s32 unk30; /* 0x30 */
    M720_EVDISPATCH disp; /* 0x34 */
    M720_EVDISPATCH disp2; /* 0x3C */
} M720_SIGN;

typedef struct M720_RIPPLE_s {
    M720_MOTMODEL mm; /* 0x00 */
    HuVecF pos; /* 0x10 */
    u8 active; /* 0x1C */
    s32 unk20; /* 0x20 */
} M720_RIPPLE;

typedef struct M720_RIPPLES_s {
    M720_LISTENER listener; /* 0x00 */
    s32 wait; /* 0x10 */
    M720_RIPPLE *ripples[10]; /* 0x14 */
} M720_RIPPLES;

typedef struct M720_DEBRIS_s {
    M720_MODEL model; /* 0x00 */
    u16 pad2;
    HuVecF pos; /* 0x04 */
    HuVecF rot; /* 0x10 */
    HuVecF scale; /* 0x1C */
    float vel; /* 0x28 */
    s32 wait; /* 0x2C */
    u8 active; /* 0x30 */
} M720_DEBRIS;

typedef struct M720_DEBRISSET_s {
    M720_LISTENER listener; /* 0x00 */
    M720_DEBRIS *pieces[5]; /* 0x10 */
    M720_EVDISPATCH disp; /* 0x24 */
} M720_DEBRISSET;

typedef struct M720_FLAG_s {
    M720_LISTENER listener; /* 0x00 */
    M720_HOOKOBJ hook; /* 0x10 */
    ANIMDATA *anim; /* 0x18 */
    HuVecF pos; /* 0x1C */
    HuVecF rot; /* 0x28 */
    HuVecF vel; /* 0x34 */
    HuVecF verts[18][18]; /* 0x40 */
    float w; /* 0xF70 */
    float unkF74; /* 0xF74 */
    float h; /* 0xF78 */
    u8 active; /* 0xF7C */
    u8 padF7D[3];
    s32 delay; /* 0xF80 */
    float speed; /* 0xF84 */
    float bob; /* 0xF88 */
    float bobAng; /* 0xF8C */
    s32 waveDelay; /* 0xF90 */
    float waveAmp; /* 0xF94 */
    float wavePhase; /* 0xF98 */
    s32 se; /* 0xF9C */
} M720_FLAG;

typedef struct M720_DROPPER_s {
    M720_LISTENER listener; /* 0x00 */
    M720_PLAYER player; /* 0x10 */
    s32 playerNo; /* 0x28 */
    s32 slot; /* 0x2C */
    s32 model; /* 0x30 */
    s32 charNo; /* 0x34 */
    u32 motion; /* 0x38 */
    HuVecF pos; /* 0x3C */
    float rotY; /* 0x48 */
    u8 dropped; /* 0x4C */
    s32 count; /* 0x50: frames before the first pattern */
    s32 com; /* 0x54 */
    u8 done; /* 0x58 */
    M720_CTRL *ctrl; /* 0x5C */
    M720_EVDISPATCH disp; /* 0x60 */
    M720_EVDISPATCH disp2; /* 0x68 */
    M720_PTMF state; /* 0x70 */
} M720_DROPPER;

typedef struct M720_FIGURE_s {
    M720_MOTMODEL mm; /* 0x00 */
    M720_LISTENER listener; /* 0x10: vtbl at 0x18 */
    HuVecF pos; /* 0x20 */
    HuVecF rot; /* 0x2C */
    s32 no; /* 0x38 */
    u32 motion; /* 0x3C */
    void **vtbl; /* 0x40 */
    M720_EVDISPATCH disp; /* 0x44 */
    M720_PTMF state; /* 0x4C */
} M720_FIGURE;

typedef struct M720_SHOT_s {
    M720_MODEL *models[2]; /* 0x00 */
} M720_SHOT;

typedef struct M720_PIVOT_s {
    u8 op;
    s32 *pivot;
} M720_PIVOT;

/* ---- prototypes ---- */
M720_CTRL *fn_1_0(M720_GPLAYER *player, s32 playerNo);
M720_GPLAYER *fn_1_C8(M720_GPLAYER *player, s32 slot, s32 playerNo);
M720_VECTOR *fn_1_7F0(M720_VECTOR *vec, s16 del);
M720_VECTOR *fn_1_884(M720_VECTOR *vec, s16 del);
M720_GPLAYER *fn_1_910(M720_GPLAYER *player, s16 del);
BOOL fn_1_A4C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_A68(M720_GPLAYER *player);
void fn_1_A80(M720_GPLAYER *player, u32 motNo, u8 loop, float shift);
void fn_1_B2C(M720_GPLAYER *player, u32 dataNum);
void fn_1_BA0(M720_GPLAYER *player);
void fn_1_D80(M720_GPLAYER *player);
void fn_1_DE8(M720_GPLAYER *player);
void fn_1_DEC(M720_GPLAYER *player);
void fn_1_EDC(M720_GPLAYER *player);
void fn_1_1174(M720_GPLAYER *player);
void fn_1_1264(M720_GPLAYER *player);
void fn_1_1448(M720_GPLAYER *player);
void fn_1_17A4(M720_GPLAYER *player);
void fn_1_1914(M720_GPLAYER *player, M720_EVMSG *msg);
void fn_1_1958(M720_GPLAYER *player);
void fn_1_19C4(M720_GPLAYER *player);
void fn_1_1A3C(M720_GPLAYER *player, M720_EVMSG *msg);
void fn_1_1AF4(M720_GPLAYER *player);
u8 fn_1_1BC8(M720_GPLAYER *player, HuVecF *pos);
void fn_1_1D54(HuVecF *out, float *angle);
M720_VECTOR *fn_1_1EDC(M720_VECTOR *vec, s16 del);
s16 *fn_1_1F60(M720_VECTOR *vec, u32 i);
M720_PTMFHANDLER *fn_1_2388(M720_PTMFHANDLER *handler, s16 del);
void **fn_1_23F4(void **owner, s16 del);
void **fn_1_2470(void **owner, s16 del);
void fn_1_24EC(M720_EVDISPATCH *disp, M720_BOUND *bound, s32 key);
M720_PTMFHANDLER *fn_1_259C(M720_PTMFHANDLER *handler, s16 del);
void fn_1_25F4(M720_PTMFHANDLER *handler, M720_EVMSG *msg);
void fn_1_2640(void);
M720_CRUSHER *fn_1_26DC(M720_CRUSHER *crusher, u32 dataNum, s32 no, ANIMDATA *anim);
M720_CRUSHER *fn_1_2CC8(M720_CRUSHER *crusher, s16 del);
void fn_1_2D60(M720_CRUSHER *crusher, u32 motion, u8 loop, float shift);
void fn_1_2DF0(M720_CRUSHER *crusher);
void fn_1_2E44(M720_CRUSHER *crusher);
void fn_1_2E48(M720_CRUSHER *crusher);
void fn_1_2E4C(M720_CRUSHER *crusher);
void fn_1_32B4(M720_CRUSHER *crusher);
void fn_1_32B8(M720_CRUSHER *crusher, M720_EVMSG *msg);
void fn_1_32FC(M720_CRUSHER *crusher);
void fn_1_3308(M720_CRUSHER *crusher);
void fn_1_338C(M720_CRUSHER *crusher, M720_EVMSG *msg);
void fn_1_351C(M720_EVDISPATCH *disp, M720_BOUND *bound, s32 key);
M720_PTMFHANDLER *fn_1_35CC(M720_PTMFHANDLER *handler, s16 del);
void fn_1_3638(M720_PTMFHANDLER *handler, M720_EVMSG *msg);
void fn_1_3684(M720_LISTENER *listener);
M720_CRUSHER *fn_1_368C(M720_LISTENER *listener, s16 del);
M720_CTRL *fn_1_3694(M720_CTRL *ctrl, M720_GPLAYER *player);
M720_CTRL *fn_1_36A8(M720_CTRL *ctrl, s16 del);
void fn_1_3700(M720_CTRL *ctrl);
M720_PADCTRLBASE *fn_1_3778(M720_PADCTRLBASE *ctrl, M720_GPLAYER *player);
M720_PADCTRLBASE *fn_1_37D4(M720_PADCTRLBASE *ctrl, s16 del);
void fn_1_3838(M720_CTRL *ctrl);
M720_CTRL *fn_1_38B0(M720_CTRL *ctrl, void *owner);
void fn_1_38D0(M720_CTRL *ctrl, M720_INPUT *input);
M720_PADCTRL *fn_1_3B68(M720_PADCTRL *ctrl, M720_GPLAYER *player);
void fn_1_3C04(M720_PADCTRL *ctrl, M720_INPUT *input);
M720_COMCTRL *fn_1_3E68(M720_COMCTRL *com, M720_GPLAYER *player, s32 comDif);
M720_COMCTRL *fn_1_416C(M720_COMCTRL *com, s16 del);
void fn_1_41F0(M720_COMCTRL *com, M720_INPUT *input);
void fn_1_4290(M720_COMCTRL *com);
void fn_1_4294(M720_COMCTRL *com);
void fn_1_447C(M720_COMCTRL *com);
u8 fn_1_470C(M720_COMCTRL *com);
void fn_1_4838(M720_COMCTRL *com);
void fn_1_4BEC(M720_COMCTRL *com);
void fn_1_4C14(M720_COMCTRL *com);
void fn_1_4EE0(M720_COMCTRL *com, M720_EVMSG *msg);
void fn_1_4F24(M720_COMCTRL *com, M720_EVMSG *msg);
s32 fn_1_4F68(HuVecF *pos);
M720_DROPCTRL *fn_1_504C(M720_DROPCTRL *ctrl, void *owner, s32 level);
M720_DROPCTRL *fn_1_521C(M720_DROPCTRL *ctrl, s16 del);
void fn_1_5294(M720_DROPCTRL *ctrl, M720_INPUT *input);
void fn_1_52E4(M720_DROPCTRL *ctrl);
void fn_1_52E8(M720_DROPCTRL *ctrl);
void fn_1_54B0(M720_DROPCTRL *ctrl);
void fn_1_55A0(M720_DROPCTRL *ctrl, M720_EVMSG *msg);
void fn_1_55E4(M720_CTRL *ctrl);
M720_PADCTRL *fn_1_55E8(M720_PADCTRL *ctrl, s16 del);
M720_CTRL *fn_1_5660(M720_CTRL *ctrl, s16 del);
void fn_1_56CC(M720_EVDISPATCH *disp, M720_BOUND *bound, s32 key);
void fn_1_577C(M720_EVDISPATCH *disp, M720_BOUND *bound, s32 key);
M720_PTMFHANDLER *fn_1_582C(M720_PTMFHANDLER *handler, s16 del);
M720_PTMFHANDLER *fn_1_5898(M720_PTMFHANDLER *handler, s16 del);
void fn_1_5904(M720_PTMFHANDLER *handler, M720_EVMSG *msg);
void fn_1_5950(M720_PTMFHANDLER *handler, M720_EVMSG *msg);
ANIMDATA *fn_1_599C(u32 dataNum);
M720_FACTORY *fn_1_59E8(M720_FACTORY *factory);
M720_VECTOR *fn_1_5B98(M720_VECTOR *vec, s16 del);
M720_VECTOR *fn_1_5C2C(M720_VECTOR *vec, s16 del);
M720_VECTOR *fn_1_5CB8(M720_VECTOR *vec, s16 del);
M720_VECTOR *fn_1_5D4C(M720_VECTOR *vec, s16 del);
M720_FACTORY *fn_1_5DD8(M720_FACTORY *factory, s16 del);
void fn_1_5F64(M720_FACTORY *factory);
void fn_1_6240(M720_FACTORY *factory);
void fn_1_62FC(M720_FACTORY *factory);
void fn_1_63EC(M720_FACTORY *factory);
void fn_1_63F0(M720_FACTORY *factory);
void fn_1_63F4(M720_FACTORY *factory, M720_EVMSG *msg);
void fn_1_646C(M720_FACTORY *factory, M720_EVMSG *msg);
void fn_1_6470(M720_FACTORY *factory, M720_EVMSG *msg);
M720_VECTOR *fn_1_6474(M720_VECTOR *vec, s16 del);
void *fn_1_68B0(void *obj, s16 del);
void fn_1_690C(M720_VECTOR *vec);
M720_GAME *fn_1_69A8(M720_GAME *game);
M720_GAME *fn_1_6AF4(M720_GAME *game, s16 del);
void fn_1_6BF0(M720_GAME *game);
void fn_1_6D18(M720_GAME *game);
void fn_1_6D54(M720_GAME *game);
u8 fn_1_6FA0(M720_GAME *game);
u8 fn_1_7100(M720_GAME *game);
s32 fn_1_7170(M720_GAME *game);
void fn_1_71E0(M720_GAME *game);
M720_WORLD **fn_1_71E4(M720_WORLD **owner, s16 del);
M720_TIMER **fn_1_7270(M720_TIMER **owner, s16 del);
struct M720_SHOT_s **fn_1_72C8(struct M720_SHOT_s **owner, s16 del);
void fn_1_7320(void);
void fn_1_73A0(M720_THREAD *thread);
M720_GAME *fn_1_73A8(M720_THREAD *thread, s16 del);
M720_BOARD *fn_1_73B0(M720_BOARD *board);
M720_VECTOR *fn_1_7490(M720_VECTOR *vec, s16 del);
M720_VECTOR *fn_1_7524(M720_VECTOR *vec, s16 del);
M720_VECTOR *fn_1_75B0(M720_VECTOR *vec, s16 del);
M720_VECTOR *fn_1_7644(M720_VECTOR *vec, s16 del);
M720_VECTOR *fn_1_76D0(M720_VECTOR *vec, s16 del);
M720_VECTOR *fn_1_7764(M720_VECTOR *vec, s16 del);
M720_BOARD *fn_1_77F0(M720_BOARD *board, s16 del);
void fn_1_7944(M720_BOARD *board);
void fn_1_7984(M720_BOARD *board);
M720_VECTOR *fn_1_7AF4(M720_VECTOR *vec, s16 del);
M720_VECTOR *fn_1_7B88(M720_VECTOR *vec, s16 del);
void fn_1_7C14(M720_BOARD *board);
void fn_1_7D2C(M720_BOARD *board);
void fn_1_7EB8(M720_BOARD *board);
void fn_1_7FCC(M720_BOARD *board);
void fn_1_807C(M720_BOARD *board);
M720_GPLAYER *fn_1_81A8(M720_BOARD *board, s32 i);
M720_GPLAYER **fn_1_8208(M720_VECTOR *vec, u32 i);
void *fn_1_8280(void *obj, s16 del);
M720_SHADOW *fn_1_82DC(M720_SHADOW *shadow, ANIMDATA *anim, HuVecF *pos);
M720_SHADOW *fn_1_83EC(M720_SHADOW *shadow, s16 del);
void fn_1_8490(M720_SHADOW *shadow);
void fn_1_8494(M720_SHADOW *shadow, Mtx *view);
void fn_1_88C4(M720_SHADOW *shadow, HuVecF *pos);
M720_SHADOW *fn_1_8954(M720_HOOKOBJ *hook, s16 del);
void fn_1_895C(M720_HOOKOBJ *hook, Mtx *view);
M720_SHADOW *fn_1_8964(M720_HOOKOBJ *hook, s16 del);
M720_SHADOW *fn_1_896C(M720_SHADOW *shadow, s16 del);
M720_WATER *fn_1_89EC(M720_WATER *water, ANIMDATA *anim);
M720_MODEL *fn_1_8B08(M720_MODEL *model, s16 del);
M720_WATER *fn_1_8B68(M720_WATER *water, s16 del);
void fn_1_8BF0(M720_WATER *water);
void fn_1_8C48(M720_WATER *water);
void fn_1_8CD0(HU3D_MODEL *model, Mtx *mtx);
void fn_1_8D08(M720_WATER *water, Mtx *view);
M720_WATER *fn_1_9334(M720_WATER *water, ANIMDATA *anim);
M720_WATER *fn_1_9474(M720_WATER *water, s16 del);
void fn_1_94FC(M720_WATER *water);
void fn_1_9554(M720_WATER *water);
void fn_1_95DC(HU3D_MODEL *model, Mtx *mtx);
void fn_1_9614(M720_WATER *water, Mtx *view);
void ObjectSetup(void);
void fn_1_9C98(void);
M720_STAGE *fn_1_9D18(M720_STAGE *stage);
void fn_1_A010(M720_STAGE *stage);
void fn_1_A064(void *obj);
void fn_1_A068(M720_STAGE *stage);
void fn_1_A06C(M720_STAGE *stage);
HuVecF fn_1_A2A8(M720_STAGE *stage);
void fn_1_A2C4(M720_STAGE *stage, float rate);
void fn_1_A39C(M720_STAGE *stage, M720_EVMSG *msg);
M720_STAGE *fn_1_A3F0(M720_STAGE *stage, s16 del);
void *fn_1_A478(void *obj, s16 del);
void fn_1_A4D4(M720_EVDISPATCH *disp, M720_BOUND *bound, s32 key);
void fn_1_A584(M720_PTMFHANDLER *handler, M720_EVMSG *msg);
M720_PTMFHANDLER *fn_1_A5D0(M720_PTMFHANDLER *handler, s16 del);
M720_MIC *fn_1_A63C(M720_MIC *mic);
M720_MIC *fn_1_A978(M720_MIC *mic, s16 del);
void fn_1_AA60(HUMC_RESPONSE *resp);
void fn_1_AB60(M720_MIC *mic);
void fn_1_ABA8(M720_MIC *mic);
void fn_1_ABAC(void *obj);
void fn_1_ABB0(M720_MIC *mic);
void fn_1_AC24(M720_MIC *mic, M720_EVMSG *msg);
M720_PTMFHANDLER *fn_1_AC4C(M720_PTMFHANDLER *handler, s16 del);
void *fn_1_ACB8(void *obj, s16 del);
void fn_1_AD14(M720_EVDISPATCH *disp, M720_BOUND *bound, s32 key);
void fn_1_ADC4(M720_PTMFHANDLER *handler, M720_EVMSG *msg);
M720_COLS *fn_1_AE10(M720_COLS *cols);
M720_COLS *fn_1_B0A4(M720_COLS *cols, s16 del);
void fn_1_B174(M720_COLS *cols);
M720_SIGN *fn_1_B208(M720_SIGN *sign, u32 dataNum);
M720_SIGN *fn_1_B3F4(M720_SIGN *sign, s16 del);
void fn_1_B47C(M720_SIGN *sign);
void fn_1_B4C8(M720_SIGN *sign);
void fn_1_B560(M720_SIGN *sign);
M720_RIPPLE *fn_1_B5FC(M720_RIPPLE *ripple, u32 dataNum);
M720_RIPPLE *fn_1_B6A0(M720_RIPPLE *ripple, s16 del);
void fn_1_B6F8(M720_RIPPLE *ripple);
void fn_1_B770(M720_RIPPLE *ripple, HuVecF *pos);
M720_RIPPLES *fn_1_B81C(M720_RIPPLES *ripples);
M720_RIPPLES *fn_1_B9D8(M720_RIPPLES *ripples, s16 del);
void fn_1_BA6C(M720_RIPPLES *ripples);
M720_DEBRIS *fn_1_BCDC(M720_DEBRIS *debris, u32 dataNum);
M720_MODEL *fn_1_BDE0(M720_MODEL *model, s16 del);
void fn_1_BE48(M720_DEBRIS *debris);
void fn_1_BF54(M720_DEBRIS *debris, HuVecF *pos, HuVecF *rot, HuVecF *scale, s32 wait);
M720_DEBRISSET *fn_1_C048(M720_DEBRISSET *set);
M720_DEBRISSET *fn_1_C2C0(M720_DEBRISSET *set, s16 del);
void fn_1_C360(M720_DEBRISSET *set);
void fn_1_C4A8(M720_DEBRISSET *set);
M720_MODEL **fn_1_C6C8(M720_MODEL **slot, s16 del);
void fn_1_C744(M720_MODEL **slot);
M720_RIPPLE **fn_1_C750(M720_RIPPLE **slot, s16 del);
void fn_1_C7C4(M720_RIPPLE **slot);
M720_DEBRIS **fn_1_C7F0(M720_DEBRIS **slot, s16 del);
void fn_1_C874(M720_DEBRIS **slot);
void fn_1_C8A0(void **slot, void *obj);
void fn_1_C8A8(void **slot, void *obj);
void *fn_1_C8B0(void *obj, s16 del);
void *fn_1_C90C(void *obj, s16 del);
void *fn_1_C968(void *obj, s16 del);
void fn_1_C9C4(M720_EVDISPATCH *disp, M720_BOUND *bound, s32 key);
void fn_1_CA74(M720_EVDISPATCH *disp, M720_BOUND *bound, s32 key);
M720_PTMFHANDLER *fn_1_CB24(M720_PTMFHANDLER *handler, s16 del);
M720_PTMFHANDLER *fn_1_CB90(M720_PTMFHANDLER *handler, s16 del);
void fn_1_CBFC(M720_PTMFHANDLER *handler, M720_EVMSG *msg);
void fn_1_CC48(M720_PTMFHANDLER *handler, M720_EVMSG *msg);
M720_FLAG *fn_1_CC94(M720_FLAG *flag, s32 charNo);
M720_FLAG *fn_1_CF28(M720_FLAG *flag, s16 del);
void fn_1_CFE0(M720_FLAG *flag);
void fn_1_D174(M720_FLAG *flag, Mtx *view);
void fn_1_D408(M720_FLAG *flag);
void fn_1_D52C(M720_FLAG *flag);
void fn_1_D6C4(M720_FLAG *flag);
void fn_1_DABC(M720_FLAG *flag, HuVecF pos, HuVecF rot);
void fn_1_DBD8(M720_HOOKOBJ *hook, Mtx *view);
M720_FLAG *fn_1_DBE0(M720_HOOKOBJ *hook, s16 del);
M720_CTRL *fn_1_DBE8(M720_DROPPER *dropper, s32 playerNo);
M720_DROPPER *fn_1_DCB8(M720_DROPPER *dropper, s32 slot, s32 playerNo);
M720_DROPPER *fn_1_E270(M720_DROPPER *dropper, s16 del);
void fn_1_E334(M720_DROPPER *dropper, u32 dataNum, u8 loop, float shift);
void fn_1_E3C4(M720_DROPPER *dropper);
void fn_1_E424(M720_DROPPER *dropper);
void fn_1_E428(M720_DROPPER *dropper);
void fn_1_E60C(M720_DROPPER *dropper);
void fn_1_E6BC(M720_DROPPER *dropper);
void fn_1_E78C(M720_DROPPER *dropper);
void fn_1_E8C4(M720_DROPPER *dropper);
void fn_1_E970(M720_DROPPER *dropper, M720_EVMSG *msg);
void fn_1_E9B4(M720_DROPPER *dropper, M720_EVMSG *msg);
void fn_1_E9F8(M720_DROPPER *dropper, M720_EVMSG *msg);
void fn_1_EAE0(M720_DROPPER *dropper);
float fn_1_EB94(HuVecF *dir);
u8 fn_1_EBEC(float *angle, float *target, float *speed);
void **fn_1_EF38(void **owner, s16 del);
void fn_1_EFB4(M720_EVDISPATCH *disp, M720_BOUND *bound, s32 key);
M720_PTMFHANDLER *fn_1_F064(M720_PTMFHANDLER *handler, s16 del);
void fn_1_F0D0(M720_PTMFHANDLER *handler, M720_EVMSG *msg);
void fn_1_F11C(void);
M720_FIGURE *fn_1_F19C(M720_FIGURE *figure, u32 dataNum, s32 no);
M720_FIGURE *fn_1_F4D0(M720_FIGURE *figure, s16 del);
void fn_1_F55C(M720_FIGURE *figure, u32 motion, u8 loop, float shift);
void fn_1_F5EC(M720_FIGURE *figure);
void fn_1_F634(M720_FIGURE *figure);
void fn_1_F638(M720_FIGURE *figure);
void fn_1_F6DC(M720_FIGURE *figure);
void fn_1_F708(M720_FIGURE *figure);
void fn_1_F70C(M720_FIGURE *figure);
M720_SHOT *fn_1_F710(M720_SHOT *shot);
M720_SHOT *fn_1_F89C(M720_SHOT *shot, s16 del);
float fn_1_F918(M720_SHOT *shot, s32 i);
u8 fn_1_F974(M720_SHOT *shot, HuVecF *pos, HuVecF *rot, s32 i);
void fn_1_FA7C(void **slot, void *obj);
void *fn_1_FA84(void *obj, s16 del);
void fn_1_FAE0(M720_EVDISPATCH *disp, M720_BOUND *bound, s32 key);
M720_PTMFHANDLER *fn_1_FB90(M720_PTMFHANDLER *handler, s16 del);
void fn_1_FBFC(M720_PTMFHANDLER *handler, M720_EVMSG *msg);
void fn_1_FC48(M720_LISTENER *listener);
M720_FIGURE *fn_1_FC50(M720_LISTENER *listener, s16 del);
void fn_1_FC58(s32 *order, s32 num);
void fn_1_FD0C(s32 *out);
void fn_1_FDE8(s32 *out);
void fn_1_FEC4(s32 *out);
void fn_1_FFA0(s32 *order);
void fn_1_1005C(s32 *first, s32 *last);
void fn_1_102C0(s32 *a, s32 *b, s32 *c);
s32 *fn_1_103B0(s32 *first, s32 *last, M720_PIVOT *pred);
s32 *fn_1_106DC(s32 *first, s32 *last, M720_PIVOT *pred);
void fn_1_10AC4(s32 *first, s32 *last);
/* ---- part 1: the players (0-2680) ---- */

extern M720_BOARD *lbl_1_bss_14;
extern struct M720_STAGE_s *lbl_1_bss_10;
extern struct M720_SHOT_s *lbl_1_bss_28;

/* What a controller reads each frame. */

struct M720_GPLAYER_s;

/* A controller (vtable at 0x0): fills input each frame. */

/* Virtual deleting destructor of an object whose vtable is its first word. */
#define M720_VDEL0(obj, del) ((void *(*)(void *, s16))(*(void ***)(obj))[2])((obj), (del))

struct M720_FLAG_s;

/* A player (0x94; event id 3, vtbl lbl_1_data_E8 at 0x8). */


static inline s16 *M720_VecEnd16(M720_VECTOR *vec)
{
    return (s16 *)vec->data + vec->size;
}

/* Binds a member function to an object and registers it for an event key. */
static inline void M720_Bind(M720_EVDISPATCH *disp, M720_PTMF ptmf, void *obj, s32 key)
{
    M720_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_24EC(disp, &bound, key);
}

/* Changes the player's motion unless it is already playing. */
static inline void M720_PlayerMot(M720_GPLAYER *player, u32 motNo, u8 loop, float shift)
{
    if (player->motNo != motNo) {
        s16 motId = *fn_1_1F60(&player->mots, motNo);
        CharModelAttrSet(player->charModel, 0x40000002);
        CharMotionShiftSet(player->charModel, motId, 0.0f, shift, loop ? 0x40000001 : 0);
        player->motNo = motNo;
    }
}

static inline void M720_PlayerMotAdd(M720_GPLAYER *player, u32 dataNum)
{
    s16 motId = CharMotionCreate(player->charModel, dataNum);
    fn_1_1FD8(&player->mots, M720_VecEnd16(&player->mots), 1, &motId);
}

static inline M720_CTRL *M720_CtrlCreate(M720_GPLAYER *player, s32 playerNo)
{
    if (GwPlayerConf[playerNo].type != 0) {
        M720_COMCTRL *com = fn_1_14F80(sizeof(M720_COMCTRL));
        if (com) {
            com = fn_1_3E68(com, player, GwPlayerConf[playerNo].comDif);
        }
        return (M720_CTRL *)com;
    }
    else {
        M720_PADCTRL *pad = fn_1_14F80(sizeof(M720_PADCTRL));
        if (pad) {
            pad = fn_1_3B68(pad, player);
        }
        return (M720_CTRL *)pad;
    }
}

/* Out of the game: it fell or sank. */
static inline void M720_PlayerOut(M720_GPLAYER *player)
{
    player->alive = 0;
    player->done = 1;
    MgPlayerVibrateKill(player->actor);
    omVibrate(player->playerNo, 45, 20, 0);
    MgPlayerDespawn(player->actor);
}

M720_CTRL *fn_1_0(M720_GPLAYER *player, s32 playerNo)
{
    return M720_CtrlCreate(player, playerNo);
}

extern M720_PTMF lbl_1_data_0;
extern M720_PTMF lbl_1_data_C;
extern M720_PTMF lbl_1_data_18;
extern M720_PTMF lbl_1_data_24;
extern M720_PTMF lbl_1_data_30;
extern M720_PTMF lbl_1_data_3C;
extern void *lbl_1_data_E8[];

static const HuVecF lbl_1_rodata_A0[4] = {
    { 0.0f, 0.0f, 0.0f },
    { -350.0f, 0.0f, 350.0f },
    { 0.0f, 0.0f, 0.0f },
    { 350.0f, 0.0f, 350.0f },
};

M720_GPLAYER *fn_1_C8(M720_GPLAYER *player, s32 slot, s32 playerNo)
{
    MGACTOR_PARAM param;
    M720_CTRL *ctrl;
    struct M720_FLAG_s *flag;

    fn_1_1FE90(&player->listener, 3);
    player->listener.vtbl = lbl_1_data_E8;
    player->alive = 1;
    player->done = 0;
    player->wait = 30;
    player->speed = 6.6666665f;
    player->playerNo = playerNo;
    player->slot = slot;
    player->scored = 0;
    player->points = 0;
    player->motNo = -1;
    player->cell = 0;
    player->flag = NULL;
    player->ctrl = NULL;
    fn_1_1F1C0(&player->disp, 0);
    fn_1_1F1C0(&player->disp2, 1);
    M720_VecInit(&player->mots);
    M720_Bind(&player->disp, lbl_1_data_0, player, 0);
    M720_Bind(&player->disp, lbl_1_data_C, player, 1);
    M720_Bind(&player->disp, lbl_1_data_18, player, 3);
    M720_Bind(&player->disp, lbl_1_data_24, player, 4);
    M720_Bind(&player->disp2, lbl_1_data_30, player, 1);
    player->pos.x = 0.0f;
    player->pos.y = 0.0f;
    player->pos.z = 0.0f;
    player->pos = lbl_1_rodata_A0[player->slot];
    player->modelRot.x = 0.0f;
    player->modelRot.y = 0.0f;
    player->modelRot.z = 0.0f;
    player->rot.x = 0.0f;
    player->rot.y = 0.0f;
    player->rot.z = 0.0f;
    if (fn_1_286DC() % 2 == 0) {
        player->turn = 1;
    }
    else {
        player->turn = -1;
    }
    ctrl = M720_CtrlCreate(player, playerNo);
    if (player->ctrl != ctrl) {
        M720_CTRL *old = player->ctrl;
        if (old) {
            M720_VDEL0(old, 1);
        }
        player->ctrl = ctrl;
    }
    param.height = 150.0f;
    param.radius = 60.000004f;
    param.param = slot;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = (COL_NARROW_HOOK)fn_1_A4C;
    param.correctHook = NULL;
    player->actor = MgPlayerCreate(playerNo, &param, 2, 1, 0x23, NULL);
    player->model = player->actor->actor->mdlId;
    player->charModel = player->actor->charNo;
    Hu3DModelShadowSet(player->model);
    CharEffectLayerSet(4);
    Hu3DModelLayerSet(player->model, 4);
    fn_1_BA0(player);
    Hu3DModelPosSetV(player->model, &player->pos);
    MgActorPosSet(player->actor->actor, &player->pos);
    MgPlayerVibrateCreate(player->actor);
    flag = fn_1_14F80(0xFA0);
    if (flag) {
        flag = fn_1_CC94(flag, player->charModel);
    }
    if (player->flag != flag) {
        struct M720_FLAG_s *old = player->flag;
        if (old) {
            M720_VDEL(old, 1);
        }
        player->flag = flag;
    }
    MgPlayerAttrSet(player->actor, 1);
    M720_SETSTATE(player, lbl_1_data_3C);
    return player;
}

M720_VECTOR *fn_1_7F0(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_15080(vec->data);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

M720_VECTOR *fn_1_884(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_15080(vec->data);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

M720_GPLAYER *fn_1_910(M720_GPLAYER *player, s16 del)
{
    if (player) {
        player->listener.vtbl = lbl_1_data_E8;
        MgPlayerColDisable(player->actor->actor);
        if (&player->mots && &player->mots && &player->mots && M720_VecData(&player->mots)) {
            M720_VecFree(&player->mots);
        }
        fn_1_1F254(&player->disp2, -1);
        fn_1_1F254(&player->disp, -1);
        if (&player->ctrl) {
            M720_CTRL *ctrl = player->ctrl;
            if (ctrl) {
                M720_VDEL0(ctrl, 1);
            }
        }
        if (&player->flag) {
            struct M720_FLAG_s *flag = player->flag;
            if (flag) {
                M720_VDEL(flag, 1);
            }
        }
        fn_1_1FF6C(&player->listener, 0);
        if (del > 0) {
            fn_1_15080(player);
        }
    }
    return player;
}

/* The actor's narrow-phase hook: nothing it touches counts, whatever it is. */
BOOL fn_1_A4C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    if (b->type != 0) {
        return FALSE;
    }
    else {
        return FALSE;
    }
}

void fn_1_A68(M720_GPLAYER *player)
{
    player->scored = 1;
    player->points++;
}

void fn_1_A80(M720_GPLAYER *player, u32 motNo, u8 loop, float shift)
{
    M720_PlayerMot(player, motNo, loop, shift);
}

void fn_1_B2C(M720_GPLAYER *player, u32 dataNum)
{
    M720_PlayerMotAdd(player, dataNum);
}

void fn_1_BA0(M720_GPLAYER *player)
{
    player->mots.size = 0;
    M720_PlayerMotAdd(player, 0xB00000);
    M720_PlayerMotAdd(player, 0xB00001);
    M720_PlayerMotAdd(player, 0xB00018);
    M720_PlayerMotAdd(player, 0xB00013);
    M720_PlayerMotAdd(player, 0xB00021);
    M720_PlayerMotAdd(player, 0xB0001F);
    M720_PlayerMotAdd(player, 0xAA0031);
    CharMotionDataClose(player->charModel);
}

void fn_1_D80(M720_GPLAYER *player)
{
    fn_1_3838(player->ctrl);
    if (fn_1_14E38(&player->state)) {
        M720_CALLPTMF1(player->state, player);
    }
}

void fn_1_DE8(M720_GPLAYER *player) { }

extern M720_PTMF lbl_1_data_48;

/* Waiting for the start: plays the end of its jump-in, then idles. */
void fn_1_DEC(M720_GPLAYER *player)
{
    if (player->motNo == 2 && CharMotionEndCheck(player->charModel)) {
        M720_PlayerMot(player, 0, 1, 8.0f);
        M720_SETSTATE(player, lbl_1_data_48);
    }
}

extern M720_PTMF lbl_1_data_54;
extern M720_PTMF lbl_1_data_60;

/* Playing: out if it falls off, or if a crusher lands on it. */
void fn_1_EDC(M720_GPLAYER *player)
{
    HuVecF pos;
    float rotY;

    MgActorPosGet(player->actor->actor, &pos);
    MgActorRotYGet(player->actor->actor, &rotY);
    if (pos.y <= -500.0f) {
        M720_PlayerOut(player);
        Hu3DModelAttrReset(player->model, 1);
        M720_PlayerMot(player, 3, 1, 8.0f);
        M720_SETSTATE(player, lbl_1_data_54);
    }
    else if (fn_1_1BC8(player, &pos)) {
        M720_PlayerOut(player);
        M720_PlayerMot(player, 4, 0, 0.0f);
        Hu3DMotionShiftSpeedSet(player->model, 7.0f);
        Hu3DModelAttrReset(player->model, 1);
        M720_SETSTATE(player, lbl_1_data_60);
    }
    player->pos = pos;
    player->rot.y = rotY;
    MgActorPosSetRaw(player->actor->actor, &pos);
    MgActorRotYSet(player->actor->actor, rotY);
}

extern M720_PTMF lbl_1_data_6C;

/* Fell off: flies up out of view. */
void fn_1_1174(M720_GPLAYER *player)
{
    HuVecF pos;

    Hu3DModelPosGet(player->model, &pos);
    if (pos.y < 2000.0f) {
        pos.y = pos.y + 33.333333333333336;
    }
    else {
        Hu3DModelAttrSet(player->model, 1);
        CharModelVoiceFlagSet(player->charModel, 0);
        M720_SETSTATE(player, lbl_1_data_6C);
    }
    player->pos = pos;
    Hu3DModelPosSetV(player->model, &pos);
    MgActorPosSetRaw(player->actor->actor, &pos);
}

extern M720_PTMF lbl_1_data_78;

/* Crushed: once the motion has run the flattened player flies off, and the model stays under
   the crusher until it rises. */
void fn_1_1264(M720_GPLAYER *player)
{
    HuVecF pos;
    M720_BOARD *board;
    s32 state;

    Hu3DModelPosGet(player->model, &pos);
    if (Hu3DMotionTimeGet(player->model) >= 10.0f) {
        Hu3DModelAttrSet(player->model, 0x40000002);
        Hu3DModelAttrSet(player->model, 1);
        Hu3DModelRotGet(player->model, &player->modelRot);
        fn_1_DABC(player->flag, pos, player->modelRot);
    }
    board = lbl_1_bss_14;
    if (board->crushPhase[player->cell] == 2) {
        HuVecF cell = board->crushPos[player->cell];
        if (pos.y > cell.y) {
            pos.y = cell.y;
        }
        else {
            pos.y = 0.1f;
        }
    }
    state = board->crushPhase[player->cell];
    if (state == 4) {
        M720_SETSTATE(player, lbl_1_data_78);
    }
    player->pos = pos;
    Hu3DModelPosSetV(player->model, &pos);
    MgActorPosSetRaw(player->actor->actor, &pos);
}

extern M720_PTMF lbl_1_data_84;
extern M720_PTMF lbl_1_data_90;
extern M720_PTMF lbl_1_data_9C;

/* Before the start signal: waits, then walks to the middle; out the same ways as when
   playing. */
void fn_1_1448(M720_GPLAYER *player)
{
    HuVecF pos;
    float rotY;

    MgActorPosGet(player->actor->actor, &pos);
    MgActorRotYGet(player->actor->actor, &rotY);
    if (!MgPlayerModeAttrCheck(player->actor, 0x10)) {
        if (player->wait > 0) {
            player->wait--;
        }
        else {
            M720_PlayerMot(player, 1, 1, 8.0f);
            M720_SETSTATE(player, lbl_1_data_84);
        }
    }
    if (pos.y <= -500.0f) {
        M720_PlayerOut(player);
        Hu3DModelAttrReset(player->model, 1);
        M720_PlayerMot(player, 3, 1, 8.0f);
        M720_SETSTATE(player, lbl_1_data_90);
    }
    else if (fn_1_1BC8(player, &pos)) {
        M720_PlayerOut(player);
        M720_PlayerMot(player, 4, 0, 8.0f);
        Hu3DMotionShiftSpeedSet(player->model, 7.0f);
        M720_SETSTATE(player, lbl_1_data_9C);
    }
    player->pos = pos;
    player->rot.y = rotY;
    MgActorPosSetRaw(player->actor->actor, &pos);
    MgActorRotYSet(player->actor->actor, rotY);
}

extern M720_PTMF lbl_1_data_AC;
extern float lbl_1_data_A8;

/* At the end: turns to face the camera, then idles. */
void fn_1_17A4(M720_GPLAYER *player)
{
    float rotY;
    float target;
    HuVecF dir;
    HuVecF camPos;
    struct M720_STAGE_s *camera;

    MgActorRotYGet(player->actor->actor, &rotY);
    camera = lbl_1_bss_10;
    camPos = fn_1_A2A8(camera);
    PSVECSubtract(&camPos, &player->pos, &dir);
    target = fn_1_EB94(&dir);
    if (fn_1_EBEC(&rotY, &target, &lbl_1_data_A8)) {
        player->done = 1;
        M720_SETSTATE(player, lbl_1_data_AC);
        M720_PlayerMot(player, 0, 1, 8.0f);
    }
    player->rot.y = rotY;
    MgActorRotYSet(player->actor->actor, rotY);
}

extern M720_PTMF lbl_1_data_B8;

void fn_1_1914(M720_GPLAYER *player, M720_EVMSG *msg)
{
    M720_SETSTATE(player, lbl_1_data_B8);
}

extern M720_PTMF lbl_1_data_C4;

void fn_1_1958(M720_GPLAYER *player)
{
    MgPlayerAttrReset(player->actor, 1);
    M720_SETSTATE(player, lbl_1_data_C4);
}

extern M720_PTMF lbl_1_data_D0;

void fn_1_19C4(M720_GPLAYER *player)
{
    if (player->alive) {
        MgPlayerAttrSet(player->actor, 1);
        M720_SETSTATE(player, lbl_1_data_D0);
    }
}

/* The countdown: in the last seconds a living player cheers. */
void fn_1_1A3C(M720_GPLAYER *player, M720_EVMSG *msg)
{
    s32 left = *(s32 *)msg->p2;
    if (left < 3) {
        if (player->alive) {
            M720_PlayerMot(player, 5, 0, 8.0f);
        }
        fn_1_233A4(player->playerNo);
    }
}

extern M720_PTMF lbl_1_data_DC;

/* The board shakes: stumbles unless it already sank, and a living player's pad rumbles. */
void fn_1_1AF4(M720_GPLAYER *player)
{
    if (!fn_1_14E68(&player->state, &lbl_1_data_DC)) {
        M720_PlayerMot(player, 2, 0, 8.0f);
    }
    if (player->alive) {
        omVibrate(player->playerNo, 45, 7, 3);
    }
}

static const HuVecF lbl_1_rodata_100 = { 90.0f, 0.0f, 90.0f };
static const HuVecF lbl_1_rodata_10C = { 60.000004f, 150.0f, 60.000004f };

/* TRUE when the player is under a falling crusher (phase 2); its number is kept in player->cell. */
u8 fn_1_1BC8(M720_GPLAYER *player, HuVecF *pos)
{
    M720_BOARD *board = lbl_1_bss_14;
    u8 hit = FALSE;
    s32 i;

    for (i = 0; i < 9; i++) {
        HuVecF cell = board->crushPos[i];
        s32 state = board->crushPhase[i];
        if (state == 2 && cell.x + lbl_1_rodata_100.x >= pos->x - lbl_1_rodata_10C.x
            && cell.x - lbl_1_rodata_100.x <= pos->x + lbl_1_rodata_10C.x
            && cell.z + lbl_1_rodata_100.z >= pos->z - lbl_1_rodata_10C.z
            && cell.z - lbl_1_rodata_100.z <= pos->z + lbl_1_rodata_10C.z && cell.y >= pos->y
            && cell.y <= pos->y + lbl_1_rodata_10C.y) {
            player->cell = i;
            hit = TRUE;
        }
    }
    return hit;
}

/* The unit vector on the ground for a heading in degrees. */
void fn_1_1D54(HuVecF *out, float *angle)
{
    float a = *angle;
    s32 sign = 1;
    HuVecF dir;

    if (a < 0.0f) {
        sign *= -1;
    }
    while (__fabs(a) > 180.0 || __fabs(a) <= -180.0) {
        a -= 360.0f * sign;
    }
    dir.x = sin(3.141592653589793 * a / 180.0);
    dir.y = 0.0f;
    dir.z = cos(3.141592653589793 * a / 180.0);
    PSVECNormalize(&dir, &dir);
    *out = dir;
}

M720_VECTOR *fn_1_1EDC(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M720_VecData(vec)) {
            M720_VecFree(vec);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

s16 *fn_1_1F60(M720_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M720_STDERR, "vector::at index out of range");
        fn_800F6464();
    }
    return (s16 *)vec->data + i;
}

void fn_1_1FD8(M720_VECTOR *vec, s16 *pos, s32 num, s16 *value)
{
    M720_VectorInsert(vec, pos, num, value, sizeof(s16), 0x7FFFFFFF);
}

extern void *lbl_1_data_150[];
extern void *lbl_1_data_160[];

M720_PTMFHANDLER *fn_1_2388(M720_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_150;
        if (handler) {
            handler->vtbl = lbl_1_data_160;
        }
        if (del > 0) {
            fn_1_15080(handler);
        }
    }
    return handler;
}

/* Owners of an object deleted through its vtable (at 0x0 here, at 0x8 below). */
void **fn_1_23F4(void **owner, s16 del)
{
    if (owner) {
        void *obj = *owner;
        if (obj) {
            M720_VDEL0(obj, 1);
        }
        if (del > 0) {
            fn_1_15080(owner);
        }
    }
    return owner;
}

void **fn_1_2470(void **owner, s16 del)
{
    if (owner) {
        void *obj = *owner;
        if (obj) {
            M720_VDEL(obj, 1);
        }
        if (del > 0) {
            fn_1_15080(owner);
        }
    }
    return owner;
}

void fn_1_24EC(M720_EVDISPATCH *disp, M720_BOUND *bound, s32 key)
{
    M720_PTMFHANDLER *handler = fn_1_14F80(sizeof(M720_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_160;
        handler->vtbl = lbl_1_data_150;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1F394(disp, (M720_EVHANDLER *)handler, key);
}

M720_PTMFHANDLER *fn_1_259C(M720_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_160;
        if (del > 0) {
            fn_1_15080(handler);
        }
    }
    return handler;
}

void fn_1_25F4(M720_PTMFHANDLER *handler, M720_EVMSG *msg)
{
    M720_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

s32 lbl_1_bss_0;
s32 lbl_1_bss_4;
s32 lbl_1_bss_8;

void fn_1_2640(void)
{
    lbl_1_bss_0 = fn_1_26D4(2);
    lbl_1_bss_4 = fn_1_26C0(3.5);
    lbl_1_bss_8 = fn_1_26C0(3.5);
}

double fn_1_26C0(double sec)
{
    return 60.0 * sec;
}

s32 fn_1_26D4(s32 sec)
{
    return sec * 60;
}

/* Player states and handlers. */
M720_PTMF lbl_1_data_0 = { 0, -1, fn_1_1914 };
M720_PTMF lbl_1_data_C = { 0, -1, fn_1_1958 };
M720_PTMF lbl_1_data_18 = { 0, -1, fn_1_19C4 };
M720_PTMF lbl_1_data_24 = { 0, -1, fn_1_1A3C };
M720_PTMF lbl_1_data_30 = { 0, -1, fn_1_1AF4 };
M720_PTMF lbl_1_data_3C = { 0, -1, fn_1_DE8 };
M720_PTMF lbl_1_data_48 = { 0, -1, fn_1_DE8 };
M720_PTMF lbl_1_data_54 = { 0, -1, fn_1_1174 };
M720_PTMF lbl_1_data_60 = { 0, -1, fn_1_1264 };
M720_PTMF lbl_1_data_6C = { 0, -1, fn_1_DE8 };
M720_PTMF lbl_1_data_78 = { 0, -1, fn_1_DE8 };
M720_PTMF lbl_1_data_84 = { 0, -1, fn_1_17A4 };
M720_PTMF lbl_1_data_90 = { 0, -1, fn_1_1174 };
M720_PTMF lbl_1_data_9C = { 0, -1, fn_1_1264 };
float lbl_1_data_A8 = 12.0f;
M720_PTMF lbl_1_data_AC = { 0, -1, fn_1_DE8 };
M720_PTMF lbl_1_data_B8 = { 0, -1, fn_1_DEC };
M720_PTMF lbl_1_data_C4 = { 0, -1, fn_1_EDC };
M720_PTMF lbl_1_data_D0 = { 0, -1, fn_1_1448 };
M720_PTMF lbl_1_data_DC = { 0, -1, fn_1_DEC };
void *lbl_1_data_E8[] = { NULL, NULL, fn_1_910, fn_1_D80 };
void *lbl_1_data_150[] = { NULL, NULL, fn_1_2388, fn_1_25F4 };
void *lbl_1_data_160[] = { NULL, NULL, fn_1_259C, NULL };
/* ---- part 2: the crushers, the controllers, the factory and the game (2680-7360) ---- */

/* A crusher (0x90; event id 5): hangs over one of the nine cells and slams down on it when the
   countdown reaches its turn. */

static inline void M720_CrusherMot(M720_CRUSHER *crusher, u32 motion, u8 loop, float shift)
{
    if (crusher->motion != motion) {
        fn_1_25B70(&crusher->mm, motion, 0.0f, shift, loop ? 0x40000001 : 0);
        crusher->motion = motion;
    }
}

static inline void M720_CrusherBind(M720_EVDISPATCH *disp, M720_PTMF ptmf, void *obj, s32 key)
{
    M720_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_351C(disp, &bound, key);
}

extern M720_PTMF lbl_1_data_170;
extern M720_PTMF lbl_1_data_17C;
extern M720_PTMF lbl_1_data_188;
extern M720_PTMF lbl_1_data_194;
extern M720_PTMF lbl_1_data_1A0;
extern M720_PTMF lbl_1_data_1AC;
extern void *lbl_1_data_200[];

static const HuVecF lbl_1_rodata_150[12] = {
    { -350.0f, 800.0f, -350.0f },
    { 0.0f, 800.0f, -350.0f },
    { 350.0f, 800.0f, -350.0f },
    { -350.0f, 800.0f, 0.0f },
    { 0.0f, 800.0f, 0.0f },
    { 350.0f, 800.0f, 0.0f },
    { -350.0f, 800.0f, 350.0f },
    { 0.0f, 800.0f, 350.0f },
    { 350.0f, 800.0f, 350.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
static const u32 lbl_1_rodata_1E0[2] = { 0x620004, 0x620005 };
/* Which countdown second each crusher falls on: the first pass (left 0 to 2) and the second
   (left 3 and up, counted from 3). */
static const s32 lbl_1_rodata_1E8[2][9] = {
    { 0, 2, 1, 1, 2, 0, 0, 2, 1 },
    { 1, 0, 1, 0, 1, 0, 1, 0, 1 },
};
static const HuVecF lbl_1_rodata_230 = { 0.0f, 800.0f, 0.0f };
static const HuVecF lbl_1_rodata_23C = { 0.0f, 0.0f, 0.0f };

M720_CRUSHER *fn_1_26DC(M720_CRUSHER *crusher, u32 dataNum, s32 no, ANIMDATA *anim)
{
    float vel;
    float prev;
    s32 frames;
    HuVecF pos;
    HuVecF step;

    fn_1_25700(&crusher->mm, dataNum);
    fn_1_1FE90(&crusher->listener, 5);
    crusher->vtbl = lbl_1_data_200;
    crusher->listener.vtbl = lbl_1_data_200 + 2;
    crusher->speed = 16.666666f;
    crusher->vel = 0.0f;
    crusher->rise = 13.333333f;
    crusher->no = no;
    crusher->unk4C = 0;
    crusher->phase = 0;
    crusher->motion = -1;
    crusher->frames = 0;
    crusher->animSpeed = 0.0f;
    crusher->done = 0;
    fn_1_1F1C0(&crusher->disp, 0);
    fn_1_1F1C0(&crusher->disp2, 1);
    M720_CrusherBind(&crusher->disp, lbl_1_data_170, crusher, 0);
    M720_CrusherBind(&crusher->disp, lbl_1_data_17C, crusher, 1);
    M720_CrusherBind(&crusher->disp, lbl_1_data_188, crusher, 2);
    M720_CrusherBind(&crusher->disp, lbl_1_data_194, crusher, 3);
    M720_CrusherBind(&crusher->disp2, lbl_1_data_1A0, crusher, 0);
    crusher->pos = lbl_1_rodata_150[crusher->no];
    crusher->rot.x = 0.0f;
    crusher->rot.y = 0.0f;
    crusher->rot.z = 0.0f;
    crusher->tpLvl = 0.0f;
    fn_1_243A0(&crusher->mm.model, 4);
    fn_1_2412C(&crusher->mm.model, &crusher->pos);
    fn_1_24368(&crusher->mm.model, crusher->tpLvl);
    /* Counts the frames a fall from the top takes, to time the slam motion to it. */
    vel = 0.0f;
    frames = 0;
    pos = lbl_1_rodata_230;
    do {
        frames++;
        prev = vel;
        vel += -1.0896277f;
        step = lbl_1_rodata_23C;
        step.y = 0.5f * (prev + vel);
        PSVECAdd(&pos, &step, &pos);
    } while (pos.y >= 0.0f);
    crusher->animSpeed = 13.0 / frames;
    fn_1_259B8(&crusher->mm, (u32 *)lbl_1_rodata_1E0, 2);
    fn_1_2D60(crusher, 0x620004, 1, 8.0f);
    fn_1_24A64(&crusher->mm.model);
    M720_SETSTATE(crusher, lbl_1_data_1AC);
    return crusher;
}

M720_CRUSHER *fn_1_2CC8(M720_CRUSHER *crusher, s16 del)
{
    if (crusher) {
        crusher->vtbl = lbl_1_data_200;
        crusher->listener.vtbl = lbl_1_data_200 + 2;
        fn_1_1F254(&crusher->disp2, -1);
        fn_1_1F254(&crusher->disp, -1);
        fn_1_1FF6C(&crusher->listener, 0);
        fn_1_25890(&crusher->mm, 0);
        if (del > 0) {
            fn_1_15080(crusher);
        }
    }
    return crusher;
}

void fn_1_2D60(M720_CRUSHER *crusher, u32 motion, u8 loop, float shift)
{
    M720_CrusherMot(crusher, motion, loop, shift);
}

void fn_1_2DF0(M720_CRUSHER *crusher)
{
    if (fn_1_14E38(&crusher->state)) {
        M720_CALLPTMF1(crusher->state, crusher);
    }
    fn_1_24368(&crusher->mm.model, crusher->tpLvl);
}

void fn_1_2E44(M720_CRUSHER *crusher) { }

void fn_1_2E48(M720_CRUSHER *crusher) { }

extern M720_PTMF lbl_1_data_1B8;
extern M720_PTMF lbl_1_data_1C4;

static const HuVecF lbl_1_rodata_278 = { 0.0f, 0.0f, 0.0f };
static const HuVecF lbl_1_rodata_284 = { 0.0f, 0.0f, 0.0f };

/* Slamming: fades in and plays the slam, falls, waits on the cell, rises and fades out. */
void fn_1_2E4C(M720_CRUSHER *crusher)
{
    HuVecF *pos = &crusher->pos;
    HuVecF step;
    float prev;

    crusher->frames++;
    switch (crusher->phase) {
        case 1:
            if (crusher->tpLvl < 1.0f) {
                crusher->tpLvl = crusher->tpLvl + 0.03333333333333333;
                if (crusher->tpLvl > 1.0f) {
                    crusher->tpLvl = 1.0f;
                }
            }
            if (fn_1_24FE0(&crusher->mm.model) < 88.0f) {
                return;
            }
            fn_1_25168(&crusher->mm.model, crusher->animSpeed, 1);
            if (crusher->done == 1) {
                M720_SETSTATE(crusher, lbl_1_data_1B8);
                return;
            }
            crusher->phase = 2;
            break;
        case 2:
            prev = crusher->vel;
            crusher->vel += -1.0896277f;
            step = lbl_1_rodata_278;
            step.y = 0.5f * (prev + crusher->vel);
            PSVECAdd(pos, &step, pos);
            if (pos->y < 0.0f) {
                pos->y = 0.0f;
                fn_1_1AD7C(1, 1, 0.0f);
                crusher->phase = 3;
                fn_1_25168(&crusher->mm.model, 1.0f, 1);
                HuAudFXPlay(0x591);
            }
            break;
        case 3:
            if (--crusher->timer <= 0) {
                crusher->phase = 4;
            }
            break;
        case 4:
            step = lbl_1_rodata_284;
            step.y = crusher->rise;
            PSVECAdd(pos, &step, pos);
            if (pos->y > 666.6667f && crusher->tpLvl > 0.0f) {
                crusher->tpLvl = crusher->tpLvl - 0.06666666666666667;
                if (crusher->tpLvl < 0.0f) {
                    crusher->tpLvl = 0.0f;
                }
            }
            if (pos->y > 800.0f) {
                pos->y = 800.0f;
                crusher->unk4C = -1;
                crusher->phase = 5;
                fn_1_25168(&crusher->mm.model, 1.0f, 1);
                M720_CrusherMot(crusher, 0x620004, 1, 8.0f);
            }
            break;
        case 5:
            if (crusher->tpLvl > 0.0f) {
                crusher->tpLvl = crusher->tpLvl - 0.06666666666666667;
                if (crusher->tpLvl < 0.0f) {
                    crusher->tpLvl = 0.0f;
                }
            }
            if (--crusher->count <= 0) {
                crusher->phase = 0;
                M720_SETSTATE(crusher, lbl_1_data_1C4);
            }
            break;
    }
    fn_1_2412C(&crusher->mm.model, pos);
}

void fn_1_32B4(M720_CRUSHER *crusher) { }

extern M720_PTMF lbl_1_data_1D0;

void fn_1_32B8(M720_CRUSHER *crusher, M720_EVMSG *msg)
{
    M720_SETSTATE(crusher, lbl_1_data_1D0);
}

void fn_1_32FC(M720_CRUSHER *crusher)
{
    crusher->done = 1;
}

extern M720_PTMF lbl_1_data_1DC;
extern M720_PTMF lbl_1_data_1E8;

/* At the end: one that is not slamming, or has not started falling, stops. */
void fn_1_3308(M720_CRUSHER *crusher)
{
    if (fn_1_14E68(&crusher->state, &lbl_1_data_1DC) || crusher->phase < 2) {
        M720_SETSTATE(crusher, lbl_1_data_1E8);
    }
}

extern M720_PTMF lbl_1_data_1F4;

/* The countdown: slams on its second while every crusher is still up. */
void fn_1_338C(M720_CRUSHER *crusher, M720_EVMSG *msg)
{
    s32 left = *(s32 *)msg->p2;
    M720_BOARD *board;
    s32 i;

    if (left < 3) {
        if (left != lbl_1_rodata_1E8[0][crusher->no]) {
            return;
        }
    }
    else if (lbl_1_rodata_1E8[1][crusher->no] != left - 3) {
        return;
    }
    board = lbl_1_bss_14;
    for (i = 0; i < 9; i++) {
        if (board->crushPhase[i] != 0) {
            return;
        }
    }
    crusher->timer = 30;
    crusher->count = 6;
    crusher->frames = 0;
    fn_1_25168(&crusher->mm.model, 9.0f, 1);
    M720_CrusherMot(crusher, 0x620005, 0, 8.0f);
    crusher->phase = 1;
    crusher->vel = 0.0f;
    M720_SETSTATE(crusher, lbl_1_data_1F4);
}

extern void *lbl_1_data_220[];

void fn_1_351C(M720_EVDISPATCH *disp, M720_BOUND *bound, s32 key)
{
    M720_PTMFHANDLER *handler = fn_1_14F80(sizeof(M720_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_160;
        handler->vtbl = lbl_1_data_220;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1F394(disp, (M720_EVHANDLER *)handler, key);
}

M720_PTMFHANDLER *fn_1_35CC(M720_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_220;
        if (handler) {
            handler->vtbl = lbl_1_data_160;
        }
        if (del > 0) {
            fn_1_15080(handler);
        }
    }
    return handler;
}

void fn_1_3638(M720_PTMFHANDLER *handler, M720_EVMSG *msg)
{
    M720_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* The crusher's listener methods, called with the listener (0x10 into it). */
#ifdef __MWERKS__
asm void fn_1_3684(M720_LISTENER *listener)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_2DF0
}

asm M720_CRUSHER *fn_1_368C(M720_LISTENER *listener, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_2CC8
}
#else
void fn_1_3684(M720_LISTENER *listener)
{
    fn_1_2DF0((M720_CRUSHER *)((u8 *)listener - 0x10));
}

M720_CRUSHER *fn_1_368C(M720_LISTENER *listener, s16 del)
{
    return fn_1_2CC8((M720_CRUSHER *)((u8 *)listener - 0x10), del);
}
#endif

/* ---- the controllers ---- */

/* A controller with a camera-relative pad (vtbl lbl_1_data_2FC). */

/* The human controller (0x48, vtbl lbl_1_data_2D8). */

/* The computer controller (0x94, vtbl lbl_1_data_2C4): runs from a cell whose crusher is coming
   down, and steps away from a player standing on its own cell. */

/* The computer that drops the crushers (0x40, vtbl lbl_1_data_2B4): waits a random time from
   its level's range, then picks one of the five patterns. */

extern void *lbl_1_data_310[];
extern void *lbl_1_data_2FC[];
extern void *lbl_1_data_2EC[];
extern void *lbl_1_data_2D8[];
extern void *lbl_1_data_2C4[];
extern void *lbl_1_data_2B4[];

M720_CTRL *fn_1_3694(M720_CTRL *ctrl, M720_GPLAYER *player)
{
    ctrl->vtbl = lbl_1_data_310;
    ctrl->player = player;
    return ctrl;
}

M720_CTRL *fn_1_36A8(M720_CTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->vtbl = lbl_1_data_310;
        if (del > 0) {
            fn_1_15080(ctrl);
        }
    }
    return ctrl;
}

/* Clears the input and has the controller fill it. */
static inline void M720_CtrlUpdate(M720_CTRL *ctrl)
{
    ctrl->input.x = 0.0f;
    ctrl->input.y = 0.0f;
    ctrl->input.btn = 0;
    ctrl->input.mag = 0.0f;
    ((void (*)(M720_CTRL *, M720_INPUT *))ctrl->vtbl[3])(ctrl, &ctrl->input);
}

void fn_1_3700(M720_CTRL *ctrl)
{
    M720_CtrlUpdate(ctrl);
}

static inline void M720_PadCtrlInit(M720_PADCTRLBASE *ctrl, M720_GPLAYER *player)
{
    ctrl->base.vtbl = lbl_1_data_2FC;
    ctrl->base.player = player;
    fn_1_1548C(&ctrl->pad, 1, 0.0f);
}

M720_PADCTRLBASE *fn_1_3778(M720_PADCTRLBASE *ctrl, M720_GPLAYER *player)
{
    M720_PadCtrlInit(ctrl, player);
    return ctrl;
}

M720_PADCTRLBASE *fn_1_37D4(M720_PADCTRLBASE *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.vtbl = lbl_1_data_2FC;
        fn_1_15520(&ctrl->pad, -1);
        if (del > 0) {
            fn_1_15080(ctrl);
        }
    }
    return ctrl;
}

void fn_1_3838(M720_CTRL *ctrl)
{
    M720_CtrlUpdate(ctrl);
}

/* A controller that reads the pad of whoever owns the actor at 0x10 of its owner. */
M720_CTRL *fn_1_38B0(M720_CTRL *ctrl, void *owner)
{
    ctrl->vtbl = lbl_1_data_310;
    ctrl->player = owner;
    ctrl->vtbl = lbl_1_data_2EC;
    return ctrl;
}

void fn_1_38D0(M720_CTRL *ctrl, M720_INPUT *input)
{
    s32 padNo = fn_1_277C4((M720_PLAYER *)((u8 *)ctrl->player + 0x10));
    float x = HuPadStkXf[padNo];
    float y = HuPadSubStkYf[padNo];
    input->x = x;
    input->y = y;
    input->mag = sqrtf(x * x + y * y);
    input->btn = HuPadBtnDown[padNo];
    input->btnHeld = HuPadBtn[padNo];
}

M720_PADCTRL *fn_1_3B68(M720_PADCTRL *ctrl, M720_GPLAYER *player)
{
    M720_PadCtrlInit(&ctrl->base, player);
    ctrl->base.base.vtbl = lbl_1_data_2D8;
    ctrl->padNo = GwPlayerConf[player->playerNo].padNo;
    return ctrl;
}

void fn_1_3C04(M720_PADCTRL *ctrl, M720_INPUT *input)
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

static inline void M720_ComBind(M720_EVDISPATCH *disp, M720_PTMF ptmf, void *obj, s32 key)
{
    M720_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_56CC(disp, &bound, key);
}

extern M720_PTMF lbl_1_data_230;
extern M720_PTMF lbl_1_data_23C;
extern M720_PTMF lbl_1_data_248;

/* The frames into a crusher's fall at which a computer starts to run, by level: a random time
   from min to max (and the levels 2 and 3 use the tables of 0 and 1 in the last ten seconds). */
static const s32 lbl_1_rodata_368[4] = { 108, 108, 84, 72 };
static const s32 lbl_1_rodata_378[4] = { 84, 60, 60, 48 };

M720_COMCTRL *fn_1_3E68(M720_COMCTRL *com, M720_GPLAYER *player, s32 comDif)
{
    M720_PadCtrlInit(&com->base, player);
    com->base.base.vtbl = lbl_1_data_2C4;
    com->comDif = comDif;
    com->time = 1800;
    fn_1_1F1C0(&com->disp, 0);
    M720_ComBind(&com->disp, lbl_1_data_230, com, 1);
    M720_ComBind(&com->disp, lbl_1_data_23C, com, 4);
    com->pos = com->base.base.player->pos;
    com->move.x = 0.0f;
    com->move.y = 0.0f;
    com->move.z = 0.0f;
    com->goal = com->pos;
    com->goalCell = fn_1_4F68(&com->pos);
    com->moving = 0;
    com->wait = fn_1_28704(lbl_1_rodata_368[com->comDif] - lbl_1_rodata_378[com->comDif]);
    com->wait += lbl_1_rodata_378[com->comDif];
    com->delay = fn_1_287C0(30.0f, 120.0f);
    M720_SETSTATE(com, lbl_1_data_248);
    return com;
}

M720_COMCTRL *fn_1_416C(M720_COMCTRL *com, s16 del)
{
    if (com) {
        com->base.base.vtbl = lbl_1_data_2C4;
        fn_1_1F254(&com->disp, -1);
        if (com) {
            com->base.base.vtbl = lbl_1_data_2FC;
            fn_1_15520(&com->base.pad, -1);
        }
        if (del > 0) {
            fn_1_15080(com);
        }
    }
    return com;
}

extern M720_PTMF lbl_1_data_254;

void fn_1_41F0(M720_COMCTRL *com, M720_INPUT *input)
{
    if (fn_1_14E38(&com->state)) {
        M720_CALLPTMF2(com->state, com, input);
    }
    if (!com->base.base.player->alive) {
        M720_SETSTATE(com, lbl_1_data_254);
    }
}

void fn_1_4290(M720_COMCTRL *com) { }

/* The nine cells, row by row from the back. */
static const HuVecF lbl_1_rodata_2B8[9] = {
    { -350.0f, 800.0f, -350.0f },
    { 0.0f, 800.0f, -350.0f },
    { 350.0f, 800.0f, -350.0f },
    { -350.0f, 800.0f, 0.0f },
    { 0.0f, 800.0f, 0.0f },
    { 350.0f, 800.0f, 0.0f },
    { -350.0f, 800.0f, 350.0f },
    { 0.0f, 800.0f, 350.0f },
    { 350.0f, 800.0f, 350.0f },
};

/* Thinking: runs from its cell when a crusher is coming down on it, steps off when another
   player is on it below, or after a while picks a cell to go to; then walks there. */
void fn_1_4294(M720_COMCTRL *com)
{
    M720_BOARD *board;
    s32 cell;
    s32 col;
    s32 row;
    HuVecF cellPos;
    s32 state;
    HuVecF move;

    com->time--;
    fn_1_15854(&com->base.pad, com->base.base.player->actor);
    board = lbl_1_bss_14;
    com->pos = com->base.base.player->pos;
    com->move.x = 0.0f;
    com->move.y = 0.0f;
    com->move.z = 0.0f;
    cell = fn_1_4F68(&com->pos);
    col = cell % 3;
    row = cell / 3;
    cellPos = lbl_1_rodata_2B8[cell];
    state = board->crushPhase[cell];
    if (!com->moving) {
        if (state != 0) {
            fn_1_447C(com);
        }
        else if (fn_1_470C(com)) {
            fn_1_4838(com);
        }
        else if (com->delay > 0) {
            com->delay--;
        }
        else {
            fn_1_4BEC(com);
        }
    }
    else {
        fn_1_4C14(com);
    }
    PSVECScale(&com->move, &move, 9.333333f);
    fn_1_15624(&com->base.pad, &move, 0.2f);
}

/* The next cell in a direction (0 back, 1 front, 2 left, 3 right), or -1 off the board. */
static inline s32 M720_NextCell(s32 col, s32 row, s32 dir)
{
    s32 c = col;
    s32 r = row;
    switch (dir) {
        case 0:
            r = row - 1;
            break;
        case 1:
            r = row + 1;
            break;
        case 2:
            c = col - 1;
            break;
        case 3:
            c = col + 1;
            break;
    }
    return c + r * 3;
}

static inline void M720_Shuffle4(s32 *dirs)
{
    s32 i;
    for (i = 0; i < 20; i++) {
        s32 a = fn_1_286DC() % 4;
        s32 b = fn_1_286DC() % 4;
        s32 tmp = dirs[a];
        dirs[a] = dirs[b];
        dirs[b] = tmp;
    }
}

#define M720_OFFBOARD(col, row, dir) \
    (((row) == 0 && (dir) == 0) || ((row) == 2 && (dir) == 1) || ((col) == 0 && (dir) == 2) || ((col) == 2 && (dir) == 3))

static const s32 lbl_1_rodata_3BC[4] = { 0, 1, 2, 3 };

/* A crusher is coming down on its cell: once it is near enough, runs to a neighbour with no
   crusher moving. */
void fn_1_447C(M720_COMCTRL *com)
{
    s32 cell = fn_1_4F68(&com->pos);
    s32 col = cell % 3;
    s32 row = cell / 3;
    M720_BOARD *board = lbl_1_bss_14;
    s32 timer = board->crushFrames[cell];
    s32 dirs[4];
    s32 next;
    s32 i;

    if (com->wait <= timer && timer <= 180) {
        dirs[0] = lbl_1_rodata_3BC[0];
        dirs[1] = lbl_1_rodata_3BC[1];
        dirs[2] = lbl_1_rodata_3BC[2];
        dirs[3] = lbl_1_rodata_3BC[3];
        M720_Shuffle4(dirs);
        next = 0;
        for (i = 0; i < 4; i++) {
            if (M720_OFFBOARD(col, row, dirs[i])) {
                continue;
            }
            next = M720_NextCell(col, row, dirs[i]);
            if (board->crushPhase[next] == 0) {
                break;
            }
        }
        com->goalCell = next;
        com->goal = lbl_1_rodata_2B8[com->goalCell];
        com->moving = 1;
    }
}

/* TRUE when another living player stands on its cell, lower than it. */
u8 fn_1_470C(M720_COMCTRL *com)
{
    u8 found = FALSE;
    s32 cell = fn_1_4F68(&com->pos);
    M720_BOARD *board = lbl_1_bss_14;
    s32 i;

    for (i = 0; i < 3; i++) {
        M720_GPLAYER *other = fn_1_81A8(board, i);
        if (com->base.base.player->playerNo != other->playerNo && other->alive) {
            HuVecF pos = other->pos;
            HuVecF at = pos;
            if (at.y >= 0.0f && cell == fn_1_4F68(&at)) {
                HuVecF diff;
                PSVECSubtract(&at, &com->pos, &diff);
                if (diff.y < 0.0f) {
                    found = TRUE;
                }
            }
        }
    }
    return found;
}

static const s32 lbl_1_rodata_3CC[4] = { 0, 1, 2, 3 };

/* Picks a neighbour with nobody on it to go to (in the last ten seconds the levels 2 and 3
   also skip a cell whose crusher is about to land); stays when there is none. */
void fn_1_4838(M720_COMCTRL *com)
{
    M720_BOARD *board = lbl_1_bss_14;
    s32 cell = fn_1_4F68(&com->pos);
    s32 col = cell % 3;
    s32 row = cell / 3;
    s32 dirs[4];
    s32 next;
    s32 i;
    s32 j;
    u8 taken;

    dirs[0] = lbl_1_rodata_3CC[0];
    dirs[1] = lbl_1_rodata_3CC[1];
    dirs[2] = lbl_1_rodata_3CC[2];
    dirs[3] = lbl_1_rodata_3CC[3];
    M720_Shuffle4(dirs);
    for (i = 0; i < 4; i++) {
        if (M720_OFFBOARD(col, row, dirs[i])) {
            continue;
        }
        next = M720_NextCell(col, row, dirs[i]);
        taken = FALSE;
        for (j = 0; j < 3; j++) {
            M720_GPLAYER *other = fn_1_81A8(board, j);
            if (com->base.base.player->playerNo != other->playerNo && other->alive) {
                HuVecF pos = other->pos;
                HuVecF at = pos;
                if (at.y >= 0.0f && next == fn_1_4F68(&at)) {
                    taken = TRUE;
                    break;
                }
            }
        }
        if (taken) {
            continue;
        }
        if (com->time <= 600) {
            break;
        }
        if (com->comDif != 2 && com->comDif != 3) {
            break;
        }
        {
            s32 state = board->crushPhase[next];
            s32 timer = board->crushFrames[next];
            if (state == 0 || timer >= 180) {
                break;
            }
        }
    }
    if (i == 4) {
        com->goalCell = cell;
    }
    else {
        com->goalCell = next;
    }
    com->goal = lbl_1_rodata_2B8[com->goalCell];
    com->moving = 1;
}

void fn_1_4BEC(M720_COMCTRL *com)
{
    fn_1_4838(com);
}

/* Walking to its goal: jumps now and then, and when it gets there waits a random time and
   draws a new running margin. */
void fn_1_4C14(M720_COMCTRL *com)
{
    s32 cell = fn_1_4F68(&com->pos);
    HuVecF cellPos = lbl_1_rodata_2B8[cell];
    HuVecF diff;
    s32 limit;
    HuVecF dir;
    s32 min;
    s32 max;

    PSVECSubtract(&cellPos, &com->pos, &diff);
    diff.y = 0.0f;
    if (PSVECMag(&diff) > 60.000004f) {
        fn_1_15604(&com->base.pad);
    }
    limit = 30.0f + fn_1_28704(30);
    if (com->base.base.player->points >= limit) {
        com->base.base.player->points = 0;
        fn_1_15604(&com->base.pad);
    }
    PSVECSubtract(&com->goal, &com->pos, &dir);
    dir.y = 0.0f;
    if (0.0f != dir.x || 0.0f != dir.z) {
        PSVECNormalize(&dir, &com->move);
    }
    if (PSVECMag(&dir) < 40.0f) {
        com->moving = 0;
        com->delay = fn_1_287C0(30.0f, 120.0f);
        if (com->time < 600 && (com->comDif == 2 || com->comDif == 3)) {
            max = lbl_1_rodata_368[com->comDif - 2];
            min = lbl_1_rodata_378[com->comDif - 2];
            com->wait = fn_1_28704(max - min);
            com->wait += min;
        }
        else {
            com->wait = fn_1_28704(lbl_1_rodata_368[com->comDif] - lbl_1_rodata_378[com->comDif]);
            com->wait += lbl_1_rodata_378[com->comDif];
        }
    }
}

extern M720_PTMF lbl_1_data_260;
extern M720_PTMF lbl_1_data_26C;

void fn_1_4EE0(M720_COMCTRL *com, M720_EVMSG *msg)
{
    M720_SETSTATE(com, lbl_1_data_260);
}

void fn_1_4F24(M720_COMCTRL *com, M720_EVMSG *msg)
{
    M720_SETSTATE(com, lbl_1_data_26C);
}

/* The cell nearest to pos. */
s32 fn_1_4F68(HuVecF *pos)
{
    float best = 10000.0f;
    s32 cell;
    s32 i;

    for (i = 0; i < 9; i++) {
        HuVecF at = lbl_1_rodata_2B8[i];
        HuVecF diff;
        PSVECSubtract(&at, pos, &diff);
        if (PSVECMag(&diff) <= best) {
            best = PSVECMag(&diff);
            cell = i;
        }
    }
    return cell;
}

static inline void M720_DropBind(M720_EVDISPATCH *disp, M720_PTMF ptmf, void *obj, s32 key)
{
    M720_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_577C(disp, &bound, key);
}

extern M720_PTMF lbl_1_data_278;
extern M720_PTMF lbl_1_data_284;
extern M720_PTMF lbl_1_data_290;

M720_DROPCTRL *fn_1_504C(M720_DROPCTRL *ctrl, void *owner, s32 level)
{
    ctrl->base.vtbl = lbl_1_data_310;
    ctrl->base.player = owner;
    ctrl->base.vtbl = lbl_1_data_2B4;
    ctrl->wait = 0;
    ctrl->level = level;
    ctrl->last = -1;
    fn_1_1F1C0(&ctrl->disp, 0);
    M720_DropBind(&ctrl->disp, lbl_1_data_278, ctrl, 1);
    M720_DropBind(&ctrl->disp, lbl_1_data_284, ctrl, 3);
    M720_SETSTATE(ctrl, lbl_1_data_290);
    return ctrl;
}

M720_DROPCTRL *fn_1_521C(M720_DROPCTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.vtbl = lbl_1_data_2B4;
        fn_1_1F254(&ctrl->disp, -1);
        if (ctrl) {
            ctrl->base.vtbl = lbl_1_data_310;
        }
        if (del > 0) {
            fn_1_15080(ctrl);
        }
    }
    return ctrl;
}

void fn_1_5294(M720_DROPCTRL *ctrl, M720_INPUT *input)
{
    if (fn_1_14E38(&ctrl->state)) {
        M720_CALLPTMF2(ctrl->state, ctrl, input);
    }
}

void fn_1_52E4(M720_DROPCTRL *ctrl) { }

/* The longest and the shortest wait between drops, by level. */
static const s32 lbl_1_rodata_3F4[4] = { 360, 240, 180, 60 };
static const s32 lbl_1_rodata_404[4] = { 240, 120, 60, 6 };

/* Dropping: when the wait runs out, sends a pattern (never the same twice at the top levels);
   once every crusher is back up, draws the next wait. */
void fn_1_52E8(M720_DROPCTRL *ctrl)
{
    M720_BOARD *board = lbl_1_bss_14;
    s32 pick;
    s32 up;
    s32 i;

    if (ctrl->wait > 0) {
        ctrl->wait--;
    }
    if (ctrl->wait == 0) {
        pick = 0;
        if (ctrl->level == 0 || ctrl->level == 1) {
            pick = fn_1_286DC() % 5;
        }
        else {
            do {
                pick = fn_1_286DC() % 5;
            } while (pick == ctrl->last);
            ctrl->last = pick;
        }
        fn_1_1AAB8(1, 0, (s32)&pick, 0.0f);
        ctrl->wait--;
    }
    else {
        up = 0;
        for (i = 0; i < 9; i++) {
            if (board->crushPhase[i] != 0) {
                break;
            }
            up++;
        }
        if (up == 9 && ctrl->wait < 0) {
            ctrl->wait = fn_1_28704(lbl_1_rodata_3F4[ctrl->level] - lbl_1_rodata_404[ctrl->level]);
            ctrl->wait += lbl_1_rodata_404[ctrl->level];
        }
    }
}

extern M720_PTMF lbl_1_data_29C;

void fn_1_54B0(M720_DROPCTRL *ctrl)
{
    ctrl->wait = fn_1_28704(lbl_1_rodata_3F4[ctrl->level] - lbl_1_rodata_404[ctrl->level]);
    ctrl->wait = ctrl->wait + 30.0f;
    M720_SETSTATE(ctrl, lbl_1_data_29C);
}

extern M720_PTMF lbl_1_data_2A8;

void fn_1_55A0(M720_DROPCTRL *ctrl, M720_EVMSG *msg)
{
    M720_SETSTATE(ctrl, lbl_1_data_2A8);
}

void fn_1_55E4(M720_CTRL *ctrl) { }

M720_PADCTRL *fn_1_55E8(M720_PADCTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.base.vtbl = lbl_1_data_2D8;
        if (ctrl) {
            ctrl->base.base.vtbl = lbl_1_data_2FC;
            fn_1_15520(&ctrl->base.pad, -1);
        }
        if (del > 0) {
            fn_1_15080(ctrl);
        }
    }
    return ctrl;
}

M720_CTRL *fn_1_5660(M720_CTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->vtbl = lbl_1_data_2EC;
        if (ctrl) {
            ctrl->vtbl = lbl_1_data_310;
        }
        if (del > 0) {
            fn_1_15080(ctrl);
        }
    }
    return ctrl;
}

extern void *lbl_1_data_320[];
extern void *lbl_1_data_330[];

void fn_1_56CC(M720_EVDISPATCH *disp, M720_BOUND *bound, s32 key)
{
    M720_PTMFHANDLER *handler = fn_1_14F80(sizeof(M720_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_160;
        handler->vtbl = lbl_1_data_330;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1F394(disp, (M720_EVHANDLER *)handler, key);
}

void fn_1_577C(M720_EVDISPATCH *disp, M720_BOUND *bound, s32 key)
{
    M720_PTMFHANDLER *handler = fn_1_14F80(sizeof(M720_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_160;
        handler->vtbl = lbl_1_data_320;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1F394(disp, (M720_EVHANDLER *)handler, key);
}

M720_PTMFHANDLER *fn_1_582C(M720_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_320;
        if (handler) {
            handler->vtbl = lbl_1_data_160;
        }
        if (del > 0) {
            fn_1_15080(handler);
        }
    }
    return handler;
}

M720_PTMFHANDLER *fn_1_5898(M720_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_330;
        if (handler) {
            handler->vtbl = lbl_1_data_160;
        }
        if (del > 0) {
            fn_1_15080(handler);
        }
    }
    return handler;
}

void fn_1_5904(M720_PTMFHANDLER *handler, M720_EVMSG *msg)
{
    M720_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

void fn_1_5950(M720_PTMFHANDLER *handler, M720_EVMSG *msg)
{
    M720_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* ---- the factory ---- */

/* The factory (lbl_1_bss_20): loads the sprite animations and the stage models. */


struct M720_SHOT_s;

/* The minigame: a core with a thread that runs its script. */

M720_FACTORY *lbl_1_bss_20;

static inline ANIMDATA *M720_AnimLoad(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(anim);
    return anim;
}

static inline void M720_PtrPush(M720_VECTOR *vec, void *ptr)
{
    void *value = ptr;
    fn_1_64F8(vec, (u32 *)vec->data + vec->size, 1, (u32 *)&value);
}

ANIMDATA *fn_1_599C(u32 dataNum)
{
    return M720_AnimLoad(dataNum);
}

extern void *lbl_1_data_340[];

M720_FACTORY *fn_1_59E8(M720_FACTORY *factory)
{
    s32 num;
    s32 i;

    lbl_1_bss_20 = factory;
    fn_1_1A95C(&factory->base);
    factory->base.vtbl = lbl_1_data_340;
    M720_VecInit(&factory->anims);
    M720_VecInit(&factory->models);
    M720_PtrPush(&factory->anims, M720_AnimLoad(0x620007));
    M720_PtrPush(&factory->anims, M720_AnimLoad(0x620006));
    num = factory->models.size;
    for (i = 0; i < num; i++) {
        fn_1_2400C(((M720_MODEL **)factory->models.data)[i], 1);
    }
    fn_1_1AA64(&factory->base, 0);
    fn_1_1AA64(&factory->base, 2);
    return factory;
}
M720_VECTOR *fn_1_5B98(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_15080(vec->data);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

M720_VECTOR *fn_1_5C2C(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_15080(vec->data);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

M720_VECTOR *fn_1_5CB8(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_15080(vec->data);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

M720_VECTOR *fn_1_5D4C(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_15080(vec->data);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

M720_FACTORY *fn_1_5DD8(M720_FACTORY *factory, s16 del)
{
    void (*kill)(ANIMDATA *);
    ANIMDATA **it;
    ANIMDATA **end;

    if (factory) {
        factory->base.vtbl = lbl_1_data_340;
        kill = HuSprAnimKill;
        end = (ANIMDATA **)factory->anims.data + factory->anims.size;
        for (it = (ANIMDATA **)factory->anims.data; it != end; it++) {
            kill(*it);
        }
        fn_1_690C(&factory->models);
        if (&factory->models && &factory->models && &factory->models && M720_VecData(&factory->models)) {
            M720_VecFree(&factory->models);
        }
        if (&factory->anims && &factory->anims && &factory->anims && M720_VecData(&factory->anims)) {
            M720_VecFree(&factory->anims);
        }
        fn_1_1A978(&factory->base, 0);
        if (factory) {
            lbl_1_bss_20 = NULL;
        }
        if (del > 0) {
            fn_1_15080(factory);
        }
    }
    return factory;
}

static const HuVecF lbl_1_rodata_4A8 = { 0.0f, 4500.0f, 0.1f };
static const HuVecF lbl_1_rodata_4B4 = { 0.0f, 0.0f, 0.0f };
static const GXColor lbl_1_rodata_4C0 = { 0xFF, 0xFF, 0xFF, 0xFF };

/* Loads the stage and its water, sets up the shadow and makes the two backdrops. */
void fn_1_5F64(M720_FACTORY *factory)
{
    M720_MODEL *model;
    HuVecF lightPos;
    HuVecF target;
    GXColor color;
    HuVecF dir;
    HuVecF pos;
    HuVecF up;
    void *obj;

    model = fn_1_14F80(sizeof(M720_MODEL));
    if (model) {
        model = fn_1_23B60(model, 0x620000);
    }
    fn_1_244C4(model, 0);
    fn_1_243A0(model, 2);
    fn_1_243D8(model, 1);
    M720_PtrPush(&factory->models, model);
    model = fn_1_14F80(sizeof(M720_MODEL));
    if (model) {
        model = fn_1_23B60(model, 0x620008);
    }
    fn_1_243A0(model, 0);
    fn_1_2400C(model, 0x40000001);
    M720_PtrPush(&factory->models, model);
    Hu3DBGColorSet(0, 0, 0);
    lightPos = lbl_1_rodata_4A8;
    target = lbl_1_rodata_4B4;
    color = lbl_1_rodata_4C0;
    PSVECSubtract(&target, &lightPos, &dir);
    PSVECNormalize(&dir, &dir);
    Hu3DShadowMultiCreate(1.0f, 100.0f, 100000.0f, 1);
    PSVECScale(&dir, &pos, -100000.0f);
    PSVECAdd(&pos, &target, &pos);
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Hu3DShadowMultiPosSet(&pos, &up, &target, 1);
    Hu3DShadowMultiColSet(0, 0, 0x40, 1);
    Hu3DShadowMultiTPLvlSet(0.4f, 1);
    Hu3DShadowMultiSizeSet(0x80, 1);
    obj = fn_1_14F80(0x96060);
    if (obj) {
        obj = fn_1_89EC(obj, *(ANIMDATA **)factory->anims.data);
    }
    obj = fn_1_14F80(0x96060);
    if (obj) {
        obj = fn_1_9334(obj, *(ANIMDATA **)factory->anims.data);
    }
}

/* The players: the first is the one who drops the crushers. */
void fn_1_6240(M720_FACTORY *factory)
{
    s32 order[4];
    s32 i;

    fn_1_FDE8(order);
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            void *dropper = fn_1_14F80(0x7C);
            if (dropper) {
                dropper = fn_1_DCB8(dropper, i, order[i]);
            }
        }
        else {
            M720_GPLAYER *player = fn_1_14F80(sizeof(M720_GPLAYER));
            if (player) {
                player = fn_1_C8(player, i, order[i]);
            }
        }
    }
}

/* The nine crushers, the two (fn_1_F19C) and the B208 object. */
void fn_1_62FC(M720_FACTORY *factory)
{
    s32 i;
    void *obj;

    for (i = 0; i < 9; i++) {
        obj = fn_1_14F80(sizeof(M720_CRUSHER));
        if (obj) {
            obj = fn_1_26DC(obj, 0x620003, i, ((ANIMDATA **)factory->anims.data)[1]);
        }
    }
    for (i = 0; i < 2; i++) {
        obj = fn_1_14F80(0x58);
        if (obj) {
            obj = fn_1_F19C(obj, 0x62000A, i);
        }
    }
    obj = fn_1_14F80(0x44);
    if (obj) {
        obj = fn_1_B208(obj, 0x620002);
    }
}

void fn_1_63EC(M720_FACTORY *factory) { }

void fn_1_63F0(M720_FACTORY *factory) { }

void fn_1_63F4(M720_FACTORY *factory, M720_EVMSG *msg)
{
    switch (msg->ch) {
        case 0:
            fn_1_646C(factory, msg);
            break;
        case 2:
            fn_1_6470(factory, msg);
            break;
    }
}

void fn_1_646C(M720_FACTORY *factory, M720_EVMSG *msg) { }

void fn_1_6470(M720_FACTORY *factory, M720_EVMSG *msg) { }

M720_VECTOR *fn_1_6474(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M720_VecData(vec)) {
            M720_VecFree(vec);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

void fn_1_64F8(M720_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M720_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}

void *fn_1_68B0(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_20 = NULL;
        if (del > 0) {
            fn_1_15080(obj);
        }
    }
    return obj;
}

/* Deletes the models. */
void fn_1_690C(M720_VECTOR *vec)
{
    M720_MODEL **it = (M720_MODEL **)vec->data;
    M720_MODEL **end = (M720_MODEL **)vec->data + vec->size;
    M720_MODEL *model;

    while (it != end) {
        model = *it++;
        if (model) {
            if (model) {
                fn_1_23FC4(model, -1);
            }
            fn_1_15080(model);
        }
    }
    vec->size = 0;
}

/* ---- the game ---- */

extern void *lbl_1_data_388[];

M720_GAME *fn_1_69A8(M720_GAME *game)
{
    M720_TIMER *timer;
    M720_WORLD *world;

    fn_1_22F0C(&game->core);
    fn_1_2934C(&game->thread, 0x10000);
    game->core.vtbl = lbl_1_data_388;
    game->thread.vtbl = lbl_1_data_388 + 6;
    game->lastSecs = 0;
    game->shot = NULL;
    timer = fn_1_14F80(sizeof(M720_TIMER));
    if (timer) {
        timer = fn_1_299F4(timer, 0);
    }
    game->timer = timer;
    world = fn_1_14F80(sizeof(M720_WORLD));
    if (world) {
        fn_1_1A230(&world->events);
        fn_1_1FFD8(&world->man);
        fn_1_59E8(&world->factory);
    }
    game->world = world;
    fn_1_29B58(game->timer, 50.0f, 420.0f);
    fn_1_286AC(OSGetTick());
    fn_1_10FE4(1, 0x30, 0x50, 1.2f);
    fn_1_10FB4(0x68, 0x7F, 100.0f, 1.0f);
    return game;
}

M720_GAME *fn_1_6AF4(M720_GAME *game, s16 del)
{
    M720_WORLD *world;

    if (game) {
        game->core.vtbl = lbl_1_data_388;
        game->thread.vtbl = lbl_1_data_388 + 6;
        if (&game->world) {
            world = game->world;
            if (world) {
                fn_1_5DD8(&world->factory, -1);
                fn_1_200E8(&world->man, -1);
                fn_1_1A304(&world->events, -1);
                fn_1_15080(world);
            }
        }
        if (&game->timer) {
            fn_1_29A8C(game->timer, 1);
        }
        if (&game->shot) {
            fn_1_F89C(game->shot, 1);
        }
        fn_1_293C8(&game->thread, 0);
        fn_1_22F90(&game->core, 0);
        if (del > 0) {
            fn_1_15080(game);
        }
    }
    return game;
}

/* Builds the objects. */
void fn_1_6BF0(M720_GAME *game)
{
    M720_FACTORY *factory = lbl_1_bss_20;
    void *obj;

    fn_1_5F64(factory);
    fn_1_62FC(factory);
    obj = fn_1_14F80(0x38);
    if (obj) {
        obj = fn_1_AE10(obj);
    }
    fn_1_63EC(factory);
    fn_1_63F0(factory);
    fn_1_6240(factory);
    obj = fn_1_14F80(0xF0);
    if (obj) {
        obj = fn_1_9D18(obj);
    }
    obj = fn_1_14F80(0x150);
    if (obj) {
        obj = fn_1_73B0(obj);
    }
    obj = fn_1_14F80(0x38);
    if (obj) {
        obj = fn_1_A63C(obj);
    }
    obj = fn_1_14F80(0x3C);
    if (obj) {
        obj = fn_1_B81C(obj);
    }
    obj = fn_1_14F80(0x2C);
    if (obj) {
        obj = fn_1_C048(obj);
    }
}

void fn_1_6D18(M720_GAME *game)
{
    fn_1_29474(&game->thread, 0);
    fn_1_1A408();
    fn_1_2059C();
    MgActorExec();
}

/* The script: event 0 with p1 0..4 marks each stage of the game. */
void fn_1_6D54(M720_GAME *game)
{
    s32 se;
    struct M720_SHOT_s *shot;
    s32 stream;
    s32 i;
    s32 out;

    se = HuAudFXPlay(0x594);
    shot = fn_1_14F80(8);
    if (shot) {
        shot = fn_1_F710(shot);
    }
    if (game->shot != shot) {
        fn_1_F89C(game->shot, 1);
        game->shot = shot;
    }
    fn_1_23828();
    fn_1_1AD7C(0, 0, 0.0f);
    for (i = 0; i < 240; i++) {
        fn_1_294F8(&game->thread, 0);
    }
    stream = HuAudBGMPlay(0x38);
    fn_1_2348C();
    while (!fn_1_2354C()) {
        fn_1_294F8(&game->thread, 0);
    }
    fn_1_1AD7C(0, 1, 0.0f);
    fn_1_29AE0(game->timer, 1800, 0, 0);
    fn_1_29C88(game->timer, 1);
    while (!fn_1_6FA0(game)) {
        fn_1_294F8(&game->thread, 0);
    }
    HuAudSStreamFadeOut(stream, 1000);
    fn_1_1AD7C(0, 3, 0.0f);
    fn_1_29D3C(game->timer);
    fn_1_234EC();
    while (!fn_1_7100(game)) {
        fn_1_294F8(&game->thread, 0);
    }
    for (i = 0; i < 120.0; i++) {
        fn_1_294F8(&game->thread, 0);
    }
    HuAudJinglePlay(0x68);
    out = fn_1_7170(game);
    fn_1_1AAB8(0, 4, (s32)&out, 0.0f);
    fn_1_235C8();
    for (i = 0; i < 240; i++) {
        fn_1_294F8(&game->thread, 0);
    }
    HuAudFXStop(se);
    fn_1_23880();
    while (TRUE) {
        fn_1_294F8(&game->thread, -1);
    }
}

float lbl_1_bss_44;
s8 lbl_1_bss_48;

/* TRUE when the time is up or all three players are out; the last seconds are announced
   once at 29 seconds. */
u8 fn_1_6FA0(M720_GAME *game)
{
    M720_BOARD *board;
    s32 out;
    s32 i;

    if (!lbl_1_bss_48) {
        lbl_1_bss_44 = 0.0f;
        lbl_1_bss_48 = 1;
    }
    lbl_1_bss_44 = lbl_1_bss_44 + 0.016666666666666666;
    if (fn_1_29DD4(game->timer)) {
        return TRUE;
    }
    if (!game->lastSecs && lbl_1_bss_44 >= 29.0f) {
        fn_1_1AD7C(0, 2, 0.0f);
        game->lastSecs = 1;
    }
    out = 0;
    board = lbl_1_bss_14;
    for (i = 0; i < 3; i++) {
        if (!board->alive[i]) {
            out++;
        }
    }
    if (out == 3) {
        return TRUE;
    }
    return FALSE;
}

/* TRUE once all three players have finished. */
u8 fn_1_7100(M720_GAME *game)
{
    M720_BOARD *board = lbl_1_bss_14;
    s32 i;

    for (i = 0; i < 3; i++) {
        if (!board->done[i]) {
            return FALSE;
        }
    }
    return TRUE;
}

/* How many players are out. */
s32 fn_1_7170(M720_GAME *game)
{
    s32 out = 0;
    M720_BOARD *board = lbl_1_bss_14;
    s32 i;

    for (i = 0; i < 3; i++) {
        if (!board->alive[i]) {
            out++;
        }
    }
    return out;
}

void fn_1_71E0(M720_GAME *game) { }

M720_WORLD **fn_1_71E4(M720_WORLD **owner, s16 del)
{
    M720_WORLD *world;

    if (owner) {
        world = *owner;
        if (world) {
            fn_1_5DD8(&world->factory, -1);
            fn_1_200E8(&world->man, -1);
            fn_1_1A304(&world->events, -1);
            fn_1_15080(world);
        }
        if (del > 0) {
            fn_1_15080(owner);
        }
    }
    return owner;
}

M720_TIMER **fn_1_7270(M720_TIMER **owner, s16 del)
{
    if (owner) {
        fn_1_29A8C(*owner, 1);
        if (del > 0) {
            fn_1_15080(owner);
        }
    }
    return owner;
}

struct M720_SHOT_s **fn_1_72C8(struct M720_SHOT_s **owner, s16 del)
{
    if (owner) {
        fn_1_F89C(*owner, 1);
        if (del > 0) {
            fn_1_15080(owner);
        }
    }
    return owner;
}

s32 lbl_1_bss_38;
s32 lbl_1_bss_3C;
s32 lbl_1_bss_40;

void fn_1_7320(void)
{
    lbl_1_bss_38 = fn_1_26D4(2);
    lbl_1_bss_3C = fn_1_26C0(3.5);
    lbl_1_bss_40 = fn_1_26C0(3.5);
}

#ifdef __MWERKS__
asm void fn_1_73A0(M720_THREAD *thread)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_6D54
}

asm M720_GAME *fn_1_73A8(M720_THREAD *thread, s16 del)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_6AF4
}
#else
void fn_1_73A0(M720_THREAD *thread)
{
    fn_1_6D54((M720_GAME *)((u8 *)thread - 0x30));
}

M720_GAME *fn_1_73A8(M720_THREAD *thread, s16 del)
{
    return fn_1_6AF4((M720_GAME *)((u8 *)thread - 0x30), del);
}
#endif

/* Crusher states and handlers. */
M720_PTMF lbl_1_data_170 = { 0, -1, fn_1_32B4 };
M720_PTMF lbl_1_data_17C = { 0, -1, fn_1_32B8 };
M720_PTMF lbl_1_data_188 = { 0, -1, fn_1_32FC };
M720_PTMF lbl_1_data_194 = { 0, -1, fn_1_3308 };
M720_PTMF lbl_1_data_1A0 = { 0, -1, fn_1_338C };
M720_PTMF lbl_1_data_1AC = { 0, -1, fn_1_2E44 };
M720_PTMF lbl_1_data_1B8 = { 0, -1, fn_1_2E44 };
M720_PTMF lbl_1_data_1C4 = { 0, -1, fn_1_2E48 };
M720_PTMF lbl_1_data_1D0 = { 0, -1, fn_1_2E48 };
M720_PTMF lbl_1_data_1DC = { 0, -1, fn_1_2E4C };
M720_PTMF lbl_1_data_1E8 = { 0, -1, fn_1_2E44 };
M720_PTMF lbl_1_data_1F4 = { 0, -1, fn_1_2E4C };
void *lbl_1_data_200[] = { NULL, NULL, NULL, NULL, fn_1_368C, fn_1_3684, fn_1_2DF0, fn_1_2CC8 };
void *lbl_1_data_220[] = { NULL, NULL, fn_1_35CC, fn_1_3638 };
/* Computer controller states. */
M720_PTMF lbl_1_data_230 = { 0, -1, fn_1_4EE0 };
M720_PTMF lbl_1_data_23C = { 0, -1, fn_1_4F24 };
M720_PTMF lbl_1_data_248 = { 0, -1, fn_1_4290 };
M720_PTMF lbl_1_data_254 = { 0, -1, fn_1_4290 };
M720_PTMF lbl_1_data_260 = { 0, -1, fn_1_4294 };
M720_PTMF lbl_1_data_26C = { 0, -1, fn_1_4290 };
/* Dropping controller states. */
M720_PTMF lbl_1_data_278 = { 0, -1, fn_1_54B0 };
M720_PTMF lbl_1_data_284 = { 0, -1, fn_1_55A0 };
M720_PTMF lbl_1_data_290 = { 0, -1, fn_1_52E4 };
M720_PTMF lbl_1_data_29C = { 0, -1, fn_1_52E8 };
M720_PTMF lbl_1_data_2A8 = { 0, -1, fn_1_52E4 };
void *lbl_1_data_2B4[] = { NULL, NULL, fn_1_521C, fn_1_5294 };
void *lbl_1_data_2C4[] = { NULL, NULL, fn_1_416C, fn_1_41F0, fn_1_55E4 };
void *lbl_1_data_2D8[] = { NULL, NULL, fn_1_55E8, fn_1_3C04, fn_1_55E4 };
void *lbl_1_data_2EC[] = { NULL, NULL, fn_1_5660, fn_1_38D0 };
void *lbl_1_data_2FC[] = { NULL, NULL, fn_1_37D4, NULL, fn_1_55E4 };
void *lbl_1_data_310[] = { NULL, NULL, fn_1_36A8, NULL };
void *lbl_1_data_320[] = { NULL, NULL, fn_1_582C, fn_1_5904 };
void *lbl_1_data_330[] = { NULL, NULL, fn_1_5898, fn_1_5950 };
void *lbl_1_data_340[] = { NULL, NULL, fn_1_5DD8, fn_1_63F4 };
void *lbl_1_data_388[] = { NULL, NULL, fn_1_6AF4, fn_1_6BF0, fn_1_6D18, fn_1_71E0, NULL, NULL, fn_1_73A8, fn_1_73A0,
    fn_1_6D54, NULL };
/* ---- part 3: the board, the shadow marks and the water (7360-9CD8) ---- */

struct M720_DROPPER_s;

/* What the game knows of its players and crushers (0x150; event id 9, vtbl lbl_1_data_3B8;
   lbl_1_bss_14): copied from the three players, the one who drops the crushers and the nine
   crushers every frame. */

M720_BOARD *lbl_1_bss_14;

extern void *lbl_1_data_3B8[];

M720_BOARD *fn_1_73B0(M720_BOARD *board)
{
    fn_1_1FE90(&board->listener, 9);
    lbl_1_bss_14 = board;
    board->listener.vtbl = lbl_1_data_3B8;
    M720_VecInit(&board->players);
    M720_VecInit(&board->droppers);
    M720_VecInit(&board->crushers);
    fn_1_7984(board);
    fn_1_7C14(board);
    fn_1_7D2C(board);
    return board;
}
M720_VECTOR *fn_1_7490(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_15080(vec->data);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

M720_VECTOR *fn_1_7524(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_15080(vec->data);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

M720_VECTOR *fn_1_75B0(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_15080(vec->data);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

M720_VECTOR *fn_1_7644(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_15080(vec->data);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

M720_VECTOR *fn_1_76D0(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_15080(vec->data);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

M720_VECTOR *fn_1_7764(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_15080(vec->data);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

M720_BOARD *fn_1_77F0(M720_BOARD *board, s16 del)
{
    if (board) {
        board->listener.vtbl = lbl_1_data_3B8;
        if (&board->crushers && &board->crushers && &board->crushers && M720_VecData(&board->crushers)) {
            M720_VecFree(&board->crushers);
        }
        if (&board->droppers && &board->droppers && &board->droppers && M720_VecData(&board->droppers)) {
            M720_VecFree(&board->droppers);
        }
        if (&board->players && &board->players && &board->players && M720_VecData(&board->players)) {
            M720_VecFree(&board->players);
        }
        if (&board->slot) {
            lbl_1_bss_14 = NULL;
        }
        fn_1_1FF6C(&board->listener, 0);
        if (del > 0) {
            fn_1_15080(board);
        }
    }
    return board;
}

void fn_1_7944(M720_BOARD *board)
{
    fn_1_7EB8(board);
    fn_1_7FCC(board);
    fn_1_807C(board);
}

static inline void M720_BoardPlayers(M720_BOARD *board, u8 add)
{
    M720_VECTOR list;
    s32 i;
    M720_VecInit(&list);
    fn_1_20ADC(3, &list);
    for (i = 0; i < 3; i++) {
        M720_GPLAYER *player = ((M720_GPLAYER **)list.data)[i];
        board->slot[i] = player->slot;
        board->pos[i] = player->pos;
        board->alive[i] = player->alive;
        board->done[i] = player->done;
        if (add) {
            fn_1_64F8(&board->players, (u32 *)board->players.data + board->players.size, 1, (u32 *)&player);
        }
    }
    if (list.data) {
        fn_1_15080(list.data);
    }
}

static inline void M720_BoardDropper(M720_BOARD *board, u8 add)
{
    M720_VECTOR list;
    struct M720_DROPPER_s *dropper;
    M720_VecInit(&list);
    fn_1_20ADC(2, &list);
    dropper = ((struct M720_DROPPER_s **)list.data)[0];
    board->dropperCom = dropper->com != 0;
    board->dropperNo = dropper->playerNo;
    board->dropperChar = dropper->charNo;
    board->dropperDone = dropper->done;
    if (add) {
        fn_1_64F8(&board->droppers, (u32 *)board->droppers.data + board->droppers.size, 1, (u32 *)&dropper);
    }
    if (list.data) {
        fn_1_15080(list.data);
    }
}

/* The crushers register with their listener, 0x10 into them. */
static inline void M720_BoardCrushers(M720_BOARD *board, u8 add)
{
    M720_VECTOR list;
    s32 i;
    M720_VecInit(&list);
    fn_1_20ADC(5, &list);
    for (i = 0; i < 9; i++) {
        M720_LISTENER *listener = ((M720_LISTENER **)list.data)[i];
        M720_CRUSHER *crusher = listener ? (M720_CRUSHER *)((u8 *)listener - 0x10) : NULL;
        board->crushPos[i] = crusher->pos;
        board->crushUnk[i] = crusher->unk4C;
        board->crushPhase[i] = crusher->phase;
        board->crushFrames[i] = crusher->frames;
        if (add) {
            fn_1_64F8(&board->crushers, (u32 *)board->crushers.data + board->crushers.size, 1, (u32 *)&crusher);
        }
    }
    if (list.data) {
        fn_1_15080(list.data);
    }
}

void fn_1_7984(M720_BOARD *board)
{
    M720_BoardPlayers(board, 1);
}
M720_VECTOR *fn_1_7AF4(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_15080(vec->data);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

M720_VECTOR *fn_1_7B88(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_15080(vec->data);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

void fn_1_7C14(M720_BOARD *board)
{
    M720_BoardDropper(board, 1);
}

void fn_1_7D2C(M720_BOARD *board)
{
    M720_BoardCrushers(board, 1);
}

void fn_1_7EB8(M720_BOARD *board)
{
    M720_BoardPlayers(board, 0);
}

void fn_1_7FCC(M720_BOARD *board)
{
    M720_BoardDropper(board, 0);
}

void fn_1_807C(M720_BOARD *board)
{
    M720_BoardCrushers(board, 0);
}

/* One of the three players, or NULL past them. */
M720_GPLAYER *fn_1_81A8(M720_BOARD *board, s32 i)
{
    if (i > 3) {
        return NULL;
    }
    return *fn_1_8208(&board->players, i);
}

M720_GPLAYER **fn_1_8208(M720_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M720_STDERR, "vector::at index out of range");
        fn_800F6464();
    }
    return (M720_GPLAYER **)vec->data + i;
}

void *fn_1_8280(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_14 = NULL;
        if (del > 0) {
            fn_1_15080(obj);
        }
    }
    return obj;
}

/* A shadow mark on the floor (0x30; event id 9, hook vtbl at 0x14): a flat sprite under a
   crusher. Not made by this game. */

extern void *lbl_1_data_420[];
extern void *lbl_1_data_444[];

M720_SHADOW *fn_1_82DC(M720_SHADOW *shadow, ANIMDATA *anim, HuVecF *pos)
{
    float z;
    float x;

    fn_1_1FE90(&shadow->listener, 9);
    fn_1_22424(&shadow->hook);
    shadow->listener.vtbl = lbl_1_data_444;
    shadow->hook.vtbl = lbl_1_data_444 + 4;
    shadow->listener.vtbl = lbl_1_data_420;
    shadow->hook.vtbl = lbl_1_data_420 + 4;
    shadow->anim = anim;
    z = pos->z;
    x = pos->x;
    shadow->pos.x = x;
    shadow->pos.y = 0.1f;
    shadow->pos.z = z;
    shadow->scale = 1.0f;
    shadow->alpha = 1.0f;
    fn_1_243A0(&shadow->hook.model, 3);
    return shadow;
}

M720_SHADOW *fn_1_83EC(M720_SHADOW *shadow, s16 del)
{
    if (shadow) {
        shadow->listener.vtbl = lbl_1_data_420;
        shadow->hook.vtbl = lbl_1_data_420 + 4;
        if (shadow) {
            shadow->listener.vtbl = lbl_1_data_444;
            shadow->hook.vtbl = lbl_1_data_444 + 4;
            fn_1_22478(&shadow->hook, 0);
        }
        fn_1_1FF6C(&shadow->listener, 0);
        if (del > 0) {
            fn_1_15080(shadow);
        }
    }
    return shadow;
}

void fn_1_8490(M720_SHADOW *shadow) { }

static const GXColor lbl_1_rodata_650 = { 0x00, 0x00, 0x40, 0x80 };

/* Draws the mark as a square on the floor. */
void fn_1_8494(M720_SHADOW *shadow, Mtx *view)
{
    Mtx mtx;
    GXColor color;
    GXColor color2;

    PSMTXTrans(mtx, shadow->pos.x, shadow->pos.y, shadow->pos.z);
    mtxScaleCat(mtx, shadow->scale, shadow->scale, shadow->scale);
    PSMTXConcat(*view, mtx, mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    HuSprTexLoad(shadow->anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    color = lbl_1_rodata_650;
    color.a = color.a * shadow->alpha;
    color2 = color;
    GXSetTevColor(GX_TEVREG0, color2);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT0, GX_DF_CLAMP, GX_AF_SPOT);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-90.0f, 0.0f, -90.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(90.0f, 0.0f, -90.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(90.0f, 0.0f, 90.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(-90.0f, 0.0f, 90.0f);
    GXTexCoord2f32(0.0f, 1.0f);
}

/* Moves the mark under pos. */
void fn_1_88C4(M720_SHADOW *shadow, HuVecF *pos)
{
    float z = pos->z;
    float x = pos->x;
    HuVecF *at;

    shadow->pos.x = x;
    shadow->pos.y = 0.5f;
    shadow->pos.z = z;
    at = &shadow->pos;
    shadow->pos = *at;
}

/* The shadow's hook methods, called with the hook (0x10 into it). */
#ifdef __MWERKS__
asm M720_SHADOW *fn_1_8954(M720_HOOKOBJ *hook, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_896C
}

asm void fn_1_895C(M720_HOOKOBJ *hook, Mtx *view)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_8494
}

asm M720_SHADOW *fn_1_8964(M720_HOOKOBJ *hook, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_83EC
}
#else
M720_SHADOW *fn_1_8954(M720_HOOKOBJ *hook, s16 del)
{
    return fn_1_896C((M720_SHADOW *)((u8 *)hook - 0x10), del);
}

void fn_1_895C(M720_HOOKOBJ *hook, Mtx *view)
{
    fn_1_8494((M720_SHADOW *)((u8 *)hook - 0x10), view);
}

M720_SHADOW *fn_1_8964(M720_HOOKOBJ *hook, s16 del)
{
    return fn_1_83EC((M720_SHADOW *)((u8 *)hook - 0x10), del);
}
#endif

/* The base of the shadow mark (vtbl lbl_1_data_444). */
M720_SHADOW *fn_1_896C(M720_SHADOW *shadow, s16 del)
{
    if (shadow) {
        shadow->listener.vtbl = lbl_1_data_444;
        shadow->hook.vtbl = lbl_1_data_444 + 4;
        fn_1_22478(&shadow->hook, 0);
        fn_1_1FF6C(&shadow->listener, 0);
        if (del > 0) {
            fn_1_15080(shadow);
        }
    }
    return shadow;
}

/* The water (0x96060; event id 8): a copy of the screen drawn back over a box, warped by a
   scrolling sprite. There are two, with their own box, colour and warp. */

/* A box from min to max. */

extern void *lbl_1_data_4A8[];
extern void *lbl_1_data_498[];

static inline void M720_WaterInit(M720_WATER *water, ANIMDATA *anim, HU3D_MODEL_HOOK hook, void **vtbl, s16 layer)
{
    fn_1_1FE90(&water->listener, 8);
    fn_1_23C44(&water->model, hook);
    water->listener.vtbl = vtbl;
    water->anim = anim;
    fn_1_243A0(&water->model, layer);
    fn_1_2454C(&water->model, water);
    GXInitTexObj(&water->tex, water->screen, 640, 480, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&water->tex, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    water->scrollX = 0.0f;
    water->scrollY = 0.0f;
    water->unk9604C = 0.0f;
}

static inline void M720_WaterScroll(M720_WATER *water, float speed)
{
    water->scrollY = water->scrollY + speed;
    if (water->scrollY > 1.0f) {
        water->scrollY = water->scrollY - 1.0f;
    }
}

/* Copies the screen into the water's texture and loads it with the warp. */
static inline void M720_WaterCopy(M720_WATER *water)
{
    GXSetTexCopySrc(0, 0, 640, 480);
    GXSetTexCopyDst(640, 480, GX_TF_RGB565, GX_FALSE);
    GXCopyTex(water->screen, GX_FALSE);
    GXLoadTexObj(&water->tex, GX_TEXMAP0);
    HuSprTexLoad(water->anim, 0, GX_TEXMAP1, GX_REPEAT, GX_REPEAT, GX_LINEAR);
}


M720_WATER *fn_1_89EC(M720_WATER *water, ANIMDATA *anim)
{
    M720_WaterInit(water, anim, fn_1_8CD0, lbl_1_data_4A8, 1);
    return water;
}

M720_MODEL *fn_1_8B08(M720_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            fn_1_23FC4(model, -1);
        }
        if (del > 0) {
            fn_1_15080(model);
        }
    }
    return model;
}

M720_WATER *fn_1_8B68(M720_WATER *water, s16 del)
{
    if (water) {
        water->listener.vtbl = lbl_1_data_4A8;
        if (&water->model && &water->model) {
            fn_1_23FC4(&water->model, -1);
        }
        fn_1_1FF6C(&water->listener, 0);
        if (del > 0) {
            fn_1_15080(water);
        }
    }
    return water;
}

void fn_1_8BF0(M720_WATER *water)
{
    M720_WaterScroll(water, 0.0005f);
}

void fn_1_8C48(M720_WATER *water)
{
    M720_WaterCopy(water);
}

void fn_1_8CD0(HU3D_MODEL *model, Mtx *mtx)
{
    fn_1_8D08(model->hookData, mtx);
}

static const M720_BOX lbl_1_rodata_67C = { { -2000.0f, -500.0f, -2000.0f }, { 2000.0f, -500.0f, 1500.0f } };
static const GXColor lbl_1_rodata_694 = { 0x28, 0x28, 0x50, 0xE0 };
f32 lbl_1_data_468[2][3] = { { 0.05f, 0.0f, 0.0f }, { 0.0f, 0.05f, 0.0f } };

/* The water below the stage. */
void fn_1_8D08(M720_WATER *water, Mtx *view)
{
    HU3D_CAMERA *camera;
    Mtx texM;
    Mtx mtx;
    Mtx scroll;
    GXColor color;

    GXLoadPosMtxImm(*view, GX_PNMTX0);
    camera = Hu3DCamera;
    GXSetNumTexGens(2);
    C_MTXLightPerspective(texM, camera->fov, camera->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXConcat(texM, *view, mtx);
    GXLoadTexMtxImm(mtx, GX_TEXMTX0, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    M720_WaterCopy(water);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT0, GX_DF_CLAMP, GX_AF_SPOT);
    GXSetNumTevStages(1);
    color = lbl_1_rodata_694;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    PSMTXTrans(scroll, water->scrollX, water->scrollY, 0.0f);
    GXLoadTexMtxImm(scroll, GX_TEXMTX1, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
    GXSetNumIndStages(1);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_1);
    GXSetTevIndWarp(GX_TEVSTAGE1, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_1);
    GXSetIndTexMtx(GX_ITM_1, lbl_1_data_468, 0);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_COPY);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(lbl_1_rodata_67C.min.x, lbl_1_rodata_67C.min.y, lbl_1_rodata_67C.min.z);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(lbl_1_rodata_67C.max.x, lbl_1_rodata_67C.min.y, lbl_1_rodata_67C.min.z);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(lbl_1_rodata_67C.max.x, lbl_1_rodata_67C.max.y, lbl_1_rodata_67C.max.z);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(lbl_1_rodata_67C.min.x, lbl_1_rodata_67C.max.y, lbl_1_rodata_67C.max.z);
    GXTexCoord2f32(1.0f, 0.0f);
    GXSetNumIndStages(0);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevDirect(GX_TEVSTAGE1);
    GXSetTevDirect(GX_TEVSTAGE2);
    GXSetTexCoordScaleManually(GX_TEXCOORD0, GX_FALSE, 0, 0);
    GXSetTexCoordScaleManually(GX_TEXCOORD1, GX_FALSE, 0, 0);
    GXSetTexCoordScaleManually(GX_TEXCOORD2, GX_FALSE, 0, 0);
}

M720_WATER *fn_1_9334(M720_WATER *water, ANIMDATA *anim)
{
    M720_WaterInit(water, anim, fn_1_95DC, lbl_1_data_498, 6);
    water->scrollY = fn_1_287C0(0.0f, 1.0f);
    return water;
}

M720_WATER *fn_1_9474(M720_WATER *water, s16 del)
{
    if (water) {
        water->listener.vtbl = lbl_1_data_498;
        if (&water->model && &water->model) {
            fn_1_23FC4(&water->model, -1);
        }
        fn_1_1FF6C(&water->listener, 0);
        if (del > 0) {
            fn_1_15080(water);
        }
    }
    return water;
}

void fn_1_94FC(M720_WATER *water)
{
    M720_WaterScroll(water, 0.001f);
}

void fn_1_9554(M720_WATER *water)
{
    M720_WaterCopy(water);
}

void fn_1_95DC(HU3D_MODEL *model, Mtx *mtx)
{
    fn_1_9614(model->hookData, mtx);
}

static const M720_BOX lbl_1_rodata_6A4 = { { -1500.0f, 0.0f, -2000.0f }, { 1500.0f, 5.0f, 1000.0f } };
static const GXColor lbl_1_rodata_6BC = { 0x28, 0x28, 0x50, 0xE0 };
f32 lbl_1_data_480[2][3] = { { 0.005f, 0.0f, 0.0f }, { 0.0f, 0.005f, 0.0f } };

/* The water on the stage, in front. */
void fn_1_9614(M720_WATER *water, Mtx *view)
{
    HU3D_CAMERA *camera;
    Mtx texM;
    Mtx mtx;
    Mtx scroll;
    GXColor color;

    GXLoadPosMtxImm(*view, GX_PNMTX0);
    camera = Hu3DCamera;
    GXSetNumTexGens(2);
    C_MTXLightPerspective(texM, camera->fov, camera->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXConcat(texM, *view, mtx);
    GXLoadTexMtxImm(mtx, GX_TEXMTX0, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    M720_WaterCopy(water);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT0, GX_DF_CLAMP, GX_AF_SPOT);
    GXSetNumTevStages(1);
    color = lbl_1_rodata_6BC;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    PSMTXTrans(scroll, water->scrollX, water->scrollY, 0.0f);
    GXLoadTexMtxImm(scroll, GX_TEXMTX1, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
    GXSetNumIndStages(1);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_1);
    GXSetTevIndWarp(GX_TEVSTAGE1, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_1);
    GXSetIndTexMtx(GX_ITM_1, lbl_1_data_480, 0);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_COPY);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(lbl_1_rodata_6A4.min.x, lbl_1_rodata_6A4.min.y, lbl_1_rodata_6A4.min.z);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(lbl_1_rodata_6A4.max.x, lbl_1_rodata_6A4.min.y, lbl_1_rodata_6A4.min.z);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(lbl_1_rodata_6A4.max.x, lbl_1_rodata_6A4.max.y, lbl_1_rodata_6A4.max.z);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(lbl_1_rodata_6A4.min.x, lbl_1_rodata_6A4.max.y, lbl_1_rodata_6A4.max.z);
    GXTexCoord2f32(1.0f, 0.0f);
    GXSetNumIndStages(0);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevDirect(GX_TEVSTAGE1);
    GXSetTevDirect(GX_TEVSTAGE2);
    GXSetTexCoordScaleManually(GX_TEXCOORD0, GX_FALSE, 0, 0);
    GXSetTexCoordScaleManually(GX_TEXCOORD1, GX_FALSE, 0, 0);
    GXSetTexCoordScaleManually(GX_TEXCOORD2, GX_FALSE, 0, 0);
}

void ObjectSetup(void)
{
    M720_GAME *game = fn_1_14F80(sizeof(M720_GAME));
    M720_GAME *made;
    if (game) {
        game = fn_1_69A8(game);
    }
    made = game;
    fn_1_2311C(&made->core);
}

s32 lbl_1_bss_50;
s32 lbl_1_bss_54;
s32 lbl_1_bss_58;

void fn_1_9C98(void)
{
    lbl_1_bss_50 = fn_1_26D4(2);
    lbl_1_bss_54 = fn_1_26C0(3.5);
    lbl_1_bss_58 = fn_1_26C0(3.5);
}

void *lbl_1_data_3B8[] = { NULL, NULL, fn_1_77F0, fn_1_7944 };
void *lbl_1_data_420[] = { NULL, NULL, fn_1_83EC, fn_1_8490, NULL, NULL, fn_1_8964, fn_1_895C, fn_1_8494 };
void *lbl_1_data_444[] = { NULL, NULL, fn_1_896C, NULL, NULL, NULL, fn_1_8954, NULL, NULL };
void *lbl_1_data_498[] = { NULL, NULL, fn_1_9474, fn_1_94FC };
void *lbl_1_data_4A8[] = { NULL, NULL, fn_1_8B68, fn_1_8BF0 };
/* ---- part 4: the camera, the mic, the crushers' collision, the sign, the ripples, the
   debris, the flattened players and the dropper (9CD8-F15C) ---- */

/* A stage camera that remembers the pose it started in. */

/* The stage camera (0xF0; event id 9, vtbl lbl_1_data_4E8; lbl_1_bss_10): shakes when a
   crusher lands. */

M720_STAGE *lbl_1_bss_10;

extern void *lbl_1_data_4E8[];
extern M720_PTMF lbl_1_data_4B8;
extern M720_PTMF lbl_1_data_4C4;

static inline void M720_StageBind(M720_EVDISPATCH *disp, M720_PTMF ptmf, void *obj, s32 key)
{
    M720_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_A4D4(disp, &bound, key);
}

M720_STAGE *fn_1_9D18(M720_STAGE *stage)
{
    M720_FACTORY *factory;
    M720_MODEL *model;
    M720_STAGECAM *sc;

    lbl_1_bss_10 = stage;
    fn_1_1FE90(&stage->listener, 9);
    stage->listener.vtbl = lbl_1_data_4E8;
    fn_1_19ADC(&stage->dbg);
    fn_1_1F1C0(&stage->disp, 1);
    stage->shake = 0.0f;
    M720_StageBind(&stage->disp, lbl_1_data_4B8, stage, 1);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    factory = lbl_1_bss_20;
    model = *(M720_MODEL **)fn_1_8208(&factory->models, 0);
    Hu3DCameraCreate(1);
    Hu3DModelCameraInfoSet(model->id, 1);
    sc = &stage->sc;
    Hu3DCameraPosGet(1, &sc->cam.pos, &sc->cam.up, &sc->cam.target);
    sc->basePos = sc->cam.pos;
    sc->baseTarget = sc->cam.target;
    sc->moved = 0;
    stage->saved = stage->sc;
    fn_1_164E4(&stage->dbg.cam);
    Hu3DCameraMotionOff(model->id);
    M720_SETSTATE(stage, lbl_1_data_4C4);
    return stage;
}

void fn_1_A010(M720_STAGE *stage)
{
    if (fn_1_14E38(&stage->state)) {
        M720_CALLPTMF1(stage->state, stage);
    }
    fn_1_1669C(&stage->sc.cam, 1);
}

void fn_1_A064(void *obj) { }

void fn_1_A068(M720_STAGE *stage) { }

extern M720_PTMF lbl_1_data_4D0;

/* Shaking: moves the camera's goal around its saved pose, less and less, then puts it back. */
void fn_1_A06C(M720_STAGE *stage)
{
    M720_STAGECAM *sc = &stage->sc;
    M720_STAGECAM *saved = &stage->saved;
    float z = 100.0f * fn_1_287C0(-0.5f, 0.5f);
    float x = 100.0f * fn_1_287C0(-0.5f, 0.5f);
    HuVecF offset;
    float shake;

    offset.x = x;
    offset.y = 0.0f;
    offset.z = z;
    shake = stage->shake;
    PSVECScale(&offset, &offset, shake);
    PSVECAdd(&offset, &saved->cam.pos, &sc->basePos);
    PSVECAdd(&offset, &saved->cam.target, &sc->baseTarget);
    fn_1_A2C4(stage, 0.5f);
    stage->shake = stage->shake - 0.03333333333333333;
    if (stage->shake <= 0.1f) {
        stage->sc = stage->saved;
        M720_SETSTATE(stage, lbl_1_data_4D0);
    }
}

HuVecF fn_1_A2A8(M720_STAGE *stage)
{
    return stage->sc.cam.pos;
}

/* Eases the camera toward its goal pose. */
void fn_1_A2C4(M720_STAGE *stage, float rate)
{
    M720_STAGECAM *sc = &stage->sc;
    HuVecF *pos = &sc->cam.pos;
    HuVecF *target = &sc->cam.target;
    pos->x = pos->x + rate * (sc->basePos.x - pos->x);
    pos->y = pos->y + rate * (sc->basePos.y - pos->y);
    pos->z = pos->z + rate * (sc->basePos.z - pos->z);
    target->x = target->x + rate * (sc->baseTarget.x - target->x);
    target->y = target->y + rate * (sc->baseTarget.y - target->y);
    target->z = target->z + rate * (sc->baseTarget.z - target->z);
}

extern M720_PTMF lbl_1_data_4DC;

/* Channel 1 (a crusher landed): shakes. */
void fn_1_A39C(M720_STAGE *stage, M720_EVMSG *msg)
{
    stage->shake = 1.0f;
    M720_SETSTATE(stage, lbl_1_data_4DC);
}

M720_STAGE *fn_1_A3F0(M720_STAGE *stage, s16 del)
{
    if (stage) {
        stage->listener.vtbl = lbl_1_data_4E8;
        fn_1_1F254(&stage->disp, -1);
        fn_1_1FF6C(&stage->listener, 0);
        if (stage) {
            lbl_1_bss_10 = NULL;
        }
        if (del > 0) {
            fn_1_15080(stage);
        }
    }
    return stage;
}

void *fn_1_A478(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_10 = NULL;
        if (del > 0) {
            fn_1_15080(obj);
        }
    }
    return obj;
}

extern void *lbl_1_data_518[];

void fn_1_A4D4(M720_EVDISPATCH *disp, M720_BOUND *bound, s32 key)
{
    M720_PTMFHANDLER *handler = fn_1_14F80(sizeof(M720_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_160;
        handler->vtbl = lbl_1_data_518;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1F394(disp, (M720_EVHANDLER *)handler, key);
}

void fn_1_A584(M720_PTMFHANDLER *handler, M720_EVMSG *msg)
{
    M720_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

M720_PTMFHANDLER *fn_1_A5D0(M720_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_518;
        if (handler) {
            handler->vtbl = lbl_1_data_160;
        }
        if (del > 0) {
            fn_1_15080(handler);
        }
    }
    return handler;
}

/* ---- the mic ---- */

/* The mic (0x38; event id 7, vtbl lbl_1_data_54C; lbl_1_bss_4C): the dropper can say which
   of the five patterns to drop. */


M720_MIC *lbl_1_bss_4C;

extern void *lbl_1_data_54C[];
extern M720_PTMF lbl_1_data_528;
extern M720_PTMF lbl_1_data_534;
extern M720_PTMF lbl_1_data_540;

static const M720_WORDS lbl_1_rodata_828 = { "/mic/ctx/m720_words" };

static inline void M720_MicBind(M720_EVDISPATCH *disp, M720_PTMF ptmf, void *obj, s32 key)
{
    M720_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_AD14(disp, &bound, key);
}

M720_MIC *fn_1_A63C(M720_MIC *mic)
{
    M720_WORDS words;
    s16 ctx;
    s16 result;
    M720_BOARD *board;

    lbl_1_bss_4C = mic;
    fn_1_1FE90(&mic->listener, 7);
    mic->listener.vtbl = lbl_1_data_54C;
    fn_1_1F1C0(&mic->disp, 0);
    M720_VecInit(&mic->contexts);
    M720_MicBind(&mic->disp, lbl_1_data_528, mic, 1);
    M720_MicBind(&mic->disp, lbl_1_data_534, mic, 3);
    board = lbl_1_bss_14;
    mic->padNo = GwPlayerConf[board->dropperNo].padNo;
    words = lbl_1_rodata_828;
    result = HuMCInit(0);
    HuMCSelWinCreate(-10000.0f, -10002.0f);
    ctx = HuMCContextCreate(words.str);
    fn_1_1FD8(&mic->contexts, M720_VecEnd16(&mic->contexts), 1, &ctx);
    HuMCSessionSet(mic->padNo);
    HuMCSelWinItemSet(0x2D0008, 5, mic->padNo);
    M720_SETSTATE(mic, lbl_1_data_540);
    return mic;
}

M720_MIC *fn_1_A978(M720_MIC *mic, s16 del)
{
    if (mic) {
        mic->listener.vtbl = lbl_1_data_54C;
        HuMCClose();
        if (&mic->contexts && &mic->contexts && &mic->contexts && M720_VecData(&mic->contexts)) {
            M720_VecFree(&mic->contexts);
        }
        fn_1_1F254(&mic->disp, -1);
        fn_1_1FF6C(&mic->listener, 0);
        if (mic) {
            lbl_1_bss_4C = NULL;
        }
        if (del > 0) {
            fn_1_15080(mic);
        }
    }
    return mic;
}

/* The word heard picks one of the five patterns. */
void fn_1_AA60(HUMC_RESPONSE *resp)
{
    s32 pattern;
    if (resp->result == 0 && resp->nbrWords != 0) {
        if (((HuMCProbe(0) == 0 || HuMCProbe(1) == 0) && HuMCButtonGet() != 0) || HuMCButtonGet() == 0) {
            switch (*resp->itemP) {
                case 0:
                    pattern = 0;
                    break;
                case 1:
                    pattern = 1;
                    break;
                case 2:
                    pattern = 2;
                    break;
                case 3:
                    pattern = 3;
                    break;
                case 4:
                    pattern = 4;
                    break;
            }
        }
        fn_1_1AAB8(1, 0, (s32)&pattern, 0.0f);
    }
}

void fn_1_AB60(M720_MIC *mic)
{
    if (fn_1_14E38(&mic->state)) {
        M720_CALLPTMF1(mic->state, mic);
    }
}

void fn_1_ABA8(M720_MIC *mic) { }

void fn_1_ABAC(void *obj) { }

/* Event 1: starts listening when a person drops the crushers. */
void fn_1_ABB0(M720_MIC *mic)
{
    M720_BOARD *board = lbl_1_bss_14;
    if (!board->dropperCom) {
        HuMCListenerCreate(*(s16 *)mic->contexts.data, fn_1_AA60, (u8)mic->padNo);
    }
}

void fn_1_AC24(M720_MIC *mic, M720_EVMSG *msg)
{
    HuMCSessionClose();
    HuMCSelWinKill();
    HuMCListenerKill();
}

extern void *lbl_1_data_594[];

M720_PTMFHANDLER *fn_1_AC4C(M720_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_594;
        if (handler) {
            handler->vtbl = lbl_1_data_160;
        }
        if (del > 0) {
            fn_1_15080(handler);
        }
    }
    return handler;
}

void *fn_1_ACB8(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_4C = NULL;
        if (del > 0) {
            fn_1_15080(obj);
        }
    }
    return obj;
}

void fn_1_AD14(M720_EVDISPATCH *disp, M720_BOUND *bound, s32 key)
{
    M720_PTMFHANDLER *handler = fn_1_14F80(sizeof(M720_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_160;
        handler->vtbl = lbl_1_data_594;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1F394(disp, (M720_EVHANDLER *)handler, key);
}

void fn_1_ADC4(M720_PTMFHANDLER *handler, M720_EVMSG *msg)
{
    M720_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* ---- the crushers' collision ---- */

/* The collision models (0x38; event id 1, vtbl lbl_1_data_604; lbl_1_bss_34): one hidden
   model that follows each crusher, and the floor; together the players' collision map. */

M720_COLS *lbl_1_bss_34;

extern void *lbl_1_data_604[];

static inline M720_MODEL *M720_ModelNew(u32 dataNum)
{
    M720_MODEL *model = fn_1_14F80(sizeof(M720_MODEL));
    if (model) {
        model = fn_1_23B60(model, dataNum);
    }
    return model;
}

static inline void M720_ModelSet(M720_MODEL **slot, M720_MODEL *model)
{
    if (*slot != model) {
        M720_MODEL *old = *slot;
        if (old) {
            if (old) {
                fn_1_23FC4(old, -1);
            }
            fn_1_15080(old);
        }
        *slot = model;
    }
}

static const HuVecF lbl_1_rodata_8D8 = { 0.0f, 1000.0f, 0.0f };

M720_COLS *fn_1_AE10(M720_COLS *cols)
{
    s32 i;
    s16 ids[10];
    M720_MODEL *floor;

    lbl_1_bss_34 = cols;
    fn_1_1FE90(&cols->listener, 1);
    cols->listener.vtbl = lbl_1_data_604;
    __construct_array(cols->cols, fn_1_C744, fn_1_C6C8, sizeof(M720_MODEL *), 9);
    cols->floor = NULL;
    for (i = 0; i < 9; i++) {
        M720_ModelSet(&cols->cols[i], M720_ModelNew(0x620010));
    }
    M720_ModelSet(&cols->floor, M720_ModelNew(0x620001));
    for (i = 0; i < 9; i++) {
        HuVecF pos = lbl_1_rodata_8D8;
        fn_1_2400C(cols->cols[i], 1);
        fn_1_2412C(cols->cols[i], &pos);
    }
    floor = cols->floor;
    fn_1_2400C(floor, 1);
    for (i = 0; i < 9; i++) {
        M720_MODEL *model = cols->cols[i];
        ids[i] = model->id;
    }
    floor = cols->floor;
    ids[9] = floor->id;
    MgActorColMapInit(ids, 10, 40);
    for (i = 0; i < 10; i++) {
        MgActorColMapMaskSet(i, 1 << i);
    }
    return cols;
}

M720_COLS *fn_1_B0A4(M720_COLS *cols, s16 del)
{
    if (cols) {
        cols->listener.vtbl = lbl_1_data_604;
        if (&cols->floor) {
            M720_MODEL *floor = cols->floor;
            if (floor) {
                if (floor) {
                    fn_1_23FC4(floor, -1);
                }
                fn_1_15080(floor);
            }
        }
        __destroy_arr(cols->cols, fn_1_C6C8, sizeof(M720_MODEL *), 9);
        fn_1_1FF6C(&cols->listener, 0);
        if (cols) {
            lbl_1_bss_34 = NULL;
        }
        if (del > 0) {
            fn_1_15080(cols);
        }
    }
    return cols;
}

/* Moves each collision model to its crusher. */
void fn_1_B174(M720_COLS *cols)
{
    s32 i;
    for (i = 0; i < 9; i++) {
        M720_BOARD *board = lbl_1_bss_14;
        HuVecF pos = board->crushPos[i];
        fn_1_2412C(cols->cols[i], &pos);
    }
}

/* ---- the sign ---- */

/* The dropper's sign (0x44; event id 0, vtbl lbl_1_data_5F4): set to the dropper's
   height at the start, and shown for a moment on each beat of the countdown. */

extern void *lbl_1_data_5F4[];
extern M720_PTMF lbl_1_data_5A8;
extern M720_PTMF lbl_1_data_5B4;

static inline void M720_SignBind(M720_EVDISPATCH *disp, M720_PTMF ptmf, void *obj, s32 key)
{
    M720_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_C9C4(disp, &bound, key);
}

M720_SIGN *fn_1_B208(M720_SIGN *sign, u32 dataNum)
{
    fn_1_1FE90(&sign->listener, 0);
    fn_1_25700(&sign->mm, dataNum);
    sign->listener.vtbl = lbl_1_data_5F4;
    sign->unk30 = -1;
    fn_1_1F1C0(&sign->disp, 0);
    fn_1_1F1C0(&sign->disp2, 1);
    M720_SignBind(&sign->disp, lbl_1_data_5A8, sign, 0);
    M720_SignBind(&sign->disp2, lbl_1_data_5B4, sign, 0);
    fn_1_243A0(&sign->mm.model, 2);
    sign->pos.x = 0.0f;
    sign->pos.y = 0.0f;
    sign->pos.z = 0.0f;
    fn_1_2412C(&sign->mm.model, &sign->pos);
    fn_1_2400C(&sign->mm.model, 0xC0000003);
    return sign;
}

M720_SIGN *fn_1_B3F4(M720_SIGN *sign, s16 del)
{
    if (sign) {
        sign->listener.vtbl = lbl_1_data_5F4;
        fn_1_1F254(&sign->disp2, -1);
        fn_1_1F254(&sign->disp, -1);
        fn_1_25890(&sign->mm, 0);
        fn_1_1FF6C(&sign->listener, 0);
        if (del > 0) {
            fn_1_15080(sign);
        }
    }
    return sign;
}

void fn_1_B47C(M720_SIGN *sign)
{
    if (--sign->timer < 0) {
        fn_1_2400C(&sign->mm.model, 0xC0000002);
    }
}

/* The height of the sign's legs, by character. */
static const float lbl_1_rodata_8E4[15] = {
    45.0f, 60.000004f, 80.0f, 40.0f, 40.0f, 80.0f, 90.0f, 10.0f, 10.0f, 10.0f, 50.0f, 20.0f, 50.0f, 50.0f, 50.0f
};

char lbl_1_data_5C0[] = "ashi2";

void fn_1_B4C8(M720_SIGN *sign)
{
    M720_BOARD *board = lbl_1_bss_14;
    s32 charNo = board->dropperChar;
    M720_MODEL *model = sign ? &sign->mm.model : (M720_MODEL *)NULL;
    s16 id = model->id;
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(id, lbl_1_data_5C0);
    obj->mesh.base.pos.y = lbl_1_rodata_8E4[charNo];
}

/* Channel 1: shows the sign for 20 frames (19 when the computer drops) while the first three
   crushers are up. */
void fn_1_B560(M720_SIGN *sign)
{
    M720_BOARD *board = lbl_1_bss_14;
    s32 i;

    for (i = 0; i < 3; i++) {
        if (board->crushPhase[i] != 0) {
            return;
        }
    }
    if (board->dropperCom) {
        sign->timer = 19;
    }
    else {
        sign->timer = 20;
    }
    fn_1_24044(&sign->mm.model, 0xC0000002);
}

/* ---- the ripples ---- */

/* A ripple on the water (0x24): plays once where it is put. */

static inline void M720_RippleInit(M720_RIPPLE *ripple, u32 dataNum)
{
    fn_1_25700(&ripple->mm, dataNum);
    ripple->active = 0;
    ripple->unk20 = -1;
    ripple->pos.x = 0.0f;
    ripple->pos.y = 0.0f;
    ripple->pos.z = 0.0f;
    fn_1_2412C(&ripple->mm.model, &ripple->pos);
    fn_1_243A0(&ripple->mm.model, 2);
    fn_1_2400C(&ripple->mm.model, 0x40000003);
}

static inline void M720_RippleUpdate(M720_RIPPLE *ripple)
{
    if (ripple->active && Hu3DMotionEndCheck(ripple->mm.model.id)) {
        fn_1_2400C(&ripple->mm.model, 1);
        fn_1_2400C(&ripple->mm.model, 0x40000002);
        ripple->active = 0;
    }
}

static inline void M720_RippleStart(M720_RIPPLE *ripple, HuVecF *pos)
{
    if (!ripple->active) {
        ripple->pos.x = pos->x;
        ripple->pos.y = pos->y;
        ripple->pos.z = pos->z;
        ripple->active = 1;
        fn_1_2412C(&ripple->mm.model, &ripple->pos);
        Hu3DMotionTimeSet(ripple->mm.model.id, 0.0f);
        fn_1_24044(&ripple->mm.model, 1);
        fn_1_24044(&ripple->mm.model, 0x40000002);
    }
}

M720_RIPPLE *fn_1_B5FC(M720_RIPPLE *ripple, u32 dataNum)
{
    M720_RippleInit(ripple, dataNum);
    return ripple;
}

M720_RIPPLE *fn_1_B6A0(M720_RIPPLE *ripple, s16 del)
{
    if (ripple) {
        fn_1_25890(&ripple->mm, 0);
        if (del > 0) {
            fn_1_15080(ripple);
        }
    }
    return ripple;
}

void fn_1_B6F8(M720_RIPPLE *ripple)
{
    M720_RippleUpdate(ripple);
}

void fn_1_B770(M720_RIPPLE *ripple, HuVecF *pos)
{
    M720_RippleStart(ripple, pos);
}

/* The ripples (0x3C; event id 0, vtbl lbl_1_data_5E4; lbl_1_bss_30): every so often one
   starts somewhere on the water around the stage. */

M720_RIPPLES *lbl_1_bss_30;

extern void *lbl_1_data_5E4[];

M720_RIPPLES *fn_1_B81C(M720_RIPPLES *ripples)
{
    s32 i;

    lbl_1_bss_30 = ripples;
    fn_1_1FE90(&ripples->listener, 0);
    ripples->listener.vtbl = lbl_1_data_5E4;
    __construct_array(ripples->ripples, fn_1_C7C4, fn_1_C750, sizeof(M720_RIPPLE *), 10);
    for (i = 0; i < 10; i++) {
        M720_RIPPLE *ripple = fn_1_14F80(sizeof(M720_RIPPLE));
        if (ripple) {
            M720_RippleInit(ripple, 0x62000F);
        }
        if (ripples->ripples[i] != ripple) {
            M720_RIPPLE *old = ripples->ripples[i];
            if (old) {
                fn_1_25890(&old->mm, 0);
                fn_1_15080(old);
            }
            ripples->ripples[i] = ripple;
        }
    }
    ripples->wait = 6.0f + fn_1_28704(60);
    return ripples;
}

M720_RIPPLES *fn_1_B9D8(M720_RIPPLES *ripples, s16 del)
{
    if (ripples) {
        ripples->listener.vtbl = lbl_1_data_5E4;
        __destroy_arr(ripples->ripples, fn_1_C750, sizeof(M720_RIPPLE *), 10);
        fn_1_1FF6C(&ripples->listener, 0);
        if (ripples) {
            lbl_1_bss_30 = NULL;
        }
        if (del > 0) {
            fn_1_15080(ripples);
        }
    }
    return ripples;
}

void fn_1_BA6C(M720_RIPPLES *ripples)
{
    s32 i;
    HuVecF pos;

    for (i = 0; i < 10; i++) {
        M720_RippleUpdate(ripples->ripples[i]);
    }
    if (--ripples->wait <= 0) {
        for (i = 0; i < 10; i++) {
            if (!ripples->ripples[i]->active) {
                do {
                    pos.x = fn_1_287C0(-900.0f, 700.0f);
                    pos.y = -498.99997f;
                    pos.z = fn_1_287C0(-1000.0f, 250.0f);
                } while (pos.x >= -450.0f && pos.x <= 450.0f && pos.z >= -450.0f && pos.z <= 450.0);
                M720_RippleStart(ripples->ripples[i], &pos);
                ripples->wait = 6.0 + fn_1_28704(60);
                break;
            }
        }
    }
}

/* ---- the debris ---- */

/* A piece of debris (0x34): falls from where it is put after a delay. */

static inline void M720_DebrisInit(M720_DEBRIS *debris, u32 dataNum)
{
    fn_1_23B60(&debris->model, dataNum);
    debris->pos.x = 0.0f;
    debris->pos.y = 0.0f;
    debris->pos.z = 0.0f;
    debris->rot.x = 0.0f;
    debris->rot.y = 0.0f;
    debris->rot.z = 0.0f;
    debris->scale.x = 0.0f;
    debris->scale.y = 0.0f;
    debris->scale.z = 0.0f;
    debris->vel = 0.0f;
    debris->wait = 0;
    debris->active = 0;
    fn_1_243A0(&debris->model, 2);
    fn_1_2400C(&debris->model, 1);
}

static const HuVecF lbl_1_rodata_960 = { 0.0f, 0.0f, 0.0f };

static inline void M720_DebrisUpdate(M720_DEBRIS *debris)
{
    if (debris->active && --debris->wait <= 0) {
        float prev = debris->vel;
        HuVecF step;
        debris->vel += -1.0896277f;
        step = lbl_1_rodata_960;
        step.y = 0.5f * (prev + debris->vel);
        PSVECAdd(&debris->pos, &step, &debris->pos);
        if (debris->pos.y <= -100.0f) {
            debris->active = 0;
            fn_1_2400C(&debris->model, 1);
        }
        fn_1_2412C(&debris->model, &debris->pos);
    }
}

static inline void M720_DebrisStart(M720_DEBRIS *debris, HuVecF *pos, HuVecF *rot, HuVecF *scale, s32 wait)
{
    if (debris->active != 1) {
        debris->pos.x = pos->x;
        debris->pos.y = pos->y;
        debris->pos.z = pos->z;
        debris->rot.x = rot->x;
        debris->rot.y = rot->y;
        debris->rot.z = rot->z;
        debris->scale.x = scale->x;
        debris->scale.y = scale->y;
        debris->scale.z = scale->z;
        debris->vel = 0.0f;
        debris->wait = wait;
        debris->active = 1;
        fn_1_2412C(&debris->model, &debris->pos);
        fn_1_241BC(&debris->model, &debris->rot);
        fn_1_242D8(&debris->model, &debris->scale);
        fn_1_24044(&debris->model, 1);
    }
}

M720_DEBRIS *fn_1_BCDC(M720_DEBRIS *debris, u32 dataNum)
{
    M720_DebrisInit(debris, dataNum);
    return debris;
}

M720_MODEL *fn_1_BDE0(M720_MODEL *model, s16 del)
{
    if (model) {
        if (model && model) {
            fn_1_23FC4(model, -1);
        }
        if (del > 0) {
            fn_1_15080(model);
        }
    }
    return model;
}

void fn_1_BE48(M720_DEBRIS *debris)
{
    M720_DebrisUpdate(debris);
}

void fn_1_BF54(M720_DEBRIS *debris, HuVecF *pos, HuVecF *rot, HuVecF *scale, s32 wait)
{
    M720_DebrisStart(debris, pos, rot, scale, wait);
}

/* The debris (0x2C; event id 0, vtbl lbl_1_data_5D4; lbl_1_bss_2C): a few pieces fall from
   the top when a crusher lands. */

M720_DEBRISSET *lbl_1_bss_2C;

extern void *lbl_1_data_5D4[];
extern M720_PTMF lbl_1_data_5C8;

static inline void M720_DebrisBind(M720_EVDISPATCH *disp, M720_PTMF ptmf, void *obj, s32 key)
{
    M720_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_CA74(disp, &bound, key);
}

M720_DEBRISSET *fn_1_C048(M720_DEBRISSET *set)
{
    s32 i;

    lbl_1_bss_2C = set;
    fn_1_1FE90(&set->listener, 0);
    set->listener.vtbl = lbl_1_data_5D4;
    __construct_array(set->pieces, fn_1_C874, fn_1_C7F0, sizeof(M720_DEBRIS *), 5);
    fn_1_1F1C0(&set->disp, 1);
    M720_DebrisBind(&set->disp, lbl_1_data_5C8, set, 1);
    for (i = 0; i < 5; i++) {
        M720_DEBRIS *debris = fn_1_14F80(sizeof(M720_DEBRIS));
        if (debris) {
            M720_DebrisInit(debris, 0x620009);
        }
        if (set->pieces[i] != debris) {
            M720_DEBRIS *old = set->pieces[i];
            if (old) {
                if (old) {
                    if (old) {
                        fn_1_23FC4(&old->model, -1);
                    }
                }
                fn_1_15080(old);
            }
            set->pieces[i] = debris;
        }
    }
    return set;
}

M720_DEBRISSET *fn_1_C2C0(M720_DEBRISSET *set, s16 del)
{
    if (set) {
        set->listener.vtbl = lbl_1_data_5D4;
        fn_1_1F254(&set->disp, -1);
        __destroy_arr(set->pieces, fn_1_C7F0, sizeof(M720_DEBRIS *), 5);
        fn_1_1FF6C(&set->listener, 0);
        if (set) {
            lbl_1_bss_2C = NULL;
        }
        if (del > 0) {
            fn_1_15080(set);
        }
    }
    return set;
}

void fn_1_C360(M720_DEBRISSET *set)
{
    s32 i;
    for (i = 0; i < 5; i++) {
        M720_DebrisUpdate(set->pieces[i]);
    }
}

/* Channel 1 (a crusher landed): drops three or four pieces. */
void fn_1_C4A8(M720_DEBRISSET *set)
{
    s32 num = fn_1_28704(2) + 3;
    s32 i;
    HuVecF pos;
    HuVecF rot;
    HuVecF scale;
    float s;
    s32 wait;

    for (i = 0; i < num; i++) {
        pos.x = fn_1_28788(1000.0f) - 500.0f;
        pos.y = 800.0f;
        pos.z = 300.0f + fn_1_28788(100.0f);
        rot.x = fn_1_28704(360);
        rot.y = fn_1_28704(360);
        rot.z = fn_1_28704(360);
        s = 0.05f + fn_1_28788(0.2f);
        scale.z = s;
        scale.y = s;
        scale.x = s;
        wait = fn_1_28704(30);
        M720_DebrisStart(set->pieces[i], &pos, &rot, &scale, wait);
    }
}

/* The owners of the collision models, the ripples and the debris. */
M720_MODEL **fn_1_C6C8(M720_MODEL **slot, s16 del)
{
    if (slot) {
        M720_MODEL *model = *slot;
        if (model) {
            if (model) {
                fn_1_23FC4(model, -1);
            }
            fn_1_15080(model);
        }
        if (del > 0) {
            fn_1_15080(slot);
        }
    }
    return slot;
}

void fn_1_C744(M720_MODEL **slot)
{
    *slot = NULL;
}

M720_RIPPLE **fn_1_C750(M720_RIPPLE **slot, s16 del)
{
    if (slot) {
        M720_RIPPLE *ripple = *slot;
        if (ripple) {
            fn_1_25890(&ripple->mm, 0);
            fn_1_15080(ripple);
        }
        if (del > 0) {
            fn_1_15080(slot);
        }
    }
    return slot;
}

void fn_1_C7C4(M720_RIPPLE **slot)
{
    fn_1_C8A8((void **)slot, NULL);
}

M720_DEBRIS **fn_1_C7F0(M720_DEBRIS **slot, s16 del)
{
    if (slot) {
        M720_DEBRIS *debris = *slot;
        if (debris) {
            if (debris) {
                if (debris) {
                    fn_1_23FC4(&debris->model, -1);
                }
            }
            fn_1_15080(debris);
        }
        if (del > 0) {
            fn_1_15080(slot);
        }
    }
    return slot;
}

void fn_1_C874(M720_DEBRIS **slot)
{
    fn_1_C8A0((void **)slot, NULL);
}

void fn_1_C8A0(void **slot, void *obj)
{
    *slot = obj;
}

void fn_1_C8A8(void **slot, void *obj)
{
    *slot = obj;
}

void *fn_1_C8B0(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_34 = NULL;
        if (del > 0) {
            fn_1_15080(obj);
        }
    }
    return obj;
}

void *fn_1_C90C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_30 = NULL;
        if (del > 0) {
            fn_1_15080(obj);
        }
    }
    return obj;
}

void *fn_1_C968(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_2C = NULL;
        if (del > 0) {
            fn_1_15080(obj);
        }
    }
    return obj;
}

extern void *lbl_1_data_614[];
extern void *lbl_1_data_624[];

void fn_1_C9C4(M720_EVDISPATCH *disp, M720_BOUND *bound, s32 key)
{
    M720_PTMFHANDLER *handler = fn_1_14F80(sizeof(M720_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_160;
        handler->vtbl = lbl_1_data_624;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1F394(disp, (M720_EVHANDLER *)handler, key);
}

void fn_1_CA74(M720_EVDISPATCH *disp, M720_BOUND *bound, s32 key)
{
    M720_PTMFHANDLER *handler = fn_1_14F80(sizeof(M720_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_160;
        handler->vtbl = lbl_1_data_614;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1F394(disp, (M720_EVHANDLER *)handler, key);
}

M720_PTMFHANDLER *fn_1_CB24(M720_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_614;
        if (handler) {
            handler->vtbl = lbl_1_data_160;
        }
        if (del > 0) {
            fn_1_15080(handler);
        }
    }
    return handler;
}

M720_PTMFHANDLER *fn_1_CB90(M720_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_624;
        if (handler) {
            handler->vtbl = lbl_1_data_160;
        }
        if (del > 0) {
            fn_1_15080(handler);
        }
    }
    return handler;
}

void fn_1_CBFC(M720_PTMFHANDLER *handler, M720_EVMSG *msg)
{
    M720_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

void fn_1_CC48(M720_PTMFHANDLER *handler, M720_EVMSG *msg)
{
    M720_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* ---- the flattened players ---- */

/* A flattened player (0xFA0; event id 4, vtbl lbl_1_data_638, hook vtbl at 0x14): the
   character's picture on an 18 by 18 mesh that waves and flies off the side, whooshing. */

extern void *lbl_1_data_638[];

/* The character pictures. */
static const u32 lbl_1_rodata_A28[12] = { 0x620011, 0x620012, 0x620013, 0x620014, 0x620015, 0x620016, 0x620017, 0x620018,
    0x620019, 0x62001A, 0x62001B, 0x62001C };

M720_FLAG *fn_1_CC94(M720_FLAG *flag, s32 charNo)
{
    M720_FLAG *base = flag;

    fn_1_1FE90(&base->listener, 4);
    fn_1_22424(&base->hook);
    base->listener.vtbl = lbl_1_data_444;
    base->hook.vtbl = lbl_1_data_444 + 4;
    flag->listener.vtbl = lbl_1_data_638;
    flag->hook.vtbl = lbl_1_data_638 + 4;
    flag->active = 0;
    flag->delay = 30.0f + fn_1_28704(6);
    flag->speed = 8.333333f;
    flag->bob = 0.0f;
    flag->bobAng = 0.0f;
    flag->waveDelay = 9;
    flag->waveAmp = 0.0f;
    flag->wavePhase = 0.0f;
    flag->anim = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_rodata_A28[charNo], HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprAnimLock(flag->anim);
    flag->pos.x = 0.0f;
    flag->pos.y = 0.0f;
    flag->pos.z = 0.0f;
    flag->rot.x = 0.0f;
    flag->rot.y = 0.0f;
    flag->rot.z = 0.0f;
    flag->w = 2.0f * (flag->anim->bmp->sizeX * 0.00390625f);
    flag->unkF74 = 0.0f;
    flag->h = 2.0f * (flag->anim->bmp->sizeY * 0.00390625f);
    fn_1_243A0(&flag->hook.model, 4);
    fn_1_D408(flag);
    return flag;
}

M720_FLAG *fn_1_CF28(M720_FLAG *flag, s16 del)
{
    if (flag) {
        flag->listener.vtbl = lbl_1_data_638;
        flag->hook.vtbl = lbl_1_data_638 + 4;
        if (flag->anim) {
            HuSprAnimKill(flag->anim);
        }
        if (flag) {
            flag->listener.vtbl = lbl_1_data_444;
            flag->hook.vtbl = lbl_1_data_444 + 4;
            fn_1_22478(&flag->hook, 0);
            fn_1_1FF6C(&flag->listener, 0);
        }
        if (del > 0) {
            fn_1_15080(flag);
        }
    }
    return flag;
}

/* After its delay it whooshes and flies, bobbing and waving, until it is far to the side. */
void fn_1_CFE0(M720_FLAG *flag)
{
    if (flag->active) {
        if (--flag->delay <= 0) {
            HuVecF step;
            float speed;
            if (flag->delay == 0) {
                flag->se = fn_1_121F0(1, 0x593, &flag->pos);
            }
            else {
                HuAudFXPanning(flag->se, fn_1_115F0(1, &flag->pos));
            }
            speed = flag->speed;
            PSVECScale(&flag->vel, &step, speed);
            PSVECAdd(&flag->pos, &step, &flag->pos);
            flag->bobAng += 4.5;
            flag->bob = 100.0 * (2.0 * sin(3.141592653589793 * flag->bobAng / 180.0));
            fn_1_D52C(flag);
            {
                float x = flag->pos.x;
                float ax = fabs(x);
                float a = ax;
                if (a >= 2000.0) {
                    flag->active = 0;
                }
            }
        }
    }
}

static const GXColor lbl_1_rodata_AA8 = { 0xFF, 0xFF, 0xFF, 0x80 };

void fn_1_D174(M720_FLAG *flag, Mtx *view)
{
    if (flag->active) {
        Mtx m;
        Mtx rot;
        GXColor color;
        PSMTXRotRad(rot, 'y', 0.017453292f * flag->rot.y);
        PSMTXTrans(m, flag->pos.x, flag->pos.y, flag->pos.z + flag->bob);
        PSMTXConcat(m, rot, m);
        PSMTXConcat(*view, m, m);
        GXLoadPosMtxImm(m, GX_PNMTX0);
        HuSprTexLoad(flag->anim, 0, 0, 0, 0, 1);
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
        GXSetZCompLoc(GX_TRUE);
        GXSetAlphaUpdate(GX_TRUE);
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
        color = lbl_1_rodata_AA8;
        GXSetTevColor(GX_TEVREG0, color);
        GXSetNumChans(0);
        GXSetChanCtrl(GX_COLOR0A0, GX_TRUE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT0, GX_DF_CLAMP, GX_AF_NONE);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
        GXSetNumTevStages(1);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        GXSetCullMode(GX_CULL_NONE);
        fn_1_D6C4(flag);
    }
}
void fn_1_D408(M720_FLAG *flag)
{
    HuVecF *v = &flag->verts[0][0];
    s32 i;
    s32 j;

    for (i = 0; i < 18; i++) {
        for (j = 0; j < 18; j++, v++) {
            v->x = flag->w * (209.99998f * (0.0625f * j - 0.5f));
            v->y = 1.0f;
            v->z = flag->h * (209.99998f * (0.0625f * i - 0.5f));
        }
    }
}

void fn_1_D52C(M720_FLAG *flag)
{
    if (flag->waveDelay-- <= 0) {
        HuVecF *v = &flag->verts[0][0];
        s32 i;
        s32 j;
        for (i = 0; i < 18; i++) {
            float y = flag->waveAmp * sin(3.141592653589793 * (flag->wavePhase + 1440.0f * i / 18.0f) / 180.0);
            for (j = 0; j < 18; j++, v++) {
                v->y = y;
            }
        }
        if (flag->waveAmp < 4.0f) {
            flag->waveAmp += 0.06666666666666667;
        }
        flag->wavePhase += 6.0;
        if (flag->wavePhase >= 360.0f) {
            flag->wavePhase -= 360.0f;
        }
    }
}

void fn_1_D6C4(M720_FLAG *flag)
{
    s32 i;
    s32 j;

    GXBegin(GX_QUADS, GX_VTXFMT0, 17 * 17 * 4);
    for (i = 0; i < 17; i++) {
        float v0 = 0.05882353f * i;
        float v1 = 0.05882353f * (i + 1);
        for (j = 0; j < 17; j++) {
            float u0 = 0.05882353f * j;
            float u1 = 0.05882353f * (j + 1);
            GXPosition3f32(flag->verts[i][j].x, flag->verts[i][j].y, flag->verts[i][j].z);
            GXTexCoord2f32(u0, v0);
            GXPosition3f32(flag->verts[i][j + 1].x, flag->verts[i][j + 1].y, flag->verts[i][j + 1].z);
            GXTexCoord2f32(u1, v0);
            GXPosition3f32(flag->verts[i + 1][j + 1].x, flag->verts[i + 1][j + 1].y, flag->verts[i + 1][j + 1].z);
            GXTexCoord2f32(u1, v1);
            GXPosition3f32(flag->verts[i + 1][j].x, flag->verts[i + 1][j].y, flag->verts[i + 1][j].z);
            GXTexCoord2f32(u0, v1);
        }
    }
}

/* Launches it from pos, flying out to the side it is on. */
void fn_1_DABC(M720_FLAG *flag, HuVecF pos, HuVecF rot)
{
    if (flag->active != 1) {
        flag->pos.x = pos.x;
        flag->pos.y = pos.y;
        flag->pos.z = pos.z;
        flag->rot.x = rot.x;
        flag->rot.y = rot.y;
        flag->rot.z = rot.z;
        flag->active = 1;
        flag->pos.y = 0.0f;
        if (flag->pos.x > 0.0) {
            flag->vel.x = 0.7f;
            flag->vel.y = 0.3f;
            flag->vel.z = 0.0f;
        }
        else {
            flag->vel.x = -0.7f;
            flag->vel.y = 0.3f;
            flag->vel.z = 0.0f;
        }
        PSVECNormalize(&flag->vel, &flag->vel);
    }
}

/* The flattened player's hook methods, called with the hook (0x10 into it). */
#ifdef __MWERKS__
asm void fn_1_DBD8(M720_HOOKOBJ *hook, Mtx *view)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_D174
}

asm M720_FLAG *fn_1_DBE0(M720_HOOKOBJ *hook, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_CF28
}
#else
void fn_1_DBD8(M720_HOOKOBJ *hook, Mtx *view)
{
    fn_1_D174((M720_FLAG *)((u8 *)hook - 0x10), view);
}

M720_FLAG *fn_1_DBE0(M720_HOOKOBJ *hook, s16 del)
{
    return fn_1_CF28((M720_FLAG *)((u8 *)hook - 0x10), del);
}
#endif

/* ---- the dropper ---- */

/* The player who drops the crushers (0x7C; event id 2, vtbl lbl_1_data_6F4): walks in at the
   back right and picks the patterns, by pad, by voice or as the computer. */

static inline void M720_DropMotion(M720_DROPPER *dropper, u32 dataNum, u8 loop, float shift)
{
    if (dropper->motion != dataNum) {
        fn_1_18E28(&dropper->player.chr, dataNum, shift, 0.0f, loop ? 0x40000001 : 0);
        dropper->motion = dataNum;
    }
}

static inline M720_CTRL *M720_DropCtrlCreate(M720_DROPPER *dropper, s32 playerNo)
{
    if (GwPlayerConf[playerNo].type != 0) {
        M720_DROPCTRL *com;
        dropper->com = 1;
        com = fn_1_14F80(sizeof(M720_DROPCTRL));
        if (com) {
            com = fn_1_504C(com, dropper, GwPlayerConf[playerNo].comDif);
        }
        return (M720_CTRL *)com;
    }
    else {
        M720_CTRL *in = fn_1_14F80(0x24);
        if (in) {
            in = fn_1_38B0(in, dropper);
        }
        return in;
    }
}

M720_CTRL *fn_1_DBE8(M720_DROPPER *dropper, s32 playerNo)
{
    return M720_DropCtrlCreate(dropper, playerNo);
}

extern void *lbl_1_data_6F4[];
extern M720_PTMF lbl_1_data_660;
extern M720_PTMF lbl_1_data_66C;
extern M720_PTMF lbl_1_data_678;
extern M720_PTMF lbl_1_data_684;
extern M720_PTMF lbl_1_data_690;
extern M720_PTMF lbl_1_data_69C;

static inline void M720_DropBind2(M720_EVDISPATCH *disp, M720_PTMF ptmf, void *obj, s32 key)
{
    M720_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_EFB4(disp, &bound, key);
}

/* The dropper's motions. */
static const u32 lbl_1_rodata_B90[5] = { 0xB00000, 0xB00001, 0xAA007B, 0xB0001F, 0xAA0031 };

M720_DROPPER *fn_1_DCB8(M720_DROPPER *dropper, s32 slot, s32 playerNo)
{
    M720_CTRL *ctrl;
    M720_MODEL *model;

    fn_1_1FE90(&dropper->listener, 2);
    fn_1_276FC(&dropper->player, playerNo, 3);
    dropper->listener.vtbl = lbl_1_data_6F4;
    dropper->playerNo = playerNo;
    dropper->slot = slot;
    dropper->motion = -1;
    dropper->dropped = 0;
    dropper->count = 6;
    dropper->com = 0;
    dropper->done = 0;
    dropper->ctrl = NULL;
    fn_1_1F1C0(&dropper->disp, 0);
    fn_1_1F1C0(&dropper->disp2, 1);
    M720_DropBind2(&dropper->disp, lbl_1_data_660, dropper, 0);
    M720_DropBind2(&dropper->disp, lbl_1_data_66C, dropper, 1);
    M720_DropBind2(&dropper->disp, lbl_1_data_678, dropper, 3);
    M720_DropBind2(&dropper->disp, lbl_1_data_684, dropper, 4);
    M720_DropBind2(&dropper->disp2, lbl_1_data_690, dropper, 0);
    fn_1_18CA0(&dropper->player.chr, (u32 *)lbl_1_rodata_B90, 5);
    ctrl = M720_DropCtrlCreate(dropper, playerNo);
    if (dropper->ctrl != ctrl) {
        M720_CTRL *old = dropper->ctrl;
        if (old) {
            M720_VDEL0(old, 1);
        }
        dropper->ctrl = ctrl;
    }
    dropper->charNo = fn_1_2782C(&dropper->player);
    model = dropper ? &dropper->player.chr.model : (M720_MODEL *)NULL;
    dropper->model = model->id;
    dropper->pos.x = 0.0f;
    dropper->pos.y = 0.0f;
    dropper->pos.z = 0.0f;
    dropper->pos.x = 900.0f;
    dropper->pos.y = 100.0f;
    dropper->pos.z = 0.0f;
    dropper->rotY = -90.0f;
    fn_1_2412C(&dropper->player.chr.model, &dropper->pos);
    fn_1_2424C(&dropper->player.chr.model, dropper->rotY);
    Hu3DModelShadowSet(dropper->model);
    fn_1_243A0(&dropper->player.chr.model, 4);
    M720_SETSTATE(dropper, lbl_1_data_69C);
    fn_1_E334(dropper, 0xB00000, 1, 8.0f);
    return dropper;
}

M720_DROPPER *fn_1_E270(M720_DROPPER *dropper, s16 del)
{
    if (dropper) {
        dropper->listener.vtbl = lbl_1_data_6F4;
        fn_1_1F254(&dropper->disp2, -1);
        fn_1_1F254(&dropper->disp, -1);
        if (&dropper->ctrl) {
            M720_CTRL *ctrl = dropper->ctrl;
            if (ctrl) {
                M720_VDEL0(ctrl, 1);
            }
        }
        fn_1_27764(&dropper->player, 0);
        fn_1_1FF6C(&dropper->listener, 0);
        if (del > 0) {
            fn_1_15080(dropper);
        }
    }
    return dropper;
}

void fn_1_E334(M720_DROPPER *dropper, u32 dataNum, u8 loop, float shift)
{
    M720_DropMotion(dropper, dataNum, loop, shift);
}

void fn_1_E3C4(M720_DROPPER *dropper)
{
    if (fn_1_14E38(&dropper->state)) {
        M720_CALLPTMF1(dropper->state, dropper);
    }
    fn_1_2424C(&dropper->player.chr.model, dropper->rotY);
    fn_1_2412C(&dropper->player.chr.model, &dropper->pos);
}

void fn_1_E424(M720_DROPPER *dropper) { }

extern M720_PTMF lbl_1_data_6A8;

static const HuVecF lbl_1_rodata_BB8 = { -1.0f, 0.0f, 0.0f };

/* Comes in from the right; after a few frames sends the first pattern (3), and once its call
   has played it is ready. */
void fn_1_E428(M720_DROPPER *dropper)
{
    if (dropper->pos.x > 680.0f) {
        HuVecF step = lbl_1_rodata_BB8;
        PSVECScale(&step, &step, 5.0f);
        PSVECAdd(&dropper->pos, &step, &dropper->pos);
        if (dropper->pos.x <= 680.0f) {
            dropper->pos.x = 680.0f;
            M720_DropMotion(dropper, 0xB00000, 1, 8.0f);
        }
    }
    else if (dropper->count > 0) {
        dropper->count--;
        if (dropper->count <= 0) {
            s32 pattern = 3;
            fn_1_1AAB8(1, 0, (s32)&pattern, 0.0f);
        }
    }
    else if (dropper->motion == 0xAA007B && CharMotionEndCheck(dropper->charNo)) {
        M720_DropMotion(dropper, 0xB00000, 1, 8.0f);
        M720_SETSTATE(dropper, lbl_1_data_6A8);
    }
}

/* Playing: reads its controller and goes back to standing after a call. */
void fn_1_E60C(M720_DROPPER *dropper)
{
    fn_1_3700(dropper->ctrl);
    if (dropper->motion == 0xAA007B && CharMotionEndCheck(dropper->charNo)) {
        M720_DropMotion(dropper, 0xB00000, 1, 8.0f);
    }
}

extern M720_PTMF lbl_1_data_6B4;

/* Time up: once its call has played, walks. */
void fn_1_E6BC(M720_DROPPER *dropper)
{
    if (dropper->motion != 0xAA007B || CharMotionEndCheck(dropper->charNo)) {
        M720_DropMotion(dropper, 0xB00001, 1, 8.0f);
        M720_SETSTATE(dropper, lbl_1_data_6B4);
    }
}

extern M720_PTMF lbl_1_data_6C4;
extern float lbl_1_data_6C0;

/* At the end: turns to face the camera, then stands. */
void fn_1_E78C(M720_DROPPER *dropper)
{
    M720_STAGE *stage = lbl_1_bss_10;
    HuVecF at;
    HuVecF dir;
    float angle;

    at = fn_1_A2A8(stage);
    PSVECSubtract(&at, &dropper->pos, &dir);
    angle = fn_1_EB94(&dir);
    if (fn_1_EBEC(&dropper->rotY, &angle, &lbl_1_data_6C0)) {
        dropper->done = 1;
        M720_SETSTATE(dropper, lbl_1_data_6C4);
        M720_DropMotion(dropper, 0xB00000, 1, 8.0f);
    }
}

extern M720_PTMF lbl_1_data_6D0;

/* Event 0: comes in. */
void fn_1_E8C4(M720_DROPPER *dropper)
{
    M720_DropMotion(dropper, 0xB00001, 1, 8.0f);
    M720_SETSTATE(dropper, lbl_1_data_6D0);
}

extern M720_PTMF lbl_1_data_6DC;
extern M720_PTMF lbl_1_data_6E8;

/* Event 1: the game starts. */
void fn_1_E970(M720_DROPPER *dropper, M720_EVMSG *msg)
{
    M720_SETSTATE(dropper, lbl_1_data_6DC);
}

/* Event 3: time up. */
void fn_1_E9B4(M720_DROPPER *dropper, M720_EVMSG *msg)
{
    M720_SETSTATE(dropper, lbl_1_data_6E8);
}

/* Event 4: the result; the dropper wins when all three are out. */
void fn_1_E9F8(M720_DROPPER *dropper, M720_EVMSG *msg)
{
    s32 out = *(s32 *)msg->p2;
    if (out == 3) {
        M720_DropMotion(dropper, 0xB0001F, 0, 8.0f);
        fn_1_233A4(dropper->playerNo);
    }
    else {
        M720_DropMotion(dropper, 0xAA0031, 0, 8.0f);
    }
}

/* Channel 1, a pattern: calls it out while every crusher is up. */
void fn_1_EAE0(M720_DROPPER *dropper)
{
    M720_BOARD *board = lbl_1_bss_14;
    s32 i;

    for (i = 0; i < 9; i++) {
        if (board->crushPhase[i] != 0) {
            return;
        }
    }
    M720_DropMotion(dropper, 0xAA007B, 0, 8.0f);
}
float fn_1_EB94(HuVecF *dir)
{
    return (180.0 * atan2(dir->x, dir->z)) / 3.141592653589793;
}

u8 fn_1_EBEC(float *angle, float *target, float *speed)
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

void **fn_1_EF38(void **owner, s16 del)
{
    if (owner) {
        void *obj = *owner;
        if (obj) {
            M720_VDEL0(obj, 1);
        }
        if (del > 0) {
            fn_1_15080(owner);
        }
    }
    return owner;
}

extern void *lbl_1_data_704[];

void fn_1_EFB4(M720_EVDISPATCH *disp, M720_BOUND *bound, s32 key)
{
    M720_PTMFHANDLER *handler = fn_1_14F80(sizeof(M720_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_160;
        handler->vtbl = lbl_1_data_704;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1F394(disp, (M720_EVHANDLER *)handler, key);
}

M720_PTMFHANDLER *fn_1_F064(M720_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_704;
        if (handler) {
            handler->vtbl = lbl_1_data_160;
        }
        if (del > 0) {
            fn_1_15080(handler);
        }
    }
    return handler;
}

void fn_1_F0D0(M720_PTMFHANDLER *handler, M720_EVMSG *msg)
{
    M720_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

s32 lbl_1_bss_60;
s32 lbl_1_bss_64;
s32 lbl_1_bss_68;

void fn_1_F11C(void)
{
    lbl_1_bss_60 = fn_1_26D4(2);
    lbl_1_bss_64 = fn_1_26C0(3.5);
    lbl_1_bss_68 = fn_1_26C0(3.5);
}

/* Stage camera states and handlers. */
M720_PTMF lbl_1_data_4B8 = { 0, -1, fn_1_A39C };
M720_PTMF lbl_1_data_4C4 = { 0, -1, fn_1_A068 };
M720_PTMF lbl_1_data_4D0 = { 0, -1, fn_1_A068 };
M720_PTMF lbl_1_data_4DC = { 0, -1, fn_1_A06C };
void *lbl_1_data_4E8[] = { NULL, NULL, fn_1_A3F0, fn_1_A010 };
void *lbl_1_data_518[] = { NULL, NULL, fn_1_A5D0, fn_1_A584 };
/* Mic states and handlers. */
M720_PTMF lbl_1_data_528 = { 0, -1, fn_1_ABB0 };
M720_PTMF lbl_1_data_534 = { 0, -1, fn_1_AC24 };
M720_PTMF lbl_1_data_540 = { 0, -1, fn_1_ABA8 };
void *lbl_1_data_54C[] = { NULL, NULL, fn_1_A978, fn_1_AB60 };
void *lbl_1_data_594[] = { NULL, NULL, fn_1_AC4C, fn_1_ADC4, NULL };
/* Sign, debris, ripples and collision. */
M720_PTMF lbl_1_data_5A8 = { 0, -1, fn_1_B4C8 };
M720_PTMF lbl_1_data_5B4 = { 0, -1, fn_1_B560 };
M720_PTMF lbl_1_data_5C8 = { 0, -1, fn_1_C4A8 };
void *lbl_1_data_5D4[] = { NULL, NULL, fn_1_C2C0, fn_1_C360 };
void *lbl_1_data_5E4[] = { NULL, NULL, fn_1_B9D8, fn_1_BA6C };
void *lbl_1_data_5F4[] = { NULL, NULL, fn_1_B3F4, fn_1_B47C };
void *lbl_1_data_604[] = { NULL, NULL, fn_1_B0A4, fn_1_B174 };
void *lbl_1_data_614[] = { NULL, NULL, fn_1_CB24, fn_1_CBFC };
void *lbl_1_data_624[] = { NULL, NULL, fn_1_CB90, fn_1_CC48, NULL };
void *lbl_1_data_638[] = { NULL, NULL, fn_1_CF28, fn_1_CFE0, NULL, NULL, fn_1_DBE0, fn_1_DBD8, fn_1_D174, NULL };
/* Dropper states and handlers. */
M720_PTMF lbl_1_data_660 = { 0, -1, fn_1_E8C4 };
M720_PTMF lbl_1_data_66C = { 0, -1, fn_1_E970 };
M720_PTMF lbl_1_data_678 = { 0, -1, fn_1_E9B4 };
M720_PTMF lbl_1_data_684 = { 0, -1, fn_1_E9F8 };
M720_PTMF lbl_1_data_690 = { 0, -1, fn_1_EAE0 };
M720_PTMF lbl_1_data_69C = { 0, -1, fn_1_E424 };
M720_PTMF lbl_1_data_6A8 = { 0, -1, fn_1_E424 };
M720_PTMF lbl_1_data_6B4 = { 0, -1, fn_1_E78C };
float lbl_1_data_6C0 = 12.0f;
M720_PTMF lbl_1_data_6C4 = { 0, -1, fn_1_E424 };
M720_PTMF lbl_1_data_6D0 = { 0, -1, fn_1_E428 };
M720_PTMF lbl_1_data_6DC = { 0, -1, fn_1_E60C };
M720_PTMF lbl_1_data_6E8 = { 0, -1, fn_1_E6BC };
void *lbl_1_data_6F4[] = { NULL, NULL, fn_1_E270, fn_1_E3C4 };
void *lbl_1_data_704[] = { NULL, NULL, fn_1_F064, fn_1_F0D0, NULL };
/* ---- part 5: the two intro figures and the order of the players (F15C-10B64) ---- */

struct M720_SHOT_s;

/* One of the two figures in the intro (0x58; event id 6): follows a mesh of the intro shot's
   models, standing up, and shows itself on event 0. */

extern void *lbl_1_data_75C[];
extern M720_PTMF lbl_1_data_718;
extern M720_PTMF lbl_1_data_724;
extern M720_PTMF lbl_1_data_730;
extern M720_PTMF lbl_1_data_73C;

static inline void M720_FigureMot(M720_FIGURE *figure, u32 motion, u8 loop, float shift)
{
    if (figure->motion != motion) {
        fn_1_25B70(&figure->mm, motion, shift, 0.0f, loop ? 0x40000001 : 0);
        figure->motion = motion;
    }
}

static inline void M720_FigureBind(M720_EVDISPATCH *disp, M720_PTMF ptmf, void *obj, s32 key)
{
    M720_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_FAE0(disp, &bound, key);
}

static const u32 lbl_1_rodata_CA0[2] = { 0x62000B, 0x62000C };

M720_FIGURE *fn_1_F19C(M720_FIGURE *figure, u32 dataNum, s32 no)
{
    fn_1_25700(&figure->mm, dataNum);
    fn_1_1FE90(&figure->listener, 6);
    figure->vtbl = lbl_1_data_75C;
    figure->listener.vtbl = lbl_1_data_75C + 2;
    figure->no = no;
    figure->motion = -1;
    fn_1_1F1C0(&figure->disp, 0);
    M720_FigureBind(&figure->disp, lbl_1_data_718, figure, 0);
    M720_FigureBind(&figure->disp, lbl_1_data_724, figure, 1);
    M720_FigureBind(&figure->disp, lbl_1_data_730, figure, 3);
    figure->pos.x = 0.0f;
    figure->pos.y = 0.0f;
    figure->pos.z = 0.0f;
    figure->rot.x = 0.0f;
    figure->rot.y = 0.0f;
    figure->rot.z = 0.0f;
    fn_1_24A64(&figure->mm.model);
    fn_1_243A0(&figure->mm.model, 4);
    fn_1_2400C(&figure->mm.model, 1);
    fn_1_2412C(&figure->mm.model, &figure->pos);
    fn_1_241BC(&figure->mm.model, &figure->rot);
    fn_1_259B8(&figure->mm, (u32 *)lbl_1_rodata_CA0, 2);
    fn_1_F55C(figure, 0x62000C, 1, 8.0f);
    M720_SETSTATE(figure, lbl_1_data_73C);
    return figure;
}

M720_FIGURE *fn_1_F4D0(M720_FIGURE *figure, s16 del)
{
    if (figure) {
        figure->vtbl = lbl_1_data_75C;
        figure->listener.vtbl = lbl_1_data_75C + 2;
        fn_1_1F254(&figure->disp, -1);
        fn_1_1FF6C(&figure->listener, 0);
        fn_1_25890(&figure->mm, 0);
        if (del > 0) {
            fn_1_15080(figure);
        }
    }
    return figure;
}

void fn_1_F55C(M720_FIGURE *figure, u32 motion, u8 loop, float shift)
{
    M720_FigureMot(figure, motion, loop, shift);
}

void fn_1_F5EC(M720_FIGURE *figure)
{
    if (fn_1_14E38(&figure->state)) {
        M720_CALLPTMF1(figure->state, figure);
    }
}

void fn_1_F634(M720_FIGURE *figure) { }

/* Follows its mesh of the intro shot, standing up. */
void fn_1_F638(M720_FIGURE *figure)
{
    struct M720_SHOT_s *shot = lbl_1_bss_28;
    fn_1_F974(shot, &figure->pos, &figure->rot, figure->no);
    figure->rot.z = figure->rot.x = 0.0f;
    figure->pos.y = 0.0f;
    fn_1_2412C(&figure->mm.model, &figure->pos);
    fn_1_241BC(&figure->mm.model, &figure->rot);
}

/* Event 0: shows itself. */
void fn_1_F6DC(M720_FIGURE *figure)
{
    fn_1_24044(&figure->mm.model, 1);
}

void fn_1_F708(M720_FIGURE *figure) { }

void fn_1_F70C(M720_FIGURE *figure) { }

/* The intro shot (8; lbl_1_bss_28): two models with the meshes the figures follow. */

M720_SHOT *lbl_1_bss_28;

M720_SHOT *fn_1_F710(M720_SHOT *shot)
{
    s32 i;

    lbl_1_bss_28 = shot;
    __construct_array(shot->models, fn_1_C744, fn_1_C6C8, sizeof(M720_MODEL *), 2);
    M720_ModelSet(&shot->models[0], M720_ModelNew(0x62000D));
    M720_ModelSet(&shot->models[1], M720_ModelNew(0x62000E));
    for (i = 0; i < 2; i++) {
        s16 id = shot->models[i]->id;
        Hu3DMotionCalc(id);
        Hu3DModelTPLvlSet(id, 0.0f);
        fn_1_2400C(shot->models[i], 0x40000001);
    }
    return shot;
}

M720_SHOT *fn_1_F89C(M720_SHOT *shot, s16 del)
{
    if (shot) {
        __destroy_arr(shot->models, fn_1_C6C8, sizeof(M720_MODEL *), 2);
        if (shot) {
            lbl_1_bss_28 = NULL;
        }
        if (del > 0) {
            fn_1_15080(shot);
        }
    }
    return shot;
}

float fn_1_F918(M720_SHOT *shot, s32 i)
{
    s16 id = shot->models[i]->id;
    return Hu3DMotionTimeGet(id);
}

char lbl_1_data_748[] = "mesh";
char lbl_1_data_74D[] = "mesh3";
char *lbl_1_data_754[] = { lbl_1_data_748, lbl_1_data_74D };

/* Where mesh i is now, turned a quarter to face along its path; TRUE once the motion is done. */
u8 fn_1_F974(M720_SHOT *shot, HuVecF *pos, HuVecF *rot, s32 i)
{
    s16 id = shot->models[i]->id;
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(id, lbl_1_data_754[i]);

    if (obj) {
        pos->x = obj->mesh.curr.pos.x;
        pos->y = obj->mesh.curr.pos.y;
        pos->z = obj->mesh.curr.pos.z;
        rot->x = obj->mesh.curr.rot.x;
        rot->y = obj->mesh.curr.rot.y;
        rot->z = obj->mesh.curr.rot.z;
        if (i == 0) {
            rot->y += 90.0f;
        }
        if (i == 1) {
            rot->y -= 90.0f;
        }
    }
    return Hu3DMotionEndCheck(id) != 0;
}

void fn_1_FA7C(void **slot, void *obj)
{
    *slot = obj;
}

void *fn_1_FA84(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_28 = NULL;
        if (del > 0) {
            fn_1_15080(obj);
        }
    }
    return obj;
}

extern void *lbl_1_data_77C[];

void fn_1_FAE0(M720_EVDISPATCH *disp, M720_BOUND *bound, s32 key)
{
    M720_PTMFHANDLER *handler = fn_1_14F80(sizeof(M720_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_160;
        handler->vtbl = lbl_1_data_77C;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1F394(disp, (M720_EVHANDLER *)handler, key);
}

M720_PTMFHANDLER *fn_1_FB90(M720_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_77C;
        if (handler) {
            handler->vtbl = lbl_1_data_160;
        }
        if (del > 0) {
            fn_1_15080(handler);
        }
    }
    return handler;
}

void fn_1_FBFC(M720_PTMFHANDLER *handler, M720_EVMSG *msg)
{
    M720_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* The figure's listener methods, called with the listener (0x10 into it). */
#ifdef __MWERKS__
asm void fn_1_FC48(M720_LISTENER *listener)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_F5EC
}

asm M720_FIGURE *fn_1_FC50(M720_LISTENER *listener, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_F4D0
}
#else
void fn_1_FC48(M720_LISTENER *listener)
{
    fn_1_F5EC((M720_FIGURE *)((u8 *)listener - 0x10));
}

M720_FIGURE *fn_1_FC50(M720_LISTENER *listener, s16 del)
{
    return fn_1_F4D0((M720_FIGURE *)((u8 *)listener - 0x10), del);
}
#endif

/* ---- the order of the players ---- */

/* bind2nd(less<s32>(), *pivot) and its negation for the partitions. */

#define M720_LESS(x, pred) ((x) < *(pred)->pivot)
#define M720_NOTGREATER(x, pred) (!(*(pred)->pivot < (x)))

/* The player numbers sorted by group (group 0 first), as order[i] = player. */
static inline void M720_GroupOrder(s32 *order, s32 num)
{
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < num; i++) {
        order[i] = i | (GwPlayerConf[i].grpNo << 16);
    }
    fn_1_1005C(order, order + num);
    for (j = 0; j < num; j++) {
        order[j] &= 7;
    }
    for (k = 0; k < num; k++) { }
}

void fn_1_FC58(s32 *order, s32 num)
{
    M720_GroupOrder(order, num);
}

/* The first two players in group order. */
void fn_1_FD0C(s32 *out)
{
    s32 order[4];
    s32 i;

    M720_GroupOrder(order, 4);
    for (i = 0; i < 2; i++) {
        out[i] = order[i];
    }
}

/* The four players in group order. */
void fn_1_FDE8(s32 *out)
{
    s32 order[4];
    s32 i;

    M720_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

void fn_1_FEC4(s32 *out)
{
    s32 order[4];
    s32 i;

    M720_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

void fn_1_FFA0(s32 *order)
{
    M720_GroupOrder(order, 8);
}

s32 lbl_1_bss_70;
s8 lbl_1_bss_74;

void fn_1_1005C(s32 *first, s32 *last)
{
    s32 num;
    s32 *a;
    s32 *b;
    s32 *c;
    s32 *mid;
    s32 tmp;
    M720_PIVOT pred;

    for (;;) {
        num = last - first;
        if (num <= 1) {
            return;
        }
        if (num <= 20) {
            fn_1_10AC4(first, last);
            return;
        }
        if (!lbl_1_bss_74) {
            lbl_1_bss_70 = -4;
            lbl_1_bss_74 = 1;
        }
        a = first + (num / 4 + lbl_1_bss_70 % 5);
        if (++lbl_1_bss_70 >= 5) {
            lbl_1_bss_70 = -4;
        }
        b = first + (num * 3 / 4 + lbl_1_bss_70 % 5);
        if (++lbl_1_bss_70 >= 5) {
            lbl_1_bss_70 = -4;
        }
        c = last - 1;
        fn_1_102C0(a, b, c);
        pred.pivot = c;
        mid = fn_1_103B0(first, c, &pred);
        if (mid == first) {
            tmp = *mid;
            *mid = *c;
            *c = tmp;
            mid++;
            pred.pivot = first;
            first = fn_1_106DC(mid, last, &pred);
            continue;
        }
        if (mid - first < last - mid) {
            fn_1_1005C(first, mid);
            first = mid;
        }
        else {
            fn_1_1005C(mid, last);
            last = mid;
        }
    }
}


void fn_1_102C0(s32 *a, s32 *b, s32 *c)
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


s32 *fn_1_103B0(s32 *first, s32 *last, M720_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M720_LESS(*first, pred);
    last--;
    outLast = !M720_LESS(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M720_LESS(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M720_LESS(*first, pred)) {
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
        while (M720_LESS(*i, pred)) {
            i++;
        }
        while (!M720_LESS(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}


s32 *fn_1_106DC(s32 *first, s32 *last, M720_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M720_NOTGREATER(*first, pred);
    last--;
    outLast = !M720_NOTGREATER(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M720_NOTGREATER(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M720_NOTGREATER(*first, pred)) {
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
        while (M720_NOTGREATER(*i, pred)) {
            i++;
        }
        while (!M720_NOTGREATER(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}


void fn_1_10AC4(s32 *first, s32 *last)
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


/* Figure states and handlers. */
M720_PTMF lbl_1_data_718 = { 0, -1, fn_1_F6DC };
M720_PTMF lbl_1_data_724 = { 0, -1, fn_1_F708 };
M720_PTMF lbl_1_data_730 = { 0, -1, fn_1_F70C };
M720_PTMF lbl_1_data_73C = { 0, -1, fn_1_F638 };
void *lbl_1_data_75C[] = { NULL, NULL, NULL, NULL, fn_1_FC50, fn_1_FC48, fn_1_F5EC, fn_1_F4D0 };
void *lbl_1_data_77C[] = { NULL, NULL, fn_1_FB90, fn_1_FBFC, NULL };

/* The size of the heap that lib.c sets up for the game. */
const s32 lbl_1_rodata_6C0 = 0x200000;

__declspec(section ".ctors") static void (*const lbl_1_ctors[])(void) = {
    fn_1_2640,
    fn_1_7320,
    fn_1_9C98,
    fn_1_F11C,
};
