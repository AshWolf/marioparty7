#include "REL/m751DLL.h"
#include "REL/m751DLL_vec.h"
#include "game/mg/score.h"
#include "game/mic.h"
#include "game/mg/colman.h"
void fn_800821B0(void);
/* lib.c's quaternion that turns from onto to (from m749; not in the header). */
void fn_1_2732C(Quaternion *q, HuVecF *from, HuVecF *to);

/* m751: an engine REL (see lib.c). The game code below is the minigame itself: a two-team boat
 * race down a river, rowed with the L and R triggers (each trigger pulls one oar). The screen
 * splits in two once the race starts, each team's camera following its boat; the boats are rigid
 * bodies pushed by the oars and the river's flow and slowed on the banks. Fans run along the banks
 * to keep up with their team, fish leap and swim ahead, and a progress bar shows how far down the
 * river each team is. The first team past the goal line wins (a random one if both get there in
 * the same frame); the round ends at the goal or when the 30-second countdown runs out, and the
 * best race time is kept as the record. It was four files, split at the .ctors static inits, kept
 * here in one C file. Written from the asm, with helpers ported from m761, m753 and other RELs
 * where the code is the same. */

void __construct_array(void *block, void *ctor, void *dtor, u32 size, u32 num);
void __destroy_arr(void *block, void *dtor, u32 size, u32 num);

