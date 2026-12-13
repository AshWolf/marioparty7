#ifndef M744DLL_H
#define M744DLL_H

#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);
double atan2(double y, double x);
double atan(double x);
double acos(double x);
double fmod(double x, double y);
static inline float acosf(float x)
{
    return acos(x);
}
static inline double fabs(double x)
{
    return __fabs(x);
}
static inline float fabsf(float x)
{
    return fabs(x);
}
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
#include "game/mic.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"
#include "game/wipe.h"
#include "game/mg/actman.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
typedef s32 (*M744_TASKFUNC)(void *arg);
typedef struct M744_COL_s M744_COL;
typedef s32 (*M744_COLFUNC)(void *arg);
typedef void (*M744_HITFUNC)(M744_COL *self, M744_COL *other, float depth);
typedef struct M744_POOL_s M744_POOL;
typedef struct M744_POOLNODE_s M744_POOLNODE;
typedef void (*M744_CAMFUNC)(s32 no, s32 time, s32 maxTime, void *arg);
typedef s32 (*M744_POOLFUNC)(void *data);

typedef struct M744_EFFECT_s M744_EFFECT;
typedef struct M744_EFFECT3_s M744_EFFECT3;
typedef struct M744_TASK_s M744_TASK;
typedef struct M744_COL_s M744_COL;
typedef struct M744_CAMERA_s M744_CAMERA;
typedef struct M744_POOL_s M744_POOL;
typedef struct M744_POOLNODE_s M744_POOLNODE;


struct M744_EFFECT_s {
    s16 mdlId; // 0x0
    s16 on; // 0x2
    HuVecF pos; // 0x4
    HuVecF rot; // 0x10
    s16 unk1C; // 0x1C
    s16 unk1E; // 0x1E
}; // M744_EFFECT size 0x20

struct M744_EFFECT3_s {
    s16 mdlId; // 0x0
    s16 on; // 0x2
    s16 unk4; // 0x4
    s16 unk6; // 0x6
    HuVecF pos; // 0x8
    HuVecF rot; // 0x14
    s32 unk20; // 0x20
    u8 unk24[0x4];
    float unk28; // 0x28
}; // M744_EFFECT3 size 0x2C

struct M744_TASK_s {
    M744_TASK* prev; // 0x0
    M744_TASK* next; // 0x4
    M744_TASKFUNC func; // 0x8
    void* arg; // 0xC
    s32 id; // 0x10
}; // M744_TASK size 0x14

struct M744_COL_s {
    HuVecF* pos; // 0x0
    HuVecF prevPos; // 0x4
    HuVecF delta; // 0x10
    u8 unk1C[0xC];
    float radius; // 0x28
    u32 flag; // 0x2C
    s32 unk30; // 0x30
    void* arg; // 0x34
    M744_COLFUNC update; // 0x38
    M744_COLFUNC kill; // 0x3C
    M744_HITFUNC hit; // 0x40
    M744_COL* prev; // 0x44
    M744_COL* next; // 0x48
    s32 group; // 0x4C
}; // M744_COL size 0x50

struct M744_CAMERA_s {
    u32 flag; // 0x0
    s32 bit; // 0x4
    HuVecF pos; // 0x8
    HuVecF target; // 0x14
    HuVecF up; // 0x20
    float dist; // 0x2C
    float rotX; // 0x30
    float rotY; // 0x34
    s32 time; // 0x38
    s32 maxTime; // 0x3C
    M744_CAMFUNC func; // 0x40
    void* arg; // 0x44
}; // M744_CAMERA size 0x48

struct M744_POOL_s {
    M744_POOLNODE* nodes; // 0x0
    M744_POOLNODE* free; // 0x4
    M744_POOLNODE* head; // 0x8
    s32 num; // 0xC
}; // M744_POOL size 0x10

struct M744_POOLNODE_s {
    M744_POOL* pool; // 0x0
    M744_POOLNODE* prev; // 0x4
    M744_POOLNODE* next; // 0x8
    s32 id; // 0xC
    void* data; // 0x10
    M744_POOLFUNC func; // 0x14
}; // M744_POOLNODE size 0x18


