#include "REL/m741DLL.h"
#include "REL/m741DLL_vec.h"
#include "game/mg/score.h"

/* m741: game.c. Two racers (M741_RACER, lbl_1_bss_2C[2]), each a team of two players, race
   to fill a progress meter; the stage has five drifting clouds (kumo01-05). */

#define M741_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)

/* Virtual deleting destructor (vtbl[2] of a listener-based object, vtable at 0x8). */
#define M741_VDEL(obj, del) ((void *(*)(void *, s16))((M741_LISTENER *)(obj))->vtbl[2])((obj), (del))

void __construct_array(void *block, void *ctor, void *dtor, u32 size, u32 num);
void __destroy_arr(void *block, void *dtor, u32 size, u32 num);

/* A state: its name and update, enter and leave handlers. */
typedef struct M741_STATEDEF_s {
    char *name; /* 0x00 */
    M741_PTMF update; /* 0x04 */
    M741_PTMF enter; /* 0x10 */
    M741_PTMF leave; /* 0x1C */
} M741_STATEDEF;

typedef struct M741_STATEPAIR_s {
    s32 key;
    M741_STATEDEF def;
} M741_STATEPAIR;

/* A state machine: map<s32, M741_STATEDEF>, the current state and the object it drives. */
typedef struct M741_SM_s {
    void *owner; /* 0x00 */
    s32 cur; /* 0x04: -1 before the first change */
    M741_TREE map; /* 0x08 */
} M741_SM;

#define M741_TREE_PARENT(node) ((M741_TREENODE *)((node)->parentColor & ~1))
#define M741_TREE_RED(node) ((node)->parentColor & 1)
#define M741_TREE_END(tree) ((M741_TREENODE *)&(tree)->root)
#define M741_SET_PARENT(node, parent) ((node)->parentColor = (u32)(parent) | ((node)->parentColor & 1))

/* The stage (0x20): five models and the five cloud objects of the last one. */
typedef struct M741_STAGE_s {
    M741_MODEL models[5]; /* 0x00: 0x770000, 0x770001 (twice), 0x770002, 0x770003 */
    HSF_OBJECT *clouds[5]; /* 0x0C: kumo01-05 of models[4] */
} M741_STAGE;

/* The minigame (vtbl: lbl_1_data_30). */
typedef struct M741_GAME_s {
    M741_MGCORE core; /* 0x000 */
    M741_THREAD thread; /* 0x030 */
    M741_EVRECV recv; /* 0x368 */
    M741_EASE ease[2]; /* 0x36C: the window models' animation time per team */
    float next[2]; /* 0x394: the next 500-point step per team */
    M741_STAGE *stage; /* 0x39C */
    M741_TIMER timer; /* 0x3A0 */
} M741_GAME;



void fn_1_AB80(s32 *first, s32 *last);

/* Player numbers sorted by group (team), as m727. */
static inline void M741_GroupOrder(s32 *order, s32 num)
{
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < num; i++) {
        order[i] = i | (GwPlayerConf[i].grpNo << 16);
    }
    fn_1_AB80(order, order + num);
    for (j = 0; j < num; j++) {
        order[j] &= 7;
    }
    for (k = 0; k < num; k++) { }
}

/* bind2nd(less<s32>(), *pivot) and its negation for the partitions. */
typedef struct M741_PIVOT_s {
    u8 op;
    s32 *pivot;
} M741_PIVOT;

#define M741_LESS(x, pred) ((x) < *(pred)->pivot)
#define M741_NOTGREATER(x, pred) (!(*(pred)->pivot < (x)))

extern s32 lbl_1_bss_C0;
extern s8 lbl_1_bss_C4;

#define M741_RacerProgress(racer) ((racer)->progress)

