#ifndef M726DLL_H
#define M726DLL_H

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
typedef struct M726_WRAPANGLE_s {
    float min; /* 0x00 */
    float max; /* 0x04 */
    float range; /* 0x08 */
    float value; /* 0x0C */
} M726_WRAPANGLE;

typedef struct M726_COMPAD_s {
    u16 camBit; /* 0x00 */
    M726_WRAPANGLE dir; /* 0x04 */
    float stickX; /* 0x14 */
    float stickY; /* 0x18 */
    u32 btnDown; /* 0x1C */
    u32 btn; /* 0x20 */
} M726_COMPAD;

typedef struct M726_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M726_PANINFO;

typedef struct M726_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M726_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M726_FILE_s {
    u8 data[0x50];
} M726_FILE;
extern M726_FILE __files[];
#define M726_STDERR (&__files[2])
int fprintf(M726_FILE *file, const char *fmt, ...);
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, s32 wrapS, s32 wrapT, s32 filter);

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M726_TREENODE_s {
    struct M726_TREENODE_s *left; /* 0x00 */
    struct M726_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M726_TREENODE;

typedef struct M726_TREE_s {
    u32 size; /* 0x00 */
    M726_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M726_TREENODE *leftmost; /* 0x0C */
} M726_TREE;

typedef struct M726_TREEPAIR_s {
    u32 key;
    void *value;
} M726_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M726_MEMBLOCK_s {
    struct M726_MEMBLOCK_s *next; /* 0x00 */
    struct M726_MEMBLOCK_s *prev; /* 0x04 */
    struct M726_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x10];
} M726_MEMBLOCK;

typedef struct M726_MEMMAN_s {
    M726_MEMBLOCK *freeList; /* 0x00 */
    M726_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M726_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M726_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M726_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M726_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M726_VECTOR;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M726_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M726_FITVIEW;

typedef struct M726_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M726_FITTARGET;

typedef struct M726_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M726_VECTOR pts; /* 0x34: HuVecF */
    M726_VECTOR rad; /* 0x40: float */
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
} M726_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M726_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M726_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M726_SET_s {
    u32 size; /* 0x00 */
    M726_TREENODE *root; /* 0x04: the header node's left */
    M726_TREENODE *leftmost; /* 0x08 */
} M726_SET;

typedef struct M726_CHNODE_s {
    struct M726_CHNODE_s *left; /* 0x00 */
    struct M726_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    s32 ch; /* 0x0C */
    M726_SET set; /* 0x10 */
} M726_CHNODE;

typedef struct M726_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M726_EVMSG;

typedef struct M726_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M726_EVENT;

typedef struct M726_EVQUEUE_s {
    M726_VECTOR events; /* 0x00: M726_EVENT */
    u8 comp; /* 0x0C */
} M726_EVQUEUE;

