#include "REL/m716DLL.h"
#include "REL/m716DLL_vec.h"
#include "game/mic.h"
#include "game/mg/score.h"

/* m716: an engine REL (see lib.c). The game code below is the minigame itself, three files
 * split at the .ctors static inits (23A0, 3BA4, CF20) kept in one C file. Written from the
 * asm, with helpers ported from m782, m701, m702 and m756 where the code is the same. */

static inline void *M716_VecData(M716_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M716_VecFree(M716_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_114BC(data);
}

#define M716_CALLPTMF(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M716_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M716_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))
#define M716_SETSTATE(obj, lbl)      \
    {                                \
        M716_PTMF next = lbl;        \
        (obj)->state = next;         \
    }

/* ---- types ---- */

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M716_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M716_PTMF;

/* A handler that calls a member function on an object (registered with an event dispatcher). */
typedef struct M716_PTMFHANDLER_s {
    void **vtbl; /* 0x00 */
    M716_PTMF ptmf; /* 0x04 */
    void *obj; /* 0x10 */
} M716_PTMFHANDLER;

typedef struct M716_BOUND_s {
    M716_PTMF ptmf;
    void *obj;
} M716_BOUND;

/* What a controller reads each frame. */
typedef struct M716_INPUT_s {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float mag; /* 0x08 */
    u32 btn; /* 0x0C: buttons pressed this frame */
} M716_INPUT;

struct M716_GPLAYER_s;

/* A controller: fills input each frame (vtbl[3]). */
typedef struct M716_CTRL_s {
    void **vtbl; /* 0x00 */
    M716_INPUT input; /* 0x04 */
    u8 pad14[8];
    struct M716_GPLAYER_s *player; /* 0x1C */
} M716_CTRL;

/* The computer's controller: waits for its turn, then stops near a target count. */
typedef struct M716_COMCTRL_s {
    M716_CTRL base; /* 0x00 */
    s32 comDif; /* 0x20 */
    s32 goal; /* 0x24 */
    s32 target; /* 0x28 */
    s32 timer; /* 0x2C */
    M716_PTMF state; /* 0x30 */
    M716_EVDISPATCH disp; /* 0x3C */
} M716_COMCTRL;

/* game.cpp: owns the sprites and models the objects load. */
typedef struct M716_FACTORY_s {
    M716_EVRECV base; /* 0x00 */
    M716_MODEL *bg0; /* 0x04 */
    M716_MODEL *bg1; /* 0x08 */
    M716_VECTOR anims; /* 0x0C: vector<ANIMDATA *> */
    M716_VECTOR models; /* 0x18: vector<M716_MODEL *> */
    u32 pad24;
} M716_FACTORY;

typedef struct M716_WORLD_s {
    u32 events; /* 0x00: owns the event broadcaster */
    M716_GOBJMAN man; /* 0x04 */
    M716_FACTORY factory; /* 0x34 */
} M716_WORLD;

struct M716_GTIMER_s;

/* The minigame: a core with a thread that runs its script. */
typedef struct M716_GAME_s {
    M716_MGCORE core; /* 0x000 */
    M716_THREAD thread; /* 0x030 */
    u8 won; /* 0x368 */
    u8 pad369[3];
    s32 stream; /* 0x36C */
    struct M716_GTIMER_s *timer; /* 0x370 */
    M716_WORLD *world; /* 0x374 */
    M716_EVDISPATCH disp; /* 0x378 */
} M716_GAME;

/* ---- game types ---- */

typedef struct M716_SCORES_s M716_SCORES;

typedef struct M716_COUNTER_s M716_COUNTER;

typedef struct M716_GPLAYER_s {
    M716_LISTENER listener; /* 0x00 */
    M716_PLAYER player; /* 0x10 */
    s32 no; /* 0x28 */
    s32 model; /* 0x2C */
    s32 charNo; /* 0x30 */
    s32 motion; /* 0x34 */
    HuVecF pos; /* 0x38 */
    HuVecF vel; /* 0x44 */
    float rotY; /* 0x50 */
    s32 count; /* 0x54 */
    u8 flag58; /* 0x58 */
    u8 pad59[3];
    s32 val5C; /* 0x5C */
    u8 flag60; /* 0x60 */
    u8 com; /* 0x61 */
    u8 pad62[2];
    M716_CTRL *ctrl; /* 0x64 */
    M716_EVDISPATCH disp; /* 0x68 */
    M716_PTMF state; /* 0x70 */
} M716_GPLAYER;

typedef struct M716_ROSTER_s {
    M716_LISTENER listener; /* 0x00 */
    M716_VECTOR players; /* 0x10: vector<M716_GPLAYER *> */
    HuVecF pos[4]; /* 0x1C */
    float rotY[4]; /* 0x4C */
    u8 flag58[4]; /* 0x5C */
    s32 val5C[4]; /* 0x60 */
    u8 com[4]; /* 0x70 */
    s32 pad[4]; /* 0x74 */
} M716_ROSTER;

typedef struct M716_HOST_s {
    M716_MOTMODEL mm; /* 0x00 */
    M716_LISTENER listener; /* 0x10 */
    HuVecF pos; /* 0x20 */
    float rotY; /* 0x2C */
    u32 motion; /* 0x30 */
    u8 busy; /* 0x34 */
    u8 pad35[3];
    void **vtbl; /* 0x38 */
} M716_HOST;

typedef struct M716_FAN_s {
    M716_MOTMODEL mm; /* 0x00 */
    HuVecF pos; /* 0x10 */
    float rotY; /* 0x1C */
    u32 motion; /* 0x20 */
    s16 light; /* 0x24 */
    u8 pad26[2];
} M716_FAN;

typedef struct M716_CROWD_s {
    M716_LISTENER listener; /* 0x00 */
    M716_FAN *fans[13]; /* 0x10 */
} M716_CROWD;

typedef struct M716_FANPOS_s {
    HuVecF pos[13];
} M716_FANPOS;

typedef struct M716_STAGECAM_s {
    M716_CAMERA cam; /* 0x00 */
    HuVecF basePos; /* 0x24 */
    HuVecF baseTarget; /* 0x30 */
    u8 pad3C[0x10];
    u8 moved; /* 0x4C */
    u8 pad4D[0x53];
} M716_STAGECAM;

typedef struct M716_STAGE_s {
    M716_LISTENER listener; /* 0x00 */
    M716_MODEL model; /* 0x10 */
    u8 pad12[2];
    M716_STAGECAM sc; /* 0x14 */
    M716_DEBUGCAM dbg; /* 0xB4 */
    M716_PTMF state; /* 0xDC */
} M716_STAGE;

typedef struct M716_MICREQ_s {
    s32 mode; /* 0x00 */
    s32 kind; /* 0x04 */
    s16 pads; /* 0x08: pad bits of the players who may answer */
    s32 time; /* 0x0C */
    s32 value; /* 0x10 */
    char *word; /* 0x14 */
} M716_MICREQ;

struct M716_SCORES_s {
    M716_LISTENER listener; /* 0x00 */
    s32 turn; /* 0x10 */
    u8 over; /* 0x14: the counter ran past the limit */
    u8 pad15[3];
    struct M716_MIC_s *mic; /* 0x18 */
    s32 timer; /* 0x1C */
    u8 done; /* 0x20 */
    u8 pad21[3];
    s32 step; /* 0x24 */
    s32 target[4]; /* 0x28 */
    s32 unk38; /* 0x38 */
    s32 limit; /* 0x3C */
    u8 shown; /* 0x40 */
    u8 pad41[3];
    char *names[4]; /* 0x44 */
    M716_HOST *host; /* 0x54 */
    M716_CROWD *crowd; /* 0x58 */
    struct M716_BOARD_s *board; /* 0x5C */
    u8 win[4]; /* 0x60 */
    M716_PTMF state; /* 0x64 */
    M716_EVDISPATCH disp0; /* 0x70 */
    M716_EVDISPATCH disp1; /* 0x78 */
};

typedef struct M716_PANEL_s {
    M716_LISTENER listener; /* 0x00 */
    M716_MODEL model; /* 0x10 */
    u8 pad12[6];
    HuVecF pos; /* 0x18 */
    s32 speed; /* 0x24 */
    s32 frame; /* 0x28 */
    u8 asking; /* 0x2C */
    u8 pad2D[3];
    M716_EVDISPATCH disp0; /* 0x30 */
    M716_EVDISPATCH disp1; /* 0x38 */
    M716_PTMF state; /* 0x40 */
    M716_VECTOR contexts; /* 0x4C: vector<HUMC_CONTEXTID> */
} M716_PANEL;

typedef struct M716_PATH20_s {
    char str[20];
} M716_PATH20;

typedef struct M716_PATH21_s {
    char str[21];
} M716_PATH21;

typedef struct M716_MICRESP_s {
    s16 error; /* 0x00 */
    u8 pad2[2];
    s16 valid; /* 0x04 */
    u8 pad6[2];
    s16 *word; /* 0x08 */
} M716_MICRESP;

typedef struct M716_DISPLAY_s {
    M716_LISTENER listener; /* 0x00 */
    s32 count; /* 0x10: frames */
    s32 from; /* 0x14 */
    s32 to; /* 0x18 */
    u8 running; /* 0x1C */
    u8 pad1D;
    s16 anims[10]; /* 0x1E */
    u8 pad32[2];
} M716_DISPLAY;

typedef struct M716_TAG_s {
    M716_LISTENER listener; /* 0x00 */
    s16 anims[6]; /* 0x10 */
    M716_MODEL *model; /* 0x1C */
} M716_TAG;

struct M716_COUNTER_s {
    M716_LISTENER listener; /* 0x00 */
    s32 start; /* 0x10 */
    s32 target; /* 0x14 */
    s32 limit; /* 0x18 */
    M716_DISPLAY *display; /* 0x1C */
    M716_TAG *tags[4]; /* 0x20 */
    M716_MODEL *board; /* 0x30 */
    u8 shown[4]; /* 0x34 */
    u8 stopped; /* 0x38 */
    u8 pad39[3];
    s32 se; /* 0x3C */
    M716_EVDISPATCH disp0; /* 0x40 */
    M716_EVDISPATCH disp1; /* 0x48 */
    M716_PTMF state; /* 0x50 */
};

typedef struct M716_TAGPOS_s {
    HuVecF pos[4];
} M716_TAGPOS;

typedef struct M716_CURTAIN_s {
    M716_LISTENER listener; /* 0x00 */
    s16 stage; /* 0x10: background 0 */
    s16 lights; /* 0x12: background 1 */
    u8 closing; /* 0x14 */
    u8 closed; /* 0x15 */
    u8 lit; /* 0x16 */
    u8 pad17;
    s32 seClose; /* 0x18 */
    u8 sePlayed; /* 0x1C */
    u8 pad1D[3];
    s32 seOpen; /* 0x20 */
    M716_PTMF state; /* 0x24 */
    M716_EVDISPATCH disp; /* 0x30 */
} M716_CURTAIN;

typedef struct M716_PAPER_s {
    M716_LISTENER listener; /* 0x00 */
    M716_MODEL model; /* 0x10 */
    u8 pad12[2];
    HuVecF pos; /* 0x14 */
    HuVecF rot; /* 0x20 */
    HuVecF dir; /* 0x2C */
    HuVecF spin; /* 0x38 */
    u8 falling; /* 0x44 */
    u8 pad45[3];
    float speed; /* 0x48 */
} M716_PAPER;

struct M716_BOARD_s {
    M716_PAPER *papers[80];
};

typedef struct M716_BOARD_s M716_CONFETTI;

typedef struct M716_PAPERDATA_s {
    u32 dataNum[5];
} M716_PAPERDATA;

typedef struct M716_WINSIZE_s {
    s32 kind; /* 0x00 */
    s32 unk4; /* 0x04 */
    float x; /* 0x08 */
    float y; /* 0x0C */
    float z; /* 0x10 */
} M716_WINSIZE;

struct M716_MIC_s {
    s16 id; /* 0x00 */
    u8 pad2[2];
    s32 timer; /* 0x04 */
    u8 open; /* 0x08 */
    u8 pad9[3];
    s32 mode; /* 0x0C: 0 opens and closes, 1 opens only, 2 closes only */
    s32 wait; /* 0x10: 0 until read or timeout, 1 timeout, 2 until told */
    u8 done; /* 0x14 */
    u8 pad15[3];
    M716_WINSIZE size0; /* 0x18 */
    M716_WINSIZE size1; /* 0x2C */
    float y; /* 0x40 */
    M716_VECTOR words; /* 0x44: vector<u32> of message numbers */
    M716_PTMF state; /* 0x50 */
};

typedef struct M716_MIC_s M716_MESWIN;

typedef struct M716_COMKEYS_s {
    s32 key[4];
} M716_COMKEYS;

typedef struct M716_PLAYERMOTS_s {
    u32 dataNum[8];
} M716_PLAYERMOTS;

struct M716_GTIMER_s {
    M716_MODEL *model; /* 0x00 */
};

/* ---- prototypes ---- */
M716_CTRL *fn_1_0(M716_CTRL *ctrl, struct M716_GPLAYER_s *player);
M716_CTRL *fn_1_14(M716_CTRL *ctrl, s16 del);
void fn_1_6C(M716_CTRL *ctrl);
M716_CTRL *fn_1_E4(M716_CTRL *ctrl, struct M716_GPLAYER_s *player);
M716_CTRL *fn_1_104(M716_CTRL *ctrl, s16 del);
void fn_1_170(M716_CTRL *ctrl, M716_INPUT *input);
M716_COMCTRL *fn_1_3F0(M716_COMCTRL *ctrl, struct M716_GPLAYER_s *player, s32 comDif);
M716_COMCTRL *fn_1_654(M716_COMCTRL *ctrl, s16 del);
void fn_1_6CC(M716_COMCTRL *ctrl, M716_INPUT *input);
void fn_1_71C(M716_COMCTRL *ctrl, M716_INPUT *input);
void fn_1_720(M716_COMCTRL *ctrl, M716_INPUT *input);
void fn_1_7CC(M716_COMCTRL *ctrl, M716_INPUT *input);
void fn_1_894(M716_COMCTRL *ctrl, M716_EVMSG *msg);
void fn_1_91C(M716_COMCTRL *ctrl, M716_EVMSG *msg);
void fn_1_A78(M716_COMCTRL *ctrl, M716_EVMSG *msg);
void fn_1_ABC(M716_EVDISPATCH *disp, M716_BOUND *bound, s32 key);
M716_EVRECV *fn_1_B6C(M716_EVRECV *recv, s16 del);
M716_PTMFHANDLER *fn_1_BC4(M716_PTMFHANDLER *handler, s16 del);
void fn_1_C30(M716_PTMFHANDLER *handler, M716_EVMSG *msg);
M716_FACTORY *fn_1_C7C(M716_FACTORY *factory);
M716_VECTOR *fn_1_D64(M716_VECTOR *vec, s16 del);
M716_VECTOR *fn_1_DF8(M716_VECTOR *vec, s16 del);
M716_VECTOR *fn_1_E84(M716_VECTOR *vec, s16 del);
M716_VECTOR *fn_1_F18(M716_VECTOR *vec, s16 del);
M716_FACTORY *fn_1_FA4(M716_FACTORY *factory, s16 del);
void fn_1_1130(M716_FACTORY *factory);
void fn_1_13A4(M716_FACTORY *factory);
void fn_1_1408(M716_FACTORY *factory);
void fn_1_140C(M716_FACTORY *factory);
void fn_1_1410(M716_FACTORY *factory);
void fn_1_1414(M716_FACTORY *factory, M716_EVMSG *msg);
void fn_1_148C(M716_FACTORY *factory, M716_EVMSG *msg);
void fn_1_1490(M716_FACTORY *factory, M716_EVMSG *msg);
M716_VECTOR *fn_1_1494(M716_VECTOR *vec, s16 del);
void *fn_1_18D0(void *obj, s16 del);
void fn_1_192C(M716_VECTOR *vec);
M716_GAME *fn_1_19C8(M716_GAME *game);
M716_GAME *fn_1_1BC4(M716_GAME *game, s16 del);
void fn_1_1CB4(M716_GAME *game);
void fn_1_1DDC(M716_GAME *game);
void fn_1_1E18(M716_GAME *game);
u8 fn_1_2098(M716_GAME *game);
void fn_1_20E8(M716_GAME *game);
void fn_1_20EC(M716_GAME *game, M716_EVMSG *msg);
void fn_1_2120(M716_GAME *game, M716_EVMSG *msg);
M716_WORLD **fn_1_2154(M716_WORLD **owner, s16 del);
struct M716_GTIMER_s **fn_1_21E0(struct M716_GTIMER_s **owner, s16 del);
void fn_1_2238(M716_EVDISPATCH *disp, M716_BOUND *bound, s32 key);
M716_PTMFHANDLER *fn_1_22E8(M716_PTMFHANDLER *handler, s16 del);
void fn_1_2354(M716_PTMFHANDLER *handler, M716_EVMSG *msg);
void fn_1_23A0(void);
void fn_1_243C(M716_THREAD *thread);
M716_GAME *fn_1_2444(M716_THREAD *thread, s16 del);
M716_ROSTER *fn_1_244C(M716_ROSTER *roster);
M716_VECTOR *fn_1_24EC(M716_VECTOR *vec, s16 del);
M716_VECTOR *fn_1_2580(M716_VECTOR *vec, s16 del);
M716_ROSTER *fn_1_260C(M716_ROSTER *roster, s16 del);
void fn_1_26E8(M716_ROSTER *roster);
M716_VECTOR *fn_1_284C(M716_VECTOR *vec, s16 del);
M716_VECTOR *fn_1_28E0(M716_VECTOR *vec, s16 del);
void fn_1_296C(M716_ROSTER *roster);
void fn_1_2994(M716_ROSTER *roster);
void *fn_1_2AB4(void *obj, s16 del);
M716_HOST *fn_1_2B10(M716_HOST *host, u32 dataNum);
M716_HOST *fn_1_2C90(M716_HOST *host, s16 del);
void fn_1_2D10(M716_HOST *host);
void fn_1_2D98(M716_HOST *host, u32 motion, u8 loop, float shift);
void fn_1_2E2C(M716_HOST *host);
void fn_1_2E88(M716_HOST *host, u8 loop);
void fn_1_2F34(M716_HOST *host, u8 loop);
M716_FAN *fn_1_2FE0(M716_FAN *fan, u32 dataNum, HuVecF *pos);
M716_FAN *fn_1_3250(M716_FAN *fan, s16 del);
void fn_1_32C4(M716_FAN *fan, u32 motion, u8 loop, float start);
void fn_1_3354(M716_FAN *fan);
void fn_1_33E4(M716_FAN *fan);
M716_CROWD *fn_1_3474(M716_CROWD *crowd);
M716_CROWD *fn_1_3860(M716_CROWD *crowd, s16 del);
void fn_1_38DC(M716_CROWD *crowd);
void fn_1_38E0(M716_CROWD *crowd);
void fn_1_39AC(M716_CROWD *crowd);
M716_FAN **fn_1_3A78(M716_FAN **slot, s16 del);
void fn_1_3B08(M716_FAN **slot);
void fn_1_3B34(M716_FAN **slot, M716_FAN *fan);
void fn_1_3B3C(M716_LISTENER *listener);
M716_HOST *fn_1_3B44(M716_LISTENER *listener, s16 del);
void ObjectSetup(void);
void fn_1_3BA4(void);
M716_STAGE *fn_1_3C24(M716_STAGE *stage);
M716_MODEL *fn_1_3E04(M716_MODEL *model, s16 del);
void fn_1_3E64(M716_STAGE *stage);
void fn_1_3EAC(M716_STAGE *stage);
void fn_1_3EB0(M716_STAGE *stage);
HuVecF fn_1_3EE0(M716_STAGE *stage);
M716_STAGE *fn_1_3EFC(M716_STAGE *stage, s16 del);
void *fn_1_3F9C(void *obj, s16 del);
M716_SCORES *fn_1_3FF8(M716_SCORES *scores);
M716_VECTOR *fn_1_4674(M716_VECTOR *vec, s16 del);
M716_VECTOR *fn_1_4708(M716_VECTOR *vec, s16 del);
M716_SCORES *fn_1_4794(M716_SCORES *scores, s16 del);
void fn_1_48C4(M716_SCORES *scores);
void fn_1_4914(M716_SCORES *scores);
void fn_1_4918(M716_SCORES *scores);
void fn_1_5064(M716_SCORES *scores);
void fn_1_5068(M716_SCORES *scores);
void fn_1_506C(M716_SCORES *scores, M716_EVMSG *msg);
void fn_1_5264(M716_SCORES *scores, M716_EVMSG *msg);
void fn_1_54B4(M716_SCORES *scores, M716_EVMSG *msg);
void fn_1_5528(M716_SCORES *scores, M716_EVMSG *msg);
void fn_1_573C(M716_SCORES *scores, M716_EVMSG *msg);
void fn_1_57A8(M716_SCORES *scores);
s32 *fn_1_5820(M716_VECTOR *vec, u32 i);
M716_VECTOR *fn_1_5898(M716_VECTOR *vec, M716_VECTOR *src);
M716_PTMFHANDLER *fn_1_5914(M716_PTMFHANDLER *handler, s16 del);
void fn_1_5980(M716_VECTOR *vec, u32 *first, u32 *last, u8 *tag);
struct M716_BOARD_s **fn_1_5B1C(struct M716_BOARD_s **owner, s16 del);
M716_CROWD **fn_1_5B74(M716_CROWD **owner, s16 del);
M716_HOST **fn_1_5BF0(M716_HOST **owner, s16 del);
void *fn_1_5C6C(void *obj, s16 del);
void fn_1_5CC8(M716_EVDISPATCH *disp, M716_BOUND *bound, s32 key);
void fn_1_5D78(M716_PTMFHANDLER *handler, M716_EVMSG *msg);
M716_PANEL *fn_1_5DC4(M716_PANEL *panel);
M716_VECTOR *fn_1_62B4(M716_VECTOR *vec, s16 del);
M716_VECTOR *fn_1_6348(M716_VECTOR *vec, s16 del);
M716_PANEL *fn_1_63D4(M716_PANEL *panel, s16 del);
void fn_1_64EC(M716_MICRESP *resp);
void fn_1_659C(M716_MICRESP *resp);
void fn_1_665C(M716_PANEL *panel);
void fn_1_66A4(M716_PANEL *panel);
void fn_1_66A8(M716_PANEL *panel);
void fn_1_66AC(M716_PANEL *panel, M716_EVMSG *msg);
void fn_1_66D4(M716_PANEL *panel, M716_EVMSG *msg);
void fn_1_67E0(M716_PANEL *panel, s32 no);
void fn_1_68E4(M716_PANEL *panel, s32 charNo);
M716_VECTOR *fn_1_6AB4(M716_VECTOR *vec, s16 del);
M716_PTMFHANDLER *fn_1_6EE8(M716_PTMFHANDLER *handler, s16 del);
void *fn_1_6F54(void *obj, s16 del);
void fn_1_6FB0(M716_EVDISPATCH *disp, M716_BOUND *bound, s32 key);
void fn_1_7060(M716_PTMFHANDLER *handler, M716_EVMSG *msg);
ANIMDATA *fn_1_70AC(u32 dataNum);
M716_DISPLAY *fn_1_70F8(M716_DISPLAY *disp);
M716_DISPLAY *fn_1_7258(M716_DISPLAY *disp, s16 del);
void fn_1_72BC(M716_DISPLAY *disp, s32 *from, s32 *target, s32 *to);
void fn_1_73BC(M716_DISPLAY *disp);
void fn_1_73F4(M716_DISPLAY *disp);
void fn_1_749C(M716_DISPLAY *disp);
u8 fn_1_74A0(M716_DISPLAY *disp);
M716_TAG *fn_1_75F4(M716_TAG *tag, s32 no, s16 charNo, s16 modelId, HuVecF *pos);
M716_TAG *fn_1_7810(M716_TAG *tag, s16 del);
void fn_1_78B0(M716_TAG *tag);
void fn_1_78B4(M716_TAG *tag, s32 diff, u8 over);
void fn_1_7A38(M716_TAG *tag, s32 start, s32 end);
M716_COUNTER *fn_1_7AF0(M716_COUNTER *counter);
M716_COUNTER *fn_1_849C(M716_COUNTER *counter, s16 del);
void fn_1_85C0(M716_COUNTER *counter);
void fn_1_8754(M716_COUNTER *counter);
void fn_1_8758(M716_COUNTER *counter);
void fn_1_8820(M716_COUNTER *counter, s32 no);
void fn_1_8B1C(M716_COUNTER *counter, s32 no);
void fn_1_8BE4(M716_COUNTER *counter, M716_EVMSG *msg);
void fn_1_8BE8(M716_COUNTER *counter, M716_EVMSG *msg);
void fn_1_8BEC(M716_COUNTER *counter, M716_EVMSG *msg);
void fn_1_8C88(M716_COUNTER *counter, M716_EVMSG *msg);
void fn_1_8CF4(M716_COUNTER *counter, s32 start, s32 target, s32 limit);
void fn_1_8E94(M716_COUNTER *counter, s32 no, s32 target);
M716_MODEL **fn_1_91AC(M716_MODEL **slot, s16 del);
M716_TAG **fn_1_9228(M716_TAG **slot, s16 del);
void fn_1_92A4(M716_TAG **slot);
M716_DISPLAY **fn_1_92D0(M716_DISPLAY **slot, s16 del);
void fn_1_934C(M716_TAG **slot, M716_TAG *tag);
void *fn_1_9354(void *obj, s16 del);
void fn_1_93B0(M716_EVDISPATCH *disp, M716_BOUND *bound, s32 key);
void fn_1_9460(M716_PTMFHANDLER *handler, M716_EVMSG *msg);
M716_PTMFHANDLER *fn_1_94AC(M716_PTMFHANDLER *handler, s16 del);
M716_CURTAIN *fn_1_9518(M716_CURTAIN *curtain);
M716_CURTAIN *fn_1_96D8(M716_CURTAIN *curtain, s16 del);
void fn_1_9760(M716_CURTAIN *curtain);
void fn_1_9888(M716_CURTAIN *curtain);
void fn_1_988C(M716_CURTAIN *curtain);
void fn_1_9940(M716_CURTAIN *curtain);
void fn_1_99E0(M716_CURTAIN *curtain, M716_EVMSG *msg);
M716_PAPER *fn_1_9A3C(M716_PAPER *paper, u32 dataNum);
M716_PAPER *fn_1_9B80(M716_PAPER *paper, s16 del);
void fn_1_9C08(M716_PAPER *paper);
void fn_1_9DEC(M716_PAPER *paper);
M716_CONFETTI *fn_1_A114(M716_CONFETTI *confetti);
M716_CONFETTI *fn_1_A33C(M716_CONFETTI *confetti, s16 del);
void fn_1_A3A0(M716_CONFETTI *confetti);
void *fn_1_A700(void *obj, s16 del);
M716_PAPER **fn_1_A75C(M716_PAPER **slot, s16 del);
void fn_1_A7D8(M716_PAPER **slot);
void fn_1_A804(M716_PAPER **slot, M716_PAPER *paper);
void fn_1_A80C(M716_EVDISPATCH *disp, M716_BOUND *bound, s32 key);
M716_PTMFHANDLER *fn_1_A8BC(M716_PTMFHANDLER *handler, s16 del);
void fn_1_A928(M716_PTMFHANDLER *handler, M716_EVMSG *msg);
M716_MESWIN *fn_1_A974(M716_MESWIN *win, M716_VECTOR *words);
M716_MESWIN *fn_1_AB10(M716_MESWIN *win, s16 del);
void fn_1_ABC0(M716_MESWIN *win);
void fn_1_AC08(M716_MESWIN *win);
void fn_1_AC0C(void);
void fn_1_AC10(void);
void fn_1_AC14(void);
void fn_1_AC18(void);
void fn_1_AC1C(M716_MESWIN *win);
void fn_1_AD40(M716_MESWIN *win, M716_MICREQ *req);
void fn_1_AF3C(M716_MESWIN *win);
M716_VECTOR *fn_1_AFDC(M716_VECTOR *vec, M716_VECTOR *src);
void fn_1_B070(M716_VECTOR *vec, u32 *first, u32 *last);
M716_WINSIZE *fn_1_B1AC(M716_WINSIZE *size, float value, s32 kind);
void fn_1_B1F0(M716_WINSIZE *size, float a, float b, s32 kind);
M716_CTRL *fn_1_B224(M716_GPLAYER *gp, s32 no);
M716_GPLAYER *fn_1_B2F4(M716_GPLAYER *gp, s32 no);
M716_GPLAYER *fn_1_B7A4(M716_GPLAYER *gp, s16 del);
void fn_1_B85C(M716_GPLAYER *gp, u32 dataNum, u8 loop, float shift);
void fn_1_B8EC(M716_GPLAYER *gp);
void fn_1_B96C(M716_GPLAYER *gp);
void fn_1_B970(M716_GPLAYER *gp);
void fn_1_BB04(M716_GPLAYER *gp);
void fn_1_BC70(M716_GPLAYER *gp);
void fn_1_BD40(M716_GPLAYER *gp);
void fn_1_BE90(M716_GPLAYER *gp);
void fn_1_BF2C(M716_GPLAYER *gp);
void fn_1_C064(M716_GPLAYER *gp);
void fn_1_C14C(M716_GPLAYER *gp, M716_EVMSG *msg);
void fn_1_C1F8(M716_GPLAYER *gp, M716_EVMSG *msg);
void fn_1_C23C(M716_GPLAYER *gp, M716_EVMSG *msg);
void fn_1_C30C(M716_GPLAYER *gp);
void fn_1_C3C0(M716_GPLAYER *gp);
void fn_1_C474(M716_GPLAYER *gp);
void fn_1_C4F4(M716_GPLAYER *gp);
void fn_1_C574(M716_GPLAYER *gp);
void fn_1_C5CC(M716_GPLAYER *gp);
void fn_1_C610(M716_GPLAYER *gp);
struct M716_GTIMER_s *fn_1_C694(struct M716_GTIMER_s *path);
void fn_1_C774(struct M716_GTIMER_s *path, s16 del);
float fn_1_C810(struct M716_GTIMER_s *path);
u8 fn_1_C85C(struct M716_GTIMER_s *path, s32 no, HuVecF *pos, HuVecF *rot);
float fn_1_C93C(HuVecF *dir);
u8 fn_1_C994(float *angle, float *target, float *speed);
M716_CTRL **fn_1_CCE0(M716_CTRL **slot, s16 del);
void *fn_1_CD5C(void *obj, s16 del);
void fn_1_CDB8(M716_EVDISPATCH *disp, M716_BOUND *bound, s32 key);
M716_PTMFHANDLER *fn_1_CE68(M716_PTMFHANDLER *handler, s16 del);
void fn_1_CED4(M716_PTMFHANDLER *handler, M716_EVMSG *msg);
void fn_1_CF20(void);

/* ---- part 1: controllers, factory, game object (0-23A0) ---- */


M716_COUNTER *lbl_1_bss_0; /* the counter (7AF0) */
M716_SCORES *lbl_1_bss_4; /* the referee (3FF8) */
void *lbl_1_bss_8; /* the judge (9518) */
void *lbl_1_bss_C; /* the panel (5DC4) */
struct M716_GTIMER_s *lbl_1_bss_10; /* the entrance path (C694) */

extern void *lbl_1_data_6C[];
extern void *lbl_1_data_7C[];
extern void *lbl_1_data_8C[];
extern void *lbl_1_data_9C[];
extern void *lbl_1_data_AC[];
extern void *lbl_1_data_C0[];
extern M716_PTMF lbl_1_data_0;
extern M716_PTMF lbl_1_data_C;
extern M716_PTMF lbl_1_data_18;
extern M716_PTMF lbl_1_data_24;
extern M716_PTMF lbl_1_data_30;
extern M716_PTMF lbl_1_data_3C;
extern M716_PTMF lbl_1_data_48;
extern M716_PTMF lbl_1_data_54;
extern M716_PTMF lbl_1_data_60;

M716_CTRL *fn_1_0(M716_CTRL *ctrl, struct M716_GPLAYER_s *player)
{
    ctrl->vtbl = lbl_1_data_8C;
    ctrl->player = player;
    return ctrl;
}

M716_CTRL *fn_1_14(M716_CTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->vtbl = lbl_1_data_8C;
        if (del > 0) {
            fn_1_114BC(ctrl);
        }
    }
    return ctrl;
}

