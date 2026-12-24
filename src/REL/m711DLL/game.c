#include "REL/m711DLL.h"
#include "REL/m711DLL_vec.h"
#include "game/mg/score.h"

/* m711: a goomba minigame (models kuribo1..kuribo19). This is an engine REL (see lib.c); the
 * game code below is the minigame itself, seven files split at the .ctors static inits
 * (55C, 2DFC, 2F14, 44A4, 628C, AD08, E6A0) kept in one C file. Written from the asm (all-C
 * first), with the helpers it shares with m756 ported from there. */

static inline void *M711_VecData(M711_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M711_VecFree(M711_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_12CF4(data);
}

#define M711_CALLPTMF(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M711_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M711_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))
#define M711_SETSTATE(obj, lbl)      \
    {                                \
        M711_PTMF next = lbl;        \
        (obj)->state = next;         \
    }

/* Angles: degrees to the 16-bit angle unit and back. */
#define M711_DEG2ANG 182.04444444444445
#define M711_ANG2DEG 0.0054931640625

static inline s32 M711_DegToAng(float deg)
{
    return (s32)(M711_DEG2ANG * deg);
}

static inline s32 M711_AngWrap(s32 ang)
{
    return (s32)(u16)(ang - 0x8000) - 0x8000;
}

static inline float M711_AngToDeg(s32 ang)
{
    return M711_ANG2DEG * ang;
}

/* (rand - 0.5) * range * 100: a random coordinate in hundredths. */
static inline float M711_RandSpread(float range)
{
    return 100.0f * (range * (fn_1_224D4() - 0.5f));
}

extern M711_LINKNODE lbl_1_bss_3B4; /* the event listeners (lib.c) */

/* ---- types ---- */

/* The minigame object: core, script thread, object manager, the best record and the record
 * display. */
typedef struct M711_GAME_s {
    M711_MGCORE core; /* 0x000 */
    M711_THREAD thread; /* 0x030 */
    M711_GOBJMAN man; /* 0x368 */
} M711_GAME; /* 0x398 */

/* A goomba in the background crowd (0x4C, in the list at lbl_1_bss_44). It wanders between
 * random points and is drawn by a copy of the crowd model. */
typedef struct M711_KURI_s {
    M711_LINKNODE node; /* 0x00 */
    M711_PTMF state; /* 0x08 */
    HuVecF pos; /* 0x14 */
    HuVecF target; /* 0x20 */
    M711_MODEL model; /* 0x2C */
    u8 pad2E[2];
    float rotY; /* 0x30 */
    float speed; /* 0x34 */
    float speedTarget; /* 0x38 */
    s32 timer; /* 0x3C: frames to the next target */
    s32 unk40; /* 0x40 */
    float turn; /* 0x44 */
    float turnTarget; /* 0x48 */
} M711_KURI;

/* The crowd (0x14, lbl_1_bss_10): a listener with the goomba model the crowd copies. */
typedef struct M711_CROWD_s {
    M711_LISTENER listener; /* 0x00 */
    M711_MODEL model; /* 0x10 */
    u8 pad12[2];
} M711_CROWD;

/* The goomba ring on the stage (0x20, lbl_1_bss_C): a listener with the goombas' motions,
 * the goomba model they copy and the stage model with their spots (kuribo1..kuribo14). */
typedef struct M711_RING_s {
    M711_LISTENER listener; /* 0x00 */
    M711_VECTOR motions; /* 0x10: s16 joint motion ids (0 idle, 1 once, 2 loop) */
    M711_MODEL model; /* 0x1C: the goomba */
    M711_MODEL stage; /* 0x1E */
} M711_RING;

/* A goomba standing on one of the 20 spots of the stage (0x3C, in the list at lbl_1_bss_1D4),
 * facing the far camera, with a shadow drawn by a hook. Hidden until the play starts. */
typedef struct M711_GOOMBA_s {
    M711_LINKNODE node; /* 0x00 */
    M711_PTMF state; /* 0x08 */
    s32 motion; /* 0x14: index of the motion playing, -1 at first */
    M711_MODEL model; /* 0x18 */
    s16 shadow; /* 0x1A: hook model */
    HuVecF pos; /* 0x1C */
    HuVecF rot; /* 0x28 */
    s32 frame; /* 0x34 */
    s32 timer; /* 0x38 */
} M711_GOOMBA; /* 0x3C */

/* The camera (0xB8, lbl_1_bss_20): follows the players along the course, with a shadow
 * scene that frames them and a debug camera. */
typedef struct M711_CAMOBJ_s {
    M711_LISTENER listener; /* 0x00 */
    M711_CAMERA cam; /* 0x10 */
    s32 unk34; /* 0x34 */
    M711_PTMF state; /* 0x38 */
    M711_GOOMBA *focusObj; /* 0x44 */
    s16 motion; /* 0x48: the opening camera motion's model, -1 when none */
    u8 pad4A[2];
    M711_SHADOW *shadow; /* 0x4C */
    s32 focusIdx; /* 0x50: the player the camera follows */
    s32 focusTimer; /* 0x54 */
    HuVecF focusFrom; /* 0x58 */
    HuVecF focus; /* 0x64 */
    float xHi; /* 0x70 */
    float xLo; /* 0x74 */
    float xHiTarget; /* 0x78 */
    float xLoTarget; /* 0x7C */
    float yHi; /* 0x80 */
    float yLo; /* 0x84 */
    float yHiTarget; /* 0x88 */
    float yLoTarget; /* 0x8C */
    M711_DEBUGCAM debug; /* 0x90 */
} M711_CAMOBJ;

/* The effect sprites (0x18, lbl_1_bss_14): two particle sprites. */
typedef struct M711_SPRITES_s {
    M711_LISTENER listener; /* 0x00 */
    ANIMDATA *anims[2]; /* 0x10 */
} M711_SPRITES;

/* A spray of particles thrown up and falling (0x28, in the list at lbl_1_bss_30C). */
typedef struct M711_SPRAY_s {
    M711_LINKNODE node; /* 0x00 */
    s16 model; /* 0x08: particle model */
    u8 padA[2];
    HuVecF pos; /* 0x0C */
    HuVecF vel; /* 0x18 */
    s32 unk24; /* 0x24 */
} M711_SPRAY;

/* A white streak flying past the camera (0x28, in the list at lbl_1_bss_290), drawn by its
 * hook as a thin triangle along its velocity; deleted after 64 frames. (Same list code as
 * m756's ripples, hence the type name.) */
typedef struct M711_RIPPLE_s {
    M711_LINKNODE node; /* 0x00 */
    M711_MODEL model; /* 0x08: drawn by its hook */
    u8 padA[2];
    HuVecF pos; /* 0x0C */
    HuVecF vel; /* 0x18 */
    s32 frame; /* 0x24 */
} M711_RIPPLE;
typedef M711_RIPPLE M711_STREAK;

/* The stage (0x20, lbl_1_bss_18): seven models. */
typedef struct M711_STAGE_s {
    M711_LISTENER listener; /* 0x00 */
    M711_MODEL models[7]; /* 0x10 */
} M711_STAGE;

/* Something floating at the sides of the course, wobbling (0x34, in the list at
 * lbl_1_bss_344). */
typedef struct M711_FLOATER_s {
    M711_LINKNODE node; /* 0x00 */
    HuVecF pos; /* 0x08 */
    HuVecF phase; /* 0x14: x and z phases in degrees */
    HuVecF speed; /* 0x20: degrees per frame */
    M711_MODEL model; /* 0x2C */
    u8 pad2E[2];
    s32 unk30; /* 0x30 */
} M711_FLOATER;

/* A player (0x100, in the list at lbl_1_bss_36C): rides down the ramp on a board, leaves
 * it at the lip and glides as far as possible before dropping into the water. */
typedef struct M711_JUMPER_s {
    M711_LINKNODE node; /* 0x00 */
    float score; /* 0x08: the distance */
    u8 done; /* 0x0C: in the water */
    u8 winner; /* 0x0D */
    u8 padE[2];
    s32 padNo; /* 0x10: -1 for a computer player */
    HuVecF pos; /* 0x14 */
    HuVecF fallPos; /* 0x20: where the board fell */
    HuVecF dispPos; /* 0x2C */
    HuVecF prevPos; /* 0x38 */
    M711_PTMF state; /* 0x44 */
    s32 playerNo; /* 0x50: unused */
    s32 no; /* 0x54 */
    s32 charNo; /* 0x58 */
    s32 motion; /* 0x5C */
    s32 comDif; /* 0x60 */
    M711_MODEL chr; /* 0x64 */
    M711_MODEL board; /* 0x66 */
    M711_MODEL shadow; /* 0x68 */
    M711_MODEL splash; /* 0x6A */
    u8 onBoard; /* 0x6C */
    u8 pad6D[3];
    float motTime; /* 0x70 */
    s32 unk74; /* 0x74 */
    s32 frame; /* 0x78 */
    s32 vibTimer; /* 0x7C */
    u8 splashed; /* 0x80 */
    u8 pad81[3];
    float yaw; /* 0x84 */
    float fallYaw; /* 0x88 */
    float pitch; /* 0x8C */
    float fallPitch; /* 0x90 */
    u32 pad94;
    float maxZ; /* 0x98 */
    u32 pad9C;
    double speed; /* 0xA0: forward, per frame */
    double rise; /* 0xA8: upward, per frame */
    double speedSec; /* 0xB0 */
    double riseSec; /* 0xB8 */
    HuVecF vel; /* 0xC0 */
    u8 unkCC; /* 0xCC */
    u8 comJumped; /* 0xCD */
    u8 padCE[2];
    float comStartZ; /* 0xD0 */
    float comPitch; /* 0xD4 */
    float comJumpY; /* 0xD8 */
    float comDecay; /* 0xDC */
    float comOfs; /* 0xE0 */
    float comGain; /* 0xE4 */
    float comStick; /* 0xE8 */
    float attack; /* 0xEC: angle between the pitch and the flight path */
    M711_VECTOR motions; /* 0xF0: s16 */
    u32 padFC;
} M711_JUMPER;

/* One player's score box (0x28). */
typedef struct M711_SCOREENT_s {
    HUSPR_GROUPID box; /* 0x00 */
    u8 pad2[2];
    MGSCORE *score; /* 0x04 */
    float unk8; /* 0x08 */
    s32 charNo; /* 0x0C */
    s32 value; /* 0x10: distance jumped */
    float boxX; /* 0x14 */
    float boxY; /* 0x18 */
    float numX; /* 0x1C */
    float numY; /* 0x20 */
    float width; /* 0x24 */
} M711_SCOREENT;

/* The four score boxes (0xB4, lbl_1_bss_28). */
struct M711_SCORE_s {
    M711_LISTENER listener; /* 0x00 */
    u8 shown; /* 0x10 */
    u8 pad11[3];
    M711_SCOREENT ent[4]; /* 0x14 */
};
typedef struct M711_SCORE_s M711_SCORE;

/* The record to beat, shown at the top (0x30, lbl_1_bss_24). */
typedef struct M711_RECORD_s {
    M711_LISTENER listener; /* 0x00 */
    u8 active; /* 0x10 */
    u8 wide; /* 0x11 */
    u8 pad12[2];
    s32 value; /* 0x14 */
    u8 growing; /* 0x18 */
    u8 pad19[3];
    float scale; /* 0x1C */
    ANIMDATA *frameAnim; /* 0x20 */
    ANIMDATA *unitAnim; /* 0x24 */
    HUSPR_GROUPID frameGrp; /* 0x28 */
    HUSPR_GROUPID unitGrp; /* 0x2A */
    MGSCORE *score; /* 0x2C */
} M711_RECORD;

/* The water under the course (0x130, lbl_1_bss_14): the frame drawn so far, bent by two
   scrolling ripple layers. */
typedef struct M711_WATER_s {
    M711_LISTENER listener; /* 0x00 */
    M711_MODEL model; /* 0x10: drawn by its hook */
    u8 pad12[2];
    GXTexObj screenTex; /* 0x14 */
    GXTexObj rippleTex; /* 0x34 */
    M711_VECTOR screenBuf; /* 0x54: u8 */
    void *rippleData; /* 0x60 */
    ANIMDATA *rippleAnim; /* 0x64 */
    Mtx mtx[4]; /* 0x68 */
    float scrollX; /* 0x128 */
    float scrollY; /* 0x12C */
} M711_WATER;


/* ---- prototypes ---- */
/* A particle effect (0x10) in one of the effect lists (as in m748 and m779). */
typedef struct M711_EFFECT_s {
    M711_LINKNODE node; /* 0x00 */
    s16 model; /* 0x08: particle model */
    u8 padA[2];
    s32 unkC; /* 0x0C */
} M711_EFFECT;
typedef M711_EFFECT M711_CATCHFX;


/* From m748 (twins of its score and player functions). */
/* The four score boxes. */
typedef struct M711_SCORES_s {
    M711_LISTENER listener; /* 0x00 */
    u8 shown; /* 0x10 */
    u8 pad11;
    u8 slide; /* 0x12: slide off at the end */
    u8 ended; /* 0x13 */
    M711_SCOREENT ent[4]; /* 0x14 */
} M711_SCORES;

/* One of the four players on the field. */
typedef struct M711_RACER_s {
    M711_LINKNODE node; /* 0x00 */
    M711_PTMF state; /* 0x08 */
    s32 no; /* 0x14: player number */
    s32 charNo; /* 0x18 */
    s32 padNo; /* 0x1C: -1 for a computer player */
    s32 unk20; /* 0x20 */
    s32 dif; /* 0x24: computer difficulty */
    float rotY; /* 0x28 */
    float speed; /* 0x2C */
    s32 unk30; /* 0x30 */
    s32 unk34; /* 0x34 */
    HuVecF knock; /* 0x38: push after a bump */
    float unk44; /* 0x44 */
    u8 jump; /* 0x48 */
    u8 pad49[3];
    HuVecF tilt; /* 0x4C */
    HuVecF pos; /* 0x58 */
    HuVecF oldPos; /* 0x64 */
    HuVecF move; /* 0x70 */
    HuVecF unk7C; /* 0x7C */
    M711_MODEL model; /* 0x88: the ride */
    M711_MODEL chr; /* 0x8A: the character on it */
    u8 winner; /* 0x8C */
    u8 pad8D[3];
    s32 score; /* 0x90 */
    s32 unk94; /* 0x94 */
    s32 unk98; /* 0x98 */
    s32 target; /* 0x9C */
    HuVecF goal; /* 0xA0: where a computer player is heading */
    s32 unkAC; /* 0xAC */
    s32 unkB0; /* 0xB0 */
    M711_VECTOR path; /* 0xB4 */
} M711_RACER;

/* The camera director (0x540, lbl_1_bss_24): plays the course camera motions; during play it
 * follows motion 0x5A0009 along a path sampled into 101 points and sends goombas flying in
 * front of it. finished is set when the play motion ends. */
typedef struct M711_CAMDIR_s {
    M711_LISTENER listener; /* 0x00 */
    M711_CAMERA cam; /* 0x10 */
    u8 active; /* 0x34: throws goombas */
    u8 finished; /* 0x35 */
    u8 pad36[2];
    s32 frame; /* 0x38 */
    M711_PTMF state; /* 0x3C */
    s32 unk48; /* 0x48 */
    s16 motion; /* 0x4C */
    u8 pad4E[2];
    M711_SHADOW *shadow; /* 0x50 */
    HuVecF path[101]; /* 0x54: camera points along the play motion */
    float maxTime; /* 0x510 */
    float endTime; /* 0x514: motion time where the camera drops to 270 */
    M711_DEBUGCAM debug; /* 0x518 */
} M711_CAMDIR; /* 0x540 */

extern M711_CAMDIR *lbl_1_bss_24;
extern void *lbl_1_data_17C[5]; /* the listener base vtable (file 2) */
int printf(const char *fmt, ...);
extern M711_SPRITES *lbl_1_bss_14;

/* data */
extern void *lbl_1_data_0[12];
extern s32 lbl_1_bss_0;
extern s32 lbl_1_bss_4;
extern s32 lbl_1_bss_8;
extern M711_RING *lbl_1_bss_C;
extern s32 lbl_1_bss_30;
extern s32 lbl_1_bss_34;
extern s32 lbl_1_bss_38;
extern HuVecF lbl_1_bss_3C[33];
extern M711_DTORLINK lbl_1_bss_1C8;
extern M711_LINKNODE lbl_1_bss_1D4;
extern u8 lbl_1_bss_1DC;
extern char *lbl_1_data_DC[20];
extern M711_PTMF lbl_1_data_12C;
extern M711_PTMF lbl_1_data_138;
extern M711_PTMF lbl_1_data_144;
extern M711_PTMF lbl_1_data_150;
extern M711_PTMF lbl_1_data_15C;
extern void *lbl_1_data_168[5];
extern s32 lbl_1_bss_1E0;
extern s32 lbl_1_bss_1E4;
extern s32 lbl_1_bss_1E8;
extern M711_FITTARGET lbl_1_bss_1F0[4];
extern s16 lbl_1_bss_232;
extern M711_PTMF lbl_1_data_208;
extern M711_PTMF lbl_1_data_214;
extern M711_PTMF lbl_1_data_220;
extern M711_PTMF lbl_1_data_22C;
extern M711_PTMF lbl_1_data_254;
extern M711_PTMF lbl_1_data_260;
extern M711_PTMF lbl_1_data_26C;
extern M711_PTMF lbl_1_data_278;
extern void *lbl_1_data_284[5];
extern const M711_CAMQUAT lbl_1_rodata_B0;
extern const HuVecF lbl_1_rodata_CC;
extern const HuVecF lbl_1_rodata_10C;
extern M711_DTORLINK lbl_1_bss_238;
extern M711_LINKNODE lbl_1_bss_244;
extern float lbl_1_bss_24C;
extern s8 lbl_1_bss_250;
extern M711_DTORLINK lbl_1_bss_254;
extern M711_LINKNODE lbl_1_bss_260;
extern float lbl_1_bss_268;
extern s8 lbl_1_bss_26C;
extern M711_DTORLINK lbl_1_bss_270;
extern M711_LINKNODE lbl_1_bss_27C;
extern M711_DTORLINK lbl_1_bss_284;
extern M711_LINKNODE lbl_1_bss_290;
extern const u32 lbl_1_rodata_128[2];
extern const HuVecF lbl_1_rodata_148;
extern const HuVecF lbl_1_rodata_178;
extern const u32 lbl_1_rodata_184[9];
extern void *lbl_1_data_2D0[6];

/* prototypes */
M711_GAME *fn_1_0(M711_GAME *game);
M711_GAME *fn_1_68(M711_GAME *game, s16 del);
void fn_1_F4(M711_GAME *game);
void fn_1_244(M711_GAME *game);
void fn_1_280(M711_GAME *game);
void fn_1_3B8(M711_GAME *game);
u8 fn_1_4E4(M711_GAME *game);
void fn_1_520(M711_GAME *game);
void fn_1_524(M711_GAME *game);
float fn_1_548(float sec);
void fn_1_55C(void);
void fn_1_5F8(void *thread);
void fn_1_600(void *thread, s16 del);
M711_RING *fn_1_608(M711_RING *ring);
M711_MODEL *fn_1_904(M711_MODEL *model, s16 del);
M711_VECTOR *fn_1_964(M711_VECTOR *vec, s16 del);
M711_VECTOR *fn_1_9F8(M711_VECTOR *vec, s16 del);
s16 fn_1_A84(M711_RING *ring, u32 dataNum);
M711_RING *fn_1_B1C(M711_RING *ring, s16 del);
void fn_1_C60(M711_RING *ring);
void fn_1_C80(M711_RING *ring, HuVecF *pos, s32 spot);
void fn_1_CE0(M711_RING *ring, s32 ch);
M711_GOOMBA *fn_1_D08(M711_GOOMBA *goomba, M711_MODEL *src, HuVecF *pos);
M711_LINKNODE *fn_1_F3C(M711_LINKNODE *node, s16 del);
M711_GOOMBA *fn_1_F94(M711_GOOMBA *goomba, s16 del);
void fn_1_1020(void);
void fn_1_1034(void);
void fn_1_1128(void);
void fn_1_1158(M711_GOOMBA *goomba);
void fn_1_11A4(M711_GOOMBA *goomba);
void fn_1_1204(M711_GOOMBA *goomba, s32 motion, u8 once);
void fn_1_12D4(M711_GOOMBA *goomba);
void fn_1_1694(M711_GOOMBA *goomba);
void fn_1_1A68(M711_GOOMBA *goomba);
void fn_1_1E58(M711_GOOMBA *goomba);
void fn_1_222C(M711_GOOMBA *goomba);
void fn_1_22E8(HU3D_MODEL *model, Mtx *mtx);
void fn_1_2330(M711_GOOMBA *goomba, Mtx *mtx);
void fn_1_2360(M711_GOOMBA *goomba, Mtx *mtx);
M711_VECTOR *fn_1_25EC(M711_VECTOR *vec, s16 del);
s16 *fn_1_2670(M711_VECTOR *vec, u32 i);
void fn_1_26E8(M711_VECTOR *vec, s16 *pos, u32 num, s16 *value);
void fn_1_2A98(M711_VECTOR *vec, u32 num);
void *fn_1_2BC0(void *obj, s16 del);
M711_LISTENER *fn_1_2C1C(M711_LISTENER *listener, s16 del);
M711_LINKNODE *fn_1_2C88(M711_LINKNODE *node, s16 del);
void fn_1_2CE0(M711_GAME *game);
M711_LINKNODE *fn_1_2CE4(M711_LINKNODE *node, s16 del);
void fn_1_2D3C(M711_LINKNODE *head, void (*func)(void *));
void fn_1_2D9C(M711_LINKNODE *it, M711_LINKNODE *end, void (*func)(void *));
void fn_1_2DFC(void);
void ObjectSetup(void);
void fn_1_2F14(void);
M711_CAMDIR *fn_1_2F94(M711_CAMDIR *cam);
void fn_1_30F0(M711_CAMDIR *cam, s16 del);
void fn_1_31D8(M711_CAMDIR *cam);
void fn_1_3254(M711_CAMDIR *cam);
void fn_1_32D0(M711_CAMDIR *cam);
void fn_1_34F8(M711_CAMDIR *cam);
void fn_1_34FC(M711_CAMDIR *cam);
M711_VECTOR *fn_1_3634(M711_VECTOR *vec, s16 del);
M711_VECTOR *fn_1_36C8(M711_VECTOR *vec, s16 del);
void fn_1_3754(M711_CAMDIR *cam);
void fn_1_3758(M711_CAMDIR *cam);
void fn_1_392C(M711_CAMDIR *cam, s32 ch);
void fn_1_3AF8(M711_CAMDIR *cam);
void fn_1_3C4C(M711_CAMDIR *cam, HuVecF *out, float t);
void fn_1_3DA0(M711_CAMDIR *cam, Mtx mtx, HuVecF *pos);
void fn_1_3E38(M711_CAMDIR *cam, Mtx mtx, HuVecF *pos);
void fn_1_3EB4(M711_CAMDIR *cam, u32 dataNum);
void fn_1_3FD4(M711_CAMDIR *cam);
void *fn_1_400C(void *obj, s16 del);
M711_VECTOR *fn_1_4068(M711_VECTOR *vec, s16 del);
void fn_1_44A4(void);
M711_FITTARGET *fn_1_44E0(M711_FITTARGET *t);
M711_SPRITES *fn_1_44E4(M711_SPRITES *spr);
M711_SPRITES *fn_1_45C8(M711_SPRITES *spr, s16 del);
ANIMDATA *fn_1_46A0(s32 no);
void fn_1_46D8(M711_SPRITES *spr, s32 ch);
void fn_1_46F0(M711_SPRITES *spr);
M711_EFFECT *fn_1_471C(M711_EFFECT *eff, HuVecF *pos);
M711_LINKNODE *fn_1_47FC(M711_LINKNODE *node, s16 del);
M711_SPRAY *fn_1_4854(M711_SPRAY *spray, s16 del);
void fn_1_48BC(void);
void fn_1_498C(void);
void fn_1_49BC(M711_EFFECT *eff);
void fn_1_4A40(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M711_EFFECT *fn_1_4C48(M711_EFFECT *eff, HuVecF *pos);
M711_LINKNODE *fn_1_4D28(M711_LINKNODE *node, s16 del);
M711_SPRAY *fn_1_4D80(M711_SPRAY *spray, s16 del);
void fn_1_4DE8(void);
void fn_1_4EB8(void);
void fn_1_4EE8(M711_EFFECT *eff);
void fn_1_4F6C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M711_CATCHFX *fn_1_51D4(M711_CATCHFX *fx, HuVecF *pos);
M711_LINKNODE *fn_1_52CC(M711_LINKNODE *node, s16 del);
M711_SPRAY *fn_1_5324(M711_SPRAY *spray, s16 del);
void fn_1_538C(void);
void fn_1_545C(void);
void fn_1_548C(M711_EFFECT *eff);
void fn_1_5510(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M711_STREAK *fn_1_57CC(M711_STREAK *streak, HuVecF *pos, HuVecF *vel);
M711_LINKNODE *fn_1_5894(M711_LINKNODE *node, s16 del);
M711_RIPPLE *fn_1_58EC(M711_RIPPLE *ripple, s16 del);
void fn_1_5970(HU3D_MODEL *model, Mtx *mtx);
void fn_1_59B4(void);
void fn_1_5AA0(void);
void fn_1_5AD0(M711_RIPPLE *ripple);
void fn_1_5AF8(M711_STREAK *streak);
void fn_1_5BB0(M711_STREAK *streak, Mtx *mtx);
void *fn_1_5EA8(void *obj, s16 del);
void fn_1_5F04(M711_LINKNODE *head, void (*func)(void *));
void fn_1_5F64(M711_LINKNODE *head, void (*func)(void *));
void fn_1_5FC4(M711_LINKNODE *head, void (*func)(void *));
void fn_1_6024(M711_LINKNODE *list, void (*func)(M711_LINKNODE *));
M711_LINKNODE *fn_1_6114(M711_LINKNODE *node, s16 del);
void fn_1_616C(M711_LINKNODE *it, M711_LINKNODE *end, void (*func)(void *));
void fn_1_61CC(M711_LINKNODE *it, M711_LINKNODE *end, void (*func)(void *));
void fn_1_622C(M711_LINKNODE *it, M711_LINKNODE *end, void (*func)(void *));
void fn_1_628C(void);
M711_LINKNODE *fn_1_6368(M711_LINKNODE *node, s16 del);
M711_LINKNODE *fn_1_63C0(M711_LINKNODE *node, s16 del);
M711_LINKNODE *fn_1_6418(M711_LINKNODE *node, s16 del);
void *fn_1_6C14(void *obj, s16 del);
u8 fn_1_6C70(void);
void fn_1_6CF8(void);
s16 fn_1_7340(M711_JUMPER *jumper, u32 dataNum);
void fn_1_78A0(M711_JUMPER *jumper);
u8 fn_1_7AE0(void);
void fn_1_7CF0(M711_JUMPER *jumper);
void fn_1_7D34(M711_JUMPER *jumper);
void fn_1_7D64(M711_JUMPER *jumper);
void fn_1_7DA8(M711_JUMPER *jumper);
void fn_1_7E68(M711_RIPPLE *ripple);
void fn_1_7FE8(M711_JUMPER *jumper, s32 motion, u8 once);
void fn_1_9018(M711_JUMPER *jumper);
BOOL fn_1_9140(M711_RACER *racer, HuVecF *a, HuVecF *b, HuVecF *pushA, HuVecF *pushB);
void fn_1_9B38(HuVecF *pos);
float fn_1_ABE8(HuVecF *pos);
M711_LINKNODE *fn_1_ACB0(M711_LINKNODE *node, s16 del);
M711_LINKNODE *fn_1_ADAC(M711_LINKNODE *node, s16 del);
void fn_1_AE04(M711_LINKNODE *head, void (*func)(void *));
void fn_1_AE64(M711_LINKNODE *it, M711_LINKNODE *end, void (*func)(void *));
void fn_1_AF80(M711_SCORE *scores, s32 no, u8 icon, float x, float y, float w, float h);
void fn_1_B190(M711_SCORES *scores, s32 no, s32 charNo);
void fn_1_B4CC(M711_SCORES *scores, s32 no, s32 value);
void fn_1_B4DC(M711_SCORES *scores, s32 no);
void fn_1_B68C(M711_SCORE *scores, s32 ch);
M711_SCORE *fn_1_B6C8(M711_SCORE *scores, s16 del);
void *fn_1_B764(void *obj, s16 del);
M711_WATER *fn_1_B7C0(M711_WATER *water);
M711_VECTOR *fn_1_B9D0(M711_VECTOR *vec, s16 del);
M711_VECTOR *fn_1_BA64(M711_VECTOR *vec, s16 del);
M711_WATER *fn_1_BAF0(M711_WATER *water, s16 del);
void fn_1_BC0C(M711_WATER *water, s32 ch);
void fn_1_BC24(HuVecF *pos, float *far);
void fn_1_BC94(M711_WATER *water);
void fn_1_BF4C(HU3D_MODEL *model, Mtx *mtx);
void fn_1_BF84(M711_WATER *water, s32 texMap, s32 texMtx, Mtx *mtx);
void fn_1_C09C(M711_WATER *water, s32 texMap, s32 texMtx);
void fn_1_C0E8(M711_WATER *water, s32 texMap, s32 texMtx);
void fn_1_C148(M711_WATER *water, s32 stage, s32 texMap, s32 texCoord);
void fn_1_C198(M711_WATER *water, Mtx *view);
void fn_1_C754(M711_WATER *water);
M711_VECTOR *fn_1_C7DC(M711_VECTOR *vec, s16 del);
void fn_1_C860(M711_VECTOR *vec, u32 num, void *value);
void *fn_1_C958(void *obj, s16 del);
M711_LINKNODE *fn_1_D4AC(M711_LINKNODE *node, s16 del);
M711_RIPPLE *fn_1_D504(M711_RIPPLE *ripple, s16 del);
void fn_1_D588(void);
void fn_1_D674(void);
void fn_1_D6A4(M711_KURI *kuri);
void fn_1_E510(void *obj);
void *fn_1_E584(void *obj, s16 del);
void fn_1_E5E0(M711_LINKNODE *head, void (*func)(void *));
void fn_1_E640(M711_LINKNODE *it, M711_LINKNODE *end, void (*func)(void *));
void fn_1_E6A0(void);
M711_LINKNODE *fn_1_E6F8(M711_LINKNODE *node, s16 del);
void *fn_1_1680(); /* not written yet */
void *fn_1_1748(); /* not written yet */
void *fn_1_175C(); /* not written yet */
void *fn_1_17BC(); /* not written yet */
void *fn_1_1BC0(); /* not written yet */
void *fn_1_1C54(); /* not written yet */
void *fn_1_1CE0(); /* not written yet */
void *fn_1_1D78(); /* not written yet */
void *fn_1_1EBC(); /* not written yet */
void *fn_1_1F3C(); /* not written yet */
void *fn_1_2120(); /* not written yet */
void *fn_1_2178(); /* not written yet */
void *fn_1_2204(); /* not written yet */
void *fn_1_22F8(); /* not written yet */
void *fn_1_2328(); /* not written yet */
void *fn_1_246C(); /* not written yet */
void *fn_1_253C(); /* not written yet */
void *fn_1_28FC(); /* not written yet */
void *fn_1_290(); /* not written yet */
void *fn_1_2CD0(); /* not written yet */
void *fn_1_30C0(); /* not written yet */
void *fn_1_3494(); /* not written yet */
void *fn_1_3550(); /* not written yet */
void *fn_1_3598(); /* not written yet */
void *fn_1_35C8(); /* not written yet */
void *fn_1_3854(); /* not written yet */
void *fn_1_38D8(); /* not written yet */
void *fn_1_3950(); /* not written yet */
void *fn_1_3D00(); /* not written yet */
void *fn_1_3E28(); /* not written yet */
void *fn_1_3E84(); /* not written yet */
void *fn_1_3EE4(); /* not written yet */
void *fn_1_4054(); /* not written yet */
void *fn_1_4A20(); /* not written yet */
void *fn_1_4AB4(); /* not written yet */
void *fn_1_4C8(); /* not written yet */
void *fn_1_5438(); /* not written yet */
void *fn_1_5778(); /* not written yet */
void *fn_1_57D4(); /* not written yet */
void *fn_1_5858(); /* not written yet */
void *fn_1_5C6C(); /* not written yet */
void *fn_1_5C70(); /* not written yet */
void *fn_1_5E24(); /* not written yet */
void *fn_1_5E5C(); /* not written yet */
void *fn_1_5FDC(); /* not written yet */
void *fn_1_601C(); /* not written yet */
void *fn_1_6084(); /* not written yet */
void *fn_1_6154(); /* not written yet */
void *fn_1_65CC(); /* not written yet */
void *fn_1_6628(); /* not written yet */
void *fn_1_6680(); /* not written yet */
void *fn_1_6704(); /* not written yet */
void *fn_1_6748(); /* not written yet */
void *fn_1_6834(); /* not written yet */
void *fn_1_6864(); /* not written yet */
void *fn_1_68A4(); /* not written yet */
void *fn_1_6D9C(); /* not written yet */
void *fn_1_6DC4(); /* not written yet */
void *fn_1_6E20(); /* not written yet */
void *fn_1_6E80(); /* not written yet */
void *fn_1_6F70(); /* not written yet */
void *fn_1_6FC8(); /* not written yet */
void *fn_1_73BC(); /* not written yet */
void *fn_1_7460(); /* not written yet */
void *fn_1_7734(); /* not written yet */
void *fn_1_864(); /* not written yet */
void *fn_1_868(); /* not written yet */
void *fn_1_87C0(); /* not written yet */
void *fn_1_88C(); /* not written yet */
void *fn_1_9074(); /* not written yet */
void *fn_1_90C(); /* not written yet */
void *fn_1_920(); /* not written yet */
void *fn_1_928(); /* not written yet */
void *fn_1_930(); /* not written yet */
void *fn_1_AEC4(); /* not written yet */
void *fn_1_B84(); /* not written yet */
void *fn_1_C9B4(); /* not written yet */
void *fn_1_E9C(); /* not written yet */
void *fn_1_FE0(); /* not written yet */

/* ---- File 1 (0x0-0x5DC): the minigame object and its script ---- */

void *lbl_1_data_0[12] = { NULL, NULL, fn_1_68, fn_1_F4, fn_1_244, fn_1_524, NULL, NULL, fn_1_600, fn_1_5F8, fn_1_520, fn_1_280 };

M711_GAME *fn_1_0(M711_GAME *game)
{
    fn_1_1EC2C(&game->core);
    fn_1_250B0(&game->thread, 0x8000);
    game->core.vtbl = lbl_1_data_0;
    game->thread.vtbl = lbl_1_data_0 + 6;
    fn_1_1BAE8(&game->man);
    return game;
}

/* from m756DLL/game:fn_1_290 */
M711_GAME *fn_1_68(M711_GAME *game, s16 del)
{
    if (game) {
        game->core.vtbl = lbl_1_data_0;
        game->thread.vtbl = lbl_1_data_0 + 6;
        fn_1_1BBF8(&game->man, -1);
        fn_1_2512C(&game->thread, 0);
        fn_1_1ECB0(&game->core, 0);
        if (del > 0) {
            fn_1_12CF4(game);
        }
    }
    return game;
}

/* Creates the minigame's objects. */
void fn_1_F4(M711_GAME *game)
{
    void *obj;
    s32 i;

    fn_1_22420(OSGetTick());
    obj = fn_1_12BF4(0x28);
    if (obj) {
        obj = fn_1_65CC(obj);
    }
    obj = fn_1_12BF4(0x540);
    if (obj) {
        obj = fn_1_2F94(obj);
    }
    obj = fn_1_12BF4(0x130);
    if (obj) {
        obj = fn_1_B7C0(obj);
    }
    obj = fn_1_12BF4(0x18);
    if (obj) {
        obj = fn_1_44E4(obj);
    }
    obj = fn_1_12BF4(0xB4);
    if (obj) {
        obj = fn_1_AEC4(obj);
    }
    obj = fn_1_12BF4(0x20);
    if (obj) {
        obj = fn_1_C9B4(obj);
    }
    obj = fn_1_12BF4(0x20);
    if (obj) {
        obj = fn_1_608(obj);
    }
    for (i = 0; i < 4; i++) {
        obj = fn_1_12BF4(0xF4);
        if (obj) {
            obj = fn_1_6D9C(obj, i);
        }
    }
}

/* from m756DLL/game:fn_1_4C8 */
void fn_1_244(M711_GAME *game)
{
    fn_1_251D8(&game->thread, 0);
    fn_1_1EA34();
    fn_1_73BC();
    fn_1_1C0AC();
}

/* The script: channel 0 is the opening, 1 the start, 2 the game (the music fades once the
 * play ends) until the timer runs out, then the finish (fn_1_3B8). */
void fn_1_280(M711_GAME *game)
{
    s32 stream;
    u8 faded;
    s32 se;

    fn_1_EBD0(1, 0x30, 0x50, 1.2f);
    fn_1_1E910(0);
    fn_1_1F548();
    while (!fn_1_1E9A8()) {
        fn_1_2525C(&game->thread, 0);
    }
    stream = HuAudBGMPlay(0x36);
    fn_1_1E910(1);
    fn_1_1F1AC();
    while (!fn_1_1F26C()) {
        fn_1_2525C(&game->thread, 0);
    }
    faded = FALSE;
    fn_1_1E910(2);
    fn_1_EB50(0x54A);
    se = fn_1_EB50(0x54E);
    while (!fn_1_4E4(game)) {
        if (!faded && fn_1_6C70()) {
            faded = TRUE;
            HuAudSStreamFadeOut(stream, 1000);
            fn_1_1F20C();
        }
        fn_1_2525C(&game->thread, 0);
    }
    fn_1_EB78(se);
    fn_1_3B8(game);
    fn_1_1F5A0();
    while (TRUE) {
        fn_1_2525C(&game->thread, -1);
    }
}

/* The finish: waits 1.5 seconds, channel 3, then the results on channel 4. */
void fn_1_3B8(M711_GAME *game)
{
    s32 i;
    u8 win;
    s16 jingle;

    for (i = 0; i < fn_1_548(1.5f); i++) {
        fn_1_2525C(&game->thread, 0);
    }
    fn_1_1E910(3);
    fn_1_1F5C8(game ? &game->thread : NULL);
    fn_1_7460();
    if (_CheckFlag(0x30002)) {
        return;
    }
    fn_1_7734();
    fn_1_1E910(4);
    fn_1_1F628(game ? &game->thread : NULL);
    win = fn_1_7AE0();
    if (win) {
        jingle = 0x6A;
    }
    else {
        jingle = 0x68;
    }
    HuAudJinglePlay(jingle);
    fn_1_1F2E8();
    while (!fn_1_1F26C()) {
        fn_1_2525C(&game->thread, 0);
    }
}

/* TRUE once the camera's play motion has ended. */
u8 fn_1_4E4(M711_GAME *game)
{
    M711_CAMDIR *cam = lbl_1_bss_24;
    return cam->finished;
}

/* from m756DLL/game:fn_1_864 */
void fn_1_520(M711_GAME *game) { }
/* from m756DLL/game:fn_1_868 */
void fn_1_524(M711_GAME *game)
{
    fn_1_6CF8();
    fn_1_1EAA4();
}
/* from m756DLL/game:fn_1_1748 */
float fn_1_548(float sec)
{
    return 60.0f * sec;
}

s32 lbl_1_bss_0;
s32 lbl_1_bss_4;
s32 lbl_1_bss_8;

/* from m756DLL/game:fn_1_88C */
void fn_1_55C(void)
{
    lbl_1_bss_0 = fn_1_5F0(2);
    lbl_1_bss_4 = fn_1_5DC(3.5);
    lbl_1_bss_8 = fn_1_5DC(3.5);
}

/* Inline helpers shared by several functions (ported from m756 where the code is the same). */

static inline void M711_KuriDelete(M711_KURI *kuri)
{
    if (&kuri->model && &kuri->model) {
        fn_1_1FCE4(&kuri->model, -1);
    }
    if (kuri) {
        fn_1_1DF40(&kuri->node, 0);
    }
    fn_1_12CF4(kuri);
}

/* Picks the next point to walk to, the time to get there and the walking speed. */
static inline void M711_KuriRetarget(M711_KURI *kuri)
{
    float time = fn_1_5F0(2);
    float perSec;
    time = fn_1_224D4() * time;
    kuri->timer = fn_1_5F0(1) + time;
    kuri->target.x = M711_RandSpread(30.0f);
    kuri->target.z = 100.0f * (60.0f + 40.0f * (fn_1_224D4() - 0.5f));
    kuri->target.y = 0.0f;
    perSec = 60 / fn_1_5F0(1);
    kuri->turnTarget = 0.1 * perSec + perSec * fn_1_224D4();
    kuri->speedTarget = 1.5f + fn_1_224D4();
}

static inline void M711_GoombaDelete(M711_GOOMBA *goomba)
{
    Hu3DModelKill(goomba->shadow);
    if (&goomba->model && &goomba->model) {
        fn_1_1FCE4(&goomba->model, -1);
    }
    if (goomba) {
        fn_1_1DF40(&goomba->node, 0);
    }
}

/* Plays motion i of the ring (once, or looped), shifting over 8 frames, unless it plays. */
static inline void M711_GoombaMotion(M711_GOOMBA *goomba, s32 motion, u8 once)
{
    M711_RING *ring = lbl_1_bss_C;
    s16 id = goomba->model.id;
    s16 *mot = fn_1_2670(&ring->motions, motion);
    s16 motId = *mot;
    if (goomba->motion != motion) {
        u32 attr;
        Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
        if (!once) {
            attr = HU3D_MOTATTR_LOOP;
        }
        else {
            attr = HU3D_MOTATTR_NONE;
        }
        Hu3DMotionShiftSet(id, motId, 0.0f, 8.0f, attr);
        goomba->motion = motion;
    }
}

/* What a goomba does next: on channel 3 it cheers; otherwise a random pick of a hop (once),
 * a looped dance for one to two seconds, or standing idle for one to two seconds. */
static inline void M711_GoombaNext(M711_GOOMBA *goomba)
{
    if (fn_1_1EB6C() == 3) {
        M711_SETSTATE(goomba, lbl_1_data_138);
        return;
    }
    switch (fn_1_22450() & 3) {
        case 0:
            goomba->timer = 10;
            M711_GoombaMotion(goomba, 1, 1);
            M711_SETSTATE(goomba, lbl_1_data_144);
            break;
        case 1:
        case 2: {
            float time = fn_1_5F0(1);
            goomba->timer = time + fn_1_548(fn_1_224D4());
            M711_GoombaMotion(goomba, 2, 0);
            M711_SETSTATE(goomba, lbl_1_data_150);
            break;
        }
        default: {
            float time = fn_1_5F0(1);
            goomba->timer = time + fn_1_548(fn_1_224D4());
            M711_GoombaMotion(goomba, 0, 0);
            M711_SETSTATE(goomba, lbl_1_data_15C);
            break;
        }
    }
}


static inline void M711_SprayDelete(M711_SPRAY *spray)
{
    Hu3DModelKill(spray->model);
    if (spray) {
        fn_1_1DF40(&spray->node, 0);
    }
}

static inline void M711_RippleDelete(M711_RIPPLE *ripple)
{
    if (&ripple->model && &ripple->model) {
        fn_1_1FCE4(&ripple->model, -1);
    }
    if (ripple) {
        fn_1_1DF40(&ripple->node, 0);
    }
}

/* A random turn speed of -150..150 degrees per second, at least 50 per second either way. */
static inline float M711_FloaterSpeed(void)
{
    float frames = fn_1_5F0(1);
    return (fn_1_224FC(300.0f) - 150.0f) / frames;
}

static inline void M711_FloaterDelete(M711_FLOATER *floater)
{
    if (&floater->model && &floater->model) {
        fn_1_1FCE4(&floater->model, -1);
    }
    if (floater) {
        fn_1_1DF40(&floater->node, 0);
    }
}

static inline void M711_JumperLoop(M711_JUMPER *jumper, s32 motion)
{
    s16 *mot = fn_1_2670(&jumper->motions, motion);
    s16 motId = *mot;
    if (jumper->motion != motion) {
        fn_1_1FD64(&jumper->chr, HU3D_MOTATTR_PAUSE);
        CharMotionShiftSet(jumper->charNo, motId, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        jumper->motion = motion;
    }
}

/* The stick turns the pitch (50 degrees per second, slowing near its limits of -10 and
 * 75); on the ramp the speed only grows. Gravity follows the pitch. */
static inline void M711_JumperPitch(M711_JUMPER *jumper, float x)
{
    double s;

    if (jumper->pos.z < 0.0f) {
        jumper->speed += 0.0011111111111111111;
        jumper->pitch = 0.0f;
    }
    else {
        if (x < 0.0f && jumper->pitch < 0.0f) {
            x *= (10.0f + jumper->pitch) / 10.0f;
        }
        if (x > 0.0f && jumper->pitch > 0.0f) {
            x *= (75.0f + -jumper->pitch) / 75.0f;
        }
        jumper->pitch = jumper->pitch + 0.016666666666666666 * (50.0f * x);
    }
    if (jumper->pitch > 75.0f) {
        jumper->pitch = 75.0f;
    }
    if (jumper->pitch < -10.0f) {
        jumper->pitch = -10.0f;
    }
    s = sin((M_PI * jumper->pitch) / 180.0);
    jumper->speed = jumper->speed + 0.0027240694444444443 * s;
    jumper->rise = jumper->rise - 0.0027240694444444443 * (1.0 - s);
    if (jumper->pos.z < 0.0f && jumper->rise < 0.0) {
        jumper->rise = 0.0;
    }
    jumper->speedSec = 60.0 * jumper->speed;
    jumper->riseSec = 60.0 * jumper->rise;
}

/* Drag, growing with the angle of attack, slower in the water. */
static inline void M711_JumperDrag(M711_JUMPER *jumper)
{
    double speed = jumper->speedSec;
    double speed2 = speed * speed;
    double rise = jumper->riseSec;
    double rise2 = rise * rise;
    double attack = jumper->attack < 0.0f ? -jumper->attack : jumper->attack;
    double drag = 0.002 * attack;
    double water = 1.0;
    double k;

    if (jumper->pos.y < 0.0f) {
        water = 1.0 + -jumper->pos.y;
    }
    if (jumper->speed > 0.0) {
        k = -0.01 - drag;
    }
    else {
        k = 0.02;
    }
    jumper->speed = jumper->speed + 0.0002777777777777778 * (speed2 * (k * water));
    if (jumper->rise > 0.0) {
        k = -0.02;
    }
    else {
        k = 0.02;
    }
    jumper->rise = jumper->rise + 0.0002777777777777778 * (rise2 * (k * water));
}

/* Lift: more with a smaller angle of attack, and near the water (ground effect). */
static inline void M711_JumperLift(M711_JUMPER *jumper)
{
    double ground = 1.0;
    double speed;
    double lift;

    if (jumper->pos.y < 250.0 && jumper->pos.y > 0.0f) {
        ground = 1.0 + (0.5 * (250.0 - jumper->pos.y)) / 250.0;
    }
    speed = jumper->speedSec;
    lift = 0.01 * -jumper->attack + 0.11 * ground;
    jumper->rise = jumper->rise + 0.0002777777777777778 * (lift * (speed * speed));
}

/* The angle of attack: the pitch against the direction of flight. */
static inline void M711_JumperAttack(M711_JUMPER *jumper)
{
    float path = 0.0f;
    float d2 = jumper->vel.y * jumper->vel.y + jumper->vel.z * jumper->vel.z;
    if (d2 > 1.0) {
        path = 180.0 * (atan2(-jumper->vel.y, jumper->vel.z) / M_PI);
    }
    jumper->attack = M711_AngToDeg(M711_AngWrap(M711_DegToAng(jumper->pitch) - M711_DegToAng(path)));
}

/* Before its jump: pull up toward the planned pitch, easing off once there. */
static inline float M711_ComClimb(M711_JUMPER *jumper)
{
    float unused = 0.0f;
    if (jumper->pos.y < jumper->comJumpY) {
        jumper->comJumped = 1;
    }
    if (jumper->pitch < jumper->comPitch) {
        jumper->comStick = 0.016666666666666666 * (40.0f * (jumper->comPitch - jumper->pitch));
    }
    else {
        jumper->comStick = jumper->comStick - jumper->comStick * jumper->comDecay;
    }
    if (jumper->comStick > 1.0f) {
        jumper->comStick = 1.0f;
    }
    return jumper->comStick;
}

/* After the jump, each difficulty steers the pitch its own way. */
static inline float M711_ComGlide(M711_JUMPER *jumper)
{
    float limit;
    switch (jumper->comDif) {
        case 0:
            jumper->comStick = jumper->comGain * -(jumper->pitch + jumper->comOfs);
            break;
        case 1:
            jumper->comStick = -jumper->pitch * jumper->comGain;
            break;
        case 2:
        case 3:
            limit = 5.5f;
            if (jumper->comDif == 2) {
                limit = 6.5f;
            }
            if (jumper->pitch > limit) {
                jumper->comStick = -0.1 * jumper->pitch;
            }
            else {
                jumper->comStick = 0.0f;
            }
            break;
    }
    if (jumper->comStick > 1.0f) {
        jumper->comStick = 1.0f;
    }
    if (jumper->comStick < -1.0f) {
        jumper->comStick = -1.0f;
    }
    return jumper->comStick;
}

/* Lays out a score box of the given size at (x, y), kept on screen. */
static inline void M711_ScoreLayout(M711_SCORE *scores, s32 no, u8 icon, float x, float y, float w, float h)
{
    M711_SCOREENT *ent = &scores->ent[no];
    float boxH = h - 6.0f;
    float iconW = 0.0f;
    float width;
    float halfW;
    float halfH;
    float numX;

    if (icon) {
        iconW = 48.0f;
    }
    width = ((s32)(iconW + w) + 15) & 0xFFF0;
    halfW = width * 0.5f;
    halfH = boxH * 0.5f;
    if (x + halfW > 562.0f) {
        x = 562.0f - halfW;
    }
    if (x - halfW < 16.0f) {
        x = 16.0f + halfW;
    }
    if (y + halfH > 442.0f) {
        y = 442.0f - halfH;
    }
    if (y - halfH < 39.0f) {
        y = 39.0f + halfH;
    }
    numX = x - halfW;
    numX += iconW + (width - iconW) * 0.5f - 0.5f * w;
    ent->width = width;
    ent->boxX = x;
    ent->boxY = y;
    ent->numX = numX;
    ent->numY = y;
}

static inline void M711_ScoreShow(M711_SCOREENT *ent)
{
    MgScoreBoxDispSet(ent->box, TRUE);
    MgScoreBoxTPLvlSet(ent->box, 1.0f);
    MgScoreValueNowSet(ent->score, ent->value);
    MgScoreDispOn(ent->score);
    MgScoreTPLvlSet(ent->score, 1.0f);
}

static inline void M711_WaterScreenTex(M711_WATER *water, s32 texMap, s32 texMtx, Mtx *mtx)
{
    float fov;
    float tmp;
    Mtx texM;

    GXSetTexCopySrc(0, 0, 640, 480);
    GXSetTexCopyDst(320, 240, GX_TF_RGB565, GX_TRUE);
    GXCopyTex(water->screenBuf.data, GX_FALSE);
    GXPixModeSync();
    GXLoadTexObj(&water->screenTex, texMap);
    Hu3DCameraPerspectiveGet(1, &fov, &tmp, &tmp);
    C_MTXLightPerspective(texM, fov, 1.2f, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXConcat(texM, *mtx, texM);
    GXLoadTexMtxImm(texM, texMtx, GX_MTX3x4);
}

static inline u32 M711_VecMaxU8(M711_VECTOR *vec)
{
    return (u32)-1;
}

/* ---- File 2 (0x5DC-0x2EB4): the goombas on the stage spots and their shadows ---- */

M711_RING *lbl_1_bss_C;
s32 lbl_1_bss_30;
s32 lbl_1_bss_34;
s32 lbl_1_bss_38;
HuVecF lbl_1_bss_3C[33];
M711_DTORLINK lbl_1_bss_1C8;
M711_LINKNODE lbl_1_bss_1D4;
u8 lbl_1_bss_1DC; /* the goombas are shown */

char *lbl_1_data_DC[20] = { "kuribo1", "kuribo2", "kuribo3", "kuribo4", "kuribo5", "kuribo6", "kuribo7", "kuribo8", "kuribo9", "kuribo10", "kuribo11", "kuribo12", "kuribo13", "kuribo14", "kuribo15", "kuribo16", "kuribo17", "kuribo18", "kuribo19", "kuribo20" };

M711_PTMF lbl_1_data_12C = { 0, -1, fn_1_1694 };
M711_PTMF lbl_1_data_138 = { 0, -1, fn_1_222C };
M711_PTMF lbl_1_data_144 = { 0, -1, fn_1_1A68 };
M711_PTMF lbl_1_data_150 = { 0, -1, fn_1_1E58 };
M711_PTMF lbl_1_data_15C = { 0, -1, fn_1_1694 };
void *lbl_1_data_168[5] = { NULL, NULL, fn_1_B1C, fn_1_CE0, fn_1_C60 };
void *lbl_1_data_17C[5] = { NULL, NULL, fn_1_2C1C, NULL, fn_1_2CE0 };

/* from m756DLL/game:fn_1_90C */
double fn_1_5DC(double sec)
{
    return 60.0 * sec;
}
/* from m756DLL/game:fn_1_920 */
s32 fn_1_5F0(s32 sec)
{
    return sec * 60;
}
/* from m756DLL/game:fn_1_928 */
asm void fn_1_5F8(void *thread)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_280
}
/* from m756DLL/game:fn_1_930 */
asm void fn_1_600(void *thread, s16 del)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_68
}

M711_RING *fn_1_608(M711_RING *ring)
{
    s32 i;
    float angle;
    float rad;
    s16 id;
    HuVecF pos;

    fn_1_1DF34(&ring->listener.node);
    ring->listener.vtbl = lbl_1_data_17C;
    ring->listener.eventId = 0;
    fn_1_1DFF8(&ring->listener.node, &lbl_1_bss_3B4);
    lbl_1_bss_C = (&ring->motions != NULL) ? ring : NULL;
    ring->listener.vtbl = lbl_1_data_168;
    ring->motions.cap = 0;
    ring->motions.size = 0;
    ring->motions.data = NULL;
    fn_1_1F880(&ring->model, 0x5A0011);
    fn_1_1F880(&ring->stage, 0x5A0015);
    fn_1_1FD2C(&ring->model, 1);
    ring->motions.size = 0;
    fn_1_2A98(&ring->motions, 3);
    fn_1_A84(ring, 0x5A0012);
    fn_1_A84(ring, 0x5A0013);
    fn_1_A84(ring, 0x5A0014);
    /* The shadow outline: 33 points on a circle of radius 50, starting at 90 degrees. */
    for (i = 0; i < 33; i++) {
        angle = 360.0f * ((i & 0x1F) * 0.03125f) - 180.0f;
        angle += 90.0f;
        if (angle > 180.0f) {
            angle -= 360.0f;
        }
        rad = (M_PI * angle) / 180.0;
        lbl_1_bss_3C[i].x = 50.0 * cos(rad);
        lbl_1_bss_3C[i].y = 0.0f;
        lbl_1_bss_3C[i].z = 50.0 * sin(rad);
    }
    id = ring->stage.id;
    Hu3DMotionCalc(id);
    for (i = 0; i < 20; i++) {
        void *obj;
        fn_1_C80(ring, &pos, i);
        obj = fn_1_12BF4(0x3C);
        if (obj) {
            obj = fn_1_D08(obj, &ring->model, &pos);
        }
        fn_1_209A8(&ring->stage, lbl_1_data_DC[i]);
    }
    return ring;
}

/* from m756DLL/game:fn_1_B84 */
M711_MODEL *fn_1_904(M711_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            fn_1_1FCE4(model, -1);
        }
        if (del > 0) {
            fn_1_12CF4(model);
        }
    }
    return model;
}
/* from m756DLL/game:fn_1_1BC0 */
M711_VECTOR *fn_1_964(M711_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            if (vec) {
                if (M711_VecData(vec)) {
                    M711_VecFree(vec);
                }
            }
        }
        if (del > 0) {
            fn_1_12CF4(vec);
        }
    }
    return vec;
}
/* from m756DLL/game:fn_1_1C54 */
M711_VECTOR *fn_1_9F8(M711_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            if (M711_VecData(vec)) {
                M711_VecFree(vec);
            }
        }
        if (del > 0) {
            fn_1_12CF4(vec);
        }
    }
    return vec;
}
/* from m756DLL/game:fn_1_1CE0 */
/* Loads a joint motion for the goomba model and keeps its id. */
s16 fn_1_A84(M711_RING *ring, u32 dataNum)
{
    s16 id = ring->model.id;
    s16 mot = Hu3DJointMotion(id, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    s16 *end = (s16 *)ring->motions.data + ring->motions.size;
    fn_1_26E8(&ring->motions, end, 1, &mot);
    return mot;
}
/* from m756DLL/game:fn_1_1D78 */
M711_RING *fn_1_B1C(M711_RING *ring, s16 del)
{
    if (ring) {
        ring->listener.vtbl = lbl_1_data_168;
        fn_1_1034();
        if (&ring->stage) {
            if (&ring->stage) {
                fn_1_1FCE4(&ring->stage, -1);
            }
        }
        if (&ring->model) {
            if (&ring->model) {
                fn_1_1FCE4(&ring->model, -1);
            }
        }
        if (&ring->motions) {
            if (&ring->motions && &ring->motions && M711_VecData(&ring->motions)) {
                M711_VecFree(&ring->motions);
            }
        }
        if (&ring->motions) {
            lbl_1_bss_C = NULL;
        }
        if (ring) {
            ring->listener.vtbl = lbl_1_data_17C;
            if (ring) {
                fn_1_1DF40(&ring->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_12CF4(ring);
        }
    }
    return ring;
}
/* from m756DLL/game:fn_1_1EBC */
void fn_1_C60(M711_RING *ring)
{
    fn_1_1128();
}
/* The position of spot i on the stage. */
void fn_1_C80(M711_RING *ring, HuVecF *pos, s32 spot)
{
    Hu3DModelObjPosGet(ring->stage.id, lbl_1_data_DC[spot], pos);
}

/* from m756DLL/game:fn_1_1F3C */
void fn_1_CE0(M711_RING *ring, s32 ch)
{
    ring->listener.eventId &= ~(1 << ch);
    switch (ch) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            break;
    }
}

/* A goomba at pos, copied from the ring's model, facing a point 30000 away along -z. */
M711_GOOMBA *fn_1_D08(M711_GOOMBA *goomba, M711_MODEL *src, HuVecF *pos)
{
    float angle;
    float time;

    fn_1_1DF34(&goomba->node);
    fn_1_1FB80(&goomba->model, src);
    goomba->pos = *pos;
    goomba->frame = 0;
    fn_1_1DFF8(&goomba->node, &lbl_1_bss_1D4);
    goomba->motion = -1;
    fn_1_200C0(&goomba->model, 5);
    fn_1_200F8(&goomba->model, 1);
    fn_1_1FD2C(&goomba->model, 1);
    fn_1_1FD2C(&goomba->model, 0x4000);
    fn_1_20040(&goomba->model, 1.0f);
    goomba->shadow = Hu3DHookFuncCreate((HU3D_MODEL_HOOK)fn_1_22E8);
    Hu3DModelLayerSet(goomba->shadow, 3);
    Hu3DData[goomba->shadow].hookData = goomba;
    angle = 180.0 * (atan2(goomba->pos.x, 30000.0f - goomba->pos.z) / M_PI);
    goomba->rot.x = 0.0f;
    goomba->rot.y = -angle;
    goomba->rot.z = 0.0f;
    time = fn_1_5F0(1);
    goomba->timer = fn_1_548(fn_1_224D4()) + time;
    fn_1_1204(goomba, 0, 0);
    M711_SETSTATE(goomba, lbl_1_data_12C);
    return goomba;
}

/* from m756DLL/game:fn_1_2120 */
M711_LINKNODE *fn_1_F3C(M711_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1DF40(node, 0);
        if (del > 0) {
            fn_1_12CF4(node);
        }
    }
    return node;
}
/* from m756DLL/game:fn_1_2178 */
M711_GOOMBA *fn_1_F94(M711_GOOMBA *goomba, s16 del)
{
    if (goomba) {
        M711_GoombaDelete(goomba);
        if (del > 0) {
            fn_1_12CF4(goomba);
        }
    }
    return goomba;
}

/* Shows the goombas (8 seconds into the play). */
void fn_1_1020(void)
{
    lbl_1_bss_1DC = TRUE;
}

/* from m756DLL/game:fn_1_2204 */
/* Deletes every goomba on the stage. */
void fn_1_1034(void)
{
    u8 empty;

    do {
        M711_LINKNODE *node = lbl_1_bss_1D4.next;
        M711_GOOMBA *goomba = (M711_GOOMBA *)node;
        if (goomba) {
            M711_GoombaDelete(goomba);
            fn_1_12CF4(goomba);
        }
        empty = 0;
        if (lbl_1_bss_1D4.prev == &lbl_1_bss_1D4 && lbl_1_bss_1D4.prev == lbl_1_bss_1D4.next) {
            empty = 1;
        }
    } while (!empty);
}
/* from m756DLL/game:fn_1_22F8 */
void fn_1_1128(void)
{
    fn_1_2D3C(&lbl_1_bss_1D4, (void (*)(void *))fn_1_1158);
}
/* from m756DLL/game:fn_1_2328 */
void fn_1_1158(M711_GOOMBA *goomba)
{
    M711_CALLPTMF1(goomba->state, goomba);
    fn_1_11A4(goomba);
    goomba->frame++;
}

/* Places the goomba's model; shown once the play has started. */
void fn_1_11A4(M711_GOOMBA *goomba)
{
    if (lbl_1_bss_1DC) {
        fn_1_1FD64(&goomba->model, 1);
    }
    fn_1_1FEDC(&goomba->model, &goomba->rot);
    fn_1_1FE4C(&goomba->model, &goomba->pos);
}

/* from m756DLL/game:fn_1_246C */
void fn_1_1204(M711_GOOMBA *goomba, s32 motion, u8 once)
{
    M711_GoombaMotion(goomba, motion, once);
}
/* from m756DLL/game:fn_1_253C */
void fn_1_12D4(M711_GOOMBA *goomba)
{
    M711_GoombaNext(goomba);
}
/* from m756DLL/game:fn_1_28FC */
/* Idle: pick the next thing when the timer runs out. */
void fn_1_1694(M711_GOOMBA *goomba)
{
    if (--goomba->timer < 0) {
        M711_GoombaNext(goomba);
    }
}
/* from m756DLL/game:fn_1_2CD0 */
/* The hop: wait for the timer and the end of the motion. */
void fn_1_1A68(M711_GOOMBA *goomba)
{
    if (--goomba->timer < 0 && Hu3DMotionEndCheck(goomba->model.id)) {
        M711_GoombaNext(goomba);
    }
}
/* from m756DLL/game:fn_1_30C0 */
/* The dance: as idle. */
void fn_1_1E58(M711_GOOMBA *goomba)
{
    if (--goomba->timer < 0) {
        M711_GoombaNext(goomba);
    }
}
/* from m756DLL/game:fn_1_3494 */
/* Cheering (channel 3): the looped dance. */
void fn_1_222C(M711_GOOMBA *goomba)
{
    M711_GoombaMotion(goomba, 2, 0);
}
/* from m756DLL/game:fn_1_3550 */
void fn_1_22E8(HU3D_MODEL *model, Mtx *mtx)
{
    M711_GOOMBA *goomba;
    Hu3DModelObjDrawInit();
    goomba = model->hookData;
    fn_1_2330(goomba, mtx);
}
/* from m756DLL/game:fn_1_3598 */
void fn_1_2330(M711_GOOMBA *goomba, Mtx *mtx)
{
    fn_1_2360(goomba, mtx);
}
/* from m756DLL/game:fn_1_35C8 */
void fn_1_2360(M711_GOOMBA *goomba, Mtx *mtx)
{
    s32 i;

    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 34);
    GXPosition3f32(goomba->pos.x, 1.0f + goomba->pos.y, goomba->pos.z);
    GXColor4u8(0, 0, 0, 0x80);
    for (i = 0; i < 33; i++) {
        GXPosition3f32(goomba->pos.x + lbl_1_bss_3C[i].x, 2.0f + goomba->pos.y, goomba->pos.z + lbl_1_bss_3C[i].z);
        GXColor4u8(0, 0, 0, 0);
    }
}
/* from m756DLL/game:fn_1_3854 */
M711_VECTOR *fn_1_25EC(M711_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M711_VecData(vec)) {
            M711_VecFree(vec);
        }
        if (del > 0) {
            fn_1_12CF4(vec);
        }
    }
    return vec;
}
/* from m756DLL/game:fn_1_38D8 */
/* vector<s16>::at */
s16 *fn_1_2670(M711_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M711_STDERR, "vector::at index out of range");
        fn_800F6464();
    }
    return (s16 *)vec->data + i;
}
/* from m756DLL/game:fn_1_3950 */
/* vector<s16>::insert(pos, num, value) */
void fn_1_26E8(M711_VECTOR *vec, s16 *pos, u32 num, s16 *value)
{
    M711_VectorInsert(vec, pos, num, value, sizeof(s16), 0x7FFFFFFF);
}
/* from m756DLL/game:fn_1_3D00 */
/* vector<s16>::reserve(num) */
void fn_1_2A98(M711_VECTOR *vec, u32 num)
{
    if (num > vec->cap) {
        void *old;
        s16 *data;
        if (num > 0x7FFFFFFF) {
            fprintf(M711_STDERR, "vector::reserve length error\n");
            fn_800F6464();
        }
        old = vec->data;
        data = fn_1_12BF4(num * sizeof(s16));
        if (data == NULL) {
            fprintf(M711_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        vec->data = data;
        if (old) {
            memcpy(vec->data, old, ((s16 *)old + vec->size - (s16 *)old) * sizeof(s16));
            fn_1_12CF4(old);
        }
        vec->cap = num;
    }
}
/* from m756DLL/game:fn_1_3E28 */
void *fn_1_2BC0(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_C = NULL;
        if (del > 0) {
            fn_1_12CF4(obj);
        }
    }
    return obj;
}
/* from m756DLL/game:fn_1_1680 */
M711_LISTENER *fn_1_2C1C(M711_LISTENER *listener, s16 del)
{
    if (listener) {
        listener->vtbl = lbl_1_data_17C;
        if (listener) {
            fn_1_1DF40(&listener->node, 0);
        }
        if (del > 0) {
            fn_1_12CF4(listener);
        }
    }
    return listener;
}
/* from m756DLL/game:fn_1_E9C */
M711_LINKNODE *fn_1_2C88(M711_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1DF40(node, 0);
        if (del > 0) {
            fn_1_12CF4(node);
        }
    }
    return node;
}
/* from m756DLL/game:fn_1_864 */
void fn_1_2CE0(M711_GAME *game) { }
/* from m756DLL/game:fn_1_E9C */
M711_LINKNODE *fn_1_2CE4(M711_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1DF40(node, 0);
        if (del > 0) {
            fn_1_12CF4(node);
        }
    }
    return node;
}
/* from m756DLL/game:fn_1_3E84 */
void fn_1_2D3C(M711_LINKNODE *head, void (*func)(void *))
{
    M711_LINKNODE *end = head;
    M711_LINKNODE *first = head->prev;
    M711_LINKNODE *f = first;
    fn_1_2D9C(f, end, func);
}
/* from m756DLL/game:fn_1_3EE4 */
void fn_1_2D9C(M711_LINKNODE *it, M711_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M711_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

/* Static init of file 2. */
void fn_1_2DFC(void)
{
    M711_LINKNODE *head;
    lbl_1_bss_30 = 120;
    lbl_1_bss_34 = fn_1_5DC(3.5);
    lbl_1_bss_38 = fn_1_5DC(3.5);
    head = &lbl_1_bss_1D4;
    fn_1_1DF34(head);
    fn_1_12A24(head, (void (*)(void *, s32))fn_1_2CE4, &lbl_1_bss_1C8);
}

/* ---- File 3 (0x2EB4-0x2F94): ObjectSetup ---- */

s32 lbl_1_bss_1E0;
s32 lbl_1_bss_1E4;
s32 lbl_1_bss_1E8;

/* from m756DLL/game:ObjectSetup */
void ObjectSetup(void)
{
    M711_GAME *game = fn_1_12BF4(sizeof(M711_GAME));
    M711_GAME *made;
    if (game) {
        game = fn_1_0(game);
    }
    made = game;
    fn_1_1EDB8(&made->core, 1, 0x2000);
}

/* from m756DLL/game:fn_1_4054 */
void fn_1_2F14(void)
{
    lbl_1_bss_1E0 = fn_1_5F0(2);
    lbl_1_bss_1E4 = fn_1_5DC(3.5);
    lbl_1_bss_1E8 = fn_1_5DC(3.5);
}

/* ---- File 4 (0x2F94-0x44E0): the camera director ---- */

M711_CAMDIR *lbl_1_bss_24;
M711_FITTARGET lbl_1_bss_1F0[4];
s16 lbl_1_bss_232;

void fn_1_30F0(M711_CAMDIR *cam, s16 del);
void fn_1_392C(M711_CAMDIR *cam, s32 ch);
void fn_1_3AF8(M711_CAMDIR *cam);
void fn_1_31D8(M711_CAMDIR *cam);
void fn_1_3254(M711_CAMDIR *cam);
void fn_1_32D0(M711_CAMDIR *cam);
void fn_1_34F8(M711_CAMDIR *cam);
void fn_1_3754(M711_CAMDIR *cam);

M711_PTMF lbl_1_data_208 = { 0, -1, fn_1_3754 };
M711_PTMF lbl_1_data_214 = { 0, -1, fn_1_3754 };
M711_PTMF lbl_1_data_220 = { 0, -1, fn_1_3754 };
M711_PTMF lbl_1_data_22C = { 0, -1, fn_1_3754 };
M711_PTMF lbl_1_data_254 = { 0, -1, fn_1_31D8 };
M711_PTMF lbl_1_data_260 = { 0, -1, fn_1_3254 };
M711_PTMF lbl_1_data_26C = { 0, -1, fn_1_32D0 };
M711_PTMF lbl_1_data_278 = { 0, -1, fn_1_34F8 };
void *lbl_1_data_284[5] = { NULL, NULL, fn_1_30F0, fn_1_392C, fn_1_3AF8 };

/* The debug camera's start: position and orientation. */
const M711_CAMQUAT lbl_1_rodata_B0 = { { 0.0f, 2998.0291f, 2868.291f }, { -0.4094f, 0.0f, -0.0f, 0.9124f } };
/* The light direction of the shadow scene. */
const HuVecF lbl_1_rodata_CC = { 0.0f, -1.0f, 0.01f };
/* The point the camera looks at, 1500 in front of it. */
const HuVecF lbl_1_rodata_10C = { 0.0f, 0.0f, -1500.0f };

M711_CAMDIR *fn_1_2F94(M711_CAMDIR *cam)
{
    M711_CAMDIR *self = cam;
    void *obj;

    fn_1_1DF34(&self->listener.node);
    self->listener.vtbl = lbl_1_data_17C;
    self->listener.eventId = 0;
    fn_1_1DFF8(&self->listener.node, &lbl_1_bss_3B4);
    lbl_1_bss_24 = (&cam->cam != NULL) ? cam : NULL;
    cam->listener.vtbl = lbl_1_data_284;
    cam->active = TRUE;
    cam->finished = FALSE;
    cam->frame = 0;
    cam->state = lbl_1_data_208;
    cam->unk48 = 0;
    cam->motion = -1;
    fn_1_16264(&cam->debug);
    Hu3DCameraCreate(1);
    Hu3DBGColorSet(0, 0, 0);
    fn_1_155DC(&cam->debug.cam, (M711_CAMQUAT *)&lbl_1_rodata_B0);
    obj = fn_1_12BF4(0x1C4);
    if (obj) {
        obj = fn_1_233A0(obj, 1, (HuVecF *)&lbl_1_rodata_CC, 5.0f);
    }
    cam->shadow = obj;
    Hu3DShadowTPLvlSet(0.2f);
    fn_1_3758(cam);
    return cam;
}

void fn_1_30F0(M711_CAMDIR *cam, s16 del)
{
    if (cam) {
        cam->listener.vtbl = lbl_1_data_284;
        if (cam->motion >= 0) {
            Hu3DModelKill(cam->motion);
            cam->motion = -1;
        }
        if (cam->shadow) {
            ((M711_SHADOW * (*)(M711_SHADOW *, s16)) cam->shadow->listener.vtbl[2])(cam->shadow, 1);
        }
        if (&cam->cam) {
            lbl_1_bss_24 = NULL;
        }
        if (cam) {
            cam->listener.vtbl = lbl_1_data_17C;
            if (cam) {
                fn_1_1DF40(&cam->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_12CF4(cam);
        }
    }
}

/* The opening motion (channel 0): waits for it to end. */
void fn_1_31D8(M711_CAMDIR *cam)
{
    if (Hu3DMotionEndCheck(cam->motion)) {
        cam->state = lbl_1_data_214;
        cam->listener.eventId &= ~1;
    }
}

/* The start motion (channel 1). */
void fn_1_3254(M711_CAMDIR *cam)
{
    if (Hu3DMotionEndCheck(cam->motion)) {
        cam->state = lbl_1_data_220;
        cam->listener.eventId &= ~2;
    }
}

/* The play motion: after 8 seconds the goombas start; while active, one in four frames
 * throws a goomba from a random point 6000 in front of the camera. Finished when the
 * motion ends. */
void fn_1_32D0(M711_CAMDIR *cam)
{
    Mtx mtx;
    HuVecF camPos;
    HuVecF pos;
    HuVecF dir;
    void *obj;

    if (++cam->frame > fn_1_548(8.0f)) {
        fn_1_1020();
    }
    if (cam->active && (fn_1_22450() & 3) == 0) {
        fn_1_3DA0(cam, mtx, &camPos);
        pos.x = 100.0f * (12.0f * fn_1_224D4()) - 600.0;
        pos.y = 100.0f * (12.0f * fn_1_224D4()) - 600.0;
        pos.z = -6000.0f;
        PSMTXMultVec(mtx, &pos, &pos);
        pos.x += camPos.x;
        pos.y += camPos.y;
        pos.z += camPos.z;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 100.0f;
        PSMTXMultVec(mtx, &dir, &dir);
        obj = fn_1_12BF4(0x28);
        if (obj) {
            obj = fn_1_57CC(obj, &pos, &dir);
        }
    }
    if (Hu3DMotionEndCheck(cam->motion)) {
        cam->state = lbl_1_data_22C;
        cam->finished = TRUE;
    }
}

/* from m756DLL/game:fn_1_864 */
void fn_1_34F8(M711_CAMDIR *cam) { }

/* Frames the four players for the shadow scene. */
void fn_1_34FC(M711_CAMDIR *cam)
{
    M711_FITVIEW view;
    M711_VECTOR targets;
    HuVecF pos[4];
    s32 i;

    fn_1_1487C(&view);
    fn_1_14988(&view, 1);
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_9B38(pos);
    for (i = 0; i < 4; i++) {
        M711_FITTARGET *t = &lbl_1_bss_1F0[i];
        t->pos.x = pos[i].x;
        t->pos.y = pos[i].y;
        t->pos.z = pos[i].z;
        t->radius = 500.0f;
        fn_1_40EC(&targets, (u32 *)targets.data + targets.size, 1, (u32 *)&t);
    }
    fn_1_23864(cam->shadow, &targets, 1);
    if (&targets && M711_VecData(&targets)) {
        M711_VecFree(&targets);
    }
}

/* from m756DLL/game:fn_1_4A20 */
M711_VECTOR *fn_1_3634(M711_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M711_VecData(vec)) {
            M711_VecFree(vec);
        }
        if (del > 0) {
            fn_1_12CF4(vec);
        }
    }
    return vec;
}
/* from m756DLL/game:fn_1_4AB4 */
M711_VECTOR *fn_1_36C8(M711_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M711_VecData(vec)) {
            M711_VecFree(vec);
        }
        if (del > 0) {
            fn_1_12CF4(vec);
        }
    }
    return vec;
}
/* from m756DLL/game:fn_1_5438 */
void fn_1_3754(M711_CAMDIR *cam) { }

