#ifndef _REL_M773DLL_H
#define _REL_M773DLL_H

#include "math.h"
#include "string.h"
#include "dolphin.h"
#include "game/object.h"
#include "game/hu3d.h"
#include "game/data.h"
#include "game/memory.h"
#include "game/sprite.h"
#include "game/frand.h"

/* Random value in [0, 1) and in [-1, 1) */
#define M773_RANDF() ((1.0 / 65536) * (float)(s32)(u16)frand())
#define M773_RANDS() ((1.0 / 32768) * (float)((u16)frand() - 32768))

typedef struct M773Line_s {
    s32 active;
    HuVecF start;
    HuVecF end;
} M773_LINE;

/* d.c */
s32 fn_1_915C(s16 no);
void fn_1_91FC(s16 no, HuVecF *pos);

/* effect.c */
void fn_1_C158(OMOBJMAN *objman);
void fn_1_C210(void);
void fn_1_C214(OMOBJ *obj);
void fn_1_C218(OMOBJ *obj);
void fn_1_C320(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_C49C(OMOBJ *obj);
void fn_1_C5A4(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_C804(OMOBJ *obj);
void fn_1_C8A4(HU3D_MODEL *model, Mtx *mtx);
void fn_1_CAF4(HuVecF *pos, HuVecF *vel);
void fn_1_CBB4(s32 num, float radius, HuVecF *center);
void fn_1_CEC0(s32 parManId, s32 colorNo, s32 time);
void fn_1_CFC0(s32 parManId);
void fn_1_D0D8(M773_LINE *line);

#endif
