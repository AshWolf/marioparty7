#ifndef M724DLL_H
#define M724DLL_H

/*
 * m724 was written in C++ (the Sequence Manager framework of m712 and m713). This port
 * keeps it in C so that each function keeps its fn_1_XXXX name: every method takes its
 * object as an explicit first argument, vtables and member-function pointers are plain
 * data, `new T(...)` is fn_1_3C5C(sizeof) followed by the constructor, and `delete p` is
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
typedef struct M724_VTBL_s {
    void *rtti; // 0x0
    void *rtti2; // 0x4
    void *func[1]; // 0x8
} M724_VTBL;

/* A pointer to member function as MWCC lays it out. vtblOfs -1 means not virtual. */
typedef struct M724_PTMF_s {
    s32 thisOfs; // 0x0
    s32 vtblOfs; // 0x4
    void *func; // 0x8
} M724_PTMF;

/* A collision body registered with a collision manager (sub3.c). */
typedef struct M724_COLOBJ_s {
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
} M724_COLOBJ; // size 0x50

/* The collision manager: every body that takes part in hit checks. */
typedef struct M724_COLMAN_s {
    M724_COLOBJ *col[50]; // 0x0
    s32 num; // 0xC8
} M724_COLMAN; // size 0xCC

/* A body that walls push back (see fn_1_773C). */
typedef struct M724_WALLOBJ_s {
    u8 active; // 0x0
    u8 pad1;
    s16 seg; // 0x2, wall segment touched this frame (-1 none)
    s16 prevSeg; // 0x4
    u8 pad6[2];
    HuVecF *pos; // 0x8
    HuVecF push; // 0xC
    float radius; // 0x18
} M724_WALLOBJ;

typedef struct M724_WALLSEG_s {
    HuVecF *pt; // 0x0, the segment's two points
    HuVecF dir; // 0x4
    float lenSq; // 0x10
} M724_WALLSEG; // size 0x14

/* A closed wall outline (size 0x1D0). */
typedef struct M724_WALL_s {
    HuVecF *pt; // 0x0
    s32 num; // 0x4
    M724_WALLSEG seg[20]; // 0x8
    HuVecF center; // 0x198
    M724_WALLOBJ *obj[10]; // 0x1A4
    s32 objNum; // 0x1CC
} M724_WALL; // size 0x1D0


u8 fn_1_67E0(M724_COLOBJ *a, M724_COLOBJ *b);
u8 fn_1_68BC(M724_COLOBJ *a, M724_COLOBJ *b);
u8 fn_1_6978(M724_COLOBJ *a, M724_COLOBJ *b);
u8 fn_1_6A20(HuVecF *pos, M724_COLOBJ *c);
u8 fn_1_6A9C(M724_COLOBJ *a, M724_COLOBJ *b);
void fn_1_6EBC(M724_COLMAN *this);
M724_WALL *fn_1_7460(M724_WALL *this);
M724_WALL *fn_1_749C(M724_WALL *this, s16 del);
void fn_1_74E8(M724_WALL *this, HuVecF *pt, s32 num);
void fn_1_7678(M724_WALL *this);
void fn_1_773C(M724_WALL *this, s32 objNo, s32 segNo);
float fn_1_1980(float start, float end, s32 time, s32 maxTime);
float fn_1_19E4(float start, float end, s32 time, s32 maxTime);
float fn_1_1A60(float start, float end, s32 time, s32 maxTime);
float fn_1_1AE4(float start, float mid, float end, float t);
float fn_1_1B48(float pos, float *speed);
HuVecF fn_1_1B9C(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_1DB8(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_201C(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_2298(HuVecF start, HuVecF mid, HuVecF end, float t);
void fn_1_250C(HuVecF *in, HuVecF *out);
void fn_1_26BC(float *angle);
void fn_1_275C(HuVecF *angle);
float fn_1_2934(float x, float z);
void fn_1_2A68(float *x, float *z, float max);
void fn_1_2C10(s32 *x, s32 *z, float max);
void fn_1_2E60(float *x, float *z, float max, float speed);
void fn_1_303C(s32 seNo, HuVecF pos, float zMin, float zMax, float volMin, float volMax, float panMin, float panMax, s32 cameraBit);
void fn_1_33C4(s32 seNo, HuVecF pos, s32 vol, float panMin, float panMax, s32 cameraBit);
void fn_1_3698(s32 seNo, HuVecF pos, float zMin, float zMax, float volMin, float volMax, float panMin, float panMax, s32 cameraBit);
float fn_1_3A30(HuVecF pos, s32 cameraBit);
void *fn_1_3C5C(u32 size);
void *fn_1_3C8C(u32 size);
void fn_1_3CBC(void *p);
void fn_1_3CE4(void *p);
void fn_1_3D0C(void);
#endif