/* Samples the play motion: 101 camera points along it, and the time where the camera has
 * come down to 270. */
void fn_1_3758(M711_CAMDIR *cam)
{
    float maxTime;
    float t;
    float step;
    s32 i;
    s32 j;
    Mtx mtx;
    HuVecF pos;

    fn_1_3EB4(cam, 0x5A0009);
    maxTime = Hu3DMotionMaxTimeGet(cam->motion);
    t = 0.0f;
    step = maxTime / 100.0f;
    cam->maxTime = maxTime;
    for (i = 0; i < 101; i++) {
        Hu3DMotionTimeSet(cam->motion, t);
        Hu3DCameraMotionExec(cam->motion);
        fn_1_13894(&cam->cam, 1);
        fn_1_1358C(&cam->cam, mtx);
        PSMTXMultVec(mtx, (Vec *)&lbl_1_rodata_10C, &cam->path[i]);
        t += step;
    }
    t = 0.0f;
    for (j = 0; j < (s32)maxTime; j++) {
        Hu3DMotionTimeSet(cam->motion, t);
        Hu3DCameraMotionExec(cam->motion);
        fn_1_13894(&cam->cam, 1);
        fn_1_1358C(&cam->cam, mtx);
        PSMTXMultVec(mtx, (Vec *)&lbl_1_rodata_10C, &pos);
        if (pos.y <= 270.0f) {
            cam->endTime = t;
            break;
        }
        t += 1.0f;
    }
    printf("MaxTime %f\n", maxTime);
    printf("LastTime %f\n", cam->endTime);
    fn_1_3FD4(cam);
}

