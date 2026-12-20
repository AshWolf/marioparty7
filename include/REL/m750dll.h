#ifndef M750DLL_H
#define M750DLL_H

/*
 * m750 (a card game) was written in C++ (same framework as m712, m747 and m754). This port keeps it in C so that each
 * function keeps its fn_1_XXXX name: every method takes its object as an explicit first
 * argument, vtables and member-function pointers are plain data, `new T(...)` is
 * fn_1_4DF8(sizeof) followed by the constructor, and `delete p` is the deleting destructor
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
typedef struct M750_VTBL_s {
    void *rtti; // 0x0
    void *rtti2; // 0x4
    void *func[1]; // 0x8, slot 0 is the per-frame update
} M750_VTBL;

/* A pointer to member function as MWCC lays it out. vtblOfs -1 means not virtual. */
typedef struct M750_PTMF_s {
    s32 thisOfs; // 0x0
    s32 vtblOfs; // 0x4
    void *func; // 0x8
} M750_PTMF;

/* Base class of every scene object: owns one OMOBJ and frees its models. */
typedef struct M750_BASE_s {
    OMOBJ *obj; // 0x0
    M750_VTBL *vtbl; // 0x4
    s16 prio; // 0x8
    u16 mdlNum; // 0xA
    u16 mtnNum; // 0xC
    u8 padE[2];
} M750_BASE; // size 0x10

/* Base class of a draw hook: a hook model whose hookData points back at the object. */
typedef struct M750_HOOK_s {
    M750_VTBL *vtbl; // 0x0, slot 0 draws (this, mtx)
    HU3D_MODEL *model; // 0x4
    s16 mdlId; // 0x8
    u8 padA[2];
} M750_HOOK; // size 0xC

/* The stage model table in .rodata (one entry per stage model). */
typedef struct M750_STAGEMDL_s {
    u32 dataNum; // 0x0
    s32 layer; // 0x4, -1 keeps the default
    u8 shadowMapF; // 0x8
    u8 shadowF; // 0x9
    u8 padA[2];
    u32 attr; // 0xC
    HuVecF pos; // 0x10
    HuVecF rot; // 0x1C
    char **objList; // 0x28, shadow map objects (NULL: the whole model)
} M750_STAGEMDL; // size 0x2C

/* A stage motion in .rodata: loaded onto stage model mdlNo, and played if setF. */
typedef struct M750_STAGEMOT_s {
    u32 dataNum; // 0x0
    s16 mdlNo; // 0x4
    u8 setF; // 0x6
    u8 pad7;
} M750_STAGEMOT; // size 0x8

/* One camera's motion, quake, sway and move state (one camera). */
typedef struct M750_CAM_s {
    s16 mdlId[16]; // 0x0, camera model per loaded motion
    s16 motNo; // 0x20, playing motion (-1 none)
    u8 motF; // 0x22
    u8 pad23;
    s16 mode; // 0x24, 0 free, 1 quake, 2 sway, 3 move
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
    HuVecF posVel; // 0x58
    HuVecF targetVel; // 0x64
    HuVecF basePos; // 0x70
    HuVecF baseTarget; // 0x7C
} M750_CAM; // size 0x88

typedef struct M750_CAMWORK_s {
    s16 motId[16]; // 0x0
    s16 motNum; // 0x20
    u8 pad22[2];
    M750_CAM cam[1]; // 0x24
    u8 padAC[4];
} M750_CAMWORK; // size 0xB0

/* The game object: deals the turns, keeps the score and runs the camera. */
typedef struct M750_GAME_s {
    M750_BASE base; // 0x0
    ANIMDATA *anim[3]; // 0x10
    s16 bgmNo; // 0x1C
    s16 round; // 0x1E, 0 to 2
    s16 score[4]; // 0x20, per player
    s16 order[4]; // 0x28, turn order of the round
    s16 orderNo; // 0x30, index into order
    s16 turn; // 0x32, player whose turn it is
    s16 prevTurn; // 0x34, 4 is the middle of the table
    u8 winF[4]; // 0x36
    u8 pad3A[2];
    s32 state; // 0x3C
    s32 time; // 0x40
    s32 time2; // 0x44
    s32 unk48; // 0x48
    u8 endF; // 0x4C
    u8 startF; // 0x4D
    u8 pad4E[2];
} M750_GAME; // size 0x50

