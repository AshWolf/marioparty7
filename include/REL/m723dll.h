#ifndef M723DLL_H
#define M723DLL_H

/*
 * m723 was written in C++ (the Sequence Manager framework of m712, m717 and m724). This port
 * keeps it in C so that each function keeps its fn_1_XXXX name: every method takes its
 * object as an explicit first argument, vtables and member-function pointers are plain
 * data, `new T(...)` is fn_1_3A84(sizeof) followed by the constructor, and `delete p` is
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
#include "game/mic.h"
#include "game/window.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/sprite.h"
#include "game/mg/actman.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"

/* A virtual table: two words of RTTI data, then the virtual functions. */
typedef struct M723_VTBL_s {
    void *rtti; // 0x0
    void *rtti2; // 0x4
    void *func[1]; // 0x8
} M723_VTBL;

/* A pointer to member function as MWCC lays it out. vtblOfs -1 means not virtual. */
typedef struct M723_PTMF_s {
    s32 thisOfs; // 0x0
    s32 vtblOfs; // 0x4
    void *func; // 0x8
} M723_PTMF;

/* Base class of every scene object: owns one OMOBJ and frees its models. */
typedef struct M723_BASE_s {
    OMOBJ *obj; // 0x0
    M723_VTBL *vtbl; // 0x4
    s16 prio; // 0x8
    u16 mdlNum; // 0xA
    u16 mtnNum; // 0xC
    u8 padE[2];
} M723_BASE; // size 0x10

/* A collision body registered with the collision manager (fn_1_6E38). */
typedef struct M723_COLOBJ_s {
    u8 active; // 0x0
    u8 pad1;
    u16 group; // 0x2
    s16 type; // 0x4, 0 sphere, 1 box (pos..end on xz), 2 cylinder (sphere on xz)
    u16 mask; // 0x6, groups this body checks against
    u16 hit; // 0x8, groups hit this frame
    u16 checked; // 0xA
    HuVecF pos; // 0xC
    HuVecF end; // 0x18, end.x is the radius of a sphere or cylinder
    u8 pad24[0x2C];
} M723_COLOBJ; // size 0x50

/* The part of a collision body after its flags (copied as one block). */
typedef struct M723_COLSHAPE_s {
    HuVecF pos; // 0x0
    HuVecF end; // 0xC
    u8 pad18[0x2C];
} M723_COLSHAPE; // size 0x44

/* The collision manager (size 0x7C). */
typedef struct M723_COLMAN_s {
    M723_COLOBJ *obj[64]; // 0x0
} M723_COLMAN; // size 0x100

/* A body that walls push back (see fn_1_7710). */
typedef struct M723_WALLOBJ_s {
    u8 active; // 0x0
    u8 pad1;
    s16 seg; // 0x2, wall segment touched this frame (-1 none)
    s16 prevSeg; // 0x4
    u8 pad6[2];
    HuVecF *pos; // 0x8
    HuVecF push; // 0xC
    float radius; // 0x18
} M723_WALLOBJ;

typedef struct M723_WALLSEG_s {
    HuVecF *pt; // 0x0, the segment's two points
    HuVecF dir; // 0x4
    float lenSq; // 0x10
} M723_WALLSEG; // size 0x14

/* A closed wall outline (size 0x1D0). */
typedef struct M723_WALL_s {
    HuVecF *pt; // 0x0
    s32 num; // 0x4
    M723_WALLSEG seg[20]; // 0x8
    HuVecF center; // 0x198
    M723_WALLOBJ *obj[10]; // 0x1A4
    u8 pad1CC[4];
} M723_WALL; // size 0x1D0

/* One camera of the camera module (size 0x70), sub2.c. */
typedef struct M723_CAMERA_s {
    s16 mdl[16]; // 0x0, camera motion models
    s16 cur; // 0x20, the motion playing, -1 none
    u8 playF; // 0x22
    u8 pad23;
    s16 mode; // 0x24, 0 free, 1 quake, 2 sway
    u8 pad26[2];
    s32 quakeTime; // 0x28
    float quakePower; // 0x2C
    float quakeSpeed; // 0x30
    float quakeScale; // 0x34
    float swayAngle; // 0x38
    u8 swayStopF; // 0x3C
    u8 pad3D[3];
    HuVecF pos; // 0x40
    HuVecF target; // 0x4C
    HuVecF basePos; // 0x58
    HuVecF baseTarget; // 0x64
} M723_CAMERA;