static inline void *M741_VecData(M741_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M741_VecFree(M741_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_10E5C(data);
}

static inline void M741_VecInit(M741_VECTOR *vec)
{
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
}

/* 3t^2 - 2t^3 */
static inline float M741_Smooth(float t)
{
    float t2 = t * t;
    float t3 = t2 * t;
    return 3.0f * t2 - 2.0f * t3;
}

/* The camera holder (0xDC, lbl_1_bss_6C; vtbl lbl_1_data_88): a state PTMF, the two
   players' cameras (1 and 2) and a debug camera. */
typedef struct M741_CAMHOLD_s {
    M741_LISTENER listener; /* 0x00 */
    M741_PTMF state; /* 0x10 */
    M741_CAMERA cam[2]; /* 0x1C: cameras 1 and 2 */
    M741_CAMERA cam3; /* 0x64 */
    M741_DEBUGCAM dbg; /* 0x88 */
    M741_EASE ease[2]; /* 0xB0: the fade-in (scale 642 to 320) and the turn from the pose */
    s32 step; /* 0xD8 */
} M741_CAMHOLD;

extern M741_CAMHOLD *lbl_1_bss_6C;

/* A team member (0x84; event id 2, vtbls lbl_1_data_D4): runs in from the side, jumps onto
   its spot at goal and turns to face the camera. */
typedef struct M741_RUNNER_s {
    M741_PLAYER player; /* 0x00 */
    M741_LISTENER listener; /* 0x18 */
    s32 step; /* 0x28: -1 once in place */
    u8 side; /* 0x2C */
    float rotY; /* 0x30 */
    float turnTo; /* 0x34 */
    M741_TAGPT tag; /* 0x38: the shadow tag, its position is the runner's */
    HuVecF vel; /* 0x54 */
    HuVecF goal; /* 0x60 */
    M741_EASE ease; /* 0x6C: z offset, -100 to 0 once in place */
    void **vtbl; /* 0x80 */
} M741_RUNNER;

/* std::deque<T> (0x1C): elements in blocks of blockSize bytes; map is a __cdeque of block
   pointers (a circular buffer), start the index of the first element. */
typedef struct M741_BLOCKMAP_s {
    u32 cap; /* 0x00 */
    u32 size; /* 0x04 */
    u32 head; /* 0x08 */
    void **data; /* 0x0C */
} M741_BLOCKMAP;

typedef struct M741_CDEQUE_s {
    u32 blockSize; /* 0x00: 0x80 */
    M741_BLOCKMAP map; /* 0x04 */
    u32 start; /* 0x14 */
    u32 size; /* 0x18 */
} M741_CDEQUE;

/* A team (0x158; event id 1, vtbl lbl_1_data_C4): its two runners, the team's machine
   (karada1 with the cart models) and the progress it makes. */
typedef struct M741_RACER_s {
    M741_LISTENER listener; /* 0x00 */
    s32 unk10; /* 0x10 */
    s32 state; /* 0x14: 0 intro, 1 racing, 2 lost */
    HuVecF pos; /* 0x18 */
    s32 cam; /* 0x24: camera 1 or 2 is team 0 or 1 */
    float meter; /* 0x28: the machine's height on the meter */
    float progress; /* 0x2C: the meter as last scored */
    float meterVel; /* 0x30: when falling */
    float target; /* 0x34: where the meter is heading */
    s32 pedalTurns; /* 0x38 */
    u8 unk3C; /* 0x3C */
    u8 unk3D; /* 0x3D */
    u8 done; /* 0x3E: time is up */
    s32 step; /* 0x40: intro steps */
    float pedalSpeed; /* 0x44: the pedal motion's speed */
    float rate; /* 0x48: pedalling rate, 0 to 1 */
    s32 comWait[2]; /* 0x4C: frames to the computer's next press per player */
    M741_MOTMODEL body; /* 0x54: 0x770004, karada1 */
    M741_MODEL models[3]; /* 0x64: 0x770017, 0x770018, 0x770007 */
    M741_RUNNER *runners[2]; /* 0x6C */
    s32 playerNo[2]; /* 0x74 */
    M741_EASE ease; /* 0x7C */
    s32 moving; /* 0x90 */
    M741_EASE eases[2]; /* 0x94 */
    M741_EASE ease2; /* 0xBC */
    struct M741_STREAM_s *smoke; /* 0xD0: smoke when the team loses */
    M741_MOTMODEL mm; /* 0xD4: 0x770010 */
    M741_CDEQUE deques[2]; /* 0xE4 */
    M741_TAGPT tags[2]; /* 0x11C */
    void *unk154; /* 0x154 */
} M741_RACER;
extern const u32 lbl_1_rodata_2C[4][2];
extern const M741_CAMQUAT lbl_1_rodata_D0;
extern const M741_CAMQUAT lbl_1_rodata_108;
extern const u32 lbl_1_rodata_2E8;

extern s32 lbl_1_bss_0;
extern s32 lbl_1_bss_4;
extern s32 lbl_1_bss_8;
extern M741_SHADOW *lbl_1_bss_24;
extern float lbl_1_bss_28;
extern M741_RACER *lbl_1_bss_2C[2];
extern M741_MOTMODEL *lbl_1_bss_34[4];
extern M741_MOTMODEL *lbl_1_bss_44[4];
extern s32 lbl_1_bss_54;
extern s32 lbl_1_bss_58[4];

/* A burst of sparks (0x1C; event id 16, vtbl lbl_1_data_1B0): 32 particles thrown out in a
   ring that slow, rise and fade; it deletes itself once they are gone. */
typedef struct M741_SPARKS_s {
    M741_LISTENER listener; /* 0x00 */
    M741_PARTICLES particles; /* 0x10 */
} M741_SPARKS;

/* A stream of smoke puffs (0x2C): 96 particles that rise from pos along dir at speed,
   grow, then fade; the losing team's machine smokes. */
typedef struct M741_STREAM_s {
    HuVecF pos; /* 0x00 */
    HuVecF dir; /* 0x0C */
    float speed; /* 0x18 */
    M741_PARTICLES particles; /* 0x1C */
    float rise; /* 0x28 */
} M741_STREAM;

#define M741_DIR M741_STREAM

extern const HuVecF lbl_1_rodata_310[7];
extern const GXColor lbl_1_rodata_38C;
extern const float lbl_1_rodata_3B8[19];

/* A puff starts at pos: fade rate 3-10, thrown along dir with some sideways spread, a
   random size and spin. */
static inline void M741_PuffReset(M741_STREAM *stream, HU3D_PARTICLE_DATA *d)
{
    HuVecF r;
    HuVecF ofs;
    float speed;
    float a;
    float b;
    float c;
    float dot;

    d->time = 0;
    d->parManId = (fn_1_2459C() & 7) + 3;
    speed = stream->speed * 1.6666666666666667;
    PSVECScale(&stream->dir, &d->accel, speed);
    a = fn_1_24680(-1.0f, 1.0f);
    b = fn_1_24680(-1.0f, 1.0f);
    c = fn_1_24680(-1.0f, 1.0f);
    r.x = c;
    r.y = b;
    r.z = a;
    dot = PSVECDotProduct(&stream->dir, &r);
    PSVECScale(&stream->dir, &ofs, -dot);
    PSVECAdd(&ofs, &d->accel, &d->accel);
    d->pos = stream->pos;
    d->scale = 100.0f * (0.3f * fn_1_24680(0.5f, 1.0f));
    d->zRot = fn_1_24680(-3.1415927f, 3.1415927f);
}
extern s32 lbl_1_bss_18;
extern s32 lbl_1_bss_1C;
extern s32 lbl_1_bss_20;
extern float lbl_1_bss_B8;
extern float lbl_1_bss_BC;
extern s32 lbl_1_bss_78;
extern s32 lbl_1_bss_7C;
extern s32 lbl_1_bss_80;
extern M741_DTORLINK lbl_1_bss_88;
extern M741_SCOREBOX *lbl_1_bss_94;
extern M741_DTORLINK lbl_1_bss_98;
extern M741_SCOREBOX *lbl_1_bss_A4;
extern u8 lbl_1_bss_A8;
extern MGSCORE *lbl_1_bss_AC[2];

void **fn_1_6FB0(M741_BLOCKMAP *map, u32 i);

/* An iterator over the block map (12 bytes). */
typedef struct M741_MAPITER_s {
    M741_BLOCKMAP *map; /* 0x00 */
    u32 idx; /* 0x04 */
    void **ptr; /* 0x08 */
} M741_MAPITER;

/* An iterator over the deque's elements (0x18). */
typedef struct M741_DQITER_s {
    M741_BLOCKMAP *map; /* 0x00 */
    u32 block; /* 0x04 */
    void **slot; /* 0x08 */
    float *cur; /* 0x0C */
    float *end; /* 0x10: end of the current block */
    u32 index; /* 0x14 */
} M741_DQITER;

static inline void **M741_MapPtr(M741_BLOCKMAP *map, u32 i)
{
    u32 j = map->head + i;
    if (j < map->cap) {
        return map->data + j;
    }
    return map->data + (j - map->cap);
}

static inline M741_MAPITER M741_MapBegin(M741_BLOCKMAP *map)
{
    M741_MAPITER it;
    it.map = map;
    it.idx = 0;
    it.ptr = map->data + map->head;
    return it;
}

static inline M741_MAPITER M741_MapEnd(M741_BLOCKMAP *map)
{
    M741_MAPITER it;
    it.map = map;
    it.idx = map->size;
    it.ptr = M741_MapPtr(map, map->size);
    return it;
}

static inline void M741_MapInc(M741_MAPITER *it)
{
    it->idx++;
    it->ptr++;
    if (it->ptr == it->map->data + it->map->cap) {
        it->ptr = it->map->data;
    }
}

static inline void M741_MapDec(M741_MAPITER *it)
{
    it->idx--;
    if (it->ptr == it->map->data) {
        it->ptr = it->map->data + it->map->cap;
    }
    it->ptr--;
}

static inline void M741_MapAdd(M741_MAPITER *it, u32 n)
{
    u32 j;
    it->idx += n;
    j = it->map->head + it->idx;
    if (j >= it->map->cap) {
        j -= it->map->cap;
    }
    it->ptr = it->map->data + j;
}

/* The element iterator at absolute index. */
static inline M741_DQITER M741_DequeAt(M741_CDEQUE *dq, u32 index)
{
    M741_DQITER it;
    M741_MAPITER m;
    M741_MAPITER m2;
    float *base;
    float *cur;

    m.map = &dq->map;
    m.idx = 0;
    m.ptr = dq->map.data + dq->map.head;
    m2 = m;
    if (index < dq->blockSize) {
        if (dq->map.size) {
            base = *m2.ptr;
        }
        else {
            base = NULL;
        }
        cur = base + index;
    }
    else {
        M741_MapAdd(&m2, index / dq->blockSize);
        base = *m2.ptr;
        cur = base + index % dq->blockSize;
    }
    it.map = m2.map;
    it.block = m2.idx;
    it.slot = m2.ptr;
    it.cur = cur;
    it.end = base + dq->blockSize;
    it.index = index;
    return it;
}

/* Frees the last block of the map (dq->map.size - 1 after the pop). */
static inline void M741_MapPopFree(M741_CDEQUE *dq)
{
    void **slot;
    dq->map.size--;
    slot = fn_1_6FB0(&dq->map, dq->map.size - 1);
    fn_1_10E5C(*slot);
    *slot = NULL;
}

/* A map iterator passed by value as 16 bytes (the iterator and a spare word). */
typedef struct M741_MAPITER4_s {
    M741_BLOCKMAP *map; /* 0x00 */
    u32 idx; /* 0x04 */
    void **ptr; /* 0x08 */
    u32 pad; /* 0x0C */
} M741_MAPITER4;

/* min(0x7FFFFFFF, 0x3FFFFFFF) */
static inline u32 M741_MapMax(void)
{
    u32 b = 0x3FFFFFFF;
    u32 a = 0x7FFFFFFF;
    u32 *p;

    if (a < b) {
        p = &a;
    }
    else {
        p = &b;
    }
    return *p;
}
extern s8 lbl_1_bss_84;
extern s8 lbl_1_bss_85;
extern u8 lbl_1_bss_86;

M741_DQITER fn_1_5A58(M741_CDEQUE *dq, u32 index);
void fn_1_6134(M741_CDEQUE *dq, float *value);
void fn_1_5FAC(M741_CDEQUE *dq);

static inline void M741_DqInc(M741_DQITER *it)
{
    s32 ofs;
    it->index++;
    it->cur++;
    if (it->cur == it->end) {
        ofs = it->end - (float *)*it->slot;
        it->block++;
        it->slot++;
        if (it->slot == it->map->data + it->map->cap) {
            it->slot = it->map->data;
        }
        it->cur = *it->slot;
        it->end = it->cur + ofs;
    }
}

/* A press: its time goes to the front; at most 150 are kept. */
static inline void M741_PressAdd(M741_CDEQUE *dq)
{
    fn_1_6134(dq, &lbl_1_bss_28);
    if (dq->size > 150) {
        fn_1_5FAC(dq);
    }
}
extern const float lbl_1_rodata_2DC[3];

/* The number of presses in the last window seconds (newest first). */
static inline s32 M741_CountRecent(M741_CDEQUE *dq, float window)
{
    M741_DQITER it;
    M741_DQITER end;
    s32 n;

    it = fn_1_5A58(dq, dq->start);
    end = fn_1_5A58(dq, dq->start + dq->size);
    n = 0;
    while (it.cur != end.cur) {
        if (lbl_1_bss_28 - *it.cur > window) {
            break;
        }
        n++;
        M741_DqInc(&it);
    }
    return n;
}
extern const HuVecF lbl_1_rodata_23C;
extern const HuVecF lbl_1_rodata_274;
extern char lbl_1_data_0[];
extern char lbl_1_data_7[];
extern char lbl_1_data_E[];
extern char lbl_1_data_14[];
extern char lbl_1_data_1B[];
extern char lbl_1_data_22[];
extern void *lbl_1_data_30[];
extern M741_PTMF lbl_1_data_70;
extern M741_PTMF lbl_1_data_7C;
extern void *lbl_1_data_88[];
extern char lbl_1_data_98[];
extern char lbl_1_data_A0[];
extern char lbl_1_data_A5[];
extern HuVecF lbl_1_data_AC;
extern HuVecF lbl_1_data_B8;
extern void *lbl_1_data_C4[];
extern void *lbl_1_data_D4[];
extern char lbl_1_data_F4[];
extern char lbl_1_data_114[];
extern char lbl_1_data_132[];
extern u32 lbl_1_data_14C;
extern u32 lbl_1_data_150;
extern char lbl_1_data_154[];
extern char lbl_1_data_171[];
extern char lbl_1_data_18E[];
extern void *lbl_1_data_1B0[];
void fn_1_60(void);
double fn_1_E0(double sec);
s32 fn_1_F4(s32 sec);
M741_STAGE *fn_1_FC(M741_STAGE *stage);
M741_MODEL *fn_1_240(M741_MODEL *model, s16 del);
M741_GAME *fn_1_2A0(M741_GAME *game);
M741_GAME *fn_1_4D0(M741_GAME *game, s16 del);
void fn_1_650(void);
void fn_1_718(void);
void fn_1_7A4(M741_GAME *game);
u8 fn_1_B08(void);
void fn_1_C6C(void);
void fn_1_CAC(M741_GAME *game, M741_EVMSG *msg);
void fn_1_CB0(M741_GAME *game);
void fn_1_1068(M741_GAME *game);
void fn_1_1490(M741_GAME *game);
M741_STAGE **fn_1_1524(M741_STAGE **ptr, s16 del);
void fn_1_1638(M741_EASE *ease, float to, s32 num);
void fn_1_167C(M741_EASE *ease, float from, float to, s32 num);
float fn_1_16B0(M741_EASE *ease);
void fn_1_1790(void);
float fn_1_17E4(float frames);
float fn_1_17FC(float sec);
void fn_1_1810(M741_CAMERA *cam);
float fn_1_18A4(float t);
M741_CAMHOLD *fn_1_18FC(M741_CAMHOLD *hold);
M741_CAMHOLD *fn_1_1C80(M741_CAMHOLD *hold, s16 del);
void fn_1_1D00(M741_CAMHOLD *hold);
void fn_1_1D90(M741_CAMHOLD *hold);
M741_VECTOR *fn_1_21D8(M741_VECTOR *vec, s16 del);
M741_VECTOR *fn_1_226C(M741_VECTOR *vec, s16 del);
void fn_1_22F8(void);
M741_TREE *fn_1_2398(M741_TREE *tree, s16 del);
M741_VECTOR *fn_1_23F4(M741_VECTOR *vec, s16 del);
void fn_1_2478(M741_CAMHOLD *hold);
M741_RUNNER *fn_1_247C(M741_RUNNER *r, s32 playerNo, s32 cam, u8 side);
void fn_1_26AC(M741_RUNNER *r);
void fn_1_2AE8(M741_RUNNER *r, HuVecF *pos);
void fn_1_2B68(M741_MODEL *model, float sec);
M741_RACER *fn_1_2BB8(M741_RACER *racer, s32 playerNo0, s32 playerNo1, s32 cam);
M741_RUNNER *fn_1_34BC(M741_RUNNER *r, s16 del);
M741_RACER *fn_1_3548(M741_RACER *racer, s16 del);
void fn_1_3780(M741_RACER *racer);
void fn_1_39AC(M741_RACER *racer, u8 win);
void fn_1_3A18(M741_RACER *racer);
s32 fn_1_3FCC(M741_CDEQUE *dq, float window);
float fn_1_416C(M741_MODEL *model);
void fn_1_41BC(M741_RACER *racer);
void fn_1_4968(M741_RACER *racer);
void fn_1_50DC(M741_RACER *racer, HuVecF *pos);
void fn_1_51E8(M741_CDEQUE *dq);
void fn_1_523C(M741_RACER *racer, s32 no, u8 pressed);
void fn_1_535C(M741_RACER *racer, s32 no, s32 level);
u8 fn_1_55B8(M741_RACER *racer, s32 no);
void fn_1_5634(M741_RACER *racer);
void **fn_1_5844(void **ptr, s16 del);
M741_STREAM **fn_1_5898(M741_STREAM **ptr, s16 del);
M741_EASE *fn_1_590C(M741_EASE *ease);
M741_RUNNER **fn_1_5950(M741_RUNNER **ptr, s16 del);
M741_CDEQUE *fn_1_59CC(M741_CDEQUE *dq, s16 del);
M741_DQITER fn_1_5A58(M741_CDEQUE *dq, u32 index);
void fn_1_5BB0(M741_CDEQUE *dq);
void fn_1_5E60(M741_CDEQUE *dq);
void fn_1_5FAC(M741_CDEQUE *dq);
void fn_1_6134(M741_CDEQUE *dq, float *value);
M741_BLOCKMAP *fn_1_6380(M741_BLOCKMAP *map, s16 del);
M741_CDEQUE *fn_1_63F4(M741_CDEQUE *dq, u8 *alloc);
u8 fn_1_644C(M741_CDEQUE *dq, u32 unused, M741_BLOCKMAP *spare, s32 *blocksAdded, u32 n);
M741_DQITER fn_1_6AB0(M741_CDEQUE *dq, u32 index);
void fn_1_6C08(M741_CDEQUE *dq, M741_DQITER *first, M741_DQITER *last);
M741_BLOCKMAP *fn_1_6F44(M741_BLOCKMAP *map, s16 del);
void **fn_1_6FB0(M741_BLOCKMAP *map, u32 i);
void fn_1_6FDC(M741_BLOCKMAP *map);
void fn_1_7018(M741_BLOCKMAP *map, u32 n);
void fn_1_723C(M741_BLOCKMAP *map, u32 n, void *value);
void fn_1_74C8(M741_BLOCKMAP *map, M741_MAPITER4 *first, M741_MAPITER4 *last, u8 *tag);
void fn_1_7860(M741_BLOCKMAP *a, M741_BLOCKMAP *b);
M741_MAPITER fn_1_78D4(M741_BLOCKMAP *map, M741_MAPITER *first, M741_MAPITER *last);
void fn_1_7DC8(M741_BLOCKMAP *map, M741_MAPITER *pos, u32 n, void **value);
void fn_1_8D9C(M741_BLOCKMAP *map, void **value);
u32 fn_1_90F4(M741_CDEQUE *dq);
void fn_1_9154(void);
void fn_1_91A4(void);
float fn_1_950C(s32 no);
void fn_1_95B4(void);
void fn_1_97AC(void);
void fn_1_97C0(void);
void **fn_1_984C(void **ptr, s16 del);
M741_STREAM *fn_1_98C8(M741_STREAM *stream, ANIMDATA *anim, s32 cam);
void fn_1_9A90(M741_STREAM *stream, HU3D_PARTICLE_DATA *d);
void fn_1_9CC0(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_A1A4(M741_STREAM *stream, HuVecF *pos);
void fn_1_A24C(M741_DIR *obj, HuVecF *dir);
void fn_1_A2A4(M741_DIR *obj, float speed);
M741_SPARKS *fn_1_A2AC(M741_SPARKS *sparks, ANIMDATA *anim, HuVecF *pos, s32 cam);
M741_SPARKS *fn_1_A36C(M741_SPARKS *sparks, s16 del);
void fn_1_A3DC(M741_SPARKS *sparks);
void fn_1_A454(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_A664(void);
float fn_1_A6BC(float cur, float target, float speed, float rate, float range);
void fn_1_A77C(s32 *order, s32 num);
void fn_1_A830(s32 *out);
void fn_1_A90C(s32 *out);
void fn_1_A9E8(s32 *out);
void fn_1_AAC4(s32 *order);
void fn_1_AB80(s32 *first, s32 *last);
void fn_1_ADE4(s32 *a, s32 *b, s32 *c);
s32 *fn_1_AED4(s32 *first, s32 *last, M741_PIVOT *pred);
s32 *fn_1_B200(s32 *first, s32 *last, M741_PIVOT *pred);
void fn_1_B5E8(s32 *first, s32 *last);

/* from m727DLL/game:ObjectSetup */
void ObjectSetup(void)
{
    M741_GAME *game = fn_1_10D5C(sizeof(M741_GAME));
    M741_GAME *p;

    if (game) {
        game = fn_1_2A0(game);
    }
    p = game;
    fn_1_1E4E8(&p->core, 1, 0x2000);
}

/* from m727DLL/lib:fn_1_1C178 */
void fn_1_60(void)
{
    lbl_1_bss_0 = fn_1_F4(2);
    lbl_1_bss_4 = fn_1_E0(3.5);
    lbl_1_bss_8 = fn_1_E0(3.5);
}

/* from m727DLL/game:fn_1_E0 */
double fn_1_E0(double sec)
{
    return 60.0 * sec;
}

/* from m727DLL/game:fn_1_F4 */
s32 fn_1_F4(s32 sec)
{
    return sec * 60;
}

static inline void M741_StageInit(M741_STAGE *stage)
{
    fn_1_1F1CC(&stage->models[0], 0x770000);
    fn_1_1F1CC(&stage->models[1], 0x770001);
    fn_1_1F1CC(&stage->models[2], 0x770001);
    fn_1_1F1CC(&stage->models[3], 0x770002);
    fn_1_1F1CC(&stage->models[4], 0x770003);
    fn_1_1FB30(&stage->models[0], 0);
    fn_1_1FA7C(&stage->models[0], 3);
    fn_1_1F678(&stage->models[0], 0x40000001);
    fn_1_1F678(&stage->models[1], 0x40000001);
    fn_1_1F678(&stage->models[2], 0x40000001);
    fn_1_1FA44(&stage->models[1], 1);
    fn_1_1FA44(&stage->models[2], 2);
    fn_1_201F8(&stage->models[3]);
    stage->clouds[0] = fn_1_1FCA4(&stage->models[4], lbl_1_data_0);
    stage->clouds[1] = fn_1_1FCA4(&stage->models[4], lbl_1_data_7);
    stage->clouds[2] = fn_1_1FCA4(&stage->models[4], lbl_1_data_E);
    stage->clouds[3] = fn_1_1FCA4(&stage->models[4], lbl_1_data_14);
    stage->clouds[4] = fn_1_1FCA4(&stage->models[4], lbl_1_data_1B);
}

static inline void M741_StageDel(M741_STAGE *stage)
{
    if (&stage->models[4] && &stage->models[4]) {
        fn_1_1F630(&stage->models[4], -1);
    }
    if (&stage->models[3] && &stage->models[3]) {
        fn_1_1F630(&stage->models[3], -1);
    }
    if (&stage->models[2] && &stage->models[2]) {
        fn_1_1F630(&stage->models[2], -1);
    }
    if (&stage->models[1] && &stage->models[1]) {
        fn_1_1F630(&stage->models[1], -1);
    }
    if (stage && stage) {
        fn_1_1F630(&stage->models[0], -1);
    }
    fn_1_10E5C(stage);
}

/* The stage: the room, two window models (one per camera), the floor and the clouds. */
M741_STAGE *fn_1_FC(M741_STAGE *stage)
{
    M741_StageInit(stage);
    return stage;
}

M741_MODEL *fn_1_240(M741_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            fn_1_1F630(model, -1);
        }
        if (del > 0) {
            fn_1_10E5C(model);
        }
    }
    return model;
}

M741_GAME *fn_1_2A0(M741_GAME *game)
{
    M741_STAGE *stage;
    M741_STAGE *p;
    M741_STAGE *q;

    fn_1_1E35C(&game->core);
    fn_1_27B54(&game->thread, 0x8000);
    fn_1_167BC(&game->recv);
    game->core.vtbl = lbl_1_data_30;
    game->thread.vtbl = lbl_1_data_30 + 6;
    game->recv.vtbl = lbl_1_data_30 + 10;
    fn_1_1638(&game->ease[0], 0.0f, 0);
    fn_1_1638(&game->ease[1], 0.0f, 0);
    stage = fn_1_10D5C(sizeof(M741_STAGE));
    if (stage) {
        M741_StageInit(stage);
        p = stage;
        stage = p;
    }
    q = stage;
    game->stage = q;
    fn_1_281FC(&game->timer, 0);
    fn_1_BB68(2);
    lbl_1_bss_28 = 0.0f;
    lbl_1_bss_54 = 0;
    fn_1_F6E8();
    return game;
}

M741_GAME *fn_1_4D0(M741_GAME *game, s16 del)
{
    M741_STAGE *stage;

    if (game) {
        game->core.vtbl = lbl_1_data_30;
        game->thread.vtbl = lbl_1_data_30 + 6;
        game->recv.vtbl = lbl_1_data_30 + 10;
        fn_1_F768();
        fn_1_28294(&game->timer, -1);
        if (&game->stage && (stage = game->stage)) {
            M741_StageDel(stage);
        }
        fn_1_167D8(&game->recv, 0);
        fn_1_27BD0(&game->thread, 0);
        fn_1_1E3E0(&game->core, 0);
        if (del > 0) {
            fn_1_10E5C(game);
        }
    }
    return game;
}

/* The two racers: team 0 is lbl_1_bss_58[0-1], team 1 lbl_1_bss_58[2-3]. */
static inline void M741_RacersCreate(void)
{
    M741_RACER *racer;

    fn_1_A9E8(lbl_1_bss_58);
    racer = fn_1_10D5C(0x158);
    if (racer) {
        racer = fn_1_2BB8(racer, lbl_1_bss_58[0], lbl_1_bss_58[1], 0);
    }
    lbl_1_bss_2C[0] = racer;
    racer = fn_1_10D5C(0x158);
    if (racer) {
        racer = fn_1_2BB8(racer, lbl_1_bss_58[2], lbl_1_bss_58[3], 1);
    }
    lbl_1_bss_2C[1] = racer;
}

void fn_1_650(void)
{
    M741_RacersCreate();
}

static inline void M741_RacersDelete(void)
{
    M741_RACER *racer;

    if (racer = lbl_1_bss_2C[0]) {
        racer = M741_VDEL(racer, 1);
    }
    if (racer = lbl_1_bss_2C[1]) {
        racer = M741_VDEL(racer, 1);
    }
}

void fn_1_718(void)
{
    M741_RacersDelete();
}

/* Init: the object manager, the camera, the racers, a shadow, and per player the window
   models of both cameras (lbl_1_rodata_2C: model and motion per player). */
void fn_1_7A4(M741_GAME *game)
{
    HuVecF pos;
    HuVecF dir;
    GXColor color;
    M741_GOBJMAN *man;
    void *cam;
    M741_SHADOW *shadow;
    M741_MOTMODEL *mm;
    s32 i;

    fn_1_2456C(OSGetTick());
    man = fn_1_10D5C(sizeof(M741_GOBJMAN));
    if (man) {
        man = fn_1_1B1A8(man);
    }
    cam = fn_1_10D5C(0xDC);
    if (cam) {
        cam = fn_1_18FC(cam);
    }
    M741_RacersCreate();
    game->next[0] = 500.0f;
    game->next[1] = 500.0f;
    Hu3DGLightParamGet(0, &pos, &dir, &color);
    dir.x = 0.0f;
    dir.y = -1.0f;
    dir.z = 0.0f;
    shadow = fn_1_10D5C(sizeof(M741_SHADOW));
    if (shadow) {
        shadow = fn_1_254EC(shadow, 3, &dir, 5.0f);
    }
    lbl_1_bss_24 = shadow;
    fn_1_25C00(lbl_1_bss_24, 0, 1);
    fn_1_25C00(lbl_1_bss_24, 1, 2);
    fn_1_258AC(lbl_1_bss_24, 0x20, 0x20, 0x30, 0x64);
    for (i = 0; i < 4; i++) {
        mm = fn_1_10D5C(sizeof(M741_MOTMODEL));
        if (mm) {
            mm = fn_1_20D6C(mm, lbl_1_rodata_2C[i][0]);
        }
        lbl_1_bss_34[i] = mm;
        fn_1_20F88(mm, lbl_1_rodata_2C[i][1]);
        fn_1_210E8(mm, lbl_1_rodata_2C[i][1], 0);
        fn_1_1FA44(&mm->model, 1);
        fn_1_1F678(&mm->model, 0x40000001);
        mm = fn_1_10D5C(sizeof(M741_MOTMODEL));
        if (mm) {
            mm = fn_1_20D6C(mm, lbl_1_rodata_2C[i][0]);
        }
        lbl_1_bss_44[i] = mm;
        fn_1_20F88(mm, lbl_1_rodata_2C[i][1]);
        fn_1_210E8(mm, lbl_1_rodata_2C[i][1], 0);
        fn_1_1FA44(&mm->model, 2);
        fn_1_1F678(&mm->model, 0x40000001);
    }
}

/* Ends the race: 1 for a draw, else the team with more progress wins (fn_1_39AC). */
static inline u8 M741_Judge(void)
{
    s32 score0 = 100.0f * lbl_1_bss_2C[0]->progress;
    s32 score1 = 100.0f * lbl_1_bss_2C[1]->progress;

    if (score0 == score1) {
        fn_1_3780(lbl_1_bss_2C[0]);
        fn_1_3780(lbl_1_bss_2C[1]);
        return 1;
    }
    if (score0 < score1) {
        fn_1_3780(lbl_1_bss_2C[0]);
        fn_1_39AC(lbl_1_bss_2C[1], 1);
    }
    else {
        fn_1_3780(lbl_1_bss_2C[1]);
        fn_1_39AC(lbl_1_bss_2C[0], 1);
    }
    return 0;
}

u8 fn_1_B08(void)
{
    return M741_Judge();
}

static inline void M741_RacersFinish(void)
{
    fn_1_5634(lbl_1_bss_2C[0]);
    fn_1_5634(lbl_1_bss_2C[1]);
    fn_1_22F8();
}

void fn_1_C6C(void)
{
    M741_RacersFinish();
}

void fn_1_CAC(M741_GAME *game, M741_EVMSG *msg) { }

/* Update: the frame clock and the event list, a jingle and window animation for each 500
   points a team makes, the window models placed at madopos01-04, and the drifting clouds. */
void fn_1_CB0(M741_GAME *game)
{
    char name[16];
    float progress;
    float next;
    float time;
    float step;
    float limit;
    HSF_OBJECT *cloud;
    s32 i;
    s32 j;
    s32 k;
    s32 se;

    fn_1_27C7C(&game->thread, 0);
    fn_1_16268();
    fn_1_1B76C();
    fn_1_1E0F4();
    for (i = 0; i < 2; i++) {
        progress = M741_RacerProgress(lbl_1_bss_2C[i]);
        if (progress >= game->next[i]) {
            next = game->next[i];
            game->next[i] += 500.0f;
            time = 60.0f * (next / 500.0f);
            if (i == 0) {
                if (next >= 1900.0f) {
                    se = 0x63B;
                }
                else {
                    se = 0x639;
                }
                fn_1_BA88(se);
                fn_1_1638(&game->ease[0], time, fn_1_17FC(1.0f));
            }
            else {
                if (next >= 1900.0f) {
                    se = 0x63C;
                }
                else {
                    se = 0x63A;
                }
                fn_1_BA88(se);
                fn_1_1638(&game->ease[1], time, fn_1_17FC(1.0f));
            }
        }
    }
    {
        M741_STAGE *stage = game->stage;
        fn_1_2052C(&stage->models[1], fn_1_16B0(&game->ease[0]));
    }
    {
        M741_STAGE *stage = game->stage;
        fn_1_2052C(&stage->models[2], fn_1_16B0(&game->ease[1]));
    }
    for (j = 0; j < 4; j++) {
        sprintf(name, lbl_1_data_22, j + 1);
        fn_1_20C60(&game->stage->models[1], name, lbl_1_bss_34[j]->model.id);
        {
            M741_STAGE *stage = game->stage;
            fn_1_20C60(&stage->models[2], name, lbl_1_bss_44[j]->model.id);
        }
    }
    lbl_1_bss_54++;
    lbl_1_bss_28 = fn_1_17E4(lbl_1_bss_54);
    fn_1_95B4();
    for (k = 0; k < 5; k++) {
        cloud = game->stage->clouds[k];
        step = 100.0f * (0.02f * ((5 - k) * 0.25f));
        cloud->mesh.base.pos.x += step;
        limit = 2400.0f;
        if (cloud->mesh.base.pos.x > limit) {
            cloud->mesh.base.pos.x -= 2.0f * limit;
        }
    }
}

/* The game's script: intro, start, play until time is up, the result, then exit. */
void fn_1_1068(M741_GAME *game)
{
    float until;
    s32 stream;
    s32 i;
    u8 draw;
    M741_THREAD *th;

    fn_1_1DFD0(0);
    fn_1_1EC78();
    until = 2.0f + lbl_1_bss_28;
    while (lbl_1_bss_28 < until) {
        fn_1_27D00(&game->thread, 0);
    }
    fn_1_1DFD0(1);
    fn_1_1E8DC();
    stream = HuAudSStreamPlay(0x3C);
    for (i = 0; i < fn_1_E0(2.0); i++) {
        fn_1_27D00(&game->thread, 0);
    }
    while (!fn_1_1E99C()) {
        fn_1_27D00(&game->thread, 0);
    }
    fn_1_91A4();
    fn_1_282E8(&game->timer, fn_1_F4(10), 0, 0);
    fn_1_28490(&game->timer, 1);
    fn_1_1DFD0(2);
    while (!fn_1_285DC(&game->timer)) {
        fn_1_27D00(&game->thread, 0);
    }
    lbl_1_bss_2C[0]->done = TRUE;
    lbl_1_bss_2C[1]->done = TRUE;
    fn_1_1DFD0(3);
    HuAudSStreamFadeOut(stream, 1000);
    fn_1_1E93C();
    until = 2.0f + lbl_1_bss_28;
    while (lbl_1_bss_28 < until) {
        fn_1_27D00(&game->thread, 0);
    }
    draw = M741_Judge();
    until = 2.0f + lbl_1_bss_28;
    while (lbl_1_bss_28 < until) {
        fn_1_27D00(&game->thread, 0);
    }
    th = game ? &game->thread : NULL;
    fn_1_1ECF8(th);
    M741_RacersFinish();
    th = game ? &game->thread : NULL;
    fn_1_1ED58(th);
    fn_1_1DFD0(4);
    HuAudJinglePlay(draw ? 0x6A : 0x68);
    fn_1_1EA18();
    until = 3.0f + lbl_1_bss_28;
    while (lbl_1_bss_28 < until) {
        fn_1_27D00(&game->thread, 0);
    }
    while (!fn_1_1E99C()) {
        fn_1_27D00(&game->thread, 0);
    }
    fn_1_1ECD0();
    while (TRUE) {
        fn_1_27D00(&game->thread, -1);
    }
}

/* Close: the racers and the event list go. */
void fn_1_1490(M741_GAME *game)
{
    M741_RacersDelete();
    fn_1_1E164();
    fn_1_97AC();
}

/* auto_ptr<M741_STAGE> destructor */
M741_STAGE **fn_1_1524(M741_STAGE **ptr, s16 del)
{
    M741_STAGE *stage;

    if (ptr) {
        if (stage = *ptr) {
            M741_StageDel(stage);
        }
        if (del > 0) {
            fn_1_10E5C(ptr);
        }
    }
    return ptr;
}

/* from m727DLL/game:fn_1_1208 */
void fn_1_1638(M741_EASE *ease, float to, s32 num)
{
    fn_1_167C(ease, ease->cur, to, num);
}

/* from m727DLL/game:fn_1_124C */
void fn_1_167C(M741_EASE *ease, float from, float to, s32 num)
{
    ease->max = num;
    ease->count = 0;
    if (num == 0) {
        ease->cur = to;
        ease->from = to;
        ease->to = to;
    } else {
        ease->cur = from;
        ease->from = from;
        ease->to = to;
    }
}

/* from m727DLL/game:fn_1_3830 */
float fn_1_16B0(M741_EASE *ease)
{
    float cur = ease->cur;
    if (ease->count <= ease->max) {
        double t = (double)++ease->count / (double)(ease->max + 1);
        cur = ease->from * (1.0 - t) + ease->to * t;
        ease->cur = cur;
    }
    return cur;
}

/* from m727DLL/game:fn_1_1298 */
void fn_1_1790(void)
{
    lbl_1_bss_18 = 120;
    lbl_1_bss_1C = 210;
    lbl_1_bss_20 = 210;
}

asm void fn_1_17C4(void)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_1068
}

