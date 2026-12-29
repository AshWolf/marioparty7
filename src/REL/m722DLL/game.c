#include "REL/m722DLL.h"
#include "REL/m722DLL_vec.h"
#include "game/mg/score.h"
#include "game/mic.h"
#include "game/mg/colman.h"
double pow(double x, double y); /* nomath.h leaves it out */

/* GXTexCoord2u8 has no FIFO inline in this SDK's GXVert.h. */
static inline void M722_TexCoord2u8(u8 s, u8 t)
{
    GXWGFifo.u8 = s;
    GXWGFifo.u8 = t;
}
void fn_800A7FB0(Quaternion *src, Quaternion *dst); /* PSQUATNormalize */

/* m722: an engine REL (see lib.c). The game code below is the minigame itself. */


void __construct_array(void *block, void *ctor, void *dtor, u32 size, u32 num);
void __destroy_arr(void *block, void *dtor, u32 size, u32 num);

static inline void *M722_VecData(M722_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M722_VecFree(M722_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_1379C(data);
}

static inline void M722_VecInit(M722_VECTOR *vec)
{
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
}



#define M722_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M722_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))
#define M722_SETSTATE(obj, lbl)      \
    {                                \
        M722_PTMF next = lbl;        \
        (obj)->state = next;         \
    }
/* Virtual deleting destructor of a listener (vtable at 0x8). */
#define M722_VDEL(obj, del) ((void *(*)(void *, s16))((M722_LISTENER *)(obj))->vtbl[2])((obj), (del))
/* An absolute value written as a macro: its argument is evaluated again for the result. */
#define M722_ABS(x) ((x) < 0 ? -(x) : (x))

/* A handler that calls a member function on an object (registered with an event dispatcher). */
typedef struct M722_PTMFHANDLER_s {
    void **vtbl; /* 0x00 */
    M722_PTMF ptmf; /* 0x04 */
    void *obj; /* 0x10 */
} M722_PTMFHANDLER;

typedef struct M722_BOUND_s {
    M722_PTMF ptmf;
    void *obj;
} M722_BOUND;

/* ---- The game (game.c) ---- */
/* MSL's fpclassify for a float: 1 NaN, 2 infinite, 3 zero, 4 normal, 5 subnormal. */
static inline int M722_FpClass(float x)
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
#define M722_ISNAN(x) (M722_FpClass(x) == 1)
#define M722_ISINF(x) (M722_FpClass(x) == 2)

static inline M722_TREENODE **M722_TreeRootRef(M722_TREENODE **p)
{
    return p;
}
#define M722_TreeRoot(tree) (*M722_TreeRootRef(&(tree)->root))

/* from m727DLL */
#define M722_DEG2RAD(d) ((float)(3.141592653589793 * (d) / 180.0))

/* from m735DLL */
typedef struct M722_DLNODE_s {
    struct M722_DLNODE_s *prev; /* 0x00 */
    struct M722_DLNODE_s *next; /* 0x04 */
} M722_DLNODE;

/* from m735DLL */
typedef struct M722_DLIST_s {
    u32 size; /* 0x00 */
    M722_DLNODE head; /* 0x04 */
} M722_DLIST;

/* from m753DLL */
typedef struct M722_EASE_s {
    s32 max; /* 0x00 */
    s32 count; /* 0x04 */
    float cur; /* 0x08 */
    float from; /* 0x0C */
    float to; /* 0x10 */
} M722_EASE;

/* from m749DLL */
typedef struct M722_FISH_s {
    HuVecF pos; /* 0x00 */
    HuVecF vel; /* 0x0C */
    M722_QUAT rot; /* 0x18 */
} M722_FISH;

/* from m735DLL */
#define M722_LESS(x, pred) ((x) < *(pred)->pivot)

/* from m727DLL */
typedef struct M722_MOVER_s {
    HuVecF pos; /* 0x00 */
    HuVecF dir; /* 0x0C: the current heading */
    HuVecF targetDir; /* 0x18 */
    float yaw; /* 0x24: degrees */
    float targetYaw; /* 0x28 */
} M722_MOVER;

/* from m735DLL */
#define M722_NOTGREATER(x, pred) (!(*(pred)->pivot < (x)))

/* from m783DLL */
typedef struct M722_PCAM_s {
    M722_LISTENER listener; /* 0x00 */
    M722_CAMERA cam; /* 0x10 */
    M722_PTMF state; /* 0x34 */
    s32 index; /* 0x40 */
    u16 mask; /* 0x44 */
    M722_CAMQUAT pose0; /* 0x48 */
    M722_CAMQUAT pose1; /* 0x64 */
    M722_EASE ease; /* 0x80 */
    Mtx mtx; /* 0x94: view matrix */
    M722_DEBUGCAM dbg; /* 0xC4 */
} M722_PCAM;

/* from m735DLL */
typedef struct M722_PIVOT_s {
    u8 op;
    s32 *pivot;
} M722_PIVOT;

/* from m749DLL */
typedef struct M722_SCHOOL_s {
    M722_LISTENER base; /* 0x00 */
    HuVecF center; /* 0x10 */
    float radius; /* 0x1C */
    M722_VECTOR models; /* 0x20: vector<M722_MODEL> */
    M722_VECTOR fish; /* 0x2C: vector<M722_FISH> */
} M722_SCHOOL;

/* from m735DLL */
typedef struct M722_SCOREBOX_s {
    void **vtbl; /* 0x00 */
    s16 gid; /* 0x04 */
    s32 chars; /* 0x08: number of character icons */
    s32 w; /* 0x0C */
    s32 h; /* 0x10 */
    s32 xmin; /* 0x14: -1 for no bound */
    s32 xmax; /* 0x18 */
    s32 ymin; /* 0x1C */
    s32 ymax; /* 0x20 */
    float x; /* 0x24 */
    float y; /* 0x28 */
} M722_SCOREBOX;

/* from m727DLL */
#define M722_TREE_END(tree) ((M722_TREENODE *)&(tree)->root)

/* from m727DLL */
#define M722_TREE_PARENT(node) ((M722_TREENODE *)((node)->parentColor & ~1))

/* from m727DLL */
#define M722_TREE_RED(node) ((node)->parentColor & 1)

/* from m753DLL */
typedef struct M722_SCRCOPY_s {
    M722_LISTENER listener; /* 0x00 */
    M722_HOOKOBJ hook; /* 0x10 */
    GXTexObj tex; /* 0x18 */
    M722_VECTOR buf; /* 0x38: vector<u8> */
    s32 cam; /* 0x44 */
} M722_SCRCOPY;

/* from m753DLL */
typedef struct M722_WATER_s {
    M722_LISTENER listener; /* 0x00 */
    M722_MODEL model; /* 0x10 */
    u8 pad12[2];
    M722_SCRCOPY *copy; /* 0x14 */
    ANIMDATA *wave; /* 0x18 */
    ANIMDATA *wave2; /* 0x1C */
    s32 cam; /* 0x20 */
    float scroll; /* 0x24 */
    float scroll2; /* 0x28 */
} M722_WATER;
/* ---- m722 game types ---- */
typedef struct M722_HERO_s M722_HERO;
typedef struct M722_FOE_s M722_FOE;


/* A copy of the screen in a texture (fn_1_5E54). */
typedef struct M722_SCREEN_s {
    GXTexObj tex; /* 0x00 */
    void *buf; /* 0x20 */
} M722_SCREEN;

/* A drawing layer: a listener with a hook model and a list of things to draw (fn_1_7F2C). */
typedef struct M722_LAYER_s {
    M722_LISTENER listener; /* 0x00 */
    M722_HOOKOBJ hook; /* 0x10 */
    M722_DLIST list; /* 0x18 */
    u32 dataNum; /* 0x24 */
} M722_LAYER;

/* The field: models, the camera, the screen hooks and the objects on it (0x118). */
typedef struct M722_WORLD_s {
    M722_GOBJMAN man; /* 0x000 */
    M722_MODEL model30; /* 0x030 */
    M722_MODEL stage; /* 0x032: 0x640000 */
    M722_MODEL model34; /* 0x034: 0x640003 */
    M722_MODEL model36; /* 0x036: 0x640002 */
    M722_MODEL model38; /* 0x038: 0x640001 */
    M722_MODEL model3A; /* 0x03A: 0x640004 */
    M722_MODEL model3C; /* 0x03C: 0x640005 */
    M722_MODEL foeA[3]; /* 0x03E: 0x640006 + 4 * player order */
    M722_MODEL foeB[3]; /* 0x044: 0x64000A + ... */
    M722_MODEL foeC[3]; /* 0x04A: 0x64000E + ... */
    M722_CAMMOTION cammot; /* 0x050 */
    M722_CAMERA cam; /* 0x06C */
    M722_DEBUGCAM dbg; /* 0x090 */
    M722_MODEL modelB8; /* 0x0B8: 0x640018 */
    M722_LAYER layer; /* 0x0BC */
    struct M722_FXLAYER_s *fx; /* 0x0E4 */
    struct M722_BIG_s *big; /* 0x0E8 */
    M722_SHADOW *shadow; /* 0x0EC */
    struct M722_SCHOOL_s *school; /* 0x0F0 */
    M722_SCREEN *scrA; /* 0x0F4 */
    M722_SCREEN *scrB; /* 0x0F8 */
    M722_MODEL modelFC; /* 0x0FC: 0x640019 */
    M722_LISTENER *items[6]; /* 0x100 */
} M722_WORLD;

/* The game (0x370). */
typedef struct M722_GAME_s {
    M722_MGCORE core; /* 0x000 */
    M722_THREAD thread; /* 0x030 */
    M722_WORLD *world; /* 0x368 */
    M722_TIMER timer; /* 0x36C */
} M722_GAME;

/* Swaps an owned pointer for a new object, deleting the old one with DEL. */
#define M722_RESET(slot, obj, DEL)  \
    {                               \
        void *new_ = (obj);         \
        if ((slot) != new_) {       \
            DEL;                    \
            *(void **)&(slot) = new_; \
        }                           \
    }
#define M722_VDELP(p)                   \
    {                                   \
        void *old_ = (p);               \
        if (old_) {                     \
            old_ = M722_VDEL(old_, 1);  \
        }                               \
    }

/* A state: its name and update, enter and leave handlers. */
typedef struct M722_STATEDEF_s {
    char *name; /* 0x00 */
    M722_PTMF update; /* 0x04 */
    M722_PTMF enter; /* 0x10 */
    M722_PTMF leave; /* 0x1C */
} M722_STATEDEF;

typedef struct M722_STATEPAIR_s {
    s32 key;
    M722_STATEDEF def;
} M722_STATEPAIR;

/* The hero, player 0 (lbl_1_bss_4C; 0xC8, event 0, vtbl lbl_1_data_E8). States:
   0 idle, 1 run, 2 hit (by a flag), 3 win. */
struct M722_HERO_s {
    M722_LISTENER listener; /* 0x00 */
    M722_PLAYER *player; /* 0x10 */
    float stateTime; /* 0x14 */
    HuVecF start; /* 0x18 */
    HuVecF pos; /* 0x24 */
    HuVecF oldPos; /* 0x30 */
    M722_TAGPT tag; /* 0x3C */
    M722_MOVER mover; /* 0x58 */
    HuVecF vel; /* 0x84 */
    float stickX; /* 0x90 */
    float stickY; /* 0x94 */
    float stickMag; /* 0x98 */
    u8 caught; /* 0x9C */
    s32 hitSide; /* 0xA0: 1 when hit from the front */
    u8 running; /* 0xA4 */
    s32 step; /* 0xA8 */
    M722_TREE states; /* 0xAC */
    s32 state; /* 0xBC */
    u32 padC0; /* 0xC0 */
    void *ai; /* 0xC4 */
};

/* The computer's control of a hero (0x24, made by fn_1_591C). */
typedef struct M722_AI_s {
    M722_HERO *hero; /* 0x00 */
    HuVecF force; /* 0x04: where to push the stick */
    u8 pad10[0xC];
    s32 level; /* 0x1C */
    s32 timer; /* 0x20 */
} M722_AI;

/* A water ball the foes throw (fn_1_6CE0; 0x60, event 4, vtbl lbl_1_data_154): it falls,
   bounces on the floor and bursts on a hero, on the water or at the end. */
typedef struct M722_FLAG_s {
    M722_LISTENER listener; /* 0x00 */
    M722_MODEL model; /* 0x10 */
    u32 tex; /* 0x14 */
    M722_SCREEN *scr; /* 0x18 */
    u8 burst; /* 0x1C */
    HuVecF pos; /* 0x20 */
    HuVecF vel; /* 0x2C */
    float endTime; /* 0x38 */
    float scale; /* 0x3C */
    float wobble; /* 0x40 */
    HuVecF scroll; /* 0x44: the warp texture's offset */
    M722_QUAT rot; /* 0x50 */
} M722_FLAG;

/* The tilting floor (lbl_1_bss_38; fn_1_A3E4, 0x7C, event 2, vtbl lbl_1_data_250): it leans
   toward the hero, and eases from one tilt to another. */
typedef struct M722_FLOOR_s {
    M722_LISTENER listener; /* 0x00 */
    float f10[3]; /* 0x10 */
    M722_QUAT from; /* 0x1C */
    M722_QUAT to; /* 0x2C */
    M722_QUAT cur; /* 0x3C */
    M722_PLANE plane; /* 0x4C */
    M722_MODEL *modelA; /* 0x5C */
    M722_MODEL *modelB; /* 0x60 */
    s32 time; /* 0x64 */
    M722_EASE ease; /* 0x68 */
} M722_FLOOR;

/* The water ring around the field (fn_1_6064; 0xA50, event 3, vtbl lbl_1_data_13C): a
   strip of 64 segments between two radii, drawn with the screen copies through indirect warps. */
typedef struct M722_BIG_s {
    M722_LISTENER listener; /* 0x000 */
    M722_MODEL model; /* 0x010 */
    HuVecF verts[128]; /* 0x014: inner and outer edge, by segment */
    float st[128][2]; /* 0x614 */
    u32 texA; /* 0xA14 */
    u32 texB; /* 0xA18 */
    M722_SCREEN *scrA; /* 0xA1C */
    M722_SCREEN *scrB; /* 0xA20 */
    float wave; /* 0xA24 */
    float spin; /* 0xA28 */
    HuVecF spinDir; /* 0xA2C */
    M722_GXCACHE cache; /* 0xA38 */
} M722_BIG;

/* A foe (fn_1_C494; 0x164). */
/* A foe, players 1 to 3 (lbl_1_bss_50; fn_1_C494, 0x164, event 1, vtbl lbl_1_data_32C): it
   rides round the ring, turns with the stick and throws water balls. States: 0 idle, 3 demo. */
struct M722_FOE_s {
    M722_LISTENER listener; /* 0x000 */
    M722_SPHERE body; /* 0x010: its place on the ring, radius 120 */
    HuVecF oldPos; /* 0x020 */
    HuVecF vel; /* 0x02C */
    HuVecF ripplePos; /* 0x038: where it last left a ripple */
    float nextThrow; /* 0x044 */
    float speed; /* 0x048: -1 to 1, from the stick */
    float oldSpeed; /* 0x04C */
    float curSpeed; /* 0x050 */
    float stunEnd; /* 0x054 */
    u8 throwing; /* 0x058 */
    struct M722_FOEAI_s *ai; /* 0x05C */
    M722_EASE shake; /* 0x060 */
    M722_PLAYER *player; /* 0x074 */
    M722_TAGPT tag; /* 0x078 */
    M722_MODEL *modelA; /* 0x094 */
    M722_MODEL *modelB; /* 0x098 */
    M722_MODEL *modelC; /* 0x09C */
    M722_OBJMTX seat; /* 0x0A0: "pc_position" */
    M722_OBJMTX gun; /* 0x0F4: "shoot_position" */
    M722_TREE states; /* 0x148 */
    s32 state; /* 0x158 */
    s32 step; /* 0x15C */
    float stateTime; /* 0x160 */
};

/* The computer's control of a foe (0x1C, made by fn_1_E77C). */
typedef struct M722_FOEAI_s {
    M722_FOE *foe; /* 0x00 */
    u8 pad4[0xC];
    s32 level; /* 0x10 */
    s32 count; /* 0x14 */
    float delay; /* 0x18 */
} M722_FOEAI;

/* The effects layer (fn_1_9210; 0x28, lbl_1_bss_68). */
/* A water droplet of a splash (0x20). */
typedef struct M722_DROP_s {
    HuVecF pos; /* 0x00 */
    HuVecF vel; /* 0x0C */
    double size; /* 0x18 */
} M722_DROP;

typedef struct M722_FXLAYER_s {
    M722_LISTENER listener; /* 0x00 */
    M722_HOOKOBJ hook; /* 0x10 */
    M722_SCREEN *scr; /* 0x18 */
    M722_DLIST list; /* 0x1C */
} M722_FXLAYER;

/* A ripple on the floor (0x14). */
typedef struct M722_RIPPLE_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
    float life; /* 0x10 */
} M722_RIPPLE;

/* A swimmer going round the field on a path (fn_1_AD18; 0x5C, event 6, vtbl lbl_1_data_278). */
typedef struct M722_SWIMMER_s {
    M722_LISTENER listener; /* 0x00 */
    M722_MOTMODEL mm; /* 0x10 */
    M722_MODEL path; /* 0x20: 0x640013 + n, the path it follows */
    M722_MODEL wake; /* 0x22: 0x640020 + n */
    HuVecF oldPos; /* 0x24 */
    HuVecF pos; /* 0x30 */
    s32 laps; /* 0x3C */
    M722_TAGPT tag; /* 0x40 */
} M722_SWIMMER;

