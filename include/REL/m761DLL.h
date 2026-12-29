#ifndef M761DLL_H
#define M761DLL_H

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
typedef struct M761_WRAPANGLE_s {
    float min; /* 0x00 */
    float max; /* 0x04 */
    float range; /* 0x08 */
    float value; /* 0x0C */
} M761_WRAPANGLE;

typedef struct M761_COMPAD_s {
    u16 camBit; /* 0x00 */
    M761_WRAPANGLE dir; /* 0x04 */
    float stickX; /* 0x14 */
    float stickY; /* 0x18 */
    u32 btnDown; /* 0x1C */
    u32 btn; /* 0x20 */
} M761_COMPAD;

typedef struct M761_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M761_PANINFO;

typedef struct M761_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M761_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M761_FILE_s {
    u8 data[0x50];
} M761_FILE;
extern M761_FILE __files[];
#define M761_STDERR (&__files[2])
int fprintf(M761_FILE *file, const char *fmt, ...);
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, s32 wrapS, s32 wrapT, s32 filter);

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M761_TREENODE_s {
    struct M761_TREENODE_s *left; /* 0x00 */
    struct M761_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M761_TREENODE;

typedef struct M761_TREE_s {
    u32 size; /* 0x00 */
    M761_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M761_TREENODE *leftmost; /* 0x0C */
} M761_TREE;

typedef struct M761_TREEPAIR_s {
    u32 key;
    void *value;
} M761_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M761_MEMBLOCK_s {
    struct M761_MEMBLOCK_s *next; /* 0x00 */
    struct M761_MEMBLOCK_s *prev; /* 0x04 */
    struct M761_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x10];
} M761_MEMBLOCK;

typedef struct M761_MEMMAN_s {
    M761_MEMBLOCK *freeList; /* 0x00 */
    M761_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M761_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M761_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M761_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M761_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M761_VECTOR;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M761_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M761_FITVIEW;

typedef struct M761_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M761_FITTARGET;

typedef struct M761_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M761_VECTOR pts; /* 0x34: HuVecF */
    M761_VECTOR rad; /* 0x40: float */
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
} M761_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M761_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M761_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M761_SET_s {
    u32 size; /* 0x00 */
    M761_TREENODE *root; /* 0x04: the header node's left */
    M761_TREENODE *leftmost; /* 0x08 */
} M761_SET;

typedef struct M761_CHNODE_s {
    struct M761_CHNODE_s *left; /* 0x00 */
    struct M761_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    s32 ch; /* 0x0C */
    M761_SET set; /* 0x10 */
} M761_CHNODE;

typedef struct M761_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M761_EVMSG;

typedef struct M761_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M761_EVENT;

typedef struct M761_EVQUEUE_s {
    M761_VECTOR events; /* 0x00: M761_EVENT */
    u8 comp; /* 0x0C */
} M761_EVQUEUE;