asm void fn_1_17CC(void)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_4D0
}

asm void fn_1_17D4(void)
{
    nofralloc
    subi r3, r3, 0x368
    b fn_1_CAC
}

asm void fn_1_17DC(void)
{
    nofralloc
    subi r3, r3, 0x368
    b fn_1_4D0
}

/* from m727DLL/game:fn_1_1280 */
float fn_1_17E4(float frames)
{
    return 0.016666666666666666 * frames;
}

/* from m727DLL/game:fn_1_94CC */
float fn_1_17FC(float sec)
{
    return 60.0f * sec;
}

/* A camera's start: at (0, 0, 1) looking at (0, -0.4, 0), y up. */
void fn_1_1810(M741_CAMERA *cam)
{
    cam->pos.x = 0.0f;
    cam->pos.y = 0.0f;
    cam->pos.z = 1.0f;
    cam->target.x = 0.0f;
    cam->target.y = -0.4f;
    cam->target.z = 0.0f;
    cam->up.x = 0.0f;
    cam->up.y = 1.0f;
    cam->up.z = 0.0f;
}

/* from m781DLL/game:fn_1_A48 */
float fn_1_18A4(float t)
{
    float t2 = t * t;
    float t3 = t2 * t;
    return 3.0f * t2 - 2.0f * t3;
}

static inline void M741_CamReset(M741_CAMERA *cam)
{
    cam->pos.x = 0.0f;
    cam->pos.y = 0.0f;
    cam->pos.z = 1.0f;
    cam->target.x = 0.0f;
    cam->target.y = -0.4f;
    cam->target.z = 0.0f;
    cam->up.x = 0.0f;
    cam->up.y = 1.0f;
    cam->up.z = 0.0f;
}

/* The cameras: camera 3 in perspective, the split-screen layout, then ease in from the
   pose in lbl_1_rodata_D0. */
M741_CAMHOLD *fn_1_18FC(M741_CAMHOLD *hold)
{
    M741_EASE ease;
    M741_EASE ease2;
    M741_PTMF state;
    float nearZ;
    float farZ;

    fn_1_1B060(&hold->listener, 0x8000);
    lbl_1_bss_6C = (M741_CAMHOLD *)((u8 *)&hold->state ? (u8 *)&hold->state - 0x10 : NULL);
    hold->listener.vtbl = lbl_1_data_88;
    fn_1_1593C(&hold->dbg);
    fn_1_1638(&hold->ease[0], 0.0f, 0);
    fn_1_1638(&hold->ease[1], 0.0f, 0);
    M741_CamReset(&hold->dbg.cam);
    M741_CamReset(&hold->cam[0]);
    M741_CamReset(&hold->cam[1]);
    Hu3DCameraCreate(3);
    nearZ = 300.0f;
    farZ = 10000.0f;
    Hu3DCameraPerspectiveSet(3, 25.0f, nearZ, farZ, 1.2f);
    fn_1_EE7C(1);
    fn_1_1638(&ease, 642.0f, 0);
    hold->ease[0] = ease;
    state = lbl_1_data_70;
    hold->state = state;
    hold->step = 0;
    fn_1_1638(&ease2, 1.0f, 0);
    hold->ease[1] = ease2;
    return hold;
}

/* from m727DLL/game:fn_1_13F0 */
M741_CAMHOLD *fn_1_1C80(M741_CAMHOLD *hold, s16 del)
{
    if (hold) {
        hold->listener.vtbl = lbl_1_data_88;
        if (&hold->state) {
            lbl_1_bss_6C = NULL;
        }
        fn_1_1B13C(&hold->listener, 0);
        if (del > 0) {
            fn_1_10E5C(hold);
        }
    }
    return hold;
}

/* Update: the debug camera, else the state and both cameras. */
void fn_1_1D00(M741_CAMHOLD *hold)
{
    fn_1_159A0(&hold->dbg, 0, 1);
    if (hold->dbg.flag7) {
        fn_1_119BC(&hold->dbg.cam, 2);
    }
    else {
        M741_CALLPTMF1(hold->state, hold);
        fn_1_119BC(&hold->cam[0], 1);
        fn_1_119BC(&hold->cam[1], 2);
        fn_1_159A4(&hold->dbg.cam, &hold->cam[0]);
    }
}

/* The state: at 1.8 seconds start both eases; frame each team's players in its half of
   the screen, turned from the pose while the second ease runs. */
void fn_1_1D90(M741_CAMHOLD *hold)
{
    M741_FITVIEW view;
    M741_VECTOR tags0;
    M741_VECTOR tags1;
    M741_CAMQUAT from;
    M741_CAMQUAT to;
    float t;

    fn_1_129E4(&view);
    view.w *= 0.5f;
    switch (hold->step) {
        case 0:
            if (lbl_1_bss_28 >= 1.8f) {
                fn_1_1638(&hold->ease[0], 320.0f, fn_1_E0(0.8));
                fn_1_1638(&hold->ease[1], 0.0f, fn_1_E0(0.8));
                hold->step++;
            }
            break;
        case 1:
            break;
    }
    if (hold->ease[0].count <= hold->ease[0].max) {
        fn_1_F16C(fn_1_16B0(&hold->ease[0]));
    }
    M741_VecInit(&tags0);
    M741_VecInit(&tags1);
    fn_1_14168(&tags0, 0);
    fn_1_14168(&tags1, 1);
    M741_CamReset(&hold->cam[0]);
    M741_CamReset(&hold->cam[1]);
    fn_1_12AF0(&view, 1);
    fn_1_11A74(&hold->cam[0], &view, &tags0);
    fn_1_12AF0(&view, 2);
    fn_1_11A74(&hold->cam[1], &view, &tags1);
    if (hold->ease[1].cur > 0.0) {
        to = lbl_1_rodata_D0;
        t = M741_Smooth(fn_1_16B0(&hold->ease[1]));
        fn_1_13B9C(&hold->cam[0], &from);
        fn_1_13C00(&hold->cam[0], &from, &to, t);
        fn_1_13B9C(&hold->cam[1], &from);
        fn_1_13C00(&hold->cam[1], &from, &to, t);
    }
    if (&tags1 && M741_VecData(&tags1)) {
        M741_VecFree(&tags1);
    }
    if (&tags0 && M741_VecData(&tags0)) {
        M741_VecFree(&tags0);
    }
}

