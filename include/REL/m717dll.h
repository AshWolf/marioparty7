#ifndef M717DLL_H
#define M717DLL_H

/*
 * m717 was written in C++ (the Sequence Manager framework of m712, m713 and m724). This port
 * keeps it in C so that each function keeps its fn_1_XXXX name: every method takes its
 * object as an explicit first argument, vtables and member-function pointers are plain
 * data, `new T(...)` is fn_1_3E24(sizeof) followed by the constructor, and `delete p` is
 * the deleting destructor called as dtor(p, 1).
 */

#include "REL/nomath.h"
#include "string.h"
#include "math.h"
#include "dolphin.h"
#include "humath.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/window.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/sprite.h"
#include "game/mg/actman.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"

/* A virtual table: two words of RTTI data, then the virtual functions. */
typedef struct M717_VTBL_s {
    void *rtti; // 0x0
    void *rtti2; // 0x4
    void *func[1]; // 0x8
} M717_VTBL;

/* A pointer to member function as MWCC lays it out. vtblOfs -1 means not virtual. */
typedef struct M717_PTMF_s {
    s32 thisOfs; // 0x0
    s32 vtblOfs; // 0x4
    void *func; // 0x8
} M717_PTMF;

/* A collision body registered with the collision manager (sub4.c). */
typedef struct M717_COLOBJ_s {
    u8 active; // 0x0
    u8 pad1[3];
    u32 group; // 0x4
    u16 type; // 0x8, 0 sphere, 1 box (pos..end on xz), 2 cylinder (sphere on xz), 3 circle on xy
    u8 padA[2];
    u32 mask; // 0xC, groups this body checks against
    u32 hit; // 0x10, groups hit this frame
    u32 checked; // 0x14
    HuVecF pos; // 0x18
    HuVecF end; // 0x24, end.x is the radius of a sphere or cylinder
    u8 pad30[0x2C];
} M717_COLOBJ; // size 0x5C

/* The collision manager (size 0x7C). */
typedef struct M717_COLMAN_s {
    M717_COLOBJ *obj[30]; // 0x0
    u8 pad78[4];
} M717_COLMAN;

/* A body that walls push back. */
typedef struct M717_WALLOBJ_s {
    u8 active; // 0x0
    u8 pad1;
    s16 seg; // 0x2, wall segment touched this frame (-1 none)
    s16 prevSeg; // 0x4
    u8 pad6[2];
    HuVecF *pos; // 0x8
    HuVecF push; // 0xC
    float radius; // 0x18
} M717_WALLOBJ;

typedef struct M717_WALLSEG_s {
    HuVecF *pt; // 0x0, the segment's two points
    HuVecF dir; // 0x4
    float lenSq; // 0x10
} M717_WALLSEG; // size 0x14

/* A closed wall outline (size 0x1D0). */
typedef struct M717_WALL_s {
    HuVecF *pt; // 0x0
    s32 num; // 0x4
    M717_WALLSEG seg[20]; // 0x8
    HuVecF center; // 0x198
    M717_WALLOBJ *obj[10]; // 0x1A4
    u8 pad1CC[4];
} M717_WALL; // size 0x1D0

/* Base class of every scene object: owns one OMOBJ and frees its models. */
typedef struct M717_BASE_s {
    OMOBJ *obj; // 0x0
    M717_VTBL *vtbl; // 0x4
    s16 prio; // 0x8
    u16 mdlNum; // 0xA
    u16 mtnNum; // 0xC
    u8 padE[2];
} M717_BASE; // size 0x10

/* A stage model: data number, layer (-1 keeps the default), shadow flags, attributes,
   position, rotation and the objects that take the shadow map (size 0x2C). */
typedef struct M717_STAGEMDL_s {
    u32 dataNum; // 0x0
    s32 layer; // 0x4
    u8 shadowMapF; // 0x8
    u8 shadowF; // 0x9
    u8 padA[2];
    u32 attr; // 0xC
    HuVecF pos; // 0x10
    HuVecF rot; // 0x1C
    char **shadowObj; // 0x28
} M717_STAGEMDL;

/* A motion to load onto a stage model (size 0x8). */
typedef struct M717_STAGEMOT_s {
    u32 dataNum; // 0x0
    s16 mdlNo; // 0x4
    u8 setF; // 0x6, set it playing at once
    u8 pad7;
} M717_STAGEMOT;

/* A decoration model placed at a stage object, and a copy of model 34 under it (size 0x14). */
typedef struct M717_DECOR_s {
    s16 mdlNo; // 0x0, model to link, 35 loads the flag model, -1 none
    u8 pad2[2];
    float rotY; // 0x4
    HuVecF ofs; // 0x8, where the copy sits from the decoration
} M717_DECOR;

/* Camera eye and target at the start and end of a move (size 0x30). */
typedef struct M717_CAMKEY_s {
    HuVecF eyeA; // 0x0
    HuVecF targetA; // 0xC
    HuVecF eyeB; // 0x18
    HuVecF targetB; // 0x24
} M717_CAMKEY;