typedef struct M761_BROADCASTER_s {
    M761_TREE channels; /* 0x00 */
    M761_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M761_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M761_EVRECV_s {
    void **vtbl;
} M761_EVRECV;

/* An event dispatcher (not in m702): handlers registered by the event's first parameter. */
typedef struct M761_EVHANDLER_s {
    void **vtbl; /* vtbl[2] dtor, vtbl[3] OnEvent(self, msg) */
} M761_EVHANDLER;

typedef struct M761_EVDISPATCH_s {
    M761_EVRECV base; /* 0x00 */
    M761_TREE *handlers; /* 0x04 */
} M761_EVDISPATCH;

typedef struct M761_EVFUNC_s {
    u8 (*func)(M761_EVRECV *recv, M761_EVMSG *msg);
    M761_EVMSG *msg;
} M761_EVFUNC;

typedef struct M761_INSRESULT_s {
    void *node;
    u8 inserted;
} M761_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M761_CHPAIR_s {
    s32 ch;
    M761_SET set;
} M761_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M761_DEBUGCAM_s {
    M761_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M761_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M761_LINKNODE_s {
    struct M761_LINKNODE_s *prev; /* 0x00 */
    struct M761_LINKNODE_s *next; /* 0x04 */
} M761_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M761_LISTENER_s {
    M761_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M761_LISTENER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M761_GOBJMAN_s {
    M761_TREE lists; /* 0x00: map<s32, M761_LINKNODE *> */
    M761_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M761_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M761_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (the main object). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M761_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M761_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M761_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M761_MT;

/* sphere.cpp (math.c): a sphere. */
typedef struct M761_SPHERE_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M761_SPHERE;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M761_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} OSSemaphore;
void OSInitSemaphore(OSSemaphore *sem, s32 count);
s32 OSWaitSemaphore(OSSemaphore *sem);
s32 OSSignalSemaphore(OSSemaphore *sem);

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M761_OSTHREAD_s {
    OSThread thread; /* 0x000: 0x310 in this SDK's header, 0x318 in the game's */
    u32 threadPad[2]; /* 0x310 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M761_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M761_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M761_OSTHREAD os; /* 0x008 */
    OSSemaphore sem; /* 0x328 */
    s32 value; /* 0x334 */
} M761_THREAD;

/* timer.cpp: a minigame timer. */
typedef struct M761_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M761_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M761_MODEL_s {
    s16 id; /* 0x00 */
} M761_MODEL;

/* A motion loaded for a model, by data number. */
typedef struct M761_MOTENT_s {
    u32 dataNum; /* 0x00 */
    s16 motId; /* 0x04 */
} M761_MOTENT;

/* A model with the joint motions loaded for it (vector of M761_MOTENT at 0x4). */
typedef struct M761_MOTMODEL_s {
    M761_MODEL model; /* 0x00 */
    M761_VECTOR mots; /* 0x04 */
} M761_MOTMODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M761_HOOKOBJ_s {
    M761_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M761_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's a helper applies it to a model). */
typedef struct M761_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M761_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M761_CAMMOTION_s {
    M761_MODEL model; /* 0x00 */
    M761_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M761_CAMMOTION;

typedef struct M761_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M761_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M761_CHARMODEL_s {
    M761_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M761_VECTOR motions; /* 0x08: M761_CHARMOT */
} M761_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M761_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M761_CHARMODEL chr; /* 0x04 */
} M761_PLAYER;

typedef struct M761_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M761_CHARMOTFUNC;

/* __register_global_object chain entry. */
typedef struct M761_DTORLINK_s {
    struct M761_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M761_DTORLINK;

/* scorebox.cpp (not in m702): a score box sprite group that stays inside its bounds. */
typedef struct M761_SCOREBOX_s {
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
} M761_SCOREBOX;
/* ---- The game (game.c) ---- */

double fn_1_831C(double sec);
s32 fn_1_8330(s32 sec);
void fn_1_6E14(M761_VECTOR *vec, u32 *pos, s32 num, u32 *value);
void fn_1_2B728(M761_VECTOR *vec, s16 *pos, s32 num, s16 *value);

HU3D_CAMERA *fn_1_14E94(u16 mask);
M761_PANINFO *fn_1_14EF8(u16 mask);
float fn_1_14F5C(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M761_PANINFO *info);
s32 fn_1_150B0(float dist);
s16 fn_1_151A4(HuVecF *screen, M761_PANINFO *info);
s32 fn_1_15294(s32 seNo);
void fn_1_152BC(s32 seNo);
void fn_1_152E4(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_15310(void);
void fn_1_15314(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_15374(s32 layout);
s32 fn_1_1579C(u16 camMask, HuVecF *pos);
s16 fn_1_15920(u16 mask, HuVecF *pos);
void fn_1_15BB8(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_15F98(u16 mask, s32 seId, HuVecF *pos);
void fn_1_16258(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_16520(u16 mask, s32 seId, HuVecF *pos);
void fn_1_16918(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_16D18(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_16FE8(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_172A8(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_17448(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_175E0(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_17A2C(s32 seNo, s16 pitch);
M761_TREE *fn_1_17A64(void);
M761_TREE *fn_1_17AE4(M761_TREE *tree, s16 del);
void fn_1_17B68(void);
ANIMDATA *fn_1_17C04(u32 dataNum);
M761_TREE *fn_1_17CC4(void);
void fn_1_17D44(void);
void fn_1_17DE0(u32 *dataNum, s32 num);
ANIMDATA *fn_1_17ED0(u32 dataNum);
void fn_1_17FAC(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M761_TREE *fn_1_180F4(M761_TREE *tree, s16 del);
M761_TREEPAIR *fn_1_18170(M761_TREE *tree, u32 *key);
void fn_1_18298(M761_TREENODE **result, M761_TREE *tree, u32 *key);
void fn_1_183A4(M761_TREE *tree, M761_TREENODE *node);
void *fn_1_18804(M761_TREE *tree);
void *fn_1_1880C(M761_TREE *tree);
M761_TREE *fn_1_18810(M761_TREE *tree, u8 *comp, u8 *alloc);
M761_TREENODE *fn_1_18850(M761_TREE *tree, M761_TREENODE *parent, u8 left, u8 leftmost, M761_TREEPAIR *pair);
void fn_1_189B8(M761_TREENODE *x, M761_TREENODE *root);
void fn_1_18DF8(M761_TREENODE *x, M761_TREENODE **root);
void fn_1_18EC0(M761_TREENODE *x, M761_TREENODE **root);
M761_TREE *fn_1_18F88(M761_TREE *tree, s16 del);
void fn_1_18FE4(void *alloc);
void fn_1_18FE8(M761_TREE *tree);
void fn_1_18FEC(void *alloc, M761_TREENODE *node, s32 num);
void fn_1_19014(void *alloc, void *pair);
void *fn_1_19018(s32 size);
void fn_1_1909C(void);
asm s32 fn_1_19168(register void *ptmf);
asm s32 fn_1_19198(register void *a, register void *b);
asm void fn_1_191D4(void);
asm void fn_1_19208(void);
asm void fn_1_1923C(void);
asm void fn_1_19264(void);
asm void *fn_1_1928C(register s32 offset, register void *src, register void *dst);
void *fn_1_192B0(u32 size);
void *fn_1_19330(u32 size);
void fn_1_193B0(void *ptr);
void fn_1_19414(void *ptr);
void *fn_1_19478(M761_MEMMAN *man, M761_MEMBLOCK *block, s32 size);
M761_MEMMAN *fn_1_1950C(void *buf, s32 size);
void fn_1_1955C(M761_MEMMAN *man, void *ptr);
void fn_1_19640(M761_MEMMAN *man, M761_MEMBLOCK *block);
void fn_1_19684(M761_MEMMAN *man, void *start, s32 size);
void *fn_1_196FC(M761_MEMMAN *man, u32 size);
M761_MEMBLOCK *fn_1_19764(M761_MEMMAN *man, u32 size);
void fn_1_197BC(M761_CAMERA *cam, float pitch, float yaw);
void fn_1_19880(M761_CAMERA *cam, float pitch);
void fn_1_19AD8(M761_CAMERA *cam, float roll);
void fn_1_19B44(M761_CAMERA *cam);
void fn_1_19BA0(M761_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_19C48(M761_CAMERA *cam, Mtx out);
void fn_1_19C9C(M761_CAMERA *cam, HuVecF *ofs);
void fn_1_19D04(M761_CAMERA *cam, HuVecF *ofs);
void fn_1_19D58(M761_CAMERA *cam);
void fn_1_19DEC(M761_CAMERA *cam, HuVecF *pos);
void fn_1_19E58(M761_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_19F10(M761_CAMERA *cam, u16 bit);
void fn_1_19F50(M761_CAMERA *cam, u16 bit);
void fn_1_19F90(M761_CAMERA *cam);
float fn_1_19FC8(M761_CAMERA *cam, M761_FITVIEW *view, M761_VECTOR *targets);
M761_CAMFIT *fn_1_1A094(M761_CAMFIT *fit, s16 del);
float fn_1_1A160(M761_CAMERA *cam, M761_FITVIEW *view, M761_FITTARGET *target);
M761_VECTOR *fn_1_1A29C(M761_VECTOR *vec, s16 del);
M761_VECTOR *fn_1_1A330(M761_VECTOR *vec, s16 del);
void fn_1_1A3BC(M761_CAMFIT *fit, M761_CAMERA *cam, M761_FITVIEW *view, M761_VECTOR *targets);
s32 fn_1_1A44C(M761_CAMFIT *fit, M761_CAMERA *cam, M761_VECTOR *targets);
void fn_1_1A614(M761_CAMFIT *fit, M761_FITVIEW *view);
void fn_1_1A7B4(M761_CAMFIT *fit);
void fn_1_1AA8C(M761_CAMFIT *fit);
void fn_1_1AB60(M761_CAMFIT *fit, M761_FITVIEW *view);
void fn_1_1AE70(M761_CAMFIT *fit, M761_CAMERA *cam);
void fn_1_1AF38(M761_FITVIEW *view);
void fn_1_1AFCC(M761_FITVIEW *view, u16 bit);
void fn_1_1B044(M761_FITVIEW *view, u16 bit);
void fn_1_1B09C(M761_VECTOR *vec, s32 num, void *value);
void fn_1_1B194(M761_VECTOR *vec, u32 num);
void fn_1_71CC(M761_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void fn_1_1B2C8(M761_VECTOR *vec, u32 num);
void fn_1_7808(M761_VECTOR *vec);
M761_VECTOR *fn_1_777C(M761_VECTOR *vec, s16 del);
M761_CAMMOTION *fn_1_1B4EC(M761_CAMMOTION *cam, u32 dataNum, u16 camBit);
M761_CAMMOTION *fn_1_1B584(M761_CAMMOTION *cam, s16 del);
void fn_1_1B614(M761_CAMMOTION *cam, u16 camBit);
void fn_1_1B6A0(M761_CAMMOTION *cam, u16 camBit);
void fn_1_1B6FC(M761_CAMMOTION *cam);
u8 fn_1_1B750(M761_CAMMOTION *cam);
float fn_1_1B784(M761_CAMMOTION *cam);
void fn_1_1B7FC(M761_CAMMOTION *cam);
void fn_1_1B85C(M761_LISTENER *listener);
M761_CAMMOTION *fn_1_1B864(M761_LISTENER *listener, s16 del);
M761_MODEL *fn_1_1B86C(M761_MODEL *model, s16 del);
M761_CHARMODEL *fn_1_1B8C4(M761_CHARMODEL *chr, s32 charNo, s32 type);
M761_VECTOR *fn_1_1B950(M761_VECTOR *vec, s16 del);
M761_VECTOR *fn_1_1B9B0(M761_VECTOR *vec, s16 del);
M761_CHARMODEL *fn_1_1BA08(M761_CHARMODEL *chr);
M761_CHARMODEL *fn_1_1BA60(M761_CHARMODEL *chr, s16 del);
void fn_1_1BB74(M761_CHARMODEL *chr, s16 id, s32 charNo);
void fn_1_1BBB8(M761_CHARMODEL *chr, u32 dataNum);
void fn_1_1BC48(M761_CHARMODEL *chr, u32 *dataNum, s32 num);
void fn_1_1BD00(M761_CHARMODEL *chr, u32 dataNum, u32 attr);
void fn_1_1BDD0(M761_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr);
void fn_1_1BEC0(M761_CHARMODEL *chr, u32 dataNum, u16 attr);
void fn_1_1BEFC(M761_CHARMODEL *chr, float time);
float fn_1_1BF38(M761_CHARMODEL *chr);
float fn_1_1BFA4(M761_CHARMODEL *chr);
u8 fn_1_1BFD8(M761_CHARMODEL *chr);
u32 fn_1_1C01C(M761_CHARMODEL *chr);
void fn_1_1C058(M761_CHARMODEL *chr, u32 dataNum);
void fn_1_1C0AC(M761_CHARMODEL *chr);
void fn_1_1C0F4(M761_CHARMODEL *chr);
u8 fn_1_1C13C(M761_CHARMOT *entry, u32 dataNum);
s16 fn_1_1C150(M761_CHARMODEL *chr, u32 dataNum);
void fn_1_1C2E4(M761_CHARMOT *begin, M761_CHARMOT *end, M761_CHARMOTFUNC *func);
void fn_1_1C35C(M761_VECTOR *vec, M761_CHARMOT *pos, s32 num, M761_CHARMOT *value);
void *fn_1_1C994(M761_VECTOR *vec, s16 del);
void fn_1_1CA20(M761_VECTOR *vec);
M761_BROADCASTER *fn_1_1CA7C(M761_BROADCASTER *bc);
M761_EVQUEUE *fn_1_1CB34(M761_EVQUEUE *queue, s16 del);
M761_EVQUEUE *fn_1_1CB9C(M761_EVQUEUE *queue, s16 del);
M761_VECTOR *fn_1_1CBFC(M761_VECTOR *vec, s16 del);
M761_TREE *fn_1_1CC54(M761_TREE *map, s16 del);
M761_BROADCASTER *fn_1_1CCD8(M761_BROADCASTER *bc, s16 del);
void fn_1_1CDA4(M761_TREE *map, s32 ch, void *value);
M761_CHPAIR *fn_1_1CF50(M761_CHPAIR *pair, s16 del);
M761_CHPAIR *fn_1_1CFE4(M761_CHPAIR *pair, s16 del);
void fn_1_1D078(M761_TREE *map, void *value);
void *fn_1_1D108(void *owner);
void *fn_1_1D1DC(void *owner, s16 del);
void fn_1_1D2E0(void);
void fn_1_1D3B0(M761_BROADCASTER *bc, M761_EVMSG *msg);
u8 fn_1_1D578(M761_EVRECV *recv, M761_EVMSG *msg);
void fn_1_1D5B8(M761_EVMSG *msg, float delay);
M761_EVRECV *fn_1_1D834(M761_EVRECV *recv);
M761_EVRECV *fn_1_1D850(M761_EVRECV *recv, s16 del);
void fn_1_1D93C(M761_EVRECV *recv, s32 ch);
void fn_1_1D990(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_1DC54(s32 ch, s32 p1, float delay);
M761_TREE *fn_1_1DF0C(M761_TREE *map, s16 del);
M761_SET *fn_1_1DF88(M761_SET *set, s16 del);
u8 fn_1_1E004(M761_SET *set, void **value);
void fn_1_1E0A0(M761_CHNODE **result, M761_TREE *map, s32 *ch);
void fn_1_1E1AC(M761_TREENODE **it);
void fn_1_1E264(M761_TREE *map, M761_CHNODE *node);
void *fn_1_1EA2C(void *tree);
void *fn_1_1EA34(void *tree);
void *fn_1_1EA38(void *tree);
void *fn_1_1EA40(void *tree);
void fn_1_1EA44(M761_INSRESULT *result, M761_TREE *map, void *pair);
void *fn_1_1EB98(M761_TREE *map, u8 *comp, u8 *alloc);
void fn_1_1EBD8(M761_SET *set, M761_TREENODE *node);
void fn_1_1F038(M761_INSRESULT *result, M761_SET *set, void **value);
M761_SET *fn_1_1F174(M761_SET *dst, M761_SET *src);
void *fn_1_1F278(M761_SET *set, u8 *comp, u8 *alloc);
void fn_1_1F2B8(M761_TREENODE **result, M761_SET *set, void **value);
M761_CHNODE *fn_1_1F3A0(M761_TREE *map, M761_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M761_TREENODE *fn_1_1F4E0(M761_SET *set, M761_TREENODE *parent, u8 left, u8 leftmost, void **value);
M761_TREENODE *fn_1_1F62C(M761_SET *set, M761_TREENODE *src);
void fn_1_1FD1C(u32 *parentColor, u8 red);
void fn_1_1FD48(M761_TREENODE *node, u8 red);
u8 fn_1_1FD74(M761_TREENODE *node);
void fn_1_1FDA4(u32 *parentColor, M761_TREENODE *parent);
void fn_1_1FDB8(M761_SET *set, M761_TREENODE **it);
void fn_1_1FEF4(M761_TREENODE *z, M761_TREENODE *root);
void *fn_1_20CD4(void *pair, s32 ch, M761_SET *set);
M761_SET *fn_1_20D2C(M761_SET *set, s16 del);
void *fn_1_20DB0(void *owner, s16 del);
float fn_1_20E0C(float frames);
void fn_1_20E24(void *alloc);
void fn_1_20E28(void *alloc);
void fn_1_20E2C(void *alloc);
void fn_1_20E30(void *alloc);
void fn_1_20E34(void *alloc);
void fn_1_20E38(void *alloc, void *ptr);
void fn_1_20E60(void *alloc);
void fn_1_20E64(void *alloc, void *ptr);
void fn_1_20E8C(void *alloc, void *pair);
void fn_1_20EB8(void *alloc, M761_CHPAIR *dst, M761_CHPAIR *src);
void *fn_1_20F0C(M761_CHPAIR *dst, M761_CHPAIR *src);
M761_SET *fn_1_20F58(M761_SET *dst, M761_SET *src);
void fn_1_20F94(void *alloc, u32 *ptr, u32 *value);
void *fn_1_20FC8(void *alloc, u32 num);
void *fn_1_2102C(M761_VECTOR *vec, s16 del);
void fn_1_210B8(M761_VECTOR *vec);
void fn_1_21114(M761_VECTOR *vec, M761_EVENT *first, M761_EVENT *last, u8 *alloc);
void fn_1_21294(M761_VECTOR *vec, M761_EVENT *pos, s32 num, M761_EVENT *value);
void fn_1_21998(M761_EVQUEUE *queue);
void fn_1_21A1C(M761_EVQUEUE *queue, M761_EVENT *event);
M761_EVQUEUE *fn_1_21AB0(M761_EVQUEUE *queue, u8 *comp, M761_VECTOR *src);
void fn_1_21B94(M761_EVENT *first, M761_EVENT *last, u8 *comp);
void fn_1_21CBC(M761_EVENT *first, M761_EVENT *last, u8 *comp);
void fn_1_21DE0(M761_EVENT *first, M761_EVENT *last, u8 *comp);
void fn_1_21F68(M761_EVENT *first, s32 len, s32 hole, M761_EVENT *value, u8 *comp);
void *fn_1_22054(void *a, void *b);
void fn_1_2205C(char *msg);
M761_EVDISPATCH *fn_1_22098(M761_EVDISPATCH *disp, s32 ch);
M761_EVDISPATCH *fn_1_2212C(M761_EVDISPATCH *disp, s16 del);
void fn_1_2226C(M761_EVDISPATCH *disp, M761_EVHANDLER *handler, s32 key);
void fn_1_222D4(M761_EVDISPATCH *disp, M761_EVMSG *msg);
M761_TREE **fn_1_2237C(M761_TREE **owner, s16 del);
M761_TREE *fn_1_2241C(M761_TREE *tree, s16 del);
void fn_1_224A0(void *alloc, M761_TREENODE *node);
void fn_1_224C8(void *alloc, M761_TREEPAIR *pair);
M761_TREE *fn_1_224CC(M761_TREE *tree, s16 del);
M761_TREENODE **fn_1_22548(M761_TREENODE **result, M761_TREE *tree, s32 *key);
M761_TREENODE **fn_1_225E0(M761_TREENODE **result, M761_TREE *tree, s32 *key);
void fn_1_22678(M761_TREE *tree, M761_TREENODE *node);
void *fn_1_22AD8(M761_TREE *tree);
void *fn_1_22AE0(M761_TREE *tree);
M761_TREENODE **fn_1_22AE4(M761_TREENODE **result, M761_TREE *tree, M761_TREEPAIR *pair);
M761_TREE *fn_1_22BB8(M761_TREE *tree, u8 *comp, u8 *alloc);
M761_TREENODE *fn_1_22BF8(M761_TREE *tree, M761_TREENODE *parent, u8 left, u8 leftmost, M761_TREEPAIR *pair);
void fn_1_22D60(void *alloc);
void fn_1_22D64(void *alloc);
M761_LISTENER *fn_1_22D68(M761_LISTENER *obj, s32 eventId);
M761_LISTENER *fn_1_22DEC(M761_LISTENER *obj, s16 del);
M761_LISTENER *fn_1_22E44(M761_LISTENER *obj, s16 del);
M761_GOBJMAN *fn_1_22EB0(M761_GOBJMAN *man);
M761_TREE *fn_1_22F3C(M761_TREE *map, s16 del);
M761_GOBJMAN *fn_1_22FC0(M761_GOBJMAN *man, s16 del);
void fn_1_231EC(M761_GOBJMAN *man, M761_LISTENER *obj);
void fn_1_232D4(M761_LINKNODE *node);
void fn_1_23308(M761_GOBJMAN *man, M761_TREEPAIR *pair);
void fn_1_23474(void);
void fn_1_23624(s32 id, void (*func)(void));
void fn_1_2372C(s32 id, void (*func)(void));
M761_LINKNODE *fn_1_23834(s32 id);
s32 fn_1_238C0(s32 id);
void fn_1_239B4(s32 id, M761_VECTOR *out);
M761_TREE *fn_1_23AE4(M761_TREE *map, s16 del);
M761_TREE *fn_1_23B60(M761_TREE *map, s16 del);
M761_TREE *fn_1_23BE4(M761_TREE *map, s16 del);
void fn_1_23C60(M761_TREENODE **result, M761_TREE *map, s32 *key);
M761_TREEPAIR *fn_1_23D6C(M761_TREE *map, s32 *key);
u8 fn_1_23E94(M761_TREE *map, s32 *key);
void fn_1_23FD8(M761_TREENODE **result, M761_TREE *map, s32 *key);
void fn_1_240E4(M761_TREE *map, M761_TREENODE *node);
void *fn_1_24544(void *tree);
void *fn_1_2454C(void *tree);
void fn_1_24550(M761_INSRESULT *result, M761_TREE *map, M761_TREEPAIR *pair);
void fn_1_246A4(M761_TREE *map, u8 *comp, u8 *alloc);
void fn_1_246E4(M761_TREE *map, M761_TREENODE *node);
void *fn_1_24B44(void *tree);
void *fn_1_24B4C(void *tree);
void fn_1_24B50(M761_INSRESULT *result, M761_TREE *map, M761_TREEPAIR *pair);
void fn_1_24CA4(M761_TREE *map, u8 *comp, u8 *alloc);
M761_TREENODE *fn_1_24CE4(M761_TREE *map, M761_TREENODE *parent, u8 left, u8 leftmost, M761_TREEPAIR *pair);
M761_TREENODE *fn_1_24E4C(M761_TREE *map, M761_TREENODE *parent, u8 left, u8 leftmost, M761_TREEPAIR *pair);
void fn_1_24FB4(M761_TREE *map, M761_TREENODE **it);
void *fn_1_250F0(void *obj, s16 del);
void fn_1_2514C(M761_LINKNODE *list, void (*func)(M761_LINKNODE *));
M761_LINKNODE *fn_1_2523C(M761_LINKNODE *node, s16 del);
void fn_1_25294(void *alloc);
void fn_1_25298(void *alloc);
void fn_1_2529C(void *alloc);
void fn_1_252A0(void *alloc);
void fn_1_252A4(void *alloc, void *ptr);
void fn_1_252CC(void *alloc);
void fn_1_252D0(void *alloc, void *ptr);
void fn_1_252F8(void *alloc);
M761_HOOKOBJ *fn_1_252FC(M761_HOOKOBJ *obj);
M761_HOOKOBJ *fn_1_25350(M761_HOOKOBJ *obj, s16 del);
void fn_1_253C4(HU3D_MODEL *model, Mtx *mtx);
void fn_1_25408(M761_LINKNODE *node);
M761_LINKNODE *fn_1_25414(M761_LINKNODE *node, s16 del);
void fn_1_25478(M761_LINKNODE *node);
void fn_1_2549C(M761_LINKNODE *node, M761_LINKNODE *head);
void fn_1_254CC(M761_LINKNODE *node, M761_LINKNODE *head);
void fn_1_254FC(M761_LINKNODE *src, M761_LINKNODE *dst);
void fn_1_25584(M761_LINKNODE *list, u8 (*comp)(M761_LINKNODE *, M761_LINKNODE *));
M761_LINKNODE *fn_1_2563C(u8 (*comp)(M761_LINKNODE *, M761_LINKNODE *), M761_LINKNODE *list);
M761_LINKNODE *fn_1_25CE4(M761_LINKNODE **list);
M761_LINKNODE *fn_1_25D38(u8 (*comp)(M761_LINKNODE *, M761_LINKNODE *), M761_LINKNODE *a, M761_LINKNODE *b);
M761_MGCORE *fn_1_25DE4(M761_MGCORE *core);
M761_MGCORE *fn_1_25E68(M761_MGCORE *core, s16 del);
void fn_1_25F70(M761_MGCORE *core, s32 objMax, s32 prio);
void fn_1_25FF4(M761_MGCORE *core);
void fn_1_2605C(void);
void fn_1_26070(OMOBJ *obj);
u8 fn_1_26114(M761_MGCORE *core);
void fn_1_26180(OMOBJ *obj);
void fn_1_2627C(s32 player);
BOOL fn_1_262F0(s32 player);
void fn_1_26364(void);
void fn_1_263C4(void);
u8 fn_1_26424(void);
void fn_1_264A0(void);
void fn_1_26680(s32 mes);
void fn_1_26700(void);
void fn_1_2672C(void);
void fn_1_26758(void);
void fn_1_2677C(void);
void fn_1_26780(M761_THREAD *thread);
void fn_1_267E0(M761_THREAD *thread);
void *fn_1_26840(void *obj, s16 del);
void fn_1_2689C(void);
void fn_1_2691C(M761_MGCORE *core);
void fn_1_26920(M761_MODEL *model);
M761_MODEL *fn_1_2699C(M761_MODEL *model, void *data);
M761_MODEL *fn_1_26A38(M761_MODEL *model, u32 dataNum);
void fn_1_26A7C(M761_MODEL *model, u32 dataNum);
M761_MODEL *fn_1_26B1C(M761_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_26BB8(s32 type);
M761_MODEL *fn_1_26C24(M761_MODEL *model, s32 charNo, s32 type);
M761_MODEL *fn_1_26D38(M761_MODEL *model, M761_MODEL *src);
M761_MODEL *fn_1_26DE8(M761_MODEL *model, M761_MODEL *src);
void fn_1_26E9C(M761_MODEL *model, s16 id);
void fn_1_26EE4(M761_MODEL *model, u32 attr);
void fn_1_26F1C(M761_MODEL *model, u32 attr);
u32 fn_1_26F54(M761_MODEL *model);
void fn_1_26F88(M761_MODEL *model, M761_XFORMOBJ *obj);
void fn_1_27004(M761_MODEL *model, HuVecF *pos);
void fn_1_2704C(M761_MODEL *model, HuVecF *pos);
void fn_1_27094(M761_MODEL *model, HuVecF *rot);
void fn_1_270DC(M761_MODEL *model, HuVecF *rot);
void fn_1_27124(M761_MODEL *model, float rotY);
float fn_1_27174(M761_MODEL *model);
void fn_1_271B0(M761_MODEL *model, HuVecF *scale);
void fn_1_271F8(M761_MODEL *model, float scale);
void fn_1_27240(M761_MODEL *model, float tpLvl);
void fn_1_27278(M761_MODEL *model, s16 layer);
void fn_1_272B0(M761_MODEL *model, u16 camBit);
u8 fn_1_272E8(M761_MODEL *model, u16 camBit);
s16 fn_1_27334(M761_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
void fn_1_2739C(M761_MODEL *model, u8 dynamic);
void fn_1_273E0(M761_MODEL *model, HuVecF *amb);
void fn_1_27424(M761_MODEL *model, void *hookData);
MtxPtr fn_1_27444(M761_MODEL *model);
void fn_1_27464(M761_MODEL *model, Mtx mtx);
void fn_1_274CC(M761_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_27510(M761_MODEL *model, char *objName);
void fn_1_2755C(M761_MODEL *model, M761_VECTOR *out);
void fn_1_27608(M761_MODEL *model, M761_VECTOR *out, char *exclude);
M761_VECTOR *fn_1_276A0(M761_VECTOR *vec, s16 del);
M761_VECTOR *fn_1_27734(M761_VECTOR *vec, s16 del);
void fn_1_277C0(M761_MODEL *model, M761_VECTOR *out, M761_VECTOR *exclude);
void fn_1_2793C(M761_MODEL *model);
void fn_1_2796C(M761_MODEL *model, char *objName);
void fn_1_279D0(M761_MODEL *model, char *objName);
void fn_1_27A34(M761_MODEL *model);
void fn_1_27A64(M761_MODEL *model);
void fn_1_27A94(M761_MODEL *model, char *objName);
void fn_1_27ACC(M761_MODEL *model);
void fn_1_27AFC(M761_MODEL *model, char *objName);
void fn_1_27B60(M761_MODEL *model, char *objName);
void fn_1_27BC0(M761_MODEL *model, char *objName);
void fn_1_27C20(M761_MODEL *model, char *objName);
void fn_1_27CB4(M761_MODEL *model, char *objName);
void fn_1_27D48(M761_MODEL *model, char *objName, HuVecF *pos);
void fn_1_27D98(M761_MODEL *model, float time);
void fn_1_27DD0(M761_MODEL *model, float time);
void fn_1_27E08(M761_MODEL *model, float time);
void fn_1_27E40(M761_MODEL *model, float start, float end);
float fn_1_27EB8(M761_MODEL *model);
float fn_1_27F3C(M761_MODEL *model);
float fn_1_27F70(M761_MODEL *model);
float fn_1_27FA4(M761_MODEL *model);
float fn_1_27FD8(M761_MODEL *model);
float fn_1_2800C(M761_MODEL *model);
void fn_1_28040(M761_MODEL *model, float speed, u8 perSecond);
void fn_1_28148(M761_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_281E8(M761_MODEL *model);
u8 fn_1_28250(M761_MODEL *model);
u8 fn_1_28378(M761_MODEL *model);
void fn_1_283BC(M761_MODEL *model);
void fn_1_283EC(M761_MODEL *model);
void fn_1_2841C(M761_MODEL *model, char *objName, u32 attr);
void fn_1_2845C(M761_MODEL *model, char *objName, s16 hookId);
void fn_1_2849C(M761_MODEL *model);
void fn_1_284CC(M761_MODEL *model, char *objName, s16 id);
void fn_1_28520(void);
void fn_1_28534(void);
M761_MOTMODEL *fn_1_285D8(M761_MOTMODEL *mm, u32 dataNum);
M761_VECTOR *fn_1_28644(M761_VECTOR *vec, s16 del);
M761_VECTOR *fn_1_286A4(M761_VECTOR *vec, s16 del);
M761_MOTMODEL *fn_1_286FC(M761_MOTMODEL *mm, M761_MODEL *src);
M761_MOTMODEL *fn_1_28768(M761_MOTMODEL *mm, s16 del);
void fn_1_287F4(M761_MOTMODEL *mm, u32 dataNum);
void fn_1_28890(M761_MOTMODEL *mm, u32 *list, s32 num);
void fn_1_28954(M761_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_28A48(M761_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr);
void fn_1_28B5C(M761_MOTMODEL *mm, u32 dataNum);
void fn_1_28BD4(M761_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_28CA4(M761_MOTMODEL *mm, u32 dataNum, u16 attr);
u8 fn_1_28CE0(M761_MOTMODEL *mm);
u8 fn_1_28D24(M761_MOTENT *ent, u32 dataNum);
s16 fn_1_28D38(M761_MOTMODEL *mm, u32 dataNum);
void fn_1_28EB4(M761_VECTOR *vec, M761_MOTENT *pos, u32 num, M761_MOTENT *value);
void *fn_1_294EC(M761_VECTOR *vec, s16 del);
void fn_1_29578(M761_VECTOR *vec);
void fn_1_295D4(M761_MT *mt, u32 seed);
void fn_1_29648(M761_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_2980C(M761_MT *mt);
s32 fn_1_29998(M761_MT *mt);
float fn_1_29B30(M761_MT *mt);
float fn_1_29CF4(M761_MT *mt);
float fn_1_29EB8(M761_MT *mt);
double fn_1_2A08C(M761_MT *mt);
float fn_1_2A404(M761_MT *mt);
M761_PLAYER *fn_1_2A5D4(M761_PLAYER *player, s32 playerNo, s32 type);
M761_PLAYER *fn_1_2A63C(M761_PLAYER *player, s16 del);
void fn_1_2A694(M761_PLAYER *player, s32 playerNo);
s32 fn_1_2A69C(M761_PLAYER *player);
s16 fn_1_2A704(M761_PLAYER *player);
s16 fn_1_2A720(M761_PLAYER *player);
u8 fn_1_2A73C(M761_PLAYER *player);
s16 fn_1_2A768(M761_PLAYER *player);
void fn_1_2A784(M761_PLAYER *player, s32 kind, s16 time);
BOOL fn_1_2A854(void);
u16 fn_1_2AB2C(M761_PLAYER *player);
u16 fn_1_2ABDC(M761_PLAYER *player);
u16 fn_1_2AC8C(M761_PLAYER *player);
float fn_1_2AD3C(M761_PLAYER *player);
float fn_1_2AE04(M761_PLAYER *player);
float fn_1_2AECC(M761_PLAYER *player);
float fn_1_2AF94(M761_PLAYER *player);
float fn_1_2B05C(M761_PLAYER *player);
float fn_1_2B124(M761_PLAYER *player);
u8 fn_1_2B1EC(M761_PLAYER *player);
u8 fn_1_2B298(M761_PLAYER *player);
u8 fn_1_2B344(M761_PLAYER *player);
u16 fn_1_2B3F0(M761_PLAYER *player);
u16 fn_1_2B49C(M761_PLAYER *player);
float fn_1_2B548(M761_PLAYER *player);
void fn_1_2B598(u8 on);
void fn_1_2B62C(M761_VECTOR *vec, u32 num, u16 *value);
void fn_1_2BAD8(u32 seed);
s32 fn_1_2BB08(void);
s32 fn_1_2BB30(s32 max);
float fn_1_2BB8C(void);
float fn_1_2BBB4(float max);
float fn_1_2BBEC(float min, float max);
void fn_1_2BC3C(void);
/* game.c: erase one entry from a string vector, returning the next */
char **fn_1_28548(M761_VECTOR *vec, char **pos);

void fn_1_2C750(void);
s32 fn_1_2C754(void);
M761_THREAD *fn_1_2C778(M761_THREAD *th, u32 stackSize);
M761_THREAD *fn_1_2C7F4(M761_THREAD *th, s16 del);
u8 fn_1_2C858(M761_THREAD *th);
s32 fn_1_2C8A0(M761_THREAD *th, s32 value);
s32 fn_1_2C924(M761_THREAD *th, s32 value);
void *fn_1_2C984(void *arg);
M761_OSTHREAD *fn_1_2C9E0(M761_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M761_OSTHREAD *fn_1_2CA68(M761_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_2CAE4(M761_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M761_OSTHREAD *fn_1_2CBA8(M761_OSTHREAD *th, s16 del);
u32 fn_1_2CCC0(M761_OSTHREAD *th);
BOOL fn_1_2CD60(u32 *stack, s32 mode);
void fn_1_2CDD4(u32 *stack, u32 words);
M761_TIMER *fn_1_2CE20(M761_TIMER *timer, s32 type);
M761_TIMER *fn_1_2CEB8(M761_TIMER *timer, s16 del);
void fn_1_2CF0C(M761_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime);
s32 fn_1_2CF54(M761_TIMER *timer);
void fn_1_2CF84(M761_TIMER *timer, float x, float y);
void fn_1_2CFC4(M761_TIMER *timer, s32 x, s32 y);
void fn_1_2D074(M761_TIMER *timer, float *x, float *y);
void fn_1_2D0B4(M761_TIMER *timer, s32 offType);
void fn_1_2D138(M761_TIMER *timer);
void fn_1_2D168(M761_TIMER *timer);
void fn_1_2D194(M761_TIMER *timer);
void fn_1_2D1C4(M761_TIMER *timer);
u8 fn_1_2D200(M761_TIMER *timer);
void fn_1_2D240(M761_TIMER *timer, s32 recordTime);
void fn_1_2D28C(M761_TIMER *timer, u8 r, u8 g, u8 b);
#endif
