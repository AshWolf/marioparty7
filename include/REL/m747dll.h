#ifndef M747DLL_H
#define M747DLL_H

/*
 * m747 was written in C++ (same framework as m712). This port keeps it in C so that each
 * function keeps its fn_1_XXXX name: every method takes its object as an explicit first
 * argument, vtables and member-function pointers are plain data, `new T(...)` is
 * fn_1_40F4(sizeof) followed by the constructor, and `delete p` is the deleting destructor
 * called as dtor(p, 1).
 */

#include "string.h"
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
#include "game/mg/actman.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"

/* A virtual table: two words of RTTI data, then the virtual functions. */
typedef struct M747_VTBL_s {
    void *rtti; // 0x0
    void *rtti2; // 0x4
    void *func[1]; // 0x8, slot 0 is the per-frame update
} M747_VTBL;

/* A pointer to member function as MWCC lays it out. vtblOfs -1 means not virtual. */
typedef struct M747_PTMF_s {
    s32 thisOfs; // 0x0
    s32 vtblOfs; // 0x4
    void *func; // 0x8
} M747_PTMF;

/* Base class of every scene object: owns one OMOBJ and frees its models. */
typedef struct M747_BASE_s {
    OMOBJ *obj; // 0x0
    M747_VTBL *vtbl; // 0x4
    s16 prio; // 0x8
    u16 mdlNum; // 0xA
    u16 mtnNum; // 0xC
    u8 padE[2];
} M747_BASE; // size 0x10

/* Base class of a draw hook: a hook model whose hookData points back at the object. */
typedef struct M747_HOOK_s {
    M747_VTBL *vtbl; // 0x0, slot 0 draws (this, mtx)
    HU3D_MODEL *model; // 0x4
    s16 mdlId; // 0x8
    u8 padA[2];
} M747_HOOK; // size 0xC

/* The stage model table in .rodata (one entry per stage model). */
typedef struct M747_STAGEMDL_s {
    u32 dataNum; // 0x0
    s32 layer; // 0x4, -1 keeps the default
    u8 shadowMapF; // 0x8
    u8 shadowF; // 0x9
    u8 padA[2];
    u32 attr; // 0xC
    HuVecF pos; // 0x10
    char **objList; // 0x1C, shadow map objects (NULL: the whole model)
} M747_STAGEMDL; // size 0x20

/* The stage motion table in .rodata. */
typedef struct M747_STAGEMOT_s {
    u32 dataNum; // 0x0
    s16 mdlNo; // 0x4, the stage model it plays on
    u8 setF; // 0x6, start it at once
    u8 pad7;
} M747_STAGEMOT; // size 0x8

/* One of the 15 spectators on the stands. */
typedef struct M747_SPOT_s {
    s16 mdlId; // 0x0
    u8 showF; // 0x2
    u8 pad3;
    s16 mode; // 0x4
    u8 pad6[2];
    float time; // 0x8, delay before it shows up
    float wait; // 0xC, delay before it cheers
} M747_SPOT; // size 0x10

/* The game object (size 0x128). */
typedef struct M747_GAME_s {
    M747_BASE base; // 0x0
    s16 bgmNo; // 0x10
    u8 pad12[2];
    s32 seNo; // 0x14
    s16 winner; // 0x18
    u8 pad1A[0xA];
    s32 state; // 0x24
    s32 camState; // 0x28
    u8 pad2C[8];
    u8 introF; // 0x34, the intro camera has finished
    u8 decideF; // 0x35, a team has more balls on the other side
    u8 startF; // 0x36
    u8 pad37;
    M747_SPOT spot[15]; // 0x38
} M747_GAME; // size 0x128

/* The camera's motion, quake and sway state. */
typedef struct M747_CAM_s {
    s16 mdlId[16]; // 0x0, camera model per loaded motion
    s16 motNo; // 0x20, playing motion (-1 none)
    u8 motF; // 0x22
    u8 pad23;
    s16 mode; // 0x24, 0 free, 1 quake, 2 sway
    u8 pad26[2];
    s32 quakeTime; // 0x28
    float quakePower; // 0x2C
    float quakeSpeed; // 0x30
    float quakeScale; // 0x34
    float swayAngle; // 0x38
    u8 stopF; // 0x3C
    u8 pad3D[3];
    HuVecF pos; // 0x40
    HuVecF target; // 0x4C
    HuVecF basePos; // 0x58
    HuVecF baseTarget; // 0x64
} M747_CAM; // size 0x70

typedef struct M747_CAMWORK_s {
    s16 motId[16]; // 0x0
    s16 motNum; // 0x20
    u8 pad22[2];
    M747_CAM cam[1]; // 0x24
    u8 pad94[4];
} M747_CAMWORK; // size 0x98

