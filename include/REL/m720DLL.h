#ifndef M720DLL_H
#define M720DLL_H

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
typedef struct M720_WRAPANGLE_s {
    float min; /* 0x00 */
    float max; /* 0x04 */
    float range; /* 0x08 */
    float value; /* 0x0C */
} M720_WRAPANGLE;

typedef struct M720_COMPAD_s {
    u16 camBit; /* 0x00 */
    M720_WRAPANGLE dir; /* 0x04 */
    float stickX; /* 0x14 */
    float stickY; /* 0x18 */
    u32 btnDown; /* 0x1C */
    u32 btn; /* 0x20 */
} M720_COMPAD;

typedef struct M720_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M720_PANINFO;

typedef struct M720_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M720_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M720_FILE_s {
    u8 data[0x50];
} M720_FILE;
extern M720_FILE __files[];
#define M720_STDERR (&__files[2])
int fprintf(M720_FILE *file, const char *fmt, ...);
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, s32 wrapS, s32 wrapT, s32 filter);

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M720_TREENODE_s {
    struct M720_TREENODE_s *left; /* 0x00 */
    struct M720_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M720_TREENODE;

typedef struct M720_TREE_s {
    u32 size; /* 0x00 */
    M720_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M720_TREENODE *leftmost; /* 0x0C */
} M720_TREE;

typedef struct M720_TREEPAIR_s {
    u32 key;
    void *value;
} M720_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M720_MEMBLOCK_s {
    struct M720_MEMBLOCK_s *next; /* 0x00 */
    struct M720_MEMBLOCK_s *prev; /* 0x04 */
    struct M720_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x10];
} M720_MEMBLOCK;

typedef struct M720_MEMMAN_s {
    M720_MEMBLOCK *freeList; /* 0x00 */
    M720_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M720_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M720_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M720_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M720_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M720_VECTOR;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M720_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M720_FITVIEW;

typedef struct M720_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M720_FITTARGET;

typedef struct M720_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M720_VECTOR pts; /* 0x34: HuVecF */
    M720_VECTOR rad; /* 0x40: float */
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
} M720_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M720_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M720_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M720_SET_s {
    u32 size; /* 0x00 */
    M720_TREENODE *root; /* 0x04: the header node's left */
    M720_TREENODE *leftmost; /* 0x08 */
} M720_SET;

typedef struct M720_CHNODE_s {
    struct M720_CHNODE_s *left; /* 0x00 */
    struct M720_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    s32 ch; /* 0x0C */
    M720_SET set; /* 0x10 */
} M720_CHNODE;

typedef struct M720_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M720_EVMSG;

typedef struct M720_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M720_EVENT;

typedef struct M720_EVQUEUE_s {
    M720_VECTOR events; /* 0x00: M720_EVENT */
    u8 comp; /* 0x0C */
} M720_EVQUEUE;

