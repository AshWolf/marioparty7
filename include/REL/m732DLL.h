#ifndef M732DLL_H
#define M732DLL_H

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
typedef struct M732_WRAPANGLE_s {
    float min; /* 0x00 */
    float max; /* 0x04 */
    float range; /* 0x08 */
    float value; /* 0x0C */
} M732_WRAPANGLE;

typedef struct M732_COMPAD_s {
    u16 camBit; /* 0x00 */
    M732_WRAPANGLE dir; /* 0x04 */
    float stickX; /* 0x14 */
    float stickY; /* 0x18 */
    u32 btnDown; /* 0x1C */
    u32 btn; /* 0x20 */
} M732_COMPAD;

typedef struct M732_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M732_PANINFO;

typedef struct M732_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M732_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M732_FILE_s {
    u8 data[0x50];
} M732_FILE;
extern M732_FILE __files[];
#define M732_STDERR (&__files[2])
int fprintf(M732_FILE *file, const char *fmt, ...);
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, s32 wrapS, s32 wrapT, s32 filter);

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M732_TREENODE_s {
    struct M732_TREENODE_s *left; /* 0x00 */
    struct M732_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M732_TREENODE;

typedef struct M732_TREE_s {
    u32 size; /* 0x00 */
    M732_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M732_TREENODE *leftmost; /* 0x0C */
} M732_TREE;

typedef struct M732_TREEPAIR_s {
    u32 key;
    void *value;
} M732_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M732_MEMBLOCK_s {
    struct M732_MEMBLOCK_s *next; /* 0x00 */
    struct M732_MEMBLOCK_s *prev; /* 0x04 */
    struct M732_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x10];
} M732_MEMBLOCK;

typedef struct M732_MEMMAN_s {
    M732_MEMBLOCK *freeList; /* 0x00 */
    M732_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M732_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M732_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M732_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M732_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M732_VECTOR;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M732_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M732_FITVIEW;

typedef struct M732_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M732_FITTARGET;

typedef struct M732_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M732_VECTOR pts; /* 0x34: HuVecF */
    M732_VECTOR rad; /* 0x40: float */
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
} M732_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M732_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M732_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M732_SET_s {
    u32 size; /* 0x00 */
    M732_TREENODE *root; /* 0x04: the header node's left */
    M732_TREENODE *leftmost; /* 0x08 */
} M732_SET;

typedef struct M732_CHNODE_s {
    struct M732_CHNODE_s *left; /* 0x00 */
    struct M732_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    s32 ch; /* 0x0C */
    M732_SET set; /* 0x10 */
} M732_CHNODE;

typedef struct M732_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M732_EVMSG;

typedef struct M732_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M732_EVENT;

typedef struct M732_EVQUEUE_s {
    M732_VECTOR events; /* 0x00: M732_EVENT */
    u8 comp; /* 0x0C */
} M732_EVQUEUE;

