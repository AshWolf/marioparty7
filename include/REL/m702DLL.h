#ifndef M702DLL_H
#define M702DLL_H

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

/* 3D sound: screen layout per camera (lbl_1_data_408) and distance volume (lbl_1_data_4C8). */
typedef struct M702_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M702_PANINFO;

typedef struct M702_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M702_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M702_FILE_s {
    u8 data[0x50];
} M702_FILE;
extern M702_FILE __files[];
#define M702_STDERR (&__files[2])
int fprintf(M702_FILE *file, const char *fmt, ...);
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, s32 wrapS, s32 wrapT, s32 filter);

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M702_TREENODE_s {
    struct M702_TREENODE_s *left; /* 0x00 */
    struct M702_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M702_TREENODE;

typedef struct M702_TREE_s {
    u32 size; /* 0x00 */
    M702_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M702_TREENODE *leftmost; /* 0x0C */
} M702_TREE;

typedef struct M702_TREEPAIR_s {
    u32 key;
    void *value;
} M702_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M702_MEMBLOCK_s {
    struct M702_MEMBLOCK_s *next; /* 0x00 */
    struct M702_MEMBLOCK_s *prev; /* 0x04 */
    struct M702_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x10];
} M702_MEMBLOCK;

typedef struct M702_MEMMAN_s {
    M702_MEMBLOCK *freeList; /* 0x00 */
    M702_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M702_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M702_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M702_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M702_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M702_VECTOR;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M702_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M702_FITVIEW;

typedef struct M702_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M702_FITTARGET;

typedef struct M702_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M702_VECTOR pts; /* 0x34: HuVecF */
    M702_VECTOR rad; /* 0x40: float */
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
} M702_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M702_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M702_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M702_SET_s {
    u32 size; /* 0x00 */
    M702_TREENODE *root; /* 0x04: the header node's left */
    M702_TREENODE *leftmost; /* 0x08 */
} M702_SET;

typedef struct M702_CHNODE_s {
    struct M702_CHNODE_s *left; /* 0x00 */
    struct M702_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    s32 ch; /* 0x0C */
    M702_SET set; /* 0x10 */
} M702_CHNODE;

typedef struct M702_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M702_EVMSG;

typedef struct M702_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M702_EVENT;

typedef struct M702_EVQUEUE_s {
    M702_VECTOR events; /* 0x00: M702_EVENT */
    u8 comp; /* 0x0C */
} M702_EVQUEUE;

