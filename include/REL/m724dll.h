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
/* Base class of every scene object: owns one OMOBJ and frees its models. */
typedef struct M724_BASE_s {
    OMOBJ *obj; // 0x0
    M724_VTBL *vtbl; // 0x4
    s16 prio; // 0x8
    u16 mdlNum; // 0xA
    u16 mtnNum; // 0xC
    u8 padE[2];
} M724_BASE; // size 0x10

/* One stage model in the table at lbl_1_rodata_18. */
typedef struct M724_STAGEMDL_s {
    u32 dataNum; // 0x0
    s32 linkNo; // 0x4, -1 loads dataNum, else links that stage model
    s32 layer; // 0x8, -1 keeps the default
    u8 shadowMapF; // 0xC
    u8 shadowF; // 0xD
    u8 padE[2];
    u32 attr; // 0x10
    HuVecF pos; // 0x14
    HuVecF rot; // 0x20
    char **objList; // 0x2C, shadow map objects (NULL: the whole model)
} M724_STAGEMDL; // size 0x30

/* The game object (size 0x6C). */
typedef struct M724_GAME_s {
    M724_BASE base; // 0x0
    s16 bgmNo; // 0x10
    u8 soloWinF; // 0x12
    u8 pad13;
    s32 step; // 0x14
    s32 introStep; // 0x18
    u8 pad1C[8];
    u8 introDoneF; // 0x24
    u8 introF; // 0x25
    u8 pad26[2];
    u32 unk28; // 0x28
    u32 winMask; // 0x2C
    s16 smokeMdl[3][10]; // 0x30
} M724_GAME; // size 0x6C

/* What the computer does with one crate (size 0x28). */
typedef struct M724_HAND_s {
    HuVecF pos; // 0x0, the crate's position
    s16 quad; // 0xC, which quarter of the room the crate is in
    u8 arriveF; // 0xE
    u8 waitF; // 0xF
    s32 waitTime; // 0x10
    s32 timer; // 0x14
    HuVecF target; // 0x18
    s16 area; // 0x24
    s16 spot; // 0x26
} M724_HAND; // size 0x28

/* The solo player's computer brain (0x70..0xE8 of M724_SOLO). */
typedef struct M724_SOLOCOM_s {
    M724_PTMF think; // 0x70
    u8 comF; // 0x7C
    u8 pad7D[3];
    s32 delay; // 0x80
    s16 comDif; // 0x84
    u8 pad86[2];
    M724_HAND hand[2]; // 0x88, crate 1 and crate 2
    float stk[2][2]; // 0xD8, stick x and y for each crate
} M724_SOLOCOM; // size 0x78

/* The player who plays alone against the other three (size 0xE8), sub4.c. They sit on a
   machine and push the two crates with the two sticks. */
typedef struct M724_SOLO_s {
    M724_BASE base; // 0x0
    M724_PTMF state; // 0x10
    s16 playerNo; // 0x1C
    s16 grpNo; // 0x1E
    s16 padNo; // 0x20
    s16 charNo; // 0x22
    s16 mdlId; // 0x24
    s16 seatMdl; // 0x26
    s16 baseMdl; // 0x28
    s16 motId[5]; // 0x2A
    s16 curMot; // 0x34
    s16 lightId; // 0x36
    HuVecF pos; // 0x38
    u8 pad44[0xC];
    s16 mode; // 0x50
    s16 time; // 0x52
    HuVecF rot; // 0x54
    float stkX; // 0x60
    float stkY; // 0x64
    float subStkX; // 0x68
    float subStkY; // 0x6C
    M724_SOLOCOM com; // 0x70
} M724_SOLO; // size 0xE8

