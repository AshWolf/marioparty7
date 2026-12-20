#ifndef M723DLL_H
#define M723DLL_H

/*
 * m723 was written in C++ (the Sequence Manager framework of m712, m717 and m724). This port
 * keeps it in C so that each function keeps its fn_1_XXXX name: every method takes its
 * object as an explicit first argument, vtables and member-function pointers are plain
 * data, `new T(...)` is fn_1_3A84(sizeof) followed by the constructor, and `delete p` is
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
typedef struct M723_VTBL_s {
    void *rtti; // 0x0
    void *rtti2; // 0x4
    void *func[1]; // 0x8
} M723_VTBL;

/* A pointer to member function as MWCC lays it out. vtblOfs -1 means not virtual. */
typedef struct M723_PTMF_s {
    s32 thisOfs; // 0x0
    s32 vtblOfs; // 0x4
    void *func; // 0x8
} M723_PTMF;

/* Base class of every scene object: owns one OMOBJ and frees its models. */
typedef struct M723_BASE_s {
    OMOBJ *obj; // 0x0
    M723_VTBL *vtbl; // 0x4
    s16 prio; // 0x8
    u16 mdlNum; // 0xA
    u16 mtnNum; // 0xC
    u8 padE[2];
} M723_BASE; // size 0x10

/* A collision body registered with the collision manager (fn_1_6E38). */
typedef struct M723_COLOBJ_s {
    u8 active; // 0x0
    u8 pad1;
    u16 group; // 0x2
    s16 type; // 0x4, 0 sphere, 1 box (pos..end on xz), 2 cylinder (sphere on xz)
    u16 mask; // 0x6, groups this body checks against
    u16 hit; // 0x8, groups hit this frame
    u16 checked; // 0xA
    HuVecF pos; // 0xC
    HuVecF end; // 0x18, end.x is the radius of a sphere or cylinder
    u8 pad24[0x2C];
} M723_COLOBJ; // size 0x50

/* The part of a collision body after its flags (copied as one block). */
typedef struct M723_COLSHAPE_s {
    HuVecF pos; // 0x0
    HuVecF end; // 0xC
    u8 pad18[0x2C];
} M723_COLSHAPE; // size 0x44

/* The collision manager (size 0x7C). */
typedef struct M723_COLMAN_s {
    M723_COLOBJ *obj[64]; // 0x0
} M723_COLMAN; // size 0x100

/* A body that walls push back (see fn_1_7710). */
typedef struct M723_WALLOBJ_s {
    u8 active; // 0x0
    u8 pad1;
    s16 seg; // 0x2, wall segment touched this frame (-1 none)
    s16 prevSeg; // 0x4
    u8 pad6[2];
    HuVecF *pos; // 0x8
    HuVecF push; // 0xC
    float radius; // 0x18
} M723_WALLOBJ;

typedef struct M723_WALLSEG_s {
    HuVecF *pt; // 0x0, the segment's two points
    HuVecF dir; // 0x4
    float lenSq; // 0x10
} M723_WALLSEG; // size 0x14

/* A closed wall outline (size 0x1D0). */
typedef struct M723_WALL_s {
    HuVecF *pt; // 0x0
    s32 num; // 0x4
    M723_WALLSEG seg[20]; // 0x8
    HuVecF center; // 0x198
    M723_WALLOBJ *obj[10]; // 0x1A4
    u8 pad1CC[4];
} M723_WALL; // size 0x1D0

/* Prototypes (tools/addprotos.py appends here). */

float fn_1_1D90(float start, float end, s32 time, s32 maxTime);
float fn_1_1DF4(float start, float end, s32 time, s32 maxTime);
float fn_1_1E70(float start, float end, s32 time, s32 maxTime);
float fn_1_1EF4(float start, float mid, float end, float t);
float fn_1_1F58(float pos, float *speed);
HuVecF fn_1_1FAC(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_21C8(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_242C(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_26A8(HuVecF start, HuVecF mid, HuVecF end, float t);
void fn_1_291C(HuVecF *in, HuVecF *out);
void fn_1_2ACC(float *angle);
void fn_1_2B6C(HuVecF *angle);
float fn_1_2D44(float x, float z);
void fn_1_2E78(float *x, float *z, float max);
void fn_1_3020(s32 *x, s32 *z, float max);
void fn_1_3270(float *x, float *z, float max, float speed);
void fn_1_344C(HuVecF *pos, s32 cameraBit);
void fn_1_36E4(s32 seNo, HuVecF pos, s32 vol, float panMin, float panMax, s32 cameraBit);
void fn_1_39B8(s16 mdl, float r, float g, float b);
void *fn_1_3A84(u32 size);
void *fn_1_3AB4(u32 size);
void fn_1_3AE4(void *p);
void fn_1_3B0C(void *p);
void fn_1_3B34(void);
M723_COLMAN *fn_1_6700(M723_COLMAN *this);
M723_COLMAN *fn_1_673C(M723_COLMAN *this, s16 del);
u8 fn_1_6788(M723_COLOBJ *a, M723_COLOBJ *b);
u8 fn_1_6864(M723_COLOBJ *a, M723_COLOBJ *b);
u8 fn_1_6920(M723_COLOBJ *a, M723_COLOBJ *b);
u8 fn_1_69C8(HuVecF *pos, M723_COLOBJ *c);
u8 fn_1_6A44(M723_COLOBJ *a, M723_COLOBJ *b);
s16 fn_1_6E64(M723_COLMAN *this, M723_COLOBJ *obj);
void fn_1_6EB8(M723_COLMAN *this, s16 no);
void fn_1_6EE8(M723_COLMAN *this);
M723_WALL *fn_1_7380(M723_WALL *this);
M723_WALL *fn_1_73BC(M723_WALL *this, s16 del);
void fn_1_7408(M723_WALL *this, HuVecF *pt, s32 num);
s16 fn_1_7598(M723_WALL *this, M723_WALLOBJ *obj);
void fn_1_75F8(M723_WALL *this, s16 no);
void fn_1_762C(M723_WALL *this);
void fn_1_7700(M723_WALL *this, s32 objNo, s32 segNo);
asm s32 fn_1_15CD4(register void *ptmf);
asm s32 fn_1_15D04(register void *a, register void *b);
asm void fn_1_15D40(void);
asm void fn_1_15D74(void);
asm void fn_1_15DA8(void);
asm void fn_1_15DD0(void);
asm void *fn_1_15DF8(register s32 offset, register void *src, register void *dst);
#endif
