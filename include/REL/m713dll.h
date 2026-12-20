#ifndef M713DLL_H
#define M713DLL_H

/*
 * m713 was written in C++. This port keeps it in C so that each function keeps its
 * fn_1_XXXX name: every method takes its object as an explicit first argument, vtables
 * and member-function pointers are plain data, `new T(...)` is fn_1_A4EC(sizeof) followed
 * by the constructor, and `delete p` is the deleting destructor called as dtor(p, 1).
 * Unlike m712 the base class has no virtuals: the vtable pointer sits at the end of each
 * derived object, and every object registers itself in lbl_1_bss_0.list.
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

/* GwPlayer[i] + 0x34 holds a 32-bit time in Mario Party 7. */
#define M713_GW_TIME(i) (*(s32 *)&GwPlayer[i].capsuleUseNum)

/* A virtual table: two words of RTTI data, then the virtual functions. */
typedef struct M713_VTBL_s {
    void *rtti; // 0x0
    void *rtti2; // 0x4
    void *func[2]; // 0x8, slot 0 is init or update
} M713_VTBL;

/* A pointer to member function as MWCC lays it out. vtblOfs -1 means not virtual. */
typedef struct M713_PTMF_s {
    s32 thisOfs; // 0x0
    s32 vtblOfs; // 0x4
    void *func; // 0x8
} M713_PTMF;

/* Base class: the OMOBJ (or nothing) and a registration in lbl_1_bss_0.list. */
typedef struct M713_BASE_s {
    OMOBJ *obj; // 0x0
} M713_BASE;

/* One camera path step (size 0x50, lbl_1_rodata_10). */
typedef struct M713_CAMSTEP_s {
    float time; // 0x0
    s32 type; // 0x4, 0 to 3: which interpolation
    HuVecF pos0; // 0x8
    HuVecF pos1; // 0x14
    HuVecF rot0; // 0x20
    HuVecF rot1; // 0x2C
    HuVecF posMid; // 0x38
    HuVecF rotMid; // 0x44
} M713_CAMSTEP;

/* The game object (size 0x68). */
typedef struct M713_GAME_s {
    M713_BASE base; // 0x0
    u8 pad4[4];
    ANIMDATA * anim[2]; // 0x8
    s16 bgmNo; // 0x10
    u8 pad12[2];
    s32 seNo; // 0x14
    u8 coopF; // 0x18, each player has their own timer
    u8 doneF[4]; // 0x19
    u8 pad1D;
    s16 order[4]; // 0x1E, players still in, in finishing order
    s16 orderNum; // 0x26
    s32 state; // 0x28
    s32 camTime; // 0x2C
    s32 camStep; // 0x30
    s32 unk34; // 0x34
    float cloudSpeed[10]; // 0x38
    u8 camF; // 0x60
    u8 pad61[3];
    M713_VTBL *vtbl; // 0x64
} M713_GAME; // size 0x68

/* One per player (size 0x160), made by fn_1_29B4. */
typedef struct M713_PLAYER_s {
    M713_BASE base; // 0x0
    u8 pad4[0x6C];
    s32 score; // 0x70
    u8 state; // 0x74, 1 when finished
    u8 pad75[0x2F];
    s16 rank; // 0xA4
    u8 doneF; // 0xA6
    u8 padA7[0x15];
    u8 comF; // 0xBC
    u8 padBD[0xA3];
} M713_PLAYER; // size 0x160

/* One of the five chimney objects (size 0x74), made by fn_1_6258. */
typedef struct M713_CHIMNEY_s {
    M713_BASE base; // 0x0
    u8 pad4[0x54];
    float smokeSpeed; // 0x58
    u8 pad5C[0x18];
} M713_CHIMNEY; // size 0x74

/* The collision manager (size 0xCC), sub4.c. */
typedef struct M713_COLMAN_s {
    void *col[50]; // 0x0
    s32 num; // 0xC8
} M713_COLMAN; // size 0xCC

typedef struct M713_WORK_s {
    M713_BASE *list[50]; // 0x0, every object made, deleted backwards by fn_1_42C
    s32 listNum; // 0xC8
    OMOBJMAN *objman; // 0xCC
    MGTIMER *timer; // 0xD0
    MGTIMER *playerTimer[4]; // 0xD4
    s16 scoreBox[4]; // 0xE4
    M713_GAME *game; // 0xEC
    M713_PLAYER *player[4]; // 0xF0
    M713_CHIMNEY *chimney[5]; // 0x100
    void *sub2Obj; // 0x114
    M713_COLMAN *colman; // 0x118
    u8 pad11C[4];
} M713_WORK; // size 0x120

extern M713_WORK lbl_1_bss_0;

/* main.c */
void ObjectSetup(void);
void fn_1_100(void);
void fn_1_144(s16 mode, s16 time);
void fn_1_164(s16 mode, s16 time);
void fn_1_168(s16 mode, s16 time);
void fn_1_16C(s16 mode, s16 time);
void fn_1_170(s16 mode, s16 time);
void fn_1_174(s16 mode, s16 time);
void fn_1_178(s16 mode, s16 time);
void fn_1_17C(s16 mode, s16 time);
void fn_1_180(s16 mode, s16 time);
void fn_1_31C(s16 mode, s16 time);
void fn_1_3EC(M713_BASE *obj);
void fn_1_42C(void);
s32 fn_1_49C(s32 no);
M713_BASE *fn_1_4F4(M713_BASE *this);
M713_BASE *fn_1_53C(M713_BASE *this, s16 del);
M713_GAME *fn_1_588(M713_GAME *this);
M713_GAME *fn_1_628(M713_GAME *this, s16 del);
void fn_1_6F4(M713_GAME *this);
void fn_1_1AC4(OMOBJ *obj);
void fn_1_1B00(M713_GAME *this);
void fn_1_2114(M713_GAME *this);
void fn_1_2754(M713_GAME *this);
void fn_1_2808(M713_GAME *this);

/* sub1.c */
M713_PLAYER *fn_1_29B4(M713_PLAYER *this, s32 no, s32 grpIdx, s16 comDif);
M713_PLAYER *fn_1_2ADC(M713_PLAYER *this, s16 del);

/* sub2.c */
M713_CHIMNEY *fn_1_6258(M713_CHIMNEY *this, s16 no, s16 *mdlId, s16 *mtnId, ANIMDATA * *anim, HuVecF *pos);
M713_CHIMNEY *fn_1_63F0(M713_CHIMNEY *this, s16 del);
void *fn_1_7534(void *this, s16 del);

/* sub3.c */
HuVecF fn_1_8E64(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_9080(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_92E4(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_9560(HuVecF start, HuVecF mid, HuVecF end, float t);
float fn_1_9A24(float x, float z);

/* sub4.c */
void *fn_1_A4EC(u32 size);
void fn_1_A54C(void *ptr);
void fn_1_ADBC(M713_COLMAN *this);

/* sub5.c */
void fn_1_B118(void);
void fn_1_B3C4(void);
void fn_1_B44C(s32 dataNum);
void fn_1_B53C(s32 type);
void fn_1_B694(void);
u8 fn_1_B6F8(void);
void fn_1_BAF8(void);
void fn_1_BDC8(HuVecF pos, HuVecF target);

#endif
