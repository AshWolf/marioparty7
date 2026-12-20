#ifndef M704DLL_H
#define M704DLL_H

/*
 * m704 was written in C++ (the Sequence Manager framework of m712, m717 and m724). This port
 * keeps it in C so that each function keeps its fn_1_XXXX name: every method takes its
 * object as an explicit first argument, vtables and member-function pointers are plain
 * data, `new T(...)` is fn_1_476C(sizeof) followed by the constructor, and `delete p` is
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
#include "game/hsfload.h"
#include "game/hu3d.h"
#include "game/mic.h"
#include "game/window.h"
#include "game/wipe.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/sprite.h"
#include "game/mg/actman.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"

/* A virtual table: two words of RTTI data, then the virtual functions. */
typedef struct M704_VTBL_s {
    void *rtti; // 0x0
    void *rtti2; // 0x4
    void *func[1]; // 0x8
} M704_VTBL;

/* A pointer to member function as MWCC lays it out. vtblOfs -1 means not virtual. */
typedef struct M704_PTMF_s {
    s32 thisOfs; // 0x0
    s32 vtblOfs; // 0x4
    void *func; // 0x8
} M704_PTMF;

/* A collision body registered with a collision manager (sub6.c). */
typedef struct M704_COLOBJ_s {
    u8 active; // 0x0
    u8 pad1;
    s16 group; // 0x2
    s16 type; // 0x4, 0 sphere, 1 box (pos..end on xz), 2 cylinder (sphere on xz)
    u16 mask; // 0x6, groups this body checks against
    s16 hit; // 0x8, groups hit this frame
    s16 checked; // 0xA
    HuVecF pos; // 0xC
    HuVecF end; // 0x18, end.x is the radius of a sphere or cylinder
    u8 pad24[0x2C];
} M704_COLOBJ; // size 0x50

/* The collision manager: every body that takes part in hit checks. */
typedef struct M704_COLMAN_s {
    M704_COLOBJ *col[50]; // 0x0
    s32 num; // 0xC8
} M704_COLMAN; // size 0xCC

/* A body that walls push back (see fn_1_19254). */
typedef struct M704_WALLOBJ_s {
    u8 active; // 0x0
    u8 pad1;
    s16 seg; // 0x2, wall segment touched this frame (-1 none)
    s16 prevSeg; // 0x4
    u8 pad6[2];
    HuVecF *pos; // 0x8
    HuVecF push; // 0xC
    float radius; // 0x18
} M704_WALLOBJ;

typedef struct M704_WALLSEG_s {
    HuVecF *pt; // 0x0, the segment's two points
    HuVecF dir; // 0x4
    float lenSq; // 0x10
} M704_WALLSEG; // size 0x14

/* A closed wall outline (size 0x1D0). */
typedef struct M704_WALL_s {
    HuVecF *pt; // 0x0
    s32 num; // 0x4
    M704_WALLSEG seg[20]; // 0x8
    HuVecF center; // 0x198
    M704_WALLOBJ *obj[10]; // 0x1A4
    s32 objNum; // 0x1CC
} M704_WALL; // size 0x1D0


/* Base class of every scene object: owns one OMOBJ and frees its models. */
typedef struct M704_BASE_s {
    OMOBJ *obj; // 0x0
    M704_VTBL *vtbl; // 0x4
    s16 prio; // 0x8
    u16 mdlNum; // 0xA
    u16 mtnNum; // 0xC
    u8 padE[2];
} M704_BASE; // size 0x10

/* A model whose draw hook calls a virtual function (main.c). */
typedef struct M704_HOOKMDL_s {
    HU3D_MODEL *model; // 0x0
    s16 mdl; // 0x4
    u8 pad6[2];
    M704_VTBL *vtbl; // 0x8
} M704_HOOKMDL; // size 0xC

/* A stage model to load (size 0x20). */
typedef struct M704_STAGEMDL_s {
    u32 dataNum; // 0x0
    s32 layer; // 0x4
    u8 shadowMapF; // 0x8
    u8 shadowF; // 0x9
    u8 padA[2];
    u32 attr; // 0xC
    HuVecF pos; // 0x10
    char **shadowObj; // 0x1C
} M704_STAGEMDL;

/* A motion to load onto a stage model (size 0x8). */
typedef struct M704_STAGEMOT_s {
    u32 dataNum; // 0x0
    s16 mdlNo; // 0x4
    u8 setF; // 0x6
    u8 pad7;
} M704_STAGEMOT;

/* One screen rectangle: x, y, width and height. */
typedef struct M704_RECT_s {
    float x;
    float y;
    float w;
    float h;
} M704_RECT;

/* One player's part of the split screen: where its scissor and viewport start and where they
   end up (size 0x40). */
typedef struct M704_VIEW_s {
    M704_RECT scissor; // 0x0
    M704_RECT view; // 0x10
    M704_RECT scissorEnd; // 0x20
    M704_RECT viewEnd; // 0x30
} M704_VIEW;