/* A collision body registered with the collision manager (fn_1_6E38). */
typedef struct M747_COLOBJ_s {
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
} M747_COLOBJ; // size 0x50

/* The part of a collision body after its flags (copied as one block). */
typedef struct M747_COLSHAPE_s {
    HuVecF pos; // 0x0
    HuVecF end; // 0xC
    u8 pad18[0x2C];
} M747_COLSHAPE; // size 0x44

/* The collision manager (size 0x7C). */
typedef struct M747_COLMAN_s {
    M747_COLOBJ *obj[30]; // 0x0
    u8 pad78[4];
} M747_COLMAN;

/* A body that walls push back (see fn_1_7710). */
typedef struct M747_WALLOBJ_s {
    u8 active; // 0x0
    u8 pad1;
    s16 seg; // 0x2, wall segment touched this frame (-1 none)
    s16 prevSeg; // 0x4
    u8 pad6[2];
    HuVecF *pos; // 0x8
    HuVecF push; // 0xC
    float radius; // 0x18
} M747_WALLOBJ;

typedef struct M747_WALLSEG_s {
    HuVecF *pt; // 0x0, the segment's two points
    HuVecF dir; // 0x4
    float lenSq; // 0x10
} M747_WALLSEG; // size 0x14

/* A closed wall outline (size 0x1D0). */
typedef struct M747_WALL_s {
    HuVecF *pt; // 0x0
    s32 num; // 0x4
    M747_WALLSEG seg[20]; // 0x8
    HuVecF center; // 0x198
    M747_WALLOBJ *obj[10]; // 0x1A4
    u8 pad1CC[4];
} M747_WALL; // size 0x1D0

/* The player's own state (0x1C..0x130 of M747_PLAYER). */
typedef struct M747_PLAYERA_s {
    MGPLAYER *mgPlayer; // 0x1C
    s32 playerNo; // 0x20
    s32 camNo; // 0x24, team (0 left, 1 right)
    s32 padNo; // 0x28
    s32 charNo; // 0x2C
    u8 pad30[4];
    float stkX; // 0x34
    float stkY; // 0x38
    u16 btnDown; // 0x3C
    u16 btn; // 0x3E
    s16 mdlId; // 0x40
    s16 hookMdl; // 0x42, the item held in the right hand
    s16 lightId; // 0x44
    u8 pad46[2];
    s32 modeAttr; // 0x48
    s32 mode; // 0x4C, MGPLAYER mode
    HuVecF pos; // 0x50
    HuVecF prevPos; // 0x5C
    u8 pad68[0xC];
    HuVecF smokePos; // 0x74
    u8 pad80[4];
    s16 state; // 0x84
    u8 pad86[2];
    s32 time; // 0x88
    s32 time2; // 0x8C
    u8 pad90[8];
    float rotY; // 0x98
    u8 pad9C[0xC];
    float motSpeed; // 0xA8
    u32 motId[5]; // 0xAC
    u32 curMot; // 0xC0
    M747_WALLOBJ wall; // 0xC4
    M747_COLOBJ col; // 0xE0
} M747_PLAYERA; // size 0x114

/* The computer player's state (0x130..0x168 of M747_PLAYER). */
typedef struct M747_PLAYERB_s {
    u8 comF; // 0x130
    u8 pad131;
    s16 comDif; // 0x132
    float stkX; // 0x134
    float stkY; // 0x138
    u16 btnDown; // 0x13C
    u16 btn; // 0x13E
    float angle; // 0x140
    u8 targetF; // 0x144
    u8 pad145[3];
    s32 targetNo; // 0x148, ball to go for
    HuVecF target; // 0x14C
    float dist; // 0x158
    float wait; // 0x15C
    s32 num; // 0x160, balls on its own side
    s32 timer; // 0x164
} M747_PLAYERB; // size 0x38

/* One per team (size 0x168), made by fn_1_8124. */
typedef struct M747_PLAYER_s {
    M747_BASE base; // 0x0
    M747_PTMF state; // 0x10
    M747_PLAYERA a; // 0x1C
    M747_PLAYERB b; // 0x130
} M747_PLAYER; // size 0x168

