#include "REL/m761DLL.h"
#include "REL/m761DLL_vec.h"
#include "game/mg/score.h"
#include "game/mic.h"
#include "game/mg/colman.h"
void fn_800821B0(void);

/* m761: an engine REL (see lib.c). The game code below is the minigame itself. */


void __construct_array(void *block, void *ctor, void *dtor, u32 size, u32 num);
void __destroy_arr(void *block, void *dtor, u32 size, u32 num);

static inline void *M761_VecData(M761_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M761_VecFree(M761_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_193B0(data);
}

static inline void M761_VecInit(M761_VECTOR *vec)
{
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
}

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M761_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M761_PTMF;

#define M761_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M761_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))
#define M761_SETSTATE(obj, lbl)      \
    {                                \
        M761_PTMF next = lbl;        \
        (obj)->state = next;         \
    }
/* Virtual deleting destructor of a listener (vtable at 0x8). */
#define M761_VDEL(obj, del) ((void *(*)(void *, s16))((M761_LISTENER *)(obj))->vtbl[2])((obj), (del))
/* An absolute value written as a macro: its argument is evaluated again for the result. */
#define M761_ABS(x) ((x) < 0 ? -(x) : (x))

/* A handler that calls a member function on an object (registered with an event dispatcher). */
typedef struct M761_PTMFHANDLER_s {
    void **vtbl; /* 0x00 */
    M761_PTMF ptmf; /* 0x04 */
    void *obj; /* 0x10 */
} M761_PTMFHANDLER;

typedef struct M761_BOUND_s {
    M761_PTMF ptmf;
    void *obj;
} M761_BOUND;

/* ---- The game (game.c) ---- */
/* MSL's fpclassify for a float: 1 NaN, 2 infinite, 3 zero, 4 normal, 5 subnormal. */
static inline int M761_FpClass(float x)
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
#define M761_ISNAN(x) (M761_FpClass(x) == 1)
#define M761_ISINF(x) (M761_FpClass(x) == 2)

/* m761 game types */

/* The stick and buttons a controller reads each frame. */
typedef struct M761_INPUT_s {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float mag; /* 0x08 */
    u32 btn; /* 0x0C: pressed this frame */
    u32 btnHeld; /* 0x10 */
} M761_INPUT;

typedef struct M761_GPLAYER_s M761_GPLAYER;
typedef struct M761_FIELD_s M761_FIELD;

/* A controller: fills its input each frame (vtbl[3]). */
typedef struct M761_CTRL_s {
    void **vtbl; /* 0x00 */
    M761_INPUT input; /* 0x04 */
    u32 pad18[2]; /* 0x18 */
    M761_GPLAYER *player; /* 0x20 */
} M761_CTRL;

/* A pad controller. */
typedef struct M761_PADCTRL_s {
    M761_CTRL base; /* 0x00 */
    s32 padNo; /* 0x24 */
} M761_PADCTRL;

/* A computer controller. */
typedef struct M761_COMCTRL_s {
    M761_CTRL base; /* 0x00 */
    s32 level; /* 0x24 */
    HuVecF goal; /* 0x28 */
    float time; /* 0x34 */
    u8 chase; /* 0x38 */
    M761_PTMF state; /* 0x3C */
    s32 mode; /* 0x48 */
    M761_EVDISPATCH disp; /* 0x4C */
} M761_COMCTRL;

/* A player (file 3): its character, controller and state. Filled in as file 3 is written. */
/* The collision map's parameters for one actor, as Mario Party 7 lays them out. */
typedef struct M761_COLPARAM_s {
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
} M761_COLPARAM;

/* A collision map actor, as far as this game reads it. */
typedef struct M761_COLBODY_s {
    M761_COLPARAM param; /* 0x00 */
    u32 groundAttr; /* 0x30: the kind of polygon under the actor */
    u8 pad34[0x50 - 0x34]; /* 0x34 */
    s16 pointNum; /* 0x50 */
    struct {
        HuVecF ofs;
        HuVecF normal;
        u8 pad18[0x10];
    } point[5]; /* 0x54 */
} M761_COLBODY;

struct M761_GPLAYER_s {
    M761_LISTENER listener; /* 0x00 */
    M761_PLAYER base; /* 0x10 */
    s16 charNo; /* 0x28 */
    s32 playerNo; /* 0x2C */
    s32 no; /* 0x30: the team */
    M761_CTRL *ctrl; /* 0x34 */
    HuVecF pos; /* 0x38 */
    HuVecF rot; /* 0x44 */
    HuVecF vel; /* 0x50 */
    u8 unk5C; /* 0x5C: the finish state */
    HuVecF normal; /* 0x60: the ground normal */
    s32 unk6C; /* 0x6C */
    u8 com; /* 0x70 */
    u8 done; /* 0x71 */
    u8 unk72; /* 0x72 */
    float unk74; /* 0x74 */
    s32 unk78; /* 0x78 */
    float unk7C; /* 0x7C */
    HuVecF unk80; /* 0x80 */
    float unk8C; /* 0x8C */
    M761_COLPARAM col; /* 0x90 */
    s32 unkC0; /* 0xC0 */
    u8 slow; /* 0xC4 */
    u32 unkC8; /* 0xC8 */
    struct M761_SPRAY_s *spray; /* 0xCC */
    struct M761_RIPPLE_s *ripples[6]; /* 0xD0 */
    struct M761_MARKER_s *shadow; /* 0xE8 */
    s32 rippleNo; /* 0xEC */
    float rippleTime; /* 0xF0 */
    struct M761_SPLASH_s *splash; /* 0xF4 */
    M761_EVDISPATCH disp; /* 0xF8: channel 0 events */
    M761_EVDISPATCH disp1; /* 0x100: channel 1 events */
    M761_PTMF state; /* 0x108 */
    s32 mode; /* 0x114 */
    u32 motion; /* 0x118 */
};

/* The texture holder (lbl_1_bss_10): sprite animations and models loaded for the game. */
typedef struct M761_TEXHOLD_s {
    M761_EVRECV recv; /* 0x00 */
    M761_VECTOR anims; /* 0x04: ANIMDATA * */
    M761_VECTOR models; /* 0x10 */
    M761_VECTOR unk1C; /* 0x1C */
    M761_VECTOR unk28; /* 0x28 */
} M761_TEXHOLD;

/* A spray of drops thrown up from a point (a particle model). */
typedef struct M761_SPRAY_s {
    s16 id; /* 0x00 */
    ANIMDATA *anim; /* 0x04 */
    HU3D_PARTICLE *particle; /* 0x08 */
    HuVecF pos; /* 0x0C */
    u8 active; /* 0x18 */
    u8 stop; /* 0x19 */
    float power; /* 0x1C */
} M761_SPRAY;

/* A splash of drops thrown out from a point and falling back (a particle model). */
typedef struct M761_SPLASH_s {
    s16 id; /* 0x00 */
    ANIMDATA *anim; /* 0x04 */
    HU3D_PARTICLE *particle; /* 0x08 */
    HuVecF pos; /* 0x0C */
    u8 active; /* 0x18 */
    float scale; /* 0x1C */
} M761_SPLASH;

/* A fountain of drops on the stage (event id 6). */
typedef struct M761_FOUNTAIN_s {
    M761_LISTENER listener; /* 0x00 */
    s16 id; /* 0x10 */
    ANIMDATA *anim; /* 0x14 */
    HU3D_PARTICLE *particle; /* 0x18 */
    HuVecF pos; /* 0x1C */
    HuVecF rot; /* 0x28 */
    HuVecF size; /* 0x34 */
    u8 active; /* 0x40 */
    u8 stop; /* 0x41 */
    s32 kind; /* 0x44 */
} M761_FOUNTAIN;

/* A ring of water spreading from a point, drawn by a model hook. */
typedef struct M761_RIPPLE_s {
    M761_LISTENER listener; /* 0x00 */
    M761_MODEL model; /* 0x10 */
    ANIMDATA *anim; /* 0x14 */
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    u8 active; /* 0x30 */
    float time; /* 0x34 */
    float alpha; /* 0x38 */
    u8 enabled; /* 0x3C */
} M761_RIPPLE;

/* A wake: a ring of water of a set size behind a moving player, drawn by a model hook. */
typedef struct M761_WAKE_s {
    M761_LISTENER listener; /* 0x00 */
    M761_MODEL model; /* 0x10 */
    ANIMDATA *anim; /* 0x14 */
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    float size; /* 0x30 */
    u8 active; /* 0x34 */
    float time; /* 0x38 */
    float alpha; /* 0x3C */
    u8 enabled; /* 0x40 */
} M761_WAKE;

/* Three rings of water spreading out in turn from a fixed point, drawn by a model hook. */
typedef struct M761_RINGS_s {
    M761_LISTENER listener; /* 0x00 */
    M761_MODEL model; /* 0x10 */
    ANIMDATA *anim; /* 0x14 */
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
    s32 kind; /* 0x3C */
    float phase[3]; /* 0x40 */
} M761_RINGS;

/* A spout of drops rising from a point and falling back (a particle model). */
typedef struct M761_SPOUT_s {
    s16 id; /* 0x00 */
    ANIMDATA *anim; /* 0x04 */
    HU3D_PARTICLE *particle; /* 0x08 */
    HuVecF pos; /* 0x0C */
    HuVecF drift; /* 0x18 */
    u8 active; /* 0x24 */
    u8 stop; /* 0x25 */
} M761_SPOUT;

/* A flat textured mark on the ground (a shadow), drawn by a model hook. */
typedef struct M761_MARKER_s {
    M761_LISTENER listener; /* 0x00 */
    M761_MODEL model; /* 0x10 */
    ANIMDATA *anim; /* 0x14 */
    HuVecF pos; /* 0x18 */
    float size; /* 0x24 */
    float alpha; /* 0x28 */
} M761_MARKER;

/* A listener that draws through a hook model. */
typedef struct M761_HOOKBASE_s {
    M761_LISTENER listener; /* 0x00 */
    M761_HOOKOBJ hook; /* 0x10 */
} M761_HOOKBASE;

/* The game's world: the event queue, the object manager and the texture holder. */
typedef struct M761_WORLD_s {
    u32 events; /* 0x00 */
    M761_GOBJMAN man; /* 0x04 */
    M761_TEXHOLD hold; /* 0x34 */
} M761_WORLD;

/* The game. */
typedef struct M761_GAME_s {
    M761_MGCORE core; /* 0x000 */
    M761_THREAD thread; /* 0x030 */
    M761_WORLD *world; /* 0x368 */
    s32 winner; /* 0x36C: the winning team, or -1 for a draw */
    M761_TIMER timer; /* 0x370 */
    u32 pad374; /* 0x374 */
} M761_GAME;

/* A camera that eases toward a position and a target. */
typedef struct M761_EASECAM_s {
    M761_CAMERA cam; /* 0x00 */
    HuVecF pos; /* 0x24 */
    HuVecF target; /* 0x30 */
} M761_EASECAM;

/* The stage camera (lbl_1_bss_18): flies in at the start and turns to the front at the result. */
typedef struct M761_STAGECAM_s {
    M761_LISTENER listener; /* 0x00 */
    M761_EASECAM view; /* 0x10 */
    s32 step; /* 0x4C */
    float time; /* 0x50 */
    u8 opened; /* 0x54: the opening shot is over */
    M761_EVDISPATCH disp; /* 0x58 */
    M761_PTMF state; /* 0x60 */
} M761_STAGECAM;

/* The host by the pool: watches the players, then reacts to the result. */
typedef struct M761_HOST_s {
    M761_LISTENER listener; /* 0x00 */
    M761_MOTMODEL model; /* 0x10 */
    HuVecF pos; /* 0x20 */
    HuVecF rot; /* 0x2C */
    u32 motion; /* 0x38 */
    float time; /* 0x3C */
    float wait; /* 0x40 */
    M761_MARKER *shadow; /* 0x44 */
    u8 fixed; /* 0x48: stop turning toward the players */
    M761_EVDISPATCH disp; /* 0x4C */
    M761_PTMF state; /* 0x54 */
} M761_HOST;

/* The team list (lbl_1_bss_C): one player for each team. */
typedef struct M761_TEAMS_s {
    M761_GPLAYER *player[2]; /* 0x00 */
} M761_TEAMS;

/* The crowd: a fan at each point of the crowd point model, sharing one model. */
typedef struct M761_CROWD_s {
    M761_LISTENER listener; /* 0x00 */
    M761_MODEL *model; /* 0x10 */
    M761_VECTOR pos; /* 0x14: HuVecF */
    M761_VECTOR rot; /* 0x20: HuVecF */
} M761_CROWD;

/* A fan in the crowd: watches its team's player, then cheers at the result. */
typedef struct M761_FAN_s {
    M761_LISTENER listener; /* 0x00 */
    M761_MOTMODEL model; /* 0x10 */
    HuVecF pos; /* 0x20 */
    HuVecF rot; /* 0x2C */
    s32 no; /* 0x38: the team watched */
    u32 motion; /* 0x3C */
    u32 pad40; /* 0x40 */
    M761_MARKER *shadow; /* 0x44 */
    float wait; /* 0x48 */
    float time; /* 0x4C */
    u8 fixed; /* 0x50: stop turning toward the player */
    M761_EVDISPATCH disp; /* 0x54 */
    M761_PTMF state; /* 0x5C */
} M761_FAN;

/* A screen copy: copies the frame to a texture for the water to show (not made in this game). */
typedef struct M761_SCRCOPY_s {
    M761_LISTENER listener; /* 0x00 */
    M761_HOOKOBJ hook; /* 0x10 */
    GXTexObj tex; /* 0x18 */
    M761_VECTOR buf; /* 0x38: vector<u8> */
    s32 unk44; /* 0x44 */
} M761_SCRCOPY;

/* The course (lbl_1_bss_4): its collision map and the path the water flows along. */
typedef struct M761_COURSE_s {
    M761_LISTENER listener; /* 0x00 */
    M761_MODEL model; /* 0x10 */
    M761_VECTOR points; /* 0x14: HuVecF */
    M761_VECTOR flow; /* 0x20: HuVecF, one for each stretch between two points */
    u8 pad2C[0x48 - 0x2C]; /* 0x2C */
    u8 unk48; /* 0x48 */
} M761_COURSE;

/* The pool's water surface: the screen copy seen through two scrolling wave maps. */
typedef struct M761_WATER_s {
    M761_LISTENER listener; /* 0x00 */
    M761_MODEL model; /* 0x10 */
    M761_SCRCOPY *copy; /* 0x14 */
    s32 no; /* 0x18 */
    float scroll; /* 0x1C */
    float scroll2; /* 0x20 */
} M761_WATER;

/* The field (lbl_1_bss_8): the 20 swimmers that come down the course toward the players. */
struct M761_FIELD_s {
    M761_LISTENER listener; /* 0x00 */
    M761_MODEL model; /* 0x10: the swimmers' shared model, hidden */
    M761_VECTOR swimmers; /* 0x14: M761_SWIMMER * */
};

/* A swimmer: waits, then comes down the course (straight, weaving, chasing its side's player,
   or jumping), and knocks out a player it touches. */
typedef struct M761_SWIMMER_s {
    M761_LISTENER listener; /* 0x00 */
    M761_MOTMODEL model; /* 0x10 */
    HuVecF pos; /* 0x20 */
    HuVecF rot; /* 0x2C */
    HuVecF rotTarget; /* 0x38 */
    HuVecF vel; /* 0x44 */
    float scale; /* 0x50 */
    u32 motion; /* 0x54 */
    float waitTime; /* 0x58 */
    float wait; /* 0x5C */
    float phase; /* 0x60 */
    M761_MARKER *shadow; /* 0x64 */
    s32 no; /* 0x68 */
    u8 active; /* 0x6C */
    s32 kind; /* 0x70: how it moves: 0 straight, 1 weaving, 2 chasing, 3 jumping */
    s32 count; /* 0x74: how many runs it has made */
    float speed; /* 0x78 */
    s32 side; /* 0x7C: the team whose player it chases */
    s32 jump; /* 0x80 */
    u8 splashed; /* 0x84 */
    u8 calm; /* 0x85: set at the result */
    float radius; /* 0x88 */
    M761_WAKE *wakes[6]; /* 0x8C */
    s32 wakeNo; /* 0xA4 */
    float wakeTime; /* 0xA8 */
    M761_SPRAY *spray; /* 0xAC */
    M761_SPLASH *splash; /* 0xB0 */
    M761_PTMF state; /* 0xB4 */
    M761_PTMF move; /* 0xC0 */
    M761_EVDISPATCH disp; /* 0xCC */
} M761_SWIMMER;

/* The pivot predicate std::sort passes to its partition. */
typedef struct M761_PIVOT_s {
    u8 op;
    s32 *pivot;
} M761_PIVOT;
/* types gathered from the twins' source games */
extern const float lbl_1_rodata_30[];
extern const float lbl_1_rodata_80[];
extern const GXColor lbl_1_rodata_10C;
extern const GXColor lbl_1_rodata_120;
extern const GXColor lbl_1_rodata_128;
extern const GXColor lbl_1_rodata_12C;
extern const s32 lbl_1_rodata_130[];
extern const HuVecF lbl_1_rodata_144;
extern const HuVecF lbl_1_rodata_150;
extern const float lbl_1_rodata_18C[];
extern const s32 lbl_1_rodata_1B8[];
extern const u32 lbl_1_rodata_1C4[];
extern const HuVecF lbl_1_rodata_21C;
extern const HuVecF lbl_1_rodata_22C[];
extern const HuVecF lbl_1_rodata_2F8[];
extern const HuVecF lbl_1_rodata_388[];
extern const HuVecF lbl_1_rodata_418[];
extern const float lbl_1_rodata_4A8[];
extern const u32 lbl_1_rodata_4B4[];
extern const s32 lbl_1_rodata_528[];
extern const s32 lbl_1_rodata_530[];
extern const float lbl_1_rodata_620[];
extern const u32 lbl_1_rodata_628[];
extern const HuVecF lbl_1_rodata_62C[];
extern const GXColor lbl_1_rodata_718;
extern const float lbl_1_rodata_71C[][3];
extern const float lbl_1_rodata_734[][3];
extern const u32 lbl_1_rodata_754[];
extern const float lbl_1_rodata_7D8[];
extern const s32 lbl_1_rodata_8E0[];
extern const u32 lbl_1_rodata_8F4[];
extern const float lbl_1_rodata_9E8[];
extern M761_PTMF lbl_1_data_0;
extern M761_PTMF lbl_1_data_C;
extern M761_PTMF lbl_1_data_18;
extern M761_PTMF lbl_1_data_24;
extern s32 lbl_1_data_30[];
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
extern void *lbl_1_data_F8[];
extern void *lbl_1_data_11C[];
extern void *lbl_1_data_140[];
extern char lbl_1_data_150[];
extern char lbl_1_data_16D[];
extern void *lbl_1_data_188[];
extern M761_PTMF lbl_1_data_1B8;
extern M761_PTMF lbl_1_data_1C4;
extern M761_PTMF lbl_1_data_1D0;
extern M761_PTMF lbl_1_data_1DC;
extern M761_PTMF lbl_1_data_1E8;
extern M761_PTMF lbl_1_data_1F4;
extern M761_PTMF lbl_1_data_200;
extern void *lbl_1_data_20C[];
extern void *lbl_1_data_21C[];
extern M761_PTMF lbl_1_data_230;
extern M761_PTMF lbl_1_data_23C;
extern M761_PTMF lbl_1_data_248;
extern M761_PTMF lbl_1_data_254;
extern M761_PTMF lbl_1_data_260;
extern M761_PTMF lbl_1_data_26C;
extern M761_PTMF lbl_1_data_278;
extern void *lbl_1_data_284[];
extern void *lbl_1_data_294[];
extern void *lbl_1_data_2DC[];
extern M761_PTMF lbl_1_data_2F0;
extern M761_PTMF lbl_1_data_2FC;
extern M761_PTMF lbl_1_data_308;
extern M761_PTMF lbl_1_data_314;
extern M761_PTMF lbl_1_data_320;
extern M761_PTMF lbl_1_data_32C;
extern M761_PTMF lbl_1_data_338;
extern M761_PTMF lbl_1_data_344;
extern void *lbl_1_data_350[];
extern void *lbl_1_data_360[];
extern s32 lbl_1_data_370[];
extern void *lbl_1_data_374[];
extern void *lbl_1_data_384[];
extern void *lbl_1_data_394[];
extern char lbl_1_data_3B8[];
extern char lbl_1_data_3CD[];
extern M761_PTMF lbl_1_data_408;
extern M761_PTMF lbl_1_data_414;
extern M761_PTMF lbl_1_data_420;
extern M761_PTMF lbl_1_data_42C;
extern M761_PTMF lbl_1_data_438;
extern M761_PTMF lbl_1_data_444;
extern M761_PTMF lbl_1_data_450;
extern M761_PTMF lbl_1_data_45C;
extern M761_PTMF lbl_1_data_468;
extern M761_PTMF lbl_1_data_474;
extern M761_PTMF lbl_1_data_480;
extern M761_PTMF lbl_1_data_48C;
extern M761_PTMF lbl_1_data_498;
extern s32 lbl_1_data_4A4[];
extern void *lbl_1_data_4F8[];
extern void *lbl_1_data_508[];
extern M761_PTMF lbl_1_data_518;
extern M761_PTMF lbl_1_data_524;
extern M761_PTMF lbl_1_data_530;
extern M761_PTMF lbl_1_data_53C;
extern M761_PTMF lbl_1_data_548;
extern M761_PTMF lbl_1_data_554;
extern M761_PTMF lbl_1_data_560;
extern s32 lbl_1_data_56C[];
extern M761_PTMF lbl_1_data_59C;
extern M761_PTMF lbl_1_data_5A8;
extern M761_PTMF lbl_1_data_5B4;
extern void *lbl_1_data_5C0[];
extern void *lbl_1_data_5D0[];
extern void *lbl_1_data_618[];
extern s8 lbl_1_bss_0;
extern M761_COURSE *lbl_1_bss_4;
extern M761_FIELD *lbl_1_bss_8;
extern M761_TEAMS *lbl_1_bss_C;
extern M761_TEXHOLD *lbl_1_bss_10;
extern M761_STAGECAM *lbl_1_bss_18;
extern M761_CROWD *lbl_1_bss_20;
extern s32 lbl_1_bss_28;
extern s32 lbl_1_bss_2C;
extern s32 lbl_1_bss_30;
extern s32 lbl_1_bss_40;
extern s32 lbl_1_bss_44;
extern s32 lbl_1_bss_48;
extern s32 lbl_1_bss_50;
extern s32 lbl_1_bss_54;
extern s32 lbl_1_bss_58;
extern s8 lbl_1_bss_5C;
extern s8 lbl_1_bss_60;
extern s32 lbl_1_bss_68;
extern s8 lbl_1_bss_6C;
void fn_1_0(M761_CTRL *ctrl);
M761_PADCTRL *fn_1_80(M761_PADCTRL *ctrl, M761_GPLAYER *player);
void fn_1_CC(M761_PADCTRL *ctrl, M761_INPUT *input);
M761_COMCTRL *fn_1_330(M761_COMCTRL *ctrl, M761_GPLAYER *player, s32 level);
M761_COMCTRL *fn_1_50C(M761_COMCTRL *ctrl, s16 del);
void fn_1_584(M761_COMCTRL *ctrl, s32 mode);
void fn_1_62C(M761_COMCTRL *ctrl, M761_INPUT *input);
void fn_1_67C(M761_COMCTRL *ctrl, M761_INPUT *input);
void fn_1_680(M761_COMCTRL *ctrl, M761_INPUT *input);
void fn_1_BCC(M761_COMCTRL *ctrl, HuVecF *pos);
void fn_1_C60(M761_COMCTRL *ctrl);
void fn_1_E10(M761_COMCTRL *ctrl);
void fn_1_107C(M761_COMCTRL *ctrl);
M761_CTRL *fn_1_1120(M761_CTRL *ctrl, s16 del);
void fn_1_1178(M761_CTRL *ctrl);
M761_PADCTRL *fn_1_117C(M761_PADCTRL *ctrl, s16 del);
void fn_1_11E8(M761_EVDISPATCH *disp, M761_BOUND *bound, s32 key);
M761_PTMFHANDLER *fn_1_1298(M761_PTMFHANDLER *handler, s16 del);
M761_PTMFHANDLER *fn_1_12F0(M761_PTMFHANDLER *handler, s16 del);
void fn_1_135C(M761_PTMFHANDLER *handler, M761_EVMSG *msg);
M761_HOOKBASE *fn_1_13A8(M761_HOOKBASE *obj);
M761_HOOKBASE *fn_1_142C(M761_HOOKBASE *obj, s16 del);
void fn_1_14D0(M761_HOOKBASE *obj);
void fn_1_14D4(M761_HOOKBASE *obj, Mtx mtx);
void fn_1_1500(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M761_SPRAY *fn_1_1544(M761_SPRAY *spray, s32 no);
M761_SPRAY *fn_1_16F8(M761_SPRAY *spray, s16 del);
void fn_1_1758(M761_SPRAY *spray, HU3D_PARTICLE_DATA *data);
void fn_1_1908(M761_SPRAY *spray, Mtx mtx);
void fn_1_1C90(M761_SPRAY *spray, HuVecF *pos, float power);
void fn_1_1D04(M761_SPRAY *spray, HuVecF *pos);
void fn_1_1F0C(M761_SPRAY *spray, float power);
void fn_1_1F14(M761_SPRAY *spray);
void fn_1_1F20(M761_SPRAY *spray, s32 camBit);
void fn_1_1F5C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M761_SPLASH *fn_1_1FA0(M761_SPLASH *splash);
M761_SPLASH *fn_1_214C(M761_SPLASH *splash, s16 del);
void fn_1_21AC(M761_SPLASH *splash, HU3D_PARTICLE_DATA *data);
void fn_1_2378(M761_SPLASH *splash, Mtx mtx);
void fn_1_2570(M761_SPLASH *splash, HuVecF *pos, float scale);
void fn_1_27CC(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M761_FOUNTAIN *fn_1_2810(M761_FOUNTAIN *obj, s32 kind, HuVecF *pos, HuVecF *size, HuVecF *rot);
M761_FOUNTAIN *fn_1_2A28(M761_FOUNTAIN *obj, s16 del);
void fn_1_2AA0(M761_FOUNTAIN *obj);
void fn_1_2AA4(M761_FOUNTAIN *obj, HU3D_PARTICLE_DATA *data);
void fn_1_2C94(M761_FOUNTAIN *obj, Mtx mtx);
void fn_1_3030(M761_FOUNTAIN *obj, HuVecF *pos);
void fn_1_3278(M761_FOUNTAIN *obj);
void fn_1_3284(M761_FOUNTAIN *obj, s32 camBit);
void fn_1_32C0(HU3D_MODEL *model, Mtx mtx);
M761_RIPPLE *fn_1_32F8(M761_RIPPLE *ripple);
M761_MODEL *fn_1_33D4(M761_MODEL *model, s16 del);
M761_RIPPLE *fn_1_3434(M761_RIPPLE *ripple, s16 del);
void fn_1_34BC(M761_RIPPLE *ripple, HuVecF *pos, HuVecF *rot);
void fn_1_352C(M761_RIPPLE *ripple, s32 camBit);
void fn_1_3564(M761_RIPPLE *ripple);
void fn_1_3570(M761_RIPPLE *ripple, float alpha);
void fn_1_3578(M761_RIPPLE *ripple);
void fn_1_35D4(M761_RIPPLE *ripple, Mtx mtx);
void fn_1_3B00(HU3D_MODEL *model, Mtx mtx);
M761_WAKE *fn_1_3B38(M761_WAKE *wake);
M761_WAKE *fn_1_3C24(M761_WAKE *wake, s16 del);
void fn_1_3CAC(M761_WAKE *wake, HuVecF *pos, HuVecF *rot, float alpha);
void fn_1_3D10(M761_WAKE *wake, s32 camBit);
void fn_1_3D48(M761_WAKE *wake, float size);
void fn_1_3D50(M761_WAKE *wake);
void fn_1_3D5C(M761_WAKE *wake, float alpha);
void fn_1_3D64(M761_WAKE *wake);
void fn_1_3DC0(M761_WAKE *wake, Mtx mtx);
void fn_1_42A0(HU3D_MODEL *model, Mtx mtx);
M761_RINGS *fn_1_42D8(M761_RINGS *rings, s32 kind, HuVecF *pos, HuVecF *rot, HuVecF *scale);
M761_RINGS *fn_1_4438(M761_RINGS *rings, s16 del);
void fn_1_44C0(M761_RINGS *rings);
void fn_1_454C(M761_RINGS *rings, Mtx mtx);
void fn_1_4A08(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M761_SPOUT *fn_1_4A4C(M761_SPOUT *spout);
M761_SPOUT *fn_1_4C20(M761_SPOUT *spout, s16 del);
void fn_1_4C80(M761_SPOUT *spout, HU3D_PARTICLE_DATA *data);
void fn_1_4E18(M761_SPOUT *spout, Mtx mtx);
void fn_1_5154(M761_SPOUT *spout, HuVecF *pos);
void fn_1_51BC(M761_SPOUT *spout, HuVecF *drift);
void fn_1_51D8(M761_SPOUT *spout, HuVecF *pos);
void fn_1_53C8(M761_SPOUT *spout);
void fn_1_53D4(M761_SPOUT *spout, s32 camBit);
void fn_1_5410(HU3D_MODEL *model, Mtx mtx);
M761_MARKER *fn_1_5448(M761_MARKER *marker, s32 camBit, float size, s32 layer);
M761_MARKER *fn_1_5568(M761_MARKER *marker, s16 del);
void fn_1_55F0(M761_MARKER *marker, HuVecF *pos);
void fn_1_560C(M761_MARKER *marker, s32 camBit);
void fn_1_5644(M761_MARKER *marker, float alpha);
void fn_1_564C(M761_MARKER *marker, s32 layer);
void fn_1_5684(M761_MARKER *marker);
void fn_1_5688(M761_MARKER *marker, u8 hide);
void fn_1_56DC(M761_MARKER *marker, float size);
void fn_1_56E4(M761_MARKER *marker, Mtx mtx);
M761_HOOKBASE *fn_1_5ACC(M761_HOOKBASE *obj, s16 del);
ANIMDATA *fn_1_5B64(u32 dataNum);
M761_TEXHOLD *fn_1_5BB0(M761_TEXHOLD *hold);
M761_VECTOR *fn_1_5F88(M761_VECTOR *vec, s16 del);
M761_VECTOR *fn_1_601C(M761_VECTOR *vec, s16 del);
M761_VECTOR *fn_1_60A8(M761_VECTOR *vec, s16 del);
M761_VECTOR *fn_1_6108(M761_VECTOR *vec, s16 del);
M761_VECTOR *fn_1_6160(M761_VECTOR *vec, s16 del);
M761_VECTOR *fn_1_61F4(M761_VECTOR *vec, s16 del);
M761_VECTOR *fn_1_6280(M761_VECTOR *vec, s16 del);
M761_VECTOR *fn_1_6314(M761_VECTOR *vec, s16 del);
M761_TEXHOLD *fn_1_63A0(M761_TEXHOLD *hold, s16 del);
void fn_1_65A0(M761_TEXHOLD *hold);
void fn_1_65E4(M761_TEXHOLD *hold);
void fn_1_6628(M761_TEXHOLD *hold);
void fn_1_67B8(M761_TEXHOLD *hold);
void fn_1_6828(M761_TEXHOLD *hold);
void fn_1_6904(M761_TEXHOLD *hold);
HuVecF fn_1_6C4C(M761_TEXHOLD *hold, s32 i);
float fn_1_6C90(M761_TEXHOLD *hold, s32 i);
s32 fn_1_6CCC(M761_TEXHOLD *hold);
void fn_1_6CE8(M761_TEXHOLD *hold);
void fn_1_6CEC(M761_TEXHOLD *hold);
void fn_1_6CF0(M761_TEXHOLD *hold, M761_EVMSG *msg);
void fn_1_6D68(M761_TEXHOLD *hold, M761_EVMSG *msg);
void fn_1_6D6C(M761_TEXHOLD *hold, M761_EVMSG *msg);
M761_VECTOR *fn_1_6D90(M761_VECTOR *vec, s16 del);
void fn_1_6E14(M761_VECTOR *vec, u32 *pos, s32 num, u32 *value);
void fn_1_71CC(M761_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
M761_VECTOR *fn_1_777C(M761_VECTOR *vec, s16 del);
void fn_1_7808(M761_VECTOR *vec);
M761_TEXHOLD **fn_1_7864(M761_TEXHOLD **owner, s16 del);
void fn_1_78C0(M761_VECTOR *vec);
M761_GAME *fn_1_795C(M761_GAME *game);
M761_GAME *fn_1_7A88(M761_GAME *game, s16 del);
void fn_1_7B60(M761_GAME *game);
void fn_1_7BE8(M761_GAME *game);
void fn_1_7C20(M761_GAME *game);
u8 fn_1_7ED8(M761_GAME *game);
M761_VECTOR *fn_1_7FBC(M761_VECTOR *vec, s16 del);
M761_VECTOR *fn_1_8050(M761_VECTOR *vec, s16 del);
void fn_1_80DC(M761_GAME *game);
u8 fn_1_81C8(M761_GAME *game);
void fn_1_828C(M761_GAME *game);
M761_WORLD **fn_1_8290(M761_WORLD **owner, s16 del);
double fn_1_831C(double sec);
s32 fn_1_8330(s32 sec);
void fn_1_8338(void);
M761_HOST *fn_1_837C(M761_HOST *host, HuVecF *pos, HuVecF *rot);
void fn_1_8670(M761_HOST *host, u32 dataNum, u8 loop, float time, float shift);
M761_HOST *fn_1_86FC(M761_HOST *host, s16 del);
void fn_1_8778(M761_HOST *host);
void fn_1_8A04(M761_HOST *host);
void fn_1_8A08(M761_HOST *host);
void fn_1_8AF8(M761_HOST *host);
void fn_1_8C04(M761_HOST *host);
void fn_1_8D88(M761_HOST *host, M761_EVMSG *msg);
void fn_1_8EA4(M761_EVDISPATCH *disp, M761_BOUND *bound, s32 key);
M761_PTMFHANDLER *fn_1_8F54(M761_PTMFHANDLER *handler, s16 del);
void fn_1_8FC0(M761_PTMFHANDLER *handler, M761_EVMSG *msg);
M761_TEAMS *fn_1_900C(M761_TEAMS *teams);
M761_TEAMS *fn_1_904C(M761_TEAMS *teams, s16 del);
void fn_1_90B0(M761_TEAMS *teams, s32 no, M761_GPLAYER *gp);
M761_GPLAYER *fn_1_90BC(M761_TEAMS *teams, s32 no);
s32 fn_1_90C8(M761_TEAMS *teams, s32 kind);
HuVecF fn_1_9118(M761_TEAMS *teams, s32 kind, s32 i);
s32 fn_1_9244(M761_TEAMS *teams, s32 kind, HuVecF *pos, HuVecF *prev, HuVecF *next);
M761_TEAMS *fn_1_95C8(M761_TEAMS *teams, s16 del);
M761_CROWD *fn_1_9624(M761_CROWD *crowd);
M761_CROWD *fn_1_9948(M761_CROWD *crowd, s16 del);
void fn_1_9A0C(M761_CROWD *crowd);
HuVecF fn_1_9A10(M761_CROWD *crowd, s32 i);
HuVecF fn_1_9A54(M761_CROWD *crowd, s32 i);
M761_FAN *fn_1_9A98(M761_FAN *fan, M761_MODEL *model, s32 no, HuVecF *pos, HuVecF *rot);
void fn_1_9DA8(M761_FAN *fan, u32 dataNum, u8 loop, float time, float shift);
M761_FAN *fn_1_9E34(M761_FAN *fan, s16 del);
void fn_1_9EB0(M761_FAN *fan);
void fn_1_A0B4(M761_FAN *fan);
void fn_1_A0B8(M761_FAN *fan);
void fn_1_A1E0(M761_FAN *fan);
void fn_1_A2EC(M761_FAN *fan);
void fn_1_A48C(M761_FAN *fan, M761_EVMSG *msg);
M761_CROWD *fn_1_A578(M761_CROWD *crowd, s16 del);
void fn_1_A5D4(M761_EVDISPATCH *disp, M761_BOUND *bound, s32 key);
void fn_1_A684(M761_PTMFHANDLER *handler, M761_EVMSG *msg);
M761_PTMFHANDLER *fn_1_A6D0(M761_PTMFHANDLER *handler, s16 del);
void fn_1_A79C(void);
M761_STAGECAM *fn_1_A81C(M761_STAGECAM *sc);
void fn_1_AC40(M761_STAGECAM *sc);
void fn_1_AC94(M761_STAGECAM *sc);
void fn_1_AC98(M761_STAGECAM *sc);
void fn_1_AF1C(M761_STAGECAM *sc);
void fn_1_AF50(M761_STAGECAM *sc);
float fn_1_AF54(M761_STAGECAM *sc, HuVecF *pos);
void fn_1_AFD4(M761_STAGECAM *sc);
void fn_1_B104(M761_STAGECAM *sc);
void fn_1_B148(M761_STAGECAM *sc);
void fn_1_B30C(M761_STAGECAM *sc, float rate);
M761_STAGECAM *fn_1_B3E4(M761_STAGECAM *sc, s16 del);
M761_STAGECAM *fn_1_B46C(M761_STAGECAM *sc, s16 del);
void fn_1_B4C8(M761_EVDISPATCH *disp, M761_BOUND *bound, s32 key);
M761_PTMFHANDLER *fn_1_B578(M761_PTMFHANDLER *handler, s16 del);
void fn_1_B5E4(M761_PTMFHANDLER *handler, M761_EVMSG *msg);
M761_SCRCOPY *fn_1_B630(M761_SCRCOPY *copy);
M761_VECTOR *fn_1_B78C(M761_VECTOR *vec, s16 del);
M761_VECTOR *fn_1_B820(M761_VECTOR *vec, s16 del);
M761_SCRCOPY *fn_1_B8AC(M761_SCRCOPY *copy, s16 del);
void fn_1_BA08(M761_SCRCOPY *copy);
void fn_1_BA0C(M761_SCRCOPY *copy, Mtx view);
M761_COURSE *fn_1_BB1C(M761_COURSE *course);
M761_COURSE *fn_1_BD10(M761_COURSE *course, s16 del);
void fn_1_BDF8(M761_COURSE *course);
void fn_1_BE1C(M761_COURSE *course);
HuVecF fn_1_BE2C(M761_COURSE *course, HuVecF *pos);
u8 fn_1_BF64(M761_COURSE *course, HuVecF *pos, HuVecF *prev, HuVecF *next);
M761_WATER *fn_1_C084(M761_WATER *water, s32 no);
M761_WATER *fn_1_C2CC(M761_WATER *water, s16 del);
void fn_1_C354(void *unused, s16 modelId, float r, float g, float b);
void fn_1_C470(M761_WATER *water);
void fn_1_C504(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *mat);
void fn_1_C544(M761_WATER *water, HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *mat);
M761_VECTOR *fn_1_C980(M761_VECTOR *vec, s16 del);
void fn_1_CA04(M761_VECTOR *vec, u32 num, void *value);
M761_COURSE *fn_1_CB0C(M761_COURSE *course, s16 del);
M761_CTRL *fn_1_CB68(M761_GPLAYER *player, s32 playerNo);
M761_GPLAYER *fn_1_CC30(M761_GPLAYER *gp, s32 no, s32 *order);
M761_GPLAYER *fn_1_D504(M761_GPLAYER *gp, s16 del);
void fn_1_D61C(M761_GPLAYER *gp);
void fn_1_D6E4(M761_COLBODY *body, M761_GPLAYER *gp);
void fn_1_D740(M761_GPLAYER *gp, HuVecF *pos, float power);
void fn_1_D994(M761_GPLAYER *gp, s32 mode);
void fn_1_DB04(M761_GPLAYER *gp);
void fn_1_DDB0(M761_GPLAYER *gp);
void fn_1_DDBC(M761_GPLAYER *gp);
void fn_1_E5E4(M761_GPLAYER *gp);
void fn_1_E5E8(M761_GPLAYER *gp);
void fn_1_ED44(M761_GPLAYER *gp);
void fn_1_EDC0(M761_GPLAYER *gp);
void fn_1_EF7C(M761_GPLAYER *gp);
void fn_1_F2F0(M761_GPLAYER *gp);
void fn_1_F2F4(M761_GPLAYER *gp, u32 motId, u8 loop, float shift);
void fn_1_F394(M761_GPLAYER *gp);
void fn_1_F500(M761_GPLAYER *gp);
void fn_1_F69C(M761_GPLAYER *gp);
void fn_1_F8CC(M761_GPLAYER *gp, M761_EVMSG *msg);
void fn_1_FC10(M761_GPLAYER *gp, M761_EVMSG *msg);
void fn_1_FD80(M761_GPLAYER *gp);
void fn_1_FDC8(M761_GPLAYER *gp);
void fn_1_FF38(M761_GPLAYER *gp, HuVecF *normal);
void fn_1_FF54(M761_GPLAYER *gp, s32 attr);
u8 fn_1_FF5C(M761_GPLAYER *gp);
HuVecF fn_1_FF64(M761_GPLAYER *gp);
void fn_1_FF80(M761_GPLAYER *gp, HuVecF *pos);
HuVecF fn_1_FF9C(M761_GPLAYER *gp);
u8 fn_1_FFB8(M761_GPLAYER *gp);
u8 fn_1_FFC0(M761_GPLAYER *gp);
s32 fn_1_FFC8(M761_GPLAYER *gp);
void fn_1_FFD0(M761_GPLAYER *gp, u8 slow);
M761_CTRL **fn_1_FFD8(M761_CTRL **owner, s16 del);
void fn_1_10054(M761_EVDISPATCH *disp, M761_BOUND *bound, s32 key);
M761_PTMFHANDLER *fn_1_10104(M761_PTMFHANDLER *handler, s16 del);
void fn_1_10170(M761_PTMFHANDLER *handler, M761_EVMSG *msg);
void fn_1_101BC(void);
M761_FIELD *fn_1_1023C(M761_FIELD *field);
M761_VECTOR *fn_1_10550(M761_VECTOR *vec, s16 del);
M761_VECTOR *fn_1_105E4(M761_VECTOR *vec, s16 del);
M761_FIELD *fn_1_10670(M761_FIELD *field, s16 del);
void fn_1_1076C(M761_FIELD *field);
HuVecF fn_1_10770(M761_FIELD *field, s32 no);
void fn_1_107DC(M761_FIELD *field, s32 no);
void fn_1_10B68(M761_FIELD *field, s32 no);
u8 fn_1_10E64(M761_FIELD *field, M761_GPLAYER *gp);
u8 fn_1_10EFC(M761_FIELD *field, M761_SWIMMER *sw, M761_GPLAYER *gp);
HuVecF fn_1_1116C(M761_FIELD *field, s32 no, HuVecF *pos, u8 *hit);
HuVecF fn_1_114DC(M761_FIELD *field, HuVecF *spot, HuVecF *pos);
HuVecF fn_1_1189C(M761_FIELD *field, HuVecF *pos);
M761_SWIMMER *fn_1_11B78(M761_SWIMMER *sw, M761_MODEL *model, s32 no, s32 kind, s32 side);
void fn_1_12040(M761_SWIMMER *sw, u32 dataNum, u8 loop);
M761_SWIMMER *fn_1_120D4(M761_SWIMMER *sw, s16 del);
void fn_1_121A4(M761_SWIMMER *sw);
void fn_1_12904(M761_SWIMMER *sw);
u8 fn_1_12908(M761_SWIMMER *sw);
void fn_1_129D4(M761_SWIMMER *sw, s32 kind);
void fn_1_12C68(M761_SWIMMER *sw);
void fn_1_12CB4(M761_SWIMMER *sw);
void fn_1_12D60(M761_SWIMMER *sw);
void fn_1_12E90(M761_SWIMMER *sw);
void fn_1_130DC(M761_SWIMMER *sw);
void fn_1_134B8(M761_SWIMMER *sw);
void fn_1_137AC(M761_SWIMMER *sw);
void fn_1_13B2C(M761_SWIMMER *sw);
void fn_1_13B70(M761_SWIMMER *sw);
void fn_1_13C78(M761_SWIMMER *sw, HuVecF *pos, HuVecF *rot, float scale);
M761_PTMFHANDLER *fn_1_13DC4(M761_PTMFHANDLER *handler, s16 del);
M761_FIELD *fn_1_13E30(M761_FIELD *field, s16 del);
void fn_1_13E8C(M761_EVDISPATCH *disp, M761_BOUND *bound, s32 key);
void fn_1_13F3C(M761_PTMFHANDLER *handler, M761_EVMSG *msg);
void fn_1_13F88(s32 *order, s32 num);
void fn_1_1403C(s32 *out);
void fn_1_14118(s32 *out);
void fn_1_141F4(s32 *out);
void fn_1_142D0(s32 *order);
void fn_1_1438C(s32 *first, s32 *last);
void fn_1_145F0(s32 *a, s32 *b, s32 *c);
s32 *fn_1_146E0(s32 *first, s32 *last, M761_PIVOT *pred);
s32 *fn_1_14A0C(s32 *first, s32 *last, M761_PIVOT *pred);
void fn_1_14DF4(s32 *first, s32 *last);

/* The computer controller's two states (lbl_1_data_30), filled the first time they are needed. */
static inline M761_PTMF *M761_ComStates(void)
{
    if (!lbl_1_bss_0) {
        ((M761_PTMF *)lbl_1_data_30)[0] = lbl_1_data_18;
        ((M761_PTMF *)lbl_1_data_30)[1] = lbl_1_data_24;
        lbl_1_bss_0 = 1;
    }
    return (M761_PTMF *)lbl_1_data_30;
}

static inline M761_FIELD *M761_Field(void)
{
    return lbl_1_bss_8;
}

/* Binds a member function to an object and registers it for an event key. */
static inline void M761_Bind(M761_EVDISPATCH *disp, M761_PTMF ptmf, void *obj, s32 key)
{
    M761_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_11E8(disp, &bound, key);
}

static inline M761_TEXHOLD *M761_TexHold(void)
{
    return lbl_1_bss_10;
}

/* Start one drop of a spray (fn_1_1758, inlined where the original inlined it). */
static inline void M761_SprayDrop(M761_SPRAY *spray, HU3D_PARTICLE_DATA *data)
{
    s32 r;

    data->time = 0;
    data->parManId = (fn_1_2BB08() & 0xF) + 10;
    data->vel.x = 0.0f;
    data->vel.y = 0.016666666666666666 * (150.0f + fn_1_2BBB4(200.0f));
    data->vel.z = 0.0f;
    data->accel.x = 200.0f * spray->power;
    data->pos.x = spray->pos.x;
    data->pos.y = spray->pos.y;
    data->pos.z = spray->pos.z;
    data->pos.x += 100.0f * fn_1_2BBEC(-0.2f, 0.2f);
    data->pos.z += 100.0f * fn_1_2BBEC(-0.2f, 0.2f);
    data->scale = 100.0f * (0.2f + fn_1_2BBB4(0.2f));
    data->zRot = 0.017453292f * fn_1_2BBB4(360.0f);
    r = fn_1_2BB08();
    data->color.a = 0;
}

/* Start one drop of a splash (fn_1_21AC, inlined where the original inlined it). */
static inline void M761_SplashDrop(M761_SPLASH *splash, HU3D_PARTICLE_DATA *data)
{
    s32 r;

    data->time = 0;
    data->parManId = (fn_1_2BB08() & 7) + 3;
    data->vel.x = 0.016666666666666666 * (100.0f * fn_1_2BBEC(-2.0f, 2.0f));
    data->vel.y = 0.016666666666666666 * (150.0f + fn_1_2BBB4(200.0f));
    data->vel.z = 0.016666666666666666 * (100.0f * fn_1_2BBEC(-2.0f, 2.0f));
    PSVECScale(&data->vel, &data->vel, splash->scale);
    data->pos.x = splash->pos.x;
    data->pos.y = splash->pos.y;
    data->pos.z = splash->pos.z;
    data->pos.y = 0.0f;
    data->scale = splash->scale * (100.0f * (0.4f + fn_1_2BBB4(0.4f)));
    data->zRot = 0.017453292f * fn_1_2BBB4(360.0f);
    r = fn_1_2BB08();
    data->color.a = 0;
}

/* Start one drop of a fountain (fn_1_2AA4, inlined where the original inlined it). */
static inline void M761_FountainDrop(M761_FOUNTAIN *obj, HU3D_PARTICLE_DATA *data)
{
    float dist;
    float angle;
    s32 unused;

    data->time = 0;
    data->parManId = (fn_1_2BB08() & 0xF) + 10;
    data->vel.x = 0.0f;
    data->vel.y = 0.016666666666666666 * (150.0f + fn_1_2BBB4(200.0f));
    data->vel.z = 0.016666666666666666 * fn_1_2BBB4(100.0f);
    dist = 100.0f * obj->size.z;
    angle = 3.141592653589793 * (30.0f + fn_1_2BBB4(120.0f)) / 180.0;
    data->pos.x = dist * cos(angle);
    data->pos.y = 0.0f;
    data->pos.z = dist * sin(angle);
    data->scale = 0.5f * obj->size.z * (100.0f * (0.4f + fn_1_2BBB4(0.2f)));
    data->zRot = 0.017453292f * fn_1_2BBB4(360.0f);
    unused = fn_1_2BB08();
    data->color.a = 0;
}

/* Start one drop of a spout (fn_1_4C80, inlined where the original inlined it). */
static inline void M761_SpoutDrop(M761_SPOUT *spout, HU3D_PARTICLE_DATA *data)
{
    s32 r;

    data->time = 0;
    data->parManId = (fn_1_2BB08() & 0xF) + 10;
    data->vel.x = 0.0f;
    data->vel.y = 0.016666666666666666 * (150.0f + fn_1_2BBB4(200.0f));
    data->vel.z = 0.0f;
    data->pos.x = spout->pos.x;
    data->pos.y = spout->pos.y;
    data->pos.z = spout->pos.z;
    data->pos.x += 100.0f * fn_1_2BBEC(-0.2f, 0.2f);
    data->pos.z += 100.0f * fn_1_2BBEC(-0.2f, 0.2f);
    data->scale = 100.0f * (0.2f + fn_1_2BBB4(0.2f));
    data->zRot = 0.017453292f * fn_1_2BBB4(360.0f);
    r = fn_1_2BB08();
    data->color.a = 0;
}

/* Read a sprite animation and keep it in memory (fn_1_5B64, inlined). */
static inline ANIMDATA *M761_AnimRead(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    HuSprAnimLock(anim);
    return anim;
}

/* Bind a member function to an event key (fn_1_8EA4's copy). */
static inline void M761_Bind2(M761_EVDISPATCH *disp, M761_PTMF ptmf, void *obj, s32 key)
{
    M761_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_8EA4(disp, &bound, key);
}

/* Start a host motion unless it is already playing (fn_1_8670, inlined). */
static inline void M761_HostMot(M761_HOST *host, u32 dataNum, u8 loop, float time, float shift)
{
    if (host->motion != dataNum) {
        fn_1_28A48(&host->model, dataNum, shift, time, loop == 0 ? 0 : 0x40000001);
        host->motion = dataNum;
    }
}

/* How many points a layout has (fn_1_90C8, inlined). */
static inline s32 M761_LayoutNum(s32 kind)
{
    switch (kind) {
        case 0:
            return 17;
        case 1:
            return 12;
        case 2:
            return 12;
        case 3:
            return 12;
        default:
            return 0;
    }
}

/* One point of a layout (fn_1_9118, inlined). */
static inline HuVecF M761_LayoutPoint(s32 kind, s32 i)
{
    switch (kind) {
        case 0:
            return lbl_1_rodata_22C[i];
        case 1:
            return lbl_1_rodata_2F8[i];
        case 2:
            return lbl_1_rodata_388[i];
        case 3:
            return lbl_1_rodata_418[i];
        default: {
            HuVecF zero;
            zero.x = zero.y = zero.z = 0.0f;
            return zero;
        }
    }
}

/* Bind a member function to an event key (fn_1_A5D4's copy). */
static inline void M761_Bind3(M761_EVDISPATCH *disp, M761_PTMF ptmf, void *obj, s32 key)
{
    M761_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_A5D4(disp, &bound, key);
}

/* Start a fan motion unless it is already playing (fn_1_9DA8, inlined). */
static inline void M761_FanMot(M761_FAN *fan, u32 dataNum, u8 loop, float time, float shift)
{
    if (fan->motion != dataNum) {
        fn_1_28A48(&fan->model, dataNum, shift, time, loop == 0 ? 0 : 0x40000001);
        fan->motion = dataNum;
    }
}


/* Bind a member function to an event key (fn_1_B4C8's copy). */
static inline void M761_Bind4(M761_EVDISPATCH *disp, M761_PTMF ptmf, void *obj, s32 key)
{
    M761_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_B4C8(disp, &bound, key);
}

/* Set up a screen copy (fn_1_B630, inlined). */
static inline void M761_ScrCopyInit(M761_SCRCOPY *copy)
{
    u32 size;
    M761_VECTOR *buf;

    fn_1_22D68(&copy->listener, 1);
    fn_1_252FC(&copy->hook);
    copy->listener.vtbl = lbl_1_data_11C;
    copy->hook.vtbl = lbl_1_data_11C + 4;
    copy->listener.vtbl = lbl_1_data_394;
    copy->hook.vtbl = lbl_1_data_394 + 4;
    size = GXGetTexBufferSize(320, 240, GX_TF_RGB565, GX_FALSE, 0);
    buf = &copy->buf;
    M761_VecInit(buf);
    fn_1_CA04(buf, size, &lbl_1_data_370);
    fn_1_272B0(&copy->hook.model, 1);
    fn_1_27278(&copy->hook.model, 3);
    GXInitTexObj(&copy->tex, copy->buf.data, 320, 240, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&copy->tex, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
}

/* Make a player's controller (fn_1_CB68, inlined). */
static inline M761_CTRL *M761_CtrlCreate(M761_GPLAYER *player, s32 playerNo)
{
    if (GwPlayerConf[playerNo].type != 0) {
        M761_COMCTRL *com = fn_1_192B0(sizeof(M761_COMCTRL));
        if (com) {
            com = fn_1_330(com, player, GwPlayerConf[playerNo].comDif);
        }
        return (M761_CTRL *)com;
    }
    else {
        M761_PADCTRL *pad = fn_1_192B0(sizeof(M761_PADCTRL));
        if (pad) {
            pad = fn_1_80(pad, player);
        }
        return (M761_CTRL *)pad;
    }
}

/* The player's seven states (lbl_1_data_4A4), filled the first time they are needed. */
static inline M761_PTMF *M761_PlayerStates(void)
{
    if (!lbl_1_bss_5C) {
        ((M761_PTMF *)lbl_1_data_4A4)[0] = lbl_1_data_450;
        ((M761_PTMF *)lbl_1_data_4A4)[1] = lbl_1_data_45C;
        ((M761_PTMF *)lbl_1_data_4A4)[2] = lbl_1_data_468;
        ((M761_PTMF *)lbl_1_data_4A4)[3] = lbl_1_data_474;
        ((M761_PTMF *)lbl_1_data_4A4)[4] = lbl_1_data_480;
        ((M761_PTMF *)lbl_1_data_4A4)[5] = lbl_1_data_48C;
        ((M761_PTMF *)lbl_1_data_4A4)[6] = lbl_1_data_498;
        lbl_1_bss_5C = 1;
    }
    return (M761_PTMF *)lbl_1_data_4A4;
}

/* Bind a member function to an event key (fn_1_10054's copy). */
static inline void M761_Bind5(M761_EVDISPATCH *disp, M761_PTMF ptmf, void *obj, s32 key)
{
    M761_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_10054(disp, &bound, key);
}

/* Give the player a new controller, deleting the old one (inlined). */
static inline void M761_SetCtrl(M761_GPLAYER *gp, M761_CTRL *ctrl)
{
    if (gp->ctrl != ctrl) {
        M761_CTRL *old = gp->ctrl;
        if (old) {
            old = ((void *(*)(void *, s16))old->vtbl[2])(old, 1);
        }
        gp->ctrl = ctrl;
    }
}

/* Start a player motion unless it is already playing (fn_1_F2F4, inlined). */
static inline void M761_PlayerMot(M761_GPLAYER *gp, u32 motId, u8 loop, float shift)
{
    if (gp->motion != motId) {
        fn_1_26EE4(&gp->base.chr.model, 0x40000002);
        fn_1_1BDD0(&gp->base.chr, motId, shift, 0.0f, loop == 0 ? 0 : 0x40000001);
        gp->motion = motId;
    }
}

/* Place the player's model a little below pos, its shadow (fainter the higher it is), its spray
   at the back with the given strength, and a ripple every 0.2 seconds (fn_1_D740, inlined). */
static inline void M761_PlayerPlace(M761_GPLAYER *gp, HuVecF *at, float power)
{
    HuVecF pos = *at;
    float alpha;
    HuVecF shadowPos;
    HuVecF back = { 0.0f, 0.0f, -60.000004f };
    HuVecF sprayPos;
    Mtx rot;

    pos.y -= 50.0f;
    fn_1_27004(&gp->base.chr.model, &pos);
    fn_1_27094(&gp->base.chr.model, &gp->rot);
    alpha = (600.0f - (gp->pos.y - 60.000004f)) / 600.0f;
    if (alpha < 0.0f) {
        alpha = 0.0f;
    }
    shadowPos = pos;
    PSVECAdd(&shadowPos, &gp->unk80, &shadowPos);
    fn_1_55F0(gp->shadow, &shadowPos);
    fn_1_5644(gp->shadow, alpha);
    PSMTXRotRad(rot, 'y', 0.017453292f * gp->rot.y);
    PSMTXMultVec(rot, &back, &sprayPos);
    PSVECAdd(&pos, &sprayPos, &sprayPos);
    fn_1_1C90(gp->spray, &sprayPos, power);
    fn_1_1F0C(gp->spray, gp->unk7C);
    gp->rippleTime += 1.0 / 60.0;
    if (gp->rippleTime > 0.2f) {
        fn_1_34BC(gp->ripples[gp->rippleNo], &pos, &gp->rot);
        if (gp->done == TRUE) {
            fn_1_3570(gp->ripples[gp->rippleNo], alpha);
        }
        gp->rippleNo++;
        gp->rippleNo %= 6;
        gp->rippleTime = 0.0f;
    }
}

/* Keep the player inside the pool (fn_1_ED44, inlined). */
static inline void M761_PlayerClamp(M761_GPLAYER *gp)
{
    if (gp->pos.z > 700.0f) {
        gp->pos.z = 700.0f;
    }
    if (gp->pos.z < -1250.0f) {
        gp->pos.z = -1250.0f;
    }
    if (gp->pos.x < -720.0f) {
        gp->pos.x = -720.0f;
    }
}

/* Switch the player's state (fn_1_D994, inlined). */
static inline void M761_PlayerMode(M761_GPLAYER *gp, s32 mode)
{
    gp->state = M761_PlayerStates()[mode];
    gp->mode = mode;
}

/* The most bytes a byte list can hold. */
static inline u32 M761_VecMaxU8(M761_VECTOR *vec)
{
    return (u32)-1;
}

/* A swimmer's position (inlined). */
static inline HuVecF M761_SwimPos(M761_SWIMMER *sw)
{
    return sw->pos;
}

/* Push an active swimmer out of the stage's target points (fn_1_10B68, inlined). */
static inline void M761_SwimAvoid(M761_FIELD *field, s32 no)
{
    M761_TEXHOLD *hold = M761_TexHold();
    s32 num = fn_1_6CCC(hold);
    M761_SWIMMER *sw = ((M761_SWIMMER **)field->swimmers.data)[no];

    if (sw->active) {
        float radius = 40.0f * sw->scale;
        HuVecF pos = M761_SwimPos(sw);
        s32 i;

        for (i = 0; i < num; i++) {
            float size = fn_1_6C90(hold, i);
            HuVecF point = fn_1_6C4C(hold, i);
            HuVecF a = pos;
            HuVecF b = point;
            HuVecF diff;
            float dist;
            float min;

            PSVECSubtract(&a, &b, &diff);
            dist = PSVECMag(&diff);
            min = radius + size;
            if (M761_ISNAN(dist) || M761_ISINF(dist) || dist >= min) {
                continue;
            }
            PSVECScale(&diff, &diff, (min - dist) / dist);
            PSVECAdd(&diff, &pos, &pos);
            sw->pos = pos;
        }
    }
}

/* Keep a swimmer between the course's walls and not too deep; true when it hit a wall
   (fn_1_12908, inlined). */
static inline u8 M761_SwimClamp(M761_SWIMMER *sw)
{
    u8 hit = FALSE;
    float margin = 2.0f * sw->radius;

    if (sw->pos.x < -770.0f + margin) {
        sw->pos.x = -770.0 + margin;
        hit = TRUE;
    }
    if (sw->pos.x > 735.0f - margin) {
        sw->pos.x = 735.0f - margin;
        hit = TRUE;
    }
    if (sw->pos.y < -sw->radius) {
        sw->pos.y = -sw->radius;
    }
    return hit;
}

/* Let a swimmer float back up to the surface (fn_1_12C68, inlined). */
static inline void M761_SwimRise(M761_SWIMMER *sw)
{
    if (sw->pos.y < 0.0f) {
        sw->pos.y += 3.3333333333333335;
    }
    else {
        sw->pos.y = 0.0f;
    }
}

/* The swimmer's four ways of moving (lbl_1_data_56C), filled the first time they are needed. */
static inline M761_PTMF *M761_SwimMoves(void)
{
    if (!lbl_1_bss_60) {
        ((M761_PTMF *)lbl_1_data_56C)[0] = lbl_1_data_53C;
        ((M761_PTMF *)lbl_1_data_56C)[1] = lbl_1_data_548;
        ((M761_PTMF *)lbl_1_data_56C)[2] = lbl_1_data_554;
        ((M761_PTMF *)lbl_1_data_56C)[3] = lbl_1_data_560;
        lbl_1_bss_60 = 1;
    }
    return (M761_PTMF *)lbl_1_data_56C;
}

/* A random start at the top of the course: x a multiple of 50 from -700 to 650 (inlined). */
static inline void M761_SwimStart(M761_SWIMMER *sw)
{
    float x = M761_ABS(fn_1_2BB08() % 28) - 14;
    float z = -2000.0f - 100.0f * fn_1_2BBB4(1.0f);
    sw->pos.x = 0.5f * (100.0f * x);
    sw->pos.y = 0.0f;
    sw->pos.z = z;
}

/* Set how the swimmer moves and send it back to the top (fn_1_129D4, inlined). */
static inline void M761_SwimMove(M761_SWIMMER *sw, s32 kind)
{
    sw->move = M761_SwimMoves()[kind];
    switch (kind) {
        case 0:
        case 1:
        case 2:
            break;
    }
    sw->phase = 0.0f;
    sw->jump = 0;
    M761_SwimStart(sw);
}

/* Bind a member function to an event key (fn_1_13E8C's copy). */
static inline void M761_Bind6(M761_EVDISPATCH *disp, M761_PTMF ptmf, void *obj, s32 key)
{
    M761_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_13E8C(disp, &bound, key);
}

/* Start a swimmer motion unless it is already playing (fn_1_12040, inlined). */
static inline void M761_SwimMot(M761_SWIMMER *sw, u32 dataNum, u8 loop)
{
    if (sw->motion != dataNum) {
        fn_1_28A48(&sw->model, dataNum, 8.0f, 0.0f, loop == 0 ? 0 : 0x40000001);
        sw->motion = dataNum;
    }
}

#define M761_LESS(x, pred) ((x) < *(pred)->pivot)
#define M761_NOTGREATER(x, pred) (!(*(pred)->pivot < (x)))

/* The players in order of their groups (fn_1_13F88, inlined). */
static inline void M761_GroupOrder(s32 *order, s32 num)
{
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < num; i++) {
        order[i] = i | (GwPlayerConf[i].grpNo << 16);
    }
    fn_1_1438C(order, order + num);
    for (j = 0; j < num; j++) {
        order[j] &= 7;
    }
    for (k = 0; k < num; k++) { }
}

/* Read a controller's input for this frame. */
void fn_1_0(M761_CTRL *ctrl)
{
    ctrl->input.x = 0.0f;
    ctrl->input.y = 0.0f;
    ctrl->input.mag = 0.0f;
    ctrl->input.btn = 0;
    ctrl->input.btnHeld = 0;
    ((void (*)(M761_CTRL *, M761_INPUT *))ctrl->vtbl[3])(ctrl, &ctrl->input);
}

/* A pad controller for a player. */
M761_PADCTRL *fn_1_80(M761_PADCTRL *ctrl, M761_GPLAYER *player)
{
    ctrl->base.vtbl = lbl_1_data_70;
    ctrl->base.player = player;
    ctrl->base.vtbl = lbl_1_data_5C;
    ctrl->padNo = GwPlayerConf[player->base.playerNo].padNo;
    return ctrl;
}

/* Read the pad into a pad controller's input. */
void fn_1_CC(M761_PADCTRL *ctrl, M761_INPUT *input)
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

/* A computer controller: walks toward a goal, chasing when it is the chaser. */
M761_COMCTRL *fn_1_330(M761_COMCTRL *ctrl, M761_GPLAYER *player, s32 level)
{
    ctrl->base.vtbl = lbl_1_data_70;
    ctrl->base.player = player;
    ctrl->base.vtbl = lbl_1_data_48;
    ctrl->level = level;
    ctrl->time = 0.0f;
    ctrl->chase = 1;
    fn_1_22098(&ctrl->disp, 0);
    M761_Bind(&ctrl->disp, lbl_1_data_0, ctrl, 3);
    M761_Bind(&ctrl->disp, lbl_1_data_C, ctrl, 4);
    ctrl->goal.x = 0.0f;
    ctrl->goal.y = 0.0f;
    ctrl->goal.z = 0.0f;
    fn_1_584(ctrl, 0);
    return ctrl;
}

/* Delete a computer controller. */
M761_COMCTRL *fn_1_50C(M761_COMCTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.vtbl = lbl_1_data_48;
        fn_1_2212C(&ctrl->disp, -1);
        if (ctrl) {
            ctrl->base.vtbl = lbl_1_data_70;
        }
        if (del > 0) {
            fn_1_193B0(ctrl);
        }
    }
    return ctrl;
}

/* Switch the computer controller's state: 0 waits, 1 walks. */
void fn_1_584(M761_COMCTRL *ctrl, s32 mode)
{
    ctrl->state = M761_ComStates()[mode];
    ctrl->mode = mode;
}

/* Run the computer controller's state. */
void fn_1_62C(M761_COMCTRL *ctrl, M761_INPUT *input)
{
    if (fn_1_19168(&ctrl->state)) {
        M761_CALLPTMF2(ctrl->state, ctrl, input);
    }
}

/* The computer controller's waiting state. */
void fn_1_67C(M761_COMCTRL *ctrl, M761_INPUT *input)
{
}

/* The computer controller walking toward its goal: steer around obstacles, turn before running,
   and pick a new goal on arrival. A chaser that has chased long enough (by level) gives up. */
void fn_1_680(M761_COMCTRL *ctrl, M761_INPUT *input)
{
    ctrl->time += 0.016666666666666666;
    if (ctrl->time > lbl_1_rodata_30[ctrl->level]) {
        fn_1_FFD0(ctrl->base.player, FALSE);
        ctrl->chase = 0;
    }
    if (fn_1_FFC0(ctrl->base.player) == 1) {
        ctrl->state = M761_ComStates()[0];
        ctrl->mode = 0;
    }
    else {
        HuVecF pos = fn_1_FF64(ctrl->base.player);
        s32 no = fn_1_FFC8(ctrl->base.player);
        HuVecF dir;
        float dist;
        HuVecF next;
        u8 hit;
        HuVecF to;
        HuVecF rot;
        HuVecF d;
        double angle;
        float diff;
        float run;

        ctrl->goal.y = pos.y;
        PSVECSubtract(&ctrl->goal, &pos, &dir);
        dist = PSVECMag(&dir);
        PSVECNormalize(&dir, &dir);
        next = dir;
        PSVECScale(&next, &next, 8.333333f);
        PSVECAdd(&pos, &next, &next);
        hit = 0;
        to = next;
        if (ctrl->chase == 1) {
            M761_FIELD *field = M761_Field();
            to = fn_1_1116C(field, no, &next, &hit);
            if (hit == 1) {
                PSVECSubtract(&to, &pos, &dir);
                PSVECNormalize(&dir, &dir);
            }
        }
        rot = fn_1_FF9C(ctrl->base.player);
        d = dir;
        angle = (180.0 * atan2(d.x, d.z)) / 3.141592653589793;
        angle = fmod(angle, 360.0);
        if (angle > 180.0f) {
            angle -= 360.0f;
        }
        if (angle < 0.0f) {
            angle += 360.0f;
        }
        diff = (rot.y - angle < 0.0f) ? -(rot.y - angle) : rot.y - angle;
        run = 1.0f;
        if (diff > 10.0f && ctrl->chase == 1) {
            run = 0.0f;
        }
        input->x = dir.x;
        input->y = -dir.z;
        input->mag = 1.0f;
        if (dist < 100.0f) {
            input->mag = 0.0f;
            if (hit == 1) {
                fn_1_C60(ctrl);
                if (run >= 1.0f) {
                    input->btn |= 0x100;
                }
            }
            else if (ctrl->chase == 1) {
                fn_1_BCC(ctrl, &to);
            }
            else {
                fn_1_C60(ctrl);
            }
        }
        else {
            if (ctrl->chase == 1 && hit == 0) {
                if (run >= 1.0f) {
                    input->btn |= 0x100;
                }
            }
            else {
                input->btn |= 0x100;
            }
            if (hit == 0) {
                fn_1_BCC(ctrl, &to);
            }
        }
    }
}

/* Take a near point as the new goal while chasing. */
void fn_1_BCC(M761_COMCTRL *ctrl, HuVecF *pos)
{
    if (ctrl->chase && pos->z < 200.0f && (pos->x < 0.0f ? -pos->x : pos->x) < 200.0f) {
        ctrl->goal.x = pos->x;
        ctrl->goal.y = pos->y;
        ctrl->goal.z = pos->z;
    }
}

/* Pick a new goal: as the chaser, a point near a random spot toward the other team; otherwise a
   point away from the chasers. */
void fn_1_C60(M761_COMCTRL *ctrl)
{
    M761_FIELD *field = M761_Field();

    if (ctrl->chase == TRUE) {
        float z = fn_1_2BBEC(lbl_1_rodata_80[0], 200.0f);
        float x = fn_1_2BBEC(lbl_1_rodata_80[0], 200.0f);
        HuVecF spot;
        s32 no;
        M761_GPLAYER *other;
        HuVecF pos;
        spot.x = x;
        spot.y = 0.0f;
        spot.z = z;
        no = fn_1_FFC8(ctrl->base.player);
        other = fn_1_90BC(lbl_1_bss_C, no ^ 1);
        pos = fn_1_FF64(ctrl->base.player);
        ctrl->goal = fn_1_114DC(field, &spot, &pos);
    }
    else {
        HuVecF pos = fn_1_FF64(ctrl->base.player);
        ctrl->goal = fn_1_1189C(field, &pos);
    }
    ctrl->goal.y = 0.0f;
}

/* Start walking: slow the player down, pick a goal and switch to the walking state. */
void fn_1_E10(M761_COMCTRL *ctrl)
{
    M761_FIELD *field;

    ctrl->time = 0.0f;
    fn_1_FFD0(ctrl->base.player, 1);
    field = M761_Field();
    if (ctrl->chase == TRUE) {
        float z = fn_1_2BBEC(lbl_1_rodata_80[0], 200.0f);
        float x = fn_1_2BBEC(lbl_1_rodata_80[0], 200.0f);
        HuVecF spot;
        s32 no;
        M761_GPLAYER *other;
        HuVecF pos;
        spot.x = x;
        spot.y = 0.0f;
        spot.z = z;
        no = fn_1_FFC8(ctrl->base.player);
        other = fn_1_90BC(lbl_1_bss_C, no ^ 1);
        pos = fn_1_FF64(ctrl->base.player);
        ctrl->goal = fn_1_114DC(field, &spot, &pos);
    }
    else {
        HuVecF pos = fn_1_FF64(ctrl->base.player);
        ctrl->goal = fn_1_1189C(field, &pos);
    }
    ctrl->goal.y = 0.0f;
    ctrl->state = M761_ComStates()[1];
    ctrl->mode = 1;
}

/* Stop: back to the waiting state. */
void fn_1_107C(M761_COMCTRL *ctrl)
{
    ctrl->state = M761_ComStates()[0];
    ctrl->mode = 0;
}

/* Controller base destructor. */
M761_CTRL *fn_1_1120(M761_CTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->vtbl = lbl_1_data_70;
        if (del > 0) {
            fn_1_193B0(ctrl);
        }
    }
    return ctrl;
}

/* A controller's empty virtual. */
void fn_1_1178(M761_CTRL *ctrl)
{
}

/* Pad controller destructor. */
M761_PADCTRL *fn_1_117C(M761_PADCTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.vtbl = lbl_1_data_5C;
        if (ctrl) {
            ctrl->base.vtbl = lbl_1_data_70;
        }
        if (del > 0) {
            fn_1_193B0(ctrl);
        }
    }
    return ctrl;
}

/* Register a bound member function as a handler for an event key. */
void fn_1_11E8(M761_EVDISPATCH *disp, M761_BOUND *bound, s32 key)
{
    M761_PTMFHANDLER *handler = fn_1_192B0(sizeof(M761_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_94;
        handler->vtbl = lbl_1_data_84;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_2226C(disp, (M761_EVHANDLER *)handler, key);
}

/* Handler base destructor. */
M761_PTMFHANDLER *fn_1_1298(M761_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_94;
        if (del > 0) {
            fn_1_193B0(handler);
        }
    }
    return handler;
}

/* Member-function handler destructor. */
M761_PTMFHANDLER *fn_1_12F0(M761_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_84;
        if (handler) {
            handler->vtbl = lbl_1_data_94;
        }
        if (del > 0) {
            fn_1_193B0(handler);
        }
    }
    return handler;
}

/* Member-function handler: call the bound function with the message. */
void fn_1_135C(M761_PTMFHANDLER *handler, M761_EVMSG *msg)
{
    M761_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* An object (event id 6) whose hook only loads the camera matrix, so the models drawn after it in
   its layer use it. */
M761_HOOKBASE *fn_1_13A8(M761_HOOKBASE *obj)
{
    fn_1_22D68(&obj->listener, 6);
    fn_1_252FC(&obj->hook);
    obj->listener.vtbl = lbl_1_data_11C;
    obj->hook.vtbl = lbl_1_data_11C + 4;
    obj->listener.vtbl = lbl_1_data_F8;
    obj->hook.vtbl = lbl_1_data_F8 + 4;
    return obj;
}

/* Destructor of the matrix object. */
M761_HOOKBASE *fn_1_142C(M761_HOOKBASE *obj, s16 del)
{
    if (obj) {
        obj->listener.vtbl = lbl_1_data_F8;
        obj->hook.vtbl = lbl_1_data_F8 + 4;
        if (obj) {
            obj->listener.vtbl = lbl_1_data_11C;
            obj->hook.vtbl = lbl_1_data_11C + 4;
            fn_1_25350(&obj->hook, 0);
            fn_1_22E44(&obj->listener, 0);
        }
        if (del > 0) {
            fn_1_193B0(obj);
        }
    }
    return obj;
}

/* The matrix object's update: nothing to do. */
void fn_1_14D0(M761_HOOKBASE *obj)
{
}

/* The matrix object's draw hook: load the camera matrix. */
void fn_1_14D4(M761_HOOKBASE *obj, Mtx mtx)
{
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
}

/* The spray's particle hook: move the drops. */
void fn_1_1500(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M761_SPRAY *spray = particle->work;
    fn_1_1908(spray, mtx);
}

/* A spray: a particle model of sixteen drops, hidden until started. */
M761_SPRAY *fn_1_1544(M761_SPRAY *spray, s32 no)
{
    M761_TEXHOLD *hold;
    s16 id;

    spray->active = 0;
    spray->stop = 0;
    spray->power = 0.0f;
    hold = M761_TexHold();
    spray->anim = ((ANIMDATA **)hold->anims.data)[3];
    id = Hu3DParticleCreate(spray->anim, 16);
    spray->particle = Hu3DData[id].hookData;
    spray->particle->work = spray;
    Hu3DParticleHookSet(id, fn_1_1500);
    Hu3DParticleColSet(id, 0xE0, 0xFF, 0xFF);
    Hu3DParticleTPLvlSet(id, 0.0f);
    Hu3DParticleBlendModeSet(id, 0);
    Hu3DParticleHookSet(id, fn_1_1500);
    Hu3DModelLayerSet(id, 5);
    Hu3DModelCameraSet(id, 1);
    Hu3DModelPosSet(id, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(id, 0.0f, 0.0f, 0.0f);
    spray->pos.x = 0.0f;
    spray->pos.y = 0.0f;
    spray->pos.z = 0.0f;
    spray->id = id;
    return spray;
}

/* Delete a spray: detach its particle work and kill its model. */
M761_SPRAY *fn_1_16F8(M761_SPRAY *spray, s16 del)
{
    if (spray) {
        spray->particle->work = NULL;
        Hu3DModelKill(spray->id);
        if (del > 0) {
            fn_1_193B0(spray);
        }
    }
    return spray;
}

/* Start one drop of a spray. */
void fn_1_1758(M761_SPRAY *spray, HU3D_PARTICLE_DATA *data)
{
    M761_SprayDrop(spray, data);
}

/* Move a spray's drops: each fades in, falls and fades out, then starts again until the spray is
   stopped; when no drop is left the model is hidden. */
void fn_1_1908(M761_SPRAY *spray, Mtx mtx)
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
            M761_SprayDrop(spray, data);
        }
        alpha = data->color.a;
        if (data->time == 0) {
            alpha += data->parManId;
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

/* Start a spray at a point with a given strength. */
void fn_1_1C90(M761_SPRAY *spray, HuVecF *pos, float power)
{
    spray->pos.x = pos->x;
    spray->pos.y = pos->y;
    spray->pos.z = pos->z;
    spray->active = 1;
    spray->stop = 0;
    spray->power = power;
    Hu3DModelAttrReset(spray->id, HU3D_ATTR_DISPOFF);
}

/* Start a spray at a point, every drop at a random fade. */
void fn_1_1D04(M761_SPRAY *spray, HuVecF *pos)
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
        M761_SprayDrop(spray, data);
        data->color.a = fn_1_2BB08();
    }
}

/* Set how high a spray's drops fade in. */
void fn_1_1F0C(M761_SPRAY *spray, float power)
{
    spray->power = power;
}

/* Stop a spray: the drops in the air still finish. */
void fn_1_1F14(M761_SPRAY *spray)
{
    spray->stop = 1;
}

/* Show a spray in one camera. */
void fn_1_1F20(M761_SPRAY *spray, s32 camBit)
{
    Hu3DModelCameraSet(spray->id, camBit);
}

/* The splash's particle hook: move the drops. */
void fn_1_1F5C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M761_SPLASH *splash = particle->work;
    fn_1_2378(splash, mtx);
}

/* A splash: a particle model of 32 drops. */
M761_SPLASH *fn_1_1FA0(M761_SPLASH *splash)
{
    M761_TEXHOLD *hold;
    s16 id;

    splash->active = 0;
    hold = M761_TexHold();
    splash->anim = ((ANIMDATA **)hold->anims.data)[3];
    id = Hu3DParticleCreate(splash->anim, 32);
    splash->particle = Hu3DData[id].hookData;
    splash->particle->work = splash;
    Hu3DParticleHookSet(id, fn_1_1F5C);
    Hu3DParticleColSet(id, 0xE0, 0xFF, 0xFF);
    Hu3DParticleTPLvlSet(id, 0.0f);
    Hu3DParticleBlendModeSet(id, 0);
    Hu3DParticleHookSet(id, fn_1_1F5C);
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

/* Splash destructor. */
M761_SPLASH *fn_1_214C(M761_SPLASH *splash, s16 del)
{
    if (splash) {
        splash->particle->work = NULL;
        Hu3DModelKill(splash->id);
        if (del > 0) {
            fn_1_193B0(splash);
        }
    }
    return splash;
}

/* Start one drop of a splash. */
void fn_1_21AC(M761_SPLASH *splash, HU3D_PARTICLE_DATA *data)
{
    M761_SplashDrop(splash, data);
}

/* Move a splash's drops once: fade in, fall, slow down and fade out; hide the model when all are done. */
void fn_1_2378(M761_SPLASH *splash, Mtx mtx)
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

/* Start a splash at a point; bigger splashes up to twice the size. */
void fn_1_2570(M761_SPLASH *splash, HuVecF *pos, float scale)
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
        M761_SplashDrop(splash, data);
        data->color.a = fn_1_2BB08();
    }
}

