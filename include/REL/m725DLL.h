#ifndef M708DLL_H
#define M708DLL_H

/*
 * m702 is the first of the C++ "engine" minigames (heap.cpp, new.cpp, camera.cpp ...
 * game_object.cpp, minigame_core.cpp, mt19937.cpp, sphere.cpp, thread.cpp: the RCS Id of each
 * file sits at the start of its .rodata). lib.c holds that shared engine library, which is
 * the same code in m702, m748, m782 and the other engine RELs. As in the other C++ RELs,
 * this port is C: methods take their object as an explicit first argument.
 */

#include "REL/nomath.h"
double tan(double x); /* nomath.h leaves tan out; without this MWCC calls it as an int function */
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

/* 3D sound: screen layout per camera and distance volume. */
typedef struct M725_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M725_PANINFO;

typedef struct M725_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M725_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M725_FILE_s {
    u8 data[0x50];
} M725_FILE;
extern M725_FILE __files[];
#define M725_STDERR (&__files[2])
int fprintf(M725_FILE *file, const char *fmt, ...);
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, s32 wrapS, s32 wrapT, s32 filter);

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M725_TREENODE_s {
    struct M725_TREENODE_s *left; /* 0x00 */
    struct M725_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M725_TREENODE;

typedef struct M725_TREE_s {
    u32 size; /* 0x00 */
    M725_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M725_TREENODE *leftmost; /* 0x0C */
} M725_TREE;

typedef struct M725_TREEPAIR_s {
    u32 key;
    void *value;
} M725_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M725_MEMBLOCK_s {
    struct M725_MEMBLOCK_s *next; /* 0x00 */
    struct M725_MEMBLOCK_s *prev; /* 0x04 */
    struct M725_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x10];
} M725_MEMBLOCK;

typedef struct M725_MEMMAN_s {
    M725_MEMBLOCK *freeList; /* 0x00 */
    M725_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M725_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M725_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M725_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M725_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M725_VECTOR;

/* A tagged point or direction (x, y, z, w) on a global list; two flags pick
   which lookups find it. Size 0x1C. */
typedef struct M725_TAGPT_s {
    float v[4]; /* 0x00 */
    s32 id : 30; /* 0x10 */
    u8 flagA : 1; /* 0x14 */
    u8 flagB : 1;
    struct M725_TAGPT_s *next; /* 0x18 */
} M725_TAGPT;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M725_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M725_FITVIEW;

typedef struct M725_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M725_FITTARGET;

typedef struct M725_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M725_VECTOR pts; /* 0x34: HuVecF */
    M725_VECTOR rad; /* 0x40: float */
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
} M725_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M725_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M725_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M725_SET_s {
    u32 size; /* 0x00 */
    M725_TREENODE *root; /* 0x04: the header node's left */
    M725_TREENODE *leftmost; /* 0x08 */
} M725_SET;

typedef struct M725_CHNODE_s {
    struct M725_CHNODE_s *left; /* 0x00 */
    struct M725_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    s32 ch; /* 0x0C */
    M725_SET set; /* 0x10 */
} M725_CHNODE;

typedef struct M725_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M725_EVMSG;

typedef struct M725_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M725_EVENT;

typedef struct M725_EVQUEUE_s {
    M725_VECTOR events; /* 0x00: M725_EVENT */
    u8 comp; /* 0x0C */
} M725_EVQUEUE;

