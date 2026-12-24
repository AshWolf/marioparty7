#include "REL/m727DLL.h"
#include "REL/m727DLL_vec.h"
#include "game/mg/score.h"

typedef struct M727_BOMB_s M727_BOMB;
typedef struct M727_PLOBJ_s M727_PLOBJ;

/* m727: game.c. Four players on two sides (lbl_1_bss_50: side 0 and side 1, M727_SIDE),
   each with a falling object (M727_BOMB, lbl_1_bss_60) and a player object (M727_PLOBJ,
   lbl_1_bss_38). */

#define M727_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)

/* Virtual deleting destructor (vtbl[2] of a listener-based object, vtable at 0x8). */
#define M727_VDEL(obj, del) ((void *(*)(void *, s16))((M727_LISTENER *)(obj))->vtbl[2])((obj), (del))

void __construct_array(void *block, void *ctor, void *dtor, u32 size, u32 num);
void __destroy_arr(void *block, void *dtor, u32 size, u32 num);

/* An eased value: num frames from from to to. */
typedef struct M727_EASE_s {
    s32 max; /* 0x00 */
    s32 count; /* 0x04 */
    float cur; /* 0x08 */
    float from; /* 0x0C */
    float to; /* 0x10 */
} M727_EASE;

/* A state: its name and update, enter and leave handlers. */
typedef struct M727_STATEDEF_s {
    char *name; /* 0x00 */
    M727_PTMF update; /* 0x04 */
    M727_PTMF enter; /* 0x10 */
    M727_PTMF leave; /* 0x1C */
} M727_STATEDEF;

typedef struct M727_STATEPAIR_s {
    s32 key;
    M727_STATEDEF def;
} M727_STATEPAIR;

/* A state machine: map<s32, M727_STATEDEF>, the current state and the object it drives. */
typedef struct M727_SM_s {
    void *owner; /* 0x00 */
    s32 cur; /* 0x04: -1 before the first change */
    M727_TREE map; /* 0x08 */
} M727_SM;

#define M727_TREE_PARENT(node) ((M727_TREENODE *)((node)->parentColor & ~1))
#define M727_TREE_RED(node) ((node)->parentColor & 1)
#define M727_TREE_END(tree) ((M727_TREENODE *)&(tree)->root)
#define M727_SET_PARENT(node, parent) ((node)->parentColor = (u32)(parent) | ((node)->parentColor & 1))

/* Each class has its own copy of the map code; FIND is its operator[], LOWER its find. */
#define M727_SMADD(sm, id, nm, upd, ent, lv, FIND)          \
    {                                                     \
        s32 key_ = (id);                                  \
        M727_STATEDEF def = { NULL };                     \
        def.name = (nm);                                  \
        def.update = (upd);                               \
        def.enter = (ent);                                \
        def.leave = (lv);                                 \
        FIND(&(sm)->map, &key_)->def = def;               \
    }

#define M727_SMSET(sm, nextv, FIND, LOWER)                                 \
    {                                                                    \
        s32 next_ = (nextv);                                             \
        M727_TREENODE *it_;                                              \
        M727_TREENODE *res_;                                             \
        M727_PTMF leave_;                                                \
        M727_PTMF enter_;                                                \
        LOWER(&res_, &(sm)->map, &next_);                                \
        it_ = res_;                                                      \
        if ((sm)->cur >= 0) {                                            \
            leave_ = FIND(&(sm)->map, &(sm)->cur)->def.leave;            \
            M727_CALLPTMF1(leave_, (sm)->owner);                         \
        }                                                                \
        enter_ = ((M727_STATEPAIR *)&it_->key)->def.enter;               \
        M727_CALLPTMF1(enter_, (sm)->owner);                             \
        (sm)->cur = next_;                                               \
    }

#define M727_SMUPDATE(sm, FIND)                                   \
    {                                                           \
        M727_PTMF update_;                                      \
        if ((sm)->cur >= 0) {                                   \
            update_ = FIND(&(sm)->map, &(sm)->cur)->def.update; \
            M727_CALLPTMF1(update_, (sm)->owner);               \
        }                                                       \
    }

double fn_1_E0(double sec);
s32 fn_1_F4(s32 sec);
void fn_1_1208(M727_EASE *ease, float to, s32 num);
void fn_1_124C(M727_EASE *ease, float from, float to, s32 num);
float fn_1_1280(float frames);

/* The camera holder (0x68, lbl_1_bss_74; vtbl lbl_1_data_78): a state PTMF, the game camera
   and a debug camera. */
typedef struct M727_CAMHOLD_s {
    M727_LISTENER listener; /* 0x00 */
    M727_PTMF state; /* 0x10 */
    M727_CAMERA cam; /* 0x1C */
    M727_DEBUGCAM dbg; /* 0x40 */
} M727_CAMHOLD;

typedef struct M727_SIDE_s M727_SIDE;

/* A side (0xD4; event id 2, vtbl lbl_1_data_1E8): side 0 is one player with five targets,
   side 1 three players with three. */
struct M727_SIDE_s {
    M727_LISTENER listener; /* 0x00 */
    M727_EVRECV recv; /* 0x10: listens on channel 0 and on its own address */
    s32 no; /* 0x14: 0 or 1 */
    s32 order[6]; /* 0x18: the shuffled targets, one per button */
    s32 order2[3]; /* 0x30: the shuffled turn order of side 1's players */
    s16 anims[5]; /* 0x3C: texture animations of the target boards */
    u8 active; /* 0x46: buttons are read */
    s32 turn; /* 0x48 */
    s32 score; /* 0x4C */
    s32 num; /* 0x50: 5 for side 0, 3 for side 1 */
    M727_MODEL models[3]; /* 0x54: the boards */
    M727_EASE ease[3]; /* 0x5C: board scale */
    M727_MODEL *marks[3]; /* 0x98 */
    s32 comChoice; /* 0xA4 */
    u8 comWait; /* 0xA8 */
    u8 comReady; /* 0xA9 */
    u8 blink; /* 0xAA */
    M727_PLOBJ *players[3]; /* 0xAC */
    u8 padB8[8];
    M727_BOMB *bombs[3]; /* 0xC0 */
    u8 padCC[8];
};

/* The game's systems (0xA8): object manager, cameras, two stage models, the two sides. */
typedef struct M727_GAMESYS_s {
    M727_GOBJMAN man; /* 0x00 */
    u32 owner; /* 0x30: fn_1_133F4 */
    M727_CAMHOLD cam; /* 0x34 */
    M727_MODEL stage; /* 0x9C: 0x690000 */
    M727_MODEL marks; /* 0x9E: 0x690001, holds the spot objects s1-s6, p1-p4, b1-b4 */
    M727_SIDE *side[2]; /* 0xA0: side 0 (one player), side 1 (three players) */
} M727_GAMESYS;

/* The minigame (vtbl: lbl_1_data_10). */
typedef struct M727_GAME_s {
    M727_MGCORE core; /* 0x000 */
    M727_THREAD thread; /* 0x030 */
    M727_EVRECV recv; /* 0x368 */
    M727_EASE ease[2]; /* 0x36C */
    u32 unk394[2]; /* 0x394 */
    M727_GAMESYS *sys; /* 0x39C */
    M727_TIMER timer; /* 0x3A0 */
} M727_GAME;


/* A falling object (0xB8; event id 1, vtbl lbl_1_data_130). States: 0 idle (waits at home),
   1 fall (thrown along dir, drops at the end), 2 exp (explodes), 3 revive (drops back home
   from above). */
struct M727_BOMB_s {
    M727_LISTENER listener; /* 0x00 */
    HuVecF home; /* 0x10 */
    HuVecF pos; /* 0x1C */
    HuVecF vel; /* 0x28 */
    HuVecF dir; /* 0x34: toward the player, flat */
    M727_EASE ease; /* 0x40 */
    float yaw; /* 0x54: degrees */
    M727_SM sm; /* 0x58 */
    M727_MOTMODEL mm; /* 0x70 */
    M727_MODEL model2; /* 0x80 */
    u8 pad82[0xB4 - 0x82];
    s32 count; /* 0xB4 */
};

/* A position with a heading that turns toward a target heading (0x2C). */
typedef struct M727_MOVER_s {
    HuVecF pos; /* 0x00 */
    HuVecF dir; /* 0x0C: the current heading */
    HuVecF targetDir; /* 0x18 */
    float yaw; /* 0x24: degrees */
    float targetYaw; /* 0x28 */
} M727_MOVER;

/* A player (0x68; event id 0, vtbl lbl_1_data_308). States: 0 idle, 1 push (presses a
   button), 2 exec (hit by the falling object), 3 finish (turns to face the camera),
   4 win, 5 lose. */
struct M727_PLOBJ_s {
    M727_LISTENER listener; /* 0x00 */
    u8 done; /* 0x10: the round is over */
    s32 step; /* 0x14 */
    float time; /* 0x18 */
    float endTime; /* 0x1C */
    M727_SM sm; /* 0x20 */
    M727_MOVER mover; /* 0x38 */
    M727_PLAYER *player; /* 0x64 */
};

/* A star (0x48; event id 3, vtbl lbl_1_data_3A0). States: 0 move, 1 up. */
typedef struct M727_STAR_s {
    M727_LISTENER listener; /* 0x00 */
    HuVecF pos; /* 0x10 */
    HuVecF vel; /* 0x1C */
    M727_SM sm; /* 0x28 */
    M727_MODEL model; /* 0x40 */
    s32 count; /* 0x44 */
} M727_STAR;

/* bind2nd(less<s32>(), *pivot) and its negation for the partitions. */
typedef struct M727_PIVOT_s {
    u8 op;
    s32 *pivot;
} M727_PIVOT;

extern s32 lbl_1_bss_0;
extern s32 lbl_1_bss_4;
extern s32 lbl_1_bss_8;
extern M727_SHADOW *lbl_1_bss_24;
extern s32 lbl_1_bss_28[4];
extern M727_PLOBJ *lbl_1_bss_38[4];
extern float lbl_1_bss_48;
extern u8 lbl_1_bss_4C;
extern M727_SIDE *lbl_1_bss_50[2];
extern M727_BOMB *lbl_1_bss_60[4];
extern s32 lbl_1_bss_70;
extern M727_CAMHOLD *lbl_1_bss_74;

extern void *lbl_1_data_10[];
extern M727_CAMQUAT lbl_1_data_50;
extern M727_PTMF lbl_1_data_6C;
extern void *lbl_1_data_78[];

M727_GAMESYS *fn_1_13C(M727_GAMESYS *sys);
M727_GAME *fn_1_678(M727_GAME *game);
M727_CAMHOLD *fn_1_131C(M727_CAMHOLD *hold);
M727_CAMHOLD *fn_1_13F0(M727_CAMHOLD *hold, s16 del);
M727_BOMB *fn_1_1558(M727_BOMB *bomb, HuVecF *pos, HuVecF *pos2);
M727_SIDE *fn_1_3944(M727_SIDE *side, s32 no);
void fn_1_3D2C(M727_SIDE *side, M727_PLOBJ *pl, s32 slot);
void fn_1_3D50(M727_SIDE *side, M727_BOMB *bomb, s32 slot);
void fn_1_3D74(M727_SIDE *side);
M727_PLOBJ *fn_1_56E4(M727_PLOBJ *pl, M727_PLAYER *player, HuVecF *pos);
void fn_1_65D4(M727_PLOBJ *pl);
void fn_1_65E0(M727_PLOBJ *pl);
void fn_1_66B4(M727_PLOBJ *pl);
BOOL fn_1_6E38(M727_PLOBJ *pl);
void fn_1_7C68(void);
void fn_1_8020(void);
void fn_1_80BC(void);
void fn_1_81A4(void);
void fn_1_96A4(s32 *out);
extern s32 lbl_1_bss_18;
extern s32 lbl_1_bss_1C;
extern s32 lbl_1_bss_20;

void fn_1_AE4(M727_GAME *game);
M727_GAME *fn_1_7A4(M727_GAME *game, s16 del);

void fn_1_4D34(M727_SIDE *side, M727_EVMSG *msg);

static inline M727_TREENODE **M727_TreeRootRef(M727_TREENODE **p)
{
    return p;
}
#define M727_TreeRoot(tree) (*M727_TreeRootRef(&(tree)->root))