#define M722_FISHAT(school, i) (((M722_FISH *)(school)->fish.data)[i])
#define M722_FISHMDL(school, i) (&((M722_MODEL *)(school)->models.data)[i])
extern const s32 lbl_1_rodata_10[];
extern const s32 lbl_1_rodata_30[];
extern const s32 lbl_1_rodata_54[];
extern const s32 lbl_1_rodata_90[];
extern const s32 lbl_1_rodata_C4[];
extern const s32 lbl_1_rodata_144[];
extern const s32 lbl_1_rodata_154[];
extern const float lbl_1_rodata_160[];
extern const s32 lbl_1_rodata_168[];
extern const s32 lbl_1_rodata_17C[];
extern const s32 lbl_1_rodata_188[];
extern const float lbl_1_rodata_1F8[];
extern const float lbl_1_rodata_248[][3];
extern const GXVtxDescList lbl_1_rodata_260[];
extern const GXVtxAttrFmtList lbl_1_rodata_278[];
extern const s32 lbl_1_rodata_2C8[];
extern const float lbl_1_rodata_318[][3];
extern const GXVtxDescList lbl_1_rodata_378[];
extern const GXVtxAttrFmtList lbl_1_rodata_398[];
extern const GXVtxDescList lbl_1_rodata_424[];
extern const GXVtxAttrFmtList lbl_1_rodata_43C[];
extern const s8 lbl_1_rodata_480[];
extern const u16 lbl_1_rodata_4C0[];
extern const u8 lbl_1_rodata_4E0[];
extern const HuVecF lbl_1_rodata_518;
extern const float lbl_1_rodata_558[];
extern const s32 lbl_1_rodata_560[];
extern const float lbl_1_rodata_624[];
extern const HuVecF lbl_1_rodata_630;
extern const u32 lbl_1_rodata_63C[];
extern const s32 lbl_1_rodata_66C[];
extern const HuVecF lbl_1_rodata_6AC;
extern const HuVecF lbl_1_rodata_6C8;
extern const float lbl_1_rodata_704[];
extern const float lbl_1_rodata_718[];
extern const float lbl_1_rodata_734[];
extern char lbl_1_data_4[];
extern void *lbl_1_data_10[];
extern M722_PTMF lbl_1_data_44;
extern M722_PTMF lbl_1_data_50;
extern M722_PTMF lbl_1_data_5C;
extern M722_PTMF lbl_1_data_68;
extern M722_PTMF lbl_1_data_74;
extern M722_PTMF lbl_1_data_80;
extern M722_PTMF lbl_1_data_8C;
extern M722_PTMF lbl_1_data_98;
extern M722_PTMF lbl_1_data_A4;
extern M722_PTMF lbl_1_data_B0;
extern M722_PTMF lbl_1_data_BC;
extern M722_PTMF lbl_1_data_C8;
extern char lbl_1_data_D4[];
extern char lbl_1_data_D9[];
extern char lbl_1_data_DE[];
extern char lbl_1_data_E2[];
extern void *lbl_1_data_E8[];
extern char lbl_1_data_F8[];
extern char lbl_1_data_113[];
extern void *lbl_1_data_13C[];
extern void *lbl_1_data_154[];
extern char lbl_1_data_164[];
extern char lbl_1_data_181[];
extern void *lbl_1_data_1A4[];
extern void *lbl_1_data_1C8[];
extern char lbl_1_data_1E8[];
extern void *lbl_1_data_20C[];
extern char lbl_1_data_230[];
extern void *lbl_1_data_250[];
extern char lbl_1_data_260[];
extern void *lbl_1_data_268[];
extern void *lbl_1_data_278[];
extern char lbl_1_data_288[];
extern char lbl_1_data_29D[];
extern M722_PTMF lbl_1_data_2BC;
extern M722_PTMF lbl_1_data_2C8;
extern M722_PTMF lbl_1_data_2D4;
extern M722_PTMF lbl_1_data_2E0;
extern M722_PTMF lbl_1_data_2EC;
extern M722_PTMF lbl_1_data_2F8;
extern char lbl_1_data_304[];
extern char lbl_1_data_310[];
extern char lbl_1_data_31F[];
extern char lbl_1_data_324[];
extern void *lbl_1_data_32C[];
extern char lbl_1_data_33C[];
extern char lbl_1_data_357[];
extern s32 lbl_1_bss_0;
extern s32 lbl_1_bss_4;
extern s32 lbl_1_bss_8;
extern s32 lbl_1_bss_10;
extern s32 lbl_1_bss_14;
extern s32 lbl_1_bss_18;
extern float lbl_1_bss_20;
extern u8 lbl_1_bss_24;
extern u8 lbl_1_bss_25;
extern s32 lbl_1_bss_28[];
extern M722_FLOOR *lbl_1_bss_38;
extern M722_PLAYER *lbl_1_bss_3C[];
extern M722_HERO *lbl_1_bss_4C;
extern M722_FOE *lbl_1_bss_50[];
extern M722_WORLD *lbl_1_bss_5C;
extern s32 lbl_1_bss_60;
extern s8 lbl_1_bss_64;
extern struct M722_FXLAYER_s *lbl_1_bss_68;
extern M722_LAYER *lbl_1_bss_6C;
extern M722_TREE *lbl_1_bss_70;
extern float lbl_1_bss_80;
extern float lbl_1_bss_84;
extern float lbl_1_bss_88;
extern float lbl_1_bss_8C;
extern float lbl_1_bss_90;
extern float lbl_1_bss_94;
extern float lbl_1_bss_98;
extern float lbl_1_bss_9C;
extern u8 lbl_1_bss_A0;
extern float lbl_1_bss_A8;
extern Mtx lbl_1_bss_AC;
extern u8 lbl_1_bss_DC;
extern float lbl_1_bss_E0;
extern float lbl_1_bss_E4;
extern M722_FISH lbl_1_bss_E8;
extern float lbl_1_bss_110;
extern s32 lbl_1_bss_118;
extern s8 lbl_1_bss_11C;
void fn_1_60(void);
double fn_1_E0(double sec);
s32 fn_1_F4(s32 sec);
void fn_1_FC(s16 cam, s16 layer, void *data);
void fn_1_194(s16 cam, s16 layer, void *data);
void fn_1_1C0(s16 cam, s16 layer, void *data);
void fn_1_1EC(s16 cam, s16 layer, void *data);
void fn_1_2BC(s16 cam, s16 layer, void *data);
M722_WORLD *fn_1_2DC(M722_WORLD *world);
void fn_1_4E0(M722_WORLD *world);
void fn_1_A80(M722_WORLD *world);
void fn_1_D58(M722_WORLD *world);
M722_WORLD *fn_1_DB0(M722_WORLD *world, s16 del);
M722_GAME *fn_1_1094(M722_GAME *game);
M722_GAME *fn_1_117C(M722_GAME *game, s16 del);
void fn_1_121C(M722_GAME *game);
void fn_1_1220(M722_GAME *game);
void fn_1_1328(M722_GAME *game);
void fn_1_1684(M722_GAME *game);
struct M722_FLAG_s *fn_1_1688(void);
M722_LISTENER **fn_1_171C(M722_LISTENER **ptr, s16 del);
M722_SWIMMER *fn_1_1798(M722_SWIMMER *sw, s16 del);
void fn_1_1844(M722_SCOREBOX **ptr);
M722_SCREEN **fn_1_1870(M722_SCREEN **ptr, s16 del);
M722_LISTENER **fn_1_18C8(M722_LISTENER **ptr, s16 del);
M722_LISTENER **fn_1_1944(M722_LISTENER **ptr, s16 del);
M722_LISTENER **fn_1_19C0(M722_LISTENER **ptr, s16 del);
struct M722_BIG_s *fn_1_1A3C(struct M722_BIG_s *big, s16 del);
M722_LISTENER **fn_1_1AD0(M722_LISTENER **ptr, s16 del);
M722_WORLD **fn_1_1B4C(M722_WORLD **owner, s16 del);
void fn_1_1E44(void *slot, void *value);
M722_MODEL *fn_1_1E4C(M722_MODEL *model);
M722_MODEL *fn_1_1E58(M722_MODEL *model, s16 del);
float fn_1_1EB0(float frames);
void fn_1_1EC8(void);
M722_HERO *fn_1_1F54(M722_HERO *hero, M722_PLAYER *player);
void fn_1_22DC(M722_HERO *hero, s32 id, char *name, M722_PTMF *update, M722_PTMF *enter, M722_PTMF *leave);
void fn_1_2430(M722_HERO *hero);
void fn_1_27E8(M722_HERO *hero);
void fn_1_2850(M722_HERO *hero, HuVecF *at, u8 snap);
void fn_1_288C(M722_HERO *hero, s32 next);
void fn_1_296C(M722_HERO *hero);
void fn_1_2984(M722_HERO *hero);
void fn_1_2A0C(M722_HERO *hero);
void fn_1_2B20(M722_HERO *hero);
void fn_1_2B24(M722_HERO *hero);
void fn_1_2B28(M722_HERO *hero);
void fn_1_2D80(M722_HERO *hero);
u8 fn_1_2D84(M722_HERO *hero, float mag);
void fn_1_2DD4(M722_HERO *hero);
void fn_1_2EBC(M722_HERO *hero);
void fn_1_30B0(M722_HERO *hero);
void fn_1_30B4(M722_HERO *hero);
void fn_1_3100(M722_HERO *hero);
void fn_1_3370(M722_HERO *hero);
void fn_1_3374(M722_HERO *hero);
void fn_1_3438(M722_HERO *hero, float t);
void fn_1_3494(M722_HERO *hero, struct M722_FLAG_s *flag);
void fn_1_362C(void);
void fn_1_3668(void);
M722_VECTOR *fn_1_3738(M722_VECTOR *vec, s16 del);
M722_VECTOR *fn_1_37CC(M722_VECTOR *vec, s16 del);
u8 fn_1_3858(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *out, float ra, float rc);
float fn_1_3B78(M722_HERO *hero);
void fn_1_3BA8(void);
void fn_1_3F08(M722_HERO *hero);
void fn_1_3F60(M722_HERO *hero);
M722_HERO *fn_1_3FB8(M722_HERO *hero, s16 del);
void **fn_1_4084(void **owner, s16 del);
M722_TREE *fn_1_40D8(M722_TREE *tree, s16 del);
void fn_1_415C(void *alloc, void *p, s32 num);
void fn_1_4184(void *alloc, void *p);
M722_TREE *fn_1_4188(M722_TREE *tree, s16 del);
M722_STATEPAIR *fn_1_4204(M722_TREE *tree, s32 *key);
void fn_1_436C(M722_TREENODE **result, M722_TREE *tree, s32 *key);
void fn_1_4478(M722_TREE *tree, M722_TREENODE *node);
void *fn_1_48D8(M722_TREE *tree);
void *fn_1_48E0(M722_TREE *tree);
M722_TREE *fn_1_48E4(M722_TREE *tree, u8 *comp, u8 *alloc);
M722_TREENODE *fn_1_4924(M722_TREE *tree, M722_TREENODE *parent, u8 left, u8 leftmost, M722_STATEPAIR *value);
void fn_1_4AD4(M722_TREENODE *x, M722_TREENODE *root);
void fn_1_4F14(M722_TREENODE *x, M722_TREENODE **root);
void fn_1_4FDC(M722_TREENODE *x, M722_TREENODE **root);
M722_VECTOR *fn_1_50A4(M722_VECTOR *vec, s16 del);
void fn_1_5128(void *alloc, void *p);
void fn_1_512C(void *alloc, void *p);
M722_AI *fn_1_5130(M722_AI *ai, M722_HERO *hero);
void fn_1_5180(M722_AI *ai);
void fn_1_522C(M722_AI *ai, HuVecF *v, float s);
void fn_1_5284(M722_AI *ai, float max);
M722_VECTOR *fn_1_540C(M722_VECTOR *vec, s16 del);
M722_VECTOR *fn_1_54A0(M722_VECTOR *vec, s16 del);
void fn_1_552C(M722_AI *ai, float max);
void fn_1_57B4(HuVecF *out, M722_VECTOR *list, HuVecF *pos);
void fn_1_591C(M722_HERO *hero);
void fn_1_59C0(M722_HERO *hero, HuVecF *force);
void fn_1_5A88(HuVecF *dir, float deg);
M722_MOVER *fn_1_5B18(M722_MOVER *mv);
void fn_1_5B8C(M722_MOVER *mv, float dt);
void fn_1_5C4C(M722_MOVER *mv, HuVecF *at, u8 snap);
void fn_1_5CE4(M722_MOVER *mv, u8 snap, float deg);
void fn_1_5E08(M722_MOVER *mv, M722_MODEL *model);
M722_SCREEN *fn_1_5E54(M722_SCREEN *scr);
M722_SCREEN *fn_1_5F14(M722_SCREEN *scr, s16 del);
void fn_1_5F68(M722_SCREEN *scr, u8 clear);
M722_BIG *fn_1_6064(M722_BIG *big, u32 texA, M722_SCREEN *scrA, M722_SCREEN *scrB, u32 texB);
M722_MODEL *fn_1_6344(M722_MODEL *model, s16 del);
void fn_1_63A4(M722_BIG *big);
void fn_1_6684(HU3D_MODEL *model, Mtx *mtx);
void fn_1_66CC(M722_BIG *big, HU3D_MODEL *model, Mtx *mtx);
void fn_1_6C50(void);
double fn_1_6C98(double x);
void fn_1_6CAC(void);
M722_FLAG *fn_1_6CE0(M722_FLAG *ball, M722_MODEL *src, u32 tex, M722_SCREEN *scr);
void fn_1_6E98(M722_VECTOR *out);
void fn_1_6F6C(M722_FLAG *ball, HuVecF *pos, HuVecF *vel, float t);
void fn_1_6FB4(M722_FLAG *ball);
void fn_1_6FF4(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *mat);
void fn_1_7034(M722_FLAG *ball);
M722_WATER *fn_1_751C(M722_WATER *water, s16 del);
void fn_1_75A4(M722_FLAG *ball, HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *mat);
void fn_1_785C(M722_VECTOR *vec, u32 *pos, s32 num, u32 *value);
void fn_1_7C14(void);
float fn_1_7C78(float x);
u8 fn_1_7C90(M722_RIPPLE *rip);
void fn_1_7CF4(M722_RIPPLE *rip);
M722_LAYER *fn_1_7F2C(M722_LAYER *layer, u32 tex);
M722_DLIST *fn_1_8000(M722_DLIST *list, s16 del);
M722_DLIST *fn_1_8098(M722_DLIST *list, s16 del);
M722_LAYER *fn_1_8128(M722_LAYER *layer, s16 del);
void fn_1_8248(HuVecF *pos);
void fn_1_82F8(M722_LAYER *layer);
void fn_1_8414(M722_LAYER *layer, Mtx mtx);
M722_DLIST *fn_1_8920(M722_DLIST *list, s16 del);
M722_DLNODE **fn_1_89A8(M722_DLNODE **result, M722_DLIST *list, M722_DLNODE **first, M722_DLNODE **last);
M722_DLNODE **fn_1_8A84(M722_DLNODE **result, M722_DLIST *list, M722_DLNODE **pos);
void fn_1_8B0C(M722_DLNODE **result, M722_DLIST *list, M722_DLNODE **pos, M722_RIPPLE *value);
M722_DLIST *fn_1_8CB8(M722_DLIST *list);
void fn_1_8CEC(void);
void *fn_1_8D38(void *obj, s16 del);
M722_LAYER *fn_1_8D94(M722_LAYER *layer, s16 del);
void *fn_1_8E14(void **owner, s16 del);
u8 fn_1_8EAC(M722_DROP *drop);
void fn_1_9118(M722_DROP *drop, Mtx view, Mtx viewT);
M722_FXLAYER *fn_1_9210(M722_FXLAYER *fx, M722_SCREEN *scr);
M722_DLIST *fn_1_9308(M722_DLIST *list, s16 del);
M722_DLIST *fn_1_93A0(M722_DLIST *list, s16 del);
M722_FXLAYER *fn_1_9430(M722_FXLAYER *effect, s16 del);
void fn_1_954C(HuVecF *pos, HuVecF *vel, s32 num);
void fn_1_97D4(M722_FXLAYER *fx);
void fn_1_9AF8(M722_FXLAYER *fx, Mtx mtx);
void fn_1_9D04(M722_FXLAYER *fx);
void fn_1_9E70(M722_FXLAYER *fx);
M722_DLIST *fn_1_9E9C(M722_DLIST *list, s16 del);
M722_DLNODE **fn_1_9F24(M722_DLNODE **result, M722_DLIST *list, M722_DLNODE **first, M722_DLNODE **last);
M722_DLNODE **fn_1_A000(M722_DLNODE **result, M722_DLIST *list, M722_DLNODE **pos);
void fn_1_A088(M722_DLNODE **result, M722_DLIST *list, M722_DLNODE **pos, M722_DROP *value);
M722_DLIST *fn_1_A244(M722_DLIST *list);
void fn_1_A278(void);
void *fn_1_A2F0(void *obj, s16 del);
void *fn_1_A34C(void **owner, s16 del);
M722_FLOOR *fn_1_A3E4(M722_FLOOR *floor, M722_MODEL *modelA, M722_MODEL *modelB);
M722_PCAM *fn_1_A58C(M722_PCAM *pc, s16 del);
void fn_1_A5F0(M722_FLOOR *floor, float sec, float deg);
void fn_1_A7BC(M722_FLOOR *floor);
void fn_1_A874(M722_FLOOR *floor, float sec);
void fn_1_A934(M722_FLOOR *floor);
u8 fn_1_AA70(M722_FLOOR *floor, HuVecF *pos, float vy);
float fn_1_AB14(float t);
float fn_1_AB6C(M722_EASE *ease);
void fn_1_AC4C(M722_EASE *ease, float to, s32 num);
void fn_1_AC90(M722_EASE *ease, float from, float to, s32 num);
float fn_1_ACC4(float sec);
void fn_1_ACD8(M722_MODEL *model);
M722_SWIMMER *fn_1_AD18(M722_SWIMMER *sw, M722_MODEL *src, s32 n);
void fn_1_AEB4(M722_SWIMMER *sw);
M722_SCHOOL *fn_1_B000(M722_SCHOOL *school, s32 num, float x, float z, float radius);
M722_VECTOR *fn_1_B480(M722_VECTOR *vec, s16 del);
M722_VECTOR *fn_1_B4E0(M722_VECTOR *vec, s16 del);
M722_VECTOR *fn_1_B538(M722_VECTOR *vec, s16 del);
M722_VECTOR *fn_1_B598(M722_VECTOR *vec, s16 del);
M722_SCHOOL *fn_1_B5F0(M722_SCHOOL *school, s16 del);
float fn_1_B69C(HuVecF *v, HuVecF *out, float max);
void fn_1_B780(M722_SCHOOL *school);
void fn_1_BFC0(M722_VECTOR *vec, u32 num, M722_MODEL *value);
void fn_1_C100(M722_VECTOR *vec, u32 num, M722_FISH *value);
void *fn_1_C278(M722_VECTOR *vec, s16 del);
void *fn_1_C304(M722_VECTOR *vec, s16 del);
void fn_1_C390(M722_VECTOR *vec);
void fn_1_C404(M722_VECTOR *vec);
void fn_1_C460(void);
M722_FOE *fn_1_C494(M722_FOE *foe, M722_PLAYER *player, M722_MODEL *modelA, M722_MODEL *modelB, M722_MODEL *modelC, s32 side);
M722_TREE *fn_1_C994(M722_TREE *tree, s16 del);
void fn_1_CA18(M722_FOE *foe, s32 id, char *name, M722_PTMF *update, M722_PTMF *enter, M722_PTMF *leave);
void fn_1_CB6C(M722_FOE *foe, s32 next);
float fn_1_CC4C(M722_FOE *foe);
void fn_1_CC64(void);
M722_FOE *fn_1_CCA0(M722_FOE *foe, s16 del);
void fn_1_CD84(M722_FOE *foe);
void fn_1_CF7C(M722_FOE *foe);
void fn_1_D074(M722_FOE *foe);
void fn_1_D1E8(M722_FOE *foe);
void fn_1_D1EC(M722_FOE *foe);
void fn_1_D1F0(M722_FOE *foe);
void fn_1_D1F4(M722_FOE *foe);
void fn_1_D200(M722_FOE *foe);
void fn_1_D284(M722_FOE *foe);
void fn_1_D288(void);
void fn_1_D358(void);
void fn_1_D6F8(M722_FOE *foe, M722_FLAG *ball);
float fn_1_D7DC(float cur, float target, float unused, float dt, float k, float c);
void fn_1_D898(M722_FOE *foe);
void fn_1_DA80(M722_FOE *foe);
void fn_1_DB3C(M722_FOE *foe);
void fn_1_DB94(M722_FOE *foe);
M722_TREE *fn_1_DBEC(M722_TREE *tree, s16 del);
M722_STATEPAIR *fn_1_DC68(M722_TREE *tree, s32 *key);
void fn_1_DDD0(M722_TREENODE **result, M722_TREE *tree, s32 *key);
void fn_1_DEDC(M722_TREE *tree, M722_TREENODE *node);
void *fn_1_E33C(M722_TREE *tree);
void *fn_1_E344(M722_TREE *tree);
M722_TREE *fn_1_E348(M722_TREE *tree, u8 *comp, u8 *alloc);
M722_TREENODE *fn_1_E388(M722_TREE *tree, M722_TREENODE *parent, u8 left, u8 leftmost, M722_STATEPAIR *value);
void fn_1_E538(void);
void **fn_1_E554(void **owner, s16 del);
void fn_1_E5A8(void *alloc, void *p, s32 num);
void fn_1_E5D0(void *alloc, void *p);
void fn_1_E5D4(void *alloc, void *p);
void fn_1_E5D8(void *alloc, void *p);
M722_FOEAI *fn_1_E5DC(M722_FOEAI *ai, M722_FOE *foe);
M722_FOE *fn_1_E63C(M722_FOEAI *ai);
void fn_1_E77C(M722_FOE *foe);
void fn_1_E944(s32 *order, s32 num);
void fn_1_E9F8(s32 *out);
void fn_1_EAD4(s32 *out);
void fn_1_EBB0(s32 *out);
void fn_1_EC8C(s32 *order);
void fn_1_ED48(s32 *first, s32 *last);
void fn_1_EFAC(s32 *a, s32 *b, s32 *c);
s32 *fn_1_F09C(s32 *first, s32 *last, M722_PIVOT *pred);
s32 *fn_1_F3C8(s32 *first, s32 *last, M722_PIVOT *pred);
void fn_1_F7B0(s32 *first, s32 *last);

/* list::clear for each kind of list (ported from m727, m735, m749 and m761) */
static inline u8 M722_StateLess(u8 *comp, s32 *a, s32 *b)
{
    return *a < *b;
}

static inline void M722_RippleClear(M722_DLIST *list)
{
    M722_DLNODE *result;
    M722_DLNODE *last = &list->head;
    M722_DLNODE *first = list->head.next;

    fn_1_89A8(&result, list, &first, &last);
}

static inline void M722_DropClear(M722_DLIST *list)
{
    M722_DLNODE *result;
    M722_DLNODE *last = &list->head;
    M722_DLNODE *first = list->head.next;

    fn_1_9F24(&result, list, &first, &last);
}

/* Player order sorted by group: index in the low bits, group in the high half. */
static inline void M722_GroupOrder(s32 *order, s32 num)
{
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < num; i++) {
        order[i] = i | (GwPlayerConf[i].grpNo << 16);
    }
    fn_1_ED48(order, order + num);
    for (j = 0; j < num; j++) {
        order[j] &= 7;
    }
    for (k = 0; k < num; k++) { }
}

#define M722_CLAMP(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))

static inline float M722_VecClamp(HuVecF *v, HuVecF *out, float max)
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

/* The world's destructor body (fn_1_DB0; fn_1_1B4C inlines it). */
static inline void M722_WorldDtor(M722_WORLD *world)
{
    M722_VDELP(lbl_1_bss_38);
    fn_1_207D8();
    __destroy_arr(world->items, fn_1_171C, sizeof(M722_LISTENER *), 6);
    if (&world->modelFC) {
        fn_1_248FC(&world->modelFC, -1);
    }
    if (&world->scrB) {
        fn_1_5F14(world->scrB, 1);
    }
    if (&world->scrA) {
        fn_1_5F14(world->scrA, 1);
    }
    if (&world->school) {
        M722_VDELP(world->school);
    }
    if (&world->shadow) {
        M722_VDELP(world->shadow);
    }
    if (&world->big) {
        M722_VDELP(world->big);
    }
    if (&world->fx) {
        M722_VDELP(world->fx);
    }
    fn_1_8128(&world->layer, -1);
    if (&world->modelB8) {
        fn_1_248FC(&world->modelB8, -1);
    }
    fn_1_16760(&world->cammot, -1);
    __destroy_arr(world->foeC, fn_1_1E58, sizeof(M722_MODEL), 3);
    __destroy_arr(world->foeB, fn_1_1E58, sizeof(M722_MODEL), 3);
    __destroy_arr(world->foeA, fn_1_1E58, sizeof(M722_MODEL), 3);
    if (&world->model3C) {
        fn_1_248FC(&world->model3C, -1);
    }
    if (&world->model3A) {
        fn_1_248FC(&world->model3A, -1);
    }
    if (&world->model38) {
        fn_1_248FC(&world->model38, -1);
    }
    if (&world->model36) {
        fn_1_248FC(&world->model36, -1);
    }
    if (&world->model34) {
        fn_1_248FC(&world->model34, -1);
    }
    if (&world->stage) {
        fn_1_248FC(&world->stage, -1);
    }
    if (&world->model30) {
        fn_1_248FC(&world->model30, -1);
    }
    fn_1_1D584(&world->man, -1);
}

static inline u8 M722_HeroCaught(M722_HERO *hero)
{
    return hero->caught;
}

static inline M722_SCREEN *M722_WorldScrA(M722_WORLD *world)
{
    M722_SCREEN **p = &world->scrA;
    M722_SCREEN *scr = *p;
    return scr;
}

/* The hero's state change (fn_1_288C; the states inline it). */
#define M722_HEROSET(hero, nextv)                                                  \
    {                                                                              \
        s32 next_ = (nextv);                                                       \
        M722_TREENODE *res_;                                                       \
        M722_TREENODE *it_;                                                        \
        M722_PTMF leave_;                                                          \
        M722_PTMF enter_;                                                          \
        fn_1_436C(&res_, &(hero)->states, &next_);                                 \
        it_ = res_;                                                                \
        if ((hero)->state >= 0) {                                                  \
            leave_ = fn_1_4204(&(hero)->states, &(hero)->state)->def.leave;         \
            M722_CALLPTMF1(leave_, (hero));                                        \
        }                                                                          \
        enter_ = ((M722_STATEPAIR *)&it_->key)->def.enter;                         \
        (hero)->stateTime = lbl_1_bss_20;                                          \
        M722_CALLPTMF1(enter_, (hero));                                            \
        (hero)->state = next_;                                                     \
    }

/* A flag hit the hero: the effect, a rumble and the hit state (fn_1_3494). */
static inline void M722_HeroHit(M722_HERO *hero, struct M722_FLAG_s *flag)
{
    HuVecF scale;
    HuVecF *normal;
    HuVecF *dir;
    float dot;

    if (hero->state != 2) {
        scale = *(HuVecF *)lbl_1_rodata_154;
        CharEffectShoeHitCreate(4, &flag->pos, &scale);
        normal = &flag->vel;
        dir = &hero->mover.targetDir;
        dot = PSVECDotProduct(dir, normal);
        hero->hitSide = dot > 0.0f ? 1 : 0;
        fn_1_29464(hero->player, 2, 24);
        M722_HEROSET(hero, 2);
    }
}

/* The AI's constructor body (fn_1_5130; fn_1_591C inlines it). */
static inline M722_AI *M722_AiInit(M722_AI *ai, M722_HERO *hero)
{
    ai->hero = hero;
    ai->level = fn_1_29448(hero->player);
    ai->timer = 0;
    return ai;
}

/* The steering push of one thing at distance r: strong when close. */
#define M722_PUSH(a, scale, r) ((a) / pow((r) / (scale), 3.0) + -0.0 / pow((r) / (scale), 0.0))

static inline M722_PLANE *M722_FloorPlane(M722_FLOOR *obj)
{
    M722_PLANE *p = &obj->plane;
    M722_PLANE *q = p;
    return q;
}

/* A ripple spreads (fn_1_7C90). */
static inline u8 M722_RippleStep(M722_RIPPLE *rip)
{
    rip->life -= 0.016666666666666666;
    if (rip->life <= 0.0f) {
        return TRUE;
    }
    rip->radius += 1.6666666666666667;
    return FALSE;
}

/* Draws a ripple (fn_1_7CF4). */
static inline void M722_RippleDraw(M722_RIPPLE *rip)
{
    float x0 = rip->pos.x - rip->radius;
    float x1 = rip->pos.x + rip->radius;
    float y = rip->pos.y;
    float z0 = rip->pos.z - rip->radius;
    float z1 = rip->pos.z + rip->radius;
    s32 a = 255.0f * rip->life;

    GXPosition3f32(x0, y, z0);
    GXColor4u8(0xFF, 0xFF, 0xFF, a);
    M722_TexCoord2u8(0, 0);
    GXPosition3f32(x1, y, z0);
    GXColor4u8(0xFF, 0xFF, 0xFF, a);
    M722_TexCoord2u8(1, 0);
    GXPosition3f32(x1, y, z1);
    GXColor4u8(0xFF, 0xFF, 0xFF, a);
    M722_TexCoord2u8(1, 1);
    GXPosition3f32(x0, y, z1);
    GXColor4u8(0xFF, 0xFF, 0xFF, a);
    M722_TexCoord2u8(0, 1);
}