void fn_1_6C(M716_CTRL *ctrl)
{
    ctrl->input.x = 0.0f;
    ctrl->input.y = 0.0f;
    ctrl->input.btn = 0;
    ctrl->input.mag = 0.0f;
    ((void (*)(M716_CTRL *, M716_INPUT *))ctrl->vtbl[3])(ctrl, &ctrl->input);
}

M716_CTRL *fn_1_E4(M716_CTRL *ctrl, struct M716_GPLAYER_s *player)
{
    ctrl->vtbl = lbl_1_data_8C;
    ctrl->player = player;
    ctrl->vtbl = lbl_1_data_7C;
    return ctrl;
}

M716_CTRL *fn_1_104(M716_CTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->vtbl = lbl_1_data_7C;
        if (ctrl) {
            ctrl->vtbl = lbl_1_data_8C;
        }
        if (del > 0) {
            fn_1_114BC(ctrl);
        }
    }
    return ctrl;
}

/* The pad: the main stick and the buttons pressed this frame. */
void fn_1_170(M716_CTRL *ctrl, M716_INPUT *input)
{
    s32 pad = fn_1_23038((M716_PLAYER *)((u8 *)ctrl->player + 0x10));
    float x = HuPadStkXf[pad];
    float y = HuPadStkYf[pad];

    input->x = x;
    input->y = y;
    input->mag = sqrtf(x * x + y * y);
    input->btn = HuPadBtnDown[pad];
}

M716_COMCTRL *fn_1_3F0(M716_COMCTRL *ctrl, struct M716_GPLAYER_s *player, s32 comDif)
{
    M716_BOUND bound;

    ctrl->base.vtbl = lbl_1_data_8C;
    ctrl->base.player = player;
    ctrl->base.vtbl = lbl_1_data_6C;
    ctrl->comDif = comDif;
    ctrl->goal = 0;
    ctrl->target = 0;
    ctrl->timer = 0;
    fn_1_1AB40(&ctrl->disp, 1);
    bound.ptmf = lbl_1_data_0;
    bound.obj = ctrl;
    fn_1_ABC(&ctrl->disp, &bound, 0);
    bound.ptmf = lbl_1_data_C;
    bound.obj = ctrl;
    fn_1_ABC(&ctrl->disp, &bound, 1);
    bound.ptmf = lbl_1_data_18;
    bound.obj = ctrl;
    fn_1_ABC(&ctrl->disp, &bound, 2);
    M716_SETSTATE(ctrl, lbl_1_data_24);
    return ctrl;
}

M716_COMCTRL *fn_1_654(M716_COMCTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.vtbl = lbl_1_data_6C;
        fn_1_1ABD4(&ctrl->disp, -1);
        if (ctrl) {
            ctrl->base.vtbl = lbl_1_data_8C;
        }
        if (del > 0) {
            fn_1_114BC(ctrl);
        }
    }
    return ctrl;
}

void fn_1_6CC(M716_COMCTRL *ctrl, M716_INPUT *input)
{
    if (fn_1_11274(&ctrl->state)) {
        M716_CALLPTMF2(ctrl->state, ctrl, input);
    }
}

void fn_1_71C(M716_COMCTRL *ctrl, M716_INPUT *input) { }

void fn_1_57A8(M716_SCORES *scores);

/* Waiting: when the timer runs out, it is the computer's turn. */
void fn_1_720(M716_COMCTRL *ctrl, M716_INPUT *input)
{
    if (--ctrl->timer <= 0) {
        fn_1_57A8(lbl_1_bss_4);
        HuMCResponseGet();
        M716_SETSTATE(ctrl, lbl_1_data_30);
    }
}

/* Counting: stops once the counter reaches the target. */
void fn_1_7CC(M716_COMCTRL *ctrl, M716_INPUT *input)
{
    s32 count = *(s32 *)(*(u8 **)((u8 *)lbl_1_bss_0 + 0x1C) + 0x10);
    s32 one;

    if (count >= ctrl->target) {
        one = 1;
        fn_1_16438(1, 2, (s32)&one, 0.0f);
        HuMCResponseGet();
        M716_SETSTATE(ctrl, lbl_1_data_3C);
    }
}

/* Event 0: its turn starts in two seconds. */
void fn_1_894(M716_COMCTRL *ctrl, M716_EVMSG *msg)
{
    s32 no = **(s32 **)((u8 *)msg + 8);
    if (no == *(s32 *)((u8 *)ctrl->base.player + 0x28)) {
        M716_SETSTATE(ctrl, lbl_1_data_48);
        ctrl->timer = 120;
    }
}

const s32 lbl_1_rodata_38[4] = { 240, 210, 120, 60 };
const s32 lbl_1_rodata_48[4] = { 120, 90, 30, 6 };

/* Event 1: picks how close to its goal it stops. */
void fn_1_91C(M716_COMCTRL *ctrl, M716_EVMSG *msg)
{
    s32 no = **(s32 **)((u8 *)msg + 8);
    s32 range;

    if (no == *(s32 *)((u8 *)ctrl->base.player + 0x28)) {
        ctrl->goal = ((s32 *)((u8 *)lbl_1_bss_4 + 0x28))[no];
        range = lbl_1_rodata_38[ctrl->comDif];
        if (ctrl->goal <= 420 && range >= 210.0f) {
            range = 204;
        }
        do {
            ctrl->target = fn_1_23F78(range);
        } while (ctrl->target > lbl_1_rodata_48[ctrl->comDif]);
        ctrl->target *= -1;
        ctrl->target += ctrl->goal;
        M716_SETSTATE(ctrl, lbl_1_data_54);
    }
}

void fn_1_A78(M716_COMCTRL *ctrl, M716_EVMSG *msg)
{
    M716_SETSTATE(ctrl, lbl_1_data_60);
}

void fn_1_ABC(M716_EVDISPATCH *disp, M716_BOUND *bound, s32 key)
{
    M716_PTMFHANDLER *handler = fn_1_113BC(sizeof(M716_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_AC;
        handler->vtbl = lbl_1_data_9C;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1AD14(disp, (M716_EVHANDLER *)handler, key);
}

M716_EVRECV *fn_1_B6C(M716_EVRECV *recv, s16 del)
{
    if (recv) {
        recv->vtbl = lbl_1_data_AC;
        if (del > 0) {
            fn_1_114BC(recv);
        }
    }
    return recv;
}

M716_PTMFHANDLER *fn_1_BC4(M716_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_9C;
        if (handler) {
            handler->vtbl = lbl_1_data_AC;
        }
        if (del > 0) {
            fn_1_114BC(handler);
        }
    }
    return handler;
}

void fn_1_C30(M716_PTMFHANDLER *handler, M716_EVMSG *msg)
{
    M716_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

M716_FACTORY *lbl_1_bss_18;

M716_FACTORY *fn_1_C7C(M716_FACTORY *factory)
{
    M716_VECTOR *vec;
    s32 num;
    s32 i;

    lbl_1_bss_18 = factory;
    fn_1_162DC(&factory->base);
    factory->base.vtbl = lbl_1_data_C0;
    vec = &factory->anims;
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
    vec = &factory->models;
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
    num = factory->models.size;
    for (i = 0; i < num; i++) {
        fn_1_1F880(((M716_MODEL **)factory->models.data)[i], 1);
    }
    fn_1_163E4(&factory->base, 0);
    fn_1_163E4(&factory->base, 2);
    return factory;
}

M716_VECTOR *fn_1_D64(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_114BC(vec->data);
        }
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

M716_VECTOR *fn_1_DF8(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_114BC(vec->data);
        }
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

M716_VECTOR *fn_1_E84(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_114BC(vec->data);
        }
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

M716_VECTOR *fn_1_F18(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_114BC(vec->data);
        }
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

void fn_1_192C(M716_VECTOR *vec);

M716_FACTORY *fn_1_FA4(M716_FACTORY *factory, s16 del)
{
    void (*kill)(ANIMDATA *);
    ANIMDATA **it;
    ANIMDATA **end;

    if (factory) {
        factory->base.vtbl = lbl_1_data_C0;
        kill = HuSprAnimKill;
        end = (ANIMDATA **)factory->anims.data + factory->anims.size;
        for (it = (ANIMDATA **)factory->anims.data; it != end; it++) {
            kill(*it);
        }
        fn_1_192C(&factory->models);
        if (&factory->models && &factory->models && &factory->models && M716_VecData(&factory->models)) {
            M716_VecFree(&factory->models);
        }
        if (&factory->anims && &factory->anims && &factory->anims && M716_VecData(&factory->anims)) {
            M716_VecFree(&factory->anims);
        }
        fn_1_162F8(&factory->base, 0);
        if (factory) {
            lbl_1_bss_18 = NULL;
        }
        if (del > 0) {
            fn_1_114BC(factory);
        }
    }
    return factory;
}

const HuVecF lbl_1_rodata_68 = { 0.0f, 4500.0f, 2000.0f };
const HuVecF lbl_1_rodata_74 = { 0.0f, 0.0f, 0.0f };
const GXColor lbl_1_rodata_80 = { 0xFF, 0x00, 0x00, 0x00 };

/* Loads the two background models and sets up the shadow. */
void fn_1_1130(M716_FACTORY *factory)
{
    M716_MODEL *model;
    HuVecF lightPos;
    HuVecF target;
    GXColor color;
    HuVecF dir;
    HuVecF pos;
    HuVecF up;

    model = fn_1_113BC(sizeof(M716_MODEL));
    if (model) {
        model = fn_1_1F3D4(model, 0x5F0000);
    }
    factory->bg0 = model;
    model = fn_1_113BC(sizeof(M716_MODEL));
    if (model) {
        model = fn_1_1F3D4(model, 0x5F0008);
    }
    factory->bg1 = model;
    fn_1_1FD38(factory->bg0, 0);
    fn_1_1FC14(factory->bg0, 2);
    fn_1_20400(factory->bg0);
    fn_1_1FC4C(factory->bg0, 1);
    fn_1_1FC14(factory->bg1, 2);
    fn_1_20400(factory->bg1);
    fn_1_1518(&factory->models, (u32 *)factory->models.data + factory->models.size, 1, (u32 *)&factory->bg0);
    fn_1_1518(&factory->models, (u32 *)factory->models.data + factory->models.size, 1, (u32 *)&factory->bg1);
    Hu3DBGColorSet(0, 0, 0);
    lightPos = lbl_1_rodata_68;
    target = lbl_1_rodata_74;
    color = lbl_1_rodata_80;
    PSVECSubtract(&target, &lightPos, &dir);
    PSVECNormalize(&dir, &dir);
    Hu3DShadowMultiCreate(30.0f, 1000.0f, 8000.0f, 1);
    PSVECScale(&dir, &pos, -2000.0f);
    PSVECAdd(&pos, &target, &pos);
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Hu3DShadowMultiPosSet(&pos, &up, &target, 1);
    Hu3DShadowMultiColSet(0, 0, 0x40, 1);
    Hu3DShadowMultiTPLvlSet(0.3f, 1);
    Hu3DShadowMultiSizeSet(0x80, 1);
}


/* The four players. */
void fn_1_13A4(M716_FACTORY *factory)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        void *obj = fn_1_113BC(0x7C);
        if (obj) {
            obj = fn_1_B2F4(obj, i);
        }
    }
}

