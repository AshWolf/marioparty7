#ifndef M735DLL_H
#define M735DLL_H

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
typedef struct M735_WRAPANGLE_s {
    float min; /* 0x00 */
    float max; /* 0x04 */
    float range; /* 0x08 */
    float value; /* 0x0C */
} M735_WRAPANGLE;

typedef struct M735_COMPAD_s {
    u16 camBit; /* 0x00 */
    M735_WRAPANGLE dir; /* 0x04 */
    float stickX; /* 0x14 */
    float stickY; /* 0x18 */
    u32 btnDown; /* 0x1C */
    u32 btn; /* 0x20 */
} M735_COMPAD;

typedef struct M735_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M735_PANINFO;

typedef struct M735_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M735_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M735_FILE_s {
    u8 data[0x50];
} M735_FILE;
extern M735_FILE __files[];
#define M735_STDERR (&__files[2])
int fprintf(M735_FILE *file, const char *fmt, ...);
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, s32 wrapS, s32 wrapT, s32 filter);

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M735_TREENODE_s {
    struct M735_TREENODE_s *left; /* 0x00 */
    struct M735_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M735_TREENODE;

typedef struct M735_TREE_s {
    u32 size; /* 0x00 */
    M735_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M735_TREENODE *leftmost; /* 0x0C */
} M735_TREE;

typedef struct M735_TREEPAIR_s {
    u32 key;
    void *value;
} M735_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M735_MEMBLOCK_s {
    struct M735_MEMBLOCK_s *next; /* 0x00 */
    struct M735_MEMBLOCK_s *prev; /* 0x04 */
    struct M735_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x10];
} M735_MEMBLOCK;

typedef struct M735_MEMMAN_s {
    M735_MEMBLOCK *freeList; /* 0x00 */
    M735_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M735_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M735_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M735_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M735_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M735_VECTOR;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M735_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M735_FITVIEW;

typedef struct M735_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M735_FITTARGET;

typedef struct M735_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M735_VECTOR pts; /* 0x34: HuVecF */
    M735_VECTOR rad; /* 0x40: float */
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
} M735_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M735_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M735_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M735_SET_s {
    u32 size; /* 0x00 */
    M735_TREENODE *root; /* 0x04: the header node's left */
    M735_TREENODE *leftmost; /* 0x08 */
} M735_SET;

typedef struct M735_CHNODE_s {
    struct M735_CHNODE_s *left; /* 0x00 */
    struct M735_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    s32 ch; /* 0x0C */
    M735_SET set; /* 0x10 */
} M735_CHNODE;

typedef struct M735_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M735_EVMSG;

typedef struct M735_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M735_EVENT;

typedef struct M735_EVQUEUE_s {
    M735_VECTOR events; /* 0x00: M735_EVENT */
    u8 comp; /* 0x0C */
} M735_EVQUEUE;