/* A droplet falls and bounces on the floor (fn_1_8EAC); TRUE when it is gone. */
static inline u8 M722_DropStep(M722_DROP *drop)
{
    M722_PLANE *plane;
    M722_PLANE *pl;
    float dist;
    float d2;
    float size;
    float dot;
    float k;
    HuVecF v;
    HuVecF w;

    PSVECAdd(&drop->vel, &drop->pos, &drop->pos);
    drop->vel.y -= lbl_1_bss_A8;
    plane = M722_FloorPlane(lbl_1_bss_38);
    if (fn_1_AA70(lbl_1_bss_38, &drop->pos, drop->vel.y)) {
        pl = plane;
        dist = pl->d + PSVECDotProduct(&pl->n, &drop->pos);
        if (dist < drop->size) {
            pl = plane;
            d2 = pl->d + PSVECDotProduct(&pl->n, &drop->pos);
            PSVECScale(&pl->n, &v, -d2);
            PSVECAdd(&drop->pos, &v, &drop->pos);
            size = drop->size;
            pl = plane;
            PSVECScale(&pl->n, &w, size);
            PSVECAdd(&w, &drop->pos, &drop->pos);
            pl = plane;
            dot = PSVECDotProduct(&pl->n, &drop->vel);
            k = dot * -1.1f;
            PSVECScale(&pl->n, &w, k);
            PSVECAdd(&w, &drop->vel, &drop->vel);
            PSVECScale(&drop->vel, &drop->vel, 0.9f);
        }
    }
    drop->size *= 0.99f;
    if (drop->size < 1.0) {
        return TRUE;
    }
    return drop->pos.y < -90.0;
}