static inline void *M751_VecData(M751_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M751_VecFree(M751_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_19C9C(data);
}

static inline void M751_VecInit(M751_VECTOR *vec)
{
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
}

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M751_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M751_PTMF;

#define M751_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M751_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))
#define M751_SETSTATE(obj, lbl)      \
    {                                \
        M751_PTMF next = lbl;        \
        (obj)->state = next;         \
    }
/* Virtual deleting destructor of a listener (vtable at 0x8). */
#define M751_VDEL(obj, del) ((void *(*)(void *, s16))((M751_LISTENER *)(obj))->vtbl[2])((obj), (del))
/* An absolute value written as a macro: its argument is evaluated again for the result. */
#define M751_ABS(x) ((x) < 0 ? -(x) : (x))

/* A handler that calls a member function on an object (registered with an event dispatcher). */
typedef struct M751_PTMFHANDLER_s {
    void **vtbl; /* 0x00 */
    M751_PTMF ptmf; /* 0x04 */
    void *obj; /* 0x10 */
} M751_PTMFHANDLER;

typedef struct M751_BOUND_s {
    M751_PTMF ptmf;
    void *obj;
} M751_BOUND;

/* ---- The game (game.c) ---- */
/* MSL's fpclassify for a float: 1 NaN, 2 infinite, 3 zero, 4 normal, 5 subnormal. */
static inline int M751_FpClass(float x)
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
#define M751_ISNAN(x) (M751_FpClass(x) == 1)
#define M751_ISINF(x) (M751_FpClass(x) == 2)

/* m751 game types */

/* The stick and buttons a controller reads each frame. */
typedef struct M751_INPUT_s {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float mag; /* 0x08 */
    float trigL; /* 0x0C */
    float trigR; /* 0x10 */
    u32 btn; /* 0x14: pressed this frame */
    u32 btnHeld; /* 0x18 */
} M751_INPUT;

typedef struct M751_GPLAYER_s M751_GPLAYER;

/* A controller: fills its input each frame (vtbl[3]). */
typedef struct M751_CTRL_s {
    void **vtbl; /* 0x00 */
    M751_INPUT input; /* 0x04 */
    u32 pad20[2]; /* 0x20 */
    M751_GPLAYER *player; /* 0x28 */
} M751_CTRL;

/* A pad controller. */
typedef struct M751_PADCTRL_s {
    M751_CTRL base; /* 0x00 */
    s32 padNo; /* 0x2C */
} M751_PADCTRL;

/* A computer controller. */
typedef struct M751_COMCTRL_s {
    M751_CTRL base; /* 0x00 */
    s32 level; /* 0x2C */
    s32 lane; /* 0x30: the stretch of the course it is on, -1 at first */
    float offset; /* 0x34: how far to the side of the course's line it steers */
    float time; /* 0x38 */
    float speed; /* 0x3C: how hard it rows, picked anew every second */
    M751_PTMF state; /* 0x40 */
    s32 mode; /* 0x4C */
    M751_EVDISPATCH disp; /* 0x50 */
} M751_COMCTRL;

/* A player (file 3): its character, controller and state. Filled in as file 3 is written. */
/* The collision map's parameters for one actor, as Mario Party 7 lays them out. */
typedef struct M751_COLPARAM_s {
    float height; /* 0x00 */
    float radius; /* 0x04 */
    float unk8; /* 0x08 */
    s32 no; /* 0x0C */
    s32 paramA; /* 0x10 */
    s32 paramB; /* 0x14 */
    s32 type; /* 0x18 */
    u32 mask; /* 0x1C */
    void *narrowHook; /* 0x20 */
    void (*hook)(void *body, void *user); /* 0x24 */
    void *user; /* 0x28 */
    u32 attr; /* 0x2C */
} M751_COLPARAM;

/* A collision map actor, as far as this game reads it. */
typedef struct M751_COLBODY_s {
    M751_COLPARAM param; /* 0x00 */
    u32 groundAttr; /* 0x30: the kind of polygon under the actor */
    u8 pad34[0x50 - 0x34]; /* 0x34 */
    s16 pointNum; /* 0x50 */
    struct {
        HuVecF ofs;
        HuVecF normal;
        u8 pad18[0x10];
    } point[5]; /* 0x54 */
} M751_COLBODY;

/* A rigid body (file 4, 0x1A4): a box moved by forces at points, its turn kept as a quaternion. */
typedef struct M751_BODY_s {
    HuVecF pos; /* 0x00 */
    HuVecF prevPos; /* 0x0C */
    Mtx mtx; /* 0x18: the turn */
    Mtx prevMtx; /* 0x48 */
    Quaternion quat; /* 0x78 */
    HuVecF mom; /* 0x88 */
    HuVecF angMom; /* 0x94 */
    HuVecF vel; /* 0xA0 */
    HuVecF angVel; /* 0xAC */
    HuVecF force; /* 0xB8 */
    HuVecF torque; /* 0xC4 */
    Mtx44 inertia; /* 0xD0 */
    Mtx44 invInertia; /* 0x110 */
    Mtx44 worldInvInertia; /* 0x150 */
    float mass; /* 0x190 */
    HuVecF size; /* 0x194 */
    void **vtbl; /* 0x1A0 */
} M751_BODY;

/* Multiplies a vector by the 3x3 part of a matrix (the game's own copy of the SDK routine). */
void fn_800A7A8C(Mtx44 m, HuVecF *src, HuVecF *dst);
/* Normalizes a quaternion (the game's own copy of the SDK routine). */
void fn_800A7FB0(Quaternion *src, Quaternion *dst);

struct M751_GPLAYER_s {
    M751_LISTENER listener; /* 0x00 */
    M751_PLAYER base; /* 0x10 */
    s16 charNo; /* 0x28 */
    s32 playerNo; /* 0x2C */
    s32 no; /* 0x30: the team */
    M751_CTRL *ctrl; /* 0x34 */
    HuVecF pos; /* 0x38 */
    HuVecF rot; /* 0x44 */
    HuVecF boatPos; /* 0x50 */
    HuVecF boatRot; /* 0x5C */
    HuVecF tilt; /* 0x68: the boat's tilt toward the water's slope */
    Mtx mtx; /* 0x74: the boat's turn */
    u8 finished; /* 0xA4 */
    u8 goal; /* 0xA5: past the goal line */
    s32 time; /* 0xA8: the race time at the goal */
    float paddleTarget; /* 0xAC */
    float paddleSpeed; /* 0xB0: the rowing motion's speed */
    HuVecF normal; /* 0xB4: the ground normal */
    u32 ground; /* 0xC0: the kind of ground under the boat */
    M751_BODY body; /* 0xC4 */
    u8 posed; /* 0x268: posed for the finish shot */
    u8 rowing; /* 0x269 */
    u8 started; /* 0x26A: past the start line */
    u8 com; /* 0x26B */
    u8 vibrated; /* 0x26C */
    s32 rowSe; /* 0x270 */
    float rowVol; /* 0x274 */
    u8 splashSe; /* 0x278 */
    M751_COLPARAM col; /* 0x27C */
    M751_MODEL *boat; /* 0x2AC */
    struct M751_SPRAY_s *sprays[2]; /* 0x2B0 */
    struct M751_RIPPLE_s *ripples[8]; /* 0x2B8 */
    struct M751_MARKER_s *shadow; /* 0x2D8 */
    struct M751_MARKER_s *marker; /* 0x2DC */
    s32 rippleNo; /* 0x2E0 */
    float rippleTime; /* 0x2E4 */
    float oar[2]; /* 0x2E8 */
    M751_EVDISPATCH disp; /* 0x2F0 */
    M751_PTMF state; /* 0x2F8 */
    s32 mode; /* 0x304 */
    u32 motion; /* 0x308 */
};

/* The texture holder (lbl_1_bss_C): sprite animations and models loaded for the game. */
typedef struct M751_TEXHOLD_s {
    M751_EVRECV recv; /* 0x00 */
    M751_VECTOR anims; /* 0x04: ANIMDATA * */
    M751_VECTOR models; /* 0x10 */
} M751_TEXHOLD;

/* std::vector<bool>: bits packed 32 to a word, lowest bit first. */
typedef struct M751_BITVEC_s {
    u32 cap; /* 0x00: bits */
    u32 size; /* 0x04: bits */
    u32 *data; /* 0x08 */
} M751_BITVEC;

/* A vector<bool> iterator or bit reference. */
typedef struct M751_BITITER_s {
    M751_BITVEC *vec; /* 0x00 */
    u32 idx; /* 0x04 */
} M751_BITITER;

/* A spray of drops thrown up from a point (a particle model). */
typedef struct M751_SPRAY_s {
    s16 id; /* 0x00 */
    ANIMDATA *anim; /* 0x04 */
    HU3D_PARTICLE *particle; /* 0x08 */
    HuVecF pos; /* 0x0C */
    u8 active; /* 0x18 */
    u8 stop; /* 0x19 */
    float power; /* 0x1C */
} M751_SPRAY;

/* A splash of drops thrown out from a point and falling back (a particle model). */
typedef struct M751_SPLASH_s {
    s16 id; /* 0x00 */
    ANIMDATA *anim; /* 0x04 */
    HU3D_PARTICLE *particle; /* 0x08 */
    HuVecF pos; /* 0x0C */
    u8 active; /* 0x18 */
    float scale; /* 0x1C */
} M751_SPLASH;

/* A fountain of drops by the river, in one team's camera (event id 6). */
typedef struct M751_FOUNTAIN_s {
    M751_LISTENER listener; /* 0x00 */
    s16 id; /* 0x10 */
    ANIMDATA *anim; /* 0x14 */
    HU3D_PARTICLE *particle; /* 0x18 */
    HuVecF pos; /* 0x1C */
    HuVecF rot; /* 0x28 */
    HuVecF size; /* 0x34 */
    u8 active; /* 0x40 */
    u8 stop; /* 0x41 */
    s32 kind; /* 0x44 */
} M751_FOUNTAIN;

/* A ring of water spreading from a point, drawn by a model hook. */
typedef struct M751_RIPPLE_s {
    M751_LISTENER listener; /* 0x00 */
    M751_MODEL model; /* 0x10 */
    ANIMDATA *anim; /* 0x14 */
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    u8 active; /* 0x30 */
    float time; /* 0x34 */
    float alpha; /* 0x38 */
} M751_RIPPLE;

/* Three rings of water spreading out in turn from a fixed point, drawn by a model hook. */
typedef struct M751_RINGS_s {
    M751_LISTENER listener; /* 0x00 */
    M751_MODEL model; /* 0x10 */
    ANIMDATA *anim; /* 0x14 */
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
    s32 kind; /* 0x3C */
    float phase[3]; /* 0x40 */
} M751_RINGS;

/* A spout of drops rising from a point and falling back (a particle model). */
typedef struct M751_SPOUT_s {
    s16 id; /* 0x00 */
    ANIMDATA *anim; /* 0x04 */
    HU3D_PARTICLE *particle; /* 0x08 */
    HuVecF pos; /* 0x0C */
    HuVecF drift; /* 0x18 */
    u8 active; /* 0x24 */
    u8 stop; /* 0x25 */
} M751_SPOUT;

/* A flat textured mark on the water (a shadow or the finish marker), drawn by a model hook. */
typedef struct M751_MARKER_s {
    M751_LISTENER listener; /* 0x00 */
    M751_MODEL model; /* 0x10 */
    ANIMDATA *anim; /* 0x14 */
    HuVecF pos; /* 0x18 */
    float size; /* 0x24 */
} M751_MARKER;

/* A listener that draws through a hook model. */
typedef struct M751_HOOKBASE_s {
    M751_LISTENER listener; /* 0x00 */
    M751_HOOKOBJ hook; /* 0x10 */
} M751_HOOKBASE;

/* The game's world: the event queue, the object manager and the texture holder. */
typedef struct M751_WORLD_s {
    u32 events; /* 0x00 */
    M751_GOBJMAN man; /* 0x04 */
    M751_TEXHOLD hold; /* 0x34 */
} M751_WORLD;

/* The race timer (event id 0; file 4): the lib timer that runs out the race, and the record
 * timer (an MGTIMER) that counts up the time and shows the best time. */
typedef struct M751_RACETIMER_s {
    M751_LISTENER listener; /* 0x00 */
    M751_TIMER timer; /* 0x10: the countdown */
    u8 on; /* 0x14: the countdown has been started */
    MGTIMER *record; /* 0x18: the race time, shown against the record */
    s32 best; /* 0x1C: the record to show */
} M751_RACETIMER;

/* The progress display (lbl_1_bss_20, 0x68). */
typedef struct M751_PROGRESS_s {
    M751_LISTENER listener; /* 0x00 */
    HuVecF pos[3]; /* 0x10: the bar's and the two markers' screen positions */
    ANIMDATA *anims[3]; /* 0x34 */
    float scale; /* 0x40 */
    float unk44; /* 0x44 */
    float unk48; /* 0x48 */
    float time; /* 0x4C */
    s32 grpId; /* 0x50 */
    M751_EVDISPATCH disp; /* 0x54 */
    M751_PTMF state; /* 0x5C */
} M751_PROGRESS;

/* A fish (0x9C) that leaps at the start and swims ahead of its team's camera. */
typedef struct M751_FISH_s {
    M751_LISTENER listener; /* 0x00 */
    M751_MOTMODEL model; /* 0x10 */
    HuVecF pos; /* 0x20 */
    HuVecF rot; /* 0x2C */
    u32 motion; /* 0x38 */
    s32 kind; /* 0x3C: the team */
    float time; /* 0x40 */
    float wait; /* 0x44 */
    struct M751_MARKER_s *shadow; /* 0x48 */
    HuVecF base; /* 0x4C: where it bobs from at the finish */
    s32 dir; /* 0x58 */
    float speed; /* 0x5C */
    struct M751_SPLASH_s *splash; /* 0x60 */
    u8 splashed; /* 0x64 */
    float jumpTime; /* 0x68 */
    s32 step; /* 0x6C */
    float vy; /* 0x70 */
    HuVecF goalRot; /* 0x74 */
    float shadowDepth; /* 0x80 */
    float airTime; /* 0x84 */
    M751_PTMF state; /* 0x88 */
    M751_EVDISPATCH disp; /* 0x94 */
} M751_FISH;

typedef struct M751_GAME_s {
    M751_MGCORE core; /* 0x000 */
    M751_THREAD thread; /* 0x030 */
    M751_WORLD *world; /* 0x368 */
    s32 winner; /* 0x36C: the winning team, or -1 for a draw */
    M751_RACETIMER *racetimer; /* 0x370 */
    u32 pad374; /* 0x374 */
} M751_GAME;

/* One team's view of the split screen (0x58): its camera, where the camera eases to, and where
 * the view sits on the screen. */
typedef struct M751_TEAMVIEW_s {
    M751_CAMERA cam; /* 0x00 */
    HuVecF goalPos; /* 0x24 */
    HuVecF goalTarget; /* 0x30 */
    u8 pad3C[0xC];
    HuVecF vp; /* 0x48: x, y and width on the screen */
    u8 pad54[4];
} M751_TEAMVIEW;

/* The split-screen camera (lbl_1_bss_18): one view for each team, on camera bits 1 and 2. */
typedef struct M751_SPLITCAM_s {
    M751_LISTENER listener; /* 0x00 */
    M751_TEAMVIEW views[2]; /* 0x10 */
    float time; /* 0xC0 */
    u8 opened; /* 0xC4: the split has opened */
    M751_EVDISPATCH disp; /* 0xC8 */
    M751_PTMF state; /* 0xD0 */
} M751_SPLITCAM;

/* The starter on the bank: waves the start flag, then stands at the finish line for the result. */
typedef struct M751_HOST_s {
    M751_LISTENER listener; /* 0x00 */
    M751_MOTMODEL model; /* 0x10 */
    HuVecF pos; /* 0x20 */
    HuVecF rot; /* 0x2C */
    u32 motion; /* 0x38 */
    float time; /* 0x3C */
    M751_MODEL item; /* 0x40: the flag */
    M751_MARKER *shadow; /* 0x44 */
    M751_EVDISPATCH disp; /* 0x48 */
    M751_PTMF state; /* 0x50 */
} M751_HOST;

/* The starting gate (0x2C). */
typedef struct M751_GATE_s {
    M751_LISTENER listener; /* 0x00 */
    M751_MODEL model; /* 0x10 */
    M751_EVDISPATCH disp; /* 0x14 */
    float time; /* 0x1C */
    M751_PTMF state; /* 0x20 */
} M751_GATE;

/* The team list (lbl_1_bss_8): one player for each team. */
typedef struct M751_TEAMS_s {
    M751_GPLAYER *player[2]; /* 0x00 */
} M751_TEAMS;

/* The crowd (lbl_1_bss_28): the spots along the river where fans stand, and which are taken. */
typedef struct M751_CROWD_s {
    M751_LISTENER listener; /* 0x00 */
    M751_MODEL *model; /* 0x10: the fan model the fans copy */
    M751_VECTOR pos; /* 0x14: HuVecF, one for each spot */
    M751_VECTOR rot; /* 0x20: HuVecF, one for each spot */
    M751_BITVEC taken[2]; /* 0x2C: the spots each team's fans stand at */
} M751_CROWD;

/* A fan in the crowd: watches its team's player, then cheers at the result. */
typedef struct M751_FAN_s {
    M751_LISTENER listener; /* 0x00 */
    M751_MOTMODEL model; /* 0x10 */
    HuVecF pos; /* 0x20 */
    HuVecF rot; /* 0x2C */
    s32 no; /* 0x38: which of the team's two fans */
    s32 kind; /* 0x3C: the team */
    s32 spot; /* 0x40: the crowd spot stood at, or -1 */
    u32 motion; /* 0x44 */
    float time; /* 0x48 */
    M751_MARKER *shadow; /* 0x4C */
    M751_EVDISPATCH disp; /* 0x50 */
    M751_PTMF state; /* 0x58 */
} M751_FAN;

/* A screen copy: copies a team's part of the frame to a texture for its water to show. */
typedef struct M751_SCRCOPY_s {
    M751_LISTENER listener; /* 0x00 */
    M751_HOOKOBJ hook; /* 0x10 */
    GXTexObj tex; /* 0x18 */
    M751_VECTOR buf; /* 0x38: vector<u8> */
    s32 kind; /* 0x44: the team view copied */
} M751_SCRCOPY;

/* The course (lbl_1_bss_4): its collision map and the path the water flows along. */
typedef struct M751_COURSE_s {
    M751_LISTENER listener; /* 0x00 */
    M751_MODEL model; /* 0x10 */
    M751_VECTOR points; /* 0x14: HuVecF */
    M751_VECTOR flow; /* 0x20: HuVecF, one for each stretch between two points */
    u8 pad2C[0x48 - 0x2C]; /* 0x2C */
    u8 unk48; /* 0x48 */
} M751_COURSE;

/* A team's water: the river surface showing the team's screen copy through two scrolling wave maps. */
typedef struct M751_WATER_s {
    M751_LISTENER listener; /* 0x00 */
    M751_MODEL model; /* 0x10 */
    M751_SCRCOPY *copy; /* 0x14 */
    s32 no; /* 0x18 */
    float scroll; /* 0x1C */
    float scroll2; /* 0x20 */
} M751_WATER;

/* The pivot predicate std::sort passes to its partition. */
typedef struct M751_PIVOT_s {
    u8 op;
    s32 *pivot;
} M751_PIVOT;

/* Give the player a new controller, deleting the old one (inlined). */
static inline void M751_SetCtrl(M751_GPLAYER *gp, M751_CTRL *ctrl)
{
    if (gp->ctrl != ctrl) {
        M751_CTRL *old = gp->ctrl;
        if (old) {
            old = ((void *(*)(void *, s16))old->vtbl[2])(old, 1);
        }
        gp->ctrl = ctrl;
    }
}

/* The most bytes a byte list can hold. */
static inline u32 M751_VecMaxU8(M751_VECTOR *vec)
{
    return (u32)-1;
}

#define M751_LESS(x, pred) ((x) < *(pred)->pivot)
#define M751_NOTGREATER(x, pred) (!(*(pred)->pivot < (x)))

/* ---- game data (defined at the end) ---- */
extern M751_PTMF lbl_1_data_0;
extern M751_PTMF lbl_1_data_C;
extern M751_PTMF lbl_1_data_18;
extern M751_PTMF lbl_1_data_24;
extern M751_PTMF lbl_1_data_30[];
extern void *lbl_1_data_48[];
extern void *lbl_1_data_5C[];
extern void *lbl_1_data_70[];
extern void *lbl_1_data_84[];
extern void *lbl_1_data_94[];
extern void *lbl_1_data_A8[];
extern void *lbl_1_data_B8[];
extern void *lbl_1_data_C8[];
extern void *lbl_1_data_D8[];
extern void *lbl_1_data_E8[];
extern void *lbl_1_data_10C[];
extern void *lbl_1_data_130[];
extern char lbl_1_data_140[];
extern char lbl_1_data_15D[];
extern void *lbl_1_data_178[];
extern M751_PTMF lbl_1_data_1A8;
extern M751_PTMF lbl_1_data_1B4;
extern M751_PTMF lbl_1_data_1C0;
extern M751_PTMF lbl_1_data_1CC;
extern M751_PTMF lbl_1_data_1D8;
extern char lbl_1_data_1E4[];
extern M751_PTMF lbl_1_data_1F0;
extern M751_PTMF lbl_1_data_1FC;
extern M751_PTMF lbl_1_data_208;
extern M751_PTMF lbl_1_data_214;
extern M751_PTMF lbl_1_data_220;
extern M751_PTMF lbl_1_data_22C;
extern void *lbl_1_data_238[];
extern void *lbl_1_data_248[];
extern u8 lbl_1_data_258;
extern M751_PTMF lbl_1_data_25C;
extern M751_PTMF lbl_1_data_268;
extern M751_PTMF lbl_1_data_274;
extern M751_PTMF lbl_1_data_280;
extern M751_PTMF lbl_1_data_28C;
extern M751_PTMF lbl_1_data_298;
extern M751_PTMF lbl_1_data_2A4;
extern void *lbl_1_data_2B0[];
extern void *lbl_1_data_2C0[];
extern char lbl_1_data_2D0[];
extern char lbl_1_data_2EE[];
extern char lbl_1_data_30B[];
extern void *lbl_1_data_328[];
extern M751_PTMF lbl_1_data_338;
extern M751_PTMF lbl_1_data_344;
extern M751_PTMF lbl_1_data_350;
extern M751_PTMF lbl_1_data_35C;
extern M751_PTMF lbl_1_data_368;
extern M751_PTMF lbl_1_data_374;
extern M751_PTMF lbl_1_data_380;
extern M751_PTMF lbl_1_data_38C;
extern void *lbl_1_data_398[];
extern void *lbl_1_data_3A8[];
extern s8 lbl_1_data_3B8;
extern M751_PTMF lbl_1_data_3BC;
extern M751_PTMF lbl_1_data_3C8;
extern M751_PTMF lbl_1_data_3D4;
extern M751_PTMF lbl_1_data_3E0;
extern M751_PTMF lbl_1_data_3EC;
extern void *lbl_1_data_3F8[];
extern void *lbl_1_data_408[];
extern void *lbl_1_data_418[];
extern void *lbl_1_data_428[];
extern char lbl_1_data_44C[];
extern char lbl_1_data_461[];
extern char lbl_1_data_47B[];
extern void *lbl_1_data_498[];
extern M751_PTMF lbl_1_data_4A8;
extern M751_PTMF lbl_1_data_4B4;
extern M751_PTMF lbl_1_data_4C0;
extern M751_PTMF lbl_1_data_4CC;
extern M751_PTMF lbl_1_data_4D8;
extern s32 lbl_1_data_4E4[];
extern char lbl_1_data_4EC[];
extern char lbl_1_data_4F3[];
extern char *lbl_1_data_4FC[];
extern M751_PTMF lbl_1_data_504;
extern M751_PTMF lbl_1_data_510;
extern M751_PTMF lbl_1_data_51C;
extern M751_PTMF lbl_1_data_528;
extern M751_PTMF lbl_1_data_534;
extern M751_PTMF lbl_1_data_540;
extern M751_PTMF lbl_1_data_54C[];
extern char *lbl_1_data_594[];
extern void *lbl_1_data_59C[];
extern void *lbl_1_data_5AC[];
extern void *lbl_1_data_5B8[];
extern M751_PTMF lbl_1_data_5C8;
extern M751_PTMF lbl_1_data_5D4;
extern M751_PTMF lbl_1_data_5E0;
extern M751_PTMF lbl_1_data_5EC;
extern M751_PTMF lbl_1_data_5F8;
extern M751_PTMF lbl_1_data_604;
extern M751_PTMF lbl_1_data_610;
extern M751_PTMF lbl_1_data_61C;
extern M751_PTMF lbl_1_data_628;
extern void *lbl_1_data_634[];
extern void *lbl_1_data_644[];
extern float lbl_1_data_658;
extern float lbl_1_data_65C;
extern M751_PTMF lbl_1_data_660;
extern M751_PTMF lbl_1_data_66C;
extern M751_PTMF lbl_1_data_678;
extern M751_PTMF lbl_1_data_684;
extern M751_PTMF lbl_1_data_690;
extern M751_PTMF lbl_1_data_69C;
extern void *lbl_1_data_6A8[];
extern void *lbl_1_data_6B8[];
extern void *lbl_1_data_6C8[];
extern s8 lbl_1_bss_0;
extern M751_COURSE *lbl_1_bss_4;
extern M751_TEAMS *lbl_1_bss_8;
extern M751_TEXHOLD *lbl_1_bss_C;
extern M751_SPLITCAM *lbl_1_bss_18;
extern struct M751_PROGRESS_s *lbl_1_bss_20;
extern struct M751_RACETIMER_s *lbl_1_bss_24;
extern M751_CROWD *lbl_1_bss_28;
extern s32 lbl_1_bss_30;
extern s32 lbl_1_bss_34;
extern s32 lbl_1_bss_38;
extern s32 lbl_1_bss_48;
extern s32 lbl_1_bss_4C;
extern s32 lbl_1_bss_50;
extern float lbl_1_bss_58;
extern s8 lbl_1_bss_5C;
extern s32 lbl_1_bss_60;
extern s32 lbl_1_bss_64;
extern s32 lbl_1_bss_68;
extern s8 lbl_1_bss_6C;
extern s32 lbl_1_bss_70;
extern s8 lbl_1_bss_74;

/* ---- game types ---- */


/* ---- prototypes ---- */
void fn_1_0(M751_CTRL *ctrl);
float fn_1_A0(HuVecF *dir);
M751_PADCTRL *fn_1_F8(M751_PADCTRL *ctrl, M751_GPLAYER *player);
void fn_1_144(M751_PADCTRL *ctrl, M751_INPUT *input);
M751_COMCTRL *fn_1_3D8(M751_COMCTRL *ctrl, M751_GPLAYER *player, s32 level);
M751_COMCTRL *fn_1_5A4(M751_COMCTRL *ctrl, s16 del);
void fn_1_61C(M751_COMCTRL *ctrl, s32 mode);
void fn_1_6C4(M751_COMCTRL *ctrl, M751_INPUT *input);
void fn_1_714(M751_COMCTRL *ctrl, M751_INPUT *input);
void fn_1_718(M751_COMCTRL *ctrl);
void fn_1_7BC(M751_COMCTRL *ctrl, M751_INPUT *input);
void fn_1_B9C(M751_COMCTRL *ctrl);
void fn_1_C40(M751_COMCTRL *ctrl);
M751_CTRL *fn_1_CE4(M751_CTRL *ctrl, s16 del);
void fn_1_D3C(M751_CTRL *ctrl);
M751_PTMFHANDLER *fn_1_D40(M751_PTMFHANDLER *handler, s16 del);
void fn_1_DAC(M751_EVDISPATCH *disp, M751_BOUND *bound, s32 key);
M751_CTRL *fn_1_E5C(M751_CTRL *ctrl, s16 del);
M751_PTMFHANDLER *fn_1_EB4(M751_PTMFHANDLER *handler, s16 del);
void fn_1_F20(M751_PTMFHANDLER *handler, M751_EVMSG *msg);
M751_HOOKBASE *fn_1_F6C(M751_HOOKBASE *obj);
M751_HOOKBASE *fn_1_FF0(M751_HOOKBASE *obj, s16 del);
void fn_1_1094(M751_SPRAY *spray);
void fn_1_1098(M751_HOOKBASE *obj, Mtx mtx);
void fn_1_10C4(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M751_SPRAY *fn_1_1108(M751_SPRAY *spray, s32 no);
M751_SPRAY *fn_1_12D8(M751_SPRAY *spray, s16 del);
void fn_1_1338(M751_SPRAY *spray, HU3D_PARTICLE_DATA *data);
void fn_1_14E8(M751_SPRAY *spray, Mtx mtx);
void fn_1_186C(M751_SPRAY *spray, HuVecF *pos, float power);
void fn_1_18E0(M751_SPRAY *spray, HuVecF *pos);
void fn_1_1AE8(M751_SPRAY *spray);
void fn_1_1AF4(M751_SPRAY *spray, s32 camBit);
void fn_1_1B30(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M751_SPLASH *fn_1_1B74(M751_SPLASH *splash);
M751_SPRAY *fn_1_1D20(M751_SPRAY *spray, s16 del);
void fn_1_1D80(M751_SPLASH *splash, HU3D_PARTICLE_DATA *data);
void fn_1_1F4C(M751_SPLASH *splash, Mtx mtx);
void fn_1_2144(M751_SPLASH *splash, HuVecF *pos, float scale);
void fn_1_23A0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M751_FOUNTAIN *fn_1_23E4(M751_FOUNTAIN *obj, s32 kind, HuVecF *pos, HuVecF *size, HuVecF *rot);
M751_FOUNTAIN *fn_1_260C(M751_FOUNTAIN *obj, s16 del);
void fn_1_2684(M751_FOUNTAIN *obj);
void fn_1_2760(M751_FOUNTAIN *obj, HU3D_PARTICLE_DATA *data);
void fn_1_2950(M751_FOUNTAIN *obj, Mtx mtx);
void fn_1_2CEC(M751_FOUNTAIN *obj, HuVecF *pos);
void fn_1_2F34(M751_SPRAY *spray);
void fn_1_2F40(M751_SPRAY *spray, s32 camBit);
void fn_1_2F7C(HU3D_MODEL *model, Mtx mtx);
M751_RIPPLE *fn_1_2FB4(M751_RIPPLE *ripple, s32 kind);
M751_MODEL *fn_1_30A4(M751_MODEL *model, s16 del);
M751_RIPPLE *fn_1_3104(M751_RIPPLE *ripple, s16 del);
void fn_1_318C(M751_RIPPLE *ripple, HuVecF *pos, HuVecF *rot, float alpha);
void fn_1_31E4(M751_RIPPLE *ripple, s32 camBit);
void fn_1_321C(M751_RIPPLE *ripple);
void fn_1_3278(M751_RIPPLE *ripple, Mtx mtx);
void fn_1_3770(HU3D_MODEL *model, Mtx mtx);
M751_RINGS *fn_1_37A8(M751_RINGS *rings, s32 kind, HuVecF *pos, HuVecF *rot, HuVecF *scale);
M751_RINGS *fn_1_3918(M751_RINGS *rings, s16 del);
void fn_1_39A0(M751_RINGS *rings);
void fn_1_3B24(M751_RINGS *rings, Mtx mtx);
void fn_1_3FE0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M751_SPOUT *fn_1_4024(M751_SPOUT *spout, s32 kind);
M751_SPRAY *fn_1_4214(M751_SPRAY *spray, s16 del);
void fn_1_4274(M751_SPOUT *spout, HU3D_PARTICLE_DATA *data);
void fn_1_440C(M751_SPOUT *spout, Mtx mtx);
void fn_1_4748(M751_SPOUT *spout, HuVecF *pos);
void fn_1_47B0(M751_SPOUT *spout, HuVecF *drift);
void fn_1_47CC(M751_SPOUT *spout, HuVecF *pos);
void fn_1_49BC(M751_SPRAY *spray);
void fn_1_49C8(M751_SPRAY *spray, s32 camBit);
void fn_1_4A04(HU3D_MODEL *model, Mtx mtx);
M751_MARKER *fn_1_4A3C(M751_MARKER *marker, s32 camBit, float size, s32 layer);
M751_RIPPLE *fn_1_4B4C(M751_RIPPLE *ripple, s16 del);
void fn_1_4BD4(M751_MARKER *marker, HuVecF *pos);
void fn_1_4BF0(M751_MARKER *marker, s32 camBit);
void fn_1_4C28(M751_MARKER *marker);
void fn_1_4C2C(M751_MARKER *marker, u8 show);
void fn_1_4C80(M751_MARKER *marker, Mtx mtx);
M751_HOOKBASE *fn_1_502C(M751_HOOKBASE *obj, s16 del);
asm void fn_1_50AC(void);
asm void fn_1_50B4(void);
asm void fn_1_50BC(void);
ANIMDATA *fn_1_50C4(u32 dataNum);
M751_TEXHOLD *fn_1_5110(M751_TEXHOLD *hold);
M751_VECTOR *fn_1_5490(M751_VECTOR *vec, s16 del);
M751_VECTOR *fn_1_5524(M751_VECTOR *vec, s16 del);
M751_VECTOR *fn_1_55B0(M751_VECTOR *vec, s16 del);
M751_VECTOR *fn_1_5644(M751_VECTOR *vec, s16 del);
M751_TEXHOLD *fn_1_56D0(M751_TEXHOLD *hold, s16 del);
void fn_1_585C(M751_TEXHOLD *hold);
void fn_1_58A0(M751_TEXHOLD *hold);
void fn_1_58E4(M751_TEXHOLD *hold);
void fn_1_5B2C(M751_TEXHOLD *hold);
void fn_1_5B9C(M751_TEXHOLD *hold);
void fn_1_5CF0(M751_TEXHOLD *hold);
void fn_1_5F50(M751_TEXHOLD *texhold);
void fn_1_5F54(M751_TEXHOLD *hold);
void fn_1_5F98(M751_TEXHOLD *hold, M751_EVMSG *msg);
void fn_1_6010(M751_TEXHOLD *texhold, M751_EVMSG *evmsg);
void fn_1_6014(M751_TEXHOLD *hold, M751_EVMSG *msg);
M751_VECTOR *fn_1_605C(M751_VECTOR *vec, s16 del);
M751_TEXHOLD *fn_1_6498(M751_TEXHOLD *hold, s16 del);
void fn_1_64F4(M751_VECTOR *vec);
M751_GAME *fn_1_6590(M751_GAME *game);
M751_GAME *fn_1_6694(M751_GAME *game, s16 del);
void fn_1_679C(M751_GAME *game);
void fn_1_6824(M751_GAME *game);
void fn_1_685C(M751_GAME *game);
u8 fn_1_6B48(M751_GAME *game);
M751_VECTOR *fn_1_6C28(M751_VECTOR *vec, s16 del);
M751_VECTOR *fn_1_6CBC(M751_VECTOR *vec, s16 del);
void fn_1_6D48(M751_GAME *game);
u8 fn_1_6EC8(M751_GAME *game);
u8 fn_1_6F88(M751_GAME *game);
void fn_1_70B4(M751_GAME *game);
M751_CTRL **fn_1_70B8(M751_CTRL **owner, s16 del);
M751_WORLD **fn_1_7134(M751_WORLD **owner, s16 del);
void fn_1_71C8(void);
asm void fn_1_7258(void);
asm void fn_1_7260(void);
M751_HOST *fn_1_7268(M751_HOST *host, HuVecF *pos, HuVecF *rot);
void fn_1_7704(M751_HOST *host, u32 dataNum, u8 loop, float time, float shift);
M751_HOST *fn_1_7790(M751_HOST *host, s16 del);
void fn_1_7830(M751_HOST *host);
void fn_1_7878(M751_HOST *host);
void fn_1_787C(M751_HOST *host);
void fn_1_7988(M751_HOST *host);
void fn_1_7A24(M751_HOST *host);
void fn_1_7B14(M751_HOST *host, M751_EVMSG *msg);
void fn_1_7BA4(M751_HOST *host, M751_EVMSG *msg);
void fn_1_7C24(M751_HOST *host, M751_EVMSG *msg);
void fn_1_7DE0(M751_HOST *host, M751_EVMSG *msg);
void fn_1_7EFC(M751_EVDISPATCH *disp, M751_BOUND *bound, s32 key);
M751_PTMFHANDLER *fn_1_7FAC(M751_PTMFHANDLER *handler, s16 del);
void fn_1_8018(M751_PTMFHANDLER *handler, M751_EVMSG *msg);
M751_TEAMS *fn_1_8064(M751_TEAMS *teams);
M751_TEAMS *fn_1_80A4(M751_TEAMS *teams, s16 del);
void fn_1_8108(M751_TEAMS *teams, s32 no, M751_GPLAYER *gp);
M751_GPLAYER *fn_1_8114(M751_TEAMS *teams, s32 no);
s32 fn_1_8120(M751_TEAMS *teams, s32 kind);
HuVecF fn_1_8170(M751_TEAMS *teams, s32 kind, s32 i);
s32 fn_1_829C(M751_TEAMS *teams, s32 kind, HuVecF *pos, HuVecF *prev, HuVecF *next);
M751_TEAMS *fn_1_8620(M751_TEAMS *teams, s16 del);
float fn_1_867C(float from, float to, float rate);
float fn_1_8780(HuVecF *dir);
M751_CROWD *fn_1_87D8(M751_CROWD *crowd);
M751_CROWD *fn_1_8BC4(M751_CROWD *crowd, s16 del);
void fn_1_8CA0(M751_CROWD *crowd);
u8 fn_1_8CA4(M751_CROWD *crowd, s32 kind, s32 i);
void fn_1_8D04(M751_CROWD *crowd, s32 kind, s32 i, u8 taken);
s32 fn_1_8D70(M751_CROWD *crowd, s32 kind, HuVecF *camPos);
HuVecF fn_1_8E64(M751_CROWD *crowd, s32 i);
HuVecF fn_1_8EA8(M751_CROWD *crowd, s32 i);
M751_FAN *fn_1_8EEC(M751_FAN *fan, M751_MODEL *model, s32 no, s32 kind);
void fn_1_92C0(M751_FAN *fan, u32 dataNum, u8 loop, float time, float shift);
M751_FAN *fn_1_934C(M751_FAN *fan, s16 del);
void fn_1_93C8(M751_FAN *fan);
void fn_1_9428(M751_FAN *fan);
void fn_1_942C(M751_FAN *fan);
void fn_1_9970(M751_FAN *fan, M751_EVMSG *msg);
void fn_1_9A28(M751_FAN *fan, M751_EVMSG *msg);
void fn_1_9C24(M751_FAN *fan, M751_EVMSG *msg);
M751_BITVEC *fn_1_9D10(M751_BITVEC *vec, s16 del);
M751_BITVEC *fn_1_9D84(M751_BITVEC *vec);
M751_VECTOR *fn_1_9DA0(M751_VECTOR *vec, s16 del);
M751_VECTOR *fn_1_9E00(M751_VECTOR *vec, s16 del);
u8 fn_1_9E58(M751_BITVEC *vec, u32 idx);
void fn_1_9EA4(M751_BITVEC *vec, u32 idx, u8 value);
M751_BITITER fn_1_9F08(M751_BITVEC *vec, M751_BITITER *pos, u8 *value);
M751_BITITER fn_1_9FF4(M751_BITVEC *vec, u32 idx);
M751_PTMFHANDLER *fn_1_A6A8(M751_PTMFHANDLER *handler, s16 del);
void fn_1_A714(M751_BITVEC *vec, M751_BITITER *pos, u32 n, u8 *value);
void fn_1_A9E4(M751_BITVEC *vec, u32 start, u32 n, u8 value);
void fn_1_AB38(M751_BITVEC *vec, u32 *src, u32 from, u32 to, u32 dst);
void fn_1_AC38(M751_BITVEC *vec, M751_BITITER *pos, u32 n);
u32 fn_1_ADAC(M751_BITVEC *vec);
M751_CROWD *fn_1_ADF8(M751_CROWD *crowd, s16 del);
void fn_1_AE54(M751_EVDISPATCH *disp, M751_BOUND *bound, s32 key);
void fn_1_AF04(M751_PTMFHANDLER *handler, M751_EVMSG *msg);
void ObjectSetup(void);
void fn_1_AFB0(void);
M751_SPLITCAM *fn_1_B030(M751_SPLITCAM *cam);
HuVecF fn_1_B610(M751_SPLITCAM *cam, s32 i);
HuVecF fn_1_B638(M751_SPLITCAM *cam, s32 i);
void fn_1_B660(M751_SPLITCAM *cam, s32 i, HuVecF *pos, HuVecF *target);
float fn_1_B6B0(M751_SPLITCAM *cam, s32 i, HuVecF *pos);
void fn_1_B740(M751_SPLITCAM *cam);
void fn_1_B7D8(M751_SPLITCAM *cam);
void fn_1_B7DC(M751_SPLITCAM *cam);
void fn_1_BB98(M751_SPLITCAM *cam);
void fn_1_BBEC(M751_SPLITCAM *cam);
void fn_1_BBF0(M751_SPLITCAM *cam, M751_EVMSG *msg);
void fn_1_BC34(M751_SPLITCAM *cam, M751_EVMSG *msg);
void fn_1_BC78(M751_SPLITCAM *cam, M751_EVMSG *msg);
void fn_1_BF20(M751_SPLITCAM *cam, s32 i, float t);
M751_SPLITCAM *fn_1_C000(M751_SPLITCAM *cam, s16 del);
M751_SPLITCAM *fn_1_C088(M751_SPLITCAM *cam, s16 del);
void fn_1_C0E4(M751_EVDISPATCH *disp, M751_BOUND *bound, s32 key);
M751_PTMFHANDLER *fn_1_C194(M751_PTMFHANDLER *handler, s16 del);
void fn_1_C200(M751_PTMFHANDLER *handler, M751_EVMSG *msg);
M751_SCRCOPY *fn_1_C24C(M751_SCRCOPY *copy, s32 kind);
M751_VECTOR *fn_1_C3C4(M751_VECTOR *vec, s16 del);
M751_VECTOR *fn_1_C458(M751_VECTOR *vec, s16 del);
M751_SCRCOPY *fn_1_C4E4(M751_SCRCOPY *copy, s16 del);
void fn_1_C640(M751_SCRCOPY *copy);
void fn_1_C644(M751_SCRCOPY *copy, Mtx view);
M751_COURSE *fn_1_C7BC(M751_COURSE *course);
M751_COURSE *fn_1_C9FC(M751_COURSE *course, s16 del);
void fn_1_CAE4(M751_COURSE *course);
void fn_1_CB08(M751_COURSE *course);
HuVecF fn_1_CB18(M751_COURSE *course, HuVecF *pos);
u8 fn_1_CC50(M751_COURSE *course, HuVecF *pos, HuVecF *prev, HuVecF *next);
M751_WATER *fn_1_CD70(M751_WATER *water, s32 no);
M751_RIPPLE *fn_1_CFC8(M751_RIPPLE *ripple, s16 del);
void fn_1_D050(void *unused, s16 modelId, float r, float g, float b);
void fn_1_D16C(M751_WATER *water);
void fn_1_D200(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *mat);
void fn_1_D240(M751_WATER *water, HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *mat);
M751_GATE *fn_1_D6E8(M751_GATE *gate);
M751_GATE *fn_1_D84C(M751_GATE *gate, s16 del);
void fn_1_D8E0(M751_GATE *gate);
void fn_1_D928(M751_GATE *gate, M751_EVMSG *msg);
void fn_1_D9A0(M751_GATE *gate);
void fn_1_DA44(M751_GATE *gate);
void fn_1_DAD0(M751_GATE *gate);
M751_VECTOR *fn_1_DAD4(M751_VECTOR *vec, s16 del);
void fn_1_DB58(M751_VECTOR *vec, u32 num, void *value);
M751_PTMFHANDLER *fn_1_DC50(M751_PTMFHANDLER *handler, s16 del);
M751_COURSE *fn_1_DCBC(M751_COURSE *course, s16 del);
void fn_1_DD18(M751_EVDISPATCH *disp, M751_BOUND *bound, s32 key);
void fn_1_DDC8(M751_PTMFHANDLER *handler, M751_EVMSG *msg);
asm void fn_1_DE14(void);
asm void fn_1_DE1C(void);
float fn_1_DE24(float from, float to, float rate);
M751_CTRL *fn_1_DF28(M751_GPLAYER *player, s32 playerNo);
M751_GPLAYER *fn_1_DFF0(M751_GPLAYER *gp, s32 no, s32 *order);
M751_GPLAYER *fn_1_E988(M751_GPLAYER *gp, s16 del);
void fn_1_EAAC(M751_GPLAYER *gp);
void fn_1_EAF0(M751_GPLAYER *gp);
void fn_1_ECF4(M751_GPLAYER *gp);
void fn_1_F058(M751_GPLAYER *gp);
void fn_1_F120(M751_COLBODY *body, void *user);
void fn_1_F194(M751_GPLAYER *gp, u32 attr);
void fn_1_F19C(M751_GPLAYER *gp, s32 no);
void fn_1_F23C(M751_GPLAYER *gp, HuVecF *pos, HuVecF *rot);
void fn_1_F7C4(M751_GPLAYER *gp, float dir, float amount);
void fn_1_F8B4(M751_GPLAYER *gp, s32 mode);
void fn_1_F9FC(M751_GPLAYER *gp);
void fn_1_FDBC(M751_GPLAYER *gp);
void fn_1_FDC8(M751_GPLAYER *gp);
void fn_1_1007C(M751_GPLAYER *gp);
void fn_1_10128(M751_GPLAYER *gp);
void fn_1_1035C(M751_GPLAYER *gp);
void fn_1_104B0(M751_GPLAYER *gp);
void fn_1_104B4(M751_GPLAYER *gp);
void fn_1_106B4(M751_GPLAYER *gp, u32 motId, u8 loop, float shift);
void fn_1_10754(M751_GPLAYER *gp, M751_EVMSG *msg);
void fn_1_108EC(M751_GPLAYER *gp, M751_EVMSG *msg);
void fn_1_10A38(M751_GPLAYER *gp, M751_EVMSG *msg);
void fn_1_10B84(M751_GPLAYER *gp, M751_EVMSG *msg);
void fn_1_10FFC(M751_GPLAYER *gp, M751_EVMSG *msg);
void fn_1_1116C(M751_GPLAYER *gp, Mtx out);
M751_BODY *fn_1_111A0(M751_BODY *body, s16 del);
M751_CTRL **fn_1_111F8(M751_CTRL **owner, s16 del);
void fn_1_11274(M751_EVDISPATCH *disp, M751_BOUND *bound, s32 key);
M751_PTMFHANDLER *fn_1_11324(M751_PTMFHANDLER *handler, s16 del);
void fn_1_11390(M751_PTMFHANDLER *handler, M751_EVMSG *msg);
void fn_1_113DC(void);
float fn_1_1145C(HuVecF *dir);
float fn_1_114B4(float from, float to, float rate);
M751_FISH *fn_1_115B8(M751_FISH *fish, M751_MODEL *model, s32 kind, s32 motNo, HuVecF *pos, HuVecF *rot);
void fn_1_11A40(M751_FISH *fish, u32 dataNum, u8 loop);
M751_FISH *fn_1_11AD4(M751_FISH *fish, s16 del);
void fn_1_11B50(M751_FISH *fish);
void fn_1_11C7C(M751_FISH *fish);
void fn_1_11C80(M751_FISH *fish);
void fn_1_11F54(M751_FISH *fish);
void fn_1_121C4(M751_FISH *fish);
void fn_1_12348(M751_FISH *fish);
void fn_1_12438(M751_FISH *fish, M751_EVMSG *msg);
void fn_1_1247C(M751_FISH *fish, M751_EVMSG *msg);
void fn_1_124D0(M751_FISH *fish, M751_EVMSG *msg);
void fn_1_12624(M751_EVDISPATCH *disp, M751_BOUND *bound, s32 key);
M751_PTMFHANDLER *fn_1_126D4(M751_PTMFHANDLER *handler, s16 del);
void fn_1_12740(M751_PTMFHANDLER *handler, M751_EVMSG *msg);
void fn_1_1278C(Mtx44 m);
M751_BODY *fn_1_12890(M751_BODY *body);
M751_BODY *fn_1_12908(M751_BODY *body, float w, float h, float d, float mass);
void fn_1_12970(M751_BODY *body);
void fn_1_12E98(M751_BODY *body, float w, float h, float d, float mass);
void fn_1_13020(M751_BODY *body);
void fn_1_130D4(M751_BODY *body, HuVecF *point, HuVecF *force);
void fn_1_131F0(M751_BODY *body, float dt);
void fn_1_132B0(M751_BODY *body);
void fn_1_13314(M751_BODY *body, Mtx out);
void fn_1_13348(M751_BODY *body, Mtx out);
void fn_1_1337C(M751_BODY *body, float dt);
void fn_1_134EC(M751_BODY *body, HuVecF *point);
void fn_1_1365C(M751_BODY *body, HuVecF *point);
HuVecF fn_1_13950(M751_BODY *body);
HuVecF fn_1_1396C(M751_BODY *body);
void fn_1_13988(M751_BODY *body, HuVecF *pos);
HuVecF fn_1_139E8(M751_BODY *body);
void fn_1_13A04(M751_BODY *body, HuVecF *vel);
HuVecF fn_1_13A20(M751_BODY *body);
void fn_1_13A3C(M751_BODY *body, HuVecF *force);
HuVecF fn_1_13A58(M751_BODY *body);
HuVecF fn_1_13A74(M751_BODY *body);
HuVecF fn_1_13A90(M751_BODY *body);
void fn_1_13AAC(M751_BODY *body, HuVecF *mom);
void fn_1_13AC8(M751_BODY *body, HuVecF *angMom);
M751_RACETIMER *fn_1_13AE4(M751_RACETIMER *rt, s32 best);
M751_RACETIMER *fn_1_13BA0(M751_RACETIMER *rt, s16 del);
void fn_1_13C34(M751_RACETIMER *rt);
void fn_1_13C84(M751_RACETIMER *rt);
void fn_1_13CCC(M751_RACETIMER *rt);
void fn_1_13D08(M751_RACETIMER *rt);
void fn_1_13D3C(M751_RACETIMER *rt);
void fn_1_13D6C(M751_RACETIMER *rt);
u8 fn_1_13D98(M751_RACETIMER *rt);
s32 fn_1_13DF4(M751_RACETIMER *rt);
void fn_1_13E24(M751_RACETIMER *rt, s32 time);
M751_PROGRESS *fn_1_13E5C(M751_PROGRESS *prog);
M751_PROGRESS *fn_1_1425C(M751_PROGRESS *prog, s16 del);
void fn_1_142E8(M751_PROGRESS *prog);
void fn_1_14330(M751_PROGRESS *prog);
void fn_1_14334(M751_PROGRESS *prog);
void fn_1_14444(M751_PROGRESS *prog, M751_EVMSG *msg);
void fn_1_144FC(M751_PROGRESS *prog, M751_EVMSG *msg);
void fn_1_1458C(M751_PROGRESS *prog, s32 no, HuVecF *pos);
M751_RACETIMER *fn_1_14650(M751_RACETIMER *rt, s16 del);
M751_PROGRESS *fn_1_146AC(M751_PROGRESS *prog, s16 del);
void fn_1_14708(M751_RACETIMER *rt);
void fn_1_1470C(M751_EVDISPATCH *disp, M751_BOUND *bound, s32 key);
M751_PTMFHANDLER *fn_1_147BC(M751_PTMFHANDLER *handler, s16 del);
void fn_1_14828(M751_PTMFHANDLER *handler, M751_EVMSG *msg);
void fn_1_14874(s32 *order, s32 num);
void fn_1_14928(s32 *out);
void fn_1_14A04(s32 *out);
void fn_1_14AE0(s32 *out);
void fn_1_14BBC(s32 *order);
void fn_1_14C78(s32 *first, s32 *last);
void fn_1_14EDC(s32 *a, s32 *b, s32 *c);
s32 *fn_1_14FCC(s32 *first, s32 *last, M751_PIVOT *pred);
s32 *fn_1_152F8(s32 *first, s32 *last, M751_PIVOT *pred);
void fn_1_156E0(s32 *first, s32 *last);
/* ==== File 1 (0x0-0x7244) ==== */

/* Binds a member function to an object and registers it for an event key. */
static inline void M751_Bind(M751_EVDISPATCH *disp, M751_PTMF ptmf, void *obj, s32 key)
{
    M751_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_DAC(disp, &bound, key);
}

/* The computer controller's two states (lbl_1_data_30), filled the first time they are needed. */
static inline M751_PTMF *M751_ComStates(void)
{
    if (!lbl_1_bss_0) {
        lbl_1_data_30[0] = lbl_1_data_18;
        lbl_1_data_30[1] = lbl_1_data_24;
        lbl_1_bss_0 = 1;
    }
    return lbl_1_data_30;
}

/* How fast a computer rows by level (lowest and highest speed). */
static const float lbl_1_rodata_4C[4][2] = { { 0.1f, 1.0f }, { 0.2f, 1.0f }, { 0.3f, 1.0f }, { 0.6f, 1.0f } };

/* Picks a new speed every second. */
static inline void M751_ComSpeed(M751_COMCTRL *ctrl)
{
    ctrl->time += 1.0 / 60.0;
    if (ctrl->time >= 1.0f) {
        ctrl->speed = fn_1_2C954(lbl_1_rodata_4C[ctrl->level][0], lbl_1_rodata_4C[ctrl->level][1]);
        ctrl->time = 0.0f;
    }
}

/* How far ahead along the course a computer looks, and how far to the side it may steer, by level. */
static const float lbl_1_rodata_78[4] = { 0.0f, 100.0f, 200.0f, 300.0f };

static const float lbl_1_rodata_88[4] = { 300.0f, 200.0f, 200.0f, 50.0f };

static const HuVecF lbl_1_rodata_98 = { 0.0f, 0.0f, 1.0f };

/* Start one drop of a spray (fn_1_1338, inlined where the original inlined it). */
static inline void M751_SprayDrop(M751_SPRAY *spray, HU3D_PARTICLE_DATA *data)
{
    s32 r;

    data->time = 0;
    data->parManId = (fn_1_2C870() & 0xF) + 10;
    data->vel.x = 0.0f;
    data->vel.y = 0.016666666666666666 * (150.0f + fn_1_2C91C(200.0f));
    data->vel.z = 0.0f;
    data->accel.x = 200.0f * spray->power;
    data->pos.x = spray->pos.x;
    data->pos.y = spray->pos.y;
    data->pos.z = spray->pos.z;
    data->pos.x += 100.0f * fn_1_2C954(-0.2f, 0.2f);
    data->pos.z += 100.0f * fn_1_2C954(-0.2f, 0.2f);
    data->scale = 100.0f * (0.2f + fn_1_2C91C(0.2f));
    data->zRot = 0.017453292f * fn_1_2C91C(360.0f);
    r = fn_1_2C870();
    data->color.a = 0;
}

static inline M751_TEXHOLD *M751_TexHold(void)
{
    return lbl_1_bss_C;
}

/* Start one drop of a splash (fn_1_1D80, inlined where the original inlined it). */
static inline void M751_SplashDrop(M751_SPLASH *splash, HU3D_PARTICLE_DATA *data)
{
    s32 r;

    data->time = 0;
    data->parManId = (fn_1_2C870() & 7) + 3;
    data->vel.x = 0.016666666666666666 * (100.0f * fn_1_2C954(-2.0f, 2.0f));
    data->vel.y = 0.016666666666666666 * (150.0f + fn_1_2C91C(200.0f));
    data->vel.z = 0.016666666666666666 * (100.0f * fn_1_2C954(-2.0f, 2.0f));
    PSVECScale(&data->vel, &data->vel, splash->scale);
    data->pos.x = splash->pos.x;
    data->pos.y = splash->pos.y;
    data->pos.z = splash->pos.z;
    data->pos.y = 0.0f;
    data->scale = splash->scale * (100.0f * (0.4f + fn_1_2C91C(0.4f)));
    data->zRot = 0.017453292f * fn_1_2C91C(360.0f);
    r = fn_1_2C870();
    data->color.a = 0;
}

/* Start one drop of a fountain (fn_1_2760, inlined where the original inlined it). */
static inline void M751_FountainDrop(M751_FOUNTAIN *obj, HU3D_PARTICLE_DATA *data)
{
    float dist;
    float angle;
    s32 unused;

    data->time = 0;
    data->parManId = (fn_1_2C870() & 0xF) + 10;
    data->vel.x = 0.0f;
    data->vel.y = 0.016666666666666666 * (150.0f + fn_1_2C91C(200.0f));
    data->vel.z = 0.016666666666666666 * fn_1_2C91C(100.0f);
    dist = 100.0f * obj->size.z;
    angle = 3.141592653589793 * (30.0f + fn_1_2C91C(120.0f)) / 180.0;
    data->pos.x = dist * cos(angle);
    data->pos.y = 0.0f;
    data->pos.z = dist * sin(angle);
    data->scale = 0.5f * obj->size.z * (100.0f * (0.4f + fn_1_2C91C(0.2f)));
    data->zRot = 0.017453292f * fn_1_2C91C(360.0f);
    unused = fn_1_2C870();
    data->color.a = 0;
}

static const GXColor lbl_1_rodata_178 = { 0xE0, 0xFF, 0xFF, 0x00 };

/* Start one drop of a spout (fn_1_4274, inlined where the original inlined it). */
static inline void M751_SpoutDrop(M751_SPOUT *spout, HU3D_PARTICLE_DATA *data)
{
    s32 r;

    data->time = 0;
    data->parManId = (fn_1_2C870() & 0xF) + 10;
    data->vel.x = 0.0f;
    data->vel.y = 0.016666666666666666 * (150.0f + fn_1_2C91C(200.0f));
    data->vel.z = 0.0f;
    data->pos.x = spout->pos.x;
    data->pos.y = spout->pos.y;
    data->pos.z = spout->pos.z;
    data->pos.x += 100.0f * fn_1_2C954(-0.2f, 0.2f);
    data->pos.z += 100.0f * fn_1_2C954(-0.2f, 0.2f);
    data->scale = 100.0f * (0.2f + fn_1_2C91C(0.2f));
    data->zRot = 0.017453292f * fn_1_2C91C(360.0f);
    r = fn_1_2C870();
    data->color.a = 0;
}

/* Read a controller's input for this frame. */
void fn_1_0(M751_CTRL *ctrl)
{
    ctrl->input.x = 0.0f;
    ctrl->input.y = 0.0f;
    ctrl->input.trigL = 0.0f;
    ctrl->input.trigR = 0.0f;
    ctrl->input.mag = 0.0f;
    ctrl->input.btn = 0;
    ctrl->input.btnHeld = 0;
    ((void (*)(M751_CTRL *, M751_INPUT *))ctrl->vtbl[3])(ctrl, &ctrl->input);
}

/* The heading of a direction in degrees (0 along +z, 90 along +x). */
float fn_1_A0(HuVecF *dir)
{
    return (180.0 * atan2(dir->x, dir->z)) / M_PI;
}

M751_PADCTRL *fn_1_F8(M751_PADCTRL *ctrl, M751_GPLAYER *player)
{
    ctrl->base.vtbl = lbl_1_data_70;
    ctrl->base.player = player;
    ctrl->base.vtbl = lbl_1_data_5C;
    ctrl->padNo = GwPlayerConf[player->base.playerNo].padNo;
    return ctrl;
}

/* Read the pad into a pad controller's input. */
void fn_1_144(M751_PADCTRL *ctrl, M751_INPUT *input)
{
    s32 padNo = ctrl->padNo;
    float x = HuPadStkXf[padNo];
    float y = HuPadStkYf[padNo];
    input->x = x;
    input->y = y;
    input->mag = sqrtf(x * x + y * y);
    input->btn = HuPadBtnDown[padNo];
    input->btnHeld = HuPadBtn[padNo];
    input->trigL = HuPadTrigLf[padNo];
    input->trigR = HuPadTrigRf[padNo];
}

/* A computer controller: rows along the course's line at a speed that changes every second. */
M751_COMCTRL *fn_1_3D8(M751_COMCTRL *ctrl, M751_GPLAYER *player, s32 level)
{
    ctrl->base.vtbl = lbl_1_data_70;
    ctrl->base.player = player;
    ctrl->base.vtbl = lbl_1_data_48;
    ctrl->level = level;
    ctrl->lane = -1;
    ctrl->offset = 0.0f;
    ctrl->time = 0.0f;
    ctrl->speed = 1.0f;
    fn_1_22AA4(&ctrl->disp, 0);
    M751_Bind(&ctrl->disp, lbl_1_data_0, ctrl, 2);
    M751_Bind(&ctrl->disp, lbl_1_data_C, ctrl, 3);
    fn_1_61C(ctrl, 0);
    return ctrl;
}

M751_COMCTRL *fn_1_5A4(M751_COMCTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.vtbl = lbl_1_data_48;
        fn_1_22B38(&ctrl->disp, -1);
        if (ctrl) {
            ctrl->base.vtbl = lbl_1_data_70;
        }
        if (del > 0) {
            fn_1_19C9C(ctrl);
        }
    }
    return ctrl;
}

void fn_1_61C(M751_COMCTRL *ctrl, s32 mode)
{
    ctrl->state = M751_ComStates()[mode];
    ctrl->mode = mode;
}

void fn_1_6C4(M751_COMCTRL *ctrl, M751_INPUT *input)
{
    if (fn_1_19A54(&ctrl->state)) {
        M751_CALLPTMF2(ctrl->state, ctrl, input);
    }
}

void fn_1_714(M751_COMCTRL *ctrl, M751_INPUT *input) { }

void fn_1_718(M751_COMCTRL *ctrl)
{
    M751_ComSpeed(ctrl);
}

/* Rowing: pulls the left and right triggers to turn toward the next point of the course, offset
 * to one side by a random amount that is picked anew on each stretch. */
void fn_1_7BC(M751_COMCTRL *ctrl, M751_INPUT *input)
{
    HuVecF pos;
    HuVecF next;
    HuVecF prev;
    HuVecF dir;
    Mtx mtx;
    float heading;
    float target;
    float diff;
    float range;
    s32 lane;

    M751_ComSpeed(ctrl);
    pos = ctrl->base.player->pos;
    pos.z -= lbl_1_rodata_78[ctrl->level];
    fn_1_1116C(ctrl->base.player, mtx);
    PSMTXMultVec(mtx, &lbl_1_rodata_98, &dir);
    heading = (180.0 * atan2(dir.x, dir.z)) / M_PI;
    lane = fn_1_829C(lbl_1_bss_8, ctrl->level, &pos, &prev, &next);
    if (ctrl->lane != lane) {
        ctrl->lane = lane;
        range = lbl_1_rodata_88[ctrl->level];
        ctrl->offset = fn_1_2C954(-range, range);
    }
    next.x += ctrl->offset;
    PSVECSubtract(&next, &pos, &dir);
    PSVECNormalize(&dir, &dir);
    target = (180.0 * atan2(dir.x, dir.z)) / M_PI;
    diff = fmod(target - heading, 360.0);
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    if (diff > 180.0f) {
        diff -= 360.0f;
    }
    diff /= 20.0f;
    input->trigL = 1.0f - diff;
    if (input->trigL > 1.0f) {
        input->trigL = 1.0f;
    }
    if (input->trigL < 0.0f) {
        input->trigL = 0.0f;
    }
    input->trigR = 1.0f + diff;
    if (input->trigR > 1.0f) {
        input->trigR = 1.0f;
    }
    if (input->trigR < 0.0f) {
        input->trigR = 0.0f;
    }
    input->trigR *= ctrl->speed;
    input->trigL *= ctrl->speed;
}

void fn_1_B9C(M751_COMCTRL *ctrl)
{
    ctrl->state = M751_ComStates()[1];
    ctrl->mode = 1;
}

void fn_1_C40(M751_COMCTRL *ctrl)
{
    ctrl->state = M751_ComStates()[0];
    ctrl->mode = 0;
}

M751_CTRL *fn_1_CE4(M751_CTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->vtbl = lbl_1_data_70;
        if (del > 0) {
            fn_1_19C9C(ctrl);
        }
    }
    return ctrl;
}

void fn_1_D3C(M751_CTRL *ctrl)
{
}

M751_PTMFHANDLER *fn_1_D40(M751_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_5C;
        if (handler) {
            handler->vtbl = lbl_1_data_70;
        }
        if (del > 0) {
            fn_1_19C9C(handler);
        }
    }
    return handler;
}

