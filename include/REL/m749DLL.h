#ifndef M749DLL_H
#define M749DLL_H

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
typedef struct M749_WRAPANGLE_s {
    float min; /* 0x00 */
    float max; /* 0x04 */
    float range; /* 0x08 */
    float value; /* 0x0C */
} M749_WRAPANGLE;

typedef struct M749_COMPAD_s {
    u16 camBit; /* 0x00 */
    M749_WRAPANGLE dir; /* 0x04 */
    float stickX; /* 0x14 */
    float stickY; /* 0x18 */
    u32 btnDown; /* 0x1C */
    u32 btn; /* 0x20 */
} M749_COMPAD;

typedef struct M749_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M749_PANINFO;

typedef struct M749_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M749_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M749_FILE_s {
    u8 data[0x50];
} M749_FILE;
extern M749_FILE __files[];
#define M749_STDERR (&__files[2])
int fprintf(M749_FILE *file, const char *fmt, ...);
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, s32 wrapS, s32 wrapT, s32 filter);

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M749_TREENODE_s {
    struct M749_TREENODE_s *left; /* 0x00 */
    struct M749_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M749_TREENODE;

typedef struct M749_TREE_s {
    u32 size; /* 0x00 */
    M749_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M749_TREENODE *leftmost; /* 0x0C */
} M749_TREE;

typedef struct M749_TREEPAIR_s {
    u32 key;
    void *value;
} M749_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M749_MEMBLOCK_s {
    struct M749_MEMBLOCK_s *next; /* 0x00 */
    struct M749_MEMBLOCK_s *prev; /* 0x04 */
    struct M749_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x10];
} M749_MEMBLOCK;

typedef struct M749_MEMMAN_s {
    M749_MEMBLOCK *freeList; /* 0x00 */
    M749_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M749_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M749_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M749_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M749_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M749_VECTOR;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M749_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M749_FITVIEW;

typedef struct M749_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M749_FITTARGET;

typedef struct M749_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M749_VECTOR pts; /* 0x34: HuVecF */
    M749_VECTOR rad; /* 0x40: float */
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
} M749_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M749_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M749_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M749_SET_s {
    u32 size; /* 0x00 */
    M749_TREENODE *root; /* 0x04: the header node's left */
    M749_TREENODE *leftmost; /* 0x08 */
} M749_SET;

typedef struct M749_CHNODE_s {
    struct M749_CHNODE_s *left; /* 0x00 */
    struct M749_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    s32 ch; /* 0x0C */
    M749_SET set; /* 0x10 */
} M749_CHNODE;

typedef struct M749_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M749_EVMSG;

typedef struct M749_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M749_EVENT;

typedef struct M749_EVQUEUE_s {
    M749_VECTOR events; /* 0x00: M749_EVENT */
    u8 comp; /* 0x0C */
} M749_EVQUEUE;