/* One camera of the camera module (size 0x70), sub2.c. */
typedef struct M704_CAMERA_s {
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
    HuVecF basePos; // 0x58
    HuVecF baseTarget; // 0x64
} M704_CAMERA;

typedef struct M704_CAMWORK_s {
    s16 mot[16]; // 0x0
    s16 motNum; // 0x20
    u8 pad22[2];
    M704_CAMERA cam[4]; // 0x24
} M704_CAMWORK; // size 0x1E4

/* The game object (size 0x364). */
typedef struct M704_GAME_s {
    M704_BASE base; // 0x0
    ANIMDATA *anim[2]; // 0x10
    HU3D_MODELID colMdl[256]; // 0x18, the models handed to the collision map
    s16 laneMdl[2][16]; // 0x218
    s16 mdl258[16]; // 0x258
    s16 part0Mdl[16]; // 0x278
    s16 part1Mdl[8]; // 0x298
    s16 part2Mdl[24]; // 0x2A8
    s16 part0Mdl2[16]; // 0x2D8, the see-through copies of the parts
    s16 part1Mdl2[8]; // 0x2F8
    s16 part2Mdl2[24]; // 0x308
    s16 goalMdl[2]; // 0x338
    s16 bgmNo; // 0x33C
    u8 multiF; // 0x33E, every player has a timer of their own
    u8 doneF[4]; // 0x33F
    u8 pad343;
    s16 winner; // 0x344
    u8 pad346[2];
    s32 record; // 0x348
    u8 recordF; // 0x34C
    u8 timeUpF; // 0x34D
    u8 pad34E[2];
    s32 mode; // 0x350
    s32 time; // 0x354
    u8 pad358[8];
    u8 introDoneF; // 0x360
    u8 endF; // 0x361
    u8 viewF; // 0x362
    u8 pad363;
} M704_GAME;

/* A player (sub3.c, size 0x18C). */
typedef struct M704_PLAYER_s {
    u8 pad0[0x3C];
    s32 charNo; // 0x3C
    u8 pad40[0xC6];
    s16 comDif; // 0x106
    u8 pad108[0x84];
} M704_PLAYER;

/* sub4.c (size 0x26C). */
typedef struct M704_OBJ38_s {
    u8 pad0[0x98];
    u8 goalF; // 0x98
    u8 pad99[0x1D3];
} M704_OBJ38;

typedef struct M704_OBJ48_s M704_OBJ48;
typedef struct M704_OBJ58_s M704_OBJ58;
typedef struct M704_OBJ68_s M704_OBJ68;

typedef struct M704_WORK_s {
    OMOBJMAN *objman; // 0x0
    MGTIMER *timer; // 0x4
    MGTIMER *recTimer; // 0x8
    MGTIMER *timers[4]; // 0xC, one per player in the multi-timer mode
    HUSPR_GROUPID scoreBox[4]; // 0x1C
    M704_GAME *game; // 0x24
    M704_PLAYER *player[4]; // 0x28
    M704_OBJ38 *obj38[4]; // 0x38
    M704_OBJ48 *obj48[4]; // 0x48
    M704_OBJ58 *obj58[4]; // 0x58
    M704_OBJ68 *obj68; // 0x68
    u8 pad6C[4];
} M704_WORK; // size 0x70

extern M704_WORK lbl_1_bss_0;


/* Defined in files not yet in C. */
M704_PLAYER *fn_1_7380(M704_PLAYER *this, s32 no, s32 team);
M704_PLAYER *fn_1_74A4(M704_PLAYER *this, s16 del);
void fn_1_7D60(M704_PLAYER *this);
M704_OBJ38 *fn_1_EA70(M704_OBJ38 *this, s16 no, s16 *mdl);
M704_OBJ38 *fn_1_EB44(M704_OBJ38 *this, s16 del);
M704_OBJ58 *fn_1_102E4(M704_OBJ58 *this, s16 no, s16 *mdl);
M704_OBJ58 *fn_1_10398(M704_OBJ58 *this, s16 del);
M704_OBJ48 *fn_1_11098(M704_OBJ48 *this, s16 no, s16 *mdl);
M704_OBJ48 *fn_1_1114C(M704_OBJ48 *this, s16 del);
M704_OBJ68 *fn_1_12B30(M704_OBJ68 *this);
M704_OBJ68 *fn_1_12B94(M704_OBJ68 *this, s16 del);

/* Prototypes (tools/addprotos.py appends here). */

