#ifndef M733DLL_H
#define M733DLL_H

#include "string.h"
#include "dolphin.h"
#include "humath.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/mg/colman.h"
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

/* A model the sub file creates: data number (or a model to link), layer and position. */
typedef struct M733_SUBMDL_s {
    s32 dataNum; // 0x0
    s32 linkNo; // 0x4, -1 to create from dataNum
    s32 layer; // 0x8
    HuVecF pos; // 0xC
} M733_SUBMDL;

/* One of the three arm pairs: two motion models and the two linked arm models. */
typedef struct M733_ARM_s {
    s16 motMdl[2]; // 0x0
    s16 linkMdl[2]; // 0x4
    s32 objNo; // 0x8, first arm object (index into the arm null names)
} M733_ARM;

/* One of the four fires: the model it sits on, its particle manager and particle model. */
typedef struct M733_FIRE_s {
    s16 mdlId; // 0x0
    s16 parMan; // 0x2
    s16 parMdl; // 0x4
} M733_FIRE;

typedef struct M733_SUBTYPE_s {
    s16 type; // 0x0
    u8 pad[0x16];
} M733_SUBTYPE;

/* The sub file's work (lbl_1_bss_88, size 0xBC). */
typedef struct M733_SUBWORK_s {
    s16 mdl[6]; // 0x0
    s16 mdlList[14]; // 0xC
    OMOBJ *armObj; // 0x28
    s32 armShowF; // 0x2C
    M733_ARM arm[3]; // 0x30
    M733_FIRE fire[4]; // 0x54
    ANIMDATA *fireAnim; // 0x6C
    OMOBJ *fireObj; // 0x70
    M733_SUBTYPE type[3]; // 0x74
} M733_SUBWORK;

extern M733_SUBWORK lbl_1_bss_88;

/* A player's motion list (lbl_1_bss_708, one per player). */
typedef struct M733_PLAYERMOT_s {
    s16 motId[6];
} M733_PLAYERMOT;

void fn_1_7458(OMOBJ *obj);
void fn_1_84E4(void);
void fn_1_8F18(void);
void fn_1_9974(void);
void fn_1_A3B8(void);
s32 fn_1_C3EC(s32 no);
s32 fn_1_C524(s32 no, s32 *nullNo, float *dist);
void fn_1_C138(s32 seNo, HuVecF *pos);
int fn_1_ADFC(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_B900(OMOBJ *obj);

void fn_1_CA64(OMOBJMAN *om, s32 *mdlList, s32 num, s16 *typeTbl);
void fn_1_CF38(OMOBJ *obj);
void fn_1_D124(OMOBJ *obj);
#endif
