#ifndef M777DLL_H
#define M777DLL_H

/*
 * m702 is the first of the C++ "engine" minigames (heap.cpp, new.cpp, camera.cpp ...
 * game_object.cpp, minigame_core.cpp, mt19937.cpp, sphere.cpp, thread.cpp: the RCS Id of each
 * file sits at the start of its .rodata). lib.c holds that shared engine library, which is
 * the same code in m702, m748, m782 and the other engine RELs. As in the other C++ RELs,
 * this port is C: methods take their object as an explicit first argument.
 */

#include "REL/nomath.h"
#include "string.h"
#include "math.h"
#include "dolphin.h"
#include "humath.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamemes.h"
#include "game/mg/actman.h"
#include "game/mg/timer.h"
#include "game/mgdata.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hsfload.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/sprite.h"
#include "game/wipe.h"

/* 3D sound: screen layout per camera (OLD_lbl_1_data_408) and distance volume (OLD_lbl_1_data_4C8). */
typedef struct M777_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M777_PANINFO;

typedef struct M777_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M777_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M777_FILE_s {
    u8 data[0x50];
} M777_FILE;
extern M777_FILE __files[];
#define M777_STDERR (&__files[2])
int fprintf(M777_FILE *file, const char *fmt, ...);
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, s32 wrapS, s32 wrapT, s32 filter);

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M777_TREENODE_s {
    struct M777_TREENODE_s *left; /* 0x00 */
    struct M777_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M777_TREENODE;

typedef struct M777_TREE_s {
    u32 size; /* 0x00 */
    M777_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M777_TREENODE *leftmost; /* 0x0C */
} M777_TREE;

typedef struct M777_TREEPAIR_s {
    u32 key;
    void *value;
} M777_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M777_MEMBLOCK_s {
    struct M777_MEMBLOCK_s *next; /* 0x00 */
    struct M777_MEMBLOCK_s *prev; /* 0x04 */
    struct M777_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x10];
} M777_MEMBLOCK;

typedef struct M777_MEMMAN_s {
    M777_MEMBLOCK *freeList; /* 0x00 */
    M777_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M777_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M777_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M777_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M777_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M777_VECTOR;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M777_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M777_FITVIEW;

typedef struct M777_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M777_FITTARGET;

typedef struct M777_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M777_VECTOR pts; /* 0x34: HuVecF */
    M777_VECTOR rad; /* 0x40: float */
    float minDepth; /* 0x4C */
    float aspect; /* 0x50 */
    float tanHalf; /* 0x54 */
    float scaleX; /* 0x58 */
    float scaleY; /* 0x5C */
    float minX; /* 0x60 */
    float maxX; /* 0x64 */
    float maxY; /* 0x68 */
    float minY; /* 0x6C */
    float halfW; /* 0x70 */
    float halfH; /* 0x74 */
} M777_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M777_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M777_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M777_SET_s {
    u32 size; /* 0x00 */
    M777_TREENODE *root; /* 0x04: the header node's left */
    M777_TREENODE *leftmost; /* 0x08 */
} M777_SET;

typedef struct M777_CHNODE_s {
    struct M777_CHNODE_s *left; /* 0x00 */
    struct M777_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    s32 ch; /* 0x0C */
    M777_SET set; /* 0x10 */
} M777_CHNODE;

typedef struct M777_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M777_EVMSG;

typedef struct M777_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M777_EVENT;

typedef struct M777_EVQUEUE_s {
    M777_VECTOR events; /* 0x00: M777_EVENT */
    u8 comp; /* 0x0C */
} M777_EVQUEUE;

