#ifndef M731DLL_H
#define M731DLL_H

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
typedef struct M731_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M731_PANINFO;

typedef struct M731_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M731_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M731_FILE_s {
    u8 data[0x50];
} M731_FILE;
extern M731_FILE __files[];
#define M731_STDERR (&__files[2])
int fprintf(M731_FILE *file, const char *fmt, ...);
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, s32 wrapS, s32 wrapT, s32 filter);

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M731_TREENODE_s {
    struct M731_TREENODE_s *left; /* 0x00 */
    struct M731_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M731_TREENODE;

typedef struct M731_TREE_s {
    u32 size; /* 0x00 */
    M731_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M731_TREENODE *leftmost; /* 0x0C */
} M731_TREE;

typedef struct M731_TREEPAIR_s {
    u32 key;
    void *value;
} M731_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M731_MEMBLOCK_s {
    struct M731_MEMBLOCK_s *next; /* 0x00 */
    struct M731_MEMBLOCK_s *prev; /* 0x04 */
    struct M731_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x10];
} M731_MEMBLOCK;

typedef struct M731_MEMMAN_s {
    M731_MEMBLOCK *freeList; /* 0x00 */
    M731_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M731_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M731_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M731_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M731_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M731_VECTOR;

/* A tagged point or direction (x, y, z, w) on a global list (lbl_1_bss_178); two flags pick
   which lookups find it. Size 0x1C. */
typedef struct M731_TAGPT_s {
    float v[4]; /* 0x00 */
    s32 id : 30; /* 0x10 */
    u8 flagA : 1; /* 0x14 */
    u8 flagB : 1;
    struct M731_TAGPT_s *next; /* 0x18 */
} M731_TAGPT;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M731_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M731_FITVIEW;

typedef struct M731_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M731_FITTARGET;

typedef struct M731_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M731_VECTOR pts; /* 0x34: HuVecF */
    M731_VECTOR rad; /* 0x40: float */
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
} M731_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M731_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M731_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M731_SET_s {
    u32 size; /* 0x00 */
    M731_TREENODE *root; /* 0x04: the header node's left */
    M731_TREENODE *leftmost; /* 0x08 */
} M731_SET;

typedef struct M731_CHNODE_s {
    struct M731_CHNODE_s *left; /* 0x00 */
    struct M731_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    s32 ch; /* 0x0C */
    M731_SET set; /* 0x10 */
} M731_CHNODE;

typedef struct M731_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M731_EVMSG;

typedef struct M731_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M731_EVENT;

typedef struct M731_EVQUEUE_s {
    M731_VECTOR events; /* 0x00: M731_EVENT */
    u8 comp; /* 0x0C */
} M731_EVQUEUE;