void fn_1_1408(M716_FACTORY *factory) { }

void fn_1_140C(M716_FACTORY *factory) { }

void fn_1_1410(M716_FACTORY *factory) { }

void fn_1_148C(M716_FACTORY *factory, M716_EVMSG *msg);
void fn_1_1490(M716_FACTORY *factory, M716_EVMSG *msg);

void fn_1_1414(M716_FACTORY *factory, M716_EVMSG *msg)
{
    switch (msg->ch) {
        case 0:
            fn_1_148C(factory, msg);
            break;
        case 2:
            fn_1_1490(factory, msg);
            break;
    }
}

void fn_1_148C(M716_FACTORY *factory, M716_EVMSG *msg) { }

void fn_1_1490(M716_FACTORY *factory, M716_EVMSG *msg) { }

M716_VECTOR *fn_1_1494(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M716_VecData(vec)) {
            M716_VecFree(vec);
        }
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

void fn_1_1518(M716_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M716_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}

void *fn_1_18D0(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_18 = NULL;
        if (del > 0) {
            fn_1_114BC(obj);
        }
    }
    return obj;
}

/* Deletes the models. */
void fn_1_192C(M716_VECTOR *vec)
{
    M716_MODEL **it = (M716_MODEL **)vec->data;
    M716_MODEL **end = (M716_MODEL **)vec->data + vec->size;
    M716_MODEL *model;

    while (it != end) {
        model = *it++;
        if (model) {
            if (model) {
                fn_1_1F838(model, -1);
            }
            fn_1_114BC(model);
        }
    }
    vec->size = 0;
}

extern void *lbl_1_data_120[];
extern M716_PTMF lbl_1_data_108;
extern M716_PTMF lbl_1_data_114;
struct M716_GTIMER_s *fn_1_C694(struct M716_GTIMER_s *timer);
void fn_1_C774(struct M716_GTIMER_s *timer, s16 del);
void fn_1_2238(M716_EVDISPATCH *disp, M716_BOUND *bound, s32 key);

static inline void M716_GameBind(M716_EVDISPATCH *disp, M716_PTMF *ptmf, void *obj, s32 key)
{
    M716_BOUND bound;
    bound.ptmf = *ptmf;
    bound.obj = obj;
    fn_1_2238(disp, &bound, key);
}

M716_GAME *fn_1_19C8(M716_GAME *game)
{
    M716_WORLD *world;

    fn_1_1E780(&game->core);
    fn_1_24BC0(&game->thread, 0x10000);
    game->core.vtbl = lbl_1_data_120;
    game->thread.vtbl = lbl_1_data_120 + 6;
    game->timer = NULL;
    world = fn_1_113BC(sizeof(M716_WORLD));
    if (world) {
        fn_1_15BB0(&world->events);
        fn_1_1B958(&world->man);
        fn_1_C7C(&world->factory);
    }
    game->world = world;
    fn_1_1AB40(&game->disp, 1);
    M716_GameBind(&game->disp, &lbl_1_data_108, game, 4);
    M716_GameBind(&game->disp, &lbl_1_data_114, game, 5);
    fn_1_23F20(OSGetTick());
    fn_1_D420(1, 0x30, 0x50, 1.2f);
    game->won = 0;
    return game;
}

M716_GAME *fn_1_1BC4(M716_GAME *game, s16 del)
{
    M716_WORLD *world;

    if (game) {
        game->core.vtbl = lbl_1_data_120;
        game->thread.vtbl = lbl_1_data_120 + 6;
        fn_1_1ABD4(&game->disp, -1);
        if (&game->world) {
            world = game->world;
            if (world) {
                fn_1_FA4(&world->factory, -1);
                fn_1_1BA68(&world->man, -1);
                fn_1_15C84(&world->events, -1);
                fn_1_114BC(world);
            }
        }
        if (&game->timer) {
            fn_1_C774(game->timer, 1);
        }
        fn_1_24C3C(&game->thread, 0);
        fn_1_1E804(&game->core, 0);
        if (del > 0) {
            fn_1_114BC(game);
        }
    }
    return game;
}


/* Builds the objects. */
void fn_1_1CB4(M716_GAME *game)
{
    void *obj;
    M716_FACTORY *factory;

    obj = fn_1_113BC(0xE8);
    if (obj) {
        obj = fn_1_3C24(obj);
    }
    factory = lbl_1_bss_18;
    fn_1_1130(factory);
    fn_1_13A4(factory);
    fn_1_1408(factory);
    fn_1_140C(factory);
    fn_1_1410(factory);
    obj = fn_1_113BC(0x84);
    if (obj) {
        obj = fn_1_244C(obj);
    }
    obj = fn_1_113BC(0x80);
    if (obj) {
        obj = fn_1_3FF8(obj);
    }
    obj = fn_1_113BC(0x58);
    if (obj) {
        obj = fn_1_5DC4(obj);
    }
    obj = fn_1_113BC(0x5C);
    if (obj) {
        obj = fn_1_7AF0(obj);
    }
    obj = fn_1_113BC(0x38);
    if (obj) {
        obj = fn_1_9518(obj);
    }
}

void fn_1_1DDC(M716_GAME *game)
{
    fn_1_24CE8(&game->thread, 0);
    fn_1_15D88();
    fn_1_1BF1C();
    MgActorExec();
}

u8 fn_1_2098(M716_GAME *game);

/* The script: event 0 with p1 0..4 marks each stage of the game. */
void fn_1_1E18(M716_GAME *game)
{
    struct M716_GTIMER_s *timer;
    s32 i;

    timer = fn_1_113BC(4);
    if (timer) {
        timer = fn_1_C694(timer);
    }
    if (game->timer != timer) {
        fn_1_C774(game->timer, 1);
        game->timer = timer;
    }
    fn_1_1F09C();
    fn_1_166FC(0, 0, 0.0f);
    HuAudFXPlay(0x57D);
    for (i = 0; i < 240; i++) {
        fn_1_24D6C(&game->thread, 0);
    }
    fn_1_1ED00();
    game->stream = HuAudBGMPlay(0x40);
    fn_1_166FC(0, 1, 0.0f);
    while (!fn_1_1EDC0()) {
        fn_1_24D6C(&game->thread, 0);
    }
    fn_1_166FC(0, 2, 0.0f);
    if (game->timer != NULL) {
        fn_1_C774(game->timer, 1);
        game->timer = NULL;
    }
    while (!fn_1_2098(game)) {
        fn_1_24D6C(&game->thread, 0);
    }
    HuAudSStreamFadeOut(game->stream, 1000);
    fn_1_166FC(0, 3, 0.0f);
    fn_1_1ED60();
    for (i = 0; i < 120.0; i++) {
        fn_1_24D6C(&game->thread, 0);
    }
    {
        u8 *scores = (u8 *)lbl_1_bss_4;
        for (i = 0; i < 4; i++) {
            if (scores[0x60 + i]) {
                game->won = 1;
            }
        }
    }
    if (game->won) {
        HuAudFXPlay(0x57D);
    }
    HuAudJinglePlay(game->won ? 0x68 : 0x6A);
    fn_1_166FC(0, 4, 0.0f);
    fn_1_1EE3C();
    for (i = 0; i < 240; i++) {
        fn_1_24D6C(&game->thread, 0);
    }
    fn_1_1F0F4();
    while (TRUE) {
        fn_1_24D6C(&game->thread, -1);
    }
}

/* TRUE once the scores say the game is over. */
u8 fn_1_2098(M716_GAME *game)
{
    u8 *scores = (u8 *)lbl_1_bss_4;
    if (scores[0x20]) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_20E8(M716_GAME *game) { }

/* Event 4: fades the music out. */
void fn_1_20EC(M716_GAME *game, M716_EVMSG *msg)
{
    HuAudSStreamFadeOut(game->stream, 1000);
}

/* Event 5: starts the music again. */
void fn_1_2120(M716_GAME *game, M716_EVMSG *msg)
{
    game->stream = HuAudBGMPlay(0x40);
}

M716_WORLD **fn_1_2154(M716_WORLD **owner, s16 del)
{
    M716_WORLD *world;

    if (owner) {
        world = *owner;
        if (world) {
            fn_1_FA4(&world->factory, -1);
            fn_1_1BA68(&world->man, -1);
            fn_1_15C84(&world->events, -1);
            fn_1_114BC(world);
        }
        if (del > 0) {
            fn_1_114BC(owner);
        }
    }
    return owner;
}

struct M716_GTIMER_s **fn_1_21E0(struct M716_GTIMER_s **owner, s16 del)
{
    if (owner) {
        fn_1_C774(*owner, 1);
        if (del > 0) {
            fn_1_114BC(owner);
        }
    }
    return owner;
}

extern void *lbl_1_data_14C[];

void fn_1_2238(M716_EVDISPATCH *disp, M716_BOUND *bound, s32 key)
{
    M716_PTMFHANDLER *handler = fn_1_113BC(sizeof(M716_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_AC;
        handler->vtbl = lbl_1_data_14C;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1AD14(disp, (M716_EVHANDLER *)handler, key);
}

M716_PTMFHANDLER *fn_1_22E8(M716_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_14C;
        if (handler) {
            handler->vtbl = lbl_1_data_AC;
        }
        if (del > 0) {
            fn_1_114BC(handler);
        }
    }
    return handler;
}

void fn_1_2354(M716_PTMFHANDLER *handler, M716_EVMSG *msg)
{
    M716_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

s32 lbl_1_bss_20;
s32 lbl_1_bss_24;
s32 lbl_1_bss_28;

void fn_1_23A0(void)
{
    lbl_1_bss_20 = fn_1_2434(2);
    lbl_1_bss_24 = fn_1_2420(3.5);
    lbl_1_bss_28 = fn_1_2420(3.5);
}

double fn_1_2420(double sec)
{
    return 60.0 * sec;
}

s32 fn_1_2434(s32 sec)
{
    return sec * 60;
}

#ifdef __MWERKS__
asm void fn_1_243C(M716_THREAD *thread)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_1E18
}

asm M716_GAME *fn_1_2444(M716_THREAD *thread, s16 del)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_1BC4
}
#else
void fn_1_243C(M716_THREAD *thread)
{
    fn_1_1E18((M716_GAME *)((u8 *)thread - 0x30));
}

M716_GAME *fn_1_2444(M716_THREAD *thread, s16 del)
{
    return fn_1_1BC4((M716_GAME *)((u8 *)thread - 0x30), del);
}
#endif

M716_PTMF lbl_1_data_0 = { 0, -1, fn_1_894 };
M716_PTMF lbl_1_data_C = { 0, -1, fn_1_91C };
M716_PTMF lbl_1_data_18 = { 0, -1, fn_1_A78 };
M716_PTMF lbl_1_data_24 = { 0, -1, fn_1_71C };
M716_PTMF lbl_1_data_30 = { 0, -1, fn_1_71C };
M716_PTMF lbl_1_data_3C = { 0, -1, fn_1_71C };
M716_PTMF lbl_1_data_48 = { 0, -1, fn_1_720 };
M716_PTMF lbl_1_data_54 = { 0, -1, fn_1_7CC };
M716_PTMF lbl_1_data_60 = { 0, -1, fn_1_71C };
void *lbl_1_data_6C[4] = { NULL, NULL, fn_1_654, fn_1_6CC };
void *lbl_1_data_7C[4] = { NULL, NULL, fn_1_104, fn_1_170 };
void *lbl_1_data_8C[4] = { NULL, NULL, fn_1_14, NULL };
void *lbl_1_data_9C[4] = { NULL, NULL, fn_1_BC4, fn_1_C30 };
void *lbl_1_data_AC[5] = { NULL, NULL, fn_1_B6C, NULL, NULL };
void *lbl_1_data_C0[4] = { NULL, NULL, fn_1_FA4, fn_1_1414 };
M716_PTMF lbl_1_data_108 = { 0, -1, fn_1_20EC };
M716_PTMF lbl_1_data_114 = { 0, -1, fn_1_2120 };
void *lbl_1_data_120[11] = { NULL, NULL, fn_1_1BC4, fn_1_1CB4, fn_1_1DDC, fn_1_20E8, NULL, NULL, fn_1_2444, fn_1_243C, fn_1_1E18 };
void *lbl_1_data_14C[5] = { NULL, NULL, fn_1_22E8, fn_1_2354, NULL };

/* ---- part 2: roster, host, crowd (244C-3BA4) ---- */

/* A player as the other objects see it (0x7C, event id 5). */

/* What every object knows of the four players (0x84, lbl_1_bss_2C). */

M716_ROSTER *lbl_1_bss_2C;

extern void *lbl_1_data_160[];

void fn_1_26E8(M716_ROSTER *roster);

M716_ROSTER *fn_1_244C(M716_ROSTER *roster)
{
    u8 *base;
    M716_VECTOR *vec;

    fn_1_1B810(&roster->listener, 8);
    base = (u8 *)&roster->players;
    if (base) {
        base -= 0x10;
    }
    lbl_1_bss_2C = (M716_ROSTER *)base;
    roster->listener.vtbl = lbl_1_data_160;
    vec = &roster->players;
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
    fn_1_26E8(roster);
    return roster;
}

M716_VECTOR *fn_1_24EC(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_114BC(vec->data);
        }
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

M716_VECTOR *fn_1_2580(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_114BC(vec->data);
        }
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

M716_ROSTER *fn_1_260C(M716_ROSTER *roster, s16 del)
{
    if (roster) {
        roster->listener.vtbl = lbl_1_data_160;
        if (&roster->players && &roster->players && &roster->players && roster->players.data) {
            fn_1_114BC(roster->players.data);
        }
        if (&roster->players) {
            lbl_1_bss_2C = NULL;
        }
        fn_1_1B8EC(&roster->listener, 0);
        if (del > 0) {
            fn_1_114BC(roster);
        }
    }
    return roster;
}

static inline void M716_RosterCopy(M716_ROSTER *roster, s32 i, M716_GPLAYER *gp)
{
    roster->pos[i].x = gp->pos.x;
    roster->pos[i].y = gp->pos.y;
    roster->pos[i].z = gp->pos.z;
    roster->rotY[i] = gp->rotY;
    roster->flag58[i] = gp->flag58;
    roster->val5C[i] = gp->val5C;
    roster->com[i] = gp->com;
    roster->pad[i] = fn_1_23038(&gp->player);
}

/* Fills the roster from the players (event id 5). */
void fn_1_26E8(M716_ROSTER *roster)
{
    M716_VECTOR list;
    M716_GPLAYER *gp;
    s32 i;

    list.cap = 0;
    list.size = 0;
    list.data = NULL;
    fn_1_1C45C(5, &list);
    for (i = 0; i < 4; i++) {
        gp = ((M716_GPLAYER **)list.data)[i];
        M716_RosterCopy(roster, i, gp);
        fn_1_1518(&roster->players, (u32 *)roster->players.data + roster->players.size, 1, (u32 *)&gp);
    }
    if (list.data) {
        fn_1_114BC(list.data);
    }
}

M716_VECTOR *fn_1_284C(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_114BC(vec->data);
        }
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

M716_VECTOR *fn_1_28E0(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_114BC(vec->data);
        }
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

void fn_1_2994(M716_ROSTER *roster);

void fn_1_296C(M716_ROSTER *roster)
{
    fn_1_2994(roster);
}

/* Refreshes the roster each frame. */
void fn_1_2994(M716_ROSTER *roster)
{
    M716_VECTOR list;
    M716_GPLAYER *gp;
    s32 i;

    list.cap = 0;
    list.size = 0;
    list.data = NULL;
    fn_1_1C45C(5, &list);
    for (i = 0; i < 4; i++) {
        gp = ((M716_GPLAYER **)list.data)[i];
        M716_RosterCopy(roster, i, gp);
    }
    if (list.data) {
        fn_1_114BC(list.data);
    }
}

void *fn_1_2AB4(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_2C = NULL;
        if (del > 0) {
            fn_1_114BC(obj);
        }
    }
    return obj;
}

/* The host at the front of the stage (0x3C): a model with motions that faces the camera. */

struct M716_STAGE_s;
extern struct M716_STAGE_s *lbl_1_bss_34;
extern void *lbl_1_data_1B8[];

const u32 lbl_1_rodata_D0[3] = { 0x5F0003, 0x5F0004, 0x5F0005 };

HuVecF fn_1_3EE0(struct M716_STAGE_s *stage);
float fn_1_C93C(HuVecF *dir);
void fn_1_2D98(M716_HOST *host, u32 motion, u8 loop, float shift);

M716_HOST *fn_1_2B10(M716_HOST *host, u32 dataNum)
{
    HuVecF camPos;
    HuVecF dir;

    fn_1_20F74(&host->mm, dataNum);
    fn_1_1B810(&host->listener, 6);
    host->vtbl = lbl_1_data_1B8;
    host->listener.vtbl = lbl_1_data_1B8 + 2;
    host->rotY = 0.0f;
    host->motion = -1;
    host->busy = 0;
    fn_1_2122C(&host->mm, (u32 *)lbl_1_rodata_D0, 3);
    host->pos.x = 250.0f;
    host->pos.y = 50.0f;
    host->pos.z = 0.0f;
    camPos = fn_1_3EE0(lbl_1_bss_34);
    PSVECSubtract(&camPos, &host->pos, &dir);
    host->rotY = fn_1_C93C(&dir);
    fn_1_202D8(&host->mm.model);
    fn_1_2D98(host, 0x5F0003, 1, 8.0f);
    fn_1_1F9A0(&host->mm.model, &host->pos);
    fn_1_1FAC0(&host->mm.model, host->rotY);
    fn_1_1FC14(&host->mm.model, 4);
    return host;
}

M716_HOST *fn_1_2C90(M716_HOST *host, s16 del)
{
    if (host) {
        host->vtbl = lbl_1_data_1B8;
        host->listener.vtbl = lbl_1_data_1B8 + 2;
        fn_1_1B8EC(&host->listener, 0);
        fn_1_21104(&host->mm, 0);
        if (del > 0) {
            fn_1_114BC(host);
        }
    }
    return host;
}

/* Goes back to the idle motion once a one-shot motion ends. */
void fn_1_2D10(M716_HOST *host)
{
    if (host->busy) {
        s16 id = host->mm.model.id;
        if (Hu3DMotionEndCheck(id)) {
            fn_1_2D98(host, 0x5F0003, 1, 8.0f);
            host->busy = 0;
        }
    }
}

void fn_1_2D98(M716_HOST *host, u32 motion, u8 loop, float shift)
{
    u32 attr;

    if (host->motion != motion) {
        if (!loop) {
            attr = 0;
        } else {
            attr = 0x40000001;
        }
        fn_1_213E4(&host->mm, motion, 0.0f, 0.0f, attr);
        host->motion = motion;
    }
}

/* Plays the current motion once. */
void fn_1_2E2C(M716_HOST *host)
{
    s16 id = host->mm.model.id;
    Hu3DModelAttrReset(id, 0x40000001);
    host->busy = 1;
}

void fn_1_2E88(M716_HOST *host, u8 loop)
{
    u32 attr;

    fn_1_20734(&host->mm.model, 0.0f);
    if (host->motion != 0x5F0004) {
        if (!loop) {
            attr = 0;
        } else {
            attr = 0x40000001;
        }
        fn_1_213E4(&host->mm, 0x5F0004, 0.0f, 0.0f, attr);
        host->motion = 0x5F0004;
    }
}

void fn_1_2F34(M716_HOST *host, u8 loop)
{
    u32 attr;

    fn_1_20734(&host->mm.model, 0.0f);
    if (host->motion != 0x5F0005) {
        if (!loop) {
            attr = 0;
        } else {
            attr = 0x40000001;
        }
        fn_1_213E4(&host->mm, 0x5F0005, 0.0f, 0.0f, attr);
        host->motion = 0x5F0005;
    }
}

/* One of the crowd (0x28): a model with two motions, lit by its own light. */

const u32 lbl_1_rodata_DC[2] = { 0x5F000C, 0x5F000D };
const HuVecF lbl_1_rodata_F4 = { 0.0f, 100.0f, 100.0f };
const HuVecF lbl_1_rodata_100 = { 0.0f, -1.0f, 0.1f };
const GXColor lbl_1_rodata_10C = { 0xC8, 0xC8, 0xC8, 0xFF };
const HuVecF lbl_1_rodata_110 = { 0.7f, 0.7f, 0.7f };

static inline void M716_FanMotion(M716_FAN *fan, u32 motion, float speed, float start, u32 attr)
{
    if (fan->motion != motion) {
        fn_1_213E4(&fan->mm, motion, speed, start, attr);
        fan->motion = motion;
    }
}

