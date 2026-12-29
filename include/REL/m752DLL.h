#ifndef M752DLL_H
#define M752DLL_H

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
typedef struct M752_WRAPANGLE_s {
    float min; /* 0x00 */
    float max; /* 0x04 */
    float range; /* 0x08 */
    float value; /* 0x0C */
} M752_WRAPANGLE;

typedef struct M752_COMPAD_s {
    u16 camBit; /* 0x00 */
    M752_WRAPANGLE dir; /* 0x04 */
    float stickX; /* 0x14 */
    float stickY; /* 0x18 */
    u32 btnDown; /* 0x1C */
    u32 btn; /* 0x20 */
} M752_COMPAD;

typedef struct M752_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M752_PANINFO;

typedef struct M752_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M752_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M752_FILE_s {
    u8 data[0x50];
} M752_FILE;
extern M752_FILE __files[];
#define M752_STDERR (&__files[2])
int fprintf(M752_FILE *file, const char *fmt, ...);
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, s32 wrapS, s32 wrapT, s32 filter);

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M752_TREENODE_s {
    struct M752_TREENODE_s *left; /* 0x00 */
    struct M752_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M752_TREENODE;

typedef struct M752_TREE_s {
    u32 size; /* 0x00 */
    M752_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M752_TREENODE *leftmost; /* 0x0C */
} M752_TREE;

typedef struct M752_TREEPAIR_s {
    u32 key;
    void *value;
} M752_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M752_MEMBLOCK_s {
    struct M752_MEMBLOCK_s *next; /* 0x00 */
    struct M752_MEMBLOCK_s *prev; /* 0x04 */
    struct M752_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x10];
} M752_MEMBLOCK;

typedef struct M752_MEMMAN_s {
    M752_MEMBLOCK *freeList; /* 0x00 */
    M752_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M752_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M752_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M752_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M752_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M752_VECTOR;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M752_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M752_FITVIEW;

typedef struct M752_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M752_FITTARGET;

typedef struct M752_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M752_VECTOR pts; /* 0x34: HuVecF */
    M752_VECTOR rad; /* 0x40: float */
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
} M752_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M752_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M752_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M752_SET_s {
    u32 size; /* 0x00 */
    M752_TREENODE *root; /* 0x04: the header node's left */
    M752_TREENODE *leftmost; /* 0x08 */
} M752_SET;

typedef struct M752_CHNODE_s {
    struct M752_CHNODE_s *left; /* 0x00 */
    struct M752_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    s32 ch; /* 0x0C */
    M752_SET set; /* 0x10 */
} M752_CHNODE;

typedef struct M752_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M752_EVMSG;

typedef struct M752_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M752_EVENT;

typedef struct M752_EVQUEUE_s {
    M752_VECTOR events; /* 0x00: M752_EVENT */
    u8 comp; /* 0x0C */
} M752_EVQUEUE;