void fn_1_DAC(M751_EVDISPATCH *disp, M751_BOUND *bound, s32 key)
{
    M751_PTMFHANDLER *handler = fn_1_19B9C(sizeof(M751_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_94;
        handler->vtbl = lbl_1_data_84;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_22C78(disp, (M751_EVHANDLER *)handler, key);
}

M751_CTRL *fn_1_E5C(M751_CTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->vtbl = lbl_1_data_94;
        if (del > 0) {
            fn_1_19C9C(ctrl);
        }
    }
    return ctrl;
}

M751_PTMFHANDLER *fn_1_EB4(M751_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_84;
        if (handler) {
            handler->vtbl = lbl_1_data_94;
        }
        if (del > 0) {
            fn_1_19C9C(handler);
        }
    }
    return handler;
}

void fn_1_F20(M751_PTMFHANDLER *handler, M751_EVMSG *msg)
{
    M751_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

M751_HOOKBASE *fn_1_F6C(M751_HOOKBASE *obj)
{
    fn_1_23774(&obj->listener, 6);
    fn_1_25D08(&obj->hook);
    obj->listener.vtbl = lbl_1_data_10C;
    obj->hook.vtbl = lbl_1_data_10C + 4;
    obj->listener.vtbl = lbl_1_data_E8;
    obj->hook.vtbl = lbl_1_data_E8 + 4;
    return obj;
}

M751_HOOKBASE *fn_1_FF0(M751_HOOKBASE *obj, s16 del)
{
    if (obj) {
        obj->listener.vtbl = lbl_1_data_E8;
        obj->hook.vtbl = lbl_1_data_E8 + 4;
        if (obj) {
            obj->listener.vtbl = lbl_1_data_10C;
            obj->hook.vtbl = lbl_1_data_10C + 4;
            fn_1_25D5C(&obj->hook, 0);
            fn_1_23850(&obj->listener, 0);
        }
        if (del > 0) {
            fn_1_19C9C(obj);
        }
    }
    return obj;
}

void fn_1_1094(M751_SPRAY *spray)
{
}

void fn_1_1098(M751_HOOKBASE *obj, Mtx mtx)
{
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
}

void fn_1_10C4(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M751_SPRAY *spray = particle->work;
    fn_1_14E8(spray, mtx);
}

/* The camera each team's effects are drawn with. */
static const u32 lbl_1_rodata_C0[2] = { 1, 2 };

/* A spray: a particle model of 48 drops for team no, hidden until started. */
M751_SPRAY *fn_1_1108(M751_SPRAY *spray, s32 no)
{
    M751_TEXHOLD *hold;
    s16 id;

    spray->active = 0;
    spray->stop = 0;
    spray->power = 0.0f;
    hold = M751_TexHold();
    spray->anim = ((ANIMDATA **)hold->anims.data)[3];
    id = Hu3DParticleCreate(spray->anim, 0x30);
    spray->particle = Hu3DData[id].hookData;
    spray->particle->work = spray;
    Hu3DParticleHookSet(id, fn_1_10C4);
    Hu3DParticleColSet(id, 0xE0, 0xFF, 0xFF);
    Hu3DParticleTPLvlSet(id, 0.0f);
    Hu3DParticleBlendModeSet(id, 0);
    Hu3DParticleHookSet(id, fn_1_10C4);
    Hu3DModelLayerSet(id, 5);
    Hu3DModelCameraSet(id, lbl_1_rodata_C0[no]);
    Hu3DModelPosSet(id, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(id, 0.0f, 0.0f, 0.0f);
    spray->pos.x = 0.0f;
    spray->pos.y = 0.0f;
    spray->pos.z = 0.0f;
    spray->id = id;
    return spray;
}

M751_SPRAY *fn_1_12D8(M751_SPRAY *spray, s16 del)
{
    if (spray) {
        spray->particle->work = NULL;
        Hu3DModelKill(spray->id);
        if (del > 0) {
            fn_1_19C9C(spray);
        }
    }
    return spray;
}

void fn_1_1338(M751_SPRAY *spray, HU3D_PARTICLE_DATA *data)
{
    M751_SprayDrop(spray, data);
}

void fn_1_14E8(M751_SPRAY *spray, Mtx mtx)
{
    HU3D_MODEL *model;
    HU3D_PARTICLE *particle;
    u8 done;
    s32 i;
    HU3D_PARTICLE_DATA *data;
    s32 alpha;
    float velY;
    float dy;

    if (!spray->active) {
        return;
    }
    model = &Hu3DData[spray->id];
    particle = spray->particle;
    done = 1;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        if (data->time == 255) {
            if (spray->stop) {
                continue;
            }
            M751_SprayDrop(spray, data);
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
                alpha = 0;
                data->time = 255;
                data->scale = 0.0f;
                continue;
            }
        }
        data->color.a = alpha;
        velY = data->vel.y;
        data->vel.y += -0.27240694f;
        dy = 0.5f * (velY + data->vel.y);
        data->zRot += 0.008726646f;
        data->scale += 2.0f;
        data->pos.x += data->vel.x;
        data->pos.y += dy;
        data->pos.z += data->vel.z;
        done = 0;
    }
    if (done == 1) {
        spray->stop = 1;
        Hu3DModelAttrSet(spray->id, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_186C(M751_SPRAY *spray, HuVecF *pos, float power)
{
    spray->pos.x = pos->x;
    spray->pos.y = pos->y;
    spray->pos.z = pos->z;
    spray->active = 1;
    spray->stop = 0;
    spray->power = power;
    Hu3DModelAttrReset(spray->id, HU3D_ATTR_DISPOFF);
}

void fn_1_18E0(M751_SPRAY *spray, HuVecF *pos)
{
    HU3D_PARTICLE *particle = spray->particle;
    HU3D_PARTICLE_DATA *data = particle->data;
    s32 i;

    spray->active = 1;
    spray->stop = 0;
    spray->pos.x = pos->x;
    spray->pos.y = pos->y;
    spray->pos.z = pos->z;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        M751_SprayDrop(spray, data);
        data->color.a = fn_1_2C870();
    }
}

void fn_1_1AE8(M751_SPRAY *spray)
{
    spray->stop = 1;
}

void fn_1_1AF4(M751_SPRAY *spray, s32 camBit)
{
    Hu3DModelCameraSet(spray->id, camBit);
}

void fn_1_1B30(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M751_SPLASH *splash = particle->work;
    fn_1_1F4C(splash, mtx);
}

M751_SPLASH *fn_1_1B74(M751_SPLASH *splash)
{
    M751_TEXHOLD *hold;
    s16 id;

    splash->active = 0;
    hold = M751_TexHold();
    splash->anim = ((ANIMDATA **)hold->anims.data)[3];
    id = Hu3DParticleCreate(splash->anim, 32);
    splash->particle = Hu3DData[id].hookData;
    splash->particle->work = splash;
    Hu3DParticleHookSet(id, fn_1_1B30);
    Hu3DParticleColSet(id, 0xE0, 0xFF, 0xFF);
    Hu3DParticleTPLvlSet(id, 0.0f);
    Hu3DParticleBlendModeSet(id, 0);
    Hu3DParticleHookSet(id, fn_1_1B30);
    Hu3DModelLayerSet(id, 5);
    Hu3DModelCameraSet(id, 3);
    Hu3DModelPosSet(id, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(id, 0.0f, 0.0f, 0.0f);
    splash->pos.x = 0.0f;
    splash->pos.y = 0.0f;
    splash->pos.z = 0.0f;
    splash->scale = 1.0f;
    splash->id = id;
    return splash;
}

M751_SPRAY *fn_1_1D20(M751_SPRAY *spray, s16 del)
{
    if (spray) {
        spray->particle->work = NULL;
        Hu3DModelKill(spray->id);
        if (del > 0) {
            fn_1_19C9C(spray);
        }
    }
    return spray;
}

void fn_1_1D80(M751_SPLASH *splash, HU3D_PARTICLE_DATA *data)
{
    M751_SplashDrop(splash, data);
}

void fn_1_1F4C(M751_SPLASH *splash, Mtx mtx)
{
    HU3D_MODEL *model;
    HU3D_PARTICLE *particle;
    u8 done;
    s32 i;
    HU3D_PARTICLE_DATA *data;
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
        data->vel.y += -0.5448139f;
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

void fn_1_2144(M751_SPLASH *splash, HuVecF *pos, float scale)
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
        M751_SplashDrop(splash, data);
        data->color.a = fn_1_2C870();
    }
}

void fn_1_23A0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M751_FOUNTAIN *fountain = particle->work;
    fn_1_2950(fountain, mtx);
}

/* A fountain for team kind: a particle model with up to 64 drops by its size, started at once. */
M751_FOUNTAIN *fn_1_23E4(M751_FOUNTAIN *obj, s32 kind, HuVecF *pos, HuVecF *size, HuVecF *rot)
{
    M751_TEXHOLD *hold;
    s32 num;
    s16 id;

    fn_1_23774(&obj->listener, 6);
    obj->listener.vtbl = lbl_1_data_D8;
    obj->pos = *pos;
    obj->rot = *rot;
    obj->size = *size;
    obj->active = 0;
    obj->stop = 0;
    obj->kind = kind;
    hold = M751_TexHold();
    num = 32.0f * obj->size.z;
    if (num > 64) {
        num = 64;
    }
    obj->anim = ((ANIMDATA **)hold->anims.data)[3];
    id = Hu3DParticleCreate(obj->anim, num);
    obj->particle = Hu3DData[id].hookData;
    obj->particle->work = obj;
    Hu3DParticleHookSet(id, fn_1_23A0);
    Hu3DParticleColSet(id, 0xE0, 0xFF, 0xFF);
    Hu3DParticleTPLvlSet(id, 0.0f);
    Hu3DParticleBlendModeSet(id, 0);
    Hu3DParticleHookSet(id, fn_1_23A0);
    Hu3DModelLayerSet(id, 5);
    Hu3DModelCameraSet(id, lbl_1_rodata_C0[kind]);
    Hu3DModelPosSetV(id, &obj->pos);
    Hu3DModelRotSetV(id, &obj->rot);
    obj->active = 1;
    obj->stop = 0;
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    obj->rot.x = rot->x;
    obj->rot.y = rot->y;
    obj->rot.z = rot->z;
    fn_1_2CEC(obj, pos);
    obj->id = id;
    return obj;
}

M751_FOUNTAIN *fn_1_260C(M751_FOUNTAIN *obj, s16 del)
{
    if (obj) {
        obj->listener.vtbl = lbl_1_data_D8;
        obj->particle->work = NULL;
        Hu3DModelKill(obj->id);
        fn_1_23850(&obj->listener, 0);
        if (del > 0) {
            fn_1_19C9C(obj);
        }
    }
    return obj;
}

/* The fountain's update: hidden unless it is between 3000 in front of and 1000 behind its
 * team's camera. */
void fn_1_2684(M751_FOUNTAIN *obj)
{
    M751_SPLITCAM *cam = lbl_1_bss_18;
    HuVecF camPos = fn_1_B638(cam, obj->kind);
    float dz = obj->pos.z - camPos.z;

    if (dz > 1000.0f || dz < -3000.0f) {
        Hu3DModelAttrSet(obj->id, HU3D_ATTR_DISPOFF);
    }
    else {
        Hu3DModelAttrReset(obj->id, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_2760(M751_FOUNTAIN *obj, HU3D_PARTICLE_DATA *data)
{
    M751_FountainDrop(obj, data);
}

void fn_1_2950(M751_FOUNTAIN *obj, Mtx mtx)
{
    HU3D_MODEL *model;
    HU3D_PARTICLE *particle;
    u8 done;
    s32 i;
    HU3D_PARTICLE_DATA *data;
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
            M751_FountainDrop(obj, data);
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
        data->vel.y += -0.27240694f;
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

void fn_1_2CEC(M751_FOUNTAIN *obj, HuVecF *pos)
{
    HU3D_PARTICLE *particle = obj->particle;
    HU3D_PARTICLE_DATA *data = particle->data;
    s32 i;

    obj->active = 1;
    obj->stop = 0;
    obj->pos.x = pos->x;
    obj->pos.y = pos->y;
    obj->pos.z = pos->z;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        M751_FountainDrop(obj, data);
        data->color.a = fn_1_2C870();
    }
}

void fn_1_2F34(M751_SPRAY *spray)
{
    spray->stop = 1;
}

void fn_1_2F40(M751_SPRAY *spray, s32 camBit)
{
    Hu3DModelCameraSet(spray->id, camBit);
}

void fn_1_2F7C(HU3D_MODEL *model, Mtx mtx)
{
    fn_1_3278(model->hookData, mtx);
}

/* A ripple for team kind (event id 6), drawn by its own model hook in layer 5. */
M751_RIPPLE *fn_1_2FB4(M751_RIPPLE *ripple, s32 kind)
{
    M751_TEXHOLD *hold;

    fn_1_23774(&ripple->listener, 6);
    fn_1_27884(&ripple->model, (HU3D_MODEL_HOOK)fn_1_2F7C);
    ripple->listener.vtbl = lbl_1_data_C8;
    ripple->active = 0;
    ripple->time = 0.0f;
    ripple->alpha = 0.0f;
    hold = M751_TexHold();
    ripple->anim = ((ANIMDATA **)hold->anims.data)[4];
    fn_1_2818C(&ripple->model, ripple);
    fn_1_27FE0(&ripple->model, 5);
    fn_1_28018(&ripple->model, lbl_1_rodata_C0[kind]);
    return ripple;
}

M751_MODEL *fn_1_30A4(M751_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            fn_1_27C04(model, -1);
        }
        if (del > 0) {
            fn_1_19C9C(model);
        }
    }
    return model;
}

M751_RIPPLE *fn_1_3104(M751_RIPPLE *ripple, s16 del)
{
    if (ripple) {
        ripple->listener.vtbl = lbl_1_data_C8;
        if (&ripple->model && &ripple->model) {
            fn_1_27C04(&ripple->model, -1);
        }
        fn_1_23850(&ripple->listener, 0);
        if (del > 0) {
            fn_1_19C9C(ripple);
        }
    }
    return ripple;
}

/* Start a ripple a little below a point. */
void fn_1_318C(M751_RIPPLE *ripple, HuVecF *pos, HuVecF *rot, float alpha)
{
    ripple->pos.x = pos->x;
    ripple->pos.y = pos->y;
    ripple->pos.z = pos->z;
    ripple->pos.y -= 20.0f;
    ripple->rot.x = rot->x;
    ripple->rot.y = rot->y;
    ripple->rot.z = rot->z;
    ripple->alpha = alpha;
    ripple->active = 1;
}

void fn_1_31E4(M751_RIPPLE *ripple, s32 camBit)
{
    fn_1_28018(&ripple->model, camBit);
}

void fn_1_321C(M751_RIPPLE *ripple)
{
    if (ripple->active) {
        ripple->time += 0.016666666666666666;
        if (ripple->time >= 1.0f) {
            ripple->time = 0.0f;
            ripple->active = 0;
        }
    }
}

static const GXColor lbl_1_rodata_154 = { 0xE0, 0xFF, 0xFF, 0x00 };

/* Draws a ripple: a white ring that spreads out and fades in a second. */
void fn_1_3278(M751_RIPPLE *ripple, Mtx mtx)
{
    Mtx trans;
    Mtx rot;
    Mtx scale;
    GXColor color;
    float alpha;
    float s;

    if (!ripple->active) {
        return;
    }
    alpha = 255.0f * (1.0f - ripple->time) * ripple->alpha;
    if (alpha <= 0.0f) {
        return;
    }
    PSMTXTrans(trans, ripple->pos.x, ripple->pos.y, ripple->pos.z);
    s = 1.0f + 1.5f * ripple->time;
    PSMTXScale(scale, s, 1.0f, s);
    PSMTXRotRad(rot, 'y', 0.017453292f * (180.0f + ripple->rot.y));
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
    color = lbl_1_rodata_154;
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

void fn_1_3770(HU3D_MODEL *model, Mtx mtx)
{
    fn_1_3B24(model->hookData, mtx);
}

/* Rings for team kind (event id 6): three rings spreading out in turn from a spot of the scene,
 * drawn by their own model hook in layer 5. */
M751_RINGS *fn_1_37A8(M751_RINGS *rings, s32 kind, HuVecF *pos, HuVecF *rot, HuVecF *scale)
{
    M751_TEXHOLD *hold;
    s32 i;

    fn_1_23774(&rings->listener, 6);
    fn_1_27884(&rings->model, (HU3D_MODEL_HOOK)fn_1_3770);
    rings->listener.vtbl = lbl_1_data_B8;
    rings->pos = *pos;
    rings->rot = *rot;
    rings->scale = *scale;
    rings->kind = kind;
    hold = M751_TexHold();
    rings->anim = ((ANIMDATA **)hold->anims.data)[4];
    fn_1_2818C(&rings->model, rings);
    fn_1_27FE0(&rings->model, 5);
    fn_1_28018(&rings->model, lbl_1_rodata_C0[kind]);
    for (i = 0; i < 3; i++) {
        rings->phase[i] = 0.33333334f * i;
    }
    return rings;
}

M751_RINGS *fn_1_3918(M751_RINGS *rings, s16 del)
{
    if (rings) {
        rings->listener.vtbl = lbl_1_data_B8;
        if (&rings->model && &rings->model) {
            fn_1_27C04(&rings->model, -1);
        }
        fn_1_23850(&rings->listener, 0);
        if (del > 0) {
            fn_1_19C9C(rings);
        }
    }
    return rings;
}

/* The rings' update: they spread over two seconds, and are hidden unless they are between 3000
 * in front of and 1000 behind their team's camera. */
void fn_1_39A0(M751_RINGS *rings)
{
    s32 i;
    M751_SPLITCAM *cam;
    HuVecF camPos;
    float dz;

    for (i = 0; i < 3; i++) {
        rings->phase[i] += 1.0 / 120.0;
        if (rings->phase[i] > 1.0f) {
            rings->phase[i] -= 1.0f;
        }
    }
    cam = lbl_1_bss_18;
    camPos = fn_1_B638(cam, rings->kind);
    dz = rings->pos.z - camPos.z;
    if (dz > 1000.0f || dz < -3000.0f) {
        M751_MODEL *model = rings ? &rings->model : NULL;
        Hu3DModelAttrSet(model->id, HU3D_ATTR_DISPOFF);
    }
    else {
        M751_MODEL *model = rings ? &rings->model : NULL;
        Hu3DModelAttrReset(model->id, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_3B24(M751_RINGS *rings, Mtx mtx)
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
    HuSprTexLoad(rings->anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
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
        color = lbl_1_rodata_178;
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

void fn_1_3FE0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M751_SPOUT *spout = particle->work;
    fn_1_440C(spout, mtx);
}

/* A spout for team kind: a particle model of 64 drops. */
M751_SPOUT *fn_1_4024(M751_SPOUT *spout, s32 kind)
{
    M751_TEXHOLD *hold;
    s16 id;

    spout->active = 0;
    spout->stop = 0;
    hold = M751_TexHold();
    spout->anim = ((ANIMDATA **)hold->anims.data)[6];
    id = Hu3DParticleCreate(spout->anim, 64);
    spout->particle = Hu3DData[id].hookData;
    spout->particle->work = spout;
    Hu3DParticleHookSet(id, fn_1_3FE0);
    Hu3DParticleColSet(id, 0xE0, 0xFF, 0x90);
    Hu3DParticleTPLvlSet(id, 0.0f);
    Hu3DParticleBlendModeSet(id, 0);
    Hu3DParticleHookSet(id, fn_1_3FE0);
    Hu3DModelLayerSet(id, 5);
    Hu3DModelCameraSet(id, lbl_1_rodata_C0[kind]);
    Hu3DModelPosSet(id, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(id, 0.0f, 0.0f, 0.0f);
    spout->pos.x = 0.0f;
    spout->pos.y = 0.0f;
    spout->pos.z = 0.0f;
    spout->drift.x = 0.0f;
    spout->drift.y = 0.0f;
    spout->drift.z = 0.0f;
    spout->id = id;
    return spout;
}

M751_SPRAY *fn_1_4214(M751_SPRAY *spray, s16 del)
{
    if (spray) {
        spray->particle->work = NULL;
        Hu3DModelKill(spray->id);
        if (del > 0) {
            fn_1_19C9C(spray);
        }
    }
    return spray;
}

void fn_1_4274(M751_SPOUT *spout, HU3D_PARTICLE_DATA *data)
{
    M751_SpoutDrop(spout, data);
}

void fn_1_440C(M751_SPOUT *spout, Mtx mtx)
{
    HU3D_MODEL *model;
    HU3D_PARTICLE *particle;
    u8 done;
    s32 i;
    HU3D_PARTICLE_DATA *data;
    s32 alpha;
    float velY;
    float dy;

    if (!spout->active) {
        return;
    }
    model = &Hu3DData[spout->id];
    particle = spout->particle;
    done = 1;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        if (data->time == 255) {
            if (spout->stop) {
                continue;
            }
            M751_SpoutDrop(spout, data);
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
        data->vel.y += -0.27240694f;
        dy = 0.5f * (velY + data->vel.y);
        data->zRot += 0.008726646f;
        data->scale += 2.0f;
        data->pos.x += data->vel.x;
        data->pos.y += dy;
        data->pos.z += data->vel.z;
        done = 0;
    }
    if (done == 1) {
        spout->stop = 1;
        Hu3DModelAttrSet(spout->id, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_4748(M751_SPOUT *spout, HuVecF *pos)
{
    spout->pos.x = pos->x;
    spout->pos.y = pos->y;
    spout->pos.z = pos->z;
    spout->active = 1;
    spout->stop = 0;
    Hu3DModelAttrReset(spout->id, HU3D_ATTR_DISPOFF);
}

void fn_1_47B0(M751_SPOUT *spout, HuVecF *drift)
{
    spout->drift.x = drift->x;
    spout->drift.y = drift->y;
    spout->drift.z = drift->z;
}

void fn_1_47CC(M751_SPOUT *spout, HuVecF *pos)
{
    HU3D_PARTICLE *particle = spout->particle;
    HU3D_PARTICLE_DATA *data = particle->data;
    s32 i;

    spout->active = 1;
    spout->stop = 0;
    spout->pos.x = pos->x;
    spout->pos.y = pos->y;
    spout->pos.z = pos->z;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        M751_SpoutDrop(spout, data);
        data->color.a = fn_1_2C870();
    }
}

void fn_1_49BC(M751_SPRAY *spray)
{
    spray->stop = 1;
}

void fn_1_49C8(M751_SPRAY *spray, s32 camBit)
{
    Hu3DModelCameraSet(spray->id, camBit);
}

void fn_1_4A04(HU3D_MODEL *model, Mtx mtx)
{
    fn_1_4C80(model->hookData, mtx);
}

/* A marker (event id 6) of a given size, in a given camera and layer. */
M751_MARKER *fn_1_4A3C(M751_MARKER *marker, s32 camBit, float size, s32 layer)
{
    M751_TEXHOLD *hold;

    fn_1_23774(&marker->listener, 6);
    fn_1_27884(&marker->model, (HU3D_MODEL_HOOK)fn_1_4A04);
    marker->listener.vtbl = lbl_1_data_A8;
    marker->size = size;
    hold = M751_TexHold();
    marker->anim = ((ANIMDATA **)hold->anims.data)[5];
    fn_1_27C84(&marker->model, 1);
    fn_1_27C4C(&marker->model, 0x4000);
    marker->pos.x = 0.0f;
    marker->pos.y = 0.0f;
    marker->pos.z = 0.0f;
    fn_1_2818C(&marker->model, marker);
    fn_1_27FE0(&marker->model, layer);
    fn_1_28018(&marker->model, camBit);
    return marker;
}

M751_RIPPLE *fn_1_4B4C(M751_RIPPLE *ripple, s16 del)
{
    if (ripple) {
        ripple->listener.vtbl = lbl_1_data_A8;
        if (&ripple->model && &ripple->model) {
            fn_1_27C04(&ripple->model, -1);
        }
        fn_1_23850(&ripple->listener, 0);
        if (del > 0) {
            fn_1_19C9C(ripple);
        }
    }
    return ripple;
}

/* Moves a marker. */
void fn_1_4BD4(M751_MARKER *marker, HuVecF *pos)
{
    marker->pos.x = pos->x;
    marker->pos.y = pos->y;
    marker->pos.z = pos->z;
}

/* Sets the cameras a marker is drawn in. */
void fn_1_4BF0(M751_MARKER *marker, s32 camBit)
{
    fn_1_28018(&marker->model, camBit);
}

void fn_1_4C28(M751_MARKER *marker)
{
}

/* Shows or hides a marker. */
void fn_1_4C2C(M751_MARKER *marker, u8 show)
{
    if (show == 1) {
        fn_1_27C84(&marker->model, 1);
    }
    else {
        fn_1_27C4C(&marker->model, 1);
    }
}

static const GXColor lbl_1_rodata_17C = { 0x00, 0x00, 0x40, 0xB4 };

/* Draws a marker: a dark square on the water. */
void fn_1_4C80(M751_MARKER *marker, Mtx mtx)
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
    color = lbl_1_rodata_17C;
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

M751_HOOKBASE *fn_1_502C(M751_HOOKBASE *obj, s16 del)
{
    if (obj) {
        obj->listener.vtbl = lbl_1_data_10C;
        obj->hook.vtbl = lbl_1_data_10C + 4;
        fn_1_25D5C(&obj->hook, 0);
        fn_1_23850(&obj->listener, 0);
        if (del > 0) {
            fn_1_19C9C(obj);
        }
    }
    return obj;
}

asm void fn_1_50AC(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_502C
}

asm void fn_1_50B4(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_1098
}

asm void fn_1_50BC(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_FF0
}

ANIMDATA *fn_1_50C4(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    HuSprAnimLock(anim);
    return anim;
}

/* Read a sprite animation and keep it in memory (fn_1_50C4, inlined). */
static inline ANIMDATA *M751_AnimRead(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    HuSprAnimLock(anim);
    return anim;
}

/* The texture holder: loads the game's seven sprite animations and listens on channels 0 and 2. */
M751_TEXHOLD *fn_1_5110(M751_TEXHOLD *hold)
{
    ANIMDATA *anim;

    lbl_1_bss_C = hold;
    fn_1_1E240(&hold->recv);
    hold->recv.vtbl = lbl_1_data_130;
    M751_VecInit(&hold->anims);
    M751_VecInit(&hold->models);
    anim = M751_AnimRead(0x810009);
    fn_1_60E0(&hold->anims, (u32 *)hold->anims.data + hold->anims.size, 1, (u32 *)&anim);
    anim = M751_AnimRead(0x81000B);
    fn_1_60E0(&hold->anims, (u32 *)hold->anims.data + hold->anims.size, 1, (u32 *)&anim);
    anim = M751_AnimRead(0x81000A);
    fn_1_60E0(&hold->anims, (u32 *)hold->anims.data + hold->anims.size, 1, (u32 *)&anim);
    anim = M751_AnimRead(0x81000C);
    fn_1_60E0(&hold->anims, (u32 *)hold->anims.data + hold->anims.size, 1, (u32 *)&anim);
    anim = M751_AnimRead(0x81000D);
    fn_1_60E0(&hold->anims, (u32 *)hold->anims.data + hold->anims.size, 1, (u32 *)&anim);
    anim = M751_AnimRead(0x81000E);
    fn_1_60E0(&hold->anims, (u32 *)hold->anims.data + hold->anims.size, 1, (u32 *)&anim);
    anim = M751_AnimRead(0x81000F);
    fn_1_60E0(&hold->anims, (u32 *)hold->anims.data + hold->anims.size, 1, (u32 *)&anim);
    fn_1_1E348(&hold->recv, 0);
    fn_1_1E348(&hold->recv, 2);
    return hold;
}

M751_VECTOR *fn_1_5490(M751_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M751_VecData(vec)) {
            M751_VecFree(vec);
        }
        if (del > 0) {
            fn_1_19C9C(vec);
        }
    }
    return vec;
}

M751_VECTOR *fn_1_5524(M751_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M751_VecData(vec)) {
            M751_VecFree(vec);
        }
        if (del > 0) {
            fn_1_19C9C(vec);
        }
    }
    return vec;
}

M751_VECTOR *fn_1_55B0(M751_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M751_VecData(vec)) {
            M751_VecFree(vec);
        }
        if (del > 0) {
            fn_1_19C9C(vec);
        }
    }
    return vec;
}

M751_VECTOR *fn_1_5644(M751_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M751_VecData(vec)) {
            M751_VecFree(vec);
        }
        if (del > 0) {
            fn_1_19C9C(vec);
        }
    }
    return vec;
}

/* Texture holder destructor: kill the animations, delete the models and free the lists. */
M751_TEXHOLD *fn_1_56D0(M751_TEXHOLD *hold, s16 del)
{
    void (*kill)(ANIMDATA *);
    ANIMDATA **it;
    ANIMDATA **end;

    if (hold) {
        hold->recv.vtbl = lbl_1_data_130;
        kill = HuSprAnimKill;
        end = (ANIMDATA **)hold->anims.data + hold->anims.size;
        for (it = (ANIMDATA **)hold->anims.data; it != end; it++) {
            kill(*it);
        }
        fn_1_64F4(&hold->models);
        if (&hold->models && &hold->models && &hold->models && M751_VecData(&hold->models)) {
            M751_VecFree(&hold->models);
        }
        if (&hold->anims && &hold->anims && &hold->anims && M751_VecData(&hold->anims)) {
            M751_VecFree(&hold->anims);
        }
        fn_1_1E25C(&hold->recv, 0);
        if (hold) {
            lbl_1_bss_C = NULL;
        }
        if (del > 0) {
            fn_1_19C9C(hold);
        }
    }
    return hold;
}

/* Makes the split-screen camera. */
void fn_1_585C(M751_TEXHOLD *hold)
{
    void *obj = fn_1_19B9C(sizeof(M751_SPLITCAM));
    if (obj) {
        obj = fn_1_B030(obj);
    }
}

/* Makes the teams' list of players. */
void fn_1_58A0(M751_TEXHOLD *hold)
{
    void *obj = fn_1_19B9C(sizeof(M751_TEAMS));
    if (obj) {
        obj = fn_1_8064(obj);
    }
}

/* Make the course: the background color and fog, the river and its water (models 0x810001 and
 * 0x810002), the hidden fish model that the fish copy (0x810010), the course (C7BC), a water for
 * each team (CD70) and the starting gate (D6E8). */
void fn_1_58E4(M751_TEXHOLD *hold)
{
    M751_MODEL *model;
    M751_MODEL *water;
    M751_MODEL *fish;
    void *obj;
    s32 i;

    Hu3DBGColorSet(0, 0, 0);
    Hu3DFogSet(2000.0f, 12000.0f, 0xFF, 0xFF, 0xFF);
    model = fn_1_19B9C(sizeof(M751_MODEL));
    if (model) {
        model = fn_1_277A0(model, 0x810001);
    }
    fn_1_27FE0(model, 0);
    fn_1_28018(model, 3);
    fn_1_60E0(&hold->models, (u32 *)hold->models.data + hold->models.size, 1, (u32 *)&model);
    water = fn_1_19B9C(sizeof(M751_MODEL));
    if (water) {
        water = fn_1_277A0(water, 0x810002);
    }
    fn_1_27FE0(water, 5);
    fn_1_28018(water, 3);
    fn_1_27C4C(water, 0x4000);
    fn_1_60E0(&hold->models, (u32 *)hold->models.data + hold->models.size, 1, (u32 *)&water);
    fish = fn_1_19B9C(sizeof(M751_MODEL));
    if (fish) {
        fish = fn_1_277A0(fish, 0x810010);
    }
    fn_1_27FE0(fish, 0);
    fn_1_28018(fish, 3);
    fn_1_27C4C(fish, 0x4000);
    fn_1_27C4C(fish, HU3D_ATTR_DISPOFF);
    fn_1_60E0(&hold->models, (u32 *)hold->models.data + hold->models.size, 1, (u32 *)&fish);
    obj = fn_1_19B9C(sizeof(M751_COURSE));
    if (obj) {
        obj = fn_1_C7BC(obj);
    }
    for (i = 0; i < 2; i++) {
        obj = fn_1_19B9C(sizeof(M751_WATER));
        if (obj) {
            obj = fn_1_CD70(obj, i);
        }
    }
    obj = fn_1_19B9C(sizeof(M751_GATE));
    if (obj) {
        obj = fn_1_D6E8(obj);
    }
}

void fn_1_5B2C(M751_TEXHOLD *hold)
{
    s32 order[2];
    s32 i;

    fn_1_14928(order);
    for (i = 0; i < 2; i++) {
        void *obj = fn_1_19B9C(sizeof(M751_GPLAYER));
        if (obj) {
            obj = fn_1_DFF0(obj, i, order);
        }
    }
}

static const HuVecF lbl_1_rodata_190 = { -300.0f, 50.0f, -850.0f };
static const HuVecF lbl_1_rodata_19C = { 0.0f, 45.0f, 0.0f };
static const HuVecF lbl_1_rodata_1A8 = { -350.0f, 130.0f, 0.0f };
static const HuVecF lbl_1_rodata_1B4 = { 0.0f, 60.0f, 0.0f };

/* Make the start: a fish for each team from the fish model (115B8), the starter on the bank (7268)
 * and the crowd of fans (87D8). */
void fn_1_5B9C(M751_TEXHOLD *hold)
{
    HuVecF fishPos = lbl_1_rodata_190;
    HuVecF fishRot = lbl_1_rodata_19C;
    HuVecF hostPos;
    HuVecF hostRot;
    void *obj;
    s32 i;

    for (i = 0; i < 2; i++) {
        obj = fn_1_19B9C(sizeof(M751_FISH));
        if (obj) {
            obj = fn_1_115B8(obj, ((M751_MODEL **)hold->models.data)[2], i, 1, &fishPos, &fishRot);
        }
    }
    hostPos = lbl_1_rodata_1A8;
    hostRot = lbl_1_rodata_1B4;
    obj = fn_1_19B9C(sizeof(M751_HOST));
    if (obj) {
        obj = fn_1_7268(obj, &hostPos, &hostRot);
    }
    obj = fn_1_19B9C(sizeof(M751_CROWD));
    if (obj) {
        obj = fn_1_87D8(obj);
    }
}

/* Place the fountains and rings: the spot model holds one object for each spot along the river
 * (an object left at the origin is skipped), and each spot gets a fountain (23E4) and rings
 * (37A8) for both teams' views. The spot model is deleted afterwards. */
void fn_1_5CF0(M751_TEXHOLD *hold)
{
    M751_MODEL *model;
    HSF_DATA *hsf;
    HSF_OBJECT *obj;
    s32 i;
    s32 j;
    s16 id;
    HuVecF pos;
    HuVecF scale;
    HuVecF rot;
    void *effect;

    model = fn_1_19B9C(sizeof(M751_MODEL));
    if (model) {
        model = fn_1_277A0(model, 0x810004);
    }
    id = model->id;
    hsf = Hu3DData[id].hsf;
    obj = hsf->object;
    for (i = 0; i < hsf->objectNum; i++, obj++) {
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
            for (j = 0; j < 2; j++) {
                effect = fn_1_19B9C(sizeof(M751_FOUNTAIN));
                if (effect) {
                    effect = fn_1_23E4(effect, j, &pos, &scale, &rot);
                }
                effect = fn_1_19B9C(sizeof(M751_RINGS));
                if (effect) {
                    effect = fn_1_37A8(effect, j, &pos, &rot, &scale);
                }
            }
        }
    }
    if (model) {
        if (model) {
            fn_1_27C04(model, -1);
        }
        fn_1_19C9C(model);
    }
}