/* A model whose draw hook calls a virtual function of its owner (size 0xC). */
typedef struct M717_HOOKMDL_s {
    M717_VTBL *vtbl; // 0x0
    HU3D_MODEL *model; // 0x4
    s16 mdlId; // 0x8
    u8 padA[2];
} M717_HOOKMDL;

/* The game object (size 0x6C). */
typedef struct M717_GAME_s {
    M717_BASE base; // 0x0
    ANIMDATA *anim[1]; // 0x10
    s16 bgmNo; // 0x14
    u16 doneMask; // 0x16
    u8 introDoneF; // 0x18
    u8 mesDoneF; // 0x19
    u8 winF[4]; // 0x1A
    s16 turnNo; // 0x1E, whose turn it is
    s16 winId; // 0x20
    s16 decorMdl[13]; // 0x22
    s16 decorMdl2[13]; // 0x3C
    u8 pad56[2];
    s32 mode; // 0x58
    s32 mode2; // 0x5C
    s32 time; // 0x60
    s32 unk64; // 0x64
    u8 startF; // 0x68
    u8 pad69[3];
} M717_GAME; // size 0x6C

/* One per player (size 0xC8), sub2.c. */
typedef struct M717_PLAYER_s {
    M717_BASE base; // 0x0
    u8 pad10[0x10];
    s32 playerNo; // 0x20
    u8 pad24[8];
    s32 charNo; // 0x2C
    u8 pad30[0x88];
    u8 comF; // 0xB8
    u8 padB9;
    s16 comDif; // 0xBA
    u8 padBC[0xC];
} M717_PLAYER; // size 0xC8

/* The scores (size 0x94), sub3.c. */
typedef struct M717_SCORE_s {
    M717_BASE base; // 0x0
    u8 pad10[0x20];
    struct {
        s32 score; // 0x0
        u8 pad4[0x18];
    } player[4]; // 0x30
    u8 padA0[0x4];
} M717_SCORE;

typedef struct M717_BOARD_s {
    M717_BASE base; // 0x0
    u8 pad10[0x18];
    u8 doneF; // 0x28
    u8 pad29[0x3E3];
} M717_BOARD; // size 0x40C, sub3.c

typedef struct M717_PIECES_s {
    M717_BASE base; // 0x0
    u8 pad10[0x1E];
    u16 state; // 0x2E
    u8 pad30[0x254];
} M717_PIECES; // size 0x284, sub3.c

typedef struct M717_MES_s M717_MES; // size 0x2C, sub3.c
typedef struct M717_OBJ2C_s M717_OBJ2C; // size 0x24, sub5.c
typedef struct M717_OBJ34_s M717_OBJ34; // size 0x60, sub5.c

typedef struct M717_WORK_s {
    OMOBJMAN *objman; // 0x0
    MGTIMER *timer; // 0x4
    M717_GAME *game; // 0x8
    M717_COLMAN *colman; // 0xC
    M717_PLAYER *player[4]; // 0x10
    M717_BOARD *board; // 0x20
    M717_PIECES *pieces; // 0x24
    M717_SCORE *score; // 0x28
    M717_OBJ2C *obj2C; // 0x2C
    M717_MES *mes; // 0x30
    M717_OBJ34 *obj34; // 0x34
} M717_WORK; // size 0x38

extern M717_WORK lbl_1_bss_0;

/* Functions of files not yet written (move to addprotos output as each file is done). */
void fn_1_3F10(void);
void fn_1_4408(void);
void fn_1_63CC(HuVecF eye, HuVecF target, s32 cameraNo);
M717_PLAYER *fn_1_6DD8(M717_PLAYER *this, s32 playerNo, s32 no);
M717_PLAYER *fn_1_6E88(M717_PLAYER *this, s16 del);
void fn_1_7AD4(M717_PLAYER *this);
void fn_1_7B18(M717_PLAYER *this, s16 turnNo);
M717_SCORE *fn_1_9D3C(M717_SCORE *this);
M717_SCORE *fn_1_9DA0(M717_SCORE *this, s16 del);
M717_BOARD *fn_1_A5B0(M717_BOARD *this, s16 *mdl);
M717_BOARD *fn_1_A778(M717_BOARD *this, s16 del);
M717_PIECES *fn_1_BFAC(M717_PIECES *this, s16 *mdl);
M717_PIECES *fn_1_C174(M717_PIECES *this, s16 del);
void fn_1_C4F8(M717_PIECES *this);
M717_MES *fn_1_CC3C(M717_MES *this);
M717_MES *fn_1_CCA0(M717_MES *this, s16 del);
void fn_1_CDF0(M717_MES *this, s16 playerNo, s32 flag);
void fn_1_CF64(M717_MES *this);
M717_OBJ34 *fn_1_E878(M717_OBJ34 *this, s16 mdl, s16 *motId);
M717_OBJ34 *fn_1_E934(M717_OBJ34 *this, s16 del);
M717_OBJ2C *fn_1_10B18(M717_OBJ2C *this);
M717_OBJ2C *fn_1_10B7C(M717_OBJ2C *this, s16 del);