/* The fountain's particle hook: move the drops. */
void fn_1_27CC(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M761_FOUNTAIN *obj = particle->work;
    fn_1_2C94(obj, mtx);
}

/* A fountain: a particle model with up to 64 drops by its size, started at once. */
M761_FOUNTAIN *fn_1_2810(M761_FOUNTAIN *obj, s32 kind, HuVecF *pos, HuVecF *size, HuVecF *rot)
{
    M761_TEXHOLD *hold;
    s32 num;
    s16 id;

    fn_1_22D68(&obj->listener, 6);
    obj->listener.vtbl = lbl_1_data_E8;
    obj->pos = *pos;
    obj->rot = *rot;
    obj->size = *size;
    obj->active = 0;
    obj->stop = 0;
    obj->kind = kind;
    hold = M761_TexHold();
    num = 32.0f * obj->size.z;
    if (num > 64) {
        num = 64;
    }
    obj->anim = ((ANIMDATA **)hold->anims.data)[3];
    id = Hu3DParticleCreate(obj->anim, num);
    obj->particle = Hu3DData[id].hookData;
    obj->particle->work = obj;
    Hu3DParticleHookSet(id, fn_1_27CC);
    Hu3DParticleColSet(id, 0xE0, 0xFF, 0xFF);
    Hu3DParticleTPLvlSet(id, 0.0f);
    Hu3DParticleBlendModeSet(id, 0);
    Hu3DParticleHookSet(id, fn_1_27CC);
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
    obj->id = id;
    fn_1_3030(obj, pos);
    return obj;
}