static inline u8 M727_StateLess(u8 *comp, s32 *a, s32 *b)
{
    return *a < *b;
}
void fn_1_60(void);
double fn_1_E0(double sec);
s32 fn_1_F4(s32 sec);
void fn_1_FC(M727_MODEL *model, char *name, M727_MODEL *src);
M727_GAMESYS *fn_1_13C(M727_GAMESYS *sys);
M727_GAME *fn_1_678(M727_GAME *game);
M727_GAME *fn_1_7A4(M727_GAME *game, s16 del);
void fn_1_960(M727_GAME *game);
void fn_1_A50(void *a, void *b);
void fn_1_A54(M727_GAME *game);
void fn_1_AE4(M727_GAME *game);
void fn_1_FC0(M727_GAME *game);
void **fn_1_FE0(void **ptr, s16 del);
M727_MODEL *fn_1_105C(M727_MODEL *vec, s16 del);
M727_GAMESYS **fn_1_10BC(M727_GAMESYS **ptr, s16 del);
void fn_1_1208(M727_EASE *ease, float to, s32 num);
void fn_1_124C(M727_EASE *ease, float from, float to, s32 num);
float fn_1_1280(float frames);
void fn_1_1298(void);
void fn_1_12EC(M727_CAMERA *cam);
M727_CAMHOLD *fn_1_131C(M727_CAMHOLD *hold);
M727_CAMHOLD *fn_1_13F0(M727_CAMHOLD *hold, s16 del);
void fn_1_1470(M727_CAMHOLD *hold);
void fn_1_14CC(M727_CAMHOLD *stage);
M727_TREE *fn_1_14FC(M727_TREE *tree, s16 del);
M727_BOMB *fn_1_1558(M727_BOMB *bomb, HuVecF *pos, HuVecF *pos2);
M727_BOMB *fn_1_1DE4(M727_BOMB *bomb, s16 del);
void fn_1_1EC0(M727_BOMB *bomb);
void fn_1_1FA4(M727_BOMB *bomb);
void fn_1_2078(M727_BOMB *bomb);
void fn_1_2118(void *a, void *b);
void fn_1_211C(void *a, void *b);
void fn_1_2120(M727_BOMB *bomb);
void fn_1_21D8(M727_BOMB *bomb);
void fn_1_23D0(M727_BOMB *bomb);
void fn_1_2438(M727_BOMB *bomb);
void fn_1_24C8(M727_BOMB *bomb);
void fn_1_259C(M727_BOMB *bomb);
void fn_1_25D0(M727_BOMB *bomb);
void fn_1_2678(M727_BOMB *bomb);
void fn_1_27A0(void *a, void *b);
M727_MODEL *fn_1_27A4(M727_MODEL *vec, s16 del);
M727_SM *fn_1_27FC(M727_SM *sm, s16 del);
M727_TREE *fn_1_2890(M727_TREE *tree, s16 del);
M727_TREE *fn_1_2914(M727_TREE *tree, s16 del);
M727_STATEPAIR *fn_1_2990(M727_TREE *tree, s32 *key);
void fn_1_2AF8(M727_TREENODE **result, M727_TREE *tree, s32 *key);
void fn_1_2C04(M727_TREE *tree, M727_TREENODE *node);
void *fn_1_3064(M727_TREE *tree);
void *fn_1_306C(M727_TREE *tree);
M727_TREE *fn_1_3070(M727_TREE *tree, u8 *comp, u8 *alloc);
M727_TREENODE *fn_1_30B0(M727_TREE *tree, M727_TREENODE *parent, u8 left, u8 leftmost, M727_STATEPAIR *value);
void fn_1_3260(M727_TREENODE *x, M727_TREENODE *root);
void fn_1_36A0(M727_TREENODE *x, M727_TREENODE **root);
void fn_1_3768(M727_TREENODE *x, M727_TREENODE **root);
float fn_1_3830(M727_EASE *ease);
void fn_1_3910(void *a, void *b);
void fn_1_3914(void *a, void *b);
void fn_1_3918(void *alloc, void *p, s32 num);
void fn_1_3940(void *a, void *b);
M727_SIDE *fn_1_3944(M727_SIDE *side, s32 no);
M727_SIDE *fn_1_3C7C(M727_SIDE *side, s16 del);
void fn_1_3D2C(M727_SIDE *side, M727_PLOBJ *pl, s32 slot);
void fn_1_3D50(M727_SIDE *side, M727_BOMB *bomb, s32 slot);
void fn_1_3D74(M727_SIDE *side);
s32 fn_1_3F54(M727_SIDE *side);
s32 fn_1_3F7C(M727_SIDE *side);
s32 fn_1_3FA4(M727_SIDE *side);
void fn_1_41EC(M727_SIDE *side);
void fn_1_4558(M727_SIDE *side);
void fn_1_47E8(M727_SIDE *side, s32 slot);
void fn_1_489C(M727_SIDE *side);
void fn_1_4934(M727_SIDE *side);
void fn_1_4A20(M727_SIDE *side, s32 i);
void fn_1_4B28(M727_SIDE *side);
void fn_1_4C08(M727_SIDE *side, s32 i);
void fn_1_4D34(M727_SIDE *side, M727_EVMSG *msg);
M727_MODEL **fn_1_55A4(M727_MODEL **slot, s16 del);
void fn_1_5620(M727_MODEL **slot);
M727_EASE *fn_1_564C(M727_EASE *ease);
void fn_1_5680(M727_MODEL **slot, M727_MODEL *model);
M727_MODEL *fn_1_5688(M727_MODEL *model);
M727_EASE *fn_1_5694(M727_EASE *ease, float to);
M727_PLOBJ *fn_1_56E4(M727_PLOBJ *pl, M727_PLAYER *player, HuVecF *mtx);
M727_SM *fn_1_619C(M727_SM *sm, s16 del);
M727_TREE *fn_1_6230(M727_TREE *tree, s16 del);
M727_PLOBJ *fn_1_62B4(M727_PLOBJ *pl, s16 del);
void fn_1_636C(M727_PLOBJ *pl);
void fn_1_6404(M727_PLOBJ *pl);
void fn_1_64D8(M727_PLOBJ *pl);
void fn_1_6500(M727_PLOBJ *pl);
void fn_1_65D4(M727_PLOBJ *pl);
void fn_1_65E0(M727_PLOBJ *pl);
void fn_1_66B4(M727_PLOBJ *pl);
void fn_1_6788(void *a, void *b);
void fn_1_678C(M727_PLOBJ *pl);
void fn_1_67E4(M727_PLOBJ *pl);
void fn_1_68C4(void *a, void *b);
void fn_1_68C8(M727_PLOBJ *pl);
void fn_1_69A0(M727_PLOBJ *pl);
void fn_1_6ADC(M727_PLOBJ *pl);
void fn_1_6B1C(M727_PLOBJ *pl);
void fn_1_6B9C(M727_PLOBJ *pl);
void fn_1_6DA0(void *a, void *b);
void fn_1_6DA4(M727_PLOBJ *pl);
void fn_1_6E30(void *a, void *b);
void fn_1_6E34(void *a, void *b);
BOOL fn_1_6E38(M727_PLOBJ *pl);
void fn_1_6E84(M727_PLOBJ *pl);
void fn_1_6EDC(void *a, void *b);
void fn_1_6EE0(void *a, void *b);
void fn_1_6EE4(M727_PLOBJ *pl);
void fn_1_6F3C(void *a, void *b);
void fn_1_6F40(void *a, void *b);
M727_TREE *fn_1_6F44(M727_TREE *tree, s16 del);
M727_STATEPAIR *fn_1_6FC0(M727_TREE *tree, s32 *key);
void fn_1_7128(M727_TREENODE **result, M727_TREE *tree, s32 *key);
void fn_1_7234(M727_TREE *tree, M727_TREENODE *node);
void *fn_1_7694(M727_TREE *tree);
void *fn_1_769C(M727_TREE *tree);
M727_TREE *fn_1_76A0(M727_TREE *tree, u8 *comp, u8 *alloc);
M727_TREENODE *fn_1_76E0(M727_TREE *tree, M727_TREENODE *parent, u8 left, u8 leftmost, M727_STATEPAIR *value);
void fn_1_7890(void *a, void *b);
void fn_1_7894(void *a, void *b);
void fn_1_7898(void *alloc, void *p, s32 num);
void fn_1_78C0(void *a, void *b);
M727_MOVER *fn_1_78C4(M727_MOVER *mv);
void fn_1_7978(HuVecF *dir, float deg);
void fn_1_7A08(M727_MOVER *mv, float dt);
void fn_1_7AC8(M727_MOVER *mv, HuVecF *at, u8 snap);
void fn_1_7B60(M727_MOVER *mv, float deg, u8 snap);
void fn_1_7C1C(M727_MOVER *mv, M727_MODEL *model);
void fn_1_7C68(void);
void fn_1_8020(void);
void fn_1_80BC(void);
void fn_1_81A4(void);
void fn_1_81B8(HuVecF *from, HuVecF *to);
M727_STAR *fn_1_8290(M727_STAR *star);
M727_STAR *fn_1_86C4(M727_STAR *star, s16 del);
void fn_1_8794(M727_STAR *star);
void fn_1_8874(void *a, void *b);
void fn_1_8878(M727_STAR *star);
void fn_1_8974(void *a, void *b);
void fn_1_8978(M727_STAR *star);
void fn_1_89B4(M727_STAR *star);
void fn_1_8A64(void *a, void *b);
M727_SM *fn_1_8A68(M727_SM *sm, s16 del);
M727_TREE *fn_1_8AFC(M727_TREE *tree, s16 del);
M727_TREE *fn_1_8B80(M727_TREE *tree, s16 del);
M727_STATEPAIR *fn_1_8BFC(M727_TREE *tree, s32 *key);
void fn_1_8D64(M727_TREENODE **result, M727_TREE *tree, s32 *key);
void fn_1_8E70(M727_TREE *tree, M727_TREENODE *node);
void *fn_1_92D0(M727_TREE *tree);
void *fn_1_92D8(M727_TREE *tree);
M727_TREE *fn_1_92DC(M727_TREE *tree, u8 *comp, u8 *alloc);
M727_TREENODE *fn_1_931C(M727_TREE *tree, M727_TREENODE *parent, u8 left, u8 leftmost, M727_STATEPAIR *value);
float fn_1_94CC(float sec);
void fn_1_94E0(void *a, void *b);
void fn_1_94E4(void *a, void *b);
void fn_1_94E8(void *alloc, void *p, s32 num);
void fn_1_9510(void *a, void *b);
void fn_1_9514(s32 *order, s32 num);
void fn_1_95C8(s32 *out);
void fn_1_96A4(s32 *out);
void fn_1_9780(s32 *out);
void fn_1_985C(s32 *order);
void fn_1_9918(s32 *first, s32 *last);
void fn_1_9B7C(s32 *a, s32 *b, s32 *c);
s32 *fn_1_9C6C(s32 *first, s32 *last, M727_PIVOT *pred);
s32 *fn_1_9F98(s32 *first, s32 *last, M727_PIVOT *pred);
void fn_1_A380(s32 *first, s32 *last);

/* from m781DLL/game:ObjectSetup */
void ObjectSetup(void)
{
    M727_GAME *game = fn_1_E2F4(sizeof(M727_GAME));
    M727_GAME *p;

    if (game) {
        game = fn_1_678(game);
    }
    p = game;
    fn_1_1B84C(&p->core, 1, 0x2000);
}

/* from m781DLL/game:fn_1_60 */
void fn_1_60(void)
{
    lbl_1_bss_0 = fn_1_F4(2);
    lbl_1_bss_4 = fn_1_E0(3.5);
    lbl_1_bss_8 = fn_1_E0(3.5);
}

/* from m781DLL/game:fn_1_E0 */
double fn_1_E0(double sec)
{
    return 60.0 * sec;
}

/* from m781DLL/game:fn_1_F4 */
s32 fn_1_F4(s32 sec)
{
    return sec * 60;
}

/* auto_ptr<M727_MODEL>::reset */
static inline void M727_ModelPtrReset(M727_MODEL **slot, M727_MODEL *model)
{
    M727_MODEL *old;

    if (*slot != model) {
        old = *slot;
        if (old) {
            if (old) {
                fn_1_1C994(old, -1);
            }
            fn_1_E3F4(old);
        }
        *slot = model;
    }
}

/* auto_ptr<T>::reset for an object with a virtual destructor */
static inline void M727_ObjPtrReset(void **slot, void *obj)
{
    void *old;

    if (*slot != obj) {
        old = *slot;
        if (old) {
            old = M727_VDEL(old, 1);
        }
        *slot = obj;
    }
}

/* Puts src at the object name of model (its matrix is copied). */
static inline void M727_ModelAtObj(M727_MODEL *model, char *name, M727_MODEL *src)
{
    fn_1_1CFC4(model, name, fn_1_1CF3C(src));
}

void fn_1_FC(M727_MODEL *model, char *name, M727_MODEL *src)
{
    fn_1_1CFC4(model, name, fn_1_1CF3C(src));
}

/* The systems: stage, cameras, the two sides, and per player a player object, a shadow tag
   and a falling object placed at the stage's p1-p4 and b1-b4 objects. */
M727_GAMESYS *fn_1_13C(M727_GAMESYS *sys)
{
    char name[16];
    char name2[16];
    Mtx mtx;
    HuVecF pos;
    HuVecF pos2;
    M727_SIDE *side;
    M727_PLAYER *player;
    M727_PLOBJ *pl;
    M727_TAGPT *tag;
    M727_BOMB *bomb;
    s32 i;
    s32 j;

    fn_1_1850C(&sys->man);
    fn_1_133F4(&sys->owner);
    fn_1_131C(&sys->cam);
    fn_1_1C530(&sys->stage, 0x690000);
    fn_1_1C530(&sys->marks, 0x690001);
    sys->side[0] = NULL;
    sys->side[1] = NULL;
    fn_1_215D0(OSGetTick());
    fn_1_D250();
    fn_1_1C9DC(&sys->stage, 0xC0000001);
    fn_1_1DEB4(&sys->stage);
    fn_1_1D55C(&sys->stage);
    side = fn_1_E2F4(sizeof(M727_SIDE));
    if (side) {
        side = fn_1_3944(side, 0);
    }
    M727_ObjPtrReset((void **)&sys->side[0], side);
    side = fn_1_E2F4(sizeof(M727_SIDE));
    if (side) {
        side = fn_1_3944(side, 1);
    }
    M727_ObjPtrReset((void **)&sys->side[1], side);
    lbl_1_bss_50[0] = sys->side[0];
    lbl_1_bss_50[1] = sys->side[1];
    for (i = 0; i < 6; i++) {
        sprintf(name, "s%1d", i + 1);
        if (i < 3) {
            if (i == 0) {
                M727_ModelAtObj(&sys->marks, name, &sys->side[0]->models[i]);
            }
        }
        else {
            M727_ModelAtObj(&sys->marks, name, &sys->side[1]->models[i - 3]);
        }
    }
    fn_1_96A4(lbl_1_bss_28);
    for (j = 0; j < 4; j++) {
        player = fn_1_E2F4(0x18);
        if (player) {
            player = fn_1_200CC(player, lbl_1_bss_28[j], 2);
        }
        sprintf(name2, "p%1d", j + 1);
        fn_1_1CFC4(&sys->marks, name2, mtx);
        pl = fn_1_E2F4(0x68);
        if (pl) {
            pl = fn_1_56E4(pl, player, (HuVecF *)mtx);
        }
        lbl_1_bss_38[j] = pl;
        pos.x = mtx[0][3];
        pos.y = mtx[1][3];
        pos.z = mtx[2][3];
        tag = fn_1_E2F4(0x1C);
        if (tag) {
            tag = fn_1_115BC(tag, 0);
        }
        tag->v[3] = 150.0f;
        fn_1_11834(tag, &pos);
        sprintf(name2, "b%1d", j + 1);
        fn_1_1CFC4(&sys->marks, name2, mtx);
        pos2.x = mtx[0][3];
        pos2.y = mtx[1][3];
        pos2.z = mtx[2][3];
        bomb = fn_1_E2F4(0xB8);
        if (bomb) {
            bomb = fn_1_1558(bomb, &pos2, &pos);
        }
        lbl_1_bss_60[j] = bomb;
    }
    fn_1_3D2C(sys->side[0], lbl_1_bss_38[0], 0);
    fn_1_3D2C(sys->side[1], lbl_1_bss_38[1], 0);
    fn_1_3D2C(sys->side[1], lbl_1_bss_38[2], 1);
    fn_1_3D2C(sys->side[1], lbl_1_bss_38[3], 2);
    fn_1_3D50(sys->side[0], lbl_1_bss_60[0], 0);
    fn_1_3D50(sys->side[1], lbl_1_bss_60[1], 0);
    fn_1_3D50(sys->side[1], lbl_1_bss_60[2], 1);
    fn_1_3D50(sys->side[1], lbl_1_bss_60[3], 2);
    fn_1_3D74(sys->side[0]);
    fn_1_3D74(sys->side[1]);
    return sys;
}