/* Prototypes (tools/addprotos.py appends here). */

float fn_1_21FC(float start, float end, s32 time, s32 maxTime);
float fn_1_2260(float start, float end, s32 time, s32 maxTime);
float fn_1_22DC(float start, float end, s32 time, s32 maxTime);
float fn_1_2360(float start, float mid, float end, float t);
float fn_1_23C4(float pos, float *speed);
HuVecF fn_1_2418(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_2634(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_2898(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_2B14(HuVecF start, HuVecF mid, HuVecF end, float t);
void fn_1_2D88(HuVecF *in, HuVecF *out);
void fn_1_2F38(float *angle);
void fn_1_2FD8(HuVecF *angle);
float fn_1_31B0(float x, float z);
void fn_1_32E4(float *x, float *z, float max);
void fn_1_348C(s32 *x, s32 *z, float max);
void fn_1_36DC(float *x, float *z, float max, float speed);
void fn_1_38B8(HuVecF *pos, s32 cameraBit);
void fn_1_3B50(s32 seNo, HuVecF pos, s32 vol, float panMin, float panMax, s32 cameraBit);
void *fn_1_3E24(u32 size);
void *fn_1_3E54(u32 size);
void fn_1_3E84(void *p);
void fn_1_3EAC(void *p);
void fn_1_3ED4(void);
u8 fn_1_D1CC(M717_COLOBJ *a, M717_COLOBJ *b);
u8 fn_1_D2A8(M717_COLOBJ *a, M717_COLOBJ *b);
u8 fn_1_D384(M717_COLOBJ *a, M717_COLOBJ *b);
u8 fn_1_D440(M717_COLOBJ *a, M717_COLOBJ *b);
u8 fn_1_D4E8(HuVecF *pos, M717_COLOBJ *c);
u8 fn_1_D564(M717_COLOBJ *a, M717_COLOBJ *b);
M717_COLMAN *fn_1_D984(M717_COLMAN *this);
s16 fn_1_D9C0(M717_COLMAN *this, M717_COLOBJ *obj);
void fn_1_DA14(M717_COLMAN *this, s16 no);
void fn_1_DA44(M717_COLMAN *this);
M717_WALL *fn_1_E0A0(M717_WALL *this);
M717_WALL *fn_1_E0DC(M717_WALL *this, s16 del);
void fn_1_E128(M717_WALL *this, HuVecF *pt, s32 num);
s16 fn_1_E2B8(M717_WALL *this, M717_WALLOBJ *obj);
void fn_1_E318(M717_WALL *this, s16 no);
void fn_1_E34C(M717_WALL *this);
void fn_1_E420(M717_WALL *this, s32 objNo, s32 segNo);
asm s32 fn_1_11828(register void *ptmf);
asm s32 fn_1_11858(register void *a, register void *b);
asm void fn_1_11894(void);
asm void fn_1_118C8(void);
asm void fn_1_118FC(void);
asm void fn_1_11924(void);
asm void *fn_1_1194C(register s32 offset, register void *src, register void *dst);
void fn_1_168(void);
void fn_1_1AC(s16 mode, s16 time);
void fn_1_1CC(s16 mode, s16 time);
void fn_1_1D0(s16 mode, s16 time);
void fn_1_1D4(s16 mode, s16 time);
void fn_1_1D8(s16 mode, s16 time);
void fn_1_1DC(s16 mode, s16 time);
void fn_1_1E0(s16 mode, s16 time);
void fn_1_1E4(s16 mode, s16 time);
void fn_1_1E8(s16 mode, s16 time);
M717_BASE *fn_1_31C(M717_BASE *this, s16 prio, u16 mdlNum, u16 mtnNum);
M717_BASE *fn_1_3D4(M717_BASE *this, s16 del);
void fn_1_480(OMOBJ *obj);
M717_HOOKMDL *fn_1_4C8(M717_HOOKMDL *this, s16 layer);
M717_HOOKMDL *fn_1_554(M717_HOOKMDL *this, s16 del);
void fn_1_5B4(HU3D_MODEL *model, Mtx *mtx);
M717_GAME *fn_1_604(M717_GAME *this);
M717_GAME *fn_1_6E8(M717_GAME *this, s16 del);
void fn_1_850(M717_GAME *this);
void fn_1_10F4(M717_GAME *this);
void fn_1_1774(M717_GAME *this);
void fn_1_1A44(M717_GAME *this);
void fn_1_1AB8(M717_GAME *this);
void fn_1_1BAC(M717_GAME *this);
void fn_1_1C30(M717_GAME *this);
#endif