typedef struct M723_CAMWORK_s {
    s16 mot[16]; // 0x0
    s16 motNum; // 0x20
    u8 pad22[2];
    M723_CAMERA cam[1]; // 0x24
} M723_CAMWORK; // size 0x94

/* A model whose draw hook calls a virtual function (main.c). */
typedef struct M723_HOOKMDL_s {
    HU3D_MODEL *model; // 0x0
    s16 mdl; // 0x4
    u8 pad6[2];
    M723_VTBL *vtbl; // 0x8
} M723_HOOKMDL; // size 0xC

/* The game object (size 0x38), main.c. */
typedef struct M723_GAME_s {
    M723_BASE base; // 0x0
    ANIMDATA *anim; // 0x10, the splash particle texture
    s16 bgmId; // 0x14
    u8 pad16[2];
    s32 fxId; // 0x18, the river sound
    u8 readyF; // 0x1C, the opening camera has finished
    u8 unk1D; // 0x1D, set when the team players knock all the barrels off
    u8 unk1E; // 0x1E, set once the result is shown
    u8 pad1F;
    s32 mode; // 0x20
    s32 time; // 0x24
    s32 mode2; // 0x28
    u8 pad2C[8];
    u8 stageF; // 0x34
    u8 pad35[3];
} M723_GAME;

/* A stage model: data number, layer (-1 keeps the default), shadow flags, attributes,
   position, rotation and the objects that take the shadow map (size 0x2C). */
typedef struct M723_STAGEMDL_s {
    u32 dataNum; // 0x0
    s32 layer; // 0x4
    u8 shadowMapF; // 0x8
    u8 shadowF; // 0x9
    u8 padA[2];
    u32 attr; // 0xC
    HuVecF pos; // 0x10
    HuVecF rot; // 0x1C
    char **shadowObj; // 0x28
} M723_STAGEMDL;

/* The screen effect: copies the frame and draws it back through three scrolling
   indirect textures (size 0x160), sub4.c. */
typedef struct M723_SCREENWORK_s {
    GXTexObj screenTex; // 0x0
    GXTexObj indTex; // 0x20
    void *screenBuf; // 0x40
    ANIMDATA *anim[5]; // 0x44
    void *indBuf; // 0x58
    ANIMDATA *maskAnim; // 0x5C
    Mtx mtx[4]; // 0x60
    float scrollX; // 0x120
    float speedX; // 0x124
    float scrollZ; // 0x128
    float speedZ; // 0x12C
    s16 mode; // 0x130
    u8 pad132[2];
    s32 time; // 0x134
} M723_SCREENWORK; // size 0x138

typedef struct M723_SCREEN_s {
    M723_BASE base; // 0x0
    M723_HOOKMDL hook; // 0x10
    M723_PTMF state; // 0x1C
    M723_SCREENWORK w; // 0x28
} M723_SCREEN; // size 0x160

/* The solo player's input (sub5.c). */
typedef struct M723_PAD_s {
    float stkX; // 0x0
    float stkY; // 0x4
    u16 btnDown; // 0x8
    u16 btn; // 0xA
} M723_PAD; // size 0xC

/* The solo player's computer brain (sub5.c). */
typedef struct M723_SOLOCOM_s {
    u8 comF; // 0x0
    u8 pad1;
    s16 comDif; // 0x2
    M723_PAD pad; // 0x4
    HuVecF pos; // 0x10
    float speed; // 0x1C
    u8 moveF; // 0x20, heading for a route point
    u8 pad21[3];
    HuVecF target; // 0x24
    s32 route; // 0x30
    s32 point; // 0x34
    s32 step; // 0x38, 1 or 3: which way round the route
    u8 fleeF; // 0x3C
    u8 pad3D[3];
    HuVecF fleeTarget; // 0x40
    u8 activeF; // 0x4C
    u8 pad4D[3];
    float time; // 0x50
} M723_SOLOCOM; // size 0x54

