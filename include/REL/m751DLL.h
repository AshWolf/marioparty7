#ifndef M751DLL_H
#define M751DLL_H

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

/* 3D sound: screen layout per camera (a table) and distance volume (a table). */
/* Pad and wrapped angle (from m701). */
typedef struct M751_WRAPANGLE_s {
    float min; /* 0x00 */
    float max; /* 0x04 */
    float range; /* 0x08 */
    float value; /* 0x0C */
} M751_WRAPANGLE;

typedef struct M751_COMPAD_s {
    u16 camBit; /* 0x00 */
    M751_WRAPANGLE dir; /* 0x04 */
    float stickX; /* 0x14 */
    float stickY; /* 0x18 */
    u32 btnDown; /* 0x1C */
    u32 btn; /* 0x20 */
} M751_COMPAD;

typedef struct M751_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M751_PANINFO;

typedef struct M751_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M751_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M751_FILE_s {
    u8 data[0x50];
} M751_FILE;
extern M751_FILE __files[];
#define M751_STDERR (&__files[2])
int fprintf(M751_FILE *file, const char *fmt, ...);
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, s32 wrapS, s32 wrapT, s32 filter);

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M751_TREENODE_s {
    struct M751_TREENODE_s *left; /* 0x00 */
    struct M751_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M751_TREENODE;

typedef struct M751_TREE_s {
    u32 size; /* 0x00 */
    M751_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M751_TREENODE *leftmost; /* 0x0C */
} M751_TREE;

typedef struct M751_TREEPAIR_s {
    u32 key;
    void *value;
} M751_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M751_MEMBLOCK_s {
    struct M751_MEMBLOCK_s *next; /* 0x00 */
    struct M751_MEMBLOCK_s *prev; /* 0x04 */
    struct M751_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x10];
} M751_MEMBLOCK;

typedef struct M751_MEMMAN_s {
    M751_MEMBLOCK *freeList; /* 0x00 */
    M751_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M751_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M751_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M751_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M751_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M751_VECTOR;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M751_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M751_FITVIEW;

typedef struct M751_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M751_FITTARGET;

typedef struct M751_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M751_VECTOR pts; /* 0x34: HuVecF */
    M751_VECTOR rad; /* 0x40: float */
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
} M751_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M751_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M751_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M751_SET_s {
    u32 size; /* 0x00 */
    M751_TREENODE *root; /* 0x04: the header node's left */
    M751_TREENODE *leftmost; /* 0x08 */
} M751_SET;

typedef struct M751_CHNODE_s {
    struct M751_CHNODE_s *left; /* 0x00 */
    struct M751_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    s32 ch; /* 0x0C */
    M751_SET set; /* 0x10 */
} M751_CHNODE;

typedef struct M751_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M751_EVMSG;

typedef struct M751_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M751_EVENT;

typedef struct M751_EVQUEUE_s {
    M751_VECTOR events; /* 0x00: M751_EVENT */
    u8 comp; /* 0x0C */
} M751_EVQUEUE;