M727_GAME *fn_1_678(M727_GAME *game)
{
    M727_GAMESYS *sys;
    M727_GAMESYS *p;
    M727_GAMESYS *q;

    fn_1_1B6C0(&game->core);
    fn_1_24BB8(&game->thread, 0x8000);
    fn_1_13B20(&game->recv);
    game->core.vtbl = lbl_1_data_10;
    game->thread.vtbl = lbl_1_data_10 + 6;
    game->recv.vtbl = lbl_1_data_10 + 10;
    fn_1_1208(&game->ease[0], 0.0f, 0);
    fn_1_1208(&game->ease[1], 0.0f, 0);
    sys = fn_1_E2F4(sizeof(M727_GAMESYS));
    if (sys) {
        p = fn_1_13C(sys);
        sys = p;
    }
    q = sys;
    game->sys = q;
    fn_1_25260(&game->timer, 0);
    lbl_1_bss_48 = 0.0f;
    lbl_1_bss_70 = 0;
    lbl_1_bss_4C = 0;
    fn_1_D250();
    fn_1_7C68();
    return game;
}

/* auto_ptr<M727_GAMESYS> destructor body */
static inline void M727_GameSysDel(M727_GAMESYS *sys)
{
    void *obj;

    if (&sys->side[1] && (obj = sys->side[1])) {
        obj = M727_VDEL(obj, 1);
    }
    if (&sys->side[0] && (obj = sys->side[0])) {
        obj = M727_VDEL(obj, 1);
    }
    if (&sys->marks && &sys->marks) {
        fn_1_1C994(&sys->marks, -1);
    }
    if (&sys->stage && &sys->stage) {
        fn_1_1C994(&sys->stage, -1);
    }
    fn_1_13F0(&sys->cam, -1);
    fn_1_134C8(&sys->owner, -1);
    fn_1_1861C(&sys->man, -1);
    fn_1_E3F4(sys);
}

M727_GAME *fn_1_7A4(M727_GAME *game, s16 del)
{
    M727_GAMESYS *sys;

    if (game) {
        game->core.vtbl = lbl_1_data_10;
        game->thread.vtbl = lbl_1_data_10 + 6;
        game->recv.vtbl = lbl_1_data_10 + 10;
        fn_1_81A4();
        fn_1_D2D0();
        fn_1_252F8(&game->timer, -1);
        if (&game->sys && (sys = game->sys)) {
            M727_GameSysDel(sys);
        }
        fn_1_13B3C(&game->recv, 0);
        fn_1_24C34(&game->thread, 0);
        fn_1_1B744(&game->core, 0);
        if (del > 0) {
            fn_1_E3F4(game);
        }
    }
    return game;
}

/* Init: stage model on, a shadow from the global light. */
void fn_1_960(M727_GAME *game)
{
    HuVecF pos;
    HuVecF dir;
    GXColor color;
    M727_SHADOW *shadow;

    fn_1_1E018();
    fn_1_1CDE0(&game->sys->stage, 1);
    fn_1_1CE94(&game->sys->stage, 0);
    fn_1_1D55C(&game->sys->stage);
    Hu3DGLightParamGet(0, &pos, &dir, &color);
    shadow = fn_1_E2F4(0x1C4);
    if (shadow) {
        shadow = fn_1_22550(shadow, 1, &dir, 5.0f);
    }
    lbl_1_bss_24 = shadow;
    fn_1_22910(lbl_1_bss_24, 0x20, 0x20, 0x30, 0x64);
    fn_1_22824(lbl_1_bss_24, 1);
    CharEffectLayerSet(2);
}

void fn_1_A50(void *a, void *b) { }

/* Per-frame update: wakes the thread, runs the objects, counts the time. */
void fn_1_A54(M727_GAME *game)
{
    fn_1_24CE0(&game->thread, 0);
    fn_1_135CC();
    fn_1_18AD0();
    fn_1_1B458();
    lbl_1_bss_70++;
    lbl_1_bss_48 = fn_1_1280(lbl_1_bss_70);
    fn_1_80BC();
}

static inline void M727_Wait(M727_GAME *game, float sec)
{
    float end = sec + lbl_1_bss_48;
    while (lbl_1_bss_48 < end) {
        fn_1_24D64(&game->thread, 0);
    }
}

static inline s32 M727_SideScore(M727_SIDE *side)
{
    return side->score;
}

static inline void M727_SetResult(s32 playerNo, s32 score)
{
    if (!_CheckFlag(0x10010)) {
        GwPlayer[playerNo].unk32 = score;
    }
}

/* The game: intro, 30 seconds of play, then the result. */
void fn_1_AE4(M727_GAME *game)
{
    s32 stream;
    s32 i;
    s32 j;
    s32 busy;
    s32 score0;
    s32 score1;

    fn_1_1B334(0);
    fn_1_1BFDC();
    M727_Wait(game, 2.0f);
    fn_1_1B334(1);
    fn_1_1BC40();
    stream = HuAudSStreamPlay(0x35);
    for (i = 0; i < fn_1_E0(2.0); i++) {
        fn_1_24D64(&game->thread, 0);
    }
    fn_1_13F40(0, 0, 0.0f);
    while (!fn_1_1BD00()) {
        fn_1_24D64(&game->thread, 0);
    }
    fn_1_2534C(&game->timer, fn_1_F4(30), 0, 0);
    fn_1_254F4(&game->timer, 1);
    fn_1_8020();
    fn_1_1B334(2);
    lbl_1_bss_4C = 1;
    for (;;) {
        if (fn_1_25640(&game->timer)) {
            break;
        }
        fn_1_24D64(&game->thread, 0);
    }
    lbl_1_bss_4C = 0;
    fn_1_1B334(3);
    HuAudSStreamFadeOut(stream, 1000);
    fn_1_1BCA0();
    fn_1_255A8(&game->timer);
    fn_1_65D4(lbl_1_bss_38[0]);
    fn_1_65D4(lbl_1_bss_38[1]);
    fn_1_65D4(lbl_1_bss_38[2]);
    fn_1_65D4(lbl_1_bss_38[3]);
    M727_Wait(game, 3.0f);
    do {
        busy = 0;
        for (j = 0; j < 4; j++) {
            if (!fn_1_6E38(lbl_1_bss_38[j])) {
                fn_1_24D64(&game->thread, 0);
                busy++;
            }
        }
    } while (busy != 0);
    fn_1_1B334(4);
    score0 = M727_SideScore(lbl_1_bss_50[0]);
    score1 = M727_SideScore(lbl_1_bss_50[1]);
    if (score0 == 0 && score1 == 0) {
        HuAudJinglePlay(0x69);
    }
    else {
        HuAudJinglePlay(0x68);
    }
    if (score0 == 0) {
        fn_1_66B4(lbl_1_bss_38[0]);
    }
    else {
        fn_1_65E0(lbl_1_bss_38[0]);
        M727_SetResult(lbl_1_bss_28[0], score0);
    }
    if (score1 == 0) {
        fn_1_66B4(lbl_1_bss_38[1]);
        fn_1_66B4(lbl_1_bss_38[2]);
        fn_1_66B4(lbl_1_bss_38[3]);
    }
    else {
        fn_1_65E0(lbl_1_bss_38[1]);
        fn_1_65E0(lbl_1_bss_38[2]);
        fn_1_65E0(lbl_1_bss_38[3]);
        M727_SetResult(lbl_1_bss_28[1], score1);
        M727_SetResult(lbl_1_bss_28[2], score1);
        M727_SetResult(lbl_1_bss_28[3], score1);
    }
    M727_Wait(game, 3.0f);
    while (!fn_1_1BD00()) {
        fn_1_24D64(&game->thread, 0);
    }
    fn_1_1C034();
    for (;;) {
        fn_1_24D64(&game->thread, -1);
    }
}

/* Draw/after-update: runs the event list. */
void fn_1_FC0(M727_GAME *game)
{
    fn_1_1B4C8();
}

/* from m781DLL/game:fn_1_26D4 */
void **fn_1_FE0(void **ptr, s16 del)
{
    void *obj;
    if (ptr) {
        obj = *ptr;
        if (obj) {
            obj = M727_VDEL(obj, 1);
        }
        if (del > 0) {
            fn_1_E3F4(ptr);
        }
    }
    return ptr;
}

/* from m781DLL/game:fn_1_2564 */
M727_MODEL *fn_1_105C(M727_MODEL *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_1C994(vec, -1);
        }
        if (del > 0) {
            fn_1_E3F4(vec);
        }
    }
    return vec;
}

/* auto_ptr<M727_GAMESYS> destructor */
M727_GAMESYS **fn_1_10BC(M727_GAMESYS **ptr, s16 del)
{
    M727_GAMESYS *sys;

    if (ptr) {
        if ((sys = *ptr)) {
            M727_GameSysDel(sys);
        }
        if (del > 0) {
            fn_1_E3F4(ptr);
        }
    }
    return ptr;
}

/* from m781DLL/game:fn_1_2AE0 */
void fn_1_1208(M727_EASE *ease, float to, s32 num)
{
    fn_1_124C(ease, ease->cur, to, num);
}

/* from m781DLL/game:fn_1_2B24 */
void fn_1_124C(M727_EASE *ease, float from, float to, s32 num)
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

/* from m781DLL/game:fn_1_2C7C */
float fn_1_1280(float frames)
{
    return 0.016666666666666666 * frames;
}

/* from m781DLL/game:fn_1_2C38 */
void fn_1_1298(void)
{
    lbl_1_bss_18 = 120;
    lbl_1_bss_1C = 210;
    lbl_1_bss_20 = 210;
}

asm void fn_1_12CC(void)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_AE4
}

asm void fn_1_12D4(void)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_7A4
}

asm void fn_1_12DC(void)
{
    nofralloc
    subi r3, r3, 0x368
    b fn_1_A50
}

asm void fn_1_12E4(void)
{
    nofralloc
    subi r3, r3, 0x368
    b fn_1_7A4
}

void fn_1_12EC(M727_CAMERA *cam)
{
    fn_1_11238(cam, &lbl_1_data_50);
}

/* The camera holder: both cameras at lbl_1_data_50, camera 1 created. */
M727_CAMHOLD *fn_1_131C(M727_CAMHOLD *hold)
{
    M727_PTMF state;

    fn_1_183C4(&hold->listener, 0x8000);
    lbl_1_bss_74 = hold;
    hold->listener.vtbl = lbl_1_data_78;
    fn_1_12CA0(&hold->dbg);
    fn_1_11238(&hold->dbg.cam, &lbl_1_data_50);
    fn_1_11238(&hold->cam, &lbl_1_data_50);
    Hu3DCameraCreate(1);
    state = lbl_1_data_6C;
    hold->state = state;
    return hold;
}

M727_CAMHOLD *fn_1_13F0(M727_CAMHOLD *hold, s16 del)
{
    if (hold) {
        hold->listener.vtbl = lbl_1_data_78;
        if (&hold->state) {
            lbl_1_bss_74 = NULL;
        }
        fn_1_184A0(&hold->listener, 0);
        if (del > 0) {
            fn_1_E3F4(hold);
        }
    }
    return hold;
}

/* Update: the debug camera when it is on, else the state. */
void fn_1_1470(M727_CAMHOLD *hold)
{
    if (hold->dbg.flag7) {
        fn_1_EF54(&hold->dbg.cam, 2);
    }
    else {
        M727_CALLPTMF1(hold->state, hold);
    }
}

/* from m716DLL/game:fn_1_3EB0 */
void fn_1_14CC(M727_CAMHOLD *stage)
{
    fn_1_EF54(&stage->cam, 1);
}

/* from m781DLL/lib:fn_1_10BF4 */
M727_TREE *fn_1_14FC(M727_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_74 = NULL;
        if (del > 0) {
            fn_1_E3F4(tree);
        }
    }
    return tree;
}

/* ---- the falling object (1558-3940) ---- */

M727_STATEPAIR *fn_1_2990(M727_TREE *tree, s32 *key);
void fn_1_2AF8(M727_TREENODE **result, M727_TREE *tree, s32 *key);
M727_TREE *fn_1_3070(M727_TREE *tree, u8 *comp, u8 *alloc);
void fn_1_2C04(M727_TREE *tree, M727_TREENODE *node);
void fn_1_2078(M727_BOMB *bomb);


void fn_1_2120(M727_BOMB *bomb);
void fn_1_21D8(M727_BOMB *bomb);
void fn_1_23D0(M727_BOMB *bomb);
void fn_1_2438(M727_BOMB *bomb);
void fn_1_24C8(M727_BOMB *bomb);
void fn_1_259C(M727_BOMB *bomb);
void fn_1_25D0(M727_BOMB *bomb);
void fn_1_2678(M727_BOMB *bomb);

M727_BOMB *fn_1_1DE4(M727_BOMB *bomb, s16 del);
void fn_1_1EC0(M727_BOMB *bomb);

M727_PTMF lbl_1_data_88 = { 0, -1, fn_1_2118 };
M727_PTMF lbl_1_data_94 = { 0, -1, fn_1_2078 };
M727_PTMF lbl_1_data_A0 = { 0, -1, fn_1_211C };
M727_PTMF lbl_1_data_AC = { 0, -1, fn_1_21D8 };
M727_PTMF lbl_1_data_B8 = { 0, -1, fn_1_2120 };
M727_PTMF lbl_1_data_C4 = { 0, -1, fn_1_23D0 };
M727_PTMF lbl_1_data_D0 = { 0, -1, fn_1_24C8 };
M727_PTMF lbl_1_data_DC = { 0, -1, fn_1_2438 };
M727_PTMF lbl_1_data_E8 = { 0, -1, fn_1_259C };
M727_PTMF lbl_1_data_F4 = { 0, -1, fn_1_2678 };
M727_PTMF lbl_1_data_100 = { 0, -1, fn_1_25D0 };
M727_PTMF lbl_1_data_10C = { 0, -1, fn_1_27A0 };
void *lbl_1_data_130[4] = { NULL, NULL, fn_1_1DE4, fn_1_1EC0 };