float fn_1_2940(float start, float end, s32 time, s32 maxTime);
float fn_1_29A4(float start, float end, s32 time, s32 maxTime);
float fn_1_2A20(float start, float end, s32 time, s32 maxTime);
float fn_1_2AA4(float start, float mid, float end, float t);
float fn_1_2B08(float pos, float *speed);
HuVecF fn_1_2B5C(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_2D78(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_2FDC(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_3258(HuVecF start, HuVecF mid, HuVecF end, float t);
void fn_1_34CC(HuVecF *in, HuVecF *out);
void fn_1_367C(float *angle);
void fn_1_371C(HuVecF *angle);
float fn_1_38F4(float x, float z);
void fn_1_3A28(float *x, float *z, float max);
void fn_1_3BD0(s32 *x, s32 *z, float max);
void fn_1_3E20(float *x, float *z, float max, float speed);
void fn_1_3FFC(HuVecF *pos, s32 cameraBit);
void fn_1_4294(s16 mdl, float r, float g, float b);
void fn_1_4360(s16 mdl, char *objName, float r, float g, float b);
void fn_1_4498(s32 seNo, HuVecF pos, s32 vol, float panMin, float panMax, s32 cameraBit);
void *fn_1_476C(u32 size);
void *fn_1_479C(u32 size);
void fn_1_47CC(void *p);
void fn_1_47F4(void *p);
void fn_1_481C(void);
u8 fn_1_182F0(M704_COLOBJ *a, M704_COLOBJ *b);
u8 fn_1_183CC(M704_COLOBJ *a, M704_COLOBJ *b);
u8 fn_1_18488(M704_COLOBJ *a, M704_COLOBJ *b);
u8 fn_1_18530(HuVecF *pos, M704_COLOBJ *c);
u8 fn_1_185AC(M704_COLOBJ *a, M704_COLOBJ *b);
void fn_1_189CC(M704_COLMAN *this);
M704_WALL *fn_1_18F78(M704_WALL *this);
M704_WALL *fn_1_18FB4(M704_WALL *this, s16 del);
void fn_1_19000(M704_WALL *this, HuVecF *pt, s32 num);
void fn_1_19190(M704_WALL *this);
void fn_1_19254(M704_WALL *this, s32 objNo, s32 segNo);
asm s32 fn_1_1A02C(register void *ptmf);
asm s32 fn_1_1A05C(register void *a, register void *b);
asm void fn_1_1A098(void);
asm void fn_1_1A0CC(void);
asm void fn_1_1A100(void);
asm void fn_1_1A128(void);
asm void *fn_1_1A150(register s32 offset, register void *src, register void *dst);
void fn_1_198(void);
void fn_1_1DC(void);
void fn_1_37C(s16 mode, s16 time);
void fn_1_39C(s16 mode, s16 time);
void fn_1_3A0(s16 mode, s16 time);
void fn_1_3A4(s16 mode, s16 time);
void fn_1_3A8(s16 mode, s16 time);
void fn_1_3AC(s16 mode, s16 time);
void fn_1_3B0(s16 mode, s16 time);
void fn_1_3B4(s16 mode, s16 time);
void fn_1_3B8(s16 mode, s16 time);
void fn_1_3E0(s16 mode, s16 time);
s32 fn_1_4A0(s32 no);
M704_BASE *fn_1_4F8(M704_BASE *this, s16 prio, u16 mdlNum, u16 mtnNum);
M704_BASE *fn_1_5B0(M704_BASE *this, s16 del);
void fn_1_65C(OMOBJ *obj);
M704_GAME *fn_1_6A4(M704_GAME *this);
M704_GAME *fn_1_788(M704_GAME *this, s16 del);
void fn_1_990(M704_GAME *this);
void fn_1_1540(M704_GAME *this);
void fn_1_1BB8(M704_GAME *this);
void fn_1_1DCC(M704_GAME *this);
void fn_1_1EC0(M704_GAME *this);
void fn_1_1F44(M704_GAME *this);
s16 fn_1_2094(M704_GAME *this, s32 kind, s32 no);
s16 fn_1_2100(M704_GAME *this, s32 kind, s32 no);
void fn_1_216C(M704_GAME *this);
void fn_1_23D8(M704_GAME *this);
void fn_1_2594(M704_GAME *this);
void fn_1_276C(M704_GAME *this, float *x, float *y, float *w, float *h);
void fn_1_4858(void);
void fn_1_4BB8(s32 camNo);
void fn_1_4D50(void);
void fn_1_4DF8(s32 camNo);
void fn_1_4E78(s32 dataNum);
void fn_1_4F88(s16 no, s32 camNo);
void fn_1_5030(s16 no, s32 camNo);
void fn_1_50D8(s32 camNo);
u8 fn_1_5144(s32 camNo);
void fn_1_51DC(s32 time, float power, s32 camNo);
void fn_1_52EC(s32 camNo);
void fn_1_558C(s32 camNo);
void fn_1_5638(s32 camNo);
void fn_1_581C(HuVecF pos, HuVecF target, s32 camNo);
void fn_1_58B0(s32 camNo);
HuVecF fn_1_5D14(HuVecF pos, HuVecF target);
void fn_1_5DD0(HuVecF pos, HuVecF target, s32 camNo);
void fn_1_6358(OMOBJ *obj);
void fn_1_6398(s32 camNo);
#endif