static inline void M716_FanInit(M716_FAN *fan, u32 dataNum, HuVecF *pos)
{
    HuVecF front;
    HuVecF dir;
    HuVecF lpos;
    HuVecF ldir;
    GXColor lcol;
    HuVecF amb;
    s16 id;

    fn_1_20F74(&fan->mm, dataNum);
    fan->rotY = 0.0f;
    fan->motion = -1;
    fn_1_2122C(&fan->mm, (u32 *)lbl_1_rodata_DC, 2);
    fan->pos.x = pos->x;
    fan->pos.y = pos->y;
    fan->pos.z = pos->z;
    front.x = 0.0f;
    front.y = 0.0f;
    front.z = 0.0f;
    front.x = 0.0f;
    front.y = 0.0f;
    front.z = -300.0f;
    PSVECSubtract(&front, &fan->pos, &dir);
    fan->rotY = fn_1_C93C(&dir);
    fn_1_202D8(&fan->mm.model);
    M716_FanMotion(fan, 0x5F000D, 8.0f, 8.0f, 0x40000001);
    fan->motion = -1;
    M716_FanMotion(fan, 0x5F000C, 8.0f, fn_1_23FFC(60.0f), 0x40000001);
    fn_1_1F9A0(&fan->mm.model, &fan->pos);
    fn_1_1FAC0(&fan->mm.model, fan->rotY);
    fn_1_1FC14(&fan->mm.model, 4);
    lpos = lbl_1_rodata_F4;
    ldir = lbl_1_rodata_100;
    lcol = lbl_1_rodata_10C;
    id = fan->mm.model.id;
    fan->light = Hu3DLLightCreateV(id, &lpos, &ldir, &lcol);
    Hu3DLLightStaticSet(id, fan->light, 1);
    Hu3DLLightInfinitytSet(id, fan->light);
    amb = lbl_1_rodata_110;
    fn_1_1FD7C(&fan->mm.model, &amb);
    Hu3DModelLightBitReset(id, 0);
}

void fn_1_32C4(M716_FAN *fan, u32 motion, u8 loop, float start);

M716_FAN *fn_1_2FE0(M716_FAN *fan, u32 dataNum, HuVecF *pos)
{
    HuVecF front;
    HuVecF dir;
    HuVecF lpos;
    HuVecF ldir;
    GXColor lcol;
    HuVecF amb;
    s16 id;

    fn_1_20F74(&fan->mm, dataNum);
    fan->rotY = 0.0f;
    fan->motion = -1;
    fn_1_2122C(&fan->mm, (u32 *)lbl_1_rodata_DC, 2);
    fan->pos.x = pos->x;
    fan->pos.y = pos->y;
    fan->pos.z = pos->z;
    front.x = 0.0f;
    front.y = 0.0f;
    front.z = 0.0f;
    front.x = 0.0f;
    front.y = 0.0f;
    front.z = -300.0f;
    PSVECSubtract(&front, &fan->pos, &dir);
    fan->rotY = fn_1_C93C(&dir);
    fn_1_202D8(&fan->mm.model);
    fn_1_32C4(fan, 0x5F000D, 1, 8.0f);
    fan->motion = -1;
    fn_1_32C4(fan, 0x5F000C, 1, fn_1_23FFC(60.0f));
    fn_1_1F9A0(&fan->mm.model, &fan->pos);
    fn_1_1FAC0(&fan->mm.model, fan->rotY);
    fn_1_1FC14(&fan->mm.model, 4);
    lpos = lbl_1_rodata_F4;
    ldir = lbl_1_rodata_100;
    lcol = lbl_1_rodata_10C;
    id = fan->mm.model.id;
    fan->light = Hu3DLLightCreateV(id, &lpos, &ldir, &lcol);
    Hu3DLLightStaticSet(id, fan->light, 1);
    Hu3DLLightInfinitytSet(id, fan->light);
    amb = lbl_1_rodata_110;
    fn_1_1FD7C(&fan->mm.model, &amb);
    Hu3DModelLightBitReset(id, 0);
    return fan;
}

static inline void M716_FanDelete(M716_FAN *fan)
{
    s16 id = fan->mm.model.id;
    Hu3DLLightKill(id, fan->light);
    fn_1_21104(&fan->mm, 0);
}

M716_FAN *fn_1_3250(M716_FAN *fan, s16 del)
{
    if (fan) {
        M716_FanDelete(fan);
        if (del > 0) {
            fn_1_114BC(fan);
        }
    }
    return fan;
}

void fn_1_32C4(M716_FAN *fan, u32 motion, u8 loop, float start)
{
    u32 attr;

    if (fan->motion != motion) {
        if (!loop) {
            attr = 0;
        } else {
            attr = 0x40000001;
        }
        fn_1_213E4(&fan->mm, motion, 8.0f, start, attr);
        fan->motion = motion;
    }
}

/* Waves (0x5F000D) from a random frame. */
void fn_1_3354(M716_FAN *fan)
{
    float start = fn_1_23FFC(19.0f);
    M716_FanMotion(fan, 0x5F000D, 8.0f, start, 0x40000001);
}

/* Idles (0x5F000C) from a random frame. */
void fn_1_33E4(M716_FAN *fan)
{
    float start = fn_1_23FFC(60.0f);
    M716_FanMotion(fan, 0x5F000C, 8.0f, start, 0x40000001);
}

/* The crowd (0x44): thirteen fans. */


const M716_FANPOS lbl_1_rodata_128 = { {
    { -360.0f, -80.0f, 200.0f }, { -240.00002f, -80.0f, 200.0f }, { -120.00001f, -80.0f, 200.0f },
    { 0.0f, -80.0f, 200.0f }, { 120.00001f, -80.0f, 200.0f }, { 240.00002f, -80.0f, 200.0f },
    { 360.0f, -80.0f, 200.0f }, { -280.0f, -80.0f, 280.0f }, { -150.0f, -80.0f, 280.0f },
    { -50.0f, -80.0f, 280.0f }, { 50.0f, -80.0f, 280.0f }, { 150.0f, -80.0f, 280.0f },
    { 280.0f, -80.0f, 280.0f },
} };

extern void *lbl_1_data_1A8[];

void fn_1_3B08(M716_FAN **slot);
M716_FAN **fn_1_3A78(M716_FAN **slot, s16 del);

M716_CROWD *fn_1_3474(M716_CROWD *crowd)
{
    M716_FANPOS pos;
    M716_FAN *fan;
    M716_FAN *old;
    s32 i;

    fn_1_1B810(&crowd->listener, 6);
    crowd->listener.vtbl = lbl_1_data_1A8;
    __construct_array(crowd->fans, (void *)fn_1_3B08, (void *)fn_1_3A78, 4, 13);
    pos = lbl_1_rodata_128;
    for (i = 0; i < 13; i++) {
        fan = fn_1_113BC(sizeof(M716_FAN));
        if (fan) {
            M716_FanInit(fan, 0x5F000B, &pos.pos[i]);
        }
        if (crowd->fans[i] != fan) {
            old = crowd->fans[i];
            if (old) {
                M716_FanDelete(old);
                fn_1_114BC(old);
            }
            crowd->fans[i] = fan;
        }
    }
    return crowd;
}

M716_CROWD *fn_1_3860(M716_CROWD *crowd, s16 del)
{
    if (crowd) {
        crowd->listener.vtbl = lbl_1_data_1A8;
        __destroy_arr(crowd->fans, (void *)fn_1_3A78, 4, 13);
        fn_1_1B8EC(&crowd->listener, 0);
        if (del > 0) {
            fn_1_114BC(crowd);
        }
    }
    return crowd;
}

void fn_1_38DC(M716_CROWD *crowd) { }

/* Every fan waves. */
void fn_1_38E0(M716_CROWD *crowd)
{
    s32 i;
    for (i = 0; i < 13; i++) {
        M716_FAN *fan = crowd->fans[i];
        float start = fn_1_23FFC(19.0f);
        M716_FanMotion(fan, 0x5F000D, 8.0f, start, 0x40000001);
    }
}

/* Every fan idles. */
void fn_1_39AC(M716_CROWD *crowd)
{
    s32 i;
    for (i = 0; i < 13; i++) {
        M716_FAN *fan = crowd->fans[i];
        float start = fn_1_23FFC(60.0f);
        M716_FanMotion(fan, 0x5F000C, 8.0f, start, 0x40000001);
    }
}

M716_FAN **fn_1_3A78(M716_FAN **slot, s16 del)
{
    if (slot) {
        M716_FAN *fan = *slot;
        if (fan) {
            M716_FanDelete(fan);
            fn_1_114BC(fan);
        }
        if (del > 0) {
            fn_1_114BC(slot);
        }
    }
    return slot;
}

void fn_1_3B34(M716_FAN **slot, M716_FAN *fan);

void fn_1_3B08(M716_FAN **slot)
{
    fn_1_3B34(slot, NULL);
}

void fn_1_3B34(M716_FAN **slot, M716_FAN *fan)
{
    *slot = fan;
}

#ifdef __MWERKS__
asm void fn_1_3B3C(M716_LISTENER *listener)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_2D10
}

asm M716_HOST *fn_1_3B44(M716_LISTENER *listener, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_2C90
}
#else
void fn_1_3B3C(M716_LISTENER *listener)
{
    fn_1_2D10((M716_HOST *)((u8 *)listener - 0x10));
}

M716_HOST *fn_1_3B44(M716_LISTENER *listener, s16 del)
{
    return fn_1_2C90((M716_HOST *)((u8 *)listener - 0x10), del);
}
#endif

void ObjectSetup(void)
{
    M716_GAME *game = fn_1_113BC(0x380);
    M716_GAME *made;
    if (game) {
        game = fn_1_19C8(game);
    }
    made = game;
    fn_1_1E990(&made->core);
}

s32 lbl_1_bss_40;
s32 lbl_1_bss_44;
s32 lbl_1_bss_48;

void fn_1_3BA4(void)
{
    lbl_1_bss_40 = fn_1_2434(2);
    lbl_1_bss_44 = fn_1_2420(3.5);
    lbl_1_bss_48 = fn_1_2420(3.5);
}

void *lbl_1_data_160[4] = { NULL, NULL, fn_1_260C, fn_1_296C };
void *lbl_1_data_1A8[4] = { NULL, NULL, fn_1_3860, fn_1_38DC };
void *lbl_1_data_1B8[8] = { NULL, NULL, NULL, NULL, fn_1_3B44, fn_1_3B3C, fn_1_2D10, fn_1_2C90 };

/* ---- part 3: stage, scores (3C24-5DC4) ---- */

/* A stage camera that remembers the pose the camera motion left it in. */

/* The stage (0xE8, lbl_1_bss_34): the stage model and the camera. */

M716_STAGE *lbl_1_bss_34;

extern void *lbl_1_data_1E4[];
extern M716_PTMF lbl_1_data_1D8;

M716_STAGE *fn_1_3C24(M716_STAGE *stage)
{
    HU3D_CAMERA *cam;
    M716_STAGECAM *sc;
    s16 id;

    lbl_1_bss_34 = stage;
    fn_1_1B810(&stage->listener, 8);
    stage->listener.vtbl = lbl_1_data_1E4;
    fn_1_1F3D4(&stage->model, 0x5F0000);
    fn_1_1545C(&stage->dbg);
    Hu3DCameraCreate(1);
    id = stage->model.id;
    Hu3DModelCameraInfoSet(id, 1);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    fn_1_1F880(&stage->model, 1);
    cam = Hu3DCamera;
    sc = &stage->sc;
    sc->basePos.x = cam->pos.x;
    sc->basePos.y = cam->pos.y;
    sc->basePos.z = cam->pos.z;
    sc->cam.pos = sc->basePos;
    sc->cam.up.x = cam->up.x;
    sc->cam.up.y = cam->up.y;
    sc->cam.up.z = cam->up.z;
    sc->baseTarget.x = cam->target.x;
    sc->baseTarget.y = cam->target.y;
    sc->baseTarget.z = cam->target.z;
    sc->cam.target = sc->baseTarget;
    sc->moved = 0;
    fn_1_11E64(&stage->dbg.cam);
    M716_SETSTATE(stage, lbl_1_data_1D8);
    return stage;
}

M716_MODEL *fn_1_3E04(M716_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            fn_1_1F838(model, -1);
        }
        if (del > 0) {
            fn_1_114BC(model);
        }
    }
    return model;
}

void fn_1_3E64(M716_STAGE *stage)
{
    if (fn_1_11274(&stage->state)) {
        M716_CALLPTMF1(stage->state, stage);
    }
}

void fn_1_3EAC(M716_STAGE *stage) { }

/* Keeps the camera where it is. */
void fn_1_3EB0(M716_STAGE *stage)
{
    fn_1_1201C(&stage->sc.cam, 1);
}

HuVecF fn_1_3EE0(M716_STAGE *stage)
{
    return stage->sc.cam.pos;
}

M716_STAGE *fn_1_3EFC(M716_STAGE *stage, s16 del)
{
    if (stage) {
        stage->listener.vtbl = lbl_1_data_1E4;
        if (&stage->model && &stage->model) {
            fn_1_1F838(&stage->model, -1);
        }
        fn_1_1B8EC(&stage->listener, 0);
        if (stage) {
            lbl_1_bss_34 = NULL;
        }
        if (del > 0) {
            fn_1_114BC(stage);
        }
    }
    return stage;
}

void *fn_1_3F9C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_34 = NULL;
        if (del > 0) {
            fn_1_114BC(obj);
        }
    }
    return obj;
}

/* What the mic object is asked to listen for. */

struct M716_MIC_s;
struct M716_BOARD_s;

/* The game's referee (0x80, lbl_1_bss_4, event id 1): whose turn it is, each player's
 * target count, and the turn steps. */

extern void *lbl_1_data_2C4[];
extern M716_PTMF lbl_1_data_21C;
extern M716_PTMF lbl_1_data_228;
extern M716_PTMF lbl_1_data_234;
extern M716_PTMF lbl_1_data_240;
extern M716_PTMF lbl_1_data_24C;
extern M716_PTMF lbl_1_data_25C;
extern M716_PTMF lbl_1_data_270;
extern M716_PTMF lbl_1_data_2A8;
extern M716_PTMF lbl_1_data_2B4;
extern s32 lbl_1_data_218;
extern u32 lbl_1_data_258;
extern char *lbl_1_data_204[5];

const s32 lbl_1_rodata_1F8[5] = { 420, 480, 540, 600, 660 };

void fn_1_5CC8(M716_EVDISPATCH *disp, M716_BOUND *bound, s32 key);

static inline void M716_ScoresBind(M716_EVDISPATCH *disp, M716_PTMF *ptmf, void *obj, s32 key)
{
    M716_BOUND bound;
    bound.ptmf = *ptmf;
    bound.obj = obj;
    fn_1_5CC8(disp, &bound, key);
}

M716_SCORES *fn_1_3FF8(M716_SCORES *scores)
{
    M716_VECTOR words;
    s32 used[5];
    struct M716_MIC_s *mic;
    M716_HOST *host;
    M716_CROWD *crowd;
    struct M716_BOARD_s *board;
    s32 i;
    s32 j;

    lbl_1_bss_4 = scores;
    fn_1_1B810(&scores->listener, 1);
    scores->listener.vtbl = lbl_1_data_2C4;
    scores->turn = 0;
    scores->over = 0;
    scores->timer = 120;
    scores->done = 0;
    scores->step = 0;
    scores->shown = 0;
    scores->host = NULL;
    scores->crowd = NULL;
    scores->board = NULL;
    fn_1_1AB40(&scores->disp0, 0);
    fn_1_1AB40(&scores->disp1, 1);
    M716_ScoresBind(&scores->disp0, &lbl_1_data_21C, scores, 2);
    M716_ScoresBind(&scores->disp0, &lbl_1_data_228, scores, 3);
    M716_ScoresBind(&scores->disp0, &lbl_1_data_234, scores, 4);
    M716_ScoresBind(&scores->disp1, &lbl_1_data_240, scores, 2);
    M716_ScoresBind(&scores->disp1, &lbl_1_data_24C, scores, 3);
    words.cap = 0;
    words.size = 0;
    words.data = NULL;
    words.size = 0;
    fn_1_1518(&words, (u32 *)words.data + words.size, 1, &lbl_1_data_258);
    mic = fn_1_113BC(0x5C);
    if (mic) {
        mic = fn_1_A974(mic, &words);
    }
    scores->mic = mic;
    scores->unk38 = 0;
    scores->limit = lbl_1_data_218;
    for (i = 0; i < 5; i++) {
        used[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        j = fn_1_23F78(5);
        while (used[j] != -1) {
            j = fn_1_23F78(5);
        }
        scores->target[i] = lbl_1_rodata_1F8[j];
        used[j] = i;
        scores->names[i] = lbl_1_data_204[j];
        scores->win[i] = 0;
    }
    host = fn_1_113BC(sizeof(M716_HOST));
    if (host) {
        host = fn_1_2B10(host, 0x5F0002);
    }
    if (scores->host != host) {
        M716_HOST *old = scores->host;
        if (old) {
            ((M716_HOST * (*)(M716_HOST *, s16)) old->vtbl[7])(old, 1);
        }
        scores->host = host;
    }
    crowd = fn_1_113BC(sizeof(M716_CROWD));
    if (crowd) {
        crowd = fn_1_3474(crowd);
    }
    if (scores->crowd != crowd) {
        M716_CROWD *old = scores->crowd;
        if (old) {
            ((M716_CROWD * (*)(M716_CROWD *, s16)) old->listener.vtbl[2])(old, 1);
        }
        scores->crowd = crowd;
    }
    board = fn_1_113BC(0x140);
    if (board) {
        board = fn_1_A114(board);
    }
    if (scores->board != board) {
        fn_1_A33C(scores->board, 1);
        scores->board = board;
    }
    M716_SETSTATE(scores, lbl_1_data_25C);
    if (words.data) {
        fn_1_114BC(words.data);
    }
    return scores;
}

M716_VECTOR *fn_1_4674(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_114BC(vec->data);
        }
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

M716_VECTOR *fn_1_4708(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_114BC(vec->data);
        }
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

M716_SCORES *fn_1_4794(M716_SCORES *scores, s16 del)
{
    if (scores) {
        scores->listener.vtbl = lbl_1_data_2C4;
        fn_1_AB10(scores->mic, 1);
        fn_1_1ABD4(&scores->disp1, -1);
        fn_1_1ABD4(&scores->disp0, -1);
        if (&scores->board) {
            fn_1_A33C(scores->board, 1);
        }
        if (&scores->crowd) {
            M716_CROWD *crowd = scores->crowd;
            if (crowd) {
                ((M716_CROWD * (*)(M716_CROWD *, s16)) crowd->listener.vtbl[2])(crowd, 1);
            }
        }
        if (&scores->host) {
            M716_HOST *host = scores->host;
            if (host) {
                ((M716_HOST * (*)(M716_HOST *, s16)) host->vtbl[7])(host, 1);
            }
        }
        fn_1_1B8EC(&scores->listener, 0);
        if (scores) {
            lbl_1_bss_4 = NULL;
        }
        if (del > 0) {
            fn_1_114BC(scores);
        }
    }
    return scores;
}

void fn_1_48C4(M716_SCORES *scores)
{
    if (fn_1_11274(&scores->state)) {
        M716_CALLPTMF1(scores->state, scores);
    }
    fn_1_ABC0(scores->mic);
}

void fn_1_4914(M716_SCORES *scores) { }

/* The mic object's fields the referee reads. */
#define M716_MIC_BUSY(mic) (*((u8 *)(mic) + 0x08))
#define M716_MIC_WORDS(mic) ((M716_VECTOR *)((u8 *)(mic) + 0x44))
#define M716_COUNT(ctr) (*(s32 *)(*(u8 **)((u8 *)(ctr) + 0x1C) + 0x10))

extern u32 lbl_1_data_268;
extern u32 lbl_1_data_26C;
extern char lbl_1_data_27C[];

const u16 lbl_1_rodata_1F0[4] = { 1, 2, 4, 8 };

M716_VECTOR *fn_1_5898(M716_VECTOR *vec, M716_VECTOR *src);
s32 *fn_1_5820(M716_VECTOR *vec, u32 i);

static inline M716_GPLAYER *M716_RosterAt(M716_ROSTER *roster, s32 i)
{
    return *(M716_GPLAYER **)fn_1_5820(&roster->players, i);
}

/* The turn steps. */
void fn_1_4918(M716_SCORES *scores)
{
    M716_ROSTER *roster = lbl_1_bss_2C;
    M716_GPLAYER *gp = M716_RosterAt(roster, scores->turn);
    M716_VECTOR a;
    M716_VECTOR b;
    M716_VECTOR c;
    void *counter;
    u8 *judge;
    void *panel;
    s16 charNo;
    M716_MICREQ req;
    s32 arg;

    a.cap = 0;
    a.size = 0;
    a.data = NULL;
    b.cap = 0;
    b.size = 0;
    b.data = NULL;
    c.cap = 0;
    c.size = 0;
    c.data = NULL;
    counter = lbl_1_bss_0;
    judge = (u8 *)lbl_1_bss_8;
    panel = lbl_1_bss_C;
    charNo = gp->charNo;
    switch (scores->step) {
        case 0:
            if (M716_MIC_BUSY(scores->mic) == 0) {
                fn_1_C30C(gp);
                fn_1_68E4(panel, charNo);
                fn_1_2E2C(scores->host);
                scores->step = 1;
            }
            break;
        case 1:
            if (roster->flag58[scores->turn] == 0) {
                fn_1_8820(counter, scores->turn);
                fn_1_2F34(scores->host, 1);
                b.size = 0;
                fn_1_1518(&b, (u32 *)b.data + b.size, 1, &lbl_1_data_268);
                fn_1_5898(M716_MIC_WORDS(scores->mic), &b);
                req.mode = 1;
                req.kind = 0;
                req.pads = lbl_1_rodata_1F0[GwPlayerConf[gp->no].padNo];
                req.time = 600;
                req.value = charNo;
                req.word = scores->names[scores->turn];
                fn_1_AD40(scores->mic, &req);
                fn_1_8CF4(counter, 0, scores->target[scores->turn], scores->limit);
                scores->step = 2;
            }
            break;
        case 2:
            if (M716_MIC_BUSY(scores->mic) == 0) {
                fn_1_67E0(panel, scores->turn);
                arg = scores->turn;
                fn_1_16438(1, 0, (s32)&arg, 0.0f);
                b.size = 0;
                fn_1_1518(&b, (u32 *)b.data + b.size, 1, &lbl_1_data_26C);
                fn_1_5898(M716_MIC_WORDS(scores->mic), &b);
                req.mode = 2;
                req.kind = 2;
                req.pads = lbl_1_rodata_1F0[GwPlayerConf[gp->no].padNo];
                req.time = 600;
                req.value = 0;
                req.word = lbl_1_data_27C;
                fn_1_AD40(scores->mic, &req);
                scores->step = 3;
            }
            break;
        case 3:
            if (M716_MIC_BUSY(scores->mic) == 0) {
                arg = scores->turn;
                fn_1_16438(1, 1, (s32)&arg, 0.0f);
                fn_1_2E2C(scores->host);
                scores->step = 4;
                fn_1_C5CC(gp);
            }
            break;
        case 4:
            if (M716_COUNT(counter) >= scores->limit) {
                scores->over = 1;
                arg = -1;
                fn_1_16438(1, 2, (s32)&arg, 0.0f);
                HuMCResponseGet();
            }
            break;
        case 5:
            if (!scores->shown && judge[0x15]) {
                fn_1_8E94(counter, scores->turn, scores->target[scores->turn]);
                HuAudFXPlay(0xE);
                scores->shown = 1;
            }
            if (--scores->timer < 0) {
                fn_1_166FC(1, 5, 0.0f);
                if (!scores->over) {
                    fn_1_C3C0(gp);
                    HuAudFXPlay(0x57E);
                    scores->step = 8;
                } else {
                    scores->step = 7;
                }
            }
            break;
        case 6:
            if (--scores->timer <= 240) {
                fn_1_C610(gp);
            }
            if (scores->timer < 0) {
                judge[0x16] = 0;
                fn_1_39AC(scores->crowd);
                fn_1_C3C0(gp);
                HuAudFXPlay(0x57E);
                scores->step = 8;
            }
            break;
        case 7:
            if (M716_MIC_BUSY(scores->mic) == 0) {
                fn_1_2E2C(scores->host);
                fn_1_C3C0(gp);
                HuAudFXPlay(0x57E);
                scores->step = 8;
            }
            break;
        case 8:
            if (roster->flag58[scores->turn] == 0) {
                scores->shown = 0;
                if (++scores->turn >= 4) {
                    M716_SETSTATE(scores, lbl_1_data_270);
                    fn_1_8820(counter, scores->turn);
                    scores->done = 1;
                } else {
                    M716_GPLAYER *next = M716_RosterAt(roster, scores->turn);
                    s32 nextChar = next->charNo;
                    fn_1_73F4(*(void **)((u8 *)counter + 0x1C));
                    fn_1_C30C(next);
                    fn_1_68E4(panel, nextChar);
                    scores->step = 1;
                }
            }
            break;
    }
    if (c.data) {
        fn_1_114BC(c.data);
    }
    if (b.data) {
        fn_1_114BC(b.data);
    }
    if (a.data) {
        fn_1_114BC(a.data);
    }
}

void fn_1_5064(M716_SCORES *scores) { }

void fn_1_5068(M716_SCORES *scores) { }

/* Event 2 on the first dispatcher: the game starts. */
void fn_1_506C(M716_SCORES *scores, M716_EVMSG *msg)
{
    M716_ROSTER *roster = lbl_1_bss_2C;
    M716_GPLAYER *gp = M716_RosterAt(roster, scores->turn);
    s32 charNo = (s16)gp->charNo;
    s32 pads = 0;
    s32 coms = 0;
    s32 i;
    M716_MICREQ req;

    for (i = 0; i < 4; i++) {
        if (roster->com[i] == 0) {
            M716_GPLAYER *p = M716_RosterAt(roster, i);
            pads |= lbl_1_rodata_1F0[GwPlayerConf[p->no].padNo];
        } else {
            coms++;
        }
    }
    if (coms == 4) {
        pads = 0xF;
    }
    fn_1_2F34(scores->host, 1);
    scores->turn = 0;
    scores->step = 0;
    req.mode = 0;
    req.kind = 0;
    req.pads = pads;
    req.time = 600;
    req.value = 0;
    req.word = lbl_1_data_27C;
    fn_1_AD40(scores->mic, &req);
    fn_1_73F4(*(void **)((u8 *)lbl_1_bss_0 + 0x1C));
    fn_1_988C(lbl_1_bss_8);
    M716_SETSTATE(scores, lbl_1_data_2A8);
}

static inline s32 M716_ToHundredths(s32 frames)
{
    return (frames * 100) / 60;
}

/* Event 3 on the first dispatcher: the closest counts to each target win. */
void fn_1_5264(M716_SCORES *scores, M716_EVMSG *msg)
{
    s32 bestVal = 60000;
    s32 best = 60000;
    M716_ROSTER *roster = lbl_1_bss_2C;
    s32 limit = M716_ToHundredths(scores->limit);
    s32 i;

    for (i = 0; i < 4; i++) {
        s32 count = roster->val5C[i];
        s32 v = M716_ToHundredths(count);
        s32 t = M716_ToHundredths(scores->target[i]);
        s32 d = (v - t < 0) ? -(v - t) : (v - t);
        if (v != limit && best >= d) {
            bestVal = v;
            best = d;
        }
    }
    for (i = 0; i < 4; i++) {
        s32 count = roster->val5C[i];
        s32 v = M716_ToHundredths(count);
        s32 t = M716_ToHundredths(scores->target[i]);
        s32 d = (v - t < 0) ? -(v - t) : (v - t);
        if (v != limit && d == best) {
            M716_GPLAYER *gp = M716_RosterAt(roster, i);
            gp->flag60 = 1;
            scores->win[i] = 1;
        }
    }
    M716_SETSTATE(scores, lbl_1_data_2B4);
}

/* Event 4 on the first dispatcher: the winners cheer. */
void fn_1_54B4(M716_SCORES *scores, M716_EVMSG *msg)
{
    void *counter = lbl_1_bss_0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (scores->win[i] == 1) {
            fn_1_8B1C(counter, i);
        }
    }
}

