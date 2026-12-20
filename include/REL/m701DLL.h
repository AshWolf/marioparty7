#ifndef M701DLL_H
#define M701DLL_H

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

/* 3D sound: screen layout per camera (lbl_1_data_408) and distance volume (lbl_1_data_4C8). */
typedef struct M701_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M701_PANINFO;

typedef struct M701_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M701_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M701_FILE_s {
    u8 data[0x50];
} M701_FILE;
extern M701_FILE __files[];
#define M701_STDERR (&__files[2])
int fprintf(M701_FILE *file, const char *fmt, ...);
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, s32 wrapS, s32 wrapT, s32 filter);

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M701_TREENODE_s {
    struct M701_TREENODE_s *left; /* 0x00 */
    struct M701_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M701_TREENODE;

typedef struct M701_TREE_s {
    u32 size; /* 0x00 */
    M701_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M701_TREENODE *leftmost; /* 0x0C */
} M701_TREE;

typedef struct M701_TREEPAIR_s {
    u32 key;
    void *value;
} M701_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M701_MEMBLOCK_s {
    struct M701_MEMBLOCK_s *next; /* 0x00 */
    struct M701_MEMBLOCK_s *prev; /* 0x04 */
    struct M701_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x10];
} M701_MEMBLOCK;

typedef struct M701_MEMMAN_s {
    M701_MEMBLOCK *freeList; /* 0x00 */
    M701_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M701_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M701_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M701_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M701_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M701_VECTOR;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M701_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M701_FITVIEW;

typedef struct M701_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M701_FITTARGET;

typedef struct M701_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M701_VECTOR pts; /* 0x34: HuVecF */
    M701_VECTOR rad; /* 0x40: float */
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
} M701_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M701_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M701_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M701_SET_s {
    u32 size; /* 0x00 */
    M701_TREENODE *root; /* 0x04: the header node's left */
    M701_TREENODE *leftmost; /* 0x08 */
} M701_SET;

typedef struct M701_CHNODE_s {
    struct M701_CHNODE_s *left; /* 0x00 */
    struct M701_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    s32 ch; /* 0x0C */
    M701_SET set; /* 0x10 */
} M701_CHNODE;

typedef struct M701_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M701_EVMSG;

typedef struct M701_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M701_EVENT;

typedef struct M701_EVQUEUE_s {
    M701_VECTOR events; /* 0x00: M701_EVENT */
    u8 comp; /* 0x0C */
} M701_EVQUEUE;

