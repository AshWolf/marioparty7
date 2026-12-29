#ifndef M709DLL_H
#define M709DLL_H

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

/* 3D sound: screen layout per camera (a table) and distance volume (a table). */
/* Pad and wrapped angle (from m701). */
typedef struct M709_WRAPANGLE_s {
    float min; /* 0x00 */
    float max; /* 0x04 */
    float range; /* 0x08 */
    float value; /* 0x0C */
} M709_WRAPANGLE;

typedef struct M709_COMPAD_s {
    u16 camBit; /* 0x00 */
    M709_WRAPANGLE dir; /* 0x04 */
    float stickX; /* 0x14 */
    float stickY; /* 0x18 */
    u32 btnDown; /* 0x1C */
    u32 btn; /* 0x20 */
} M709_COMPAD;

typedef struct M709_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M709_PANINFO;

typedef struct M709_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M709_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M709_FILE_s {
    u8 data[0x50];
} M709_FILE;
extern M709_FILE __files[];
#define M709_STDERR (&__files[2])
int fprintf(M709_FILE *file, const char *fmt, ...);
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, s32 wrapS, s32 wrapT, s32 filter);

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M709_TREENODE_s {
    struct M709_TREENODE_s *left; /* 0x00 */
    struct M709_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M709_TREENODE;

typedef struct M709_TREE_s {
    u32 size; /* 0x00 */
    M709_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M709_TREENODE *leftmost; /* 0x0C */
} M709_TREE;

typedef struct M709_TREEPAIR_s {
    u32 key;
    void *value;
} M709_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M709_MEMBLOCK_s {
    struct M709_MEMBLOCK_s *next; /* 0x00 */
    struct M709_MEMBLOCK_s *prev; /* 0x04 */
    struct M709_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x10];
} M709_MEMBLOCK;

typedef struct M709_MEMMAN_s {
    M709_MEMBLOCK *freeList; /* 0x00 */
    M709_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M709_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M709_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M709_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M709_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M709_VECTOR;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M709_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M709_FITVIEW;

typedef struct M709_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M709_FITTARGET;

typedef struct M709_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M709_VECTOR pts; /* 0x34: HuVecF */
    M709_VECTOR rad; /* 0x40: float */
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
} M709_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M709_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M709_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M709_SET_s {
    u32 size; /* 0x00 */
    M709_TREENODE *root; /* 0x04: the header node's left */
    M709_TREENODE *leftmost; /* 0x08 */
} M709_SET;

typedef struct M709_CHNODE_s {
    struct M709_CHNODE_s *left; /* 0x00 */
    struct M709_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    s32 ch; /* 0x0C */
    M709_SET set; /* 0x10 */
} M709_CHNODE;

typedef struct M709_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M709_EVMSG;

typedef struct M709_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M709_EVENT;

typedef struct M709_EVQUEUE_s {
    M709_VECTOR events; /* 0x00: M709_EVENT */
    u8 comp; /* 0x0C */
} M709_EVQUEUE;