/* from m727DLL/scorebox:fn_1_2343C */
M741_VECTOR *fn_1_21D8(M741_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M741_VecData(vec)) {
            M741_VecFree(vec);
        }
        if (del > 0) {
            fn_1_10E5C(vec);
        }
    }
    return vec;
}

/* from m727DLL/scorebox:fn_1_23500 */
M741_VECTOR *fn_1_226C(M741_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M741_VecData(vec)) {
            M741_VecFree(vec);
        }
        if (del > 0) {
            fn_1_10E5C(vec);
        }
    }
    return vec;
}

/* At the end: both cameras jump to the result pose (lbl_1_rodata_108) and the state stops. */
void fn_1_22F8(void)
{
    M741_CAMHOLD *hold = lbl_1_bss_6C;
    M741_PTMF state;

    fn_1_13AFC(&hold->cam[0], (M741_CAMQUAT *)&lbl_1_rodata_108);
    fn_1_13AFC(&hold->cam[1], (M741_CAMQUAT *)&lbl_1_rodata_108);
    state = lbl_1_data_7C;
    hold->state = state;
}

/* from m727DLL/lib:fn_1_DF44 */
M741_TREE *fn_1_2398(M741_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_6C = NULL;
        if (del > 0) {
            fn_1_10E5C(tree);
        }
    }
    return tree;
}

/* from m727DLL/lib:fn_1_10200 */
M741_VECTOR *fn_1_23F4(M741_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M741_VecData(vec)) {
            M741_VecFree(vec);
        }
        if (del > 0) {
            fn_1_10E5C(vec);
        }
    }
    return vec;
}

void fn_1_2478(M741_CAMHOLD *hold) { }

extern const u32 lbl_1_rodata_140[];

M741_RUNNER *fn_1_247C(M741_RUNNER *r, s32 playerNo, s32 cam, u8 side)
{
    M741_EASE ease;
    s32 ang;

    fn_1_23068(&r->player, playerNo, 2);
    fn_1_1B060(&r->listener, 2);
    r->vtbl = lbl_1_data_D4;
    r->listener.vtbl = lbl_1_data_D4 + 2;
    r->side = side;
    fn_1_13E80(&r->tag, 0);
    fn_1_1638(&r->ease, 0.0f, 0);
    fn_1_14B00(&r->player.chr, (u32 *)lbl_1_rodata_140, 11);
    fn_1_200D0(&r->player.chr.model);
    fn_1_1FA44(&r->player.chr.model, 1 << cam);
    r->step = 0;
    if (side) {
        ang = 90;
    }
    else {
        ang = -90;
    }
    r->rotY = r->turnTo = ang;
    r->vel.x = 0.0f;
    r->vel.y = 0.0f;
    r->vel.z = 0.0f;
    r->vel.x = side ? 6.666666666666667 : -6.666666666666667;
    r->tag.v[3] = 200.0f;
    fn_1_14354(&r->tag);
    fn_1_14390(&r->tag);
    fn_1_14344(&r->tag, cam);
    fn_1_1638(&ease, -100.0f, 0);
    r->ease = ease;
    return r;
}

/* Update: run in from 700 to the side, jump at 353 from the spot, land, then stand facing
   the camera; gravity 1960 per second squared. */
void fn_1_26AC(M741_RUNNER *r)
{
    HuVecF v;
    s32 x;

    switch (r->step) {
        case 0:
            if (r->side) {
                x = -700;
            }
            else {
                x = 700;
            }
            r->tag.v[0] = r->goal.x + x;
            r->tag.v[1] = 0.0f;
            r->tag.v[2] = r->goal.z;
            fn_1_14BB8(&r->player.chr, 0xB00002, 0x40000001);
            r->step++;
            break;
        case 1:
            if (fabs(r->tag.v[0] - r->goal.x) <= 353.3341369628906) {
                fn_1_14C88(&r->player.chr, 0xB00003, 10.0f, 0.0f, 0);
                r->vel.y = 18.0f;
                r->step++;
            }
            break;
        case 2:
            if (r->vel.y <= 0.0f && fabs(r->tag.v[1] - r->goal.y) <= 20.0) {
                fn_1_14C88(&r->player.chr, 0xB00004, 10.0f, 0.0f, 0);
                r->step++;
            }
            break;
        case 3:
            if (r->tag.v[1] > r->goal.y) {
                break;
            }
            r->step++;
        case 4:
            r->tag.v[0] = r->goal.x;
            r->tag.v[1] = r->goal.y;
            if (fn_1_2097C(&r->player.chr.model)) {
                fn_1_14C88(&r->player.chr, 0xB00001, 10.0f, 0.0f, 0x40000001);
                fn_1_1638(&r->ease, 0.0f, fn_1_E0(0.5));
                r->turnTo = 0.0f;
                r->step = -1;
            }
            break;
    }
    if (r->step >= 0) {
        double dt;
        v = r->vel;
        dt = 0.016666666666666666 * 0.016666666666666666;
        r->vel.y = r->vel.y - 1960.0 * dt;
        PSVECAdd(&r->vel, &v, &v);
        PSVECScale(&v, &v, 0.5f);
        PSVECAdd(&v, (HuVecF *)r->tag.v, (HuVecF *)r->tag.v);
        if (r->tag.v[1] <= 0.0f) {
            r->tag.v[1] = 0.0f;
            r->vel.y = 0.0f;
            v.y = 0.0f;
        }
        fn_1_2AE8(r, (HuVecF *)r->tag.v);
    }
    else {
        fn_1_140F8(&r->tag, &r->goal);
        fn_1_2AE8(r, &r->goal);
    }
    r->rotY += fn_1_1EF50(r->turnTo, r->rotY, 6.0f);
    fn_1_1F8B8(&r->player.chr.model, r->rotY);
}

/* Places the model at pos, moved along z by the ease. */
void fn_1_2AE8(M741_RUNNER *r, HuVecF *pos)
{
    HuVecF p = *pos;
    float ofs = fn_1_16B0(&r->ease);
    p.z += ofs;
    fn_1_1F798(&r->player.chr.model, &p);
}

/* Sets a model's motion time in seconds. */
void fn_1_2B68(M741_MODEL *model, float sec)
{
    fn_1_2052C(model, 60.0f * sec);
}

static inline void M741_RunnerInit(M741_RUNNER *r, s32 playerNo, s32 cam, u8 side)
{
    M741_EASE ease;

    fn_1_23068(&r->player, playerNo, 2);
    fn_1_1B060(&r->listener, 2);
    r->vtbl = lbl_1_data_D4;
    r->listener.vtbl = lbl_1_data_D4 + 2;
    r->side = side;
    fn_1_13E80(&r->tag, 0);
    fn_1_1638(&r->ease, 0.0f, 0);
    fn_1_14B00(&r->player.chr, (u32 *)lbl_1_rodata_140, 11);
    fn_1_200D0(&r->player.chr.model);
    fn_1_1FA44(&r->player.chr.model, 1 << cam);
    r->step = 0;
    r->rotY = r->turnTo = (side ? 90 : -90);
    r->vel.x = 0.0f;
    r->vel.y = 0.0f;
    r->vel.z = 0.0f;
    r->vel.x = side ? 6.666666666666667 : -6.666666666666667;
    r->tag.v[3] = 200.0f;
    fn_1_14354(&r->tag);
    fn_1_14390(&r->tag);
    fn_1_14344(&r->tag, cam);
    fn_1_1638(&ease, -100.0f, 0);
    r->ease = ease;
}

/* auto_ptr<M741_RUNNER>::reset (the runner's own vtbl, entry 7, deletes it). */
static inline void M741_RunnerReset(M741_RUNNER **slot, M741_RUNNER *r)
{
    M741_RUNNER *old;

    if (*slot != r) {
        old = *slot;
        if (old) {
            old = ((M741_RUNNER *(*)(M741_RUNNER *, s16))old->vtbl[7])(old, 1);
        }
        *slot = r;
    }
}

M741_RACER *fn_1_2BB8(M741_RACER *racer, s32 playerNo0, s32 playerNo1, s32 cam)
{
    M741_EASE ease;
    u8 alloc0;
    u8 alloc1;
    M741_RUNNER *r;
    M741_MOTMODEL *mm;
    s16 id;

    fn_1_1B060(&racer->listener, 1);
    racer->listener.vtbl = lbl_1_data_C4;
    racer->cam = cam;
    racer->comWait[0] = 0;
    racer->comWait[1] = 0;
    fn_1_20D6C(&racer->body, 0x770004);
    fn_1_1F1CC(&racer->models[0], 0x770017);
    fn_1_1F1CC(&racer->models[1], 0x770018);
    fn_1_1F1CC(&racer->models[2], 0x770007);
    racer->runners[0] = NULL;
    racer->runners[1] = NULL;
    fn_1_23128((M741_PLAYER *)&racer->playerNo[0], playerNo0);
    fn_1_23128((M741_PLAYER *)&racer->playerNo[1], playerNo1);
    fn_1_1638(&racer->ease, 0.0f, 0);
    __construct_array(racer->eases, fn_1_590C, NULL, sizeof(M741_EASE), 2);
    fn_1_1638(&racer->ease2, 0.0f, 0);
    racer->smoke = NULL;
    fn_1_20D6C(&racer->mm, 0x770010);
    fn_1_63F4(&racer->deques[0], &alloc0);
    fn_1_63F4(&racer->deques[1], &alloc1);
    fn_1_13E80(&racer->tags[0], 0);
    fn_1_13E80(&racer->tags[1], 0);
    racer->unk154 = NULL;
    r = fn_1_10D5C(sizeof(M741_RUNNER));
    if (r) {
        M741_RunnerInit(r, playerNo0, cam, 1);
    }
    M741_RunnerReset(&racer->runners[0], r);
    r = fn_1_10D5C(sizeof(M741_RUNNER));
    if (r) {
        M741_RunnerInit(r, playerNo1, cam, 0);
    }
    M741_RunnerReset(&racer->runners[1], r);
    fn_1_14D78(&racer->runners[0]->player.chr, 0xAA003D, 1);
    fn_1_14D78(&racer->runners[1]->player.chr, 0xAA003D, 1);
    fn_1_202F4(&racer->body.model, lbl_1_data_98);
    id = racer->models[2].id;
    fn_1_20BF0(&racer->body.model, lbl_1_data_98, id);
    fn_1_1F678(&racer->models[2], 0x40000002);
    fn_1_200D0(&racer->models[2]);
    fn_1_20F88(&racer->mm, 0x770011);
    fn_1_20F88(&racer->mm, 0x770012);
    fn_1_20F88(&racer->mm, 0x770013);
    fn_1_20F88(&racer->mm, 0x770014);
    fn_1_20F88(&racer->mm, 0x770015);
    fn_1_20F88(&racer->mm, 0x770016);
    fn_1_20F88(&racer->body, 0x770005);
    fn_1_20F88(&racer->body, 0x770006);
    fn_1_210E8(&racer->body, 0x770005, 0);
    id = racer->body.model.id;
    Hu3DMotionStartEndSet(id, 0.0f, 0.0f);
    racer->moving = 1;
    fn_1_1FA44(&racer->body.model, 1 << cam);
    fn_1_1FA44(&racer->mm.model, 1 << cam);
    fn_1_1FA44(&racer->models[0], 1 << cam);
    fn_1_1FA44(&racer->models[1], 1 << cam);
    fn_1_200D0(&racer->body.model);
    fn_1_200D0(&racer->mm.model);
    fn_1_14344(&racer->tags[0], cam);
    fn_1_14344(&racer->tags[1], cam);
    racer->tags[0].v[3] = 400.0f;
    racer->tags[1].v[3] = racer->tags[0].v[3];
    fn_1_1437C(&racer->tags[1]);
    fn_1_1FA0C(&racer->body.model, 3);
    fn_1_1FA0C(&racer->mm.model, 2);
    fn_1_1F6B0(&racer->mm.model, 0x40000001);
    fn_1_1F678(&racer->mm.model, 0x40000002);
    fn_1_2052C(&racer->mm.model, 10.0f);
    racer->meter = 0.0f;
    racer->target = 0.0f;
    racer->progress = 0.0f;
    racer->done = FALSE;
    racer->unk10 = 0;
    racer->pedalTurns = 1;
    racer->pedalSpeed = 1.0f;
    racer->tags[0].v[0] = 0.0f;
    racer->tags[0].v[1] = 300.0;
    racer->tags[0].v[2] = 500.0;
    racer->pos.x = 0.0f;
    racer->pos.y = 300.0;
    racer->pos.z = 500.0;
    racer->meterVel = 0.0f;
    racer->unk3C = 0;
    racer->unk3D = 0;
    racer->state = 0;
    racer->step = 0;
    racer->rate = 0.0f;
    fn_1_1638(&ease, 0.0f, 0);
    racer->ease2 = ease;
    return racer;
}

M741_RUNNER *fn_1_34BC(M741_RUNNER *r, s16 del)
{
    if (r) {
        r->vtbl = lbl_1_data_D4;
        r->listener.vtbl = lbl_1_data_D4 + 2;
        fn_1_14114(&r->tag, -1);
        fn_1_1B13C(&r->listener, 0);
        fn_1_230D0(&r->player, 0);
        if (del > 0) {
            fn_1_10E5C(r);
        }
    }
    return r;
}

static inline void M741_DequeDel(M741_CDEQUE *dq)
{
    if (dq) {
        fn_1_5BB0(dq);
        if (&dq->map && &dq->map && dq->map.data) {
            fn_1_10E5C(dq->map.data);
        }
    }
}

static inline void M741_StreamDel(M741_STREAM *stream)
{
    fn_1_22E04(&stream->particles, -1);
    fn_1_10E5C(stream);
}

M741_RACER *fn_1_3548(M741_RACER *racer, s16 del)
{
    M741_STREAM *stream;
    M741_RUNNER *r;

    if (racer) {
        racer->listener.vtbl = lbl_1_data_C4;
        if (&racer->unk154) {
            fn_1_10E5C(racer->unk154);
        }
        fn_1_14114(&racer->tags[1], -1);
        fn_1_14114(&racer->tags[0], -1);
        M741_DequeDel(&racer->deques[1]);
        M741_DequeDel(&racer->deques[0]);
        fn_1_20EFC(&racer->mm, -1);
        if (&racer->smoke && (stream = racer->smoke)) {
            M741_StreamDel(stream);
        }
        if (&racer->runners[1] && (r = racer->runners[1])) {
            r = ((M741_RUNNER *(*)(M741_RUNNER *, s16))r->vtbl[7])(r, 1);
        }
        if (&racer->runners[0] && (r = racer->runners[0])) {
            r = ((M741_RUNNER *(*)(M741_RUNNER *, s16))r->vtbl[7])(r, 1);
        }
        if (&racer->models[2] && &racer->models[2]) {
            fn_1_1F630(&racer->models[2], -1);
        }
        if (&racer->models[1] && &racer->models[1]) {
            fn_1_1F630(&racer->models[1], -1);
        }
        if (&racer->models[0] && &racer->models[0]) {
            fn_1_1F630(&racer->models[0], -1);
        }
        fn_1_20EFC(&racer->body, -1);
        fn_1_1B13C(&racer->listener, 0);
        if (del > 0) {
            fn_1_10E5C(racer);
        }
    }
    return racer;
}