void fn_1_5F50(M751_TEXHOLD *texhold) { }

/* Make the progress display (13E5C). */
void fn_1_5F54(M751_TEXHOLD *hold)
{
    void *obj = fn_1_19B9C(sizeof(M751_PROGRESS));
    if (obj) {
        obj = fn_1_13E5C(obj);
    }
}

void fn_1_5F98(M751_TEXHOLD *hold, M751_EVMSG *msg)
{
    switch (msg->ch) {
        case 0:
            fn_1_6010(hold, msg);
            break;
        case 1:
            break;
        case 2:
            fn_1_6014(hold, msg);
            break;
    }
}

void fn_1_6010(M751_TEXHOLD *texhold, M751_EVMSG *evmsg) { }

/* The texture holder's channel 2 events 0 to 2: read the message's value, which is not used. */
void fn_1_6014(M751_TEXHOLD *hold, M751_EVMSG *msg)
{
    switch (msg->p1) {
        case 0: {
            s32 value = msg->p2;
            break;
        }
        case 1:
            break;
        case 2: {
            s32 value = msg->p2;
            break;
        }
    }
}

M751_VECTOR *fn_1_605C(M751_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M751_VecData(vec)) {
            M751_VecFree(vec);
        }
        if (del > 0) {
            fn_1_19C9C(vec);
        }
    }
    return vec;
}

void fn_1_60E0(M751_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M751_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}

/* Texture holder base destructor (clears lbl_1_bss_C). */
M751_TEXHOLD *fn_1_6498(M751_TEXHOLD *hold, s16 del)
{
    if (hold) {
        lbl_1_bss_C = NULL;
        if (del > 0) {
            fn_1_19C9C(hold);
        }
    }
    return hold;
}

void fn_1_64F4(M751_VECTOR *vec)
{
    M751_MODEL **p = M751_VecData(vec);
    M751_MODEL **end = (M751_MODEL **)M751_VecData(vec) + vec->size;
    M751_MODEL *model;

    while (p != end) {
        model = *p++;
        if (model) {
            if (model) {
                fn_1_27C04(model, -1);
            }
            fn_1_19C9C(model);
        }
    }
    vec->size = 0;
}

/* The game: makes the world and the race timer (showing the stored record), and sets up random
 * numbers and the sound range. */
M751_GAME *fn_1_6590(M751_GAME *game)
{
    M751_WORLD *world;
    M751_RACETIMER *timer;

    fn_1_267F0(&game->core);
    fn_1_2D4E0(&game->thread, 0x10000);
    game->core.vtbl = lbl_1_data_178;
    game->thread.vtbl = lbl_1_data_178 + 6;
    world = fn_1_19B9C(sizeof(M751_WORLD));
    if (world) {
        fn_1_1DB14(&world->events);
        fn_1_238BC(&world->man);
        fn_1_5110(&world->hold);
    }
    game->world = world;
    game->winner = -1;
    timer = fn_1_19B9C(sizeof(M751_RACETIMER));
    if (timer) {
        timer = fn_1_13AE4(timer, GWMgRecordGet(9));
    }
    game->racetimer = timer;
    fn_1_2C840(OSGetTick());
    fn_1_15C00(3, 0x30, 0x50, 1.2f);
    return game;
}

/* Delete the game. */
M751_GAME *fn_1_6694(M751_GAME *game, s16 del)
{
    M751_WORLD *world;
    M751_RACETIMER *timer;

    if (game) {
        game->core.vtbl = lbl_1_data_178;
        game->thread.vtbl = lbl_1_data_178 + 6;
        if (&game->racetimer) {
            timer = game->racetimer;
            if (timer) {
                M751_VDEL(timer, 1);
            }
        }
        if (&game->world) {
            world = game->world;
            if (world) {
                fn_1_56D0(&world->hold, -1);
                fn_1_239CC(&world->man, -1);
                fn_1_1DBE8(&world->events, -1);
                fn_1_19C9C(world);
            }
        }
        fn_1_2D55C(&game->thread, 0);
        fn_1_26874(&game->core, 0);
        if (del > 0) {
            fn_1_19C9C(game);
        }
    }
    return game;
}

void fn_1_679C(M751_GAME *game)
{
    M751_TEXHOLD *hold = M751_TexHold();

    fn_1_58A0(hold);
    fn_1_585C(hold);
    fn_1_58E4(hold);
    fn_1_5B9C(hold);
    fn_1_5B2C(hold);
    fn_1_5CF0(hold);
    fn_1_5F50(hold);
    fn_1_5F54(hold);
}

void fn_1_6824(M751_GAME *game)
{
    fn_1_2D608(&game->thread, 0);
    fn_1_1DCEC();
    fn_1_23E80();
}

/* The game's script: waits for the opening shot and the start signal, runs the race until
 * fn_1_6B48 says it is over (turning on the lib timer after 270 seconds), shows the result
 * and a new record, and closes. */
void fn_1_685C(M751_GAME *game)
{
    s32 se;
    M751_SPLITCAM *cam;
    s32 stream;
    s32 i;
    s32 record;

    fn_1_2710C();
    se = fn_1_15B80(0x67F);
    fn_1_1E660(0, 0, 0.0f);
    cam = lbl_1_bss_18;
    while (!cam->opened) {
        fn_1_2D68C(&game->thread, 0);
    }
    stream = HuAudBGMPlay(0x3C);
    fn_1_26D70();
    fn_1_1E660(0, 1, 0.0f);
    while (!fn_1_26E30()) {
        fn_1_2D68C(&game->thread, 0);
    }
    fn_1_1E660(0, 2, 0.0f);
    fn_1_13D08(game->racetimer);
    while (!fn_1_6B48(game)) {
        if (fn_1_13DF4(game->racetimer) >= fn_1_71C0(270)) {
            fn_1_13C84(game->racetimer);
        }
        fn_1_2D68C(&game->thread, 0);
    }
    fn_1_6D48(game);
    HuAudSStreamFadeOut(stream, 1000);
    fn_1_1E660(0, 3, 0.0f);
    fn_1_26DD0();
    fn_1_13CCC(game->racetimer);
    for (i = 0; i < fn_1_71C0(2); i++) {
        fn_1_2D68C(&game->thread, 0);
    }
    fn_1_2718C(game ? &game->thread : NULL);
    fn_1_1E39C(0, 4, (s32)&game->winner, 0.0f);
    fn_1_271EC(game ? &game->thread : NULL);
    if (fn_1_6F88(game) == 1 && !_CheckFlag(0x10010)) {
        record = game->racetimer->best;
        GWMgRecordSet(9, record);
        fn_1_2708C(record);
        fn_1_13E24(game->racetimer, record);
        while (!fn_1_26E30()) {
            fn_1_2D68C(&game->thread, 0);
        }
    }
    HuAudJinglePlay(game->winner == -1 ? 0x6A : 0x68);
    fn_1_1E39C(0, 5, (s32)&game->winner, 0.0f);
    fn_1_26EAC();
    while (!fn_1_26E30()) {
        fn_1_2D68C(&game->thread, 0);
    }
    fn_1_15BA8(se);
    fn_1_27164();
    while (TRUE) {
        fn_1_2D68C(&game->thread, -1);
    }
}

/* Whether the race is over: a player has reached the goal or the time has run out. */
u8 fn_1_6B48(M751_GAME *game)
{
    M751_VECTOR players;
    s32 n;
    u8 over;
    s32 i;

    M751_VecInit(&players);
    fn_1_243C0(2, &players);
    n = players.size;
    over = FALSE;
    for (i = 0; i < n; i++) {
        M751_GPLAYER *gp = ((M751_GPLAYER **)players.data)[i];
        if (gp->goal) {
            over = TRUE;
        }
    }
    if (fn_1_13D98(game->racetimer)) {
        over = TRUE;
    }
    if (players.data) {
        fn_1_19C9C(players.data);
    }
    return over;
}

M751_VECTOR *fn_1_6C28(M751_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M751_VecData(vec)) {
            M751_VecFree(vec);
        }
        if (del > 0) {
            fn_1_19C9C(vec);
        }
    }
    return vec;
}

M751_VECTOR *fn_1_6CBC(M751_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M751_VecData(vec)) {
            M751_VecFree(vec);
        }
        if (del > 0) {
            fn_1_19C9C(vec);
        }
    }
    return vec;
}

/* Decides the winner: the team that reached the goal, a random one of the two if both did,
 * or a draw (-1) if neither did. */
void fn_1_6D48(M751_GAME *game)
{
    M751_VECTOR players;
    s32 n;
    s32 num;
    s32 last;
    s32 i;

    M751_VecInit(&players);
    fn_1_243C0(2, &players);
    n = players.size;
    num = 0;
    last = 0;
    for (i = 0; i < n; i++) {
        M751_GPLAYER *gp = ((M751_GPLAYER **)players.data)[i];
        if (gp->goal) {
            last = i;
            num++;
        }
    }
    if (num == 0) {
        game->winner = -1;
    }
    else if (num == 2) {
        game->winner = M751_ABS(fn_1_2C870() % 10) / 5;
    }
    else {
        game->winner = last;
    }
    if (players.data) {
        fn_1_19C9C(players.data);
    }
}

/* Whether every player has finished. */
u8 fn_1_6EC8(M751_GAME *game)
{
    M751_VECTOR players;
    s32 n;
    u8 all;
    s32 i;

    M751_VecInit(&players);
    fn_1_243C0(2, &players);
    n = players.size;
    all = TRUE;
    for (i = 0; i < n; i++) {
        M751_GPLAYER *gp = ((M751_GPLAYER **)players.data)[i];
        if (gp->finished != 1) {
            all = FALSE;
        }
    }
    if (players.data) {
        fn_1_19C9C(players.data);
    }
    return all;
}

/* Whether a human player who reached the goal beat the record; the best such time becomes the
 * race timer's record. */
u8 fn_1_6F88(M751_GAME *game)
{
    M751_RACETIMER *timer = game->racetimer;
    s32 best = timer->best;
    M751_VECTOR players;
    s32 n;
    u8 record;
    s32 i;

    M751_VecInit(&players);
    fn_1_243C0(2, &players);
    n = players.size;
    record = FALSE;
    for (i = 0; i < n; i++) {
        M751_GPLAYER *gp = ((M751_GPLAYER **)players.data)[i];
        if (!gp->com && gp->goal && best > gp->time) {
            best = gp->time;
            record = TRUE;
        }
    }
    if (record == TRUE) {
        game->racetimer->best = best;
    }
    if (players.data) {
        fn_1_19C9C(players.data);
    }
    return record;
}

void fn_1_70B4(M751_GAME *game)
{
}

M751_CTRL **fn_1_70B8(M751_CTRL **owner, s16 del)
{
    M751_CTRL *ctrl;

    if (owner) {
        ctrl = *owner;
        if (ctrl) {
            ctrl = ((void *(*)(void *, s16))ctrl->vtbl[2])(ctrl, 1);
        }
        if (del > 0) {
            fn_1_19C9C(owner);
        }
    }
    return owner;
}

M751_WORLD **fn_1_7134(M751_WORLD **owner, s16 del)
{
    M751_WORLD *world;

    if (owner) {
        world = *owner;
        if (world) {
            fn_1_56D0(&world->hold, -1);
            fn_1_239CC(&world->man, -1);
            fn_1_1DBE8(&world->events, -1);
            fn_1_19C9C(world);
        }
        if (del > 0) {
            fn_1_19C9C(owner);
        }
    }
    return owner;
}

/* Seconds to frames. */
s32 fn_1_71C0(s32 sec)
{
    return sec * 60;
}

/* File 1's static times, in frames: two seconds and twice 3.5 seconds. */
void fn_1_71C8(void)
{
    lbl_1_bss_30 = 120;
    lbl_1_bss_34 = fn_1_7244(3.5);
    lbl_1_bss_38 = fn_1_7244(3.5);
}
/* ==== File 2 (0x7244-0xB030) ==== */

double fn_1_7244(double sec)
{
    return 60.0 * sec;
}

asm void fn_1_7258(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_685C
}

asm void fn_1_7260(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_6694
}

/* Binds a member function to an object and registers it for an event key (fn_1_7EFC). */
static inline void M751_Bind2(M751_EVDISPATCH *disp, M751_PTMF ptmf, void *obj, s32 key)
{
    M751_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_7EFC(disp, &bound, key);
}

static const u32 lbl_1_rodata_1F0[4] = { 0x810015, 0x810014, 0x810016, 0x810017 };

/* The starter: a character on the bank at the start holding the start flag (hooked to its right
 * hand), with a shadow. It waves the flag at the start (events 1 and 2), moves to the finish line
 * (event 4) and cheers or shrugs at the result (event 5). */
M751_HOST *fn_1_7268(M751_HOST *host, HuVecF *pos, HuVecF *rot)
{
    M751_MARKER *shadow;
    s16 itemId;
    s16 id;

    fn_1_23774(&host->listener, 4);
    fn_1_29340(&host->model, 0x810013);
    host->listener.vtbl = lbl_1_data_238;
    host->pos = *pos;
    host->rot = *rot;
    host->motion = -1;
    host->time = 0.0f;
    fn_1_277A0(&host->item, 0x810018);
    fn_1_22AA4(&host->disp, 0);
    M751_Bind2(&host->disp, lbl_1_data_1A8, host, 1);
    M751_Bind2(&host->disp, lbl_1_data_1B4, host, 2);
    M751_Bind2(&host->disp, lbl_1_data_1C0, host, 4);
    M751_Bind2(&host->disp, lbl_1_data_1CC, host, 5);
    fn_1_27C4C(&host->model.model, 0x4000);
    fn_1_27FE0(&host->model.model, 5);
    fn_1_27D6C(&host->model.model, &host->pos);
    fn_1_27DFC(&host->model.model, &host->rot);
    fn_1_28018(&host->model.model, 3);
    fn_1_295F8(&host->model, (u32 *)lbl_1_rodata_1F0, 4);
    fn_1_7704(host, 0x810015, 1, 0.0f, 8.0f);
    itemId = host->item.id;
    id = (host ? &host->model.model : (M751_MODEL *)NULL)->id;
    Hu3DModelHookSet(id, lbl_1_data_1E4, itemId);
    fn_1_27C4C(&host->item, 0x4000);
    fn_1_27FE0(&host->item, 5);
    fn_1_28018(&host->item, 3);
    fn_1_27C4C(&host->item, HU3D_MOTATTR | 2);
    fn_1_27F60(&host->item, 1.5f);
    shadow = fn_1_19B9C(sizeof(M751_MARKER));
    if (shadow) {
        shadow = fn_1_4A3C(shadow, 3, 60.000004f, 0);
    }
    host->shadow = shadow;
    fn_1_4BD4(host->shadow, &host->pos);
    M751_SETSTATE(host, lbl_1_data_1D8);
    return host;
}

/* Start a host motion unless it is already playing (fn_1_7704, inlined). */
static inline void M751_HostMot(M751_HOST *host, u32 dataNum, u8 loop, float time, float shift)
{
    if (host->motion != dataNum) {
        fn_1_297B0(&host->model, dataNum, shift, time, loop == 0 ? 0 : HU3D_MOTATTR_LOOP);
        host->motion = dataNum;
    }
}

void fn_1_7704(M751_HOST *host, u32 dataNum, u8 loop, float time, float shift)
{
    M751_HostMot(host, dataNum, loop, time, shift);
}

/* Delete the starter. */
M751_HOST *fn_1_7790(M751_HOST *host, s16 del)
{
    if (host) {
        host->listener.vtbl = lbl_1_data_238;
        fn_1_22B38(&host->disp, -1);
        if (&host->item && &host->item) {
            fn_1_27C04(&host->item, -1);
        }
        fn_1_294D0(&host->model, 0);
        fn_1_23850(&host->listener, 0);
        if (del > 0) {
            fn_1_19C9C(host);
        }
    }
    return host;
}

/* The starter's update: run its state. */
void fn_1_7830(M751_HOST *host)
{
    if (fn_1_19A54(&host->state)) {
        M751_CALLPTMF1(host->state, host);
    }
}

void fn_1_7878(M751_HOST *host)
{
}

/* Starter state: two seconds after the start, show the starter waving the flag (motion 0x810014). */
void fn_1_787C(M751_HOST *host)
{
    host->time += 1.0 / 60.0;
    if (host->time >= 2.0f) {
        host->time = 0.0f;
        M751_HostMot(host, 0x810014, 0, 0.0f, 8.0f);
        fn_1_27C84(&host->model.model, HU3D_MOTATTR | 2);
        fn_1_27C84(&host->item, HU3D_MOTATTR | 2);
        M751_SETSTATE(host, lbl_1_data_1F0);
    }
}

/* Starter state: stop the wave at frame 40 and wait. */
void fn_1_7988(M751_HOST *host)
{
    if (fn_1_28C20(&host->model.model) >= 40.0f) {
        fn_1_27C4C(&host->model.model, HU3D_MOTATTR | 2);
        fn_1_27C4C(&host->item, HU3D_MOTATTR | 2);
        M751_SETSTATE(host, lbl_1_data_1FC);
    }
}

/* Starter state after the start signal: two seconds on, go back to standing (motion 0x810015)
 * and freeze the flag. */
void fn_1_7A24(M751_HOST *host)
{
    host->time += 1.0 / 60.0;
    if (host->time >= 2.0f) {
        M751_HostMot(host, 0x810015, 1, 0.0f, 8.0f);
        fn_1_27C4C(&host->item, HU3D_MOTATTR | 2);
        M751_SETSTATE(host, lbl_1_data_208);
    }
}

/* Event 1: hold the starter in the wave pose. */
void fn_1_7B14(M751_HOST *host, M751_EVMSG *msg)
{
    M751_HostMot(host, 0x810014, 0, 0.0f, 8.0f);
    fn_1_27C4C(&host->model.model, HU3D_MOTATTR | 2);
    fn_1_27C4C(&host->item, HU3D_MOTATTR | 2);
}

/* Event 2 (go): play the wave to the end. */
void fn_1_7BA4(M751_HOST *host, M751_EVMSG *msg)
{
    fn_1_27C84(&host->model.model, HU3D_MOTATTR | 2);
    fn_1_27C84(&host->item, HU3D_MOTATTR | 2);
    M751_SETSTATE(host, lbl_1_data_214);
}

static const HuVecF lbl_1_rodata_220 = { 1300.0f, -2500.0f, -20700.0f };

/* Event 4: move the starter to the finish line, facing the first team's camera, put the flag
 * down and stand. */
void fn_1_7C24(M751_HOST *host, M751_EVMSG *msg)
{
    HuVecF pos = lbl_1_rodata_220;
    float rotY;
    s16 id;

    host->pos.x = pos.x;
    host->pos.y = pos.y;
    host->pos.z = pos.z;
    rotY = fn_1_B6B0(lbl_1_bss_18, 0, &host->pos);
    host->rot.x = 0.0f;
    host->rot.y = rotY;
    host->rot.z = 0.0f;
    fn_1_27D6C(&host->model.model, &host->pos);
    fn_1_27DFC(&host->model.model, &host->rot);
    fn_1_4BD4(host->shadow, &host->pos);
    fn_1_28018(&host->model.model, 1);
    fn_1_28018(&host->item, 1);
    fn_1_4BF0(host->shadow, 1);
    id = (host ? &host->model.model : (M751_MODEL *)NULL)->id;
    Hu3DModelHookReset(id);
    M751_HostMot(host, 0x810015, 1, 0.0f, 0.0f);
    M751_SETSTATE(host, lbl_1_data_220);
}

void fn_1_7DE0(M751_HOST *host, M751_EVMSG *msg)
{
    s32 winner = *(s32 *)msg->p2;

    if (winner == -1) {
        M751_HostMot(host, 0x810017, 0, 0.0f, 8.0f);
    }
    else {
        M751_HostMot(host, 0x810016, 1, 0.0f, 8.0f);
    }
    M751_SETSTATE(host, lbl_1_data_22C);
}

void fn_1_7EFC(M751_EVDISPATCH *disp, M751_BOUND *bound, s32 key)
{
    M751_PTMFHANDLER *handler = fn_1_19B9C(sizeof(M751_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_94;
        handler->vtbl = lbl_1_data_248;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_22C78(disp, (M751_EVHANDLER *)handler, key);
}

M751_PTMFHANDLER *fn_1_7FAC(M751_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_248;
        if (handler) {
            handler->vtbl = lbl_1_data_94;
        }
        if (del > 0) {
            fn_1_19C9C(handler);
        }
    }
    return handler;
}

void fn_1_8018(M751_PTMFHANDLER *handler, M751_EVMSG *msg)
{
    M751_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

M751_TEAMS *fn_1_8064(M751_TEAMS *teams)
{
    s32 i;

    lbl_1_bss_8 = teams;
    for (i = 0; i < 2; i++) {
        teams->player[i] = NULL;
    }
    return teams;
}

M751_TEAMS *fn_1_80A4(M751_TEAMS *teams, s16 del)
{
    if (teams) {
        if (teams) {
            lbl_1_bss_8 = NULL;
        }
        if (del > 0) {
            fn_1_19C9C(teams);
        }
    }
    return teams;
}

void fn_1_8108(M751_TEAMS *teams, s32 no, M751_GPLAYER *gp)
{
    teams->player[no] = gp;
}

M751_GPLAYER *fn_1_8114(M751_TEAMS *teams, s32 no)
{
    return teams->player[no];
}

static const HuVecF lbl_1_rodata_238[18] = { { 0.0f, 200.0f, 2169.65f }, { 0.0f, 150.92f, -300.0f }, { -570.54f, -100.92f, -1453.85f }, { -629.23f, -138.34f, -2328.12f }, { -196.07f, -304.26f, -3183.29f }, { -200.0f, -427.6f, -4296.43f }, { 1258.13f, -523.3f, -5700.0f }, { 1542.52f, -615.27f, -6578.41f }, { 77.55f, -1056.06f, -8086.6f }, { -407.39f, -1319.06f, -10747.37f }, { -995.43f, -1427.94f, -12114.57f }, { -159.29f, -1605.02f, -13153.2f }, { -724.89f, -1768.47f, -14568.6f }, { -1726.32f, -1812.28f, -16022.54f }, { -288.0f, -2044.0f, -17019.0f }, { -12.0f, -2415.0f, -18288.0f }, { 98.39f, -2621.66f, -20000.0f }, { 42.97f, -2630.0f, -22328.22f } };

static const HuVecF lbl_1_rodata_310[12] = { { 0.0f, 200.0f, 2169.65f }, { 0.0f, 150.92f, 0.0f }, { -400.0f, -138.34f, -2200.0f }, { 1000.0f, -495.03f, -4400.0f }, { 200.0f, -1056.06f, -8086.0f }, { -1000.0f, -1427.94f, -11800.0f }, { -600.0f, -1768.47f, -13000.0f }, { -1726.32f, -1812.28f, -16022.54f }, { -288.0f, -2044.0f, -17019.0f }, { -12.0f, -2415.0f, -18288.0f }, { 98.39f, -2621.66f, -20000.0f }, { 42.97f, -2700.0f, -22328.0f } };

static const HuVecF lbl_1_rodata_3A0[12] = { { 0.0f, 200.0f, 2169.65f }, { 0.0f, 150.92f, 0.0f }, { -400.0f, -138.34f, -2200.0f }, { 1000.0f, -495.03f, -4400.0f }, { 300.0f, -1056.06f, -8086.0f }, { -1000.0f, -1427.94f, -11800.0f }, { -600.0f, -1768.47f, -13000.0f }, { -1500.0f, -1812.28f, -15000.0f }, { -288.0f, -2044.0f, -17019.0f }, { -12.0f, -2415.0f, -18288.0f }, { 98.39f, -2621.66f, -20000.0f }, { 42.97f, -2700.0f, -22328.0f } };

static const HuVecF lbl_1_rodata_430[11] = { { 0.0f, 200.0f, 2169.65f }, { 0.0f, 150.92f, 0.0f }, { -400.0f, -138.34f, -2200.0f }, { 1000.0f, -495.03f, -4400.0f }, { 300.0f, -1056.06f, -8086.0f }, { -800.0f, -1427.94f, -11600.0f }, { -700.0f, -1768.47f, -12000.0f }, { -1500.0f, -1812.28f, -15000.0f }, { -106.08f, -2252.85f, -17300.0f }, { 98.39f, -2621.66f, -20000.0f }, { 42.97f, -2700.0f, -22328.0f } };

/* How many points a layout has (fn_1_8120, inlined). */
static inline s32 M751_LayoutNum(s32 kind)
{
    switch (kind) {
        case 0:
            return 18;
        case 1:
            return 12;
        case 2:
            return 12;
        case 3:
            return 11;
        default:
            return 0;
    }
}

s32 fn_1_8120(M751_TEAMS *teams, s32 kind)
{
    return M751_LayoutNum(kind);
}

/* One point of a layout (fn_1_8170, inlined). */
static inline HuVecF M751_LayoutPoint(s32 kind, s32 i)
{
    switch (kind) {
        case 0:
            return lbl_1_rodata_238[i];
        case 1:
            return lbl_1_rodata_310[i];
        case 2:
            return lbl_1_rodata_3A0[i];
        case 3:
            return lbl_1_rodata_430[i];
        default: {
            HuVecF zero;
            zero.x = zero.y = zero.z = 0.0f;
            return zero;
        }
    }
}

HuVecF fn_1_8170(M751_TEAMS *teams, s32 kind, s32 i)
{
    return M751_LayoutPoint(kind, i);
}

s32 fn_1_829C(M751_TEAMS *teams, s32 kind, HuVecF *pos, HuVecF *prev, HuVecF *next)
{
    s32 num;
    s32 i;

    prev->x = prev->y = prev->z = 0.0f;
    next->x = next->y = next->z = 0.0f;
    num = M751_LayoutNum(kind);
    for (i = 0; i < num; i++) {
        *next = M751_LayoutPoint(kind, i);
        if (next->z > pos->z) {
            continue;
        }
        *prev = M751_LayoutPoint(kind, i - 1);
        return i;
    }
    return -1;
}

/* Team list base destructor (clears lbl_1_bss_8). */
M751_TEAMS *fn_1_8620(M751_TEAMS *teams, s16 del)
{
    if (teams) {
        lbl_1_bss_8 = NULL;
        if (del > 0) {
            fn_1_19C9C(teams);
        }
    }
    return teams;
}

/* Turns from toward to by a fraction rate of the shorter way round, in degrees. */
static inline float M751_AngleLerp(float from, float to, float rate)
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

/* The heading of a direction in degrees. */
static inline float M751_Heading(HuVecF *dir)
{
    return (180.0 * atan2(dir->x, dir->z)) / 3.141592653589793;
}

float fn_1_867C(float from, float to, float rate)
{
    return M751_AngleLerp(from, to, rate);
}

float fn_1_8780(HuVecF *dir)
{
    return M751_Heading(dir);
}

/* The crowd (lbl_1_bss_28): reads the spots along the river from the spot model (an object at
 * the origin is skipped), marks them all free for both teams, and makes two fans for each team
 * from the fan model. */
M751_CROWD *fn_1_87D8(M751_CROWD *crowd)
{
    M751_MODEL *model;
    M751_MODEL *spots;
    HSF_DATA *hsf;
    HSF_OBJECT *obj;
    s32 i;
    s32 j;
    s16 id;
    HuVecF pos;
    HuVecF scale;
    HuVecF rot;
    M751_BITITER end;
    M751_BITITER it;
    void *fan;

    lbl_1_bss_28 = crowd;
    fn_1_23774(&crowd->listener, 1);
    crowd->listener.vtbl = lbl_1_data_2C0;
    M751_VecInit(&crowd->pos);
    M751_VecInit(&crowd->rot);
    __construct_array(crowd->taken, fn_1_9D84, fn_1_9D10, sizeof(M751_BITVEC), 2);
    model = fn_1_19B9C(sizeof(M751_MODEL));
    if (model) {
        model = fn_1_277A0(model, 0x810019);
    }
    crowd->model = model;
    fn_1_27C4C(crowd->model, HU3D_ATTR_DISPOFF);
    spots = fn_1_19B9C(sizeof(M751_MODEL));
    if (spots) {
        spots = fn_1_277A0(spots, 0x810005);
    }
    id = spots->id;
    hsf = Hu3DData[id].hsf;
    obj = hsf->object;
    for (i = 0; i < hsf->objectNum; i++, obj++) {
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
            fn_1_A06C(&crowd->pos, (HuVecF *)crowd->pos.data + crowd->pos.size, 1, &pos);
            fn_1_A06C(&crowd->rot, (HuVecF *)crowd->rot.data + crowd->rot.size, 1, &rot);
            for (j = 0; j < 2; j++) {
                end.vec = &crowd->taken[j];
                end.idx = crowd->taken[j].size;
                it = fn_1_9F08(&crowd->taken[j], &end, &lbl_1_data_258);
            }
        }
    }
    if (spots) {
        if (spots) {
            fn_1_27C04(spots, -1);
        }
        fn_1_19C9C(spots);
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            fan = fn_1_19B9C(sizeof(M751_FAN));
            if (fan) {
                fan = fn_1_8EEC(fan, crowd->model, j, i);
            }
        }
    }
    return crowd;
}

/* Delete the crowd. */
M751_CROWD *fn_1_8BC4(M751_CROWD *crowd, s16 del)
{
    if (crowd) {
        crowd->listener.vtbl = lbl_1_data_2C0;
        __destroy_arr(crowd->taken, fn_1_9D10, sizeof(M751_BITVEC), 2);
        if (&crowd->rot && &crowd->rot) {
            fn_1_A61C(&crowd->rot, 0);
        }
        if (&crowd->pos && &crowd->pos) {
            fn_1_A61C(&crowd->pos, 0);
        }
        fn_1_23850(&crowd->listener, 0);
        if (crowd) {
            lbl_1_bss_28 = NULL;
        }
        if (del > 0) {
            fn_1_19C9C(crowd);
        }
    }
    return crowd;
}

void fn_1_8CA0(M751_CROWD *crowd)
{
}

/* Is spot i taken by a fan of team kind? */
u8 fn_1_8CA4(M751_CROWD *crowd, s32 kind, s32 i)
{
    M751_BITITER ref = fn_1_9FF4(&crowd->taken[kind], i);
    return fn_1_9E58(ref.vec, ref.idx);
}