typedef struct M744_PLAYER_s {
    s16 playerNo; // 0x0
    s16 charNo; // 0x2
    s16 team; // 0x4
    s16 unk6; // 0x6
    s16 unk8; // 0x8
    s16 unkA; // 0xA
    s16 unkC; // 0xC
    s16 unkE; // 0xE
    HuVecF pos; // 0x10
    HuVecF unk1C; // 0x1C
    HuVecF vel; // 0x28
    s16 mdlId; // 0x34
    s16 mot[6]; // 0x36
    s16 mode; // 0x42
    M744_EFFECT eff; // 0x44
    s16 comTimer; // 0x64
    s16 comMode; // 0x66
    s16 comMax; // 0x68
    s16 unk6A; // 0x6A
    HuVecF comVel; // 0x6C
    HuVecF comTarget; // 0x78
    M744_COL *comCol; // 0x84
    char hookName[0x40]; // 0x88
    char hookName2[0x40]; // 0xC8
    s16 effOn; // 0x108
} M744_PLAYER; // size 0x10C

typedef struct M744_TEAM_s {
    s16 no; // 0x0
    M744_PLAYER *player[2]; // 0x4
    s16 mdlId; // 0xC
    s16 mdlId2; // 0xE
    s16 mdlId3; // 0x10
    s16 unk12; // 0x12
    HuVecF pos; // 0x14
    HuVecF rot; // 0x20
    s16 score; // 0x2C
    s16 unk2E; // 0x2E
    M744_COL col[5]; // 0x30
    s16 unk1C0; // 0x1C0
    HuVecF colPos[5]; // 0x1C4
} M744_TEAM; // size 0x200

typedef struct M744_SCORE_s {
    s16 boxId; // 0x0
    s16 grpId; // 0x2
    M744_TEAM *team; // 0x4
    s16 disp; // 0x8
    s16 unkA; // 0xA
} M744_SCORE; // size 0xC

typedef struct M744_OBJ_s {
    s16 mdlId; // 0x0
    s16 mdlId2; // 0x2
    HuVecF pos; // 0x4
    HuVecF rot; // 0x10
    M744_COL col; // 0x1C
    s16 timer; // 0x6C
    s16 mode; // 0x6E
    float maxTime; // 0x70
    float depth; // 0x74
    s32 team; // 0x78
    s32 dead; // 0x7C
    s16 value; // 0x80
    s16 unk82; // 0x82
    HuVecF start; // 0x84
    HuVecF end; // 0x90
} M744_OBJ; // size 0x9C

typedef struct M744_SPARK_s {
    HuVecF pos; // 0x0
    s16 mdlId; // 0xC
    s16 unkE; // 0xE
    s16 unk10; // 0x10
    s16 unk12; // 0x12
    s32 unk14; // 0x14
} M744_SPARK; // size 0x18

typedef struct M744_WORK_s {
    s16 mdlId[18]; // 0x0
    s16 mot[1]; // 0x24
    s16 unk26; // 0x26
    ANIMDATA *anim[6]; // 0x28
    s16 seqMode[8]; // 0x40
    M744_PLAYER *player[4]; // 0x50
    M744_TEAM team[2]; // 0x60
    M744_POOL pool[3]; // 0x460
    s32 timer; // 0x490
    s16 unk494; // 0x494
    s16 order[4]; // 0x496
    u8 unk49E[0x24]; // 0x49E
    s16 unk4C2; // 0x4C2
    M744_EFFECT eff[6]; // 0x4C4
    M744_SCORE score[2]; // 0x584
    s32 scoreOn; // 0x59C
    s32 unk5A0; // 0x5A0
    s32 unk5A4; // 0x5A4
    float unk5A8; // 0x5A8
    s32 task[2]; // 0x5AC
    M744_POOL pool2; // 0x5B4
    s16 mdlId2; // 0x5C4
    s16 unk5C6; // 0x5C6
    s16 unk5C8; // 0x5C8
    float unk5CC; // 0x5CC
    M744_EFFECT3 eff3[3]; // 0x5D0
    M744_POOL pool3; // 0x654
} M744_WORK; // size 0x664