#define M727_BombSet(b, n) M727_SMSET(&(b)->sm, n, fn_1_2990, fn_1_2AF8)

/* The falling object at pos, facing pos2 (the player). */
M727_BOMB *fn_1_1558(M727_BOMB *bomb, HuVecF *pos, HuVecF *pos2)
{
    u8 comp;
    u8 alloc;
    M727_EASE ease;

    fn_1_183C4(&bomb->listener, 1);
    bomb->listener.vtbl = lbl_1_data_130;
    fn_1_1208(&bomb->ease, 0.0f, 0);
    bomb->sm.owner = bomb;
    bomb->sm.cur = -1;
    fn_1_3070(&bomb->sm.map, &comp, &alloc);
    fn_1_1E0D0(&bomb->mm, 0x690009);
    bomb->model2.id = -1;
    fn_1_1C574(&bomb->model2, 0x69000D);
    fn_1_1C9DC(&bomb->model2, 0x40000002);
    fn_1_1C9DC(&bomb->model2, 1);
    fn_1_1E2EC(&bomb->mm, 0x69000A);
    fn_1_1E2EC(&bomb->mm, 0x69000B);
    fn_1_1E2EC(&bomb->mm, 0x69000C);
    fn_1_1CD70(&bomb->mm.model, 2);
    fn_1_1C9DC(&bomb->mm.model, 0x40000001);
    M727_SMADD(&bomb->sm, 0, "idle", lbl_1_data_88, lbl_1_data_94, lbl_1_data_A0, fn_1_2990);
    M727_SMADD(&bomb->sm, 1, "fall", lbl_1_data_AC, lbl_1_data_B8, lbl_1_data_C4, fn_1_2990);
    M727_SMADD(&bomb->sm, 2, "exp", lbl_1_data_D0, lbl_1_data_DC, lbl_1_data_E8, fn_1_2990);
    M727_SMADD(&bomb->sm, 3, "revive", lbl_1_data_F4, lbl_1_data_100, lbl_1_data_10C, fn_1_2990);
    M727_BombSet(bomb, 0);
    bomb->pos = *pos;
    bomb->home = *pos;
    PSVECSubtract(pos2, pos, &bomb->dir);
    bomb->dir.y = 0.0f;
    PSVECNormalize(&bomb->dir, &bomb->dir);
    bomb->vel.x = 0.0f;
    bomb->vel.y = 0.0f;
    bomb->vel.z = 0.0f;
    bomb->yaw = 57.295780181884766 * atan2(bomb->dir.x, bomb->dir.z);
    fn_1_1208(&ease, 0.0f, 0);
    bomb->ease = ease;
    return bomb;
}

M727_BOMB *fn_1_1DE4(M727_BOMB *bomb, s16 del)
{
    if (bomb) {
        bomb->listener.vtbl = lbl_1_data_130;
        if (&bomb->model2) {
            fn_1_1C994(&bomb->model2, -1);
        }
        fn_1_1E260(&bomb->mm, -1);
        if (&bomb->sm && &bomb->sm.map && &bomb->sm.map && bomb->sm.map.root) {
            fn_1_2C04(&bomb->sm.map, bomb->sm.map.root);
        }
        fn_1_184A0(&bomb->listener, 0);
        if (del > 0) {
            fn_1_E3F4(bomb);
        }
    }
    return bomb;
}

/* Update: state, move, ease the scale, face yaw. */
void fn_1_1EC0(M727_BOMB *bomb)
{
    HuVecF rot = { 0.0f, 0.0f, 0.0f };

    M727_SMUPDATE(&bomb->sm, fn_1_2990);
    PSVECAdd(&bomb->vel, &bomb->pos, &bomb->pos);
    fn_1_1CAFC(&bomb->mm.model, &bomb->pos);
    fn_1_3830(&bomb->ease);
    rot.x = bomb->ease.cur;
    rot.y = bomb->yaw;
    fn_1_1CB8C(&bomb->mm.model, &rot);
}

/* Throw: the fall state. */
void fn_1_1FA4(M727_BOMB *bomb)
{
    M727_BombSet(bomb, 1);
}

/* idle: enter. Still at home. */
void fn_1_2078(M727_BOMB *bomb)
{
    bomb->vel.x = 0.0f;
    bomb->vel.y = 0.0f;
    bomb->vel.z = 0.0f;
    fn_1_1E540(&bomb->mm, 0x69000A, 3.0f, 0.0f, 0x40000001);
    bomb->pos = bomb->home;
}

void fn_1_2118(void *a, void *b) { }

void fn_1_211C(void *a, void *b) { }

/* fall: enter. Tilt forward, play the throw motion, fly along dir. */
void fn_1_2120(M727_BOMB *bomb)
{
    bomb->count = 0;
    fn_1_1208(&bomb->ease, 10.0f, fn_1_E0(0.3));
    fn_1_1E540(&bomb->mm, 0x69000B, 4.0f, 4.0f, 0);
    PSVECScale(&bomb->dir, &bomb->vel, 5.83333349f);
}

/* fall: update. Under 100 it explodes; after half a second it drops. */
void fn_1_21D8(M727_BOMB *bomb)
{
    float t;
    s32 se;

    if (bomb->pos.y < 100.0f) {
        M727_BombSet(bomb, 2);
    }
    else {
        if (bomb->count == 0) {
            t = fn_1_E0(0.5);
            if (fn_1_1D9B0(&bomb->mm.model) > t) {
                fn_1_1E540(&bomb->mm, 0x69000C, 10.0f, 10.0f, 0x40000001);
                bomb->vel.y -= 0.2722222222222222 * fn_1_E0(0.5);
                bomb->count++;
                if (bomb->pos.x < 0.0f) {
                    se = 0x5CA;
                }
                else {
                    se = 0x5CB;
                }
                fn_1_A820(se);
            }
        }
        if (bomb->count >= 1) {
            bomb->vel.y -= 0.2722222222222222;
        }
    }
}

/* fall: leave. */
void fn_1_23D0(M727_BOMB *bomb)
{
    M727_EASE ease;

    fn_1_1208(&ease, 0.0f, 0);
    bomb->ease = ease;
}

/* exp: enter. A breaking copy of the model and the explosion effect. */
void fn_1_2438(M727_BOMB *bomb)
{
    s16 id = Hu3DModelLinkDieCreate(bomb->model2.id);
    Hu3DModelAttrSet(id, 0x8000000);
    Hu3DModelAttrReset(id, 0x40000002);
    Hu3DModelAttrReset(id, 1);
    Hu3DModelPosSetV(id, &bomb->pos);
    fn_1_B524(1, 0x323, &bomb->pos);
}

/* exp: update. Straight to revive. */
void fn_1_24C8(M727_BOMB *bomb)
{
    M727_BombSet(bomb, 3);
}

/* exp: leave. */
void fn_1_259C(M727_BOMB *bomb)
{
    bomb->vel.x = 0.0f;
    bomb->vel.y = 0.0f;
    bomb->vel.z = 0.0f;
}

/* revive: enter. Back over home, 750 up. */
void fn_1_25D0(M727_BOMB *bomb)
{
    s32 se;

    bomb->pos = bomb->home;
    bomb->pos.y += 750.0;
    fn_1_1E44C(&bomb->mm, 0x69000A, 0x40000001);
    if (bomb->pos.x < 0.0f) {
        se = 0x5CC;
    }
    else {
        se = 0x5CD;
    }
    fn_1_A820(se);
}

/* revive: update. Falls until it reaches home, then idle and a puff of smoke. */
void fn_1_2678(M727_BOMB *bomb)
{
    if (bomb->pos.y < bomb->home.y) {
        bomb->pos.y = bomb->home.y;
        bomb->vel.y = 0.0f;
        M727_BombSet(bomb, 0);
        CharEffectSmokeCreate(1, &bomb->home);
    }
    else {
        bomb->vel.y -= 0.8166666666666667;
    }
}

void fn_1_27A0(void *a, void *b) { }

/* from m781DLL/lib:fn_1_12DF0 */
M727_MODEL *fn_1_27A4(M727_MODEL *vec, s16 del)
{
    if (vec) {
        fn_1_1C994(vec, -1);
        if (del > 0) {
            fn_1_E3F4(vec);
        }
    }
    return vec;
}

/* from m781DLL/game:fn_1_5E64 */
M727_SM *fn_1_27FC(M727_SM *sm, s16 del)
{
    if (sm) {
        if (&sm->map) {
            if (&sm->map && M727_TreeRoot(&sm->map)) {
                fn_1_2C04(&sm->map, M727_TreeRoot(&sm->map));
            }
        }
        if (del > 0) {
            fn_1_E3F4(sm);
        }
    }
    return sm;
}

/* from m781DLL/game:fn_1_5EF8 */
M727_TREE *fn_1_2890(M727_TREE *tree, s16 del)
{
    if (tree) {
        if (tree && M727_TreeRoot(tree)) {
            fn_1_2C04(tree, M727_TreeRoot(tree));
        }
        if (del > 0) {
            fn_1_E3F4(tree);
        }
    }
    return tree;
}

/* from m781DLL/game:fn_1_5FA8 */
M727_TREE *fn_1_2914(M727_TREE *tree, s16 del)
{
    if (tree) {
        if (M727_TreeRoot(tree)) {
            fn_1_2C04(tree, M727_TreeRoot(tree));
        }
        if (del > 0) {
            fn_1_E3F4(tree);
        }
    }
    return tree;
}

/* from m781DLL/game:fn_1_6024 */
M727_STATEPAIR *fn_1_2990(M727_TREE *tree, s32 *key)
{
    M727_TREENODE *found = NULL;
    M727_TREENODE *parent = M727_TREE_END(tree);
    M727_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M727_STATEPAIR pair;

    while (node) {
        parent = node;
        if (M727_StateLess(&tree->comp, key, (s32 *)&node->key)) {
            node = node->left;
            left = TRUE;
        }
        else {
            found = parent;
            node = node->right;
            left = FALSE;
            leftmost = FALSE;
        }
    }
    if (found == NULL || M727_StateLess(&tree->comp, (s32 *)&found->key, key)) {
        pair.key = *key;
        return (M727_STATEPAIR *)&fn_1_30B0(tree, parent, left, leftmost, &pair)->key;
    }
    return (M727_STATEPAIR *)&found->key;
}