/* Events: channel 0 the opening motion, 1 the start, 2 the play, 4 the finish. */
void fn_1_392C(M711_CAMDIR *cam, s32 ch)
{
    switch (ch) {
        case 0:
            fn_1_3EB4(cam, 0x5A0007);
            cam->state = lbl_1_data_254;
            break;
        case 1:
            fn_1_3EB4(cam, 0x5A0008);
            cam->state = lbl_1_data_260;
            break;
        case 2:
            fn_1_3EB4(cam, 0x5A0009);
            cam->state = lbl_1_data_26C;
            cam->listener.eventId &= ~(1 << ch);
            break;
        case 3:
            cam->listener.eventId &= ~(1 << ch);
            break;
        case 4:
            fn_1_3EB4(cam, 0x5A000A);
            cam->state = lbl_1_data_278;
            cam->listener.eventId &= ~(1 << ch);
            break;
    }
}

void fn_1_3AF8(M711_CAMDIR *cam)
{
    M711_FITVIEW view;
    M711_VECTOR targets;
    HuVecF pos[4];
    s32 i;

    fn_1_1487C(&view);
    fn_1_14988(&view, 1);
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_9B38(pos);
    for (i = 0; i < 4; i++) {
        M711_FITTARGET *t = &lbl_1_bss_1F0[i];
        HuVecF *p = &pos[i];
        t->pos.x = p->x;
        t->pos.y = p->y;
        t->pos.z = p->z;
        t->radius = 500.0f;
        fn_1_40EC(&targets, (u32 *)targets.data + targets.size, 1, (u32 *)&t);
    }
    fn_1_23864(cam->shadow, &targets, 1);
    if (&targets && M711_VecData(&targets)) {
        M711_VecFree(&targets);
    }
    if (fn_1_12AAC(&cam->state)) {
        M711_CALLPTMF(cam->state, cam);
    }
    fn_1_162C8(&cam->debug, 0, 1);
}