extern u32 lbl_1_data_2C0;

/* Event 2 on the second dispatcher: the player stopped the count (1) or called too early (-1). */
void fn_1_5528(M716_SCORES *scores, M716_EVMSG *msg)
{
    M716_VECTOR words;
    s32 result;
    M716_ROSTER *roster;
    M716_GPLAYER *gp;
    M716_MICREQ req;

    if (scores->step == 4) {
        words.cap = 0;
        words.size = 0;
        words.data = NULL;
        result = **(s32 **)((u8 *)msg + 8);
        roster = lbl_1_bss_2C;
        gp = M716_RosterAt(roster, scores->turn);
        scores->timer = 120;
        if (result == 1) {
            fn_1_C474(gp);
        } else if (result == -1) {
            M716_GPLAYER *p;
            fn_1_2F34(scores->host, 1);
            words.size = 0;
            fn_1_1518(&words, (u32 *)words.data + words.size, 1, &lbl_1_data_2C0);
            fn_1_5898(M716_MIC_WORDS(scores->mic), &words);
            p = M716_RosterAt(roster, scores->turn);
            req.mode = 0;
            req.kind = 1;
            req.pads = lbl_1_rodata_1F0[GwPlayerConf[p->no].padNo];
            req.time = 300;
            req.value = 0;
            req.word = lbl_1_data_27C;
            fn_1_AD40(scores->mic, &req);
            fn_1_C4F4(gp);
        }
        fn_1_C574(gp);
        fn_1_988C(lbl_1_bss_8);
        scores->step = 5;
        if (words.data) {
            fn_1_114BC(words.data);
        }
    }
}

/* Event 3 on the second dispatcher: the crowd waves; on 2 the board lights up. */
void fn_1_573C(M716_SCORES *scores, M716_EVMSG *msg)
{
    s32 kind = **(s32 **)((u8 *)msg + 8);
    fn_1_38E0(scores->crowd);
    if (kind == 2) {
        fn_1_A3A0(scores->board);
    }
    scores->timer = 300;
    scores->step = 6;
}

/* The computer stopped the count. */
void fn_1_57A8(M716_SCORES *scores)
{
    M716_ROSTER *roster = lbl_1_bss_2C;
    M716_GPLAYER *gp = M716_RosterAt(roster, scores->turn);
    fn_1_C474(gp);
    *((u8 *)scores->mic + 0x14) = 1;
}

s32 *fn_1_5820(M716_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M716_STDERR, "vector::at index out of range");
        fn_800F6464();
    }
    return (s32 *)vec->data + i;
}

void fn_1_5980(M716_VECTOR *vec, u32 *first, u32 *last, u8 *tag);

M716_VECTOR *fn_1_5898(M716_VECTOR *vec, M716_VECTOR *src)
{
    u8 tag;

    if (vec != src) {
        fn_1_5980(vec, src->data, (u32 *)src->data + src->size, &tag);
    }
    return vec;
}

extern void *lbl_1_data_32C[];

M716_PTMFHANDLER *fn_1_5914(M716_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_32C;
        if (handler) {
            handler->vtbl = lbl_1_data_AC;
        }
        if (del > 0) {
            fn_1_114BC(handler);
        }
    }
    return handler;
}

void fn_1_5980(M716_VECTOR *vec, u32 *first, u32 *last, u8 *tag)
{
    u32 num = last - first;
    u32 *dst;
    u32 *src;

    if (num > vec->cap) {
        if (num > 0x3FFFFFFF) {
            fprintf(M716_STDERR, "vector::assign length error\n");
            fn_800F6464();
        }
        vec->size = 0;
        if (vec->data) {
            fn_1_114BC(vec->data);
            vec->data = NULL;
            vec->cap = 0;
        }
        vec->data = fn_1_113BC(num * 4);
        if (vec->data == NULL) {
            fprintf(M716_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        vec->cap = num;
    }
    for (dst = vec->data, src = first; src < last;) {
        *dst++ = *src++;
    }
    vec->size = num;
}

struct M716_BOARD_s **fn_1_5B1C(struct M716_BOARD_s **owner, s16 del)
{
    if (owner) {
        fn_1_A33C(*owner, 1);
        if (del > 0) {
            fn_1_114BC(owner);
        }
    }
    return owner;
}

M716_CROWD **fn_1_5B74(M716_CROWD **owner, s16 del)
{
    if (owner) {
        M716_CROWD *crowd = *owner;
        if (crowd) {
            ((M716_CROWD * (*)(M716_CROWD *, s16)) crowd->listener.vtbl[2])(crowd, 1);
        }
        if (del > 0) {
            fn_1_114BC(owner);
        }
    }
    return owner;
}

M716_HOST **fn_1_5BF0(M716_HOST **owner, s16 del)
{
    if (owner) {
        M716_HOST *host = *owner;
        if (host) {
            ((M716_HOST * (*)(M716_HOST *, s16)) host->vtbl[7])(host, 1);
        }
        if (del > 0) {
            fn_1_114BC(owner);
        }
    }
    return owner;
}

void *fn_1_5C6C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_4 = NULL;
        if (del > 0) {
            fn_1_114BC(obj);
        }
    }
    return obj;
}