/* from m781DLL/game:fn_1_618C */
void fn_1_2AF8(M727_TREENODE **result, M727_TREE *tree, s32 *key)
{
    M727_TREENODE *node = tree->root;
    M727_TREENODE *lower = M727_TREE_END(tree);

    while (node) {
        if (!M727_StateLess(&tree->comp, (s32 *)&node->key, key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M727_TREE_END(tree) || M727_StateLess(&tree->comp, key, (s32 *)&lower->key)) {
        *result = M727_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

/* from m781DLL/game:fn_1_6298 */
void fn_1_2C04(M727_TREE *tree, M727_TREENODE *node)
{
    if (node->left) {
        fn_1_2C04(tree, node->left);
    }
    if (node->right) {
        fn_1_2C04(tree, node->right);
    }
    fn_1_3940(fn_1_306C(tree), &node->key);
    fn_1_3918(fn_1_3064(tree), node, 1);
}

/* from m781DLL/game:fn_1_66F8 */
void *fn_1_3064(M727_TREE *tree)
{
    return &tree->root;
}

/* allocator getter (empty in the target) */
void *fn_1_306C(M727_TREE *tree)
{
    return NULL;
}

/* from m781DLL/game:fn_1_6704 */
M727_TREE *fn_1_3070(M727_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M727_TREE_END(tree);
    return tree;
}

/* from m781DLL/game:fn_1_6744 */
M727_TREENODE *fn_1_30B0(M727_TREE *tree, M727_TREENODE *parent, u8 left, u8 leftmost, M727_STATEPAIR *value)
{
    M727_TREENODE *node;
    M727_STATEPAIR *dst;

    if (tree->size > (u32)-1 - 1) {
        fprintf(M727_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_E2F4(0x38);
    if (node == NULL) {
        fprintf(M727_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    dst = (M727_STATEPAIR *)&node->key;
    if (dst) {
        *dst = *value;
    }
    node->right = NULL;
    node->left = NULL;
    node->parentColor = (u32)parent | (node->parentColor & 1);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    tree->size++;
    fn_1_3260(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* from m781DLL/game:fn_1_68F4 */
void fn_1_3260(M727_TREENODE *x, M727_TREENODE *root)
{
    M727_TREENODE *y;
    x->parentColor |= 1;
    while (x != root && M727_TREE_RED(M727_TREE_PARENT(x))) {
        M727_TREENODE *parent = M727_TREE_PARENT(x);
        M727_TREENODE *grand = M727_TREE_PARENT(parent);
        if (parent == grand->left) {
            y = grand->right;
            if (y && M727_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->right) {
                    x = parent;
                    fn_1_3768(x, &root);
                }
                M727_TREE_PARENT(x)->parentColor &= ~1;
                M727_TREE_PARENT(M727_TREE_PARENT(x))->parentColor |= 1;
                fn_1_36A0(M727_TREE_PARENT(M727_TREE_PARENT(x)), &root);
            }
        }
        else {
            y = grand->left;
            if (y && M727_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->left) {
                    x = parent;
                    fn_1_36A0(x, &root);
                }
                M727_TREE_PARENT(x)->parentColor &= ~1;
                M727_TREE_PARENT(M727_TREE_PARENT(x))->parentColor |= 1;
                fn_1_3768(M727_TREE_PARENT(M727_TREE_PARENT(x)), &root);
            }
        }
    }
    root->parentColor &= ~1;
}

/* from m781DLL/game:fn_1_6D34 */
void fn_1_36A0(M727_TREENODE *x, M727_TREENODE **root)
{
    M727_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M727_TREE_PARENT(x)->left) {
        M727_TREE_PARENT(x)->left = y;
    }
    else {
        M727_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* from m781DLL/game:fn_1_6D34 */
void fn_1_3768(M727_TREENODE *x, M727_TREENODE **root)
{
    M727_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M727_TREE_PARENT(x)->left) {
        M727_TREE_PARENT(x)->left = y;
    }
    else {
        M727_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* from m781DLL/game:fn_1_2B58 */
float fn_1_3830(M727_EASE *ease)
{
    float cur = ease->cur;
    if (ease->count <= ease->max) {
        double t = (double)++ease->count / (double)(ease->max + 1);
        cur = ease->from * (1.0 - t) + ease->to * t;
        ease->cur = cur;
    }
    return cur;
}

void fn_1_3910(void *a, void *b) { }

void fn_1_3914(void *a, void *b) { }

/* from m781DLL/game:fn_1_5F7C */
void fn_1_3918(void *alloc, void *p, s32 num)
{
    fn_1_E3F4(p);
}

void fn_1_3940(void *a, void *b) { }

/* ---- a side (3944-56E4) ---- */

/* std::random_shuffle */
static inline void M727_Shuffle(s32 *first, s32 *last)
{
    s32 n = last - first;
    s32 *p;
    s32 tmp;

    if (n > 1) {
        last--;
        while (first < last) {
            p = first + fn_1_21628(n);
            tmp = *first;
            *first = *p;
            *p = tmp;
            first++;
            n--;
        }
    }
}

/* The board slot whose turn it is (side 0 has one). */
static inline s32 M727_SideSlot(M727_SIDE *side)
{
    return side->no == 0 ? 0 : side->order2[side->turn];
}

/* The target index of this turn. */
static inline s32 M727_SideTurn(M727_SIDE *side)
{
    return side->no == 0 ? side->turn : side->order2[side->turn];
}

static inline void M727_SideReset(M727_SIDE *side)
{
    s32 i;
    s32 j;
    s32 k;
    s32 m;

    for (i = 0; i < 6; i++) {
        side->order[i] = i;
    }
    M727_Shuffle(side->order, side->order + 6);
    for (j = 0; j < 3; j++) {
        side->order2[j] = j;
    }
    M727_Shuffle(side->order2, side->order2 + 3);
    if (side->no == 0) {
        for (k = 0; k < 5; k++) {
            Hu3DAnimBankSet(side->anims[k], side->order[k]);
        }
    }
    else {
        for (m = 0; m < 3; m++) {
            Hu3DAnimBankSet(side->anims[m], side->order[m]);
        }
    }
    side->comChoice = -1;
    side->comWait = 0;
    side->comReady = 0;
    side->turn = 0;
}

extern char *lbl_1_data_184[];
extern s32 lbl_1_data_198[4];
extern float lbl_1_data_1A8[4];
extern void *lbl_1_data_1E8[];
extern s32 lbl_1_bss_80;
extern s8 lbl_1_bss_84;
M727_MODEL **fn_1_55A4(M727_MODEL **slot, s16 del);
void fn_1_5620(M727_MODEL **slot);
M727_EASE *fn_1_564C(M727_EASE *ease);
void fn_1_5680(M727_MODEL **slot, M727_MODEL *model);
M727_MODEL *fn_1_5688(M727_MODEL *model);
M727_EASE *fn_1_5694(M727_EASE *ease, float to);
void fn_1_6404(M727_PLOBJ *pl);
void fn_1_64D8(M727_PLOBJ *pl);
void fn_1_6500(M727_PLOBJ *pl);
void fn_1_81B8(HuVecF *from, HuVecF *to);

M727_SIDE *fn_1_3944(M727_SIDE *side, s32 no)
{
    M727_MODEL *mark;
    s32 i;
    s32 j;

    fn_1_183C4(&side->listener, 2);
    fn_1_13B20(&side->recv);
    side->listener.vtbl = lbl_1_data_1E8;
    side->recv.vtbl = lbl_1_data_1E8 + 4;
    side->no = no;
    __construct_array(side->models, fn_1_5688, fn_1_27A4, sizeof(M727_MODEL), 3);
    __construct_array(side->ease, fn_1_564C, NULL, sizeof(M727_EASE), 3);
    __construct_array(side->marks, fn_1_5620, fn_1_55A4, sizeof(M727_MODEL *), 3);
    side->num = side->no == 0 ? 5 : 3;
    if (side->no == 0) {
        fn_1_1C574(&side->models[0], 0x690003);
        fn_1_1CD70(&side->models[0], 3);
        for (i = 0; i < 5; i++) {
            side->anims[i] = Hu3DAnimCreate(fn_1_D45C(0x690004), side->models[0].id, lbl_1_data_184[i]);
            Hu3DAnimBankSet(side->anims[i], 0);
        }
        mark = fn_1_E2F4(sizeof(M727_MODEL));
        if (mark) {
            mark = fn_1_1C530(mark, 0x690005);
        }
        M727_ModelPtrReset(&side->marks[0], mark);
        fn_1_1C9DC(side->marks[0], 0x40000002);
    }
    else {
        for (j = 0; j < 3; j++) {
            fn_1_1C574(&side->models[j], 0x690002);
            side->anims[j] = Hu3DAnimCreate(fn_1_D45C(0x690004), side->models[j].id, "a");
            Hu3DAnimBankSet(side->anims[j], 0);
            mark = fn_1_E2F4(sizeof(M727_MODEL));
            if (mark) {
                mark = fn_1_1C530(mark, 0x690006 + j);
            }
            M727_ModelPtrReset(&side->marks[j], mark);
            fn_1_1C9DC(side->marks[j], 0x40000002);
        }
    }
    fn_1_13C28(&side->recv, 0);
    fn_1_13C28(&side->recv, (s32)side);
    side->active = 0;
    side->score = 0;
    fn_1_3D74(side);
    side->blink = 0;
    return side;
}

M727_SIDE *fn_1_3C7C(M727_SIDE *side, s16 del)
{
    if (side) {
        side->listener.vtbl = lbl_1_data_1E8;
        side->recv.vtbl = lbl_1_data_1E8 + 4;
        __destroy_arr(side->marks, fn_1_55A4, sizeof(M727_MODEL *), 3);
        __destroy_arr(side->models, fn_1_27A4, sizeof(M727_MODEL), 3);
        fn_1_13B3C(&side->recv, 0);
        fn_1_184A0(&side->listener, 0);
        if (del > 0) {
            fn_1_E3F4(side);
        }
    }
    return side;
}

void fn_1_3D2C(M727_SIDE *side, M727_PLOBJ *pl, s32 slot)
{
    if (side->no == 0) {
        side->players[0] = pl;
    }
    else {
        side->players[slot] = pl;
    }
}

void fn_1_3D50(M727_SIDE *side, M727_BOMB *bomb, s32 slot)
{
    if (side->no == 0) {
        side->bombs[0] = bomb;
    }
    else {
        side->bombs[slot] = bomb;
    }
}

void fn_1_3D74(M727_SIDE *side)
{
    M727_SideReset(side);
}

s32 fn_1_3F54(M727_SIDE *side)
{
    return M727_SideSlot(side);
}

s32 fn_1_3F7C(M727_SIDE *side)
{
    return M727_SideTurn(side);
}

/* The button pressed this frame (0-6), or -1. A computer player answers after a delay,
   right with odds lbl_1_data_198 by level. */
s32 fn_1_3FA4(M727_SIDE *side)
{
    static const u16 buttons[7] = { 0x100, 0x200, 0x4000, 0x2000, 0x800, 0x400, 0x10 };
    M727_PLAYER *player = side->players[M727_SideSlot(side)]->player;
    s32 level;
    s32 choice;
    u8 cheat;
    float delay;
    u16 btn;
    s32 i;

    if (fn_1_20234(player)) {
        if (!side->comWait) {
            side->comWait = 1;
            level = fn_1_20260(player);
            choice = side->order[M727_SideTurn(side)];
            cheat = 0;
            if (fn_1_21628(lbl_1_data_198[level]) == 1 && level < 2) {
                choice++;
                cheat = 1;
            }
            side->comChoice = choice;
            if (cheat) {
                delay = 0.8f;
            }
            else {
                delay = lbl_1_data_1A8[level] + fn_1_216E4(-0.5f, 0.5f);
            }
            fn_1_13F40((s32)side, 11, delay);
            return -1;
        }
        if (side->comReady) {
            side->comReady = 0;
            side->comWait = 0;
            fn_1_A820(side->no == 0 ? 0x5C5 : 0x5C6);
            return side->comChoice;
        }
        return -1;
    }
    btn = fn_1_206D4(player) & 0x6F00;
    if (btn == 0) {
        return -1;
    }
    for (i = 0; i < 7; i++) {
        if (btn == buttons[i]) {
            break;
        }
    }
    fn_1_A820(side->no == 0 ? 0x5C5 : 0x5C6);
    return i;
}

static inline void M727_SideSetScale(M727_MODEL *model, M727_EASE *ease)
{
    float s = fn_1_3830(ease);
    float t = fn_1_1DA9C(model);
    Hu3DData[model->id].clusterTime[0] = s * t;
}

/* Update: blink, board scales, then read the answer. */
void fn_1_41EC(M727_SIDE *side)
{
    M727_EASE *ease;
    s32 choice;
    s32 i;

    fn_1_4934(side);
    if (side->no == 0) {
        M727_SideSetScale(&side->models[0], &side->ease[0]);
    }
    else {
        for (i = 0; i < 3; i++) {
            M727_SideSetScale(&side->models[i], &side->ease[i]);
        }
    }
    ease = &side->ease[M727_SideSlot(side)];
    if (ease->count > ease->max && lbl_1_bss_4C && side->active) {
        if (side->no != 0 && side->players[M727_SideSlot(side)]->sm.cur != 0) {
            return;
        }
        if (side->no == 0 && side->players[M727_SideSlot(side)]->sm.cur == 2) {
            return;
        }
        choice = fn_1_3FA4(side);
        if (choice >= 0) {
            fn_1_6404(side->players[M727_SideSlot(side)]);
            if (side->no == 0) {
                if (choice == side->order[M727_SideTurn(side)]) {
                    fn_1_13F40((s32)side, 4, 0.0f);
                }
                else {
                    fn_1_13F40((s32)side, 5, 0.5f);
                    side->active = 0;
                }
            }
            else {
                side->active = 0;
                if (choice == side->order[M727_SideTurn(side)]) {
                    fn_1_13F40((s32)side, 4, 0.5f);
                }
                else {
                    fn_1_13F40((s32)side, 5, 0.5f);
                }
            }
        }
    }
}

/* Right answer: the player cheers, the target drops; after the last one the side scores. */
void fn_1_4558(M727_SIDE *side)
{
    fn_1_A820(side->no == 0 ? 0x5C7 : 0x5C8);
    fn_1_64D8(side->players[M727_SideSlot(side)]);
    if (side->no != 0) {
        fn_1_4A20(side, M727_SideSlot(side));
    }
    else {
        fn_1_4A20(side, M727_SideTurn(side));
    }
    if (++side->turn >= side->num) {
        side->active = 0;
        fn_1_4B28(side);
        if (side->no == 0) {
            fn_1_13F40((s32)side, 7, 0.2f);
            fn_1_13F40((s32)side, 7, 0.4f);
            fn_1_13F40((s32)side, 7, 0.6f);
            fn_1_13F40((s32)side, 10, 2.0f);
        }
        else {
            fn_1_13F40((s32)side, 7, 0.2f);
            fn_1_13F40((s32)side, 8, 0.4f);
            fn_1_13F40((s32)side, 9, 0.6f);
            fn_1_13F40((s32)side, 10, 2.0f);
        }
        side->score += 3;
    }
    else if (side->no != 0) {
        fn_1_1208(&side->ease[M727_SideSlot(side)], 1.0f, fn_1_E0(0.4));
        fn_1_A820(0x5C2);
        fn_1_13F40((s32)side, 6, 0.4f);
    }
    else {
        side->active = 1;
    }
}

extern const HuVecF lbl_1_rodata_148[2];

/* A star flies from the side's corner to the player in slot. */
void fn_1_47E8(M727_SIDE *side, s32 slot)
{
    HuVecF pos = side->players[slot]->mover.pos;

    pos.y += 0.5f * fn_1_21040(side->players[slot]->player);
    fn_1_81B8((HuVecF *)&lbl_1_rodata_148[side->no], &pos);
}

/* Wrong answer: the object is thrown at the player. */
void fn_1_489C(M727_SIDE *side)
{
    s32 slot;

    fn_1_13F40((s32)side, 6, 1.0f);
    slot = M727_SideSlot(side);
    fn_1_1FA4(side->bombs[slot]);
    fn_1_6500(side->players[slot]);
}

/* Side 0's mark blinks while blink is set. */
void fn_1_4934(M727_SIDE *side)
{
    if (side->blink) {
        if (!lbl_1_bss_84) {
            lbl_1_bss_80 = 0;
            lbl_1_bss_84 = 1;
        }
        lbl_1_bss_80++;
        if (lbl_1_bss_80 & 1) {
            fn_1_1D890(side->marks[0], 0.0f);
        }
        else {
            fn_1_1D890(side->marks[0], fn_1_1DA9C(side->marks[0]));
        }
    }
}

extern const float lbl_1_rodata_160[5];

/* Shows target i as done. */
void fn_1_4A20(M727_SIDE *side, s32 i)
{
    if (side->no == 0) {
        fn_1_1CA14(side->marks[0], 0x40000002);
        fn_1_1CA14(side->marks[0], 0x40000004);
        fn_1_1D938(side->marks[0], 0.0f, lbl_1_rodata_160[i]);
        side->blink = 0;
    }
    else {
        fn_1_1CA14(side->marks[i], 0x40000002);
        fn_1_1D890(side->marks[i], 36.0f);
        fn_1_1D938(side->marks[i], 36.0f, 39.0f);
    }
}

/* All done: side 0 blinks, side 1's marks hold. */
void fn_1_4B28(M727_SIDE *side)
{
    s32 i;

    if (side->no == 0) {
        side->blink = 1;
    }
    else {
        for (i = 0; i < 3; i++) {
            fn_1_1D938(side->marks[i], 36.0f, 39.0f);
            fn_1_1C9DC(side->marks[i], 0x40000001);
            fn_1_1D890(side->marks[i], 36.0f);
            fn_1_1CA14(side->marks[i], 0x40000002);
        }
    }
}

static inline void M727_MarkReset(M727_SIDE *side, M727_MODEL *mark)
{
    if (side->no == 0) {
        side->blink = 0;
        fn_1_1D938(side->marks[0], 0.0f, fn_1_1DA9C(side->marks[0]));
        fn_1_1C9DC(side->marks[0], 0x40000004);
        fn_1_1CA14(side->marks[0], 0x40000001);
    }
    else {
        fn_1_1D938(mark, 0.0f, fn_1_1DA9C(mark));
        fn_1_1C9DC(mark, 0x40000002);
        fn_1_1D890(mark, 0.0f);
        fn_1_1CA14(mark, 0x40000001);
    }
}

/* Resets the mark of slot i. */
void fn_1_4C08(M727_SIDE *side, s32 i)
{
    M727_MarkReset(side, side->marks[i]);
}

static inline void M727_SideHide(M727_SIDE *side, s32 i)
{
    fn_1_1208(&side->ease[i], 0.0f, fn_1_E0(0.2));
    fn_1_A820(side->no == 0 ? 0x5C3 : 0x5C4);
    M727_MarkReset(side, side->marks[i]);
}

static inline void M727_SideStar(M727_SIDE *side, s32 slot)
{
    HuVecF pos = side->players[slot]->mover.pos;

    pos.y += 0.5f * fn_1_21040(side->players[slot]->player);
    fn_1_81B8((HuVecF *)&lbl_1_rodata_148[side->no], &pos);
}

/* Messages: 0 new round, 1-3 hide a board, 4 right, 5 wrong, 6 read again, 7-9 a star to
   a player, 10 hide the boards and start again, 11 the computer answers. */
void fn_1_4D34(M727_SIDE *side, M727_EVMSG *msg)
{
    s32 slot;

    switch (msg->p1) {
        case 0:
            side->active = 1;
            M727_SideReset(side);
            fn_1_1208(&side->ease[M727_SideSlot(side)], 1.0f, fn_1_E0(0.4));
            fn_1_A820(side->no == 0 ? 0x5C1 : 0x5C2);
            break;
        case 1:
            M727_SideHide(side, 0);
            break;
        case 2:
            M727_SideHide(side, 1);
            break;
        case 3:
            M727_SideHide(side, 2);
            break;
        case 4:
            fn_1_4558(side);
            break;
        case 5:
            fn_1_13F40((s32)side, 6, 1.0f);
            slot = M727_SideSlot(side);
            fn_1_1FA4(side->bombs[slot]);
            fn_1_6500(side->players[slot]);
            break;
        case 6:
            side->active = 1;
            break;
        case 7:
        case 8:
        case 9:
            M727_SideStar(side, msg->p1 - 7);
            break;
        case 10:
            if (side->no == 0) {
                fn_1_13F40((s32)side, 1, 0.2f);
            }
            else {
                fn_1_13F40((s32)side, 1, 0.1f);
                fn_1_13F40((s32)side, 2, 0.2f);
                fn_1_13F40((s32)side, 3, 0.3f);
            }
            fn_1_13F40((s32)side, 0, 0.5f);
            break;
        case 11:
            side->comReady = 1;
            break;
    }
}

/* from m781DLL/game:fn_1_27CC */
M727_MODEL **fn_1_55A4(M727_MODEL **slot, s16 del)
{
    M727_MODEL *model;

    if (slot) {
        model = *slot;
        if (model) {
            if (model) {
                fn_1_1C994(model, -1);
            }
            fn_1_E3F4(model);
        }
        if (del > 0) {
            fn_1_E3F4(slot);
        }
    }
    return slot;
}

void fn_1_5620(M727_MODEL **slot)
{
    fn_1_5680(slot, NULL);
}

M727_EASE *fn_1_564C(M727_EASE *ease)
{
    return fn_1_5694(ease, 0.0f);
}

void fn_1_5680(M727_MODEL **slot, M727_MODEL *model)
{
    *slot = model;
}

M727_MODEL *fn_1_5688(M727_MODEL *model)
{
    model->id = -1;
    return model;
}

M727_EASE *fn_1_5694(M727_EASE *ease, float to)
{
    fn_1_1208(ease, to, 0);
    return ease;
}

asm void fn_1_56D4(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_4D34
}

asm void fn_1_56DC(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_3C7C
}

/* ---- a player (56E4-78C4) ---- */

M727_STATEPAIR *fn_1_6FC0(M727_TREE *tree, s32 *key);
void fn_1_7128(M727_TREENODE **result, M727_TREE *tree, s32 *key);
M727_TREE *fn_1_76A0(M727_TREE *tree, u8 *comp, u8 *alloc);
void fn_1_7234(M727_TREE *tree, M727_TREENODE *node);
M727_MOVER *fn_1_78C4(M727_MOVER *mv);
void fn_1_7A08(M727_MOVER *mv, float dt);
void fn_1_7AC8(M727_MOVER *mv, HuVecF *at, u8 snap);
void fn_1_7C1C(M727_MOVER *mv, M727_MODEL *model);
void fn_1_678C(M727_PLOBJ *pl);
void fn_1_67E4(M727_PLOBJ *pl);
void fn_1_68C8(M727_PLOBJ *pl);
void fn_1_69A0(M727_PLOBJ *pl);
void fn_1_6ADC(M727_PLOBJ *pl);
void fn_1_6B1C(M727_PLOBJ *pl);
void fn_1_6B9C(M727_PLOBJ *pl);
void fn_1_6DA4(M727_PLOBJ *pl);
void fn_1_6E84(M727_PLOBJ *pl);
void fn_1_6EE4(M727_PLOBJ *pl);
M727_PLOBJ *fn_1_62B4(M727_PLOBJ *pl, s16 del);
void fn_1_636C(M727_PLOBJ *pl);

M727_PTMF lbl_1_data_210 = { 0, -1, fn_1_67E4 };
M727_PTMF lbl_1_data_21C = { 0, -1, fn_1_678C };
M727_PTMF lbl_1_data_228 = { 0, -1, fn_1_68C4 };
M727_PTMF lbl_1_data_234 = { 0, -1, fn_1_69A0 };
M727_PTMF lbl_1_data_240 = { 0, -1, fn_1_68C8 };
M727_PTMF lbl_1_data_24C = { 0, -1, fn_1_6ADC };
M727_PTMF lbl_1_data_258 = { 0, -1, fn_1_6B9C };
M727_PTMF lbl_1_data_264 = { 0, -1, fn_1_6B1C };
M727_PTMF lbl_1_data_270 = { 0, -1, fn_1_6DA0 };
M727_PTMF lbl_1_data_27C = { 0, -1, fn_1_6E30 };
M727_PTMF lbl_1_data_288 = { 0, -1, fn_1_6DA4 };
M727_PTMF lbl_1_data_294 = { 0, -1, fn_1_6E34 };
M727_PTMF lbl_1_data_2A0 = { 0, -1, fn_1_6EDC };
M727_PTMF lbl_1_data_2AC = { 0, -1, fn_1_6E84 };
M727_PTMF lbl_1_data_2B8 = { 0, -1, fn_1_6EE0 };
M727_PTMF lbl_1_data_2C4 = { 0, -1, fn_1_6F3C };
M727_PTMF lbl_1_data_2D0 = { 0, -1, fn_1_6EE4 };
M727_PTMF lbl_1_data_2DC = { 0, -1, fn_1_6F40 };
void *lbl_1_data_308[4] = { NULL, NULL, fn_1_62B4, fn_1_636C };

#define M727_PlSet(pl, n) M727_SMSET(&(pl)->sm, n, fn_1_6FC0, fn_1_7128)

/* The motions the player uses: idle, win, lose, push, hit, two for being hit. */
const u32 lbl_1_rodata_1A8[7] = { 0xB00000, 0xB00006, 0xB00007, 0xB00029, 0xB00018, 0xB00015, 0xB00016 };

/* The player at the stage object's matrix mtx, facing along its z axis. */
M727_PLOBJ *fn_1_56E4(M727_PLOBJ *pl, M727_PLAYER *player, HuVecF *mtx)
{
    u8 comp;
    u8 alloc;
    Mtx *m = (Mtx *)mtx;
    HuVecF pos;
    HuVecF fwd;

    fn_1_183C4(&pl->listener, 0);
    pl->listener.vtbl = lbl_1_data_308;
    pl->sm.owner = pl;
    pl->sm.cur = -1;
    fn_1_76A0(&pl->sm.map, &comp, &alloc);
    fn_1_78C4(&pl->mover);
    pl->player = player;
    fn_1_1D434(&player->chr.model);
    fn_1_11E64(&player->chr, (u32 *)lbl_1_rodata_1A8, 7);
    fn_1_11F1C(&player->chr, 0xB00000, 0x40000001);
    pos.x = (*m)[0][3];
    pos.y = (*m)[1][3];
    pos.z = (*m)[2][3];
    fwd.x = (*m)[0][2];
    fwd.y = (*m)[1][2];
    fwd.z = (*m)[2][2];
    PSVECAdd(&pos, &fwd, &fwd);
    pl->mover.pos = pos;
    fn_1_7AC8(&pl->mover, &fwd, 1);
    M727_SMADD(&pl->sm, 0, "idle", lbl_1_data_210, lbl_1_data_21C, lbl_1_data_228, fn_1_6FC0);
    M727_SMADD(&pl->sm, 1, "push", lbl_1_data_234, lbl_1_data_240, lbl_1_data_24C, fn_1_6FC0);
    M727_SMADD(&pl->sm, 2, "exec", lbl_1_data_258, lbl_1_data_264, lbl_1_data_270, fn_1_6FC0);
    M727_SMADD(&pl->sm, 3, "finish", lbl_1_data_27C, lbl_1_data_288, lbl_1_data_294, fn_1_6FC0);
    M727_SMADD(&pl->sm, 4, "win", lbl_1_data_2A0, lbl_1_data_2AC, lbl_1_data_2B8, fn_1_6FC0);
    M727_SMADD(&pl->sm, 5, "lose", lbl_1_data_2C4, lbl_1_data_2D0, lbl_1_data_2DC, fn_1_6FC0);
    M727_PlSet(pl, 0);
    pl->done = 0;
    pl->endTime = 0.0f;
    return pl;
}

/* from m781DLL/game:fn_1_5E64 */
M727_SM *fn_1_619C(M727_SM *sm, s16 del)
{
    if (sm) {
        if (&sm->map) {
            if (&sm->map && M727_TreeRoot(&sm->map)) {
                fn_1_7234(&sm->map, M727_TreeRoot(&sm->map));
            }
        }
        if (del > 0) {
            fn_1_E3F4(sm);
        }
    }
    return sm;
}

/* from m781DLL/game:fn_1_5EF8 */
M727_TREE *fn_1_6230(M727_TREE *tree, s16 del)
{
    if (tree) {
        if (tree && M727_TreeRoot(tree)) {
            fn_1_7234(tree, M727_TreeRoot(tree));
        }
        if (del > 0) {
            fn_1_E3F4(tree);
        }
    }
    return tree;
}

M727_PLOBJ *fn_1_62B4(M727_PLOBJ *pl, s16 del)
{
    if (pl) {
        pl->listener.vtbl = lbl_1_data_308;
        if (&pl->sm && &pl->sm.map && &pl->sm.map && M727_TreeRoot(&pl->sm.map)) {
            fn_1_7234(&pl->sm.map, M727_TreeRoot(&pl->sm.map));
        }
        fn_1_184A0(&pl->listener, 0);
        if (del > 0) {
            fn_1_E3F4(pl);
        }
    }
    return pl;
}

/* Update: state, turn toward the target heading, place the character. */
void fn_1_636C(M727_PLOBJ *pl)
{
    M727_SMUPDATE(&pl->sm, fn_1_6FC0);
    fn_1_7A08(&pl->mover, 0.0166666675f);
    fn_1_7C1C(&pl->mover, &pl->player->chr.model);
}

/* Presses a button. */
void fn_1_6404(M727_PLOBJ *pl)
{
    M727_PlSet(pl, 1);
}

/* Right answer (nothing to do). */
void fn_1_64D8(M727_PLOBJ *pl)
{
    fn_1_6788(pl, NULL);
}

/* Hit by the falling object. */
void fn_1_6500(M727_PLOBJ *pl)
{
    M727_PlSet(pl, 2);
}

/* The round is over: idle goes to finish. */
void fn_1_65D4(M727_PLOBJ *pl)
{
    pl->done = 1;
}

void fn_1_65E0(M727_PLOBJ *pl)
{
    M727_PlSet(pl, 4);
}

void fn_1_66B4(M727_PLOBJ *pl)
{
    M727_PlSet(pl, 5);
}

void fn_1_6788(void *a, void *b) { }

/* idle: enter. */
void fn_1_678C(M727_PLOBJ *pl)
{
    fn_1_11FEC(&pl->player->chr, 0xB00000, 10.0f, 0.0f, 0x40000001);
}

/* idle: update. To finish once the round is over. */
void fn_1_67E4(M727_PLOBJ *pl)
{
    if (pl->done) {
        M727_PlSet(pl, 3);
    }
}

void fn_1_68C4(void *a, void *b) { }

/* push: enter. The push motion (snapped on the left side). */
void fn_1_68C8(M727_PLOBJ *pl)
{
    M727_MOVER *mv = &pl->mover;

    if (mv->pos.x < 0.0f) {
        fn_1_11F1C(&pl->player->chr, 0xB00029, 0);
        fn_1_12118(&pl->player->chr, 0.0f);
    }
    else {
        fn_1_11FEC(&pl->player->chr, 0xB00029, 10.0f, 0.0f, 0);
    }
    pl->time = 0.3f + lbl_1_bss_48;
    pl->step = 0;
}

/* push: update. A hit mark after 0.3 seconds, back to idle when the motion ends. */
void fn_1_69A0(M727_PLOBJ *pl)
{
    switch (pl->step) {
        case 0:
            if (lbl_1_bss_48 > pl->time) {
                CharModelHitCreate(fn_1_201FC(pl->player));
                pl->step++;
            }
            break;
        case 1:
            if (fn_1_1DCE0(&pl->player->chr.model)) {
                M727_PlSet(pl, 0);
            }
            break;
    }
}

/* push: leave. The hit mark if it has not shown yet. */
void fn_1_6ADC(M727_PLOBJ *pl)
{
    if (pl->step == 0) {
        CharModelHitCreate(fn_1_201FC(pl->player));
    }
}

/* exec: enter. */
void fn_1_6B1C(M727_PLOBJ *pl)
{
    pl->step = 0;
    fn_1_11FEC(&pl->player->chr, 0xB00018, 10.0f, 0.0f, 0);
    pl->time = 1.0f + lbl_1_bss_48;
}

/* exec: update. Knocked down, rumble, get up, back to idle. */
void fn_1_6B9C(M727_PLOBJ *pl)
{
    switch (pl->step) {
        case 0:
            if (lbl_1_bss_48 > pl->time) {
                pl->step++;
                pl->time = 2.0f + lbl_1_bss_48;
                fn_1_11FEC(&pl->player->chr, 0xB00015, 10.0f, 0.0f, 0x40000001);
                fn_1_2027C(pl->player, 1, 30);
            }
            break;
        case 1:
            if (lbl_1_bss_48 > pl->time) {
                pl->step++;
                fn_1_11FEC(&pl->player->chr, 0xB00016, 10.0f, 0.0f, 0);
            }
            break;
        case 2:
            if (fn_1_1DCE0(&pl->player->chr.model)) {
                pl->step++;
                M727_PlSet(pl, 0);
            }
            break;
    }
}

void fn_1_6DA0(void *a, void *b) { }

/* finish: enter. Turn toward the camera. */
void fn_1_6DA4(M727_PLOBJ *pl)
{
    static const HuVecF at = { 0.0f, 0.0f, 900.0f };

    fn_1_7AC8(&pl->mover, (HuVecF *)&at, 0);
    fn_1_11FEC(&pl->player->chr, 0xB00000, 3.0f, 3.0f, 0x40000001);
    pl->endTime = 1.0f + lbl_1_bss_48;
}

void fn_1_6E30(void *a, void *b) { }

void fn_1_6E34(void *a, void *b) { }

/* Finished turning. */
BOOL fn_1_6E38(M727_PLOBJ *pl)
{
    BOOL done = FALSE;

    if (pl->sm.cur == 3 && pl->endTime < lbl_1_bss_48) {
        done = TRUE;
    }
    return done;
}

/* win: enter. */
void fn_1_6E84(M727_PLOBJ *pl)
{
    fn_1_11FEC(&pl->player->chr, 0xB00006, 10.0f, 0.0f, 0);
}

void fn_1_6EDC(void *a, void *b) { }

void fn_1_6EE0(void *a, void *b) { }

/* lose: enter. */
void fn_1_6EE4(M727_PLOBJ *pl)
{
    fn_1_11FEC(&pl->player->chr, 0xB00007, 10.0f, 0.0f, 0);
}

void fn_1_6F3C(void *a, void *b) { }

void fn_1_6F40(void *a, void *b) { }

/* from m781DLL/game:fn_1_5FA8 */
M727_TREE *fn_1_6F44(M727_TREE *tree, s16 del)
{
    if (tree) {
        if (M727_TreeRoot(tree)) {
            fn_1_7234(tree, M727_TreeRoot(tree));
        }
        if (del > 0) {
            fn_1_E3F4(tree);
        }
    }
    return tree;
}

/* from m781DLL/game:fn_1_6024 */
M727_STATEPAIR *fn_1_6FC0(M727_TREE *tree, s32 *key)
{
    M727_TREENODE *found = NULL;
    M727_TREENODE *parent = M727_TREE_END(tree);
    M727_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M727_STATEPAIR pair;

    while (node) {
        parent = node;
        if (M727_StateLess(&tree->comp, key, (s32 *)&node->key)) {
            node = node->left;
            left = TRUE;
        }
        else {
            found = parent;
            node = node->right;
            left = FALSE;
            leftmost = FALSE;
        }
    }
    if (found == NULL || M727_StateLess(&tree->comp, (s32 *)&found->key, key)) {
        pair.key = *key;
        return (M727_STATEPAIR *)&fn_1_76E0(tree, parent, left, leftmost, &pair)->key;
    }
    return (M727_STATEPAIR *)&found->key;
}

/* from m781DLL/game:fn_1_618C */
void fn_1_7128(M727_TREENODE **result, M727_TREE *tree, s32 *key)
{
    M727_TREENODE *node = tree->root;
    M727_TREENODE *lower = M727_TREE_END(tree);

    while (node) {
        if (!M727_StateLess(&tree->comp, (s32 *)&node->key, key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M727_TREE_END(tree) || M727_StateLess(&tree->comp, key, (s32 *)&lower->key)) {
        *result = M727_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

/* from m781DLL/game:fn_1_6298 */
void fn_1_7234(M727_TREE *tree, M727_TREENODE *node)
{
    if (node->left) {
        fn_1_7234(tree, node->left);
    }
    if (node->right) {
        fn_1_7234(tree, node->right);
    }
    fn_1_78C0(fn_1_769C(tree), &node->key);
    fn_1_7898(fn_1_7694(tree), node, 1);
}

/* from m781DLL/game:fn_1_66F8 */
void *fn_1_7694(M727_TREE *tree)
{
    return &tree->root;
}

/* allocator getter (empty in the target) */
void *fn_1_769C(M727_TREE *tree)
{
    return NULL;
}

/* from m781DLL/game:fn_1_6704 */
M727_TREE *fn_1_76A0(M727_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M727_TREE_END(tree);
    return tree;
}

/* from m781DLL/game:fn_1_6744 */
M727_TREENODE *fn_1_76E0(M727_TREE *tree, M727_TREENODE *parent, u8 left, u8 leftmost, M727_STATEPAIR *value)
{
    M727_TREENODE *node;
    M727_STATEPAIR *dst;

    if (tree->size > (u32)-1 - 1) {
        fprintf(M727_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_E2F4(0x38);
    if (node == NULL) {
        fprintf(M727_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    dst = (M727_STATEPAIR *)&node->key;
    if (dst) {
        *dst = *value;
    }
    node->right = NULL;
    node->left = NULL;
    node->parentColor = (u32)parent | (node->parentColor & 1);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    tree->size++;
    fn_1_3260(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

void fn_1_7890(void *a, void *b) { }

void fn_1_7894(void *a, void *b) { }

/* from m781DLL/game:fn_1_5F7C */
void fn_1_7898(void *alloc, void *p, s32 num)
{
    fn_1_E3F4(p);
}

void fn_1_78C0(void *a, void *b) { }

/* ---- the mover (78C4-7C68) ---- */

#define M727_DEG2RAD(d) ((float)(3.141592653589793 * (d) / 180.0))

M727_MOVER *fn_1_78C4(M727_MOVER *mv)
{
    mv->pos.x = 0.0f;
    mv->pos.y = 0.0f;
    mv->pos.z = 0.0f;
    mv->dir.x = 0.0f;
    mv->dir.y = 0.0f;
    mv->dir.z = 0.0f;
    mv->targetDir.x = 0.0f;
    mv->targetDir.y = 0.0f;
    mv->targetDir.z = 0.0f;
    mv->yaw = 0.0f;
    mv->targetYaw = 0.0f;
    return mv;
}

/* The unit vector of heading deg. */
void fn_1_7978(HuVecF *dir, float deg)
{
    float rad = M727_DEG2RAD(deg);

    dir->x = sin(rad);
    dir->z = cos(rad);
    dir->y = 0.0f;
}

/* Turns toward the target at up to 720 degrees a second. */
void fn_1_7A08(M727_MOVER *mv, float dt)
{
    float rad;

    mv->yaw += fn_1_1C2B4(mv->targetYaw, mv->yaw, 720.0f * dt);
    rad = M727_DEG2RAD(mv->yaw);
    mv->dir.x = sin(rad);
    mv->dir.z = cos(rad);
    mv->dir.y = 0.0f;
}

/* Faces the point at (at once if snap). */
void fn_1_7AC8(M727_MOVER *mv, HuVecF *at, u8 snap)
{
    float rad = atan2(at->x - mv->pos.x, at->z - mv->pos.z);

    fn_1_7B60(mv, 180.0 * (rad / 3.141592653589793), snap);
}

void fn_1_7B60(M727_MOVER *mv, float deg, u8 snap)
{
    float rad;

    mv->targetYaw = deg;
    rad = M727_DEG2RAD(mv->targetYaw);
    mv->targetDir.x = sin(rad);
    mv->targetDir.z = cos(rad);
    mv->targetDir.y = 0.0f;
    if (snap) {
        mv->yaw = deg;
    }
}

void fn_1_7C1C(M727_MOVER *mv, M727_MODEL *model)
{
    fn_1_1CAFC(model, &mv->pos);
    fn_1_1CC1C(model, mv->yaw);
}

/* ---- the score displays (7C68-81A4) ---- */

extern M727_SCOREBOX *lbl_1_bss_58[2];
extern u8 lbl_1_bss_88;
extern MGSCORE *lbl_1_bss_8C[2];
extern s16 lbl_1_bss_94[2];

/* Two score boxes in the top corners, each with a score and a star icon. */
void fn_1_7C68(void)
{
    M727_SCOREBOX *box;
    HUSPR_GROUPID grp;
    float y;
    s32 i;

    box = fn_1_E2F4(sizeof(M727_SCOREBOX));
    if (box) {
        box = fn_1_24194(box, 0x50, 0x20);
    }
    lbl_1_bss_58[0] = box;
    box = fn_1_E2F4(sizeof(M727_SCOREBOX));
    if (box) {
        box = fn_1_24194(box, 0x50, 0x20);
    }
    lbl_1_bss_58[1] = box;
    fn_1_24A38(lbl_1_bss_58[0], 0);
    fn_1_24A38(lbl_1_bss_58[1], 1);
    fn_1_24680(lbl_1_bss_58[0], -1000000.0f, -1000000.0f);
    fn_1_24680(lbl_1_bss_58[1], 1000000.0f, -1000000.0f);
    fn_1_24A78(lbl_1_bss_58[0], 0.0f);
    fn_1_24A78(lbl_1_bss_58[1], 0.0f);
    for (i = 0; i < 2; i++) {
        lbl_1_bss_8C[i] = MgScoreInit(0xBA001A);
        lbl_1_bss_8C[i]->dispLeadZeroF = TRUE;
        MgScoreDigitNumSet(lbl_1_bss_8C[i], 2);
        MgScoreDispOff(lbl_1_bss_8C[i]);
        MgScoreColorSet(lbl_1_bss_8C[i], 0xFF, 0xD8, 0x15);
        y = fn_1_244E4(lbl_1_bss_58[i]);
        MgScorePosSet(lbl_1_bss_8C[i], fn_1_245B8(lbl_1_bss_58[i]) - 32.0f, y);
        grp = HuSprGrpCreate(2);
        lbl_1_bss_94[i] = grp;
        HuSprGrpMemberSet(grp, 0, HuSprCreate(fn_1_D45C(0x69000F), 0x5A, 0));
        HuSprGrpMemberSet(grp, 1, HuSprCreate(fn_1_D45C(0xBA001A), 0x5A, 0xF));
        y = fn_1_244E4(lbl_1_bss_58[i]);
        HuSprPosSet(grp, 0, 12.0f + fn_1_244EC(lbl_1_bss_58[i]), y);
        y = fn_1_244E4(lbl_1_bss_58[i]);
        HuSprPosSet(grp, 1, 20.0f + (12.0f + fn_1_244EC(lbl_1_bss_58[i])), y);
        HuSprGrpTPLvlSet(grp, 0.0f);
    }
    lbl_1_bss_88 = 0;
}

/* Shows the boxes. */
void fn_1_8020(void)
{
    fn_1_24A78(lbl_1_bss_58[0], 1.0f);
    fn_1_24A78(lbl_1_bss_58[1], 1.0f);
    HuSprGrpTPLvlSet(lbl_1_bss_94[0], 1.0f);
    HuSprGrpTPLvlSet(lbl_1_bss_94[1], 1.0f);
    lbl_1_bss_88 = 1;
}

/* Keeps the scores current. */
void fn_1_80BC(void)
{
    if (lbl_1_bss_88) {
        MgScoreValueIntSet(lbl_1_bss_8C[0], M727_SideScore(lbl_1_bss_50[0]));
        MgScoreValueIntSet(lbl_1_bss_8C[1], M727_SideScore(lbl_1_bss_50[1]));
        MgScoreDispOn(lbl_1_bss_8C[0]);
        MgScoreDispOn(lbl_1_bss_8C[1]);
        MgScoreTPLvlSet(lbl_1_bss_8C[0], 1.0f);
        MgScoreTPLvlSet(lbl_1_bss_8C[1], 1.0f);
    }
}

/* Hides the score boxes. */
void fn_1_81A4(void)
{
    lbl_1_bss_88 = 0;
}

/* ---- the star (81B8-94CC): flies from a side's corner to a player ---- */


M727_STAR *fn_1_8290(M727_STAR *star);
M727_STAR *fn_1_86C4(M727_STAR *star, s16 del);
void fn_1_8794(M727_STAR *star);
void fn_1_8878(M727_STAR *star);
void fn_1_8978(M727_STAR *star);
void fn_1_89B4(M727_STAR *star);
M727_STATEPAIR *fn_1_8BFC(M727_TREE *tree, s32 *key);
void fn_1_8D64(M727_TREENODE **result, M727_TREE *tree, s32 *key);
void fn_1_8E70(M727_TREE *tree, M727_TREENODE *node);
M727_TREE *fn_1_92DC(M727_TREE *tree, u8 *comp, u8 *alloc);
float fn_1_94CC(float sec);

M727_PTMF lbl_1_data_350 = { 0, -1, fn_1_8878 };
M727_PTMF lbl_1_data_35C = { 0, -1, fn_1_8874 };
M727_PTMF lbl_1_data_368 = { 0, -1, fn_1_8974 };
M727_PTMF lbl_1_data_374 = { 0, -1, fn_1_89B4 };
M727_PTMF lbl_1_data_380 = { 0, -1, fn_1_8978 };
M727_PTMF lbl_1_data_38C = { 0, -1, fn_1_8A64 };
void *lbl_1_data_3A0[4] = { NULL, NULL, fn_1_86C4, fn_1_8794 };

#define M727_StarSet(s, n) M727_SMSET(&(s)->sm, n, fn_1_8BFC, fn_1_8D64)

/* A star from from to to, arriving in 0.8 seconds. */
void fn_1_81B8(HuVecF *from, HuVecF *to)
{
    M727_STAR *star = fn_1_E2F4(0x48);
    M727_STAR *p;
    float scale;

    if (star) {
        star = fn_1_8290(star);
    }
    p = star;
    p->pos = *from;
    PSVECSubtract(to, from, &p->vel);
    scale = 1.0f / fn_1_94CC(0.8f);
    PSVECScale(&p->vel, &p->vel, scale);
    p->vel.y = 1.66666663f;
}

M727_STAR *fn_1_8290(M727_STAR *star)
{
    u8 comp;
    u8 alloc;

    fn_1_183C4(&star->listener, 3);
    star->listener.vtbl = lbl_1_data_3A0;
    star->sm.owner = star;
    star->sm.cur = -1;
    fn_1_92DC(&star->sm.map, &comp, &alloc);
    star->model.id = -1;
    fn_1_1C574(&star->model, 0x69000E);
    fn_1_1CD70(&star->model, 2);
    fn_1_1CCF0(&star->model, 0.8f);
    M727_SMADD(&star->sm, 0, "move", lbl_1_data_350, lbl_1_data_35C, lbl_1_data_368, fn_1_8BFC);
    M727_SMADD(&star->sm, 1, "up", lbl_1_data_374, lbl_1_data_380, lbl_1_data_38C, fn_1_8BFC);
    M727_StarSet(star, 0);
    return star;
}

M727_STAR *fn_1_86C4(M727_STAR *star, s16 del)
{
    if (star) {
        star->listener.vtbl = lbl_1_data_3A0;
        if (&star->model) {
            fn_1_1C994(&star->model, -1);
        }
        if (&star->sm && &star->sm.map && &star->sm.map && M727_TreeRoot(&star->sm.map)) {
            fn_1_8E70(&star->sm.map, M727_TreeRoot(&star->sm.map));
        }
        fn_1_184A0(&star->listener, 0);
        if (del > 0) {
            fn_1_E3F4(star);
        }
    }
    return star;
}

/* Update: state, fall, spin twice a second. */
void fn_1_8794(M727_STAR *star)
{
    M727_SMUPDATE(&star->sm, fn_1_8BFC);
    PSVECAdd(&star->vel, &star->pos, &star->pos);
    star->vel.y -= 0.27222222222222225;
    fn_1_1CAFC(&star->model, &star->pos);
    fn_1_1CC1C(&star->model, 2.0f * (360.0f * lbl_1_bss_48));
}


void fn_1_8874(void *a, void *b) { }

/* move: update. Below 30 it lands on the player. */
void fn_1_8878(M727_STAR *star)
{
    if (star->pos.y < 30.0) {
        fn_1_B524(1, 2, &star->pos);
        M727_StarSet(star, 1);
    }
}


void fn_1_8974(void *a, void *b) { }

/* up: enter. Straight up. */
void fn_1_8978(M727_STAR *star)
{
    star->count = 0;
    star->vel.x = 0.0f;
    star->vel.z = 0.0f;
    star->vel.y = 16.666666f;
}

/* up: update. After a quarter second, a glow and it deletes itself. */
void fn_1_89B4(M727_STAR *star)
{
    float t = fn_1_E0(0.25);
    void *obj;

    if (++star->count > t) {
        CharEffectCoinGlowCreate(1, &star->pos);
        if ((obj = star)) {
            obj = M727_VDEL(obj, 1);
        }
    }
}

void fn_1_8A64(void *a, void *b) { }

/* from m781DLL/game:fn_1_5E64 */
M727_SM *fn_1_8A68(M727_SM *sm, s16 del)
{
    if (sm) {
        if (&sm->map) {
            if (&sm->map && M727_TreeRoot(&sm->map)) {
                fn_1_8E70(&sm->map, M727_TreeRoot(&sm->map));
            }
        }
        if (del > 0) {
            fn_1_E3F4(sm);
        }
    }
    return sm;
}

/* from m781DLL/game:fn_1_5EF8 */
M727_TREE *fn_1_8AFC(M727_TREE *tree, s16 del)
{
    if (tree) {
        if (tree && M727_TreeRoot(tree)) {
            fn_1_8E70(tree, M727_TreeRoot(tree));
        }
        if (del > 0) {
            fn_1_E3F4(tree);
        }
    }
    return tree;
}

/* from m781DLL/game:fn_1_5FA8 */
M727_TREE *fn_1_8B80(M727_TREE *tree, s16 del)
{
    if (tree) {
        if (M727_TreeRoot(tree)) {
            fn_1_8E70(tree, M727_TreeRoot(tree));
        }
        if (del > 0) {
            fn_1_E3F4(tree);
        }
    }
    return tree;
}

/* from m781DLL/game:fn_1_6024 */
M727_STATEPAIR *fn_1_8BFC(M727_TREE *tree, s32 *key)
{
    M727_TREENODE *found = NULL;
    M727_TREENODE *parent = M727_TREE_END(tree);
    M727_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M727_STATEPAIR pair;

    while (node) {
        parent = node;
        if (M727_StateLess(&tree->comp, key, (s32 *)&node->key)) {
            node = node->left;
            left = TRUE;
        }
        else {
            found = parent;
            node = node->right;
            left = FALSE;
            leftmost = FALSE;
        }
    }
    if (found == NULL || M727_StateLess(&tree->comp, (s32 *)&found->key, key)) {
        pair.key = *key;
        return (M727_STATEPAIR *)&fn_1_931C(tree, parent, left, leftmost, &pair)->key;
    }
    return (M727_STATEPAIR *)&found->key;
}

/* from m781DLL/game:fn_1_618C */
void fn_1_8D64(M727_TREENODE **result, M727_TREE *tree, s32 *key)
{
    M727_TREENODE *node = tree->root;
    M727_TREENODE *lower = M727_TREE_END(tree);

    while (node) {
        if (!M727_StateLess(&tree->comp, (s32 *)&node->key, key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M727_TREE_END(tree) || M727_StateLess(&tree->comp, key, (s32 *)&lower->key)) {
        *result = M727_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

/* from m781DLL/game:fn_1_6298 */
void fn_1_8E70(M727_TREE *tree, M727_TREENODE *node)
{
    if (node->left) {
        fn_1_8E70(tree, node->left);
    }
    if (node->right) {
        fn_1_8E70(tree, node->right);
    }
    fn_1_9510(fn_1_92D8(tree), &node->key);
    fn_1_94E8(fn_1_92D0(tree), node, 1);
}

/* from m781DLL/game:fn_1_66F8 */
void *fn_1_92D0(M727_TREE *tree)
{
    return &tree->root;
}

/* allocator getter (empty in the target) */
void *fn_1_92D8(M727_TREE *tree)
{
    return NULL;
}

/* from m781DLL/game:fn_1_6704 */
M727_TREE *fn_1_92DC(M727_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M727_TREE_END(tree);
    return tree;
}

/* from m781DLL/game:fn_1_6744 */
M727_TREENODE *fn_1_931C(M727_TREE *tree, M727_TREENODE *parent, u8 left, u8 leftmost, M727_STATEPAIR *value)
{
    M727_TREENODE *node;
    M727_STATEPAIR *dst;

    if (tree->size > (u32)-1 - 1) {
        fprintf(M727_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_E2F4(0x38);
    if (node == NULL) {
        fprintf(M727_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    dst = (M727_STATEPAIR *)&node->key;
    if (dst) {
        *dst = *value;
    }
    node->right = NULL;
    node->left = NULL;
    node->parentColor = (u32)parent | (node->parentColor & 1);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    tree->size++;
    fn_1_3260(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* from m781DLL/game:fn_1_C17C */
float fn_1_94CC(float sec)
{
    return 60.0f * sec;
}

void fn_1_94E0(void *a, void *b) { }

void fn_1_94E4(void *a, void *b) { }

/* from m781DLL/game:fn_1_5F7C */
void fn_1_94E8(void *alloc, void *p, s32 num)
{
    fn_1_E3F4(p);
}

void fn_1_9510(void *a, void *b) { }

/* ---- the player order by group (9514-A420, as in m777) ---- */


void fn_1_9918(s32 *first, s32 *last);
void fn_1_9B7C(s32 *a, s32 *b, s32 *c);
void fn_1_A380(s32 *first, s32 *last);

#define M727_LESS(x, pred) ((x) < *(pred)->pivot)
#define M727_NOTGREATER(x, pred) (!(*(pred)->pivot < (x)))

s32 lbl_1_bss_98;
s8 lbl_1_bss_9C;

static inline void M727_GroupOrder(s32 *order, s32 num)
{
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < num; i++) {
        order[i] = i | (GwPlayerConf[i].grpNo << 16);
    }
    fn_1_9918(order, order + num);
    for (j = 0; j < num; j++) {
        order[j] &= 7;
    }
    for (k = 0; k < num; k++) { }
}

/* from m781DLL/game:fn_1_C1C4 */
void fn_1_9514(s32 *order, s32 num)
{
    M727_GroupOrder(order, num);
}

/* from m781DLL/game:fn_1_C278 */
void fn_1_95C8(s32 *out)
{
    s32 order[4];
    s32 i;

    M727_GroupOrder(order, 4);
    for (i = 0; i < 2; i++) {
        out[i] = order[i];
    }
}

/* from m781DLL/game:fn_1_C278 */
void fn_1_96A4(s32 *out)
{
    s32 order[4];
    s32 i;

    M727_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

/* from m781DLL/game:fn_1_C278 */
void fn_1_9780(s32 *out)
{
    s32 order[4];
    s32 i;

    M727_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

/* from m781DLL/game:fn_1_C50C */
void fn_1_985C(s32 *order)
{
    M727_GroupOrder(order, 8);
}

/* from m781DLL/game:fn_1_C5C8 */
void fn_1_9918(s32 *first, s32 *last)
{
    s32 num;
    s32 *a;
    s32 *b;
    s32 *c;
    s32 *mid;
    s32 tmp;
    M727_PIVOT pred;

    for (;;) {
        num = last - first;
        if (num <= 1) {
            return;
        }
        if (num <= 20) {
            fn_1_A380(first, last);
            return;
        }
        if (!lbl_1_bss_9C) {
            lbl_1_bss_98 = -4;
            lbl_1_bss_9C = 1;
        }
        a = first + (num / 4 + lbl_1_bss_98 % 5);
        if (++lbl_1_bss_98 >= 5) {
            lbl_1_bss_98 = -4;
        }
        b = first + (num * 3 / 4 + lbl_1_bss_98 % 5);
        if (++lbl_1_bss_98 >= 5) {
            lbl_1_bss_98 = -4;
        }
        c = last - 1;
        fn_1_9B7C(a, b, c);
        pred.pivot = c;
        mid = fn_1_9C6C(first, c, &pred);
        if (mid == first) {
            tmp = *mid;
            *mid = *c;
            *c = tmp;
            mid++;
            pred.pivot = first;
            first = fn_1_9F98(mid, last, &pred);
            continue;
        }
        if (mid - first < last - mid) {
            fn_1_9918(first, mid);
            first = mid;
        }
        else {
            fn_1_9918(mid, last);
            last = mid;
        }
    }
}

/* from m781DLL/game:fn_1_C82C */
void fn_1_9B7C(s32 *a, s32 *b, s32 *c)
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

/* from m781DLL/game:fn_1_C91C */
s32 *fn_1_9C6C(s32 *first, s32 *last, M727_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M727_LESS(*first, pred);
    last--;
    outLast = !M727_LESS(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M727_LESS(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M727_LESS(*first, pred)) {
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
        while (M727_LESS(*i, pred)) {
            i++;
        }
        while (!M727_LESS(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

/* from m781DLL/game:fn_1_CC48 */
s32 *fn_1_9F98(s32 *first, s32 *last, M727_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M727_NOTGREATER(*first, pred);
    last--;
    outLast = !M727_NOTGREATER(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M727_NOTGREATER(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M727_NOTGREATER(*first, pred)) {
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
        while (M727_NOTGREATER(*i, pred)) {
            i++;
        }
        while (!M727_NOTGREATER(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

/* from m781DLL/game:fn_1_D030 */
void fn_1_A380(s32 *first, s32 *last)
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

/* ---- data ---- */

void *lbl_1_data_10[16] = { NULL, NULL, fn_1_7A4, fn_1_960, fn_1_A54, fn_1_FC0, NULL, NULL, fn_1_12D4, fn_1_12CC, NULL, NULL, fn_1_12E4, fn_1_12DC, fn_1_A50, fn_1_AE4 };
M727_CAMQUAT lbl_1_data_50 = { { 0.0f, 446.41113f, 1189.2681f }, { -0.07227522f, 0.0f, -0.0f, 0.99738473f } };
M727_PTMF lbl_1_data_6C = { 0, -1, fn_1_14CC };
void *lbl_1_data_78[4] = { NULL, NULL, fn_1_13F0, fn_1_1470 };
char *lbl_1_data_184[5] = { "a", "b", "c", "d", "e" };
/* Odds (1 in n) that a computer player picks the wrong board, by level. */
s32 lbl_1_data_198[4] = { 3, 5, 10, 15 };
/* A computer player's answer delay in seconds, by level. */
float lbl_1_data_1A8[4] = { 1.8f, 1.3f, 1.0f, 0.5f };
void *lbl_1_data_1E8[10] = { NULL, NULL, fn_1_3C7C, fn_1_41EC, NULL, NULL, fn_1_56DC, fn_1_56D4, fn_1_4D34, NULL };

/* The library's heap size (read by lib.c). */
const s32 lbl_1_rodata_10 = 0x40000;
/* Where the stars start, per side. */
const HuVecF lbl_1_rodata_148[2] = { { -317.33758f, 90.0f, -55.749496f }, { 317.33758f, 90.0f, -55.749496f } };
/* The end frame of side 0's mark for each target. */
const float lbl_1_rodata_160[5] = { 15.0f, 22.0f, 32.0f, 40.0f, 77.0f };

/* ---- bss ---- */

s32 lbl_1_bss_0;
s32 lbl_1_bss_4;
s32 lbl_1_bss_8;
s32 lbl_1_bss_18;
s32 lbl_1_bss_1C;
s32 lbl_1_bss_20;
M727_SHADOW *lbl_1_bss_24;
s32 lbl_1_bss_28[4];
M727_PLOBJ *lbl_1_bss_38[4];
float lbl_1_bss_48;
u8 lbl_1_bss_4C;
M727_SIDE *lbl_1_bss_50[2];
M727_SCOREBOX *lbl_1_bss_58[2];
M727_BOMB *lbl_1_bss_60[4];
s32 lbl_1_bss_70;
M727_CAMHOLD *lbl_1_bss_74;
s32 lbl_1_bss_80;
s8 lbl_1_bss_84;
u8 lbl_1_bss_88;
MGSCORE *lbl_1_bss_8C[2];
s16 lbl_1_bss_94[2];

/* The game's static initialisers (the timings), in target order. */
__declspec(section ".ctors") static void (*const lbl_1_ctors[])(void) = {
    fn_1_60, fn_1_1298,
};