/* The point on the camera path at motion time t (linear between samples). */
void fn_1_3C4C(M711_CAMDIR *cam, HuVecF *out, float t)
{
    float step = cam->maxTime / 100.0f;
    s32 i = t / step;
    float f;
    if (i < 101) {
        f = (t - step * i) / step;
        out->x = cam->path[i].x + f * (cam->path[i + 1].x - cam->path[i].x);
        out->y = cam->path[i].y + f * (cam->path[i + 1].y - cam->path[i].y);
        out->z = cam->path[i].z + f * (cam->path[i + 1].z - cam->path[i].z);
    }
    else {
        out->x = cam->path[101].x;
        out->y = cam->path[101].y;
        out->z = cam->path[101].z;
    }
}

/* The camera's view matrix (transposed: camera to world) and position. */
void fn_1_3DA0(M711_CAMDIR *cam, Mtx mtx, HuVecF *pos)
{
    if (cam->motion >= 0) {
        Hu3DCameraMotionExec(cam->motion);
    }
    fn_1_13894(&cam->cam, 1);
    C_MTXLookAt(mtx, &cam->cam.pos, &cam->cam.up, &cam->cam.target);
    PSMTXTranspose(mtx, mtx);
    pos->x = cam->cam.pos.x;
    pos->y = cam->cam.pos.y;
    pos->z = cam->cam.pos.z;
}

