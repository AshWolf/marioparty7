#ifndef M789DLL_H
#define M789DLL_H

#include "string.h"
#include "dolphin.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/mg/seqman.h"

typedef struct M789_CAMERA_s {
    s32 bit;
    float fov;
    float near;
    float far;
    float aspect;
    float vpX;
    float vpY;
    float vpW;
    float vpH;
    float vpNear;
    float vpFar;
    HuVecF center;
    HuVecF rot;
    float zoom;
} M789_CAMERA;

typedef struct M789_CAMERA_WORK_s {
    M789_CAMERA *cam;
    s16 unk4;
    s16 unk6;
} M789_CAMERA_WORK;

typedef struct M789_CAMERA_POS_s {
    HuVecF pos;
    HuVecF up;
    HuVecF target;
} M789_CAMERA_POS;

extern OMOBJMAN *lbl_1_bss_54;
extern OMOBJ *lbl_1_bss_258;

extern OM_CAMERA_VIEW lbl_1_data_838[5];
extern M789_CAMERA_POS lbl_1_data_8C4[5];

#endif