typedef struct M751_BROADCASTER_s {
    M751_TREE channels; /* 0x00 */
    M751_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M751_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M751_EVRECV_s {
    void **vtbl;
} M751_EVRECV;

/* An event dispatcher (not in m702): handlers registered by the event's first parameter. */
typedef struct M751_EVHANDLER_s {
    void **vtbl; /* vtbl[2] dtor, vtbl[3] OnEvent(self, msg) */
} M751_EVHANDLER;

typedef struct M751_EVDISPATCH_s {
    M751_EVRECV base; /* 0x00 */
    M751_TREE *handlers; /* 0x04 */
} M751_EVDISPATCH;

typedef struct M751_EVFUNC_s {
    u8 (*func)(M751_EVRECV *recv, M751_EVMSG *msg);
    M751_EVMSG *msg;
} M751_EVFUNC;

typedef struct M751_INSRESULT_s {
    void *node;
    u8 inserted;
} M751_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M751_CHPAIR_s {
    s32 ch;
    M751_SET set;
} M751_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M751_DEBUGCAM_s {
    M751_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M751_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M751_LINKNODE_s {
    struct M751_LINKNODE_s *prev; /* 0x00 */
    struct M751_LINKNODE_s *next; /* 0x04 */
} M751_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M751_LISTENER_s {
    M751_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M751_LISTENER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M751_GOBJMAN_s {
    M751_TREE lists; /* 0x00: map<s32, M751_LINKNODE *> */
    M751_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M751_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M751_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (the main object). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M751_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M751_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M751_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M751_MT;

/* sphere.cpp (math.c): a sphere. */
typedef struct M751_SPHERE_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M751_SPHERE;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M751_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} OSSemaphore;
void OSInitSemaphore(OSSemaphore *sem, s32 count);
s32 OSWaitSemaphore(OSSemaphore *sem);
s32 OSSignalSemaphore(OSSemaphore *sem);

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M751_OSTHREAD_s {
    OSThread thread; /* 0x000: 0x310 in this SDK's header, 0x318 in the game's */
    u32 threadPad[2]; /* 0x310 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M751_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M751_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M751_OSTHREAD os; /* 0x008 */
    OSSemaphore sem; /* 0x328 */
    s32 value; /* 0x334 */
} M751_THREAD;

/* timer.cpp: a minigame timer. */
typedef struct M751_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M751_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M751_MODEL_s {
    s16 id; /* 0x00 */
} M751_MODEL;

/* A motion loaded for a model, by data number. */
typedef struct M751_MOTENT_s {
    u32 dataNum; /* 0x00 */
    s16 motId; /* 0x04 */
} M751_MOTENT;

/* A model with the joint motions loaded for it (vector of M751_MOTENT at 0x4). */
typedef struct M751_MOTMODEL_s {
    M751_MODEL model; /* 0x00 */
    M751_VECTOR mots; /* 0x04 */
} M751_MOTMODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M751_HOOKOBJ_s {
    M751_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M751_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's a helper applies it to a model). */
typedef struct M751_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M751_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M751_CAMMOTION_s {
    M751_MODEL model; /* 0x00 */
    M751_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M751_CAMMOTION;

typedef struct M751_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M751_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M751_CHARMODEL_s {
    M751_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M751_VECTOR motions; /* 0x08: M751_CHARMOT */
} M751_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M751_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M751_CHARMODEL chr; /* 0x04 */
} M751_PLAYER;

typedef struct M751_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M751_CHARMOTFUNC;

/* __register_global_object chain entry. */
typedef struct M751_DTORLINK_s {
    struct M751_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M751_DTORLINK;

/* scorebox.cpp (not in m702): a score box sprite group that stays inside its bounds. */
typedef struct M751_SCOREBOX_s {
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
} M751_SCOREBOX;
/* ---- The game (game.c) ---- */

double fn_1_7244(double sec);
s32 fn_1_71C0(s32 sec);
void fn_1_60E0(M751_VECTOR *vec, u32 *pos, s32 num, u32 *value);
void fn_1_2C490(M751_VECTOR *vec, s16 *pos, s32 num, s16 *value);

HU3D_CAMERA *fn_1_15780(u16 mask);
M751_PANINFO *fn_1_157E4(u16 mask);
float fn_1_15848(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M751_PANINFO *info);
s32 fn_1_1599C(float dist);
s16 fn_1_15A90(HuVecF *screen, M751_PANINFO *info);
s32 fn_1_15B80(s32 seNo);
void fn_1_15BA8(s32 seNo);
void fn_1_15BD0(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_15BFC(void);
void fn_1_15C00(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_15C60(s32 layout);
s32 fn_1_16088(u16 camMask, HuVecF *pos);
s16 fn_1_1620C(u16 mask, HuVecF *pos);
void fn_1_164A4(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_16884(u16 mask, s32 seId, HuVecF *pos);
void fn_1_16B44(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_16E0C(u16 mask, s32 seId, HuVecF *pos);
void fn_1_17204(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_17604(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_178D4(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_17B94(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_17D34(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_17ECC(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_18318(s32 seNo, s16 pitch);
M751_TREE *fn_1_18350(void);
M751_TREE *fn_1_183D0(M751_TREE *tree, s16 del);
void fn_1_18454(void);
ANIMDATA *fn_1_184F0(u32 dataNum);
M751_TREE *fn_1_185B0(void);
void fn_1_18630(void);
void fn_1_186CC(u32 *dataNum, s32 num);
ANIMDATA *fn_1_187BC(u32 dataNum);
void fn_1_18898(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M751_TREE *fn_1_189E0(M751_TREE *tree, s16 del);
M751_TREEPAIR *fn_1_18A5C(M751_TREE *tree, u32 *key);
void fn_1_18B84(M751_TREENODE **result, M751_TREE *tree, u32 *key);
void fn_1_18C90(M751_TREE *tree, M751_TREENODE *node);
void *fn_1_190F0(M751_TREE *tree);
void *fn_1_190F8(M751_TREE *tree);
M751_TREE *fn_1_190FC(M751_TREE *tree, u8 *comp, u8 *alloc);
M751_TREENODE *fn_1_1913C(M751_TREE *tree, M751_TREENODE *parent, u8 left, u8 leftmost, M751_TREEPAIR *pair);
void fn_1_192A4(M751_TREENODE *x, M751_TREENODE *root);
void fn_1_196E4(M751_TREENODE *x, M751_TREENODE **root);
void fn_1_197AC(M751_TREENODE *x, M751_TREENODE **root);
M751_TREE *fn_1_19874(M751_TREE *tree, s16 del);
void fn_1_198D0(void *alloc);
void fn_1_198D4(M751_TREE *tree);
void fn_1_198D8(void *alloc, M751_TREENODE *node, s32 num);
void fn_1_19900(void *alloc, void *pair);
void *fn_1_19904(s32 size);
void fn_1_19988(void);
asm s32 fn_1_19A54(register void *ptmf);
asm s32 fn_1_19A84(register void *a, register void *b);
asm void fn_1_19AC0(void);
asm void fn_1_19AF4(void);
asm void fn_1_19B28(void);
asm void fn_1_19B50(void);
asm void *fn_1_19B78(register s32 offset, register void *src, register void *dst);
void *fn_1_19B9C(u32 size);
void *fn_1_19C1C(u32 size);
void fn_1_19C9C(void *ptr);
void fn_1_19D00(void *ptr);
void *fn_1_19D64(M751_MEMMAN *man, M751_MEMBLOCK *block, s32 size);
M751_MEMMAN *fn_1_19DF8(void *buf, s32 size);
void fn_1_19E48(M751_MEMMAN *man, void *ptr);
void fn_1_19F2C(M751_MEMMAN *man, M751_MEMBLOCK *block);
void fn_1_19F70(M751_MEMMAN *man, void *start, s32 size);
void *fn_1_19FE8(M751_MEMMAN *man, u32 size);
M751_MEMBLOCK *fn_1_1A050(M751_MEMMAN *man, u32 size);
void fn_1_1A0A8(M751_CAMERA *cam, float pitch, float yaw);
void fn_1_1A16C(M751_CAMERA *cam, float pitch);
void fn_1_1A3C4(M751_CAMERA *cam, float roll);
void fn_1_1A430(M751_CAMERA *cam);
void fn_1_1A48C(M751_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_1A534(M751_CAMERA *cam, Mtx out);
void fn_1_1A588(M751_CAMERA *cam, HuVecF *ofs);
void fn_1_1A5F0(M751_CAMERA *cam, HuVecF *ofs);
void fn_1_1A644(M751_CAMERA *cam);
void fn_1_1A6D8(M751_CAMERA *cam, HuVecF *pos);
void fn_1_1A744(M751_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_1A7FC(M751_CAMERA *cam, u16 bit);
void fn_1_1A83C(M751_CAMERA *cam, u16 bit);
void fn_1_1A87C(M751_CAMERA *cam);
float fn_1_1A8B4(M751_CAMERA *cam, M751_FITVIEW *view, M751_VECTOR *targets);
M751_CAMFIT *fn_1_1A980(M751_CAMFIT *fit, s16 del);
float fn_1_1AB6C(M751_CAMERA *cam, M751_FITVIEW *view, M751_FITTARGET *target);
M751_VECTOR *fn_1_1ACA8(M751_VECTOR *vec, s16 del);
M751_VECTOR *fn_1_1AD3C(M751_VECTOR *vec, s16 del);
void fn_1_1ADC8(M751_CAMFIT *fit, M751_CAMERA *cam, M751_FITVIEW *view, M751_VECTOR *targets);
s32 fn_1_1AE58(M751_CAMFIT *fit, M751_CAMERA *cam, M751_VECTOR *targets);
void fn_1_1B020(M751_CAMFIT *fit, M751_FITVIEW *view);
void fn_1_1B1C0(M751_CAMFIT *fit);
void fn_1_1B498(M751_CAMFIT *fit);
void fn_1_1B56C(M751_CAMFIT *fit, M751_FITVIEW *view);
void fn_1_1B87C(M751_CAMFIT *fit, M751_CAMERA *cam);
void fn_1_1B944(M751_FITVIEW *view);
void fn_1_1B9D8(M751_FITVIEW *view, u16 bit);
void fn_1_1BA50(M751_FITVIEW *view, u16 bit);
void fn_1_1BAA8(M751_VECTOR *vec, s32 num, void *value);
void fn_1_1BBA0(M751_VECTOR *vec, u32 num);
void fn_1_A06C(M751_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void fn_1_1BCD4(M751_VECTOR *vec, u32 num);
void fn_1_A988(M751_VECTOR *vec);
M751_VECTOR *fn_1_A61C(M751_VECTOR *vec, s16 del);
M751_CAMMOTION *fn_1_1BEF8(M751_CAMMOTION *cam, u32 dataNum, u16 camBit);
M751_CAMMOTION *fn_1_1BF90(M751_CAMMOTION *cam, s16 del);
void fn_1_1C020(M751_CAMMOTION *cam, u16 camBit);
void fn_1_1C0AC(M751_CAMMOTION *cam, u16 camBit);
void fn_1_1C108(M751_CAMMOTION *cam);
u8 fn_1_1C15C(M751_CAMMOTION *cam);
float fn_1_1C190(M751_CAMMOTION *cam);
void fn_1_1C208(M751_CAMMOTION *cam);
void fn_1_1C268(M751_LISTENER *listener);
M751_CAMMOTION *fn_1_1C270(M751_LISTENER *listener, s16 del);
M751_MODEL *fn_1_1C278(M751_MODEL *model, s16 del);
M751_CHARMODEL *fn_1_1C2D0(M751_CHARMODEL *chr, s32 charNo, s32 type);
M751_VECTOR *fn_1_1C35C(M751_VECTOR *vec, s16 del);
M751_VECTOR *fn_1_1C3BC(M751_VECTOR *vec, s16 del);
M751_CHARMODEL *fn_1_1C414(M751_CHARMODEL *chr);
M751_CHARMODEL *fn_1_1C46C(M751_CHARMODEL *chr, s16 del);
void fn_1_1C580(M751_CHARMODEL *chr, s16 id, s32 charNo);
void fn_1_1C5C4(M751_CHARMODEL *chr, u32 dataNum);
void fn_1_1C654(M751_CHARMODEL *chr, u32 *dataNum, s32 num);
void fn_1_1C70C(M751_CHARMODEL *chr, u32 dataNum, u32 attr);
void fn_1_1C7DC(M751_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr);
void fn_1_1C8CC(M751_CHARMODEL *chr, u32 dataNum, u16 attr);
void fn_1_1C908(M751_CHARMODEL *chr, float time);
float fn_1_1C944(M751_CHARMODEL *chr);
float fn_1_1C9B0(M751_CHARMODEL *chr);
u8 fn_1_1C9E4(M751_CHARMODEL *chr);
u32 fn_1_1CA28(M751_CHARMODEL *chr);
void fn_1_1CA64(M751_CHARMODEL *chr, u32 dataNum);
void fn_1_1CAB8(M751_CHARMODEL *chr);
void fn_1_1CB00(M751_CHARMODEL *chr);
u8 fn_1_1CB48(M751_CHARMOT *entry, u32 dataNum);
s16 fn_1_1CB5C(M751_CHARMODEL *chr, u32 dataNum);
void fn_1_1CCF0(M751_CHARMOT *begin, M751_CHARMOT *end, M751_CHARMOTFUNC *func);
void fn_1_1CD68(M751_VECTOR *vec, M751_CHARMOT *pos, s32 num, M751_CHARMOT *value);
void *fn_1_1D3A0(M751_VECTOR *vec, s16 del);
void fn_1_1D42C(M751_VECTOR *vec);
M751_BROADCASTER *fn_1_1D488(M751_BROADCASTER *bc);
M751_EVQUEUE *fn_1_1D540(M751_EVQUEUE *queue, s16 del);
M751_EVQUEUE *fn_1_1D5A8(M751_EVQUEUE *queue, s16 del);
M751_VECTOR *fn_1_1D608(M751_VECTOR *vec, s16 del);
M751_TREE *fn_1_1D660(M751_TREE *map, s16 del);
M751_BROADCASTER *fn_1_1D6E4(M751_BROADCASTER *bc, s16 del);
void fn_1_1D7B0(M751_TREE *map, s32 ch, void *value);
M751_CHPAIR *fn_1_1D95C(M751_CHPAIR *pair, s16 del);
M751_CHPAIR *fn_1_1D9F0(M751_CHPAIR *pair, s16 del);
void fn_1_1DA84(M751_TREE *map, void *value);
void *fn_1_1DB14(void *owner);
void *fn_1_1DBE8(void *owner, s16 del);
void fn_1_1DCEC(void);
void fn_1_1DDBC(M751_BROADCASTER *bc, M751_EVMSG *msg);
u8 fn_1_1DF84(M751_EVRECV *recv, M751_EVMSG *msg);
void fn_1_1DFC4(M751_EVMSG *msg, float delay);
M751_EVRECV *fn_1_1E240(M751_EVRECV *recv);
M751_EVRECV *fn_1_1E25C(M751_EVRECV *recv, s16 del);
void fn_1_1E348(M751_EVRECV *recv, s32 ch);
void fn_1_1E39C(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_1E660(s32 ch, s32 p1, float delay);
M751_TREE *fn_1_1E918(M751_TREE *map, s16 del);
M751_SET *fn_1_1E994(M751_SET *set, s16 del);
u8 fn_1_1EA10(M751_SET *set, void **value);
void fn_1_1EAAC(M751_CHNODE **result, M751_TREE *map, s32 *ch);
void fn_1_1EBB8(M751_TREENODE **it);
void fn_1_1EC70(M751_TREE *map, M751_CHNODE *node);
void *fn_1_1F438(void *tree);
void *fn_1_1F440(void *tree);
void *fn_1_1F444(void *tree);
void *fn_1_1F44C(void *tree);
void fn_1_1F450(M751_INSRESULT *result, M751_TREE *map, void *pair);
void *fn_1_1F5A4(M751_TREE *map, u8 *comp, u8 *alloc);
void fn_1_1F5E4(M751_SET *set, M751_TREENODE *node);
void fn_1_1FA44(M751_INSRESULT *result, M751_SET *set, void **value);
M751_SET *fn_1_1FB80(M751_SET *dst, M751_SET *src);
void *fn_1_1FC84(M751_SET *set, u8 *comp, u8 *alloc);
void fn_1_1FCC4(M751_TREENODE **result, M751_SET *set, void **value);
M751_CHNODE *fn_1_1FDAC(M751_TREE *map, M751_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M751_TREENODE *fn_1_1FEEC(M751_SET *set, M751_TREENODE *parent, u8 left, u8 leftmost, void **value);
M751_TREENODE *fn_1_20038(M751_SET *set, M751_TREENODE *src);
void fn_1_20728(u32 *parentColor, u8 red);
void fn_1_20754(M751_TREENODE *node, u8 red);
u8 fn_1_20780(M751_TREENODE *node);
void fn_1_207B0(u32 *parentColor, M751_TREENODE *parent);
void fn_1_207C4(M751_SET *set, M751_TREENODE **it);
void fn_1_20900(M751_TREENODE *z, M751_TREENODE *root);
void *fn_1_216E0(void *pair, s32 ch, M751_SET *set);
M751_SET *fn_1_21738(M751_SET *set, s16 del);
void *fn_1_217BC(void *owner, s16 del);
float fn_1_21818(float frames);
void fn_1_21830(void *alloc);
void fn_1_21834(void *alloc);
void fn_1_21838(void *alloc);
void fn_1_2183C(void *alloc);
void fn_1_21840(void *alloc);
void fn_1_21844(void *alloc, void *ptr);
void fn_1_2186C(void *alloc);
void fn_1_21870(void *alloc, void *ptr);
void fn_1_21898(void *alloc, void *pair);
void fn_1_218C4(void *alloc, M751_CHPAIR *dst, M751_CHPAIR *src);
void *fn_1_21918(M751_CHPAIR *dst, M751_CHPAIR *src);
M751_SET *fn_1_21964(M751_SET *dst, M751_SET *src);
void fn_1_219A0(void *alloc, u32 *ptr, u32 *value);
void *fn_1_219D4(void *alloc, u32 num);
void *fn_1_21A38(M751_VECTOR *vec, s16 del);
void fn_1_21AC4(M751_VECTOR *vec);
void fn_1_21B20(M751_VECTOR *vec, M751_EVENT *first, M751_EVENT *last, u8 *alloc);
void fn_1_21CA0(M751_VECTOR *vec, M751_EVENT *pos, s32 num, M751_EVENT *value);
void fn_1_223A4(M751_EVQUEUE *queue);
void fn_1_22428(M751_EVQUEUE *queue, M751_EVENT *event);
M751_EVQUEUE *fn_1_224BC(M751_EVQUEUE *queue, u8 *comp, M751_VECTOR *src);
void fn_1_225A0(M751_EVENT *first, M751_EVENT *last, u8 *comp);
void fn_1_226C8(M751_EVENT *first, M751_EVENT *last, u8 *comp);
void fn_1_227EC(M751_EVENT *first, M751_EVENT *last, u8 *comp);
void fn_1_22974(M751_EVENT *first, s32 len, s32 hole, M751_EVENT *value, u8 *comp);
void *fn_1_22A60(void *a, void *b);
void fn_1_22A68(char *msg);
M751_EVDISPATCH *fn_1_22AA4(M751_EVDISPATCH *disp, s32 ch);
M751_EVDISPATCH *fn_1_22B38(M751_EVDISPATCH *disp, s16 del);
void fn_1_22C78(M751_EVDISPATCH *disp, M751_EVHANDLER *handler, s32 key);
void fn_1_22CE0(M751_EVDISPATCH *disp, M751_EVMSG *msg);
M751_TREE **fn_1_22D88(M751_TREE **owner, s16 del);
M751_TREE *fn_1_22E28(M751_TREE *tree, s16 del);
void fn_1_22EAC(void *alloc, M751_TREENODE *node);
void fn_1_22ED4(void *alloc, M751_TREEPAIR *pair);
M751_TREE *fn_1_22ED8(M751_TREE *tree, s16 del);
M751_TREENODE **fn_1_22F54(M751_TREENODE **result, M751_TREE *tree, s32 *key);
M751_TREENODE **fn_1_22FEC(M751_TREENODE **result, M751_TREE *tree, s32 *key);
void fn_1_23084(M751_TREE *tree, M751_TREENODE *node);
void *fn_1_234E4(M751_TREE *tree);
void *fn_1_234EC(M751_TREE *tree);
M751_TREENODE **fn_1_234F0(M751_TREENODE **result, M751_TREE *tree, M751_TREEPAIR *pair);
M751_TREE *fn_1_235C4(M751_TREE *tree, u8 *comp, u8 *alloc);
M751_TREENODE *fn_1_23604(M751_TREE *tree, M751_TREENODE *parent, u8 left, u8 leftmost, M751_TREEPAIR *pair);
void fn_1_2376C(void *alloc);
void fn_1_23770(void *alloc);
M751_LISTENER *fn_1_23774(M751_LISTENER *obj, s32 eventId);
M751_LISTENER *fn_1_237F8(M751_LISTENER *obj, s16 del);
M751_LISTENER *fn_1_23850(M751_LISTENER *obj, s16 del);
M751_GOBJMAN *fn_1_238BC(M751_GOBJMAN *man);
M751_TREE *fn_1_23948(M751_TREE *map, s16 del);
M751_GOBJMAN *fn_1_239CC(M751_GOBJMAN *man, s16 del);
void fn_1_23BF8(M751_GOBJMAN *man, M751_LISTENER *obj);
void fn_1_23CE0(M751_LINKNODE *node);
void fn_1_23D14(M751_GOBJMAN *man, M751_TREEPAIR *pair);
void fn_1_23E80(void);
void fn_1_24030(s32 id, void (*func)(void));
void fn_1_24138(s32 id, void (*func)(void));
M751_LINKNODE *fn_1_24240(s32 id);
s32 fn_1_242CC(s32 id);
void fn_1_243C0(s32 id, M751_VECTOR *out);
M751_TREE *fn_1_244F0(M751_TREE *map, s16 del);
M751_TREE *fn_1_2456C(M751_TREE *map, s16 del);
M751_TREE *fn_1_245F0(M751_TREE *map, s16 del);
void fn_1_2466C(M751_TREENODE **result, M751_TREE *map, s32 *key);
M751_TREEPAIR *fn_1_24778(M751_TREE *map, s32 *key);
u8 fn_1_248A0(M751_TREE *map, s32 *key);
void fn_1_249E4(M751_TREENODE **result, M751_TREE *map, s32 *key);
void fn_1_24AF0(M751_TREE *map, M751_TREENODE *node);
void *fn_1_24F50(void *tree);
void *fn_1_24F58(void *tree);
void fn_1_24F5C(M751_INSRESULT *result, M751_TREE *map, M751_TREEPAIR *pair);
void fn_1_250B0(M751_TREE *map, u8 *comp, u8 *alloc);
void fn_1_250F0(M751_TREE *map, M751_TREENODE *node);
void *fn_1_25550(void *tree);
void *fn_1_25558(void *tree);
void fn_1_2555C(M751_INSRESULT *result, M751_TREE *map, M751_TREEPAIR *pair);
void fn_1_256B0(M751_TREE *map, u8 *comp, u8 *alloc);
M751_TREENODE *fn_1_256F0(M751_TREE *map, M751_TREENODE *parent, u8 left, u8 leftmost, M751_TREEPAIR *pair);
M751_TREENODE *fn_1_25858(M751_TREE *map, M751_TREENODE *parent, u8 left, u8 leftmost, M751_TREEPAIR *pair);
void fn_1_259C0(M751_TREE *map, M751_TREENODE **it);
void *fn_1_25AFC(void *obj, s16 del);
void fn_1_25B58(M751_LINKNODE *list, void (*func)(M751_LINKNODE *));
M751_LINKNODE *fn_1_25C48(M751_LINKNODE *node, s16 del);
void fn_1_25CA0(void *alloc);
void fn_1_25CA4(void *alloc);
void fn_1_25CA8(void *alloc);
void fn_1_25CAC(void *alloc);
void fn_1_25CB0(void *alloc, void *ptr);
void fn_1_25CD8(void *alloc);
void fn_1_25CDC(void *alloc, void *ptr);
void fn_1_25D04(void *alloc);
M751_HOOKOBJ *fn_1_25D08(M751_HOOKOBJ *obj);
M751_HOOKOBJ *fn_1_25D5C(M751_HOOKOBJ *obj, s16 del);
void fn_1_25DD0(HU3D_MODEL *model, Mtx *mtx);
void fn_1_25E14(M751_LINKNODE *node);
M751_LINKNODE *fn_1_25E20(M751_LINKNODE *node, s16 del);
void fn_1_25E84(M751_LINKNODE *node);
void fn_1_25EA8(M751_LINKNODE *node, M751_LINKNODE *head);
void fn_1_25ED8(M751_LINKNODE *node, M751_LINKNODE *head);
void fn_1_25F08(M751_LINKNODE *src, M751_LINKNODE *dst);
void fn_1_25F90(M751_LINKNODE *list, u8 (*comp)(M751_LINKNODE *, M751_LINKNODE *));
M751_LINKNODE *fn_1_26048(u8 (*comp)(M751_LINKNODE *, M751_LINKNODE *), M751_LINKNODE *list);
M751_LINKNODE *fn_1_266F0(M751_LINKNODE **list);
M751_LINKNODE *fn_1_26744(u8 (*comp)(M751_LINKNODE *, M751_LINKNODE *), M751_LINKNODE *a, M751_LINKNODE *b);
M751_MGCORE *fn_1_267F0(M751_MGCORE *core);
M751_MGCORE *fn_1_26874(M751_MGCORE *core, s16 del);
void fn_1_2697C(M751_MGCORE *core, s32 objMax, s32 prio);
void fn_1_26A00(M751_MGCORE *core);
void fn_1_26A68(void);
void fn_1_26A7C(OMOBJ *obj);
u8 fn_1_26B20(M751_MGCORE *core);
void fn_1_26B8C(OMOBJ *obj);
void fn_1_26C88(s32 player);
BOOL fn_1_26CFC(s32 player);
void fn_1_26D70(void);
void fn_1_26DD0(void);
u8 fn_1_26E30(void);
void fn_1_26EAC(void);
void fn_1_2708C(s32 mes);
void fn_1_2710C(void);
void fn_1_27138(void);
void fn_1_27164(void);
void fn_1_27188(void);
void fn_1_2718C(M751_THREAD *thread);
void fn_1_271EC(M751_THREAD *thread);
void *fn_1_2724C(void *obj, s16 del);
void fn_1_272A8(void);
void fn_1_27328(M751_MGCORE *core);
void fn_1_27688(M751_MODEL *model);
M751_MODEL *fn_1_27704(M751_MODEL *model, void *data);
M751_MODEL *fn_1_277A0(M751_MODEL *model, u32 dataNum);
void fn_1_277E4(M751_MODEL *model, u32 dataNum);
M751_MODEL *fn_1_27884(M751_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_27920(s32 type);
M751_MODEL *fn_1_2798C(M751_MODEL *model, s32 charNo, s32 type);
M751_MODEL *fn_1_27AA0(M751_MODEL *model, M751_MODEL *src);
M751_MODEL *fn_1_27B50(M751_MODEL *model, M751_MODEL *src);
void fn_1_27C04(M751_MODEL *model, s16 id);
void fn_1_27C4C(M751_MODEL *model, u32 attr);
void fn_1_27C84(M751_MODEL *model, u32 attr);
u32 fn_1_27CBC(M751_MODEL *model);
void fn_1_27CF0(M751_MODEL *model, M751_XFORMOBJ *obj);
void fn_1_27D6C(M751_MODEL *model, HuVecF *pos);
void fn_1_27DB4(M751_MODEL *model, HuVecF *pos);
void fn_1_27DFC(M751_MODEL *model, HuVecF *rot);
void fn_1_27E44(M751_MODEL *model, HuVecF *rot);
void fn_1_27E8C(M751_MODEL *model, float rotY);
float fn_1_27EDC(M751_MODEL *model);
void fn_1_27F18(M751_MODEL *model, HuVecF *scale);
void fn_1_27F60(M751_MODEL *model, float scale);
void fn_1_27FA8(M751_MODEL *model, float tpLvl);
void fn_1_27FE0(M751_MODEL *model, s16 layer);
void fn_1_28018(M751_MODEL *model, u16 camBit);
u8 fn_1_28050(M751_MODEL *model, u16 camBit);
s16 fn_1_2809C(M751_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
void fn_1_28104(M751_MODEL *model, u8 dynamic);
void fn_1_28148(M751_MODEL *model, HuVecF *amb);
void fn_1_2818C(M751_MODEL *model, void *hookData);
MtxPtr fn_1_281AC(M751_MODEL *model);
void fn_1_281CC(M751_MODEL *model, Mtx mtx);
void fn_1_28234(M751_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_28278(M751_MODEL *model, char *objName);
void fn_1_282C4(M751_MODEL *model, M751_VECTOR *out);
void fn_1_28370(M751_MODEL *model, M751_VECTOR *out, char *exclude);
M751_VECTOR *fn_1_28408(M751_VECTOR *vec, s16 del);
M751_VECTOR *fn_1_2849C(M751_VECTOR *vec, s16 del);
void fn_1_28528(M751_MODEL *model, M751_VECTOR *out, M751_VECTOR *exclude);
void fn_1_286A4(M751_MODEL *model);
void fn_1_286D4(M751_MODEL *model, char *objName);
void fn_1_28738(M751_MODEL *model, char *objName);
void fn_1_2879C(M751_MODEL *model);
void fn_1_287CC(M751_MODEL *model);
void fn_1_287FC(M751_MODEL *model, char *objName);
void fn_1_28834(M751_MODEL *model);
void fn_1_28864(M751_MODEL *model, char *objName);
void fn_1_288C8(M751_MODEL *model, char *objName);
void fn_1_28928(M751_MODEL *model, char *objName);
void fn_1_28988(M751_MODEL *model, char *objName);
void fn_1_28A1C(M751_MODEL *model, char *objName);
void fn_1_28AB0(M751_MODEL *model, char *objName, HuVecF *pos);
void fn_1_28B00(M751_MODEL *model, float time);
void fn_1_28B38(M751_MODEL *model, float time);
void fn_1_28B70(M751_MODEL *model, float time);
void fn_1_28BA8(M751_MODEL *model, float start, float end);
float fn_1_28C20(M751_MODEL *model);
float fn_1_28CA4(M751_MODEL *model);
float fn_1_28CD8(M751_MODEL *model);
float fn_1_28D0C(M751_MODEL *model);
float fn_1_28D40(M751_MODEL *model);
float fn_1_28D74(M751_MODEL *model);
void fn_1_28DA8(M751_MODEL *model, float speed, u8 perSecond);
void fn_1_28EB0(M751_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_28F50(M751_MODEL *model);
u8 fn_1_28FB8(M751_MODEL *model);
u8 fn_1_290E0(M751_MODEL *model);
void fn_1_29124(M751_MODEL *model);
void fn_1_29154(M751_MODEL *model);
void fn_1_29184(M751_MODEL *model, char *objName, u32 attr);
void fn_1_291C4(M751_MODEL *model, char *objName, s16 hookId);
void fn_1_29204(M751_MODEL *model);
void fn_1_29234(M751_MODEL *model, char *objName, s16 id);
void fn_1_29288(void);
void fn_1_2929C(void);
M751_MOTMODEL *fn_1_29340(M751_MOTMODEL *mm, u32 dataNum);
M751_VECTOR *fn_1_293AC(M751_VECTOR *vec, s16 del);
M751_VECTOR *fn_1_2940C(M751_VECTOR *vec, s16 del);
M751_MOTMODEL *fn_1_29464(M751_MOTMODEL *mm, M751_MODEL *src);
M751_MOTMODEL *fn_1_294D0(M751_MOTMODEL *mm, s16 del);
void fn_1_2955C(M751_MOTMODEL *mm, u32 dataNum);
void fn_1_295F8(M751_MOTMODEL *mm, u32 *list, s32 num);
void fn_1_296BC(M751_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_297B0(M751_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr);
void fn_1_298C4(M751_MOTMODEL *mm, u32 dataNum);
void fn_1_2993C(M751_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_29A0C(M751_MOTMODEL *mm, u32 dataNum, u16 attr);
u8 fn_1_29A48(M751_MOTMODEL *mm);
u8 fn_1_29A8C(M751_MOTENT *ent, u32 dataNum);
s16 fn_1_29AA0(M751_MOTMODEL *mm, u32 dataNum);
void fn_1_29C1C(M751_VECTOR *vec, M751_MOTENT *pos, u32 num, M751_MOTENT *value);
void *fn_1_2A254(M751_VECTOR *vec, s16 del);
void fn_1_2A2E0(M751_VECTOR *vec);
void fn_1_2A33C(M751_MT *mt, u32 seed);
void fn_1_2A3B0(M751_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_2A574(M751_MT *mt);
s32 fn_1_2A700(M751_MT *mt);
float fn_1_2A898(M751_MT *mt);
float fn_1_2AA5C(M751_MT *mt);
float fn_1_2AC20(M751_MT *mt);
double fn_1_2ADF4(M751_MT *mt);
float fn_1_2B16C(M751_MT *mt);
M751_PLAYER *fn_1_2B33C(M751_PLAYER *player, s32 playerNo, s32 type);
M751_PLAYER *fn_1_2B3A4(M751_PLAYER *player, s16 del);
void fn_1_2B3FC(M751_PLAYER *player, s32 playerNo);
s32 fn_1_2B404(M751_PLAYER *player);
s16 fn_1_2B46C(M751_PLAYER *player);
s16 fn_1_2B488(M751_PLAYER *player);
u8 fn_1_2B4A4(M751_PLAYER *player);
s16 fn_1_2B4D0(M751_PLAYER *player);
void fn_1_2B4EC(M751_PLAYER *player, s32 kind, s16 time);
BOOL fn_1_2B5BC(void);
u16 fn_1_2B894(M751_PLAYER *player);
u16 fn_1_2B944(M751_PLAYER *player);
u16 fn_1_2B9F4(M751_PLAYER *player);
float fn_1_2BAA4(M751_PLAYER *player);
float fn_1_2BB6C(M751_PLAYER *player);
float fn_1_2BC34(M751_PLAYER *player);
float fn_1_2BCFC(M751_PLAYER *player);
float fn_1_2BDC4(M751_PLAYER *player);
float fn_1_2BE8C(M751_PLAYER *player);
u8 fn_1_2BF54(M751_PLAYER *player);
u8 fn_1_2C000(M751_PLAYER *player);
u8 fn_1_2C0AC(M751_PLAYER *player);
u16 fn_1_2C158(M751_PLAYER *player);
u16 fn_1_2C204(M751_PLAYER *player);
float fn_1_2C2B0(M751_PLAYER *player);
void fn_1_2C300(u8 on);
void fn_1_2C394(M751_VECTOR *vec, u32 num, u16 *value);
void fn_1_2C840(u32 seed);
s32 fn_1_2C870(void);
s32 fn_1_2C898(s32 max);
float fn_1_2C8F4(void);
float fn_1_2C91C(float max);
float fn_1_2C954(float min, float max);
void fn_1_2C9A4(void);
/* game.c: erase one entry from a string vector, returning the next */
char **fn_1_292B0(M751_VECTOR *vec, char **pos);

void fn_1_2D4B8(void);
s32 fn_1_2D4BC(void);
M751_THREAD *fn_1_2D4E0(M751_THREAD *th, u32 stackSize);
M751_THREAD *fn_1_2D55C(M751_THREAD *th, s16 del);
u8 fn_1_2D5C0(M751_THREAD *th);
s32 fn_1_2D608(M751_THREAD *th, s32 value);
s32 fn_1_2D68C(M751_THREAD *th, s32 value);
void *fn_1_2D6EC(void *arg);
M751_OSTHREAD *fn_1_2D748(M751_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M751_OSTHREAD *fn_1_2D7D0(M751_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_2D84C(M751_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M751_OSTHREAD *fn_1_2D910(M751_OSTHREAD *th, s16 del);
u32 fn_1_2DA28(M751_OSTHREAD *th);
BOOL fn_1_2DAC8(u32 *stack, s32 mode);
void fn_1_2DB3C(u32 *stack, u32 words);
M751_TIMER *fn_1_2DB88(M751_TIMER *timer, s32 type);
M751_TIMER *fn_1_2DC20(M751_TIMER *timer, s16 del);
void fn_1_2DC74(M751_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime);
s32 fn_1_2DCBC(M751_TIMER *timer);
void fn_1_2DCEC(M751_TIMER *timer, float x, float y);
void fn_1_2DD2C(M751_TIMER *timer, s32 x, s32 y);
void fn_1_2DDDC(M751_TIMER *timer, float *x, float *y);
void fn_1_2DE1C(M751_TIMER *timer, s32 offType);
void fn_1_2DEA0(M751_TIMER *timer);
void fn_1_2DED0(M751_TIMER *timer);
void fn_1_2DEFC(M751_TIMER *timer);
void fn_1_2DF2C(M751_TIMER *timer);
u8 fn_1_2DF68(M751_TIMER *timer);
void fn_1_2DFA8(M751_TIMER *timer, s32 recordTime);
void fn_1_2DFF4(M751_TIMER *timer, u8 r, u8 g, u8 b);
#endif