/* The body of a team player (size 0xD4), at 0x1C of M724_TEAM. */
typedef struct M724_TEAMWORK_s {
    MGPLAYER *mgPlayer; // 0x0
    s32 playerNo; // 0x4
    s32 teamNo; // 0x8, 0 to 2: which start spot and collision groups
    s32 padNo; // 0xC
    s32 charNo; // 0x10
    u8 outF; // 0x14, 1 once knocked out of the room
    u8 pad15;
    s16 mdlId; // 0x16
    s16 lightId; // 0x18
    u8 pad1A[2];
    HuVecF pos; // 0x1C
    HuVecF prevPos; // 0x28
    HuVecF vel; // 0x34, while flying out
    float fallTime; // 0x40
    u8 pad44[4];
    u16 hitBits; // 0x48, what hit the player this frame (0x100 crate 1, 0x200 crate 2, 0xF0 other players)
    u8 wallHitF; // 0x4A, pinned against the wall by another player
    u8 pad4B;
    s32 mode; // 0x4C
    s32 time; // 0x50
    float rotY; // 0x54
    s32 motId[3]; // 0x58
    u32 curMot; // 0x64
    M724_WALLOBJ wall; // 0x68
    M724_COLOBJ col; // 0x84
} M724_TEAMWORK; // size 0xD4

/* A team player's computer brain (size 0xF8), at 0xF0 of M724_TEAM. */
typedef struct M724_TEAMCOM_s {
    u8 comF; // 0x0
    u8 pad1;
    s16 comDif; // 0x2
    float stkX; // 0x4
    float stkY; // 0x8
    u16 btnDown; // 0xC
    u16 btn; // 0xE
    float angle; // 0x10, the stick's angle, turned a little each frame
    M724_PTMF think; // 0x14
    u32 modeAttr; // 0x20
    HuVecF target; // 0x24
    s16 area; // 0x30
    s16 spot; // 0x32
    s32 wait; // 0x34
    s16 action; // 0x38, 0 none, 1 dodge crate 1, 2 dodge crate 2, 3 help a player, 4 wander
    u8 dirF; // 0x3A, circles the other way
    u8 dirLockF; // 0x3B
    u8 hitF; // 0x3C
    u8 busyF; // 0x3D
    s16 dirTime; // 0x3E
    float radius; // 0x40
    float angleOfs; // 0x44
    M724_COLOBJ col1; // 0x48, sees crate 1 coming
    M724_COLOBJ col2; // 0x98, sees crate 2 and the other players
    u8 waitF[3]; // 0xE8
    u8 padEB;
    s32 waitTime[3]; // 0xEC
} M724_TEAMCOM; // size 0xF8

/* One of the three team players (size 0x1E8), sub5.c. */
typedef struct M724_TEAM_s {
    M724_BASE base; // 0x0
    M724_PTMF state; // 0x10
    M724_TEAMWORK w; // 0x1C
    M724_TEAMCOM com; // 0xF0
} M724_TEAM; // size 0x1E8


/* The moving part of a crate (size 0x98), at 0x1C of M724_BOX. */
typedef struct M724_BOXWORK_s {
    MGACTOR *actor; // 0x0
    s16 srcMdl[1]; // 0x4
    s16 mdlId; // 0x6
    s32 seId; // 0x8, the sliding sound (-1 none)
    s16 mode; // 0xC
    u8 padE[2];
    HuVecF pos; // 0x10
    HuVecF vel; // 0x1C
    u16 hitBits; // 0x28, 0x200 the other crate, 2/4/8 the team players
    u8 pushF; // 0x2A
    u8 prevPushF; // 0x2B
    M724_COLOBJ col; // 0x2C
    M724_WALLOBJ wall; // 0x7C
} M724_BOXWORK; // size 0x98

/* One of the two crates that slide around the room (size 0xB4), sub6.c. */
typedef struct M724_BOX_s {
    M724_BASE base; // 0x0
    M724_PTMF state; // 0x10
    M724_BOXWORK w; // 0x1C
} M724_BOX; // size 0xB4

