#ifndef M727DLL_H
#define M727DLL_H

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
typedef struct M727_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M727_PANINFO;

typedef struct M727_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M727_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M727_FILE_s {
    u8 data[0x50];
} M727_FILE;
extern M727_FILE __files[];
#define M727_STDERR (&__files[2])
int fprintf(M727_FILE *file, const char *fmt, ...);
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, s32 wrapS, s32 wrapT, s32 filter);

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M727_TREENODE_s {
    struct M727_TREENODE_s *left; /* 0x00 */
    struct M727_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M727_TREENODE;

typedef struct M727_TREE_s {
    u32 size; /* 0x00 */
    M727_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M727_TREENODE *leftmost; /* 0x0C */
} M727_TREE;

typedef struct M727_TREEPAIR_s {
    u32 key;
    void *value;
} M727_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M727_MEMBLOCK_s {
    struct M727_MEMBLOCK_s *next; /* 0x00 */
    struct M727_MEMBLOCK_s *prev; /* 0x04 */
    struct M727_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x10];
} M727_MEMBLOCK;

typedef struct M727_MEMMAN_s {
    M727_MEMBLOCK *freeList; /* 0x00 */
    M727_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M727_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M727_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M727_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M727_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M727_VECTOR;

/* A tagged point or direction (x, y, z, w) on a global list (lbl_1_bss_B8); two flags pick
   which lookups find it. Size 0x1C. */
typedef struct M727_TAGPT_s {
    float v[4]; /* 0x00 */
    s32 id : 30; /* 0x10 */
    u8 flagA : 1; /* 0x14 */
    u8 flagB : 1;
    struct M727_TAGPT_s *next; /* 0x18 */
} M727_TAGPT;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M727_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M727_FITVIEW;

typedef struct M727_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M727_FITTARGET;

typedef struct M727_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M727_VECTOR pts; /* 0x34: HuVecF */
    M727_VECTOR rad; /* 0x40: float */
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
} M727_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M727_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M727_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M727_SET_s {
    u32 size; /* 0x00 */
    M727_TREENODE *root; /* 0x04: the header node's left */
    M727_TREENODE *leftmost; /* 0x08 */
} M727_SET;

typedef struct M727_CHNODE_s {
    struct M727_CHNODE_s *left; /* 0x00 */
    struct M727_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    s32 ch; /* 0x0C */
    M727_SET set; /* 0x10 */
} M727_CHNODE;

typedef struct M727_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M727_EVMSG;

typedef struct M727_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M727_EVENT;

typedef struct M727_EVQUEUE_s {
    M727_VECTOR events; /* 0x00: M727_EVENT */
    u8 comp; /* 0x0C */
} M727_EVQUEUE;