/* One direction's key repeat. */
typedef struct M750_REPEAT_s {
    s16 mode; // 0x0
    u16 time; // 0x2
} M750_REPEAT;

/* A player (fn_1_7D90). */
typedef struct M750_PLAYERA_s {
    s16 playerNo; // 0x1C
    s16 seatNo; // 0x1E
    s16 padNo; // 0x20
    s16 charNo; // 0x22
    s16 mdlId; // 0x24
    s16 chairMdl; // 0x26
    s16 motId[5]; // 0x28
    s16 curMot; // 0x32
    s16 lightId; // 0x34
    u8 pad36[2];
    float stkX; // 0x38
    float stkY; // 0x3C
    u16 btnDown; // 0x40
    u16 btn; // 0x42
    u16 dir; // 0x44, 1 left, 2 right
    u16 prevDir; // 0x46
    u16 dirDown; // 0x48
    u16 dirRepeat; // 0x4A
    M750_REPEAT rep[2]; // 0x4C
    HuVecF pos; // 0x54
    HuVecF chairPos; // 0x60
    float rotY; // 0x6C
    s16 nameNo; // 0x70, which set of seat objects
    s16 mode; // 0x72
} M750_PLAYERA; // 0x1C..0x74

/* The computer's side of a player. */
typedef struct M750_PLAYERB_s {
    u8 comF; // 0x74
    u8 pad75;
    s16 comDif; // 0x76
    float stkX; // 0x78
    float stkY; // 0x7C
    u16 btnDown; // 0x80
    u16 btn; // 0x82
    s32 comState; // 0x84
    s32 target; // 0x88, card number it aims at
    s32 targetIdx; // 0x8C, where that card is on the table
    float stk; // 0x90
    float wait; // 0x94
    float waitBase; // 0x98
} M750_PLAYERB; // 0x74..0x9C

typedef struct M750_PLAYER_s {
    M750_BASE base; // 0x0
    M750_PTMF state; // 0x10
    M750_PLAYERA a; // 0x1C
    M750_PLAYERB b; // 0x74
} M750_PLAYER; // size 0x9C

/* The card dealer (fn_1_9630). */
typedef struct M750_DECK_s {
    M750_BASE base; // 0x0
    M750_PTMF state; // 0x10
    s16 mdlId; // 0x1C
    s16 mtnId[4]; // 0x1E
    s16 curMot; // 0x26
    s16 mode; // 0x28
    u8 pad2A[2];
} M750_DECK; // size 0x2C

/* A deal layout in .rodata. */
typedef struct M750_LAYOUT_s {
    u8 ringF; // 0x0, the cards fly in on a ring (else from a pile)
    u8 pad1[3];
    float radius; // 0x4, ring radius at the end
    float dealRadius; // 0x8, ring radius at the start
    float z; // 0xC
    float scale; // 0x10, card scale at the start
    float y; // 0x14, height at the start
    float turn; // 0x18, how far the ring turns
    u8 sparkF[4]; // 0x1C, corners that sparkle
    float sparkStart; // 0x20
    float sparkEnd; // 0x24
} M750_LAYOUT; // size 0x28

/* A card on the table. */
typedef struct M750_CARD_s {
    s16 mdlId; // 0x0
    u8 active; // 0x2
    u8 openF; // 0x3, fanned out
    s16 no; // 0x4, 0 to 12
    s16 slot; // 0x6, place on the table
    HuVecF pos; // 0x8
    HuVecF basePos; // 0x14
    HuVecF frontPos; // 0x20
    HuVecF handPos; // 0x2C
    HuVecF rot; // 0x38
    Mtx mtx; // 0x44
    u8 pad74[4];
    s32 wait; // 0x78
} M750_CARD; // size 0x7C