/* The camera's view matrix and position. */
void fn_1_3E38(M711_CAMDIR *cam, Mtx mtx, HuVecF *pos)
{
    if (cam->motion >= 0) {
        Hu3DCameraMotionExec(cam->motion);
    }
    fn_1_13894(&cam->cam, 1);
    fn_1_1358C(&cam->cam, mtx);
    pos->x = cam->cam.pos.x;
    pos->y = cam->cam.pos.y;
    pos->z = cam->cam.pos.z;
}

/* Starts camera motion dataNum (the play motion runs to just past endTime). */
void fn_1_3EB4(M711_CAMDIR *cam, u32 dataNum)
{
    s32 motion;
    if (cam->motion >= 0) {
        Hu3DModelKill(cam->motion);
        cam->motion = -1;
    }
    if (dataNum - 0x5A0000 == 9) {
        lbl_1_bss_232 = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
        cam->motion = Hu3DModelCameraCreate(lbl_1_bss_232, 1);
        Hu3DModelLayerSet(cam->motion, 0);
        Hu3DCameraMotionStart(cam->motion, 1);
        Hu3DMotionStartEndSet(cam->motion, 0.0f, 1.0f + cam->endTime);
    }
    else {
        motion = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
        cam->motion = Hu3DModelCameraCreate(motion, 1);
        Hu3DModelLayerSet(cam->motion, 0);
        Hu3DCameraMotionStart(cam->motion, 1);
    }
}

