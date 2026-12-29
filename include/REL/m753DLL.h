#ifndef M753DLL_H
#define M753DLL_H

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
typedef struct M753_WRAPANGLE_s {
    float min; /* 0x00 */
    float max; /* 0x04 */
    float range; /* 0x08 */
    float value; /* 0x0C */
} M753_WRAPANGLE;

typedef struct M753_COMPAD_s {
    u16 camBit; /* 0x00 */
    M753_WRAPANGLE dir; /* 0x04 */
    float stickX; /* 0x14 */
    float stickY; /* 0x18 */
    u32 btnDown; /* 0x1C */
    u32 btn; /* 0x20 */
} M753_COMPAD;

typedef struct M753_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M753_PANINFO;

typedef struct M753_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M753_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M753_FILE_s {
    u8 data[0x50];
} M753_FILE;
extern M753_FILE __files[];
#define M753_STDERR (&__files[2])
int fprintf(M753_FILE *file, const char *fmt, ...);
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, s32 wrapS, s32 wrapT, s32 filter);

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M753_TREENODE_s {
    struct M753_TREENODE_s *left; /* 0x00 */
    struct M753_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M753_TREENODE;

typedef struct M753_TREE_s {
    u32 size; /* 0x00 */
    M753_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M753_TREENODE *leftmost; /* 0x0C */
} M753_TREE;

typedef struct M753_TREEPAIR_s {
    u32 key;
    void *value;
} M753_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M753_MEMBLOCK_s {
    struct M753_MEMBLOCK_s *next; /* 0x00 */
    struct M753_MEMBLOCK_s *prev; /* 0x04 */
    struct M753_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x10];
} M753_MEMBLOCK;

typedef struct M753_MEMMAN_s {
    M753_MEMBLOCK *freeList; /* 0x00 */
    M753_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M753_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M753_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M753_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M753_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M753_VECTOR;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M753_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M753_FITVIEW;

typedef struct M753_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M753_FITTARGET;

typedef struct M753_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M753_VECTOR pts; /* 0x34: HuVecF */
    M753_VECTOR rad; /* 0x40: float */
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
} M753_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M753_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M753_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M753_SET_s {
    u32 size; /* 0x00 */
    M753_TREENODE *root; /* 0x04: the header node's left */
    M753_TREENODE *leftmost; /* 0x08 */
} M753_SET;

typedef struct M753_CHNODE_s {
    struct M753_CHNODE_s *left; /* 0x00 */
    struct M753_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    s32 ch; /* 0x0C */
    M753_SET set; /* 0x10 */
} M753_CHNODE;

typedef struct M753_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M753_EVMSG;

typedef struct M753_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M753_EVENT;

typedef struct M753_EVQUEUE_s {
    M753_VECTOR events; /* 0x00: M753_EVENT */
    u8 comp; /* 0x0C */
} M753_EVQUEUE;

