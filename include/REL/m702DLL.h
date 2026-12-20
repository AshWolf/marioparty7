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

/* minigame_core.cpp: a Hu3D model handle. */
typedef struct M702_MODEL_s {
    s16 id; /* 0x00 */
} M702_MODEL;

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

#endif