typedef struct M732_BROADCASTER_s {
    M732_TREE channels; /* 0x00 */
    M732_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M732_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M732_EVRECV_s {
    void **vtbl;
} M732_EVRECV;

/* An event dispatcher (not in m702): handlers registered by the event's first parameter. */
typedef struct M732_EVHANDLER_s {
    void **vtbl; /* vtbl[2] dtor, vtbl[3] OnEvent(self, msg) */
} M732_EVHANDLER;

typedef struct M732_EVDISPATCH_s {
    M732_EVRECV base; /* 0x00 */
    M732_TREE *handlers; /* 0x04 */
} M732_EVDISPATCH;

typedef struct M732_EVFUNC_s {
    u8 (*func)(M732_EVRECV *recv, M732_EVMSG *msg);
    M732_EVMSG *msg;
} M732_EVFUNC;

typedef struct M732_INSRESULT_s {
    void *node;
    u8 inserted;
} M732_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M732_CHPAIR_s {
    s32 ch;
    M732_SET set;
} M732_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M732_DEBUGCAM_s {
    M732_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M732_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M732_LINKNODE_s {
    struct M732_LINKNODE_s *prev; /* 0x00 */
    struct M732_LINKNODE_s *next; /* 0x04 */
} M732_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M732_LISTENER_s {
    M732_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M732_LISTENER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M732_GOBJMAN_s {
    M732_TREE lists; /* 0x00: map<s32, M732_LINKNODE *> */
    M732_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M732_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M732_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (the main object). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M732_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M732_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M732_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M732_MT;

/* sphere.cpp (math.c): a sphere. */
typedef struct M732_SPHERE_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M732_SPHERE;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M732_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} OSSemaphore;
void OSInitSemaphore(OSSemaphore *sem, s32 count);
s32 OSWaitSemaphore(OSSemaphore *sem);
s32 OSSignalSemaphore(OSSemaphore *sem);

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M732_OSTHREAD_s {
    OSThread thread; /* 0x000: 0x310 in this SDK's header, 0x318 in the game's */
    u32 threadPad[2]; /* 0x310 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M732_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M732_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M732_OSTHREAD os; /* 0x008 */
    OSSemaphore sem; /* 0x328 */
    s32 value; /* 0x334 */
} M732_THREAD;

/* timer.cpp: a minigame timer. */
typedef struct M732_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M732_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M732_MODEL_s {
    s16 id; /* 0x00 */
} M732_MODEL;

/* A motion loaded for a model, by data number. */
typedef struct M732_MOTENT_s {
    u32 dataNum; /* 0x00 */
    s16 motId; /* 0x04 */
} M732_MOTENT;

/* A model with the joint motions loaded for it (vector of M732_MOTENT at 0x4). */
typedef struct M732_MOTMODEL_s {
    M732_MODEL model; /* 0x00 */
    M732_VECTOR mots; /* 0x04 */
} M732_MOTMODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M732_HOOKOBJ_s {
    M732_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M732_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's a helper applies it to a model). */
typedef struct M732_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M732_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M732_CAMMOTION_s {
    M732_MODEL model; /* 0x00 */
    M732_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M732_CAMMOTION;

typedef struct M732_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M732_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M732_CHARMODEL_s {
    M732_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M732_VECTOR motions; /* 0x08: M732_CHARMOT */
} M732_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M732_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M732_CHARMODEL chr; /* 0x04 */
} M732_PLAYER;

typedef struct M732_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M732_CHARMOTFUNC;

/* __register_global_object chain entry. */
typedef struct M732_DTORLINK_s {
    struct M732_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M732_DTORLINK;

/* scorebox.cpp (not in m702): a score box sprite group that stays inside its bounds. */
typedef struct M732_SCOREBOX_s {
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
} M732_SCOREBOX;
/* ---- The game (game.c) ---- */

double fn_1_2384(double sec);
s32 fn_1_2398(s32 sec);
void fn_1_4CC0(M732_VECTOR *vec, u32 *pos, s32 num, u32 *value);
void fn_1_1D18(M732_VECTOR *vec, s16 *pos, s32 num, s16 *value);

HU3D_CAMERA *fn_1_EA94(u16 mask);
M732_PANINFO *fn_1_EAF8(u16 mask);
float fn_1_EB5C(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M732_PANINFO *info);
s32 fn_1_ECB0(float dist);
s16 fn_1_EDA4(HuVecF *screen, M732_PANINFO *info);
s32 fn_1_EE94(s32 seNo);
void fn_1_EEBC(s32 seNo);
void fn_1_EEE4(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_EF10(void);
void fn_1_EF14(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_EF74(s32 layout);
s32 fn_1_F39C(u16 camMask, HuVecF *pos);
s16 fn_1_F520(u16 mask, HuVecF *pos);
void fn_1_F7B8(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_FB98(u16 mask, s32 seId, HuVecF *pos);
void fn_1_FE58(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_10120(u16 mask, s32 seId, HuVecF *pos);
void fn_1_10518(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_10918(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_10BE8(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_10EA8(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_11048(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_111E0(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_1162C(s32 seNo, s16 pitch);
M732_TREE *fn_1_11664(void);
M732_TREE *fn_1_116E4(M732_TREE *tree, s16 del);
void fn_1_11768(void);
ANIMDATA *fn_1_11804(u32 dataNum);
M732_TREE *fn_1_118C4(void);
void fn_1_11944(void);
void fn_1_119E0(u32 *dataNum, s32 num);
ANIMDATA *fn_1_11AD0(u32 dataNum);
void fn_1_11BAC(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M732_TREE *fn_1_11CF4(M732_TREE *tree, s16 del);
M732_TREEPAIR *fn_1_11D70(M732_TREE *tree, u32 *key);
void fn_1_11E98(M732_TREENODE **result, M732_TREE *tree, u32 *key);
void fn_1_11FA4(M732_TREE *tree, M732_TREENODE *node);
void *fn_1_12404(M732_TREE *tree);
void *fn_1_1240C(M732_TREE *tree);
M732_TREE *fn_1_12410(M732_TREE *tree, u8 *comp, u8 *alloc);
M732_TREENODE *fn_1_12450(M732_TREE *tree, M732_TREENODE *parent, u8 left, u8 leftmost, M732_TREEPAIR *pair);
void fn_1_125B8(M732_TREENODE *x, M732_TREENODE *root);
void fn_1_129F8(M732_TREENODE *x, M732_TREENODE **root);
void fn_1_12AC0(M732_TREENODE *x, M732_TREENODE **root);
M732_TREE *fn_1_12B88(M732_TREE *tree, s16 del);
void fn_1_12BE4(void *alloc);
void fn_1_12BE8(M732_TREE *tree);
void fn_1_12BEC(void *alloc, M732_TREENODE *node, s32 num);
void fn_1_12C14(void *alloc, void *pair);
void *fn_1_12C18(s32 size);
void fn_1_12C9C(void);
asm s32 fn_1_12D68(register void *ptmf);
asm s32 fn_1_12D98(register void *a, register void *b);
asm void fn_1_12DD4(void);
asm void fn_1_12E08(void);
asm void fn_1_12E3C(void);
asm void fn_1_12E64(void);
asm void *fn_1_12E8C(register s32 offset, register void *src, register void *dst);
void *fn_1_12EB0(u32 size);
void *fn_1_12F30(u32 size);
void fn_1_12FB0(void *ptr);
void fn_1_13014(void *ptr);
void *fn_1_13078(M732_MEMMAN *man, M732_MEMBLOCK *block, s32 size);
M732_MEMMAN *fn_1_1310C(void *buf, s32 size);
void fn_1_1315C(M732_MEMMAN *man, void *ptr);
void fn_1_13240(M732_MEMMAN *man, M732_MEMBLOCK *block);
void fn_1_13284(M732_MEMMAN *man, void *start, s32 size);
void *fn_1_132FC(M732_MEMMAN *man, u32 size);
M732_MEMBLOCK *fn_1_13364(M732_MEMMAN *man, u32 size);
M732_COMPAD *fn_1_133BC(M732_COMPAD *pad, u16 camBit, float dir);
M732_COMPAD *fn_1_13450(M732_COMPAD *pad, s16 del);
void fn_1_1349C(M732_COMPAD *pad, float dir);
void fn_1_13504(M732_COMPAD *pad, u32 btn);
void fn_1_13514(M732_COMPAD *pad, u32 btn);
void fn_1_13524(M732_COMPAD *pad);
void fn_1_13534(M732_COMPAD *pad);
void fn_1_13544(M732_COMPAD *pad);
void fn_1_13554(M732_COMPAD *pad, HuVecF *dir, float rate);
void fn_1_13784(M732_COMPAD *pad, MGPLAYER *player);
void fn_1_13920(M732_COMPAD *pad);
void fn_1_1396C(M732_WRAPANGLE *a, float x);
float fn_1_139A8(M732_WRAPANGLE *a, float x);
void fn_1_139E4(M732_WRAPANGLE *a, float x, double rate);
float fn_1_13A58(M732_WRAPANGLE *a, float x);
float fn_1_13AF4(M732_WRAPANGLE *a);
M732_WRAPANGLE *fn_1_13AFC(M732_WRAPANGLE *a, float lo, float hi, float x);
float fn_1_13C60(M732_WRAPANGLE *a, float from, float to);
void fn_1_13E78(M732_CAMERA *cam, float pitch, float yaw);
void fn_1_13F3C(M732_CAMERA *cam, float pitch);
void fn_1_14194(M732_CAMERA *cam, float roll);
void fn_1_14200(M732_CAMERA *cam);
void fn_1_1425C(M732_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_14304(M732_CAMERA *cam, Mtx out);
void fn_1_14358(M732_CAMERA *cam, HuVecF *ofs);
void fn_1_143C0(M732_CAMERA *cam, HuVecF *ofs);
void fn_1_14414(M732_CAMERA *cam);
void fn_1_144A8(M732_CAMERA *cam, HuVecF *pos);
void fn_1_14514(M732_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_145CC(M732_CAMERA *cam, u16 bit);
void fn_1_1460C(M732_CAMERA *cam, u16 bit);
void fn_1_1464C(M732_CAMERA *cam);
float fn_1_14684(M732_CAMERA *cam, M732_FITVIEW *view, M732_VECTOR *targets);
M732_CAMFIT *fn_1_14750(M732_CAMFIT *fit, s16 del);
M732_VECTOR *fn_1_1481C(M732_VECTOR *vec, s16 del);
M732_VECTOR *fn_1_148B0(M732_VECTOR *vec, s16 del);
float fn_1_1493C(M732_CAMERA *cam, M732_FITVIEW *view, M732_FITTARGET *target);
M732_VECTOR *fn_1_14A78(M732_VECTOR *vec, s16 del);
M732_VECTOR *fn_1_14B0C(M732_VECTOR *vec, s16 del);
void fn_1_14B98(M732_CAMFIT *fit, M732_CAMERA *cam, M732_FITVIEW *view, M732_VECTOR *targets);
s32 fn_1_14C28(M732_CAMFIT *fit, M732_CAMERA *cam, M732_VECTOR *targets);
void fn_1_14DF0(M732_CAMFIT *fit, M732_FITVIEW *view);
void fn_1_14F90(M732_CAMFIT *fit);
void fn_1_15268(M732_CAMFIT *fit);
void fn_1_1533C(M732_CAMFIT *fit, M732_FITVIEW *view);
void fn_1_1564C(M732_CAMFIT *fit, M732_CAMERA *cam);
void fn_1_15714(M732_FITVIEW *view);
void fn_1_157A8(M732_FITVIEW *view, u16 bit);
void fn_1_15820(M732_FITVIEW *view, u16 bit);
M732_VECTOR *fn_1_15878(M732_VECTOR *vec, s16 del);
M732_VECTOR *fn_1_158D8(M732_VECTOR *vec, s16 del);
void fn_1_15930(M732_VECTOR *vec, s32 num, void *value);
void fn_1_15A28(M732_VECTOR *vec, u32 num);
void fn_1_15B5C(M732_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void fn_1_16150(M732_VECTOR *vec, u32 num);
void fn_1_16374(M732_VECTOR *vec);
void *fn_1_163D0(M732_VECTOR *vec, s16 del);
M732_CAMMOTION *fn_1_16474(M732_CAMMOTION *cam, u32 dataNum, u16 camBit);
M732_CAMMOTION *fn_1_1650C(M732_CAMMOTION *cam, s16 del);
void fn_1_1659C(M732_CAMMOTION *cam, u16 camBit);
void fn_1_16628(M732_CAMMOTION *cam, u16 camBit);
void fn_1_16684(M732_CAMMOTION *cam);
u8 fn_1_166D8(M732_CAMMOTION *cam);
float fn_1_1670C(M732_CAMMOTION *cam);
void fn_1_16784(M732_CAMMOTION *cam);
void fn_1_167E4(M732_LISTENER *listener);
M732_CAMMOTION *fn_1_167EC(M732_LISTENER *listener, s16 del);
M732_MODEL *fn_1_167F4(M732_MODEL *model, s16 del);
M732_CHARMODEL *fn_1_1684C(M732_CHARMODEL *chr, s32 charNo, s32 type);
M732_VECTOR *fn_1_168D8(M732_VECTOR *vec, s16 del);
M732_VECTOR *fn_1_16938(M732_VECTOR *vec, s16 del);
M732_CHARMODEL *fn_1_16990(M732_CHARMODEL *chr);
M732_CHARMODEL *fn_1_169E8(M732_CHARMODEL *chr, s16 del);
void fn_1_16AFC(M732_CHARMODEL *chr, s16 id, s32 charNo);
void fn_1_16B40(M732_CHARMODEL *chr, u32 dataNum);
void fn_1_16BD0(M732_CHARMODEL *chr, u32 *dataNum, s32 num);
void fn_1_16C88(M732_CHARMODEL *chr, u32 dataNum, u32 attr);
void fn_1_16D58(M732_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr);
void fn_1_16E48(M732_CHARMODEL *chr, u32 dataNum, u16 attr);
void fn_1_16E84(M732_CHARMODEL *chr, float time);
float fn_1_16EC0(M732_CHARMODEL *chr);
float fn_1_16F2C(M732_CHARMODEL *chr);
u8 fn_1_16F60(M732_CHARMODEL *chr);
u32 fn_1_16FA4(M732_CHARMODEL *chr);
void fn_1_16FE0(M732_CHARMODEL *chr, u32 dataNum);
void fn_1_17034(M732_CHARMODEL *chr);
void fn_1_1707C(M732_CHARMODEL *chr);
u8 fn_1_170C4(M732_CHARMOT *entry, u32 dataNum);
s16 fn_1_170D8(M732_CHARMODEL *chr, u32 dataNum);
void fn_1_1726C(M732_CHARMOT *begin, M732_CHARMOT *end, M732_CHARMOTFUNC *func);
void fn_1_172E4(M732_VECTOR *vec, M732_CHARMOT *pos, s32 num, M732_CHARMOT *value);
void *fn_1_1791C(M732_VECTOR *vec, s16 del);
void fn_1_179A8(M732_VECTOR *vec);
void fn_1_17A04(void);
void fn_1_17A08(void);
M732_DEBUGCAM *fn_1_17A0C(M732_DEBUGCAM *dbg);
void fn_1_17A70(M732_DEBUGCAM *dbg, s32 a, s32 b);
M732_CAMERA *fn_1_17A74(M732_CAMERA *dst, M732_CAMERA *src);
M732_BROADCASTER *fn_1_17AD4(M732_BROADCASTER *bc);
M732_EVQUEUE *fn_1_17B8C(M732_EVQUEUE *queue, s16 del);
M732_EVQUEUE *fn_1_17BF4(M732_EVQUEUE *queue, s16 del);
M732_VECTOR *fn_1_17C54(M732_VECTOR *vec, s16 del);
M732_TREE *fn_1_17CAC(M732_TREE *map, s16 del);
M732_BROADCASTER *fn_1_17D30(M732_BROADCASTER *bc, s16 del);
void fn_1_17DFC(M732_TREE *map, s32 ch, void *value);
M732_CHPAIR *fn_1_17FA8(M732_CHPAIR *pair, s16 del);
M732_CHPAIR *fn_1_1803C(M732_CHPAIR *pair, s16 del);
void fn_1_180D0(M732_TREE *map, void *value);
void *fn_1_18160(void *owner);
void *fn_1_18234(void *owner, s16 del);
void fn_1_18338(void);
void fn_1_18408(M732_BROADCASTER *bc, M732_EVMSG *msg);
u8 fn_1_185D0(M732_EVRECV *recv, M732_EVMSG *msg);
void fn_1_18610(M732_EVMSG *msg, float delay);
M732_EVRECV *fn_1_1888C(M732_EVRECV *recv);
M732_EVRECV *fn_1_188A8(M732_EVRECV *recv, s16 del);
void fn_1_18994(M732_EVRECV *recv, s32 ch);
void fn_1_189E8(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_18CAC(s32 ch, s32 p1, float delay);
M732_TREE *fn_1_18F64(M732_TREE *map, s16 del);
M732_SET *fn_1_18FE0(M732_SET *set, s16 del);
u8 fn_1_1905C(M732_SET *set, void **value);
void fn_1_190F8(M732_CHNODE **result, M732_TREE *map, s32 *ch);
void fn_1_19204(M732_TREENODE **it);
void fn_1_192BC(M732_TREE *map, M732_CHNODE *node);
void *fn_1_19A84(void *tree);
void *fn_1_19A8C(void *tree);
void *fn_1_19A90(void *tree);
void *fn_1_19A98(void *tree);
void fn_1_19A9C(M732_INSRESULT *result, M732_TREE *map, void *pair);
void *fn_1_19BF0(M732_TREE *map, u8 *comp, u8 *alloc);
void fn_1_19C30(M732_SET *set, M732_TREENODE *node);
void fn_1_1A090(M732_INSRESULT *result, M732_SET *set, void **value);
M732_SET *fn_1_1A1CC(M732_SET *dst, M732_SET *src);
void *fn_1_1A2D0(M732_SET *set, u8 *comp, u8 *alloc);
void fn_1_1A310(M732_TREENODE **result, M732_SET *set, void **value);
M732_CHNODE *fn_1_1A3F8(M732_TREE *map, M732_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M732_TREENODE *fn_1_1A538(M732_SET *set, M732_TREENODE *parent, u8 left, u8 leftmost, void **value);
M732_TREENODE *fn_1_1A684(M732_SET *set, M732_TREENODE *src);
void fn_1_1AD74(u32 *parentColor, u8 red);
void fn_1_1ADA0(M732_TREENODE *node, u8 red);
u8 fn_1_1ADCC(M732_TREENODE *node);
void fn_1_1ADFC(u32 *parentColor, M732_TREENODE *parent);
void fn_1_1AE10(M732_SET *set, M732_TREENODE **it);
void fn_1_1AF4C(M732_TREENODE *z, M732_TREENODE *root);
void *fn_1_1BD2C(void *pair, s32 ch, M732_SET *set);
M732_SET *fn_1_1BD84(M732_SET *set, s16 del);
void *fn_1_1BE08(void *owner, s16 del);
float fn_1_1BE64(float frames);
void fn_1_1BE7C(void *alloc);
void fn_1_1BE80(void *alloc);
void fn_1_1BE84(void *alloc);
void fn_1_1BE88(void *alloc);
void fn_1_1BE8C(void *alloc);
void fn_1_1BE90(void *alloc, void *ptr);
void fn_1_1BEB8(void *alloc);
void fn_1_1BEBC(void *alloc, void *ptr);
void fn_1_1BEE4(void *alloc, void *pair);
void fn_1_1BF10(void *alloc, M732_CHPAIR *dst, M732_CHPAIR *src);
void *fn_1_1BF64(M732_CHPAIR *dst, M732_CHPAIR *src);
M732_SET *fn_1_1BFB0(M732_SET *dst, M732_SET *src);
void fn_1_1BFEC(void *alloc, u32 *ptr, u32 *value);
void *fn_1_1C020(void *alloc, u32 num);
void *fn_1_1C084(M732_VECTOR *vec, s16 del);
void fn_1_1C110(M732_VECTOR *vec);
void fn_1_1C16C(M732_VECTOR *vec, M732_EVENT *first, M732_EVENT *last, u8 *alloc);
void fn_1_1C2EC(M732_VECTOR *vec, M732_EVENT *pos, s32 num, M732_EVENT *value);
void fn_1_1C9F0(M732_EVQUEUE *queue);
void fn_1_1CA74(M732_EVQUEUE *queue, M732_EVENT *event);
M732_EVQUEUE *fn_1_1CB08(M732_EVQUEUE *queue, u8 *comp, M732_VECTOR *src);
void fn_1_1CBEC(M732_EVENT *first, M732_EVENT *last, u8 *comp);
void fn_1_1CD14(M732_EVENT *first, M732_EVENT *last, u8 *comp);
void fn_1_1CE38(M732_EVENT *first, M732_EVENT *last, u8 *comp);
void fn_1_1CFC0(M732_EVENT *first, s32 len, s32 hole, M732_EVENT *value, u8 *comp);
void *fn_1_1D0AC(void *a, void *b);
void fn_1_1D0B4(char *msg);
M732_EVDISPATCH *fn_1_1D0F0(M732_EVDISPATCH *disp, s32 ch);
M732_EVDISPATCH *fn_1_1D184(M732_EVDISPATCH *disp, s16 del);
void fn_1_1D2C4(M732_EVDISPATCH *disp, M732_EVHANDLER *handler, s32 key);
void fn_1_1D32C(M732_EVDISPATCH *disp, M732_EVMSG *msg);
M732_TREE **fn_1_1D3D4(M732_TREE **owner, s16 del);
M732_TREE *fn_1_1D474(M732_TREE *tree, s16 del);
void fn_1_1D4F8(void *alloc, M732_TREENODE *node);
void fn_1_1D520(void *alloc, M732_TREEPAIR *pair);
M732_TREE *fn_1_1D524(M732_TREE *tree, s16 del);
M732_TREENODE **fn_1_1D5A0(M732_TREENODE **result, M732_TREE *tree, s32 *key);
M732_TREENODE **fn_1_1D638(M732_TREENODE **result, M732_TREE *tree, s32 *key);
void fn_1_1D6D0(M732_TREE *tree, M732_TREENODE *node);
void *fn_1_1DB30(M732_TREE *tree);
void *fn_1_1DB38(M732_TREE *tree);
M732_TREENODE **fn_1_1DB3C(M732_TREENODE **result, M732_TREE *tree, M732_TREEPAIR *pair);
M732_TREE *fn_1_1DC10(M732_TREE *tree, u8 *comp, u8 *alloc);
M732_TREENODE *fn_1_1DC50(M732_TREE *tree, M732_TREENODE *parent, u8 left, u8 leftmost, M732_TREEPAIR *pair);
void fn_1_1DDB8(void *alloc);
void fn_1_1DDBC(void *alloc);
M732_LISTENER *fn_1_1DDC0(M732_LISTENER *obj, s32 eventId);
M732_LISTENER *fn_1_1DE44(M732_LISTENER *obj, s16 del);
M732_LISTENER *fn_1_1DE9C(M732_LISTENER *obj, s16 del);
M732_GOBJMAN *fn_1_1DF08(M732_GOBJMAN *man);
M732_TREE *fn_1_1DF94(M732_TREE *map, s16 del);
M732_GOBJMAN *fn_1_1E018(M732_GOBJMAN *man, s16 del);
void fn_1_1E244(M732_GOBJMAN *man, M732_LISTENER *obj);
void fn_1_1E32C(M732_LINKNODE *node);
void fn_1_1E360(M732_GOBJMAN *man, M732_TREEPAIR *pair);
void fn_1_1E4CC(void);
void fn_1_1E67C(s32 id, void (*func)(void));
void fn_1_1E784(s32 id, void (*func)(void));
M732_LINKNODE *fn_1_1E88C(s32 id);
s32 fn_1_1E918(s32 id);
void fn_1_1EA0C(s32 id, M732_VECTOR *out);
M732_TREE *fn_1_1EB3C(M732_TREE *map, s16 del);
M732_TREE *fn_1_1EBB8(M732_TREE *map, s16 del);
M732_TREE *fn_1_1EC3C(M732_TREE *map, s16 del);
void fn_1_1ECB8(M732_TREENODE **result, M732_TREE *map, s32 *key);
M732_TREEPAIR *fn_1_1EDC4(M732_TREE *map, s32 *key);
u8 fn_1_1EEEC(M732_TREE *map, s32 *key);
void fn_1_1F030(M732_TREENODE **result, M732_TREE *map, s32 *key);
void fn_1_1F13C(M732_TREE *map, M732_TREENODE *node);
void *fn_1_1F59C(void *tree);
void *fn_1_1F5A4(void *tree);
void fn_1_1F5A8(M732_INSRESULT *result, M732_TREE *map, M732_TREEPAIR *pair);
void fn_1_1F6FC(M732_TREE *map, u8 *comp, u8 *alloc);
void fn_1_1F73C(M732_TREE *map, M732_TREENODE *node);
void *fn_1_1FB9C(void *tree);
void *fn_1_1FBA4(void *tree);
void fn_1_1FBA8(M732_INSRESULT *result, M732_TREE *map, M732_TREEPAIR *pair);
void fn_1_1FCFC(M732_TREE *map, u8 *comp, u8 *alloc);
M732_TREENODE *fn_1_1FD3C(M732_TREE *map, M732_TREENODE *parent, u8 left, u8 leftmost, M732_TREEPAIR *pair);
M732_TREENODE *fn_1_1FEA4(M732_TREE *map, M732_TREENODE *parent, u8 left, u8 leftmost, M732_TREEPAIR *pair);
void fn_1_2000C(M732_TREE *map, M732_TREENODE **it);
void *fn_1_20148(void *obj, s16 del);
void fn_1_201A4(M732_LINKNODE *list, void (*func)(M732_LINKNODE *));
M732_LINKNODE *fn_1_20294(M732_LINKNODE *node, s16 del);
void fn_1_202EC(void *alloc);
void fn_1_202F0(void *alloc);
void fn_1_202F4(void *alloc);
void fn_1_202F8(void *alloc);
void fn_1_202FC(void *alloc, void *ptr);
void fn_1_20324(void *alloc);
void fn_1_20328(void *alloc, void *ptr);
void fn_1_20350(void *alloc);
M732_HOOKOBJ *fn_1_20354(M732_HOOKOBJ *obj);
M732_HOOKOBJ *fn_1_203A8(M732_HOOKOBJ *obj, s16 del);
void fn_1_2041C(HU3D_MODEL *model, Mtx *mtx);
void fn_1_20460(M732_LINKNODE *node);
M732_LINKNODE *fn_1_2046C(M732_LINKNODE *node, s16 del);
void fn_1_204D0(M732_LINKNODE *node);
void fn_1_204F4(M732_LINKNODE *node, M732_LINKNODE *head);
void fn_1_20524(M732_LINKNODE *node, M732_LINKNODE *head);
void fn_1_20554(M732_LINKNODE *src, M732_LINKNODE *dst);
void fn_1_205DC(M732_LINKNODE *list, u8 (*comp)(M732_LINKNODE *, M732_LINKNODE *));
M732_LINKNODE *fn_1_20694(u8 (*comp)(M732_LINKNODE *, M732_LINKNODE *), M732_LINKNODE *list);
M732_LINKNODE *fn_1_20D3C(M732_LINKNODE **list);
M732_LINKNODE *fn_1_20D90(u8 (*comp)(M732_LINKNODE *, M732_LINKNODE *), M732_LINKNODE *a, M732_LINKNODE *b);
M732_MGCORE *fn_1_20E3C(M732_MGCORE *core);
M732_MGCORE *fn_1_20EC0(M732_MGCORE *core, s16 del);
void fn_1_20FC8(M732_MGCORE *core, s32 objMax, s32 prio);
void fn_1_2104C(M732_MGCORE *core);
void fn_1_210B4(void);
void fn_1_210C8(OMOBJ *obj);
u8 fn_1_2116C(M732_MGCORE *core);
void fn_1_211D8(OMOBJ *obj);
void fn_1_212D4(s32 player);
BOOL fn_1_21348(s32 player);
void fn_1_213BC(void);
void fn_1_2141C(void);
u8 fn_1_2147C(void);
void fn_1_214F8(void);
void fn_1_216D8(s32 mes);
void fn_1_21758(void);
void fn_1_21784(void);
void fn_1_217B0(void);
void fn_1_217D4(void);
void fn_1_217D8(M732_THREAD *thread);
void fn_1_21838(M732_THREAD *thread);
void *fn_1_21898(void *obj, s16 del);
void fn_1_218F4(void);
void fn_1_21974(M732_MGCORE *core);
void fn_1_21978(M732_MODEL *model);
M732_MODEL *fn_1_219F4(M732_MODEL *model, void *data);
M732_MODEL *fn_1_21A90(M732_MODEL *model, u32 dataNum);
void fn_1_21AD4(M732_MODEL *model, u32 dataNum);
M732_MODEL *fn_1_21B74(M732_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_21C10(s32 type);
M732_MODEL *fn_1_21C7C(M732_MODEL *model, s32 charNo, s32 type);
M732_MODEL *fn_1_21D90(M732_MODEL *model, M732_MODEL *src);
M732_MODEL *fn_1_21E40(M732_MODEL *model, M732_MODEL *src);
void fn_1_21EF4(M732_MODEL *model, s16 id);
void fn_1_21F3C(M732_MODEL *model, u32 attr);
void fn_1_21F74(M732_MODEL *model, u32 attr);
u32 fn_1_21FAC(M732_MODEL *model);
void fn_1_21FE0(M732_MODEL *model, M732_XFORMOBJ *obj);
void fn_1_2205C(M732_MODEL *model, HuVecF *pos);
void fn_1_220A4(M732_MODEL *model, HuVecF *pos);
void fn_1_220EC(M732_MODEL *model, HuVecF *rot);
void fn_1_22134(M732_MODEL *model, HuVecF *rot);
void fn_1_2217C(M732_MODEL *model, float rotY);
float fn_1_221CC(M732_MODEL *model);
void fn_1_22208(M732_MODEL *model, HuVecF *scale);
void fn_1_22250(M732_MODEL *model, float scale);
void fn_1_22298(M732_MODEL *model, float tpLvl);
void fn_1_222D0(M732_MODEL *model, s16 layer);
void fn_1_22308(M732_MODEL *model, u16 camBit);
u8 fn_1_22340(M732_MODEL *model, u16 camBit);
s16 fn_1_2238C(M732_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
void fn_1_223F4(M732_MODEL *model, u8 dynamic);
void fn_1_22438(M732_MODEL *model, HuVecF *amb);
void fn_1_2247C(M732_MODEL *model, void *hookData);
MtxPtr fn_1_2249C(M732_MODEL *model);
void fn_1_224BC(M732_MODEL *model, Mtx mtx);
void fn_1_22524(M732_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_22568(M732_MODEL *model, char *objName);
void fn_1_225B4(M732_MODEL *model, M732_VECTOR *out);
void fn_1_22660(M732_MODEL *model, M732_VECTOR *out, char *exclude);
M732_VECTOR *fn_1_226F8(M732_VECTOR *vec, s16 del);
M732_VECTOR *fn_1_2278C(M732_VECTOR *vec, s16 del);
void fn_1_22818(M732_MODEL *model, M732_VECTOR *out, M732_VECTOR *exclude);
void fn_1_22994(M732_MODEL *model);
void fn_1_229C4(M732_MODEL *model, char *objName);
void fn_1_22A28(M732_MODEL *model, char *objName);
void fn_1_22A8C(M732_MODEL *model);
void fn_1_22ABC(M732_MODEL *model);
void fn_1_22AEC(M732_MODEL *model, char *objName);
void fn_1_22B24(M732_MODEL *model);
void fn_1_22B54(M732_MODEL *model, char *objName);
void fn_1_22BB8(M732_MODEL *model, char *objName);
void fn_1_22C18(M732_MODEL *model, char *objName);
void fn_1_22C78(M732_MODEL *model, char *objName);
void fn_1_22D0C(M732_MODEL *model, char *objName);
void fn_1_22DA0(M732_MODEL *model, char *objName, HuVecF *pos);
void fn_1_22DF0(M732_MODEL *model, float time);
void fn_1_22E28(M732_MODEL *model, float time);
void fn_1_22E60(M732_MODEL *model, float time);
void fn_1_22E98(M732_MODEL *model, float start, float end);
float fn_1_22F10(M732_MODEL *model);
float fn_1_22F94(M732_MODEL *model);
float fn_1_22FC8(M732_MODEL *model);
float fn_1_22FFC(M732_MODEL *model);
float fn_1_23030(M732_MODEL *model);
float fn_1_23064(M732_MODEL *model);
void fn_1_23098(M732_MODEL *model, float speed, u8 perSecond);
void fn_1_231A0(M732_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_23240(M732_MODEL *model);
u8 fn_1_232A8(M732_MODEL *model);
u8 fn_1_233D0(M732_MODEL *model);
void fn_1_23414(M732_MODEL *model);
void fn_1_23444(M732_MODEL *model);
void fn_1_23474(M732_MODEL *model, char *objName, u32 attr);
void fn_1_234B4(M732_MODEL *model, char *objName, s16 hookId);
void fn_1_234F4(M732_MODEL *model);
void fn_1_23524(M732_MODEL *model, char *objName, s16 id);
void fn_1_23578(void);
void fn_1_2358C(void);
M732_MOTMODEL *fn_1_235A0(M732_MOTMODEL *mm, u32 dataNum);
M732_VECTOR *fn_1_2360C(M732_VECTOR *vec, s16 del);
M732_VECTOR *fn_1_2366C(M732_VECTOR *vec, s16 del);
M732_MOTMODEL *fn_1_236C4(M732_MOTMODEL *mm, M732_MODEL *src);
M732_MOTMODEL *fn_1_23730(M732_MOTMODEL *mm, s16 del);
void fn_1_237BC(M732_MOTMODEL *mm, u32 dataNum);
void fn_1_23858(M732_MOTMODEL *mm, u32 *list, s32 num);
void fn_1_2391C(M732_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_23A10(M732_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr);
void fn_1_23B24(M732_MOTMODEL *mm, u32 dataNum);
void fn_1_23B9C(M732_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_23C6C(M732_MOTMODEL *mm, u32 dataNum, u16 attr);
u8 fn_1_23CA8(M732_MOTMODEL *mm);
u8 fn_1_23CEC(M732_MOTENT *ent, u32 dataNum);
s16 fn_1_23D00(M732_MOTMODEL *mm, u32 dataNum);
void fn_1_23E7C(M732_VECTOR *vec, M732_MOTENT *pos, u32 num, M732_MOTENT *value);
void *fn_1_244B4(M732_VECTOR *vec, s16 del);
void fn_1_24540(M732_VECTOR *vec);
void fn_1_2459C(M732_MT *mt, u32 seed);
void fn_1_24610(M732_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_247D4(M732_MT *mt);
s32 fn_1_24960(M732_MT *mt);
float fn_1_24AF8(M732_MT *mt);
float fn_1_24CBC(M732_MT *mt);
float fn_1_24E80(M732_MT *mt);
double fn_1_25054(M732_MT *mt);
float fn_1_253CC(M732_MT *mt);
M732_PLAYER *fn_1_2559C(M732_PLAYER *player, s32 playerNo, s32 type);
M732_PLAYER *fn_1_25604(M732_PLAYER *player, s16 del);
void fn_1_2565C(M732_PLAYER *player, s32 playerNo);
s32 fn_1_25664(M732_PLAYER *player);
s16 fn_1_256CC(M732_PLAYER *player);
s16 fn_1_256E8(M732_PLAYER *player);
u8 fn_1_25704(M732_PLAYER *player);
s16 fn_1_25730(M732_PLAYER *player);
void fn_1_2574C(M732_PLAYER *player, s32 kind, s16 time);
BOOL fn_1_2581C(void);
u16 fn_1_259D4(M732_PLAYER *player);
u16 fn_1_25A84(M732_PLAYER *player);
u16 fn_1_25B34(M732_PLAYER *player);
float fn_1_25BE4(M732_PLAYER *player);
float fn_1_25CAC(M732_PLAYER *player);
float fn_1_25D74(M732_PLAYER *player);
float fn_1_25E3C(M732_PLAYER *player);
float fn_1_25F04(M732_PLAYER *player);
float fn_1_25FCC(M732_PLAYER *player);
u8 fn_1_26094(M732_PLAYER *player);
u8 fn_1_26140(M732_PLAYER *player);
u8 fn_1_261EC(M732_PLAYER *player);
u16 fn_1_26298(M732_PLAYER *player);
u16 fn_1_26344(M732_PLAYER *player);
float fn_1_263F0(M732_PLAYER *player);
void fn_1_26440(u8 on);
void fn_1_26450(M732_VECTOR *vec, u32 num, u16 *value);
void fn_1_2654C(u32 seed);
s32 fn_1_2657C(void);
s32 fn_1_265A4(s32 max);
float fn_1_26600(void);
float fn_1_26628(float max);
float fn_1_26660(float min, float max);
void fn_1_266B0(void);
/* game.c: erase one entry from a string vector, returning the next */
char **fn_1_91E4(M732_VECTOR *vec, char **pos);

void fn_1_271C4(void);
s32 fn_1_271C8(void);
M732_THREAD *fn_1_271EC(M732_THREAD *th, u32 stackSize);
M732_THREAD *fn_1_27268(M732_THREAD *th, s16 del);
u8 fn_1_272CC(M732_THREAD *th);
s32 fn_1_27314(M732_THREAD *th, s32 value);
s32 fn_1_27398(M732_THREAD *th, s32 value);
void *fn_1_273F8(void *arg);
M732_OSTHREAD *fn_1_27454(M732_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M732_OSTHREAD *fn_1_274DC(M732_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_27558(M732_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M732_OSTHREAD *fn_1_2761C(M732_OSTHREAD *th, s16 del);
u32 fn_1_27734(M732_OSTHREAD *th);
BOOL fn_1_277D4(u32 *stack, s32 mode);
void fn_1_27848(u32 *stack, u32 words);
M732_TIMER *fn_1_27894(M732_TIMER *timer, s32 type);
M732_TIMER *fn_1_2792C(M732_TIMER *timer, s16 del);
void fn_1_27980(M732_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime);
s32 fn_1_279C8(M732_TIMER *timer);
void fn_1_279F8(M732_TIMER *timer, float x, float y);
void fn_1_27A38(M732_TIMER *timer, s32 x, s32 y);
void fn_1_27AE8(M732_TIMER *timer, float *x, float *y);
void fn_1_27B28(M732_TIMER *timer, s32 offType);
void fn_1_27BAC(M732_TIMER *timer);
void fn_1_27BDC(M732_TIMER *timer);
void fn_1_27C08(M732_TIMER *timer);
void fn_1_27C38(M732_TIMER *timer);
u8 fn_1_27C74(M732_TIMER *timer);
void fn_1_27CB4(M732_TIMER *timer, s32 recordTime);
void fn_1_27D00(M732_TIMER *timer, u8 r, u8 g, u8 b);
#endif
