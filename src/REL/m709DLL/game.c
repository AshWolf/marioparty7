#include "REL/m709DLL.h"
#include "REL/m709DLL_vec.h"
#include "game/mg/score.h"
#include "game/mic.h"

/* m709: an engine REL (see lib.c). The game code below is the minigame itself, a maze race for
 * four players. It was twelve C++ files, split at the .ctors static inits, kept here in one C file.
 * Every function was written from the original asm and checked against it for the same logic
 * (calls, constants and control flow); the code is -O0 and still links from the asm, so it is not
 * byte-matched. All of its data is defined below. */


void __construct_array(void *block, void *ctor, void *dtor, u32 size, u32 num);
void __destroy_arr(void *block, void *dtor, u32 size, u32 num);

static inline void *M709_VecData(M709_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M709_VecFree(M709_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_1E8D0(data);
}

static inline void M709_VecInit(M709_VECTOR *vec)
{
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
}

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M709_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M709_PTMF;

#define M709_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M709_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))
#define M709_SETSTATE(obj, lbl)      \
    {                                \
        M709_PTMF next = lbl;        \
        (obj)->state = next;         \
    }
/* Virtual deleting destructor of a listener (vtable at 0x8). */
#define M709_VDEL(obj, del) ((void *(*)(void *, s16))((M709_LISTENER *)(obj))->vtbl[2])((obj), (del))
/* An absolute value written as a macro: its argument is evaluated again for the result. */
#define M709_ABS(x) ((x) < 0 ? -(x) : (x))

/* A handler that calls a member function on an object (registered with an event dispatcher). */
typedef struct M709_PTMFHANDLER_s {
    void **vtbl; /* 0x00 */
    M709_PTMF ptmf; /* 0x04 */
    void *obj; /* 0x10 */
} M709_PTMFHANDLER;

typedef struct M709_BOUND_s {
    M709_PTMF ptmf;
    void *obj;
} M709_BOUND;

/* ---- game types ---- */


/* ---- game types (from m701, fixed to m709) ---- */
/* ---- The game (game.c) ---- */

/* The stage: a vector at 0 and the four stage models at 0xC (lbl_1_bss_3C). */
/* A doubly linked list of nodes (the list keeps its count and a sentinel node). */
typedef struct M709_DLNODE_s {
    struct M709_DLNODE_s *prev; /* 0x00 */
    struct M709_DLNODE_s *next; /* 0x04 */
} M709_DLNODE;

typedef struct M709_DLIST_s {
    u32 size; /* 0x00 */
    M709_DLNODE head; /* 0x04 */
} M709_DLIST;

/* door.cpp: one door of a lane. */
typedef struct M709_DOOR_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
    s32 kind; /* 0x10: 1 on a cell, 2 between cells */
    s32 cell; /* 0x14 */
    u8 open; /* 0x18 */
} M709_DOOR;

/* One node of a lane's maze. */
typedef struct M709_NODE_s {
    s32 id; /* 0x00 */
    s32 wayA; /* 0x04: the link a door opens in one layout (-1: none) */
    s32 wayB; /* 0x08: the link it opens in the other */
    HuVecF pos; /* 0x0C */
    struct {
        struct M709_NODE_s *to;
        s32 side;
    } link[4]; /* 0x18 */
} M709_NODE;

/* A player's place in the maze. */
typedef struct M709_INFO_s {
    HuVecF pos; /* 0x00 */
    HuVecF mark; /* 0x0C: the last node point reached */
    struct M709_NODE_s *node; /* 0x18: the node being walked to */
    struct M709_NODE_s *prev; /* 0x1C: the node walked from */
    s32 nodeNo; /* 0x20 */
    s32 prevNo; /* 0x24 */
    s32 dir; /* 0x28: the link taken */
    s32 playerNo; /* 0x2C */
    s32 unk30; /* 0x30 */
    s32 unk34; /* 0x34 */
    u8 won; /* 0x38 */
    u8 atGoal; /* 0x39 */
    u8 pad3A[2];
} M709_INFO;

/* world.cpp: the four lanes of the door maze. */
typedef struct M709_WORLD_s {
    M709_LISTENER listener; /* 0x0000 */
    M709_VECTOR players; /* 0x0010 */
    M709_INFO info[4]; /* 0x001C */
    s32 winner; /* 0x010C: the last lane to finish (99: none) */
    s32 winCount; /* 0x0110 */
    s32 frame; /* 0x0114 */
    u8 done; /* 0x0118 */
    M709_NODE nodes[4][45]; /* 0x011C */
    M709_NODE nodes2[4][45]; /* 0x287C */
    M709_DOOR doors[4][12]; /* 0x4FDC */
    u8 flags[4][16]; /* 0x551C */
    u8 used[4][8]; /* 0x555C */
    s32 kinds[4][45]; /* 0x557C */
    M709_PTMF state; /* 0x584C */
} M709_WORLD;

/* The stage lists: two vectors (lbl_1_bss_3C). */
typedef struct M709_STAGE_s {
    M709_VECTOR a; /* 0x00 */
    M709_VECTOR models; /* 0x0C */
} M709_STAGE;

/* scene.cpp: the event queue, the object manager and the stage lists. */
typedef struct M709_SCENE_s {
    u8 events[4]; /* 0x00 */
    M709_GOBJMAN man; /* 0x04 */
    M709_STAGE stage; /* 0x34 */
} M709_SCENE;

/* The minigame object: the core, the script thread and an event receiver. */
typedef struct M709_GAME_s {
    M709_MGCORE core; /* 0x000 */
    M709_THREAD thread; /* 0x030 */
    M709_EVRECV recv; /* 0x368 */
    u8 unk36C; /* 0x36C */
    M709_SCENE *scene; /* 0x370 */
    u8 pad374[4];
} M709_GAME;

/* player.cpp: a game player (fields filled in as the player code is written). */
typedef struct M709_GPLAYER_s {
    M709_LISTENER listener; /* 0x00 */
    M709_EVRECV recv; /* 0x10 */
    s16 model; /* 0x14 */
    s16 charNo; /* 0x16 */
    u32 colMask; /* 0x18 */
    s32 playerNo; /* 0x1C */
    s32 grpNo; /* 0x20 */
    s32 unk24; /* 0x24 */
    s32 unk28; /* 0x28 */
    s32 unk2C; /* 0x2C */
    s32 unk30; /* 0x30 */
    s32 unk34; /* 0x34 */
    float rotY; /* 0x38 */
    u8 unk3C; /* 0x3C */
    HuVecF pos; /* 0x40 */
    HuVecF vel; /* 0x4C */
    u8 pad58[0xC]; /* 0x58 */
    MGPLAYER *actor; /* 0x64 */
    void **ctrl; /* 0x68 */
    s32 motNo; /* 0x6C */
    M709_VECTOR mots; /* 0x70 */
    M709_MODEL *item; /* 0x7C */
    s32 wait; /* 0x80 */
    s32 unk84; /* 0x84 */
    u8 unk88; /* 0x88 */
    u8 unk89; /* 0x89 */
    char *hook; /* 0x8C */
    s32 unk90; /* 0x90 */
    s32 phase; /* 0x94 */
    s32 unk98; /* 0x98 */
    s32 unk9C; /* 0x9C */
    s32 unkA0; /* 0xA0 */
    s32 unkA4; /* 0xA4 */
    s32 unkA8; /* 0xA8 */
    float unkAC; /* 0xAC */
    M709_PTMF state; /* 0xB0 */
} M709_GPLAYER;

/* The stick and buttons a controller reads each frame. */
typedef struct M709_INPUT_s {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float mag; /* 0x08 */
    u32 btn; /* 0x0C */
    u32 btnHeld; /* 0x10 */
} M709_INPUT;

/* ctrl.cpp: a controller drives one player, from a pad or by the computer. */
typedef struct M709_CTRL_s {
    void **vtbl; /* 0x00 */
    M709_INPUT in; /* 0x04 */
    u32 unk18; /* 0x18 */
    MGPLAYER *actor; /* 0x1C */
    M709_GPLAYER *player; /* 0x20 */
    M709_COMPAD pad; /* 0x24 */
} M709_CTRL;

typedef struct M709_PADCTRL_s {
    M709_CTRL base; /* 0x00 */
    s32 padNo; /* 0x48 */
} M709_PADCTRL;

/* The computer controller walks its player through the lane's maze, node to node. */
typedef struct M709_COMCTRL_s {
    M709_CTRL base; /* 0x00 */
    M709_EVRECV recv; /* 0x48 */
    HuVecF move; /* 0x4C */
    s32 padNo; /* 0x58 */
    s32 lane; /* 0x5C */
    s32 unk60; /* 0x60 */
    s32 unk64; /* 0x64 */
    s32 count; /* 0x68: frames at the current node */
    s32 chance; /* 0x6C: percent chance to take the known way */
    s32 phase; /* 0x70 */
    s32 level; /* 0x74: computer level */
    float range; /* 0x78 */
    s32 unk7C; /* 0x7C */
    float wait; /* 0x80 */
    M709_DLIST list; /* 0x84 */
    HuVecF target; /* 0x90 */
    u8 pad9C[0xC]; /* 0x9C */
    s32 unkA8[5]; /* 0xA8 */
    M709_PTMF state; /* 0xBC */
} M709_COMCTRL;

/* part.cpp: the base of the particle effects (a listener that owns a particle model). */
typedef struct M709_PART_s {
    M709_LISTENER listener; /* 0x00 */
    s16 model; /* 0x10 */
    u8 pad12[6]; /* 0x12 */
    HU3D_PARTICLE *part; /* 0x18 */
    HuVecF unk1C; /* 0x1C */
    u8 done; /* 0x28 */
    u8 pad29[3]; /* 0x29 */
    float time; /* 0x2C */
    s32 frame; /* 0x30 */
    s32 unk34; /* 0x34 */
} M709_PART;

/* A particle effect: the base part, a count of spent particles and its state. */
typedef struct M709_EFFECT_s {
    M709_PART base; /* 0x00 */
    s32 max; /* 0x38 */
    u8 pad3C[0x14]; /* 0x3C */
    float scale; /* 0x50 */
    float spread; /* 0x54 */
    u8 pad58[8]; /* 0x58 */
    s32 fade; /* 0x60 */
    u8 pad64[4]; /* 0x64 */
    M709_PTMF state; /* 0x68 */
} M709_EFFECT;

/* Effect E: a ring of sparkles that spins out from a point. */
typedef struct M709_SPARKLE_s {
    M709_EFFECT base; /* 0x00 */
    float time; /* 0x74 */
    float life; /* 0x78 */
    s32 unk7C; /* 0x7C */
    s32 left; /* 0x80 */
    s32 color; /* 0x84 */
    u8 done; /* 0x88 */
} M709_SPARKLE;

/* The six doors of one lane: their models, positions and whether each is open. */
typedef struct M709_DOORSET_s {
    M709_MODEL *model[6]; /* 0x00 */
    HuVecF pos[6]; /* 0x18 */
    u8 open[6]; /* 0x60 */
    u8 pad66[2]; /* 0x66 */
} M709_DOORSET;

/* maze.cpp: the maze's models (lbl_1_bss_38; models are held by auto_ptr, so copying one moves it). */
typedef struct M709_MAZE_s {
    M709_LISTENER listener; /* 0x000 */
    M709_EVRECV recv; /* 0x010 */
    M709_MODEL *lane[4]; /* 0x014 */
    M709_MODEL *unk24[4]; /* 0x024 */
    M709_MODEL *unk34[4]; /* 0x034 */
    M709_MODEL *unk44[4]; /* 0x044 */
    M709_MODEL *unk54[4]; /* 0x054 */
    M709_MODEL *unk64[3][4]; /* 0x064 */
    HSF_OBJECT *parts[4][16]; /* 0x094: the named parts of each lane's door-kit model */
    HSF_OBJECT *lids[4][2]; /* 0x194 */
    s32 timer[4]; /* 0x1B4 */
    s32 unk1C4; /* 0x1C4 */
    s32 partRot[4][16]; /* 0x1C8 */
    u8 partFlag[4][16]; /* 0x2C8 */
    u8 doorFlag[4]; /* 0x308 */
    u8 unk30C[4]; /* 0x30C */
    M709_DOORSET doors[4]; /* 0x310 */
    s16 partModel; /* 0x4B0 */
    u8 pad4B2[2]; /* 0x4B2 */
    ANIMDATA *partAnim; /* 0x4B4 */
    HU3D_PARTICLE *part; /* 0x4B8 */
    float partTime; /* 0x4BC */
    s32 phase; /* 0x4C0 */
    M709_PTMF state; /* 0x4C4 */
    M709_MODEL *stage; /* 0x4D0 */
    M709_MODEL *unk4D4; /* 0x4D4 */
    M709_MODEL *unk4D8; /* 0x4D8 */
    M709_MODEL *unk4DC; /* 0x4DC */
    M709_MODEL *unk4E0; /* 0x4E0 */
} M709_MAZE;

/* lights.cpp: a spot light over each player, the shadows and the maze's local light
   (lbl_1_bss_10); the shadows flash when a door slams. */
typedef struct M709_LIGHTS_s {
    M709_LISTENER listener; /* 0x00 */
    M709_EVRECV recv; /* 0x10 */
    M709_PTMF state; /* 0x14 */
    s16 light[4]; /* 0x20 */
    s16 llight28; /* 0x28 */
    s16 llight; /* 0x2A */
    HuVecF pos[4]; /* 0x2C */
    HuVecF dir[4]; /* 0x5C */
    u8 pad8C[0xC]; /* 0x8C */
    GXColor color[4]; /* 0x98 */
    s32 phase; /* 0xA8 */
    float shadow; /* 0xAC: shadow strength */
    s32 wait; /* 0xB0 */
} M709_LIGHTS;

/* A table of sixteen names, copied whole into a local. */
typedef struct M709_NAMES16_s {
    char *name[16];
} M709_NAMES16;

/* A listener that draws through a hook model. */
typedef struct M709_HOOKBASE_s {
    M709_LISTENER listener; /* 0x00 */
    M709_HOOKOBJ hook; /* 0x10 */
} M709_HOOKBASE;

/* The glows over the goal doors, drawn by hand (twelve slots, the last six used). */
typedef struct M709_GOALGLOW_s {
    M709_HOOKBASE base; /* 0x000 */
    HuVecF pos[12]; /* 0x018 */
    GXColor color[12]; /* 0x0A8 */
    float scale[12]; /* 0x0D8 */
    float time; /* 0x108 */
    u8 pad10C[0x24]; /* 0x10C */
    ANIMDATA *anim; /* 0x130 */
} M709_GOALGLOW;

/* The camera object: one camera per player's quarter of the screen. */
typedef struct M709_CAMOBJ_s {
    M709_LISTENER listener; /* 0x00 */
    M709_EVRECV recv; /* 0x10 */
    M709_DEBUGCAM dbg; /* 0x14 */
    M709_CAMERA cams[4]; /* 0x3C */
    s32 unkCC; /* 0xCC */
    s32 motModel; /* 0xD0 */
    s32 unkD4; /* 0xD4 */
    M709_PTMF state; /* 0xD8 */
} M709_CAMOBJ;

/* The game timer: counts down once the countdown is over. */
typedef struct M709_TIMEROBJ_s {
    M709_EVRECV recv; /* 0x00 */
    M709_LISTENER listener; /* 0x04 */
    MGTIMER *timer; /* 0x14 */
    u8 started; /* 0x18 */
    u8 stopped; /* 0x19 */
    float time; /* 0x1C */
    M709_PTMF state; /* 0x20 */
} M709_TIMEROBJ;

/* A pit under a door between cells: opens, drops the player and closes again. */
typedef struct M709_PIT_s {
    M709_MOTMODEL mm; /* 0x00 */
    s32 lane; /* 0x10 */
    u32 motion; /* 0x14 */
    u8 unk18; /* 0x18 */
    float scale; /* 0x1C */
    float time; /* 0x20 */
    HuVecF pos; /* 0x24 */
    HuVecF unk30; /* 0x30 */
    M709_PTMF state; /* 0x3C */
} M709_PIT;

/* The four lanes' pits. */
typedef struct M709_PITS_s {
    M709_LISTENER listener; /* 0x00 */
    M709_PIT *pit[4]; /* 0x10 */
} M709_PITS;
/* types gathered from the twins' source games */
typedef struct M709_TIMEROBJ_s M709_TIMEROBJ; /* m784DLL */
extern const s32 lbl_1_rodata_23C[][2];
extern const s32 lbl_1_rodata_25C[];
extern const HuVecF lbl_1_rodata_298;
extern const s32 lbl_1_rodata_340[];
extern const GXColor lbl_1_rodata_5AC;
extern const GXColor lbl_1_rodata_604[];
extern const GXColor lbl_1_rodata_62C[];
extern const GXColor lbl_1_rodata_640[];
extern const GXColor lbl_1_rodata_660[][2];
extern const s32 lbl_1_rodata_730[];
extern const u32 lbl_1_rodata_A18[];
extern const float lbl_1_rodata_D2C[];
extern const HuVecF lbl_1_rodata_D40[];
extern const s32 lbl_1_rodata_F8C[];
extern const s32 lbl_1_rodata_FBC[];
extern const s32 lbl_1_rodata_FEC[];
extern const s32 lbl_1_rodata_101C[];
extern const s32 lbl_1_rodata_104C[];
extern const float lbl_1_rodata_11A0[];
extern const u32 lbl_1_rodata_11A8[];
extern const HuVecF lbl_1_rodata_1404;
extern const HuVecF lbl_1_rodata_1410;
extern const HuVecF lbl_1_rodata_141C;
extern const HuVecF lbl_1_rodata_1428;
extern const GXColor lbl_1_rodata_1434;
extern const GXColor lbl_1_rodata_1438;
extern const HuVecF lbl_1_rodata_146C;
extern const s16 lbl_1_rodata_1480[][3];
extern const HuVecF lbl_1_rodata_14AC;
extern const s32 lbl_1_rodata_1520[];
extern const u32 lbl_1_rodata_1538[];
extern const HuVecF lbl_1_rodata_17B4[];
extern const HuVecF lbl_1_rodata_1844;
extern const s16 lbl_1_rodata_1850[];
extern const GXColor lbl_1_rodata_1888;
extern const HuVecF lbl_1_rodata_188C;
extern const M709_NAMES16 lbl_1_rodata_18D8;
extern const HuVecF lbl_1_rodata_1918;
extern const HuVecF lbl_1_rodata_1924;
extern const HuVecF lbl_1_rodata_1930;
extern const HuVecF lbl_1_rodata_195C;
extern const GXColor lbl_1_rodata_196C;
extern const float lbl_1_rodata_1984[];
extern const float lbl_1_rodata_19F0[];
extern const s32 lbl_1_rodata_19F8[];
extern const s32 lbl_1_rodata_1C64[];
extern const HuVecF lbl_1_rodata_1C74[];
extern const s32 lbl_1_rodata_1CB0[][4];
extern const HuVecF lbl_1_rodata_1D5C;
extern const HuVecF lbl_1_rodata_1D68;
extern const HuVecF lbl_1_rodata_1DA4;
extern const HuVecF lbl_1_rodata_1DB0;
extern const HuVecF lbl_1_rodata_1DC4;
extern const HuVecF lbl_1_rodata_1DD0;
extern const HuVecF lbl_1_rodata_1DDC;
extern const HuVecF lbl_1_rodata_1E14;
extern const HuVecF lbl_1_rodata_1E20;
extern const HuVecF lbl_1_rodata_1E40;
extern const HuVecF lbl_1_rodata_1E90;
extern const HuVecF lbl_1_rodata_1EA4;
extern const float lbl_1_rodata_1EB8[];
extern const float lbl_1_rodata_1F30[];
extern const s32 lbl_1_rodata_1F40[];
extern const s32 lbl_1_rodata_219C[];
extern const HuVecF lbl_1_rodata_21C8;
extern const HuVecF lbl_1_rodata_21D4;
extern const HuVecF lbl_1_rodata_21E0;
extern const float lbl_1_rodata_2270[];
extern const float lbl_1_rodata_2550[];
extern const s32 lbl_1_rodata_2558[];
extern const s32 lbl_1_rodata_27B4[];
extern const u32 lbl_1_rodata_27D4[];
extern const float lbl_1_rodata_2850[];
extern const float lbl_1_rodata_28D0[];
extern HuVecF lbl_1_data_0[];
extern HuVecF lbl_1_data_30[];
extern HuVecF lbl_1_data_90[];
extern float lbl_1_data_15C[];
extern float lbl_1_data_16C[];
extern M709_PTMF lbl_1_data_17C;
extern char lbl_1_data_188[];
extern M709_PTMF lbl_1_data_1A8;
extern M709_PTMF lbl_1_data_1B4;
extern M709_PTMF lbl_1_data_1C0;
extern M709_PTMF lbl_1_data_1CC;
extern M709_PTMF lbl_1_data_1D8;
extern M709_PTMF lbl_1_data_1E4;
extern M709_PTMF lbl_1_data_1F0;
extern M709_PTMF lbl_1_data_1FC;
extern void *lbl_1_data_230[];
extern void *lbl_1_data_258[];
extern void *lbl_1_data_26C[];
extern HuVecF lbl_1_data_280[];
extern HuVecF lbl_1_data_2B0[];
extern HuVecF lbl_1_data_310[];
extern M709_PTMF lbl_1_data_3DC;
extern float lbl_1_data_3E8[];
extern M709_PTMF lbl_1_data_3F4;
extern M709_PTMF lbl_1_data_400;
extern M709_PTMF lbl_1_data_40C;
extern M709_PTMF lbl_1_data_418;
extern void *lbl_1_data_424[];
extern void *lbl_1_data_43C[];
extern void *lbl_1_data_454[];
extern void *lbl_1_data_46C[];
extern void *lbl_1_data_484[];
extern void *lbl_1_data_49C[];
extern char lbl_1_data_4B8[];
extern char lbl_1_data_4D5[];
extern HuVecF lbl_1_data_4F0[];
extern HuVecF lbl_1_data_520[];
extern float lbl_1_data_580[];
extern HuVecF lbl_1_data_650[];
extern HuVecF lbl_1_data_680[];
extern HuVecF lbl_1_data_6E0[];
extern void *lbl_1_data_7AC[];
extern HuVecF lbl_1_data_7F0[];
extern HuVecF lbl_1_data_820[];
extern HuVecF lbl_1_data_880[];
extern M709_PTMF lbl_1_data_94C;
extern void *lbl_1_data_988[];
extern char lbl_1_data_998[];
extern HuVecF lbl_1_data_9F0[];
extern HuVecF lbl_1_data_A20[];
extern HuVecF lbl_1_data_A80[];
extern M709_PTMF lbl_1_data_B4C;
extern void *lbl_1_data_B58[];
extern HuVecF lbl_1_data_B80[];
extern HuVecF lbl_1_data_BB0[];
extern HuVecF lbl_1_data_C10[];
extern M709_PTMF lbl_1_data_CDC;
extern M709_PTMF lbl_1_data_CE8;
extern char lbl_1_data_CF4[];
extern char lbl_1_data_CFC[];
extern char lbl_1_data_D04[];
extern char lbl_1_data_D0C[];
extern char lbl_1_data_D14[];
extern char lbl_1_data_D1C[];
extern char lbl_1_data_D24[];
extern char lbl_1_data_D2C[];
extern char lbl_1_data_D34[];
extern char lbl_1_data_D3C[];
extern char lbl_1_data_D44[];
extern char lbl_1_data_D4C[];
extern char lbl_1_data_D54[];
extern char lbl_1_data_D5C[];
extern char lbl_1_data_D64[];
extern char lbl_1_data_D6C[];
extern M709_PTMF lbl_1_data_D74;
extern char lbl_1_data_D80[];
extern char lbl_1_data_D8C[];
extern M709_PTMF lbl_1_data_D98;
extern M709_PTMF lbl_1_data_DA4;
extern M709_PTMF lbl_1_data_DB0;
extern M709_PTMF lbl_1_data_DBC;
extern M709_PTMF lbl_1_data_DC8;
extern void *lbl_1_data_DF8[];
extern void *lbl_1_data_E1C[];
extern void *lbl_1_data_E3C[];
extern HuVecF lbl_1_data_E60[];
extern HuVecF lbl_1_data_E90[];
extern float lbl_1_data_EF0[];
extern HuVecF lbl_1_data_FF4[];
extern HuVecF lbl_1_data_1000[];
extern M709_PTMF lbl_1_data_100C;
extern M709_PTMF lbl_1_data_1018;
extern M709_PTMF lbl_1_data_1024;
extern M709_PTMF lbl_1_data_1030;
extern M709_PTMF lbl_1_data_103C;
extern M709_PTMF lbl_1_data_1048;
extern M709_PTMF lbl_1_data_1054;
extern M709_PTMF lbl_1_data_1060;
extern M709_PTMF lbl_1_data_106C;
extern M709_PTMF lbl_1_data_1078;
extern M709_PTMF lbl_1_data_1084;
extern M709_PTMF lbl_1_data_1090;
extern M709_PTMF lbl_1_data_109C;
extern M709_PTMF lbl_1_data_10A8;
extern void *lbl_1_data_10DC[];
extern char lbl_1_data_1100[];
extern char lbl_1_data_111E[];
extern char lbl_1_data_113B[];
extern HuVecF lbl_1_data_1158[];
extern HuVecF lbl_1_data_1188[];
extern HuVecF lbl_1_data_11E8[];
extern M709_PTMF lbl_1_data_12B4;
extern M709_PTMF lbl_1_data_12C0;
extern M709_PTMF lbl_1_data_12CC;
extern M709_PTMF lbl_1_data_12D8;
extern M709_PTMF lbl_1_data_12E4;
extern void *lbl_1_data_12F0[];
extern HuVecF lbl_1_data_1318[];
extern HuVecF lbl_1_data_1348[];
extern HuVecF lbl_1_data_13A8[];
extern M709_PTMF lbl_1_data_1474;
extern M709_PTMF lbl_1_data_1480;
extern M709_PTMF lbl_1_data_148C;
extern M709_PTMF lbl_1_data_1498;
extern void *lbl_1_data_14A4[];
extern HuVecF lbl_1_data_14C8[];
extern HuVecF lbl_1_data_14F8[];
extern HuVecF lbl_1_data_1558[];
extern M709_PTMF lbl_1_data_1624;
extern M709_PTMF lbl_1_data_1630;
extern M709_PTMF lbl_1_data_163C;
extern M709_PTMF lbl_1_data_1648;
extern M709_PTMF lbl_1_data_1654;
extern M709_PTMF lbl_1_data_1660;
extern M709_PTMF lbl_1_data_166C;
extern M709_PTMF lbl_1_data_1678;
extern M709_PTMF lbl_1_data_1684;
extern M709_PTMF lbl_1_data_1690;
extern M709_PTMF lbl_1_data_169C;
extern void *lbl_1_data_16A8[];
extern s32 lbl_1_bss_0;
extern float lbl_1_bss_4;
extern M709_WORLD *lbl_1_bss_8;
extern M709_LIGHTS *lbl_1_bss_10;
extern s32 lbl_1_bss_18;
extern float lbl_1_bss_1C;
extern M709_VECTOR *lbl_1_bss_20;
extern s32 lbl_1_bss_28;
extern float lbl_1_bss_2C;
extern M709_PITS *lbl_1_bss_30;
extern M709_TIMEROBJ *lbl_1_bss_34;
extern M709_MAZE *lbl_1_bss_38;
extern M709_STAGE *lbl_1_bss_3C;
extern s32 lbl_1_bss_40;
extern s32 lbl_1_bss_44;
extern s32 lbl_1_bss_48;
extern s32 lbl_1_bss_4C;
extern float lbl_1_bss_50;
extern s32 lbl_1_bss_58;
extern float lbl_1_bss_5C;
extern s32 lbl_1_bss_60;
extern float lbl_1_bss_64;
extern s32 lbl_1_bss_68;
extern s32 lbl_1_bss_6C;
extern s32 lbl_1_bss_70;
extern s32 lbl_1_bss_78;
extern float lbl_1_bss_7C;
extern s32 lbl_1_bss_80;
extern float lbl_1_bss_84;
extern s32 lbl_1_bss_88;
extern s32 lbl_1_bss_8C;
extern s32 lbl_1_bss_90;
extern s32 lbl_1_bss_94;
extern s32 lbl_1_bss_98;
extern s32 lbl_1_bss_A0;
extern float lbl_1_bss_A4;
extern s32 lbl_1_bss_A8;
extern float lbl_1_bss_AC;
extern s32 lbl_1_bss_B0;
extern float lbl_1_bss_B4;
extern const M709_PTMF lbl_1_rodata_29A0;
void fn_1_0(M709_CTRL *ctrl);
M709_PADCTRL *fn_1_70(M709_PADCTRL *ctrl, M709_GPLAYER *player);
void fn_1_10C(M709_PADCTRL *ctrl, M709_INPUT *input);
M709_COMCTRL *fn_1_370(M709_COMCTRL *ctrl, M709_GPLAYER *player, s32 lane, s32 level);
M709_DLIST *fn_1_5CC(M709_DLIST *list, s16 del);
M709_DLIST *fn_1_664(M709_DLIST *list, s16 del);
void fn_1_6F4(M709_COMCTRL *ctrl, M709_INPUT *in);
void fn_1_764(M709_COMCTRL *ctrl);
void fn_1_790(M709_COMCTRL *ctrl);
void fn_1_840(M709_COMCTRL *ctrl);
void fn_1_844(M709_COMCTRL *ctrl);
void fn_1_8F4(M709_COMCTRL *ctrl);
void fn_1_D10(M709_COMCTRL *ctrl);
void fn_1_FF8(M709_COMCTRL *ctrl);
void fn_1_FFC(M709_COMCTRL *ctrl);
void fn_1_116C(M709_COMCTRL *ctrl, M709_EVMSG *msg);
s32 fn_1_11F8(M709_COMCTRL *ctrl, s32 nodeNo);
void fn_1_12C8(M709_COMCTRL *ctrl);
void fn_1_13B4(M709_COMCTRL *ctrl);
M709_COMCTRL *fn_1_1458(M709_COMCTRL *ctrl, s16 del);
M709_CTRL *fn_1_154C(M709_CTRL *ctrl, s16 del);
void fn_1_15B0(M709_CTRL *ctrl);
M709_PADCTRL *fn_1_15B4(M709_PADCTRL *ctrl, s16 del);
M709_DLIST *fn_1_162C(M709_DLIST *list, s16 del);
M709_DLNODE **fn_1_16B4(M709_DLNODE **result, M709_DLIST *list, M709_DLNODE **first, M709_DLNODE **last);
M709_DLIST *fn_1_1790(M709_DLIST *list);
void fn_1_17C4(void);
s32 fn_1_20B4(s32 frames);
s32 fn_1_2100(s32 min);
s32 fn_1_212C(s32 sec);
double fn_1_2134(double sec);
M709_PART *fn_1_2158(M709_PART *obj, ANIMDATA *anim, HuVecF *pos, s16 max);
M709_PART *fn_1_225C(M709_PART *obj, s16 del);
void fn_1_22D4(M709_EFFECT *obj);
void fn_1_22D8(M709_EFFECT *obj);
M709_EFFECT *fn_1_22DC(M709_EFFECT *obj, ANIMDATA *anim, HuVecF *pos, s16 max, float scale, float spread, s32 fade);
M709_EFFECT *fn_1_257C(M709_EFFECT *obj, s16 del);
void fn_1_2608(M709_EFFECT *obj, HU3D_PARTICLE_DATA *data);
void fn_1_2B44(M709_EFFECT *obj);
void fn_1_2BCC(HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx);
void fn_1_2C28(M709_EFFECT *obj, HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx);
M709_EFFECT *fn_1_2D4C(M709_EFFECT *obj, ANIMDATA *anim, HuVecF *pos, s16 max, float scale, float spread);
M709_EFFECT *fn_1_2FE0(M709_EFFECT *obj, s16 del);
void fn_1_306C(M709_EFFECT *obj, HU3D_PARTICLE_DATA *data);
void fn_1_35E4(M709_EFFECT *obj);
void fn_1_3674(HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx);
void fn_1_36D0(M709_EFFECT *obj, HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx);
M709_EFFECT *fn_1_37CC(M709_EFFECT *obj, ANIMDATA *anim, HuVecF *pos, s16 max, float scale, float spread, s32 fade);
M709_EFFECT *fn_1_3A6C(M709_EFFECT *obj, s16 del);
void fn_1_3AF8(M709_EFFECT *obj, HU3D_PARTICLE_DATA *data);
void fn_1_40BC(M709_EFFECT *obj);
void fn_1_4144(HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx);
void fn_1_41A0(M709_EFFECT *obj, HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx);
M709_EFFECT *fn_1_4290(M709_EFFECT *obj, ANIMDATA *anim, HuVecF *pos, s16 max, float scale);
M709_EFFECT *fn_1_4508(M709_EFFECT *obj, s16 del);
void fn_1_4594(M709_EFFECT *obj, HU3D_PARTICLE_DATA *data);
void fn_1_473C(M709_EFFECT *obj);
void fn_1_47C4(HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx);
void fn_1_4820(M709_EFFECT *obj, HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx);
M709_SPARKLE *fn_1_4958(M709_SPARKLE *obj, ANIMDATA *anim, HuVecF *pos, s16 max, s32 layer, s32 unk7C, float life, s32 color);
void fn_1_4C58(M709_SPARKLE *obj, HU3D_PARTICLE_DATA *data, s16 model, u8 n, s32 color);
M709_SPARKLE *fn_1_4FCC(M709_SPARKLE *obj, s16 del);
void fn_1_5058(M709_SPARKLE *obj);
void fn_1_5128(HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx);
void fn_1_5184(M709_SPARKLE *obj, HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx);
void fn_1_5230(M709_SPARKLE *obj, HU3D_PARTICLE_DATA *data);
void fn_1_53B4(M709_SPARKLE *obj, HU3D_PARTICLE_DATA *data);
void fn_1_55F4(M709_PART *obj);
void fn_1_55F8(M709_PART *obj);
void fn_1_55FC(M709_PART *obj);
void fn_1_5600(void);
ANIMDATA *fn_1_5E70(u32 dataNum);
M709_VECTOR *fn_1_5EBC(M709_VECTOR *cache);
M709_VECTOR *fn_1_5F98(M709_VECTOR *vec, s16 del);
M709_VECTOR *fn_1_602C(M709_VECTOR *vec, s16 del);
M709_VECTOR *fn_1_60B8(M709_VECTOR *cache, s16 del);
void fn_1_616C(M709_VECTOR *cache, HuVecF *pos, s16 max, float scale, float spread, s32 fade);
void fn_1_6208(M709_VECTOR *cache, HuVecF *pos, s16 max, float scale, float spread);
void fn_1_62A0(M709_VECTOR *cache, HuVecF *pos, s16 max, float scale, float spread, s32 fade);
void fn_1_633C(M709_VECTOR *cache, HuVecF *pos, s16 max, float scale);
void fn_1_63CC(M709_VECTOR *cache, HuVecF *pos, s16 max, s32 layer, s32 unk7C, float life, s32 color);
M709_VECTOR *fn_1_6474(M709_VECTOR *vec, s16 del);
void fn_1_64F8(M709_VECTOR *vec, u32 *pos, s32 num, u32 *value);
M709_VECTOR *fn_1_68B0(M709_VECTOR *vec, s16 del);
ANIMDATA *fn_1_690C(u32 dataNum);
M709_STAGE *fn_1_6950(M709_STAGE *stage);
M709_VECTOR *fn_1_69C8(M709_VECTOR *vec, s16 del);
M709_VECTOR *fn_1_6A5C(M709_VECTOR *vec, s16 del);
M709_VECTOR *fn_1_6AE8(M709_VECTOR *vec, s16 del);
M709_VECTOR *fn_1_6B7C(M709_VECTOR *vec, s16 del);
M709_STAGE *fn_1_6C08(M709_STAGE *stage, s16 del);
void fn_1_6CF0(M709_STAGE *stage);
void fn_1_6D34(M709_STAGE *stage);
void fn_1_6D78(M709_STAGE *stage);
void fn_1_6DDC(M709_STAGE *stage);
void fn_1_6E20(M709_STAGE *stage);
void fn_1_6E64(M709_STAGE *stage);
M709_VECTOR *fn_1_6EA8(M709_VECTOR *vec, s16 del);
void fn_1_6F04(void);
M709_GAME *fn_1_7774(M709_GAME *game);
M709_GAME *fn_1_7894(M709_GAME *game, s16 del);
void fn_1_797C(M709_GAME *game);
void fn_1_7A24(M709_GAME *game);
void fn_1_7A60(M709_GAME *game);
u8 fn_1_7DC4(M709_GAME *game);
void fn_1_7E90(M709_GAME *game);
void fn_1_7E94(M709_GAME *game, M709_EVMSG *msg);
M709_SCENE **fn_1_7EA8(M709_SCENE **owner, s16 del);
void fn_1_7F34(void);
M709_WORLD *fn_1_87F4(M709_WORLD *world);
M709_VECTOR *fn_1_88FC(M709_VECTOR *vec, s16 del);
M709_VECTOR *fn_1_8990(M709_VECTOR *vec, s16 del);
M709_WORLD *fn_1_8A1C(M709_WORLD *world, s16 del);
void fn_1_8AF8(M709_WORLD *world);
void fn_1_8B34(M709_WORLD *world);
M709_VECTOR *fn_1_8CC8(M709_VECTOR *vec, s16 del);
M709_VECTOR *fn_1_8D5C(M709_VECTOR *vec, s16 del);
void fn_1_8DE8(M709_WORLD *world);
M709_GPLAYER *fn_1_9230(M709_WORLD *world, u32 i);
void fn_1_9274(M709_WORLD *world);
void fn_1_9278(M709_WORLD *world);
void fn_1_927C(M709_WORLD *world);
void fn_1_9280(M709_WORLD *world);
void fn_1_A444(M709_WORLD *world);
void fn_1_A9B8(M709_WORLD *world, s32 lane, s32 door, s32 variant);
M709_GPLAYER **fn_1_AFFC(M709_VECTOR *vec, u32 i);
void fn_1_B074(void);
M709_WORLD **fn_1_B8E4(M709_WORLD **owner, s16 del);
M709_LIGHTS *fn_1_B940(M709_LIGHTS *lights);
M709_LIGHTS *fn_1_BE60(M709_LIGHTS *lights, s16 del);
void fn_1_BEFC(M709_LIGHTS *lights, u8 low, s32 i, HuVecF pos);
void fn_1_C0D8(M709_LIGHTS *lights, s32 playerNo, s16 model);
void fn_1_C1A4(M709_LIGHTS *lights);
void fn_1_C1F4(M709_LIGHTS *lights);
void fn_1_C404(M709_LIGHTS *lights);
void fn_1_C408(M709_LIGHTS *lights);
void fn_1_C40C(M709_LIGHTS *lights, M709_EVMSG *msg);
void fn_1_C48C(M709_LIGHTS *lights, s32 lane, HuVecF *pos);
M709_LIGHTS **fn_1_C648(M709_LIGHTS **owner, s16 del);
M709_MODEL **fn_1_C6A4(M709_MODEL **ptr, s16 del);
M709_MODEL **fn_1_C720(M709_MODEL **out, M709_MAZE *maze, s32 lane);
float fn_1_C77C(float sec);
void fn_1_C790(void);
void fn_1_D068(void);
ANIMDATA *fn_1_D0E8(u32 dataNum);
M709_MAZE *fn_1_D12C(M709_MAZE *maze);
M709_DOORSET *fn_1_E2D4(M709_DOORSET *set, s16 del);
M709_DOORSET *fn_1_E338(M709_DOORSET *set);
void **fn_1_E384(void **slot);
M709_MAZE *fn_1_E390(M709_MAZE *maze, s16 del);
void fn_1_E5E0(M709_MAZE *maze);
void fn_1_E6F8(M709_MAZE *maze);
void fn_1_E6FC(M709_MAZE *maze);
void fn_1_E81C(M709_MAZE *maze);
void fn_1_F648(M709_MAZE *maze);
void fn_1_F6E8(M709_MAZE *maze);
void fn_1_F730(M709_MAZE *maze, s32 lane, s32 part);
void fn_1_F7F0(M709_MAZE *maze, M709_EVMSG *msg);
void fn_1_FAD0(M709_MAZE *maze, s32 lane);
void fn_1_FB60(M709_MAZE *maze);
void fn_1_FC98(M709_MAZE *maze);
void fn_1_FDB4(M709_MAZE *maze);
void fn_1_102DC(M709_MAZE *maze, M709_MODEL *model);
M709_GOALGLOW *fn_1_10328(M709_GOALGLOW *glow);
M709_GOALGLOW *fn_1_104F8(M709_GOALGLOW *glow, s16 del);
void fn_1_1059C(M709_GOALGLOW *glow);
void fn_1_10668(M709_GOALGLOW *glow, Mtx mtx);
M709_MODEL **fn_1_10B50(M709_MODEL **slot);
M709_MAZE **fn_1_10B5C(M709_MAZE **owner, s16 del);
M709_HOOKBASE *fn_1_10BB8(M709_HOOKBASE *base, s16 del);
void fn_1_10C38(void);
M709_GPLAYER *fn_1_114D0(M709_GPLAYER *player, s32 playerNo);
M709_GPLAYER *fn_1_11B84(M709_GPLAYER *player, s16 del);
void **fn_1_11CC4(M709_GPLAYER *player, s32 playerNo);
BOOL fn_1_11D90(MGACTOR *actor, MGACTOR *other);
void fn_1_11E04(M709_GPLAYER *player);
void fn_1_11E64(M709_GPLAYER *player);
void fn_1_11E68(M709_GPLAYER *player);
void fn_1_12464(M709_GPLAYER *player);
void fn_1_124FC(M709_GPLAYER *player);
void fn_1_128A0(M709_GPLAYER *player);
void fn_1_12C94(M709_GPLAYER *player);
void fn_1_12DE0(M709_GPLAYER *player);
void fn_1_13554(M709_GPLAYER *player);
void fn_1_136D8(M709_GPLAYER *player);
void fn_1_138C4(M709_GPLAYER *player, u32 no, u8 mode, u8 once, float shift);
void fn_1_139B0(M709_GPLAYER *player, u32 dataNum);
void fn_1_13A24(M709_GPLAYER *player);
void fn_1_13F50(M709_GPLAYER *player);
void fn_1_14048(M709_GPLAYER *player, M709_EVMSG *msg);
M709_VECTOR *fn_1_146E4(M709_VECTOR *vec, s16 del);
M709_VECTOR *fn_1_14778(M709_VECTOR *vec, s16 del);
void **fn_1_14804(void **ptr, s16 del);
M709_VECTOR *fn_1_14880(M709_VECTOR *vec, s16 del);
s16 *fn_1_14904(M709_VECTOR *vec, u32 i);
void fn_1_1497C(M709_VECTOR *vec, s16 *pos, u32 n, s16 *value);
void fn_1_14D2C(void);
ANIMDATA *fn_1_15640(u32 dataNum);
M709_CAMOBJ *fn_1_1568C(M709_CAMOBJ *obj);
M709_CAMOBJ *fn_1_1576C(M709_CAMOBJ *obj, s16 del);
void fn_1_157EC(M709_CAMOBJ *obj);
void fn_1_15834(M709_CAMOBJ *obj);
void fn_1_15838(M709_CAMOBJ *obj);
void fn_1_158A4(M709_CAMOBJ *obj);
void fn_1_159B4(M709_CAMOBJ *obj);
void fn_1_15B5C(M709_CAMOBJ *obj);
void fn_1_15DB0(M709_CAMOBJ *obj, M709_EVMSG *msg);
void fn_1_15F78(M709_CAMOBJ *obj);
void fn_1_15FAC(void);
M709_TIMEROBJ *fn_1_1682C(M709_TIMEROBJ *t);
M709_TIMEROBJ *fn_1_16944(M709_TIMEROBJ *t, s16 del);
void fn_1_169E8(M709_TIMEROBJ *t);
void fn_1_16A30(M709_TIMEROBJ *t);
u8 fn_1_16A44(M709_TIMEROBJ *t);
void fn_1_16A9C(M709_TIMEROBJ *t);
void fn_1_16AA0(M709_TIMEROBJ *t);
void fn_1_16B20(M709_TIMEROBJ *t);
void fn_1_16B98(M709_TIMEROBJ *t, M709_EVMSG *msg);
M709_TIMEROBJ **fn_1_16C44(M709_TIMEROBJ **owner, s16 del);
void fn_1_16CA0(void);
M709_PIT *fn_1_17520(M709_PIT *pit, u32 dataNum, s32 lane);
M709_PIT *fn_1_176D0(M709_PIT *pit, s16 del);
void fn_1_17728(M709_PIT *pit);
void fn_1_17770(M709_PIT *pit);
void fn_1_17774(M709_PIT *pit);
void fn_1_17874(M709_PIT *pit);
void fn_1_17908(M709_PIT *pit);
void fn_1_17A80(M709_PIT *pit);
void fn_1_17B3C(M709_PIT *pit);
void fn_1_17C9C(M709_PIT *pit);
void fn_1_17D0C(M709_PIT *pit);
void fn_1_17E00(M709_PIT *pit, u32 motion, u8 loop, float start);
void fn_1_17E90(M709_PIT *pit, HuVecF *at);
M709_PITS *fn_1_1824C(M709_PITS *pits);
M709_PITS *fn_1_18524(M709_PITS *pits, s16 del);
void fn_1_185B8(M709_PITS *pits);
void fn_1_18650(M709_PITS *pits, s32 lane, M709_DOOR *door);
float fn_1_186D4(HuVecF *dir);
void fn_1_1872C(float *angle);
M709_PIT **fn_1_18810(M709_PIT **slot, s16 del);
M709_PIT **fn_1_18884(M709_PIT **slot);
M709_PIT **fn_1_188B0(M709_PIT **slot, M709_PIT *pit);
void fn_1_188B8(void);
M709_PITS **fn_1_19128(M709_PITS **owner, s16 del);

/* The controller base constructor, inlined into each controller's own. */
static inline void M709_CtrlInit(M709_CTRL *ctrl, M709_GPLAYER *player)
{
    ctrl->vtbl = lbl_1_data_26C;
    ctrl->player = player;
    fn_1_1ECDC(&ctrl->pad, 1, 0.0f);
}

/* The controller base destructor, inlined into each controller's own. */
static inline void M709_CtrlFini(M709_CTRL *ctrl)
{
    if (ctrl) {
        ctrl->vtbl = lbl_1_data_26C;
        fn_1_1ED70(&ctrl->pad, -1);
    }
}

/* Empty a list (erase from its first node to its end). */
static inline void M709_ListClear(M709_DLIST *list)
{
    M709_DLNODE *end = &list->head;
    M709_DLNODE *first = list->head.next;
    M709_DLNODE *result;
    fn_1_16B4(&result, list, &first, &end);
}

/* The maze world. */
static inline M709_WORLD *M709_World(void)
{
    return lbl_1_bss_8;
}

/* The inline double square root of math.h, as it compiles in game code. */
extern int __float_nan[];
extern int __float_huge[];
static inline double M709_Sqrt(double x)
{
    if (x > 0.0) {
        double guess = __frsqrte(x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    }
    else if (x == 0) {
        return 0;
    }
    else if (x) {
        return *(float *)__float_nan;
    }
    return *(float *)__float_huge;
}

/* The particle part base constructor, inlined into each effect's. */
static inline void M709_PartInit(M709_PART *obj, ANIMDATA *anim, HuVecF *pos, s16 max)
{
    s16 model;

    fn_1_28E4C(&obj->listener, 10);
    obj->listener.vtbl = lbl_1_data_49C;
    obj->done = FALSE;
    model = Hu3DParticleCreate(anim, max);
    obj->part = Hu3DData[model].hookData;
    obj->part->work = obj;
    Hu3DParticleBlendModeSet(model, 1);
    Hu3DModelLayerSet(model, 5);
    Hu3DModelCameraSet(model, 1);
    Hu3DModelPosSet(model, pos->x, pos->y, pos->z);
    obj->model = model;
    obj->time = 0.0f;
    obj->frame = 0;
    obj->unk34 = 0;
}

/* The particle part base destructor, inlined into each effect's. */
static inline void M709_PartFini(M709_PART *obj)
{
    obj->listener.vtbl = lbl_1_data_49C;
    obj->part->work = NULL;
    Hu3DModelKill(obj->model);
    fn_1_28F28(&obj->listener, 0);
}

/* One past the last word of a vector of words. */
static inline u32 *M709_VecEnd(M709_VECTOR *vec)
{
    u32 **data = (u32 **)&vec->data;
    return &(*data)[vec->size];
}

/* The game timer. */
static inline M709_TIMEROBJ *M709_Timer(void)
{
    return lbl_1_bss_34;
}

/* The thread base of the game object (its second base class). */
static inline M709_THREAD *M709_GameThread(M709_GAME *game)
{
    M709_GAME *self = game;
    if (self) {
        return &self->thread;
    }
    return (M709_THREAD *)self;
}

#define M709_STDERR (&__files[2])

/* Count a timer down; TRUE on the frame it reaches zero. */
static inline u8 M709_Tick(s32 *wait)
{
    u8 done = FALSE;
    if (*wait > 0) {
        if (--(*wait) == 0) {
            done = TRUE;
        }
    }
    return done;
}

/* The maze models. */
static inline M709_MAZE *M709_Maze(void)
{
    return lbl_1_bss_38;
}

/* new CModel(dataNum). */
static inline M709_MODEL *M709_NewModel(u32 dataNum)
{
    M709_MODEL *model = fn_1_1E7D0(sizeof(M709_MODEL));
    if (model) {
        model = fn_1_2CB1C(model, dataNum);
    }
    return model;
}

/* delete model. */
static inline void M709_DeleteModel(M709_MODEL *model)
{
    if (model) {
        if (model) {
            fn_1_2CF80(model, -1);
        }
        fn_1_1E8D0(model);
    }
}

/* auto_ptr<CModel>::reset. */
static inline void M709_ModelReset(M709_MODEL **slot, M709_MODEL *model)
{
    if (*slot != model) {
        M709_MODEL *old = *slot;
        M709_DeleteModel(old);
        *slot = model;
    }
}

/* auto_ptr<CModel> destructor, inlined. */
static inline void M709_ModelFree(M709_MODEL **slot)
{
    if (slot) {
        M709_MODEL *model = *slot;
        M709_DeleteModel(model);
    }
}

/* new CModel(*src): a copy of a model. */
static inline M709_MODEL *M709_CopyModel(M709_MODEL *src)
{
    M709_MODEL *model = fn_1_1E7D0(sizeof(M709_MODEL));
    if (model) {
        model = fn_1_2CE1C(model, src);
    }
    return model;
}

/* Read a sprite animation from the game's data (inlined copy of fn_1_690C). */
inline ANIMDATA *M709_AnimRead(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    return anim;
}

static inline M709_LIGHTS *M709_Lights(void)
{
    return lbl_1_bss_10;
}

/* The body of fn_1_138C4, which the original also inlined in the player's event handler. */
#define M709_MOTSET(player, no, mode, once, shift)                                           \
    {                                                                                        \
        if ((player)->motNo != (u32)(no) || (mode)) {                                          \
            s16 *mot_ = fn_1_14904(&(player)->mots, (no));                                   \
            s16 motId_ = *mot_;                                                                 \
            CharModelAttrSet((player)->charNo, 0x40000002);                                  \
            if ((mode) == 1) {                                                               \
                CharMotionSet((player)->charNo, motId_);                                     \
            }                                                                                \
            else {                                                                           \
                u32 attr_;                                                                   \
                if (!(once)) {                                                               \
                    attr_ = 0x40000001;                                                      \
                }                                                                            \
                else {                                                                       \
                    attr_ = 0;                                                               \
                }                                                                            \
                CharMotionShiftSet((player)->charNo, motId_, 0.0f, (shift), attr_);          \
            }                                                                                \
            CharMotionSpeedSet((player)->charNo, 1.0f);                                      \
            (player)->motNo = (no);                                                          \
        }                                                                                    \
    }

/* Split the screen into the four players' quarters (the original inlined this member function). */
static inline void M709_SplitView(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        s32 x = (i % 2) * 321;
        s32 y = (i / 2) * 241;
        Hu3DCameraPerspectiveSet(lbl_1_rodata_1F40[i], 45.0f, 1.0f, 7000.0f, 1.2f);
        fn_1_1CAF0(lbl_1_rodata_1F40[i]);
        fn_1_1C1F4(lbl_1_rodata_1F40[i], x, 319, y, 239);
    }
    fn_1_1CCF0(320, 240);
    fn_1_1CC48(2);
}

/* Change a pit's motion (fn_1_17E00, inlined where the original inlined it). */
static inline void M709_PitMotion(M709_PIT *pit, u32 motion, u8 loop, float start)
{
    u32 attr;

    if (pit->motion != motion) {
        if (!loop) {
            attr = 0;
        }
        else {
            attr = 0x40000001;
        }
        fn_1_2EB2C(&pit->mm, motion, start, 0.0f, attr);
        pit->motion = motion;
    }
}

/* A pit's constructor (fn_1_17520), as the pit set inlines it. */
static inline M709_PIT *M709_PitCtor(M709_PIT *pit, u32 dataNum, s32 lane)
{
    fn_1_2E6BC(&pit->mm, dataNum);
    pit->lane = lane;
    pit->motion = -1;
    pit->unk18 = 0;
    pit->scale = 0.0f;
    pit->time = 0.0f;
    pit->unk30.x = 0.0f;
    pit->unk30.y = 0.0f;
    pit->unk30.z = 0.0f;
    pit->state = lbl_1_rodata_29A0;
    pit->pos.x = 0.0f;
    pit->pos.y = 0.0f;
    pit->pos.z = 0.0f;
    fn_1_2E974(&pit->mm, (u32 *)lbl_1_rodata_27D4, 3);
    fn_1_2CFC8(&pit->mm.model, 1);
    fn_1_2D35C(&pit->mm.model, 3);
    Hu3DModelCameraSet(pit->mm.model.id, lbl_1_rodata_2558[pit->lane]);
    M709_SETSTATE(pit, lbl_1_data_1624);
    M709_PitMotion(pit, 0x580014, 1, 8.0f);
    return pit;
}

/* A pit's update (fn_1_17728), as the pit set inlines it. */
static inline void M709_PitUpdate(M709_PIT *pit)
{
    if (fn_1_1E688(&pit->state)) {
        M709_CALLPTMF1(pit->state, pit);
    }
}

/* Clear the input and let the controller fill it in (vtable slot 3). */
void fn_1_0(M709_CTRL *ctrl)
{
    ctrl->in.x = 0.0f;
    ctrl->in.y = 0.0f;
    ctrl->in.mag = 0.0f;
    ((void (*)(M709_CTRL *, M709_INPUT *))ctrl->vtbl[3])(ctrl, &ctrl->in);
}

/* A pad controller reads the stick and buttons of its player's pad. */
M709_PADCTRL *fn_1_70(M709_PADCTRL *ctrl, M709_GPLAYER *player)
{
    M709_CtrlInit(&ctrl->base, player);
    ctrl->base.vtbl = lbl_1_data_258;
    ctrl->padNo = GwPlayerConf[player->playerNo].padNo;
    return ctrl;
}

/* Read the pad: the stick and the buttons. */
void fn_1_10C(M709_PADCTRL *ctrl, M709_INPUT *input)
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

/* A computer controller: it picks a target point and walks the lane's maze at its level. */
M709_COMCTRL *fn_1_370(M709_COMCTRL *ctrl, M709_GPLAYER *player, s32 lane, s32 level)
{
    float z;
    float x;

    M709_CtrlInit(&ctrl->base, player);
    fn_1_24590(&ctrl->recv);
    ctrl->base.vtbl = lbl_1_data_230;
    ctrl->recv.vtbl = lbl_1_data_230 + 5;
    ctrl->unk64 = 1;
    ctrl->level = level;
    ctrl->unk7C = 0;
    fn_1_1790(&ctrl->list);
    printf(lbl_1_data_188, lane, level);
    fn_1_24698(&ctrl->recv, 0);
    ctrl->padNo = GwPlayerConf[player->playerNo].padNo;
    ctrl->lane = lane;
    ctrl->base.actor = player->actor;
    ctrl->move.x = 0.0f;
    ctrl->move.y = 0.0f;
    ctrl->move.z = 0.0f;
    ctrl->unk60 = 0;
    ctrl->range = lbl_1_data_15C[level];
    ctrl->wait = lbl_1_data_16C[level];
    ctrl->unk7C = 0;
    ctrl->count = 0;
    ctrl->chance = lbl_1_rodata_23C[ctrl->level][0];
    ctrl->phase = 0;
    fn_1_764(ctrl);
    z = fn_1_307CC(-400.0f, 250.0f);
    x = fn_1_307CC(-500.0f, 500.0f);
    ctrl->target.x = x;
    ctrl->target.y = 0.0f;
    ctrl->target.z = z;
    M709_SETSTATE(ctrl, lbl_1_data_17C);
    return ctrl;
}

/* Destructor of a node list. */
M709_DLIST *fn_1_5CC(M709_DLIST *list, s16 del)
{
    if (list) {
        if (list && list) {
            M709_ListClear(list);
        }
        if (del > 0) {
            fn_1_1E8D0(list);
        }
    }
    return list;
}

/* Destructor of a node list. */
M709_DLIST *fn_1_664(M709_DLIST *list, s16 del)
{
    if (list) {
        if (list) {
            M709_ListClear(list);
        }
        if (del > 0) {
            fn_1_1E8D0(list);
        }
    }
    return list;
}

/* Computer controller update (vtable slot 3). */
void fn_1_6F4(M709_COMCTRL *ctrl, M709_INPUT *in)
{
    M709_INFO *info = &M709_World()->info[ctrl->padNo];
    fn_1_790(ctrl);
}

void fn_1_764(M709_COMCTRL *ctrl)
{
    ctrl->unkA8[0] = 0;
    ctrl->unkA8[1] = 0;
    ctrl->unkA8[2] = 0;
    ctrl->unkA8[3] = 0;
    ctrl->unkA8[4] = 0;
}

/* Steer the player with the computer pad and run the current state. */
void fn_1_790(M709_COMCTRL *ctrl)
{
    M709_WORLD *world = M709_World();
    M709_INFO *info = &world->info[ctrl->lane];

    fn_1_1F0A4(&ctrl->base.pad, ctrl->base.actor);
    if (fn_1_1E688(&ctrl->state)) {
        M709_CALLPTMF1(ctrl->state, ctrl);
    }
    if (info->unk34) {
        fn_1_FFC(ctrl);
    }
    if (ctrl->phase != 2) {
        fn_1_12C8(ctrl);
    }
    fn_1_13B4(ctrl);
}

/* The state after the goal: nothing to do. */
void fn_1_840(M709_COMCTRL *ctrl)
{
}

/* Start at the lane's first node, heading for its last one. */
void fn_1_844(M709_COMCTRL *ctrl)
{
    M709_WORLD *world = M709_World();
    M709_INFO *info = &world->info[ctrl->lane];

    info->node = &world->nodes[ctrl->lane][3];
    info->prev = &world->nodes[ctrl->lane][44];
    M709_SETSTATE(ctrl, lbl_1_data_1A8);
}

/* At a node: pick the next link (a door's known way first, at the controller's chance), then walk
   on, or turn back after waiting too long at a dead end. */
void fn_1_8F4(M709_COMCTRL *ctrl)
{
    u8 taken = FALSE;
    M709_WORLD *world = M709_World();
    M709_INFO *info = &world->info[ctrl->lane];
    M709_NODE *next = info->node;
    s32 choice = fn_1_11F8(ctrl, info->nodeNo);
    s32 roll;

    ctrl->count++;
    if (next->link[3].to && next != info->prev && ctrl->phase != 2) {
        choice = 3;
    }
    if (world->nodes[ctrl->lane][info->nodeNo].wayA != -1) {
        roll = fn_1_306E8() % 100;
        if (roll <= ctrl->chance) {
            switch (world->nodes[ctrl->lane][info->nodeNo].wayA) {
                case 0:
                    next = next->link[0].to;
                    info->dir = 0;
                    break;
                case 1:
                    next = next->link[1].to;
                    info->dir = 1;
                    break;
                case 2:
                    next = next->link[2].to;
                    info->dir = 2;
                    break;
                case 3:
                    next = next->link[3].to;
                    info->dir = 3;
                    break;
            }
            world->nodes[ctrl->lane][info->nodeNo].wayA = -1;
            taken = TRUE;
        }
        else {
            switch (world->nodes[ctrl->lane][info->nodeNo].wayB) {
                case 0:
                    next = next->link[0].to;
                    info->dir = 0;
                    break;
                case 1:
                    next = next->link[1].to;
                    info->dir = 1;
                    break;
                case 2:
                    next = next->link[2].to;
                    info->dir = 2;
                    break;
                case 3:
                    next = next->link[3].to;
                    info->dir = 3;
                    break;
            }
            world->nodes[ctrl->lane][info->nodeNo].wayB = -1;
            taken = TRUE;
        }
    }
    if (!taken) {
        switch (choice) {
            case 0:
                next = next->link[0].to;
                info->dir = 0;
                break;
            case 1:
                next = next->link[1].to;
                info->dir = 1;
                break;
            case 2:
                next = next->link[2].to;
                info->dir = 2;
                break;
            case 3:
                next = next->link[3].to;
                info->dir = 3;
                break;
        }
    }
    if (!next || next == info->prev) {
        if (ctrl->count >= 100) {
            if (!info->atGoal) {
                info->prev = info->node;
                info->prevNo = info->nodeNo;
                info->node = info->prev;
                info->nodeNo = info->node->id;
                ctrl->count = 0;
                M709_SETSTATE(ctrl, lbl_1_data_1B4);
            }
            else {
                M709_SETSTATE(ctrl, lbl_1_data_1C0);
            }
        }
        else {
            M709_SETSTATE(ctrl, lbl_1_data_1CC);
        }
    }
    else {
        info->prev = info->node;
        info->node = next;
        info->prevNo = info->nodeNo;
        info->nodeNo = info->node->id;
        ctrl->count = 0;
        M709_SETSTATE(ctrl, lbl_1_data_1D8);
    }
}

/* Walk toward the next node; at it, decide again. */
void fn_1_D10(M709_COMCTRL *ctrl)
{
    M709_WORLD *world = M709_World();
    M709_INFO *info = &world->info[ctrl->lane];
    HuVecF dir = lbl_1_rodata_298;
    float dist = 0.0f;

    dist = M709_Sqrt(PSVECSquareDistance(&info->pos, &info->node->pos));
    PSVECSubtract(&info->node->pos, &info->pos, &dir);
    if (dir.x != 0.0f || dir.y != 0.0f || dir.z != 0.0f) {
        PSVECNormalize(&dir, &dir);
    }
    PSVECScale(&dir, &dir, 10.0f);
    if (dist <= 120.00001f) {
        M709_SETSTATE(ctrl, lbl_1_data_1E4);
    }
    else {
        fn_1_1EE74(&ctrl->base.pad, &dir, 0.1f);
    }
}

/* Waiting at a dead end: nothing to do. */
void fn_1_FF8(M709_COMCTRL *ctrl)
{
}

/* The way just taken was shut: forget that link and go back to the node walked from. */
void fn_1_FFC(M709_COMCTRL *ctrl)
{
    M709_WORLD *world = M709_World();
    M709_INFO *info = &world->info[ctrl->lane];

    switch (info->dir) {
        case 0:
            world->nodes[ctrl->lane][info->prevNo].link[0].to = NULL;
            break;
        case 1:
            world->nodes[ctrl->lane][info->prevNo].link[1].to = NULL;
            break;
        case 2:
            world->nodes[ctrl->lane][info->prevNo].link[2].to = NULL;
            break;
        case 3:
            world->nodes[ctrl->lane][info->prevNo].link[3].to = NULL;
            break;
    }
    info->prev = info->node;
    info->node = &world->nodes[ctrl->lane][info->prevNo];
    M709_SETSTATE(ctrl, lbl_1_data_1F0);
    info->unk34 = 0;
}

/* Computer controller events: at the goal, stop. */
void fn_1_116C(M709_COMCTRL *ctrl, M709_EVMSG *msg)
{
    M709_WORLD *world = M709_World();

    switch (msg->p1) {
        case 6:
            M709_SETSTATE(ctrl, lbl_1_data_1FC);
            break;
    }
}

/* A random link to try: any of four early on, then only three. */
s32 fn_1_11F8(M709_COMCTRL *ctrl, s32 nodeNo)
{
    switch (ctrl->phase) {
        case 0:
            return fn_1_306E8() % 4;
        case 1:
            if (nodeNo >= 20) {
                return fn_1_306E8() % 4;
            }
            return fn_1_306E8() % 3;
        default:
            return fn_1_306E8() % 3;
    }
}

/* As time runs, the computer moves on to its later phases (and guesses worse at the end). */
void fn_1_12C8(M709_COMCTRL *ctrl)
{
    M709_WORLD *world = M709_World();

    if (ctrl->phase == 0) {
        if (fn_1_20B4(world->frame) >= lbl_1_rodata_25C[ctrl->level] / 3) {
            ctrl->phase = 1;
        }
    }
    else if (ctrl->phase == 1) {
        if (fn_1_20B4(world->frame) > lbl_1_rodata_25C[ctrl->level]) {
            ctrl->phase = 2;
            ctrl->chance = 10;
        }
    }
}

/* In the middle phase the chance to follow a known way depends on how far along the lane it is. */
void fn_1_13B4(M709_COMCTRL *ctrl)
{
    M709_WORLD *world = M709_World();
    M709_INFO *info = &world->info[ctrl->lane];

    if (ctrl->phase == 1) {
        if (info->nodeNo >= 20) {
            ctrl->chance = lbl_1_rodata_23C[ctrl->level][0];
        }
        else {
            ctrl->chance = lbl_1_rodata_23C[ctrl->level][1];
        }
    }
}

/* Computer controller destructor. */
M709_COMCTRL *fn_1_1458(M709_COMCTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.vtbl = lbl_1_data_230;
        ctrl->recv.vtbl = lbl_1_data_230 + 5;
        if (&ctrl->list && &ctrl->list && &ctrl->list) {
            M709_ListClear(&ctrl->list);
        }
        fn_1_245AC(&ctrl->recv, 0);
        M709_CtrlFini(&ctrl->base);
        if (del > 0) {
            fn_1_1E8D0(ctrl);
        }
    }
    return ctrl;
}

/* Controller base destructor. */
M709_CTRL *fn_1_154C(M709_CTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->vtbl = lbl_1_data_26C;
        fn_1_1ED70(&ctrl->pad, -1);
        if (del > 0) {
            fn_1_1E8D0(ctrl);
        }
    }
    return ctrl;
}

/* Controller vtable slot 4: nothing to do. */
void fn_1_15B0(M709_CTRL *ctrl)
{
}

/* Pad controller destructor. */
M709_PADCTRL *fn_1_15B4(M709_PADCTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.vtbl = lbl_1_data_258;
        M709_CtrlFini(&ctrl->base);
        if (del > 0) {
            fn_1_1E8D0(ctrl);
        }
    }
    return ctrl;
}

/* Destructor of a node list. */
M709_DLIST *fn_1_162C(M709_DLIST *list, s16 del)
{
    if (list) {
        M709_ListClear(list);
        if (del > 0) {
            fn_1_1E8D0(list);
        }
    }
    return list;
}

/* Erase the nodes from first up to last; *result is last. */
M709_DLNODE **fn_1_16B4(M709_DLNODE **result, M709_DLIST *list, M709_DLNODE **first, M709_DLNODE **last)
{
    M709_DLNODE *tail;
    M709_DLNODE *head;
    M709_DLNODE *node;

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
        fn_1_1E8D0(node);
        list->size--;
    }
    *result = *last;
    return result;
}

/* An empty node list. */
M709_DLIST *fn_1_1790(M709_DLIST *list)
{
    list->size = 0;
    list->head.next = &list->head;
    list->head.prev = &list->head;
    return list;
}

void fn_1_17C4(void)
{
    lbl_1_bss_0 = fn_1_2100(60);
    lbl_1_bss_4 = 0.272406936f;
    lbl_1_data_0[0].x = 0.0f;
    lbl_1_data_0[0].y = 0.0f;
    lbl_1_data_0[0].z = 3400.0f;
    lbl_1_data_0[1].x = 0.0f;
    lbl_1_data_0[1].y = 0.0f;
    lbl_1_data_0[1].z = 3400.0f;
    lbl_1_data_0[2].x = 0.0f;
    lbl_1_data_0[2].y = 0.0f;
    lbl_1_data_0[2].z = 3400.0f;
    lbl_1_data_0[3].x = 0.0f;
    lbl_1_data_0[3].y = 0.0f;
    lbl_1_data_0[3].z = 3400.0f;
    lbl_1_data_30[0].x = 0.0f;
    lbl_1_data_30[0].y = 0.0f;
    lbl_1_data_30[0].z = 1600.0f;
    lbl_1_data_30[1].x = -1000.0f;
    lbl_1_data_30[1].y = 0.0f;
    lbl_1_data_30[1].z = 2400.0f;
    lbl_1_data_30[2].x = -500.0f;
    lbl_1_data_30[2].y = 0.0f;
    lbl_1_data_30[2].z = -700.0f;
    lbl_1_data_30[3].x = 1000.0f;
    lbl_1_data_30[3].y = 0.0f;
    lbl_1_data_30[3].z = 2600.0f;
    lbl_1_data_30[4].x = 1000.0f;
    lbl_1_data_30[4].y = 0.0f;
    lbl_1_data_30[4].z = -400.0f;
    lbl_1_data_30[5].x = 1500.0f;
    lbl_1_data_30[5].y = 0.0f;
    lbl_1_data_30[5].z = -2100.0f;
    lbl_1_data_30[6].x = 500.0f;
    lbl_1_data_30[6].y = 0.0f;
    lbl_1_data_30[6].z = 700.0f;
    lbl_1_data_30[7].x = -2000.0f;
    lbl_1_data_30[7].y = 0.0f;
    lbl_1_data_30[7].z = -2200.0f;
    lbl_1_data_90[0].x = -2000.0f;
    lbl_1_data_90[0].y = 0.0f;
    lbl_1_data_90[0].z = 2500.0f;
    lbl_1_data_90[1].x = 1500.0f;
    lbl_1_data_90[1].y = 0.0f;
    lbl_1_data_90[1].z = 2300.0f;
    lbl_1_data_90[2].x = 1000.0f;
    lbl_1_data_90[2].y = 0.0f;
    lbl_1_data_90[2].z = 1400.0f;
    lbl_1_data_90[3].x = -2000.0f;
    lbl_1_data_90[3].y = 0.0f;
    lbl_1_data_90[3].z = 350.0f;
    lbl_1_data_90[4].x = -1000.0f;
    lbl_1_data_90[4].y = 0.0f;
    lbl_1_data_90[4].z = 350.0f;
    lbl_1_data_90[5].x = 1500.0f;
    lbl_1_data_90[5].y = 0.0f;
    lbl_1_data_90[5].z = 1100.0f;
    lbl_1_data_90[6].x = 2000.0f;
    lbl_1_data_90[6].y = 0.0f;
    lbl_1_data_90[6].z = 600.0f;
    lbl_1_data_90[7].x = -2000.0f;
    lbl_1_data_90[7].y = 0.0f;
    lbl_1_data_90[7].z = -550.0f;
    lbl_1_data_90[8].x = -1000.0f;
    lbl_1_data_90[8].y = 0.0f;
    lbl_1_data_90[8].z = -350.0f;
    lbl_1_data_90[9].x = 0.0f;
    lbl_1_data_90[9].y = 0.0f;
    lbl_1_data_90[9].z = -350.0f;
    lbl_1_data_90[10].x = 1000.0f;
    lbl_1_data_90[10].y = 0.0f;
    lbl_1_data_90[10].z = -1000.0f;
    lbl_1_data_90[11].x = 2000.0f;
    lbl_1_data_90[11].y = 0.0f;
    lbl_1_data_90[11].z = -1400.0f;
    lbl_1_data_90[12].x = -2000.0f;
    lbl_1_data_90[12].y = 0.0f;
    lbl_1_data_90[12].z = -1500.0f;
    lbl_1_data_90[13].x = -1000.0f;
    lbl_1_data_90[13].y = 0.0f;
    lbl_1_data_90[13].z = -1500.0f;
    lbl_1_data_90[14].x = -1000.0f;
    lbl_1_data_90[14].y = 0.0f;
    lbl_1_data_90[14].z = -2600.0f;
    lbl_1_data_90[15].x = 0.0f;
    lbl_1_data_90[15].y = 0.0f;
    lbl_1_data_90[15].z = -2600.0f;
    lbl_1_data_90[16].x = 2000.0f;
    lbl_1_data_90[16].y = 0.0f;
    lbl_1_data_90[16].z = -2600.0f;
    lbl_1_data_16C[0] = fn_1_2134(3.0);
    lbl_1_data_16C[1] = fn_1_2134(1.5);
    lbl_1_data_16C[2] = fn_1_2134(1.0);
    lbl_1_data_16C[3] = fn_1_2134(0.10000000000000001);
}


/* Frames to seconds. */
s32 fn_1_20B4(s32 frames)
{
    return 0.016666666666666666 * frames;
}

/* Minutes to frames. */
s32 fn_1_2100(s32 min)
{
    return fn_1_212C(min * 60);
}

/* Seconds to frames. */
s32 fn_1_212C(s32 sec)
{
    return sec * 60;
}

/* Seconds to frames, as a double. */
double fn_1_2134(double sec)
{
    return 60.0 * sec;
}

/* The computer controller's event handler, called through its receiver. */
asm void fn_1_2148(void)
{
    nofralloc;
    subi r3, r3, 0x48;
    b fn_1_116C
}

/* The computer controller's destructor, called through its receiver. */
asm void fn_1_2150(void)
{
    nofralloc;
    subi r3, r3, 0x48;
    b fn_1_1458
}

/* Particle part base constructor. */
M709_PART *fn_1_2158(M709_PART *obj, ANIMDATA *anim, HuVecF *pos, s16 max)
{
    M709_PartInit(obj, anim, pos, max);
    return obj;
}

/* Particle part base destructor. */
M709_PART *fn_1_225C(M709_PART *obj, s16 del)
{
    if (obj) {
        M709_PartFini(obj);
        if (del > 0) {
            fn_1_1E8D0(obj);
        }
    }
    return obj;
}

/* The effects' only state: nothing to do. */
void fn_1_22D4(M709_EFFECT *obj)
{
}

void fn_1_22D8(M709_EFFECT *obj)
{
}

/* Effect A: particles rise from a point and fade out (fade: alpha lost per frame). */
M709_EFFECT *fn_1_22DC(M709_EFFECT *obj, ANIMDATA *anim, HuVecF *pos, s16 max, float scale, float spread, s32 fade)
{
    s16 model;
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *end;
    s32 i;

    M709_PartInit(&obj->base, anim, pos, max);
    obj->base.listener.vtbl = lbl_1_data_484;
    model = obj->base.model;
    obj->base.part = Hu3DData[model].hookData;
    obj->base.part->work = obj;
    obj->max = max;
    Hu3DParticleHookSet(model, fn_1_2BCC);
    Hu3DParticleBlendModeSet(model, 0);
    Hu3DModelLayerSet(model, 5);
    Hu3DModelPosSet(model, pos->x, pos->y, pos->z);
    Hu3DModelRotSet(model, 10.0f, 0.0f, 0.0f);
    obj->base.unk1C.x = 0.0f;
    obj->base.unk1C.y = 0.0f;
    obj->base.unk1C.z = 0.0f;
    obj->base.time = 0.0f;
    obj->base.frame = 0;
    obj->base.unk34 = 0;
    obj->scale = scale;
    obj->spread = spread;
    obj->fade = fade;
    data = obj->base.part->data;
    end = obj->base.part->data + obj->base.part->maxCnt;
    for (i = 0; data != end; data++, i++) {
        ((void (*)(M709_EFFECT *, HU3D_PARTICLE_DATA *))obj->base.listener.vtbl[4])(obj, data);
    }
    M709_SETSTATE(obj, lbl_1_data_3DC);
    return obj;
}

/* Effect A destructor. */
M709_EFFECT *fn_1_257C(M709_EFFECT *obj, s16 del)
{
    if (obj) {
        obj->base.listener.vtbl = lbl_1_data_484;
        if (obj) {
            M709_PartFini(&obj->base);
        }
        if (del > 0) {
            fn_1_1E8D0(obj);
        }
    }
    return obj;
}

/* Effect A: start one particle near the point, drifting up and out. */
void fn_1_2608(M709_EFFECT *obj, HU3D_PARTICLE_DATA *data)
{
    static HuVecF vel = { 0.0f, 0.0f, 0.0f };

    data->time = 0;
    data->parManId = 0;
    data->pos.x = fn_1_307CC(-5.0f, 5.0f);
    data->pos.y = 0.0f;
    data->pos.z = fn_1_307CC(-5.0f, 5.0f);
    vel.x = 0.016666666666666666 * fn_1_307CC(-(100.0f * obj->spread), 100.0f * obj->spread);
    vel.y = 0.016666666666666666 * fn_1_307CC(0.0f, 100.0f);
    vel.z = 0.016666666666666666 * fn_1_307CC(-(100.0f * obj->spread), 100.0f * obj->spread);
    if (vel.x >= 0.0f && vel.x <= 1.0) {
        vel.x += 2.0;
    }
    if (vel.x < 0.0f && vel.x >= -1.0) {
        vel.x -= 2.0;
    }
    if (vel.y >= 0.0f && vel.y <= 0.2f) {
        vel.y += 1.5f;
    }
    if (vel.z >= 0.0f && vel.z <= 1.0) {
        vel.z += 2.0;
    }
    if (vel.z < 0.0f && vel.z >= -1.0) {
        vel.z -= 2.0;
    }
    data->vel = vel;
    data->color.r = lbl_1_rodata_5AC.r;
    data->color.g = lbl_1_rodata_5AC.g;
    data->color.b = lbl_1_rodata_5AC.b;
    data->color.a = lbl_1_rodata_5AC.a;
    data->scale = 100.0f * obj->scale;
    data->zRot = 0.017453292f * fn_1_30794(360.0f);
}

/* Effect A update: once every particle is spent, delete it. */
void fn_1_2B44(M709_EFFECT *obj)
{
    if (fn_1_1E688(&obj->state)) {
        M709_CALLPTMF1(obj->state, obj);
    }
    if (obj->base.unk34 == obj->max) {
        M709_EFFECT *self = obj;
        if (self) {
            ((void *(*)(void *, s16))self->base.listener.vtbl[2])(self, 1);
        }
    }
}

/* Particle hook: pass the model on to the effect that owns it (vtable slot 5). */
void fn_1_2BCC(HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx)
{
    M709_PART *obj = part->work;
    ((void (*)(M709_PART *, HU3D_MODEL *, HU3D_PARTICLE *, float (*)[4]))obj->listener.vtbl[5])(obj, model, part, mtx);
}

/* Effect A: move the particles, slow them as they fade and count the spent ones. */
void fn_1_2C28(M709_EFFECT *obj, HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = part->data;
    HU3D_PARTICLE_DATA *end;

    for (end = part->data + part->maxCnt; data != end; data++) {
        if (data->time == 0) {
            PSVECAdd(&data->pos, &data->vel, &data->pos);
            data->color.a -= obj->fade;
            if (data->color.a < 0xA2) {
                data->vel.x *= 0.96f;
                data->vel.y -= 0.008333333333333333;
                data->vel.z *= 0.96f;
            }
            if (data->color.a <= obj->fade) {
                data->time = 1;
                obj->base.unk34++;
            }
        }
    }
    DCStoreRangeNoSync(part->data, part->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

/* Effect B: a burst of colored sparks that spread out and fade. */
M709_EFFECT *fn_1_2D4C(M709_EFFECT *obj, ANIMDATA *anim, HuVecF *pos, s16 max, float scale, float spread)
{
    s16 model;
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *end;
    s32 i;

    M709_PartInit(&obj->base, anim, pos, max);
    obj->base.listener.vtbl = lbl_1_data_46C;
    model = obj->base.model;
    obj->base.part = Hu3DData[model].hookData;
    obj->base.part->work = obj;
    Hu3DParticleHookSet(model, fn_1_3674);
    Hu3DParticleBlendModeSet(model, 1);
    Hu3DModelLayerSet(model, 5);
    Hu3DModelPosSet(model, pos->x, pos->y, pos->z);
    Hu3DModelRotSet(model, 20.0f, 0.0f, 0.0f);
    obj->base.unk1C.x = 0.0f;
    obj->base.unk1C.y = 0.0f;
    obj->base.unk1C.z = 0.0f;
    obj->base.time = 0.0f;
    obj->base.frame = 0;
    obj->base.unk34 = 0;
    obj->scale = scale;
    obj->spread = spread;
    data = obj->base.part->data;
    end = obj->base.part->data + obj->base.part->maxCnt;
    for (i = 0; data != end; data++, i++) {
        ((void (*)(M709_EFFECT *, HU3D_PARTICLE_DATA *))obj->base.listener.vtbl[4])(obj, data);
    }
    M709_SETSTATE(obj, lbl_1_data_3F4);
    return obj;
}

/* Effect B destructor. */
M709_EFFECT *fn_1_2FE0(M709_EFFECT *obj, s16 del)
{
    if (obj) {
        obj->base.listener.vtbl = lbl_1_data_46C;
        if (obj) {
            M709_PartFini(&obj->base);
        }
        if (del > 0) {
            fn_1_1E8D0(obj);
        }
    }
    return obj;
}

/* Effect B: start one spark with a random speed (pushed away from zero) and color. */
void fn_1_306C(M709_EFFECT *obj, HU3D_PARTICLE_DATA *data)
{
    float z;
    float y;
    float x;
    float vz;
    float vy;
    float vx;
    HuVecF vel;
    const GXColor *color;

    data->time = 0;
    data->parManId = (fn_1_306E8() & 0xF) + 5;
    z = fn_1_307CC(-5.0f, 5.0f);
    y = fn_1_307CC(-5.0f, 5.0f);
    x = fn_1_307CC(-5.0f, 5.0f);
    data->pos.x = x;
    data->pos.y = y;
    data->pos.z = z;
    vz = 0.016666666666666666 * fn_1_307CC(-(100.0f * obj->spread), 100.0f * obj->spread);
    vy = 0.016666666666666666 * fn_1_307CC(-(100.0f * obj->spread), 100.0f * obj->spread);
    vx = 0.016666666666666666 * fn_1_307CC(-(100.0f * obj->spread), 100.0f * obj->spread);
    vel.x = vx;
    vel.y = vy;
    vel.z = vz;
    if (vel.x >= 0.0f && vel.x <= 1.5f) {
        vel.x += 0.03333333333333333;
    }
    if (vel.x < 0.0f && vel.x >= -1.5f) {
        vel.x -= 0.03333333333333333;
    }
    if (vel.y >= 0.0f && vel.y <= 1.5f) {
        vel.y += 0.03333333333333333;
    }
    if (vel.y < 0.0f && vel.y >= -1.5f) {
        vel.y -= 0.03333333333333333;
    }
    if (vel.z >= 0.0f && vel.z <= 1.5f) {
        vel.z += 0.03333333333333333;
    }
    if (vel.z < 0.0f && vel.z >= -1.5f) {
        vel.z -= 0.03333333333333333;
    }
    data->vel = vel;
    color = &lbl_1_rodata_604[fn_1_306E8() % 4];
    data->color.r = color->r;
    data->color.g = color->g;
    data->color.b = color->b;
    data->color.a = color->a;
    data->scale = 100.0f * obj->scale;
    data->zRot = 0.017453292f * fn_1_30794(360.0f);
}

/* Effect B update: delete it once its sparks have faded. */
void fn_1_35E4(M709_EFFECT *obj)
{
    if (fn_1_1E688(&obj->state)) {
        M709_CALLPTMF1(obj->state, obj);
    }
    if (obj->base.done == TRUE) {
        M709_EFFECT *self = obj;
        if (self) {
            ((void *(*)(void *, s16))self->base.listener.vtbl[2])(self, 1);
        }
    }
    obj->base.unk34++;
}

/* Particle hook of effect B. */
void fn_1_3674(HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx)
{
    M709_PART *obj = part->work;
    ((void (*)(M709_PART *, HU3D_MODEL *, HU3D_PARTICLE *, float (*)[4]))obj->listener.vtbl[5])(obj, model, part, mtx);
}

/* Effect B: move the sparks, grow and whiten them as they fade. */
void fn_1_36D0(M709_EFFECT *obj, HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = part->data;
    HU3D_PARTICLE_DATA *end;

    for (end = part->data + part->maxCnt; data != end; data++) {
        PSVECAdd(&data->pos, &data->vel, &data->pos);
        data->color.a -= 2;
        data->scale += 0.01f;
        if (data->color.b < 0xFF) {
            data->color.b++;
        }
        if (data->color.a < 0xA2) {
            PSVECScale(&data->vel, &data->vel, 0.95f);
        }
        if (data->color.a < 2) {
            obj->base.done = TRUE;
        }
    }
    DCStoreRangeNoSync(part->data, part->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

/* Effect C: particles thrown up and out from a point that fade out. */
M709_EFFECT *fn_1_37CC(M709_EFFECT *obj, ANIMDATA *anim, HuVecF *pos, s16 max, float scale, float spread, s32 fade)
{
    s16 model;
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *end;
    s32 i;

    M709_PartInit(&obj->base, anim, pos, max);
    obj->base.listener.vtbl = lbl_1_data_454;
    model = obj->base.model;
    obj->base.part = Hu3DData[model].hookData;
    obj->base.part->work = obj;
    obj->max = max;
    Hu3DParticleHookSet(model, fn_1_4144);
    Hu3DParticleBlendModeSet(model, 0);
    Hu3DModelLayerSet(model, 5);
    Hu3DModelPosSet(model, pos->x, pos->y, pos->z);
    Hu3DModelRotSet(model, 20.0f, 20.0f, 0.0f);
    obj->base.unk1C.x = 0.0f;
    obj->base.unk1C.y = 0.0f;
    obj->base.unk1C.z = 0.0f;
    obj->base.time = 0.0f;
    obj->base.frame = 0;
    obj->base.unk34 = 0;
    obj->scale = scale;
    obj->spread = spread;
    obj->fade = fade;
    data = obj->base.part->data;
    end = obj->base.part->data + obj->base.part->maxCnt;
    for (i = 0; data != end; data++, i++) {
        ((void (*)(M709_EFFECT *, HU3D_PARTICLE_DATA *))obj->base.listener.vtbl[4])(obj, data);
    }
    M709_SETSTATE(obj, lbl_1_data_400);
    return obj;
}

/* Effect C destructor. */
M709_EFFECT *fn_1_3A6C(M709_EFFECT *obj, s16 del)
{
    if (obj) {
        obj->base.listener.vtbl = lbl_1_data_454;
        if (obj) {
            M709_PartFini(&obj->base);
        }
        if (del > 0) {
            fn_1_1E8D0(obj);
        }
    }
    return obj;
}

/* Effect C: start one particle, thrown mostly upward, in one of three colors. */
void fn_1_3AF8(M709_EFFECT *obj, HU3D_PARTICLE_DATA *data)
{
    float z;
    float y;
    float x;
    float vz;
    float vy;
    float vx;
    HuVecF vel;
    const GXColor *color;

    data->time = 0;
    data->parManId = 0;
    z = fn_1_307CC(-5.0f, 5.0f);
    y = fn_1_307CC(-5.0f, 5.0f);
    x = fn_1_307CC(-5.0f, 5.0f);
    data->pos.x = x;
    data->pos.y = y;
    data->pos.z = z;
    vz = 0.016666666666666666 * fn_1_307CC(-(100.0f * (obj->spread * 0.5f)), 100.0f * (obj->spread * 0.5f));
    vy = 0.016666666666666666 * fn_1_307CC(-(100.0f * obj->spread), 100.0f * (2.0f * obj->spread));
    vx = 0.016666666666666666 * fn_1_307CC(-(100.0f * (obj->spread * 0.5f)), 100.0f * (obj->spread * 0.5f));
    vel.x = vx;
    vel.y = vy;
    vel.z = vz;
    if (vel.x >= 0.0f && vel.x <= 1.0) {
        vel.x += 2.0;
    }
    if (vel.x < 0.0f && vel.x >= -1.0) {
        vel.x -= 2.0;
    }
    if (vel.y >= 0.0f && vel.y <= 1.0) {
        vel.y += 2.0;
    }
    if (vel.y < 0.0f && vel.y >= -1.0) {
        vel.y -= 2.0;
    }
    if (vel.z >= 0.0f && vel.z <= 1.0) {
        vel.z += 2.0;
    }
    if (vel.z < 0.0f && vel.z >= -1.0) {
        vel.z -= 2.0;
    }
    data->vel = vel;
    color = &lbl_1_rodata_62C[fn_1_306E8() % 3];
    data->color.r = color->r;
    data->color.g = color->g;
    data->color.b = color->b;
    data->color.a = color->a;
    data->scale = 100.0f * obj->scale;
    data->zRot = 0.017453292f * fn_1_30794(360.0f);
}

/* Effect C update: once every particle is spent, delete it. */
void fn_1_40BC(M709_EFFECT *obj)
{
    if (fn_1_1E688(&obj->state)) {
        M709_CALLPTMF1(obj->state, obj);
    }
    if (obj->base.unk34 == obj->max) {
        M709_EFFECT *self = obj;
        if (self) {
            ((void *(*)(void *, s16))self->base.listener.vtbl[2])(self, 1);
        }
    }
}

/* Particle hook: of effect C. */
void fn_1_4144(HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx)
{
    M709_PART *obj = part->work;
    ((void (*)(M709_PART *, HU3D_MODEL *, HU3D_PARTICLE *, float (*)[4]))obj->listener.vtbl[5])(obj, model, part, mtx);
}

/* Effect C: move the particles, slow them as they fade and count the spent ones. */
void fn_1_41A0(M709_EFFECT *obj, HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = part->data;
    HU3D_PARTICLE_DATA *end;

    for (end = part->data + part->maxCnt; data != end; data++) {
        if (data->time == 0) {
            PSVECAdd(&data->pos, &data->vel, &data->pos);
            data->color.a -= obj->fade;
            if (data->color.a < 0xA2) {
                PSVECScale(&data->vel, &data->vel, 0.96f);
            }
            if (data->color.a <= obj->fade) {
                data->time = 1;
                obj->base.unk34++;
            }
        }
    }
    DCStoreRangeNoSync(part->data, part->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

/* Effect D: bubbles that rise from a spot, swell to a size, then shrink away. */
M709_EFFECT *fn_1_4290(M709_EFFECT *obj, ANIMDATA *anim, HuVecF *pos, s16 max, float scale)
{
    s16 model;
    float size;
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *end;
    s32 i;

    M709_PartInit(&obj->base, anim, pos, max);
    obj->base.listener.vtbl = lbl_1_data_43C;
    model = obj->base.model;
    obj->base.part = Hu3DData[model].hookData;
    obj->base.part->work = obj;
    obj->max = max;
    Hu3DParticleHookSet(model, fn_1_47C4);
    Hu3DParticleBlendModeSet(model, 1);
    Hu3DModelLayerSet(model, 5);
    Hu3DModelPosSet(model, pos->x, pos->y, pos->z);
    Hu3DModelRotSet(model, 10.0f, 0.0f, 0.0f);
    obj->base.time = 0.0f;
    obj->base.frame = 0;
    obj->base.unk34 = 0;
    size = 100.0f * scale;
    obj->scale = size;
    data = obj->base.part->data;
    end = obj->base.part->data + obj->base.part->maxCnt;
    for (i = 0; data != end; data++, i++) {
        ((void (*)(M709_EFFECT *, HU3D_PARTICLE_DATA *))obj->base.listener.vtbl[4])(obj, data);
    }
    M709_SETSTATE(obj, lbl_1_data_40C);
    return obj;
}

/* Effect D destructor. */
M709_EFFECT *fn_1_4508(M709_EFFECT *obj, s16 del)
{
    if (obj) {
        obj->base.listener.vtbl = lbl_1_data_43C;
        if (obj) {
            M709_PartFini(&obj->base);
        }
        if (del > 0) {
            fn_1_1E8D0(obj);
        }
    }
    return obj;
}

/* Effect D: start one bubble around the spot, rising. */
void fn_1_4594(M709_EFFECT *obj, HU3D_PARTICLE_DATA *data)
{
    float z;
    float y;
    float x;
    float speed;
    const GXColor *color;

    data->time = 0;
    data->parManId = 0;
    z = fn_1_307CC(-50.0f, 50.0f);
    y = fn_1_307CC(-50.0f, 50.0f);
    x = fn_1_307CC(-50.0f, 50.0f);
    data->pos.x = x;
    data->pos.y = y;
    data->pos.z = z;
    speed = 3.3333333333333335;
    data->vel.x = 0.0f;
    data->vel.y = speed;
    data->vel.z = 0.0f;
    color = &lbl_1_rodata_640[fn_1_306E8() % 4];
    data->color.r = color->r;
    data->color.g = color->g;
    data->color.b = color->b;
    data->color.a = color->a;
    data->scale = 5.0f;
    data->zRot = 0.017453292f * fn_1_30794(360.0f);
}

/* Effect D update: delete it once every bubble is gone. */
void fn_1_473C(M709_EFFECT *obj)
{
    if (fn_1_1E688(&obj->state)) {
        M709_CALLPTMF1(obj->state, obj);
    }
    if (obj->base.unk34 >= obj->max) {
        M709_EFFECT *self = obj;
        if (self) {
            ((void *(*)(void *, s16))self->base.listener.vtbl[2])(self, 1);
        }
    }
}

/* Particle hook: of effect D. */
void fn_1_47C4(HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx)
{
    M709_PART *obj = part->work;
    ((void (*)(M709_PART *, HU3D_MODEL *, HU3D_PARTICLE *, float (*)[4]))obj->listener.vtbl[5])(obj, model, part, mtx);
}

/* Effect D: raise the bubbles, swell each to the full size, then shrink it away. */
void fn_1_4820(M709_EFFECT *obj, HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = part->data;
    HU3D_PARTICLE_DATA *end;

    for (end = part->data + part->maxCnt; data != end; data++) {
        if (data->time <= 1) {
            data->pos.y += data->vel.y;
        }
        if (data->time == 0) {
            data->scale += 1.0;
            if (data->scale >= obj->scale) {
                data->time = 1;
            }
        }
        if (data->time == 1) {
            data->scale -= 1.0;
            if (data->scale <= 1.0) {
                data->time = 2;
                data->color.a = 0;
                obj->base.unk34++;
            }
        }
    }
    DCStoreRangeNoSync(part->data, part->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

/* Effect E: a ring of sparkles around a point, in a color pair, on a given layer. */
M709_SPARKLE *fn_1_4958(M709_SPARKLE *obj, ANIMDATA *anim, HuVecF *pos, s16 max, s32 layer, s32 unk7C, float life, s32 color)
{
    s16 model;
    float rot;
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *end;
    s32 i;

    M709_PartInit(&obj->base.base, anim, pos, max);
    obj->base.base.listener.vtbl = lbl_1_data_424;
    obj->time = 0.0f;
    obj->life = life;
    obj->unk7C = unk7C;
    obj->left = max;
    obj->color = color;
    obj->done = FALSE;
    model = obj->base.base.model;
    obj->base.base.part = Hu3DData[model].hookData;
    obj->base.base.part->work = obj;
    Hu3DParticleHookSet(model, fn_1_5128);
    Hu3DParticleBlendModeSet(model, 1);
    Hu3DModelAttrSet(model, 1);
    Hu3DModelLayerSet(model, layer);
    Hu3DModelPosSet(model, pos->x, pos->y, pos->z);
    rot = fn_1_307CC(0.0f, 360.0f);
    Hu3DModelRotSet(model, 20.0f, rot, 0.0f);
    Hu3DModelCameraSet(model, 1);
    data = obj->base.base.part->data;
    end = obj->base.base.part->data + obj->base.base.part->maxCnt;
    for (i = 0; data != end; data++, i++) {
        fn_1_4C58(obj, data, model, i, obj->color);
    }
    obj->base.base.unk1C.x = 0.0f;
    obj->base.base.unk1C.y = 0.0f;
    obj->base.base.unk1C.z = 0.0f;
    obj->base.base.time = 0.0f;
    obj->base.base.frame = 0;
    obj->base.base.unk34 = 0;
    M709_SETSTATE(&obj->base, lbl_1_data_418);
    return obj;
}

/* Effect E: place sparkle n on its ring (the first 36 on the inner ring, 10 degrees apart; the
   rest on the outer ring, 30 apart), hidden until the effect shows. */
void fn_1_4C58(M709_SPARKLE *obj, HU3D_PARTICLE_DATA *data, s16 model, u8 n, s32 color)
{
    u8 i = n;

    Hu3DModelAttrReset(model, 1);
    data->time = i;
    data->parManId = 0;
    if (data->time <= 35) {
        data->accel.y = i * 10;
        data->accel.x = 50.0f;
        data->pos.x = data->accel.x * cos((M_PI * data->accel.y) / 180.0);
        data->pos.y = 0.0f;
        data->pos.z = data->accel.x * sin((M_PI * data->accel.y) / 180.0);
        data->color.r = lbl_1_rodata_660[color - 1][0].r;
        data->color.g = lbl_1_rodata_660[color - 1][0].g;
        data->color.b = lbl_1_rodata_660[color - 1][0].b;
        data->color.a = lbl_1_rodata_660[color - 1][0].a;
        data->scale = 50.0f;
        data->zRot = 0.017453292f * fn_1_30794(360.0f);
    }
    else {
        data->vel.x = fn_1_307CC(34.0f, 68.0f);
        data->vel.y = 0.0f;
        data->accel.x = 50.0f;
        data->accel.y = (i - 36) * 30;
        data->pos.x = data->accel.x * cos((M_PI * data->accel.y) / 180.0);
        data->pos.y = 0.0f;
        data->pos.z = data->accel.x * sin((M_PI * data->accel.y) / 180.0);
        data->color.r = lbl_1_rodata_660[color - 1][1].r;
        data->color.g = lbl_1_rodata_660[color - 1][1].g;
        data->color.b = lbl_1_rodata_660[color - 1][1].b;
        data->color.a = lbl_1_rodata_660[color - 1][1].a;
        data->scale = 50.0f;
    }
    data->vel.z = 0.0f;
    i++;
    if (i >= 48) {
        i = 0;
    }
}

/* Effect E destructor. */
M709_SPARKLE *fn_1_4FCC(M709_SPARKLE *obj, s16 del)
{
    if (obj) {
        obj->base.base.listener.vtbl = lbl_1_data_424;
        if (obj) {
            M709_PartFini(&obj->base.base);
        }
        if (del > 0) {
            fn_1_1E8D0(obj);
        }
    }
    return obj;
}

/* Effect E update: show the sparkles once its time has come, delete it when none are left. */
void fn_1_5058(M709_SPARKLE *obj)
{
    if (fn_1_1E688(&obj->base.state)) {
        M709_CALLPTMF1(obj->base.state, obj);
    }
    if (obj->left == 0) {
        M709_SPARKLE *self = obj;
        if (self) {
            ((void *(*)(void *, s16))self->base.base.listener.vtbl[2])(self, 1);
        }
    }
    obj->base.base.unk34++;
    obj->time += 0.016666666666666666;
    if (obj->life <= obj->time) {
        obj->done = TRUE;
        Hu3DModelAttrReset(obj->base.base.model, 1);
    }
}

/* Particle hook: of effect E. */
void fn_1_5128(HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx)
{
    M709_PART *obj = part->work;
    ((void (*)(M709_PART *, HU3D_MODEL *, HU3D_PARTICLE *, float (*)[4]))obj->listener.vtbl[5])(obj, model, part, mtx);
}

/* Effect E: once shown, move the inner and outer ring sparkles. */
void fn_1_5184(M709_SPARKLE *obj, HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = part->data;
    HU3D_PARTICLE_DATA *end = part->data + part->maxCnt;

    if (obj->done == TRUE) {
        for (; data != end; data++) {
            if (data->time <= 35) {
                fn_1_5230(obj, data);
            }
            else {
                fn_1_53B4(obj, data);
            }
        }
    }
    DCStoreRangeNoSync(part->data, part->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

/* An inner ring sparkle: it fades as the ring grows to its full radius, turning as it goes. */
void fn_1_5230(M709_SPARKLE *obj, HU3D_PARTICLE_DATA *data)
{
    if (1.0f != data->vel.z) {
        if (data->parManId == 0) {
            if (data->color.a >= 1) {
                data->color.a--;
            }
            if (data->accel.x <= 400.0f) {
                data->accel.x += 10.0f;
            }
            else if (0.0f == data->vel.z) {
                data->color.a = 0;
                data->vel.z = 1.0f;
                obj->left--;
            }
        }
        if (data->accel.y >= 360.0f) {
            data->accel.y = 0.0f;
        }
        data->pos.x = data->accel.x * cos((M_PI * data->accel.y) / 180.0);
        data->pos.z = data->accel.x * sin((M_PI * data->accel.y) / 180.0);
    }
}

/* An outer ring sparkle: it brightens to its peak, then fades, pulsing in size as the ring grows. */
void fn_1_53B4(M709_SPARKLE *obj, HU3D_PARTICLE_DATA *data)
{
    if (1.0f != data->vel.z) {
        if (0.0f == data->vel.y) {
            data->color.a += 8;
            if (data->color.a >= data->vel.x) {
                data->vel.y = 1.0f;
            }
        }
        else if (1.0f == data->vel.y) {
            data->color.a -= 2;
            if (data->color.a <= 2) {
                data->vel.z = 1.0f;
                data->color.a = 0;
                obj->left--;
            }
        }
        if (data->accel.x <= 400.0f) {
            data->accel.x += 4.0f;
        }
        if (data->parManId == 0) {
            data->scale += 20.0f;
            if (data->scale >= 100.0f) {
                data->parManId = 1;
            }
        }
        if (data->parManId == 1) {
            data->scale -= 20.0f;
            if (data->scale <= 50.0f) {
                data->parManId = 0;
            }
        }
        data->pos.x = data->accel.x * cos((M_PI * data->accel.y) / 180.0);
        data->pos.z = data->accel.x * sin((M_PI * data->accel.y) / 180.0);
    }
}

/* The particle part base: empty virtual functions. */
void fn_1_55F4(M709_PART *obj)
{
}

void fn_1_55F8(M709_PART *obj)
{
}

void fn_1_55FC(M709_PART *obj)
{
}

void fn_1_5600(void)
{
    lbl_1_bss_18 = fn_1_2100(60);
    lbl_1_bss_1C = 0.272406936f;
    lbl_1_data_280[0].x = 0.0f;
    lbl_1_data_280[0].y = 0.0f;
    lbl_1_data_280[0].z = 3400.0f;
    lbl_1_data_280[1].x = 0.0f;
    lbl_1_data_280[1].y = 0.0f;
    lbl_1_data_280[1].z = 3400.0f;
    lbl_1_data_280[2].x = 0.0f;
    lbl_1_data_280[2].y = 0.0f;
    lbl_1_data_280[2].z = 3400.0f;
    lbl_1_data_280[3].x = 0.0f;
    lbl_1_data_280[3].y = 0.0f;
    lbl_1_data_280[3].z = 3400.0f;
    lbl_1_data_2B0[0].x = 0.0f;
    lbl_1_data_2B0[0].y = 0.0f;
    lbl_1_data_2B0[0].z = 1600.0f;
    lbl_1_data_2B0[1].x = -1000.0f;
    lbl_1_data_2B0[1].y = 0.0f;
    lbl_1_data_2B0[1].z = 2400.0f;
    lbl_1_data_2B0[2].x = -500.0f;
    lbl_1_data_2B0[2].y = 0.0f;
    lbl_1_data_2B0[2].z = -700.0f;
    lbl_1_data_2B0[3].x = 1000.0f;
    lbl_1_data_2B0[3].y = 0.0f;
    lbl_1_data_2B0[3].z = 2600.0f;
    lbl_1_data_2B0[4].x = 1000.0f;
    lbl_1_data_2B0[4].y = 0.0f;
    lbl_1_data_2B0[4].z = -400.0f;
    lbl_1_data_2B0[5].x = 1500.0f;
    lbl_1_data_2B0[5].y = 0.0f;
    lbl_1_data_2B0[5].z = -2100.0f;
    lbl_1_data_2B0[6].x = 500.0f;
    lbl_1_data_2B0[6].y = 0.0f;
    lbl_1_data_2B0[6].z = 700.0f;
    lbl_1_data_2B0[7].x = -2000.0f;
    lbl_1_data_2B0[7].y = 0.0f;
    lbl_1_data_2B0[7].z = -2200.0f;
    lbl_1_data_310[0].x = -2000.0f;
    lbl_1_data_310[0].y = 0.0f;
    lbl_1_data_310[0].z = 2500.0f;
    lbl_1_data_310[1].x = 1500.0f;
    lbl_1_data_310[1].y = 0.0f;
    lbl_1_data_310[1].z = 2300.0f;
    lbl_1_data_310[2].x = 1000.0f;
    lbl_1_data_310[2].y = 0.0f;
    lbl_1_data_310[2].z = 1400.0f;
    lbl_1_data_310[3].x = -2000.0f;
    lbl_1_data_310[3].y = 0.0f;
    lbl_1_data_310[3].z = 350.0f;
    lbl_1_data_310[4].x = -1000.0f;
    lbl_1_data_310[4].y = 0.0f;
    lbl_1_data_310[4].z = 350.0f;
    lbl_1_data_310[5].x = 1500.0f;
    lbl_1_data_310[5].y = 0.0f;
    lbl_1_data_310[5].z = 1100.0f;
    lbl_1_data_310[6].x = 2000.0f;
    lbl_1_data_310[6].y = 0.0f;
    lbl_1_data_310[6].z = 600.0f;
    lbl_1_data_310[7].x = -2000.0f;
    lbl_1_data_310[7].y = 0.0f;
    lbl_1_data_310[7].z = -550.0f;
    lbl_1_data_310[8].x = -1000.0f;
    lbl_1_data_310[8].y = 0.0f;
    lbl_1_data_310[8].z = -350.0f;
    lbl_1_data_310[9].x = 0.0f;
    lbl_1_data_310[9].y = 0.0f;
    lbl_1_data_310[9].z = -350.0f;
    lbl_1_data_310[10].x = 1000.0f;
    lbl_1_data_310[10].y = 0.0f;
    lbl_1_data_310[10].z = -1000.0f;
    lbl_1_data_310[11].x = 2000.0f;
    lbl_1_data_310[11].y = 0.0f;
    lbl_1_data_310[11].z = -1400.0f;
    lbl_1_data_310[12].x = -2000.0f;
    lbl_1_data_310[12].y = 0.0f;
    lbl_1_data_310[12].z = -1500.0f;
    lbl_1_data_310[13].x = -1000.0f;
    lbl_1_data_310[13].y = 0.0f;
    lbl_1_data_310[13].z = -1500.0f;
    lbl_1_data_310[14].x = -1000.0f;
    lbl_1_data_310[14].y = 0.0f;
    lbl_1_data_310[14].z = -2600.0f;
    lbl_1_data_310[15].x = 0.0f;
    lbl_1_data_310[15].y = 0.0f;
    lbl_1_data_310[15].z = -2600.0f;
    lbl_1_data_310[16].x = 2000.0f;
    lbl_1_data_310[16].y = 0.0f;
    lbl_1_data_310[16].z = -2600.0f;
}


/* Load and lock a sprite animation. */
ANIMDATA *fn_1_5E70(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(anim);
    return anim;
}

/* Load the six effect textures into the cache. */
M709_VECTOR *fn_1_5EBC(M709_VECTOR *cache)
{
    s32 i;
    lbl_1_bss_20 = cache;
    M709_VecInit(cache);
    for (i = 0; i < 6; i++) {
        u32 dataNum = lbl_1_rodata_730[i];
        ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
        HuSprAnimLock(anim);
        {
            ANIMDATA *item = anim;
            fn_1_64F8(cache, M709_VecEnd(cache), 1, (u32 *)&item);
        }
    }
    return cache;
}

/* Vector destructor. */
M709_VECTOR *fn_1_5F98(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M709_VecData(vec)) {
            M709_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

/* Vector destructor. */
M709_VECTOR *fn_1_602C(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M709_VecData(vec)) {
            M709_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

/* Destructor of the effect texture cache. */
M709_VECTOR *fn_1_60B8(M709_VECTOR *cache, s16 del)
{
    if (cache) {
        if (cache && cache && cache && M709_VecData(cache)) {
            M709_VecFree(cache);
        }
        if (cache) {
            lbl_1_bss_20 = NULL;
        }
        if (del > 0) {
            fn_1_1E8D0(cache);
        }
    }
    return cache;
}

/* Spawn effect A with the first effect texture. */
void fn_1_616C(M709_VECTOR *cache, HuVecF *pos, s16 max, float scale, float spread, s32 fade)
{
    M709_EFFECT *obj = fn_1_1E7D0(sizeof(M709_EFFECT));
    if (obj) {
        ANIMDATA **anims = (ANIMDATA **)cache->data;
        ANIMDATA **at = &anims[0];
        obj = fn_1_22DC(obj, *at, pos, max, scale, spread, fade);
    }
}

/* Spawn effect B with the second effect texture. */
void fn_1_6208(M709_VECTOR *cache, HuVecF *pos, s16 max, float scale, float spread)
{
    M709_EFFECT *obj = fn_1_1E7D0(sizeof(M709_EFFECT));
    if (obj) {
        ANIMDATA **anims = (ANIMDATA **)cache->data;
        ANIMDATA **at = &anims[1];
        obj = fn_1_2D4C(obj, *at, pos, max, scale, spread);
    }
}

/* Spawn effect C with the first effect texture. */
void fn_1_62A0(M709_VECTOR *cache, HuVecF *pos, s16 max, float scale, float spread, s32 fade)
{
    M709_EFFECT *obj = fn_1_1E7D0(sizeof(M709_EFFECT));
    if (obj) {
        ANIMDATA **anims = (ANIMDATA **)cache->data;
        ANIMDATA **at = &anims[0];
        obj = fn_1_37CC(obj, *at, pos, max, scale, spread, fade);
    }
}

/* Spawn effect D with the fifth effect texture. */
void fn_1_633C(M709_VECTOR *cache, HuVecF *pos, s16 max, float scale)
{
    M709_EFFECT *obj = fn_1_1E7D0(sizeof(M709_EFFECT));
    if (obj) {
        ANIMDATA **anims = (ANIMDATA **)cache->data;
        ANIMDATA **at = &anims[4];
        obj = fn_1_4290(obj, *at, pos, max, scale);
    }
}

/* Spawn effect E with the sixth effect texture. */
void fn_1_63CC(M709_VECTOR *cache, HuVecF *pos, s16 max, s32 layer, s32 unk7C, float life, s32 color)
{
    M709_SPARKLE *obj = fn_1_1E7D0(sizeof(M709_SPARKLE));
    if (obj) {
        ANIMDATA **anims = (ANIMDATA **)cache->data;
        ANIMDATA **at = &anims[5];
        obj = fn_1_4958(obj, *at, pos, max, layer, unk7C, life, color);
    }
}

/* Vector destructor. */
M709_VECTOR *fn_1_6474(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M709_VecData(vec)) {
            M709_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

/* Insert num words at pos (std::vector<u32>::insert). */
void fn_1_64F8(M709_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M709_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}

/* Destructor of the effect texture cache holder. */
M709_VECTOR *fn_1_68B0(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        lbl_1_bss_20 = NULL;
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

/* Load a sprite animation. */
ANIMDATA *fn_1_690C(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    return anim;
}

/* The stage lists: two vectors. */
M709_STAGE *fn_1_6950(M709_STAGE *stage)
{
    lbl_1_bss_3C = stage;
    M709_VecInit(&stage->a);
    M709_VecInit(&stage->models);
    return stage;
}

/* Vector destructor. */
M709_VECTOR *fn_1_69C8(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M709_VecData(vec)) {
            M709_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

/* Vector destructor. */
M709_VECTOR *fn_1_6A5C(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M709_VecData(vec)) {
            M709_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

/* Vector destructor. */
M709_VECTOR *fn_1_6AE8(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M709_VecData(vec)) {
            M709_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

/* Vector destructor. */
M709_VECTOR *fn_1_6B7C(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M709_VecData(vec)) {
            M709_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

/* Destructor of the stage lists. */
M709_STAGE *fn_1_6C08(M709_STAGE *stage, s16 del)
{
    if (stage) {
        if (&stage->models && &stage->models && &stage->models && M709_VecData(&stage->models)) {
            M709_VecFree(&stage->models);
        }
        if (stage && stage && stage && M709_VecData(&stage->a)) {
            M709_VecFree(&stage->a);
        }
        if (stage) {
            lbl_1_bss_3C = NULL;
        }
        if (del > 0) {
            fn_1_1E8D0(stage);
        }
    }
    return stage;
}

/* Make the camera director. */
void fn_1_6CF0(M709_STAGE *stage)
{
    void *obj = fn_1_1E7D0(0xE4);
    if (obj) {
        obj = fn_1_1568C(obj);
    }
}

/* Make the door maze's display. */
void fn_1_6D34(M709_STAGE *stage)
{
    void *obj = fn_1_1E7D0(0x4E4);
    if (obj) {
        obj = fn_1_D12C(obj);
    }
}

/* Make the four players. */
void fn_1_6D78(M709_STAGE *stage)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        void *obj = fn_1_1E7D0(0xBC);
        if (obj) {
            obj = fn_1_114D0(obj, i);
        }
    }
}

/* Make the stage model holder. */
void fn_1_6DDC(M709_STAGE *stage)
{
    void *obj = fn_1_1E7D0(0x20);
    if (obj) {
        obj = fn_1_1824C(obj);
    }
}

/* Make the timer. */
void fn_1_6E20(M709_STAGE *stage)
{
    void *obj = fn_1_1E7D0(0x2C);
    if (obj) {
        obj = fn_1_1682C(obj);
    }
}

/* Make the score display. */
void fn_1_6E64(M709_STAGE *stage)
{
    void *obj = fn_1_1E7D0(0xB4);
    if (obj) {
        obj = fn_1_B940(obj);
    }
}

/* Destructor of the stage holder. */
M709_VECTOR *fn_1_6EA8(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        lbl_1_bss_3C = NULL;
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

void fn_1_6F04(void)
{
    lbl_1_bss_28 = fn_1_2100(60);
    lbl_1_bss_2C = 0.272406936f;
    lbl_1_data_4F0[0].x = 0.0f;
    lbl_1_data_4F0[0].y = 0.0f;
    lbl_1_data_4F0[0].z = 3400.0f;
    lbl_1_data_4F0[1].x = 0.0f;
    lbl_1_data_4F0[1].y = 0.0f;
    lbl_1_data_4F0[1].z = 3400.0f;
    lbl_1_data_4F0[2].x = 0.0f;
    lbl_1_data_4F0[2].y = 0.0f;
    lbl_1_data_4F0[2].z = 3400.0f;
    lbl_1_data_4F0[3].x = 0.0f;
    lbl_1_data_4F0[3].y = 0.0f;
    lbl_1_data_4F0[3].z = 3400.0f;
    lbl_1_data_520[0].x = 0.0f;
    lbl_1_data_520[0].y = 0.0f;
    lbl_1_data_520[0].z = 1600.0f;
    lbl_1_data_520[1].x = -1000.0f;
    lbl_1_data_520[1].y = 0.0f;
    lbl_1_data_520[1].z = 2400.0f;
    lbl_1_data_520[2].x = -500.0f;
    lbl_1_data_520[2].y = 0.0f;
    lbl_1_data_520[2].z = -700.0f;
    lbl_1_data_520[3].x = 1000.0f;
    lbl_1_data_520[3].y = 0.0f;
    lbl_1_data_520[3].z = 2600.0f;
    lbl_1_data_520[4].x = 1000.0f;
    lbl_1_data_520[4].y = 0.0f;
    lbl_1_data_520[4].z = -400.0f;
    lbl_1_data_520[5].x = 1500.0f;
    lbl_1_data_520[5].y = 0.0f;
    lbl_1_data_520[5].z = -2100.0f;
    lbl_1_data_520[6].x = 500.0f;
    lbl_1_data_520[6].y = 0.0f;
    lbl_1_data_520[6].z = 700.0f;
    lbl_1_data_520[7].x = -2000.0f;
    lbl_1_data_520[7].y = 0.0f;
    lbl_1_data_520[7].z = -2200.0f;
    lbl_1_data_580[0] = -2000.0f;
    lbl_1_data_580[1] = 0.0f;
    lbl_1_data_580[2] = 2500.0f;
    lbl_1_data_580[3] = 1500.0f;
    lbl_1_data_580[4] = 0.0f;
    lbl_1_data_580[5] = 2300.0f;
    lbl_1_data_580[6] = 1000.0f;
    lbl_1_data_580[7] = 0.0f;
    lbl_1_data_580[8] = 1400.0f;
    lbl_1_data_580[9] = -2000.0f;
    lbl_1_data_580[10] = 0.0f;
    lbl_1_data_580[11] = 350.0f;
    lbl_1_data_580[12] = -1000.0f;
    lbl_1_data_580[13] = 0.0f;
    lbl_1_data_580[14] = 350.0f;
    lbl_1_data_580[15] = 1500.0f;
    lbl_1_data_580[16] = 0.0f;
    lbl_1_data_580[17] = 1100.0f;
    lbl_1_data_580[18] = 2000.0f;
    lbl_1_data_580[19] = 0.0f;
    lbl_1_data_580[20] = 600.0f;
    lbl_1_data_580[21] = -2000.0f;
    lbl_1_data_580[22] = 0.0f;
    lbl_1_data_580[23] = -550.0f;
    lbl_1_data_580[24] = -1000.0f;
    lbl_1_data_580[25] = 0.0f;
    lbl_1_data_580[26] = -350.0f;
    lbl_1_data_580[27] = 0.0f;
    lbl_1_data_580[28] = 0.0f;
    lbl_1_data_580[29] = -350.0f;
    lbl_1_data_580[30] = 1000.0f;
    lbl_1_data_580[31] = 0.0f;
    lbl_1_data_580[32] = -1000.0f;
    lbl_1_data_580[33] = 2000.0f;
    lbl_1_data_580[34] = 0.0f;
    lbl_1_data_580[35] = -1400.0f;
    lbl_1_data_580[36] = -2000.0f;
    lbl_1_data_580[37] = 0.0f;
    lbl_1_data_580[38] = -1500.0f;
    lbl_1_data_580[39] = -1000.0f;
    lbl_1_data_580[40] = 0.0f;
    lbl_1_data_580[41] = -1500.0f;
    lbl_1_data_580[42] = -1000.0f;
    lbl_1_data_580[43] = 0.0f;
    lbl_1_data_580[44] = -2600.0f;
    lbl_1_data_580[45] = 0.0f;
    lbl_1_data_580[46] = 0.0f;
    lbl_1_data_580[47] = -2600.0f;
    lbl_1_data_580[48] = 2000.0f;
    lbl_1_data_580[49] = 0.0f;
    lbl_1_data_580[50] = -2600.0f;
}


/* The minigame object: the core, its script thread, an event receiver and the scene. */
M709_GAME *fn_1_7774(M709_GAME *game)
{
    M709_SCENE *scene;
    M709_SCENE *made;
    M709_SCENE *tmp;
    s32 i;

    fn_1_2BEC8(&game->core);
    fn_1_31358(&game->thread, 0x8000);
    fn_1_24590(&game->recv);
    game->core.vtbl = lbl_1_data_7AC;
    game->thread.vtbl = lbl_1_data_7AC + 6;
    game->recv.vtbl = lbl_1_data_7AC + 10;
    game->unk36C = 0;
    scene = fn_1_1E7D0(sizeof(M709_SCENE));
    if (scene) {
        made = scene;
        fn_1_23E64(made);
        fn_1_28F94(&made->man);
        fn_1_6950(&made->stage);
        tmp = made;
        scene = tmp;
    }
    game->scene = scene;
    fn_1_24698(&game->recv, 0);
    fn_1_19664(3);
    for (i = 0; i < 4; i++) {
        fn_1_19604(lbl_1_rodata_A18[i], 0x30, 0x50, 1.2f);
    }
    return game;
}

/* Minigame object destructor. */
M709_GAME *fn_1_7894(M709_GAME *game, s16 del)
{
    M709_SCENE *scene;

    if (game) {
        game->core.vtbl = lbl_1_data_7AC;
        game->thread.vtbl = lbl_1_data_7AC + 6;
        game->recv.vtbl = lbl_1_data_7AC + 10;
        if (&game->scene) {
            scene = game->scene;
            if (scene) {
                fn_1_6C08(&scene->stage, -1);
                fn_1_290A4(&scene->man, -1);
                fn_1_23F38(scene, -1);
                fn_1_1E8D0(scene);
            }
        }
        fn_1_245AC(&game->recv, 0);
        fn_1_313D4(&game->thread, 0);
        fn_1_2BF4C(&game->core, 0);
        if (del > 0) {
            fn_1_1E8D0(game);
        }
    }
    return game;
}

/* Seed the random numbers and make the game's objects, then the maze world. */
void fn_1_797C(M709_GAME *game)
{
    M709_STAGE *stage;
    M709_WORLD *world;

    fn_1_306B8(OSGetTick());
    stage = lbl_1_bss_3C;
    fn_1_6CF0(stage);
    fn_1_6D34(stage);
    fn_1_6E64(stage);
    fn_1_6DDC(stage);
    fn_1_6E20(stage);
    fn_1_6D78(stage);
    world = fn_1_1E7D0(sizeof(M709_WORLD));
    if (world) {
        world = fn_1_87F4(world);
    }
}

/* The game's frame: let the script run, then the events, the objects and the actors. */
void fn_1_7A24(M709_GAME *game)
{
    fn_1_31480(&game->thread, 0);
    fn_1_2403C();
    fn_1_29558();
    MgActorExec();
}

/* The game script: wait for the wipe, show the title, count down, play until a player reaches the
   goal or time runs out, then show the result. */
void fn_1_7A60(M709_GAME *game)
{
    M709_WORLD *world = M709_World();
    s32 title;
    s32 bgm;
    s32 i;
    s32 j;
    s32 k;
    s32 n;

    title = fn_1_19584(0x539);
    fn_1_2C7E4();
    while (WipeStatGet()) {
        fn_1_31504(&game->thread, 0);
    }
    fn_1_249B0(0, 0, 0.0f);
    for (i = 0; i < fn_1_212C(4); i++) {
        fn_1_31504(&game->thread, 0);
    }
    fn_1_2C864(M709_GameThread(game));
    fn_1_249B0(0, 1, 0.0f);
    fn_1_195AC(title);
    fn_1_2C8C4(M709_GameThread(game));
    fn_1_249B0(0, 2, 0.0f);
    fn_1_2C448();
    bgm = HuAudBGMPlay(0x38);
    while (!fn_1_2C508()) {
        fn_1_31504(&game->thread, 0);
    }
    fn_1_249B0(0, 3, 0.0f);
    while (!fn_1_7DC4(game)) {
        fn_1_31504(&game->thread, 0);
    }
    fn_1_249B0(0, 5, 0.0f);
    fn_1_249B0(0, 6, 0.0f);
    HuAudSStreamFadeOut(bgm, 1000);
    fn_1_2C4A8();
    for (j = 0; j < fn_1_2134(1.0); j++) {
        fn_1_31504(&game->thread, 0);
    }
    fn_1_249B0(0, 7, 0.0f);
    while (!fn_1_2C508()) {
        fn_1_31504(&game->thread, 0);
    }
    if (world->winCount) {
        fn_1_2C864(M709_GameThread(game));
        fn_1_249B0(0, 8, 0.0f);
        fn_1_2C8C4(M709_GameThread(game));
    }
    else {
        for (k = 0; k < fn_1_2134(2.0); k++) {
            fn_1_31504(&game->thread, 0);
        }
    }
    fn_1_249B0(0, 9, 0.0f);
    if (world->winCount >= 1) {
        HuAudJinglePlay(0x68);
    }
    else {
        HuAudJinglePlay(0x6A);
    }
    fn_1_2C584();
    for (n = 0; n < lbl_1_bss_48; n++) {
        fn_1_31504(&game->thread, 0);
    }
    fn_1_2C83C();
    while (TRUE) {
        fn_1_31504(&game->thread, -1);
    }
}

/* Has the game ended? A player at the goal wins (more than one may finish together), or time is up. */
u8 fn_1_7DC4(M709_GAME *game)
{
    M709_WORLD *world = M709_World();
    M709_TIMEROBJ *timer = M709_Timer();
    u8 found = FALSE;
    s32 i;
    M709_INFO *info;

    for (i = 0; i < 4; i++) {
        info = &world->info[i];
        if (info->atGoal) {
            world->done = TRUE;
            world->winner = i;
            world->winCount++;
            info->won = TRUE;
            found = TRUE;
            fn_1_2C360(i);
        }
    }
    if (found) {
        return TRUE;
    }
    return fn_1_16A44(timer);
}

void fn_1_7E90(M709_GAME *game)
{
}

/* The game's events: nothing to do. */
void fn_1_7E94(M709_GAME *game, M709_EVMSG *msg)
{
    switch (msg->p1) {
        case 0:
            break;
    }
}

/* Destructor of the scene holder (an owner of the scene). */
M709_SCENE **fn_1_7EA8(M709_SCENE **owner, s16 del)
{
    M709_SCENE *scene;

    if (owner) {
        scene = *owner;
        if (scene) {
            fn_1_6C08(&scene->stage, -1);
            fn_1_290A4(&scene->man, -1);
            fn_1_23F38(scene, -1);
            fn_1_1E8D0(scene);
        }
        if (del > 0) {
            fn_1_1E8D0(owner);
        }
    }
    return owner;
}

void fn_1_7F34(void)
{
    lbl_1_bss_40 = 120;
    lbl_1_bss_44 = 210;
    lbl_1_bss_48 = 210;
    lbl_1_bss_4C = fn_1_2100(60);
    lbl_1_bss_50 = 0.272406936f;
    lbl_1_data_650[0].x = 0.0f;
    lbl_1_data_650[0].y = 0.0f;
    lbl_1_data_650[0].z = 3400.0f;
    lbl_1_data_650[1].x = 0.0f;
    lbl_1_data_650[1].y = 0.0f;
    lbl_1_data_650[1].z = 3400.0f;
    lbl_1_data_650[2].x = 0.0f;
    lbl_1_data_650[2].y = 0.0f;
    lbl_1_data_650[2].z = 3400.0f;
    lbl_1_data_650[3].x = 0.0f;
    lbl_1_data_650[3].y = 0.0f;
    lbl_1_data_650[3].z = 3400.0f;
    lbl_1_data_680[0].x = 0.0f;
    lbl_1_data_680[0].y = 0.0f;
    lbl_1_data_680[0].z = 1600.0f;
    lbl_1_data_680[1].x = -1000.0f;
    lbl_1_data_680[1].y = 0.0f;
    lbl_1_data_680[1].z = 2400.0f;
    lbl_1_data_680[2].x = -500.0f;
    lbl_1_data_680[2].y = 0.0f;
    lbl_1_data_680[2].z = -700.0f;
    lbl_1_data_680[3].x = 1000.0f;
    lbl_1_data_680[3].y = 0.0f;
    lbl_1_data_680[3].z = 2600.0f;
    lbl_1_data_680[4].x = 1000.0f;
    lbl_1_data_680[4].y = 0.0f;
    lbl_1_data_680[4].z = -400.0f;
    lbl_1_data_680[5].x = 1500.0f;
    lbl_1_data_680[5].y = 0.0f;
    lbl_1_data_680[5].z = -2100.0f;
    lbl_1_data_680[6].x = 500.0f;
    lbl_1_data_680[6].y = 0.0f;
    lbl_1_data_680[6].z = 700.0f;
    lbl_1_data_680[7].x = -2000.0f;
    lbl_1_data_680[7].y = 0.0f;
    lbl_1_data_680[7].z = -2200.0f;
    lbl_1_data_6E0[0].x = -2000.0f;
    lbl_1_data_6E0[0].y = 0.0f;
    lbl_1_data_6E0[0].z = 2500.0f;
    lbl_1_data_6E0[1].x = 1500.0f;
    lbl_1_data_6E0[1].y = 0.0f;
    lbl_1_data_6E0[1].z = 2300.0f;
    lbl_1_data_6E0[2].x = 1000.0f;
    lbl_1_data_6E0[2].y = 0.0f;
    lbl_1_data_6E0[2].z = 1400.0f;
    lbl_1_data_6E0[3].x = -2000.0f;
    lbl_1_data_6E0[3].y = 0.0f;
    lbl_1_data_6E0[3].z = 350.0f;
    lbl_1_data_6E0[4].x = -1000.0f;
    lbl_1_data_6E0[4].y = 0.0f;
    lbl_1_data_6E0[4].z = 350.0f;
    lbl_1_data_6E0[5].x = 1500.0f;
    lbl_1_data_6E0[5].y = 0.0f;
    lbl_1_data_6E0[5].z = 1100.0f;
    lbl_1_data_6E0[6].x = 2000.0f;
    lbl_1_data_6E0[6].y = 0.0f;
    lbl_1_data_6E0[6].z = 600.0f;
    lbl_1_data_6E0[7].x = -2000.0f;
    lbl_1_data_6E0[7].y = 0.0f;
    lbl_1_data_6E0[7].z = -550.0f;
    lbl_1_data_6E0[8].x = -1000.0f;
    lbl_1_data_6E0[8].y = 0.0f;
    lbl_1_data_6E0[8].z = -350.0f;
    lbl_1_data_6E0[9].x = 0.0f;
    lbl_1_data_6E0[9].y = 0.0f;
    lbl_1_data_6E0[9].z = -350.0f;
    lbl_1_data_6E0[10].x = 1000.0f;
    lbl_1_data_6E0[10].y = 0.0f;
    lbl_1_data_6E0[10].z = -1000.0f;
    lbl_1_data_6E0[11].x = 2000.0f;
    lbl_1_data_6E0[11].y = 0.0f;
    lbl_1_data_6E0[11].z = -1400.0f;
    lbl_1_data_6E0[12].x = -2000.0f;
    lbl_1_data_6E0[12].y = 0.0f;
    lbl_1_data_6E0[12].z = -1500.0f;
    lbl_1_data_6E0[13].x = -1000.0f;
    lbl_1_data_6E0[13].y = 0.0f;
    lbl_1_data_6E0[13].z = -1500.0f;
    lbl_1_data_6E0[14].x = -1000.0f;
    lbl_1_data_6E0[14].y = 0.0f;
    lbl_1_data_6E0[14].z = -2600.0f;
    lbl_1_data_6E0[15].x = 0.0f;
    lbl_1_data_6E0[15].y = 0.0f;
    lbl_1_data_6E0[15].z = -2600.0f;
    lbl_1_data_6E0[16].x = 2000.0f;
    lbl_1_data_6E0[16].y = 0.0f;
    lbl_1_data_6E0[16].z = -2600.0f;
}


/* The game script, called through the game's thread. */
asm void fn_1_87D4(void)
{
    nofralloc;
    subi r3, r3, 0x30;
    b fn_1_7A60
}

/* The game destructor, called through the game's thread. */
asm void fn_1_87DC(void)
{
    nofralloc;
    subi r3, r3, 0x30;
    b fn_1_7894
}

/* The game's event handler, called through its receiver. */
asm void fn_1_87E4(void)
{
    nofralloc;
    subi r3, r3, 0x368;
    b fn_1_7E94
}

/* The game destructor, called through its receiver. */
asm void fn_1_87EC(void)
{
    nofralloc;
    subi r3, r3, 0x368;
    b fn_1_7894
}

/* The maze world: the players, the four lanes and their doors. */
M709_WORLD *fn_1_87F4(M709_WORLD *world)
{
    M709_VECTOR *players;

    fn_1_28E4C(&world->listener, 7);
    players = &world->players;
    if (players) {
        players = (M709_VECTOR *)((u8 *)players - 0x10);
    }
    lbl_1_bss_8 = (M709_WORLD *)players;
    world->listener.vtbl = lbl_1_data_988;
    M709_VecInit(&world->players);
    fn_1_8B34(world);
    fn_1_9280(world);
    fn_1_A444(world);
    world->winner = 99;
    world->winCount = 0;
    world->frame = 0;
    world->done = FALSE;
    M709_SETSTATE(world, lbl_1_data_94C);
    return world;
}

/* Vector destructor. */
M709_VECTOR *fn_1_88FC(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M709_VecData(vec)) {
            M709_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

/* Vector destructor. */
M709_VECTOR *fn_1_8990(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M709_VecData(vec)) {
            M709_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

/* World destructor. */
M709_WORLD *fn_1_8A1C(M709_WORLD *world, s16 del)
{
    if (world) {
        world->listener.vtbl = lbl_1_data_988;
        if (&world->players && &world->players && &world->players && world->players.data) {
            fn_1_1E8D0(world->players.data);
        }
        if (&world->players) {
            lbl_1_bss_8 = NULL;
        }
        fn_1_28F28(&world->listener, 0);
        if (del > 0) {
            fn_1_1E8D0(world);
        }
    }
    return world;
}

/* World update (vtable slot 3 of its listener). */
void fn_1_8AF8(M709_WORLD *world)
{
    fn_1_8DE8(world);
    world->frame++;
}

/* Take the players in, each at the start of its lane. */
void fn_1_8B34(M709_WORLD *world)
{
    M709_VECTOR found;
    s32 i;
    s32 j;
    M709_INFO *info;
    M709_GPLAYER *player;

    M709_VecInit(&found);
    fn_1_29A98(1, &found);
    for (i = 0; i < 4; i++) {
        info = &world->info[i];
        player = ((M709_GPLAYER **)found.data)[i];
        info->pos = player->pos;
        info->mark.x = lbl_1_rodata_D40[0].x;
        info->mark.y = lbl_1_rodata_D40[0].y;
        info->mark.z = lbl_1_rodata_D40[0].z;
        info->won = FALSE;
        info->playerNo = player->playerNo;
        info->nodeNo = 3;
        info->prevNo = 0;
        info->unk34 = 0;
        info->atGoal = FALSE;
        fn_1_64F8(&world->players, M709_VecEnd(&world->players), 1, (u32 *)&player);
        for (j = 0; j < 16; j++) {
            world->flags[i][j] = FALSE;
        }
    }
    if (M709_VecData(&found)) {
        M709_VecFree(&found);
    }
}

/* Vector destructor. */
M709_VECTOR *fn_1_8CC8(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M709_VecData(vec)) {
            M709_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

/* Vector destructor. */
M709_VECTOR *fn_1_8D5C(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M709_VecData(vec)) {
            M709_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

/* Each frame: read where the players are and, for each, the node point it has come near. */
void fn_1_8DE8(M709_WORLD *world)
{
    M709_VECTOR found;
    s32 i;
    s32 n;
    M709_INFO *info;
    M709_GPLAYER *player;
    float dist;
    float dist2;

    M709_VecInit(&found);
    fn_1_29A98(1, &found);
    for (i = 0; i < 4; i++) {
        info = &world->info[i];
        player = ((M709_GPLAYER **)found.data)[i];
        info->pos = player->pos;
        for (n = 0; n < 45; n++) {
            dist = M709_Sqrt(PSVECSquareDistance(&info->mark, &lbl_1_rodata_D40[n]));
            if (dist >= 100.0) {
                dist2 = M709_Sqrt(PSVECSquareDistance(&info->pos, &lbl_1_rodata_D40[n]));
                if (dist2 <= 200.0) {
                    info->mark.x = lbl_1_rodata_D40[n].x;
                    info->mark.y = lbl_1_rodata_D40[n].y;
                    info->mark.z = lbl_1_rodata_D40[n].z;
                }
            }
        }
    }
    if (M709_VecData(&found)) {
        M709_VecFree(&found);
    }
}

/* The player in a given slot of the world's player list. */
M709_GPLAYER *fn_1_9230(M709_WORLD *world, u32 i)
{
    return *fn_1_AFFC(&world->players, i);
}

/* World vtable slot 3: nothing to do. */
void fn_1_9274(M709_WORLD *world)
{
}

void fn_1_9278(M709_WORLD *world)
{
}

void fn_1_927C(M709_WORLD *world)
{
}

/* Build the four lanes of the door maze: 45 nodes each from the table of positions, their links
   (up to four per node) and their kinds, then keep a copy of node i of every lane. */
void fn_1_9280(M709_WORLD *world)
{
    s32 i;
    s32 k;
    s32 j;

    for (i = 0; i < 4; i++) {
        for (k = 0; k < 45; k++) {
            world->nodes[i][k].pos.x = lbl_1_rodata_D40[k].x;
            world->nodes[i][k].pos.y = lbl_1_rodata_D40[k].y;
            world->nodes[i][k].pos.z = lbl_1_rodata_D40[k].z;
            world->nodes[i][k].id = k;
            world->nodes[i][k].wayA = -1;
            world->nodes[i][k].wayB = -1;
            world->kinds[i][k] = lbl_1_rodata_104C[k];
        }
        world->nodes[i][0].link[0].to = NULL;
        world->nodes[i][0].link[1].to = &world->nodes[i][3];
        world->nodes[i][0].link[2].to = NULL;
        world->nodes[i][0].link[3].to = NULL;
        world->nodes[i][1].link[0].to = NULL;
        world->nodes[i][1].link[1].to = &world->nodes[i][8];
        world->nodes[i][1].link[2].to = &world->nodes[i][2];
        world->nodes[i][1].link[3].to = NULL;
        world->nodes[i][2].link[0].to = &world->nodes[i][1];
        world->nodes[i][2].link[1].to = &world->nodes[i][9];
        world->nodes[i][2].link[2].to = &world->nodes[i][3];
        world->nodes[i][2].link[3].to = NULL;
        world->nodes[i][3].link[0].to = &world->nodes[i][2];
        world->nodes[i][3].link[1].to = &world->nodes[i][10];
        world->nodes[i][3].link[2].to = &world->nodes[i][4];
        world->nodes[i][3].link[3].to = NULL;
        world->nodes[i][4].link[0].to = &world->nodes[i][3];
        world->nodes[i][4].link[1].to = &world->nodes[i][6];
        world->nodes[i][4].link[2].to = &world->nodes[i][5];
        world->nodes[i][4].link[3].to = NULL;
        world->nodes[i][5].link[0].to = &world->nodes[i][4];
        world->nodes[i][5].link[1].to = &world->nodes[i][7];
        world->nodes[i][5].link[2].to = NULL;
        world->nodes[i][5].link[3].to = NULL;
        world->nodes[i][6].link[0].to = NULL;
        world->nodes[i][6].link[1].to = &world->nodes[i][11];
        world->nodes[i][6].link[2].to = &world->nodes[i][7];
        world->nodes[i][6].link[3].to = NULL;
        world->nodes[i][7].link[0].to = &world->nodes[i][6];
        world->nodes[i][7].link[1].to = &world->nodes[i][15];
        world->nodes[i][7].link[2].to = NULL;
        world->nodes[i][7].link[3].to = &world->nodes[i][5];
        world->nodes[i][8].link[0].to = NULL;
        world->nodes[i][8].link[1].to = &world->nodes[i][16];
        world->nodes[i][8].link[2].to = NULL;
        world->nodes[i][8].link[3].to = &world->nodes[i][1];
        world->nodes[i][9].link[0].to = &world->nodes[i][8];
        world->nodes[i][9].link[1].to = NULL;
        world->nodes[i][9].link[2].to = NULL;
        world->nodes[i][9].link[3].to = NULL;
        world->nodes[i][10].link[0].to = NULL;
        world->nodes[i][10].link[1].to = &world->nodes[i][13];
        world->nodes[i][10].link[2].to = &world->nodes[i][11];
        world->nodes[i][10].link[3].to = &world->nodes[i][3];
        world->nodes[i][11].link[0].to = &world->nodes[i][10];
        world->nodes[i][11].link[1].to = &world->nodes[i][14];
        world->nodes[i][11].link[2].to = NULL;
        world->nodes[i][11].link[3].to = &world->nodes[i][6];
        world->nodes[i][12].link[0].to = NULL;
        world->nodes[i][12].link[1].to = &world->nodes[i][17];
        world->nodes[i][12].link[2].to = &world->nodes[i][13];
        world->nodes[i][12].link[3].to = NULL;
        world->nodes[i][13].link[0].to = &world->nodes[i][12];
        world->nodes[i][13].link[1].to = NULL;
        world->nodes[i][13].link[2].to = NULL;
        world->nodes[i][13].link[3].to = NULL;
        world->nodes[i][14].link[0].to = NULL;
        world->nodes[i][14].link[1].to = &world->nodes[i][19];
        world->nodes[i][14].link[2].to = &world->nodes[i][15];
        world->nodes[i][14].link[3].to = NULL;
        world->nodes[i][15].link[0].to = &world->nodes[i][14];
        world->nodes[i][15].link[1].to = &world->nodes[i][24];
        world->nodes[i][15].link[2].to = NULL;
        world->nodes[i][15].link[3].to = &world->nodes[i][7];
        world->nodes[i][16].link[0].to = NULL;
        world->nodes[i][16].link[1].to = &world->nodes[i][20];
        world->nodes[i][16].link[2].to = &world->nodes[i][17];
        world->nodes[i][16].link[3].to = NULL;
        world->nodes[i][17].link[0].to = &world->nodes[i][16];
        world->nodes[i][17].link[1].to = &world->nodes[i][21];
        world->nodes[i][17].link[2].to = NULL;
        world->nodes[i][17].link[3].to = NULL;
        world->nodes[i][18].link[0].to = NULL;
        world->nodes[i][18].link[1].to = &world->nodes[i][22];
        world->nodes[i][18].link[2].to = &world->nodes[i][19];
        world->nodes[i][18].link[3].to = NULL;
        world->nodes[i][19].link[0].to = &world->nodes[i][18];
        world->nodes[i][19].link[1].to = &world->nodes[i][23];
        world->nodes[i][19].link[2].to = NULL;
        world->nodes[i][19].link[3].to = NULL;
        world->nodes[i][20].link[0].to = NULL;
        world->nodes[i][20].link[1].to = &world->nodes[i][29];
        world->nodes[i][20].link[2].to = &world->nodes[i][21];
        world->nodes[i][20].link[3].to = NULL;
        world->nodes[i][21].link[0].to = &world->nodes[i][20];
        world->nodes[i][21].link[1].to = &world->nodes[i][25];
        world->nodes[i][21].link[2].to = &world->nodes[i][22];
        world->nodes[i][21].link[3].to = NULL;
        world->nodes[i][22].link[0].to = &world->nodes[i][21];
        world->nodes[i][22].link[1].to = &world->nodes[i][26];
        world->nodes[i][22].link[2].to = &world->nodes[i][23];
        world->nodes[i][22].link[3].to = NULL;
        world->nodes[i][23].link[0].to = &world->nodes[i][22];
        world->nodes[i][23].link[1].to = &world->nodes[i][27];
        world->nodes[i][23].link[2].to = &world->nodes[i][24];
        world->nodes[i][23].link[3].to = NULL;
        world->nodes[i][24].link[0].to = &world->nodes[i][23];
        world->nodes[i][24].link[1].to = &world->nodes[i][28];
        world->nodes[i][24].link[2].to = NULL;
        world->nodes[i][24].link[3].to = NULL;
        world->nodes[i][25].link[0].to = NULL;
        world->nodes[i][25].link[1].to = &world->nodes[i][30];
        world->nodes[i][25].link[2].to = NULL;
        world->nodes[i][25].link[3].to = &world->nodes[i][21];
        world->nodes[i][26].link[0].to = &world->nodes[i][25];
        world->nodes[i][26].link[1].to = NULL;
        world->nodes[i][26].link[2].to = NULL;
        world->nodes[i][26].link[3].to = NULL;
        world->nodes[i][27].link[0].to = NULL;
        world->nodes[i][27].link[1].to = &world->nodes[i][32];
        world->nodes[i][27].link[2].to = &world->nodes[i][28];
        world->nodes[i][27].link[3].to = NULL;
        world->nodes[i][28].link[0].to = &world->nodes[i][27];
        world->nodes[i][28].link[1].to = &world->nodes[i][36];
        world->nodes[i][28].link[2].to = NULL;
        world->nodes[i][28].link[3].to = &world->nodes[i][24];
        world->nodes[i][29].link[0].to = NULL;
        world->nodes[i][29].link[1].to = &world->nodes[i][33];
        world->nodes[i][29].link[2].to = &world->nodes[i][30];
        world->nodes[i][29].link[3].to = NULL;
        world->nodes[i][30].link[0].to = &world->nodes[i][29];
        world->nodes[i][30].link[1].to = &world->nodes[i][34];
        world->nodes[i][30].link[2].to = NULL;
        world->nodes[i][30].link[3].to = NULL;
        world->nodes[i][31].link[0].to = NULL;
        world->nodes[i][31].link[1].to = &world->nodes[i][38];
        world->nodes[i][31].link[2].to = &world->nodes[i][32];
        world->nodes[i][31].link[3].to = NULL;
        world->nodes[i][32].link[0].to = &world->nodes[i][31];
        world->nodes[i][32].link[1].to = NULL;
        world->nodes[i][32].link[2].to = NULL;
        world->nodes[i][32].link[3].to = NULL;
        world->nodes[i][33].link[0].to = NULL;
        world->nodes[i][33].link[1].to = &world->nodes[i][39];
        world->nodes[i][33].link[2].to = &world->nodes[i][34];
        world->nodes[i][33].link[3].to = NULL;
        world->nodes[i][34].link[0].to = &world->nodes[i][33];
        world->nodes[i][34].link[1].to = &world->nodes[i][37];
        world->nodes[i][34].link[2].to = NULL;
        world->nodes[i][34].link[3].to = &world->nodes[i][30];
        world->nodes[i][35].link[0].to = NULL;
        world->nodes[i][35].link[1].to = &world->nodes[i][42];
        world->nodes[i][35].link[2].to = &world->nodes[i][36];
        world->nodes[i][35].link[3].to = NULL;
        world->nodes[i][36].link[0].to = &world->nodes[i][35];
        world->nodes[i][36].link[1].to = &world->nodes[i][43];
        world->nodes[i][36].link[2].to = NULL;
        world->nodes[i][36].link[3].to = NULL;
        world->nodes[i][37].link[0].to = NULL;
        world->nodes[i][37].link[1].to = &world->nodes[i][40];
        world->nodes[i][37].link[2].to = &world->nodes[i][38];
        world->nodes[i][37].link[3].to = &world->nodes[i][34];
        world->nodes[i][38].link[0].to = &world->nodes[i][37];
        world->nodes[i][38].link[1].to = &world->nodes[i][41];
        world->nodes[i][38].link[2].to = NULL;
        world->nodes[i][38].link[3].to = NULL;
        world->nodes[i][39].link[0].to = NULL;
        world->nodes[i][39].link[1].to = NULL;
        world->nodes[i][39].link[2].to = &world->nodes[i][40];
        world->nodes[i][39].link[3].to = NULL;
        world->nodes[i][40].link[0].to = NULL;
        world->nodes[i][40].link[1].to = NULL;
        world->nodes[i][40].link[2].to = &world->nodes[i][41];
        world->nodes[i][40].link[3].to = &world->nodes[i][37];
        world->nodes[i][41].link[0].to = NULL;
        world->nodes[i][41].link[1].to = &world->nodes[i][44];
        world->nodes[i][41].link[2].to = NULL;
        world->nodes[i][41].link[3].to = &world->nodes[i][38];
        world->nodes[i][42].link[0].to = &world->nodes[i][41];
        world->nodes[i][42].link[1].to = NULL;
        world->nodes[i][42].link[2].to = NULL;
        world->nodes[i][42].link[3].to = NULL;
        world->nodes[i][43].link[0].to = &world->nodes[i][42];
        world->nodes[i][43].link[1].to = NULL;
        world->nodes[i][43].link[2].to = NULL;
        world->nodes[i][43].link[3].to = NULL;
        world->nodes[i][44].link[0].to = NULL;
        world->nodes[i][44].link[1].to = NULL;
        world->nodes[i][44].link[2].to = NULL;
        world->nodes[i][44].link[3].to = NULL;
        for (j = 0; j < 4; j++) {
            world->nodes2[j][i] = world->nodes[j][i];
        }
    }
}

/* Place the twelve doors of every lane: each door picks one of two layouts at random, and a
   kind-1 door (on a cell) marks its cell as used. */
void fn_1_A444(M709_WORLD *world)
{
    s32 i;
    s32 j;
    s32 d;
    s32 lane;
    s32 variant;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 8; j++) {
            world->used[i][j] = FALSE;
        }
    }
    for (d = 0; d < 12; d++) {
        variant = fn_1_306E8() % 2;
        for (lane = 0; lane < 4; lane++) {
            switch (variant) {
                case 0:
                    switch (lbl_1_rodata_F8C[d]) {
                        case 1:
                            world->doors[lane][d].pos = lbl_1_data_820[lbl_1_rodata_FEC[d]];
                            world->doors[lane][d].radius = 200.0f;
                            world->doors[lane][d].kind = lbl_1_rodata_F8C[d];
                            world->doors[lane][d].cell = lbl_1_rodata_FEC[d];
                            world->used[lane][lbl_1_rodata_FEC[d]] = TRUE;
                            world->doors[lane][d].cell = lbl_1_rodata_FEC[d];
                            fn_1_A9B8(world, lane, d, variant);
                            break;
                        case 2:
                            world->doors[lane][d].pos = lbl_1_data_880[lbl_1_rodata_FEC[d]];
                            world->doors[lane][d].radius = 150.0f;
                            world->doors[lane][d].kind = lbl_1_rodata_F8C[d];
                            world->doors[lane][d].cell = -1;
                            fn_1_A9B8(world, lane, d, variant);
                            break;
                    }
                    break;
                case 1:
                    switch (lbl_1_rodata_FBC[d]) {
                        case 1:
                            world->doors[lane][d].pos = lbl_1_data_820[lbl_1_rodata_101C[d]];
                            world->doors[lane][d].radius = 200.0f;
                            world->doors[lane][d].kind = lbl_1_rodata_FBC[d];
                            world->used[lane][lbl_1_rodata_101C[d]] = TRUE;
                            world->doors[lane][d].cell = lbl_1_rodata_101C[d];
                            fn_1_A9B8(world, lane, d, variant);
                            break;
                        case 2:
                            world->doors[lane][d].pos = lbl_1_data_880[lbl_1_rodata_101C[d]];
                            world->doors[lane][d].radius = 150.0f;
                            world->doors[lane][d].kind = lbl_1_rodata_FBC[d];
                            world->doors[lane][d].cell = -1;
                            fn_1_A9B8(world, lane, d, variant);
                            break;
                    }
                    break;
            }
            world->doors[lane][d].open = FALSE;
        }
    }
}

/* Set the sides that door d gives its nodes in the given layout. */
void fn_1_A9B8(M709_WORLD *world, s32 lane, s32 door, s32 variant)
{
    switch (door) {
        case 0:
            if (variant == 0) {
                world->nodes[lane][2].wayA = 0;
                world->nodes[lane][2].wayB = 1;
            }
            else if (variant == 1) {
                world->nodes[lane][2].wayA = 1;
                world->nodes[lane][2].wayB = 0;
            }
            break;
        case 1:
            if (variant == 0) {
                world->nodes[lane][4].wayA = 1;
                world->nodes[lane][4].wayB = 2;
            }
            else if (variant == 1) {
                world->nodes[lane][4].wayA = 1;
                world->nodes[lane][6].wayA = 2;
                world->nodes[lane][4].wayB = 2;
                world->nodes[lane][7].wayB = 1;
            }
            break;
        case 2:
            if (variant == 0) {
                world->nodes[lane][10].wayA = 1;
                world->nodes[lane][11].wayA = 0;
                world->nodes[lane][10].wayB = 2;
                world->nodes[lane][11].wayB = 1;
            }
            else if (variant == 1) {
                world->nodes[lane][10].wayA = 2;
                world->nodes[lane][11].wayA = 1;
                world->nodes[lane][10].wayB = 1;
                world->nodes[lane][11].wayB = 0;
            }
            break;
        case 3:
            if (variant == 0) {
                world->nodes[lane][16].wayA = 1;
                world->nodes[lane][17].wayA = 0;
                world->nodes[lane][16].wayB = 2;
                world->nodes[lane][17].wayB = 1;
            }
            else if (variant == 1) {
                world->nodes[lane][16].wayA = 2;
                world->nodes[lane][17].wayA = 1;
                world->nodes[lane][16].wayB = 1;
                world->nodes[lane][17].wayB = 0;
            }
            break;
        case 4:
            if (variant == 0) {
                world->nodes[lane][19].wayA = 0;
                world->nodes[lane][19].wayB = 1;
            }
            else if (variant == 1) {
                world->nodes[lane][19].wayA = 1;
                world->nodes[lane][23].wayA = 1;
                world->nodes[lane][19].wayB = 1;
                world->nodes[lane][23].wayB = 2;
            }
            break;
        case 5:
            if (variant == 0) {
                world->nodes[lane][14].wayA = 2;
                world->nodes[lane][14].wayB = 1;
            }
            else if (variant == 1) {
                world->nodes[lane][14].wayA = 2;
                world->nodes[lane][15].wayA = 1;
                world->nodes[lane][14].wayB = 1;
                world->nodes[lane][15].wayB = 0;
            }
            break;
        case 6:
            if (variant == 0) {
                world->nodes[lane][20].wayA = 1;
                world->nodes[lane][21].wayA = 0;
                world->nodes[lane][20].wayB = 2;
                world->nodes[lane][21].wayB = 1;
            }
            else if (variant == 1) {
                world->nodes[lane][20].wayA = 2;
                world->nodes[lane][21].wayA = 1;
                world->nodes[lane][20].wayB = 1;
                world->nodes[lane][21].wayB = 2;
            }
            break;
        case 7:
            if (variant == 0) {
                world->nodes[lane][27].wayA = 1;
                world->nodes[lane][28].wayA = 0;
                world->nodes[lane][27].wayB = 2;
                world->nodes[lane][28].wayB = 1;
            }
            else if (variant == 1) {
                world->nodes[lane][27].wayA = 2;
                world->nodes[lane][28].wayA = 1;
                world->nodes[lane][27].wayB = 1;
                world->nodes[lane][28].wayB = 0;
            }
            break;
        case 8:
            if (variant == 0) {
                world->nodes[lane][29].wayA = 1;
                world->nodes[lane][30].wayA = 0;
                world->nodes[lane][29].wayB = 2;
                world->nodes[lane][30].wayB = 1;
            }
            else if (variant == 1) {
                world->nodes[lane][29].wayA = 2;
                world->nodes[lane][30].wayA = 1;
                world->nodes[lane][29].wayB = 1;
                world->nodes[lane][30].wayB = 0;
            }
            break;
        case 9:
            if (variant == 0) {
                world->nodes[lane][33].wayA = 1;
                world->nodes[lane][34].wayA = 0;
                world->nodes[lane][33].wayB = 2;
                world->nodes[lane][34].wayB = 1;
            }
            else if (variant == 1) {
                world->nodes[lane][22].wayA = 1;
                world->nodes[lane][22].wayB = 2;
            }
            break;
        case 10:
            if (variant == 0) {
                world->nodes[lane][37].wayA = 1;
                world->nodes[lane][38].wayA = 0;
                world->nodes[lane][37].wayB = 2;
                world->nodes[lane][38].wayB = 1;
            }
            else if (variant == 1) {
                world->nodes[lane][37].wayA = 2;
                world->nodes[lane][38].wayA = 1;
                world->nodes[lane][37].wayB = 1;
                world->nodes[lane][38].wayB = 0;
            }
            break;
        case 11:
            if (variant == 0) {
                world->nodes[lane][36].wayA = 0;
                world->nodes[lane][36].wayB = 1;
            }
            else if (variant == 1) {
                world->nodes[lane][36].wayA = 1;
                world->nodes[lane][36].wayB = 0;
            }
            break;
    }
}

/* std::vector<M709_GPLAYER *>::at. */
M709_GPLAYER **fn_1_AFFC(M709_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M709_STDERR, lbl_1_data_998);
        fn_800F6464();
    }
    return (M709_GPLAYER **)vec->data + i;
}

void fn_1_B074(void)
{
    lbl_1_bss_58 = fn_1_2100(60);
    lbl_1_bss_5C = 0.272406936f;
    lbl_1_data_7F0[0].x = 0.0f;
    lbl_1_data_7F0[0].y = 0.0f;
    lbl_1_data_7F0[0].z = 3400.0f;
    lbl_1_data_7F0[1].x = 0.0f;
    lbl_1_data_7F0[1].y = 0.0f;
    lbl_1_data_7F0[1].z = 3400.0f;
    lbl_1_data_7F0[2].x = 0.0f;
    lbl_1_data_7F0[2].y = 0.0f;
    lbl_1_data_7F0[2].z = 3400.0f;
    lbl_1_data_7F0[3].x = 0.0f;
    lbl_1_data_7F0[3].y = 0.0f;
    lbl_1_data_7F0[3].z = 3400.0f;
    lbl_1_data_820[0].x = 0.0f;
    lbl_1_data_820[0].y = 0.0f;
    lbl_1_data_820[0].z = 1600.0f;
    lbl_1_data_820[1].x = -1000.0f;
    lbl_1_data_820[1].y = 0.0f;
    lbl_1_data_820[1].z = 2400.0f;
    lbl_1_data_820[2].x = -500.0f;
    lbl_1_data_820[2].y = 0.0f;
    lbl_1_data_820[2].z = -700.0f;
    lbl_1_data_820[3].x = 1000.0f;
    lbl_1_data_820[3].y = 0.0f;
    lbl_1_data_820[3].z = 2600.0f;
    lbl_1_data_820[4].x = 1000.0f;
    lbl_1_data_820[4].y = 0.0f;
    lbl_1_data_820[4].z = -400.0f;
    lbl_1_data_820[5].x = 1500.0f;
    lbl_1_data_820[5].y = 0.0f;
    lbl_1_data_820[5].z = -2100.0f;
    lbl_1_data_820[6].x = 500.0f;
    lbl_1_data_820[6].y = 0.0f;
    lbl_1_data_820[6].z = 700.0f;
    lbl_1_data_820[7].x = -2000.0f;
    lbl_1_data_820[7].y = 0.0f;
    lbl_1_data_820[7].z = -2200.0f;
    lbl_1_data_880[0].x = -2000.0f;
    lbl_1_data_880[0].y = 0.0f;
    lbl_1_data_880[0].z = 2500.0f;
    lbl_1_data_880[1].x = 1500.0f;
    lbl_1_data_880[1].y = 0.0f;
    lbl_1_data_880[1].z = 2300.0f;
    lbl_1_data_880[2].x = 1000.0f;
    lbl_1_data_880[2].y = 0.0f;
    lbl_1_data_880[2].z = 1400.0f;
    lbl_1_data_880[3].x = -2000.0f;
    lbl_1_data_880[3].y = 0.0f;
    lbl_1_data_880[3].z = 350.0f;
    lbl_1_data_880[4].x = -1000.0f;
    lbl_1_data_880[4].y = 0.0f;
    lbl_1_data_880[4].z = 350.0f;
    lbl_1_data_880[5].x = 1500.0f;
    lbl_1_data_880[5].y = 0.0f;
    lbl_1_data_880[5].z = 1100.0f;
    lbl_1_data_880[6].x = 2000.0f;
    lbl_1_data_880[6].y = 0.0f;
    lbl_1_data_880[6].z = 600.0f;
    lbl_1_data_880[7].x = -2000.0f;
    lbl_1_data_880[7].y = 0.0f;
    lbl_1_data_880[7].z = -550.0f;
    lbl_1_data_880[8].x = -1000.0f;
    lbl_1_data_880[8].y = 0.0f;
    lbl_1_data_880[8].z = -350.0f;
    lbl_1_data_880[9].x = 0.0f;
    lbl_1_data_880[9].y = 0.0f;
    lbl_1_data_880[9].z = -350.0f;
    lbl_1_data_880[10].x = 1000.0f;
    lbl_1_data_880[10].y = 0.0f;
    lbl_1_data_880[10].z = -1000.0f;
    lbl_1_data_880[11].x = 2000.0f;
    lbl_1_data_880[11].y = 0.0f;
    lbl_1_data_880[11].z = -1400.0f;
    lbl_1_data_880[12].x = -2000.0f;
    lbl_1_data_880[12].y = 0.0f;
    lbl_1_data_880[12].z = -1500.0f;
    lbl_1_data_880[13].x = -1000.0f;
    lbl_1_data_880[13].y = 0.0f;
    lbl_1_data_880[13].z = -1500.0f;
    lbl_1_data_880[14].x = -1000.0f;
    lbl_1_data_880[14].y = 0.0f;
    lbl_1_data_880[14].z = -2600.0f;
    lbl_1_data_880[15].x = 0.0f;
    lbl_1_data_880[15].y = 0.0f;
    lbl_1_data_880[15].z = -2600.0f;
    lbl_1_data_880[16].x = 2000.0f;
    lbl_1_data_880[16].y = 0.0f;
    lbl_1_data_880[16].z = -2600.0f;
}


/* Destructor of the world holder. */
M709_WORLD **fn_1_B8E4(M709_WORLD **owner, s16 del)
{
    if (owner) {
        lbl_1_bss_8 = NULL;
        if (del > 0) {
            fn_1_1E8D0(owner);
        }
    }
    return owner;
}

/* The lights: a spot over each player, the shadows from above, and a local light on the stage. */
M709_LIGHTS *fn_1_B940(M709_LIGHTS *lights)
{
    M709_EVRECV *recv;
    s32 i;
    HuVecF eye;
    HuVecF at;
    HuVecF dir;
    HuVecF shadowPos;
    HuVecF up;
    M709_MAZE *maze;
    HuVecF lpos;
    HuVecF ldir;
    GXColor white;
    GXColor gray;

    fn_1_28E4C(&lights->listener, 9);
    recv = &lights->recv;
    if (recv) {
        recv = (M709_EVRECV *)((u8 *)recv - 0x10);
    }
    lbl_1_bss_10 = (M709_LIGHTS *)recv;
    fn_1_24590(&lights->recv);
    lights->listener.vtbl = lbl_1_data_B58;
    lights->recv.vtbl = lbl_1_data_B58 + 4;
    lights->phase = 0;
    lights->shadow = 0.4f;
    lights->wait = fn_1_C77C(0.0f);
    fn_1_24698(&lights->recv, 0);
    for (i = 0; i < 4; i++) {
        lights->color[i].r = 0xFF;
        lights->color[i].g = 0xFF;
        lights->color[i].b = 0xC0;
        lights->color[i].a = 0xFF;
        lights->pos[i].x = 0.0f;
        lights->pos[i].y = 0.0f;
        lights->pos[i].z = 0.0f;
        lights->dir[i].x = 0.0f;
        lights->dir[i].y = -1.0f;
        lights->dir[i].z = 0.0f;
        lights->light[i] = Hu3DGLightCreateV(&lights->pos[i], &lights->dir[i], &lights->color[i]);
        Hu3DGLightSpotSet(lights->light[i], 45.0f, 2);
        Hu3DGLightStaticSet(lights->light[i], 1);
    }
    eye = lbl_1_rodata_1404;
    eye.y = 4500.0f;
    eye.z = 0.0f;
    at = lbl_1_rodata_1410;
    at.z = 0.0f;
    PSVECSubtract(&at, &eye, &dir);
    PSVECNormalize(&dir, &dir);
    Hu3DShadowMultiCreate(45.0f, 1000.0f, 8000.0f, 0xF);
    PSVECScale(&dir, &shadowPos, -2500.0f);
    PSVECAdd(&shadowPos, &at, &shadowPos);
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Hu3DShadowMultiPosSet(&shadowPos, &up, &at, 0xF);
    Hu3DShadowMultiColSet(0, 0, 0, 0xF);
    Hu3DShadowMultiSizeSet(0x80, 0xF);
    Hu3DShadowMultiTPLvlSet(lights->shadow, 0xF);
    maze = M709_Maze();
    lpos = lbl_1_rodata_141C;
    lpos.x = 0.0f;
    lpos.y = 2000.0f;
    lpos.z = 3800.0f;
    ldir = lbl_1_rodata_1428;
    white = lbl_1_rodata_1434;
    gray = lbl_1_rodata_1438;
    lights->wait = fn_1_C77C(0.5f);
    lights->llight = Hu3DLLightCreateV(maze->stage->id, &lpos, &ldir, &gray);
    Hu3DLLightInfinitytSet(maze->stage->id, lights->llight);
    Hu3DLLightStaticSet(maze->stage->id, lights->llight, 1);
    M709_SETSTATE(lights, lbl_1_data_B4C);
    return lights;
}

/* Lights destructor. */
M709_LIGHTS *fn_1_BE60(M709_LIGHTS *lights, s16 del)
{
    if (lights) {
        lights->listener.vtbl = lbl_1_data_B58;
        lights->recv.vtbl = lbl_1_data_B58 + 4;
        fn_1_245AC(&lights->recv, 0);
        if (&lights->recv) {
            lbl_1_bss_10 = NULL;
        }
        fn_1_28F28(&lights->listener, 0);
        if (del > 0) {
            fn_1_1E8D0(lights);
        }
    }
    return lights;
}

/* Move player i's spot light (and its shadow) over a point; lower it a little when asked. */
void fn_1_BEFC(M709_LIGHTS *lights, u8 low, s32 i, HuVecF pos)
{
    HuVecF down = lbl_1_rodata_146C;
    HuVecF eye;
    HuVecF up;

    lights->pos[i].x = pos.x;
    lights->pos[i].y = pos.y;
    lights->pos[i].z = pos.z;
    if (low) {
        lights->pos[i].z -= 50.0f;
    }
    Hu3DGLightPosSetV(lights->light[i], &lights->pos[i], &lights->dir[i]);
    up.x = 0.0f;
    up.y = -1.0f;
    up.z = 0.0f;
    eye.x = lights->pos[i].x;
    eye.y = lights->pos[i].y + 1500.0f;
    eye.z = 1.0f + lights->pos[i].z;
    Hu3DShadowMultiPosSet(&eye, &up, &lights->pos[i], lbl_1_rodata_11A8[i]);
}

/* Light a player's model only by its own spot light: clear the other three lights' bits. */
void fn_1_C0D8(M709_LIGHTS *lights, s32 playerNo, s16 model)
{
    s16 bits[4][3] = { { 1, 2, 3 }, { 0, 2, 3 }, { 0, 1, 3 }, { 0, 1, 2 } };
    s32 i;

    for (i = 0; i < 3; i++) {
        Hu3DModelLightBitReset(model, bits[playerNo][i]);
    }
}

/* Lights update. */
void fn_1_C1A4(M709_LIGHTS *lights)
{
    if (fn_1_1E688(&lights->state)) {
        M709_CALLPTMF1(lights->state, lights);
    }
    fn_1_C1F4(lights);
}

/* A door slam flashes the shadows three times; between flashes they fade back to normal. */
void fn_1_C1F4(M709_LIGHTS *lights)
{
    switch (lights->phase) {
        case 0:
            break;
        case 1:
            if (M709_Tick(&lights->wait)) {
                lights->shadow = 0.6f;
                lights->wait = fn_1_C77C(0.3f);
                lights->phase = 2;
            }
            break;
        case 2:
            if (M709_Tick(&lights->wait)) {
                lights->shadow = 0.6f;
                lights->wait = fn_1_C77C(0.2f);
                lights->phase = 3;
            }
            break;
        case 3:
            if (M709_Tick(&lights->wait)) {
                lights->shadow = 0.6f;
                lights->wait = fn_1_C77C(0.2f);
                lights->phase = 4;
            }
            break;
    }
    if (lights->shadow >= 0.4f) {
        lights->shadow -= 0.01f;
        if (lights->shadow < 0.4f) {
            lights->shadow = 0.4f;
        }
    }
    Hu3DShadowMultiTPLvlSet(lights->shadow, 0xF);
}

/* The lights state: nothing to do. */
void fn_1_C404(M709_LIGHTS *lights)
{
}

void fn_1_C408(M709_LIGHTS *lights)
{
}

/* Lights events: a door slammed, so start the flashes. */
void fn_1_C40C(M709_LIGHTS *lights, M709_EVMSG *msg)
{
    M709_MAZE *maze = M709_Maze();

    switch (msg->p1) {
        case 0:
            lights->phase = 1;
            lights->wait = fn_1_C77C(0.7f);
            break;
    }
}

/* Aim the stage's local light from a player's lane at a point (each model is taken from the maze
   by auto_ptr copy, so the maze loses it). */
void fn_1_C48C(M709_LIGHTS *lights, s32 lane, HuVecF *pos)
{
    M709_MAZE *maze = M709_Maze();
    M709_WORLD *world = M709_World();
    HuVecF dir = lbl_1_rodata_14AC;
    M709_MODEL *model;
    M709_MODEL *model2;
    M709_MODEL *model3;

    fn_1_C720(&model, maze, lane);
    Hu3DLLightSpotSet(model->id, lights->llight28, 45.0f, 2);
    if (model) {
        if (model) {
            fn_1_2CF80(model, -1);
        }
        fn_1_1E8D0(model);
    }
    fn_1_C720(&model2, maze, lane);
    Hu3DLLightStaticSet(model2->id, lights->llight28, 1);
    if (model2) {
        if (model2) {
            fn_1_2CF80(model2, -1);
        }
        fn_1_1E8D0(model2);
    }
    fn_1_C720(&model3, maze, 0);
    Hu3DLLightPosSetV(model3->id, lights->llight28, pos, &dir);
    if (model3) {
        if (model3) {
            fn_1_2CF80(model3, -1);
        }
        fn_1_1E8D0(model3);
    }
}

/* Destructor of the lights holder. */
M709_LIGHTS **fn_1_C648(M709_LIGHTS **owner, s16 del)
{
    if (owner) {
        lbl_1_bss_10 = NULL;
        if (del > 0) {
            fn_1_1E8D0(owner);
        }
    }
    return owner;
}

/* auto_ptr<model> destructor. */
M709_MODEL **fn_1_C6A4(M709_MODEL **ptr, s16 del)
{
    M709_MODEL *model;

    if (ptr) {
        model = *ptr;
        if (model) {
            if (model) {
                fn_1_2CF80(model, -1);
            }
            fn_1_1E8D0(model);
        }
        if (del > 0) {
            fn_1_1E8D0(ptr);
        }
    }
    return ptr;
}

/* Copy a lane's model out of the maze (an auto_ptr copy: the maze lets go of it). */
M709_MODEL **fn_1_C720(M709_MODEL **out, M709_MAZE *maze, s32 lane)
{
    M709_MODEL *model = maze->lane[lane];
    maze->lane[lane] = NULL;
    *out = model;
    return out;
}

/* Seconds to frames. */
float fn_1_C77C(float sec)
{
    return 60.0f * sec;
}

void fn_1_C790(void)
{
    lbl_1_bss_60 = fn_1_2100(60);
    lbl_1_bss_64 = 0.272406936f;
    lbl_1_data_9F0[0].x = 0.0f;
    lbl_1_data_9F0[0].y = 0.0f;
    lbl_1_data_9F0[0].z = 3400.0f;
    lbl_1_data_9F0[1].x = 0.0f;
    lbl_1_data_9F0[1].y = 0.0f;
    lbl_1_data_9F0[1].z = 3400.0f;
    lbl_1_data_9F0[2].x = 0.0f;
    lbl_1_data_9F0[2].y = 0.0f;
    lbl_1_data_9F0[2].z = 3400.0f;
    lbl_1_data_9F0[3].x = 0.0f;
    lbl_1_data_9F0[3].y = 0.0f;
    lbl_1_data_9F0[3].z = 3400.0f;
    lbl_1_data_A20[0].x = 0.0f;
    lbl_1_data_A20[0].y = 0.0f;
    lbl_1_data_A20[0].z = 1600.0f;
    lbl_1_data_A20[1].x = -1000.0f;
    lbl_1_data_A20[1].y = 0.0f;
    lbl_1_data_A20[1].z = 2400.0f;
    lbl_1_data_A20[2].x = -500.0f;
    lbl_1_data_A20[2].y = 0.0f;
    lbl_1_data_A20[2].z = -700.0f;
    lbl_1_data_A20[3].x = 1000.0f;
    lbl_1_data_A20[3].y = 0.0f;
    lbl_1_data_A20[3].z = 2600.0f;
    lbl_1_data_A20[4].x = 1000.0f;
    lbl_1_data_A20[4].y = 0.0f;
    lbl_1_data_A20[4].z = -400.0f;
    lbl_1_data_A20[5].x = 1500.0f;
    lbl_1_data_A20[5].y = 0.0f;
    lbl_1_data_A20[5].z = -2100.0f;
    lbl_1_data_A20[6].x = 500.0f;
    lbl_1_data_A20[6].y = 0.0f;
    lbl_1_data_A20[6].z = 700.0f;
    lbl_1_data_A20[7].x = -2000.0f;
    lbl_1_data_A20[7].y = 0.0f;
    lbl_1_data_A20[7].z = -2200.0f;
    lbl_1_data_A80[0].x = -2000.0f;
    lbl_1_data_A80[0].y = 0.0f;
    lbl_1_data_A80[0].z = 2500.0f;
    lbl_1_data_A80[1].x = 1500.0f;
    lbl_1_data_A80[1].y = 0.0f;
    lbl_1_data_A80[1].z = 2300.0f;
    lbl_1_data_A80[2].x = 1000.0f;
    lbl_1_data_A80[2].y = 0.0f;
    lbl_1_data_A80[2].z = 1400.0f;
    lbl_1_data_A80[3].x = -2000.0f;
    lbl_1_data_A80[3].y = 0.0f;
    lbl_1_data_A80[3].z = 350.0f;
    lbl_1_data_A80[4].x = -1000.0f;
    lbl_1_data_A80[4].y = 0.0f;
    lbl_1_data_A80[4].z = 350.0f;
    lbl_1_data_A80[5].x = 1500.0f;
    lbl_1_data_A80[5].y = 0.0f;
    lbl_1_data_A80[5].z = 1100.0f;
    lbl_1_data_A80[6].x = 2000.0f;
    lbl_1_data_A80[6].y = 0.0f;
    lbl_1_data_A80[6].z = 600.0f;
    lbl_1_data_A80[7].x = -2000.0f;
    lbl_1_data_A80[7].y = 0.0f;
    lbl_1_data_A80[7].z = -550.0f;
    lbl_1_data_A80[8].x = -1000.0f;
    lbl_1_data_A80[8].y = 0.0f;
    lbl_1_data_A80[8].z = -350.0f;
    lbl_1_data_A80[9].x = 0.0f;
    lbl_1_data_A80[9].y = 0.0f;
    lbl_1_data_A80[9].z = -350.0f;
    lbl_1_data_A80[10].x = 1000.0f;
    lbl_1_data_A80[10].y = 0.0f;
    lbl_1_data_A80[10].z = -1000.0f;
    lbl_1_data_A80[11].x = 2000.0f;
    lbl_1_data_A80[11].y = 0.0f;
    lbl_1_data_A80[11].z = -1400.0f;
    lbl_1_data_A80[12].x = -2000.0f;
    lbl_1_data_A80[12].y = 0.0f;
    lbl_1_data_A80[12].z = -1500.0f;
    lbl_1_data_A80[13].x = -1000.0f;
    lbl_1_data_A80[13].y = 0.0f;
    lbl_1_data_A80[13].z = -1500.0f;
    lbl_1_data_A80[14].x = -1000.0f;
    lbl_1_data_A80[14].y = 0.0f;
    lbl_1_data_A80[14].z = -2600.0f;
    lbl_1_data_A80[15].x = 0.0f;
    lbl_1_data_A80[15].y = 0.0f;
    lbl_1_data_A80[15].z = -2600.0f;
    lbl_1_data_A80[16].x = 2000.0f;
    lbl_1_data_A80[16].y = 0.0f;
    lbl_1_data_A80[16].z = -2600.0f;
}


/* The lights' event handler, called through their receiver. */
asm void fn_1_D000(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_C40C
}

/* The lights' destructor, called through their receiver. */
asm void fn_1_D008(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_BE60
}

/* Make the minigame object and start the core. */
void ObjectSetup(void)
{
    M709_GAME *game = fn_1_1E7D0(sizeof(M709_GAME));
    M709_GAME *made;
    if (game) {
        game = fn_1_7774(game);
    }
    made = game;
    fn_1_2C0D8(&made->core);
}

/* from m727DLL/game:fn_1_60 */
void fn_1_D068(void)
{
    lbl_1_bss_68 = fn_1_212C(2);
    lbl_1_bss_6C = fn_1_2134(3.5);
    lbl_1_bss_70 = fn_1_2134(3.5);
}

/* from m784DLL/game:fn_1_0 */
ANIMDATA *fn_1_D0E8(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    return anim;
}

/* The maze: the four lane models, the stage and its parts, six doors per lane, the collision map,
   a glow over the goal, and a copy of the lane model for each player. */
M709_MAZE *fn_1_D12C(M709_MAZE *maze)
{
    M709_EVRECV *recv;
    M709_MODEL *lane0;
    M709_MODEL *lane1;
    M709_MODEL *lane2;
    M709_MODEL *lane3;
    M709_MODEL *goal;
    HuVecF doorPos;
    s32 i;
    s32 j;
    M709_DOORSET *set;
    s16 ids[28] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    s32 k;
    s32 n;
    s16 model;
    GXColor color;
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *end;
    s32 m;
    void *obj;
    HuVecF amb;
    M709_MODEL *base;
    s32 p;

    fn_1_28E4C(&maze->listener, 6);
    recv = &maze->recv;
    if (recv) {
        recv = (M709_EVRECV *)((u8 *)recv - 0x10);
    }
    lbl_1_bss_38 = (M709_MAZE *)recv;
    fn_1_24590(&maze->recv);
    maze->listener.vtbl = lbl_1_data_E3C;
    maze->recv.vtbl = lbl_1_data_E3C + 4;
    __construct_array(maze->lane, fn_1_10B50, fn_1_C6A4, 4, 4);
    __construct_array(maze->unk24, fn_1_10B50, fn_1_C6A4, 4, 4);
    __construct_array(maze->unk34, fn_1_10B50, fn_1_C6A4, 4, 4);
    __construct_array(maze->unk44, fn_1_10B50, fn_1_C6A4, 4, 4);
    __construct_array(maze->unk54, fn_1_10B50, fn_1_C6A4, 4, 4);
    __construct_array(maze->unk64, fn_1_10B50, fn_1_C6A4, 4, 12);
    __construct_array(maze->timer, fn_1_E384, NULL, 4, 4);
    maze->unk1C4 = 0;
    __construct_array(maze->doors, fn_1_E338, fn_1_E2D4, sizeof(M709_DOORSET), 4);
    maze->phase = 0;
    maze->stage = NULL;
    maze->unk4D4 = NULL;
    maze->unk4D8 = NULL;
    maze->unk4DC = NULL;
    maze->unk4E0 = NULL;
    fn_1_24698(&maze->recv, 0);
    lane0 = M709_NewModel(0x580001);
    lane1 = M709_NewModel(0x580002);
    lane2 = M709_NewModel(0x580003);
    lane3 = M709_NewModel(0x580004);
    M709_ModelReset(&maze->stage, M709_NewModel(0x580005));
    M709_ModelReset(&maze->unk4D4, M709_NewModel(0x580006));
    M709_ModelReset(&maze->unk4E0, M709_NewModel(0x58000A));
    fn_1_2CFC8(lane0, 1);
    fn_1_2CFC8(lane1, 1);
    fn_1_2CFC8(lane2, 1);
    fn_1_2CFC8(lane3, 1);
    fn_1_2D35C(lane0, 1);
    fn_1_2D35C(lane1, 1);
    fn_1_2D35C(lane2, 1);
    fn_1_2D35C(lane3, 1);
    fn_1_2D35C(maze->stage, 5);
    fn_1_2D35C(maze->unk4D4, 1);
    fn_1_2D35C(maze->unk4E0, 5);
    fn_1_2DB48(maze->stage);
    fn_1_2CFC8(maze->unk4E0, 0x40000001);
    Hu3DModelCameraInfoSet(maze->stage->id, 0xF);
    fn_1_2D394(lane0, 0xF);
    fn_1_2D394(lane1, 0xF);
    fn_1_2D394(lane2, 0xF);
    fn_1_2D394(lane3, 0xF);
    fn_1_2D394(maze->stage, 1);
    fn_1_2D394(maze->unk4D4, 1);
    fn_1_2D394(maze->unk4E0, 1);
    doorPos = lbl_1_rodata_1844;
    doorPos.y = 1000.0f;
    doorPos.z = 1600.0f;
    for (i = 0; i < 4; i++) {
        set = &maze->doors[i];
        for (j = 0; j < 6; j++) {
            M709_ModelReset(&set->model[j], M709_NewModel(0x580012));
            fn_1_2D35C(set->model[j], 1);
            fn_1_2CFC8(set->model[j], 1);
            fn_1_2D394(set->model[j], lbl_1_rodata_1538[i]);
            set->pos[j] = doorPos;
            fn_1_2D0E8(set->model[j], &set->pos[j]);
            set->open[j] = FALSE;
        }
        maze->doorFlag[i] = FALSE;
    }
    ids[0] = lane0->id;
    ids[1] = lane1->id;
    ids[2] = lane2->id;
    ids[3] = lane3->id;
    for (k = 0; k < 4; k++) {
        for (n = 0; n < 6; n++) {
            ids[4 + k * 6 + n] = maze->doors[k].model[n]->id;
        }
    }
    MgActorColMapInit(ids, 28, 40);
    for (k = 0; k < 4; k++) {
        MgActorColMapMaskSet(k, 0xF << (k * 4));
    }
    for (n = 0; n < 6; n++) {
        MgActorColMapMaskSet(n + 4, 0x1111);
        MgActorColMapMaskSet(n + 10, 0x2222);
        MgActorColMapMaskSet(n + 16, 0x4444);
        MgActorColMapMaskSet(n + 22, 0x8888);
    }
    maze->partAnim = M709_AnimRead(0x58001F);
    model = Hu3DParticleCreate(maze->partAnim, 6);
    Hu3DParticleBlendModeSet(model, 1);
    Hu3DModelLayerSet(model, 5);
    Hu3DModelCameraSet(model, 0xF);
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    maze->part = Hu3DData[model].hookData;
    maze->partModel = model;
    color = lbl_1_rodata_1888;
    data = maze->part->data;
    end = maze->part->data + maze->part->maxCnt;
    for (m = 0; data != end; data++, m++) {
        data->pos.x = 0.0f;
        data->pos.y = 0.0f;
        data->pos.z = 0.0f;
        data->vel.x = 0.0f;
        data->vel.y = 0.0f;
        data->vel.z = 0.0f;
        data->pos.x = lbl_1_rodata_17B4[m].x;
        data->pos.y = lbl_1_rodata_17B4[m].y;
        data->pos.z = lbl_1_rodata_17B4[m].z;
        data->color.r = color.r;
        data->color.g = color.g;
        data->color.b = color.b;
        data->color.a = color.a;
        data->scale = 43.0f;
        data->zRot = 0.0f;
    }
    maze->partTime = 0.0f;
    maze->unk1C4 = 0;
    obj = fn_1_1E7D0(0x134);
    if (obj) {
        obj = fn_1_10328(obj);
    }
    amb = lbl_1_rodata_188C;
    base = M709_NewModel(0x58000B);
    for (p = 0; p < 4; p++) {
        M709_MODEL *copy = fn_1_1E7D0(sizeof(M709_MODEL));
        if (copy) {
            copy = fn_1_2CE1C(copy, base);
        }
        M709_ModelReset(&maze->lane[p], copy);
        fn_1_2DB48(maze->lane[p]);
        fn_1_2D394(maze->lane[p], lbl_1_rodata_1538[p]);
        fn_1_2D35C(maze->lane[p], 1);
        fn_1_2CFC8(maze->lane[p], 0x4000);
        fn_1_2D4C4(maze->lane[p], &amb);
        if (p != 0) {
            fn_1_2CFC8(maze->lane[p], 1);
        }
    }
    fn_1_102DC(maze, base);
    M709_SETSTATE(maze, lbl_1_data_CDC);
    return maze;
}

/* Door set destructor. */
M709_DOORSET *fn_1_E2D4(M709_DOORSET *set, s16 del)
{
    if (set) {
        __destroy_arr(set->model, fn_1_C6A4, 4, 6);
        if (del > 0) {
            fn_1_1E8D0(set);
        }
    }
    return set;
}

/* Door set constructor: six empty model slots. */
M709_DOORSET *fn_1_E338(M709_DOORSET *set)
{
    __construct_array(set->model, fn_1_10B50, fn_1_C6A4, 4, 6);
    return set;
}

/* An empty pointer slot. */
void **fn_1_E384(void **slot)
{
    *slot = NULL;
    return slot;
}

/* Maze destructor. */
M709_MAZE *fn_1_E390(M709_MAZE *maze, s16 del)
{
    if (maze) {
        maze->listener.vtbl = lbl_1_data_E3C;
        maze->recv.vtbl = lbl_1_data_E3C + 4;
        M709_ModelFree(&maze->unk4E0);
        M709_ModelFree(&maze->unk4DC);
        M709_ModelFree(&maze->unk4D8);
        M709_ModelFree(&maze->unk4D4);
        M709_ModelFree(&maze->stage);
        __destroy_arr(maze->doors, fn_1_E2D4, sizeof(M709_DOORSET), 4);
        __destroy_arr(maze->unk64, fn_1_C6A4, 4, 12);
        __destroy_arr(maze->unk54, fn_1_C6A4, 4, 4);
        __destroy_arr(maze->unk44, fn_1_C6A4, 4, 4);
        __destroy_arr(maze->unk34, fn_1_C6A4, 4, 4);
        __destroy_arr(maze->unk24, fn_1_C6A4, 4, 4);
        __destroy_arr(maze->lane, fn_1_C6A4, 4, 4);
        fn_1_245AC(&maze->recv, 0);
        if (&maze->recv) {
            lbl_1_bss_38 = NULL;
        }
        fn_1_28F28(&maze->listener, 0);
        if (del > 0) {
            fn_1_1E8D0(maze);
        }
    }
    return maze;
}

/* Maze update: the goal glow pulses. */
void fn_1_E5E0(M709_MAZE *maze)
{
    float scale;
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *end;
    s32 i;

    if (fn_1_1E688(&maze->state)) {
        M709_CALLPTMF1(maze->state, maze);
    }
    maze->partTime += 6.283185307179586 / fn_1_C77C(0.3f);
    scale = 43.0 + 100.0 * (0.02f * sin(maze->partTime));
    data = maze->part->data;
    end = maze->part->data + maze->part->maxCnt;
    for (i = 0; data != end; data++, i++) {
        data->scale = scale;
    }
}

/* A maze state: nothing to do. */
void fn_1_E6F8(M709_MAZE *maze)
{
}

/* The intro: play a sound as each opening motion reaches its cue, then wait. */
void fn_1_E6FC(M709_MAZE *maze)
{
    switch (maze->phase) {
        case 0:
            if (Hu3DMotionTimeGet(maze->unk4D4->id) >= 70.0f) {
                fn_1_19584(0x53A);
                maze->phase = 1;
            }
            break;
        case 1:
            if (Hu3DMotionTimeGet(maze->unk4E0->id) >= 100.0f) {
                fn_1_19584(0x537);
                maze->phase = 2;
            }
            break;
        case 2:
            M709_SETSTATE(maze, lbl_1_data_CE8);
            break;
    }
}

/* The lanes' door kits: copies of seven kit models for each lane, lit by that lane's light only,
   and the named parts of each kit looked up for the doors' motions. */
void fn_1_E81C(M709_MAZE *maze)
{
    M709_MODEL *kit0 = M709_NewModel(0x58000C);
    M709_MODEL *kit1 = M709_NewModel(0x580009);
    M709_MODEL *kit2 = M709_NewModel(0x58000D);
    M709_MODEL *kit3 = M709_NewModel(0x58000E);
    M709_MODEL *kit4 = M709_NewModel(0x58000F);
    M709_MODEL *kit5 = M709_NewModel(0x580010);
    M709_MODEL *kit6 = M709_NewModel(0x580011);
    M709_WORLD *world = M709_World();
    M709_NAMES16 names = lbl_1_rodata_18D8;
    HuVecF amb0 = lbl_1_rodata_1918;
    HuVecF amb1 = lbl_1_rodata_1924;
    HuVecF amb2 = lbl_1_rodata_1930;
    M709_LIGHTS *lights = lbl_1_bss_10;
    s32 i;
    s32 k;
    s32 j;

    for (i = 0; i < 4; i++) {
        M709_ModelReset(&maze->unk24[i], M709_CopyModel(kit0));
        M709_ModelReset(&maze->unk34[i], M709_CopyModel(kit1));
        M709_ModelReset(&maze->unk44[i], M709_CopyModel(kit2));
        M709_ModelReset(&maze->unk54[i], M709_CopyModel(kit3));
        M709_ModelReset(&maze->unk64[0][i], M709_CopyModel(kit4));
        M709_ModelReset(&maze->unk64[1][i], M709_CopyModel(kit5));
        M709_ModelReset(&maze->unk64[2][i], M709_CopyModel(kit6));
        fn_1_C0D8(lights, i, maze->lane[i]->id);
        if (i != 0) {
            fn_1_2D000(maze->lane[i], 1);
        }
        fn_1_C0D8(lights, i, maze->unk24[i]->id);
        fn_1_2D394(maze->unk24[i], lbl_1_rodata_1538[i]);
        fn_1_2CFC8(maze->unk24[i], 0x40000001);
        fn_1_2D35C(maze->unk24[i], 1);
        fn_1_2CFC8(maze->unk24[i], 0x4000);
        fn_1_2D4C4(maze->unk24[i], &amb1);
        fn_1_C0D8(lights, i, maze->unk34[i]->id);
        fn_1_2D394(maze->unk34[i], lbl_1_rodata_1538[i]);
        fn_1_2D35C(maze->unk34[i], 4);
        fn_1_2CFC8(maze->unk34[i], 0x4000);
        fn_1_2D4C4(maze->unk34[i], &amb0);
        fn_1_C0D8(lights, i, maze->unk44[i]->id);
        fn_1_2D394(maze->unk44[i], lbl_1_rodata_1538[i]);
        fn_1_2D35C(maze->unk44[i], 1);
        fn_1_2CFC8(maze->unk44[i], 0x4000);
        fn_1_2D4C4(maze->unk44[i], &amb0);
        maze->unk30C[i] = FALSE;
        fn_1_C0D8(lights, i, maze->unk54[i]->id);
        fn_1_2D394(maze->unk54[i], lbl_1_rodata_1538[i]);
        fn_1_2CFC8(maze->unk54[i], 0x40000001);
        fn_1_2D35C(maze->unk54[i], 1);
        fn_1_2CFC8(maze->unk54[i], 0x4000);
        fn_1_2D4C4(maze->unk54[i], &amb2);
        for (k = 0; k < 3; k++) {
            fn_1_C0D8(lights, i, maze->unk64[k][i]->id);
            fn_1_2D394(maze->unk64[k][i], lbl_1_rodata_1538[i]);
            fn_1_2CFC8(maze->unk64[k][i], 0x40000001);
            fn_1_2D35C(maze->unk64[k][i], 1);
            fn_1_2CFC8(maze->unk64[k][i], 0x4000);
        }
        maze->timer[i] = fn_1_C77C(0.0f);
        maze->lids[i][0] = fn_1_2D5F4(maze->unk54[i], lbl_1_data_D80);
        maze->lids[i][1] = fn_1_2D5F4(maze->unk54[i], lbl_1_data_D8C);
        maze->lids[i][0]->mesh.base.rot.y = 0.0f;
        maze->lids[i][1]->mesh.base.rot.y = 0.0f;
        for (j = 0; j < 8; j++) {
            maze->parts[i][j * 2] = fn_1_2D5F4(maze->unk24[i], names.name[j * 2]);
            maze->parts[i][j * 2 + 1] = fn_1_2D5F4(maze->unk24[i], names.name[j * 2 + 1]);
            maze->partFlag[i][j * 2] = FALSE;
            maze->partFlag[i][j * 2 + 1] = FALSE;
            maze->partRot[i][j * 2] = maze->parts[i][j * 2]->mesh.base.rot.y - 90.0f;
            maze->partRot[i][j * 2 + 1] = 90.0f + maze->parts[i][j * 2 + 1]->mesh.base.rot.y;
        }
    }
    fn_1_2D000(maze->unk24[0], 1);
    fn_1_102DC(maze, kit0);
    fn_1_102DC(maze, kit1);
    fn_1_102DC(maze, kit2);
    fn_1_102DC(maze, kit3);
    fn_1_102DC(maze, kit4);
    fn_1_102DC(maze, kit5);
    fn_1_102DC(maze, kit6);
    M709_SETSTATE(maze, lbl_1_data_D74);
}

/* Swing the doors a player has passed open, then let a random door slam now and then. */
void fn_1_F648(M709_MAZE *maze)
{
    M709_WORLD *world = M709_World();
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 8; j++) {
            if (world->flags[i][j * 2]) {
                fn_1_F730(maze, i, j * 2);
            }
        }
    }
    fn_1_FB60(maze);
}

/* Open the goal doors of every lane that finished. */
void fn_1_F6E8(M709_MAZE *maze)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        fn_1_FAD0(maze, i);
    }
}

/* Swing a pair of door leaves open until they reach their open angle. */
void fn_1_F730(M709_MAZE *maze, s32 lane, s32 part)
{
    if (maze->partRot[lane][part] < maze->parts[lane][part]->mesh.base.rot.y) {
        maze->parts[lane][part]->mesh.base.rot.y -= 12.0f;
        maze->parts[lane][part + 1]->mesh.base.rot.y += 12.0f;
    }
}

/* Maze events: the start, the countdown (the opening models go and the doors are placed), the go,
   the goal (the finishing lanes' goal doors open) and the result. */
void fn_1_F7F0(M709_MAZE *maze, M709_EVMSG *msg)
{
    M709_WORLD *world = M709_World();
    s32 i;
    M709_INFO *info;

    switch (msg->p1) {
        case 0:
            M709_SETSTATE(maze, lbl_1_data_D98);
            break;
        case 1:
            M709_ModelReset(&maze->stage, NULL);
            M709_ModelReset(&maze->unk4D4, NULL);
            M709_ModelReset(&maze->unk4E0, NULL);
            maze->unk1C4 = fn_1_C77C(fn_1_307CC(5.0f, 10.0f));
            fn_1_FC98(maze);
            M709_SETSTATE(maze, lbl_1_data_DA4);
            break;
        case 3:
            M709_SETSTATE(maze, lbl_1_data_DB0);
            break;
        case 7:
            for (i = 0; i < 4; i++) {
                info = &world->info[i];
                if (info->won) {
                    fn_1_19584(0x53B);
                    maze->doorFlag[i] = TRUE;
                }
            }
            M709_SETSTATE(maze, lbl_1_data_DBC);
            break;
        case 8:
            if (world->winCount) {
                fn_1_FDB4(maze);
            }
            M709_SETSTATE(maze, lbl_1_data_DC8);
            break;
    }
}

/* Open a lane's goal doors until they reach 90 degrees. */
void fn_1_FAD0(M709_MAZE *maze, s32 lane)
{
    if (maze->doorFlag[lane]) {
        maze->lids[lane][0]->mesh.base.rot.y += 0.5f;
        maze->lids[lane][1]->mesh.base.rot.y -= 0.5f;
        if (maze->lids[lane][0]->mesh.base.rot.y >= 90.0f) {
            maze->doorFlag[lane] = FALSE;
        }
    }
}

/* Every 5 to 10 seconds a door slams: restart the slam motions and play the sound. */
void fn_1_FB60(M709_MAZE *maze)
{
    s32 i;

    if (M709_Tick(&maze->unk1C4)) {
        for (i = 0; i < 4; i++) {
            if (Hu3DMotionEndCheck(maze->unk44[i]->id)) {
                Hu3DMotionTimeSet(maze->unk44[i]->id, 0.0f);
                Hu3DModelAttrReset(maze->unk44[i]->id, 0x40000002);
            }
        }
        fn_1_19584(0x538);
        maze->unk1C4 = fn_1_C77C(fn_1_307CC(5.0f, 10.0f));
    }
}

/* Put each lane's door models where the world placed its on-cell doors (six per lane at most). */
void fn_1_FC98(M709_MAZE *maze)
{
    M709_WORLD *world = M709_World();
    s32 i;
    s32 n;
    s32 d;
    M709_DOOR *door;

    for (i = 0; i < 4; i++) {
        n = 0;
        for (d = 0; d < 12; d++) {
            door = &world->doors[i][d];
            if (door->kind == 1 && n < 6) {
                maze->doors[i].pos[n].x = door->pos.x;
                maze->doors[i].pos[n].y = door->pos.y;
                maze->doors[i].pos[n].z = door->pos.z;
                fn_1_2D0E8(maze->doors[i].model[n], &maze->doors[i].pos[n]);
                n++;
            }
        }
    }
}

/* The result: bring in the goal models, clear the door kits, and turn each winner's lane to face
   the camera with the goal models lit for it; the other lanes are hidden. */
void fn_1_FDB4(M709_MAZE *maze)
{
    M709_WORLD *world = M709_World();
    s32 i;
    M709_INFO *info;
    HuVecF amb;

    M709_ModelReset(&maze->unk4D8, M709_NewModel(0x580007));
    M709_ModelReset(&maze->unk4DC, M709_NewModel(0x580008));
    fn_1_2CFC8(maze->unk4D8, 1);
    fn_1_2CFC8(maze->unk4DC, 1);
    fn_1_2D35C(maze->unk4D8, 1);
    fn_1_2D35C(maze->unk4DC, 1);
    fn_1_2DB48(maze->unk4D8);
    fn_1_2CFC8(maze->unk4D8, 0x40000001);
    fn_1_2D394(maze->unk4D8, 0xF);
    fn_1_2D394(maze->unk4DC, 0xF);
    for (i = 0; i < 4; i++) {
        info = &world->info[i];
        M709_ModelReset(&maze->unk24[i], NULL);
        M709_ModelReset(&maze->unk34[i], NULL);
        M709_ModelReset(&maze->unk44[i], NULL);
        M709_ModelReset(&maze->unk64[0][i], NULL);
        M709_ModelReset(&maze->unk64[1][i], NULL);
        M709_ModelReset(&maze->unk64[2][i], NULL);
        if (!info->won) {
            fn_1_2CFC8(maze->lane[i], 1);
        }
        else {
            amb = lbl_1_rodata_195C;
            Hu3DModelRotSet(maze->lane[i]->id, 0.0f, 180.0f, 0.0f);
            fn_1_2D000(maze->unk4D8, 1);
            fn_1_2D000(maze->unk4DC, 1);
            fn_1_2D394(maze->unk4D8, lbl_1_rodata_1538[i]);
            fn_1_2D394(maze->unk4DC, lbl_1_rodata_1538[i]);
            fn_1_2D4C4(maze->lane[i], &amb);
        }
    }
}

/* Let go of a model the maze made only to copy from. */
void fn_1_102DC(M709_MAZE *maze, M709_MODEL *model)
{
    M709_DeleteModel(model);
}

/* The goal glows: six pulsing glows over the goal doors. */
M709_GOALGLOW *fn_1_10328(M709_GOALGLOW *glow)
{
    M709_HOOKBASE *base;
    ANIMDATA *anim;
    GXColor color;
    s32 i;

    base = &glow->base;
    fn_1_28E4C(&base->listener, 10);
    fn_1_2B3E0(&base->hook);
    base->listener.vtbl = lbl_1_data_E1C;
    base->hook.vtbl = lbl_1_data_E1C + 4;
    glow->base.listener.vtbl = lbl_1_data_DF8;
    glow->base.hook.vtbl = lbl_1_data_DF8 + 4;
    glow->time = 0.0f;
    anim = M709_AnimRead(0x58001F);
    glow->anim = anim;
    color = lbl_1_rodata_196C;
    for (i = 6; i < 12; i++) {
        glow->pos[i].x = lbl_1_rodata_17B4[i].x;
        glow->pos[i].y = lbl_1_rodata_17B4[i].y;
        glow->pos[i].z = lbl_1_rodata_17B4[i].z;
        glow->scale[i] = 90.0f;
        glow->color[i].r = color.r;
        glow->color[i].g = color.g;
        glow->color[i].b = color.b;
        glow->color[i].a = color.a;
    }
    fn_1_2D35C(&glow->base.hook.model, 5);
    return glow;
}

/* Goal glows destructor. */
M709_GOALGLOW *fn_1_104F8(M709_GOALGLOW *glow, s16 del)
{
    if (glow) {
        glow->base.listener.vtbl = lbl_1_data_DF8;
        glow->base.hook.vtbl = lbl_1_data_DF8 + 4;
        if (glow) {
            glow->base.listener.vtbl = lbl_1_data_E1C;
            glow->base.hook.vtbl = lbl_1_data_E1C + 4;
            fn_1_2B434(&glow->base.hook, 0);
            fn_1_28F28(&glow->base.listener, 0);
        }
        if (del > 0) {
            fn_1_1E8D0(glow);
        }
    }
    return glow;
}

/* Goal glows update: pulse. */
void fn_1_1059C(M709_GOALGLOW *glow)
{
    float scale;
    s32 i;

    glow->time += 6.283185307179586 / fn_1_C77C(0.3f);
    scale = 75.0 + 100.0 * (0.025f * sin(glow->time));
    for (i = 6; i < 12; i++) {
        glow->scale[i] = scale;
    }
}

/* Goal glows draw hook: each glow is a textured square lying flat over its door. */
void fn_1_10668(M709_GOALGLOW *glow, Mtx mtx)
{
    s32 i;
    Mtx trans;
    Mtx rot;
    GXColor color;

    for (i = 6; i < 12; i++) {
        PSMTXTrans(trans, glow->pos[i].x, glow->pos[i].y, glow->pos[i].z);
        PSMTXRotRad(rot, 'x', 1.5707964f);
        PSMTXConcat(trans, rot, rot);
        PSMTXConcat(mtx, rot, rot);
        GXLoadPosMtxImm(rot, GX_PNMTX0);
        GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
        HuSprTexLoad(glow->anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
        GXSetCullMode(GX_CULL_NONE);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
        GXSetZCompLoc(GX_TRUE);
        GXSetAlphaUpdate(GX_TRUE);
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
        color = glow->color[i];
        GXSetTevColor(GX_TEVREG0, color);
        GXSetNumTevStages(1);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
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
        GXPosition3f32(-glow->scale[i], 0.0f, glow->scale[i]);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(glow->scale[i], 0.0f, glow->scale[i]);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(glow->scale[i], 0.0f, -glow->scale[i]);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(-glow->scale[i], 0.0f, -glow->scale[i]);
        GXTexCoord2f32(0.0f, 1.0f);
    }
}

/* auto_ptr<CModel> constructor: empty. */
M709_MODEL **fn_1_10B50(M709_MODEL **slot)
{
    *slot = NULL;
    return slot;
}

/* Destructor of the maze holder. */
M709_MAZE **fn_1_10B5C(M709_MAZE **owner, s16 del)
{
    if (owner) {
        lbl_1_bss_38 = NULL;
        if (del > 0) {
            fn_1_1E8D0(owner);
        }
    }
    return owner;
}

/* Hook listener base destructor. */
M709_HOOKBASE *fn_1_10BB8(M709_HOOKBASE *base, s16 del)
{
    if (base) {
        base->listener.vtbl = lbl_1_data_E1C;
        base->hook.vtbl = lbl_1_data_E1C + 4;
        fn_1_2B434(&base->hook, 0);
        fn_1_28F28(&base->listener, 0);
        if (del > 0) {
            fn_1_1E8D0(base);
        }
    }
    return base;
}

void fn_1_10C38(void)
{
    lbl_1_bss_78 = fn_1_2100(60);
    lbl_1_bss_7C = 0.272406936f;
    lbl_1_data_B80[0].x = 0.0f;
    lbl_1_data_B80[0].y = 0.0f;
    lbl_1_data_B80[0].z = 3400.0f;
    lbl_1_data_B80[1].x = 0.0f;
    lbl_1_data_B80[1].y = 0.0f;
    lbl_1_data_B80[1].z = 3400.0f;
    lbl_1_data_B80[2].x = 0.0f;
    lbl_1_data_B80[2].y = 0.0f;
    lbl_1_data_B80[2].z = 3400.0f;
    lbl_1_data_B80[3].x = 0.0f;
    lbl_1_data_B80[3].y = 0.0f;
    lbl_1_data_B80[3].z = 3400.0f;
    lbl_1_data_BB0[0].x = 0.0f;
    lbl_1_data_BB0[0].y = 0.0f;
    lbl_1_data_BB0[0].z = 1600.0f;
    lbl_1_data_BB0[1].x = -1000.0f;
    lbl_1_data_BB0[1].y = 0.0f;
    lbl_1_data_BB0[1].z = 2400.0f;
    lbl_1_data_BB0[2].x = -500.0f;
    lbl_1_data_BB0[2].y = 0.0f;
    lbl_1_data_BB0[2].z = -700.0f;
    lbl_1_data_BB0[3].x = 1000.0f;
    lbl_1_data_BB0[3].y = 0.0f;
    lbl_1_data_BB0[3].z = 2600.0f;
    lbl_1_data_BB0[4].x = 1000.0f;
    lbl_1_data_BB0[4].y = 0.0f;
    lbl_1_data_BB0[4].z = -400.0f;
    lbl_1_data_BB0[5].x = 1500.0f;
    lbl_1_data_BB0[5].y = 0.0f;
    lbl_1_data_BB0[5].z = -2100.0f;
    lbl_1_data_BB0[6].x = 500.0f;
    lbl_1_data_BB0[6].y = 0.0f;
    lbl_1_data_BB0[6].z = 700.0f;
    lbl_1_data_BB0[7].x = -2000.0f;
    lbl_1_data_BB0[7].y = 0.0f;
    lbl_1_data_BB0[7].z = -2200.0f;
    lbl_1_data_C10[0].x = -2000.0f;
    lbl_1_data_C10[0].y = 0.0f;
    lbl_1_data_C10[0].z = 2500.0f;
    lbl_1_data_C10[1].x = 1500.0f;
    lbl_1_data_C10[1].y = 0.0f;
    lbl_1_data_C10[1].z = 2300.0f;
    lbl_1_data_C10[2].x = 1000.0f;
    lbl_1_data_C10[2].y = 0.0f;
    lbl_1_data_C10[2].z = 1400.0f;
    lbl_1_data_C10[3].x = -2000.0f;
    lbl_1_data_C10[3].y = 0.0f;
    lbl_1_data_C10[3].z = 350.0f;
    lbl_1_data_C10[4].x = -1000.0f;
    lbl_1_data_C10[4].y = 0.0f;
    lbl_1_data_C10[4].z = 350.0f;
    lbl_1_data_C10[5].x = 1500.0f;
    lbl_1_data_C10[5].y = 0.0f;
    lbl_1_data_C10[5].z = 1100.0f;
    lbl_1_data_C10[6].x = 2000.0f;
    lbl_1_data_C10[6].y = 0.0f;
    lbl_1_data_C10[6].z = 600.0f;
    lbl_1_data_C10[7].x = -2000.0f;
    lbl_1_data_C10[7].y = 0.0f;
    lbl_1_data_C10[7].z = -550.0f;
    lbl_1_data_C10[8].x = -1000.0f;
    lbl_1_data_C10[8].y = 0.0f;
    lbl_1_data_C10[8].z = -350.0f;
    lbl_1_data_C10[9].x = 0.0f;
    lbl_1_data_C10[9].y = 0.0f;
    lbl_1_data_C10[9].z = -350.0f;
    lbl_1_data_C10[10].x = 1000.0f;
    lbl_1_data_C10[10].y = 0.0f;
    lbl_1_data_C10[10].z = -1000.0f;
    lbl_1_data_C10[11].x = 2000.0f;
    lbl_1_data_C10[11].y = 0.0f;
    lbl_1_data_C10[11].z = -1400.0f;
    lbl_1_data_C10[12].x = -2000.0f;
    lbl_1_data_C10[12].y = 0.0f;
    lbl_1_data_C10[12].z = -1500.0f;
    lbl_1_data_C10[13].x = -1000.0f;
    lbl_1_data_C10[13].y = 0.0f;
    lbl_1_data_C10[13].z = -1500.0f;
    lbl_1_data_C10[14].x = -1000.0f;
    lbl_1_data_C10[14].y = 0.0f;
    lbl_1_data_C10[14].z = -2600.0f;
    lbl_1_data_C10[15].x = 0.0f;
    lbl_1_data_C10[15].y = 0.0f;
    lbl_1_data_C10[15].z = -2600.0f;
    lbl_1_data_C10[16].x = 2000.0f;
    lbl_1_data_C10[16].y = 0.0f;
    lbl_1_data_C10[16].z = -2600.0f;
}


/* The maze event handler, called through the hook. */
asm void fn_1_114A8(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_F7F0
}

/* The maze destructor, called through the hook. */
asm void fn_1_114B0(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_E390
}

/* The hook listener base destructor, called through the hook. */
asm void fn_1_114B8(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_10BB8
}

/* The goal glow draw hook, called through the hook. */
asm void fn_1_114C0(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_10668
}

/* The goal glow destructor, called through the hook. */
asm void fn_1_114C8(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_104F8
}

/* A player: its actor, motions, item model and controller (the computer's or the pad). */
M709_GPLAYER *fn_1_114D0(M709_GPLAYER *player, s32 playerNo)
{
    void **ctrl;
    void **old;
    M709_LIGHTS *lights;
    MGACTOR_PARAM param;

    fn_1_28E4C(&player->listener, 1);
    fn_1_24590(&player->recv);
    player->listener.vtbl = lbl_1_data_10DC;
    player->recv.vtbl = lbl_1_data_10DC + 4;
    player->colMask = 0x10011 << playerNo;
    player->playerNo = playerNo;
    player->unk28 = fn_1_30710(200);
    player->unk3C = 0;
    player->ctrl = NULL;
    player->motNo = -1;
    M709_VecInit(&player->mots);
    player->item = M709_NewModel(0x580017);
    player->wait = 0;
    player->unk84 = fn_1_C77C(0.0f);
    player->unk88 = 0;
    player->unk89 = 0;
    player->hook = CharModelItemHookGet(GwPlayerConf[player->playerNo].charNo, 0x10, 0);
    player->unk90 = 0;
    player->unkAC = 0.0f;
    player->grpNo = GwPlayerConf[player->playerNo].grpNo;
    fn_1_24698(&player->recv, 0);
    M709_SETSTATE(player, lbl_1_data_100C);
    param.height = 150.0f;
    param.radius = 90.0f;
    param.param = player->grpNo;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = (COL_NARROW_HOOK)fn_1_11D90;
    param.correctHook = NULL;
    {
        unsigned int mots[17] = { 0xAA0070, 0xAA0071, 0xAA0072, 0xB00003, 0xB00004, 0xB00006, 0xB00007, 0xB00008, 0xB0000A, 0xB00009,
            0xB0000D, 0xB0000E, 0xB00010, 0xB00011, 0xB00015, 0xB00015, 0 };
        player->actor = MgPlayerCreate(playerNo, &param, 0x10, lbl_1_rodata_19F8[player->playerNo], 1, mots);
    }
    player->model = player->actor->actor->mdlId;
    player->charNo = player->actor->charNo;
    Hu3DModelLayerSet(player->model, 3);
    CharEffectLayerSet(3);
    Hu3DModelCameraSet(player->model, lbl_1_rodata_19F8[player->playerNo]);
    MgActorColMaskSet(player->actor->actor, player->colMask);
    Hu3DModelShadowSet(player->model);
    if (player->playerNo != 0) {
        Hu3DModelAttrSet(player->model, 1);
    }
    Hu3DModelAttrSet(player->model, 0x40000);
    player->pos.x = 0.0f;
    player->pos.y = 0.0f;
    player->pos.z = 0.0f;
    player->vel.x = 0.0f;
    player->vel.y = 0.0f;
    player->vel.z = 0.0f;
    player->pos.x = lbl_1_data_FF4[0].x;
    player->pos.y = lbl_1_data_FF4[0].y;
    player->pos.z = lbl_1_data_FF4[0].z;
    player->rotY = 180.0f;
    player->unk2C = 0;
    player->phase = 0;
    player->unk98 = 0;
    player->unk9C = 0;
    player->unkA0 = 0;
    player->unkA4 = 0;
    player->unkA8 = 0;
    MgActorPosSetHit(player->actor, &player->pos);
    Hu3DModelPosSetV(player->model, &player->pos);
    Hu3DModelRotSet(player->model, 0.0f, 180.0f, 0.0f);
    MgActorRotYSet(player->actor->actor, player->rotY);
    MgPlayerAttrSet(player->actor, 1);
    ctrl = fn_1_11CC4(player, playerNo);
    if (player->ctrl != ctrl) {
        old = player->ctrl;
        if (old) {
            old = M709_VDEL(old, 1);
        }
        player->ctrl = ctrl;
    }
    player->mots.size = 0;
    fn_1_139B0(player, 0xB00000);
    fn_1_139B0(player, 0xAA0070);
    fn_1_139B0(player, 0xAA0071);
    fn_1_139B0(player, 0xB00002);
    fn_1_139B0(player, 0xAA0072);
    fn_1_139B0(player, 0xB0000E);
    fn_1_139B0(player, 0xAA0078);
    fn_1_139B0(player, 0xB0001A);
    fn_1_139B0(player, 0xB0001C);
    fn_1_139B0(player, 0xAA0031);
    fn_1_139B0(player, 0xB00006);
    fn_1_139B0(player, 0xAA0058);
    fn_1_139B0(player, 0xAA006B);
    fn_1_139B0(player, 0xAA003C);
    CharMotionDataClose(player->charNo);
    MgPlayerDespawnSet(player->actor->actor);
    lights = M709_Lights();
    fn_1_C0D8(lights, player->playerNo, player->model);
    fn_1_2D35C(player->item, 3);
    fn_1_2D394(player->item, lbl_1_rodata_19F8[player->playerNo]);
    fn_1_2CFC8(player->item, 0x40000001);
    fn_1_2D2DC(player->item, 1.0f);
    Hu3DModelHookSet(player->model, player->hook, player->item->id);
    fn_1_C0D8(lights, player->playerNo, player->item->id);
    Hu3DModelScaleSet(player->model, 0.9f, 0.9f, 0.9f);
    return player;
}

/* Player destructor. */
M709_GPLAYER *fn_1_11B84(M709_GPLAYER *player, s16 del)
{
    if (player) {
        player->listener.vtbl = lbl_1_data_10DC;
        player->recv.vtbl = lbl_1_data_10DC + 4;
        MgPlayerColDisable(player->actor->actor);
        M709_ModelFree(&player->item);
        if (&player->mots && &player->mots && &player->mots && M709_VecData(&player->mots)) {
            M709_VecFree(&player->mots);
        }
        if (&player->ctrl) {
            void **ctrl = player->ctrl;
            if (ctrl) {
                ctrl = M709_VDEL(ctrl, 1);
            }
        }
        fn_1_245AC(&player->recv, 0);
        fn_1_28F28(&player->listener, 0);
        if (del > 0) {
            fn_1_1E8D0(player);
        }
    }
    return player;
}

/* Make the player's controller: the computer for a computer player, else the pad. */
void **fn_1_11CC4(M709_GPLAYER *player, s32 playerNo)
{
    if (GwPlayerConf[playerNo].type != 0) {
        M709_COMCTRL *com = fn_1_1E7D0(sizeof(M709_COMCTRL));
        if (com) {
            com = fn_1_370(com, player, playerNo, GwPlayerConf[playerNo].comDif);
        }
        return (void **)com;
    }
    else {
        M709_PADCTRL *pad = fn_1_1E7D0(sizeof(M709_PADCTRL));
        if (pad) {
            pad = fn_1_70(pad, player);
        }
        return (void **)pad;
    }
}

/* The actor's narrow-phase hook: bumping into another player counts a bump. */
BOOL fn_1_11D90(MGACTOR *actor, MGACTOR *other)
{
    if ((s32)other->attr != 0) {
        return 0;
    }
    else {
        M709_WORLD *world = M709_World();
        M709_GPLAYER *player = (M709_GPLAYER *)fn_1_9230(world, other->mdlId);
        fn_1_11E04(player);
        return 1;
    }
}

/* Count a bump: after a random number of them the player reacts. */
void fn_1_11E04(M709_GPLAYER *player)
{
    player->unk90++;
    if (player->unk90 >= player->unk28) {
        player->unk28 = fn_1_30710(100);
        player->unk90 = 0;
        player->unk3C = 1;
    }
}

/* The idle state: nothing to do. */
void fn_1_11E64(M709_GPLAYER *player)
{
}

/* The opening walk: walk to the start mark, wait a moment, then walk to the maze entrance. */
void fn_1_11E68(M709_GPLAYER *player)
{
    M709_WORLD *world = M709_World();
    M709_INFO *info = &world->info[player->playerNo];
    HuVecF dir = lbl_1_rodata_1D5C;

    switch (player->phase) {
        case 0:
            PSVECSubtract(lbl_1_data_1000, &player->pos, &dir);
            if (dir.x != 0.0f || dir.y != 0.0f || dir.z != 0.0f) {
                PSVECNormalize(&dir, &dir);
            }
            PSVECScale(&dir, &dir, 7.0f);
            PSVECAdd(&player->pos, &dir, &player->pos);
            Hu3DModelPosSetV(player->model, &player->pos);
            if (M709_Sqrt(PSVECSquareDistance(&player->pos, lbl_1_data_1000)) <= 50.0) {
                player->wait = fn_1_C77C(2.5f);
                fn_1_138C4(player, 1, 0, 0, 8.0f);
                player->phase = 1;
            }
            break;
        case 1:
            if (M709_Tick(&player->wait)) {
                fn_1_138C4(player, 2, 0, 0, 8.0f);
                player->phase = 2;
            }
            break;
        case 2: {
            HuVecF target = lbl_1_rodata_1D68;
            PSVECSubtract(&target, &player->pos, &dir);
            if (dir.x != 0.0f || dir.y != 0.0f || dir.z != 0.0f) {
                PSVECNormalize(&dir, &dir);
            }
            PSVECScale(&dir, &dir, 5.0f);
            PSVECAdd(&player->pos, &dir, &player->pos);
            Hu3DModelPosSetV(player->model, &player->pos);
            if (M709_Sqrt(PSVECSquareDistance(&player->pos, &target)) <= 50.0) {
                fn_1_138C4(player, 1, 0, 0, 8.0f);
                player->phase = 0;
                M709_SETSTATE(player, lbl_1_data_1018);
            }
            break;
        }
    }
}

/* The play state: move by the controller, then read the actor's position and facing back. */
void fn_1_12464(M709_GPLAYER *player)
{
    M709_WORLD *world = M709_World();
    M709_INFO *info = &world->info[player->playerNo];

    fn_1_13A24(player);
    fn_1_13F50(player);
    MgActorPosGet(player->actor->actor, &player->pos);
    MgActorRotYGet(player->actor->actor, &player->rotY);
}

/* The ending: wait, then run off toward the back of the stage and stop with a puff of dust. */
void fn_1_124FC(M709_GPLAYER *player)
{
    M709_WORLD *world = M709_World();
    M709_INFO *info = &world->info[player->playerNo];

    switch (player->unk98) {
        case 0:
            if (M709_Tick(&player->wait)) {
                fn_1_138C4(player, 3, 0, 0, 8.0f);
                player->unk98 = 1;
            }
            break;
        case 1: {
            HuVecF dir = lbl_1_rodata_1DA4;
            HuVecF target = lbl_1_rodata_1DB0;
            target.z = -6000.0f;
            PSVECSubtract(&target, &player->pos, &dir);
            if (dir.x != 0.0f || dir.y != 0.0f || dir.z != 0.0f) {
                PSVECNormalize(&dir, &dir);
            }
            PSVECScale(&dir, &dir, 10.0f);
            PSVECAdd(&player->pos, &dir, &player->pos);
            Hu3DModelPosSetV(player->model, &player->pos);
            if (M709_Sqrt(PSVECSquareDistance(&player->pos, &target)) <= 50.0) {
                CharModelHookDustCreate(player->charNo, player->hook);
                fn_1_138C4(player, 0, 0, 0, 8.0f);
                player->unk98 = 0;
                M709_SETSTATE(player, lbl_1_data_1024);
            }
            break;
        }
    }
}

/* The re-entry: stand at the front of the stage, then walk forward onto it. */
void fn_1_128A0(M709_GPLAYER *player)
{
    M709_WORLD *world = M709_World();
    M709_INFO *info = &world->info[player->playerNo];

    switch (player->unk9C) {
        case 0: {
            HuVecF start = lbl_1_rodata_1DC4;
            start.z = 3200.0f;
            player->pos.x = start.x;
            player->pos.y = start.y;
            player->pos.z = start.z;
            Hu3DModelPosSetV(player->model, &player->pos);
            Hu3DModelRotSet(player->model, 0.0f, 0.0f, 0.0f);
            fn_1_138C4(player, 3, 0, 0, 8.0f);
            player->unk9C = 1;
            break;
        }
        case 1: {
            HuVecF dir = lbl_1_rodata_1DD0;
            HuVecF target = lbl_1_rodata_1DDC;
            target.z = 3800.0f;
            PSVECSubtract(&target, &player->pos, &dir);
            if (dir.x != 0.0f || dir.y != 0.0f || dir.z != 0.0f) {
                PSVECNormalize(&dir, &dir);
            }
            PSVECScale(&dir, &dir, 10.0f);
            PSVECAdd(&player->pos, &dir, &player->pos);
            Hu3DModelPosSetV(player->model, &player->pos);
            if (M709_Sqrt(PSVECSquareDistance(&player->pos, &target)) <= 50.0) {
                fn_1_138C4(player, 0, 0, 0, 8.0f);
                player->unk9C = 0;
                M709_SETSTATE(player, lbl_1_data_1030);
            }
            break;
        }
    }
}

/* The respawn: play a motion for a second and a half, then put the actor back and start playing. */
void fn_1_12C94(M709_GPLAYER *player)
{
    switch (player->unkA0) {
        case 0:
            player->wait = fn_1_C77C(1.5f);
            fn_1_138C4(player, 6, 0, 0, 8.0f);
            player->unkA0 = 1;
            break;
        case 1:
            if (M709_Tick(&player->wait)) {
                fn_1_138C4(player, 1, 0, 0, 8.0f);
                MgPlayerSpawn(player->actor, &player->pos);
                MgPlayerAttrReset(player->actor, 1);
                player->unkA0 = 0;
                M709_SETSTATE(player, lbl_1_data_103C);
            }
            break;
    }
}

/* The fall back: after a hit, turn away from the last mark reached, then turn round and walk back to it. */
void fn_1_12DE0(M709_GPLAYER *player)
{
    M709_WORLD *world = M709_World();
    M709_INFO *info = &world->info[player->playerNo];
    float from[4] = { 180.0f, 270.0f, 0.0f, 90.0f };
    float to[4] = { 0.0f, 90.0f, 180.0f, 270.0f };

    switch (player->unkA4) {
        case 0:
            if (M709_Tick(&player->wait)) {
                if (GwPlayerConf[player->playerNo].type == 0) {
                    omVibrate(player->playerNo, 0x2D, 7, 3);
                }
                {
                    s16 pan = fn_1_19C10(lbl_1_rodata_19F8[player->playerNo], &player->pos);
                    CharFXPlayPan(player->charNo, 0x204, pan);
                }
                fn_1_138C4(player, 7, 0, 1, 8.0f);
                player->unkA4 = 1;
            }
            break;
        case 1: {
            HuVecF dir = lbl_1_rodata_1E14;
            if (Hu3DMotionEndCheck(player->model)) {
                if (info->pos.x - info->mark.x >= 100.0f) {
                    player->unkA8 = 3;
                }
                if (info->pos.x - info->mark.x <= -100.0f) {
                    player->unkA8 = 1;
                }
                if (info->pos.z - info->mark.z >= 100.0f) {
                    player->unkA8 = 2;
                }
                if (info->pos.z - info->mark.z <= -100.0f) {
                    player->unkA8 = 0;
                }
                player->rotY = from[player->unkA8];
                MgActorRotYSet(player->actor->actor, player->rotY);
                MgActorPosSetRaw(player->actor->actor, &player->pos);
                Hu3DModelPosSetV(player->model, &player->pos);
                Hu3DModelRotSet(player->model, 0.0f, player->rotY, 0.0f);
                PSVECSubtract(&info->mark, &player->pos, &dir);
                if (dir.x != 0.0f || dir.y != 0.0f || dir.z != 0.0f) {
                    PSVECNormalize(&dir, &dir);
                }
                fn_1_138C4(player, 8, 0, 0, 8.0f);
                player->unkA4 = 2;
            }
            break;
        }
        case 2: {
            HuVecF dir = lbl_1_rodata_1E20;
            float step = (to[player->unkA8] - from[player->unkA8]) / 10.0f;
            float diff = to[player->unkA8] - player->rotY;
            if ((diff < 0.0f ? -diff : diff) > (step < 0.0f ? -step : step)) {
                player->rotY += step;
            }
            else {
                player->rotY = to[player->unkA8];
            }
            PSVECSubtract(&info->mark, &player->pos, &dir);
            if (dir.x != 0.0f || dir.y != 0.0f || dir.z != 0.0f) {
                PSVECNormalize(&dir, &dir);
            }
            PSVECScale(&dir, &dir, 10.0f);
            PSVECAdd(&player->pos, &dir, &player->pos);
            MgActorRotYSet(player->actor->actor, player->rotY);
            MgActorPosSetHit(player->actor, &player->pos);
            Hu3DModelPosSetV(player->model, &player->pos);
            Hu3DModelRotSet(player->model, 0.0f, player->rotY, 0.0f);
            if (M709_Sqrt(PSVECSquareDistance(&player->pos, &info->mark)) <= 30.000002f) {
                player->unkA4 = 3;
            }
            break;
        }
        case 3:
            MgPlayerAttrReset(player->actor, 1);
            MgPlayerSpawn(player->actor, &player->pos);
            fn_1_138C4(player, 1, 0, 0, 8.0f);
            player->unkA4 = 0;
            M709_SETSTATE(player, lbl_1_data_1048);
            break;
    }
}

/* Player update: run the controller and the current state, keep the spot light over the player's
   head, and switch the collision mask by which part of the stage the player is in. */
void fn_1_13554(M709_GPLAYER *player)
{
    M709_LIGHTS *lights = M709_Lights();
    M709_CTRL *ctrl = (M709_CTRL *)player->ctrl;
    HuVecF head = lbl_1_rodata_1E40;

    head.x = player->pos.x;
    head.y = player->pos.y + 350.0;
    head.z = player->pos.z;
    fn_1_0(ctrl);
    if (fn_1_1E688(&player->state)) {
        M709_CALLPTMF1(player->state, player);
    }
    fn_1_BEFC(lights, player->unk89, player->playerNo, head);
    if (player->pos.z >= 1000.0f) {
        player->colMask = 0x10011 << player->playerNo;
    }
    else if (player->pos.z <= -1000.0f) {
        player->colMask = (0x10011 << player->playerNo) << 8;
    }
    else {
        player->colMask = (0x10011 << player->playerNo) << 4;
    }
    MgActorColMaskSet(player->actor->actor, player->colMask);
}

/* Place a player for the result: winners on the podium spots for the number of winners, the others
   in a row behind. */
void fn_1_136D8(M709_GPLAYER *player)
{
    M709_WORLD *world = M709_World();
    M709_INFO *info = &world->info[player->playerNo];
    s32 losers = 3 - world->winCount;

    if (info->won) {
        const HuVecF *spot = &lbl_1_rodata_1C74[lbl_1_rodata_1CB0[world->winCount][lbl_1_bss_94]];
        player->pos.x = spot->x;
        player->pos.y = spot->y;
        player->pos.z = spot->z;
        lbl_1_bss_94++;
    }
    else {
        float x = -90.0 * losers + 180.0 * lbl_1_bss_98;
        player->pos.x = x;
        player->pos.y = 270.0f;
        player->pos.z = -300.0f;
        lbl_1_bss_98++;
    }
    Hu3DModelPosSetV(player->model, &player->pos);
    M709_SETSTATE(player, lbl_1_data_1054);
}

/* Change the player's motion: at once (mode 1) or blended over a few frames, looping unless once. */
void fn_1_138C4(M709_GPLAYER *player, u32 no, u8 mode, u8 once, float shift)
{
    M709_MOTSET(player, no, mode, once, shift);
}

/* Load one of the player's motions and add it to the list. */
void fn_1_139B0(M709_GPLAYER *player, u32 dataNum)
{
    s16 motId = CharMotionCreate(player->charNo, dataNum);
    fn_1_1497C(&player->mots, (s16 *)M709_VecData(&player->mots) + player->mots.size, 1, &motId);
}

/* Check the player against the lane's doors: walking into a door on a cell knocks the player back
   with a hit effect; walking into a door between cells drops the player through. */
void fn_1_13A24(M709_GPLAYER *player)
{
    M709_WORLD *world = M709_World();
    M709_INFO *info = &world->info[player->playerNo];
    s32 unused = 0;
    float faces[4] = { 0.0f, 90.0f, 180.0f, 270.0f };
    HuVecF rot = lbl_1_rodata_1E90;
    s32 i;
    M709_DOOR *door;

    for (i = 0; i < 12; i++) {
        door = &world->doors[player->playerNo][i];
        if (M709_Sqrt(PSVECSquareDistance(&player->pos, &door->pos)) <= door->radius) {
            player->unk2C = door->kind;
            switch (player->unk2C) {
                case 1: {
                    HuVecF hit;
                    hit.x = info->pos.x;
                    hit.y = info->pos.y;
                    hit.z = info->pos.z;
                    hit.y += 100.0f;
                    MgPlayerAttrSet(player->actor, 1);
                    MgPlayerDespawnSet(player->actor->actor);
                    door->kind = 0;
                    info->unk34 = 1;
                    world->flags[player->playerNo][door->cell * 2] = 1;
                    fn_1_19584(lbl_1_rodata_1C64[player->playerNo]);
                    if (GwPlayerConf[player->playerNo].type == 0) {
                        omVibrate(player->playerNo, 0x2D, 7, 3);
                    }
                    if (door->cell >= 5 && door->cell < 7) {
                        if (info->pos.x <= door->pos.x) {
                            rot.y = 90.0f;
                            hit.x += 50.0f;
                        }
                        else {
                            rot.y = 270.0f;
                            hit.x -= 50.0f;
                        }
                    }
                    else if (info->pos.z <= door->pos.z) {
                        rot.y = 0.0f;
                        hit.z += 50.0f;
                    }
                    else {
                        rot.y = 180.0f;
                        hit.z -= 50.0f;
                    }
                    CharEffectHitCreate(lbl_1_rodata_19F8[player->playerNo], &hit, &rot);
                    M709_SETSTATE(player, lbl_1_data_1060);
                    break;
                }
                case 2: {
                    M709_PITS *pit;
                    MgPlayerAttrSet(player->actor, 1);
                    MgPlayerDespawnSet(player->actor->actor);
                    info->unk34 = 2;
                    player->wait = fn_1_C77C(0.5f);
                    pit = lbl_1_bss_30;
                    fn_1_18650(pit, player->playerNo, door);
                    player->unkA4 = 0;
                    M709_SETSTATE(player, lbl_1_data_106C);
                    break;
                }
            }
        }
    }
}

/* Goal check, one player a frame: past the lane's last node the player has won. */
void fn_1_13F50(M709_GPLAYER *player)
{
    M709_WORLD *world = M709_World();
    M709_INFO *info = &world->info[player->playerNo];
    s32 frame = world->frame;

    if (frame % 4 == player->playerNo && info->pos.z <= world->nodes[player->playerNo][44].pos.z + 100.0f) {
        info->atGoal = TRUE;
        info->won = TRUE;
        world->winCount++;
        M709_SETSTATE(player, lbl_1_data_1078);
    }
}

/* Player events: the opening, the countdown, the go, the goal and the result poses. */
void fn_1_14048(M709_GPLAYER *player, M709_EVMSG *msg)
{
    M709_WORLD *world = M709_World();
    M709_INFO *info = &world->info[player->playerNo];
    M709_LIGHTS *lights = M709_Lights();
    HuVecF zero = lbl_1_rodata_1EA4;

    switch (msg->p1) {
        case 0:
            if (player->playerNo == 0) {
                player->unk89 = 1;
                M709_MOTSET(player, 2, 0, 0, 8.0f);
                player->unk84 = fn_1_C77C(0.7f);
                M709_SETSTATE(player, lbl_1_data_1084);
            }
            break;
        case 1: {
            HuVecF *start;
            player->unk89 = 0;
            M709_MOTSET(player, 1, 0, 0, 8.0f);
            start = &lbl_1_data_E60[player->playerNo];
            player->pos.x = start->x;
            player->pos.y = start->y;
            player->pos.z = start->z;
            MgActorPosSetHit(player->actor, &player->pos);
            Hu3DModelPosSetV(player->model, &player->pos);
            MgActorRotYSet(player->actor->actor, player->rotY);
            MgPlayerSpawn(player->actor, &player->pos);
            Hu3DModelAttrReset(player->model, 1);
            M709_SETSTATE(player, lbl_1_data_1090);
            break;
        }
        case 3:
            MgPlayerAttrReset(player->actor, 1);
            break;
        case 6:
            MgPlayerDespawnSet(player->actor->actor);
            MgPlayerAttrSet(player->actor, 1);
            if (world->winCount) {
                if (info->won) {
                    CharModelHookDustCreate(player->charNo, player->hook);
                    M709_MOTSET(player, 0, 0, 0, 16.0f);
                    player->wait = fn_1_C77C(2.0f);
                }
                else {
                    M709_MOTSET(player, 1, 0, 0, 16.0f);
                }
            }
            else {
                CharModelHookDustCreate(player->charNo, player->hook);
                M709_MOTSET(player, 0, 0, 0, 16.0f);
            }
            M709_SETSTATE(player, lbl_1_data_109C);
            break;
        case 8:
            if (world->winCount) {
                if (!info->won) {
                    Hu3DModelAttrSet(player->model, 1);
                }
                else {
                    M709_SETSTATE(player, lbl_1_data_10A8);
                }
            }
            break;
        case 9:
            if (world->info[player->playerNo].won) {
                M709_MOTSET(player, 10, 0, 1, 8.0f);
            }
            else {
                M709_MOTSET(player, 9, 0, 1, 8.0f);
            }
            break;
    }
}

/* from m727DLL/scorebox:fn_1_2343C */
M709_VECTOR *fn_1_146E4(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M709_VecData(vec)) {
            M709_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

/* from m727DLL/scorebox:fn_1_23500 */
M709_VECTOR *fn_1_14778(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M709_VecData(vec)) {
            M709_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

/* from m727DLL/game:fn_1_FE0 */
void **fn_1_14804(void **ptr, s16 del)
{
    void *obj;
    if (ptr) {
        obj = *ptr;
        if (obj) {
            obj = M709_VDEL(obj, 1);
        }
        if (del > 0) {
            fn_1_1E8D0(ptr);
        }
    }
    return ptr;
}

/* from m777DLL/game:fn_1_F54 */
M709_VECTOR *fn_1_14880(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M709_VecData(vec)) {
            M709_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

/* vector<s16>::at. */
s16 *fn_1_14904(M709_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M709_STDERR, lbl_1_data_1100);
        fn_800F6464();
    }
    return (s16 *)M709_VecData(vec) + i;
}

/* vector<s16>::insert(pos, n, value), as this MSL writes it: grow by doubling when full. */
void fn_1_1497C(M709_VECTOR *vec, s16 *pos, u32 n, s16 *value)
{
    u32 max;
    s16 *end;
    s32 tail;
    s16 *src;
    s16 *dst;
    u32 k;
    s32 idx;
    s16 *old;
    u32 cap;
    u32 newSize;
    s16 *buf;

    if (n == 0) {
        return;
    }
    max = 0x7FFFFFFF;
    if (n > max || vec->size > max - n) {
        fprintf(M709_STDERR, lbl_1_data_111E);
        fn_800F6464();
    }
    if (vec->size + n <= vec->cap) {
        end = (s16 *)vec->data + vec->size;
        tail = end - pos;
        src = value;
        if (end - (tail - n) <= src && src < end) {
            src += n;
        }
        if (tail != 0) {
            dst = end + n;
            dst -= end - pos;
            memmove(dst, pos, (end - pos) * sizeof(s16));
        }
        for (dst = pos, k = n; k != 0; k--) {
            *dst++ = *src;
        }
        vec->size += n;
    }
    else {
        idx = pos - (s16 *)vec->data;
        old = vec->data;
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
        buf = fn_1_1E7D0(cap * sizeof(s16));
        if (buf == NULL) {
            fprintf(M709_STDERR, lbl_1_data_113B);
            fn_800F6464();
        }
        vec->data = buf;
        for (dst = (s16 *)vec->data + idx, k = n; k != 0; k--) {
            *dst++ = *value;
        }
        if (old) {
            memcpy(vec->data, old, (old + idx - old) * sizeof(s16));
            memcpy((s16 *)vec->data + idx + n, old + idx, (old + vec->size - (old + idx)) * sizeof(s16));
            fn_1_1E8D0(old);
        }
        vec->size = newSize;
        vec->cap = cap;
    }
}

void fn_1_14D2C(void)
{
    lbl_1_bss_80 = fn_1_2100(60);
    lbl_1_bss_84 = 0.272406936f;
    lbl_1_data_E60[0].x = 0.0f;
    lbl_1_data_E60[0].y = 0.0f;
    lbl_1_data_E60[0].z = 3400.0f;
    lbl_1_data_E60[1].x = 0.0f;
    lbl_1_data_E60[1].y = 0.0f;
    lbl_1_data_E60[1].z = 3400.0f;
    lbl_1_data_E60[2].x = 0.0f;
    lbl_1_data_E60[2].y = 0.0f;
    lbl_1_data_E60[2].z = 3400.0f;
    lbl_1_data_E60[3].x = 0.0f;
    lbl_1_data_E60[3].y = 0.0f;
    lbl_1_data_E60[3].z = 3400.0f;
    lbl_1_data_E90[0].x = 0.0f;
    lbl_1_data_E90[0].y = 0.0f;
    lbl_1_data_E90[0].z = 1600.0f;
    lbl_1_data_E90[1].x = -1000.0f;
    lbl_1_data_E90[1].y = 0.0f;
    lbl_1_data_E90[1].z = 2400.0f;
    lbl_1_data_E90[2].x = -500.0f;
    lbl_1_data_E90[2].y = 0.0f;
    lbl_1_data_E90[2].z = -700.0f;
    lbl_1_data_E90[3].x = 1000.0f;
    lbl_1_data_E90[3].y = 0.0f;
    lbl_1_data_E90[3].z = 2600.0f;
    lbl_1_data_E90[4].x = 1000.0f;
    lbl_1_data_E90[4].y = 0.0f;
    lbl_1_data_E90[4].z = -400.0f;
    lbl_1_data_E90[5].x = 1500.0f;
    lbl_1_data_E90[5].y = 0.0f;
    lbl_1_data_E90[5].z = -2100.0f;
    lbl_1_data_E90[6].x = 500.0f;
    lbl_1_data_E90[6].y = 0.0f;
    lbl_1_data_E90[6].z = 700.0f;
    lbl_1_data_E90[7].x = -2000.0f;
    lbl_1_data_E90[7].y = 0.0f;
    lbl_1_data_E90[7].z = -2200.0f;
    lbl_1_data_EF0[0] = -2000.0f;
    lbl_1_data_EF0[1] = 0.0f;
    lbl_1_data_EF0[2] = 2500.0f;
    lbl_1_data_EF0[3] = 1500.0f;
    lbl_1_data_EF0[4] = 0.0f;
    lbl_1_data_EF0[5] = 2300.0f;
    lbl_1_data_EF0[6] = 1000.0f;
    lbl_1_data_EF0[7] = 0.0f;
    lbl_1_data_EF0[8] = 1400.0f;
    lbl_1_data_EF0[9] = -2000.0f;
    lbl_1_data_EF0[10] = 0.0f;
    lbl_1_data_EF0[11] = 350.0f;
    lbl_1_data_EF0[12] = -1000.0f;
    lbl_1_data_EF0[13] = 0.0f;
    lbl_1_data_EF0[14] = 350.0f;
    lbl_1_data_EF0[15] = 1500.0f;
    lbl_1_data_EF0[16] = 0.0f;
    lbl_1_data_EF0[17] = 1100.0f;
    lbl_1_data_EF0[18] = 2000.0f;
    lbl_1_data_EF0[19] = 0.0f;
    lbl_1_data_EF0[20] = 600.0f;
    lbl_1_data_EF0[21] = -2000.0f;
    lbl_1_data_EF0[22] = 0.0f;
    lbl_1_data_EF0[23] = -550.0f;
    lbl_1_data_EF0[24] = -1000.0f;
    lbl_1_data_EF0[25] = 0.0f;
    lbl_1_data_EF0[26] = -350.0f;
    lbl_1_data_EF0[27] = 0.0f;
    lbl_1_data_EF0[28] = 0.0f;
    lbl_1_data_EF0[29] = -350.0f;
    lbl_1_data_EF0[30] = 1000.0f;
    lbl_1_data_EF0[31] = 0.0f;
    lbl_1_data_EF0[32] = -1000.0f;
    lbl_1_data_EF0[33] = 2000.0f;
    lbl_1_data_EF0[34] = 0.0f;
    lbl_1_data_EF0[35] = -1400.0f;
    lbl_1_data_EF0[36] = -2000.0f;
    lbl_1_data_EF0[37] = 0.0f;
    lbl_1_data_EF0[38] = -1500.0f;
    lbl_1_data_EF0[39] = -1000.0f;
    lbl_1_data_EF0[40] = 0.0f;
    lbl_1_data_EF0[41] = -1500.0f;
    lbl_1_data_EF0[42] = -1000.0f;
    lbl_1_data_EF0[43] = 0.0f;
    lbl_1_data_EF0[44] = -2600.0f;
    lbl_1_data_EF0[45] = 0.0f;
    lbl_1_data_EF0[46] = 0.0f;
    lbl_1_data_EF0[47] = -2600.0f;
    lbl_1_data_EF0[48] = 2000.0f;
    lbl_1_data_EF0[49] = 0.0f;
    lbl_1_data_EF0[50] = -2600.0f;
    lbl_1_bss_88 = fn_1_212C(2);
    lbl_1_bss_8C = fn_1_2134(3.5);
    lbl_1_bss_90 = fn_1_2134(3.5);
    lbl_1_data_FF4[0].z = 4350.0f;
    lbl_1_data_1000[0].z = 3800.0f;
}


/* The player event handler, called through its receiver. */
asm void fn_1_15630(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_14048
}

/* The player destructor, called through its receiver. */
asm void fn_1_15638(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_11B84
}

/* Load a sprite animation and keep it in memory. */
ANIMDATA *fn_1_15640(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    HuSprAnimLock(anim);
    return anim;
}

/* The camera object: make every camera and aim the debug camera at the default view. */
M709_CAMOBJ *fn_1_1568C(M709_CAMOBJ *obj)
{
    fn_1_28E4C(&obj->listener, 8);
    fn_1_24590(&obj->recv);
    obj->listener.vtbl = lbl_1_data_12F0;
    obj->recv.vtbl = lbl_1_data_12F0 + 4;
    fn_1_23710(&obj->dbg);
    obj->unkCC = 0;
    obj->motModel = -1;
    M709_SETSTATE(obj, lbl_1_data_12B4);
    fn_1_24698(&obj->recv, 0);
    Hu3DCameraCreate(0xF);
    Hu3DBGColorSet(0, 0, 0);
    fn_1_21D94(&obj->dbg.cam, (M709_CAMQUAT *)lbl_1_rodata_219C);
    return obj;
}

/* Camera object destructor. */
M709_CAMOBJ *fn_1_1576C(M709_CAMOBJ *obj, s16 del)
{
    if (obj) {
        obj->listener.vtbl = lbl_1_data_12F0;
        obj->recv.vtbl = lbl_1_data_12F0 + 4;
        fn_1_245AC(&obj->recv, 0);
        fn_1_28F28(&obj->listener, 0);
        if (del > 0) {
            fn_1_1E8D0(obj);
        }
    }
    return obj;
}

/* Camera object update: run the current state. */
void fn_1_157EC(M709_CAMOBJ *obj)
{
    if (fn_1_1E688(&obj->state)) {
        M709_CALLPTMF1(obj->state, obj);
    }
}

/* The camera's idle state. */
void fn_1_15834(M709_CAMOBJ *obj)
{
}

/* Drop the opening motion model and go idle. */
void fn_1_15838(M709_CAMOBJ *obj)
{
    Hu3DModelKill(obj->motModel);
    M709_SETSTATE(obj, lbl_1_data_12C0);
}

/* Split the screen into the four players' quarters. */
void fn_1_158A4(M709_CAMOBJ *obj)
{
    M709_SplitView();
}

/* Follow each player: a camera above and behind them, looking a little ahead. */
void fn_1_159B4(M709_CAMOBJ *obj)
{
    M709_WORLD *world = M709_World();
    s32 i;
    M709_INFO *info;

    for (i = 0; i < 4; i++) {
        info = &world->info[i];
        {
            HuVecF pos = lbl_1_rodata_21C8;
            HuVecF up = lbl_1_rodata_21D4;
            HuVecF target = lbl_1_rodata_21E0;
            pos.x = info->pos.x;
            pos.y = 600.0f;
            pos.z = info->pos.z + 600.0f;
            target.x = info->pos.x;
            target.y = 0.0f;
            target.z = info->pos.z - 100.0f;
            Hu3DCameraPosSetV(lbl_1_rodata_1F40[i], &pos, &up, &target);
        }
    }
}

/* The result view: only the winners' cameras stay, full screen, and the goal models show in all. */
void fn_1_15B5C(M709_CAMOBJ *obj)
{
    M709_WORLD *world = M709_World();
    M709_MAZE *maze = M709_Maze();
    s32 i;
    s32 j;
    M709_INFO *info;

    for (i = 0; i < 4; i++) {
        info = &world->info[i];
        if (!info->won) {
            Hu3DCameraViewportSet(lbl_1_rodata_1F40[i], 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
            Hu3DCameraScissorSet(lbl_1_rodata_1F40[i], 0, 0, 0, 0);
        }
        else {
            Hu3DCameraViewportSet(lbl_1_rodata_1F40[i], 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
            Hu3DCameraScissorSet(lbl_1_rodata_1F40[i], 0, 0, 640, 480);
        }
    }
    for (j = 0; j < 4; j++) {
        fn_1_1FD34(&obj->cams[j]);
        fn_1_21D94(&obj->cams[j], (M709_CAMQUAT *)lbl_1_rodata_219C);
        fn_1_1FEEC(&obj->cams[j], lbl_1_rodata_1F40[j]);
    }
    Hu3DModelCameraInfoSet(maze->unk4D8->id, 0xF);
    M709_SETSTATE(obj, lbl_1_data_12CC);
}

/* Camera events: on the countdown split the screen and follow the players; on the result show the winners. */
void fn_1_15DB0(M709_CAMOBJ *obj, M709_EVMSG *msg)
{
    M709_WORLD *world = M709_World();

    switch (msg->p1) {
        case 1:
            M709_SplitView();
            M709_SETSTATE(obj, lbl_1_data_12D8);
            break;
        case 8:
            if (world->winCount) {
                M709_SETSTATE(obj, lbl_1_data_12E4);
            }
            break;
    }
}

/* Drop the opening motion model. */
void fn_1_15F78(M709_CAMOBJ *obj)
{
    Hu3DModelKill(obj->motModel);
}

void fn_1_15FAC(void)
{
    lbl_1_bss_A0 = fn_1_2100(60);
    lbl_1_bss_A4 = 0.272406936f;
    lbl_1_data_1158[0].x = 0.0f;
    lbl_1_data_1158[0].y = 0.0f;
    lbl_1_data_1158[0].z = 3400.0f;
    lbl_1_data_1158[1].x = 0.0f;
    lbl_1_data_1158[1].y = 0.0f;
    lbl_1_data_1158[1].z = 3400.0f;
    lbl_1_data_1158[2].x = 0.0f;
    lbl_1_data_1158[2].y = 0.0f;
    lbl_1_data_1158[2].z = 3400.0f;
    lbl_1_data_1158[3].x = 0.0f;
    lbl_1_data_1158[3].y = 0.0f;
    lbl_1_data_1158[3].z = 3400.0f;
    lbl_1_data_1188[0].x = 0.0f;
    lbl_1_data_1188[0].y = 0.0f;
    lbl_1_data_1188[0].z = 1600.0f;
    lbl_1_data_1188[1].x = -1000.0f;
    lbl_1_data_1188[1].y = 0.0f;
    lbl_1_data_1188[1].z = 2400.0f;
    lbl_1_data_1188[2].x = -500.0f;
    lbl_1_data_1188[2].y = 0.0f;
    lbl_1_data_1188[2].z = -700.0f;
    lbl_1_data_1188[3].x = 1000.0f;
    lbl_1_data_1188[3].y = 0.0f;
    lbl_1_data_1188[3].z = 2600.0f;
    lbl_1_data_1188[4].x = 1000.0f;
    lbl_1_data_1188[4].y = 0.0f;
    lbl_1_data_1188[4].z = -400.0f;
    lbl_1_data_1188[5].x = 1500.0f;
    lbl_1_data_1188[5].y = 0.0f;
    lbl_1_data_1188[5].z = -2100.0f;
    lbl_1_data_1188[6].x = 500.0f;
    lbl_1_data_1188[6].y = 0.0f;
    lbl_1_data_1188[6].z = 700.0f;
    lbl_1_data_1188[7].x = -2000.0f;
    lbl_1_data_1188[7].y = 0.0f;
    lbl_1_data_1188[7].z = -2200.0f;
    lbl_1_data_11E8[0].x = -2000.0f;
    lbl_1_data_11E8[0].y = 0.0f;
    lbl_1_data_11E8[0].z = 2500.0f;
    lbl_1_data_11E8[1].x = 1500.0f;
    lbl_1_data_11E8[1].y = 0.0f;
    lbl_1_data_11E8[1].z = 2300.0f;
    lbl_1_data_11E8[2].x = 1000.0f;
    lbl_1_data_11E8[2].y = 0.0f;
    lbl_1_data_11E8[2].z = 1400.0f;
    lbl_1_data_11E8[3].x = -2000.0f;
    lbl_1_data_11E8[3].y = 0.0f;
    lbl_1_data_11E8[3].z = 350.0f;
    lbl_1_data_11E8[4].x = -1000.0f;
    lbl_1_data_11E8[4].y = 0.0f;
    lbl_1_data_11E8[4].z = 350.0f;
    lbl_1_data_11E8[5].x = 1500.0f;
    lbl_1_data_11E8[5].y = 0.0f;
    lbl_1_data_11E8[5].z = 1100.0f;
    lbl_1_data_11E8[6].x = 2000.0f;
    lbl_1_data_11E8[6].y = 0.0f;
    lbl_1_data_11E8[6].z = 600.0f;
    lbl_1_data_11E8[7].x = -2000.0f;
    lbl_1_data_11E8[7].y = 0.0f;
    lbl_1_data_11E8[7].z = -550.0f;
    lbl_1_data_11E8[8].x = -1000.0f;
    lbl_1_data_11E8[8].y = 0.0f;
    lbl_1_data_11E8[8].z = -350.0f;
    lbl_1_data_11E8[9].x = 0.0f;
    lbl_1_data_11E8[9].y = 0.0f;
    lbl_1_data_11E8[9].z = -350.0f;
    lbl_1_data_11E8[10].x = 1000.0f;
    lbl_1_data_11E8[10].y = 0.0f;
    lbl_1_data_11E8[10].z = -1000.0f;
    lbl_1_data_11E8[11].x = 2000.0f;
    lbl_1_data_11E8[11].y = 0.0f;
    lbl_1_data_11E8[11].z = -1400.0f;
    lbl_1_data_11E8[12].x = -2000.0f;
    lbl_1_data_11E8[12].y = 0.0f;
    lbl_1_data_11E8[12].z = -1500.0f;
    lbl_1_data_11E8[13].x = -1000.0f;
    lbl_1_data_11E8[13].y = 0.0f;
    lbl_1_data_11E8[13].z = -1500.0f;
    lbl_1_data_11E8[14].x = -1000.0f;
    lbl_1_data_11E8[14].y = 0.0f;
    lbl_1_data_11E8[14].z = -2600.0f;
    lbl_1_data_11E8[15].x = 0.0f;
    lbl_1_data_11E8[15].y = 0.0f;
    lbl_1_data_11E8[15].z = -2600.0f;
    lbl_1_data_11E8[16].x = 2000.0f;
    lbl_1_data_11E8[16].y = 0.0f;
    lbl_1_data_11E8[16].z = -2600.0f;
}


/* The camera event handler, called through its receiver. */
asm void fn_1_1681C(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_15DB0
}

/* The camera object destructor, called through its receiver. */
asm void fn_1_16824(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_1576C
}

/* Game timer. */
M709_TIMEROBJ *fn_1_1682C(M709_TIMEROBJ *t)
{
    u8 *base;

    fn_1_24590(&t->recv);
    base = (u8 *)&t->listener;
    if (base) {
        base -= 4;
    }
    lbl_1_bss_34 = (M709_TIMEROBJ *)base;
    fn_1_28E4C(&t->listener, 0);
    t->recv.vtbl = lbl_1_data_14A4;
    t->listener.vtbl = lbl_1_data_14A4 + 4;
    t->started = 0;
    t->stopped = 0;
    t->time = 0.0f;
    fn_1_24698(&t->recv, 0);
    t->timer = MgTimerCreate(0);
    MgTimerParamSet(t->timer, 1800, 0, 0);
    MgTimerBackColorSet(t->timer, 0, 0, 0);
    M709_SETSTATE(t, lbl_1_data_1474);
    return t;
}

/* Game timer. */
M709_TIMEROBJ *fn_1_16944(M709_TIMEROBJ *t, s16 del)
{
    if (t) {
        t->recv.vtbl = lbl_1_data_14A4;
        t->listener.vtbl = lbl_1_data_14A4 + 4;
        MgTimerKill(t->timer);
        fn_1_28F28(&t->listener, 0);
        if (&t->listener) {
            lbl_1_bss_34 = NULL;
        }
        fn_1_245AC(&t->recv, 0);
        if (del > 0) {
            fn_1_1E8D0(t);
        }
    }
    return t;
}

/* Timer update: run the current state. */
void fn_1_169E8(M709_TIMEROBJ *t)
{
    if (fn_1_1E688(&t->state)) {
        M709_CALLPTMF1(t->state, t);
    }
}

/* Game timer. */
void fn_1_16A30(M709_TIMEROBJ *t)
{
    t->started = 0;
    t->stopped = 1;
}

/* Game timer. */
u8 fn_1_16A44(M709_TIMEROBJ *t)
{
    u8 done = 0;
    if (MgTimerDoneCheck(t->timer) && t->started) {
        done = 1;
    }
    return done;
}

/* The timer's idle state. */
void fn_1_16A9C(M709_TIMEROBJ *t)
{
}

/* Game timer. */
void fn_1_16AA0(M709_TIMEROBJ *t)
{
    t->time += 0.016666666666666666;
    if (t->time >= 270.0f && !t->started) {
        t->started = 1;
        MgTimerModeOnSet(t->timer, 1);
    }
}

/* Once the timer runs, stop it from counting by itself; the game counts it. */
void fn_1_16B20(M709_TIMEROBJ *t)
{
    if (t->started && t->timer->stopF == 0) {
        t->timer->stopF = 1;
        t->timer->mode = 1;
    }
    M709_SETSTATE(t, lbl_1_data_1480);
}

/* Timer events: stop on the go signal's end (3), start counting on 6. */
void fn_1_16B98(M709_TIMEROBJ *t, M709_EVMSG *msg)
{
    switch (msg->p1) {
        case 3:
            t->started = 0;
            t->stopped = 1;
            M709_SETSTATE(t, lbl_1_data_148C);
            break;
        case 6:
            M709_SETSTATE(t, lbl_1_data_1498);
            break;
    }
}

/* Destructor of the timer holder. */
M709_TIMEROBJ **fn_1_16C44(M709_TIMEROBJ **owner, s16 del)
{
    if (owner) {
        lbl_1_bss_34 = NULL;
        if (del > 0) {
            fn_1_1E8D0(owner);
        }
    }
    return owner;
}

void fn_1_16CA0(void)
{
    lbl_1_bss_A8 = fn_1_2100(60);
    lbl_1_bss_AC = 0.272406936f;
    lbl_1_data_1318[0].x = 0.0f;
    lbl_1_data_1318[0].y = 0.0f;
    lbl_1_data_1318[0].z = 3400.0f;
    lbl_1_data_1318[1].x = 0.0f;
    lbl_1_data_1318[1].y = 0.0f;
    lbl_1_data_1318[1].z = 3400.0f;
    lbl_1_data_1318[2].x = 0.0f;
    lbl_1_data_1318[2].y = 0.0f;
    lbl_1_data_1318[2].z = 3400.0f;
    lbl_1_data_1318[3].x = 0.0f;
    lbl_1_data_1318[3].y = 0.0f;
    lbl_1_data_1318[3].z = 3400.0f;
    lbl_1_data_1348[0].x = 0.0f;
    lbl_1_data_1348[0].y = 0.0f;
    lbl_1_data_1348[0].z = 1600.0f;
    lbl_1_data_1348[1].x = -1000.0f;
    lbl_1_data_1348[1].y = 0.0f;
    lbl_1_data_1348[1].z = 2400.0f;
    lbl_1_data_1348[2].x = -500.0f;
    lbl_1_data_1348[2].y = 0.0f;
    lbl_1_data_1348[2].z = -700.0f;
    lbl_1_data_1348[3].x = 1000.0f;
    lbl_1_data_1348[3].y = 0.0f;
    lbl_1_data_1348[3].z = 2600.0f;
    lbl_1_data_1348[4].x = 1000.0f;
    lbl_1_data_1348[4].y = 0.0f;
    lbl_1_data_1348[4].z = -400.0f;
    lbl_1_data_1348[5].x = 1500.0f;
    lbl_1_data_1348[5].y = 0.0f;
    lbl_1_data_1348[5].z = -2100.0f;
    lbl_1_data_1348[6].x = 500.0f;
    lbl_1_data_1348[6].y = 0.0f;
    lbl_1_data_1348[6].z = 700.0f;
    lbl_1_data_1348[7].x = -2000.0f;
    lbl_1_data_1348[7].y = 0.0f;
    lbl_1_data_1348[7].z = -2200.0f;
    lbl_1_data_13A8[0].x = -2000.0f;
    lbl_1_data_13A8[0].y = 0.0f;
    lbl_1_data_13A8[0].z = 2500.0f;
    lbl_1_data_13A8[1].x = 1500.0f;
    lbl_1_data_13A8[1].y = 0.0f;
    lbl_1_data_13A8[1].z = 2300.0f;
    lbl_1_data_13A8[2].x = 1000.0f;
    lbl_1_data_13A8[2].y = 0.0f;
    lbl_1_data_13A8[2].z = 1400.0f;
    lbl_1_data_13A8[3].x = -2000.0f;
    lbl_1_data_13A8[3].y = 0.0f;
    lbl_1_data_13A8[3].z = 350.0f;
    lbl_1_data_13A8[4].x = -1000.0f;
    lbl_1_data_13A8[4].y = 0.0f;
    lbl_1_data_13A8[4].z = 350.0f;
    lbl_1_data_13A8[5].x = 1500.0f;
    lbl_1_data_13A8[5].y = 0.0f;
    lbl_1_data_13A8[5].z = 1100.0f;
    lbl_1_data_13A8[6].x = 2000.0f;
    lbl_1_data_13A8[6].y = 0.0f;
    lbl_1_data_13A8[6].z = 600.0f;
    lbl_1_data_13A8[7].x = -2000.0f;
    lbl_1_data_13A8[7].y = 0.0f;
    lbl_1_data_13A8[7].z = -550.0f;
    lbl_1_data_13A8[8].x = -1000.0f;
    lbl_1_data_13A8[8].y = 0.0f;
    lbl_1_data_13A8[8].z = -350.0f;
    lbl_1_data_13A8[9].x = 0.0f;
    lbl_1_data_13A8[9].y = 0.0f;
    lbl_1_data_13A8[9].z = -350.0f;
    lbl_1_data_13A8[10].x = 1000.0f;
    lbl_1_data_13A8[10].y = 0.0f;
    lbl_1_data_13A8[10].z = -1000.0f;
    lbl_1_data_13A8[11].x = 2000.0f;
    lbl_1_data_13A8[11].y = 0.0f;
    lbl_1_data_13A8[11].z = -1400.0f;
    lbl_1_data_13A8[12].x = -2000.0f;
    lbl_1_data_13A8[12].y = 0.0f;
    lbl_1_data_13A8[12].z = -1500.0f;
    lbl_1_data_13A8[13].x = -1000.0f;
    lbl_1_data_13A8[13].y = 0.0f;
    lbl_1_data_13A8[13].z = -1500.0f;
    lbl_1_data_13A8[14].x = -1000.0f;
    lbl_1_data_13A8[14].y = 0.0f;
    lbl_1_data_13A8[14].z = -2600.0f;
    lbl_1_data_13A8[15].x = 0.0f;
    lbl_1_data_13A8[15].y = 0.0f;
    lbl_1_data_13A8[15].z = -2600.0f;
    lbl_1_data_13A8[16].x = 2000.0f;
    lbl_1_data_13A8[16].y = 0.0f;
    lbl_1_data_13A8[16].z = -2600.0f;
}


/* The timer update, called through its listener. */
asm void fn_1_17510(void)
{
    nofralloc;
    subi r3, r3, 0x4;
    b fn_1_169E8
}

/* The timer destructor, called through its listener. */
asm void fn_1_17518(void)
{
    nofralloc;
    subi r3, r3, 0x4;
    b fn_1_16944
}

/* A pit: hidden until a player falls through a door between cells. */
M709_PIT *fn_1_17520(M709_PIT *pit, u32 dataNum, s32 lane)
{
    fn_1_2E6BC(&pit->mm, dataNum);
    pit->lane = lane;
    pit->motion = -1;
    pit->unk18 = 0;
    pit->scale = 0.0f;
    pit->time = 0.0f;
    pit->unk30.x = 0.0f;
    pit->unk30.y = 0.0f;
    pit->unk30.z = 0.0f;
    pit->state = lbl_1_rodata_29A0;
    pit->pos.x = 0.0f;
    pit->pos.y = 0.0f;
    pit->pos.z = 0.0f;
    fn_1_2E974(&pit->mm, (u32 *)lbl_1_rodata_27D4, 3);
    fn_1_2CFC8(&pit->mm.model, 1);
    fn_1_2D35C(&pit->mm.model, 3);
    Hu3DModelCameraSet(pit->mm.model.id, lbl_1_rodata_2558[pit->lane]);
    M709_SETSTATE(pit, lbl_1_data_1624);
    fn_1_17E00(pit, 0x580014, 1, 8.0f);
    return pit;
}

/* Pit destructor. */
M709_PIT *fn_1_176D0(M709_PIT *pit, s16 del)
{
    if (pit) {
        fn_1_2E84C(&pit->mm, 0);
        if (del > 0) {
            fn_1_1E8D0(pit);
        }
    }
    return pit;
}

/* Pit update: run the current state. */
void fn_1_17728(M709_PIT *pit)
{
    M709_PitUpdate(pit);
}

/* The pit's idle state. */
void fn_1_17770(M709_PIT *pit)
{
}

/* Grow in, then play the opening motion. */
void fn_1_17774(M709_PIT *pit)
{
    if (pit->scale < 1.0f) {
        pit->scale += 0.05;
        if (pit->scale > 1.0f) {
            pit->scale = 1.0f;
            M709_SETSTATE(pit, lbl_1_data_1630);
            fn_1_17E00(pit, 0x580016, 0, 8.0f);
        }
    }
    Hu3DModelScaleSet(pit->mm.model.id, pit->scale, pit->scale, pit->scale);
}

/* Appear at full size at once. */
void fn_1_17874(M709_PIT *pit)
{
    pit->scale = 1.0f;
    Hu3DModelScaleSet(pit->mm.model.id, pit->scale, pit->scale, pit->scale);
    M709_SETSTATE(pit, lbl_1_data_163C);
}

/* Grow in while rising up to its height. */
void fn_1_17908(M709_PIT *pit)
{
    if (pit->scale < 1.0f) {
        pit->scale += 0.016666666666666666;
        if (pit->scale > 1.0f) {
            pit->scale = 1.0f;
        }
    }
    if (pit->pos.y < 100.0f) {
        pit->pos.y += 3.3333333333333335;
        if (pit->pos.y > 100.0f) {
            pit->pos.y = 100.0f;
        }
    }
    if (pit->scale == 1.0f && pit->pos.y == 100.0f) {
        M709_SETSTATE(pit, lbl_1_data_1648);
    }
    fn_1_2D0E8(&pit->mm.model, &pit->pos);
    Hu3DModelScaleSet(pit->mm.model.id, pit->scale, pit->scale, pit->scale);
}

/* When the opening motion ends, loop the idle motion. */
void fn_1_17A80(M709_PIT *pit)
{
    s16 model = pit->mm.model.id;

    if (pit->motion == 0x580016 && Hu3DMotionEndCheck(model) == TRUE) {
        fn_1_17E00(pit, 0x580014, 1, 8.0f);
        M709_SETSTATE(pit, lbl_1_data_1654);
    }
}

/* Drop down to its height, then spin one turn back to its facing. */
void fn_1_17B3C(M709_PIT *pit)
{
    if (pit->pos.y > 100.0f) {
        pit->pos.y -= 16.666666666666668;
        if (pit->pos.y < 100.0f) {
            pit->pos.y = 100.0f;
        }
    }
    else if (fabs(pit->unk30.x - pit->unk30.y) < 360.0) {
        pit->unk30.x += 18.0 * pit->unk30.z;
    }
    else {
        pit->unk30.x = pit->unk30.y;
        M709_SETSTATE(pit, lbl_1_data_1660);
    }
    fn_1_2D0E8(&pit->mm.model, &pit->pos);
    fn_1_2D208(&pit->mm.model, pit->unk30.x);
}

/* Stay out for a while. */
void fn_1_17C9C(M709_PIT *pit)
{
    if ((pit->time -= 1.0f) <= 0.0f) {
        M709_SETSTATE(pit, lbl_1_data_166C);
    }
}

/* Shrink away, then hide. */
void fn_1_17D0C(M709_PIT *pit)
{
    if (pit->scale > 0.0f) {
        pit->scale -= 0.08333333333333333;
        if (pit->scale < 0.0f) {
            pit->scale = 0.0f;
            M709_SETSTATE(pit, lbl_1_data_1678);
            pit->unk18 = 0;
            fn_1_2CFC8(&pit->mm.model, 1);
        }
    }
    Hu3DModelScaleSet(pit->mm.model.id, pit->scale, pit->scale, pit->scale);
}

/* Change the pit's motion. */
void fn_1_17E00(M709_PIT *pit, u32 motion, u8 loop, float start)
{
    M709_PitMotion(pit, motion, loop, start);
}

/* Open a pit under a door the player walked into: it rises, drops in from above or comes up from
   below (picked at random), turned to face the player. */
void fn_1_17E90(M709_PIT *pit, HuVecF *at)
{
    s32 kind = fn_1_306E8() % 3;
    M709_WORLD *world;
    HuVecF to;
    HuVecF dir;

    if (kind == 0) {
        pit->time = 90.0f;
        M709_SETSTATE(pit, lbl_1_data_1684);
        pit->pos.x = at->x;
        pit->pos.y = 100.0f + at->y;
        pit->pos.z = at->z;
    }
    else if (kind == 1) {
        pit->time = 90.0f;
        M709_SETSTATE(pit, lbl_1_data_1690);
        pit->pos.x = at->x;
        pit->pos.y = 500.0f + at->y;
        pit->pos.z = at->z;
        if (fn_1_306E8() % 2 == 0) {
            pit->unk30.z = 1.0f;
        }
        else {
            pit->unk30.z = -1.0f;
        }
    }
    else {
        pit->time = 90.0f;
        M709_SETSTATE(pit, lbl_1_data_169C);
        pit->pos.x = at->x;
        pit->pos.y = at->y - 100.0f;
        pit->pos.z = at->z;
    }
    fn_1_2D0E8(&pit->mm.model, &pit->pos);
    world = M709_World();
    to.x = world->info[pit->lane].pos.x;
    to.y = world->info[pit->lane].pos.y;
    to.z = world->info[pit->lane].pos.z;
    PSVECSubtract(&to, at, &dir);
    pit->unk30.x = fn_1_186D4(&dir);
    fn_1_1872C(&pit->unk30.x);
    fn_1_2D208(&pit->mm.model, pit->unk30.x);
    pit->unk30.y = pit->unk30.x;
    pit->scale = 0.0f;
    Hu3DModelScaleSet(pit->mm.model.id, pit->scale, pit->scale, pit->scale);
    fn_1_2D000(&pit->mm.model, 1);
    M709_PitMotion(pit, 0x580014, 1, 8.0f);
    pit->unk18 = 1;
}

/* The pit set: one pit per lane, lit by the lane's spot light. */
M709_PITS *fn_1_1824C(M709_PITS *pits)
{
    M709_LIGHTS *lights;
    s32 i;
    M709_PIT *pit;
    M709_PIT *old;

    lbl_1_bss_30 = pits;
    fn_1_28E4C(&pits->listener, 3);
    pits->listener.vtbl = lbl_1_data_16A8;
    __construct_array(pits->pit, fn_1_18884, fn_1_18810, sizeof(M709_PIT *), 4);
    lights = M709_Lights();
    for (i = 0; i < 4; i++) {
        pit = fn_1_1E7D0(sizeof(M709_PIT));
        if (pit) {
            pit = M709_PitCtor(pit, 0x580013, i);
        }
        if (pits->pit[i] != pit) {
            old = pits->pit[i];
            if (old) {
                fn_1_2E84C(&old->mm, 0);
                fn_1_1E8D0(old);
            }
            pits->pit[i] = pit;
        }
        fn_1_C0D8(lights, i, pits->pit[i]->mm.model.id);
    }
    return pits;
}

/* Pit set destructor. */
M709_PITS *fn_1_18524(M709_PITS *pits, s16 del)
{
    if (pits) {
        pits->listener.vtbl = lbl_1_data_16A8;
        __destroy_arr(pits->pit, fn_1_18810, sizeof(M709_PIT *), 4);
        fn_1_28F28(&pits->listener, 0);
        if (pits) {
            lbl_1_bss_30 = NULL;
        }
        if (del > 0) {
            fn_1_1E8D0(pits);
        }
    }
    return pits;
}

/* Pit set update: update the pits that are out. */
void fn_1_185B8(M709_PITS *pits)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (pits->pit[i]->unk18) {
            M709_PitUpdate(pits->pit[i]);
        }
    }
}

/* Open the pit of a lane under a door, with its sound. */
void fn_1_18650(M709_PITS *pits, s32 lane, M709_DOOR *door)
{
    if (lane >= 0 && lane < 4) {
        fn_1_17E90(pits->pit[lane], &door->pos);
        fn_1_19584(lbl_1_rodata_27B4[lane]);
    }
}

/* The facing, in degrees, of a direction on the ground. */
float fn_1_186D4(HuVecF *dir)
{
    return (180.0 * atan2(dir->x, dir->z)) / 3.141592653589793;
}

/* Snap an angle to the nearest quarter turn. */
void fn_1_1872C(float *angle)
{
    float best = 360.0f;
    float snap = *angle;
    s32 i;
    float diff;

    for (i = 0; i < 5; i++) {
        diff = fabs(*angle - lbl_1_rodata_2850[i]);
        if (best >= diff) {
            best = diff;
            snap = lbl_1_rodata_2850[i];
        }
    }
    *angle = snap;
}

/* auto_ptr<pit> destructor. */
M709_PIT **fn_1_18810(M709_PIT **slot, s16 del)
{
    if (slot) {
        M709_PIT *pit = *slot;
        if (pit) {
            fn_1_2E84C(&pit->mm, 0);
            fn_1_1E8D0(pit);
        }
        if (del > 0) {
            fn_1_1E8D0(slot);
        }
    }
    return slot;
}

/* auto_ptr<pit> constructor: empty. */
M709_PIT **fn_1_18884(M709_PIT **slot)
{
    return fn_1_188B0(slot, NULL);
}

/* Set an auto_ptr's pointer (built without a stack frame in the original). */
asm M709_PIT **fn_1_188B0(M709_PIT **slot, M709_PIT *pit)
{
    nofralloc;
    stw r4, 0x0(r3);
    blr
}

void fn_1_188B8(void)
{
    lbl_1_bss_B0 = fn_1_2100(60);
    lbl_1_bss_B4 = 0.272406936f;
    lbl_1_data_14C8[0].x = 0.0f;
    lbl_1_data_14C8[0].y = 0.0f;
    lbl_1_data_14C8[0].z = 3400.0f;
    lbl_1_data_14C8[1].x = 0.0f;
    lbl_1_data_14C8[1].y = 0.0f;
    lbl_1_data_14C8[1].z = 3400.0f;
    lbl_1_data_14C8[2].x = 0.0f;
    lbl_1_data_14C8[2].y = 0.0f;
    lbl_1_data_14C8[2].z = 3400.0f;
    lbl_1_data_14C8[3].x = 0.0f;
    lbl_1_data_14C8[3].y = 0.0f;
    lbl_1_data_14C8[3].z = 3400.0f;
    lbl_1_data_14F8[0].x = 0.0f;
    lbl_1_data_14F8[0].y = 0.0f;
    lbl_1_data_14F8[0].z = 1600.0f;
    lbl_1_data_14F8[1].x = -1000.0f;
    lbl_1_data_14F8[1].y = 0.0f;
    lbl_1_data_14F8[1].z = 2400.0f;
    lbl_1_data_14F8[2].x = -500.0f;
    lbl_1_data_14F8[2].y = 0.0f;
    lbl_1_data_14F8[2].z = -700.0f;
    lbl_1_data_14F8[3].x = 1000.0f;
    lbl_1_data_14F8[3].y = 0.0f;
    lbl_1_data_14F8[3].z = 2600.0f;
    lbl_1_data_14F8[4].x = 1000.0f;
    lbl_1_data_14F8[4].y = 0.0f;
    lbl_1_data_14F8[4].z = -400.0f;
    lbl_1_data_14F8[5].x = 1500.0f;
    lbl_1_data_14F8[5].y = 0.0f;
    lbl_1_data_14F8[5].z = -2100.0f;
    lbl_1_data_14F8[6].x = 500.0f;
    lbl_1_data_14F8[6].y = 0.0f;
    lbl_1_data_14F8[6].z = 700.0f;
    lbl_1_data_14F8[7].x = -2000.0f;
    lbl_1_data_14F8[7].y = 0.0f;
    lbl_1_data_14F8[7].z = -2200.0f;
    lbl_1_data_1558[0].x = -2000.0f;
    lbl_1_data_1558[0].y = 0.0f;
    lbl_1_data_1558[0].z = 2500.0f;
    lbl_1_data_1558[1].x = 1500.0f;
    lbl_1_data_1558[1].y = 0.0f;
    lbl_1_data_1558[1].z = 2300.0f;
    lbl_1_data_1558[2].x = 1000.0f;
    lbl_1_data_1558[2].y = 0.0f;
    lbl_1_data_1558[2].z = 1400.0f;
    lbl_1_data_1558[3].x = -2000.0f;
    lbl_1_data_1558[3].y = 0.0f;
    lbl_1_data_1558[3].z = 350.0f;
    lbl_1_data_1558[4].x = -1000.0f;
    lbl_1_data_1558[4].y = 0.0f;
    lbl_1_data_1558[4].z = 350.0f;
    lbl_1_data_1558[5].x = 1500.0f;
    lbl_1_data_1558[5].y = 0.0f;
    lbl_1_data_1558[5].z = 1100.0f;
    lbl_1_data_1558[6].x = 2000.0f;
    lbl_1_data_1558[6].y = 0.0f;
    lbl_1_data_1558[6].z = 600.0f;
    lbl_1_data_1558[7].x = -2000.0f;
    lbl_1_data_1558[7].y = 0.0f;
    lbl_1_data_1558[7].z = -550.0f;
    lbl_1_data_1558[8].x = -1000.0f;
    lbl_1_data_1558[8].y = 0.0f;
    lbl_1_data_1558[8].z = -350.0f;
    lbl_1_data_1558[9].x = 0.0f;
    lbl_1_data_1558[9].y = 0.0f;
    lbl_1_data_1558[9].z = -350.0f;
    lbl_1_data_1558[10].x = 1000.0f;
    lbl_1_data_1558[10].y = 0.0f;
    lbl_1_data_1558[10].z = -1000.0f;
    lbl_1_data_1558[11].x = 2000.0f;
    lbl_1_data_1558[11].y = 0.0f;
    lbl_1_data_1558[11].z = -1400.0f;
    lbl_1_data_1558[12].x = -2000.0f;
    lbl_1_data_1558[12].y = 0.0f;
    lbl_1_data_1558[12].z = -1500.0f;
    lbl_1_data_1558[13].x = -1000.0f;
    lbl_1_data_1558[13].y = 0.0f;
    lbl_1_data_1558[13].z = -1500.0f;
    lbl_1_data_1558[14].x = -1000.0f;
    lbl_1_data_1558[14].y = 0.0f;
    lbl_1_data_1558[14].z = -2600.0f;
    lbl_1_data_1558[15].x = 0.0f;
    lbl_1_data_1558[15].y = 0.0f;
    lbl_1_data_1558[15].z = -2600.0f;
    lbl_1_data_1558[16].x = 2000.0f;
    lbl_1_data_1558[16].y = 0.0f;
    lbl_1_data_1558[16].z = -2600.0f;
}


/* Destructor of the pit set holder. */
M709_PITS **fn_1_19128(M709_PITS **owner, s16 del)
{
    if (owner) {
        lbl_1_bss_30 = NULL;
        if (del > 0) {
            fn_1_1E8D0(owner);
        }
    }
    return owner;
}

/* The twelve source files' static initializers, in link order. */
__declspec(section ".ctors") static void (*const lbl_1_ctors[])(void) = { fn_1_17C4, fn_1_5600, fn_1_6F04, fn_1_7F34, fn_1_B074,
    fn_1_C790, fn_1_D068, fn_1_10C38, fn_1_14D2C, fn_1_15FAC, fn_1_16CA0, fn_1_188B8 };

const s32 lbl_1_rodata_23C[4][2] = { { 100, 25 }, { 90, 15 }, { 80, 15 }, { 75, 15 } };
const s32 lbl_1_rodata_25C[4] = { 70, 45, 30, 20 };
const HuVecF lbl_1_rodata_298 = { 0.0f, 0.0f, 0.0f };
const s32 lbl_1_rodata_340[153] = { 1078853632, 0, 1, 2, 4, 8, 0, 0, 1163165696, -990248960, 0, 1161117696, -998637568, 0, 1161117696, 0, 0, 1161117696, 1148846080, 0, 1161117696, 1157234688, 0, 1161117696, 1148846080, 0, 1158660096, 1157234688, 0, 1158660096, -990248960, 0, 1156415488, -998637568, 0, 1156415488, 0, 0, 1156415488, 1148846080, 0, 1156415488, -998637568, 0, 1151500288, 0, 0, 1151500288, 1148846080, 0, 1149861888, 1157234688, 0, 1149861888, -990248960, 0, 1143930880, -998637568, 0, 1143930880, 0, 0, 1143930880, 1148846080, 0, 1143930880, -990248960, 0, 0, -998637568, 0, 0, 0, 0, 0, 1148846080, 0, 0, 1157234688, 0, 0, -998637568, 0, -1003552768, 0, 0, -1003552768, 1148846080, 0, -1003552768, 1157234688, 0, -1003552768, -990248960, 0, -997621760, -998637568, 0, -997621760, 0, 0, -995983360, 1148846080, 0, -995983360, -990248960, 0, -991068160, -998637568, 0, -991068160, 1148846080, 0, -989642752, 1157234688, 0, -989642752, -998637568, 0, -988823552, 0, 0, -988823552, -990248960, 0, -986365952, -998637568, 0, -986365952, 0, 0, -986365952, 1148846080, 0, -986365952, 1157234688, 0, -986365952, 0, 0, -983908352, 100, 25, 90, 15, 80, 15, 75, 15, 70, 45, 30, 20 };
const GXColor lbl_1_rodata_5AC = { 0x88, 0x88, 0x88, 0xAA };
const GXColor lbl_1_rodata_604[5] = { { 0xFF, 0xFF, 0x22, 0xAA }, { 0xFF, 0xFF, 0x44, 0xAA }, { 0xFF, 0xFF, 0x66, 0xAA }, { 0xFF, 0xFF, 0x88, 0xAA }, { 0, 0, 0, 0 } };
const GXColor lbl_1_rodata_62C[3] = { { 0x88, 0x88, 0x66, 0xAA }, { 0xAA, 0xAA, 0x88, 0xAA }, { 0xCC, 0xCC, 0xAA, 0xAA } };
const GXColor lbl_1_rodata_640[4] = { { 0xFF, 0xFF, 0x66, 0xAA }, { 0xFF, 0xFF, 0x88, 0xAA }, { 0xFF, 0xFF, 0xAA, 0xAA }, { 0xFF, 0xFF, 0xCC, 0xAA } };
const GXColor lbl_1_rodata_660[5][2] = { { { 0xCC, 0x00, 0x00, 0x16 }, { 0xCC, 0x00, 0x00, 0x08 } }, { { 0x00, 0x22, 0xCC, 0x16 }, { 0x00, 0x22, 0xCC, 0x08 } }, { { 0x00, 0xCC, 0x22, 0x16 }, { 0x00, 0xCC, 0x22, 0x08 } }, { { 0x00, 0xCC, 0xCC, 0x16 }, { 0x00, 0xCC, 0xCC, 0x08 } }, { { 0xCC, 0xCC, 0x22, 0x16 }, { 0xCC, 0xCC, 0x88, 0x08 } } };
const s32 lbl_1_rodata_730[157] = { 5767192, 5767196, 5767194, 5767195, 5767193, 5767197, 1, 2, 4, 8, 0, 0, 1163165696, -990248960, 0, 1161117696, -998637568, 0, 1161117696, 0, 0, 1161117696, 1148846080, 0, 1161117696, 1157234688, 0, 1161117696, 1148846080, 0, 1158660096, 1157234688, 0, 1158660096, -990248960, 0, 1156415488, -998637568, 0, 1156415488, 0, 0, 1156415488, 1148846080, 0, 1156415488, -998637568, 0, 1151500288, 0, 0, 1151500288, 1148846080, 0, 1149861888, 1157234688, 0, 1149861888, -990248960, 0, 1143930880, -998637568, 0, 1143930880, 0, 0, 1143930880, 1148846080, 0, 1143930880, -990248960, 0, 0, -998637568, 0, 0, 0, 0, 0, 1148846080, 0, 0, 1157234688, 0, 0, -998637568, 0, -1003552768, 0, 0, -1003552768, 1148846080, 0, -1003552768, 1157234688, 0, -1003552768, -990248960, 0, -997621760, -998637568, 0, -997621760, 0, 0, -995983360, 1148846080, 0, -995983360, -990248960, 0, -991068160, -998637568, 0, -991068160, 1148846080, 0, -989642752, 1157234688, 0, -989642752, -998637568, 0, -988823552, 0, 0, -988823552, -990248960, 0, -986365952, -998637568, 0, -986365952, 0, 0, -986365952, 1148846080, 0, -986365952, 1157234688, 0, -986365952, 0, 0, -983908352, 100, 25, 90, 15, 80, 15, 75, 15, 70, 45, 30, 20 };
const u32 lbl_1_rodata_A18[] = { 1, 2, 4, 8, 0, 0, 1163165696, -990248960, 0, 1161117696, -998637568, 0, 1161117696, 0, 0, 1161117696, 1148846080, 0, 1161117696, 1157234688, 0, 1161117696, 1148846080, 0, 1158660096, 1157234688, 0, 1158660096, -990248960, 0, 1156415488, -998637568, 0, 1156415488, 0, 0, 1156415488, 1148846080, 0, 1156415488, -998637568, 0, 1151500288, 0, 0, 1151500288, 1148846080, 0, 1149861888, 1157234688, 0, 1149861888, -990248960, 0, 1143930880, -998637568, 0, 1143930880, 0, 0, 1143930880, 1148846080, 0, 1143930880, -990248960, 0, 0, -998637568, 0, 0, 0, 0, 0, 1148846080, 0, 0, 1157234688, 0, 0, -998637568, 0, -1003552768, 0, 0, -1003552768, 1148846080, 0, -1003552768, 1157234688, 0, -1003552768, -990248960, 0, -997621760, -998637568, 0, -997621760, 0, 0, -995983360, 1148846080, 0, -995983360, -990248960, 0, -991068160, -998637568, 0, -991068160, 1148846080, 0, -989642752, 1157234688, 0, -989642752, -998637568, 0, -988823552, 0, 0, -988823552, -990248960, 0, -986365952, -998637568, 0, -986365952, 0, 0, -986365952, 1148846080, 0, -986365952, 1157234688, 0, -986365952, 0, 0, -983908352, 100, 25, 90, 15, 80, 15, 75, 15, 70, 45, 30, 20, 1340, 1341, 1342, 1343, 1344, 1345, 1346, 1347 };
const float lbl_1_rodata_D2C[5] = { -2600.0f, 1e-45f, 3e-45f, 6e-45f, 1.1e-44f };
const HuVecF lbl_1_rodata_D40[45] = {
    { 0.0f, 0.0f, 3400.0f },
    { -2000.0f, 0.0f, 2900.0f },
    { -1000.0f, 0.0f, 2900.0f },
    { 0.0f, 0.0f, 2900.0f },
    { 1000.0f, 0.0f, 2900.0f },
    { 2000.0f, 0.0f, 2900.0f },
    { 1000.0f, 0.0f, 2300.0f },
    { 2000.0f, 0.0f, 2300.0f },
    { -2000.0f, 0.0f, 1900.0f },
    { -1000.0f, 0.0f, 1900.0f },
    { 0.0f, 0.0f, 1900.0f },
    { 1000.0f, 0.0f, 1900.0f },
    { -1000.0f, 0.0f, 1300.0f },
    { 0.0f, 0.0f, 1300.0f },
    { 1000.0f, 0.0f, 1100.0f },
    { 2000.0f, 0.0f, 1100.0f },
    { -2000.0f, 0.0f, 700.0f },
    { -1000.0f, 0.0f, 700.0f },
    { 0.0f, 0.0f, 700.0f },
    { 1000.0f, 0.0f, 700.0f },
    { -2000.0f, 0.0f, 0.0f },
    { -1000.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 1000.0f, 0.0f, 0.0f },
    { 2000.0f, 0.0f, 0.0f },
    { -1000.0f, 0.0f, -700.0f },
    { 0.0f, 0.0f, -700.0f },
    { 1000.0f, 0.0f, -700.0f },
    { 2000.0f, 0.0f, -700.0f },
    { -2000.0f, 0.0f, -1100.0f },
    { -1000.0f, 0.0f, -1100.0f },
    { 0.0f, 0.0f, -1300.0f },
    { 1000.0f, 0.0f, -1300.0f },
    { -2000.0f, 0.0f, -1900.0f },
    { -1000.0f, 0.0f, -1900.0f },
    { 1000.0f, 0.0f, -2100.0f },
    { 2000.0f, 0.0f, -2100.0f },
    { -1000.0f, 0.0f, -2300.0f },
    { 0.0f, 0.0f, -2300.0f },
    { -2000.0f, 0.0f, -2900.0f },
    { -1000.0f, 0.0f, -2900.0f },
    { 0.0f, 0.0f, -2900.0f },
    { 1000.0f, 0.0f, -2900.0f },
    { 2000.0f, 0.0f, -2900.0f },
    { 0.0f, 0.0f, -3500.0f },
};
/* unreferenced data after it (a header table each file kept its own copy of) */
const s32 lbl_1_rodata_F5C[12] = { 100, 25, 90, 15, 80, 15, 75, 15, 70, 45, 30, 20 };
const s32 lbl_1_rodata_F8C[12] = { 2, 1, 1, 2, 1, 2, 2, 2, 2, 1, 2, 1 };
const s32 lbl_1_rodata_FBC[12] = { 1, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 2 };
const s32 lbl_1_rodata_FEC[12] = { 0, 3, 0, 3, 6, 5, 7, 10, 12, 7, 14, 5 };
const s32 lbl_1_rodata_101C[12] = { 1, 1, 2, 4, 4, 6, 8, 11, 13, 9, 15, 16 };
const s32 lbl_1_rodata_104C[45] = { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 1, 1, 0, 0, 0 };
const float lbl_1_rodata_11A0[2] = { -2600.0f, 0.0f };
const u32 lbl_1_rodata_11A8[] = { 1, 2, 4, 8, 0, 0, 1163165696, -990248960, 0, 1161117696, -998637568, 0, 1161117696, 0, 0, 1161117696, 1148846080, 0, 1161117696, 1157234688, 0, 1161117696, 1148846080, 0, 1158660096, 1157234688, 0, 1158660096, -990248960, 0, 1156415488, -998637568, 0, 1156415488, 0, 0, 1156415488, 1148846080, 0, 1156415488, -998637568, 0, 1151500288, 0, 0, 1151500288, 1148846080, 0, 1149861888, 1157234688, 0, 1149861888, -990248960, 0, 1143930880, -998637568, 0, 1143930880, 0, 0, 1143930880, 1148846080, 0, 1143930880, -990248960, 0, 0, -998637568, 0, 0, 0, 0, 0, 1148846080, 0, 0, 1157234688, 0, 0, -998637568, 0, -1003552768, 0, 0, -1003552768, 1148846080, 0, -1003552768, 1157234688, 0, -1003552768, -990248960, 0, -997621760, -998637568, 0, -997621760, 0, 0, -995983360, 1148846080, 0, -995983360, -990248960, 0, -991068160, -998637568, 0, -991068160, 1148846080, 0, -989642752, 1157234688, 0, -989642752, -998637568, 0, -988823552, 0, 0, -988823552, -990248960, 0, -986365952, -998637568, 0, -986365952, 0, 0, -986365952, 1148846080, 0, -986365952, 1157234688, 0, -986365952, 0, 0, -983908352, 100, 25, 90, 15, 80, 15, 75, 15, 70, 45, 30, 20 };
const HuVecF lbl_1_rodata_1404 = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_1410 = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_141C = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_1428 = { 0.0f, -1.0f, 0.0f };
const GXColor lbl_1_rodata_1434 = { 0xFF, 0xFF, 0xFF, 0xFF };
const GXColor lbl_1_rodata_1438 = { 0x80, 0x80, 0x80, 0xFF };
const HuVecF lbl_1_rodata_146C = { 0.0f, -1.0f, 0.0f };
const s16 lbl_1_rodata_1480[4][3] = { { 1, 2, 3 }, { 0, 2, 3 }, { 0, 1, 3 }, { 0, 1, 2 } };
const HuVecF lbl_1_rodata_14AC = { 0.0f, -1.0f, 0.0f };
const s32 lbl_1_rodata_1520[2] = { 262144, 0 };
const u32 lbl_1_rodata_1538[] = { 1, 2, 4, 8, 0, 0, 1163165696, -990248960, 0, 1161117696, -998637568, 0, 1161117696, 0, 0, 1161117696, 1148846080, 0, 1161117696, 1157234688, 0, 1161117696, 1148846080, 0, 1158660096, 1157234688, 0, 1158660096, -990248960, 0, 1156415488, -998637568, 0, 1156415488, 0, 0, 1156415488, 1148846080, 0, 1156415488, -998637568, 0, 1151500288, 0, 0, 1151500288, 1148846080, 0, 1149861888, 1157234688, 0, 1149861888, -990248960, 0, 1143930880, -998637568, 0, 1143930880, 0, 0, 1143930880, 1148846080, 0, 1143930880, -990248960, 0, 0, -998637568, 0, 0, 0, 0, 0, 1148846080, 0, 0, 1157234688, 0, 0, -998637568, 0, -1003552768, 0, 0, -1003552768, 1148846080, 0, -1003552768, 1157234688, 0, -1003552768, -990248960, 0, -997621760, -998637568, 0, -997621760, 0, 0, -995983360, 1148846080, 0, -995983360, -990248960, 0, -991068160, -998637568, 0, -991068160, 1148846080, 0, -989642752, 1157234688, 0, -989642752, -998637568, 0, -988823552, 0, 0, -988823552, -990248960, 0, -986365952, -998637568, 0, -986365952, 0, 0, -986365952, 1148846080, 0, -986365952, 1157234688, 0, -986365952, 0, 0, -983908352, 100, 25, 90, 15, 80, 15, 75, 15, 70, 45, 30, 20, 1340, 1341, 1342, 1343, 1344, 1345, 1346, 1347 };
const HuVecF lbl_1_rodata_17B4[] = {
    { -700.0f, 290.980713f, -172.048004f },
    { -500.0f, 290.980713f, -172.048004f },
    { -300.0f, 290.980713f, -172.048004f },
    { 300.0f, 290.980713f, -172.048004f },
    { 500.0f, 290.980713f, -172.048004f },
    { 700.0f, 290.980713f, -172.048004f },
    { -700.0f, 288.113586f, -197.699005f },
    { -500.0f, 288.113586f, -197.699005f },
    { -300.0f, 288.113586f, -197.699005f },
    { 300.0f, 288.113586f, -197.699005f },
    { 500.0f, 288.113586f, -197.699005f },
    { 700.0f, 288.113586f, -197.699005f },
};
const HuVecF lbl_1_rodata_1844 = { 0.0f, 0.0f, 0.0f };
const s16 lbl_1_rodata_1850[28] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
const GXColor lbl_1_rodata_1888 = { 0xFF, 0x94, 0x20, 0x60 };
const HuVecF lbl_1_rodata_188C = { 0.0f, 0.0f, 0.0f };
const M709_NAMES16 lbl_1_rodata_18D8 = { { lbl_1_data_CF4, lbl_1_data_CFC, lbl_1_data_D04, lbl_1_data_D0C, lbl_1_data_D14, lbl_1_data_D1C, lbl_1_data_D24, lbl_1_data_D2C, lbl_1_data_D34, lbl_1_data_D3C, lbl_1_data_D44, lbl_1_data_D4C, lbl_1_data_D54, lbl_1_data_D5C, lbl_1_data_D64, lbl_1_data_D6C } };
const HuVecF lbl_1_rodata_1918 = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_1924 = { 0.2f, 0.2f, 0.2f };
const HuVecF lbl_1_rodata_1930 = { 0.3f, 0.3f, 0.3f };
const HuVecF lbl_1_rodata_195C = { 0.4f, 0.4f, 0.4f };
const GXColor lbl_1_rodata_196C = { 0xFF, 0xC0, 0x60, 0x30 };
const float lbl_1_rodata_1984[2] = { 1.0f, 60.0f };
const float lbl_1_rodata_19F0[2] = { -2600.0f, 0.0f };
const s32 lbl_1_rodata_19F8[155] = { 1, 2, 4, 8, 0, 0, 1163165696, -990248960, 0, 1161117696, -998637568, 0, 1161117696, 0, 0, 1161117696, 1148846080, 0, 1161117696, 1157234688, 0, 1161117696, 1148846080, 0, 1158660096, 1157234688, 0, 1158660096, -990248960, 0, 1156415488, -998637568, 0, 1156415488, 0, 0, 1156415488, 1148846080, 0, 1156415488, -998637568, 0, 1151500288, 0, 0, 1151500288, 1148846080, 0, 1149861888, 1157234688, 0, 1149861888, -990248960, 0, 1143930880, -998637568, 0, 1143930880, 0, 0, 1143930880, 1148846080, 0, 1143930880, -990248960, 0, 0, -998637568, 0, 0, 0, 0, 0, 1148846080, 0, 0, 1157234688, 0, 0, -998637568, 0, -1003552768, 0, 0, -1003552768, 1148846080, 0, -1003552768, 1157234688, 0, -1003552768, -990248960, 0, -997621760, -998637568, 0, -997621760, 0, 0, -995983360, 1148846080, 0, -995983360, -990248960, 0, -991068160, -998637568, 0, -991068160, 1148846080, 0, -989642752, 1157234688, 0, -989642752, -998637568, 0, -988823552, 0, 0, -988823552, -990248960, 0, -986365952, -998637568, 0, -986365952, 0, 0, -986365952, 1148846080, 0, -986365952, 1157234688, 0, -986365952, 0, 0, -983908352, 100, 25, 90, 15, 80, 15, 75, 15, 70, 45, 30, 20, 1340, 1341, 1342, 1343 };
const s32 lbl_1_rodata_1C64[4] = { 1344, 1345, 1346, 1347 };
const HuVecF lbl_1_rodata_1C74[5] = {
    { -320.0f, 250.0f, -30.0f },
    { -165.0f, 250.0f, -110.0f },
    { 0.0f, 250.0f, -130.0f },
    { 165.0f, 250.0f, -110.0f },
    { 320.0f, 250.0f, -30.0f },
};
const s32 lbl_1_rodata_1CB0[5][4] = { { 0, 0, 0, 0 }, { 2, 0, 0, 0 }, { 1, 3, 0, 0 }, { 1, 2, 3, 0 }, { 0, 1, 3, 4 } };
const HuVecF lbl_1_rodata_1D5C = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_1D68 = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_1DA4 = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_1DB0 = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_1DC4 = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_1DD0 = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_1DDC = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_1E14 = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_1E20 = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_1E40 = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_1E90 = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_1EA4 = { 0.0f, 0.0f, 0.0f };
const float lbl_1_rodata_1EB8[2] = { 2.0f, 60.0f };
const float lbl_1_rodata_1F30[4] = { 4350.0f, 0.0f, 3.21875f, 0.0f };
const s32 lbl_1_rodata_1F40[151] = { 1, 2, 4, 8, 0, 0, 1163165696, -990248960, 0, 1161117696, -998637568, 0, 1161117696, 0, 0, 1161117696, 1148846080, 0, 1161117696, 1157234688, 0, 1161117696, 1148846080, 0, 1158660096, 1157234688, 0, 1158660096, -990248960, 0, 1156415488, -998637568, 0, 1156415488, 0, 0, 1156415488, 1148846080, 0, 1156415488, -998637568, 0, 1151500288, 0, 0, 1151500288, 1148846080, 0, 1149861888, 1157234688, 0, 1149861888, -990248960, 0, 1143930880, -998637568, 0, 1143930880, 0, 0, 1143930880, 1148846080, 0, 1143930880, -990248960, 0, 0, -998637568, 0, 0, 0, 0, 0, 1148846080, 0, 0, 1157234688, 0, 0, -998637568, 0, -1003552768, 0, 0, -1003552768, 1148846080, 0, -1003552768, 1157234688, 0, -1003552768, -990248960, 0, -997621760, -998637568, 0, -997621760, 0, 0, -995983360, 1148846080, 0, -995983360, -990248960, 0, -991068160, -998637568, 0, -991068160, 1148846080, 0, -989642752, 1157234688, 0, -989642752, -998637568, 0, -988823552, 0, 0, -988823552, -990248960, 0, -986365952, -998637568, 0, -986365952, 0, 0, -986365952, 1148846080, 0, -986365952, 1157234688, 0, -986365952, 0, 0, -983908352, 100, 25, 90, 15, 80, 15, 75, 15, 70, 45, 30, 20 };
const s32 lbl_1_rodata_219C[7] = { 1080865120, 1147112201, 1167236301, -1096373496, 0, -2147483648, 1064439427 };
const HuVecF lbl_1_rodata_21C8 = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_21D4 = { 0.0f, 1.0f, 0.0f };
const HuVecF lbl_1_rodata_21E0 = { 0.0f, 0.0f, 0.0f };
const float lbl_1_rodata_2270[153] = { -2600.0f, 0.0f, 1e-45f, 3e-45f, 6e-45f, 1.1e-44f, 0.0f, 0.0f, 3400.0f, -2000.0f, 0.0f, 2900.0f, -1000.0f, 0.0f, 2900.0f, 0.0f, 0.0f, 2900.0f, 1000.0f, 0.0f, 2900.0f, 2000.0f, 0.0f, 2900.0f, 1000.0f, 0.0f, 2300.0f, 2000.0f, 0.0f, 2300.0f, -2000.0f, 0.0f, 1900.0f, -1000.0f, 0.0f, 1900.0f, 0.0f, 0.0f, 1900.0f, 1000.0f, 0.0f, 1900.0f, -1000.0f, 0.0f, 1300.0f, 0.0f, 0.0f, 1300.0f, 1000.0f, 0.0f, 1100.0f, 2000.0f, 0.0f, 1100.0f, -2000.0f, 0.0f, 700.0f, -1000.0f, 0.0f, 700.0f, 0.0f, 0.0f, 700.0f, 1000.0f, 0.0f, 700.0f, -2000.0f, 0.0f, 0.0f, -1000.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1000.0f, 0.0f, 0.0f, 2000.0f, 0.0f, 0.0f, -1000.0f, 0.0f, -700.0f, 0.0f, 0.0f, -700.0f, 1000.0f, 0.0f, -700.0f, 2000.0f, 0.0f, -700.0f, -2000.0f, 0.0f, -1100.0f, -1000.0f, 0.0f, -1100.0f, 0.0f, 0.0f, -1300.0f, 1000.0f, 0.0f, -1300.0f, -2000.0f, 0.0f, -1900.0f, -1000.0f, 0.0f, -1900.0f, 1000.0f, 0.0f, -2100.0f, 2000.0f, 0.0f, -2100.0f, -1000.0f, 0.0f, -2300.0f, 0.0f, 0.0f, -2300.0f, -2000.0f, 0.0f, -2900.0f, -1000.0f, 0.0f, -2900.0f, 0.0f, 0.0f, -2900.0f, 1000.0f, 0.0f, -2900.0f, 2000.0f, 0.0f, -2900.0f, 0.0f, 0.0f, -3500.0f, 1.4e-43f, 3.5e-44f, 1.26e-43f, 2.1e-44f, 1.12e-43f, 2.1e-44f, 1.05e-43f, 2.1e-44f, 9.8e-44f, 6.3e-44f, 4.2e-44f, 2.8e-44f };
const float lbl_1_rodata_2550[2] = { -2600.0f, 0.0f };
const s32 lbl_1_rodata_2558[151] = { 1, 2, 4, 8, 0, 0, 1163165696, -990248960, 0, 1161117696, -998637568, 0, 1161117696, 0, 0, 1161117696, 1148846080, 0, 1161117696, 1157234688, 0, 1161117696, 1148846080, 0, 1158660096, 1157234688, 0, 1158660096, -990248960, 0, 1156415488, -998637568, 0, 1156415488, 0, 0, 1156415488, 1148846080, 0, 1156415488, -998637568, 0, 1151500288, 0, 0, 1151500288, 1148846080, 0, 1149861888, 1157234688, 0, 1149861888, -990248960, 0, 1143930880, -998637568, 0, 1143930880, 0, 0, 1143930880, 1148846080, 0, 1143930880, -990248960, 0, 0, -998637568, 0, 0, 0, 0, 0, 1148846080, 0, 0, 1157234688, 0, 0, -998637568, 0, -1003552768, 0, 0, -1003552768, 1148846080, 0, -1003552768, 1157234688, 0, -1003552768, -990248960, 0, -997621760, -998637568, 0, -997621760, 0, 0, -995983360, 1148846080, 0, -995983360, -990248960, 0, -991068160, -998637568, 0, -991068160, 1148846080, 0, -989642752, 1157234688, 0, -989642752, -998637568, 0, -988823552, 0, 0, -988823552, -990248960, 0, -986365952, -998637568, 0, -986365952, 0, 0, -986365952, 1148846080, 0, -986365952, 1157234688, 0, -986365952, 0, 0, -983908352, 100, 25, 90, 15, 80, 15, 75, 15, 70, 45, 30, 20 };
const s32 lbl_1_rodata_27B4[8] = { 1340, 1341, 1342, 1343, 1344, 1345, 1346, 1347 };
const u32 lbl_1_rodata_27D4[3] = { 0x580014, 0x580016, 0x580016 };
const float lbl_1_rodata_2850[5] = { 0.0f, 90.0f, -90.0f, 180.0f, -180.0f };
const float lbl_1_rodata_28D0[6] = { -2600.0f, 0.0f, 1.75f, 0.0f, 2.125f, 0.0f };
HuVecF lbl_1_data_0[4] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
HuVecF lbl_1_data_30[8] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
HuVecF lbl_1_data_90[17] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
float lbl_1_data_15C[4] = { 500.0f, 1000.0f, 2500.0f, 4000.0f };
float lbl_1_data_16C[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
M709_PTMF lbl_1_data_17C = { 0, -1, fn_1_844 };
char lbl_1_data_188[] = "game_id = %d, com_level = %d\n";
M709_PTMF lbl_1_data_1A8 = { 0, -1, fn_1_D10 };
M709_PTMF lbl_1_data_1B4 = { 0, -1, fn_1_D10 };
M709_PTMF lbl_1_data_1C0 = { 0, -1, fn_1_FF8 };
M709_PTMF lbl_1_data_1CC = { 0, -1, fn_1_8F4 };
M709_PTMF lbl_1_data_1D8 = { 0, -1, fn_1_D10 };
M709_PTMF lbl_1_data_1E4 = { 0, -1, fn_1_8F4 };
M709_PTMF lbl_1_data_1F0 = { 0, -1, fn_1_D10 };
M709_PTMF lbl_1_data_1FC = { 0, -1, fn_1_840 };
void *lbl_1_data_230[10] = { NULL, NULL, fn_1_1458, fn_1_6F4, fn_1_15B0, NULL, NULL, fn_1_2150, fn_1_2148, fn_1_116C };
void *lbl_1_data_258[5] = { NULL, NULL, fn_1_15B4, fn_1_10C, fn_1_15B0 };
void *lbl_1_data_26C[5] = { NULL, NULL, fn_1_154C, NULL, fn_1_15B0 };
HuVecF lbl_1_data_280[4] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
HuVecF lbl_1_data_2B0[8] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
HuVecF lbl_1_data_310[17] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
M709_PTMF lbl_1_data_3DC = { 0, -1, fn_1_22D4 };
float lbl_1_data_3E8[3] = { 0.0f, 0.0f, 0.0f };
M709_PTMF lbl_1_data_3F4 = { 0, -1, fn_1_22D4 };
M709_PTMF lbl_1_data_400 = { 0, -1, fn_1_22D4 };
M709_PTMF lbl_1_data_40C = { 0, -1, fn_1_22D4 };
M709_PTMF lbl_1_data_418 = { 0, -1, fn_1_22D4 };
void *lbl_1_data_424[6] = { NULL, NULL, fn_1_4FCC, fn_1_5058, fn_1_55F4, fn_1_5184 };
void *lbl_1_data_43C[6] = { NULL, NULL, fn_1_4508, fn_1_473C, fn_1_4594, fn_1_4820 };
void *lbl_1_data_454[6] = { NULL, NULL, fn_1_3A6C, fn_1_40BC, fn_1_3AF8, fn_1_41A0 };
void *lbl_1_data_46C[6] = { NULL, NULL, fn_1_2FE0, fn_1_35E4, fn_1_306C, fn_1_36D0 };
void *lbl_1_data_484[6] = { NULL, NULL, fn_1_257C, fn_1_2B44, fn_1_2608, fn_1_2C28 };
void *lbl_1_data_49C[7] = { NULL, NULL, fn_1_225C, fn_1_55F8, fn_1_55F4, fn_1_55FC, NULL };
char lbl_1_data_4B8[] = "vector::insert length error\n";
char lbl_1_data_4D5[] = "Memory allocation failure";
HuVecF lbl_1_data_4F0[4] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
HuVecF lbl_1_data_520[8] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
float lbl_1_data_580[52] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_650[4] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
HuVecF lbl_1_data_680[8] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
HuVecF lbl_1_data_6E0[17] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
void *lbl_1_data_7AC[17] = { NULL, NULL, fn_1_7894, fn_1_797C, fn_1_7A24, fn_1_7E90, NULL, NULL, fn_1_87DC, fn_1_87D4, NULL, NULL, fn_1_87EC, fn_1_87E4, fn_1_7E94, fn_1_7A60, NULL };
HuVecF lbl_1_data_7F0[4] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
HuVecF lbl_1_data_820[8] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
HuVecF lbl_1_data_880[17] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
M709_PTMF lbl_1_data_94C = { 0, -1, fn_1_9274 };
void *lbl_1_data_988[4] = { NULL, NULL, fn_1_8A1C, fn_1_8AF8 };
char lbl_1_data_998[] = "vector::at index out of range\000vector::insert length error\n\000Memory allocation failure";
HuVecF lbl_1_data_9F0[4] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
HuVecF lbl_1_data_A20[8] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
HuVecF lbl_1_data_A80[17] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
M709_PTMF lbl_1_data_B4C = { 0, -1, fn_1_C404 };
void *lbl_1_data_B58[10] = { NULL, NULL, fn_1_BE60, fn_1_C1A4, NULL, NULL, fn_1_D008, fn_1_D000, fn_1_C40C, NULL };
HuVecF lbl_1_data_B80[4] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
HuVecF lbl_1_data_BB0[8] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
HuVecF lbl_1_data_C10[17] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
M709_PTMF lbl_1_data_CDC = { 0, -1, fn_1_E6F8 };
M709_PTMF lbl_1_data_CE8 = { 0, -1, fn_1_E6F8 };
char lbl_1_data_CF4[] = "door1_L";
char lbl_1_data_CFC[] = "door1_R";
char lbl_1_data_D04[] = "door2_L";
char lbl_1_data_D0C[] = "door2_R";
char lbl_1_data_D14[] = "door3_L";
char lbl_1_data_D1C[] = "door3_R";
char lbl_1_data_D24[] = "door4_L";
char lbl_1_data_D2C[] = "door4_R";
char lbl_1_data_D34[] = "door5_L";
char lbl_1_data_D3C[] = "door5_R";
char lbl_1_data_D44[] = "door6_L";
char lbl_1_data_D4C[] = "door6_R";
char lbl_1_data_D54[] = "door7_L";
char lbl_1_data_D5C[] = "door7_R";
char lbl_1_data_D64[] = "door8_L";
char lbl_1_data_D6C[] = "door8_R";
M709_PTMF lbl_1_data_D74 = { 0, -1, fn_1_E6F8 };
char lbl_1_data_D80[] = "goal_door_L";
char lbl_1_data_D8C[] = "goal_door_R";
M709_PTMF lbl_1_data_D98 = { 0, -1, fn_1_E6FC };
M709_PTMF lbl_1_data_DA4 = { 0, -1, fn_1_E81C };
M709_PTMF lbl_1_data_DB0 = { 0, -1, fn_1_F648 };
M709_PTMF lbl_1_data_DBC = { 0, -1, fn_1_F6E8 };
M709_PTMF lbl_1_data_DC8 = { 0, -1, fn_1_E6F8 };
void *lbl_1_data_DF8[9] = { NULL, NULL, fn_1_104F8, fn_1_1059C, NULL, NULL, fn_1_114C8, fn_1_114C0, fn_1_10668 };
void *lbl_1_data_E1C[8] = { NULL, NULL, fn_1_10BB8, NULL, NULL, NULL, fn_1_114B8, NULL };
void *lbl_1_data_E3C[9] = { NULL, NULL, fn_1_E390, fn_1_E5E0, NULL, NULL, fn_1_114B0, fn_1_114A8, fn_1_F7F0 };
HuVecF lbl_1_data_E60[4] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
HuVecF lbl_1_data_E90[8] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
float lbl_1_data_EF0[65] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.6163047e-38f, 1.5612191e-38f, 1.5612193e-38f, 1.616305e-38f, 1.5612194e-38f, 1.6163067e-38f, 1.5612203e-38f, 1.6163084e-38f, 1.6163087e-38f, 1.5612103e-38f, 1.6163056e-38f, 1.5612158e-38f, 1.5612184e-38f, 1.5612118e-38f };
HuVecF lbl_1_data_FF4[1] = {
    { 0.0f, 0.0f, 0.0f },
};
HuVecF lbl_1_data_1000[1] = {
    { 0.0f, 0.0f, 0.0f },
};
M709_PTMF lbl_1_data_100C = { 0, -1, fn_1_11E64 };
M709_PTMF lbl_1_data_1018 = { 0, -1, fn_1_11E64 };
M709_PTMF lbl_1_data_1024 = { 0, -1, fn_1_11E64 };
M709_PTMF lbl_1_data_1030 = { 0, -1, fn_1_11E64 };
M709_PTMF lbl_1_data_103C = { 0, -1, fn_1_12464 };
M709_PTMF lbl_1_data_1048 = { 0, -1, fn_1_12464 };
M709_PTMF lbl_1_data_1054 = { 0, -1, fn_1_11E64 };
M709_PTMF lbl_1_data_1060 = { 0, -1, fn_1_12C94 };
M709_PTMF lbl_1_data_106C = { 0, -1, fn_1_12DE0 };
M709_PTMF lbl_1_data_1078 = { 0, -1, fn_1_11E64 };
M709_PTMF lbl_1_data_1084 = { 0, -1, fn_1_11E68 };
M709_PTMF lbl_1_data_1090 = { 0, -1, fn_1_12464 };
M709_PTMF lbl_1_data_109C = { 0, -1, fn_1_11E64 };
M709_PTMF lbl_1_data_10A8 = { 0, -1, fn_1_128A0 };
void *lbl_1_data_10DC[9] = { NULL, NULL, fn_1_11B84, fn_1_13554, NULL, NULL, fn_1_15638, fn_1_15630, fn_1_14048 };
char lbl_1_data_1100[] = "vector::at index out of range";
char lbl_1_data_111E[] = "vector::insert length error\n";
char lbl_1_data_113B[] = "Memory allocation failure";
HuVecF lbl_1_data_1158[4] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
HuVecF lbl_1_data_1188[8] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
HuVecF lbl_1_data_11E8[17] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
M709_PTMF lbl_1_data_12B4 = { 0, -1, fn_1_15834 };
M709_PTMF lbl_1_data_12C0 = { 0, -1, fn_1_15834 };
M709_PTMF lbl_1_data_12CC = { 0, -1, fn_1_15834 };
M709_PTMF lbl_1_data_12D8 = { 0, -1, fn_1_159B4 };
M709_PTMF lbl_1_data_12E4 = { 0, -1, fn_1_15B5C };
void *lbl_1_data_12F0[10] = { NULL, NULL, fn_1_1576C, fn_1_157EC, NULL, NULL, fn_1_16824, fn_1_1681C, fn_1_15DB0, NULL };
HuVecF lbl_1_data_1318[4] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
HuVecF lbl_1_data_1348[8] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
HuVecF lbl_1_data_13A8[17] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
M709_PTMF lbl_1_data_1474 = { 0, -1, fn_1_16A9C };
M709_PTMF lbl_1_data_1480 = { 0, -1, fn_1_16A9C };
M709_PTMF lbl_1_data_148C = { 0, -1, fn_1_16AA0 };
M709_PTMF lbl_1_data_1498 = { 0, -1, fn_1_16B20 };
void *lbl_1_data_14A4[9] = { NULL, NULL, fn_1_16944, fn_1_16B98, NULL, NULL, fn_1_17518, fn_1_17510, fn_1_169E8 };
HuVecF lbl_1_data_14C8[4] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
HuVecF lbl_1_data_14F8[8] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
HuVecF lbl_1_data_1558[17] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
M709_PTMF lbl_1_data_1624 = { 0, -1, fn_1_17770 };
M709_PTMF lbl_1_data_1630 = { 0, -1, fn_1_17A80 };
M709_PTMF lbl_1_data_163C = { 0, -1, fn_1_17B3C };
M709_PTMF lbl_1_data_1648 = { 0, -1, fn_1_17C9C };
M709_PTMF lbl_1_data_1654 = { 0, -1, fn_1_17C9C };
M709_PTMF lbl_1_data_1660 = { 0, -1, fn_1_17C9C };
M709_PTMF lbl_1_data_166C = { 0, -1, fn_1_17D0C };
M709_PTMF lbl_1_data_1678 = { 0, -1, fn_1_17770 };
M709_PTMF lbl_1_data_1684 = { 0, -1, fn_1_17774 };
M709_PTMF lbl_1_data_1690 = { 0, -1, fn_1_17874 };
M709_PTMF lbl_1_data_169C = { 0, -1, fn_1_17908 };
void *lbl_1_data_16A8[4] = { NULL, NULL, fn_1_18524, fn_1_185B8 };
s32 lbl_1_bss_0;
float lbl_1_bss_4;
M709_WORLD *lbl_1_bss_8;
M709_LIGHTS *lbl_1_bss_10;
s32 lbl_1_bss_18;
float lbl_1_bss_1C;
M709_VECTOR *lbl_1_bss_20;
s32 lbl_1_bss_28;
float lbl_1_bss_2C;
M709_PITS *lbl_1_bss_30;
M709_TIMEROBJ *lbl_1_bss_34;
M709_MAZE *lbl_1_bss_38;
M709_STAGE *lbl_1_bss_3C;
s32 lbl_1_bss_40;
s32 lbl_1_bss_44;
s32 lbl_1_bss_48;
s32 lbl_1_bss_4C;
float lbl_1_bss_50;
s32 lbl_1_bss_58;
float lbl_1_bss_5C;
s32 lbl_1_bss_60;
float lbl_1_bss_64;
s32 lbl_1_bss_68;
s32 lbl_1_bss_6C;
s32 lbl_1_bss_70;
s32 lbl_1_bss_78;
float lbl_1_bss_7C;
s32 lbl_1_bss_80;
float lbl_1_bss_84;
s32 lbl_1_bss_88;
s32 lbl_1_bss_8C;
s32 lbl_1_bss_90;
s32 lbl_1_bss_94;
s32 lbl_1_bss_98;
s32 lbl_1_bss_A0;
float lbl_1_bss_A4;
s32 lbl_1_bss_A8;
float lbl_1_bss_AC;
s32 lbl_1_bss_B0;
float lbl_1_bss_B4;
const M709_PTMF lbl_1_rodata_29A0 = { 0, 0, NULL };