/* The solo player, who steers the boat (size 0xAC), sub5.c. */
typedef struct M723_SOLO_s {
    M723_BASE base; // 0x0
    M723_PTMF state; // 0x10
    s16 playerNo; // 0x1C
    s16 grpNo; // 0x1E
    s16 padNo; // 0x20
    s16 charNo; // 0x22
    s16 mdl; // 0x24
    s16 stageMdl; // 0x26
    s16 motId[5]; // 0x28
    s16 curMot; // 0x32
    s16 lightId; // 0x34
    u8 pad36[2];
    M723_PAD pad; // 0x38
    HuVecF pos; // 0x44
    float rotY; // 0x50
    s16 mode2; // 0x54
    s16 mode; // 0x56
    M723_SOLOCOM com; // 0x58
} M723_SOLO;

/* The splash particles (size 0x2C), sub8.c. */
typedef struct M723_SPLASH_s {
    M723_BASE base; // 0x0
    M723_PTMF state; // 0x10
    ANIMDATA *anim; // 0x1C
    HU3D_PARTICLE *particle; // 0x20
    s16 mdl; // 0x24
    s16 emitNo; // 0x26
    s32 frame; // 0x28
} M723_SPLASH;

/* How a kind of splash particle fades. */
typedef struct M723_SPLASHCOLOR_s {
    GXColor start; // 0x0
    GXColor end; // 0x4
    float rate; // 0x8
} M723_SPLASHCOLOR; // size 0xC

/* A water-cannon shot (size 0xB0), sub7.c. */
typedef struct M723_SHOTWORK_s {
    s16 mdl; // 0x0 (0x1C in the shot)
    s16 shadowMdl; // 0x1E
    s16 splashMdl; // 0x20
    s16 grpNo; // 0x22
    s16 no; // 0x24
    u8 activeF; // 0x26
    u8 pad27;
    HuVecF land; // 0x28, where it comes down
    HuVecF pos; // 0x34
    HuVecF oldPos; // 0x40
    HuVecF vel; // 0x4C
    float grav; // 0x58
    u8 splashF; // 0x5C
    u8 pad5D[3];
    M723_COLOBJ col; // 0x60
} M723_SHOTWORK; // size 0x94

typedef struct M723_SHOT_s {
    M723_BASE base; // 0x0
    M723_PTMF state; // 0x10
    M723_SHOTWORK w; // 0x1C
} M723_SHOT;

/* One stretch of the river banks. */
typedef struct M723_BANKSEG_s {
    s16 mdl[4]; // 0x0: two banks and their shadows
    u8 activeF; // 0x8
    u8 pad9[3];
    float z; // 0xC
} M723_BANKSEG; // size 0x10

/* The river banks scrolling past (size 0x90), sub7.c. */
typedef struct M723_BANK_s {
    M723_BASE base; // 0x0
    M723_PTMF state; // 0x10
    s16 mdl[2]; // 0x1C
    s16 bankMdl[8]; // 0x20
    s16 shadowMdl[8]; // 0x30
    u8 hideF; // 0x40
    u8 pad41[3];
    M723_BANKSEG seg[4]; // 0x44
    s16 segNo; // 0x84
    u8 pad86[2];
    float speed; // 0x88
    s16 mode; // 0x8C
    u8 pad8E[2];
} M723_BANK;

/* A piece of scenery passing by. */
typedef struct M723_SCENEOBJ_s {
    s16 mdl[3]; // 0x0, -1 when unused
    u8 activeF; // 0x6
    u8 pad7;
    float z; // 0x8
    HuVecF pos; // 0xC
} M723_SCENEOBJ; // size 0x18

/* One entry of the scenery timetable. */
typedef struct M723_SCENEENTRY_s {
    u8 activeF; // 0x0
    float start; // 0x4
    float end; // 0x8
    s16 type; // 0xC, 6 ends the table
} M723_SCENEENTRY; // size 0x10