typedef struct M702_BROADCASTER_s {
    M702_TREE channels; /* 0x00 */
    M702_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M702_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M702_EVRECV_s {
    void **vtbl;
} M702_EVRECV;

typedef struct M702_EVFUNC_s {
    u8 (*func)(M702_EVRECV *recv, M702_EVMSG *msg);
    M702_EVMSG *msg;
} M702_EVFUNC;

typedef struct M702_INSRESULT_s {
    void *node;
    u8 inserted;
} M702_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M702_CHPAIR_s {
    s32 ch;
    M702_SET set;
} M702_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M702_DEBUGCAM_s {
    M702_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M702_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M702_LINKNODE_s {
    struct M702_LINKNODE_s *prev; /* 0x00 */
    struct M702_LINKNODE_s *next; /* 0x04 */
} M702_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M702_LISTENER_s {
    M702_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M702_LISTENER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M702_GOBJMAN_s {
    M702_TREE lists; /* 0x00: map<s32, M702_LINKNODE *> */
    M702_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M702_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M702_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (lbl_1_bss_68). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M702_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M702_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M702_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M702_MT;

/* sphere.cpp (math.c): a sphere. */
typedef struct M702_SPHERE_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M702_SPHERE;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M702_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} OSSemaphore;
void OSInitSemaphore(OSSemaphore *sem, s32 count);
s32 OSWaitSemaphore(OSSemaphore *sem);
s32 OSSignalSemaphore(OSSemaphore *sem);

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M702_OSTHREAD_s {
    OSThread thread; /* 0x000 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M702_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M702_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M702_OSTHREAD os; /* 0x008 */
    OSSemaphore sem; /* 0x328 */
    s32 value; /* 0x334 */
} M702_THREAD;

/* timer.cpp: a minigame timer. */
typedef struct M702_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M702_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M702_MODEL_s {
    s16 id; /* 0x00 */
} M702_MODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M702_HOOKOBJ_s {
    M702_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M702_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's fn_1_1CF64 applies it to a model). */
typedef struct M702_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M702_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M702_CAMMOTION_s {
    M702_MODEL model; /* 0x00 */
    M702_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M702_CAMMOTION;

typedef struct M702_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M702_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M702_CHARMODEL_s {
    M702_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M702_VECTOR motions; /* 0x08: M702_CHARMOT */
} M702_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M702_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M702_CHARMODEL chr; /* 0x04 */
} M702_PLAYER;

typedef struct M702_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M702_CHARMOTFUNC;

/* __register_global_object chain entry. */
typedef struct M702_DTORLINK_s {
    struct M702_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M702_DTORLINK;


/* ---- The game (game.c) ---- */

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M702_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M702_PTMF;

/* Linear blend from one value to another over max + 1 steps. */
typedef struct M702_LERP_s {
    s32 max; /* 0x00 */
    s32 cur; /* 0x04 */
    float value; /* 0x08 */
    float from; /* 0x0C */
    float to; /* 0x10 */
} M702_LERP;

/* The game camera: moves from start to end over the lerp. */
typedef struct M702_GAMECAM_s {
    M702_LISTENER base; /* 0x00 */
    M702_CAMERA cam; /* 0x10 */
    M702_LERP lerp; /* 0x34 */
    M702_CAMQUAT start; /* 0x48 */
    M702_CAMQUAT end; /* 0x64 */
    M702_DEBUGCAM dbg; /* 0x80 */
} M702_GAMECAM;

/* A game player: the player and model, a listener, and its state (a member function). */
typedef struct M702_GPLAYER_s {
    M702_PLAYER player; /* 0x00 */
    M702_LISTENER base; /* 0x18 */
    void **vtbl; /* 0x28 */
    M702_PTMF state; /* 0x2C */
    M702_PTMF next; /* 0x38 */
    char *hook; /* 0x44 */
    u8 out : 1; /* 0x48 bit 7 */
    u8 active : 1; /* 0x48 bit 6 */
    u8 flag5 : 1;
    u8 flag4 : 1;
    u8 flag3 : 1;
    u8 flag2 : 1;
    u8 flag1 : 1;
    u8 flag0 : 1;
    u8 pad49[3];
    M702_SPHERE sphere; /* 0x4C */
    HuVecF vel; /* 0x5C */
    HuVecF rot; /* 0x68 */
    M702_SPHERE attack; /* 0x74: radius 0 when not attacking */
    s32 count; /* 0x84 */
    M702_LERP lerp; /* 0x88 */
    float speed; /* 0x9C */
    float turn; /* 0xA0 */
    struct M702_CTRL_s *ctrl; /* 0xA4 */
} M702_GPLAYER;

/* A player's controller: the pad, or the computer (state is a member function). */
typedef struct M702_CTRL_s {
    void **vtbl; /* 0x00 */
    M702_GPLAYER *player; /* 0x04 */
    s32 comDif; /* 0x08 */
    M702_PTMF state; /* 0x0C */
    s32 target; /* 0x18 */
    s32 timer; /* 0x1C */
} M702_CTRL;

/* effect.cpp: sparks in a std::list<particle>. */
typedef struct M702_PARTICLE_s {
    HuVecF pos; /* 0x00 */
    HuVecF vel; /* 0x0C */
    float scale; /* 0x18 */
} M702_PARTICLE;

typedef struct M702_DLNODE_s {
    struct M702_DLNODE_s *prev; /* 0x00 */
    struct M702_DLNODE_s *next; /* 0x04 */
} M702_DLNODE;

typedef struct M702_PNODE_s {
    M702_DLNODE link; /* 0x00 */
    M702_PARTICLE p; /* 0x08 */
} M702_PNODE;

typedef struct M702_DLIST_s {
    u32 size; /* 0x00 */
    M702_DLNODE head; /* 0x04 */
} M702_DLIST;

typedef struct M702_EFFECT_s {
    M702_LISTENER base; /* 0x00 */
    M702_HOOKOBJ hook; /* 0x10 */
    M702_DLIST list; /* 0x18 */
} M702_EFFECT;

/* game.cpp: the factory that builds the camera, players, stage and effect. */
typedef struct M702_FACTORY_s {
    u32 pad; /* 0x00 */
} M702_FACTORY;

/* game.cpp: the game world, with its object manager, timer and factory. */
typedef struct M702_WORLD_s {
    M702_GOBJMAN man; /* 0x00 */
    M702_TIMER timer; /* 0x30 */
    M702_FACTORY factory; /* 0x34 */
} M702_WORLD;

/* game.cpp: the minigame, a core with a thread that runs its script. */
typedef struct M702_GAME_s {
    M702_MGCORE core; /* 0x000 */
    M702_THREAD thread; /* 0x030 */
    M702_WORLD *world; /* 0x368 */
    u32 pad36C; /* 0x36C */
} M702_GAME;

/* stage.cpp: the three stage models. */
typedef struct M702_STAGE_s {
    M702_LISTENER base; /* 0x00 */
    M702_MODEL *model[3]; /* 0x10: auto_ptr<CModel>[3] */
    u8 pad1C[0xC]; /* 0x1C */
} M702_STAGE;

/* bubble.cpp: one bubble, a sphere that wobbles. */
typedef struct M702_BUBBLE_s {
    M702_SPHERE sphere; /* 0x00 */
    HuVecF prev; /* 0x10 */
    HuVecF vel; /* 0x1C */
    float phase; /* 0x28 */
} M702_BUBBLE;

/* A texture with its own buffer (a vector<u8>). */
typedef struct M702_TEXBUF_s {
    M702_VECTOR buf; /* 0x00 */
    GXTexObj tex; /* 0x0C */
} M702_TEXBUF;

/* bubble.cpp: the bubble field and the blob that rises through it. */
typedef struct M702_BUBBLES_s {
    M702_LISTENER base; /* 0x00 */
    M702_HOOKOBJ hook; /* 0x10 */
    s32 state; /* 0x18 */
    M702_LERP lerp; /* 0x1C */
    s32 wait; /* 0x30 */
    s32 se; /* 0x34 */
    M702_SPHERE blob; /* 0x38 */
    M702_VECTOR bubbles; /* 0x48: vector<M702_BUBBLE *> */
    M702_TEXBUF color; /* 0x54 */
    M702_TEXBUF alpha; /* 0x80 */
} M702_BUBBLES;

/* water.cpp: the screen seen through the bubbles, warped by them. */
typedef struct M702_WATER_s {
    M702_LISTENER base; /* 0x00 */
    M702_HOOKOBJ hook; /* 0x10 */
    M702_TEXBUF screen; /* 0x18 */
    ANIMDATA *anim; /* 0x44 */
    float scroll; /* 0x48 */
} M702_WATER;

typedef BOOL (*M702_LESS)(M702_BUBBLE *a, M702_BUBBLE *b);
typedef void (*M702_PAIRFUNC)(void *a, void *b);

typedef struct M702_OWNER_s {
    u32 pad; /* 0x00 */
    void *ptr; /* 0x04 */
} M702_OWNER;

HU3D_CAMERA *fn_1_AF0C(u16 mask);
M702_PANINFO *fn_1_AF70(u16 mask);
float fn_1_AFD4(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M702_PANINFO *info);
s32 fn_1_B128(float dist);
s16 fn_1_B21C(HuVecF *screen, M702_PANINFO *info);
s32 fn_1_B30C(s32 seNo);
void fn_1_B334(s32 seNo);
void fn_1_B35C(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_B388(void);
void fn_1_B38C(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_B3EC(s32 layout);
s32 fn_1_B814(u16 camMask, HuVecF *pos);
s16 fn_1_B998(u16 mask, HuVecF *pos);
void fn_1_BC30(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_C010(u16 mask, s32 seId, HuVecF *pos);
void fn_1_C2D0(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_C598(u16 mask, s32 seId, HuVecF *pos);
void fn_1_C990(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_CD90(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_D060(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_D320(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_D4C0(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_D658(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_DAA4(s32 seNo, s16 pitch);
M702_TREE *fn_1_DADC(void);
M702_TREE *fn_1_DB5C(M702_TREE *tree, s16 del);
void fn_1_DBE0(void);
ANIMDATA *fn_1_DC7C(u32 dataNum);
M702_TREE *fn_1_DD3C(void);
void fn_1_DDBC(void);
void fn_1_DE58(u32 *dataNum, s32 num);
ANIMDATA *fn_1_DF48(u32 dataNum);
void fn_1_E024(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M702_TREE *fn_1_E16C(M702_TREE *tree, s16 del);
M702_TREEPAIR *fn_1_E1E8(M702_TREE *tree, u32 *key);
void fn_1_E310(M702_TREENODE **result, M702_TREE *tree, u32 *key);
void fn_1_E41C(M702_TREE *tree, M702_TREENODE *node);
void *fn_1_E87C(M702_TREE *tree);
void *fn_1_E884(M702_TREE *tree);
M702_TREE *fn_1_E888(M702_TREE *tree, u8 *comp, u8 *alloc);
M702_TREENODE *fn_1_E8C8(M702_TREE *tree, M702_TREENODE *parent, u8 left, u8 leftmost, M702_TREEPAIR *pair);
void fn_1_EA30(M702_TREENODE *x, M702_TREENODE *root);
void fn_1_EE70(M702_TREENODE *x, M702_TREENODE **root);
void fn_1_EF38(M702_TREENODE *x, M702_TREENODE **root);
M702_TREE *fn_1_F000(M702_TREE *tree, s16 del);
void fn_1_F05C(void *alloc);
void fn_1_F060(M702_TREE *tree);
void fn_1_F064(void *alloc, M702_TREENODE *node, s32 num);
void fn_1_F08C(void *alloc, void *pair);
void *fn_1_F090(s32 size);
void fn_1_F114(void);
void fn_1_F1E0(void *obj, void (*dtor)(void *, s32), M702_DTORLINK *link);
void fn_1_F208(void);
asm s32 fn_1_F268(register void *ptmf);
asm s32 fn_1_F298(register void *a, register void *b);
asm void fn_1_F2D4(void);
asm void fn_1_F308(void);
asm void fn_1_F33C(void);
asm void fn_1_F364(void);
asm void *fn_1_F38C(register s32 offset, register void *src, register void *dst);
void *fn_1_F3B0(u32 size);
void *fn_1_F430(u32 size);
void fn_1_F4B0(void *ptr);
void fn_1_F514(void *ptr);
void *fn_1_F578(M702_MEMMAN *man, M702_MEMBLOCK *block, s32 size);
M702_MEMMAN *fn_1_F60C(void *buf, s32 size);
void fn_1_F65C(M702_MEMMAN *man, void *ptr);
void fn_1_F740(M702_MEMMAN *man, M702_MEMBLOCK *block);
void fn_1_F784(M702_MEMMAN *man, void *start, s32 size);
void *fn_1_F7FC(M702_MEMMAN *man, u32 size);
M702_MEMBLOCK *fn_1_F864(M702_MEMMAN *man, u32 size);
void fn_1_F8BC(M702_CAMERA *cam, float pitch, float yaw);
void fn_1_F980(M702_CAMERA *cam, float pitch);
void fn_1_FBD8(M702_CAMERA *cam, float roll);
void fn_1_FC44(M702_CAMERA *cam);
void fn_1_FCA0(M702_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_FD48(M702_CAMERA *cam, Mtx out);
void fn_1_FD9C(M702_CAMERA *cam, HuVecF *ofs);
void fn_1_FE04(M702_CAMERA *cam, HuVecF *ofs);
void fn_1_FE58(M702_CAMERA *cam);
void fn_1_FEEC(M702_CAMERA *cam, HuVecF *pos);
void fn_1_FF58(M702_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_10010(M702_CAMERA *cam, u16 bit);
void fn_1_10050(M702_CAMERA *cam, u16 bit);
void fn_1_10090(M702_CAMERA *cam);
float fn_1_100C8(M702_CAMERA *cam, M702_FITVIEW *view, M702_VECTOR *targets);
M702_CAMFIT *fn_1_10194(M702_CAMFIT *fit, s16 del);
M702_VECTOR *fn_1_10260(M702_VECTOR *vec, s16 del);
M702_VECTOR *fn_1_102F4(M702_VECTOR *vec, s16 del);
float fn_1_10380(M702_CAMERA *cam, M702_FITVIEW *view, M702_FITTARGET *target);
M702_VECTOR *fn_1_104BC(M702_VECTOR *vec, s16 del);
M702_VECTOR *fn_1_10550(M702_VECTOR *vec, s16 del);
void fn_1_105DC(M702_CAMFIT *fit, M702_CAMERA *cam, M702_FITVIEW *view, M702_VECTOR *targets);
s32 fn_1_1066C(M702_CAMFIT *fit, M702_CAMERA *cam, M702_VECTOR *targets);
void fn_1_10834(M702_CAMFIT *fit, M702_FITVIEW *view);
void fn_1_109D4(M702_CAMFIT *fit);
void fn_1_10CAC(M702_CAMFIT *fit);
void fn_1_10D80(M702_CAMFIT *fit, M702_FITVIEW *view);
void fn_1_11090(M702_CAMFIT *fit, M702_CAMERA *cam);
void fn_1_11158(M702_FITVIEW *view);
void fn_1_111EC(M702_FITVIEW *view, u16 bit);
void fn_1_11264(M702_FITVIEW *view, u16 bit);
M702_VECTOR *fn_1_112BC(M702_VECTOR *vec, s16 del);
M702_VECTOR *fn_1_1131C(M702_VECTOR *vec, s16 del);
void fn_1_11374(M702_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void fn_1_11968(M702_VECTOR *vec, u32 num);
void fn_1_11B8C(M702_VECTOR *vec);
void *fn_1_11BE8(M702_VECTOR *vec, s16 del);
void fn_1_11C8C(M702_CAMERA *cam, M702_CAMQUAT *src);
void fn_1_11D2C(M702_CAMERA *cam, M702_CAMQUAT *dst);
void fn_1_11D90(M702_CAMERA *cam, M702_CAMQUAT *a, M702_CAMQUAT *b, float t);
void fn_1_11EA0(M702_CAMERA *cam, M702_CAMERA *a, M702_CAMERA *b, float t);
M702_CAMMOTION *fn_1_12010(M702_CAMMOTION *cam, u32 dataNum, u16 camBit);
M702_CAMMOTION *fn_1_120A8(M702_CAMMOTION *cam, s16 del);
void fn_1_12138(M702_CAMMOTION *cam, u16 camBit);
void fn_1_121C4(M702_CAMMOTION *cam, u16 camBit);
void fn_1_12220(M702_CAMMOTION *cam);
u8 fn_1_12274(M702_CAMMOTION *cam);
float fn_1_122A8(M702_CAMMOTION *cam);
void fn_1_12320(M702_CAMMOTION *cam);
void fn_1_12380(M702_LISTENER *listener);
M702_CAMMOTION *fn_1_12388(M702_LISTENER *listener, s16 del);
M702_MODEL *fn_1_12390(M702_MODEL *model, s16 del);
M702_CHARMODEL *fn_1_123E8(M702_CHARMODEL *chr, s32 charNo, s32 type);
M702_VECTOR *fn_1_12474(M702_VECTOR *vec, s16 del);
M702_VECTOR *fn_1_124D4(M702_VECTOR *vec, s16 del);
M702_MODEL *fn_1_1252C(M702_MODEL *model, s16 del);
M702_CHARMODEL *fn_1_1258C(M702_CHARMODEL *chr);
M702_CHARMODEL *fn_1_125E4(M702_CHARMODEL *chr, s16 del);
void fn_1_126F8(M702_CHARMODEL *chr, s16 id, s32 charNo);
void fn_1_1273C(M702_CHARMODEL *chr, u32 dataNum);
void fn_1_127CC(M702_CHARMODEL *chr, u32 *dataNum, s32 num);
void fn_1_12884(M702_CHARMODEL *chr, u32 dataNum, u32 attr);
void fn_1_12954(M702_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr);
void fn_1_12A44(M702_CHARMODEL *chr, u32 dataNum, u16 attr);
void fn_1_12A80(M702_CHARMODEL *chr, float time);
float fn_1_12ABC(M702_CHARMODEL *chr);
float fn_1_12B28(M702_CHARMODEL *chr);
u8 fn_1_12B5C(M702_CHARMODEL *chr);
u32 fn_1_12BA0(M702_CHARMODEL *chr);
void fn_1_12BDC(M702_CHARMODEL *chr, u32 dataNum);
void fn_1_12C30(M702_CHARMODEL *chr);
void fn_1_12C78(M702_CHARMODEL *chr);
u8 fn_1_12CC0(M702_CHARMOT *entry, u32 dataNum);
s16 fn_1_12CD4(M702_CHARMODEL *chr, u32 dataNum);
void fn_1_12E68(M702_CHARMOT *begin, M702_CHARMOT *end, M702_CHARMOTFUNC *func);
void fn_1_12EE0(M702_VECTOR *vec, M702_CHARMOT *pos, s32 num, M702_CHARMOT *value);
void *fn_1_13518(M702_VECTOR *vec, s16 del);
void fn_1_135A4(M702_VECTOR *vec);
void fn_1_13600(void);
void fn_1_13604(void);
M702_DEBUGCAM *fn_1_13608(M702_DEBUGCAM *dbg);
void fn_1_1366C(M702_DEBUGCAM *dbg, s32 a, s32 b);
M702_CAMERA *fn_1_13670(M702_CAMERA *dst, M702_CAMERA *src);
M702_BROADCASTER *fn_1_136D0(M702_BROADCASTER *bc);
M702_EVQUEUE *fn_1_13788(M702_EVQUEUE *queue, s16 del);
M702_EVQUEUE *fn_1_137F0(M702_EVQUEUE *queue, s16 del);
M702_VECTOR *fn_1_13850(M702_VECTOR *vec, s16 del);
M702_TREE *fn_1_138A8(M702_TREE *map, s16 del);
M702_BROADCASTER *fn_1_1392C(M702_BROADCASTER *bc, s16 del);
void fn_1_139F8(M702_TREE *map, s32 ch, void *value);
M702_CHPAIR *fn_1_13BA4(M702_CHPAIR *pair, s16 del);
M702_CHPAIR *fn_1_13C38(M702_CHPAIR *pair, s16 del);
void fn_1_13CCC(M702_TREE *map, void *value);
void *fn_1_13D5C(void *owner);
void *fn_1_13E30(void *owner, s16 del);
void fn_1_13F34(void);
void fn_1_14004(M702_BROADCASTER *bc, M702_EVMSG *msg);
u8 fn_1_141CC(M702_EVRECV *recv, M702_EVMSG *msg);
void fn_1_1420C(M702_EVMSG *msg, float delay);
M702_EVRECV *fn_1_14488(M702_EVRECV *recv);
M702_EVRECV *fn_1_144A4(M702_EVRECV *recv, s16 del);
void fn_1_14590(M702_EVRECV *recv, s32 ch);
void fn_1_145E4(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_148A8(s32 ch, s32 p1, float delay);
M702_TREE *fn_1_14B60(M702_TREE *map, s16 del);
M702_SET *fn_1_14BDC(M702_SET *set, s16 del);
u8 fn_1_14C58(M702_SET *set, void **value);
void fn_1_14CF4(M702_CHNODE **result, M702_TREE *map, s32 *ch);
void fn_1_14E00(M702_TREENODE **it);
void fn_1_14EB8(M702_TREE *map, M702_CHNODE *node);
void *fn_1_15680(void *tree);
void *fn_1_15688(void *tree);
void *fn_1_1568C(void *tree);
void *fn_1_15694(void *tree);
void fn_1_15698(M702_INSRESULT *result, M702_TREE *map, void *pair);
void *fn_1_157EC(M702_TREE *map, u8 *comp, u8 *alloc);
void fn_1_1582C(M702_SET *set, M702_TREENODE *node);
void fn_1_15C8C(M702_INSRESULT *result, M702_SET *set, void **value);
M702_SET *fn_1_15DC8(M702_SET *dst, M702_SET *src);
void *fn_1_15ECC(M702_SET *set, u8 *comp, u8 *alloc);
void fn_1_15F0C(M702_TREENODE **result, M702_SET *set, void **value);
M702_CHNODE *fn_1_15FF4(M702_TREE *map, M702_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M702_TREENODE *fn_1_16134(M702_SET *set, M702_TREENODE *parent, u8 left, u8 leftmost, void **value);
M702_TREENODE *fn_1_16280(M702_SET *set, M702_TREENODE *src);
void fn_1_16970(u32 *parentColor, u8 red);
void fn_1_1699C(M702_TREENODE *node, u8 red);
u8 fn_1_169C8(M702_TREENODE *node);
void fn_1_169F8(u32 *parentColor, M702_TREENODE *parent);
void fn_1_16A0C(M702_SET *set, M702_TREENODE **it);
void fn_1_16B48(M702_TREENODE *z, M702_TREENODE *root);
void *fn_1_17928(void *pair, s32 ch, M702_SET *set);
M702_SET *fn_1_17980(M702_SET *set, s16 del);
void *fn_1_17A04(void *owner, s16 del);
M702_EVRECV *fn_1_17A60(M702_EVRECV *recv, s16 del);
float fn_1_17AB8(float frames);
void fn_1_17AD0(void *alloc);
void fn_1_17AD4(void *alloc);
void fn_1_17AD8(void *alloc);
void fn_1_17ADC(void *alloc);
void fn_1_17AE0(void *alloc);
void fn_1_17AE4(void *alloc, void *ptr);
void fn_1_17B0C(void *alloc);
void fn_1_17B10(void *alloc, void *ptr);
void fn_1_17B38(void *alloc, void *pair);
void fn_1_17B64(void *alloc, M702_CHPAIR *dst, M702_CHPAIR *src);
void *fn_1_17BB8(M702_CHPAIR *dst, M702_CHPAIR *src);
M702_SET *fn_1_17C04(M702_SET *dst, M702_SET *src);
void fn_1_17C40(void *alloc, u32 *ptr, u32 *value);
void *fn_1_17C74(void *alloc, u32 num);
void *fn_1_17CD8(M702_VECTOR *vec, s16 del);
void fn_1_17D64(M702_VECTOR *vec);
void fn_1_17DC0(M702_VECTOR *vec, M702_EVENT *first, M702_EVENT *last, u8 *alloc);
void fn_1_17F40(M702_VECTOR *vec, M702_EVENT *pos, s32 num, M702_EVENT *value);
void fn_1_18644(M702_EVQUEUE *queue);
void fn_1_186C8(M702_EVQUEUE *queue, M702_EVENT *event);
M702_EVQUEUE *fn_1_1875C(M702_EVQUEUE *queue, u8 *comp, M702_VECTOR *src);
void fn_1_18840(M702_EVENT *first, M702_EVENT *last, u8 *comp);
void fn_1_18968(M702_EVENT *first, M702_EVENT *last, u8 *comp);
void fn_1_18A8C(M702_EVENT *first, M702_EVENT *last, u8 *comp);
void fn_1_18C14(M702_EVENT *first, s32 len, s32 hole, M702_EVENT *value, u8 *comp);
void *fn_1_18D00(void *a, void *b);
void fn_1_18D08(char *msg);
M702_LISTENER *fn_1_18D44(M702_LISTENER *obj, s32 eventId);
M702_LISTENER *fn_1_18DC8(M702_LISTENER *obj, s16 del);
M702_LISTENER *fn_1_18E20(M702_LISTENER *obj, s16 del);
M702_GOBJMAN *fn_1_18E8C(M702_GOBJMAN *man);
M702_TREE *fn_1_18F18(M702_TREE *map, s16 del);
M702_GOBJMAN *fn_1_18F9C(M702_GOBJMAN *man, s16 del);
void fn_1_191C8(M702_GOBJMAN *man, M702_LISTENER *obj);
void fn_1_192B0(M702_LINKNODE *node);
void fn_1_192E4(M702_GOBJMAN *man, M702_TREEPAIR *pair);
void fn_1_19450(void);
void fn_1_19600(s32 id, void (*func)(void));
void fn_1_19708(s32 id, void (*func)(void));
M702_LINKNODE *fn_1_19810(s32 id);
s32 fn_1_1989C(s32 id);
void fn_1_19990(s32 id, M702_VECTOR *out);
M702_TREE *fn_1_19AC0(M702_TREE *map, s16 del);
M702_TREE *fn_1_19B3C(M702_TREE *map, s16 del);
M702_TREE *fn_1_19BC0(M702_TREE *map, s16 del);
void fn_1_19C3C(M702_TREENODE **result, M702_TREE *map, s32 *key);
M702_TREEPAIR *fn_1_19D48(M702_TREE *map, s32 *key);
u8 fn_1_19E70(M702_TREE *map, s32 *key);
void fn_1_19FB4(M702_TREENODE **result, M702_TREE *map, s32 *key);
void fn_1_1A0C0(M702_TREE *map, M702_TREENODE *node);
void *fn_1_1A520(void *tree);
void *fn_1_1A528(void *tree);
void fn_1_1A52C(M702_INSRESULT *result, M702_TREE *map, M702_TREEPAIR *pair);
void fn_1_1A680(M702_TREE *map, u8 *comp, u8 *alloc);
void fn_1_1A6C0(M702_TREE *map, M702_TREENODE *node);
void *fn_1_1AB20(void *tree);
void *fn_1_1AB28(void *tree);
void fn_1_1AB2C(M702_INSRESULT *result, M702_TREE *map, M702_TREEPAIR *pair);
void fn_1_1AC80(M702_TREE *map, u8 *comp, u8 *alloc);
M702_TREENODE *fn_1_1ACC0(M702_TREE *map, M702_TREENODE *parent, u8 left, u8 leftmost, M702_TREEPAIR *pair);
M702_TREENODE *fn_1_1AE28(M702_TREE *map, M702_TREENODE *parent, u8 left, u8 leftmost, M702_TREEPAIR *pair);
void fn_1_1AF90(M702_TREE *map, M702_TREENODE **it);
void *fn_1_1B0CC(void *obj, s16 del);
void fn_1_1B128(M702_LINKNODE *list, void (*func)(M702_LINKNODE *));
M702_LINKNODE *fn_1_1B218(M702_LINKNODE *node, s16 del);
void fn_1_1B270(void *alloc);
void fn_1_1B274(void *alloc);
void fn_1_1B278(void *alloc);
void fn_1_1B27C(void *alloc);
void fn_1_1B280(void *alloc, void *ptr);
void fn_1_1B2A8(void *alloc);
void fn_1_1B2AC(void *alloc, void *ptr);
void fn_1_1B2D4(void *alloc);
M702_HOOKOBJ *fn_1_1B2D8(M702_HOOKOBJ *obj);
M702_HOOKOBJ *fn_1_1B32C(M702_HOOKOBJ *obj, s16 del);
void fn_1_1B3A0(HU3D_MODEL *model, Mtx *mtx);
void fn_1_1B3E4(M702_LINKNODE *node);
M702_LINKNODE *fn_1_1B3F0(M702_LINKNODE *node, s16 del);
void fn_1_1B454(M702_LINKNODE *node);
void fn_1_1B478(M702_LINKNODE *node, M702_LINKNODE *head);
void fn_1_1B4A8(M702_LINKNODE *node, M702_LINKNODE *head);
void fn_1_1B4D8(M702_LINKNODE *src, M702_LINKNODE *dst);
void fn_1_1B560(M702_LINKNODE *list, u8 (*comp)(M702_LINKNODE *, M702_LINKNODE *));
M702_LINKNODE *fn_1_1B618(u8 (*comp)(M702_LINKNODE *, M702_LINKNODE *), M702_LINKNODE *list);
M702_LINKNODE *fn_1_1BCC0(M702_LINKNODE **list);
M702_LINKNODE *fn_1_1BD14(u8 (*comp)(M702_LINKNODE *, M702_LINKNODE *), M702_LINKNODE *a, M702_LINKNODE *b);
M702_MGCORE *fn_1_1BDC0(M702_MGCORE *core);
M702_MGCORE *fn_1_1BE44(M702_MGCORE *core, s16 del);
void fn_1_1BF4C(M702_MGCORE *core, s32 objMax, s32 prio);
void fn_1_1BFD0(M702_MGCORE *core);
void fn_1_1C038(void);
void fn_1_1C04C(OMOBJ *obj);
u8 fn_1_1C0F0(M702_MGCORE *core);
void fn_1_1C15C(OMOBJ *obj);
void fn_1_1C258(s32 player);
BOOL fn_1_1C2CC(s32 player);
void fn_1_1C340(void);
void fn_1_1C3A0(void);
BOOL fn_1_1C400(void);
void fn_1_1C47C(void);
void fn_1_1C65C(s32 mes);
void fn_1_1C6DC(void);
void fn_1_1C708(void);
void fn_1_1C734(void);
void fn_1_1C758(void);
void fn_1_1C75C(M702_THREAD *thread);
void fn_1_1C7BC(M702_THREAD *thread);
void *fn_1_1C81C(void *obj, s16 del);
void fn_1_1C878(void);
void fn_1_1C8F8(M702_MGCORE *core);
void fn_1_1C8FC(M702_MODEL *model);
M702_MODEL *fn_1_1C978(M702_MODEL *model, void *data);
M702_MODEL *fn_1_1CA14(M702_MODEL *model, u32 dataNum);
void fn_1_1CA58(M702_MODEL *model, u32 dataNum);
M702_MODEL *fn_1_1CAF8(M702_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_1CB94(s32 type);
M702_MODEL *fn_1_1CC00(M702_MODEL *model, s32 charNo, s32 type);
M702_MODEL *fn_1_1CD14(M702_MODEL *model, M702_MODEL *src);
M702_MODEL *fn_1_1CDC4(M702_MODEL *model, M702_MODEL *src);
void fn_1_1CE78(M702_MODEL *model, s16 id);
void fn_1_1CEC0(M702_MODEL *model, u32 attr);
void fn_1_1CEF8(M702_MODEL *model, u32 attr);
u32 fn_1_1CF30(M702_MODEL *model);
void fn_1_1CF64(M702_MODEL *model, M702_XFORMOBJ *obj);
void fn_1_1CFE0(M702_MODEL *model, HuVecF *pos);
void fn_1_1D028(M702_MODEL *model, HuVecF *pos);
void fn_1_1D070(M702_MODEL *model, HuVecF *rot);
void fn_1_1D0B8(M702_MODEL *model, HuVecF *rot);
void fn_1_1D100(M702_MODEL *model, float rotY);
float fn_1_1D150(M702_MODEL *model);
void fn_1_1D18C(M702_MODEL *model, HuVecF *scale);
void fn_1_1D1D4(M702_MODEL *model, float scale);
void fn_1_1D21C(M702_MODEL *model, float tpLvl);
void fn_1_1D254(M702_MODEL *model, s16 layer);
void fn_1_1D28C(M702_MODEL *model, u16 camBit);
u8 fn_1_1D2C4(M702_MODEL *model, u16 camBit);
s16 fn_1_1D310(M702_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
void fn_1_1D378(M702_MODEL *model, u8 dynamic);
void fn_1_1D3BC(M702_MODEL *model, HuVecF *amb);
void fn_1_1D400(M702_MODEL *model, void *hookData);
MtxPtr fn_1_1D420(M702_MODEL *model);
void fn_1_1D440(M702_MODEL *model, Mtx mtx);
void fn_1_1D4A8(M702_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_1D4EC(M702_MODEL *model, char *objName);
void fn_1_1D538(M702_MODEL *model, M702_VECTOR *out);
void fn_1_1D5E4(M702_MODEL *model, M702_VECTOR *out, char *exclude);
M702_VECTOR *fn_1_1D67C(M702_VECTOR *vec, s16 del);
M702_VECTOR *fn_1_1D710(M702_VECTOR *vec, s16 del);
void fn_1_1D79C(M702_MODEL *model, M702_VECTOR *out, M702_VECTOR *exclude);
void fn_1_1D918(M702_MODEL *model);
void fn_1_1D948(M702_MODEL *model, char *objName);
void fn_1_1D9AC(M702_MODEL *model, char *objName);
void fn_1_1DA10(M702_MODEL *model);
void fn_1_1DA40(M702_MODEL *model);
void fn_1_1DA70(M702_MODEL *model, char *objName);
void fn_1_1DAA8(M702_MODEL *model);
void fn_1_1DAD8(M702_MODEL *model, char *objName);
void fn_1_1DB3C(M702_MODEL *model, char *objName);
void fn_1_1DB9C(M702_MODEL *model, char *objName);
void fn_1_1DBFC(M702_MODEL *model, char *objName);
void fn_1_1DC90(M702_MODEL *model, char *objName);
void fn_1_1DD24(M702_MODEL *model, char *objName, HuVecF *pos);
void fn_1_1DD74(M702_MODEL *model, float time);
void fn_1_1DDAC(M702_MODEL *model, float time);
void fn_1_1DDE4(M702_MODEL *model, float time);
void fn_1_1DE1C(M702_MODEL *model, float start, float end);
float fn_1_1DE94(M702_MODEL *model);
float fn_1_1DF18(M702_MODEL *model);
float fn_1_1DF4C(M702_MODEL *model);
float fn_1_1DF80(M702_MODEL *model);
float fn_1_1DFB4(M702_MODEL *model);
float fn_1_1DFE8(M702_MODEL *model);
void fn_1_1E01C(M702_MODEL *model, float speed, u8 perSecond);
void fn_1_1E124(M702_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_1E1C4(M702_MODEL *model);
u8 fn_1_1E22C(M702_MODEL *model);
u8 fn_1_1E354(M702_MODEL *model);
void fn_1_1E398(M702_MODEL *model);
void fn_1_1E3C8(M702_MODEL *model);
void fn_1_1E3F8(M702_MODEL *model, char *objName, u32 attr);
void fn_1_1E438(M702_MODEL *model, char *objName, s16 hookId);
void fn_1_1E478(M702_MODEL *model);
void fn_1_1E4A8(M702_MODEL *model, char *objName, s16 id);
void fn_1_1E4FC(void);
void fn_1_1E510(void);
char **fn_1_1E524(M702_VECTOR *vec, char **pos);
void fn_1_1E5B4(M702_MT *mt, u32 seed);
void fn_1_1E628(M702_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_1E7EC(M702_MT *mt);
s32 fn_1_1E978(M702_MT *mt);
float fn_1_1EB10(M702_MT *mt);
float fn_1_1ECD4(M702_MT *mt);
float fn_1_1EE98(M702_MT *mt);
double fn_1_1F06C(M702_MT *mt);
float fn_1_1F3E4(M702_MT *mt);
M702_PLAYER *fn_1_1F5B4(M702_PLAYER *player, s32 playerNo, s32 type);
M702_PLAYER *fn_1_1F61C(M702_PLAYER *player, s16 del);
void fn_1_1F674(M702_PLAYER *player, s32 playerNo);
s32 fn_1_1F67C(M702_PLAYER *player);
s16 fn_1_1F6E4(M702_PLAYER *player);
s16 fn_1_1F700(M702_PLAYER *player);
u8 fn_1_1F71C(M702_PLAYER *player);
s16 fn_1_1F748(M702_PLAYER *player);
void fn_1_1F764(M702_PLAYER *player, s32 kind, s16 time);
BOOL fn_1_1F834(void);
M702_VECTOR *fn_1_1F9EC(M702_VECTOR *vec, s16 del);
M702_VECTOR *fn_1_1FA80(M702_VECTOR *vec, s16 del);
u16 fn_1_1FB0C(M702_PLAYER *player);
u16 fn_1_1FBBC(M702_PLAYER *player);
u16 fn_1_1FC6C(M702_PLAYER *player);
float fn_1_1FD1C(M702_PLAYER *player);
float fn_1_1FDE4(M702_PLAYER *player);
float fn_1_1FEAC(M702_PLAYER *player);
float fn_1_1FF74(M702_PLAYER *player);
float fn_1_2003C(M702_PLAYER *player);
float fn_1_20104(M702_PLAYER *player);
u8 fn_1_201CC(M702_PLAYER *player);
u8 fn_1_20278(M702_PLAYER *player);
u8 fn_1_20324(M702_PLAYER *player);
u16 fn_1_203D0(M702_PLAYER *player);
u16 fn_1_2047C(M702_PLAYER *player);
float fn_1_20528(M702_PLAYER *player);
void fn_1_20578(u8 on);
M702_VECTOR *fn_1_20588(M702_VECTOR *vec, s16 del);
void fn_1_2060C(M702_VECTOR *vec, u32 num, u16 *value);
void fn_1_20708(M702_VECTOR *vec, s16 *pos, s32 num, s16 *value);
void fn_1_20AB8(u32 seed);
s32 fn_1_20AE8(void);
s32 fn_1_20B10(s32 max);
float fn_1_20B6C(void);
float fn_1_20B94(float max);
float fn_1_20BCC(float min, float max);
void fn_1_20C1C(void);
void fn_1_21C58(void);
s32 fn_1_21C5C(void);
M702_THREAD *fn_1_21C80(M702_THREAD *th, u32 stackSize);
M702_THREAD *fn_1_21CFC(M702_THREAD *th, s16 del);
u8 fn_1_21D60(M702_THREAD *th);
s32 fn_1_21DA8(M702_THREAD *th, s32 value);
s32 fn_1_21E2C(M702_THREAD *th, s32 value);
void *fn_1_21E8C(void *arg);
M702_OSTHREAD *fn_1_21EE8(M702_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M702_OSTHREAD *fn_1_21F70(M702_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_21FEC(M702_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M702_OSTHREAD *fn_1_220B0(M702_OSTHREAD *th, s16 del);
u32 fn_1_221C8(M702_OSTHREAD *th);
BOOL fn_1_22268(u32 *stack, s32 mode);
void fn_1_222DC(u32 *stack, u32 words);
M702_TIMER *fn_1_22328(M702_TIMER *timer, s32 type);
M702_TIMER *fn_1_223C0(M702_TIMER *timer, s16 del);
void fn_1_22414(M702_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime);
s32 fn_1_2245C(M702_TIMER *timer);
void fn_1_2248C(M702_TIMER *timer, float x, float y);
void fn_1_224CC(M702_TIMER *timer, s32 x, s32 y);
void fn_1_2257C(M702_TIMER *timer, float *x, float *y);
void fn_1_225BC(M702_TIMER *timer, s32 offType);
void fn_1_22640(M702_TIMER *timer);
void fn_1_22670(M702_TIMER *timer);
void fn_1_2269C(M702_TIMER *timer);
void fn_1_226CC(M702_TIMER *timer);
u8 fn_1_22708(M702_TIMER *timer);
void fn_1_22748(M702_TIMER *timer, s32 recordTime);
void fn_1_22794(M702_TIMER *timer, u8 r, u8 g, u8 b);
BOOL fn_1_2168C(M702_SPHERE *a, M702_SPHERE *b);
BOOL fn_1_21734(M702_SPHERE *a, M702_SPHERE *b, float ratio, float push);
BOOL fn_1_21904(float *t, HuVecF *a0, M702_SPHERE *a1, HuVecF *b0, M702_SPHERE *b1);
M702_GAMECAM *fn_1_0(M702_GAMECAM *cam);
M702_GAMECAM *fn_1_1C8(M702_GAMECAM *cam, s16 del);
void fn_1_244(M702_GAMECAM *cam, float sec);
void fn_1_2A0(M702_GAMECAM *cam, float sec);
u8 fn_1_444(M702_GAMECAM *cam);
void fn_1_464(M702_GAMECAM *cam);
M702_GAMECAM *fn_1_51C(M702_GAMECAM *cam, s16 del);
float fn_1_578(M702_LERP *lerp);
void fn_1_658(M702_LERP *lerp, float to, s32 max);
void fn_1_69C(M702_LERP *lerp, float from, float to, s32 max);
float fn_1_6D0(float sec);
void fn_1_6E4(void);
s32 fn_1_75C(s32 sec);
M702_CTRL *fn_1_764(M702_CTRL *ctrl, s16 del);
void fn_1_7D0(M702_CTRL *ctrl);
M702_CTRL *fn_1_84C(M702_CTRL *ctrl, M702_GPLAYER *player);
M702_CTRL *fn_1_8DC(M702_CTRL *ctrl, s16 del);
void fn_1_948(M702_CTRL *ctrl);
void fn_1_A20(M702_CTRL *ctrl);
void fn_1_A68(M702_CTRL *ctrl);
M702_VECTOR *fn_1_C30(M702_VECTOR *vec, s16 del);
M702_VECTOR *fn_1_CC4(M702_VECTOR *vec, s16 del);
void fn_1_D50(M702_CTRL *ctrl);
void fn_1_FB8(M702_CTRL *ctrl);
M702_CTRL *fn_1_1190(M702_CTRL *ctrl, s16 del);
void fn_1_11E8(M702_CTRL *ctrl);
M702_VECTOR *fn_1_11EC(M702_VECTOR *vec, s16 del);
void fn_1_1270(M702_VECTOR *vec, s32 num, void *value);
void fn_1_1368(M702_VECTOR *vec, u32 *pos, s32 num, u32 *value);
void fn_1_1720(void);
s32 fn_1_17F8(M702_PARTICLE *p);
void fn_1_1958(M702_PARTICLE *p, Mtx view, Mtx inv);
M702_EFFECT *fn_1_19F4(M702_EFFECT *effect);
M702_DLIST *fn_1_1AE0(M702_DLIST *list, s16 del);
M702_DLIST *fn_1_1B78(M702_DLIST *list, s16 del);
M702_EFFECT *fn_1_1C08(M702_EFFECT *effect, s16 del);
void fn_1_1D24(Vec *pos, s32 count);
void fn_1_1F68(M702_EFFECT *effect);
void fn_1_2150(M702_EFFECT *effect, Mtx view);
void fn_1_2270(M702_EFFECT *effect);
void fn_1_23E4(M702_EFFECT *effect);
M702_DLIST *fn_1_2410(M702_DLIST *list, s16 del);
M702_DLNODE **fn_1_2498(M702_DLNODE **result, M702_DLIST *list, M702_DLNODE **first, M702_DLNODE **last);
M702_DLNODE **fn_1_2574(M702_DLNODE **result, M702_DLIST *list, M702_DLNODE **pos);
M702_DLNODE **fn_1_25FC(M702_DLNODE **result, M702_DLIST *list, M702_DLNODE **pos, M702_PARTICLE *value);
M702_DLIST *fn_1_27B8(M702_DLIST *list);
void fn_1_27EC(void);
M702_EFFECT *fn_1_2864(M702_EFFECT *effect, s16 del);
void *fn_1_28E4(void *obj, s16 del);
float fn_1_2940(float speed);
M702_EFFECT *fn_1_2980(M702_HOOKOBJ *hook, s16 del);
void fn_1_2988(M702_HOOKOBJ *hook, Mtx view);
M702_EFFECT *fn_1_2990(M702_HOOKOBJ *hook, s16 del);
M702_OWNER *fn_1_2998(M702_OWNER *owner, s16 del);
M702_FACTORY *fn_1_2A30(M702_FACTORY *factory);
M702_FACTORY *fn_1_2A40(M702_FACTORY *factory, s16 del);
void fn_1_2AA4(M702_FACTORY *factory);
void fn_1_2AE8(M702_FACTORY *factory);
void fn_1_2B2C(M702_FACTORY *factory);
void fn_1_2B4C(M702_FACTORY *factory);
void fn_1_2B90(M702_FACTORY *factory);
M702_FACTORY *fn_1_2BD4(M702_FACTORY *factory, s16 del);
M702_GAME *fn_1_2C30(M702_GAME *game);
M702_GAME *fn_1_2CDC(M702_GAME *game, s16 del);
void fn_1_2DA8(M702_GAME *game);
void fn_1_2E34(M702_GAME *game);
void fn_1_2E68(M702_GAME *game);
u8 fn_1_30A0(M702_GAME *game);
void fn_1_30F0(M702_GAME *game);
M702_WORLD **fn_1_30F4(M702_WORLD **owner, s16 del);
void fn_1_3180(void);
double fn_1_3254(double sec);
void fn_1_3268(M702_THREAD *thread);
M702_GAME *fn_1_3270(M702_THREAD *thread, s16 del);
void fn_1_3278(void);
void fn_1_32D8(void);
M702_STAGE *fn_1_3358(M702_STAGE *stage);
M702_STAGE *fn_1_35EC(M702_STAGE *stage, s16 del);
void fn_1_3680(M702_STAGE *stage);
M702_MODEL **fn_1_3684(M702_MODEL **slot, s16 del);
M702_MODEL **fn_1_3700(M702_MODEL **slot);
M702_MODEL **fn_1_372C(M702_MODEL **slot, M702_MODEL *model);
void *fn_1_3734(void *obj, s16 del);
void fn_1_3790(void);
void fn_1_37EC(void);
void fn_1_38CC(void);
void fn_1_391C(void);
void fn_1_3A30(void);
void fn_1_3A80(void);
void fn_1_3AD0(M702_VECTOR *out);
M702_GPLAYER *fn_1_3BC8(s32 no);
BOOL fn_1_3C00(HuVecF *pos);
void fn_1_3CC0(M702_PTMF *state);
s32 fn_1_3DD0(void);
M702_GPLAYER *fn_1_3DE0(M702_GPLAYER *player, s32 no, HuVecF *pos);
M702_GPLAYER *fn_1_40D0(M702_GPLAYER *player, s16 del);
void fn_1_418C(M702_GPLAYER *player);
void fn_1_41CC(void);
M702_VECTOR *fn_1_428C(M702_VECTOR *vec, s16 del);
M702_VECTOR *fn_1_4320(M702_VECTOR *vec, s16 del);
void fn_1_43AC(M702_LISTENER *a, M702_LISTENER *b);
void fn_1_445C(M702_LISTENER *a, M702_LISTENER *b);
void fn_1_4684(M702_GPLAYER *player);
void fn_1_4688(M702_GPLAYER *player);
void fn_1_475C(M702_GPLAYER *player);
void fn_1_4994(M702_GPLAYER *player);
void fn_1_4BD4(M702_GPLAYER *player);
void fn_1_4CF8(M702_GPLAYER *player);
void fn_1_4D40(M702_GPLAYER *player);
void fn_1_4DC4(M702_GPLAYER *player);
void fn_1_4F0C(M702_GPLAYER *player, HuVecF *pos);
void fn_1_5088(M702_GPLAYER *player);
void fn_1_51D4(M702_GPLAYER *player, float x, float y);
void fn_1_5520(M702_GPLAYER *player);
void fn_1_594C(M702_GPLAYER *player);
void fn_1_5A4C(M702_GPLAYER *player);
void fn_1_5C14(M702_GPLAYER *player);
void fn_1_5CA4(M702_GPLAYER *player);
void fn_1_5FC8(M702_GPLAYER *player);
void fn_1_6020(M702_GPLAYER *player);
void fn_1_6104(M702_GPLAYER *player);
void fn_1_61E8(M702_GPLAYER *player);
M702_CTRL **fn_1_628C(M702_CTRL **owner, s16 del);
void fn_1_6308(M702_VECTOR *vec, M702_SPHERE *pos, u32 num, M702_SPHERE *value);
void fn_1_69B0(M702_VECTOR *vec);
M702_VECTOR *fn_1_6A0C(M702_VECTOR *vec, s16 del);
void fn_1_6AB0(void);
double fn_1_6F2C(double perSec);
double fn_1_6F40(double perSec);
s32 fn_1_6F74(s32 perSec);
M702_VECTOR *fn_1_6FCC(M702_VECTOR *vec, s16 del);
M702_VECTOR *fn_1_7060(M702_VECTOR *vec, s16 del);
void fn_1_70EC(M702_LISTENER *base);
M702_GPLAYER *fn_1_70F4(M702_LISTENER *base, s16 del);
void fn_1_70FC(M702_VECTOR *vec, M702_PAIRFUNC *func);
M702_BUBBLE *fn_1_71A4(M702_BUBBLE *bubble, HuVecF *pos);
void fn_1_7260(M702_BUBBLE *bubble, HuVecF *target);
void fn_1_7350(M702_BUBBLE *bubble, HuVecF *center);
void fn_1_758C(M702_BUBBLE *bubble, Mtx view, Mtx inv);
void fn_1_7648(M702_BUBBLE *bubble, Mtx view, M702_SPHERE *light, u8 *neg, u8 *pos);
M702_BUBBLES *fn_1_79E8(M702_BUBBLES *obj);
M702_VECTOR *fn_1_7FAC(M702_VECTOR *vec, s16 del);
M702_VECTOR *fn_1_8048(M702_VECTOR *vec, s16 del);
M702_VECTOR *fn_1_80DC(M702_VECTOR *vec, s16 del);
void fn_1_8168(M702_BUBBLES *obj);
void fn_1_8410(M702_BUBBLES *obj);
void fn_1_8818(M702_BUBBLES *obj);
BOOL fn_1_8B5C(M702_BUBBLE *a, M702_BUBBLE *b);
M702_VECTOR *fn_1_8B74(M702_VECTOR *vec, s16 del);
M702_VECTOR *fn_1_8BD4(M702_VECTOR *vec, s16 del);
BOOL fn_1_8C2C(M702_BUBBLE *a, M702_BUBBLE *b);
void fn_1_8C44(M702_BUBBLES *obj, Mtx view);
void fn_1_91C0(M702_BUBBLES *obj);
void fn_1_9320(M702_BUBBLES *obj, GXColor *neg, GXColor *pos);
void fn_1_940C(M702_BUBBLES *obj, Mtx view, Mtx inv);
M702_WATER *fn_1_96F8(M702_WATER *water);
M702_WATER *fn_1_98A0(M702_WATER *water, s16 del);
void fn_1_99A0(M702_WATER *water);
void fn_1_9A14(M702_WATER *water, Mtx view);
void fn_1_9A74(M702_WATER *water);
void fn_1_9B78(M702_WATER *water, Mtx view);
void fn_1_9C64(M702_WATER *water);
void fn_1_9EFC(M702_WATER *water);
void fn_1_9F38(M702_WATER *water);
void fn_1_9FA8(M702_WATER *water);
M702_BUBBLES *fn_1_A200(M702_BUBBLES *obj, s16 del);
M702_VECTOR *fn_1_A3F0(M702_VECTOR *vec, s16 del);
void fn_1_A474(M702_VECTOR *vec, u32 num, u8 *value);
void fn_1_A56C(M702_VECTOR *vec, u32 num);
void fn_1_A6A0(void);
void fn_1_A73C(M702_HOOKOBJ *hook, Mtx view);
M702_BUBBLES *fn_1_A744(M702_HOOKOBJ *hook, s16 del);
void fn_1_A74C(M702_HOOKOBJ *hook, Mtx view);
M702_WATER *fn_1_A754(M702_HOOKOBJ *hook, s16 del);
M702_VECTOR *fn_1_A75C(M702_VECTOR *vec, s16 del);
M702_VECTOR *fn_1_A830(M702_VECTOR *vec, s16 del);
M702_VECTOR *fn_1_A8C4(M702_VECTOR *vec, s16 del);
void fn_1_A950(M702_BUBBLE **first, M702_BUBBLE **last, M702_LESS less);
void fn_1_AD30(M702_BUBBLE **a, M702_BUBBLE **b, M702_BUBBLE **c, M702_LESS less);
void fn_1_AE50(M702_BUBBLE **first, M702_BUBBLE **last, M702_LESS less);
#endif
