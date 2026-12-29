#ifndef M722DLL_H
#define M722DLL_H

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
typedef struct M722_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M722_PANINFO;

typedef struct M722_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M722_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M722_FILE_s {
    u8 data[0x50];
} M722_FILE;
extern M722_FILE __files[];
#define M722_STDERR (&__files[2])
int fprintf(M722_FILE *file, const char *fmt, ...);
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, s32 wrapS, s32 wrapT, s32 filter);

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M722_TREENODE_s {
    struct M722_TREENODE_s *left; /* 0x00 */
    struct M722_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M722_TREENODE;

typedef struct M722_TREE_s {
    u32 size; /* 0x00 */
    M722_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M722_TREENODE *leftmost; /* 0x0C */
} M722_TREE;

typedef struct M722_TREEPAIR_s {
    u32 key;
    void *value;
} M722_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M722_MEMBLOCK_s {
    struct M722_MEMBLOCK_s *next; /* 0x00 */
    struct M722_MEMBLOCK_s *prev; /* 0x04 */
    struct M722_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x10];
} M722_MEMBLOCK;

typedef struct M722_MEMMAN_s {
    M722_MEMBLOCK *freeList; /* 0x00 */
    M722_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M722_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M722_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M722_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M722_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M722_VECTOR;

/* A tagged point or direction (x, y, z, w) on a global list (lbl_1_bss_130); two flags pick
   which lookups find it. Size 0x1C. */
typedef struct M722_TAGPT_s {
    float v[4]; /* 0x00 */
    s32 id : 30; /* 0x10 */
    u8 flagA : 1; /* 0x14 */
    u8 flagB : 1;
    struct M722_TAGPT_s *next; /* 0x18 */
} M722_TAGPT;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M722_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M722_FITVIEW;

typedef struct M722_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M722_FITTARGET;

typedef struct M722_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M722_VECTOR pts; /* 0x34: HuVecF */
    M722_VECTOR rad; /* 0x40: float */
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
} M722_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M722_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M722_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M722_SET_s {
    u32 size; /* 0x00 */
    M722_TREENODE *root; /* 0x04: the header node's left */
    M722_TREENODE *leftmost; /* 0x08 */
} M722_SET;

typedef struct M722_CHNODE_s {
    struct M722_CHNODE_s *left; /* 0x00 */
    struct M722_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    s32 ch; /* 0x0C */
    M722_SET set; /* 0x10 */
} M722_CHNODE;

typedef struct M722_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M722_EVMSG;

typedef struct M722_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M722_EVENT;

typedef struct M722_EVQUEUE_s {
    M722_VECTOR events; /* 0x00: M722_EVENT */
    u8 comp; /* 0x0C */
} M722_EVQUEUE;

