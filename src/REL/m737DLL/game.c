#include "REL/m737DLL.h"
#include "REL/m737DLL_vec.h"
#include "game/mg/score.h"
#include "game/mic.h"
#include "game/mg/colman.h"
void fn_800821B0(void);

/* m737: an engine REL (see lib.c). The game code below is the minigame itself. TODO describe */


void __construct_array(void *block, void *ctor, void *dtor, u32 size, u32 num);
void __destroy_arr(void *block, void *dtor, u32 size, u32 num);

static inline void *M737_VecData(M737_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M737_VecFree(M737_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_1812C(data);
}

static inline void M737_VecInit(M737_VECTOR *vec)
{
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
}


#define M737_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M737_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))
#define M737_SETSTATE(obj, lbl)      \
    {                                \
        M737_PTMF next = lbl;        \
        (obj)->state = next;         \
    }
/* Virtual deleting destructor of a listener (vtable at 0x8). */
#define M737_VDEL(obj, del) ((void *(*)(void *, s16))((M737_LISTENER *)(obj))->vtbl[2])((obj), (del))
/* An absolute value written as a macro: its argument is evaluated again for the result. */
#define M737_ABS(x) ((x) < 0 ? -(x) : (x))

/* A handler that calls a member function on an object (registered with an event dispatcher). */
typedef struct M737_PTMFHANDLER_s {
    void **vtbl; /* 0x00 */
    M737_PTMF ptmf; /* 0x04 */
    void *obj; /* 0x10 */
} M737_PTMFHANDLER;

typedef struct M737_BOUND_s {
    M737_PTMF ptmf;
    void *obj;
} M737_BOUND;

/* ---- The game (game.c) ---- */
/* MSL's fpclassify for a float: 1 NaN, 2 infinite, 3 zero, 4 normal, 5 subnormal. */
static inline int M737_FpClass(float x)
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

/* ---- game types ---- */

typedef struct M737_EASECAM_s {
    M737_CAMERA cam; /* 0x00 */
    HuVecF pos; /* 0x24 */
    HuVecF target; /* 0x30 */
} M737_EASECAM;

typedef struct M737_STAGECAM_s {
    M737_LISTENER listener; /* 0x00 */
    M737_MODEL model; /* 0x10 */
    u8 pad12[2];
    M737_EASECAM view; /* 0x14 */
    u8 pad50[0x10];
    M737_CAMERA mirror; /* 0x60 */
    M737_EVDISPATCH disp; /* 0x84 */
    M737_PTMF state; /* 0x8C */
} M737_STAGECAM;

typedef struct M737_INPUT_s {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float mag; /* 0x08 */
    u32 btn; /* 0x0C: pressed this frame */
    u32 btnHeld; /* 0x10 */
} M737_INPUT;

typedef struct M737_GPLAYER_s M737_GPLAYER;

typedef struct M737_CTRL_s {
    void **vtbl; /* 0x00 */
    M737_INPUT input; /* 0x04 */
    u32 pad18[2]; /* 0x18 */
    M737_GPLAYER *player; /* 0x20 */
    M737_COMPAD pad; /* 0x24 */
} M737_CTRL;

struct M737_GPLAYER_s {
    M737_LISTENER listener; /* 0x00 */
    s16 model; /* 0x10 */
    s16 charModel; /* 0x12 */
    s32 playerNo; /* 0x14 */
    MGPLAYER *actor; /* 0x18 */
    M737_CTRL *ctrl; /* 0x1C */
    HuVecF pos; /* 0x20 */
    HuVecF rot; /* 0x2C */
    float rotY; /* 0x38 */
    u8 pad3C[0xC];
    u8 idle; /* 0x48 */
    u8 pad49[3];
    s32 hits; /* 0x4C */
    u8 free; /* 0x50: not holding a crate */
    u8 match; /* 0x51: the crate held is the one asked for */
    u8 pad52[2];
    s32 want; /* 0x54: the kind of the crate held, or -1 */
    u8 grab; /* 0x58 */
    u8 done; /* 0x59 */
    u8 pad5A[2];
    struct M737_CRATE_s *crate; /* 0x5C */
    s32 slot; /* 0x60 */
    s32 team; /* 0x64 */
    M737_EVDISPATCH disp; /* 0x68 */
    M737_PTMF state; /* 0x70 */
    s32 stateNo; /* 0x7C */
    u32 motNo; /* 0x80 */
    M737_VECTOR mots; /* 0x84: s16 motion ids */
};

typedef struct M737_FAN_s {
    M737_LISTENER listener; /* 0x00 */
    M737_MOTMODEL model; /* 0x10 */
    HuVecF pos; /* 0x20 */
    HuVecF rot; /* 0x2C */
    u32 motion; /* 0x38 */
    M737_MOTMODEL *mirror; /* 0x3C: the reflection (scaled -1 in y) */
    float time; /* 0x40: seconds */
    float frame; /* 0x44 */
    u8 idle; /* 0x48 */
    u8 pad49[3];
    M737_PTMF state; /* 0x4C */
    M737_EVDISPATCH disp; /* 0x58 */
} M737_FAN;

typedef struct M737_BOARD_s {
    M737_LISTENER listener; /* 0x00 */
    s32 unk10; /* 0x10 */
    s32 unk14[4]; /* 0x14 */
    u8 flag24[4]; /* 0x24 */
    s32 unk28[4]; /* 0x28 */
    s32 unk38[4]; /* 0x38 */
    s32 target[4]; /* 0x48: the crate each player is after, or -1 */
    s32 unk58[4]; /* 0x58 */
    HuVecF cratePos[18]; /* 0x68 */
    s32 owner[18]; /* 0x140: the team holding each crate, or -1 */
    u8 present[18]; /* 0x188 */
    u8 pad19A[2];
    s32 score[2]; /* 0x19C */
} M737_BOARD;

typedef struct M737_CRATELIST_s {
    u32 pad0; /* 0x00 */
    s32 numOwn; /* 0x04 */
    s32 own[18]; /* 0x08 */
    s32 numFree; /* 0x50 */
    s32 free[18]; /* 0x54 */
    s32 numOther; /* 0x9C */
    s32 other[18]; /* 0xA0 */
} M737_CRATELIST;

typedef struct M737_HOOKBASE_s {
    M737_LISTENER listener; /* 0x00 */
    M737_HOOKOBJ hook; /* 0x10 */
} M737_HOOKBASE;

typedef struct M737_TEXHOLD_s {
    M737_EVRECV recv; /* 0x00 */
    u32 unk4; /* 0x04 */
    M737_VECTOR anims; /* 0x08: ANIMDATA * */
    M737_VECTOR models; /* 0x14: M737_MODEL * */
    M737_VECTOR kinds; /* 0x20: M737_MODEL *, one per crate kind */
    struct M737_SCORES_s *clock; /* 0x2C */
} M737_TEXHOLD;

typedef struct M737_WORLD_s {
    u32 events; /* 0x00 */
    M737_GOBJMAN man; /* 0x04 */
    M737_TEXHOLD hold; /* 0x34 */
} M737_WORLD;

typedef struct M737_GAME_s {
    M737_MGCORE core; /* 0x000 */
    M737_THREAD thread; /* 0x030 */
    M737_WORLD *world; /* 0x368 */
    u32 pad36C; /* 0x36C */
} M737_GAME;

typedef struct M737_PADCTRL_s {
    M737_CTRL base; /* 0x00 */
    s32 padNo; /* 0x48 */
} M737_PADCTRL;

typedef struct M737_COMCTRL_s {
    M737_CTRL base; /* 0x00 */
    s32 level; /* 0x48 */
    s32 target; /* 0x4C: the crate it goes for */
    HuVecF goal; /* 0x50 */
    float time; /* 0x5C: seconds since the round started */
    float wait; /* 0x60 */
    float waitTime; /* 0x64 */
    float roam; /* 0x68 */
    float roamTime; /* 0x6C */
    s32 history[32]; /* 0x70: the crates it has gone for */
    s32 numHistory; /* 0xF0 */
    s32 mode; /* 0xF4: -1 press at once, 0 roam first, 1 pick again, 2 wait then press */
    M737_PTMF state; /* 0xF8 */
    M737_EVDISPATCH disp; /* 0x104 */
} M737_COMCTRL;

typedef struct M737_SCRCOPY_s {
    M737_LISTENER listener; /* 0x00 */
    M737_HOOKOBJ hook; /* 0x10 */
    GXTexObj tex; /* 0x18 */
    M737_VECTOR buf; /* 0x38: vector<u8> */
} M737_SCRCOPY;

typedef struct M737_DUST_s {
    M737_LISTENER listener; /* 0x00 */
    M737_PARTICLE part; /* 0x10 */
} M737_DUST;

typedef struct M737_BUBBLES_s {
    s16 id; /* 0x00 */
    u8 pad2[2];
    ANIMDATA *anim; /* 0x04 */
    HU3D_PARTICLE *particle; /* 0x08 */
    HuVecF pos; /* 0x0C */
    HuVecF drift; /* 0x18 */
    u8 active; /* 0x24 */
    u8 stop; /* 0x25: no new bubbles */
    u8 pad26[2];
} M737_BUBBLES;

typedef struct M737_STEAM_s {
    M737_LISTENER listener; /* 0x00 */
    M737_PARTICLE part; /* 0x10 */
} M737_STEAM;

typedef struct M737_SPARKS_s {
    M737_LISTENER listener; /* 0x00 */
    M737_PARTICLE part; /* 0x10 */
} M737_SPARKS;

typedef struct M737_ROUNDTIMER_s {
    M737_TIMER timer; /* 0x00 */
} M737_ROUNDTIMER;

typedef struct M737_SCORES_s {
    M737_ICONROW *rows[2]; /* 0x00 */
} M737_SCORES;

typedef struct M737_SIGN_s {
    M737_LISTENER listener; /* 0x00 */
    M737_MODEL *models[6]; /* 0x10: one per kind */
    u8 pad28[0xC];
    float scroll; /* 0x34 */
    float warp; /* 0x38 */
    float tpLvl; /* 0x3C */
    M737_VECTOR order; /* 0x40: vector<s32>, the kinds in the order shown */
    s32 next; /* 0x4C */
    ANIMDATA *anims[2]; /* 0x50: the ripple maps */
    s32 anim; /* 0x58 */
    float zoom; /* 0x5C */
    s32 time; /* 0x60 */
    s32 kind; /* 0x64: the kind shown */
    u8 ready; /* 0x68 */
    u8 pad69;
    s16 lights[6]; /* 0x6A */
    M737_PTMF state; /* 0x78 */
    M737_MODEL *frame; /* 0x84 */
} M737_SIGN;

typedef struct M737_JUDGE_s {
    M737_LISTENER listener; /* 0x00 */
    M737_ROUNDTIMER *timer; /* 0x10 */
    M737_SIGN *sign; /* 0x14 */
    u8 timeUp; /* 0x18 */
    u8 over; /* 0x19 */
    u8 pad1A[2];
    s32 round; /* 0x1C */
    s32 kind; /* 0x20: the kind asked for */
    s32 points[2]; /* 0x24 */
    u8 won[2]; /* 0x2C */
    u8 pad2E[2];
    s32 winner; /* 0x30: the team that scored this round */
    u8 done; /* 0x34 */
    u8 pad35[3];
    M737_EVDISPATCH disp; /* 0x38 */
    M737_PTMF state; /* 0x40 */
    s32 stateNo; /* 0x4C */
} M737_JUDGE;

struct M737_CRATE_s {
    M737_LISTENER listener; /* 0x00 */
    M737_MODEL model; /* 0x10 */
    u8 pad12[2];
    HuVecF home; /* 0x14 */
    HuVecF pos; /* 0x20 */
    HuVecF rot; /* 0x2C */
    float fall; /* 0x38 */
    s32 slot; /* 0x3C */
    s32 kind; /* 0x40 */
    u8 gone; /* 0x44: held by a player */
    u8 lit; /* 0x45: a player is next to it (this frame) */
    u8 pad46[2];
    float time; /* 0x48 */
    float scale; /* 0x4C */
    u8 carried; /* 0x50: cleared off the wall */
    u8 match; /* 0x51: scored */
    u8 pad52[2];
    s32 unk54; /* 0x54 */
    s32 step; /* 0x58 */
    s32 owner; /* 0x5C: the scoring player's team times two */
    s32 place; /* 0x60: which of the team's two places */
    u8 settled; /* 0x64 */
    u8 pad65[3];
    s32 rise; /* 0x68 */
    float dist; /* 0x6C */
    HuVecF vel; /* 0x70 */
    M737_BUBBLES *bubbles; /* 0x7C */
    M737_EVDISPATCH disp; /* 0x80 */
    M737_PTMF state; /* 0x88 */
};

typedef struct M737_CRATE_s M737_CRATE;

typedef struct M737_PIVOT_s {
    u8 op;
    s32 *pivot;
} M737_PIVOT;

typedef struct M737_S32X4_s {
    s32 v[4];
} M737_S32X4;

/* ---- prototypes ---- */
void fn_1_0(M737_CTRL *ctrl);
M737_PADCTRL *fn_1_80(M737_PADCTRL *ctrl, M737_GPLAYER *player);
void fn_1_11C(M737_PADCTRL *ctrl, M737_INPUT *input);
M737_COMCTRL *fn_1_380(M737_COMCTRL *ctrl, M737_GPLAYER *player, s32 level);
M737_COMCTRL *fn_1_66C(M737_COMCTRL *ctrl, s16 del);
void fn_1_6F0(M737_COMCTRL *ctrl, M737_INPUT *input);
void fn_1_78C(M737_COMCTRL *ctrl, M737_INPUT *input);
void fn_1_790(M737_COMCTRL *ctrl, M737_INPUT *input);
void fn_1_86C(M737_COMCTRL *ctrl, M737_INPUT *input);
void fn_1_B04(M737_COMCTRL *ctrl);
void fn_1_BA4(M737_COMCTRL *ctrl, M737_INPUT *input);
void fn_1_C70(M737_COMCTRL *ctrl);
void fn_1_C98(M737_COMCTRL *ctrl);
void fn_1_D50(M737_COMCTRL *ctrl);
u8 fn_1_13C0(M737_COMCTRL *ctrl, s32 crate);
void fn_1_140C(M737_COMCTRL *ctrl, M737_EVMSG *msg);
void fn_1_14A0(M737_COMCTRL *ctrl, M737_EVMSG *msg);
void fn_1_14E4(M737_COMCTRL *ctrl, M737_EVMSG *msg);
M737_PADCTRL *fn_1_1528(M737_PADCTRL *ctrl, s16 del);
M737_CTRL *fn_1_15A0(M737_CTRL *ctrl, s16 del);
void fn_1_1604(M737_CTRL *ctrl);
void fn_1_1608(M737_EVDISPATCH *disp, M737_BOUND *bound, s32 key);
M737_EVHANDLER *fn_1_16B8(M737_EVHANDLER *handler, s16 del);
M737_PTMFHANDLER *fn_1_1710(M737_PTMFHANDLER *handler, s16 del);
void fn_1_177C(M737_PTMFHANDLER *handler, M737_EVMSG *msg);
M737_SCRCOPY *fn_1_17C8(M737_SCRCOPY *copy);
M737_VECTOR *fn_1_1930(M737_VECTOR *vec, s16 del);
M737_VECTOR *fn_1_19C4(M737_VECTOR *vec, s16 del);
M737_SCRCOPY *fn_1_1A50(M737_SCRCOPY *copy, s16 del);
void fn_1_1BC4(M737_SCRCOPY *copy);
void fn_1_1BC8(M737_SCRCOPY *copy, Mtx view);
M737_DUST *fn_1_1CDC(M737_DUST *dust, ANIMDATA *anim, HuVecF *pos);
M737_DUST *fn_1_1F2C(M737_DUST *dust, s16 del);
void fn_1_1F9C(M737_DUST *dust);
void fn_1_2014(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_2154(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M737_BUBBLES *fn_1_2198(M737_BUBBLES *b, HuVecF *pos);
M737_BUBBLES *fn_1_2358(M737_BUBBLES *b, s16 del);
void fn_1_23B8(M737_BUBBLES *b, HU3D_PARTICLE_DATA *p);
void fn_1_24D8(M737_BUBBLES *b);
void fn_1_2704(M737_BUBBLES *b, HuVecF *pos);
void fn_1_276C(M737_BUBBLES *b, HuVecF *drift);
void fn_1_2788(M737_BUBBLES *b, HuVecF *pos);
void fn_1_291C(M737_BUBBLES *b);
s32 fn_1_2928(HU3D_PARTICLE_DATA *p);
M737_STEAM *fn_1_2A50(M737_STEAM *steam, ANIMDATA *anim, HuVecF *pos);
M737_STEAM *fn_1_2C74(M737_STEAM *steam, s16 del);
void fn_1_2CE4(M737_STEAM *steam);
void fn_1_2CE8(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_2D38(M737_STEAM *steam, HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
s32 fn_1_3184(HU3D_PARTICLE_DATA *p);
M737_SPARKS *fn_1_3414(M737_SPARKS *s, ANIMDATA *anim, HuVecF *pos);
M737_SPARKS *fn_1_37AC(M737_SPARKS *s, s16 del);
void fn_1_381C(M737_SPARKS *s);
void fn_1_38AC(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_38FC(M737_SPARKS *s, HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M737_VECTOR *fn_1_3AC8(M737_VECTOR *vec, s16 del);
void fn_1_3B4C(M737_VECTOR *vec, u32 num, void *value);
void fn_1_3C44(void);
asm void fn_1_3C84(void);
asm void fn_1_3C8C(void);
asm void fn_1_3C94(void);
M737_HOOKBASE *fn_1_3C9C(M737_HOOKBASE *obj, s16 del);
void *fn_1_3D1C(void *obj, s16 del);
ANIMDATA *fn_1_3D78(u32 dataNum);
M737_TEXHOLD *fn_1_3DC4(M737_TEXHOLD *hold);
M737_TEXHOLD *fn_1_4028(M737_TEXHOLD *hold, s16 del);
void fn_1_4224(M737_TEXHOLD *hold);
void fn_1_4268(M737_TEXHOLD *hold);
void fn_1_42AC(M737_TEXHOLD *hold);
void fn_1_4530(M737_TEXHOLD *hold);
s32 fn_1_45A0(s32 max);
void fn_1_45C8(M737_TEXHOLD *hold);
M737_VECTOR *fn_1_4DD0(M737_VECTOR *vec, s16 del);
M737_VECTOR *fn_1_4E64(M737_VECTOR *vec, s16 del);
void fn_1_4EF0(M737_TEXHOLD *hold);
void fn_1_4FD0(M737_TEXHOLD *hold);
void fn_1_4FD4(M737_TEXHOLD *hold);
void fn_1_504C(M737_TEXHOLD *hold, M737_EVMSG *msg);
void fn_1_50C4(M737_TEXHOLD *hold, M737_EVMSG *msg);
void fn_1_50C8(M737_TEXHOLD *hold, M737_EVMSG *msg);
struct M737_SCORES_s **fn_1_51A0(struct M737_SCORES_s **ptr, s16 del);
M737_VECTOR *fn_1_51F8(M737_VECTOR *vec, s16 del);
M737_VECTOR *fn_1_528C(M737_VECTOR *vec, s16 del);
M737_VECTOR *fn_1_5318(M737_VECTOR *vec, s16 del);
M737_VECTOR *fn_1_53AC(M737_VECTOR *vec, s16 del);
M737_VECTOR *fn_1_5438(M737_VECTOR *vec, s16 del);
void *fn_1_5874(void *obj, s16 del);
void fn_1_58D0(M737_VECTOR *vec);
M737_GAME *fn_1_596C(M737_GAME *game);
M737_GAME *fn_1_5A74(M737_GAME *game, s16 del);
void fn_1_5B40(M737_GAME *game);
void fn_1_5BF0(M737_GAME *game);
void fn_1_5C2C(M737_GAME *game);
M737_VECTOR *fn_1_6030(M737_VECTOR *vec, s16 del);
M737_VECTOR *fn_1_60C4(M737_VECTOR *vec, s16 del);
u8 fn_1_6150(M737_GAME *game);
void fn_1_618C(M737_GAME *game);
u8 fn_1_6190(M737_GAME *game);
M737_WORLD **fn_1_61E0(M737_WORLD **owner, s16 del);
void fn_1_6288(void);
asm void fn_1_62BC(void);
asm void fn_1_62C4(void);
M737_FAN *fn_1_62CC(M737_FAN *fan, s32 no, u32 dataNum, HuVecF *pos, HuVecF *rot);
void fn_1_67A8(M737_FAN *fan, u32 dataNum, u8 loop);
M737_FAN *fn_1_68B4(M737_FAN *fan, s16 del);
void fn_1_693C(M737_FAN *fan);
void fn_1_6984(M737_FAN *fan);
void fn_1_6990(M737_FAN *fan);
void fn_1_6A9C(M737_FAN *fan);
void fn_1_6BA8(M737_FAN *fan, s32 winner, u8 noState);
void fn_1_70A0(M737_FAN *fan);
void fn_1_71B0(M737_FAN *fan, M737_EVMSG *msg);
void fn_1_728C(M737_FAN *fan, M737_EVMSG *msg);
void fn_1_7368(M737_FAN *fan, M737_EVMSG *msg);
void fn_1_7444(M737_FAN *fan, M737_EVMSG *msg);
void fn_1_7528(M737_EVDISPATCH *disp, M737_BOUND *bound, s32 key);
M737_PTMFHANDLER *fn_1_75D8(M737_PTMFHANDLER *handler, s16 del);
void fn_1_7644(M737_PTMFHANDLER *handler, M737_EVMSG *msg);
M737_BOARD *fn_1_7690(M737_BOARD *board);
M737_BOARD *fn_1_77F4(M737_BOARD *board, s16 del);
void fn_1_7874(M737_BOARD *board);
void fn_1_7878(M737_BOARD *board, s32 value);
s32 fn_1_7880(M737_BOARD *board);
void fn_1_7888(M737_BOARD *board, s32 team);
void fn_1_78A0(M737_BOARD *board);
s32 fn_1_78D8(M737_BOARD *board, s32 team);
void fn_1_78E8(M737_BOARD *board, s32 i, s32 value);
s32 fn_1_78F8(M737_BOARD *board, s32 i);
void fn_1_7908(M737_BOARD *board, s32 i, u8 value);
u8 fn_1_7918(M737_BOARD *board, s32 i);
void fn_1_7924(M737_BOARD *board, s32 i, s32 value);
s32 fn_1_7934(M737_BOARD *board, s32 i);
void fn_1_7944(M737_BOARD *board, s32 i, s32 value);
s32 fn_1_7954(M737_BOARD *board, s32 i);
void fn_1_7964(M737_BOARD *board, s32 i, s32 crate);
s32 fn_1_7974(M737_BOARD *board, s32 i);
void fn_1_7984(M737_BOARD *board, s32 i, s32 value);
s32 fn_1_7994(M737_BOARD *board, s32 i);
void fn_1_79A4(M737_BOARD *board);
void fn_1_79DC(M737_BOARD *board, s32 crate, HuVecF *pos);
HuVecF fn_1_7A18(M737_BOARD *board, s32 crate);
void fn_1_7A40(M737_BOARD *board, s32 crate, s32 team);
s32 fn_1_7A50(M737_BOARD *board, s32 crate);
void fn_1_7A60(M737_BOARD *board, s32 crate, u8 present);
u8 fn_1_7A6C(M737_BOARD *board, s32 crate);
void fn_1_7A78(M737_BOARD *board, s32 team, M737_CRATELIST *out, u8 reverse);
u8 fn_1_7BD0(M737_BOARD *board, s32 crate);
void *fn_1_7C30(void *obj, s16 del);
void ObjectSetup(void);
void fn_1_7CE4(void);
M737_STAGECAM *fn_1_7D64(M737_STAGECAM *sc);
M737_MODEL *fn_1_8170(M737_MODEL *model, s16 del);
void fn_1_81D0(M737_STAGECAM *sc);
void fn_1_8224(M737_STAGECAM *sc);
void fn_1_8228(M737_STAGECAM *sc);
void fn_1_825C(M737_STAGECAM *sc, M737_EVMSG *msg);
void fn_1_846C(M737_STAGECAM *sc, float rate);
M737_STAGECAM *fn_1_8544(M737_STAGECAM *sc, s16 del);
void fn_1_85D8(M737_EVDISPATCH *disp, M737_BOUND *bound, s32 key);
M737_PTMFHANDLER *fn_1_8688(M737_PTMFHANDLER *handler, s16 del);
void fn_1_86F4(M737_PTMFHANDLER *handler, M737_EVMSG *msg);
M737_CTRL *fn_1_8740(M737_GPLAYER *gp, s32 playerNo);
M737_GPLAYER *fn_1_8808(M737_GPLAYER *gp, s32 playerNo, s32 *order);
M737_GPLAYER *fn_1_9088(M737_GPLAYER *gp, s16 del);
BOOL fn_1_9184(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_91FC(M737_GPLAYER *gp);
void fn_1_920C(M737_GPLAYER *gp, s32 no);
void fn_1_93CC(M737_GPLAYER *gp);
u8 fn_1_9440(M737_GPLAYER *gp, HuVecF *pos);
void fn_1_9524(M737_GPLAYER *gp, M737_GPLAYER *other);
u8 fn_1_96B0(M737_GPLAYER *gp);
u8 fn_1_994C(M737_GPLAYER *gp);
void fn_1_99B4(M737_GPLAYER *gp);
void fn_1_99C0(M737_GPLAYER *gp);
void fn_1_99C4(M737_GPLAYER *gp);
void fn_1_9BD4(M737_GPLAYER *gp);
void fn_1_9BE0(M737_GPLAYER *gp);
void fn_1_9E08(M737_GPLAYER *gp);
void fn_1_A054(M737_GPLAYER *gp);
void fn_1_A218(M737_GPLAYER *gp);
void fn_1_A3F0(M737_GPLAYER *gp, s32 winner);
void fn_1_A814(M737_GPLAYER *gp);
void fn_1_AA20(M737_GPLAYER *gp);
void fn_1_AB00(M737_GPLAYER *gp);
void fn_1_AB04(M737_GPLAYER *gp);
void fn_1_AB40(M737_GPLAYER *gp);
void fn_1_AB74(M737_GPLAYER *gp);
void fn_1_AC08(M737_GPLAYER *gp, u32 dataNum);
void fn_1_AC7C(M737_GPLAYER *gp, u32 no, u8 loop, float shift);
void fn_1_AD3C(M737_GPLAYER *gp, M737_EVMSG *msg);
void fn_1_AF30(M737_GPLAYER *gp, M737_EVMSG *msg);
void fn_1_B0EC(M737_GPLAYER *gp, M737_EVMSG *msg);
void fn_1_B350(M737_GPLAYER *gp, M737_EVMSG *msg);
void fn_1_B54C(M737_GPLAYER *gp);
void fn_1_B5E4(M737_GPLAYER *gp, M737_EVMSG *msg);
void fn_1_B7D0(M737_GPLAYER *gp, M737_EVMSG *msg);
void fn_1_BB98(M737_GPLAYER *gp, M737_EVMSG *msg);
void fn_1_BC28(M737_GPLAYER *gp, u8 won);
M737_VECTOR *fn_1_BD5C(M737_VECTOR *vec, s16 del);
M737_VECTOR *fn_1_BDF0(M737_VECTOR *vec, s16 del);
M737_VECTOR *fn_1_BE7C(M737_VECTOR *vec, s16 del);
s16 *fn_1_BF00(M737_VECTOR *vec, u32 i);
void fn_1_BF78(M737_VECTOR *vec, s16 *pos, s32 num, s16 *value);
M737_PTMFHANDLER *fn_1_C328(M737_PTMFHANDLER *handler, s16 del);
M737_CTRL **fn_1_C394(M737_CTRL **owner, s16 del);
void fn_1_C410(M737_EVDISPATCH *disp, M737_BOUND *bound, s32 key);
void fn_1_C4C0(M737_PTMFHANDLER *handler, M737_EVMSG *msg);
void fn_1_C50C(void);
M737_JUDGE *fn_1_C5C8(M737_JUDGE *judge);
M737_JUDGE *fn_1_C924(M737_JUDGE *judge, s16 del);
void fn_1_C9BC(M737_JUDGE *judge, s32 no);
void fn_1_CBF4(M737_JUDGE *judge);
void fn_1_CC3C(M737_JUDGE *judge);
void fn_1_CC40(M737_JUDGE *judge);
void fn_1_CF40(M737_JUDGE *judge);
u8 fn_1_D20C(M737_JUDGE *judge);
void fn_1_D328(M737_JUDGE *judge);
void fn_1_D6B0(M737_JUDGE *judge);
void fn_1_DAB0(M737_JUDGE *judge);
void fn_1_E2A8(M737_JUDGE *judge);
void fn_1_E508(M737_JUDGE *judge);
void fn_1_E81C(M737_JUDGE *judge);
void fn_1_E8EC(M737_JUDGE *judge);
void fn_1_EBE4(M737_JUDGE *judge);
void fn_1_EE90(M737_JUDGE *judge);
void fn_1_EE94(M737_JUDGE *judge);
void fn_1_F204(M737_JUDGE *judge, M737_EVMSG *msg);
void fn_1_F438(M737_JUDGE *judge, M737_EVMSG *msg);
void fn_1_F6D8(M737_JUDGE *judge, M737_EVMSG *msg);
void fn_1_F938(M737_JUDGE *judge, M737_EVMSG *msg);
void *fn_1_FA20(void *obj, s16 del);
void fn_1_FA7C(M737_EVDISPATCH *disp, M737_BOUND *bound, s32 key);
M737_PTMFHANDLER *fn_1_FB2C(M737_PTMFHANDLER *handler, s16 del);
void fn_1_FB98(M737_PTMFHANDLER *handler, M737_EVMSG *msg);
s32 fn_1_FBE4(s32 max);
M737_SCORES *fn_1_FC0C(M737_SCORES *scores);
M737_SCORES *fn_1_FE00(M737_SCORES *scores, s16 del);
void fn_1_FE7C(M737_SCORES *scores);
void fn_1_FE9C(M737_SCORES *scores, s32 team, s32 points);
M737_ROUNDTIMER *fn_1_FEEC(M737_ROUNDTIMER *timer);
M737_ROUNDTIMER *fn_1_FF74(M737_ROUNDTIMER *timer, s16 del);
void fn_1_FFE8(M737_ROUNDTIMER *timer);
void fn_1_10048(M737_ROUNDTIMER *timer);
void fn_1_10070(M737_ROUNDTIMER *timer);
u8 fn_1_10098(M737_ROUNDTIMER *timer);
M737_SIGN *fn_1_100C0(M737_SIGN *sign);
M737_SIGN *fn_1_10634(M737_SIGN *sign, s16 del);
void fn_1_10754(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *mat);
void fn_1_10794(M737_SIGN *sign, HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *mat);
void fn_1_10BDC(M737_SIGN *sign);
void fn_1_10C24(M737_SIGN *sign);
void fn_1_10C28(M737_SIGN *sign);
void fn_1_10D88(M737_SIGN *sign);
void fn_1_11038(M737_SIGN *sign);
void fn_1_11124(M737_SIGN *sign);
void fn_1_112F4(M737_SIGN *sign);
void fn_1_1134C(M737_SIGN *sign);
void fn_1_113A8(M737_SIGN *sign);
void fn_1_11558(M737_SIGN *sign);
M737_ICONROW **fn_1_115E4(M737_ICONROW **owner, s16 del);
M737_ICONROW **fn_1_11660(M737_ICONROW **owner);
void fn_1_1168C(M737_ICONROW **owner, M737_ICONROW *row);
void *fn_1_11694(void *obj, s16 del);
void *fn_1_116F0(void *obj, s16 del);
M737_CRATE *fn_1_11760(M737_CRATE *crate, M737_MODEL *src, s32 slot, s32 kind, HuVecF *home);
M737_CRATE *fn_1_11C7C(M737_CRATE *crate, s16 del);
void fn_1_11D1C(M737_CRATE *crate);
void fn_1_11D6C(M737_CRATE *crate);
void fn_1_11D70(M737_CRATE *crate);
void fn_1_12074(M737_CRATE *crate);
void fn_1_121B8(M737_CRATE *crate, u8 value, s32 team);
void fn_1_121C0(M737_CRATE *crate, u8 value, s32 team);
void fn_1_121C8(M737_CRATE *crate);
void fn_1_121CC(M737_CRATE *crate);
void fn_1_12248(M737_CRATE *crate);
u8 fn_1_12600(M737_CRATE *crate);
u8 fn_1_126DC(M737_CRATE *crate);
void fn_1_127AC(M737_CRATE *crate);
void fn_1_127BC(M737_CRATE *crate, s32 owner);
void fn_1_128A8(M737_CRATE *crate);
void fn_1_1295C(M737_CRATE *crate);
void fn_1_1298C(M737_CRATE *crate, M737_EVMSG *msg);
void fn_1_12A50(M737_CRATE *crate, M737_EVMSG *msg);
void fn_1_12AC0(M737_CRATE *crate, M737_EVMSG *msg);
void fn_1_12B14(M737_EVDISPATCH *disp, M737_BOUND *bound, s32 key);
M737_PTMFHANDLER *fn_1_12BC4(M737_PTMFHANDLER *handler, s16 del);
void fn_1_12C30(M737_PTMFHANDLER *handler, M737_EVMSG *msg);
void fn_1_12C7C(s32 *order, s32 num);
void fn_1_12D30(s32 *out);
void fn_1_12E0C(s32 *out);
void fn_1_12EE8(s32 *out);
void fn_1_12FC4(s32 *order);
void fn_1_13080(s32 *first, s32 *last);
void fn_1_132E4(s32 *a, s32 *b, s32 *c);
s32 *fn_1_133D4(s32 *first, s32 *last, M737_PIVOT *pred);
s32 *fn_1_13700(s32 *first, s32 *last, M737_PIVOT *pred);
void fn_1_13AE8(s32 *first, s32 *last);
/* ==== Data declarations ==== */

extern M737_PTMF lbl_1_data_0;
extern M737_PTMF lbl_1_data_C;
extern M737_PTMF lbl_1_data_18;
extern M737_PTMF lbl_1_data_24;
extern M737_PTMF lbl_1_data_30;
extern M737_PTMF lbl_1_data_3C;
extern M737_PTMF lbl_1_data_48;
extern M737_PTMF lbl_1_data_54;
extern M737_PTMF lbl_1_data_60;
extern M737_PTMF lbl_1_data_6C;
extern M737_PTMF lbl_1_data_78;
extern M737_PTMF lbl_1_data_84;
extern M737_PTMF lbl_1_data_90;
extern M737_PTMF lbl_1_data_9C;
extern void *lbl_1_data_A8[5];
extern void *lbl_1_data_BC[5];
extern void *lbl_1_data_D0[5];
extern void *lbl_1_data_E4[4];
extern void *lbl_1_data_F4[5];
extern u32 lbl_1_data_108;
extern float lbl_1_data_10C;
extern void *lbl_1_data_110[4];
extern void *lbl_1_data_120[4];
extern void *lbl_1_data_130[4];
extern void *lbl_1_data_140[9];
extern void *lbl_1_data_164[8];
extern char lbl_1_data_184[];
extern u8 lbl_1_data_199[31];
extern void *lbl_1_data_1B8[4];
extern char lbl_1_data_1C8[];
extern u8 lbl_1_data_1E5[27];
extern void *lbl_1_data_200[12];
extern M737_PTMF lbl_1_data_230;
extern M737_PTMF lbl_1_data_23C;
extern M737_PTMF lbl_1_data_248;
extern M737_PTMF lbl_1_data_254;
extern M737_PTMF lbl_1_data_260;
extern M737_PTMF lbl_1_data_26C;
extern M737_PTMF lbl_1_data_278;
extern M737_PTMF lbl_1_data_284;
extern M737_PTMF lbl_1_data_290;
extern M737_PTMF lbl_1_data_29C;
extern M737_PTMF lbl_1_data_2A8;
extern M737_PTMF lbl_1_data_2B4;
extern M737_PTMF lbl_1_data_2C0;
extern M737_PTMF lbl_1_data_2CC;
extern M737_PTMF lbl_1_data_2D8;
extern M737_PTMF lbl_1_data_2E4;
extern M737_PTMF lbl_1_data_2F0;
extern void *lbl_1_data_2FC[4];
extern void *lbl_1_data_30C[5];
extern u32 lbl_1_data_320[6];
extern void *lbl_1_data_338[4];
extern M737_PTMF lbl_1_data_348;
extern M737_PTMF lbl_1_data_354;
extern M737_PTMF lbl_1_data_360;
extern void *lbl_1_data_36C[4];
extern void *lbl_1_data_37C[5];
extern float lbl_1_data_390;
extern M737_PTMF lbl_1_data_394;
extern M737_PTMF lbl_1_data_3A0;
extern M737_PTMF lbl_1_data_3AC;
extern M737_PTMF lbl_1_data_3B8;
extern M737_PTMF lbl_1_data_3C4;
extern M737_PTMF lbl_1_data_3D0;
extern M737_PTMF lbl_1_data_3DC;
extern M737_PTMF lbl_1_data_3E8;
extern M737_PTMF lbl_1_data_3F4;
extern M737_PTMF lbl_1_data_400;
extern M737_PTMF lbl_1_data_40C;
extern M737_PTMF lbl_1_data_418;
extern M737_PTMF lbl_1_data_424;
extern M737_PTMF lbl_1_data_430;
extern M737_PTMF lbl_1_data_43C;
extern M737_PTMF lbl_1_data_448;
extern u32 lbl_1_data_454[27];
extern void *lbl_1_data_4C0[4];
extern char lbl_1_data_4D0[];
extern char lbl_1_data_4EE[];
extern u8 lbl_1_data_50B[29];
extern void *lbl_1_data_528[4];
extern M737_PTMF lbl_1_data_538;
extern M737_PTMF lbl_1_data_544;
extern M737_PTMF lbl_1_data_550;
extern M737_PTMF lbl_1_data_55C;
extern M737_PTMF lbl_1_data_568;
extern M737_PTMF lbl_1_data_574;
extern M737_PTMF lbl_1_data_580;
extern M737_PTMF lbl_1_data_58C;
extern M737_PTMF lbl_1_data_598;
extern M737_PTMF lbl_1_data_5A4;
extern M737_PTMF lbl_1_data_5B0;
extern M737_PTMF lbl_1_data_5BC;
extern M737_PTMF lbl_1_data_5C8;
extern M737_PTMF lbl_1_data_5D4;
extern M737_PTMF lbl_1_data_5E0;
extern M737_PTMF lbl_1_data_5EC;
extern M737_PTMF lbl_1_data_5F8[12];
extern u32 lbl_1_data_688[2];
extern void *lbl_1_data_690[4];
extern void *lbl_1_data_6A0[4];
extern M737_PTMF lbl_1_data_6B0;
extern M737_PTMF lbl_1_data_6BC;
extern M737_PTMF lbl_1_data_6C8;
extern M737_PTMF lbl_1_data_6D4;
extern M737_PTMF lbl_1_data_6E0;
extern M737_PTMF lbl_1_data_6EC;
extern M737_PTMF lbl_1_data_6F8;
extern void *lbl_1_data_704[19];
extern M737_PTMF lbl_1_data_750;
extern M737_PTMF lbl_1_data_75C;
extern M737_PTMF lbl_1_data_768;
extern M737_PTMF lbl_1_data_774;
extern M737_PTMF lbl_1_data_780;
extern M737_PTMF lbl_1_data_78C;
extern M737_PTMF lbl_1_data_798;
extern M737_PTMF lbl_1_data_7A4;
extern M737_PTMF lbl_1_data_7B0;
extern M737_PTMF lbl_1_data_7BC;
extern M737_PTMF lbl_1_data_7C8;
extern M737_PTMF lbl_1_data_7D4;
extern M737_PTMF lbl_1_data_7E0;
extern void *lbl_1_data_7EC[4];
extern void *lbl_1_data_7FC[5];

M737_BOARD *lbl_1_bss_0;
M737_SCRCOPY *lbl_1_bss_8;
float lbl_1_bss_10;
M737_TEXHOLD *lbl_1_bss_14;
M737_ROUNDTIMER *lbl_1_bss_18;
M737_SCORES *lbl_1_bss_1C;
s32 lbl_1_bss_20;
s32 lbl_1_bss_24;
s32 lbl_1_bss_28;
M737_JUDGE *lbl_1_bss_2C;
s32 lbl_1_bss_38;
float lbl_1_bss_3C;
float lbl_1_bss_40;
s32 lbl_1_bss_48;
float lbl_1_bss_4C;
float lbl_1_bss_50;
float lbl_1_bss_54;
s8 lbl_1_bss_58;
s8 lbl_1_bss_60;
u8 lbl_1_bss_68;
s8 lbl_1_bss_69;
u8 lbl_1_bss_6A;
s8 lbl_1_bss_6B;
s32 lbl_1_bss_70;
s8 lbl_1_bss_74;

const float lbl_1_rodata_50[4] = { 0.25f, 0.20000000298023224f, 0.15000000596046448f, 0.10000000149011612f };
const float lbl_1_rodata_64[4] = { 3.0f, 2.0f, 1.0f, 0.5f };
const HuVecF lbl_1_rodata_120 = { 0.0f, 3000.0f, 2000.0f };
const HuVecF lbl_1_rodata_12C = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_154 = { 0.0f, 0.0f, 180.0f };
const HuVecF lbl_1_rodata_160[4] = { { -870.0f, 0.0f, -50.0f }, { -630.0f, 0.0f, -50.0f }, { 630.0f, 0.0f, -50.0f }, { 870.0f, 0.0f, -50.0f } };
const HuVecF lbl_1_rodata_190[4] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };
const HuVecF lbl_1_rodata_1F0[2] = { { -410.0f, 180.0f, -50.0f }, { 410.0f, 180.0f, -50.0f } };
const HuVecF lbl_1_rodata_250 = { 1.0f, -1.0f, 1.0f };
const HuVecF lbl_1_rodata_25C = { -1.0f, 1.0f, 1.0f };
const HuVecF lbl_1_rodata_268 = { -1.0f, -1.0f, 1.0f };
const HuVecF lbl_1_rodata_2C0 = { 0.0f, 400.0f, -100.0f };
const HuVecF lbl_1_rodata_2CC = { 0.0f, 1.0f, 0.0f };
const HuVecF lbl_1_rodata_2D8 = { 0.0f, 0.0f, 1.0f };
const HuVecF lbl_1_rodata_308 = { 0.0f, 400.0f, -150.0f };
const HuVecF lbl_1_rodata_314 = { 0.0f, 1.0f, 0.0f };
const HuVecF lbl_1_rodata_320 = { 0.0f, 0.0f, 1.0f };
const HuVecF lbl_1_rodata_348[4] = { { -440.0f, 2000.0f, 300.0f }, { -220.0f, 2000.0f, 300.0f }, { 220.0f, 2000.0f, 300.0f }, { 440.0f, 2000.0f, 300.0f } };
const HuVecF lbl_1_rodata_3A4[4] = { { -350.0f, 0.0f, 150.0f }, { -150.0f, 0.0f, 150.0f }, { 150.0f, 0.0f, 150.0f }, { 350.0f, 0.0f, 150.0f } };
const HuVecF lbl_1_rodata_41C = { 0.0f, 209.99998474121094f, -20.0f };
const HuVecF lbl_1_rodata_428 = { -29.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_434 = { 0.0f, 0.0f, -100.0f };
const HuVecF lbl_1_rodata_440 = { 0.0f, -0.5f, 1.0f };
const HuVecF lbl_1_rodata_450 = { 0.20000000298023224f, 0.20000000298023224f, 0.20000000298023224f };
const HuVecF lbl_1_rodata_45C = { 1.0f, 1.0f, -1.0f };
const float lbl_1_rodata_46C[6] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_524[4] = { { -870.0f, 40.0f, -300.0f }, { -630.0f, 40.0f, -300.0f }, { 630.0f, 40.0f, -300.0f }, { 870.0f, 40.0f, -300.0f } };
const GXColor lbl_1_rodata_84 = { 0xF0, 0xF0, 0xE6, 0x80 };
const GXColor lbl_1_rodata_138 = { 0xFF, 0xFF, 0xFF, 0xFF };
const u8 lbl_1_rodata_44C[4] = { 0xFF, 0xFF, 0xFF, 0xFF };
const s32 lbl_1_rodata_400[4] = { 0, 0, 576, 0 };
const u32 lbl_1_rodata_240[4] = { 0x00730004, 0x00730005, 0x00730006, 0x00730007 };
/* ---- file 1: the controllers, the floor reflection and the effects ---- */

/* A pad controller (0x4C). */

/* A computer controller (0x10C): goes for a crate (preferring the kind the board asks for, and
 * one its partner is not after), sometimes waits on it, and presses A next to it. */

/* The floor reflection (0x44, event id 6; its global is lbl_1_bss_8): camera 1's picture copied
 * into a texture each frame, drawn on the floor by the stage model. */

/* A puff of dust (0x1C, event id 6). */

/* Bubbles (0x28), not an object of their own. */

/* Steam rising from the two vents (0x1C, event id 6). */

/* Sparks (0x1C, event id 6). */

static inline void M737_Bind(M737_EVDISPATCH *disp, M737_PTMF ptmf, void *obj, s32 key)
{
    M737_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_1608(disp, &bound, key);
}

/* Read the controller's input (vtbl[3]). */
void fn_1_0(M737_CTRL *ctrl)
{
    ctrl->input.x = 0.0f;
    ctrl->input.y = 0.0f;
    ctrl->input.mag = 0.0f;
    ctrl->input.btn = 0;
    ctrl->input.btnHeld = 0;
    ((void (*)(M737_CTRL *, M737_INPUT *))ctrl->vtbl[3])(ctrl, &ctrl->input);
}

M737_PADCTRL *fn_1_80(M737_PADCTRL *ctrl, M737_GPLAYER *player)
{
    ctrl->base.vtbl = lbl_1_data_D0;
    ctrl->base.player = player;
    fn_1_18538(&ctrl->base.pad, 2, 0.0f);
    ctrl->base.vtbl = lbl_1_data_BC;
    ctrl->padNo = GwPlayerConf[player->playerNo].padNo;
    return ctrl;
}

void fn_1_11C(M737_PADCTRL *ctrl, M737_INPUT *input)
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

M737_COMCTRL *fn_1_380(M737_COMCTRL *ctrl, M737_GPLAYER *player, s32 level)
{
    ctrl->base.vtbl = lbl_1_data_D0;
    ctrl->base.player = player;
    fn_1_18538(&ctrl->base.pad, 2, 0.0f);
    ctrl->base.vtbl = lbl_1_data_A8;
    ctrl->level = level;
    ctrl->target = -1;
    ctrl->time = 0.0f;
    ctrl->mode = -1;
    fn_1_20FE4(&ctrl->disp, 0);
    M737_Bind(&ctrl->disp, lbl_1_data_0, ctrl, 4);
    M737_Bind(&ctrl->disp, lbl_1_data_C, ctrl, 5);
    M737_Bind(&ctrl->disp, lbl_1_data_18, ctrl, 8);
    ctrl->goal.x = 0.0f;
    ctrl->goal.y = 0.0f;
    ctrl->goal.z = 0.0f;
    ctrl->roam = 0.0f;
    ctrl->roamTime = 0.2f + fn_1_298FC(0.3f);
    M737_SETSTATE(ctrl, lbl_1_data_24);
    return ctrl;
}

/* Delete a computer controller. */
M737_COMCTRL *fn_1_66C(M737_COMCTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.vtbl = lbl_1_data_A8;
        fn_1_21078(&ctrl->disp, -1);
        if (ctrl) {
            ctrl->base.vtbl = lbl_1_data_D0;
            fn_1_185CC(&ctrl->base.pad, -1);
        }
        if (del > 0) {
            fn_1_1812C(ctrl);
        }
    }
    return ctrl;
}

/* The computer controller's input: run its state, then turn the pad toward the actor. */
void fn_1_6F0(M737_COMCTRL *ctrl, M737_INPUT *input)
{
    if (fn_1_17EE4(&ctrl->state)) {
        M737_CALLPTMF2(ctrl->state, ctrl, input);
    }
    fn_1_18900(&ctrl->base.pad, ctrl->base.player->actor);
    ctrl->time += 0.016666666666666666;
}

/* Computer state: nothing. */
void fn_1_78C(M737_COMCTRL *ctrl, M737_INPUT *input)
{
}

/* Computer state: roam for a moment, then pick a crate and go for it. */
void fn_1_790(M737_COMCTRL *ctrl, M737_INPUT *input)
{
    ctrl->roam += 0.016666666666666666;
    if (ctrl->roam >= ctrl->roamTime) {
        ctrl->roam = 0.0f;
        ctrl->roamTime = 0.2f + fn_1_298FC(0.3f);
        fn_1_D50(ctrl);
        ctrl->base.player->hits = 0;
        M737_SETSTATE(ctrl, lbl_1_data_30);
    }
}

/* Computer state: walk to the crate. Bumped too often, or another player after the same crate,
 * pick another; close enough (further when it may pick again), act by its mode. */
void fn_1_86C(M737_COMCTRL *ctrl, M737_INPUT *input)
{
    M737_GPLAYER *gp = ctrl->base.player;

    if (gp->free) {
        HuVecF pos = gp->pos;
        HuVecF d;
        float dist;
        float reach;
        M737_BOARD *board;
        s32 no;
        s32 hits;

        PSVECSubtract(&ctrl->goal, &pos, &d);
        dist = PSVECMag(&d);
        PSVECNormalize(&d, &d);
        PSVECScale(&d, &d, 10.0f);
        fn_1_186D0(&ctrl->base.pad, &d, 0.2f);
        board = lbl_1_bss_0;
        no = gp->playerNo;
        hits = gp->hits;
        if (hits > no * 4 + 4) {
            fn_1_D50(ctrl);
            gp->hits = 0;
        }
        else if (fn_1_7BD0(board, ctrl->target)) {
            fn_1_D50(ctrl);
            gp->hits = 0;
        }
        else {
            reach = 100.0f;
            if (ctrl->mode == 1 && dist > 300.0f) {
                reach = 400.0f;
            }
            if (!(dist > reach)) {
                if (ctrl->mode == -1) {
                    input->btn |= 0x100;
                    fn_1_18690(&ctrl->base.pad, input->btn);
                    fn_1_B04(ctrl);
                }
                else {
                    ctrl->history[ctrl->numHistory] = ctrl->target;
                    ctrl->numHistory++;
                    switch (ctrl->mode) {
                        case 0:
                            M737_SETSTATE(ctrl, lbl_1_data_3C);
                            break;
                        case 1:
                            fn_1_D50(ctrl);
                            break;
                        case 2:
                            input->btn |= 0x100;
                            fn_1_18690(&ctrl->base.pad, input->btn);
                            fn_1_B04(ctrl);
                            break;
                    }
                }
            }
        }
    }
}

/* Wait a little (by level) before going on. */
void fn_1_B04(M737_COMCTRL *ctrl)
{
    ctrl->wait = lbl_1_rodata_50[ctrl->level] + fn_1_298FC(0.1f);
    ctrl->waitTime = 0.0f;
    M737_SETSTATE(ctrl, lbl_1_data_48);
}

/* Computer state: waiting; when done, press A and pick the next crate. */
void fn_1_BA4(M737_COMCTRL *ctrl, M737_INPUT *input)
{
    ctrl->waitTime += 0.016666666666666666;
    if (ctrl->waitTime >= ctrl->wait) {
        input->btn |= 0x100;
        fn_1_18690(&ctrl->base.pad, input->btn);
        fn_1_D50(ctrl);
        ctrl->base.player->hits = 0;
        M737_SETSTATE(ctrl, lbl_1_data_54);
    }
}

void fn_1_C70(M737_COMCTRL *ctrl)
{
    fn_1_D50(ctrl);
}

/* Pick a random mode: one of three, one of two from level 2 on. */
void fn_1_C98(M737_COMCTRL *ctrl)
{
    ctrl->mode = M737_ABS(fn_1_29850()) % 3;
    if (ctrl->level >= 2) {
        ctrl->mode = M737_ABS(fn_1_29850()) % 2;
    }
}

/* Pick the crate to go for. While the round is young (by level), and other crates are left, it
 * takes one of the partner kind, or else any other, avoiding its partner's; otherwise one of the
 * kind the board asks for. A crate it has already gone for is roamed to first. */
void fn_1_D50(M737_COMCTRL *ctrl)
{
    M737_BOARD *board;
    s32 team;
    s32 no;
    s32 kind;
    M737_CRATELIST list;
    u8 early;
    s32 partner;
    s32 avoid;
    s32 crate;
    s32 i;

    ctrl->mode = -1;
    board = lbl_1_bss_0;
    team = ctrl->base.player->team;
    no = ctrl->base.player->playerNo;
    kind = fn_1_7880(board);
    fn_1_7A78(board, kind, &list, (fn_1_29850() & 1) != 0);
    early = 0;
    if (ctrl->time < lbl_1_rodata_64[ctrl->level]) {
        early = 1;
    }
    for (partner = 0; partner < 4; partner++) {
        if (partner != no && team == fn_1_7934(board, partner)) {
            break;
        }
    }
    avoid = fn_1_7994(board, partner);
    crate = 0;
    if ((list.numFree != 0 || list.numOther != 0) && early == 1) {
        if (list.numOther != 0) {
            for (i = 0; i < list.numOther; i++) {
                crate = list.other[i];
                if (avoid != crate) {
                    break;
                }
            }
            ctrl->target = crate;
        }
        else {
            for (i = 0; i < list.numFree; i++) {
                crate = list.free[i];
                if (avoid != crate) {
                    break;
                }
            }
            ctrl->target = crate;
        }
        fn_1_7984(board, no, ctrl->target);
        ctrl->goal = fn_1_7A18(board, ctrl->target);
        ctrl->mode = M737_ABS(fn_1_29850()) % 3;
        if (ctrl->level >= 2) {
            ctrl->mode = M737_ABS(fn_1_29850()) % 2;
        }
        if (fn_1_13C0(ctrl, ctrl->target) == 1) {
            M737_SETSTATE(ctrl, lbl_1_data_60);
        }
        else {
            M737_SETSTATE(ctrl, lbl_1_data_6C);
        }
    }
    else {
        float best = 10000.0f;
        s32 near = -1;
        HuVecF pos = ctrl->base.player->pos;

        if (list.numOwn != 0) {
            for (i = 0; i < list.numOwn; i++) {
                s32 c = list.own[i];
                if (avoid != c) {
                    HuVecF cpos = fn_1_7A18(board, c);
                    HuVecF d;
                    float dist;
                    PSVECSubtract(&cpos, &pos, &d);
                    dist = PSVECMag(&d);
                    if (!(dist > best)) {
                        near = c;
                    }
                }
            }
        }
        if (near != -1 || (list.numFree == 0 && list.numOther == 0)) {
            for (i = 0; i < list.numOwn; i++) {
                crate = list.own[i];
                if (avoid != crate) {
                    break;
                }
            }
            ctrl->target = crate;
        }
        else {
            ctrl->mode = M737_ABS(fn_1_29850()) % 3;
            if (ctrl->level >= 2) {
                ctrl->mode = M737_ABS(fn_1_29850()) % 2;
            }
            if (list.numOther != 0) {
                for (i = 0; i < list.numOther; i++) {
                    crate = list.other[i];
                    if (avoid != crate) {
                        break;
                    }
                }
                ctrl->target = crate;
            }
            else {
                for (i = 0; i < list.numFree; i++) {
                    crate = list.free[i];
                    if (avoid != crate) {
                        break;
                    }
                }
                ctrl->target = crate;
            }
        }
        fn_1_7984(board, no, ctrl->target);
        ctrl->goal = fn_1_7A18(board, ctrl->target);
        if (fn_1_13C0(ctrl, ctrl->target) == 1) {
            M737_SETSTATE(ctrl, lbl_1_data_78);
        }
        else {
            M737_SETSTATE(ctrl, lbl_1_data_84);
        }
    }
}

/* Whether the computer has already gone for a crate. */
u8 fn_1_13C0(M737_COMCTRL *ctrl, s32 crate)
{
    s32 i;
    for (i = 0; i < ctrl->numHistory; i++) {
        if (ctrl->history[i] == crate) {
            return TRUE;
        }
    }
    return FALSE;
}

/* Event 5 (play): start over and pick a crate. */
void fn_1_140C(M737_COMCTRL *ctrl, M737_EVMSG *msg)
{
    M737_BOARD *board;
    s32 no;

    ctrl->time = 0.0f;
    ctrl->numHistory = 0;
    ctrl->roam = 0.0f;
    board = lbl_1_bss_0;
    no = ctrl->base.player->playerNo;
    fn_1_7984(board, no, -1);
    fn_1_D50(ctrl);
}

/* Event 4: stop. */
void fn_1_14A0(M737_COMCTRL *ctrl, M737_EVMSG *msg)
{
    M737_SETSTATE(ctrl, lbl_1_data_90);
}

/* Event 8: stop. */
void fn_1_14E4(M737_COMCTRL *ctrl, M737_EVMSG *msg)
{
    M737_SETSTATE(ctrl, lbl_1_data_9C);
}

/* Delete a pad controller. */
M737_PADCTRL *fn_1_1528(M737_PADCTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.vtbl = lbl_1_data_BC;
        if (ctrl) {
            ctrl->base.vtbl = lbl_1_data_D0;
            fn_1_185CC(&ctrl->base.pad, -1);
        }
        if (del > 0) {
            fn_1_1812C(ctrl);
        }
    }
    return ctrl;
}

/* Delete a controller. */
M737_CTRL *fn_1_15A0(M737_CTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->vtbl = lbl_1_data_D0;
        fn_1_185CC(&ctrl->pad, -1);
        if (del > 0) {
            fn_1_1812C(ctrl);
        }
    }
    return ctrl;
}

void fn_1_1604(M737_CTRL *ctrl)
{
}

/* Register a member-function handler with a dispatcher (this file's copy). */
void fn_1_1608(M737_EVDISPATCH *disp, M737_BOUND *bound, s32 key)
{
    M737_PTMFHANDLER *handler = fn_1_1802C(sizeof(M737_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_F4;
        handler->vtbl = lbl_1_data_E4;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_211B8(disp, (M737_EVHANDLER *)handler, key);
}

/* The event handler base's destructor. */
M737_EVHANDLER *fn_1_16B8(M737_EVHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_F4;
        if (del > 0) {
            fn_1_1812C(handler);
        }
    }
    return handler;
}

M737_PTMFHANDLER *fn_1_1710(M737_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_E4;
        if (handler) {
            handler->vtbl = lbl_1_data_F4;
        }
        if (del > 0) {
            fn_1_1812C(handler);
        }
    }
    return handler;
}

void fn_1_177C(M737_PTMFHANDLER *handler, M737_EVMSG *msg)
{
    M737_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* The floor reflection: a 320x240 RGB565 texture filled from camera 1's picture each frame. */
M737_SCRCOPY *fn_1_17C8(M737_SCRCOPY *copy)
{
    u32 size;
    M737_VECTOR *buf;

    lbl_1_bss_8 = copy;
    fn_1_21CB4(&copy->listener, 6);
    fn_1_24248(&copy->hook);
    copy->listener.vtbl = lbl_1_data_164;
    copy->hook.vtbl = lbl_1_data_164 + 4;
    copy->listener.vtbl = lbl_1_data_140;
    copy->hook.vtbl = lbl_1_data_140 + 4;
    size = GXGetTexBufferSize(320, 240, GX_TF_RGB565, GX_FALSE, 0);
    buf = &copy->buf;
    M737_VecInit(buf);
    fn_1_3B4C(buf, size, &lbl_1_data_108);
    fn_1_261FC(&copy->hook.model, 1);
    fn_1_261C4(&copy->hook.model, 6);
    GXInitTexObj(&copy->tex, copy->buf.data, 320, 240, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&copy->tex, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    return copy;
}

/* Vector destructor. */
M737_VECTOR *fn_1_1930(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M737_VecData(vec)) {
            M737_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* Vector destructor. */
M737_VECTOR *fn_1_19C4(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M737_VecData(vec)) {
            M737_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* Delete the floor reflection, putting the TEV and texture coordinates back. */
M737_SCRCOPY *fn_1_1A50(M737_SCRCOPY *copy, s16 del)
{
    if (copy) {
        copy->listener.vtbl = lbl_1_data_140;
        copy->hook.vtbl = lbl_1_data_140 + 4;
        GXSetNumIndStages(0);
        GXSetTevDirect(GX_TEVSTAGE0);
        GXSetTevDirect(GX_TEVSTAGE1);
        GXSetTevDirect(GX_TEVSTAGE2);
        GXSetTexCoordScaleManually(GX_TEXCOORD0, GX_FALSE, 0, 0);
        GXSetTexCoordScaleManually(GX_TEXCOORD1, GX_FALSE, 0, 0);
        GXSetTexCoordScaleManually(GX_TEXCOORD2, GX_FALSE, 0, 0);
        if (&copy->buf && &copy->buf && &copy->buf && M737_VecData(&copy->buf)) {
            M737_VecFree(&copy->buf);
        }
        if (copy) {
            copy->listener.vtbl = lbl_1_data_164;
            copy->hook.vtbl = lbl_1_data_164 + 4;
            fn_1_2429C(&copy->hook, 0);
            fn_1_21D90(&copy->listener, 0);
        }
        if (copy) {
            lbl_1_bss_8 = NULL;
        }
        if (del > 0) {
            fn_1_1812C(copy);
        }
    }
    return copy;
}

void fn_1_1BC4(M737_SCRCOPY *copy)
{
}

/* The reflection's draw hook: project the picture onto the floor and copy camera 1's 320x240
 * picture into the texture. */
void fn_1_1BC8(M737_SCRCOPY *copy, Mtx view)
{
    HU3D_CAMERA *cam;
    Mtx proj;
    Mtx texMtx;

    GXLoadPosMtxImm(view, GX_PNMTX0);
    cam = &Hu3DCamera[0];
    GXSetNumTexGens(1);
    C_MTXLightPerspective(proj, cam->fov, cam->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXConcat(proj, view, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX0, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCopySrc(0, 0, 320, 240);
    GXSetTexCopyDst(320, 240, GX_TF_RGB565, GX_FALSE);
    GXCopyTex(copy->buf.data, GX_TRUE);
    Hu3DZClear();
}

/* A puff of dust at pos (32 particles). */
M737_DUST *fn_1_1CDC(M737_DUST *dust, ANIMDATA *anim, HuVecF *pos)
{
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *p;
    HU3D_PARTICLE_DATA *end;
    float a;

    fn_1_21CB4(&dust->listener, 6);
    dust->listener.vtbl = lbl_1_data_130;
    fn_1_29520(&dust->part, fn_1_2014, anim, 32);
    fn_1_25F50(&dust->part.model, pos);
    fn_1_261FC(&dust->part.model, 3);
    fn_1_261C4(&dust->part.model, 2);
    fn_1_2977C(&dust->part, 0.0f);
    fn_1_297C0(&dust->part, 0.0f);
    Hu3DParticleBlendModeSet(dust->part.model.id, 0);
    particle = fn_1_29634(&dust->part);
    p = particle->data;
    end = particle->data + particle->maxCnt;
    for (; p != end; p++) {
        a = fn_1_29934(-3.1415927f, 3.1415927f);
        p->vel.x = 7.0 * cos(a);
        p->vel.y = 0.33333334f;
        p->vel.z = 7.0 * sin(a);
        p->pos.x = 3.0f * p->vel.x;
        p->pos.y = 100.0f * fn_1_29934(0.0f, 0.5f);
        p->pos.z = 2.5f * p->vel.z;
        p->color.r = lbl_1_rodata_84.r;
        p->color.g = lbl_1_rodata_84.g;
        p->color.b = lbl_1_rodata_84.b;
        p->color.a = lbl_1_rodata_84.a;
        p->time = 0;
        p->parManId = (fn_1_29850() & 3) + 2;
        p->scale = 75.0f;
    }
    particle->dataCnt = 1;
    return dust;
}

M737_DUST *fn_1_1F2C(M737_DUST *dust, s16 del)
{
    if (dust) {
        dust->listener.vtbl = lbl_1_data_130;
        fn_1_295BC(&dust->part, 0);
        fn_1_21D90(&dust->listener, 0);
        if (del > 0) {
            fn_1_1812C(dust);
        }
    }
    return dust;
}

/* The dust's update: gone once no particle is left. */
void fn_1_1F9C(M737_DUST *dust)
{
    HU3D_PARTICLE *particle = fn_1_29634(&dust->part);
    if (particle->dataCnt == 0) {
        M737_DUST *p = dust;
        if (p) {
            M737_VDEL(p, 1);
        }
    }
}

/* The dust's particle hook: spread out and slow down, growing; fade in, then out. */
void fn_1_2014(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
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
        }
        else if (p->time == 1) {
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

/* The bubbles' particle hook. */
void fn_1_2154(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M737_BUBBLES *b = particle->work;
    fn_1_24D8(b);
}

/* A new bubble near the place, of a random colour. */
static inline void M737_BubbleNew(M737_BUBBLES *b, HU3D_PARTICLE_DATA *p)
{
    u32 c;

    p->time = 0;
    p->parManId = (fn_1_29850() & 0xF) + 7;
    p->pos.x = b->pos.x + fn_1_298FC(50.0f);
    p->pos.y = b->pos.y;
    p->pos.z = b->pos.z + fn_1_298FC(50.0f);
    p->scale = 100.0f * (0.2f + fn_1_298FC(0.2f));
    p->zRot = 0.017453292f * fn_1_298FC(360.0f);
    c = fn_1_29850();
    p->color.r = c;
    p->color.g = c >> 8;
    p->color.b = c >> 16;
    p->color.a = 0;
}

/* Bubbles at pos (128 particles), hidden until started. */
M737_BUBBLES *fn_1_2198(M737_BUBBLES *b, HuVecF *pos)
{
    s16 id;

    b->active = 0;
    b->stop = 0;
    b->anim = ((ANIMDATA **)lbl_1_bss_14->anims.data)[2];
    id = Hu3DParticleCreate(b->anim, 128);
    b->particle = Hu3DData[id].hookData;
    b->particle->work = b;
    Hu3DParticleHookSet(id, fn_1_2154);
    Hu3DParticleColSet(id, 0xFF, 0xFF, 0xFF);
    Hu3DParticleTPLvlSet(id, 0.0f);
    Hu3DParticleBlendModeSet(id, 1);
    Hu3DParticleHookSet(id, fn_1_2154);
    Hu3DModelLayerSet(id, 5);
    Hu3DModelCameraSet(id, 3);
    Hu3DModelPosSet(id, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(id, 0.0f, 0.0f, 0.0f);
    b->pos.x = pos->x;
    b->pos.y = pos->y;
    b->pos.z = pos->z;
    b->drift.x = 0.0f;
    b->drift.y = 0.0f;
    b->drift.z = 0.0f;
    b->id = id;
    return b;
}

M737_BUBBLES *fn_1_2358(M737_BUBBLES *b, s16 del)
{
    if (b) {
        b->particle->work = NULL;
        Hu3DModelKill(b->id);
        if (del > 0) {
            fn_1_1812C(b);
        }
    }
    return b;
}

void fn_1_23B8(M737_BUBBLES *b, HU3D_PARTICLE_DATA *p)
{
    M737_BubbleNew(b, p);
}

/* The bubbles: fade in, then out, spinning as they sink; once stopped and all gone, hidden. */
void fn_1_24D8(M737_BUBBLES *b)
{
    HU3D_MODEL *model;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *p;
    u8 allGone;
    s32 i;
    s32 a;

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
            M737_BubbleNew(b, p);
        }
        a = p->color.a;
        if (p->time == 0) {
            a += p->parManId;
            if (a > 0xFF) {
                a = 0xFF;
                p->time++;
            }
        }
        else {
            a -= p->parManId;
            if (a < 0) {
                a = 0;
                p->time = 0xFF;
            }
        }
        p->color.a = a;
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

/* Move the bubbles to pos and show them. */
void fn_1_2704(M737_BUBBLES *b, HuVecF *pos)
{
    b->pos.x = pos->x;
    b->pos.y = pos->y;
    b->pos.z = pos->z;
    b->active = 1;
    b->stop = 0;
    Hu3DModelAttrReset(b->id, 1);
}

void fn_1_276C(M737_BUBBLES *b, HuVecF *drift)
{
    b->drift.x = drift->x;
    b->drift.y = drift->y;
    b->drift.z = drift->z;
}

/* Start the bubbles at pos with every bubble new, at a random alpha. */
void fn_1_2788(M737_BUBBLES *b, HuVecF *pos)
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
        M737_BubbleNew(b, p);
        p->color.a = M737_ABS((u8)fn_1_29850());
    }
}

void fn_1_291C(M737_BUBBLES *b)
{
    b->stop = 1;
}

/* A new steam puff at the vent. */
static inline s32 M737_SteamNew(HU3D_PARTICLE_DATA *p)
{
    p->vel.x = 0.0f;
    p->vel.y = 0.0f;
    p->vel.z = 0.0f;
    p->scale = 50.0f;
    p->pos.x = fn_1_29934(-50.0f, 50.0f);
    p->pos.y = 0.5f * p->scale;
    p->pos.z = fn_1_29934(-50.0f, 50.0f);
    p->time = 0;
    p->parManId = 0.5f * (7.0f + fn_1_298FC(15.0f));
    p->zRot = fn_1_298FC(6.2831855f);
    p->color.a = 0;
    return 0;
}

s32 fn_1_2928(HU3D_PARTICLE_DATA *p)
{
    return M737_SteamNew(p);
}

/* Steam at pos (16 particles, blue-grey, additive). */
M737_STEAM *fn_1_2A50(M737_STEAM *steam, ANIMDATA *anim, HuVecF *pos)
{
    HU3D_PARTICLE_DATA *p;
    HU3D_PARTICLE_DATA *end;

    fn_1_21CB4(&steam->listener, 6);
    fn_1_29520(&steam->part, fn_1_2CE8, anim, 16);
    steam->listener.vtbl = lbl_1_data_120;
    Hu3DParticleColSet((steam ? &steam->part : (M737_PARTICLE *)NULL)->model.id, 0x40, 0x40, 0xE0);
    Hu3DParticleBlendModeSet((steam ? &steam->part : (M737_PARTICLE *)NULL)->model.id, 1);
    fn_1_261C4(&steam->part.model, 2);
    fn_1_261FC(&steam->part.model, 2);
    fn_1_25F50(&steam->part.model, pos);
    p = fn_1_2966C(&steam->part);
    end = fn_1_296BC(&steam->part);
    for (; p != end; p++) {
        M737_SteamNew(p);
        p->color.a = 0xFF;
    }
    return steam;
}

M737_STEAM *fn_1_2C74(M737_STEAM *steam, s16 del)
{
    if (steam) {
        steam->listener.vtbl = lbl_1_data_120;
        fn_1_295BC(&steam->part, 0);
        fn_1_21D90(&steam->listener, 0);
        if (del > 0) {
            fn_1_1812C(steam);
        }
    }
    return steam;
}

void fn_1_2CE4(M737_STEAM *steam)
{
}

/* The steam's particle hook. */
void fn_1_2CE8(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M737_STEAM *steam = particle->work;
    fn_1_2D38(steam, model, particle, mtx);
}

/* The steam: up to ten spent puffs start again each frame; each fades in, then out, shrinks,
 * rises under negative gravity (capped) and draws in toward the vent. */
void fn_1_2D38(M737_STEAM *steam, HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *p = particle->data;
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;
    s32 budget = 10;
    HU3D_PARTICLE_DATA *q = particle->data;
    HU3D_PARTICLE_DATA *qend = particle->data + particle->maxCnt;

    for (; q != qend; q++) {
        if (!(q->scale > 0.0f)) {
            M737_SteamNew(q);
            if (--budget < 0) {
                break;
            }
        }
    }
    for (; p != end; p++) {
        float vy;
        float dy;
        switch (p->time) {
            case 0:
                M737_SteamNew(p);
                p->time++;
            case 1:
                p->color.a += p->parManId;
                if (p->color.a < 0xE6) {
                    break;
                }
                p->color.a = 0xFF;
                p->time++;
            case 2:
                p->color.a -= p->parManId;
                if (p->color.a <= 0xF) {
                    p->color.a = 0;
                    p->time = 0;
                }
                break;
        }
        p->scale -= 0.08333333333333333;
        if (p->scale < 0.0f) {
            p->scale = 0.0f;
        }
        vy = p->vel.y;
        p->vel.y += 0.5f * lbl_1_bss_10;
        if (p->vel.y > 2.0f * lbl_1_bss_10) {
            p->vel.y = 3.0f * lbl_1_bss_10;
        }
        dy = 0.5f * (vy + p->vel.y);
        p->pos.y += dy;
        p->pos.x *= 0.95f;
        p->pos.z *= 0.95f;
    }
}

/* A new spark from the centre: thrown out and up, of a random colour. */
static inline s32 M737_SparkNew(HU3D_PARTICLE_DATA *p)
{
    float a = fn_1_29934(-3.1415927f, 3.1415927f);
    p->vel.x = 0.016666666666666666 * (100.0 * (2.0 * cos(a)));
    p->vel.y = 0.016666666666666666 * (100.0f * (1.0f + fn_1_298FC(5.0f)));
    p->vel.z = 0.016666666666666666 * (100.0 * (2.0 * sin(a)));
    p->pos.x = 0.0f;
    p->pos.y = 100.0f * fn_1_29934(0.0f, 0.5f);
    p->pos.z = 0.0f;
    p->scale = 100.0f * (0.3f + fn_1_298FC(0.4f));
    p->zRot = 0.017453292f * fn_1_298FC(360.0f);
    p->pos.x = 0.0f;
    p->pos.y = 0.0f;
    p->pos.z = 0.0f;
    p->time = 0;
    p->parManId = 0.5f * (7.0f + fn_1_298FC(15.0f));
    p->zRot = fn_1_298FC(6.2831855f);
    {
        u32 c = fn_1_29850();
        p->color.r = c;
        p->color.g = c >> 8;
        p->color.b = c >> 16;
    }
    p->color.a = 0xFF;
    return 0;
}

s32 fn_1_3184(HU3D_PARTICLE_DATA *p)
{
    return M737_SparkNew(p);
}

/* A burst of sparks at pos (32 particles, orange, additive). */
M737_SPARKS *fn_1_3414(M737_SPARKS *s, ANIMDATA *anim, HuVecF *pos)
{
    HU3D_PARTICLE_DATA *p;
    HU3D_PARTICLE_DATA *end;
    HU3D_PARTICLE *particle;

    fn_1_21CB4(&s->listener, 6);
    fn_1_29520(&s->part, fn_1_38AC, anim, 32);
    s->listener.vtbl = lbl_1_data_110;
    Hu3DParticleColSet((s ? &s->part : (M737_PARTICLE *)NULL)->model.id, 0xE0, 0x60, 0x30);
    Hu3DParticleBlendModeSet((s ? &s->part : (M737_PARTICLE *)NULL)->model.id, 1);
    fn_1_261C4(&s->part.model, 4);
    fn_1_261FC(&s->part.model, 3);
    fn_1_25F50(&s->part.model, pos);
    p = fn_1_2966C(&s->part);
    end = fn_1_296BC(&s->part);
    for (; p != end; p++) {
        M737_SparkNew(p);
    }
    particle = fn_1_29634(s ? &s->part : (M737_PARTICLE *)NULL);
    particle->dataCnt = 1;
    return s;
}

M737_SPARKS *fn_1_37AC(M737_SPARKS *s, s16 del)
{
    if (s) {
        s->listener.vtbl = lbl_1_data_110;
        fn_1_295BC(&s->part, 0);
        fn_1_21D90(&s->listener, 0);
        if (del > 0) {
            fn_1_1812C(s);
        }
    }
    return s;
}

/* The sparks' update: gone once no spark is left. */
void fn_1_381C(M737_SPARKS *s)
{
    HU3D_PARTICLE *particle = fn_1_29634(s ? &s->part : (M737_PARTICLE *)NULL);
    if (particle->dataCnt == 0) {
        M737_SPARKS *p = s;
        if (p) {
            M737_VDEL(p, 1);
        }
    }
}

/* The sparks' particle hook. */
void fn_1_38AC(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M737_SPARKS *s = particle->work;
    fn_1_38FC(s, model, particle, mtx);
}

/* The sparks: fall under gravity, spinning and slowing, until below -300; then fade out. */
void fn_1_38FC(M737_SPARKS *s, HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *p = particle->data;
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;

    particle->dataCnt = 0;
    for (; p != end; p++) {
        if (p->time >= 2) {
            continue;
        }
        if (p->time == 0) {
            if (p->pos.y > -300.0f) {
                float vy = p->vel.y;
                float dy;
                p->vel.y += -lbl_1_bss_10;
                dy = 0.5f * (vy + p->vel.y);
                p->zRot += 0.017453292f;
                p->vel.x *= 0.99f;
                p->vel.z *= 0.99f;
                p->pos.x += p->vel.x;
                p->pos.y += dy;
                p->pos.z += p->vel.z;
            }
            else {
                p->time++;
            }
        }
        else if (p->time == 1) {
            s32 a = p->color.a - 16;
            if (a < 0) {
                a = 0;
                p->time++;
            }
            p->color.a = a;
        }
        particle->dataCnt++;
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

/* Vector destructor. */
M737_VECTOR *fn_1_3AC8(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M737_VecData(vec)) {
            M737_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* vector<u8>(num, *value) */
void fn_1_3B4C(M737_VECTOR *vec, u32 num, void *value)
{
    u8 *data;
    s8 *p;
    u32 n;

    if (num == 0) {
        return;
    }
    if (num > 0xFFFFFFFF) {
        fprintf(M737_STDERR, "vector length error\n");
        fn_800F6464();
    }
    data = fn_1_1802C(num);
    if (data == NULL) {
        fprintf(M737_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    vec->data = data;
    vec->size = num;
    vec->cap = num;
    for (n = num, p = vec->data; n != 0; n--) {
        *p++ = *(s8 *)value;
    }
}

/* File 1's static initialiser: the gravity per frame squared. */
void fn_1_3C44(void)
{
    lbl_1_bss_10 = 0.016666666666666666 * (0.016666666666666666 * lbl_1_data_10C);
}
/* ---- file 2: the texture holder, the stage, the game object and its script ---- */

/* A listener with a model hook (vtables at 0x8 and 0x14). */

/* The texture holder (its global is lbl_1_bss_14): the game's sprite animations, its models, the
 * stage's six crate models (copied for every crate) and the timer object. It listens on channels
 * 0 and 2. */

/* The game's world: the event queue, the object manager and the texture holder. */


/* The hook base's destructor, called through the hook. */
asm void fn_1_3C84(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_3C9C
}

/* The hook object's draw hook (file 1), called through the hook. */
asm void fn_1_3C8C(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_1BC8
}

/* The hook object's destructor (file 1), called through the hook. */
asm void fn_1_3C94(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_1A50
}

/* Hook listener base destructor. */
M737_HOOKBASE *fn_1_3C9C(M737_HOOKBASE *obj, s16 del)
{
    if (obj) {
        obj->listener.vtbl = lbl_1_data_164;
        obj->hook.vtbl = lbl_1_data_164 + 4;
        fn_1_2429C(&obj->hook, 0);
        fn_1_21D90(&obj->listener, 0);
        if (del > 0) {
            fn_1_1812C(obj);
        }
    }
    return obj;
}

/* Destructor of an owner whose global is lbl_1_bss_8. */
void *fn_1_3D1C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_8 = NULL;
        if (del > 0) {
            fn_1_1812C(obj);
        }
    }
    return obj;
}

/* Load a sprite animation and keep it in memory. */
ANIMDATA *fn_1_3D78(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    HuSprAnimLock(anim);
    return anim;
}

/* The texture holder: loads the game's four sprite animations and listens on channels 0 and 2. */
M737_TEXHOLD *fn_1_3DC4(M737_TEXHOLD *hold)
{
    ANIMDATA *anim;

    lbl_1_bss_14 = hold;
    fn_1_1C780(&hold->recv);
    hold->recv.vtbl = lbl_1_data_1B8;
    M737_VecInit(&hold->anims);
    M737_VecInit(&hold->models);
    M737_VecInit(&hold->kinds);
    hold->clock = NULL;
    anim = fn_1_3D78(0x730008);
    fn_1_54BC(&hold->anims, (u32 *)hold->anims.data + hold->anims.size, 1, (u32 *)&anim);
    anim = fn_1_3D78(0x730009);
    fn_1_54BC(&hold->anims, (u32 *)hold->anims.data + hold->anims.size, 1, (u32 *)&anim);
    anim = fn_1_3D78(0x73000A);
    fn_1_54BC(&hold->anims, (u32 *)hold->anims.data + hold->anims.size, 1, (u32 *)&anim);
    anim = fn_1_3D78(0x73000B);
    fn_1_54BC(&hold->anims, (u32 *)hold->anims.data + hold->anims.size, 1, (u32 *)&anim);
    fn_1_1C888(&hold->recv, 0);
    fn_1_1C888(&hold->recv, 2);
    return hold;
}

/* Texture holder destructor: kill the animations, delete the models and the clock, free the lists. */
M737_TEXHOLD *fn_1_4028(M737_TEXHOLD *hold, s16 del)
{
    void (*kill)(ANIMDATA *);
    ANIMDATA **it;
    ANIMDATA **end;

    if (hold) {
        hold->recv.vtbl = lbl_1_data_1B8;
        kill = HuSprAnimKill;
        end = (ANIMDATA **)hold->anims.data + hold->anims.size;
        for (it = (ANIMDATA **)hold->anims.data; it != end; it++) {
            kill(*it);
        }
        fn_1_58D0(&hold->models);
        fn_1_58D0(&hold->kinds);
        if (&hold->clock) {
            fn_1_FE00(hold->clock, 1);
        }
        if (&hold->kinds && &hold->kinds && &hold->kinds && M737_VecData(&hold->kinds)) {
            M737_VecFree(&hold->kinds);
        }
        if (&hold->models && &hold->models && &hold->models && M737_VecData(&hold->models)) {
            M737_VecFree(&hold->models);
        }
        if (&hold->anims && &hold->anims && &hold->anims && M737_VecData(&hold->anims)) {
            M737_VecFree(&hold->anims);
        }
        fn_1_1C79C(&hold->recv, 0);
        if (hold) {
            lbl_1_bss_14 = NULL;
        }
        if (del > 0) {
            fn_1_1812C(hold);
        }
    }
    return hold;
}

/* Make the stage camera (file 4). */
void fn_1_4224(M737_TEXHOLD *hold)
{
    void *obj = fn_1_1802C(0x98);
    if (obj) {
        obj = fn_1_7D64(obj);
    }
}

/* Make the scoreboard (file 3). */
void fn_1_4268(M737_TEXHOLD *hold)
{
    void *obj = fn_1_1802C(0x1A4);
    if (obj) {
        obj = fn_1_7690(obj);
    }
}

/* The stage: its two models (the second is the collision map), the light and the shadow. */
void fn_1_42AC(M737_TEXHOLD *hold)
{
    M737_MODEL *model;
    M737_MODEL *bg;
    M737_MODEL *col;
    HuVecF lightPos;
    HuVecF target;
    GXColor color;
    HuVecF dir;
    HuVecF pos;
    HuVecF up;
    s16 colId[1];

    Hu3DBGColorSet(0, 0, 0);
    model = fn_1_1802C(sizeof(M737_MODEL));
    if (model) {
        model = fn_1_25984(model, 0x730000);
    }
    bg = model;
    model = fn_1_1802C(sizeof(M737_MODEL));
    if (model) {
        model = fn_1_25984(model, 0x730001);
    }
    col = model;
    fn_1_262E8(bg, 0);
    fn_1_261C4(bg, 1);
    fn_1_261FC(bg, 3);
    fn_1_269B0(bg);
    fn_1_25E30(col, 1);
    fn_1_54BC(&hold->models, (u32 *)hold->models.data + hold->models.size, 1, (u32 *)&bg);
    fn_1_54BC(&hold->models, (u32 *)hold->models.data + hold->models.size, 1, (u32 *)&col);
    lightPos = lbl_1_rodata_120;
    target = lbl_1_rodata_12C;
    color = lbl_1_rodata_138;
    PSVECSubtract(&target, &lightPos, &dir);
    PSVECNormalize(&dir, &dir);
    Hu3DShadowMultiCreate(45.0f, 1.0f, 10000.0f, 3);
    PSVECScale(&dir, &pos, -3000.0f);
    PSVECAdd(&pos, &target, &pos);
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Hu3DShadowMultiPosSet(&pos, &up, &target, 3);
    Hu3DShadowMultiColSet(0, 0, 0x40, 3);
    Hu3DShadowMultiTPLvlSet(0.45f, 3);
    colId[0] = col->id;
    MgActorColMapInit(colId, 1, 0x28);
}

/* Make the two players (file 4) in a random order. */
void fn_1_4530(M737_TEXHOLD *hold)
{
    s32 order[4];
    s32 i;

    fn_1_12EE8(order);
    for (i = 0; i < 4; i++) {
        void *obj = fn_1_1802C(0x90);
        if (obj) {
            obj = fn_1_8808(obj, i, order);
        }
    }
}

/* [0, max) */
s32 fn_1_45A0(s32 max)
{
    return fn_1_29878(max);
}

/* The crates: loads the six crate models, sets up two rows of eight lamps along the sides, deals
 * the 18 crates (three of each kind, shuffled) onto two 3x3 grids, one per team, and puts up the
 * four corner posts. */
void fn_1_45C8(M737_TEXHOLD *hold)
{
    s32 i;
    M737_MODEL *model;
    HuVecF rot;
    HuVecF pos;
    float x;
    M737_VECTOR kinds;
    s32 kind;
    u32 *first;
    u32 *last;
    s32 n;
    s32 no;
    s32 team;
    s32 row;
    s32 col;
    HuVecF postPos[4];
    HuVecF postRot[4];

    for (i = 0; i < 6; i++) {
        model = fn_1_1802C(sizeof(M737_MODEL));
        if (model) {
            model = fn_1_25984(model, 0x73000C + i);
        }
        fn_1_25E30(model, 1);
        fn_1_54BC(&hold->kinds, (u32 *)hold->kinds.data + hold->kinds.size, 1, (u32 *)&model);
    }
    rot = lbl_1_rodata_154;
    for (i = 0; i < 8; i++) {
        model = fn_1_1802C(sizeof(M737_MODEL));
        if (model) {
            model = fn_1_25C84(model, *(M737_MODEL **)hold->kinds.data);
        }
        x = (i / 4 != 0) ? 120.00001f : -120.00001f;
        pos.x = x - 750.0f;
        pos.y = 100.0f * (0.1f * (i % 4));
        pos.z = -300.0f;
        fn_1_25F50(model, &pos);
        fn_1_25FE0(model, &rot);
        fn_1_25E68(model, 1);
    }
    for (i = 0; i < 8; i++) {
        model = fn_1_1802C(sizeof(M737_MODEL));
        if (model) {
            model = fn_1_25C84(model, *(M737_MODEL **)hold->kinds.data);
        }
        x = (i / 4 != 0) ? 120.00001f : -120.00001f;
        pos.x = 750.0f + x;
        pos.y = 100.0f * (0.1f * (i % 4));
        pos.z = -300.0f;
        fn_1_25F50(model, &pos);
        fn_1_25FE0(model, &rot);
        fn_1_25E68(model, 1);
    }
    M737_VecInit(&kinds);
    for (i = 0; i < 18; i++) {
        kind = i % 6;
        fn_1_54BC(&kinds, (u32 *)kinds.data + kinds.size, 1, (u32 *)&kind);
    }
    /* random_shuffle */
    last = (u32 *)kinds.data + kinds.size;
    first = kinds.data;
    n = last - first;
    if (n > 1) {
        for (last--; first < last; first++, n--) {
            u32 *other = first + fn_1_29878(n);
            u32 t = *first;
            *first = *other;
            *other = t;
        }
    }
    no = 0;
    for (team = 0; team < 2; team++) {
        for (row = 0; row < 3; row++) {
            for (col = 0; col < 3; col++, no++) {
                void *obj;
                if (no < 9) {
                    pos.x = 100.0f * (2.2f * col) - 550.0f;
                }
                else {
                    pos.x = 550.0f - 100.0f * (2.2f * col);
                }
                pos.y = 0.0f;
                pos.z = 160.0f + 100.0f * (2.6f * row);
                kind = ((s32 *)kinds.data)[no];
                obj = fn_1_1802C(0x94);
                if (obj) {
                    obj = fn_1_11760(obj, ((M737_MODEL **)hold->kinds.data)[kind], no, kind, &pos);
                }
            }
        }
    }
    memcpy(postPos, &lbl_1_rodata_160, sizeof(postPos));
    memcpy(postRot, &lbl_1_rodata_190, sizeof(postRot));
    for (i = 0; i < 4; i++) {
        void *obj = fn_1_1802C(0x60);
        if (obj) {
            obj = fn_1_62CC(obj, i, 0x730003, &postPos[i], &postRot[i]);
        }
    }
    if (kinds.data) {
        fn_1_1812C(kinds.data);
    }
}

/* Vector destructor. */
M737_VECTOR *fn_1_4DD0(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M737_VecData(vec)) {
            M737_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* Vector destructor. */
M737_VECTOR *fn_1_4E64(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M737_VecData(vec)) {
            M737_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* The sky (file 1) and the two side screens. */
void fn_1_4EF0(M737_TEXHOLD *hold)
{
    HuVecF pos[2];
    s32 i;
    void *obj = fn_1_1802C(0x44);
    if (obj) {
        obj = fn_1_17C8(obj);
    }
    memcpy(pos, &lbl_1_rodata_1F0, sizeof(pos));
    for (i = 0; i < 2; i++) {
        obj = fn_1_1802C(0x1C);
        if (obj) {
            obj = fn_1_2A50(obj, ((ANIMDATA **)hold->anims.data)[3], &pos[i]);
        }
    }
}

void fn_1_4FD0(M737_TEXHOLD *hold)
{
}

/* Make the clock (file 5) and keep it. */
void fn_1_4FD4(M737_TEXHOLD *hold)
{
    struct M737_SCORES_s *clock = fn_1_1802C(8);
    if (clock) {
        clock = fn_1_FC0C(clock);
    }
    if (hold->clock != clock) {
        fn_1_FE00(hold->clock, 1);
        hold->clock = clock;
    }
}

/* The texture holder's event handler: channel 0 starts the game, channel 2 shows an effect. */
void fn_1_504C(M737_TEXHOLD *hold, M737_EVMSG *msg)
{
    switch (msg->ch) {
        case 0:
            fn_1_50C4(hold, msg);
            break;
        case 1:
            break;
        case 2:
            fn_1_50C8(hold, msg);
            break;
    }
}

void fn_1_50C4(M737_TEXHOLD *hold, M737_EVMSG *msg)
{
}

/* An effect at a position (p2): a puff (p1 0) or a burst (p1 2). */
void fn_1_50C8(M737_TEXHOLD *hold, M737_EVMSG *msg)
{
    void *obj;

    switch (msg->p1) {
        case 0: {
            HuVecF *pos = (HuVecF *)msg->p2;
            obj = fn_1_1802C(0x1C);
            if (obj) {
                obj = fn_1_1CDC(obj, ((ANIMDATA **)hold->anims.data)[3], pos);
            }
            break;
        }
        case 1:
            break;
        case 2: {
            HuVecF *pos = (HuVecF *)msg->p2;
            obj = fn_1_1802C(0x1C);
            if (obj) {
                obj = fn_1_3414(obj, ((ANIMDATA **)hold->anims.data)[2], pos);
            }
            break;
        }
    }
}

/* Delete the clock a pointer holds. */
struct M737_SCORES_s **fn_1_51A0(struct M737_SCORES_s **ptr, s16 del)
{
    if (ptr) {
        fn_1_FE00(*ptr, 1);
        if (del > 0) {
            fn_1_1812C(ptr);
        }
    }
    return ptr;
}

/* Vector destructor. */
M737_VECTOR *fn_1_51F8(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M737_VecData(vec)) {
            M737_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* Vector destructor. */
M737_VECTOR *fn_1_528C(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M737_VecData(vec)) {
            M737_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* Vector destructor. */
M737_VECTOR *fn_1_5318(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M737_VecData(vec)) {
            M737_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* Vector destructor. */
M737_VECTOR *fn_1_53AC(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M737_VecData(vec)) {
            M737_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* Vector destructor. */
M737_VECTOR *fn_1_5438(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M737_VecData(vec)) {
            M737_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* Destructor of an owner whose global is lbl_1_bss_14. */
void *fn_1_5874(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_14 = NULL;
        if (del > 0) {
            fn_1_1812C(obj);
        }
    }
    return obj;
}

/* Delete every model in a list and empty it. */
void fn_1_58D0(M737_VECTOR *vec)
{
    M737_MODEL **p = M737_VecData(vec);
    M737_MODEL **end = (M737_MODEL **)M737_VecData(vec) + vec->size;
    M737_MODEL *model;

    while (p != end) {
        model = *p++;
        if (model) {
            if (model) {
                fn_1_25DE8(model, -1);
            }
            fn_1_1812C(model);
        }
    }
    vec->size = 0;
}

M737_GAME *fn_1_596C(M737_GAME *game)
{
    M737_WORLD *world;

    fn_1_24D30(&game->core);
    fn_1_2C6D0(&game->thread, 0x10000);
    game->core.vtbl = lbl_1_data_200;
    game->thread.vtbl = lbl_1_data_200 + 6;
    world = fn_1_1802C(sizeof(M737_WORLD));
    if (world) {
        fn_1_1C054(&world->events);
        fn_1_21DFC(&world->man);
        fn_1_3DC4(&world->hold);
    }
    game->world = world;
    fn_1_29820(OSGetTick());
    fn_1_14008(2, 0x30, 0x50, 1.2f);
    fn_1_14008(1, 0x30, 0x50, 1.2f);
    fn_1_13FD8(0x68, 0x7F, 3000.0f, 1.0f);
    return game;
}

/* Delete the game. */
M737_GAME *fn_1_5A74(M737_GAME *game, s16 del)
{
    M737_WORLD *world;

    if (game) {
        game->core.vtbl = lbl_1_data_200;
        game->thread.vtbl = lbl_1_data_200 + 6;
        if (&game->world) {
            world = game->world;
            if (world) {
                fn_1_4028(&world->hold, -1);
                fn_1_21F0C(&world->man, -1);
                fn_1_1C128(&world->events, -1);
                fn_1_1812C(world);
            }
        }
        fn_1_2C74C(&game->thread, 0);
        fn_1_24DB4(&game->core, 0);
        if (del > 0) {
            fn_1_1812C(game);
        }
    }
    return game;
}

/* Set up the game: cameras, the stage and its objects, the players, the crates, and the judge. */
void fn_1_5B40(M737_GAME *game)
{
    M737_TEXHOLD *hold = lbl_1_bss_14;
    void *obj;

    fn_1_4224(hold);
    fn_1_4268(hold);
    fn_1_42AC(hold);
    fn_1_45C8(hold);
    fn_1_4530(hold);
    fn_1_4EF0(hold);
    fn_1_4FD0(hold);
    fn_1_4FD4(hold);
    obj = fn_1_1802C(0x50);
    if (obj) {
        obj = fn_1_C5C8(obj);
    }
}

void fn_1_5BF0(M737_GAME *game)
{
    fn_1_2C7F8(&game->thread, 0);
    fn_1_1C22C();
    fn_1_223C0();
    MgActorExec();
}

/* The game's script: the opening, the start signal, the game until the judge says it is over,
 * the result for the winning team (or a draw) and the close. */
void fn_1_5C2C(M737_GAME *game)
{
    s32 i;
    s32 stream;
    u8 *judge;
    s32 wins;
    s32 winner;
    M737_VECTOR players;
    s32 n;

    fn_1_2564C();
    fn_1_1CBA0(0, 0, 0.0f);
    for (i = 0; i < fn_1_626C(0.5); i++) {
        fn_1_2C87C(&game->thread, 0);
    }
    fn_1_1CBA0(0, 1, 0.0f);
    for (i = 0; i < fn_1_626C(2.5); i++) {
        fn_1_2C87C(&game->thread, 0);
    }
    fn_1_1CBA0(0, 2, 0.0f);
    for (i = 0; i < fn_1_626C(1.0); i++) {
        fn_1_2C87C(&game->thread, 0);
    }
    stream = HuAudBGMPlay(0x33);
    fn_1_252B0();
    fn_1_1CBA0(0, 3, 0.0f);
    while (!fn_1_25370()) {
        fn_1_2C87C(&game->thread, 0);
    }
    fn_1_1CBA0(0, 7, 0.0f);
    while (!fn_1_6150(game)) {
        fn_1_2C87C(&game->thread, 0);
    }
    HuAudSStreamFadeOut(stream, 1000);
    fn_1_1CBA0(0, 8, 0.0f);
    fn_1_25310();
    for (i = 0; i < fn_1_6280(2); i++) {
        fn_1_2C87C(&game->thread, 0);
    }
    while (!fn_1_6190(game)) {
        fn_1_2C87C(&game->thread, 0);
    }
    judge = (u8 *)lbl_1_bss_2C;
    wins = 0;
    winner = -1;
    for (i = 0; i < 2; i++) {
        u8 won = judge[0x2C + i];
        if (won == 1) {
            wins++;
            winner = i;
        }
    }
    if (wins == 0) {
        winner = -1;
    }
    fn_1_256CC(game ? &game->thread : NULL);
    fn_1_1CBA0(0, 9, 0.0f);
    fn_1_2572C(game ? &game->thread : NULL);
    HuAudJinglePlay(winner != -1 ? 0x68 : 0x6A);
    fn_1_1C8DC(0, 10, (s32)&winner, 0.0f);
    M737_VecInit(&players);
    fn_1_22900(5, &players);
    n = players.size;
    for (i = 0; i < n; i++) {
        fn_1_6BA8(((void **)players.data)[i], winner, 1);
    }
    fn_1_253EC();
    while (!fn_1_25370()) {
        fn_1_2C87C(&game->thread, 0);
    }
    fn_1_256A4();
    while (TRUE) {
        fn_1_2C87C(&game->thread, -1);
    }
}

/* Vector destructor. */
M737_VECTOR *fn_1_6030(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M737_VecData(vec)) {
            M737_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* Vector destructor. */
M737_VECTOR *fn_1_60C4(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M737_VecData(vec)) {
            M737_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* Whether the judge says the game is over. */
u8 fn_1_6150(M737_GAME *game)
{
    u8 *judge = (u8 *)lbl_1_bss_2C;
    return judge[0x19];
}

void fn_1_618C(M737_GAME *game)
{
}

/* Whether the judge has finished showing the result. */
u8 fn_1_6190(M737_GAME *game)
{
    u8 *judge = (u8 *)lbl_1_bss_2C;
    if (!judge[0x34]) {
        return FALSE;
    }
    return TRUE;
}

/* Delete the world a pointer holds. */
M737_WORLD **fn_1_61E0(M737_WORLD **owner, s16 del)
{
    M737_WORLD *world;

    if (owner) {
        world = *owner;
        if (world) {
            fn_1_4028(&world->hold, -1);
            fn_1_21F0C(&world->man, -1);
            fn_1_1C128(&world->events, -1);
            fn_1_1812C(world);
        }
        if (del > 0) {
            fn_1_1812C(owner);
        }
    }
    return owner;
}

/* Seconds to frames. */
double fn_1_626C(double sec)
{
    return 60.0 * sec;
}

s32 fn_1_6280(s32 sec)
{
    return sec * 60;
}

/* File 2's static initialiser: header constants (120, 210, 210). */
void fn_1_6288(void)
{
    lbl_1_bss_20 = 120;
    lbl_1_bss_24 = 210;
    lbl_1_bss_28 = 210;
}

/* vector<u32>::insert(pos, num, *value) */
void fn_1_54BC(M737_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M737_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}

asm void fn_1_62BC(void)
{
    nofralloc;
    subi r3, r3, 0x30;
    b fn_1_5C2C
}

asm void fn_1_62C4(void)
{
    nofralloc;
    subi r3, r3, 0x30;
    b fn_1_5A74
}
/* ---- file 3: the four cheering spectators, the board and ObjectSetup ---- */

/* A spectator at a corner of the stage (0x60, event id 5), with its reflection in the floor. It
 * stands, jumps when the game starts, and cheers (its team won) or droops (lost or a draw) at
 * the end. */

/* The board (0x1A4, event id 8; its global is lbl_1_bss_0): who aims at which crate, where the
 * 18 crates are, which team holds each and which are still there, and the teams' scores. */

/* The crates a team may go for (fn_1_7A78): its own, the free ones, and those held by the other
 * side. */

static inline void M737_Bind1(M737_EVDISPATCH *disp, M737_PTMF ptmf, void *obj, s32 key)
{
    M737_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_7528(disp, &bound, key);
}

/* Change both the spectator's and its reflection's motion (looped) unless it is already playing;
 * the droop (0x730006) plays slowed down. */
static inline void M737_FanMot(M737_FAN *fan, u32 dataNum, u8 loop)
{
    if (fan->motion != dataNum) {
        fn_1_27994(&fan->model, dataNum, 8.0f, 0.0f, loop == 0 ? 0 : HU3D_MOTATTR_LOOP);
        fn_1_27994(fan->mirror, dataNum, 8.0f, 0.0f, loop == 0 ? 0 : HU3D_MOTATTR_LOOP);
        if (dataNum == 0x730006) {
            fn_1_26F8C(&fan->model.model, 0.26f, 1);
            fn_1_26F8C(&fan->mirror->model, 0.26f, 1);
        }
        fan->motion = dataNum;
    }
}

M737_FAN *fn_1_62CC(M737_FAN *fan, s32 no, u32 dataNum, HuVecF *pos, HuVecF *rot)
{
    M737_MOTMODEL *mirror;
    HuVecF scale0 = lbl_1_rodata_250;
    HuVecF scale1 = lbl_1_rodata_25C;
    HuVecF scale2 = lbl_1_rodata_268;

    fn_1_21CB4(&fan->listener, 5);
    fn_1_27524(&fan->model, dataNum);
    fan->listener.vtbl = lbl_1_data_2FC;
    fan->pos = *pos;
    fan->rot = *rot;
    fan->motion = -1;
    fan->time = 0.0f;
    fan->idle = 0;
    fn_1_20FE4(&fan->disp, 0);
    M737_Bind1(&fan->disp, lbl_1_data_230, fan, 1);
    M737_Bind1(&fan->disp, lbl_1_data_23C, fan, 3);
    M737_Bind1(&fan->disp, lbl_1_data_248, fan, 8);
    M737_Bind1(&fan->disp, lbl_1_data_254, fan, 10);
    fn_1_261C4(&fan->model.model, 0);
    fn_1_25F50(&fan->model.model, &fan->pos);
    fn_1_25FE0(&fan->model.model, &fan->rot);
    fn_1_261FC(&fan->model.model, 2);
    fn_1_277DC(&fan->model, (u32 *)lbl_1_rodata_240, 4);
    mirror = fn_1_1802C(sizeof(M737_MOTMODEL));
    if (mirror) {
        mirror = fn_1_27524(mirror, dataNum);
    }
    fn_1_261C4(&mirror->model, 0);
    fn_1_25F50(&mirror->model, &fan->pos);
    fn_1_25FE0(&mirror->model, &fan->rot);
    if (no & 1) {
        fn_1_260FC(&mirror->model, &scale0);
        fn_1_25E30(&mirror->model, 0x800000);
    }
    else {
        fn_1_260FC(&fan->model.model, &scale1);
        fn_1_25E30(&fan->model.model, 0x800000);
        fn_1_260FC(&mirror->model, &scale2);
    }
    fn_1_261FC(&mirror->model, 2);
    fn_1_277DC(mirror, (u32 *)lbl_1_rodata_240, 4);
    fan->mirror = mirror;
    fn_1_278A0(&fan->model, 0x730004, 0);
    fn_1_278A0(fan->mirror, 0x730004, 0);
    fan->motion = 0x730004;
    M737_SETSTATE(fan, lbl_1_data_260);
    return fan;
}

void fn_1_67A8(M737_FAN *fan, u32 dataNum, u8 loop)
{
    M737_FanMot(fan, dataNum, loop);
}

/* Delete a spectator. */
M737_FAN *fn_1_68B4(M737_FAN *fan, s16 del)
{
    if (fan) {
        fan->listener.vtbl = lbl_1_data_2FC;
        fn_1_276B4(fan->mirror, 1);
        fn_1_21078(&fan->disp, -1);
        fn_1_276B4(&fan->model, 0);
        fn_1_21D90(&fan->listener, 0);
        if (del > 0) {
            fn_1_1812C(fan);
        }
    }
    return fan;
}

/* The spectator's update: run its state. */
void fn_1_693C(M737_FAN *fan)
{
    if (fn_1_17EE4(&fan->state)) {
        M737_CALLPTMF1(fan->state, fan);
    }
}

/* Spectator state: standing. */
void fn_1_6984(M737_FAN *fan)
{
    fan->idle = 1;
}

/* Spectator state: drooping; after the slowed motion's 30 frames, stand again. */
void fn_1_6990(M737_FAN *fan)
{
    fan->frame += 0.26f;
    if (fan->frame >= 30.0f) {
        M737_FanMot(fan, 0x730004, 1);
        M737_SETSTATE(fan, lbl_1_data_26C);
    }
}

/* Spectator state: cheering; after 102 frames, stand again. */
void fn_1_6A9C(M737_FAN *fan)
{
    fan->frame += 1.0f;
    if (fan->frame >= 102.0f) {
        M737_FanMot(fan, 0x730004, 1);
        M737_SETSTATE(fan, lbl_1_data_278);
    }
}

/* The result for the spectator: a draw (-1) droops everyone; otherwise the spectators on the
 * winning team's side (team 0 left, team 1 right) cheer and the others droop. With noState the
 * motion changes but the state does not. */
void fn_1_6BA8(M737_FAN *fan, s32 winner, u8 noState)
{
    fan->idle = 0;
    fan->frame = 0.0f;
    if (winner == -1) {
        M737_FanMot(fan, 0x730006, 1);
        if (!noState) {
            M737_SETSTATE(fan, lbl_1_data_284);
        }
    }
    else if (winner == 0) {
        if (fan->pos.x < 0.0f) {
            M737_FanMot(fan, 0x730005, 1);
            if (!noState) {
                M737_SETSTATE(fan, lbl_1_data_290);
            }
        }
        else {
            M737_FanMot(fan, 0x730006, 1);
            if (!noState) {
                M737_SETSTATE(fan, lbl_1_data_29C);
            }
        }
    }
    else {
        if (fan->pos.x > 0.0f) {
            M737_FanMot(fan, 0x730005, 1);
            if (!noState) {
                M737_SETSTATE(fan, lbl_1_data_2A8);
            }
        }
        else {
            M737_FanMot(fan, 0x730006, 1);
            if (!noState) {
                M737_SETSTATE(fan, lbl_1_data_2B4);
            }
        }
    }
}

/* Spectator state: jumping at the start; two seconds on, stand again. */
void fn_1_70A0(M737_FAN *fan)
{
    fan->time += 0.016666666666666666;
    if (fan->time >= 2.0f) {
        M737_FanMot(fan, 0x730004, 1);
        M737_SETSTATE(fan, lbl_1_data_2C0);
    }
}

/* Event 1 (the opening): jump. */
void fn_1_71B0(M737_FAN *fan, M737_EVMSG *msg)
{
    M737_FanMot(fan, 0x730007, 1);
    M737_SETSTATE(fan, lbl_1_data_2CC);
}

/* Event 3: stand. */
void fn_1_728C(M737_FAN *fan, M737_EVMSG *msg)
{
    M737_FanMot(fan, 0x730004, 1);
    M737_SETSTATE(fan, lbl_1_data_2D8);
}

/* Event 8: stand. */
void fn_1_7368(M737_FAN *fan, M737_EVMSG *msg)
{
    M737_FanMot(fan, 0x730004, 1);
    M737_SETSTATE(fan, lbl_1_data_2E4);
}

/* Event 10: cheer. */
void fn_1_7444(M737_FAN *fan, M737_EVMSG *msg)
{
    fan->idle = 0;
    M737_FanMot(fan, 0x730005, 1);
    M737_SETSTATE(fan, lbl_1_data_2F0);
}

/* Register a member-function handler with a dispatcher (this file's copy). */
void fn_1_7528(M737_EVDISPATCH *disp, M737_BOUND *bound, s32 key)
{
    M737_PTMFHANDLER *handler = fn_1_1802C(sizeof(M737_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_F4;
        handler->vtbl = lbl_1_data_30C;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_211B8(disp, (M737_EVHANDLER *)handler, key);
}

M737_PTMFHANDLER *fn_1_75D8(M737_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_30C;
        if (handler) {
            handler->vtbl = lbl_1_data_F4;
        }
        if (del > 0) {
            fn_1_1812C(handler);
        }
    }
    return handler;
}

void fn_1_7644(M737_PTMFHANDLER *handler, M737_EVMSG *msg)
{
    M737_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

M737_BOARD *fn_1_7690(M737_BOARD *board)
{
    s32 i;

    fn_1_21CB4(&board->listener, 8);
    lbl_1_bss_0 = board;
    board->listener.vtbl = lbl_1_data_338;
    board->unk10 = -1;
    for (i = 0; i < 4; i++) {
        board->flag24[i] = 0;
        board->unk28[i] = 0;
        board->target[i] = -1;
        board->unk58[i] = -1;
    }
    for (i = 0; i < 18; i++) {
        board->cratePos[i].x = 0.0f;
        board->cratePos[i].y = 0.0f;
        board->cratePos[i].z = 0.0f;
        board->owner[i] = -1;
        board->present[i] = 1;
    }
    for (i = 0; i < 2; i++) {
        board->score[i] = 0;
    }
    return board;
}

M737_BOARD *fn_1_77F4(M737_BOARD *board, s16 del)
{
    if (board) {
        board->listener.vtbl = lbl_1_data_338;
        if (&board->unk10) {
            lbl_1_bss_0 = NULL;
        }
        fn_1_21D90(&board->listener, 0);
        if (del > 0) {
            fn_1_1812C(board);
        }
    }
    return board;
}

void fn_1_7874(M737_BOARD *board)
{
}

void fn_1_7878(M737_BOARD *board, s32 value)
{
    board->unk10 = value;
}

s32 fn_1_7880(M737_BOARD *board)
{
    return board->unk10;
}

/* Add a point to a team. */
void fn_1_7888(M737_BOARD *board, s32 team)
{
    board->score[team]++;
}

void fn_1_78A0(M737_BOARD *board)
{
    s32 i;
    for (i = 0; i < 2; i++) {
        board->score[i] = 0;
    }
}

s32 fn_1_78D8(M737_BOARD *board, s32 team)
{
    return board->score[team];
}

void fn_1_78E8(M737_BOARD *board, s32 i, s32 value)
{
    board->unk14[i] = value;
}

s32 fn_1_78F8(M737_BOARD *board, s32 i)
{
    return board->unk14[i];
}

void fn_1_7908(M737_BOARD *board, s32 i, u8 value)
{
    board->flag24[i] = value;
}

u8 fn_1_7918(M737_BOARD *board, s32 i)
{
    return board->flag24[i];
}

void fn_1_7924(M737_BOARD *board, s32 i, s32 value)
{
    board->unk28[i] = value;
}

s32 fn_1_7934(M737_BOARD *board, s32 i)
{
    return board->unk28[i];
}

void fn_1_7944(M737_BOARD *board, s32 i, s32 value)
{
    board->unk38[i] = value;
}

s32 fn_1_7954(M737_BOARD *board, s32 i)
{
    return board->unk38[i];
}

void fn_1_7964(M737_BOARD *board, s32 i, s32 crate)
{
    board->target[i] = crate;
}

s32 fn_1_7974(M737_BOARD *board, s32 i)
{
    return board->target[i];
}

void fn_1_7984(M737_BOARD *board, s32 i, s32 value)
{
    board->unk58[i] = value;
}

s32 fn_1_7994(M737_BOARD *board, s32 i)
{
    return board->unk58[i];
}

void fn_1_79A4(M737_BOARD *board)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        board->target[i] = -1;
    }
}

void fn_1_79DC(M737_BOARD *board, s32 crate, HuVecF *pos)
{
    board->cratePos[crate].x = pos->x;
    board->cratePos[crate].y = pos->y;
    board->cratePos[crate].z = pos->z;
}

HuVecF fn_1_7A18(M737_BOARD *board, s32 crate)
{
    return board->cratePos[crate];
}

void fn_1_7A40(M737_BOARD *board, s32 crate, s32 team)
{
    board->owner[crate] = team;
}

s32 fn_1_7A50(M737_BOARD *board, s32 crate)
{
    return board->owner[crate];
}

void fn_1_7A60(M737_BOARD *board, s32 crate, u8 present)
{
    board->present[crate] = present;
}

u8 fn_1_7A6C(M737_BOARD *board, s32 crate)
{
    return board->present[crate];
}

/* The crates still there that nobody is after, sorted for a team: its own, the others, and among
 * those the ones held by its rival (lbl_1_data_320). With reverse the crates are taken from the
 * last one. */
void fn_1_7A78(M737_BOARD *board, s32 team, M737_CRATELIST *out, u8 reverse)
{
    s32 rival = lbl_1_data_320[team];
    s32 i;

    out->numOwn = 0;
    out->numFree = 0;
    out->numOther = 0;
    for (i = 0; i < 18; i++) {
        s32 crate = i;
        if (reverse == 1) {
            crate = 17 - i;
        }
        if (board->present[crate] == 1) {
            u8 taken = 0;
            s32 k;
            for (k = 0; k < 4; k++) {
                s32 t = board->target[k];
                if (t == crate && t != -1 && crate != -1) {
                    taken = 1;
                }
            }
            if (taken != 1) {
                if (board->owner[crate] == team) {
                    out->own[out->numOwn++] = crate;
                }
                else {
                    out->free[out->numFree++] = crate;
                    if (board->owner[crate] == rival) {
                        out->other[out->numOther++] = crate;
                    }
                }
            }
        }
    }
}

/* Whether another player is already after a crate. */
u8 fn_1_7BD0(M737_BOARD *board, s32 crate)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        s32 t = board->target[i];
        if (t == crate && t != -1 && crate != -1) {
            return TRUE;
        }
    }
    return FALSE;
}

/* Destructor of the board's owner. */
void *fn_1_7C30(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_0 = NULL;
        if (del > 0) {
            fn_1_1812C(obj);
        }
    }
    return obj;
}

void ObjectSetup(void)
{
    M737_GAME *game = fn_1_1802C(sizeof(M737_GAME));
    if (game) {
        game = fn_1_596C(game);
    }
    fn_1_24F40(&game->core);
}

/* File 3's static initialiser: header constants. */
void fn_1_7CE4(void)
{
    lbl_1_bss_38 = fn_1_6280(2);
    lbl_1_bss_3C = fn_1_626C(3.5);
    lbl_1_bss_40 = fn_1_626C(3.5);
}
/* ---- file 4: the stage camera and the players ---- */

/* A camera easing toward a goal position and target (0x3C). */

/* The stage camera (0x98, event id 8): Hu3D camera 2 looks at the stage, and camera 1 renders its
 * reflection in the floor (a second copy of the stage model). */

/* The stick and buttons a controller reads each frame. */


/* A controller: fills its input each frame (vtbl[3]); vtbl[4] resets it. */

/* A player (0x90, event id 2). The two teams are a player and their partner (slots 0-1 and
 * 2-3); a player picks up crates and drops them on the board to score. */

static inline void M737_Bind4(M737_EVDISPATCH *disp, M737_PTMF ptmf, void *obj, s32 key)
{
    M737_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_85D8(disp, &bound, key);
}

static inline void M737_Bind5(M737_EVDISPATCH *disp, M737_PTMF ptmf, void *obj, s32 key)
{
    M737_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_C410(disp, &bound, key);
}

/* The player states, filled in on first use: 0 idle, 1 waiting, 2 landing, 3 reset, 4 playing,
 * 5 none, 6 result motion, 7 grabbing, 8 finished. */
static inline M737_PTMF *M737_PlayerStates(void)
{
    if (!lbl_1_bss_58) {
        ((M737_PTMF *)lbl_1_data_454)[0] = lbl_1_data_3E8;
        ((M737_PTMF *)lbl_1_data_454)[1] = lbl_1_data_3F4;
        ((M737_PTMF *)lbl_1_data_454)[2] = lbl_1_data_400;
        ((M737_PTMF *)lbl_1_data_454)[3] = lbl_1_data_40C;
        ((M737_PTMF *)lbl_1_data_454)[4] = lbl_1_data_418;
        ((M737_PTMF *)lbl_1_data_454)[5] = lbl_1_data_424;
        ((M737_PTMF *)lbl_1_data_454)[6] = lbl_1_data_430;
        ((M737_PTMF *)lbl_1_data_454)[7] = lbl_1_data_43C;
        ((M737_PTMF *)lbl_1_data_454)[8] = lbl_1_data_448;
        lbl_1_bss_58 = 1;
    }
    return (M737_PTMF *)lbl_1_data_454;
}

static inline void M737_PlayerState(M737_GPLAYER *gp, s32 no)
{
    gp->state = M737_PlayerStates()[no];
    gp->stateNo = no;
}

/* Play one of the player's motions unless it is already playing (fn_1_AC7C, inlined). */
static inline void M737_PlayerMot(M737_GPLAYER *gp, u32 no, u8 loop, float shift)
{
    if (gp->motNo != no) {
        s16 mot = *fn_1_BF00(&gp->mots, no);
        Hu3DModelAttrSet(gp->model, HU3D_MOTATTR | 2);
        CharMotionShiftSet(gp->charModel, mot, 0.0f, shift, loop == 0 ? 0 : HU3D_MOTATTR_LOOP);
        CharMotionSpeedSet(gp->charModel, 1.0f);
        gp->motNo = no;
    }
}

/* Make a player's controller: the computer for a computer player, otherwise its pad. */
static inline M737_CTRL *M737_CtrlCreate(M737_GPLAYER *gp, s32 playerNo)
{
    M737_CTRL *ctrl;
    if (GwPlayerConf[playerNo].type != 0) {
        ctrl = fn_1_1802C(0x10C);
        if (ctrl) {
            ctrl = (M737_CTRL *)fn_1_380((M737_COMCTRL *)ctrl, gp, GwPlayerConf[playerNo].comDif);
        }
        return ctrl;
    }
    else {
        ctrl = fn_1_1802C(0x4C);
        if (ctrl) {
            ctrl = (M737_CTRL *)fn_1_80((M737_PADCTRL *)ctrl, gp);
        }
        return ctrl;
    }
}

/* The stage camera: camera 1 is a quarter of the screen (it renders the floor reflection) and
 * camera 2 the whole screen; both start at camera 1's position. */
M737_STAGECAM *fn_1_7D64(M737_STAGECAM *sc)
{
    HU3D_CAMERA *cam;
    HuVecF pos;
    HuVecF up;
    HuVecF dir;
    HuVecF normal;
    HuVecF refl;
    HuVecF target;

    fn_1_21CB4(&sc->listener, 8);
    sc->listener.vtbl = lbl_1_data_36C;
    fn_1_25984(&sc->model, 0x730000);
    fn_1_20FE4(&sc->disp, 0);
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 80.0f, 1.0f, 3000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 320.0f, 240.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 320, 240);
    fn_1_19590(&sc->mirror);
    Hu3DCameraCreate(2);
    Hu3DCameraViewportSet(2, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(2, 0, 0, 640, 480);
    fn_1_25E30(&sc->model, 1);
    Hu3DModelCameraInfoSet(sc->model.id, 2);
    fn_1_19590(&sc->view.cam);
    cam = &Hu3DCamera[1];
    sc->view.pos = cam->pos;
    sc->view.cam.pos = sc->view.pos;
    sc->view.cam.up = cam->up;
    sc->view.target = cam->target;
    sc->view.cam.target = sc->view.target;
    fn_1_19748(&sc->view.cam, 2);
    pos = lbl_1_rodata_2C0;
    up = lbl_1_rodata_2CC;
    PSVECSubtract(&sc->view.target, &sc->view.pos, &dir);
    PSVECNormalize(&dir, &dir);
    normal = lbl_1_rodata_2D8;
    C_VECReflect(&dir, &normal, &refl);
    PSVECAdd(&pos, &refl, &target);
    sc->mirror.pos = pos;
    sc->mirror.up = up;
    sc->mirror.target = target;
    fn_1_19748(&sc->mirror, 1);
    M737_Bind4(&sc->disp, lbl_1_data_348, sc, 9);
    M737_SETSTATE(sc, lbl_1_data_354);
    return sc;
}

/* Model destructor. */
M737_MODEL *fn_1_8170(M737_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            fn_1_25DE8(model, -1);
        }
        if (del > 0) {
            fn_1_1812C(model);
        }
    }
    return model;
}

/* The stage camera's update: run its state and apply the view to camera 2. */
void fn_1_81D0(M737_STAGECAM *sc)
{
    if (fn_1_17EE4(&sc->state)) {
        M737_CALLPTMF1(sc->state, sc);
    }
    fn_1_19748(&sc->view.cam, 2);
}

void fn_1_8224(M737_STAGECAM *sc)
{
}

/* Stage camera state: follow the goal. */
void fn_1_8228(M737_STAGECAM *sc)
{
    fn_1_846C(sc, 1.0f);
}

/* Event 9: move to the result view (and its reflection). */
void fn_1_825C(M737_STAGECAM *sc, M737_EVMSG *msg)
{
    HuVecF from;
    HuVecF to;
    HuVecF pos;
    HuVecF up;
    HuVecF dir;
    HuVecF normal;
    HuVecF refl;
    HuVecF target;

    from.x = 0.0f;
    from.y = 1200.0f;
    from.z = 900.0f;
    to.x = 0.0f;
    to.y = 200.0f;
    to.z = 150.0f;
    pos = lbl_1_rodata_308;
    up = lbl_1_rodata_314;
    PSVECSubtract(&to, &from, &dir);
    PSVECNormalize(&dir, &dir);
    normal = lbl_1_rodata_320;
    C_VECReflect(&dir, &normal, &refl);
    PSVECAdd(&pos, &refl, &target);
    sc->mirror.pos = pos;
    sc->mirror.up = up;
    sc->mirror.target = target;
    fn_1_19748(&sc->mirror, 1);
    sc->view.pos.x = 0.0f;
    sc->view.pos.y = 900.0f;
    sc->view.pos.z = 1300.0f;
    sc->view.target.x = 0.0f;
    sc->view.target.y = 200.0f;
    sc->view.target.z = 50.0f;
    M737_SETSTATE(sc, lbl_1_data_360);
}

/* Ease the camera toward its goal. */
void fn_1_846C(M737_STAGECAM *sc, float rate)
{
    M737_EASECAM *view = &sc->view;
    HuVecF *pos = &view->cam.pos;
    HuVecF *target = &view->cam.target;

    pos->x += rate * (view->pos.x - pos->x);
    pos->y += rate * (view->pos.y - pos->y);
    pos->z += rate * (view->pos.z - pos->z);
    target->x += rate * (view->target.x - target->x);
    target->y += rate * (view->target.y - target->y);
    target->z += rate * (view->target.z - target->z);
}

/* Delete the stage camera. */
M737_STAGECAM *fn_1_8544(M737_STAGECAM *sc, s16 del)
{
    if (sc) {
        sc->listener.vtbl = lbl_1_data_36C;
        fn_1_21078(&sc->disp, -1);
        if (&sc->model && &sc->model) {
            fn_1_25DE8(&sc->model, -1);
        }
        fn_1_21D90(&sc->listener, 0);
        if (del > 0) {
            fn_1_1812C(sc);
        }
    }
    return sc;
}

/* Register a member-function handler with a dispatcher (this file's first copy). */
void fn_1_85D8(M737_EVDISPATCH *disp, M737_BOUND *bound, s32 key)
{
    M737_PTMFHANDLER *handler = fn_1_1802C(sizeof(M737_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_F4;
        handler->vtbl = lbl_1_data_37C;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_211B8(disp, (M737_EVHANDLER *)handler, key);
}

M737_PTMFHANDLER *fn_1_8688(M737_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_37C;
        if (handler) {
            handler->vtbl = lbl_1_data_F4;
        }
        if (del > 0) {
            fn_1_1812C(handler);
        }
    }
    return handler;
}

void fn_1_86F4(M737_PTMFHANDLER *handler, M737_EVMSG *msg)
{
    M737_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

M737_CTRL *fn_1_8740(M737_GPLAYER *gp, s32 playerNo)
{
    return M737_CtrlCreate(gp, playerNo);
}

/* A player: its slot comes from where its number stands in order (slots 0-1 are team 0, 2-3 team
 * 1), it starts at its slot's place high above the stage and drops in when the game starts. */
M737_GPLAYER *fn_1_8808(M737_GPLAYER *gp, s32 playerNo, s32 *order)
{
    HuVecF start[4];
    s32 slot;
    M737_BOARD *board;
    M737_CTRL *ctrl;
    MGACTOR_PARAM param;

    fn_1_21CB4(&gp->listener, 2);
    gp->listener.vtbl = lbl_1_data_4C0;
    gp->playerNo = playerNo;
    gp->ctrl = NULL;
    gp->idle = 0;
    gp->hits = 0;
    gp->free = 1;
    gp->match = 0;
    gp->want = -1;
    gp->grab = 0;
    gp->done = 0;
    fn_1_20FE4(&gp->disp, 0);
    gp->motNo = -1;
    M737_VecInit(&gp->mots);
    memcpy(start, &lbl_1_rodata_348, sizeof(start));
    for (slot = 0; slot < 4; slot++) {
        if (playerNo == order[slot]) {
            break;
        }
    }
    gp->slot = slot;
    if (gp->slot < 2) {
        gp->team = 0;
    }
    else {
        gp->team = 1;
    }
    board = lbl_1_bss_0;
    fn_1_7924(board, playerNo, gp->team);
    fn_1_7944(board, playerNo, gp->slot);
    gp->pos = start[gp->slot];
    M737_Bind5(&gp->disp, lbl_1_data_394, gp, 2);
    M737_Bind5(&gp->disp, lbl_1_data_3A0, gp, 4);
    M737_Bind5(&gp->disp, lbl_1_data_3AC, gp, 5);
    M737_Bind5(&gp->disp, lbl_1_data_3B8, gp, 6);
    M737_Bind5(&gp->disp, lbl_1_data_3C4, gp, 8);
    M737_Bind5(&gp->disp, lbl_1_data_3D0, gp, 9);
    M737_Bind5(&gp->disp, lbl_1_data_3DC, gp, 10);
    ctrl = M737_CtrlCreate(gp, playerNo);
    if (gp->ctrl != ctrl) {
        M737_CTRL *old = gp->ctrl;
        if (old) {
            ((void *(*)(void *, s16))old->vtbl[2])(old, 1);
        }
        gp->ctrl = ctrl;
    }
    param.height = 150.0f;
    param.radius = 60.000004f;
    param.param = playerNo;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = (COL_NARROW_HOOK)fn_1_9184;
    param.correctHook = NULL;
    gp->actor = MgPlayerCreate(playerNo, &param, 0x10, 2, 0x33, NULL);
    gp->model = gp->actor->actor->mdlId;
    gp->charModel = gp->actor->charNo;
    Hu3DModelLayerSet(gp->model, 5);
    Hu3DModelCameraSet(gp->model, 3);
    CharEffectLayerSet(4);
    CharModelVoiceFlagSet(gp->charModel, 1);
    fn_1_AB74(gp);
    gp->rotY = 0.0f;
    gp->rot.x = 0.0f;
    gp->rot.y = 0.0f;
    gp->rot.z = 0.0f;
    MgActorPosSet(gp->actor->actor, &gp->pos);
    MgActorRotYSet(gp->actor->actor, gp->rotY);
    Hu3DModelRotSet(gp->model, 0.0f, gp->rotY, 0.0f);
    fn_1_AB40(gp);
    MgPlayerDespawn(gp->actor);
    MgPlayerVibrateCreate(gp->actor);
    fn_1_AC7C(gp, 0, 1, 8.0f);
    fn_1_920C(gp, 1);
    fn_1_78E8(board, gp->playerNo, (s32)gp);
    return gp;
}

/* Delete a player. */
M737_GPLAYER *fn_1_9088(M737_GPLAYER *gp, s16 del)
{
    if (gp) {
        gp->listener.vtbl = lbl_1_data_4C0;
        MgPlayerColDisable(gp->actor->actor);
        if (&gp->mots && &gp->mots && &gp->mots && M737_VecData(&gp->mots)) {
            M737_VecFree(&gp->mots);
        }
        fn_1_21078(&gp->disp, -1);
        if (&gp->ctrl) {
            M737_CTRL *ctrl = gp->ctrl;
            if (ctrl) {
                ((void *(*)(void *, s16))ctrl->vtbl[2])(ctrl, 1);
            }
        }
        fn_1_21D90(&gp->listener, 0);
        if (del > 0) {
            fn_1_1812C(gp);
        }
    }
    return gp;
}

/* The players' narrow collision hook: a player bumping another counts a hit for the other. */
BOOL fn_1_9184(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    M737_GPLAYER *other;

    if (b->type != 0) {
        return FALSE;
    }
    other = (M737_GPLAYER *)fn_1_78F8(lbl_1_bss_0, b->paramB);
    fn_1_91FC(other);
    return TRUE;
}

void fn_1_91FC(M737_GPLAYER *gp)
{
    gp->hits++;
}

void fn_1_920C(M737_GPLAYER *gp, s32 no)
{
    M737_PlayerState(gp, no);
}

/* The player's update: keep the actor and the model at the player's position around its state. */
void fn_1_93CC(M737_GPLAYER *gp)
{
    MgActorPosGet(gp->actor->actor, &gp->pos);
    if (fn_1_17EE4(&gp->state)) {
        M737_CALLPTMF1(gp->state, gp);
    }
    MgActorPosSetRaw(gp->actor->actor, &gp->pos);
    Hu3DModelPosSetV(gp->model, &gp->pos);
}

/* Whether a point is within reach of the player (100 across, 125 deep). */
u8 fn_1_9440(M737_GPLAYER *gp, HuVecF *pos)
{
    HuVecF d;
    float dx;
    float dz;

    PSVECSubtract(&gp->pos, pos, &d);
    dx = d.x < 0.0f ? -d.x : d.x;
    if (dx > 100.0f) {
        return FALSE;
    }
    dz = d.z < 0.0f ? -d.z : d.z;
    if (dz > 125.0f) {
        return FALSE;
    }
    return TRUE;
}

/* Push two players apart to 140 units, half each; the first one counts a hit. */
void fn_1_9524(M737_GPLAYER *gp, M737_GPLAYER *other)
{
    HuVecF otherPos = other->pos;
    HuVecF d;
    HuVecF half;
    HuVecF back;
    float len;

    PSVECSubtract(&gp->pos, &otherPos, &d);
    if (0.0f != d.x || 0.0f != d.z) {
        len = PSVECMag(&d);
        if (len < 140.0f) {
            PSVECScale(&d, &d, (140.0f - len) / len);
            PSVECScale(&d, &half, 0.5f);
            PSVECScale(&d, &back, -0.5f);
            PSVECAdd(&half, &gp->pos, &gp->pos);
            PSVECAdd(&back, &otherPos, &otherPos);
            other->pos = otherPos;
            gp->hits++;
        }
    }
}

/* Look for a crate within reach that nobody carries: mark it as this player's target, and when
 * grabbing, pick it up (noting whether it is the kind asked for). */
u8 fn_1_96B0(M737_GPLAYER *gp)
{
    M737_BOARD *board = lbl_1_bss_0;
    M737_VECTOR crates;
    s32 n;
    s32 i;

    M737_VecInit(&crates);
    fn_1_22900(3, &crates);
    n = crates.size;
    for (i = 0; i < n; i++) {
        struct M737_CRATE_s *crate = ((struct M737_CRATE_s **)crates.data)[i];
        if (!crate->carried) {
            HuVecF pos = crate->pos;
            if (crate->gone != 1 && fn_1_9440(gp, &pos)) {
                M737_BOARD *b = lbl_1_bss_0;
                fn_1_7964(b, gp->playerNo, i);
                if (gp->grab == 1) {
                    gp->want = crate->kind;
                    gp->match = fn_1_994C(gp);
                    fn_1_121B8(crate, 1, gp->team);
                    fn_1_7908(b, gp->playerNo, gp->match);
                    gp->crate = crate;
                    if (crates.data) {
                        fn_1_1812C(crates.data);
                    }
                    return TRUE;
                }
                fn_1_121C0(crate, 1, gp->team);
                break;
            }
        }
    }
    if (crates.data) {
        fn_1_1812C(crates.data);
    }
    return FALSE;
}

/* Whether the crate the player holds is the kind the board asks for. */
u8 fn_1_994C(M737_GPLAYER *gp)
{
    s32 kind = fn_1_7880(lbl_1_bss_0);
    u8 match = FALSE;
    if (kind == gp->want) {
        match = TRUE;
    }
    return match;
}

/* Player state 0: idle. */
void fn_1_99B4(M737_GPLAYER *gp)
{
    gp->idle = 1;
}

/* Player state 1: waiting. */
void fn_1_99C0(M737_GPLAYER *gp)
{
}

/* Player state 2: dropping in; on landing, a rumble and wait. */
void fn_1_99C4(M737_GPLAYER *gp)
{
    if (gp->pos.y < 20.0f) {
        omVibrate(gp->playerNo, 20, 7, 3);
        M737_PlayerState(gp, 1);
    }
}

/* Player state 3: clear the hit count. */
void fn_1_9BD4(M737_GPLAYER *gp)
{
    gp->hits = 0;
}

/* Player state 4: playing; the A button grabs (the actor's action flag 0x200). */
void fn_1_9BE0(M737_GPLAYER *gp)
{
    M737_CTRL *ctrl = gp->ctrl;
    u32 btn;
    float mag;

    fn_1_0(ctrl);
    btn = ctrl->input.btn;
    mag = ctrl->input.mag;
    if (MgPlayerColAttrCheck(gp->actor, 0x200)) {
        M737_PlayerState(gp, 7);
    }
}

/* Player state 7: grab whatever crate is in reach, drop it on the board, and play on. */
void fn_1_9E08(M737_GPLAYER *gp)
{
    gp->grab = 1;
    gp->free = 0;
    if (fn_1_96B0(gp)) {
        fn_1_AA20(gp);
    }
    ((void (*)(M737_CTRL *))gp->ctrl->vtbl[4])(gp->ctrl);
    gp->want = -1;
    gp->match = 0;
    gp->free = 1;
    gp->grab = 0;
    M737_PlayerState(gp, 4);
}

/* Player state 8: finished. */
void fn_1_A054(M737_GPLAYER *gp)
{
    gp->free = 1;
    M737_PlayerState(gp, 1);
}

/* Push this player apart from each of the others. */
void fn_1_A218(M737_GPLAYER *gp)
{
    M737_BOARD *board = lbl_1_bss_0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (gp->playerNo != i) {
            M737_GPLAYER *other = (M737_GPLAYER *)fn_1_78F8(board, i);
            HuVecF otherPos = other->pos;
            HuVecF d;
            HuVecF half;
            HuVecF back;
            float len;
            float s;

            PSVECSubtract(&gp->pos, &otherPos, &d);
            if (0.0f != d.x || 0.0f != d.z) {
                len = PSVECMag(&d);
                if (len < 140.0f) {
                    s = (140.0f - len) / len;
                    PSVECScale(&d, &d, s);
                    PSVECScale(&d, &half, 0.5f);
                    PSVECScale(&d, &back, -0.5f);
                    PSVECAdd(&half, &gp->pos, &gp->pos);
                    PSVECAdd(&back, &otherPos, &otherPos);
                    other->pos = otherPos;
                    gp->hits++;
                }
            }
        }
    }
}

/* The result for a player: their team won (motion 2) or not (motion 3), then the result state. */
void fn_1_A3F0(M737_GPLAYER *gp, s32 winner)
{
    fn_1_AB40(gp);
    gp->motNo = -1;
    if (winner == -1) {
        fn_1_AC7C(gp, 3, 0, 8.0f);
        M737_PlayerState(gp, 6);
    }
    else {
        if (winner == gp->team) {
            fn_1_AC7C(gp, 2, 0, 8.0f);
        }
        else {
            fn_1_AC7C(gp, 3, 0, 8.0f);
        }
        M737_PlayerState(gp, 6);
    }
}

/* Player state 6: when the result motion ends, stand. */
void fn_1_A814(M737_GPLAYER *gp)
{
    if (CharMotionEndCheck(gp->charModel)) {
        fn_1_AC7C(gp, 0, 1, 8.0f);
        M737_PlayerState(gp, 1);
    }
}

/* Drop the crate held on the board: one the board asked for scores a point for the team. */
void fn_1_AA20(M737_GPLAYER *gp)
{
    struct M737_CRATE_s *crate;
    u8 gone;

    fn_1_121B8(gp->crate, 0, gp->team);
    crate = gp->crate;
    gone = crate->match;
    if (gp->match == 1 && gone == 0) {
        fn_1_127BC(gp->crate, gp->slot);
        omVibrate(gp->playerNo, 20, 4, 4);
        fn_1_1C8DC(2, 2, (s32)&gp->pos, 0.0f);
        fn_1_7888(lbl_1_bss_0, gp->team);
        fn_1_15214(2, 0x610, &gp->pos);
    }
    fn_1_127AC(gp->crate);
}

/* Player state 5. */
void fn_1_AB00(M737_GPLAYER *gp)
{
}

void fn_1_AB04(M737_GPLAYER *gp)
{
    gp->motNo = -1;
    MgPlayerAttrReset(gp->actor, 1);
}

void fn_1_AB40(M737_GPLAYER *gp)
{
    MgPlayerAttrSet(gp->actor, 1);
}

/* Load the player's six motions. */
void fn_1_AB74(M737_GPLAYER *gp)
{
    gp->mots.size = 0;
    fn_1_AC08(gp, 0xB00000);
    fn_1_AC08(gp, 0xAA0038);
    fn_1_AC08(gp, 0xB0001D);
    fn_1_AC08(gp, 0xB0001E);
    fn_1_AC08(gp, 0xB0001F);
    fn_1_AC08(gp, 0xAA0031);
    CharMotionDataClose(gp->charModel);
}

void fn_1_AC08(M737_GPLAYER *gp, u32 dataNum)
{
    s16 mot = CharMotionCreate(gp->charModel, dataNum);
    fn_1_BF78(&gp->mots, (s16 *)gp->mots.data + gp->mots.size, 1, &mot);
}

void fn_1_AC7C(M737_GPLAYER *gp, u32 no, u8 loop, float shift)
{
    M737_PlayerMot(gp, no, loop, shift);
}

/* Event 2: spawn the player and let it drop in. */
void fn_1_AD3C(M737_GPLAYER *gp, M737_EVMSG *msg)
{
    Hu3DModelShadowSet(gp->model);
    MgPlayerSpawn(gp->actor, &gp->pos);
    M737_PlayerState(gp, 2);
}

/* Event 4. */
void fn_1_AF30(M737_GPLAYER *gp, M737_EVMSG *msg)
{
    M737_PlayerState(gp, 3);
}

/* Event 5: play. */
void fn_1_B0EC(M737_GPLAYER *gp, M737_EVMSG *msg)
{
    fn_1_7908(lbl_1_bss_0, gp->playerNo, 0);
    gp->want = -1;
    gp->match = 0;
    gp->free = 1;
    gp->grab = 0;
    gp->done = 0;
    MgPlayerSpawn(gp->actor, &gp->pos);
    gp->motNo = -1;
    MgPlayerAttrReset(gp->actor, 1);
    M737_PlayerState(gp, 4);
}

/* Event 6: the round is over. */
void fn_1_B350(M737_GPLAYER *gp, M737_EVMSG *msg)
{
    gp->done = 1;
    gp->free = 0;
    MgPlayerAttrSet(gp->actor, 1);
    M737_PlayerState(gp, 8);
}

/* Clear the player's look (stun, squash and hide). */
void fn_1_B54C(M737_GPLAYER *gp)
{
    MgPlayerModeAttrReset(gp->actor, 0x1F);
    MgPlayerAttrReset(gp->actor, 4);
    Hu3DModelScaleSet(gp->model, 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrReset(gp->model, 1);
    gp->actor->stunType = 0;
    gp->actor->stunTime = 0.0f;
}

/* Event 8: stop. */
void fn_1_B5E4(M737_GPLAYER *gp, M737_EVMSG *msg)
{
    MgPlayerAttrSet(gp->actor, 1);
    M737_PlayerState(gp, 0);
}

/* Event 9: back to the player's place in the result line-up, facing the camera. */
void fn_1_B7D0(M737_GPLAYER *gp, M737_EVMSG *msg)
{
    HuVecF place[4];

    memcpy(place, &lbl_1_rodata_3A4, sizeof(place));
    gp->pos = place[gp->slot];
    MgPlayerDespawn(gp->actor);
    MgActorPosSetHit(gp->actor, &gp->pos);
    MgPlayerModeAttrReset(gp->actor, 0x1F);
    MgPlayerAttrReset(gp->actor, 4);
    Hu3DModelScaleSet(gp->model, 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrReset(gp->model, 1);
    gp->actor->stunType = 0;
    gp->actor->stunTime = 0.0f;
    M737_PlayerMot(gp, 0, 1, 0.0f);
    gp->rotY = 0.0f;
    MgActorRotYSet(gp->actor->actor, gp->rotY);
    Hu3DModelRotSet(gp->model, 0.0f, gp->rotY, 0.0f);
    M737_PlayerState(gp, 1);
}

/* Event 10: the winner (p2 points at it): cheer for the player's team, otherwise droop. */
void fn_1_BB98(M737_GPLAYER *gp, M737_EVMSG *msg)
{
    s32 winner;

    MgPlayerAttrSet(gp->actor, 1);
    winner = *(s32 *)msg->p2;
    if (winner != -1) {
        if (winner == gp->team) {
            fn_1_BC28(gp, 1);
        }
        else {
            fn_1_BC28(gp, 0);
        }
    }
    else {
        fn_1_BC28(gp, 0);
    }
}

/* The win (motion 4, and a win for the player) or the loss (motion 5). */
void fn_1_BC28(M737_GPLAYER *gp, u8 won)
{
    if (won) {
        M737_PlayerMot(gp, 4, 0, 8.0f);
        fn_1_251C8(gp->playerNo);
    }
    else {
        M737_PlayerMot(gp, 5, 0, 8.0f);
    }
}

/* Vector destructor. */
M737_VECTOR *fn_1_BD5C(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M737_VecData(vec)) {
            M737_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* Vector destructor. */
M737_VECTOR *fn_1_BDF0(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M737_VecData(vec)) {
            M737_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* Vector destructor. */
M737_VECTOR *fn_1_BE7C(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M737_VecData(vec)) {
            M737_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* vector<s16>::at */
s16 *fn_1_BF00(M737_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M737_STDERR, "vector::at index out of range");
        fn_800F6464();
    }
    return (s16 *)vec->data + i;
}

/* vector<s16>::insert(pos, num, *value) */
void fn_1_BF78(M737_VECTOR *vec, s16 *pos, s32 num, s16 *value)
{
    M737_VectorInsert(vec, pos, num, value, sizeof(s16), 0x7FFFFFFF);
}

M737_PTMFHANDLER *fn_1_C328(M737_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_528;
        if (handler) {
            handler->vtbl = lbl_1_data_F4;
        }
        if (del > 0) {
            fn_1_1812C(handler);
        }
    }
    return handler;
}

/* Delete the controller a pointer holds. */
M737_CTRL **fn_1_C394(M737_CTRL **owner, s16 del)
{
    M737_CTRL *ctrl;

    if (owner) {
        ctrl = *owner;
        if (ctrl) {
            ctrl = ((void *(*)(void *, s16))ctrl->vtbl[2])(ctrl, 1);
        }
        if (del > 0) {
            fn_1_1812C(owner);
        }
    }
    return owner;
}

/* Register a member-function handler with a dispatcher (this file's second copy). */
void fn_1_C410(M737_EVDISPATCH *disp, M737_BOUND *bound, s32 key)
{
    M737_PTMFHANDLER *handler = fn_1_1802C(sizeof(M737_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_F4;
        handler->vtbl = lbl_1_data_528;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_211B8(disp, (M737_EVHANDLER *)handler, key);
}

void fn_1_C4C0(M737_PTMFHANDLER *handler, M737_EVMSG *msg)
{
    M737_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* File 4's static initialiser: header constants and the gravity per frame squared. */
void fn_1_C50C(void)
{
    lbl_1_bss_48 = fn_1_6280(2);
    lbl_1_bss_4C = fn_1_626C(3.5);
    lbl_1_bss_50 = fn_1_626C(3.5);
    lbl_1_bss_54 = 0.016666666666666666 * (0.016666666666666666 * lbl_1_data_390);
}
/* ---- file 5: the judge, the round timer, the score rows, the sign and the crates ---- */

/* The round timer (its global is lbl_1_bss_18): ten seconds a round. */

/* The two score rows (its global is lbl_1_bss_1C): a row of three icons per team, under the
 * team's two characters. */

/* The sign over the board (0x88, event id 0): shows the crate kind each round asks for, in a
 * shuffled order, fading in through a ripple of the floor reflection. */

/* The judge (0x50, event id 0; its global is lbl_1_bss_2C): runs the rounds. Each round the
 * sign asks for a kind; a team that gets two of it scores; three points win, else five rounds. */

/* A crate (0x94, event id 3): rises into its place on the wall at the start; a player picks it
 * up; a crate of the kind asked for flies to the team's side and stays there. */

static inline void M737_Bind5b(M737_EVDISPATCH *disp, M737_PTMF ptmf, void *obj, s32 key)
{
    M737_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_FA7C(disp, &bound, key);
}

static inline void M737_Bind6(M737_EVDISPATCH *disp, M737_PTMF ptmf, void *obj, s32 key)
{
    M737_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_12B14(disp, &bound, key);
}

/* The judge's states, filled in on first use. */
static inline M737_PTMF *M737_JudgeStates(void)
{
    if (!lbl_1_bss_60) {
        ((M737_PTMF *)lbl_1_data_5F8)[0] = lbl_1_data_568;
        ((M737_PTMF *)lbl_1_data_5F8)[1] = lbl_1_data_574;
        ((M737_PTMF *)lbl_1_data_5F8)[2] = lbl_1_data_580;
        ((M737_PTMF *)lbl_1_data_5F8)[3] = lbl_1_data_58C;
        ((M737_PTMF *)lbl_1_data_5F8)[4] = lbl_1_data_598;
        ((M737_PTMF *)lbl_1_data_5F8)[5] = lbl_1_data_5A4;
        ((M737_PTMF *)lbl_1_data_5F8)[6] = lbl_1_data_5B0;
        ((M737_PTMF *)lbl_1_data_5F8)[7] = lbl_1_data_5BC;
        ((M737_PTMF *)lbl_1_data_5F8)[8] = lbl_1_data_5C8;
        ((M737_PTMF *)lbl_1_data_5F8)[9] = lbl_1_data_5D4;
        ((M737_PTMF *)lbl_1_data_5F8)[10] = lbl_1_data_5E0;
        ((M737_PTMF *)lbl_1_data_5F8)[11] = lbl_1_data_5EC;
        lbl_1_bss_60 = 1;
    }
    return (M737_PTMF *)lbl_1_data_5F8;
}

static inline void M737_JudgeSet(M737_JUDGE *judge, s32 no)
{
    judge->state = M737_JudgeStates()[no];
    judge->stateNo = no;
}

static inline u8 M737_SignReady(M737_SIGN *sign)
{
    return sign->ready;
}

/* The judge. */
M737_JUDGE *fn_1_C5C8(M737_JUDGE *judge)
{
    s32 i;
    M737_ROUNDTIMER *timer;
    M737_SIGN *sign;

    fn_1_21CB4(&judge->listener, 0);
    lbl_1_bss_2C = judge;
    judge->listener.vtbl = lbl_1_data_690;
    judge->timeUp = 0;
    judge->over = 0;
    judge->round = 0;
    judge->winner = -1;
    judge->done = 0;
    fn_1_20FE4(&judge->disp, 0);
    M737_Bind5b(&judge->disp, lbl_1_data_538, judge, 0);
    M737_Bind5b(&judge->disp, lbl_1_data_544, judge, 7);
    M737_Bind5b(&judge->disp, lbl_1_data_550, judge, 8);
    M737_Bind5b(&judge->disp, lbl_1_data_55C, judge, 9);
    for (i = 0; i < 2; i++) {
        judge->points[i] = 0;
    }
    timer = fn_1_1802C(sizeof(M737_ROUNDTIMER));
    if (timer) {
        timer = fn_1_FEEC(timer);
    }
    judge->timer = timer;
    sign = fn_1_1802C(sizeof(M737_SIGN));
    if (sign) {
        sign = fn_1_100C0(sign);
    }
    judge->sign = sign;
    fn_1_C9BC(judge, 0);
    return judge;
}

M737_JUDGE *fn_1_C924(M737_JUDGE *judge, s16 del)
{
    if (judge) {
        judge->listener.vtbl = lbl_1_data_690;
        fn_1_FF74(judge->timer, 1);
        fn_1_21078(&judge->disp, -1);
        if (&judge->timer) {
            lbl_1_bss_2C = NULL;
        }
        fn_1_21D90(&judge->listener, 0);
        if (del > 0) {
            fn_1_1812C(judge);
        }
    }
    return judge;
}

/* Set the judge's state. */
void fn_1_C9BC(M737_JUDGE *judge, s32 no)
{
    M737_JudgeSet(judge, no);
}

/* The judge's update: run its state. */
void fn_1_CBF4(M737_JUDGE *judge)
{
    if (fn_1_17EE4(&judge->state)) {
        M737_CALLPTMF1(judge->state, judge);
    }
}

/* Judge state 0: nothing. */
void fn_1_CC3C(M737_JUDGE *judge)
{
}

/* Judge state 3: once the sign shows the kind, start the round. */
void fn_1_CC40(M737_JUDGE *judge)
{
    M737_BOARD *board;
    s32 i;

    if (M737_SignReady(judge->sign)) {
        judge->timeUp = 0;
        fn_1_FFE8(judge->timer);
        judge->kind = judge->sign->kind;
        board = lbl_1_bss_0;
        fn_1_7878(board, judge->kind);
        fn_1_78A0(board);
        for (i = 0; i < 2; i++) {
            judge->won[i] = 0;
        }
        judge->winner = -1;
        M737_JudgeSet(judge, 2);
        fn_1_1CBA0(0, 5, 0.0f);
    }
}

/* Judge state 2: the round runs until time is up or a team has two of the kind. */
void fn_1_CF40(M737_JUDGE *judge)
{
    u8 scored;

    if (fn_1_10098(judge->timer)) {
        judge->timeUp = 1;
    }
    scored = fn_1_D20C(judge);
    if (judge->timeUp || scored == 1) {
        fn_1_10048(judge->timer);
        fn_1_1CBA0(0, 6, 0.0f);
        M737_JudgeSet(judge, 10);
        judge->round++;
    }
}

/* Whether a team has two of the kind: it scores (both at once: one at random). */
u8 fn_1_D20C(M737_JUDGE *judge)
{
    u8 scored = 0;
    M737_BOARD *board = lbl_1_bss_0;
    s32 count[2] = { 0, 0 };
    s32 i;

    for (i = 0; i < 2; i++) {
        count[i] = fn_1_78D8(board, i);
    }
    if (count[0] >= 2 && count[1] >= 2) {
        judge->winner = fn_1_29850() & 1;
        judge->points[judge->winner]++;
        scored = 1;
    }
    else {
        if (count[0] >= 2) {
            judge->winner = 0;
            judge->points[0]++;
            scored = 1;
        }
        if (count[1] >= 2) {
            judge->winner = 1;
            judge->points[1]++;
            scored = 1;
        }
    }
    return scored;
}

/* Judge state 10: once every crate is settled, give the point and sound it. */
void fn_1_D328(M737_JUDGE *judge)
{
    M737_VECTOR crates;
    s32 n;
    M737_BOARD *board;
    s32 i;

    M737_VecInit(&crates);
    fn_1_22900(3, &crates);
    n = crates.size;
    board = lbl_1_bss_0;
    for (i = 0; i < n; i++) {
        M737_CRATE *crate = ((M737_CRATE **)crates.data)[i];
        if (!fn_1_7A6C(board, i) && !crate->settled) {
            if (crates.data) {
                fn_1_1812C(crates.data);
            }
            return;
        }
    }
    if (judge->winner != -1) {
        M737_SCORES *scores = lbl_1_bss_1C;
        fn_1_FE9C(scores, judge->winner, judge->points[judge->winner]);
        fn_1_13F88(lbl_1_data_688[judge->winner]);
    }
    M737_JudgeSet(judge, 9);
    if (crates.data) {
        fn_1_1812C(crates.data);
    }
}

/* Judge state 9: once every player is free, the fans and players react to the round. */
void fn_1_D6B0(M737_JUDGE *judge)
{
    M737_VECTOR players;
    M737_VECTOR fans;
    s32 numPlayers;
    s32 numFans;
    s32 i;

    M737_VecInit(&players);
    fn_1_22900(2, &players);
    numPlayers = players.size;
    for (i = 0; i < numPlayers; i++) {
        M737_GPLAYER *gp = ((M737_GPLAYER **)players.data)[i];
        if (!gp->free) {
            if (players.data) {
                fn_1_1812C(players.data);
            }
            return;
        }
    }
    M737_VecInit(&fans);
    fn_1_22900(5, &fans);
    numFans = fans.size;
    for (i = 0; i < numFans; i++) {
        fn_1_6BA8(((M737_FAN **)fans.data)[i], judge->winner, 0);
    }
    for (i = 0; i < numPlayers; i++) {
        fn_1_A3F0(((M737_GPLAYER **)players.data)[i], judge->winner);
    }
    if (judge->winner != -1) {
        fn_1_1C8DC(2, 1, (s32)&judge->winner, 0.0f);
    }
    M737_JudgeSet(judge, 11);
    if (fans.data) {
        fn_1_1812C(fans.data);
    }
    if (players.data) {
        fn_1_1812C(players.data);
    }
}

/* Judge state 11: once the fans are done, end the game at three points or five rounds; else
 * next round. */
void fn_1_DAB0(M737_JUDGE *judge)
{
    M737_VECTOR fans;
    s32 n;
    s32 i;
    u8 won;

    M737_VecInit(&fans);
    fn_1_22900(5, &fans);
    n = fans.size;
    for (i = 0; i < n; i++) {
        M737_FAN *fan = ((M737_FAN **)fans.data)[i];
        if (!fan->idle) {
            if (fans.data) {
                fn_1_1812C(fans.data);
            }
            return;
        }
    }
    won = 0;
    for (i = 0; i < 2; i++) {
        if (judge->points[i] == 3) {
            judge->won[i] = 1;
            won = 1;
        }
    }
    if (won == 1) {
        judge->over = 1;
        M737_JudgeSet(judge, 0);
        if (fans.data) {
            fn_1_1812C(fans.data);
        }
        return;
    }
    if (judge->round >= 5) {
        judge->over = 1;
        M737_JudgeSet(judge, 0);
        if (fans.data) {
            fn_1_1812C(fans.data);
        }
        return;
    }
    M737_JudgeSet(judge, 6);
    if (fans.data) {
        fn_1_1812C(fans.data);
    }
}

/* Judge state 6: the sign fades out. */
void fn_1_E2A8(M737_JUDGE *judge)
{
    fn_1_1134C(judge->sign);
    M737_JudgeSet(judge, 8);
}

/* Judge state 8: once the sign is gone and every player is free, clear the crates. */
void fn_1_E508(M737_JUDGE *judge)
{
    M737_VECTOR players;
    s32 n;
    s32 i;

    if (M737_SignReady(judge->sign)) {
        M737_VecInit(&players);
        fn_1_22900(2, &players);
        n = players.size;
        for (i = 0; i < n; i++) {
            M737_GPLAYER *gp = ((M737_GPLAYER **)players.data)[i];
            if (!gp->free) {
                if (players.data) {
                    fn_1_1812C(players.data);
                }
                return;
            }
        }
        M737_JudgeSet(judge, 4);
        if (players.data) {
            fn_1_1812C(players.data);
        }
    }
}

/* Hide every crate of the kind asked for that is still on the wall, and the sign. */
static inline void M737_HideKind(M737_JUDGE *judge)
{
    M737_VECTOR crates;
    s32 n;
    s32 i;

    M737_VecInit(&crates);
    fn_1_22900(3, &crates);
    n = crates.size;
    for (i = 0; i < n; i++) {
        M737_CRATE *crate = ((M737_CRATE **)crates.data)[i];
        if (!crate->carried && judge->kind == crate->kind) {
            fn_1_1295C(crate);
        }
    }
    fn_1_112F4(judge->sign);
    if (crates.data) {
        fn_1_1812C(crates.data);
    }
}

void fn_1_E81C(M737_JUDGE *judge)
{
    M737_HideKind(judge);
}

/* Judge state 4: clear away every crate of the kind asked for that is still on the wall. */
void fn_1_E8EC(M737_JUDGE *judge)
{
    M737_VECTOR crates;
    s32 n;
    s32 i;

    M737_VecInit(&crates);
    fn_1_22900(3, &crates);
    n = crates.size;
    for (i = 0; i < n; i++) {
        M737_CRATE *crate = ((M737_CRATE **)crates.data)[i];
        if (!crate->carried && judge->kind == crate->kind) {
            fn_1_128A8(crate);
        }
    }
    M737_JudgeSet(judge, 5);
    if (crates.data) {
        fn_1_1812C(crates.data);
    }
}

/* Judge state 5: next round: the sign shows the next kind. */
void fn_1_EBE4(M737_JUDGE *judge)
{
    M737_BOARD *board;

    fn_1_1CBA0(0, 4, 0.0f);
    fn_1_10C28(judge->sign);
    board = lbl_1_bss_0;
    fn_1_79A4(board);
    M737_JudgeSet(judge, 3);
}

/* Judge state 1: nothing. */
void fn_1_EE90(M737_JUDGE *judge)
{
}

/* Judge state 7: once every crate is settled and the sign is ready, the judge is done. */
void fn_1_EE94(M737_JUDGE *judge)
{
    M737_VECTOR crates;
    s32 n;
    M737_BOARD *board;
    s32 i;

    M737_VecInit(&crates);
    fn_1_22900(3, &crates);
    n = crates.size;
    board = lbl_1_bss_0;
    for (i = 0; i < n; i++) {
        M737_CRATE *crate = ((M737_CRATE **)crates.data)[i];
        if (!fn_1_7A6C(board, i) && !crate->settled) {
            if (crates.data) {
                fn_1_1812C(crates.data);
            }
            return;
        }
    }
    if (!M737_SignReady(judge->sign)) {
        if (crates.data) {
            fn_1_1812C(crates.data);
        }
        return;
    }
    judge->done = 1;
    M737_JudgeSet(judge, 0);
    if (crates.data) {
        fn_1_1812C(crates.data);
    }
}

/* Event 0: stop. */
void fn_1_F204(M737_JUDGE *judge, M737_EVMSG *msg)
{
    M737_JudgeSet(judge, 1);
}

/* Event 7 (play): show the score rows and the first kind. */
void fn_1_F438(M737_JUDGE *judge, M737_EVMSG *msg)
{
    M737_SCORES *scores = lbl_1_bss_1C;
    M737_BOARD *board;

    fn_1_FE7C(scores);
    fn_1_113A8(judge->sign);
    board = lbl_1_bss_0;
    fn_1_79A4(board);
    M737_JudgeSet(judge, 3);
}

/* Event 8 (finish): stop the timer and wait for the crates. */
void fn_1_F6D8(M737_JUDGE *judge, M737_EVMSG *msg)
{
    fn_1_10048(judge->timer);
    M737_JudgeSet(judge, 7);
}

/* Event 9: hide the crates of the kind asked for, and the sign. */
void fn_1_F938(M737_JUDGE *judge, M737_EVMSG *msg)
{
    M737_HideKind(judge);
}

/* A singleton's destructor (the judge's). */
void *fn_1_FA20(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_2C = NULL;
        if (del > 0) {
            fn_1_1812C(obj);
        }
    }
    return obj;
}

/* Register a member-function handler with a dispatcher (this file's copy for the judge). */
void fn_1_FA7C(M737_EVDISPATCH *disp, M737_BOUND *bound, s32 key)
{
    M737_PTMFHANDLER *handler = fn_1_1802C(sizeof(M737_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_F4;
        handler->vtbl = lbl_1_data_6A0;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_211B8(disp, (M737_EVHANDLER *)handler, key);
}

M737_PTMFHANDLER *fn_1_FB2C(M737_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_6A0;
        if (handler) {
            handler->vtbl = lbl_1_data_F4;
        }
        if (del > 0) {
            fn_1_1812C(handler);
        }
    }
    return handler;
}

void fn_1_FB98(M737_PTMFHANDLER *handler, M737_EVMSG *msg)
{
    M737_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* [0, max) */
s32 fn_1_FBE4(s32 max)
{
    return fn_1_29878(max);
}

/* The score rows, each at its corner with its team's two characters. */
M737_SCORES *fn_1_FC0C(M737_SCORES *scores)
{
    s32 pos[2][2];
    M737_BOARD *board;
    s32 team;

    lbl_1_bss_1C = scores;
    __construct_array(scores->rows, fn_1_11660, fn_1_115E4, sizeof(M737_ICONROW *), 2);
    *(M737_S32X4 *)pos = *(M737_S32X4 *)lbl_1_rodata_400;
    board = lbl_1_bss_0;
    for (team = 0; team < 2; team++) {
        u8 chars[2];
        s32 n = 0;
        s32 i;
        M737_ICONROW **holder;
        M737_ICONROW *row;

        for (i = 0; i < 4; i++) {
            if (team == fn_1_7934(board, i)) {
                M737_GPLAYER *gp = (M737_GPLAYER *)fn_1_78F8(board, i);
                chars[n++] = gp->charModel;
            }
        }
        holder = &scores->rows[team];
        row = fn_1_1802C(sizeof(M737_ICONROW));
        if (row) {
            row = fn_1_2AF7C(row, 3, chars, 2, NULL);
        }
        if (*holder != row) {
            M737_ICONROW *old = *holder;
            if (old) {
                M737_VDEL(old, 1);
            }
            *holder = row;
        }
        fn_1_2B610(*holder, pos[team][0], pos[team][1]);
        fn_1_2AC98(&(*holder)->box, team);
    }
    return scores;
}

/* Delete the score rows. */
M737_SCORES *fn_1_FE00(M737_SCORES *scores, s16 del)
{
    if (scores) {
        __destroy_arr(scores->rows, fn_1_115E4, sizeof(M737_ICONROW *), 2);
        if (scores) {
            lbl_1_bss_1C = NULL;
        }
        if (del > 0) {
            fn_1_1812C(scores);
        }
    }
    return scores;
}

/* Show the score rows. */
void fn_1_FE7C(M737_SCORES *scores)
{
    fn_1_2B7D0();
}

/* Light a team's icons up to its points. */
void fn_1_FE9C(M737_SCORES *scores, s32 team, s32 points)
{
    fn_1_2B284(scores->rows[team], points);
}

/* The round timer. */
M737_ROUNDTIMER *fn_1_FEEC(M737_ROUNDTIMER *timer)
{
    fn_1_2EBE4(&timer->timer, 0);
    lbl_1_bss_18 = timer;
    fn_1_2ECD0(&timer->timer, fn_1_1174C(10.0f), 0, 0);
    return timer;
}

M737_ROUNDTIMER *fn_1_FF74(M737_ROUNDTIMER *timer, s16 del)
{
    if (timer) {
        if (&timer->timer + 1) {
            lbl_1_bss_18 = NULL;
        }
        fn_1_2EC7C(&timer->timer, 0);
        if (del > 0) {
            fn_1_1812C(timer);
        }
    }
    return timer;
}

/* Start the timer again at ten seconds. */
void fn_1_FFE8(M737_ROUNDTIMER *timer)
{
    fn_1_2ECD0(&timer->timer, fn_1_1174C(10.0f), 0, 0);
    fn_1_2EE78(&timer->timer, 1);
}

/* Stop the timer. */
void fn_1_10048(M737_ROUNDTIMER *timer)
{
    fn_1_2EF2C(&timer->timer);
}

/* Hide the timer. */
void fn_1_10070(M737_ROUNDTIMER *timer)
{
    fn_1_2EEFC(&timer->timer);
}

/* Whether time is up. */
u8 fn_1_10098(M737_ROUNDTIMER *timer)
{
    return fn_1_2EFC4(&timer->timer);
}

/* The sign: the six kind models, lit from the front, in the frame; the kinds shuffled. */
M737_SIGN *fn_1_100C0(M737_SIGN *sign)
{
    HuVecF pos = lbl_1_rodata_41C;
    HuVecF rot = lbl_1_rodata_428;
    HuVecF lightPos;
    HuVecF lightDir;
    GXColor lightColor;
    HuVecF amb;
    M737_TEXHOLD *hold;
    s32 i;
    s32 k;
    s32 *first;
    s32 *last;
    s32 n;

    fn_1_21CB4(&sign->listener, 0);
    sign->listener.vtbl = lbl_1_data_704;
    M737_VecInit(&sign->order);
    sign->time = 0;
    sign->kind = -1;
    sign->ready = 0;
    sign->tpLvl = 0.0f;
    lightPos = lbl_1_rodata_434;
    lightDir = lbl_1_rodata_440;
    lightColor = *(GXColor *)lbl_1_rodata_44C;
    amb = lbl_1_rodata_450;
    hold = lbl_1_bss_14;
    for (i = 0; i < 6; i++) {
        M737_MODEL *model = fn_1_1802C(sizeof(M737_MODEL));
        HuVecF scale;
        s16 id;

        if (model) {
            model = fn_1_25C84(model, ((M737_MODEL **)hold->kinds.data)[i]);
        }
        scale = lbl_1_rodata_45C;
        fn_1_260FC(model, &scale);
        fn_1_25E30(model, 0x800000);
        fn_1_261FC(model, 1);
        fn_1_261C4(model, 5);
        fn_1_25E30(model, 1);
        fn_1_25E30(model, 0x400000);
        fn_1_25F50(model, &pos);
        fn_1_25FE0(model, &rot);
        fn_1_2618C(model, sign->tpLvl);
        id = model->id;
        sign->lights[i] = Hu3DLLightCreateV(id, &lightPos, &lightDir, &lightColor);
        Hu3DLLightStaticSet(id, sign->lights[i], 1);
        Hu3DLLightInfinitytSet(id, sign->lights[i]);
        fn_1_2632C(model, &amb);
        Hu3DModelLightBitReset(model->id, 0);
        sign->models[i] = model;
    }
    for (k = 0; k < 6; k++) {
        fn_1_54BC(&sign->order, (u32 *)sign->order.data + sign->order.size, 1, (u32 *)&k);
    }
    last = (s32 *)sign->order.data + sign->order.size;
    first = sign->order.data;
    n = last - first;
    if (n > 1) {
        for (last--; first < last; first++, n--) {
            s32 *other = first + fn_1_29878(n);
            s32 tmp = *first;
            *first = *other;
            *other = tmp;
        }
    }
    sign->next = 0;
    sign->scroll = 0.0f;
    sign->warp = 0.0f;
    sign->anims[0] = ((ANIMDATA **)hold->anims.data)[0];
    sign->anims[1] = ((ANIMDATA **)hold->anims.data)[1];
    sign->anim = 0;
    sign->zoom = 0.0f;
    {
        M737_MODEL *frame = fn_1_1802C(sizeof(M737_MODEL));
        if (frame) {
            frame = fn_1_25984(frame, 0x730002);
        }
        sign->frame = frame;
    }
    fn_1_261C4(sign->frame, 0);
    fn_1_261FC(sign->frame, 2);
    fn_1_26370(sign->frame, sign);
    Hu3DModelMatHookSet(sign->frame->id, fn_1_10754);
    sign->state = lbl_1_data_6B0;
    return sign;
}

/* Delete the sign. */
M737_SIGN *fn_1_10634(M737_SIGN *sign, s16 del)
{
    s32 i;

    if (sign) {
        sign->listener.vtbl = lbl_1_data_704;
        for (i = 0; i < 6; i++) {
            Hu3DLLightKill(sign->models[i]->id, sign->lights[i]);
            if (sign->models[i]) {
                M737_MODEL *model = sign->models[i];
                if (model) {
                    fn_1_25DE8(model, -1);
                }
                fn_1_1812C(model);
            }
        }
        if (&sign->order && &sign->order && &sign->order && M737_VecData(&sign->order)) {
            M737_VecFree(&sign->order);
        }
        fn_1_21D90(&sign->listener, 0);
        if (del > 0) {
            fn_1_1812C(sign);
        }
    }
    return sign;
}

/* The sign frame's material hook. */
void fn_1_10754(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *mat)
{
    fn_1_10794(drawObj->model->hookData, drawObj, mat);
}

/* The sign frame's material: the floor reflection seen through a ripple map (scrolling while
 * the sign changes, or zoomed while it clears). */
void fn_1_10794(M737_SIGN *sign, HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *mat)
{
    M737_SCRCOPY *copy = lbl_1_bss_8;
    GXTexObj tex = copy->tex;
    Mtx m;
    Mtx s;
    float ind[2][3];
    float f;

    GXLoadTexObj(&tex, GX_TEXMAP0);
    if (sign->anim == 0) {
        HuSprTexLoad(sign->anims[sign->anim], 0, GX_TEXMAP1, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    }
    else {
        HuSprTexLoad(sign->anims[sign->anim], 0, GX_TEXMAP1, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    }
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_COPY);
    GXSetZCompLoc(GX_TRUE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumTexGens(2);
    PSMTXTrans(m, 1.0f, 0.0f, 0.0f);
    PSMTXScale(s, -1.0f, 1.0f, 1.0f);
    PSMTXConcat(m, s, m);
    GXLoadTexMtxImm(m, GX_TEXMTX0, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    memcpy(ind, lbl_1_rodata_46C, sizeof(ind));
    ind[0][0] = sign->warp;
    if (sign->anim == 0) {
        PSMTXTrans(m, 0.0f, sign->scroll, 0.0f);
        PSMTXScale(s, 1.0f, 8.0f, 1.0f);
    }
    else {
        f = 0.5f - 0.5f * sign->zoom;
        PSMTXTrans(m, f, f, 0.0f);
        PSMTXScale(s, sign->zoom, sign->zoom, 1.0f);
    }
    PSMTXConcat(m, s, m);
    GXLoadTexMtxImm(m, GX_TEXMTX1, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
    GXSetNumIndStages(1);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_1);
    GXSetIndTexMtx(GX_ITM_1, ind, 0);
    Hu3DMatLightSet(drawObj->model, 0, mat->hiliteScale);
}

/* The sign's update: run its state. */
void fn_1_10BDC(M737_SIGN *sign)
{
    if (fn_1_17EE4(&sign->state)) {
        M737_CALLPTMF1(sign->state, sign);
    }
}

/* Sign state: nothing. */
void fn_1_10C24(M737_SIGN *sign)
{
}

/* Show the next kind: only its model, fading in. */
static inline void M737_SignNext(M737_SIGN *sign)
{
    s32 i;

    sign->time = 0;
    sign->kind = -1;
    sign->ready = 0;
    sign->anim = 1;
    sign->scroll = 0.0f;
    sign->warp = 0.0f;
    sign->tpLvl = 0.0f;
    sign->zoom = 0.0f;
    sign->kind = ((s32 *)sign->order.data)[sign->next];
    sign->next++;
    for (i = 0; i < 6; i++) {
        fn_1_2618C(sign->models[i], sign->tpLvl);
        if (sign->kind == i) {
            fn_1_25E68(sign->models[i], 1);
        }
        else {
            fn_1_25E30(sign->models[i], 1);
        }
    }
    fn_1_13F88(0x60F);
    sign->state = lbl_1_data_6BC;
}

void fn_1_10C28(M737_SIGN *sign)
{
    M737_SignNext(sign);
}

/* Sign state: the kind fades in over half a second through a ripple. */
void fn_1_10D88(M737_SIGN *sign)
{
    sign->tpLvl = sign->time / 30.0f;
    fn_1_2618C(sign->models[sign->kind], sign->tpLvl);
    sign->scroll = sign->time / 15.0f;
    if (sign->time < 15.0f) {
        sign->warp = 0.1f * (sign->time / 15.0f);
    }
    else {
        sign->warp = 0.1f * (1.0f - (sign->time - 15.0f) / 15.0f);
    }
    if (sign->warp > 0.1f) {
        sign->warp = 0.1f;
    }
    sign->zoom = 1.0f - sign->time / 30.0f;
    sign->time++;
    if (sign->time > 30.0f) {
        sign->ready = 1;
        sign->state = lbl_1_data_6C8;
    }
}

/* Sign state: the kind fades out. */
void fn_1_11038(M737_SIGN *sign)
{
    u8 done;

    sign->tpLvl = sign->tpLvl + 0.05000000074505806 * -sign->tpLvl;
    done = 0;
    if (sign->tpLvl < 0.05f) {
        sign->tpLvl = 0.0f;
        done = 1;
    }
    fn_1_2618C(sign->models[sign->kind], sign->tpLvl);
    if (done) {
        sign->ready = 1;
        sign->state = lbl_1_data_6D4;
    }
}

/* Sign state: a ripple over the sign for a second. */
void fn_1_11124(M737_SIGN *sign)
{
    if (sign->time < 30.0f) {
        sign->warp = 0.4f * (sign->time / 30.0f);
    }
    else {
        sign->warp = 0.4f * (1.0f - (sign->time - 60.0f) / 30.0f);
    }
    if (sign->warp > 0.4f) {
        sign->warp = 0.4f;
    }
    sign->zoom = 1.0f - sign->time / 60.0f;
    sign->time++;
    if (sign->time > 60) {
        sign->ready = 1;
        sign->state = lbl_1_data_6E0;
    }
}

/* Hide every kind. */
void fn_1_112F4(M737_SIGN *sign)
{
    s32 i;
    for (i = 0; i < 6; i++) {
        fn_1_25E30(sign->models[i], 1);
    }
}

/* Start fading the kind out. */
void fn_1_1134C(M737_SIGN *sign)
{
    sign->tpLvl = 1.0f;
    sign->ready = 0;
    sign->state = lbl_1_data_6EC;
}

/* The first kind. */
void fn_1_113A8(M737_SIGN *sign)
{
    sign->time = 0;
    sign->kind = -1;
    sign->ready = 0;
    sign->anim = 1;
    sign->scroll = 0.0f;
    sign->warp = 0.0f;
    sign->zoom = 0.0f;
    M737_SignNext(sign);
}

/* Start the ripple. */
void fn_1_11558(M737_SIGN *sign)
{
    sign->time = 0;
    sign->ready = 0;
    sign->anim = 1;
    sign->scroll = 0.0f;
    sign->warp = 0.0f;
    sign->zoom = 0.0f;
    sign->state = lbl_1_data_6F8;
}

/* Delete what a pointer holds. */
M737_ICONROW **fn_1_115E4(M737_ICONROW **owner, s16 del)
{
    if (owner) {
        M737_ICONROW *row = *owner;
        if (row) {
            M737_VDEL(row, 1);
        }
        if (del > 0) {
            fn_1_1812C(owner);
        }
    }
    return owner;
}

/* An empty pointer holder. */
M737_ICONROW **fn_1_11660(M737_ICONROW **owner)
{
    fn_1_1168C(owner, NULL);
    return owner;
}

void fn_1_1168C(M737_ICONROW **owner, M737_ICONROW *row)
{
    *owner = row;
}

/* A singleton's destructor (the score rows'). */
void *fn_1_11694(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_1C = NULL;
        if (del > 0) {
            fn_1_1812C(obj);
        }
    }
    return obj;
}

/* A singleton's destructor (the round timer's). */
void *fn_1_116F0(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_18 = NULL;
        if (del > 0) {
            fn_1_1812C(obj);
        }
    }
    return obj;
}

/* Seconds to frames. */
float fn_1_1174C(float sec)
{
    return 60.0f * sec;
}

/* A crate in its slot on the wall: three rows of three each side, two deep. */
M737_CRATE *fn_1_11760(M737_CRATE *crate, M737_MODEL *src, s32 slot, s32 kind, HuVecF *home)
{
    M737_BOARD *board;
    float x;
    float y;
    M737_BUBBLES *bubbles;

    fn_1_21CB4(&crate->listener, 3);
    fn_1_25C84(&crate->model, src);
    crate->listener.vtbl = lbl_1_data_7EC;
    crate->home = *home;
    crate->slot = slot;
    crate->kind = kind;
    crate->gone = 0;
    crate->lit = 0;
    crate->time = 0.0f;
    crate->carried = 0;
    crate->match = 0;
    crate->unk54 = 0;
    crate->step = 0;
    crate->settled = 0;
    crate->rise = 0;
    fn_1_20FE4(&crate->disp, 0);
    fn_1_26888(&crate->model);
    fn_1_261C4(&crate->model, 3);
    fn_1_261FC(&crate->model, 3);
    fn_1_25E68(&crate->model, 1);
    crate->fall = -6.6666665f;
    M737_Bind6(&crate->disp, lbl_1_data_750, crate, 1);
    M737_Bind6(&crate->disp, lbl_1_data_75C, crate, 4);
    M737_Bind6(&crate->disp, lbl_1_data_768, crate, 5);
    board = lbl_1_bss_0;
    fn_1_79DC(board, slot, home);
    fn_1_7A40(board, slot, kind);
    x = (crate->slot / 9 != 0 ? 750.0f : -750.0f) + ((crate->slot & 1) != 0 ? 120.00001f : -120.00001f);
    y = 40.0f + 100.0f * (0.1f * ((crate->slot % 9) / 2));
    crate->pos.x = x;
    crate->pos.y = y;
    crate->pos.z = -300.0f;
    fn_1_25F50(&crate->model, &crate->pos);
    crate->rot.x = 0.0f;
    crate->rot.y = 0.0f;
    crate->rot.z = 180.0f;
    fn_1_25FE0(&crate->model, &crate->rot);
    bubbles = fn_1_1802C(sizeof(M737_BUBBLES));
    if (bubbles) {
        bubbles = fn_1_2198(bubbles, &crate->home);
    }
    crate->bubbles = bubbles;
    crate->state = lbl_1_data_774;
    return crate;
}

/* Delete a crate. */
M737_CRATE *fn_1_11C7C(M737_CRATE *crate, s16 del)
{
    if (crate) {
        crate->listener.vtbl = lbl_1_data_7EC;
        fn_1_2358(crate->bubbles, 1);
        fn_1_21078(&crate->disp, -1);
        if (&crate->model && &crate->model) {
            fn_1_25DE8(&crate->model, -1);
        }
        fn_1_21D90(&crate->listener, 0);
        if (del > 0) {
            fn_1_1812C(crate);
        }
    }
    return crate;
}

/* The crate's update: run its state; not lit unless a player says so again. */
void fn_1_11D1C(M737_CRATE *crate)
{
    if (fn_1_17EE4(&crate->state)) {
        M737_CALLPTMF1(crate->state, crate);
    }
    crate->lit = 0;
}

/* Crate state: nothing. */
void fn_1_11D6C(M737_CRATE *crate)
{
}

/* Crate state: after its turn (by slot), rise up out of the wall, then swing round and come
 * forward to its place; the first one there sounds. */
void fn_1_11D70(M737_CRATE *crate)
{
    if (!lbl_1_bss_69) {
        lbl_1_bss_68 = 0;
        lbl_1_bss_69 = 1;
    }
    crate->time += 0.016666666666666666;
    if (crate->time >= 0.2f * ((17 - crate->slot) % 9)) {
        if (crate->rise == 0) {
            crate->pos.y += (200.0f - crate->pos.y) / 6.0f;
            if (crate->pos.y > 190.0f) {
                crate->pos.y = 200.0f;
                crate->rise++;
            }
        }
        else {
            HuVecF target = crate->home;
            HuVecF d;
            float dist;

            target.y += 200.0f;
            crate->rot.y += 0.1f * -crate->rot.y;
            crate->pos.x += 0.1f * (target.x - crate->pos.x);
            crate->pos.y += 0.1f * (target.y - crate->pos.y);
            crate->pos.z += 0.1f * (target.z - crate->pos.z);
            PSVECSubtract(&target, &crate->pos, &d);
            dist = PSVECMag(&d);
            if (dist < 1.0f) {
                crate->rot.y = 0.0f;
                if (!lbl_1_bss_68) {
                    fn_1_13F88(0x60E);
                    lbl_1_bss_68 = 1;
                }
                crate->state = lbl_1_data_780;
            }
        }
        fn_1_25F50(&crate->model, &crate->pos);
        fn_1_25FE0(&crate->model, &crate->rot);
    }
}

/* Crate state: turn upright and drop into its place, with a puff of dust. */
void fn_1_12074(M737_CRATE *crate)
{
    crate->rot.z += -6.0;
    if (crate->rot.z < 0.0f) {
        crate->rot.z = 0.0f;
    }
    crate->pos.y += -5.0;
    if (crate->pos.y < -5.0f) {
        crate->pos = crate->home;
        crate->pos.y = -5.0f;
        fn_1_1C8DC(2, 0, (s32)&crate->pos, 0.0f);
        fn_1_26980(&crate->model);
        fn_1_269B0(&crate->model);
        crate->state = lbl_1_data_78C;
    }
    fn_1_25F50(&crate->model, &crate->pos);
    fn_1_25FE0(&crate->model, &crate->rot);
}

/* Set whether a player holds the crate. */
void fn_1_121B8(M737_CRATE *crate, u8 value, s32 team)
{
    crate->gone = value;
}

/* Set whether a player is next to the crate. */
void fn_1_121C0(M737_CRATE *crate, u8 value, s32 team)
{
    crate->lit = value;
}

/* Crate state: nothing. */
void fn_1_121C8(M737_CRATE *crate)
{
}

/* Crate state: shrink away; then it is settled. */
void fn_1_121CC(M737_CRATE *crate)
{
    if (fn_1_12600(crate)) {
        crate->settled = 1;
        crate->state = lbl_1_data_798;
    }
}

/* Crate state: shrink away, then come back on the scoring team's side, arcing over to its
 * place with a trail of bubbles, and grow there. */
void fn_1_12248(M737_CRATE *crate)
{
    u8 arrived = 0;
    M737_BOARD *board = lbl_1_bss_0;
    s32 place;

    (void)board;
    switch (crate->step) {
        case 0:
            if (!fn_1_12600(crate)) {
                break;
            }
            place = crate->place + (crate->owner & 2);
            crate->home.x = lbl_1_rodata_524[place].x;
            crate->home.y = lbl_1_rodata_524[place].y;
            crate->home.z = lbl_1_rodata_524[place].z;
            crate->home.y = crate->pos.y;
            PSVECSubtract(&crate->home, &crate->pos, &crate->vel);
            crate->dist = PSVECMag(&crate->vel);
            PSVECScale(&crate->vel, &crate->vel, 0.033333335f);
            fn_1_2788(crate->bubbles, &crate->pos);
            crate->step++;
        case 1: {
            HuVecF p;
            HuVecF d;
            float dist;
            float f;

            crate->pos.x += crate->vel.x;
            crate->pos.z += crate->vel.z;
            p = crate->pos;
            p.y = crate->home.y;
            PSVECSubtract(&crate->home, &p, &d);
            dist = PSVECMag(&d);
            if (dist / crate->dist - 0.5f < 0.0f) {
                f = -(dist / crate->dist - 0.5f);
            }
            else {
                f = dist / crate->dist - 0.5f;
            }
            crate->pos.y = 200.0f - 100.0f * (2.0f * f);
            if (dist < 50.0f) {
                place = crate->place + (crate->owner & 2);
                crate->pos.x = lbl_1_rodata_524[place].x;
                crate->pos.y = lbl_1_rodata_524[place].y;
                crate->pos.z = lbl_1_rodata_524[place].z;
                arrived = 1;
            }
            fn_1_2704(crate->bubbles, &crate->pos);
            fn_1_25F50(&crate->model, &crate->pos);
            if (!arrived) {
                break;
            }
            fn_1_1C8DC(2, 2, (s32)&crate->pos, 0.0f);
            fn_1_25E30(&crate->model, 0x400000);
            fn_1_25E68(&crate->model, 1);
            crate->settled = 1;
            crate->step++;
        }
        case 2:
            if (fn_1_126DC(crate)) {
                fn_1_291C(crate->bubbles);
                crate->state = lbl_1_data_7A4;
                crate->step++;
            }
            break;
    }
}

/* Shrink the crate; whether it is gone (then hidden). */
u8 fn_1_12600(M737_CRATE *crate)
{
    u8 done = 0;
    HuVecF scale;

    crate->scale -= 0.041666668f;
    if (crate->scale < 0.1f) {
        crate->scale = 0.0f;
        fn_1_25E30(&crate->model, 1);
        done = 1;
    }
    scale.x = crate->scale;
    scale.y = 1.0f;
    scale.z = crate->scale;
    fn_1_260FC(&crate->model, &scale);
    return done;
}

/* Grow the crate; whether it is full size. */
u8 fn_1_126DC(M737_CRATE *crate)
{
    u8 done = 0;
    HuVecF scale;

    crate->scale += 0.041666668f;
    if (crate->scale > 1.0f) {
        crate->scale = 1.0f;
        done = 1;
    }
    scale.x = crate->scale;
    scale.y = 1.0f;
    scale.z = crate->scale;
    fn_1_260FC(&crate->model, &scale);
    return done;
}

void fn_1_127AC(M737_CRATE *crate)
{
    if (crate->match == 1) {
    }
}

/* The crate scores for a team: it goes off the board and flies to the team's side. */
void fn_1_127BC(M737_CRATE *crate, s32 owner)
{
    M737_BOARD *board;

    crate->match = 1;
    crate->scale = 1.0f;
    crate->owner = owner;
    board = lbl_1_bss_0;
    crate->place = fn_1_78D8(board, crate->owner / 2);
    fn_1_7A60(board, crate->slot, 0);
    fn_1_15214(2, 0x613, &crate->pos);
    crate->state = lbl_1_data_7B0;
}

/* Clear the crate away. */
void fn_1_128A8(M737_CRATE *crate)
{
    M737_BOARD *board;

    crate->scale = 1.0f;
    crate->carried = 1;
    board = lbl_1_bss_0;
    fn_1_7A60(board, crate->slot, 0);
    crate->state = lbl_1_data_7BC;
}

/* Hide the crate. */
void fn_1_1295C(M737_CRATE *crate)
{
    fn_1_25E30(&crate->model, 1);
}

/* Event 1 (start): the crates rise; the first sounds. */
void fn_1_1298C(M737_CRATE *crate, M737_EVMSG *msg)
{
    if (!lbl_1_bss_6B) {
        lbl_1_bss_6A = 0;
        lbl_1_bss_6B = 1;
    }
    if (!lbl_1_bss_6A) {
        fn_1_13F88(0x60D);
        lbl_1_bss_6A = 1;
    }
    crate->state = lbl_1_data_7C8;
}

/* Event 4 (new round): a crate still on the wall is free again. */
void fn_1_12A50(M737_CRATE *crate, M737_EVMSG *msg)
{
    if (crate->carried != 1) {
        crate->gone = 0;
        crate->lit = 0;
        crate->settled = 0;
        crate->match = 0;
        crate->state = lbl_1_data_7D4;
    }
}

/* Event 5 (stop). */
void fn_1_12AC0(M737_CRATE *crate, M737_EVMSG *msg)
{
    crate->gone = 0;
    crate->lit = 0;
    crate->state = lbl_1_data_7E0;
}

/* Register a member-function handler with a dispatcher (this file's copy for the crates). */
void fn_1_12B14(M737_EVDISPATCH *disp, M737_BOUND *bound, s32 key)
{
    M737_PTMFHANDLER *handler = fn_1_1802C(sizeof(M737_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_F4;
        handler->vtbl = lbl_1_data_7FC;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_211B8(disp, (M737_EVHANDLER *)handler, key);
}

M737_PTMFHANDLER *fn_1_12BC4(M737_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_7FC;
        if (handler) {
            handler->vtbl = lbl_1_data_F4;
        }
        if (del > 0) {
            fn_1_1812C(handler);
        }
    }
    return handler;
}

void fn_1_12C30(M737_PTMFHANDLER *handler, M737_EVMSG *msg)
{
    M737_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

#define M737_LESS(x, pred) ((x) < *(pred)->pivot)
#define M737_NOTGREATER(x, pred) (!(*(pred)->pivot < (x)))

/* The players in order of their groups (fn_1_12C7C, inlined). */
static inline void M737_GroupOrder(s32 *order, s32 num)
{
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < num; i++) {
        order[i] = i | (GwPlayerConf[i].grpNo << 16);
    }
    fn_1_13080(order, order + num);
    for (j = 0; j < num; j++) {
        order[j] &= 7;
    }
    for (k = 0; k < num; k++) { }
}

void fn_1_12C7C(s32 *order, s32 num)
{
    M737_GroupOrder(order, num);
}

/* The first player of each group. */
void fn_1_12D30(s32 *out)
{
    s32 order[4];
    s32 i;

    M737_GroupOrder(order, 4);
    for (i = 0; i < 2; i++) {
        out[i] = order[i];
    }
}

void fn_1_12E0C(s32 *out)
{
    s32 order[4];
    s32 i;

    M737_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

void fn_1_12EE8(s32 *out)
{
    s32 order[4];
    s32 i;

    M737_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

void fn_1_12FC4(s32 *order)
{
    M737_GroupOrder(order, 8);
}

/* The pivot predicate std::sort passes to its partition. */


void fn_1_13080(s32 *first, s32 *last)
{
    s32 num;
    s32 *a;
    s32 *b;
    s32 *c;
    s32 *mid;
    s32 tmp;
    M737_PIVOT pred;

    for (;;) {
        num = last - first;
        if (num <= 1) {
            return;
        }
        if (num <= 20) {
            fn_1_13AE8(first, last);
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
        fn_1_132E4(a, b, c);
        pred.pivot = c;
        mid = fn_1_133D4(first, c, &pred);
        if (mid == first) {
            tmp = *mid;
            *mid = *c;
            *c = tmp;
            mid++;
            pred.pivot = first;
            first = fn_1_13700(mid, last, &pred);
            continue;
        }
        if (mid - first < last - mid) {
            fn_1_13080(first, mid);
            first = mid;
        }
        else {
            fn_1_13080(mid, last);
            last = mid;
        }
    }
}

void fn_1_132E4(s32 *a, s32 *b, s32 *c)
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

s32 *fn_1_133D4(s32 *first, s32 *last, M737_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M737_LESS(*first, pred);
    last--;
    outLast = !M737_LESS(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M737_LESS(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M737_LESS(*first, pred)) {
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
        while (M737_LESS(*i, pred)) {
            i++;
        }
        while (!M737_LESS(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

s32 *fn_1_13700(s32 *first, s32 *last, M737_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M737_NOTGREATER(*first, pred);
    last--;
    outLast = !M737_NOTGREATER(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M737_NOTGREATER(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M737_NOTGREATER(*first, pred)) {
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
        while (M737_NOTGREATER(*i, pred)) {
            i++;
        }
        while (!M737_NOTGREATER(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

void fn_1_13AE8(s32 *first, s32 *last)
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

/* ==== Data ==== */

M737_PTMF lbl_1_data_0 = { 0, -1, fn_1_14A0 };
M737_PTMF lbl_1_data_C = { 0, -1, fn_1_140C };
M737_PTMF lbl_1_data_18 = { 0, -1, fn_1_14E4 };
M737_PTMF lbl_1_data_24 = { 0, -1, fn_1_78C };
M737_PTMF lbl_1_data_30 = { 0, -1, fn_1_86C };
M737_PTMF lbl_1_data_3C = { 0, -1, fn_1_790 };
M737_PTMF lbl_1_data_48 = { 0, -1, fn_1_BA4 };
M737_PTMF lbl_1_data_54 = { 0, -1, fn_1_86C };
M737_PTMF lbl_1_data_60 = { 0, -1, fn_1_790 };
M737_PTMF lbl_1_data_6C = { 0, -1, fn_1_86C };
M737_PTMF lbl_1_data_78 = { 0, -1, fn_1_790 };
M737_PTMF lbl_1_data_84 = { 0, -1, fn_1_86C };
M737_PTMF lbl_1_data_90 = { 0, -1, fn_1_78C };
M737_PTMF lbl_1_data_9C = { 0, -1, fn_1_78C };
void *lbl_1_data_A8[5] = { NULL, NULL, fn_1_66C, fn_1_6F0, fn_1_C70 };
void *lbl_1_data_BC[5] = { NULL, NULL, fn_1_1528, fn_1_11C, fn_1_1604 };
void *lbl_1_data_D0[5] = { NULL, NULL, fn_1_15A0, NULL, fn_1_1604 };
void *lbl_1_data_E4[4] = { NULL, NULL, fn_1_1710, fn_1_177C };
void *lbl_1_data_F4[5] = { NULL, NULL, fn_1_16B8, NULL, NULL };
u32 lbl_1_data_108 = 0x00000000;
float lbl_1_data_10C = 980.665f;
void *lbl_1_data_110[4] = { NULL, NULL, fn_1_37AC, fn_1_381C };
void *lbl_1_data_120[4] = { NULL, NULL, fn_1_2C74, fn_1_2CE4 };
void *lbl_1_data_130[4] = { NULL, NULL, fn_1_1F2C, fn_1_1F9C };
void *lbl_1_data_140[9] = { NULL, NULL, fn_1_1A50, fn_1_1BC4, NULL, NULL, fn_1_3C94, fn_1_3C8C, fn_1_1BC8 };
void *lbl_1_data_164[8] = { NULL, NULL, fn_1_3C9C, NULL, NULL, NULL, fn_1_3C84, NULL };
char lbl_1_data_184[] = "vector length error\n";
u8 lbl_1_data_199[31] = { 0x4D, 0x65, 0x6D, 0x6F, 0x72, 0x79, 0x20, 0x61, 0x6C, 0x6C, 0x6F, 0x63, 0x61, 0x74, 0x69, 0x6F, 0x6E, 0x20, 0x66, 0x61, 0x69, 0x6C, 0x75, 0x72, 0x65, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
void *lbl_1_data_1B8[4] = { NULL, NULL, fn_1_4028, fn_1_504C };
char lbl_1_data_1C8[] = "vector::insert length error\n";
u8 lbl_1_data_1E5[27] = { 0x4D, 0x65, 0x6D, 0x6F, 0x72, 0x79, 0x20, 0x61, 0x6C, 0x6C, 0x6F, 0x63, 0x61, 0x74, 0x69, 0x6F, 0x6E, 0x20, 0x66, 0x61, 0x69, 0x6C, 0x75, 0x72, 0x65, 0x00, 0x00 };
void *lbl_1_data_200[12] = { NULL, NULL, fn_1_5A74, fn_1_5B40, fn_1_5BF0, fn_1_618C, NULL, NULL, fn_1_62C4, fn_1_62BC, fn_1_5C2C, NULL };
M737_PTMF lbl_1_data_230 = { 0, -1, fn_1_71B0 };
M737_PTMF lbl_1_data_23C = { 0, -1, fn_1_728C };
M737_PTMF lbl_1_data_248 = { 0, -1, fn_1_7368 };
M737_PTMF lbl_1_data_254 = { 0, -1, fn_1_7444 };
M737_PTMF lbl_1_data_260 = { 0, -1, fn_1_6984 };
M737_PTMF lbl_1_data_26C = { 0, -1, fn_1_6984 };
M737_PTMF lbl_1_data_278 = { 0, -1, fn_1_6984 };
M737_PTMF lbl_1_data_284 = { 0, -1, fn_1_6990 };
M737_PTMF lbl_1_data_290 = { 0, -1, fn_1_6A9C };
M737_PTMF lbl_1_data_29C = { 0, -1, fn_1_6990 };
M737_PTMF lbl_1_data_2A8 = { 0, -1, fn_1_6A9C };
M737_PTMF lbl_1_data_2B4 = { 0, -1, fn_1_6990 };
M737_PTMF lbl_1_data_2C0 = { 0, -1, fn_1_6984 };
M737_PTMF lbl_1_data_2CC = { 0, -1, fn_1_70A0 };
M737_PTMF lbl_1_data_2D8 = { 0, -1, fn_1_6984 };
M737_PTMF lbl_1_data_2E4 = { 0, -1, fn_1_6984 };
M737_PTMF lbl_1_data_2F0 = { 0, -1, fn_1_6984 };
void *lbl_1_data_2FC[4] = { NULL, NULL, fn_1_68B4, fn_1_693C };
void *lbl_1_data_30C[5] = { NULL, NULL, fn_1_75D8, fn_1_7644, NULL };
u32 lbl_1_data_320[6] = { 0x00000001, 0x00000000, 0x00000003, 0x00000002, 0x00000005, 0x00000004 };
void *lbl_1_data_338[4] = { NULL, NULL, fn_1_77F4, fn_1_7874 };
M737_PTMF lbl_1_data_348 = { 0, -1, fn_1_825C };
M737_PTMF lbl_1_data_354 = { 0, -1, fn_1_8224 };
M737_PTMF lbl_1_data_360 = { 0, -1, fn_1_8228 };
void *lbl_1_data_36C[4] = { NULL, NULL, fn_1_8544, fn_1_81D0 };
void *lbl_1_data_37C[5] = { NULL, NULL, fn_1_8688, fn_1_86F4, NULL };
float lbl_1_data_390 = 980.665f;
M737_PTMF lbl_1_data_394 = { 0, -1, fn_1_AD3C };
M737_PTMF lbl_1_data_3A0 = { 0, -1, fn_1_AF30 };
M737_PTMF lbl_1_data_3AC = { 0, -1, fn_1_B0EC };
M737_PTMF lbl_1_data_3B8 = { 0, -1, fn_1_B350 };
M737_PTMF lbl_1_data_3C4 = { 0, -1, fn_1_B5E4 };
M737_PTMF lbl_1_data_3D0 = { 0, -1, fn_1_B7D0 };
M737_PTMF lbl_1_data_3DC = { 0, -1, fn_1_BB98 };
M737_PTMF lbl_1_data_3E8 = { 0, -1, fn_1_99B4 };
M737_PTMF lbl_1_data_3F4 = { 0, -1, fn_1_99C0 };
M737_PTMF lbl_1_data_400 = { 0, -1, fn_1_99C4 };
M737_PTMF lbl_1_data_40C = { 0, -1, fn_1_9BD4 };
M737_PTMF lbl_1_data_418 = { 0, -1, fn_1_9BE0 };
M737_PTMF lbl_1_data_424 = { 0, -1, fn_1_AB00 };
M737_PTMF lbl_1_data_430 = { 0, -1, fn_1_A814 };
M737_PTMF lbl_1_data_43C = { 0, -1, fn_1_9E08 };
M737_PTMF lbl_1_data_448 = { 0, -1, fn_1_A054 };
u32 lbl_1_data_454[27] = { 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000 };
void *lbl_1_data_4C0[4] = { NULL, NULL, fn_1_9088, fn_1_93CC };
char lbl_1_data_4D0[] = "vector::at index out of range";
char lbl_1_data_4EE[] = "vector::insert length error\n";
u8 lbl_1_data_50B[29] = { 0x4D, 0x65, 0x6D, 0x6F, 0x72, 0x79, 0x20, 0x61, 0x6C, 0x6C, 0x6F, 0x63, 0x61, 0x74, 0x69, 0x6F, 0x6E, 0x20, 0x66, 0x61, 0x69, 0x6C, 0x75, 0x72, 0x65, 0x00, 0x00, 0x00, 0x00 };
void *lbl_1_data_528[4] = { NULL, NULL, fn_1_C328, fn_1_C4C0 };
M737_PTMF lbl_1_data_538 = { 0, -1, fn_1_F204 };
M737_PTMF lbl_1_data_544 = { 0, -1, fn_1_F438 };
M737_PTMF lbl_1_data_550 = { 0, -1, fn_1_F6D8 };
M737_PTMF lbl_1_data_55C = { 0, -1, fn_1_F938 };
M737_PTMF lbl_1_data_568 = { 0, -1, fn_1_CC3C };
M737_PTMF lbl_1_data_574 = { 0, -1, fn_1_EE90 };
M737_PTMF lbl_1_data_580 = { 0, -1, fn_1_CF40 };
M737_PTMF lbl_1_data_58C = { 0, -1, fn_1_CC40 };
M737_PTMF lbl_1_data_598 = { 0, -1, fn_1_E8EC };
M737_PTMF lbl_1_data_5A4 = { 0, -1, fn_1_EBE4 };
M737_PTMF lbl_1_data_5B0 = { 0, -1, fn_1_E2A8 };
M737_PTMF lbl_1_data_5BC = { 0, -1, fn_1_EE94 };
M737_PTMF lbl_1_data_5C8 = { 0, -1, fn_1_E508 };
M737_PTMF lbl_1_data_5D4 = { 0, -1, fn_1_D6B0 };
M737_PTMF lbl_1_data_5E0 = { 0, -1, fn_1_D328 };
M737_PTMF lbl_1_data_5EC = { 0, -1, fn_1_DAB0 };
M737_PTMF lbl_1_data_5F8[12];
u32 lbl_1_data_688[2] = { 0x00000611, 0x00000612 };
void *lbl_1_data_690[4] = { NULL, NULL, fn_1_C924, fn_1_CBF4 };
void *lbl_1_data_6A0[4] = { NULL, NULL, fn_1_FB2C, fn_1_FB98 };
M737_PTMF lbl_1_data_6B0 = { 0, -1, fn_1_10C24 };
M737_PTMF lbl_1_data_6BC = { 0, -1, fn_1_10D88 };
M737_PTMF lbl_1_data_6C8 = { 0, -1, fn_1_10C24 };
M737_PTMF lbl_1_data_6D4 = { 0, -1, fn_1_10C24 };
M737_PTMF lbl_1_data_6E0 = { 0, -1, fn_1_10C24 };
M737_PTMF lbl_1_data_6EC = { 0, -1, fn_1_11038 };
M737_PTMF lbl_1_data_6F8 = { 0, -1, fn_1_11124 };
void *lbl_1_data_704[19] = { NULL, NULL, fn_1_10634, fn_1_10BDC, (void *)0x76656374, (void *)0x6F723A3A, (void *)0x696E7365, (void *)0x7274206C, (void *)0x656E6774, (void *)0x68206572, (void *)0x726F720A, (void *)0x004D656D, (void *)0x6F727920, (void *)0x616C6C6F, (void *)0x63617469, (void *)0x6F6E2066, (void *)0x61696C75, (void *)0x72650000, NULL };
M737_PTMF lbl_1_data_750 = { 0, -1, fn_1_1298C };
M737_PTMF lbl_1_data_75C = { 0, -1, fn_1_12A50 };
M737_PTMF lbl_1_data_768 = { 0, -1, fn_1_12AC0 };
M737_PTMF lbl_1_data_774 = { 0, -1, fn_1_11D6C };
M737_PTMF lbl_1_data_780 = { 0, -1, fn_1_12074 };
M737_PTMF lbl_1_data_78C = { 0, -1, fn_1_11D6C };
M737_PTMF lbl_1_data_798 = { 0, -1, fn_1_11D6C };
M737_PTMF lbl_1_data_7A4 = { 0, -1, fn_1_11D6C };
M737_PTMF lbl_1_data_7B0 = { 0, -1, fn_1_12248 };
M737_PTMF lbl_1_data_7BC = { 0, -1, fn_1_121CC };
M737_PTMF lbl_1_data_7C8 = { 0, -1, fn_1_11D70 };
M737_PTMF lbl_1_data_7D4 = { 0, -1, fn_1_11D6C };
M737_PTMF lbl_1_data_7E0 = { 0, -1, fn_1_121C8 };
void *lbl_1_data_7EC[4] = { NULL, NULL, fn_1_11C7C, fn_1_11D1C };
void *lbl_1_data_7FC[5] = { NULL, NULL, fn_1_12BC4, fn_1_12C30, NULL };