/* The scenery along the river (size 0x434), sub7.c. */
typedef struct M723_SCENE_s {
    M723_BASE base; // 0x0
    M723_PTMF state; // 0x10
    s16 mdl[24]; // 0x1C
    s16 link[8][3]; // 0x4C
    s16 link2[8][3]; // 0x7C
    s16 link3[8][3]; // 0xAC
    s16 link4[8]; // 0xDC
    s16 link5[8]; // 0xEC
    s16 linkNo[5]; // 0xFC, next of each kind to use
    s16 goalMdl[13]; // 0x106
    s16 entryNo; // 0x120
    u8 pad122[2];
    float dist; // 0x124
    float speed; // 0x128
    s16 mode; // 0x12C
    u8 pad12E[2];
    M723_SCENEOBJ obj[32]; // 0x130
    s16 objNo; // 0x430
    u8 pad432[2];
} M723_SCENE;

/* A team player's water cannon (size 0x88), sub6.c. */
typedef struct M723_SWIM_s {
    M723_BASE base; // 0x0
    M723_PTMF state; // 0x10
    s16 mdl[3]; // 0x1C: body, barrel, nozzle
    s16 linkMdl; // 0x22, the shot flash
    s16 grpNo; // 0x24
    u8 pad26[2];
    HuVecF pos; // 0x28
    HuVecF rot; // 0x34
    M723_SHOT *shot[16]; // 0x40
    s16 shotNo; // 0x80
    u8 readyF; // 0x82
    u8 pad83;
    s16 mode; // 0x84
    u8 pad86[2];
} M723_SWIM;

/* The boat's hull: its roll and its collision body. */
typedef struct M723_BOATBODY_s {
    float roll; // 0x0
    float rollVel; // 0x4
    float push; // 0x8, the solo player's last push
    M723_COLOBJ col; // 0xC
} M723_BOATBODY; // size 0x5C

/* A piece of wreckage shown when the boat sinks. */
typedef struct M723_BOATDECOR_s {
    s16 mdl; // 0x0
    u8 pad2[2];
    HuVecF ofs; // 0x4
} M723_BOATDECOR; // size 0x10

/* A barrel standing on the boat; the team players aim at these. */
typedef struct M723_BOATSPOT_s {
    u8 activeF; // 0x0
    u8 pad1[3];
    float angle; // 0x4, its tilt on the boat
    float oldAngle; // 0x8
    float vel; // 0xC
    float vel2; // 0x10
    HuVecF pos; // 0x14
    M723_COLOBJ col; // 0x20
} M723_BOATSPOT; // size 0x70

typedef struct M723_BOATWORK_s {
    s16 mdl[10]; // 0x0 (0x1C in the boat)
    HuVecF pos; // 0x30
    HuVecF ridePos; // 0x3C, where the solo player stands
    float velY; // 0x48
    float velZ; // 0x4C
    s32 spotNum; // 0x50, barrels left
    s32 mode; // 0x54
    HuVecF goal; // 0x58
    HuVecF start; // 0x64
    s32 time; // 0x70
    M723_BOATBODY body; // 0x74
    s16 sinkMdl; // 0xD0
    u8 padD2[2];
    M723_BOATDECOR decor[5]; // 0xD4
    M723_BOATSPOT spot[3]; // 0x124
    float tilt; // 0x274
    float tiltBase; // 0x278
    float spotMax; // 0x27C
} M723_BOATWORK; // size 0x264

/* The boat (size 0x280), sub6.c. Offsets in BOATWORK are given as in the boat. */
typedef struct M723_BOAT_s {
    M723_BASE base; // 0x0
    M723_PTMF state; // 0x10
    M723_BOATWORK w; // 0x1C
} M723_BOAT;

/* A team player's computer brain (sub5.c). */
typedef struct M723_TEAMCOM_s {
    u8 comF; // 0x0
    u8 pad1;
    s16 comDif; // 0x2
    M723_PAD pad; // 0x4
    s32 target; // 0x10, boat spot aimed at, or -1
    s32 prevTarget; // 0x14
    float time; // 0x18, time left on this spot
    u8 wanderF; // 0x1C
    u8 pad1D[3];
    HuVecF wanderPos; // 0x20
    float jumpTime; // 0x2C
    float dist; // 0x30, from the aim ball to the target
    float speed; // 0x34, the boat's speed
    float oldSpeed; // 0x38, last frame's
    HuVecF vel; // 0x3C, the boat's velocity
    HuVecF oldVel; // 0x48
    float lead; // 0x54, how far ahead of the boat it aims
} M723_TEAMCOM; // size 0x58