/* Fountain destructor. */
M761_FOUNTAIN *fn_1_2A28(M761_FOUNTAIN *obj, s16 del)
{
    if (obj) {
        obj->listener.vtbl = lbl_1_data_E8;
        obj->particle->work = NULL;
        Hu3DModelKill(obj->id);
        fn_1_22E44(&obj->listener, 0);
        if (del > 0) {
            fn_1_193B0(obj);
        }
    }
    return obj;
}

/* The fountain's update: the drops move in the draw hook. */
void fn_1_2AA0(M761_FOUNTAIN *obj)
{
}

/* Start one drop of a fountain. */
void fn_1_2AA4(M761_FOUNTAIN *obj, HU3D_PARTICLE_DATA *data)
{
    M761_FountainDrop(obj, data);
}

/* Move a fountain's drops: fade in, rise and fall, fade out, and start again until stopped. */
void fn_1_2C94(M761_FOUNTAIN *obj, Mtx mtx)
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
            M761_FountainDrop(obj, data);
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

/* Start a fountain at a point, every drop at a random fade. */
void fn_1_3030(M761_FOUNTAIN *obj, HuVecF *pos)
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
        M761_FountainDrop(obj, data);
        data->color.a = fn_1_2BB08();
    }
}

/* Stop a fountain. */
void fn_1_3278(M761_FOUNTAIN *obj)
{
    obj->stop = 1;
}

/* Show a fountain in one camera. */
void fn_1_3284(M761_FOUNTAIN *obj, s32 camBit)
{
    Hu3DModelCameraSet(obj->id, camBit);
}

/* The ripple's model hook. */
void fn_1_32C0(HU3D_MODEL *model, Mtx mtx)
{
    fn_1_35D4(model->hookData, mtx);
}

/* A ripple (event id 6), drawn by its own model hook in layer 5. */
M761_RIPPLE *fn_1_32F8(M761_RIPPLE *ripple)
{
    M761_TEXHOLD *hold;

    fn_1_22D68(&ripple->listener, 6);
    fn_1_26B1C(&ripple->model, (HU3D_MODEL_HOOK)fn_1_32C0);
    ripple->listener.vtbl = lbl_1_data_D8;
    ripple->active = 0;
    ripple->time = 0.0f;
    ripple->alpha = 0.0f;
    ripple->enabled = 0;
    hold = M761_TexHold();
    ripple->anim = ((ANIMDATA **)hold->anims.data)[4];
    fn_1_27424(&ripple->model, ripple);
    fn_1_27278(&ripple->model, 5);
    fn_1_272B0(&ripple->model, 1);
    return ripple;
}

/* Destructor of a hook model. */
M761_MODEL *fn_1_33D4(M761_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            fn_1_26E9C(model, -1);
        }
        if (del > 0) {
            fn_1_193B0(model);
        }
    }
    return model;
}

/* Ripple destructor. */
M761_RIPPLE *fn_1_3434(M761_RIPPLE *ripple, s16 del)
{
    if (ripple) {
        ripple->listener.vtbl = lbl_1_data_D8;
        if (&ripple->model && &ripple->model) {
            fn_1_26E9C(&ripple->model, -1);
        }
        fn_1_22E44(&ripple->listener, 0);
        if (del > 0) {
            fn_1_193B0(ripple);
        }
    }
    return ripple;
}

/* Start a ripple a little below a point, if ripples are on. */
void fn_1_34BC(M761_RIPPLE *ripple, HuVecF *pos, HuVecF *rot)
{
    if (ripple->enabled) {
        ripple->pos.x = pos->x;
        ripple->pos.y = pos->y;
        ripple->pos.z = pos->z;
        ripple->pos.y -= 20.0f;
        ripple->rot.x = rot->x;
        ripple->rot.y = rot->y;
        ripple->rot.z = rot->z;
        ripple->alpha = 1.0f;
        ripple->active = 1;
    }
}

/* Show a ripple in one camera. */
void fn_1_352C(M761_RIPPLE *ripple, s32 camBit)
{
    fn_1_272B0(&ripple->model, camBit);
}