/* The card table (fn_1_A6F0): the cards in play and the score of the turn. */
typedef struct M750_TABLE_s {
    M750_BASE base; // 0x0
    M750_PTMF state; // 0x10
    s16 mode; // 0x1C, 0 idle, 1 fan out, 2 pick, 3 picked, 4 reveal, 5 gather, 6 turn
    s16 step; // 0x1E
    s16 turn; // 0x20, seat the table faces
    u8 pad22[2];
    float rot; // 0x24
    u8 moveF; // 0x28, the cursor moved
    u8 pad29[3];
    s32 layout; // 0x2C
    HuVecF dealStart; // 0x30
    HuVecF dealEnd; // 0x3C
    float rotFrom; // 0x48
    float rotTo; // 0x4C
    s32 time; // 0x50
    HuVecF center; // 0x54
    HuVecF camPos; // 0x60
    HuVecF camRot; // 0x6C
    s32 cardNum; // 0x78
    s32 cursor; // 0x7C
    s32 score; // 0x80, points of the picked card
    u8 lowerF; // 0x84
    u8 pad85[3];
    M750_CARD cards[13]; // 0x88
    M750_CARD *card[13]; // 0x6D4, by slot
    u8 lightF; // 0x708
    u8 pad709;
    s16 lightId; // 0x70A
    s16 lightNo; // 0x70C
    u8 pad70E[2];
} M750_TABLE; // size 0x710

/* The hand that points at the card under the cursor (fn_1_E89C). */
typedef struct M750_HAND_s {
    M750_BASE base; // 0x0
    M750_PTMF state; // 0x10
    s16 mdlId; // 0x1C
    u8 pad1E[2];
    s32 time2; // 0x20, fade
    s32 time; // 0x24, move
    HuVecF target; // 0x28
    HuVecF start; // 0x34
    HuVecF pos; // 0x40
} M750_HAND; // size 0x4C

/* One player's box on the score board. */
typedef struct M750_RESULTLINE_s {
    s16 boxId; // 0x0
    u8 pad2[2];
    MGSCORE *score; // 0x4
    s16 grpId; // 0x8, three turn marks on, three off
    u8 padA[2];
    HuVecF pos; // 0xC
    s32 point; // 0x18
    s32 num; // 0x1C, turns played
} M750_RESULTLINE; // size 0x20

/* The result board (fn_1_9CC8). */
typedef struct M750_RESULT_s {
    M750_BASE base; // 0x0
    M750_PTMF state; // 0x10
    M750_RESULTLINE player[4]; // 0x1C
} M750_RESULT; // size 0x9C

/* A sparkle colour set (fn_1_F1A8). */
typedef struct M750_SPARKCOLOR_s {
    GXColor start; // 0x0
    GXColor end; // 0x4
    float speed; // 0x8
} M750_SPARKCOLOR; // size 0xC

/* One particle model of the sparkles. */
typedef struct M750_SPARKPART_s {
    HU3D_PARTICLE *particle; // 0x0
    s16 mdlId; // 0x4
    s16 next; // 0x6, next particle to use
} M750_SPARKPART; // size 0x8

/* The sparkles (fn_1_EF3C). */
typedef struct M750_SPARK_s {
    M750_BASE base; // 0x0
    ANIMDATA *anim; // 0x10
    M750_SPARKPART part[2]; // 0x14
} M750_SPARK; // size 0x24

typedef struct M750_WORK_s {
    OMOBJMAN *objman; // 0x0
    MGTIMER *timer; // 0x4
    M750_GAME *game; // 0x8
    M750_PLAYER *player[4]; // 0xC
    M750_DECK *deck; // 0x1C
    M750_TABLE *table; // 0x20
    M750_HAND *hand; // 0x24
    M750_RESULT *result; // 0x28
    M750_SPARK *spark; // 0x2C
} M750_WORK; // size 0x30

extern M750_WORK lbl_1_bss_0;
extern float lbl_1_bss_30[2];
extern M750_CAMWORK lbl_1_bss_38;
extern float lbl_1_bss_E8;
extern M750_VTBL lbl_1_data_88;
extern M750_VTBL lbl_1_data_94;
extern u32 lbl_1_data_A0[4];
extern float lbl_1_data_B0[2];

/* Defined in other files. */