/* A team player (size 0xE4), sub5.c: moves an aim ball over the pool with the stick
   and dives in at it with A. */
typedef struct M723_TEAM_s {
    M723_BASE base; // 0x0
    M723_PTMF state; // 0x10
    s16 playerNo; // 0x1C
    s16 grpNo; // 0x1E
    s16 padNo; // 0x20
    s16 charNo; // 0x22
    s16 mdl; // 0x24
    s16 stageMdl; // 0x26
    s16 motId[5]; // 0x28
    s16 curMot; // 0x32
    s16 lightId; // 0x34
    u8 pad36[2];
    M723_PAD pad; // 0x38
    HuVecF pos; // 0x44
    HuVecF ballGoal; // 0x50, where the aim ball flies in to
    HuVecF ballStart; // 0x5C
    s16 mode; // 0x68
    s16 time; // 0x6A
    u8 outF; // 0x6C, on the stand (not swimming)
    u8 pad6D;
    u16 pad6E;
    s16 ballMdl; // 0x70
    s16 ballMode; // 0x72
    HuVecF ballPos; // 0x74
    HuVecF ballVel; // 0x80
    M723_TEAMCOM com; // 0x8C
} M723_TEAM;

typedef struct M723_WORK_s {
    OMOBJMAN *objman; // 0x0
    MGTIMER *timer; // 0x4
    struct M723_GAME_s *game; // 0x8
    struct M723_COLMAN_s *colman; // 0xC
    M723_SOLO *solo; // 0x10
    M723_TEAM *team[3]; // 0x14
    M723_BOAT *boat; // 0x20
    M723_SWIM *swim[3]; // 0x24
    void *obj30; // 0x30
    void *obj34; // 0x34
    void *obj38; // 0x38
    void *obj3C; // 0x3C
} M723_WORK; // size 0x40

extern M723_WORK lbl_1_bss_0;

/* Prototypes (tools/addprotos.py appends here). */