/* The global work (lbl_1_bss_0). */
typedef struct M724_WORK_s {
    OMOBJMAN *objman; // 0x0
    MGTIMER *timer; // 0x4
    M724_GAME *game; // 0x8
    M724_COLMAN *colman; // 0xC
    M724_WALL *wall; // 0x10
    M724_SOLO *solo; // 0x14
    M724_TEAM *team[3]; // 0x18
    M724_BOX *box[2]; // 0x24
} M724_WORK; // size 0x2C

extern M724_WORK lbl_1_bss_0;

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

void fn_1_178(void);
void fn_1_1C8(s16 mode, s16 time);
void fn_1_1E8(s16 mode, s16 time);
void fn_1_1EC(s16 mode, s16 time);
void fn_1_1F0(s16 mode, s16 time);
void fn_1_1F4(s16 mode, s16 time);
void fn_1_1F8(s16 mode, s16 time);
void fn_1_1FC(s16 mode, s16 time);
void fn_1_200(s16 mode, s16 time);
void fn_1_204(s16 mode, s16 time);
void fn_1_310(s16 mode, s16 time);
M724_BASE *fn_1_36C(M724_BASE *this, s16 prio, u16 mdlNum, u16 mtnNum);
M724_BASE *fn_1_424(M724_BASE *this, s16 del);
void fn_1_4D0(OMOBJ *obj);
M724_GAME *fn_1_518(M724_GAME *this);
M724_GAME *fn_1_5FC(M724_GAME *this, s16 del);
void fn_1_70C(M724_GAME *this);
void fn_1_E9C(M724_GAME *this);
void fn_1_13C0(M724_GAME *this);
void fn_1_1654(M724_GAME *this);
void fn_1_16D8(M724_GAME *this);
void fn_1_3D48(void);
void fn_1_40A8(void);
void fn_1_4130(s32 dataNum);
void fn_1_4220(s16 no);
void fn_1_42DC(s16 no);
void fn_1_4398(void);
u8 fn_1_440C(void);
void fn_1_4494(s32 time, float power);
void fn_1_45E0(void);
void fn_1_4828(void);
void fn_1_48F0(void);
void fn_1_4AF8(HuVecF *pos, HuVecF *target);
inline void fn_1_4B90(void);
inline HuVecF fn_1_5048(HuVecF pos, HuVecF target);
HuVecF fn_1_5104(HuVecF pos, HuVecF target, HuVecF up);
void fn_1_51A4(HuVecF pos, HuVecF target);
void fn_1_5850(OMOBJ *obj);
M724_COLOBJ *fn_1_E258(M724_COLOBJ *this, s16 del);
M724_BOX *fn_1_E2A4(M724_BOX *this, s16 *mdl, HuVecF *pos);
M724_BOXWORK *fn_1_E36C(M724_BOXWORK *this, s16 del);
M724_BOX *fn_1_E3C4(M724_BOX *this, s16 del);
void fn_1_E450(M724_BOX *this);
int fn_1_E65C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_E944(M724_BOX *this, HuVecF *add);
void fn_1_E9D8(M724_BOX *this);
void fn_1_EB7C(M724_BOX *this);
void fn_1_ED6C(M724_BOX *this);
void fn_1_EDE8(M724_BOX *this);
void fn_1_EE50(M724_BOX *this);
void fn_1_EE54(M724_BOX *this);
void fn_1_F3FC(M724_BOX *this);
M724_BOX *fn_1_F8D4(M724_BOX *this, s16 *mdl, HuVecF *pos);
M724_BOXWORK *fn_1_F99C(M724_BOXWORK *this, s16 del);
M724_BOX *fn_1_F9F4(M724_BOX *this, s16 del);
void fn_1_FA80(M724_BOX *this);
int fn_1_FC8C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_FE90(M724_BOX *this, HuVecF *add);
void fn_1_FF24(M724_BOX *this);
void fn_1_100B8(M724_BOX *this);
void fn_1_10308(M724_BOX *this);
void fn_1_103E8(M724_BOX *this);
void fn_1_104A8(M724_BOX *this);
void fn_1_104AC(M724_BOX *this);
void fn_1_10A54(M724_BOX *this);
M724_SOLO *fn_1_7B94(M724_SOLO *this, s16 playerNo, s16 grpNo);
M724_SOLO *fn_1_7C5C(M724_SOLO *this, s16 del);
void fn_1_7CD4(M724_SOLO *this);
void fn_1_7F04(M724_SOLO *this, s16 mot, u8 forceF, u8 loopF, float shift);
void fn_1_7FB8(M724_SOLO *this);
void fn_1_807C(M724_SOLO *this, s32 time, s32 maxTime);
void fn_1_8204(M724_SOLO *this);
void fn_1_824C(M724_SOLO *this);
void fn_1_8410(M724_SOLO *this);
void fn_1_87E4(M724_SOLO *this);
void fn_1_87E8(M724_SOLO *this);
void fn_1_904C(M724_SOLO *this);
void fn_1_90B8(M724_SOLO *this);
u8 fn_1_9224(M724_SOLO *this);
u8 fn_1_925C(M724_SOLO *this);
u8 fn_1_94BC(M724_SOLO *this);
void fn_1_95CC(M724_SOLO *this);
void fn_1_96A8(M724_SOLO *this);
u8 fn_1_97DC(M724_SOLO *this);
void fn_1_9814(M724_SOLO *this);
u8 fn_1_98F0(M724_SOLO *this);
void fn_1_9CB8(M724_SOLO *this);
void fn_1_9DC0(M724_SOLO *this);
void fn_1_9E08(M724_SOLO *this);
s16 fn_1_9E2C(M724_SOLO *this, HuVecF pos);
s32 fn_1_9E80(M724_SOLO *this, HuVecF *out);
s32 fn_1_9F8C(M724_SOLO *this, HuVecF pos, float range, HuVecF *out);
u8 fn_1_A0B8(M724_SOLO *this, M724_HAND *hand, M724_HAND *other);
void fn_1_A258(void);
M724_TEAM *fn_1_A294(M724_TEAM *this, s32 playerNo, s32 teamNo);
M724_TEAMCOM *fn_1_A38C(M724_TEAMCOM *this, s16 del);
M724_TEAMWORK *fn_1_A3F0(M724_TEAMWORK *this, s16 del);
M724_TEAM *fn_1_A448(M724_TEAM *this, s16 del);
void fn_1_A500(M724_TEAM *this);
void fn_1_AB1C(M724_TEAM *this, u32 mot, u8 forceF, u8 noLoopF, float shift);
s32 fn_1_ABD4(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_B314(M724_TEAM *this);
void fn_1_B320(M724_TEAM *this);
void fn_1_B368(M724_TEAM *this);
void fn_1_B7D0(M724_TEAM *this);
void fn_1_B8D0(M724_TEAM *this);
void fn_1_BA7C(M724_TEAM *this);
void fn_1_BA80(M724_TEAM *this);
u8 fn_1_BEDC(M724_TEAM *this);
void fn_1_C200(M724_TEAM *this);
void fn_1_C424(M724_TEAM *this);
s16 fn_1_C61C(M724_TEAM *this, HuVecF *pos);
u8 fn_1_C670(M724_TEAM *this);
u8 fn_1_C92C(M724_TEAM *this, HuVecF *center, u8 checkF);
u8 fn_1_CD74(M724_TEAM *this, HuVecF *center);
u8 fn_1_D568(M724_TEAM *this);
u8 fn_1_D9E8(M724_TEAM *this);
u8 fn_1_DB44(M724_TEAM *this);
u8 fn_1_DCA0(M724_TEAM *this);
void fn_1_DD58(M724_TEAM *this);
void fn_1_DDA4(M724_TEAM *this);
void fn_1_DE24(M724_TEAM *this);
void fn_1_DF40(M724_TEAM *this);
void fn_1_DFF0(M724_TEAM *this);
void fn_1_E21C(void);
#endif
