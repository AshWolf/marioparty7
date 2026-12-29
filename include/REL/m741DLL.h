#ifndef M741DLL_H
#define M741DLL_H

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
typedef struct M741_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M741_PANINFO;

typedef struct M741_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M741_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M741_FILE_s {
    u8 data[0x50];
} M741_FILE;
extern M741_FILE __files[];
#define M741_STDERR (&__files[2])
int fprintf(M741_FILE *file, const char *fmt, ...);
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, s32 wrapS, s32 wrapT, s32 filter);

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M741_TREENODE_s {
    struct M741_TREENODE_s *left; /* 0x00 */
    struct M741_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M741_TREENODE;

typedef struct M741_TREE_s {
    u32 size; /* 0x00 */
    M741_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M741_TREENODE *leftmost; /* 0x0C */
} M741_TREE;

typedef struct M741_TREEPAIR_s {
    u32 key;
    void *value;
} M741_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M741_MEMBLOCK_s {
    struct M741_MEMBLOCK_s *next; /* 0x00 */
    struct M741_MEMBLOCK_s *prev; /* 0x04 */
    struct M741_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x10];
} M741_MEMBLOCK;

typedef struct M741_MEMMAN_s {
    M741_MEMBLOCK *freeList; /* 0x00 */
    M741_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M741_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M741_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M741_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M741_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M741_VECTOR;

/* A tagged point or direction (x, y, z, w) on a global list (lbl_1_bss_4C0); two flags pick
   which lookups find it. Size 0x1C. */
typedef struct M741_TAGPT_s {
    float v[4]; /* 0x00 */
    s32 id : 30; /* 0x10 */
    u8 flagA : 1; /* 0x14 */
    u8 flagB : 1;
    struct M741_TAGPT_s *next; /* 0x18 */
} M741_TAGPT;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M741_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M741_FITVIEW;

typedef struct M741_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M741_FITTARGET;

typedef struct M741_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M741_VECTOR pts; /* 0x34: HuVecF */
    M741_VECTOR rad; /* 0x40: float */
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
} M741_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M741_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M741_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M741_SET_s {
    u32 size; /* 0x00 */
    M741_TREENODE *root; /* 0x04: the header node's left */
    M741_TREENODE *leftmost; /* 0x08 */
} M741_SET;

typedef struct M741_CHNODE_s {
    struct M741_CHNODE_s *left; /* 0x00 */
    struct M741_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    s32 ch; /* 0x0C */
    M741_SET set; /* 0x10 */
} M741_CHNODE;

typedef struct M741_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M741_EVMSG;

typedef struct M741_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M741_EVENT;

typedef struct M741_EVQUEUE_s {
    M741_VECTOR events; /* 0x00: M741_EVENT */
    u8 comp; /* 0x0C */
} M741_EVQUEUE;