typedef struct M749_BROADCASTER_s {
    M749_TREE channels; /* 0x00 */
    M749_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M749_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M749_EVRECV_s {
    void **vtbl;
} M749_EVRECV;

/* An event dispatcher (not in m702): handlers registered by the event's first parameter. */
typedef struct M749_EVHANDLER_s {
    void **vtbl; /* vtbl[2] dtor, vtbl[3] OnEvent(self, msg) */
} M749_EVHANDLER;

typedef struct M749_EVDISPATCH_s {
    M749_EVRECV base; /* 0x00 */
    M749_TREE *handlers; /* 0x04 */
} M749_EVDISPATCH;

typedef struct M749_EVFUNC_s {
    u8 (*func)(M749_EVRECV *recv, M749_EVMSG *msg);
    M749_EVMSG *msg;
} M749_EVFUNC;

typedef struct M749_INSRESULT_s {
    void *node;
    u8 inserted;
} M749_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M749_CHPAIR_s {
    s32 ch;
    M749_SET set;
} M749_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M749_DEBUGCAM_s {
    M749_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M749_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M749_LINKNODE_s {
    struct M749_LINKNODE_s *prev; /* 0x00 */
    struct M749_LINKNODE_s *next; /* 0x04 */
} M749_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M749_LISTENER_s {
    M749_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M749_LISTENER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M749_GOBJMAN_s {
    M749_TREE lists; /* 0x00: map<s32, M749_LINKNODE *> */
    M749_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M749_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M749_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (the main object). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M749_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M749_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M749_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M749_MT;

/* sphere.cpp (math.c): a sphere. */
typedef struct M749_SPHERE_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M749_SPHERE;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M749_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} OSSemaphore;
void OSInitSemaphore(OSSemaphore *sem, s32 count);
s32 OSWaitSemaphore(OSSemaphore *sem);
s32 OSSignalSemaphore(OSSemaphore *sem);

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M749_OSTHREAD_s {
    OSThread thread; /* 0x000: 0x310 in this SDK's header, 0x318 in the game's */
    u32 threadPad[2]; /* 0x310 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M749_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M749_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M749_OSTHREAD os; /* 0x008 */
    OSSemaphore sem; /* 0x328 */
    s32 value; /* 0x334 */
} M749_THREAD;

/* timer.cpp: a minigame timer. */
typedef struct M749_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M749_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M749_MODEL_s {
    s16 id; /* 0x00 */
} M749_MODEL;

/* A motion loaded for a model, by data number. */
typedef struct M749_MOTENT_s {
    u32 dataNum; /* 0x00 */
    s16 motId; /* 0x04 */
} M749_MOTENT;

/* A model with the joint motions loaded for it (vector of M749_MOTENT at 0x4). */
typedef struct M749_MOTMODEL_s {
    M749_MODEL model; /* 0x00 */
    M749_VECTOR mots; /* 0x04 */
} M749_MOTMODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M749_HOOKOBJ_s {
    M749_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M749_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's a helper applies it to a model). */
typedef struct M749_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M749_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M749_CAMMOTION_s {
    M749_MODEL model; /* 0x00 */
    M749_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M749_CAMMOTION;

typedef struct M749_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M749_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M749_CHARMODEL_s {
    M749_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M749_VECTOR motions; /* 0x08: M749_CHARMOT */
} M749_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M749_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M749_CHARMODEL chr; /* 0x04 */
} M749_PLAYER;

typedef struct M749_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M749_CHARMOTFUNC;

/* __register_global_object chain entry. */
typedef struct M749_DTORLINK_s {
    struct M749_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M749_DTORLINK;

/* scorebox.cpp (not in m702): a score box sprite group that stays inside its bounds. */
typedef struct M749_SCOREBOX_s {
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
} M749_SCOREBOX;

/* A rotation as a quaternion (x, y, z, w). */
typedef struct M749_QUAT_s {
    float x, y, z, w;
} M749_QUAT;

/* particle.cpp: a Hu3D particle model whose hook calls hook; obj is the object it serves. */
typedef struct M749_PARTICLE_s {
    M749_MODEL model; /* 0x00 */
    u8 pad2[2];
    HU3D_PARTICLE_HOOK hook; /* 0x04 */
    void *obj; /* 0x08 */
} M749_PARTICLE;

/* ---- The game (game.c) ---- */


/* Game functions the library calls (template copies the game file holds). */
double fn_1_5BDC(double sec);
s32 fn_1_5BF0(s32 sec);
void fn_1_4C84(M749_VECTOR *vec, u32 *pos, s32 num, u32 *value);
void fn_1_82C8(M749_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void fn_1_89EC(M749_VECTOR *vec);
void *fn_1_8904(M749_VECTOR *vec, s16 del);
HU3D_CAMERA *fn_1_FA10(u16 mask);
M749_PANINFO *fn_1_FA74(u16 mask);
float fn_1_FAD8(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M749_PANINFO *info);
s32 fn_1_FC2C(float dist);
s16 fn_1_FD20(HuVecF *screen, M749_PANINFO *info);
s32 fn_1_FE10(s32 seNo);
void fn_1_FE38(s32 seNo);
void fn_1_FE60(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_FE8C(void);
void fn_1_FE90(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_FEF0(s32 layout);
s32 fn_1_10318(u16 camMask, HuVecF *pos);
s16 fn_1_1049C(u16 mask, HuVecF *pos);
void fn_1_10734(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_10B14(u16 mask, s32 seId, HuVecF *pos);
void fn_1_10DD4(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_1109C(u16 mask, s32 seId, HuVecF *pos);
void fn_1_11494(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_11894(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_11B64(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_11E24(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_11FC4(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_1215C(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_125A8(s32 seNo, s16 pitch);
M749_TREE *fn_1_125E0(void);
M749_TREE *fn_1_12660(M749_TREE *tree, s16 del);
void fn_1_126E4(void);
ANIMDATA *fn_1_12780(u32 dataNum);
M749_TREE *fn_1_12840(void);
void fn_1_128C0(void);
void fn_1_1295C(u32 *dataNum, s32 num);
ANIMDATA *fn_1_12A4C(u32 dataNum);
void fn_1_12B28(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M749_TREE *fn_1_12C70(M749_TREE *tree, s16 del);
M749_TREEPAIR *fn_1_12CEC(M749_TREE *tree, u32 *key);
void fn_1_12E14(M749_TREENODE **result, M749_TREE *tree, u32 *key);
void fn_1_12F20(M749_TREE *tree, M749_TREENODE *node);
void *fn_1_13380(M749_TREE *tree);
void *fn_1_13388(M749_TREE *tree);
M749_TREE *fn_1_1338C(M749_TREE *tree, u8 *comp, u8 *alloc);
M749_TREENODE *fn_1_133CC(M749_TREE *tree, M749_TREENODE *parent, u8 left, u8 leftmost, M749_TREEPAIR *pair);
void fn_1_13534(M749_TREENODE *x, M749_TREENODE *root);
void fn_1_13974(M749_TREENODE *x, M749_TREENODE **root);
void fn_1_13A3C(M749_TREENODE *x, M749_TREENODE **root);
M749_TREE *fn_1_13B04(M749_TREE *tree, s16 del);
void fn_1_13B60(void *alloc);
void fn_1_13B64(M749_TREE *tree);
void fn_1_13B68(void *alloc, M749_TREENODE *node, s32 num);
void fn_1_13B90(void *alloc, void *pair);
void *fn_1_13B94(s32 size);
void fn_1_13C18(void);
asm s32 fn_1_13CE4(register void *ptmf);
asm s32 fn_1_13D14(register void *a, register void *b);
asm void fn_1_13D50(void);
asm void fn_1_13D84(void);
asm void fn_1_13DB8(void);
asm void fn_1_13DE0(void);
asm void *fn_1_13E08(register s32 offset, register void *src, register void *dst);
void *fn_1_13E2C(u32 size);
void *fn_1_13EAC(u32 size);
void fn_1_13F2C(void *ptr);
void fn_1_13F90(void *ptr);
void *fn_1_13FF4(M749_MEMMAN *man, M749_MEMBLOCK *block, s32 size);
M749_MEMMAN *fn_1_14088(void *buf, s32 size);
void fn_1_140D8(M749_MEMMAN *man, void *ptr);
void fn_1_141BC(M749_MEMMAN *man, M749_MEMBLOCK *block);
void fn_1_14200(M749_MEMMAN *man, void *start, s32 size);
void *fn_1_14278(M749_MEMMAN *man, u32 size);
M749_MEMBLOCK *fn_1_142E0(M749_MEMMAN *man, u32 size);
void fn_1_14338(M749_CAMERA *cam, float pitch, float yaw);
void fn_1_143FC(M749_CAMERA *cam, float pitch);
void fn_1_14654(M749_CAMERA *cam, float roll);
void fn_1_146C0(M749_CAMERA *cam);
void fn_1_1471C(M749_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_147C4(M749_CAMERA *cam, Mtx out);
void fn_1_14818(M749_CAMERA *cam, HuVecF *ofs);
void fn_1_14880(M749_CAMERA *cam, HuVecF *ofs);
void fn_1_148D4(M749_CAMERA *cam);
void fn_1_14968(M749_CAMERA *cam, HuVecF *pos);
void fn_1_149D4(M749_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_14A8C(M749_CAMERA *cam, u16 bit);
void fn_1_14ACC(M749_CAMERA *cam, u16 bit);
void fn_1_14B0C(M749_CAMERA *cam);
float fn_1_14B44(M749_CAMERA *cam, M749_FITVIEW *view, M749_VECTOR *targets);
M749_CAMFIT *fn_1_14C10(M749_CAMFIT *fit, s16 del);
M749_VECTOR *fn_1_14CDC(M749_VECTOR *vec, s16 del);
M749_VECTOR *fn_1_14D70(M749_VECTOR *vec, s16 del);
float fn_1_14DFC(M749_CAMERA *cam, M749_FITVIEW *view, M749_FITTARGET *target);
M749_VECTOR *fn_1_14F38(M749_VECTOR *vec, s16 del);
M749_VECTOR *fn_1_14FCC(M749_VECTOR *vec, s16 del);
void fn_1_15058(M749_CAMFIT *fit, M749_CAMERA *cam, M749_FITVIEW *view, M749_VECTOR *targets);
s32 fn_1_150E8(M749_CAMFIT *fit, M749_CAMERA *cam, M749_VECTOR *targets);
void fn_1_152B0(M749_CAMFIT *fit, M749_FITVIEW *view);
void fn_1_15450(M749_CAMFIT *fit);
void fn_1_15728(M749_CAMFIT *fit);
void fn_1_157FC(M749_CAMFIT *fit, M749_FITVIEW *view);
void fn_1_15B0C(M749_CAMFIT *fit, M749_CAMERA *cam);
void fn_1_15BD4(M749_FITVIEW *view);
void fn_1_15C68(M749_FITVIEW *view, u16 bit);
void fn_1_15CE0(M749_FITVIEW *view, u16 bit);
void fn_1_15D38(M749_VECTOR *vec, s32 num, void *value);
void fn_1_15E30(M749_VECTOR *vec, u32 num);
void fn_1_15F64(M749_VECTOR *vec, u32 num);
M749_CHARMODEL *fn_1_16188(M749_CHARMODEL *chr, s32 charNo, s32 type);
M749_VECTOR *fn_1_16214(M749_VECTOR *vec, s16 del);
M749_VECTOR *fn_1_16274(M749_VECTOR *vec, s16 del);
M749_CHARMODEL *fn_1_162CC(M749_CHARMODEL *chr);
M749_CHARMODEL *fn_1_16324(M749_CHARMODEL *chr, s16 del);
void fn_1_16438(M749_CHARMODEL *chr, s16 id, s32 charNo);
void fn_1_1647C(M749_CHARMODEL *chr, u32 dataNum);
void fn_1_1650C(M749_CHARMODEL *chr, u32 *dataNum, s32 num);
void fn_1_165C4(M749_CHARMODEL *chr, u32 dataNum, u32 attr);
void fn_1_16694(M749_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr);
void fn_1_16784(M749_CHARMODEL *chr, u32 dataNum, u16 attr);
void fn_1_167C0(M749_CHARMODEL *chr, float time);
float fn_1_167FC(M749_CHARMODEL *chr);
float fn_1_16868(M749_CHARMODEL *chr);
u8 fn_1_1689C(M749_CHARMODEL *chr);
u32 fn_1_168E0(M749_CHARMODEL *chr);
void fn_1_1691C(M749_CHARMODEL *chr, u32 dataNum);
void fn_1_16970(M749_CHARMODEL *chr);
void fn_1_169B8(M749_CHARMODEL *chr);
u8 fn_1_16A00(M749_CHARMOT *entry, u32 dataNum);
s16 fn_1_16A14(M749_CHARMODEL *chr, u32 dataNum);
void fn_1_16BA8(M749_CHARMOT *begin, M749_CHARMOT *end, M749_CHARMOTFUNC *func);
void fn_1_16C20(M749_VECTOR *vec, M749_CHARMOT *pos, s32 num, M749_CHARMOT *value);
void *fn_1_17258(M749_VECTOR *vec, s16 del);
void fn_1_172E4(M749_VECTOR *vec);
M749_BROADCASTER *fn_1_17340(M749_BROADCASTER *bc);
M749_EVQUEUE *fn_1_173F8(M749_EVQUEUE *queue, s16 del);
M749_EVQUEUE *fn_1_17460(M749_EVQUEUE *queue, s16 del);
M749_VECTOR *fn_1_174C0(M749_VECTOR *vec, s16 del);
M749_TREE *fn_1_17518(M749_TREE *map, s16 del);
M749_BROADCASTER *fn_1_1759C(M749_BROADCASTER *bc, s16 del);
void fn_1_17668(M749_TREE *map, s32 ch, void *value);
M749_CHPAIR *fn_1_17814(M749_CHPAIR *pair, s16 del);
M749_CHPAIR *fn_1_178A8(M749_CHPAIR *pair, s16 del);
void fn_1_1793C(M749_TREE *map, void *value);
void *fn_1_179CC(void *owner);
void *fn_1_17AA0(void *owner, s16 del);
void fn_1_17BA4(void);
void fn_1_17C74(M749_BROADCASTER *bc, M749_EVMSG *msg);
u8 fn_1_17E3C(M749_EVRECV *recv, M749_EVMSG *msg);
void fn_1_17E7C(M749_EVMSG *msg, float delay);
M749_EVRECV *fn_1_180F8(M749_EVRECV *recv);
M749_EVRECV *fn_1_18114(M749_EVRECV *recv, s16 del);
void fn_1_18200(M749_EVRECV *recv, s32 ch);
void fn_1_18254(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_18518(s32 ch, s32 p1, float delay);
M749_TREE *fn_1_187D0(M749_TREE *map, s16 del);
M749_SET *fn_1_1884C(M749_SET *set, s16 del);
u8 fn_1_188C8(M749_SET *set, void **value);
void fn_1_18964(M749_CHNODE **result, M749_TREE *map, s32 *ch);
void fn_1_18A70(M749_TREENODE **it);
void fn_1_18B28(M749_TREE *map, M749_CHNODE *node);
void *fn_1_192F0(void *tree);
void *fn_1_192F8(void *tree);
void *fn_1_192FC(void *tree);
void *fn_1_19304(void *tree);
void fn_1_19308(M749_INSRESULT *result, M749_TREE *map, void *pair);
void *fn_1_1945C(M749_TREE *map, u8 *comp, u8 *alloc);
void fn_1_1949C(M749_SET *set, M749_TREENODE *node);
void fn_1_198FC(M749_INSRESULT *result, M749_SET *set, void **value);
M749_SET *fn_1_19A38(M749_SET *dst, M749_SET *src);
void *fn_1_19B3C(M749_SET *set, u8 *comp, u8 *alloc);
void fn_1_19B7C(M749_TREENODE **result, M749_SET *set, void **value);
M749_CHNODE *fn_1_19C64(M749_TREE *map, M749_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M749_TREENODE *fn_1_19DA4(M749_SET *set, M749_TREENODE *parent, u8 left, u8 leftmost, void **value);
M749_TREENODE *fn_1_19EF0(M749_SET *set, M749_TREENODE *src);
void fn_1_1A5E0(u32 *parentColor, u8 red);
void fn_1_1A60C(M749_TREENODE *node, u8 red);
u8 fn_1_1A638(M749_TREENODE *node);
void fn_1_1A668(u32 *parentColor, M749_TREENODE *parent);
void fn_1_1A67C(M749_SET *set, M749_TREENODE **it);
void fn_1_1A7B8(M749_TREENODE *z, M749_TREENODE *root);
void *fn_1_1B598(void *pair, s32 ch, M749_SET *set);
M749_SET *fn_1_1B5F0(M749_SET *set, s16 del);
void *fn_1_1B674(void *owner, s16 del);
float fn_1_1B6D0(float frames);
void fn_1_1B6E8(void *alloc);
void fn_1_1B6EC(void *alloc);
void fn_1_1B6F0(void *alloc);
void fn_1_1B6F4(void *alloc);
void fn_1_1B6F8(void *alloc);
void fn_1_1B6FC(void *alloc, void *ptr);
void fn_1_1B724(void *alloc);
void fn_1_1B728(void *alloc, void *ptr);
void fn_1_1B750(void *alloc, void *pair);
void fn_1_1B77C(void *alloc, M749_CHPAIR *dst, M749_CHPAIR *src);
void *fn_1_1B7D0(M749_CHPAIR *dst, M749_CHPAIR *src);
M749_SET *fn_1_1B81C(M749_SET *dst, M749_SET *src);
void fn_1_1B858(void *alloc, u32 *ptr, u32 *value);
void *fn_1_1B88C(void *alloc, u32 num);
void *fn_1_1B8F0(M749_VECTOR *vec, s16 del);
void fn_1_1B97C(M749_VECTOR *vec);
void fn_1_1B9D8(M749_VECTOR *vec, M749_EVENT *first, M749_EVENT *last, u8 *alloc);
void fn_1_1BB58(M749_VECTOR *vec, M749_EVENT *pos, s32 num, M749_EVENT *value);
void fn_1_1C25C(M749_EVQUEUE *queue);
void fn_1_1C2E0(M749_EVQUEUE *queue, M749_EVENT *event);
M749_EVQUEUE *fn_1_1C374(M749_EVQUEUE *queue, u8 *comp, M749_VECTOR *src);
void fn_1_1C458(M749_EVENT *first, M749_EVENT *last, u8 *comp);
void fn_1_1C580(M749_EVENT *first, M749_EVENT *last, u8 *comp);
void fn_1_1C6A4(M749_EVENT *first, M749_EVENT *last, u8 *comp);
void fn_1_1C82C(M749_EVENT *first, s32 len, s32 hole, M749_EVENT *value, u8 *comp);
void *fn_1_1C918(void *a, void *b);
void fn_1_1C920(char *msg);
M749_EVDISPATCH *fn_1_1C95C(M749_EVDISPATCH *disp, s32 ch);
M749_EVDISPATCH *fn_1_1C9F0(M749_EVDISPATCH *disp, s16 del);
void fn_1_1CB30(M749_EVDISPATCH *disp, M749_EVHANDLER *handler, s32 key);
void fn_1_1CB98(M749_EVDISPATCH *disp, M749_EVMSG *msg);
M749_TREE **fn_1_1CC40(M749_TREE **owner, s16 del);
M749_TREE *fn_1_1CCE0(M749_TREE *tree, s16 del);
void fn_1_1CD64(void *alloc, M749_TREENODE *node);
void fn_1_1CD8C(void *alloc, M749_TREEPAIR *pair);
M749_TREE *fn_1_1CD90(M749_TREE *tree, s16 del);
M749_TREENODE **fn_1_1CE0C(M749_TREENODE **result, M749_TREE *tree, s32 *key);
M749_TREENODE **fn_1_1CEA4(M749_TREENODE **result, M749_TREE *tree, s32 *key);
void fn_1_1CF3C(M749_TREE *tree, M749_TREENODE *node);
void *fn_1_1D39C(M749_TREE *tree);
void *fn_1_1D3A4(M749_TREE *tree);
M749_TREENODE **fn_1_1D3A8(M749_TREENODE **result, M749_TREE *tree, M749_TREEPAIR *pair);
M749_TREE *fn_1_1D47C(M749_TREE *tree, u8 *comp, u8 *alloc);
M749_TREENODE *fn_1_1D4BC(M749_TREE *tree, M749_TREENODE *parent, u8 left, u8 leftmost, M749_TREEPAIR *pair);
void fn_1_1D624(void *alloc);
void fn_1_1D628(void *alloc);
M749_LISTENER *fn_1_1D62C(M749_LISTENER *obj, s32 eventId);
M749_LISTENER *fn_1_1D6B0(M749_LISTENER *obj, s16 del);
M749_LISTENER *fn_1_1D708(M749_LISTENER *obj, s16 del);
M749_GOBJMAN *fn_1_1D774(M749_GOBJMAN *man);
M749_TREE *fn_1_1D800(M749_TREE *map, s16 del);
M749_GOBJMAN *fn_1_1D884(M749_GOBJMAN *man, s16 del);
void fn_1_1DAB0(M749_GOBJMAN *man, M749_LISTENER *obj);
void fn_1_1DB98(M749_LINKNODE *node);
void fn_1_1DBCC(M749_GOBJMAN *man, M749_TREEPAIR *pair);
void fn_1_1DD38(void);
void fn_1_1DEE8(s32 id, void (*func)(void));
void fn_1_1DFF0(s32 id, void (*func)(void));
M749_LINKNODE *fn_1_1E0F8(s32 id);
s32 fn_1_1E184(s32 id);
void fn_1_1E278(s32 id, M749_VECTOR *out);
M749_TREE *fn_1_1E3A8(M749_TREE *map, s16 del);
M749_TREE *fn_1_1E424(M749_TREE *map, s16 del);
M749_TREE *fn_1_1E4A8(M749_TREE *map, s16 del);
void fn_1_1E524(M749_TREENODE **result, M749_TREE *map, s32 *key);
M749_TREEPAIR *fn_1_1E630(M749_TREE *map, s32 *key);
u8 fn_1_1E758(M749_TREE *map, s32 *key);
void fn_1_1E89C(M749_TREENODE **result, M749_TREE *map, s32 *key);
void fn_1_1E9A8(M749_TREE *map, M749_TREENODE *node);
void *fn_1_1EE08(void *tree);
void *fn_1_1EE10(void *tree);
void fn_1_1EE14(M749_INSRESULT *result, M749_TREE *map, M749_TREEPAIR *pair);
void fn_1_1EF68(M749_TREE *map, u8 *comp, u8 *alloc);
void fn_1_1EFA8(M749_TREE *map, M749_TREENODE *node);
void *fn_1_1F408(void *tree);
void *fn_1_1F410(void *tree);
void fn_1_1F414(M749_INSRESULT *result, M749_TREE *map, M749_TREEPAIR *pair);
void fn_1_1F568(M749_TREE *map, u8 *comp, u8 *alloc);
M749_TREENODE *fn_1_1F5A8(M749_TREE *map, M749_TREENODE *parent, u8 left, u8 leftmost, M749_TREEPAIR *pair);
M749_TREENODE *fn_1_1F710(M749_TREE *map, M749_TREENODE *parent, u8 left, u8 leftmost, M749_TREEPAIR *pair);
void fn_1_1F878(M749_TREE *map, M749_TREENODE **it);
void *fn_1_1F9B4(void *obj, s16 del);
void fn_1_1FA10(M749_LINKNODE *list, void (*func)(M749_LINKNODE *));
M749_LINKNODE *fn_1_1FB00(M749_LINKNODE *node, s16 del);
void fn_1_1FB58(void *alloc);
void fn_1_1FB5C(void *alloc);
void fn_1_1FB60(void *alloc);
void fn_1_1FB64(void *alloc);
void fn_1_1FB68(void *alloc, void *ptr);
void fn_1_1FB90(void *alloc);
void fn_1_1FB94(void *alloc, void *ptr);
void fn_1_1FBBC(void *alloc);
M749_HOOKOBJ *fn_1_1FBC0(M749_HOOKOBJ *obj);
M749_HOOKOBJ *fn_1_1FC14(M749_HOOKOBJ *obj, s16 del);
void fn_1_1FC88(HU3D_MODEL *model, Mtx *mtx);
void fn_1_1FCCC(M749_LINKNODE *node);
M749_LINKNODE *fn_1_1FCD8(M749_LINKNODE *node, s16 del);
void fn_1_1FD3C(M749_LINKNODE *node);
void fn_1_1FD60(M749_LINKNODE *node, M749_LINKNODE *head);
void fn_1_1FD90(M749_LINKNODE *node, M749_LINKNODE *head);
void fn_1_1FDC0(M749_LINKNODE *src, M749_LINKNODE *dst);
void fn_1_1FE48(M749_LINKNODE *list, u8 (*comp)(M749_LINKNODE *, M749_LINKNODE *));
M749_LINKNODE *fn_1_1FF00(u8 (*comp)(M749_LINKNODE *, M749_LINKNODE *), M749_LINKNODE *list);
M749_LINKNODE *fn_1_205A8(M749_LINKNODE **list);
M749_LINKNODE *fn_1_205FC(u8 (*comp)(M749_LINKNODE *, M749_LINKNODE *), M749_LINKNODE *a, M749_LINKNODE *b);
M749_MGCORE *fn_1_206A8(M749_MGCORE *core);
M749_MGCORE *fn_1_2072C(M749_MGCORE *core, s16 del);
void fn_1_20834(M749_MGCORE *core, s32 objMax, s32 prio);
void fn_1_208B8(M749_MGCORE *core);
void fn_1_20920(void);
void fn_1_20934(OMOBJ *obj);
u8 fn_1_209D8(M749_MGCORE *core);
void fn_1_20A44(OMOBJ *obj);
void fn_1_20B40(s32 player);
BOOL fn_1_20BB4(s32 player);
void fn_1_20C28(void);
void fn_1_20C88(void);
u8 fn_1_20CE8(void);
void fn_1_20D64(void);
void fn_1_20F44(s32 mes);
void fn_1_20FC4(void);
void fn_1_20FF0(void);
void fn_1_2101C(void);
void fn_1_21040(void);
void fn_1_21044(M749_THREAD *thread);
void fn_1_210A4(M749_THREAD *thread);
void *fn_1_21104(void *obj, s16 del);
void fn_1_21160(void);
void fn_1_211E0(M749_MGCORE *core);
void fn_1_211E4(HuVecF *out, M749_QUAT *q, s32 axis);
void fn_1_21418(M749_QUAT *q, HuVecF *from, HuVecF *to);
void fn_1_21774(M749_MODEL *model);
M749_MODEL *fn_1_217F0(M749_MODEL *model, void *data);
M749_MODEL *fn_1_2188C(M749_MODEL *model, u32 dataNum);
void fn_1_218D0(M749_MODEL *model, u32 dataNum);
M749_MODEL *fn_1_21970(M749_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_21A0C(s32 type);
M749_MODEL *fn_1_21A78(M749_MODEL *model, s32 charNo, s32 type);
M749_MODEL *fn_1_21B8C(M749_MODEL *model, M749_MODEL *src);
M749_MODEL *fn_1_21C3C(M749_MODEL *model, M749_MODEL *src);
void fn_1_21CF0(M749_MODEL *model, s16 id);
void fn_1_21D38(M749_MODEL *model, u32 attr);
void fn_1_21D70(M749_MODEL *model, u32 attr);
u32 fn_1_21DA8(M749_MODEL *model);
void fn_1_21DDC(M749_MODEL *model, M749_XFORMOBJ *obj);
void fn_1_21E58(M749_MODEL *model, HuVecF *pos);
void fn_1_21EA0(M749_MODEL *model, HuVecF *pos);
void fn_1_21EE8(M749_MODEL *model, HuVecF *rot);
void fn_1_21F30(M749_MODEL *model, HuVecF *rot);
void fn_1_21F78(M749_MODEL *model, float rotY);
float fn_1_21FC8(M749_MODEL *model);
void fn_1_22004(M749_MODEL *model, HuVecF *scale);
void fn_1_2204C(M749_MODEL *model, float scale);
void fn_1_22094(M749_MODEL *model, float tpLvl);
void fn_1_220CC(M749_MODEL *model, s16 layer);
void fn_1_22104(M749_MODEL *model, u16 camBit);
u8 fn_1_2213C(M749_MODEL *model, u16 camBit);
s16 fn_1_22188(M749_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
void fn_1_221F0(M749_MODEL *model, u8 dynamic);
void fn_1_22234(M749_MODEL *model, HuVecF *amb);
void fn_1_22278(M749_MODEL *model, void *hookData);
MtxPtr fn_1_22298(M749_MODEL *model);
void fn_1_222B8(M749_MODEL *model, Mtx mtx);
void fn_1_22320(M749_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_22364(M749_MODEL *model, char *objName);
void fn_1_223B0(M749_MODEL *model, M749_VECTOR *out);
void fn_1_2245C(M749_MODEL *model, M749_VECTOR *out, char *exclude);
M749_VECTOR *fn_1_224F4(M749_VECTOR *vec, s16 del);
M749_VECTOR *fn_1_22588(M749_VECTOR *vec, s16 del);
void fn_1_22614(M749_MODEL *model, M749_VECTOR *out, M749_VECTOR *exclude);
void fn_1_22790(M749_MODEL *model);
void fn_1_227C0(M749_MODEL *model, char *objName);
void fn_1_22824(M749_MODEL *model, char *objName);
void fn_1_22888(M749_MODEL *model);
void fn_1_228B8(M749_MODEL *model);
void fn_1_228E8(M749_MODEL *model, char *objName);
void fn_1_22920(M749_MODEL *model);
void fn_1_22950(M749_MODEL *model, char *objName);
void fn_1_229B4(M749_MODEL *model, char *objName);
void fn_1_22A14(M749_MODEL *model, char *objName);
void fn_1_22A74(M749_MODEL *model, char *objName);
void fn_1_22B08(M749_MODEL *model, char *objName);
void fn_1_22B9C(M749_MODEL *model, char *objName, HuVecF *pos);
void fn_1_22BEC(M749_MODEL *model, float time);
void fn_1_22C24(M749_MODEL *model, float time);
void fn_1_22C5C(M749_MODEL *model, float time);
void fn_1_22C94(M749_MODEL *model, float start, float end);
float fn_1_22D0C(M749_MODEL *model);
float fn_1_22D90(M749_MODEL *model);
float fn_1_22DC4(M749_MODEL *model);
float fn_1_22DF8(M749_MODEL *model);
float fn_1_22E2C(M749_MODEL *model);
float fn_1_22E60(M749_MODEL *model);
void fn_1_22E94(M749_MODEL *model, float speed, u8 perSecond);
void fn_1_22F9C(M749_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_2303C(M749_MODEL *model);
u8 fn_1_230A4(M749_MODEL *model);
u8 fn_1_231CC(M749_MODEL *model);
void fn_1_23210(M749_MODEL *model);
void fn_1_23240(M749_MODEL *model);
void fn_1_23270(M749_MODEL *model, char *objName, u32 attr);
void fn_1_232B0(M749_MODEL *model, char *objName, s16 hookId);
void fn_1_232F0(M749_MODEL *model);
void fn_1_23320(M749_MODEL *model, char *objName, s16 id);
void fn_1_23374(void);
void fn_1_23388(void);
char **fn_1_2339C(M749_VECTOR *vec, char **pos);
M749_MOTMODEL *fn_1_2342C(M749_MOTMODEL *mm, u32 dataNum);
M749_VECTOR *fn_1_23498(M749_VECTOR *vec, s16 del);
M749_VECTOR *fn_1_234F8(M749_VECTOR *vec, s16 del);
M749_MOTMODEL *fn_1_23550(M749_MOTMODEL *mm, M749_MODEL *src);
M749_MOTMODEL *fn_1_235BC(M749_MOTMODEL *mm, s16 del);
void fn_1_23648(M749_MOTMODEL *mm, u32 dataNum);
void fn_1_236E4(M749_MOTMODEL *mm, u32 *list, s32 num);
void fn_1_237A8(M749_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_2389C(M749_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr);
void fn_1_239B0(M749_MOTMODEL *mm, u32 dataNum);
void fn_1_23A28(M749_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_23AF8(M749_MOTMODEL *mm, u32 dataNum, u16 attr);
u8 fn_1_23B34(M749_MOTMODEL *mm);
u8 fn_1_23B78(M749_MOTENT *ent, u32 dataNum);
s16 fn_1_23B8C(M749_MOTMODEL *mm, u32 dataNum);
void fn_1_23D08(M749_VECTOR *vec, M749_MOTENT *pos, u32 num, M749_MOTENT *value);
void *fn_1_24340(M749_VECTOR *vec, s16 del);
void fn_1_243CC(M749_VECTOR *vec);
void fn_1_24428(M749_MT *mt, u32 seed);
void fn_1_2449C(M749_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_24660(M749_MT *mt);
s32 fn_1_247EC(M749_MT *mt);
float fn_1_24984(M749_MT *mt);
float fn_1_24B48(M749_MT *mt);
float fn_1_24D0C(M749_MT *mt);
double fn_1_24EE0(M749_MT *mt);
float fn_1_25258(M749_MT *mt);
M749_PARTICLE *fn_1_25428(M749_PARTICLE *part, HU3D_PARTICLE_HOOK hook, ANIMDATA *anim, s32 maxCnt);
M749_PARTICLE *fn_1_254C4(M749_PARTICLE *part, s16 del);
HU3D_PARTICLE *fn_1_2553C(M749_PARTICLE *part);
HU3D_PARTICLE_DATA *fn_1_25574(M749_PARTICLE *part);
HU3D_PARTICLE_DATA *fn_1_255C4(M749_PARTICLE *part);
void fn_1_25620(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_25684(M749_PARTICLE *part, float scale);
void fn_1_256C8(M749_PARTICLE *part, float tpLvl);
void *fn_1_2570C(HU3D_PARTICLE *particle);
M749_PLAYER *fn_1_25728(M749_PLAYER *player, s32 playerNo, s32 type);
M749_PLAYER *fn_1_25790(M749_PLAYER *player, s16 del);
void fn_1_257E8(M749_PLAYER *player, s32 playerNo);
s32 fn_1_257F0(M749_PLAYER *player);
s16 fn_1_25858(M749_PLAYER *player);
s16 fn_1_25874(M749_PLAYER *player);
u8 fn_1_25890(M749_PLAYER *player);
s16 fn_1_258BC(M749_PLAYER *player);
void fn_1_258D8(M749_PLAYER *player, s32 kind, s16 time);
BOOL fn_1_259A8(void);
M749_VECTOR *fn_1_25B60(M749_VECTOR *vec, s16 del);
M749_VECTOR *fn_1_25BF4(M749_VECTOR *vec, s16 del);
u16 fn_1_25C80(M749_PLAYER *player);
u16 fn_1_25D30(M749_PLAYER *player);
u16 fn_1_25DE0(M749_PLAYER *player);
float fn_1_25E90(M749_PLAYER *player);
float fn_1_25F58(M749_PLAYER *player);
float fn_1_26020(M749_PLAYER *player);
float fn_1_260E8(M749_PLAYER *player);
float fn_1_261B0(M749_PLAYER *player);
float fn_1_26278(M749_PLAYER *player);
u8 fn_1_26340(M749_PLAYER *player);
u8 fn_1_263EC(M749_PLAYER *player);
u8 fn_1_26498(M749_PLAYER *player);
u16 fn_1_26544(M749_PLAYER *player);
u16 fn_1_265F0(M749_PLAYER *player);
float fn_1_2669C(M749_PLAYER *player);
void fn_1_266EC(u8 on);
M749_VECTOR *fn_1_266FC(M749_VECTOR *vec, s16 del);
void fn_1_26780(M749_VECTOR *vec, u32 num, u16 *value);
void fn_1_2687C(M749_VECTOR *vec, s16 *pos, s32 num, s16 *value);
void fn_1_26C2C(u32 seed);
s32 fn_1_26C5C(void);
s32 fn_1_26C84(s32 max);
float fn_1_26CE0(void);
float fn_1_26D08(float max);
float fn_1_26D40(float min, float max);
void fn_1_26D90(void);
M749_SCOREBOX *fn_1_27800(M749_SCOREBOX *box, s32 w, s32 h);
M749_SCOREBOX *fn_1_278BC(M749_SCOREBOX *box, s32 w, s32 unused, s32 charNo);
M749_SCOREBOX *fn_1_27970(M749_SCOREBOX *box, s32 w, s32 unused, u8 *charTbl, s32 num);
void fn_1_27A54(M749_SCOREBOX *box);
M749_SCOREBOX *fn_1_27AEC(M749_SCOREBOX *box, s16 del);
float fn_1_27B50(M749_SCOREBOX *box);
float fn_1_27B58(M749_SCOREBOX *box);
float fn_1_27C24(M749_SCOREBOX *box);
s32 fn_1_27C7C(M749_SCOREBOX *box);
void fn_1_27CEC(M749_SCOREBOX *box, float x, float y);
void fn_1_27F40(M749_SCOREBOX *box, s32 x0, s32 x1, s32 y0, s32 y1);
void fn_1_27FA8(M749_SCOREBOX *box, s32 x);
void fn_1_27FE4(M749_SCOREBOX *box, s32 x);
void fn_1_28024(M749_SCOREBOX *box, s32 y);
void fn_1_28064(M749_SCOREBOX *box, s32 y);
void fn_1_280A4(M749_SCOREBOX *box, s32 charNo);
void fn_1_280E4(M749_SCOREBOX *box, float tpLvl);
void fn_1_281FC(void);
s32 fn_1_28200(void);
M749_THREAD *fn_1_28224(M749_THREAD *th, u32 stackSize);
M749_THREAD *fn_1_282A0(M749_THREAD *th, s16 del);
u8 fn_1_28304(M749_THREAD *th);
s32 fn_1_2834C(M749_THREAD *th, s32 value);
s32 fn_1_283D0(M749_THREAD *th, s32 value);
void *fn_1_28430(void *arg);
M749_OSTHREAD *fn_1_2848C(M749_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M749_OSTHREAD *fn_1_28514(M749_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_28590(M749_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M749_OSTHREAD *fn_1_28654(M749_OSTHREAD *th, s16 del);
u32 fn_1_2876C(M749_OSTHREAD *th);
BOOL fn_1_2880C(u32 *stack, s32 mode);
void fn_1_28880(u32 *stack, u32 words);
M749_TIMER *fn_1_288CC(M749_TIMER *timer, s32 type);
M749_TIMER *fn_1_28964(M749_TIMER *timer, s16 del);
void fn_1_289B8(M749_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime);
s32 fn_1_28A00(M749_TIMER *timer);
void fn_1_28A30(M749_TIMER *timer, float x, float y);
void fn_1_28A70(M749_TIMER *timer, s32 x, s32 y);
void fn_1_28B20(M749_TIMER *timer, float *x, float *y);
void fn_1_28B60(M749_TIMER *timer, s32 offType);
void fn_1_28BE4(M749_TIMER *timer);
void fn_1_28C14(M749_TIMER *timer);
void fn_1_28C40(M749_TIMER *timer);
void fn_1_28C70(M749_TIMER *timer);
u8 fn_1_28CAC(M749_TIMER *timer);
void fn_1_28CEC(M749_TIMER *timer, s32 recordTime);
void fn_1_28D38(M749_TIMER *timer, u8 r, u8 g, u8 b);
#endif