float fn_1_A89C(s32 a, s32 b);
float fn_1_A8F4(s32 a, s32 b);
float fn_1_A9A4(s32 a, s32 b);
float fn_1_AA44(s32 a, s32 b);
s16 fn_1_C89C(M744_EFFECT *eff, ANIMDATA *anim);
void fn_1_CAA0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
s16 fn_1_CE68(M744_EFFECT *eff);
void fn_1_CE70(M744_EFFECT *eff, s16 on);
void fn_1_CE78(M744_EFFECT *eff, ANIMDATA *anim);
void fn_1_D04C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_D250(M744_EFFECT *eff, HuVecF *pos, HuVecF *vel);
s16 fn_1_D4D0(M744_EFFECT3 *eff, ANIMDATA *anim);
void fn_1_D6F0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
#define M744_RAND() ((s32)frandmod(10001) / 10000.0f)
s16 fn_1_DD50(M744_EFFECT3 *eff);
void fn_1_DD58(M744_EFFECT3 *eff, s16 on);
s32 fn_1_C450(M744_TASK *task);
s32 fn_1_C494(void);
void fn_1_C4E4(s32 num);
s32 fn_1_C5E0(M744_TASKFUNC func, void *arg);
void fn_1_C69C(s32 id);
void fn_1_C6E4(M744_TASK *task);
void fn_1_C774(void);
void fn_1_C870(void);
void fn_1_AC58(void);
void fn_1_AC7C(void);
void fn_1_AFB8(M744_COL *col, void *arg, M744_COLFUNC update, M744_COLFUNC kill, M744_HITFUNC hit, HuVecF *pos);
void fn_1_B078(M744_COL *col);
void fn_1_B0C0(M744_COL *col, float radius, s32 unk30);
s32 fn_1_B0CC(M744_COL *col);
M744_COL *fn_1_B110(void);
M744_COL *fn_1_B138(void);
void fn_1_B164(M744_COL *col, s32 group);
void fn_1_9F00(float *time, HuVecF *pos, HuVecF *param, s32 num);
HuVecF fn_1_A52C(float t, float *time, HuVecF *pos, HuVecF *param, s32 num);
HuVecF fn_1_A824(float t, HuVecF *a, HuVecF *b);
HuVecF fn_1_AB04(float t, HuVecF *a, HuVecF *b, float tMid, float yMid);
void fn_1_B16C(OMOBJMAN *objman, s32 prio);
s32 fn_1_B1F4(s32 no, HuVecF *pos, HuVecF *target);
void fn_1_B36C(s32 no, HuVecF pos);
void fn_1_B3D4(s32 no, float x, float y, float z);
HuVecF fn_1_B45C(s32 no);
void fn_1_B488(s32 no, HuVecF target);
void fn_1_B4F0(s32 no, float x, float y, float z);
HuVecF fn_1_B578(s32 no);
void fn_1_B5A4(s32 no);
void fn_1_B72C(s32 no);
void fn_1_BA08(s32 no);
void fn_1_BAF8(s32 no, u32 flag);
void fn_1_BB18(s32 no, u32 flag);
void fn_1_BB38(OMOBJ *obj);
float fn_1_BE8C(s32 no);
void fn_1_BEA4(s32 no, float dist);
float fn_1_BED8(s32 no);
void fn_1_BEF0(s32 no, float rotX);
float fn_1_BF24(s32 no);
void fn_1_BF3C(s32 no, float rotY);
void fn_1_BF70(s32 no, float fov, float near, float far, float aspect);
s32 fn_1_BFD4(s32 no);
void fn_1_BFFC(s32 no, s32 maxTime, M744_CAMFUNC func, void *arg);
s32 fn_1_C040(s32 no);
void fn_1_C064(M744_POOL *pool, s32 num, s32 size);
s32 fn_1_C148(M744_POOL *pool);
void fn_1_C1A8(M744_POOL *pool, s32 id);
void fn_1_C1F4(M744_POOLNODE *node);
void *fn_1_C25C(M744_POOL *pool, s32 id);
s32 fn_1_C280(M744_POOL *pool, s32 id);
s32 fn_1_C2C0(M744_POOL *pool);
void fn_1_C2FC(M744_POOL *pool);
void fn_1_C364(M744_POOL *pool);
void fn_1_C434(M744_POOL *pool, s32 id, M744_POOLFUNC func);

#endif