/* The matrices for drawing one droplet (fn_1_9118). */
static inline void M722_DropMtx(M722_DROP *drop, Mtx view, Mtx viewT)
{
    float s = drop->size;
    Mtx m;
    Mtx sc;

    PSMTXTransApply(viewT, m, drop->pos.x, drop->pos.y, drop->pos.z);
    PSMTXScale(sc, s, s, s);
    PSMTXConcat(m, sc, m);
    PSMTXConcat(view, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    s = s * 0.5f;
    PSMTXScale(sc, s, s, s);
    PSMTXConcat(m, sc, m);
    PSMTXConcat(lbl_1_bss_AC, m, m);
    GXLoadTexMtxImm(m, GX_TEXMTX0, GX_MTX3x4);
}


/* Moves cur toward or away from target at rate k * (c - |cur - target|) (fn_1_D7DC). */
static inline float M722_Approach(float cur, float target, float unused, float dt, float k, float c)
{
    float d = cur - target;
    float ad = d < 0.0f ? -d : d;
    float rate;

    if (ad < 1e-06f) {
        return cur;
    }
    rate = k * (c - ad);
    if (d > 0.0f) {
        cur += rate * dt;
    }
    else {
        cur -= rate * dt;
    }
    return cur;
}

/* Seconds in the foe's current state (fn_1_CC4C). */
static inline float M722_FoeElapsed(M722_FOE *foe)
{
    return lbl_1_bss_20 - foe->stateTime;
}

/* The foe AI's step (fn_1_E63C): every 100 frames a new stick and a new wait between throws. */
static inline M722_FOE *M722_FoeAiStep(M722_FOEAI *ai)
{
    if (++ai->count == 100) {
        ai->count = 0;
        ai->foe->speed = fn_1_2A8CC(-1.0f, 1.0f);
        switch (ai->level) {
            case 0:
                ai->delay = fn_1_2A8CC(4.0f, 6.0f);
                break;
            case 1:
                ai->delay = fn_1_2A8CC(2.0f, 4.0f);
                break;
            case 2:
                ai->delay = fn_1_2A8CC(1.0f, 2.0f);
                break;
            default:
                ai->delay = 0.0f;
                break;
        }
    }
    ai->foe->throwing = ai->foe->nextThrow + ai->delay <= lbl_1_bss_20;
    return ai->foe;
}

/* The foe AI's constructor body (fn_1_E5DC). */
static inline M722_FOEAI *M722_FoeAiInit(M722_FOEAI *ai, M722_FOE *foe)
{
    ai->foe = foe;
    ai->level = fn_1_29448(foe->player);
    ai->count = 0;
    ai->delay = 0.0f;
    return ai;
}

/* Changes the foe's state: the old state's leave, then the new one's enter. */
#define M722_FOESET(foe, nextv)                                                    \
    {                                                                              \
        s32 next_ = (nextv);                                                       \
        M722_TREENODE *res_;                                                       \
        M722_TREENODE *it_;                                                        \
        M722_PTMF leave_;                                                          \
        M722_PTMF enter_;                                                          \
        fn_1_DDD0(&res_, &(foe)->states, &next_);                                  \
        it_ = res_;                                                                \
        if ((foe)->state >= 0) {                                                   \
            leave_ = fn_1_DC68(&(foe)->states, &(foe)->state)->def.leave;           \
            M722_CALLPTMF1(leave_, (foe));                                         \
        }                                                                          \
        enter_ = ((M722_STATEPAIR *)&it_->key)->def.enter;                         \
        (foe)->stateTime = lbl_1_bss_20;                                           \
        M722_CALLPTMF1(enter_, (foe));                                             \
        (foe)->state = next_;                                                      \
    }

/* from m761DLL/game:ObjectSetup */
void ObjectSetup(void)
{
    M722_GAME *game = fn_1_1369C(sizeof(M722_GAME));
    M722_GAME *p;

    if (game) {
        game = fn_1_1094(game);
    }
    p = game;
    fn_1_23224(&p->core, 1, 0x2000);
}

/* from m735DLL/game:fn_1_A02C */
void fn_1_60(void)
{
    lbl_1_bss_0 = fn_1_F4(2);
    lbl_1_bss_4 = fn_1_E0(3.5);
    lbl_1_bss_8 = fn_1_E0(3.5);
}

/* from m735DLL/game:fn_1_2B98 */
double fn_1_E0(double sec)
{
    return 60.0 * sec;
}

/* Seconds to frames. */
s32 fn_1_F4(s32 sec)
{
    return sec * 60;
}

/* Camera 1 hook, layer 0: no fog, clear to black, and copy the screen into scrA. */
void fn_1_FC(s16 cam, s16 layer, void *data)
{
    GXColor clear;

    Hu3DFogClear();
    clear.r = 0;
    clear.g = 0;
    clear.b = 0;
    clear.a = 0;
    GXSetCopyClear(clear, 0xFFFFFF);
    fn_1_5F68(data, 1);
}

/* Camera 2 hook, layer 0: copy the screen into scrB. */
void fn_1_194(s16 cam, s16 layer, void *data)
{
    fn_1_5F68(data, 1);
}

/* Camera 2 hook, layer 6: draw scrA back. */
void fn_1_1C0(s16 cam, s16 layer, void *data)
{
    fn_1_5F68(data, 0);
}

/* Camera 2 hook, layer 1: white distance fog. */
void fn_1_1EC(s16 cam, s16 layer, void *data)
{
    HU3D_CAMERA *camera;
    GXColor color;

    Hu3DFogSet(100.0f, 30000.0f, 0xFF, 0xFF, 0xFF);
    camera = &Hu3DCamera[Hu3DCameraNo];
    color = FogData.fogColor;
    GXSetFog(FogData.fogType, FogData.fogStart, FogData.fogEnd, camera->near, camera->far, color);
}

/* Camera 2 hook, layer 2: fog off again. */
void fn_1_2BC(s16 cam, s16 layer, void *data)
{
    Hu3DFogClear();
}

/* The world: the field's models and camera, then the stage objects and the players. */
M722_WORLD *fn_1_2DC(M722_WORLD *world)
{
    fn_1_1D474(&world->man);
    world->model30.id = -1;
    world->stage.id = -1;
    world->model34.id = -1;
    world->model36.id = -1;
    world->model38.id = -1;
    world->model3A.id = -1;
    world->model3C.id = -1;
    __construct_array(world->foeA, fn_1_1E4C, fn_1_1E58, sizeof(M722_MODEL), 3);
    __construct_array(world->foeB, fn_1_1E4C, fn_1_1E58, sizeof(M722_MODEL), 3);
    __construct_array(world->foeC, fn_1_1E4C, fn_1_1E58, sizeof(M722_MODEL), 3);
    fn_1_166C8(&world->cammot, 0x640012, 7);
    fn_1_17C08(&world->dbg);
    world->modelB8.id = -1;
    fn_1_7F2C(&world->layer, 0x640023);
    world->fx = NULL;
    world->big = NULL;
    world->shadow = NULL;
    world->school = NULL;
    world->scrA = NULL;
    world->scrB = NULL;
    world->modelFC.id = -1;
    __construct_array(world->items, fn_1_1844, fn_1_171C, sizeof(M722_LISTENER *), 6);
    lbl_1_bss_5C = world;
    fn_1_2A7B8(OSGetTick());
    fn_1_20794();
    fn_1_12680();
    fn_1_1279C((u32 *)lbl_1_rodata_30, 2);
    Hu3DCameraCreate(7);
    Hu3DCameraReflectCreate(2, 0.0f, 1.0f, 0.0f, -90.0f);
    fn_1_167F0(&world->cammot, 7);
    fn_1_4E0(world);
    fn_1_A80(world);
    fn_1_244DC(&world->modelB8, 0x640018);
    fn_1_24944(&world->modelB8, 1);
    fn_1_2539C(&world->modelB8);
    return world;
}

/* The field's models, the screen copies and camera hooks, and the stage objects. */
void fn_1_4E0(M722_WORLD *world)
{
    M722_SCREEN *scr;
    struct M722_FLOOR_s *floor;
    struct M722_SCHOOL_s *school;
    struct M722_BIG_s *big;
    struct M722_FXLAYER_s *fx;
    M722_SHADOW *shadow;
    M722_LISTENER *item;
    HuVecF pos;
    HuVecF dir;
    GXColor color;
    s32 i;

    fn_1_244DC(&world->stage, 0x640000);
    fn_1_244DC(&world->model38, 0x640001);
    fn_1_244DC(&world->model36, 0x640002);
    fn_1_244DC(&world->model3A, 0x640004);
    fn_1_244DC(&world->model3C, 0x640005);
    fn_1_244DC(&world->model34, 0x640003);
    fn_1_24D10(&world->stage, 4);
    fn_1_24944(&world->stage, 0x40000040);
    fn_1_254F4(&world->stage, lbl_1_data_4);
    fn_1_24DFC(&world->stage, 0);
    fn_1_24D10(&world->model34, 2);
    fn_1_24944(&world->model34, 0x40000040);
    fn_1_24D10(&world->model3A, 4);
    fn_1_254C4(&world->model3A);
    fn_1_24D10(&world->model3C, 1);
    fn_1_24D10(&world->model38, 1);
    fn_1_254C4(&world->model38);
    fn_1_24D10(&world->model36, 2);
    scr = fn_1_1369C(sizeof(M722_SCREEN));
    if (scr) {
        scr = fn_1_5E54(scr);
    }
    M722_RESET(world->scrA, scr, fn_1_5F14(world->scrA, 1));
    scr = fn_1_1369C(sizeof(M722_SCREEN));
    if (scr) {
        scr = fn_1_5E54(scr);
    }
    M722_RESET(world->scrB, scr, fn_1_5F14(world->scrB, 1));
    fn_1_20814(1, 0, (void (*)(s16, s16, void *))Hu3DZClear, NULL);
    fn_1_20814(1, 0, fn_1_FC, world->scrA);
    fn_1_20814(2, 0, fn_1_194, world->scrB);
    fn_1_20814(2, 1, fn_1_1EC, NULL);
    fn_1_20814(2, 2, fn_1_2BC, NULL);
    fn_1_20814(2, 6, fn_1_1C0, world->scrA);
    floor = fn_1_1369C(0x7C);
    if (floor) {
        floor = fn_1_A3E4(floor, &world->model3A, &world->model3C);
    }
    lbl_1_bss_38 = floor;
    school = fn_1_1369C(0x38);
    if (school) {
        school = fn_1_B000(school, 3, -592.0f, 597.0f, 200.0f);
    }
    M722_RESET(world->school, school, M722_VDELP(world->school));
    big = fn_1_1369C(0xA50);
    if (big) {
        big = fn_1_6064(big, 0x640017, world->scrA, world->scrB, 0x640016);
    }
    M722_RESET(world->big, big, M722_VDELP(world->big));
    fx = fn_1_1369C(0x28);
    if (fx) {
        fx = fn_1_9210(fx, world->scrA);
    }
    M722_RESET(world->fx, fx, M722_VDELP(world->fx));
    Hu3DGLightParamGet(0, &pos, &dir, &color);
    shadow = fn_1_1369C(0x1C4);
    if (shadow) {
        shadow = fn_1_2B738(shadow, 4, &dir, 5.0f);
    }
    M722_RESET(world->shadow, shadow, M722_VDELP(world->shadow));
    fn_1_2BAF8(world->shadow, 0x20, 0x20, 0x30, 0x64);
    fn_1_2BA0C(world->shadow, 1);
    fn_1_244DC(&world->modelFC, 0x640019);
    fn_1_24D10(&world->modelFC, 4);
    fn_1_24CD8(&world->modelFC, 1);
    fn_1_24944(&world->modelFC, 1);
    for (i = 0; i < 3; i++) {
        item = fn_1_1369C(0x5C);
        if (item) {
            item = (M722_LISTENER *)fn_1_AD18((struct M722_SWIMMER_s *)item, &world->modelFC, i);
        }
        M722_RESET(world->items[i], item, M722_VDELP(world->items[i]));
    }
}

/* The four players: player 0 (lbl_1_bss_28[0]) gets the hero, the other three a foe each,
   with their models picked by character and the foes' slots shuffled. */
void fn_1_A80(M722_WORLD *world)
{
    s32 i;
    s32 j;
    s32 chr;
    s32 slot[3];
    s32 *first;
    s32 *last;
    s32 n;
    s32 k;
    s32 *other;
    s32 tmp;
    M722_PLAYER *player;
    M722_HERO *hero;
    M722_FOE *foe;

    fn_1_362C();
    fn_1_CC64();
    fn_1_EAD4(lbl_1_bss_28);
    for (i = 0; i < 3; i++) {
        chr = lbl_1_bss_28[i + 1];
        fn_1_244DC(&world->foeA[i], chr + 0x640006);
        fn_1_244DC(&world->foeB[i], chr + 0x64000A);
        fn_1_244DC(&world->foeC[i], chr + 0x64000E);
        fn_1_24D10(&world->foeA[i], 6);
        fn_1_24D10(&world->foeB[i], 1);
        fn_1_24D10(&world->foeC[i], 4);
    }
    slot[0] = lbl_1_rodata_54[0];
    slot[1] = lbl_1_rodata_54[1];
    slot[2] = lbl_1_rodata_54[2];
    last = &slot[3];
    first = &slot[0];
    n = last - first;
    if (n > 1) {
        for (--last; first < last; n--) {
            k = fn_1_2A810(n);
            other = first + k;
            tmp = *first;
            *first = *other;
            *other = tmp;
            first++;
        }
    }
    for (j = 0; j < 4; j++) {
        player = fn_1_1369C(sizeof(M722_PLAYER));
        if (player) {
            player = fn_1_292B4(player, lbl_1_bss_28[j], 4);
        }
        lbl_1_bss_3C[j] = player;
        switch (j) {
            case 0:
                hero = fn_1_1369C(0xC8);
                if (hero) {
                    hero = fn_1_1F54(hero, player);
                }
                lbl_1_bss_4C = hero;
                fn_1_24C58(&player->chr.model, 0.9f);
                fn_1_2539C(&player->chr.model);
                fn_1_24D10(&player->chr.model, 6);
                break;
            case 1:
            case 2:
            case 3:
                foe = fn_1_1369C(0x164);
                if (foe) {
                    foe = fn_1_C494(foe, player, &world->foeA[j - 1], &world->foeB[j - 1], &world->foeC[j - 1], slot[j - 1]);
                }
                lbl_1_bss_50[j - 1] = foe;
                fn_1_24D10(&player->chr.model, 4);
                break;
        }
    }
}

/* Picks the camera: the camera motion while it plays, else the field camera. */
void fn_1_D58(M722_WORLD *world)
{
    if (fn_1_1692C(&world->cammot)) {
        fn_1_1433C(&world->cam, 1);
    }
    else {
        fn_1_142FC(&world->cam, 7);
    }
}

/* Deletes the world. */
M722_WORLD *fn_1_DB0(M722_WORLD *world, s16 del)
{
    if (world) {
        M722_WorldDtor(world);
        if (del > 0) {
            fn_1_1379C(world);
        }
    }
    return world;
}

/* The game: its thread, the world, the timer. */
M722_GAME *fn_1_1094(M722_GAME *game)
{
    M722_WORLD *world;
    M722_WORLD *p;

    fn_1_23098(&game->core);
    fn_1_2D970(&game->thread, 0x8000);
    game->core.vtbl = lbl_1_data_10;
    game->thread.vtbl = &lbl_1_data_10[6];
    world = fn_1_1369C(sizeof(M722_WORLD));
    if (world) {
        world = fn_1_2DC(world);
    }
    p = world;
    game->world = p;
    fn_1_2E018(&game->timer, 0);
    fn_1_FD30(0);
    fn_1_25F80();
    lbl_1_bss_20 = 0.0f;
    lbl_1_bss_25 = 0;
    lbl_1_bss_24 = 0;
    return game;
}

/* Deletes the game. */
M722_GAME *fn_1_117C(M722_GAME *game, s16 del)
{
    if (game) {
        game->core.vtbl = lbl_1_data_10;
        game->thread.vtbl = &lbl_1_data_10[6];
        Hu3DCameraReflectKill(2);
        fn_1_2E0B0(&game->timer, -1);
        fn_1_1B4C(&game->world, -1);
        fn_1_2D9EC(&game->thread, 0);
        fn_1_2311C(&game->core, 0);
        if (del > 0) {
            fn_1_1379C(game);
        }
    }
    return game;
}

void fn_1_121C(M722_GAME *game)
{
}

/* Every frame: run the game thread and the objects, pick the camera, count the time. */
void fn_1_1220(M722_GAME *game)
{
    M722_WORLD *world;

    fn_1_2DA98(&game->thread, 0);
    fn_1_1DA38();
    world = game->world;
    if (fn_1_1692C(&world->cammot)) {
        fn_1_1433C(&world->cam, 1);
    }
    else {
        fn_1_142FC(&world->cam, 7);
    }
    if (!lbl_1_bss_64) {
        lbl_1_bss_60 = 0;
        lbl_1_bss_64 = 1;
    }
    lbl_1_bss_20 = fn_1_1EB0(++lbl_1_bss_60);
}

/* The game's flow: the opening, the start, play until the time is up or the hero is
   caught, the finish and the result. */
void fn_1_1328(M722_GAME *game)
{
    float end;
    s32 stream;
    M722_HERO *hero;
    u8 escaped;

    fn_1_2DB1C(&game->thread, 0);
    fn_1_239B4();
    for (end = 4.0f + lbl_1_bss_20; lbl_1_bss_20 < end;) {
        fn_1_2DB1C(&game->thread, 0);
    }
    fn_1_23618();
    stream = HuAudSStreamPlay(0x35);
    while (!fn_1_236D8()) {
        fn_1_2DB1C(&game->thread, 0);
    }
    fn_1_2E104(&game->timer, fn_1_F4(30), 0, 0);
    fn_1_2E1BC(&game->timer, 1, 0);
    fn_1_2E2AC(&game->timer, 1);
    lbl_1_bss_24 = 1;
    for (;;) {
        if (fn_1_2E3F8(&game->timer) || lbl_1_bss_4C->caught) {
            break;
        }
        fn_1_2DB1C(&game->thread, 0);
    }
    lbl_1_bss_25 = 1;
    lbl_1_bss_24 = 0;
    fn_1_2DB1C(&game->thread, 0);
    lbl_1_bss_25 = 0;
    HuAudSStreamFadeOut(stream, 1000);
    fn_1_23678();
    fn_1_2E360(&game->timer);
    fn_1_A874(lbl_1_bss_38, 1.0f);
    for (end = 3.0f + lbl_1_bss_20; lbl_1_bss_20 < end;) {
        fn_1_2DB1C(&game->thread, 0);
    }
    hero = lbl_1_bss_4C;
    escaped = !M722_HeroCaught(hero);
    if (escaped) {
        fn_1_23530(lbl_1_bss_28[0]);
        fn_1_3F08(lbl_1_bss_4C);
        fn_1_DB94(lbl_1_bss_50[0]);
        fn_1_DB94(lbl_1_bss_50[1]);
        fn_1_DB94(lbl_1_bss_50[2]);
    }
    else {
        fn_1_23530(lbl_1_bss_28[1]);
        fn_1_23530(lbl_1_bss_28[2]);
        fn_1_23530(lbl_1_bss_28[3]);
        fn_1_3F60(lbl_1_bss_4C);
        fn_1_DB3C(lbl_1_bss_50[0]);
        fn_1_DB3C(lbl_1_bss_50[1]);
        fn_1_DB3C(lbl_1_bss_50[2]);
    }
    HuAudJinglePlay(0x68);
    fn_1_23754();
    for (end = 3.0f + lbl_1_bss_20; lbl_1_bss_20 < end;) {
        fn_1_2DB1C(&game->thread, 0);
    }
    while (!fn_1_236D8()) {
        fn_1_2DB1C(&game->thread, 0);
    }
    fn_1_23A0C();
    while (TRUE) {
        fn_1_2DB1C(&game->thread, -1);
    }
}

void fn_1_1684(M722_GAME *game)
{
}

/* Makes the flag (fn_1_6CE0) on the stage, drawn with scrA. */
struct M722_FLAG_s *fn_1_1688(void)
{
    struct M722_FLAG_s *flag = fn_1_1369C(0x60);
    if (flag) {
        flag = fn_1_6CE0(flag, &lbl_1_bss_5C->modelB8, 0x640017, M722_WorldScrA(lbl_1_bss_5C));
    }
    return flag;
}

/* from m735DLL/game:fn_1_E7B0 */
M722_LISTENER **fn_1_171C(M722_LISTENER **ptr, s16 del)
{
    M722_LISTENER *obj;

    if (ptr) {
        obj = *ptr;
        if (obj) {
            obj = ((M722_LISTENER *(*)(M722_LISTENER *, s16))obj->vtbl[2])(obj, 1);
        }
        if (del > 0) {
            fn_1_1379C(ptr);
        }
    }
    return ptr;
}

/* Deletes a swimmer. */
M722_SWIMMER *fn_1_1798(M722_SWIMMER *sw, s16 del)
{
    if (sw) {
        sw->listener.vtbl = lbl_1_data_278;
        fn_1_16438(&sw->tag, -1);
        if (&sw->wake) {
            fn_1_248FC(&sw->wake, -1);
        }
        if (&sw->path) {
            fn_1_248FC(&sw->path, -1);
        }
        fn_1_261C8(&sw->mm, -1);
        fn_1_1D408(&sw->listener, 0);
        if (del > 0) {
            fn_1_1379C(sw);
        }
    }
    return sw;
}

/* from m735DLL/game:fn_1_10A90 */
void fn_1_1844(M722_SCOREBOX **ptr)
{
    fn_1_1E44(ptr, NULL);
}

/* Deletes an owner of a screen copy. */
M722_SCREEN **fn_1_1870(M722_SCREEN **ptr, s16 del)
{
    if (ptr) {
        fn_1_5F14(*ptr, 1);
        if (del > 0) {
            fn_1_1379C(ptr);
        }
    }
    return ptr;
}

/* from m735DLL/game:fn_1_E7B0 */
M722_LISTENER **fn_1_18C8(M722_LISTENER **ptr, s16 del)
{
    M722_LISTENER *obj;

    if (ptr) {
        obj = *ptr;
        if (obj) {
            obj = ((M722_LISTENER *(*)(M722_LISTENER *, s16))obj->vtbl[2])(obj, 1);
        }
        if (del > 0) {
            fn_1_1379C(ptr);
        }
    }
    return ptr;
}

/* from m735DLL/game:fn_1_E7B0 */
M722_LISTENER **fn_1_1944(M722_LISTENER **ptr, s16 del)
{
    M722_LISTENER *obj;

    if (ptr) {
        obj = *ptr;
        if (obj) {
            obj = ((M722_LISTENER *(*)(M722_LISTENER *, s16))obj->vtbl[2])(obj, 1);
        }
        if (del > 0) {
            fn_1_1379C(ptr);
        }
    }
    return ptr;
}

/* from m735DLL/game:fn_1_E7B0 */
M722_LISTENER **fn_1_19C0(M722_LISTENER **ptr, s16 del)
{
    M722_LISTENER *obj;

    if (ptr) {
        obj = *ptr;
        if (obj) {
            obj = ((M722_LISTENER *(*)(M722_LISTENER *, s16))obj->vtbl[2])(obj, 1);
        }
        if (del > 0) {
            fn_1_1379C(ptr);
        }
    }
    return ptr;
}

/* Deletes the big screen. */
struct M722_BIG_s *fn_1_1A3C(struct M722_BIG_s *big, s16 del)
{
    if (big) {
        big->listener.vtbl = lbl_1_data_13C;
        fn_1_1FCE4(&big->cache, -1);
        if (&big->model && &big->model) {
            fn_1_248FC(&big->model, -1);
        }
        fn_1_1D408(&big->listener, 0);
        if (del > 0) {
            fn_1_1379C(big);
        }
    }
    return big;
}

/* from m735DLL/game:fn_1_E7B0 */
M722_LISTENER **fn_1_1AD0(M722_LISTENER **ptr, s16 del)
{
    M722_LISTENER *obj;

    if (ptr) {
        obj = *ptr;
        if (obj) {
            obj = ((M722_LISTENER *(*)(M722_LISTENER *, s16))obj->vtbl[2])(obj, 1);
        }
        if (del > 0) {
            fn_1_1379C(ptr);
        }
    }
    return ptr;
}

/* Deletes the game's owner of the world, and the world with it. */
M722_WORLD **fn_1_1B4C(M722_WORLD **owner, s16 del)
{
    M722_WORLD *world;

    if (owner) {
        world = *owner;
        if (world) {
            M722_WorldDtor(world);
            fn_1_1379C(world);
        }
        if (del > 0) {
            fn_1_1379C(owner);
        }
    }
    return owner;
}

/* Sets a pointer slot. */
void fn_1_1E44(void *slot, void *value)
{
    *(void **)slot = value;
}

/* from m727DLL/game:fn_1_5688 */
M722_MODEL *fn_1_1E4C(M722_MODEL *model)
{
    model->id = -1;
    return model;
}

/* Deletes a model. */
M722_MODEL *fn_1_1E58(M722_MODEL *model, s16 del)
{
    if (model) {
        fn_1_248FC(model, -1);
        if (del > 0) {
            fn_1_1379C(model);
        }
    }
    return model;
}

/* from m727DLL/game:fn_1_1280 */
float fn_1_1EB0(float frames)
{
    return 0.016666666666666666 * frames;
}

/* from m748DLL/game:fn_1_12EC */
void fn_1_1EC8(void)
{
    lbl_1_bss_10 = 120;
    lbl_1_bss_14 = fn_1_E0(3.5);
    lbl_1_bss_18 = fn_1_E0(3.5);
}

asm void fn_1_1F44(void)
{
    nofralloc;
    subi r3, r3, 0x30;
    b fn_1_1328
}

asm void fn_1_1F4C(void)
{
    nofralloc;
    subi r3, r3, 0x30;
    b fn_1_117C
}

/* The hero for a player: its motions, position and four states. */
M722_HERO *fn_1_1F54(M722_HERO *hero, M722_PLAYER *player)
{
    u8 comp;
    u8 alloc;
    HuVecF *pos;

    fn_1_1D32C(&hero->listener, 0);
    hero->listener.vtbl = lbl_1_data_E8;
    hero->player = player;
    fn_1_161A4(&hero->tag, 0);
    fn_1_5B18(&hero->mover);
    fn_1_48E4(&hero->states, &comp, &alloc);
    hero->ai = NULL;
    fn_1_16DCC(&player->chr, (u32 *)lbl_1_rodata_90, 11);
    fn_1_24AAC(&player->chr.model, &hero->pos);
    hero->oldPos = hero->pos;
    pos = &hero->oldPos;
    hero->start = *pos;
    hero->vel.x = 0.0f;
    hero->vel.y = 0.0f;
    hero->vel.z = 0.0f;
    hero->tag.v[3] = 150.0f;
    fn_1_22DC(hero, 0, lbl_1_data_D4, &lbl_1_data_44, &lbl_1_data_50, &lbl_1_data_5C);
    fn_1_22DC(hero, 1, lbl_1_data_D9, &lbl_1_data_68, &lbl_1_data_74, &lbl_1_data_80);
    fn_1_22DC(hero, 2, lbl_1_data_DE, &lbl_1_data_8C, &lbl_1_data_98, &lbl_1_data_A4);
    fn_1_22DC(hero, 3, lbl_1_data_E2, &lbl_1_data_B0, &lbl_1_data_BC, &lbl_1_data_C8);
    hero->state = -1;
    fn_1_288C(hero, 3);
    hero->caught = FALSE;
    return hero;
}

/* Adds a state to the hero. */
void fn_1_22DC(M722_HERO *hero, s32 id, char *name, M722_PTMF *update, M722_PTMF *enter, M722_PTMF *leave)
{
    M722_STATEDEF def = { NULL };

    def.name = name;
    def.update = *update;
    def.enter = *enter;
    def.leave = *leave;
    fn_1_4204(&hero->states, &id)->def = def;
}

/* Every frame: read the stick, run the state, move along the moving floor and keep in the ring. */
void fn_1_2430(M722_HERO *hero)
{
    float x2;
    float y2;
    float mag;
    M722_PTMF update;
    struct M722_FLOOR_s *floor;
    M722_PLANE *plane;
    HuVecF drift;
    HuVecF push;
    float dist;

    if (lbl_1_bss_24 && !fn_1_2941C(hero->player)) {
        hero->stickX = fn_1_29A1C(hero->player);
        hero->stickY = fn_1_29AE4(hero->player);
    }
    x2 = hero->stickX * hero->stickX;
    y2 = hero->stickY * hero->stickY;
    if (x2 + y2 > 0.0f) {
        mag = sqrtf(x2 + y2);
    }
    else {
        mag = x2 + y2;
    }
    hero->stickMag = mag;
    if (hero->state >= 0) {
        update = fn_1_4204(&hero->states, &hero->state)->def.update;
        M722_CALLPTMF1(update, hero);
    }
    hero->oldPos = hero->pos;
    PSVECAdd(&hero->vel, &hero->pos, &hero->pos);
    floor = lbl_1_bss_38;
    plane = M722_FloorPlane(floor);
    drift = plane->n;
    drift.y = 0.0f;
    PSVECScale(&drift, &drift, 16.666666f);
    PSVECAdd(&drift, &hero->pos, &hero->pos);
    dist = plane->d + PSVECDotProduct(&plane->n, &hero->pos);
    PSVECScale(&plane->n, &push, -dist);
    PSVECAdd(&hero->pos, &push, &hero->pos);
    fn_1_3374(hero);
    hero->tag.v[0] = hero->pos.x;
    hero->tag.v[1] = hero->pos.y + hero->tag.v[3];
    hero->tag.v[2] = hero->pos.z;
    hero->mover.pos = hero->pos;
    fn_1_5B8C(&hero->mover, 0.016666668f);
    fn_1_5E08(&hero->mover, &hero->player->chr.model);
    hero->stickX = 0.0f;
    hero->stickY = 0.0f;
    if (lbl_1_bss_25 && hero->state != 2) {
        fn_1_5CE4(&hero->mover, 0, 0.0f);
    }
}

/* Turns the hero to the stick. */
void fn_1_27E8(M722_HERO *hero)
{
    fn_1_5CE4(&hero->mover, 1, 180.0 * (atan2(hero->stickX, -hero->stickY) / 3.141592653589793));
}

void fn_1_2850(M722_HERO *hero, HuVecF *at, u8 snap)
{
    fn_1_5C4C(&hero->mover, at, snap);
}

/* Changes the hero's state. */
void fn_1_288C(M722_HERO *hero, s32 next)
{
    M722_HEROSET(hero, next);
}

void fn_1_296C(M722_HERO *hero)
{
}

/* Idle: enter. */
void fn_1_2984(M722_HERO *hero)
{
    fn_1_16F54(&hero->player->chr, 0xB00000, 10.0f, 0.0f, 0x40000001);
    hero->vel.x = 0.0f;
    hero->vel.y = 0.0f;
    hero->vel.z = 0.0f;
}

/* Idle: start running when the stick is pushed. */
void fn_1_2A0C(M722_HERO *hero)
{
    if (hero->stickMag > 0.25f && fn_1_171A0(&hero->player->chr)) {
        M722_HEROSET(hero, 1);
    }
}

void fn_1_2B20(M722_HERO *hero)
{
}

void fn_1_2B24(M722_HERO *hero)
{
}

/* Run: walk or run with the stick, back to idle when it is let go. */
void fn_1_2B28(M722_HERO *hero)
{
    float mag = hero->stickMag;
    HuVecF *dir;

    if (mag < 0.25f) {
        if (fn_1_171A0(&hero->player->chr)) {
            M722_HEROSET(hero, 0);
        }
        return;
    }
    fn_1_5CE4(&hero->mover, 1, 180.0 * (atan2(hero->stickX, -hero->stickY) / 3.141592653589793));
    if (!fn_1_2D84(hero, mag)) {
        if (fn_1_171A0(&hero->player->chr)) {
            fn_1_16F54(&hero->player->chr, 0xB00001, 10.0f, 0.0f, 0x40000001);
        }
        mag = 0.5f;
    }
    else {
        if (fn_1_171A0(&hero->player->chr)) {
            fn_1_16F54(&hero->player->chr, 0xB00002, 10.0f, 0.0f, 0x40000001);
        }
        mag = 1.0f;
    }
    mag = mag * 6.666666666666667;
    dir = &hero->mover.targetDir;
    PSVECScale(dir, &hero->vel, mag);
}

void fn_1_2D80(M722_HERO *hero)
{
}

/* Running or walking, with some slack so the motion does not flicker. */
u8 fn_1_2D84(M722_HERO *hero, float mag)
{
    if (hero->running) {
        if (mag < 0.7f) {
            hero->running = FALSE;
        }
    }
    else if (mag > 0.90000004f) {
        hero->running = TRUE;
    }
    return hero->running;
}

/* Hit: enter. Falls one way or the other by which side the flag came from. */
void fn_1_2DD4(M722_HERO *hero)
{
    switch (hero->hitSide) {
        case 0:
            fn_1_16F54(&hero->player->chr, 0xB0000E, 10.0f, 0.0f, 0);
            break;
        case 1:
            fn_1_16F54(&hero->player->chr, 0xB00011, 10.0f, 0.0f, 0);
            break;
    }
    hero->vel.x = 0.0f;
    hero->vel.y = 0.0f;
    hero->vel.z = 0.0f;
    hero->step = 0;
    hero->caught = TRUE;
}

/* Hit: lie down for 1.8 seconds, get up, then idle. */
void fn_1_2EBC(M722_HERO *hero)
{
    float t;

    switch (hero->step) {
        case 0:
            t = lbl_1_bss_20 - hero->stateTime;
            if (t < 1.8f) {
                break;
            }
            hero->step++;
            switch (hero->hitSide) {
                case 0:
                    fn_1_16F54(&hero->player->chr, 0xB0000F, 10.0f, 0.0f, 0);
                    break;
                case 1:
                    fn_1_16F54(&hero->player->chr, 0xB00012, 10.0f, 0.0f, 0);
                    break;
            }
        case 1:
            if (fn_1_1715C(&hero->player->chr)) {
                M722_HEROSET(hero, 0);
                fn_1_5CE4(&hero->mover, 0, 0.0f);
            }
            break;
    }
}

void fn_1_30B0(M722_HERO *hero)
{
}

/* Win: enter. */
void fn_1_30B4(M722_HERO *hero)
{
    fn_1_16E84(&hero->player->chr, 0xB00017, 0x40000001);
    hero->step = 0;
}

/* Win: wait, cheer, then run off. */
void fn_1_3100(M722_HERO *hero)
{
    float t;

    switch (hero->step) {
        case 0:
            t = lbl_1_bss_20 - hero->stateTime;
            if (t < 1.8f) {
                break;
            }
            hero->step++;
            hero->stateTime = lbl_1_bss_20;
        case 1:
            fn_1_16F54(&hero->player->chr, 0xB00018, 10.0f, 0.0f, 0);
            hero->step++;
        case 2:
            if (!fn_1_1715C(&hero->player->chr)) {
                break;
            }
            fn_1_16F54(&hero->player->chr, 0xB00002, 10.0f, 0.0f, 0x40000001);
            hero->step++;
            hero->stateTime = lbl_1_bss_20;
        case 3:
            hero->vel.x = 0.33333334f;
            hero->vel.y = 0.0f;
            hero->vel.z = 6.6666665f;
            t = lbl_1_bss_20 - hero->stateTime;
            if (t < 0.25f) {
                break;
            }
            M722_HEROSET(hero, 0);
            break;
    }
}

void fn_1_3370(M722_HERO *hero)
{
}

/* Keeps the hero within 300 of the ring's centre. */
void fn_1_3374(M722_HERO *hero)
{
    float max = 300.0f;
    HuVecF d;
    float len;

    PSVECSubtract(&hero->pos, (HuVecF *)&lbl_1_rodata_144, &d);
    d.y = 0.0f;
    len = PSVECMag(&d);
    if (len >= max) {
        PSVECScale(&d, &d, (max - len) / len);
        PSVECAdd(&d, &hero->pos, &hero->pos);
    }
}

/* Puts the hero at t between its last and new position. */
void fn_1_3438(M722_HERO *hero, float t)
{
    HuVecF d;
    PSVECSubtract(&hero->pos, &hero->oldPos, &d);
    PSVECScale(&d, &d, t);
    PSVECAdd(&hero->oldPos, &d, &hero->pos);
}

/* A flag hit the hero. */
void fn_1_3494(M722_HERO *hero, struct M722_FLAG_s *flag)
{
    M722_HeroHit(hero, flag);
}

/* Registers the hero's hooks around the objects' update. */
void fn_1_362C(void)
{
    fn_1_1DBE8(0, fn_1_3668);
    fn_1_1DCF0(0, fn_1_3BA8);
}

/* Before the objects run: the computer moves any hero it controls. */
void fn_1_3668(void)
{
    M722_VECTOR list;
    M722_VECTOR *p;
    u32 num;
    s32 i;
    M722_HERO *hero;

    p = &list;
    p->cap = 0;
    p->size = 0;
    p->data = NULL;
    fn_1_1DF78(0, &list);
    num = list.size;
    for (i = 0; i < num; i++) {
        hero = ((M722_HERO **)list.data)[i];
        if (lbl_1_bss_24 && fn_1_2941C(hero->player)) {
            fn_1_591C(hero);
        }
    }
    if (list.data) {
        fn_1_1379C(list.data);
    }
}

/* from m735DLL/game:fn_1_6420 */
M722_VECTOR *fn_1_3738(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1379C(vec->data);
        }
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

/* from m735DLL/game:fn_1_64B4 */
M722_VECTOR *fn_1_37CC(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1379C(vec->data);
        }
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

/* Does a sphere (centre c, radius rc) touch the capsule from a to b (radius ra)?
   If it does, out is how far the sphere has to move to clear it. */
u8 fn_1_3858(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *out, float ra, float rc)
{
    HuVecF axis;
    HuVecF foot;
    HuVecF off;
    HuVecF off2;
    float ta;
    float tb;
    float tc;
    float dist;
    float mid;
    float edge;
    float dist2;
    HuVecF *end;

    PSVECSubtract(b, a, &axis);
    PSVECNormalize(&axis, &axis);
    ta = PSVECDotProduct(&axis, a);
    tb = PSVECDotProduct(&axis, b);
    tc = PSVECDotProduct(&axis, c);
    if (tc + rc < ta) {
        return FALSE;
    }
    if (tc - rc > tb) {
        return FALSE;
    }
    PSVECScale(&axis, &foot, tc - ta);
    PSVECAdd(a, &foot, &foot);
    PSVECSubtract(c, &foot, &off);
    dist = PSVECMag(&off);
    if (dist > ra + rc) {
        return FALSE;
    }
    if (!(tc < ta) && !(tc > tb) && 0.0f != dist) {
        PSVECScale(&off, out, ((ra + rc) - dist) / dist);
        return TRUE;
    }
    if (dist < ra) {
        mid = 0.5f * (ta + tb);
        edge = tc < mid ? ta - rc : tb + rc;
        PSVECScale(&axis, out, edge - tc);
        return TRUE;
    }
    PSVECScale(&off, &off, ra / dist);
    end = tc < ta ? a : b;
    PSVECAdd(end, &off, &foot);
    PSVECSubtract(c, &foot, &off2);
    dist2 = PSVECMag(&off2);
    if (dist2 > rc) {
        return FALSE;
    }
    if (0.0f != dist2) {
        PSVECScale(&off2, out, (rc - dist2) / dist2);
    }
    return TRUE;
}

/* The hero's height. */
float fn_1_3B78(M722_HERO *hero)
{
    return fn_1_2A228(hero->player);
}

/* After the objects run: a flag that touches a hero knocks it down. */
void fn_1_3BA8(void)
{
    M722_VECTOR heroes;
    M722_VECTOR flags;
    M722_VECTOR *p;
    u32 numHeroes;
    u32 numFlags;
    s32 i;
    s32 j;
    M722_HERO *hero;
    struct M722_FLAG_s *flag;
    HuVecF foot;
    HuVecF head;
    HuVecF push;
    float height;

    if (!lbl_1_bss_24) {
        return;
    }
    p = &heroes;
    p->cap = 0;
    p->size = 0;
    p->data = NULL;
    p = &flags;
    p->cap = 0;
    p->size = 0;
    p->data = NULL;
    fn_1_1DF78(0, &heroes);
    fn_1_1DF78(4, &flags);
    numHeroes = heroes.size;
    numFlags = flags.size;
    for (i = 0; i < numHeroes; i++) {
        hero = ((M722_HERO **)heroes.data)[i];
        foot = hero->pos;
        head = hero->pos;
        height = fn_1_2A228(hero->player);
        head.y += height;
        for (j = 0; j < numFlags; j++) {
            flag = ((struct M722_FLAG_s **)flags.data)[j];
            if (fn_1_3858(&foot, &head, &flag->pos, &push, 1.0f, 40.0f)) {
                M722_HeroHit(hero, flag);
                fn_1_6FB4(flag);
            }
        }
    }
    if (flags.data) {
        fn_1_1379C(flags.data);
    }
    if (heroes.data) {
        fn_1_1379C(heroes.data);
    }
}

/* The hero won. */
void fn_1_3F08(M722_HERO *hero)
{
    fn_1_16F54(&hero->player->chr, 0xB00006, 10.0f, 0.0f, 0);
}

/* The hero lost. */
void fn_1_3F60(M722_HERO *hero)
{
    fn_1_16F54(&hero->player->chr, 0xB00007, 10.0f, 0.0f, 0);
}

/* Deletes the hero. */
M722_HERO *fn_1_3FB8(M722_HERO *hero, s16 del)
{
    if (hero) {
        hero->listener.vtbl = lbl_1_data_E8;
        if (&hero->ai) {
            fn_1_1379C(hero->ai);
        }
        if (&hero->states) {
            if (&hero->states && M722_TreeRoot(&hero->states)) {
                fn_1_4478(&hero->states, M722_TreeRoot(&hero->states));
            }
        }
        fn_1_16438(&hero->tag, -1);
        fn_1_1D408(&hero->listener, 0);
        if (del > 0) {
            fn_1_1379C(hero);
        }
    }
    return hero;
}

/* Owner of one heap block (the block is freed with it). */
void **fn_1_4084(void **owner, s16 del)
{
    if (owner) {
        fn_1_1379C(*owner);
        if (del > 0) {
            fn_1_1379C(owner);
        }
    }
    return owner;
}

/* from m727DLL/game:fn_1_2890 */
M722_TREE *fn_1_40D8(M722_TREE *tree, s16 del)
{
    if (tree) {
        if (tree && M722_TreeRoot(tree)) {
            fn_1_4478(tree, M722_TreeRoot(tree));
        }
        if (del > 0) {
            fn_1_1379C(tree);
        }
    }
    return tree;
}

void fn_1_415C(void *alloc, void *p, s32 num)
{
    fn_1_1379C(p);
}

void fn_1_4184(void *alloc, void *p)
{
}

/* from m727DLL/game:fn_1_2914 */
M722_TREE *fn_1_4188(M722_TREE *tree, s16 del)
{
    if (tree) {
        if (M722_TreeRoot(tree)) {
            fn_1_4478(tree, M722_TreeRoot(tree));
        }
        if (del > 0) {
            fn_1_1379C(tree);
        }
    }
    return tree;
}

/* from m727DLL/game:fn_1_2990 */
M722_STATEPAIR *fn_1_4204(M722_TREE *tree, s32 *key)
{
    M722_TREENODE *found = NULL;
    M722_TREENODE *parent = M722_TREE_END(tree);
    M722_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M722_STATEPAIR pair;

    while (node) {
        parent = node;
        if (M722_StateLess(&tree->comp, key, (s32 *)&node->key)) {
            node = node->left;
            left = TRUE;
        }
        else {
            found = parent;
            node = node->right;
            left = FALSE;
            leftmost = FALSE;
        }
    }
    if (found == NULL || M722_StateLess(&tree->comp, (s32 *)&found->key, key)) {
        pair.key = *key;
        return (M722_STATEPAIR *)&fn_1_4924(tree, parent, left, leftmost, &pair)->key;
    }
    return (M722_STATEPAIR *)&found->key;
}

/* from m727DLL/game:fn_1_2AF8 */
void fn_1_436C(M722_TREENODE **result, M722_TREE *tree, s32 *key)
{
    M722_TREENODE *node = tree->root;
    M722_TREENODE *lower = M722_TREE_END(tree);

    while (node) {
        if (!M722_StateLess(&tree->comp, (s32 *)&node->key, key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M722_TREE_END(tree) || M722_StateLess(&tree->comp, key, (s32 *)&lower->key)) {
        *result = M722_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

/* from m727DLL/game:fn_1_2C04 */
void fn_1_4478(M722_TREE *tree, M722_TREENODE *node)
{
    if (node->left) {
        fn_1_4478(tree, node->left);
    }
    if (node->right) {
        fn_1_4478(tree, node->right);
    }
    fn_1_4184(fn_1_48E0(tree), &node->key);
    fn_1_415C(fn_1_48D8(tree), node, 1);
}

void *fn_1_48D8(M722_TREE *tree)
{
    return &tree->root;
}

void *fn_1_48E0(M722_TREE *tree)
{
    return tree;
}

/* from m727DLL/game:fn_1_3070 */
M722_TREE *fn_1_48E4(M722_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M722_TREE_END(tree);
    return tree;
}

/* from m727DLL/game:fn_1_30B0 */
M722_TREENODE *fn_1_4924(M722_TREE *tree, M722_TREENODE *parent, u8 left, u8 leftmost, M722_STATEPAIR *value)
{
    M722_TREENODE *node;
    M722_STATEPAIR *dst;

    if (tree->size > (u32)-1 - 1) {
        fprintf(M722_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1369C(0x38);
    if (node == NULL) {
        fprintf(M722_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    dst = (M722_STATEPAIR *)&node->key;
    if (dst) {
        *dst = *value;
    }
    node->right = NULL;
    node->left = NULL;
    node->parentColor = (u32)parent | (node->parentColor & 1);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    tree->size++;
    fn_1_4AD4(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* from m727DLL/game:fn_1_3260 */
void fn_1_4AD4(M722_TREENODE *x, M722_TREENODE *root)
{
    M722_TREENODE *y;
    x->parentColor |= 1;
    while (x != root && M722_TREE_RED(M722_TREE_PARENT(x))) {
        M722_TREENODE *parent = M722_TREE_PARENT(x);
        M722_TREENODE *grand = M722_TREE_PARENT(parent);
        if (parent == grand->left) {
            y = grand->right;
            if (y && M722_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->right) {
                    x = parent;
                    fn_1_4FDC(x, &root);
                }
                M722_TREE_PARENT(x)->parentColor &= ~1;
                M722_TREE_PARENT(M722_TREE_PARENT(x))->parentColor |= 1;
                fn_1_4F14(M722_TREE_PARENT(M722_TREE_PARENT(x)), &root);
            }
        }
        else {
            y = grand->left;
            if (y && M722_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->left) {
                    x = parent;
                    fn_1_4F14(x, &root);
                }
                M722_TREE_PARENT(x)->parentColor &= ~1;
                M722_TREE_PARENT(M722_TREE_PARENT(x))->parentColor |= 1;
                fn_1_4FDC(M722_TREE_PARENT(M722_TREE_PARENT(x)), &root);
            }
        }
    }
    root->parentColor &= ~1;
}

/* from m727DLL/game:fn_1_36A0 */
void fn_1_4F14(M722_TREENODE *x, M722_TREENODE **root)
{
    M722_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M722_TREE_PARENT(x)->left) {
        M722_TREE_PARENT(x)->left = y;
    }
    else {
        M722_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* from m727DLL/game:fn_1_36A0 */
void fn_1_4FDC(M722_TREENODE *x, M722_TREENODE **root)
{
    M722_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M722_TREE_PARENT(x)->left) {
        M722_TREE_PARENT(x)->left = y;
    }
    else {
        M722_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* from m735DLL/game:fn_1_7514 */
M722_VECTOR *fn_1_50A4(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M722_VecData(vec)) {
            M722_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

void fn_1_5128(void *alloc, void *p)
{
}

void fn_1_512C(void *alloc, void *p)
{
}

M722_AI *fn_1_5130(M722_AI *ai, M722_HERO *hero)
{
    return M722_AiInit(ai, hero);
}

/* Every frame the computer steers away from the flags and the ring's edge. */
void fn_1_5180(M722_AI *ai)
{
    HuVecF zero;

    ai->force.x = 0.0f;
    ai->force.y = 0.0f;
    ai->force.z = 0.0f;
    zero = *(HuVecF *)lbl_1_rodata_168;
    fn_1_5284(ai, 1.0f);
    fn_1_552C(ai, 1.0f);
    fn_1_59C0(ai->hero, &ai->force);
}

/* Adds a scaled push to the AI's stick. */
void fn_1_522C(M722_AI *ai, HuVecF *v, float s)
{
    PSVECScale(v, v, s);
    PSVECAdd(v, &ai->force, &ai->force);
}

/* Away from the flags, at most max. */
void fn_1_5284(M722_AI *ai, float max)
{
    M722_VECTOR list;
    M722_VECTOR *p;
    HuVecF push;
    float mag;
    float scale;

    if (max <= 0.0f) {
        return;
    }
    p = &list;
    p->cap = 0;
    p->size = 0;
    p->data = NULL;
    fn_1_6E98(&list);
    push = *(HuVecF *)lbl_1_rodata_17C;
    fn_1_57B4(&push, &list, &ai->hero->pos);
    mag = PSVECMag(&push);
    scale = mag > max ? max / mag : 1.0f;
    PSVECScale(&push, &push, scale);
    PSVECScale(&push, &push, 1.0f);
    PSVECAdd(&push, &ai->force, &ai->force);
    if (list.data) {
        fn_1_1379C(list.data);
    }
}

/* from m735DLL/game:fn_1_6420 */
M722_VECTOR *fn_1_540C(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1379C(vec->data);
        }
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

/* from m735DLL/game:fn_1_64B4 */
M722_VECTOR *fn_1_54A0(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1379C(vec->data);
        }
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

/* Away from the ring's edge, turned 20 degrees so the hero circles, at most max. */
void fn_1_552C(M722_AI *ai, float max)
{
    float edge;
    HuVecF *pos;
    HuVecF d;
    float len;
    float r;
    float f;
    Mtx rot;
    float mag;
    float scale;

    if (max > 0.0f) {
        edge = 280.0f;
        pos = &ai->hero->pos;
        PSVECSubtract(pos, (HuVecF *)lbl_1_rodata_188, &d);
        d.y = 0.0f;
        len = PSVECMag(&d);
        r = edge - len;
        if (r < 0.01) {
            r = 0.01;
        }
        f = M722_PUSH(0.05, 100.0, r);
        PSMTXRotRad(rot, 'Y', 0.34906584f);
        PSMTXMultVec(rot, &d, &d);
        PSVECScale(&d, &d, -f / len);
        mag = PSVECMag(&d);
        scale = mag > max ? max / mag : 1.0f;
        PSVECScale(&d, &d, scale);
        PSVECScale(&d, &d, 1.0f);
        PSVECAdd(&d, &ai->force, &ai->force);
    }
}

/* Adds the push away from each point in list to out. */
void fn_1_57B4(HuVecF *out, M722_VECTOR *list, HuVecF *pos)
{
    u32 num = list->size;
    s32 i;
    HuVecF *pt;
    HuVecF d;
    float r;
    float f;

    for (i = 0; i < num; i++) {
        pt = ((HuVecF **)list->data)[i];
        PSVECSubtract(pos, pt, &d);
        r = PSVECMag(&d);
        f = M722_PUSH(2.0, 250.0, r);
        PSVECScale(&d, &d, f / r);
        PSVECAdd(&d, out, out);
    }
}

/* The computer moves the hero: makes its AI the first time. */
void fn_1_591C(M722_HERO *hero)
{
    M722_AI *ai;

    if (hero->ai == NULL) {
        ai = fn_1_1369C(sizeof(M722_AI));
        if (ai) {
            ai = M722_AiInit(ai, hero);
        }
        M722_RESET(hero->ai, ai, fn_1_1379C(hero->ai));
    }
    else {
        fn_1_5180(hero->ai);
    }
}

/* Turns a push into the hero's stick. */
void fn_1_59C0(M722_HERO *hero, HuVecF *force)
{
    float mag;

    force->y = 0.0f;
    mag = PSVECMag(force);
    if (mag > 1.0f) {
        PSVECScale(force, force, 1.0f / mag);
        mag = 1.0f;
    }
    hero->stickX = force->x;
    hero->stickY = -force->z;
    hero->stickMag = mag;
}

/* from m727DLL/game:fn_1_7978 */
void fn_1_5A88(HuVecF *dir, float deg)
{
    float rad = M722_DEG2RAD(deg);

    dir->x = sin(rad);
    dir->z = cos(rad);
    dir->y = 0.0f;
}

M722_MOVER *fn_1_5B18(M722_MOVER *mv)
{
    mv->pos.x = 0.0f;
    mv->pos.y = 0.0f;
    mv->pos.z = 0.0f;
    fn_1_5CE4(mv, 1, 0.0f);
    return mv;
}

/* from m727DLL/game:fn_1_7A08 */
void fn_1_5B8C(M722_MOVER *mv, float dt)
{
    float rad;

    mv->yaw += fn_1_23C8C(mv->targetYaw, mv->yaw, 720.0f * dt);
    rad = M722_DEG2RAD(mv->yaw);
    mv->dir.x = sin(rad);
    mv->dir.z = cos(rad);
    mv->dir.y = 0.0f;
}

/* from m727DLL/game:fn_1_7AC8 */
void fn_1_5C4C(M722_MOVER *mv, HuVecF *at, u8 snap)
{
    float rad = atan2(at->x - mv->pos.x, at->z - mv->pos.z);

    fn_1_5CE4(mv, snap, 180.0 * (rad / 3.141592653589793));
}

/* Sets the heading to deg degrees; snap turns there at once. */
void fn_1_5CE4(M722_MOVER *mv, u8 snap, float deg)
{
    float rad;

    mv->targetYaw = deg;
    rad = M722_DEG2RAD(mv->targetYaw);
    mv->targetDir.x = sin(rad);
    mv->targetDir.z = cos(rad);
    mv->targetDir.y = 0.0f;
    if (snap) {
        mv->yaw = deg;
        rad = M722_DEG2RAD(deg);
        mv->dir.x = sin(rad);
        mv->dir.z = cos(rad);
        mv->dir.y = 0.0f;
    }
}

/* from m727DLL/game:fn_1_7C1C */
void fn_1_5E08(M722_MOVER *mv, M722_MODEL *model)
{
    fn_1_24A64(model, &mv->pos);
    fn_1_24B84(model, mv->yaw);
}

/* A screen-sized (320x240) RGB565 texture to copy the screen into. */
M722_SCREEN *fn_1_5E54(M722_SCREEN *scr)
{
    u32 size = GXGetTexBufferSize(320, 240, GX_TF_RGB565, GX_FALSE, 0);

    scr->buf = fn_1_1371C(size);
    GXInitTexObj(&scr->tex, scr->buf, 320, 240, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&scr->tex, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    return scr;
}

/* Deletes a screen copy. */
M722_SCREEN *fn_1_5F14(M722_SCREEN *scr, s16 del)
{
    if (scr) {
        fn_1_13800(scr->buf);
        if (del > 0) {
            fn_1_1379C(scr);
        }
    }
    return scr;
}

/* Copies the 640x480 screen into the texture (halved), clearing it if asked. */
void fn_1_5F68(M722_SCREEN *scr, u8 clear)
{
    GXTexFmt fmt;
    u16 height;
    GXBool doClear;
    GXColor black = { 0, 0, 0, 0 };
    GXColor color;

    GXSetTexCopySrc(0, 0, 640, 480);
    fmt = GXGetTexObjFmt(&scr->tex);
    height = GXGetTexObjHeight(&scr->tex);
    GXSetTexCopyDst(GXGetTexObjWidth(&scr->tex), height, fmt, GX_TRUE);
    if (clear) {
        doClear = GX_TRUE;
    }
    else {
        doClear = GX_FALSE;
    }
    GXCopyTex(GXGetTexObjData(&scr->tex), doClear);
    GXPixModeSync();
    color = black;
    GXSetCopyClear(color, 0xFFFFFF);
}

/* The water ring: a strip of 64 segments from radius lbl_1_bss_80 to lbl_1_bss_84. */
M722_BIG *fn_1_6064(M722_BIG *big, u32 texA, M722_SCREEN *scrA, M722_SCREEN *scrB, u32 texB)
{
    float ratio;
    s32 i;
    float ang;
    float s;
    float c;
    float *stIn;
    float *stOut;
    HuVecF *in;
    HuVecF *out;

    fn_1_1D32C(&big->listener, 3);
    fn_1_2457C(&big->model, fn_1_6684);
    big->listener.vtbl = lbl_1_data_13C;
    big->texA = texA;
    big->texB = texB;
    big->scrA = scrA;
    big->scrB = scrB;
    fn_1_1FB88(&big->cache, 0x1000);
    fn_1_24E84(&big->model, big);
    fn_1_24D10(&big->model, 4);
    fn_1_24CD8(&big->model, 3);
    big->spinDir.x = 0.0f;
    big->spinDir.y = 0.0f;
    big->spinDir.z = 0.0f;
    big->wave = 0.0f;
    big->spin = 0.0f;
    ratio = lbl_1_bss_80 / lbl_1_bss_84;
    for (i = 0; i < 64; i++) {
        ang = fn_1_6C98(2.0 * (float)i * 0.015625);
        s = sin(ang);
        c = cos(ang);
        stIn = big->st[i * 2];
        stOut = big->st[i * 2 + 1];
        stIn[0] = s * ratio;
        stIn[1] = c * ratio;
        stOut[0] = s;
        stOut[1] = c;
        in = &big->verts[i * 2];
        out = &big->verts[i * 2 + 1];
        in->x = s * lbl_1_bss_80;
        in->y = 0.0f;
        in->z = c * lbl_1_bss_80;
        out->x = s * lbl_1_bss_84;
        out->y = 0.0f;
        out->z = c * lbl_1_bss_84;
    }
    DCStoreRangeNoSync(big->st, sizeof(big->st));
    return big;
}

/* Deletes a model. */
M722_MODEL *fn_1_6344(M722_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            fn_1_248FC(model, -1);
        }
        if (del > 0) {
            fn_1_1379C(model);
        }
    }
    return model;
}

/* Every frame: the waves along the ring and the slow turn of the warp. */
void fn_1_63A4(M722_BIG *big)
{
    float base = -80.0f;
    s32 i;
    float ang;
    float y;
    HuVecF *in;
    HuVecF *out;
    float rad;
    float s;
    float c;

    for (i = 0; i < 64; i++) {
        ang = fn_1_6C98(2.0 * (float)i * 0.015625);
        y = base + sin(16.0f * ang + big->wave) * 5.0;
        in = &big->verts[i * 2];
        out = &big->verts[i * 2 + 1];
        in->y = y;
        out->y = y;
    }
    DCStoreRangeNoSync(big->verts, sizeof(big->verts));
    big->wave += fn_1_6C98(0.03333333333333333);
    if (big->wave > fn_1_6C98(1.0)) {
        big->wave -= fn_1_6C98(2.0);
    }
    big->spin += fn_1_6C98(0.00016666666666666666);
    if (big->spin > fn_1_6C98(1.0)) {
        big->spin -= fn_1_6C98(2.0);
    }
    rad = big->spin;
    s = sin(rad);
    c = cos(rad);
    big->spinDir.x = s;
    big->spinDir.y = c;
}

/* The ring's model hook. */
void fn_1_6684(HU3D_MODEL *model, Mtx *mtx)
{
    M722_BIG *big = model->hookData;
    fn_1_66CC(big, model, mtx);
}

/* Draws the water ring: the two screen copies warped by the ripple textures. */
void fn_1_66CC(M722_BIG *big, HU3D_MODEL *model, Mtx *mtx)
{
    HU3D_CAMERA *camera;
    Mtx m;
    GXColor shade;
    GXColor tint;
    s32 i;

    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    fn_1_1FB2C(&big->scrA->tex, GX_TEXMAP0);
    fn_1_1FB2C(&big->scrB->tex, GX_TEXMAP1);
    fn_1_12968(big->texA, 0, GX_TEXMAP2, 1, 1);
    fn_1_12968(big->texB, 0, GX_TEXMAP3, 1, 1);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetNumChans(0);
    GXSetNumTexGens(3);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX3x4, GX_TG_TEX0, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD2, GX_TG_MTX3x4, GX_TG_TEX0, GX_TEXMTX2, GX_FALSE, GX_PTIDENTITY);
    camera = &Hu3DCamera[Hu3DCameraNo];
    C_MTXLightPerspective(m, camera->fov, camera->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXConcat(m, *mtx, m);
    GXLoadTexMtxImm(m, GX_TEXMTX0, GX_MTX3x4);
    PSMTXRotRad(m, 'Z', big->spin);
    GXLoadTexMtxImm(m, GX_TEXMTX1, GX_MTX3x4);
    PSMTXTranspose(m, m);
    PSMTXScaleApply(m, m, 3.0f, 3.0f, 1.0f);
    GXLoadTexMtxImm(m, GX_TEXMTX2, GX_MTX3x4);
    GXSetNumIndStages(1);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP2);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetIndTexMtx(GX_ITM_0, (float (*)[3])lbl_1_rodata_248, 0);
    GXSetNumTevStages(4);
    shade.r = 0;
    shade.g = 0;
    shade.b = 0;
    shade.a = 0x80;
    GXSetTevColor(GX_TEVREG1, shade);
    tint.r = 0xD0;
    tint.g = 0xD0;
    tint.b = 0xF0;
    tint.a = 0x10;
    GXSetTevColor(GX_TEVREG2, tint);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE3, GX_TEXCOORD2, GX_TEXMAP3, GX_COLOR_NULL);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C2, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG0);
    GXSetTevIndWarp(GX_TEVSTAGE1, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_TEXC, GX_CC_C1, GX_CC_A1, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_COMP_BGR24_GT, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevIndWarp(GX_TEVSTAGE2, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_C0, GX_CC_TEXC, GX_CC_CPREV, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevIndWarp(GX_TEVSTAGE3, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetTevColorIn(GX_TEVSTAGE3, GX_CC_ZERO, GX_CC_TEXC, GX_CC_A2, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)lbl_1_rodata_260);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)lbl_1_rodata_278);
    GXSetArray(GX_VA_POS, big->verts, sizeof(HuVecF));
    GXSetArray(GX_VA_TEX0, big->st, sizeof(big->st[0]));
    if (fn_1_1FD64(&big->cache, 0)) {
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 130);
        for (i = 0; i < 64; i++) {
            GXPosition1x16(i * 2);
            GXTexCoord1x16(i * 2);
            GXPosition1x16(i * 2 + 1);
            GXTexCoord1x16(i * 2 + 1);
        }
        GXPosition1x16(0);
        GXTexCoord1x16(0);
        GXPosition1x16(1);
        GXTexCoord1x16(1);
        fn_1_1FE90(&big->cache);
    }
    fn_1_6C50();
}

/* Puts the TEV stages back to direct. */
void fn_1_6C50(void)
{
    s32 i;

    GXSetNumIndStages(0);
    for (i = 0; i < 16; i++) {
        GXSetTevDirect(i);
    }
}

double fn_1_6C98(double x)
{
    return 3.141592653589793 * x;
}

/* The ball's limits. */
void fn_1_6CAC(void)
{
    lbl_1_bss_80 = 365.0f;
    lbl_1_bss_84 = 625.0f;
}

/* A water ball: a copy of the ball model, drawn with the screen copy through a warp. */
M722_FLAG *fn_1_6CE0(M722_FLAG *ball, M722_MODEL *src, u32 tex, M722_SCREEN *scr)
{
    s16 id;

    fn_1_1D32C(&ball->listener, 4);
    ball->listener.vtbl = lbl_1_data_154;
    fn_1_24848(&ball->model, src);
    ball->tex = tex;
    ball->scr = scr;
    id = ball->model.id;
    Hu3DModelMatHookSet(id, fn_1_6FF4);
    fn_1_24D10(&ball->model, 6);
    fn_1_24CD8(&ball->model, 6);
    fn_1_2539C(&ball->model);
    fn_1_24E84(&ball->model, ball);
    fn_1_2539C(&ball->model);
    fn_1_2497C(&ball->model, 1);
    fn_1_24C58(&ball->model, lbl_1_bss_88 / lbl_1_bss_8C);
    ball->pos.x = 0.0f;
    ball->pos.y = 0.0f;
    ball->pos.z = 0.0f;
    ball->scroll.x = 0.0f;
    ball->scroll.y = 0.0f;
    ball->scroll.z = 0.0f;
    ball->rot.x = 0.0f;
    ball->rot.y = 0.0f;
    ball->rot.z = 0.0f;
    ball->rot.w = 1.0f;
    ball->scale = 0.1f;
    ball->wobble = 0.0f;
    ball->burst = FALSE;
    return ball;
}

/* The positions of the flags. */
void fn_1_6E98(M722_VECTOR *out)
{
    M722_VECTOR list;
    M722_VECTOR *p;
    u32 num;
    s32 i;
    struct M722_FLAG_s *flag;
    HuVecF *pos;

    p = &list;
    p->cap = 0;
    p->size = 0;
    p->data = NULL;
    fn_1_1DF78(4, &list);
    num = list.size;
    for (i = 0; i < num; i++) {
        flag = ((struct M722_FLAG_s **)list.data)[i];
        pos = &flag->pos;
        fn_1_785C(out, (u32 *)out->data + out->size, 1, (u32 *)&pos);
    }
    if (list.data) {
        fn_1_1379C(list.data);
    }
}

/* Throws the ball from pos with velocity vel; it lasts t seconds. */
void fn_1_6F6C(M722_FLAG *ball, HuVecF *pos, HuVecF *vel, float t)
{
    ball->pos = *pos;
    ball->vel = *vel;
    ball->endTime = lbl_1_bss_20 + t;
}

/* The ball bursts. */
void fn_1_6FB4(M722_FLAG *ball)
{
    ball->burst = TRUE;
    fn_1_10EDC(1, 0x59C, &ball->pos);
}

/* The ball's material hook (Hu3DModelMatHookSet). */
void fn_1_6FF4(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *mat)
{
    fn_1_75A4(drawObj->model->hookData, drawObj, mat);
}

/* Every frame: grow, fall and bounce on the floor; burst on a hero, past the water's
   edge or at the end of the round, leaving a splash. */
void fn_1_7034(M722_FLAG *ball)
{
    HuVecF back;
    HuVecF splash;
    M722_PLANE *plane;
    HuVecF v;
    float dt2;
    float dist;
    float dot;
    float k;
    float push;
    HuVecF axis;
    M722_QUAT q;
    MtxPtr mtx;
    float s;

    PSVECScale(&ball->vel, &back, -2.0f);
    back.y += 2.0f * PSVECMag(&ball->vel);
    if (ball->burst || PSVECMag(&ball->pos) > lbl_1_bss_90 || lbl_1_bss_25) {
    burst:
        PSVECScale(&ball->vel, &splash, 0.0f);
        fn_1_954C(&ball->pos, &splash, 60);
        M722_VDELP(ball);
        return;
    }
    ball->scale += 0.03333333333333333;
    if (ball->scale > 1.0f) {
        ball->scale = 1.0f;
    }
    dt2 = 0.016666666666666666 * 0.016666666666666666;
    ball->vel.y -= 980.0000000000001 * dt2;
    plane = M722_FloorPlane(lbl_1_bss_38);
    if (fn_1_AA70(lbl_1_bss_38, &ball->pos, ball->vel.y)) {
        dist = plane->d + PSVECDotProduct(&plane->n, &ball->pos);
        if (dist < lbl_1_bss_88) {
            dot = PSVECDotProduct(&plane->n, &ball->vel);
            k = dot * -2.0f;
            PSVECScale(&plane->n, &v, k);
            PSVECAdd(&v, &ball->vel, &ball->vel);
            dist = lbl_1_bss_88 - dist;
            PSVECScale(&plane->n, &v, dist);
            PSVECAdd(&v, &ball->pos, &ball->pos);
            push = 5.0f;
            PSVECScale(&plane->n, &v, push);
        }
    }
    else if (ball->pos.y - lbl_1_bss_88 < lbl_1_bss_94) {
        fn_1_10EDC(1, 0x59E, &ball->pos);
        goto burst;
    }
    PSVECAdd(&ball->vel, &ball->pos, &ball->pos);
    fn_1_23DF0(&axis, &ball->rot, 'Y');
    fn_1_24024(&q, &axis, &ball->vel);
    PSQUATMultiply((Quaternion *)&q, (Quaternion *)&ball->rot, (Quaternion *)&ball->rot);
    fn_800A7FB0((Quaternion *)&ball->rot, (Quaternion *)&ball->rot);
    mtx = fn_1_24EA4(&ball->model);
    PSMTXQuat(mtx, (Quaternion *)&ball->rot);
    s = ball->scale + 0.05f * sin(ball->wobble);
    PSMTXScaleApply(fn_1_24EA4(&ball->model), fn_1_24EA4(&ball->model), s, s, s);
    ball->scroll.y -= 0.1f / 60.0;
    if (ball->scroll.y < 0.0f) {
        ball->scroll.y += 1.0f;
    }
    fn_1_24A64(&ball->model, &ball->pos);
    ball->wobble += fn_1_6C98(0.13333333333333333);
    if (ball->wobble > fn_1_7C78(1.0f)) {
        ball->wobble -= fn_1_7C78(2.0f);
    }
}

/* from m753DLL/game:fn_1_6114 */
M722_WATER *fn_1_751C(M722_WATER *water, s16 del)
{
    if (water) {
        water->listener.vtbl = lbl_1_data_154;
        if (&water->model && &water->model) {
            fn_1_248FC(&water->model, -1);
        }
        fn_1_1D408(&water->listener, 0);
        if (del > 0) {
            fn_1_1379C(water);
        }
    }
    return water;
}

/* The ball's material hook: the screen copy through the scrolling warp, tinted blue. */
void fn_1_75A4(M722_FLAG *ball, HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *mat)
{
    HU3D_CAMERA *camera;
    Mtx m;
    Mtx warp;
    GXColor tint;

    fn_1_1FB2C(&ball->scr->tex, GX_TEXMAP0);
    fn_1_12968(ball->tex, 0, GX_TEXMAP1, 1, 1);
    GXSetZMode(GX_TRUE, GX_LESS, GX_TRUE);
    GXSetNumTexGens(2);
    GXSetNumTevStages(1);
    camera = &Hu3DCamera[Hu3DCameraNo];
    C_MTXLightPerspective(m, camera->fov, camera->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXConcat(m, drawObj->matrix, m);
    GXLoadTexMtxImm(m, GX_TEXMTX1, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
    tint.r = 0xAA;
    tint.g = 0xBE;
    tint.b = 0xFF;
    tint.a = 0x40;
    GXSetTevColor(GX_TEVREG0, tint);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumIndStages(1);
    PSMTXScale(warp, 0.1f, 0.1f, 0.1f);
    PSMTXTransApply(warp, warp, ball->scroll.x, ball->scroll.y, ball->scroll.z);
    GXLoadTexMtxImm(warp, GX_TEXMTX0, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetIndTexMtx(GX_ITM_0, (float (*)[3])lbl_1_rodata_318, -1);
    Hu3DMatLightSet(drawObj->model, 0, mat->hiliteScale);
}

/* from m735DLL/game:fn_1_7610 */
void fn_1_785C(M722_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M722_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}

/* The water: ball radius, ripple size, the edge and the surface height. */
void fn_1_7C14(void)
{
    lbl_1_bss_88 = 40.0f;
    lbl_1_bss_8C = 50.0f;
    lbl_1_bss_90 = 625.0f;
    lbl_1_bss_94 = -80.0f;
}

float fn_1_7C78(float x)
{
    return 3.141592653589793 * x;
}

/* A ripple spreads; TRUE when it has faded. */
u8 fn_1_7C90(M722_RIPPLE *rip)
{
    return M722_RippleStep(rip);
}

/* Draws a ripple as a flat quad. */
void fn_1_7CF4(M722_RIPPLE *rip)
{
    M722_RippleDraw(rip);
}

/* The ripple layer: draws the ripples on the floor with texture tex. */
M722_LAYER *fn_1_7F2C(M722_LAYER *layer, u32 tex)
{
    M722_LAYER *base = layer;
    M722_DLIST *list;

    fn_1_1D32C(&base->listener, 3);
    fn_1_1F8C0(&base->hook);
    base->listener.vtbl = lbl_1_data_1C8;
    base->hook.vtbl = &lbl_1_data_1C8[4];
    list = &layer->list;
    lbl_1_bss_6C = list ? (M722_LAYER *)((u8 *)list - 0x18) : NULL;
    layer->listener.vtbl = lbl_1_data_1A4;
    layer->hook.vtbl = &lbl_1_data_1A4[4];
    fn_1_8CB8(&layer->list);
    layer->dataNum = tex;
    fn_1_24D10(&layer->hook.model, 1);
    fn_1_24CD8(&layer->hook.model, 1);
    return layer;
}

/* from m735DLL/game:fn_1_5F00 */
M722_DLIST *fn_1_8000(M722_DLIST *list, s16 del)
{
    if (list) {
        if (list && list) {
            M722_RippleClear(list);
        }
        if (del > 0) {
            fn_1_1379C(list);
        }
    }
    return list;
}

/* from m735DLL/game:fn_1_5F98 */
M722_DLIST *fn_1_8098(M722_DLIST *list, s16 del)
{
    if (list) {
        if (list) {
            M722_RippleClear(list);
        }
        if (del > 0) {
            fn_1_1379C(list);
        }
    }
    return list;
}

/* Deletes the ripple layer. */
M722_LAYER *fn_1_8128(M722_LAYER *layer, s16 del)
{
    M722_DLNODE *first;
    M722_DLNODE *last;
    M722_DLNODE *res;

    if (layer) {
        layer->listener.vtbl = lbl_1_data_1A4;
        layer->hook.vtbl = &lbl_1_data_1A4[4];
        if (&layer->list && &layer->list && &layer->list) {
            last = &layer->list.head;
            first = layer->list.head.next;
            fn_1_89A8(&res, &layer->list, &first, &last);
        }
        if (&layer->list) {
            lbl_1_bss_6C = NULL;
        }
        if (layer) {
            layer->listener.vtbl = lbl_1_data_1C8;
            layer->hook.vtbl = &lbl_1_data_1C8[4];
            fn_1_1F914(&layer->hook, 0);
            fn_1_1D408(&layer->listener, 0);
        }
        if (del > 0) {
            fn_1_1379C(layer);
        }
    }
    return layer;
}

/* A ripple at pos on the floor. */
void fn_1_8248(HuVecF *pos)
{
    M722_RIPPLE rip;
    M722_LAYER *layer;
    M722_DLIST *list;
    M722_DLNODE *end;
    M722_DLNODE *res;

    rip.pos = *pos;
    rip.radius = 100.0f;
    rip.life = 1.0f;
    rip.pos.y = -90.0f;
    layer = lbl_1_bss_6C;
    list = &layer->list;
    end = &list->head;
    fn_1_8B0C(&res, list, &end, &rip);
}

/* Every frame: the ripples spread, and the faded ones go. */
void fn_1_82F8(M722_LAYER *layer)
{
    M722_DLNODE *it;
    M722_DLNODE *pos;
    M722_DLNODE *next;

    if (layer->list.size) {
        it = layer->list.head.next;
        while (it != &layer->list.head) {
            if (M722_RippleStep((M722_RIPPLE *)(it + 1))) {
                pos = it;
                fn_1_8A84(&next, &layer->list, &pos);
                it = next;
            }
            else {
                it = it->next;
            }
        }
    }
}

/* Draws the ripples (the layer's hook). */
void fn_1_8414(M722_LAYER *layer, Mtx mtx)
{
    M722_DLNODE *end;
    M722_DLNODE *it;

    if (layer->list.size) {
        GXLoadPosMtxImm(mtx, GX_PNMTX0);
        fn_1_12968(layer->dataNum, 0, GX_TEXMAP0, 1, 1);
        GXSetCullMode(GX_CULL_NONE);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
        GXSetZCompLoc(GX_TRUE);
        GXSetZMode(GX_FALSE, GX_LEQUAL, GX_FALSE);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
        GXSetNumTevStages(1);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GXClearVtxDesc();
        GXSetVtxDescv((GXVtxDescList *)lbl_1_rodata_378);
        GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)lbl_1_rodata_398);
        GXBegin(GX_QUADS, GX_VTXFMT0, layer->list.size * 4);
        end = &layer->list.head;
        for (it = layer->list.head.next; it != end; it = it->next) {
            M722_RippleDraw((M722_RIPPLE *)(it + 1));
        }
    }
}

/* from m735DLL/game:fn_1_6A98 */
M722_DLIST *fn_1_8920(M722_DLIST *list, s16 del)
{
    if (list) {
        M722_RippleClear(list);
        if (del > 0) {
            fn_1_1379C(list);
        }
    }
    return list;
}

/* from m735DLL/game:fn_1_5C38 */
M722_DLNODE **fn_1_89A8(M722_DLNODE **result, M722_DLIST *list, M722_DLNODE **first, M722_DLNODE **last)
{
    M722_DLNODE *tail;
    M722_DLNODE *head;
    M722_DLNODE *node;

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
        fn_1_1379C(node);
        list->size--;
    }
    *result = *last;
    return result;
}

/* from m735DLL/game:fn_1_6F5C */
M722_DLNODE **fn_1_8A84(M722_DLNODE **result, M722_DLIST *list, M722_DLNODE **pos)
{
    M722_DLNODE *node = *pos;

    *pos = node->next;
    node->prev->next = node->next;
    node->next->prev = node->prev;
    fn_1_1379C(node);
    list->size--;
    *result = *pos;
    return result;
}

/* list<M722_RIPPLE>::insert(pos, value) */
void fn_1_8B0C(M722_DLNODE **result, M722_DLIST *list, M722_DLNODE **pos, M722_RIPPLE *value)
{
    u8 alloc = lbl_1_bss_A0;
    u8 alloc2 = alloc;
    M722_DLNODE *head = &list->head;
    M722_DLNODE *node;
    M722_DLNODE *hold;
    M722_RIPPLE *p;
    M722_DLNODE *at;

    node = fn_1_1369C(sizeof(M722_DLNODE) + sizeof(M722_RIPPLE));
    if (node == NULL) {
        fprintf(M722_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    /* the new node sits in a holder that frees it if the copy throws */
    hold = node;
    p = (M722_RIPPLE *)(hold + 1);
    if (p) {
        *p = *value;
    }
    node = hold;
    hold = NULL;
    at = *pos;
    at->prev->next = node;
    node->prev = at->prev;
    at->prev = node;
    node->next = at;
    list->size++;
    *result = node;
    if (hold) {
        fn_1_1379C(hold);
    }
}

/* from m735DLL/game:fn_1_6FE4 */
M722_DLIST *fn_1_8CB8(M722_DLIST *list)
{
    list->size = 0;
    list->head.next = &list->head;
    list->head.prev = &list->head;
    return list;
}

void fn_1_8CEC(void)
{
    lbl_1_bss_98 = 365.0f;
    lbl_1_bss_9C = 625.0f;
}

asm void fn_1_8D20(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_8D94
}

asm void fn_1_8D28(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_8414
}

asm void fn_1_8D30(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_8128
}

/* from m735DLL/game:fn_1_1C3C */
void *fn_1_8D38(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_6C = NULL;
        if (del > 0) {
            fn_1_1379C(obj);
        }
    }
    return obj;
}

/* Deletes a drawing layer's base. */
M722_LAYER *fn_1_8D94(M722_LAYER *layer, s16 del)
{
    if (layer) {
        layer->listener.vtbl = lbl_1_data_1C8;
        layer->hook.vtbl = lbl_1_data_1C8 + 4;
        fn_1_1F914(&layer->hook, 0);
        fn_1_1D408(&layer->listener, 0);
        if (del > 0) {
            fn_1_1379C(layer);
        }
    }
    return layer;
}

/* from m735DLL/game:fn_1_EE60 */
void *fn_1_8E14(void **owner, s16 del)
{
    if (owner) {
        if (*owner) {
            fn_1_1379C(*owner);
        }
        if (del > 0) {
            fn_1_1379C(owner);
        }
    }
    return owner;
}

/* A droplet falls and bounces; TRUE when it is gone. */
u8 fn_1_8EAC(M722_DROP *drop)
{
    return M722_DropStep(drop);
}

void fn_1_9118(M722_DROP *drop, Mtx view, Mtx viewT)
{
    M722_DropMtx(drop, view, viewT);
}

/* The splash layer (lbl_1_bss_68): droplets drawn with the screen copy. */
M722_FXLAYER *fn_1_9210(M722_FXLAYER *fx, M722_SCREEN *scr)
{
    M722_FXLAYER *base;
    M722_DLNODE *last;
    M722_DLNODE *first;
    M722_DLNODE *res;

    lbl_1_bss_68 = fx;
    base = fx;
    fn_1_1D32C(&base->listener, 5);
    fn_1_1F8C0(&base->hook);
    base->listener.vtbl = lbl_1_data_1C8;
    base->hook.vtbl = &lbl_1_data_1C8[4];
    fx->listener.vtbl = lbl_1_data_20C;
    fx->hook.vtbl = &lbl_1_data_20C[4];
    fx->scr = scr;
    fn_1_A244(&fx->list);
    fn_1_24D10(&fx->hook.model, 4);
    fn_1_24CD8(&fx->hook.model, 6);
    last = &fx->list.head;
    first = fx->list.head.next;
    fn_1_9F24(&res, &fx->list, &first, &last);
    return fx;
}

/* from m735DLL/game:fn_1_5F00 */
M722_DLIST *fn_1_9308(M722_DLIST *list, s16 del)
{
    if (list) {
        if (list && list) {
            M722_DropClear(list);
        }
        if (del > 0) {
            fn_1_1379C(list);
        }
    }
    return list;
}

/* from m735DLL/game:fn_1_5F98 */
M722_DLIST *fn_1_93A0(M722_DLIST *list, s16 del)
{
    if (list) {
        if (list) {
            M722_DropClear(list);
        }
        if (del > 0) {
            fn_1_1379C(list);
        }
    }
    return list;
}

/* from m702DLL/game:fn_1_1C08 */
M722_FXLAYER *fn_1_9430(M722_FXLAYER *effect, s16 del)
{
    M722_DLNODE *first;
    M722_DLNODE *last;
    M722_DLNODE *result;

    if (effect) {
        effect->listener.vtbl = lbl_1_data_20C;
        effect->hook.vtbl = lbl_1_data_20C + 4;
        if (&effect->list && &effect->list && &effect->list) {
            last = &effect->list.head;
            first = effect->list.head.next;
            fn_1_9F24(&result, &effect->list, &first, &last);
        }
        if (effect) {
            effect->listener.vtbl = lbl_1_data_1C8;
            effect->hook.vtbl = lbl_1_data_1C8 + 4;
            fn_1_1F914(&effect->hook, 0);
            fn_1_1D408(&effect->listener, 0);
        }
        if (effect) {
            lbl_1_bss_68 = NULL;
        }
        if (del > 0) {
            fn_1_1379C(effect);
        }
    }
    return effect;
}

/* num droplets splash up from pos with velocity vel. */
void fn_1_954C(HuVecF *pos, HuVecF *vel, s32 num)
{
    M722_FXLAYER *fx = lbl_1_bss_68;
    M722_FXLAYER *p = fx;
    float spread;
    s32 i;
    HuVecF v;
    HuVecF ofs;
    float range;
    float mag;
    float scale;
    M722_DROP drop;
    M722_DLNODE *end;
    M722_DLNODE *res;

    if (p) {
        spread = 4.1666665f;
        for (i = 0; i < num; i++) {
            v = *vel;
            v.x += fn_1_2A8CC(-spread, spread);
            v.y += fn_1_2A8CC(spread, 2.0f * spread);
            v.z += fn_1_2A8CC(-spread, spread);
            range = 40.0f;
            ofs.x = fn_1_2A8CC(-range, range);
            ofs.y = fn_1_2A8CC(-range, range);
            ofs.z = fn_1_2A8CC(-range, range);
            mag = PSVECMag(&ofs);
            scale = mag > range ? range / mag : 1.0f;
            PSVECScale(&ofs, &ofs, scale);
            PSVECAdd(pos, &ofs, &ofs);
            drop.pos = ofs;
            drop.vel = v;
            drop.size = 100.0f * fn_1_2A8CC(0.1f, 0.3f);
            end = &p->list.head;
            fn_1_A088(&res, &p->list, &end, &drop);
        }
    }
}

/* Every frame: the droplets fall, and the gone ones go. */
void fn_1_97D4(M722_FXLAYER *fx)
{
    M722_DLNODE *it;
    M722_DLNODE *pos;
    M722_DLNODE *next;

    if (fx->list.size) {
        it = fx->list.head.next;
        while (it != &fx->list.head) {
            if (M722_DropStep((M722_DROP *)(it + 1))) {
                pos = it;
                fn_1_A000(&next, &fx->list, &pos);
                it = next;
            }
            else {
                it = it->next;
            }
        }
    }
}

/* Draws the droplets with the screen copy (the layer's hook). */
void fn_1_9AF8(M722_FXLAYER *fx, Mtx mtx)
{
    HU3D_CAMERA *camera;
    Mtx viewT;
    M722_DLNODE *it;
    M722_DLNODE *end;

    if (fx->list.size) {
        fn_1_9D04(fx);
        fn_1_1FB2C(&fx->scr->tex, GX_TEXMAP0);
        camera = &Hu3DCamera[Hu3DCameraNo];
        C_MTXLightPerspective(lbl_1_bss_AC, camera->fov, camera->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
        PSMTXTranspose(mtx, viewT);
        it = fx->list.head.next;
        end = &fx->list.head;
        for (; it != end; it = it->next) {
            M722_DropMtx((M722_DROP *)(it + 1), mtx, viewT);
            fn_1_9E70(fx);
        }
    }
}

/* The GX state for the droplets. */
void fn_1_9D04(M722_FXLAYER *fx)
{
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_RASC, GX_CC_RASA, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 0xFF);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)lbl_1_rodata_424);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)lbl_1_rodata_43C);
    GXSetArray(GX_VA_POS, (void *)lbl_1_rodata_480, 3);
    GXSetArray(GX_VA_CLR0, (void *)lbl_1_rodata_4C0, 2);
}

/* Draws one droplet. */
void fn_1_9E70(M722_FXLAYER *fx)
{
    GXCallDisplayList((void *)lbl_1_rodata_4E0, 0x20);
}

/* from m735DLL/game:fn_1_6A98 */
M722_DLIST *fn_1_9E9C(M722_DLIST *list, s16 del)
{
    if (list) {
        M722_DropClear(list);
        if (del > 0) {
            fn_1_1379C(list);
        }
    }
    return list;
}

/* from m735DLL/game:fn_1_5C38 */
M722_DLNODE **fn_1_9F24(M722_DLNODE **result, M722_DLIST *list, M722_DLNODE **first, M722_DLNODE **last)
{
    M722_DLNODE *tail;
    M722_DLNODE *head;
    M722_DLNODE *node;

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
        fn_1_1379C(node);
        list->size--;
    }
    *result = *last;
    return result;
}

/* from m735DLL/game:fn_1_6F5C */
M722_DLNODE **fn_1_A000(M722_DLNODE **result, M722_DLIST *list, M722_DLNODE **pos)
{
    M722_DLNODE *node = *pos;

    *pos = node->next;
    node->prev->next = node->next;
    node->next->prev = node->prev;
    fn_1_1379C(node);
    list->size--;
    *result = *pos;
    return result;
}

/* list<M722_DROP>::insert(pos, value) */
void fn_1_A088(M722_DLNODE **result, M722_DLIST *list, M722_DLNODE **pos, M722_DROP *value)
{
    u8 alloc = lbl_1_bss_DC;
    u8 alloc2 = alloc;
    M722_DLNODE *head = &list->head;
    M722_DLNODE *node;
    M722_DLNODE *hold;
    M722_DROP *p;
    M722_DLNODE *at;

    node = fn_1_1369C(sizeof(M722_DLNODE) + sizeof(M722_DROP));
    if (node == NULL) {
        fprintf(M722_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    /* the new node sits in a holder that frees it if the copy throws */
    hold = node;
    p = (M722_DROP *)(hold + 1);
    if (p) {
        *p = *value;
    }
    node = hold;
    hold = NULL;
    at = *pos;
    at->prev->next = node;
    node->prev = at->prev;
    at->prev = node;
    node->next = at;
    list->size++;
    *result = node;
    if (hold) {
        fn_1_1379C(hold);
    }
}

/* from m735DLL/game:fn_1_6FE4 */
M722_DLIST *fn_1_A244(M722_DLIST *list)
{
    list->size = 0;
    list->head.next = &list->head;
    list->head.prev = &list->head;
    return list;
}

/* The droplets' gravity, per frame. */
void fn_1_A278(void)
{
    float dt2 = 0.016666666666666666 * 0.016666666666666666;
    lbl_1_bss_A8 = 2.0 * (980.665 * dt2);
}

asm void fn_1_A2E0(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_9AF8
}

asm void fn_1_A2E8(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_9430
}

/* from m735DLL/game:fn_1_1C3C */
void *fn_1_A2F0(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_68 = NULL;
        if (del > 0) {
            fn_1_1379C(obj);
        }
    }
    return obj;
}

/* from m735DLL/game:fn_1_EE60 */
void *fn_1_A34C(void **owner, s16 del)
{
    if (owner) {
        if (*owner) {
            fn_1_1379C(*owner);
        }
        if (del > 0) {
            fn_1_1379C(owner);
        }
    }
    return owner;
}

/* The tilting floor: the two floor models follow its tilt. */
M722_FLOOR *fn_1_A3E4(M722_FLOOR *floor, M722_MODEL *modelA, M722_MODEL *modelB)
{
    M722_EASE ease;

    fn_1_1D32C(&floor->listener, 2);
    floor->listener.vtbl = lbl_1_data_250;
    floor->modelA = modelA;
    floor->modelB = modelB;
    floor->time = 0;
    fn_1_AC4C(&floor->ease, 0.0f, 0);
    floor->time = fn_1_F4(1);
    floor->from.x = 0.0f;
    floor->from.y = 0.0f;
    floor->from.z = 0.0f;
    floor->from.w = 1.0f;
    floor->to.x = 0.0f;
    floor->to.y = 0.0f;
    floor->to.z = 0.0f;
    floor->to.w = 1.0f;
    floor->cur.x = 0.0f;
    floor->cur.y = 0.0f;
    floor->cur.z = 0.0f;
    floor->cur.w = 1.0f;
    fn_1_AC4C(&ease, 0.0f, 0);
    floor->ease = ease;
    ((void (*)(M722_FLOOR *))floor->listener.vtbl[3])(floor);
    return floor;
}

/* from m783DLL/game:fn_1_BB8 */
M722_PCAM *fn_1_A58C(M722_PCAM *pc, s16 del)
{
    if (pc) {
        pc->listener.vtbl = lbl_1_data_250;
        fn_1_1D408(&pc->listener, 0);
        if (del > 0) {
            fn_1_1379C(pc);
        }
    }
    return pc;
}

/* Eases to a random tilt of up to deg degrees over sec seconds. */
void fn_1_A5F0(M722_FLOOR *floor, float sec, float deg)
{
    HuVecF dir;
    float rad;
    float s;
    float mag;
    float scale;
    HuVecF axis;
    M722_QUAT q;

    dir.y = 0.0f;
    dir.x = fn_1_2A8CC(-1.0f, 1.0f);
    dir.z = fn_1_2A8CC(-1.0f, 1.0f);
    rad = 0.017453292f * deg;
    s = sin(rad);
    mag = PSVECMag(&dir);
    scale = mag > s ? s / mag : 1.0f;
    PSVECScale(&dir, &dir, scale);
    dir.y = cos(rad);
    fn_800A7FB0((Quaternion *)&floor->cur, (Quaternion *)&floor->from);
    fn_1_23DF0(&axis, &floor->from, 'Y');
    fn_1_24024(&q, &axis, &dir);
    PSQUATMultiply((Quaternion *)&q, (Quaternion *)&floor->from, (Quaternion *)&floor->to);
    fn_800A7FB0((Quaternion *)&floor->to, (Quaternion *)&floor->to);
    fn_1_AC90(&floor->ease, 0.0f, 1.0f, fn_1_ACC4(sec));
}

/* Leans the floor a little toward the hero. */
void fn_1_A7BC(M722_FLOOR *floor)
{
    HuVecF *pos = &lbl_1_bss_4C->pos;
    HuVecF up;
    HuVecF axis;
    M722_QUAT q;

    up = *pos;
    up.y = 5724.341f;
    fn_1_23DF0(&axis, &floor->cur, 'Y');
    fn_1_24024(&q, &axis, &up);
    PSQUATMultiply((Quaternion *)&q, (Quaternion *)&floor->cur, (Quaternion *)&floor->cur);
    fn_800A7FB0((Quaternion *)&floor->cur, (Quaternion *)&floor->cur);
}

/* Eases the floor back to level over sec seconds. */
void fn_1_A874(M722_FLOOR *floor, float sec)
{
    floor->from = floor->cur;
    floor->to.x = 0.0f;
    floor->to.y = 0.0f;
    floor->to.z = 0.0f;
    floor->to.w = 1.0f;
    fn_1_AC90(&floor->ease, 0.0f, 1.0f, fn_1_ACC4(sec));
}

/* Every frame: lean toward the hero, ease the tilt, move the models and the floor plane. */
void fn_1_A934(M722_FLOOR *floor)
{
    HuVecF *pos;
    HuVecF up;
    HuVecF axis;
    M722_QUAT q;
    MtxPtr mtxA;
    MtxPtr mtxB;
    HuVecF n;

    if (lbl_1_bss_24) {
        pos = &lbl_1_bss_4C->pos;
        up = *pos;
        up.y = 5724.341f;
        fn_1_23DF0(&axis, &floor->cur, 'Y');
        fn_1_24024(&q, &axis, &up);
        PSQUATMultiply((Quaternion *)&q, (Quaternion *)&floor->cur, (Quaternion *)&floor->cur);
        fn_800A7FB0((Quaternion *)&floor->cur, (Quaternion *)&floor->cur);
    }
    if (floor->ease.count <= floor->ease.max) {
        C_QUATSlerp((Quaternion *)&floor->from, (Quaternion *)&floor->to, (Quaternion *)&floor->cur, fn_1_AB14(fn_1_AB6C(&floor->ease)));
    }
    mtxA = fn_1_24EA4(floor->modelA);
    PSMTXQuat(mtxA, (Quaternion *)&floor->cur);
    mtxB = fn_1_24EA4(floor->modelB);
    PSMTXCopy(mtxA, mtxB);
    fn_1_23DF0(&n, &floor->cur, 'Y');
    fn_1_29258(&floor->plane, &n, (HuVecF *)&lbl_1_rodata_518);
}

/* Is pos over the floor (within 375 of its centre)? */
u8 fn_1_AA70(M722_FLOOR *floor, HuVecF *pos, float vy)
{
    float d2 = PSVECSquareDistance(pos, (HuVecF *)&lbl_1_rodata_518);
    float r = 375.0f;
    float r2 = r * r;
    return d2 < r2;
}

/* from m781DLL/game:fn_1_A48 */
float fn_1_AB14(float t)
{
    float t2 = t * t;
    float t3 = t2 * t;
    return 3.0f * t2 - 2.0f * t3;
}

/* from m753DLL/game:fn_1_7524 */
float fn_1_AB6C(M722_EASE *ease)
{
    float cur = ease->cur;
    if (ease->count <= ease->max) {
        double t = (double)++ease->count / (double)(ease->max + 1);
        cur = ease->from * (1.0 - t) + ease->to * t;
        ease->cur = cur;
    }
    return cur;
}

/* from m753DLL/game:fn_1_7604 */
void fn_1_AC4C(M722_EASE *ease, float to, s32 num)
{
    fn_1_AC90(ease, ease->cur, to, num);
}

/* from m753DLL/game:fn_1_7648 */
void fn_1_AC90(M722_EASE *ease, float from, float to, s32 num)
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

/* from m735DLL/game:fn_1_2B84 */
float fn_1_ACC4(float sec)
{
    return 60.0f * sec;
}

void fn_1_ACD8(M722_MODEL *model)
{
    fn_1_24D10(model, 4);
    fn_1_24CD8(model, 1);
}

/* Swimmer n, a copy of model src, going round on path n. */
M722_SWIMMER *fn_1_AD18(M722_SWIMMER *sw, M722_MODEL *src, s32 n)
{
    float r;

    fn_1_1D32C(&sw->listener, 6);
    sw->listener.vtbl = lbl_1_data_278;
    fn_1_2615C(&sw->mm, src);
    sw->path.id = -1;
    sw->wake.id = -1;
    fn_1_161A4(&sw->tag, 0);
    fn_1_262F0(&sw->mm, (u32 *)lbl_1_rodata_560, 5);
    fn_1_263B4(&sw->mm, 0x64001B, 0x40000001);
    fn_1_2497C(&sw->mm.model, 1);
    fn_1_24D10(&sw->mm.model, 4);
    fn_1_24CD8(&sw->mm.model, 1);
    fn_1_244DC(&sw->wake, n + 0x640020);
    fn_1_244DC(&sw->path, n + 0x640013);
    fn_1_24D10(&sw->wake, 4);
    fn_1_24CD8(&sw->wake, 1);
    fn_1_24D10(&sw->path, 4);
    fn_1_24CD8(&sw->path, 1);
    sw->tag.v[0] = 0.0f;
    sw->tag.v[1] = 0.0f;
    sw->tag.v[2] = 0.0f;
    r = 80.0f;
    sw->tag.v[3] = r;
    fn_1_25AA0(&sw->path, fn_1_2A8CC(0.1f, 0.7f), 1);
    sw->laps = 0;
    return sw;
}

/* Every frame: follow the path, face along it, and go round again the other way at its end. */
void fn_1_AEB4(M722_SWIMMER *sw)
{
    float ang;
    float deg;

    sw->oldPos = sw->pos;
    fn_1_257A8(&sw->path, lbl_1_data_260, &sw->pos);
    ang = atan2(sw->pos.x - sw->oldPos.x, sw->pos.z - sw->oldPos.z);
    fn_1_24A64(&sw->mm.model, &sw->pos);
    fn_1_24A64(&sw->wake, &sw->pos);
    deg = 57.29578f * ang;
    fn_1_24B84(&sw->mm.model, deg);
    fn_1_24B84(&sw->wake, deg);
    if (fn_1_25C48(&sw->path)) {
        if (++sw->laps & 1) {
            fn_1_24944(&sw->path, 0x40000004);
        }
        else {
            fn_1_2497C(&sw->path, 0x40000004);
        }
        fn_1_25AA0(&sw->path, fn_1_2A8CC(0.1f, 0.7f), 1);
    }
}

/* from m749DLL/game:fn_1_B908 (m722: event 6, model 0x64001F, depth 200 to 280) */
M722_SCHOOL *fn_1_B000(M722_SCHOOL *school, s32 num, float x, float z, float radius)
{
    M722_MODEL none;
    M722_FISH fish;
    HuVecF pos;
    M722_FISH *f;
    M722_MODEL *model;
    float angle;
    float dist; /* left unset before its first use, as in the original */
    float max;
    s32 i;

    fn_1_1D32C(&school->base, 6);
    school->base.vtbl = lbl_1_data_268;
    school->radius = radius;
    M722_VecInit(&school->models);
    none.id = -1;
    fn_1_BFC0(&school->models, num, &none);
    fn_1_248FC(&none, -1);
    M722_VecInit(&school->fish);
    fish = lbl_1_bss_E8;
    fn_1_C100(&school->fish, num, &fish);
    school->center.x = x;
    school->center.z = z;
    school->center.y = 0.0f;
    for (i = 0; i < num; i++) {
        max = fn_1_6C98(1.0);
        angle = fn_1_2A8CC(-fn_1_6C98(1.0), max);
        dist = fn_1_2A8CC(0.1f * dist, dist);
        pos.x = dist * cos(angle);
        pos.y = fn_1_2A8CC(200.0f, 280.0f);
        pos.z = dist * sin(angle);
        PSVECAdd(&school->center, &pos, &pos);
        fn_1_244DC(M722_FISHMDL(school, i), 0x64001F);
        fn_1_24944(M722_FISHMDL(school, i), 0x40000001);
        model = M722_FISHMDL(school, i);
        fn_1_257F8(model, fn_1_2A8CC(0.0f, 20.0f));
        f = &M722_FISHAT(school, i);
        f->pos.x = pos.x;
        f->pos.y = pos.y;
        f->pos.z = pos.z;
        M722_FISHAT(school, i).vel.x = (1.0 / 60.0) * fn_1_2A8CC(-100.0f, 100.0f);
        M722_FISHAT(school, i).vel.y = (1.0 / 60.0) * fn_1_2A8CC(-100.0f, 100.0f);
        f = &M722_FISHAT(school, i);
        f->vel.z = (1.0 / 60.0) * fn_1_2A8CC(-100.0f, 100.0f);
        {
            M722_QUAT *q = &M722_FISHAT(school, i).rot;
            q->x = 0.0f;
            q->y = 0.0f;
            q->z = 0.0f;
            q->w = 1.0f;
        }
        fn_1_24D10(M722_FISHMDL(school, i), 4);
    }
    return school;
}

/* from m735DLL/game:fn_1_3624 */
M722_VECTOR *fn_1_B480(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_C304(vec, 0);
        }
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

/* from m735DLL/game:fn_1_3684 */
M722_VECTOR *fn_1_B4E0(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_C304(vec, 0);
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

/* from m735DLL/game:fn_1_3624 */
M722_VECTOR *fn_1_B538(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_C278(vec, 0);
        }
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

/* from m735DLL/game:fn_1_3684 */
M722_VECTOR *fn_1_B598(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_C278(vec, 0);
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

/* from m749DLL/game:fn_1_BF50 */
M722_SCHOOL *fn_1_B5F0(M722_SCHOOL *school, s16 del)
{
    if (school) {
        school->base.vtbl = lbl_1_data_268;
        if (&school->fish && &school->fish) {
            fn_1_C304(&school->fish, 0);
        }
        if (&school->models && &school->models) {
            fn_1_C278(&school->models, 0);
        }
        fn_1_1D408(&school->base, 0);
        if (del > 0) {
            fn_1_1379C(school);
        }
    }
    return school;
}

/* from m749DLL/game:fn_1_BFFC */
float fn_1_B69C(HuVecF *v, HuVecF *out, float max)
{
    return M722_VecClamp(v, out, max);
}

/* from m749DLL/game:fn_1_C0E0 (m722 clamps the speed before the depth, and puts the place in the matrix) */
void fn_1_B780(M722_SCHOOL *school)
{
    s32 num = school->fish.size;
    M722_FISH *a;
    M722_FISH *b;
    HuVecF *vel;
    HuVecF diff;
    HuVecF step;
    HuVecF row;
    M722_QUAT turn;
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
        a = &M722_FISHAT(school, i);
        vel = &M722_FISHAT(school, i).vel;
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
        a = &M722_FISHAT(school, i);
        vel = &M722_FISHAT(school, i).vel;
        for (j = 0; j < num; j++) {
            if (i == j) {
                continue;
            }
            b = &M722_FISHAT(school, j);
            PSVECSubtract(&a->pos, &b->pos, &diff);
            dist = PSVECMag(&diff);
            PSVECScale(&diff, &diff, 1.0 / dist);
            k = 1.8 / pow(dist / 150.0, 3.0) + -1.8 / pow(dist / 150.0, 1.3);
            PSVECScale(&diff, &diff, k);
            PSVECAdd(&diff, vel, vel);
        }
    }
    for (i = 0; i < num; i++) {
        a = &M722_FISHAT(school, i);
        y = M722_FISHAT(school, i).vel.y;
        a->vel.y = M722_CLAMP(y, -10.0f, 10.0f);
        a = &M722_FISHAT(school, i);
        y = M722_FISHAT(school, i).pos.y;
        a->pos.y = M722_CLAMP(y, lbl_1_bss_E0, lbl_1_bss_E4);
        max = 2.1666667f;
        M722_VecClamp(&M722_FISHAT(school, i).vel, &step, max);
        a = &M722_FISHAT(school, i);
        PSVECAdd(&step, &a->pos, &a->pos);
        fn_1_23DF0(&row, &M722_FISHAT(school, i).rot, -90);
        fn_1_24024(&turn, &row, &step);
        PSQUATMultiply((Quaternion *)&turn, (Quaternion *)&M722_FISHAT(school, i).rot,
            (Quaternion *)&M722_FISHAT(school, i).rot);
        max = 21.666666f;
        M722_VecClamp(&M722_FISHAT(school, i).vel, &M722_FISHAT(school, i).vel, max);
        PSMTXQuat(mtx, (Quaternion *)&M722_FISHAT(school, i).rot);
        a = &M722_FISHAT(school, i);
        PSMTXTransApply(mtx, mtx, a->pos.x, a->pos.y, a->pos.z);
        fn_1_24EC4(M722_FISHMDL(school, i), mtx);
    }
}

/* from m749DLL/game:fn_1_C978 */
void fn_1_BFC0(M722_VECTOR *vec, u32 num, M722_MODEL *value)
{
    M722_MODEL *it;
    M722_MODEL *end;
    M722_MODEL *p;

    if (num == 0) {
        return;
    }
    if (num > 0x7FFFFFFF) {
        fprintf(M722_STDERR, "vector length error\n");
        fn_800F6464();
    }
    vec->data = fn_1_1369C(num * sizeof(M722_MODEL));
    if (vec->data == NULL) {
        fprintf(M722_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    vec->cap = num;
    end = (M722_MODEL *)vec->data + num;
    for (it = vec->data; it < end; it++) {
        p = it;
        if (p) {
            p->id = value->id;
        }
        vec->size++;
    }
}

/* from m749DLL/game:fn_1_CAB8 */
void fn_1_C100(M722_VECTOR *vec, u32 num, M722_FISH *value)
{
    M722_FISH *it;
    M722_FISH *end;
    M722_FISH *p;

    if (num == 0) {
        return;
    }
    if (num > 0x6666666) {
        fprintf(M722_STDERR, "vector length error\n");
        fn_800F6464();
    }
    vec->data = fn_1_1369C(num * sizeof(M722_FISH));
    if (vec->data == NULL) {
        fprintf(M722_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    vec->cap = num;
    end = (M722_FISH *)vec->data + num;
    for (it = vec->data; it < end; it++) {
        p = it;
        if (p) {
            *p = *value;
        }
        vec->size++;
    }
}

/* from m753DLL/game:fn_1_4404 */
void *fn_1_C278(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_C390(vec);
        if (vec->data) {
            fn_1_1379C(vec->data);
        }
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

/* from m753DLL/game:fn_1_4404 */
void *fn_1_C304(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_C404(vec);
        if (vec->data) {
            fn_1_1379C(vec->data);
        }
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

/* from m749DLL/game:fn_1_CD48 */
void fn_1_C390(M722_VECTOR *vec)
{
    M722_MODEL *first = vec->data;
    M722_MODEL *it = first + vec->size;
    M722_MODEL *model;

    while (it > first) {
        model = --it;
        if (model) {
            fn_1_248FC(model, -1);
        }
    }
    vec->size = 0;
}

/* from m735DLL/game:fn_1_5B38 */
void fn_1_C404(M722_VECTOR *vec)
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

/* The fish school's depth range. */
void fn_1_C460(void)
{
    lbl_1_bss_E0 = 200.0f;
    lbl_1_bss_E4 = 280.0f;
}

/* Foe for player, riding the ring models; side 0, 1 or 2 puts it left, back or right. */
M722_FOE *fn_1_C494(M722_FOE *foe, M722_PLAYER *player, M722_MODEL *modelA, M722_MODEL *modelB, M722_MODEL *modelC, s32 side)
{
    u8 comp;
    u8 alloc;
    MtxPtr mtx;
    M722_CHARMODEL *chr;
    MtxPtr chrMtx;
    float pi;
    Mtx rot;

    fn_1_1D32C(&foe->listener, 1);
    foe->listener.vtbl = lbl_1_data_32C;
    foe->ai = NULL;
    fn_1_AC4C(&foe->shake, 0.0f, 0);
    foe->player = player;
    fn_1_161A4(&foe->tag, 0);
    foe->modelA = modelA;
    foe->modelB = modelB;
    foe->modelC = modelC;
    fn_1_27034(&foe->seat, modelA->id, lbl_1_data_304);
    fn_1_27034(&foe->gun, modelA->id, lbl_1_data_310);
    fn_1_E348(&foe->states, &comp, &alloc);
    fn_1_24944(foe->modelC, 0x40000040);
    mtx = fn_1_24EA4(foe->modelC);
    PSMTXTrans(mtx, 0.0f, -10.0f, 0.0f);
    fn_1_25E1C(modelA);
    fn_1_27350(&foe->seat);
    chr = player ? &player->chr : NULL;
    chrMtx = fn_1_24EA4(&chr->model);
    pi = fn_1_6C98(1.0);
    PSMTXRotAxisRad(rot, (Vec *)&lbl_1_rodata_630, pi);
    PSMTXScaleApply(rot, chrMtx, 0.9f, 0.9f, 0.9f);
    PSMTXConcat(foe->seat.mtx, chrMtx, chrMtx);
    fn_1_27214(&foe->seat, (Mtx *)chrMtx);
    fn_1_16DCC(&player->chr, (u32 *)lbl_1_rodata_63C, 4);
    fn_1_16E84(&player->chr, 0xAA003A, 0x40000001);
    foe->tag.v[3] = 110.0f;
    foe->body.radius = 120.0f;
    fn_1_CA18(foe, 0, lbl_1_data_31F, &lbl_1_data_2BC, &lbl_1_data_2C8, &lbl_1_data_2D4);
    fn_1_CA18(foe, 3, lbl_1_data_324, &lbl_1_data_2E0, &lbl_1_data_2EC, &lbl_1_data_2F8);
    foe->state = -1;
    switch (side) {
        case 0:
            fn_1_CB6C(foe, 3);
            foe->body.pos.x = -lbl_1_bss_110;
            foe->body.pos.y = 0.0f;
            foe->body.pos.z = 0.0f;
            break;
        case 1:
            fn_1_CB6C(foe, 0);
            foe->body.pos.x = 0.0f;
            foe->body.pos.y = 0.0f;
            foe->body.pos.z = -lbl_1_bss_110;
            break;
        case 2:
            fn_1_CB6C(foe, 3);
            foe->body.pos.x = lbl_1_bss_110;
            foe->body.pos.y = 0.0f;
            foe->body.pos.z = 0.0f;
            break;
    }
    foe->ripplePos = foe->body.pos;
    foe->nextThrow = 0.0f;
    foe->speed = 0.0f;
    foe->oldSpeed = 0.0f;
    foe->curSpeed = 0.0f;
    foe->throwing = FALSE;
    foe->stunEnd = 0.0f;
    return foe;
}

/* from m727DLL/game:fn_1_2890 */
M722_TREE *fn_1_C994(M722_TREE *tree, s16 del)
{
    if (tree) {
        if (tree && M722_TreeRoot(tree)) {
            fn_1_DEDC(tree, M722_TreeRoot(tree));
        }
        if (del > 0) {
            fn_1_1379C(tree);
        }
    }
    return tree;
}

/* Adds a state to the foe. */
void fn_1_CA18(M722_FOE *foe, s32 id, char *name, M722_PTMF *update, M722_PTMF *enter, M722_PTMF *leave)
{
    M722_STATEDEF def = { NULL };

    def.name = name;
    def.update = *update;
    def.enter = *enter;
    def.leave = *leave;
    fn_1_DC68(&foe->states, &id)->def = def;
}

/* Changes the foe's state. */
void fn_1_CB6C(M722_FOE *foe, s32 next)
{
    M722_FOESET(foe, next);
}

float fn_1_CC4C(M722_FOE *foe)
{
    return M722_FoeElapsed(foe);
}

/* Registers the foes' hooks around the objects' update. */
void fn_1_CC64(void)
{
    fn_1_1DBE8(1, fn_1_D288);
    fn_1_1DCF0(1, fn_1_D358);
}

/* Deletes a foe. */
M722_FOE *fn_1_CCA0(M722_FOE *foe, s16 del)
{
    if (foe) {
        foe->listener.vtbl = lbl_1_data_32C;
        if (&foe->states && &foe->states && M722_TreeRoot(&foe->states)) {
            fn_1_DEDC(&foe->states, M722_TreeRoot(&foe->states));
        }
        fn_1_27120(&foe->gun, -1);
        fn_1_27120(&foe->seat, -1);
        fn_1_16438(&foe->tag, -1);
        if (&foe->ai) {
            fn_1_1379C(foe->ai);
        }
        fn_1_1D408(&foe->listener, 0);
        if (del > 0) {
            fn_1_1379C(foe);
        }
    }
    return foe;
}

/* Every frame: read the stick, run the state, turn, throw, shake and leave ripples. */
void fn_1_CD84(M722_FOE *foe)
{
    float r;
    float r2;
    M722_PTMF update;
    float d2;

    foe->oldSpeed = foe->speed;
    if (lbl_1_bss_24 && !fn_1_2941C(foe->player)) {
        foe->throwing = (fn_1_2980C(foe->player) & PAD_BUTTON_A) != 0;
        foe->speed = -fn_1_29D3C(foe->player) + fn_1_29E04(foe->player);
    }
    if (!lbl_1_bss_24 || lbl_1_bss_20 < foe->stunEnd) {
        foe->speed = 0.0f;
        foe->throwing = FALSE;
    }
    if (foe->state >= 0) {
        update = fn_1_DC68(&foe->states, &foe->state)->def.update;
        M722_CALLPTMF1(update, foe);
    }
    fn_1_D898(foe);
    fn_1_DA80(foe);
    if (foe->throwing) {
        fn_1_CF7C(foe);
    }
    fn_1_D074(foe);
    fn_1_273B8(&foe->seat);
    fn_1_273B8(&foe->gun);
    r = 50.0;
    r2 = r * r;
    d2 = PSVECSquareDistance(&foe->ripplePos, &foe->body.pos);
    if (d2 > r2) {
        foe->ripplePos = foe->body.pos;
        fn_1_8248(&foe->body.pos);
    }
}

/* Throws a water ball from the gun, at most once every 2.4 seconds. */
void fn_1_CF7C(M722_FOE *foe)
{
    MtxPtr mtx;
    HuVecF *pos;
    HuVecF dir;
    M722_FLAG *ball;
    float speed;

    if (foe->nextThrow <= lbl_1_bss_20) {
        fn_1_8248(&foe->body.pos);
        mtx = foe->gun.mtx;
        pos = &foe->gun.pos;
        dir.x = mtx[0][2];
        dir.y = mtx[1][2];
        dir.z = mtx[2][2];
        ball = fn_1_1688();
        speed = -6.6666665f;
        PSVECScale(&dir, &dir, speed);
        fn_1_6F6C(ball, pos, &dir, 1.6f);
        foe->nextThrow = 2.4f + lbl_1_bss_20;
        fn_1_10EDC(1, 0x59B, &foe->body.pos);
    }
}

/* Shakes the foe's models while the shake eases out. */
void fn_1_D074(M722_FOE *foe)
{
    float amp = fn_1_AB6C(&foe->shake);
    HuVecF ofs;
    float mag;
    float scale;
    HuVecF zero;

    if (amp > 0.0f) {
        ofs.x = fn_1_2A8CC(-amp, amp);
        ofs.y = fn_1_2A8CC(-amp, amp);
        ofs.z = fn_1_2A8CC(-amp, amp);
        mag = PSVECMag(&ofs);
        scale = mag > amp ? amp / mag : 1.0f;
        PSVECScale(&ofs, &ofs, scale);
        fn_1_24A64(foe->modelA, &ofs);
        fn_1_24A64(foe->modelB, &ofs);
        fn_1_24A64(foe->modelC, &ofs);
    }
    else {
        zero = lbl_1_rodata_6AC;
        fn_1_24A64(foe->modelA, &zero);
        fn_1_24A64(foe->modelB, &zero);
        fn_1_24A64(foe->modelC, &zero);
    }
}

void fn_1_D1E8(M722_FOE *foe)
{
}

void fn_1_D1EC(M722_FOE *foe)
{
}

void fn_1_D1F0(M722_FOE *foe)
{
}

/* demo: enter */
void fn_1_D1F4(M722_FOE *foe)
{
    foe->step = 0;
}

/* demo: after 2 seconds, throw once. */
void fn_1_D200(M722_FOE *foe)
{
    switch (foe->step) {
        case 0:
            if (M722_FoeElapsed(foe) >= 2.0f) {
                foe->throwing = TRUE;
                foe->step++;
                foe->stateTime = lbl_1_bss_20;
            }
            break;
        case 1:
            break;
    }
}

void fn_1_D284(M722_FOE *foe)
{
}

/* Runs the computer foes' AI. */
void fn_1_D288(void)
{
    M722_VECTOR list;
    M722_VECTOR *p = &list;
    u32 num;
    s32 i;
    M722_FOE *foe;

    p->cap = 0;
    p->size = 0;
    p->data = NULL;
    fn_1_1DF78(1, &list);
    num = list.size;
    for (i = 0; i < num; i++) {
        foe = ((M722_FOE **)list.data)[i];
        if (lbl_1_bss_24 && fn_1_2941C(foe->player)) {
            fn_1_E77C(foe);
        }
    }
    if (list.data) {
        fn_1_1379C(list.data);
    }
}

/* After the frame: push the foes apart, follow the riders, and catch balls that hit a foe. */
void fn_1_D358(void)
{
    M722_VECTOR foes;
    M722_VECTOR *p = &foes;
    M722_VECTOR balls;
    M722_VECTOR *q;
    u32 num;
    u32 ballNum;
    s32 i;
    s32 j;
    M722_FOE *a;
    M722_FOE *b;
    M722_FOE *foe;
    M722_CHARMODEL *chr;
    MtxPtr mtx;
    MtxPtr gun;
    HuVecF dir;
    M722_SPHERE sphere;
    M722_FLAG *ball;
    float r;

    p->cap = 0;
    p->size = 0;
    p->data = NULL;
    fn_1_1DF78(1, &foes);
    num = foes.size;
    for (i = 0; i < num - 1; i++) {
        a = ((M722_FOE **)foes.data)[i];
        for (j = i + 1; j < num; j++) {
            b = ((M722_FOE **)foes.data)[j];
            fn_1_2D424(&a->body, &b->body, 0.5f, 1.0f);
        }
    }
    for (i = 0; i < num; i++) {
        foe = ((M722_FOE **)foes.data)[i];
        chr = foe->player ? &foe->player->chr : NULL;
        mtx = fn_1_24EA4(&chr->model);
        foe->tag.v[0] = mtx[0][3];
        foe->tag.v[1] = mtx[1][3];
        foe->tag.v[2] = mtx[2][3];
        fn_1_DA80(foe);
        fn_1_273B8(&foe->seat);
        fn_1_273B8(&foe->gun);
        PSVECSubtract(&foe->body.pos, &foe->oldPos, &foe->vel);
        foe->oldPos = foe->body.pos;
    }
    q = &balls;
    q->cap = 0;
    q->size = 0;
    q->data = NULL;
    fn_1_1DF78(4, &balls);
    ballNum = balls.size;
    r = 40.0f;
    sphere.radius = r;
    for (i = 0; i < num; i++) {
        foe = ((M722_FOE **)foes.data)[i];
        gun = foe->gun.mtx;
        dir.x = gun[0][2];
        dir.y = gun[1][2];
        dir.z = gun[2][2];
        for (j = 0; j < ballNum; j++) {
            ball = ((M722_FLAG **)balls.data)[j];
            sphere.pos = ball->pos;
            if (PSVECDotProduct(&dir, &ball->vel) > 0.0f && fn_1_2D37C(&sphere, &foe->body)) {
                fn_1_D6F8(foe, ball);
                fn_1_6FB4(ball);
            }
        }
    }
    if (balls.data) {
        fn_1_1379C(balls.data);
    }
    if (foes.data) {
        fn_1_1379C(foes.data);
    }
}

/* A ball hit the foe: an effect, a rumble, two seconds stunned and a shake. */
void fn_1_D6F8(M722_FOE *foe, M722_FLAG *ball)
{
    HuVecF rot = lbl_1_rodata_6C8;

    CharEffectShoeHitCreate(4, &ball->pos, &rot);
    fn_1_29464(foe->player, 2, 0x18);
    foe->stunEnd = 2.0 + lbl_1_bss_20;
    fn_1_AC90(&foe->shake, 5.0f, 0.0f, fn_1_F4(2));
    fn_1_8248(&foe->body.pos);
    fn_1_10EDC(1, 0x59D, &foe->body.pos);
}

float fn_1_D7DC(float cur, float target, float unused, float dt, float k, float c)
{
    return M722_Approach(cur, target, unused, dt, k, c);
}

/* Eases the speed toward the stick and moves the foe along its seat's side. */
void fn_1_D898(M722_FOE *foe)
{
    MtxPtr mtx = foe->seat.mtx;
    HuVecF side;
    float spd;

    side.x = mtx[0][0];
    side.y = mtx[1][0];
    side.z = mtx[2][0];
    spd = M722_Approach(foe->curSpeed, foe->speed, 0.0f, 0.016666668f, 1.5f, 0.001f);
    foe->curSpeed = spd;
    PSVECScale(&side, &side, spd * 8.333333333333332);
    PSVECAdd(&side, &foe->body.pos, &foe->body.pos);
}

/* Keeps the foe on the ring and turns its models to face the middle. */
void fn_1_DA80(M722_FOE *foe)
{
    float ang = atan2(foe->body.pos.x, foe->body.pos.z);
    float deg;

    foe->body.pos.x = lbl_1_bss_110 * sin(ang);
    foe->body.pos.z = lbl_1_bss_110 * cos(ang);
    deg = 57.29578f * ang;
    fn_1_24B84(foe->modelA, deg);
    fn_1_24B84(foe->modelB, deg);
    fn_1_24B84(foe->modelC, deg);
}

/* A foe won. */
void fn_1_DB3C(M722_FOE *foe)
{
    fn_1_16F54(&foe->player->chr, 0xB0001F, 10.0f, 0.0f, 0);
}

/* A foe lost. */
void fn_1_DB94(M722_FOE *foe)
{
    fn_1_16F54(&foe->player->chr, 0xAA0031, 10.0f, 0.0f, 0);
}

/* from m727DLL/game:fn_1_2914 */
M722_TREE *fn_1_DBEC(M722_TREE *tree, s16 del)
{
    if (tree) {
        if (M722_TreeRoot(tree)) {
            fn_1_DEDC(tree, M722_TreeRoot(tree));
        }
        if (del > 0) {
            fn_1_1379C(tree);
        }
    }
    return tree;
}

/* from m727DLL/game:fn_1_2990 */
M722_STATEPAIR *fn_1_DC68(M722_TREE *tree, s32 *key)
{
    M722_TREENODE *found = NULL;
    M722_TREENODE *parent = M722_TREE_END(tree);
    M722_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M722_STATEPAIR pair;

    while (node) {
        parent = node;
        if (M722_StateLess(&tree->comp, key, (s32 *)&node->key)) {
            node = node->left;
            left = TRUE;
        }
        else {
            found = parent;
            node = node->right;
            left = FALSE;
            leftmost = FALSE;
        }
    }
    if (found == NULL || M722_StateLess(&tree->comp, (s32 *)&found->key, key)) {
        pair.key = *key;
        return (M722_STATEPAIR *)&fn_1_E388(tree, parent, left, leftmost, &pair)->key;
    }
    return (M722_STATEPAIR *)&found->key;
}

/* from m727DLL/game:fn_1_2AF8 */
void fn_1_DDD0(M722_TREENODE **result, M722_TREE *tree, s32 *key)
{
    M722_TREENODE *node = tree->root;
    M722_TREENODE *lower = M722_TREE_END(tree);

    while (node) {
        if (!M722_StateLess(&tree->comp, (s32 *)&node->key, key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M722_TREE_END(tree) || M722_StateLess(&tree->comp, key, (s32 *)&lower->key)) {
        *result = M722_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

/* from m727DLL/game:fn_1_2C04 */
void fn_1_DEDC(M722_TREE *tree, M722_TREENODE *node)
{
    if (node->left) {
        fn_1_DEDC(tree, node->left);
    }
    if (node->right) {
        fn_1_DEDC(tree, node->right);
    }
    fn_1_E5D0(fn_1_E344(tree), &node->key);
    fn_1_E5A8(fn_1_E33C(tree), node, 1);
}

void *fn_1_E33C(M722_TREE *tree)
{
    return &tree->root;
}

void *fn_1_E344(M722_TREE *tree)
{
    return tree;
}

/* from m727DLL/game:fn_1_3070 */
M722_TREE *fn_1_E348(M722_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M722_TREE_END(tree);
    return tree;
}

/* from m727DLL/game:fn_1_30B0 */
M722_TREENODE *fn_1_E388(M722_TREE *tree, M722_TREENODE *parent, u8 left, u8 leftmost, M722_STATEPAIR *value)
{
    M722_TREENODE *node;
    M722_STATEPAIR *dst;

    if (tree->size > (u32)-1 - 1) {
        fprintf(M722_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1369C(0x38);
    if (node == NULL) {
        fprintf(M722_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    dst = (M722_STATEPAIR *)&node->key;
    if (dst) {
        *dst = *value;
    }
    node->right = NULL;
    node->left = NULL;
    node->parentColor = (u32)parent | (node->parentColor & 1);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    tree->size++;
    fn_1_4AD4(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

void fn_1_E538(void)
{
    lbl_1_bss_110 = 485.0f;
}

/* Owner of one heap block (the block is freed with it); unreferenced. */
void **fn_1_E554(void **owner, s16 del)
{
    if (owner) {
        fn_1_1379C(*owner);
        if (del > 0) {
            fn_1_1379C(owner);
        }
    }
    return owner;
}

void fn_1_E5A8(void *alloc, void *p, s32 num)
{
    fn_1_1379C(p);
}

void fn_1_E5D0(void *alloc, void *p)
{
}

void fn_1_E5D4(void *alloc, void *p)
{
}

void fn_1_E5D8(void *alloc, void *p)
{
}

M722_FOEAI *fn_1_E5DC(M722_FOEAI *ai, M722_FOE *foe)
{
    return M722_FoeAiInit(ai, foe);
}

M722_FOE *fn_1_E63C(M722_FOEAI *ai)
{
    return M722_FoeAiStep(ai);
}

/* A computer foe: make its AI the first time, then step it. */
void fn_1_E77C(M722_FOE *foe)
{
    M722_FOEAI *ai;
    M722_FOEAI *made;

    if (foe->ai == NULL) {
        made = fn_1_1369C(sizeof(M722_FOEAI));
        if (made) {
            made = M722_FoeAiInit(made, foe);
        }
        ai = made;
        if (foe->ai != ai) {
            fn_1_1379C(foe->ai);
            foe->ai = ai;
        }
    }
    else {
        M722_FoeAiStep(foe->ai);
    }
}

/* from m735DLL/game:fn_1_11F48 */
void fn_1_E944(s32 *order, s32 num)
{
    M722_GroupOrder(order, num);
}

/* from m735DLL/game:fn_1_11FFC */
void fn_1_E9F8(s32 *out)
{
    s32 order[4];
    s32 i;

    M722_GroupOrder(order, 4);
    for (i = 0; i < 2; i++) {
        out[i] = order[i];
    }
}

/* from m735DLL/game:fn_1_11FFC */
void fn_1_EAD4(s32 *out)
{
    s32 order[4];
    s32 i;

    M722_GroupOrder(order, 4);
    for (i = 0; i < 2; i++) {
        out[i] = order[i];
    }
}

/* from m735DLL/game:fn_1_11FFC */
void fn_1_EBB0(s32 *out)
{
    s32 order[4];
    s32 i;

    M722_GroupOrder(order, 4);
    for (i = 0; i < 2; i++) {
        out[i] = order[i];
    }
}

/* from m735DLL/game:fn_1_12290 */
void fn_1_EC8C(s32 *order)
{
    M722_GroupOrder(order, 8);
}

/* from m735DLL/game:fn_1_1234C */
void fn_1_ED48(s32 *first, s32 *last)
{
    s32 num;
    s32 *a;
    s32 *b;
    s32 *c;
    s32 *mid;
    s32 tmp;
    M722_PIVOT pred;

    for (;;) {
        num = last - first;
        if (num <= 1) {
            return;
        }
        if (num <= 20) {
            fn_1_F7B0(first, last);
            return;
        }
        if (!lbl_1_bss_11C) {
            lbl_1_bss_118 = -4;
            lbl_1_bss_11C = 1;
        }
        a = first + (num / 4 + lbl_1_bss_118 % 5);
        if (++lbl_1_bss_118 >= 5) {
            lbl_1_bss_118 = -4;
        }
        b = first + (num * 3 / 4 + lbl_1_bss_118 % 5);
        if (++lbl_1_bss_118 >= 5) {
            lbl_1_bss_118 = -4;
        }
        c = last - 1;
        fn_1_EFAC(a, b, c);
        pred.pivot = c;
        mid = fn_1_F09C(first, c, &pred);
        if (mid == first) {
            tmp = *mid;
            *mid = *c;
            *c = tmp;
            mid++;
            pred.pivot = first;
            first = fn_1_F3C8(mid, last, &pred);
            continue;
        }
        if (mid - first < last - mid) {
            fn_1_ED48(first, mid);
            first = mid;
        }
        else {
            fn_1_ED48(mid, last);
            last = mid;
        }
    }
}

/* from m735DLL/game:fn_1_125B0 */
void fn_1_EFAC(s32 *a, s32 *b, s32 *c)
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

/* from m735DLL/game:fn_1_126A0 */
s32 *fn_1_F09C(s32 *first, s32 *last, M722_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M722_LESS(*first, pred);
    last--;
    outLast = !M722_LESS(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M722_LESS(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M722_LESS(*first, pred)) {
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
        while (M722_LESS(*i, pred)) {
            i++;
        }
        while (!M722_LESS(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

/* from m735DLL/game:fn_1_129CC */
s32 *fn_1_F3C8(s32 *first, s32 *last, M722_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M722_NOTGREATER(*first, pred);
    last--;
    outLast = !M722_NOTGREATER(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M722_NOTGREATER(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M722_NOTGREATER(*first, pred)) {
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
        while (M722_NOTGREATER(*i, pred)) {
            i++;
        }
        while (!M722_NOTGREATER(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

/* from m735DLL/game:fn_1_12DB4 */
void fn_1_F7B0(s32 *first, s32 *last)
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

const s32 lbl_1_rodata_10[2] = { 2097152, 0 };
const s32 lbl_1_rodata_30[2] = { 6553623, 6553622 };
const s32 lbl_1_rodata_54[3] = { 0, 1, 2 };
const s32 lbl_1_rodata_90[11] = { 11534336, 11534359, 11534360, 11534337, 11534338, 11534350, 11534351, 11534353, 11534354, 11534342, 11534343 };
const s32 lbl_1_rodata_C4[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
const s32 lbl_1_rodata_144[3] = { 0, 0, 0 };
const s32 lbl_1_rodata_154[3] = { 0, 0, 0 };
const float lbl_1_rodata_160[2] = { 40.0f, 0.0f };
const s32 lbl_1_rodata_168[3] = { 0, 0, 0 };
const s32 lbl_1_rodata_17C[3] = { 0, 0, 0 };
const s32 lbl_1_rodata_188[3] = { 0, 0, 0 };
const float lbl_1_rodata_1F8[2] = { 0.0f, 0.0f };
const float lbl_1_rodata_248[2][3] = { { 0.01f, 0.0f, 0.0f }, { 0.0f, 0.01f, 0.0f } };
const GXVtxDescList lbl_1_rodata_260[3] = { { GX_VA_POS, GX_INDEX16 }, { GX_VA_TEX0, GX_INDEX16 }, { GX_VA_NULL, GX_NONE } };
const GXVtxAttrFmtList lbl_1_rodata_278[3] = { { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 }, { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 }, { GX_VA_NULL, GX_POS_XY, GX_U8, 0 } };
const s32 lbl_1_rodata_2C8[1] = { 4 };
const float lbl_1_rodata_318[2][3] = { { 0.5f, 0.0f, 0.0f }, { 0.0f, 0.5f, 0.0f } };
const GXVtxDescList lbl_1_rodata_378[4] = { { GX_VA_POS, GX_DIRECT }, { GX_VA_CLR0, GX_DIRECT }, { GX_VA_TEX0, GX_DIRECT }, { GX_VA_NULL, GX_NONE } };
const GXVtxAttrFmtList lbl_1_rodata_398[4] = { { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 }, { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0 }, { GX_VA_TEX0, GX_TEX_ST, GX_U8, 0 }, { GX_VA_NULL, GX_POS_XY, GX_U8, 0 } };
const GXVtxDescList lbl_1_rodata_424[3] = { { GX_VA_POS, GX_INDEX8 }, { GX_VA_CLR0, GX_INDEX8 }, { GX_VA_NULL, GX_NONE } };
const GXVtxAttrFmtList lbl_1_rodata_43C[3] = { { GX_VA_POS, GX_POS_XYZ, GX_S8, 6 }, { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA4, 0 }, { GX_VA_NULL, GX_POS_XY, GX_U8, 0 } };
const s8 lbl_1_rodata_480[40] = { 0, 0, 0, 0, 64, 0, 32, 55, 0, 55, 32, 0, 64, 0, 0, 55, -32, 0, 32, -55, 0, 0, -64, 0, -32, -55, 0, -55, -32, 0, -64, 0, 0, -55, 32, 0, -32, 55, 0, 0 };
const u16 lbl_1_rodata_4C0[2] = { 0x00F0, 0x9AF8 };
/* unreferenced data after it (a header table each file kept its own copy of) */
const s32 lbl_1_rodata_4C4[7] = { 0, 0, 0, 0, 0, 0, 0 };
const u8 lbl_1_rodata_4E0[32] = { 0xA0, 0x00, 0x0E, 0x00, 0x00, 0x01, 0x01, 0x02, 0x01, 0x03, 0x01, 0x04, 0x01, 0x05, 0x01, 0x06, 0x01, 0x07, 0x01, 0x08, 0x01, 0x09, 0x01, 0x0A, 0x01, 0x0B, 0x01, 0x0C, 0x01, 0x01, 0x01, 0x00 };
const HuVecF lbl_1_rodata_518 = { 0.0f, 0.0f, 0.0f };
const float lbl_1_rodata_558[2] = { 60.0f, 0.0f };
const s32 lbl_1_rodata_560[5] = { 6553626, 6553627, 6553628, 6553629, 6553630 };
const float lbl_1_rodata_624[3] = { 21.666666f, 2.142699f, 3.3702806e+12f };
const HuVecF lbl_1_rodata_630 = { 0.0f, 1.0f, 0.0f };
const u32 lbl_1_rodata_63C[4] = { 0xAA003A, 0xB00014, 0xB0001F, 0xAA0031 };
const s32 lbl_1_rodata_66C[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
const HuVecF lbl_1_rodata_6AC = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_6C8 = { 0.0f, 0.0f, 0.0f };
const float lbl_1_rodata_704[5] = { 10.0f, 2.142699f, 3.3702806e+12f, 176.0f, -0.0f };
const float lbl_1_rodata_718[2] = { 485.0f, 0.0f };
const float lbl_1_rodata_734[5] = { 2.0f, 1.75f, 0.0f, 2.125f, 0.0f };
char lbl_1_data_4[] = "out_feeld";
void *lbl_1_data_10[13] = { NULL, NULL, fn_1_117C, fn_1_121C, fn_1_1220, fn_1_1684, NULL, NULL, fn_1_1F4C, fn_1_1F44, fn_1_1328, NULL, NULL };
M722_PTMF lbl_1_data_44 = { 0, -1, fn_1_2A0C };
M722_PTMF lbl_1_data_50 = { 0, -1, fn_1_2984 };
M722_PTMF lbl_1_data_5C = { 0, -1, fn_1_2B20 };
M722_PTMF lbl_1_data_68 = { 0, -1, fn_1_2B28 };
M722_PTMF lbl_1_data_74 = { 0, -1, fn_1_2B24 };
M722_PTMF lbl_1_data_80 = { 0, -1, fn_1_2D80 };
M722_PTMF lbl_1_data_8C = { 0, -1, fn_1_2EBC };
M722_PTMF lbl_1_data_98 = { 0, -1, fn_1_2DD4 };
M722_PTMF lbl_1_data_A4 = { 0, -1, fn_1_30B0 };
M722_PTMF lbl_1_data_B0 = { 0, -1, fn_1_3100 };
M722_PTMF lbl_1_data_BC = { 0, -1, fn_1_30B4 };
M722_PTMF lbl_1_data_C8 = { 0, -1, fn_1_3370 };
char lbl_1_data_D4[] = "idle";
char lbl_1_data_D9[] = "walk";
char lbl_1_data_DE[] = "die";
char lbl_1_data_E2[] = "demo";
void *lbl_1_data_E8[4] = { NULL, NULL, fn_1_3FB8, fn_1_2430 };
char lbl_1_data_F8[] = "tree::insert length error\n";
char lbl_1_data_113[] = "Memory allocation failure";
void *lbl_1_data_13C[6] = { NULL, NULL, fn_1_1A3C, fn_1_63A4, NULL, NULL };
void *lbl_1_data_154[4] = { NULL, NULL, fn_1_751C, fn_1_7034 };
char lbl_1_data_164[] = "vector::insert length error\n";
char lbl_1_data_181[] = "Memory allocation failure";
void *lbl_1_data_1A4[9] = { NULL, NULL, fn_1_8128, fn_1_82F8, NULL, NULL, fn_1_8D30, fn_1_8D28, fn_1_8414 };
void *lbl_1_data_1C8[8] = { NULL, NULL, fn_1_8D94, NULL, NULL, NULL, fn_1_8D20, NULL };
char lbl_1_data_1E8[] = "Memory allocation failure";
void *lbl_1_data_20C[9] = { NULL, NULL, fn_1_9430, fn_1_97D4, NULL, NULL, fn_1_A2E8, fn_1_A2E0, fn_1_9AF8 };
char lbl_1_data_230[] = "Memory allocation failure";
void *lbl_1_data_250[4] = { NULL, NULL, fn_1_A58C, fn_1_A934 };
char lbl_1_data_260[] = "hook";
void *lbl_1_data_268[4] = { NULL, NULL, fn_1_B5F0, fn_1_B780 };
void *lbl_1_data_278[4] = { NULL, NULL, fn_1_1798, fn_1_AEB4 };
char lbl_1_data_288[] = "vector length error\n";
char lbl_1_data_29D[] = "Memory allocation failure";
M722_PTMF lbl_1_data_2BC = { 0, -1, fn_1_D1EC };
M722_PTMF lbl_1_data_2C8 = { 0, -1, fn_1_D1E8 };
M722_PTMF lbl_1_data_2D4 = { 0, -1, fn_1_D1F0 };
M722_PTMF lbl_1_data_2E0 = { 0, -1, fn_1_D200 };
M722_PTMF lbl_1_data_2EC = { 0, -1, fn_1_D1F4 };
M722_PTMF lbl_1_data_2F8 = { 0, -1, fn_1_D284 };
char lbl_1_data_304[] = "pc_position";
char lbl_1_data_310[] = "shoot_position";
char lbl_1_data_31F[] = "idle";
char lbl_1_data_324[] = "demo";
void *lbl_1_data_32C[4] = { NULL, NULL, fn_1_CCA0, fn_1_CD84 };
char lbl_1_data_33C[] = "tree::insert length error\n";
char lbl_1_data_357[] = "Memory allocation failure";
s32 lbl_1_bss_0;
s32 lbl_1_bss_4;
s32 lbl_1_bss_8;
s32 lbl_1_bss_10;
s32 lbl_1_bss_14;
s32 lbl_1_bss_18;
float lbl_1_bss_20;
u8 lbl_1_bss_24;
u8 lbl_1_bss_25;
s32 lbl_1_bss_28[4];
M722_FLOOR *lbl_1_bss_38;
M722_PLAYER *lbl_1_bss_3C[4];
M722_HERO *lbl_1_bss_4C;
M722_FOE *lbl_1_bss_50[3];
M722_WORLD *lbl_1_bss_5C;
s32 lbl_1_bss_60;
s8 lbl_1_bss_64;
struct M722_FXLAYER_s *lbl_1_bss_68;
M722_LAYER *lbl_1_bss_6C;
M722_TREE *lbl_1_bss_70;
float lbl_1_bss_80;
float lbl_1_bss_84;
float lbl_1_bss_88;
float lbl_1_bss_8C;
float lbl_1_bss_90;
float lbl_1_bss_94;
float lbl_1_bss_98;
float lbl_1_bss_9C;
u8 lbl_1_bss_A0;
float lbl_1_bss_A8;
Mtx lbl_1_bss_AC;
u8 lbl_1_bss_DC;
float lbl_1_bss_E0;
float lbl_1_bss_E4;
M722_FISH lbl_1_bss_E8;
float lbl_1_bss_110;
s32 lbl_1_bss_118;
s8 lbl_1_bss_11C;

/* The static initializers of the game file, in link order. */
__declspec(section ".ctors") static void (*const lbl_1_ctors[])(void) = { fn_1_60, fn_1_1EC8, fn_1_6CAC, fn_1_7C14, fn_1_8CEC, fn_1_A278, fn_1_C460, fn_1_E538 };
