#ifndef M737DLL_H
#define M737DLL_H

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
typedef struct M737_WRAPANGLE_s {
    float min; /* 0x00 */
    float max; /* 0x04 */
    float range; /* 0x08 */
    float value; /* 0x0C */
} M737_WRAPANGLE;

typedef struct M737_COMPAD_s {
    u16 camBit; /* 0x00 */
    M737_WRAPANGLE dir; /* 0x04 */
    float stickX; /* 0x14 */
    float stickY; /* 0x18 */
    u32 btnDown; /* 0x1C */
    u32 btn; /* 0x20 */
} M737_COMPAD;

typedef struct M737_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M737_PANINFO;

typedef struct M737_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M737_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M737_FILE_s {
    u8 data[0x50];
} M737_FILE;
extern M737_FILE __files[];
#define M737_STDERR (&__files[2])
int fprintf(M737_FILE *file, const char *fmt, ...);
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, s32 wrapS, s32 wrapT, s32 filter);

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M737_TREENODE_s {
    struct M737_TREENODE_s *left; /* 0x00 */
    struct M737_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M737_TREENODE;

typedef struct M737_TREE_s {
    u32 size; /* 0x00 */
    M737_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M737_TREENODE *leftmost; /* 0x0C */
} M737_TREE;

typedef struct M737_TREEPAIR_s {
    u32 key;
    void *value;
} M737_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M737_MEMBLOCK_s {
    struct M737_MEMBLOCK_s *next; /* 0x00 */
    struct M737_MEMBLOCK_s *prev; /* 0x04 */
    struct M737_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x10];
} M737_MEMBLOCK;

typedef struct M737_MEMMAN_s {
    M737_MEMBLOCK *freeList; /* 0x00 */
    M737_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M737_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M737_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M737_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M737_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M737_VECTOR;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M737_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M737_FITVIEW;

typedef struct M737_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M737_FITTARGET;

typedef struct M737_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M737_VECTOR pts; /* 0x34: HuVecF */
    M737_VECTOR rad; /* 0x40: float */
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
} M737_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M737_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M737_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M737_SET_s {
    u32 size; /* 0x00 */
    M737_TREENODE *root; /* 0x04: the header node's left */
    M737_TREENODE *leftmost; /* 0x08 */
} M737_SET;

typedef struct M737_CHNODE_s {
    struct M737_CHNODE_s *left; /* 0x00 */
    struct M737_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    s32 ch; /* 0x0C */
    M737_SET set; /* 0x10 */
} M737_CHNODE;

typedef struct M737_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M737_EVMSG;

typedef struct M737_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M737_EVENT;

typedef struct M737_EVQUEUE_s {
    M737_VECTOR events; /* 0x00: M737_EVENT */
    u8 comp; /* 0x0C */
} M737_EVQUEUE;