/* A ball's own state (0x1C..0xEC of M747_BALL). */
typedef struct M747_BALLA_s {
    MGACTOR *actor; // 0x1C
    s16 no; // 0x20
    s16 mdl[1]; // 0x22, the model linked for display and for the actor
    s16 mdlId[2]; // 0x24, display model and actor model
    s16 mode; // 0x28
    u8 pad2A[2];
    HuVecF pos; // 0x2C
    HuVecF prevPos; // 0x38
    HuVecF vel; // 0x44
    HuVecF prevVel; // 0x50
    u8 pad5C[4];
    Quaternion quat; // 0x60
    u8 pad70[4];
    s16 unk74; // 0x74
    u8 unk76; // 0x76
    u8 fallF; // 0x77
    s16 colNo; // 0x78
    u8 pad7A[2];
    M747_COLOBJ col; // 0x7C
    s16 wallNo; // 0xCC
    u8 padCE[2];
    M747_WALLOBJ wall; // 0xD0
} M747_BALLA; // size 0xD0

/* One of the eight balls on the court (size 0xEC), made by fn_1_C238. */
typedef struct M747_BALL_s {
    M747_BASE base; // 0x0
    M747_PTMF state; // 0x10
    M747_BALLA a; // 0x1C
} M747_BALL; // size 0xEC

typedef struct M747_WORK_s {
    OMOBJMAN *objman; // 0x0
    M747_GAME *game; // 0x4
    M747_COLMAN *colman; // 0x8
    M747_WALL *wall[3]; // 0xC
    M747_PLAYER *player[2]; // 0x18
    M747_BALL *ball[8]; // 0x20
} M747_WORK; // size 0x40

extern M747_WORK lbl_1_bss_0;
extern float lbl_1_bss_40[2];
extern M747_CAMWORK lbl_1_bss_48;
extern float lbl_1_bss_E0;
extern M747_VTBL lbl_1_data_E4;
extern M747_VTBL lbl_1_data_1D4;
extern M747_VTBL lbl_1_data_24C;
extern u32 lbl_1_data_F0[4];
extern float lbl_1_data_100[2];