typedef struct M735_BROADCASTER_s {
    M735_TREE channels; /* 0x00 */
    M735_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M735_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M735_EVRECV_s {
    void **vtbl;
} M735_EVRECV;

/* An event dispatcher (not in m702): handlers registered by the event's first parameter. */
typedef struct M735_EVHANDLER_s {
    void **vtbl; /* vtbl[2] dtor, vtbl[3] OnEvent(self, msg) */
} M735_EVHANDLER;

typedef struct M735_EVDISPATCH_s {
    M735_EVRECV base; /* 0x00 */
    M735_TREE *handlers; /* 0x04 */
} M735_EVDISPATCH;

typedef struct M735_EVFUNC_s {
    u8 (*func)(M735_EVRECV *recv, M735_EVMSG *msg);
    M735_EVMSG *msg;
} M735_EVFUNC;

typedef struct M735_INSRESULT_s {
    void *node;
    u8 inserted;
} M735_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M735_CHPAIR_s {
    s32 ch;
    M735_SET set;
} M735_CHPAIR;

/* Camera layer hooks (lib.c). */
/* A function drawn on one camera's layer, with its data. */
typedef struct M735_CAMHOOK_s {
    void (*func)(s16 cam, s16 layer, void *data);
    void *data;
} M735_CAMHOOK;

typedef struct M735_HLNODE_s {
    struct M735_HLNODE_s *prev; /* 0x00 */
    struct M735_HLNODE_s *next; /* 0x04 */
} M735_HLNODE;

/* list<M735_CAMHOOK *>: each node is an M735_HLNODE followed by the hook. */
typedef struct M735_HOOKLIST_s {
    u32 size; /* 0x00 */
    M735_HLNODE head; /* 0x04 */
} M735_HOOKLIST;

typedef struct M735_HOOKNODE_s {
    M735_HLNODE link; /* 0x00 */
    M735_CAMHOOK *hook; /* 0x08 */
} M735_HOOKNODE;

typedef struct M735_PTROWNER_s {
    s32 unk0; /* 0x00 */
    void *ptr; /* 0x04 */
} M735_PTROWNER;

/* debug.cpp: a debug camera. */
typedef struct M735_DEBUGCAM_s {
    M735_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M735_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M735_LINKNODE_s {
    struct M735_LINKNODE_s *prev; /* 0x00 */
    struct M735_LINKNODE_s *next; /* 0x04 */
} M735_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M735_LISTENER_s {
    M735_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M735_LISTENER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M735_GOBJMAN_s {
    M735_TREE lists; /* 0x00: map<s32, M735_LINKNODE *> */
    M735_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M735_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M735_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (the main object). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M735_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M735_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M735_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M735_MT;

/* sphere.cpp (math.c): a sphere. */
typedef struct M735_SPHERE_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M735_SPHERE;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M735_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} OSSemaphore;
void OSInitSemaphore(OSSemaphore *sem, s32 count);
s32 OSWaitSemaphore(OSSemaphore *sem);
s32 OSSignalSemaphore(OSSemaphore *sem);

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M735_OSTHREAD_s {
    OSThread thread; /* 0x000: 0x310 in this SDK's header, 0x318 in the game's */
    u32 threadPad[2]; /* 0x310 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M735_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M735_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M735_OSTHREAD os; /* 0x008 */
    OSSemaphore sem; /* 0x328 */
    s32 value; /* 0x334 */
} M735_THREAD;

/* timer.cpp: a minigame timer. */
typedef struct M735_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M735_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M735_MODEL_s {
    s16 id; /* 0x00 */
} M735_MODEL;

/* A motion loaded for a model, by data number. */
typedef struct M735_MOTENT_s {
    u32 dataNum; /* 0x00 */
    s16 motId; /* 0x04 */
} M735_MOTENT;

/* A model with the joint motions loaded for it (vector of M735_MOTENT at 0x4). */
typedef struct M735_MOTMODEL_s {
    M735_MODEL model; /* 0x00 */
    M735_VECTOR mots; /* 0x04 */
} M735_MOTMODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M735_HOOKOBJ_s {
    M735_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M735_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's a helper applies it to a model). */
typedef struct M735_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M735_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M735_CAMMOTION_s {
    M735_MODEL model; /* 0x00 */
    M735_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M735_CAMMOTION;

typedef struct M735_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M735_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M735_CHARMODEL_s {
    M735_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M735_VECTOR motions; /* 0x08: M735_CHARMOT */
} M735_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M735_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M735_CHARMODEL chr; /* 0x04 */
} M735_PLAYER;

typedef struct M735_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M735_CHARMOTFUNC;

/* __register_global_object chain entry. */
typedef struct M735_DTORLINK_s {
    struct M735_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M735_DTORLINK;

/* scorebox.cpp (not in m702): a score box sprite group that stays inside its bounds. */
typedef struct M735_SCOREBOX_s {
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
} M735_SCOREBOX;


/* game.c: erase one entry from a string vector, returning the next */

HU3D_CAMERA *fn_1_12E54(u16 mask);
M735_PANINFO *fn_1_12EB8(u16 mask);
float fn_1_12F1C(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M735_PANINFO *info);
s32 fn_1_13070(float dist);
s16 fn_1_13164(HuVecF *screen, M735_PANINFO *info);
s32 fn_1_13254(s32 seNo);
void fn_1_1327C(s32 seNo);
void fn_1_132A4(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_132D0(void);
void fn_1_132D4(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_13334(s32 layout);
s32 fn_1_1375C(u16 camMask, HuVecF *pos);
s16 fn_1_138E0(u16 mask, HuVecF *pos);
void fn_1_13B78(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_13F58(u16 mask, s32 seId, HuVecF *pos);
void fn_1_14218(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_144E0(u16 mask, s32 seId, HuVecF *pos);
void fn_1_148D8(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_14CD8(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_14FA8(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_15268(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_15408(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_155A0(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_159EC(s32 seNo, s16 pitch);
M735_TREE *fn_1_15A24(void);
M735_TREE *fn_1_15AA4(M735_TREE *tree, s16 del);
void fn_1_15B28(void);
ANIMDATA *fn_1_15BC4(u32 dataNum);
M735_TREE *fn_1_15C84(void);
void fn_1_15D04(void);
void fn_1_15DA0(u32 *dataNum, s32 num);
ANIMDATA *fn_1_15E90(u32 dataNum);
void fn_1_15F6C(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M735_TREE *fn_1_160B4(M735_TREE *tree, s16 del);
M735_TREEPAIR *fn_1_16130(M735_TREE *tree, u32 *key);
void fn_1_16258(M735_TREENODE **result, M735_TREE *tree, u32 *key);
void fn_1_16364(M735_TREE *tree, M735_TREENODE *node);
void *fn_1_167C4(M735_TREE *tree);
void *fn_1_167CC(M735_TREE *tree);
M735_TREE *fn_1_167D0(M735_TREE *tree, u8 *comp, u8 *alloc);
M735_TREENODE *fn_1_16810(M735_TREE *tree, M735_TREENODE *parent, u8 left, u8 leftmost, M735_TREEPAIR *pair);
void fn_1_16978(M735_TREENODE *x, M735_TREENODE *root);
void fn_1_16DB8(M735_TREENODE *x, M735_TREENODE **root);
void fn_1_16E80(M735_TREENODE *x, M735_TREENODE **root);
M735_TREE *fn_1_16F48(M735_TREE *tree, s16 del);
void fn_1_16FA4(void *alloc);
void fn_1_16FA8(M735_TREE *tree);
void fn_1_16FAC(void *alloc, M735_TREENODE *node, s32 num);
void fn_1_16FD4(void *alloc, void *pair);
void *fn_1_16FD8(s32 size);
void fn_1_1705C(void);
void fn_1_17128(void *obj, void (*dtor)(void *, s32), M735_DTORLINK *link);
void fn_1_17150(void);
asm s32 fn_1_171B0(register void *ptmf);
asm s32 fn_1_171E0(register void *a, register void *b);
asm void fn_1_1721C(void);
asm void fn_1_17250(void);
asm void fn_1_17284(void);
asm void fn_1_172AC(void);
asm void *fn_1_172D4(register s32 offset, register void *src, register void *dst);
void *fn_1_172F8(u32 size);
void *fn_1_17378(u32 size);
void fn_1_173F8(void *ptr);
void fn_1_1745C(void *ptr);
void *fn_1_174C0(M735_MEMMAN *man, M735_MEMBLOCK *block, s32 size);
M735_MEMMAN *fn_1_17554(void *buf, s32 size);
void fn_1_175A4(M735_MEMMAN *man, void *ptr);
void fn_1_17688(M735_MEMMAN *man, M735_MEMBLOCK *block);
void fn_1_176CC(M735_MEMMAN *man, void *start, s32 size);
void *fn_1_17744(M735_MEMMAN *man, u32 size);
M735_MEMBLOCK *fn_1_177AC(M735_MEMMAN *man, u32 size);
M735_COMPAD *fn_1_17804(M735_COMPAD *pad, u16 camBit, float dir);
M735_COMPAD *fn_1_17898(M735_COMPAD *pad, s16 del);
void fn_1_178E4(M735_COMPAD *pad, float dir);
void fn_1_1794C(M735_COMPAD *pad, u32 btn);
void fn_1_1795C(M735_COMPAD *pad, u32 btn);
void fn_1_1796C(M735_COMPAD *pad);
void fn_1_1797C(M735_COMPAD *pad);
void fn_1_1798C(M735_COMPAD *pad);
void fn_1_1799C(M735_COMPAD *pad, HuVecF *dir, float rate);
void fn_1_17BCC(M735_COMPAD *pad, MGPLAYER *player);
void fn_1_17D68(M735_COMPAD *pad);
void fn_1_17DB4(M735_WRAPANGLE *a, float x);
void fn_1_17DF0(M735_CAMERA *cam, float pitch, float yaw);
void fn_1_17EB4(M735_CAMERA *cam, float pitch);
void fn_1_1810C(M735_CAMERA *cam, float roll);
void fn_1_18178(M735_CAMERA *cam);
void fn_1_181D4(M735_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_1827C(M735_CAMERA *cam, Mtx out);
void fn_1_182D0(M735_CAMERA *cam, HuVecF *ofs);
void fn_1_18338(M735_CAMERA *cam, HuVecF *ofs);
void fn_1_1838C(M735_CAMERA *cam);
void fn_1_18420(M735_CAMERA *cam, HuVecF *pos);
void fn_1_1848C(M735_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_18544(M735_CAMERA *cam, u16 bit);
void fn_1_18584(M735_CAMERA *cam, u16 bit);
void fn_1_185C4(M735_CAMERA *cam);
float fn_1_185FC(M735_CAMERA *cam, M735_FITVIEW *view, M735_VECTOR *targets);
M735_CAMFIT *fn_1_186C8(M735_CAMFIT *fit, s16 del);
float fn_1_188B4(M735_CAMERA *cam, M735_FITVIEW *view, M735_FITTARGET *target);
M735_VECTOR *fn_1_189F0(M735_VECTOR *vec, s16 del);
M735_VECTOR *fn_1_18A84(M735_VECTOR *vec, s16 del);
void fn_1_18B10(M735_CAMFIT *fit, M735_CAMERA *cam, M735_FITVIEW *view, M735_VECTOR *targets);
s32 fn_1_18BA0(M735_CAMFIT *fit, M735_CAMERA *cam, M735_VECTOR *targets);
void fn_1_18D68(M735_CAMFIT *fit, M735_FITVIEW *view);
void fn_1_18F08(M735_CAMFIT *fit);
void fn_1_191E0(M735_CAMFIT *fit);
void fn_1_192B4(M735_CAMFIT *fit, M735_FITVIEW *view);
void fn_1_195C4(M735_CAMFIT *fit, M735_CAMERA *cam);
void fn_1_1968C(M735_FITVIEW *view);
void fn_1_19720(M735_FITVIEW *view, u16 bit);
void fn_1_19798(M735_FITVIEW *view, u16 bit);
void fn_1_197F0(M735_VECTOR *vec, s32 num, void *value);
void fn_1_198E8(M735_VECTOR *vec, u32 num);
void fn_1_19A1C(M735_VECTOR *vec, u32 num);
void fn_1_19C40(M735_CAMERA *cam, M735_CAMQUAT *src);
void fn_1_19CE0(M735_CAMERA *cam, M735_CAMQUAT *dst);
void fn_1_19D44(M735_CAMERA *cam, M735_CAMQUAT *a, M735_CAMQUAT *b, float t);
void fn_1_19E54(M735_CAMERA *cam, M735_CAMERA *a, M735_CAMERA *b, float t);
M735_CAMMOTION *fn_1_19FC4(M735_CAMMOTION *cam, u32 dataNum, u16 camBit);
M735_CAMMOTION *fn_1_1A05C(M735_CAMMOTION *cam, s16 del);
void fn_1_1A0EC(M735_CAMMOTION *cam, u16 camBit);
void fn_1_1A178(M735_CAMMOTION *cam, u16 camBit);
void fn_1_1A1D4(M735_CAMMOTION *cam);
u8 fn_1_1A228(M735_CAMMOTION *cam);
float fn_1_1A25C(M735_CAMMOTION *cam);
void fn_1_1A2D4(M735_CAMMOTION *cam);
void fn_1_1A334(M735_LISTENER *listener);
M735_CAMMOTION *fn_1_1A33C(M735_LISTENER *listener, s16 del);
M735_MODEL *fn_1_1A344(M735_MODEL *model, s16 del);
M735_CHARMODEL *fn_1_1A39C(M735_CHARMODEL *chr, s32 charNo, s32 type);
M735_VECTOR *fn_1_1A428(M735_VECTOR *vec, s16 del);
M735_VECTOR *fn_1_1A488(M735_VECTOR *vec, s16 del);
M735_CHARMODEL *fn_1_1A540(M735_CHARMODEL *chr);
M735_CHARMODEL *fn_1_1A598(M735_CHARMODEL *chr, s16 del);
void fn_1_1A6AC(M735_CHARMODEL *chr, s16 id, s32 charNo);
void fn_1_1A6F0(M735_CHARMODEL *chr, u32 dataNum);
void fn_1_1A780(M735_CHARMODEL *chr, u32 *dataNum, s32 num);
void fn_1_1A838(M735_CHARMODEL *chr, u32 dataNum, u32 attr);
void fn_1_1A908(M735_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr);
void fn_1_1A9F8(M735_CHARMODEL *chr, u32 dataNum, u16 attr);
void fn_1_1AA34(M735_CHARMODEL *chr, float time);
float fn_1_1AA70(M735_CHARMODEL *chr);
float fn_1_1AADC(M735_CHARMODEL *chr);
u8 fn_1_1AB10(M735_CHARMODEL *chr);
u32 fn_1_1AB54(M735_CHARMODEL *chr);
void fn_1_1AB90(M735_CHARMODEL *chr, u32 dataNum);
void fn_1_1ABE4(M735_CHARMODEL *chr);
void fn_1_1AC2C(M735_CHARMODEL *chr);
u8 fn_1_1AC74(M735_CHARMOT *entry, u32 dataNum);
s16 fn_1_1AC88(M735_CHARMODEL *chr, u32 dataNum);
void fn_1_1AE1C(M735_CHARMOT *begin, M735_CHARMOT *end, M735_CHARMOTFUNC *func);
void fn_1_1AE94(M735_VECTOR *vec, M735_CHARMOT *pos, s32 num, M735_CHARMOT *value);
void *fn_1_1B4CC(M735_VECTOR *vec, s16 del);
void fn_1_1B558(M735_VECTOR *vec);
void fn_1_1B5B4(void);
void fn_1_1B5B8(void);
M735_DEBUGCAM *fn_1_1B5BC(M735_DEBUGCAM *dbg);
void fn_1_1B620(M735_DEBUGCAM *dbg, s32 a, s32 b);
M735_CAMERA *fn_1_1B624(M735_CAMERA *dst, M735_CAMERA *src);
M735_BROADCASTER *fn_1_1B684(M735_BROADCASTER *bc);
M735_EVQUEUE *fn_1_1B73C(M735_EVQUEUE *queue, s16 del);
M735_EVQUEUE *fn_1_1B7A4(M735_EVQUEUE *queue, s16 del);
M735_VECTOR *fn_1_1B804(M735_VECTOR *vec, s16 del);
M735_TREE *fn_1_1B85C(M735_TREE *map, s16 del);
M735_BROADCASTER *fn_1_1B8E0(M735_BROADCASTER *bc, s16 del);
void fn_1_1B9AC(M735_TREE *map, s32 ch, void *value);
M735_CHPAIR *fn_1_1BB58(M735_CHPAIR *pair, s16 del);
M735_CHPAIR *fn_1_1BBEC(M735_CHPAIR *pair, s16 del);
void fn_1_1BC80(M735_TREE *map, void *value);
void *fn_1_1BD10(void *owner);
void *fn_1_1BDE4(void *owner, s16 del);
void fn_1_1BEE8(void);
void fn_1_1BFB8(M735_BROADCASTER *bc, M735_EVMSG *msg);
u8 fn_1_1C180(M735_EVRECV *recv, M735_EVMSG *msg);
void fn_1_1C1C0(M735_EVMSG *msg, float delay);
M735_EVRECV *fn_1_1C43C(M735_EVRECV *recv);
M735_EVRECV *fn_1_1C458(M735_EVRECV *recv, s16 del);
void fn_1_1C544(M735_EVRECV *recv, s32 ch);
void fn_1_1C598(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_1C85C(s32 ch, s32 p1, float delay);
M735_TREE *fn_1_1CB14(M735_TREE *map, s16 del);
M735_SET *fn_1_1CB90(M735_SET *set, s16 del);
u8 fn_1_1CC0C(M735_SET *set, void **value);
void fn_1_1CCA8(M735_CHNODE **result, M735_TREE *map, s32 *ch);
void fn_1_1CDB4(M735_TREENODE **it);
void fn_1_1CE6C(M735_TREE *map, M735_CHNODE *node);
void *fn_1_1D634(void *tree);
void *fn_1_1D63C(void *tree);
void *fn_1_1D640(void *tree);
void *fn_1_1D648(void *tree);
void fn_1_1D64C(M735_INSRESULT *result, M735_TREE *map, void *pair);
void *fn_1_1D7A0(M735_TREE *map, u8 *comp, u8 *alloc);
void fn_1_1D7E0(M735_SET *set, M735_TREENODE *node);
void fn_1_1DC40(M735_INSRESULT *result, M735_SET *set, void **value);
M735_SET *fn_1_1DD7C(M735_SET *dst, M735_SET *src);
void *fn_1_1DE80(M735_SET *set, u8 *comp, u8 *alloc);
void fn_1_1DEC0(M735_TREENODE **result, M735_SET *set, void **value);
M735_CHNODE *fn_1_1DFA8(M735_TREE *map, M735_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M735_TREENODE *fn_1_1E0E8(M735_SET *set, M735_TREENODE *parent, u8 left, u8 leftmost, void **value);
M735_TREENODE *fn_1_1E234(M735_SET *set, M735_TREENODE *src);
void fn_1_1E924(u32 *parentColor, u8 red);
void fn_1_1E950(M735_TREENODE *node, u8 red);
u8 fn_1_1E97C(M735_TREENODE *node);
void fn_1_1E9AC(u32 *parentColor, M735_TREENODE *parent);
void fn_1_1E9C0(M735_SET *set, M735_TREENODE **it);
void fn_1_1EAFC(M735_TREENODE *z, M735_TREENODE *root);
void *fn_1_1F8DC(void *pair, s32 ch, M735_SET *set);
M735_SET *fn_1_1F934(M735_SET *set, s16 del);
void *fn_1_1F9B8(void *owner, s16 del);
M735_EVRECV *fn_1_1FA14(M735_EVRECV *recv, s16 del);
float fn_1_1FA6C(float frames);
void fn_1_1FA84(void *alloc);
void fn_1_1FA88(void *alloc);
void fn_1_1FA8C(void *alloc);
void fn_1_1FA90(void *alloc);
void fn_1_1FA94(void *alloc);
void fn_1_1FA98(void *alloc, void *ptr);
void fn_1_1FAC0(void *alloc);
void fn_1_1FAC4(void *alloc, void *ptr);
void fn_1_1FAEC(void *alloc, void *pair);
void fn_1_1FB18(void *alloc, M735_CHPAIR *dst, M735_CHPAIR *src);
void *fn_1_1FB6C(M735_CHPAIR *dst, M735_CHPAIR *src);
M735_SET *fn_1_1FBB8(M735_SET *dst, M735_SET *src);
void fn_1_1FBF4(void *alloc, u32 *ptr, u32 *value);
void *fn_1_1FC28(void *alloc, u32 num);
void *fn_1_1FC8C(M735_VECTOR *vec, s16 del);
void fn_1_1FD18(M735_VECTOR *vec);
void fn_1_1FD74(M735_VECTOR *vec, M735_EVENT *first, M735_EVENT *last, u8 *alloc);
void fn_1_1FEF4(M735_VECTOR *vec, M735_EVENT *pos, s32 num, M735_EVENT *value);
void fn_1_205F8(M735_EVQUEUE *queue);
void fn_1_2067C(M735_EVQUEUE *queue, M735_EVENT *event);
M735_EVQUEUE *fn_1_20710(M735_EVQUEUE *queue, u8 *comp, M735_VECTOR *src);
void fn_1_207F4(M735_EVENT *first, M735_EVENT *last, u8 *comp);
void fn_1_2091C(M735_EVENT *first, M735_EVENT *last, u8 *comp);
void fn_1_20A40(M735_EVENT *first, M735_EVENT *last, u8 *comp);
void fn_1_20BC8(M735_EVENT *first, s32 len, s32 hole, M735_EVENT *value, u8 *comp);
void *fn_1_20CB4(void *a, void *b);
void fn_1_20CBC(char *msg);
M735_LISTENER *fn_1_20CF8(M735_LISTENER *obj, s32 eventId);
M735_LISTENER *fn_1_20D7C(M735_LISTENER *obj, s16 del);
M735_LISTENER *fn_1_20DD4(M735_LISTENER *obj, s16 del);
M735_GOBJMAN *fn_1_20E40(M735_GOBJMAN *man);
M735_TREE *fn_1_20ECC(M735_TREE *map, s16 del);
M735_GOBJMAN *fn_1_20F50(M735_GOBJMAN *man, s16 del);
void fn_1_2117C(M735_GOBJMAN *man, M735_LISTENER *obj);
void fn_1_21264(M735_LINKNODE *node);
void fn_1_21298(M735_GOBJMAN *man, M735_TREEPAIR *pair);
void fn_1_21404(void);
void fn_1_215B4(s32 id, void (*func)(void));
void fn_1_216BC(s32 id, void (*func)(void));
M735_LINKNODE *fn_1_217C4(s32 id);
s32 fn_1_21850(s32 id);
void fn_1_21944(s32 id, M735_VECTOR *out);
M735_TREE *fn_1_21A74(M735_TREE *map, s16 del);
M735_TREE *fn_1_21AF0(M735_TREE *map, s16 del);
M735_TREE *fn_1_21B74(M735_TREE *map, s16 del);
void fn_1_21BF0(M735_TREENODE **result, M735_TREE *map, s32 *key);
M735_TREEPAIR *fn_1_21CFC(M735_TREE *map, s32 *key);
u8 fn_1_21E24(M735_TREE *map, s32 *key);
void fn_1_21F68(M735_TREENODE **result, M735_TREE *map, s32 *key);
void fn_1_22074(M735_TREE *map, M735_TREENODE *node);
void *fn_1_224D4(void *tree);
void *fn_1_224DC(void *tree);
void fn_1_224E0(M735_INSRESULT *result, M735_TREE *map, M735_TREEPAIR *pair);
void fn_1_22634(M735_TREE *map, u8 *comp, u8 *alloc);
void fn_1_22674(M735_TREE *map, M735_TREENODE *node);
void *fn_1_22AD4(void *tree);
void *fn_1_22ADC(void *tree);
void fn_1_22AE0(M735_INSRESULT *result, M735_TREE *map, M735_TREEPAIR *pair);
void fn_1_22C34(M735_TREE *map, u8 *comp, u8 *alloc);
M735_TREENODE *fn_1_22C74(M735_TREE *map, M735_TREENODE *parent, u8 left, u8 leftmost, M735_TREEPAIR *pair);
M735_TREENODE *fn_1_22DDC(M735_TREE *map, M735_TREENODE *parent, u8 left, u8 leftmost, M735_TREEPAIR *pair);
void fn_1_22F44(M735_TREE *map, M735_TREENODE **it);
void *fn_1_23080(void *obj, s16 del);
void fn_1_230DC(M735_LINKNODE *list, void (*func)(M735_LINKNODE *));
M735_LINKNODE *fn_1_231CC(M735_LINKNODE *node, s16 del);
void fn_1_23224(void *alloc);
void fn_1_23228(void *alloc);
void fn_1_2322C(void *alloc);
void fn_1_23230(void *alloc);
void fn_1_23234(void *alloc, void *ptr);
void fn_1_2325C(void *alloc);
void fn_1_23260(void *alloc, void *ptr);
void fn_1_23288(void *alloc);
M735_HOOKOBJ *fn_1_2328C(M735_HOOKOBJ *obj);
M735_HOOKOBJ *fn_1_232E0(M735_HOOKOBJ *obj, s16 del);
void fn_1_23354(HU3D_MODEL *model, Mtx *mtx);
void fn_1_23398(void);
void fn_1_233DC(void);
void fn_1_23418(s32 cam, s32 layer, void (*func)(s16 cam, s16 layer, void *data), void *data);
void fn_1_234B4(M735_TREE *mgr, s32 cam, s32 layer, M735_CAMHOOK *hook);
M735_HOOKLIST *fn_1_23670(M735_HOOKLIST *list, s16 del);
void fn_1_23700(s16 layer);
void fn_1_23870(M735_TREE *mgr);
void fn_1_23954(M735_TREE *layers, s32 camBit);
void fn_1_23A58(M735_HOOKLIST *list);
M735_TREE *fn_1_23AF4(M735_TREE *mgr);
M735_TREE *fn_1_23B48(M735_TREE *tree, s16 del);
M735_TREE *fn_1_23BCC(M735_TREE *mgr, s16 del);
M735_HOOKLIST *fn_1_23C78(M735_HOOKLIST *list, s16 del);
M735_HLNODE **fn_1_23D00(M735_HLNODE **result, M735_HOOKLIST *list, M735_HLNODE **first, M735_HLNODE **last);
void fn_1_23DDC(M735_HLNODE **result, M735_HOOKLIST *list, M735_HLNODE **pos, M735_CAMHOOK **hook);
M735_HOOKLIST *fn_1_23F50(M735_HOOKLIST *list);
M735_TREE *fn_1_23F84(M735_TREE *tree, s16 del);
M735_TREE *fn_1_24000(M735_TREE *tree, s16 del);
void fn_1_2407C(M735_TREENODE **result, M735_TREE *tree, u32 *key);
void fn_1_24188(M735_TREENODE **result, M735_TREE *tree, u32 *key);
void fn_1_24294(M735_TREE *tree, M735_TREENODE *node);
void *fn_1_246F4(M735_TREE *tree);
void *fn_1_246FC(M735_TREE *tree);
void fn_1_24700(M735_INSRESULT *result, M735_TREE *map, M735_TREEPAIR *pair);
M735_TREE *fn_1_24854(M735_TREE *tree, u8 *comp, u8 *alloc);
void fn_1_24894(M735_TREE *tree, M735_TREENODE *node);
void *fn_1_24CF4(M735_TREE *tree);
void *fn_1_24CFC(M735_TREE *tree);
void fn_1_24D00(M735_INSRESULT *result, M735_TREE *map, M735_TREEPAIR *pair);
M735_TREE *fn_1_24E54(M735_TREE *tree, u8 *comp, u8 *alloc);
M735_TREENODE *fn_1_24E94(M735_TREE *tree, M735_TREENODE *parent, u8 left, u8 leftmost, M735_TREEPAIR *pair);
M735_TREENODE *fn_1_24FFC(M735_TREE *tree, M735_TREENODE *parent, u8 left, u8 leftmost, M735_TREEPAIR *pair);
M735_TREE *fn_1_25164(M735_TREE *mgr, s16 del);
M735_PTROWNER *fn_1_251C0(M735_PTROWNER *owner, s16 del);
void fn_1_25258(void *alloc);
void fn_1_2525C(void *alloc);
void fn_1_25260(void *alloc);
void fn_1_25264(void *alloc);
void fn_1_25268(void *alloc, M735_TREENODE *node, s32 num);
void fn_1_25290(void *alloc, u32 *key);
void fn_1_25294(void *alloc, M735_TREENODE *node, s32 num);
void fn_1_252BC(void *alloc, u32 *key);
void fn_1_252C0(M735_LINKNODE *node);
M735_LINKNODE *fn_1_252CC(M735_LINKNODE *node, s16 del);
void fn_1_25330(M735_LINKNODE *node);
void fn_1_25354(M735_LINKNODE *node, M735_LINKNODE *head);
void fn_1_25384(M735_LINKNODE *node, M735_LINKNODE *head);
void fn_1_253B4(M735_LINKNODE *src, M735_LINKNODE *dst);
void fn_1_2543C(M735_LINKNODE *list, u8 (*comp)(M735_LINKNODE *, M735_LINKNODE *));
M735_LINKNODE *fn_1_254F4(u8 (*comp)(M735_LINKNODE *, M735_LINKNODE *), M735_LINKNODE *list);
M735_LINKNODE *fn_1_25B9C(M735_LINKNODE **list);
M735_LINKNODE *fn_1_25BF0(u8 (*comp)(M735_LINKNODE *, M735_LINKNODE *), M735_LINKNODE *a, M735_LINKNODE *b);
void fn_1_25C9C(s32 ch);
BOOL fn_1_25D34(void);
void fn_1_25DC0(void);
void fn_1_25E30(void);
s32 fn_1_25EF8(void);
void fn_1_25F08(void);
M735_LINKNODE *fn_1_25F60(M735_LINKNODE *head, s16 del);
M735_MGCORE *fn_1_25FB8(M735_MGCORE *core);
M735_MGCORE *fn_1_2603C(M735_MGCORE *core, s16 del);
void fn_1_26144(M735_MGCORE *core, s32 objMax, s32 prio);
void fn_1_261C8(M735_MGCORE *core);
void fn_1_26230(void);
void fn_1_26244(OMOBJ *obj);
u8 fn_1_262E8(M735_MGCORE *core);
void fn_1_26354(OMOBJ *obj);
void fn_1_26450(s32 player);
BOOL fn_1_264C4(s32 player);
void fn_1_26538(void);
void fn_1_26598(void);
u8 fn_1_265F8(void);
void fn_1_26674(void);
void fn_1_26854(s32 mes);
void fn_1_268D4(void);
void fn_1_26900(void);
void fn_1_2692C(void);
void fn_1_26950(void);
void fn_1_26954(M735_THREAD *thread);
void fn_1_269B4(M735_THREAD *thread);
void *fn_1_26A14(void *obj, s16 del);
void fn_1_26A70(void);
void fn_1_26AF0(M735_MGCORE *core);
void fn_1_26AF4(M735_MODEL *model);
M735_MODEL *fn_1_26B70(M735_MODEL *model, void *data);
M735_MODEL *fn_1_26C0C(M735_MODEL *model, u32 dataNum);
void fn_1_26C50(M735_MODEL *model, u32 dataNum);
M735_MODEL *fn_1_26CF0(M735_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_26D8C(s32 type);
M735_MODEL *fn_1_26DF8(M735_MODEL *model, s32 charNo, s32 type);
M735_MODEL *fn_1_26F0C(M735_MODEL *model, M735_MODEL *src);
M735_MODEL *fn_1_26FBC(M735_MODEL *model, M735_MODEL *src);
void fn_1_27070(M735_MODEL *model, s16 id);
void fn_1_270B8(M735_MODEL *model, u32 attr);
void fn_1_270F0(M735_MODEL *model, u32 attr);
u32 fn_1_27128(M735_MODEL *model);
void fn_1_2715C(M735_MODEL *model, M735_XFORMOBJ *obj);
void fn_1_271D8(M735_MODEL *model, HuVecF *pos);
void fn_1_27220(M735_MODEL *model, HuVecF *pos);
void fn_1_27268(M735_MODEL *model, HuVecF *rot);
void fn_1_272B0(M735_MODEL *model, HuVecF *rot);
void fn_1_272F8(M735_MODEL *model, float rotY);
float fn_1_27348(M735_MODEL *model);
void fn_1_27384(M735_MODEL *model, HuVecF *scale);
void fn_1_273CC(M735_MODEL *model, float scale);
void fn_1_27414(M735_MODEL *model, float tpLvl);
void fn_1_2744C(M735_MODEL *model, s16 layer);
void fn_1_27484(M735_MODEL *model, u16 camBit);
u8 fn_1_274BC(M735_MODEL *model, u16 camBit);
s16 fn_1_27508(M735_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
void fn_1_27570(M735_MODEL *model, u8 dynamic);
void fn_1_275B4(M735_MODEL *model, HuVecF *amb);
void fn_1_275F8(M735_MODEL *model, void *hookData);
MtxPtr fn_1_27618(M735_MODEL *model);
void fn_1_27638(M735_MODEL *model, Mtx mtx);
void fn_1_276A0(M735_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_276E4(M735_MODEL *model, char *objName);
void fn_1_27730(M735_MODEL *model, M735_VECTOR *out);
void fn_1_277DC(M735_MODEL *model, M735_VECTOR *out, char *exclude);
M735_VECTOR *fn_1_27874(M735_VECTOR *vec, s16 del);
M735_VECTOR *fn_1_27908(M735_VECTOR *vec, s16 del);
void fn_1_27994(M735_MODEL *model, M735_VECTOR *out, M735_VECTOR *exclude);
void fn_1_27B10(M735_MODEL *model);
void fn_1_27B40(M735_MODEL *model, char *objName);
void fn_1_27BA4(M735_MODEL *model, char *objName);
void fn_1_27C08(M735_MODEL *model);
void fn_1_27C38(M735_MODEL *model);
void fn_1_27C68(M735_MODEL *model, char *objName);
void fn_1_27CA0(M735_MODEL *model);
void fn_1_27CD0(M735_MODEL *model, char *objName);
void fn_1_27D34(M735_MODEL *model, char *objName);
void fn_1_27D94(M735_MODEL *model, char *objName);
void fn_1_27DF4(M735_MODEL *model, char *objName);
void fn_1_27E88(M735_MODEL *model, char *objName);
void fn_1_27F1C(M735_MODEL *model, char *objName, HuVecF *pos);
void fn_1_27F6C(M735_MODEL *model, float time);
void fn_1_27FA4(M735_MODEL *model, float time);
void fn_1_27FDC(M735_MODEL *model, float time);
void fn_1_28014(M735_MODEL *model, float start, float end);
float fn_1_2808C(M735_MODEL *model);
float fn_1_28110(M735_MODEL *model);
float fn_1_28144(M735_MODEL *model);
float fn_1_28178(M735_MODEL *model);
float fn_1_281AC(M735_MODEL *model);
float fn_1_281E0(M735_MODEL *model);
void fn_1_28214(M735_MODEL *model, float speed, u8 perSecond);
void fn_1_2831C(M735_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_283BC(M735_MODEL *model);
u8 fn_1_28424(M735_MODEL *model);
u8 fn_1_2854C(M735_MODEL *model);
void fn_1_28590(M735_MODEL *model);
void fn_1_285C0(M735_MODEL *model);
void fn_1_285F0(M735_MODEL *model, char *objName, u32 attr);
void fn_1_28630(M735_MODEL *model, char *objName, s16 hookId);
void fn_1_28670(M735_MODEL *model);
void fn_1_286A0(M735_MODEL *model, char *objName, s16 id);
void fn_1_286F4(void);
void fn_1_28708(void);
char **fn_1_2871C(M735_VECTOR *vec, char **pos);
M735_MOTMODEL *fn_1_287AC(M735_MOTMODEL *mm, u32 dataNum);
M735_VECTOR *fn_1_28818(M735_VECTOR *vec, s16 del);
M735_VECTOR *fn_1_28878(M735_VECTOR *vec, s16 del);
M735_MOTMODEL *fn_1_288D0(M735_MOTMODEL *mm, M735_MODEL *src);
M735_MOTMODEL *fn_1_2893C(M735_MOTMODEL *mm, s16 del);
void fn_1_289C8(M735_MOTMODEL *mm, u32 dataNum);
void fn_1_28A64(M735_MOTMODEL *mm, u32 *list, s32 num);
void fn_1_28B28(M735_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_28C1C(M735_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr);
void fn_1_28D30(M735_MOTMODEL *mm, u32 dataNum);
void fn_1_28DA8(M735_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_28E78(M735_MOTMODEL *mm, u32 dataNum, u16 attr);
u8 fn_1_28EB4(M735_MOTMODEL *mm);
u8 fn_1_28EF8(M735_MOTENT *ent, u32 dataNum);
s16 fn_1_28F0C(M735_MOTMODEL *mm, u32 dataNum);
void fn_1_29088(M735_VECTOR *vec, M735_MOTENT *pos, u32 num, M735_MOTENT *value);
void *fn_1_296C0(M735_VECTOR *vec, s16 del);
void fn_1_2974C(M735_VECTOR *vec);
void fn_1_297A8(M735_MT *mt, u32 seed);
void fn_1_2981C(M735_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_299E0(M735_MT *mt);
s32 fn_1_29B6C(M735_MT *mt);
float fn_1_29D04(M735_MT *mt);
float fn_1_29EC8(M735_MT *mt);
float fn_1_2A08C(M735_MT *mt);
double fn_1_2A260(M735_MT *mt);
float fn_1_2A5D8(M735_MT *mt);
void fn_1_2A7A8(u32 seed);
s32 fn_1_2A7D8(void);
s32 fn_1_2A800(s32 max);
float fn_1_2A85C(void);
float fn_1_2A884(float max);
float fn_1_2A8BC(float min, float max);
void fn_1_2A90C(void);

/* ---- The game (game.c): functions the library calls ---- */
double fn_1_2B98(double sec);
s32 fn_1_30F4(s32 sec);
void fn_1_7610(M735_VECTOR *vec, u32 *pos, s32 num, u32 *value);
void fn_1_5544(M735_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void *fn_1_5B94(M735_VECTOR *vec, s16 del);
void fn_1_5B38(M735_VECTOR *vec);
float fn_1_4D9C(M735_WRAPANGLE *a, float x);
void fn_1_4B38(M735_WRAPANGLE *a, float x, double rate);
float fn_1_4B94(M735_WRAPANGLE *a, float x);
float fn_1_4C30(M735_WRAPANGLE *a);
M735_WRAPANGLE *fn_1_4C38(M735_WRAPANGLE *a, float lo, float hi, float x);

void fn_1_2BD78(void);
s32 fn_1_2BD7C(void);
M735_THREAD *fn_1_2BDA0(M735_THREAD *th, u32 stackSize);
M735_THREAD *fn_1_2BE1C(M735_THREAD *th, s16 del);
u8 fn_1_2BE80(M735_THREAD *th);
s32 fn_1_2BEC8(M735_THREAD *th, s32 value);
s32 fn_1_2BF4C(M735_THREAD *th, s32 value);
void *fn_1_2BFAC(void *arg);
M735_OSTHREAD *fn_1_2C008(M735_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M735_OSTHREAD *fn_1_2C090(M735_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_2C10C(M735_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M735_OSTHREAD *fn_1_2C1D0(M735_OSTHREAD *th, s16 del);
u32 fn_1_2C2E8(M735_OSTHREAD *th);
BOOL fn_1_2C388(u32 *stack, s32 mode);
void fn_1_2C3FC(u32 *stack, u32 words);
M735_SCOREBOX *fn_1_2B37C(M735_SCOREBOX *box, s32 w, s32 h);
M735_SCOREBOX *fn_1_2B438(M735_SCOREBOX *box, s32 w, s32 unused, s32 charNo);
M735_SCOREBOX *fn_1_2B4EC(M735_SCOREBOX *box, s32 w, s32 unused, u8 *charTbl, s32 num);
void fn_1_2B5D0(M735_SCOREBOX *box);
M735_SCOREBOX *fn_1_2B668(M735_SCOREBOX *box, s16 del);
float fn_1_2B6CC(M735_SCOREBOX *box);
float fn_1_2B6D4(M735_SCOREBOX *box);
float fn_1_2B7A0(M735_SCOREBOX *box);
s32 fn_1_2B7F8(M735_SCOREBOX *box);
void fn_1_2B868(M735_SCOREBOX *box, float x, float y);
void fn_1_2BABC(M735_SCOREBOX *box, s32 x0, s32 x1, s32 y0, s32 y1);
void fn_1_2BB24(M735_SCOREBOX *box, s32 x);
void fn_1_2BB60(M735_SCOREBOX *box, s32 x);
void fn_1_2BBA0(M735_SCOREBOX *box, s32 y);
void fn_1_2BBE0(M735_SCOREBOX *box, s32 y);
void fn_1_2BC20(M735_SCOREBOX *box, s32 charNo);
void fn_1_2BC60(M735_SCOREBOX *box, float tpLvl);
#endif