extern const HuVecF lbl_1_rodata_1F8;

/* The team lost: its machine smokes, stops and slumps, and both players are sad. */
void fn_1_3780(M741_RACER *racer)
{
    M741_STREAM *stream;
    M741_STREAM *old;
    HuVecF dir;
    s16 id;

    racer->state = 2;
    racer->unk3C = 1;
    fn_1_BA88(0x63F);
    stream = fn_1_10D5C(sizeof(M741_STREAM));
    if (stream) {
        stream = fn_1_98C8(stream, fn_1_F8F4(0x770019), racer->cam);
    }
    if (racer->smoke != stream) {
        if (old = racer->smoke) {
            M741_StreamDel(old);
        }
        racer->smoke = stream;
    }
    fn_1_A2A4(racer->smoke, 1.0f);
    dir = lbl_1_rodata_1F8;
    fn_1_A24C(racer->smoke, &dir);
    id = racer->mm.model.id;
    Hu3DMotionStartEndSet(id, 0.0f, fn_1_2064C(&racer->mm.model));
    fn_1_211DC(&racer->mm, 0x770011, fn_1_17FC(0.1f), fn_1_17FC(0.1f), 0);
    id = racer->mm.model.id;
    Hu3DMotionShiftStartEndSet(id, 0.0f, 40.0f);
    fn_1_14C88(&racer->runners[0]->player.chr, 0xAA003D, 10.0f, 0.0f, 0x40000001);
    fn_1_14C88(&racer->runners[1]->player.chr, 0xAA003D, 10.0f, 0.0f, 0x40000001);
    fn_1_1638(&racer->ease2, 0.0f, fn_1_17FC(3.0f));
}

/* The team's result: on a win both players score, else it is marked as lost. */
void fn_1_39AC(M741_RACER *racer, u8 win)
{
    if (win) {
        fn_1_1E7F4(racer->playerNo[0]);
        fn_1_1E7F4(racer->playerNo[1]);
    }
    else {
        racer->unk3C = 1;
    }
}

extern const HuVecF lbl_1_rodata_210;

static inline s16 M741_RunnerModelId(M741_RUNNER *r)
{
    M741_CHARMODEL *chr = r ? &r->player.chr : NULL;
    M741_MODEL *model = &chr->model;
    s16 id = model->id;
    return id;
}

/* Update: the intro (players get on at 2.5 seconds, the wheels at 3, the go signal at 3.4,
   sparks at 4 and the machine starts at 4.3), then input from the pads or the computer,
   and at the end the players cheer or slump. */
void fn_1_3A18(M741_RACER *racer)
{
    HuVecF pos;
    M741_SPARKS *sparks;
    s16 id;

    if (racer->state == 0) {
        switch (racer->step) {
            case 0:
                if (lbl_1_bss_28 >= 2.5f) {
                    fn_1_14C88(&racer->runners[0]->player.chr, 0xAA004C, 10.0f, 0.0f, 0);
                    fn_1_14C88(&racer->runners[1]->player.chr, 0xAA004C, 10.0f, 0.0f, 0);
                    id = M741_RunnerModelId(racer->runners[0]);
                    Hu3DMotionShiftStartEndSet(id, 0.0f, 0.0f);
                    id = M741_RunnerModelId(racer->runners[1]);
                    Hu3DMotionShiftStartEndSet(id, 0.0f, 0.0f);
                    racer->step++;
                }
                break;
            case 1:
                if (lbl_1_bss_28 >= 3.0f) {
                    fn_1_167C(&racer->eases[0], 0.0f, 3.1415927f, fn_1_17FC(0.8f));
                    fn_1_167C(&racer->eases[1], 0.0f, 3.1415927f, fn_1_17FC(0.8f));
                    racer->step++;
                }
                break;
            case 2:
                if (lbl_1_bss_28 >= 3.4f) {
                    fn_1_1F6B0(&racer->mm.model, 0x40000002);
                    fn_1_1638(&racer->ease2, 1.0f, fn_1_17FC(1.0f));
                    racer->step++;
                    racer->state = 1;
                }
                break;
        }
    }
    switch (racer->step) {
        case 3:
            if (lbl_1_bss_28 < 4.0f) {
                break;
            }
            racer->target = 156.0f;
            pos = lbl_1_rodata_210;
            pos.z = 500.0f;
            sparks = fn_1_10D5C(sizeof(M741_SPARKS));
            if (sparks) {
                sparks = fn_1_A2AC(sparks, fn_1_F8F4(0x770019), &pos, racer->cam);
            }
            racer->step++;
        case 4:
            if (lbl_1_bss_28 >= 4.3f) {
                fn_1_211DC(&racer->body, 0x770006, fn_1_E0(0.5), 0.0f, 0x40000001);
                racer->step++;
            }
            break;
    }
    if (fn_1_1E22C() == 2) {
        if (fn_1_231D0((M741_PLAYER *)&racer->playerNo[0])) {
            fn_1_535C(racer, 0, fn_1_231FC((M741_PLAYER *)&racer->playerNo[0]));
        }
        else {
            fn_1_523C(racer, 0, (fn_1_23670((M741_PLAYER *)&racer->playerNo[0]) & 0x100) != 0);
        }
        if (fn_1_231D0((M741_PLAYER *)&racer->playerNo[1])) {
            fn_1_535C(racer, 1, fn_1_231FC((M741_PLAYER *)&racer->playerNo[1]));
        }
        else {
            fn_1_523C(racer, 1, (fn_1_23670((M741_PLAYER *)&racer->playerNo[1]) & 0x100) != 0);
        }
    }
    else {
        fn_1_5E60(&racer->deques[0]);
        fn_1_5E60(&racer->deques[1]);
        racer->rate = 0.0f;
    }
    if (fn_1_1E22C() == 4 && !racer->unk3D) {
        racer->unk3D = TRUE;
        if (!racer->unk3C) {
            fn_1_14C88(&racer->runners[0]->player.chr, 0xB00006, 10.0f, 0.0f, 0);
            fn_1_14C88(&racer->runners[1]->player.chr, 0xB00006, 10.0f, 0.0f, 0);
        }
        else {
            fn_1_14C88(&racer->runners[0]->player.chr, 0xAA0031, 10.0f, 0.0f, 0);
            fn_1_14C88(&racer->runners[1]->player.chr, 0xAA0031, 10.0f, 0.0f, 0);
        }
    }
    fn_1_41BC(racer);
    fn_1_4968(racer);
}

s32 fn_1_3FCC(M741_CDEQUE *dq, float window)
{
    return M741_CountRecent(dq, window);
}

/* A model's motion position from 0 to 1. */
float fn_1_416C(M741_MODEL *model)
{
    float end = fn_1_20738(model);
    return fn_1_2064C(model) / end;
}



/* The meter: the two players' presses in the last 2.5 seconds (75 makes full speed) drive
   its target; a lost team's machine falls to the ground instead. */
void fn_1_41BC(M741_RACER *racer)
{
    M741_EASE ease;
    HuVecF pos;
    M741_SPARKS *sparks;
    double dt;
    float r0;
    float r1;
    float rate;
    s32 n1;
    s32 se;

    if (racer->state >= 3) {
        return;
    }
    if (racer->state == 2) {
        dt = 0.016666666666666666 * 0.016666666666666666;
        racer->meterVel = racer->meterVel - dt * 980.0;
        racer->meter += racer->meterVel;
        if (racer->meter < 150.0f) {
            fn_1_210E8(&racer->body, 0x770005, 0x40000001);
            fn_1_1F6B0(&racer->body.model, 0x40000001);
            racer->moving = 0;
            fn_1_1638(&ease, 60.0f + 15.0f * ((150.0f - racer->meter) / 150.0f), 0);
            racer->ease = ease;
        }
        if (racer->meter < 0.0f) {
            racer->meter = 0.0f;
            racer->state = 3;
            racer->smoke->rise = 1.6666666f;
            pos = lbl_1_rodata_23C;
            pos.y = racer->meter;
            pos.z = 500.0f;
            fn_1_14C88(&racer->runners[0]->player.chr, 0xB00015, 10.0f, 0.0f, 0x40000001);
            fn_1_14C88(&racer->runners[1]->player.chr, 0xB00015, 10.0f, 0.0f, 0x40000001);
            fn_1_23218((M741_PLAYER *)&racer->playerNo[0], 2, 0x18);
            fn_1_23218((M741_PLAYER *)&racer->playerNo[1], 2, 0x18);
            if (racer->cam == 0) {
                se = 0x63D;
            }
            else {
                se = 0x63E;
            }
            fn_1_BA88(se);
            sparks = fn_1_10D5C(sizeof(M741_SPARKS));
            if (sparks) {
                sparks = fn_1_A2AC(sparks, fn_1_F8F4(0x770019), &pos, racer->cam);
            }
        }
        return;
    }
    r0 = M741_CountRecent(&racer->deques[0], 2.5f) / 75.0f;
    n1 = M741_CountRecent(&racer->deques[1], 2.5f);
    r1 = n1 / 75.0f;
    if (r0 >= 1.0f) {
        r0 = 0.0f;
    }
    if (r1 >= 1.0f) {
        r1 = 0.0f;
    }
    rate = (r0 + r1) * 0.5;
    rate *= 2.3076923f;
    if (rate > 1.0f) {
        rate = 1.0f;
    }
    racer->rate = rate;
    racer->target += 4.5f * rate;
    racer->meter = fn_1_A6BC(racer->meter, racer->target, 0.016666668f, 2.3f, 5.0f);
    if (!racer->done) {
        racer->progress = racer->meter;
    }
}

/* Draws the team at its meter height: the machine (bobbing while racing), its pedals and
   wheels, the runners held to the machine's chrR and chrL points, and its pedal motion. */
void fn_1_4968(M741_RACER *racer)
{
    HuVecF pos;
    HuVecF p;
    HuVecF hold;
    HuVecF smoke;
    float t;
    float frame;
    float bob;
    float len;
    float time;
    float r;
    s16 id;
    s32 se;
    M741_RUNNER *runner;

    pos = lbl_1_rodata_274;
    pos.y = racer->meter;
    pos.z = 500.0f;
    if (racer->state == 1) {
        t = lbl_1_bss_28 * 0.5f;
        t = t - floor(t);
        pos.y = pos.y + sin(2.0 * (3.141592653589793 * t)) * 20.0;
    }
    if (pos.y < 0.0f) {
        pos.y = 0.0f;
    }
    if (racer->moving == 0) {
        frame = fn_1_16B0(&racer->ease);
        fn_1_2052C(&racer->body.model, frame);
        id = racer->body.model.id;
        Hu3DMotionStartEndSet(id, frame, frame);
    }
    bob = fn_1_16B0(&racer->ease2);
    fn_1_2052C(&racer->models[2], 60.0f * bob);
    fn_1_1F798(&racer->body.model, &pos);
    fn_1_1F798(&racer->mm.model, &pos);
    p = pos;
    p.y = pos.y - sin(racer->eases[0].cur) * 30.000001907348633;
    fn_1_1F798(&racer->models[0], &p);
    p.y = pos.y - sin(racer->eases[1].cur) * 30.000001907348633;
    fn_1_1F798(&racer->models[1], &p);
    if (racer->state < 4) {
        fn_1_204DC(&racer->body.model, lbl_1_data_A0, &hold);
        runner = racer->runners[0];
        runner->goal = hold;
        fn_1_204DC(&racer->body.model, lbl_1_data_A5, &hold);
        runner = racer->runners[1];
        runner->goal = hold;
    }
    fn_1_50DC(racer, &pos);
    if (racer->smoke) {
        smoke = pos;
        smoke.y += 150.0f;
        fn_1_A1A4(racer->smoke, &smoke);
    }
    if (racer->state == 1) {
        if (fn_1_2097C(&racer->mm.model)) {
            if (racer->cam == 0) {
                se = 0x637;
            }
            else {
                se = 0x638;
            }
            fn_1_BA88(se);
            if (--racer->pedalTurns <= 0) {
                time = fn_1_17FC(0.1f);
                fn_1_211DC(&racer->mm, 0x770011, fn_1_17FC(0.1f), time, 0);
                fn_1_1F6B0(&racer->mm.model, 0x40000001);
                racer->pedalTurns = 1;
                racer->unk10 = 0;
                racer->pedalSpeed = 1.0f + 2.0f * racer->rate;
            }
            else {
                fn_1_211DC(&racer->mm, 0x770016, 0.0f, 0.0f, 0);
                racer->pedalSpeed *= 0.9f;
            }
        }
        else if (racer->unk10 == 0 && racer->rate > 0.95) {
            len = fn_1_20738(&racer->mm.model);
            r = fn_1_2064C(&racer->mm.model) / len;
            if (r > 0.4f) {
                len = fn_1_20738(&racer->mm.model);
                r = fn_1_2064C(&racer->mm.model) / len;
                if (r < 0.5f) {
                    racer->unk10 = 1;
                    id = racer->mm.model.id;
                    Hu3DMotionStartEndSet(id, 0.0f, fn_1_2064C(&racer->mm.model));
                    time = fn_1_17FC(0.1f);
                    racer->pedalSpeed = 4.0f + 2.0f * racer->rate;
                    racer->pedalTurns += 2;
                    fn_1_211DC(&racer->mm, 0x770016, time, 0.0f, 0);
                }
            }
        }
        id = racer->mm.model.id;
        Hu3DData[id].motWork.speed = racer->pedalSpeed;
        id = racer->mm.model.id;
        Hu3DData[id].motShiftWork.speed = racer->pedalSpeed;
        if (racer->eases[0].count <= racer->eases[0].max) {
            fn_1_14C88(&racer->runners[0]->player.chr, 0xAA004C, 0.0f, 0.0f, 0x40000002);
            len = fn_1_20738(&racer->runners[0]->player.chr.model);
            fn_1_14DB4(&racer->runners[0]->player.chr, len * sin(fn_1_16B0(&racer->eases[0])));
        }
        if (racer->eases[1].count <= racer->eases[1].max) {
            fn_1_14C88(&racer->runners[1]->player.chr, 0xAA004C, 0.0f, 0.0f, 0x40000002);
            len = fn_1_20738(&racer->runners[1]->player.chr.model);
            fn_1_14DB4(&racer->runners[1]->player.chr, len * sin(fn_1_16B0(&racer->eases[1])));
        }
    }
}

/* Moves the team's camera tags to pos (one to the left, 300 up), easing the height. */
void fn_1_50DC(M741_RACER *racer, HuVecF *pos)
{
    HuVecF p = *pos;

    p.x -= 1.0f;
    p.y += 300.0f;
    if (racer->state == 4) {
        fn_1_140F8(&racer->tags[0], &p);
        fn_1_140F8(&racer->tags[1], &p);
    }
    else {
        racer->tags[0].v[0] = p.x;
        racer->tags[0].v[2] = p.z;
        racer->tags[0].v[1] = fn_1_A6BC(racer->tags[0].v[1], p.y, 0.016666668f, 10.2f, 0.3f);
        racer->pos = p;
        fn_1_1406C(&racer->tags[1], &racer->tags[0]);
    }
}

void fn_1_51E8(M741_CDEQUE *dq)
{
    M741_PressAdd(dq);
}

/* A pad press for player no: its time is kept, and the player's pedal turns. */
void fn_1_523C(M741_RACER *racer, s32 no, u8 pressed)
{
    if (pressed) {
        switch (no) {
            case 0:
                M741_PressAdd(&racer->deques[0]);
                break;
            case 1:
                M741_PressAdd(&racer->deques[1]);
                break;
        }
        if (racer->eases[no].count > racer->eases[no].max) {
            fn_1_167C(&racer->eases[no], 0.0f, 3.1415927f, fn_1_17FC(0.2f));
        }
    }
}

/* A computer press for player no: presses come at a random rate by level (3-5, 5-7.5,
   6.5-10 or 9-11.8 a second). */