typedef struct M753_BROADCASTER_s {
    M753_TREE channels; /* 0x00 */
    M753_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M753_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M753_EVRECV_s {
    void **vtbl;
} M753_EVRECV;

/* An event dispatcher (not in m702): handlers registered by the event's first parameter. */
typedef struct M753_EVHANDLER_s {
    void **vtbl; /* vtbl[2] dtor, vtbl[3] OnEvent(self, msg) */
} M753_EVHANDLER;

typedef struct M753_EVDISPATCH_s {
    M753_EVRECV base; /* 0x00 */
    M753_TREE *handlers; /* 0x04 */
} M753_EVDISPATCH;

typedef struct M753_EVFUNC_s {
    u8 (*func)(M753_EVRECV *recv, M753_EVMSG *msg);
    M753_EVMSG *msg;
} M753_EVFUNC;

typedef struct M753_INSRESULT_s {
    void *node;
    u8 inserted;
} M753_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M753_CHPAIR_s {
    s32 ch;
    M753_SET set;
} M753_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M753_DEBUGCAM_s {
    M753_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M753_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M753_LINKNODE_s {
    struct M753_LINKNODE_s *prev; /* 0x00 */
    struct M753_LINKNODE_s *next; /* 0x04 */
} M753_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M753_LISTENER_s {
    M753_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M753_LISTENER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M753_GOBJMAN_s {
    M753_TREE lists; /* 0x00: map<s32, M753_LINKNODE *> */
    M753_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M753_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M753_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (the main object). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M753_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M753_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M753_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M753_MT;

/* sphere.cpp (math.c): a sphere. */
typedef struct M753_SPHERE_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M753_SPHERE;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M753_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} OSSemaphore;
void OSInitSemaphore(OSSemaphore *sem, s32 count);
s32 OSWaitSemaphore(OSSemaphore *sem);
s32 OSSignalSemaphore(OSSemaphore *sem);

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M753_OSTHREAD_s {
    OSThread thread; /* 0x000: 0x310 in this SDK's header, 0x318 in the game's */
    u32 threadPad[2]; /* 0x310 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M753_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M753_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M753_OSTHREAD os; /* 0x008 */
    OSSemaphore sem; /* 0x328 */
    s32 value; /* 0x334 */
} M753_THREAD;

/* timer.cpp: a minigame timer. */
typedef struct M753_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M753_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M753_MODEL_s {
    s16 id; /* 0x00 */
} M753_MODEL;

/* A motion loaded for a model, by data number. */
typedef struct M753_MOTENT_s {
    u32 dataNum; /* 0x00 */
    s16 motId; /* 0x04 */
} M753_MOTENT;

/* A model with the joint motions loaded for it (vector of M753_MOTENT at 0x4). */
typedef struct M753_MOTMODEL_s {
    M753_MODEL model; /* 0x00 */
    M753_VECTOR mots; /* 0x04 */
} M753_MOTMODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M753_HOOKOBJ_s {
    M753_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M753_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's a helper applies it to a model). */
typedef struct M753_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M753_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M753_CAMMOTION_s {
    M753_MODEL model; /* 0x00 */
    M753_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M753_CAMMOTION;

typedef struct M753_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M753_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M753_CHARMODEL_s {
    M753_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M753_VECTOR motions; /* 0x08: M753_CHARMOT */
} M753_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M753_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M753_CHARMODEL chr; /* 0x04 */
} M753_PLAYER;

typedef struct M753_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M753_CHARMOTFUNC;

/* __register_global_object chain entry. */
typedef struct M753_DTORLINK_s {
    struct M753_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M753_DTORLINK;

/* scorebox.cpp (not in m702): a score box sprite group that stays inside its bounds. */
typedef struct M753_SCOREBOX_s {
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
} M753_SCOREBOX;
/* ---- The game (game.c) ---- */


/* game.c: erase one entry from a string vector, returning the next */

HU3D_CAMERA *fn_1_16320(u16 mask);
M753_PANINFO *fn_1_16384(u16 mask);
float fn_1_163E8(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M753_PANINFO *info);
s32 fn_1_1653C(float dist);
s16 fn_1_16630(HuVecF *screen, M753_PANINFO *info);
s32 fn_1_16720(s32 seNo);
void fn_1_16748(s32 seNo);
void fn_1_16770(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_1679C(void);
void fn_1_167A0(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_16800(s32 layout);
s32 fn_1_16C28(u16 camMask, HuVecF *pos);
s16 fn_1_16DAC(u16 mask, HuVecF *pos);
void fn_1_17044(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_17424(u16 mask, s32 seId, HuVecF *pos);
void fn_1_176E4(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_179AC(u16 mask, s32 seId, HuVecF *pos);
void fn_1_17DA4(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_181A4(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_18474(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_18734(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_188D4(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_18A6C(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_18EB8(s32 seNo, s16 pitch);
M753_TREE *fn_1_18EF0(void);
M753_TREE *fn_1_18F70(M753_TREE *tree, s16 del);
void fn_1_18FF4(void);
ANIMDATA *fn_1_19090(u32 dataNum);
M753_TREE *fn_1_19150(void);
void fn_1_191D0(void);
void fn_1_1926C(u32 *dataNum, s32 num);
ANIMDATA *fn_1_1935C(u32 dataNum);
void fn_1_19438(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M753_TREE *fn_1_19580(M753_TREE *tree, s16 del);
M753_TREEPAIR *fn_1_195FC(M753_TREE *tree, u32 *key);
void fn_1_19724(M753_TREENODE **result, M753_TREE *tree, u32 *key);
void fn_1_19830(M753_TREE *tree, M753_TREENODE *node);
void *fn_1_19C90(M753_TREE *tree);
void *fn_1_19C98(M753_TREE *tree);
M753_TREE *fn_1_19C9C(M753_TREE *tree, u8 *comp, u8 *alloc);
M753_TREENODE *fn_1_19CDC(M753_TREE *tree, M753_TREENODE *parent, u8 left, u8 leftmost, M753_TREEPAIR *pair);
void fn_1_19E44(M753_TREENODE *x, M753_TREENODE *root);
void fn_1_1A284(M753_TREENODE *x, M753_TREENODE **root);
void fn_1_1A34C(M753_TREENODE *x, M753_TREENODE **root);
M753_TREE *fn_1_1A414(M753_TREE *tree, s16 del);
void fn_1_1A470(void *alloc);
void fn_1_1A474(M753_TREE *tree);
void fn_1_1A478(void *alloc, M753_TREENODE *node, s32 num);
void fn_1_1A4A0(void *alloc, void *pair);
void *fn_1_1A4A4(s32 size);
void fn_1_1A528(void);
asm s32 fn_1_1A5F4(register void *ptmf);
asm s32 fn_1_1A624(register void *a, register void *b);
asm void fn_1_1A660(void);
asm void fn_1_1A694(void);
asm void fn_1_1A6C8(void);
asm void fn_1_1A6F0(void);
asm void *fn_1_1A718(register s32 offset, register void *src, register void *dst);
void *fn_1_1A73C(u32 size);
void *fn_1_1A7BC(u32 size);
void fn_1_1A83C(void *ptr);
void fn_1_1A8A0(void *ptr);
void *fn_1_1A904(M753_MEMMAN *man, M753_MEMBLOCK *block, s32 size);
M753_MEMMAN *fn_1_1A998(void *buf, s32 size);
void fn_1_1A9E8(M753_MEMMAN *man, void *ptr);
void fn_1_1AACC(M753_MEMMAN *man, M753_MEMBLOCK *block);
void fn_1_1AB10(M753_MEMMAN *man, void *start, s32 size);
void *fn_1_1AB88(M753_MEMMAN *man, u32 size);
M753_MEMBLOCK *fn_1_1ABF0(M753_MEMMAN *man, u32 size);
M753_COMPAD *fn_1_1AC48(M753_COMPAD *pad, u16 camBit, float dir);
M753_COMPAD *fn_1_1ACDC(M753_COMPAD *pad, s16 del);
void fn_1_1AD28(M753_COMPAD *pad, float dir);
void fn_1_1AD90(M753_COMPAD *pad, u32 btn);
void fn_1_1ADA0(M753_COMPAD *pad, u32 btn);
void fn_1_1ADB0(M753_COMPAD *pad);
void fn_1_1ADC0(M753_COMPAD *pad);
void fn_1_1ADD0(M753_COMPAD *pad);
void fn_1_1ADE0(M753_COMPAD *pad, HuVecF *dir, float rate);
void fn_1_1B010(M753_COMPAD *pad, MGPLAYER *player);
void fn_1_1B1AC(M753_COMPAD *pad);
void fn_1_1B1F8(M753_WRAPANGLE *a, float x);
float fn_1_1B234(M753_WRAPANGLE *a, float x);
void fn_1_1B270(M753_WRAPANGLE *a, float x, double rate);
float fn_1_1B2E4(M753_WRAPANGLE *a, float x);
float fn_1_1B380(M753_WRAPANGLE *a);
M753_WRAPANGLE *fn_1_1B388(M753_WRAPANGLE *a, float lo, float hi, float x);
float fn_1_1B4EC(M753_WRAPANGLE *a, float from, float to);
void fn_1_1B704(M753_CAMERA *cam, float pitch, float yaw);
void fn_1_1B7C8(M753_CAMERA *cam, float pitch);
void fn_1_1BA20(M753_CAMERA *cam, float roll);
void fn_1_1BA8C(M753_CAMERA *cam);
void fn_1_1BAE8(M753_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_1BB90(M753_CAMERA *cam, Mtx out);
void fn_1_1BBE4(M753_CAMERA *cam, HuVecF *ofs);
void fn_1_1BC4C(M753_CAMERA *cam, HuVecF *ofs);
void fn_1_1BCA0(M753_CAMERA *cam);
void fn_1_1BD34(M753_CAMERA *cam, HuVecF *pos);
void fn_1_1BDA0(M753_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_1BE58(M753_CAMERA *cam, u16 bit);
void fn_1_1BE98(M753_CAMERA *cam, u16 bit);
void fn_1_1BED8(M753_CAMERA *cam);
float fn_1_1BF10(M753_CAMERA *cam, M753_FITVIEW *view, M753_VECTOR *targets);
M753_CAMFIT *fn_1_1BFDC(M753_CAMFIT *fit, s16 del);
float fn_1_1C0A8(M753_CAMERA *cam, M753_FITVIEW *view, M753_FITTARGET *target);
M753_VECTOR *fn_1_1C1E4(M753_VECTOR *vec, s16 del);
M753_VECTOR *fn_1_1C278(M753_VECTOR *vec, s16 del);
void fn_1_1C304(M753_CAMFIT *fit, M753_CAMERA *cam, M753_FITVIEW *view, M753_VECTOR *targets);
s32 fn_1_1C394(M753_CAMFIT *fit, M753_CAMERA *cam, M753_VECTOR *targets);
void fn_1_1C55C(M753_CAMFIT *fit, M753_FITVIEW *view);
void fn_1_1C6FC(M753_CAMFIT *fit);
void fn_1_1C9D4(M753_CAMFIT *fit);
void fn_1_1CAA8(M753_CAMFIT *fit, M753_FITVIEW *view);
void fn_1_1CDB8(M753_CAMFIT *fit, M753_CAMERA *cam);
void fn_1_1CE80(M753_FITVIEW *view);
void fn_1_1CF14(M753_FITVIEW *view, u16 bit);
void fn_1_1CF8C(M753_FITVIEW *view, u16 bit);
void fn_1_1CFE4(M753_VECTOR *vec, s32 num, void *value);
void fn_1_1D0DC(M753_VECTOR *vec, u32 num);
void fn_1_1D210(M753_VECTOR *vec, u32 num);
void fn_1_1D434(M753_CAMERA *cam, M753_CAMQUAT *src);
void fn_1_1D4D4(M753_CAMERA *cam, M753_CAMQUAT *dst);
void fn_1_1D538(M753_CAMERA *cam, M753_CAMQUAT *a, M753_CAMQUAT *b, float t);
void fn_1_1D648(M753_CAMERA *cam, M753_CAMERA *a, M753_CAMERA *b, float t);
M753_CAMMOTION *fn_1_1D7B8(M753_CAMMOTION *cam, u32 dataNum, u16 camBit);
M753_CAMMOTION *fn_1_1D850(M753_CAMMOTION *cam, s16 del);
void fn_1_1D8E0(M753_CAMMOTION *cam, u16 camBit);
void fn_1_1D96C(M753_CAMMOTION *cam, u16 camBit);
void fn_1_1D9C8(M753_CAMMOTION *cam);
u8 fn_1_1DA1C(M753_CAMMOTION *cam);
float fn_1_1DA50(M753_CAMMOTION *cam);
void fn_1_1DAC8(M753_CAMMOTION *cam);
void fn_1_1DB28(M753_LISTENER *listener);
M753_CAMMOTION *fn_1_1DB30(M753_LISTENER *listener, s16 del);
M753_MODEL *fn_1_1DB38(M753_MODEL *model, s16 del);
void fn_1_1DB90(void);
void fn_1_1DB94(void);
M753_DEBUGCAM *fn_1_1DB98(M753_DEBUGCAM *dbg);
void fn_1_1DBFC(M753_DEBUGCAM *dbg, s32 a, s32 b);
M753_CAMERA *fn_1_1DC00(M753_CAMERA *dst, M753_CAMERA *src);
M753_BROADCASTER *fn_1_1DC60(M753_BROADCASTER *bc);
M753_EVQUEUE *fn_1_1DD18(M753_EVQUEUE *queue, s16 del);
M753_EVQUEUE *fn_1_1DD80(M753_EVQUEUE *queue, s16 del);
M753_VECTOR *fn_1_1DDE0(M753_VECTOR *vec, s16 del);
M753_TREE *fn_1_1DE38(M753_TREE *map, s16 del);
M753_BROADCASTER *fn_1_1DEBC(M753_BROADCASTER *bc, s16 del);
void fn_1_1DF88(M753_TREE *map, s32 ch, void *value);
M753_CHPAIR *fn_1_1E134(M753_CHPAIR *pair, s16 del);
M753_CHPAIR *fn_1_1E1C8(M753_CHPAIR *pair, s16 del);
void fn_1_1E25C(M753_TREE *map, void *value);
void *fn_1_1E2EC(void *owner);
void *fn_1_1E3C0(void *owner, s16 del);
void fn_1_1E4C4(void);
void fn_1_1E594(M753_BROADCASTER *bc, M753_EVMSG *msg);
u8 fn_1_1E75C(M753_EVRECV *recv, M753_EVMSG *msg);
void fn_1_1E79C(M753_EVMSG *msg, float delay);
M753_EVRECV *fn_1_1EA18(M753_EVRECV *recv);
M753_EVRECV *fn_1_1EA34(M753_EVRECV *recv, s16 del);
void fn_1_1EB20(M753_EVRECV *recv, s32 ch);
void fn_1_1EB74(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_1EE38(s32 ch, s32 p1, float delay);
M753_TREE *fn_1_1F0F0(M753_TREE *map, s16 del);
M753_SET *fn_1_1F16C(M753_SET *set, s16 del);
u8 fn_1_1F1E8(M753_SET *set, void **value);
void fn_1_1F284(M753_CHNODE **result, M753_TREE *map, s32 *ch);
void fn_1_1F390(M753_TREENODE **it);
void fn_1_1F448(M753_TREE *map, M753_CHNODE *node);
void *fn_1_1FC10(void *tree);
void *fn_1_1FC18(void *tree);
void *fn_1_1FC1C(void *tree);
void *fn_1_1FC24(void *tree);
void fn_1_1FC28(M753_INSRESULT *result, M753_TREE *map, void *pair);
void *fn_1_1FD7C(M753_TREE *map, u8 *comp, u8 *alloc);
void fn_1_1FDBC(M753_SET *set, M753_TREENODE *node);
void fn_1_2021C(M753_INSRESULT *result, M753_SET *set, void **value);
M753_SET *fn_1_20358(M753_SET *dst, M753_SET *src);
void *fn_1_2045C(M753_SET *set, u8 *comp, u8 *alloc);
void fn_1_2049C(M753_TREENODE **result, M753_SET *set, void **value);
M753_CHNODE *fn_1_20584(M753_TREE *map, M753_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M753_TREENODE *fn_1_206C4(M753_SET *set, M753_TREENODE *parent, u8 left, u8 leftmost, void **value);
M753_TREENODE *fn_1_20810(M753_SET *set, M753_TREENODE *src);
void fn_1_20F00(u32 *parentColor, u8 red);
void fn_1_20F2C(M753_TREENODE *node, u8 red);
u8 fn_1_20F58(M753_TREENODE *node);
void fn_1_20F88(u32 *parentColor, M753_TREENODE *parent);
void fn_1_20F9C(M753_SET *set, M753_TREENODE **it);
void fn_1_210D8(M753_TREENODE *z, M753_TREENODE *root);
void *fn_1_21EB8(void *pair, s32 ch, M753_SET *set);
M753_SET *fn_1_21F10(M753_SET *set, s16 del);
void *fn_1_21F94(void *owner, s16 del);
float fn_1_21FF0(float frames);
void fn_1_22008(void *alloc);
void fn_1_2200C(void *alloc);
void fn_1_22010(void *alloc);
void fn_1_22014(void *alloc);
void fn_1_22018(void *alloc);
void fn_1_2201C(void *alloc, void *ptr);
void fn_1_22044(void *alloc);
void fn_1_22048(void *alloc, void *ptr);
void fn_1_22070(void *alloc, void *pair);
void fn_1_2209C(void *alloc, M753_CHPAIR *dst, M753_CHPAIR *src);
void *fn_1_220F0(M753_CHPAIR *dst, M753_CHPAIR *src);
M753_SET *fn_1_2213C(M753_SET *dst, M753_SET *src);
void fn_1_22178(void *alloc, u32 *ptr, u32 *value);
void *fn_1_221AC(void *alloc, u32 num);
void *fn_1_22210(M753_VECTOR *vec, s16 del);
void fn_1_2229C(M753_VECTOR *vec);
void fn_1_222F8(M753_VECTOR *vec, M753_EVENT *first, M753_EVENT *last, u8 *alloc);
void fn_1_22478(M753_VECTOR *vec, M753_EVENT *pos, s32 num, M753_EVENT *value);
void fn_1_22B7C(M753_EVQUEUE *queue);
void fn_1_22C00(M753_EVQUEUE *queue, M753_EVENT *event);
M753_EVQUEUE *fn_1_22C94(M753_EVQUEUE *queue, u8 *comp, M753_VECTOR *src);
void fn_1_22D78(M753_EVENT *first, M753_EVENT *last, u8 *comp);
void fn_1_22EA0(M753_EVENT *first, M753_EVENT *last, u8 *comp);
void fn_1_22FC4(M753_EVENT *first, M753_EVENT *last, u8 *comp);
void fn_1_2314C(M753_EVENT *first, s32 len, s32 hole, M753_EVENT *value, u8 *comp);
void *fn_1_23238(void *a, void *b);
void fn_1_23240(char *msg);
M753_EVDISPATCH *fn_1_2327C(M753_EVDISPATCH *disp, s32 ch);
M753_EVDISPATCH *fn_1_23310(M753_EVDISPATCH *disp, s16 del);
void fn_1_23450(M753_EVDISPATCH *disp, M753_EVHANDLER *handler, s32 key);
void fn_1_234B8(M753_EVDISPATCH *disp, M753_EVMSG *msg);
M753_TREE **fn_1_23560(M753_TREE **owner, s16 del);
M753_TREE *fn_1_23600(M753_TREE *tree, s16 del);
void fn_1_23684(void *alloc, M753_TREENODE *node);
void fn_1_236AC(void *alloc, M753_TREEPAIR *pair);
M753_TREE *fn_1_236B0(M753_TREE *tree, s16 del);
M753_TREENODE **fn_1_2372C(M753_TREENODE **result, M753_TREE *tree, s32 *key);
M753_TREENODE **fn_1_237C4(M753_TREENODE **result, M753_TREE *tree, s32 *key);
void fn_1_2385C(M753_TREE *tree, M753_TREENODE *node);
void *fn_1_23CBC(M753_TREE *tree);
void *fn_1_23CC4(M753_TREE *tree);
M753_TREENODE **fn_1_23CC8(M753_TREENODE **result, M753_TREE *tree, M753_TREEPAIR *pair);
M753_TREE *fn_1_23D9C(M753_TREE *tree, u8 *comp, u8 *alloc);
M753_TREENODE *fn_1_23DDC(M753_TREE *tree, M753_TREENODE *parent, u8 left, u8 leftmost, M753_TREEPAIR *pair);
void fn_1_23F44(void *alloc);
void fn_1_23F48(void *alloc);
M753_LISTENER *fn_1_23F4C(M753_LISTENER *obj, s32 eventId);
M753_LISTENER *fn_1_23FD0(M753_LISTENER *obj, s16 del);
M753_LISTENER *fn_1_24028(M753_LISTENER *obj, s16 del);
M753_GOBJMAN *fn_1_24094(M753_GOBJMAN *man);
M753_TREE *fn_1_24120(M753_TREE *map, s16 del);
M753_GOBJMAN *fn_1_241A4(M753_GOBJMAN *man, s16 del);
void fn_1_243D0(M753_GOBJMAN *man, M753_LISTENER *obj);
void fn_1_244B8(M753_LINKNODE *node);
void fn_1_244EC(M753_GOBJMAN *man, M753_TREEPAIR *pair);
void fn_1_24658(void);
void fn_1_24808(s32 id, void (*func)(void));
void fn_1_24910(s32 id, void (*func)(void));
M753_LINKNODE *fn_1_24A18(s32 id);
s32 fn_1_24AA4(s32 id);
void fn_1_24B98(s32 id, M753_VECTOR *out);
M753_TREE *fn_1_24CC8(M753_TREE *map, s16 del);
M753_TREE *fn_1_24D44(M753_TREE *map, s16 del);
M753_TREE *fn_1_24DC8(M753_TREE *map, s16 del);
void fn_1_24E44(M753_TREENODE **result, M753_TREE *map, s32 *key);
M753_TREEPAIR *fn_1_24F50(M753_TREE *map, s32 *key);
u8 fn_1_25078(M753_TREE *map, s32 *key);
void fn_1_251BC(M753_TREENODE **result, M753_TREE *map, s32 *key);
void fn_1_252C8(M753_TREE *map, M753_TREENODE *node);
void *fn_1_25728(void *tree);
void *fn_1_25730(void *tree);
void fn_1_25734(M753_INSRESULT *result, M753_TREE *map, M753_TREEPAIR *pair);
void fn_1_25888(M753_TREE *map, u8 *comp, u8 *alloc);
void fn_1_258C8(M753_TREE *map, M753_TREENODE *node);
void *fn_1_25D28(void *tree);
void *fn_1_25D30(void *tree);
void fn_1_25D34(M753_INSRESULT *result, M753_TREE *map, M753_TREEPAIR *pair);
void fn_1_25E88(M753_TREE *map, u8 *comp, u8 *alloc);
M753_TREENODE *fn_1_25EC8(M753_TREE *map, M753_TREENODE *parent, u8 left, u8 leftmost, M753_TREEPAIR *pair);
M753_TREENODE *fn_1_26030(M753_TREE *map, M753_TREENODE *parent, u8 left, u8 leftmost, M753_TREEPAIR *pair);
void fn_1_26198(M753_TREE *map, M753_TREENODE **it);
void *fn_1_262D4(void *obj, s16 del);
void fn_1_26330(M753_LINKNODE *list, void (*func)(M753_LINKNODE *));
M753_LINKNODE *fn_1_26420(M753_LINKNODE *node, s16 del);
void fn_1_26478(void *alloc);
void fn_1_2647C(void *alloc);
void fn_1_26480(void *alloc);
void fn_1_26484(void *alloc);
void fn_1_26488(void *alloc, void *ptr);
void fn_1_264B0(void *alloc);
void fn_1_264B4(void *alloc, void *ptr);
void fn_1_264DC(void *alloc);
M753_HOOKOBJ *fn_1_264E0(M753_HOOKOBJ *obj);
M753_HOOKOBJ *fn_1_26534(M753_HOOKOBJ *obj, s16 del);
void fn_1_265A8(HU3D_MODEL *model, Mtx *mtx);
void fn_1_265EC(M753_LINKNODE *node);
M753_LINKNODE *fn_1_265F8(M753_LINKNODE *node, s16 del);
void fn_1_2665C(M753_LINKNODE *node);
void fn_1_26680(M753_LINKNODE *node, M753_LINKNODE *head);
void fn_1_266B0(M753_LINKNODE *node, M753_LINKNODE *head);
void fn_1_266E0(M753_LINKNODE *src, M753_LINKNODE *dst);
void fn_1_26768(M753_LINKNODE *list, u8 (*comp)(M753_LINKNODE *, M753_LINKNODE *));
M753_LINKNODE *fn_1_26820(u8 (*comp)(M753_LINKNODE *, M753_LINKNODE *), M753_LINKNODE *list);
M753_LINKNODE *fn_1_26EC8(M753_LINKNODE **list);
M753_LINKNODE *fn_1_26F1C(u8 (*comp)(M753_LINKNODE *, M753_LINKNODE *), M753_LINKNODE *a, M753_LINKNODE *b);
M753_MGCORE *fn_1_26FC8(M753_MGCORE *core);
M753_MGCORE *fn_1_2704C(M753_MGCORE *core, s16 del);
void fn_1_27154(M753_MGCORE *core, s32 objMax, s32 prio);
void fn_1_271D8(M753_MGCORE *core);
void fn_1_27240(void);
void fn_1_27254(OMOBJ *obj);
u8 fn_1_272F8(M753_MGCORE *core);
void fn_1_27364(OMOBJ *obj);
void fn_1_27460(s32 player);
BOOL fn_1_274D4(s32 player);
void fn_1_27548(void);
void fn_1_275A8(void);
u8 fn_1_27608(void);
void fn_1_27684(void);
void fn_1_27864(s32 mes);
void fn_1_278E4(void);
void fn_1_27910(void);
void fn_1_2793C(void);
void fn_1_27960(void);
void fn_1_27964(M753_THREAD *thread);
void fn_1_279C4(M753_THREAD *thread);
void *fn_1_27A24(void *obj, s16 del);
void fn_1_27A80(void);
void fn_1_27B00(M753_MGCORE *core);
void fn_1_27B04(M753_MODEL *model);
M753_MODEL *fn_1_27B80(M753_MODEL *model, void *data);
M753_MODEL *fn_1_27C1C(M753_MODEL *model, u32 dataNum);
void fn_1_27C60(M753_MODEL *model, u32 dataNum);
M753_MODEL *fn_1_27D00(M753_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_27D9C(s32 type);
M753_MODEL *fn_1_27E08(M753_MODEL *model, s32 charNo, s32 type);
M753_MODEL *fn_1_27F1C(M753_MODEL *model, M753_MODEL *src);
M753_MODEL *fn_1_27FCC(M753_MODEL *model, M753_MODEL *src);
void fn_1_28080(M753_MODEL *model, s16 id);
void fn_1_280C8(M753_MODEL *model, u32 attr);
void fn_1_28100(M753_MODEL *model, u32 attr);
u32 fn_1_28138(M753_MODEL *model);
void fn_1_2816C(M753_MODEL *model, M753_XFORMOBJ *obj);
void fn_1_281E8(M753_MODEL *model, HuVecF *pos);
void fn_1_28230(M753_MODEL *model, HuVecF *pos);
void fn_1_28278(M753_MODEL *model, HuVecF *rot);
void fn_1_282C0(M753_MODEL *model, HuVecF *rot);
void fn_1_28308(M753_MODEL *model, float rotY);
float fn_1_28358(M753_MODEL *model);
void fn_1_28394(M753_MODEL *model, HuVecF *scale);
void fn_1_283DC(M753_MODEL *model, float scale);
void fn_1_28424(M753_MODEL *model, float tpLvl);
void fn_1_2845C(M753_MODEL *model, s16 layer);
void fn_1_28494(M753_MODEL *model, u16 camBit);
u8 fn_1_284CC(M753_MODEL *model, u16 camBit);
s16 fn_1_28518(M753_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
void fn_1_28580(M753_MODEL *model, u8 dynamic);
void fn_1_285C4(M753_MODEL *model, HuVecF *amb);
void fn_1_28608(M753_MODEL *model, void *hookData);
MtxPtr fn_1_28628(M753_MODEL *model);
void fn_1_28648(M753_MODEL *model, Mtx mtx);
void fn_1_286B0(M753_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_286F4(M753_MODEL *model, char *objName);
void fn_1_28740(M753_MODEL *model, M753_VECTOR *out);
void fn_1_287EC(M753_MODEL *model, M753_VECTOR *out, char *exclude);
M753_VECTOR *fn_1_28884(M753_VECTOR *vec, s16 del);
M753_VECTOR *fn_1_28918(M753_VECTOR *vec, s16 del);
void fn_1_289A4(M753_MODEL *model, M753_VECTOR *out, M753_VECTOR *exclude);
void fn_1_28B20(M753_MODEL *model);
void fn_1_28B50(M753_MODEL *model, char *objName);
void fn_1_28BB4(M753_MODEL *model, char *objName);
void fn_1_28C18(M753_MODEL *model);
void fn_1_28C48(M753_MODEL *model);
void fn_1_28C78(M753_MODEL *model, char *objName);
void fn_1_28CB0(M753_MODEL *model);
void fn_1_28CE0(M753_MODEL *model, char *objName);
void fn_1_28D44(M753_MODEL *model, char *objName);
void fn_1_28DA4(M753_MODEL *model, char *objName);
void fn_1_28E04(M753_MODEL *model, char *objName);
void fn_1_28E98(M753_MODEL *model, char *objName);
void fn_1_28F2C(M753_MODEL *model, char *objName, HuVecF *pos);
void fn_1_28F7C(M753_MODEL *model, float time);
void fn_1_28FB4(M753_MODEL *model, float time);
void fn_1_28FEC(M753_MODEL *model, float time);
void fn_1_29024(M753_MODEL *model, float start, float end);
float fn_1_2909C(M753_MODEL *model);
float fn_1_29120(M753_MODEL *model);
float fn_1_29154(M753_MODEL *model);
float fn_1_29188(M753_MODEL *model);
float fn_1_291BC(M753_MODEL *model);
float fn_1_291F0(M753_MODEL *model);
void fn_1_29224(M753_MODEL *model, float speed, u8 perSecond);
void fn_1_2932C(M753_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_293CC(M753_MODEL *model);
u8 fn_1_29434(M753_MODEL *model);
u8 fn_1_2955C(M753_MODEL *model);
void fn_1_295A0(M753_MODEL *model);
void fn_1_295D0(M753_MODEL *model);
void fn_1_29600(M753_MODEL *model, char *objName, u32 attr);
void fn_1_29640(M753_MODEL *model, char *objName, s16 hookId);
void fn_1_29680(M753_MODEL *model);
void fn_1_296B0(M753_MODEL *model, char *objName, s16 id);
void fn_1_29704(void);
void fn_1_29718(void);
char **fn_1_2972C(M753_VECTOR *vec, char **pos);
M753_MOTMODEL *fn_1_297BC(M753_MOTMODEL *mm, u32 dataNum);
M753_VECTOR *fn_1_29828(M753_VECTOR *vec, s16 del);
M753_VECTOR *fn_1_29888(M753_VECTOR *vec, s16 del);
M753_MOTMODEL *fn_1_298E0(M753_MOTMODEL *mm, M753_MODEL *src);
M753_MOTMODEL *fn_1_2994C(M753_MOTMODEL *mm, s16 del);
void fn_1_299D8(M753_MOTMODEL *mm, u32 dataNum);
void fn_1_29A74(M753_MOTMODEL *mm, u32 *list, s32 num);
void fn_1_29B38(M753_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_29C2C(M753_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr);
void fn_1_29D40(M753_MOTMODEL *mm, u32 dataNum);
void fn_1_29DB8(M753_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_29E88(M753_MOTMODEL *mm, u32 dataNum, u16 attr);
u8 fn_1_29EC4(M753_MOTMODEL *mm);
u8 fn_1_29F08(M753_MOTENT *ent, u32 dataNum);
s16 fn_1_29F1C(M753_MOTMODEL *mm, u32 dataNum);
void fn_1_2A098(M753_VECTOR *vec, M753_MOTENT *pos, u32 num, M753_MOTENT *value);
void *fn_1_2A6D0(M753_VECTOR *vec, s16 del);
void fn_1_2A75C(M753_VECTOR *vec);
void fn_1_2A7B8(M753_MT *mt, u32 seed);
void fn_1_2A82C(M753_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_2A9F0(M753_MT *mt);
s32 fn_1_2AB7C(M753_MT *mt);
float fn_1_2AD14(M753_MT *mt);
float fn_1_2AED8(M753_MT *mt);
float fn_1_2B09C(M753_MT *mt);
double fn_1_2B270(M753_MT *mt);
float fn_1_2B5E8(M753_MT *mt);
void fn_1_2B7B8(u32 seed);
s32 fn_1_2B7E8(void);
s32 fn_1_2B810(s32 max);
float fn_1_2B86C(void);
float fn_1_2B894(float max);
float fn_1_2B8CC(float min, float max);
void fn_1_2B91C(void);
void fn_1_2C430(void);
s32 fn_1_2C434(void);
M753_THREAD *fn_1_2C458(M753_THREAD *th, u32 stackSize);
M753_THREAD *fn_1_2C4D4(M753_THREAD *th, s16 del);
u8 fn_1_2C538(M753_THREAD *th);
s32 fn_1_2C580(M753_THREAD *th, s32 value);
s32 fn_1_2C604(M753_THREAD *th, s32 value);
void *fn_1_2C664(void *arg);
M753_OSTHREAD *fn_1_2C6C0(M753_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M753_OSTHREAD *fn_1_2C748(M753_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_2C7C4(M753_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M753_OSTHREAD *fn_1_2C888(M753_OSTHREAD *th, s16 del);
u32 fn_1_2C9A0(M753_OSTHREAD *th);
BOOL fn_1_2CA40(u32 *stack, s32 mode);
void fn_1_2CAB4(u32 *stack, u32 words);
M753_TIMER *fn_1_2CB00(M753_TIMER *timer, s32 type);
M753_TIMER *fn_1_2CB98(M753_TIMER *timer, s16 del);
void fn_1_2CBEC(M753_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime);
s32 fn_1_2CC34(M753_TIMER *timer);
void fn_1_2CC64(M753_TIMER *timer, float x, float y);
void fn_1_2CCA4(M753_TIMER *timer, s32 x, s32 y);
void fn_1_2CD54(M753_TIMER *timer, float *x, float *y);
void fn_1_2CD94(M753_TIMER *timer, s32 offType);
void fn_1_2CE18(M753_TIMER *timer);
void fn_1_2CE48(M753_TIMER *timer);
void fn_1_2CE74(M753_TIMER *timer);
void fn_1_2CEA4(M753_TIMER *timer);
u8 fn_1_2CEE0(M753_TIMER *timer);
void fn_1_2CF20(M753_TIMER *timer, s32 recordTime);
void fn_1_2CF6C(M753_TIMER *timer, u8 r, u8 g, u8 b);

/* ---- The game (game.c): functions the library calls ---- */
void fn_1_230C(M753_VECTOR *vec, u32 *pos, s32 num, u32 *value);
void fn_1_3E54(M753_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void *fn_1_4404(M753_VECTOR *vec, s16 del);
void fn_1_44FC(M753_VECTOR *vec);
double fn_1_810(double sec);
s32 fn_1_9C4(s32 sec);

#endif
