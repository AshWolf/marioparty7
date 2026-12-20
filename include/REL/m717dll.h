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
#endif