void fn_1_3FD4(M711_CAMDIR *cam)
{
    Hu3DModelKill(cam->motion);
    cam->motion = -1;
}

/* from m756DLL/game:fn_1_5778 */
void *fn_1_400C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_24 = NULL;
        if (del > 0) {
            fn_1_12CF4(obj);
        }
    }
    return obj;
}
/* from m756DLL/game:fn_1_57D4 */
M711_VECTOR *fn_1_4068(M711_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M711_VecData(vec)) {
            M711_VecFree(vec);
        }
        if (del > 0) {
            fn_1_12CF4(vec);
        }
    }
    return vec;
}
/* from m756DLL/game:fn_1_5858 */
/* vector<u32>::insert(pos, num, value) */
void fn_1_40EC(M711_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M711_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}

/* Static init of file 4. */
void fn_1_44A4(void)
{
    __construct_array(lbl_1_bss_1F0, fn_1_44E0, NULL, sizeof(M711_FITTARGET), 4);
}

/* ---- File 5 (0x44E0-0x6368): effect sprites, three particle effects and the streaks ---- */

M711_SPRITES *lbl_1_bss_14;
M711_DTORLINK lbl_1_bss_238;
M711_LINKNODE lbl_1_bss_244; /* sparks */
float lbl_1_bss_24C;
s8 lbl_1_bss_250;
M711_DTORLINK lbl_1_bss_254;
M711_LINKNODE lbl_1_bss_260; /* dark puffs */
float lbl_1_bss_268;
s8 lbl_1_bss_26C;
M711_DTORLINK lbl_1_bss_270;
M711_LINKNODE lbl_1_bss_27C; /* coloured stars */
M711_DTORLINK lbl_1_bss_284;
M711_LINKNODE lbl_1_bss_290; /* streaks */