typedef struct M701_BROADCASTER_s {
    M701_TREE channels; /* 0x00 */
    M701_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M701_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M701_EVRECV_s {
    void **vtbl;
} M701_EVRECV;

typedef struct M701_EVFUNC_s {
    u8 (*func)(M701_EVRECV *recv, M701_EVMSG *msg);
    M701_EVMSG *msg;
} M701_EVFUNC;

typedef struct M701_INSRESULT_s {
    void *node;
    u8 inserted;
} M701_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M701_CHPAIR_s {
    s32 ch;
    M701_SET set;
} M701_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M701_DEBUGCAM_s {
    M701_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M701_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M701_LINKNODE_s {
    struct M701_LINKNODE_s *prev; /* 0x00 */
    struct M701_LINKNODE_s *next; /* 0x04 */
} M701_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M701_LISTENER_s {
    M701_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M701_LISTENER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M701_GOBJMAN_s {
    M701_TREE lists; /* 0x00: map<s32, M701_LINKNODE *> */
    M701_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M701_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M701_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (lbl_1_bss_68). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M701_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M701_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M701_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M701_MT;

/* sphere.cpp (math.c): a sphere. */
typedef struct M701_SPHERE_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M701_SPHERE;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M701_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} OSSemaphore;
void OSInitSemaphore(OSSemaphore *sem, s32 count);
s32 OSWaitSemaphore(OSSemaphore *sem);
s32 OSSignalSemaphore(OSSemaphore *sem);

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M701_OSTHREAD_s {
    OSThread thread; /* 0x000 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M701_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M701_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M701_OSTHREAD os; /* 0x008 */
    OSSemaphore sem; /* 0x328 */
    s32 value; /* 0x334 */
} M701_THREAD;

/* timer.cpp: a minigame timer. */
typedef struct M701_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M701_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M701_MODEL_s {
    s16 id; /* 0x00 */
} M701_MODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M701_HOOKOBJ_s {
    M701_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M701_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's fn_1_1CF64 applies it to a model). */
typedef struct M701_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M701_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M701_CAMMOTION_s {
    M701_MODEL model; /* 0x00 */
    M701_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M701_CAMMOTION;

typedef struct M701_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M701_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M701_CHARMODEL_s {
    M701_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M701_VECTOR motions; /* 0x08: M701_CHARMOT */
} M701_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M701_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M701_CHARMODEL chr; /* 0x04 */
} M701_PLAYER;

typedef struct M701_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M701_CHARMOTFUNC;

/* __register_global_object chain entry. */
typedef struct M701_DTORLINK_s {
    struct M701_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M701_DTORLINK;


/* An angle kept inside [min, max), wrapping around. */
typedef struct M701_WRAPANGLE_s {
    float min; /* 0x00 */
    float max; /* 0x04 */
    float range; /* 0x08 */
    float value; /* 0x0C */
} M701_WRAPANGLE;

/* A computer player's pad: a stick that turns toward a wanted direction, and buttons. */
typedef struct M701_COMPAD_s {
    u16 camBit; /* 0x00 */
    M701_WRAPANGLE dir; /* 0x04 */
    float stickX; /* 0x14 */
    float stickY; /* 0x18 */
    u32 btnDown; /* 0x1C */
    u32 btn; /* 0x20 */
} M701_COMPAD;

/* scorebox.cpp: a player's score box. */
typedef struct M701_SCOREBOX_s {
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
} M701_SCOREBOX;

/* ---- The game (game.c) ---- */

/* The stage: a vector at 0 and the four stage models at 0xC (lbl_1_bss_3C). */
typedef struct M701_STAGE_s {
    M701_VECTOR a; /* 0x00 */
    M701_VECTOR models; /* 0x0C */
} M701_STAGE;

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M701_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M701_PTMF;

/* std::list node and list as laid out by this MSL. */
typedef struct M701_LNODE_s {
    struct M701_LNODE_s *prev; /* 0x00 */
    struct M701_LNODE_s *next; /* 0x04 */
} M701_LNODE;

typedef struct M701_LIST_s {
    u32 size; /* 0x00 */
    M701_LNODE head; /* 0x04 */
} M701_LIST;

/* A controller's reading of the pad. */
typedef struct M701_PADIN_s {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float mag; /* 0x08 */
    u32 btnDown; /* 0x0C */
    u32 btn; /* 0x10 */
} M701_PADIN;

/* The minigame's player object (0x88): the MgPlayer actor, its controller and motions. */
typedef struct M701_GPLAYER_s {
    M701_LISTENER listener; /* 0x00 */
    M701_EVRECV recv; /* 0x10 */
    s16 model; /* 0x14 */
    s16 charNo; /* 0x16 */
    s32 playerNo; /* 0x18 */
    s32 grpNo; /* 0x1C */
    u32 pad20;
    s32 jumpEvery; /* 0x24: jumps before the next flag */
    u8 pad28[8];
    float rotY; /* 0x30 */
    u8 jumped; /* 0x34 */
    u8 com; /* 0x35 */
    u8 pad36[2];
    HuVecF pos; /* 0x38 */
    HuVecF unk44; /* 0x44 */
    u8 pad50[0xC];
    MGPLAYER *actor; /* 0x5C */
    void **ctrl; /* 0x60: the pad or computer controller (vtbl at 0) */
    s32 motNo; /* 0x64 */
    M701_VECTOR mots; /* 0x68: vector<s16> of motion ids */
    u8 unk74; /* 0x74 */
    s32 jumps; /* 0x78 */
    M701_PTMF state; /* 0x7C */
} M701_GPLAYER;

/* The camera object (0x9C). */
typedef struct M701_CAMOBJ_s {
    M701_LISTENER listener; /* 0x00 */
    M701_EVRECV recv; /* 0x10 */
    M701_CAMERA cam; /* 0x14 */
    u8 pad38[0x24];
    M701_DEBUGCAM dbg; /* 0x5C */
    s32 unk84; /* 0x84 */
    s32 motModel; /* 0x88 */
    u32 pad8C;
    M701_PTMF state; /* 0x90 */
} M701_CAMOBJ;

/* A player's entry in the world. */
typedef struct M701_WPLAYER_s {
    HuVecF pos; /* 0x00 */
    s32 target; /* 0x0C: the note this player goes for */
    u32 mask; /* 0x10: notes this player already has */
    float dist; /* 0x14 */
    u8 unk18; /* 0x18 */
    u8 done; /* 0x19 */
    u8 unk1A; /* 0x1A */
    u8 com; /* 0x1B: a computer player (no rumble) */
} M701_WPLAYER;

/* A note in the world. */
typedef struct M701_NOTE_s {
    u8 taken; /* 0x00 */
    u8 onFloor; /* 0x01 */
    u8 pad2[2];
    s32 no; /* 0x04 */
    u32 mask; /* 0x08 */
    HuVecF pos; /* 0x0C */
    HuVecF prevPos; /* 0x18 */
    HuVecF dest; /* 0x24: where a computer player stands to take it */
} M701_NOTE;

/* The world (bss_8, the 0x298 object built by fn_1_7D80). */
typedef struct M701_WORLD_s {
    M701_LISTENER listener; /* 0x000 */
    M701_EVRECV recv; /* 0x010 */
    M701_VECTOR a; /* 0x014 */
    M701_WPLAYER players[4]; /* 0x020 */
    s32 winner; /* 0x090 */
    s32 winCount; /* 0x094 */
    u8 done; /* 0x098 */
    M701_VECTOR b; /* 0x09C */
    M701_NOTE notes[10]; /* 0x0A8 */
    float time; /* 0x288 */
    M701_PTMF state; /* 0x28C */
} M701_WORLD;

/* The scene objects the game owns (0x4C): the event dispatcher, the object manager and the
 * stage. */
typedef struct M701_SCENE_s {
    u8 events[4]; /* 0x00 */
    u8 man[0x30]; /* 0x04 */
    M701_STAGE stage; /* 0x34 */
} M701_SCENE;

/* An instrument on the stage (the xylophone bars, drums and piano keys share this base,
 * 0x34 bytes): it plays its note when a player stands on it. */
typedef struct M701_INSTR_s {
    M701_LISTENER listener; /* 0x00 */
    M701_HOOKOBJ hook; /* 0x10: draws the hit box */
    M701_EVRECV recv; /* 0x18 */
    u8 hit[4]; /* 0x1C: each player is standing on it */
    M701_MODEL model; /* 0x20 */
    u8 pad22[2];
    M701_PTMF state; /* 0x24 */
    u8 done; /* 0x30 */
} M701_INSTR;

/* A xylophone bar (0x5C). */
typedef struct M701_BAR_s {
    M701_INSTR base; /* 0x00 */
    HuVecF pos; /* 0x34 */
    float rotY; /* 0x40 */
    s32 no; /* 0x44 */
    float time; /* 0x48 */
    s32 step; /* 0x4C */
    M701_PTMF demo; /* 0x50 */
} M701_BAR;

/* A drum (0x48). */
typedef struct M701_DRUM_s {
    M701_INSTR base; /* 0x00 */
    HuVecF pos; /* 0x34 */
    float radius; /* 0x40 */
    s32 no; /* 0x44 */
} M701_DRUM;

/* The piano (0x154): eleven keys in one model. */
typedef struct M701_PIANO_s {
    M701_INSTR base; /* 0x000 */
    HSF_OBJECT *keyObj[11]; /* 0x034 */
    HuVecF keyPos[11]; /* 0x060 */
    float keyRot[11]; /* 0x0E4 */
    s32 keyDown[11]; /* 0x110: 0 while a player stands on the key */
    u8 pad13C[11];
    u8 played[11]; /* 0x147 */
} M701_PIANO;

/* The game timer object (0xC, lbl_1_bss_34). */
typedef struct M701_TIMEROBJ_s {
    M701_EVRECV recv; /* 0x0 */
    u8 timer[4]; /* 0x4: an M701_TIMER */
    u8 started; /* 0x8 */
} M701_TIMEROBJ;

/* One player's score display: a score box and a group of note sprites. */
typedef struct M701_SCOREENT_s {
    M701_SCOREBOX *box; /* 0x00 */
    s16 grp; /* 0x04 */
    s32 charNo; /* 0x08 */
    s32 playerNo; /* 0x0C */
    s32 unk10; /* 0x10 */
    float x; /* 0x14 */
    float y; /* 0x18 */
} M701_SCOREENT;

/* The score display (0x74, lbl_1_bss_30). */
typedef struct M701_SCORE_s {
    M701_EVRECV recv; /* 0x00 */
    M701_SCOREENT ent[4]; /* 0x04 */
} M701_SCORE;

/* A game object holding one model. */
typedef struct M701_MODELOBJ_s {
    M701_LISTENER listener; /* 0x00 */
    M701_MODEL *model; /* 0x10 */
    M701_PTMF state; /* 0x14 */
} M701_MODELOBJ;

/* The minigame object: the core, the script thread and an event receiver. */
typedef struct M701_GAME_s {
    M701_MGCORE core; /* 0x000 */
    M701_THREAD thread; /* 0x030 */
    M701_EVRECV recv; /* 0x368 */
    u8 unk36C; /* 0x36C */
    M701_SCENE *scene; /* 0x370 */
} M701_GAME;

/* Controller base: the pad reading, the player and a computer pad. */
/* A falling star that drifts down the screen and bursts into sparkles near the floor
 * (the 0x98 object; fn_1_49F4 builds the base, fn_1_6F64 the kinds). */
typedef struct M701_STAR_s {
    M701_LISTENER listener; /* 0x00 */
    M701_EVRECV recv; /* 0x10 */
    struct M701_MODEL_s *model; /* 0x14 */
    HuVecF prevPos; /* 0x18 */
    HuVecF pos; /* 0x24 */
    HuVecF vel; /* 0x30 */
    float speed; /* 0x3C */
    s32 delay; /* 0x40 */
    s32 showTime; /* 0x44 */
    float unk48; /* 0x48 */
    float scale; /* 0x4C */
    float startY; /* 0x50 */
    HuVecF floor; /* 0x54 */
    s32 no; /* 0x60 */
    s32 unk64; /* 0x64 */
    u8 caught; /* 0x68 */
    u8 unk69; /* 0x69 */
    u8 onFloor; /* 0x6A */
    s16 partModel; /* 0x6C */
    ANIMDATA *anim; /* 0x70 */
    HU3D_PARTICLE *part; /* 0x74 */
    s32 fade; /* 0x78 */
    M701_PTMF state; /* 0x7C */
    M701_VECTOR vec; /* 0x88 */
    u32 mask; /* 0x94 */
} M701_STAR;

/* A particle effect object (a game object holding a particle model). */
typedef struct M701_EFFECT_s {
    M701_LISTENER listener; /* 0x00 */
    s16 model; /* 0x10 */
    u8 pad12[6];
    HU3D_PARTICLE *part; /* 0x18 */
    HuVecF unk1C; /* 0x1C */
    u8 unk28; /* 0x28 */
    float unk2C; /* 0x2C */
    s32 unk30; /* 0x30 */
    s32 frame; /* 0x34 */
} M701_EFFECT;

/* A ring of sparkles that spreads out when a note is played. */
typedef struct M701_SPARKLE_s {
    M701_EFFECT base; /* 0x00 */
    u8 pad38[0x30];
    M701_PTMF state; /* 0x68 */
    float time; /* 0x74 */
    float life; /* 0x78 */
    s32 unk7C; /* 0x7C */
    s32 left; /* 0x80: sparkles still moving */
    s32 color; /* 0x84 */
    s32 kind; /* 0x88 */
    u8 done; /* 0x8C */
} M701_SPARKLE;

typedef struct M701_CTRL_s {
    void **vtbl; /* 0x00 */
    M701_PADIN in; /* 0x04 */
    u32 unk18; /* 0x18 */
    MGPLAYER *actor; /* 0x1C */
    M701_GPLAYER *player; /* 0x20 */
    M701_COMPAD pad; /* 0x24 */
} M701_CTRL;

typedef struct M701_PADCTRL_s {
    M701_CTRL base; /* 0x00 */
    s32 padNo; /* 0x48 */
} M701_PADCTRL;

/* The computer controller: walks to notes and jumps for them. */
typedef struct M701_COMCTRL_s {
    M701_CTRL base; /* 0x00 */
    M701_EVRECV recv; /* 0x48 */
    HuVecF move; /* 0x4C */
    s32 padNo; /* 0x58 */
    s32 slot; /* 0x5C */
    s32 unk60; /* 0x60 */
    s32 unk64; /* 0x64 */
    s32 level; /* 0x68 */
    float range; /* 0x6C */
    s32 timer; /* 0x70 */
    float waitTime; /* 0x74 */
    float chance; /* 0x78 */
    u8 boosted; /* 0x7C */
    M701_LIST list; /* 0x80 */
    HuVecF target; /* 0x8C */
    u8 pad98[0xC];
    s32 unkA4[5]; /* 0xA4 */
    M701_PTMF state; /* 0xB8 */
} M701_COMCTRL;



HU3D_CAMERA *fn_1_DC50(u16 mask);
M701_PANINFO *fn_1_DCB4(u16 mask);
float fn_1_DD18(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M701_PANINFO *info);
s32 fn_1_DE6C(float dist);
s16 fn_1_DF60(HuVecF *screen, M701_PANINFO *info);
s32 fn_1_E050(s32 seNo);
void fn_1_E078(s32 seNo);
void fn_1_E0A0(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_E0CC(void);
void fn_1_E0D0(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_E130(s32 layout);
s32 fn_1_E558(u16 camMask, HuVecF *pos);
s16 fn_1_E6DC(u16 mask, HuVecF *pos);
void fn_1_E974(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_ED54(u16 mask, s32 seId, HuVecF *pos);
void fn_1_F014(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_F2DC(u16 mask, s32 seId, HuVecF *pos);
void fn_1_F6D4(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_FAD4(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_FDA4(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_10064(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_10204(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_1039C(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_107E8(s32 seNo, s16 pitch);
M701_TREE *fn_1_10820(void);
M701_TREE *fn_1_108A0(M701_TREE *tree, s16 del);
void fn_1_10924(void);
ANIMDATA *fn_1_109C0(u32 dataNum);
M701_TREE *fn_1_10A80(void);
void fn_1_10B00(void);
void fn_1_10B9C(u32 *dataNum, s32 num);
ANIMDATA *fn_1_10C8C(u32 dataNum);
void fn_1_10D68(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M701_TREE *fn_1_10EB0(M701_TREE *tree, s16 del);
M701_TREEPAIR *fn_1_10F2C(M701_TREE *tree, u32 *key);
void fn_1_11054(M701_TREENODE **result, M701_TREE *tree, u32 *key);
void fn_1_11160(M701_TREE *tree, M701_TREENODE *node);
void *fn_1_115C0(M701_TREE *tree);
void *fn_1_115C8(M701_TREE *tree);
M701_TREE *fn_1_115CC(M701_TREE *tree, u8 *comp, u8 *alloc);
M701_TREENODE *fn_1_1160C(M701_TREE *tree, M701_TREENODE *parent, u8 left, u8 leftmost, M701_TREEPAIR *pair);
void fn_1_11774(M701_TREENODE *x, M701_TREENODE *root);
void fn_1_11BB4(M701_TREENODE *x, M701_TREENODE **root);
void fn_1_11C7C(M701_TREENODE *x, M701_TREENODE **root);
M701_TREE *fn_1_11D44(M701_TREE *tree, s16 del);
void fn_1_11DA0(void *alloc);
void fn_1_11DA4(M701_TREE *tree);
void fn_1_11DA8(void *alloc, M701_TREENODE *node, s32 num);
void fn_1_11DD0(void *alloc, void *pair);
void *fn_1_11DD4(s32 size);
void fn_1_11E58(void);
asm s32 fn_1_11F24(register void *ptmf);
asm s32 fn_1_11F54(register void *a, register void *b);
asm void fn_1_11F90(void);
asm void fn_1_11FC4(void);
asm void fn_1_11FF8(void);
asm void fn_1_12020(void);
asm void *fn_1_12048(register s32 offset, register void *src, register void *dst);
void *fn_1_1206C(u32 size);
void *fn_1_120EC(u32 size);
void fn_1_1216C(void *ptr);
void fn_1_121D0(void *ptr);
void *fn_1_12234(M701_MEMMAN *man, M701_MEMBLOCK *block, s32 size);
M701_MEMMAN *fn_1_122C8(void *buf, s32 size);
void fn_1_12318(M701_MEMMAN *man, void *ptr);
void fn_1_123FC(M701_MEMMAN *man, M701_MEMBLOCK *block);
void fn_1_12440(M701_MEMMAN *man, void *start, s32 size);
void *fn_1_124B8(M701_MEMMAN *man, u32 size);
M701_MEMBLOCK *fn_1_12520(M701_MEMMAN *man, u32 size);
M701_COMPAD *fn_1_12578(M701_COMPAD *pad, u16 camBit, float dir);
M701_COMPAD *fn_1_1260C(M701_COMPAD *pad, s16 del);
void fn_1_12658(M701_COMPAD *pad, float dir);
void fn_1_126C0(M701_COMPAD *pad, u32 btn);
void fn_1_126D0(M701_COMPAD *pad, u32 btn);
void fn_1_126E0(M701_COMPAD *pad);
void fn_1_126F0(M701_COMPAD *pad);
void fn_1_12700(M701_COMPAD *pad);
void fn_1_12710(M701_COMPAD *pad, HuVecF *dir, float rate);
void fn_1_12940(M701_COMPAD *pad, MGPLAYER *player);
void fn_1_12ADC(M701_COMPAD *pad);
void fn_1_12B28(M701_WRAPANGLE *a, float x);
float fn_1_12B64(M701_WRAPANGLE *a, float x);
void fn_1_12BA0(M701_WRAPANGLE *a, float x, double rate);
float fn_1_12C14(M701_WRAPANGLE *a, float x);
float fn_1_12CB0(M701_WRAPANGLE *a);
M701_WRAPANGLE *fn_1_12CB8(M701_WRAPANGLE *a, float lo, float hi, float x);
float fn_1_12E1C(M701_WRAPANGLE *a, float from, float to);
void fn_1_13034(M701_CAMERA *cam, float pitch, float yaw);
void fn_1_130F8(M701_CAMERA *cam, float pitch);
void fn_1_13350(M701_CAMERA *cam, float roll);
void fn_1_133BC(M701_CAMERA *cam);
void fn_1_13418(M701_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_134C0(M701_CAMERA *cam, Mtx out);
void fn_1_13514(M701_CAMERA *cam, HuVecF *ofs);
void fn_1_1357C(M701_CAMERA *cam, HuVecF *ofs);
void fn_1_135D0(M701_CAMERA *cam);
void fn_1_13664(M701_CAMERA *cam, HuVecF *pos);
void fn_1_136D0(M701_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_13788(M701_CAMERA *cam, u16 bit);
void fn_1_137C8(M701_CAMERA *cam, u16 bit);
void fn_1_13808(M701_CAMERA *cam);
float fn_1_13840(M701_CAMERA *cam, M701_FITVIEW *view, M701_VECTOR *targets);
M701_CAMFIT *fn_1_1390C(M701_CAMFIT *fit, s16 del);
M701_VECTOR *fn_1_139D8(M701_VECTOR *vec, s16 del);
M701_VECTOR *fn_1_13A6C(M701_VECTOR *vec, s16 del);
float fn_1_13AF8(M701_CAMERA *cam, M701_FITVIEW *view, M701_FITTARGET *target);
M701_VECTOR *fn_1_13C34(M701_VECTOR *vec, s16 del);
M701_VECTOR *fn_1_13CC8(M701_VECTOR *vec, s16 del);
void fn_1_13D54(M701_CAMFIT *fit, M701_CAMERA *cam, M701_FITVIEW *view, M701_VECTOR *targets);
s32 fn_1_13DE4(M701_CAMFIT *fit, M701_CAMERA *cam, M701_VECTOR *targets);
void fn_1_13FAC(M701_CAMFIT *fit, M701_FITVIEW *view);
void fn_1_1414C(M701_CAMFIT *fit);
void fn_1_14424(M701_CAMFIT *fit);
void fn_1_144F8(M701_CAMFIT *fit, M701_FITVIEW *view);
void fn_1_14808(M701_CAMFIT *fit, M701_CAMERA *cam);
void fn_1_148D0(M701_FITVIEW *view);
void fn_1_14964(M701_FITVIEW *view, u16 bit);
void fn_1_149DC(M701_FITVIEW *view, u16 bit);
M701_VECTOR *fn_1_14A34(M701_VECTOR *vec, s16 del);
M701_VECTOR *fn_1_14A94(M701_VECTOR *vec, s16 del);
void fn_1_14AEC(M701_VECTOR *vec, s32 num, void *value);
void fn_1_14BE4(M701_VECTOR *vec, u32 num);
void fn_1_14D18(M701_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void fn_1_1530C(M701_VECTOR *vec, u32 num);
void fn_1_15530(M701_VECTOR *vec);
void *fn_1_1558C(M701_VECTOR *vec, s16 del);
void fn_1_15630(M701_CAMERA *cam, M701_CAMQUAT *src);
void fn_1_156D0(M701_CAMERA *cam, M701_CAMQUAT *dst);
void fn_1_15734(M701_CAMERA *cam, M701_CAMQUAT *a, M701_CAMQUAT *b, float t);
void fn_1_15844(M701_CAMERA *cam, M701_CAMERA *a, M701_CAMERA *b, float t);
M701_CAMMOTION *fn_1_159B4(M701_CAMMOTION *cam, u32 dataNum, u16 camBit);
M701_CAMMOTION *fn_1_15A4C(M701_CAMMOTION *cam, s16 del);
void fn_1_15ADC(M701_CAMMOTION *cam, u16 camBit);
void fn_1_15B68(M701_CAMMOTION *cam, u16 camBit);
void fn_1_15BC4(M701_CAMMOTION *cam);
u8 fn_1_15C18(M701_CAMMOTION *cam);
float fn_1_15C4C(M701_CAMMOTION *cam);
void fn_1_15CC4(M701_CAMMOTION *cam);
void fn_1_15D24(M701_LISTENER *listener);
M701_CAMMOTION *fn_1_15D2C(M701_LISTENER *listener, s16 del);
M701_MODEL *fn_1_15D34(M701_MODEL *model, s16 del);
void fn_1_15D8C(void);
void fn_1_15D90(void);
M701_DEBUGCAM *fn_1_15D94(M701_DEBUGCAM *dbg);
void fn_1_15DF8(M701_DEBUGCAM *dbg, s32 a, s32 b);
M701_CAMERA *fn_1_15DFC(M701_CAMERA *dst, M701_CAMERA *src);
M701_BROADCASTER *fn_1_15E5C(M701_BROADCASTER *bc);
M701_EVQUEUE *fn_1_15F14(M701_EVQUEUE *queue, s16 del);
M701_EVQUEUE *fn_1_15F7C(M701_EVQUEUE *queue, s16 del);
M701_VECTOR *fn_1_15FDC(M701_VECTOR *vec, s16 del);
M701_TREE *fn_1_16034(M701_TREE *map, s16 del);
M701_BROADCASTER *fn_1_160B8(M701_BROADCASTER *bc, s16 del);
void fn_1_16184(M701_TREE *map, s32 ch, void *value);
M701_CHPAIR *fn_1_16330(M701_CHPAIR *pair, s16 del);
M701_CHPAIR *fn_1_163C4(M701_CHPAIR *pair, s16 del);
void fn_1_16458(M701_TREE *map, void *value);
void *fn_1_164E8(void *owner);
void *fn_1_165BC(void *owner, s16 del);
void fn_1_166C0(void);
void fn_1_16790(M701_BROADCASTER *bc, M701_EVMSG *msg);
u8 fn_1_16958(M701_EVRECV *recv, M701_EVMSG *msg);
void fn_1_16998(M701_EVMSG *msg, float delay);
M701_EVRECV *fn_1_16C14(M701_EVRECV *recv);
M701_EVRECV *fn_1_16C30(M701_EVRECV *recv, s16 del);
void fn_1_16D1C(M701_EVRECV *recv, s32 ch);
void fn_1_16D70(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_17034(s32 ch, s32 p1, float delay);
M701_TREE *fn_1_172EC(M701_TREE *map, s16 del);
M701_SET *fn_1_17368(M701_SET *set, s16 del);
u8 fn_1_173E4(M701_SET *set, void **value);
void fn_1_17480(M701_CHNODE **result, M701_TREE *map, s32 *ch);
void fn_1_1758C(M701_TREENODE **it);
void fn_1_17644(M701_TREE *map, M701_CHNODE *node);
void *fn_1_17E0C(void *tree);
void *fn_1_17E14(void *tree);
void *fn_1_17E18(void *tree);
void *fn_1_17E20(void *tree);
void fn_1_17E24(M701_INSRESULT *result, M701_TREE *map, void *pair);
void *fn_1_17F78(M701_TREE *map, u8 *comp, u8 *alloc);
void fn_1_17FB8(M701_SET *set, M701_TREENODE *node);
void fn_1_18418(M701_INSRESULT *result, M701_SET *set, void **value);
M701_SET *fn_1_18554(M701_SET *dst, M701_SET *src);
void *fn_1_18658(M701_SET *set, u8 *comp, u8 *alloc);
void fn_1_18698(M701_TREENODE **result, M701_SET *set, void **value);
M701_CHNODE *fn_1_18780(M701_TREE *map, M701_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M701_TREENODE *fn_1_188C0(M701_SET *set, M701_TREENODE *parent, u8 left, u8 leftmost, void **value);
M701_TREENODE *fn_1_18A0C(M701_SET *set, M701_TREENODE *src);
void fn_1_190FC(u32 *parentColor, u8 red);
void fn_1_19128(M701_TREENODE *node, u8 red);
u8 fn_1_19154(M701_TREENODE *node);
void fn_1_19184(u32 *parentColor, M701_TREENODE *parent);
void fn_1_19198(M701_SET *set, M701_TREENODE **it);
void fn_1_192D4(M701_TREENODE *z, M701_TREENODE *root);
void *fn_1_1A0B4(void *pair, s32 ch, M701_SET *set);
M701_SET *fn_1_1A10C(M701_SET *set, s16 del);
void *fn_1_1A190(void *owner, s16 del);
M701_EVRECV *fn_1_1A1EC(M701_EVRECV *recv, s16 del);
float fn_1_1A244(float frames);
void fn_1_1A25C(void *alloc);
void fn_1_1A260(void *alloc);
void fn_1_1A264(void *alloc);
void fn_1_1A268(void *alloc);
void fn_1_1A26C(void *alloc);
void fn_1_1A270(void *alloc, void *ptr);
void fn_1_1A298(void *alloc);
void fn_1_1A29C(void *alloc, void *ptr);
void fn_1_1A2C4(void *alloc, void *pair);
void fn_1_1A2F0(void *alloc, M701_CHPAIR *dst, M701_CHPAIR *src);
void *fn_1_1A344(M701_CHPAIR *dst, M701_CHPAIR *src);
M701_SET *fn_1_1A390(M701_SET *dst, M701_SET *src);
void fn_1_1A3CC(void *alloc, u32 *ptr, u32 *value);
void *fn_1_1A400(void *alloc, u32 num);
void *fn_1_1A464(M701_VECTOR *vec, s16 del);
void fn_1_1A4F0(M701_VECTOR *vec);
void fn_1_1A54C(M701_VECTOR *vec, M701_EVENT *first, M701_EVENT *last, u8 *alloc);
void fn_1_1A6CC(M701_VECTOR *vec, M701_EVENT *pos, s32 num, M701_EVENT *value);
void fn_1_1ADD0(M701_EVQUEUE *queue);
void fn_1_1AE54(M701_EVQUEUE *queue, M701_EVENT *event);
M701_EVQUEUE *fn_1_1AEE8(M701_EVQUEUE *queue, u8 *comp, M701_VECTOR *src);
void fn_1_1AFCC(M701_EVENT *first, M701_EVENT *last, u8 *comp);
void fn_1_1B0F4(M701_EVENT *first, M701_EVENT *last, u8 *comp);
void fn_1_1B218(M701_EVENT *first, M701_EVENT *last, u8 *comp);
void fn_1_1B3A0(M701_EVENT *first, s32 len, s32 hole, M701_EVENT *value, u8 *comp);
void *fn_1_1B48C(void *a, void *b);
void fn_1_1B494(char *msg);
M701_LISTENER *fn_1_1B4D0(M701_LISTENER *obj, s32 eventId);
M701_LISTENER *fn_1_1B554(M701_LISTENER *obj, s16 del);
M701_LISTENER *fn_1_1B5AC(M701_LISTENER *obj, s16 del);
M701_GOBJMAN *fn_1_1B618(M701_GOBJMAN *man);
M701_TREE *fn_1_1B6A4(M701_TREE *map, s16 del);
M701_GOBJMAN *fn_1_1B728(M701_GOBJMAN *man, s16 del);
void fn_1_1B954(M701_GOBJMAN *man, M701_LISTENER *obj);
void fn_1_1BA3C(M701_LINKNODE *node);
void fn_1_1BA70(M701_GOBJMAN *man, M701_TREEPAIR *pair);
void fn_1_1BBDC(void);
void fn_1_1BD8C(s32 id, void (*func)(void));
void fn_1_1BE94(s32 id, void (*func)(void));
M701_LINKNODE *fn_1_1BF9C(s32 id);
s32 fn_1_1C028(s32 id);
void fn_1_1C11C(s32 id, M701_VECTOR *out);
M701_TREE *fn_1_1C24C(M701_TREE *map, s16 del);
M701_TREE *fn_1_1C2C8(M701_TREE *map, s16 del);
M701_TREE *fn_1_1C34C(M701_TREE *map, s16 del);
void fn_1_1C3C8(M701_TREENODE **result, M701_TREE *map, s32 *key);
M701_TREEPAIR *fn_1_1C4D4(M701_TREE *map, s32 *key);
u8 fn_1_1C5FC(M701_TREE *map, s32 *key);
void fn_1_1C740(M701_TREENODE **result, M701_TREE *map, s32 *key);
void fn_1_1C84C(M701_TREE *map, M701_TREENODE *node);
void *fn_1_1CCAC(void *tree);
void *fn_1_1CCB4(void *tree);
void fn_1_1CCB8(M701_INSRESULT *result, M701_TREE *map, M701_TREEPAIR *pair);
void fn_1_1CE0C(M701_TREE *map, u8 *comp, u8 *alloc);
void fn_1_1CE4C(M701_TREE *map, M701_TREENODE *node);
void *fn_1_1D2AC(void *tree);
void *fn_1_1D2B4(void *tree);
void fn_1_1D2B8(M701_INSRESULT *result, M701_TREE *map, M701_TREEPAIR *pair);
void fn_1_1D40C(M701_TREE *map, u8 *comp, u8 *alloc);
M701_TREENODE *fn_1_1D44C(M701_TREE *map, M701_TREENODE *parent, u8 left, u8 leftmost, M701_TREEPAIR *pair);
M701_TREENODE *fn_1_1D5B4(M701_TREE *map, M701_TREENODE *parent, u8 left, u8 leftmost, M701_TREEPAIR *pair);
void fn_1_1D71C(M701_TREE *map, M701_TREENODE **it);
void *fn_1_1D858(void *obj, s16 del);
void fn_1_1D8B4(M701_LINKNODE *list, void (*func)(M701_LINKNODE *));
M701_LINKNODE *fn_1_1D9A4(M701_LINKNODE *node, s16 del);
void fn_1_1D9FC(void *alloc);
void fn_1_1DA00(void *alloc);
void fn_1_1DA04(void *alloc);
void fn_1_1DA08(void *alloc);
void fn_1_1DA0C(void *alloc, void *ptr);
void fn_1_1DA34(void *alloc);
void fn_1_1DA38(void *alloc, void *ptr);
void fn_1_1DA60(void *alloc);
M701_HOOKOBJ *fn_1_1DA64(M701_HOOKOBJ *obj);
M701_HOOKOBJ *fn_1_1DAB8(M701_HOOKOBJ *obj, s16 del);
void fn_1_1DB2C(HU3D_MODEL *model, Mtx *mtx);
void fn_1_1DB70(M701_LINKNODE *node);
M701_LINKNODE *fn_1_1DB7C(M701_LINKNODE *node, s16 del);
void fn_1_1DBE0(M701_LINKNODE *node);
void fn_1_1DC04(M701_LINKNODE *node, M701_LINKNODE *head);
void fn_1_1DC34(M701_LINKNODE *node, M701_LINKNODE *head);
void fn_1_1DC64(M701_LINKNODE *src, M701_LINKNODE *dst);
void fn_1_1DCEC(M701_LINKNODE *list, u8 (*comp)(M701_LINKNODE *, M701_LINKNODE *));
M701_LINKNODE *fn_1_1DDA4(u8 (*comp)(M701_LINKNODE *, M701_LINKNODE *), M701_LINKNODE *list);
M701_LINKNODE *fn_1_1E44C(M701_LINKNODE **list);
M701_LINKNODE *fn_1_1E4A0(u8 (*comp)(M701_LINKNODE *, M701_LINKNODE *), M701_LINKNODE *a, M701_LINKNODE *b);
M701_MGCORE *fn_1_1E54C(M701_MGCORE *core);
M701_MGCORE *fn_1_1E5D0(M701_MGCORE *core, s16 del);
void fn_1_1E6D8(M701_MGCORE *core, s32 objMax, s32 prio);
void fn_1_1E75C(M701_MGCORE *core);
void fn_1_1E7C4(void);
void fn_1_1E7D8(OMOBJ *obj);
u8 fn_1_1E87C(M701_MGCORE *core);
void fn_1_1E8E8(OMOBJ *obj);
void fn_1_1E9E4(s32 player);
BOOL fn_1_1EA58(s32 player);
void fn_1_1EACC(void);
void fn_1_1EB2C(void);
BOOL fn_1_1EB8C(void);
void fn_1_1EC08(void);
void fn_1_1EDE8(s32 mes);
void fn_1_1EE68(void);
void fn_1_1EE94(void);
void fn_1_1EEC0(void);
void fn_1_1EEE4(void);
void fn_1_1EEE8(M701_THREAD *thread);
void fn_1_1EF48(M701_THREAD *thread);
void *fn_1_1EFA8(void *obj, s16 del);
void fn_1_1F004(void);
void fn_1_1F084(M701_MGCORE *core);
void fn_1_1F088(M701_MODEL *model);
M701_MODEL *fn_1_1F104(M701_MODEL *model, void *data);
M701_MODEL *fn_1_1F1A0(M701_MODEL *model, u32 dataNum);
void fn_1_1F1E4(M701_MODEL *model, u32 dataNum);
M701_MODEL *fn_1_1F284(M701_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_1F320(s32 type);
M701_MODEL *fn_1_1F38C(M701_MODEL *model, s32 charNo, s32 type);
M701_MODEL *fn_1_1F4A0(M701_MODEL *model, M701_MODEL *src);
M701_MODEL *fn_1_1F550(M701_MODEL *model, M701_MODEL *src);
void fn_1_1F604(M701_MODEL *model, s16 id);
void fn_1_1F64C(M701_MODEL *model, u32 attr);
void fn_1_1F684(M701_MODEL *model, u32 attr);
u32 fn_1_1F6BC(M701_MODEL *model);
void fn_1_1F6F0(M701_MODEL *model, M701_XFORMOBJ *obj);
void fn_1_1F76C(M701_MODEL *model, HuVecF *pos);
void fn_1_1F7B4(M701_MODEL *model, HuVecF *pos);
void fn_1_1F7FC(M701_MODEL *model, HuVecF *rot);
void fn_1_1F844(M701_MODEL *model, HuVecF *rot);
void fn_1_1F88C(M701_MODEL *model, float rotY);
float fn_1_1F8DC(M701_MODEL *model);
void fn_1_1F918(M701_MODEL *model, HuVecF *scale);
void fn_1_1F960(M701_MODEL *model, float scale);
void fn_1_1F9A8(M701_MODEL *model, float tpLvl);
void fn_1_1F9E0(M701_MODEL *model, s16 layer);
void fn_1_1FA18(M701_MODEL *model, u16 camBit);
u8 fn_1_1FA50(M701_MODEL *model, u16 camBit);
s16 fn_1_1FA9C(M701_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
void fn_1_1FB04(M701_MODEL *model, u8 dynamic);
void fn_1_1FB48(M701_MODEL *model, HuVecF *amb);
void fn_1_1FB8C(M701_MODEL *model, void *hookData);
MtxPtr fn_1_1FBAC(M701_MODEL *model);
void fn_1_1FBCC(M701_MODEL *model, Mtx mtx);
void fn_1_1FC34(M701_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_1FC78(M701_MODEL *model, char *objName);
void fn_1_1FCC4(M701_MODEL *model, M701_VECTOR *out);
void fn_1_1FD70(M701_MODEL *model, M701_VECTOR *out, char *exclude);
M701_VECTOR *fn_1_1FE08(M701_VECTOR *vec, s16 del);
M701_VECTOR *fn_1_1FE9C(M701_VECTOR *vec, s16 del);
void fn_1_1FF28(M701_MODEL *model, M701_VECTOR *out, M701_VECTOR *exclude);
void fn_1_200A4(M701_MODEL *model);
void fn_1_200D4(M701_MODEL *model, char *objName);
void fn_1_20138(M701_MODEL *model, char *objName);
void fn_1_2019C(M701_MODEL *model);
void fn_1_201CC(M701_MODEL *model);
void fn_1_201FC(M701_MODEL *model, char *objName);
void fn_1_20234(M701_MODEL *model);
void fn_1_20264(M701_MODEL *model, char *objName);
void fn_1_202C8(M701_MODEL *model, char *objName);
void fn_1_20328(M701_MODEL *model, char *objName);
void fn_1_20388(M701_MODEL *model, char *objName);
void fn_1_2041C(M701_MODEL *model, char *objName);
void fn_1_204B0(M701_MODEL *model, char *objName, HuVecF *pos);
void fn_1_20500(M701_MODEL *model, float time);
void fn_1_20538(M701_MODEL *model, float time);
void fn_1_20570(M701_MODEL *model, float time);
void fn_1_205A8(M701_MODEL *model, float start, float end);
float fn_1_20620(M701_MODEL *model);
float fn_1_206A4(M701_MODEL *model);
float fn_1_206D8(M701_MODEL *model);
float fn_1_2070C(M701_MODEL *model);
float fn_1_20740(M701_MODEL *model);
float fn_1_20774(M701_MODEL *model);
void fn_1_207A8(M701_MODEL *model, float speed, u8 perSecond);
void fn_1_208B0(M701_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_20950(M701_MODEL *model);
u8 fn_1_209B8(M701_MODEL *model);
u8 fn_1_20AE0(M701_MODEL *model);
void fn_1_20B24(M701_MODEL *model);
void fn_1_20B54(M701_MODEL *model);
void fn_1_20B84(M701_MODEL *model, char *objName, u32 attr);
void fn_1_20BC4(M701_MODEL *model, char *objName, s16 hookId);
void fn_1_20C04(M701_MODEL *model);
void fn_1_20C34(M701_MODEL *model, char *objName, s16 id);
void fn_1_20C88(void);
void fn_1_20C9C(void);
char **fn_1_20CB0(M701_VECTOR *vec, char **pos);
void fn_1_20D40(M701_MT *mt, u32 seed);
void fn_1_20DB4(M701_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_20F78(M701_MT *mt);
s32 fn_1_21104(M701_MT *mt);
float fn_1_2129C(M701_MT *mt);
float fn_1_21460(M701_MT *mt);
float fn_1_21624(M701_MT *mt);
double fn_1_217F8(M701_MT *mt);
float fn_1_21B70(M701_MT *mt);
void fn_1_21D40(u32 seed);
s32 fn_1_21D70(void);
s32 fn_1_21D98(s32 max);
float fn_1_21DF4(void);
float fn_1_21E1C(float max);
float fn_1_21E54(float min, float max);
void fn_1_21EA4(void);
void fn_1_23310(void);
s32 fn_1_23314(void);
M701_THREAD *fn_1_23338(M701_THREAD *th, u32 stackSize);
M701_THREAD *fn_1_233B4(M701_THREAD *th, s16 del);
u8 fn_1_23418(M701_THREAD *th);
s32 fn_1_23460(M701_THREAD *th, s32 value);
s32 fn_1_234E4(M701_THREAD *th, s32 value);
void *fn_1_23544(void *arg);
M701_OSTHREAD *fn_1_235A0(M701_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M701_OSTHREAD *fn_1_23628(M701_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_236A4(M701_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M701_OSTHREAD *fn_1_23768(M701_OSTHREAD *th, s16 del);
u32 fn_1_23880(M701_OSTHREAD *th);
BOOL fn_1_23920(u32 *stack, s32 mode);
void fn_1_23994(u32 *stack, u32 words);
M701_TIMER *fn_1_239E0(M701_TIMER *timer, s32 type);
M701_TIMER *fn_1_23A78(M701_TIMER *timer, s16 del);
void fn_1_23ACC(M701_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime);
s32 fn_1_23B14(M701_TIMER *timer);
void fn_1_23B44(M701_TIMER *timer, float x, float y);
void fn_1_23B84(M701_TIMER *timer, s32 x, s32 y);
void fn_1_23C34(M701_TIMER *timer, float *x, float *y);
void fn_1_23C74(M701_TIMER *timer, s32 offType);
void fn_1_23CF8(M701_TIMER *timer);
void fn_1_23D28(M701_TIMER *timer);
void fn_1_23D54(M701_TIMER *timer);
void fn_1_23D84(M701_TIMER *timer);
u8 fn_1_23DC0(M701_TIMER *timer);
void fn_1_23E00(M701_TIMER *timer, s32 recordTime);
void fn_1_23E4C(M701_TIMER *timer, u8 r, u8 g, u8 b);
M701_SCOREBOX *fn_1_22914(M701_SCOREBOX *box, s32 w, s32 h);
M701_SCOREBOX *fn_1_229D0(M701_SCOREBOX *box, s32 w, s32 unused, s32 charNo);
M701_SCOREBOX *fn_1_22A84(M701_SCOREBOX *box, s32 w, s32 unused, u8 *charTbl, s32 num);
void fn_1_22B68(M701_SCOREBOX *box);
M701_SCOREBOX *fn_1_22C00(M701_SCOREBOX *box, s16 del);
float fn_1_22C64(M701_SCOREBOX *box);
float fn_1_22C6C(M701_SCOREBOX *box);
float fn_1_22D38(M701_SCOREBOX *box);
s32 fn_1_22D90(M701_SCOREBOX *box);
void fn_1_22E00(M701_SCOREBOX *box, float x, float y);
void fn_1_23054(M701_SCOREBOX *box, s32 x0, s32 x1, s32 y0, s32 y1);
void fn_1_230BC(M701_SCOREBOX *box, s32 x);
void fn_1_230F8(M701_SCOREBOX *box, s32 x);
void fn_1_23138(M701_SCOREBOX *box, s32 y);
void fn_1_23178(M701_SCOREBOX *box, s32 y);
void fn_1_231B8(M701_SCOREBOX *box, s32 charNo);
void fn_1_231F8(M701_SCOREBOX *box, float tpLvl);
void fn_1_0(M701_CTRL *ctrl);
M701_PADCTRL *fn_1_70(M701_PADCTRL *ctrl, M701_GPLAYER *player);
void fn_1_10C(M701_PADCTRL *ctrl, M701_PADIN *in);
M701_COMCTRL *fn_1_394(M701_COMCTRL *ctrl, M701_GPLAYER *player, s32 slot, s32 level);
M701_LIST *fn_1_5F4(M701_LIST *list, s16 del);
M701_LIST *fn_1_68C(M701_LIST *list, s16 del);
void fn_1_71C(M701_COMCTRL *ctrl);
void fn_1_768(M701_COMCTRL *ctrl);
void fn_1_794(M701_COMCTRL *ctrl);
void fn_1_85C(M701_COMCTRL *ctrl);
void fn_1_860(M701_COMCTRL *ctrl);
void fn_1_864(M701_COMCTRL *ctrl);
void fn_1_868(M701_COMCTRL *ctrl);
void fn_1_8E8(M701_COMCTRL *ctrl);
void fn_1_D40(M701_COMCTRL *ctrl);
void fn_1_1158(M701_COMCTRL *ctrl);
void fn_1_182C(M701_COMCTRL *ctrl);
u8 fn_1_1E4C(M701_COMCTRL *ctrl);
void fn_1_2130(M701_EVRECV *recv, M701_EVMSG *msg);
void fn_1_2144(M701_COMCTRL *ctrl);
M701_COMCTRL *fn_1_21D4(M701_COMCTRL *ctrl, s16 del);
M701_CTRL *fn_1_22C8(M701_CTRL *ctrl, s16 del);
void fn_1_232C(M701_CTRL *ctrl);
M701_PADCTRL *fn_1_2330(M701_PADCTRL *ctrl, s16 del);
M701_LIST *fn_1_23A8(M701_LIST *list, s16 del);
void fn_1_2430(M701_LNODE **result, M701_LIST *list, M701_LNODE **first, M701_LNODE **last);
void fn_1_250C(M701_LIST *list);
void fn_1_2540(void);
double fn_1_2658(double sec);
float fn_1_266C(float sec);
s32 fn_1_2680(s32 sec);
void fn_1_2688(M701_EVRECV *recv, M701_EVMSG *msg);
M701_COMCTRL *fn_1_2690(M701_EVRECV *recv, s16 del);
M701_EFFECT *fn_1_2698(M701_EFFECT *effect, ANIMDATA *anim, HuVecF *pos, s16 max);
M701_EFFECT *fn_1_279C(M701_EFFECT *effect, s16 del);
void fn_1_2814(M701_SPARKLE *sparkle);
void fn_1_2818(M701_SPARKLE *sparkle);
M701_SPARKLE *fn_1_281C(M701_SPARKLE *sparkle, ANIMDATA *anim, HuVecF *pos, s16 max, s32 layer, s32 unk7C, float life, s32 color, s32 kind);
void fn_1_2AF4(M701_SPARKLE *sparkle, HU3D_PARTICLE_DATA *data, s16 model, s32 i, s32 color);
M701_SPARKLE *fn_1_2EA0(M701_SPARKLE *sparkle, s16 del);
void fn_1_2F2C(M701_SPARKLE *sparkle);
void fn_1_2FFC(HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx);
void fn_1_3058(M701_SPARKLE *sparkle, HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx);
void fn_1_3104(M701_SPARKLE *sparkle, HU3D_PARTICLE_DATA *data);
void fn_1_32AC(M701_SPARKLE *sparkle, HU3D_PARTICLE_DATA *data);
void fn_1_34EC(M701_EFFECT *effect);
void fn_1_34F0(M701_EFFECT *effect);
void fn_1_34F4(M701_EFFECT *effect);
void fn_1_34F8(void);
ANIMDATA *fn_1_3540(u32 dataNum);
M701_VECTOR *fn_1_358C(M701_VECTOR *cache);
M701_VECTOR *fn_1_3668(M701_VECTOR *vec, s16 del);
M701_VECTOR *fn_1_36FC(M701_VECTOR *vec, s16 del);
M701_VECTOR *fn_1_3788(M701_VECTOR *cache, s16 del);
void fn_1_383C(M701_VECTOR *cache, HuVecF *pos, s32 max, s32 layer, s32 unk7C, float life, s32 color, s32 kind);
M701_VECTOR *fn_1_38EC(M701_VECTOR *vec, s16 del);
void fn_1_3970(M701_VECTOR *vec, u32 *pos, s32 num, u32 *value);
void *fn_1_3D28(void *obj, s16 del);
ANIMDATA *fn_1_3D84(u32 dataNum);
M701_STAGE *fn_1_3DC8(M701_STAGE *stage);
M701_VECTOR *fn_1_3E40(M701_VECTOR *vec, s16 del);
M701_VECTOR *fn_1_3ED4(M701_VECTOR *vec, s16 del);
M701_VECTOR *fn_1_3F60(M701_VECTOR *vec, s16 del);
M701_VECTOR *fn_1_3FF4(M701_VECTOR *vec, s16 del);
M701_STAGE *fn_1_4080(M701_STAGE *stage, s16 del);
void fn_1_4168(M701_STAGE *stage);
void fn_1_41AC(M701_STAGE *stage);
void fn_1_45CC(M701_STAGE *stage);
void fn_1_4630(M701_STAGE *stage);
void fn_1_4674(M701_STAGE *stage);
void fn_1_47A0(M701_STAGE *stage);
void fn_1_480C(M701_STAGE *stage);
void fn_1_4904(void);
void *fn_1_494C(void *obj, s16 del);
ANIMDATA *fn_1_49A8(u32 dataNum);
M701_STAR *fn_1_49F4(M701_STAR *star, u32 dataNum, s32 no, u32 mask);
M701_VECTOR *fn_1_4F0C(M701_VECTOR *vec, s16 del);
M701_VECTOR *fn_1_4FA0(M701_VECTOR *vec, s16 del);
M701_STAR *fn_1_502C(M701_STAR *star, s16 del);
void fn_1_512C(M701_STAR *star);
void fn_1_5198(M701_STAR *star);
void fn_1_519C(M701_STAR *star);
void fn_1_529C(M701_STAR *star);
void fn_1_54C4(M701_STAR *star);
void fn_1_55D8(M701_STAR *star);
void fn_1_580C(M701_STAR *star);
void fn_1_5B68(M701_STAR *star, M701_EVMSG *msg);
u8 fn_1_63C0(M701_STAR *star);
void fn_1_6A50(M701_STAR *star);
float fn_1_6DDC(M701_STAR *star, HuVecF *from, HuVecF *to);
HuVecF fn_1_6E6C(M701_STAR *star, HuVecF pos);
M701_STAR *fn_1_6F64(M701_STAR *star, s32 no, s32 kind, u32 mask);
M701_STAR *fn_1_739C(M701_STAR *star, s16 del);
M701_MODEL **fn_1_74C0(M701_MODEL **slot, s16 del);
void fn_1_753C(void);
void fn_1_75D0(void);
void fn_1_75D8(void);
void fn_1_75E0(void);
M701_GAME *fn_1_75E8(M701_GAME *game);
M701_GAME *fn_1_76FC(M701_GAME *game, s16 del);
void fn_1_77E4(M701_GAME *game);
void fn_1_7894(M701_GAME *game);
void fn_1_78D0(M701_GAME *game);
u8 fn_1_7B7C(M701_GAME *game);
void fn_1_7C50(M701_GAME *game);
void fn_1_7C54(M701_GAME *game);
M701_SCENE **fn_1_7C58(M701_SCENE **slot, s16 del);
void fn_1_7CE4(void);
void fn_1_7D60(void);
void fn_1_7D68(void);
void fn_1_7D70(void);
void fn_1_7D78(void);
M701_WORLD *fn_1_7D80(M701_WORLD *world);
M701_VECTOR *fn_1_7EC4(M701_VECTOR *vec, s16 del);
M701_VECTOR *fn_1_7F58(M701_VECTOR *vec, s16 del);
M701_WORLD *fn_1_7FE4(M701_WORLD *world, s16 del);
void fn_1_8110(M701_WORLD *world);
void fn_1_8168(M701_WORLD *world);
M701_VECTOR *fn_1_82BC(M701_VECTOR *vec, s16 del);
M701_VECTOR *fn_1_8350(M701_VECTOR *vec, s16 del);
void fn_1_83DC(M701_WORLD *world);
void fn_1_8558(M701_WORLD *world);
void fn_1_8644(M701_WORLD *world);
s32 fn_1_8914(M701_WORLD *world, s32 slot);
void fn_1_8958(M701_WORLD *world);
void fn_1_895C(M701_WORLD *world);
void fn_1_8960(M701_WORLD *world);
void fn_1_8A70(M701_WORLD *world);
void fn_1_8A90(M701_WORLD *world, M701_EVMSG *msg);
s32 *fn_1_8AEC(M701_VECTOR *vec, u32 i);
void fn_1_8B64(void);
void *fn_1_8BAC(void *obj, s16 del);
void fn_1_8C08(void);
void fn_1_8C10(void);
M701_MODELOBJ *fn_1_8C18(M701_MODELOBJ *obj, M701_MODEL *src);
M701_MODELOBJ *fn_1_8C90(M701_MODELOBJ *obj, s16 del);
void fn_1_8CF4(M701_MODELOBJ *obj);
void fn_1_8D2C(M701_MODELOBJ *obj);
void fn_1_8D30(M701_MODELOBJ *obj);
void fn_1_8D34(void);
void fn_1_8DD4(void);
M701_MODEL *fn_1_8E54(M701_MODEL *model);
M701_MODEL *fn_1_8EB4(M701_MODEL *model, s16 del);
M701_MODEL *fn_1_8F14(M701_MODEL *model, s16 del);
void *fn_1_8F94(void *obj, s16 del);
void fn_1_8FF0(void);
M701_INSTR *fn_1_9038(M701_INSTR *instr, u32 dataNum);
void fn_1_91DC(M701_INSTR *instr, s32 player, s32 kind, s32 sel);
void fn_1_92CC(M701_INSTR *instr, s32 player);
void fn_1_92DC(M701_INSTR *instr);
void fn_1_9324(M701_INSTR *instr);
void fn_1_9358(M701_INSTR *instr, M701_EVMSG *msg);
M701_BAR *fn_1_9410(M701_BAR *bar, s32 no, u32 dataNum);
M701_BAR *fn_1_9718(M701_BAR *bar, s16 del);
void fn_1_9830(M701_BAR *bar);
void fn_1_9834(M701_BAR *bar);
void fn_1_99C8(M701_BAR *bar);
void fn_1_9C44(M701_BAR *bar, Mtx *view);
M701_DRUM *fn_1_9F54(M701_DRUM *drum, s32 no, u32 dataNum);
M701_DRUM *fn_1_A1D4(M701_DRUM *drum, s16 del);
void fn_1_A2EC(M701_DRUM *drum);
void fn_1_A4B0(M701_DRUM *drum, Mtx *view);
M701_PIANO *fn_1_A744(M701_PIANO *piano, u32 dataNum);
M701_PIANO *fn_1_AA74(M701_PIANO *piano, s16 del);
void fn_1_AB8C(M701_PIANO *piano);
void fn_1_AE88(M701_PIANO *piano);
void fn_1_AFF0(M701_PIANO *piano, Mtx *view);
M701_INSTR *fn_1_B348(M701_INSTR *instr, s16 del);
void fn_1_B3C8(M701_INSTR *instr);
M701_INSTR *fn_1_B3CC(M701_INSTR *instr, s16 del);
void fn_1_B4B0(M701_INSTR *instr);
void fn_1_B4B4(void);
void fn_1_B4FC(void);
void fn_1_B504(void);
void fn_1_B50C(void);
void fn_1_B514(void);
void fn_1_B51C(void);
void fn_1_B524(void);
void fn_1_B52C(void);
void fn_1_B534(void);
void fn_1_B53C(void);
void fn_1_B544(void);
void fn_1_B54C(void);
void fn_1_B554(void);
void fn_1_B55C(void);
M701_GPLAYER *fn_1_B564(M701_GPLAYER *player, s32 playerNo);
M701_GPLAYER *fn_1_B964(M701_GPLAYER *player, s16 del);
void **fn_1_BA70(M701_GPLAYER *player, s32 playerNo);
BOOL fn_1_BB3C(MGACTOR *actor, MGACTOR *other);
void fn_1_BBB0(M701_GPLAYER *player);
void fn_1_BC10(M701_GPLAYER *player);
void fn_1_BC14(M701_GPLAYER *player);
void fn_1_BC18(M701_GPLAYER *player);
void fn_1_BC1C(M701_GPLAYER *player);
void fn_1_BC20(M701_GPLAYER *player);
void fn_1_BC24(M701_GPLAYER *player);
void fn_1_BC8C(M701_GPLAYER *player, M701_EVMSG *msg);
void fn_1_BDCC(M701_GPLAYER *player);
void fn_1_C180(M701_GPLAYER *player, s32 no, u8 mode, u8 once, float shift);
void fn_1_C26C(M701_GPLAYER *player, u32 dataNum);
M701_VECTOR *fn_1_C2E0(M701_VECTOR *vec, s16 del);
M701_VECTOR *fn_1_C374(M701_VECTOR *vec, s16 del);
M701_VECTOR *fn_1_C400(M701_VECTOR *vec, s16 del);
s16 *fn_1_C484(M701_VECTOR *vec, u32 i);
void fn_1_C4FC(M701_VECTOR *vec, s16 *pos, u32 num, s16 *value);
void fn_1_C8AC(void);
void ***fn_1_C958(void ***slot, s16 del);
void fn_1_C9D4(void);
void fn_1_C9DC(void);
M701_CAMOBJ *fn_1_C9E4(M701_CAMOBJ *obj);
M701_CAMOBJ *fn_1_CB14(M701_CAMOBJ *obj, s16 del);
void fn_1_CB94(M701_CAMOBJ *obj);
void fn_1_CBD8(M701_CAMOBJ *obj);
void fn_1_CBDC(M701_CAMOBJ *obj);
void fn_1_CC20(M701_CAMOBJ *obj);
void fn_1_CCF4(M701_CAMOBJ *obj);
void fn_1_CCF8(M701_CAMOBJ *obj);
void fn_1_CD6C(M701_CAMOBJ *obj, M701_EVMSG *msg);
void fn_1_CEEC(M701_CAMOBJ *obj);
void fn_1_CEF0(M701_CAMOBJ *obj);
void fn_1_CF24(void);
void fn_1_CF6C(void);
void fn_1_CF74(void);
ANIMDATA *fn_1_CF7C(u32 dataNum);
M701_TIMEROBJ *fn_1_CFC0(M701_TIMEROBJ *obj);
M701_TIMEROBJ *fn_1_D044(M701_TIMEROBJ *obj, s16 del);
void fn_1_D0D0(M701_TIMEROBJ *obj);
void fn_1_D0D4(M701_TIMEROBJ *obj);
u8 fn_1_D128(M701_TIMEROBJ *obj);
void fn_1_D184(M701_TIMEROBJ *obj, M701_EVMSG *msg);
M701_SCORE *fn_1_D224(M701_SCORE *score);
M701_SCOREENT *fn_1_D6C4(M701_SCOREENT *ent, s16 del);
M701_SCOREENT *fn_1_D748(M701_SCOREENT *ent);
M701_SCORE *fn_1_D754(M701_SCORE *score, s16 del);
void fn_1_D824(M701_SCORE *score, s32 playerNo, s32 charNo);
void fn_1_D990(M701_SCORE *score);
void fn_1_D9B8(M701_SCORE *score, M701_EVMSG *msg);
void fn_1_DA44(M701_SCORE *score, s32 playerNo, s32 no);
void fn_1_DAD0(M701_SCORE *score);
void *fn_1_DAD4(void *obj, s16 del);
void *fn_1_DB30(void *obj, s16 del);
void fn_1_DB8C(void);
M701_SCOREBOX **fn_1_DBD4(M701_SCOREBOX **slot, s16 del);
#endif