typedef struct M726_BROADCASTER_s {
    M726_TREE channels; /* 0x00 */
    M726_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M726_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M726_EVRECV_s {
    void **vtbl;
} M726_EVRECV;

/* An event dispatcher (not in m702): handlers registered by the event's first parameter. */
typedef struct M726_EVHANDLER_s {
    void **vtbl; /* vtbl[2] dtor, vtbl[3] OnEvent(self, msg) */
} M726_EVHANDLER;

typedef struct M726_EVDISPATCH_s {
    M726_EVRECV base; /* 0x00 */
    M726_TREE *handlers; /* 0x04 */
} M726_EVDISPATCH;

typedef struct M726_EVFUNC_s {
    u8 (*func)(M726_EVRECV *recv, M726_EVMSG *msg);
    M726_EVMSG *msg;
} M726_EVFUNC;

typedef struct M726_INSRESULT_s {
    void *node;
    u8 inserted;
} M726_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M726_CHPAIR_s {
    s32 ch;
    M726_SET set;
} M726_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M726_DEBUGCAM_s {
    M726_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M726_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M726_LINKNODE_s {
    struct M726_LINKNODE_s *prev; /* 0x00 */
    struct M726_LINKNODE_s *next; /* 0x04 */
} M726_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M726_LISTENER_s {
    M726_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M726_LISTENER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M726_GOBJMAN_s {
    M726_TREE lists; /* 0x00: map<s32, M726_LINKNODE *> */
    M726_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M726_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M726_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (the main object). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M726_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M726_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M726_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M726_MT;

/* sphere.cpp (math.c): a sphere. */
typedef struct M726_SPHERE_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M726_SPHERE;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M726_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} OSSemaphore;
void OSInitSemaphore(OSSemaphore *sem, s32 count);
s32 OSWaitSemaphore(OSSemaphore *sem);
s32 OSSignalSemaphore(OSSemaphore *sem);

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M726_OSTHREAD_s {
    OSThread thread; /* 0x000: 0x310 in this SDK's header, 0x318 in the game's */
    u32 threadPad[2]; /* 0x310 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M726_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M726_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M726_OSTHREAD os; /* 0x008 */
    OSSemaphore sem; /* 0x328 */
    s32 value; /* 0x334 */
} M726_THREAD;

/* timer.cpp: a minigame timer. */
typedef struct M726_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M726_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M726_MODEL_s {
    s16 id; /* 0x00 */
} M726_MODEL;

/* A motion loaded for a model, by data number. */
typedef struct M726_MOTENT_s {
    u32 dataNum; /* 0x00 */
    s16 motId; /* 0x04 */
} M726_MOTENT;

/* A model with the joint motions loaded for it (vector of M726_MOTENT at 0x4). */
typedef struct M726_MOTMODEL_s {
    M726_MODEL model; /* 0x00 */
    M726_VECTOR mots; /* 0x04 */
} M726_MOTMODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M726_HOOKOBJ_s {
    M726_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M726_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's a helper applies it to a model). */
typedef struct M726_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M726_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M726_CAMMOTION_s {
    M726_MODEL model; /* 0x00 */
    M726_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M726_CAMMOTION;

typedef struct M726_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M726_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M726_CHARMODEL_s {
    M726_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M726_VECTOR motions; /* 0x08: M726_CHARMOT */
} M726_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M726_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M726_CHARMODEL chr; /* 0x04 */
} M726_PLAYER;

typedef struct M726_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M726_CHARMOTFUNC;

/* __register_global_object chain entry. */
typedef struct M726_DTORLINK_s {
    struct M726_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M726_DTORLINK;

/* scorebox.cpp (not in m702): a score box sprite group that stays inside its bounds. */
typedef struct M726_SCOREBOX_s {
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
} M726_SCOREBOX;
/* ---- The game (game.c) ---- */

double fn_1_73BC(double sec);
s32 fn_1_73D0(s32 sec);
void fn_1_44A4(M726_VECTOR *vec, u32 *pos, s32 num, u32 *value);

HU3D_CAMERA *fn_1_12A4C(u16 mask);
M726_PANINFO *fn_1_12AB0(u16 mask);
float fn_1_12B14(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M726_PANINFO *info);
s32 fn_1_12C68(float dist);
s16 fn_1_12D5C(HuVecF *screen, M726_PANINFO *info);
s32 fn_1_12E4C(s32 seNo);
void fn_1_12E74(s32 seNo);
void fn_1_12E9C(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_12EC8(void);
void fn_1_12ECC(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_12F2C(s32 layout);
s32 fn_1_13354(u16 camMask, HuVecF *pos);
s16 fn_1_134D8(u16 mask, HuVecF *pos);
void fn_1_13770(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_13B50(u16 mask, s32 seId, HuVecF *pos);
void fn_1_13E10(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_140D8(u16 mask, s32 seId, HuVecF *pos);
void fn_1_144D0(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_148D0(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_14BA0(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_14E60(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_15000(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_15198(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_155E4(s32 seNo, s16 pitch);
M726_TREE *fn_1_1561C(void);
M726_TREE *fn_1_1569C(M726_TREE *tree, s16 del);
void fn_1_15720(void);
ANIMDATA *fn_1_157BC(u32 dataNum);
M726_TREE *fn_1_1587C(void);
void fn_1_158FC(void);
void fn_1_15998(u32 *dataNum, s32 num);
ANIMDATA *fn_1_15A88(u32 dataNum);
void fn_1_15B64(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M726_TREE *fn_1_15CAC(M726_TREE *tree, s16 del);
M726_TREEPAIR *fn_1_15D28(M726_TREE *tree, u32 *key);
void fn_1_15E50(M726_TREENODE **result, M726_TREE *tree, u32 *key);
void fn_1_15F5C(M726_TREE *tree, M726_TREENODE *node);
void *fn_1_163BC(M726_TREE *tree);
void *fn_1_163C4(M726_TREE *tree);
M726_TREE *fn_1_163C8(M726_TREE *tree, u8 *comp, u8 *alloc);
M726_TREENODE *fn_1_16408(M726_TREE *tree, M726_TREENODE *parent, u8 left, u8 leftmost, M726_TREEPAIR *pair);
void fn_1_16570(M726_TREENODE *x, M726_TREENODE *root);
void fn_1_169B0(M726_TREENODE *x, M726_TREENODE **root);
void fn_1_16A78(M726_TREENODE *x, M726_TREENODE **root);
M726_TREE *fn_1_16B40(M726_TREE *tree, s16 del);
void fn_1_16B9C(void *alloc);
void fn_1_16BA0(M726_TREE *tree);
void fn_1_16BA4(void *alloc, M726_TREENODE *node, s32 num);
void fn_1_16BCC(void *alloc, void *pair);
void *fn_1_16BD0(s32 size);
void fn_1_16C54(void);
asm s32 fn_1_16D20(register void *ptmf);
asm s32 fn_1_16D50(register void *a, register void *b);
asm void fn_1_16D8C(void);
asm void fn_1_16DC0(void);
asm void fn_1_16DF4(void);
asm void fn_1_16E1C(void);
asm void *fn_1_16E44(register s32 offset, register void *src, register void *dst);
void *fn_1_16E68(u32 size);
void *fn_1_16EE8(u32 size);
void fn_1_16F68(void *ptr);
void fn_1_16FCC(void *ptr);
void *fn_1_17030(M726_MEMMAN *man, M726_MEMBLOCK *block, s32 size);
M726_MEMMAN *fn_1_170C4(void *buf, s32 size);
void fn_1_17114(M726_MEMMAN *man, void *ptr);
void fn_1_171F8(M726_MEMMAN *man, M726_MEMBLOCK *block);
void fn_1_1723C(M726_MEMMAN *man, void *start, s32 size);
void *fn_1_172B4(M726_MEMMAN *man, u32 size);
M726_MEMBLOCK *fn_1_1731C(M726_MEMMAN *man, u32 size);
M726_COMPAD *fn_1_17374(M726_COMPAD *pad, u16 camBit, float dir);
M726_COMPAD *fn_1_17408(M726_COMPAD *pad, s16 del);
void fn_1_17454(M726_COMPAD *pad, float dir);
void fn_1_174BC(M726_COMPAD *pad, u32 btn);
void fn_1_174CC(M726_COMPAD *pad, u32 btn);
void fn_1_174DC(M726_COMPAD *pad);
void fn_1_174EC(M726_COMPAD *pad);
void fn_1_174FC(M726_COMPAD *pad);
void fn_1_1750C(M726_COMPAD *pad, HuVecF *dir, float rate);
void fn_1_1773C(M726_COMPAD *pad, MGPLAYER *player);
void fn_1_178D8(M726_COMPAD *pad);
void fn_1_17924(M726_WRAPANGLE *a, float x);
float fn_1_17960(M726_WRAPANGLE *a, float x);
void fn_1_1799C(M726_WRAPANGLE *a, float x, double rate);
float fn_1_17A10(M726_WRAPANGLE *a, float x);
float fn_1_17AAC(M726_WRAPANGLE *a);
M726_WRAPANGLE *fn_1_17AB4(M726_WRAPANGLE *a, float lo, float hi, float x);
float fn_1_17C18(M726_WRAPANGLE *a, float from, float to);
void fn_1_17E30(M726_CAMERA *cam, float pitch, float yaw);
void fn_1_17EF4(M726_CAMERA *cam, float pitch);
void fn_1_1814C(M726_CAMERA *cam, float roll);
void fn_1_181B8(M726_CAMERA *cam);
void fn_1_18214(M726_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_182BC(M726_CAMERA *cam, Mtx out);
void fn_1_18310(M726_CAMERA *cam, HuVecF *ofs);
void fn_1_18378(M726_CAMERA *cam, HuVecF *ofs);
void fn_1_183CC(M726_CAMERA *cam);
void fn_1_18460(M726_CAMERA *cam, HuVecF *pos);
void fn_1_184CC(M726_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_18584(M726_CAMERA *cam, u16 bit);
void fn_1_185C4(M726_CAMERA *cam, u16 bit);
void fn_1_18604(M726_CAMERA *cam);
float fn_1_1863C(M726_CAMERA *cam, M726_FITVIEW *view, M726_VECTOR *targets);
M726_CAMFIT *fn_1_18708(M726_CAMFIT *fit, s16 del);
M726_VECTOR *fn_1_187D4(M726_VECTOR *vec, s16 del);
M726_VECTOR *fn_1_18868(M726_VECTOR *vec, s16 del);
float fn_1_188F4(M726_CAMERA *cam, M726_FITVIEW *view, M726_FITTARGET *target);
M726_VECTOR *fn_1_18A30(M726_VECTOR *vec, s16 del);
M726_VECTOR *fn_1_18AC4(M726_VECTOR *vec, s16 del);
void fn_1_18B50(M726_CAMFIT *fit, M726_CAMERA *cam, M726_FITVIEW *view, M726_VECTOR *targets);
s32 fn_1_18BE0(M726_CAMFIT *fit, M726_CAMERA *cam, M726_VECTOR *targets);
void fn_1_18DA8(M726_CAMFIT *fit, M726_FITVIEW *view);
void fn_1_18F48(M726_CAMFIT *fit);
void fn_1_19220(M726_CAMFIT *fit);
void fn_1_192F4(M726_CAMFIT *fit, M726_FITVIEW *view);
void fn_1_19604(M726_CAMFIT *fit, M726_CAMERA *cam);
void fn_1_196CC(M726_FITVIEW *view);
void fn_1_19760(M726_FITVIEW *view, u16 bit);
void fn_1_197D8(M726_FITVIEW *view, u16 bit);
M726_VECTOR *fn_1_19830(M726_VECTOR *vec, s16 del);
M726_VECTOR *fn_1_19890(M726_VECTOR *vec, s16 del);
void fn_1_198E8(M726_VECTOR *vec, s32 num, void *value);
void fn_1_199E0(M726_VECTOR *vec, u32 num);
void fn_1_19B14(M726_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void fn_1_1A108(M726_VECTOR *vec, u32 num);
void fn_1_1A32C(M726_VECTOR *vec);
void *fn_1_1A388(M726_VECTOR *vec, s16 del);
M726_CAMMOTION *fn_1_1A42C(M726_CAMMOTION *cam, u32 dataNum, u16 camBit);
M726_CAMMOTION *fn_1_1A4C4(M726_CAMMOTION *cam, s16 del);
void fn_1_1A554(M726_CAMMOTION *cam, u16 camBit);
void fn_1_1A5E0(M726_CAMMOTION *cam, u16 camBit);
void fn_1_1A63C(M726_CAMMOTION *cam);
u8 fn_1_1A690(M726_CAMMOTION *cam);
float fn_1_1A6C4(M726_CAMMOTION *cam);
void fn_1_1A73C(M726_CAMMOTION *cam);
void fn_1_1A79C(M726_LISTENER *listener);
M726_CAMMOTION *fn_1_1A7A4(M726_LISTENER *listener, s16 del);
M726_MODEL *fn_1_1A7AC(M726_MODEL *model, s16 del);
void fn_1_1A804(void);
void fn_1_1A808(void);
M726_DEBUGCAM *fn_1_1A80C(M726_DEBUGCAM *dbg);
void fn_1_1A870(M726_DEBUGCAM *dbg, s32 a, s32 b);
M726_CAMERA *fn_1_1A874(M726_CAMERA *dst, M726_CAMERA *src);
M726_BROADCASTER *fn_1_1A8D4(M726_BROADCASTER *bc);
M726_EVQUEUE *fn_1_1A98C(M726_EVQUEUE *queue, s16 del);
M726_EVQUEUE *fn_1_1A9F4(M726_EVQUEUE *queue, s16 del);
M726_VECTOR *fn_1_1AA54(M726_VECTOR *vec, s16 del);
M726_TREE *fn_1_1AAAC(M726_TREE *map, s16 del);
M726_BROADCASTER *fn_1_1AB30(M726_BROADCASTER *bc, s16 del);
void fn_1_1ABFC(M726_TREE *map, s32 ch, void *value);
M726_CHPAIR *fn_1_1ADA8(M726_CHPAIR *pair, s16 del);
M726_CHPAIR *fn_1_1AE3C(M726_CHPAIR *pair, s16 del);
void fn_1_1AED0(M726_TREE *map, void *value);
void *fn_1_1AF60(void *owner);
void *fn_1_1B034(void *owner, s16 del);
void fn_1_1B138(void);
void fn_1_1B208(M726_BROADCASTER *bc, M726_EVMSG *msg);
u8 fn_1_1B3D0(M726_EVRECV *recv, M726_EVMSG *msg);
void fn_1_1B410(M726_EVMSG *msg, float delay);
M726_EVRECV *fn_1_1B68C(M726_EVRECV *recv);
M726_EVRECV *fn_1_1B6A8(M726_EVRECV *recv, s16 del);
void fn_1_1B794(M726_EVRECV *recv, s32 ch);
void fn_1_1B7E8(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_1BAAC(s32 ch, s32 p1, float delay);
M726_TREE *fn_1_1BD64(M726_TREE *map, s16 del);
M726_SET *fn_1_1BDE0(M726_SET *set, s16 del);
u8 fn_1_1BE5C(M726_SET *set, void **value);
void fn_1_1BEF8(M726_CHNODE **result, M726_TREE *map, s32 *ch);
void fn_1_1C004(M726_TREENODE **it);
void fn_1_1C0BC(M726_TREE *map, M726_CHNODE *node);
void *fn_1_1C884(void *tree);
void *fn_1_1C88C(void *tree);
void *fn_1_1C890(void *tree);
void *fn_1_1C898(void *tree);
void fn_1_1C89C(M726_INSRESULT *result, M726_TREE *map, void *pair);
void *fn_1_1C9F0(M726_TREE *map, u8 *comp, u8 *alloc);
void fn_1_1CA30(M726_SET *set, M726_TREENODE *node);
void fn_1_1CE90(M726_INSRESULT *result, M726_SET *set, void **value);
M726_SET *fn_1_1CFCC(M726_SET *dst, M726_SET *src);
void *fn_1_1D0D0(M726_SET *set, u8 *comp, u8 *alloc);
void fn_1_1D110(M726_TREENODE **result, M726_SET *set, void **value);
M726_CHNODE *fn_1_1D1F8(M726_TREE *map, M726_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M726_TREENODE *fn_1_1D338(M726_SET *set, M726_TREENODE *parent, u8 left, u8 leftmost, void **value);
M726_TREENODE *fn_1_1D484(M726_SET *set, M726_TREENODE *src);
void fn_1_1DB74(u32 *parentColor, u8 red);
void fn_1_1DBA0(M726_TREENODE *node, u8 red);
u8 fn_1_1DBCC(M726_TREENODE *node);
void fn_1_1DBFC(u32 *parentColor, M726_TREENODE *parent);
void fn_1_1DC10(M726_SET *set, M726_TREENODE **it);
void fn_1_1DD4C(M726_TREENODE *z, M726_TREENODE *root);
void *fn_1_1EB2C(void *pair, s32 ch, M726_SET *set);
M726_SET *fn_1_1EB84(M726_SET *set, s16 del);
void *fn_1_1EC08(void *owner, s16 del);
float fn_1_1EC64(float frames);
void fn_1_1EC7C(void *alloc);
void fn_1_1EC80(void *alloc);
void fn_1_1EC84(void *alloc);
void fn_1_1EC88(void *alloc);
void fn_1_1EC8C(void *alloc);
void fn_1_1EC90(void *alloc, void *ptr);
void fn_1_1ECB8(void *alloc);
void fn_1_1ECBC(void *alloc, void *ptr);
void fn_1_1ECE4(void *alloc, void *pair);
void fn_1_1ED10(void *alloc, M726_CHPAIR *dst, M726_CHPAIR *src);
void *fn_1_1ED64(M726_CHPAIR *dst, M726_CHPAIR *src);
M726_SET *fn_1_1EDB0(M726_SET *dst, M726_SET *src);
void fn_1_1EDEC(void *alloc, u32 *ptr, u32 *value);
void *fn_1_1EE20(void *alloc, u32 num);
void *fn_1_1EE84(M726_VECTOR *vec, s16 del);
void fn_1_1EF10(M726_VECTOR *vec);
void fn_1_1EF6C(M726_VECTOR *vec, M726_EVENT *first, M726_EVENT *last, u8 *alloc);
void fn_1_1F0EC(M726_VECTOR *vec, M726_EVENT *pos, s32 num, M726_EVENT *value);
void fn_1_1F7F0(M726_EVQUEUE *queue);
void fn_1_1F874(M726_EVQUEUE *queue, M726_EVENT *event);
M726_EVQUEUE *fn_1_1F908(M726_EVQUEUE *queue, u8 *comp, M726_VECTOR *src);
void fn_1_1F9EC(M726_EVENT *first, M726_EVENT *last, u8 *comp);
void fn_1_1FB14(M726_EVENT *first, M726_EVENT *last, u8 *comp);
void fn_1_1FC38(M726_EVENT *first, M726_EVENT *last, u8 *comp);
void fn_1_1FDC0(M726_EVENT *first, s32 len, s32 hole, M726_EVENT *value, u8 *comp);
void *fn_1_1FEAC(void *a, void *b);
void fn_1_1FEB4(char *msg);
M726_EVDISPATCH *fn_1_1FEF0(M726_EVDISPATCH *disp, s32 ch);
M726_EVDISPATCH *fn_1_1FF84(M726_EVDISPATCH *disp, s16 del);
void fn_1_200C4(M726_EVDISPATCH *disp, M726_EVHANDLER *handler, s32 key);
void fn_1_2012C(M726_EVDISPATCH *disp, M726_EVMSG *msg);
M726_TREE **fn_1_201D4(M726_TREE **owner, s16 del);
M726_TREE *fn_1_20274(M726_TREE *tree, s16 del);
void fn_1_202F8(void *alloc, M726_TREENODE *node);
void fn_1_20320(void *alloc, M726_TREEPAIR *pair);
M726_TREE *fn_1_20324(M726_TREE *tree, s16 del);
M726_TREENODE **fn_1_203A0(M726_TREENODE **result, M726_TREE *tree, s32 *key);
M726_TREENODE **fn_1_20438(M726_TREENODE **result, M726_TREE *tree, s32 *key);
void fn_1_204D0(M726_TREE *tree, M726_TREENODE *node);
void *fn_1_20930(M726_TREE *tree);
void *fn_1_20938(M726_TREE *tree);
M726_TREENODE **fn_1_2093C(M726_TREENODE **result, M726_TREE *tree, M726_TREEPAIR *pair);
M726_TREE *fn_1_20A10(M726_TREE *tree, u8 *comp, u8 *alloc);
M726_TREENODE *fn_1_20A50(M726_TREE *tree, M726_TREENODE *parent, u8 left, u8 leftmost, M726_TREEPAIR *pair);
void fn_1_20BB8(void *alloc);
void fn_1_20BBC(void *alloc);
M726_LISTENER *fn_1_20BC0(M726_LISTENER *obj, s32 eventId);
M726_LISTENER *fn_1_20C44(M726_LISTENER *obj, s16 del);
M726_LISTENER *fn_1_20C9C(M726_LISTENER *obj, s16 del);
M726_GOBJMAN *fn_1_20D08(M726_GOBJMAN *man);
M726_TREE *fn_1_20D94(M726_TREE *map, s16 del);
M726_GOBJMAN *fn_1_20E18(M726_GOBJMAN *man, s16 del);
void fn_1_21044(M726_GOBJMAN *man, M726_LISTENER *obj);
void fn_1_2112C(M726_LINKNODE *node);
void fn_1_21160(M726_GOBJMAN *man, M726_TREEPAIR *pair);
void fn_1_212CC(void);
void fn_1_2147C(s32 id, void (*func)(void));
void fn_1_21584(s32 id, void (*func)(void));
M726_LINKNODE *fn_1_2168C(s32 id);
s32 fn_1_21718(s32 id);
void fn_1_2180C(s32 id, M726_VECTOR *out);
M726_TREE *fn_1_2193C(M726_TREE *map, s16 del);
M726_TREE *fn_1_219B8(M726_TREE *map, s16 del);
M726_TREE *fn_1_21A3C(M726_TREE *map, s16 del);
void fn_1_21AB8(M726_TREENODE **result, M726_TREE *map, s32 *key);
M726_TREEPAIR *fn_1_21BC4(M726_TREE *map, s32 *key);
u8 fn_1_21CEC(M726_TREE *map, s32 *key);
void fn_1_21E30(M726_TREENODE **result, M726_TREE *map, s32 *key);
void fn_1_21F3C(M726_TREE *map, M726_TREENODE *node);
void *fn_1_2239C(void *tree);
void *fn_1_223A4(void *tree);
void fn_1_223A8(M726_INSRESULT *result, M726_TREE *map, M726_TREEPAIR *pair);
void fn_1_224FC(M726_TREE *map, u8 *comp, u8 *alloc);
void fn_1_2253C(M726_TREE *map, M726_TREENODE *node);
void *fn_1_2299C(void *tree);
void *fn_1_229A4(void *tree);
void fn_1_229A8(M726_INSRESULT *result, M726_TREE *map, M726_TREEPAIR *pair);
void fn_1_22AFC(M726_TREE *map, u8 *comp, u8 *alloc);
M726_TREENODE *fn_1_22B3C(M726_TREE *map, M726_TREENODE *parent, u8 left, u8 leftmost, M726_TREEPAIR *pair);
M726_TREENODE *fn_1_22CA4(M726_TREE *map, M726_TREENODE *parent, u8 left, u8 leftmost, M726_TREEPAIR *pair);
void fn_1_22E0C(M726_TREE *map, M726_TREENODE **it);
void *fn_1_22F48(void *obj, s16 del);
void fn_1_22FA4(M726_LINKNODE *list, void (*func)(M726_LINKNODE *));
M726_LINKNODE *fn_1_23094(M726_LINKNODE *node, s16 del);
void fn_1_230EC(void *alloc);
void fn_1_230F0(void *alloc);
void fn_1_230F4(void *alloc);
void fn_1_230F8(void *alloc);
void fn_1_230FC(void *alloc, void *ptr);
void fn_1_23124(void *alloc);
void fn_1_23128(void *alloc, void *ptr);
void fn_1_23150(void *alloc);
M726_HOOKOBJ *fn_1_23154(M726_HOOKOBJ *obj);
M726_HOOKOBJ *fn_1_231A8(M726_HOOKOBJ *obj, s16 del);
void fn_1_2321C(HU3D_MODEL *model, Mtx *mtx);
void fn_1_23260(M726_LINKNODE *node);
M726_LINKNODE *fn_1_2326C(M726_LINKNODE *node, s16 del);
void fn_1_232D0(M726_LINKNODE *node);
void fn_1_232F4(M726_LINKNODE *node, M726_LINKNODE *head);
void fn_1_23324(M726_LINKNODE *node, M726_LINKNODE *head);
void fn_1_23354(M726_LINKNODE *src, M726_LINKNODE *dst);
void fn_1_233DC(M726_LINKNODE *list, u8 (*comp)(M726_LINKNODE *, M726_LINKNODE *));
M726_LINKNODE *fn_1_23494(u8 (*comp)(M726_LINKNODE *, M726_LINKNODE *), M726_LINKNODE *list);
M726_LINKNODE *fn_1_23B3C(M726_LINKNODE **list);
M726_LINKNODE *fn_1_23B90(u8 (*comp)(M726_LINKNODE *, M726_LINKNODE *), M726_LINKNODE *a, M726_LINKNODE *b);
M726_MGCORE *fn_1_23C3C(M726_MGCORE *core);
M726_MGCORE *fn_1_23CC0(M726_MGCORE *core, s16 del);
void fn_1_23DC8(M726_MGCORE *core, s32 objMax, s32 prio);
void fn_1_23E4C(M726_MGCORE *core);
void fn_1_23EB4(void);
void fn_1_23EC8(OMOBJ *obj);
u8 fn_1_23F6C(M726_MGCORE *core);
void fn_1_23FD8(OMOBJ *obj);
void fn_1_240D4(s32 player);
BOOL fn_1_24148(s32 player);
void fn_1_241BC(void);
void fn_1_2421C(void);
u8 fn_1_2427C(void);
void fn_1_242F8(void);
void fn_1_244D8(s32 mes);
void fn_1_24558(void);
void fn_1_24584(void);
void fn_1_245B0(void);
void fn_1_245D4(void);
void fn_1_245D8(M726_THREAD *thread);
void fn_1_24638(M726_THREAD *thread);
void *fn_1_24698(void *obj, s16 del);
void fn_1_246F4(void);
void fn_1_24774(M726_MGCORE *core);
void fn_1_24778(M726_MODEL *model);
M726_MODEL *fn_1_247F4(M726_MODEL *model, void *data);
M726_MODEL *fn_1_24890(M726_MODEL *model, u32 dataNum);
void fn_1_248D4(M726_MODEL *model, u32 dataNum);
M726_MODEL *fn_1_24974(M726_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_24A10(s32 type);
M726_MODEL *fn_1_24A7C(M726_MODEL *model, s32 charNo, s32 type);
M726_MODEL *fn_1_24B90(M726_MODEL *model, M726_MODEL *src);
M726_MODEL *fn_1_24C40(M726_MODEL *model, M726_MODEL *src);
void fn_1_24CF4(M726_MODEL *model, s16 id);
void fn_1_24D3C(M726_MODEL *model, u32 attr);
void fn_1_24D74(M726_MODEL *model, u32 attr);
u32 fn_1_24DAC(M726_MODEL *model);
void fn_1_24DE0(M726_MODEL *model, M726_XFORMOBJ *obj);
void fn_1_24E5C(M726_MODEL *model, HuVecF *pos);
void fn_1_24EA4(M726_MODEL *model, HuVecF *pos);
void fn_1_24EEC(M726_MODEL *model, HuVecF *rot);
void fn_1_24F34(M726_MODEL *model, HuVecF *rot);
void fn_1_24F7C(M726_MODEL *model, float rotY);
float fn_1_24FCC(M726_MODEL *model);
void fn_1_25008(M726_MODEL *model, HuVecF *scale);
void fn_1_25050(M726_MODEL *model, float scale);
void fn_1_25098(M726_MODEL *model, float tpLvl);
void fn_1_250D0(M726_MODEL *model, s16 layer);
void fn_1_25108(M726_MODEL *model, u16 camBit);
u8 fn_1_25140(M726_MODEL *model, u16 camBit);
s16 fn_1_2518C(M726_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
void fn_1_251F4(M726_MODEL *model, u8 dynamic);
void fn_1_25238(M726_MODEL *model, HuVecF *amb);
void fn_1_2527C(M726_MODEL *model, void *hookData);
MtxPtr fn_1_2529C(M726_MODEL *model);
void fn_1_252BC(M726_MODEL *model, Mtx mtx);
void fn_1_25324(M726_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_25368(M726_MODEL *model, char *objName);
void fn_1_253B4(M726_MODEL *model, M726_VECTOR *out);
void fn_1_25460(M726_MODEL *model, M726_VECTOR *out, char *exclude);
M726_VECTOR *fn_1_254F8(M726_VECTOR *vec, s16 del);
M726_VECTOR *fn_1_2558C(M726_VECTOR *vec, s16 del);
void fn_1_25618(M726_MODEL *model, M726_VECTOR *out, M726_VECTOR *exclude);
void fn_1_25794(M726_MODEL *model);
void fn_1_257C4(M726_MODEL *model, char *objName);
void fn_1_25828(M726_MODEL *model, char *objName);
void fn_1_2588C(M726_MODEL *model);
void fn_1_258BC(M726_MODEL *model);
void fn_1_258EC(M726_MODEL *model, char *objName);
void fn_1_25924(M726_MODEL *model);
void fn_1_25954(M726_MODEL *model, char *objName);
void fn_1_259B8(M726_MODEL *model, char *objName);
void fn_1_25A18(M726_MODEL *model, char *objName);
void fn_1_25A78(M726_MODEL *model, char *objName);
void fn_1_25B0C(M726_MODEL *model, char *objName);
void fn_1_25BA0(M726_MODEL *model, char *objName, HuVecF *pos);
void fn_1_25BF0(M726_MODEL *model, float time);
void fn_1_25C28(M726_MODEL *model, float time);
void fn_1_25C60(M726_MODEL *model, float time);
void fn_1_25C98(M726_MODEL *model, float start, float end);
float fn_1_25D10(M726_MODEL *model);
float fn_1_25D94(M726_MODEL *model);
float fn_1_25DC8(M726_MODEL *model);
float fn_1_25DFC(M726_MODEL *model);
float fn_1_25E30(M726_MODEL *model);
float fn_1_25E64(M726_MODEL *model);
void fn_1_25E98(M726_MODEL *model, float speed, u8 perSecond);
void fn_1_25FA0(M726_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_26040(M726_MODEL *model);
u8 fn_1_260A8(M726_MODEL *model);
u8 fn_1_261D0(M726_MODEL *model);
void fn_1_26214(M726_MODEL *model);
void fn_1_26244(M726_MODEL *model);
void fn_1_26274(M726_MODEL *model, char *objName, u32 attr);
void fn_1_262B4(M726_MODEL *model, char *objName, s16 hookId);
void fn_1_262F4(M726_MODEL *model);
void fn_1_26324(M726_MODEL *model, char *objName, s16 id);
void fn_1_26378(void);
void fn_1_2638C(void);
M726_MOTMODEL *fn_1_26430(M726_MOTMODEL *mm, u32 dataNum);
M726_VECTOR *fn_1_2649C(M726_VECTOR *vec, s16 del);
M726_VECTOR *fn_1_264FC(M726_VECTOR *vec, s16 del);
M726_MOTMODEL *fn_1_26554(M726_MOTMODEL *mm, M726_MODEL *src);
M726_MOTMODEL *fn_1_265C0(M726_MOTMODEL *mm, s16 del);
void fn_1_2664C(M726_MOTMODEL *mm, u32 dataNum);
void fn_1_266E8(M726_MOTMODEL *mm, u32 *list, s32 num);
void fn_1_267AC(M726_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_268A0(M726_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr);
void fn_1_269B4(M726_MOTMODEL *mm, u32 dataNum);
void fn_1_26A2C(M726_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_26AFC(M726_MOTMODEL *mm, u32 dataNum, u16 attr);
u8 fn_1_26B38(M726_MOTMODEL *mm);
u8 fn_1_26B7C(M726_MOTENT *ent, u32 dataNum);
s16 fn_1_26B90(M726_MOTMODEL *mm, u32 dataNum);
void fn_1_26D0C(M726_VECTOR *vec, M726_MOTENT *pos, u32 num, M726_MOTENT *value);
void *fn_1_27344(M726_VECTOR *vec, s16 del);
void fn_1_273D0(M726_VECTOR *vec);
void fn_1_2742C(M726_MT *mt, u32 seed);
void fn_1_274A0(M726_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_27664(M726_MT *mt);
s32 fn_1_277F0(M726_MT *mt);
float fn_1_27988(M726_MT *mt);
float fn_1_27B4C(M726_MT *mt);
float fn_1_27D10(M726_MT *mt);
double fn_1_27EE4(M726_MT *mt);
float fn_1_2825C(M726_MT *mt);
void fn_1_2842C(u32 seed);
s32 fn_1_2845C(void);
s32 fn_1_28484(s32 max);
float fn_1_284E0(void);
float fn_1_28508(float max);
float fn_1_28540(float min, float max);
void fn_1_28590(void);
/* game.c: erase one entry from a string vector, returning the next */
char **fn_1_263A0(M726_VECTOR *vec, char **pos);

void fn_1_290A4(void);
s32 fn_1_290A8(void);
M726_THREAD *fn_1_290CC(M726_THREAD *th, u32 stackSize);
M726_THREAD *fn_1_29148(M726_THREAD *th, s16 del);
u8 fn_1_291AC(M726_THREAD *th);
s32 fn_1_291F4(M726_THREAD *th, s32 value);
s32 fn_1_29278(M726_THREAD *th, s32 value);
void *fn_1_292D8(void *arg);
M726_OSTHREAD *fn_1_29334(M726_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M726_OSTHREAD *fn_1_293BC(M726_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_29438(M726_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M726_OSTHREAD *fn_1_294FC(M726_OSTHREAD *th, s16 del);
u32 fn_1_29614(M726_OSTHREAD *th);
BOOL fn_1_296B4(u32 *stack, s32 mode);
void fn_1_29728(u32 *stack, u32 words);
M726_TIMER *fn_1_29774(M726_TIMER *timer, s32 type);
M726_TIMER *fn_1_2980C(M726_TIMER *timer, s16 del);
void fn_1_29860(M726_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime);
s32 fn_1_298A8(M726_TIMER *timer);
void fn_1_298D8(M726_TIMER *timer, float x, float y);
void fn_1_29918(M726_TIMER *timer, s32 x, s32 y);
void fn_1_299C8(M726_TIMER *timer, float *x, float *y);
void fn_1_29A08(M726_TIMER *timer, s32 offType);
void fn_1_29A8C(M726_TIMER *timer);
void fn_1_29ABC(M726_TIMER *timer);
void fn_1_29AE8(M726_TIMER *timer);
void fn_1_29B18(M726_TIMER *timer);
u8 fn_1_29B54(M726_TIMER *timer);
void fn_1_29B94(M726_TIMER *timer, s32 recordTime);
void fn_1_29BE0(M726_TIMER *timer, u8 r, u8 g, u8 b);
#endif