const u32 lbl_1_rodata_128[2] = { 0x5A0018, 0x5A0019 };
const HuVecF lbl_1_rodata_148 = { 0.0f, 0.0f, 75.0f };
const HuVecF lbl_1_rodata_178 = { 0.0f, 0.0f, 75.0f };
const u32 lbl_1_rodata_184[9] = { 0xFFFFFFFF, 0xFFFFC0FF, 0xFFC0FFFF, 0xFFC0C0FF, 0xC0FFFFFF, 0xC0FFC0FF, 0xC0C0FFFF, 0xFFFFFFFF, 0 };

void *lbl_1_data_2D0[6] = { NULL, NULL, fn_1_45C8, fn_1_46D8, fn_1_46F0, NULL };

static inline M711_SPRITES *M711_GetSprites(void)
{
    M711_SPRITES *spr = lbl_1_bss_14;
    return spr;
}

static inline ANIMDATA *M711_SprAnim(s32 no)
{
    M711_SPRITES *spr = M711_GetSprites();
    return spr->anims[no];
}

static inline void M711_NodeInit(M711_LINKNODE *node)
{
    M711_LINKNODE *n = node;
    fn_1_1DF34(n);
}

static inline void M711_EffectDelete(M711_EFFECT *eff)
{
    Hu3DModelKill(eff->model);
    if (eff) {
        fn_1_1DF40(&eff->node, 0);
    }
}

/* from m756DLL/game:fn_1_5C6C */
M711_FITTARGET *fn_1_44E0(M711_FITTARGET *t)
{
    return t;
}
/* from m756DLL/game:fn_1_5C70 */
M711_SPRITES *fn_1_44E4(M711_SPRITES *spr)
{
    M711_SPRITES *self = spr;
    s32 i;

    fn_1_1DF34(&self->listener.node);
    self->listener.vtbl = lbl_1_data_17C;
    self->listener.eventId = 0;
    fn_1_1DFF8(&self->listener.node, &lbl_1_bss_3B4);
    lbl_1_bss_14 = spr;
    spr->listener.vtbl = lbl_1_data_2D0;
    for (i = 0; i < 2; i++) {
        spr->anims[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_rodata_128[i], HU_MEMNUM_OVL, HEAP_MODEL));
        HuSprAnimLock(spr->anims[i]);
    }
    return spr;
}