/* Marks spot i taken or free for team kind. */
void fn_1_8D04(M751_CROWD *crowd, s32 kind, s32 i, u8 taken)
{
    M751_BITITER ref = fn_1_9FF4(&crowd->taken[kind], i);
    fn_1_9EA4(ref.vec, ref.idx, taken);
}

/* Finds the first spot between 3000 in front of and 1000 behind camPos that no fan of team kind
 * stands at, or -1. */
static inline s32 M751_CrowdFreeSpot(M751_CROWD *crowd, s32 kind, HuVecF *camPos)
{
    s32 num = crowd->pos.size;
    s32 i;

    for (i = 0; i < num; i++) {
        HuVecF *spot = (HuVecF *)crowd->pos.data + i;
        float dz = spot->z - camPos->z;
        if (dz <= 1000.0f && dz >= -3000.0f) {
            M751_BITITER ref = fn_1_9FF4(&crowd->taken[kind], i);
            u8 taken = fn_1_9E58(ref.vec, ref.idx);
            if (taken != 1) {
                return i;
            }
        }
    }
    return -1;
}

/* The first free spot for team kind near camPos (unused). */
s32 fn_1_8D70(M751_CROWD *crowd, s32 kind, HuVecF *camPos)
{
    return M751_CrowdFreeSpot(crowd, kind, camPos);
}

/* Spot i's position (unused). */
HuVecF fn_1_8E64(M751_CROWD *crowd, s32 i)
{
    HuVecF *p = (HuVecF *)crowd->pos.data + i;
    return *p;
}

/* Spot i's rotation (unused). */
HuVecF fn_1_8EA8(M751_CROWD *crowd, s32 i)
{
    HuVecF *p = (HuVecF *)crowd->rot.data + i;
    return *p;
}

/* Start a fan motion unless it is already playing (fn_1_92C0, inlined). */
static inline void M751_FanMot(M751_FAN *fan, u32 dataNum, u8 loop, float time, float shift)
{
    if (fan->motion != dataNum) {
        fn_1_297B0(&fan->model, dataNum, shift, time, loop == 0 ? 0 : HU3D_MOTATTR_LOOP);
        fan->motion = dataNum;
    }
}

/* Binds a member function to an object and registers it for an event key (fn_1_AE54). */
static inline void M751_Bind4(M751_EVDISPATCH *disp, M751_PTMF ptmf, void *obj, s32 key)
{
    M751_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_AE54(disp, &bound, key);
}

static const u32 lbl_1_rodata_4B8[2] = { 1, 2 };
static const u32 lbl_1_rodata_4E8[2] = { 0x81001A, 0x81001B };

/* A fan of team kind: a copy of the fan model with a shadow. It waits off screen until the race
 * starts (event 2), then keeps moving to free spots near its team's camera and turns to watch
 * its team go by. */
M751_FAN *fn_1_8EEC(M751_FAN *fan, M751_MODEL *model, s32 no, s32 kind)
{
    M751_MARKER *shadow;

    fn_1_23774(&fan->listener, 4);
    fn_1_29464(&fan->model, model);
    fan->listener.vtbl = lbl_1_data_2B0;
    fan->no = no;
    fan->kind = kind;
    fan->spot = -1;
    fan->motion = -1;
    fan->time = 0.0f;
    fn_1_22AA4(&fan->disp, 0);
    M751_Bind4(&fan->disp, lbl_1_data_25C, fan, 2);
    M751_Bind4(&fan->disp, lbl_1_data_268, fan, 4);
    M751_Bind4(&fan->disp, lbl_1_data_274, fan, 5);
    fan->pos.x = 0.0f;
    fan->pos.y = 0.0f;
    fan->pos.z = 3000.0f;
    fan->rot.x = 0.0f;
    fan->rot.y = 0.0f;
    fan->rot.z = 0.0f;
    fn_1_27C4C(&fan->model.model, 0x4000);
    fn_1_27FE0(&fan->model.model, 7);
    fn_1_27D6C(&fan->model.model, &fan->pos);
    fn_1_27DFC(&fan->model.model, &fan->rot);
    fn_1_28018(&fan->model.model, lbl_1_rodata_4B8[fan->kind]);
    fn_1_295F8(&fan->model, (u32 *)lbl_1_rodata_4E8, 2);
    fn_1_92C0(fan, 0x81001A, 1, 0.0f, 8.0f);
    shadow = fn_1_19B9C(sizeof(M751_MARKER));
    if (shadow) {
        shadow = fn_1_4A3C(shadow, lbl_1_rodata_4B8[fan->kind], 60.000004f, 6);
    }
    fan->shadow = shadow;
    fn_1_4BD4(fan->shadow, &fan->pos);
    fn_1_4C2C(fan->shadow, 0);
    M751_SETSTATE(fan, lbl_1_data_280);
    return fan;
}

void fn_1_92C0(M751_FAN *fan, u32 dataNum, u8 loop, float time, float shift)
{
    M751_FanMot(fan, dataNum, loop, time, shift);
}

/* Delete a fan. */
M751_FAN *fn_1_934C(M751_FAN *fan, s16 del)
{
    if (fan) {
        fan->listener.vtbl = lbl_1_data_2B0;
        fn_1_22B38(&fan->disp, -1);
        fn_1_294D0(&fan->model, 0);
        fn_1_23850(&fan->listener, 0);
        if (del > 0) {
            fn_1_19C9C(fan);
        }
    }
    return fan;
}

/* A fan's update: run its state and place the model. */
void fn_1_93C8(M751_FAN *fan)
{
    if (fn_1_19A54(&fan->state)) {
        M751_CALLPTMF1(fan->state, fan);
    }
    fn_1_27D6C(&fan->model.model, &fan->pos);
    fn_1_27DFC(&fan->model.model, &fan->rot);
}

void fn_1_9428(M751_FAN *fan)
{
}

/* Fan state: move to a free spot near the team's camera, then turn to watch the team's player,
 * and cheer once the player is within 500. */
void fn_1_942C(M751_FAN *fan)
{
    HuVecF camPos;
    M751_CROWD *crowd;
    s32 spot;
    M751_BITITER ref;

    camPos = fn_1_B638(lbl_1_bss_18, fan->kind);
    crowd = lbl_1_bss_28;
    spot = M751_CrowdFreeSpot(crowd, fan->kind, &camPos);
    if (spot != -1) {
        HuVecF pos = ((HuVecF *)crowd->pos.data)[spot];
        HuVecF rot;
        fan->pos.x = pos.x;
        fan->pos.y = pos.y;
        fan->pos.z = pos.z;
        rot = ((HuVecF *)crowd->rot.data)[spot];
        fan->rot.x = rot.x;
        fan->rot.y = rot.y;
        fan->rot.z = rot.z;
        ref = fn_1_9FF4(&crowd->taken[fan->kind], spot);
        fn_1_9EA4(ref.vec, ref.idx, 1);
        if (fan->spot != spot && fan->spot != -1) {
            ref = fn_1_9FF4(&crowd->taken[fan->kind], fan->spot);
            fn_1_9EA4(ref.vec, ref.idx, 0);
        }
        fan->spot = spot;
        M751_FanMot(fan, 0x81001A, 1, 0.0f, 8.0f);
    }
    if (fan->spot != -1) {
        M751_GPLAYER *gp = fn_1_8114(lbl_1_bss_8, fan->kind);
        HuVecF target = gp->pos;
        HuVecF dir;
        float angle;
        float rotY;
        float diff;
        float turn;

        target.y = fan->pos.y;
        PSVECSubtract(&target, &fan->pos, &dir);
        angle = (180.0 * atan2(dir.x, dir.z)) / M_PI;
        rotY = fan->rot.y;
        diff = fmod(angle - rotY, 360.0);
        if (diff < 0.0f) {
            diff += 360.0f;
        }
        if (diff > 180.0f) {
            diff -= 360.0f;
        }
        turn = fmod(rotY + 0.2f * diff, 360.0);
        if (turn < 0.0f) {
            turn += 360.0f;
        }
        fan->rot.y = turn;
        if (PSVECMag(&dir) < 500.0f) {
            M751_FanMot(fan, 0x81001B, 1, fn_1_2C91C(40.0f), 8.0f);
        }
    }
}

/* Event 2 (the race starts): show the fan and start following the team. */
void fn_1_9970(M751_FAN *fan, M751_EVMSG *msg)
{
    M751_FanMot(fan, 0x81001A, 1, 0.0f, 8.0f);
    fn_1_27C84(&fan->model.model, HU3D_ATTR_DISPOFF);
    M751_SETSTATE(fan, lbl_1_data_28C);
}

static const HuVecF lbl_1_rodata_510[2][2] = {
    { { 1000.0f, -2500.0f, -21300.0f }, { 1200.0f, -2500.0f, -21300.0f } },
    { { 1349.0f, -2332.0f, -21177.0f }, { 700.0f, -2480.0f, -21400.0f } },
};

/* Event 4 (finish): stand at the fan's place by the finish line, facing the camera. */
void fn_1_9A28(M751_FAN *fan, M751_EVMSG *msg)
{
    HuVecF places[2][2];
    HuVecF *place;
    float rotY;

    memcpy(places, lbl_1_rodata_510, sizeof(places));
    place = &places[fan->kind][fan->no];
    fan->pos.x = place->x;
    fan->pos.y = place->y;
    fan->pos.z = place->z;
    rotY = fn_1_B6B0(lbl_1_bss_18, 0, &fan->pos);
    fan->rot.x = 0.0f;
    fan->rot.y = rotY;
    fan->rot.z = 0.0f;
    fn_1_28018(&fan->model.model, 1);
    fn_1_4BD4(fan->shadow, &fan->pos);
    fn_1_4BF0(fan->shadow, 1);
    fn_1_4C2C(fan->shadow, 1);
    M751_FanMot(fan, 0x81001A, 1, fn_1_2C91C(40.0f), 0.0f);
    M751_SETSTATE(fan, lbl_1_data_298);
}

/* Event 5 (result): cheer unless the race was a draw. */
void fn_1_9C24(M751_FAN *fan, M751_EVMSG *msg)
{
    s32 winner = *(s32 *)msg->p2;

    if (winner != -1) {
        M751_FanMot(fan, 0x81001B, 1, fn_1_2C91C(40.0f), 8.0f);
        M751_SETSTATE(fan, lbl_1_data_2A4);
    }
}

/* vector<bool> destructor. */
M751_BITVEC *fn_1_9D10(M751_BITVEC *vec, s16 del)
{
    if (vec) {
        if (vec->data) {
            fn_1_19C9C(vec->data);
        }
        if (del > 0) {
            fn_1_19C9C(vec);
        }
    }
    return vec;
}

/* vector<bool> constructor. */
M751_BITVEC *fn_1_9D84(M751_BITVEC *vec)
{
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
    return vec;
}

/* vector<HuVecF> destructor (another copy). */
M751_VECTOR *fn_1_9DA0(M751_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_A61C(vec, 0);
        }
        if (del > 0) {
            fn_1_19C9C(vec);
        }
    }
    return vec;
}

/* vector<HuVecF> destructor (another copy). */
M751_VECTOR *fn_1_9E00(M751_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_A61C(vec, 0);
        if (del > 0) {
            fn_1_19C9C(vec);
        }
    }
    return vec;
}

/* Reads bit idx of a vector<bool>. */
u8 fn_1_9E58(M751_BITVEC *vec, u32 idx)
{
    u32 word = idx >> 5;
    u32 mask = 1 << (idx & 31);
    return (vec->data[word] & mask) != 0;
}

/* Sets or clears bit idx of a vector<bool>. */
void fn_1_9EA4(M751_BITVEC *vec, u32 idx, u8 value)
{
    u32 word = idx >> 5;
    u32 mask = 1 << (idx & 31);
    if (value) {
        vec->data[word] |= mask;
    }
    else {
        vec->data[word] &= ~mask;
    }
}

/* vector<bool>::insert(pos, value): returns an iterator to the new bit. */
M751_BITITER fn_1_9F08(M751_BITVEC *vec, M751_BITITER *pos, u8 *value)
{
    M751_BITITER it;
    M751_BITITER copy;
    u32 ofs = pos->idx - 0;

    copy = *pos;
    fn_1_A714(vec, &copy, 1, value);
    it.vec = vec;
    it.idx = 0;
    it.idx += ofs;
    return it;
}

/* vector<bool>::at(idx). */
M751_BITITER fn_1_9FF4(M751_BITVEC *vec, u32 idx)
{
    M751_BITITER ref;
    if (idx >= vec->size) {
        fprintf(M751_STDERR, lbl_1_data_2D0);
        fn_800F6464();
    }
    ref.vec = vec;
    ref.idx = idx;
    return ref;
}

/* vector<HuVecF>::insert(pos, n, value), as MSL writes it. */
void fn_1_A06C(M751_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    u32 n = num;
    u32 max;
    HuVecF *end;
    u32 tail;
    HuVecF *dst;
    HuVecF *src;
    u32 cap;
    u32 newSize;
    M751_VECTOR tmp;
    u32 swap;
    void *swapData;

    if (n == 0) {
        return;
    }
    max = 0x15555555;
    if (n > max || vec->size > max - n) {
        fprintf(M751_STDERR, lbl_1_data_2EE);
        fn_800F6464();
    }
    if (vec->size + n <= vec->cap) {
        end = (HuVecF *)vec->data + vec->size;
        tail = end - pos;
        if (n > tail) {
            dst = end;
            while (n > tail) {
                if (dst) {
                    *dst = *value;
                }
                dst++;
                n--;
                vec->size++;
            }
            for (src = pos; src < end; src++, dst++) {
                if (dst) {
                    *dst = *src;
                }
                vec->size++;
            }
        }
        else {
            dst = end;
            for (src = end - n; src < end; src++, dst++) {
                if (dst) {
                    *dst = *src;
                }
                vec->size++;
            }
            if (end - (tail - n) <= value && value < end) {
                value += n;
            }
            dst = end;
            for (src = pos + (tail - n); src > pos;) {
                src--;
                dst--;
                *dst = *src;
            }
        }
        for (dst = pos; n != 0; n--, dst++) {
            *dst = *value;
        }
        return;
    }
    tmp.cap = 0;
    tmp.size = 0;
    tmp.data = NULL;
    newSize = vec->size + n;
    cap = vec->cap ? vec->cap : 1;
    while (newSize > cap) {
        if (cap < max / 2) {
            cap *= 2;
        }
        else {
            cap = max;
        }
    }
    tmp.data = fn_1_19B9C(cap * sizeof(HuVecF));
    if (tmp.data == NULL) {
        fprintf(M751_STDERR, lbl_1_data_30B);
        fn_800F6464();
    }
    tmp.cap = cap;
    dst = tmp.data;
    end = (HuVecF *)vec->data + vec->size;
    for (src = vec->data; src < pos; src++, dst++) {
        if (dst) {
            *dst = *src;
        }
        tmp.size++;
    }
    for (; n != 0; n--, dst++) {
        if (dst) {
            *dst = *value;
        }
        tmp.size++;
    }
    for (; src < end; src++, dst++) {
        if (dst) {
            *dst = *src;
        }
        tmp.size++;
    }
    if (&tmp != vec) {
        swap = tmp.cap;
        tmp.cap = vec->cap;
        vec->cap = swap;
        swapData = tmp.data;
        tmp.data = vec->data;
        vec->data = swapData;
        swap = tmp.size;
        tmp.size = vec->size;
        vec->size = swap;
    }
    fn_1_A988(&tmp);
    if (tmp.data) {
        fn_1_19C9C(tmp.data);
    }
}

/* vector<HuVecF> destructor. */
M751_VECTOR *fn_1_A61C(M751_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_A988(vec);
        if (M751_VecData(vec)) {
            M751_VecFree(vec);
        }
        if (del > 0) {
            fn_1_19C9C(vec);
        }
    }
    return vec;
}

M751_PTMFHANDLER *fn_1_A6A8(M751_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_328;
        if (handler) {
            handler->vtbl = lbl_1_data_94;
        }
        if (del > 0) {
            fn_1_19C9C(handler);
        }
    }
    return handler;
}

/* vector<bool>::insert(pos, n, value). */
void fn_1_A714(M751_BITVEC *vec, M751_BITITER *pos, u32 n, u8 *value)
{
    u32 max;
    u32 *old;
    u32 newSize;
    u32 cap;
    u32 at;
    u32 *data;

    if (n == 0) {
        return;
    }
    max = fn_1_ADAC(vec);
    if (n > max || vec->size > max - n) {
        fprintf(M751_STDERR, lbl_1_data_2EE);
        fn_800F6464();
    }
    if (vec->size + n <= vec->cap) {
        if (vec->size - pos->idx != 0) {
            M751_BITITER copy = *pos;
            fn_1_AC38(vec, &copy, n);
        }
        fn_1_A9E4(vec, pos->idx - 0, n, *value);
        vec->size += n;
        return;
    }
    old = vec->data;
    newSize = vec->size + n;
    cap = vec->cap;
    at = pos->idx - 0;
    if (cap == 0) {
        cap = 32;
    }
    while (newSize > cap) {
        if (cap < max / 2) {
            cap *= 2;
        }
        else {
            cap = max;
        }
    }
    data = fn_1_19B9C((((cap - 1) >> 5) + 1) * 4);
    if (data == NULL) {
        fprintf(M751_STDERR, lbl_1_data_30B);
        fn_800F6464();
    }
    vec->data = data;
    if (at != 0) {
        fn_1_AB38(vec, old, 0, at, 0);
    }
    fn_1_A9E4(vec, at, n, *value);
    if (at < vec->size) {
        fn_1_AB38(vec, old, at, vec->size, at + n);
    }
    if (old) {
        fn_1_19C9C(old);
    }
    vec->size = newSize;
    vec->cap = cap;
}

/* vector<HuVecF>::clear. */
void fn_1_A988(M751_VECTOR *vec)
{
    HuVecF *first = vec->data;
    HuVecF *p;

    for (p = first + vec->size; p > first;) {
        HuVecF *elem = --p;
    }
    vec->size = 0;
}

/* Sets or clears n bits of a vector<bool> from bit start. */
void fn_1_A9E4(M751_BITVEC *vec, u32 start, u32 n, u8 value)
{
    u32 first = start >> 5;
    u32 last = (start + (n - 1)) >> 5;
    u32 headMask = -1 << (start & 31);
    u32 tailMask = -1;
    u32 shift = 32 - ((start + n) & 31);
    u32 i;

    if (shift < 32) {
        tailMask >>= shift;
    }
    if (first == last) {
        headMask &= tailMask;
        if (value) {
            vec->data[first] |= headMask;
        }
        else {
            vec->data[first] &= ~headMask;
        }
    }
    else if (value) {
        vec->data[first] |= headMask;
        for (i = first + 1; i < last; i++) {
            vec->data[i] = -1;
        }
        vec->data[last] |= tailMask;
    }
    else {
        vec->data[first] &= ~headMask;
        for (i = first + 1; i < last; i++) {
            vec->data[i] = 0;
        }
        vec->data[last] &= ~tailMask;
    }
}

/* Copies bits [from, to) of the words src into the vector<bool> at bit dst. */
void fn_1_AB38(M751_BITVEC *vec, u32 *src, u32 from, u32 to, u32 dst)
{
    while (from != to) {
        u32 n = to - from;
        u32 srcBit = from & 31;
        u32 dstBit = dst & 31;
        u32 room = 32 - srcBit;
        u32 mask;
        u32 tailMask;
        u32 bits;
        u32 *p;

        if (n > room) {
            n = room;
        }
        room = 32 - dstBit;
        if (n > room) {
            n = room;
        }
        mask = -1 << srcBit;
        tailMask = -1;
        room = 32 - ((from + n) & 31);
        if (room < 32) {
            tailMask >>= room;
        }
        mask &= tailMask;
        bits = mask & src[from >> 5];
        if (srcBit < dstBit) {
            bits <<= dstBit - srcBit;
            mask <<= dstBit - srcBit;
        }
        else if (dstBit < srcBit) {
            bits >>= srcBit - dstBit;
            mask >>= srcBit - dstBit;
        }
        p = &vec->data[dst >> 5];
        *p &= ~mask;
        *p |= bits;
        from += n;
        dst += n;
    }
}

/* Moves the bits of a vector<bool> from pos on up by n, to make room for an insert. */
void fn_1_AC38(M751_BITVEC *vec, M751_BITITER *pos, u32 n)
{
    u32 word = pos->idx >> 5;
    u32 keep = -1 << (pos->idx & 31);
    u32 words = n >> 5;
    u32 end = ((vec->size + n - 1) >> 5) + 1;
    u32 first = word + words;
    u32 i;
    u32 back;
    u32 bits;

    if (words != 0) {
        for (i = end - 1; i >= first; i--) {
            vec->data[i] = vec->data[i - words];
        }
    }
    back = 32 - (n & 31);
    bits = n & 31;
    for (i = end - 1; i > first; i--) {
        vec->data[i] <<= bits;
        vec->data[i] |= vec->data[i - 1] >> back;
    }
    if (words != 0 || keep == -1) {
        vec->data[first] <<= bits;
    }
    else {
        u32 old = vec->data[first];
        vec->data[first] <<= bits;
        vec->data[first] &= keep;
        vec->data[first] |= old & ~keep;
    }
}

/* vector<bool>::max_size. */
u32 fn_1_ADAC(M751_BITVEC *vec)
{
    u32 words = 0x3FFFFFFF;
    u32 max = -1;
    if (words > (max >> 5)) {
        return max;
    }
    return words << 5;
}

/* Crowd base destructor (clears lbl_1_bss_28). */
M751_CROWD *fn_1_ADF8(M751_CROWD *crowd, s16 del)
{
    if (crowd) {
        lbl_1_bss_28 = NULL;
        if (del > 0) {
            fn_1_19C9C(crowd);
        }
    }
    return crowd;
}

