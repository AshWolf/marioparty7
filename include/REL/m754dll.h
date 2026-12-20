#ifndef M754DLL_H
#define M754DLL_H

/*
 * m754 was written in C++ (same framework as m712). This port keeps it in C so that each
 * function keeps its fn_1_XXXX name: every method takes its object as an explicit first
 * argument, vtables and member-function pointers are plain data, `new T(...)` is
 * fn_1_3798(sizeof) followed by the constructor, and `delete p` is the deleting destructor
 * called as dtor(p, 1).
 */

#include "string.h"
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
#include "game/memory.h"
#include "game/object.h"
#include "game/mg/actman.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"

/* A virtual table: two words of RTTI data, then the virtual functions. */
typedef struct M754_VTBL_s {
    void *rtti; // 0x0
    void *rtti2; // 0x4
    void *func[1]; // 0x8, slot 0 is the per-frame update
} M754_VTBL;

/* A pointer to member function as MWCC lays it out. vtblOfs -1 means not virtual. */
typedef struct M754_PTMF_s {
    s32 thisOfs; // 0x0
    s32 vtblOfs; // 0x4
    void *func; // 0x8
} M754_PTMF;

/* Base class of every scene object: owns one OMOBJ and frees its models. */
typedef struct M754_BASE_s {
    OMOBJ *obj; // 0x0
    M754_VTBL *vtbl; // 0x4
    s16 prio; // 0x8
    u16 mdlNum; // 0xA
    u16 mtnNum; // 0xC
    u8 padE[2];
} M754_BASE; // size 0x10

/* Base class of a draw hook: a hook model whose hookData points back at the object. */
typedef struct M754_HOOK_s {
    M754_VTBL *vtbl; // 0x0, slot 0 draws (this, mtx)
    HU3D_MODEL *model; // 0x4
    s16 mdlId; // 0x8
    u8 padA[2];
} M754_HOOK; // size 0xC

/* The stage model table in .rodata (one entry per stage model). */
typedef struct M754_STAGEMDL_s {
    u32 dataNum; // 0x0
    s32 layer; // 0x4, -1 keeps the default
    u8 shadowMapF; // 0x8
    u8 shadowF; // 0x9
    u8 padA[2];
    u32 attr; // 0xC
    HuVecF pos; // 0x10
    HuVecF rot; // 0x1C
    char **objList; // 0x28, shadow map objects (NULL: the whole model)
} M754_STAGEMDL; // size 0x2C

/* A camera viewport and scissor box animated from start to end. */
typedef struct M754_VIEW_s {
    float scissorStart[4]; // 0x0
    float viewStart[4]; // 0x10
    float scissorEnd[4]; // 0x20
    float viewEnd[4]; // 0x30
} M754_VIEW; // size 0x40

/* The game object (size 0x2AC). */
typedef struct M754_GAME_s {
    M754_BASE base; // 0x0
    s16 bgmNo; // 0x10
    s16 mdlA[20]; // 0x12
    s16 mdlB[30]; // 0x3A
    s16 mdlC[4]; // 0x76
    s16 colMdl[55]; // 0x7E
    u8 padEC[0x192];
    s16 unk27E; // 0x27E
    s32 state; // 0x280
    s32 camState; // 0x284
    s32 camTime; // 0x288
    u8 pad28C[4];
    s16 winner; // 0x290
    u8 startF; // 0x292
    u8 timerF; // 0x293
    HuVecF camPos; // 0x294
    HuVecF camTarget; // 0x2A0
} M754_GAME; // size 0x2AC

/* One per team (size 0x1B0), made by fn_1_7B68. */
typedef struct M754_PLAYER_s {
    M754_BASE base; // 0x0
    u8 pad10[0x10];
    s32 playerNo; // 0x20
    u8 pad24[8];
    s32 charNo; // 0x2C
    u8 pad30[0x24];
    HuVecF pos; // 0x54
    u8 pad60[0xA8];
    u8 comF; // 0x108
    u8 pad109;
    s16 comDif; // 0x10A
    u8 pad10C[0x18];
    s32 grpSlot; // 0x124
    u8 pad128[0x88];
} M754_PLAYER; // size 0x1B0