M711_SPRITES *fn_1_45C8(M711_SPRITES *spr, s16 del)
{
    s32 i;
    if (spr) {
        spr->listener.vtbl = lbl_1_data_2D0;
        fn_1_48BC();
        fn_1_4DE8();
        fn_1_538C();
        fn_1_59B4();
        for (i = 0; i < 2; i++) {
            HuSprAnimKill(spr->anims[i]);
        }
        if (spr->anims) {
            lbl_1_bss_14 = NULL;
        }
        if (spr) {
            spr->listener.vtbl = lbl_1_data_17C;
            if (spr) {
                fn_1_1DF40(&spr->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_12CF4(spr);
        }
    }
    return spr;
}

/* from m756DLL/game:fn_1_5E24 */
ANIMDATA *fn_1_46A0(s32 no)
{
    M711_SPRITES *spr = lbl_1_bss_14;
    return spr->anims[no];
}
/* from m756DLL/game:fn_1_5E5C */
void fn_1_46D8(M711_SPRITES *spr, s32 ch)
{
    spr->listener.eventId &= ~(1 << ch);
}

void fn_1_46F0(M711_SPRITES *spr)
{
    fn_1_498C();
    fn_1_4EB8();
    fn_1_545C();
    fn_1_5AA0();
}

/* from m748DLL/game:fn_1_5FDC */
/* A spark (the first effect list). */
M711_EFFECT *fn_1_471C(M711_EFFECT *eff, HuVecF *pos)
{
    M711_LINKNODE *node = &eff->node;
    ANIMDATA *anim;

    fn_1_1DF34(node);
    fn_1_1DFF8(&eff->node, &lbl_1_bss_244);
    anim = M711_GetSprites()->anims[0];
    eff->model = Hu3DParticleCreate(anim, 1);
    Hu3DModelPosSetV(eff->model, pos);
    Hu3DModelLayerSet(eff->model, 7);
    Hu3DParticleScaleSet(eff->model, 150.0f);
    Hu3DParticleHookSet(eff->model, fn_1_4A40);
    Hu3DParticleTPLvlSet(eff->model, 0.0f);
    Hu3DParticleBlendModeSet(eff->model, 0);
    eff->unkC = 0;
    return eff;
}
/* from m756DLL/game:fn_1_5FC4 */
M711_LINKNODE *fn_1_47FC(M711_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1DF40(node, 0);
        if (del > 0) {
            fn_1_12CF4(node);
        }
    }
    return node;
}
/* from m756DLL/game:fn_1_601C */
M711_SPRAY *fn_1_4854(M711_SPRAY *spray, s16 del)
{
    if (spray) {
        M711_SprayDelete(spray);
        if (del > 0) {
            fn_1_12CF4(spray);
        }
    }
    return spray;
}
/* from m756DLL/game:fn_1_6084 */
/* Deletes every spray. */
void fn_1_48BC(void)
{
    u8 empty;

    do {
        M711_LINKNODE *node = lbl_1_bss_244.next;
        M711_SPRAY *spray = (M711_SPRAY *)node;
        if (spray) {
            M711_SprayDelete(spray);
            fn_1_12CF4(spray);
        }
        empty = 0;
        if (lbl_1_bss_244.prev == &lbl_1_bss_244 && lbl_1_bss_244.prev == lbl_1_bss_244.next) {
            empty = 1;
        }
    } while (!empty);
}
/* from m756DLL/game:fn_1_6154 */
void fn_1_498C(void)
{
    fn_1_5F04(&lbl_1_bss_244, (void (*)(void *))fn_1_49BC);
}
/* from m779DLL/game:fn_1_87C0 */
void fn_1_49BC(M711_EFFECT *eff)
{
    HU3D_PARTICLE *particle = Hu3DData[eff->model].hookData;
    if (particle->dataCnt < 0 && eff) {
        M711_EffectDelete(eff);
        fn_1_12CF4(eff);
    }
}

/* Sparks: thrown out at random, growing and fading (10 alpha a frame). */
void fn_1_4A40(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;
    HU3D_PARTICLE_DATA *data;
    s32 alive;
    s32 a;

    if (particle->count == 0) {
        for (data = particle->data; data != end; data++) {
            data->vel.x = 2.5f * fn_1_22534(-1.0f, 1.0f);
            data->vel.y = 2.5f * fn_1_22534(-1.0f, 1.0f);
            data->vel.z = 2.5f * fn_1_22534(-1.0f, 1.0f);
            data->pos.x = data->pos.y = data->pos.z = 0.0f;
            data->color.r = 0xFF;
            data->color.g = 0xFF;
            data->color.b = 0xFF;
            data->color.a = 0xFF;
        }
    }
    alive = 0;
    for (data = particle->data; data != end; data++) {
        if (!lbl_1_bss_250) {
            lbl_1_bss_24C = 200.0f / fn_1_548(1.0f);
            lbl_1_bss_250 = 1;
        }
        data->scale += lbl_1_bss_24C;
        a = data->color.a - 10;
        if (a < 0) {
            a = 0;
            data->scale = 0.0f;
            particle->dataCnt = -1;
        }
        data->color.r = data->color.g = data->color.b = data->color.a = a;
        alive++;
    }
    particle->emitCnt = alive;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

/* from m748DLL/game:fn_1_5FDC */
/* A burst of dark puffs (the second effect list). */
M711_EFFECT *fn_1_4C48(M711_EFFECT *eff, HuVecF *pos)
{
    M711_LINKNODE *node = &eff->node;
    ANIMDATA *anim;

    fn_1_1DF34(node);
    fn_1_1DFF8(&eff->node, &lbl_1_bss_260);
    anim = M711_GetSprites()->anims[0];
    eff->model = Hu3DParticleCreate(anim, 1);
    Hu3DModelPosSetV(eff->model, pos);
    Hu3DModelLayerSet(eff->model, 7);
    Hu3DParticleScaleSet(eff->model, 150.0f);
    Hu3DParticleHookSet(eff->model, fn_1_4F6C);
    Hu3DParticleTPLvlSet(eff->model, 0.0f);
    Hu3DParticleBlendModeSet(eff->model, 0);
    eff->unkC = 0;
    return eff;
}
/* from m756DLL/game:fn_1_E9C */
M711_LINKNODE *fn_1_4D28(M711_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1DF40(node, 0);
        if (del > 0) {
            fn_1_12CF4(node);
        }
    }
    return node;
}
/* from m756DLL/game:fn_1_601C */
M711_SPRAY *fn_1_4D80(M711_SPRAY *spray, s16 del)
{
    if (spray) {
        M711_SprayDelete(spray);
        if (del > 0) {
            fn_1_12CF4(spray);
        }
    }
    return spray;
}
/* from m756DLL/game:fn_1_6084 */
/* Deletes every spray. */
void fn_1_4DE8(void)
{
    u8 empty;

    do {
        M711_LINKNODE *node = lbl_1_bss_260.next;
        M711_SPRAY *spray = (M711_SPRAY *)node;
        if (spray) {
            M711_SprayDelete(spray);
            fn_1_12CF4(spray);
        }
        empty = 0;
        if (lbl_1_bss_260.prev == &lbl_1_bss_260 && lbl_1_bss_260.prev == lbl_1_bss_260.next) {
            empty = 1;
        }
    } while (!empty);
}
/* from m756DLL/game:fn_1_FE0 */
void fn_1_4EB8(void)
{
    fn_1_5F64(&lbl_1_bss_260, (void (*)(void *))fn_1_4EE8);
}
/* from m779DLL/game:fn_1_87C0 */
void fn_1_4EE8(M711_EFFECT *eff)
{
    HU3D_PARTICLE *particle = Hu3DData[eff->model].hookData;
    if (particle->dataCnt < 0 && eff) {
        M711_EffectDelete(eff);
        fn_1_12CF4(eff);
    }
}

/* Dark puffs: thrown out in a random direction at 75 a second, growing and fading. */
void fn_1_4F6C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;
    HU3D_PARTICLE_DATA *data;
    Mtx rotX;
    Mtx rotY;
    HuVecF dir;
    float speed;
    s32 alive;
    s32 a;

    if (particle->count == 0) {
        for (data = particle->data; data != end; data++) {
            speed = 1.0 / fn_1_5DC(1.0);
            PSMTXRotRad(rotX, 'X', 0.017453292f * (180.0f * fn_1_224D4() - 90.0f));
            PSMTXRotRad(rotY, 'Y', 0.017453292f * (360.0f * fn_1_224D4() - 180.0f));
            PSMTXConcat(rotY, rotX, rotX);
            PSMTXMultVec(rotX, (Vec *)&lbl_1_rodata_148, &dir);
            data->vel.x = dir.x * speed;
            data->vel.y = dir.y * speed;
            data->vel.z = dir.z * speed;
            data->pos.x = dir.x;
            data->pos.y = dir.y;
            data->pos.z = dir.z;
            data->color.r = 0;
            data->color.g = 0;
            data->color.b = 0;
            data->color.a = 0xFF;
        }
    }
    alive = 0;
    for (data = particle->data; data != end; data++) {
        if (!lbl_1_bss_26C) {
            lbl_1_bss_268 = 200.0f / fn_1_548(1.0f);
            lbl_1_bss_26C = 1;
        }
        data->scale += lbl_1_bss_268;
        a = data->color.a - 16;
        if (a < 0) {
            a = 0;
            data->scale = 0.0f;
            particle->dataCnt = -1;
        }
        data->color.a = a;
        alive++;
    }
    particle->emitCnt = alive;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

/* from m779DLL/game:fn_1_9074 */
M711_CATCHFX *fn_1_51D4(M711_CATCHFX *fx, HuVecF *pos)
{
    M711_NodeInit(&fx->node);
    fn_1_1DFF8(&fx->node, &lbl_1_bss_27C);
    fx->model = Hu3DParticleCreate(M711_SprAnim(1), 1);
    Hu3DModelPosSetV(fx->model, pos);
    Hu3DModelLayerSet(fx->model, 7);
    Hu3DParticleScaleSet(fx->model, 30.0f + 50.0f * fn_1_224D4());
    Hu3DParticleHookSet(fx->model, fn_1_5510);
    Hu3DParticleTPLvlSet(fx->model, 0.0f);
    Hu3DParticleBlendModeSet(fx->model, 0);
    fx->unkC = 0;
    return fx;
}
/* from m756DLL/game:fn_1_E9C */
M711_LINKNODE *fn_1_52CC(M711_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1DF40(node, 0);
        if (del > 0) {
            fn_1_12CF4(node);
        }
    }
    return node;
}
/* from m756DLL/game:fn_1_601C */
M711_SPRAY *fn_1_5324(M711_SPRAY *spray, s16 del)
{
    if (spray) {
        M711_SprayDelete(spray);
        if (del > 0) {
            fn_1_12CF4(spray);
        }
    }
    return spray;
}
/* from m756DLL/game:fn_1_6084 */
/* Deletes every spray. */
void fn_1_538C(void)
{
    u8 empty;

    do {
        M711_LINKNODE *node = lbl_1_bss_27C.next;
        M711_SPRAY *spray = (M711_SPRAY *)node;
        if (spray) {
            M711_SprayDelete(spray);
            fn_1_12CF4(spray);
        }
        empty = 0;
        if (lbl_1_bss_27C.prev == &lbl_1_bss_27C && lbl_1_bss_27C.prev == lbl_1_bss_27C.next) {
            empty = 1;
        }
    } while (!empty);
}
/* from m756DLL/game:fn_1_FE0 */
void fn_1_545C(void)
{
    fn_1_5FC4(&lbl_1_bss_27C, (void (*)(void *))fn_1_548C);
}
/* from m779DLL/game:fn_1_87C0 */
void fn_1_548C(M711_EFFECT *eff)
{
    HU3D_PARTICLE *particle = Hu3DData[eff->model].hookData;
    if (particle->dataCnt < 0 && eff) {
        M711_EffectDelete(eff);
        fn_1_12CF4(eff);
    }
}
/* from m748DLL/game:fn_1_68A4 */
void fn_1_5510(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;
    HU3D_PARTICLE_DATA *data;
    Mtx rotX;
    Mtx rotY;
    HuVecF dir;
    float speed;
    const u8 *col;
    s32 a;

    if (particle->count == 0) {
        for (data = particle->data; data != end; data++) {
            speed = 1.0 / fn_1_5DC(1.0);
            PSMTXRotRad(rotX, 'X', 0.017453292f * (180.0f * fn_1_224D4() - 90.0f));
            PSMTXRotRad(rotY, 'Y', 0.017453292f * (360.0f * fn_1_224D4() - 180.0f));
            PSMTXConcat(rotY, rotX, rotX);
            PSMTXMultVec(rotX, &lbl_1_rodata_178, &dir);
            data->vel.x = dir.x * speed;
            data->vel.y = dir.y * speed;
            data->vel.z = dir.z * speed;
            data->pos.x = dir.x;
            data->pos.y = dir.y;
            data->pos.z = dir.z;
            col = (const u8 *)&lbl_1_rodata_184[fn_1_22450() & 7];
            data->color.r = col[0];
            data->color.g = col[1];
            data->color.b = col[2];
            data->color.a = col[3];
            data->zRot = 3.141592653589793 * (360.0f * fn_1_224D4()) / 180.0;
        }
    }
    for (data = particle->data; data != end; data++) {
        PSVECAdd(&data->vel, &data->pos, &data->pos);
        a = data->color.a - particle->emitCnt;
        if (a < 0) {
            a = 0;
            data->scale = 0.0f;
            particle->dataCnt = -1;
        }
        data->color.a = a;
        data->zRot = 3.141592653589793 * (5.0 + 180.0 * (data->zRot / 3.141592653589793)) / 180.0;
    }
    particle->emitCnt++;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

/* A streak at pos moving by vel each frame. */
M711_STREAK *fn_1_57CC(M711_STREAK *streak, HuVecF *pos, HuVecF *vel)
{
    M711_LINKNODE *node = &streak->node;
    fn_1_1DF34(node);
    fn_1_1F964(&streak->model, (HU3D_MODEL_HOOK)fn_1_5970);
    streak->pos = *pos;
    streak->vel = *vel;
    fn_1_1DFF8(&streak->node, &lbl_1_bss_290);
    fn_1_2026C(&streak->model, streak);
    fn_1_200C0(&streak->model, 7);
    streak->frame = 0;
    return streak;
}

/* from m756DLL/game:fn_1_6628 */
M711_LINKNODE *fn_1_5894(M711_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1DF40(node, 0);
        if (del > 0) {
            fn_1_12CF4(node);
        }
    }
    return node;
}
/* from m756DLL/game:fn_1_6680 */
M711_RIPPLE *fn_1_58EC(M711_RIPPLE *ripple, s16 del)
{
    if (ripple) {
        M711_RippleDelete(ripple);
        if (del > 0) {
            fn_1_12CF4(ripple);
        }
    }
    return ripple;
}
/* from m756DLL/game:fn_1_6704 */
void fn_1_5970(HU3D_MODEL *model, Mtx *mtx)
{
    M711_RIPPLE *ripple = model->hookData;
    fn_1_5BB0(ripple, mtx);
}
/* from m756DLL/game:fn_1_6748 */
/* Deletes every ripple. */
void fn_1_59B4(void)
{
    u8 empty;

    do {
        M711_LINKNODE *node = lbl_1_bss_290.next;
        M711_RIPPLE *ripple = (M711_RIPPLE *)node;
        if (ripple) {
            M711_RippleDelete(ripple);
            fn_1_12CF4(ripple);
        }
        empty = 0;
        if (lbl_1_bss_290.prev == &lbl_1_bss_290 && lbl_1_bss_290.prev == lbl_1_bss_290.next) {
            empty = 1;
        }
    } while (!empty);
}
/* from m756DLL/game:fn_1_6834 */
void fn_1_5AA0(void)
{
    fn_1_6024(&lbl_1_bss_290, (void (*)(M711_LINKNODE *))fn_1_5AD0);
}
/* from m756DLL/game:fn_1_6864 */
void fn_1_5AD0(M711_RIPPLE *ripple)
{
    fn_1_5AF8(ripple);
}

/* Moves the streak; deletes it after 64 frames. */
void fn_1_5AF8(M711_STREAK *streak)
{
    streak->frame++;
    streak->pos.x += streak->vel.x;
    streak->pos.y += streak->vel.y;
    streak->pos.z += streak->vel.z;
    if (streak->frame > 64 && streak) {
        M711_RippleDelete(streak);
        fn_1_12CF4(streak);
    }
}

/* Draws the streak: a thin triangle from its position back along half its travel so far,
 * fading in towards the tail. */
void fn_1_5BB0(M711_STREAK *streak, Mtx *mtx)
{
    Mtx m;
    float t;
    float x;
    float y;
    float z;
    s32 a;

    PSMTXTrans(m, streak->pos.x, streak->pos.y, streak->pos.z);
    PSMTXConcat(*mtx, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    t = 0.5f * streak->frame;
    x = streak->vel.x * t;
    y = streak->vel.y * t;
    z = streak->vel.z * t;
    a = streak->frame * 3;
    GXBegin(GX_TRIANGLES, GX_VTXFMT0, 3);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXColor4u8(0xFF, 0xFF, 0xFF, 0);
    GXPosition3f32(5.0f + x, y, z);
    GXColor4u8(0xFF, 0xFF, 0xFF, a);
    GXPosition3f32(x - 5.0f, y, z);
    GXColor4u8(0xFF, 0xFF, 0xFF, a);
}

/* from m756DLL/game:fn_1_6DC4 */
void *fn_1_5EA8(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_14 = NULL;
        if (del > 0) {
            fn_1_12CF4(obj);
        }
    }
    return obj;
}
/* from m756DLL/game:fn_1_175C */
void fn_1_5F04(M711_LINKNODE *head, void (*func)(void *))
{
    M711_LINKNODE *end = head;
    M711_LINKNODE *first = head->prev;
    M711_LINKNODE *f = first;
    fn_1_622C(f, end, func);
}
/* from m756DLL/game:fn_1_175C */
void fn_1_5F64(M711_LINKNODE *head, void (*func)(void *))
{
    M711_LINKNODE *end = head;
    M711_LINKNODE *first = head->prev;
    M711_LINKNODE *f = first;
    fn_1_61CC(f, end, func);
}
/* from m756DLL/game:fn_1_6E20 */
void fn_1_5FC4(M711_LINKNODE *head, void (*func)(void *))
{
    M711_LINKNODE *end = head;
    M711_LINKNODE *first = head->prev;
    M711_LINKNODE *f = first;
    fn_1_616C(f, end, func);
}
/* from m756DLL/game:fn_1_6E80 */
/* Calls func on every node of list, moving each to the back first, so that func may delete it. */
void fn_1_6024(M711_LINKNODE *list, void (*func)(M711_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M711_LINKNODE tmp;
        fn_1_1DF34(&tmp);
        fn_1_1E028(list, &tmp);
        while (!(tmp.next == &tmp && tmp.next == tmp.prev)) {
            M711_LINKNODE *node = tmp.next;
            fn_1_1DFA4(node);
            fn_1_1DFF8(node, list);
            func(node);
        }
        fn_1_1DF40(&tmp, 0);
    }
}
/* from m756DLL/game:fn_1_6F70 */
M711_LINKNODE *fn_1_6114(M711_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1DF40(node, 0);
        if (del > 0) {
            fn_1_12CF4(node);
        }
    }
    return node;
}
/* from m756DLL/game:fn_1_6FC8 */
void fn_1_616C(M711_LINKNODE *it, M711_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M711_LINKNODE *next = it->prev;
            it = next;
        }
    }
}
/* from m756DLL/game:fn_1_17BC */
void fn_1_61CC(M711_LINKNODE *it, M711_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M711_LINKNODE *next = it->prev;
            it = next;
        }
    }
}
/* from m756DLL/game:fn_1_17BC */
void fn_1_622C(M711_LINKNODE *it, M711_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M711_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

/* Static init of file 5: the four effect lists. */
void fn_1_628C(void)
{
    M711_LINKNODE *head;
    head = &lbl_1_bss_244;
    fn_1_1DF34(head);
    fn_1_12A24(head, (void (*)(void *, s32))fn_1_6418, &lbl_1_bss_238);
    head = &lbl_1_bss_260;
    fn_1_1DF34(head);
    fn_1_12A24(head, (void (*)(void *, s32))fn_1_63C0, &lbl_1_bss_254);
    head = &lbl_1_bss_27C;
    fn_1_1DF34(head);
    fn_1_12A24(head, (void (*)(void *, s32))fn_1_6368, &lbl_1_bss_270);
    head = &lbl_1_bss_290;
    fn_1_1DF34(head);
    fn_1_12A24(head, (void (*)(void *, s32))fn_1_6114, &lbl_1_bss_284);
}