typedef struct M741_BROADCASTER_s {
    M741_TREE channels; /* 0x00 */
    M741_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M741_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M741_EVRECV_s {
    void **vtbl;
} M741_EVRECV;

typedef struct M741_EVFUNC_s {
    u8 (*func)(M741_EVRECV *recv, M741_EVMSG *msg);
    M741_EVMSG *msg;
} M741_EVFUNC;

typedef struct M741_INSRESULT_s {
    void *node;
    u8 inserted;
} M741_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M741_CHPAIR_s {
    s32 ch;
    M741_SET set;
} M741_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M741_DEBUGCAM_s {
    M741_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M741_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M741_LINKNODE_s {
    struct M741_LINKNODE_s *prev; /* 0x00 */
    struct M741_LINKNODE_s *next; /* 0x04 */
} M741_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M741_LISTENER_s {
    M741_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M741_LISTENER;

/* scene_shadow.cpp: one Hu3D multi-shadow per set bit, framed around the tagged points it should cover. */
typedef struct M741_SHADOW_s {
    M741_LISTENER listener; /* 0x00 */
    M741_FITVIEW fit; /* 0x10 */
    u16 bits; /* 0x34: shadow cameras */
    u8 useTags : 1; /* 0x36 */
    HuVecF dir; /* 0x38: light direction */
    M741_VECTOR tags[16]; /* 0x44: tag ids to frame, per camera */
    M741_VECTOR points[16]; /* 0x104: extra M741_TAGPT pointers for the next update */
} M741_SHADOW; /* 0x1C4 */

/* An iterator passed by value (the second word is unused). */
typedef struct M741_ITER_s {
    u32 *p;
    u32 pad;
} M741_ITER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M741_GOBJMAN_s {
    M741_TREE lists; /* 0x00: map<s32, M741_LINKNODE *> */
    M741_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M741_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M741_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (OLD_lbl_1_bss_68). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M741_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M741_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M741_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M741_MT;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M741_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} OSSemaphore;
void OSInitSemaphore(OSSemaphore *sem, s32 count);
s32 OSWaitSemaphore(OSSemaphore *sem);
s32 OSSignalSemaphore(OSSemaphore *sem);

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M741_OSTHREAD_s {
    OSThread thread; /* 0x000: 0x310 in this SDK's header, 0x318 in the game's */
    u32 threadPad[2]; /* 0x310 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M741_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M741_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M741_OSTHREAD os; /* 0x008 */
    OSSemaphore sem; /* 0x328 */
    s32 value; /* 0x334 */
} M741_THREAD;

/* A loaded joint motion: its data number and Hu3D motion id. */
typedef struct M741_MOTENT_s {
    u32 dataNum; /* 0x00 */
    s16 motId; /* 0x04 */
} M741_MOTENT;

/* timer.cpp: a minigame timer. */
typedef struct M741_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M741_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M741_MODEL_s {
    s16 id; /* 0x00 */
} M741_MODEL;

/* A model with the joint motions loaded for it (vector of M741_MOTENT at 0x4). */
typedef struct M741_MOTMODEL_s {
    M741_MODEL model; /* 0x00 */
    M741_VECTOR mots; /* 0x04 */
} M741_MOTMODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M741_HOOKOBJ_s {
    M741_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M741_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's OLD_fn_1_1CF64 applies it to a model). */
typedef struct M741_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M741_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M741_CAMMOTION_s {
    M741_MODEL model; /* 0x00 */
    M741_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M741_CAMMOTION;

typedef struct M741_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M741_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M741_CHARMODEL_s {
    M741_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M741_VECTOR motions; /* 0x08: M741_CHARMOT */
} M741_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M741_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M741_CHARMODEL chr; /* 0x04 */
} M741_PLAYER;

typedef struct M741_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M741_CHARMOTFUNC;

/* __register_global_object chain entry. */
typedef struct M741_DTORLINK_s {
    struct M741_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M741_DTORLINK;



/* scorebox.cpp: a player's score box. */
typedef struct M741_SCOREBOX_s {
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
} M741_SCOREBOX;

/* An eased value: max frames from from to to (sub2.cpp). */
typedef struct M741_EASE_s {
    s32 max; /* 0x00 */
    s32 count; /* 0x04 */
    float cur; /* 0x08 */
    float from; /* 0x0C */
    float to; /* 0x10 */
} M741_EASE;

/* A 2D sprite drawn by the sprite manager (0x50, sub2.cpp), sorted by prio. */
typedef struct M741_SPR2D_s {
    u32 dataNum; /* 0x00: -1 for a plain rectangle */
    s32 prio; /* 0x04 */
    s32 bmpNum; /* 0x08 */
    s32 bmpNo; /* 0x0C */
    float u0; /* 0x10 */
    float u1; /* 0x14 */
    float v0; /* 0x18 */
    float v1; /* 0x1C */
    float w; /* 0x20 */
    float h; /* 0x24 */
    float x; /* 0x28 */
    float y; /* 0x2C */
    float sx; /* 0x30 */
    float sy; /* 0x34 */
    GXColor color; /* 0x38 */
    M741_EASE fade; /* 0x3C */
} M741_SPR2D;

/* The sprite manager (0x14, lbl_1_bss_F04): draws every M741_SPR2D in a sprite group's function. */
typedef struct M741_SPRMAN_s {
    M741_LISTENER listener; /* 0x00 */
    s16 grp; /* 0x10 */
    u8 pad12[2];
} M741_SPRMAN;

typedef BOOL (*M741_SPRLESS)(M741_SPR2D *a, M741_SPR2D *b);

/* A row of icons on a score box (0x50, sub1.cpp): each icon is a pair of sprites. */
typedef struct M741_ICON_s {
    M741_SPR2D spr[2]; /* 0x00 */
} M741_ICON;

typedef struct M741_ICONROW_s {
    M741_LISTENER listener; /* 0x00 */
    M741_SCOREBOX box; /* 0x10 */
    M741_VECTOR icons; /* 0x3C: vector<M741_ICON> */
    s32 num; /* 0x48 */
    s32 value; /* 0x4C: icons lit */
} M741_ICONROW;

/* ---- The game (game.c) ---- */

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M741_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M741_PTMF;

/* A particle model with a per-frame callback (hook): the particle's work pointer is this
   object, and the model hook calls the callback, then flushes the particle data. */
typedef struct M741_PARTICLES_s {
    M741_MODEL model; /* 0x00 */
    HU3D_PARTICLE_HOOK hook; /* 0x04 */
    void *user; /* 0x08 */
} M741_PARTICLES;

M741_PARTICLES *fn_1_22D68(M741_PARTICLES *obj, HU3D_PARTICLE_HOOK hook, ANIMDATA *anim, s32 maxCnt);
M741_PARTICLES *fn_1_22E04(M741_PARTICLES *obj, s16 del);
HU3D_PARTICLE *fn_1_22E7C(M741_PARTICLES *obj);
void fn_1_22FC4(M741_PARTICLES *obj, float scale);
void fn_1_23008(M741_PARTICLES *obj, float tpLvl);
HU3D_PARTICLE_DATA *fn_1_22EB4(M741_PARTICLES *obj);
HU3D_PARTICLE_DATA *fn_1_22F04(M741_PARTICLES *obj);
void *fn_1_2304C(HU3D_PARTICLE *particle);

void fn_1_12C00(M741_VECTOR *vec, s32 num, void *value);
void fn_1_130B0(M741_VECTOR *vec, u32 num);
/* Game and post functions the library calls (m779 names 22214, 2811C, 282F0, 11B8, 22C0, 7EE4). */
char **fn_1_20CDC(M741_VECTOR *vec, char **pos);
double fn_1_E0(double sec);
s32 fn_1_F4(s32 sec);
float fn_1_17E4(float frames); /* game.c: frames to seconds */
void fn_1_12CF8(M741_VECTOR *vec, u32 *pos, s32 num, u32 *value);
/* Game and post functions the library calls (m777 names: 2D58, 2CC, 380, 247A0, 24974). */
HU3D_CAMERA *fn_1_B688(u16 mask);
M741_PANINFO *fn_1_B6EC(u16 mask);
float fn_1_B750(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M741_PANINFO *info);
s32 fn_1_B8A4(float dist);
s16 fn_1_B998(HuVecF *screen, M741_PANINFO *info);
s32 fn_1_BA88(s32 seNo);
void fn_1_BAB0(s32 seNo);
void fn_1_BAD8(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_BB04(void);
void fn_1_BB08(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_BB68(s32 layout);
s32 fn_1_BF90(u16 camMask, HuVecF *pos);
s16 fn_1_C114(u16 mask, HuVecF *pos);
void fn_1_C3AC(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_C78C(u16 mask, s32 seId, HuVecF *pos);
void fn_1_CA4C(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_CD14(u16 mask, s32 seId, HuVecF *pos);
void fn_1_D10C(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_D50C(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_D7DC(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_DA9C(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_DC3C(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_DDD4(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_E220(s32 seNo, s16 pitch);
void fn_1_E258(u16 mask);
void fn_1_E37C(u16 mask, float aspect);
float fn_1_E448(float *x0, float *x1, float y0, float y1);
void fn_1_E55C(float *a, float *b, float max, float min);
void fn_1_E6F8(u16 mask, s32 x0, s32 x1, s32 y0, s32 y1);
void fn_1_EE7C(s32 layout);
void fn_1_EF7C(BOOL on);
void fn_1_EFB8(BOOL on);
void fn_1_EFF4(u16 mask);
void fn_1_F014(u16 mask);
void fn_1_F038(float aspect);
float fn_1_F048(float h, float w);
void fn_1_F070(s32 *xs, s32 *ys, s32 nx, s32 ny);
void fn_1_F14C(s32 overlap);
s32 fn_1_F15C(void);
void fn_1_F16C(s32 x);
void fn_1_F1B0(s32 y);
void fn_1_F1F4(s32 x, s32 y);
void fn_1_F22C(s32 *xs, s32 nx);
void fn_1_F274(s32 *ys, s32 ny);
void fn_1_F2BC(s32 *xs, s32 *ys, s32 nx, s32 ny);
M741_TREE *fn_1_F488(void);
M741_TREE *fn_1_F508(M741_TREE *tree, s16 del);
void fn_1_F58C(void);
ANIMDATA *fn_1_F628(u32 dataNum);
M741_TREE *fn_1_F6E8(void);
void fn_1_F768(void);
void fn_1_F804(u32 *dataNum, s32 num);
ANIMDATA *fn_1_F8F4(u32 dataNum);
void fn_1_F9D0(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M741_TREE *fn_1_FB18(M741_TREE *tree, s16 del);
M741_TREEPAIR *fn_1_FB94(M741_TREE *tree, u32 *key);
void fn_1_FCBC(M741_TREENODE **result, M741_TREE *tree, u32 *key);
void fn_1_FDC8(M741_TREE *tree, M741_TREENODE *node);
void *fn_1_10228(M741_TREE *tree);
void *fn_1_10230(M741_TREE *tree);
M741_TREE *fn_1_10234(M741_TREE *tree, u8 *comp, u8 *alloc);
M741_TREENODE *fn_1_10274(M741_TREE *tree, M741_TREENODE *parent, u8 left, u8 leftmost, M741_TREEPAIR *pair);
void fn_1_103DC(M741_TREENODE *x, M741_TREENODE *root);
void fn_1_1081C(M741_TREENODE *x, M741_TREENODE **root);
void fn_1_108E4(M741_TREENODE *x, M741_TREENODE **root);
M741_TREE *fn_1_109AC(M741_TREE *tree, s16 del);
void fn_1_10A08(void *alloc);
void fn_1_10A0C(M741_TREE *tree);
void fn_1_10A10(void *alloc, M741_TREENODE *node, s32 num);
void fn_1_10A38(void *alloc, void *pair);
void *fn_1_10A3C(s32 size);
void fn_1_10AC0(void);
void fn_1_10B8C(void *obj, void (*dtor)(void *, s32), M741_DTORLINK *link);
void fn_1_10BB4(void);
asm s32 fn_1_10C14(register void *ptmf);
asm s32 fn_1_10C44(register void *a, register void *b);
asm void fn_1_10C80(void);
asm void fn_1_10CB4(void);
asm void fn_1_10CE8(void);
asm void fn_1_10D10(void);
asm void *fn_1_10D38(register s32 offset, register void *src, register void *dst);
void *fn_1_10D5C(u32 size);
void *fn_1_10DDC(u32 size);
void fn_1_10E5C(void *ptr);
void fn_1_10EC0(void *ptr);
void *fn_1_10F24(M741_MEMMAN *man, M741_MEMBLOCK *block, s32 size);
M741_MEMMAN *fn_1_10FB8(void *buf, s32 size);
void fn_1_11008(M741_MEMMAN *man, void *ptr);
void fn_1_110EC(M741_MEMMAN *man, M741_MEMBLOCK *block);
void fn_1_11130(M741_MEMMAN *man, void *start, s32 size);
void *fn_1_111A8(M741_MEMMAN *man, u32 size);
M741_MEMBLOCK *fn_1_11210(M741_MEMMAN *man, u32 size);
void fn_1_11268(M741_CAMERA *cam, float pitch, float yaw);
void fn_1_1132C(M741_CAMERA *cam, float pitch);
void fn_1_11584(M741_CAMERA *cam, float roll);
void fn_1_115F0(M741_CAMERA *cam);
void fn_1_1164C(M741_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_116F4(M741_CAMERA *cam, Mtx out);
void fn_1_11748(M741_CAMERA *cam, HuVecF *ofs);
void fn_1_117B0(M741_CAMERA *cam, HuVecF *ofs);
void fn_1_11804(M741_CAMERA *cam);
void fn_1_11898(M741_CAMERA *cam, HuVecF *pos);
void fn_1_11904(M741_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_119BC(M741_CAMERA *cam, u16 bit);
void fn_1_119FC(M741_CAMERA *cam, u16 bit);
void fn_1_11A3C(M741_CAMERA *cam);
float fn_1_11A74(M741_CAMERA *cam, M741_FITVIEW *view, M741_VECTOR *targets);
M741_CAMFIT *fn_1_11B40(M741_CAMFIT *fit, s16 del);
M741_VECTOR *fn_1_11C0C(M741_VECTOR *vec, s16 del);
M741_VECTOR *fn_1_11CA0(M741_VECTOR *vec, s16 del);
float fn_1_11D2C(M741_CAMERA *cam, M741_FITVIEW *view, M741_FITTARGET *target);
void fn_1_11E68(M741_CAMFIT *fit, M741_CAMERA *cam, M741_FITVIEW *view, M741_VECTOR *targets);
s32 fn_1_11EF8(M741_CAMFIT *fit, M741_CAMERA *cam, M741_VECTOR *targets);
void fn_1_120C0(M741_CAMFIT *fit, M741_FITVIEW *view);
void fn_1_12260(M741_CAMFIT *fit);
void fn_1_12538(M741_CAMFIT *fit);
void fn_1_1260C(M741_CAMFIT *fit, M741_FITVIEW *view);
void fn_1_1291C(M741_CAMFIT *fit, M741_CAMERA *cam);
void fn_1_129E4(M741_FITVIEW *view);
void fn_1_12A78(M741_FITVIEW *view, u16 bit);
void fn_1_12AF0(M741_FITVIEW *view, u16 bit);
M741_VECTOR *fn_1_12B48(M741_VECTOR *vec, s16 del);
M741_VECTOR *fn_1_12BA8(M741_VECTOR *vec, s16 del);
M741_CHARMODEL *fn_1_1477C(M741_CHARMODEL *chr, s32 charNo, s32 type);
M741_VECTOR *fn_1_14808(M741_VECTOR *vec, s16 del);
M741_VECTOR *fn_1_14868(M741_VECTOR *vec, s16 del);
M741_CHARMODEL *fn_1_148C0(M741_CHARMODEL *chr);
M741_CHARMODEL *fn_1_14918(M741_CHARMODEL *chr, s16 del);
void fn_1_14A2C(M741_CHARMODEL *chr, s16 id, s32 charNo);
void fn_1_14A70(M741_CHARMODEL *chr, u32 dataNum);
void fn_1_14B00(M741_CHARMODEL *chr, u32 *dataNum, s32 num);
void fn_1_14BB8(M741_CHARMODEL *chr, u32 dataNum, u32 attr);
void fn_1_14C88(M741_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr);
void fn_1_14D78(M741_CHARMODEL *chr, u32 dataNum, u16 attr);
void fn_1_14DB4(M741_CHARMODEL *chr, float time);
float fn_1_14DF0(M741_CHARMODEL *chr);
float fn_1_14E5C(M741_CHARMODEL *chr);
u8 fn_1_14E90(M741_CHARMODEL *chr);
u32 fn_1_14ED4(M741_CHARMODEL *chr);
void fn_1_14F10(M741_CHARMODEL *chr, u32 dataNum);
void fn_1_14F64(M741_CHARMODEL *chr);
void fn_1_14FAC(M741_CHARMODEL *chr);
u8 fn_1_14FF4(M741_CHARMOT *entry, u32 dataNum);
s16 fn_1_15008(M741_CHARMODEL *chr, u32 dataNum);
void fn_1_1519C(M741_CHARMOT *begin, M741_CHARMOT *end, M741_CHARMOTFUNC *func);
void fn_1_15214(M741_VECTOR *vec, M741_CHARMOT *pos, s32 num, M741_CHARMOT *value);
void *fn_1_1584C(M741_VECTOR *vec, s16 del);
void fn_1_158D8(M741_VECTOR *vec);
void fn_1_131E4(M741_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void fn_1_137D8(M741_VECTOR *vec, u32 num);
void fn_1_139FC(M741_VECTOR *vec);
void *fn_1_13A58(M741_VECTOR *vec, s16 del);
void fn_1_13AFC(M741_CAMERA *cam, M741_CAMQUAT *src);
void fn_1_13B9C(M741_CAMERA *cam, M741_CAMQUAT *dst);
void fn_1_13C00(M741_CAMERA *cam, M741_CAMQUAT *a, M741_CAMQUAT *b, float t);
void fn_1_13D10(M741_CAMERA *cam, M741_CAMERA *a, M741_CAMERA *b, float t);
M741_TAGPT *fn_1_13E80(M741_TAGPT *pt, s32 id);
M741_TAGPT *fn_1_13EF8(M741_TAGPT *pt, M741_TAGPT *src);
M741_TAGPT *fn_1_13F3C(M741_TAGPT *pt, float *v, s32 id);
M741_TAGPT *fn_1_13FD0(M741_TAGPT *pt, HuVecF *v, s32 id);
void fn_1_1406C(M741_TAGPT *pt, M741_TAGPT *src);
void fn_1_140D4(M741_TAGPT *pt, float *v);
void fn_1_140F8(M741_TAGPT *pt, HuVecF *v);
M741_TAGPT *fn_1_14114(M741_TAGPT *pt, s16 del);
void fn_1_14168(M741_VECTOR *out, s32 id);
void fn_1_14228(M741_VECTOR *out, s32 id);
void fn_1_142E8(M741_TAGPT *pt);
void fn_1_14308(M741_TAGPT *pt);
void fn_1_14344(M741_TAGPT *pt, s32 id);
void fn_1_14354(M741_TAGPT *pt);
void fn_1_14368(M741_TAGPT *pt);
void fn_1_1437C(M741_TAGPT *pt);
void fn_1_14390(M741_TAGPT *pt);
M741_CAMMOTION *fn_1_143A4(M741_CAMMOTION *cam, u32 dataNum, u16 camBit);
M741_CAMMOTION *fn_1_1443C(M741_CAMMOTION *cam, s16 del);
void fn_1_144CC(M741_CAMMOTION *cam, u16 camBit);
void fn_1_14558(M741_CAMMOTION *cam, u16 camBit);
void fn_1_145B4(M741_CAMMOTION *cam);
u8 fn_1_14608(M741_CAMMOTION *cam);
float fn_1_1463C(M741_CAMMOTION *cam);
void fn_1_146B4(M741_CAMMOTION *cam);
void fn_1_14714(M741_LISTENER *listener);
M741_CAMMOTION *fn_1_1471C(M741_LISTENER *listener, s16 del);
M741_MODEL *fn_1_14724(M741_MODEL *model, s16 del);
void fn_1_15934(void);
void fn_1_15938(void);
M741_DEBUGCAM *fn_1_1593C(M741_DEBUGCAM *dbg);
void fn_1_159A0(M741_DEBUGCAM *dbg, s32 a, s32 b);
M741_CAMERA *fn_1_159A4(M741_CAMERA *dst, M741_CAMERA *src);
M741_BROADCASTER *fn_1_15A04(M741_BROADCASTER *bc);
M741_EVQUEUE *fn_1_15ABC(M741_EVQUEUE *queue, s16 del);
M741_EVQUEUE *fn_1_15B24(M741_EVQUEUE *queue, s16 del);
M741_VECTOR *fn_1_15B84(M741_VECTOR *vec, s16 del);
M741_TREE *fn_1_15BDC(M741_TREE *map, s16 del);
M741_BROADCASTER *fn_1_15C60(M741_BROADCASTER *bc, s16 del);
void fn_1_15D2C(M741_TREE *map, s32 ch, void *value);
M741_CHPAIR *fn_1_15ED8(M741_CHPAIR *pair, s16 del);
M741_CHPAIR *fn_1_15F6C(M741_CHPAIR *pair, s16 del);
void fn_1_16000(M741_TREE *map, void *value);
void *fn_1_16090(void *owner);
void *fn_1_16164(void *owner, s16 del);
void fn_1_16268(void);
void fn_1_16338(M741_BROADCASTER *bc, M741_EVMSG *msg);
u8 fn_1_16500(M741_EVRECV *recv, M741_EVMSG *msg);
void fn_1_16540(M741_EVMSG *msg, float delay);
M741_EVRECV *fn_1_167BC(M741_EVRECV *recv);
M741_EVRECV *fn_1_167D8(M741_EVRECV *recv, s16 del);
void fn_1_168C4(M741_EVRECV *recv, s32 ch);
void fn_1_16918(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_16BDC(s32 ch, s32 p1, float delay);
M741_TREE *fn_1_16E94(M741_TREE *map, s16 del);
M741_SET *fn_1_16F10(M741_SET *set, s16 del);
u8 fn_1_16F8C(M741_SET *set, void **value);
void fn_1_17028(M741_CHNODE **result, M741_TREE *map, s32 *ch);
void fn_1_17134(M741_TREENODE **it);
void fn_1_171EC(M741_TREE *map, M741_CHNODE *node);
void *fn_1_179B4(void *tree);
void *fn_1_179BC(void *tree);
void *fn_1_179C0(void *tree);
void *fn_1_179C8(void *tree);
void fn_1_179CC(M741_INSRESULT *result, M741_TREE *map, void *pair);
void *fn_1_17B20(M741_TREE *map, u8 *comp, u8 *alloc);
void fn_1_17B60(M741_SET *set, M741_TREENODE *node);
void fn_1_17FC0(M741_INSRESULT *result, M741_SET *set, void **value);
M741_SET *fn_1_180FC(M741_SET *dst, M741_SET *src);
void *fn_1_18200(M741_SET *set, u8 *comp, u8 *alloc);
void fn_1_18240(M741_TREENODE **result, M741_SET *set, void **value);
M741_CHNODE *fn_1_18328(M741_TREE *map, M741_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M741_TREENODE *fn_1_18468(M741_SET *set, M741_TREENODE *parent, u8 left, u8 leftmost, void **value);
M741_TREENODE *fn_1_185B4(M741_SET *set, M741_TREENODE *src);
void fn_1_18CA4(u32 *parentColor, u8 red);
void fn_1_18CD0(M741_TREENODE *node, u8 red);
u8 fn_1_18CFC(M741_TREENODE *node);
void fn_1_18D2C(u32 *parentColor, M741_TREENODE *parent);
void fn_1_18D40(M741_SET *set, M741_TREENODE **it);
void fn_1_18E7C(M741_TREENODE *z, M741_TREENODE *root);
void *fn_1_19C5C(void *pair, s32 ch, M741_SET *set);
M741_SET *fn_1_19CB4(M741_SET *set, s16 del);
void *fn_1_19D38(void *owner, s16 del);
M741_EVRECV *fn_1_19D94(M741_EVRECV *recv, s16 del);
void fn_1_19DEC(void *alloc);
void fn_1_19DF0(void *alloc);
void fn_1_19DF4(void *alloc);
void fn_1_19DF8(void *alloc);
void fn_1_19DFC(void *alloc);
void fn_1_19E00(void *alloc, void *ptr);
void fn_1_19E28(void *alloc);
void fn_1_19E2C(void *alloc, void *ptr);
void fn_1_19E54(void *alloc, void *pair);
void fn_1_19E80(void *alloc, M741_CHPAIR *dst, M741_CHPAIR *src);
void *fn_1_19ED4(M741_CHPAIR *dst, M741_CHPAIR *src);
M741_SET *fn_1_19F20(M741_SET *dst, M741_SET *src);
void fn_1_19F5C(void *alloc, u32 *ptr, u32 *value);
void *fn_1_19F90(void *alloc, u32 num);
void *fn_1_19FF4(M741_VECTOR *vec, s16 del);
void fn_1_1A080(M741_VECTOR *vec);
void fn_1_1A0DC(M741_VECTOR *vec, M741_EVENT *first, M741_EVENT *last, u8 *alloc);
void fn_1_1A25C(M741_VECTOR *vec, M741_EVENT *pos, s32 num, M741_EVENT *value);
void fn_1_1A960(M741_EVQUEUE *queue);
void fn_1_1A9E4(M741_EVQUEUE *queue, M741_EVENT *event);
M741_EVQUEUE *fn_1_1AA78(M741_EVQUEUE *queue, u8 *comp, M741_VECTOR *src);
void fn_1_1AB5C(M741_EVENT *first, M741_EVENT *last, u8 *comp);
void fn_1_1AC84(M741_EVENT *first, M741_EVENT *last, u8 *comp);
void fn_1_1ADA8(M741_EVENT *first, M741_EVENT *last, u8 *comp);
void fn_1_1AF30(M741_EVENT *first, s32 len, s32 hole, M741_EVENT *value, u8 *comp);
void *fn_1_1B01C(void *a, void *b);
void fn_1_1B024(char *msg);
M741_LISTENER *fn_1_1B060(M741_LISTENER *obj, s32 eventId);
M741_LISTENER *fn_1_1B0E4(M741_LISTENER *obj, s16 del);
M741_LISTENER *fn_1_1B13C(M741_LISTENER *obj, s16 del);
M741_GOBJMAN *fn_1_1B1A8(M741_GOBJMAN *man);
M741_TREE *fn_1_1B234(M741_TREE *map, s16 del);
M741_GOBJMAN *fn_1_1B2B8(M741_GOBJMAN *man, s16 del);
void fn_1_1B4E4(M741_GOBJMAN *man, M741_LISTENER *obj);
void fn_1_1B5CC(M741_LINKNODE *node);
void fn_1_1B600(M741_GOBJMAN *man, M741_TREEPAIR *pair);
void fn_1_1B76C(void);
void fn_1_1B91C(s32 id, void (*func)(void));
void fn_1_1BA24(s32 id, void (*func)(void));
M741_LINKNODE *fn_1_1BB2C(s32 id);
s32 fn_1_1BBB8(s32 id);
void fn_1_1BCAC(s32 id, M741_VECTOR *out);
M741_TREE *fn_1_1BDDC(M741_TREE *map, s16 del);
M741_TREE *fn_1_1BE58(M741_TREE *map, s16 del);
M741_TREE *fn_1_1BEDC(M741_TREE *map, s16 del);
void fn_1_1BF58(M741_TREENODE **result, M741_TREE *map, s32 *key);
M741_TREEPAIR *fn_1_1C064(M741_TREE *map, s32 *key);
u8 fn_1_1C18C(M741_TREE *map, s32 *key);
void fn_1_1C2D0(M741_TREENODE **result, M741_TREE *map, s32 *key);
void fn_1_1C3DC(M741_TREE *map, M741_TREENODE *node);
void *fn_1_1C83C(void *tree);
void *fn_1_1C844(void *tree);
void fn_1_1C848(M741_INSRESULT *result, M741_TREE *map, M741_TREEPAIR *pair);
void fn_1_1C99C(M741_TREE *map, u8 *comp, u8 *alloc);
void fn_1_1C9DC(M741_TREE *map, M741_TREENODE *node);
void *fn_1_1CE3C(void *tree);
void *fn_1_1CE44(void *tree);
void fn_1_1CE48(M741_INSRESULT *result, M741_TREE *map, M741_TREEPAIR *pair);
void fn_1_1CF9C(M741_TREE *map, u8 *comp, u8 *alloc);
M741_TREENODE *fn_1_1CFDC(M741_TREE *map, M741_TREENODE *parent, u8 left, u8 leftmost, M741_TREEPAIR *pair);
M741_TREENODE *fn_1_1D144(M741_TREE *map, M741_TREENODE *parent, u8 left, u8 leftmost, M741_TREEPAIR *pair);
void fn_1_1D2AC(M741_TREE *map, M741_TREENODE **it);
void *fn_1_1D3E8(void *obj, s16 del);
void fn_1_1D444(M741_LINKNODE *list, void (*func)(M741_LINKNODE *));
M741_LINKNODE *fn_1_1D534(M741_LINKNODE *node, s16 del);
void fn_1_1D58C(void *alloc);
void fn_1_1D590(void *alloc);
void fn_1_1D594(void *alloc);
void fn_1_1D598(void *alloc);
void fn_1_1D59C(void *alloc, void *ptr);
void fn_1_1D5C4(void *alloc);
void fn_1_1D5C8(void *alloc, void *ptr);
void fn_1_1D5F0(void *alloc);
M741_MOTMODEL *fn_1_20D6C(M741_MOTMODEL *mm, u32 dataNum);
M741_VECTOR *fn_1_20DD8(M741_VECTOR *vec, s16 del);
M741_VECTOR *fn_1_20E38(M741_VECTOR *vec, s16 del);
M741_MOTMODEL *fn_1_20E90(M741_MOTMODEL *mm, M741_MODEL *src);
M741_MOTMODEL *fn_1_20EFC(M741_MOTMODEL *mm, s16 del);
void fn_1_20F88(M741_MOTMODEL *mm, u32 dataNum);
void fn_1_21024(M741_MOTMODEL *mm, u32 *list, s32 num);
void fn_1_210E8(M741_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_211DC(M741_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr);
void fn_1_212F0(M741_MOTMODEL *mm, u32 dataNum);
void fn_1_21368(M741_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_21438(M741_MOTMODEL *mm, u32 dataNum, u16 attr);
u8 fn_1_21474(M741_MOTMODEL *mm);
u8 fn_1_214B8(M741_MOTENT *ent, u32 dataNum);
s16 fn_1_214CC(M741_MOTMODEL *mm, u32 dataNum);
void fn_1_21648(M741_VECTOR *vec, M741_MOTENT *pos, u32 num, M741_MOTENT *value);
M741_VECTOR *fn_1_21C80(M741_VECTOR *vec, s16 del);
void fn_1_21D0C(M741_VECTOR *vec);
M741_PLAYER *fn_1_23068(M741_PLAYER *player, s32 playerNo, s32 type);
M741_PLAYER *fn_1_230D0(M741_PLAYER *player, s16 del);
void fn_1_23128(M741_PLAYER *player, s32 playerNo);
s32 fn_1_23130(M741_PLAYER *player);
s16 fn_1_23198(M741_PLAYER *player);
s16 fn_1_231B4(M741_PLAYER *player);
u8 fn_1_231D0(M741_PLAYER *player);
s16 fn_1_231FC(M741_PLAYER *player);
void fn_1_23218(M741_PLAYER *player, s32 kind, s16 time);
BOOL fn_1_232E8(void);
M741_VECTOR *fn_1_234A0(M741_VECTOR *vec, s16 del);
M741_VECTOR *fn_1_23534(M741_VECTOR *vec, s16 del);
u16 fn_1_235C0(M741_PLAYER *player);
u16 fn_1_23670(M741_PLAYER *player);
u16 fn_1_23720(M741_PLAYER *player);
float fn_1_237D0(M741_PLAYER *player);
float fn_1_23898(M741_PLAYER *player);
float fn_1_23960(M741_PLAYER *player);
float fn_1_23A28(M741_PLAYER *player);
float fn_1_23AF0(M741_PLAYER *player);
float fn_1_23BB8(M741_PLAYER *player);
u8 fn_1_23C80(M741_PLAYER *player);
u8 fn_1_23D2C(M741_PLAYER *player);
u8 fn_1_23DD8(M741_PLAYER *player);
u16 fn_1_23E84(M741_PLAYER *player);
u16 fn_1_23F30(M741_PLAYER *player);
float fn_1_23FDC(M741_PLAYER *player);
void fn_1_2402C(u8 on);
M741_VECTOR *fn_1_2403C(M741_VECTOR *vec, s16 del);
void fn_1_240C0(M741_VECTOR *vec, u32 num, u16 *value);
void fn_1_241BC(M741_VECTOR *vec, s16 *pos, s32 num, s16 *value);
void fn_1_1D5F4(M741_LINKNODE *node);
M741_LINKNODE *fn_1_1D600(M741_LINKNODE *node, s16 del);
void fn_1_1D664(M741_LINKNODE *node);
void fn_1_1D688(M741_LINKNODE *node, M741_LINKNODE *head);
void fn_1_1D6B8(M741_LINKNODE *node, M741_LINKNODE *head);
void fn_1_1D6E8(M741_LINKNODE *src, M741_LINKNODE *dst);
void fn_1_1D770(M741_LINKNODE *list, u8 (*comp)(M741_LINKNODE *, M741_LINKNODE *));
M741_LINKNODE *fn_1_1D828(u8 (*comp)(M741_LINKNODE *, M741_LINKNODE *), M741_LINKNODE *list);
M741_LINKNODE *fn_1_1DED0(M741_LINKNODE **list);
M741_LINKNODE *fn_1_1DF24(u8 (*comp)(M741_LINKNODE *, M741_LINKNODE *), M741_LINKNODE *a, M741_LINKNODE *b);
M741_MGCORE *fn_1_1E35C(M741_MGCORE *core);
M741_MGCORE *fn_1_1E3E0(M741_MGCORE *core, s16 del);
void fn_1_1E4E8(M741_MGCORE *core, s32 objMax, s32 prio);
void fn_1_1E56C(M741_MGCORE *core);
void fn_1_1E5D4(void);
void fn_1_1E5E8(OMOBJ *obj);
u8 fn_1_1E68C(M741_MGCORE *core);
void fn_1_1E6F8(OMOBJ *obj);
void fn_1_1E7F4(s32 player);
BOOL fn_1_1E868(s32 player);
void fn_1_1E8DC(void);
void fn_1_1E93C(void);
u8 fn_1_1E99C(void);
void fn_1_1EA18(void);
void fn_1_1EBF8(s32 mes);
void fn_1_1EC78(void);
void fn_1_1ECA4(void);
void fn_1_1ECD0(void);
void fn_1_1ECF4(void);
void fn_1_1ECF8(M741_THREAD *thread);
void fn_1_1ED58(M741_THREAD *thread);
void *fn_1_1EDB8(void *obj, s16 del);
void fn_1_1EE14(void);
void fn_1_1EE94(M741_MGCORE *core);
void fn_1_1F0B4(M741_MODEL *model);
M741_MODEL *fn_1_1F130(M741_MODEL *model, void *data);
M741_MODEL *fn_1_1F1CC(M741_MODEL *model, u32 dataNum);
void fn_1_1F210(M741_MODEL *model, u32 dataNum);
M741_MODEL *fn_1_1F2B0(M741_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_1F34C(s32 type);
M741_MODEL *fn_1_1F3B8(M741_MODEL *model, s32 charNo, s32 type);
M741_MODEL *fn_1_1F4CC(M741_MODEL *model, M741_MODEL *src);
M741_MODEL *fn_1_1F57C(M741_MODEL *model, M741_MODEL *src);
void fn_1_1F630(M741_MODEL *model, s16 id);
void fn_1_1F678(M741_MODEL *model, u32 attr);
void fn_1_1F6B0(M741_MODEL *model, u32 attr);
u32 fn_1_1F6E8(M741_MODEL *model);
void fn_1_1F71C(M741_MODEL *model, M741_XFORMOBJ *obj);
void fn_1_1F798(M741_MODEL *model, HuVecF *pos);
void fn_1_1F7E0(M741_MODEL *model, HuVecF *pos);
void fn_1_1F828(M741_MODEL *model, HuVecF *rot);
void fn_1_1F870(M741_MODEL *model, HuVecF *rot);
void fn_1_1F8B8(M741_MODEL *model, float rotY);
float fn_1_1F908(M741_MODEL *model);
void fn_1_1F944(M741_MODEL *model, HuVecF *scale);
void fn_1_1F98C(M741_MODEL *model, float scale);
void fn_1_1F9D4(M741_MODEL *model, float tpLvl);
void fn_1_1FA0C(M741_MODEL *model, s16 layer);
void fn_1_1FA44(M741_MODEL *model, u16 camBit);
u8 fn_1_1FA7C(M741_MODEL *model, u16 camBit);
s16 fn_1_1FAC8(M741_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
s32 fn_1_1FB30(M741_MODEL *model, u8 dynamic);
void fn_1_1FB74(M741_MODEL *model, HuVecF *amb);
void fn_1_1FBB8(M741_MODEL *model, void *hookData);
MtxPtr fn_1_1FBD8(M741_MODEL *model);
void fn_1_1FBF8(M741_MODEL *model, Mtx mtx);
void fn_1_1FC60(M741_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_1FCA4(M741_MODEL *model, char *objName);
void fn_1_1FCF0(M741_MODEL *model, M741_VECTOR *out);
void fn_1_1FD9C(M741_MODEL *model, M741_VECTOR *out, char *exclude);
M741_VECTOR *fn_1_1FE34(M741_VECTOR *vec, s16 del);
M741_VECTOR *fn_1_1FEC8(M741_VECTOR *vec, s16 del);
void fn_1_1FF54(M741_MODEL *model, M741_VECTOR *out, M741_VECTOR *exclude);
void fn_1_200D0(M741_MODEL *model);
void fn_1_20100(M741_MODEL *model, char *objName);
void fn_1_20164(M741_MODEL *model, char *objName);
void fn_1_201C8(M741_MODEL *model);
void fn_1_201F8(M741_MODEL *model);
void fn_1_20228(M741_MODEL *model, char *objName);
void fn_1_20260(M741_MODEL *model);
void fn_1_20290(M741_MODEL *model, char *objName);
void fn_1_202F4(M741_MODEL *model, char *objName);
void fn_1_20354(M741_MODEL *model, char *objName);
void fn_1_203B4(M741_MODEL *model, char *objName);
void fn_1_20448(M741_MODEL *model, char *objName);
HuVecF *fn_1_204DC(M741_MODEL *model, char *objName, HuVecF *pos);
void fn_1_2052C(M741_MODEL *model, float time);
void fn_1_20564(M741_MODEL *model, float time);
void fn_1_2059C(M741_MODEL *model, float time);
void fn_1_205D4(M741_MODEL *model, float start, float end);
float fn_1_2064C(M741_MODEL *model);
float fn_1_206D0(M741_MODEL *model);
float fn_1_20704(M741_MODEL *model);
float fn_1_20738(M741_MODEL *model);
float fn_1_2076C(M741_MODEL *model);
float fn_1_207A0(M741_MODEL *model);
void fn_1_207D4(M741_MODEL *model, float speed, u8 perSecond);
void fn_1_208DC(M741_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_2097C(M741_MODEL *model);
u8 fn_1_209E4(M741_MODEL *model);
u8 fn_1_20B0C(M741_MODEL *model);
void fn_1_20B50(M741_MODEL *model);
void fn_1_20B80(M741_MODEL *model);
void fn_1_20BB0(M741_MODEL *model, char *objName, u32 attr);
void fn_1_20BF0(M741_MODEL *model, char *objName, s16 hookId);
void fn_1_20C30(M741_MODEL *model);
void fn_1_20C60(M741_MODEL *model, char *objName, s16 id);
void fn_1_20CB4(void);
void fn_1_20CC8(void);
void fn_1_21D68(M741_MT *mt, u32 seed);
void fn_1_21DDC(M741_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_21FA0(M741_MT *mt);
s32 fn_1_2212C(M741_MT *mt);
float fn_1_222C4(M741_MT *mt);
float fn_1_22488(M741_MT *mt);
float fn_1_2264C(M741_MT *mt);
double fn_1_22820(M741_MT *mt);
float fn_1_22B98(M741_MT *mt);
void fn_1_2456C(u32 seed);
s32 fn_1_2459C(void);
s32 fn_1_245C4(s32 max);
float fn_1_24620(void);
float fn_1_24648(float max);
float fn_1_24680(float min, float max);
void fn_1_246D0(void);
HuVecF *fn_1_25140(HuVecF *dir, HuVecF *up);
float fn_1_251DC(HuVecF *eye, HuVecF *dir, HuVecF *target, float half, float ang);
void fn_1_25280(s16 bit, HuVecF *dir, HuVecF *target, float w, float h, float fov);
M741_SHADOW *fn_1_254EC(M741_SHADOW *shadow, u16 bits, HuVecF *dir, float fov);
M741_SHADOW *fn_1_25704(M741_SHADOW *shadow, s16 del);
void fn_1_25798(M741_SHADOW *shadow);
void fn_1_257AC(M741_SHADOW *shadow);
void fn_1_257C0(M741_SHADOW *shadow, u8 half);
void fn_1_2581C(M741_SHADOW *shadow, GXColor *col);
void fn_1_258AC(M741_SHADOW *shadow, u8 r, u8 g, u8 b, u8 a);
void fn_1_25940(M741_SHADOW *shadow, float lvl);
void fn_1_2597C(M741_SHADOW *shadow, HuVecF *dir);
void fn_1_259B0(M741_SHADOW *shadow, M741_VECTOR *src, u16 mask);
void fn_1_25B50(M741_SHADOW *shadow, u32 point, u16 mask);
void fn_1_25C00(M741_SHADOW *shadow, u32 id, u16 mask);
void fn_1_25CB8(M741_SHADOW *shadow, M741_VECTOR *ids, u16 mask);
void fn_1_25D64(M741_SHADOW *shadow, u32 id, u16 mask);
void fn_1_25E28(M741_SHADOW *shadow, M741_VECTOR *ids, u16 mask);
void fn_1_25FC8(M741_SHADOW *shadow);
void fn_1_263A4(void *unused);
M741_VECTOR *fn_1_263A8(M741_VECTOR *vec);
M741_VECTOR *fn_1_2646C(M741_VECTOR *vec);
void fn_1_26528(M741_VECTOR *vec, u32 *pos, M741_ITER *first, M741_ITER *last, u8 *tag);
void fn_1_26A20(M741_VECTOR *vec, u32 *pos, M741_ITER *first, M741_ITER *last, u8 *tag);
M741_VECTOR *fn_1_26F18(M741_VECTOR *vec, M741_VECTOR *src);
void fn_1_26F94(M741_VECTOR *vec, u32 *first, u32 *last, u8 *tag);
M741_SCOREBOX *fn_1_27130(M741_SCOREBOX *box, s32 w, s32 h);
M741_SCOREBOX *fn_1_271EC(M741_SCOREBOX *box, s32 w, s32 unused, s32 charNo);
M741_SCOREBOX *fn_1_272A0(M741_SCOREBOX *box, s32 w, s32 unused, u8 *charTbl, s32 num);
void fn_1_27384(M741_SCOREBOX *box);
M741_SCOREBOX *fn_1_2741C(M741_SCOREBOX *box, s16 del);
float fn_1_27480(M741_SCOREBOX *box);
float fn_1_27488(M741_SCOREBOX *box);
float fn_1_27554(M741_SCOREBOX *box);
s32 fn_1_275AC(M741_SCOREBOX *box);
void fn_1_2761C(M741_SCOREBOX *box, float x, float y);
void fn_1_27870(M741_SCOREBOX *box, s32 x0, s32 x1, s32 y0, s32 y1);
void fn_1_278D8(M741_SCOREBOX *box, s32 x);
void fn_1_27914(M741_SCOREBOX *box, s32 x);
void fn_1_27954(M741_SCOREBOX *box, s32 y);
void fn_1_27994(M741_SCOREBOX *box, s32 y);
void fn_1_279D4(M741_SCOREBOX *box, s32 charNo);
void fn_1_27A14(M741_SCOREBOX *box, float tpLvl);
void fn_1_27B2C(void);
s32 fn_1_27B30(void);
M741_THREAD *fn_1_27B54(M741_THREAD *th, u32 stackSize);
M741_THREAD *fn_1_27BD0(M741_THREAD *th, s16 del);
u8 fn_1_27C34(M741_THREAD *th);
s32 fn_1_27C7C(M741_THREAD *th, s32 value);
s32 fn_1_27D00(M741_THREAD *th, s32 value);
void *fn_1_27D60(void *arg);
M741_OSTHREAD *fn_1_27DBC(M741_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M741_OSTHREAD *fn_1_27E44(M741_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_27EC0(M741_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M741_OSTHREAD *fn_1_27F84(M741_OSTHREAD *th, s16 del);
u32 fn_1_2809C(M741_OSTHREAD *th);
BOOL fn_1_2813C(u32 *stack, s32 mode);
void fn_1_281B0(u32 *stack, u32 words);
M741_TIMER *fn_1_281FC(M741_TIMER *timer, s32 type);
M741_TIMER *fn_1_28294(M741_TIMER *timer, s16 del);
void fn_1_282E8(M741_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime);
s32 fn_1_28330(M741_TIMER *timer);
void fn_1_28360(M741_TIMER *timer, float x, float y);
void fn_1_283A0(M741_TIMER *timer, s32 x, s32 y);
void fn_1_28450(M741_TIMER *timer, float *x, float *y);
void fn_1_28490(M741_TIMER *timer, s32 offType);
void fn_1_28514(M741_TIMER *timer);
void fn_1_28544(M741_TIMER *timer);
void fn_1_28570(M741_TIMER *timer);
void fn_1_285A0(M741_TIMER *timer);
u8 fn_1_285DC(M741_TIMER *timer);
void fn_1_2861C(M741_TIMER *timer, s32 recordTime);
void fn_1_28668(M741_TIMER *timer, u8 r, u8 g, u8 b);

/* Grafted from m727's library (event list, angle helpers, vectors). */
void fn_1_12C00(M741_VECTOR *vec, s32 num, void *value);
void fn_1_12CF8(M741_VECTOR *vec, u32 *pos, s32 num, u32 *value);
void fn_1_130B0(M741_VECTOR *vec, u32 num);
void fn_1_1DFD0(s32 ch);
BOOL fn_1_1E068(void);
void fn_1_1E0F4(void);
void fn_1_1E164(void);
s32 fn_1_1E22C(void);
void fn_1_1E23C(void);
float fn_1_1EE98(float a, float b);
float fn_1_1EF50(float a, float b, float max);
char **fn_1_20CDC(M741_VECTOR *vec, char **pos);

#endif