u8 fn_1_6D08(M747_COLOBJ *a, M747_COLOBJ *b);
u8 fn_1_6DE4(M747_COLOBJ *a, M747_COLOBJ *b);
u8 fn_1_6EA0(M747_COLOBJ *a, M747_COLOBJ *b);
u8 fn_1_6F48(HuVecF *pos, M747_COLOBJ *c);
u8 fn_1_6FC4(M747_COLOBJ *a, M747_COLOBJ *b);
M747_COLMAN *fn_1_73E4(M747_COLMAN *this);
s16 fn_1_7420(M747_COLMAN *this, M747_COLOBJ *obj);
void fn_1_7474(M747_COLMAN *this, s16 no);
void fn_1_74A4(M747_COLMAN *this);
M747_WALL *fn_1_793C(M747_WALL *this);
M747_WALL *fn_1_7978(M747_WALL *this, s16 del);
void fn_1_79C4(M747_WALL *this, HuVecF *pt, s32 num);
s16 fn_1_7B54(M747_WALL *this, M747_WALLOBJ *obj);
void fn_1_7BB4(M747_WALL *this, s16 no);
void fn_1_7BE8(M747_WALL *this);
void fn_1_7CBC(M747_WALL *this, s32 objNo, s32 segNo);
s32 fn_1_EE44(void *ptmf);
void fn_1_41E0(void);
void fn_1_4540(s32 camNo);
void fn_1_46D8(void);
void fn_1_4780(s32 camNo);
void fn_1_4800(s32 dataNum);
void fn_1_4910(s16 no, s32 camNo);
void fn_1_49B8(s16 no, s32 camNo);
void fn_1_4A60(s32 camNo);
u8 fn_1_4ACC(s32 camNo);
void fn_1_4B64(s32 time, float power, s32 camNo);
void fn_1_4C74(s32 camNo);
void fn_1_4F14(s32 camNo);
void fn_1_4FC0(s32 camNo);
void fn_1_51A4(HuVecF *pos, HuVecF *target, s32 camNo);
inline void fn_1_5238(s32 camNo);
inline HuVecF fn_1_569C(HuVecF pos, HuVecF target);
void fn_1_5758(HuVecF pos, HuVecF target, s32 camNo);
void fn_1_5CE0(OMOBJ *obj);
void fn_1_5D20(s32 camNo);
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
M747_BASE *fn_1_288(M747_BASE *this, s16 prio, u16 mdlNum, u16 mtnNum);
M747_BASE *fn_1_340(M747_BASE *this, s16 del);
void fn_1_3EC(OMOBJ *obj);
M747_GAME *fn_1_434(M747_GAME *this);
M747_GAME *fn_1_518(M747_GAME *this, s16 del);
void fn_1_604(M747_GAME *this);
void fn_1_B60(M747_GAME *this);
void fn_1_11F4(M747_GAME *this);
void fn_1_1458(M747_GAME *this);
void fn_1_154C(M747_GAME *this);
void fn_1_15D0(M747_GAME *this);
float fn_1_1B68(float start, float end, s32 time, s32 maxTime);
float fn_1_1BCC(float start, float end, s32 time, s32 maxTime);
float fn_1_1C48(float start, float end, s32 time, s32 maxTime);
float fn_1_1CCC(float start, float mid, float end, float t);
float fn_1_1D30(float pos, float *speed);
HuVecF fn_1_1D84(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_1FA0(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_2204(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_2480(HuVecF start, HuVecF mid, HuVecF end, float t);
void fn_1_26F4(HuVecF *in, HuVecF *out);
void fn_1_28A4(float *angle);
void fn_1_2944(HuVecF *angle);
float fn_1_2B1C(float x, float z);
void fn_1_2C50(float *x, float *z, float max);
void fn_1_2DF8(s32 *x, s32 *z, float max);
void fn_1_3048(float *x, float *z, float max, float speed);
void fn_1_3224(HuVecF *pos, s32 cameraBit);
void fn_1_34BC(s32 seNo, HuVecF pos, float volMin, float volMax, float panMin, float panMax, s32 cameraBit);
void fn_1_3850(s32 seNo, HuVecF pos, s32 vol, float panMin, float panMax, s32 cameraBit);
void fn_1_3B24(s32 seNo, HuVecF pos, float volMin, float volMax, float panMin, float panMax, s32 cameraBit);
float fn_1_3EC8(HuVecF pos, s32 cameraBit);
void *fn_1_40F4(u32 size);
void *fn_1_4124(u32 size);
void fn_1_4154(void *p);
void fn_1_417C(void *p);
void fn_1_41A4(void);
M747_PLAYER *fn_1_8124(M747_PLAYER *this, s32 no, s32 camNo);
M747_PLAYERA *fn_1_81F0(M747_PLAYERA *this, s16 del);
M747_PLAYER *fn_1_8248(M747_PLAYER *this, s16 del);
void fn_1_82E0(M747_PLAYER *this);
void fn_1_8788(M747_PLAYER *this, u32 motNo, u8 forceF, u8 noLoopF, float shift);
void fn_1_8840(M747_PLAYER *this);
void fn_1_88C8(M747_PLAYER *this);
void fn_1_89B8(M747_PLAYER *this);
void fn_1_8A68(M747_PLAYER *this);
void fn_1_8E8C(M747_PLAYER *this);
void fn_1_8FF4(M747_PLAYER *this);
void fn_1_9190(M747_PLAYER *this);
void fn_1_91D8(M747_PLAYER *this);
void fn_1_9904(M747_PLAYER *this);
void fn_1_9E28(M747_PLAYER *this);
void fn_1_9E2C(M747_PLAYER *this);
void fn_1_A17C(M747_PLAYER *this);
void fn_1_A180(M747_PLAYER *this);
s32 fn_1_AA08(void);
void fn_1_AA10(M747_PLAYER *this);
void fn_1_AAAC(M747_PLAYER *this);
void fn_1_AFCC(M747_PLAYER *this);
void fn_1_B000(M747_PLAYER *this);
void fn_1_B22C(M747_PLAYER *this);
void fn_1_B4E8(M747_PLAYER *this);
void fn_1_BA8C(M747_PLAYER *this);
void fn_1_BAB0(MGPLAYER *player);
void fn_1_BCA0(MGPLAYER *player);
void fn_1_BDFC(MGPLAYER *player);
void fn_1_BF6C(MGPLAYER *player);
void fn_1_C130(void);
M747_COLOBJ *fn_1_C16C(M747_COLOBJ *this, s16 del);
M747_COLOBJ fn_1_C1B8(M747_BALL *this);
M747_BALL *fn_1_C238(M747_BALL *this, s16 no, s16 *mdl, HuVecF *pos);
M747_BALLA *fn_1_C330(M747_BALLA *this, s16 del);
M747_BALL *fn_1_C388(M747_BALL *this, s16 del);
void fn_1_C47C(M747_BALL *this);
void fn_1_C70C(M747_BALL *this, HuVecF pos, HuVecF vel);
void fn_1_C7F8(M747_BALL *this);
void fn_1_C838(M747_BALL *this);
void fn_1_CAC8(M747_BALL *this);
void fn_1_CB30(M747_BALL *this);
void fn_1_CF08(M747_BALL *this);
void fn_1_D1EC(M747_BALL *this);
void fn_1_D70C(M747_BALL *this);
void fn_1_DA88(M747_BALL *this);
void fn_1_DA8C(M747_BALL *this);
void fn_1_DF08(M747_BALL *this, s32 no);
void fn_1_E61C(M747_BALL *this, s32 no);
void fn_1_E9DC(M747_BALL *this);
#endif
