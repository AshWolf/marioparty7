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
void fn_1_2D98(M716_HOST *host, u32 motion, u8 loop);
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
void * fn_1_9518();
void * fn_1_96D8();
void * fn_1_9760();
void * fn_1_9888();
void * fn_1_988C();
void * fn_1_9940();
void * fn_1_99E0();
void * fn_1_9A3C();
void * fn_1_9B80();
void * fn_1_9C08();
void * fn_1_9DEC();
void * fn_1_A114();
void * fn_1_A33C();
void * fn_1_A3A0();
void * fn_1_A700();
void * fn_1_A75C();
void * fn_1_A7D8();
void * fn_1_A804();
void * fn_1_A80C();
void * fn_1_A8BC();
void * fn_1_A928();
void * fn_1_A974();
void * fn_1_AB10();
void * fn_1_ABC0();
void * fn_1_AC08();
void * fn_1_AC0C();
void * fn_1_AC10();
void * fn_1_AC14();
void * fn_1_AC18();
void * fn_1_AC1C();
void * fn_1_AD40();
void * fn_1_AF3C();
void * fn_1_AFDC();
void * fn_1_B070();
void * fn_1_B1AC();
void * fn_1_B1F0();
void * fn_1_B224();
void * fn_1_B2F4();
void * fn_1_B7A4();
void * fn_1_B85C();
void * fn_1_B8EC();
void * fn_1_B96C();
void * fn_1_B970();
void * fn_1_BB04();
void * fn_1_BC70();
void * fn_1_BD40();
void * fn_1_BE90();
void * fn_1_BF2C();
void * fn_1_C064();
void * fn_1_C14C();
void * fn_1_C1F8();
void * fn_1_C23C();
void * fn_1_C30C();
void * fn_1_C3C0();
void * fn_1_C474();
void * fn_1_C4F4();
void * fn_1_C574();
void * fn_1_C5CC();
void * fn_1_C610();
void * fn_1_C810();
void * fn_1_C85C();
void * fn_1_C994();
void * fn_1_CCE0();
void * fn_1_CD5C();
void * fn_1_CDB8();
void * fn_1_CE68();
void * fn_1_CED4();
void * fn_1_CF20();

/* ---- part 1: controllers, factory, game object (0-23A0) ---- */


M716_COUNTER *lbl_1_bss_0; /* the counter (7AF0) */
M716_SCORES *lbl_1_bss_4; /* the referee (3FF8) */
void *lbl_1_bss_8; /* the judge (9518) */
void *lbl_1_bss_C; /* the panel (5DC4) */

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
    Hu3DShadowMultiTPLvlSet(1, 0.3f);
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
void fn_1_2D98(M716_HOST *host, u32 motion, u8 loop);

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
    fn_1_2D98(host, 0x5F0003, 1);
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
            fn_1_2D98(host, 0x5F0003, 1);
            host->busy = 0;
        }
    }
}

void fn_1_2D98(M716_HOST *host, u32 motion, u8 loop)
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
    s32 i;

    fn_1_1B810(&tag->listener, 4);
    tag->listener.vtbl = lbl_1_data_5C0;
    tag->model = NULL;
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
