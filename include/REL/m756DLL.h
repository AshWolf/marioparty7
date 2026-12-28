#ifndef M756DLL_H
#define M756DLL_H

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

/* 3D sound: screen layout per camera (OLD_lbl_1_data_408) and distance volume (OLD_lbl_1_data_4C8). */
typedef struct M756_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M756_PANINFO;

typedef struct M756_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M756_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M756_FILE_s {
    u8 data[0x50];
} M756_FILE;
extern M756_FILE __files[];
#define M756_STDERR (&__files[2])
int fprintf(M756_FILE *file, const char *fmt, ...);
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, s32 wrapS, s32 wrapT, s32 filter);

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M756_TREENODE_s {
    struct M756_TREENODE_s *left; /* 0x00 */
    struct M756_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M756_TREENODE;

typedef struct M756_TREE_s {
    u32 size; /* 0x00 */
    M756_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M756_TREENODE *leftmost; /* 0x0C */
} M756_TREE;

typedef struct M756_TREEPAIR_s {
    u32 key;
    void *value;
} M756_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M756_MEMBLOCK_s {
    struct M756_MEMBLOCK_s *next; /* 0x00 */
    struct M756_MEMBLOCK_s *prev; /* 0x04 */
    struct M756_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x10];
} M756_MEMBLOCK;

typedef struct M756_MEMMAN_s {
    M756_MEMBLOCK *freeList; /* 0x00 */
    M756_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M756_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M756_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M756_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M756_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M756_VECTOR;

/* A tagged point or direction (x, y, z, w) on a global list (lbl_1_bss_398); two flags pick
   which lookups find it. Size 0x1C. */
typedef struct M756_TAGPT_s {
    float v[4]; /* 0x00 */
    s32 id : 30; /* 0x10 */
    u8 flagA : 1; /* 0x14 */
    u8 flagB : 1;
    struct M756_TAGPT_s *next; /* 0x18 */
} M756_TAGPT;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M756_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M756_FITVIEW;

typedef struct M756_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M756_FITTARGET;

typedef struct M756_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M756_VECTOR pts; /* 0x34: HuVecF */
    M756_VECTOR rad; /* 0x40: float */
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
} M756_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M756_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M756_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M756_SET_s {
    u32 size; /* 0x00 */
    M756_TREENODE *root; /* 0x04: the header node's left */
    M756_TREENODE *leftmost; /* 0x08 */
} M756_SET;

typedef struct M756_CHNODE_s {
    struct M756_CHNODE_s *left; /* 0x00 */
    struct M756_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    s32 ch; /* 0x0C */
    M756_SET set; /* 0x10 */
} M756_CHNODE;

typedef struct M756_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M756_EVMSG;

typedef struct M756_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M756_EVENT;

typedef struct M756_EVQUEUE_s {
    M756_VECTOR events; /* 0x00: M756_EVENT */
    u8 comp; /* 0x0C */
} M756_EVQUEUE;