/* Turn ripples on. */
void fn_1_3564(M761_RIPPLE *ripple)
{
    ripple->enabled = 1;
}

/* Set a ripple's strength. */
void fn_1_3570(M761_RIPPLE *ripple, float alpha)
{
    ripple->alpha = alpha;
}

/* Ripple update: a ripple lasts one second. */
void fn_1_3578(M761_RIPPLE *ripple)
{
    if (ripple->active) {
        ripple->time += 0.016666666666666666;
        if (ripple->time >= 1.0f) {
            ripple->time = 0.0f;
            ripple->active = 0;
        }
    }
}

/* Draw a ripple: a flat textured square that grows, rises and fades over its second. */
void fn_1_35D4(M761_RIPPLE *ripple, Mtx mtx)
{
    float alpha;
    float rise;
    float scale;
    Mtx trans;
    Mtx scl;
    Mtx rot;
    GXColor color;

    if (!ripple->enabled || !ripple->active) {
        return;
    }
    alpha = (255.0f * (1.0f - ripple->time)) * ripple->alpha;
    if (alpha <= 0.0f) {
        return;
    }
    rise = 1.5f * (100.0f * ripple->time);
    PSMTXTrans(trans, ripple->pos.x, ripple->pos.y, ripple->pos.z + rise);
    scale = 1.0f + 1.5f * ripple->time;
    PSMTXScale(scl, scale, 1.0f, scale);
    PSMTXRotRad(rot, 'y', 0.017453292f * ripple->rot.y);
    PSMTXConcat(mtx, trans, trans);
    PSMTXConcat(trans, rot, rot);
    PSMTXConcat(rot, scl, scl);
    GXLoadPosMtxImm(scl, GX_PNMTX0);
    HuSprTexLoad(ripple->anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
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
    color = lbl_1_rodata_10C;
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
    GXPosition3f32(-80.0f, 0.0f, -80.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(80.0f, 0.0f, -80.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(80.0f, 0.0f, 80.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(-80.0f, 0.0f, 80.0f);
    GXTexCoord2f32(0.0f, 0.0f);
}

/* The wake's model hook. */
void fn_1_3B00(HU3D_MODEL *model, Mtx mtx)
{
    fn_1_3DC0(model->hookData, mtx);
}

/* A wake (event id 6), drawn by its own model hook in layer 5. */
M761_WAKE *fn_1_3B38(M761_WAKE *wake)
{
    M761_TEXHOLD *hold;

    fn_1_22D68(&wake->listener, 6);
    fn_1_26B1C(&wake->model, (HU3D_MODEL_HOOK)fn_1_3B00);
    wake->listener.vtbl = lbl_1_data_C8;
    wake->size = 80.0f;
    wake->active = 0;
    wake->time = 0.0f;
    wake->alpha = 0.0f;
    wake->enabled = 0;
    hold = M761_TexHold();
    wake->anim = ((ANIMDATA **)hold->anims.data)[4];
    fn_1_27424(&wake->model, wake);
    fn_1_27278(&wake->model, 5);
    fn_1_272B0(&wake->model, 1);
    return wake;
}

/* Wake destructor. */
M761_WAKE *fn_1_3C24(M761_WAKE *wake, s16 del)
{
    if (wake) {
        wake->listener.vtbl = lbl_1_data_C8;
        if (&wake->model && &wake->model) {
            fn_1_26E9C(&wake->model, -1);
        }
        fn_1_22E44(&wake->listener, 0);
        if (del > 0) {
            fn_1_193B0(wake);
        }
    }
    return wake;
}

/* Start a wake a little below a point, if wakes are on. */
void fn_1_3CAC(M761_WAKE *wake, HuVecF *pos, HuVecF *rot, float alpha)
{
    if (wake->enabled) {
        wake->pos.x = pos->x;
        wake->pos.y = pos->y;
        wake->pos.z = pos->z;
        wake->pos.y -= 20.0f;
        wake->rot.x = rot->x;
        wake->rot.y = rot->y;
        wake->rot.z = rot->z;
        wake->alpha = alpha;
        wake->active = 1;
    }
}

/* Show a wake in one camera. */
void fn_1_3D10(M761_WAKE *wake, s32 camBit)
{
    fn_1_272B0(&wake->model, camBit);
}

/* Set a wake's size. */
void fn_1_3D48(M761_WAKE *wake, float size)
{
    wake->size = size;
}

/* Turn wakes on. */
void fn_1_3D50(M761_WAKE *wake)
{
    wake->enabled = 1;
}

/* Set a wake's strength. */
void fn_1_3D5C(M761_WAKE *wake, float alpha)
{
    wake->alpha = alpha;
}

/* Wake update: a wake lasts one second. */
void fn_1_3D64(M761_WAKE *wake)
{
    if (wake->active) {
        wake->time += 0.016666666666666666;
        if (wake->time >= 1.0f) {
            wake->time = 0.0f;
            wake->active = 0;
        }
    }
}

/* Draw a wake: a flat textured square of the wake's size that grows, rises and fades over its second. */
void fn_1_3DC0(M761_WAKE *wake, Mtx mtx)
{
    float alpha;
    float rise;
    float scale;
    float size;
    Mtx trans;
    Mtx scl;
    Mtx rot;
    GXColor color;

    if (!wake->enabled || !wake->active) {
        return;
    }
    alpha = (255.0f * (1.0f - wake->time)) * wake->alpha;
    if (alpha <= 0.0f) {
        return;
    }
    rise = 100.0f * wake->time;
    PSMTXTrans(trans, wake->pos.x, wake->pos.y, wake->pos.z + rise);
    scale = 1.0f + 1.5f * wake->time;
    PSMTXScale(scl, scale, 1.0f, scale);
    PSMTXRotRad(rot, 'y', 0.017453292f * wake->rot.y);
    PSMTXConcat(mtx, trans, trans);
    PSMTXConcat(trans, rot, rot);
    PSMTXConcat(rot, scl, scl);
    GXLoadPosMtxImm(scl, GX_PNMTX0);
    HuSprTexLoad(wake->anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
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
    color = lbl_1_rodata_120;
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
    size = wake->size;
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

/* The rings' model hook. */
void fn_1_42A0(HU3D_MODEL *model, Mtx mtx)
{
    fn_1_454C(model->hookData, mtx);
}

/* Rings (event id 6) at a point, each a third of a cycle behind the last. */
M761_RINGS *fn_1_42D8(M761_RINGS *rings, s32 kind, HuVecF *pos, HuVecF *rot, HuVecF *scale)
{
    M761_TEXHOLD *hold;
    s32 i;

    fn_1_22D68(&rings->listener, 6);
    fn_1_26B1C(&rings->model, (HU3D_MODEL_HOOK)fn_1_42A0);
    rings->listener.vtbl = lbl_1_data_B8;
    rings->pos = *pos;
    rings->rot = *rot;
    rings->scale = *scale;
    rings->kind = kind;
    hold = M761_TexHold();
    rings->anim = ((ANIMDATA **)hold->anims.data)[4];
    fn_1_27424(&rings->model, rings);
    fn_1_27278(&rings->model, 5);
    fn_1_272B0(&rings->model, 1);
    for (i = 0; i < 3; i++) {
        rings->phase[i] = 0.33333334f * i;
    }
    return rings;
}

/* Rings destructor. */
M761_RINGS *fn_1_4438(M761_RINGS *rings, s16 del)
{
    if (rings) {
        rings->listener.vtbl = lbl_1_data_B8;
        if (&rings->model && &rings->model) {
            fn_1_26E9C(&rings->model, -1);
        }
        fn_1_22E44(&rings->listener, 0);
        if (del > 0) {
            fn_1_193B0(rings);
        }
    }
    return rings;
}

/* Rings update: each ring takes a second to spread out. */
void fn_1_44C0(M761_RINGS *rings)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        rings->phase[i] += 0.016666666666666666;
        if (rings->phase[i] > 1.0f) {
            rings->phase[i] -= 1.0f;
        }
    }
}

/* Draw the rings: three textured squares that grow, drift back and fade. */
void fn_1_454C(M761_RINGS *rings, Mtx mtx)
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
        color = lbl_1_rodata_128;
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

/* The spout's particle hook: move the drops. */
void fn_1_4A08(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M761_SPOUT *spout = particle->work;
    fn_1_4E18(spout, mtx);
}

/* A spout: a particle model of 64 drops. */
M761_SPOUT *fn_1_4A4C(M761_SPOUT *spout)
{
    M761_TEXHOLD *hold;
    s16 id;

    spout->active = 0;
    spout->stop = 0;
    hold = M761_TexHold();
    spout->anim = ((ANIMDATA **)hold->anims.data)[6];
    id = Hu3DParticleCreate(spout->anim, 64);
    spout->particle = Hu3DData[id].hookData;
    spout->particle->work = spout;
    Hu3DParticleHookSet(id, fn_1_4A08);
    Hu3DParticleColSet(id, 0xE0, 0xFF, 0x90);
    Hu3DParticleTPLvlSet(id, 0.0f);
    Hu3DParticleBlendModeSet(id, 0);
    Hu3DParticleHookSet(id, fn_1_4A08);
    Hu3DModelLayerSet(id, 5);
    Hu3DModelCameraSet(id, 1);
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

/* Spout destructor. */
M761_SPOUT *fn_1_4C20(M761_SPOUT *spout, s16 del)
{
    if (spout) {
        spout->particle->work = NULL;
        Hu3DModelKill(spout->id);
        if (del > 0) {
            fn_1_193B0(spout);
        }
    }
    return spout;
}

/* Start one drop of a spout. */
void fn_1_4C80(M761_SPOUT *spout, HU3D_PARTICLE_DATA *data)
{
    M761_SpoutDrop(spout, data);
}

/* Move a spout's drops: each fades in, falls and fades out, then starts again until the spout is
   stopped; when no drop is left the model is hidden. */
void fn_1_4E18(M761_SPOUT *spout, Mtx mtx)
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
            M761_SpoutDrop(spout, data);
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

/* Start a spout at a point. */
void fn_1_5154(M761_SPOUT *spout, HuVecF *pos)
{
    spout->pos.x = pos->x;
    spout->pos.y = pos->y;
    spout->pos.z = pos->z;
    spout->active = 1;
    spout->stop = 0;
    Hu3DModelAttrReset(spout->id, HU3D_ATTR_DISPOFF);
}

/* Set a spout's drift. */
void fn_1_51BC(M761_SPOUT *spout, HuVecF *drift)
{
    spout->drift.x = drift->x;
    spout->drift.y = drift->y;
    spout->drift.z = drift->z;
}

/* Start a spout at a point, every drop at a random fade. */
void fn_1_51D8(M761_SPOUT *spout, HuVecF *pos)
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
        M761_SpoutDrop(spout, data);
        data->color.a = fn_1_2BB08();
    }
}

/* Stop a spout. */
void fn_1_53C8(M761_SPOUT *spout)
{
    spout->stop = 1;
}

/* Show a spout in one camera. */
void fn_1_53D4(M761_SPOUT *spout, s32 camBit)
{
    Hu3DModelCameraSet(spout->id, camBit);
}

/* The marker's model hook. */
void fn_1_5410(HU3D_MODEL *model, Mtx mtx)
{
    fn_1_56E4(model->hookData, mtx);
}

/* A marker (event id 6) of a given size, in a given camera and layer. */
M761_MARKER *fn_1_5448(M761_MARKER *marker, s32 camBit, float size, s32 layer)
{
    M761_TEXHOLD *hold;

    fn_1_22D68(&marker->listener, 6);
    fn_1_26B1C(&marker->model, (HU3D_MODEL_HOOK)fn_1_5410);
    marker->listener.vtbl = lbl_1_data_A8;
    marker->size = size;
    marker->alpha = 1.0f;
    hold = M761_TexHold();
    marker->anim = ((ANIMDATA **)hold->anims.data)[5];
    fn_1_26F1C(&marker->model, 1);
    fn_1_26EE4(&marker->model, 0x4000);
    marker->pos.x = 0.0f;
    marker->pos.y = 0.0f;
    marker->pos.z = 0.0f;
    fn_1_27424(&marker->model, marker);
    fn_1_27278(&marker->model, layer);
    fn_1_272B0(&marker->model, camBit);
    return marker;
}

/* Marker destructor. */
M761_MARKER *fn_1_5568(M761_MARKER *marker, s16 del)
{
    if (marker) {
        marker->listener.vtbl = lbl_1_data_A8;
        if (&marker->model && &marker->model) {
            fn_1_26E9C(&marker->model, -1);
        }
        fn_1_22E44(&marker->listener, 0);
        if (del > 0) {
            fn_1_193B0(marker);
        }
    }
    return marker;
}

/* Move a marker. */
void fn_1_55F0(M761_MARKER *marker, HuVecF *pos)
{
    marker->pos.x = pos->x;
    marker->pos.y = pos->y;
    marker->pos.z = pos->z;
}

/* Show a marker in one camera. */
void fn_1_560C(M761_MARKER *marker, s32 camBit)
{
    fn_1_272B0(&marker->model, camBit);
}

/* Set a marker's strength. */
void fn_1_5644(M761_MARKER *marker, float alpha)
{
    marker->alpha = alpha;
}

/* Put a marker in a layer. */
void fn_1_564C(M761_MARKER *marker, s32 layer)
{
    fn_1_27278(&marker->model, layer);
}

/* The marker's update: nothing to do. */
void fn_1_5684(M761_MARKER *marker)
{
}

/* Hide or show a marker. */
void fn_1_5688(M761_MARKER *marker, u8 hide)
{
    if (hide == 1) {
        fn_1_26F1C(&marker->model, 1);
    }
    else {
        fn_1_26EE4(&marker->model, 1);
    }
}

/* Set a marker's size. */
void fn_1_56DC(M761_MARKER *marker, float size)
{
    marker->size = size;
}

/* Draw a marker: a flat textured square over its point, shaded by its color and strength. */
void fn_1_56E4(M761_MARKER *marker, Mtx mtx)
{
    Mtx m;
    GXColor color;
    float size;

    PSMTXTrans(m, marker->pos.x, marker->pos.y, marker->pos.z);
    PSMTXConcat(mtx, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    HuSprTexLoad(marker->anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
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
    color = lbl_1_rodata_12C;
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

/* Hook listener base destructor. */
M761_HOOKBASE *fn_1_5ACC(M761_HOOKBASE *obj, s16 del)
{
    if (obj) {
        obj->listener.vtbl = lbl_1_data_11C;
        obj->hook.vtbl = lbl_1_data_11C + 4;
        fn_1_25350(&obj->hook, 0);
        fn_1_22E44(&obj->listener, 0);
        if (del > 0) {
            fn_1_193B0(obj);
        }
    }
    return obj;
}

/* The hook listener base destructor, called through the hook. */
asm void fn_1_5B4C(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_5ACC
}

/* The matrix object's draw hook, called through the hook. */
asm void fn_1_5B54(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_14D4
}

/* The matrix object's destructor, called through the hook. */
asm void fn_1_5B5C(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_142C
}

/* Load a sprite animation and keep it in memory. */
ANIMDATA *fn_1_5B64(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    HuSprAnimLock(anim);
    return anim;
}

/* The texture holder: loads the game's seven sprite animations and listens on channels 0 and 2. */
M761_TEXHOLD *fn_1_5BB0(M761_TEXHOLD *hold)
{
    ANIMDATA *anim;

    lbl_1_bss_10 = hold;
    fn_1_1D834(&hold->recv);
    hold->recv.vtbl = lbl_1_data_140;
    M761_VecInit(&hold->anims);
    M761_VecInit(&hold->models);
    M761_VecInit(&hold->unk1C);
    M761_VecInit(&hold->unk28);
    anim = M761_AnimRead(0x8B0006);
    fn_1_6E14(&hold->anims, (u32 *)hold->anims.data + hold->anims.size, 1, (u32 *)&anim);
    anim = M761_AnimRead(0x8B0008);
    fn_1_6E14(&hold->anims, (u32 *)hold->anims.data + hold->anims.size, 1, (u32 *)&anim);
    anim = M761_AnimRead(0x8B0007);
    fn_1_6E14(&hold->anims, (u32 *)hold->anims.data + hold->anims.size, 1, (u32 *)&anim);
    anim = M761_AnimRead(0x8B0009);
    fn_1_6E14(&hold->anims, (u32 *)hold->anims.data + hold->anims.size, 1, (u32 *)&anim);
    anim = M761_AnimRead(0x8B000A);
    fn_1_6E14(&hold->anims, (u32 *)hold->anims.data + hold->anims.size, 1, (u32 *)&anim);
    anim = M761_AnimRead(0x8B000B);
    fn_1_6E14(&hold->anims, (u32 *)hold->anims.data + hold->anims.size, 1, (u32 *)&anim);
    anim = M761_AnimRead(0x8B000C);
    fn_1_6E14(&hold->anims, (u32 *)hold->anims.data + hold->anims.size, 1, (u32 *)&anim);
    fn_1_1D93C(&hold->recv, 0);
    fn_1_1D93C(&hold->recv, 2);
    return hold;
}

/* Vector destructor. */
M761_VECTOR *fn_1_5F88(M761_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M761_VecData(vec)) {
            M761_VecFree(vec);
        }
        if (del > 0) {
            fn_1_193B0(vec);
        }
    }
    return vec;
}

/* Vector destructor. */
M761_VECTOR *fn_1_601C(M761_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M761_VecData(vec)) {
            M761_VecFree(vec);
        }
        if (del > 0) {
            fn_1_193B0(vec);
        }
    }
    return vec;
}

/* Destructor of a list of models. */
M761_VECTOR *fn_1_60A8(M761_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_777C(vec, 0);
        }
        if (del > 0) {
            fn_1_193B0(vec);
        }
    }
    return vec;
}

/* Destructor of a list of models. */
M761_VECTOR *fn_1_6108(M761_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_777C(vec, 0);
        if (del > 0) {
            fn_1_193B0(vec);
        }
    }
    return vec;
}

/* Vector destructor. */
M761_VECTOR *fn_1_6160(M761_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M761_VecData(vec)) {
            M761_VecFree(vec);
        }
        if (del > 0) {
            fn_1_193B0(vec);
        }
    }
    return vec;
}

/* Vector destructor. */
M761_VECTOR *fn_1_61F4(M761_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M761_VecData(vec)) {
            M761_VecFree(vec);
        }
        if (del > 0) {
            fn_1_193B0(vec);
        }
    }
    return vec;
}

/* Vector destructor. */
M761_VECTOR *fn_1_6280(M761_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M761_VecData(vec)) {
            M761_VecFree(vec);
        }
        if (del > 0) {
            fn_1_193B0(vec);
        }
    }
    return vec;
}

/* Vector destructor. */
M761_VECTOR *fn_1_6314(M761_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M761_VecData(vec)) {
            M761_VecFree(vec);
        }
        if (del > 0) {
            fn_1_193B0(vec);
        }
    }
    return vec;
}

/* Texture holder destructor: kill the animations, delete the models and free the lists. */
M761_TEXHOLD *fn_1_63A0(M761_TEXHOLD *hold, s16 del)
{
    void (*kill)(ANIMDATA *);
    ANIMDATA **it;
    ANIMDATA **end;

    if (hold) {
        hold->recv.vtbl = lbl_1_data_140;
        kill = HuSprAnimKill;
        end = (ANIMDATA **)hold->anims.data + hold->anims.size;
        for (it = (ANIMDATA **)hold->anims.data; it != end; it++) {
            kill(*it);
        }
        fn_1_78C0(&hold->models);
        if (&hold->unk28 && &hold->unk28 && &hold->unk28 && M761_VecData(&hold->unk28)) {
            M761_VecFree(&hold->unk28);
        }
        if (&hold->unk1C && &hold->unk1C) {
            fn_1_777C(&hold->unk1C, 0);
        }
        if (&hold->models && &hold->models && &hold->models && M761_VecData(&hold->models)) {
            M761_VecFree(&hold->models);
        }
        if (&hold->anims && &hold->anims && &hold->anims && M761_VecData(&hold->anims)) {
            M761_VecFree(&hold->anims);
        }
        fn_1_1D850(&hold->recv, 0);
        if (hold) {
            lbl_1_bss_10 = NULL;
        }
        if (del > 0) {
            fn_1_193B0(hold);
        }
    }
    return hold;
}

/* Make the stage camera. */
void fn_1_65A0(M761_TEXHOLD *hold)
{
    void *obj = fn_1_192B0(0x6C);
    if (obj) {
        obj = fn_1_A81C(obj);
    }
}

/* Make the team list. */
void fn_1_65E4(M761_TEXHOLD *hold)
{
    void *obj = fn_1_192B0(8);
    if (obj) {
        obj = fn_1_900C(obj);
    }
}

/* Make the stage: the background color and fog, the stage and water models, the pool and its edge. */
void fn_1_6628(M761_TEXHOLD *hold)
{
    M761_MODEL *model;
    M761_MODEL *water;
    void *obj;

    Hu3DBGColorSet(0, 0, 0);
    Hu3DFogSet(2800.0f, 12000.0f, 0xFF, 0xFF, 0xFF);
    model = fn_1_192B0(sizeof(M761_MODEL));
    if (model) {
        model = fn_1_26A38(model, 0x8B0001);
    }
    fn_1_27278(model, 0);
    fn_1_272B0(model, 1);
    fn_1_6E14(&hold->models, (u32 *)hold->models.data + hold->models.size, 1, (u32 *)&model);
    water = fn_1_192B0(sizeof(M761_MODEL));
    if (water) {
        water = fn_1_26A38(water, 0x8B0002);
    }
    fn_1_27278(water, 5);
    fn_1_272B0(water, 1);
    fn_1_26EE4(water, 0x4000);
    fn_1_6E14(&hold->models, (u32 *)hold->models.data + hold->models.size, 1, (u32 *)&water);
    obj = fn_1_192B0(0x4C);
    if (obj) {
        obj = fn_1_BB1C(obj);
    }
    obj = fn_1_192B0(0x24);
    if (obj) {
        obj = fn_1_C084(obj, 0);
    }
}

/* Make the two players, in the order the teams are drawn. */
void fn_1_67B8(M761_TEXHOLD *hold)
{
    s32 order[2];
    s32 i;

    fn_1_1403C(order);
    for (i = 0; i < 2; i++) {
        void *obj = fn_1_192B0(sizeof(M761_GPLAYER));
        if (obj) {
            obj = fn_1_CC30(obj, i, order);
        }
    }
}

/* Make the ball, the score board and the camera for the opening shot. */
void fn_1_6828(M761_TEXHOLD *hold)
{
    void *obj;
    HuVecF pos;
    HuVecF rot;

    obj = fn_1_192B0(0x2C);
    if (obj) {
        obj = fn_1_9624(obj);
    }
    obj = fn_1_192B0(0x20);
    if (obj) {
        obj = fn_1_1023C(obj);
    }
    pos = lbl_1_rodata_144;
    rot = lbl_1_rodata_150;
    obj = fn_1_192B0(0x60);
    if (obj) {
        obj = fn_1_837C(obj, &pos, &rot);
    }
}

/* Put a fountain and rings at each fountain point of the stage's point model (one per camera
   side), then delete that model; also keep the three target points and their sizes. */
void fn_1_6904(M761_TEXHOLD *hold)
{
    M761_MODEL *model;
    HSF_DATA *hsf;
    HSF_OBJECT *obj;
    s32 i;
    s32 j;
    s32 k;
    HuVecF pos;
    HuVecF scale;
    HuVecF rot;
    HuVecF points[3] = { { 700.0f, 0.0f, 40.0f }, { 685.0f, 0.0f, -77.0f }, { -700.0f, 0.0f, 900.0f } };
    float sizes[3] = { 35.0f, 35.0f, 150.0f };

    model = fn_1_192B0(sizeof(M761_MODEL));
    if (model) {
        model = fn_1_26A38(model, 0x8B0004);
    }
    hsf = Hu3DData[model->id].hsf;
    obj = hsf->object;
    for (i = 0; i < hsf->objectNum; i++, obj++) {
        if (obj->mesh.base.pos.x == lbl_1_rodata_18C[0] && obj->mesh.base.pos.z == lbl_1_rodata_18C[0]) {
            continue;
        }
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
            void *fountain = fn_1_192B0(sizeof(M761_FOUNTAIN));
            void *rings;
            if (fountain) {
                fountain = fn_1_2810(fountain, j, &pos, &scale, &rot);
            }
            rings = fn_1_192B0(sizeof(M761_RINGS));
            if (rings) {
                rings = fn_1_42D8(rings, j, &pos, &rot, &scale);
            }
        }
    }
    if (model) {
        if (model) {
            fn_1_26E9C(model, -1);
        }
        fn_1_193B0(model);
    }
    for (k = 0; k < 3; k++) {
        fn_1_71CC(&hold->unk1C, (HuVecF *)hold->unk1C.data + hold->unk1C.size, 1, &points[k]);
        fn_1_6E14(&hold->unk28, (u32 *)hold->unk28.data + hold->unk28.size, 1, (u32 *)&sizes[k]);
    }
}

/* One of the stage's target points. */
HuVecF fn_1_6C4C(M761_TEXHOLD *hold, s32 i)
{
    HuVecF *p = (HuVecF *)hold->unk1C.data + i;
    return *p;
}

/* The size of one of the stage's target points. */
float fn_1_6C90(M761_TEXHOLD *hold, s32 i)
{
    float *p = (float *)hold->unk28.data + i;
    return *p;
}

/* How many target points the stage has. */
s32 fn_1_6CCC(M761_TEXHOLD *hold)
{
    return hold->unk1C.size;
}

/* Nothing to make here. */
void fn_1_6CE8(M761_TEXHOLD *hold)
{
}

/* Nothing to make here. */
void fn_1_6CEC(M761_TEXHOLD *hold)
{
}

/* Texture holder events: 0 and 2 are handled below, 1 does nothing. */
void fn_1_6CF0(M761_TEXHOLD *hold, M761_EVMSG *msg)
{
    switch (msg->ch) {
        case 0:
            fn_1_6D68(hold, msg);
            break;
        case 1:
            break;
        case 2:
            fn_1_6D6C(hold, msg);
            break;
    }
}

/* The texture holder's event 0: nothing to do. */
void fn_1_6D68(M761_TEXHOLD *hold, M761_EVMSG *msg)
{
}

/* The texture holder's events 1 and 2: read the message's value, which is not used. */
void fn_1_6D6C(M761_TEXHOLD *hold, M761_EVMSG *msg)
{
    if (msg->p1 == 0) {
        s32 value = msg->p2;
    }
}

/* Vector destructor. */
M761_VECTOR *fn_1_6D90(M761_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M761_VecData(vec)) {
            M761_VecFree(vec);
        }
        if (del > 0) {
            fn_1_193B0(vec);
        }
    }
    return vec;
}

/* vector<u32>::insert(pos, n, value). */
void fn_1_6E14(M761_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M761_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}

/* vector<HuVecF>::insert(pos, n, value). */
void fn_1_71CC(M761_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    M761_VectorInsert(vec, pos, num, value, sizeof(HuVecF), 0x15555555);
}

/* vector<HuVecF> destructor. */
M761_VECTOR *fn_1_777C(M761_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_7808(vec);
        if (M761_VecData(vec)) {
            M761_VecFree(vec);
        }
        if (del > 0) {
            fn_1_193B0(vec);
        }
    }
    return vec;
}

/* vector<HuVecF>::clear. */
void fn_1_7808(M761_VECTOR *vec)
{
    HuVecF *first = vec->data;
    HuVecF *p;

    for (p = first + vec->size; p > first;) {
        HuVecF *elem = --p;
    }
    vec->size = 0;
}

/* Destructor of the texture holder's holder. */
M761_TEXHOLD **fn_1_7864(M761_TEXHOLD **owner, s16 del)
{
    if (owner) {
        lbl_1_bss_10 = NULL;
        if (del > 0) {
            fn_1_193B0(owner);
        }
    }
    return owner;
}

/* Delete every model in a list and empty it. */
void fn_1_78C0(M761_VECTOR *vec)
{
    M761_MODEL **p = M761_VecData(vec);
    M761_MODEL **end = (M761_MODEL **)M761_VecData(vec) + vec->size;
    M761_MODEL *model;

    while (p != end) {
        model = *p++;
        if (model) {
            if (model) {
                fn_1_26E9C(model, -1);
            }
            fn_1_193B0(model);
        }
    }
    vec->size = 0;
}