void fn_1_AE54(M751_EVDISPATCH *disp, M751_BOUND *bound, s32 key)
{
    M751_PTMFHANDLER *handler = fn_1_19B9C(sizeof(M751_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_94;
        handler->vtbl = lbl_1_data_328;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_22C78(disp, (M751_EVHANDLER *)handler, key);
}

void fn_1_AF04(M751_PTMFHANDLER *handler, M751_EVMSG *msg)
{
    M751_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* @ObjectSetup eq */
void ObjectSetup(void)
{
    M751_GAME *game = fn_1_19B9C(sizeof(M751_GAME));
    M751_GAME *p;

    if (game) {
        game = fn_1_6590(game);
    }
    p = game;
    fn_1_2697C(&p->core, 1, 0x2000);
}

/* File 2's static times, in frames: two seconds and twice 3.5 seconds. */
void fn_1_AFB0(void)
{
    lbl_1_bss_48 = fn_1_71C0(2);
    lbl_1_bss_4C = fn_1_7244(3.5);
    lbl_1_bss_50 = fn_1_7244(3.5);
}
/* ==== File 3 (0xB030-0x1145C) ==== */

/* Binds a member function to an object and registers it for an event key (fn_1_C0E4). */
static inline void M751_Bind3(M751_EVDISPATCH *disp, M751_PTMF ptmf, void *obj, s32 key)
{
    M751_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_C0E4(disp, &bound, key);
}

static const u32 lbl_1_rodata_558[2] = { 1, 2 };
static const HuVecF lbl_1_rodata_560 = { -200.0f, 1400.0f, 1000.0f };
static const HuVecF lbl_1_rodata_56C = { -200.0f, 200.0f, 0.0f };
static const HuVecF lbl_1_rodata_578 = { 0.0f, 1.0f, 0.0f };
static const float lbl_1_rodata_584[2][2] = { { 0.0f, 0.0f }, { 321.0f, 0.0f } };

/* The split-screen camera (lbl_1_bss_18): camera bits 1 and 2 follow the two teams. They start
 * as two half screens (event 0 opens them in turn), camera 1 is first set to the whole screen
 * and camera 2 to nothing. Events: 0 opens the split, 1 follows, 4 is the finish shot. */
M751_SPLITCAM *fn_1_B030(M751_SPLITCAM *cam)
{
    float vp[2][2];
    s32 i;
    M751_TEAMVIEW *view;

    lbl_1_bss_18 = cam;
    fn_1_23774(&cam->listener, 8);
    cam->listener.vtbl = lbl_1_data_398;
    cam->time = 0.0f;
    cam->opened = FALSE;
    fn_1_22AA4(&cam->disp, 0);
    Hu3DCameraCreate(3);
    Hu3DCameraPerspectiveSet(3, 45.0f, 1.0f, 4000.0f, 1.2f);
    memcpy(vp, lbl_1_rodata_584, sizeof(vp));
    for (i = 0; i < 2; i++) {
        Hu3DCameraViewportSet(lbl_1_rodata_558[i], vp[i][0], vp[i][1], 319.0f, 480.0f, 0.0f, 1.0f);
        Hu3DCameraScissorSet(lbl_1_rodata_558[i], vp[i][0], vp[i][1], 319, 480);
        view = &cam->views[i];
        fn_1_1A644(&view->cam);
        view->goalPos = lbl_1_rodata_560;
        view->cam.pos = view->goalPos;
        view->cam.up = lbl_1_rodata_578;
        view->goalTarget = lbl_1_rodata_56C;
        view->cam.target = view->goalTarget;
        view->vp.x = vp[i][0];
        view->vp.y = vp[i][1];
        fn_1_1A7FC(&view->cam, lbl_1_rodata_558[i]);
    }
    Hu3DCameraViewportSet(lbl_1_rodata_558[0], 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(lbl_1_rodata_558[0], 0, 0, 640, 480);
    cam->views[0].vp.z = 640.0f;
    Hu3DCameraViewportSet(lbl_1_rodata_558[1], 640.0f, 0.0f, 0.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(lbl_1_rodata_558[1], 640, 0, 0, 480);
    cam->views[1].vp.z = 0.0f;
    M751_Bind3(&cam->disp, lbl_1_data_338, cam, 0);
    M751_Bind3(&cam->disp, lbl_1_data_344, cam, 1);
    M751_Bind3(&cam->disp, lbl_1_data_350, cam, 4);
    M751_SETSTATE(cam, lbl_1_data_35C);
    return cam;
}

/* Where team i's view is on the screen: x, y and width. */
HuVecF fn_1_B610(M751_SPLITCAM *cam, s32 i)
{
    return cam->views[i].vp;
}

/* Where team i's camera is. */
HuVecF fn_1_B638(M751_SPLITCAM *cam, s32 i)
{
    return cam->views[i].cam.pos;
}

/* Sets where team i's camera eases to. */
void fn_1_B660(M751_SPLITCAM *cam, s32 i, HuVecF *pos, HuVecF *target)
{
    M751_TEAMVIEW *view = &cam->views[i];
    view->goalPos.x = pos->x;
    view->goalPos.y = pos->y;
    view->goalPos.z = pos->z;
    view->goalTarget.x = target->x;
    view->goalTarget.y = target->y;
    view->goalTarget.z = target->z;
}

/* The heading (degrees) from a point to team i's camera. */
float fn_1_B6B0(M751_SPLITCAM *cam, s32 i, HuVecF *pos)
{
    HuVecF dir;
    M751_TEAMVIEW *view = &cam->views[i];
    PSVECSubtract(&view->cam.pos, pos, &dir);
    PSVECNormalize(&dir, &dir);
    return (180.0 * atan2(dir.x, dir.z)) / M_PI;
}

/* The split camera's update: run its state and set both cameras. */
void fn_1_B740(M751_SPLITCAM *cam)
{
    s32 i;

    if (fn_1_19A54(&cam->state)) {
        M751_CALLPTMF1(cam->state, cam);
    }
    for (i = 0; i < 2; i++) {
        M751_TEAMVIEW *view = &cam->views[i];
        fn_1_1A7FC(&view->cam, lbl_1_rodata_558[i]);
    }
}

void fn_1_B7D8(M751_SPLITCAM *cam)
{
}

/* Split camera state (event 0): from 2 to 3 seconds the first view shrinks to the left half
 * while the second grows in from the right; at 3.5 seconds the split is open. */
void fn_1_B7DC(M751_SPLITCAM *cam)
{
    float aspect;
    float x;
    float prevX;
    float prevW;
    float w;
    s32 i;

    if (!lbl_1_bss_5C) {
        lbl_1_bss_58 = 0.6f;
        lbl_1_bss_5C = 1;
    }
    aspect = 1.2f;
    x = 0.0f;
    prevX = 0.0f;
    for (i = 0; i < 2; i++) {
        M751_TEAMVIEW *view = &cam->views[i];
        if (cam->time >= 2.0f && cam->time < 3.0f) {
            if (i == 0) {
                w = 0.5f + (640.0f - 320.0f * (cam->time - 2.0f));
                aspect = w / 480.0f;
                aspect *= 0.9f;
                x = 0.0f;
            }
            else {
                w = 0.5f + 320.0f * (cam->time - 2.0f);
                aspect = lbl_1_bss_58;
                x = prevX + prevW;
            }
            Hu3DCameraPerspectiveSet(lbl_1_rodata_558[i], 45.0f, 1.0f, 4000.0f, aspect);
            Hu3DCameraViewportSet(lbl_1_rodata_558[i], x, 0.0f, 6.0f + w, 480.0f, 0.0f, 1.0f);
            Hu3DCameraScissorSet(lbl_1_rodata_558[i], x, 0, w, 480);
            prevW = (s32)w;
            prevX = (s32)x;
            view->vp.x = prevX;
            view->vp.z = w;
        }
    }
    cam->time += 1.0 / 60.0;
    if (cam->time >= 3.5f) {
        cam->opened = TRUE;
        M751_SETSTATE(cam, lbl_1_data_368);
    }
}

/* Split camera state: both cameras ease toward their goals. */
void fn_1_BB98(M751_SPLITCAM *cam)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        fn_1_BF20(cam, i, 0.04f);
    }
}

void fn_1_BBEC(M751_SPLITCAM *cam)
{
}

/* Event 0: open the split. */
void fn_1_BBF0(M751_SPLITCAM *cam, M751_EVMSG *msg)
{
    M751_SETSTATE(cam, lbl_1_data_374);
}

/* Event 1: follow the teams. */
void fn_1_BC34(M751_SPLITCAM *cam, M751_EVMSG *msg)
{
    M751_SETSTATE(cam, lbl_1_data_380);
}

static const HuVecF lbl_1_rodata_604 = { 100.0f, -1700.0f, -20200.0f };
static const HuVecF lbl_1_rodata_610 = { 700.0f, -2400.0f, -20800.0f };

/* Event 4: the finish shot. Both cameras jump to the finish line, camera 1 takes the whole
 * screen again and camera 2 none of it. */
void fn_1_BC78(M751_SPLITCAM *cam, M751_EVMSG *msg)
{
    HuVecF pos = lbl_1_rodata_604;
    HuVecF target = lbl_1_rodata_610;
    s32 i;
    M751_TEAMVIEW *view;

    for (i = 0; i < 2; i++) {
        view = &cam->views[i];
        view->goalPos = pos;
        view->cam.pos = view->goalPos;
        view->goalTarget = target;
        view->cam.target = view->goalTarget;
        fn_1_1A7FC(&view->cam, lbl_1_rodata_558[i]);
    }
    Hu3DCameraPerspectiveSet(3, 45.0f, 100.0f, 5000.0f, 1.2f);
    Hu3DCameraViewportSet(lbl_1_rodata_558[0], 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(lbl_1_rodata_558[0], 0, 0, 640, 480);
    cam->views[0].vp.z = 640.0f;
    Hu3DCameraViewportSet(lbl_1_rodata_558[1], 640.0f, 0.0f, 0.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(lbl_1_rodata_558[1], 640, 0, 0, 480);
    cam->views[1].vp.z = 0.0f;
    M751_SETSTATE(cam, lbl_1_data_38C);
}

/* Eases team i's camera a fraction t of the way to its goal. */
void fn_1_BF20(M751_SPLITCAM *cam, s32 i, float t)
{
    M751_TEAMVIEW *view = &cam->views[i];
    HuVecF *pos = &view->cam.pos;
    HuVecF *target = &view->cam.target;
    pos->x = pos->x + t * (view->goalPos.x - pos->x);
    pos->y = pos->y + t * (view->goalPos.y - pos->y);
    pos->z = pos->z + t * (view->goalPos.z - pos->z);
    target->x = target->x + t * (view->goalTarget.x - target->x);
    target->y = target->y + t * (view->goalTarget.y - target->y);
    target->z = target->z + t * (view->goalTarget.z - target->z);
}

M751_SPLITCAM *fn_1_C000(M751_SPLITCAM *cam, s16 del)
{
    if (cam) {
        cam->listener.vtbl = lbl_1_data_398;
        fn_1_22B38(&cam->disp, -1);
        fn_1_23850(&cam->listener, 0);
        if (cam) {
            lbl_1_bss_18 = NULL;
        }
        if (del > 0) {
            fn_1_19C9C(cam);
        }
    }
    return cam;
}

/* Split camera base destructor (clears lbl_1_bss_18). */
M751_SPLITCAM *fn_1_C088(M751_SPLITCAM *cam, s16 del)
{
    if (cam) {
        lbl_1_bss_18 = NULL;
        if (del > 0) {
            fn_1_19C9C(cam);
        }
    }
    return cam;
}

void fn_1_C0E4(M751_EVDISPATCH *disp, M751_BOUND *bound, s32 key)
{
    M751_PTMFHANDLER *handler = fn_1_19B9C(sizeof(M751_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_94;
        handler->vtbl = lbl_1_data_3A8;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_22C78(disp, (M751_EVHANDLER *)handler, key);
}

M751_PTMFHANDLER *fn_1_C194(M751_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_3A8;
        if (handler) {
            handler->vtbl = lbl_1_data_94;
        }
        if (del > 0) {
            fn_1_19C9C(handler);
        }
    }
    return handler;
}

void fn_1_C200(M751_PTMFHANDLER *handler, M751_EVMSG *msg)
{
    M751_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

static const u32 lbl_1_rodata_628[2] = { 1, 2 };

/* Makes a screen copy for team kind's view (fn_1_C24C, inlined). */
static inline void M751_ScrCopyInit(M751_SCRCOPY *copy, s32 kind)
{
    u32 size;
    M751_VECTOR *buf;

    fn_1_23774(&copy->listener, 1);
    fn_1_25D08(&copy->hook);
    copy->listener.vtbl = lbl_1_data_10C;
    copy->hook.vtbl = lbl_1_data_10C + 4;
    copy->listener.vtbl = lbl_1_data_428;
    copy->hook.vtbl = lbl_1_data_428 + 4;
    size = GXGetTexBufferSize(320, 240, GX_TF_RGB565, GX_FALSE, 0);
    buf = &copy->buf;
    M751_VecInit(buf);
    fn_1_DB58(buf, size, &lbl_1_data_3B8);
    copy->kind = kind;
    fn_1_28018(&copy->hook.model, lbl_1_rodata_628[kind]);
    fn_1_27FE0(&copy->hook.model, 3);
    GXInitTexObj(&copy->tex, copy->buf.data, 320, 240, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&copy->tex, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
}

/* A screen copy for team kind: a 320x240 texture that the team's half of the frame is copied to
 * in layer 3, for its water to show. */
M751_SCRCOPY *fn_1_C24C(M751_SCRCOPY *copy, s32 kind)
{
    M751_ScrCopyInit(copy, kind);
    return copy;
}

M751_VECTOR *fn_1_C3C4(M751_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M751_VecData(vec)) {
            M751_VecFree(vec);
        }
        if (del > 0) {
            fn_1_19C9C(vec);
        }
    }
    return vec;
}

M751_VECTOR *fn_1_C458(M751_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M751_VecData(vec)) {
            M751_VecFree(vec);
        }
        if (del > 0) {
            fn_1_19C9C(vec);
        }
    }
    return vec;
}

M751_SCRCOPY *fn_1_C4E4(M751_SCRCOPY *copy, s16 del)
{
    if (copy) {
        copy->listener.vtbl = lbl_1_data_428;
        copy->hook.vtbl = lbl_1_data_428 + 4;
        GXSetNumIndStages(0);
        GXSetTevDirect(GX_TEVSTAGE0);
        GXSetTevDirect(GX_TEVSTAGE1);
        GXSetTevDirect(GX_TEVSTAGE2);
        GXSetTexCoordScaleManually(GX_TEXCOORD0, GX_FALSE, 0, 0);
        GXSetTexCoordScaleManually(GX_TEXCOORD1, GX_FALSE, 0, 0);
        GXSetTexCoordScaleManually(GX_TEXCOORD2, GX_FALSE, 0, 0);
        if (&copy->buf && &copy->buf && &copy->buf && M751_VecData(&copy->buf)) {
            M751_VecFree(&copy->buf);
        }
        if (copy) {
            copy->listener.vtbl = lbl_1_data_10C;
            copy->hook.vtbl = lbl_1_data_10C + 4;
            fn_1_25D5C(&copy->hook, 0);
            fn_1_23850(&copy->listener, 0);
        }
        if (del > 0) {
            fn_1_19C9C(copy);
        }
    }
    return copy;
}

void fn_1_C640(M751_SCRCOPY *copy)
{
}

/* The screen copy's draw: set the projection that maps the screen onto the copy, then copy the
 * team's half of the frame (from its view's left edge) at half size. */
void fn_1_C644(M751_SCRCOPY *copy, Mtx view)
{
    HU3D_CAMERA *cam;
    Mtx proj;
    Mtx texMtx;
    HuVecF vp;

    GXLoadPosMtxImm(view, GX_PNMTX0);
    cam = &Hu3DCamera[copy->kind];
    GXSetNumTexGens(1);
    C_MTXLightPerspective(proj, cam->fov, cam->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXConcat(proj, view, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX0, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    vp = fn_1_B610(lbl_1_bss_18, copy->kind);
    GXSetTexCopySrc((s32)(vp.x * 0.5f) * 2, 0, 640, 480);
    GXSetTexCopyDst(320, 240, GX_TF_RGB565, GX_TRUE);
    GXCopyTex(copy->buf.data, GX_FALSE);
}

static const HuVecF lbl_1_rodata_630[18] = { { 0.0f, 200.0f, 2169.65f }, { 0.0f, 150.92f, -300.0f }, { -570.54f, -100.92f, -1453.85f }, { -629.23f, -138.34f, -2328.12f }, { -196.07f, -304.26f, -3183.29f }, { -200.0f, -427.6f, -4296.43f }, { 1258.13f, -523.3f, -5700.0f }, { 1542.52f, -615.27f, -6578.41f }, { 77.55f, -1056.06f, -8086.6f }, { -407.39f, -1319.06f, -10747.37f }, { -995.43f, -1427.94f, -12114.57f }, { -159.29f, -1605.02f, -13153.2f }, { -724.89f, -1768.47f, -14568.6f }, { -1726.32f, -1812.28f, -16022.54f }, { -288.0f, -2044.0f, -17019.0f }, { -12.0f, -2415.0f, -18288.0f }, { 98.39f, -2621.66f, -20000.0f }, { 42.97f, -2630.0f, -22328.22f } };

/* The course (lbl_1_bss_4): the hidden collision model of the river (sliding, with speed 1), and
 * the river's middle line: 18 points and the flow along each stretch between two of them. */
M751_COURSE *fn_1_C7BC(M751_COURSE *course)
{
    HU3D_MODELID id;
    COL_ATTRPARAM param;
    s32 num;
    s32 i;
    s32 j;

    lbl_1_bss_4 = course;
    fn_1_23774(&course->listener, 1);
    course->listener.vtbl = lbl_1_data_418;
    fn_1_277A0(&course->model, 0x810003);
    M751_VecInit(&course->points);
    M751_VecInit(&course->flow);
    course->unk48 = FALSE;
    fn_1_27C4C(&course->model, HU3D_ATTR_DISPOFF);
    id = course->model.id;
    ColMapInit(&id, 1, 2);
    param.type = 1;
    param.speed = 1.0f;
    param.yDeviate = 0.0f;
    param.maxDot = 1.0f;
    param.attr = 0;
    ColMapAttrParamSet(&param, 1);
    num = 18;
    for (i = 0; i < num; i++) {
        fn_1_A06C(&course->points, (HuVecF *)course->points.data + course->points.size, 1, (HuVecF *)&lbl_1_rodata_630[i]);
    }
    for (j = 0; j < num - 1; j++) {
        HuVecF from = ((HuVecF *)course->points.data)[j];
        HuVecF to = ((HuVecF *)course->points.data)[j + 1];
        HuVecF dir;
        PSVECSubtract(&to, &from, &dir);
        PSVECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, 0.27240694f);
        fn_1_A06C(&course->flow, (HuVecF *)course->flow.data + course->flow.size, 1, &dir);
    }
    return course;
}

M751_COURSE *fn_1_C9FC(M751_COURSE *course, s16 del)
{
    if (course) {
        course->listener.vtbl = lbl_1_data_418;
        if (&course->flow && &course->flow) {
            fn_1_A61C(&course->flow, 0);
        }
        if (&course->points && &course->points) {
            fn_1_A61C(&course->points, 0);
        }
        if (&course->model && &course->model) {
            fn_1_27C04(&course->model, -1);
        }
        fn_1_23850(&course->listener, 0);
        if (course) {
            lbl_1_bss_4 = NULL;
        }
        if (del > 0) {
            fn_1_19C9C(course);
        }
    }
    return course;
}

void fn_1_CAE4(M751_COURSE *course)
{
    fn_800821B0();
    ColMapActorExec();
}

void fn_1_CB08(M751_COURSE *course)
{
    if (course->unk48) {
        (void)course;
    }
}

HuVecF fn_1_CB18(M751_COURSE *course, HuVecF *pos)
{
    HuVecF flow;
    s32 num;
    s32 i;

    flow.x = 0.0f;
    flow.y = 0.0f;
    flow.z = 0.0f;
    num = course->points.size;
    for (i = 0; i < num - 1; i++) {
        HuVecF from = ((HuVecF *)course->points.data)[i];
        HuVecF to = ((HuVecF *)course->points.data)[i + 1];
        if (from.z < pos->z || to.z > pos->z) {
            continue;
        }
        {
            HuVecF *p = (HuVecF *)course->flow.data + i;
            flow = *p;
        }
        break;
    }
    return flow;
}

u8 fn_1_CC50(M751_COURSE *course, HuVecF *pos, HuVecF *prev, HuVecF *next)
{
    s32 num;
    s32 i;

    prev->x = 0.0f;
    prev->y = 0.0f;
    prev->z = 0.0f;
    next->x = 0.0f;
    next->y = 0.0f;
    next->z = 0.0f;
    num = course->points.size;
    for (i = 0; i < num; i++) {
        HuVecF *p = (HuVecF *)course->points.data + i;
        *next = *p;
        if (next->z <= pos->z) {
            HuVecF *q = (HuVecF *)course->points.data + (i - 1);
            *prev = *q;
            return TRUE;
        }
    }
    return FALSE;
}

/* Team no's water: the river surface drawn in that team's camera with its own screen copy,
 * through its material hook. */
M751_WATER *fn_1_CD70(M751_WATER *water, s32 no)
{
    M751_SCRCOPY *copy;

    fn_1_23774(&water->listener, 1);
    fn_1_277A0(&water->model, 0x810000);
    water->listener.vtbl = lbl_1_data_408;
    copy = fn_1_19B9C(sizeof(M751_SCRCOPY));
    if (copy) {
        M751_ScrCopyInit(copy, no);
    }
    water->copy = copy;
    water->no = no;
    water->scroll = 0.0f;
    water->scroll2 = 0.0f;
    fn_1_28104(&water->model, 0);
    fn_1_27FE0(&water->model, 4);
    fn_1_28018(&water->model, lbl_1_rodata_628[no]);
    fn_1_2818C(&water->model, water);
    Hu3DModelMatHookSet((water ? &water->model : (M751_MODEL *)NULL)->id, fn_1_D200);
    return water;
}

M751_RIPPLE *fn_1_CFC8(M751_RIPPLE *ripple, s16 del)
{
    if (ripple) {
        ripple->listener.vtbl = lbl_1_data_408;
        if (&ripple->model && &ripple->model) {
            fn_1_27C04(&ripple->model, -1);
        }
        fn_1_23850(&ripple->listener, 0);
        if (del > 0) {
            fn_1_19C9C(ripple);
        }
    }
    return ripple;
}

void fn_1_D050(void *unused, s16 modelId, float r, float g, float b)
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

/* The water's update: scroll the wave maps. */
void fn_1_D16C(M751_WATER *water)
{
    water->scroll -= 0.01f;
    if (water->scroll < 0.0f) {
        water->scroll += 1.0f;
    }
    water->scroll2 -= 0.01f;
    if (water->scroll2 < 0.0f) {
        water->scroll2 += 1.0f;
    }
}

void fn_1_D200(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *mat)
{
    fn_1_D240(drawObj->model->hookData, drawObj, mat);
}

static const GXColor lbl_1_rodata_72C = { 0x64, 0xC8, 0xA0, 0x50 };
static const float lbl_1_rodata_730[2][3] = { { 0.02f, 0.0f, 0.0f }, { 0.0f, 0.02f, 0.0f } };
static const float lbl_1_rodata_748[2][3] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.01f, 0.0f } };

/* The water's material hook: the team's screen copy, warped by the two scrolling wave maps and
 * tinted green. The copy covers only the team's part of the screen, so the projection is scaled
 * to the view's width. */
void fn_1_D240(M751_WATER *water, HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *mat)
{
    M751_TEXHOLD *hold = M751_TexHold();
    M751_SCRCOPY *copy = water->copy;
    GXColor color;
    Mtx proj;
    Mtx texMtx;
    Mtx trans;
    HU3D_CAMERA *cam;
    HuVecF vp;
    float scale;

    GXLoadTexObj(&copy->tex, GX_TEXMAP0);
    HuSprTexLoad(((ANIMDATA **)hold->anims.data)[0], 0, GX_TEXMAP1, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    HuSprTexLoad(((ANIMDATA **)hold->anims.data)[2], 0, GX_TEXMAP3, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    color = lbl_1_rodata_72C;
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
    vp = fn_1_B610(lbl_1_bss_18, water->no);
    cam = &Hu3DCamera[Hu3DCameraNo];
    scale = 0.5f * (vp.z / 640.0f);
    C_MTXLightPerspective(proj, cam->fov, cam->aspect, scale, -0.5f, scale, 0.5f);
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
    GXSetIndTexMtx(GX_ITM_1, (float(*)[3])lbl_1_rodata_730, 0);
    GXSetIndTexMtx(GX_ITM_2, (float(*)[3])lbl_1_rodata_748, 0);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_1);
    GXSetTevIndWarp(GX_TEVSTAGE1, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_2);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
}

/* Binds a member function to an object and registers it for an event key (fn_1_DD18). */
static inline void M751_Bind5(M751_EVDISPATCH *disp, M751_PTMF ptmf, void *obj, s32 key)
{
    M751_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_DD18(disp, &bound, key);
}

/* The starting gate: its model waits paused until the start signal (event 2), then opens. */
M751_GATE *fn_1_D6E8(M751_GATE *gate)
{
    fn_1_23774(&gate->listener, 1);
    fn_1_277A0(&gate->model, 0x810006);
    gate->listener.vtbl = lbl_1_data_3F8;
    fn_1_22AA4(&gate->disp, 0);
    gate->time = 0.0f;
    M751_Bind5(&gate->disp, lbl_1_data_3BC, gate, 2);
    fn_1_27FE0(&gate->model, 1);
    fn_1_28018(&gate->model, 3);
    fn_1_27C4C(&gate->model, HU3D_MOTATTR | 2);
    M751_SETSTATE(gate, lbl_1_data_3C8);
    return gate;
}

/* Delete the gate. */
M751_GATE *fn_1_D84C(M751_GATE *gate, s16 del)
{
    if (gate) {
        gate->listener.vtbl = lbl_1_data_3F8;
        fn_1_22B38(&gate->disp, -1);
        if (&gate->model && &gate->model) {
            fn_1_27C04(&gate->model, -1);
        }
        fn_1_23850(&gate->listener, 0);
        if (del > 0) {
            fn_1_19C9C(gate);
        }
    }
    return gate;
}

/* The gate's update: run its state. */
void fn_1_D8E0(M751_GATE *gate)
{
    if (fn_1_19A54(&gate->state)) {
        M751_CALLPTMF1(gate->state, gate);
    }
}

/* Event 2 (go): play the gate opening with its sound. */
void fn_1_D928(M751_GATE *gate, M751_EVMSG *msg)
{
    fn_1_27C84(&gate->model, HU3D_MOTATTR | 2);
    fn_1_15B80(0x685);
    M751_SETSTATE(gate, lbl_1_data_3D4);
}

/* Gate state: three seconds on, play the opening backwards to close the gate. */
void fn_1_D9A0(M751_GATE *gate)
{
    gate->time += 1.0 / 60.0;
    if (gate->time >= 3.0f) {
        fn_1_27C4C(&gate->model, HU3D_MOTATTR | 4);
        M751_SETSTATE(gate, lbl_1_data_3E0);
    }
}

/* Gate state: stop once the gate is shut. */
void fn_1_DA44(M751_GATE *gate)
{
    if (fn_1_28C20(&gate->model) <= 0.0f) {
        fn_1_27C4C(&gate->model, HU3D_MOTATTR | 2);
        M751_SETSTATE(gate, lbl_1_data_3EC);
    }
}

void fn_1_DAD0(M751_GATE *gate)
{
}

M751_VECTOR *fn_1_DAD4(M751_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M751_VecData(vec)) {
            M751_VecFree(vec);
        }
        if (del > 0) {
            fn_1_19C9C(vec);
        }
    }
    return vec;
}

void fn_1_DB58(M751_VECTOR *vec, u32 num, void *value)
{
    u8 *data;
    s8 *p;
    u32 n;

    if (num == 0) {
        return;
    }
    if (num > M751_VecMaxU8(vec)) {
        fprintf(M751_STDERR, "vector length error\n");
        fn_800F6464();
    }
    data = fn_1_19B9C(num);
    if (data == NULL) {
        fprintf(M751_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    vec->data = data;
    vec->size = num;
    vec->cap = num;
    for (n = num, p = vec->data; n != 0; n--) {
        *p++ = *(s8 *)value;
    }
}

M751_PTMFHANDLER *fn_1_DC50(M751_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_498;
        if (handler) {
            handler->vtbl = lbl_1_data_94;
        }
        if (del > 0) {
            fn_1_19C9C(handler);
        }
    }
    return handler;
}

/* Course base destructor (clears lbl_1_bss_4). */
M751_COURSE *fn_1_DCBC(M751_COURSE *course, s16 del)
{
    if (course) {
        lbl_1_bss_4 = NULL;
        if (del > 0) {
            fn_1_19C9C(course);
        }
    }
    return course;
}

void fn_1_DD18(M751_EVDISPATCH *disp, M751_BOUND *bound, s32 key)
{
    M751_PTMFHANDLER *handler = fn_1_19B9C(sizeof(M751_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_94;
        handler->vtbl = lbl_1_data_498;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_22C78(disp, (M751_EVHANDLER *)handler, key);
}

void fn_1_DDC8(M751_PTMFHANDLER *handler, M751_EVMSG *msg)
{
    M751_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

asm void fn_1_DE14(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_C644
}

asm void fn_1_DE1C(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_C4E4
}

/* Turns from toward to by a fraction rate (another copy). */
float fn_1_DE24(float from, float to, float rate)
{
    return M751_AngleLerp(from, to, rate);
}

/* Make a player's controller (fn_1_DF28, inlined). */
static inline M751_CTRL *M751_CtrlCreate(M751_GPLAYER *player, s32 playerNo)
{
    if (GwPlayerConf[playerNo].type != 0) {
        M751_COMCTRL *com = fn_1_19B9C(sizeof(M751_COMCTRL));
        if (com) {
            com = fn_1_3D8(com, player, GwPlayerConf[playerNo].comDif);
        }
        return (M751_CTRL *)com;
    }
    else {
        M751_PADCTRL *pad = fn_1_19B9C(sizeof(M751_PADCTRL));
        if (pad) {
            pad = fn_1_F8(pad, player);
        }
        return (M751_CTRL *)pad;
    }
}

M751_CTRL *fn_1_DF28(M751_GPLAYER *player, s32 playerNo)
{
    return M751_CtrlCreate(player, playerNo);
}

/* The player's six states (lbl_1_data_54C), filled the first time they are needed. */
static inline M751_PTMF *M751_PlayerStates(void)
{
    if (!lbl_1_bss_6C) {
        lbl_1_data_54C[0] = lbl_1_data_504;
        lbl_1_data_54C[1] = lbl_1_data_510;
        lbl_1_data_54C[2] = lbl_1_data_51C;
        lbl_1_data_54C[3] = lbl_1_data_528;
        lbl_1_data_54C[4] = lbl_1_data_534;
        lbl_1_data_54C[5] = lbl_1_data_540;
        lbl_1_bss_6C = 1;
    }
    return lbl_1_data_54C;
}

/* Switches the player to state mode (fn_1_F8B4, inlined). */
static inline void M751_PlayerMode(M751_GPLAYER *gp, s32 mode)
{
    gp->state = M751_PlayerStates()[mode];
    gp->mode = mode;
}

/* Eases the rowing motion's speed toward 10, faster or slower by how hard and which way the player
 * turns (fn_1_F7C4, inlined). */
static inline void M751_PaddleSpeed(M751_GPLAYER *gp, float dir, float amount)
{
    if (gp->motion == 0xAA005A) {
        float v = dir < 0.0f ? -amount : amount;
        gp->paddleTarget = 10.0f + 9.0f * v;
        gp->paddleSpeed = gp->paddleSpeed + 0.1f * (gp->paddleTarget - gp->paddleSpeed);
        fn_1_1C908(&gp->base.chr, gp->paddleSpeed);
    }
}

/* Binds a member function to an object and registers it for an event key (fn_1_11274). */
static inline void M751_Bind6(M751_EVDISPATCH *disp, M751_PTMF ptmf, void *obj, s32 key)
{
    M751_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_11274(disp, &bound, key);
}

/* Start a player motion unless it is already playing (fn_1_106B4, inlined). */
static inline void M751_PlayerMot(M751_GPLAYER *gp, u32 motId, u8 loop, float shift)
{
    if (gp->motion != motId) {
        fn_1_27C4C(&gp->base.chr.model, HU3D_MOTATTR | 2);
        fn_1_1C7DC(&gp->base.chr, motId, shift, 0.0f, loop == 0 ? 0 : HU3D_MOTATTR_LOOP);
        gp->motion = motId;
    }
}

static const u32 lbl_1_rodata_778[2] = { 1, 2 };
static const u32 lbl_1_rodata_780[7] = { 0xB00000, 0xB00001, 0xB00002, 0xAA005A, 0xAA005B, 0xB0001F, 0xAA0031 };
static const s32 lbl_1_rodata_7B4[2] = { 0x681, 0x682 };

/* A player (team no, player slot order[no]): the character in its boat, a rigid body for the
 * boat, a controller (computer or pad), two sprays from the oars, eight ripples, a shadow and a
 * finish marker, the collision map actor, the rowing sound and the event handlers. The player
 * starts high above the start and drops in (state 1 on event 0). */
M751_GPLAYER *fn_1_DFF0(M751_GPLAYER *gp, s32 no, s32 *order)
{
    HuVecF zero;
    s32 i;
    M751_MARKER *marker;
    M751_TEAMS *teams;
    s32 se[2];

    fn_1_23774(&gp->listener, 2);
    fn_1_2B33C(&gp->base, order[no], 2);
    gp->listener.vtbl = lbl_1_data_59C;
    gp->charNo = GwPlayerConf[order[no]].charNo;
    gp->playerNo = order[no];
    gp->no = no;
    gp->ctrl = NULL;
    gp->finished = FALSE;
    gp->goal = FALSE;
    gp->time = 0;
    gp->paddleTarget = 0.0f;
    gp->paddleSpeed = 0.0f;
    gp->ground = 0;
    fn_1_12908(&gp->body, 2.0f, 0.6f, 2.0f, 5.0f);
    gp->posed = FALSE;
    gp->rowing = FALSE;
    gp->started = FALSE;
    gp->com = GwPlayerConf[order[no]].type != 0;
    gp->splashSe = FALSE;
    fn_1_22AA4(&gp->disp, 0);
    gp->motion = -1;
    M751_Bind6(&gp->disp, lbl_1_data_4A8, gp, 0);
    M751_Bind6(&gp->disp, lbl_1_data_4B4, gp, 2);
    M751_Bind6(&gp->disp, lbl_1_data_4C0, gp, 3);
    M751_Bind6(&gp->disp, lbl_1_data_4CC, gp, 4);
    M751_Bind6(&gp->disp, lbl_1_data_4D8, gp, 5);
    M751_SetCtrl(gp, M751_CtrlCreate(gp, order[no]));
    fn_1_1C654(&gp->base.chr, (u32 *)lbl_1_rodata_780, 7);
    fn_1_27FE0(&gp->base.chr.model, 5);
    fn_1_28018(&gp->base.chr.model, lbl_1_rodata_778[no]);
    CharEffectLayerSet(4);
    CharModelVoiceFlagSet(gp->charNo, 1);
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    fn_1_27D6C(&gp->base.chr.model, &zero);
    fn_1_27DFC(&gp->base.chr.model, &zero);
    gp->boatPos.x = 0.0f;
    gp->boatPos.y = 0.0f;
    gp->boatPos.z = 0.0f;
    gp->boatRot.x = 0.0f;
    gp->boatRot.y = 0.0f;
    gp->boatRot.z = 0.0f;
    gp->tilt.x = 0.0f;
    gp->tilt.y = 0.0f;
    gp->tilt.z = 0.0f;
    PSMTXIdentity(gp->mtx);
    fn_1_106B4(gp, 0xAA005A, 0, 8.0f);
    fn_1_1C908(&gp->base.chr, 10.0f);
    gp->pos.x = -70.0f;
    gp->pos.y = 30.000002f;
    gp->pos.z = 1000.0f;
    gp->rot.x = 0.0f;
    gp->rot.y = 180.0f;
    gp->rot.z = 0.0f;
    for (i = 0; i < 2; i++) {
        gp->oar[i] = 0.0f;
    }
    for (i = 0; i < 2; i++) {
        M751_SPRAY *spray = fn_1_19B9C(sizeof(M751_SPRAY));
        if (spray) {
            spray = fn_1_1108(spray, no);
        }
        gp->sprays[i] = spray;
    }
    marker = fn_1_19B9C(sizeof(M751_MARKER));
    if (marker) {
        marker = fn_1_4A3C(marker, lbl_1_rodata_778[gp->no], 120.00001f, 0);
    }
    gp->shadow = marker;
    for (i = 0; i < 8; i++) {
        M751_RIPPLE *ripple = fn_1_19B9C(sizeof(M751_RIPPLE));
        if (ripple) {
            ripple = fn_1_2FB4(ripple, gp->no);
        }
        gp->ripples[i] = ripple;
    }
    gp->rippleNo = 0;
    gp->rippleTime = 0.0f;
    fn_1_F058(gp);
    gp->normal.x = 0.0f;
    gp->normal.y = 1.0f;
    gp->normal.z = 0.0f;
    fn_1_EAAC(gp);
    fn_1_F19C(gp, no);
    fn_1_F23C(gp, &gp->pos, &gp->rot);
    marker = fn_1_19B9C(sizeof(M751_MARKER));
    if (marker) {
        marker = fn_1_4A3C(marker, lbl_1_rodata_778[gp->no], 60.000004f, 0);
    }
    gp->marker = marker;
    fn_1_4BD4(gp->marker, &gp->pos);
    fn_1_4C2C(gp->marker, 0);
    teams = lbl_1_bss_8;
    fn_1_8108(teams, gp->no, gp);
    gp->vibrated = FALSE;
    se[0] = lbl_1_rodata_7B4[0];
    se[1] = lbl_1_rodata_7B4[1];
    gp->rowSe = fn_1_15B80(se[gp->no]);
    gp->rowVol = 0.0f;
    fn_1_F8B4(gp, 2);
    return gp;
}

/* Delete a player. */
M751_GPLAYER *fn_1_E988(M751_GPLAYER *gp, s16 del)
{
    s32 i;

    if (gp) {
        gp->listener.vtbl = lbl_1_data_59C;
        for (i = 0; i < 8; i++) {
            M751_RIPPLE *ripple = gp->ripples[i];
            if (ripple) {
                ((void *(*)(void *, s16))ripple->listener.vtbl[2])(ripple, 1);
            }
        }
        fn_1_22B38(&gp->disp, -1);
        if (&gp->body) {
            gp->body.vtbl = lbl_1_data_5AC;
        }
        if (&gp->ctrl) {
            M751_CTRL *ctrl = gp->ctrl;
            if (ctrl) {
                ((void *(*)(void *, s16))ctrl->vtbl[2])(ctrl, 1);
            }
        }
        fn_1_2B3A4(&gp->base, 0);
        fn_1_23850(&gp->listener, 0);
        if (del > 0) {
            fn_1_19C9C(gp);
        }
    }
    return gp;
}

/* Settles the boat's body where the player is. */
void fn_1_EAAC(M751_GPLAYER *gp)
{
    fn_1_13988(&gp->body, &gp->pos);
    fn_1_13020(&gp->body);
    fn_1_1365C(&gp->body, &gp->pos);
}

/* Pushes the boat along the river's flow (on water) and slows it on the banks; the splash sound
 * plays once when the boat hits a bank. */
static inline void M751_PlayerFlow(M751_GPLAYER *gp)
{
    if (gp->ground == 1) {
        HuVecF flow = fn_1_CB18(lbl_1_bss_4, &gp->pos);
        flow.y += 1.3620347f;
        fn_1_130D4(&gp->body, &gp->pos, &flow);
    }
    if (gp->ground == 0x80) {
        HuVecF v;
        v = fn_1_13A74(&gp->body);
        PSVECScale(&v, &v, 0.9f);
        fn_1_13AAC(&gp->body, &v);
        v = fn_1_13A90(&gp->body);
        PSVECScale(&v, &v, 0.9f);
        fn_1_13AC8(&gp->body, &v);
        v = fn_1_139E8(&gp->body);
        PSVECScale(&v, &v, 0.9f);
        fn_1_13A04(&gp->body, &v);
    }
    if (gp->ground & 0x80) {
        if (!gp->splashSe) {
            fn_1_15B80(lbl_1_data_4E4[gp->no]);
            gp->splashSe = TRUE;
        }
    }
    else {
        gp->splashSe = FALSE;
    }
}

/* One step of the boat's physics (unused; fn_1_F9FC does the same with more). */
void fn_1_EAF0(M751_GPLAYER *gp)
{
    fn_1_13988(&gp->body, &gp->pos);
    fn_1_13020(&gp->body);
    fn_1_ECF4(gp);
    M751_PlayerFlow(gp);
    fn_1_1365C(&gp->body, &gp->pos);
}

static const HuVecF lbl_1_rodata_7F0[2] = { { 50.0f, 0.0f, -50.0f }, { -50.0f, 0.0f, -50.0f } };
static const HuVecF lbl_1_rodata_808 = { 0.0f, 0.0f, 1.0f };

/* Rowing: each trigger pushes the boat forward at its oar (less on a bank) and turns that oar's
 * blade; the boat's spin is damped by a push at the oar on the side it turns away from. */
void fn_1_ECF4(M751_GPLAYER *gp)
{
    Mtx mtx;
    Mtx rotY;
    HuVecF oarPos[2];
    HuVecF fwd;
    HuVecF force;
    M751_CTRL *ctrl;
    float trig[2];
    float power;
    float scale;
    s32 i;
    s32 side;
    HuVecF spin;
    HSF_OBJECT *obj;

    fn_1_13314(&gp->body, mtx);
    PSMTXRotRad(rotY, 'y', 3.1415927f);
    PSMTXConcat(rotY, mtx, mtx);
    for (i = 0; i < 2; i++) {
        PSMTXMultVec(mtx, &lbl_1_rodata_7F0[i], &oarPos[i]);
        PSVECAdd(&gp->pos, &oarPos[i], &oarPos[i]);
    }
    PSMTXMultVec(mtx, &lbl_1_rodata_808, &fwd);
    ctrl = gp->ctrl;
    if (gp->rowing == TRUE) {
        trig[0] = ctrl->input.trigL;
        trig[1] = ctrl->input.trigR;
        power = 0.5448139f;
        if (gp->ground == 0x80) {
            power *= 0.2f;
        }
        for (i = 0; i < 2; i++) {
            scale = power * trig[i];
            PSVECScale(&fwd, &force, scale);
            fn_1_130D4(&gp->body, &oarPos[i], &force);
            obj = Hu3DModelObjPtrGet(gp->boat->id, lbl_1_data_4FC[i]);
            scale = (1.0 / 60.0) * (4.0f * (360.0f * trig[i]));
            if (i == 0) {
                obj->mesh.base.rot.z += scale;
                if (obj->mesh.base.rot.z > 360.0f) {
                    obj->mesh.base.rot.z -= 360.0f;
                }
            }
            else {
                obj->mesh.base.rot.z -= scale;
                if (obj->mesh.base.rot.z < 0.0f) {
                    obj->mesh.base.rot.z += 360.0f;
                }
            }
        }
    }
    spin = fn_1_13A58(&gp->body);
    side = spin.y > 0.0f ? 0 : 1;
    scale = 20.0 * fabs(spin.y);
    PSVECScale(&fwd, &force, scale);
    fn_1_130D4(&gp->body, &oarPos[side], &force);
}

/* The player's collision map actor: 100 high and wide, reporting what it stands on. */
void fn_1_F058(M751_GPLAYER *gp)
{
    M751_COLPARAM *col = &gp->col;

    col->height = 100.0f;
    col->radius = 100.0f;
    col->unk8 = 0.0f;
    col->no = gp->no;
    col->paramA = 0;
    col->paramB = 0;
    col->type = -1;
    col->mask = 0;
    col->narrowHook = NULL;
    col->hook = (void (*)(void *, void *))fn_1_F120;
    col->user = gp;
    col->attr = 0x1000005;
    ColMapActorParamSet((COLBODY_PARAM *)col, col->no);
    ColMapActorPosSet(&gp->pos, gp->no);
}

/* The collision actor's hook: keep the normal of what the player stands on, and what kind of
 * ground it is. */
void fn_1_F120(M751_COLBODY *body, void *user)
{
    M751_GPLAYER *gp = user;
    HuVecF *normal = &body->point[body->pointNum].normal;
    gp->normal.x = normal->x;
    gp->normal.y = normal->y;
    gp->normal.z = normal->z;
    fn_1_F194(gp, body->groundAttr);
}

void fn_1_F194(M751_GPLAYER *gp, u32 attr)
{
    gp->ground = attr;
}

static const u32 lbl_1_rodata_83C[2] = { 0x810007, 0x810008 };

/* Makes the boat model for team no. */
void fn_1_F19C(M751_GPLAYER *gp, s32 no)
{
    M751_MODEL *boat = fn_1_19B9C(sizeof(M751_MODEL));
    if (boat) {
        boat = fn_1_277A0(boat, lbl_1_rodata_83C[no]);
    }
    gp->boat = boat;
    fn_1_27FE0(gp->boat, 1);
    fn_1_28018(gp->boat, lbl_1_rodata_778[no]);
}

static const HuVecF lbl_1_rodata_844[2] = { { 50.0f, 30.000002f, -100.0f }, { -50.0f, 30.000002f, -100.0f } };
static const HuVecF lbl_1_rodata_85C = { 0.0f, 1.0f, 0.0f };
static const Quaternion lbl_1_rodata_868 = { 0.0f, 0.0f, 0.0f, 1.0f };

/* Places the boat and character at pos, tilting the boat toward the water's slope, and moves the
 * shadow, the oar sprays and the trail of ripples. */
void fn_1_F23C(M751_GPLAYER *gp, HuVecF *pos, HuVecF *rot)
{
    Quaternion q;
    Quaternion tilt;
    Mtx m;
    Mtx rotX;
    Mtx rotY;
    HuVecF angles;
    HuVecF p;
    M751_CTRL *ctrl;
    float trig[2];
    float power;
    float alpha;
    s32 i;

    gp->boatPos.x = pos->x;
    gp->boatPos.y = pos->y;
    gp->boatPos.z = pos->z;
    gp->boatPos.y -= 100.0f;
    gp->boatRot.y = rot->y;
    if (gp->ground == 1) {
        tilt = lbl_1_rodata_868;
        fn_1_2732C(&q, (HuVecF *)&lbl_1_rodata_85C, &gp->normal);
        PSQUATMultiply(&q, &tilt, &tilt);
        fn_800A7FB0(&tilt, &tilt);
        PSMTXQuat(m, &tilt);
        Hu3DMtxRotGet(m, &angles);
        gp->tilt.x = -angles.x;
        gp->tilt.z = -angles.z;
    }
    gp->boatRot.x = M751_AngleLerp(gp->boatRot.x, gp->tilt.x, 0.1f);
    gp->boatRot.z = M751_AngleLerp(gp->boatRot.z, gp->tilt.z, 0.1f);
    fn_1_27D6C(gp->boat, &gp->boatPos);
    fn_1_13314(&gp->body, gp->mtx);
    PSMTXRotRad(rotX, 'x', 0.017453292f * gp->boatRot.x);
    PSMTXRotRad(rotY, 'y', 3.1415927f);
    PSMTXConcat(rotX, gp->mtx, gp->mtx);
    PSMTXConcat(rotY, gp->mtx, gp->mtx);
    fn_1_281CC(gp->boat, gp->mtx);
    fn_1_27D6C(&gp->base.chr.model, &gp->boatPos);
    fn_1_281CC(&gp->base.chr.model, gp->mtx);
    p = gp->pos;
    p.y -= 200.0f;
    fn_1_4BD4(gp->shadow, &p);
    ctrl = gp->ctrl;
    trig[0] = ctrl->input.trigL;
    trig[1] = ctrl->input.trigR;
    for (i = 0; i < 2; i++) {
        PSMTXMultVec(gp->mtx, &lbl_1_rodata_844[i], &p);
        PSVECAdd(&gp->boatPos, &p, &p);
        power = gp->oar[i];
        if (power > 1.0f) {
            power = 1.0f;
        }
        fn_1_186C(gp->sprays[i], &p, power);
    }
    alpha = 1.0f;
    if (gp->ground == 0) {
        alpha = 0.0f;
    }
    gp->rippleTime += 1.0 / 60.0;
    if (gp->rippleTime > 0.2f) {
        p = gp->pos;
        p.y -= 80.0f;
        fn_1_318C(gp->ripples[gp->rippleNo], &p, &gp->rot, alpha);
        gp->rippleNo++;
        gp->rippleNo %= 8;
        gp->rippleTime = 0.0f;
    }
}

void fn_1_F7C4(M751_GPLAYER *gp, float dir, float amount)
{
    M751_PaddleSpeed(gp, dir, amount);
}

/* Switches the player to state mode. */
void fn_1_F8B4(M751_GPLAYER *gp, s32 mode)
{
    M751_PlayerMode(gp, mode);
}

/* The player's update: read the controller, run the state, then step the boat's physics (rowing,
 * the river's flow, the banks), keep the collision actor with it, place everything and report
 * the progress. The rowing sound follows the oars. */
void fn_1_F9FC(M751_GPLAYER *gp)
{
    HuVecF pos;

    if (gp->posed == TRUE) {
        return;
    }
    ColMapActorPosGet(&gp->pos, gp->no);
    gp->pos.y -= 100.0f;
    fn_1_0(gp->ctrl);
    if (fn_1_19A54(&gp->state)) {
        M751_CALLPTMF1(gp->state, gp);
    }
    if (gp->started == TRUE && gp->pos.z > -400.0f) {
        gp->pos.z = -400.0f;
    }
    fn_1_13988(&gp->body, &gp->pos);
    fn_1_13020(&gp->body);
    fn_1_ECF4(gp);
    M751_PlayerFlow(gp);
    fn_1_1365C(&gp->body, &gp->pos);
    pos = fn_1_13950(&gp->body);
    gp->pos.x = pos.x;
    gp->pos.y = pos.y;
    gp->pos.z = pos.z;
    gp->pos.y += 100.0f;
    ColMapActorPosSet(&gp->pos, gp->no);
    fn_1_F23C(gp, &gp->pos, &gp->rot);
    gp->ground = 0;
    fn_1_1458C(lbl_1_bss_20, gp->no, &gp->pos);
    if (gp->posed != TRUE) {
        if (gp->oar[0] <= 0.0f && gp->oar[1] <= 0.0f) {
            gp->rowVol -= 2.1166666f;
            if (gp->rowVol < 0.0f) {
                gp->rowVol = 0.0f;
            }
        }
        else {
            gp->rowVol = 127.0f;
        }
        HuAudFXVolSet(gp->rowSe, gp->rowVol);
    }
}

/* Player state 0: ready. */
void fn_1_FDBC(M751_GPLAYER *gp)
{
    gp->finished = TRUE;
}

/* Player state 1 (the drop in): sink down to the water at -50, spinning the oars faster the
 * higher the boat still is, and shake the controller once on landing. */
void fn_1_FDC8(M751_GPLAYER *gp)
{
    float t;
    float turn;
    s32 i;
    s16 id;
    HSF_OBJECT *obj;

    M751_PaddleSpeed(gp, 0.0f, 0.0f);
    gp->pos.y -= 10.0 / 3.0;
    t = (gp->pos.y - 100.0f) / 100.0f;
    if (t < 0.0f) {
        t = 0.0f;
    }
    if (t > 1.0f) {
        t = 1.0f;
    }
    id = gp->boat->id;
    for (i = 0; i < 2; i++) {
        obj = Hu3DModelObjPtrGet(id, lbl_1_data_594[i]);
        turn = (1.0 / 60.0) * (4.0f * (360.0f * t));
        if (i == 0) {
            obj->mesh.base.rot.z += turn;
            if (obj->mesh.base.rot.z > 360.0f) {
                obj->mesh.base.rot.z -= 360.0f;
            }
        }
        else {
            obj->mesh.base.rot.z -= turn;
            if (obj->mesh.base.rot.z < 0.0f) {
                obj->mesh.base.rot.z += 360.0f;
            }
        }
        gp->oar[i] = t;
    }
    if (gp->pos.y <= -50.0f) {
        gp->pos.y = -50.0f;
        if (gp->vibrated != TRUE) {
            omVibrate(gp->playerNo, 20, 7, 3);
            gp->vibrated = TRUE;
        }
    }
}

/* Player state 2: idle. */
void fn_1_1007C(M751_GPLAYER *gp)
{
    M751_PaddleSpeed(gp, 0.0f, 0.0f);
}

static const HuVecF lbl_1_rodata_8A4 = { 0.0f, 1500.0f, 800.0f };

/* Player state 3 (racing): the triggers drive the oars, the team's camera follows from behind
 * and above, the rowing motion leans with the turn, and the start line is closed behind the
 * player once passed. */
void fn_1_10128(M751_GPLAYER *gp)
{
    M751_CTRL *ctrl = gp->ctrl;
    HuVecF stick;
    HuVecF target;
    HuVecF camPos;
    float turn;
    float amount;

    stick.x = 0.0f;
    stick.y = 0.0f;
    stick.z = 0.0f;
    stick.x = ctrl->input.x;
    stick.z = -ctrl->input.y;
    gp->oar[0] = ctrl->input.trigL;
    gp->oar[1] = ctrl->input.trigR;
    target = gp->pos;
    target.y -= 400.0f;
    PSVECAdd(&target, (HuVecF *)&lbl_1_rodata_8A4, &camPos);
    fn_1_B660(lbl_1_bss_18, gp->no, &camPos, &target);
    fn_1_104B4(gp);
    turn = -ctrl->input.trigL + ctrl->input.trigR;
    amount = fabs(turn);
    M751_PaddleSpeed(gp, turn, amount);
    if (gp->started != TRUE && gp->pos.z <= -400.0f) {
        gp->started = TRUE;
    }
}

static const HuVecF lbl_1_rodata_8B4 = { -800.0f, 1200.0f, -400.0f };
static const HuVecF lbl_1_rodata_8C0 = { 0.0f, 1500.0f, 800.0f };

/* Player state 4 (stopped): the camera holds on the player, from the side once past the goal. */
void fn_1_1035C(M751_GPLAYER *gp)
{
    HuVecF target;
    HuVecF camPos;

    M751_PaddleSpeed(gp, 0.0f, 0.0f);
    target = gp->pos;
    if (gp->goal == TRUE) {
        PSVECAdd(&target, (HuVecF *)&lbl_1_rodata_8B4, &camPos);
    }
    else {
        target.y -= 400.0f;
        PSVECAdd(&target, (HuVecF *)&lbl_1_rodata_8C0, &camPos);
    }
    fn_1_B660(lbl_1_bss_18, gp->no, &camPos, &target);
}

/* Player state 5: posed at the finish. */
void fn_1_104B0(M751_GPLAYER *gp)
{
}

/* Crossing the goal line (z -20000): note the race time and stop the clock, shake the
 * controller, play the goal motion and go idle. */
void fn_1_104B4(M751_GPLAYER *gp)
{
    if (gp->pos.z <= -20000.0f) {
        gp->goal = TRUE;
        gp->time = fn_1_13DF4(lbl_1_bss_24);
        fn_1_13D3C(lbl_1_bss_24);
        omVibrate(gp->playerNo, 20, 20, 0);
        fn_1_106B4(gp, 0xAA005B, 0, 8.0f);
        M751_PlayerMode(gp, 2);
    }
}

void fn_1_106B4(M751_GPLAYER *gp, u32 motId, u8 loop, float shift)
{
    M751_PlayerMot(gp, motId, loop, shift);
}

/* Event 0: start the oar sprays and drop the player in. */
void fn_1_10754(M751_GPLAYER *gp, M751_EVMSG *msg)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        fn_1_18E0(gp->sprays[i], &gp->pos);
    }
    M751_PlayerMode(gp, 1);
}

/* Event 2 (go): start rowing. */
void fn_1_108EC(M751_GPLAYER *gp, M751_EVMSG *msg)
{
    gp->rowing = TRUE;
    M751_PlayerMode(gp, 3);
}

/* Event 3 (time is up): stop rowing. */
void fn_1_10A38(M751_GPLAYER *gp, M751_EVMSG *msg)
{
    gp->rowing = FALSE;
    M751_PlayerMode(gp, 4);
}

static const HuVecF lbl_1_rodata_8D0[2] = { { 900.0f, -2437.0f, -20938.0f }, { 1046.0f, -2437.0f, -20796.0f } };
static const HuVecF lbl_1_rodata_8E8[2] = { { 550.0f, -2620.0f, -21100.0f }, { 300.0f, -2620.0f, -21100.0f } };
static const HuVecF lbl_1_rodata_900 = { 0.0f, -180.0f, 0.0f };

/* Event 4 (the finish shot): the character stands on the bank by the finish line facing the
 * camera, the boat lies by the line, the sprays, ripples and rowing sound stop and the finish
 * marker shows. */
void fn_1_10B84(M751_GPLAYER *gp, M751_EVMSG *msg)
{
    HuVecF chrPos[2];
    HuVecF boatPos[2];
    HuVecF boatRot;
    s32 winner;
    float rotY;
    Mtx rot;
    HuVecF p;
    s32 i;

    memcpy(chrPos, lbl_1_rodata_8D0, sizeof(chrPos));
    memcpy(boatPos, lbl_1_rodata_8E8, sizeof(boatPos));
    boatRot = lbl_1_rodata_900;
    winner = *(s32 *)msg->p2;
    rotY = fn_1_B6B0(lbl_1_bss_18, 0, &chrPos[gp->no]);
    PSMTXIdentity(gp->mtx);
    PSMTXRotRad(rot, 'y', 0.017453292f * rotY);
    PSMTXConcat(rot, gp->mtx, gp->mtx);
    fn_1_27FE0(&gp->base.chr.model, 7);
    fn_1_27D6C(&gp->base.chr.model, &chrPos[gp->no]);
    fn_1_281CC(&gp->base.chr.model, gp->mtx);
    PSMTXIdentity(gp->mtx);
    gp->pos.x = boatPos[gp->no].x;
    gp->pos.y = boatPos[gp->no].y;
    gp->pos.z = boatPos[gp->no].z;
    gp->rot.x = boatRot.x;
    gp->rot.y = boatRot.y;
    gp->rot.z = boatRot.z;
    fn_1_27D6C(gp->boat, &gp->pos);
    fn_1_281CC(gp->boat, gp->mtx);
    p = gp->pos;
    p.y -= 200.0f;
    fn_1_4BD4(gp->shadow, &p);
    fn_1_28018(&gp->base.chr.model, 1);
    fn_1_28018(gp->boat, 1);
    fn_1_4BF0(gp->shadow, 1);
    for (i = 0; i < 8; i++) {
        fn_1_31E4(gp->ripples[i], 1);
    }
    for (i = 0; i < 2; i++) {
        fn_1_1AE8(gp->sprays[i]);
    }
    M751_PlayerMot(gp, 0xB00000, 1, 0.0f);
    gp->posed = TRUE;
    fn_1_4BD4(gp->marker, &chrPos[gp->no]);
    fn_1_4BF0(gp->marker, 1);
    fn_1_4C2C(gp->marker, 1);
    gp->oar[0] = 0.0f;
    gp->oar[1] = 0.0f;
    fn_1_15BA8(gp->rowSe);
    M751_PlayerMode(gp, 5);
}

void fn_1_10FFC(M751_GPLAYER *gp, M751_EVMSG *msg)
{
    s32 winner = *(s32 *)msg->p2;

    if (winner == -1) {
        M751_PlayerMot(gp, 0xAA0031, 0, 8.0f);
    }
    else if (winner == gp->no) {
        M751_PlayerMot(gp, 0xB0001F, 0, 8.0f);
        fn_1_26C88(gp->playerNo);
    }
    else {
        M751_PlayerMot(gp, 0xAA0031, 0, 8.0f);
    }
}

/* The boat's turn as last placed. */
void fn_1_1116C(M751_GPLAYER *gp, Mtx out)
{
    PSMTXCopy(gp->mtx, out);
}

/* Rigid body destructor. */
M751_BODY *fn_1_111A0(M751_BODY *body, s16 del)
{
    if (body) {
        body->vtbl = lbl_1_data_5AC;
        if (del > 0) {
            fn_1_19C9C(body);
        }
    }
    return body;
}

M751_CTRL **fn_1_111F8(M751_CTRL **owner, s16 del)
{
    M751_CTRL *ctrl;

    if (owner) {
        ctrl = *owner;
        if (ctrl) {
            ctrl = ((void *(*)(void *, s16))ctrl->vtbl[2])(ctrl, 1);
        }
        if (del > 0) {
            fn_1_19C9C(owner);
        }
    }
    return owner;
}

void fn_1_11274(M751_EVDISPATCH *disp, M751_BOUND *bound, s32 key)
{
    M751_PTMFHANDLER *handler = fn_1_19B9C(sizeof(M751_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_94;
        handler->vtbl = lbl_1_data_5B8;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_22C78(disp, (M751_EVHANDLER *)handler, key);
}

M751_PTMFHANDLER *fn_1_11324(M751_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_5B8;
        if (handler) {
            handler->vtbl = lbl_1_data_94;
        }
        if (del > 0) {
            fn_1_19C9C(handler);
        }
    }
    return handler;
}

void fn_1_11390(M751_PTMFHANDLER *handler, M751_EVMSG *msg)
{
    M751_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* File 3's static times, in frames: two seconds and twice 3.5 seconds. */
void fn_1_113DC(void)
{
    lbl_1_bss_60 = fn_1_71C0(2);
    lbl_1_bss_64 = fn_1_7244(3.5);
    lbl_1_bss_68 = fn_1_7244(3.5);
}
/* ==== File 4 (0x1145C-0x15780) ==== */

float fn_1_1145C(HuVecF *dir)
{
    return M751_Heading(dir);
}

float fn_1_114B4(float from, float to, float rate)
{
    return M751_AngleLerp(from, to, rate);
}

/* Binds a member function to an object and registers it for an event key (fn_1_12624). */
static inline void M751_Bind7(M751_EVDISPATCH *disp, M751_PTMF ptmf, void *obj, s32 key)
{
    M751_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_12624(disp, &bound, key);
}

/* Start a fish motion unless it is already playing (fn_1_11A40, inlined). */
static inline void M751_FishMot(M751_FISH *fish, u32 dataNum, u8 loop)
{
    if (fish->motion != dataNum) {
        fn_1_297B0(&fish->model, dataNum, 8.0f, 0.0f, loop == 0 ? 0 : HU3D_MOTATTR_LOOP);
        fish->motion = dataNum;
    }
}

static const u32 lbl_1_rodata_920[2] = { 1, 2 };
static const u32 lbl_1_rodata_928[2] = { 0x810011, 0x810012 };

/* A fish for team kind: a copy of the fish model, with a shadow and a splash. It leaps out at
 * the start (event 0), then swims down the river ahead of its team's camera (event 2) and bobs
 * by the finish line in the finish shot (event 4). */
M751_FISH *fn_1_115B8(M751_FISH *fish, M751_MODEL *model, s32 kind, s32 motNo, HuVecF *pos, HuVecF *rot)
{
    M751_MARKER *shadow;
    M751_SPLASH *splash;

    fn_1_23774(&fish->listener, 4);
    fn_1_29464(&fish->model, model);
    fish->listener.vtbl = lbl_1_data_634;
    fish->pos = *pos;
    fish->rot = *rot;
    fish->motion = -1;
    fish->kind = kind;
    fish->dir = 0;
    fish->splashed = FALSE;
    fish->jumpTime = 0.0f;
    fish->step = 0;
    fish->vy = 0.0f;
    fn_1_22AA4(&fish->disp, 0);
    M751_Bind7(&fish->disp, lbl_1_data_5C8, fish, 0);
    M751_Bind7(&fish->disp, lbl_1_data_5D4, fish, 2);
    M751_Bind7(&fish->disp, lbl_1_data_5E0, fish, 4);
    fn_1_27C84(&fish->model.model, HU3D_ATTR_DISPOFF);
    fn_1_27C4C(&fish->model.model, 0x4000);
    fn_1_27FE0(&fish->model.model, 2);
    fn_1_27D6C(&fish->model.model, &fish->pos);
    fn_1_27DFC(&fish->model.model, &fish->rot);
    fn_1_28018(&fish->model.model, lbl_1_rodata_920[kind]);
    fn_1_295F8(&fish->model, (u32 *)lbl_1_rodata_928, 2);
    fn_1_11A40(fish, lbl_1_rodata_928[motNo], 1);
    fn_1_28B00(&fish->model.model, fn_1_2C91C(30.0f));
    fish->time = 0.0f;
    fish->wait = 2.0f + fn_1_2C91C(4.0f);
    fish->speed = 0.0f;
    fish->goalRot.x = 0.0f;
    fish->goalRot.y = 0.0f;
    fish->goalRot.z = 0.0f;
    fish->goalRot.y = rot->y;
    fish->shadowDepth = 200.0f;
    shadow = fn_1_19B9C(sizeof(M751_MARKER));
    if (shadow) {
        shadow = fn_1_4A3C(shadow, lbl_1_rodata_920[kind], 60.000004f, 0);
    }
    fish->shadow = shadow;
    splash = fn_1_19B9C(sizeof(M751_SPLASH));
    if (splash) {
        splash = fn_1_1B74(splash);
    }
    fish->splash = splash;
    fish->airTime = 0.0f;
    M751_SETSTATE(fish, lbl_1_data_5EC);
    return fish;
}

void fn_1_11A40(M751_FISH *fish, u32 dataNum, u8 loop)
{
    M751_FishMot(fish, dataNum, loop);
}

/* Delete a fish. */
M751_FISH *fn_1_11AD4(M751_FISH *fish, s16 del)
{
    if (fish) {
        fish->listener.vtbl = lbl_1_data_634;
        fn_1_22B38(&fish->disp, -1);
        fn_1_294D0(&fish->model, 0);
        fn_1_23850(&fish->listener, 0);
        if (del > 0) {
            fn_1_19C9C(fish);
        }
    }
    return fish;
}

/* The fish's update: run its state, then place the model a little below its position, the shadow
 * at its depth, and the model's turn. */
void fn_1_11B50(M751_FISH *fish)
{
    HuVecF p;

    if (fn_1_19A54(&fish->state)) {
        M751_CALLPTMF1(fish->state, fish);
    }
    p.x = fish->pos.x;
    p.y = fish->pos.y - 150.0f;
    p.z = fish->pos.z;
    fn_1_27D6C(&fish->model.model, &p);
    p.x = fish->pos.x;
    p.y = fish->pos.y - fish->shadowDepth;
    p.z = fish->pos.z;
    fn_1_4BD4(fish->shadow, &p);
    fn_1_27DFC(&fish->model.model, &fish->rot);
}

void fn_1_11C7C(M751_FISH *fish)
{
}

static const HuVecF lbl_1_rodata_970 = { -300.0f, 40.0f, -850.0f };

/* Fish state (event 0): a moment after the start the fish leaps out of the water, nose up while
 * rising and down while falling, splashing once it has been in the air a while, then swims on
 * once back below the water line. */
void fn_1_11C80(M751_FISH *fish)
{
    float prev;
    float dy;

    switch (fish->step) {
        case 0:
            fish->jumpTime += 1.0 / 60.0;
            if (fish->jumpTime < 0.2f) {
                break;
            }
            fish->vy = 10.0f;
            fish->goalRot.x = 0.0f;
            fish->step++;
        case 1:
            prev = fish->vy;
            fish->vy -= 0.27240694f;
            dy = 0.5f * (fish->vy + prev);
            fish->pos.y += dy;
            fish->pos.x += 10.0 / 3.0;
            fish->pos.z += 10.0 / 3.0;
            if (fish->vy > 0.0f) {
                fish->goalRot.x = -30.0f;
            }
            else {
                fish->goalRot.x = 30.0f;
            }
            if (!fish->splashed && fish->airTime > 1.2f) {
                fn_1_2144(fish->splash, &fish->pos, 1.0f);
                fish->splashed = TRUE;
            }
            fish->airTime += 1.0 / 60.0;
            if (fish->pos.y > lbl_1_rodata_970.y) {
                break;
            }
            fish->splashed = FALSE;
            fish->vy = 0.0f;
            fish->goalRot.x = 0.0f;
            fish->goalRot.y = 0.0f;
            fish->goalRot.z = 0.0f;
            fish->step++;
        case 2:
            fish->pos.z += 10.0 / 3.0;
    }
    fish->rot.x = fish->rot.x + 0.1f * (fish->goalRot.x - fish->rot.x);
    fish->rot.y = fish->rot.y + 0.1f * (fish->goalRot.y - fish->rot.y);
    fish->shadowDepth = 200.0f + (fish->pos.y - lbl_1_rodata_970.y);
}

/* Fish state: swim down the river's middle line, turning toward the next point; once 1000 behind
 * the team's camera, wait to come back. */
void fn_1_11F54(M751_FISH *fish)
{
    HuVecF camPos;
    HuVecF prev;
    HuVecF next;
    HuVecF dir;
    HuVecF d;
    float heading;

    camPos = fn_1_B638(lbl_1_bss_18, fish->kind);
    fn_1_CC50(lbl_1_bss_4, &fish->pos, &prev, &next);
    PSVECSubtract(&prev, &fish->pos, &dir);
    PSVECNormalize(&dir, &dir);
    heading = (180.0 * atan2(dir.x, dir.z)) / M_PI;
    fish->rot.y = M751_AngleLerp(fish->rot.y, heading, 0.1f);
    PSVECScale(&dir, &dir, 6.6666665f);
    PSVECAdd(&fish->pos, &dir, &fish->pos);
    PSVECSubtract(&fish->pos, &camPos, &d);
    if (d.z >= 1000.0f) {
        M751_SETSTATE(fish, lbl_1_data_5F8);
    }
}

/* Fish state: come back on the river's line 3000 ahead of the team's camera (on the near bank
 * past the goal), then swim again. */
void fn_1_121C4(M751_FISH *fish)
{
    HuVecF camPos;
    HuVecF prev;
    HuVecF next;

    fish->time += 1.0 / 60.0;
    if (fish->wait < fish->time) {
        return;
    }
    camPos = fn_1_B638(lbl_1_bss_18, fish->kind);
    camPos.z -= 3000.0f;
    fn_1_CC50(lbl_1_bss_4, &camPos, &prev, &next);
    fish->pos.x = next.x;
    fish->pos.y = next.y;
    fish->pos.z = next.z;
    if (fish->pos.z < -20000.0f) {
        fish->pos.x = -800.0f;
    }
    fish->time = 0.0f;
    fish->wait = 2.0f + fn_1_2C91C(4.0f);
    M751_SETSTATE(fish, lbl_1_data_604);
}

static const float lbl_1_rodata_9C4[2] = { 1.6666666f, 0.8333333f };

/* Fish state (finish shot): bob back and forth by the finish line. */
void fn_1_12348(M751_FISH *fish)
{
    if (fish->dir == 0) {
        fish->speed += 0.05f * lbl_1_rodata_9C4[fish->kind];
        fish->pos.z += fish->speed;
        if (fish->pos.z > 100.0f + fish->base.z) {
            fish->pos.z = 100.0f + fish->base.z;
            fish->speed = 0.0f;
            fish->dir = 1;
        }
    }
    else {
        fish->pos.z += -lbl_1_rodata_9C4[fish->kind];
        if (fish->pos.z < fish->base.z) {
            fish->pos.z = fish->base.z;
            fish->dir = 0;
        }
    }
}

/* Event 0: leap. */
void fn_1_12438(M751_FISH *fish, M751_EVMSG *msg)
{
    M751_SETSTATE(fish, lbl_1_data_610);
}

/* Event 2: swim. */
void fn_1_1247C(M751_FISH *fish, M751_EVMSG *msg)
{
    fish->shadowDepth = 200.0f;
    M751_SETSTATE(fish, lbl_1_data_61C);
}

static const HuVecF lbl_1_rodata_9D4[2] = { { 550.0f, -2550.0f, -20900.0f }, { 350.0f, -2550.0f, -21000.0f } };

/* Event 4 (the finish shot): bob by the finish line. */
void fn_1_124D0(M751_FISH *fish, M751_EVMSG *msg)
{
    HuVecF places[2];
    HuVecF *place;

    memcpy(places, lbl_1_rodata_9D4, sizeof(places));
    place = &places[fish->kind];
    fish->pos.x = place->x;
    fish->pos.y = place->y;
    fish->pos.z = place->z;
    fish->base.x = fish->pos.x;
    fish->base.y = fish->pos.y;
    fish->base.z = fish->pos.z;
    fish->rot.x = 0.0f;
    fn_1_28018(&fish->model.model, 1);
    fn_1_4BF0(fish->shadow, 1);
    M751_FishMot(fish, 0x810012, 1);
    M751_SETSTATE(fish, lbl_1_data_628);
}

void fn_1_12624(M751_EVDISPATCH *disp, M751_BOUND *bound, s32 key)
{
    M751_PTMFHANDLER *handler = fn_1_19B9C(sizeof(M751_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_94;
        handler->vtbl = lbl_1_data_644;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_22C78(disp, (M751_EVHANDLER *)handler, key);
}

M751_PTMFHANDLER *fn_1_126D4(M751_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_644;
        if (handler) {
            handler->vtbl = lbl_1_data_94;
        }
        if (del > 0) {
            fn_1_19C9C(handler);
        }
    }
    return handler;
}

void fn_1_12740(M751_PTMFHANDLER *handler, M751_EVMSG *msg)
{
    M751_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* Sets a 4x4 matrix to the identity. */
void fn_1_1278C(Mtx44 m)
{
    m[0][0] = 1.0f;
    m[0][1] = 0.0f;
    m[0][2] = 0.0f;
    m[0][3] = 0.0f;
    m[1][0] = 0.0f;
    m[1][1] = 1.0f;
    m[1][2] = 0.0f;
    m[1][3] = 0.0f;
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = 1.0f;
    m[2][3] = 0.0f;
    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
    m[3][3] = 1.0f;
}

/* A rigid body: a unit box of unit mass. */
M751_BODY *fn_1_12890(M751_BODY *body)
{
    body->vtbl = lbl_1_data_5AC;
    fn_1_12970(body);
    fn_1_12E98(body, 1.0f, 1.0f, 1.0f, 1.0f);
    return body;
}

/* A rigid body: a box of the given width, height and depth and mass. */
M751_BODY *fn_1_12908(M751_BODY *body, float w, float h, float d, float mass)
{
    body->vtbl = lbl_1_data_5AC;
    fn_1_12970(body);
    fn_1_12E98(body, w, h, d, mass);
    return body;
}

/* Clears a rigid body: at rest at the origin, unturned, with unit inertia. */
void fn_1_12970(M751_BODY *body)
{
    body->pos.x = 0.0f;
    body->pos.y = 0.0f;
    body->pos.z = 0.0f;
    body->prevPos.x = 0.0f;
    body->prevPos.y = 0.0f;
    body->prevPos.z = 0.0f;
    body->size.x = 0.0f;
    body->size.y = 0.0f;
    body->size.z = 0.0f;
    body->mom.x = 0.0f;
    body->mom.y = 0.0f;
    body->mom.z = 0.0f;
    body->angMom.x = 0.0f;
    body->angMom.y = 0.0f;
    body->angMom.z = 0.0f;
    body->vel.x = 0.0f;
    body->vel.y = 0.0f;
    body->vel.z = 0.0f;
    body->angVel.x = 0.0f;
    body->angVel.y = 0.0f;
    body->angVel.z = 0.0f;
    body->force.x = 0.0f;
    body->force.y = 0.0f;
    body->force.z = 0.0f;
    body->torque.x = 0.0f;
    body->torque.y = 0.0f;
    body->torque.z = 0.0f;
    body->quat.x = 0.0f;
    body->quat.y = 0.0f;
    body->quat.z = 0.0f;
    PSMTXIdentity(body->mtx);
    PSMTXIdentity(body->prevMtx);
    body->inertia[0][0] = 1.0f;
    body->inertia[0][1] = 0.0f;
    body->inertia[0][2] = 0.0f;
    body->inertia[0][3] = 0.0f;
    body->inertia[1][0] = 0.0f;
    body->inertia[1][1] = 1.0f;
    body->inertia[1][2] = 0.0f;
    body->inertia[1][3] = 0.0f;
    body->inertia[2][0] = 0.0f;
    body->inertia[2][1] = 0.0f;
    body->inertia[2][2] = 1.0f;
    body->inertia[2][3] = 0.0f;
    body->inertia[3][0] = 0.0f;
    body->inertia[3][1] = 0.0f;
    body->inertia[3][2] = 0.0f;
    body->inertia[3][3] = 1.0f;
    body->invInertia[0][0] = 1.0f;
    body->invInertia[0][1] = 0.0f;
    body->invInertia[0][2] = 0.0f;
    body->invInertia[0][3] = 0.0f;
    body->invInertia[1][0] = 0.0f;
    body->invInertia[1][1] = 1.0f;
    body->invInertia[1][2] = 0.0f;
    body->invInertia[1][3] = 0.0f;
    body->invInertia[2][0] = 0.0f;
    body->invInertia[2][1] = 0.0f;
    body->invInertia[2][2] = 1.0f;
    body->invInertia[2][3] = 0.0f;
    body->invInertia[3][0] = 0.0f;
    body->invInertia[3][1] = 0.0f;
    body->invInertia[3][2] = 0.0f;
    body->invInertia[3][3] = 1.0f;
    body->worldInvInertia[0][0] = 1.0f;
    body->worldInvInertia[0][1] = 0.0f;
    body->worldInvInertia[0][2] = 0.0f;
    body->worldInvInertia[0][3] = 0.0f;
    body->worldInvInertia[1][0] = 0.0f;
    body->worldInvInertia[1][1] = 1.0f;
    body->worldInvInertia[1][2] = 0.0f;
    body->worldInvInertia[1][3] = 0.0f;
    body->worldInvInertia[2][0] = 0.0f;
    body->worldInvInertia[2][1] = 0.0f;
    body->worldInvInertia[2][2] = 1.0f;
    body->worldInvInertia[2][3] = 0.0f;
    body->worldInvInertia[3][0] = 0.0f;
    body->worldInvInertia[3][1] = 0.0f;
    body->worldInvInertia[3][2] = 0.0f;
    body->worldInvInertia[3][3] = 1.0f;
    body->mass = 0.0f;
}

/* Sets a rigid body's box and mass, with the box's inertia. */
void fn_1_12E98(M751_BODY *body, float w, float h, float d, float mass)
{
    fn_1_12970(body);
    body->quat.w = 1.0f;
    PSMTXIdentity(body->mtx);
    PSMTXIdentity(body->prevMtx);
    body->size.x = w;
    body->size.y = h;
    body->size.z = d;
    body->mass = mass;
    body->inertia[0][0] = (mass * (h * h + d * d)) / 12.0f;
    body->inertia[1][1] = (mass * (w * w + d * d)) / 12.0f;
    body->inertia[2][2] = (mass * (w * w + h * h)) / 12.0f;
    body->inertia[3][3] = 1.0f;
    body->invInertia[0][0] = 1.0f / body->inertia[0][0];
    body->invInertia[1][1] = 1.0f / body->inertia[1][1];
    body->invInertia[2][2] = 1.0f / body->inertia[2][2];
    body->invInertia[3][3] = 1.0f;
    body->mass = mass;
}

/* Starts a step: clears the force and torque and turns the inverse inertia into the world. */
void fn_1_13020(M751_BODY *body)
{
    Mtx t;

    body->force.x = 0.0f;
    body->force.y = 0.0f;
    body->force.z = 0.0f;
    body->torque.x = 0.0f;
    body->torque.y = 0.0f;
    body->torque.z = 0.0f;
    PSMTXTranspose(body->mtx, t);
    PSMTXConcat(*(Mtx *)body->invInertia, t, t);
    PSMTXConcat(body->mtx, t, *(Mtx *)body->worldInvInertia);
}

/* Applies force at point: the part along the line to the middle pushes, the rest turns. */
static inline void M751_BodyPush(M751_BODY *body, HuVecF *point, HuVecF *force)
{
    HuVecF r;
    HuVecF push;
    HuVecF turn;
    HuVecF torque;
    float len2;
    float t;

    PSVECSubtract(point, &body->pos, &r);
    len2 = PSVECDotProduct(&r, &r);
    if (len2 < 1e-05f) {
        PSVECAdd(&body->force, force, &body->force);
        return;
    }
    t = PSVECDotProduct(force, &r) / len2;
    PSVECScale(&r, &push, t);
    PSVECAdd(&body->force, &push, &body->force);
    PSVECSubtract(force, &push, &turn);
    PSVECCrossProduct(&turn, &r, &torque);
    PSVECScale(&torque, &torque, 1.0f / len2);
    PSVECAdd(&body->torque, &torque, &body->torque);
}

/* Applies a force at a point. */
void fn_1_130D4(M751_BODY *body, HuVecF *point, HuVecF *force)
{
    M751_BodyPush(body, point, force);
}

/* Moves the momentum on by dt and works out the velocities (the body itself is not moved). */
void fn_1_131F0(M751_BODY *body, float dt)
{
    HuVecF d;

    PSVECScale(&body->force, &d, dt);
    PSVECAdd(&body->mom, &d, &body->mom);
    PSVECScale(&body->torque, &d, dt);
    PSVECAdd(&body->angMom, &d, &body->angMom);
    PSVECScale(&body->mom, &body->vel, 1.0f / body->mass);
    fn_800A7A8C(body->worldInvInertia, &body->angMom, &body->angVel);
}

/* Applies the water's drag. */
void fn_1_132B0(M751_BODY *body)
{
    float drag = lbl_1_data_658;
    HuVecF d;

    PSVECScale(&body->vel, &d, drag);
    PSVECSubtract(&body->force, &d, &body->force);
}

void fn_1_13314(M751_BODY *body, Mtx out)
{
    PSMTXCopy(body->mtx, out);
}

void fn_1_13348(M751_BODY *body, Mtx out)
{
    PSMTXCopy(body->prevMtx, out);
}

/* Moves a rigid body on by dt. */
static inline void M751_BodyStep(M751_BODY *body, float dt)
{
    HuVecF d;
    HuVecF spin;
    Quaternion q;

    PSVECScale(&body->force, &d, dt);
    PSVECAdd(&body->mom, &d, &body->mom);
    PSVECScale(&body->torque, &d, dt);
    PSVECAdd(&body->angMom, &d, &body->angMom);
    PSVECScale(&body->mom, &body->vel, 1.0f / body->mass);
    fn_800A7A8C(body->worldInvInertia, &body->angMom, &body->angVel);
    body->prevPos.x = body->pos.x;
    body->prevPos.y = body->pos.y;
    body->prevPos.z = body->pos.z;
    PSMTXCopy(body->mtx, body->prevMtx);
    PSVECScale(&body->vel, &d, dt);
    PSVECAdd(&body->pos, &d, &body->pos);
    PSVECScale(&body->angVel, &spin, 0.5f * dt);
    q.x = spin.x;
    q.y = spin.y;
    q.z = spin.z;
    q.w = 1.0f;
    PSQUATMultiply(&q, &body->quat, &body->quat);
    fn_800A7FB0(&body->quat, &body->quat);
    PSMTXQuat(body->mtx, &body->quat);
}

/* Moves the body on by dt. */
void fn_1_1337C(M751_BODY *body, float dt)
{
    M751_BodyStep(body, dt);
}

/* Applies the body's weight at point. */
static inline void M751_BodyWeigh(M751_BODY *body, HuVecF *point)
{
    float w = -lbl_1_data_65C * body->mass;
    HuVecF weight;

    weight.x = 0.0f;
    weight.y = w;
    weight.z = 0.0f;
    M751_BodyPush(body, point, &weight);
}

/* Applies the body's weight at a point. */
void fn_1_134EC(M751_BODY *body, HuVecF *point)
{
    M751_BodyWeigh(body, point);
}

/* Ends a step: the weight at point, the water's drag, then one frame of movement. */
void fn_1_1365C(M751_BODY *body, HuVecF *point)
{
    float drag;
    HuVecF d;

    M751_BodyWeigh(body, point);
    drag = lbl_1_data_658;
    PSVECScale(&body->vel, &d, drag);
    PSVECSubtract(&body->force, &d, &body->force);
    M751_BodyStep(body, 1.0f);
}

HuVecF fn_1_13950(M751_BODY *body)
{
    return body->pos;
}

HuVecF fn_1_1396C(M751_BODY *body)
{
    return body->prevPos;
}

/* Puts the body at pos, as where it was too. */
void fn_1_13988(M751_BODY *body, HuVecF *pos)
{
    body->prevPos.x = pos->x;
    body->prevPos.y = pos->y;
    body->prevPos.z = pos->z;
    body->pos.x = pos->x;
    body->pos.y = pos->y;
    body->pos.z = pos->z;
}

HuVecF fn_1_139E8(M751_BODY *body)
{
    return body->vel;
}

void fn_1_13A04(M751_BODY *body, HuVecF *vel)
{
    body->vel = *vel;
}

HuVecF fn_1_13A20(M751_BODY *body)
{
    return body->force;
}

void fn_1_13A3C(M751_BODY *body, HuVecF *force)
{
    body->force = *force;
}

HuVecF fn_1_13A58(M751_BODY *body)
{
    return body->angVel;
}

HuVecF fn_1_13A74(M751_BODY *body)
{
    return body->mom;
}

HuVecF fn_1_13A90(M751_BODY *body)
{
    return body->angMom;
}

void fn_1_13AAC(M751_BODY *body, HuVecF *mom)
{
    body->mom = *mom;
}

void fn_1_13AC8(M751_BODY *body, HuVecF *angMom)
{
    body->angMom = *angMom;
}

/* The race timer (lbl_1_bss_24): the lib's countdown of 30 seconds, shown at the top, and a
 * counting-up timer that shows the race time against the record best. */
M751_RACETIMER *fn_1_13AE4(M751_RACETIMER *rt, s32 best)
{
    fn_1_23774(&rt->listener, 0);
    lbl_1_bss_24 = &rt->timer ? rt : NULL;
    rt->listener.vtbl = lbl_1_data_6B8;
    fn_1_2DB88(&rt->timer, 0);
    rt->best = best;
    fn_1_13C34(rt);
    fn_1_2DC74(&rt->timer, fn_1_71C0(30), 0, 0);
    fn_1_2DD2C(&rt->timer, 2, 1);
    rt->on = FALSE;
    return rt;
}

/* Delete the race timer. */
M751_RACETIMER *fn_1_13BA0(M751_RACETIMER *rt, s16 del)
{
    if (rt) {
        rt->listener.vtbl = lbl_1_data_6B8;
        MgTimerKill(rt->record);
        fn_1_2DC20(&rt->timer, -1);
        if (&rt->timer) {
            lbl_1_bss_24 = NULL;
        }
        fn_1_23850(&rt->listener, 0);
        if (del > 0) {
            fn_1_19C9C(rt);
        }
    }
    return rt;
}

/* Makes the counting-up timer that shows the record. */
void fn_1_13C34(M751_RACETIMER *rt)
{
    rt->record = MgTimerCreate(1);
    MgTimerParamSet(rt->record, 0, 18000, rt->best);
    MgTimerRecordDispOn(rt->record);
}

/* Starts the countdown. */
void fn_1_13C84(M751_RACETIMER *rt)
{
    if (rt->on != TRUE) {
        fn_1_2DE1C(&rt->timer, 1);
        rt->on = TRUE;
    }
}

/* Stops the countdown. */
void fn_1_13CCC(M751_RACETIMER *rt)
{
    if (rt->on) {
        fn_1_2DED0(&rt->timer);
    }
}

/* Starts the race time. */
void fn_1_13D08(M751_RACETIMER *rt)
{
    MgTimerModeOnSet(rt->record, 0);
}

/* Stops the race time. */
void fn_1_13D3C(M751_RACETIMER *rt)
{
    MgTimerModeOffSet(rt->record);
}

/* Freezes the race time's display. */
void fn_1_13D6C(M751_RACETIMER *rt)
{
    if (rt->record->stopF == 0) {
        rt->record->stopF = 1;
        rt->record->mode = 1;
    }
}

/* Has the countdown run out? */
u8 fn_1_13D98(M751_RACETIMER *rt)
{
    u8 done = FALSE;
    if (rt->on == TRUE && fn_1_2DF68(&rt->timer)) {
        done = TRUE;
    }
    return done;
}

/* The race time. */
s32 fn_1_13DF4(M751_RACETIMER *rt)
{
    return MgTimerValueGet(rt->record);
}

/* Shows a new record. */
void fn_1_13E24(M751_RACETIMER *rt, s32 time)
{
    MgTimerRecordSet(rt->record, time);
}

/* Binds a member function to an object and registers it for an event key (fn_1_1470C). */
static inline void M751_Bind8(M751_EVDISPATCH *disp, M751_PTMF ptmf, void *obj, s32 key)
{
    M751_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_1470C(disp, &bound, key);
}

static const HuVecF lbl_1_rodata_A18[3] = { { 0.0f, 240.0f, 0.0f }, { -8.0f, 360.0f, 0.0f }, { 8.0f, 360.0f, 0.0f } };
static const u32 lbl_1_rodata_A3C[3] = { 0x81001C, 0x81001D, 0x81001E };

/* The progress display (lbl_1_bss_20): a course bar at the right edge with a marker for each
 * team that moves down it as the team goes down the river. It grows in three seconds after
 * event 0 and hides at the finish (event 4). */
M751_PROGRESS *fn_1_13E5C(M751_PROGRESS *prog)
{
    HuVecF pos[3];
    u32 dataNum[3];
    s32 i;

    fn_1_23774(&prog->listener, 0);
    lbl_1_bss_20 = &prog->pos[0] ? prog : NULL;
    prog->listener.vtbl = lbl_1_data_6A8;
    prog->time = 0.0f;
    fn_1_22AA4(&prog->disp, 0);
    M751_Bind8(&prog->disp, lbl_1_data_660, prog, 0);
    M751_Bind8(&prog->disp, lbl_1_data_66C, prog, 4);
    prog->scale = 0.0f;
    prog->unk44 = 0.0f;
    prog->unk48 = 0.0f;
    memcpy(pos, lbl_1_rodata_A18, sizeof(pos));
    memcpy(dataNum, lbl_1_rodata_A3C, sizeof(dataNum));
    prog->grpId = HuSprGrpCreate(3);
    HuSprGrpPosSet(prog->grpId, 288.0f, 0.0f);
    for (i = 0; i < 3; i++) {
        prog->anims[i] = HuSprAnimRead(HuDataSelHeapReadNum(dataNum[i], HU_MEMNUM_OVL, HEAP_MODEL));
        HuSprGrpMemberSet(prog->grpId, i, HuSprCreate(prog->anims[i], 200 - i, 0));
        prog->pos[i].x = pos[i].x;
        prog->pos[i].y = pos[i].y;
        prog->pos[i].z = 0.0f;
    }
    for (i = 0; i < 3; i++) {
        HuSprAttrSet(prog->grpId, i, HUSPR_ATTR_DISPOFF);
        HuSprPosSet(prog->grpId, i, prog->pos[i].x, prog->pos[i].y);
        HuSprScaleSet(prog->grpId, i, prog->scale, 1.0f);
    }
    M751_SETSTATE(prog, lbl_1_data_678);
    return prog;
}

/* Delete the progress display. */
M751_PROGRESS *fn_1_1425C(M751_PROGRESS *prog, s16 del)
{
    if (prog) {
        prog->listener.vtbl = lbl_1_data_6A8;
        fn_1_22B38(&prog->disp, -1);
        if (&prog->pos[0]) {
            lbl_1_bss_20 = NULL;
        }
        fn_1_23850(&prog->listener, 0);
        if (del > 0) {
            fn_1_19C9C(prog);
        }
    }
    return prog;
}

/* The progress display's update: run its state. */
void fn_1_142E8(M751_PROGRESS *prog)
{
    if (fn_1_19A54(&prog->state)) {
        M751_CALLPTMF1(prog->state, prog);
    }
}

void fn_1_14330(M751_PROGRESS *prog)
{
}

/* Progress state: three seconds on, widen the bar and markers into view. */
void fn_1_14334(M751_PROGRESS *prog)
{
    s32 i;

    prog->time += 1.0 / 60.0;
    if (prog->time >= 3.0f) {
        prog->scale += 0.05f;
        if (prog->scale > 1.0f) {
            prog->scale = 1.0f;
            M751_SETSTATE(prog, lbl_1_data_684);
        }
        for (i = 0; i < 3; i++) {
            HuSprScaleSet(prog->grpId, i, prog->scale, 1.0f);
        }
    }
}

/* Event 0: show the display, squeezed flat to grow in. */
void fn_1_14444(M751_PROGRESS *prog, M751_EVMSG *msg)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        HuSprAttrReset(prog->grpId, i, HUSPR_ATTR_DISPOFF);
        HuSprScaleSet(prog->grpId, i, 0.0f, 1.0f);
    }
    M751_SETSTATE(prog, lbl_1_data_690);
}

/* Event 4 (the finish shot): hide the display. */
void fn_1_144FC(M751_PROGRESS *prog, M751_EVMSG *msg)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        HuSprAttrSet(prog->grpId, i, HUSPR_ATTR_DISPOFF);
    }
    M751_SETSTATE(prog, lbl_1_data_69C);
}

/* Moves team no's marker down the bar by how far down the course (to z -20000) pos is. */
void fn_1_1458C(M751_PROGRESS *prog, s32 no, HuVecF *pos)
{
    s32 i = no + 1;
    float t = pos->z / -20000.0;
    prog->pos[i].y = 360.0f + -240.0f * t;
    HuSprPosSet(prog->grpId, i, prog->pos[i].x, prog->pos[i].y);
}

/* Delete the race timer's base (clears lbl_1_bss_24). */
M751_RACETIMER *fn_1_14650(M751_RACETIMER *rt, s16 del)
{
    if (rt) {
        lbl_1_bss_24 = NULL;
        if (del > 0) {
            fn_1_19C9C(rt);
        }
    }
    return rt;
}

/* Delete the progress display's base (clears lbl_1_bss_20). */
M751_PROGRESS *fn_1_146AC(M751_PROGRESS *prog, s16 del)
{
    if (prog) {
        lbl_1_bss_20 = NULL;
        if (del > 0) {
            fn_1_19C9C(prog);
        }
    }
    return prog;
}

void fn_1_14708(M751_RACETIMER *rt)
{
}

void fn_1_1470C(M751_EVDISPATCH *disp, M751_BOUND *bound, s32 key)
{
    M751_PTMFHANDLER *handler = fn_1_19B9C(sizeof(M751_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_94;
        handler->vtbl = lbl_1_data_6C8;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_22C78(disp, (M751_EVHANDLER *)handler, key);
}

M751_PTMFHANDLER *fn_1_147BC(M751_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_6C8;
        if (handler) {
            handler->vtbl = lbl_1_data_94;
        }
        if (del > 0) {
            fn_1_19C9C(handler);
        }
    }
    return handler;
}

void fn_1_14828(M751_PTMFHANDLER *handler, M751_EVMSG *msg)
{
    M751_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* The players in order of their groups (fn_1_14874, inlined). */
static inline void M751_GroupOrder(s32 *order, s32 num)
{
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < num; i++) {
        order[i] = i | (GwPlayerConf[i].grpNo << 16);
    }
    fn_1_14C78(order, order + num);
    for (j = 0; j < num; j++) {
        order[j] &= 7;
    }
    for (k = 0; k < num; k++) { }
}

void fn_1_14874(s32 *order, s32 num)
{
    M751_GroupOrder(order, num);
}

void fn_1_14928(s32 *out)
{
    s32 order[4];
    s32 i;

    M751_GroupOrder(order, 4);
    for (i = 0; i < 2; i++) {
        out[i] = order[i];
    }
}

void fn_1_14A04(s32 *out)
{
    s32 order[4];
    s32 i;

    M751_GroupOrder(order, 4);
    for (i = 0; i < 2; i++) {
        out[i] = order[i];
    }
}

void fn_1_14AE0(s32 *out)
{
    s32 order[4];
    s32 i;

    M751_GroupOrder(order, 4);
    for (i = 0; i < 2; i++) {
        out[i] = order[i];
    }
}

void fn_1_14BBC(s32 *order)
{
    M751_GroupOrder(order, 8);
}

void fn_1_14C78(s32 *first, s32 *last)
{
    s32 num;
    s32 *a;
    s32 *b;
    s32 *c;
    s32 *mid;
    s32 tmp;
    M751_PIVOT pred;

    for (;;) {
        num = last - first;
        if (num <= 1) {
            return;
        }
        if (num <= 20) {
            fn_1_156E0(first, last);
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
        fn_1_14EDC(a, b, c);
        pred.pivot = c;
        mid = fn_1_14FCC(first, c, &pred);
        if (mid == first) {
            tmp = *mid;
            *mid = *c;
            *c = tmp;
            mid++;
            pred.pivot = first;
            first = fn_1_152F8(mid, last, &pred);
            continue;
        }
        if (mid - first < last - mid) {
            fn_1_14C78(first, mid);
            first = mid;
        }
        else {
            fn_1_14C78(mid, last);
            last = mid;
        }
    }
}

void fn_1_14EDC(s32 *a, s32 *b, s32 *c)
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

s32 *fn_1_14FCC(s32 *first, s32 *last, M751_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M751_LESS(*first, pred);
    last--;
    outLast = !M751_LESS(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M751_LESS(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M751_LESS(*first, pred)) {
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
        while (M751_LESS(*i, pred)) {
            i++;
        }
        while (!M751_LESS(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

s32 *fn_1_152F8(s32 *first, s32 *last, M751_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M751_NOTGREATER(*first, pred);
    last--;
    outLast = !M751_NOTGREATER(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M751_NOTGREATER(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M751_NOTGREATER(*first, pred)) {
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
        while (M751_NOTGREATER(*i, pred)) {
            i++;
        }
        while (!M751_NOTGREATER(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

void fn_1_156E0(s32 *first, s32 *last)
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
    fn_1_71C8,
    fn_1_AFB0,
    fn_1_113DC,
};
/* ==== Data ==== */

M751_PTMF lbl_1_data_0 = { 0, -1, fn_1_B9C };
M751_PTMF lbl_1_data_C = { 0, -1, fn_1_C40 };
M751_PTMF lbl_1_data_18 = { 0, -1, fn_1_714 };
M751_PTMF lbl_1_data_24 = { 0, -1, fn_1_7BC };
M751_PTMF lbl_1_data_30[2];
void *lbl_1_data_48[5] = { NULL, NULL, fn_1_5A4, fn_1_6C4, fn_1_D3C };
void *lbl_1_data_5C[5] = { NULL, NULL, fn_1_D40, fn_1_144, fn_1_D3C };
void *lbl_1_data_70[5] = { NULL, NULL, fn_1_CE4, NULL, fn_1_D3C };
void *lbl_1_data_84[4] = { NULL, NULL, fn_1_EB4, fn_1_F20 };
void *lbl_1_data_94[5] = { NULL, NULL, fn_1_E5C, NULL, NULL };
void *lbl_1_data_A8[4] = { NULL, NULL, fn_1_4B4C, fn_1_4C28 };
void *lbl_1_data_B8[4] = { NULL, NULL, fn_1_3918, fn_1_39A0 };
void *lbl_1_data_C8[4] = { NULL, NULL, fn_1_3104, fn_1_321C };
void *lbl_1_data_D8[4] = { NULL, NULL, fn_1_260C, fn_1_2684 };
void *lbl_1_data_E8[9] = { NULL, NULL, fn_1_FF0, fn_1_1094, NULL, NULL, fn_1_50BC, fn_1_50B4, fn_1_1098 };
void *lbl_1_data_10C[9] = { NULL, NULL, fn_1_502C, NULL, NULL, NULL, fn_1_50AC, NULL, NULL };
void *lbl_1_data_130[4] = { NULL, NULL, fn_1_56D0, fn_1_5F98 };
char lbl_1_data_140[] = "vector::insert length error\n";
char lbl_1_data_15D[] = "Memory allocation failure";
void *lbl_1_data_178[12] = { NULL, NULL, fn_1_6694, fn_1_679C, fn_1_6824, fn_1_70B4, NULL, NULL, fn_1_7260, fn_1_7258, fn_1_685C, NULL };
M751_PTMF lbl_1_data_1A8 = { 0, -1, fn_1_7B14 };
M751_PTMF lbl_1_data_1B4 = { 0, -1, fn_1_7BA4 };
M751_PTMF lbl_1_data_1C0 = { 0, -1, fn_1_7C24 };
M751_PTMF lbl_1_data_1CC = { 0, -1, fn_1_7DE0 };
M751_PTMF lbl_1_data_1D8 = { 0, -1, fn_1_787C };
char lbl_1_data_1E4[] = "itemhook_R";
M751_PTMF lbl_1_data_1F0 = { 0, -1, fn_1_7988 };
M751_PTMF lbl_1_data_1FC = { 0, -1, fn_1_7878 };
M751_PTMF lbl_1_data_208 = { 0, -1, fn_1_7878 };
M751_PTMF lbl_1_data_214 = { 0, -1, fn_1_7A24 };
M751_PTMF lbl_1_data_220 = { 0, -1, fn_1_7878 };
M751_PTMF lbl_1_data_22C = { 0, -1, fn_1_7878 };
void *lbl_1_data_238[4] = { NULL, NULL, fn_1_7790, fn_1_7830 };
void *lbl_1_data_248[4] = { NULL, NULL, fn_1_7FAC, fn_1_8018 };
u8 lbl_1_data_258 = FALSE;
M751_PTMF lbl_1_data_25C = { 0, -1, fn_1_9970 };
M751_PTMF lbl_1_data_268 = { 0, -1, fn_1_9A28 };
M751_PTMF lbl_1_data_274 = { 0, -1, fn_1_9C24 };
M751_PTMF lbl_1_data_280 = { 0, -1, fn_1_942C };
M751_PTMF lbl_1_data_28C = { 0, -1, fn_1_942C };
M751_PTMF lbl_1_data_298 = { 0, -1, fn_1_9428 };
M751_PTMF lbl_1_data_2A4 = { 0, -1, fn_1_9428 };
void *lbl_1_data_2B0[4] = { NULL, NULL, fn_1_934C, fn_1_93C8 };
void *lbl_1_data_2C0[4] = { NULL, NULL, fn_1_8BC4, fn_1_8CA0 };
char lbl_1_data_2D0[] = "vector::at index out of range";
char lbl_1_data_2EE[] = "vector::insert length error\n";
char lbl_1_data_30B[] = "Memory allocation failure";
void *lbl_1_data_328[4] = { NULL, NULL, fn_1_A6A8, fn_1_AF04 };
M751_PTMF lbl_1_data_338 = { 0, -1, fn_1_BBF0 };
M751_PTMF lbl_1_data_344 = { 0, -1, fn_1_BC34 };
M751_PTMF lbl_1_data_350 = { 0, -1, fn_1_BC78 };
M751_PTMF lbl_1_data_35C = { 0, -1, fn_1_BB98 };
M751_PTMF lbl_1_data_368 = { 0, -1, fn_1_BB98 };
M751_PTMF lbl_1_data_374 = { 0, -1, fn_1_B7DC };
M751_PTMF lbl_1_data_380 = { 0, -1, fn_1_BB98 };
M751_PTMF lbl_1_data_38C = { 0, -1, fn_1_B7D8 };
void *lbl_1_data_398[4] = { NULL, NULL, fn_1_C000, fn_1_B740 };
void *lbl_1_data_3A8[4] = { NULL, NULL, fn_1_C194, fn_1_C200 };
s8 lbl_1_data_3B8 = 0;
M751_PTMF lbl_1_data_3BC = { 0, -1, fn_1_D928 };
M751_PTMF lbl_1_data_3C8 = { 0, -1, fn_1_DAD0 };
M751_PTMF lbl_1_data_3D4 = { 0, -1, fn_1_D9A0 };
M751_PTMF lbl_1_data_3E0 = { 0, -1, fn_1_DA44 };
M751_PTMF lbl_1_data_3EC = { 0, -1, fn_1_DAD0 };
void *lbl_1_data_3F8[4] = { NULL, NULL, fn_1_D84C, fn_1_D8E0 };
void *lbl_1_data_408[4] = { NULL, NULL, fn_1_CFC8, fn_1_D16C };
void *lbl_1_data_418[4] = { NULL, NULL, fn_1_C9FC, fn_1_CAE4 };
void *lbl_1_data_428[9] = { NULL, NULL, fn_1_C4E4, fn_1_C640, NULL, NULL, fn_1_DE1C, fn_1_DE14, fn_1_C644 };
char lbl_1_data_44C[] = "vector length error\n";
char lbl_1_data_461[] = "Memory allocation failure";
char lbl_1_data_47B[] = "vector::insert length error\n";
void *lbl_1_data_498[4] = { NULL, NULL, fn_1_DC50, fn_1_DDC8 };
M751_PTMF lbl_1_data_4A8 = { 0, -1, fn_1_10754 };
M751_PTMF lbl_1_data_4B4 = { 0, -1, fn_1_108EC };
M751_PTMF lbl_1_data_4C0 = { 0, -1, fn_1_10A38 };
M751_PTMF lbl_1_data_4CC = { 0, -1, fn_1_10B84 };
M751_PTMF lbl_1_data_4D8 = { 0, -1, fn_1_10FFC };
s32 lbl_1_data_4E4[2] = { 0x683, 0x684 };
char lbl_1_data_4EC[] = "pera_l";
char lbl_1_data_4F3[] = "pera_r";
char *lbl_1_data_4FC[] = { lbl_1_data_4EC, lbl_1_data_4F3 };
M751_PTMF lbl_1_data_504 = { 0, -1, fn_1_FDBC };
M751_PTMF lbl_1_data_510 = { 0, -1, fn_1_FDC8 };
M751_PTMF lbl_1_data_51C = { 0, -1, fn_1_1007C };
M751_PTMF lbl_1_data_528 = { 0, -1, fn_1_10128 };
M751_PTMF lbl_1_data_534 = { 0, -1, fn_1_1035C };
M751_PTMF lbl_1_data_540 = { 0, -1, fn_1_104B0 };
M751_PTMF lbl_1_data_54C[6];
char *lbl_1_data_594[] = { lbl_1_data_4EC, lbl_1_data_4F3 };
void *lbl_1_data_59C[4] = { NULL, NULL, fn_1_E988, fn_1_F9FC };
void *lbl_1_data_5AC[3] = { NULL, NULL, fn_1_111A0 };
void *lbl_1_data_5B8[4] = { NULL, NULL, fn_1_11324, fn_1_11390 };
M751_PTMF lbl_1_data_5C8 = { 0, -1, fn_1_12438 };
M751_PTMF lbl_1_data_5D4 = { 0, -1, fn_1_1247C };
M751_PTMF lbl_1_data_5E0 = { 0, -1, fn_1_124D0 };
M751_PTMF lbl_1_data_5EC = { 0, -1, fn_1_11C7C };
M751_PTMF lbl_1_data_5F8 = { 0, -1, fn_1_121C4 };
M751_PTMF lbl_1_data_604 = { 0, -1, fn_1_11F54 };
M751_PTMF lbl_1_data_610 = { 0, -1, fn_1_11C80 };
M751_PTMF lbl_1_data_61C = { 0, -1, fn_1_11F54 };
M751_PTMF lbl_1_data_628 = { 0, -1, fn_1_12348 };
void *lbl_1_data_634[4] = { NULL, NULL, fn_1_11AD4, fn_1_11B50 };
void *lbl_1_data_644[5] = { NULL, NULL, fn_1_126D4, fn_1_12740, NULL };
float lbl_1_data_658 = 0.06f;
float lbl_1_data_65C = 0.27240694f;
M751_PTMF lbl_1_data_660 = { 0, -1, fn_1_14444 };
M751_PTMF lbl_1_data_66C = { 0, -1, fn_1_144FC };
M751_PTMF lbl_1_data_678 = { 0, -1, fn_1_14330 };
M751_PTMF lbl_1_data_684 = { 0, -1, fn_1_14330 };
M751_PTMF lbl_1_data_690 = { 0, -1, fn_1_14334 };
M751_PTMF lbl_1_data_69C = { 0, -1, fn_1_14330 };
void *lbl_1_data_6A8[4] = { NULL, NULL, fn_1_1425C, fn_1_142E8 };
void *lbl_1_data_6B8[4] = { NULL, NULL, fn_1_13BA0, fn_1_14708 };
void *lbl_1_data_6C8[4] = { NULL, NULL, fn_1_147BC, fn_1_14828 };

s8 lbl_1_bss_0;
M751_COURSE *lbl_1_bss_4;
M751_TEAMS *lbl_1_bss_8;
M751_TEXHOLD *lbl_1_bss_C;
M751_SPLITCAM *lbl_1_bss_18;
struct M751_PROGRESS_s *lbl_1_bss_20;
M751_RACETIMER *lbl_1_bss_24;
M751_CROWD *lbl_1_bss_28;
s32 lbl_1_bss_30;
s32 lbl_1_bss_34;
s32 lbl_1_bss_38;
s32 lbl_1_bss_48;
s32 lbl_1_bss_4C;
s32 lbl_1_bss_50;
float lbl_1_bss_58;
s8 lbl_1_bss_5C;
s32 lbl_1_bss_60;
s32 lbl_1_bss_64;
s32 lbl_1_bss_68;
s8 lbl_1_bss_6C;
s32 lbl_1_bss_70;
s8 lbl_1_bss_74;