typedef struct M756_BROADCASTER_s {
    M756_TREE channels; /* 0x00 */
    M756_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M756_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M756_EVRECV_s {
    void **vtbl;
} M756_EVRECV;

typedef struct M756_EVFUNC_s {
    u8 (*func)(M756_EVRECV *recv, M756_EVMSG *msg);
    M756_EVMSG *msg;
} M756_EVFUNC;

typedef struct M756_INSRESULT_s {
    void *node;
    u8 inserted;
} M756_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M756_CHPAIR_s {
    s32 ch;
    M756_SET set;
} M756_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M756_DEBUGCAM_s {
    M756_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M756_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M756_LINKNODE_s {
    struct M756_LINKNODE_s *prev; /* 0x00 */
    struct M756_LINKNODE_s *next; /* 0x04 */
} M756_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M756_LISTENER_s {
    M756_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M756_LISTENER;

/* scene_shadow.cpp: one Hu3D multi-shadow per set bit, framed around the tagged points it should cover. */
typedef struct M756_SHADOW_s {
    M756_LISTENER listener; /* 0x00 */
    M756_FITVIEW fit; /* 0x10 */
    u16 bits; /* 0x34: shadow cameras */
    u8 useTags : 1; /* 0x36 */
    HuVecF dir; /* 0x38: light direction */
    M756_VECTOR tags[16]; /* 0x44: tag ids to frame, per camera */
    M756_VECTOR points[16]; /* 0x104: extra M756_TAGPT pointers for the next update */
} M756_SHADOW; /* 0x1C4 */

/* An iterator passed by value (the second word is unused). */
typedef struct M756_ITER_s {
    u32 *p;
    u32 pad;
} M756_ITER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M756_GOBJMAN_s {
    M756_TREE lists; /* 0x00: map<s32, M756_LINKNODE *> */
    M756_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M756_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M756_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (OLD_lbl_1_bss_68). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M756_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M756_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M756_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M756_MT;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M756_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} OSSemaphore;
void OSInitSemaphore(OSSemaphore *sem, s32 count);
s32 OSWaitSemaphore(OSSemaphore *sem);
s32 OSSignalSemaphore(OSSemaphore *sem);

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M756_OSTHREAD_s {
    OSThread thread; /* 0x000: 0x310 in this SDK's header, 0x318 in the game's */
    u32 threadPad[2]; /* 0x310 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M756_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M756_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M756_OSTHREAD os; /* 0x008 */
    OSSemaphore sem; /* 0x328 */
    s32 value; /* 0x334 */
} M756_THREAD;

/* A loaded joint motion: its data number and Hu3D motion id. */
typedef struct M756_MOTENT_s {
    u32 dataNum; /* 0x00 */
    s16 motId; /* 0x04 */
} M756_MOTENT;

/* timer.cpp: a minigame timer. */
typedef struct M756_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M756_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M756_MODEL_s {
    s16 id; /* 0x00 */
} M756_MODEL;

/* A model with the joint motions loaded for it (vector of M756_MOTENT at 0x4). */
typedef struct M756_MOTMODEL_s {
    M756_MODEL model; /* 0x00 */
    M756_VECTOR mots; /* 0x04 */
} M756_MOTMODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M756_HOOKOBJ_s {
    M756_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M756_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's OLD_fn_1_1CF64 applies it to a model). */
typedef struct M756_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M756_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M756_CAMMOTION_s {
    M756_MODEL model; /* 0x00 */
    M756_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M756_CAMMOTION;

typedef struct M756_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M756_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M756_CHARMODEL_s {
    M756_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M756_VECTOR motions; /* 0x08: M756_CHARMOT */
} M756_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M756_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M756_CHARMODEL chr; /* 0x04 */
} M756_PLAYER;

typedef struct M756_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M756_CHARMOTFUNC;

/* __register_global_object chain entry. */
typedef struct M756_DTORLINK_s {
    struct M756_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M756_DTORLINK;

/* ---- The game (game.c) ---- */

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M756_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M756_PTMF;

typedef struct M756_TIMEROBJ_s M756_TIMEROBJ;

/* The minigame timer (0x2C, OLD_lbl_1_bss_58). */
struct M756_TIMEROBJ_s {
    M756_EVRECV recv; /* 0x00 */
    M756_LISTENER listener; /* 0x04 */
    MGTIMER *timer; /* 0x14 */
    u8 started; /* 0x18 */
    u8 stopped; /* 0x19 */
    u8 pad1A[2];
    float time; /* 0x1C */
    M756_PTMF state; /* 0x20 */
};

void fn_1_5858(M756_VECTOR *vec, u32 *pos, s32 num, u32 *value);
double fn_1_90C(double sec);
s32 fn_1_920(s32 sec);
HU3D_CAMERA *fn_1_DD64(u16 mask);
M756_PANINFO *fn_1_DDC8(u16 mask);
float fn_1_DE2C(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M756_PANINFO *info);
s32 fn_1_DF80(float dist);
s16 fn_1_E074(HuVecF *screen, M756_PANINFO *info);
s32 fn_1_E164(s32 seNo);
void fn_1_E18C(s32 seNo);
void fn_1_E1B4(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_E1E0(void);
void fn_1_E1E4(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_E244(s32 layout);
s32 fn_1_E66C(u16 camMask, HuVecF *pos);
s16 fn_1_E7F0(u16 mask, HuVecF *pos);
void fn_1_EA88(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_EE68(u16 mask, s32 seId, HuVecF *pos);
void fn_1_F128(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_F3F0(u16 mask, s32 seId, HuVecF *pos);
void fn_1_F7E8(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_FBE8(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_FEB8(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_10178(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_10318(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_104B0(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_108FC(s32 seNo, s16 pitch);
M756_TREE *fn_1_10934(void);
M756_TREE *fn_1_109B4(M756_TREE *tree, s16 del);
void fn_1_10A38(void);
ANIMDATA *fn_1_10AD4(u32 dataNum);
M756_TREE *fn_1_10B94(void);
void fn_1_10C14(void);
void fn_1_10CB0(u32 *dataNum, s32 num);
ANIMDATA *fn_1_10DA0(u32 dataNum);
void fn_1_10E7C(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M756_TREE *fn_1_10FC4(M756_TREE *tree, s16 del);
M756_TREEPAIR *fn_1_11040(M756_TREE *tree, u32 *key);
void fn_1_11168(M756_TREENODE **result, M756_TREE *tree, u32 *key);
void fn_1_11274(M756_TREE *tree, M756_TREENODE *node);
void *fn_1_116D4(M756_TREE *tree);
void *fn_1_116DC(M756_TREE *tree);
M756_TREE *fn_1_116E0(M756_TREE *tree, u8 *comp, u8 *alloc);
M756_TREENODE *fn_1_11720(M756_TREE *tree, M756_TREENODE *parent, u8 left, u8 leftmost, M756_TREEPAIR *pair);
void fn_1_11888(M756_TREENODE *x, M756_TREENODE *root);
void fn_1_11CC8(M756_TREENODE *x, M756_TREENODE **root);
void fn_1_11D90(M756_TREENODE *x, M756_TREENODE **root);
M756_TREE *fn_1_11E58(M756_TREE *tree, s16 del);
void fn_1_11EB4(void *alloc);
void fn_1_11EB8(M756_TREE *tree);
void fn_1_11EBC(void *alloc, M756_TREENODE *node, s32 num);
void fn_1_11EE4(void *alloc, void *pair);
void *fn_1_11EE8(s32 size);
void fn_1_11F6C(void);
void fn_1_12038(void *obj, void (*dtor)(void *, s32), M756_DTORLINK *link);
void fn_1_12060(void);
asm s32 fn_1_120C0(register void *ptmf);
asm s32 fn_1_120F0(register void *a, register void *b);
asm void fn_1_1212C(void);
asm void fn_1_12160(void);
asm void fn_1_12194(void);
asm void fn_1_121BC(void);
asm void *fn_1_121E4(register s32 offset, register void *src, register void *dst);
void *fn_1_12208(u32 size);
void *fn_1_12288(u32 size);
void fn_1_12308(void *ptr);
void fn_1_1236C(void *ptr);
void *fn_1_123D0(M756_MEMMAN *man, M756_MEMBLOCK *block, s32 size);
M756_MEMMAN *fn_1_12464(void *buf, s32 size);
void fn_1_124B4(M756_MEMMAN *man, void *ptr);
void fn_1_12598(M756_MEMMAN *man, M756_MEMBLOCK *block);
void fn_1_125DC(M756_MEMMAN *man, void *start, s32 size);
void *fn_1_12654(M756_MEMMAN *man, u32 size);
M756_MEMBLOCK *fn_1_126BC(M756_MEMMAN *man, u32 size);
void fn_1_12714(M756_CAMERA *cam, float pitch, float yaw);
void fn_1_127D8(M756_CAMERA *cam, float pitch);
void fn_1_12A30(M756_CAMERA *cam, float roll);
void fn_1_12A9C(M756_CAMERA *cam);
void fn_1_12AF8(M756_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_12BA0(M756_CAMERA *cam, Mtx out);
void fn_1_12BF4(M756_CAMERA *cam, HuVecF *ofs);
void fn_1_12C5C(M756_CAMERA *cam, HuVecF *ofs);
void fn_1_12CB0(M756_CAMERA *cam);
void fn_1_12D44(M756_CAMERA *cam, HuVecF *pos);
void fn_1_12DB0(M756_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_12E68(M756_CAMERA *cam, u16 bit);
void fn_1_12EA8(M756_CAMERA *cam, u16 bit);
void fn_1_12EE8(M756_CAMERA *cam);
float fn_1_12F20(M756_CAMERA *cam, M756_FITVIEW *view, M756_VECTOR *targets);
M756_CAMFIT *fn_1_12FEC(M756_CAMFIT *fit, s16 del);
M756_VECTOR *fn_1_130B8(M756_VECTOR *vec, s16 del);
M756_VECTOR *fn_1_1314C(M756_VECTOR *vec, s16 del);
float fn_1_131D8(M756_CAMERA *cam, M756_FITVIEW *view, M756_FITTARGET *target);
void fn_1_13314(M756_CAMFIT *fit, M756_CAMERA *cam, M756_FITVIEW *view, M756_VECTOR *targets);
s32 fn_1_133A4(M756_CAMFIT *fit, M756_CAMERA *cam, M756_VECTOR *targets);
void fn_1_1356C(M756_CAMFIT *fit, M756_FITVIEW *view);
void fn_1_1370C(M756_CAMFIT *fit);
void fn_1_139E4(M756_CAMFIT *fit);
void fn_1_13AB8(M756_CAMFIT *fit, M756_FITVIEW *view);
void fn_1_13DC8(M756_CAMFIT *fit, M756_CAMERA *cam);
void fn_1_13E90(M756_FITVIEW *view);
void fn_1_13F24(M756_FITVIEW *view, u16 bit);
void fn_1_13F9C(M756_FITVIEW *view, u16 bit);
M756_VECTOR *fn_1_13FF4(M756_VECTOR *vec, s16 del);
M756_VECTOR *fn_1_14054(M756_VECTOR *vec, s16 del);
void fn_1_140AC(M756_VECTOR *vec, s32 num, void *value);
void fn_1_141A4(M756_VECTOR *vec, u32 num);
void fn_1_142D8(M756_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void fn_1_148CC(M756_VECTOR *vec, u32 num);
void fn_1_14AF0(M756_VECTOR *vec);
void *fn_1_14B4C(M756_VECTOR *vec, s16 del);
void fn_1_14BF0(M756_CAMERA *cam, M756_CAMQUAT *src);
void fn_1_14C90(M756_CAMERA *cam, M756_CAMQUAT *dst);
void fn_1_14CF4(M756_CAMERA *cam, M756_CAMQUAT *a, M756_CAMQUAT *b, float t);
void fn_1_14E04(M756_CAMERA *cam, M756_CAMERA *a, M756_CAMERA *b, float t);
M756_TAGPT *fn_1_14F74(M756_TAGPT *pt, s32 id);
M756_TAGPT *fn_1_14FEC(M756_TAGPT *pt, M756_TAGPT *src);
M756_TAGPT *fn_1_15030(M756_TAGPT *pt, float *v, s32 id);
M756_TAGPT *fn_1_150C4(M756_TAGPT *pt, HuVecF *v, s32 id);
void fn_1_15160(M756_TAGPT *pt, M756_TAGPT *src);
void fn_1_151C8(M756_TAGPT *pt, float *v);
void fn_1_151EC(M756_TAGPT *pt, HuVecF *v);
M756_TAGPT *fn_1_15208(M756_TAGPT *pt, s16 del);
void fn_1_1525C(M756_VECTOR *out, s32 id);
void fn_1_1531C(M756_VECTOR *out, s32 id);
void fn_1_153DC(M756_TAGPT *pt);
void fn_1_153FC(M756_TAGPT *pt);
void fn_1_15438(M756_TAGPT *pt, s32 id);
void fn_1_15448(M756_TAGPT *pt);
void fn_1_1545C(M756_TAGPT *pt);
void fn_1_15470(M756_TAGPT *pt);
void fn_1_15484(M756_TAGPT *pt);
M756_CAMMOTION *fn_1_15498(M756_CAMMOTION *cam, u32 dataNum, u16 camBit);
M756_CAMMOTION *fn_1_15530(M756_CAMMOTION *cam, s16 del);
void fn_1_155C0(M756_CAMMOTION *cam, u16 camBit);
void fn_1_1564C(M756_CAMMOTION *cam, u16 camBit);
void fn_1_156A8(M756_CAMMOTION *cam);
u8 fn_1_156FC(M756_CAMMOTION *cam);
float fn_1_15730(M756_CAMMOTION *cam);
void fn_1_157A8(M756_CAMMOTION *cam);
void fn_1_15808(M756_LISTENER *listener);
M756_CAMMOTION *fn_1_15810(M756_LISTENER *listener, s16 del);
M756_MODEL *fn_1_15818(M756_MODEL *model, s16 del);
void fn_1_15870(void);
void fn_1_15874(void);
M756_DEBUGCAM *fn_1_15878(M756_DEBUGCAM *dbg);
void fn_1_158DC(M756_DEBUGCAM *dbg, s32 a, s32 b);
M756_CAMERA *fn_1_158E0(M756_CAMERA *dst, M756_CAMERA *src);
M756_BROADCASTER *fn_1_15940(M756_BROADCASTER *bc);
M756_EVQUEUE *fn_1_159F8(M756_EVQUEUE *queue, s16 del);
M756_EVQUEUE *fn_1_15A60(M756_EVQUEUE *queue, s16 del);
M756_VECTOR *fn_1_15AC0(M756_VECTOR *vec, s16 del);
M756_TREE *fn_1_15B18(M756_TREE *map, s16 del);
M756_BROADCASTER *fn_1_15B9C(M756_BROADCASTER *bc, s16 del);
void fn_1_15C68(M756_TREE *map, s32 ch, void *value);
M756_CHPAIR *fn_1_15E14(M756_CHPAIR *pair, s16 del);
M756_CHPAIR *fn_1_15EA8(M756_CHPAIR *pair, s16 del);
void fn_1_15F3C(M756_TREE *map, void *value);
void *fn_1_15FCC(void *owner);
void *fn_1_160A0(void *owner, s16 del);
void fn_1_161A4(void);
void fn_1_16274(M756_BROADCASTER *bc, M756_EVMSG *msg);
u8 fn_1_1643C(M756_EVRECV *recv, M756_EVMSG *msg);
void fn_1_1647C(M756_EVMSG *msg, float delay);
M756_EVRECV *fn_1_166F8(M756_EVRECV *recv);
M756_EVRECV *fn_1_16714(M756_EVRECV *recv, s16 del);
void fn_1_16800(M756_EVRECV *recv, s32 ch);
void fn_1_16854(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_16B18(s32 ch, s32 p1, float delay);
M756_TREE *fn_1_16DD0(M756_TREE *map, s16 del);
M756_SET *fn_1_16E4C(M756_SET *set, s16 del);
u8 fn_1_16EC8(M756_SET *set, void **value);
void fn_1_16F64(M756_CHNODE **result, M756_TREE *map, s32 *ch);
void fn_1_17070(M756_TREENODE **it);
void fn_1_17128(M756_TREE *map, M756_CHNODE *node);
void *fn_1_178F0(void *tree);
void *fn_1_178F8(void *tree);
void *fn_1_178FC(void *tree);
void *fn_1_17904(void *tree);
void fn_1_17908(M756_INSRESULT *result, M756_TREE *map, void *pair);
void *fn_1_17A5C(M756_TREE *map, u8 *comp, u8 *alloc);
void fn_1_17A9C(M756_SET *set, M756_TREENODE *node);
void fn_1_17EFC(M756_INSRESULT *result, M756_SET *set, void **value);
M756_SET *fn_1_18038(M756_SET *dst, M756_SET *src);
void *fn_1_1813C(M756_SET *set, u8 *comp, u8 *alloc);
void fn_1_1817C(M756_TREENODE **result, M756_SET *set, void **value);
M756_CHNODE *fn_1_18264(M756_TREE *map, M756_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M756_TREENODE *fn_1_183A4(M756_SET *set, M756_TREENODE *parent, u8 left, u8 leftmost, void **value);
M756_TREENODE *fn_1_184F0(M756_SET *set, M756_TREENODE *src);
void fn_1_18BE0(u32 *parentColor, u8 red);
void fn_1_18C0C(M756_TREENODE *node, u8 red);
u8 fn_1_18C38(M756_TREENODE *node);
void fn_1_18C68(u32 *parentColor, M756_TREENODE *parent);
void fn_1_18C7C(M756_SET *set, M756_TREENODE **it);
void fn_1_18DB8(M756_TREENODE *z, M756_TREENODE *root);
void *fn_1_19B98(void *pair, s32 ch, M756_SET *set);
M756_SET *fn_1_19BF0(M756_SET *set, s16 del);
void *fn_1_19C74(void *owner, s16 del);
M756_EVRECV *fn_1_19CD0(M756_EVRECV *recv, s16 del);
float fn_1_19D28(float frames);
void fn_1_19D40(void *alloc);
void fn_1_19D44(void *alloc);
void fn_1_19D48(void *alloc);
void fn_1_19D4C(void *alloc);
void fn_1_19D50(void *alloc);
void fn_1_19D54(void *alloc, void *ptr);
void fn_1_19D7C(void *alloc);
void fn_1_19D80(void *alloc, void *ptr);
void fn_1_19DA8(void *alloc, void *pair);
void fn_1_19DD4(void *alloc, M756_CHPAIR *dst, M756_CHPAIR *src);
void *fn_1_19E28(M756_CHPAIR *dst, M756_CHPAIR *src);
M756_SET *fn_1_19E74(M756_SET *dst, M756_SET *src);
void fn_1_19EB0(void *alloc, u32 *ptr, u32 *value);
void *fn_1_19EE4(void *alloc, u32 num);
void *fn_1_19F48(M756_VECTOR *vec, s16 del);
void fn_1_19FD4(M756_VECTOR *vec);
void fn_1_1A030(M756_VECTOR *vec, M756_EVENT *first, M756_EVENT *last, u8 *alloc);
void fn_1_1A1B0(M756_VECTOR *vec, M756_EVENT *pos, s32 num, M756_EVENT *value);
void fn_1_1A8B4(M756_EVQUEUE *queue);
void fn_1_1A938(M756_EVQUEUE *queue, M756_EVENT *event);
M756_EVQUEUE *fn_1_1A9CC(M756_EVQUEUE *queue, u8 *comp, M756_VECTOR *src);
void fn_1_1AAB0(M756_EVENT *first, M756_EVENT *last, u8 *comp);
void fn_1_1ABD8(M756_EVENT *first, M756_EVENT *last, u8 *comp);
void fn_1_1ACFC(M756_EVENT *first, M756_EVENT *last, u8 *comp);
void fn_1_1AE84(M756_EVENT *first, s32 len, s32 hole, M756_EVENT *value, u8 *comp);
void *fn_1_1AF70(void *a, void *b);
void fn_1_1AF78(char *msg);
M756_LISTENER *fn_1_1AFB4(M756_LISTENER *obj, s32 eventId);
M756_LISTENER *fn_1_1B038(M756_LISTENER *obj, s16 del);
M756_LISTENER *fn_1_1B090(M756_LISTENER *obj, s16 del);
M756_GOBJMAN *fn_1_1B0FC(M756_GOBJMAN *man);
M756_TREE *fn_1_1B188(M756_TREE *map, s16 del);
M756_GOBJMAN *fn_1_1B20C(M756_GOBJMAN *man, s16 del);
void fn_1_1B438(M756_GOBJMAN *man, M756_LISTENER *obj);
void fn_1_1B520(M756_LINKNODE *node);
void fn_1_1B554(M756_GOBJMAN *man, M756_TREEPAIR *pair);
void fn_1_1B6C0(void);
void fn_1_1B870(s32 id, void (*func)(void));
void fn_1_1B978(s32 id, void (*func)(void));
M756_LINKNODE *fn_1_1BA80(s32 id);
s32 fn_1_1BB0C(s32 id);
void fn_1_1BC00(s32 id, M756_VECTOR *out);
M756_TREE *fn_1_1BD30(M756_TREE *map, s16 del);
M756_TREE *fn_1_1BDAC(M756_TREE *map, s16 del);
M756_TREE *fn_1_1BE30(M756_TREE *map, s16 del);
void fn_1_1BEAC(M756_TREENODE **result, M756_TREE *map, s32 *key);
M756_TREEPAIR *fn_1_1BFB8(M756_TREE *map, s32 *key);
u8 fn_1_1C0E0(M756_TREE *map, s32 *key);
void fn_1_1C224(M756_TREENODE **result, M756_TREE *map, s32 *key);
void fn_1_1C330(M756_TREE *map, M756_TREENODE *node);
void *fn_1_1C790(void *tree);
void *fn_1_1C798(void *tree);
void fn_1_1C79C(M756_INSRESULT *result, M756_TREE *map, M756_TREEPAIR *pair);
void fn_1_1C8F0(M756_TREE *map, u8 *comp, u8 *alloc);
void fn_1_1C930(M756_TREE *map, M756_TREENODE *node);
void *fn_1_1CD90(void *tree);
void *fn_1_1CD98(void *tree);
void fn_1_1CD9C(M756_INSRESULT *result, M756_TREE *map, M756_TREEPAIR *pair);
void fn_1_1CEF0(M756_TREE *map, u8 *comp, u8 *alloc);
M756_TREENODE *fn_1_1CF30(M756_TREE *map, M756_TREENODE *parent, u8 left, u8 leftmost, M756_TREEPAIR *pair);
M756_TREENODE *fn_1_1D098(M756_TREE *map, M756_TREENODE *parent, u8 left, u8 leftmost, M756_TREEPAIR *pair);
void fn_1_1D200(M756_TREE *map, M756_TREENODE **it);
void *fn_1_1D33C(void *obj, s16 del);
void fn_1_1D398(M756_LINKNODE *list, void (*func)(M756_LINKNODE *));
M756_LINKNODE *fn_1_1D488(M756_LINKNODE *node, s16 del);
void fn_1_1D4E0(void *alloc);
void fn_1_1D4E4(void *alloc);
void fn_1_1D4E8(void *alloc);
void fn_1_1D4EC(void *alloc);
void fn_1_1D4F0(void *alloc, void *ptr);
void fn_1_1D518(void *alloc);
void fn_1_1D51C(void *alloc, void *ptr);
void fn_1_1D544(void *alloc);
void fn_1_1D548(M756_LINKNODE *node);
M756_LINKNODE *fn_1_1D554(M756_LINKNODE *node, s16 del);
void fn_1_1D5B8(M756_LINKNODE *node);
void fn_1_1D5DC(M756_LINKNODE *node, M756_LINKNODE *head);
void fn_1_1D60C(M756_LINKNODE *node, M756_LINKNODE *head);
void fn_1_1D63C(M756_LINKNODE *src, M756_LINKNODE *dst);
void fn_1_1D6C4(M756_LINKNODE *list, u8 (*comp)(M756_LINKNODE *, M756_LINKNODE *));
M756_LINKNODE *fn_1_1D77C(u8 (*comp)(M756_LINKNODE *, M756_LINKNODE *), M756_LINKNODE *list);
M756_LINKNODE *fn_1_1DE24(M756_LINKNODE **list);
M756_LINKNODE *fn_1_1DE78(u8 (*comp)(M756_LINKNODE *, M756_LINKNODE *), M756_LINKNODE *a, M756_LINKNODE *b);
void fn_1_1DF24(s32 ch);
BOOL fn_1_1DFBC(void);
void fn_1_1E048(void);
void fn_1_1E0B8(void);
s32 fn_1_1E180(void);
void fn_1_1E190(void);
M756_LINKNODE *fn_1_1E1E8(M756_LINKNODE *node, s16 del);
M756_MGCORE *fn_1_1E240(M756_MGCORE *core);
M756_MGCORE *fn_1_1E2C4(M756_MGCORE *core, s16 del);
void fn_1_1E3CC(M756_MGCORE *core, s32 objMax, s32 prio);
void fn_1_1E450(M756_MGCORE *core);
void fn_1_1E4B8(void);
void fn_1_1E4CC(OMOBJ *obj);
u8 fn_1_1E570(M756_MGCORE *core);
void fn_1_1E5DC(OMOBJ *obj);
void fn_1_1E6D8(s32 player);
BOOL fn_1_1E74C(s32 player);
void fn_1_1E7C0(void);
void fn_1_1E820(void);
BOOL fn_1_1E880(void);
void fn_1_1E8FC(void);
void fn_1_1EADC(s32 mes);
void fn_1_1EB5C(void);
void fn_1_1EB88(void);
void fn_1_1EBB4(void);
void fn_1_1EBD8(void);
void fn_1_1EBDC(M756_THREAD *thread);
void fn_1_1EC3C(M756_THREAD *thread);
void *fn_1_1EC9C(void *obj, s16 del);
void fn_1_1ECF8(void);
void fn_1_1ED78(M756_MGCORE *core);
void fn_1_1ED7C(M756_MODEL *model);
M756_MODEL *fn_1_1EDF8(M756_MODEL *model, void *data);
M756_MODEL *fn_1_1EE94(M756_MODEL *model, u32 dataNum);
void fn_1_1EED8(M756_MODEL *model, u32 dataNum);
M756_MODEL *fn_1_1EF78(M756_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_1F014(s32 type);
M756_MODEL *fn_1_1F080(M756_MODEL *model, s32 charNo, s32 type);
M756_MODEL *fn_1_1F194(M756_MODEL *model, M756_MODEL *src);
M756_MODEL *fn_1_1F244(M756_MODEL *model, M756_MODEL *src);
void fn_1_1F2F8(M756_MODEL *model, s16 id);
void fn_1_1F340(M756_MODEL *model, u32 attr);
void fn_1_1F378(M756_MODEL *model, u32 attr);
u32 fn_1_1F3B0(M756_MODEL *model);
void fn_1_1F3E4(M756_MODEL *model, M756_XFORMOBJ *obj);
void fn_1_1F460(M756_MODEL *model, HuVecF *pos);
void fn_1_1F4A8(M756_MODEL *model, HuVecF *pos);
void fn_1_1F4F0(M756_MODEL *model, HuVecF *rot);
void fn_1_1F538(M756_MODEL *model, HuVecF *rot);
void fn_1_1F580(M756_MODEL *model, float rotY);
float fn_1_1F5D0(M756_MODEL *model);
void fn_1_1F60C(M756_MODEL *model, HuVecF *scale);
void fn_1_1F654(M756_MODEL *model, float scale);
void fn_1_1F69C(M756_MODEL *model, float tpLvl);
void fn_1_1F6D4(M756_MODEL *model, s16 layer);
void fn_1_1F70C(M756_MODEL *model, u16 camBit);
u8 fn_1_1F744(M756_MODEL *model, u16 camBit);
s16 fn_1_1F790(M756_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
s32 fn_1_1F7F8(M756_MODEL *model, u8 dynamic);
void fn_1_1F83C(M756_MODEL *model, HuVecF *amb);
void fn_1_1F880(M756_MODEL *model, void *hookData);
MtxPtr fn_1_1F8A0(M756_MODEL *model);
void fn_1_1F8C0(M756_MODEL *model, Mtx mtx);
void fn_1_1F928(M756_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_1F96C(M756_MODEL *model, char *objName);
void fn_1_1F9B8(M756_MODEL *model, M756_VECTOR *out);
void fn_1_1FA64(M756_MODEL *model, M756_VECTOR *out, char *exclude);
M756_VECTOR *fn_1_1FAFC(M756_VECTOR *vec, s16 del);
M756_VECTOR *fn_1_1FB90(M756_VECTOR *vec, s16 del);
void fn_1_1FC1C(M756_MODEL *model, M756_VECTOR *out, M756_VECTOR *exclude);
void fn_1_1FD98(M756_MODEL *model);
void fn_1_1FDC8(M756_MODEL *model, char *objName);
void fn_1_1FE2C(M756_MODEL *model, char *objName);
void fn_1_1FE90(M756_MODEL *model);
void fn_1_1FEC0(M756_MODEL *model);
void fn_1_1FEF0(M756_MODEL *model, char *objName);
void fn_1_1FF28(M756_MODEL *model);
void fn_1_1FF58(M756_MODEL *model, char *objName);
void fn_1_1FFBC(M756_MODEL *model, char *objName);
void fn_1_2001C(M756_MODEL *model, char *objName);
void fn_1_2007C(M756_MODEL *model, char *objName);
void fn_1_20110(M756_MODEL *model, char *objName);
HuVecF *fn_1_201A4(M756_MODEL *model, char *objName, HuVecF *pos);
void fn_1_201F4(M756_MODEL *model, float time);
void fn_1_2022C(M756_MODEL *model, float time);
void fn_1_20264(M756_MODEL *model, float time);
void fn_1_2029C(M756_MODEL *model, float start, float end);
float fn_1_20314(M756_MODEL *model);
float fn_1_20398(M756_MODEL *model);
float fn_1_203CC(M756_MODEL *model);
float fn_1_20400(M756_MODEL *model);
float fn_1_20434(M756_MODEL *model);
float fn_1_20468(M756_MODEL *model);
void fn_1_2049C(M756_MODEL *model, float speed, u8 perSecond);
void fn_1_205A4(M756_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_20644(M756_MODEL *model);
u8 fn_1_206AC(M756_MODEL *model);
u8 fn_1_207D4(M756_MODEL *model);
void fn_1_20818(M756_MODEL *model);
void fn_1_20848(M756_MODEL *model);
void fn_1_20878(M756_MODEL *model, char *objName, u32 attr);
void fn_1_208B8(M756_MODEL *model, char *objName, s16 hookId);
void fn_1_208F8(M756_MODEL *model);
void fn_1_20928(M756_MODEL *model, char *objName, s16 id);
void fn_1_2097C(void);
void fn_1_20990(void);
char **fn_1_209A4(M756_VECTOR *vec, char **pos);
void fn_1_20A34(M756_MT *mt, u32 seed);
void fn_1_20AA8(M756_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_20C6C(M756_MT *mt);
s32 fn_1_20DF8(M756_MT *mt);
float fn_1_20F90(M756_MT *mt);
float fn_1_21154(M756_MT *mt);
float fn_1_21318(M756_MT *mt);
double fn_1_214EC(M756_MT *mt);
float fn_1_21864(M756_MT *mt);
void fn_1_21A34(u32 seed);
s32 fn_1_21A64(void);
s32 fn_1_21A8C(s32 max);
float fn_1_21AE8(void);
float fn_1_21B10(float max);
float fn_1_21B48(float min, float max);
void fn_1_21B98(void);
HuVecF *fn_1_22608(HuVecF *dir, HuVecF *up);
float fn_1_226A4(HuVecF *eye, HuVecF *dir, HuVecF *target, float half, float ang);
void fn_1_22748(s16 bit, HuVecF *dir, HuVecF *target, float w, float h, float fov);
M756_SHADOW *fn_1_229B4(M756_SHADOW *shadow, u16 bits, HuVecF *dir, float fov);
M756_SHADOW *fn_1_22BCC(M756_SHADOW *shadow, s16 del);
void fn_1_22C60(M756_SHADOW *shadow);
void fn_1_22C74(M756_SHADOW *shadow);
void fn_1_22C88(M756_SHADOW *shadow, u8 half);
void fn_1_22CE4(M756_SHADOW *shadow, GXColor *col);
void fn_1_22D74(M756_SHADOW *shadow, u8 r, u8 g, u8 b, u8 a);
void fn_1_22E08(M756_SHADOW *shadow, float lvl);
void fn_1_22E44(M756_SHADOW *shadow, HuVecF *dir);
void fn_1_22E78(M756_SHADOW *shadow, M756_VECTOR *src, u16 mask);
void fn_1_23018(M756_SHADOW *shadow, u32 point, u16 mask);
void fn_1_230C8(M756_SHADOW *shadow, u32 id, u16 mask);
void fn_1_23180(M756_SHADOW *shadow, M756_VECTOR *ids, u16 mask);
void fn_1_2322C(M756_SHADOW *shadow, u32 id, u16 mask);
void fn_1_232F0(M756_SHADOW *shadow, M756_VECTOR *ids, u16 mask);
void fn_1_23490(M756_SHADOW *shadow);
void fn_1_2386C(void *unused);
M756_VECTOR *fn_1_23870(M756_VECTOR *vec);
M756_VECTOR *fn_1_238A0(M756_VECTOR *vec, s16 del);
M756_VECTOR *fn_1_23934(M756_VECTOR *vec);
M756_VECTOR *fn_1_23964(M756_VECTOR *vec, s16 del);
void fn_1_239F0(M756_VECTOR *vec, u32 *pos, M756_ITER *first, M756_ITER *last, u8 *tag);
void fn_1_23EE8(M756_VECTOR *vec, u32 *pos, M756_ITER *first, M756_ITER *last, u8 *tag);
M756_VECTOR *fn_1_243E0(M756_VECTOR *vec, M756_VECTOR *src);
void fn_1_2445C(M756_VECTOR *vec, u32 *first, u32 *last, u8 *tag);
void fn_1_2469C(void);
s32 fn_1_246A0(void);
M756_THREAD *fn_1_246C4(M756_THREAD *th, u32 stackSize);
M756_THREAD *fn_1_24740(M756_THREAD *th, s16 del);
u8 fn_1_247A4(M756_THREAD *th);
s32 fn_1_247EC(M756_THREAD *th, s32 value);
s32 fn_1_24870(M756_THREAD *th, s32 value);
void *fn_1_248D0(void *arg);
M756_OSTHREAD *fn_1_2492C(M756_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M756_OSTHREAD *fn_1_249B4(M756_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_24A30(M756_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M756_OSTHREAD *fn_1_24AF4(M756_OSTHREAD *th, s16 del);
u32 fn_1_24C0C(M756_OSTHREAD *th);
BOOL fn_1_24CAC(u32 *stack, s32 mode);
void fn_1_24D20(u32 *stack, u32 words);
#endif