/* The game: makes the world, a 30 second timer, and sets up random numbers and the sound range. */
M761_GAME *fn_1_795C(M761_GAME *game)
{
    M761_WORLD *world;

    fn_1_25DE4(&game->core);
    fn_1_2C778(&game->thread, 0x10000);
    game->core.vtbl = lbl_1_data_188;
    game->thread.vtbl = lbl_1_data_188 + 6;
    world = fn_1_192B0(sizeof(M761_WORLD));
    if (world) {
        fn_1_1D108(&world->events);
        fn_1_22EB0(&world->man);
        fn_1_5BB0(&world->hold);
    }
    game->world = world;
    game->winner = -1;
    fn_1_2CE20(&game->timer, 0);
    fn_1_2CF0C(&game->timer, fn_1_8330(30), 0, 0);
    fn_1_2CFC4(&game->timer, 1, 0);
    fn_1_2BAD8(OSGetTick());
    fn_1_15314(1, 0x30, 0x50, 1.2f);
    fn_1_152E4(0x68, 0x7F, 4000.0f, 1.0f);
    return game;
}

/* Delete the game. */
M761_GAME *fn_1_7A88(M761_GAME *game, s16 del)
{
    M761_WORLD *world;

    if (game) {
        game->core.vtbl = lbl_1_data_188;
        game->thread.vtbl = lbl_1_data_188 + 6;
        fn_1_2CEB8(&game->timer, -1);
        if (&game->world) {
            world = game->world;
            if (world) {
                fn_1_63A0(&world->hold, -1);
                fn_1_22FC0(&world->man, -1);
                fn_1_1D1DC(&world->events, -1);
                fn_1_193B0(world);
            }
        }
        fn_1_2C7F4(&game->thread, 0);
        fn_1_25E68(&game->core, 0);
        if (del > 0) {
            fn_1_193B0(game);
        }
    }
    return game;
}

/* Make everything in the game, through the texture holder. */
void fn_1_7B60(M761_GAME *game)
{
    M761_TEXHOLD *hold = M761_TexHold();

    fn_1_65E4(hold);
    fn_1_65A0(hold);
    fn_1_6628(hold);
    fn_1_6828(hold);
    fn_1_67B8(hold);
    fn_1_6904(hold);
    fn_1_6CE8(hold);
    fn_1_6CEC(hold);
}

/* End the game: stop its thread and clear the events and objects. */
void fn_1_7BE8(M761_GAME *game)
{
    fn_1_2C8A0(&game->thread, 0);
    fn_1_1D2E0();
    fn_1_23474();
}

/* The game's flow: the opening, the start, play until the time is up or a team scores,
   the finish and the result. */
void fn_1_7C20(M761_GAME *game)
{
    s32 i;
    s32 se;
    s32 stream;
    M761_STAGECAM *cam;
    s32 j;

    fn_1_26700();
    se = fn_1_15294(0x6B7);
    fn_1_1DC54(0, 0, 0.0f);
    for (i = 0; i < fn_1_831C(4.0); i++) {
        fn_1_2C924(&game->thread, 0);
    }
    fn_1_1DC54(0, 1, 0.0f);
    cam = lbl_1_bss_18;
    while (!cam->opened) {
        fn_1_2C924(&game->thread, 0);
    }
    stream = HuAudBGMPlay(0x3A);
    fn_1_26364();
    fn_1_1DC54(0, 2, 0.0f);
    while (!fn_1_26424()) {
        fn_1_2C924(&game->thread, 0);
    }
    fn_1_1DC54(0, 3, 0.0f);
    fn_1_2D0B4(&game->timer, 1);
    while (!fn_1_7ED8(game)) {
        fn_1_2C924(&game->thread, 0);
    }
    fn_1_80DC(game);
    HuAudSStreamFadeOut(stream, 1000);
    fn_1_1DC54(0, 4, 0.0f);
    fn_1_263C4();
    fn_1_2D168(&game->timer);
    for (j = 0; j < fn_1_8330(2); j++) {
        fn_1_2C924(&game->thread, 0);
    }
    while (!fn_1_81C8(game)) {
        fn_1_2C924(&game->thread, 0);
    }
    fn_1_26780(game ? &game->thread : NULL);
    fn_1_1D990(0, 5, (s32)&game->winner, 0.0f);
    fn_1_267E0(game ? &game->thread : NULL);
    HuAudJinglePlay(game->winner == -1 ? 0x6A : 0x68);
    fn_1_1D990(0, 6, (s32)&game->winner, 0.0f);
    fn_1_264A0();
    while (!fn_1_26424()) {
        fn_1_2C924(&game->thread, 0);
    }
    fn_1_152BC(se);
    fn_1_26758();
    while (TRUE) {
        fn_1_2C924(&game->thread, -1);
    }
}

/* Is play over: has a player scored, or is the time up? */
u8 fn_1_7ED8(M761_GAME *game)
{
    M761_VECTOR players;
    s32 n;
    u8 over;
    s32 i;

    M761_VecInit(&players);
    fn_1_239B4(2, &players);
    n = players.size;
    over = FALSE;
    for (i = 0; i < n; i++) {
        M761_GPLAYER *gp = ((M761_GPLAYER **)players.data)[i];
        if (fn_1_FFC0(gp)) {
            over = TRUE;
        }
    }
    if (fn_1_2D200(&game->timer)) {
        over = TRUE;
    }
    if (players.data) {
        fn_1_193B0(players.data);
    }
    return over;
}

/* Delete a list. */
M761_VECTOR *fn_1_7FBC(M761_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M761_VecData(vec)) {
            M761_VecFree(vec);
        }
        if (del > 0) {
            fn_1_193B0(vec);
        }
    }
    return vec;
}

/* Delete a list. */
M761_VECTOR *fn_1_8050(M761_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M761_VecData(vec)) {
            M761_VecFree(vec);
        }
        if (del > 0) {
            fn_1_193B0(vec);
        }
    }
    return vec;
}

/* Work out the winning team: the other team from the one player who was hit, or a draw. */
void fn_1_80DC(M761_GAME *game)
{
    M761_VECTOR players;
    s32 n;
    s32 hits;
    s32 hit;
    s32 i;

    M761_VecInit(&players);
    fn_1_239B4(2, &players);
    n = players.size;
    hits = 0;
    hit = 0;
    for (i = 0; i < n; i++) {
        M761_GPLAYER *gp = ((M761_GPLAYER **)players.data)[i];
        if (fn_1_FFC0(gp)) {
            hit = i;
            hits++;
        }
    }
    if (hits == 0 || hits == 2) {
        game->winner = -1;
    } else {
        game->winner = hit ^ 1;
    }
    if (players.data) {
        fn_1_193B0(players.data);
    }
}

/* Are both players done with their finish? */
u8 fn_1_81C8(M761_GAME *game)
{
    M761_VECTOR players;
    s32 n;
    u8 done;
    s32 i;

    M761_VecInit(&players);
    fn_1_239B4(2, &players);
    n = players.size;
    done = TRUE;
    for (i = 0; i < n; i++) {
        M761_GPLAYER *gp = ((M761_GPLAYER **)players.data)[i];
        if (fn_1_FF5C(gp) != 1) {
            done = FALSE;
        }
    }
    if (players.data) {
        fn_1_193B0(players.data);
    }
    return done;
}

/* Nothing to do here. */
void fn_1_828C(M761_GAME *game)
{
}

/* Delete the world that an owner holds. */
M761_WORLD **fn_1_8290(M761_WORLD **owner, s16 del)
{
    M761_WORLD *world;

    if (owner) {
        world = *owner;
        if (world) {
            fn_1_63A0(&world->hold, -1);
            fn_1_22FC0(&world->man, -1);
            fn_1_1D1DC(&world->events, -1);
            fn_1_193B0(world);
        }
        if (del > 0) {
            fn_1_193B0(owner);
        }
    }
    return owner;
}

/* Seconds to frames. */
double fn_1_831C(double sec)
{
    return 60.0 * sec;
}

/* Seconds to frames. */
s32 fn_1_8330(s32 sec)
{
    return sec * 60;
}

/* Set the frame counts for this file. */
void fn_1_8338(void)
{
    lbl_1_bss_28 = 120;
    lbl_1_bss_2C = 210;
    lbl_1_bss_30 = 210;
}

/* The game's main function, called through its thread. */
asm void fn_1_836C(void)
{
    nofralloc;
    subi r3, r3, 0x30;
    b fn_1_7C20
}

/* The game's destructor, called through its thread. */
asm void fn_1_8374(void)
{
    nofralloc;
    subi r3, r3, 0x30;
    b fn_1_7A88
}

/* The host: a character by the pool with a shadow, idling until the result. */
M761_HOST *fn_1_837C(M761_HOST *host, HuVecF *pos, HuVecF *rot)
{
    M761_MARKER *shadow;

    fn_1_22D68(&host->listener, 4);
    fn_1_285D8(&host->model, 0x8B0010);
    host->listener.vtbl = lbl_1_data_20C;
    host->pos = *pos;
    host->rot = *rot;
    host->motion = -1;
    host->fixed = FALSE;
    fn_1_22098(&host->disp, 0);
    M761_Bind2(&host->disp, lbl_1_data_1B8, host, 5);
    M761_Bind2(&host->disp, lbl_1_data_1C4, host, 6);
    fn_1_26EE4(&host->model.model, 0x4000);
    fn_1_27278(&host->model.model, 7);
    fn_1_27004(&host->model.model, &host->pos);
    fn_1_27094(&host->model.model, &host->rot);
    fn_1_272B0(&host->model.model, 1);
    fn_1_28890(&host->model, (u32 *)lbl_1_rodata_1C4, 3);
    fn_1_8670(host, 0x8B0011, 1, 0.0f, 8.0f);
    shadow = fn_1_192B0(sizeof(M761_MARKER));
    if (shadow) {
        shadow = fn_1_5448(shadow, 1, 60.000004f, 0);
    }
    host->shadow = shadow;
    fn_1_55F0(host->shadow, &host->pos);
    host->time = 0.0f;
    host->wait = 1.0f + fn_1_2BBB4(5.0f);
    M761_SETSTATE(host, lbl_1_data_1D0);
    return host;
}

/* Start a host motion unless it is already playing. */
void fn_1_8670(M761_HOST *host, u32 dataNum, u8 loop, float time, float shift)
{
    M761_HostMot(host, dataNum, loop, time, shift);
}

/* Delete the host. */
M761_HOST *fn_1_86FC(M761_HOST *host, s16 del)
{
    if (host) {
        host->listener.vtbl = lbl_1_data_20C;
        fn_1_2212C(&host->disp, -1);
        fn_1_28768(&host->model, 0);
        fn_1_22E44(&host->listener, 0);
        if (del > 0) {
            fn_1_193B0(host);
        }
    }
    return host;
}

/* Update the host: run its state, turn toward the middle of the two players a tenth of the way
   each frame (until the result), and place the model. */
void fn_1_8778(M761_HOST *host)
{
    if (fn_1_19168(&host->state)) {
        M761_CALLPTMF1(host->state, host);
    }
    if (!host->fixed) {
        HuVecF mid;
        M761_TEAMS *teams;
        s32 i;
        HuVecF dir;
        float angle;
        float rotY;
        float diff;
        float turn;

        mid.x = 0.0f;
        mid.y = 0.0f;
        mid.z = 0.0f;
        teams = lbl_1_bss_C;
        for (i = 0; i < 2; i++) {
            M761_GPLAYER *gp = fn_1_90BC(teams, i);
            HuVecF pos = fn_1_FF64(gp);
            pos.y = 0.0f;
            PSVECAdd(&mid, &pos, &mid);
        }
        PSVECScale(&mid, &mid, 0.5f);
        PSVECSubtract(&mid, &host->pos, &dir);
        PSVECNormalize(&dir, &dir);
        angle = (180.0 * atan2(dir.x, dir.z)) / M_PI;
        rotY = host->rot.y;
        diff = fmod(angle - rotY, 360.0);
        if (diff < 0.0f) {
            diff += 360.0f;
        }
        if (diff > 180.0f) {
            diff -= 360.0f;
        }
        turn = fmod(rotY + 0.1f * diff, 360.0);
        if (turn < 0.0f) {
            turn += 360.0f;
        }
        host->rot.y = turn;
    }
    fn_1_27004(&host->model.model, &host->pos);
    fn_1_27094(&host->model.model, &host->rot);
}

/* Host state: do nothing. */
void fn_1_8A04(M761_HOST *host)
{
}

/* Host state: play the second motion for two seconds, then go back to idling. */
void fn_1_8A08(M761_HOST *host)
{
    host->time += 1.0 / 60.0;
    if (host->time >= 2.0f) {
        host->time = 0.0f;
        M761_HostMot(host, 0x8B0011, 1, 0.0f, 8.0f);
        M761_SETSTATE(host, lbl_1_data_1DC);
    }
}

/* Host state: idle for one to six seconds, then play the second motion. */
void fn_1_8AF8(M761_HOST *host)
{
    host->time += 1.0 / 60.0;
    if (host->time >= host->wait) {
        host->time = 0.0f;
        host->wait = 1.0f + fn_1_2BBB4(5.0f);
        M761_HostMot(host, 0x8B0012, 1, 0.0f, 8.0f);
        M761_SETSTATE(host, lbl_1_data_1E8);
    }
}

/* Result event: move the host to the front of the pool, facing the camera, and stop it turning. */
void fn_1_8C04(M761_HOST *host)
{
    HuVecF pos = lbl_1_rodata_21C;
    M761_STAGECAM *cam;
    float rotY;

    host->pos = pos;
    cam = lbl_1_bss_18;
    rotY = fn_1_AF54(cam, &host->pos);
    host->rot.x = 0.0f;
    host->rot.y = rotY;
    host->rot.z = 0.0f;
    fn_1_27004(&host->model.model, &host->pos);
    fn_1_27094(&host->model.model, &host->rot);
    fn_1_55F0(host->shadow, &host->pos);
    host->fixed = TRUE;
    M761_HostMot(host, 0x8B0011, 1, 0.0f, 0.0f);
    M761_SETSTATE(host, lbl_1_data_1F4);
}

/* Winner event: the host is sad at a draw and cheers otherwise. */
void fn_1_8D88(M761_HOST *host, M761_EVMSG *msg)
{
    s32 winner = *(s32 *)msg->p2;

    if (winner == -1) {
        M761_HostMot(host, 0x8B0013, 0, 0.0f, 8.0f);
    }
    else {
        M761_HostMot(host, 0x8B0012, 1, 0.0f, 8.0f);
    }
    M761_SETSTATE(host, lbl_1_data_200);
}