/* One camera's motion, quake, sway and move state (two cameras, one per team). */
typedef struct M754_CAM_s {
    s16 mdlId[16]; // 0x0, camera model per loaded motion
    s16 motNo; // 0x20, playing motion (-1 none)
    u8 motF; // 0x22
    u8 pad23;
    s16 mode; // 0x24, 0 free, 1 quake, 2 sway, 3 move
    u8 pad26[2];
    s32 quakeTime; // 0x28
    float quakePower; // 0x2C
    float quakeSpeed; // 0x30
    float quakeScale; // 0x34
    float swayAngle; // 0x38
    u8 stopF; // 0x3C
    u8 pad3D[3];
    HuVecF pos; // 0x40
    HuVecF target; // 0x4C
    HuVecF posVel; // 0x58
    HuVecF targetVel; // 0x64
    HuVecF basePos; // 0x70
    HuVecF baseTarget; // 0x7C
} M754_CAM; // size 0x88

typedef struct M754_CAMWORK_s {
    s16 motId[16]; // 0x0
    s16 motNum; // 0x20
    u8 pad22[2];
    M754_CAM cam[2]; // 0x24
    u8 pad134[4];
} M754_CAMWORK; // size 0x138

/* A collision body registered with the collision manager (fn_1_6E38). */
typedef struct M754_COLOBJ_s {
    u8 active; // 0x0
    u8 pad1[3];
    u32 group; // 0x4
    u16 type; // 0x8, 0 sphere, 1 box (pos..end on xz), 2 cylinder (sphere on xz)
    u8 padA[2];
    u32 mask; // 0xC, groups this body checks against
    u32 hit; // 0x10, groups hit this frame
    u32 checked; // 0x14
    HuVecF pos; // 0x18
    HuVecF end; // 0x24, end.x is the radius of a sphere or cylinder
} M754_COLOBJ;

/* The collision manager (size 0x7C). */
typedef struct M754_COLMAN_s {
    M754_COLOBJ *obj[30]; // 0x0
    u8 pad78[4];
} M754_COLMAN;

/* A body that walls push back (see fn_1_7710). */
typedef struct M754_WALLOBJ_s {
    u8 active; // 0x0
    u8 pad1;
    s16 seg; // 0x2, wall segment touched this frame (-1 none)
    s16 prevSeg; // 0x4
    u8 pad6[2];
    HuVecF *pos; // 0x8
    HuVecF push; // 0xC
    float radius; // 0x18
} M754_WALLOBJ;

typedef struct M754_WALLSEG_s {
    HuVecF *pt; // 0x0, the segment's two points
    HuVecF dir; // 0x4
    float lenSq; // 0x10
} M754_WALLSEG; // size 0x14

/* A closed wall outline (size 0x1D0). */
typedef struct M754_WALL_s {
    HuVecF *pt; // 0x0
    s32 num; // 0x4
    M754_WALLSEG seg[20]; // 0x8
    HuVecF center; // 0x198
    M754_WALLOBJ *obj[10]; // 0x1A4
    u8 pad1CC[4];
} M754_WALL; // size 0x1D0

typedef struct M754_WORK_s {
    OMOBJMAN *objman; // 0x0
    MGTIMER *timer; // 0x4
    M754_GAME *game; // 0x8
    M754_COLMAN *colman; // 0xC
    M754_PLAYER *player[2]; // 0x10
    void *unk18; // 0x18, made by fn_1_AB8C (size 0x11C4)
} M754_WORK; // size 0x1C

