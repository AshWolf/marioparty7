#ifndef M716DLL_H
#define M716DLL_H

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
typedef struct M716_PANINFO_s {
    s32 panMin; /* 0x00 */
    s32 panMax; /* 0x04 */
    float aspect; /* 0x08 */
} M716_PANINFO;

typedef struct M716_VOLINFO_s {
    s32 volMin; /* 0x00 */
    s32 volMax; /* 0x04 */
    float distFar; /* 0x08 */
    float distNear; /* 0x0C */
} M716_VOLINFO;

/* MSL runtime pieces the engine calls. */
typedef struct M716_FILE_s {
    u8 data[0x50];
} M716_FILE;
extern M716_FILE __files[];
#define M716_STDERR (&__files[2])
int fprintf(M716_FILE *file, const char *fmt, ...);
void __msl_assertion_failed(const char *cond, const char *file, int line);
void fn_800F6464(void); /* abort */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, s32 wrapS, s32 wrapT, s32 filter);

/* std::map<u32, ANIMDATA *> (Metrowerks __tree): the parent pointer keeps the colour in
 * bit 0 (set = red). */
typedef struct M716_TREENODE_s {
    struct M716_TREENODE_s *left; /* 0x00 */
    struct M716_TREENODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    u32 key; /* 0x0C */
    void *value; /* 0x10 */
} M716_TREENODE;

typedef struct M716_TREE_s {
    u32 size; /* 0x00 */
    M716_TREENODE *root; /* 0x04: the header node's left */
    u8 comp; /* 0x08: std::less, empty */
    M716_TREENODE *leftmost; /* 0x0C */
} M716_TREE;

typedef struct M716_TREEPAIR_s {
    u32 key;
    void *value;
} M716_TREEPAIR;

/* heap.cpp: first-fit allocator in 32-byte blocks. */
typedef struct M716_MEMBLOCK_s {
    struct M716_MEMBLOCK_s *next; /* 0x00 */
    struct M716_MEMBLOCK_s *prev; /* 0x04 */
    struct M716_MEMBLOCK_s *freeNext; /* 0x08 */
    s32 size; /* 0x0C: negative while in use */
    u8 pad[0x10];
} M716_MEMBLOCK;

typedef struct M716_MEMMAN_s {
    M716_MEMBLOCK *freeList; /* 0x00 */
    M716_MEMBLOCK *first; /* 0x04 */
    s32 freeNum; /* 0x08 */
} M716_MEMMAN;

/* camera.cpp: a look-at camera. */
typedef struct M716_CAMERA_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M716_CAMERA;

/* std::vector<T> as laid out by this MSL. */
typedef struct M716_VECTOR_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    void *data; /* 0x08 */
} M716_VECTOR;

/* camera_ut0.cpp: frames a set of spheres in a camera's view. */
typedef struct M716_FITVIEW_s {
    float w; /* 0x00 */
    float h; /* 0x04 */
    float left; /* 0x08 */
    float right; /* 0x0C */
    float top; /* 0x10 */
    float bottom; /* 0x14 */
    float fov; /* 0x18: radians */
    float alignX; /* 0x1C */
    float alignY; /* 0x20 */
} M716_FITVIEW;

typedef struct M716_FITTARGET_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M716_FITTARGET;

typedef struct M716_CAMFIT_s {
    float dist; /* 0x00 */
    Mtx view; /* 0x04 */
    M716_VECTOR pts; /* 0x34: HuVecF */
    M716_VECTOR rad; /* 0x40: float */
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
} M716_CAMFIT;

/* camera_ut1.cpp: a camera as position and orientation. */
typedef struct M716_CAMQUAT_s {
    HuVecF pos; /* 0x00 */
    Quaternion rot; /* 0x0C */
} M716_CAMQUAT;

/* event.cpp: CEventBroadcaster. Listeners subscribe per channel (std::map<s32,
 * std::set<listener *>>); messages are sent now or queued with a delay in a min-heap. */
typedef struct M716_SET_s {
    u32 size; /* 0x00 */
    M716_TREENODE *root; /* 0x04: the header node's left */
    M716_TREENODE *leftmost; /* 0x08 */
} M716_SET;

typedef struct M716_CHNODE_s {
    struct M716_CHNODE_s *left; /* 0x00 */
    struct M716_CHNODE_s *right; /* 0x04 */
    u32 parentColor; /* 0x08 */
    s32 ch; /* 0x0C */
    M716_SET set; /* 0x10 */
} M716_CHNODE;

typedef struct M716_EVMSG_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
} M716_EVMSG;

typedef struct M716_EVENT_s {
    s32 ch; /* 0x00 */
    s32 p1; /* 0x04 */
    s32 p2; /* 0x08 */
    float time; /* 0x0C */
} M716_EVENT;

typedef struct M716_EVQUEUE_s {
    M716_VECTOR events; /* 0x00: M716_EVENT */
    u8 comp; /* 0x0C */
} M716_EVQUEUE;

typedef struct M716_BROADCASTER_s {
    M716_TREE channels; /* 0x00 */
    M716_EVQUEUE queue; /* 0x10 */
    s32 frame; /* 0x20 */
    float time; /* 0x24 */
} M716_BROADCASTER;

/* An event receiver: vtbl[3] is OnEvent(self, msg). */
typedef struct M716_EVRECV_s {
    void **vtbl;
} M716_EVRECV;

/* An event dispatcher (not in m702): handlers registered by the event's first parameter. */
typedef struct M716_EVHANDLER_s {
    void **vtbl; /* vtbl[2] dtor, vtbl[3] OnEvent(self, msg) */
} M716_EVHANDLER;

typedef struct M716_EVDISPATCH_s {
    M716_EVRECV base; /* 0x00 */
    M716_TREE *handlers; /* 0x04 */
} M716_EVDISPATCH;

typedef struct M716_EVFUNC_s {
    u8 (*func)(M716_EVRECV *recv, M716_EVMSG *msg);
    M716_EVMSG *msg;
} M716_EVFUNC;