/* Register a bound member function as a handler for an event key (this file's copy). */
void fn_1_8EA4(M761_EVDISPATCH *disp, M761_BOUND *bound, s32 key)
{
    M761_PTMFHANDLER *handler = fn_1_192B0(sizeof(M761_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_94;
        handler->vtbl = lbl_1_data_21C;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_2226C(disp, (M761_EVHANDLER *)handler, key);
}

/* Member-function handler destructor (this file's copy). */
M761_PTMFHANDLER *fn_1_8F54(M761_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_21C;
        if (handler) {
            handler->vtbl = lbl_1_data_94;
        }
        if (del > 0) {
            fn_1_193B0(handler);
        }
    }
    return handler;
}

/* Member-function handler: call the bound function with the message (this file's copy). */
void fn_1_8FC0(M761_PTMFHANDLER *handler, M761_EVMSG *msg)
{
    M761_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* The team list (lbl_1_bss_C): one player for each team. */
M761_TEAMS *fn_1_900C(M761_TEAMS *teams)
{
    s32 i;

    lbl_1_bss_C = teams;
    for (i = 0; i < 2; i++) {
        teams->player[i] = NULL;
    }
    return teams;
}

/* Delete the team list. */
M761_TEAMS *fn_1_904C(M761_TEAMS *teams, s16 del)
{
    if (teams) {
        if (teams) {
            lbl_1_bss_C = NULL;
        }
        if (del > 0) {
            fn_1_193B0(teams);
        }
    }
    return teams;
}

/* Set a team's player. */
void fn_1_90B0(M761_TEAMS *teams, s32 no, M761_GPLAYER *gp)
{
    teams->player[no] = gp;
}

/* A team's player. */
M761_GPLAYER *fn_1_90BC(M761_TEAMS *teams, s32 no)
{
    return teams->player[no];
}

/* How many points a layout has (not used). */
s32 fn_1_90C8(M761_TEAMS *teams, s32 kind)
{
    return M761_LayoutNum(kind);
}

/* One point of a layout (not used). */
HuVecF fn_1_9118(M761_TEAMS *teams, s32 kind, s32 i)
{
    return M761_LayoutPoint(kind, i);
}

/* Find the first layout point at or past pos along z, and the point before it; its number, or -1
   if none (not used). */
s32 fn_1_9244(M761_TEAMS *teams, s32 kind, HuVecF *pos, HuVecF *prev, HuVecF *next)
{
    s32 num;
    s32 i;

    prev->x = prev->y = prev->z = 0.0f;
    next->x = next->y = next->z = 0.0f;
    num = M761_LayoutNum(kind);
    for (i = 0; i < num; i++) {
        *next = M761_LayoutPoint(kind, i);
        if (next->z > pos->z) {
            continue;
        }
        *prev = M761_LayoutPoint(kind, i - 1);
        return i;
    }
    return -1;
}

/* Delete the team list (a second copy, not used). */
M761_TEAMS *fn_1_95C8(M761_TEAMS *teams, s16 del)
{
    if (teams) {
        lbl_1_bss_C = NULL;
        if (del > 0) {
            fn_1_193B0(teams);
        }
    }
    return teams;
}

/* The crowd (lbl_1_bss_20): read the fan points from the crowd point model and put a fan at each. */
M761_CROWD *fn_1_9624(M761_CROWD *crowd)
{
    M761_MODEL *model;
    M761_MODEL *points;
    s16 id;
    HSF_DATA *hsf;
    HSF_OBJECT *obj;
    s32 no;
    s32 i;

    lbl_1_bss_20 = crowd;
    fn_1_22D68(&crowd->listener, 1);
    crowd->listener.vtbl = lbl_1_data_294;
    M761_VecInit(&crowd->pos);
    M761_VecInit(&crowd->rot);
    model = fn_1_192B0(sizeof(M761_MODEL));
    if (model) {
        model = fn_1_26A38(model, 0x8B0014);
    }
    crowd->model = model;
    fn_1_26EE4(crowd->model, 1);
    points = fn_1_192B0(sizeof(M761_MODEL));
    if (points) {
        points = fn_1_26A38(points, 0x8B0005);
    }
    id = points->id;
    hsf = Hu3DData[id].hsf;
    obj = hsf->object;
    no = 0;
    for (i = 0; i < hsf->objectNum; i++, obj++) {
        HuVecF pos;
        HuVecF scale;
        HuVecF rot;
        void *fan;

        if (0.0f == obj->mesh.base.pos.x && 0.0f == obj->mesh.base.pos.z) {
            continue;
        }
        pos.x = obj->mesh.base.pos.x;
        pos.y = obj->mesh.base.pos.y;
        pos.z = obj->mesh.base.pos.z;
        scale.x = obj->mesh.base.scale.x;
        scale.y = obj->mesh.base.scale.y;
        scale.z = obj->mesh.base.scale.z;
        rot.x = obj->mesh.base.rot.x;
        rot.y = obj->mesh.base.rot.y;
        rot.z = obj->mesh.base.rot.z;
        fn_1_71CC(&crowd->pos, (HuVecF *)crowd->pos.data + crowd->pos.size, 1, &pos);
        fn_1_71CC(&crowd->rot, (HuVecF *)crowd->rot.data + crowd->rot.size, 1, &rot);
        fan = fn_1_192B0(sizeof(M761_FAN));
        if (fan) {
            fan = fn_1_9A98(fan, crowd->model, no, &pos, &rot);
        }
        no++;
    }
    if (points) {
        if (points) {
            fn_1_26E9C(points, -1);
        }
        fn_1_193B0(points);
    }
    return crowd;
}

/* Delete the crowd. */
M761_CROWD *fn_1_9948(M761_CROWD *crowd, s16 del)
{
    if (crowd) {
        crowd->listener.vtbl = lbl_1_data_294;
        if (&crowd->rot && &crowd->rot) {
            fn_1_777C(&crowd->rot, 0);
        }
        if (&crowd->pos && &crowd->pos) {
            fn_1_777C(&crowd->pos, 0);
        }
        fn_1_22E44(&crowd->listener, 0);
        if (crowd) {
            lbl_1_bss_20 = NULL;
        }
        if (del > 0) {
            fn_1_193B0(crowd);
        }
    }
    return crowd;
}

/* The crowd's update: nothing. */
void fn_1_9A0C(M761_CROWD *crowd)
{
}

/* A fan point's position. */
HuVecF fn_1_9A10(M761_CROWD *crowd, s32 i)
{
    HuVecF *p = (HuVecF *)crowd->pos.data + i;
    return *p;
}

/* A fan point's rotation. */
HuVecF fn_1_9A54(M761_CROWD *crowd, s32 i)
{
    HuVecF *p = (HuVecF *)crowd->rot.data + i;
    return *p;
}

/* A fan: a copy of the crowd model with a shadow, idling until the result. */
M761_FAN *fn_1_9A98(M761_FAN *fan, M761_MODEL *model, s32 no, HuVecF *pos, HuVecF *rot)
{
    M761_MARKER *shadow;

    fn_1_22D68(&fan->listener, 4);
    fn_1_286FC(&fan->model, model);
    fan->listener.vtbl = lbl_1_data_284;
    fan->pos = *pos;
    fan->rot = *rot;
    fan->no = no;
    fan->motion = -1;
    fan->fixed = FALSE;
    fn_1_22098(&fan->disp, 0);
    M761_Bind3(&fan->disp, lbl_1_data_230, fan, 5);
    M761_Bind3(&fan->disp, lbl_1_data_23C, fan, 6);
    fn_1_26F1C(&fan->model.model, 1);
    fn_1_272B0(&fan->model.model, 1);
    fn_1_27278(&fan->model.model, 7);
    fn_1_27004(&fan->model.model, &fan->pos);
    fn_1_27094(&fan->model.model, &fan->rot);
    fn_1_28890(&fan->model, (u32 *)lbl_1_rodata_4B4, 2);
    shadow = fn_1_192B0(sizeof(M761_MARKER));
    if (shadow) {
        shadow = fn_1_5448(shadow, 1, 60.000004f, 6);
    }
    fan->shadow = shadow;
    fn_1_55F0(fan->shadow, &fan->pos);
    fn_1_5688(fan->shadow, 1);
    fan->time = 0.0f;
    fan->wait = 1.0f + fn_1_2BBB4(5.0f);
    fn_1_9DA8(fan, 0x8B0015, 1, fn_1_2BBB4(40.0f), 8.0f);
    M761_SETSTATE(fan, lbl_1_data_248);
    return fan;
}

/* Start a fan motion unless it is already playing. */
void fn_1_9DA8(M761_FAN *fan, u32 dataNum, u8 loop, float time, float shift)
{
    M761_FanMot(fan, dataNum, loop, time, shift);
}

/* Delete a fan. */
M761_FAN *fn_1_9E34(M761_FAN *fan, s16 del)
{
    if (fan) {
        fan->listener.vtbl = lbl_1_data_284;
        fn_1_2212C(&fan->disp, -1);
        fn_1_28768(&fan->model, 0);
        fn_1_22E44(&fan->listener, 0);
        if (del > 0) {
            fn_1_193B0(fan);
        }
    }
    return fan;
}

/* Update a fan: run its state, turn toward its team's player a tenth of the way each frame
   (until the result), and place the model. */
void fn_1_9EB0(M761_FAN *fan)
{
    if (fn_1_19168(&fan->state)) {
        M761_CALLPTMF1(fan->state, fan);
    }
    if (!fan->fixed) {
        M761_TEAMS *teams = lbl_1_bss_C;
        M761_GPLAYER *gp = fn_1_90BC(teams, fan->no);
        HuVecF pos = fn_1_FF64(gp);
        HuVecF dir;
        float angle;
        float rotY;
        float diff;
        float turn;

        PSVECSubtract(&pos, &fan->pos, &dir);
        angle = (180.0 * atan2(dir.x, dir.z)) / M_PI;
        rotY = fan->rot.y;
        diff = fmod(angle - rotY, 360.0);
        if (diff < 0.0f) {
            diff += 360.0f;
        }
        if (diff > 180.0f) {
            diff -= 360.0f;
        }
        turn = fmod(rotY + 0.1f * diff, 360.0);
        if (turn < 0.0f) {
            turn += 360.0f;
        }
        fan->rot.y = turn;
    }
    fn_1_27004(&fan->model.model, &fan->pos);
    fn_1_27094(&fan->model.model, &fan->rot);
}

/* Fan state: do nothing. */
void fn_1_A0B4(M761_FAN *fan)
{
}

/* Fan state: idle for one to six seconds, then cheer. */
void fn_1_A0B8(M761_FAN *fan)
{
    fan->time += 1.0 / 60.0;
    if (fan->time >= fan->wait) {
        fan->time = 0.0f;
        fan->wait = 1.0f + fn_1_2BBB4(5.0f);
        M761_FanMot(fan, 0x8B0016, 1, fn_1_2BBB4(40.0f), 8.0f);
        M761_SETSTATE(fan, lbl_1_data_254);
    }
}

/* Fan state: cheer for four seconds, then go back to idling. */
void fn_1_A1E0(M761_FAN *fan)
{
    fan->time += 1.0 / 60.0;
    if (fan->time >= 4.0f) {
        fan->time = 0.0f;
        M761_FanMot(fan, 0x8B0015, 1, fn_1_2BBB4(40.0f), 8.0f);
        M761_SETSTATE(fan, lbl_1_data_260);
    }
}

/* Result event: move the fan to its team's spot at the front, facing the camera. */
void fn_1_A2EC(M761_FAN *fan)
{
    HuVecF spots[2] = { { 1000.0f, 100.0f, 1050.0f }, { 1300.0f, 150.0f, 410.0f } };
    HuVecF *spot = &spots[fan->no];
    M761_STAGECAM *cam;
    float rotY;

    fan->pos.x = spot->x;
    fan->pos.y = spot->y;
    fan->pos.z = spot->z;
    cam = lbl_1_bss_18;
    rotY = fn_1_AF54(cam, &fan->pos);
    fan->rot.x = 0.0f;
    fan->rot.y = rotY;
    fan->rot.z = 0.0f;
    fn_1_55F0(fan->shadow, &fan->pos);
    fan->fixed = TRUE;
    M761_FanMot(fan, 0x8B0015, 1, fn_1_2BBB4(40.0f), 0.0f);
    M761_SETSTATE(fan, lbl_1_data_26C);
}

/* Winner event: the fans cheer unless it is a draw. */
void fn_1_A48C(M761_FAN *fan, M761_EVMSG *msg)
{
    s32 winner = *(s32 *)msg->p2;

    if (winner != -1) {
        M761_FanMot(fan, 0x8B0016, 1, fn_1_2BBB4(40.0f), 8.0f);
        M761_SETSTATE(fan, lbl_1_data_278);
    }
}

/* Delete the crowd (a second copy, not used). */
M761_CROWD *fn_1_A578(M761_CROWD *crowd, s16 del)
{
    if (crowd) {
        lbl_1_bss_20 = NULL;
        if (del > 0) {
            fn_1_193B0(crowd);
        }
    }
    return crowd;
}

/* Register a bound member function as a handler for an event key (this file's copy). */
void fn_1_A5D4(M761_EVDISPATCH *disp, M761_BOUND *bound, s32 key)
{
    M761_PTMFHANDLER *handler = fn_1_192B0(sizeof(M761_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_94;
        handler->vtbl = lbl_1_data_2DC;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_2226C(disp, (M761_EVHANDLER *)handler, key);
}

/* Member-function handler: call the bound function with the message (this file's copy). */
void fn_1_A684(M761_PTMFHANDLER *handler, M761_EVMSG *msg)
{
    M761_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* Member-function handler destructor (this file's copy). */
M761_PTMFHANDLER *fn_1_A6D0(M761_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_2DC;
        if (handler) {
            handler->vtbl = lbl_1_data_94;
        }
        if (del > 0) {
            fn_1_193B0(handler);
        }
    }
    return handler;
}

/* Set up the minigame: make the game and start it. */
void ObjectSetup(void)
{
    M761_GAME *game = fn_1_192B0(sizeof(M761_GAME));
    M761_GAME *p;

    if (game) {
        game = fn_1_795C(game);
    }
    p = game;
    fn_1_25F70(&p->core, 1, 0x2000);
}

/* Set the frame counts for this file. */
void fn_1_A79C(void)
{
    lbl_1_bss_40 = fn_1_8330(2);
    lbl_1_bss_44 = fn_1_831C(3.5);
    lbl_1_bss_48 = fn_1_831C(3.5);
}

/* The stage camera (lbl_1_bss_18): set up camera 1 looking down at the pool from high above, and
   listen for the start (channel 0), play (2) and result (5) events. */
M761_STAGECAM *fn_1_A81C(M761_STAGECAM *sc)
{
    HuVecF pos = { 0.0f, 1848.6187f, 1467.9708f };
    HuVecF target = { 0.0f, 0.0f, 0.0f };
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    M761_EASECAM *view;

    lbl_1_bss_18 = sc;
    fn_1_22D68(&sc->listener, 7);
    sc->listener.vtbl = lbl_1_data_350;
    sc->step = 0;
    sc->time = 0.0f;
    sc->opened = FALSE;
    fn_1_22098(&sc->disp, 0);
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 1.0f, 4000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    view = &sc->view;
    fn_1_19D58(&view->cam);
    view->pos = pos;
    view->cam.pos = view->pos;
    view->cam.up = up;
    view->target = target;
    view->cam.target = view->target;
    fn_1_19F10(&view->cam, 1);
    M761_Bind4(&sc->disp, lbl_1_data_2F0, sc, 0);
    M761_Bind4(&sc->disp, lbl_1_data_2FC, sc, 2);
    M761_Bind4(&sc->disp, lbl_1_data_308, sc, 5);
    M761_SETSTATE(sc, lbl_1_data_314);
    return sc;
}

/* Update the stage camera: run its state and apply the camera. */
void fn_1_AC40(M761_STAGECAM *sc)
{
    if (fn_1_19168(&sc->state)) {
        M761_CALLPTMF1(sc->state, sc);
    }
    fn_1_19F10(&sc->view.cam, 1);
}

/* Stage camera state: hold still. */
void fn_1_AC94(M761_STAGECAM *sc)
{
}

/* Stage camera state: the opening shot. Wait a second, ease in toward the side of the pool for
   2.5 seconds, wait a second, then ease back up to the overhead view for a second. */
void fn_1_AC98(M761_STAGECAM *sc)
{
    HuVecF sidePos = { 0.0f, 800.0f, 1300.0f };
    HuVecF sideTarget = { 0.0f, 60.000004f, 600.0f };
    HuVecF topPos = { 0.0f, 1848.6187f, 1467.9708f };
    HuVecF topTarget = { 0.0f, 0.0f, 0.0f };

    switch (sc->step) {
        case 0:
            if (sc->time < 1.0f) {
                break;
            }
            sc->time = 0.0f;
            sc->view.pos = sidePos;
            sc->view.target = sideTarget;
            sc->step++;
        case 1:
            fn_1_B30C(sc, 0.02f);
            if (sc->time < 2.5f) {
                break;
            }
            sc->time = 0.0f;
            sc->step++;
        case 2:
            if (sc->time < 1.0f) {
                break;
            }
            sc->view.pos = topPos;
            sc->view.target = topTarget;
            sc->time = 0.0f;
            sc->step++;
        case 3:
            fn_1_B30C(sc, 0.04f);
            if (sc->time < 1.0f) {
                break;
            }
            sc->step++;
    }
    sc->time += 1.0 / 60.0;
    if (sc->step >= 4) {
        sc->opened = TRUE;
        M761_SETSTATE(sc, lbl_1_data_320);
    }
}

/* Stage camera state: keep easing toward the view. */
void fn_1_AF1C(M761_STAGECAM *sc)
{
    fn_1_B30C(sc, 0.02f);
}

/* Nothing to do here. */
void fn_1_AF50(M761_STAGECAM *sc)
{
}

/* The y angle, in degrees, that faces from pos toward the camera. */
float fn_1_AF54(M761_STAGECAM *sc, HuVecF *pos)
{
    M761_CAMERA *cam = &sc->view.cam;
    HuVecF dir;

    PSVECSubtract(&cam->pos, pos, &dir);
    PSVECNormalize(&dir, &dir);
    return (180.0 * atan2(dir.x, dir.z)) / M_PI;
}

/* Start event: put the camera low at the side of the pool, aiming to ease up to the overhead
   view, and start the opening shot. */
void fn_1_AFD4(M761_STAGECAM *sc)
{
    HuVecF pos = { 216.0f, 1305.0f, 1068.0f };
    HuVecF target = { 717.0f, 25.0f, 541.0f };
    HuVecF topPos = { 0.0f, 1848.6187f, 1467.9708f };
    HuVecF topTarget = { 0.0f, 0.0f, 0.0f };
    M761_EASECAM *view = &sc->view;

    view->cam.pos = pos;
    view->pos = topPos;
    view->cam.target = target;
    view->target = topTarget;
    M761_SETSTATE(sc, lbl_1_data_32C);
}

/* Play event: keep easing toward the view. */
void fn_1_B104(M761_STAGECAM *sc)
{
    M761_SETSTATE(sc, lbl_1_data_338);
}

/* Result event: cut to the front of the pool where the host and fans stand. */
void fn_1_B148(M761_STAGECAM *sc)
{
    HuVecF pos = { 1832.0f, 700.0f, 1300.0f };
    HuVecF target = { 657.0f, -149.0f, 433.0f };
    M761_EASECAM *view = &sc->view;

    view->pos = pos;
    view->cam.pos = view->pos;
    view->target = target;
    view->cam.target = view->target;
    Hu3DCameraPerspectiveSet(1, 45.0f, 100.0f, 4000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    M761_SETSTATE(sc, lbl_1_data_344);
}

/* Ease the camera's position and target toward the view by rate. */
void fn_1_B30C(M761_STAGECAM *sc, float rate)
{
    M761_EASECAM *view = &sc->view;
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
M761_STAGECAM *fn_1_B3E4(M761_STAGECAM *sc, s16 del)
{
    if (sc) {
        sc->listener.vtbl = lbl_1_data_350;
        fn_1_2212C(&sc->disp, -1);
        fn_1_22E44(&sc->listener, 0);
        if (sc) {
            lbl_1_bss_18 = NULL;
        }
        if (del > 0) {
            fn_1_193B0(sc);
        }
    }
    return sc;
}

/* Delete the stage camera (a second copy, not used). */
M761_STAGECAM *fn_1_B46C(M761_STAGECAM *sc, s16 del)
{
    if (sc) {
        lbl_1_bss_18 = NULL;
        if (del > 0) {
            fn_1_193B0(sc);
        }
    }
    return sc;
}

/* Register a bound member function as a handler for an event key (this file's copy). */
void fn_1_B4C8(M761_EVDISPATCH *disp, M761_BOUND *bound, s32 key)
{
    M761_PTMFHANDLER *handler = fn_1_192B0(sizeof(M761_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_94;
        handler->vtbl = lbl_1_data_360;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_2226C(disp, (M761_EVHANDLER *)handler, key);
}

/* Member-function handler destructor (this file's copy). */
M761_PTMFHANDLER *fn_1_B578(M761_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_360;
        if (handler) {
            handler->vtbl = lbl_1_data_94;
        }
        if (del > 0) {
            fn_1_193B0(handler);
        }
    }
    return handler;
}

/* Member-function handler: call the bound function with the message (this file's copy). */
void fn_1_B5E4(M761_PTMFHANDLER *handler, M761_EVMSG *msg)
{
    M761_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* A screen copy: a 320x240 texture that the frame is copied to. */
M761_SCRCOPY *fn_1_B630(M761_SCRCOPY *copy)
{
    M761_ScrCopyInit(copy);
    return copy;
}

/* Delete a list. */
M761_VECTOR *fn_1_B78C(M761_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M761_VecData(vec)) {
            M761_VecFree(vec);
        }
        if (del > 0) {
            fn_1_193B0(vec);
        }
    }
    return vec;
}

/* Delete a list. */
M761_VECTOR *fn_1_B820(M761_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M761_VecData(vec)) {
            M761_VecFree(vec);
        }
        if (del > 0) {
            fn_1_193B0(vec);
        }
    }
    return vec;
}

/* Delete a screen copy: reset the texture stages it used and free its buffer. */
M761_SCRCOPY *fn_1_B8AC(M761_SCRCOPY *copy, s16 del)
{
    if (copy) {
        copy->listener.vtbl = lbl_1_data_394;
        copy->hook.vtbl = lbl_1_data_394 + 4;
        GXSetNumIndStages(0);
        GXSetTevDirect(GX_TEVSTAGE0);
        GXSetTevDirect(GX_TEVSTAGE1);
        GXSetTevDirect(GX_TEVSTAGE2);
        GXSetTexCoordScaleManually(GX_TEXCOORD0, GX_FALSE, 0, 0);
        GXSetTexCoordScaleManually(GX_TEXCOORD1, GX_FALSE, 0, 0);
        GXSetTexCoordScaleManually(GX_TEXCOORD2, GX_FALSE, 0, 0);
        if (&copy->buf && &copy->buf && &copy->buf && M761_VecData(&copy->buf)) {
            M761_VecFree(&copy->buf);
        }
        if (copy) {
            copy->listener.vtbl = lbl_1_data_11C;
            copy->hook.vtbl = lbl_1_data_11C + 4;
            fn_1_25350(&copy->hook, 0);
            fn_1_22E44(&copy->listener, 0);
        }
        if (del > 0) {
            fn_1_193B0(copy);
        }
    }
    return copy;
}

/* A screen copy's update: nothing. */
void fn_1_BA08(M761_SCRCOPY *copy)
{
}

/* Set the projection that maps the screen onto the copy, then copy the frame. */
void fn_1_BA0C(M761_SCRCOPY *copy, Mtx view)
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
    GXSetTexCopySrc(0, 0, 640, 480);
    GXSetTexCopyDst(320, 240, GX_TF_RGB565, GX_TRUE);
    GXCopyTex(copy->buf.data, GX_FALSE);
}

/* The course (lbl_1_bss_4): set up the collision map from the hidden course model, keep the 17
   path points and the flow along each stretch between them. */
M761_COURSE *fn_1_BB1C(M761_COURSE *course)
{
    HU3D_MODELID id;
    s32 num;
    s32 i;
    s32 j;

    lbl_1_bss_4 = course;
    fn_1_22D68(&course->listener, 1);
    course->listener.vtbl = lbl_1_data_384;
    fn_1_26A38(&course->model, 0x8B0003);
    M761_VecInit(&course->points);
    M761_VecInit(&course->flow);
    course->unk48 = FALSE;
    fn_1_26EE4(&course->model, 1);
    id = course->model.id;
    ColMapInit(&id, 1, 2);
    num = 17;
    for (i = 0; i < num; i++) {
        fn_1_71CC(&course->points, (HuVecF *)course->points.data + course->points.size, 1, (HuVecF *)&lbl_1_rodata_62C[i]);
    }
    for (j = 0; j < num - 1; j++) {
        HuVecF from = ((HuVecF *)course->points.data)[j];
        HuVecF to = ((HuVecF *)course->points.data)[j + 1];
        HuVecF dir;
        PSVECSubtract(&to, &from, &dir);
        PSVECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, 0.27240694f);
        fn_1_71CC(&course->flow, (HuVecF *)course->flow.data + course->flow.size, 1, &dir);
    }
    return course;
}

/* Delete the course. */
M761_COURSE *fn_1_BD10(M761_COURSE *course, s16 del)
{
    if (course) {
        course->listener.vtbl = lbl_1_data_384;
        if (&course->flow && &course->flow) {
            fn_1_777C(&course->flow, 0);
        }
        if (&course->points && &course->points) {
            fn_1_777C(&course->points, 0);
        }
        if (&course->model && &course->model) {
            fn_1_26E9C(&course->model, -1);
        }
        fn_1_22E44(&course->listener, 0);
        if (course) {
            lbl_1_bss_4 = NULL;
        }
        if (del > 0) {
            fn_1_193B0(course);
        }
    }
    return course;
}

/* Update the course: run the collision map. */
void fn_1_BDF8(M761_COURSE *course)
{
    fn_800821B0();
    ColMapActorExec();
}

/* An empty check: its body (most likely a debug print) was compiled out. */
void fn_1_BE1C(M761_COURSE *course)
{
    if (course->unk48) {
        (void)course;
    }
}

/* The flow of the stretch of the course that pos is on, or none off the course. */
HuVecF fn_1_BE2C(M761_COURSE *course, HuVecF *pos)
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

/* Find the first path point at or past pos along z, and the point before it; false if none. */
u8 fn_1_BF64(M761_COURSE *course, HuVecF *pos, HuVecF *prev, HuVecF *next)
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

/* The pool's water surface: makes its own screen copy, and draws through its material hook. */
M761_WATER *fn_1_C084(M761_WATER *water, s32 no)
{
    M761_SCRCOPY *copy;

    fn_1_22D68(&water->listener, 1);
    fn_1_26A38(&water->model, 0x8B0000);
    water->listener.vtbl = lbl_1_data_374;
    copy = fn_1_192B0(sizeof(M761_SCRCOPY));
    if (copy) {
        M761_ScrCopyInit(copy);
    }
    water->copy = copy;
    water->no = no;
    water->scroll = 0.0f;
    water->scroll2 = 0.0f;
    fn_1_2739C(&water->model, 0);
    fn_1_27278(&water->model, 4);
    fn_1_272B0(&water->model, lbl_1_rodata_628[no]);
    fn_1_27424(&water->model, water);
    Hu3DModelMatHookSet((water ? &water->model : (M761_MODEL *)NULL)->id, fn_1_C504);
    return water;
}

/* Delete the water surface. */
M761_WATER *fn_1_C2CC(M761_WATER *water, s16 del)
{
    if (water) {
        water->listener.vtbl = lbl_1_data_374;
        if (&water->model && &water->model) {
            fn_1_26E9C(&water->model, -1);
        }
        fn_1_22E44(&water->listener, 0);
        if (del > 0) {
            fn_1_193B0(water);
        }
    }
    return water;
}

/* Scale a model's material colors by r, g and b. */
void fn_1_C354(void *unused, s16 modelId, float r, float g, float b)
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

/* Scroll the wave maps. */
void fn_1_C470(M761_WATER *water)
{
    water->scroll += 0.01f;
    if (water->scroll > 1.0f) {
        water->scroll -= 1.0f;
    }
    water->scroll2 += 0.01f;
    if (water->scroll2 > 1.0f) {
        water->scroll2 -= 1.0f;
    }
}

/* The water's material hook. */
void fn_1_C504(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *mat)
{
    fn_1_C544(drawObj->model->hookData, drawObj, mat);
}

/* The water's material: the screen copy through two of the game's wave maps, tinted. */
void fn_1_C544(M761_WATER *water, HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *mat)
{
    M761_TEXHOLD *hold = M761_TexHold();
    M761_SCRCOPY *copy = water->copy;
    GXColor color;
    Mtx proj;
    Mtx texMtx;
    Mtx trans;
    HU3D_CAMERA *cam;

    GXLoadTexObj(&copy->tex, GX_TEXMAP0);
    HuSprTexLoad(((ANIMDATA **)hold->anims.data)[0], 0, 1, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    HuSprTexLoad(((ANIMDATA **)hold->anims.data)[2], 0, 3, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    color = lbl_1_rodata_718;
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
    cam = &Hu3DCamera[Hu3DCameraNo];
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
    GXSetIndTexMtx(GX_ITM_1, (float(*)[3])lbl_1_rodata_71C, 0);
    GXSetIndTexMtx(GX_ITM_2, (float(*)[3])lbl_1_rodata_734, 0);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_1);
    GXSetTevIndWarp(GX_TEVSTAGE1, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_2);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
}

/* Delete a list (another copy). */
M761_VECTOR *fn_1_C980(M761_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M761_VecData(vec)) {
            M761_VecFree(vec);
        }
        if (del > 0) {
            fn_1_193B0(vec);
        }
    }
    return vec;
}

/* Resize an empty byte list to num bytes, each set to *value. */
void fn_1_CA04(M761_VECTOR *vec, u32 num, void *value)
{
    u8 *data;
    s8 *p;
    u32 n;

    if (num == 0) {
        return;
    }
    if (num > M761_VecMaxU8(vec)) {
        fprintf(M761_STDERR, "vector length error\n");
        fn_800F6464();
    }
    data = fn_1_192B0(num);
    if (data == NULL) {
        fprintf(M761_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    vec->data = data;
    vec->size = num;
    vec->cap = num;
    for (n = num, p = vec->data; n != 0; n--) {
        *p++ = *(s8 *)value;
    }
}

/* The screen copy's draw hook, called through the hook. */
asm void fn_1_CAFC(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_BA0C
}

/* The screen copy's destructor, called through the hook. */
asm void fn_1_CB04(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_B8AC
}

/* Delete the course (a second copy, not used). */
M761_COURSE *fn_1_CB0C(M761_COURSE *course, s16 del)
{
    if (course) {
        lbl_1_bss_4 = NULL;
        if (del > 0) {
            fn_1_193B0(course);
        }
    }
    return course;
}

/* Make a player's controller: the computer's at its level, or the pad's. */
M761_CTRL *fn_1_CB68(M761_GPLAYER *player, s32 playerNo)
{
    return M761_CtrlCreate(player, playerNo);
}

/* A player: its character model, a controller (computer or pad), the spray, splash, ripples and
   shadow, the collision map actor, and the event handlers. order maps team to player slot. */
M761_GPLAYER *fn_1_CC30(M761_GPLAYER *gp, s32 no, s32 *order)
{
    HuVecF starts[2] = { { 1020.0f, 230.0f, 500.0f }, { 1020.0f, 230.0f, 800.0f } };
    HuVecF *start;
    s32 i;
    M761_TEAMS *teams;

    fn_1_22D68(&gp->listener, 2);
    fn_1_2A5D4(&gp->base, order[no], 2);
    gp->listener.vtbl = lbl_1_data_4F8;
    gp->charNo = GwPlayerConf[order[no]].charNo;
    gp->playerNo = order[no];
    gp->no = no;
    gp->ctrl = NULL;
    gp->unk5C = 0;
    gp->unk6C = 0;
    gp->com = GwPlayerConf[order[no]].type != 0;
    gp->done = FALSE;
    gp->unk72 = FALSE;
    gp->unk7C = 0.0f;
    fn_1_22098(&gp->disp, 0);
    fn_1_22098(&gp->disp1, 1);
    gp->motion = -1;
    M761_Bind5(&gp->disp, lbl_1_data_408, gp, 0);
    M761_Bind5(&gp->disp, lbl_1_data_414, gp, 3);
    M761_Bind5(&gp->disp, lbl_1_data_420, gp, 4);
    M761_Bind5(&gp->disp, lbl_1_data_42C, gp, 5);
    M761_Bind5(&gp->disp, lbl_1_data_438, gp, 6);
    M761_Bind5(&gp->disp1, lbl_1_data_444, gp, 0);
    M761_SetCtrl(gp, M761_CtrlCreate(gp, order[no]));
    fn_1_1BC48(&gp->base.chr, (u32 *)lbl_1_rodata_754, 11);
    fn_1_27278(&gp->base.chr.model, 7);
    fn_1_272B0(&gp->base.chr.model, 1);
    CharEffectLayerSet(6);
    CharModelVoiceFlagSet(gp->charNo, 1);
    start = &starts[gp->no];
    gp->pos.x = start->x;
    gp->pos.y = start->y;
    gp->pos.z = start->z;
    gp->rot.x = 0.0f;
    gp->rot.y = -90.0f;
    gp->rot.z = 0.0f;
    fn_1_27004(&gp->base.chr.model, &gp->pos);
    fn_1_27094(&gp->base.chr.model, &gp->rot);
    gp->vel.x = 0.0f;
    gp->vel.y = 0.0f;
    gp->vel.z = 0.0f;
    fn_1_F2F4(gp, 0xB00000, 1, 8.0f);
    fn_1_1BEFC(&gp->base.chr, 10.0f);
    {
        M761_SPRAY *spray = fn_1_192B0(sizeof(M761_SPRAY));
        if (spray) {
            spray = fn_1_1544(spray, no);
        }
        gp->spray = spray;
    }
    {
        M761_MARKER *shadow = fn_1_192B0(sizeof(M761_MARKER));
        if (shadow) {
            shadow = fn_1_5448(shadow, 1, 60.000004f, 5);
        }
        gp->shadow = shadow;
    }
    gp->unk80.x = 0.0f;
    gp->unk80.y = 0.0f;
    gp->unk80.z = 0.0f;
    for (i = 0; i < 6; i++) {
        M761_RIPPLE *ripple = fn_1_192B0(sizeof(M761_RIPPLE));
        if (ripple) {
            ripple = fn_1_32F8(ripple);
        }
        gp->ripples[i] = ripple;
    }
    gp->rippleNo = 0;
    gp->rippleTime = 0.0f;
    {
        M761_SPLASH *splash = fn_1_192B0(sizeof(M761_SPLASH));
        if (splash) {
            splash = fn_1_1FA0(splash);
        }
        gp->splash = splash;
    }
    fn_1_D61C(gp);
    gp->normal.x = 0.0f;
    gp->normal.y = 1.0f;
    gp->normal.z = 0.0f;
    teams = lbl_1_bss_C;
    fn_1_90B0(teams, gp->no, gp);
    fn_1_D994(gp, 2);
    gp->unk74 = 0.0f;
    gp->unk78 = 0;
    gp->unk8C = 0.0f;
    CharMotionUpdateSet(gp->charNo, 0xB0000A, 0);
    CharMotionUpdateSet(gp->charNo, 0xB0001B, 0);
    gp->slow = FALSE;
    gp->unkC0 = 0;
    return gp;
}

/* Delete a player. */
M761_GPLAYER *fn_1_D504(M761_GPLAYER *gp, s16 del)
{
    s32 i;

    if (gp) {
        gp->listener.vtbl = lbl_1_data_4F8;
        for (i = 0; i < 6; i++) {
            M761_RIPPLE *ripple = gp->ripples[i];
            if (ripple) {
                ripple = M761_VDEL(ripple, 1);
            }
        }
        fn_1_2212C(&gp->disp1, -1);
        fn_1_2212C(&gp->disp, -1);
        if (&gp->ctrl) {
            M761_CTRL *ctrl = gp->ctrl;
            if (ctrl) {
                ctrl = ((void *(*)(void *, s16))ctrl->vtbl[2])(ctrl, 1);
            }
        }
        fn_1_2A63C(&gp->base, 0);
        fn_1_22E44(&gp->listener, 0);
        if (del > 0) {
            fn_1_193B0(gp);
        }
    }
    return gp;
}

/* Set up the player's collision map actor at its position. */
void fn_1_D61C(M761_GPLAYER *gp)
{
    M761_COLPARAM *col = &gp->col;

    col->height = 60.000004f;
    col->radius = 60.000004f;
    col->unk8 = 0.2f;
    col->no = gp->no;
    col->paramA = 0;
    col->paramB = 0;
    col->type = -1;
    col->mask = 0;
    col->narrowHook = NULL;
    col->hook = (void (*)(void *, void *))fn_1_D6E4;
    col->user = gp;
    col->attr = 0x1000021;
    ColMapActorParamSet((COLBODY_PARAM *)col, col->no);
    ColMapActorPosSet(&gp->pos, gp->no);
}

/* The collision map's callback: keep the ground normal and the polygon kind under the player. */
void fn_1_D6E4(M761_COLBODY *body, M761_GPLAYER *gp)
{
    fn_1_FF38(gp, &body->point[body->pointNum].normal);
    fn_1_FF54(gp, body->groundAttr);
}

/* Place the player's model, shadow, spray and ripples. */
void fn_1_D740(M761_GPLAYER *gp, HuVecF *pos, float power)
{
    M761_PlayerPlace(gp, pos, power);
}

/* Switch the player's state. */
void fn_1_D994(M761_GPLAYER *gp, s32 mode)
{
    M761_PlayerMode(gp, mode);
}

/* Update a player: read the controller, run the state, and place the model and its effects
   unless they are held still. */
void fn_1_DB04(M761_GPLAYER *gp)
{
    M761_CTRL *ctrl = gp->ctrl;

    fn_1_0(ctrl);
    if (fn_1_19168(&gp->state)) {
        M761_CALLPTMF1(gp->state, gp);
    }
    if (gp->unk72 != TRUE) {
        M761_PlayerPlace(gp, &gp->pos, gp->unk7C);
        gp->unk6C = 0;
    }
}

/* Player state: the finish is over. */
void fn_1_DDB0(M761_GPLAYER *gp)
{
    gp->unk5C = 1;
}

/* Player state: the entry. Walk along the deck, jump into the pool, land with a splash, swim to
   the team's start point, turn to face the course, then start play. */
void fn_1_DDBC(M761_GPLAYER *gp)
{
    HuVecF starts[2] = { { -200.0f, 60.000004f, 600.0f }, { 200.0f, 60.000004f, 600.0f } };
    float dist = 0.0f;

    switch (gp->unk78) {
        case 0:
            if (gp->unk74 < 0.5f) {
                break;
            }
            fn_1_F2F4(gp, 0xB00002, 1, 8.0f);
            gp->unk78++;
        case 1:
            gp->pos.x += -6.666666666666667;
            if (gp->pos.x > 920.0f) {
                break;
            }
            fn_1_F2F4(gp, 0xB00003, 0, 8.0f);
            gp->vel.y = 25.0f;
            fn_1_27278(&gp->base.chr.model, 2);
            fn_1_564C(gp->shadow, 0);
            fn_1_5644(gp->shadow, 0.0f);
            gp->unk78++;
        case 2: {
            float velY = gp->vel.y;
            s32 i;

            gp->vel.y -= 1.0896277f;
            velY = 0.5f * (gp->vel.y + velY);
            gp->pos.y += velY;
            if (gp->vel.y < 0.0f) {
                fn_1_F2F4(gp, 0xB0000A, 0, 8.0f);
            }
            gp->pos.x += -6.666666666666667;
            if (gp->pos.y > 60.000004f) {
                break;
            }
            gp->pos.y = 60.000004f;
            omVibrate(gp->playerNo, 20, 7, 3);
            fn_1_5644(gp->shadow, 1.0f);
            gp->unk80.x = 0.0f;
            gp->unk80.y = -100.0f;
            gp->unk80.z = 0.0f;
            for (i = 0; i < 6; i++) {
                fn_1_3564(gp->ripples[i]);
            }
            fn_1_1D04(gp->spray, &gp->pos);
            gp->unk7C = 1.0f;
            fn_1_2570(gp->splash, &gp->pos, 1.0f);
            fn_1_F2F4(gp, 0xAA0021, 1, 8.0f);
            fn_1_15F98(1, 0x6B8, &gp->pos);
            gp->unk78++;
        }
        case 3: {
            HuVecF *start = &starts[gp->no];
            HuVecF dir;
            HuVecF step;
            float speed;
            float angle;
            float rotY;
            float diff;
            float turn;

            PSVECSubtract(start, &gp->pos, &dir);
            dist = PSVECMag(&dir);
            PSVECNormalize(&dir, &dir);
            speed = lbl_1_rodata_7D8[gp->no];
            PSVECScale(&dir, &step, speed);
            PSVECAdd(&gp->pos, &step, &gp->pos);
            angle = (180.0 * atan2(dir.x, dir.z)) / M_PI;
            rotY = gp->rot.y;
            diff = fmod(angle - rotY, 360.0);
            if (diff < 0.0f) {
                diff += 360.0f;
            }
            if (diff > 180.0f) {
                diff -= 360.0f;
            }
            turn = fmod(rotY + 0.1f * diff, 360.0);
            if (turn < 0.0f) {
                turn += 360.0f;
            }
            gp->rot.y = turn;
            if (gp->unk8C > 0.13333333333333333) {
                fn_1_16520(1, 0x6B9, &gp->pos);
                gp->unk8C = 0.0f;
            }
            gp->unk8C += 1.0 / 60.0;
            if (dist > 20.0f) {
                break;
            }
            gp->unk7C = 0.0f;
            gp->unk78++;
        }
        case 4:
            gp->rot.y += 0.05f * (180.0f - gp->rot.y);
            if (M761_ABS(gp->rot.y - 180.0f) > 2.0f) {
                break;
            }
            if (gp->no == 0) {
                fn_1_1DC54(1, 0, 0.0f);
            }
            fn_1_F2F4(gp, 0xAA0020, 1, 8.0f);
            gp->unk78++;
            M761_PlayerMode(gp, 2);
    }
    gp->unk74 += 1.0 / 60.0;
}

/* Player state: do nothing. */
void fn_1_E5E4(M761_GPLAYER *gp)
{
}

/* Player state: play. Tapping A paddles forward (each tap adds speed, which then fades), the
   stick turns the player, and the flow carries them along. Getting hit by a fountain ends play
   for the player, except for a short grace while slowed near the start. */
void fn_1_E5E8(M761_GPLAYER *gp)
{
    M761_CTRL *ctrl;
    HuVecF stick;
    u32 btn;
    u32 btnHeld;
    float mag;
    u32 motId;
    float speed;
    M761_FIELD *field;

    ColMapActorPosGet(&gp->pos, gp->no);
    ctrl = gp->ctrl;
    stick.x = 0.0f;
    stick.y = 0.0f;
    stick.z = 0.0f;
    stick.x = ctrl->input.x;
    stick.z = -ctrl->input.y;
    btn = ctrl->input.btn;
    btnHeld = ctrl->input.btnHeld;
    mag = ctrl->input.mag;
    motId = 0xAA0020;
    if (btn & PAD_BUTTON_A) {
        if (gp->unk7C < 0.3f) {
            gp->unk7C = 0.5f;
        }
        else {
            gp->unk7C += 0.4f;
        }
        if (gp->unk7C > 1.0f) {
            gp->unk7C = 1.0f;
        }
    }
    else {
        gp->unk7C -= 0.02f;
        if (gp->unk7C < 0.0f) {
            gp->unk7C = 0.0f;
        }
    }
    speed = 1.0f + gp->unk7C;
    if (speed > 1.8f) {
        speed = 1.8f;
    }
    if (gp->unk7C > 0.0f) {
        float dist = 8.333333f * gp->unk7C;
        float rad = (M_PI * gp->rot.y) / 180.0;
        HuVecF move;
        move.x = dist * sin(rad);
        move.z = dist * cos(rad);
        move.y = 0.0f;
        PSVECAdd(&gp->pos, &move, &gp->pos);
        motId = 0xAA0021;
        if (gp->unk8C > 0.13333333333333333) {
            fn_1_16520(1, 0x6B9, &gp->pos);
            gp->unk8C = 0.0f;
        }
        gp->unk8C += (1.0 / 60.0) * speed;
    }
    else {
        speed = 1.0f;
        gp->pos.z += 1.6666666666666667;
    }
    if (mag >= 0.2f) {
        float angle = (180.0 * atan2(stick.x, stick.z)) / M_PI;
        float rotY = gp->rot.y;
        float diff = fmod(angle - rotY, 360.0);
        float turn;
        if (diff < 0.0f) {
            diff += 360.0f;
        }
        if (diff > 180.0f) {
            diff -= 360.0f;
        }
        turn = fmod(rotY + 0.1f * diff, 360.0);
        if (turn < 0.0f) {
            turn += 360.0f;
        }
        gp->rot.y = turn;
    }
    fn_1_F2F4(gp, motId, 1, 8.0f);
    fn_1_28040(&gp->base.chr.model, speed, 1);
    fn_1_FDC8(gp);
    fn_1_ED44(gp);
    field = M761_Field();
    if (fn_1_10E64(field, gp) == TRUE) {
        if (!gp->slow || gp->pos.z > 500.0f || M761_ABS(gp->pos.x) > 450.0f || gp->unkC0 > 20) {
            s16 pan;
            s16 vol;
            gp->done = TRUE;
            fn_1_F2F4(gp, 0xB0001B, 1, 8.0f);
            M761_PlayerMode(gp, 4);
            omVibrate(gp->playerNo, 20, 20, 0);
            fn_1_27278(&gp->base.chr.model, 7);
            fn_1_16520(1, 0x6BA, &gp->pos);
            pan = fn_1_15920(1, &gp->pos);
            vol = fn_1_1579C(1, &gp->pos);
            CharFXPlayVolPan(gp->charNo, 0x1FE, vol, pan);
            return;
        }
        gp->unkC0++;
    }
    else {
        gp->pos.y = 60.000004f;
        gp->unkC0 = 0;
    }
    ColMapActorPosSet(&gp->pos, gp->no);
}

/* Keep the player inside the pool. */
void fn_1_ED44(M761_GPLAYER *gp)
{
    M761_PlayerClamp(gp);
}

/* Player state: blown up out of the pool, spinning, until high above, then the finish is over. */
void fn_1_EDC0(M761_GPLAYER *gp)
{
    gp->rot.y += 3.0;
    gp->pos.y += 25.0;
    if (gp->pos.y >= 2000.0f) {
        M761_PlayerMode(gp, 0);
    }
}

/* Player state: after play, drift back into the middle of the pool, facing the way the flow and
   the collision map move the player. */
void fn_1_EF7C(M761_GPLAYER *gp)
{
    HuVecF old = gp->pos;
    M761_FIELD *field;
    HuVecF move;
    float angle;
    float rotY;
    float diff;
    float turn;

    ColMapActorPosGet(&gp->pos, gp->no);
    if (gp->pos.z > 500.0f) {
        gp->pos.z += -3.3333333333333335;
    }
    if (gp->pos.z < -1000.0f) {
        gp->pos.z += 3.3333333333333335;
    }
    fn_1_FDC8(gp);
    M761_PlayerClamp(gp);
    field = M761_Field();
    fn_1_10E64(field, gp);
    gp->pos.y = 60.000004f;
    ColMapActorPosSet(&gp->pos, gp->no);
    PSVECSubtract(&gp->pos, &old, &move);
    angle = (180.0 * atan2(move.x, move.z)) / M_PI;
    rotY = gp->rot.y;
    diff = fmod(angle - rotY, 360.0);
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    if (diff > 180.0f) {
        diff -= 360.0f;
    }
    turn = fmod(rotY + 0.1f * diff, 360.0);
    if (turn < 0.0f) {
        turn += 360.0f;
    }
    gp->rot.y = turn;
    if (PSVECMag(&move) > 50.0f) {
        fn_1_F2F4(gp, 0xAA0021, 1, 8.0f);
        fn_1_28040(&gp->base.chr.model, 1.5f, 1);
    }
    else {
        fn_1_F2F4(gp, 0xAA0020, 1, 8.0f);
        fn_1_28040(&gp->base.chr.model, 1.0f, 1);
    }
}

/* Player state: do nothing. */
void fn_1_F2F0(M761_GPLAYER *gp)
{
}

/* Start a player motion unless it is already playing. */
void fn_1_F2F4(M761_GPLAYER *gp, u32 motId, u8 loop, float shift)
{
    M761_PlayerMot(gp, motId, loop, shift);
}

/* Start event: begin the entry. */
void fn_1_F394(M761_GPLAYER *gp)
{
    M761_PlayerMode(gp, 1);
}

/* Play event: put the player's collision actor in place and start play. */
void fn_1_F500(M761_GPLAYER *gp)
{
    ColMapActorPosSet(&gp->pos, gp->no);
    M761_PlayerMode(gp, 3);
}

/* Time-up event: a player who is still going slows down and drifts back. */
void fn_1_F69C(M761_GPLAYER *gp)
{
    if (gp->done != TRUE) {
        gp->slow = TRUE;
        gp->unk7C = 0.0f;
        gp->unk5C = 1;
        M761_PlayerMot(gp, 0xAA0020, 1, 8.0f);
        fn_1_28040(&gp->base.chr.model, 1.0f, 1);
        M761_PlayerMode(gp, 5);
    }
}

/* Result event: put the player on the team's spot at the front, facing the camera, and hold it
   still. */
void fn_1_F8CC(M761_GPLAYER *gp, M761_EVMSG *msg)
{
    HuVecF spots[2] = { { 1020.0f, 150.0f, 500.0f }, { 1020.0f, 150.0f, 800.0f } };
    M761_STAGECAM *cam = lbl_1_bss_18;
    float rotY = fn_1_AF54(cam, &spots[gp->no]);
    HuVecF rot;
    s32 winner;

    rot.x = 0.0f;
    rot.y = rotY;
    rot.z = 0.0f;
    winner = *(s32 *)msg->p2;
    fn_1_27278(&gp->base.chr.model, 7);
    fn_1_27004(&gp->base.chr.model, &spots[gp->no]);
    fn_1_27094(&gp->base.chr.model, &rot);
    fn_1_55F0(gp->shadow, &spots[gp->no]);
    fn_1_564C(gp->shadow, 5);
    gp->unk80.x = 0.0f;
    gp->unk80.y = 0.0f;
    gp->unk80.z = 0.0f;
    fn_1_5644(gp->shadow, 1.0f);
    fn_1_1F14(gp->spray);
    M761_PlayerMot(gp, 0xB00000, 1, 0.0f);
    gp->unk72 = TRUE;
    M761_PlayerMode(gp, 6);
}

/* Winner event: the winning team's player celebrates, the other one (and both at a draw) is
   disappointed. */
void fn_1_FC10(M761_GPLAYER *gp, M761_EVMSG *msg)
{
    s32 winner = *(s32 *)msg->p2;

    if (winner == -1) {
        M761_PlayerMot(gp, 0xAA0031, 0, 8.0f);
    }
    else if (winner == gp->no) {
        M761_PlayerMot(gp, 0xB0001F, 0, 8.0f);
        fn_1_2627C(gp->playerNo);
    }
    else {
        M761_PlayerMot(gp, 0xAA0031, 0, 8.0f);
    }
}

/* Channel 1 start event: show the "!" warning over the player, sized to the character. */
void fn_1_FD80(M761_GPLAYER *gp)
{
    CharEffectWarnCreate(gp->charNo, 0.25f * fn_1_2B548(&gp->base));
}

/* Push the two players apart when they are closer than 160, each by half the overlap. */
void fn_1_FDC8(M761_GPLAYER *gp)
{
    M761_TEAMS *teams = lbl_1_bss_C;
    M761_GPLAYER *other = fn_1_90BC(teams, gp->no ^ 1);
    HuVecF pos = gp->pos;
    HuVecF otherPos = fn_1_FF64(other);
    HuVecF diff;
    float dist;

    pos.y = otherPos.y;
    PSVECSubtract(&pos, &otherPos, &diff);
    dist = PSVECMag(&diff);
    if (dist < 160.0f) {
        HuVecF push;
        HuVecF back;
        PSVECScale(&diff, &diff, (160.0f - dist) / dist);
        PSVECScale(&diff, &push, 0.5f);
        PSVECScale(&diff, &back, -0.5f);
        PSVECAdd(&push, &gp->pos, &gp->pos);
        PSVECAdd(&back, &otherPos, &otherPos);
        fn_1_FF80(other, &otherPos);
    }
}

/* Set the ground normal under the player. */
void fn_1_FF38(M761_GPLAYER *gp, HuVecF *normal)
{
    gp->normal = *normal;
}

/* Set the kind of polygon under the player. */
void fn_1_FF54(M761_GPLAYER *gp, s32 attr)
{
    gp->unk6C = attr;
}

/* The player's finish state. */
u8 fn_1_FF5C(M761_GPLAYER *gp)
{
    return gp->unk5C;
}

/* The player's position. */
HuVecF fn_1_FF64(M761_GPLAYER *gp)
{
    return gp->pos;
}

/* Set the player's position. */
void fn_1_FF80(M761_GPLAYER *gp, HuVecF *pos)
{
    gp->pos = *pos;
}

/* The player's rotation. */
HuVecF fn_1_FF9C(M761_GPLAYER *gp)
{
    return gp->rot;
}

/* Is the player computer-controlled? */
u8 fn_1_FFB8(M761_GPLAYER *gp)
{
    return gp->com;
}

/* Is the player done? */
u8 fn_1_FFC0(M761_GPLAYER *gp)
{
    return gp->done;
}

/* The player's number. */
s32 fn_1_FFC8(M761_GPLAYER *gp)
{
    return gp->no;
}

/* Set whether the player is slowed. */
void fn_1_FFD0(M761_GPLAYER *gp, u8 slow)
{
    gp->slow = slow;
}

/* Delete the controller an owner holds. */
M761_CTRL **fn_1_FFD8(M761_CTRL **owner, s16 del)
{
    M761_CTRL *ctrl;

    if (owner) {
        ctrl = *owner;
        if (ctrl) {
            ctrl = ((void *(*)(void *, s16))ctrl->vtbl[2])(ctrl, 1);
        }
        if (del > 0) {
            fn_1_193B0(owner);
        }
    }
    return owner;
}

/* Register a bound member function as a handler for an event key (this file's copy). */
void fn_1_10054(M761_EVDISPATCH *disp, M761_BOUND *bound, s32 key)
{
    M761_PTMFHANDLER *handler = fn_1_192B0(sizeof(M761_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_94;
        handler->vtbl = lbl_1_data_508;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_2226C(disp, (M761_EVHANDLER *)handler, key);
}

/* Member-function handler destructor (this file's copy). */
M761_PTMFHANDLER *fn_1_10104(M761_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_508;
        if (handler) {
            handler->vtbl = lbl_1_data_94;
        }
        if (del > 0) {
            fn_1_193B0(handler);
        }
    }
    return handler;
}

/* Member-function handler: call the bound function with the message (this file's copy). */
void fn_1_10170(M761_PTMFHANDLER *handler, M761_EVMSG *msg)
{
    M761_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* Set the frame counts for this file. */
void fn_1_101BC(void)
{
    lbl_1_bss_50 = fn_1_8330(2);
    lbl_1_bss_54 = fn_1_831C(3.5);
    lbl_1_bss_58 = fn_1_831C(3.5);
}

/* The field (lbl_1_bss_8): makes 20 swimmers from the hidden swimmer model, in rows of three
   sizes, each at a random start at the top of the course. */
M761_FIELD *fn_1_1023C(M761_FIELD *field)
{
    s32 row;
    s32 i;

    lbl_1_bss_8 = field;
    fn_1_22D68(&field->listener, 4);
    field->listener.vtbl = lbl_1_data_5D0;
    fn_1_26A38(&field->model, 0x8B000D);
    M761_VecInit(&field->swimmers);
    fn_1_26EE4(&field->model, 1);
    row = 0;
    for (i = 0; i < 20; i++) {
        s32 kind = i % 3;
        M761_SWIMMER *sw = fn_1_192B0(sizeof(M761_SWIMMER));
        HuVecF rot = { 0.0f, 0.0f, 0.0f };
        float x;
        float z;
        HuVecF pos;

        if (sw) {
            sw = fn_1_11B78(sw, &field->model, i, kind, row & 1);
        }
        if (kind == 2) {
            row++;
        }
        x = M761_ABS(fn_1_2BB08() % 28) - 14;
        z = -2000.0f - 100.0f * fn_1_2BBB4(1.0f);
        pos.x = 0.5f * (100.0f * x);
        pos.y = 0.0f;
        pos.z = z;
        fn_1_13C78(sw, &pos, &rot, 1.5f + 0.5f * (i % 3));
        fn_1_6E14(&field->swimmers, (u32 *)field->swimmers.data + field->swimmers.size, 1, (u32 *)&sw);
    }
    return field;
}

/* Delete a list. */
M761_VECTOR *fn_1_10550(M761_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M761_VecData(vec)) {
            M761_VecFree(vec);
        }
        if (del > 0) {
            fn_1_193B0(vec);
        }
    }
    return vec;
}

/* Delete a list. */
M761_VECTOR *fn_1_105E4(M761_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M761_VecData(vec)) {
            M761_VecFree(vec);
        }
        if (del > 0) {
            fn_1_193B0(vec);
        }
    }
    return vec;
}

/* Delete the field. */
M761_FIELD *fn_1_10670(M761_FIELD *field, s16 del)
{
    if (field) {
        field->listener.vtbl = lbl_1_data_5D0;
        if (&field->swimmers && &field->swimmers && &field->swimmers && M761_VecData(&field->swimmers)) {
            M761_VecFree(&field->swimmers);
        }
        if (&field->model && &field->model) {
            fn_1_26E9C(&field->model, -1);
        }
        fn_1_22E44(&field->listener, 0);
        if (field) {
            lbl_1_bss_8 = NULL;
        }
        if (del > 0) {
            fn_1_193B0(field);
        }
    }
    return field;
}

/* The field's update: nothing. */
void fn_1_1076C(M761_FIELD *field)
{
}

/* A swimmer's position. */
HuVecF fn_1_10770(M761_FIELD *field, s32 no)
{
    M761_SWIMMER *sw = ((M761_SWIMMER **)field->swimmers.data)[no];
    return M761_SwimPos(sw);
}

/* Push an active swimmer and the other active swimmers apart, each by half the overlap. */
void fn_1_107DC(M761_FIELD *field, s32 no)
{
    M761_SWIMMER *sw = ((M761_SWIMMER **)field->swimmers.data)[no];

    if (sw->active) {
        float radius = 40.0f * sw->scale;
        HuVecF pos = M761_SwimPos(sw);
        s32 i;

        for (i = 0; i < 20; i++) {
            M761_SWIMMER *other;
            float otherRadius;
            HuVecF otherPos;
            HuVecF a;
            HuVecF b;
            HuVecF diff;
            float dist;
            float min;
            HuVecF push;
            HuVecF back;

            if (no == i) {
                continue;
            }
            other = ((M761_SWIMMER **)field->swimmers.data)[i];
            if (!other->active) {
                continue;
            }
            otherRadius = 40.0f * other->scale;
            otherPos = M761_SwimPos(other);
            a = pos;
            b = otherPos;
            PSVECSubtract(&a, &b, &diff);
            dist = PSVECMag(&diff);
            min = radius + otherRadius;
            if (M761_ISNAN(dist) || M761_ISINF(dist) || dist >= min) {
                continue;
            }
            PSVECScale(&diff, &diff, (min - dist) / dist);
            PSVECScale(&diff, &push, 0.5f);
            PSVECScale(&diff, &back, -0.5f);
            PSVECAdd(&push, &pos, &pos);
            PSVECAdd(&back, &otherPos, &otherPos);
            sw->pos = pos;
            other->pos = otherPos;
        }
    }
}

/* Push an active swimmer out of the stage's target points. */
void fn_1_10B68(M761_FIELD *field, s32 no)
{
    M761_SwimAvoid(field, no);
}

/* Is the player touching any active swimmer? Each touch also pushes the player away. */
u8 fn_1_10E64(M761_FIELD *field, M761_GPLAYER *gp)
{
    u8 hit = FALSE;
    s32 i;

    for (i = 0; i < 20; i++) {
        M761_SWIMMER *sw = ((M761_SWIMMER **)field->swimmers.data)[i];
        if (!sw->active) {
            continue;
        }
        if (!fn_1_10EFC(field, sw, gp)) {
            continue;
        }
        hit = TRUE;
    }
    return hit;
}

/* Does the swimmer touch the player? If so, push the player out to the edge of its reach. */
u8 fn_1_10EFC(M761_FIELD *field, M761_SWIMMER *sw, M761_GPLAYER *gp)
{
    float scale = sw->scale;
    float reach = 40.0f * (0.65f * scale);
    float min = 60.000004f + reach;
    HuVecF pos = fn_1_FF64(gp);
    HuVecF swPos = M761_SwimPos(sw);
    HuVecF diff;
    float dist;

    swPos.y = pos.y;
    PSVECSubtract(&pos, &swPos, &diff);
    dist = PSVECMag(&diff);
    if (M761_ISNAN(dist) || M761_ISINF(dist)) {
        return FALSE;
    }
    if (dist >= min) {
        return FALSE;
    }
    PSVECScale(&diff, &diff, (min - dist) / dist);
    PSVECAdd(&diff, &pos, &pos);
    fn_1_FF80(gp, &pos);
    return TRUE;
}

/* Where the computer should steer to dodge the first active swimmer just ahead of pos: back from
   it and out to the side. hit says whether one was found. */
HuVecF fn_1_1116C(M761_FIELD *field, s32 no, HuVecF *pos, u8 *hit)
{
    HuVecF to = *pos;
    s32 i;

    *hit = FALSE;
    for (i = 0; i < 20; i++) {
        s32 near = 0;
        HuVecF dodge;
        M761_SWIMMER *sw;
        HuVecF swPos;
        float ahead;
        float side;

        dodge.x = 0.0f;
        dodge.y = 0.0f;
        dodge.z = 0.0f;
        sw = ((M761_SWIMMER **)field->swimmers.data)[i];
        if (!sw->active) {
            continue;
        }
        swPos = M761_SwimPos(sw);
        ahead = pos->z - (swPos.z - 150.0f);
        if (ahead > 0.0f && ahead < 450.0f) {
            dodge.z = 450.0f - ahead;
            near++;
        }
        side = M761_ABS(pos->x - swPos.x);
        if (side < 220.0f && near != 0) {
            if (pos->x < swPos.x) {
                dodge.x = -(220.0f - side);
            }
            else {
                dodge.x = 220.0f - side;
            }
            near++;
        }
        if (near < 2) {
            continue;
        }
        if (M761_ABS(to.x) < 400.0f) {
            dodge.z *= 0.05f;
        }
        if (to.z > 400.0f) {
            dodge.z = 0.0f;
        }
        if (M761_ABS(to.x) > 550.0f) {
            dodge.x -= dodge.x;
        }
        PSVECAdd(pos, &dodge, &to);
        *hit = TRUE;
        return to;
    }
    return to;
}

/* The chaser's goal: spot, pushed at least 200 away from every active swimmer, then at least 400
   away from pos. */
HuVecF fn_1_114DC(M761_FIELD *field, HuVecF *spot, HuVecF *pos)
{
    HuVecF goal = *spot;
    float dist = 0.0f;
    float min = 200.0f;
    s32 i;
    HuVecF diff;

    for (i = 0; i < 20; i++) {
        M761_SWIMMER *sw = ((M761_SWIMMER **)field->swimmers.data)[i];
        HuVecF swPos;

        if (!sw->active) {
            continue;
        }
        swPos = M761_SwimPos(sw);
        goal.y = swPos.y;
        PSVECSubtract(&goal, &swPos, &diff);
        dist = PSVECMag(&diff);
        if (M761_ISNAN(dist) || M761_ISINF(dist) || dist >= min) {
            continue;
        }
        PSVECScale(&diff, &diff, (min - dist) / dist);
        PSVECAdd(&diff, &goal, &goal);
    }
    min = 400.0f;
    goal.y = pos->y;
    PSVECSubtract(&goal, pos, &diff);
    dist = PSVECMag(&diff);
    if (!M761_ISNAN(dist) && !M761_ISINF(dist) && dist < min) {
        PSVECScale(&diff, &diff, (min - dist) / dist);
        PSVECAdd(&diff, &goal, &goal);
    }
    return goal;
}

/* The runner's goal: just behind the active swimmer nearest to pos. */
HuVecF fn_1_1189C(M761_FIELD *field, HuVecF *pos)
{
    float best = 9000.0f;
    s32 bestNo = 0;
    HuVecF from = *pos;
    s32 i;
    M761_SWIMMER *sw;
    HuVecF goal;

    for (i = 0; i < 20; i++) {
        HuVecF swPos;
        HuVecF diff;
        float dist;

        sw = ((M761_SWIMMER **)field->swimmers.data)[i];
        if (!sw->active) {
            continue;
        }
        swPos = M761_SwimPos(sw);
        swPos.z += 100.0f;
        from.y = swPos.y;
        PSVECSubtract(&from, &swPos, &diff);
        dist = PSVECMag(&diff);
        if (M761_ISNAN(dist) || M761_ISINF(dist) || dist > best) {
            continue;
        }
        best = dist;
        bestNo = i;
    }
    sw = ((M761_SWIMMER **)field->swimmers.data)[bestNo];
    goal = M761_SwimPos(sw);
    goal.z += 200.0f;
    return goal;
}

/* A swimmer: a copy of the field's model with a shadow, wakes, spray and splash, hidden and
   waiting until the start. */
M761_SWIMMER *fn_1_11B78(M761_SWIMMER *sw, M761_MODEL *model, s32 no, s32 kind, s32 side)
{
    s32 i;

    fn_1_22D68(&sw->listener, 4);
    fn_1_286FC(&sw->model, model);
    sw->listener.vtbl = lbl_1_data_5C0;
    sw->motion = -1;
    sw->no = no;
    sw->active = FALSE;
    sw->kind = kind;
    sw->count = 0;
    sw->side = side;
    sw->splashed = FALSE;
    sw->calm = FALSE;
    fn_1_22098(&sw->disp, 0);
    M761_Bind6(&sw->disp, lbl_1_data_518, sw, 1);
    M761_Bind6(&sw->disp, lbl_1_data_524, sw, 5);
    sw->pos.x = 0.0f;
    sw->pos.y = 0.0f;
    sw->pos.z = 0.0f;
    sw->rot.x = 0.0f;
    sw->rot.y = 0.0f;
    sw->rot.z = 0.0f;
    sw->rotTarget.x = 0.0f;
    sw->rotTarget.y = 0.0f;
    sw->rotTarget.z = 0.0f;
    sw->vel.x = 0.0f;
    sw->vel.y = 0.0f;
    sw->vel.z = 0.0f;
    sw->scale = 1.0f;
    sw->radius = 40.0f * sw->scale;
    fn_1_26EE4(&sw->model.model, 1);
    fn_1_27278(&sw->model.model, 2);
    fn_1_27004(&sw->model.model, &sw->pos);
    fn_1_27094(&sw->model.model, &sw->rot);
    fn_1_272B0(&sw->model.model, 1);
    fn_1_28890(&sw->model, (u32 *)lbl_1_rodata_8F4, 2);
    fn_1_12040(sw, 0x8B000F, 1);
    fn_1_27D98(&sw->model.model, fn_1_2BBB4(30.0f));
    sw->waitTime = 0.0f;
    sw->wait = no;
    sw->phase = 0.0f;
    sw->speed = 1.0f;
    {
        M761_SPRAY *spray = fn_1_192B0(sizeof(M761_SPRAY));
        if (spray) {
            spray = fn_1_1544(spray, 0);
        }
        sw->spray = spray;
    }
    fn_1_1D04(sw->spray, &sw->pos);
    {
        M761_MARKER *shadow = fn_1_192B0(sizeof(M761_MARKER));
        if (shadow) {
            shadow = fn_1_5448(shadow, 1, 60.000004f, 0);
        }
        sw->shadow = shadow;
    }
    for (i = 0; i < 6; i++) {
        M761_WAKE *wake = fn_1_192B0(sizeof(M761_WAKE));
        if (wake) {
            wake = fn_1_3B38(wake);
        }
        sw->wakes[i] = wake;
        fn_1_3D50(sw->wakes[i]);
    }
    sw->wakeNo = 0;
    sw->wakeTime = 0.0f;
    {
        M761_SPLASH *splash = fn_1_192B0(sizeof(M761_SPLASH));
        if (splash) {
            splash = fn_1_1FA0(splash);
        }
        sw->splash = splash;
    }
    fn_1_129D4(sw, 0);
    M761_SETSTATE(sw, lbl_1_data_530);
    return sw;
}

/* Start a swimmer motion unless it is already playing. */
void fn_1_12040(M761_SWIMMER *sw, u32 dataNum, u8 loop)
{
    M761_SwimMot(sw, dataNum, loop);
}

/* Delete a swimmer. */
M761_SWIMMER *fn_1_120D4(M761_SWIMMER *sw, s16 del)
{
    s32 i;

    if (sw) {
        sw->listener.vtbl = lbl_1_data_5C0;
        for (i = 0; i < 6; i++) {
            M761_WAKE *wake = sw->wakes[i];
            if (wake) {
                wake = M761_VDEL(wake, 1);
            }
        }
        fn_1_2212C(&sw->disp, -1);
        fn_1_28768(&sw->model, 0);
        fn_1_22E44(&sw->listener, 0);
        if (del > 0) {
            fn_1_193B0(sw);
        }
    }
    return sw;
}

/* Update a swimmer: keep clear of the other swimmers and the target points, run its state, turn
   toward the way it moved, and place the model, shadow, wakes and spray. Under the water (or
   when it is not out) its effects fade. */
void fn_1_121A4(M761_SWIMMER *sw)
{
    HuVecF old = sw->pos;
    M761_FIELD *field = M761_Field();
    HuVecF move;
    float angle;
    float rotY;
    float diff;
    float turn;
    float alpha;
    float shadowAlpha;
    HuVecF shadowPos;
    HuVecF sprayPos;

    fn_1_107DC(field, sw->no);
    if (fn_1_19168(&sw->state)) {
        M761_CALLPTMF1(sw->state, sw);
    }
    M761_SwimAvoid(field, sw->no);
    PSVECSubtract(&sw->pos, &old, &move);
    angle = (180.0 * atan2(move.x, move.z)) / M_PI;
    rotY = sw->rot.y;
    diff = fmod(angle - rotY, 360.0);
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    if (diff > 180.0f) {
        diff -= 360.0f;
    }
    turn = fmod(rotY + 0.1f * diff, 360.0);
    if (turn < 0.0f) {
        turn += 360.0f;
    }
    sw->rot.y = turn;
    fn_1_27004(&sw->model.model, &sw->pos);
    fn_1_27094(&sw->model.model, &sw->rot);
    alpha = 1.0f - (sw->pos.y / 100.0f);
    if (alpha < 0.0f) {
        alpha = 0.0f;
    }
    if (alpha > 1.0f) {
        alpha = 1.0f;
    }
    shadowAlpha = 1.0f;
    if (!sw->active) {
        alpha = 0.0f;
        shadowAlpha = 0.0f;
    }
    shadowPos = sw->pos;
    if (sw->pos.y <= 50.0f) {
        shadowPos.y = sw->pos.y - 50.0f;
        fn_1_564C(sw->shadow, 0);
        fn_1_27278(&sw->model.model, 2);
    }
    else {
        shadowPos.y = 0.0f;
        fn_1_564C(sw->shadow, 5);
        fn_1_27278(&sw->model.model, 7);
    }
    fn_1_55F0(sw->shadow, &shadowPos);
    fn_1_5644(sw->shadow, shadowAlpha);
    sw->wakeTime += 1.0 / 60.0;
    if (sw->wakeTime > 0.2f) {
        fn_1_3CAC(sw->wakes[sw->wakeNo], &sw->pos, &sw->rot, alpha);
        sw->wakeNo++;
        sw->wakeNo %= 6;
        sw->wakeTime = 0.0f;
    }
    sprayPos = sw->pos;
    sprayPos.x += 100.0f * fn_1_2BBEC(-0.4f, 0.4f);
    fn_1_1C90(sw->spray, &sprayPos, 1.0f);
    fn_1_1F0C(sw->spray, alpha);
}

/* Swimmer state: do nothing. */
void fn_1_12904(M761_SWIMMER *sw)
{
}

/* Keep a swimmer between the course's walls and not too deep; true when it hit a wall. */
u8 fn_1_12908(M761_SWIMMER *sw)
{
    return M761_SwimClamp(sw);
}

/* Set how the swimmer moves and send it back to the top. */
void fn_1_129D4(M761_SWIMMER *sw, s32 kind)
{
    M761_SwimMove(sw, kind);
}

/* Let a swimmer float back up to the surface. */
void fn_1_12C68(M761_SWIMMER *sw)
{
    M761_SwimRise(sw);
}

/* Swimmer state: come down the course; past the end, hide and wait again. */
void fn_1_12CB4(M761_SWIMMER *sw)
{
    if (fn_1_19168(&sw->move)) {
        M761_CALLPTMF1(sw->move, sw);
    }
    if (sw->pos.z >= 1200.0f) {
        sw->active = FALSE;
        fn_1_26EE4(&sw->model.model, 1);
        M761_SETSTATE(sw, lbl_1_data_59C);
    }
}

/* Swimmer move: straight down the course. */
void fn_1_12D60(M761_SWIMMER *sw)
{
    sw->pos.z += 6.6666665f * sw->speed;
    M761_SwimRise(sw);
    M761_SwimClamp(sw);
}

/* Swimmer move: weave from side to side down the course, turning back early off a wall. */
void fn_1_12E90(M761_SWIMMER *sw)
{
    HuVecF old = sw->pos;
    float rad;

    sw->phase += 0.0016666666915019354;
    if (sw->phase > 1.0f) {
        sw->phase -= 1.0f;
    }
    rad = (M_PI * (360.0f * sw->phase)) / 180.0;
    sw->pos.x += sw->speed * (6.666666507720947 * sin(rad));
    sw->pos.z += 6.6666665f * sw->speed;
    if (M761_SwimClamp(sw)) {
        sw->phase += 0.25f;
    }
    M761_SwimRise(sw);
}

/* Swimmer move: chase its side's player while the player is still ahead of it; otherwise head
   straight down the course. Once the player is out (or after the result), it stops chasing on its
   next run. */
void fn_1_130DC(M761_SWIMMER *sw)
{
    HuVecF old = sw->pos;
    M761_TEAMS *teams = lbl_1_bss_C;
    M761_GPLAYER *gp = fn_1_90BC(teams, sw->side);
    HuVecF target;
    HuVecF move;
    float dist;

    if (fn_1_FFC0(gp) || sw->calm == TRUE) {
        sw->kind = 0;
    }
    target = fn_1_FF64(gp);
    if (!(target.z >= 50.0f + sw->pos.z) || fn_1_FFC0(gp)) {
        target = sw->pos;
        target.z = 1200.0f;
    }
    old.y = 0.0f;
    target.y = 0.0f;
    PSVECSubtract(&target, &old, &move);
    dist = PSVECMag(&move);
    if (M761_ISNAN(dist) || M761_ISINF(dist)) {
        move.x = 0.0f;
        move.y = 0.0f;
        move.z = 1.0f;
    }
    PSVECNormalize(&move, &move);
    PSVECScale(&move, &move, 0.8f * (6.6666665f * sw->speed));
    PSVECAdd(&sw->pos, &move, &sw->pos);
    M761_SwimClamp(sw);
    M761_SwimRise(sw);
}

/* Swimmer move: down the course in leaps. Float for a second, then leap: pitch up rising and down
   falling, splash on entering the water, and start again from the bottom of the dive. */
void fn_1_134B8(M761_SWIMMER *sw)
{
    switch (sw->jump) {
        case 0:
            M761_SwimRise(sw);
            sw->phase += 1.0 / 60.0;
            if (sw->phase < 1.0f) {
                break;
            }
            sw->jump++;
        case 1: {
            float velY = sw->vel.y;
            sw->vel.y -= 0.27240694f;
            velY = 0.5f * (sw->vel.y + velY);
            sw->pos.y += velY;
            if (sw->vel.y > 0.0f) {
                sw->rotTarget.x = -30.0f;
            }
            else {
                sw->rotTarget.x = 30.0f;
            }
            if (!sw->splashed && sw->pos.y < 0.0f) {
                fn_1_2570(sw->splash, &sw->pos, sw->scale);
                sw->splashed = TRUE;
            }
            if (sw->pos.y > -sw->radius) {
                break;
            }
            sw->rotTarget.x = 0.0f;
            sw->splashed = FALSE;
            sw->vel.y = lbl_1_rodata_9E8[0] * sw->speed;
            sw->phase = 0.0f;
            sw->jump = 0;
        }
    }
    sw->rot.x += 0.1f * (sw->rotTarget.x - sw->rot.x);
    sw->pos.z += 6.6666665f * sw->speed;
    M761_SwimClamp(sw);
}

/* Swimmer state: wait one to three seconds, then come out at a random start; its first run is
   always straight. */
void fn_1_137AC(M761_SWIMMER *sw)
{
    s32 kind;

    sw->waitTime += 1.0 / 60.0;
    if (sw->waitTime < sw->wait) {
        return;
    }
    sw->waitTime = 0.0f;
    sw->wait = 1.0f + fn_1_2BBB4(2.0f);
    sw->active = TRUE;
    fn_1_26F1C(&sw->model.model, 1);
    sw->count++;
    kind = 0;
    if (sw->count > 1) {
        kind = sw->kind;
    }
    M761_SwimMove(sw, kind);
    fn_1_5644(sw->shadow, 1.0f);
    M761_SETSTATE(sw, lbl_1_data_5A8);
}

/* Start event: begin waiting to come out. */
void fn_1_13B2C(M761_SWIMMER *sw)
{
    M761_SETSTATE(sw, lbl_1_data_5B4);
}

/* Result event: the swimmer calms down, surfaces level and takes a random size. */
void fn_1_13B70(M761_SWIMMER *sw)
{
    float scale;
    s32 i;

    sw->kind = 0;
    sw->pos.y = 0.0f;
    sw->rot.x = 0.0f;
    sw->rot.y = 0.0f;
    sw->rot.z = 0.0f;
    scale = 1.0f + fn_1_2BBB4(0.5f);
    fn_1_56DC(sw->shadow, 60.000004f * scale);
    for (i = 0; i < 6; i++) {
        fn_1_3D48(sw->wakes[i], 40.0f * scale);
    }
    fn_1_271F8(&sw->model.model, scale);
    sw->calm = TRUE;
}

/* Place a swimmer and size it: bigger swimmers are slower. */
void fn_1_13C78(M761_SWIMMER *sw, HuVecF *pos, HuVecF *rot, float scale)
{
    s32 i;

    sw->pos.x = pos->x;
    sw->pos.y = pos->y;
    sw->pos.z = pos->z;
    sw->rot.x = rot->x;
    sw->rot.y = rot->y;
    sw->rot.z = rot->z;
    sw->scale = scale;
    sw->radius = 40.0f * sw->scale;
    sw->speed = 1.0f / (0.5f * scale);
    if (sw->speed > 1.0f) {
        sw->speed = 1.0f;
    }
    fn_1_271F8(&sw->model.model, scale);
    fn_1_56DC(sw->shadow, 60.000004f * scale);
    for (i = 0; i < 6; i++) {
        fn_1_3D48(sw->wakes[i], 40.0f * scale);
    }
}

/* Member-function handler destructor (this file's copy). */
M761_PTMFHANDLER *fn_1_13DC4(M761_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_618;
        if (handler) {
            handler->vtbl = lbl_1_data_94;
        }
        if (del > 0) {
            fn_1_193B0(handler);
        }
    }
    return handler;
}

/* Delete the field (a second copy, not used). */
M761_FIELD *fn_1_13E30(M761_FIELD *field, s16 del)
{
    if (field) {
        lbl_1_bss_8 = NULL;
        if (del > 0) {
            fn_1_193B0(field);
        }
    }
    return field;
}

/* Register a bound member function as a handler for an event key (this file's copy). */
void fn_1_13E8C(M761_EVDISPATCH *disp, M761_BOUND *bound, s32 key)
{
    M761_PTMFHANDLER *handler = fn_1_192B0(sizeof(M761_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_94;
        handler->vtbl = lbl_1_data_618;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_2226C(disp, (M761_EVHANDLER *)handler, key);
}

/* Member-function handler: call the bound function with the message (this file's copy). */
void fn_1_13F3C(M761_PTMFHANDLER *handler, M761_EVMSG *msg)
{
    M761_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* The players in order of their groups. */
void fn_1_13F88(s32 *order, s32 num)
{
    M761_GroupOrder(order, num);
}

/* The first two players in order of their groups (the team order). */
void fn_1_1403C(s32 *out)
{
    s32 order[4];
    s32 i;

    M761_GroupOrder(order, 4);
    for (i = 0; i < 2; i++) {
        out[i] = order[i];
    }
}

/* The four players in order of their groups (not used). */
void fn_1_14118(s32 *out)
{
    s32 order[4];
    s32 i;

    M761_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

/* The four players in order of their groups (not used). */
void fn_1_141F4(s32 *out)
{
    s32 order[4];
    s32 i;

    M761_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

/* All eight player slots in order of their groups (not used). */
void fn_1_142D0(s32 *order)
{
    M761_GroupOrder(order, 8);
}

/* Sort a range of ints (std::sort as introsort, with a randomized pivot pick). */
void fn_1_1438C(s32 *first, s32 *last)
{
    s32 num;
    s32 *a;
    s32 *b;
    s32 *c;
    s32 *mid;
    s32 tmp;
    M761_PIVOT pred;

    for (;;) {
        num = last - first;
        if (num <= 1) {
            return;
        }
        if (num <= 20) {
            fn_1_14DF4(first, last);
            return;
        }
        if (!lbl_1_bss_6C) {
            lbl_1_bss_68 = -4;
            lbl_1_bss_6C = 1;
        }
        a = first + (num / 4 + lbl_1_bss_68 % 5);
        if (++lbl_1_bss_68 >= 5) {
            lbl_1_bss_68 = -4;
        }
        b = first + (num * 3 / 4 + lbl_1_bss_68 % 5);
        if (++lbl_1_bss_68 >= 5) {
            lbl_1_bss_68 = -4;
        }
        c = last - 1;
        fn_1_145F0(a, b, c);
        pred.pivot = c;
        mid = fn_1_146E0(first, c, &pred);
        if (mid == first) {
            tmp = *mid;
            *mid = *c;
            *c = tmp;
            mid++;
            pred.pivot = first;
            first = fn_1_14A0C(mid, last, &pred);
            continue;
        }
        if (mid - first < last - mid) {
            fn_1_1438C(first, mid);
            first = mid;
        }
        else {
            fn_1_1438C(mid, last);
            last = mid;
        }
    }
}

/* Order three ints in place. */
void fn_1_145F0(s32 *a, s32 *b, s32 *c)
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

/* Partition a range around the pivot: less first. */
s32 *fn_1_146E0(s32 *first, s32 *last, M761_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M761_LESS(*first, pred);
    last--;
    outLast = !M761_LESS(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M761_LESS(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M761_LESS(*first, pred)) {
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
        while (M761_LESS(*i, pred)) {
            i++;
        }
        while (!M761_LESS(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

/* Partition a range around the pivot: not greater first. */
s32 *fn_1_14A0C(s32 *first, s32 *last, M761_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M761_NOTGREATER(*first, pred);
    last--;
    outLast = !M761_NOTGREATER(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M761_NOTGREATER(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M761_NOTGREATER(*first, pred)) {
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
        while (M761_NOTGREATER(*i, pred)) {
            i++;
        }
        while (!M761_NOTGREATER(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

/* Insertion-sort a short range of ints. */
void fn_1_14DF4(s32 *first, s32 *last)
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

/* The three source files' static initializers, in link order. */
__declspec(section ".ctors") static void (*const lbl_1_ctors[])(void) = { fn_1_8338, fn_1_A79C, fn_1_101BC };

const float lbl_1_rodata_30[4] = { 5.0f, 10.0f, 20.0f, 28.0f };
const float lbl_1_rodata_80[3] = { -200.0f, 0.0f, 1e-45f };
const GXColor lbl_1_rodata_10C = { 0xE0, 0xFF, 0xFF, 0x00 };
const GXColor lbl_1_rodata_120 = { 0xE0, 0xFF, 0xFF, 0x00 };
const GXColor lbl_1_rodata_128 = { 0xE0, 0xFF, 0xFF, 0x00 };
const GXColor lbl_1_rodata_12C = { 0x00, 0x00, 0x40, 0xA0 };
const s32 lbl_1_rodata_130[3] = { 1127219200, 0, 1 };
const HuVecF lbl_1_rodata_144 = { 800.0f, 100.0f, -650.0f };
const HuVecF lbl_1_rodata_150 = { 0.0f, -22.5f, 0.0f };
const float lbl_1_rodata_18C[2] = { 0.0f, 1e-45f };
const s32 lbl_1_rodata_1B8[3] = { 1078853632, 0, 1 };
const u32 lbl_1_rodata_1C4[3] = { 0x8B0011, 0x8B0012, 0x8B0013 };
const HuVecF lbl_1_rodata_21C = { 1420.0f, 100.0f, 600.0f };
/* unreferenced data after it (a header table each file kept its own copy of) */
const s32 lbl_1_rodata_228[1] = { 1 };
const HuVecF lbl_1_rodata_22C[17] = { { 0.0f, 200.0f, 2169.65f }, { 0.0f, 150.92f, -300.0f }, { -570.54f, -100.92f, -1453.85f }, { -629.23f, -138.34f, -2328.12f }, { -196.07f, -304.26f, -3183.29f }, { -242.62f, -427.6f, -4296.43f }, { 1239.1f, -495.03f, -5546.39f }, { 1482.62f, -591.79f, -6358.47f }, { 77.55f, -1056.06f, -8086.6f }, { -407.39f, -1319.06f, -10747.37f }, { -995.43f, -1427.94f, -12114.57f }, { -159.29f, -1605.02f, -13153.2f }, { -724.89f, -1768.47f, -14568.6f }, { -1726.32f, -1812.28f, -16022.54f }, { -106.08f, -2252.85f, -17299.79f }, { 98.39f, -2621.66f, -20000.0f }, { 42.97f, -2700.0f, -22328.22f } };
const HuVecF lbl_1_rodata_2F8[12] = { { 0.0f, 200.0f, 2169.65f }, { 0.0f, 150.92f, 0.0f }, { -400.0f, -138.34f, -2200.0f }, { 0.0f, -427.6f, -4296.4f }, { 1200.0f, -495.03f, -6000.0f }, { 200.0f, -1056.06f, -8086.0f }, { -1000.0f, -1427.94f, -11800.0f }, { -600.0f, -1768.47f, -13000.0f }, { -1726.32f, -1812.28f, -16022.54f }, { -106.08f, -2252.85f, -17299.79f }, { 98.39f, -2621.66f, -20000.0f }, { 42.97f, -2700.0f, -22328.0f } };
const HuVecF lbl_1_rodata_388[12] = { { 0.0f, 200.0f, 2169.65f }, { 0.0f, 150.92f, 0.0f }, { -400.0f, -138.34f, -2200.0f }, { 0.0f, -427.6f, -4296.4f }, { 1200.0f, -495.03f, -5000.0f }, { 200.0f, -1056.06f, -8086.0f }, { -1000.0f, -1427.94f, -11800.0f }, { -600.0f, -1768.47f, -13000.0f }, { -1726.32f, -1812.28f, -16022.54f }, { -106.08f, -2252.85f, -17299.79f }, { 98.39f, -2621.66f, -20000.0f }, { 42.97f, -2700.0f, -22328.0f } };
const HuVecF lbl_1_rodata_418[12] = { { 0.0f, 200.0f, 2169.65f }, { 0.0f, 150.92f, 0.0f }, { -400.0f, -138.34f, -2200.0f }, { 100.0f, -427.6f, -4200.0f }, { 1400.0f, -495.03f, -4900.0f }, { 200.0f, -1056.06f, -8086.0f }, { -800.0f, -1427.94f, -11600.0f }, { -700.0f, -1768.47f, -12000.0f }, { -1500.0f, -1812.28f, -15000.0f }, { -106.08f, -2252.85f, -17300.0f }, { 98.39f, -2621.66f, -20000.0f }, { 42.97f, -2700.0f, -22328.0f } };
const float lbl_1_rodata_4A8[3] = { 0.0f, 0.0f, 1e-45f };
const u32 lbl_1_rodata_4B4[2] = { 0x8B0015, 0x8B0016 };
const s32 lbl_1_rodata_528[2] = { 2097152, 0 };
const s32 lbl_1_rodata_530[5] = { 1074528256, 0, 1078853632, 0, 1 };
const float lbl_1_rodata_620[2] = { 100.0f, 0.0f };
const u32 lbl_1_rodata_628[1] = { 1 };
const HuVecF lbl_1_rodata_62C[17] = { { 0.0f, 200.0f, 2169.65f }, { 0.0f, 150.92f, -300.0f }, { -570.54f, -100.92f, -1453.85f }, { -629.23f, -138.34f, -2328.12f }, { -196.07f, -304.26f, -3183.29f }, { -242.62f, -427.6f, -4296.43f }, { 1239.1f, -495.03f, -5546.39f }, { 1482.62f, -591.79f, -6358.47f }, { 77.55f, -1056.06f, -8086.6f }, { -407.39f, -1319.06f, -10747.37f }, { -995.43f, -1427.94f, -12114.57f }, { -159.29f, -1605.02f, -13153.2f }, { -724.89f, -1768.47f, -14568.6f }, { -1726.32f, -1812.28f, -16022.54f }, { -106.08f, -2252.85f, -17299.79f }, { 98.39f, -2621.66f, -20000.0f }, { 42.97f, -2700.0f, -22328.22f } };
const GXColor lbl_1_rodata_718 = { 0x64, 0xC8, 0xA0, 0x50 };
const float lbl_1_rodata_71C[2][3] = { { 0.02f, 0.0f, 0.0f }, { 0.0f, 0.02f, 0.0f } };
const float lbl_1_rodata_734[2][3] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.01f, 0.0f } };
/* unreferenced data after it (a header table each file kept its own copy of) */
const s32 lbl_1_rodata_74C[2] = { 0, 1 };
const u32 lbl_1_rodata_754[11] = { 0xB00000, 0xB00001, 0xB00002, 0xB00003, 0xB0000A, 0xAA0020, 0xAA0021, 0xAA0022, 0xB0001B, 0xB0001F, 0xAA0031 };
const float lbl_1_rodata_7D8[2] = { 10.0f, 7.5f };
const s32 lbl_1_rodata_8E0[5] = { 1074528256, 0, 1078853632, 0, 1 };
const u32 lbl_1_rodata_8F4[2] = { 0x8B000E, 0x8B000F };
const float lbl_1_rodata_9E8[6] = { 13.333333f, 0.0f, 1.75f, 0.0f, 2.125f, 0.0f };
M761_PTMF lbl_1_data_0 = { 0, -1, fn_1_E10 };
M761_PTMF lbl_1_data_C = { 0, -1, fn_1_107C };
M761_PTMF lbl_1_data_18 = { 0, -1, fn_1_67C };
M761_PTMF lbl_1_data_24 = { 0, -1, fn_1_680 };
s32 lbl_1_data_30[6] = { 0, 0, 0, 0, 0, 0 };
void *lbl_1_data_48[5] = { NULL, NULL, fn_1_50C, fn_1_62C, fn_1_1178 };
void *lbl_1_data_5C[5] = { NULL, NULL, fn_1_117C, fn_1_CC, fn_1_1178 };
void *lbl_1_data_70[5] = { NULL, NULL, fn_1_1120, NULL, fn_1_1178 };
void *lbl_1_data_84[4] = { NULL, NULL, fn_1_12F0, fn_1_135C };
void *lbl_1_data_94[5] = { NULL, NULL, fn_1_1298, NULL, NULL };
void *lbl_1_data_A8[4] = { NULL, NULL, fn_1_5568, fn_1_5684 };
void *lbl_1_data_B8[4] = { NULL, NULL, fn_1_4438, fn_1_44C0 };
void *lbl_1_data_C8[4] = { NULL, NULL, fn_1_3C24, fn_1_3D64 };
void *lbl_1_data_D8[4] = { NULL, NULL, fn_1_3434, fn_1_3578 };
void *lbl_1_data_E8[4] = { NULL, NULL, fn_1_2A28, fn_1_2AA0 };
void *lbl_1_data_F8[9] = { NULL, NULL, fn_1_142C, fn_1_14D0, NULL, NULL, fn_1_5B5C, fn_1_5B54, fn_1_14D4 };
void *lbl_1_data_11C[9] = { NULL, NULL, fn_1_5ACC, NULL, NULL, NULL, fn_1_5B4C, NULL, NULL };
void *lbl_1_data_140[4] = { NULL, NULL, fn_1_63A0, fn_1_6CF0 };
char lbl_1_data_150[] = "vector::insert length error\n";
char lbl_1_data_16D[] = "Memory allocation failure";
void *lbl_1_data_188[12] = { NULL, NULL, fn_1_7A88, fn_1_7B60, fn_1_7BE8, fn_1_828C, NULL, NULL, fn_1_8374, fn_1_836C, fn_1_7C20, NULL };
M761_PTMF lbl_1_data_1B8 = { 0, -1, fn_1_8C04 };
M761_PTMF lbl_1_data_1C4 = { 0, -1, fn_1_8D88 };
M761_PTMF lbl_1_data_1D0 = { 0, -1, fn_1_8AF8 };
M761_PTMF lbl_1_data_1DC = { 0, -1, fn_1_8AF8 };
M761_PTMF lbl_1_data_1E8 = { 0, -1, fn_1_8A08 };
M761_PTMF lbl_1_data_1F4 = { 0, -1, fn_1_8A04 };
M761_PTMF lbl_1_data_200 = { 0, -1, fn_1_8A04 };
void *lbl_1_data_20C[4] = { NULL, NULL, fn_1_86FC, fn_1_8778 };
void *lbl_1_data_21C[5] = { NULL, NULL, fn_1_8F54, fn_1_8FC0, NULL };
M761_PTMF lbl_1_data_230 = { 0, -1, fn_1_A2EC };
M761_PTMF lbl_1_data_23C = { 0, -1, fn_1_A48C };
M761_PTMF lbl_1_data_248 = { 0, -1, fn_1_A0B8 };
M761_PTMF lbl_1_data_254 = { 0, -1, fn_1_A1E0 };
M761_PTMF lbl_1_data_260 = { 0, -1, fn_1_A0B8 };
M761_PTMF lbl_1_data_26C = { 0, -1, fn_1_A0B4 };
M761_PTMF lbl_1_data_278 = { 0, -1, fn_1_A0B4 };
void *lbl_1_data_284[4] = { NULL, NULL, fn_1_9E34, fn_1_9EB0 };
void *lbl_1_data_294[18] = { NULL, NULL, fn_1_9948, fn_1_9A0C, (void *)0x76656374, (void *)0x6F723A3A, (void *)0x696E7365, (void *)0x7274206C, (void *)0x656E6774, (void *)0x68206572, (void *)0x726F720A, (void *)0x004D656D, (void *)0x6F727920, (void *)0x616C6C6F, (void *)0x63617469, (void *)0x6F6E2066, (void *)0x61696C75, (void *)0x72650000 };
void *lbl_1_data_2DC[5] = { NULL, NULL, fn_1_A6D0, fn_1_A684, NULL };
M761_PTMF lbl_1_data_2F0 = { 0, -1, fn_1_AFD4 };
M761_PTMF lbl_1_data_2FC = { 0, -1, fn_1_B104 };
M761_PTMF lbl_1_data_308 = { 0, -1, fn_1_B148 };
M761_PTMF lbl_1_data_314 = { 0, -1, fn_1_AC94 };
M761_PTMF lbl_1_data_320 = { 0, -1, fn_1_AF1C };
M761_PTMF lbl_1_data_32C = { 0, -1, fn_1_AC98 };
M761_PTMF lbl_1_data_338 = { 0, -1, fn_1_AF1C };
M761_PTMF lbl_1_data_344 = { 0, -1, fn_1_AC94 };
void *lbl_1_data_350[4] = { NULL, NULL, fn_1_B3E4, fn_1_AC40 };
void *lbl_1_data_360[4] = { NULL, NULL, fn_1_B578, fn_1_B5E4 };
s32 lbl_1_data_370[1] = { 0 };
void *lbl_1_data_374[4] = { NULL, NULL, fn_1_C2CC, fn_1_C470 };
void *lbl_1_data_384[4] = { NULL, NULL, fn_1_BD10, fn_1_BDF8 };
void *lbl_1_data_394[9] = { NULL, NULL, fn_1_B8AC, fn_1_BA08, NULL, NULL, fn_1_CB04, fn_1_CAFC, fn_1_BA0C };
char lbl_1_data_3B8[] = "vector length error\n";
char lbl_1_data_3CD[] = "Memory allocation failure";
M761_PTMF lbl_1_data_408 = { 0, -1, fn_1_F394 };
M761_PTMF lbl_1_data_414 = { 0, -1, fn_1_F500 };
M761_PTMF lbl_1_data_420 = { 0, -1, fn_1_F69C };
M761_PTMF lbl_1_data_42C = { 0, -1, fn_1_F8CC };
M761_PTMF lbl_1_data_438 = { 0, -1, fn_1_FC10 };
M761_PTMF lbl_1_data_444 = { 0, -1, fn_1_FD80 };
M761_PTMF lbl_1_data_450 = { 0, -1, fn_1_DDB0 };
M761_PTMF lbl_1_data_45C = { 0, -1, fn_1_DDBC };
M761_PTMF lbl_1_data_468 = { 0, -1, fn_1_E5E4 };
M761_PTMF lbl_1_data_474 = { 0, -1, fn_1_E5E8 };
M761_PTMF lbl_1_data_480 = { 0, -1, fn_1_EDC0 };
M761_PTMF lbl_1_data_48C = { 0, -1, fn_1_EF7C };
M761_PTMF lbl_1_data_498 = { 0, -1, fn_1_F2F0 };
s32 lbl_1_data_4A4[21] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
void *lbl_1_data_4F8[4] = { NULL, NULL, fn_1_D504, fn_1_DB04 };
void *lbl_1_data_508[4] = { NULL, NULL, fn_1_10104, fn_1_10170 };
M761_PTMF lbl_1_data_518 = { 0, -1, fn_1_13B2C };
M761_PTMF lbl_1_data_524 = { 0, -1, fn_1_13B70 };
M761_PTMF lbl_1_data_530 = { 0, -1, fn_1_12904 };
M761_PTMF lbl_1_data_53C = { 0, -1, fn_1_12D60 };
M761_PTMF lbl_1_data_548 = { 0, -1, fn_1_12E90 };
M761_PTMF lbl_1_data_554 = { 0, -1, fn_1_130DC };
M761_PTMF lbl_1_data_560 = { 0, -1, fn_1_134B8 };
s32 lbl_1_data_56C[12] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
M761_PTMF lbl_1_data_59C = { 0, -1, fn_1_137AC };
M761_PTMF lbl_1_data_5A8 = { 0, -1, fn_1_12CB4 };
M761_PTMF lbl_1_data_5B4 = { 0, -1, fn_1_137AC };
void *lbl_1_data_5C0[4] = { NULL, NULL, fn_1_120D4, fn_1_121A4 };
void *lbl_1_data_5D0[18] = { NULL, NULL, fn_1_10670, fn_1_1076C, (void *)0x76656374, (void *)0x6F723A3A, (void *)0x696E7365, (void *)0x7274206C, (void *)0x656E6774, (void *)0x68206572, (void *)0x726F720A, (void *)0x004D656D, (void *)0x6F727920, (void *)0x616C6C6F, (void *)0x63617469, (void *)0x6F6E2066, (void *)0x61696C75, (void *)0x72650000 };
void *lbl_1_data_618[4] = { NULL, NULL, fn_1_13DC4, fn_1_13F3C };
s8 lbl_1_bss_0;
M761_COURSE *lbl_1_bss_4;
M761_FIELD *lbl_1_bss_8;
M761_TEAMS *lbl_1_bss_C;
M761_TEXHOLD *lbl_1_bss_10;
M761_STAGECAM *lbl_1_bss_18;
M761_CROWD *lbl_1_bss_20;
s32 lbl_1_bss_28;
s32 lbl_1_bss_2C;
s32 lbl_1_bss_30;
s32 lbl_1_bss_40;
s32 lbl_1_bss_44;
s32 lbl_1_bss_48;
s32 lbl_1_bss_50;
s32 lbl_1_bss_54;
s32 lbl_1_bss_58;
s8 lbl_1_bss_5C;
s8 lbl_1_bss_60;
s32 lbl_1_bss_68;
s8 lbl_1_bss_6C;
