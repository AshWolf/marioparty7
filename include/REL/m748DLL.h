#ifndef M748DLL_H
#define M748DLL_H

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
#include "game/mg/score.h"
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
typedef struct M748_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M748_PANINFO;

typedef struct M748_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M748_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M748_FILE_s {
    u8 data[0x50];
} M748_FILE;
extern M748_FILE __files[];
#define M748_STDERR (&__files[2])
int fprintf(M748_FILE *file, const char *fmt, ...);
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, s32 wrapS, s32 wrapT, s32 filter);

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M748_TREENODE_s {
    struct M748_TREENODE_s *left; /* 0x00 */
    struct M748_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M748_TREENODE;

typedef struct M748_TREE_s {
    u32 size; /* 0x00 */
    M748_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M748_TREENODE *leftmost; /* 0x0C */
} M748_TREE;

typedef struct M748_TREEPAIR_s {
    u32 key;
    void *value;
} M748_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M748_MEMBLOCK_s {
    struct M748_MEMBLOCK_s *next; /* 0x00 */
    struct M748_MEMBLOCK_s *prev; /* 0x04 */
    struct M748_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x10];
} M748_MEMBLOCK;

typedef struct M748_MEMMAN_s {
    M748_MEMBLOCK *freeList; /* 0x00 */
    M748_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M748_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M748_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M748_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M748_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M748_VECTOR;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M748_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M748_FITVIEW;

typedef struct M748_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M748_FITTARGET;

typedef struct M748_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M748_VECTOR pts; /* 0x34: HuVecF */
    M748_VECTOR rad; /* 0x40: float */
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
} M748_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M748_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M748_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M748_SET_s {
    u32 size; /* 0x00 */
    M748_TREENODE *root; /* 0x04: the header node's left */
    M748_TREENODE *leftmost; /* 0x08 */
} M748_SET;

typedef struct M748_CHNODE_s {
    struct M748_CHNODE_s *left; /* 0x00 */
    struct M748_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    s32 ch; /* 0x0C */
    M748_SET set; /* 0x10 */
} M748_CHNODE;

typedef struct M748_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M748_EVMSG;

typedef struct M748_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M748_EVENT;

typedef struct M748_EVQUEUE_s {
    M748_VECTOR events; /* 0x00: M748_EVENT */
    u8 comp; /* 0x0C */
} M748_EVQUEUE;

