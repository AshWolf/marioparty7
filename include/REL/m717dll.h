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
#include "game/mic.h"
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

/* One step of a player's walk script (size 0x14). */
typedef struct M717_ACTION_s {
    s32 type; // 0x0, 0 walk to a spot, 1 walk slowly, 2 turn, 3 wait, 4 pose, 5 ride the lift, 6 get off it, 7 report done, 8 wait for the intro
    s32 spot; // 0x4, index into lbl_1_data_304
    float angle; // 0x8
    s32 time; // 0xC
    s32 motNo; // 0x10, -1 keeps the motion
} M717_ACTION;

/* A walk script and its length (size 0x8). */
typedef struct M717_SCRIPT_s {
    const M717_ACTION *list; // 0x0
    s32 num; // 0x4
} M717_SCRIPT;

/* One per player (size 0xC8), sub2.c. */
typedef struct M717_PLAYER_s {
    M717_BASE base; // 0x0
    M717_PTMF state; // 0x10
    MGPLAYER *mgPlayer; // 0x1C
    s32 playerNo; // 0x20
    s32 no; // 0x24
    s32 padNo; // 0x28
    s32 charNo; // 0x2C
    float stkX; // 0x30
    float stkY; // 0x34
    u16 btnDown; // 0x38
    u16 btn; // 0x3A
    s16 mdlId; // 0x3C
    s16 liftMdl; // 0x3E, the model the player stands on
    s16 lightId; // 0x40
    u8 pad42[2];
    HuVecF pos; // 0x44
    HuVecF prevPos; // 0x50
    float rotY; // 0x5C
    u8 pad60[0xC];
    s16 mode; // 0x6C
    u8 pad6E[2];
    s32 time; // 0x70
    s32 waitNo; // 0x74, how many turns the player waits off stage
    s16 pullMode; // 0x78, pulling the lever
    u8 pad7A[2];
    s32 motId[8]; // 0x7C
    u32 curMot; // 0x9C
    s32 step; // 0xA0
    s32 stepTime; // 0xA4
    u8 padA8[4];
    M717_PTMF stepFunc; // 0xAC
    u8 comF; // 0xB8
    u8 padB9;
    s16 comDif; // 0xBA
    s16 comMode; // 0xBC
    u8 padBE[2];
    s32 comPiece; // 0xC0
    float comOfs; // 0xC4
} M717_PLAYER; // size 0xC8

/* One camera of the camera module (size 0x88), sub2.c. */
typedef struct M717_CAMERA_s {
    s16 mdl[16]; // 0x0, camera motion models
    s16 cur; // 0x20, the motion playing, -1 none
    u8 playF; // 0x22
    u8 pad23;
    s16 mode; // 0x24, 0 free, 1 quake, 2 sway, 3 follow
    u8 pad26[2];
    s32 quakeTime; // 0x28
    float quakePower; // 0x2C
    float quakeSpeed; // 0x30
    float quakeScale; // 0x34
    float swayAngle; // 0x38
    u8 swayStopF; // 0x3C
    u8 pad3D[3];
    HuVecF pos; // 0x40
    HuVecF target; // 0x4C
    HuVecF posOfs; // 0x58
    HuVecF targetOfs; // 0x64
    HuVecF basePos; // 0x70
    HuVecF baseTarget; // 0x7C
} M717_CAMERA;

typedef struct M717_CAMWORK_s {
    s16 mot[16]; // 0x0
    s16 motNum; // 0x20
    u8 pad22[2];
    M717_CAMERA cam[1]; // 0x24
} M717_CAMWORK; // size 0xAC

/* One player's score box and number (sub3.c). */
typedef struct M717_SCOREPLAYER_s {
    s16 boxId; // 0x0
    u8 pad2[2];
    MGSCORE *num; // 0x4
    u8 pad8[0xC];
    s32 score; // 0x14
    s32 lastTime; // 0x18, slide time last shown
} M717_SCOREPLAYER; // size 0x1C

typedef struct M717_SCOREWORK_s {
    M717_SCOREPLAYER player[4]; // 0x0
    u8 hideF; // 0x70
    s32 time; // 0x74, slide time, 0 hidden .. 92 shown
} M717_SCOREWORK; // size 0x78

/* The scores (size 0x94), sub3.c. */
typedef struct M717_SCORE_s {
    M717_BASE base; // 0x0
    M717_PTMF state; // 0x10
    M717_SCOREWORK w; // 0x1C
} M717_SCORE;