typedef struct M725_BROADCASTER_s {
    M725_TREE channels; /* 0x00 */
    M725_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M725_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M725_EVRECV_s {
    void **vtbl;
} M725_EVRECV;

typedef struct M725_EVFUNC_s {
    u8 (*func)(M725_EVRECV *recv, M725_EVMSG *msg);
    M725_EVMSG *msg;
} M725_EVFUNC;

typedef struct M725_INSRESULT_s {
    void *node;
    u8 inserted;
} M725_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M725_CHPAIR_s {
    s32 ch;
    M725_SET set;
} M725_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M725_DEBUGCAM_s {
    M725_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M725_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M725_LINKNODE_s {
    struct M725_LINKNODE_s *prev; /* 0x00 */
    struct M725_LINKNODE_s *next; /* 0x04 */
} M725_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M725_LISTENER_s {
    M725_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M725_LISTENER;

/* scene_shadow.cpp: one Hu3D multi-shadow per set bit, framed around the tagged points it should cover. */
typedef struct M725_SHADOW_s {
    M725_LISTENER listener; /* 0x00 */
    M725_FITVIEW fit; /* 0x10 */
    u16 bits; /* 0x34: shadow cameras */
    u8 useTags : 1; /* 0x36 */
    HuVecF dir; /* 0x38: light direction */
    M725_VECTOR tags[16]; /* 0x44: tag ids to frame, per camera */
    M725_VECTOR points[16]; /* 0x104: extra M725_TAGPT pointers for the next update */
} M725_SHADOW; /* 0x1C4 */

/* An iterator passed by value (the second word is unused). */
typedef struct M725_ITER_s {
    u32 *p;
    u32 pad;
} M725_ITER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M725_GOBJMAN_s {
    M725_TREE lists; /* 0x00: map<s32, M725_LINKNODE *> */
    M725_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M725_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M725_GOBJMAN;

/* minigame_core.cpp: the minigame's main object. vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M725_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M725_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M725_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M725_MT;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M725_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} OSSemaphore;
void OSInitSemaphore(OSSemaphore *sem, s32 count);
s32 OSWaitSemaphore(OSSemaphore *sem);
s32 OSSignalSemaphore(OSSemaphore *sem);

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M725_OSTHREAD_s {
    OSThread thread; /* 0x000: 0x310 in this SDK's header, 0x318 in the game's */
    u32 threadPad[2]; /* 0x310 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M725_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M725_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M725_OSTHREAD os; /* 0x008 */
    OSSemaphore sem; /* 0x328 */
    s32 value; /* 0x334 */
} M725_THREAD;

/* A loaded joint motion: its data number and Hu3D motion id. */
typedef struct M725_MOTENT_s {
    u32 dataNum; /* 0x00 */
    s16 motId; /* 0x04 */
} M725_MOTENT;

/* timer.cpp: a minigame timer. */
typedef struct M725_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M725_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M725_MODEL_s {
    s16 id; /* 0x00 */
} M725_MODEL;

/* A model with the joint motions loaded for it (vector of M725_MOTENT at 0x4). */
typedef struct M725_MOTMODEL_s {
    M725_MODEL model; /* 0x00 */
    M725_VECTOR mots; /* 0x04 */
} M725_MOTMODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M725_HOOKOBJ_s {
    M725_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M725_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's applies it to a model). */
typedef struct M725_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M725_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M725_CAMMOTION_s {
    M725_MODEL model; /* 0x00 */
    M725_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M725_CAMMOTION;

typedef struct M725_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M725_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M725_CHARMODEL_s {
    M725_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M725_VECTOR motions; /* 0x08: M725_CHARMOT */
} M725_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M725_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M725_CHARMODEL chr; /* 0x04 */
} M725_PLAYER;

typedef struct M725_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M725_CHARMOTFUNC;

/* __register_global_object chain entry. */
typedef struct M725_DTORLINK_s {
    struct M725_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M725_DTORLINK;



/* scorebox.cpp: a player's score box. */
typedef struct M725_SCOREBOX_s {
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
} M725_SCOREBOX;

/* An eased value: max frames from from to to (sub2.cpp). */
typedef struct M725_EASE_s {
    s32 max; /* 0x00 */
    s32 count; /* 0x04 */
    float cur; /* 0x08 */
    float from; /* 0x0C */
    float to; /* 0x10 */
} M725_EASE;

/* A 2D sprite drawn by the sprite manager (0x50, sub2.cpp), sorted by prio. */
typedef struct M725_SPR2D_s {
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
    M725_EASE fade; /* 0x3C */
} M725_SPR2D;

/* The sprite manager (0x14, its global): draws every M725_SPR2D in a sprite group's function. */
typedef struct M725_SPRMAN_s {
    M725_LISTENER listener; /* 0x00 */
    s16 grp; /* 0x10 */
    u8 pad12[2];
} M725_SPRMAN;

typedef BOOL (*M725_SPRLESS)(M725_SPR2D *a, M725_SPR2D *b);

/* A row of icons on a score box (0x50, sub1.cpp): each icon is a pair of sprites. */
typedef struct M725_ICON_s {
    M725_SPR2D spr[2]; /* 0x00 */
} M725_ICON;

typedef struct M725_ICONROW_s {
    M725_LISTENER listener; /* 0x00 */
    M725_SCOREBOX box; /* 0x10 */
    M725_VECTOR icons; /* 0x3C: vector<M725_ICON> */
    s32 num; /* 0x48 */
    s32 value; /* 0x4C: icons lit */
} M725_ICONROW;

/* ---- The game (game.c) ---- */

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M725_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M725_PTMF;

void fn_1_1D7B4(M725_VECTOR *vec, s32 num, void *value);
void fn_1_1D8AC(M725_VECTOR *vec, u32 num);
float fn_1_111C(float sec);
void fn_1_31460(M725_EASE *ease, float to, s32 num);
float fn_1_314D8(M725_EASE *ease);
/* Game and post functions the library calls (m779 names 22214, 2811C, 282F0, 11B8, 22C0, 7EE4). */
char **fn_1_2A0AC(M725_VECTOR *vec, char **pos);
double fn_1_247C(double sec);
s32 fn_1_23F8(s32 sec);
void fn_1_353C(M725_VECTOR *vec, u32 *pos, s32 num, u32 *value);
/* Game and post functions the library calls (m777 names: 2D58, 2CC, 380, 247A0, 24974). */
HU3D_CAMERA *fn_1_1746C(u16 mask);
M725_PANINFO *fn_1_174D0(u16 mask);
float fn_1_17534(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M725_PANINFO *info);
s32 fn_1_17688(float dist);
s16 fn_1_1777C(HuVecF *screen, M725_PANINFO *info);
s32 fn_1_1786C(s32 seNo);
void fn_1_17894(s32 seNo);
void fn_1_178BC(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_178E8(void);
void fn_1_178EC(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_1794C(s32 layout);
s32 fn_1_17D74(u16 camMask, HuVecF *pos);
s16 fn_1_17EF8(u16 mask, HuVecF *pos);
void fn_1_18190(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_18570(u16 mask, s32 seId, HuVecF *pos);
void fn_1_18830(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_18AF8(u16 mask, s32 seId, HuVecF *pos);
void fn_1_18EF0(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_192F0(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_195C0(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_19880(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_19A20(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_19BB8(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_1A004(s32 seNo, s16 pitch);
M725_TREE *fn_1_1A03C(void);
M725_TREE *fn_1_1A0BC(M725_TREE *tree, s16 del);
void fn_1_1A140(void);
ANIMDATA *fn_1_1A1DC(u32 dataNum);
M725_TREE *fn_1_1A29C(void);
void fn_1_1A31C(void);
void fn_1_1A3B8(u32 *dataNum, s32 num);
ANIMDATA *fn_1_1A4A8(u32 dataNum);
void fn_1_1A584(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M725_TREE *fn_1_1A6CC(M725_TREE *tree, s16 del);
M725_TREEPAIR *fn_1_1A748(M725_TREE *tree, u32 *key);
void fn_1_1A870(M725_TREENODE **result, M725_TREE *tree, u32 *key);
void fn_1_1A97C(M725_TREE *tree, M725_TREENODE *node);
void *fn_1_1ADDC(M725_TREE *tree);
void *fn_1_1ADE4(M725_TREE *tree);
M725_TREE *fn_1_1ADE8(M725_TREE *tree, u8 *comp, u8 *alloc);
M725_TREENODE *fn_1_1AE28(M725_TREE *tree, M725_TREENODE *parent, u8 left, u8 leftmost, M725_TREEPAIR *pair);
void fn_1_1AF90(M725_TREENODE *x, M725_TREENODE *root);
void fn_1_1B3D0(M725_TREENODE *x, M725_TREENODE **root);
void fn_1_1B498(M725_TREENODE *x, M725_TREENODE **root);
M725_TREE *fn_1_1B560(M725_TREE *tree, s16 del);
void fn_1_1B5BC(void *alloc);
void fn_1_1B5C0(M725_TREE *tree);
void fn_1_1B5C4(void *alloc, M725_TREENODE *node, s32 num);
void fn_1_1B5EC(void *alloc, void *pair);
void *fn_1_1B5F0(s32 size);
void fn_1_1B674(void);
void fn_1_1B740(void *obj, void (*dtor)(void *, s32), M725_DTORLINK *link);
void fn_1_1B768(void);
asm s32 fn_1_1B7C8(register void *ptmf);
asm s32 fn_1_1B7F8(register void *a, register void *b);
asm void fn_1_1B834(void);
asm void fn_1_1B868(void);
asm void fn_1_1B89C(void);
asm void fn_1_1B8C4(void);
asm void *fn_1_1B8EC(register s32 offset, register void *src, register void *dst);
void *fn_1_1B910(u32 size);
void *fn_1_1B990(u32 size);
void fn_1_1BA10(void *ptr);
void fn_1_1BA74(void *ptr);
void *fn_1_1BAD8(M725_MEMMAN *man, M725_MEMBLOCK *block, s32 size);
M725_MEMMAN *fn_1_1BB6C(void *buf, s32 size);
void fn_1_1BBBC(M725_MEMMAN *man, void *ptr);
void fn_1_1BCA0(M725_MEMMAN *man, M725_MEMBLOCK *block);
void fn_1_1BCE4(M725_MEMMAN *man, void *start, s32 size);
void *fn_1_1BD5C(M725_MEMMAN *man, u32 size);
M725_MEMBLOCK *fn_1_1BDC4(M725_MEMMAN *man, u32 size);
void fn_1_1BE1C(M725_CAMERA *cam, float pitch, float yaw);
void fn_1_1BEE0(M725_CAMERA *cam, float pitch);
void fn_1_1C138(M725_CAMERA *cam, float roll);
void fn_1_1C1A4(M725_CAMERA *cam);
void fn_1_1C200(M725_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_1C2A8(M725_CAMERA *cam, Mtx out);
void fn_1_1C2FC(M725_CAMERA *cam, HuVecF *ofs);
void fn_1_1C364(M725_CAMERA *cam, HuVecF *ofs);
void fn_1_1C3B8(M725_CAMERA *cam);
void fn_1_1C44C(M725_CAMERA *cam, HuVecF *pos);
void fn_1_1C4B8(M725_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_1C570(M725_CAMERA *cam, u16 bit);
void fn_1_1C5B0(M725_CAMERA *cam, u16 bit);
void fn_1_1C5F0(M725_CAMERA *cam);
float fn_1_1C628(M725_CAMERA *cam, M725_FITVIEW *view, M725_VECTOR *targets);
M725_CAMFIT *fn_1_1C6F4(M725_CAMFIT *fit, s16 del);
M725_VECTOR *fn_1_1C7C0(M725_VECTOR *vec, s16 del);
M725_VECTOR *fn_1_1C854(M725_VECTOR *vec, s16 del);
float fn_1_1C8E0(M725_CAMERA *cam, M725_FITVIEW *view, M725_FITTARGET *target);
M725_VECTOR *fn_1_2E28(M725_VECTOR *vec, s16 del);
void fn_1_1CA1C(M725_CAMFIT *fit, M725_CAMERA *cam, M725_FITVIEW *view, M725_VECTOR *targets);
s32 fn_1_1CAAC(M725_CAMFIT *fit, M725_CAMERA *cam, M725_VECTOR *targets);
void fn_1_1CC74(M725_CAMFIT *fit, M725_FITVIEW *view);
void fn_1_1CE14(M725_CAMFIT *fit);
void fn_1_1D0EC(M725_CAMFIT *fit);
void fn_1_1D1C0(M725_CAMFIT *fit, M725_FITVIEW *view);
void fn_1_1D4D0(M725_CAMFIT *fit, M725_CAMERA *cam);
void fn_1_1D598(M725_FITVIEW *view);
void fn_1_1D62C(M725_FITVIEW *view, u16 bit);
void fn_1_1D6A4(M725_FITVIEW *view, u16 bit);
M725_VECTOR *fn_1_1D6FC(M725_VECTOR *vec, s16 del);
M725_VECTOR *fn_1_1D75C(M725_VECTOR *vec, s16 del);
void fn_1_1D9E0(M725_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void fn_1_1DFD4(M725_VECTOR *vec, u32 num);
void fn_1_1E1F8(M725_VECTOR *vec);
void *fn_1_1E254(M725_VECTOR *vec, s16 del);
void fn_1_1E2F8(M725_CAMERA *cam, M725_CAMQUAT *src);
void fn_1_1E398(M725_CAMERA *cam, M725_CAMQUAT *dst);
void fn_1_1E3FC(M725_CAMERA *cam, M725_CAMQUAT *a, M725_CAMQUAT *b, float t);
void fn_1_1E50C(M725_CAMERA *cam, M725_CAMERA *a, M725_CAMERA *b, float t);
M725_TAGPT *fn_1_1E67C(M725_TAGPT *pt, s32 id);
M725_TAGPT *fn_1_1E6F4(M725_TAGPT *pt, M725_TAGPT *src);
M725_TAGPT *fn_1_1E738(M725_TAGPT *pt, float *v, s32 id);
M725_TAGPT *fn_1_1E7CC(M725_TAGPT *pt, HuVecF *v, s32 id);
void fn_1_1E868(M725_TAGPT *pt, M725_TAGPT *src);
void fn_1_1E8D0(M725_TAGPT *pt, float *v);
void fn_1_1E8F4(M725_TAGPT *pt, HuVecF *v);
M725_TAGPT *fn_1_1E910(M725_TAGPT *pt, s16 del);
void fn_1_1E964(M725_VECTOR *out, s32 id);
void fn_1_1EA24(M725_VECTOR *out, s32 id);
void fn_1_1EAE4(M725_TAGPT *pt);
void fn_1_1EB04(M725_TAGPT *pt);
void fn_1_1EB40(M725_TAGPT *pt, s32 id);
void fn_1_1EB50(M725_TAGPT *pt);
void fn_1_1EB64(M725_TAGPT *pt);
void fn_1_1EB78(M725_TAGPT *pt);
void fn_1_1EB8C(M725_TAGPT *pt);
M725_CAMMOTION *fn_1_1EBA0(M725_CAMMOTION *cam, u32 dataNum, u16 camBit);
M725_CAMMOTION *fn_1_1EC38(M725_CAMMOTION *cam, s16 del);
void fn_1_1ECC8(M725_CAMMOTION *cam, u16 camBit);
void fn_1_1ED54(M725_CAMMOTION *cam, u16 camBit);
void fn_1_1EDB0(M725_CAMMOTION *cam);
u8 fn_1_1EE04(M725_CAMMOTION *cam);
float fn_1_1EE38(M725_CAMMOTION *cam);
void fn_1_1EEB0(M725_CAMMOTION *cam);
void fn_1_1EF10(M725_LISTENER *listener);
M725_CAMMOTION *fn_1_1EF18(M725_LISTENER *listener, s16 del);
M725_MODEL *fn_1_1EF20(M725_MODEL *model, s16 del);
void fn_1_1EF78(void);
void fn_1_1EF7C(void);
M725_DEBUGCAM *fn_1_1EF80(M725_DEBUGCAM *dbg);
void fn_1_1EFE4(M725_DEBUGCAM *dbg, s32 a, s32 b);
M725_CAMERA *fn_1_1EFE8(M725_CAMERA *dst, M725_CAMERA *src);
M725_BROADCASTER *fn_1_1F048(M725_BROADCASTER *bc);
M725_EVQUEUE *fn_1_1F100(M725_EVQUEUE *queue, s16 del);
M725_EVQUEUE *fn_1_1F168(M725_EVQUEUE *queue, s16 del);
M725_VECTOR *fn_1_1F1C8(M725_VECTOR *vec, s16 del);
M725_TREE *fn_1_1F220(M725_TREE *map, s16 del);
M725_BROADCASTER *fn_1_1F2A4(M725_BROADCASTER *bc, s16 del);
void fn_1_1F370(M725_TREE *map, s32 ch, void *value);
M725_CHPAIR *fn_1_1F51C(M725_CHPAIR *pair, s16 del);
M725_CHPAIR *fn_1_1F5B0(M725_CHPAIR *pair, s16 del);
void fn_1_1F644(M725_TREE *map, void *value);
void *fn_1_1F6D4(void *owner);
void *fn_1_1F7A8(void *owner, s16 del);
void fn_1_1F8AC(void);
void fn_1_1F97C(M725_BROADCASTER *bc, M725_EVMSG *msg);
u8 fn_1_1FB44(M725_EVRECV *recv, M725_EVMSG *msg);
void fn_1_1FB84(M725_EVMSG *msg, float delay);
M725_EVRECV *fn_1_1FE00(M725_EVRECV *recv);
M725_EVRECV *fn_1_1FE1C(M725_EVRECV *recv, s16 del);
void fn_1_1FF08(M725_EVRECV *recv, s32 ch);
void fn_1_1FF5C(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_20220(s32 ch, s32 p1, float delay);
M725_TREE *fn_1_204D8(M725_TREE *map, s16 del);
M725_SET *fn_1_20554(M725_SET *set, s16 del);
u8 fn_1_205D0(M725_SET *set, void **value);
void fn_1_2066C(M725_CHNODE **result, M725_TREE *map, s32 *ch);
void fn_1_20778(M725_TREENODE **it);
void fn_1_20830(M725_TREE *map, M725_CHNODE *node);
void *fn_1_20FF8(void *tree);
void *fn_1_21000(void *tree);
void *fn_1_21004(void *tree);
void *fn_1_2100C(void *tree);
void fn_1_21010(M725_INSRESULT *result, M725_TREE *map, void *pair);
void *fn_1_21164(M725_TREE *map, u8 *comp, u8 *alloc);
void fn_1_211A4(M725_SET *set, M725_TREENODE *node);
void fn_1_21604(M725_INSRESULT *result, M725_SET *set, void **value);
M725_SET *fn_1_21740(M725_SET *dst, M725_SET *src);
void *fn_1_21844(M725_SET *set, u8 *comp, u8 *alloc);
void fn_1_21884(M725_TREENODE **result, M725_SET *set, void **value);
M725_CHNODE *fn_1_2196C(M725_TREE *map, M725_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M725_TREENODE *fn_1_21AAC(M725_SET *set, M725_TREENODE *parent, u8 left, u8 leftmost, void **value);
M725_TREENODE *fn_1_21BF8(M725_SET *set, M725_TREENODE *src);
void fn_1_222E8(u32 *parentColor, u8 red);
void fn_1_22314(M725_TREENODE *node, u8 red);
u8 fn_1_22340(M725_TREENODE *node);
void fn_1_22370(u32 *parentColor, M725_TREENODE *parent);
void fn_1_22384(M725_SET *set, M725_TREENODE **it);
void fn_1_224C0(M725_TREENODE *z, M725_TREENODE *root);
void *fn_1_232A0(void *pair, s32 ch, M725_SET *set);
M725_SET *fn_1_232F8(M725_SET *set, s16 del);
void *fn_1_2337C(void *owner, s16 del);
M725_EVRECV *fn_1_233D8(M725_EVRECV *recv, s16 del);
float fn_1_23430(float frames);
void fn_1_23448(void *alloc);
void fn_1_2344C(void *alloc);
void fn_1_23450(void *alloc);
void fn_1_23454(void *alloc);
void fn_1_23458(void *alloc);
void fn_1_2345C(void *alloc, void *ptr);
void fn_1_23484(void *alloc);
void fn_1_23488(void *alloc, void *ptr);
void fn_1_234B0(void *alloc, void *pair);
void fn_1_234DC(void *alloc, M725_CHPAIR *dst, M725_CHPAIR *src);
void *fn_1_23530(M725_CHPAIR *dst, M725_CHPAIR *src);
M725_SET *fn_1_2357C(M725_SET *dst, M725_SET *src);
void fn_1_235B8(void *alloc, u32 *ptr, u32 *value);
void *fn_1_235EC(void *alloc, u32 num);
void *fn_1_23650(M725_VECTOR *vec, s16 del);
void fn_1_236DC(M725_VECTOR *vec);
void fn_1_23738(M725_VECTOR *vec, M725_EVENT *first, M725_EVENT *last, u8 *alloc);
void fn_1_238B8(M725_VECTOR *vec, M725_EVENT *pos, s32 num, M725_EVENT *value);
void fn_1_23FBC(M725_EVQUEUE *queue);
void fn_1_24040(M725_EVQUEUE *queue, M725_EVENT *event);
M725_EVQUEUE *fn_1_240D4(M725_EVQUEUE *queue, u8 *comp, M725_VECTOR *src);
void fn_1_241B8(M725_EVENT *first, M725_EVENT *last, u8 *comp);
void fn_1_242E0(M725_EVENT *first, M725_EVENT *last, u8 *comp);
void fn_1_24404(M725_EVENT *first, M725_EVENT *last, u8 *comp);
void fn_1_2458C(M725_EVENT *first, s32 len, s32 hole, M725_EVENT *value, u8 *comp);
void *fn_1_24678(void *a, void *b);
void fn_1_24680(char *msg);
M725_LISTENER *fn_1_246BC(M725_LISTENER *obj, s32 eventId);
M725_LISTENER *fn_1_24740(M725_LISTENER *obj, s16 del);
M725_LISTENER *fn_1_24798(M725_LISTENER *obj, s16 del);
M725_GOBJMAN *fn_1_24804(M725_GOBJMAN *man);
M725_TREE *fn_1_24890(M725_TREE *map, s16 del);
M725_GOBJMAN *fn_1_24914(M725_GOBJMAN *man, s16 del);
void fn_1_24B40(M725_GOBJMAN *man, M725_LISTENER *obj);
void fn_1_24C28(M725_LINKNODE *node);
void fn_1_24C5C(M725_GOBJMAN *man, M725_TREEPAIR *pair);
void fn_1_24DC8(void);
void fn_1_24F78(s32 id, void (*func)(void));
void fn_1_25080(s32 id, void (*func)(void));
M725_LINKNODE *fn_1_25188(s32 id);
s32 fn_1_25214(s32 id);
void fn_1_25308(s32 id, M725_VECTOR *out);
M725_TREE *fn_1_25438(M725_TREE *map, s16 del);
M725_TREE *fn_1_254B4(M725_TREE *map, s16 del);
M725_TREE *fn_1_25538(M725_TREE *map, s16 del);
void fn_1_255B4(M725_TREENODE **result, M725_TREE *map, s32 *key);
M725_TREEPAIR *fn_1_256C0(M725_TREE *map, s32 *key);
u8 fn_1_257E8(M725_TREE *map, s32 *key);
void fn_1_2592C(M725_TREENODE **result, M725_TREE *map, s32 *key);
void fn_1_25A38(M725_TREE *map, M725_TREENODE *node);
void *fn_1_25E98(void *tree);
void *fn_1_25EA0(void *tree);
void fn_1_25EA4(M725_INSRESULT *result, M725_TREE *map, M725_TREEPAIR *pair);
void fn_1_25FF8(M725_TREE *map, u8 *comp, u8 *alloc);
void fn_1_26038(M725_TREE *map, M725_TREENODE *node);
void *fn_1_26498(void *tree);
void *fn_1_264A0(void *tree);
void fn_1_264A4(M725_INSRESULT *result, M725_TREE *map, M725_TREEPAIR *pair);
void fn_1_265F8(M725_TREE *map, u8 *comp, u8 *alloc);
M725_TREENODE *fn_1_26638(M725_TREE *map, M725_TREENODE *parent, u8 left, u8 leftmost, M725_TREEPAIR *pair);
M725_TREENODE *fn_1_267A0(M725_TREE *map, M725_TREENODE *parent, u8 left, u8 leftmost, M725_TREEPAIR *pair);
void fn_1_26908(M725_TREE *map, M725_TREENODE **it);
void *fn_1_26A44(void *obj, s16 del);
void fn_1_26AA0(M725_LINKNODE *list, void (*func)(M725_LINKNODE *));
M725_LINKNODE *fn_1_26B90(M725_LINKNODE *node, s16 del);
void fn_1_26BE8(void *alloc);
void fn_1_26BEC(void *alloc);
void fn_1_26BF0(void *alloc);
void fn_1_26BF4(void *alloc);
void fn_1_26BF8(void *alloc, void *ptr);
void fn_1_26C20(void *alloc);
void fn_1_26C24(void *alloc, void *ptr);
void fn_1_26C4C(void *alloc);
void fn_1_26C50(M725_LINKNODE *node);
M725_LINKNODE *fn_1_26C5C(M725_LINKNODE *node, s16 del);
void fn_1_26CC0(M725_LINKNODE *node);
void fn_1_26CE4(M725_LINKNODE *node, M725_LINKNODE *head);
void fn_1_26D14(M725_LINKNODE *node, M725_LINKNODE *head);
void fn_1_26D44(M725_LINKNODE *src, M725_LINKNODE *dst);
void fn_1_26DCC(M725_LINKNODE *list, u8 (*comp)(M725_LINKNODE *, M725_LINKNODE *));
M725_LINKNODE *fn_1_26E84(u8 (*comp)(M725_LINKNODE *, M725_LINKNODE *), M725_LINKNODE *list);
M725_LINKNODE *fn_1_2752C(M725_LINKNODE **list);
M725_LINKNODE *fn_1_27580(u8 (*comp)(M725_LINKNODE *, M725_LINKNODE *), M725_LINKNODE *a, M725_LINKNODE *b);
M725_MGCORE *fn_1_27948(M725_MGCORE *core);
M725_MGCORE *fn_1_279CC(M725_MGCORE *core, s16 del);
void fn_1_27AD4(M725_MGCORE *core, s32 objMax, s32 prio);
void fn_1_27B58(M725_MGCORE *core);
void fn_1_27BC0(void);
void fn_1_27BD4(OMOBJ *obj);
u8 fn_1_27C78(M725_MGCORE *core);
void fn_1_27CE4(OMOBJ *obj);
void fn_1_27DE0(s32 player);
BOOL fn_1_27E54(s32 player);
void fn_1_27EC8(void);
void fn_1_27F28(void);
u8 fn_1_27F88(void);
void fn_1_28004(void);
void fn_1_281E4(s32 mes);
void fn_1_28264(void);
void fn_1_28290(void);
void fn_1_282BC(void);
void fn_1_282E0(void);
void fn_1_282E4(M725_THREAD *thread);
void fn_1_28344(M725_THREAD *thread);
void *fn_1_283A4(void *obj, s16 del);
void fn_1_28400(void);
void fn_1_28480(M725_MGCORE *core);
void fn_1_28484(M725_MODEL *model);
M725_MODEL *fn_1_28500(M725_MODEL *model, void *data);
M725_MODEL *fn_1_2859C(M725_MODEL *model, u32 dataNum);
void fn_1_285E0(M725_MODEL *model, u32 dataNum);
M725_MODEL *fn_1_28680(M725_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_2871C(s32 type);
M725_MODEL *fn_1_28788(M725_MODEL *model, s32 charNo, s32 type);
M725_MODEL *fn_1_2889C(M725_MODEL *model, M725_MODEL *src);
M725_MODEL *fn_1_2894C(M725_MODEL *model, M725_MODEL *src);
void fn_1_28A00(M725_MODEL *model, s16 id);
void fn_1_28A48(M725_MODEL *model, u32 attr);
void fn_1_28A80(M725_MODEL *model, u32 attr);
u32 fn_1_28AB8(M725_MODEL *model);
void fn_1_28AEC(M725_MODEL *model, M725_XFORMOBJ *obj);
void fn_1_28B68(M725_MODEL *model, HuVecF *pos);
void fn_1_28BB0(M725_MODEL *model, HuVecF *pos);
void fn_1_28BF8(M725_MODEL *model, HuVecF *rot);
void fn_1_28C40(M725_MODEL *model, HuVecF *rot);
void fn_1_28C88(M725_MODEL *model, float rotY);
float fn_1_28CD8(M725_MODEL *model);
void fn_1_28D14(M725_MODEL *model, HuVecF *scale);
void fn_1_28D5C(M725_MODEL *model, float scale);
void fn_1_28DA4(M725_MODEL *model, float tpLvl);
void fn_1_28DDC(M725_MODEL *model, s16 layer);
void fn_1_28E14(M725_MODEL *model, u16 camBit);
u8 fn_1_28E4C(M725_MODEL *model, u16 camBit);
s16 fn_1_28E98(M725_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
s32 fn_1_28F00(M725_MODEL *model, u8 dynamic);
void fn_1_28F44(M725_MODEL *model, HuVecF *amb);
void fn_1_28F88(M725_MODEL *model, void *hookData);
MtxPtr fn_1_28FA8(M725_MODEL *model);
void fn_1_28FC8(M725_MODEL *model, Mtx mtx);
void fn_1_29030(M725_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_29074(M725_MODEL *model, char *objName);
void fn_1_290C0(M725_MODEL *model, M725_VECTOR *out);
void fn_1_2916C(M725_MODEL *model, M725_VECTOR *out, char *exclude);
M725_VECTOR *fn_1_29204(M725_VECTOR *vec, s16 del);
M725_VECTOR *fn_1_29298(M725_VECTOR *vec, s16 del);
void fn_1_29324(M725_MODEL *model, M725_VECTOR *out, M725_VECTOR *exclude);
void fn_1_294A0(M725_MODEL *model);
void fn_1_294D0(M725_MODEL *model, char *objName);
void fn_1_29534(M725_MODEL *model, char *objName);
void fn_1_29598(M725_MODEL *model);
void fn_1_295C8(M725_MODEL *model);
void fn_1_295F8(M725_MODEL *model, char *objName);
void fn_1_29630(M725_MODEL *model);
void fn_1_29660(M725_MODEL *model, char *objName);
void fn_1_296C4(M725_MODEL *model, char *objName);
void fn_1_29724(M725_MODEL *model, char *objName);
void fn_1_29784(M725_MODEL *model, char *objName);
void fn_1_29818(M725_MODEL *model, char *objName);
HuVecF *fn_1_298AC(M725_MODEL *model, char *objName, HuVecF *pos);
void fn_1_298FC(M725_MODEL *model, float time);
void fn_1_29934(M725_MODEL *model, float time);
void fn_1_2996C(M725_MODEL *model, float time);
void fn_1_299A4(M725_MODEL *model, float start, float end);
float fn_1_29A1C(M725_MODEL *model);
float fn_1_29AA0(M725_MODEL *model);
float fn_1_29AD4(M725_MODEL *model);
float fn_1_29B08(M725_MODEL *model);
float fn_1_29B3C(M725_MODEL *model);
float fn_1_29B70(M725_MODEL *model);
void fn_1_29BA4(M725_MODEL *model, float speed, u8 perSecond);
void fn_1_29CAC(M725_MODEL *model, float speed, u8 perSecond);
u8 fn_1_29D4C(M725_MODEL *model);
u8 fn_1_29DB4(M725_MODEL *model);
u8 fn_1_29EDC(M725_MODEL *model);
void fn_1_29F20(M725_MODEL *model);
void fn_1_29F50(M725_MODEL *model);
void fn_1_29F80(M725_MODEL *model, char *objName, u32 attr);
void fn_1_29FC0(M725_MODEL *model, char *objName, s16 hookId);
void fn_1_2A000(M725_MODEL *model);
void fn_1_2A030(M725_MODEL *model, char *objName, s16 id);
void fn_1_2A084(void);
void fn_1_2A098(void);
void fn_1_2A13C(M725_MT *mt, u32 seed);
void fn_1_2A1B0(M725_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_2A374(M725_MT *mt);
s32 fn_1_2A500(M725_MT *mt);
float fn_1_2A698(M725_MT *mt);
float fn_1_2A85C(M725_MT *mt);
float fn_1_2AA20(M725_MT *mt);
double fn_1_2ABF4(M725_MT *mt);
float fn_1_2AF6C(M725_MT *mt);
void fn_1_2B13C(u32 seed);
s32 fn_1_2B16C(void);
s32 fn_1_2B194(s32 max);
float fn_1_2B1F0(void);
float fn_1_2B218(float max);
float fn_1_2B250(float min, float max);
void fn_1_2B2A0(void);
HuVecF *fn_1_2BD10(HuVecF *dir, HuVecF *up);
float fn_1_2BDAC(HuVecF *eye, HuVecF *dir, HuVecF *target, float half, float ang);
void fn_1_2BE50(s16 bit, HuVecF *dir, HuVecF *target, float w, float h, float fov);
M725_SHADOW *fn_1_2C0BC(M725_SHADOW *shadow, u16 bits, HuVecF *dir, float fov);
M725_SHADOW *fn_1_2C2D4(M725_SHADOW *shadow, s16 del);
void fn_1_2C368(M725_SHADOW *shadow);
void fn_1_2C37C(M725_SHADOW *shadow);
void fn_1_2C390(M725_SHADOW *shadow, u8 half);
void fn_1_2C3EC(M725_SHADOW *shadow, GXColor *col);
void fn_1_2C47C(M725_SHADOW *shadow, u8 r, u8 g, u8 b, u8 a);
void fn_1_2C510(M725_SHADOW *shadow, float lvl);
void fn_1_2C54C(M725_SHADOW *shadow, HuVecF *dir);
void fn_1_2C580(M725_SHADOW *shadow, M725_VECTOR *src, u16 mask);
void fn_1_2C720(M725_SHADOW *shadow, u32 point, u16 mask);
void fn_1_2C7D0(M725_SHADOW *shadow, u32 id, u16 mask);
void fn_1_2C888(M725_SHADOW *shadow, M725_VECTOR *ids, u16 mask);
void fn_1_2C934(M725_SHADOW *shadow, u32 id, u16 mask);
void fn_1_2C9F8(M725_SHADOW *shadow, M725_VECTOR *ids, u16 mask);
void fn_1_2CB98(M725_SHADOW *shadow);
void fn_1_2CF74(void *unused);
M725_VECTOR *fn_1_2CF78(M725_VECTOR *vec);
M725_VECTOR *fn_1_2D03C(M725_VECTOR *vec);
void fn_1_2D0F8(M725_VECTOR *vec, u32 *pos, M725_ITER *first, M725_ITER *last, u8 *tag);
void fn_1_2D5F0(M725_VECTOR *vec, u32 *pos, M725_ITER *first, M725_ITER *last, u8 *tag);
M725_VECTOR *fn_1_2DAE8(M725_VECTOR *vec, M725_VECTOR *src);
void fn_1_2DB64(M725_VECTOR *vec, u32 *first, u32 *last, u8 *tag);
M725_SCOREBOX *fn_1_2DD00(M725_SCOREBOX *box, s32 w, s32 h);
M725_SCOREBOX *fn_1_2DDBC(M725_SCOREBOX *box, s32 w, s32 unused, s32 charNo);
M725_SCOREBOX *fn_1_2DE70(M725_SCOREBOX *box, s32 w, s32 unused, u8 *charTbl, s32 num);
void fn_1_2DF54(M725_SCOREBOX *box);
M725_SCOREBOX *fn_1_2DFEC(M725_SCOREBOX *box, s16 del);
float fn_1_2E050(M725_SCOREBOX *box);
float fn_1_2E058(M725_SCOREBOX *box);
float fn_1_2E124(M725_SCOREBOX *box);
s32 fn_1_2E17C(M725_SCOREBOX *box);
void fn_1_2E1EC(M725_SCOREBOX *box, float x, float y);
void fn_1_2E440(M725_SCOREBOX *box, s32 x0, s32 x1, s32 y0, s32 y1);
void fn_1_2E4A8(M725_SCOREBOX *box, s32 x);
void fn_1_2E4E4(M725_SCOREBOX *box, s32 x);
void fn_1_2E524(M725_SCOREBOX *box, s32 y);
void fn_1_2E564(M725_SCOREBOX *box, s32 y);
void fn_1_2E5A4(M725_SCOREBOX *box, s32 charNo);
void fn_1_2E5E4(M725_SCOREBOX *box, float tpLvl);
M725_ICONROW *fn_1_2E658(M725_ICONROW *row, s32 num, u32 *dataNums);
M725_VECTOR *fn_1_2E710(M725_VECTOR *vec, s16 del);
M725_VECTOR *fn_1_2E770(M725_VECTOR *vec, s16 del);
M725_ICONROW *fn_1_2E7C8(M725_ICONROW *row, s32 num, s32 charNo, u32 *dataNums);
M725_ICONROW *fn_1_2E888(M725_ICONROW *row, s32 num, u8 *charTbl, s32 charNum, u32 *dataNums);
void fn_1_2E950(M725_ICONROW *row, s32 num, u32 *dataNums);
M725_ICON *fn_1_2EA80(M725_ICON *icon, s16 del);
M725_ICONROW *fn_1_2EAE4(M725_ICONROW *row, s16 del);
s32 fn_1_2EB88(M725_ICONROW *row);
s32 fn_1_2EB90(M725_ICONROW *row, s32 n);
s32 fn_1_2ECBC(M725_ICONROW *row);
s32 fn_1_2EDEC(M725_ICONROW *row);
void fn_1_2EF1C(M725_ICONROW *row, float x, float y);
BOOL fn_1_2F0AC(M725_ICONROW *row);
BOOL fn_1_2F0C8(M725_ICONROW *row);
void fn_1_2F0DC(void);
void fn_1_2F114(void);
void fn_1_2F14C(M725_ICONROW *row);
void fn_1_2F238(M725_VECTOR *vec, M725_ICON *pos, u32 num, M725_ICON *value);
void fn_1_2FB78(M725_VECTOR *vec, u32 num);
void fn_1_2FDC4(M725_VECTOR *vec);
M725_VECTOR *fn_1_2FE44(M725_VECTOR *vec, s16 del);
asm void fn_1_2FF08(void);
void fn_1_2FFB4(void);
s32 fn_1_2FFB8(void);
M725_THREAD *fn_1_2FFDC(M725_THREAD *th, u32 stackSize);
M725_THREAD *fn_1_30058(M725_THREAD *th, s16 del);
u8 fn_1_300BC(M725_THREAD *th);
s32 fn_1_30104(M725_THREAD *th, s32 value);
s32 fn_1_30188(M725_THREAD *th, s32 value);
void *fn_1_301E8(void *arg);
M725_SPRMAN *fn_1_30244(M725_SPRMAN *man);
M725_SPRMAN *fn_1_302F0(M725_SPRMAN *man, s16 del);
void fn_1_30390(M725_SPRMAN *man);
void fn_1_304A8(HUSPRITE *sp);
M725_SPR2D *fn_1_30654(M725_SPR2D *spr, u32 dataNum, s32 prio);
M725_SPR2D *fn_1_30708(M725_SPR2D *spr, GXColor *color, float w, float h, s32 prio);
M725_SPR2D *fn_1_3081C(M725_SPR2D *spr, M725_SPR2D *src);
void fn_1_30914(M725_SPR2D *spr);
M725_SPR2D *fn_1_30A30(M725_SPR2D *spr, s16 del);
float fn_1_30B64(M725_SPR2D *spr);
float fn_1_30B74(M725_SPR2D *spr);
float fn_1_30B84(M725_SPR2D *spr);
s32 fn_1_30B8C(M725_SPR2D *spr);
void fn_1_30B94(M725_SPR2D *spr, u32 dataNum, u8 setSize);
void fn_1_30CA4(M725_SPR2D *spr, s32 bmpNo);
void fn_1_30CAC(M725_SPR2D *spr, float u0, float u1, float v0, float v1);
void fn_1_30CC0(M725_SPR2D *spr, GXColor *color);
void fn_1_30CE4(M725_SPR2D *spr, u8 r, u8 g, u8 b, u8 a);
void fn_1_30CF8(M725_SPR2D *spr, float x, float y);
void fn_1_30D04(M725_SPR2D *spr, float w, float h);
void fn_1_30D10(M725_SPR2D *spr, float scale);
void fn_1_30D1C(M725_SPR2D *spr, float sx, float sy);
void fn_1_30D28(M725_SPR2D *spr, float alpha, float sec);
void fn_1_30DE0(float alpha, float sec);
float fn_1_30E94(void);
void fn_1_30EA4(M725_SPR2D *spr);
BOOL fn_1_30ED0(M725_SPR2D *a, M725_SPR2D *b);
void fn_1_30EF0(void);
void fn_1_31020(M725_SPR2D *spr);
void *fn_1_31404(void *obj, s16 del);
void fn_1_315B8(M725_VECTOR *vec);
M725_SPR2D **fn_1_317BC(M725_SPR2D **first, M725_SPR2D **last, M725_SPR2D **out, M725_SPR2D **value);
M725_SPR2D **fn_1_317F0(M725_SPR2D **first, M725_SPR2D **last, M725_SPR2D **out);
void fn_1_31834(M725_SPR2D **first, M725_SPR2D **last, M725_SPRLESS less);
void fn_1_31C14(M725_SPR2D **a, M725_SPR2D **b, M725_SPR2D **c, M725_SPRLESS less);
void fn_1_31D34(M725_SPR2D **first, M725_SPR2D **last, M725_SPRLESS less);
void fn_1_31DF0(void);
M725_VECTOR *fn_1_31EE8(M725_VECTOR *vec, s16 del);
M725_VECTOR *fn_1_31F7C(M725_VECTOR *vec, s16 del);
M725_SPR2D **fn_1_32008(M725_VECTOR *vec, M725_SPR2D **first, M725_SPR2D **last);
M725_OSTHREAD *fn_1_320B0(M725_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M725_OSTHREAD *fn_1_32138(M725_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_321B4(M725_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M725_OSTHREAD *fn_1_32278(M725_OSTHREAD *th, s16 del);
u32 fn_1_32390(M725_OSTHREAD *th);
BOOL fn_1_32430(u32 *stack, s32 mode);
void fn_1_324A4(u32 *stack, u32 words);
M725_TIMER *fn_1_324F0(M725_TIMER *timer, s32 type);
M725_TIMER *fn_1_32588(M725_TIMER *timer, s16 del);
void fn_1_325DC(M725_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime);
s32 fn_1_32624(M725_TIMER *timer);
void fn_1_32654(M725_TIMER *timer, float x, float y);
void fn_1_32694(M725_TIMER *timer, s32 x, s32 y);
void fn_1_32744(M725_TIMER *timer, float *x, float *y);
void fn_1_32784(M725_TIMER *timer, s32 offType);
void fn_1_32808(M725_TIMER *timer);
void fn_1_32838(M725_TIMER *timer);
void fn_1_32864(M725_TIMER *timer);
void fn_1_32894(M725_TIMER *timer);
u8 fn_1_328D0(M725_TIMER *timer);
void fn_1_32910(M725_TIMER *timer, s32 recordTime);
void fn_1_3295C(M725_TIMER *timer, u8 r, u8 g, u8 b);

/* m725's own additions (event list from m741, two vector destructors in shadow, the ease in sub2) */
void fn_1_2762C(s32 ch);
u8 fn_1_276C4(void);
void fn_1_27750(void);
void fn_1_277C0(void);
s32 fn_1_27888(void);
void fn_1_27898(void);
M725_LINKNODE *fn_1_278F0(M725_LINKNODE *vec, s16 del);
M725_VECTOR *fn_1_2CFA8(M725_VECTOR *vec, s16 del);
M725_VECTOR *fn_1_2D06C(M725_VECTOR *vec, s16 del);
void fn_1_314A4(M725_EASE *ease, float from, float to, s32 num);
extern M725_LINKNODE lbl_1_bss_1FC;
extern s32 lbl_1_bss_204;

#endif