typedef struct M722_BROADCASTER_s {
    M722_TREE channels; /* 0x00 */
    M722_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M722_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M722_EVRECV_s {
    void **vtbl;
} M722_EVRECV;

typedef struct M722_EVFUNC_s {
    u8 (*func)(M722_EVRECV *recv, M722_EVMSG *msg);
    M722_EVMSG *msg;
} M722_EVFUNC;

typedef struct M722_INSRESULT_s {
    void *node;
    u8 inserted;
} M722_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M722_CHPAIR_s {
    s32 ch;
    M722_SET set;
} M722_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M722_DEBUGCAM_s {
    M722_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M722_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M722_LINKNODE_s {
    struct M722_LINKNODE_s *prev; /* 0x00 */
    struct M722_LINKNODE_s *next; /* 0x04 */
} M722_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M722_LISTENER_s {
    M722_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M722_LISTENER;

/* scene_shadow.cpp: one Hu3D multi-shadow per set bit, framed around the tagged points it should cover. */
typedef struct M722_SHADOW_s {
    M722_LISTENER listener; /* 0x00 */
    M722_FITVIEW fit; /* 0x10 */
    u16 bits; /* 0x34: shadow cameras */
    u8 useTags : 1; /* 0x36 */
    HuVecF dir; /* 0x38: light direction */
    M722_VECTOR tags[16]; /* 0x44: tag ids to frame, per camera */
    M722_VECTOR points[16]; /* 0x104: extra M722_TAGPT pointers for the next update */
} M722_SHADOW; /* 0x1C4 */

/* An iterator passed by value (the second word is unused). */
typedef struct M722_ITER_s {
    u32 *p;
    u32 pad;
} M722_ITER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M722_GOBJMAN_s {
    M722_TREE lists; /* 0x00: map<s32, M722_LINKNODE *> */
    M722_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M722_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M722_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (OLD_lbl_1_bss_68). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M722_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M722_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M722_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M722_MT;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M722_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} OSSemaphore;
void OSInitSemaphore(OSSemaphore *sem, s32 count);
s32 OSWaitSemaphore(OSSemaphore *sem);
s32 OSSignalSemaphore(OSSemaphore *sem);

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M722_OSTHREAD_s {
    OSThread thread; /* 0x000: 0x310 in this SDK's header, 0x318 in the game's */
    u32 threadPad[2]; /* 0x310 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M722_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M722_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M722_OSTHREAD os; /* 0x008 */
    OSSemaphore sem; /* 0x328 */
    s32 value; /* 0x334 */
} M722_THREAD;

/* A loaded joint motion: its data number and Hu3D motion id. */
typedef struct M722_MOTENT_s {
    u32 dataNum; /* 0x00 */
    s16 motId; /* 0x04 */
} M722_MOTENT;

/* timer.cpp: a minigame timer. */
typedef struct M722_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M722_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M722_MODEL_s {
    s16 id; /* 0x00 */
} M722_MODEL;

/* A model with the joint motions loaded for it (vector of M722_MOTENT at 0x4). */
typedef struct M722_MOTMODEL_s {
    M722_MODEL model; /* 0x00 */
    M722_VECTOR mots; /* 0x04 */
} M722_MOTMODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M722_HOOKOBJ_s {
    M722_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M722_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's OLD_fn_1_1CF64 applies it to a model). */
typedef struct M722_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M722_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M722_CAMMOTION_s {
    M722_MODEL model; /* 0x00 */
    M722_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M722_CAMMOTION;

typedef struct M722_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M722_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M722_CHARMODEL_s {
    M722_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M722_VECTOR motions; /* 0x08: M722_CHARMOT */
} M722_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M722_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M722_CHARMODEL chr; /* 0x04 */
} M722_PLAYER;

typedef struct M722_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M722_CHARMOTFUNC;

/* __register_global_object chain entry. */
typedef struct M722_DTORLINK_s {
    struct M722_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M722_DTORLINK;


/* ---- The game (game.c) ---- */

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M722_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M722_PTMF;

typedef struct M722_TIMEROBJ_s M722_TIMEROBJ;

/* The minigame timer (0x2C, OLD_lbl_1_bss_58). */
struct M722_TIMEROBJ_s {
    M722_EVRECV recv; /* 0x00 */
    M722_LISTENER listener; /* 0x04 */
    MGTIMER *timer; /* 0x14 */
    u8 started; /* 0x18 */
    u8 stopped; /* 0x19 */
    u8 pad1A[2];
    float time; /* 0x1C */
    M722_PTMF state; /* 0x20 */
};

void fn_1_15660(M722_VECTOR *vec, s32 num, void *value);
char **fn_1_25FA8(M722_VECTOR *vec, char **pos);
void fn_1_785C(M722_VECTOR *vec, u32 *pos, s32 num, u32 *value);
double fn_1_E0(double sec);
s32 fn_1_F4(s32 sec);
void fn_1_2D948(void);
s32 fn_1_2DB1C(M722_THREAD *th, s32 value);
HU3D_CAMERA *fn_1_F850(u16 mask);
M722_PANINFO *fn_1_F8B4(u16 mask);
float fn_1_F918(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M722_PANINFO *info);
s32 fn_1_FA6C(float dist);
s16 fn_1_FB60(HuVecF *screen, M722_PANINFO *info);
s32 fn_1_FC50(s32 seNo);
void fn_1_FC78(s32 seNo);
void fn_1_FCA0(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_FCCC(void);
void fn_1_FCD0(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_FD30(s32 layout);
s32 fn_1_10158(u16 camMask, HuVecF *pos);
s16 fn_1_102DC(u16 mask, HuVecF *pos);
void fn_1_10574(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_10954(u16 mask, s32 seId, HuVecF *pos);
void fn_1_10C14(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_10EDC(u16 mask, s32 seId, HuVecF *pos);
void fn_1_112D4(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_116D4(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_119A4(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_11C64(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_11E04(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_11F9C(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_123E8(s32 seNo, s16 pitch);
M722_TREE *fn_1_12420(void);
M722_TREE *fn_1_124A0(M722_TREE *tree, s16 del);
void fn_1_12524(void);
ANIMDATA *fn_1_125C0(u32 dataNum);
M722_TREE *fn_1_12680(void);
void fn_1_12700(void);
void fn_1_1279C(u32 *dataNum, s32 num);
ANIMDATA *fn_1_1288C(u32 dataNum);
void fn_1_12968(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M722_TREE *fn_1_12AB0(M722_TREE *tree, s16 del);
M722_TREEPAIR *fn_1_12B2C(M722_TREE *tree, u32 *key);
void fn_1_12C54(M722_TREENODE **result, M722_TREE *tree, u32 *key);
void fn_1_12D60(M722_TREE *tree, M722_TREENODE *node);
void *fn_1_131C0(M722_TREE *tree);
void *fn_1_131C8(M722_TREE *tree);
M722_TREE *fn_1_131CC(M722_TREE *tree, u8 *comp, u8 *alloc);
M722_TREENODE *fn_1_1320C(M722_TREE *tree, M722_TREENODE *parent, u8 left, u8 leftmost, M722_TREEPAIR *pair);
void fn_1_4AD4(M722_TREENODE *x, M722_TREENODE *root);
M722_TREE *fn_1_13374(M722_TREE *tree, s16 del);
void fn_1_133D0(void *alloc);
void fn_1_133D4(M722_TREE *tree);
void fn_1_133D8(void *alloc, M722_TREENODE *node, s32 num);
void fn_1_13400(void *alloc, void *pair);
void *fn_1_13404(s32 size);
void fn_1_13488(void);
asm s32 fn_1_13554(register void *ptmf);
asm s32 fn_1_13584(register void *a, register void *b);
asm void fn_1_135C0(void);
asm void fn_1_135F4(void);
asm void fn_1_13628(void);
asm void fn_1_13650(void);
asm void *fn_1_13678(register s32 offset, register void *src, register void *dst);
void *fn_1_1369C(u32 size);
void *fn_1_1371C(u32 size);
void fn_1_1379C(void *ptr);
void fn_1_13800(void *ptr);
void *fn_1_13864(M722_MEMMAN *man, M722_MEMBLOCK *block, s32 size);
M722_MEMMAN *fn_1_138F8(void *buf, s32 size);
void fn_1_13948(M722_MEMMAN *man, void *ptr);
void fn_1_13A2C(M722_MEMMAN *man, M722_MEMBLOCK *block);
void fn_1_13A70(M722_MEMMAN *man, void *start, s32 size);
void *fn_1_13AE8(M722_MEMMAN *man, u32 size);
M722_MEMBLOCK *fn_1_13B50(M722_MEMMAN *man, u32 size);
void fn_1_13BA8(M722_CAMERA *cam, float pitch, float yaw);
void fn_1_13C6C(M722_CAMERA *cam, float pitch);
void fn_1_13EC4(M722_CAMERA *cam, float roll);
void fn_1_13F30(M722_CAMERA *cam);
void fn_1_13F8C(M722_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_14034(M722_CAMERA *cam, Mtx out);
void fn_1_14088(M722_CAMERA *cam, HuVecF *ofs);
void fn_1_140F0(M722_CAMERA *cam, HuVecF *ofs);
void fn_1_14144(M722_CAMERA *cam);
void fn_1_141D8(M722_CAMERA *cam, HuVecF *pos);
void fn_1_14244(M722_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_142FC(M722_CAMERA *cam, u16 bit);
void fn_1_1433C(M722_CAMERA *cam, u16 bit);
void fn_1_1437C(M722_CAMERA *cam);
float fn_1_143B4(M722_CAMERA *cam, M722_FITVIEW *view, M722_VECTOR *targets);
M722_CAMFIT *fn_1_14480(M722_CAMFIT *fit, s16 del);
M722_VECTOR *fn_1_1454C(M722_VECTOR *vec, s16 del);
M722_VECTOR *fn_1_145E0(M722_VECTOR *vec, s16 del);
float fn_1_1466C(M722_CAMERA *cam, M722_FITVIEW *view, M722_FITTARGET *target);
void fn_1_148C8(M722_CAMFIT *fit, M722_CAMERA *cam, M722_FITVIEW *view, M722_VECTOR *targets);
s32 fn_1_14958(M722_CAMFIT *fit, M722_CAMERA *cam, M722_VECTOR *targets);
void fn_1_14B20(M722_CAMFIT *fit, M722_FITVIEW *view);
void fn_1_14CC0(M722_CAMFIT *fit);
void fn_1_14F98(M722_CAMFIT *fit);
void fn_1_1506C(M722_CAMFIT *fit, M722_FITVIEW *view);
void fn_1_1537C(M722_CAMFIT *fit, M722_CAMERA *cam);
void fn_1_15444(M722_FITVIEW *view);
void fn_1_154D8(M722_FITVIEW *view, u16 bit);
void fn_1_15550(M722_FITVIEW *view, u16 bit);
M722_VECTOR *fn_1_155A8(M722_VECTOR *vec, s16 del);
M722_VECTOR *fn_1_15608(M722_VECTOR *vec, s16 del);
void fn_1_15758(M722_VECTOR *vec, u32 num);
void fn_1_1588C(M722_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void fn_1_15E80(M722_VECTOR *vec, u32 num);
void fn_1_160A4(M722_VECTOR *vec);
void *fn_1_16100(M722_VECTOR *vec, s16 del);
M722_TAGPT *fn_1_161A4(M722_TAGPT *pt, s32 id);
M722_TAGPT *fn_1_1621C(M722_TAGPT *pt, M722_TAGPT *src);
M722_TAGPT *fn_1_16260(M722_TAGPT *pt, float *v, s32 id);
M722_TAGPT *fn_1_162F4(M722_TAGPT *pt, HuVecF *v, s32 id);
void fn_1_16390(M722_TAGPT *pt, M722_TAGPT *src);
void fn_1_163F8(M722_TAGPT *pt, float *v);
void fn_1_1641C(M722_TAGPT *pt, HuVecF *v);
M722_TAGPT *fn_1_16438(M722_TAGPT *pt, s16 del);
void fn_1_1648C(M722_VECTOR *out, s32 id);
void fn_1_1654C(M722_VECTOR *out, s32 id);
void fn_1_1660C(M722_TAGPT *pt);
void fn_1_1662C(M722_TAGPT *pt);
void fn_1_16668(M722_TAGPT *pt, s32 id);
void fn_1_16678(M722_TAGPT *pt);
void fn_1_1668C(M722_TAGPT *pt);
void fn_1_166A0(M722_TAGPT *pt);
void fn_1_166B4(M722_TAGPT *pt);
M722_CAMMOTION *fn_1_166C8(M722_CAMMOTION *cam, u32 dataNum, u16 camBit);
M722_CAMMOTION *fn_1_16760(M722_CAMMOTION *cam, s16 del);
void fn_1_167F0(M722_CAMMOTION *cam, u16 camBit);
void fn_1_1687C(M722_CAMMOTION *cam, u16 camBit);
void fn_1_168D8(M722_CAMMOTION *cam);
u8 fn_1_1692C(M722_CAMMOTION *cam);
float fn_1_16960(M722_CAMMOTION *cam);
void fn_1_169D8(M722_CAMMOTION *cam);
void fn_1_16A38(M722_LISTENER *listener);
M722_CAMMOTION *fn_1_16A40(M722_LISTENER *listener, s16 del);
M722_CHARMODEL *fn_1_16A48(M722_CHARMODEL *chr, s32 charNo, s32 type);
M722_VECTOR *fn_1_16AD4(M722_VECTOR *vec, s16 del);
M722_VECTOR *fn_1_16B34(M722_VECTOR *vec, s16 del);
M722_CHARMODEL *fn_1_16B8C(M722_CHARMODEL *chr);
M722_CHARMODEL *fn_1_16BE4(M722_CHARMODEL *chr, s16 del);
void fn_1_16CF8(M722_CHARMODEL *chr, s16 id, s32 charNo);
void fn_1_16D3C(M722_CHARMODEL *chr, u32 dataNum);
void fn_1_16DCC(M722_CHARMODEL *chr, u32 *dataNum, s32 num);
void fn_1_16E84(M722_CHARMODEL *chr, u32 dataNum, u32 attr);
void fn_1_16F54(M722_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr);
void fn_1_17044(M722_CHARMODEL *chr, u32 dataNum, u16 attr);
void fn_1_17080(M722_CHARMODEL *chr, float time);
float fn_1_170BC(M722_CHARMODEL *chr);
float fn_1_17128(M722_CHARMODEL *chr);
u8 fn_1_1715C(M722_CHARMODEL *chr);
u32 fn_1_171A0(M722_CHARMODEL *chr);
void fn_1_171DC(M722_CHARMODEL *chr, u32 dataNum);
void fn_1_17230(M722_CHARMODEL *chr);
void fn_1_17278(M722_CHARMODEL *chr);
u8 fn_1_172C0(M722_CHARMOT *entry, u32 dataNum);
s16 fn_1_172D4(M722_CHARMODEL *chr, u32 dataNum);
void fn_1_17468(M722_CHARMOT *begin, M722_CHARMOT *end, M722_CHARMOTFUNC *func);
void fn_1_174E0(M722_VECTOR *vec, M722_CHARMOT *pos, s32 num, M722_CHARMOT *value);
void *fn_1_17B18(M722_VECTOR *vec, s16 del);
void fn_1_17BA4(M722_VECTOR *vec);
void fn_1_17C00(void);
void fn_1_17C04(void);
M722_DEBUGCAM *fn_1_17C08(M722_DEBUGCAM *dbg);
void fn_1_17C6C(M722_DEBUGCAM *dbg, s32 a, s32 b);
M722_CAMERA *fn_1_17C70(M722_CAMERA *dst, M722_CAMERA *src);
M722_BROADCASTER *fn_1_17CD0(M722_BROADCASTER *bc);
M722_EVQUEUE *fn_1_17D88(M722_EVQUEUE *queue, s16 del);
M722_EVQUEUE *fn_1_17DF0(M722_EVQUEUE *queue, s16 del);
M722_VECTOR *fn_1_17E50(M722_VECTOR *vec, s16 del);
M722_TREE *fn_1_17EA8(M722_TREE *map, s16 del);
M722_BROADCASTER *fn_1_17F2C(M722_BROADCASTER *bc, s16 del);
void fn_1_17FF8(M722_TREE *map, s32 ch, void *value);
M722_CHPAIR *fn_1_181A4(M722_CHPAIR *pair, s16 del);
M722_CHPAIR *fn_1_18238(M722_CHPAIR *pair, s16 del);
void fn_1_182CC(M722_TREE *map, void *value);
void *fn_1_1835C(void *owner);
void *fn_1_18430(void *owner, s16 del);
void fn_1_18534(void);
void fn_1_18604(M722_BROADCASTER *bc, M722_EVMSG *msg);
u8 fn_1_187CC(M722_EVRECV *recv, M722_EVMSG *msg);
void fn_1_1880C(M722_EVMSG *msg, float delay);
M722_EVRECV *fn_1_18A88(M722_EVRECV *recv);
M722_EVRECV *fn_1_18AA4(M722_EVRECV *recv, s16 del);
void fn_1_18B90(M722_EVRECV *recv, s32 ch);
void fn_1_18BE4(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_18EA8(s32 ch, s32 p1, float delay);
M722_TREE *fn_1_19160(M722_TREE *map, s16 del);
M722_SET *fn_1_191DC(M722_SET *set, s16 del);
u8 fn_1_19258(M722_SET *set, void **value);
void fn_1_192F4(M722_CHNODE **result, M722_TREE *map, s32 *ch);
void fn_1_19400(M722_TREENODE **it);
void fn_1_194B8(M722_TREE *map, M722_CHNODE *node);
void *fn_1_19C80(void *tree);
void *fn_1_19C88(void *tree);
void *fn_1_19C8C(void *tree);
void *fn_1_19C94(void *tree);
void fn_1_19C98(M722_INSRESULT *result, M722_TREE *map, void *pair);
void *fn_1_19DEC(M722_TREE *map, u8 *comp, u8 *alloc);
void fn_1_19E2C(M722_SET *set, M722_TREENODE *node);
void fn_1_1A28C(M722_INSRESULT *result, M722_SET *set, void **value);
M722_SET *fn_1_1A3C8(M722_SET *dst, M722_SET *src);
void *fn_1_1A4CC(M722_SET *set, u8 *comp, u8 *alloc);
void fn_1_1A50C(M722_TREENODE **result, M722_SET *set, void **value);
M722_CHNODE *fn_1_1A5F4(M722_TREE *map, M722_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M722_TREENODE *fn_1_1A734(M722_SET *set, M722_TREENODE *parent, u8 left, u8 leftmost, void **value);
M722_TREENODE *fn_1_1A880(M722_SET *set, M722_TREENODE *src);
void fn_1_1AF70(u32 *parentColor, u8 red);
void fn_1_1AF9C(M722_TREENODE *node, u8 red);
u8 fn_1_1AFC8(M722_TREENODE *node);
void fn_1_1AFF8(u32 *parentColor, M722_TREENODE *parent);
void fn_1_1B00C(M722_SET *set, M722_TREENODE **it);
void fn_1_1B148(M722_TREENODE *z, M722_TREENODE *root);
void *fn_1_1BF28(void *pair, s32 ch, M722_SET *set);
M722_SET *fn_1_1BF80(M722_SET *set, s16 del);
void *fn_1_1C004(void *owner, s16 del);
M722_EVRECV *fn_1_1C060(M722_EVRECV *recv, s16 del);
float fn_1_1EB0(float frames);
void fn_1_1C0B8(void *alloc);
void fn_1_1C0BC(void *alloc);
void fn_1_1C0C0(void *alloc);
void fn_1_1C0C4(void *alloc);
void fn_1_1C0C8(void *alloc);
void fn_1_1C0CC(void *alloc, void *ptr);
void fn_1_1C0F4(void *alloc);
void fn_1_1C0F8(void *alloc, void *ptr);
void fn_1_1C120(void *alloc, void *pair);
void fn_1_1C14C(void *alloc, M722_CHPAIR *dst, M722_CHPAIR *src);
void *fn_1_1C1A0(M722_CHPAIR *dst, M722_CHPAIR *src);
M722_SET *fn_1_1C1EC(M722_SET *dst, M722_SET *src);
void fn_1_1C228(void *alloc, u32 *ptr, u32 *value);
void *fn_1_1C25C(void *alloc, u32 num);
void *fn_1_1C2C0(M722_VECTOR *vec, s16 del);
void fn_1_1C34C(M722_VECTOR *vec);
void fn_1_1C3A8(M722_VECTOR *vec, M722_EVENT *first, M722_EVENT *last, u8 *alloc);
void fn_1_1C528(M722_VECTOR *vec, M722_EVENT *pos, s32 num, M722_EVENT *value);
void fn_1_1CC2C(M722_EVQUEUE *queue);
void fn_1_1CCB0(M722_EVQUEUE *queue, M722_EVENT *event);
M722_EVQUEUE *fn_1_1CD44(M722_EVQUEUE *queue, u8 *comp, M722_VECTOR *src);
void fn_1_1CE28(M722_EVENT *first, M722_EVENT *last, u8 *comp);
void fn_1_1CF50(M722_EVENT *first, M722_EVENT *last, u8 *comp);
void fn_1_1D074(M722_EVENT *first, M722_EVENT *last, u8 *comp);
void fn_1_1D1FC(M722_EVENT *first, s32 len, s32 hole, M722_EVENT *value, u8 *comp);
void *fn_1_1D2E8(void *a, void *b);
void fn_1_1D2F0(char *msg);
M722_LISTENER *fn_1_1D32C(M722_LISTENER *obj, s32 eventId);
M722_LISTENER *fn_1_1D3B0(M722_LISTENER *obj, s16 del);
M722_LISTENER *fn_1_1D408(M722_LISTENER *obj, s16 del);
M722_GOBJMAN *fn_1_1D474(M722_GOBJMAN *man);
M722_TREE *fn_1_1D500(M722_TREE *map, s16 del);
M722_GOBJMAN *fn_1_1D584(M722_GOBJMAN *man, s16 del);
void fn_1_1D7B0(M722_GOBJMAN *man, M722_LISTENER *obj);
void fn_1_1D898(M722_LINKNODE *node);
void fn_1_1D8CC(M722_GOBJMAN *man, M722_TREEPAIR *pair);
void fn_1_1DA38(void);
void fn_1_1DBE8(s32 id, void (*func)(void));
void fn_1_1DCF0(s32 id, void (*func)(void));
M722_LINKNODE *fn_1_1DDF8(s32 id);
s32 fn_1_1DE84(s32 id);
void fn_1_1DF78(s32 id, M722_VECTOR *out);
M722_TREE *fn_1_1E0A8(M722_TREE *map, s16 del);
M722_TREE *fn_1_1E124(M722_TREE *map, s16 del);
M722_TREE *fn_1_1E1A8(M722_TREE *map, s16 del);
void fn_1_1E224(M722_TREENODE **result, M722_TREE *map, s32 *key);
M722_TREEPAIR *fn_1_1E330(M722_TREE *map, s32 *key);
u8 fn_1_1E458(M722_TREE *map, s32 *key);
void fn_1_1E59C(M722_TREENODE **result, M722_TREE *map, s32 *key);
void fn_1_1E6A8(M722_TREE *map, M722_TREENODE *node);
void *fn_1_1EB08(void *tree);
void *fn_1_1EB10(void *tree);
void fn_1_1EB14(M722_INSRESULT *result, M722_TREE *map, M722_TREEPAIR *pair);
void fn_1_1EC68(M722_TREE *map, u8 *comp, u8 *alloc);
void fn_1_1ECA8(M722_TREE *map, M722_TREENODE *node);
void *fn_1_1F108(void *tree);
void *fn_1_1F110(void *tree);
void fn_1_1F114(M722_INSRESULT *result, M722_TREE *map, M722_TREEPAIR *pair);
void fn_1_1F268(M722_TREE *map, u8 *comp, u8 *alloc);
M722_TREENODE *fn_1_1F2A8(M722_TREE *map, M722_TREENODE *parent, u8 left, u8 leftmost, M722_TREEPAIR *pair);
M722_TREENODE *fn_1_1F410(M722_TREE *map, M722_TREENODE *parent, u8 left, u8 leftmost, M722_TREEPAIR *pair);
void fn_1_1F578(M722_TREE *map, M722_TREENODE **it);
void *fn_1_1F6B4(void *obj, s16 del);
void fn_1_1F710(M722_LINKNODE *list, void (*func)(M722_LINKNODE *));
M722_LINKNODE *fn_1_1F800(M722_LINKNODE *node, s16 del);
void fn_1_1F858(void *alloc);
void fn_1_1F85C(void *alloc);
void fn_1_1F860(void *alloc);
void fn_1_1F864(void *alloc);
void fn_1_1F868(void *alloc, void *ptr);
void fn_1_1F890(void *alloc);
void fn_1_1F894(void *alloc, void *ptr);
void fn_1_1F8BC(void *alloc);
M722_HOOKOBJ *fn_1_1F8C0(M722_HOOKOBJ *obj);
M722_HOOKOBJ *fn_1_1F914(M722_HOOKOBJ *obj, s16 del);
void fn_1_1F988(HU3D_MODEL *model, Mtx *mtx);
void fn_1_1F9CC(GXTexObj *obj, void *image, u16 w, u16 h, GXTexFmt fmt, GXTexWrapMode wrapS, GXTexWrapMode wrapT, s32 mips, s32 aniso);
void fn_1_1FB2C(GXTexObj *obj, GXTexMapID map);
GXTexFmt fn_1_1FB5C(GXTexObj *obj);
void fn_1_1FB84(void);
void fn_1_226BC(M722_LINKNODE *node);
M722_LINKNODE *fn_1_226C8(M722_LINKNODE *node, s16 del);
void fn_1_2272C(M722_LINKNODE *node);
void fn_1_22750(M722_LINKNODE *node, M722_LINKNODE *head);
void fn_1_22780(M722_LINKNODE *node, M722_LINKNODE *head);
void fn_1_227B0(M722_LINKNODE *src, M722_LINKNODE *dst);
void fn_1_22838(M722_LINKNODE *list, u8 (*comp)(M722_LINKNODE *, M722_LINKNODE *));
M722_LINKNODE *fn_1_228F0(u8 (*comp)(M722_LINKNODE *, M722_LINKNODE *), M722_LINKNODE *list);
M722_LINKNODE *fn_1_22F98(M722_LINKNODE **list);
M722_LINKNODE *fn_1_22FEC(u8 (*comp)(M722_LINKNODE *, M722_LINKNODE *), M722_LINKNODE *a, M722_LINKNODE *b);
M722_MGCORE *fn_1_23098(M722_MGCORE *core);
M722_MGCORE *fn_1_2311C(M722_MGCORE *core, s16 del);
void fn_1_23224(M722_MGCORE *core, s32 objMax, s32 prio);
void fn_1_232A8(M722_MGCORE *core);
void fn_1_23310(void);
void fn_1_23324(OMOBJ *obj);
u8 fn_1_233C8(M722_MGCORE *core);
void fn_1_23434(OMOBJ *obj);
void fn_1_23530(s32 player);
BOOL fn_1_235A4(s32 player);
void fn_1_23618(void);
void fn_1_23678(void);
BOOL fn_1_236D8(void);
void fn_1_23754(void);
void fn_1_23934(s32 mes);
void fn_1_239B4(void);
void fn_1_239E0(void);
void fn_1_23A0C(void);
void fn_1_23A30(void);
void fn_1_23A34(M722_THREAD *thread);
void fn_1_23A94(M722_THREAD *thread);
void *fn_1_23AF4(void *obj, s16 del);
void fn_1_23B50(void);
void fn_1_23BD0(M722_MGCORE *core);
void fn_1_24380(M722_MODEL *model);
M722_MODEL *fn_1_243FC(M722_MODEL *model, void *data);
M722_MODEL *fn_1_24498(M722_MODEL *model, u32 dataNum);
void fn_1_244DC(M722_MODEL *model, u32 dataNum);
M722_MODEL *fn_1_2457C(M722_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_24618(s32 type);
M722_MODEL *fn_1_24684(M722_MODEL *model, s32 charNo, s32 type);
M722_MODEL *fn_1_24798(M722_MODEL *model, M722_MODEL *src);
M722_MODEL *fn_1_24848(M722_MODEL *model, M722_MODEL *src);
void fn_1_248FC(M722_MODEL *model, s16 id);
void fn_1_24944(M722_MODEL *model, u32 attr);
void fn_1_2497C(M722_MODEL *model, u32 attr);
u32 fn_1_249B4(M722_MODEL *model);
void fn_1_249E8(M722_MODEL *model, M722_XFORMOBJ *obj);
void fn_1_24A64(M722_MODEL *model, HuVecF *pos);
void fn_1_24AAC(M722_MODEL *model, HuVecF *pos);
void fn_1_24AF4(M722_MODEL *model, HuVecF *rot);
void fn_1_24B3C(M722_MODEL *model, HuVecF *rot);
void fn_1_24B84(M722_MODEL *model, float rotY);
float fn_1_24BD4(M722_MODEL *model);
void fn_1_24C10(M722_MODEL *model, HuVecF *scale);
void fn_1_24C58(M722_MODEL *model, float scale);
void fn_1_24CA0(M722_MODEL *model, float tpLvl);
void fn_1_24CD8(M722_MODEL *model, s16 layer);
void fn_1_24D10(M722_MODEL *model, u16 camBit);
u8 fn_1_24D48(M722_MODEL *model, u16 camBit);
s16 fn_1_24D94(M722_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
s32 fn_1_24DFC(M722_MODEL *model, u8 dynamic);
void fn_1_24E40(M722_MODEL *model, HuVecF *amb);
void fn_1_24E84(M722_MODEL *model, void *hookData);
MtxPtr fn_1_24EA4(M722_MODEL *model);
void fn_1_24EC4(M722_MODEL *model, Mtx mtx);
void fn_1_24F2C(M722_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_24F70(M722_MODEL *model, char *objName);
void fn_1_24FBC(M722_MODEL *model, M722_VECTOR *out);
void fn_1_25068(M722_MODEL *model, M722_VECTOR *out, char *exclude);
M722_VECTOR *fn_1_25100(M722_VECTOR *vec, s16 del);
M722_VECTOR *fn_1_25194(M722_VECTOR *vec, s16 del);
void fn_1_25220(M722_MODEL *model, M722_VECTOR *out, M722_VECTOR *exclude);
void fn_1_2539C(M722_MODEL *model);
void fn_1_253CC(M722_MODEL *model, char *objName);
void fn_1_25430(M722_MODEL *model, char *objName);
void fn_1_25494(M722_MODEL *model);
void fn_1_254C4(M722_MODEL *model);
void fn_1_254F4(M722_MODEL *model, char *objName);
void fn_1_2552C(M722_MODEL *model);
void fn_1_2555C(M722_MODEL *model, char *objName);
void fn_1_255C0(M722_MODEL *model, char *objName);
void fn_1_25620(M722_MODEL *model, char *objName);
void fn_1_25680(M722_MODEL *model, char *objName);
void fn_1_25714(M722_MODEL *model, char *objName);
HuVecF *fn_1_257A8(M722_MODEL *model, char *objName, HuVecF *pos);
void fn_1_257F8(M722_MODEL *model, float time);
void fn_1_25830(M722_MODEL *model, float time);
void fn_1_25868(M722_MODEL *model, float time);
void fn_1_258A0(M722_MODEL *model, float start, float end);
float fn_1_25918(M722_MODEL *model);
float fn_1_2599C(M722_MODEL *model);
float fn_1_259D0(M722_MODEL *model);
float fn_1_25A04(M722_MODEL *model);
float fn_1_25A38(M722_MODEL *model);
float fn_1_25A6C(M722_MODEL *model);
void fn_1_25AA0(M722_MODEL *model, float speed, u8 perSecond);
void fn_1_25BA8(M722_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_25C48(M722_MODEL *model);
u8 fn_1_25CB0(M722_MODEL *model);
u8 fn_1_25DD8(M722_MODEL *model);
void fn_1_25E1C(M722_MODEL *model);
void fn_1_25E4C(M722_MODEL *model);
void fn_1_25E7C(M722_MODEL *model, char *objName, u32 attr);
void fn_1_25EBC(M722_MODEL *model, char *objName, s16 hookId);
void fn_1_25EFC(M722_MODEL *model);
void fn_1_25F2C(M722_MODEL *model, char *objName, s16 id);
void fn_1_25F80(void);
void fn_1_25F94(void);
M722_MOTMODEL *fn_1_26038(M722_MOTMODEL *mm, u32 dataNum);
M722_VECTOR *fn_1_260A4(M722_VECTOR *vec, s16 del);
M722_VECTOR *fn_1_26104(M722_VECTOR *vec, s16 del);
M722_MOTMODEL *fn_1_2615C(M722_MOTMODEL *mm, M722_MODEL *src);
M722_MOTMODEL *fn_1_261C8(M722_MOTMODEL *mm, s16 del);
void fn_1_26254(M722_MOTMODEL *mm, u32 dataNum);
void fn_1_262F0(M722_MOTMODEL *mm, u32 *list, s32 num);
void fn_1_263B4(M722_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_264A8(M722_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr);
void fn_1_265BC(M722_MOTMODEL *mm, u32 dataNum);
void fn_1_26634(M722_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_26704(M722_MOTMODEL *mm, u32 dataNum, u16 attr);
u8 fn_1_26740(M722_MOTMODEL *mm);
u8 fn_1_26784(M722_MOTENT *ent, u32 dataNum);
s16 fn_1_26798(M722_MOTMODEL *mm, u32 dataNum);
void fn_1_26914(M722_VECTOR *vec, M722_MOTENT *pos, u32 num, M722_MOTENT *value);
M722_VECTOR *fn_1_26F4C(M722_VECTOR *vec, s16 del);
void fn_1_26FD8(M722_VECTOR *vec);
void fn_1_281D4(M722_MT *mt, u32 seed);
void fn_1_28248(M722_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_2840C(M722_MT *mt);
s32 fn_1_28598(M722_MT *mt);
float fn_1_28730(M722_MT *mt);
float fn_1_288F4(M722_MT *mt);
float fn_1_28AB8(M722_MT *mt);
double fn_1_28C8C(M722_MT *mt);
float fn_1_29004(M722_MT *mt);
M722_PLAYER *fn_1_292B4(M722_PLAYER *player, s32 playerNo, s32 type);
M722_PLAYER *fn_1_2931C(M722_PLAYER *player, s16 del);
void fn_1_29374(M722_PLAYER *player, s32 playerNo);
s32 fn_1_2937C(M722_PLAYER *player);
s16 fn_1_293E4(M722_PLAYER *player);
s16 fn_1_29400(M722_PLAYER *player);
u8 fn_1_2941C(M722_PLAYER *player);
s16 fn_1_29448(M722_PLAYER *player);
void fn_1_29464(M722_PLAYER *player, s32 kind, s16 time);
BOOL fn_1_29534(void);
M722_VECTOR *fn_1_296EC(M722_VECTOR *vec, s16 del);
M722_VECTOR *fn_1_29780(M722_VECTOR *vec, s16 del);
u16 fn_1_2980C(M722_PLAYER *player);
u16 fn_1_298BC(M722_PLAYER *player);
u16 fn_1_2996C(M722_PLAYER *player);
float fn_1_29A1C(M722_PLAYER *player);
float fn_1_29AE4(M722_PLAYER *player);
float fn_1_29BAC(M722_PLAYER *player);
float fn_1_29C74(M722_PLAYER *player);
float fn_1_29D3C(M722_PLAYER *player);
float fn_1_29E04(M722_PLAYER *player);
u8 fn_1_29ECC(M722_PLAYER *player);
u8 fn_1_29F78(M722_PLAYER *player);
u8 fn_1_2A024(M722_PLAYER *player);
u16 fn_1_2A0D0(M722_PLAYER *player);
u16 fn_1_2A17C(M722_PLAYER *player);
float fn_1_2A228(M722_PLAYER *player);
void fn_1_2A278(u8 on);
M722_VECTOR *fn_1_2A288(M722_VECTOR *vec, s16 del);
void fn_1_2A30C(M722_VECTOR *vec, u32 num, u16 *value);
void fn_1_2A408(M722_VECTOR *vec, s16 *pos, s32 num, s16 *value);
void fn_1_2A7B8(u32 seed);
s32 fn_1_2A7E8(void);
s32 fn_1_2A810(s32 max);
float fn_1_2A86C(void);
float fn_1_2A894(float max);
float fn_1_2A8CC(float min, float max);
void fn_1_2A91C(void);
/* types and functions taken from other minigames' libraries */
typedef struct M722_CAMHOOK_s {
    void (*func)(s16 cam, s16 layer, void *data);
    void *data;
} M722_CAMHOOK;

typedef struct M722_HLNODE_s {
    struct M722_HLNODE_s *prev; /* 0x00 */
    struct M722_HLNODE_s *next; /* 0x04 */
} M722_HLNODE;

typedef struct M722_HOOKLIST_s {
    u32 size; /* 0x00 */
    M722_HLNODE head; /* 0x04 */
} M722_HOOKLIST;

typedef struct M722_PTROWNER_s {
    s32 unk0; /* 0x00 */
    void *ptr; /* 0x04 */
} M722_PTROWNER;

typedef struct M722_PLANE_s {
    HuVecF n;
    float d;
} M722_PLANE;

typedef struct M722_QUAT_s {
    float x, y, z, w;
} M722_QUAT;

typedef struct M722_HOOKNODE_s {
    M722_HLNODE link; /* 0x00 */
    M722_CAMHOOK *hook; /* 0x08 */
} M722_HOOKNODE;



M722_VECTOR *fn_1_147A8(M722_VECTOR *vec, s16 del);
M722_VECTOR *fn_1_1483C(M722_VECTOR *vec, s16 del);
void fn_1_15660(M722_VECTOR *vec, s32 num, void *value);
void fn_1_1B148(M722_TREENODE *z, M722_TREENODE *root);
M722_VECTOR *fn_1_1FC2C(M722_VECTOR *vec, s16 del);;
M722_VECTOR *fn_1_1FC8C(M722_VECTOR *vec, s16 del);;
void **fn_1_1FF0C(void **owner, s16 del);
M722_VECTOR *fn_1_206AC(M722_VECTOR *vec, s16 del);
void fn_1_20738(M722_VECTOR *vec);
void fn_1_20794(void);
void fn_1_207D8(void);
void fn_1_20814(s32 cam, s32 layer, void (*func)(s16 cam, s16 layer, void *data), void *data);
void fn_1_208B0(M722_TREE *mgr, s32 cam, s32 layer, M722_CAMHOOK *hook);
M722_HOOKLIST *fn_1_20A6C(M722_HOOKLIST *list, s16 del);
void fn_1_20AFC(s16 layer);
void fn_1_20C6C(M722_TREE *mgr);
void fn_1_20D50(M722_TREE *layers, s32 camBit);
void fn_1_20E54(M722_HOOKLIST *list);
M722_TREE *fn_1_20EF0(M722_TREE *mgr);
M722_TREE *fn_1_20F44(M722_TREE *tree, s16 del);
M722_TREE *fn_1_20FC8(M722_TREE *mgr, s16 del);
M722_HOOKLIST *fn_1_21074(M722_HOOKLIST *list, s16 del);
M722_HLNODE **fn_1_210FC(M722_HLNODE **result, M722_HOOKLIST *list, M722_HLNODE **first, M722_HLNODE **last);
void fn_1_211D8(M722_HLNODE **result, M722_HOOKLIST *list, M722_HLNODE **pos, M722_CAMHOOK **hook);
M722_HOOKLIST *fn_1_2134C(M722_HOOKLIST *list);
M722_TREE *fn_1_21380(M722_TREE *tree, s16 del);
M722_TREE *fn_1_213FC(M722_TREE *tree, s16 del);
void fn_1_21478(M722_TREENODE **result, M722_TREE *tree, u32 *key);
void fn_1_21584(M722_TREENODE **result, M722_TREE *tree, u32 *key);
void fn_1_21690(M722_TREE *tree, M722_TREENODE *node);
void *fn_1_21AF0(M722_TREE *tree);
void *fn_1_21AF8(M722_TREE *tree);
void fn_1_21AFC(M722_INSRESULT *result, M722_TREE *map, M722_TREEPAIR *pair);
M722_TREE *fn_1_21C50(M722_TREE *tree, u8 *comp, u8 *alloc);
void fn_1_21C90(M722_TREE *tree, M722_TREENODE *node);
void *fn_1_220F0(M722_TREE *tree);
void *fn_1_220F8(M722_TREE *tree);
void fn_1_220FC(M722_INSRESULT *result, M722_TREE *map, M722_TREEPAIR *pair);
M722_TREE *fn_1_22250(M722_TREE *tree, u8 *comp, u8 *alloc);
M722_TREENODE *fn_1_22290(M722_TREE *tree, M722_TREENODE *parent, u8 left, u8 leftmost, M722_TREEPAIR *pair);
M722_TREENODE *fn_1_223F8(M722_TREE *tree, M722_TREENODE *parent, u8 left, u8 leftmost, M722_TREEPAIR *pair);
M722_TREE *fn_1_22560(M722_TREE *mgr, s16 del);
M722_PTROWNER *fn_1_225BC(M722_PTROWNER *owner, s16 del);
void fn_1_22654(void *alloc);
void fn_1_22658(void *alloc);
void fn_1_2265C(void *alloc);
void fn_1_22660(void *alloc);
void fn_1_22664(void *alloc, M722_TREENODE *node, s32 num);
void fn_1_2268C(void *alloc, u32 *key);
void fn_1_22690(void *alloc, M722_TREENODE *node, s32 num);
void fn_1_226B8(void *alloc, u32 *key);
float fn_1_23BD4(float a, float b);
float fn_1_23C8C(float a, float b, float max);
void fn_1_23DF0(HuVecF *out, M722_QUAT *q, s32 axis);
void fn_1_24024(M722_QUAT *q, HuVecF *from, HuVecF *to);
char **fn_1_25FA8(M722_VECTOR *vec, char **pos);
M722_TREE *fn_1_2709C(M722_TREE *tree, s16 del);;
M722_TREE *fn_1_2748C(M722_TREE *tree, s16 del);;
void fn_1_2760C(M722_TREE *tree, M722_TREENODE *node);;
M722_TREE *fn_1_27D00(M722_TREE *tree, u8 *comp, u8 *alloc);;
void fn_1_291D4(M722_PLANE *plane, HuVecF *a, HuVecF *b, HuVecF *c);
void fn_1_29258(M722_PLANE *plane, HuVecF *normal, HuVecF *point);


/* A display list recorded in the cache's buffer. */
typedef struct M722_GXLIST_s {
    void *buf; /* 0x00 */
    u32 size; /* 0x04 */
} M722_GXLIST;

typedef struct M722_GXENTRY_s {
    u32 key; /* 0x00 */
    M722_GXLIST dl; /* 0x04 */
} M722_GXENTRY;

/* Display list cache (lib 1FB88): lists recorded once into one buffer, replayed by key. */
typedef struct M722_GXCACHE_s {
    u8 *base; /* 0x00 */
    M722_VECTOR list; /* 0x04: M722_GXENTRY */
    u8 *cur; /* 0x10 */
    u32 remain; /* 0x14 */
} M722_GXCACHE;

/* Shared, reference-counted text of a string. */
typedef struct M722_STRREP_s {
    u32 len; /* 0x00 */
    u32 cap; /* 0x04 */
    u32 refs; /* 0x08 */
    char *data; /* 0x0C */
} M722_STRREP;

typedef struct M722_STRING_s {
    M722_STRREP *rep; /* 0x00 */
} M722_STRING;

/* Model object matrix tracker (lib 27034): the matrix of one object of a model, and a map
   from each registered matrix to its offset from the object's matrix. */
typedef struct M722_OBJMTX_s {
    s16 model; /* 0x00 */
    Mtx mtx; /* 0x04 */
    HuVecF pos; /* 0x34 */
    M722_STRING name; /* 0x40 */
    M722_TREE mtxs; /* 0x44: key Mtx *, value Mtx * (allocated offset) */
} M722_OBJMTX;

static inline char *M722_StrData(M722_STRING *str)
{
    M722_STRREP *rep = str->rep;
    char *data = rep->data;
    return data;
}

M722_GXCACHE *fn_1_1FB88(M722_GXCACHE *cache, u32 size);
M722_GXCACHE *fn_1_1FCE4(M722_GXCACHE *cache, s16 del);
BOOL fn_1_1FD64(M722_GXCACHE *cache, u32 key);
void fn_1_1FE5C(M722_GXLIST *dl);
void fn_1_1FE90(M722_GXCACHE *cache);
void fn_1_1FF60(M722_VECTOR *vec, M722_GXENTRY *pos, u32 num, M722_GXENTRY *value);
M722_OBJMTX *fn_1_27034(M722_OBJMTX *obj, s16 model, char *name);
M722_OBJMTX *fn_1_27120(M722_OBJMTX *obj, s16 del);
void fn_1_27214(M722_OBJMTX *obj, Mtx *dst);
void fn_1_272A0(M722_OBJMTX *obj, Mtx *dst);
void fn_1_27350(M722_OBJMTX *obj);
void fn_1_273B8(M722_OBJMTX *obj);
void fn_1_27508(M722_TREENODE **result, M722_TREE *tree, u32 *key);
void *fn_1_27A6C(M722_TREE *tree);
void *fn_1_27A74(M722_TREE *tree);
void fn_1_27A78(M722_TREE *map, M722_TREENODE **it);
void fn_1_27BB4(M722_INSRESULT *result, M722_TREE *map, M722_TREEPAIR *pair);
M722_TREENODE *fn_1_27D40(M722_TREE *map, M722_TREENODE *parent, u8 left, u8 leftmost, M722_TREEPAIR *pair);
M722_STRING *fn_1_27EA8(M722_STRING *str, s16 del);
M722_STRING *fn_1_27F84(M722_STRING *str, char *s, u8 *alloc);
M722_STRREP *fn_1_2802C(M722_STRING *str, char *first, char *last, u8 *alloc, u8 *alloc2);
void fn_1_281A0(void *a, void *b);
void fn_1_281A4(void *a, void *b);
void fn_1_281A8(void *alloc, void *p, s32 num);
void fn_1_281D0(void *a, void *b);


/* ---- shadow (from m741DLL) ---- */


HuVecF *fn_1_2B38C(HuVecF *dir, HuVecF *up);
float fn_1_2B428(HuVecF *eye, HuVecF *dir, HuVecF *target, float half, float ang);
void fn_1_2B4CC(s16 bit, HuVecF *dir, HuVecF *target, float w, float h, float fov);
M722_SHADOW *fn_1_2B738(M722_SHADOW *shadow, u16 bits, HuVecF *dir, float fov);
M722_SHADOW *fn_1_2B950(M722_SHADOW *shadow, s16 del);
void fn_1_2B9E4(M722_SHADOW *shadow);
void fn_1_2B9F8(M722_SHADOW *shadow);
void fn_1_2BA0C(M722_SHADOW *shadow, u8 half);
void fn_1_2BA68(M722_SHADOW *shadow, GXColor *col);
void fn_1_2BAF8(M722_SHADOW *shadow, u8 r, u8 g, u8 b, u8 a);
void fn_1_2BB8C(M722_SHADOW *shadow, float lvl);
void fn_1_2BBC8(M722_SHADOW *shadow, HuVecF *dir);
void fn_1_2BBFC(M722_SHADOW *shadow, M722_VECTOR *src, u16 mask);
void fn_1_2BD9C(M722_SHADOW *shadow, u32 point, u16 mask);
void fn_1_2BE4C(M722_SHADOW *shadow, u32 id, u16 mask);
void fn_1_2BF04(M722_SHADOW *shadow, M722_VECTOR *ids, u16 mask);
void fn_1_2BFB0(M722_SHADOW *shadow, u32 id, u16 mask);
void fn_1_2C074(M722_SHADOW *shadow, M722_VECTOR *ids, u16 mask);
void fn_1_2C214(M722_SHADOW *shadow);
void fn_1_2C5F0(void *unused);
M722_VECTOR *fn_1_2C5F4(M722_VECTOR *vec);
M722_VECTOR *fn_1_2C6B8(M722_VECTOR *vec);
void fn_1_2C774(M722_VECTOR *vec, u32 *pos, M722_ITER *first, M722_ITER *last, u8 *tag);
void fn_1_2CC6C(M722_VECTOR *vec, u32 *pos, M722_ITER *first, M722_ITER *last, u8 *tag);
M722_VECTOR *fn_1_2D164(M722_VECTOR *vec, M722_VECTOR *src);
void fn_1_2D1E0(M722_VECTOR *vec, u32 *first, u32 *last, u8 *tag);


/* ---- math (from m783DLL) ---- */
typedef struct M722_SPHERE_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M722_SPHERE;

BOOL fn_1_2D37C(M722_SPHERE *a, M722_SPHERE *b);
BOOL fn_1_2D424(M722_SPHERE *a, M722_SPHERE *b, float ratio, float push);
BOOL fn_1_2D5F4(float *t, HuVecF *a0, M722_SPHERE *a1, HuVecF *b0, M722_SPHERE *b1);


/* ---- post (from m761DLL) ---- */


s32 fn_1_2D94C(void);
M722_THREAD *fn_1_2D970(M722_THREAD *th, u32 stackSize);
M722_THREAD *fn_1_2D9EC(M722_THREAD *th, s16 del);
u8 fn_1_2DA50(M722_THREAD *th);
s32 fn_1_2DA98(M722_THREAD *th, s32 value);
void *fn_1_2DB7C(void *arg);
M722_OSTHREAD *fn_1_2DBD8(M722_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M722_OSTHREAD *fn_1_2DC60(M722_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_2DCDC(M722_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M722_OSTHREAD *fn_1_2DDA0(M722_OSTHREAD *th, s16 del);
u32 fn_1_2DEB8(M722_OSTHREAD *th);
BOOL fn_1_2DF58(u32 *stack, s32 mode);
void fn_1_2DFCC(u32 *stack, u32 words);
M722_TIMER *fn_1_2E018(M722_TIMER *timer, s32 type);
M722_TIMER *fn_1_2E0B0(M722_TIMER *timer, s16 del);
void fn_1_2E104(M722_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime);
s32 fn_1_2E14C(M722_TIMER *timer);
void fn_1_2E17C(M722_TIMER *timer, float x, float y);
void fn_1_2E1BC(M722_TIMER *timer, s32 x, s32 y);
void fn_1_2E26C(M722_TIMER *timer, float *x, float *y);
void fn_1_2E2AC(M722_TIMER *timer, s32 offType);
void fn_1_2E330(M722_TIMER *timer);
void fn_1_2E360(M722_TIMER *timer);
void fn_1_2E38C(M722_TIMER *timer);
void fn_1_2E3BC(M722_TIMER *timer);
u8 fn_1_2E3F8(M722_TIMER *timer);
void fn_1_2E438(M722_TIMER *timer, s32 recordTime);
void fn_1_2E484(M722_TIMER *timer, u8 r, u8 g, u8 b);

#endif