typedef struct M748_BROADCASTER_s {
    M748_TREE channels; /* 0x00 */
    M748_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M748_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M748_EVRECV_s {
    void **vtbl;
} M748_EVRECV;

typedef struct M748_EVFUNC_s {
    u8 (*func)(M748_EVRECV *recv, M748_EVMSG *msg);
    M748_EVMSG *msg;
} M748_EVFUNC;

typedef struct M748_INSRESULT_s {
    void *node;
    u8 inserted;
} M748_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M748_CHPAIR_s {
    s32 ch;
    M748_SET set;
} M748_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M748_DEBUGCAM_s {
    M748_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M748_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M748_LINKNODE_s {
    struct M748_LINKNODE_s *prev; /* 0x00 */
    struct M748_LINKNODE_s *next; /* 0x04 */
} M748_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M748_LISTENER_s {
    M748_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M748_LISTENER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M748_GOBJMAN_s {
    M748_TREE lists; /* 0x00: map<s32, M748_LINKNODE *> */
    M748_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M748_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M748_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (lbl_1_bss_68). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M748_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M748_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M748_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M748_MT;

/* sphere.cpp (math.c): a sphere. */
typedef struct M748_SPHERE_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M748_SPHERE;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M748_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} OSSemaphore;
void OSInitSemaphore(OSSemaphore *sem, s32 count);
s32 OSWaitSemaphore(OSSemaphore *sem);
s32 OSSignalSemaphore(OSSemaphore *sem);

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M748_OSTHREAD_s {
    OSThread thread; /* 0x000 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M748_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M748_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M748_OSTHREAD os; /* 0x008 */
    OSSemaphore sem; /* 0x328 */
    s32 value; /* 0x334 */
} M748_THREAD;

/* timer.cpp: a minigame timer. */
typedef struct M748_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M748_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M748_MODEL_s {
    s16 id; /* 0x00 */
} M748_MODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M748_HOOKOBJ_s {
    M748_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M748_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's fn_1_1CF64 applies it to a model). */
typedef struct M748_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M748_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M748_CAMMOTION_s {
    M748_MODEL model; /* 0x00 */
    M748_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M748_CAMMOTION;

typedef struct M748_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M748_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M748_CHARMODEL_s {
    M748_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M748_VECTOR motions; /* 0x08: M748_CHARMOT */
} M748_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M748_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M748_CHARMODEL chr; /* 0x04 */
} M748_PLAYER;

typedef struct M748_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M748_CHARMOTFUNC;

/* __register_global_object chain entry. */
typedef struct M748_DTORLINK_s {
    struct M748_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M748_DTORLINK;



/* ---- The game (game.c) ---- */

/* A pointer to member function: thisOfs, vtblOfs (-1: not virtual) and the function. */
typedef struct M748_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M748_PTMF;

/* The minigame object: core, script thread, object manager and the timer. */
typedef struct M748_GAME_s {
    M748_MGCORE core; /* 0x000 */
    M748_THREAD thread; /* 0x030 */
    M748_GOBJMAN man; /* 0x368 */
    M748_TIMER timer; /* 0x398 */
} M748_GAME;

/* Something flying across the field (0x44, in the list at lbl_1_bss_54). */
typedef struct M748_FLYER_s {
    M748_LINKNODE node; /* 0x00 */
    M748_PTMF state; /* 0x08 */
    u8 alive; /* 0x14 */
    u8 dead; /* 0x15 */
    u8 pad16[2];
    HuVecF pos; /* 0x18 */
    HuVecF vel; /* 0x24 */
    HuVecF rot; /* 0x30 */
    s32 frame; /* 0x3C */
    M748_MODEL model; /* 0x40 */
    u8 pad42[2];
} M748_FLYER;

/* The field (0x2A0, lbl_1_bss_38): where the 40 items are scattered, and the five item
 * models they copy. A listener in the list at lbl_1_bss_48C. */
typedef struct M748_FIELD_s {
    M748_LISTENER listener; /* 0x000 */
    M748_MODEL model; /* 0x010: drawn by its hook */
    u8 pad12[2];
    s32 kinds[40]; /* 0x014 */
    HuVecF pos[40]; /* 0x0B4 */
    M748_MODEL items[5]; /* 0x294 */
    u8 pad29E[2];
} M748_FIELD;

/* One player's view (0x44). */
typedef struct M748_VIEW_s {
    M748_CAMERA cam; /* 0x00 */
    u8 pad24[0x1C];
    u8 flag; /* 0x40 */
    u8 pad41[3];
} M748_VIEW;

/* The split-screen cameras (0x168, lbl_1_bss_18). A listener in the list at lbl_1_bss_48C. */
typedef struct M748_CAMS_s {
    M748_LISTENER listener; /* 0x000 */
    float w; /* 0x010: width of the top-left view */
    float h; /* 0x014 */
    u32 pad18;
    M748_VIEW views[4]; /* 0x01C */
    M748_CAMERA free; /* 0x12C: the debug camera */
    s32 frame; /* 0x150 */
    M748_PTMF state; /* 0x154 */
    s32 unk160;
    s32 target; /* 0x164 */
} M748_CAMS;

/* The two particle sprites the effects share (0x18, lbl_1_bss_14). */
typedef struct M748_SPRITES_s {
    M748_LISTENER listener; /* 0x00 */
    ANIMDATA *anims[2]; /* 0x10 */
} M748_SPRITES;

/* A particle effect (0x10), kept in one of three lists. */
typedef struct M748_EFFECT_s {
    M748_LINKNODE node; /* 0x00 */
    s16 model; /* 0x08 */
    u8 padA[2];
    s32 unkC; /* 0x0C */
} M748_EFFECT;

/* Sends a flyer off every 1.5 to 2 seconds. */
typedef struct M748_SPAWNER_s {
    M748_LISTENER listener; /* 0x00 */
    M748_MODEL model; /* 0x10 */
    u8 pad12[2];
    s32 timer; /* 0x14 */
} M748_SPAWNER;

/* The backdrop: two models, the second one animated now and then. */
typedef struct M748_BACKDROP_s {
    M748_LISTENER listener; /* 0x00 */
    M748_MODEL model; /* 0x10 */
    M748_MODEL anim; /* 0x12 */
    u8 playing; /* 0x14 */
    u8 pad15[3];
} M748_BACKDROP;

/* The score pie: a sprite function draws each player's share as a coloured fan. */
typedef struct M748_PIE_s {
    M748_LISTENER listener; /* 0x00 */
    s16 group; /* 0x10 */
    s16 func; /* 0x12 */
    u8 shown; /* 0x14 */
    u8 pad15[3];
    float alpha; /* 0x18 */
} M748_PIE;

/* One of the four players on the field. */
typedef struct M748_RACER_s {
    M748_LINKNODE node; /* 0x00 */
    M748_PTMF state; /* 0x08 */
    s32 no; /* 0x14: player number */
    s32 charNo; /* 0x18 */
    s32 padNo; /* 0x1C: -1 for a computer player */
    s32 unk20; /* 0x20 */
    s32 dif; /* 0x24: computer difficulty */
    float rotY; /* 0x28 */
    float speed; /* 0x2C */
    s32 unk30; /* 0x30 */
    s32 unk34; /* 0x34 */
    HuVecF knock; /* 0x38: push after a bump */
    float unk44; /* 0x44 */
    u8 jump; /* 0x48 */
    u8 pad49[3];
    HuVecF tilt; /* 0x4C */
    HuVecF pos; /* 0x58 */
    HuVecF oldPos; /* 0x64 */
    HuVecF move; /* 0x70 */
    HuVecF unk7C; /* 0x7C */
    M748_MODEL model; /* 0x88: the ride */
    M748_MODEL chr; /* 0x8A: the character on it */
    u8 winner; /* 0x8C */
    u8 pad8D[3];
    s32 score; /* 0x90 */
    s32 unk94; /* 0x94 */
    s32 unk98; /* 0x98 */
    s32 target; /* 0x9C */
    HuVecF goal; /* 0xA0: where a computer player is heading */
    s32 unkAC; /* 0xAC */
    s32 unkB0; /* 0xB0 */
    M748_VECTOR path; /* 0xB4 */
} M748_RACER;

/* One player's score box at a screen corner. */
typedef struct M748_SCOREENT_s {
    HUSPR_GROUPID box; /* 0x00 */
    u8 pad2[2];
    MGSCORE *score; /* 0x04 */
    u8 win; /* 0x08 */
    u8 pad9[3];
    float unkC; /* 0x0C */
    s32 charNo; /* 0x10 */
    s32 value; /* 0x14 */
    float boxX; /* 0x18 */
    float boxY; /* 0x1C */
    float numX; /* 0x20 */
    float numY; /* 0x24 */
    float width; /* 0x28 */
} M748_SCOREENT;

/* The four score boxes. */
typedef struct M748_SCORES_s {
    M748_LISTENER listener; /* 0x00 */
    u8 shown; /* 0x10 */
    u8 pad11;
    u8 slide; /* 0x12: slide off at the end */
    u8 ended; /* 0x13 */
    M748_SCOREENT ent[4]; /* 0x14 */
} M748_SCORES;

/* An item floating over the field (0x40, in the list at lbl_1_bss_C). */
typedef struct M748_ITEM_s {
    M748_LINKNODE node; /* 0x00 */
    M748_PTMF state; /* 0x08 */
    u8 alive; /* 0x14 */
    u8 dead; /* 0x15 */
    u8 pad16[2];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    s32 frame; /* 0x30 */
    s32 kind; /* 0x34 */
    s32 id; /* 0x38 */
    M748_MODEL model; /* 0x3C */
    u8 pad3E[2];
} M748_ITEM;

M748_HOOKOBJ *fn_1_1B2D8(M748_HOOKOBJ *obj);
HU3D_CAMERA *fn_1_DF48(u16 mask);
M748_PANINFO *fn_1_DFAC(u16 mask);
float fn_1_E010(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M748_PANINFO *info);
s32 fn_1_E164(float dist);
s16 fn_1_E258(HuVecF *screen, M748_PANINFO *info);
s32 fn_1_E348(s32 seNo);
void fn_1_E370(s32 seNo);
void fn_1_E398(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_E3C4(void);
void fn_1_E3C8(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_E428(s32 layout);
s32 fn_1_E850(u16 camMask, HuVecF *pos);
s16 fn_1_E9D4(u16 mask, HuVecF *pos);
void fn_1_EC6C(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_F04C(u16 mask, s32 seId, HuVecF *pos);
void fn_1_F30C(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_F5D4(u16 mask, s32 seId, HuVecF *pos);
void fn_1_F9CC(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_FDCC(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_1009C(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_1035C(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_104FC(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_10694(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_10AE0(s32 seNo, s16 pitch);
void fn_1_10B18(u16 mask);
void fn_1_10C3C(u16 mask, float aspect);
float fn_1_10D08(float *x0, float *x1, float y0, float y1);
void fn_1_10E1C(float *a, float *b, float max, float min);
void fn_1_10FB8(u16 mask, s32 x0, s32 x1, s32 y0, s32 y1);
void fn_1_1173C(s32 layout);
void fn_1_1183C(BOOL on);
void fn_1_11878(BOOL on);
void fn_1_118B4(u16 mask);
void fn_1_118D4(u16 mask);
void fn_1_118F8(float aspect);
float fn_1_11908(float h, float w);
void fn_1_11930(s32 *xs, s32 *ys, s32 nx, s32 ny);
void fn_1_11A0C(s32 overlap);
s32 fn_1_11A1C(void);
void fn_1_11A2C(s32 x);
void fn_1_11A70(s32 y);
void fn_1_11AB4(s32 x, s32 y);
void fn_1_11AEC(s32 *xs, s32 nx);
void fn_1_11B34(s32 *ys, s32 ny);
void fn_1_11B7C(s32 *xs, s32 *ys, s32 nx, s32 ny);
M748_TREE *fn_1_11D48(void);
M748_TREE *fn_1_11DC8(M748_TREE *tree, s16 del);
void fn_1_11E4C(void);
ANIMDATA *fn_1_11EE8(u32 dataNum);
M748_TREE *fn_1_11FA8(void);
void fn_1_12028(void);
void fn_1_120C4(u32 *dataNum, s32 num);
ANIMDATA *fn_1_121B4(u32 dataNum);
void fn_1_12290(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M748_TREE *fn_1_123D8(M748_TREE *tree, s16 del);
M748_TREEPAIR *fn_1_12454(M748_TREE *tree, u32 *key);
void fn_1_1257C(M748_TREENODE **result, M748_TREE *tree, u32 *key);
void fn_1_12688(M748_TREE *tree, M748_TREENODE *node);
void *fn_1_12AE8(M748_TREE *tree);
void *fn_1_12AF0(M748_TREE *tree);
M748_TREE *fn_1_12AF4(M748_TREE *tree, u8 *comp, u8 *alloc);
M748_TREENODE *fn_1_12B34(M748_TREE *tree, M748_TREENODE *parent, u8 left, u8 leftmost, M748_TREEPAIR *pair);
void fn_1_12C9C(M748_TREENODE *x, M748_TREENODE *root);
void fn_1_130DC(M748_TREENODE *x, M748_TREENODE **root);
void fn_1_131A4(M748_TREENODE *x, M748_TREENODE **root);
M748_TREE *fn_1_1326C(M748_TREE *tree, s16 del);
void fn_1_132C8(void *alloc);
void fn_1_132CC(M748_TREE *tree);
void fn_1_132D0(void *alloc, M748_TREENODE *node, s32 num);
void fn_1_132F8(void *alloc, void *pair);
void *fn_1_132FC(s32 size);
void fn_1_13380(void);
void fn_1_1344C(void *obj, void (*dtor)(void *, s32), M748_DTORLINK *link);
void fn_1_13474(void);
asm s32 fn_1_134D4(register void *ptmf);
asm s32 fn_1_13504(register void *a, register void *b);
asm void fn_1_13540(void);
asm void fn_1_13574(void);
asm void fn_1_135A8(void);
asm void fn_1_135D0(void);
asm void *fn_1_135F8(register s32 offset, register void *src, register void *dst);
void *fn_1_1361C(u32 size);
void *fn_1_1369C(u32 size);
void fn_1_1371C(void *ptr);
void fn_1_13780(void *ptr);
void *fn_1_137E4(M748_MEMMAN *man, M748_MEMBLOCK *block, s32 size);
M748_MEMMAN *fn_1_13878(void *buf, s32 size);
void fn_1_138C8(M748_MEMMAN *man, void *ptr);
void fn_1_139AC(M748_MEMMAN *man, M748_MEMBLOCK *block);
void fn_1_139F0(M748_MEMMAN *man, void *start, s32 size);
void *fn_1_13A68(M748_MEMMAN *man, u32 size);
M748_MEMBLOCK *fn_1_13AD0(M748_MEMMAN *man, u32 size);
void fn_1_13B28(M748_CAMERA *cam, float pitch, float yaw);
void fn_1_13BEC(M748_CAMERA *cam, float pitch);
void fn_1_13E44(M748_CAMERA *cam, float roll);
void fn_1_13EB0(M748_CAMERA *cam);
void fn_1_13F0C(M748_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_13FB4(M748_CAMERA *cam, Mtx out);
void fn_1_14008(M748_CAMERA *cam, HuVecF *ofs);
void fn_1_14070(M748_CAMERA *cam, HuVecF *ofs);
void fn_1_140C4(M748_CAMERA *cam);
void fn_1_14158(M748_CAMERA *cam, HuVecF *pos);
void fn_1_141C4(M748_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_1427C(M748_CAMERA *cam, u16 bit);
void fn_1_142BC(M748_CAMERA *cam, u16 bit);
void fn_1_142FC(M748_CAMERA *cam);
float fn_1_14334(M748_CAMERA *cam, M748_FITVIEW *view, M748_VECTOR *targets);
M748_CAMFIT *fn_1_14400(M748_CAMFIT *fit, s16 del);
M748_VECTOR *fn_1_144CC(M748_VECTOR *vec, s16 del);
M748_VECTOR *fn_1_14560(M748_VECTOR *vec, s16 del);
float fn_1_145EC(M748_CAMERA *cam, M748_FITVIEW *view, M748_FITTARGET *target);
M748_VECTOR *fn_1_14728(M748_VECTOR *vec, s16 del);
M748_VECTOR *fn_1_147BC(M748_VECTOR *vec, s16 del);
void fn_1_14848(M748_CAMFIT *fit, M748_CAMERA *cam, M748_FITVIEW *view, M748_VECTOR *targets);
s32 fn_1_148D8(M748_CAMFIT *fit, M748_CAMERA *cam, M748_VECTOR *targets);
void fn_1_14AA0(M748_CAMFIT *fit, M748_FITVIEW *view);
void fn_1_14C40(M748_CAMFIT *fit);
void fn_1_14F18(M748_CAMFIT *fit);
void fn_1_14FEC(M748_CAMFIT *fit, M748_FITVIEW *view);
void fn_1_152FC(M748_CAMFIT *fit, M748_CAMERA *cam);
void fn_1_153C4(M748_FITVIEW *view);
void fn_1_15458(M748_FITVIEW *view, u16 bit);
void fn_1_154D0(M748_FITVIEW *view, u16 bit);
M748_VECTOR *fn_1_155AC(M748_VECTOR *vec, s16 del);
M748_VECTOR *fn_1_1560C(M748_VECTOR *vec, s16 del);
void fn_1_15664(M748_VECTOR *vec, s32 num, void *value);
void fn_1_15B14(M748_VECTOR *vec, u32 num);
void fn_1_15C48(M748_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void fn_1_1623C(M748_VECTOR *vec, u32 num);
void fn_1_16460(M748_VECTOR *vec);
void *fn_1_164BC(M748_VECTOR *vec, s16 del);
M748_CAMMOTION *fn_1_16560(M748_CAMMOTION *cam, u32 dataNum, u16 camBit);
M748_CAMMOTION *fn_1_165F8(M748_CAMMOTION *cam, s16 del);
void fn_1_16688(M748_CAMMOTION *cam, u16 camBit);
void fn_1_16714(M748_CAMMOTION *cam, u16 camBit);
void fn_1_16770(M748_CAMMOTION *cam);
u8 fn_1_167C4(M748_CAMMOTION *cam);
float fn_1_167F8(M748_CAMMOTION *cam);
void fn_1_16870(M748_CAMMOTION *cam);
void fn_1_168D0(M748_LISTENER *listener);
M748_CAMMOTION *fn_1_168D8(M748_LISTENER *listener, s16 del);
M748_MODEL *fn_1_168E0(M748_MODEL *model, s16 del);
void fn_1_16938(void);
void fn_1_1693C(void);
M748_DEBUGCAM *fn_1_16940(M748_DEBUGCAM *dbg);
void fn_1_169A4(M748_DEBUGCAM *dbg, s32 a, s32 b);
M748_CAMERA *fn_1_169A8(M748_CAMERA *dst, M748_CAMERA *src);
M748_BROADCASTER *fn_1_16A08(M748_BROADCASTER *bc);
M748_EVQUEUE *fn_1_16AC0(M748_EVQUEUE *queue, s16 del);
M748_EVQUEUE *fn_1_16B28(M748_EVQUEUE *queue, s16 del);
M748_VECTOR *fn_1_16B88(M748_VECTOR *vec, s16 del);
M748_TREE *fn_1_16BE0(M748_TREE *map, s16 del);
M748_BROADCASTER *fn_1_16C64(M748_BROADCASTER *bc, s16 del);
void fn_1_16D30(M748_TREE *map, s32 ch, void *value);
M748_CHPAIR *fn_1_16EDC(M748_CHPAIR *pair, s16 del);
M748_CHPAIR *fn_1_16F70(M748_CHPAIR *pair, s16 del);
void fn_1_17004(M748_TREE *map, void *value);
void *fn_1_17094(void *owner);
void *fn_1_17168(void *owner, s16 del);
void fn_1_1726C(void);
void fn_1_1733C(M748_BROADCASTER *bc, M748_EVMSG *msg);
u8 fn_1_17504(M748_EVRECV *recv, M748_EVMSG *msg);
void fn_1_17544(M748_EVMSG *msg, float delay);
M748_EVRECV *fn_1_177C0(M748_EVRECV *recv);
M748_EVRECV *fn_1_177DC(M748_EVRECV *recv, s16 del);
void fn_1_178C8(M748_EVRECV *recv, s32 ch);
void fn_1_1791C(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_17BE0(s32 ch, s32 p1, float delay);
M748_TREE *fn_1_17E98(M748_TREE *map, s16 del);
M748_SET *fn_1_17F14(M748_SET *set, s16 del);
u8 fn_1_17F90(M748_SET *set, void **value);
void fn_1_1802C(M748_CHNODE **result, M748_TREE *map, s32 *ch);
void fn_1_18138(M748_TREENODE **it);
void fn_1_181F0(M748_TREE *map, M748_CHNODE *node);
void *fn_1_189B8(void *tree);
void *fn_1_189C0(void *tree);
void *fn_1_189C4(void *tree);
void *fn_1_189CC(void *tree);
void fn_1_189D0(M748_INSRESULT *result, M748_TREE *map, void *pair);
void *fn_1_18B24(M748_TREE *map, u8 *comp, u8 *alloc);
void fn_1_18B64(M748_SET *set, M748_TREENODE *node);
void fn_1_18FC4(M748_INSRESULT *result, M748_SET *set, void **value);
M748_SET *fn_1_19100(M748_SET *dst, M748_SET *src);
void *fn_1_19204(M748_SET *set, u8 *comp, u8 *alloc);
void fn_1_19244(M748_TREENODE **result, M748_SET *set, void **value);
M748_CHNODE *fn_1_1932C(M748_TREE *map, M748_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M748_TREENODE *fn_1_1946C(M748_SET *set, M748_TREENODE *parent, u8 left, u8 leftmost, void **value);
M748_TREENODE *fn_1_195B8(M748_SET *set, M748_TREENODE *src);
void fn_1_19CA8(u32 *parentColor, u8 red);
void fn_1_19CD4(M748_TREENODE *node, u8 red);
u8 fn_1_19D00(M748_TREENODE *node);
void fn_1_19D30(u32 *parentColor, M748_TREENODE *parent);
void fn_1_19D44(M748_SET *set, M748_TREENODE **it);
void fn_1_19E80(M748_TREENODE *z, M748_TREENODE *root);
void *fn_1_1AC60(void *pair, s32 ch, M748_SET *set);
M748_SET *fn_1_1ACB8(M748_SET *set, s16 del);
void *fn_1_1AD3C(void *owner, s16 del);
M748_EVRECV *fn_1_1AD98(M748_EVRECV *recv, s16 del);
float fn_1_1ADF0(float frames);
void fn_1_1AE08(void *alloc);
void fn_1_1AE0C(void *alloc);
void fn_1_1AE10(void *alloc);
void fn_1_1AE14(void *alloc);
void fn_1_1AE18(void *alloc);
void fn_1_1AE1C(void *alloc, void *ptr);
void fn_1_1AE44(void *alloc);
void fn_1_1AE48(void *alloc, void *ptr);
void fn_1_1AE70(void *alloc, void *pair);
void fn_1_1AE9C(void *alloc, M748_CHPAIR *dst, M748_CHPAIR *src);
void *fn_1_1AEF0(M748_CHPAIR *dst, M748_CHPAIR *src);
M748_SET *fn_1_1AF3C(M748_SET *dst, M748_SET *src);
void fn_1_1AF78(void *alloc, u32 *ptr, u32 *value);
void *fn_1_1AFAC(void *alloc, u32 num);
void *fn_1_1B010(M748_VECTOR *vec, s16 del);
void fn_1_1B09C(M748_VECTOR *vec);
void fn_1_1B0F8(M748_VECTOR *vec, M748_EVENT *first, M748_EVENT *last, u8 *alloc);
void fn_1_1B278(M748_VECTOR *vec, M748_EVENT *pos, s32 num, M748_EVENT *value);
void fn_1_1B97C(M748_EVQUEUE *queue);
void fn_1_1BA00(M748_EVQUEUE *queue, M748_EVENT *event);
M748_EVQUEUE *fn_1_1BA94(M748_EVQUEUE *queue, u8 *comp, M748_VECTOR *src);
void fn_1_1BB78(M748_EVENT *first, M748_EVENT *last, u8 *comp);
void fn_1_1BCA0(M748_EVENT *first, M748_EVENT *last, u8 *comp);
void fn_1_1BDC4(M748_EVENT *first, M748_EVENT *last, u8 *comp);
void fn_1_1BF4C(M748_EVENT *first, s32 len, s32 hole, M748_EVENT *value, u8 *comp);
void *fn_1_1C038(void *a, void *b);
void fn_1_1C040(char *msg);
M748_LISTENER *fn_1_1C07C(M748_LISTENER *obj, s32 eventId);
M748_LISTENER *fn_1_1C100(M748_LISTENER *obj, s16 del);
M748_LISTENER *fn_1_1C158(M748_LISTENER *obj, s16 del);
M748_GOBJMAN *fn_1_1C1C4(M748_GOBJMAN *man);
M748_TREE *fn_1_1C250(M748_TREE *map, s16 del);
M748_GOBJMAN *fn_1_1C2D4(M748_GOBJMAN *man, s16 del);
void fn_1_1C500(M748_GOBJMAN *man, M748_LISTENER *obj);
void fn_1_1C5E8(M748_LINKNODE *node);
void fn_1_1C61C(M748_GOBJMAN *man, M748_TREEPAIR *pair);
void fn_1_1C788(void);
void fn_1_1C938(s32 id, void (*func)(void));
void fn_1_1CA40(s32 id, void (*func)(void));
M748_LINKNODE *fn_1_1CB48(s32 id);
s32 fn_1_1CBD4(s32 id);
void fn_1_1CCC8(s32 id, M748_VECTOR *out);
M748_TREE *fn_1_1CDF8(M748_TREE *map, s16 del);
M748_TREE *fn_1_1CE74(M748_TREE *map, s16 del);
M748_TREE *fn_1_1CEF8(M748_TREE *map, s16 del);
void fn_1_1CF74(M748_TREENODE **result, M748_TREE *map, s32 *key);
M748_TREEPAIR *fn_1_1D080(M748_TREE *map, s32 *key);
u8 fn_1_1D1A8(M748_TREE *map, s32 *key);
void fn_1_1D2EC(M748_TREENODE **result, M748_TREE *map, s32 *key);
void fn_1_1D3F8(M748_TREE *map, M748_TREENODE *node);
void *fn_1_1D858(void *tree);
void *fn_1_1D860(void *tree);
void fn_1_1D864(M748_INSRESULT *result, M748_TREE *map, M748_TREEPAIR *pair);
void fn_1_1D9B8(M748_TREE *map, u8 *comp, u8 *alloc);
void fn_1_1D9F8(M748_TREE *map, M748_TREENODE *node);
void *fn_1_1DE58(void *tree);
void *fn_1_1DE60(void *tree);
void fn_1_1DE64(M748_INSRESULT *result, M748_TREE *map, M748_TREEPAIR *pair);
void fn_1_1DFB8(M748_TREE *map, u8 *comp, u8 *alloc);
M748_TREENODE *fn_1_1DFF8(M748_TREE *map, M748_TREENODE *parent, u8 left, u8 leftmost, M748_TREEPAIR *pair);
M748_TREENODE *fn_1_1E160(M748_TREE *map, M748_TREENODE *parent, u8 left, u8 leftmost, M748_TREEPAIR *pair);
void fn_1_1E2C8(M748_TREE *map, M748_TREENODE **it);
void *fn_1_1E404(void *obj, s16 del);
void fn_1_1E460(M748_LINKNODE *list, void (*func)(M748_LINKNODE *));
M748_LINKNODE *fn_1_1E550(M748_LINKNODE *node, s16 del);
void fn_1_1E5A8(void *alloc);
void fn_1_1E5AC(void *alloc);
void fn_1_1E5B0(void *alloc);
void fn_1_1E5B4(void *alloc);
void fn_1_1E5B8(void *alloc, void *ptr);
void fn_1_1E5E0(void *alloc);
void fn_1_1E5E4(void *alloc, void *ptr);
void fn_1_1E60C(void *alloc);
void fn_1_1E610(M748_LINKNODE *node);
M748_LINKNODE *fn_1_1E61C(M748_LINKNODE *node, s16 del);
void fn_1_1E680(M748_LINKNODE *node);
void fn_1_1E6A4(M748_LINKNODE *node, M748_LINKNODE *head);
void fn_1_1E6D4(M748_LINKNODE *node, M748_LINKNODE *head);
void fn_1_1E704(M748_LINKNODE *src, M748_LINKNODE *dst);
void fn_1_1E78C(M748_LINKNODE *list, u8 (*comp)(M748_LINKNODE *, M748_LINKNODE *));
M748_LINKNODE *fn_1_1E844(u8 (*comp)(M748_LINKNODE *, M748_LINKNODE *), M748_LINKNODE *list);
M748_LINKNODE *fn_1_1EEEC(M748_LINKNODE **list);
M748_LINKNODE *fn_1_1EF40(u8 (*comp)(M748_LINKNODE *, M748_LINKNODE *), M748_LINKNODE *a, M748_LINKNODE *b);
M748_MGCORE *fn_1_1F308(M748_MGCORE *core);
M748_MGCORE *fn_1_1F38C(M748_MGCORE *core, s16 del);
void fn_1_1F494(M748_MGCORE *core, s32 objMax, s32 prio);
void fn_1_1F518(M748_MGCORE *core);
void fn_1_1F580(void);
void fn_1_1F594(OMOBJ *obj);
u8 fn_1_1F638(M748_MGCORE *core);
void fn_1_1F6A4(OMOBJ *obj);
void fn_1_1F7A0(s32 player);
BOOL fn_1_1F814(s32 player);
void fn_1_1F888(void);
void fn_1_1F8E8(void);
BOOL fn_1_1F948(void);
void fn_1_1F9C4(void);
void fn_1_1FBA4(s32 mes);
void fn_1_1FC24(void);
void fn_1_1FC50(void);
void fn_1_1FC7C(void);
void fn_1_1FCA0(void);
void fn_1_1FCA4(M748_THREAD *thread);
void fn_1_1FD04(M748_THREAD *thread);
void *fn_1_1FD64(void *obj, s16 del);
void fn_1_1FDC0(void);
void fn_1_1FE40(M748_MGCORE *core);
void fn_1_1FE44(M748_MODEL *model);
M748_MODEL *fn_1_1FEC0(M748_MODEL *model, void *data);
M748_MODEL *fn_1_1FF5C(M748_MODEL *model, u32 dataNum);
void fn_1_1FFA0(M748_MODEL *model, u32 dataNum);
M748_MODEL *fn_1_20040(M748_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_200DC(s32 type);
M748_MODEL *fn_1_20148(M748_MODEL *model, s32 charNo, s32 type);
M748_MODEL *fn_1_2025C(M748_MODEL *model, M748_MODEL *src);
M748_MODEL *fn_1_2030C(M748_MODEL *model, M748_MODEL *src);
void fn_1_203C0(M748_MODEL *model, s16 id);
void fn_1_20408(M748_MODEL *model, u32 attr);
void fn_1_20440(M748_MODEL *model, u32 attr);
u32 fn_1_20478(M748_MODEL *model);
void fn_1_204AC(M748_MODEL *model, M748_XFORMOBJ *obj);
void fn_1_20528(M748_MODEL *model, HuVecF *pos);
void fn_1_20570(M748_MODEL *model, HuVecF *pos);
void fn_1_205B8(M748_MODEL *model, HuVecF *rot);
void fn_1_20600(M748_MODEL *model, HuVecF *rot);
void fn_1_20648(M748_MODEL *model, float rotY);
float fn_1_20698(M748_MODEL *model);
void fn_1_206D4(M748_MODEL *model, HuVecF *scale);
void fn_1_2071C(M748_MODEL *model, float scale);
void fn_1_20764(M748_MODEL *model, float tpLvl);
void fn_1_2079C(M748_MODEL *model, s16 layer);
void fn_1_207D4(M748_MODEL *model, u16 camBit);
u8 fn_1_2080C(M748_MODEL *model, u16 camBit);
s16 fn_1_20858(M748_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
void fn_1_208C0(M748_MODEL *model, u8 dynamic);
void fn_1_20904(M748_MODEL *model, HuVecF *amb);
void fn_1_20948(M748_MODEL *model, void *hookData);
MtxPtr fn_1_20968(M748_MODEL *model);
void fn_1_20988(M748_MODEL *model, Mtx mtx);
void fn_1_209F0(M748_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_20A34(M748_MODEL *model, char *objName);
void fn_1_20A80(M748_MODEL *model, M748_VECTOR *out);
void fn_1_20B2C(M748_MODEL *model, M748_VECTOR *out, char *exclude);
M748_VECTOR *fn_1_20BC4(M748_VECTOR *vec, s16 del);
M748_VECTOR *fn_1_20C58(M748_VECTOR *vec, s16 del);
void fn_1_20CE4(M748_MODEL *model, M748_VECTOR *out, M748_VECTOR *exclude);
void fn_1_20E60(M748_MODEL *model);
void fn_1_20E90(M748_MODEL *model, char *objName);
void fn_1_20EF4(M748_MODEL *model, char *objName);
void fn_1_20F58(M748_MODEL *model);
void fn_1_20F88(M748_MODEL *model);
void fn_1_20FB8(M748_MODEL *model, char *objName);
void fn_1_20FF0(M748_MODEL *model);
void fn_1_21020(M748_MODEL *model, char *objName);
void fn_1_21084(M748_MODEL *model, char *objName);
void fn_1_210E4(M748_MODEL *model, char *objName);
void fn_1_21144(M748_MODEL *model, char *objName);
void fn_1_211D8(M748_MODEL *model, char *objName);
void fn_1_2126C(M748_MODEL *model, char *objName, HuVecF *pos);
void fn_1_212BC(M748_MODEL *model, float time);
void fn_1_212F4(M748_MODEL *model, float time);
void fn_1_2132C(M748_MODEL *model, float time);
void fn_1_21364(M748_MODEL *model, float start, float end);
float fn_1_213DC(M748_MODEL *model);
float fn_1_21460(M748_MODEL *model);
float fn_1_21494(M748_MODEL *model);
float fn_1_214C8(M748_MODEL *model);
float fn_1_214FC(M748_MODEL *model);
float fn_1_21530(M748_MODEL *model);
void fn_1_21564(M748_MODEL *model, float speed, u8 perSecond);
void fn_1_2166C(M748_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_2170C(M748_MODEL *model);
u8 fn_1_21774(M748_MODEL *model);
u8 fn_1_2189C(M748_MODEL *model);
void fn_1_218E0(M748_MODEL *model);
void fn_1_21910(M748_MODEL *model);
void fn_1_21940(M748_MODEL *model, char *objName, u32 attr);
void fn_1_21980(M748_MODEL *model, char *objName, s16 hookId);
void fn_1_219C0(M748_MODEL *model);
void fn_1_219F0(M748_MODEL *model, char *objName, s16 id);
void fn_1_21A44(void);
void fn_1_21A58(void);
char **fn_1_21A6C(M748_VECTOR *vec, char **pos);
void fn_1_21AFC(M748_MT *mt, u32 seed);
void fn_1_21B70(M748_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_21D34(M748_MT *mt);
s32 fn_1_21EC0(M748_MT *mt);
float fn_1_22058(M748_MT *mt);
float fn_1_2221C(M748_MT *mt);
float fn_1_223E0(M748_MT *mt);
double fn_1_225B4(M748_MT *mt);
float fn_1_2292C(M748_MT *mt);
void fn_1_22AFC(u32 seed);
s32 fn_1_22B2C(void);
s32 fn_1_22B54(s32 max);
float fn_1_22BB0(void);
float fn_1_22BD8(float max);
float fn_1_22C10(float min, float max);
void fn_1_22C60(void);
M748_VECTOR *fn_1_15528(M748_VECTOR *vec, s16 del);
void fn_1_1575C(M748_VECTOR *vec, u32 *pos, u32 num, u32 *value);
void fn_1_1EFEC(s32 ch);
BOOL fn_1_1F084(void);
void fn_1_1F110(void);
void fn_1_1F180(void);
s32 fn_1_1F248(void);
void fn_1_1F258(void);
M748_LINKNODE *fn_1_1F2B0(M748_LINKNODE *node, s16 del);
void fn_1_23774(void);
s32 fn_1_23778(void);
M748_THREAD *fn_1_2379C(M748_THREAD *th, u32 stackSize);
M748_THREAD *fn_1_23818(M748_THREAD *th, s16 del);
u8 fn_1_2387C(M748_THREAD *th);
s32 fn_1_238C4(M748_THREAD *th, s32 value);
s32 fn_1_23948(M748_THREAD *th, s32 value);
void *fn_1_239A8(void *arg);
M748_OSTHREAD *fn_1_23A04(M748_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M748_OSTHREAD *fn_1_23A8C(M748_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_23B08(M748_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M748_OSTHREAD *fn_1_23BCC(M748_OSTHREAD *th, s16 del);
u32 fn_1_23CE4(M748_OSTHREAD *th);
BOOL fn_1_23D84(u32 *stack, s32 mode);
void fn_1_23DF8(u32 *stack, u32 words);
M748_TIMER *fn_1_23E44(M748_TIMER *timer, s32 type);
M748_TIMER *fn_1_23EDC(M748_TIMER *timer, s16 del);
void fn_1_23F30(M748_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime);
s32 fn_1_23F78(M748_TIMER *timer);
void fn_1_23FA8(M748_TIMER *timer, float x, float y);
void fn_1_23FE8(M748_TIMER *timer, s32 x, s32 y);
void fn_1_24098(M748_TIMER *timer, float *x, float *y);
void fn_1_240D8(M748_TIMER *timer, s32 offType);
void fn_1_2415C(M748_TIMER *timer);
void fn_1_2418C(M748_TIMER *timer);
void fn_1_241B8(M748_TIMER *timer);
void fn_1_241E8(M748_TIMER *timer);
u8 fn_1_24224(M748_TIMER *timer);
void fn_1_24264(M748_TIMER *timer, s32 recordTime);
void fn_1_242B0(M748_TIMER *timer, u8 r, u8 g, u8 b);
M748_ITEM *fn_1_0(M748_ITEM *item, M748_MODEL *src, HuVecF *pos, s32 kind, s32 id);
M748_MODEL *fn_1_150(M748_MODEL *model, s16 del);
M748_LINKNODE *fn_1_1B0(M748_LINKNODE *node, s16 del);
void fn_1_208(void);
void fn_1_2F4(void);
void fn_1_324(M748_ITEM *item);
void fn_1_3BC(M748_ITEM *item);
void fn_1_4C8(M748_ITEM *item);
void fn_1_538(M748_ITEM *item);
void fn_1_5D4(M748_ITEM *item);
void fn_1_618(M748_ITEM *item);
s32 fn_1_61C(HuVecF *out, HuVecF *from, float maxDist);
s32 fn_1_728(HuVecF *out);
s32 fn_1_81C(HuVecF *from);
BOOL fn_1_95C(HuVecF *out, s32 id);
void fn_1_9F8(void);
BOOL fn_1_AD4(HuVecF *a, HuVecF *b);
void fn_1_B28(void);
void fn_1_C58(M748_LINKNODE *head, void (*func)(void *));
void fn_1_CB8(M748_LINKNODE *it, M748_LINKNODE *end, void (*func)(void *));
void fn_1_D18(void);
M748_LINKNODE *fn_1_D70(M748_LINKNODE *node, s16 del);
M748_GAME *fn_1_DC8(M748_GAME *game);
M748_GAME *fn_1_E3C(M748_GAME *game, s16 del);
void fn_1_ED4(M748_GAME *game);
void fn_1_1020(M748_GAME *game);
void fn_1_105C(M748_GAME *game);
void fn_1_1190(M748_GAME *game);
u8 fn_1_1290(M748_GAME *game);
void fn_1_12BC(M748_GAME *game);
void fn_1_12C0(M748_GAME *game);
s32 fn_1_12E4(s32 sec);
void fn_1_12EC(void);
double fn_1_1368(double sec);
void fn_1_137C(void);
void fn_1_1384(void);
float fn_1_138C(HuVecF *pos);
M748_FLYER *fn_1_149C(M748_FLYER *fly, M748_MODEL *src);
M748_LINKNODE *fn_1_16A0(M748_LINKNODE *node, s16 del);
void fn_1_16F8(void);
void fn_1_17E4(void);
void fn_1_1814(M748_FLYER *fly);
void fn_1_18AC(M748_FLYER *fly);
void fn_1_18EC(M748_FLYER *fly);
void fn_1_1A54(M748_FLYER *fly);
void fn_1_1AA0(M748_FLYER *fly);
void fn_1_1AAC(M748_FLYER *fly);
u8 fn_1_1AB0(HuVecF *from, HuVecF *vel);
void fn_1_1BFC(void);
float fn_1_1CC8(float sec);
void fn_1_1CDC(M748_LINKNODE *head, void (*func)(void *));
void fn_1_1D3C(M748_LINKNODE *it, M748_LINKNODE *end, void (*func)(void *));
void fn_1_1D9C(void);
M748_LINKNODE *fn_1_1DF4(M748_LINKNODE *node, s16 del);
void fn_1_1EAC(void);
void fn_1_1F2C(HuVecF *pos);
M748_FIELD *fn_1_1FF0(M748_FIELD *field);
M748_FIELD *fn_1_2394(M748_FIELD *field, s16 del);
void fn_1_250C(HuVecF *pos);
void fn_1_2750(void *self, HuVecF *a, HuVecF *b, HuVecF *outA, HuVecF *outB);
void fn_1_2BF4(M748_FIELD *field);
void fn_1_3A68(M748_FIELD *field);
void fn_1_3A8C(M748_FIELD *field, s32 ch);
void fn_1_3AF4(HU3D_MODEL *model, Mtx *mtx);
void fn_1_3AF8(M748_FIELD *field);
void *fn_1_3AFC(void *obj, s16 del);
M748_LISTENER *fn_1_3B58(M748_LISTENER *listener, s16 del);
M748_LINKNODE *fn_1_3BC4(M748_LINKNODE *node, s16 del);
void fn_1_3C1C(M748_LISTENER *listener);
M748_CAMS *fn_1_3C20(M748_CAMS *cams);
void fn_1_3E74(M748_CAMS *cams, s32 no, float x, float y, float w, float h);
void fn_1_403C(M748_CAMS *cams, float w, float h);
void fn_1_484C(M748_CAMS *cams, s32 no, HuVecF *target, HuVecF *pos);
void fn_1_4914(M748_CAMS *cams, s32 no, HuVecF *target, HuVecF *pos);
void fn_1_4A20(M748_CAMS *cams, s32 no, HuVecF *target, HuVecF *pos);
void fn_1_4B2C(M748_CAMS *cams);
void fn_1_4C68(M748_CAMS *cams);
void fn_1_4DA4(M748_CAMS *cams);
void fn_1_4E34(M748_CAMS *cams);
float fn_1_50CC(HuVecF *out, s32 no);
void fn_1_5260(M748_CAMS *cams);
void fn_1_5674(M748_CAMS *cams);
void fn_1_5AE0(M748_CAMS *cams, s32 target);
void fn_1_5B30(M748_CAMS *cams, s32 ch);
void fn_1_5BFC(M748_CAMS *cams);
void fn_1_5C44(M748_CAMS *cams, HuVecF *out);
M748_CAMS *fn_1_5CB8(M748_CAMS *cams, s16 del);
void *fn_1_5D54(void *obj, s16 del);
M748_SPRITES *fn_1_5DB0(M748_SPRITES *spr);
M748_SPRITES *fn_1_5E94(M748_SPRITES *spr, s16 del);
ANIMDATA *fn_1_5F64(s32 no);
void fn_1_5F9C(M748_SPRITES *spr, s32 ch);
void fn_1_5FB4(M748_SPRITES *spr);
M748_EFFECT *fn_1_5FDC(M748_EFFECT *eff, HuVecF *pos);
M748_LINKNODE *fn_1_60BC(M748_LINKNODE *node, s16 del);
M748_EFFECT *fn_1_6114(M748_EFFECT *eff, s16 del);
void fn_1_617C(void);
void fn_1_624C(void);
void fn_1_627C(M748_EFFECT *eff);
void fn_1_6300(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M748_EFFECT *fn_1_6568(M748_EFFECT *eff, HuVecF *pos);
M748_LINKNODE *fn_1_6660(M748_LINKNODE *node, s16 del);
M748_EFFECT *fn_1_66B8(M748_EFFECT *eff, s16 del);
void fn_1_6720(void);
void fn_1_67F0(void);
void fn_1_6820(M748_EFFECT *eff);
void fn_1_68A4(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M748_EFFECT *fn_1_6B60(M748_EFFECT *eff, HuVecF *pos);
M748_LINKNODE *fn_1_6C58(M748_LINKNODE *node, s16 del);
M748_EFFECT *fn_1_6CB0(M748_EFFECT *eff, s16 del);
void fn_1_6D18(void);
void fn_1_6DE8(void);
void fn_1_6E18(M748_EFFECT *eff);
void fn_1_6E9C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void *fn_1_7160(void *obj, s16 del);
void fn_1_71BC(M748_LINKNODE *head, void (*func)(void *));
void fn_1_721C(M748_LINKNODE *head, void (*func)(void *));
void fn_1_727C(M748_LINKNODE *head, void (*func)(void *));
void fn_1_72DC(M748_LINKNODE *it, M748_LINKNODE *end, void (*func)(void *));
void fn_1_733C(M748_LINKNODE *it, M748_LINKNODE *end, void (*func)(void *));
void fn_1_739C(M748_LINKNODE *it, M748_LINKNODE *end, void (*func)(void *));
void fn_1_73FC(void);
M748_LINKNODE *fn_1_74AC(M748_LINKNODE *node, s16 del);
M748_LINKNODE *fn_1_7504(M748_LINKNODE *node, s16 del);
M748_LINKNODE *fn_1_755C(M748_LINKNODE *node, s16 del);
s32 fn_1_75B4(void);
M748_SPAWNER *fn_1_75F0(M748_SPAWNER *spawner);
M748_SPAWNER *fn_1_76C4(M748_SPAWNER *spawner, s16 del);
void fn_1_7788(M748_SPAWNER *spawner);
void fn_1_7864(M748_SPAWNER *spawner, s32 ch);
void *fn_1_78CC(void *obj, s16 del);
M748_BACKDROP *fn_1_7928(M748_BACKDROP *back);
M748_BACKDROP *fn_1_7A5C(M748_BACKDROP *back, s16 del);
void fn_1_7B40(M748_BACKDROP *back);
void fn_1_7BB4(M748_BACKDROP *back);
void fn_1_7C64(M748_BACKDROP *back, s32 ch);
void *fn_1_7C8C(void *obj, s16 del);
M748_PIE *fn_1_7CE8(M748_PIE *pie);
M748_PIE *fn_1_82C8(M748_PIE *pie, s16 del);
void fn_1_836C(M748_PIE *pie, s32 ch);
void fn_1_83D0(M748_PIE *pie);
void fn_1_84D4(HUSPRITE *sp);
void fn_1_8510(M748_PIE *pie);
void fn_1_85F0(M748_PIE *pie, HuVecF *center, float share, u8 r, u8 g, u8 b, s32 alpha);
void fn_1_87A0(M748_PIE *pie, s32 alpha);
void fn_1_8AF8(M748_PIE *pie);
void *fn_1_8C14(void *obj, s16 del);
u8 fn_1_8C70(void);
float fn_1_8C80(HuVecF *pos, s32 no);
void fn_1_8E14(void);
M748_RACER *fn_1_8EB8(M748_RACER *racer, s32 no);
M748_VECTOR *fn_1_93A8(M748_VECTOR *vec, s16 del);
M748_VECTOR *fn_1_943C(M748_VECTOR *vec, s16 del);
void fn_1_94C8(M748_RACER *racer, s16 del);
void fn_1_95CC(HuVecF *pos);
void fn_1_965C(HuVecF *pos, float *rot);
void fn_1_96FC(void);
void fn_1_97A8(M748_RACER *racer);
void fn_1_97C4(M748_RACER *racer);
void fn_1_97F8(void);
BOOL fn_1_9C50(void);
void fn_1_9CF8(M748_RACER *racer);
void fn_1_9D3C(M748_RACER *racer);
void fn_1_9DE8(M748_RACER *racer);
void fn_1_9E2C(M748_RACER *racer);
void fn_1_9EAC(void);
void fn_1_9F14(s32 no, HuVecF *pos, HuVecF *target);
void fn_1_A070(s32 no, HuVecF *pos, HuVecF *target);
void fn_1_A1CC(M748_RACER *racer);
void fn_1_A234(M748_RACER *racer);
void fn_1_A2E4(M748_RACER *racer);
void fn_1_A340(Mtx mtx, HuVecF *rot);
void fn_1_A44C(M748_RACER *racer);
BOOL fn_1_A6FC(M748_RACER *racer, HuVecF *a, HuVecF *b, HuVecF *pushA, HuVecF *pushB);
void fn_1_AAE8(M748_RACER *racer);
void fn_1_B76C(M748_RACER *racer);
void fn_1_B7D8(M748_RACER *racer);
void fn_1_BA34(M748_RACER *racer, HuVecF *dir);
void fn_1_BBC4(M748_RACER *racer, HuVecF *dir);
void fn_1_BCD8(M748_RACER *racer, float lean);
void fn_1_BD64(M748_RACER *racer);
void fn_1_C4C4(M748_RACER *racer, HuVecF *dir);
void fn_1_CBCC(HuVecF *pos);
void fn_1_CC90(M748_RACER *racer);
void fn_1_CFC8(M748_RACER *racer, HuVecF *dir);
u8 fn_1_D0AC(M748_RACER *racer);
M748_VECTOR *fn_1_D2EC(M748_VECTOR *vec, s16 del);
M748_LINKNODE *fn_1_D370(M748_LINKNODE *node, s16 del);
M748_LINKNODE *fn_1_D3C8(M748_LINKNODE *node, s16 del);
void fn_1_D420(M748_LINKNODE *head, void (*func)(void *));
void fn_1_D480(M748_LINKNODE *it, M748_LINKNODE *end, void (*func)(void *));
void fn_1_D4E0(void);
M748_SCORES *fn_1_D56C(M748_SCORES *scores);
void fn_1_D644(M748_SCORES *scores, s32 no, u8 icon, float x, float y, float w, float h);
void fn_1_D854(M748_SCORES *scores, s32 no, s32 charNo);
void fn_1_DB90(M748_SCORES *scores, s32 no, s32 value);
void fn_1_DBA0(M748_SCORES *scores, s32 no);
void fn_1_DBB4(M748_SCORES *scores);
void fn_1_DBC0(M748_SCORES *scores, M748_SCOREENT *ent);
void fn_1_DC50(M748_SCORES *scores);
void fn_1_DDF0(M748_SCORES *scores, s32 ch);
M748_SCORES *fn_1_DE50(M748_SCORES *scores, s16 del);
void *fn_1_DEEC(void *obj, s16 del);
#endif
