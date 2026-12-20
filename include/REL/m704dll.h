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

typedef struct M704_WORK_s {
    OMOBJMAN *objman; // 0x0
    MGTIMER *timer; // 0x4
    u8 pad8[0x68];
} M704_WORK; // size 0x70

extern M704_WORK lbl_1_bss_0;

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
#endif