/* A dart (sub3.c). */
typedef struct M717_DART_s {
    s16 mdl; // 0x0
    s16 hitMdl; // 0x2, the hit effect
    s16 no; // 0x4
    s16 mode; // 0x6, 0 ready, 1 flying, 2 stuck in the wall, 3 stuck in a target
    M717_PTMF state; // 0x8
    HuVecF pos; // 0x14, world position while flying, then offset from what it hit
    HuVecF rot; // 0x20
    Mtx mtx; // 0x2C
    float speed; // 0x5C
    s32 pieceNo; // 0x60, target hit, -1 none
    s32 time; // 0x64
    M717_COLOBJ col; // 0x68
} M717_DART; // size 0xC4

typedef struct M717_BOARDWORK_s {
    s16 playerNo; // 0x0
    s16 mdl[2]; // 0x2
    u8 pad6[2];
    s32 pullNum; // 0x8, darts thrown
    u8 doneF; // 0xC
    HuVecF startPos; // 0x10
    M717_DART dart[5]; // 0x1C
} M717_BOARDWORK; // size 0x3F0

/* The darts of the player whose turn it is (size 0x40C), sub3.c. */
typedef struct M717_BOARD_s {
    M717_BASE base; // 0x0
    M717_PTMF state; // 0x10
    M717_BOARDWORK w; // 0x1C
} M717_BOARD;

/* A target on the wall (sub3.c). */
typedef struct M717_PIECE_s {
    s16 mdl; // 0x0
    s16 mdl2; // 0x2, the arm it hangs from
    s16 mode; // 0x4
    u8 pad6[2];
    HuVecF pos; // 0x8
    HuVecF basePos; // 0x14, last frame's position
    HuVecF rot; // 0x20
    M717_COLOBJ col; // 0x2C
} M717_PIECE; // size 0x88

typedef struct M717_PIECESWORK_s {
    s16 mdl[9]; // 0x0
    u16 state; // 0x12
    s32 time; // 0x14
    u8 pad18[0xC];
    s32 seNo; // 0x24
    M717_PIECE piece[4]; // 0x28
    s16 wallMdl; // 0x248
    HuVecF wallPos; // 0x24C
    HuVecF wallRot; // 0x258
    u8 wallHitF; // 0x264
} M717_PIECESWORK; // size 0x268

/* The wall and its four targets (size 0x284), sub3.c. */
typedef struct M717_PIECES_s {
    M717_BASE base; // 0x0
    M717_PTMF state; // 0x10
    M717_PIECESWORK w; // 0x1C
} M717_PIECES;

typedef struct M717_MESWORK_s {
    u8 pad0[4];
    HUMC_CONTEXTID ctx[2]; // 0x4
    s16 playerNo; // 0x8
    s16 padNo; // 0xA
    u8 activeF; // 0xC
    u8 padD[3];
} M717_MESWORK; // size 0x10

/* The microphone prompt (size 0x2C), sub3.c. */
typedef struct M717_MES_s {
    M717_BASE base; // 0x0
    M717_PTMF state; // 0x10
    M717_MESWORK w; // 0x1C
} M717_MES;

/* One particle set of the dart trail (sub5.c). */
typedef struct M717_TRAIL_s {
    HU3D_PARTICLE *particle; // 0x0
    s16 mdl; // 0x4
    s16 next; // 0x6, next particle to use
} M717_TRAIL;

typedef struct M717_TRAILWORK_s {
    ANIMDATA *anim; // 0x0
    M717_TRAIL set[2]; // 0x4
} M717_TRAILWORK; // size 0x14

/* The sparkles behind a flying dart (size 0x24), sub5.c. */
typedef struct M717_OBJ2C_s {
    M717_BASE base; // 0x0
    M717_TRAILWORK w; // 0x10
} M717_OBJ2C;

/* The host's script step: the same walk script as a player's (sub5.c). */
typedef struct M717_HOSTSCRIPT_s {
    s32 step; // 0x0
    s32 stepTime; // 0x4
    s32 itemNo; // 0x8, what the host holds up, -1 nothing
    M717_PTMF stepFunc; // 0xC
} M717_HOSTSCRIPT; // size 0x18

typedef struct M717_HOSTWORK_s {
    s16 mdl; // 0x0
    s16 itemMdl; // 0x2, -1 nothing held
    s16 motId[7]; // 0x4
    s16 curMot; // 0x12
    HuVecF pos; // 0x14
    float rotY; // 0x20
    s16 mode; // 0x24
    u8 pad26[2];
    M717_HOSTSCRIPT script; // 0x28
    s16 debugMot; // 0x40
    u8 pad42[2];
} M717_HOSTWORK; // size 0x44