void fn_1_535C(M741_RACER *racer, s32 no, s32 level)
{
    s32 *wait;
    u8 fire;
    u8 f;
    float rate;

    if (no == 0) {
        wait = &racer->comWait[0];
    }
    else {
        wait = &racer->comWait[1];
    }
    fire = FALSE;
    if (*wait > 0) {
        if (--*wait == 0) {
            fire = TRUE;
        }
    }
    f = fire;
    if (f) {
        switch (no) {
            case 0:
                M741_PressAdd(&racer->deques[0]);
                break;
            case 1:
                M741_PressAdd(&racer->deques[1]);
                break;
        }
        if (racer->eases[no].count > racer->eases[no].max) {
            fn_1_167C(&racer->eases[no], 0.0f, 3.1415927f, fn_1_17FC(0.2f));
        }
    }
    if (*wait <= 0) {
        rate = 1.0f;
        switch (level) {
            default:
            case 0:
                rate = fn_1_24680(3.0f, 5.0f);
                break;
            case 1:
                rate = fn_1_24680(5.0f, 7.5f);
                break;
            case 2:
                rate = fn_1_24680(6.5f, 10.0f);
                break;
            case 3:
                rate = fn_1_24680(9.0f, 11.8f);
                break;
        }
        *wait = fn_1_E0(1.0 / rate);
    }
}

/* Whether the other player of the pair (no 0 asks about the second) is a person. */
u8 fn_1_55B8(M741_RACER *racer, s32 no)
{
    switch (no) {
        case 0:
            return !fn_1_231D0((M741_PLAYER *)&racer->playerNo[1]);
        case 1:
            return !fn_1_231D0((M741_PLAYER *)&racer->playerNo[0]);
    }
    return FALSE;
}

/* At the end: the machine stops, and the two players get off at -100 and 100. */
void fn_1_5634(M741_RACER *racer)
{
    s16 id;
    M741_RUNNER *r0;
    M741_RUNNER *r1;

    racer->state = 4;
    racer->meter = 0.0f;
    fn_1_1F6B0(&racer->mm.model, 0x40000001);
    fn_1_1F678(&racer->mm.model, 0x40000002);
    fn_1_1F678(&racer->body.model, 0x40000002);
    fn_1_210E8(&racer->body, 0x770005, 0);
    id = racer->body.model.id;
    Hu3DMotionStartEndSet(id, 0.0f, 0.0f);
    fn_1_2052C(&racer->body.model, 0.0f);
    if (!lbl_1_bss_84) {
        lbl_1_data_AC.x = -100.0f;
        lbl_1_data_AC.z = 900.0f;
        lbl_1_bss_84 = TRUE;
    }
    if (!lbl_1_bss_85) {
        lbl_1_data_B8.x = lbl_1_rodata_2DC[0];
        lbl_1_data_B8.z = 900.0f;
        lbl_1_bss_85 = TRUE;
    }
    r0 = racer->runners[0];
    r0->goal = lbl_1_data_AC;
    r1 = racer->runners[1];
    r1->goal = lbl_1_data_B8;
    fn_1_14BB8(&racer->runners[0]->player.chr, 0xB00000, 0);
    fn_1_14BB8(&racer->runners[1]->player.chr, 0xB00000, 0);
}

/* auto_ptr<T> destructor for a T with no destructor of its own */
void **fn_1_5844(void **ptr, s16 del)
{
    if (ptr) {
        fn_1_10E5C(*ptr);
        if (del > 0) {
            fn_1_10E5C(ptr);
        }
    }
    return ptr;
}

/* auto_ptr<M741_STREAM> destructor */
M741_STREAM **fn_1_5898(M741_STREAM **ptr, s16 del)
{
    M741_STREAM *stream;

    if (ptr) {
        if (stream = *ptr) {
            fn_1_22E04(&stream->particles, -1);
            fn_1_10E5C(stream);
        }
        if (del > 0) {
            fn_1_10E5C(ptr);
        }
    }
    return ptr;
}

M741_EASE *fn_1_590C(M741_EASE *ease)
{
    fn_1_1638(ease, 0.0f, 0);
    return ease;
}

/* auto_ptr<M741_RUNNER> destructor: deletes the runner through its own vtable. */
M741_RUNNER **fn_1_5950(M741_RUNNER **ptr, s16 del)
{
    M741_RUNNER *r;

    if (ptr) {
        r = *ptr;
        if (r) {
            r = ((M741_RUNNER *(*)(M741_RUNNER *, s16))r->vtbl[7])(r, 1);
        }
        if (del > 0) {
            fn_1_10E5C(ptr);
        }
    }
    return ptr;
}

/* deque<float> destructor */
M741_CDEQUE *fn_1_59CC(M741_CDEQUE *dq, s16 del)
{
    if (dq) {
        fn_1_5BB0(dq);
        if (&dq->map && &dq->map && dq->map.data) {
            fn_1_10E5C(dq->map.data);
        }
        if (del > 0) {
            fn_1_10E5C(dq);
        }
    }
    return dq;
}

M741_DQITER fn_1_5A58(M741_CDEQUE *dq, u32 index)
{
    return M741_DequeAt(dq, index);
}

/* deque destruction: destroys the elements and frees every block but the last. */
void fn_1_5BB0(M741_CDEQUE *dq)
{
    M741_DQITER last;
    M741_DQITER first;
    M741_MAPITER end;
    M741_MAPITER it;

    if (dq->map.size) {
        last = fn_1_6AB0(dq, dq->start + dq->size);
        first = fn_1_6AB0(dq, dq->start);
        fn_1_6C08(dq, &first, &last);
        end = M741_MapEnd(&dq->map);
        M741_MapDec(&end);
        it = M741_MapBegin(&dq->map);
        while (it.idx != end.idx) {
            fn_1_10E5C(*it.ptr);
            M741_MapInc(&it);
        }
    }
}

/* deque::clear: destroys the elements, keeps two blocks and recentres start. */
void fn_1_5E60(M741_CDEQUE *dq)
{
    M741_DQITER last;
    M741_DQITER first;
    u32 n;

    if (dq->map.size) {
        last = fn_1_6AB0(dq, dq->start + dq->size);
        first = fn_1_6AB0(dq, dq->start);
        fn_1_6C08(dq, &first, &last);
        dq->size = 0;
        n = dq->map.size - 2;
        while (n) {
            M741_MapPopFree(dq);
            n--;
        }
        dq->start = dq->blockSize >> 1;
    }
}

/* deque::pop_back: frees blocks past one and a half spare, and recentres when empty. */
void fn_1_5FAC(M741_CDEQUE *dq)
{
    u32 idx;
    void **slot;
    float *elem;
    u32 mapSize;
    u32 used;
    u32 n;

    idx = dq->start + (dq->size - 1);
    slot = fn_1_6FB0(&dq->map, idx / dq->blockSize);
    elem = (float *)*slot + idx % dq->blockSize;
    dq->size--;
    while (TRUE) {
        mapSize = dq->map.size;
        used = dq->blockSize * (mapSize - 1);
        if (used - (dq->start + dq->size) < (dq->blockSize * 3) >> 1) {
            break;
        }
        M741_MapPopFree(dq);
    }
    if (dq->size == 0) {
        n = dq->map.size - 2;
        while (n) {
            M741_MapPopFree(dq);
            n--;
        }
        dq->start = dq->blockSize >> 1;
    }
}

/* deque<float>::push_front */
void fn_1_6134(M741_CDEQUE *dq, float *value)
{
    u32 max = 0x3FFFFFFF;
    s32 blocksAdded;
    M741_BLOCKMAP spare;
    u32 start;
    u8 grown;
    float *p;
    void **slot;

    if (dq->size > max - 1) {
        fprintf(M741_STDERR, lbl_1_data_F4);
        fn_800F6464();
    }
    if (dq->map.size == 0) {
        fn_1_7018(&dq->map, 2);
        fn_1_723C(&dq->map, 1, NULL);
    }
    blocksAdded = 0;
    start = dq->start;
    spare.cap = 0;
    spare.size = 0;
    spare.head = 0;
    spare.data = NULL;
    grown = FALSE;
    if (dq->start == 0) {
        grown = fn_1_644C(dq, start, &spare, &blocksAdded, 1);
    }
    else {
        dq->start--;
    }
    if (dq->start < dq->blockSize) {
        p = (float *)dq->map.data[dq->map.head] + dq->start;
        if (p) {
            *p = *value;
        }
    }
    else {
        slot = fn_1_6FB0(&dq->map, dq->start / dq->blockSize);
        p = (float *)*slot + dq->start % dq->blockSize;
        if (p) {
            *p = *value;
        }
    }
    dq->size++;
    while (dq->start >= (dq->blockSize * 3) >> 1) {
        fn_1_10E5C(dq->map.data[dq->map.head]);
        fn_1_6FDC(&dq->map);
        dq->start -= dq->blockSize;
    }
    if (spare.data) {
        fn_1_10E5C(spare.data);
    }
}

M741_BLOCKMAP *fn_1_6380(M741_BLOCKMAP *map, s16 del)
{
    if (map) {
        if (map && map->data) {
            fn_1_10E5C(map->data);
        }
        if (del > 0) {
            fn_1_10E5C(map);
        }
    }
    return map;
}

M741_CDEQUE *fn_1_63F4(M741_CDEQUE *dq, u8 *alloc)
{
    M741_BLOCKMAP *map;

    dq->blockSize = lbl_1_rodata_2E8;
    map = &dq->map;
    map->cap = 0;
    map->size = 0;
    map->head = 0;
    map->data = NULL;
    dq->start = 0;
    dq->size = 0;
    return dq;
}

/* deque::push_front with start at 0: adds blocks at the front of the map until n more
   elements fit (the old map goes to spare when the map is full), and returns whether it
   swapped. */
u8 fn_1_644C(M741_CDEQUE *dq, u32 unused, M741_BLOCKMAP *spare, s32 *blocksAdded, u32 n)
{
    u8 swapped = FALSE;
    s32 need = n - dq->start;
    void *block;
    u32 newCap;
    void **data;
    void **dst;
    M741_MAPITER end;
    M741_MAPITER it;
    M741_MAPITER4 first;
    M741_MAPITER4 last;
    u8 tag;

    while (TRUE) {
        block = fn_1_10D5C(dq->blockSize * 4);
        if (block == NULL) {
            fprintf(M741_STDERR, lbl_1_data_132);
            fn_800F6464();
        }
        if (!swapped && dq->map.size == dq->map.cap) {
            fn_1_7860(&dq->map, spare);
            swapped = TRUE;
            newCap = spare->cap * 2;
            if (newCap > fn_1_90F4((M741_CDEQUE *)&dq->map)) {
                fprintf(M741_STDERR, lbl_1_data_114);
                fn_800F6464();
            }
            if (newCap > dq->map.cap) {
                data = fn_1_10D5C(newCap * 4);
                if (data == NULL) {
                    fprintf(M741_STDERR, lbl_1_data_132);
                    fn_800F6464();
                }
                if (dq->map.data) {
                    dst = data;
                    end = M741_MapEnd(&dq->map);
                    it = M741_MapBegin(&dq->map);
                    while (it.idx != end.idx) {
                        *dst = *it.ptr;
                        M741_MapInc(&it);
                        dst++;
                    }
                    if (dq->map.data) {
                        fn_1_10E5C(dq->map.data);
                    }
                }
                dq->map.cap = newCap;
                dq->map.data = data;
                dq->map.head = 0;
            }
            end = M741_MapEnd(spare);
            it = M741_MapBegin(spare);
            first.map = it.map;
            first.idx = it.idx;
            first.ptr = it.ptr;
            last.map = end.map;
            last.idx = end.idx;
            last.ptr = end.ptr;
            tag = lbl_1_bss_86;
            fn_1_74C8(&dq->map, &first, &last, &tag);
        }
        fn_1_8D9C(&dq->map, &block);
        (*blocksAdded)++;
        dq->start += dq->blockSize;
        if (need <= dq->blockSize) {
            if (dq->size) {
                dq->start -= n;
            }
            else {
                dq->start = (dq->blockSize * (dq->map.size - 1) - n) >> 1;
            }
            break;
        }
        need -= dq->blockSize;
    }
    return swapped;
}

M741_DQITER fn_1_6AB0(M741_CDEQUE *dq, u32 index)
{
    return M741_DequeAt(dq, index);
}

/* Destroys the floats in [first, last), block by block (they need nothing done). */
void fn_1_6C08(M741_CDEQUE *dq, M741_DQITER *first, M741_DQITER *last)
{
    u32 n;
    u32 ofs;
    u32 block;
    u32 stop;
    u32 *stopp;
    M741_MAPITER m;
    float *base;
    float *p;
    float *blockEnd;

    if (first->cur == last->cur) {
        return;
    }
    n = last->index - first->index;
    ofs = first->index;
    block = ofs / dq->blockSize;
    ofs = ofs % dq->blockSize;
    stop = ofs + n;
    if (stop < dq->blockSize) {
        stopp = &stop;
    }
    else {
        stopp = &dq->blockSize;
    }
    stop = *stopp;
    m = M741_MapBegin(&dq->map);
    M741_MapAdd(&m, block);
    base = *m.ptr;
    for (p = base + ofs; p < base + stop; p++) { }
    n -= stop - ofs;
    if (n == 0) {
        return;
    }
    M741_MapInc(&m);
    while (n >= dq->blockSize) {
        base = *m.ptr;
        blockEnd = base + dq->blockSize;
        for (p = base; p < blockEnd; p++) { }
        M741_MapInc(&m);
        n -= dq->blockSize;
    }
    if (n) {
        base = *m.ptr;
        for (p = base; p < base + n; p++) { }
    }
}

asm void fn_1_6F34(void)
{
    nofralloc
    subi r3, r3, 0x18
    b fn_1_26AC
}

asm void fn_1_6F3C(void)
{
    nofralloc
    subi r3, r3, 0x18
    b fn_1_34BC
}

M741_BLOCKMAP *fn_1_6F44(M741_BLOCKMAP *map, s16 del)
{
    if (map) {
        if (map->data) {
            fn_1_10E5C(map->data);
        }
        if (del > 0) {
            fn_1_10E5C(map);
        }
    }
    return map;
}

/* The block map slot i places after head. */
void **fn_1_6FB0(M741_BLOCKMAP *map, u32 i)
{
    i += map->head;
    if (i >= map->cap) {
        i -= map->cap;
    }
    return map->data + i;
}

/* __cdeque::pop_front */
void fn_1_6FDC(M741_BLOCKMAP *map)
{
    map->size--;
    map->head++;
    if (map->head >= map->cap) {
        map->head -= map->cap;
    }
}

/* __cdeque<float *>::reserve: grows the map to n slots, copying the blocks to the front. */
void fn_1_7018(M741_BLOCKMAP *map, u32 n)
{
    u32 cap;
    void **data;
    void **dst;
    M741_MAPITER end;
    M741_MAPITER it;

    if (n > fn_1_90F4((M741_CDEQUE *)map)) {
        fprintf(M741_STDERR, lbl_1_data_114);
        fn_800F6464();
    }
    cap = map->cap;
    if (n > cap) {
        data = fn_1_10D5C(n * 4);
        if (data == NULL) {
            fprintf(M741_STDERR, lbl_1_data_132);
            fn_800F6464();
        }
        if (map->data) {
            dst = data;
            end = M741_MapEnd(map);
            it = M741_MapBegin(map);
            while (it.idx != end.idx) {
                *dst = *it.ptr;
                M741_MapInc(&it);
                dst++;
            }
            if (map->data) {
                fn_1_10E5C(map->data);
            }
        }
        map->cap = n;
        map->data = data;
        map->head = 0;
    }
}