typedef struct M720_BROADCASTER_s {
    M720_TREE channels; /* 0x00 */
    M720_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M720_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M720_EVRECV_s {
    void **vtbl;
} M720_EVRECV;

/* An event dispatcher (not in m702): handlers registered by the event's first parameter. */
typedef struct M720_EVHANDLER_s {
    void **vtbl; /* vtbl[2] dtor, vtbl[3] OnEvent(self, msg) */
} M720_EVHANDLER;

typedef struct M720_EVDISPATCH_s {
    M720_EVRECV base; /* 0x00 */
    M720_TREE *handlers; /* 0x04 */
} M720_EVDISPATCH;

typedef struct M720_EVFUNC_s {
    u8 (*func)(M720_EVRECV *recv, M720_EVMSG *msg);
    M720_EVMSG *msg;
} M720_EVFUNC;

typedef struct M720_INSRESULT_s {
    void *node;
    u8 inserted;
} M720_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M720_CHPAIR_s {
    s32 ch;
    M720_SET set;
} M720_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M720_DEBUGCAM_s {
    M720_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M720_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M720_LINKNODE_s {
    struct M720_LINKNODE_s *prev; /* 0x00 */
    struct M720_LINKNODE_s *next; /* 0x04 */
} M720_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M720_LISTENER_s {
    M720_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M720_LISTENER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M720_GOBJMAN_s {
    M720_TREE lists; /* 0x00: map<s32, M720_LINKNODE *> */
    M720_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M720_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M720_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (the main object). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M720_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M720_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M720_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M720_MT;

/* sphere.cpp (math.c): a sphere. */
typedef struct M720_SPHERE_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M720_SPHERE;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M720_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} OSSemaphore;
void OSInitSemaphore(OSSemaphore *sem, s32 count);
s32 OSWaitSemaphore(OSSemaphore *sem);
s32 OSSignalSemaphore(OSSemaphore *sem);

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M720_OSTHREAD_s {
    OSThread thread; /* 0x000: 0x310 in this SDK's header, 0x318 in the game's */
    u32 threadPad[2]; /* 0x310 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M720_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M720_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M720_OSTHREAD os; /* 0x008 */
    OSSemaphore sem; /* 0x328 */
    s32 value; /* 0x334 */
} M720_THREAD;

/* timer.cpp: a minigame timer. */
typedef struct M720_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M720_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M720_MODEL_s {
    s16 id; /* 0x00 */
} M720_MODEL;

/* A motion loaded for a model, by data number. */
typedef struct M720_MOTENT_s {
    u32 dataNum; /* 0x00 */
    s16 motId; /* 0x04 */
} M720_MOTENT;

/* A model with the joint motions loaded for it (vector of M720_MOTENT at 0x4). */
typedef struct M720_MOTMODEL_s {
    M720_MODEL model; /* 0x00 */
    M720_VECTOR mots; /* 0x04 */
} M720_MOTMODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M720_HOOKOBJ_s {
    M720_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M720_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's a helper applies it to a model). */
typedef struct M720_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M720_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M720_CAMMOTION_s {
    M720_MODEL model; /* 0x00 */
    M720_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M720_CAMMOTION;

typedef struct M720_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M720_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M720_CHARMODEL_s {
    M720_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M720_VECTOR motions; /* 0x08: M720_CHARMOT */
} M720_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M720_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M720_CHARMODEL chr; /* 0x04 */
} M720_PLAYER;

typedef struct M720_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M720_CHARMOTFUNC;

/* __register_global_object chain entry. */
typedef struct M720_DTORLINK_s {
    struct M720_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M720_DTORLINK;

/* scorebox.cpp (not in m702): a score box sprite group that stays inside its bounds. */
typedef struct M720_SCOREBOX_s {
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
} M720_SCOREBOX;
/* ---- The game (game.c) ---- */

double fn_1_26C0(double sec);
s32 fn_1_26D4(s32 sec);
void fn_1_64F8(M720_VECTOR *vec, u32 *pos, s32 num, u32 *value);
void fn_1_1FD8(M720_VECTOR *vec, s16 *pos, s32 num, s16 *value);

HU3D_CAMERA *fn_1_10B64(u16 mask);
M720_PANINFO *fn_1_10BC8(u16 mask);
float fn_1_10C2C(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M720_PANINFO *info);
s32 fn_1_10D80(float dist);
s16 fn_1_10E74(HuVecF *screen, M720_PANINFO *info);
s32 fn_1_10F64(s32 seNo);
void fn_1_10F8C(s32 seNo);
void fn_1_10FB4(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_10FE0(void);
void fn_1_10FE4(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_11044(s32 layout);
s32 fn_1_1146C(u16 camMask, HuVecF *pos);
s16 fn_1_115F0(u16 mask, HuVecF *pos);
void fn_1_11888(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_11C68(u16 mask, s32 seId, HuVecF *pos);
void fn_1_11F28(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_121F0(u16 mask, s32 seId, HuVecF *pos);
void fn_1_125E8(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_129E8(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_12CB8(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_12F78(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_13118(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_132B0(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_136FC(s32 seNo, s16 pitch);
M720_TREE *fn_1_13734(void);
M720_TREE *fn_1_137B4(M720_TREE *tree, s16 del);
void fn_1_13838(void);
ANIMDATA *fn_1_138D4(u32 dataNum);
M720_TREE *fn_1_13994(void);
void fn_1_13A14(void);
void fn_1_13AB0(u32 *dataNum, s32 num);
ANIMDATA *fn_1_13BA0(u32 dataNum);
void fn_1_13C7C(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M720_TREE *fn_1_13DC4(M720_TREE *tree, s16 del);
M720_TREEPAIR *fn_1_13E40(M720_TREE *tree, u32 *key);
void fn_1_13F68(M720_TREENODE **result, M720_TREE *tree, u32 *key);
void fn_1_14074(M720_TREE *tree, M720_TREENODE *node);
void *fn_1_144D4(M720_TREE *tree);
void *fn_1_144DC(M720_TREE *tree);
M720_TREE *fn_1_144E0(M720_TREE *tree, u8 *comp, u8 *alloc);
M720_TREENODE *fn_1_14520(M720_TREE *tree, M720_TREENODE *parent, u8 left, u8 leftmost, M720_TREEPAIR *pair);
void fn_1_14688(M720_TREENODE *x, M720_TREENODE *root);
void fn_1_14AC8(M720_TREENODE *x, M720_TREENODE **root);
void fn_1_14B90(M720_TREENODE *x, M720_TREENODE **root);
M720_TREE *fn_1_14C58(M720_TREE *tree, s16 del);
void fn_1_14CB4(void *alloc);
void fn_1_14CB8(M720_TREE *tree);
void fn_1_14CBC(void *alloc, M720_TREENODE *node, s32 num);
void fn_1_14CE4(void *alloc, void *pair);
void *fn_1_14CE8(s32 size);
void fn_1_14D6C(void);
asm s32 fn_1_14E38(register void *ptmf);
asm s32 fn_1_14E68(register void *a, register void *b);
asm void fn_1_14EA4(void);
asm void fn_1_14ED8(void);
asm void fn_1_14F0C(void);
asm void fn_1_14F34(void);
asm void *fn_1_14F5C(register s32 offset, register void *src, register void *dst);
void *fn_1_14F80(u32 size);
void *fn_1_15000(u32 size);
void fn_1_15080(void *ptr);
void fn_1_150E4(void *ptr);
void *fn_1_15148(M720_MEMMAN *man, M720_MEMBLOCK *block, s32 size);
M720_MEMMAN *fn_1_151DC(void *buf, s32 size);
void fn_1_1522C(M720_MEMMAN *man, void *ptr);
void fn_1_15310(M720_MEMMAN *man, M720_MEMBLOCK *block);
void fn_1_15354(M720_MEMMAN *man, void *start, s32 size);
void *fn_1_153CC(M720_MEMMAN *man, u32 size);
M720_MEMBLOCK *fn_1_15434(M720_MEMMAN *man, u32 size);
M720_COMPAD *fn_1_1548C(M720_COMPAD *pad, u16 camBit, float dir);
M720_COMPAD *fn_1_15520(M720_COMPAD *pad, s16 del);
void fn_1_1556C(M720_COMPAD *pad, float dir);
void fn_1_155D4(M720_COMPAD *pad, u32 btn);
void fn_1_155E4(M720_COMPAD *pad, u32 btn);
void fn_1_155F4(M720_COMPAD *pad);
void fn_1_15604(M720_COMPAD *pad);
void fn_1_15614(M720_COMPAD *pad);
void fn_1_15624(M720_COMPAD *pad, HuVecF *dir, float rate);
void fn_1_15854(M720_COMPAD *pad, MGPLAYER *player);
void fn_1_159F0(M720_COMPAD *pad);
void fn_1_15A3C(M720_WRAPANGLE *a, float x);
float fn_1_15A78(M720_WRAPANGLE *a, float x);
void fn_1_15AB4(M720_WRAPANGLE *a, float x, double rate);
float fn_1_15B28(M720_WRAPANGLE *a, float x);
float fn_1_15BC4(M720_WRAPANGLE *a);
M720_WRAPANGLE *fn_1_15BCC(M720_WRAPANGLE *a, float lo, float hi, float x);
float fn_1_15D30(M720_WRAPANGLE *a, float from, float to);
void fn_1_15F48(M720_CAMERA *cam, float pitch, float yaw);
void fn_1_1600C(M720_CAMERA *cam, float pitch);
void fn_1_16264(M720_CAMERA *cam, float roll);
void fn_1_162D0(M720_CAMERA *cam);
void fn_1_1632C(M720_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_163D4(M720_CAMERA *cam, Mtx out);
void fn_1_16428(M720_CAMERA *cam, HuVecF *ofs);
void fn_1_16490(M720_CAMERA *cam, HuVecF *ofs);
void fn_1_164E4(M720_CAMERA *cam);
void fn_1_16578(M720_CAMERA *cam, HuVecF *pos);
void fn_1_165E4(M720_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_1669C(M720_CAMERA *cam, u16 bit);
void fn_1_166DC(M720_CAMERA *cam, u16 bit);
void fn_1_1671C(M720_CAMERA *cam);
float fn_1_16754(M720_CAMERA *cam, M720_FITVIEW *view, M720_VECTOR *targets);
M720_CAMFIT *fn_1_16820(M720_CAMFIT *fit, s16 del);
M720_VECTOR *fn_1_168EC(M720_VECTOR *vec, s16 del);
M720_VECTOR *fn_1_16980(M720_VECTOR *vec, s16 del);
float fn_1_16A0C(M720_CAMERA *cam, M720_FITVIEW *view, M720_FITTARGET *target);
M720_VECTOR *fn_1_16B48(M720_VECTOR *vec, s16 del);
M720_VECTOR *fn_1_16BDC(M720_VECTOR *vec, s16 del);
void fn_1_16C68(M720_CAMFIT *fit, M720_CAMERA *cam, M720_FITVIEW *view, M720_VECTOR *targets);
s32 fn_1_16CF8(M720_CAMFIT *fit, M720_CAMERA *cam, M720_VECTOR *targets);
void fn_1_16EC0(M720_CAMFIT *fit, M720_FITVIEW *view);
void fn_1_17060(M720_CAMFIT *fit);
void fn_1_17338(M720_CAMFIT *fit);
void fn_1_1740C(M720_CAMFIT *fit, M720_FITVIEW *view);
void fn_1_1771C(M720_CAMFIT *fit, M720_CAMERA *cam);
void fn_1_177E4(M720_FITVIEW *view);
void fn_1_17878(M720_FITVIEW *view, u16 bit);
void fn_1_178F0(M720_FITVIEW *view, u16 bit);
M720_VECTOR *fn_1_17948(M720_VECTOR *vec, s16 del);
M720_VECTOR *fn_1_179A8(M720_VECTOR *vec, s16 del);
void fn_1_17A00(M720_VECTOR *vec, s32 num, void *value);
void fn_1_17AF8(M720_VECTOR *vec, u32 num);
void fn_1_17C2C(M720_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void fn_1_18220(M720_VECTOR *vec, u32 num);
void fn_1_18444(M720_VECTOR *vec);
void *fn_1_184A0(M720_VECTOR *vec, s16 del);
M720_CAMMOTION *fn_1_18544(M720_CAMMOTION *cam, u32 dataNum, u16 camBit);
M720_CAMMOTION *fn_1_185DC(M720_CAMMOTION *cam, s16 del);
void fn_1_1866C(M720_CAMMOTION *cam, u16 camBit);
void fn_1_186F8(M720_CAMMOTION *cam, u16 camBit);
void fn_1_18754(M720_CAMMOTION *cam);
u8 fn_1_187A8(M720_CAMMOTION *cam);
float fn_1_187DC(M720_CAMMOTION *cam);
void fn_1_18854(M720_CAMMOTION *cam);
void fn_1_188B4(M720_LISTENER *listener);
M720_CAMMOTION *fn_1_188BC(M720_LISTENER *listener, s16 del);
M720_MODEL *fn_1_188C4(M720_MODEL *model, s16 del);
M720_CHARMODEL *fn_1_1891C(M720_CHARMODEL *chr, s32 charNo, s32 type);
M720_VECTOR *fn_1_189A8(M720_VECTOR *vec, s16 del);
M720_VECTOR *fn_1_18A08(M720_VECTOR *vec, s16 del);
M720_CHARMODEL *fn_1_18A60(M720_CHARMODEL *chr);
M720_CHARMODEL *fn_1_18AB8(M720_CHARMODEL *chr, s16 del);
void fn_1_18BCC(M720_CHARMODEL *chr, s16 id, s32 charNo);
void fn_1_18C10(M720_CHARMODEL *chr, u32 dataNum);
void fn_1_18CA0(M720_CHARMODEL *chr, u32 *dataNum, s32 num);
void fn_1_18D58(M720_CHARMODEL *chr, u32 dataNum, u32 attr);
void fn_1_18E28(M720_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr);
void fn_1_18F18(M720_CHARMODEL *chr, u32 dataNum, u16 attr);
void fn_1_18F54(M720_CHARMODEL *chr, float time);
float fn_1_18F90(M720_CHARMODEL *chr);
float fn_1_18FFC(M720_CHARMODEL *chr);
u8 fn_1_19030(M720_CHARMODEL *chr);
u32 fn_1_19074(M720_CHARMODEL *chr);
void fn_1_190B0(M720_CHARMODEL *chr, u32 dataNum);
void fn_1_19104(M720_CHARMODEL *chr);
void fn_1_1914C(M720_CHARMODEL *chr);
u8 fn_1_19194(M720_CHARMOT *entry, u32 dataNum);
s16 fn_1_191A8(M720_CHARMODEL *chr, u32 dataNum);
void fn_1_1933C(M720_CHARMOT *begin, M720_CHARMOT *end, M720_CHARMOTFUNC *func);
void fn_1_193B4(M720_VECTOR *vec, M720_CHARMOT *pos, s32 num, M720_CHARMOT *value);
void *fn_1_199EC(M720_VECTOR *vec, s16 del);
void fn_1_19A78(M720_VECTOR *vec);
void fn_1_19AD4(void);
void fn_1_19AD8(void);
M720_DEBUGCAM *fn_1_19ADC(M720_DEBUGCAM *dbg);
void fn_1_19B40(M720_DEBUGCAM *dbg, s32 a, s32 b);
M720_CAMERA *fn_1_19B44(M720_CAMERA *dst, M720_CAMERA *src);
M720_BROADCASTER *fn_1_19BA4(M720_BROADCASTER *bc);
M720_EVQUEUE *fn_1_19C5C(M720_EVQUEUE *queue, s16 del);
M720_EVQUEUE *fn_1_19CC4(M720_EVQUEUE *queue, s16 del);
M720_VECTOR *fn_1_19D24(M720_VECTOR *vec, s16 del);
M720_TREE *fn_1_19D7C(M720_TREE *map, s16 del);
M720_BROADCASTER *fn_1_19E00(M720_BROADCASTER *bc, s16 del);
void fn_1_19ECC(M720_TREE *map, s32 ch, void *value);
M720_CHPAIR *fn_1_1A078(M720_CHPAIR *pair, s16 del);
M720_CHPAIR *fn_1_1A10C(M720_CHPAIR *pair, s16 del);
void fn_1_1A1A0(M720_TREE *map, void *value);
void *fn_1_1A230(void *owner);
void *fn_1_1A304(void *owner, s16 del);
void fn_1_1A408(void);
void fn_1_1A4D8(M720_BROADCASTER *bc, M720_EVMSG *msg);
u8 fn_1_1A6A0(M720_EVRECV *recv, M720_EVMSG *msg);
void fn_1_1A6E0(M720_EVMSG *msg, float delay);
M720_EVRECV *fn_1_1A95C(M720_EVRECV *recv);
M720_EVRECV *fn_1_1A978(M720_EVRECV *recv, s16 del);
void fn_1_1AA64(M720_EVRECV *recv, s32 ch);
void fn_1_1AAB8(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_1AD7C(s32 ch, s32 p1, float delay);
M720_TREE *fn_1_1B034(M720_TREE *map, s16 del);
M720_SET *fn_1_1B0B0(M720_SET *set, s16 del);
u8 fn_1_1B12C(M720_SET *set, void **value);
void fn_1_1B1C8(M720_CHNODE **result, M720_TREE *map, s32 *ch);
void fn_1_1B2D4(M720_TREENODE **it);
void fn_1_1B38C(M720_TREE *map, M720_CHNODE *node);
void *fn_1_1BB54(void *tree);
void *fn_1_1BB5C(void *tree);
void *fn_1_1BB60(void *tree);
void *fn_1_1BB68(void *tree);
void fn_1_1BB6C(M720_INSRESULT *result, M720_TREE *map, void *pair);
void *fn_1_1BCC0(M720_TREE *map, u8 *comp, u8 *alloc);
void fn_1_1BD00(M720_SET *set, M720_TREENODE *node);
void fn_1_1C160(M720_INSRESULT *result, M720_SET *set, void **value);
M720_SET *fn_1_1C29C(M720_SET *dst, M720_SET *src);
void *fn_1_1C3A0(M720_SET *set, u8 *comp, u8 *alloc);
void fn_1_1C3E0(M720_TREENODE **result, M720_SET *set, void **value);
M720_CHNODE *fn_1_1C4C8(M720_TREE *map, M720_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M720_TREENODE *fn_1_1C608(M720_SET *set, M720_TREENODE *parent, u8 left, u8 leftmost, void **value);
M720_TREENODE *fn_1_1C754(M720_SET *set, M720_TREENODE *src);
void fn_1_1CE44(u32 *parentColor, u8 red);
void fn_1_1CE70(M720_TREENODE *node, u8 red);
u8 fn_1_1CE9C(M720_TREENODE *node);
void fn_1_1CECC(u32 *parentColor, M720_TREENODE *parent);
void fn_1_1CEE0(M720_SET *set, M720_TREENODE **it);
void fn_1_1D01C(M720_TREENODE *z, M720_TREENODE *root);
void *fn_1_1DDFC(void *pair, s32 ch, M720_SET *set);
M720_SET *fn_1_1DE54(M720_SET *set, s16 del);
void *fn_1_1DED8(void *owner, s16 del);
float fn_1_1DF34(float frames);
void fn_1_1DF4C(void *alloc);
void fn_1_1DF50(void *alloc);
void fn_1_1DF54(void *alloc);
void fn_1_1DF58(void *alloc);
void fn_1_1DF5C(void *alloc);
void fn_1_1DF60(void *alloc, void *ptr);
void fn_1_1DF88(void *alloc);
void fn_1_1DF8C(void *alloc, void *ptr);
void fn_1_1DFB4(void *alloc, void *pair);
void fn_1_1DFE0(void *alloc, M720_CHPAIR *dst, M720_CHPAIR *src);
void *fn_1_1E034(M720_CHPAIR *dst, M720_CHPAIR *src);
M720_SET *fn_1_1E080(M720_SET *dst, M720_SET *src);
void fn_1_1E0BC(void *alloc, u32 *ptr, u32 *value);
void *fn_1_1E0F0(void *alloc, u32 num);
void *fn_1_1E154(M720_VECTOR *vec, s16 del);
void fn_1_1E1E0(M720_VECTOR *vec);
void fn_1_1E23C(M720_VECTOR *vec, M720_EVENT *first, M720_EVENT *last, u8 *alloc);
void fn_1_1E3BC(M720_VECTOR *vec, M720_EVENT *pos, s32 num, M720_EVENT *value);
void fn_1_1EAC0(M720_EVQUEUE *queue);
void fn_1_1EB44(M720_EVQUEUE *queue, M720_EVENT *event);
M720_EVQUEUE *fn_1_1EBD8(M720_EVQUEUE *queue, u8 *comp, M720_VECTOR *src);
void fn_1_1ECBC(M720_EVENT *first, M720_EVENT *last, u8 *comp);
void fn_1_1EDE4(M720_EVENT *first, M720_EVENT *last, u8 *comp);
void fn_1_1EF08(M720_EVENT *first, M720_EVENT *last, u8 *comp);
void fn_1_1F090(M720_EVENT *first, s32 len, s32 hole, M720_EVENT *value, u8 *comp);
void *fn_1_1F17C(void *a, void *b);
void fn_1_1F184(char *msg);
M720_EVDISPATCH *fn_1_1F1C0(M720_EVDISPATCH *disp, s32 ch);
M720_EVDISPATCH *fn_1_1F254(M720_EVDISPATCH *disp, s16 del);
void fn_1_1F394(M720_EVDISPATCH *disp, M720_EVHANDLER *handler, s32 key);
void fn_1_1F3FC(M720_EVDISPATCH *disp, M720_EVMSG *msg);
M720_TREE **fn_1_1F4A4(M720_TREE **owner, s16 del);
M720_TREE *fn_1_1F544(M720_TREE *tree, s16 del);
void fn_1_1F5C8(void *alloc, M720_TREENODE *node);
void fn_1_1F5F0(void *alloc, M720_TREEPAIR *pair);
M720_TREE *fn_1_1F5F4(M720_TREE *tree, s16 del);
M720_TREENODE **fn_1_1F670(M720_TREENODE **result, M720_TREE *tree, s32 *key);
M720_TREENODE **fn_1_1F708(M720_TREENODE **result, M720_TREE *tree, s32 *key);
void fn_1_1F7A0(M720_TREE *tree, M720_TREENODE *node);
void *fn_1_1FC00(M720_TREE *tree);
void *fn_1_1FC08(M720_TREE *tree);
M720_TREENODE **fn_1_1FC0C(M720_TREENODE **result, M720_TREE *tree, M720_TREEPAIR *pair);
M720_TREE *fn_1_1FCE0(M720_TREE *tree, u8 *comp, u8 *alloc);
M720_TREENODE *fn_1_1FD20(M720_TREE *tree, M720_TREENODE *parent, u8 left, u8 leftmost, M720_TREEPAIR *pair);
void fn_1_1FE88(void *alloc);
void fn_1_1FE8C(void *alloc);
M720_LISTENER *fn_1_1FE90(M720_LISTENER *obj, s32 eventId);
M720_LISTENER *fn_1_1FF14(M720_LISTENER *obj, s16 del);
M720_LISTENER *fn_1_1FF6C(M720_LISTENER *obj, s16 del);
M720_GOBJMAN *fn_1_1FFD8(M720_GOBJMAN *man);
M720_TREE *fn_1_20064(M720_TREE *map, s16 del);
M720_GOBJMAN *fn_1_200E8(M720_GOBJMAN *man, s16 del);
void fn_1_20314(M720_GOBJMAN *man, M720_LISTENER *obj);
void fn_1_203FC(M720_LINKNODE *node);
void fn_1_20430(M720_GOBJMAN *man, M720_TREEPAIR *pair);
void fn_1_2059C(void);
void fn_1_2074C(s32 id, void (*func)(void));
void fn_1_20854(s32 id, void (*func)(void));
M720_LINKNODE *fn_1_2095C(s32 id);
s32 fn_1_209E8(s32 id);
void fn_1_20ADC(s32 id, M720_VECTOR *out);
M720_TREE *fn_1_20C0C(M720_TREE *map, s16 del);
M720_TREE *fn_1_20C88(M720_TREE *map, s16 del);
M720_TREE *fn_1_20D0C(M720_TREE *map, s16 del);
void fn_1_20D88(M720_TREENODE **result, M720_TREE *map, s32 *key);
M720_TREEPAIR *fn_1_20E94(M720_TREE *map, s32 *key);
u8 fn_1_20FBC(M720_TREE *map, s32 *key);
void fn_1_21100(M720_TREENODE **result, M720_TREE *map, s32 *key);
void fn_1_2120C(M720_TREE *map, M720_TREENODE *node);
void *fn_1_2166C(void *tree);
void *fn_1_21674(void *tree);
void fn_1_21678(M720_INSRESULT *result, M720_TREE *map, M720_TREEPAIR *pair);
void fn_1_217CC(M720_TREE *map, u8 *comp, u8 *alloc);
void fn_1_2180C(M720_TREE *map, M720_TREENODE *node);
void *fn_1_21C6C(void *tree);
void *fn_1_21C74(void *tree);
void fn_1_21C78(M720_INSRESULT *result, M720_TREE *map, M720_TREEPAIR *pair);
void fn_1_21DCC(M720_TREE *map, u8 *comp, u8 *alloc);
M720_TREENODE *fn_1_21E0C(M720_TREE *map, M720_TREENODE *parent, u8 left, u8 leftmost, M720_TREEPAIR *pair);
M720_TREENODE *fn_1_21F74(M720_TREE *map, M720_TREENODE *parent, u8 left, u8 leftmost, M720_TREEPAIR *pair);
void fn_1_220DC(M720_TREE *map, M720_TREENODE **it);
void *fn_1_22218(void *obj, s16 del);
void fn_1_22274(M720_LINKNODE *list, void (*func)(M720_LINKNODE *));
M720_LINKNODE *fn_1_22364(M720_LINKNODE *node, s16 del);
void fn_1_223BC(void *alloc);
void fn_1_223C0(void *alloc);
void fn_1_223C4(void *alloc);
void fn_1_223C8(void *alloc);
void fn_1_223CC(void *alloc, void *ptr);
void fn_1_223F4(void *alloc);
void fn_1_223F8(void *alloc, void *ptr);
void fn_1_22420(void *alloc);
M720_HOOKOBJ *fn_1_22424(M720_HOOKOBJ *obj);
M720_HOOKOBJ *fn_1_22478(M720_HOOKOBJ *obj, s16 del);
void fn_1_224EC(HU3D_MODEL *model, Mtx *mtx);
void fn_1_22530(M720_LINKNODE *node);
M720_LINKNODE *fn_1_2253C(M720_LINKNODE *node, s16 del);
void fn_1_225A0(M720_LINKNODE *node);
void fn_1_225C4(M720_LINKNODE *node, M720_LINKNODE *head);
void fn_1_225F4(M720_LINKNODE *node, M720_LINKNODE *head);
void fn_1_22624(M720_LINKNODE *src, M720_LINKNODE *dst);
void fn_1_226AC(M720_LINKNODE *list, u8 (*comp)(M720_LINKNODE *, M720_LINKNODE *));
M720_LINKNODE *fn_1_22764(u8 (*comp)(M720_LINKNODE *, M720_LINKNODE *), M720_LINKNODE *list);
M720_LINKNODE *fn_1_22E0C(M720_LINKNODE **list);
M720_LINKNODE *fn_1_22E60(u8 (*comp)(M720_LINKNODE *, M720_LINKNODE *), M720_LINKNODE *a, M720_LINKNODE *b);
M720_MGCORE *fn_1_22F0C(M720_MGCORE *core);
M720_MGCORE *fn_1_22F90(M720_MGCORE *core, s16 del);
void fn_1_23098(M720_MGCORE *core, s32 objMax, s32 prio);
void fn_1_2311C(M720_MGCORE *core);
void fn_1_23184(void);
void fn_1_23198(OMOBJ *obj);
u8 fn_1_2323C(M720_MGCORE *core);
void fn_1_232A8(OMOBJ *obj);
void fn_1_233A4(s32 player);
BOOL fn_1_23418(s32 player);
void fn_1_2348C(void);
void fn_1_234EC(void);
u8 fn_1_2354C(void);
void fn_1_235C8(void);
void fn_1_237A8(s32 mes);
void fn_1_23828(void);
void fn_1_23854(void);
void fn_1_23880(void);
void fn_1_238A4(void);
void fn_1_238A8(M720_THREAD *thread);
void fn_1_23908(M720_THREAD *thread);
void *fn_1_23968(void *obj, s16 del);
void fn_1_239C4(void);
void fn_1_23A44(M720_MGCORE *core);
void fn_1_23A48(M720_MODEL *model);
M720_MODEL *fn_1_23AC4(M720_MODEL *model, void *data);
M720_MODEL *fn_1_23B60(M720_MODEL *model, u32 dataNum);
void fn_1_23BA4(M720_MODEL *model, u32 dataNum);
M720_MODEL *fn_1_23C44(M720_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_23CE0(s32 type);
M720_MODEL *fn_1_23D4C(M720_MODEL *model, s32 charNo, s32 type);
M720_MODEL *fn_1_23E60(M720_MODEL *model, M720_MODEL *src);
M720_MODEL *fn_1_23F10(M720_MODEL *model, M720_MODEL *src);
void fn_1_23FC4(M720_MODEL *model, s16 id);
void fn_1_2400C(M720_MODEL *model, u32 attr);
void fn_1_24044(M720_MODEL *model, u32 attr);
u32 fn_1_2407C(M720_MODEL *model);
void fn_1_240B0(M720_MODEL *model, M720_XFORMOBJ *obj);
void fn_1_2412C(M720_MODEL *model, HuVecF *pos);
void fn_1_24174(M720_MODEL *model, HuVecF *pos);
void fn_1_241BC(M720_MODEL *model, HuVecF *rot);
void fn_1_24204(M720_MODEL *model, HuVecF *rot);
void fn_1_2424C(M720_MODEL *model, float rotY);
float fn_1_2429C(M720_MODEL *model);
void fn_1_242D8(M720_MODEL *model, HuVecF *scale);
void fn_1_24320(M720_MODEL *model, float scale);
void fn_1_24368(M720_MODEL *model, float tpLvl);
void fn_1_243A0(M720_MODEL *model, s16 layer);
void fn_1_243D8(M720_MODEL *model, u16 camBit);
u8 fn_1_24410(M720_MODEL *model, u16 camBit);
s16 fn_1_2445C(M720_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
void fn_1_244C4(M720_MODEL *model, u8 dynamic);
void fn_1_24508(M720_MODEL *model, HuVecF *amb);
void fn_1_2454C(M720_MODEL *model, void *hookData);
MtxPtr fn_1_2456C(M720_MODEL *model);
void fn_1_2458C(M720_MODEL *model, Mtx mtx);
void fn_1_245F4(M720_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_24638(M720_MODEL *model, char *objName);
void fn_1_24684(M720_MODEL *model, M720_VECTOR *out);
void fn_1_24730(M720_MODEL *model, M720_VECTOR *out, char *exclude);
M720_VECTOR *fn_1_247C8(M720_VECTOR *vec, s16 del);
M720_VECTOR *fn_1_2485C(M720_VECTOR *vec, s16 del);
void fn_1_248E8(M720_MODEL *model, M720_VECTOR *out, M720_VECTOR *exclude);
void fn_1_24A64(M720_MODEL *model);
void fn_1_24A94(M720_MODEL *model, char *objName);
void fn_1_24AF8(M720_MODEL *model, char *objName);
void fn_1_24B5C(M720_MODEL *model);
void fn_1_24B8C(M720_MODEL *model);
void fn_1_24BBC(M720_MODEL *model, char *objName);
void fn_1_24BF4(M720_MODEL *model);
void fn_1_24C24(M720_MODEL *model, char *objName);
void fn_1_24C88(M720_MODEL *model, char *objName);
void fn_1_24CE8(M720_MODEL *model, char *objName);
void fn_1_24D48(M720_MODEL *model, char *objName);
void fn_1_24DDC(M720_MODEL *model, char *objName);
void fn_1_24E70(M720_MODEL *model, char *objName, HuVecF *pos);
void fn_1_24EC0(M720_MODEL *model, float time);
void fn_1_24EF8(M720_MODEL *model, float time);
void fn_1_24F30(M720_MODEL *model, float time);
void fn_1_24F68(M720_MODEL *model, float start, float end);
float fn_1_24FE0(M720_MODEL *model);
float fn_1_25064(M720_MODEL *model);
float fn_1_25098(M720_MODEL *model);
float fn_1_250CC(M720_MODEL *model);
float fn_1_25100(M720_MODEL *model);
float fn_1_25134(M720_MODEL *model);
void fn_1_25168(M720_MODEL *model, float speed, u8 perSecond);
void fn_1_25270(M720_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_25310(M720_MODEL *model);
u8 fn_1_25378(M720_MODEL *model);
u8 fn_1_254A0(M720_MODEL *model);
void fn_1_254E4(M720_MODEL *model);
void fn_1_25514(M720_MODEL *model);
void fn_1_25544(M720_MODEL *model, char *objName, u32 attr);
void fn_1_25584(M720_MODEL *model, char *objName, s16 hookId);
void fn_1_255C4(M720_MODEL *model);
void fn_1_255F4(M720_MODEL *model, char *objName, s16 id);
void fn_1_25648(void);
void fn_1_2565C(void);
M720_MOTMODEL *fn_1_25700(M720_MOTMODEL *mm, u32 dataNum);
M720_VECTOR *fn_1_2576C(M720_VECTOR *vec, s16 del);
M720_VECTOR *fn_1_257CC(M720_VECTOR *vec, s16 del);
M720_MOTMODEL *fn_1_25824(M720_MOTMODEL *mm, M720_MODEL *src);
M720_MOTMODEL *fn_1_25890(M720_MOTMODEL *mm, s16 del);
void fn_1_2591C(M720_MOTMODEL *mm, u32 dataNum);
void fn_1_259B8(M720_MOTMODEL *mm, u32 *list, s32 num);
void fn_1_25A7C(M720_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_25B70(M720_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr);
void fn_1_25C84(M720_MOTMODEL *mm, u32 dataNum);
void fn_1_25CFC(M720_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_25DCC(M720_MOTMODEL *mm, u32 dataNum, u16 attr);
u8 fn_1_25E08(M720_MOTMODEL *mm);
u8 fn_1_25E4C(M720_MOTENT *ent, u32 dataNum);
s16 fn_1_25E60(M720_MOTMODEL *mm, u32 dataNum);
void fn_1_25FDC(M720_VECTOR *vec, M720_MOTENT *pos, u32 num, M720_MOTENT *value);
void *fn_1_26614(M720_VECTOR *vec, s16 del);
void fn_1_266A0(M720_VECTOR *vec);
void fn_1_266FC(M720_MT *mt, u32 seed);
void fn_1_26770(M720_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_26934(M720_MT *mt);
s32 fn_1_26AC0(M720_MT *mt);
float fn_1_26C58(M720_MT *mt);
float fn_1_26E1C(M720_MT *mt);
float fn_1_26FE0(M720_MT *mt);
double fn_1_271B4(M720_MT *mt);
float fn_1_2752C(M720_MT *mt);
M720_PLAYER *fn_1_276FC(M720_PLAYER *player, s32 playerNo, s32 type);
M720_PLAYER *fn_1_27764(M720_PLAYER *player, s16 del);
void fn_1_277BC(M720_PLAYER *player, s32 playerNo);
s32 fn_1_277C4(M720_PLAYER *player);
s16 fn_1_2782C(M720_PLAYER *player);
s16 fn_1_27848(M720_PLAYER *player);
u8 fn_1_27864(M720_PLAYER *player);
s16 fn_1_27890(M720_PLAYER *player);
void fn_1_278AC(M720_PLAYER *player, s32 kind, s16 time);
BOOL fn_1_2797C(void);
u16 fn_1_27B34(M720_PLAYER *player);
u16 fn_1_27BE4(M720_PLAYER *player);
u16 fn_1_27C94(M720_PLAYER *player);
float fn_1_27D44(M720_PLAYER *player);
float fn_1_27E0C(M720_PLAYER *player);
float fn_1_27ED4(M720_PLAYER *player);
float fn_1_27F9C(M720_PLAYER *player);
float fn_1_28064(M720_PLAYER *player);
float fn_1_2812C(M720_PLAYER *player);
u8 fn_1_281F4(M720_PLAYER *player);
u8 fn_1_282A0(M720_PLAYER *player);
u8 fn_1_2834C(M720_PLAYER *player);
u16 fn_1_283F8(M720_PLAYER *player);
u16 fn_1_284A4(M720_PLAYER *player);
float fn_1_28550(M720_PLAYER *player);
void fn_1_285A0(u8 on);
void fn_1_285B0(M720_VECTOR *vec, u32 num, u16 *value);
void fn_1_286AC(u32 seed);
s32 fn_1_286DC(void);
s32 fn_1_28704(s32 max);
float fn_1_28760(void);
float fn_1_28788(float max);
float fn_1_287C0(float min, float max);
void fn_1_28810(void);
/* game.c: erase one entry from a string vector, returning the next */
char **fn_1_25670(M720_VECTOR *vec, char **pos);

void fn_1_29324(void);
s32 fn_1_29328(void);
M720_THREAD *fn_1_2934C(M720_THREAD *th, u32 stackSize);
M720_THREAD *fn_1_293C8(M720_THREAD *th, s16 del);
u8 fn_1_2942C(M720_THREAD *th);
s32 fn_1_29474(M720_THREAD *th, s32 value);
s32 fn_1_294F8(M720_THREAD *th, s32 value);
void *fn_1_29558(void *arg);
M720_OSTHREAD *fn_1_295B4(M720_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M720_OSTHREAD *fn_1_2963C(M720_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_296B8(M720_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M720_OSTHREAD *fn_1_2977C(M720_OSTHREAD *th, s16 del);
u32 fn_1_29894(M720_OSTHREAD *th);
BOOL fn_1_29934(u32 *stack, s32 mode);
void fn_1_299A8(u32 *stack, u32 words);
M720_TIMER *fn_1_299F4(M720_TIMER *timer, s32 type);
M720_TIMER *fn_1_29A8C(M720_TIMER *timer, s16 del);
void fn_1_29AE0(M720_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime);
s32 fn_1_29B28(M720_TIMER *timer);
void fn_1_29B58(M720_TIMER *timer, float x, float y);
void fn_1_29B98(M720_TIMER *timer, s32 x, s32 y);
void fn_1_29C48(M720_TIMER *timer, float *x, float *y);
void fn_1_29C88(M720_TIMER *timer, s32 offType);
void fn_1_29D0C(M720_TIMER *timer);
void fn_1_29D3C(M720_TIMER *timer);
void fn_1_29D68(M720_TIMER *timer);
void fn_1_29D98(M720_TIMER *timer);
u8 fn_1_29DD4(M720_TIMER *timer);
void fn_1_29E14(M720_TIMER *timer, s32 recordTime);
void fn_1_29E60(M720_TIMER *timer, u8 r, u8 g, u8 b);
#endif