/* The host who shows how many darts are left (size 0x60), sub5.c. */
typedef struct M717_OBJ34_s {
    M717_BASE base; // 0x0
    M717_PTMF state; // 0x10
    M717_HOSTWORK w; // 0x1C
} M717_OBJ34;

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
void fn_1_3F10(void);
void fn_1_4270(s32 camNo);
void fn_1_4408(void);
void fn_1_44B0(s32 camNo);
void fn_1_4530(s32 dataNum);
void fn_1_4640(s16 no, s32 camNo);
void fn_1_46E8(s16 no, s32 camNo);
void fn_1_4790(s32 camNo);
u8 fn_1_47FC(s32 camNo);
void fn_1_48A0(s32 time, float power, s32 camNo);
HuVecF fn_1_5E38(HuVecF pos, HuVecF target);
void fn_1_49B0(s32 camNo);
void fn_1_4C50(s32 camNo);
void fn_1_4CFC(s32 camNo);
void fn_1_4EE0(s32 camNo);
void fn_1_4FD4(HuVecF *posOfs, HuVecF *targetOfs, s32 camNo);
void fn_1_503C(s32 camNo);
void fn_1_5220(s32 camNo);
void fn_1_5684(s32 camNo);
void fn_1_5EF4(HuVecF pos, HuVecF target, s32 camNo);
void fn_1_63CC(HuVecF pos, HuVecF target, s32 camNo);
void fn_1_6540(OMOBJ *obj);
void fn_1_6580(s32 camNo);
M717_PLAYER *fn_1_6DD8(M717_PLAYER *this, s32 playerNo, s32 no);
M717_PLAYER *fn_1_6E88(M717_PLAYER *this, s16 del);
void fn_1_6F00(M717_PLAYER *this);
void fn_1_7284(M717_PLAYER *this, u32 mot, u8 forceF, u8 noLoopF, float shift);
void fn_1_733C(M717_PLAYER *this);
void fn_1_742C(M717_PLAYER *this);
u8 fn_1_74DC(M717_PLAYER *this, HuVecF *target, float speed, float radius);
u8 fn_1_7840(M717_PLAYER *this, float target, float speed);
void fn_1_79F4(M717_PLAYER *this);
u8 fn_1_7A68(M717_PLAYER *this);
void fn_1_7AD4(M717_PLAYER *this);
void fn_1_7B18(M717_PLAYER *this, s32 turnNo);
void fn_1_7C78(M717_PLAYER *this);
u8 fn_1_7CAC(M717_PLAYER *this, const M717_ACTION *list, s32 num);
u8 fn_1_7F38(M717_PLAYER *this, const M717_ACTION *act);
u8 fn_1_7F98(M717_PLAYER *this, const M717_ACTION *act);
u8 fn_1_7FF8(M717_PLAYER *this, const M717_ACTION *act);
u8 fn_1_81FC(M717_PLAYER *this, const M717_ACTION *act);
u8 fn_1_8224(M717_PLAYER *this, const M717_ACTION *act);
u8 fn_1_826C(M717_PLAYER *this, const M717_ACTION *act);
u8 fn_1_82C0(M717_PLAYER *this, const M717_ACTION *act);
u8 fn_1_83EC(M717_PLAYER *this, const M717_ACTION *act);
u8 fn_1_8558(M717_PLAYER *this, const M717_ACTION *act);
void fn_1_8710(M717_PLAYER *this);
void fn_1_8758(M717_PLAYER *this);
void fn_1_8B0C(M717_PLAYER *this);
void fn_1_8E10(M717_PLAYER *this);
void fn_1_9154(M717_PLAYER *this);
void fn_1_94A4(M717_PLAYER *this);
void fn_1_9524(M717_PLAYER *this);
s32 fn_1_9954(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_995C(M717_PLAYER *this);
void fn_1_9CF4(void);
void fn_1_9CF8(void);
void fn_1_9CFC(void);
void fn_1_9D00(void);
M717_SCORE *fn_1_9D3C(M717_SCORE *this);
M717_SCORE *fn_1_9DA0(M717_SCORE *this, s16 del);
void fn_1_9E40(M717_SCORE *this);
void fn_1_A07C(M717_SCORE *this);
void fn_1_A0FC(M717_SCORE *this);
void fn_1_A2A4(M717_SCORE *this);
void fn_1_A2EC(M717_SCORE *this);
void fn_1_A3C4(M717_SCORE *this);
void fn_1_A5AC(void);
M717_BOARD *fn_1_A5B0(M717_BOARD *this, s16 *mdl);
M717_BOARDWORK *fn_1_A680(M717_BOARDWORK *this, s16 del);
M717_DART *fn_1_A6E4(M717_DART *this, s16 del);
M717_DART *fn_1_A73C(M717_DART *this);
M717_BOARD *fn_1_A778(M717_BOARD *this, s16 del);
void fn_1_A82C(M717_BOARD *this);
void fn_1_AAC4(M717_BOARD *this, s32 playerNo);
void fn_1_AC10(M717_BOARD *this);
void fn_1_ADF4(M717_BOARD *this);
void fn_1_AF48(M717_BOARD *this, s32 no);
void fn_1_AF4C(M717_BOARD *this, s32 no);
void fn_1_B4A8(M717_BOARD *this, s32 no);
void fn_1_B6E8(M717_BOARD *this, s32 no);
u8 fn_1_B8D4(M717_BOARD *this, s32 no);
void fn_1_BD00(M717_BOARD *this);
void fn_1_BD48(M717_BOARD *this);
void fn_1_BDB8(M717_BOARD *this);
void fn_1_BF5C(void);
void *fn_1_BF60(void *this, s16 del);
M717_PIECES *fn_1_BFAC(M717_PIECES *this, s16 *mdl);
M717_PIECESWORK *fn_1_C07C(M717_PIECESWORK *this, s16 del);
M717_PIECE *fn_1_C0E0(M717_PIECE *this, s16 del);
M717_PIECE *fn_1_C138(M717_PIECE *this);
M717_PIECES *fn_1_C174(M717_PIECES *this, s16 del);
void fn_1_C1FC(M717_PIECES *this);
void fn_1_C4F8(M717_PIECES *this);
void fn_1_C584(M717_PIECES *this);
void fn_1_CB50(M717_PIECES *this);
void fn_1_CB98(M717_PIECES *this);
void fn_1_CC10(M717_PIECES *this);
void fn_1_CC38(void);
M717_MES *fn_1_CC3C(M717_MES *this);
M717_MES *fn_1_CCA0(M717_MES *this, s16 del);
void fn_1_CD38(M717_MES *this);
void fn_1_CDF0(M717_MES *this, s32 playerNo, s32 type);
void fn_1_CF64(M717_MES *this);
void fn_1_CFAC(HUMC_RESPONSE *resp);
void fn_1_D040(HUMC_RESPONSE *resp);
void fn_1_D0A4(M717_MES *this);
void fn_1_D0EC(M717_MES *this);
void fn_1_D15C(M717_MES *this);
void fn_1_D1C8(M717_MES *this);
M717_OBJ34 *fn_1_E878(M717_OBJ34 *this, s32 mdl, s16 *motId);
M717_OBJ34 *fn_1_E934(M717_OBJ34 *this, s16 del);
void fn_1_E998(M717_OBJ34 *this);
void fn_1_EB1C(M717_OBJ34 *this, u32 mot, u8 forceF, u8 noLoopF, float shift, u32 attr);
u8 fn_1_EBD8(M717_OBJ34 *this, HuVecF *target, float speed, float radius);
void fn_1_EE6C(M717_OBJ34 *this, float angle, float rate);
void fn_1_EF80(M717_OBJ34 *this, s32 itemNo);
void fn_1_F054(M717_OBJ34 *this);
void fn_1_F114(M717_OBJ34 *this);
u8 fn_1_F148(M717_OBJ34 *this, const M717_ACTION *list, s32 num);
u8 fn_1_F3D0(M717_OBJ34 *this, const M717_ACTION *act);
u8 fn_1_F788(M717_OBJ34 *this, const M717_ACTION *act);
u8 fn_1_FB40(M717_OBJ34 *this, const M717_ACTION *act);
u8 fn_1_FD00(M717_OBJ34 *this, const M717_ACTION *act);
u8 fn_1_FD28(M717_OBJ34 *this, const M717_ACTION *act);
u8 fn_1_FDA0(M717_OBJ34 *this, const M717_ACTION *act);
u8 fn_1_FE70(M717_OBJ34 *this, const M717_ACTION *act);
u8 fn_1_FFA8(M717_OBJ34 *this, const M717_ACTION *act);
u8 fn_1_100E4(M717_OBJ34 *this, const M717_ACTION *act);
void fn_1_10114(M717_OBJ34 *this);
void fn_1_1015C(M717_OBJ34 *this);
void fn_1_10494(M717_OBJ34 *this);
void fn_1_108C8(M717_OBJ34 *this);
void fn_1_10B14(void);
M717_OBJ2C *fn_1_10B18(M717_OBJ2C *this);
M717_OBJ2C *fn_1_10B7C(M717_OBJ2C *this, s16 del);
void fn_1_10C20(M717_OBJ2C *this);
void fn_1_10D84(M717_OBJ2C *this, HuVecF pos, HuVecF vel, float size);
void fn_1_10F94(M717_OBJ2C *this);
void fn_1_10F98(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_113E0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
#endif