void fn_1_180(void);
void fn_1_1C4(s16 mode, s16 time);
void fn_1_1E4(s16 mode, s16 time);
void fn_1_1E8(s16 mode, s16 time);
void fn_1_1EC(s16 mode, s16 time);
void fn_1_1F0(s16 mode, s16 time);
void fn_1_1F4(s16 mode, s16 time);
void fn_1_1F8(s16 mode, s16 time);
void fn_1_1FC(s16 mode, s16 time);
void fn_1_200(s16 mode, s16 time);
M750_BASE *fn_1_2FC(M750_BASE *this, s16 prio, u16 mdlNum, u16 mtnNum);
M750_BASE *fn_1_3B4(M750_BASE *this, s16 del);
void fn_1_460(OMOBJ *obj);
M750_HOOK *fn_1_4A8(M750_HOOK *this, s16 layer);
M750_HOOK *fn_1_534(M750_HOOK *this, s16 del);
void fn_1_594(HU3D_MODEL *model, Mtx *mtx);
M750_GAME *fn_1_5E4(M750_GAME *this);
M750_GAME *fn_1_6C8(M750_GAME *this, s16 del);
void fn_1_7D8(M750_GAME *this);
void fn_1_FD4(M750_GAME *this);
void fn_1_18A0(M750_GAME *this);
void fn_1_1B70(M750_GAME *this);
void fn_1_1BE4(M750_GAME *this);
void fn_1_1CD8(M750_GAME *this);
void fn_1_23FC(M750_GAME *this);
float fn_1_2588(float start, float end, s32 time, s32 maxTime);
float fn_1_25EC(float start, float end, s32 time, s32 maxTime);
float fn_1_2668(float start, float end, s32 time, s32 maxTime);
float fn_1_26EC(float start, float mid, float end, float t);
float fn_1_2750(float pos, float *speed);
HuVecF fn_1_27A4(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_29C0(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_2C24(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_2EA0(HuVecF start, HuVecF mid, HuVecF end, float t);
void fn_1_3114(HuVecF *in, HuVecF *out);
void fn_1_32C4(float *angle);
void fn_1_3364(HuVecF *angle);
float fn_1_353C(float x, float z);
void fn_1_3670(float *x, float *z, float max);
void fn_1_3818(s32 *x, s32 *z, float max);
void fn_1_3A68(float *x, float *z, float max, float speed);
void fn_1_3C44(HuVecF *pos, s32 cameraBit);
void fn_1_3EDC(s16 mdlId, float r, float g, float b);
void fn_1_3FA8(s32 seNo, HuVecF *pos, float volMin, float volMax, float panMin, float panMax, s32 cameraBit);
void fn_1_44A4(s32 seNo, HuVecF *pos, s32 vol, float panMin, float panMax, s32 cameraBit);
void fn_1_4904(s32 seId, HuVecF *pos, float volMin, float volMax, float panMin, float panMax, s32 cameraBit);
void *fn_1_4DF8(u32 size);
void *fn_1_4E28(u32 size);
void fn_1_4E58(void *p);
void fn_1_4E80(void *p);
void fn_1_4EA8(void);
void fn_1_4EE4(void);
void fn_1_5244(s32 camNo);
void fn_1_53DC(void);
void fn_1_5484(s32 camNo);
void fn_1_5504(s32 dataNum);
void fn_1_5614(s16 no, s32 camNo);
void fn_1_56BC(s16 no, s32 camNo);
void fn_1_5764(s32 camNo);
u8 fn_1_57D0(s32 camNo);
void fn_1_5858(s32 time, float power, s32 camNo);
void fn_1_5968(s32 camNo);
void fn_1_5C08(s32 camNo);
void fn_1_5CB4(s32 camNo);
void fn_1_5E98(s32 camNo);
void fn_1_5F8C(HuVecF posVel, HuVecF targetVel, s32 camNo);
void fn_1_5FF4(s32 camNo);
inline void fn_1_61D8(s32 camNo);
void fn_1_663C(s32 camNo);
inline HuVecF fn_1_6DF0(HuVecF pos, HuVecF target);
void fn_1_6EAC(HuVecF pos, HuVecF target, s32 camNo);
void fn_1_7384(HuVecF pos, HuVecF target, s32 camNo);
void fn_1_74F8(OMOBJ *obj);
void fn_1_7538(s32 camNo);
M750_PLAYER *fn_1_7D90(M750_PLAYER *this, s16 playerNo, s16 seatNo);
M750_PLAYER *fn_1_7E4C(M750_PLAYER *this, s16 del);
void fn_1_7EC4(M750_PLAYER *this);
void fn_1_81DC(M750_PLAYER *this, u32 motNo, u8 forceF, u8 noLoopF, float shift);
void fn_1_8290(M750_PLAYER *this);
void fn_1_8380(M750_PLAYER *this);
void fn_1_8474(M750_PLAYER *this);
void fn_1_84BC(M750_PLAYER *this);
void fn_1_87D4(M750_PLAYER *this);
void fn_1_8C94(M750_PLAYER *this);
void fn_1_8D58(M750_PLAYER *this);
void fn_1_8DCC(M750_PLAYER *this);
void fn_1_9060(M750_PLAYER *this);
void fn_1_9254(M750_PLAYER *this);
s32 fn_1_93F4(M750_PLAYER *this, s32 group);
void fn_1_9510(M750_PLAYER *this);
void fn_1_959C(M750_PLAYER *this);
void fn_1_95D0(M750_PLAYER *this);
void fn_1_95F4(void);
M750_DECK *fn_1_9630(M750_DECK *this, s32 mdlId, s16 *mtnId);
M750_DECK *fn_1_96EC(M750_DECK *this, s16 del);
void fn_1_9750(M750_DECK *this);
void fn_1_97E0(M750_DECK *this, u32 motNo, u8 forceF, u8 noLoopF, float shift);
void fn_1_9894(M750_DECK *this);
void fn_1_98DC(M750_DECK *this);
void fn_1_9B04(M750_DECK *this);
void fn_1_9B78(M750_DECK *this);
void fn_1_9CC4(void);
M750_RESULT *fn_1_9CC8(M750_RESULT *this);
M750_RESULT *fn_1_9D2C(M750_RESULT *this, s16 del);
void fn_1_9DDC(M750_RESULT *this);
void fn_1_A240(M750_RESULT *this);
void fn_1_A34C(M750_RESULT *this);
void fn_1_A438(M750_RESULT *this);
void fn_1_A480(M750_RESULT *this);
void fn_1_A5E0(M750_RESULT *this);
void fn_1_A6EC(void);
M750_SPARK *fn_1_EF3C(M750_SPARK *this);
M750_SPARK *fn_1_EFA0(M750_SPARK *this, s16 del);
void fn_1_F044(M750_SPARK *this);
void fn_1_F1A8(M750_SPARK *this, HuVecF *pos, HuVecF *vel, float scale);
void fn_1_F3B8(M750_SPARK *this);
void fn_1_F3BC(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_F804(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M750_TABLE *fn_1_A6F0(M750_TABLE *this, s16 *mdlId);
M750_TABLE *fn_1_A794(M750_TABLE *this, s16 del);
void fn_1_A828(M750_TABLE *this);
void fn_1_AE04(M750_TABLE *this);
void fn_1_B384(M750_TABLE *this, s32 playerNo);
void fn_1_B4CC(M750_TABLE *this);
void fn_1_B528(M750_TABLE *this);
void fn_1_B970(M750_TABLE *this);
void fn_1_B97C(M750_TABLE *this);
void fn_1_B9C8(M750_TABLE *this, s32 from, s32 to);
void fn_1_BA5C(M750_TABLE *this, s32 slot);
void fn_1_BCDC(M750_TABLE *this, s32 slot);
void fn_1_C044(M750_TABLE *this, s32 slot);
void fn_1_C100(M750_TABLE *this, s32 ofs);
void fn_1_C180(M750_TABLE *this);
void fn_1_C300(M750_TABLE *this);
void fn_1_CC84(M750_TABLE *this);
void fn_1_D1F0(M750_TABLE *this);
void fn_1_D1F4(M750_TABLE *this);
void fn_1_DC38(M750_TABLE *this);
void fn_1_E2E8(M750_TABLE *this);
void fn_1_E6A8(M750_TABLE *this);
M750_HAND *fn_1_E89C(M750_HAND *this, s32 mdlId);
M750_HAND *fn_1_E910(M750_HAND *this, s16 del);
void fn_1_E974(M750_HAND *this);
void fn_1_EA1C(M750_HAND *this, HuVecF *pos);
void fn_1_EB2C(M750_HAND *this);
void fn_1_EBA4(M750_HAND *this, HuVecF *pos);
void fn_1_EC10(M750_HAND *this);
void fn_1_EC58(M750_HAND *this);
void fn_1_EE18(M750_HAND *this);
#endif