typedef struct M727_BROADCASTER_s {
    M727_TREE channels; /* 0x00 */
    M727_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M727_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M727_EVRECV_s {
    void **vtbl;
} M727_EVRECV;

typedef struct M727_EVFUNC_s {
    u8 (*func)(M727_EVRECV *recv, M727_EVMSG *msg);
    M727_EVMSG *msg;
} M727_EVFUNC;

typedef struct M727_INSRESULT_s {
    void *node;
    u8 inserted;
} M727_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M727_CHPAIR_s {
    s32 ch;
    M727_SET set;
} M727_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M727_DEBUGCAM_s {
    M727_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M727_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M727_LINKNODE_s {
    struct M727_LINKNODE_s *prev; /* 0x00 */
    struct M727_LINKNODE_s *next; /* 0x04 */
} M727_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M727_LISTENER_s {
    M727_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M727_LISTENER;

/* scene_shadow.cpp: one Hu3D multi-shadow per set bit, framed around the tagged points it should cover. */
typedef struct M727_SHADOW_s {
    M727_LISTENER listener; /* 0x00 */
    M727_FITVIEW fit; /* 0x10 */
    u16 bits; /* 0x34: shadow cameras */
    u8 useTags : 1; /* 0x36 */
    HuVecF dir; /* 0x38: light direction */
    M727_VECTOR tags[16]; /* 0x44: tag ids to frame, per camera */
    M727_VECTOR points[16]; /* 0x104: extra M727_TAGPT pointers for the next update */
} M727_SHADOW; /* 0x1C4 */

/* An iterator passed by value (the second word is unused). */
typedef struct M727_ITER_s {
    u32 *p;
    u32 pad;
} M727_ITER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M727_GOBJMAN_s {
    M727_TREE lists; /* 0x00: map<s32, M727_LINKNODE *> */
    M727_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M727_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M727_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (OLD_lbl_1_bss_68). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M727_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M727_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M727_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M727_MT;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M727_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} OSSemaphore;
void OSInitSemaphore(OSSemaphore *sem, s32 count);
s32 OSWaitSemaphore(OSSemaphore *sem);
s32 OSSignalSemaphore(OSSemaphore *sem);

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M727_OSTHREAD_s {
    OSThread thread; /* 0x000: 0x310 in this SDK's header, 0x318 in the game's */
    u32 threadPad[2]; /* 0x310 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M727_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M727_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M727_OSTHREAD os; /* 0x008 */
    OSSemaphore sem; /* 0x328 */
    s32 value; /* 0x334 */
} M727_THREAD;

/* A loaded joint motion: its data number and Hu3D motion id. */
typedef struct M727_MOTENT_s {
    u32 dataNum; /* 0x00 */
    s16 motId; /* 0x04 */
} M727_MOTENT;

/* timer.cpp: a minigame timer. */
typedef struct M727_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M727_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M727_MODEL_s {
    s16 id; /* 0x00 */
} M727_MODEL;

/* A model with the joint motions loaded for it (vector of M727_MOTENT at 0x4). */
typedef struct M727_MOTMODEL_s {
    M727_MODEL model; /* 0x00 */
    M727_VECTOR mots; /* 0x04 */
} M727_MOTMODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M727_HOOKOBJ_s {
    M727_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M727_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's OLD_fn_1_1CF64 applies it to a model). */
typedef struct M727_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M727_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M727_CAMMOTION_s {
    M727_MODEL model; /* 0x00 */
    M727_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M727_CAMMOTION;

typedef struct M727_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M727_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M727_CHARMODEL_s {
    M727_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M727_VECTOR motions; /* 0x08: M727_CHARMOT */
} M727_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M727_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M727_CHARMODEL chr; /* 0x04 */
} M727_PLAYER;

typedef struct M727_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M727_CHARMOTFUNC;

/* __register_global_object chain entry. */
typedef struct M727_DTORLINK_s {
    struct M727_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M727_DTORLINK;


/* ---- The game (game.c) ---- */

/* A member-function pointer: called through __ptmf_scall when func is set. */
typedef struct M727_PTMF_s {
    s32 thisOfs;
    s32 vtblOfs;
    void *func;
} M727_PTMF;

typedef struct M727_TIMEROBJ_s M727_TIMEROBJ;

/* The minigame timer (0x2C, OLD_lbl_1_bss_58). */
struct M727_TIMEROBJ_s {
    M727_EVRECV recv; /* 0x00 */
    M727_LISTENER listener; /* 0x04 */
    MGTIMER *timer; /* 0x14 */
    u8 started; /* 0x18 */
    u8 stopped; /* 0x19 */
    u8 pad1A[2];
    float time; /* 0x1C */
    M727_PTMF state; /* 0x20 */
};

double fn_1_E0(double sec);
s32 fn_1_F4(s32 sec);
void fn_1_3260(M727_TREENODE *x, M727_TREENODE *root);
float fn_1_1280(float frames);
void fn_1_24B90(void);
s32 fn_1_24B94(void);
M727_THREAD *fn_1_24BB8(M727_THREAD *th, u32 stackSize);
M727_THREAD *fn_1_24C34(M727_THREAD *th, s16 del);
u8 fn_1_24C98(M727_THREAD *th);
s32 fn_1_24CE0(M727_THREAD *th, s32 value);
s32 fn_1_24D64(M727_THREAD *th, s32 value);
void *fn_1_24DC4(void *arg);
M727_OSTHREAD *fn_1_24E20(M727_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M727_OSTHREAD *fn_1_24EA8(M727_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_24F24(M727_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M727_OSTHREAD *fn_1_24FE8(M727_OSTHREAD *th, s16 del);
u32 fn_1_25100(M727_OSTHREAD *th);
BOOL fn_1_251A0(u32 *stack, s32 mode);
void fn_1_25214(u32 *stack, u32 words);
M727_TIMER *fn_1_25260(M727_TIMER *timer, s32 type);
M727_TIMER *fn_1_252F8(M727_TIMER *timer, s16 del);
void fn_1_2534C(M727_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime);
s32 fn_1_25394(M727_TIMER *timer);
void fn_1_253C4(M727_TIMER *timer, float x, float y);
void fn_1_25404(M727_TIMER *timer, s32 x, s32 y);
void fn_1_254B4(M727_TIMER *timer, float *x, float *y);
void fn_1_254F4(M727_TIMER *timer, s32 offType);
void fn_1_25578(M727_TIMER *timer);
void fn_1_255A8(M727_TIMER *timer);
void fn_1_255D4(M727_TIMER *timer);
void fn_1_25604(M727_TIMER *timer);
u8 fn_1_25640(M727_TIMER *timer);
void fn_1_25680(M727_TIMER *timer, s32 recordTime);
void fn_1_256CC(M727_TIMER *timer, u8 r, u8 g, u8 b);
HuVecF *fn_1_221A4(HuVecF *dir, HuVecF *up);
float fn_1_22240(HuVecF *eye, HuVecF *dir, HuVecF *target, float half, float ang);
void fn_1_222E4(s16 bit, HuVecF *dir, HuVecF *target, float w, float h, float fov);
M727_SHADOW *fn_1_22550(M727_SHADOW *shadow, u16 bits, HuVecF *dir, float fov);
M727_SHADOW *fn_1_22768(M727_SHADOW *shadow, s16 del);
void fn_1_227FC(M727_SHADOW *shadow);
void fn_1_22810(M727_SHADOW *shadow);
void fn_1_22824(M727_SHADOW *shadow, u8 half);
void fn_1_22880(M727_SHADOW *shadow, GXColor *col);
void fn_1_22910(M727_SHADOW *shadow, u8 r, u8 g, u8 b, u8 a);
void fn_1_229A4(M727_SHADOW *shadow, float lvl);
void fn_1_229E0(M727_SHADOW *shadow, HuVecF *dir);
void fn_1_22A14(M727_SHADOW *shadow, M727_VECTOR *src, u16 mask);
void fn_1_22BB4(M727_SHADOW *shadow, u32 point, u16 mask);
void fn_1_22C64(M727_SHADOW *shadow, u32 id, u16 mask);
void fn_1_22D1C(M727_SHADOW *shadow, M727_VECTOR *ids, u16 mask);
void fn_1_22DC8(M727_SHADOW *shadow, u32 id, u16 mask);
void fn_1_22E8C(M727_SHADOW *shadow, M727_VECTOR *ids, u16 mask);
void fn_1_2302C(M727_SHADOW *shadow);
void fn_1_23408(void *unused);
M727_VECTOR *fn_1_2340C(M727_VECTOR *vec);
M727_VECTOR *fn_1_2343C(M727_VECTOR *vec, s16 del);
M727_VECTOR *fn_1_234D0(M727_VECTOR *vec);
M727_VECTOR *fn_1_23500(M727_VECTOR *vec, s16 del);
void fn_1_2358C(M727_VECTOR *vec, u32 *pos, M727_ITER *first, M727_ITER *last, u8 *tag);
void fn_1_23A84(M727_VECTOR *vec, u32 *pos, M727_ITER *first, M727_ITER *last, u8 *tag);
M727_VECTOR *fn_1_23F7C(M727_VECTOR *vec, M727_VECTOR *src);
void fn_1_23FF8(M727_VECTOR *vec, u32 *first, u32 *last, u8 *tag);
/* scorebox.cpp (as m782): a score box sprite group that stays inside its bounds. */
typedef struct M727_SCOREBOX_s {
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
} M727_SCOREBOX;

M727_SCOREBOX *fn_1_24194(M727_SCOREBOX *box, s32 w, s32 h);
M727_SCOREBOX *fn_1_24250(M727_SCOREBOX *box, s32 w, s32 unused, s32 charNo);
M727_SCOREBOX *fn_1_24304(M727_SCOREBOX *box, s32 w, s32 unused, u8 *charTbl, s32 num);
void fn_1_243E8(M727_SCOREBOX *box);
M727_SCOREBOX *fn_1_24480(M727_SCOREBOX *box, s16 del);
float fn_1_244E4(M727_SCOREBOX *box);
float fn_1_244EC(M727_SCOREBOX *box);
float fn_1_245B8(M727_SCOREBOX *box);
s32 fn_1_24610(M727_SCOREBOX *box);
void fn_1_24680(M727_SCOREBOX *box, float x, float y);
void fn_1_248D4(M727_SCOREBOX *box, s32 x0, s32 x1, s32 y0, s32 y1);
void fn_1_2493C(M727_SCOREBOX *box, s32 x);
void fn_1_24978(M727_SCOREBOX *box, s32 x);
void fn_1_249B8(M727_SCOREBOX *box, s32 y);
void fn_1_249F8(M727_SCOREBOX *box, s32 y);
void fn_1_24A38(M727_SCOREBOX *box, s32 charNo);
void fn_1_24A78(M727_SCOREBOX *box, float tpLvl);
HU3D_CAMERA *fn_1_A420(u16 mask);
M727_PANINFO *fn_1_A484(u16 mask);
float fn_1_A4E8(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M727_PANINFO *info);
s32 fn_1_A63C(float dist);
s16 fn_1_A730(HuVecF *screen, M727_PANINFO *info);
s32 fn_1_A820(s32 seNo);
void fn_1_A848(s32 seNo);
void fn_1_A870(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_A89C(void);
void fn_1_A8A0(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_A900(s32 layout);
s32 fn_1_AD28(u16 camMask, HuVecF *pos);
s16 fn_1_AEAC(u16 mask, HuVecF *pos);
void fn_1_B144(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_B524(u16 mask, s32 seId, HuVecF *pos);
void fn_1_B7E4(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_BAAC(u16 mask, s32 seId, HuVecF *pos);
void fn_1_BEA4(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_C2A4(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_C574(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_C834(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_C9D4(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_CB6C(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_CFB8(s32 seNo, s16 pitch);
M727_TREE *fn_1_CFF0(void);
M727_TREE *fn_1_D070(M727_TREE *tree, s16 del);
void fn_1_D0F4(void);
ANIMDATA *fn_1_D190(u32 dataNum);
M727_TREE *fn_1_D250(void);
void fn_1_D2D0(void);
void fn_1_D36C(u32 *dataNum, s32 num);
ANIMDATA *fn_1_D45C(u32 dataNum);
void fn_1_D538(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M727_TREE *fn_1_D680(M727_TREE *tree, s16 del);
M727_TREEPAIR *fn_1_D6FC(M727_TREE *tree, u32 *key);
void fn_1_D824(M727_TREENODE **result, M727_TREE *tree, u32 *key);
void fn_1_D930(M727_TREE *tree, M727_TREENODE *node);
void *fn_1_DD90(M727_TREE *tree);
void *fn_1_DD98(M727_TREE *tree);
M727_TREE *fn_1_DD9C(M727_TREE *tree, u8 *comp, u8 *alloc);
M727_TREENODE *fn_1_DDDC(M727_TREE *tree, M727_TREENODE *parent, u8 left, u8 leftmost, M727_TREEPAIR *pair);
M727_TREE *fn_1_DF44(M727_TREE *tree, s16 del);
void fn_1_DFA0(void *alloc);
void fn_1_DFA4(M727_TREE *tree);
void fn_1_DFA8(void *alloc, M727_TREENODE *node, s32 num);
void fn_1_DFD0(void *alloc, void *pair);
void *fn_1_DFD4(s32 size);
void fn_1_E058(void);
void fn_1_E124(void *obj, void (*dtor)(void *, s32), M727_DTORLINK *link);
void fn_1_E14C(void);
asm s32 fn_1_E1AC(register void *ptmf);
asm s32 fn_1_E1DC(register void *a, register void *b);
asm void fn_1_E218(void);
asm void fn_1_E24C(void);
asm void fn_1_E280(void);
asm void fn_1_E2A8(void);
asm void *fn_1_E2D0(register s32 offset, register void *src, register void *dst);
void *fn_1_E2F4(u32 size);
void *fn_1_E374(u32 size);
void fn_1_E3F4(void *ptr);
void fn_1_E458(void *ptr);
void *fn_1_E4BC(M727_MEMMAN *man, M727_MEMBLOCK *block, s32 size);
M727_MEMMAN *fn_1_E550(void *buf, s32 size);
void fn_1_E5A0(M727_MEMMAN *man, void *ptr);
void fn_1_E684(M727_MEMMAN *man, M727_MEMBLOCK *block);
void fn_1_E6C8(M727_MEMMAN *man, void *start, s32 size);
void *fn_1_E740(M727_MEMMAN *man, u32 size);
M727_MEMBLOCK *fn_1_E7A8(M727_MEMMAN *man, u32 size);
void fn_1_E800(M727_CAMERA *cam, float pitch, float yaw);
void fn_1_E8C4(M727_CAMERA *cam, float pitch);
void fn_1_EB1C(M727_CAMERA *cam, float roll);
void fn_1_EB88(M727_CAMERA *cam);
void fn_1_EBE4(M727_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_EC8C(M727_CAMERA *cam, Mtx out);
void fn_1_ECE0(M727_CAMERA *cam, HuVecF *ofs);
void fn_1_ED48(M727_CAMERA *cam, HuVecF *ofs);
void fn_1_ED9C(M727_CAMERA *cam);
void fn_1_EE30(M727_CAMERA *cam, HuVecF *pos);
void fn_1_EE9C(M727_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_EF54(M727_CAMERA *cam, u16 bit);
void fn_1_EF94(M727_CAMERA *cam, u16 bit);
void fn_1_EFD4(M727_CAMERA *cam);
float fn_1_F00C(M727_CAMERA *cam, M727_FITVIEW *view, M727_VECTOR *targets);
M727_CAMFIT *fn_1_F0D8(M727_CAMFIT *fit, s16 del);
M727_VECTOR *fn_1_F1A4(M727_VECTOR *vec, s16 del);
M727_VECTOR *fn_1_F238(M727_VECTOR *vec, s16 del);
float fn_1_F2C4(M727_CAMERA *cam, M727_FITVIEW *view, M727_FITTARGET *target);
M727_VECTOR *fn_1_F400(M727_VECTOR *vec, s16 del);
M727_VECTOR *fn_1_F494(M727_VECTOR *vec, s16 del);
void fn_1_F520(M727_CAMFIT *fit, M727_CAMERA *cam, M727_FITVIEW *view, M727_VECTOR *targets);
s32 fn_1_F5B0(M727_CAMFIT *fit, M727_CAMERA *cam, M727_VECTOR *targets);
void fn_1_F778(M727_CAMFIT *fit, M727_FITVIEW *view);
void fn_1_F918(M727_CAMFIT *fit);
void fn_1_FBF0(M727_CAMFIT *fit);
void fn_1_FCC4(M727_CAMFIT *fit, M727_FITVIEW *view);
void fn_1_FFD4(M727_CAMFIT *fit, M727_CAMERA *cam);
void fn_1_1009C(M727_FITVIEW *view);
void fn_1_10130(M727_FITVIEW *view, u16 bit);
void fn_1_101A8(M727_FITVIEW *view, u16 bit);
M727_VECTOR *fn_1_10200(M727_VECTOR *vec, s16 del);
M727_VECTOR *fn_1_10284(M727_VECTOR *vec, s16 del);
M727_VECTOR *fn_1_102E4(M727_VECTOR *vec, s16 del);
void fn_1_1033C(M727_VECTOR *vec, s32 num, void *value);
void fn_1_10434(M727_VECTOR *vec, u32 *pos, s32 num, u32 *value);
void fn_1_107EC(M727_VECTOR *vec, u32 num);
void fn_1_10920(M727_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void fn_1_10F14(M727_VECTOR *vec, u32 num);
void fn_1_11138(M727_VECTOR *vec);
void *fn_1_11194(M727_VECTOR *vec, s16 del);
void fn_1_11238(M727_CAMERA *cam, M727_CAMQUAT *src);
void fn_1_112D8(M727_CAMERA *cam, M727_CAMQUAT *dst);
void fn_1_1133C(M727_CAMERA *cam, M727_CAMQUAT *a, M727_CAMQUAT *b, float t);
void fn_1_1144C(M727_CAMERA *cam, M727_CAMERA *a, M727_CAMERA *b, float t);
M727_TAGPT *fn_1_115BC(M727_TAGPT *pt, s32 id);
M727_TAGPT *fn_1_11634(M727_TAGPT *pt, M727_TAGPT *src);
M727_TAGPT *fn_1_11678(M727_TAGPT *pt, float *v, s32 id);
M727_TAGPT *fn_1_1170C(M727_TAGPT *pt, HuVecF *v, s32 id);
void fn_1_117A8(M727_TAGPT *pt, M727_TAGPT *src);
void fn_1_11810(M727_TAGPT *pt, float *v);
void fn_1_11834(M727_TAGPT *pt, HuVecF *v);
M727_TAGPT *fn_1_11850(M727_TAGPT *pt, s16 del);
void fn_1_118A4(M727_VECTOR *out, s32 id);
void fn_1_11964(M727_VECTOR *out, s32 id);
void fn_1_11A24(M727_TAGPT *pt);
void fn_1_11A44(M727_TAGPT *pt);
void fn_1_11A80(M727_TAGPT *pt, s32 id);
void fn_1_11A90(M727_TAGPT *pt);
void fn_1_11AA4(M727_TAGPT *pt);
void fn_1_11AB8(M727_TAGPT *pt);
void fn_1_11ACC(M727_TAGPT *pt);
M727_CHARMODEL *fn_1_11AE0(M727_CHARMODEL *chr, s32 charNo, s32 type);
M727_VECTOR *fn_1_11B6C(M727_VECTOR *vec, s16 del);
M727_VECTOR *fn_1_11BCC(M727_VECTOR *vec, s16 del);
M727_CHARMODEL *fn_1_11C24(M727_CHARMODEL *chr);
M727_CHARMODEL *fn_1_11C7C(M727_CHARMODEL *chr, s16 del);
void fn_1_11D90(M727_CHARMODEL *chr, s16 id, s32 charNo);
void fn_1_11DD4(M727_CHARMODEL *chr, u32 dataNum);
void fn_1_11E64(M727_CHARMODEL *chr, u32 *dataNum, s32 num);
void fn_1_11F1C(M727_CHARMODEL *chr, u32 dataNum, u32 attr);
void fn_1_11FEC(M727_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr);
void fn_1_120DC(M727_CHARMODEL *chr, u32 dataNum, u16 attr);
void fn_1_12118(M727_CHARMODEL *chr, float time);
float fn_1_12154(M727_CHARMODEL *chr);
float fn_1_121C0(M727_CHARMODEL *chr);
u8 fn_1_121F4(M727_CHARMODEL *chr);
u32 fn_1_12238(M727_CHARMODEL *chr);
void fn_1_12274(M727_CHARMODEL *chr, u32 dataNum);
void fn_1_122C8(M727_CHARMODEL *chr);
void fn_1_12310(M727_CHARMODEL *chr);
u8 fn_1_12358(M727_CHARMOT *entry, u32 dataNum);
s16 fn_1_1236C(M727_CHARMODEL *chr, u32 dataNum);
void fn_1_12500(M727_CHARMOT *begin, M727_CHARMOT *end, M727_CHARMOTFUNC *func);
void fn_1_12578(M727_VECTOR *vec, M727_CHARMOT *pos, s32 num, M727_CHARMOT *value);
void *fn_1_12BB0(M727_VECTOR *vec, s16 del);
void fn_1_12C3C(M727_VECTOR *vec);
void fn_1_12C98(void);
void fn_1_12C9C(void);
M727_DEBUGCAM *fn_1_12CA0(M727_DEBUGCAM *dbg);
void fn_1_12D04(M727_DEBUGCAM *dbg, s32 a, s32 b);
M727_CAMERA *fn_1_12D08(M727_CAMERA *dst, M727_CAMERA *src);
M727_BROADCASTER *fn_1_12D68(M727_BROADCASTER *bc);
M727_EVQUEUE *fn_1_12E20(M727_EVQUEUE *queue, s16 del);
M727_EVQUEUE *fn_1_12E88(M727_EVQUEUE *queue, s16 del);
M727_VECTOR *fn_1_12EE8(M727_VECTOR *vec, s16 del);
M727_TREE *fn_1_12F40(M727_TREE *map, s16 del);
M727_BROADCASTER *fn_1_12FC4(M727_BROADCASTER *bc, s16 del);
void fn_1_13090(M727_TREE *map, s32 ch, void *value);
M727_CHPAIR *fn_1_1323C(M727_CHPAIR *pair, s16 del);
M727_CHPAIR *fn_1_132D0(M727_CHPAIR *pair, s16 del);
void fn_1_13364(M727_TREE *map, void *value);
void *fn_1_133F4(void *owner);
void *fn_1_134C8(void *owner, s16 del);
void fn_1_135CC(void);
void fn_1_1369C(M727_BROADCASTER *bc, M727_EVMSG *msg);
u8 fn_1_13864(M727_EVRECV *recv, M727_EVMSG *msg);
void fn_1_138A4(M727_EVMSG *msg, float delay);
M727_EVRECV *fn_1_13B20(M727_EVRECV *recv);
M727_EVRECV *fn_1_13B3C(M727_EVRECV *recv, s16 del);
void fn_1_13C28(M727_EVRECV *recv, s32 ch);
void fn_1_13C7C(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_13F40(s32 ch, s32 p1, float delay);
M727_TREE *fn_1_141F8(M727_TREE *map, s16 del);
M727_SET *fn_1_14274(M727_SET *set, s16 del);
u8 fn_1_142F0(M727_SET *set, void **value);
void fn_1_1438C(M727_CHNODE **result, M727_TREE *map, s32 *ch);
void fn_1_14498(M727_TREENODE **it);
void fn_1_14550(M727_TREE *map, M727_CHNODE *node);
void *fn_1_14D18(void *tree);
void *fn_1_14D20(void *tree);
void *fn_1_14D24(void *tree);
void *fn_1_14D2C(void *tree);
void fn_1_14D30(M727_INSRESULT *result, M727_TREE *map, void *pair);
void *fn_1_14E84(M727_TREE *map, u8 *comp, u8 *alloc);
void fn_1_14EC4(M727_SET *set, M727_TREENODE *node);
void fn_1_15324(M727_INSRESULT *result, M727_SET *set, void **value);
M727_SET *fn_1_15460(M727_SET *dst, M727_SET *src);
void *fn_1_15564(M727_SET *set, u8 *comp, u8 *alloc);
void fn_1_155A4(M727_TREENODE **result, M727_SET *set, void **value);
M727_CHNODE *fn_1_1568C(M727_TREE *map, M727_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M727_TREENODE *fn_1_157CC(M727_SET *set, M727_TREENODE *parent, u8 left, u8 leftmost, void **value);
M727_TREENODE *fn_1_15918(M727_SET *set, M727_TREENODE *src);
void fn_1_16008(u32 *parentColor, u8 red);
void fn_1_16034(M727_TREENODE *node, u8 red);
u8 fn_1_16060(M727_TREENODE *node);
void fn_1_16090(u32 *parentColor, M727_TREENODE *parent);
void fn_1_160A4(M727_SET *set, M727_TREENODE **it);
void fn_1_161E0(M727_TREENODE *z, M727_TREENODE *root);
void *fn_1_16FC0(void *pair, s32 ch, M727_SET *set);
M727_SET *fn_1_17018(M727_SET *set, s16 del);
void *fn_1_1709C(void *owner, s16 del);
M727_EVRECV *fn_1_170F8(M727_EVRECV *recv, s16 del);
void fn_1_17150(void *alloc);
void fn_1_17154(void *alloc);
void fn_1_17158(void *alloc);
void fn_1_1715C(void *alloc);
void fn_1_17160(void *alloc);
void fn_1_17164(void *alloc, void *ptr);
void fn_1_1718C(void *alloc);
void fn_1_17190(void *alloc, void *ptr);
void fn_1_171B8(void *alloc, void *pair);
void fn_1_171E4(void *alloc, M727_CHPAIR *dst, M727_CHPAIR *src);
void *fn_1_17238(M727_CHPAIR *dst, M727_CHPAIR *src);
M727_SET *fn_1_17284(M727_SET *dst, M727_SET *src);
void fn_1_172C0(void *alloc, u32 *ptr, u32 *value);
void *fn_1_172F4(void *alloc, u32 num);
void *fn_1_17358(M727_VECTOR *vec, s16 del);
void fn_1_173E4(M727_VECTOR *vec);
void fn_1_17440(M727_VECTOR *vec, M727_EVENT *first, M727_EVENT *last, u8 *alloc);
void fn_1_175C0(M727_VECTOR *vec, M727_EVENT *pos, s32 num, M727_EVENT *value);
void fn_1_17CC4(M727_EVQUEUE *queue);
void fn_1_17D48(M727_EVQUEUE *queue, M727_EVENT *event);
M727_EVQUEUE *fn_1_17DDC(M727_EVQUEUE *queue, u8 *comp, M727_VECTOR *src);
void fn_1_17EC0(M727_EVENT *first, M727_EVENT *last, u8 *comp);
void fn_1_17FE8(M727_EVENT *first, M727_EVENT *last, u8 *comp);
void fn_1_1810C(M727_EVENT *first, M727_EVENT *last, u8 *comp);
void fn_1_18294(M727_EVENT *first, s32 len, s32 hole, M727_EVENT *value, u8 *comp);
void *fn_1_18380(void *a, void *b);
void fn_1_18388(char *msg);
M727_LISTENER *fn_1_183C4(M727_LISTENER *obj, s32 eventId);
M727_LISTENER *fn_1_18448(M727_LISTENER *obj, s16 del);
M727_LISTENER *fn_1_184A0(M727_LISTENER *obj, s16 del);
M727_GOBJMAN *fn_1_1850C(M727_GOBJMAN *man);
M727_TREE *fn_1_18598(M727_TREE *map, s16 del);
M727_GOBJMAN *fn_1_1861C(M727_GOBJMAN *man, s16 del);
void fn_1_18848(M727_GOBJMAN *man, M727_LISTENER *obj);
void fn_1_18930(M727_LINKNODE *node);
void fn_1_18964(M727_GOBJMAN *man, M727_TREEPAIR *pair);
void fn_1_18AD0(void);
void fn_1_18C80(s32 id, void (*func)(void));
void fn_1_18D88(s32 id, void (*func)(void));
M727_LINKNODE *fn_1_18E90(s32 id);
s32 fn_1_18F1C(s32 id);
void fn_1_19010(s32 id, M727_VECTOR *out);
M727_TREE *fn_1_19140(M727_TREE *map, s16 del);
M727_TREE *fn_1_191BC(M727_TREE *map, s16 del);
M727_TREE *fn_1_19240(M727_TREE *map, s16 del);
void fn_1_192BC(M727_TREENODE **result, M727_TREE *map, s32 *key);
M727_TREEPAIR *fn_1_193C8(M727_TREE *map, s32 *key);
u8 fn_1_194F0(M727_TREE *map, s32 *key);
void fn_1_19634(M727_TREENODE **result, M727_TREE *map, s32 *key);
void fn_1_19740(M727_TREE *map, M727_TREENODE *node);
void *fn_1_19BA0(void *tree);
void *fn_1_19BA8(void *tree);
void fn_1_19BAC(M727_INSRESULT *result, M727_TREE *map, M727_TREEPAIR *pair);
void fn_1_19D00(M727_TREE *map, u8 *comp, u8 *alloc);
void fn_1_19D40(M727_TREE *map, M727_TREENODE *node);
void *fn_1_1A1A0(void *tree);
void *fn_1_1A1A8(void *tree);
void fn_1_1A1AC(M727_INSRESULT *result, M727_TREE *map, M727_TREEPAIR *pair);
void fn_1_1A300(M727_TREE *map, u8 *comp, u8 *alloc);
M727_TREENODE *fn_1_1A340(M727_TREE *map, M727_TREENODE *parent, u8 left, u8 leftmost, M727_TREEPAIR *pair);
M727_TREENODE *fn_1_1A4A8(M727_TREE *map, M727_TREENODE *parent, u8 left, u8 leftmost, M727_TREEPAIR *pair);
void fn_1_1A610(M727_TREE *map, M727_TREENODE **it);
void *fn_1_1A74C(void *obj, s16 del);
void fn_1_1A7A8(M727_LINKNODE *list, void (*func)(M727_LINKNODE *));
M727_LINKNODE *fn_1_1A898(M727_LINKNODE *node, s16 del);
void fn_1_1A8F0(void *alloc);
void fn_1_1A8F4(void *alloc);
void fn_1_1A8F8(void *alloc);
void fn_1_1A8FC(void *alloc);
void fn_1_1A900(void *alloc, void *ptr);
void fn_1_1A928(void *alloc);
void fn_1_1A92C(void *alloc, void *ptr);
void fn_1_1A954(void *alloc);
void fn_1_1A958(M727_LINKNODE *node);
M727_LINKNODE *fn_1_1A964(M727_LINKNODE *node, s16 del);
void fn_1_1A9C8(M727_LINKNODE *node);
void fn_1_1A9EC(M727_LINKNODE *node, M727_LINKNODE *head);
void fn_1_1AA1C(M727_LINKNODE *node, M727_LINKNODE *head);
void fn_1_1AA4C(M727_LINKNODE *src, M727_LINKNODE *dst);
void fn_1_1AAD4(M727_LINKNODE *list, u8 (*comp)(M727_LINKNODE *, M727_LINKNODE *));
M727_LINKNODE *fn_1_1AB8C(u8 (*comp)(M727_LINKNODE *, M727_LINKNODE *), M727_LINKNODE *list);
M727_LINKNODE *fn_1_1B234(M727_LINKNODE **list);
M727_LINKNODE *fn_1_1B288(u8 (*comp)(M727_LINKNODE *, M727_LINKNODE *), M727_LINKNODE *a, M727_LINKNODE *b);
void fn_1_1B334(s32 ch);
BOOL fn_1_1B3CC(void);
void fn_1_1B458(void);
void fn_1_1B4C8(void);
s32 fn_1_1B590(void);
void fn_1_1B5A0(void);
M727_LINKNODE *fn_1_1B5F8(M727_LINKNODE *vec, s16 del);
void fn_1_1B650(void);
M727_LISTENER *fn_1_1B654(M727_LISTENER *obj, s16 del);
M727_MGCORE *fn_1_1B6C0(M727_MGCORE *core);
M727_MGCORE *fn_1_1B744(M727_MGCORE *core, s16 del);
void fn_1_1B84C(M727_MGCORE *core, s32 objMax, s32 prio);
void fn_1_1B8D0(M727_MGCORE *core);
void fn_1_1B938(void);
void fn_1_1B94C(OMOBJ *obj);
u8 fn_1_1B9F0(M727_MGCORE *core);
void fn_1_1BA5C(OMOBJ *obj);
void fn_1_1BB58(s32 player);
BOOL fn_1_1BBCC(s32 player);
void fn_1_1BC40(void);
void fn_1_1BCA0(void);
BOOL fn_1_1BD00(void);
void fn_1_1BD7C(void);
void fn_1_1BF5C(s32 mes);
void fn_1_1BFDC(void);
void fn_1_1C008(void);
void fn_1_1C034(void);
void fn_1_1C058(void);
void fn_1_1C05C(M727_THREAD *thread);
void fn_1_1C0BC(M727_THREAD *thread);
void *fn_1_1C11C(void *obj, s16 del);
void fn_1_1C178(void);
void fn_1_1C1F8(M727_MGCORE *core);
float fn_1_1C1FC(float a, float b);
float fn_1_1C2B4(float a, float b, float max);
void fn_1_1C418(M727_MODEL *model);
M727_MODEL *fn_1_1C494(M727_MODEL *model, void *data);
M727_MODEL *fn_1_1C530(M727_MODEL *model, u32 dataNum);
void fn_1_1C574(M727_MODEL *model, u32 dataNum);
M727_MODEL *fn_1_1C614(M727_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_1C6B0(s32 type);
M727_MODEL *fn_1_1C71C(M727_MODEL *model, s32 charNo, s32 type);
M727_MODEL *fn_1_1C830(M727_MODEL *model, M727_MODEL *src);
M727_MODEL *fn_1_1C8E0(M727_MODEL *model, M727_MODEL *src);
void fn_1_1C994(M727_MODEL *model, s16 id);
void fn_1_1C9DC(M727_MODEL *model, u32 attr);
void fn_1_1CA14(M727_MODEL *model, u32 attr);
u32 fn_1_1CA4C(M727_MODEL *model);
void fn_1_1CA80(M727_MODEL *model, M727_XFORMOBJ *obj);
void fn_1_1CAFC(M727_MODEL *model, HuVecF *pos);
void fn_1_1CB44(M727_MODEL *model, HuVecF *pos);
void fn_1_1CB8C(M727_MODEL *model, HuVecF *rot);
void fn_1_1CBD4(M727_MODEL *model, HuVecF *rot);
void fn_1_1CC1C(M727_MODEL *model, float rotY);
float fn_1_1CC6C(M727_MODEL *model);
void fn_1_1CCA8(M727_MODEL *model, HuVecF *scale);
void fn_1_1CCF0(M727_MODEL *model, float scale);
void fn_1_1CD38(M727_MODEL *model, float tpLvl);
void fn_1_1CD70(M727_MODEL *model, s16 layer);
void fn_1_1CDA8(M727_MODEL *model, u16 camBit);
u8 fn_1_1CDE0(M727_MODEL *model, u16 camBit);
s16 fn_1_1CE2C(M727_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
s32 fn_1_1CE94(M727_MODEL *model, u8 dynamic);
void fn_1_1CED8(M727_MODEL *model, HuVecF *amb);
void fn_1_1CF1C(M727_MODEL *model, void *hookData);
MtxPtr fn_1_1CF3C(M727_MODEL *model);
void fn_1_1CF5C(M727_MODEL *model, Mtx mtx);
void fn_1_1CFC4(M727_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_1D008(M727_MODEL *model, char *objName);
void fn_1_1D054(M727_MODEL *model, M727_VECTOR *out);
void fn_1_1D100(M727_MODEL *model, M727_VECTOR *out, char *exclude);
M727_VECTOR *fn_1_1D198(M727_VECTOR *vec, s16 del);
M727_VECTOR *fn_1_1D22C(M727_VECTOR *vec, s16 del);
void fn_1_1D2B8(M727_MODEL *model, M727_VECTOR *out, M727_VECTOR *exclude);
void fn_1_1D434(M727_MODEL *model);
void fn_1_1D464(M727_MODEL *model, char *objName);
void fn_1_1D4C8(M727_MODEL *model, char *objName);
void fn_1_1D52C(M727_MODEL *model);
void fn_1_1D55C(M727_MODEL *model);
void fn_1_1D58C(M727_MODEL *model, char *objName);
void fn_1_1D5C4(M727_MODEL *model);
void fn_1_1D5F4(M727_MODEL *model, char *objName);
void fn_1_1D658(M727_MODEL *model, char *objName);
void fn_1_1D6B8(M727_MODEL *model, char *objName);
void fn_1_1D718(M727_MODEL *model, char *objName);
void fn_1_1D7AC(M727_MODEL *model, char *objName);
void fn_1_1D840(M727_MODEL *model, char *objName, HuVecF *pos);
void fn_1_1D890(M727_MODEL *model, float time);
void fn_1_1D8C8(M727_MODEL *model, float time);
void fn_1_1D900(M727_MODEL *model, float time);
void fn_1_1D938(M727_MODEL *model, float start, float end);
float fn_1_1D9B0(M727_MODEL *model);
float fn_1_1DA34(M727_MODEL *model);
float fn_1_1DA68(M727_MODEL *model);
float fn_1_1DA9C(M727_MODEL *model);
float fn_1_1DAD0(M727_MODEL *model);
float fn_1_1DB04(M727_MODEL *model);
void fn_1_1DB38(M727_MODEL *model, float speed, u8 perSecond);
void fn_1_1DC40(M727_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_1DCE0(M727_MODEL *model);
u8 fn_1_1DD48(M727_MODEL *model);
u8 fn_1_1DE70(M727_MODEL *model);
void fn_1_1DEB4(M727_MODEL *model);
void fn_1_1DEE4(M727_MODEL *model);
void fn_1_1DF14(M727_MODEL *model, char *objName, u32 attr);
void fn_1_1DF54(M727_MODEL *model, char *objName, s16 hookId);
void fn_1_1DF94(M727_MODEL *model);
void fn_1_1DFC4(M727_MODEL *model, char *objName, s16 id);
void fn_1_1E018(void);
void fn_1_1E02C(void);
char **fn_1_1E040(M727_VECTOR *vec, char **pos);
M727_MOTMODEL *fn_1_1E0D0(M727_MOTMODEL *mm, u32 dataNum);
M727_VECTOR *fn_1_1E13C(M727_VECTOR *vec, s16 del);
M727_VECTOR *fn_1_1E19C(M727_VECTOR *vec, s16 del);
M727_MOTMODEL *fn_1_1E1F4(M727_MOTMODEL *mm, M727_MODEL *src);
M727_MOTMODEL *fn_1_1E260(M727_MOTMODEL *mm, s16 del);
void fn_1_1E2EC(M727_MOTMODEL *mm, u32 dataNum);
void fn_1_1E388(M727_MOTMODEL *mm, u32 *list, s32 num);
void fn_1_1E44C(M727_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_1E540(M727_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr);
void fn_1_1E654(M727_MOTMODEL *mm, u32 dataNum);
void fn_1_1E6CC(M727_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_1E79C(M727_MOTMODEL *mm, u32 dataNum, u16 attr);
u8 fn_1_1E7D8(M727_MOTMODEL *mm);
u8 fn_1_1E81C(M727_MOTENT *ent, u32 dataNum);
s16 fn_1_1E830(M727_MOTMODEL *mm, u32 dataNum);
void fn_1_1E9AC(M727_VECTOR *vec, M727_MOTENT *pos, u32 num, M727_MOTENT *value);
M727_VECTOR *fn_1_1EFE4(M727_VECTOR *vec, s16 del);
void fn_1_1F070(M727_VECTOR *vec);
void fn_1_1F0CC(M727_MT *mt, u32 seed);
void fn_1_1F140(M727_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_1F304(M727_MT *mt);
s32 fn_1_1F490(M727_MT *mt);
float fn_1_1F628(M727_MT *mt);
float fn_1_1F7EC(M727_MT *mt);
float fn_1_1F9B0(M727_MT *mt);
double fn_1_1FB84(M727_MT *mt);
float fn_1_1FEFC(M727_MT *mt);
M727_PLAYER *fn_1_200CC(M727_PLAYER *player, s32 playerNo, s32 type);
M727_PLAYER *fn_1_20134(M727_PLAYER *player, s16 del);
void fn_1_2018C(M727_PLAYER *player, s32 playerNo);
s32 fn_1_20194(M727_PLAYER *player);
s16 fn_1_201FC(M727_PLAYER *player);
s16 fn_1_20218(M727_PLAYER *player);
u8 fn_1_20234(M727_PLAYER *player);
s16 fn_1_20260(M727_PLAYER *player);
void fn_1_2027C(M727_PLAYER *player, s32 kind, s16 time);
BOOL fn_1_2034C(void);
M727_VECTOR *fn_1_20504(M727_VECTOR *vec, s16 del);
M727_VECTOR *fn_1_20598(M727_VECTOR *vec, s16 del);
u16 fn_1_20624(M727_PLAYER *player);
u16 fn_1_206D4(M727_PLAYER *player);
u16 fn_1_20784(M727_PLAYER *player);
float fn_1_20834(M727_PLAYER *player);
float fn_1_208FC(M727_PLAYER *player);
float fn_1_209C4(M727_PLAYER *player);
float fn_1_20A8C(M727_PLAYER *player);
float fn_1_20B54(M727_PLAYER *player);
float fn_1_20C1C(M727_PLAYER *player);
u8 fn_1_20CE4(M727_PLAYER *player);
u8 fn_1_20D90(M727_PLAYER *player);
u8 fn_1_20E3C(M727_PLAYER *player);
u16 fn_1_20EE8(M727_PLAYER *player);
u16 fn_1_20F94(M727_PLAYER *player);
float fn_1_21040(M727_PLAYER *player);
void fn_1_21090(u8 on);
M727_VECTOR *fn_1_210A0(M727_VECTOR *vec, s16 del);
void fn_1_21124(M727_VECTOR *vec, u32 num, u16 *value);
void fn_1_21220(M727_VECTOR *vec, s16 *pos, s32 num, s16 *value);
void fn_1_215D0(u32 seed);
s32 fn_1_21600(void);
s32 fn_1_21628(s32 max);
float fn_1_21684(void);
float fn_1_216AC(float max);
float fn_1_216E4(float min, float max);
void fn_1_21734(void);
#endif