typedef struct M752_BROADCASTER_s {
    M752_TREE channels; /* 0x00 */
    M752_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M752_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M752_EVRECV_s {
    void **vtbl;
} M752_EVRECV;

/* An event dispatcher (not in m702): handlers registered by the event's first parameter. */
typedef struct M752_EVHANDLER_s {
    void **vtbl; /* vtbl[2] dtor, vtbl[3] OnEvent(self, msg) */
} M752_EVHANDLER;

typedef struct M752_EVDISPATCH_s {
    M752_EVRECV base; /* 0x00 */
    M752_TREE *handlers; /* 0x04 */
} M752_EVDISPATCH;

typedef struct M752_EVFUNC_s {
    u8 (*func)(M752_EVRECV *recv, M752_EVMSG *msg);
    M752_EVMSG *msg;
} M752_EVFUNC;

typedef struct M752_INSRESULT_s {
    void *node;
    u8 inserted;
} M752_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M752_CHPAIR_s {
    s32 ch;
    M752_SET set;
} M752_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M752_DEBUGCAM_s {
    M752_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M752_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M752_LINKNODE_s {
    struct M752_LINKNODE_s *prev; /* 0x00 */
    struct M752_LINKNODE_s *next; /* 0x04 */
} M752_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M752_LISTENER_s {
    M752_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M752_LISTENER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M752_GOBJMAN_s {
    M752_TREE lists; /* 0x00: map<s32, M752_LINKNODE *> */
    M752_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M752_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M752_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (the main object). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M752_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M752_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M752_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M752_MT;

/* sphere.cpp (math.c): a sphere. */
typedef struct M752_SPHERE_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M752_SPHERE;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M752_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} OSSemaphore;
void OSInitSemaphore(OSSemaphore *sem, s32 count);
s32 OSWaitSemaphore(OSSemaphore *sem);
s32 OSSignalSemaphore(OSSemaphore *sem);

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M752_OSTHREAD_s {
    OSThread thread; /* 0x000: 0x310 in this SDK's header, 0x318 in the game's */
    u32 threadPad[2]; /* 0x310 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M752_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M752_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M752_OSTHREAD os; /* 0x008 */
    OSSemaphore sem; /* 0x328 */
    s32 value; /* 0x334 */
} M752_THREAD;

/* timer.cpp: a minigame timer. */
typedef struct M752_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M752_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M752_MODEL_s {
    s16 id; /* 0x00 */
} M752_MODEL;

/* A motion loaded for a model, by data number. */
typedef struct M752_MOTENT_s {
    u32 dataNum; /* 0x00 */
    s16 motId; /* 0x04 */
} M752_MOTENT;

/* A model with the joint motions loaded for it (vector of M752_MOTENT at 0x4). */
typedef struct M752_MOTMODEL_s {
    M752_MODEL model; /* 0x00 */
    M752_VECTOR mots; /* 0x04 */
} M752_MOTMODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M752_HOOKOBJ_s {
    M752_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M752_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's a helper applies it to a model). */
typedef struct M752_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M752_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M752_CAMMOTION_s {
    M752_MODEL model; /* 0x00 */
    M752_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M752_CAMMOTION;

typedef struct M752_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M752_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M752_CHARMODEL_s {
    M752_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M752_VECTOR motions; /* 0x08: M752_CHARMOT */
} M752_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M752_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M752_CHARMODEL chr; /* 0x04 */
} M752_PLAYER;

typedef struct M752_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M752_CHARMOTFUNC;

/* __register_global_object chain entry. */
typedef struct M752_DTORLINK_s {
    struct M752_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M752_DTORLINK;

/* scorebox.cpp (not in m702): a score box sprite group that stays inside its bounds. */
typedef struct M752_SCOREBOX_s {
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
} M752_SCOREBOX;
/* ---- The game (game.c) ---- */
double fn_1_A04(double sec);
s32 fn_1_A18(s32 sec);
void fn_1_12CC(M752_VECTOR *vec, u32 *pos, s32 num, u32 *value);
void fn_1_7F10(M752_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void *fn_1_84C0(M752_VECTOR *vec, s16 del);
void fn_1_854C(M752_VECTOR *vec);


/* game.c: erase one entry from a string vector, returning the next */

HU3D_CAMERA *fn_1_1414C(u16 mask);
M752_PANINFO *fn_1_141B0(u16 mask);
float fn_1_14214(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M752_PANINFO *info);
s32 fn_1_14368(float dist);
s16 fn_1_1445C(HuVecF *screen, M752_PANINFO *info);
s32 fn_1_1454C(s32 seNo);
void fn_1_14574(s32 seNo);
void fn_1_1459C(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_145C8(void);
void fn_1_145CC(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_1462C(s32 layout);
s32 fn_1_14A54(u16 camMask, HuVecF *pos);
s16 fn_1_14BD8(u16 mask, HuVecF *pos);
void fn_1_14E70(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_15250(u16 mask, s32 seId, HuVecF *pos);
void fn_1_15510(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_157D8(u16 mask, s32 seId, HuVecF *pos);
void fn_1_15BD0(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_15FD0(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_162A0(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_16560(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_16700(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_16898(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_16CE4(s32 seNo, s16 pitch);
M752_TREE *fn_1_16D1C(void);
M752_TREE *fn_1_16D9C(M752_TREE *tree, s16 del);
void fn_1_16E20(void);
ANIMDATA *fn_1_16EBC(u32 dataNum);
M752_TREE *fn_1_16F7C(void);
void fn_1_16FFC(void);
void fn_1_17098(u32 *dataNum, s32 num);
ANIMDATA *fn_1_17188(u32 dataNum);
void fn_1_17264(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M752_TREE *fn_1_173AC(M752_TREE *tree, s16 del);
M752_TREEPAIR *fn_1_17428(M752_TREE *tree, u32 *key);
void fn_1_17550(M752_TREENODE **result, M752_TREE *tree, u32 *key);
void fn_1_1765C(M752_TREE *tree, M752_TREENODE *node);
void *fn_1_17ABC(M752_TREE *tree);
void *fn_1_17AC4(M752_TREE *tree);
M752_TREE *fn_1_17AC8(M752_TREE *tree, u8 *comp, u8 *alloc);
M752_TREENODE *fn_1_17B08(M752_TREE *tree, M752_TREENODE *parent, u8 left, u8 leftmost, M752_TREEPAIR *pair);
void fn_1_17C70(M752_TREENODE *x, M752_TREENODE *root);
void fn_1_180B0(M752_TREENODE *x, M752_TREENODE **root);
void fn_1_18178(M752_TREENODE *x, M752_TREENODE **root);
M752_TREE *fn_1_18240(M752_TREE *tree, s16 del);
void fn_1_1829C(void *alloc);
void fn_1_182A0(M752_TREE *tree);
void fn_1_182A4(void *alloc, M752_TREENODE *node, s32 num);
void fn_1_182CC(void *alloc, void *pair);
void *fn_1_182D0(s32 size);
void fn_1_18354(void);
void fn_1_18420(void *obj, void (*dtor)(void *, s32), M752_DTORLINK *link);
void fn_1_18448(void);
asm s32 fn_1_184A8(register void *ptmf);
asm s32 fn_1_184D8(register void *a, register void *b);
asm void fn_1_18514(void);
asm void fn_1_18548(void);
asm void fn_1_1857C(void);
asm void fn_1_185A4(void);
asm void *fn_1_185CC(register s32 offset, register void *src, register void *dst);
void *fn_1_185F0(u32 size);
void *fn_1_18670(u32 size);
void fn_1_186F0(void *ptr);
void fn_1_18754(void *ptr);
void *fn_1_187B8(M752_MEMMAN *man, M752_MEMBLOCK *block, s32 size);
M752_MEMMAN *fn_1_1884C(void *buf, s32 size);
void fn_1_1889C(M752_MEMMAN *man, void *ptr);
void fn_1_18980(M752_MEMMAN *man, M752_MEMBLOCK *block);
void fn_1_189C4(M752_MEMMAN *man, void *start, s32 size);
void *fn_1_18A3C(M752_MEMMAN *man, u32 size);
M752_MEMBLOCK *fn_1_18AA4(M752_MEMMAN *man, u32 size);
M752_COMPAD *fn_1_18AFC(M752_COMPAD *pad, u16 camBit, float dir);
M752_COMPAD *fn_1_18B90(M752_COMPAD *pad, s16 del);
void fn_1_18BDC(M752_COMPAD *pad, float dir);
void fn_1_18C44(M752_COMPAD *pad, u32 btn);
void fn_1_18C54(M752_COMPAD *pad, u32 btn);
void fn_1_18C64(M752_COMPAD *pad);
void fn_1_18C74(M752_COMPAD *pad);
void fn_1_18C84(M752_COMPAD *pad);
void fn_1_18C94(M752_COMPAD *pad, HuVecF *dir, float rate);
void fn_1_18EC4(M752_COMPAD *pad, MGPLAYER *player);
void fn_1_19060(M752_COMPAD *pad);
void fn_1_190AC(M752_WRAPANGLE *a, float x);
float fn_1_190E8(M752_WRAPANGLE *a, float x);
void fn_1_19124(M752_WRAPANGLE *a, float x, double rate);
float fn_1_19198(M752_WRAPANGLE *a, float x);
float fn_1_19234(M752_WRAPANGLE *a);
M752_WRAPANGLE *fn_1_1923C(M752_WRAPANGLE *a, float lo, float hi, float x);
float fn_1_193A0(M752_WRAPANGLE *a, float from, float to);
void fn_1_195B8(M752_CAMERA *cam, float pitch, float yaw);
void fn_1_1967C(M752_CAMERA *cam, float pitch);
void fn_1_198D4(M752_CAMERA *cam, float roll);
void fn_1_19940(M752_CAMERA *cam);
void fn_1_1999C(M752_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_19A44(M752_CAMERA *cam, Mtx out);
void fn_1_19A98(M752_CAMERA *cam, HuVecF *ofs);
void fn_1_19B00(M752_CAMERA *cam, HuVecF *ofs);
void fn_1_19B54(M752_CAMERA *cam);
void fn_1_19BE8(M752_CAMERA *cam, HuVecF *pos);
void fn_1_19C54(M752_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_19D0C(M752_CAMERA *cam, u16 bit);
void fn_1_19D4C(M752_CAMERA *cam, u16 bit);
void fn_1_19D8C(M752_CAMERA *cam);
float fn_1_19DC4(M752_CAMERA *cam, M752_FITVIEW *view, M752_VECTOR *targets);
M752_CAMFIT *fn_1_19E90(M752_CAMFIT *fit, s16 del);
float fn_1_19F5C(M752_CAMERA *cam, M752_FITVIEW *view, M752_FITTARGET *target);
M752_VECTOR *fn_1_1A098(M752_VECTOR *vec, s16 del);
M752_VECTOR *fn_1_1A12C(M752_VECTOR *vec, s16 del);
void fn_1_1A1B8(M752_CAMFIT *fit, M752_CAMERA *cam, M752_FITVIEW *view, M752_VECTOR *targets);
s32 fn_1_1A248(M752_CAMFIT *fit, M752_CAMERA *cam, M752_VECTOR *targets);
void fn_1_1A410(M752_CAMFIT *fit, M752_FITVIEW *view);
void fn_1_1A5B0(M752_CAMFIT *fit);
void fn_1_1A888(M752_CAMFIT *fit);
void fn_1_1A95C(M752_CAMFIT *fit, M752_FITVIEW *view);
void fn_1_1AC6C(M752_CAMFIT *fit, M752_CAMERA *cam);
void fn_1_1AD34(M752_FITVIEW *view);
void fn_1_1ADC8(M752_FITVIEW *view, u16 bit);
void fn_1_1AE40(M752_FITVIEW *view, u16 bit);
void fn_1_1AE98(M752_VECTOR *vec, s32 num, void *value);
void fn_1_1AF90(M752_VECTOR *vec, u32 num);
void fn_1_1B0C4(M752_VECTOR *vec, u32 num);
void fn_1_1B2E8(M752_CAMERA *cam, M752_CAMQUAT *src);
void fn_1_1B388(M752_CAMERA *cam, M752_CAMQUAT *dst);
void fn_1_1B3EC(M752_CAMERA *cam, M752_CAMQUAT *a, M752_CAMQUAT *b, float t);
void fn_1_1B4FC(M752_CAMERA *cam, M752_CAMERA *a, M752_CAMERA *b, float t);
M752_CAMMOTION *fn_1_1B66C(M752_CAMMOTION *cam, u32 dataNum, u16 camBit);
M752_CAMMOTION *fn_1_1B704(M752_CAMMOTION *cam, s16 del);
void fn_1_1B794(M752_CAMMOTION *cam, u16 camBit);
void fn_1_1B820(M752_CAMMOTION *cam, u16 camBit);
void fn_1_1B87C(M752_CAMMOTION *cam);
u8 fn_1_1B8D0(M752_CAMMOTION *cam);
float fn_1_1B904(M752_CAMMOTION *cam);
void fn_1_1B97C(M752_CAMMOTION *cam);
void fn_1_1B9DC(M752_LISTENER *listener);
M752_CAMMOTION *fn_1_1B9E4(M752_LISTENER *listener, s16 del);
M752_MODEL *fn_1_1B9EC(M752_MODEL *model, s16 del);
void fn_1_1BA44(void);
void fn_1_1BA48(void);
M752_DEBUGCAM *fn_1_1BA4C(M752_DEBUGCAM *dbg);
void fn_1_1BAB0(M752_DEBUGCAM *dbg, s32 a, s32 b);
M752_CAMERA *fn_1_1BAB4(M752_CAMERA *dst, M752_CAMERA *src);
M752_BROADCASTER *fn_1_1BB14(M752_BROADCASTER *bc);
M752_EVQUEUE *fn_1_1BBCC(M752_EVQUEUE *queue, s16 del);
M752_EVQUEUE *fn_1_1BC34(M752_EVQUEUE *queue, s16 del);
M752_VECTOR *fn_1_1BC94(M752_VECTOR *vec, s16 del);
M752_TREE *fn_1_1BCEC(M752_TREE *map, s16 del);
M752_BROADCASTER *fn_1_1BD70(M752_BROADCASTER *bc, s16 del);
void fn_1_1BE3C(M752_TREE *map, s32 ch, void *value);
M752_CHPAIR *fn_1_1BFE8(M752_CHPAIR *pair, s16 del);
M752_CHPAIR *fn_1_1C07C(M752_CHPAIR *pair, s16 del);
void fn_1_1C110(M752_TREE *map, void *value);
void *fn_1_1C1A0(void *owner);
void *fn_1_1C274(void *owner, s16 del);
void fn_1_1C378(void);
void fn_1_1C448(M752_BROADCASTER *bc, M752_EVMSG *msg);
u8 fn_1_1C610(M752_EVRECV *recv, M752_EVMSG *msg);
void fn_1_1C650(M752_EVMSG *msg, float delay);
M752_EVRECV *fn_1_1C8CC(M752_EVRECV *recv);
M752_EVRECV *fn_1_1C8E8(M752_EVRECV *recv, s16 del);
void fn_1_1C9D4(M752_EVRECV *recv, s32 ch);
void fn_1_1CA28(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_1CCEC(s32 ch, s32 p1, float delay);
M752_TREE *fn_1_1CFA4(M752_TREE *map, s16 del);
M752_SET *fn_1_1D020(M752_SET *set, s16 del);
u8 fn_1_1D09C(M752_SET *set, void **value);
void fn_1_1D138(M752_CHNODE **result, M752_TREE *map, s32 *ch);
void fn_1_1D244(M752_TREENODE **it);
void fn_1_1D2FC(M752_TREE *map, M752_CHNODE *node);
void *fn_1_1DAC4(void *tree);
void *fn_1_1DACC(void *tree);
void *fn_1_1DAD0(void *tree);
void *fn_1_1DAD8(void *tree);
void fn_1_1DADC(M752_INSRESULT *result, M752_TREE *map, void *pair);
void *fn_1_1DC30(M752_TREE *map, u8 *comp, u8 *alloc);
void fn_1_1DC70(M752_SET *set, M752_TREENODE *node);
void fn_1_1E0D0(M752_INSRESULT *result, M752_SET *set, void **value);
M752_SET *fn_1_1E20C(M752_SET *dst, M752_SET *src);
void *fn_1_1E310(M752_SET *set, u8 *comp, u8 *alloc);
void fn_1_1E350(M752_TREENODE **result, M752_SET *set, void **value);
M752_CHNODE *fn_1_1E438(M752_TREE *map, M752_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M752_TREENODE *fn_1_1E578(M752_SET *set, M752_TREENODE *parent, u8 left, u8 leftmost, void **value);
M752_TREENODE *fn_1_1E6C4(M752_SET *set, M752_TREENODE *src);
void fn_1_1EDB4(u32 *parentColor, u8 red);
void fn_1_1EDE0(M752_TREENODE *node, u8 red);
u8 fn_1_1EE0C(M752_TREENODE *node);
void fn_1_1EE3C(u32 *parentColor, M752_TREENODE *parent);
void fn_1_1EE50(M752_SET *set, M752_TREENODE **it);
void fn_1_1EF8C(M752_TREENODE *z, M752_TREENODE *root);
void *fn_1_1FD6C(void *pair, s32 ch, M752_SET *set);
M752_SET *fn_1_1FDC4(M752_SET *set, s16 del);
void *fn_1_1FE48(void *owner, s16 del);
M752_EVRECV *fn_1_1FEA4(M752_EVRECV *recv, s16 del);
float fn_1_1FEFC(float frames);
void fn_1_1FF14(void *alloc);
void fn_1_1FF18(void *alloc);
void fn_1_1FF1C(void *alloc);
void fn_1_1FF20(void *alloc);
void fn_1_1FF24(void *alloc);
void fn_1_1FF28(void *alloc, void *ptr);
void fn_1_1FF50(void *alloc);
void fn_1_1FF54(void *alloc, void *ptr);
void fn_1_1FF7C(void *alloc, void *pair);
void fn_1_1FFA8(void *alloc, M752_CHPAIR *dst, M752_CHPAIR *src);
void *fn_1_1FFFC(M752_CHPAIR *dst, M752_CHPAIR *src);
M752_SET *fn_1_20048(M752_SET *dst, M752_SET *src);
void fn_1_20084(void *alloc, u32 *ptr, u32 *value);
void *fn_1_200B8(void *alloc, u32 num);
void *fn_1_2011C(M752_VECTOR *vec, s16 del);
void fn_1_201A8(M752_VECTOR *vec);
void fn_1_20204(M752_VECTOR *vec, M752_EVENT *first, M752_EVENT *last, u8 *alloc);
void fn_1_20384(M752_VECTOR *vec, M752_EVENT *pos, s32 num, M752_EVENT *value);
void fn_1_20A88(M752_EVQUEUE *queue);
void fn_1_20B0C(M752_EVQUEUE *queue, M752_EVENT *event);
M752_EVQUEUE *fn_1_20BA0(M752_EVQUEUE *queue, u8 *comp, M752_VECTOR *src);
void fn_1_20C84(M752_EVENT *first, M752_EVENT *last, u8 *comp);
void fn_1_20DAC(M752_EVENT *first, M752_EVENT *last, u8 *comp);
void fn_1_20ED0(M752_EVENT *first, M752_EVENT *last, u8 *comp);
void fn_1_21058(M752_EVENT *first, s32 len, s32 hole, M752_EVENT *value, u8 *comp);
void *fn_1_21144(void *a, void *b);
void fn_1_2114C(char *msg);
M752_LISTENER *fn_1_21188(M752_LISTENER *obj, s32 eventId);
M752_LISTENER *fn_1_2120C(M752_LISTENER *obj, s16 del);
M752_LISTENER *fn_1_21264(M752_LISTENER *obj, s16 del);
M752_GOBJMAN *fn_1_212D0(M752_GOBJMAN *man);
M752_TREE *fn_1_2135C(M752_TREE *map, s16 del);
M752_GOBJMAN *fn_1_213E0(M752_GOBJMAN *man, s16 del);
void fn_1_2160C(M752_GOBJMAN *man, M752_LISTENER *obj);
void fn_1_216F4(M752_LINKNODE *node);
void fn_1_21728(M752_GOBJMAN *man, M752_TREEPAIR *pair);
void fn_1_21894(void);
void fn_1_21A44(s32 id, void (*func)(void));
void fn_1_21B4C(s32 id, void (*func)(void));
M752_LINKNODE *fn_1_21C54(s32 id);
s32 fn_1_21CE0(s32 id);
void fn_1_21DD4(s32 id, M752_VECTOR *out);
M752_TREE *fn_1_21F04(M752_TREE *map, s16 del);
M752_TREE *fn_1_21F80(M752_TREE *map, s16 del);
M752_TREE *fn_1_22004(M752_TREE *map, s16 del);
void fn_1_22080(M752_TREENODE **result, M752_TREE *map, s32 *key);
M752_TREEPAIR *fn_1_2218C(M752_TREE *map, s32 *key);
u8 fn_1_222B4(M752_TREE *map, s32 *key);
void fn_1_223F8(M752_TREENODE **result, M752_TREE *map, s32 *key);
void fn_1_22504(M752_TREE *map, M752_TREENODE *node);
void *fn_1_22964(void *tree);
void *fn_1_2296C(void *tree);
void fn_1_22970(M752_INSRESULT *result, M752_TREE *map, M752_TREEPAIR *pair);
void fn_1_22AC4(M752_TREE *map, u8 *comp, u8 *alloc);
void fn_1_22B04(M752_TREE *map, M752_TREENODE *node);
void *fn_1_22F64(void *tree);
void *fn_1_22F6C(void *tree);
void fn_1_22F70(M752_INSRESULT *result, M752_TREE *map, M752_TREEPAIR *pair);
void fn_1_230C4(M752_TREE *map, u8 *comp, u8 *alloc);
M752_TREENODE *fn_1_23104(M752_TREE *map, M752_TREENODE *parent, u8 left, u8 leftmost, M752_TREEPAIR *pair);
M752_TREENODE *fn_1_2326C(M752_TREE *map, M752_TREENODE *parent, u8 left, u8 leftmost, M752_TREEPAIR *pair);
void fn_1_233D4(M752_TREE *map, M752_TREENODE **it);
void *fn_1_23510(void *obj, s16 del);
void fn_1_2356C(M752_LINKNODE *list, void (*func)(M752_LINKNODE *));
M752_LINKNODE *fn_1_2365C(M752_LINKNODE *node, s16 del);
void fn_1_236B4(void *alloc);
void fn_1_236B8(void *alloc);
void fn_1_236BC(void *alloc);
void fn_1_236C0(void *alloc);
void fn_1_236C4(void *alloc, void *ptr);
void fn_1_236EC(void *alloc);
void fn_1_236F0(void *alloc, void *ptr);
void fn_1_23718(void *alloc);
M752_HOOKOBJ *fn_1_2371C(M752_HOOKOBJ *obj);
M752_HOOKOBJ *fn_1_23770(M752_HOOKOBJ *obj, s16 del);
void fn_1_237E4(HU3D_MODEL *model, Mtx *mtx);
void fn_1_23828(M752_LINKNODE *node);
M752_LINKNODE *fn_1_23834(M752_LINKNODE *node, s16 del);
void fn_1_23898(M752_LINKNODE *node);
void fn_1_238BC(M752_LINKNODE *node, M752_LINKNODE *head);
void fn_1_238EC(M752_LINKNODE *node, M752_LINKNODE *head);
void fn_1_2391C(M752_LINKNODE *src, M752_LINKNODE *dst);
void fn_1_239A4(M752_LINKNODE *list, u8 (*comp)(M752_LINKNODE *, M752_LINKNODE *));
M752_LINKNODE *fn_1_23A5C(u8 (*comp)(M752_LINKNODE *, M752_LINKNODE *), M752_LINKNODE *list);
M752_LINKNODE *fn_1_24104(M752_LINKNODE **list);
M752_LINKNODE *fn_1_24158(u8 (*comp)(M752_LINKNODE *, M752_LINKNODE *), M752_LINKNODE *a, M752_LINKNODE *b);
void fn_1_24204(s32 ch);
BOOL fn_1_2429C(void);
void fn_1_24328(void);
void fn_1_24398(void);
s32 fn_1_24460(void);
void fn_1_24470(void);
M752_LINKNODE *fn_1_244C8(M752_LINKNODE *head, s16 del);
M752_MGCORE *fn_1_24520(M752_MGCORE *core);
M752_MGCORE *fn_1_245A4(M752_MGCORE *core, s16 del);
void fn_1_246AC(M752_MGCORE *core, s32 objMax, s32 prio);
void fn_1_24730(M752_MGCORE *core);
void fn_1_24798(void);
void fn_1_247AC(OMOBJ *obj);
u8 fn_1_24850(M752_MGCORE *core);
void fn_1_248BC(OMOBJ *obj);
void fn_1_249B8(s32 player);
BOOL fn_1_24A2C(s32 player);
void fn_1_24AA0(void);
void fn_1_24B00(void);
u8 fn_1_24B60(void);
void fn_1_24BDC(void);
void fn_1_24DBC(s32 mes);
void fn_1_24E3C(void);
void fn_1_24E68(void);
void fn_1_24E94(void);
void fn_1_24EB8(void);
void fn_1_24EBC(M752_THREAD *thread);
void fn_1_24F1C(M752_THREAD *thread);
void *fn_1_24F7C(void *obj, s16 del);
void fn_1_24FD8(void);
void fn_1_25058(M752_MGCORE *core);
void fn_1_2505C(M752_MODEL *model);
M752_MODEL *fn_1_250D8(M752_MODEL *model, void *data);
M752_MODEL *fn_1_25174(M752_MODEL *model, u32 dataNum);
void fn_1_251B8(M752_MODEL *model, u32 dataNum);
M752_MODEL *fn_1_25258(M752_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_252F4(s32 type);
M752_MODEL *fn_1_25360(M752_MODEL *model, s32 charNo, s32 type);
M752_MODEL *fn_1_25474(M752_MODEL *model, M752_MODEL *src);
M752_MODEL *fn_1_25524(M752_MODEL *model, M752_MODEL *src);
void fn_1_255D8(M752_MODEL *model, s16 id);
void fn_1_25620(M752_MODEL *model, u32 attr);
void fn_1_25658(M752_MODEL *model, u32 attr);
u32 fn_1_25690(M752_MODEL *model);
void fn_1_256C4(M752_MODEL *model, M752_XFORMOBJ *obj);
void fn_1_25740(M752_MODEL *model, HuVecF *pos);
void fn_1_25788(M752_MODEL *model, HuVecF *pos);
void fn_1_257D0(M752_MODEL *model, HuVecF *rot);
void fn_1_25818(M752_MODEL *model, HuVecF *rot);
void fn_1_25860(M752_MODEL *model, float rotY);
float fn_1_258B0(M752_MODEL *model);
void fn_1_258EC(M752_MODEL *model, HuVecF *scale);
void fn_1_25934(M752_MODEL *model, float scale);
void fn_1_2597C(M752_MODEL *model, float tpLvl);
void fn_1_259B4(M752_MODEL *model, s16 layer);
void fn_1_259EC(M752_MODEL *model, u16 camBit);
u8 fn_1_25A24(M752_MODEL *model, u16 camBit);
s16 fn_1_25A70(M752_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
void fn_1_25AD8(M752_MODEL *model, u8 dynamic);
void fn_1_25B1C(M752_MODEL *model, HuVecF *amb);
void fn_1_25B60(M752_MODEL *model, void *hookData);
MtxPtr fn_1_25B80(M752_MODEL *model);
void fn_1_25BA0(M752_MODEL *model, Mtx mtx);
void fn_1_25C08(M752_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_25C4C(M752_MODEL *model, char *objName);
void fn_1_25C98(M752_MODEL *model, M752_VECTOR *out);
void fn_1_25D44(M752_MODEL *model, M752_VECTOR *out, char *exclude);
M752_VECTOR *fn_1_25DDC(M752_VECTOR *vec, s16 del);
M752_VECTOR *fn_1_25E70(M752_VECTOR *vec, s16 del);
void fn_1_25EFC(M752_MODEL *model, M752_VECTOR *out, M752_VECTOR *exclude);
void fn_1_26078(M752_MODEL *model);
void fn_1_260A8(M752_MODEL *model, char *objName);
void fn_1_2610C(M752_MODEL *model, char *objName);
void fn_1_26170(M752_MODEL *model);
void fn_1_261A0(M752_MODEL *model);
void fn_1_261D0(M752_MODEL *model, char *objName);
void fn_1_26208(M752_MODEL *model);
void fn_1_26238(M752_MODEL *model, char *objName);
void fn_1_2629C(M752_MODEL *model, char *objName);
void fn_1_262FC(M752_MODEL *model, char *objName);
void fn_1_2635C(M752_MODEL *model, char *objName);
void fn_1_263F0(M752_MODEL *model, char *objName);
void fn_1_26484(M752_MODEL *model, char *objName, HuVecF *pos);
void fn_1_264D4(M752_MODEL *model, float time);
void fn_1_2650C(M752_MODEL *model, float time);
void fn_1_26544(M752_MODEL *model, float time);
void fn_1_2657C(M752_MODEL *model, float start, float end);
float fn_1_265F4(M752_MODEL *model);
float fn_1_26678(M752_MODEL *model);
float fn_1_266AC(M752_MODEL *model);
float fn_1_266E0(M752_MODEL *model);
float fn_1_26714(M752_MODEL *model);
float fn_1_26748(M752_MODEL *model);
void fn_1_2677C(M752_MODEL *model, float speed, u8 perSecond);
void fn_1_26884(M752_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_26924(M752_MODEL *model);
u8 fn_1_2698C(M752_MODEL *model);
u8 fn_1_26AB4(M752_MODEL *model);
void fn_1_26AF8(M752_MODEL *model);
void fn_1_26B28(M752_MODEL *model);
void fn_1_26B58(M752_MODEL *model, char *objName, u32 attr);
void fn_1_26B98(M752_MODEL *model, char *objName, s16 hookId);
void fn_1_26BD8(M752_MODEL *model);
void fn_1_26C08(M752_MODEL *model, char *objName, s16 id);
void fn_1_26C5C(void);
void fn_1_26C70(void);
char **fn_1_26C84(M752_VECTOR *vec, char **pos);
M752_MOTMODEL *fn_1_26D14(M752_MOTMODEL *mm, u32 dataNum);
M752_VECTOR *fn_1_26D80(M752_VECTOR *vec, s16 del);
M752_VECTOR *fn_1_26DE0(M752_VECTOR *vec, s16 del);
M752_MOTMODEL *fn_1_26E38(M752_MOTMODEL *mm, M752_MODEL *src);
M752_MOTMODEL *fn_1_26EA4(M752_MOTMODEL *mm, s16 del);
void fn_1_26F30(M752_MOTMODEL *mm, u32 dataNum);
void fn_1_26FCC(M752_MOTMODEL *mm, u32 *list, s32 num);
void fn_1_27090(M752_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_27184(M752_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr);
void fn_1_27298(M752_MOTMODEL *mm, u32 dataNum);
void fn_1_27310(M752_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_273E0(M752_MOTMODEL *mm, u32 dataNum, u16 attr);
u8 fn_1_2741C(M752_MOTMODEL *mm);
u8 fn_1_27460(M752_MOTENT *ent, u32 dataNum);
s16 fn_1_27474(M752_MOTMODEL *mm, u32 dataNum);
void fn_1_275F0(M752_VECTOR *vec, M752_MOTENT *pos, u32 num, M752_MOTENT *value);
void *fn_1_27C28(M752_VECTOR *vec, s16 del);
void fn_1_27CB4(M752_VECTOR *vec);
void fn_1_27D10(M752_MT *mt, u32 seed);
void fn_1_27D84(M752_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_27F48(M752_MT *mt);
s32 fn_1_280D4(M752_MT *mt);
float fn_1_2826C(M752_MT *mt);
float fn_1_28430(M752_MT *mt);
float fn_1_285F4(M752_MT *mt);
double fn_1_287C8(M752_MT *mt);
float fn_1_28B40(M752_MT *mt);
void fn_1_28D10(u32 seed);
s32 fn_1_28D40(void);
s32 fn_1_28D68(s32 max);
float fn_1_28DC4(void);
float fn_1_28DEC(float max);
float fn_1_28E24(float min, float max);
void fn_1_28E74(void);
void fn_1_2A2E0(void);
s32 fn_1_2A2E4(void);
M752_THREAD *fn_1_2A308(M752_THREAD *th, u32 stackSize);
M752_THREAD *fn_1_2A384(M752_THREAD *th, s16 del);
u8 fn_1_2A3E8(M752_THREAD *th);
s32 fn_1_2A430(M752_THREAD *th, s32 value);
s32 fn_1_2A4B4(M752_THREAD *th, s32 value);
void *fn_1_2A514(void *arg);
M752_OSTHREAD *fn_1_2A570(M752_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M752_OSTHREAD *fn_1_2A5F8(M752_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_2A674(M752_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M752_OSTHREAD *fn_1_2A738(M752_OSTHREAD *th, s16 del);
u32 fn_1_2A850(M752_OSTHREAD *th);
BOOL fn_1_2A8F0(u32 *stack, s32 mode);
void fn_1_2A964(u32 *stack, u32 words);
M752_SCOREBOX *fn_1_298E4(M752_SCOREBOX *box, s32 w, s32 h);
M752_SCOREBOX *fn_1_299A0(M752_SCOREBOX *box, s32 w, s32 unused, s32 charNo);
M752_SCOREBOX *fn_1_29A54(M752_SCOREBOX *box, s32 w, s32 unused, u8 *charTbl, s32 num);
void fn_1_29B38(M752_SCOREBOX *box);
M752_SCOREBOX *fn_1_29BD0(M752_SCOREBOX *box, s16 del);
float fn_1_29C34(M752_SCOREBOX *box);
float fn_1_29C3C(M752_SCOREBOX *box);
float fn_1_29D08(M752_SCOREBOX *box);
s32 fn_1_29D60(M752_SCOREBOX *box);
void fn_1_29DD0(M752_SCOREBOX *box, float x, float y);
void fn_1_2A024(M752_SCOREBOX *box, s32 x0, s32 x1, s32 y0, s32 y1);
void fn_1_2A08C(M752_SCOREBOX *box, s32 x);
void fn_1_2A0C8(M752_SCOREBOX *box, s32 x);
void fn_1_2A108(M752_SCOREBOX *box, s32 y);
void fn_1_2A148(M752_SCOREBOX *box, s32 y);
void fn_1_2A188(M752_SCOREBOX *box, s32 charNo);
void fn_1_2A1C8(M752_SCOREBOX *box, float tpLvl);
#endif
