#ifndef M791DLL_H
#define M791DLL_H

/* Only main.c's object has math.h's sqrtf constants (0.5, 3.0) in .rodata, so the other
   files were built without math.h: they skip it and declare the little they use. */
#ifndef M791DLL_MAIN
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);
double atan2(double y, double x);
double sqrt(double x);
#endif

#include "string.h"
#include "dolphin.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "game/mg/actman.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"

typedef struct M791_MAIN_s {
    u8 unk0[4];
    s16 streamNo; // 0x04
} M791_MAIN;

extern OMOBJ *lbl_1_bss_70;
extern OMOBJ *lbl_1_bss_68;
extern OMOBJ *lbl_1_bss_48[8];
extern OMOBJ *lbl_1_bss_28[8];
extern OMOBJ *lbl_1_bss_8[8];
extern OMOBJMAN *lbl_1_bss_0;

void fn_1_2CC(s32 no);
void fn_1_3A9C(s32 no);
void fn_1_6D8C(s32 no);
void fn_1_7310(void);
void fn_1_73BC(void);
void fn_1_7C88(void);

#endif