float fn_1_1D90(float start, float end, s32 time, s32 maxTime);
float fn_1_1DF4(float start, float end, s32 time, s32 maxTime);
float fn_1_1E70(float start, float end, s32 time, s32 maxTime);
float fn_1_1EF4(float start, float mid, float end, float t);
float fn_1_1F58(float pos, float *speed);
HuVecF fn_1_1FAC(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_21C8(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_242C(HuVecF start, HuVecF end, s32 time, s32 maxTime);
HuVecF fn_1_26A8(HuVecF start, HuVecF mid, HuVecF end, float t);
void fn_1_291C(HuVecF *in, HuVecF *out);
void fn_1_2ACC(float *angle);
void fn_1_2B6C(HuVecF *angle);
float fn_1_2D44(float x, float z);
void fn_1_2E78(float *x, float *z, float max);
void fn_1_3020(s32 *x, s32 *z, float max);
void fn_1_3270(float *x, float *z, float max, float speed);
void fn_1_344C(HuVecF *pos, s32 cameraBit);
void fn_1_36E4(s32 seNo, HuVecF pos, s32 vol, float panMin, float panMax, s32 cameraBit);
void fn_1_39B8(s16 mdl, float r, float g, float b);
void *fn_1_3A84(u32 size);
void *fn_1_3AB4(u32 size);
void fn_1_3AE4(void *p);
void fn_1_3B0C(void *p);
void fn_1_3B34(void);
M723_COLMAN *fn_1_6700(M723_COLMAN *this);
M723_COLMAN *fn_1_673C(M723_COLMAN *this, s16 del);
u8 fn_1_6788(M723_COLOBJ *a, M723_COLOBJ *b);
u8 fn_1_6864(M723_COLOBJ *a, M723_COLOBJ *b);
u8 fn_1_6920(M723_COLOBJ *a, M723_COLOBJ *b);
u8 fn_1_69C8(HuVecF *pos, M723_COLOBJ *c);
u8 fn_1_6A44(M723_COLOBJ *a, M723_COLOBJ *b);
s16 fn_1_6E64(M723_COLMAN *this, M723_COLOBJ *obj);
void fn_1_6EB8(M723_COLMAN *this, s16 no);
void fn_1_6EE8(M723_COLMAN *this);
M723_WALL *fn_1_7380(M723_WALL *this);
M723_WALL *fn_1_73BC(M723_WALL *this, s16 del);
void fn_1_7408(M723_WALL *this, HuVecF *pt, s32 num);
s16 fn_1_7598(M723_WALL *this, M723_WALLOBJ *obj);
void fn_1_75F8(M723_WALL *this, s16 no);
void fn_1_762C(M723_WALL *this);
void fn_1_7700(M723_WALL *this, s32 objNo, s32 segNo);
asm s32 fn_1_15CD4(register void *ptmf);
asm s32 fn_1_15D04(register void *a, register void *b);
asm void fn_1_15D40(void);
asm void fn_1_15D74(void);
asm void fn_1_15DA8(void);
asm void fn_1_15DD0(void);
asm void *fn_1_15DF8(register s32 offset, register void *src, register void *dst);
void fn_1_3B70(void);
void fn_1_3ED0(s32 camNo);
void fn_1_4068(void);
void fn_1_4110(s32 camNo);
void fn_1_4190(s32 dataNum);
void fn_1_42A0(s16 no, s32 camNo);
void fn_1_4348(s16 no, s32 camNo);
void fn_1_43F0(s32 camNo);
void fn_1_445C(s32 camNo);
u8 fn_1_44B8(s32 camNo);
void fn_1_455C(s32 time, float power, s32 camNo);
void fn_1_466C(s32 camNo);
void fn_1_490C(s32 camNo);
void fn_1_49B8(s32 camNo);
void fn_1_4B9C(HuVecF *posOfs, HuVecF *targetOfs, s32 camNo);
void fn_1_4C30(s32 camNo);
HuVecF fn_1_5094(HuVecF pos, HuVecF target);
void fn_1_5150(HuVecF pos, HuVecF target, s32 camNo);
void fn_1_56D8(OMOBJ *obj);
void fn_1_5718(s32 camNo);
M723_SCREEN *fn_1_7B58(M723_SCREEN *this);
M723_SCREEN *fn_1_7BD8(M723_SCREEN *this, s16 del);
void fn_1_7CB0(M723_SCREEN *this);
void fn_1_7DC4(M723_SCREEN *this);
void fn_1_7F7C(HuVecF *pos, float *far);
void fn_1_8008(M723_SCREEN *this);
void fn_1_8284(M723_SCREEN *this);
void fn_1_82CC(M723_SCREEN *this);
void fn_1_8640(M723_SCREEN *this);
void fn_1_8900(M723_SCREEN *this);
void fn_1_8BF0(M723_SCREEN *this, GXTexMapID map, u32 texMtx, Mtx viewMtx);
void fn_1_8CE4(M723_SCREEN *this, GXTexMapID map, u32 texMtx);
void fn_1_8D30(M723_SCREEN *this, s32 map, u32 texMtx);
void fn_1_8D90(M723_SCREEN *this, GXIndTexStageID stage, GXTexMapID map, GXTexCoordID coord);
void fn_1_8DE0(M723_SCREEN *this, Mtx *mtx);
void fn_1_9390(M723_SCREEN *this);
asm void fn_1_9418(void);
M723_SOLO *fn_1_9420(M723_SOLO *this, s32 playerNo, s16 grpNo);
M723_SOLO *fn_1_94DC(M723_SOLO *this, s16 del);
void fn_1_9554(M723_SOLO *this);
void fn_1_97A8(M723_SOLO *this, u32 mot, u8 forceF, u8 noLoopF, float shift);
void fn_1_985C(M723_SOLO *this);
void fn_1_994C(M723_SOLO *this);
void fn_1_9A60(M723_SOLO *this);
void fn_1_9AD8(M723_SOLO *this);
void fn_1_9B94(M723_SOLO *this);
void fn_1_9E18(M723_SOLO *this);
void fn_1_9E1C(M723_SOLO *this);
void fn_1_A1F4(M723_SOLO *this);
u8 fn_1_A258(M723_SOLO *this);
void fn_1_A684(M723_SOLO *this);
void fn_1_A728(M723_SOLO *this);
void fn_1_A838(M723_SOLO *this);
void fn_1_AD40(M723_SOLO *this);
void fn_1_AD74(M723_SOLO *this);
void fn_1_AD98(void);
M723_TEAM *fn_1_B224(M723_TEAM *this, s32 playerNo, s16 grpNo);
M723_TEAM *fn_1_B2E0(M723_TEAM *this, s16 del);
void fn_1_B358(M723_TEAM *this);
void fn_1_B86C(M723_TEAM *this, u32 mot, u8 forceF, u8 noLoopF, float shift);
void fn_1_B920(M723_TEAM *this);
void fn_1_BA10(M723_TEAM *this);
void fn_1_BD54(M723_TEAM *this);
void fn_1_BE38(M723_TEAM *this);
void fn_1_BE80(M723_TEAM *this);
void fn_1_C268(M723_TEAM *this);
void fn_1_C5F8(M723_TEAM *this);
void fn_1_C5FC(M723_TEAM *this);
void fn_1_CA84(M723_TEAM *this);
u8 fn_1_CAF0(M723_TEAM *this);
u8 fn_1_CCB4(M723_TEAM *this, s32 no);
void fn_1_CDD0(M723_TEAM *this);
void fn_1_CF8C(M723_TEAM *this);
void fn_1_D190(M723_TEAM *this);
void fn_1_D51C(M723_TEAM *this);
void fn_1_D8B8(M723_TEAM *this);
void fn_1_D8EC(M723_TEAM *this);
void fn_1_D910(void);
void *fn_1_11D80(void *this, s16 del);
M723_SHOT *fn_1_11DCC(M723_SHOT *this, s16 grpNo, s16 no);
M723_SHOTWORK *fn_1_11E6C(M723_SHOTWORK *this, s16 del);
M723_SHOT *fn_1_11EC4(M723_SHOT *this, s16 del);
void fn_1_11F58(M723_SHOT *this);
void fn_1_12180(M723_SHOT *this, HuVecF start, HuVecF target);
void fn_1_12354(M723_SHOT *this);
void fn_1_1270C(M723_SHOT *this);
void fn_1_127BC(M723_SHOT *this);
void fn_1_12AAC(M723_SHOT *this);
M723_BANK *fn_1_12AB0(M723_BANK *this, s16 *mdl);
M723_BANK *fn_1_12B54(M723_BANK *this, s16 del);
void fn_1_12BF4(M723_BANK *this);
void fn_1_12D74(M723_BANK *this, s32 no, float z);
void fn_1_12F74(M723_BANK *this);
void fn_1_132AC(M723_BANK *this);
void fn_1_13378(M723_BANK *this);
void fn_1_13444(M723_BANK *this);
void fn_1_1348C(M723_BANK *this);
void fn_1_135A4(M723_BANK *this);
void fn_1_13618(M723_BANK *this);
void fn_1_13750(M723_BANK *this);
M723_SCENE *fn_1_13754(M723_SCENE *this, s16 *mdl);
M723_SCENE *fn_1_137F8(M723_SCENE *this, s16 del);
void fn_1_13934(M723_SCENE *this);
void fn_1_13D44(M723_SCENE *this);
void fn_1_13EF8(M723_SCENE *this, s32 type, float z);
void fn_1_14364(M723_SCENE *this);
void fn_1_14410(M723_SCENE *this);
void fn_1_14458(M723_SCENE *this);
void fn_1_144CC(M723_SCENE *this);
M723_SWIM *fn_1_DA54(M723_SWIM *this, s16 grpNo, s16 *mdl, HuVecF *pos);
M723_SWIM *fn_1_DB2C(M723_SWIM *this, s16 del);
void fn_1_DBC8(M723_SWIM *this);
void fn_1_DDC4(M723_SWIM *this);
u8 fn_1_DFD0(M723_SWIM *this, HuVecF target);
u8 fn_1_E23C(M723_SWIM *this);
u8 fn_1_E244(M723_SWIM *this, HuVecF *pos);
void fn_1_E338(M723_SWIM *this);
void fn_1_E45C(M723_SWIM *this);
void fn_1_E7A0(M723_SWIM *this);
void fn_1_E9F8(M723_SWIM *this);
M723_BOAT *fn_1_ECC0(M723_BOAT *this, s16 *mdl);
M723_BOATWORK *fn_1_ED98(M723_BOATWORK *this, s16 del);
M723_BOATSPOT *fn_1_EE20(M723_BOATSPOT *this, s16 del);
M723_BOATSPOT *fn_1_EE84(M723_BOATSPOT *this, s16 del);
M723_BOATSPOT *fn_1_EEDC(M723_BOATSPOT *this);
M723_BOATBODY *fn_1_EF18(M723_BOATBODY *this, s16 del);
M723_BOAT *fn_1_EF70(M723_BOAT *this, s16 del);
void fn_1_F048(M723_BOAT *this);
void fn_1_F654(M723_BOAT *this, HuVecF force);
void fn_1_F760(M723_BOAT *this, u8 flowF, float scale);
void fn_1_F914(M723_BOAT *this);
void fn_1_FA00(M723_BOAT *this);
void fn_1_FADC(M723_BOAT *this);
void fn_1_FBC8(M723_BOAT *this);
void fn_1_FEBC(M723_BOAT *this);
void fn_1_100B0(M723_BOAT *this);
void fn_1_102E0(M723_BOAT *this);
void fn_1_10890(M723_BOAT *this);
void fn_1_10B74(M723_BOAT *this);
void fn_1_11100(M723_BOAT *this);
void fn_1_11404(M723_BOAT *this);
void fn_1_116A8(M723_BOAT *this);
void fn_1_117A0(M723_BOAT *this);
void fn_1_11AD4(M723_BOAT *this);
void fn_1_145F4(M723_SPLASH *this);
M723_SPLASH *fn_1_145F8(M723_SPLASH *this);
M723_SPLASH *fn_1_1465C(M723_SPLASH *this, s16 del);
void fn_1_146C8(M723_SPLASH *this);
void fn_1_14940(M723_SPLASH *this, HuVecF *pos, HuVecF *vel, s32 kind, float scale, float alpha);
void fn_1_14B38(M723_SPLASH *this, s32 side, s32 kind);
void fn_1_15160(M723_SPLASH *this);
void fn_1_15578(M723_SPLASH *this);
void fn_1_155C0(M723_SPLASH *this);
void fn_1_156A0(M723_SPLASH *this);
void fn_1_15760(M723_SPLASH *this);
void fn_1_157A0(M723_SPLASH *this);
void fn_1_157A4(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_15C98(void);
void fn_1_190(void);
void fn_1_1D4(s16 mode, s16 time);
void fn_1_1F4(s16 mode, s16 time);
void fn_1_1F8(s16 mode, s16 time);
void fn_1_1FC(s16 mode, s16 time);
void fn_1_200(s16 mode, s16 time);
void fn_1_204(s16 mode, s16 time);
void fn_1_208(s16 mode, s16 time);
void fn_1_20C(s16 mode, s16 time);
void fn_1_210(s16 mode, s16 time);
void fn_1_344(s16 mode, s16 time);
M723_BASE *fn_1_3A0(M723_BASE *this, s16 prio, u16 mdlNum, u16 mtnNum);
M723_BASE *fn_1_458(M723_BASE *this, s16 del);
void fn_1_504(OMOBJ *obj);
M723_HOOKMDL *fn_1_54C(M723_HOOKMDL *this, s16 layer);
M723_HOOKMDL *fn_1_5E4(M723_HOOKMDL *this, s16 del);
void fn_1_644(HU3D_MODEL *model, Mtx *mtx);
M723_GAME *fn_1_694(M723_GAME *this);
M723_GAME *fn_1_778(M723_GAME *this, s16 del);
void fn_1_888(M723_GAME *this);
void fn_1_12A0(M723_GAME *this);
void fn_1_18DC(M723_GAME *this);
void fn_1_1BAC(M723_GAME *this);
void fn_1_1C20(M723_GAME *this);
#endif