void fn_1_5CC8(M716_EVDISPATCH *disp, M716_BOUND *bound, s32 key)
{
    M716_PTMFHANDLER *handler = fn_1_113BC(sizeof(M716_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_AC;
        handler->vtbl = lbl_1_data_32C;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1AD14(disp, (M716_EVHANDLER *)handler, key);
}

void fn_1_5D78(M716_PTMFHANDLER *handler, M716_EVMSG *msg)
{
    M716_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

M716_PTMF lbl_1_data_1D8 = { 0, -1, fn_1_3EB0 };
void *lbl_1_data_1E4[5] = { NULL, NULL, fn_1_3EFC, fn_1_3E64, NULL };
char lbl_1_data_1F8[] = "7";
char lbl_1_data_1FA[] = "8";
char lbl_1_data_1FC[] = "9";
char lbl_1_data_1FE[] = "10";
char lbl_1_data_201[] = "11";
char *lbl_1_data_204[5] = { lbl_1_data_1F8, lbl_1_data_1FA, lbl_1_data_1FC, lbl_1_data_1FE, lbl_1_data_201 };
s32 lbl_1_data_218 = 1200;
M716_PTMF lbl_1_data_21C = { 0, -1, fn_1_506C };
M716_PTMF lbl_1_data_228 = { 0, -1, fn_1_5264 };
M716_PTMF lbl_1_data_234 = { 0, -1, fn_1_54B4 };
M716_PTMF lbl_1_data_240 = { 0, -1, fn_1_5528 };
M716_PTMF lbl_1_data_24C = { 0, -1, fn_1_573C };
u32 lbl_1_data_258 = 0x270002;
M716_PTMF lbl_1_data_25C = { 0, -1, fn_1_4914 };
u32 lbl_1_data_268 = 0x270000;
u32 lbl_1_data_26C = 0x270003;
M716_PTMF lbl_1_data_270 = { 0, -1, fn_1_4914 };
char lbl_1_data_27C[8] = "dummy";
M716_PTMF lbl_1_data_2A8 = { 0, -1, fn_1_4918 };
M716_PTMF lbl_1_data_2B4 = { 0, -1, fn_1_5064 };
u32 lbl_1_data_2C0 = 0x270001;
void *lbl_1_data_2C4[4] = { NULL, NULL, fn_1_4794, fn_1_48C4 };
void *lbl_1_data_32C[4] = { NULL, NULL, fn_1_5914, fn_1_5D78 };

/* ---- part 4: mic panel, counter display, player tags, counter (5DC4-9518) ---- */

/* The mic panel (0x58, lbl_1_bss_C, event id 2): a model whose motion frame shows whose
 * turn it is, and the two mic contexts (the number words). */

extern void *lbl_1_data_39C[];
extern M716_PTMF lbl_1_data_360;
extern M716_PTMF lbl_1_data_36C;
extern M716_PTMF lbl_1_data_378;
extern M716_PTMF lbl_1_data_384;
extern M716_PTMF lbl_1_data_390;



const M716_PATH20 lbl_1_rodata_254 = { "/mic/ctx/m716_words" };
const M716_PATH21 lbl_1_rodata_268 = { "/mic/ctx/m716_words2" };

/* Frame of the panel motion per character. */
const float lbl_1_rodata_218[15] = { 50.0f, 65.0f, 100.0f, 45.0f, 45.0f, 100.0f, 100.0f, 0.0f, 20.0f, 0.0f, 70.0f, 20.0f, 50.0f, 50.0f, 50.0f };

void fn_1_6FB0(M716_EVDISPATCH *disp, M716_BOUND *bound, s32 key);
void fn_1_6B38(M716_VECTOR *vec, s16 *pos, s32 num, s16 *value);

static inline void M716_PanelBind(M716_EVDISPATCH *disp, M716_PTMF *ptmf, void *obj, s32 key)
{
    M716_BOUND bound;
    bound.ptmf = *ptmf;
    bound.obj = obj;
    fn_1_6FB0(disp, &bound, key);
}

M716_PANEL *fn_1_5DC4(M716_PANEL *panel)
{
    M716_PATH20 path;
    M716_PATH21 path2;
    s16 ctx;
    s16 lang;
    s16 id;
    M716_MODEL *model;

    lbl_1_bss_C = panel;
    fn_1_1B810(&panel->listener, 2);
    fn_1_1F3D4(&panel->model, 0x5F0001);
    panel->listener.vtbl = lbl_1_data_39C;
    panel->frame = 0;
    panel->asking = 0;
    fn_1_1AB40(&panel->disp0, 0);
    fn_1_1AB40(&panel->disp1, 1);
    panel->contexts.cap = 0;
    panel->contexts.size = 0;
    panel->contexts.data = NULL;
    M716_PanelBind(&panel->disp0, &lbl_1_data_360, panel, 3);
    M716_PanelBind(&panel->disp1, &lbl_1_data_36C, panel, 1);
    path = lbl_1_rodata_254;
    path2 = lbl_1_rodata_268;
    lang = HuMCInit(0);
    HuMCSelWinCreate(-10001.0f, -10002.0f);
    ctx = HuMCContextCreate(path.str);
    fn_1_6B38(&panel->contexts, (s16 *)panel->contexts.data + panel->contexts.size, 1, &ctx);
    ctx = HuMCContextCreate(path2.str);
    fn_1_6B38(&panel->contexts, (s16 *)panel->contexts.data + panel->contexts.size, 1, &ctx);
    HuMCSessionSet(0);
    M716_SETSTATE(panel, lbl_1_data_378);
    panel->pos.x = 0.0f;
    panel->pos.y = 0.0f;
    panel->pos.z = -50.0f;
    fn_1_1F9A0(&panel->model, &panel->pos);
    fn_1_1FC14(&panel->model, 4);
    fn_1_202D8(&panel->model);
    model = &panel->model;
    id = model->id;
    fn_1_1F880(&panel->model, 0x40000002);
    Hu3DMotionTimeSet(id, 50.0f);
    panel->speed = 2;
    panel->frame = 100.0f / panel->speed;
    return panel;
}

M716_VECTOR *fn_1_62B4(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_114BC(vec->data);
        }
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

M716_VECTOR *fn_1_6348(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_114BC(vec->data);
        }
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

M716_PANEL *fn_1_63D4(M716_PANEL *panel, s16 del)
{
    if (panel) {
        panel->listener.vtbl = lbl_1_data_39C;
        HuMCClose();
        if (&panel->contexts && &panel->contexts && &panel->contexts && panel->contexts.data) {
            fn_1_114BC(panel->contexts.data);
        }
        fn_1_1ABD4(&panel->disp1, -1);
        fn_1_1ABD4(&panel->disp0, -1);
        if (&panel->model && &panel->model) {
            fn_1_1F838(&panel->model, -1);
        }
        fn_1_1B8EC(&panel->listener, 0);
        if (panel) {
            lbl_1_bss_C = NULL;
        }
        if (del > 0) {
            fn_1_114BC(panel);
        }
    }
    return panel;
}

/* What a mic response looks like to the callbacks below. */

/* The first player's word was heard: start the count. */
void fn_1_64EC(M716_MICRESP *resp)
{
    s32 one;

    if (resp->error == 0 && resp->valid != 0) {
        if ((HuMCProbe(0) == 0 || HuMCProbe(1) != 0) ? HuMCButtonGet() == 0 : HuMCButtonGet() != 0) {
            if (*resp->word == 0) {
                one = 1;
                fn_1_16438(1, 2, (s32)&one, 0.0f);
                HuMCResponseGet();
            }
        }
    }
}

/* The stop word was heard: stop the count. */
void fn_1_659C(M716_MICRESP *resp)
{
    if (resp->error == 0 && resp->valid != 0) {
        M716_SCORES *scores = lbl_1_bss_4;
        if ((HuMCProbe(0) == 0 || HuMCProbe(1) != 0) ? HuMCButtonGet() == 0 : HuMCButtonGet() != 0) {
            if (*resp->word == 0) {
                fn_1_57A8(scores);
                HuMCResponseGet();
            }
        }
    }
}

void fn_1_665C(M716_PANEL *panel)
{
    if (fn_1_11274(&panel->state)) {
        M716_CALLPTMF1(panel->state, panel);
    }
}

void fn_1_66A4(M716_PANEL *panel) { }

void fn_1_66A8(M716_PANEL *panel) { }

/* Event 3: the mic is put away. */
void fn_1_66AC(M716_PANEL *panel, M716_EVMSG *msg)
{
    HuMCSessionClose();
    HuMCSelWinKill();
    HuMCListenerKill();
}

/* Event 1: asks the player whose turn it is for the start word. */
void fn_1_66D4(M716_PANEL *panel, M716_EVMSG *msg)
{
    s32 no = **(s32 **)((u8 *)msg + 8);
    M716_ROSTER *roster = lbl_1_bss_2C;
    M716_GPLAYER *gp;
    s16 pad;

    panel->asking = 0;
    HuMCResponseGet();
    if (roster->com[no] == 0) {
        HuMCContextCallbackSet(*(s16 *)panel->contexts.data, (HUMC_CONTEXT_CALLBACK)fn_1_64EC);
    }
    gp = M716_RosterAt(roster, no);
    pad = GwPlayerConf[gp->no].padNo;
    HuMCSessionSet(pad);
    HuMCSelWinItemSet(0x2D0002, 1, pad);
    M716_SETSTATE(panel, lbl_1_data_384);
}

/* Asks the player for the stop word. */
void fn_1_67E0(M716_PANEL *panel, s32 no)
{
    M716_ROSTER *roster = lbl_1_bss_2C;
    M716_GPLAYER *gp;
    s16 pad;

    if (roster->com[no] == 0) {
        HuMCContextCallbackSet(((s16 *)panel->contexts.data)[1], (HUMC_CONTEXT_CALLBACK)fn_1_659C);
    }
    panel->asking = 1;
    gp = M716_RosterAt(roster, no);
    pad = GwPlayerConf[gp->no].padNo;
    HuMCSessionSet(pad);
    HuMCSelWinItemSet(0x2D0003, 1, pad);
    M716_SETSTATE(panel, lbl_1_data_390);
}

/* Turns the panel to the character's frame. */
void fn_1_68E4(M716_PANEL *panel, s32 charNo)
{
    s32 frame = lbl_1_rodata_218[charNo] / panel->speed;
    M716_MODEL *model;
    s16 id;

    if (panel->frame != frame) {
        model = &panel->model;
        id = model->id;
        fn_1_1F8B8(&panel->model, 0x40000002);
        if (panel->frame > frame) {
            fn_1_1F880(&panel->model, 0x40000004);
            Hu3DMotionStartEndSet(id, frame, panel->frame);
        } else {
            fn_1_1F8B8(&panel->model, 0x40000004);
            Hu3DMotionStartEndSet(id, panel->frame, frame);
        }
        Hu3DMotionTimeSet(id, panel->frame);
        panel->frame = frame;
    }
}

M716_VECTOR *fn_1_6AB4(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec->data) {
            fn_1_114BC(vec->data);
        }
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

void fn_1_6B38(M716_VECTOR *vec, s16 *pos, s32 num, s16 *value)
{
    M716_VectorInsert(vec, pos, num, value, sizeof(s16), 0x7FFFFFFF);
}

extern void *lbl_1_data_404[];

M716_PTMFHANDLER *fn_1_6EE8(M716_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_404;
        if (handler) {
            handler->vtbl = lbl_1_data_AC;
        }
        if (del > 0) {
            fn_1_114BC(handler);
        }
    }
    return handler;
}

void *fn_1_6F54(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_C = NULL;
        if (del > 0) {
            fn_1_114BC(obj);
        }
    }
    return obj;
}

void fn_1_6FB0(M716_EVDISPATCH *disp, M716_BOUND *bound, s32 key)
{
    M716_PTMFHANDLER *handler = fn_1_113BC(sizeof(M716_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_AC;
        handler->vtbl = lbl_1_data_404;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1AD14(disp, (M716_EVHANDLER *)handler, key);
}

void fn_1_7060(M716_PTMFHANDLER *handler, M716_EVMSG *msg)
{
    M716_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

ANIMDATA *fn_1_70AC(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(anim);
    return anim;
}

/* The count shown on the big board (0x34): four digits (tenths of seconds), the target's
 * tens and ones, and the separators, as texture banks on the board model. */

extern void *lbl_1_data_5D0[];
extern char *lbl_1_data_440[10];

static inline M716_DISPLAY *M716_DisplayInit(M716_DISPLAY *disp)
{
    M716_FACTORY *factory;
    void *data;
    s16 id;
    s32 i;

    fn_1_1B810(&disp->listener, 4);
    disp->listener.vtbl = lbl_1_data_5D0;
    disp->count = 0;
    disp->from = 0;
    disp->to = 0;
    disp->running = 0;
    factory = lbl_1_bss_18;
    data = HuDataSelHeapReadNum(0x5F0006, HU_MEMNUM_OVL, HEAP_MODEL);
    id = factory->bg0->id;
    for (i = 0; i < 10; i++) {
        disp->anims[i] = Hu3DAnimCreate(data, id, lbl_1_data_440[i]);
    }
    for (i = 0; i < 4; i++) {
        Hu3DAnimBankSet(disp->anims[i], 10);
    }
    Hu3DAnimBankSet(disp->anims[8], 13);
    Hu3DAnimBankSet(disp->anims[4], 12);
    Hu3DAnimBankSet(disp->anims[5], 10);
    Hu3DAnimBankSet(disp->anims[6], 10);
    Hu3DAnimBankSet(disp->anims[7], 10);
    Hu3DAnimBankSet(disp->anims[9], 16);
    return disp;
}

M716_DISPLAY *fn_1_70F8(M716_DISPLAY *disp)
{
    return M716_DisplayInit(disp);
}

M716_DISPLAY *fn_1_7258(M716_DISPLAY *disp, s16 del)
{
    if (disp) {
        disp->listener.vtbl = lbl_1_data_5D0;
        fn_1_1B8EC(&disp->listener, 0);
        if (del > 0) {
            fn_1_114BC(disp);
        }
    }
    return disp;
}

/* Sets the count's start, target and limit. */
void fn_1_72BC(M716_DISPLAY *disp, s32 *from, s32 *target, s32 *to)
{
    s32 sec;
    s32 tens;
    s32 ones;

    disp->from = *from;
    disp->to = *to;
    sec = *target / 60;
    tens = sec / 10;
    ones = sec - tens * 10;
    if (tens == 1) {
        Hu3DAnimBankSet(disp->anims[4], 11);
    } else {
        Hu3DAnimBankSet(disp->anims[4], 12);
    }
    Hu3DAnimBankSet(disp->anims[5], ones);
    Hu3DAnimBankSet(disp->anims[6], 0);
    Hu3DAnimBankSet(disp->anims[7], 0);
    Hu3DAnimBankSet(disp->anims[9], 13);
}

void fn_1_73F4(M716_DISPLAY *disp);

void fn_1_73BC(M716_DISPLAY *disp)
{
    disp->running = 0;
    fn_1_73F4(disp);
}

static inline void M716_DisplayClear(M716_DISPLAY *disp)
{
    s32 i;

    disp->count = 0;
    for (i = 0; i < 4; i++) {
        Hu3DAnimBankSet(disp->anims[i], 0);
    }
    Hu3DAnimBankSet(disp->anims[8], 13);
    Hu3DAnimBankSet(disp->anims[4], 12);
    Hu3DAnimBankSet(disp->anims[5], 0);
    Hu3DAnimBankSet(disp->anims[6], 0);
    Hu3DAnimBankSet(disp->anims[7], 0);
    Hu3DAnimBankSet(disp->anims[9], 13);
}

/* Clears the count. */
void fn_1_73F4(M716_DISPLAY *disp)
{
    M716_DisplayClear(disp);
}

void fn_1_749C(M716_DISPLAY *disp) { }

static inline void M716_Digits(s32 value, s32 *digits)
{
    s32 div = 1000;
    s32 i;

    for (i = 0; i < 4; i++) {
        digits[i] = value / div;
        value -= div * digits[i];
        div /= 10;
    }
}

/* Counts one frame towards the limit; TRUE once it gets there. */
static inline u8 M716_DisplayTick(M716_DISPLAY *disp)
{
    u8 done = 0;
    s32 digits[4];
    s32 i;

    if (!disp->running) {
        return 0;
    }
    if (disp->from <= disp->to) {
        if (disp->count++ >= disp->to) {
            done = 1;
        }
    } else {
        if (--disp->count <= disp->to) {
            done = 1;
        }
    }
    M716_Digits((disp->count * 100) / 60, digits);
    for (i = 0; i < 4; i++) {
        Hu3DAnimBankSet(disp->anims[i], digits[i]);
    }
    return done;
}

u8 fn_1_74A0(M716_DISPLAY *disp)
{
    return M716_DisplayTick(disp);
}

/* A player's tag under the board (0x20): their difference from the target, and their icon. */

extern void *lbl_1_data_5C0[];
extern char *lbl_1_data_4E0[24];
extern char *lbl_1_data_558[4];

static inline M716_TAG *M716_TagInit(M716_TAG *tag, s32 no, s16 charNo, s16 modelId, HuVecF *pos)
{
    void *data;
    s16 icon;
    HuVecF p;
    M716_MODEL *model;
    M716_FACTORY *factory;
    s32 i;

    fn_1_1B810(&tag->listener, 4);
    tag->listener.vtbl = lbl_1_data_5C0;
    tag->model = NULL;
    factory = lbl_1_bss_18;
    data = HuDataSelHeapReadNum(0x5F0006, HU_MEMNUM_OVL, HEAP_MODEL);
    for (i = 0; i < 6; i++) {
        tag->anims[i] = Hu3DAnimCreate(data, modelId, lbl_1_data_4E0[no * 6 + i]);
    }
    data = HuDataSelHeapReadNum(0x5F000A, HU_MEMNUM_OVL, HEAP_MODEL);
    icon = Hu3DAnimCreate(data, modelId, lbl_1_data_558[no]);
    Hu3DAnimBankSet(icon, charNo);
    for (i = 0; i < 4; i++) {
        Hu3DAnimBankSet(tag->anims[i], 10);
    }
    Hu3DAnimBankSet(tag->anims[4], 17);
    Hu3DAnimBankSet(tag->anims[5], 16);
    p = *pos;
    model = fn_1_113BC(sizeof(M716_MODEL));
    if (model) {
        model = fn_1_1F3D4(model, 0x5F000E);
    }
    if (tag->model != model) {
        M716_MODEL *old = tag->model;
        if (old) {
            if (old) {
                fn_1_1F838(old, -1);
            }
            fn_1_114BC(old);
        }
        tag->model = model;
    }
    fn_1_1FC14(tag->model, 2);
    fn_1_1F9A0(tag->model, &p);
    fn_1_1F880(tag->model, 0x40000002);
    return tag;
}

M716_TAG *fn_1_75F4(M716_TAG *tag, s32 no, s16 charNo, s16 modelId, HuVecF *pos)
{
    return M716_TagInit(tag, no, charNo, modelId, pos);
}

M716_TAG *fn_1_7810(M716_TAG *tag, s16 del)
{
    if (tag) {
        tag->listener.vtbl = lbl_1_data_5C0;
        if (&tag->model) {
            M716_MODEL *model = tag->model;
            if (model) {
                if (model) {
                    fn_1_1F838(model, -1);
                }
                fn_1_114BC(model);
            }
        }
        fn_1_1B8EC(&tag->listener, 0);
        if (del > 0) {
            fn_1_114BC(tag);
        }
    }
    return tag;
}

void fn_1_78B0(M716_TAG *tag) { }

static inline void M716_TagShow(M716_TAG *tag, s32 diff, u8 over)
{
    s32 digits[4];
    s32 i;

    if (!over) {
        M716_Digits((s32)fabs(diff), digits);
        for (i = 0; i < 4; i++) {
            Hu3DAnimBankSet(tag->anims[i], digits[i]);
        }
        Hu3DAnimBankSet(tag->anims[5], 13);
        if (diff > 0) {
            Hu3DAnimBankSet(tag->anims[4], 14);
        } else if (diff < 0) {
            Hu3DAnimBankSet(tag->anims[4], 15);
        }
    } else {
        for (i = 0; i < 4; i++) {
            Hu3DAnimBankSet(tag->anims[i], 15);
        }
    }
}

/* Shows the difference from the target, or dashes when the count ran over. */
void fn_1_78B4(M716_TAG *tag, s32 diff, u8 over)
{
    M716_TagShow(tag, diff, over);
}

static inline void M716_TagMotion(M716_TAG *tag, s32 start, s32 end)
{
    s16 id = tag->model->id;
    Hu3DMotionStartEndSet(id, start, end);
    fn_1_1F8B8(tag->model, 0x40000002);
}

/* Plays the tag's motion between two frames. */
void fn_1_7A38(M716_TAG *tag, s32 start, s32 end)
{
    M716_TagMotion(tag, start, end);
}

/* The counter (0x5C, lbl_1_bss_0, event id 3): the board, the count and the four tags. */


extern void *lbl_1_data_5B0[];
extern M716_PTMF lbl_1_data_568;
extern M716_PTMF lbl_1_data_574;
extern M716_PTMF lbl_1_data_580;
extern M716_PTMF lbl_1_data_58C;
extern M716_PTMF lbl_1_data_598;
extern M716_PTMF lbl_1_data_5A4;

const M716_TAGPOS lbl_1_rodata_2B0 = { { { 0.0f, 0.0f, 0.0f }, { -75.076f, 0.0f, 0.0f }, { -150.0635f, 0.0f, 0.0f }, { -225.18521f, 0.0f, 0.0f } } };

void fn_1_93B0(M716_EVDISPATCH *disp, M716_BOUND *bound, s32 key);
void fn_1_92A4(M716_TAG **slot);
M716_TAG **fn_1_9228(M716_TAG **slot, s16 del);

static inline void M716_CounterBind(M716_EVDISPATCH *disp, M716_PTMF *ptmf, void *obj, s32 key)
{
    M716_BOUND bound;
    bound.ptmf = *ptmf;
    bound.obj = obj;
    fn_1_93B0(disp, &bound, key);
}

M716_COUNTER *fn_1_7AF0(M716_COUNTER *counter)
{
    M716_DISPLAY *disp;
    M716_MODEL *model;
    M716_ROSTER *roster;
    M716_TAGPOS pos;
    M716_GPLAYER *gp;
    M716_TAG *tag;
    s16 charNo;
    s32 i;

    lbl_1_bss_0 = counter;
    fn_1_1B810(&counter->listener, 3);
    counter->listener.vtbl = lbl_1_data_5B0;
    counter->start = 0;
    counter->limit = 0;
    counter->display = NULL;
    __construct_array(counter->tags, (void *)fn_1_92A4, (void *)fn_1_9228, 4, 4);
    counter->board = NULL;
    counter->stopped = 0;
    counter->se = -1;
    fn_1_1AB40(&counter->disp0, 0);
    fn_1_1AB40(&counter->disp1, 1);
    M716_CounterBind(&counter->disp0, &lbl_1_data_568, counter, 2);
    M716_CounterBind(&counter->disp0, &lbl_1_data_574, counter, 3);
    M716_CounterBind(&counter->disp1, &lbl_1_data_580, counter, 1);
    M716_CounterBind(&counter->disp1, &lbl_1_data_58C, counter, 2);
    disp = fn_1_113BC(sizeof(M716_DISPLAY));
    if (disp) {
        disp = M716_DisplayInit(disp);
    }
    if (counter->display != disp) {
        M716_DISPLAY *old = counter->display;
        if (old) {
            ((M716_DISPLAY * (*)(M716_DISPLAY *, s16)) old->listener.vtbl[2])(old, 1);
        }
        counter->display = disp;
    }
    model = fn_1_113BC(sizeof(M716_MODEL));
    if (model) {
        model = fn_1_1F3D4(model, 0x5F0009);
    }
    if (counter->board != model) {
        M716_MODEL *old = counter->board;
        if (old) {
            if (old) {
                fn_1_1F838(old, -1);
            }
            fn_1_114BC(old);
        }
        counter->board = model;
    }
    fn_1_1FC14(counter->board, 2);
    fn_1_20400(counter->board);
    fn_1_1F880(counter->board, 0x40000002);
    roster = lbl_1_bss_2C;
    pos = lbl_1_rodata_2B0;
    for (i = 0; i < 4; i++) {
        gp = M716_RosterAt(roster, i);
        charNo = gp->charNo;
        tag = fn_1_113BC(sizeof(M716_TAG));
        if (tag) {
            tag = M716_TagInit(tag, i, charNo, counter->board->id, &pos.pos[i]);
        }
        if (counter->tags[i] != tag) {
            M716_TAG *old = counter->tags[i];
            if (old) {
                ((M716_TAG * (*)(M716_TAG *, s16)) old->listener.vtbl[2])(old, 1);
            }
            counter->tags[i] = tag;
        }
    }
    for (i = 0; i < 4; i++) {
        counter->shown[i] = 0;
    }
    M716_SETSTATE(counter, lbl_1_data_598);
    return counter;
}

M716_COUNTER *fn_1_849C(M716_COUNTER *counter, s16 del)
{
    if (counter) {
        counter->listener.vtbl = lbl_1_data_5B0;
        fn_1_1ABD4(&counter->disp1, -1);
        fn_1_1ABD4(&counter->disp0, -1);
        if (&counter->board) {
            M716_MODEL *model = counter->board;
            if (model) {
                if (model) {
                    fn_1_1F838(model, -1);
                }
                fn_1_114BC(model);
            }
        }
        __destroy_arr(counter->tags, (void *)fn_1_9228, 4, 4);
        if (&counter->display) {
            M716_DISPLAY *disp = counter->display;
            if (disp) {
                ((M716_DISPLAY * (*)(M716_DISPLAY *, s16)) disp->listener.vtbl[2])(disp, 1);
            }
        }
        fn_1_1B8EC(&counter->listener, 0);
        if (counter) {
            lbl_1_bss_0 = NULL;
        }
        if (del > 0) {
            fn_1_114BC(counter);
        }
    }
    return counter;
}

void fn_1_85C0(M716_COUNTER *counter)
{
    if (fn_1_11274(&counter->state)) {
        M716_CALLPTMF1(counter->state, counter);
    }
    if (M716_DisplayTick(counter->display)) {
        counter->display->running = 0;
    }
}

void fn_1_8754(M716_COUNTER *counter) { }

/* Counting: three seconds in, the judge starts watching. */
void fn_1_8758(M716_COUNTER *counter)
{
    if (counter->display->running && counter->display->count >= 180 && !counter->stopped) {
        if (counter->se != -1) {
            HuAudFXStop(counter->se);
        }
        counter->se = -1;
        fn_1_166FC(1, 4, 0.0f);
        fn_1_9940(lbl_1_bss_8);
        counter->stopped = 1;
    }
}

/* Moves the highlight from the previous player's tag to this one's. */
void fn_1_8820(M716_COUNTER *counter, s32 no)
{
    if (no == 0) {
        M716_TagMotion(counter->tags[no], 0, 12);
    } else if (no == 4) {
        M716_TagMotion(counter->tags[no - 1], 12, 24);
    } else {
        M716_TagMotion(counter->tags[no - 1], 12, 24);
        M716_TagMotion(counter->tags[no], 0, 12);
    }
}

/* Flashes a winner's tag. */
void fn_1_8B1C(M716_COUNTER *counter, s32 no)
{
    M716_TagMotion(counter->tags[no], 0, 12);
}

void fn_1_8BE4(M716_COUNTER *counter, M716_EVMSG *msg) { }

void fn_1_8BE8(M716_COUNTER *counter, M716_EVMSG *msg) { }

/* Event 1 on the second dispatcher: the count starts. */
void fn_1_8BEC(M716_COUNTER *counter, M716_EVMSG *msg)
{
    M716_SETSTATE(counter, lbl_1_data_5A4);
    counter->se = HuAudFXPlay(0x579);
    counter->stopped = 0;
    counter->display->running = 1;
}

/* Event 2 on the second dispatcher: the count stops. */
void fn_1_8C88(M716_COUNTER *counter, M716_EVMSG *msg)
{
    counter->display->running = 0;
    if (counter->se != -1) {
        HuAudFXStop(counter->se);
    }
    counter->se = -1;
    counter->stopped = 1;
}

/* Sets up the count for a turn. */
void fn_1_8CF4(M716_COUNTER *counter, s32 start, s32 target, s32 limit)
{
    M716_DISPLAY *disp;

    counter->start = start;
    counter->target = target;
    counter->limit = limit;
    M716_DisplayClear(counter->display);
    disp = counter->display;
    disp->from = counter->start;
    disp->to = counter->limit;
    {
        s32 sec = counter->target / 60;
        s32 tens = sec / 10;
        s32 ones = sec - tens * 10;
        if (tens == 1) {
            Hu3DAnimBankSet(disp->anims[4], 11);
        } else {
            Hu3DAnimBankSet(disp->anims[4], 12);
        }
        Hu3DAnimBankSet(disp->anims[5], ones);
        Hu3DAnimBankSet(disp->anims[6], 0);
        Hu3DAnimBankSet(disp->anims[7], 0);
        Hu3DAnimBankSet(disp->anims[9], 13);
    }
}

/* Shows a player's result: event 3 says 2 for an exact stop, 1 for one within a tenth. */
void fn_1_8E94(M716_COUNTER *counter, s32 no, s32 target)
{
    s32 t;
    s32 count;
    s32 diff;
    u8 over;
    s32 result;

    if (counter->shown[no] != 1) {
        t = (target * 100) / 60;
        count = counter->display->count;
        diff = (count * 100) / 60 - t;
        over = 0;
        if (count >= counter->limit) {
            over = 1;
        }
        result = 0;
        if (diff == 0) {
            result = 2;
            fn_1_16438(1, 3, (s32)&result, 0.0f);
        } else if (fabs(diff) < 10.0 && fabs(diff) > -10.0) {
            result = 1;
            fn_1_16438(1, 3, (s32)&result, 0.0f);
        }
        M716_TagShow(counter->tags[no], diff, over);
        counter->shown[no] = 1;
    }
}

M716_MODEL **fn_1_91AC(M716_MODEL **slot, s16 del)
{
    if (slot) {
        M716_MODEL *model = *slot;
        if (model) {
            if (model) {
                fn_1_1F838(model, -1);
            }
            fn_1_114BC(model);
        }
        if (del > 0) {
            fn_1_114BC(slot);
        }
    }
    return slot;
}

M716_TAG **fn_1_9228(M716_TAG **slot, s16 del)
{
    if (slot) {
        M716_TAG *tag = *slot;
        if (tag) {
            ((M716_TAG * (*)(M716_TAG *, s16)) tag->listener.vtbl[2])(tag, 1);
        }
        if (del > 0) {
            fn_1_114BC(slot);
        }
    }
    return slot;
}

void fn_1_934C(M716_TAG **slot, M716_TAG *tag);

void fn_1_92A4(M716_TAG **slot)
{
    fn_1_934C(slot, NULL);
}

M716_DISPLAY **fn_1_92D0(M716_DISPLAY **slot, s16 del)
{
    if (slot) {
        M716_DISPLAY *disp = *slot;
        if (disp) {
            ((M716_DISPLAY * (*)(M716_DISPLAY *, s16)) disp->listener.vtbl[2])(disp, 1);
        }
        if (del > 0) {
            fn_1_114BC(slot);
        }
    }
    return slot;
}

void fn_1_934C(M716_TAG **slot, M716_TAG *tag)
{
    *slot = tag;
}

void *fn_1_9354(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_0 = NULL;
        if (del > 0) {
            fn_1_114BC(obj);
        }
    }
    return obj;
}

extern void *lbl_1_data_600[];

void fn_1_93B0(M716_EVDISPATCH *disp, M716_BOUND *bound, s32 key)
{
    M716_PTMFHANDLER *handler = fn_1_113BC(sizeof(M716_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_AC;
        handler->vtbl = lbl_1_data_600;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1AD14(disp, (M716_EVHANDLER *)handler, key);
}

void fn_1_9460(M716_PTMFHANDLER *handler, M716_EVMSG *msg)
{
    M716_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

M716_PTMFHANDLER *fn_1_94AC(M716_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_600;
        if (handler) {
            handler->vtbl = lbl_1_data_AC;
        }
        if (del > 0) {
            fn_1_114BC(handler);
        }
    }
    return handler;
}

M716_PTMF lbl_1_data_360 = { 0, -1, fn_1_66AC };
M716_PTMF lbl_1_data_36C = { 0, -1, fn_1_66D4 };
M716_PTMF lbl_1_data_378 = { 0, -1, fn_1_66A4 };
M716_PTMF lbl_1_data_384 = { 0, -1, fn_1_66A8 };
M716_PTMF lbl_1_data_390 = { 0, -1, fn_1_66A8 };
void *lbl_1_data_39C[4] = { NULL, NULL, fn_1_63D4, fn_1_665C };
void *lbl_1_data_404[5] = { NULL, NULL, fn_1_6EE8, fn_1_7060, NULL };
char *lbl_1_data_440[10] = { "noa", "nob", "noc", "nod", "noe", "nof", "nog", "noh", "now", "nox" };
char *lbl_1_data_4E0[24] = {
    "oneb", "onec", "onee", "onef", "onea", "oned",
    "twob", "twoc", "twoe", "twof", "twoa", "twod",
    "treb", "trec", "tree", "tref", "trea", "tred",
    "foub", "fouc", "foue", "fouf", "foua", "foud",
};
char *lbl_1_data_558[4] = { "icona", "iconb", "iconc", "icond" };
M716_PTMF lbl_1_data_568 = { 0, -1, fn_1_8BE4 };
M716_PTMF lbl_1_data_574 = { 0, -1, fn_1_8BE8 };
M716_PTMF lbl_1_data_580 = { 0, -1, fn_1_8BEC };
M716_PTMF lbl_1_data_58C = { 0, -1, fn_1_8C88 };
M716_PTMF lbl_1_data_598 = { 0, -1, fn_1_8754 };
M716_PTMF lbl_1_data_5A4 = { 0, -1, fn_1_8758 };
void *lbl_1_data_5B0[4] = { NULL, NULL, fn_1_849C, fn_1_85C0 };
void *lbl_1_data_5C0[4] = { NULL, NULL, fn_1_7810, fn_1_78B0 };
void *lbl_1_data_5D0[4] = { NULL, NULL, fn_1_7258, fn_1_749C };
void *lbl_1_data_600[4] = { NULL, NULL, fn_1_94AC, fn_1_9460 };

/* ---- part 5: curtain judge, confetti (9518-A974) ---- */

/* The stage curtain (0x38, lbl_1_bss_8, event id 0): the two background models' motions,
 * the curtain closing while the count runs and the lights after the result. */

extern void *lbl_1_data_638[];
extern M716_PTMF lbl_1_data_610;
extern M716_PTMF lbl_1_data_61C;

void fn_1_A80C(M716_EVDISPATCH *disp, M716_BOUND *bound, s32 key);

const s32 lbl_1_rodata_2F8[2] = { 0x57B, 0x57C };

M716_CURTAIN *fn_1_9518(M716_CURTAIN *curtain)
{
    M716_FACTORY *factory;
    M716_BOUND bound;

    lbl_1_bss_8 = curtain;
    fn_1_1B810(&curtain->listener, 0);
    curtain->listener.vtbl = lbl_1_data_638;
    curtain->closing = 0;
    curtain->closed = 0;
    curtain->lit = 0;
    curtain->seClose = -1;
    curtain->sePlayed = 0;
    curtain->seOpen = -1;
    fn_1_1AB40(&curtain->disp, 1);
    bound.ptmf = lbl_1_data_610;
    bound.obj = curtain;
    fn_1_A80C(&curtain->disp, &bound, 3);
    factory = lbl_1_bss_18;
    curtain->stage = factory->bg0->id;
    curtain->lights = factory->bg1->id;
    Hu3DModelAttrSet(curtain->stage, 0x40000002);
    Hu3DModelAttrSet(curtain->lights, 0x40000001);
    M716_SETSTATE(curtain, lbl_1_data_61C);
    return curtain;
}

M716_CURTAIN *fn_1_96D8(M716_CURTAIN *curtain, s16 del)
{
    if (curtain) {
        curtain->listener.vtbl = lbl_1_data_638;
        fn_1_1ABD4(&curtain->disp, -1);
        fn_1_1B8EC(&curtain->listener, 0);
        if (curtain) {
            lbl_1_bss_8 = NULL;
        }
        if (del > 0) {
            fn_1_114BC(curtain);
        }
    }
    return curtain;
}

void fn_1_9760(M716_CURTAIN *curtain)
{
    s32 time;

    if (fn_1_11274(&curtain->state)) {
        M716_CALLPTMF1(curtain->state, curtain);
    }
    if (curtain->closing) {
        time = Hu3DMotionTimeGet(curtain->stage);
        if (time >= 15 && !curtain->sePlayed) {
            curtain->seClose = HuAudFXPlay(lbl_1_rodata_2F8[1]);
            curtain->sePlayed = 1;
        }
        if (time >= 48) {
            curtain->closed = 1;
        }
    }
    if (curtain->lit) {
        if (Hu3DMotionTimeGet(curtain->lights) >= 347.0f) {
            Hu3DMotionTimeSet(curtain->lights, 308.0f);
        }
    } else if (Hu3DMotionTimeGet(curtain->lights) >= 298.0f) {
        Hu3DMotionTimeSet(curtain->lights, 0.0f);
    }
}

void fn_1_9888(M716_CURTAIN *curtain) { }

/* Closes the curtain. */
void fn_1_988C(M716_CURTAIN *curtain)
{
    s32 time;

    if (!curtain->closing) {
        curtain->closing = 1;
        time = Hu3DMotionTimeGet(curtain->stage);
        Hu3DModelAttrReset(curtain->stage, 0x40000002);
        Hu3DModelAttrReset(curtain->stage, 0x40000004);
        Hu3DMotionTimeSet(curtain->stage, time);
        HuAudFXStop(curtain->seOpen);
        curtain->sePlayed = 0;
    }
}

/* Opens the curtain again. */
void fn_1_9940(M716_CURTAIN *curtain)
{
    float time;

    if (curtain->closing) {
        curtain->closing = 0;
        curtain->closed = 0;
        time = Hu3DMotionTimeGet(curtain->stage);
        Hu3DModelAttrReset(curtain->stage, 0x40000002);
        Hu3DModelAttrSet(curtain->stage, 0x40000004);
        Hu3DMotionTimeSet(curtain->stage, time);
        HuAudFXStop(curtain->seClose);
        curtain->seOpen = HuAudFXPlay(lbl_1_rodata_2F8[0]);
    }
}

/* Event 3: the lights come on for the result. */
void fn_1_99E0(M716_CURTAIN *curtain, M716_EVMSG *msg)
{
    s32 value = **(s32 **)((u8 *)msg + 8);

    curtain->lit = 1;
    Hu3DMotionTimeSet(curtain->lights, 308.0f);
}

/* One piece of confetti (0x4C, event id 7). */

extern void *lbl_1_data_628[];

static inline M716_PAPER *M716_PaperInit(M716_PAPER *paper, u32 dataNum)
{
    fn_1_1B810(&paper->listener, 7);
    fn_1_1F3D4(&paper->model, dataNum);
    paper->listener.vtbl = lbl_1_data_628;
    paper->falling = 0;
    paper->pos.x = 0.0f;
    paper->pos.y = 0.0f;
    paper->pos.z = 0.0f;
    paper->rot.x = 0.0f;
    paper->rot.y = 0.0f;
    paper->rot.z = 0.0f;
    paper->dir.x = 0.0f;
    paper->dir.y = 0.0f;
    paper->dir.z = 0.0f;
    paper->spin.x = 0.0f;
    paper->spin.y = 0.0f;
    paper->spin.z = 0.0f;
    paper->speed = 0.0f;
    fn_1_1FC14(&paper->model, 6);
    fn_1_1F880(&paper->model, 1);
    return paper;
}

M716_PAPER *fn_1_9A3C(M716_PAPER *paper, u32 dataNum)
{
    return M716_PaperInit(paper, dataNum);
}

M716_PAPER *fn_1_9B80(M716_PAPER *paper, s16 del)
{
    if (paper) {
        paper->listener.vtbl = lbl_1_data_628;
        if (&paper->model && &paper->model) {
            fn_1_1F838(&paper->model, -1);
        }
        fn_1_1B8EC(&paper->listener, 0);
        if (del > 0) {
            fn_1_114BC(paper);
        }
    }
    return paper;
}

static inline float M716_Wrap360(float angle)
{
    if (angle > 360.0f) {
        angle -= 360.0f;
    }
    if (angle < -360.0f) {
        angle += 360.0f;
    }
    return angle;
}

/* Drifts down while spinning, then hides once below the floor. */
void fn_1_9C08(M716_PAPER *paper)
{
    HuVecF step;

    if (paper->falling) {
        PSVECScale(&paper->dir, &step, paper->speed);
        PSVECAdd(&paper->pos, &step, &paper->pos);
        PSVECAdd(&paper->rot, &paper->spin, &paper->rot);
        if (paper->rot.x > 360.0f) {
            paper->rot.x -= 360.0f;
        }
        if (paper->rot.x < -360.0f) {
            paper->rot.x += 360.0f;
        }
        if (paper->rot.y > 360.0f) {
            paper->rot.y -= 360.0f;
        }
        if (paper->rot.y < -360.0f) {
            paper->rot.y += 360.0f;
        }
        if (paper->rot.z > 360.0f) {
            paper->rot.z -= 360.0f;
        }
        if (paper->rot.z < -360.0f) {
            paper->rot.z += 360.0f;
        }
        if (paper->pos.y <= 0.0f) {
            fn_1_1F880(&paper->model, 1);
            paper->falling = 0;
        } else {
            fn_1_1F9A0(&paper->model, &paper->pos);
            fn_1_1FA30(&paper->model, &paper->rot);
        }
    }
}

static inline void M716_PaperDrop(M716_PAPER *paper)
{
    double z;
    double y;
    double x;
    double rz;
    double ry;
    double rx;
    double dz;
    double dx;
    double sz;
    double sy;
    double sx;

    if (paper->falling != 1) {
        z = fn_1_24034(-200.0f, 200.0f);
        y = fn_1_24034(700.0f, 1300.0f);
        x = fn_1_24034(-200.0f, 200.0f);
        paper->pos.x = x;
        paper->pos.y = y;
        paper->pos.z = z;
        rz = fn_1_23F78(360);
        ry = fn_1_23F78(360);
        rx = fn_1_23F78(360);
        paper->rot.x = rx;
        paper->rot.y = ry;
        paper->rot.z = rz;
        dz = fn_1_24034(-0.1f, 0.1f);
        dx = fn_1_24034(-0.1f, 0.1f);
        paper->dir.x = dx;
        paper->dir.y = -1.0f;
        paper->dir.z = dz;
        sz = fn_1_24034(-12.0f, 12.0f);
        sy = fn_1_24034(-12.0f, 12.0f);
        sx = fn_1_24034(-12.0f, 12.0f);
        paper->spin.x = sx;
        paper->spin.y = sy;
        paper->spin.z = sz;
        PSVECNormalize(&paper->dir, &paper->dir);
        paper->speed = fn_1_24034(3.3333333f, 10.0f);
        paper->falling = 1;
        fn_1_1F9A0(&paper->model, &paper->pos);
        fn_1_1FA30(&paper->model, &paper->rot);
        fn_1_1F8B8(&paper->model, 1);
    }
}

/* Starts a piece falling from a random spot above the stage. */
void fn_1_9DEC(M716_PAPER *paper)
{
    M716_PaperDrop(paper);
}

/* The confetti (80 pieces in five colors). */


const M716_PAPERDATA lbl_1_rodata_34C = { { 0x5F000F, 0x5F0010, 0x5F0011, 0x5F0012, 0x5F0013 } };

void fn_1_A7D8(M716_PAPER **slot);
M716_PAPER **fn_1_A75C(M716_PAPER **slot, s16 del);

M716_CONFETTI *fn_1_A114(M716_CONFETTI *confetti)
{
    M716_PAPERDATA data;
    M716_PAPER *paper;
    M716_PAPER *old;
    s32 i;

    __construct_array(confetti->papers, (void *)fn_1_A7D8, (void *)fn_1_A75C, 4, 80);
    data = lbl_1_rodata_34C;
    for (i = 0; i < 80; i++) {
        paper = fn_1_113BC(sizeof(M716_PAPER));
        if (paper) {
            paper = M716_PaperInit(paper, data.dataNum[i / 16]);
        }
        if (confetti->papers[i] != paper) {
            old = confetti->papers[i];
            if (old) {
                ((M716_PAPER * (*)(M716_PAPER *, s16)) old->listener.vtbl[2])(old, 1);
            }
            confetti->papers[i] = paper;
        }
    }
    return confetti;
}

M716_CONFETTI *fn_1_A33C(M716_CONFETTI *confetti, s16 del)
{
    if (confetti) {
        __destroy_arr(confetti->papers, (void *)fn_1_A75C, 4, 80);
        if (del > 0) {
            fn_1_114BC(confetti);
        }
    }
    return confetti;
}

/* Drops all of the confetti. */
void fn_1_A3A0(M716_CONFETTI *confetti)
{
    s32 i;

    for (i = 0; i < 80; i++) {
        M716_PaperDrop(confetti->papers[i]);
    }
}

void *fn_1_A700(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_8 = NULL;
        if (del > 0) {
            fn_1_114BC(obj);
        }
    }
    return obj;
}

M716_PAPER **fn_1_A75C(M716_PAPER **slot, s16 del)
{
    if (slot) {
        M716_PAPER *paper = *slot;
        if (paper) {
            ((M716_PAPER * (*)(M716_PAPER *, s16)) paper->listener.vtbl[2])(paper, 1);
        }
        if (del > 0) {
            fn_1_114BC(slot);
        }
    }
    return slot;
}

void fn_1_A804(M716_PAPER **slot, M716_PAPER *paper);

void fn_1_A7D8(M716_PAPER **slot)
{
    fn_1_A804(slot, NULL);
}

void fn_1_A804(M716_PAPER **slot, M716_PAPER *paper)
{
    *slot = paper;
}

extern void *lbl_1_data_648[];

void fn_1_A80C(M716_EVDISPATCH *disp, M716_BOUND *bound, s32 key)
{
    M716_PTMFHANDLER *handler = fn_1_113BC(sizeof(M716_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_AC;
        handler->vtbl = lbl_1_data_648;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1AD14(disp, (M716_EVHANDLER *)handler, key);
}

M716_PTMFHANDLER *fn_1_A8BC(M716_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_648;
        if (handler) {
            handler->vtbl = lbl_1_data_AC;
        }
        if (del > 0) {
            fn_1_114BC(handler);
        }
    }
    return handler;
}

void fn_1_A928(M716_PTMFHANDLER *handler, M716_EVMSG *msg)
{
    M716_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

M716_PTMF lbl_1_data_610 = { 0, -1, fn_1_99E0 };
M716_PTMF lbl_1_data_61C = { 0, -1, fn_1_9888 };
void *lbl_1_data_628[4] = { NULL, NULL, fn_1_9B80, fn_1_9C08 };
void *lbl_1_data_638[4] = { NULL, NULL, fn_1_96D8, fn_1_9760 };
void *lbl_1_data_648[4] = { NULL, NULL, fn_1_A8BC, fn_1_A928 };

/* ---- message window (A974-B224) ---- */

/* A window size: kind 0 uses one value for all three, otherwise x and y share one. */

/* The message window the referee asks things through (0x5C). */

extern M716_PTMF lbl_1_data_658;
extern M716_PTMF lbl_1_data_664;
extern M716_PTMF lbl_1_data_670;
extern M716_PTMF lbl_1_data_67C;
extern M716_PTMF lbl_1_data_688;


const M716_COMKEYS lbl_1_rodata_374 = { { 0x100, 0x100, 0x100, 0x100 } };

M716_WINSIZE *fn_1_B1AC(M716_WINSIZE *size, float value, s32 kind);
M716_VECTOR *fn_1_AFDC(M716_VECTOR *vec, M716_VECTOR *src);
void fn_1_AF3C(M716_MESWIN *win);

M716_MESWIN *fn_1_A974(M716_MESWIN *win, M716_VECTOR *words)
{
    struct { float x; float y; } pos;
    M716_WINSIZE size;

    win->timer = 0;
    win->open = 0;
    win->done = 0;
    fn_1_B1AC(&win->size0, 0.0f, 0);
    fn_1_B1AC(&win->size1, 0.0f, 0);
    fn_1_AFDC(&win->words, words);
    HuWinInit(0);
    pos.x = 544.0f;
    pos.y = 68.0f;
    win->size1 = *fn_1_B1AC(&size, 16.0f, 0);
    win->y = 346.0f;
    win->id = HuWinExCreate(win->size1.x, win->y, pos.x, pos.y, 19);
    HuWinDispOff(win->id);
    M716_SETSTATE(win, lbl_1_data_658);
    return win;
}

M716_MESWIN *fn_1_AB10(M716_MESWIN *win, s16 del)
{
    if (win) {
        HuWinExKill(win->id);
        if (&win->words && &win->words && &win->words && win->words.data) {
            fn_1_114BC(win->words.data);
        }
        if (del > 0) {
            fn_1_114BC(win);
        }
    }
    return win;
}

void fn_1_ABC0(M716_MESWIN *win)
{
    if (fn_1_11274(&win->state)) {
        M716_CALLPTMF1(win->state, win);
    }
}

void fn_1_AC08(M716_MESWIN *win) { }

void fn_1_AC0C(void) { }

void fn_1_AC10(void) { }

void fn_1_AC14(void) { }

void fn_1_AC18(void) { }

/* Showing a message: waits as asked, then closes or keeps the window. */
void fn_1_AC1C(M716_MESWIN *win)
{
    win->timer--;
    switch (win->wait) {
        case 0:
            if (HuWinStatGet(win->id) != 0 && win->timer > 0) {
                return;
            }
            break;
        case 1:
            if (win->timer > 0) {
                return;
            }
            break;
        case 2:
            if (!win->done && win->timer > 0) {
                return;
            }
            break;
    }
    win->done = 0;
    if (win->mode == 0 || win->mode == 2) {
        fn_1_AF3C(win);
    } else {
        win->open = 0;
        HuWinHomeClear(win->id);
        win->words.size = 0;
        M716_SETSTATE(win, lbl_1_data_664);
    }
}

/* Shows a message, inserting the value and word asked for. */
void fn_1_AD40(M716_MESWIN *win, M716_MICREQ *req)
{
    M716_COMKEYS keys;
    M716_ROSTER *roster;
    M716_GPLAYER *gp;
    s16 pad;
    s32 i;

    win->timer = req->time;
    win->mode = req->mode;
    win->wait = req->kind;
    HuWinActivePadSet(win->id, req->pads);
    HuWinHomeClear(win->id);
    HuWinDispOn(win->id);
    HuWinInsertMesSet(win->id, req->value + 0x10000, 0);
    HuWinInsertMesSet(win->id, (u32)req->word, 1);
    HuWinAttrSet(win->id, 0x4000);
    if (win->mode == 0 || win->mode == 1) {
        HuWinExOpen(win->id);
    }
    HuWinMesSet(win->id, *(u32 *)win->words.data);
    M716_SETSTATE(win, lbl_1_data_670);
    keys = lbl_1_rodata_374;
    roster = lbl_1_bss_2C;
    for (i = 0; i < 4; i++) {
        if (roster->com[i] == 0) {
            gp = M716_RosterAt(roster, i);
            pad = GwPlayerConf[gp->no].padNo;
            keys.key[pad] = -1;
        }
    }
    HuWinComKeySet(keys.key[0], keys.key[1], keys.key[2], keys.key[3]);
    win->open = 1;
    M716_SETSTATE(win, lbl_1_data_67C);
}

/* Closes the window. */
void fn_1_AF3C(M716_MESWIN *win)
{
    HuWinHomeClear(win->id);
    win->words.size = 0;
    if (win->mode == 0 || win->mode == 2) {
        HuWinExClose(win->id);
    }
    win->open = 0;
    HuWinDispOff(win->id);
    M716_SETSTATE(win, lbl_1_data_688);
}

void fn_1_B070(M716_VECTOR *vec, u32 *first, u32 *last);

M716_VECTOR *fn_1_AFDC(M716_VECTOR *vec, M716_VECTOR *src)
{
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
    fn_1_B070(vec, (u32 *)src->data, (u32 *)src->data + src->size);
    return vec;
}

/* Copies a range of message numbers into an empty vector. */
void fn_1_B070(M716_VECTOR *vec, u32 *first, u32 *last)
{
    u32 n = last - first;
    u32 *dst;
    u32 *data;

    vec->cap = n;
    vec->size = n;
    if (vec->size > 0x3FFFFFFF) {
        fprintf(M716_STDERR, "vector length error\n");
        fn_800F6464();
    }
    if (vec->size != 0) {
        data = fn_1_113BC(vec->size * sizeof(u32));
        if (data == NULL) {
            fprintf(M716_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        vec->data = data;
        for (dst = vec->data; first < last; first++, dst++) {
            *dst = *first;
        }
    }
}

void fn_1_B1F0(M716_WINSIZE *size, float a, float b, s32 kind);

M716_WINSIZE *fn_1_B1AC(M716_WINSIZE *size, float value, s32 kind)
{
    fn_1_B1F0(size, size->x, value, kind);
    return size;
}

void fn_1_B1F0(M716_WINSIZE *size, float a, float b, s32 kind)
{
    size->kind = kind;
    size->unk4 = 0;
    if (kind == 0) {
        size->x = b;
        size->y = b;
        size->z = b;
    } else {
        size->x = a;
        size->y = a;
        size->z = b;
    }
}

/* Makes the controller for a player: the computer's, or the pad's. */
M716_CTRL *fn_1_B224(M716_GPLAYER *gp, s32 no)
{
    if (GwPlayerConf[no].type != 0) {
        M716_COMCTRL *ctrl;
        gp->com = 1;
        ctrl = fn_1_113BC(0x44);
        if (ctrl) {
            ctrl = fn_1_3F0(ctrl, gp, GwPlayerConf[no].comDif);
        }
        return (M716_CTRL *)ctrl;
    } else {
        M716_CTRL *ctrl = fn_1_113BC(0x24);
        if (ctrl) {
            ctrl = fn_1_E4(ctrl, gp);
        }
        return ctrl;
    }
}

M716_PTMF lbl_1_data_658 = { 0, -1, fn_1_AC08 };
M716_PTMF lbl_1_data_664 = { 0, -1, fn_1_AC08 };
M716_PTMF lbl_1_data_670 = { 0, -1, fn_1_AC1C };
M716_PTMF lbl_1_data_67C = { 0, -1, fn_1_AC1C };
M716_PTMF lbl_1_data_688 = { 0, -1, fn_1_AC08 };

/* ---- the players (B2F4-C694) ---- */

extern void *lbl_1_data_7E4[];
extern M716_PTMF lbl_1_data_6E8;
extern M716_PTMF lbl_1_data_6F4;
extern M716_PTMF lbl_1_data_700;
extern M716_PTMF lbl_1_data_70C;
extern M716_PTMF lbl_1_data_718;
extern M716_PTMF lbl_1_data_724;
extern M716_PTMF lbl_1_data_73C;
extern M716_PTMF lbl_1_data_748;
extern M716_PTMF lbl_1_data_75C;
extern M716_PTMF lbl_1_data_76C;
extern M716_PTMF lbl_1_data_778;
extern M716_PTMF lbl_1_data_784;
extern M716_PTMF lbl_1_data_790;
extern M716_PTMF lbl_1_data_79C;
extern M716_PTMF lbl_1_data_7A8;
extern M716_PTMF lbl_1_data_7B4;
extern float lbl_1_data_730;
extern float lbl_1_data_734;
extern float lbl_1_data_738;
extern float lbl_1_data_754;
extern float lbl_1_data_758;
extern float lbl_1_data_768;


/* Where the players stand to answer, and the motions they use. */
const HuVecF lbl_1_rodata_388 = { 0.0f, 0.0f, -100.0f };
const M716_PLAYERMOTS lbl_1_rodata_394 = { { 0xB00000, 0xB00001, 0xB00002, 0xAA007B, 0xB0001E, 0xB0001F, 0xB00006, 0xB00007 } };
/* Frame of the entrance path at which each player has arrived. */
const s32 lbl_1_rodata_3B4[4] = { 0x3A, 0x58, 0x76, 0x94 };

void fn_1_CDB8(M716_EVDISPATCH *disp, M716_BOUND *bound, s32 key);
void fn_1_B85C(M716_GPLAYER *gp, u32 dataNum, u8 loop, float shift);
u8 fn_1_C994(float *angle, float *target, float *speed);
float fn_1_C93C(HuVecF *dir);

static inline void M716_PlayerBind(M716_EVDISPATCH *disp, M716_PTMF *ptmf, void *obj, s32 key)
{
    M716_BOUND bound;
    bound.ptmf = *ptmf;
    bound.obj = obj;
    fn_1_CDB8(disp, &bound, key);
}

static inline void M716_PlayerMotion(M716_GPLAYER *gp, u32 dataNum, u32 attr)
{
    if (gp->motion != dataNum) {
        fn_1_147A8(&gp->player.chr, dataNum, 8.0f, 0.0f, attr);
        gp->motion = dataNum;
    }
}

M716_GPLAYER *fn_1_B2F4(M716_GPLAYER *gp, s32 no)
{
    M716_CTRL *ctrl;
    M716_CHARMODEL *chr;

    fn_1_1B810(&gp->listener, 5);
    fn_1_22F70(&gp->player, no, 0);
    gp->listener.vtbl = lbl_1_data_7E4;
    gp->no = no;
    gp->motion = -1;
    gp->val5C = 0;
    gp->flag60 = 0;
    gp->com = 0;
    gp->ctrl = NULL;
    fn_1_1AB40(&gp->disp, 0);
    M716_PlayerBind(&gp->disp, &lbl_1_data_6E8, gp, 0);
    M716_PlayerBind(&gp->disp, &lbl_1_data_6F4, gp, 3);
    M716_PlayerBind(&gp->disp, &lbl_1_data_700, gp, 4);
    fn_1_14620(&gp->player.chr, (u32 *)&lbl_1_rodata_394, 8);
    if (GwPlayerConf[no].type != 0) {
        M716_COMCTRL *com;
        gp->com = 1;
        com = fn_1_113BC(0x44);
        if (com) {
            com = fn_1_3F0(com, gp, GwPlayerConf[no].comDif);
        }
        ctrl = (M716_CTRL *)com;
    } else {
        ctrl = fn_1_113BC(0x24);
        if (ctrl) {
            ctrl = fn_1_E4(ctrl, gp);
        }
    }
    if (gp->ctrl != ctrl) {
        M716_CTRL *old = gp->ctrl;
        if (old) {
            ((M716_CTRL * (*)(M716_CTRL *, s16)) old->vtbl[2])(old, 1);
        }
        gp->ctrl = ctrl;
    }
    gp->charNo = fn_1_230A0(&gp->player);
    chr = gp ? &gp->player.chr : NULL;
    gp->model = chr->model.id;
    gp->pos.x = 0.0f;
    gp->pos.y = 0.0f;
    gp->pos.z = 0.0f;
    gp->vel.x = 0.0f;
    gp->vel.y = 0.0f;
    gp->vel.z = 0.0f;
    gp->pos.x = 0.0f;
    gp->pos.y = 0.0f;
    gp->pos.z = 1500.0f;
    gp->rotY = 0.0f;
    gp->count = lbl_1_rodata_3B4[no] - 1;
    fn_1_1F9A0(&gp->player.chr.model, &gp->pos);
    fn_1_1FAC0(&gp->player.chr.model, gp->rotY);
    Hu3DModelShadowSet(gp->model);
    Hu3DModelLayerSet(gp->model, 4);
    M716_SETSTATE(gp, lbl_1_data_70C);
    fn_1_B85C(gp, 0xB00000, 1, 8.0f);
    return gp;
}

M716_GPLAYER *fn_1_B7A4(M716_GPLAYER *gp, s16 del)
{
    if (gp) {
        gp->listener.vtbl = lbl_1_data_7E4;
        fn_1_1ABD4(&gp->disp, -1);
        if (&gp->ctrl) {
            M716_CTRL *ctrl = gp->ctrl;
            if (ctrl) {
                ((M716_CTRL * (*)(M716_CTRL *, s16)) ctrl->vtbl[2])(ctrl, 1);
            }
        }
        fn_1_22FD8(&gp->player, 0);
        fn_1_1B8EC(&gp->listener, 0);
        if (del > 0) {
            fn_1_114BC(gp);
        }
    }
    return gp;
}

/* Changes the motion if it isn't already playing. */
void fn_1_B85C(M716_GPLAYER *gp, u32 dataNum, u8 loop, float shift)
{
    u32 attr;

    if (gp->motion != dataNum) {
        if (loop) {
            attr = 0x40000001;
        } else {
            attr = 0;
        }
        fn_1_147A8(&gp->player.chr, dataNum, shift, 0.0f, attr);
        gp->motion = dataNum;
    }
}

void fn_1_B8EC(M716_GPLAYER *gp)
{
    M716_CTRL *ctrl = gp->ctrl;

    fn_1_6C(ctrl);
    if (fn_1_11274(&gp->state)) {
        M716_CALLPTMF1(gp->state, gp);
    }
    fn_1_1FAC0(&gp->player.chr.model, gp->rotY);
    fn_1_1F9A0(&gp->player.chr.model, &gp->pos);
}

void fn_1_B96C(M716_GPLAYER *gp) { }

struct M716_GTIMER_s;
float fn_1_C810(struct M716_GTIMER_s *path);
u8 fn_1_C85C(struct M716_GTIMER_s *path, s32 no, HuVecF *pos, HuVecF *rot);

/* Walking in along the entrance path, then turning to face the stage. */
void fn_1_B970(M716_GPLAYER *gp)
{
    struct M716_GTIMER_s *path = lbl_1_bss_10;
    HuVecF pos;
    HuVecF rot;

    if (fn_1_C810(path) < gp->count) {
        fn_1_C85C(path, gp->no, &pos, &rot);
        rot.z = 0.0f;
        rot.x = 0.0f;
        Hu3DModelPosSetV(gp->model, &pos);
        Hu3DModelRotSetV(gp->model, &rot);
        gp->pos = pos;
        gp->rotY = rot.y;
    } else {
        gp->vel = gp->pos;
        M716_SETSTATE(gp, lbl_1_data_718);
        M716_PlayerMotion(gp, 0xB00001, 0x40000001);
    }
}

static inline void M716_PlayerStep(M716_GPLAYER *gp, HuVecF *dir, float *speed)
{
    float angle;
    HuVecF step;
    Mtx rot;

    angle = fn_1_C93C(dir);
    fn_1_C994(&gp->rotY, &angle, speed);
    step.x = 0.0f;
    step.y = 0.0f;
    step.z = 5.0f;
    PSMTXRotRad(rot, 'y', 0.017453292f * gp->rotY);
    PSMTXMultVec(rot, &step, &step);
    PSVECAdd(&gp->pos, &step, &gp->pos);
}

/* Walking up to the mic. */
void fn_1_BB04(M716_GPLAYER *gp)
{
    HuVecF dir;
    float dist;

    PSVECSubtract(&lbl_1_rodata_388, &gp->pos, &dir);
    dist = PSVECMag(&dir);
    if (dist <= 10.0f) {
        gp->pos.x = lbl_1_rodata_388.x;
        gp->pos.y = lbl_1_rodata_388.y;
        gp->pos.z = lbl_1_rodata_388.z;
        M716_SETSTATE(gp, lbl_1_data_724);
    } else {
        M716_PlayerStep(gp, &dir, &lbl_1_data_730);
    }
}

/* At the mic: turning to face the camera. */
void fn_1_BC70(M716_GPLAYER *gp)
{
    if (fn_1_C994(&gp->rotY, &lbl_1_data_734, &lbl_1_data_738)) {
        gp->flag58 = 0;
        M716_SETSTATE(gp, lbl_1_data_73C);
        M716_PlayerMotion(gp, 0xB00000, 0x40000001);
    }
}

/* Walking back to their place. */
void fn_1_BD40(M716_GPLAYER *gp)
{
    HuVecF dir;
    float dist;

    PSVECSubtract(&gp->vel, &gp->pos, &dir);
    dist = PSVECMag(&dir);
    if (dist <= 10.0f) {
        gp->pos.x = gp->vel.x;
        gp->pos.y = gp->vel.y;
        gp->pos.z = gp->vel.z;
        M716_SETSTATE(gp, lbl_1_data_748);
    } else {
        M716_PlayerStep(gp, &dir, &lbl_1_data_754);
    }
}

/* Turning towards their place before walking back. */
void fn_1_BE90(M716_GPLAYER *gp)
{
    HuVecF dir;
    float angle;

    PSVECSubtract(&gp->vel, &gp->pos, &dir);
    angle = fn_1_C93C(&dir);
    if (fn_1_C994(&gp->rotY, &angle, &lbl_1_data_758)) {
        M716_SETSTATE(gp, lbl_1_data_75C);
    }
}

/* Back in place: turning to face the stage. */
void fn_1_BF2C(M716_GPLAYER *gp)
{
    M716_STAGE *stage = lbl_1_bss_34;
    HuVecF at;
    HuVecF dir;
    float angle;

    at = fn_1_3EE0(stage);
    PSVECSubtract(&at, &gp->pos, &dir);
    angle = fn_1_C93C(&dir);
    if (fn_1_C994(&gp->rotY, &angle, &lbl_1_data_768)) {
        gp->flag58 = 0;
        M716_SETSTATE(gp, lbl_1_data_76C);
        M716_PlayerMotion(gp, 0xB00000, 0x40000001);
    }
}

/* Waiting for a win or lose motion to end. */
void fn_1_C064(M716_GPLAYER *gp)
{
    M716_CTRL *ctrl = gp->ctrl;

    if (gp->motion == 0xAA007B || gp->motion == 0xB0001E) {
        if (CharMotionEndCheck(gp->charNo)) {
            M716_SETSTATE(gp, lbl_1_data_778);
            M716_PlayerMotion(gp, 0xB00000, 0x40000001);
        }
    }
}

/* Event 0: walk in. */
void fn_1_C14C(M716_GPLAYER *gp, M716_EVMSG *msg)
{
    M716_PlayerMotion(gp, 0xB00002, 0x40000001);
    M716_SETSTATE(gp, lbl_1_data_784);
}

/* Event 3. */
void fn_1_C1F8(M716_GPLAYER *gp, M716_EVMSG *msg)
{
    M716_SETSTATE(gp, lbl_1_data_790);
}

/* Event 4: the end, winners cheer. */
void fn_1_C23C(M716_GPLAYER *gp, M716_EVMSG *msg)
{
    if (gp->flag60) {
        M716_PlayerMotion(gp, 0xB00006, 0);
        fn_1_1EC18(gp->no);
    } else {
        M716_PlayerMotion(gp, 0xB00007, 0);
    }
}

/* Goes up to the mic. */
void fn_1_C30C(M716_GPLAYER *gp)
{
    gp->flag58 = 1;
    M716_PlayerMotion(gp, 0xB00001, 0x40000001);
    M716_SETSTATE(gp, lbl_1_data_79C);
}

/* Goes back to their place. */
void fn_1_C3C0(M716_GPLAYER *gp)
{
    gp->flag58 = 1;
    M716_PlayerMotion(gp, 0xB00001, 0x40000001);
    M716_SETSTATE(gp, lbl_1_data_7A8);
}

/* A good stop: a happy motion if standing. */
void fn_1_C474(M716_GPLAYER *gp)
{
    if (gp->motion == 0xB00000) {
        M716_PlayerMotion(gp, 0xAA007B, 0);
    }
}

/* A poor stop: a sad motion if standing. */
void fn_1_C4F4(M716_GPLAYER *gp)
{
    if (gp->motion == 0xB00000) {
        M716_PlayerMotion(gp, 0xB0001E, 0);
    }
}

/* Keeps the count the player stopped at. */
void fn_1_C574(M716_GPLAYER *gp)
{
    M716_COUNTER *counter = lbl_1_bss_0;
    M716_DISPLAY *disp = counter->display;
    gp->val5C = disp->count;
}

void fn_1_C5CC(M716_GPLAYER *gp)
{
    M716_SETSTATE(gp, lbl_1_data_7B4);
}

/* Says the number. */
void fn_1_C610(M716_GPLAYER *gp)
{
    CharMotionVoiceOnSet(gp->charNo, 0x1F, 0);
    M716_PlayerMotion(gp, 0xB0001F, 0);
}

/* ---- the entrance path (C694-CFA0) ---- */

/* The entrance path model (4 bytes, lbl_1_bss_10): one motion object per player. */

extern char *lbl_1_data_7D4[4];

struct M716_GTIMER_s *fn_1_C694(struct M716_GTIMER_s *path)
{
    M716_MODEL *model;
    s16 id;

    lbl_1_bss_10 = path;
    path->model = NULL;
    model = fn_1_113BC(sizeof(M716_MODEL));
    if (model) {
        model = fn_1_1F3D4(model, 0x5F0007);
    }
    if (path->model != model) {
        M716_MODEL *old = path->model;
        if (old) {
            if (old) {
                fn_1_1F838(old, -1);
            }
            fn_1_114BC(old);
        }
        path->model = model;
    }
    id = path->model->id;
    Hu3DMotionCalc(id);
    Hu3DModelTPLvlSet(id, 0.0f);
    return path;
}

void fn_1_C774(struct M716_GTIMER_s *path, s16 del)
{
    if (path) {
        if (path) {
            M716_MODEL *model = path->model;
            if (model) {
                if (model) {
                    fn_1_1F838(model, -1);
                }
                fn_1_114BC(model);
            }
        }
        if (path) {
            lbl_1_bss_10 = NULL;
        }
        if (del > 0) {
            fn_1_114BC(path);
        }
    }
}

float fn_1_C810(struct M716_GTIMER_s *path)
{
    s16 id = path->model->id;
    return Hu3DMotionTimeGet(id);
}

/* Where the player is on the path now; TRUE once the path motion has ended. */
u8 fn_1_C85C(struct M716_GTIMER_s *path, s32 no, HuVecF *pos, HuVecF *rot)
{
    s16 id = path->model->id;
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(id, lbl_1_data_7D4[no]);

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

/* The heading of a direction, in degrees. */
float fn_1_C93C(HuVecF *dir)
{
    return (180.0 * atan2(dir->x, dir->z)) / 3.141592653589793;
}

/* Turns an angle towards a target, slower near it; TRUE once there. */
u8 fn_1_C994(float *angle, float *target, float *speed)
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

M716_CTRL **fn_1_CCE0(M716_CTRL **slot, s16 del)
{
    if (slot) {
        M716_CTRL *ctrl = *slot;
        if (ctrl) {
            ((M716_CTRL * (*)(M716_CTRL *, s16)) ctrl->vtbl[2])(ctrl, 1);
        }
        if (del > 0) {
            fn_1_114BC(slot);
        }
    }
    return slot;
}

void *fn_1_CD5C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_10 = NULL;
        if (del > 0) {
            fn_1_114BC(obj);
        }
    }
    return obj;
}

extern void *lbl_1_data_7F4[];

void fn_1_CDB8(M716_EVDISPATCH *disp, M716_BOUND *bound, s32 key)
{
    M716_PTMFHANDLER *handler = fn_1_113BC(sizeof(M716_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_AC;
        handler->vtbl = lbl_1_data_7F4;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1AD14(disp, (M716_EVHANDLER *)handler, key);
}

M716_PTMFHANDLER *fn_1_CE68(M716_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_7F4;
        if (handler) {
            handler->vtbl = lbl_1_data_AC;
        }
        if (del > 0) {
            fn_1_114BC(handler);
        }
    }
    return handler;
}

void fn_1_CED4(M716_PTMFHANDLER *handler, M716_EVMSG *msg)
{
    M716_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

s32 lbl_1_bss_50;
s32 lbl_1_bss_54;
s32 lbl_1_bss_58;

void fn_1_CF20(void)
{
    lbl_1_bss_50 = fn_1_2434(2);
    lbl_1_bss_54 = fn_1_2420(3.5);
    lbl_1_bss_58 = fn_1_2420(3.5);
}

M716_PTMF lbl_1_data_6E8 = { 0, -1, fn_1_C14C };
M716_PTMF lbl_1_data_6F4 = { 0, -1, fn_1_C1F8 };
M716_PTMF lbl_1_data_700 = { 0, -1, fn_1_C23C };
M716_PTMF lbl_1_data_70C = { 0, -1, fn_1_B96C };
M716_PTMF lbl_1_data_718 = { 0, -1, fn_1_BF2C };
M716_PTMF lbl_1_data_724 = { 0, -1, fn_1_BC70 };
float lbl_1_data_730 = 12.0f;
float lbl_1_data_734 = 0.0f;
float lbl_1_data_738 = 12.0f;
M716_PTMF lbl_1_data_73C = { 0, -1, fn_1_B96C };
M716_PTMF lbl_1_data_748 = { 0, -1, fn_1_BF2C };
float lbl_1_data_754 = 12.0f;
float lbl_1_data_758 = 12.0f;
M716_PTMF lbl_1_data_75C = { 0, -1, fn_1_BD40 };
float lbl_1_data_768 = 12.0f;
M716_PTMF lbl_1_data_76C = { 0, -1, fn_1_B96C };
M716_PTMF lbl_1_data_778 = { 0, -1, fn_1_B96C };
M716_PTMF lbl_1_data_784 = { 0, -1, fn_1_B970 };
M716_PTMF lbl_1_data_790 = { 0, -1, fn_1_B96C };
M716_PTMF lbl_1_data_79C = { 0, -1, fn_1_BB04 };
M716_PTMF lbl_1_data_7A8 = { 0, -1, fn_1_BE90 };
M716_PTMF lbl_1_data_7B4 = { 0, -1, fn_1_C064 };
char *lbl_1_data_7D4[4] = { "mota", "motb", "motc", "motd" };
void *lbl_1_data_7E4[4] = { NULL, NULL, fn_1_B7A4, fn_1_B8EC };
void *lbl_1_data_7F4[5] = { NULL, NULL, fn_1_CE68, fn_1_CED4, NULL };

/* The game's static inits, in .ctors order. */
__declspec(section ".ctors") static void (*const lbl_1_ctors[])(void) = {
    fn_1_23A0, fn_1_3BA4, fn_1_CF20,
};