/* __cdeque<float *>::resize(n, value) */
void fn_1_723C(M741_BLOCKMAP *map, u32 n, void *value)
{
    M741_MAPITER end;
    M741_MAPITER first;
    M741_MAPITER last;
    M741_MAPITER result;
    u32 size;

    size = map->size;
    if (n > size) {
        end = M741_MapEnd(map);
        fn_1_7DC8(map, &end, n - map->size, &value);
    }
    else {
        size = map->size;
        if (n < size) {
            first = M741_MapBegin(map);
            M741_MapAdd(&first, n);
            last = M741_MapEnd(map);
            result = fn_1_78D4(map, &first, &last);
        }
    }
}

/* __cdeque<float *>::assign(first, last) */
void fn_1_74C8(M741_BLOCKMAP *map, M741_MAPITER4 *first, M741_MAPITER4 *last, u8 *tag)
{
    M741_MAPITER4 f;
    M741_MAPITER4 l;
    u32 n;
    void **dst;
    void **old;

    f = *first;
    l = *last;
    n = l.idx - f.idx;
    if (n > M741_MapMax()) {
        fprintf(M741_STDERR, lbl_1_data_154);
        fn_800F6464();
    }
    if (n <= map->cap) {
        dst = map->data;
        f = *first;
        l = *last;
        while (!(f.idx == l.idx)) {
            *dst = *f.ptr;
            M741_MapInc((M741_MAPITER *)&f);
            dst++;
        }
        map->head = 0;
        map->size = n;
    }
    else {
        old = map->data;
        dst = fn_1_10D5C(n * 4);
        if (dst == NULL) {
            fprintf(M741_STDERR, lbl_1_data_132);
            fn_800F6464();
        }
        map->data = dst;
        dst = map->data;
        f = *first;
        l = *last;
        while (!(f.idx == l.idx)) {
            *dst = *f.ptr;
            M741_MapInc((M741_MAPITER *)&f);
            dst++;
        }
        if (old) {
            fn_1_10E5C(old);
        }
        map->cap = n;
        map->size = n;
        map->head = 0;
    }
}

/* __cdeque::swap */
void fn_1_7860(M741_BLOCKMAP *a, M741_BLOCKMAP *b)
{
    u32 tmp;
    u32 t1;
    u32 t2;
    void **t3;

    if (a != b) {
        tmp = a->cap;
        a->cap = b->cap;
        b->cap = tmp;
        t1 = a->size;
        a->size = b->size;
        b->size = t1;
        t2 = a->head;
        a->head = b->head;
        b->head = t2;
        t3 = a->data;
        a->data = b->data;
        b->data = t3;
    }
}

/* __cdeque<float *>::erase(first, last): moves whichever side is shorter. */
M741_MAPITER fn_1_78D4(M741_BLOCKMAP *map, M741_MAPITER *first, M741_MAPITER *last)
{
    M741_MAPITER begin;
    M741_MAPITER end;
    M741_MAPITER src;
    M741_MAPITER dst;
    void **d;
    u32 before;
    u32 after;
    u32 n;

    if (first->idx == last->idx) {
        return *first;
    }
    begin = M741_MapBegin(map);
    before = first->idx - begin.idx;
    end = M741_MapEnd(map);
    after = end.idx - last->idx;
    n = last->idx - first->idx;
    if (before < after) {
        if (before) {
            dst = *last;
            src = *first;
            while (src.idx != begin.idx) {
                M741_MapDec(&dst);
                d = dst.ptr;
                M741_MapDec(&src);
                *d = *src.ptr;
            }
        }
        map->head += n;
        if (map->head >= map->cap) {
            map->head -= map->cap;
        }
    }
    else if (after) {
        dst = *first;
        end = M741_MapEnd(map);
        src = *last;
        while (src.idx != end.idx) {
            *dst.ptr = *src.ptr;
            M741_MapInc(&src);
            M741_MapInc(&dst);
        }
    }
    map->size -= n;
    return *first;
}

/* __cdeque<float *>::insert(pos, n, value): opens the gap on the shorter side, or moves
   everything to a new buffer of at least double the size. */
void fn_1_7DC8(M741_BLOCKMAP *map, M741_MAPITER *pos, u32 n, void **value)
{
    u32 max;
    u32 before;
    u32 after;
    u32 newSize;
    u32 newCap;
    u32 *capp;
    u32 cnt;
    void **data;
    void **p;
    M741_MAPITER begin;
    M741_MAPITER end;
    M741_MAPITER src;
    M741_MAPITER dst;
    M741_MAPITER lim;

    if (n == 0) {
        return;
    }
    max = M741_MapMax();
    if (n > max || map->size > max - n) {
        fprintf(M741_STDERR, lbl_1_data_171);
        fn_800F6464();
    }
    if (map->size + n <= map->cap) {
        begin = M741_MapBegin(map);
        before = pos->idx - begin.idx;
        end = M741_MapEnd(map);
        after = end.idx - pos->idx;
        if (before < after) {
            if (map->head >= n) {
                map->head -= n;
            }
            else {
                map->head = map->cap - (n - map->head);
            }
            if (before == 0) {
                cnt = n;
                dst = M741_MapBegin(map);
                while (cnt) {
                    *dst.ptr = *value;
                    M741_MapInc(&dst);
                    cnt--;
                }
            }
            else {
                begin = M741_MapBegin(map);
                lim = begin;
                M741_MapAdd(&lim, before + n);
                src = begin;
                M741_MapAdd(&src, n);
                dst = begin;
                while (src.idx != lim.idx) {
                    *dst.ptr = *src.ptr;
                    M741_MapInc(&src);
                    M741_MapInc(&dst);
                }
                cnt = n;
                dst = begin;
                M741_MapAdd(&dst, before);
                while (cnt) {
                    *dst.ptr = *value;
                    M741_MapInc(&dst);
                    cnt--;
                }
            }
        }
        else {
            end = M741_MapEnd(map);
            if (after == 0) {
                cnt = n;
                dst = end;
                while (cnt) {
                    *dst.ptr = *value;
                    M741_MapInc(&dst);
                    cnt--;
                }
            }
            else {
                src = end;
                dst = end;
                M741_MapAdd(&dst, n);
                lim = begin;
                M741_MapAdd(&lim, before);
                while (src.idx != lim.idx) {
                    M741_MapDec(&dst);
                    M741_MapDec(&src);
                    *dst.ptr = *src.ptr;
                }
                cnt = n;
                dst = lim;
                while (cnt) {
                    *dst.ptr = *value;
                    M741_MapInc(&dst);
                    cnt--;
                }
            }
        }
        map->size += n;
    }
    else {
        newSize = map->size + n;
        if (map->cap < lbl_1_data_150) {
            capp = &lbl_1_data_150;
        }
        else {
            capp = &map->cap;
        }
        newCap = *capp;
        while (newSize > newCap) {
            newCap *= 2;
        }
        begin = M741_MapBegin(map);
        before = pos->idx - begin.idx;
        data = fn_1_10D5C(newCap * 4);
        if (data == NULL) {
            fprintf(M741_STDERR, lbl_1_data_132);
            fn_800F6464();
        }
        if (before) {
            p = data;
            lim = *pos;
            src = M741_MapBegin(map);
            while (src.idx != lim.idx) {
                *p = *src.ptr;
                M741_MapInc(&src);
                p++;
            }
        }
        cnt = n;
        p = data + before;
        while (cnt) {
            *p++ = *value;
            cnt--;
        }
        if (before < map->size) {
            p = data + before + n;
            end = M741_MapEnd(map);
            src = *pos;
            while (src.idx != end.idx) {
                *p = *src.ptr;
                M741_MapInc(&src);
                p++;
            }
        }
        if (map->data) {
            fn_1_10E5C(map->data);
        }
        map->data = data;
        map->size = newSize;
        map->cap = newCap;
        map->head = 0;
    }
}

/* __cdeque<float *>::push_front(value), doubling the map when full */
void fn_1_8D9C(M741_BLOCKMAP *map, void **value)
{
    u32 newCap;
    u32 *capp;
    void **data;
    void **dst;
    u32 count;
    M741_MAPITER end;
    M741_MAPITER it;

    if (map->size == M741_MapMax()) {
        fprintf(M741_STDERR, lbl_1_data_18E);
        fn_800F6464();
    }
    if (map->size < map->cap) {
        if (map->head) {
            map->head--;
        }
        else {
            map->head = map->cap - 1;
        }
        map->data[map->head] = *value;
        map->size++;
    }
    else {
        if (map->cap < lbl_1_data_14C) {
            capp = &lbl_1_data_14C;
        }
        else {
            capp = &map->cap;
        }
        newCap = *capp;
        if (map->size + 1 > newCap) {
            newCap *= 2;
        }
        data = fn_1_10D5C(newCap * 4);
        if (data == NULL) {
            fprintf(M741_STDERR, lbl_1_data_132);
            fn_800F6464();
        }
        count = 0;
        data[0] = *value;
        count++;
        if (map->size) {
            dst = data + 1;
            end = M741_MapEnd(map);
            it = M741_MapBegin(map);
            while (it.idx != end.idx) {
                *dst = *it.ptr;
                M741_MapInc(&it);
                dst++;
            }
        }
        if (map->data) {
            fn_1_10E5C(map->data);
        }
        map->data = data;
        map->size++;
        map->cap = newCap;
        map->head = 0;
    }
}

/* deque<T *>::max_size: min(0x7FFFFFFF, 0x3FFFFFFF). */
u32 fn_1_90F4(M741_CDEQUE *dq)
{
    u32 b = 0x3FFFFFFF;
    u32 a = 0x7FFFFFFF;
    u32 *p;

    if (a < b) {
        p = &a;
    }
    else {
        p = &b;
    }
    return *p;
}

void fn_1_9154(void)
{
    lbl_1_bss_78 = fn_1_F4(2);
    lbl_1_bss_7C = 210;
    lbl_1_bss_80 = 210;
}

/* auto_ptr<M741_SCOREBOX>::reset (its vtbl is at 0, entry 2 deletes). */
static inline void M741_BoxReset(M741_SCOREBOX **slot, M741_SCOREBOX *box)
{
    M741_SCOREBOX *old;

    if (*slot != box) {
        old = *slot;
        if (old) {
            old = ((M741_SCOREBOX *(*)(M741_SCOREBOX *, s16))(*(void ***)old)[2])(old, 1);
        }
        *slot = box;
    }
}

/* The two score boxes (team 0 at x 152, team 1 at 424) with a speed display in each. */
void fn_1_91A4(void)
{
    M741_SCOREBOX *box;
    M741_SCOREBOX *b0;
    M741_SCOREBOX *b1;
    float y;
    s32 i;

    box = fn_1_10D5C(0x2C);
    if (box) {
        box = fn_1_27130(box, 0x80, 0x30);
    }
    M741_BoxReset(&lbl_1_bss_94, box);
    box = fn_1_10D5C(0x2C);
    if (box) {
        box = fn_1_27130(box, 0x80, 0x30);
    }
    M741_BoxReset(&lbl_1_bss_A4, box);
    fn_1_279D4(lbl_1_bss_94, 0);
    fn_1_279D4(lbl_1_bss_A4, 1);
    fn_1_2761C(lbl_1_bss_94, 152.0f, -1000000.0f);
    fn_1_2761C(lbl_1_bss_A4, 424.0f, -1000000.0f);
    fn_1_27A14(lbl_1_bss_94, 1.0f);
    fn_1_27A14(lbl_1_bss_A4, 1.0f);
    for (i = 0; i < 2; i++) {
        lbl_1_bss_AC[i] = MgScoreCreate(0xBA001A, 0xBA001E, 0);
        MgScoreDigitNumSet(lbl_1_bss_AC[i], 4);
        MgScoreSpeedSet(lbl_1_bss_AC[i], 2);
        MgScoreDispOff(lbl_1_bss_AC[i]);
        MgScoreColorSet(lbl_1_bss_AC[i], 0xFF, 0xD8, 0x15);
    }
    b0 = lbl_1_bss_94;
    MgScorePosSet(lbl_1_bss_AC[0], 16.0f + fn_1_27488(b0), fn_1_27480(lbl_1_bss_94));
    b1 = lbl_1_bss_A4;
    MgScorePosSet(lbl_1_bss_AC[1], 16.0f + fn_1_27488(b1), fn_1_27480(lbl_1_bss_A4));
    lbl_1_bss_A8 = TRUE;
}

/* Team no's speed from its progress: progress / 100 - 1.5, at least 0. */
float fn_1_950C(s32 no)
{
    M741_RACER *racer = lbl_1_bss_2C[no];
    float v = racer->progress;

    v /= 100.0f;
    v -= 1.5f;
    if (v < 0.0f) {
        v = 0.0f;
    }
    return v;
}

static inline float M741_Speed(s32 no)
{
    M741_RACER *racer = lbl_1_bss_2C[no];
    float v = racer->progress;

    v /= 100.0f;
    v -= 1.5f;
    if (v < 0.0f) {
        v = 0.0f;
    }
    return v;
}

/* Shows both teams' speed once the boxes exist. */
void fn_1_95B4(void)
{
    if (lbl_1_bss_A8) {
        MgScoreValueSet(lbl_1_bss_AC[0], M741_Speed(0));
        MgScoreValueSet(lbl_1_bss_AC[1], M741_Speed(1));
        MgScoreDispOn(lbl_1_bss_AC[0]);
        MgScoreDispOn(lbl_1_bss_AC[1]);
        MgScoreTPLvlSet(lbl_1_bss_AC[0], 1.0f);
        MgScoreTPLvlSet(lbl_1_bss_AC[1], 1.0f);
    }
}

void fn_1_97AC(void)
{
    lbl_1_bss_A8 = FALSE;
}

/* Static init: two auto_ptr globals, destroyed at exit. */
void fn_1_97C0(void)
{
    lbl_1_bss_94 = NULL;
    fn_1_10B8C(&lbl_1_bss_94, (void (*)(void *, s32))fn_1_984C, &lbl_1_bss_88);
    lbl_1_bss_A4 = NULL;
    fn_1_10B8C(&lbl_1_bss_A4, (void (*)(void *, s32))fn_1_984C, &lbl_1_bss_98);
}

/* from m727DLL/game:fn_1_FE0 */
void **fn_1_984C(void **ptr, s16 del)
{
    void *obj;
    if (ptr) {
        obj = *ptr;
        if (obj) {
            obj = M741_VDEL(obj, 1);
        }
        if (del > 0) {
            fn_1_10E5C(ptr);
        }
    }
    return ptr;
}

M741_STREAM *fn_1_98C8(M741_STREAM *stream, ANIMDATA *anim, s32 cam)
{
    HuVecF pos;
    HU3D_PARTICLE_DATA *d;
    HU3D_PARTICLE_DATA *end;
    s16 id;
    s32 i;

    fn_1_22D68(&stream->particles, fn_1_9CC0, anim, 96);
    pos = lbl_1_rodata_310[0];
    fn_1_1F798(&stream->particles.model, &pos);
    fn_1_1FA0C(&stream->particles.model, 3);
    fn_1_22FC4(&stream->particles, 0.0f);
    fn_1_23008(&stream->particles, 0.0f);
    fn_1_1FA44(&stream->particles.model, 1 << cam);
    stream->particles.user = stream;
    id = stream->particles.model.id;
    Hu3DParticleColSet(id, 0xFF, 0xFF, 0xFF);
    Hu3DParticleBlendModeSet(id, 0);
    stream->pos.x = 0.0f;
    stream->pos.y = 0.0f;
    stream->pos.z = 0.0f;
    stream->dir.x = 0.0f;
    stream->dir.y = 0.0f;
    stream->dir.z = 0.0f;
    stream->speed = 0.0f;
    stream->rise = 0.0f;
    d = fn_1_22EB4(&stream->particles);
    end = fn_1_22F04(&stream->particles);
    for (i = 0; d != end; d++, i++) {
        fn_1_9A90(stream, d);
        d->scale = 0.0f;
    }
    return stream;
}

void fn_1_9A90(M741_STREAM *stream, HU3D_PARTICLE_DATA *d)
{
    M741_PuffReset(stream, d);
}