typedef struct M777_BROADCASTER_s {
    M777_TREE channels; /* 0x00 */
    M777_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M777_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M777_EVRECV_s {
    void **vtbl;
} M777_EVRECV;

typedef struct M777_EVFUNC_s {
    u8 (*func)(M777_EVRECV *recv, M777_EVMSG *msg);
    M777_EVMSG *msg;
} M777_EVFUNC;

typedef struct M777_INSRESULT_s {
    void *node;
    u8 inserted;
} M777_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M777_CHPAIR_s {
    s32 ch;
    M777_SET set;
} M777_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M777_DEBUGCAM_s {
    M777_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M777_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M777_LINKNODE_s {
    struct M777_LINKNODE_s *prev; /* 0x00 */
    struct M777_LINKNODE_s *next; /* 0x04 */
} M777_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M777_LISTENER_s {
    M777_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M777_LISTENER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M777_GOBJMAN_s {
    M777_TREE lists; /* 0x00: map<s32, M777_LINKNODE *> */
    M777_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M777_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M777_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (OLD_lbl_1_bss_68). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M777_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M777_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M777_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M777_MT;

/* sphere.cpp (math.c): a sphere. */
typedef struct M777_SPHERE_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M777_SPHERE;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M777_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} OSSemaphore;
void OSInitSemaphore(OSSemaphore *sem, s32 count);
s32 OSWaitSemaphore(OSSemaphore *sem);
s32 OSSignalSemaphore(OSSemaphore *sem);

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M777_OSTHREAD_s {
    OSThread thread; /* 0x000 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M777_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M777_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M777_OSTHREAD os; /* 0x008 */
    OSSemaphore sem; /* 0x328 */
    s32 value; /* 0x334 */
} M777_THREAD;

/* timer.cpp: a minigame timer. */
typedef struct M777_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M777_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M777_MODEL_s {
    s16 id; /* 0x00 */
} M777_MODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M777_HOOKOBJ_s {
    M777_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M777_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's OLD_fn_1_1CF64 applies it to a model). */
typedef struct M777_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M777_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M777_CAMMOTION_s {
    M777_MODEL model; /* 0x00 */
    M777_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M777_CAMMOTION;

typedef struct M777_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M777_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M777_CHARMODEL_s {
    M777_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M777_VECTOR motions; /* 0x08: M777_CHARMOT */
} M777_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M777_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M777_CHARMODEL chr; /* 0x04 */
} M777_PLAYER;

typedef struct M777_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M777_CHARMOTFUNC;

/* __register_global_object chain entry. */
typedef struct M777_DTORLINK_s {
    struct M777_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M777_DTORLINK;


/* An angle kept inside [min, max), wrapping around. */
typedef struct M777_WRAPANGLE_s {
    float min; /* 0x00 */
    float max; /* 0x04 */
    float range; /* 0x08 */
    float value; /* 0x0C */
} M777_WRAPANGLE;

/* A computer player's pad: a stick that turns toward a wanted direction, and buttons. */
typedef struct M777_COMPAD_s {
    u16 camBit; /* 0x00 */
    M777_WRAPANGLE dir; /* 0x04 */
    float stickX; /* 0x14 */
    float stickY; /* 0x18 */
    u32 btnDown; /* 0x1C */
    u32 btn; /* 0x20 */
} M777_COMPAD;

/* scorebox.cpp: a player's score box. */
typedef struct M777_SCOREBOX_s {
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
} M777_SCOREBOX;

/* ---- The game (game.c) ---- */

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M777_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M777_PTMF;

/* A player's entry in the world (0x28). */
typedef struct M777_WPLAYER_s {
    HuVecF pos; /* 0x00 */
    HuVecF rot; /* 0x0C */
    s32 unk18; /* 0x18 */
    s32 animNo; /* 0x1C: the picture under the player */
    s32 unk20; /* 0x20 */
    u8 inside; /* 0x24: standing on a spot */
    u8 out; /* 0x25: the player's side is out */
    u8 pad26[2];
} M777_WPLAYER;

/* A spot on a side's board (0x24). */
typedef struct M777_SPOT_s {
    HuVecF pos; /* 0x00 */
    s32 value; /* 0x0C */
    s32 open; /* 0x10 */
    s32 unk14; /* 0x14 */
    u32 mask; /* 0x18 */
    s32 animNo; /* 0x1C */
    u8 unk20; /* 0x20 */
    u8 lit; /* 0x21 */
    u8 pad22[2];
} M777_SPOT;

/* The world (OLD_lbl_1_bss_10). */
typedef struct M777_WORLD_s {
    M777_LISTENER listener; /* 0x000 */
    M777_EVRECV recv; /* 0x010 */
    M777_VECTOR a; /* 0x014 */
    M777_WPLAYER players[8]; /* 0x020: two per side */
    s32 frame; /* 0x160 */
    s32 phase; /* 0x164: 8 once the results are shown */
    s32 sideLeft[4]; /* 0x168 */
    s32 sideRemain[4]; /* 0x178: spots still to fill */
    s32 unk188[4]; /* 0x188 */
    s32 outCount; /* 0x198 */
    M777_SPOT spots[4][6]; /* 0x19C */
    M777_PTMF state; /* 0x4FC */
} M777_WORLD;

/* The second world object (OLD_lbl_1_bss_28): the four player stage models at 0x18. */
/* The part of a model object a lid spins (rot at 0x28). */
typedef struct M777_OBJXFORM_s {
    u8 pad0[0x28];
    HuVecF rot; /* 0x28 */
} M777_OBJXFORM;

/* A lid over a spot that flies off when it opens (0x38). */
typedef struct M777_LID_s {
    M777_MODEL *model; /* 0x00 */
    HuVecF vel; /* 0x04 */
    HuVecF pos; /* 0x10 */
    HuVecF home; /* 0x1C */
    HuVecF unk28; /* 0x28 */
    M777_OBJXFORM *obj; /* 0x34 */
} M777_LID;

typedef struct M777_STAGEW_s {
    M777_LISTENER listener; /* 0x000 */
    M777_EVRECV recv; /* 0x010 */
    M777_MODEL *model; /* 0x014 */
    M777_MODEL *models[4]; /* 0x018 */
    M777_MODEL *boards[4]; /* 0x028 */
    M777_MODEL *holes[4][6]; /* 0x038 */
    u32 slots[8]; /* 0x0F8 */
    s32 timer; /* 0x118 */
    M777_LID lids[4][6]; /* 0x11C */
    s32 se; /* 0x660 */
    M777_PTMF state; /* 0x664 */
} M777_STAGEW;

/* The camera director (0x20C, OLD_lbl_1_bss_2C): splits the screen into four views. */
typedef struct M777_CAMDIR_s {
    M777_LISTENER listener; /* 0x000 */
    M777_EVRECV recv; /* 0x010 */
    u8 pad14[0x1A0];
    M777_DEBUGCAM dbg; /* 0x1B4 */
    s32 timer; /* 0x1DC */
    s32 split[3]; /* 0x1E0: where the views meet */
    u8 pad1EC[0x10];
    u8 sliding; /* 0x1FC */
    u8 pad1FD[3];
    M777_PTMF state; /* 0x200 */
} M777_CAMDIR;

/* Debug outlines over every spot (0x13C). */
typedef struct M777_SPOTDBG_s {
    M777_LISTENER listener; /* 0x000 */
    M777_HOOKOBJ hook; /* 0x010 */
    HuVecF pos[4][6]; /* 0x018 */
    float size; /* 0x138 */
} M777_SPOTDBG;

/* A particle effect object (a game object holding a particle model). */
typedef struct M777_PART_s {
    M777_LISTENER listener; /* 0x00 */
    s16 model; /* 0x10 */
    u8 pad12[6];
    HU3D_PARTICLE *part; /* 0x18 */
    HuVecF unk1C; /* 0x1C */
    HuVecF pos; /* 0x28 */
    u8 done; /* 0x34 */
    u8 pad35[3];
    float time; /* 0x38 */
    s32 frame; /* 0x3C */
} M777_PART;

/* Confetti thrown over a spot (0x9C). */
typedef struct M777_CONFETTI_s {
    M777_PART base; /* 0x00 */
    u8 pad40[0x34];
    M777_EVRECV recv; /* 0x74 */
    M777_PTMF state; /* 0x78 */
    s32 timer; /* 0x84 */
    u32 pad88;
    s32 dir; /* 0x8C */
    s32 spot; /* 0x90 */
    s32 side; /* 0x94 */
    s32 kind; /* 0x98 */
} M777_CONFETTI;

/* Sparkles over a lit spot, and a ring that bursts out (both 0x80). */
typedef struct M777_GLOW_s {
    M777_PART base; /* 0x00 */
    u32 pad40;
    s32 max; /* 0x44 */
    s32 side; /* 0x48 */
    s32 spot; /* 0x4C */
    u8 pad50[0x14];
    float scaleMax; /* 0x64 */
    float speed; /* 0x68 */
    u8 pad6C[8];
    M777_PTMF state; /* 0x74 */
} M777_GLOW;

/* The stage: a vector at 0 and the stage models at 0xC (OLD_lbl_1_bss_5C). */
typedef struct M777_STAGE_s {
    M777_VECTOR a; /* 0x00 */
    M777_VECTOR models; /* 0x0C */
} M777_STAGE;

/* What the minigame object holds (0x4C). */
typedef struct M777_SCENE_s {
    u8 events[4]; /* 0x00 */
    u8 man[0x30]; /* 0x04 */
    M777_STAGE stage; /* 0x34 */
} M777_SCENE;

/* The minigame object (0x378): core, script thread and event receiver. */
typedef struct M777_GAME_s {
    M777_MGCORE core; /* 0x000 */
    M777_THREAD thread; /* 0x030 */
    M777_EVRECV recv; /* 0x368 */
    u8 unk36C; /* 0x36C */
    M777_SCENE *scene; /* 0x370 */
} M777_GAME;

typedef struct M777_TIMEROBJ_s M777_TIMEROBJ;

/* A player's controller (the pad, or a computer): vtbl[2] deletes it, vtbl[4] reads it. */
typedef struct M777_CTRL_s {
    void **vtbl; /* 0x00: an event receiver */
    u32 pad4;
    u8 isCom; /* 0x08 */
    u8 pad9[3];
    u32 btn; /* 0x0C: buttons pressed this frame */
    float stickX; /* 0x10 */
    float stickY; /* 0x14 */
    float stick2X; /* 0x18 */
    float stick2Y; /* 0x1C */
    s32 playerNo; /* 0x20 */
    s32 side; /* 0x24 */
    s32 target; /* 0x28: the spot the computer goes for */
} M777_CTRL;

/* A computer player's controller (0x50). */
typedef struct M777_COMCTRL_s {
    M777_CTRL base; /* 0x00 */
    HuVecF goal; /* 0x2C */
    s32 level; /* 0x38 */
    s32 unk3C; /* 0x3C */
    s32 timer; /* 0x40 */
    M777_PTMF state; /* 0x44 */
} M777_COMCTRL;

/* The minigame timer (0x2C, OLD_lbl_1_bss_58). */
struct M777_TIMEROBJ_s {
    M777_EVRECV recv; /* 0x00 */
    M777_LISTENER listener; /* 0x04 */
    MGTIMER *timer; /* 0x14 */
    u8 started; /* 0x18 */
    u8 stopped; /* 0x19 */
    u8 pad1A[2];
    float time; /* 0x1C */
    M777_PTMF state; /* 0x20 */
};

/* The mark on the floor under a player (0x2C). */
typedef struct M777_MARK_s {
    M777_LISTENER listener; /* 0x00 */
    M777_HOOKOBJ hook; /* 0x10 */
    HuVecF pos; /* 0x18 */
    s32 playerNo; /* 0x24 */
    void *anim; /* 0x28 */
} M777_MARK;

/* A player in the game (0x88): walks along its board and taps the picture it stands by. */
typedef struct M777_GPLAYER_s {
    M777_LISTENER listener; /* 0x00 */
    M777_PLAYER player; /* 0x10 */
    M777_EVRECV recv; /* 0x28 */
    M777_CTRL *ctrl; /* 0x2C */
    s16 charMot; /* 0x30 */
    u8 pad32[2];
    s32 playerNo; /* 0x34 */
    s32 side; /* 0x38 */
    s32 hits; /* 0x3C */
    u32 pad40;
    float rotY; /* 0x44 */
    HuVecF pos; /* 0x48 */
    HuVecF rot; /* 0x54 */
    HuVecF hookPos; /* 0x60 */
    M777_MODEL *item; /* 0x6C */
    char *hook0; /* 0x70 */
    char *hook1; /* 0x74 */
    s32 timer; /* 0x78 */
    M777_PTMF state; /* 0x7C */
} M777_GPLAYER;

/* The sign over a player that shows the picture under them (0x78). */
typedef struct M777_SIGN_s {
    M777_LISTENER listener; /* 0x00 */
    M777_HOOKOBJ hook; /* 0x10 */
    M777_EVRECV recv; /* 0x18 */
    ANIMDATA *anims[6]; /* 0x1C */
    ANIMDATA *frame; /* 0x34 */
    ANIMDATA *shadow; /* 0x38 */
    HuVecF pos; /* 0x3C */
    HuVecF ofs; /* 0x48 */
    s32 playerNo; /* 0x54 */
    s32 side; /* 0x58 */
    s32 animNo; /* 0x5C */
    s32 unk60; /* 0x60 */
    float scale; /* 0x64 */
    u8 unk68; /* 0x68 */
    M777_PTMF state; /* 0x6C */
} M777_SIGN;

HU3D_CAMERA *fn_1_A23C(u16 mask);
M777_PANINFO *fn_1_A2A0(u16 mask);
float fn_1_A304(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M777_PANINFO *info);
s32 fn_1_A458(float dist);
s16 fn_1_A54C(HuVecF *screen, M777_PANINFO *info);
s32 fn_1_A63C(s32 seNo);
void fn_1_A664(s32 seNo);
void fn_1_A68C(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_A6B8(void);
void fn_1_A6BC(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_A71C(s32 layout);
s32 fn_1_AB44(u16 camMask, HuVecF *pos);
s16 fn_1_ACC8(u16 mask, HuVecF *pos);
void fn_1_AF60(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_B340(u16 mask, s32 seId, HuVecF *pos);
void fn_1_B600(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_B8C8(u16 mask, s32 seId, HuVecF *pos);
void fn_1_BCC0(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_C0C0(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_C390(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_C650(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_C7F0(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_C988(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_CDD4(s32 seNo, s16 pitch);
void OLD_fn_1_E820(u16 mask);
void OLD_fn_1_E944(u16 mask, float aspect);
float OLD_fn_1_EA10(float *x0, float *x1, float y0, float y1);
void OLD_fn_1_EB24(float *a, float *b, float max, float min);
void OLD_fn_1_ECC0(u16 mask, s32 x0, s32 x1, s32 y0, s32 y1);
void OLD_fn_1_F444(s32 layout);
void OLD_fn_1_F544(BOOL on);
void OLD_fn_1_F580(BOOL on);
void OLD_fn_1_F5BC(u16 mask);
void OLD_fn_1_F5DC(u16 mask);
void OLD_fn_1_F600(float aspect);
float OLD_fn_1_F610(float h, float w);
void OLD_fn_1_F638(s32 *xs, s32 *ys, s32 nx, s32 ny);
void OLD_fn_1_F714(s32 overlap);
s32 OLD_fn_1_F724(void);
void OLD_fn_1_F734(s32 x);
void OLD_fn_1_F778(s32 y);
void OLD_fn_1_F7BC(s32 x, s32 y);
void OLD_fn_1_F7F4(s32 *xs, s32 nx);
void OLD_fn_1_F83C(s32 *ys, s32 ny);
void OLD_fn_1_F884(s32 *xs, s32 *ys, s32 nx, s32 ny);
M777_TREE *fn_1_CE0C(void);
M777_TREE *fn_1_CE8C(M777_TREE *tree, s16 del);
void fn_1_CF10(void);
ANIMDATA *fn_1_CFAC(u32 dataNum);
M777_TREE *fn_1_D06C(void);
void fn_1_D0EC(void);
void fn_1_D188(u32 *dataNum, s32 num);
ANIMDATA *fn_1_D278(u32 dataNum);
void fn_1_D354(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M777_TREE *fn_1_D49C(M777_TREE *tree, s16 del);
M777_TREEPAIR *fn_1_D518(M777_TREE *tree, u32 *key);
void fn_1_D640(M777_TREENODE **result, M777_TREE *tree, u32 *key);
void fn_1_D74C(M777_TREE *tree, M777_TREENODE *node);
void *fn_1_DBAC(M777_TREE *tree);
void *fn_1_DBB4(M777_TREE *tree);
M777_TREE *fn_1_DBB8(M777_TREE *tree, u8 *comp, u8 *alloc);
M777_TREENODE *fn_1_DBF8(M777_TREE *tree, M777_TREENODE *parent, u8 left, u8 leftmost, M777_TREEPAIR *pair);
void fn_1_DD60(M777_TREENODE *x, M777_TREENODE *root);
void fn_1_E1A0(M777_TREENODE *x, M777_TREENODE **root);
void fn_1_E268(M777_TREENODE *x, M777_TREENODE **root);
M777_TREE *fn_1_E330(M777_TREE *tree, s16 del);
void fn_1_E38C(void *alloc);
void fn_1_E390(M777_TREE *tree);
void fn_1_E394(void *alloc, M777_TREENODE *node, s32 num);
void fn_1_E3BC(void *alloc, void *pair);
void *fn_1_E3C0(s32 size);
void fn_1_E444(void);
asm s32 fn_1_E598(register void *ptmf);
asm s32 fn_1_E5C8(register void *a, register void *b);
asm void fn_1_E604(void);
asm void fn_1_E638(void);
asm void fn_1_E66C(void);
asm void fn_1_E694(void);
asm void *fn_1_E6BC(register s32 offset, register void *src, register void *dst);
void *fn_1_E6E0(u32 size);
void *fn_1_E760(u32 size);
void fn_1_E7E0(void *ptr);
void fn_1_E844(void *ptr);
void *fn_1_E8A8(M777_MEMMAN *man, M777_MEMBLOCK *block, s32 size);
M777_MEMMAN *fn_1_E93C(void *buf, s32 size);
void fn_1_E98C(M777_MEMMAN *man, void *ptr);
void fn_1_EA70(M777_MEMMAN *man, M777_MEMBLOCK *block);
void fn_1_EAB4(M777_MEMMAN *man, void *start, s32 size);
void *fn_1_EB2C(M777_MEMMAN *man, u32 size);
M777_MEMBLOCK *fn_1_EB94(M777_MEMMAN *man, u32 size);
void fn_1_EBEC(M777_CAMERA *cam, float pitch, float yaw);
void fn_1_ECB0(M777_CAMERA *cam, float pitch);
void fn_1_EF08(M777_CAMERA *cam, float roll);
void fn_1_EF74(M777_CAMERA *cam);
void fn_1_EFD0(M777_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_F078(M777_CAMERA *cam, Mtx out);
void fn_1_F0CC(M777_CAMERA *cam, HuVecF *ofs);
void fn_1_F134(M777_CAMERA *cam, HuVecF *ofs);
void fn_1_F188(M777_CAMERA *cam);
void fn_1_F21C(M777_CAMERA *cam, HuVecF *pos);
void fn_1_F288(M777_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_F340(M777_CAMERA *cam, u16 bit);
void fn_1_F380(M777_CAMERA *cam, u16 bit);
void fn_1_F3C0(M777_CAMERA *cam);
float fn_1_F3F8(M777_CAMERA *cam, M777_FITVIEW *view, M777_VECTOR *targets);
M777_CAMFIT *fn_1_F4C4(M777_CAMFIT *fit, s16 del);
M777_VECTOR *fn_1_F590(M777_VECTOR *vec, s16 del);
M777_VECTOR *fn_1_F624(M777_VECTOR *vec, s16 del);
float fn_1_F6B0(M777_CAMERA *cam, M777_FITVIEW *view, M777_FITTARGET *target);
M777_VECTOR *OLD_fn_1_123A8(M777_VECTOR *vec, s16 del);
M777_VECTOR *OLD_fn_1_1243C(M777_VECTOR *vec, s16 del);
void fn_1_F7EC(M777_CAMFIT *fit, M777_CAMERA *cam, M777_FITVIEW *view, M777_VECTOR *targets);
s32 fn_1_F87C(M777_CAMFIT *fit, M777_CAMERA *cam, M777_VECTOR *targets);
void fn_1_FA44(M777_CAMFIT *fit, M777_FITVIEW *view);
void fn_1_FBE4(M777_CAMFIT *fit);
void fn_1_FEBC(M777_CAMFIT *fit);
void fn_1_FF90(M777_CAMFIT *fit, M777_FITVIEW *view);
void fn_1_102A0(M777_CAMFIT *fit, M777_CAMERA *cam);
void fn_1_10368(M777_FITVIEW *view);
void fn_1_103FC(M777_FITVIEW *view, u16 bit);
void fn_1_10474(M777_FITVIEW *view, u16 bit);
M777_VECTOR *fn_1_104CC(M777_VECTOR *vec, s16 del);
M777_VECTOR *fn_1_1052C(M777_VECTOR *vec, s16 del);
void OLD_fn_1_13260(M777_VECTOR *vec, s32 num, void *value);
void fn_1_10584(M777_VECTOR *vec, u32 num);
void fn_1_106B8(M777_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void fn_1_10CAC(M777_VECTOR *vec, u32 num);
void fn_1_10ED0(M777_VECTOR *vec);
void *fn_1_10F2C(M777_VECTOR *vec, s16 del);
void fn_1_10FD0(M777_CAMERA *cam, M777_CAMQUAT *src);
void fn_1_11070(M777_CAMERA *cam, M777_CAMQUAT *dst);
void fn_1_110D4(M777_CAMERA *cam, M777_CAMQUAT *a, M777_CAMQUAT *b, float t);
void fn_1_111E4(M777_CAMERA *cam, M777_CAMERA *a, M777_CAMERA *b, float t);
M777_CAMMOTION *fn_1_11878(M777_CAMMOTION *cam, u32 dataNum, u16 camBit);
M777_CAMMOTION *fn_1_11910(M777_CAMMOTION *cam, s16 del);
void fn_1_119A0(M777_CAMMOTION *cam, u16 camBit);
void fn_1_11A2C(M777_CAMMOTION *cam, u16 camBit);
void fn_1_11A88(M777_CAMMOTION *cam);
u8 fn_1_11ADC(M777_CAMMOTION *cam);
float fn_1_11B10(M777_CAMMOTION *cam);
void fn_1_11B88(M777_CAMMOTION *cam);
void fn_1_11BE8(M777_LISTENER *listener);
M777_CAMMOTION *fn_1_11BF0(M777_LISTENER *listener, s16 del);
M777_MODEL *fn_1_11BF8(M777_MODEL *model, s16 del);
M777_CHARMODEL *fn_1_11C50(M777_CHARMODEL *chr, s32 charNo, s32 type);
M777_VECTOR *fn_1_11CDC(M777_VECTOR *vec, s16 del);
M777_VECTOR *fn_1_11D3C(M777_VECTOR *vec, s16 del);
M777_MODEL *OLD_fn_1_14644(M777_MODEL *model, s16 del);
M777_CHARMODEL *fn_1_11D94(M777_CHARMODEL *chr);
M777_CHARMODEL *fn_1_11DEC(M777_CHARMODEL *chr, s16 del);
void fn_1_11F00(M777_CHARMODEL *chr, s16 id, s32 charNo);
void fn_1_11F44(M777_CHARMODEL *chr, u32 dataNum);
void fn_1_11FD4(M777_CHARMODEL *chr, u32 *dataNum, s32 num);
void fn_1_1208C(M777_CHARMODEL *chr, u32 dataNum, u32 attr);
void fn_1_1215C(M777_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr);
void fn_1_1224C(M777_CHARMODEL *chr, u32 dataNum, u16 attr);
void fn_1_12288(M777_CHARMODEL *chr, float time);
float fn_1_122C4(M777_CHARMODEL *chr);
float fn_1_12330(M777_CHARMODEL *chr);
u8 fn_1_12364(M777_CHARMODEL *chr);
u32 fn_1_123A8(M777_CHARMODEL *chr);
void fn_1_123E4(M777_CHARMODEL *chr, u32 dataNum);
void fn_1_12438(M777_CHARMODEL *chr);
void fn_1_12480(M777_CHARMODEL *chr);
u8 fn_1_124C8(M777_CHARMOT *entry, u32 dataNum);
s16 fn_1_124DC(M777_CHARMODEL *chr, u32 dataNum);
void fn_1_12670(M777_CHARMOT *begin, M777_CHARMOT *end, M777_CHARMOTFUNC *func);
void fn_1_126E8(M777_VECTOR *vec, M777_CHARMOT *pos, s32 num, M777_CHARMOT *value);
void *fn_1_12D20(M777_VECTOR *vec, s16 del);
void fn_1_12DAC(M777_VECTOR *vec);
void fn_1_12E08(void);
void fn_1_12E0C(void);
M777_DEBUGCAM *fn_1_12E10(M777_DEBUGCAM *dbg);
void fn_1_12E74(M777_DEBUGCAM *dbg, s32 a, s32 b);
M777_CAMERA *fn_1_12E78(M777_CAMERA *dst, M777_CAMERA *src);
M777_BROADCASTER *fn_1_12ED8(M777_BROADCASTER *bc);
M777_EVQUEUE *fn_1_12F90(M777_EVQUEUE *queue, s16 del);
M777_EVQUEUE *fn_1_12FF8(M777_EVQUEUE *queue, s16 del);
M777_VECTOR *fn_1_13058(M777_VECTOR *vec, s16 del);
M777_TREE *fn_1_130B0(M777_TREE *map, s16 del);
M777_BROADCASTER *fn_1_13134(M777_BROADCASTER *bc, s16 del);
void fn_1_13200(M777_TREE *map, s32 ch, void *value);
M777_CHPAIR *fn_1_133AC(M777_CHPAIR *pair, s16 del);
M777_CHPAIR *fn_1_13440(M777_CHPAIR *pair, s16 del);
void fn_1_134D4(M777_TREE *map, void *value);
void *fn_1_13564(void *owner);
void *fn_1_13638(void *owner, s16 del);
void fn_1_1373C(void);
void fn_1_1380C(M777_BROADCASTER *bc, M777_EVMSG *msg);
u8 fn_1_139D4(M777_EVRECV *recv, M777_EVMSG *msg);
void fn_1_13A14(M777_EVMSG *msg, float delay);
M777_EVRECV *fn_1_13C90(M777_EVRECV *recv);
M777_EVRECV *fn_1_13CAC(M777_EVRECV *recv, s16 del);
void fn_1_13D98(M777_EVRECV *recv, s32 ch);
void fn_1_13DEC(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_140B0(s32 ch, s32 p1, float delay);
M777_TREE *fn_1_14368(M777_TREE *map, s16 del);
M777_SET *fn_1_143E4(M777_SET *set, s16 del);
u8 fn_1_14460(M777_SET *set, void **value);
void fn_1_144FC(M777_CHNODE **result, M777_TREE *map, s32 *ch);
void fn_1_14608(M777_TREENODE **it);
void fn_1_146C0(M777_TREE *map, M777_CHNODE *node);
void *fn_1_14E88(void *tree);
void *fn_1_14E90(void *tree);
void *fn_1_14E94(void *tree);
void *fn_1_14E9C(void *tree);
void fn_1_14EA0(M777_INSRESULT *result, M777_TREE *map, void *pair);
void *fn_1_14FF4(M777_TREE *map, u8 *comp, u8 *alloc);
void fn_1_15034(M777_SET *set, M777_TREENODE *node);
void fn_1_15494(M777_INSRESULT *result, M777_SET *set, void **value);
M777_SET *fn_1_155D0(M777_SET *dst, M777_SET *src);
void *fn_1_156D4(M777_SET *set, u8 *comp, u8 *alloc);
void fn_1_15714(M777_TREENODE **result, M777_SET *set, void **value);
M777_CHNODE *fn_1_157FC(M777_TREE *map, M777_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M777_TREENODE *fn_1_1593C(M777_SET *set, M777_TREENODE *parent, u8 left, u8 leftmost, void **value);
M777_TREENODE *fn_1_15A88(M777_SET *set, M777_TREENODE *src);
void fn_1_16178(u32 *parentColor, u8 red);
void fn_1_161A4(M777_TREENODE *node, u8 red);
u8 fn_1_161D0(M777_TREENODE *node);
void fn_1_16200(u32 *parentColor, M777_TREENODE *parent);
void fn_1_16214(M777_SET *set, M777_TREENODE **it);
void fn_1_16350(M777_TREENODE *z, M777_TREENODE *root);
void *fn_1_17130(void *pair, s32 ch, M777_SET *set);
M777_SET *fn_1_17188(M777_SET *set, s16 del);
void *fn_1_1720C(void *owner, s16 del);
M777_EVRECV *fn_1_17268(M777_EVRECV *recv, s16 del);
float fn_1_172C0(float frames);
void fn_1_172D8(void *alloc);
void fn_1_172DC(void *alloc);
void fn_1_172E0(void *alloc);
void fn_1_172E4(void *alloc);
void fn_1_172E8(void *alloc);
void fn_1_172EC(void *alloc, void *ptr);
void fn_1_17314(void *alloc);
void fn_1_17318(void *alloc, void *ptr);
void fn_1_17340(void *alloc, void *pair);
void fn_1_1736C(void *alloc, M777_CHPAIR *dst, M777_CHPAIR *src);
void *fn_1_173C0(M777_CHPAIR *dst, M777_CHPAIR *src);
M777_SET *fn_1_1740C(M777_SET *dst, M777_SET *src);
void fn_1_17448(void *alloc, u32 *ptr, u32 *value);
void *fn_1_1747C(void *alloc, u32 num);
void *fn_1_174E0(M777_VECTOR *vec, s16 del);
void fn_1_1756C(M777_VECTOR *vec);
void fn_1_175C8(M777_VECTOR *vec, M777_EVENT *first, M777_EVENT *last, u8 *alloc);
void fn_1_17748(M777_VECTOR *vec, M777_EVENT *pos, s32 num, M777_EVENT *value);
void fn_1_17E4C(M777_EVQUEUE *queue);
void fn_1_17ED0(M777_EVQUEUE *queue, M777_EVENT *event);
M777_EVQUEUE *fn_1_17F64(M777_EVQUEUE *queue, u8 *comp, M777_VECTOR *src);
void fn_1_18048(M777_EVENT *first, M777_EVENT *last, u8 *comp);
void fn_1_18170(M777_EVENT *first, M777_EVENT *last, u8 *comp);
void fn_1_18294(M777_EVENT *first, M777_EVENT *last, u8 *comp);
void fn_1_1841C(M777_EVENT *first, s32 len, s32 hole, M777_EVENT *value, u8 *comp);
void *fn_1_18508(void *a, void *b);
void fn_1_18510(char *msg);
M777_LISTENER *fn_1_1854C(M777_LISTENER *obj, s32 eventId);
M777_LISTENER *fn_1_185D0(M777_LISTENER *obj, s16 del);
M777_LISTENER *fn_1_18628(M777_LISTENER *obj, s16 del);
M777_GOBJMAN *fn_1_18694(M777_GOBJMAN *man);
M777_TREE *fn_1_18720(M777_TREE *map, s16 del);
M777_GOBJMAN *fn_1_187A4(M777_GOBJMAN *man, s16 del);
void fn_1_189D0(M777_GOBJMAN *man, M777_LISTENER *obj);
void fn_1_18AB8(M777_LINKNODE *node);
void fn_1_18AEC(M777_GOBJMAN *man, M777_TREEPAIR *pair);
void fn_1_18C58(void);
void fn_1_18E08(s32 id, void (*func)(void));
void fn_1_18F10(s32 id, void (*func)(void));
M777_LINKNODE *fn_1_19018(s32 id);
s32 fn_1_190A4(s32 id);
void fn_1_19198(s32 id, M777_VECTOR *out);
M777_TREE *fn_1_192C8(M777_TREE *map, s16 del);
M777_TREE *fn_1_19344(M777_TREE *map, s16 del);
M777_TREE *fn_1_193C8(M777_TREE *map, s16 del);
void fn_1_19444(M777_TREENODE **result, M777_TREE *map, s32 *key);
M777_TREEPAIR *fn_1_19550(M777_TREE *map, s32 *key);
u8 fn_1_19678(M777_TREE *map, s32 *key);
void fn_1_197BC(M777_TREENODE **result, M777_TREE *map, s32 *key);
void fn_1_198C8(M777_TREE *map, M777_TREENODE *node);
void *fn_1_19D28(void *tree);
void *fn_1_19D30(void *tree);
void fn_1_19D34(M777_INSRESULT *result, M777_TREE *map, M777_TREEPAIR *pair);
void fn_1_19E88(M777_TREE *map, u8 *comp, u8 *alloc);
void fn_1_19EC8(M777_TREE *map, M777_TREENODE *node);
void *fn_1_1A328(void *tree);
void *fn_1_1A330(void *tree);
void fn_1_1A334(M777_INSRESULT *result, M777_TREE *map, M777_TREEPAIR *pair);
void fn_1_1A488(M777_TREE *map, u8 *comp, u8 *alloc);
M777_TREENODE *fn_1_1A4C8(M777_TREE *map, M777_TREENODE *parent, u8 left, u8 leftmost, M777_TREEPAIR *pair);
M777_TREENODE *fn_1_1A630(M777_TREE *map, M777_TREENODE *parent, u8 left, u8 leftmost, M777_TREEPAIR *pair);
void fn_1_1A798(M777_TREE *map, M777_TREENODE **it);
void *fn_1_1A8D4(void *obj, s16 del);
void fn_1_1A930(M777_LINKNODE *list, void (*func)(M777_LINKNODE *));
M777_LINKNODE *fn_1_1AA20(M777_LINKNODE *node, s16 del);
void fn_1_1AA78(void *alloc);
void fn_1_1AA7C(void *alloc);
void fn_1_1AA80(void *alloc);
void fn_1_1AA84(void *alloc);
void fn_1_1AA88(void *alloc, void *ptr);
void fn_1_1AAB0(void *alloc);
void fn_1_1AAB4(void *alloc, void *ptr);
void fn_1_1AADC(void *alloc);
M777_HOOKOBJ *fn_1_1AAE0(M777_HOOKOBJ *obj);
M777_HOOKOBJ *fn_1_1AB34(M777_HOOKOBJ *obj, s16 del);
void fn_1_1ABA8(HU3D_MODEL *model, Mtx *mtx);
void fn_1_1ADA8(M777_LINKNODE *node);
M777_LINKNODE *fn_1_1ADB4(M777_LINKNODE *node, s16 del);
void fn_1_1AE18(M777_LINKNODE *node);
void fn_1_1AE3C(M777_LINKNODE *node, M777_LINKNODE *head);
void fn_1_1AE6C(M777_LINKNODE *node, M777_LINKNODE *head);
void fn_1_1AE9C(M777_LINKNODE *src, M777_LINKNODE *dst);
void fn_1_1AF24(M777_LINKNODE *list, u8 (*comp)(M777_LINKNODE *, M777_LINKNODE *));
M777_LINKNODE *fn_1_1AFDC(u8 (*comp)(M777_LINKNODE *, M777_LINKNODE *), M777_LINKNODE *list);
M777_LINKNODE *fn_1_1B684(M777_LINKNODE **list);
M777_LINKNODE *fn_1_1B6D8(u8 (*comp)(M777_LINKNODE *, M777_LINKNODE *), M777_LINKNODE *a, M777_LINKNODE *b);
M777_MGCORE *fn_1_1B784(M777_MGCORE *core);
M777_MGCORE *fn_1_1B808(M777_MGCORE *core, s16 del);
void fn_1_1B910(M777_MGCORE *core, s32 objMax, s32 prio);
void fn_1_1B994(M777_MGCORE *core);
void fn_1_1B9FC(void);
void fn_1_1BA10(OMOBJ *obj);
u8 fn_1_1BAB4(M777_MGCORE *core);
void fn_1_1BB20(OMOBJ *obj);
void fn_1_1BC1C(s32 player);
BOOL fn_1_1BC90(s32 player);
void fn_1_1BD04(void);
void fn_1_1BD64(void);
BOOL fn_1_1BDC4(void);
void fn_1_1BE40(void);
void fn_1_1C020(s32 mes);
void fn_1_1C0A0(void);
void fn_1_1C0CC(void);
void fn_1_1C0F8(void);
void fn_1_1C11C(void);
void fn_1_1C120(M777_THREAD *thread);
void fn_1_1C180(M777_THREAD *thread);
void *fn_1_1C1E0(void *obj, s16 del);
void fn_1_1C23C(void);
void fn_1_1C2BC(M777_MGCORE *core);
void fn_1_1CB30(M777_MODEL *model);
M777_MODEL *fn_1_1CBAC(M777_MODEL *model, void *data);
M777_MODEL *fn_1_1CC48(M777_MODEL *model, u32 dataNum);
void fn_1_1CC8C(M777_MODEL *model, u32 dataNum);
M777_MODEL *fn_1_1CD2C(M777_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_1CDC8(s32 type);
M777_MODEL *fn_1_1CE34(M777_MODEL *model, s32 charNo, s32 type);
M777_MODEL *fn_1_1CF48(M777_MODEL *model, M777_MODEL *src);
M777_MODEL *fn_1_1CFF8(M777_MODEL *model, M777_MODEL *src);
void fn_1_1D0AC(M777_MODEL *model, s16 id);
void fn_1_1D0F4(M777_MODEL *model, u32 attr);
void fn_1_1D12C(M777_MODEL *model, u32 attr);
u32 fn_1_1D164(M777_MODEL *model);
void fn_1_1D198(M777_MODEL *model, M777_XFORMOBJ *obj);
void fn_1_1D214(M777_MODEL *model, HuVecF *pos);
void fn_1_1D25C(M777_MODEL *model, HuVecF *pos);
void fn_1_1D2A4(M777_MODEL *model, HuVecF *rot);
void fn_1_1D2EC(M777_MODEL *model, HuVecF *rot);
void fn_1_1D334(M777_MODEL *model, float rotY);
float fn_1_1D384(M777_MODEL *model);
void fn_1_1D3C0(M777_MODEL *model, HuVecF *scale);
void fn_1_1D408(M777_MODEL *model, float scale);
void fn_1_1D450(M777_MODEL *model, float tpLvl);
void fn_1_1D488(M777_MODEL *model, s16 layer);
void fn_1_1D4C0(M777_MODEL *model, u16 camBit);
u8 fn_1_1D4F8(M777_MODEL *model, u16 camBit);
s16 fn_1_1D544(M777_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
void fn_1_1D5AC(M777_MODEL *model, u8 dynamic);
void fn_1_1D5F0(M777_MODEL *model, HuVecF *amb);
void fn_1_1D634(M777_MODEL *model, void *hookData);
MtxPtr fn_1_1D654(M777_MODEL *model);
void fn_1_1D674(M777_MODEL *model, Mtx mtx);
void fn_1_1D6DC(M777_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_1D720(M777_MODEL *model, char *objName);
void fn_1_1D76C(M777_MODEL *model, M777_VECTOR *out);
void fn_1_1D818(M777_MODEL *model, M777_VECTOR *out, char *exclude);
M777_VECTOR *fn_1_1D8B0(M777_VECTOR *vec, s16 del);
M777_VECTOR *fn_1_1D944(M777_VECTOR *vec, s16 del);
void fn_1_1D9D0(M777_MODEL *model, M777_VECTOR *out, M777_VECTOR *exclude);
void fn_1_1DB4C(M777_MODEL *model);
void fn_1_1DB7C(M777_MODEL *model, char *objName);
void fn_1_1DBE0(M777_MODEL *model, char *objName);
void fn_1_1DC44(M777_MODEL *model);
void fn_1_1DC74(M777_MODEL *model);
void fn_1_1DCA4(M777_MODEL *model, char *objName);
void fn_1_1DCDC(M777_MODEL *model);
void fn_1_1DD0C(M777_MODEL *model, char *objName);
void fn_1_1DD70(M777_MODEL *model, char *objName);
void fn_1_1DDD0(M777_MODEL *model, char *objName);
void fn_1_1DE30(M777_MODEL *model, char *objName);
void fn_1_1DEC4(M777_MODEL *model, char *objName);
void fn_1_1DF58(M777_MODEL *model, char *objName, HuVecF *pos);
void fn_1_1DFA8(M777_MODEL *model, float time);
void fn_1_1DFE0(M777_MODEL *model, float time);
void fn_1_1E018(M777_MODEL *model, float time);
void fn_1_1E050(M777_MODEL *model, float start, float end);
float fn_1_1E0C8(M777_MODEL *model);
float fn_1_1E14C(M777_MODEL *model);
float fn_1_1E180(M777_MODEL *model);
float fn_1_1E1B4(M777_MODEL *model);
float fn_1_1E1E8(M777_MODEL *model);
float fn_1_1E21C(M777_MODEL *model);
void fn_1_1E250(M777_MODEL *model, float speed, u8 perSecond);
void fn_1_1E358(M777_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_1E3F8(M777_MODEL *model);
u8 fn_1_1E460(M777_MODEL *model);
u8 fn_1_1E588(M777_MODEL *model);
void fn_1_1E5CC(M777_MODEL *model);
void fn_1_1E5FC(M777_MODEL *model);
void fn_1_1E62C(M777_MODEL *model, char *objName, u32 attr);
void fn_1_1E66C(M777_MODEL *model, char *objName, s16 hookId);
void fn_1_1E6AC(M777_MODEL *model);
void fn_1_1E6DC(M777_MODEL *model, char *objName, s16 id);
void fn_1_1E730(void);
void fn_1_1E744(void);
char **OLD_fn_1_2063C(M777_VECTOR *vec, char **pos);
void fn_1_1F754(M777_MT *mt, u32 seed);
void fn_1_1F7C8(M777_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_1F98C(M777_MT *mt);
s32 fn_1_1FB18(M777_MT *mt);
float fn_1_1FCB0(M777_MT *mt);
float fn_1_1FE74(M777_MT *mt);
float fn_1_20038(M777_MT *mt);
double fn_1_2020C(M777_MT *mt);
float fn_1_20584(M777_MT *mt);
M777_PLAYER *fn_1_20754(M777_PLAYER *player, s32 playerNo, s32 type);
M777_PLAYER *fn_1_207BC(M777_PLAYER *player, s16 del);
void fn_1_20814(M777_PLAYER *player, s32 playerNo);
s32 fn_1_2081C(M777_PLAYER *player);
s16 fn_1_20884(M777_PLAYER *player);
s16 fn_1_208A0(M777_PLAYER *player);
u8 fn_1_208BC(M777_PLAYER *player);
s16 fn_1_208E8(M777_PLAYER *player);
void fn_1_20904(M777_PLAYER *player, s32 kind, s16 time);
BOOL fn_1_209D4(void);
M777_VECTOR *fn_1_20B8C(M777_VECTOR *vec, s16 del);
M777_VECTOR *fn_1_20C20(M777_VECTOR *vec, s16 del);
u16 fn_1_20CAC(M777_PLAYER *player);
u16 fn_1_20D5C(M777_PLAYER *player);
u16 fn_1_20E0C(M777_PLAYER *player);
float fn_1_20EBC(M777_PLAYER *player);
float fn_1_20F84(M777_PLAYER *player);
float fn_1_2104C(M777_PLAYER *player);
float fn_1_21114(M777_PLAYER *player);
float fn_1_211DC(M777_PLAYER *player);
float fn_1_212A4(M777_PLAYER *player);
u8 fn_1_2136C(M777_PLAYER *player);
u8 fn_1_21418(M777_PLAYER *player);
u8 fn_1_214C4(M777_PLAYER *player);
u16 fn_1_21570(M777_PLAYER *player);
u16 fn_1_2161C(M777_PLAYER *player);
float fn_1_216C8(M777_PLAYER *player);
void fn_1_21718(u8 on);
M777_VECTOR *fn_1_21728(M777_VECTOR *vec, s16 del);
void fn_1_217AC(M777_VECTOR *vec, u32 num, u16 *value);
void fn_1_218A8(M777_VECTOR *vec, s16 *pos, s32 num, s16 *value);
void fn_1_21C58(u32 seed);
s32 fn_1_21C88(void);
s32 fn_1_21CB0(s32 max);
float fn_1_21D0C(void);
float fn_1_21D34(float max);
float fn_1_21D6C(float min, float max);
void fn_1_21DBC(void);
ANIMDATA *OLD_fn_1_0(u32 dataNum);
M777_SIGN *OLD_fn_1_44(M777_SIGN *sign, s32 playerNo, s32 side);
M777_SIGN *OLD_fn_1_2E8(M777_SIGN *sign, s16 del);
void OLD_fn_1_3A8(M777_SIGN *sign);
void OLD_fn_1_3F0(M777_SIGN *sign, M777_EVMSG *msg);
void OLD_fn_1_4D8(M777_SIGN *sign);
void OLD_fn_1_580(M777_SIGN *sign);
void OLD_fn_1_5A8(M777_SIGN *sign);
void OLD_fn_1_60C(M777_SIGN *sign);
u8 OLD_fn_1_670(M777_SIGN *sign);
void OLD_fn_1_8AC(M777_SIGN *sign, Mtx *view);
M777_SIGN *OLD_fn_1_1210(M777_SIGN *sign, s16 del);
void OLD_fn_1_1290(M777_SIGN *sign);
void OLD_fn_1_1294(void);
void OLD_fn_1_12F8(void);
void OLD_fn_1_1300(void);
void OLD_fn_1_1308(void);
void OLD_fn_1_1310(void);
void OLD_fn_1_1318(void);
ANIMDATA *OLD_fn_1_1320(u32 dataNum);
M777_CAMDIR *OLD_fn_1_136C(M777_CAMDIR *dir);
M777_CAMDIR *OLD_fn_1_173C(M777_CAMDIR *dir, s16 del);
void OLD_fn_1_17D8(M777_CAMDIR *dir);
void OLD_fn_1_1820(M777_CAMDIR *dir);
void OLD_fn_1_1824(M777_CAMDIR *dir);
void OLD_fn_1_1868(M777_CAMDIR *dir);
void OLD_fn_1_1970(M777_CAMDIR *dir);
void OLD_fn_1_19F8(M777_CAMDIR *dir);
void OLD_fn_1_19FC(M777_CAMDIR *dir, M777_EVMSG *msg);
void OLD_fn_1_1AF8(M777_CAMDIR *dir);
u8 OLD_fn_1_1B70(M777_CAMDIR *dir);
void *OLD_fn_1_1EE4(void *obj, s16 del);
float OLD_fn_1_1F40(float sec);
void OLD_fn_1_1F54(void);
void OLD_fn_1_1F88(void);
void OLD_fn_1_1F90(void);
M777_SPOTDBG *OLD_fn_1_1F98(M777_SPOTDBG *dbg);
M777_SPOTDBG *OLD_fn_1_20D8(M777_SPOTDBG *dbg, s16 del);
void OLD_fn_1_217C(M777_SPOTDBG *dbg);
void OLD_fn_1_2180(M777_SPOTDBG *dbg, Mtx *view);
void OLD_fn_1_2654(void);
void OLD_fn_1_2688(void);
void OLD_fn_1_2690(void);
M777_PART *OLD_fn_1_2698(M777_PART *obj, ANIMDATA *anim, HuVecF *pos, s16 max);
M777_PART *OLD_fn_1_27AC(M777_PART *obj, s16 del);
void OLD_fn_1_2824(M777_PART *obj);
void OLD_fn_1_2828(M777_PART *obj);
M777_CONFETTI *OLD_fn_1_282C(M777_CONFETTI *obj, ANIMDATA *anim, HuVecF *pos, s16 max, s32 layer, s32 dir, s32 side, s32 spot, s32 kind);
void OLD_fn_1_2B24(M777_CONFETTI *obj, HU3D_PARTICLE_DATA *data, s16 model, s32 no, s32 dir);
M777_CONFETTI *OLD_fn_1_2EDC(M777_CONFETTI *obj, s16 del);
void OLD_fn_1_2F84(M777_CONFETTI *obj);
void OLD_fn_1_2FCC(HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx);
void OLD_fn_1_3028(M777_CONFETTI *obj, HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx);
void OLD_fn_1_358C(M777_CONFETTI *obj);
void OLD_fn_1_3638(M777_CONFETTI *obj);
void OLD_fn_1_363C(M777_CONFETTI *obj, M777_EVMSG *msg);
M777_GLOW *OLD_fn_1_3700(M777_GLOW *obj, ANIMDATA *anim, HuVecF *pos, s16 max, float scaleMax, s32 side, s32 spot);
M777_GLOW *OLD_fn_1_39C0(M777_GLOW *obj, s16 del);
void OLD_fn_1_3A4C(M777_GLOW *obj, HU3D_PARTICLE_DATA *data);
void OLD_fn_1_3BCC(M777_GLOW *obj);
void OLD_fn_1_3C70(HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx);
void OLD_fn_1_3CCC(M777_GLOW *obj, HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx);
M777_GLOW *OLD_fn_1_3DDC(M777_GLOW *obj, ANIMDATA *anim, HuVecF *pos, s16 max, s32 side);
M777_GLOW *OLD_fn_1_4090(M777_GLOW *obj, s16 del);
void OLD_fn_1_411C(M777_GLOW *obj, HU3D_PARTICLE_DATA *data, s32 no);
void OLD_fn_1_424C(M777_GLOW *obj);
void OLD_fn_1_42D0(HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx);
void OLD_fn_1_432C(M777_GLOW *obj, HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx);
void OLD_fn_1_44F8(M777_PART *obj);
void OLD_fn_1_44FC(M777_PART *obj);
void OLD_fn_1_4500(M777_PART *obj);
void OLD_fn_1_4504(M777_PART *obj);
void OLD_fn_1_4508(void);
void OLD_fn_1_4584(void);
void OLD_fn_1_458C(void);
ANIMDATA *OLD_fn_1_4594(u32 dataNum);
M777_VECTOR *OLD_fn_1_45E0(M777_VECTOR *cache);
M777_VECTOR *OLD_fn_1_46BC(M777_VECTOR *vec, s16 del);
M777_VECTOR *OLD_fn_1_4750(M777_VECTOR *vec, s16 del);
M777_VECTOR *OLD_fn_1_47DC(M777_VECTOR *cache, s16 del);
void OLD_fn_1_4890(M777_VECTOR *cache, HuVecF *pos, s32 max0, s32 max1, s32 layer, s32 dir, s32 side, s32 spot);
void OLD_fn_1_49C0(M777_VECTOR *cache, HuVecF *pos, s32 max, float scaleMax, s32 side, s32 spot);
void OLD_fn_1_4A6C(M777_VECTOR *cache, HuVecF *pos, s32 max, float scale, s32 side);
M777_VECTOR *OLD_fn_1_4B10(M777_VECTOR *vec, s16 del);
void OLD_fn_1_4B94(M777_VECTOR *vec, u32 *pos, s32 num, u32 *value);
void *OLD_fn_1_4F4C(void *obj, s16 del);
ANIMDATA *OLD_fn_1_4FA8(u32 dataNum);
M777_STAGE *OLD_fn_1_4FEC(M777_STAGE *stage);
M777_VECTOR *OLD_fn_1_5064(M777_VECTOR *vec, s16 del);
M777_VECTOR *OLD_fn_1_50F8(M777_VECTOR *vec, s16 del);
M777_VECTOR *OLD_fn_1_5184(M777_VECTOR *vec, s16 del);
M777_VECTOR *OLD_fn_1_5218(M777_VECTOR *vec, s16 del);
M777_STAGE *OLD_fn_1_52A4(M777_STAGE *stage, s16 del);
void OLD_fn_1_538C(M777_STAGE *stage);
void OLD_fn_1_53D0(M777_STAGE *stage);
void OLD_fn_1_5414(M777_STAGE *stage);
void OLD_fn_1_5478(M777_STAGE *stage);
void OLD_fn_1_54BC(M777_STAGE *stage);
void OLD_fn_1_5500(M777_STAGE *stage);
void OLD_fn_1_5564(M777_STAGE *stage);
void *OLD_fn_1_55A8(void *obj, s16 del);
void OLD_fn_1_5604(void);
M777_GAME *OLD_fn_1_5638(M777_GAME *game);
M777_GAME *OLD_fn_1_577C(M777_GAME *game, s16 del);
void OLD_fn_1_5864(M777_GAME *game);
void OLD_fn_1_58EC(M777_GAME *game);
void OLD_fn_1_5924(M777_GAME *game);
u8 OLD_fn_1_5B74(M777_GAME *game);
M777_VECTOR *OLD_fn_1_5D90(M777_VECTOR *vec, s16 del);
M777_VECTOR *OLD_fn_1_5E24(M777_VECTOR *vec, s16 del);
void OLD_fn_1_5EB0(M777_GAME *game);
void OLD_fn_1_5EB4(M777_GAME *game);
M777_SCENE **OLD_fn_1_5EB8(M777_SCENE **slot, s16 del);
void OLD_fn_1_5F44(void);
double OLD_fn_1_5FF4(double sec);
s32 OLD_fn_1_6008(s32 sec);
void OLD_fn_1_6010(void);
void OLD_fn_1_6018(void);
void OLD_fn_1_6020(void);
void OLD_fn_1_6028(void);
s32 OLD_fn_1_6030(s32 max);
M777_WORLD *OLD_fn_1_6058(M777_WORLD *world);
M777_VECTOR *OLD_fn_1_61B4(M777_VECTOR *vec, s16 del);
M777_VECTOR *OLD_fn_1_6248(M777_VECTOR *vec, s16 del);
M777_WORLD *OLD_fn_1_62D4(M777_WORLD *world, s16 del);
void OLD_fn_1_63CC(M777_WORLD *world);
void OLD_fn_1_6408(M777_WORLD *world);
M777_VECTOR *OLD_fn_1_6544(M777_VECTOR *vec, s16 del);
M777_VECTOR *OLD_fn_1_65D8(M777_VECTOR *vec, s16 del);
void OLD_fn_1_6664(M777_WORLD *world);
void OLD_fn_1_6A60(M777_WORLD *world);
s32 OLD_fn_1_6B74(M777_WORLD *world, u32 i);
void OLD_fn_1_6BB8(M777_WORLD *world);
void OLD_fn_1_6BBC(M777_WORLD *world);
void OLD_fn_1_6BC0(M777_WORLD *world);
void OLD_fn_1_6BC4(M777_WORLD *world, M777_EVMSG *msg);
u32 *OLD_fn_1_6C50(M777_VECTOR *vec, u32 i);
void OLD_fn_1_6CC8(void);
void OLD_fn_1_6EDC(void);
void OLD_fn_1_6EE4(void);
void *OLD_fn_1_6EEC(void *obj, s16 del);
void OLD_fn_1_6FA8(void);
void *OLD_fn_1_7028(s32 dataNum);
M777_STAGEW *OLD_fn_1_706C(M777_STAGEW *stage);
u32 *OLD_fn_1_760C(u32 *slot);
M777_STAGEW *OLD_fn_1_7618(M777_STAGEW *stage, s16 del);
void OLD_fn_1_76B4(M777_STAGEW *stage);
void OLD_fn_1_76FC(M777_STAGEW *stage);
void OLD_fn_1_7700(M777_STAGEW *stage);
void OLD_fn_1_7768(M777_STAGEW *stage);
void OLD_fn_1_787C(M777_STAGEW *stage);
void OLD_fn_1_7974(M777_STAGEW *stage);
void OLD_fn_1_7A94(M777_STAGEW *stage);
void OLD_fn_1_7C10(M777_STAGEW *stage);
void OLD_fn_1_7C14(M777_STAGEW *stage, M777_EVMSG *msg);
void OLD_fn_1_7D44(M777_STAGEW *stage);
void OLD_fn_1_8110(M777_STAGEW *stage, M777_LID *lid);
void *OLD_fn_1_814C(void *obj, s16 del);
void OLD_fn_1_81A8(void);
void OLD_fn_1_81DC(void);
void OLD_fn_1_81E4(void);
M777_GPLAYER *OLD_fn_1_81EC(M777_GPLAYER *gp, s32 playerNo);
M777_GPLAYER *OLD_fn_1_8724(M777_GPLAYER *gp, s16 del);
void OLD_fn_1_87EC(M777_GPLAYER *gp);
void OLD_fn_1_87F0(M777_GPLAYER *gp);
void OLD_fn_1_8A4C(M777_GPLAYER *gp);
void OLD_fn_1_8B14(M777_GPLAYER *gp);
void OLD_fn_1_8C0C(M777_GPLAYER *gp);
void OLD_fn_1_8CC8(M777_GPLAYER *gp);
void OLD_fn_1_8D64(M777_GPLAYER *gp);
void OLD_fn_1_95AC(M777_GPLAYER *gp);
void OLD_fn_1_9698(M777_GPLAYER *gp);
void OLD_fn_1_996C(M777_GPLAYER *gp);
void OLD_fn_1_9A10(M777_GPLAYER *gp);
void OLD_fn_1_9A14(M777_GPLAYER *gp);
void OLD_fn_1_9A90(M777_GPLAYER *gp, M777_EVMSG *msg);
u8 OLD_fn_1_9D60(M777_GPLAYER *gp, float target, float step);
M777_CTRL **OLD_fn_1_9F44(M777_CTRL **slot, s16 del);
void OLD_fn_1_9FC0(void);
void OLD_fn_1_A100(void);
void OLD_fn_1_A108(void);
void *OLD_fn_1_A110(s32 dataNum);
M777_MARK *OLD_fn_1_A154(M777_MARK *mark, s32 playerNo);
M777_MARK *OLD_fn_1_A2A4(M777_MARK *mark, s16 del);
void OLD_fn_1_A348(M777_MARK *mark);
void OLD_fn_1_A3C8(M777_MARK *mark, Mtx *view);
void OLD_fn_1_A7F8(void);
void OLD_fn_1_A844(void);
void OLD_fn_1_A84C(void);
M777_CTRL *OLD_fn_1_A854(M777_CTRL *ctrl);
M777_CTRL *OLD_fn_1_A8E8(M777_CTRL *ctrl, s16 del);
void OLD_fn_1_A94C(M777_CTRL *ctrl);
M777_CTRL *OLD_fn_1_A950(M777_CTRL *ctrl, s32 playerNo, s32 side);
M777_CTRL *OLD_fn_1_AA1C(M777_CTRL *ctrl, s16 del);
void OLD_fn_1_AA94(M777_CTRL *ctrl, M777_GPLAYER *gp);
M777_COMCTRL *OLD_fn_1_AB04(M777_COMCTRL *ctrl, s32 level, s32 playerNo, s32 side);
M777_COMCTRL *OLD_fn_1_ACC0(M777_COMCTRL *ctrl, s16 del);
void OLD_fn_1_AD38(M777_COMCTRL *ctrl);
void OLD_fn_1_AD80(M777_COMCTRL *ctrl, void *arg);
void OLD_fn_1_ADC4(M777_COMCTRL *ctrl);
void OLD_fn_1_B0BC(M777_COMCTRL *ctrl);
void OLD_fn_1_B3DC(M777_COMCTRL *ctrl);
void OLD_fn_1_B5A0(M777_COMCTRL *ctrl, M777_EVMSG *msg);
void OLD_fn_1_B66C(M777_COMCTRL *ctrl);
void OLD_fn_1_B760(M777_COMCTRL *ctrl);
void OLD_fn_1_B764(void);
M777_TIMEROBJ *OLD_fn_1_B798(M777_TIMEROBJ *t);
M777_TIMEROBJ *OLD_fn_1_B8B0(M777_TIMEROBJ *t, s16 del);
void OLD_fn_1_B954(M777_TIMEROBJ *t);
void OLD_fn_1_B99C(M777_TIMEROBJ *t);
u8 OLD_fn_1_B9B0(M777_TIMEROBJ *t);
void OLD_fn_1_BA08(M777_TIMEROBJ *t);
void OLD_fn_1_BA0C(M777_TIMEROBJ *t);
void OLD_fn_1_BA8C(M777_TIMEROBJ *t);
void OLD_fn_1_BB04(M777_TIMEROBJ *t, M777_EVMSG *msg);
void *OLD_fn_1_BBB0(void *obj, s16 del);
void OLD_fn_1_BC0C(void);
void OLD_fn_1_BC40(void);
void OLD_fn_1_BC48(void);
void OLD_fn_1_23848(void);
s32 OLD_fn_1_2384C(void);
M777_THREAD *OLD_fn_1_23870(M777_THREAD *th, u32 stackSize);
M777_THREAD *OLD_fn_1_238EC(M777_THREAD *th, s16 del);
u8 OLD_fn_1_23950(M777_THREAD *th);
s32 OLD_fn_1_23998(M777_THREAD *th, s32 value);
s32 OLD_fn_1_23A1C(M777_THREAD *th, s32 value);
void *OLD_fn_1_23A7C(void *arg);
M777_OSTHREAD *OLD_fn_1_23AD8(M777_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M777_OSTHREAD *OLD_fn_1_23B60(M777_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void OLD_fn_1_23BDC(M777_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M777_OSTHREAD *OLD_fn_1_23CA0(M777_OSTHREAD *th, s16 del);
u32 OLD_fn_1_23DB8(M777_OSTHREAD *th);
BOOL OLD_fn_1_23E58(u32 *stack, s32 mode);
void OLD_fn_1_23ECC(u32 *stack, u32 words);
void fn_1_247A0(void);
s32 fn_1_247A4(void);
M777_THREAD *fn_1_247C8(M777_THREAD *th, u32 stackSize);
M777_THREAD *fn_1_24844(M777_THREAD *th, s16 del);
u8 fn_1_248A8(M777_THREAD *th);
s32 fn_1_248F0(M777_THREAD *th, s32 value);
s32 fn_1_24974(M777_THREAD *th, s32 value);
void *fn_1_249D4(void *arg);
M777_OSTHREAD *fn_1_24A30(M777_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M777_OSTHREAD *fn_1_24AB8(M777_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_24B34(M777_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M777_OSTHREAD *fn_1_24BF8(M777_OSTHREAD *th, s16 del);
u32 fn_1_24D10(M777_OSTHREAD *th);
BOOL fn_1_24DB0(u32 *stack, s32 mode);
void fn_1_24E24(u32 *stack, u32 words);
M777_TIMER *fn_1_24E70(M777_TIMER *timer, s32 type);
M777_TIMER *fn_1_24F08(M777_TIMER *timer, s16 del);
void fn_1_24F5C(M777_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime);
s32 fn_1_24FA4(M777_TIMER *timer);
void fn_1_24FD4(M777_TIMER *timer, float x, float y);
void fn_1_25014(M777_TIMER *timer, s32 x, s32 y);
void fn_1_250C4(M777_TIMER *timer, float *x, float *y);
void fn_1_25104(M777_TIMER *timer, s32 offType);
void fn_1_25188(M777_TIMER *timer);
void fn_1_251B8(M777_TIMER *timer);
void fn_1_251E4(M777_TIMER *timer);
void fn_1_25214(M777_TIMER *timer);
u8 fn_1_25250(M777_TIMER *timer);
void fn_1_25290(M777_TIMER *timer, s32 recordTime);
void fn_1_252DC(M777_TIMER *timer, u8 r, u8 g, u8 b);
#endif