typedef struct M737_BROADCASTER_s {
    M737_TREE channels; /* 0x00 */
    M737_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M737_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M737_EVRECV_s {
    void **vtbl;
} M737_EVRECV;

/* An event dispatcher (not in m702): handlers registered by the event's first parameter. */
typedef struct M737_EVHANDLER_s {
    void **vtbl; /* vtbl[2] dtor, vtbl[3] OnEvent(self, msg) */
} M737_EVHANDLER;

typedef struct M737_EVDISPATCH_s {
    M737_EVRECV base; /* 0x00 */
    M737_TREE *handlers; /* 0x04 */
} M737_EVDISPATCH;

typedef struct M737_EVFUNC_s {
    u8 (*func)(M737_EVRECV *recv, M737_EVMSG *msg);
    M737_EVMSG *msg;
} M737_EVFUNC;

typedef struct M737_INSRESULT_s {
    void *node;
    u8 inserted;
} M737_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M737_CHPAIR_s {
    s32 ch;
    M737_SET set;
} M737_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M737_DEBUGCAM_s {
    M737_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M737_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M737_LINKNODE_s {
    struct M737_LINKNODE_s *prev; /* 0x00 */
    struct M737_LINKNODE_s *next; /* 0x04 */
} M737_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M737_LISTENER_s {
    M737_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M737_LISTENER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M737_GOBJMAN_s {
    M737_TREE lists; /* 0x00: map<s32, M737_LINKNODE *> */
    M737_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M737_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M737_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (the main object). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M737_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M737_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M737_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M737_MT;

/* sphere.cpp (math.c): a sphere. */
typedef struct M737_SPHERE_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M737_SPHERE;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M737_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} OSSemaphore;
void OSInitSemaphore(OSSemaphore *sem, s32 count);
s32 OSWaitSemaphore(OSSemaphore *sem);
s32 OSSignalSemaphore(OSSemaphore *sem);

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M737_OSTHREAD_s {
    OSThread thread; /* 0x000: 0x310 in this SDK's header, 0x318 in the game's */
    u32 threadPad[2]; /* 0x310 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M737_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M737_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M737_OSTHREAD os; /* 0x008 */
    OSSemaphore sem; /* 0x328 */
    s32 value; /* 0x334 */
} M737_THREAD;

/* timer.cpp: a minigame timer. */
typedef struct M737_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M737_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M737_MODEL_s {
    s16 id; /* 0x00 */
} M737_MODEL;

/* A motion loaded for a model, by data number. */
typedef struct M737_MOTENT_s {
    u32 dataNum; /* 0x00 */
    s16 motId; /* 0x04 */
} M737_MOTENT;

/* A model with the joint motions loaded for it (vector of M737_MOTENT at 0x4). */
typedef struct M737_MOTMODEL_s {
    M737_MODEL model; /* 0x00 */
    M737_VECTOR mots; /* 0x04 */
} M737_MOTMODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M737_HOOKOBJ_s {
    M737_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M737_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's a helper applies it to a model). */
typedef struct M737_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M737_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M737_CAMMOTION_s {
    M737_MODEL model; /* 0x00 */
    M737_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M737_CAMMOTION;

typedef struct M737_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M737_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M737_CHARMODEL_s {
    M737_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M737_VECTOR motions; /* 0x08: M737_CHARMOT */
} M737_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M737_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M737_CHARMODEL chr; /* 0x04 */
} M737_PLAYER;

typedef struct M737_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M737_CHARMOTFUNC;

/* __register_global_object chain entry. */
typedef struct M737_DTORLINK_s {
    struct M737_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M737_DTORLINK;

/* scorebox.cpp (not in m702): a score box sprite group that stays inside its bounds. */
typedef struct M737_SCOREBOX_s {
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
} M737_SCOREBOX;

/* particle.cpp: a Hu3D particle model with a C++ hook (as in m749). */
typedef struct M737_PARTICLE_s {
    M737_MODEL model; /* 0x00 */
    u8 pad2[2];
    HU3D_PARTICLE_HOOK hook; /* 0x04 */
    void *obj; /* 0x08 */
} M737_PARTICLE;

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M737_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M737_PTMF;

/* An eased value: max frames from from to to (sub2.cpp). */
typedef struct M737_EASE_s {
    s32 max; /* 0x00 */
    s32 count; /* 0x04 */
    float cur; /* 0x08 */
    float from; /* 0x0C */
    float to; /* 0x10 */
} M737_EASE;

/* A 2D sprite drawn by the sprite manager (0x50, sub2.cpp), sorted by prio. */
typedef struct M737_SPR2D_s {
    u32 dataNum; /* 0x00: -1 for a plain rectangle */
    s32 prio; /* 0x04 */
    s32 bmpNum; /* 0x08 */
    s32 bmpNo; /* 0x0C */
    float u0; /* 0x10 */
    float u1; /* 0x14 */
    float v0; /* 0x18 */
    float v1; /* 0x1C */
    float w; /* 0x20 */
    float h; /* 0x24 */
    float x; /* 0x28 */
    float y; /* 0x2C */
    float sx; /* 0x30 */
    float sy; /* 0x34 */
    GXColor color; /* 0x38 */
    M737_EASE fade; /* 0x3C */
} M737_SPR2D;

/* The sprite manager (0x14, its global): draws every M737_SPR2D in a sprite group's function. */
typedef struct M737_SPRMAN_s {
    M737_LISTENER listener; /* 0x00 */
    s16 grp; /* 0x10 */
    u8 pad12[2];
} M737_SPRMAN;

typedef BOOL (*M737_SPRLESS)(M737_SPR2D *a, M737_SPR2D *b);

/* A row of icons on a score box (0x50, sub1.cpp): each icon is a pair of sprites. */
typedef struct M737_ICON_s {
    M737_SPR2D spr[2]; /* 0x00 */
} M737_ICON;

typedef struct M737_ICONROW_s {
    M737_LISTENER listener; /* 0x00 */
    M737_SCOREBOX box; /* 0x10 */
    M737_VECTOR icons; /* 0x3C: vector<M737_ICON> */
    s32 num; /* 0x48 */
    s32 value; /* 0x4C: icons lit */
} M737_ICONROW;

/* ---- The game (game.c) ---- */

/* Left out of the SDK and actman headers (implicit there for other games' matches). */
void GXSetTevIndWarp(GXTevStageID tev_stage, GXIndTexStageID ind_stage, GXBool signed_offsets, GXBool replace_mode, GXIndTexMtxID matrix_sel);
void MgActorPosSetHit(MGPLAYER *player, HuVecF *pos);

void fn_1_54BC(M737_VECTOR *vec, u32 *pos, s32 num, u32 *value);
double fn_1_626C(double sec);
s32 fn_1_6280(s32 sec);
float fn_1_1174C(float sec);

HU3D_CAMERA *fn_1_13B88(u16 mask);
M737_PANINFO *fn_1_13BEC(u16 mask);
float fn_1_13C50(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M737_PANINFO *info);
s32 fn_1_13DA4(float dist);
s16 fn_1_13E98(HuVecF *screen, M737_PANINFO *info);
s32 fn_1_13F88(s32 seNo);
void fn_1_13FB0(s32 seNo);
void fn_1_13FD8(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_14004(void);
void fn_1_14008(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_14068(s32 layout);
s32 fn_1_14490(u16 camMask, HuVecF *pos);
s16 fn_1_14614(u16 mask, HuVecF *pos);
void fn_1_148AC(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_14C8C(u16 mask, s32 seId, HuVecF *pos);
void fn_1_14F4C(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_15214(u16 mask, s32 seId, HuVecF *pos);
void fn_1_1560C(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_15A0C(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_15CDC(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_15F9C(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_1613C(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_162D4(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_16720(s32 seNo, s16 pitch);
M737_TREE *fn_1_16758(void);
M737_TREE *fn_1_167D8(M737_TREE *tree, s16 del);
void fn_1_1685C(void);
ANIMDATA *fn_1_168F8(u32 dataNum);
M737_TREE *fn_1_169B8(void);
void fn_1_16A38(void);
void fn_1_16AD4(u32 *dataNum, s32 num);
ANIMDATA *fn_1_16BC4(u32 dataNum);
void fn_1_16CA0(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M737_TREE *fn_1_16DE8(M737_TREE *tree, s16 del);
M737_TREEPAIR *fn_1_16E64(M737_TREE *tree, u32 *key);
void fn_1_16F8C(M737_TREENODE **result, M737_TREE *tree, u32 *key);
void fn_1_17098(M737_TREE *tree, M737_TREENODE *node);
void *fn_1_174F8(M737_TREE *tree);
void *fn_1_17500(M737_TREE *tree);
M737_TREE *fn_1_17504(M737_TREE *tree, u8 *comp, u8 *alloc);
M737_TREENODE *fn_1_17544(M737_TREE *tree, M737_TREENODE *parent, u8 left, u8 leftmost, M737_TREEPAIR *pair);
void fn_1_176AC(M737_TREENODE *x, M737_TREENODE *root);
void fn_1_17AEC(M737_TREENODE *x, M737_TREENODE **root);
void fn_1_17BB4(M737_TREENODE *x, M737_TREENODE **root);
M737_TREE *fn_1_17C7C(M737_TREE *tree, s16 del);
void fn_1_17CD8(void *alloc);
void fn_1_17CDC(M737_TREE *tree);
void fn_1_17CE0(void *alloc, M737_TREENODE *node, s32 num);
void fn_1_17D08(void *alloc, void *pair);
void *fn_1_17D0C(s32 size);
void fn_1_17D90(void);
void fn_1_17E5C(void *obj, void (*dtor)(void *, s32), M737_DTORLINK *link);
void fn_1_17E84(void);
asm s32 fn_1_17EE4(register void *ptmf);
asm s32 fn_1_17F14(register void *a, register void *b);
asm void fn_1_17F50(void);
asm void fn_1_17F84(void);
asm void fn_1_17FB8(void);
asm void fn_1_17FE0(void);
asm void *fn_1_18008(register s32 offset, register void *src, register void *dst);
void *fn_1_1802C(u32 size);
void *fn_1_180AC(u32 size);
void fn_1_1812C(void *ptr);
void fn_1_18190(void *ptr);
void *fn_1_181F4(M737_MEMMAN *man, M737_MEMBLOCK *block, s32 size);
M737_MEMMAN *fn_1_18288(void *buf, s32 size);
void fn_1_182D8(M737_MEMMAN *man, void *ptr);
void fn_1_183BC(M737_MEMMAN *man, M737_MEMBLOCK *block);
void fn_1_18400(M737_MEMMAN *man, void *start, s32 size);
void *fn_1_18478(M737_MEMMAN *man, u32 size);
M737_MEMBLOCK *fn_1_184E0(M737_MEMMAN *man, u32 size);
M737_COMPAD *fn_1_18538(M737_COMPAD *pad, u16 camBit, float dir);
M737_COMPAD *fn_1_185CC(M737_COMPAD *pad, s16 del);
void fn_1_18618(M737_COMPAD *pad, float dir);
void fn_1_18680(M737_COMPAD *pad, u32 btn);
void fn_1_18690(M737_COMPAD *pad, u32 btn);
void fn_1_186A0(M737_COMPAD *pad);
void fn_1_186B0(M737_COMPAD *pad);
void fn_1_186C0(M737_COMPAD *pad);
void fn_1_186D0(M737_COMPAD *pad, HuVecF *dir, float rate);
void fn_1_18900(M737_COMPAD *pad, MGPLAYER *player);
void fn_1_18A9C(M737_COMPAD *pad);
void fn_1_18AE8(M737_WRAPANGLE *a, float x);
float fn_1_18B24(M737_WRAPANGLE *a, float x);
void fn_1_18B60(M737_WRAPANGLE *a, float x, double rate);
float fn_1_18BD4(M737_WRAPANGLE *a, float x);
float fn_1_18C70(M737_WRAPANGLE *a);
M737_WRAPANGLE *fn_1_18C78(M737_WRAPANGLE *a, float lo, float hi, float x);
float fn_1_18DDC(M737_WRAPANGLE *a, float from, float to);
void fn_1_18FF4(M737_CAMERA *cam, float pitch, float yaw);
void fn_1_190B8(M737_CAMERA *cam, float pitch);
void fn_1_19310(M737_CAMERA *cam, float roll);
void fn_1_1937C(M737_CAMERA *cam);
void fn_1_193D8(M737_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_19480(M737_CAMERA *cam, Mtx out);
void fn_1_194D4(M737_CAMERA *cam, HuVecF *ofs);
void fn_1_1953C(M737_CAMERA *cam, HuVecF *ofs);
void fn_1_19590(M737_CAMERA *cam);
void fn_1_19624(M737_CAMERA *cam, HuVecF *pos);
void fn_1_19690(M737_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_19748(M737_CAMERA *cam, u16 bit);
void fn_1_19788(M737_CAMERA *cam, u16 bit);
void fn_1_197C8(M737_CAMERA *cam);
float fn_1_19800(M737_CAMERA *cam, M737_FITVIEW *view, M737_VECTOR *targets);
M737_CAMFIT *fn_1_198CC(M737_CAMFIT *fit, s16 del);
M737_VECTOR *fn_1_19998(M737_VECTOR *vec, s16 del);
M737_VECTOR *fn_1_19A2C(M737_VECTOR *vec, s16 del);
float fn_1_19AB8(M737_CAMERA *cam, M737_FITVIEW *view, M737_FITTARGET *target);
M737_VECTOR *fn_1_19BF4(M737_VECTOR *vec, s16 del);
M737_VECTOR *fn_1_19C88(M737_VECTOR *vec, s16 del);
void fn_1_19D14(M737_CAMFIT *fit, M737_CAMERA *cam, M737_FITVIEW *view, M737_VECTOR *targets);
s32 fn_1_19DA4(M737_CAMFIT *fit, M737_CAMERA *cam, M737_VECTOR *targets);
void fn_1_19F6C(M737_CAMFIT *fit, M737_FITVIEW *view);
void fn_1_1A10C(M737_CAMFIT *fit);
void fn_1_1A3E4(M737_CAMFIT *fit);
void fn_1_1A4B8(M737_CAMFIT *fit, M737_FITVIEW *view);
void fn_1_1A7C8(M737_CAMFIT *fit, M737_CAMERA *cam);
void fn_1_1A890(M737_FITVIEW *view);
void fn_1_1A924(M737_FITVIEW *view, u16 bit);
void fn_1_1A99C(M737_FITVIEW *view, u16 bit);
M737_VECTOR *fn_1_1A9F4(M737_VECTOR *vec, s16 del);
M737_VECTOR *fn_1_1AA54(M737_VECTOR *vec, s16 del);
void fn_1_1AAAC(M737_VECTOR *vec, s32 num, void *value);
void fn_1_1ABA4(M737_VECTOR *vec, u32 num);
void fn_1_1ACD8(M737_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void fn_1_1B2CC(M737_VECTOR *vec, u32 num);
void fn_1_1B4F0(M737_VECTOR *vec);
void *fn_1_1B54C(M737_VECTOR *vec, s16 del);
M737_CAMMOTION *fn_1_1B5F0(M737_CAMMOTION *cam, u32 dataNum, u16 camBit);
M737_CAMMOTION *fn_1_1B688(M737_CAMMOTION *cam, s16 del);
void fn_1_1B718(M737_CAMMOTION *cam, u16 camBit);
void fn_1_1B7A4(M737_CAMMOTION *cam, u16 camBit);
void fn_1_1B800(M737_CAMMOTION *cam);
u8 fn_1_1B854(M737_CAMMOTION *cam);
float fn_1_1B888(M737_CAMMOTION *cam);
void fn_1_1B900(M737_CAMMOTION *cam);
void fn_1_1B960(M737_LISTENER *listener);
M737_CAMMOTION *fn_1_1B968(M737_LISTENER *listener, s16 del);
M737_MODEL *fn_1_1B970(M737_MODEL *model, s16 del);
M737_BROADCASTER *fn_1_1B9C8(M737_BROADCASTER *bc);
M737_EVQUEUE *fn_1_1BA80(M737_EVQUEUE *queue, s16 del);
M737_EVQUEUE *fn_1_1BAE8(M737_EVQUEUE *queue, s16 del);
M737_VECTOR *fn_1_1BB48(M737_VECTOR *vec, s16 del);
M737_TREE *fn_1_1BBA0(M737_TREE *map, s16 del);
M737_BROADCASTER *fn_1_1BC24(M737_BROADCASTER *bc, s16 del);
void fn_1_1BCF0(M737_TREE *map, s32 ch, void *value);
M737_CHPAIR *fn_1_1BE9C(M737_CHPAIR *pair, s16 del);
M737_CHPAIR *fn_1_1BF30(M737_CHPAIR *pair, s16 del);
void fn_1_1BFC4(M737_TREE *map, void *value);
void *fn_1_1C054(void *owner);
void *fn_1_1C128(void *owner, s16 del);
void fn_1_1C22C(void);
void fn_1_1C2FC(M737_BROADCASTER *bc, M737_EVMSG *msg);
u8 fn_1_1C4C4(M737_EVRECV *recv, M737_EVMSG *msg);
void fn_1_1C504(M737_EVMSG *msg, float delay);
M737_EVRECV *fn_1_1C780(M737_EVRECV *recv);
M737_EVRECV *fn_1_1C79C(M737_EVRECV *recv, s16 del);
void fn_1_1C888(M737_EVRECV *recv, s32 ch);
void fn_1_1C8DC(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_1CBA0(s32 ch, s32 p1, float delay);
M737_TREE *fn_1_1CE58(M737_TREE *map, s16 del);
M737_SET *fn_1_1CED4(M737_SET *set, s16 del);
u8 fn_1_1CF50(M737_SET *set, void **value);
void fn_1_1CFEC(M737_CHNODE **result, M737_TREE *map, s32 *ch);
void fn_1_1D0F8(M737_TREENODE **it);
void fn_1_1D1B0(M737_TREE *map, M737_CHNODE *node);
void *fn_1_1D978(void *tree);
void *fn_1_1D980(void *tree);
void *fn_1_1D984(void *tree);
void *fn_1_1D98C(void *tree);
void fn_1_1D990(M737_INSRESULT *result, M737_TREE *map, void *pair);
void *fn_1_1DAE4(M737_TREE *map, u8 *comp, u8 *alloc);
void fn_1_1DB24(M737_SET *set, M737_TREENODE *node);
void fn_1_1DF84(M737_INSRESULT *result, M737_SET *set, void **value);
M737_SET *fn_1_1E0C0(M737_SET *dst, M737_SET *src);
void *fn_1_1E1C4(M737_SET *set, u8 *comp, u8 *alloc);
void fn_1_1E204(M737_TREENODE **result, M737_SET *set, void **value);
M737_CHNODE *fn_1_1E2EC(M737_TREE *map, M737_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M737_TREENODE *fn_1_1E42C(M737_SET *set, M737_TREENODE *parent, u8 left, u8 leftmost, void **value);
M737_TREENODE *fn_1_1E578(M737_SET *set, M737_TREENODE *src);
void fn_1_1EC68(u32 *parentColor, u8 red);
void fn_1_1EC94(M737_TREENODE *node, u8 red);
u8 fn_1_1ECC0(M737_TREENODE *node);
void fn_1_1ECF0(u32 *parentColor, M737_TREENODE *parent);
void fn_1_1ED04(M737_SET *set, M737_TREENODE **it);
void fn_1_1EE40(M737_TREENODE *z, M737_TREENODE *root);
void *fn_1_1FC20(void *pair, s32 ch, M737_SET *set);
M737_SET *fn_1_1FC78(M737_SET *set, s16 del);
void *fn_1_1FCFC(void *owner, s16 del);
float fn_1_1FD58(float frames);
void fn_1_1FD70(void *alloc);
void fn_1_1FD74(void *alloc);
void fn_1_1FD78(void *alloc);
void fn_1_1FD7C(void *alloc);
void fn_1_1FD80(void *alloc);
void fn_1_1FD84(void *alloc, void *ptr);
void fn_1_1FDAC(void *alloc);
void fn_1_1FDB0(void *alloc, void *ptr);
void fn_1_1FDD8(void *alloc, void *pair);
void fn_1_1FE04(void *alloc, M737_CHPAIR *dst, M737_CHPAIR *src);
void *fn_1_1FE58(M737_CHPAIR *dst, M737_CHPAIR *src);
M737_SET *fn_1_1FEA4(M737_SET *dst, M737_SET *src);
void fn_1_1FEE0(void *alloc, u32 *ptr, u32 *value);
void *fn_1_1FF14(void *alloc, u32 num);
void *fn_1_1FF78(M737_VECTOR *vec, s16 del);
void fn_1_20004(M737_VECTOR *vec);
void fn_1_20060(M737_VECTOR *vec, M737_EVENT *first, M737_EVENT *last, u8 *alloc);
void fn_1_201E0(M737_VECTOR *vec, M737_EVENT *pos, s32 num, M737_EVENT *value);
void fn_1_208E4(M737_EVQUEUE *queue);
void fn_1_20968(M737_EVQUEUE *queue, M737_EVENT *event);
M737_EVQUEUE *fn_1_209FC(M737_EVQUEUE *queue, u8 *comp, M737_VECTOR *src);
void fn_1_20AE0(M737_EVENT *first, M737_EVENT *last, u8 *comp);
void fn_1_20C08(M737_EVENT *first, M737_EVENT *last, u8 *comp);
void fn_1_20D2C(M737_EVENT *first, M737_EVENT *last, u8 *comp);
void fn_1_20EB4(M737_EVENT *first, s32 len, s32 hole, M737_EVENT *value, u8 *comp);
void *fn_1_20FA0(void *a, void *b);
void fn_1_20FA8(char *msg);
M737_EVDISPATCH *fn_1_20FE4(M737_EVDISPATCH *disp, s32 ch);
M737_EVDISPATCH *fn_1_21078(M737_EVDISPATCH *disp, s16 del);
void fn_1_211B8(M737_EVDISPATCH *disp, M737_EVHANDLER *handler, s32 key);
void fn_1_21220(M737_EVDISPATCH *disp, M737_EVMSG *msg);
M737_TREE **fn_1_212C8(M737_TREE **owner, s16 del);
M737_TREE *fn_1_21368(M737_TREE *tree, s16 del);
void fn_1_213EC(void *alloc, M737_TREENODE *node);
void fn_1_21414(void *alloc, M737_TREEPAIR *pair);
M737_TREE *fn_1_21418(M737_TREE *tree, s16 del);
M737_TREENODE **fn_1_21494(M737_TREENODE **result, M737_TREE *tree, s32 *key);
M737_TREENODE **fn_1_2152C(M737_TREENODE **result, M737_TREE *tree, s32 *key);
void fn_1_215C4(M737_TREE *tree, M737_TREENODE *node);
void *fn_1_21A24(M737_TREE *tree);
void *fn_1_21A2C(M737_TREE *tree);
M737_TREENODE **fn_1_21A30(M737_TREENODE **result, M737_TREE *tree, M737_TREEPAIR *pair);
M737_TREE *fn_1_21B04(M737_TREE *tree, u8 *comp, u8 *alloc);
M737_TREENODE *fn_1_21B44(M737_TREE *tree, M737_TREENODE *parent, u8 left, u8 leftmost, M737_TREEPAIR *pair);
void fn_1_21CAC(void *alloc);
void fn_1_21CB0(void *alloc);
M737_LISTENER *fn_1_21CB4(M737_LISTENER *obj, s32 eventId);
M737_LISTENER *fn_1_21D38(M737_LISTENER *obj, s16 del);
M737_LISTENER *fn_1_21D90(M737_LISTENER *obj, s16 del);
M737_GOBJMAN *fn_1_21DFC(M737_GOBJMAN *man);
M737_TREE *fn_1_21E88(M737_TREE *map, s16 del);
M737_GOBJMAN *fn_1_21F0C(M737_GOBJMAN *man, s16 del);
void fn_1_22138(M737_GOBJMAN *man, M737_LISTENER *obj);
void fn_1_22220(M737_LINKNODE *node);
void fn_1_22254(M737_GOBJMAN *man, M737_TREEPAIR *pair);
void fn_1_223C0(void);
void fn_1_22570(s32 id, void (*func)(void));
void fn_1_22678(s32 id, void (*func)(void));
M737_LINKNODE *fn_1_22780(s32 id);
s32 fn_1_2280C(s32 id);
void fn_1_22900(s32 id, M737_VECTOR *out);
M737_TREE *fn_1_22A30(M737_TREE *map, s16 del);
M737_TREE *fn_1_22AAC(M737_TREE *map, s16 del);
M737_TREE *fn_1_22B30(M737_TREE *map, s16 del);
void fn_1_22BAC(M737_TREENODE **result, M737_TREE *map, s32 *key);
M737_TREEPAIR *fn_1_22CB8(M737_TREE *map, s32 *key);
u8 fn_1_22DE0(M737_TREE *map, s32 *key);
void fn_1_22F24(M737_TREENODE **result, M737_TREE *map, s32 *key);
void fn_1_23030(M737_TREE *map, M737_TREENODE *node);
void *fn_1_23490(void *tree);
void *fn_1_23498(void *tree);
void fn_1_2349C(M737_INSRESULT *result, M737_TREE *map, M737_TREEPAIR *pair);
void fn_1_235F0(M737_TREE *map, u8 *comp, u8 *alloc);
void fn_1_23630(M737_TREE *map, M737_TREENODE *node);
void *fn_1_23A90(void *tree);
void *fn_1_23A98(void *tree);
void fn_1_23A9C(M737_INSRESULT *result, M737_TREE *map, M737_TREEPAIR *pair);
void fn_1_23BF0(M737_TREE *map, u8 *comp, u8 *alloc);
M737_TREENODE *fn_1_23C30(M737_TREE *map, M737_TREENODE *parent, u8 left, u8 leftmost, M737_TREEPAIR *pair);
M737_TREENODE *fn_1_23D98(M737_TREE *map, M737_TREENODE *parent, u8 left, u8 leftmost, M737_TREEPAIR *pair);
void fn_1_23F00(M737_TREE *map, M737_TREENODE **it);
void *fn_1_2403C(void *obj, s16 del);
void fn_1_24098(M737_LINKNODE *list, void (*func)(M737_LINKNODE *));
M737_LINKNODE *fn_1_24188(M737_LINKNODE *node, s16 del);
void fn_1_241E0(void *alloc);
void fn_1_241E4(void *alloc);
void fn_1_241E8(void *alloc);
void fn_1_241EC(void *alloc);
void fn_1_241F0(void *alloc, void *ptr);
void fn_1_24218(void *alloc);
void fn_1_2421C(void *alloc, void *ptr);
void fn_1_24244(void *alloc);
M737_HOOKOBJ *fn_1_24248(M737_HOOKOBJ *obj);
M737_HOOKOBJ *fn_1_2429C(M737_HOOKOBJ *obj, s16 del);
void fn_1_24310(HU3D_MODEL *model, Mtx *mtx);
void fn_1_24354(M737_LINKNODE *node);
M737_LINKNODE *fn_1_24360(M737_LINKNODE *node, s16 del);
void fn_1_243C4(M737_LINKNODE *node);
void fn_1_243E8(M737_LINKNODE *node, M737_LINKNODE *head);
void fn_1_24418(M737_LINKNODE *node, M737_LINKNODE *head);
void fn_1_24448(M737_LINKNODE *src, M737_LINKNODE *dst);
void fn_1_244D0(M737_LINKNODE *list, u8 (*comp)(M737_LINKNODE *, M737_LINKNODE *));
M737_LINKNODE *fn_1_24588(u8 (*comp)(M737_LINKNODE *, M737_LINKNODE *), M737_LINKNODE *list);
M737_LINKNODE *fn_1_24C30(M737_LINKNODE **list);
M737_LINKNODE *fn_1_24C84(u8 (*comp)(M737_LINKNODE *, M737_LINKNODE *), M737_LINKNODE *a, M737_LINKNODE *b);
M737_MGCORE *fn_1_24D30(M737_MGCORE *core);
M737_MGCORE *fn_1_24DB4(M737_MGCORE *core, s16 del);
void fn_1_24EBC(M737_MGCORE *core, s32 objMax, s32 prio);
void fn_1_24F40(M737_MGCORE *core);
void fn_1_24FA8(void);
void fn_1_24FBC(OMOBJ *obj);
u8 fn_1_25060(M737_MGCORE *core);
void fn_1_250CC(OMOBJ *obj);
void fn_1_251C8(s32 player);
BOOL fn_1_2523C(s32 player);
void fn_1_252B0(void);
void fn_1_25310(void);
u8 fn_1_25370(void);
void fn_1_253EC(void);
void fn_1_255CC(s32 mes);
void fn_1_2564C(void);
void fn_1_25678(void);
void fn_1_256A4(void);
void fn_1_256C8(void);
void fn_1_256CC(M737_THREAD *thread);
void fn_1_2572C(M737_THREAD *thread);
void *fn_1_2578C(void *obj, s16 del);
void fn_1_257E8(void);
void fn_1_25868(M737_MGCORE *core);
void fn_1_2586C(M737_MODEL *model);
M737_MODEL *fn_1_258E8(M737_MODEL *model, void *data);
M737_MODEL *fn_1_25984(M737_MODEL *model, u32 dataNum);
void fn_1_259C8(M737_MODEL *model, u32 dataNum);
M737_MODEL *fn_1_25A68(M737_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_25B04(s32 type);
M737_MODEL *fn_1_25B70(M737_MODEL *model, s32 charNo, s32 type);
M737_MODEL *fn_1_25C84(M737_MODEL *model, M737_MODEL *src);
M737_MODEL *fn_1_25D34(M737_MODEL *model, M737_MODEL *src);
void fn_1_25DE8(M737_MODEL *model, s16 id);
void fn_1_25E30(M737_MODEL *model, u32 attr);
void fn_1_25E68(M737_MODEL *model, u32 attr);
u32 fn_1_25EA0(M737_MODEL *model);
void fn_1_25ED4(M737_MODEL *model, M737_XFORMOBJ *obj);
void fn_1_25F50(M737_MODEL *model, HuVecF *pos);
void fn_1_25F98(M737_MODEL *model, HuVecF *pos);
void fn_1_25FE0(M737_MODEL *model, HuVecF *rot);
void fn_1_26028(M737_MODEL *model, HuVecF *rot);
void fn_1_26070(M737_MODEL *model, float rotY);
float fn_1_260C0(M737_MODEL *model);
void fn_1_260FC(M737_MODEL *model, HuVecF *scale);
void fn_1_26144(M737_MODEL *model, float scale);
void fn_1_2618C(M737_MODEL *model, float tpLvl);
void fn_1_261C4(M737_MODEL *model, s16 layer);
void fn_1_261FC(M737_MODEL *model, u16 camBit);
u8 fn_1_26234(M737_MODEL *model, u16 camBit);
s16 fn_1_26280(M737_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
void fn_1_262E8(M737_MODEL *model, u8 dynamic);
void fn_1_2632C(M737_MODEL *model, HuVecF *amb);
void fn_1_26370(M737_MODEL *model, void *hookData);
MtxPtr fn_1_26390(M737_MODEL *model);
void fn_1_263B0(M737_MODEL *model, Mtx mtx);
void fn_1_26418(M737_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_2645C(M737_MODEL *model, char *objName);
void fn_1_264A8(M737_MODEL *model, M737_VECTOR *out);
void fn_1_26554(M737_MODEL *model, M737_VECTOR *out, char *exclude);
M737_VECTOR *fn_1_265EC(M737_VECTOR *vec, s16 del);
M737_VECTOR *fn_1_26680(M737_VECTOR *vec, s16 del);
void fn_1_2670C(M737_MODEL *model, M737_VECTOR *out, M737_VECTOR *exclude);
void fn_1_26888(M737_MODEL *model);
void fn_1_268B8(M737_MODEL *model, char *objName);
void fn_1_2691C(M737_MODEL *model, char *objName);
void fn_1_26980(M737_MODEL *model);
void fn_1_269B0(M737_MODEL *model);
void fn_1_269E0(M737_MODEL *model, char *objName);
void fn_1_26A18(M737_MODEL *model);
void fn_1_26A48(M737_MODEL *model, char *objName);
void fn_1_26AAC(M737_MODEL *model, char *objName);
void fn_1_26B0C(M737_MODEL *model, char *objName);
void fn_1_26B6C(M737_MODEL *model, char *objName);
void fn_1_26C00(M737_MODEL *model, char *objName);
void fn_1_26C94(M737_MODEL *model, char *objName, HuVecF *pos);
void fn_1_26CE4(M737_MODEL *model, float time);
void fn_1_26D1C(M737_MODEL *model, float time);
void fn_1_26D54(M737_MODEL *model, float time);
void fn_1_26D8C(M737_MODEL *model, float start, float end);
float fn_1_26E04(M737_MODEL *model);
float fn_1_26E88(M737_MODEL *model);
float fn_1_26EBC(M737_MODEL *model);
float fn_1_26EF0(M737_MODEL *model);
float fn_1_26F24(M737_MODEL *model);
float fn_1_26F58(M737_MODEL *model);
void fn_1_26F8C(M737_MODEL *model, float speed, u8 perSecond);
void fn_1_27094(M737_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_27134(M737_MODEL *model);
u8 fn_1_2719C(M737_MODEL *model);
u8 fn_1_272C4(M737_MODEL *model);
void fn_1_27308(M737_MODEL *model);
void fn_1_27338(M737_MODEL *model);
void fn_1_27368(M737_MODEL *model, char *objName, u32 attr);
void fn_1_273A8(M737_MODEL *model, char *objName, s16 hookId);
void fn_1_273E8(M737_MODEL *model);
void fn_1_27418(M737_MODEL *model, char *objName, s16 id);
void fn_1_2746C(void);
void fn_1_27480(void);
char **fn_1_27494(M737_VECTOR *vec, char **pos);
M737_MOTMODEL *fn_1_27524(M737_MOTMODEL *mm, u32 dataNum);
M737_VECTOR *fn_1_27590(M737_VECTOR *vec, s16 del);
M737_VECTOR *fn_1_275F0(M737_VECTOR *vec, s16 del);
M737_MOTMODEL *fn_1_27648(M737_MOTMODEL *mm, M737_MODEL *src);
M737_MOTMODEL *fn_1_276B4(M737_MOTMODEL *mm, s16 del);
void fn_1_27740(M737_MOTMODEL *mm, u32 dataNum);
void fn_1_277DC(M737_MOTMODEL *mm, u32 *list, s32 num);
void fn_1_278A0(M737_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_27994(M737_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr);
void fn_1_27AA8(M737_MOTMODEL *mm, u32 dataNum);
void fn_1_27B20(M737_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_27BF0(M737_MOTMODEL *mm, u32 dataNum, u16 attr);
u8 fn_1_27C2C(M737_MOTMODEL *mm);
u8 fn_1_27C70(M737_MOTENT *ent, u32 dataNum);
s16 fn_1_27C84(M737_MOTMODEL *mm, u32 dataNum);
void fn_1_27E00(M737_VECTOR *vec, M737_MOTENT *pos, u32 num, M737_MOTENT *value);
void *fn_1_28438(M737_VECTOR *vec, s16 del);
void fn_1_284C4(M737_VECTOR *vec);
void fn_1_28520(M737_MT *mt, u32 seed);
void fn_1_28594(M737_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_28758(M737_MT *mt);
s32 fn_1_288E4(M737_MT *mt);
float fn_1_28A7C(M737_MT *mt);
float fn_1_28C40(M737_MT *mt);
float fn_1_28E04(M737_MT *mt);
double fn_1_28FD8(M737_MT *mt);
float fn_1_29350(M737_MT *mt);
M737_PARTICLE *fn_1_29520(M737_PARTICLE *part, HU3D_PARTICLE_HOOK hook, ANIMDATA *anim, s32 maxCnt);
M737_PARTICLE *fn_1_295BC(M737_PARTICLE *part, s16 del);
HU3D_PARTICLE *fn_1_29634(M737_PARTICLE *part);
HU3D_PARTICLE_DATA *fn_1_2966C(M737_PARTICLE *part);
HU3D_PARTICLE_DATA *fn_1_296BC(M737_PARTICLE *part);
void fn_1_29718(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_2977C(M737_PARTICLE *part, float scale);
void fn_1_297C0(M737_PARTICLE *part, float tpLvl);
void *fn_1_29804(HU3D_PARTICLE *particle);
void fn_1_29820(u32 seed);
s32 fn_1_29850(void);
s32 fn_1_29878(s32 max);
float fn_1_298D4(void);
float fn_1_298FC(float max);
float fn_1_29934(float min, float max);
void fn_1_29984(void);
M737_SCOREBOX *fn_1_2A3F4(M737_SCOREBOX *box, s32 w, s32 h);
M737_SCOREBOX *fn_1_2A4B0(M737_SCOREBOX *box, s32 w, s32 unused, s32 charNo);
M737_SCOREBOX *fn_1_2A564(M737_SCOREBOX *box, s32 w, s32 unused, u8 *charTbl, s32 num);
void fn_1_2A648(M737_SCOREBOX *box);
M737_SCOREBOX *fn_1_2A6E0(M737_SCOREBOX *box, s16 del);
float fn_1_2A744(M737_SCOREBOX *box);
float fn_1_2A74C(M737_SCOREBOX *box);
float fn_1_2A818(M737_SCOREBOX *box);
s32 fn_1_2A870(M737_SCOREBOX *box);
void fn_1_2A8E0(M737_SCOREBOX *box, float x, float y);
void fn_1_2AB34(M737_SCOREBOX *box, s32 x0, s32 x1, s32 y0, s32 y1);
void fn_1_2AB9C(M737_SCOREBOX *box, s32 x);
void fn_1_2ABD8(M737_SCOREBOX *box, s32 x);
void fn_1_2AC18(M737_SCOREBOX *box, s32 y);
void fn_1_2AC58(M737_SCOREBOX *box, s32 y);
void fn_1_2AC98(M737_SCOREBOX *box, s32 charNo);
void fn_1_2ACD8(M737_SCOREBOX *box, float tpLvl);
M737_ICONROW *fn_1_2AD4C(M737_ICONROW *row, s32 num, u32 *dataNums);
M737_VECTOR *fn_1_2AE04(M737_VECTOR *vec, s16 del);
M737_VECTOR *fn_1_2AE64(M737_VECTOR *vec, s16 del);
M737_ICONROW *fn_1_2AEBC(M737_ICONROW *row, s32 num, s32 charNo, u32 *dataNums);
M737_ICONROW *fn_1_2AF7C(M737_ICONROW *row, s32 num, u8 *charTbl, s32 charNum, u32 *dataNums);
void fn_1_2B044(M737_ICONROW *row, s32 num, u32 *dataNums);
M737_ICON *fn_1_2B174(M737_ICON *icon, s16 del);
M737_ICONROW *fn_1_2B1D8(M737_ICONROW *row, s16 del);
s32 fn_1_2B27C(M737_ICONROW *row);
s32 fn_1_2B284(M737_ICONROW *row, s32 n);
s32 fn_1_2B3B0(M737_ICONROW *row);
s32 fn_1_2B4E0(M737_ICONROW *row);
void fn_1_2B610(M737_ICONROW *row, float x, float y);
BOOL fn_1_2B7A0(M737_ICONROW *row);
BOOL fn_1_2B7BC(M737_ICONROW *row);
void fn_1_2B7D0(void);
void fn_1_2B808(void);
void fn_1_2B840(M737_ICONROW *row);
void fn_1_2B92C(M737_VECTOR *vec, M737_ICON *pos, u32 num, M737_ICON *value);
void fn_1_2C26C(M737_VECTOR *vec, u32 num);
void fn_1_2C4B8(M737_VECTOR *vec);
M737_VECTOR *fn_1_2C538(M737_VECTOR *vec, s16 del);
asm void fn_1_2C5FC(void);
void fn_1_2C6A8(void);
s32 fn_1_2C6AC(void);
M737_THREAD *fn_1_2C6D0(M737_THREAD *th, u32 stackSize);
M737_THREAD *fn_1_2C74C(M737_THREAD *th, s16 del);
u8 fn_1_2C7B0(M737_THREAD *th);
s32 fn_1_2C7F8(M737_THREAD *th, s32 value);
s32 fn_1_2C87C(M737_THREAD *th, s32 value);
void *fn_1_2C8DC(void *arg);
M737_SPRMAN *fn_1_2C938(M737_SPRMAN *man);
M737_SPRMAN *fn_1_2C9E4(M737_SPRMAN *man, s16 del);
void fn_1_2CA84(M737_SPRMAN *man);
void fn_1_2CB9C(HUSPRITE *sp);
M737_SPR2D *fn_1_2CD48(M737_SPR2D *spr, u32 dataNum, s32 prio);
M737_SPR2D *fn_1_2CDFC(M737_SPR2D *spr, GXColor *color, float w, float h, s32 prio);
M737_SPR2D *fn_1_2CF10(M737_SPR2D *spr, M737_SPR2D *src);
void fn_1_2D008(M737_SPR2D *spr);
M737_SPR2D *fn_1_2D124(M737_SPR2D *spr, s16 del);
float fn_1_2D258(M737_SPR2D *spr);
float fn_1_2D268(M737_SPR2D *spr);
float fn_1_2D278(M737_SPR2D *spr);
s32 fn_1_2D280(M737_SPR2D *spr);
void fn_1_2D288(M737_SPR2D *spr, u32 dataNum, u8 setSize);
void fn_1_2D398(M737_SPR2D *spr, s32 bmpNo);
void fn_1_2D3A0(M737_SPR2D *spr, float u0, float u1, float v0, float v1);
void fn_1_2D3B4(M737_SPR2D *spr, GXColor *color);
void fn_1_2D3D8(M737_SPR2D *spr, u8 r, u8 g, u8 b, u8 a);
void fn_1_2D3EC(M737_SPR2D *spr, float x, float y);
void fn_1_2D3F8(M737_SPR2D *spr, float w, float h);
void fn_1_2D404(M737_SPR2D *spr, float scale);
void fn_1_2D410(M737_SPR2D *spr, float sx, float sy);
void fn_1_2D41C(M737_SPR2D *spr, float alpha, float sec);
void fn_1_2D4D4(float alpha, float sec);
float fn_1_2D588(void);
void fn_1_2D598(M737_SPR2D *spr);
BOOL fn_1_2D5C4(M737_SPR2D *a, M737_SPR2D *b);
void fn_1_2D5E4(void);
void fn_1_2D714(M737_SPR2D *spr);
void *fn_1_2DAF8(void *obj, s16 del);
void fn_1_2DB54(M737_EASE *ease, float to, s32 num);
void fn_1_2DB98(M737_EASE *ease, float from, float to, s32 num);
float fn_1_2DBCC(M737_EASE *ease);
void fn_1_2DCAC(M737_VECTOR *vec);
M737_SPR2D **fn_1_2DEB0(M737_SPR2D **first, M737_SPR2D **last, M737_SPR2D **out, M737_SPR2D **value);
M737_SPR2D **fn_1_2DEE4(M737_SPR2D **first, M737_SPR2D **last, M737_SPR2D **out);
void fn_1_2DF28(M737_SPR2D **first, M737_SPR2D **last, M737_SPRLESS less);
void fn_1_2E308(M737_SPR2D **a, M737_SPR2D **b, M737_SPR2D **c, M737_SPRLESS less);
void fn_1_2E428(M737_SPR2D **first, M737_SPR2D **last, M737_SPRLESS less);
void fn_1_2E4E4(void);
M737_VECTOR *fn_1_2E5DC(M737_VECTOR *vec, s16 del);
M737_VECTOR *fn_1_2E670(M737_VECTOR *vec, s16 del);
M737_SPR2D **fn_1_2E6FC(M737_VECTOR *vec, M737_SPR2D **first, M737_SPR2D **last);
M737_OSTHREAD *fn_1_2E7A4(M737_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M737_OSTHREAD *fn_1_2E82C(M737_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_2E8A8(M737_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M737_OSTHREAD *fn_1_2E96C(M737_OSTHREAD *th, s16 del);
u32 fn_1_2EA84(M737_OSTHREAD *th);
BOOL fn_1_2EB24(u32 *stack, s32 mode);
void fn_1_2EB98(u32 *stack, u32 words);
M737_TIMER *fn_1_2EBE4(M737_TIMER *timer, s32 type);
M737_TIMER *fn_1_2EC7C(M737_TIMER *timer, s16 del);
void fn_1_2ECD0(M737_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime);
s32 fn_1_2ED18(M737_TIMER *timer);
void fn_1_2ED48(M737_TIMER *timer, float x, float y);
void fn_1_2ED88(M737_TIMER *timer, s32 x, s32 y);
void fn_1_2EE38(M737_TIMER *timer, float *x, float *y);
void fn_1_2EE78(M737_TIMER *timer, s32 offType);
void fn_1_2EEFC(M737_TIMER *timer);
void fn_1_2EF2C(M737_TIMER *timer);
void fn_1_2EF58(M737_TIMER *timer);
void fn_1_2EF88(M737_TIMER *timer);
u8 fn_1_2EFC4(M737_TIMER *timer);
void fn_1_2F004(M737_TIMER *timer, s32 recordTime);
void fn_1_2F050(M737_TIMER *timer, u8 r, u8 g, u8 b);
#endif