typedef struct M716_INSRESULT_s {
    void *node;
    u8 inserted;
} M716_INSRESULT;

/* event.cpp: the channel map's node value: the key and its set of listeners. */
typedef struct M716_CHPAIR_s {
    s32 ch;
    M716_SET set;
} M716_CHPAIR;

/* debug.cpp: a debug camera. */
typedef struct M716_DEBUGCAM_s {
    M716_CAMERA cam; /* 0x00 */
    u8 flag7 : 1; /* 0x24 */
    u8 flag6 : 1;
    u8 flag5 : 1;
} M716_DEBUGCAM;

/* linknode.cpp: intrusive list node. */
typedef struct M716_LINKNODE_s {
    struct M716_LINKNODE_s *prev; /* 0x00 */
    struct M716_LINKNODE_s *next; /* 0x04 */
} M716_LINKNODE;

/* event.cpp: an event listener (a list node with a vtable and an event id). */
typedef struct M716_LISTENER_s {
    M716_LINKNODE node; /* 0x00 */
    void **vtbl; /* 0x08 */
    s32 eventId; /* 0x0C */
} M716_LISTENER;

/* game_object_man.cpp: objects listed by event id, with hooks run before and after them. */
typedef struct M716_GOBJMAN_s {
    M716_TREE lists; /* 0x00: map<s32, M716_LINKNODE *> */
    M716_TREE pre; /* 0x10: map<s32, void (*)(void)> */
    M716_TREE post; /* 0x20: map<s32, void (*)(void)> */
} M716_GOBJMAN;

/* minigame_core.cpp: the minigame's main object (the main object). vtbl[3] sets up the
 * minigame with its object manager, vtbl[4] updates it, vtbl[5] runs as it exits. */
typedef struct M716_MGCORE_s {
    void **vtbl; /* 0x00 */
    s32 players[8]; /* 0x04 */
    s32 retVal; /* 0x24 */
    s32 gmesId; /* 0x28 */
    s32 timer; /* 0x2C */
} M716_MGCORE;

/* mt19937.cpp: Mersenne Twister state. */
typedef struct M716_MT_s {
    u32 mt[624]; /* 0x000 */
    u32 index; /* 0x9C0 */
} M716_MT;

/* sphere.cpp (math.c): a sphere. */
typedef struct M716_SPHERE_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M716_SPHERE;

/* The SDK semaphore (no Dolphin header here declares it). */
typedef struct M716_OSSEM_s {
    s32 count;
    OSThreadQueue queue;
} OSSemaphore;
void OSInitSemaphore(OSSemaphore *sem, s32 count);
s32 OSWaitSemaphore(OSSemaphore *sem);
s32 OSSignalSemaphore(OSSemaphore *sem);

/* thread.cpp: an OS thread with its own stack, filled with 0xDEADBABE to measure use. */
typedef struct M716_OSTHREAD_s {
    OSThread thread; /* 0x000 */
    u32 *stack; /* 0x318: allocated here, or NULL */
} M716_OSTHREAD;

/* thread.cpp: CThread, a coroutine. vtbl[3](self, value) is the thread body. Resume runs it
 * until it yields; both pass a value across. */
typedef struct M716_THREAD_s {
    void **vtbl; /* 0x000 */
    u32 pad4; /* 0x004 */
    M716_OSTHREAD os; /* 0x008 */
    OSSemaphore sem; /* 0x328 */
    s32 value; /* 0x334 */
} M716_THREAD;

/* timer.cpp: a minigame timer. */
typedef struct M716_TIMER_s {
    MGTIMER *timer; /* 0x00 */
} M716_TIMER;

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M716_MODEL_s {
    s16 id; /* 0x00 */
} M716_MODEL;

/* A motion loaded for a model, by data number. */
typedef struct M716_MOTENT_s {
    u32 dataNum; /* 0x00 */
    s16 motId; /* 0x04 */
} M716_MOTENT;

/* A model with the joint motions loaded for it (vector of M716_MOTENT at 0x4). */
typedef struct M716_MOTMODEL_s {
    M716_MODEL model; /* 0x00 */
    M716_VECTOR mots; /* 0x04 */
} M716_MOTMODEL;

/* game_object.cpp: a model drawn by its own hook. */
typedef struct M716_HOOKOBJ_s {
    M716_MODEL model; /* 0x00 */
    void **vtbl; /* 0x04 */
} M716_HOOKOBJ;

/* An object with a transform at 0x18 (minigame_core's a helper applies it to a model). */
typedef struct M716_XFORMOBJ_s {
    u8 pad[0x18];
    HuVecF pos; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF scale; /* 0x30 */
} M716_XFORMOBJ;

/* chara_motion.cpp: a camera motion played on a Hu3D camera. */
typedef struct M716_CAMMOTION_s {
    M716_MODEL model; /* 0x00 */
    M716_LISTENER listener; /* 0x04 */
    void **vtbl; /* 0x14 */
    s16 motion; /* 0x18 */
} M716_CAMMOTION;

typedef struct M716_CHARMOT_s {
    u32 dataNum;
    s16 motId;
} M716_CHARMOT;

/* chara_motion.cpp: a character model with its motions by data number. */
typedef struct M716_CHARMODEL_s {
    M716_MODEL model; /* 0x00 */
    s32 charNo; /* 0x04 */
    M716_VECTOR motions; /* 0x08: M716_CHARMOT */
} M716_CHARMODEL;

/* A player: index into GwPlayerConf, and the character model. */
typedef struct M716_PLAYER_s {
    s32 playerNo; /* 0x00 */
    M716_CHARMODEL chr; /* 0x04 */
} M716_PLAYER;

typedef struct M716_CHARMOTFUNC_s {
    void (*func)(s16 charNo, unsigned int motId);
    s16 charNo;
} M716_CHARMOTFUNC;