typedef struct M709_BROADCASTER_s {
    M709_TREE channels; /* 0x00 */
    M709_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M709_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M709_EVRECV_s {
    void **vtbl;
} M709_EVRECV;

/* An event dispatcher (not in m702): handlers registered by the event's first parameter. */
typedef struct M709_EVHANDLER_s {
    void **vtbl; /* vtbl[2] dtor, vtbl[3] OnEvent(self, msg) */
} M709_EVHANDLER;

typedef struct M709_EVDISPATCH_s {
    M709_EVRECV base; /* 0x00 */
    M709_TREE *handlers; /* 0x04 */
} M709_EVDISPATCH;

typedef struct M709_EVFUNC_s {
    u8 (*func)(M709_EVRECV *recv, M709_EVMSG *msg);
    M709_EVMSG *msg;
} M709_EVFUNC;

typedef struct M709_INSRESULT_s {
    void *node;
    u8 inserted;
} M709_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M709_CHPAIR_s {
    s32 ch;
    M709_SET set;
} M709_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M709_DEBUGCAM_s {
    M709_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M709_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M709_LINKNODE_s {
    struct M709_LINKNODE_s *prev; /* 0x00 */
    struct M709_LINKNODE_s *next; /* 0x04 */
} M709_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M709_LISTENER_s {
    M709_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M709_LISTENER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M709_GOBJMAN_s {
    M709_TREE lists; /* 0x00: map<s32, M709_LINKNODE *> */
    M709_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M709_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M709_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (the main object). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M709_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M709_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M709_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M709_MT;

/* sphere.cpp (math.c): a sphere. */
typedef struct M709_SPHERE_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M709_SPHERE;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M709_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} OSSemaphore;
void OSInitSemaphore(OSSemaphore *sem, s32 count);
s32 OSWaitSemaphore(OSSemaphore *sem);
s32 OSSignalSemaphore(OSSemaphore *sem);

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M709_OSTHREAD_s {
    OSThread thread; /* 0x000: 0x310 in this SDK's header, 0x318 in the game's */
    u32 threadPad[2]; /* 0x310 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M709_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M709_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M709_OSTHREAD os; /* 0x008 */
    OSSemaphore sem; /* 0x328 */
    s32 value; /* 0x334 */
} M709_THREAD;

/* timer.cpp: a minigame timer. */
typedef struct M709_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M709_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M709_MODEL_s {
    s16 id; /* 0x00 */
} M709_MODEL;

/* A motion loaded for a model, by data number. */
typedef struct M709_MOTENT_s {
    u32 dataNum; /* 0x00 */
    s16 motId; /* 0x04 */
} M709_MOTENT;

/* A model with the joint motions loaded for it (vector of M709_MOTENT at 0x4). */
typedef struct M709_MOTMODEL_s {
    M709_MODEL model; /* 0x00 */
    M709_VECTOR mots; /* 0x04 */
} M709_MOTMODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M709_HOOKOBJ_s {
    M709_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M709_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's a helper applies it to a model). */
typedef struct M709_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M709_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M709_CAMMOTION_s {
    M709_MODEL model; /* 0x00 */
    M709_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M709_CAMMOTION;

typedef struct M709_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M709_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M709_CHARMODEL_s {
    M709_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M709_VECTOR motions; /* 0x08: M709_CHARMOT */
} M709_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M709_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M709_CHARMODEL chr; /* 0x04 */
} M709_PLAYER;

typedef struct M709_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M709_CHARMOTFUNC;

/* __register_global_object chain entry. */
typedef struct M709_DTORLINK_s {
    struct M709_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M709_DTORLINK;

/* scorebox.cpp (not in m702): a score box sprite group that stays inside its bounds. */
typedef struct M709_SCOREBOX_s {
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
} M709_SCOREBOX;
/* ---- The game (game.c) ---- */

double fn_1_2134(double sec);
s32 fn_1_212C(s32 sec);
void fn_1_64F8(M709_VECTOR *vec, u32 *pos, s32 num, u32 *value);

HU3D_CAMERA *fn_1_19184(u16 mask);
M709_PANINFO *fn_1_191E8(u16 mask);
float fn_1_1924C(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M709_PANINFO *info);
s32 fn_1_193A0(float dist);
s16 fn_1_19494(HuVecF *screen, M709_PANINFO *info);
s32 fn_1_19584(s32 seNo);
void fn_1_195AC(s32 seNo);
void fn_1_195D4(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_19600(void);
void fn_1_19604(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_19664(s32 layout);
s32 fn_1_19A8C(u16 camMask, HuVecF *pos);
s16 fn_1_19C10(u16 mask, HuVecF *pos);
void fn_1_19EA8(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_1A288(u16 mask, s32 seId, HuVecF *pos);
void fn_1_1A548(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_1A810(u16 mask, s32 seId, HuVecF *pos);
void fn_1_1AC08(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_1B008(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_1B2D8(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_1B598(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_1B738(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_1B8D0(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_1BD1C(s32 seNo, s16 pitch);
M709_TREE *fn_1_1CF84(void);
M709_TREE *fn_1_1D004(M709_TREE *tree, s16 del);
void fn_1_1D088(void);
ANIMDATA *fn_1_1D124(u32 dataNum);
M709_TREE *fn_1_1D1E4(void);
void fn_1_1D264(void);
void fn_1_1D300(u32 *dataNum, s32 num);
ANIMDATA *fn_1_1D3F0(u32 dataNum);
void fn_1_1D4CC(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M709_TREE *fn_1_1D614(M709_TREE *tree, s16 del);
M709_TREEPAIR *fn_1_1D690(M709_TREE *tree, u32 *key);
void fn_1_1D7B8(M709_TREENODE **result, M709_TREE *tree, u32 *key);
void fn_1_1D8C4(M709_TREE *tree, M709_TREENODE *node);
void *fn_1_1DD24(M709_TREE *tree);
void *fn_1_1DD2C(M709_TREE *tree);
M709_TREE *fn_1_1DD30(M709_TREE *tree, u8 *comp, u8 *alloc);
M709_TREENODE *fn_1_1DD70(M709_TREE *tree, M709_TREENODE *parent, u8 left, u8 leftmost, M709_TREEPAIR *pair);
void fn_1_1DED8(M709_TREENODE *x, M709_TREENODE *root);
void fn_1_1E318(M709_TREENODE *x, M709_TREENODE **root);
void fn_1_1E3E0(M709_TREENODE *x, M709_TREENODE **root);
M709_TREE *fn_1_1E4A8(M709_TREE *tree, s16 del);
void fn_1_1E504(void *alloc);
void fn_1_1E508(M709_TREE *tree);
void fn_1_1E50C(void *alloc, M709_TREENODE *node, s32 num);
void fn_1_1E534(void *alloc, void *pair);
void *fn_1_1E538(s32 size);
void fn_1_1E5BC(void);
asm s32 fn_1_1E688(register void *ptmf);
asm s32 fn_1_1E6B8(register void *a, register void *b);
asm void fn_1_1E6F4(void);
asm void fn_1_1E728(void);
asm void fn_1_1E75C(void);
asm void fn_1_1E784(void);
asm void *fn_1_1E7AC(register s32 offset, register void *src, register void *dst);
void *fn_1_1E7D0(u32 size);
void *fn_1_1E850(u32 size);
void fn_1_1E8D0(void *ptr);
void fn_1_1E934(void *ptr);
void *fn_1_1E998(M709_MEMMAN *man, M709_MEMBLOCK *block, s32 size);
M709_MEMMAN *fn_1_1EA2C(void *buf, s32 size);
void fn_1_1EA7C(M709_MEMMAN *man, void *ptr);
void fn_1_1EB60(M709_MEMMAN *man, M709_MEMBLOCK *block);
void fn_1_1EBA4(M709_MEMMAN *man, void *start, s32 size);
void *fn_1_1EC1C(M709_MEMMAN *man, u32 size);
M709_MEMBLOCK *fn_1_1EC84(M709_MEMMAN *man, u32 size);
M709_COMPAD *fn_1_1ECDC(M709_COMPAD *pad, u16 camBit, float dir);
M709_COMPAD *fn_1_1ED70(M709_COMPAD *pad, s16 del);
void fn_1_1EDBC(M709_COMPAD *pad, float dir);
void fn_1_1EE24(M709_COMPAD *pad, u32 btn);
void fn_1_1EE34(M709_COMPAD *pad, u32 btn);
void fn_1_1EE44(M709_COMPAD *pad);
void fn_1_1EE54(M709_COMPAD *pad);
void fn_1_1EE64(M709_COMPAD *pad);
void fn_1_1EE74(M709_COMPAD *pad, HuVecF *dir, float rate);
void fn_1_1F0A4(M709_COMPAD *pad, MGPLAYER *player);
void fn_1_1F240(M709_COMPAD *pad);
void fn_1_1F28C(M709_WRAPANGLE *a, float x);
float fn_1_1F2C8(M709_WRAPANGLE *a, float x);
void fn_1_1F304(M709_WRAPANGLE *a, float x, double rate);
float fn_1_1F378(M709_WRAPANGLE *a, float x);
float fn_1_1F414(M709_WRAPANGLE *a);
M709_WRAPANGLE *fn_1_1F41C(M709_WRAPANGLE *a, float lo, float hi, float x);
float fn_1_1F580(M709_WRAPANGLE *a, float from, float to);
void fn_1_1F798(M709_CAMERA *cam, float pitch, float yaw);
void fn_1_1F85C(M709_CAMERA *cam, float pitch);
void fn_1_1FAB4(M709_CAMERA *cam, float roll);
void fn_1_1FB20(M709_CAMERA *cam);
void fn_1_1FB7C(M709_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_1FC24(M709_CAMERA *cam, Mtx out);
void fn_1_1FC78(M709_CAMERA *cam, HuVecF *ofs);
void fn_1_1FCE0(M709_CAMERA *cam, HuVecF *ofs);
void fn_1_1FD34(M709_CAMERA *cam);
void fn_1_1FDC8(M709_CAMERA *cam, HuVecF *pos);
void fn_1_1FE34(M709_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_1FEEC(M709_CAMERA *cam, u16 bit);
void fn_1_1FF2C(M709_CAMERA *cam, u16 bit);
void fn_1_1FF6C(M709_CAMERA *cam);
float fn_1_1FFA4(M709_CAMERA *cam, M709_FITVIEW *view, M709_VECTOR *targets);
M709_CAMFIT *fn_1_20070(M709_CAMFIT *fit, s16 del);
M709_VECTOR *fn_1_2013C(M709_VECTOR *vec, s16 del);
M709_VECTOR *fn_1_201D0(M709_VECTOR *vec, s16 del);
float fn_1_2025C(M709_CAMERA *cam, M709_FITVIEW *view, M709_FITTARGET *target);
M709_VECTOR *fn_1_20398(M709_VECTOR *vec, s16 del);
M709_VECTOR *fn_1_2042C(M709_VECTOR *vec, s16 del);
void fn_1_204B8(M709_CAMFIT *fit, M709_CAMERA *cam, M709_FITVIEW *view, M709_VECTOR *targets);
s32 fn_1_20548(M709_CAMFIT *fit, M709_CAMERA *cam, M709_VECTOR *targets);
void fn_1_20710(M709_CAMFIT *fit, M709_FITVIEW *view);
void fn_1_208B0(M709_CAMFIT *fit);
void fn_1_20B88(M709_CAMFIT *fit);
void fn_1_20C5C(M709_CAMFIT *fit, M709_FITVIEW *view);
void fn_1_20F6C(M709_CAMFIT *fit, M709_CAMERA *cam);
void fn_1_21034(M709_FITVIEW *view);
void fn_1_210C8(M709_FITVIEW *view, u16 bit);
void fn_1_21140(M709_FITVIEW *view, u16 bit);
M709_VECTOR *fn_1_21198(M709_VECTOR *vec, s16 del);
M709_VECTOR *fn_1_211F8(M709_VECTOR *vec, s16 del);
void fn_1_21250(M709_VECTOR *vec, s32 num, void *value);
void fn_1_21348(M709_VECTOR *vec, u32 num);
void fn_1_2147C(M709_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void fn_1_21A70(M709_VECTOR *vec, u32 num);
void fn_1_21C94(M709_VECTOR *vec);
void *fn_1_21CF0(M709_VECTOR *vec, s16 del);
M709_CAMMOTION *fn_1_22118(M709_CAMMOTION *cam, u32 dataNum, u16 camBit);
M709_CAMMOTION *fn_1_221B0(M709_CAMMOTION *cam, s16 del);
void fn_1_22240(M709_CAMMOTION *cam, u16 camBit);
void fn_1_222CC(M709_CAMMOTION *cam, u16 camBit);
void fn_1_22328(M709_CAMMOTION *cam);
u8 fn_1_2237C(M709_CAMMOTION *cam);
float fn_1_223B0(M709_CAMMOTION *cam);
void fn_1_22428(M709_CAMMOTION *cam);
void fn_1_22488(M709_LISTENER *listener);
M709_CAMMOTION *fn_1_22490(M709_LISTENER *listener, s16 del);
M709_MODEL *fn_1_22498(M709_MODEL *model, s16 del);
M709_CHARMODEL *fn_1_224F0(M709_CHARMODEL *chr, s32 charNo, s32 type);
M709_VECTOR *fn_1_2257C(M709_VECTOR *vec, s16 del);
M709_VECTOR *fn_1_225DC(M709_VECTOR *vec, s16 del);
M709_CHARMODEL *fn_1_22694(M709_CHARMODEL *chr);
M709_CHARMODEL *fn_1_226EC(M709_CHARMODEL *chr, s16 del);
void fn_1_22800(M709_CHARMODEL *chr, s16 id, s32 charNo);
void fn_1_22844(M709_CHARMODEL *chr, u32 dataNum);
void fn_1_228D4(M709_CHARMODEL *chr, u32 *dataNum, s32 num);
void fn_1_2298C(M709_CHARMODEL *chr, u32 dataNum, u32 attr);
void fn_1_22A5C(M709_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr);
void fn_1_22B4C(M709_CHARMODEL *chr, u32 dataNum, u16 attr);
void fn_1_22B88(M709_CHARMODEL *chr, float time);
float fn_1_22BC4(M709_CHARMODEL *chr);
float fn_1_22C30(M709_CHARMODEL *chr);
u8 fn_1_22C64(M709_CHARMODEL *chr);
u32 fn_1_22CA8(M709_CHARMODEL *chr);
void fn_1_22CE4(M709_CHARMODEL *chr, u32 dataNum);
void fn_1_22D38(M709_CHARMODEL *chr);
void fn_1_22D80(M709_CHARMODEL *chr);
u8 fn_1_22DC8(M709_CHARMOT *entry, u32 dataNum);
s16 fn_1_22DDC(M709_CHARMODEL *chr, u32 dataNum);
void fn_1_22F70(M709_CHARMOT *begin, M709_CHARMOT *end, M709_CHARMOTFUNC *func);
void fn_1_22FE8(M709_VECTOR *vec, M709_CHARMOT *pos, s32 num, M709_CHARMOT *value);
void *fn_1_23620(M709_VECTOR *vec, s16 del);
void fn_1_236AC(M709_VECTOR *vec);
void fn_1_23708(void);
void fn_1_2370C(void);
M709_DEBUGCAM *fn_1_23710(M709_DEBUGCAM *dbg);
void fn_1_23774(M709_DEBUGCAM *dbg, s32 a, s32 b);
M709_CAMERA *fn_1_23778(M709_CAMERA *dst, M709_CAMERA *src);
M709_BROADCASTER *fn_1_237D8(M709_BROADCASTER *bc);
M709_EVQUEUE *fn_1_23890(M709_EVQUEUE *queue, s16 del);
M709_EVQUEUE *fn_1_238F8(M709_EVQUEUE *queue, s16 del);
M709_VECTOR *fn_1_23958(M709_VECTOR *vec, s16 del);
M709_TREE *fn_1_239B0(M709_TREE *map, s16 del);
M709_BROADCASTER *fn_1_23A34(M709_BROADCASTER *bc, s16 del);
void fn_1_23B00(M709_TREE *map, s32 ch, void *value);
M709_CHPAIR *fn_1_23CAC(M709_CHPAIR *pair, s16 del);
M709_CHPAIR *fn_1_23D40(M709_CHPAIR *pair, s16 del);
void fn_1_23DD4(M709_TREE *map, void *value);
void *fn_1_23E64(void *owner);
void *fn_1_23F38(void *owner, s16 del);
void fn_1_2403C(void);
void fn_1_2410C(M709_BROADCASTER *bc, M709_EVMSG *msg);
u8 fn_1_242D4(M709_EVRECV *recv, M709_EVMSG *msg);
void fn_1_24314(M709_EVMSG *msg, float delay);
M709_EVRECV *fn_1_24590(M709_EVRECV *recv);
M709_EVRECV *fn_1_245AC(M709_EVRECV *recv, s16 del);
void fn_1_24698(M709_EVRECV *recv, s32 ch);
void fn_1_246EC(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_249B0(s32 ch, s32 p1, float delay);
M709_TREE *fn_1_24C68(M709_TREE *map, s16 del);
M709_SET *fn_1_24CE4(M709_SET *set, s16 del);
u8 fn_1_24D60(M709_SET *set, void **value);
void fn_1_24DFC(M709_CHNODE **result, M709_TREE *map, s32 *ch);
void fn_1_24F08(M709_TREENODE **it);
void fn_1_24FC0(M709_TREE *map, M709_CHNODE *node);
void *fn_1_25788(void *tree);
void *fn_1_25790(void *tree);
void *fn_1_25794(void *tree);
void *fn_1_2579C(void *tree);
void fn_1_257A0(M709_INSRESULT *result, M709_TREE *map, void *pair);
void *fn_1_258F4(M709_TREE *map, u8 *comp, u8 *alloc);
void fn_1_25934(M709_SET *set, M709_TREENODE *node);
void fn_1_25D94(M709_INSRESULT *result, M709_SET *set, void **value);
M709_SET *fn_1_25ED0(M709_SET *dst, M709_SET *src);
void *fn_1_25FD4(M709_SET *set, u8 *comp, u8 *alloc);
void fn_1_26014(M709_TREENODE **result, M709_SET *set, void **value);
M709_CHNODE *fn_1_260FC(M709_TREE *map, M709_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M709_TREENODE *fn_1_2623C(M709_SET *set, M709_TREENODE *parent, u8 left, u8 leftmost, void **value);
M709_TREENODE *fn_1_26388(M709_SET *set, M709_TREENODE *src);
void fn_1_26A78(u32 *parentColor, u8 red);
void fn_1_26AA4(M709_TREENODE *node, u8 red);
u8 fn_1_26AD0(M709_TREENODE *node);
void fn_1_26B00(u32 *parentColor, M709_TREENODE *parent);
void fn_1_26B14(M709_SET *set, M709_TREENODE **it);
void fn_1_26C50(M709_TREENODE *z, M709_TREENODE *root);
void *fn_1_27A30(void *pair, s32 ch, M709_SET *set);
M709_SET *fn_1_27A88(M709_SET *set, s16 del);
void *fn_1_27B0C(void *owner, s16 del);
float fn_1_27BC0(float frames);
void fn_1_27BD8(void *alloc);
void fn_1_27BDC(void *alloc);
void fn_1_27BE0(void *alloc);
void fn_1_27BE4(void *alloc);
void fn_1_27BE8(void *alloc);
void fn_1_27BEC(void *alloc, void *ptr);
void fn_1_27C14(void *alloc);
void fn_1_27C18(void *alloc, void *ptr);
void fn_1_27C40(void *alloc, void *pair);
void fn_1_27C6C(void *alloc, M709_CHPAIR *dst, M709_CHPAIR *src);
void *fn_1_27CC0(M709_CHPAIR *dst, M709_CHPAIR *src);
M709_SET *fn_1_27D0C(M709_SET *dst, M709_SET *src);
void fn_1_27D48(void *alloc, u32 *ptr, u32 *value);
void *fn_1_27D7C(void *alloc, u32 num);
void *fn_1_27DE0(M709_VECTOR *vec, s16 del);
void fn_1_27E6C(M709_VECTOR *vec);
void fn_1_27EC8(M709_VECTOR *vec, M709_EVENT *first, M709_EVENT *last, u8 *alloc);
void fn_1_28048(M709_VECTOR *vec, M709_EVENT *pos, s32 num, M709_EVENT *value);
void fn_1_2874C(M709_EVQUEUE *queue);
void fn_1_287D0(M709_EVQUEUE *queue, M709_EVENT *event);
M709_EVQUEUE *fn_1_28864(M709_EVQUEUE *queue, u8 *comp, M709_VECTOR *src);
void fn_1_28948(M709_EVENT *first, M709_EVENT *last, u8 *comp);
void fn_1_28A70(M709_EVENT *first, M709_EVENT *last, u8 *comp);
void fn_1_28B94(M709_EVENT *first, M709_EVENT *last, u8 *comp);
void fn_1_28D1C(M709_EVENT *first, s32 len, s32 hole, M709_EVENT *value, u8 *comp);
void *fn_1_28E08(void *a, void *b);
void fn_1_28E10(char *msg);
M709_LISTENER *fn_1_28E4C(M709_LISTENER *obj, s32 eventId);
M709_LISTENER *fn_1_28ED0(M709_LISTENER *obj, s16 del);
M709_LISTENER *fn_1_28F28(M709_LISTENER *obj, s16 del);
M709_GOBJMAN *fn_1_28F94(M709_GOBJMAN *man);
M709_TREE *fn_1_29020(M709_TREE *map, s16 del);
M709_GOBJMAN *fn_1_290A4(M709_GOBJMAN *man, s16 del);
void fn_1_292D0(M709_GOBJMAN *man, M709_LISTENER *obj);
void fn_1_293B8(M709_LINKNODE *node);
void fn_1_293EC(M709_GOBJMAN *man, M709_TREEPAIR *pair);
void fn_1_29558(void);
void fn_1_29708(s32 id, void (*func)(void));
void fn_1_29810(s32 id, void (*func)(void));
M709_LINKNODE *fn_1_29918(s32 id);
s32 fn_1_299A4(s32 id);
void fn_1_29A98(s32 id, M709_VECTOR *out);
M709_TREE *fn_1_29BC8(M709_TREE *map, s16 del);
M709_TREE *fn_1_29C44(M709_TREE *map, s16 del);
M709_TREE *fn_1_29CC8(M709_TREE *map, s16 del);
void fn_1_29D44(M709_TREENODE **result, M709_TREE *map, s32 *key);
M709_TREEPAIR *fn_1_29E50(M709_TREE *map, s32 *key);
u8 fn_1_29F78(M709_TREE *map, s32 *key);
void fn_1_2A0BC(M709_TREENODE **result, M709_TREE *map, s32 *key);
void fn_1_2A1C8(M709_TREE *map, M709_TREENODE *node);
void *fn_1_2A628(void *tree);
void *fn_1_2A630(void *tree);
void fn_1_2A634(M709_INSRESULT *result, M709_TREE *map, M709_TREEPAIR *pair);
void fn_1_2A788(M709_TREE *map, u8 *comp, u8 *alloc);
void fn_1_2A7C8(M709_TREE *map, M709_TREENODE *node);
void *fn_1_2AC28(void *tree);
void *fn_1_2AC30(void *tree);
void fn_1_2AC34(M709_INSRESULT *result, M709_TREE *map, M709_TREEPAIR *pair);
void fn_1_2AD88(M709_TREE *map, u8 *comp, u8 *alloc);
M709_TREENODE *fn_1_2ADC8(M709_TREE *map, M709_TREENODE *parent, u8 left, u8 leftmost, M709_TREEPAIR *pair);
M709_TREENODE *fn_1_2AF30(M709_TREE *map, M709_TREENODE *parent, u8 left, u8 leftmost, M709_TREEPAIR *pair);
void fn_1_2B098(M709_TREE *map, M709_TREENODE **it);
void *fn_1_2B1D4(void *obj, s16 del);
void fn_1_2B230(M709_LINKNODE *list, void (*func)(M709_LINKNODE *));
M709_LINKNODE *fn_1_2B320(M709_LINKNODE *node, s16 del);
void fn_1_2B378(void *alloc);
void fn_1_2B37C(void *alloc);
void fn_1_2B380(void *alloc);
void fn_1_2B384(void *alloc);
void fn_1_2B388(void *alloc, void *ptr);
void fn_1_2B3B0(void *alloc);
void fn_1_2B3B4(void *alloc, void *ptr);
void fn_1_2B3DC(void *alloc);
M709_HOOKOBJ *fn_1_2B3E0(M709_HOOKOBJ *obj);
M709_HOOKOBJ *fn_1_2B434(M709_HOOKOBJ *obj, s16 del);
void fn_1_2B4A8(HU3D_MODEL *model, Mtx *mtx);
void fn_1_2B4EC(M709_LINKNODE *node);
M709_LINKNODE *fn_1_2B4F8(M709_LINKNODE *node, s16 del);
void fn_1_2B55C(M709_LINKNODE *node);
void fn_1_2B580(M709_LINKNODE *node, M709_LINKNODE *head);
void fn_1_2B5B0(M709_LINKNODE *node, M709_LINKNODE *head);
void fn_1_2B5E0(M709_LINKNODE *src, M709_LINKNODE *dst);
void fn_1_2B668(M709_LINKNODE *list, u8 (*comp)(M709_LINKNODE *, M709_LINKNODE *));
M709_LINKNODE *fn_1_2B720(u8 (*comp)(M709_LINKNODE *, M709_LINKNODE *), M709_LINKNODE *list);
M709_LINKNODE *fn_1_2BDC8(M709_LINKNODE **list);
M709_LINKNODE *fn_1_2BE1C(u8 (*comp)(M709_LINKNODE *, M709_LINKNODE *), M709_LINKNODE *a, M709_LINKNODE *b);
M709_MGCORE *fn_1_2BEC8(M709_MGCORE *core);
M709_MGCORE *fn_1_2BF4C(M709_MGCORE *core, s16 del);
void fn_1_2C054(M709_MGCORE *core, s32 objMax, s32 prio);
void fn_1_2C0D8(M709_MGCORE *core);
void fn_1_2C140(void);
void fn_1_2C154(OMOBJ *obj);
u8 fn_1_2C1F8(M709_MGCORE *core);
void fn_1_2C264(OMOBJ *obj);
void fn_1_2C360(s32 player);
BOOL fn_1_2C3D4(s32 player);
void fn_1_2C448(void);
void fn_1_2C4A8(void);
u8 fn_1_2C508(void);
void fn_1_2C584(void);
void fn_1_2C764(s32 mes);
void fn_1_2C7E4(void);
void fn_1_2C810(void);
void fn_1_2C83C(void);
void fn_1_2C860(void);
void fn_1_2C864(M709_THREAD *thread);
void fn_1_2C8C4(M709_THREAD *thread);
void *fn_1_2C924(void *obj, s16 del);
void fn_1_2C980(void);
void fn_1_2CA00(M709_MGCORE *core);
void fn_1_2CA04(M709_MODEL *model);
M709_MODEL *fn_1_2CA80(M709_MODEL *model, void *data);
M709_MODEL *fn_1_2CB1C(M709_MODEL *model, u32 dataNum);
void fn_1_2CB60(M709_MODEL *model, u32 dataNum);
M709_MODEL *fn_1_2CC00(M709_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_2CC9C(s32 type);
M709_MODEL *fn_1_2CD08(M709_MODEL *model, s32 charNo, s32 type);
M709_MODEL *fn_1_2CE1C(M709_MODEL *model, M709_MODEL *src);
M709_MODEL *fn_1_2CECC(M709_MODEL *model, M709_MODEL *src);
void fn_1_2CF80(M709_MODEL *model, s16 id);
void fn_1_2CFC8(M709_MODEL *model, u32 attr);
void fn_1_2D000(M709_MODEL *model, u32 attr);
u32 fn_1_2D038(M709_MODEL *model);
void fn_1_2D06C(M709_MODEL *model, M709_XFORMOBJ *obj);
void fn_1_2D0E8(M709_MODEL *model, HuVecF *pos);
void fn_1_2D130(M709_MODEL *model, HuVecF *pos);
void fn_1_2D178(M709_MODEL *model, HuVecF *rot);
void fn_1_2D1C0(M709_MODEL *model, HuVecF *rot);
void fn_1_2D208(M709_MODEL *model, float rotY);
float fn_1_2D258(M709_MODEL *model);
void fn_1_2D294(M709_MODEL *model, HuVecF *scale);
void fn_1_2D2DC(M709_MODEL *model, float scale);
void fn_1_2D324(M709_MODEL *model, float tpLvl);
void fn_1_2D35C(M709_MODEL *model, s16 layer);
void fn_1_2D394(M709_MODEL *model, u16 camBit);
u8 fn_1_2D3CC(M709_MODEL *model, u16 camBit);
s16 fn_1_2D418(M709_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
void fn_1_2D480(M709_MODEL *model, u8 dynamic);
void fn_1_2D4C4(M709_MODEL *model, HuVecF *amb);
void fn_1_2D508(M709_MODEL *model, void *hookData);
MtxPtr fn_1_2D528(M709_MODEL *model);
void fn_1_2D548(M709_MODEL *model, Mtx mtx);
void fn_1_2D5B0(M709_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_2D5F4(M709_MODEL *model, char *objName);
void fn_1_2D640(M709_MODEL *model, M709_VECTOR *out);
void fn_1_2D6EC(M709_MODEL *model, M709_VECTOR *out, char *exclude);
M709_VECTOR *fn_1_2D784(M709_VECTOR *vec, s16 del);
M709_VECTOR *fn_1_2D818(M709_VECTOR *vec, s16 del);
void fn_1_2D8A4(M709_MODEL *model, M709_VECTOR *out, M709_VECTOR *exclude);
void fn_1_2DA20(M709_MODEL *model);
void fn_1_2DA50(M709_MODEL *model, char *objName);
void fn_1_2DAB4(M709_MODEL *model, char *objName);
void fn_1_2DB18(M709_MODEL *model);
void fn_1_2DB48(M709_MODEL *model);
void fn_1_2DB78(M709_MODEL *model, char *objName);
void fn_1_2DBB0(M709_MODEL *model);
void fn_1_2DBE0(M709_MODEL *model, char *objName);
void fn_1_2DC44(M709_MODEL *model, char *objName);
void fn_1_2DCA4(M709_MODEL *model, char *objName);
void fn_1_2DD04(M709_MODEL *model, char *objName);
void fn_1_2DD98(M709_MODEL *model, char *objName);
void fn_1_2DE2C(M709_MODEL *model, char *objName, HuVecF *pos);
void fn_1_2DE7C(M709_MODEL *model, float time);
void fn_1_2DEB4(M709_MODEL *model, float time);
void fn_1_2DEEC(M709_MODEL *model, float time);
void fn_1_2DF24(M709_MODEL *model, float start, float end);
float fn_1_2DF9C(M709_MODEL *model);
float fn_1_2E020(M709_MODEL *model);
float fn_1_2E054(M709_MODEL *model);
float fn_1_2E088(M709_MODEL *model);
float fn_1_2E0BC(M709_MODEL *model);
float fn_1_2E0F0(M709_MODEL *model);
void fn_1_2E124(M709_MODEL *model, float speed, u8 perSecond);
void fn_1_2E22C(M709_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_2E2CC(M709_MODEL *model);
u8 fn_1_2E334(M709_MODEL *model);
u8 fn_1_2E45C(M709_MODEL *model);
void fn_1_2E4A0(M709_MODEL *model);
void fn_1_2E4D0(M709_MODEL *model);
void fn_1_2E500(M709_MODEL *model, char *objName, u32 attr);
void fn_1_2E540(M709_MODEL *model, char *objName, s16 hookId);
void fn_1_2E580(M709_MODEL *model);
void fn_1_2E5B0(M709_MODEL *model, char *objName, s16 id);
void fn_1_2E604(void);
void fn_1_2E618(void);
M709_MOTMODEL *fn_1_2E6BC(M709_MOTMODEL *mm, u32 dataNum);
M709_VECTOR *fn_1_2E728(M709_VECTOR *vec, s16 del);
M709_VECTOR *fn_1_2E788(M709_VECTOR *vec, s16 del);
M709_MOTMODEL *fn_1_2E7E0(M709_MOTMODEL *mm, M709_MODEL *src);
M709_MOTMODEL *fn_1_2E84C(M709_MOTMODEL *mm, s16 del);
void fn_1_2E8D8(M709_MOTMODEL *mm, u32 dataNum);
void fn_1_2E974(M709_MOTMODEL *mm, u32 *list, s32 num);
void fn_1_2EA38(M709_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_2EB2C(M709_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr);
void fn_1_2EC40(M709_MOTMODEL *mm, u32 dataNum);
void fn_1_2ECB8(M709_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_2ED88(M709_MOTMODEL *mm, u32 dataNum, u16 attr);
u8 fn_1_2EDC4(M709_MOTMODEL *mm);
u8 fn_1_2EE08(M709_MOTENT *ent, u32 dataNum);
s16 fn_1_2EE1C(M709_MOTMODEL *mm, u32 dataNum);
void fn_1_2EF98(M709_VECTOR *vec, M709_MOTENT *pos, u32 num, M709_MOTENT *value);
void *fn_1_2F5D0(M709_VECTOR *vec, s16 del);
void fn_1_2F65C(M709_VECTOR *vec);
void fn_1_2F6B8(M709_MT *mt, u32 seed);
void fn_1_2F72C(M709_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_2F8F0(M709_MT *mt);
s32 fn_1_2FA7C(M709_MT *mt);
float fn_1_2FC14(M709_MT *mt);
float fn_1_2FDD8(M709_MT *mt);
float fn_1_2FF9C(M709_MT *mt);
double fn_1_30170(M709_MT *mt);
float fn_1_304E8(M709_MT *mt);
void fn_1_306B8(u32 seed);
s32 fn_1_306E8(void);
s32 fn_1_30710(s32 max);
float fn_1_3076C(void);
float fn_1_30794(float max);
float fn_1_307CC(float min, float max);
void fn_1_3081C(void);
/* game.c: erase one entry from a string vector, returning the next */
char **fn_1_2E62C(M709_VECTOR *vec, char **pos);

void fn_1_31330(void);
s32 fn_1_31334(void);
M709_THREAD *fn_1_31358(M709_THREAD *th, u32 stackSize);
M709_THREAD *fn_1_313D4(M709_THREAD *th, s16 del);
u8 fn_1_31438(M709_THREAD *th);
s32 fn_1_31480(M709_THREAD *th, s32 value);
s32 fn_1_31504(M709_THREAD *th, s32 value);
void *fn_1_31564(void *arg);
M709_OSTHREAD *fn_1_315C0(M709_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M709_OSTHREAD *fn_1_31648(M709_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_316C4(M709_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M709_OSTHREAD *fn_1_31788(M709_OSTHREAD *th, s16 del);
u32 fn_1_318A0(M709_OSTHREAD *th);
BOOL fn_1_31940(u32 *stack, s32 mode);
void fn_1_319B4(u32 *stack, u32 words);
/* grafted from m741 and m784 */
void fn_1_1BD54(u16 mask);
void fn_1_1BE78(u16 mask, float aspect);
float fn_1_1BF44(float *x0, float *x1, float y0, float y1);
void fn_1_1C058(float *a, float *b, float max, float min);
void fn_1_1C1F4(u16 mask, s32 x0, s32 x1, s32 y0, s32 y1);
void fn_1_1C978(s32 layout);
void fn_1_1CA78(BOOL on);
void fn_1_1CAB4(BOOL on);
void fn_1_1CAF0(u16 mask);
void fn_1_1CB10(u16 mask);
void fn_1_1CB34(float aspect);
float fn_1_1CB44(float h, float w);
void fn_1_1CB6C(s32 *xs, s32 *ys, s32 nx, s32 ny);
void fn_1_1CC48(s32 overlap);
s32 fn_1_1CC58(void);
void fn_1_1CC68(s32 x);
void fn_1_1CCAC(s32 y);
void fn_1_1CCF0(s32 x, s32 y);
void fn_1_1CD28(s32 *xs, s32 nx);
void fn_1_1CD70(s32 *ys, s32 ny);
void fn_1_1CDB8(s32 *xs, s32 *ys, s32 nx, s32 ny);
void fn_1_21D94(M709_CAMERA *cam, M709_CAMQUAT *src);
void fn_1_21E34(M709_CAMERA *cam, M709_CAMQUAT *dst);
void fn_1_21E98(M709_CAMERA *cam, M709_CAMQUAT *a, M709_CAMQUAT *b, float t);
void fn_1_21FA8(M709_CAMERA *cam, M709_CAMERA *a, M709_CAMERA *b, float t);
M709_EVRECV *fn_1_27B68(M709_EVRECV *recv, s16 del);
M709_MODEL *fn_1_22634(M709_MODEL *model, s16 del);


#endif