typedef struct M731_BROADCASTER_s {
    M731_TREE channels; /* 0x00 */
    M731_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M731_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M731_EVRECV_s {
    void **vtbl;
} M731_EVRECV;

typedef struct M731_EVFUNC_s {
    u8 (*func)(M731_EVRECV *recv, M731_EVMSG *msg);
    M731_EVMSG *msg;
} M731_EVFUNC;

typedef struct M731_INSRESULT_s {
    void *node;
    u8 inserted;
} M731_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M731_CHPAIR_s {
    s32 ch;
    M731_SET set;
} M731_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M731_DEBUGCAM_s {
    M731_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M731_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M731_LINKNODE_s {
    struct M731_LINKNODE_s *prev; /* 0x00 */
    struct M731_LINKNODE_s *next; /* 0x04 */
} M731_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M731_LISTENER_s {
    M731_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M731_LISTENER;

/* scene_shadow.cpp: one Hu3D multi-shadow per set bit, framed around the tagged points it should cover. */
typedef struct M731_SHADOW_s {
    M731_LISTENER listener; /* 0x00 */
    M731_FITVIEW fit; /* 0x10 */
    u16 bits; /* 0x34: shadow cameras */
    u8 useTags : 1; /* 0x36 */
    HuVecF dir; /* 0x38: light direction */
    M731_VECTOR tags[16]; /* 0x44: tag ids to frame, per camera */
    M731_VECTOR points[16]; /* 0x104: extra M731_TAGPT pointers for the next update */
} M731_SHADOW; /* 0x1C4 */

/* An iterator passed by value (the second word is unused). */
typedef struct M731_ITER_s {
    u32 *p;
    u32 pad;
} M731_ITER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M731_GOBJMAN_s {
    M731_TREE lists; /* 0x00: map<s32, M731_LINKNODE *> */
    M731_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M731_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M731_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (OLD_lbl_1_bss_68). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M731_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M731_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M731_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M731_MT;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M731_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} OSSemaphore;
void OSInitSemaphore(OSSemaphore *sem, s32 count);
s32 OSWaitSemaphore(OSSemaphore *sem);
s32 OSSignalSemaphore(OSSemaphore *sem);

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M731_OSTHREAD_s {
    OSThread thread; /* 0x000: 0x310 in this SDK's header, 0x318 in the game's */
    u32 threadPad[2]; /* 0x310 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M731_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M731_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M731_OSTHREAD os; /* 0x008 */
    OSSemaphore sem; /* 0x328 */
    s32 value; /* 0x334 */
} M731_THREAD;

/* A loaded joint motion: its data number and Hu3D motion id. */
typedef struct M731_MOTENT_s {
    u32 dataNum; /* 0x00 */
    s16 motId; /* 0x04 */
} M731_MOTENT;

/* timer.cpp: a minigame timer. */
typedef struct M731_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M731_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M731_MODEL_s {
    s16 id; /* 0x00 */
} M731_MODEL;

/* A model with the joint motions loaded for it (vector of M731_MOTENT at 0x4). */
typedef struct M731_MOTMODEL_s {
    M731_MODEL model; /* 0x00 */
    M731_VECTOR mots; /* 0x04 */
} M731_MOTMODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M731_HOOKOBJ_s {
    M731_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M731_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's OLD_fn_1_1CF64 applies it to a model). */
typedef struct M731_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M731_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M731_CAMMOTION_s {
    M731_MODEL model; /* 0x00 */
    M731_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M731_CAMMOTION;

typedef struct M731_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M731_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M731_CHARMODEL_s {
    M731_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M731_VECTOR motions; /* 0x08: M731_CHARMOT */
} M731_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M731_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M731_CHARMODEL chr; /* 0x04 */
} M731_PLAYER;

typedef struct M731_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M731_CHARMOTFUNC;

/* __register_global_object chain entry. */
typedef struct M731_DTORLINK_s {
    struct M731_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M731_DTORLINK;


/* ---- The game (game.c) ---- */

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M731_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M731_PTMF;

typedef struct M731_TIMEROBJ_s M731_TIMEROBJ;

/* The minigame timer (0x2C, OLD_lbl_1_bss_58). */
struct M731_TIMEROBJ_s {
    M731_EVRECV recv; /* 0x00 */
    M731_LISTENER listener; /* 0x04 */
    MGTIMER *timer; /* 0x14 */
    u8 started; /* 0x18 */
    u8 stopped; /* 0x19 */
    u8 pad1A[2];
    float time; /* 0x1C */
    M731_PTMF state; /* 0x20 */
};

/* Game functions the library calls. */
void fn_1_40E0(M731_VECTOR *vec, s16 *pos, s32 num, s16 *value);
double fn_1_2208(double sec);
s32 fn_1_28D4(s32 sec);

HU3D_CAMERA *fn_1_F398(u16 mask);
M731_PANINFO *fn_1_F3FC(u16 mask);
float fn_1_F460(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M731_PANINFO *info);
s32 fn_1_F5B4(float dist);
s16 fn_1_F6A8(HuVecF *screen, M731_PANINFO *info);
s32 fn_1_F798(s32 seNo);
void fn_1_F7C0(s32 seNo);
void fn_1_F7E8(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_F814(void);
void fn_1_F818(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_F878(s32 layout);
s32 fn_1_FCA0(u16 camMask, HuVecF *pos);
s16 fn_1_FE24(u16 mask, HuVecF *pos);
void fn_1_100BC(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_1049C(u16 mask, s32 seId, HuVecF *pos);
void fn_1_1075C(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_10A24(u16 mask, s32 seId, HuVecF *pos);
void fn_1_10E1C(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_1121C(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_114EC(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_117AC(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_1194C(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_11AE4(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_11F30(s32 seNo, s16 pitch);
M731_TREE *fn_1_11F68(void);
M731_TREE *fn_1_11FE8(M731_TREE *tree, s16 del);
void fn_1_1206C(void);
ANIMDATA *fn_1_12108(u32 dataNum);
M731_TREE *fn_1_121C8(void);
void fn_1_12248(void);
void fn_1_122E4(u32 *dataNum, s32 num);
ANIMDATA *fn_1_123D4(u32 dataNum);
void fn_1_124B0(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M731_TREE *fn_1_125F8(M731_TREE *tree, s16 del);
M731_TREEPAIR *fn_1_12674(M731_TREE *tree, u32 *key);
void fn_1_1279C(M731_TREENODE **result, M731_TREE *tree, u32 *key);
void fn_1_128A8(M731_TREE *tree, M731_TREENODE *node);
void *fn_1_12D08(M731_TREE *tree);
void *fn_1_12D10(M731_TREE *tree);
M731_TREE *fn_1_12D14(M731_TREE *tree, u8 *comp, u8 *alloc);
M731_TREENODE *fn_1_12D54(M731_TREE *tree, M731_TREENODE *parent, u8 left, u8 leftmost, M731_TREEPAIR *pair);
void fn_1_12EBC(M731_TREENODE *x, M731_TREENODE *root);
void fn_1_132FC(M731_TREENODE *x, M731_TREENODE **root);
void fn_1_133C4(M731_TREENODE *x, M731_TREENODE **root);
M731_TREE *fn_1_1348C(M731_TREE *tree, s16 del);
void fn_1_134E8(void *alloc);
void fn_1_134EC(M731_TREE *tree);
void fn_1_134F0(void *alloc, M731_TREENODE *node, s32 num);
void fn_1_13518(void *alloc, void *pair);
void *fn_1_1351C(s32 size);
void fn_1_135A0(void);
void fn_1_1366C(void *obj, void (*dtor)(void *, s32), M731_DTORLINK *link);
void fn_1_13694(void);
asm s32 fn_1_136F4(register void *ptmf);
asm s32 fn_1_13724(register void *a, register void *b);
asm void fn_1_13760(void);
asm void fn_1_13794(void);
asm void fn_1_137C8(void);
asm void fn_1_137F0(void);
asm void *fn_1_13818(register s32 offset, register void *src, register void *dst);
void *fn_1_1383C(u32 size);
void *fn_1_138BC(u32 size);
void fn_1_1393C(void *ptr);
void fn_1_139A0(void *ptr);
void *fn_1_13A04(M731_MEMMAN *man, M731_MEMBLOCK *block, s32 size);
M731_MEMMAN *fn_1_13A98(void *buf, s32 size);
void fn_1_13AE8(M731_MEMMAN *man, void *ptr);
void fn_1_13BCC(M731_MEMMAN *man, M731_MEMBLOCK *block);
void fn_1_13C10(M731_MEMMAN *man, void *start, s32 size);
void *fn_1_13C88(M731_MEMMAN *man, u32 size);
M731_MEMBLOCK *fn_1_13CF0(M731_MEMMAN *man, u32 size);
void fn_1_13D48(M731_CAMERA *cam, float pitch, float yaw);
void fn_1_13E0C(M731_CAMERA *cam, float pitch);
void fn_1_14064(M731_CAMERA *cam, float roll);
void fn_1_140D0(M731_CAMERA *cam);
void fn_1_1412C(M731_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_141D4(M731_CAMERA *cam, Mtx out);
void fn_1_14228(M731_CAMERA *cam, HuVecF *ofs);
void fn_1_14290(M731_CAMERA *cam, HuVecF *ofs);
void fn_1_142E4(M731_CAMERA *cam);
void fn_1_14378(M731_CAMERA *cam, HuVecF *pos);
void fn_1_143E4(M731_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_1449C(M731_CAMERA *cam, u16 bit);
void fn_1_144DC(M731_CAMERA *cam, u16 bit);
void fn_1_1451C(M731_CAMERA *cam);
float fn_1_14554(M731_CAMERA *cam, M731_FITVIEW *view, M731_VECTOR *targets);
M731_CAMFIT *fn_1_14620(M731_CAMFIT *fit, s16 del);
M731_VECTOR *fn_1_146EC(M731_VECTOR *vec, s16 del);
M731_VECTOR *fn_1_14780(M731_VECTOR *vec, s16 del);
float fn_1_1480C(M731_CAMERA *cam, M731_FITVIEW *view, M731_FITTARGET *target);
M731_VECTOR *fn_1_14948(M731_VECTOR *vec, s16 del);
M731_VECTOR *fn_1_149DC(M731_VECTOR *vec, s16 del);
void fn_1_14A68(M731_CAMFIT *fit, M731_CAMERA *cam, M731_FITVIEW *view, M731_VECTOR *targets);
s32 fn_1_14AF8(M731_CAMFIT *fit, M731_CAMERA *cam, M731_VECTOR *targets);
void fn_1_14CC0(M731_CAMFIT *fit, M731_FITVIEW *view);
void fn_1_14E60(M731_CAMFIT *fit);
void fn_1_15138(M731_CAMFIT *fit);
void fn_1_1520C(M731_CAMFIT *fit, M731_FITVIEW *view);
void fn_1_1551C(M731_CAMFIT *fit, M731_CAMERA *cam);
void fn_1_155E4(M731_FITVIEW *view);
void fn_1_15678(M731_FITVIEW *view, u16 bit);
void fn_1_156F0(M731_FITVIEW *view, u16 bit);
M731_VECTOR *fn_1_15748(M731_VECTOR *vec, s16 del);
M731_VECTOR *fn_1_157CC(M731_VECTOR *vec, s16 del);
M731_VECTOR *fn_1_1582C(M731_VECTOR *vec, s16 del);
void fn_1_15884(M731_VECTOR *vec, s32 num, void *value);
void fn_1_1597C(M731_VECTOR *vec, u32 *pos, s32 num, u32 *value);
void fn_1_15D34(M731_VECTOR *vec, u32 num);
void fn_1_15E68(M731_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void fn_1_1645C(M731_VECTOR *vec, u32 num);
void fn_1_16680(M731_VECTOR *vec);
void *fn_1_166DC(M731_VECTOR *vec, s16 del);
void fn_1_16780(M731_CAMERA *cam, M731_CAMQUAT *src);
void fn_1_16820(M731_CAMERA *cam, M731_CAMQUAT *dst);
void fn_1_16884(M731_CAMERA *cam, M731_CAMQUAT *a, M731_CAMQUAT *b, float t);
void fn_1_16994(M731_CAMERA *cam, M731_CAMERA *a, M731_CAMERA *b, float t);
M731_CAMMOTION *fn_1_16B04(M731_CAMMOTION *cam, u32 dataNum, u16 camBit);
M731_CAMMOTION *fn_1_16B9C(M731_CAMMOTION *cam, s16 del);
void fn_1_16C2C(M731_CAMMOTION *cam, u16 camBit);
void fn_1_16CB8(M731_CAMMOTION *cam, u16 camBit);
void fn_1_16D14(M731_CAMMOTION *cam);
u8 fn_1_16D68(M731_CAMMOTION *cam);
float fn_1_16D9C(M731_CAMMOTION *cam);
void fn_1_16E14(M731_CAMMOTION *cam);
void fn_1_16E74(M731_LISTENER *listener);
M731_CAMMOTION *fn_1_16E7C(M731_LISTENER *listener, s16 del);
void fn_1_16E84(void);
void fn_1_16E88(void);
M731_DEBUGCAM *fn_1_16E8C(M731_DEBUGCAM *dbg);
void fn_1_16EF0(M731_DEBUGCAM *dbg, s32 a, s32 b);
M731_CAMERA *fn_1_16EF4(M731_CAMERA *dst, M731_CAMERA *src);
M731_BROADCASTER *fn_1_16F54(M731_BROADCASTER *bc);
M731_EVQUEUE *fn_1_1700C(M731_EVQUEUE *queue, s16 del);
M731_EVQUEUE *fn_1_17074(M731_EVQUEUE *queue, s16 del);
M731_VECTOR *fn_1_170D4(M731_VECTOR *vec, s16 del);
M731_TREE *fn_1_1712C(M731_TREE *map, s16 del);
M731_BROADCASTER *fn_1_171B0(M731_BROADCASTER *bc, s16 del);
void fn_1_1727C(M731_TREE *map, s32 ch, void *value);
M731_CHPAIR *fn_1_17428(M731_CHPAIR *pair, s16 del);
M731_CHPAIR *fn_1_174BC(M731_CHPAIR *pair, s16 del);
void fn_1_17550(M731_TREE *map, void *value);
void *fn_1_175E0(void *owner);
void *fn_1_176B4(void *owner, s16 del);
void fn_1_177B8(void);
void fn_1_17888(M731_BROADCASTER *bc, M731_EVMSG *msg);
u8 fn_1_17A50(M731_EVRECV *recv, M731_EVMSG *msg);
void fn_1_17A90(M731_EVMSG *msg, float delay);
M731_EVRECV *fn_1_17D0C(M731_EVRECV *recv);
M731_EVRECV *fn_1_17D28(M731_EVRECV *recv, s16 del);
void fn_1_17E14(M731_EVRECV *recv, s32 ch);
void fn_1_17E68(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_1812C(s32 ch, s32 p1, float delay);
M731_TREE *fn_1_183E4(M731_TREE *map, s16 del);
M731_SET *fn_1_18460(M731_SET *set, s16 del);
u8 fn_1_184DC(M731_SET *set, void **value);
void fn_1_18578(M731_CHNODE **result, M731_TREE *map, s32 *ch);
void fn_1_18684(M731_TREENODE **it);
void fn_1_1873C(M731_TREE *map, M731_CHNODE *node);
void *fn_1_18F04(void *tree);
void *fn_1_18F0C(void *tree);
void *fn_1_18F10(void *tree);
void *fn_1_18F18(void *tree);
void fn_1_18F1C(M731_INSRESULT *result, M731_TREE *map, void *pair);
void *fn_1_19070(M731_TREE *map, u8 *comp, u8 *alloc);
void fn_1_190B0(M731_SET *set, M731_TREENODE *node);
void fn_1_19510(M731_INSRESULT *result, M731_SET *set, void **value);
M731_SET *fn_1_1964C(M731_SET *dst, M731_SET *src);
void *fn_1_19750(M731_SET *set, u8 *comp, u8 *alloc);
void fn_1_19790(M731_TREENODE **result, M731_SET *set, void **value);
M731_CHNODE *fn_1_19878(M731_TREE *map, M731_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M731_TREENODE *fn_1_199B8(M731_SET *set, M731_TREENODE *parent, u8 left, u8 leftmost, void **value);
M731_TREENODE *fn_1_19B04(M731_SET *set, M731_TREENODE *src);
void fn_1_1A1F4(u32 *parentColor, u8 red);
void fn_1_1A220(M731_TREENODE *node, u8 red);
u8 fn_1_1A24C(M731_TREENODE *node);
void fn_1_1A27C(u32 *parentColor, M731_TREENODE *parent);
void fn_1_1A290(M731_SET *set, M731_TREENODE **it);
void fn_1_1A3CC(M731_TREENODE *z, M731_TREENODE *root);
void *fn_1_1B1AC(void *pair, s32 ch, M731_SET *set);
M731_SET *fn_1_1B204(M731_SET *set, s16 del);
void *fn_1_1B288(void *owner, s16 del);
M731_EVRECV *fn_1_1B2E4(M731_EVRECV *recv, s16 del);
float fn_1_1B33C(float frames);
void fn_1_1B354(void *alloc);
void fn_1_1B358(void *alloc);
void fn_1_1B35C(void *alloc);
void fn_1_1B360(void *alloc);
void fn_1_1B364(void *alloc);
void fn_1_1B368(void *alloc, void *ptr);
void fn_1_1B390(void *alloc);
void fn_1_1B394(void *alloc, void *ptr);
void fn_1_1B3BC(void *alloc, void *pair);
void fn_1_1B3E8(void *alloc, M731_CHPAIR *dst, M731_CHPAIR *src);
void *fn_1_1B43C(M731_CHPAIR *dst, M731_CHPAIR *src);
M731_SET *fn_1_1B488(M731_SET *dst, M731_SET *src);
void fn_1_1B4C4(void *alloc, u32 *ptr, u32 *value);
void *fn_1_1B4F8(void *alloc, u32 num);
void *fn_1_1B55C(M731_VECTOR *vec, s16 del);
void fn_1_1B5E8(M731_VECTOR *vec);
void fn_1_1B644(M731_VECTOR *vec, M731_EVENT *first, M731_EVENT *last, u8 *alloc);
void fn_1_1B7C4(M731_VECTOR *vec, M731_EVENT *pos, s32 num, M731_EVENT *value);
void fn_1_1BEC8(M731_EVQUEUE *queue);
void fn_1_1BF4C(M731_EVQUEUE *queue, M731_EVENT *event);
M731_EVQUEUE *fn_1_1BFE0(M731_EVQUEUE *queue, u8 *comp, M731_VECTOR *src);
void fn_1_1C0C4(M731_EVENT *first, M731_EVENT *last, u8 *comp);
void fn_1_1C1EC(M731_EVENT *first, M731_EVENT *last, u8 *comp);
void fn_1_1C310(M731_EVENT *first, M731_EVENT *last, u8 *comp);
void fn_1_1C498(M731_EVENT *first, s32 len, s32 hole, M731_EVENT *value, u8 *comp);
void *fn_1_1C584(void *a, void *b);
void fn_1_1C58C(char *msg);
M731_LISTENER *fn_1_1C5C8(M731_LISTENER *obj, s32 eventId);
M731_LISTENER *fn_1_1C64C(M731_LISTENER *obj, s16 del);
M731_LISTENER *fn_1_1C6A4(M731_LISTENER *obj, s16 del);
M731_GOBJMAN *fn_1_1C710(M731_GOBJMAN *man);
M731_TREE *fn_1_1C79C(M731_TREE *map, s16 del);
M731_GOBJMAN *fn_1_1C820(M731_GOBJMAN *man, s16 del);
void fn_1_1CA4C(M731_GOBJMAN *man, M731_LISTENER *obj);
void fn_1_1CB34(M731_LINKNODE *node);
void fn_1_1CB68(M731_GOBJMAN *man, M731_TREEPAIR *pair);
void fn_1_1CCD4(void);
void fn_1_1CE84(s32 id, void (*func)(void));
void fn_1_1CF8C(s32 id, void (*func)(void));
M731_LINKNODE *fn_1_1D094(s32 id);
s32 fn_1_1D120(s32 id);
void fn_1_1D214(s32 id, M731_VECTOR *out);
M731_TREE *fn_1_1D344(M731_TREE *map, s16 del);
M731_TREE *fn_1_1D3C0(M731_TREE *map, s16 del);
M731_TREE *fn_1_1D444(M731_TREE *map, s16 del);
void fn_1_1D4C0(M731_TREENODE **result, M731_TREE *map, s32 *key);
M731_TREEPAIR *fn_1_1D5CC(M731_TREE *map, s32 *key);
u8 fn_1_1D6F4(M731_TREE *map, s32 *key);
void fn_1_1D838(M731_TREENODE **result, M731_TREE *map, s32 *key);
void fn_1_1D944(M731_TREE *map, M731_TREENODE *node);
void *fn_1_1DDA4(void *tree);
void *fn_1_1DDAC(void *tree);
void fn_1_1DDB0(M731_INSRESULT *result, M731_TREE *map, M731_TREEPAIR *pair);
void fn_1_1DF04(M731_TREE *map, u8 *comp, u8 *alloc);
void fn_1_1DF44(M731_TREE *map, M731_TREENODE *node);
void *fn_1_1E3A4(void *tree);
void *fn_1_1E3AC(void *tree);
void fn_1_1E3B0(M731_INSRESULT *result, M731_TREE *map, M731_TREEPAIR *pair);
void fn_1_1E504(M731_TREE *map, u8 *comp, u8 *alloc);
M731_TREENODE *fn_1_1E544(M731_TREE *map, M731_TREENODE *parent, u8 left, u8 leftmost, M731_TREEPAIR *pair);
M731_TREENODE *fn_1_1E6AC(M731_TREE *map, M731_TREENODE *parent, u8 left, u8 leftmost, M731_TREEPAIR *pair);
void fn_1_1E814(M731_TREE *map, M731_TREENODE **it);
void *fn_1_1E950(void *obj, s16 del);
void fn_1_1E9AC(M731_LINKNODE *list, void (*func)(M731_LINKNODE *));
M731_LINKNODE *fn_1_1EA9C(M731_LINKNODE *node, s16 del);
void fn_1_1EAF4(void *alloc);
void fn_1_1EAF8(void *alloc);
void fn_1_1EAFC(void *alloc);
void fn_1_1EB00(void *alloc);
void fn_1_1EB04(void *alloc, void *ptr);
void fn_1_1EB2C(void *alloc);
void fn_1_1EB30(void *alloc, void *ptr);
void fn_1_1EB58(void *alloc);
M731_HOOKOBJ *fn_1_1EB5C(M731_HOOKOBJ *obj);
M731_HOOKOBJ *fn_1_1EBB0(M731_HOOKOBJ *obj, s16 del);
void fn_1_1EC24(HU3D_MODEL *model, Mtx *mtx);
void fn_1_1EC68(M731_LINKNODE *node);
M731_LINKNODE *fn_1_1EC74(M731_LINKNODE *node, s16 del);
void fn_1_1ECD8(M731_LINKNODE *node);
void fn_1_1ECFC(M731_LINKNODE *node, M731_LINKNODE *head);
void fn_1_1ED2C(M731_LINKNODE *node, M731_LINKNODE *head);
void fn_1_1ED5C(M731_LINKNODE *src, M731_LINKNODE *dst);
void fn_1_1EDE4(M731_LINKNODE *list, u8 (*comp)(M731_LINKNODE *, M731_LINKNODE *));
M731_LINKNODE *fn_1_1EE9C(u8 (*comp)(M731_LINKNODE *, M731_LINKNODE *), M731_LINKNODE *list);
M731_LINKNODE *fn_1_1F544(M731_LINKNODE **list);
M731_LINKNODE *fn_1_1F598(u8 (*comp)(M731_LINKNODE *, M731_LINKNODE *), M731_LINKNODE *a, M731_LINKNODE *b);
void fn_1_1F644(s32 ch);
BOOL fn_1_1F6DC(void);
void fn_1_1F768(void);
void fn_1_1F7D8(void);
s32 fn_1_1F8A0(void);
void fn_1_1F8B0(void);
M731_LINKNODE *fn_1_1F908(M731_LINKNODE *node, s16 del);
M731_MGCORE *fn_1_1F960(M731_MGCORE *core);
M731_MGCORE *fn_1_1F9E4(M731_MGCORE *core, s16 del);
void fn_1_1FAEC(M731_MGCORE *core, s32 objMax, s32 prio);
void fn_1_1FB70(M731_MGCORE *core);
void fn_1_1FBD8(void);
void fn_1_1FBEC(OMOBJ *obj);
u8 fn_1_1FC90(M731_MGCORE *core);
void fn_1_1FCFC(OMOBJ *obj);
void fn_1_1FDF8(s32 player);
BOOL fn_1_1FE6C(s32 player);
void fn_1_1FEE0(void);
void fn_1_1FF40(void);
BOOL fn_1_1FFA0(void);
void fn_1_2001C(void);
void fn_1_201FC(s32 mes);
void fn_1_2027C(void);
void fn_1_202A8(void);
void fn_1_202D4(void);
void fn_1_202F8(void);
void fn_1_202FC(M731_THREAD *thread);
void fn_1_2035C(M731_THREAD *thread);
void *fn_1_203BC(void *obj, s16 del);
void fn_1_20418(void);
void fn_1_20498(M731_MGCORE *core);
void fn_1_2049C(M731_MODEL *model);
M731_MODEL *fn_1_20518(M731_MODEL *model, void *data);
M731_MODEL *fn_1_205B4(M731_MODEL *model, u32 dataNum);
void fn_1_205F8(M731_MODEL *model, u32 dataNum);
M731_MODEL *fn_1_20698(M731_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_20734(s32 type);
M731_MODEL *fn_1_207A0(M731_MODEL *model, s32 charNo, s32 type);
M731_MODEL *fn_1_208B4(M731_MODEL *model, M731_MODEL *src);
M731_MODEL *fn_1_20964(M731_MODEL *model, M731_MODEL *src);
void fn_1_20A18(M731_MODEL *model, s16 id);
void fn_1_20A60(M731_MODEL *model, u32 attr);
void fn_1_20A98(M731_MODEL *model, u32 attr);
u32 fn_1_20AD0(M731_MODEL *model);
void fn_1_20B04(M731_MODEL *model, M731_XFORMOBJ *obj);
void fn_1_20B80(M731_MODEL *model, HuVecF *pos);
void fn_1_20BC8(M731_MODEL *model, HuVecF *pos);
void fn_1_20C10(M731_MODEL *model, HuVecF *rot);
void fn_1_20C58(M731_MODEL *model, HuVecF *rot);
void fn_1_20CA0(M731_MODEL *model, float rotY);
float fn_1_20CF0(M731_MODEL *model);
void fn_1_20D2C(M731_MODEL *model, HuVecF *scale);
void fn_1_20D74(M731_MODEL *model, float scale);
void fn_1_20DBC(M731_MODEL *model, float tpLvl);
void fn_1_20DF4(M731_MODEL *model, s16 layer);
void fn_1_20E2C(M731_MODEL *model, u16 camBit);
u8 fn_1_20E64(M731_MODEL *model, u16 camBit);
s16 fn_1_20EB0(M731_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
s32 fn_1_20F18(M731_MODEL *model, u8 dynamic);
void fn_1_20F5C(M731_MODEL *model, HuVecF *amb);
void fn_1_20FA0(M731_MODEL *model, void *hookData);
MtxPtr fn_1_20FC0(M731_MODEL *model);
void fn_1_20FE0(M731_MODEL *model, Mtx mtx);
void fn_1_21048(M731_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_2108C(M731_MODEL *model, char *objName);
void fn_1_210D8(M731_MODEL *model, M731_VECTOR *out);
void fn_1_21184(M731_MODEL *model, M731_VECTOR *out, char *exclude);
M731_VECTOR *fn_1_2121C(M731_VECTOR *vec, s16 del);
M731_VECTOR *fn_1_212B0(M731_VECTOR *vec, s16 del);
void fn_1_2133C(M731_MODEL *model, M731_VECTOR *out, M731_VECTOR *exclude);
void fn_1_214B8(M731_MODEL *model);
void fn_1_214E8(M731_MODEL *model, char *objName);
void fn_1_2154C(M731_MODEL *model, char *objName);
void fn_1_215B0(M731_MODEL *model);
void fn_1_215E0(M731_MODEL *model);
void fn_1_21610(M731_MODEL *model, char *objName);
void fn_1_21648(M731_MODEL *model);
void fn_1_21678(M731_MODEL *model, char *objName);
void fn_1_216DC(M731_MODEL *model, char *objName);
void fn_1_2173C(M731_MODEL *model, char *objName);
void fn_1_2179C(M731_MODEL *model, char *objName);
void fn_1_21830(M731_MODEL *model, char *objName);
HuVecF *fn_1_218C4(M731_MODEL *model, char *objName, HuVecF *pos);
void fn_1_21914(M731_MODEL *model, float time);
void fn_1_2194C(M731_MODEL *model, float time);
void fn_1_21984(M731_MODEL *model, float time);
void fn_1_219BC(M731_MODEL *model, float start, float end);
float fn_1_21A34(M731_MODEL *model);
float fn_1_21AB8(M731_MODEL *model);
float fn_1_21AEC(M731_MODEL *model);
float fn_1_21B20(M731_MODEL *model);
float fn_1_21B54(M731_MODEL *model);
float fn_1_21B88(M731_MODEL *model);
void fn_1_21BBC(M731_MODEL *model, float speed, u8 perSecond);
void fn_1_21CC4(M731_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_21D64(M731_MODEL *model);
u8 fn_1_21DCC(M731_MODEL *model);
u8 fn_1_21EF4(M731_MODEL *model);
void fn_1_21F38(M731_MODEL *model);
void fn_1_21F68(M731_MODEL *model);
void fn_1_21F98(M731_MODEL *model, char *objName, u32 attr);
void fn_1_21FD8(M731_MODEL *model, char *objName, s16 hookId);
void fn_1_22018(M731_MODEL *model);
void fn_1_22048(M731_MODEL *model, char *objName, s16 id);
void fn_1_2209C(void);
void fn_1_220B0(void);
char **fn_1_220C4(M731_VECTOR *vec, char **pos);
void fn_1_22154(M731_MT *mt, u32 seed);
void fn_1_221C8(M731_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_2238C(M731_MT *mt);
s32 fn_1_22518(M731_MT *mt);
float fn_1_226B0(M731_MT *mt);
float fn_1_22874(M731_MT *mt);
float fn_1_22A38(M731_MT *mt);
double fn_1_22C0C(M731_MT *mt);
float fn_1_22F84(M731_MT *mt);
void fn_1_23154(M731_PLAYER *player, s32 playerNo);
s32 fn_1_2315C(M731_PLAYER *player);
s16 fn_1_231C4(M731_PLAYER *player);
s16 fn_1_231E0(M731_PLAYER *player);
u8 fn_1_231FC(M731_PLAYER *player);
s16 fn_1_23228(M731_PLAYER *player);
void fn_1_23244(M731_PLAYER *player, s32 kind, s16 time);
BOOL fn_1_23314(void);
u16 fn_1_234CC(M731_PLAYER *player);
u16 fn_1_2357C(M731_PLAYER *player);
u16 fn_1_2362C(M731_PLAYER *player);
float fn_1_236DC(M731_PLAYER *player);
float fn_1_237A4(M731_PLAYER *player);
float fn_1_2386C(M731_PLAYER *player);
float fn_1_23934(M731_PLAYER *player);
float fn_1_239FC(M731_PLAYER *player);
float fn_1_23AC4(M731_PLAYER *player);
u8 fn_1_23B8C(M731_PLAYER *player);
u8 fn_1_23C38(M731_PLAYER *player);
u8 fn_1_23CE4(M731_PLAYER *player);
u16 fn_1_23D90(M731_PLAYER *player);
u16 fn_1_23E3C(M731_PLAYER *player);
float fn_1_23EE8(M731_PLAYER *player);
void fn_1_23F38(u8 on);
void fn_1_23F48(M731_VECTOR *vec, u32 num, u16 *value);
void fn_1_24044(u32 seed);
s32 fn_1_24074(void);
s32 fn_1_2409C(s32 max);
float fn_1_240F8(void);
float fn_1_24120(float max);
float fn_1_24158(float min, float max);
void fn_1_241A8(void);
void fn_1_24CBC(void);
s32 fn_1_24CC0(void);
M731_THREAD *fn_1_24CE4(M731_THREAD *th, u32 stackSize);
M731_THREAD *fn_1_24D60(M731_THREAD *th, s16 del);
u8 fn_1_24DC4(M731_THREAD *th);
s32 fn_1_24E0C(M731_THREAD *th, s32 value);
s32 fn_1_24E90(M731_THREAD *th, s32 value);
void *fn_1_24EF0(void *arg);
M731_OSTHREAD *fn_1_24F4C(M731_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M731_OSTHREAD *fn_1_24FD4(M731_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_25050(M731_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M731_OSTHREAD *fn_1_25114(M731_OSTHREAD *th, s16 del);
u32 fn_1_2522C(M731_OSTHREAD *th);
BOOL fn_1_252CC(u32 *stack, s32 mode);
void fn_1_25340(u32 *stack, u32 words);
M731_TIMER *fn_1_2538C(M731_TIMER *timer, s32 type);
M731_TIMER *fn_1_25424(M731_TIMER *timer, s16 del);
void fn_1_25478(M731_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime);
s32 fn_1_254C0(M731_TIMER *timer);
void fn_1_254F0(M731_TIMER *timer, float x, float y);
void fn_1_25530(M731_TIMER *timer, s32 x, s32 y);
void fn_1_255E0(M731_TIMER *timer, float *x, float *y);
void fn_1_25620(M731_TIMER *timer, s32 offType);
void fn_1_256A4(M731_TIMER *timer);
void fn_1_256D4(M731_TIMER *timer);
void fn_1_25700(M731_TIMER *timer);
void fn_1_25730(M731_TIMER *timer);
u8 fn_1_2576C(M731_TIMER *timer);
void fn_1_257AC(M731_TIMER *timer, s32 recordTime);
void fn_1_257F8(M731_TIMER *timer, u8 r, u8 g, u8 b);
#endif