/* Per puff: 0 starts (two a frame while the stream runs) with a grey of 40-80%, 1 fades
   in and grows to 30, 2 fades out and restarts; all drift and spin. */
void fn_1_9CC0(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    M741_STREAM *stream = fn_1_2304C(particle);
    HU3D_PARTICLE_DATA *d = fn_1_22EB4(&stream->particles);
    HU3D_PARTICLE_DATA *end = fn_1_22F04(&stream->particles);
    s32 started = 0;
    s32 alpha;
    s32 grey;
    GXColor color;

    for (; d != end; d++) {
        switch (d->time) {
            case 0:
                if (stream->speed <= 0.0f) {
                    break;
                }
                if (started >= 2) {
                    continue;
                }
                started++;
                d->time++;
                d->pos.x = d->pos.x + 100.0 * (0.3 * fn_1_24680(-1.0f, 1.0f));
                grey = 255.0f * fn_1_24680(0.4f, 0.8f);
                color = lbl_1_rodata_38C;
                color.r = grey;
                color.g = grey;
                color.b = grey;
                d->color = color;
            case 1:
                alpha = d->color.a + 8;
                if (alpha < 256) {
                    d->color.a = alpha;
                    d->scale += 3.0f;
                    if (d->scale > 30.000002f) {
                        d->scale = 30.000002f;
                    }
                    break;
                }
                d->time++;
                d->color.a = 0xFF;
            case 2:
                d->color.a = d->color.a - d->parManId;
                if (d->color.a <= 12) {
                    M741_PuffReset(stream, d);
                    continue;
                }
                break;
        }
        d->zRot += 0.017453292f;
        PSVECAdd(&d->accel, &d->pos, &d->pos);
        d->pos.y += stream->rise;
        PSVECScale(&d->accel, &d->accel, lbl_1_rodata_3B8[0]);
    }
}

/* Moves the stream; puffs that have not started follow it. */
void fn_1_A1A4(M741_STREAM *stream, HuVecF *pos)
{
    HU3D_PARTICLE_DATA *d;
    HU3D_PARTICLE_DATA *end;

    stream->pos = *pos;
    d = fn_1_22EB4(&stream->particles);
    end = fn_1_22F04(&stream->particles);
    for (; d != end; d++) {
        if (d->time == 0) {
            d->pos = stream->pos;
        }
    }
}

void fn_1_A24C(M741_DIR *obj, HuVecF *dir)
{
    obj->dir = *dir;
    PSVECNormalize(&obj->dir, &obj->dir);
}

void fn_1_A2A4(M741_DIR *obj, float speed)
{
    obj->speed = speed;
}

M741_SPARKS *fn_1_A2AC(M741_SPARKS *sparks, ANIMDATA *anim, HuVecF *pos, s32 cam)
{
    fn_1_1B060(&sparks->listener, 16);
    sparks->listener.vtbl = lbl_1_data_1B0;
    fn_1_22D68(&sparks->particles, fn_1_A454, anim, 32);
    fn_1_1F798(&sparks->particles.model, pos);
    fn_1_1FA0C(&sparks->particles.model, 3);
    fn_1_22FC4(&sparks->particles, 0.0f);
    fn_1_23008(&sparks->particles, 0.0f);
    fn_1_1FA44(&sparks->particles.model, 1 << cam);
    return sparks;
}

M741_SPARKS *fn_1_A36C(M741_SPARKS *sparks, s16 del)
{
    if (sparks) {
        sparks->listener.vtbl = lbl_1_data_1B0;
        fn_1_22E04(&sparks->particles, -1);
        fn_1_1B13C(&sparks->listener, 0);
        if (del > 0) {
            fn_1_10E5C(sparks);
        }
    }
    return sparks;
}

void fn_1_A3DC(M741_SPARKS *sparks)
{
    HU3D_PARTICLE *particle = fn_1_22E7C(&sparks->particles);
    M741_SPARKS *self;

    if (particle->dataCnt < 0) {
        if (self = sparks) {
            self = M741_VDEL(self, 1);
        }
    }
}

void fn_1_A454(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;
    HU3D_PARTICLE_DATA *d;
    float ang;
    s32 alpha;

    if (particle->count == 0) {
        for (d = particle->data; d != end; d++) {
            ang = fn_1_24680(-3.1415927f, 3.1415927f);
            d->vel.x = cos(ang);
            d->vel.y = 0.0f;
            d->vel.z = sin(ang);
            d->pos.x = 100.0f * d->vel.x;
            d->pos.y = 50.0f;
            d->pos.z = 100.0f * d->vel.z;
            d->vel.x *= 20.0f;
            d->vel.z *= 20.0f;
            d->color.a = 0x80;
            d->scale = 100.0f;
        }
    }
    for (d = particle->data; d != end; d++) {
        if (d->scale > 0.0f) {
            PSVECAdd(&d->vel, &d->pos, &d->pos);
            d->vel.x = d->vel.x * 0.95;
            d->vel.y = d->vel.y + 0.2;
            d->vel.z = d->vel.z * 0.95;
            alpha = d->color.a - 4;
            if (alpha < 0) {
                alpha = 0;
                d->scale = 0.0f;
                particle->dataCnt = -1;
            }
            d->color.a = alpha;
        }
    }
}

/* Gravity: 980.665 cm/s^2, and per frame squared. */
void fn_1_A664(void)
{
    lbl_1_bss_B8 = 980.665f;
    lbl_1_bss_BC = 0.016666666666666666 * (0.016666666666666666 * lbl_1_bss_B8);
}

extern const float lbl_1_rodata_434[5];

/* Moves cur toward target by rate * (range - distance) * speed; snaps when within
   FLT_EPSILON. */
float fn_1_A6BC(float cur, float target, float speed, float rate, float range)
{
    float d = cur - target;
    float ad = d < 0.0f ? -d : d;
    float step;

    if (ad < lbl_1_rodata_434[0]) {
        return target;
    }
    step = rate * (range - ad);
    if (d > 0.0f) {
        return cur + step * speed;
    }
    return cur - step * speed;
}

/* from m727DLL/game:fn_1_9514 */
void fn_1_A77C(s32 *order, s32 num)
{
    M741_GroupOrder(order, num);
}

/* from m727DLL/game:fn_1_95C8 */
void fn_1_A830(s32 *out)
{
    s32 order[4];
    s32 i;

    M741_GroupOrder(order, 4);
    for (i = 0; i < 2; i++) {
        out[i] = order[i];
    }
}

/* from m727DLL/game:fn_1_95C8 */
void fn_1_A90C(s32 *out)
{
    s32 order[4];
    s32 i;

    M741_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

/* from m727DLL/game:fn_1_95C8 */
void fn_1_A9E8(s32 *out)
{
    s32 order[4];
    s32 i;

    M741_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

/* from m727DLL/game:fn_1_985C */
void fn_1_AAC4(s32 *order)
{
    M741_GroupOrder(order, 8);
}

/* from m727DLL/game:fn_1_9918 */
void fn_1_AB80(s32 *first, s32 *last)
{
    s32 num;
    s32 *a;
    s32 *b;
    s32 *c;
    s32 *mid;
    s32 tmp;
    M741_PIVOT pred;

    for (;;) {
        num = last - first;
        if (num <= 1) {
            return;
        }
        if (num <= 20) {
            fn_1_B5E8(first, last);
            return;
        }
        if (!lbl_1_bss_C4) {
            lbl_1_bss_C0 = -4;
            lbl_1_bss_C4 = 1;
        }
        a = first + (num / 4 + lbl_1_bss_C0 % 5);
        if (++lbl_1_bss_C0 >= 5) {
            lbl_1_bss_C0 = -4;
        }
        b = first + (num * 3 / 4 + lbl_1_bss_C0 % 5);
        if (++lbl_1_bss_C0 >= 5) {
            lbl_1_bss_C0 = -4;
        }
        c = last - 1;
        fn_1_ADE4(a, b, c);
        pred.pivot = c;
        mid = fn_1_AED4(first, c, &pred);
        if (mid == first) {
            tmp = *mid;
            *mid = *c;
            *c = tmp;
            mid++;
            pred.pivot = first;
            first = fn_1_B200(mid, last, &pred);
            continue;
        }
        if (mid - first < last - mid) {
            fn_1_AB80(first, mid);
            first = mid;
        }
        else {
            fn_1_AB80(mid, last);
            last = mid;
        }
    }
}

/* from m727DLL/game:fn_1_9B7C */
void fn_1_ADE4(s32 *a, s32 *b, s32 *c)
{
    u8 aLeC = *a <= *c;
    u8 cLeB = *c <= *b;
    s32 tmp;

    if (aLeC && cLeB) {
        return;
    }
    if (!aLeC && !cLeB) {
        tmp = *a;
        *a = *b;
        *b = tmp;
        return;
    }
    if (*b < *a) {
        tmp = *a;
        *a = *b;
        *b = tmp;
    }
    if (aLeC) {
        tmp = *b;
        *b = *c;
        *c = tmp;
    }
    else {
        tmp = *a;
        *a = *c;
        *c = tmp;
    }
}

/* from m727DLL/game:fn_1_9C6C */
s32 *fn_1_AED4(s32 *first, s32 *last, M741_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M741_LESS(*first, pred);
    last--;
    outLast = !M741_LESS(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M741_LESS(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M741_LESS(*first, pred)) {
                first++;
            }
            if (first == last) {
                return first;
            }
            last--;
        }
        tmp = *first;
        *first = *last;
        *last = tmp;
    }
    j = last;
    i = first + 1;
    for (;;) {
        while (M741_LESS(*i, pred)) {
            i++;
        }
        while (!M741_LESS(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

/* from m727DLL/game:fn_1_9F98 */
s32 *fn_1_B200(s32 *first, s32 *last, M741_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M741_NOTGREATER(*first, pred);
    last--;
    outLast = !M741_NOTGREATER(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M741_NOTGREATER(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M741_NOTGREATER(*first, pred)) {
                first++;
            }
            if (first == last) {
                return first;
            }
            last--;
        }
        tmp = *first;
        *first = *last;
        *last = tmp;
    }
    j = last;
    i = first + 1;
    for (;;) {
        while (M741_NOTGREATER(*i, pred)) {
            i++;
        }
        while (!M741_NOTGREATER(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

/* from m727DLL/game:fn_1_A380 */
void fn_1_B5E8(s32 *first, s32 *last)
{
    s32 *end;
    s32 *it;
    s32 *min;
    s32 tmp;

    if (first == last) {
        return;
    }
    for (end = last - 1; first < end; first++) {
        min = first;
        if (first != last) {
            for (it = first + 1; it != last; it++) {
                if (*it < *min) {
                    min = it;
                }
            }
        }
        if (min != first) {
            tmp = *min;
            *min = *first;
            *first = tmp;
        }
    }
}


const s32 lbl_1_rodata_10 = 0x40000;
const u32 lbl_1_rodata_2C[4][2] = {
    { 0x77000C, 0x77000D },
    { 0x77000A, 0x77000B },
    { 0x770008, 0x770009 },
    { 0x77000E, 0x77000F },
};
const M741_CAMQUAT lbl_1_rodata_D0 = { { 0.0f, 1044.15369f, 2681.06567f }, { -0.189085230f, 0.0f, -0.0f, 0.981960714f } };
const M741_CAMQUAT lbl_1_rodata_108 = { { 0.0f, 1096.73706f, 2741.06567f }, { -0.213405848f, 0.00179788948f, 0.000392732181f, 0.976961970f } };
const u32 lbl_1_rodata_140[11] = { 0xB00000, 0xB00001, 0xB00002, 0xB00003, 0xB00004, 0xB00018, 0xAA003D, 0xB00015, 0xAA0031, 0xB00006, 0xAA004C };
const HuVecF lbl_1_rodata_210 = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_23C = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_274 = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_1F8 = { 0.0f, 1.0f, 0.0f };
const float lbl_1_rodata_2DC[3] = { 100.0f, 3.21875f, 0.0f };
const u32 lbl_1_rodata_2E8 = 0x80;
const HuVecF lbl_1_rodata_310[7] = { 0 };
const GXColor lbl_1_rodata_38C = { 0, 0, 0, 0 };
const float lbl_1_rodata_3B8[19] = { 0.999f };
const float lbl_1_rodata_434[5] = { 1.1920929e-7f, 1.75f, 0.0f, 2.125f, 0.0f };

char lbl_1_data_0[] = "kumo01";
char lbl_1_data_7[] = "kumo02";
char lbl_1_data_E[] = "kumo3";
char lbl_1_data_14[] = "kumo04";
char lbl_1_data_1B[] = "kumo05";
char lbl_1_data_22[] = "madopos%02d";
void *lbl_1_data_30[16] = { NULL, NULL, fn_1_4D0, fn_1_7A4, fn_1_CB0, fn_1_1490, NULL, NULL, fn_1_17CC, fn_1_17C4, NULL, NULL, fn_1_17DC, fn_1_17D4, fn_1_CAC, fn_1_1068 };
M741_PTMF lbl_1_data_70 = { 0, -1, fn_1_1D90 };
M741_PTMF lbl_1_data_7C = { 0, -1, fn_1_2478 };
void *lbl_1_data_88[4] = { NULL, NULL, fn_1_1C80, fn_1_1D00 };
char lbl_1_data_98[] = "karada1";
char lbl_1_data_A0[] = "chrR";
char lbl_1_data_A5[] = "chrL";
HuVecF lbl_1_data_AC = { 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_B8 = { 0.0f, 0.0f, 0.0f };
void *lbl_1_data_C4[4] = { NULL, NULL, fn_1_3548, fn_1_3A18 };
void *lbl_1_data_D4[8] = { NULL, NULL, NULL, NULL, fn_1_6F3C, fn_1_6F34, fn_1_26AC, fn_1_34BC };
char lbl_1_data_F4[] = "deque::push_front length error\n";
char lbl_1_data_114[] = "cdeque::reserve length error\n";
char lbl_1_data_132[] = "Memory allocation failure";
u32 lbl_1_data_14C = 1;
u32 lbl_1_data_150 = 1;
char lbl_1_data_154[] = "cdeque::assign length error\n";
char lbl_1_data_171[] = "cdeque::insert length error\n";
char lbl_1_data_18E[] = "cdeque::push_front length error\n";
void *lbl_1_data_1B0[4] = { NULL, NULL, fn_1_A36C, fn_1_A3DC };

s32 lbl_1_bss_0;
s32 lbl_1_bss_4;
s32 lbl_1_bss_8;
void *lbl_1_bss_C; /* the minigame core (lib.c) */
s32 lbl_1_bss_18;
s32 lbl_1_bss_1C;
s32 lbl_1_bss_20;
M741_SHADOW *lbl_1_bss_24;
float lbl_1_bss_28;
M741_RACER *lbl_1_bss_2C[2];
M741_MOTMODEL *lbl_1_bss_34[4];
M741_MOTMODEL *lbl_1_bss_44[4];
s32 lbl_1_bss_54;
s32 lbl_1_bss_58[4];
M741_GOBJMAN *lbl_1_bss_68; /* the object manager (lib.c) */
M741_CAMHOLD *lbl_1_bss_6C;
s32 lbl_1_bss_78;
s32 lbl_1_bss_7C;
s32 lbl_1_bss_80;
M741_DTORLINK lbl_1_bss_88;
M741_SCOREBOX *lbl_1_bss_94;
M741_DTORLINK lbl_1_bss_98;
M741_SCOREBOX *lbl_1_bss_A4;
u8 lbl_1_bss_A8;
s8 lbl_1_bss_84;
s8 lbl_1_bss_85;
u8 lbl_1_bss_86;
MGSCORE *lbl_1_bss_AC[2];
float lbl_1_bss_B8;
float lbl_1_bss_BC;
s32 lbl_1_bss_C0;
s8 lbl_1_bss_C4;

__declspec(section ".ctors") static void (*const lbl_1_ctors[])(void) = { fn_1_60, fn_1_1790, fn_1_9154 };