extern M754_WORK lbl_1_bss_0;
extern float lbl_1_bss_20[2];
extern M754_CAMWORK lbl_1_bss_28;
extern float lbl_1_data_B8[2];
extern M754_VTBL lbl_1_data_90;
extern M754_VTBL lbl_1_data_9C;
extern u32 lbl_1_data_A8[4];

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
M754_BASE *fn_1_2B8(M754_BASE *this, s16 prio, u16 mdlNum, u16 mtnNum);
M754_BASE *fn_1_370(M754_BASE *this, s16 del);
void fn_1_41C(OMOBJ *obj);
M754_HOOK *fn_1_464(M754_HOOK *this, s16 layer);
M754_HOOK *fn_1_4F0(M754_HOOK *this, s16 del);
void fn_1_550(HU3D_MODEL *model, Mtx *mtx);
M754_GAME *fn_1_5A0(M754_GAME *this);
M754_GAME *fn_1_684(M754_GAME *this, s16 del);
void fn_1_7B0(M754_GAME *this);
void fn_1_D04(M754_GAME *this);
void fn_1_10B4(M754_GAME *this);
void fn_1_1384(M754_GAME *this);
void fn_1_1498(M754_GAME *this);
float fn_1_1E44(float start, float end, s32 time, s32 maxTime);
float fn_1_1EA8(float start, float end, s32 time, s32 maxTime);
float fn_1_1F24(float start, float end, s32 time, s32 maxTime);
float fn_1_1FA8(float start, float mid, float end, float t);
float fn_1_200C(float pos, float *speed);
HuVecF fn_1_2060(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_227C(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_24E0(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_275C(HuVecF start, HuVecF mid, HuVecF end, float t);
void fn_1_29D0(HuVecF *in, HuVecF *out);
void fn_1_2B80(float *angle);
void fn_1_2C20(HuVecF *angle);
float fn_1_2DF8(float x, float z);
void fn_1_2F2C(float *x, float *z, float max);
void fn_1_30D4(s32 *x, s32 *z, float max);
void fn_1_3324(float *x, float *z, float max, float speed);
void fn_1_3500(HuVecF *pos, s32 cameraBit);
void *fn_1_3798(u32 size);
void *fn_1_37C8(u32 size);
void fn_1_37F8(void *p);
void fn_1_3820(void *p);
void fn_1_3848(void);

extern const M754_VIEW lbl_1_rodata_444[2];
extern const M754_VIEW lbl_1_rodata_4C4[2];

/* sub1.c / sub2.c */
M754_PLAYER *fn_1_7B68(M754_PLAYER *this, s32 no, s32 grpNo);
M754_PLAYER *fn_1_7D00(M754_PLAYER *this, s16 del);
void *fn_1_AB8C(void *this, s16 *colMdl);
void *fn_1_AD54(void *this, s16 del);

void fn_1_3884(void);
void fn_1_3BF4(s32 camNo);
void fn_1_3D8C(void);
void fn_1_3E34(s32 camNo);
void fn_1_3EB4(s32 dataNum);
void fn_1_3FC4(s16 no, s32 camNo);
void fn_1_406C(s16 no, s32 camNo);
void fn_1_4114(s32 camNo);
u8 fn_1_4180(s32 camNo);
void fn_1_4224(s32 time, float power, s32 camNo);
void fn_1_4334(s32 camNo);
void fn_1_45D4(s32 camNo);
void fn_1_4680(s32 camNo);
void fn_1_4864(s32 camNo);
void fn_1_4958(HuVecF *posVel, HuVecF *targetVel, s32 camNo);
void fn_1_49C0(s32 camNo);
void fn_1_4BA4(s32 camNo);
void fn_1_5008(s32 camNo);
inline HuVecF fn_1_57BC(HuVecF pos, HuVecF target);
void fn_1_5878(HuVecF pos, HuVecF target, s32 camNo);
void fn_1_5D50(HuVecF pos, HuVecF target, s32 camNo);
void fn_1_5EC4(OMOBJ *obj);
void fn_1_5F04(s32 camNo);
u8 fn_1_675C(M754_COLOBJ *a, M754_COLOBJ *b);
u8 fn_1_6838(M754_COLOBJ *a, M754_COLOBJ *b);
u8 fn_1_68F4(M754_COLOBJ *a, M754_COLOBJ *b);
u8 fn_1_699C(HuVecF *pos, M754_COLOBJ *c);
u8 fn_1_6A18(M754_COLOBJ *a, M754_COLOBJ *b);
M754_COLMAN *fn_1_6E38(M754_COLMAN *this);
s16 fn_1_6E74(M754_COLMAN *this, M754_COLOBJ *obj);
void fn_1_6EC8(M754_COLMAN *this, s16 no);
void fn_1_6EF8(M754_COLMAN *this);
M754_WALL *fn_1_7390(M754_WALL *this);
M754_WALL *fn_1_73CC(M754_WALL *this, s16 del);
void fn_1_7418(M754_WALL *this, HuVecF *pt, s32 num);
s16 fn_1_75A8(M754_WALL *this, M754_WALLOBJ *obj);
void fn_1_7608(M754_WALL *this, s16 no);
void fn_1_763C(M754_WALL *this);
void fn_1_7710(M754_WALL *this, s32 objNo, s32 segNo);
#endif