/* __register_global_object chain entry. */
typedef struct M716_DTORLINK_s {
    struct M716_DTORLINK_s *next;
    void (*dtor)(void *obj, s32 del);
    void *obj;
} M716_DTORLINK;

/* scorebox.cpp (not in m702): a score box sprite group that stays inside its bounds. */
typedef struct M716_SCOREBOX_s {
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
} M716_SCOREBOX;
HU3D_CAMERA *fn_1_CFA0(u16 mask);
M716_PANINFO *fn_1_D004(u16 mask);
float fn_1_D068(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M716_PANINFO *info);
s32 fn_1_D1BC(float dist);
s16 fn_1_D2B0(HuVecF *screen, M716_PANINFO *info);
s32 fn_1_D3A0(s32 seNo);
void fn_1_D3C8(s32 seNo);
void fn_1_D3F0(s32 volMin, s32 volMax, float distNear, float distFar);
void fn_1_D41C(void);
void fn_1_D420(u16 mask, s32 panMin, s32 panMax, float aspect);
void fn_1_D480(s32 layout);
s32 fn_1_D8A8(u16 camMask, HuVecF *pos);
s16 fn_1_DA2C(u16 mask, HuVecF *pos);
void fn_1_DCC4(u16 mask, HuVecF *pos, s32 *vol, s32 *pan);
s32 fn_1_E0A4(u16 mask, s32 seId, HuVecF *pos);
void fn_1_E364(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s32 fn_1_E62C(u16 mask, s32 seId, HuVecF *pos);
void fn_1_EA24(u16 mask, s32 seId, HuVecF *pos, u16 delay);
s16 fn_1_EE24(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_F0F4(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_F3B4(u16 mask, s32 seNo, HuVecF *pos);
void fn_1_F554(u16 mask, s32 charNo, HuVecF *pos);
void fn_1_F6EC(u16 mask, s32 charNo, HuVecF *pos);
BOOL fn_1_FB38(s32 seNo, s16 pitch);
M716_TREE *fn_1_FB70(void);
M716_TREE *fn_1_FBF0(M716_TREE *tree, s16 del);
void fn_1_FC74(void);
ANIMDATA *fn_1_FD10(u32 dataNum);
M716_TREE *fn_1_FDD0(void);
void fn_1_FE50(void);
void fn_1_FEEC(u32 *dataNum, s32 num);
ANIMDATA *fn_1_FFDC(u32 dataNum);
void fn_1_100B8(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT);
M716_TREE *fn_1_10200(M716_TREE *tree, s16 del);
M716_TREEPAIR *fn_1_1027C(M716_TREE *tree, u32 *key);
void fn_1_103A4(M716_TREENODE **result, M716_TREE *tree, u32 *key);
void fn_1_104B0(M716_TREE *tree, M716_TREENODE *node);
void *fn_1_10910(M716_TREE *tree);
void *fn_1_10918(M716_TREE *tree);
M716_TREE *fn_1_1091C(M716_TREE *tree, u8 *comp, u8 *alloc);
M716_TREENODE *fn_1_1095C(M716_TREE *tree, M716_TREENODE *parent, u8 left, u8 leftmost, M716_TREEPAIR *pair);
void fn_1_10AC4(M716_TREENODE *x, M716_TREENODE *root);
void fn_1_10F04(M716_TREENODE *x, M716_TREENODE **root);
void fn_1_10FCC(M716_TREENODE *x, M716_TREENODE **root);
M716_TREE *fn_1_11094(M716_TREE *tree, s16 del);
void fn_1_110F0(void *alloc);
void fn_1_110F4(M716_TREE *tree);
void fn_1_110F8(void *alloc, M716_TREENODE *node, s32 num);
void fn_1_11120(void *alloc, void *pair);
void *fn_1_11124(s32 size);
void fn_1_111A8(void);
asm s32 fn_1_11274(register void *ptmf);
asm s32 fn_1_112A4(register void *a, register void *b);
asm void fn_1_112E0(void);
asm void fn_1_11314(void);
asm void fn_1_11348(void);
asm void fn_1_11370(void);
asm void *fn_1_11398(register s32 offset, register void *src, register void *dst);
void *fn_1_113BC(u32 size);
void *fn_1_1143C(u32 size);
void fn_1_114BC(void *ptr);
void fn_1_11520(void *ptr);
void *fn_1_11584(M716_MEMMAN *man, M716_MEMBLOCK *block, s32 size);
M716_MEMMAN *fn_1_11618(void *buf, s32 size);
void fn_1_11668(M716_MEMMAN *man, void *ptr);
void fn_1_1174C(M716_MEMMAN *man, M716_MEMBLOCK *block);
void fn_1_11790(M716_MEMMAN *man, void *start, s32 size);
void *fn_1_11808(M716_MEMMAN *man, u32 size);
M716_MEMBLOCK *fn_1_11870(M716_MEMMAN *man, u32 size);
void fn_1_118C8(M716_CAMERA *cam, float pitch, float yaw);
void fn_1_1198C(M716_CAMERA *cam, float pitch);
void fn_1_11BE4(M716_CAMERA *cam, float roll);
void fn_1_11C50(M716_CAMERA *cam);
void fn_1_11CAC(M716_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);
void fn_1_11D54(M716_CAMERA *cam, Mtx out);
void fn_1_11DA8(M716_CAMERA *cam, HuVecF *ofs);
void fn_1_11E10(M716_CAMERA *cam, HuVecF *ofs);
void fn_1_11E64(M716_CAMERA *cam);
void fn_1_11EF8(M716_CAMERA *cam, HuVecF *pos);
void fn_1_11F64(M716_CAMERA *cam, HuVecF *a, HuVecF *b, float t);
void fn_1_1201C(M716_CAMERA *cam, u16 bit);
void fn_1_1205C(M716_CAMERA *cam, u16 bit);
void fn_1_1209C(M716_CAMERA *cam);
float fn_1_120D4(M716_CAMERA *cam, M716_FITVIEW *view, M716_VECTOR *targets);
M716_CAMFIT *fn_1_121A0(M716_CAMFIT *fit, s16 del);
M716_VECTOR *fn_1_1226C(M716_VECTOR *vec, s16 del);
M716_VECTOR *fn_1_12300(M716_VECTOR *vec, s16 del);
float fn_1_1238C(M716_CAMERA *cam, M716_FITVIEW *view, M716_FITTARGET *target);
M716_VECTOR *fn_1_124C8(M716_VECTOR *vec, s16 del);
M716_VECTOR *fn_1_1255C(M716_VECTOR *vec, s16 del);
void fn_1_125E8(M716_CAMFIT *fit, M716_CAMERA *cam, M716_FITVIEW *view, M716_VECTOR *targets);
s32 fn_1_12678(M716_CAMFIT *fit, M716_CAMERA *cam, M716_VECTOR *targets);
void fn_1_12840(M716_CAMFIT *fit, M716_FITVIEW *view);
void fn_1_129E0(M716_CAMFIT *fit);
void fn_1_12CB8(M716_CAMFIT *fit);
void fn_1_12D8C(M716_CAMFIT *fit, M716_FITVIEW *view);
void fn_1_1309C(M716_CAMFIT *fit, M716_CAMERA *cam);
void fn_1_13164(M716_FITVIEW *view);
void fn_1_131F8(M716_FITVIEW *view, u16 bit);
void fn_1_13270(M716_FITVIEW *view, u16 bit);
M716_VECTOR *fn_1_132C8(M716_VECTOR *vec, s16 del);
M716_VECTOR *fn_1_13328(M716_VECTOR *vec, s16 del);
void fn_1_13380(M716_VECTOR *vec, s32 num, void *value);
void fn_1_13478(M716_VECTOR *vec, u32 num);
void fn_1_135AC(M716_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void fn_1_13BA0(M716_VECTOR *vec, u32 num);
void fn_1_13DC4(M716_VECTOR *vec);
void *fn_1_13E20(M716_VECTOR *vec, s16 del);
M716_CAMMOTION *fn_1_13EC4(M716_CAMMOTION *cam, u32 dataNum, u16 camBit);
M716_CAMMOTION *fn_1_13F5C(M716_CAMMOTION *cam, s16 del);
void fn_1_13FEC(M716_CAMMOTION *cam, u16 camBit);
void fn_1_14078(M716_CAMMOTION *cam, u16 camBit);
void fn_1_140D4(M716_CAMMOTION *cam);
u8 fn_1_14128(M716_CAMMOTION *cam);
float fn_1_1415C(M716_CAMMOTION *cam);
void fn_1_141D4(M716_CAMMOTION *cam);
void fn_1_14234(M716_LISTENER *listener);
M716_CAMMOTION *fn_1_1423C(M716_LISTENER *listener, s16 del);
M716_MODEL *fn_1_14244(M716_MODEL *model, s16 del);
M716_CHARMODEL *fn_1_1429C(M716_CHARMODEL *chr, s32 charNo, s32 type);
M716_VECTOR *fn_1_14328(M716_VECTOR *vec, s16 del);
M716_VECTOR *fn_1_14388(M716_VECTOR *vec, s16 del);
M716_CHARMODEL *fn_1_143E0(M716_CHARMODEL *chr);
M716_CHARMODEL *fn_1_14438(M716_CHARMODEL *chr, s16 del);
void fn_1_1454C(M716_CHARMODEL *chr, s16 id, s32 charNo);
void fn_1_14590(M716_CHARMODEL *chr, u32 dataNum);
void fn_1_14620(M716_CHARMODEL *chr, u32 *dataNum, s32 num);
void fn_1_146D8(M716_CHARMODEL *chr, u32 dataNum, u32 attr);
void fn_1_147A8(M716_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr);
void fn_1_14898(M716_CHARMODEL *chr, u32 dataNum, u16 attr);
void fn_1_148D4(M716_CHARMODEL *chr, float time);
float fn_1_14910(M716_CHARMODEL *chr);
float fn_1_1497C(M716_CHARMODEL *chr);
u8 fn_1_149B0(M716_CHARMODEL *chr);
u32 fn_1_149F4(M716_CHARMODEL *chr);
void fn_1_14A30(M716_CHARMODEL *chr, u32 dataNum);
void fn_1_14A84(M716_CHARMODEL *chr);
void fn_1_14ACC(M716_CHARMODEL *chr);
u8 fn_1_14B14(M716_CHARMOT *entry, u32 dataNum);
s16 fn_1_14B28(M716_CHARMODEL *chr, u32 dataNum);
void fn_1_14CBC(M716_CHARMOT *begin, M716_CHARMOT *end, M716_CHARMOTFUNC *func);
void fn_1_14D34(M716_VECTOR *vec, M716_CHARMOT *pos, s32 num, M716_CHARMOT *value);
void *fn_1_1536C(M716_VECTOR *vec, s16 del);
void fn_1_153F8(M716_VECTOR *vec);
void fn_1_15454(void);
void fn_1_15458(void);
M716_DEBUGCAM *fn_1_1545C(M716_DEBUGCAM *dbg);
void fn_1_154C0(M716_DEBUGCAM *dbg, s32 a, s32 b);
M716_CAMERA *fn_1_154C4(M716_CAMERA *dst, M716_CAMERA *src);
M716_BROADCASTER *fn_1_15524(M716_BROADCASTER *bc);
M716_EVQUEUE *fn_1_155DC(M716_EVQUEUE *queue, s16 del);
M716_EVQUEUE *fn_1_15644(M716_EVQUEUE *queue, s16 del);
M716_VECTOR *fn_1_156A4(M716_VECTOR *vec, s16 del);
M716_TREE *fn_1_156FC(M716_TREE *map, s16 del);
M716_BROADCASTER *fn_1_15780(M716_BROADCASTER *bc, s16 del);
void fn_1_1584C(M716_TREE *map, s32 ch, void *value);
M716_CHPAIR *fn_1_159F8(M716_CHPAIR *pair, s16 del);
M716_CHPAIR *fn_1_15A8C(M716_CHPAIR *pair, s16 del);
void fn_1_15B20(M716_TREE *map, void *value);
void *fn_1_15BB0(void *owner);
void *fn_1_15C84(void *owner, s16 del);
void fn_1_15D88(void);
void fn_1_15E58(M716_BROADCASTER *bc, M716_EVMSG *msg);
u8 fn_1_16020(M716_EVRECV *recv, M716_EVMSG *msg);
void fn_1_16060(M716_EVMSG *msg, float delay);
M716_EVRECV *fn_1_162DC(M716_EVRECV *recv);
M716_EVRECV *fn_1_162F8(M716_EVRECV *recv, s16 del);
void fn_1_163E4(M716_EVRECV *recv, s32 ch);
void fn_1_16438(s32 ch, s32 p1, s32 p2, float delay);
void fn_1_166FC(s32 ch, s32 p1, float delay);
M716_TREE *fn_1_169B4(M716_TREE *map, s16 del);
M716_SET *fn_1_16A30(M716_SET *set, s16 del);
u8 fn_1_16AAC(M716_SET *set, void **value);
void fn_1_16B48(M716_CHNODE **result, M716_TREE *map, s32 *ch);
void fn_1_16C54(M716_TREENODE **it);
void fn_1_16D0C(M716_TREE *map, M716_CHNODE *node);
void *fn_1_174D4(void *tree);
void *fn_1_174DC(void *tree);
void *fn_1_174E0(void *tree);
void *fn_1_174E8(void *tree);
void fn_1_174EC(M716_INSRESULT *result, M716_TREE *map, void *pair);
void *fn_1_17640(M716_TREE *map, u8 *comp, u8 *alloc);
void fn_1_17680(M716_SET *set, M716_TREENODE *node);
void fn_1_17AE0(M716_INSRESULT *result, M716_SET *set, void **value);
M716_SET *fn_1_17C1C(M716_SET *dst, M716_SET *src);
void *fn_1_17D20(M716_SET *set, u8 *comp, u8 *alloc);
void fn_1_17D60(M716_TREENODE **result, M716_SET *set, void **value);
M716_CHNODE *fn_1_17E48(M716_TREE *map, M716_CHNODE *parent, u8 left, u8 leftmost, void *pair);
M716_TREENODE *fn_1_17F88(M716_SET *set, M716_TREENODE *parent, u8 left, u8 leftmost, void **value);
M716_TREENODE *fn_1_180D4(M716_SET *set, M716_TREENODE *src);
void fn_1_187C4(u32 *parentColor, u8 red);
void fn_1_187F0(M716_TREENODE *node, u8 red);
u8 fn_1_1881C(M716_TREENODE *node);
void fn_1_1884C(u32 *parentColor, M716_TREENODE *parent);
void fn_1_18860(M716_SET *set, M716_TREENODE **it);
void fn_1_1899C(M716_TREENODE *z, M716_TREENODE *root);
void *fn_1_1977C(void *pair, s32 ch, M716_SET *set);
M716_SET *fn_1_197D4(M716_SET *set, s16 del);
void *fn_1_19858(void *owner, s16 del);
float fn_1_198B4(float frames);
void fn_1_198CC(void *alloc);
void fn_1_198D0(void *alloc);
void fn_1_198D4(void *alloc);
void fn_1_198D8(void *alloc);
void fn_1_198DC(void *alloc);
void fn_1_198E0(void *alloc, void *ptr);
void fn_1_19908(void *alloc);
void fn_1_1990C(void *alloc, void *ptr);
void fn_1_19934(void *alloc, void *pair);
void fn_1_19960(void *alloc, M716_CHPAIR *dst, M716_CHPAIR *src);
void *fn_1_199B4(M716_CHPAIR *dst, M716_CHPAIR *src);
M716_SET *fn_1_19A00(M716_SET *dst, M716_SET *src);
void fn_1_19A3C(void *alloc, u32 *ptr, u32 *value);
void *fn_1_19A70(void *alloc, u32 num);
void *fn_1_19AD4(M716_VECTOR *vec, s16 del);
void fn_1_19B60(M716_VECTOR *vec);
void fn_1_19BBC(M716_VECTOR *vec, M716_EVENT *first, M716_EVENT *last, u8 *alloc);
void fn_1_19D3C(M716_VECTOR *vec, M716_EVENT *pos, s32 num, M716_EVENT *value);
void fn_1_1A440(M716_EVQUEUE *queue);
void fn_1_1A4C4(M716_EVQUEUE *queue, M716_EVENT *event);
M716_EVQUEUE *fn_1_1A558(M716_EVQUEUE *queue, u8 *comp, M716_VECTOR *src);
void fn_1_1A63C(M716_EVENT *first, M716_EVENT *last, u8 *comp);
void fn_1_1A764(M716_EVENT *first, M716_EVENT *last, u8 *comp);
void fn_1_1A888(M716_EVENT *first, M716_EVENT *last, u8 *comp);
void fn_1_1AA10(M716_EVENT *first, s32 len, s32 hole, M716_EVENT *value, u8 *comp);
void *fn_1_1AAFC(void *a, void *b);
void fn_1_1AB04(char *msg);
M716_EVDISPATCH *fn_1_1AB40(M716_EVDISPATCH *disp, s32 ch);
M716_EVDISPATCH *fn_1_1ABD4(M716_EVDISPATCH *disp, s16 del);
void fn_1_1AD14(M716_EVDISPATCH *disp, M716_EVHANDLER *handler, s32 key);
void fn_1_1AD7C(M716_EVDISPATCH *disp, M716_EVMSG *msg);
M716_TREE **fn_1_1AE24(M716_TREE **owner, s16 del);
M716_TREE *fn_1_1AEC4(M716_TREE *tree, s16 del);
void fn_1_1AF48(void *alloc, M716_TREENODE *node);
void fn_1_1AF70(void *alloc, M716_TREEPAIR *pair);
M716_TREE *fn_1_1AF74(M716_TREE *tree, s16 del);
M716_TREENODE **fn_1_1AFF0(M716_TREENODE **result, M716_TREE *tree, s32 *key);
M716_TREENODE **fn_1_1B088(M716_TREENODE **result, M716_TREE *tree, s32 *key);
void fn_1_1B120(M716_TREE *tree, M716_TREENODE *node);
void *fn_1_1B580(M716_TREE *tree);
void *fn_1_1B588(M716_TREE *tree);
M716_TREENODE **fn_1_1B58C(M716_TREENODE **result, M716_TREE *tree, M716_TREEPAIR *pair);
M716_TREE *fn_1_1B660(M716_TREE *tree, u8 *comp, u8 *alloc);
M716_TREENODE *fn_1_1B6A0(M716_TREE *tree, M716_TREENODE *parent, u8 left, u8 leftmost, M716_TREEPAIR *pair);
void fn_1_1B808(void *alloc);
void fn_1_1B80C(void *alloc);
M716_LISTENER *fn_1_1B810(M716_LISTENER *obj, s32 eventId);
M716_LISTENER *fn_1_1B894(M716_LISTENER *obj, s16 del);
M716_LISTENER *fn_1_1B8EC(M716_LISTENER *obj, s16 del);
M716_GOBJMAN *fn_1_1B958(M716_GOBJMAN *man);
M716_TREE *fn_1_1B9E4(M716_TREE *map, s16 del);
M716_GOBJMAN *fn_1_1BA68(M716_GOBJMAN *man, s16 del);
void fn_1_1BC94(M716_GOBJMAN *man, M716_LISTENER *obj);
void fn_1_1BD7C(M716_LINKNODE *node);
void fn_1_1BDB0(M716_GOBJMAN *man, M716_TREEPAIR *pair);
void fn_1_1BF1C(void);
void fn_1_1C0CC(s32 id, void (*func)(void));
void fn_1_1C1D4(s32 id, void (*func)(void));
M716_LINKNODE *fn_1_1C2DC(s32 id);
s32 fn_1_1C368(s32 id);
void fn_1_1C45C(s32 id, M716_VECTOR *out);
M716_TREE *fn_1_1C58C(M716_TREE *map, s16 del);
M716_TREE *fn_1_1C608(M716_TREE *map, s16 del);
M716_TREE *fn_1_1C68C(M716_TREE *map, s16 del);
void fn_1_1C708(M716_TREENODE **result, M716_TREE *map, s32 *key);
M716_TREEPAIR *fn_1_1C814(M716_TREE *map, s32 *key);
u8 fn_1_1C93C(M716_TREE *map, s32 *key);
void fn_1_1CA80(M716_TREENODE **result, M716_TREE *map, s32 *key);
void fn_1_1CB8C(M716_TREE *map, M716_TREENODE *node);
void *fn_1_1CFEC(void *tree);
void *fn_1_1CFF4(void *tree);
void fn_1_1CFF8(M716_INSRESULT *result, M716_TREE *map, M716_TREEPAIR *pair);
void fn_1_1D14C(M716_TREE *map, u8 *comp, u8 *alloc);
void fn_1_1D18C(M716_TREE *map, M716_TREENODE *node);
void *fn_1_1D5EC(void *tree);
void *fn_1_1D5F4(void *tree);
void fn_1_1D5F8(M716_INSRESULT *result, M716_TREE *map, M716_TREEPAIR *pair);
void fn_1_1D74C(M716_TREE *map, u8 *comp, u8 *alloc);
M716_TREENODE *fn_1_1D78C(M716_TREE *map, M716_TREENODE *parent, u8 left, u8 leftmost, M716_TREEPAIR *pair);
M716_TREENODE *fn_1_1D8F4(M716_TREE *map, M716_TREENODE *parent, u8 left, u8 leftmost, M716_TREEPAIR *pair);
void fn_1_1DA5C(M716_TREE *map, M716_TREENODE **it);
void *fn_1_1DB98(void *obj, s16 del);
void fn_1_1DBF4(M716_LINKNODE *list, void (*func)(M716_LINKNODE *));
M716_LINKNODE *fn_1_1DCE4(M716_LINKNODE *node, s16 del);
void fn_1_1DD3C(void *alloc);
void fn_1_1DD40(void *alloc);
void fn_1_1DD44(void *alloc);
void fn_1_1DD48(void *alloc);
void fn_1_1DD4C(void *alloc, void *ptr);
void fn_1_1DD74(void *alloc);
void fn_1_1DD78(void *alloc, void *ptr);
void fn_1_1DDA0(void *alloc);
void fn_1_1DDA4(M716_LINKNODE *node);
M716_LINKNODE *fn_1_1DDB0(M716_LINKNODE *node, s16 del);
void fn_1_1DE14(M716_LINKNODE *node);
void fn_1_1DE38(M716_LINKNODE *node, M716_LINKNODE *head);
void fn_1_1DE68(M716_LINKNODE *node, M716_LINKNODE *head);
void fn_1_1DE98(M716_LINKNODE *src, M716_LINKNODE *dst);
void fn_1_1DF20(M716_LINKNODE *list, u8 (*comp)(M716_LINKNODE *, M716_LINKNODE *));
M716_LINKNODE *fn_1_1DFD8(u8 (*comp)(M716_LINKNODE *, M716_LINKNODE *), M716_LINKNODE *list);
M716_LINKNODE *fn_1_1E680(M716_LINKNODE **list);
M716_LINKNODE *fn_1_1E6D4(u8 (*comp)(M716_LINKNODE *, M716_LINKNODE *), M716_LINKNODE *a, M716_LINKNODE *b);
M716_MGCORE *fn_1_1E780(M716_MGCORE *core);
M716_MGCORE *fn_1_1E804(M716_MGCORE *core, s16 del);
void fn_1_1E90C(M716_MGCORE *core, s32 objMax, s32 prio);
void fn_1_1E990(M716_MGCORE *core);
void fn_1_1E9F8(void);
void fn_1_1EA0C(OMOBJ *obj);
u8 fn_1_1EAB0(M716_MGCORE *core);
void fn_1_1EB1C(OMOBJ *obj);
void fn_1_1EC18(s32 player);
BOOL fn_1_1EC8C(s32 player);
void fn_1_1ED00(void);
void fn_1_1ED60(void);
BOOL fn_1_1EDC0(void);
void fn_1_1EE3C(void);
void fn_1_1F01C(s32 mes);
void fn_1_1F09C(void);
void fn_1_1F0C8(void);
void fn_1_1F0F4(void);
void fn_1_1F118(void);
void fn_1_1F11C(M716_THREAD *thread);
void fn_1_1F17C(M716_THREAD *thread);
void *fn_1_1F1DC(void *obj, s16 del);
void fn_1_1F238(void);
void fn_1_1F2B8(M716_MGCORE *core);
void fn_1_1F2BC(M716_MODEL *model);
M716_MODEL *fn_1_1F338(M716_MODEL *model, void *data);
M716_MODEL *fn_1_1F3D4(M716_MODEL *model, u32 dataNum);
void fn_1_1F418(M716_MODEL *model, u32 dataNum);
M716_MODEL *fn_1_1F4B8(M716_MODEL *model, HU3D_MODEL_HOOK func);
s32 fn_1_1F554(s32 type);
M716_MODEL *fn_1_1F5C0(M716_MODEL *model, s32 charNo, s32 type);
M716_MODEL *fn_1_1F6D4(M716_MODEL *model, M716_MODEL *src);
M716_MODEL *fn_1_1F784(M716_MODEL *model, M716_MODEL *src);
void fn_1_1F838(M716_MODEL *model, s16 id);
void fn_1_1F880(M716_MODEL *model, u32 attr);
void fn_1_1F8B8(M716_MODEL *model, u32 attr);
u32 fn_1_1F8F0(M716_MODEL *model);
void fn_1_1F924(M716_MODEL *model, M716_XFORMOBJ *obj);
void fn_1_1F9A0(M716_MODEL *model, HuVecF *pos);
void fn_1_1F9E8(M716_MODEL *model, HuVecF *pos);
void fn_1_1FA30(M716_MODEL *model, HuVecF *rot);
void fn_1_1FA78(M716_MODEL *model, HuVecF *rot);
void fn_1_1FAC0(M716_MODEL *model, float rotY);
float fn_1_1FB10(M716_MODEL *model);
void fn_1_1FB4C(M716_MODEL *model, HuVecF *scale);
void fn_1_1FB94(M716_MODEL *model, float scale);
void fn_1_1FBDC(M716_MODEL *model, float tpLvl);
void fn_1_1FC14(M716_MODEL *model, s16 layer);
void fn_1_1FC4C(M716_MODEL *model, u16 camBit);
u8 fn_1_1FC84(M716_MODEL *model, u16 camBit);
s16 fn_1_1FCD0(M716_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color);
void fn_1_1FD38(M716_MODEL *model, u8 dynamic);
void fn_1_1FD7C(M716_MODEL *model, HuVecF *amb);
void fn_1_1FDC0(M716_MODEL *model, void *hookData);
MtxPtr fn_1_1FDE0(M716_MODEL *model);
void fn_1_1FE00(M716_MODEL *model, Mtx mtx);
void fn_1_1FE68(M716_MODEL *model, char *objName, Mtx mtx);
HSF_OBJECT *fn_1_1FEAC(M716_MODEL *model, char *objName);
void fn_1_1FEF8(M716_MODEL *model, M716_VECTOR *out);
void fn_1_1FFA4(M716_MODEL *model, M716_VECTOR *out, char *exclude);
M716_VECTOR *fn_1_2003C(M716_VECTOR *vec, s16 del);
M716_VECTOR *fn_1_200D0(M716_VECTOR *vec, s16 del);
void fn_1_2015C(M716_MODEL *model, M716_VECTOR *out, M716_VECTOR *exclude);
void fn_1_202D8(M716_MODEL *model);
void fn_1_20308(M716_MODEL *model, char *objName);
void fn_1_2036C(M716_MODEL *model, char *objName);
void fn_1_203D0(M716_MODEL *model);
void fn_1_20400(M716_MODEL *model);
void fn_1_20430(M716_MODEL *model, char *objName);
void fn_1_20468(M716_MODEL *model);
void fn_1_20498(M716_MODEL *model, char *objName);
void fn_1_204FC(M716_MODEL *model, char *objName);
void fn_1_2055C(M716_MODEL *model, char *objName);
void fn_1_205BC(M716_MODEL *model, char *objName);
void fn_1_20650(M716_MODEL *model, char *objName);
void fn_1_206E4(M716_MODEL *model, char *objName, HuVecF *pos);
void fn_1_20734(M716_MODEL *model, float time);
void fn_1_2076C(M716_MODEL *model, float time);
void fn_1_207A4(M716_MODEL *model, float time);
void fn_1_207DC(M716_MODEL *model, float start, float end);
float fn_1_20854(M716_MODEL *model);
float fn_1_208D8(M716_MODEL *model);
float fn_1_2090C(M716_MODEL *model);
float fn_1_20940(M716_MODEL *model);
float fn_1_20974(M716_MODEL *model);
float fn_1_209A8(M716_MODEL *model);
void fn_1_209DC(M716_MODEL *model, float speed, u8 perSecond);
void fn_1_20AE4(M716_MODEL *model, float speed, u8 perSecond);
BOOL fn_1_20B84(M716_MODEL *model);
u8 fn_1_20BEC(M716_MODEL *model);
u8 fn_1_20D14(M716_MODEL *model);
void fn_1_20D58(M716_MODEL *model);
void fn_1_20D88(M716_MODEL *model);
void fn_1_20DB8(M716_MODEL *model, char *objName, u32 attr);
void fn_1_20DF8(M716_MODEL *model, char *objName, s16 hookId);
void fn_1_20E38(M716_MODEL *model);
void fn_1_20E68(M716_MODEL *model, char *objName, s16 id);
void fn_1_20EBC(void);
void fn_1_20ED0(void);
char **fn_1_20EE4(M716_VECTOR *vec, char **pos);
M716_MOTMODEL *fn_1_20F74(M716_MOTMODEL *mm, u32 dataNum);
M716_VECTOR *fn_1_20FE0(M716_VECTOR *vec, s16 del);
M716_VECTOR *fn_1_21040(M716_VECTOR *vec, s16 del);
M716_MOTMODEL *fn_1_21098(M716_MOTMODEL *mm, M716_MODEL *src);
M716_MOTMODEL *fn_1_21104(M716_MOTMODEL *mm, s16 del);
void fn_1_21190(M716_MOTMODEL *mm, u32 dataNum);
void fn_1_2122C(M716_MOTMODEL *mm, u32 *list, s32 num);
void fn_1_212F0(M716_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_213E4(M716_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr);
void fn_1_214F8(M716_MOTMODEL *mm, u32 dataNum);
void fn_1_21570(M716_MOTMODEL *mm, u32 dataNum, u32 attr);
void fn_1_21640(M716_MOTMODEL *mm, u32 dataNum, u16 attr);
u8 fn_1_2167C(M716_MOTMODEL *mm);
u8 fn_1_216C0(M716_MOTENT *ent, u32 dataNum);
s16 fn_1_216D4(M716_MOTMODEL *mm, u32 dataNum);
void fn_1_21850(M716_VECTOR *vec, M716_MOTENT *pos, u32 num, M716_MOTENT *value);
void *fn_1_21E88(M716_VECTOR *vec, s16 del);
void fn_1_21F14(M716_VECTOR *vec);
void fn_1_21F70(M716_MT *mt, u32 seed);
void fn_1_21FE4(M716_MT *mt, u32 *key, u32 keyLen);
u32 fn_1_221A8(M716_MT *mt);
s32 fn_1_22334(M716_MT *mt);
float fn_1_224CC(M716_MT *mt);
float fn_1_22690(M716_MT *mt);
float fn_1_22854(M716_MT *mt);
double fn_1_22A28(M716_MT *mt);
float fn_1_22DA0(M716_MT *mt);
M716_PLAYER *fn_1_22F70(M716_PLAYER *player, s32 playerNo, s32 type);
M716_PLAYER *fn_1_22FD8(M716_PLAYER *player, s16 del);
void fn_1_23030(M716_PLAYER *player, s32 playerNo);
s32 fn_1_23038(M716_PLAYER *player);
s16 fn_1_230A0(M716_PLAYER *player);
s16 fn_1_230BC(M716_PLAYER *player);
u8 fn_1_230D8(M716_PLAYER *player);
s16 fn_1_23104(M716_PLAYER *player);
void fn_1_23120(M716_PLAYER *player, s32 kind, s16 time);
BOOL fn_1_231F0(void);
u16 fn_1_233A8(M716_PLAYER *player);
u16 fn_1_23458(M716_PLAYER *player);
u16 fn_1_23508(M716_PLAYER *player);
float fn_1_235B8(M716_PLAYER *player);
float fn_1_23680(M716_PLAYER *player);
float fn_1_23748(M716_PLAYER *player);
float fn_1_23810(M716_PLAYER *player);
float fn_1_238D8(M716_PLAYER *player);
float fn_1_239A0(M716_PLAYER *player);
u8 fn_1_23A68(M716_PLAYER *player);
u8 fn_1_23B14(M716_PLAYER *player);
u8 fn_1_23BC0(M716_PLAYER *player);
u16 fn_1_23C6C(M716_PLAYER *player);
u16 fn_1_23D18(M716_PLAYER *player);
float fn_1_23DC4(M716_PLAYER *player);
void fn_1_23E14(u8 on);
void fn_1_23E24(M716_VECTOR *vec, u32 num, u16 *value);
void fn_1_23F20(u32 seed);
s32 fn_1_23F50(void);
s32 fn_1_23F78(s32 max);
float fn_1_23FD4(void);
float fn_1_23FFC(float max);
float fn_1_24034(float min, float max);
void fn_1_24084(void);
void fn_1_24B98(void);
s32 fn_1_24B9C(void);
M716_THREAD *fn_1_24BC0(M716_THREAD *th, u32 stackSize);
M716_THREAD *fn_1_24C3C(M716_THREAD *th, s16 del);
u8 fn_1_24CA0(M716_THREAD *th);
s32 fn_1_24CE8(M716_THREAD *th, s32 value);
s32 fn_1_24D6C(M716_THREAD *th, s32 value);
void *fn_1_24DCC(void *arg);
M716_OSTHREAD *fn_1_24E28(M716_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr);
M716_OSTHREAD *fn_1_24EB0(M716_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr);
void fn_1_24F2C(M716_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr);
M716_OSTHREAD *fn_1_24FF0(M716_OSTHREAD *th, s16 del);
u32 fn_1_25108(M716_OSTHREAD *th);
BOOL fn_1_251A8(u32 *stack, s32 mode);
void fn_1_2521C(u32 *stack, u32 words);
/* ---- The game (game.c) ---- */

double fn_1_2420(double sec);
s32 fn_1_2434(s32 sec);
void fn_1_1518(M716_VECTOR *vec, u32 *pos, s32 num, u32 *value);
void fn_1_6B38(M716_VECTOR *vec, s16 *pos, s32 num, s16 *value);

#endif
