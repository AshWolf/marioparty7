#include "REL/m756DLL.h"
#include "REL/m756DLL_vec.h"

/* m756: the goomba minigame (models kuribo1..kuribo14). This is an engine REL (see lib.c);
 * the game code below is the minigame itself, eight files split at the .ctors static inits
 * (88C, 181C, 3F44, 4054, 5C10, 7028, 7EF4, BBD0) kept in one C file. Written from the asm
 * (all-C first), with helpers ported from m748, m777 and m701 where the code is the same. */

static inline void *M756_VecData(M756_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M756_VecFree(M756_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_12308(data);
}

#define M756_CALLPTMF(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M756_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M756_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))
#define M756_SETSTATE(obj, lbl)      \
    {                                \
        M756_PTMF next = lbl;        \
        (obj)->state = next;         \
    }

/* Angles: degrees to the 16-bit angle unit and back. */
#define M756_DEG2ANG 182.04444444444445
#define M756_ANG2DEG 0.0054931640625

static inline s32 M756_DegToAng(float deg)
{
    return (s32)(M756_DEG2ANG * deg);
}

static inline s32 M756_AngWrap(s32 ang)
{
    return (s32)(u16)(ang - 0x8000) - 0x8000;
}

static inline float M756_AngToDeg(s32 ang)
{
    return M756_ANG2DEG * ang;
}

/* (rand - 0.5) * range * 100: a random coordinate in hundredths. */
static inline float M756_RandSpread(float range)
{
    return 100.0f * (range * (fn_1_21AE8() - 0.5f));
}

extern M756_LINKNODE lbl_1_bss_3B4; /* the event listeners (lib.c) */

/* ---- types ---- */

/* The minigame object: core, script thread, object manager, the best record and the record
 * display. */
typedef struct M756_GAME_s {
    M756_MGCORE core; /* 0x000 */
    M756_THREAD thread; /* 0x030 */
    M756_GOBJMAN man; /* 0x368 */
    s32 record; /* 0x398: GWMgRecordGet(11), the best count */
    struct M756_RECORD_s *recordObj; /* 0x39C */
} M756_GAME;

/* A goomba in the background crowd (0x4C, in the list at lbl_1_bss_44). It wanders between
 * random points and is drawn by a copy of the crowd model. */
typedef struct M756_KURI_s {
    M756_LINKNODE node; /* 0x00 */
    M756_PTMF state; /* 0x08 */
    HuVecF pos; /* 0x14 */
    HuVecF target; /* 0x20 */
    M756_MODEL model; /* 0x2C */
    u8 pad2E[2];
    float rotY; /* 0x30 */
    float speed; /* 0x34 */
    float speedTarget; /* 0x38 */
    s32 timer; /* 0x3C: frames to the next target */
    s32 unk40; /* 0x40 */
    float turn; /* 0x44 */
    float turnTarget; /* 0x48 */
} M756_KURI;

/* The crowd (0x14, lbl_1_bss_10): a listener with the goomba model the crowd copies. */
typedef struct M756_CROWD_s {
    M756_LISTENER listener; /* 0x00 */
    M756_MODEL model; /* 0x10 */
    u8 pad12[2];
} M756_CROWD;

/* The goomba ring on the stage (0x20, lbl_1_bss_C): a listener with the goombas' motions,
 * the goomba model they copy and the stage model with their spots (kuribo1..kuribo14). */
typedef struct M756_RING_s {
    M756_LISTENER listener; /* 0x00 */
    M756_VECTOR motions; /* 0x10: s16 joint motion ids (0 idle, 1 once, 2 loop) */
    M756_MODEL model; /* 0x1C: the goomba */
    M756_MODEL stage; /* 0x1E */
} M756_RING;

/* A goomba standing on one of the 14 spots (0x34, in the list at lbl_1_bss_1F8), with a
 * round shadow drawn by its own hook model. */
typedef struct M756_GOOMBA_s {
    M756_LINKNODE node; /* 0x00 */
    M756_PTMF state; /* 0x08 */
    s32 motion; /* 0x14: index of the motion playing, -1 at first */
    M756_MODEL model; /* 0x18 */
    s16 shadow; /* 0x1A: hook model */
    s32 spot; /* 0x1C */
    HuVecF pos; /* 0x20 */
    s32 frame; /* 0x2C */
    s32 timer; /* 0x30 */
} M756_GOOMBA;

/* The camera (0xB8, lbl_1_bss_20): follows the players along the course, with a shadow
 * scene that frames them and a debug camera. */
typedef struct M756_CAMOBJ_s {
    M756_LISTENER listener; /* 0x00 */
    M756_CAMERA cam; /* 0x10 */
    s32 unk34; /* 0x34 */
    M756_PTMF state; /* 0x38 */
    M756_GOOMBA *focusObj; /* 0x44 */
    s16 motion; /* 0x48: the opening camera motion's model, -1 when none */
    u8 pad4A[2];
    M756_SHADOW *shadow; /* 0x4C */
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
    M756_DEBUGCAM debug; /* 0x90 */
} M756_CAMOBJ;

/* The effect sprites (0x1C, lbl_1_bss_1C): three particle sprites. */
typedef struct M756_SPRITES_s {
    M756_LISTENER listener; /* 0x00 */
    ANIMDATA *anims[3]; /* 0x10 */
} M756_SPRITES;

/* A spray of particles thrown up and falling (0x28, in the list at lbl_1_bss_30C). */
typedef struct M756_SPRAY_s {
    M756_LINKNODE node; /* 0x00 */
    s16 model; /* 0x08: particle model */
    u8 padA[2];
    HuVecF pos; /* 0x0C */
    HuVecF vel; /* 0x18 */
    s32 unk24; /* 0x24 */
} M756_SPRAY;

/* A ring of light spreading on the ground (0x28, in the list at lbl_1_bss_330). */
typedef struct M756_RIPPLE_s {
    M756_LINKNODE node; /* 0x00 */
    M756_MODEL model; /* 0x08: drawn by its hook */
    u8 padA[2];
    HuVecF pos; /* 0x0C */
    float scale; /* 0x18 */
    float maxScale; /* 0x1C */
    s32 frame; /* 0x20 */
    s32 alpha; /* 0x24 */
} M756_RIPPLE;

/* The stage (0x20, lbl_1_bss_18): seven models. */
typedef struct M756_STAGE_s {
    M756_LISTENER listener; /* 0x00 */
    M756_MODEL models[7]; /* 0x10 */
} M756_STAGE;

/* Something floating at the sides of the course, wobbling (0x34, in the list at
 * lbl_1_bss_344). */
typedef struct M756_FLOATER_s {
    M756_LINKNODE node; /* 0x00 */
    HuVecF pos; /* 0x08 */
    HuVecF phase; /* 0x14: x and z phases in degrees */
    HuVecF speed; /* 0x20: degrees per frame */
    M756_MODEL model; /* 0x2C */
    u8 pad2E[2];
    s32 unk30; /* 0x30 */
} M756_FLOATER;

/* A player (0x100, in the list at lbl_1_bss_36C): rides down the ramp on a board, leaves
 * it at the lip and glides as far as possible before dropping into the water. */
typedef struct M756_JUMPER_s {
    M756_LINKNODE node; /* 0x00 */
    float score; /* 0x08: the distance */
    u8 done; /* 0x0C: in the water */
    u8 winner; /* 0x0D */
    u8 padE[2];
    s32 padNo; /* 0x10: -1 for a computer player */
    HuVecF pos; /* 0x14 */
    HuVecF fallPos; /* 0x20: where the board fell */
    HuVecF dispPos; /* 0x2C */
    HuVecF prevPos; /* 0x38 */
    M756_PTMF state; /* 0x44 */
    s32 playerNo; /* 0x50: unused */
    s32 no; /* 0x54 */
    s32 charNo; /* 0x58 */
    s32 motion; /* 0x5C */
    s32 comDif; /* 0x60 */
    M756_MODEL chr; /* 0x64 */
    M756_MODEL board; /* 0x66 */
    M756_MODEL shadow; /* 0x68 */
    M756_MODEL splash; /* 0x6A */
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
    M756_VECTOR motions; /* 0xF0: s16 */
    u32 padFC;
} M756_JUMPER;

/* ---- prototypes ---- */
float fn_1_0(float a, float b);
float fn_1_B8(float a, float b, float max);
M756_GAME *fn_1_21C(M756_GAME *game);
M756_GAME *fn_1_290(M756_GAME *game, s16 del);
void fn_1_31C(M756_GAME *game);
void fn_1_4C8(M756_GAME *game);
void fn_1_504(M756_GAME *game);
void fn_1_610(M756_GAME *game);
u8 fn_1_790(M756_GAME *game);
u8 fn_1_844(M756_GAME *game);
void fn_1_864(M756_GAME *game);
void fn_1_868(M756_GAME *game);
void fn_1_88C(void);
void fn_1_928(void *thread);
void fn_1_930(void *thread, s16 del);
void fn_1_938(HuVecF *out);
M756_CROWD *fn_1_9E0(M756_CROWD *crowd);
M756_MODEL *fn_1_B84(M756_MODEL *model, s16 del);
M756_CROWD *fn_1_BE4(M756_CROWD *crowd, s16 del);
void fn_1_CA8(M756_CROWD *crowd);
void fn_1_CC8(M756_CROWD *crowd, s32 ch);
M756_KURI *fn_1_CF0(M756_KURI *kuri, M756_MODEL *src, HuVecF *pos);
M756_LINKNODE *fn_1_E9C(M756_LINKNODE *node, s16 del);
void fn_1_EF4(void);
void fn_1_FE0(void);
void fn_1_1010(M756_KURI *kuri);
void fn_1_1050(M756_KURI *kuri);
void fn_1_10CC(M756_KURI *kuri);
void fn_1_1288(M756_KURI *kuri);
void fn_1_151C(M756_KURI *kuri);
void *fn_1_1624(void *obj, s16 del);
M756_LISTENER *fn_1_1680(M756_LISTENER *listener, s16 del);
M756_LINKNODE *fn_1_16EC(M756_LINKNODE *node, s16 del);
void fn_1_1744(M756_LISTENER *listener);
float fn_1_1748(float sec);
void fn_1_175C(M756_LINKNODE *head, void (*func)(void *));
void fn_1_17BC(M756_LINKNODE *it, M756_LINKNODE *end, void (*func)(void *));
void fn_1_181C(void);
M756_LINKNODE *fn_1_1874(M756_LINKNODE *node, s16 del);
M756_RING *fn_1_18CC(M756_RING *ring);
M756_VECTOR *fn_1_1BC0(M756_VECTOR *vec, s16 del);
M756_VECTOR *fn_1_1C54(M756_VECTOR *vec, s16 del);
s16 fn_1_1CE0(M756_RING *ring, u32 dataNum);
M756_RING *fn_1_1D78(M756_RING *ring, s16 del);
void fn_1_1EBC(M756_RING *ring);
void fn_1_1EDC(M756_RING *ring, s32 spot, HuVecF *pos);
void fn_1_1F3C(M756_RING *ring, s32 ch);
M756_GOOMBA *fn_1_1F64(M756_GOOMBA *goomba, M756_MODEL *src, s32 spot);
M756_LINKNODE *fn_1_2120(M756_LINKNODE *node, s16 del);
M756_GOOMBA *fn_1_2178(M756_GOOMBA *goomba, s16 del);
void fn_1_2204(void);
void fn_1_22F8(void);
void fn_1_2328(M756_GOOMBA *goomba);
void fn_1_2374(M756_GOOMBA *goomba);
void fn_1_246C(M756_GOOMBA *goomba, s32 motion, u8 once);
void fn_1_253C(M756_GOOMBA *goomba);
void fn_1_28FC(M756_GOOMBA *goomba);
void fn_1_2CD0(M756_GOOMBA *goomba);
void fn_1_30C0(M756_GOOMBA *goomba);
void fn_1_3494(M756_GOOMBA *goomba);
void fn_1_3550(HU3D_MODEL *model, Mtx *mtx);
void fn_1_3598(M756_GOOMBA *goomba, Mtx *mtx);
void fn_1_35C8(M756_GOOMBA *goomba, Mtx *mtx);
M756_VECTOR *fn_1_3854(M756_VECTOR *vec, s16 del);
s16 *fn_1_38D8(M756_VECTOR *vec, u32 i);
void fn_1_3950(M756_VECTOR *vec, s16 *pos, u32 num, s16 *value);
void fn_1_3D00(M756_VECTOR *vec, u32 num);
void *fn_1_3E28(void *obj, s16 del);
void fn_1_3E84(M756_LINKNODE *head, void (*func)(void *));
void fn_1_3EE4(M756_LINKNODE *it, M756_LINKNODE *end, void (*func)(void *));
void fn_1_3F44(void);
M756_LINKNODE *fn_1_3F9C(M756_LINKNODE *node, s16 del);
void ObjectSetup(void);
void fn_1_4054(void);
M756_CAMOBJ *fn_1_40D4(M756_CAMOBJ *cam);
M756_CAMOBJ *fn_1_4298(M756_CAMOBJ *cam, s16 del);
void fn_1_4364(M756_CAMOBJ *cam);
void fn_1_4430(M756_CAMOBJ *cam, HuVecF *pos, u8 *done);
void fn_1_45F4(M756_CAMOBJ *cam, HuVecF *pos, u8 *done);
void fn_1_4834(M756_CAMOBJ *cam, float zFar, float zNear);
M756_VECTOR *fn_1_4A20(M756_VECTOR *vec, s16 del);
M756_VECTOR *fn_1_4AB4(M756_VECTOR *vec, s16 del);
void fn_1_4B40(M756_CAMOBJ *cam);
void fn_1_50A0(M756_CAMOBJ *cam);
void fn_1_51DC(M756_CAMOBJ *cam);
void fn_1_524C(M756_CAMOBJ *cam);
void fn_1_5288(M756_CAMOBJ *cam);
void fn_1_5358(M756_CAMOBJ *cam, s32 arg);
void fn_1_5438(M756_CAMOBJ *cam);
void fn_1_543C(M756_CAMOBJ *cam, s32 ch);
void fn_1_5574(M756_CAMOBJ *cam);
void fn_1_56CC(M756_CAMOBJ *cam);
void fn_1_5740(M756_CAMOBJ *cam);
void *fn_1_5778(void *obj, s16 del);
M756_VECTOR *fn_1_57D4(M756_VECTOR *vec, s16 del);
void fn_1_5C10(void);
M756_FITTARGET *fn_1_5C6C(M756_FITTARGET *t);
M756_SPRITES *fn_1_5C70(M756_SPRITES *spr);
M756_SPRITES *fn_1_5D54(M756_SPRITES *spr, s16 del);
ANIMDATA *fn_1_5E24(s32 no);
void fn_1_5E5C(M756_SPRITES *spr, s32 ch);
void fn_1_5E74(M756_SPRITES *spr);
M756_SPRAY *fn_1_5E98(M756_SPRAY *spray, HuVecF *pos, HuVecF *vel);
M756_LINKNODE *fn_1_5FC4(M756_LINKNODE *node, s16 del);
M756_SPRAY *fn_1_601C(M756_SPRAY *spray, s16 del);
void fn_1_6084(void);
void fn_1_6154(void);
void fn_1_6184(M756_SPRAY *spray);
void fn_1_6260(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M756_RIPPLE *fn_1_655C(M756_RIPPLE *ripple, HuVecF *pos);
M756_LINKNODE *fn_1_6628(M756_LINKNODE *node, s16 del);
M756_RIPPLE *fn_1_6680(M756_RIPPLE *ripple, s16 del);
void fn_1_6704(HU3D_MODEL *model, Mtx *mtx);
void fn_1_6748(void);
void fn_1_6834(void);
void fn_1_6864(M756_RIPPLE *ripple);
void fn_1_688C(M756_RIPPLE *ripple);
void fn_1_6998(M756_RIPPLE *ripple, Mtx *mtx);
void *fn_1_6DC4(void *obj, s16 del);
void fn_1_6E20(M756_LINKNODE *head, void (*func)(void *));
void fn_1_6E80(M756_LINKNODE *list, void (*func)(M756_LINKNODE *));
M756_LINKNODE *fn_1_6F70(M756_LINKNODE *node, s16 del);
void fn_1_6FC8(M756_LINKNODE *it, M756_LINKNODE *end, void (*func)(void *));
void fn_1_7028(void);
M756_LINKNODE *fn_1_70BC(M756_LINKNODE *node, s16 del);
M756_STAGE *fn_1_7114(M756_STAGE *stage);
M756_STAGE *fn_1_7464(M756_STAGE *stage, s16 del);
void fn_1_75FC(M756_STAGE *stage);
void fn_1_761C(M756_STAGE *stage, s32 ch);
M756_FLOATER *fn_1_76B8(M756_FLOATER *floater, M756_MODEL *src, HuVecF *pos);
M756_LINKNODE *fn_1_7A78(M756_LINKNODE *node, s16 del);
void fn_1_7AD0(void);
void fn_1_7BBC(void);
void fn_1_7BEC(M756_FLOATER *floater);
void fn_1_7C24(M756_FLOATER *floater);
void fn_1_7D08(M756_FLOATER *floater);
void *fn_1_7DD8(void *obj, s16 del);
void fn_1_7E34(M756_LINKNODE *head, void (*func)(void *));
void fn_1_7E94(M756_LINKNODE *it, M756_LINKNODE *end, void (*func)(void *));
void fn_1_7EF4(void);
float fn_1_7FA4(float a, float b);
float fn_1_805C(float a, float b, float max);
void fn_1_81C0(HuVecF *out, s32 i);
void fn_1_8220(void);
M756_JUMPER *fn_1_82C4(M756_JUMPER *jumper, s32 no);
M756_JUMPER *fn_1_87D0(M756_JUMPER *jumper, s16 del);
s16 fn_1_891C(M756_JUMPER *jumper, u32 dataNum);
void fn_1_8998(void);
void fn_1_89C8(void);
s32 fn_1_8DE4(void);
void fn_1_8E70(void);
void fn_1_8EF8(M756_JUMPER *jumper);
void fn_1_900C(HuVecF *pos, u8 *done);
void fn_1_90A4(M756_JUMPER *jumper);
void fn_1_90D4(M756_JUMPER *jumper);
u8 fn_1_9150(void);
void fn_1_91F8(M756_JUMPER *jumper);
void fn_1_923C(M756_JUMPER *jumper);
void fn_1_926C(M756_JUMPER *jumper);
void fn_1_92B0(M756_JUMPER *jumper);
void fn_1_92E0(M756_JUMPER *jumper);
void fn_1_9334(M756_JUMPER *jumper);
void fn_1_95D0(M756_JUMPER *jumper);
void fn_1_9660(M756_JUMPER *jumper, s32 motion, u8 once);
void fn_1_9714(M756_JUMPER *jumper, s32 motion, s32 unused);
void fn_1_979C(M756_JUMPER *jumper);
void fn_1_9880(M756_JUMPER *jumper);
u8 fn_1_9BE8(void);
void fn_1_9C6C(M756_JUMPER *jumper);
void fn_1_9CB0(M756_JUMPER *jumper, float x);
void fn_1_9F50(M756_JUMPER *jumper);
void fn_1_A118(M756_JUMPER *jumper);
void fn_1_A228(M756_JUMPER *jumper);
void fn_1_A3E8(M756_JUMPER *jumper);
u8 fn_1_AACC(M756_JUMPER *jumper, HuVecF *stick);
void fn_1_B288(M756_JUMPER *jumper);
float fn_1_B434(M756_JUMPER *jumper);
void fn_1_B4F8(M756_JUMPER *jumper, float *x);
void fn_1_B72C(M756_JUMPER *jumper, HuVecF *stick);
float fn_1_BAA8(HuVecF *pos);
u8 fn_1_BB70(M756_JUMPER *jumper);
M756_LINKNODE *fn_1_BB78(M756_LINKNODE *node, s16 del);
void fn_1_BBD0(void);
void * fn_1_BD14();
void * fn_1_BD74();
void * fn_1_BE3C();
void * fn_1_C3B4();
void * fn_1_C424();
void * fn_1_C4D0();
void * fn_1_C50C();
void * fn_1_C82C();
void fn_1_C8D8();
void * fn_1_C8E8();
void * fn_1_C9F4();
void * fn_1_CA1C();
void * fn_1_CAB8();
void * fn_1_CB14();
void * fn_1_CB70();
void * fn_1_CD80();
void * fn_1_CE14();
void * fn_1_CEA0();
void * fn_1_CFBC();
void * fn_1_CFD4();
void * fn_1_D044();
void * fn_1_D2FC();
void * fn_1_D334();
void * fn_1_D44C();
void * fn_1_D498();
void * fn_1_D4F8();
void * fn_1_D548();
void * fn_1_DB04();
void * fn_1_DB8C();
void * fn_1_DC10();
void * fn_1_DD08();

/* ---- first file (0-90C): angle helpers and the minigame object ---- */

s32 lbl_1_bss_0;
s32 lbl_1_bss_4;
s32 lbl_1_bss_8;

/* Signed difference a - b of two angles in degrees, wrapped to -180..180. */
float fn_1_0(float a, float b)
{
    s32 angA = M756_DegToAng(a);
    s32 angB = M756_DegToAng(b);
    s32 diff = M756_AngWrap(angA - angB);
    return M756_AngToDeg(diff);
}

/* The same difference, clamped to -max..max. */
float fn_1_B8(float a, float b, float max)
{
    s32 angA = M756_DegToAng(a);
    s32 angB = M756_DegToAng(b);
    float diff = M756_AngToDeg(M756_AngWrap(angA - angB));
    float out;
    if (diff < -max) {
        out = -max;
    }
    else if (diff > max) {
        out = max;
    }
    else {
        out = diff;
    }
    return out;
}

extern void *lbl_1_data_0[12];
void fn_1_504(M756_GAME *game);
void fn_1_610(M756_GAME *game);
u8 fn_1_790(M756_GAME *game);
u8 fn_1_844(M756_GAME *game);

M756_GAME *fn_1_21C(M756_GAME *game)
{
    fn_1_1E240(&game->core);
    fn_1_246C4(&game->thread, 0x8000);
    game->core.vtbl = lbl_1_data_0;
    game->thread.vtbl = lbl_1_data_0 + 6;
    fn_1_1B0FC(&game->man);
    game->record = GWMgRecordGet(11);
    return game;
}

M756_GAME *fn_1_290(M756_GAME *game, s16 del)
{
    if (game) {
        game->core.vtbl = lbl_1_data_0;
        game->thread.vtbl = lbl_1_data_0 + 6;
        fn_1_1B20C(&game->man, -1);
        fn_1_24740(&game->thread, 0);
        fn_1_1E2C4(&game->core, 0);
        if (del > 0) {
            fn_1_12308(game);
        }
    }
    return game;
}

/* Creates the minigame's objects. */
void fn_1_31C(M756_GAME *game)
{
    void *obj;
    s32 i;

    fn_1_21A34(OSGetTick());
    obj = fn_1_12208(0x20);
    if (obj) {
        obj = fn_1_7114(obj);
    }
    obj = fn_1_12208(0xB8);
    if (obj) {
        obj = fn_1_40D4(obj);
    }
    obj = fn_1_12208(0x130);
    if (obj) {
        obj = fn_1_CB70(obj);
    }
    obj = fn_1_12208(0x14);
    if (obj) {
        obj = fn_1_9E0(obj);
    }
    obj = fn_1_12208(0x20);
    if (obj) {
        obj = fn_1_18CC(obj);
    }
    obj = fn_1_12208(0x1C);
    if (obj) {
        obj = fn_1_5C70(obj);
    }
    obj = fn_1_12208(0xB4);
    if (obj) {
        obj = fn_1_BD74(obj);
    }
    if (!_CheckFlag(0x30002) && !_CheckFlag(0x10010)) {
        obj = fn_1_12208(0x30);
        if (obj) {
            obj = fn_1_C50C(obj, game->record, 1);
        }
        game->recordObj = obj;
    }
    for (i = 0; i < 4; i++) {
        obj = fn_1_12208(0x100);
        if (obj) {
            obj = fn_1_82C4(obj, i);
        }
    }
    CharEffectLayerSet(7);
}

void fn_1_4C8(M756_GAME *game)
{
    fn_1_247EC(&game->thread, 0);
    fn_1_1E048();
    fn_1_8998();
    fn_1_1B6C0();
}

/* The script: channel 0 is the opening, 1 the start, 2 the game until it ends, then the
 * finish (fn_1_610). */
void fn_1_504(M756_GAME *game)
{
    s32 se;
    s32 stream;

    fn_1_E1E4(1, 0x30, 0x50, 1.2f);
    fn_1_1DF24(0);
    fn_1_1EB5C();
    fn_1_E164(0x6A2);
    se = fn_1_E164(0x6A4);
    while (!fn_1_1DFBC()) {
        fn_1_24870(&game->thread, 0);
    }
    stream = HuAudBGMPlay(0x41);
    fn_1_1DF24(1);
    fn_1_1E7C0();
    while (!fn_1_1E880()) {
        fn_1_24870(&game->thread, 0);
    }
    fn_1_1DF24(2);
    while (!fn_1_844(game)) {
        fn_1_24870(&game->thread, 0);
    }
    fn_1_E18C(se);
    HuAudSStreamFadeOut(stream, 1000);
    fn_1_610(game);
    fn_1_1EBB4();
    while (TRUE) {
        fn_1_24870(&game->thread, -1);
    }
}

/* The finish: channel 3, then the results on channel 4 with the new record if there is one. */
void fn_1_610(M756_GAME *game)
{
    u8 newRecord;
    u8 win;
    s16 jingle;
    s32 i;

    fn_1_1DF24(3);
    fn_1_1E820();
    while (!fn_1_1E880()) {
        fn_1_24870(&game->thread, 0);
    }
    fn_1_1EBDC(game ? &game->thread : NULL);
    fn_1_89C8();
    if (_CheckFlag(0x30002)) {
        return;
    }
    fn_1_8E70();
    fn_1_1DF24(4);
    newRecord = 0;
    if (fn_1_790(game) && !_CheckFlag(0x10010)) {
        GWMgRecordSet(11, game->record);
        newRecord = 1;
    }
    fn_1_1EC3C(game ? &game->thread : NULL);
    if (newRecord) {
        fn_1_C8D8(game->recordObj, game->record);
        fn_1_1EADC(game->record);
        while (!fn_1_1E880()) {
            fn_1_24870(&game->thread, 0);
        }
    }
    win = fn_1_9150();
    if (win) {
        jingle = 0x6A;
    }
    else {
        jingle = 0x68;
    }
    HuAudJinglePlay(jingle);
    for (i = 0; i < lbl_1_bss_8; i++) {
        fn_1_24870(&game->thread, 0);
    }
}

/* TRUE when this game's best count beats the record (and stores it). */
u8 fn_1_790(M756_GAME *game)
{
    u8 better = 0;
    float best = fn_1_8DE4();
    if (game->record < best) {
        game->record = best;
        better = 1;
    }
    return better;
}

u8 fn_1_844(M756_GAME *game)
{
    return fn_1_9BE8();
}

void fn_1_864(M756_GAME *game) { }

void fn_1_868(M756_GAME *game)
{
    fn_1_8220();
    fn_1_1E0B8();
}

void fn_1_88C(void)
{
    lbl_1_bss_0 = fn_1_920(2);
    lbl_1_bss_4 = fn_1_90C(3.5);
    lbl_1_bss_8 = fn_1_90C(3.5);
}

/* ---- second file (90C-1874): the goomba crowd behind the stage ---- */

double fn_1_90C(double sec)
{
    return 60.0 * sec;
}

s32 fn_1_920(s32 sec)
{
    return sec * 60;
}

#ifdef __MWERKS__
asm void fn_1_928(void *thread)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_504
}

asm void fn_1_930(void *thread, s16 del)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_290
}
#else
void fn_1_928(void *thread)
{
    fn_1_504((M756_GAME *)((u8 *)thread - 0x30));
}

void fn_1_930(void *thread, s16 del)
{
    fn_1_290((M756_GAME *)((u8 *)thread - 0x30), del);
}
#endif

void *lbl_1_data_0[12] = { NULL, NULL, fn_1_290, fn_1_31C, fn_1_4C8, fn_1_868, NULL, NULL, fn_1_930, fn_1_928,
    fn_1_864, fn_1_504 };

M756_DTORLINK lbl_1_bss_38;
M756_LINKNODE lbl_1_bss_44;
M756_CROWD *lbl_1_bss_10;
double lbl_1_bss_50;
s8 lbl_1_bss_58;

void *lbl_1_data_3C[5];
void *lbl_1_data_50[6];
M756_PTMF lbl_1_data_30;

M756_KURI *fn_1_CF0(M756_KURI *kuri, M756_MODEL *src, HuVecF *pos);
void fn_1_10CC(M756_KURI *kuri);

/* A random point of the crowd area: x and z within +-15 (times 100), y 0. */
void fn_1_938(HuVecF *out)
{
    out->x = M756_RandSpread(30.0f);
    out->y = 0.0f;
    out->z = M756_RandSpread(30.0f);
}

M756_CROWD *fn_1_9E0(M756_CROWD *crowd)
{
    s32 i;
    M756_CROWD *self = crowd;
    HuVecF pos;

    fn_1_1D548(&self->listener.node);
    self->listener.vtbl = lbl_1_data_50;
    self->listener.eventId = 0;
    fn_1_1D60C(&self->listener.node, &lbl_1_bss_3B4);
    lbl_1_bss_10 = crowd;
    crowd->listener.vtbl = lbl_1_data_3C;
    fn_1_1EE94(&crowd->model, 0x860011);
    Hu3DModelAttrSet(crowd->model.id, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 8; i++) {
        void *obj;
        pos.x = M756_RandSpread(30.0f);
        pos.z = 100.0f * (60.0f + 40.0f * (fn_1_21AE8() - 0.5f));
        pos.y = 1100 + i * 50;
        obj = fn_1_12208(0x4C);
        if (obj) {
            obj = fn_1_CF0(obj, &crowd->model, &pos);
        }
    }
    return crowd;
}

M756_MODEL *fn_1_B84(M756_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            fn_1_1F2F8(model, -1);
        }
        if (del > 0) {
            fn_1_12308(model);
        }
    }
    return model;
}

void fn_1_EF4(void);
void fn_1_FE0(void);

M756_CROWD *fn_1_BE4(M756_CROWD *crowd, s16 del)
{
    if (crowd) {
        crowd->listener.vtbl = lbl_1_data_3C;
        fn_1_EF4();
        if (&crowd->model) {
            if (&crowd->model) {
                fn_1_1F2F8(&crowd->model, -1);
            }
        }
        if (&crowd->model) {
            lbl_1_bss_10 = NULL;
        }
        if (crowd) {
            crowd->listener.vtbl = lbl_1_data_50;
            if (crowd) {
                fn_1_1D554(&crowd->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_12308(crowd);
        }
    }
    return crowd;
}

void fn_1_CA8(M756_CROWD *crowd)
{
    fn_1_FE0();
}

void fn_1_CC8(M756_CROWD *crowd, s32 ch)
{
    crowd->listener.eventId &= ~(1 << ch);
    switch (ch) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            break;
    }
}

M756_KURI *fn_1_CF0(M756_KURI *kuri, M756_MODEL *src, HuVecF *pos)
{
    s16 id;
    float scale;

    fn_1_1D548(&kuri->node);
    kuri->pos = *pos;
    fn_1_1F194(&kuri->model, src);
    kuri->speed = 1.0f;
    kuri->unk40 = 0;
    kuri->turn = 0.0f;
    fn_1_1D60C(&kuri->node, &lbl_1_bss_44);
    id = kuri->model.id;
    scale = 0.15f;
    Hu3DModelScaleSet(id, scale, scale, scale);
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(id, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(id, HU3D_ATTR_NOCULL);
    Hu3DMotionTimeSet(id, 0.0f);
    Hu3DModelLayerSet(id, 6);
    Hu3DModelCameraSet(id, 1);
    kuri->rotY = 360.0f * fn_1_21AE8() - 180.0f;
    fn_1_10CC(kuri);
    M756_SETSTATE(kuri, lbl_1_data_30);
    return kuri;
}

M756_LINKNODE *fn_1_E9C(M756_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1D554(node, 0);
        if (del > 0) {
            fn_1_12308(node);
        }
    }
    return node;
}

static inline void M756_KuriDelete(M756_KURI *kuri)
{
    if (&kuri->model && &kuri->model) {
        fn_1_1F2F8(&kuri->model, -1);
    }
    if (kuri) {
        fn_1_1D554(&kuri->node, 0);
    }
    fn_1_12308(kuri);
}

/* Deletes every goomba of the crowd. */
void fn_1_EF4(void)
{
    u8 empty;

    do {
        M756_LINKNODE *node = lbl_1_bss_44.next;
        M756_KURI *kuri = (M756_KURI *)node;
        if (kuri) {
            M756_KuriDelete(kuri);
        }
        empty = 0;
        if (lbl_1_bss_44.prev == &lbl_1_bss_44 && lbl_1_bss_44.prev == lbl_1_bss_44.next) {
            empty = 1;
        }
    } while (!empty);
}

void fn_1_175C(M756_LINKNODE *head, void (*func)(void *));
void fn_1_1010(M756_KURI *kuri);
void fn_1_1050(M756_KURI *kuri);
void fn_1_151C(M756_KURI *kuri);

void fn_1_FE0(void)
{
    fn_1_175C(&lbl_1_bss_44, (void (*)(void *))fn_1_1010);
}

void fn_1_1010(M756_KURI *kuri)
{
    M756_CALLPTMF(kuri->state, kuri);
    fn_1_1050(kuri);
}

/* Puts the model where the goomba is, turned to its heading. */
void fn_1_1050(M756_KURI *kuri)
{
    float rotY = kuri->rotY;
    HuVecF rot;
    rot.x = 0.0f;
    rot.y = rotY;
    rot.z = 0.0f;
    fn_1_1F4F0(&kuri->model, &rot);
    fn_1_1F460(&kuri->model, &kuri->pos);
}

/* Picks the next point to walk to, the time to get there and the walking speed. */
static inline void M756_KuriRetarget(M756_KURI *kuri)
{
    float time = fn_1_920(2);
    float perSec;
    time = fn_1_21AE8() * time;
    kuri->timer = fn_1_920(1) + time;
    kuri->target.x = M756_RandSpread(30.0f);
    kuri->target.z = 100.0f * (60.0f + 40.0f * (fn_1_21AE8() - 0.5f));
    kuri->target.y = 0.0f;
    perSec = 60 / fn_1_920(1);
    kuri->turnTarget = 0.1 * perSec + perSec * fn_1_21AE8();
    kuri->speedTarget = 1.5f + fn_1_21AE8();
}

void fn_1_10CC(M756_KURI *kuri)
{
    M756_KuriRetarget(kuri);
}

/* The walking state: every so often a new target; eases speed and turn rate, turns toward
 * the target and steps forward. */
void fn_1_1288(M756_KURI *kuri)
{
    float angle;

    if (--kuri->timer < 0) {
        M756_KuriRetarget(kuri);
    }
    kuri->speed += 0.05f * (kuri->speedTarget - kuri->speed);
    kuri->turn += 0.05f * (kuri->turnTarget - kuri->turn);
    angle = 180.0 * (atan2(kuri->target.x - kuri->pos.x, kuri->target.z - kuri->pos.z) / M_PI);
    kuri->rotY += fn_1_B8(angle, kuri->rotY, kuri->turn);
    fn_1_151C(kuri);
}

/* Steps forward along the heading: speed * 400 per second. */
void fn_1_151C(M756_KURI *kuri)
{
    HuVecF step;
    HuVecF move;
    Mtx rot;

    if (!lbl_1_bss_58) {
        lbl_1_bss_50 = fn_1_1748(1.0f);
        lbl_1_bss_58 = 1;
    }
    step.x = 0.0f;
    step.y = 0.0f;
    step.z = (400.0f * kuri->speed) / lbl_1_bss_50;
    PSMTXRotRad(rot, 'y', 0.017453292f * kuri->rotY);
    PSMTXMultVec(rot, &step, &move);
    kuri->pos.x += move.x;
    kuri->pos.z += move.z;
}

void *fn_1_1624(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_10 = NULL;
        if (del > 0) {
            fn_1_12308(obj);
        }
    }
    return obj;
}

M756_LISTENER *fn_1_1680(M756_LISTENER *listener, s16 del)
{
    if (listener) {
        listener->vtbl = lbl_1_data_50;
        if (listener) {
            fn_1_1D554(&listener->node, 0);
        }
        if (del > 0) {
            fn_1_12308(listener);
        }
    }
    return listener;
}

M756_LINKNODE *fn_1_16EC(M756_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1D554(node, 0);
        if (del > 0) {
            fn_1_12308(node);
        }
    }
    return node;
}

void fn_1_1744(M756_LISTENER *listener) { }

float fn_1_1748(float sec)
{
    return 60.0f * sec;
}

void fn_1_17BC(M756_LINKNODE *it, M756_LINKNODE *end, void (*func)(void *));

void fn_1_175C(M756_LINKNODE *head, void (*func)(void *))
{
    M756_LINKNODE *end = head;
    M756_LINKNODE *first = head->prev;
    M756_LINKNODE *f = first;
    fn_1_17BC(f, end, func);
}

void fn_1_17BC(M756_LINKNODE *it, M756_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M756_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

M756_LINKNODE *fn_1_1874(M756_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1D554(node, 0);
        if (del > 0) {
            fn_1_12308(node);
        }
    }
    return node;
}

void fn_1_181C(void)
{
    M756_LINKNODE *head = &lbl_1_bss_44;
    fn_1_1D548(head);
    fn_1_12038(head, (void (*)(void *, s32))fn_1_1874, &lbl_1_bss_38);
}

M756_PTMF lbl_1_data_30 = { 0, -1, fn_1_1288 };
void *lbl_1_data_3C[5] = { NULL, NULL, fn_1_BE4, fn_1_CC8, fn_1_CA8 };
void *lbl_1_data_50[6] = { NULL, NULL, fn_1_1680, NULL, fn_1_1744, NULL };

/* ---- third file (1874-3F9C): the goombas on the stage spots and their shadows ---- */

M756_RING *lbl_1_bss_C;
HuVecF lbl_1_bss_60[33];
M756_DTORLINK lbl_1_bss_1EC;
M756_LINKNODE lbl_1_bss_1F8;

void *lbl_1_data_18C[5];
M756_PTMF lbl_1_data_150;
M756_PTMF lbl_1_data_15C;
M756_PTMF lbl_1_data_168;
M756_PTMF lbl_1_data_174;
M756_PTMF lbl_1_data_180;

char *lbl_1_data_E0[14] = { "kuribo1", "kuribo2", "kuribo3", "kuribo4", "kuribo5", "kuribo6", "kuribo7", "kuribo8",
    "kuribo9", "kuribo10", "kuribo11", "kuribo12", "kuribo13", "kuribo14" };
char *lbl_1_data_118[14] = { "kuribo1", "kuribo2", "kuribo3", "kuribo4", "kuribo5", "kuribo6", "kuribo7",
    "kuribo8", "kuribo9", "kuribo10", "kuribo11", "kuribo12", "kuribo13", "kuribo14" };

s16 fn_1_1CE0(M756_RING *ring, u32 dataNum);
M756_GOOMBA *fn_1_1F64(M756_GOOMBA *goomba, M756_MODEL *src, s32 spot);
void fn_1_3D00(M756_VECTOR *vec, u32 num);
void fn_1_3950(M756_VECTOR *vec, s16 *pos, u32 num, s16 *value);
s16 *fn_1_38D8(M756_VECTOR *vec, u32 i);

M756_RING *fn_1_18CC(M756_RING *ring)
{
    s32 i;
    float angle;
    float rad;
    s16 id;

    fn_1_1D548(&ring->listener.node);
    ring->listener.vtbl = lbl_1_data_50;
    ring->listener.eventId = 0;
    fn_1_1D60C(&ring->listener.node, &lbl_1_bss_3B4);
    lbl_1_bss_C = ring;
    ring->listener.vtbl = lbl_1_data_18C;
    ring->motions.cap = 0;
    ring->motions.size = 0;
    ring->motions.data = NULL;
    fn_1_1EE94(&ring->model, 0x86000C);
    fn_1_1EE94(&ring->stage, 0x860010);
    Hu3DModelAttrSet(ring->model.id, HU3D_ATTR_DISPOFF);
    ring->motions.size = 0;
    fn_1_3D00(&ring->motions, 3);
    fn_1_1CE0(ring, 0x86000D);
    fn_1_1CE0(ring, 0x86000E);
    fn_1_1CE0(ring, 0x86000F);
    /* The shadow outline: 33 points on a circle of radius 50, starting at 90 degrees. */
    for (i = 0; i < 33; i++) {
        angle = 360.0f * ((i & 0x1F) * 0.03125f) - 180.0f;
        angle += 90.0f;
        if (angle > 180.0f) {
            angle -= 360.0f;
        }
        rad = (M_PI * angle) / 180.0;
        lbl_1_bss_60[i].x = 50.0 * cos(rad);
        lbl_1_bss_60[i].y = 0.0f;
        lbl_1_bss_60[i].z = 50.0 * sin(rad);
    }
    id = ring->stage.id;
    for (i = 0; i < 14; i++) {
        void *obj;
        fn_1_1FFBC(&ring->stage, lbl_1_data_E0[i]);
        obj = fn_1_12208(0x34);
        if (obj) {
            obj = fn_1_1F64(obj, &ring->model, i);
        }
    }
    return ring;
}

M756_VECTOR *fn_1_1BC0(M756_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            if (vec) {
                if (M756_VecData(vec)) {
                    M756_VecFree(vec);
                }
            }
        }
        if (del > 0) {
            fn_1_12308(vec);
        }
    }
    return vec;
}

M756_VECTOR *fn_1_1C54(M756_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            if (M756_VecData(vec)) {
                M756_VecFree(vec);
            }
        }
        if (del > 0) {
            fn_1_12308(vec);
        }
    }
    return vec;
}

/* Loads a joint motion for the goomba model and keeps its id. */
s16 fn_1_1CE0(M756_RING *ring, u32 dataNum)
{
    s16 id = ring->model.id;
    s16 mot = Hu3DJointMotion(id, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    s16 *end = (s16 *)ring->motions.data + ring->motions.size;
    fn_1_3950(&ring->motions, end, 1, &mot);
    return mot;
}

void fn_1_2204(void);

M756_RING *fn_1_1D78(M756_RING *ring, s16 del)
{
    if (ring) {
        ring->listener.vtbl = lbl_1_data_18C;
        fn_1_2204();
        if (&ring->stage) {
            if (&ring->stage) {
                fn_1_1F2F8(&ring->stage, -1);
            }
        }
        if (&ring->model) {
            if (&ring->model) {
                fn_1_1F2F8(&ring->model, -1);
            }
        }
        if (&ring->motions) {
            if (&ring->motions && &ring->motions && M756_VecData(&ring->motions)) {
                M756_VecFree(&ring->motions);
            }
        }
        if (&ring->motions) {
            lbl_1_bss_C = NULL;
        }
        if (ring) {
            ring->listener.vtbl = lbl_1_data_50;
            if (ring) {
                fn_1_1D554(&ring->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_12308(ring);
        }
    }
    return ring;
}

void fn_1_22F8(void);

void fn_1_1EBC(M756_RING *ring)
{
    fn_1_22F8();
}

/* The position of spot i on the stage. */
void fn_1_1EDC(M756_RING *ring, s32 spot, HuVecF *pos)
{
    Hu3DModelObjPosGet(ring->stage.id, lbl_1_data_118[spot], pos);
}

void fn_1_1F3C(M756_RING *ring, s32 ch)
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

void fn_1_246C(M756_GOOMBA *goomba, s32 motion, u8 once);
void fn_1_3550(HU3D_MODEL *model, Mtx *mtx);

M756_GOOMBA *fn_1_1F64(M756_GOOMBA *goomba, M756_MODEL *src, s32 spot)
{
    s16 id;
    float time;

    fn_1_1D548(&goomba->node);
    fn_1_1F194(&goomba->model, src);
    goomba->spot = spot;
    goomba->frame = 0;
    fn_1_1D60C(&goomba->node, &lbl_1_bss_1F8);
    goomba->motion = -1;
    id = goomba->model.id;
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(id, HU3D_ATTR_NOCULL);
    Hu3DModelLayerSet(id, 6);
    Hu3DModelCameraSet(id, 1);
    Hu3DModelScaleSet(id, 1.0f, 1.0f, 1.0f);
    goomba->shadow = Hu3DHookFuncCreate((HU3D_MODEL_HOOK)fn_1_3550);
    Hu3DModelLayerSet(goomba->shadow, 5);
    Hu3DData[goomba->shadow].hookData = goomba;
    time = fn_1_920(1);
    goomba->timer = time + fn_1_1748(fn_1_21AE8());
    fn_1_246C(goomba, 0, 0);
    M756_SETSTATE(goomba, lbl_1_data_150);
    return goomba;
}

static inline void M756_GoombaDelete(M756_GOOMBA *goomba)
{
    Hu3DModelKill(goomba->shadow);
    if (&goomba->model && &goomba->model) {
        fn_1_1F2F8(&goomba->model, -1);
    }
    if (goomba) {
        fn_1_1D554(&goomba->node, 0);
    }
}

M756_LINKNODE *fn_1_2120(M756_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1D554(node, 0);
        if (del > 0) {
            fn_1_12308(node);
        }
    }
    return node;
}

M756_GOOMBA *fn_1_2178(M756_GOOMBA *goomba, s16 del)
{
    if (goomba) {
        M756_GoombaDelete(goomba);
        if (del > 0) {
            fn_1_12308(goomba);
        }
    }
    return goomba;
}

/* Deletes every goomba on the stage. */
void fn_1_2204(void)
{
    u8 empty;

    do {
        M756_LINKNODE *node = lbl_1_bss_1F8.next;
        M756_GOOMBA *goomba = (M756_GOOMBA *)node;
        if (goomba) {
            M756_GoombaDelete(goomba);
            fn_1_12308(goomba);
        }
        empty = 0;
        if (lbl_1_bss_1F8.prev == &lbl_1_bss_1F8 && lbl_1_bss_1F8.prev == lbl_1_bss_1F8.next) {
            empty = 1;
        }
    } while (!empty);
}

void fn_1_3E84(M756_LINKNODE *head, void (*func)(void *));
void fn_1_2328(M756_GOOMBA *goomba);
void fn_1_2374(M756_GOOMBA *goomba);

void fn_1_22F8(void)
{
    fn_1_3E84(&lbl_1_bss_1F8, (void (*)(void *))fn_1_2328);
}

void fn_1_2328(M756_GOOMBA *goomba)
{
    M756_CALLPTMF1(goomba->state, goomba);
    fn_1_2374(goomba);
    goomba->frame++;
}

/* Stands the goomba on its spot, facing the middle of the stage. */
void fn_1_2374(M756_GOOMBA *goomba)
{
    s32 spot = goomba->spot;
    M756_RING *ring = lbl_1_bss_C;
    float angle;
    HuVecF rot;

    Hu3DModelObjPosGet(ring->stage.id, lbl_1_data_118[spot], &goomba->pos);
    angle = 180.0 * (atan2(goomba->pos.x, -goomba->pos.z) / M_PI);
    rot.x = 0.0f;
    rot.y = -angle;
    rot.z = 0.0f;
    fn_1_1F4F0(&goomba->model, &rot);
    fn_1_1F460(&goomba->model, &goomba->pos);
}

/* Plays motion i of the ring (once, or looped), shifting over 8 frames, unless it plays. */
static inline void M756_GoombaMotion(M756_GOOMBA *goomba, s32 motion, u8 once)
{
    M756_RING *ring = lbl_1_bss_C;
    s16 id = goomba->model.id;
    s16 *mot = fn_1_38D8(&ring->motions, motion);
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

void fn_1_246C(M756_GOOMBA *goomba, s32 motion, u8 once)
{
    M756_GoombaMotion(goomba, motion, once);
}

/* What a goomba does next: on channel 3 it cheers; otherwise a random pick of a hop (once),
 * a looped dance for one to two seconds, or standing idle for one to two seconds. */
static inline void M756_GoombaNext(M756_GOOMBA *goomba)
{
    if (fn_1_1E180() == 3) {
        M756_SETSTATE(goomba, lbl_1_data_15C);
        return;
    }
    switch (fn_1_21A64() & 3) {
        case 0:
            goomba->timer = 10;
            M756_GoombaMotion(goomba, 1, 1);
            M756_SETSTATE(goomba, lbl_1_data_168);
            break;
        case 1:
        case 2: {
            float time = fn_1_920(1);
            goomba->timer = time + fn_1_1748(fn_1_21AE8());
            M756_GoombaMotion(goomba, 2, 0);
            M756_SETSTATE(goomba, lbl_1_data_174);
            break;
        }
        default: {
            float time = fn_1_920(1);
            goomba->timer = time + fn_1_1748(fn_1_21AE8());
            M756_GoombaMotion(goomba, 0, 0);
            M756_SETSTATE(goomba, lbl_1_data_180);
            break;
        }
    }
}

void fn_1_253C(M756_GOOMBA *goomba)
{
    M756_GoombaNext(goomba);
}

/* Idle: pick the next thing when the timer runs out. */
void fn_1_28FC(M756_GOOMBA *goomba)
{
    if (--goomba->timer < 0) {
        M756_GoombaNext(goomba);
    }
}

/* The hop: wait for the timer and the end of the motion. */
void fn_1_2CD0(M756_GOOMBA *goomba)
{
    if (--goomba->timer < 0 && Hu3DMotionEndCheck(goomba->model.id)) {
        M756_GoombaNext(goomba);
    }
}

/* The dance: as idle. */
void fn_1_30C0(M756_GOOMBA *goomba)
{
    if (--goomba->timer < 0) {
        M756_GoombaNext(goomba);
    }
}

/* Cheering (channel 3): the looped dance. */
void fn_1_3494(M756_GOOMBA *goomba)
{
    M756_GoombaMotion(goomba, 2, 0);
}

void fn_1_3598(M756_GOOMBA *goomba, Mtx *mtx);

void fn_1_3550(HU3D_MODEL *model, Mtx *mtx)
{
    M756_GOOMBA *goomba;
    Hu3DModelObjDrawInit();
    goomba = model->hookData;
    fn_1_3598(goomba, mtx);
}

void fn_1_35C8(M756_GOOMBA *goomba, Mtx *mtx);

void fn_1_3598(M756_GOOMBA *goomba, Mtx *mtx)
{
    fn_1_35C8(goomba, mtx);
}

/* Draws the round shadow under the goomba: a fan of 34 vertices, dark in the middle and
 * clear at the edge, 1 to 2 units above the ground. */
void fn_1_35C8(M756_GOOMBA *goomba, Mtx *mtx)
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
        GXPosition3f32(goomba->pos.x + lbl_1_bss_60[i].x, 2.0f + goomba->pos.y, goomba->pos.z + lbl_1_bss_60[i].z);
        GXColor4u8(0, 0, 0, 0);
    }
}

M756_VECTOR *fn_1_3854(M756_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M756_VecData(vec)) {
            M756_VecFree(vec);
        }
        if (del > 0) {
            fn_1_12308(vec);
        }
    }
    return vec;
}

/* vector<s16>::at */
s16 *fn_1_38D8(M756_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M756_STDERR, "vector::at index out of range");
        fn_800F6464();
    }
    return (s16 *)vec->data + i;
}

/* vector<s16>::insert(pos, num, value) */
void fn_1_3950(M756_VECTOR *vec, s16 *pos, u32 num, s16 *value)
{
    M756_VectorInsert(vec, pos, num, value, sizeof(s16), 0x7FFFFFFF);
}

/* vector<s16>::reserve(num) */
void fn_1_3D00(M756_VECTOR *vec, u32 num)
{
    if (num > vec->cap) {
        void *old;
        s16 *data;
        if (num > 0x7FFFFFFF) {
            fprintf(M756_STDERR, "vector::reserve length error\n");
            fn_800F6464();
        }
        old = vec->data;
        data = fn_1_12208(num * sizeof(s16));
        if (data == NULL) {
            fprintf(M756_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        vec->data = data;
        if (old) {
            memcpy(vec->data, old, ((s16 *)old + vec->size - (s16 *)old) * sizeof(s16));
            fn_1_12308(old);
        }
        vec->cap = num;
    }
}

void *fn_1_3E28(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_C = NULL;
        if (del > 0) {
            fn_1_12308(obj);
        }
    }
    return obj;
}

void fn_1_3EE4(M756_LINKNODE *it, M756_LINKNODE *end, void (*func)(void *));

void fn_1_3E84(M756_LINKNODE *head, void (*func)(void *))
{
    M756_LINKNODE *end = head;
    M756_LINKNODE *first = head->prev;
    M756_LINKNODE *f = first;
    fn_1_3EE4(f, end, func);
}

void fn_1_3EE4(M756_LINKNODE *it, M756_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M756_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

M756_LINKNODE *fn_1_3F9C(M756_LINKNODE *node, s16 del);

void fn_1_3F44(void)
{
    M756_LINKNODE *head = &lbl_1_bss_1F8;
    fn_1_1D548(head);
    fn_1_12038(head, (void (*)(void *, s32))fn_1_3F9C, &lbl_1_bss_1EC);
}

M756_PTMF lbl_1_data_150 = { 0, -1, fn_1_28FC };
M756_PTMF lbl_1_data_15C = { 0, -1, fn_1_3494 };
M756_PTMF lbl_1_data_168 = { 0, -1, fn_1_2CD0 };
M756_PTMF lbl_1_data_174 = { 0, -1, fn_1_30C0 };
M756_PTMF lbl_1_data_180 = { 0, -1, fn_1_28FC };
void *lbl_1_data_18C[5] = { NULL, NULL, fn_1_1D78, fn_1_1F3C, fn_1_1EBC };

/* ---- fourth file (3F9C-40D4): ObjectSetup ---- */

s32 lbl_1_bss_200;
s32 lbl_1_bss_204;
s32 lbl_1_bss_208;

M756_LINKNODE *fn_1_3F9C(M756_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1D554(node, 0);
        if (del > 0) {
            fn_1_12308(node);
        }
    }
    return node;
}

void ObjectSetup(void)
{
    M756_GAME *game = fn_1_12208(0x3A0);
    M756_GAME *made;
    if (game) {
        game = fn_1_21C(game);
    }
    made = game;
    fn_1_1E3CC(&made->core, 1, 0x2000);
}

void fn_1_4054(void)
{
    lbl_1_bss_200 = fn_1_920(2);
    lbl_1_bss_204 = fn_1_90C(3.5);
    lbl_1_bss_208 = fn_1_90C(3.5);
}

/* ---- fifth file (40D4-5C6C): the camera ---- */

M756_CAMOBJ *lbl_1_bss_20;
float lbl_1_bss_2A8;
s8 lbl_1_bss_2AC;
float lbl_1_bss_2B0;
s8 lbl_1_bss_2B4;
s8 lbl_1_bss_2B5;
s8 lbl_1_bss_2B6;
s32 lbl_1_bss_2B8;
s8 lbl_1_bss_2BC;
M756_FITTARGET lbl_1_bss_2C0[4];

M756_PTMF lbl_1_data_218;
M756_PTMF lbl_1_data_224;
M756_PTMF lbl_1_data_230;
M756_PTMF lbl_1_data_23C;
M756_PTMF lbl_1_data_248;
void *lbl_1_data_254[5];

/* The camera at the start: position and orientation. */
const M756_CAMQUAT lbl_1_rodata_F8 = { { 0.0f, 2998.0291f, 2868.291f }, { -0.4094f, 0.0f, -0.0f, 0.9124f } };
/* The light direction of the shadow scene. */
const HuVecF lbl_1_rodata_114 = { 0.0f, -1.0f, 0.01f };

void fn_1_5858(M756_VECTOR *vec, u32 *pos, s32 num, u32 *value);
void fn_1_4B40(M756_CAMOBJ *cam);

M756_CAMOBJ *fn_1_40D4(M756_CAMOBJ *cam)
{
    M756_CAMOBJ *self = cam;
    void *obj;

    fn_1_1D548(&self->listener.node);
    self->listener.vtbl = lbl_1_data_50;
    self->listener.eventId = 0;
    fn_1_1D60C(&self->listener.node, &lbl_1_bss_3B4);
    lbl_1_bss_20 = cam;
    cam->listener.vtbl = lbl_1_data_254;
    cam->unk34 = 0;
    cam->state = lbl_1_data_218;
    cam->focusObj = NULL;
    cam->motion = -1;
    cam->xHi = 1200.0f;
    cam->xLo = -1200.0f;
    cam->xHiTarget = 1200.0f;
    cam->xLoTarget = -1200.0f;
    cam->yHi = 700.0f;
    cam->yLo = 700.0f;
    cam->yHiTarget = 700.0f;
    cam->yLoTarget = 700.0f;
    fn_1_15878(&cam->debug);
    Hu3DCameraCreate(1);
    Hu3DBGColorSet(0, 0, 0);
    fn_1_14BF0(&cam->debug.cam, (M756_CAMQUAT *)&lbl_1_rodata_F8);
    obj = fn_1_12208(0x1C4);
    if (obj) {
        obj = fn_1_229B4(obj, 1, (HuVecF *)&lbl_1_rodata_114, 5.0f);
    }
    cam->shadow = obj;
    Hu3DShadowTPLvlSet(0.2f);
    return cam;
}

M756_CAMOBJ *fn_1_4298(M756_CAMOBJ *cam, s16 del)
{
    if (cam) {
        cam->listener.vtbl = lbl_1_data_254;
        if (cam->shadow) {
            ((M756_SHADOW * (*)(M756_SHADOW *, s16)) cam->shadow->listener.vtbl[2])(cam->shadow, 1);
        }
        if (&cam->cam) {
            lbl_1_bss_20 = NULL;
        }
        if (cam) {
            cam->listener.vtbl = lbl_1_data_50;
            if (cam) {
                fn_1_1D554(&cam->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_12308(cam);
        }
    }
    return cam;
}

void fn_1_5740(M756_CAMOBJ *cam);

/* Waits for the opening camera motion to end, then follows the players. */
void fn_1_4364(M756_CAMOBJ *cam)
{
    if (cam->motion != -1 && Hu3DMotionEndCheck(cam->motion)) {
        fn_1_5740(cam);
        fn_1_12EA8(&cam->cam, 1);
        cam->cam.up.x = 0.0f;
        cam->cam.up.y = 1.0f;
        cam->cam.up.z = 0.0f;
        cam->state = lbl_1_data_224;
        cam->listener.eventId &= ~1;
    }
}

/* Narrows the x range to the players still running and moves it there at 800 per second. */
static inline void M756_CamRangeX(M756_CAMOBJ *cam, HuVecF *pos, u8 *done)
{
    float hi = -1200.0f;
    float lo = 1200.0f;
    u8 any = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (!done[i]) {
            float x = pos[i].x;
            if (x > hi) {
                hi = x;
            }
            if (x < lo) {
                lo = x;
            }
            any = 1;
        }
    }
    if (any) {
        if (hi < cam->xHiTarget) {
            cam->xHiTarget = hi;
        }
        if (lo > cam->xLoTarget) {
            cam->xLoTarget = lo;
        }
    }
    if (!lbl_1_bss_2AC) {
        lbl_1_bss_2A8 = 800.0 / fn_1_1748(1.0f);
        lbl_1_bss_2AC = 1;
    }
    if (cam->xHi > cam->xHiTarget) {
        cam->xHi -= lbl_1_bss_2A8;
        if (cam->xHi < cam->xHiTarget) {
            cam->xHi = cam->xHiTarget;
        }
    }
    if (cam->xLo < cam->xLoTarget) {
        cam->xLo += lbl_1_bss_2A8;
        if (cam->xLo > cam->xLoTarget) {
            cam->xLo = cam->xLoTarget;
        }
    }
}

void fn_1_4430(M756_CAMOBJ *cam, HuVecF *pos, u8 *done)
{
    M756_CamRangeX(cam, pos, done);
}

/* The same for the height, at 100 per second, both ways. */
void fn_1_45F4(M756_CAMOBJ *cam, HuVecF *pos, u8 *done)
{
    float hi = -700.0f;
    float lo = 700.0f;
    u8 any = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (!done[i]) {
            float y = pos[i].y;
            if (y > hi) {
                hi = y;
            }
            if (y < lo) {
                lo = y;
            }
            any = 1;
        }
    }
    if (any) {
        if (hi != cam->yHiTarget) {
            cam->yHiTarget = hi;
        }
        if (lo != cam->yLoTarget) {
            cam->yLoTarget = lo;
        }
    }
    if (!lbl_1_bss_2B4) {
        lbl_1_bss_2B0 = 100.0 / fn_1_1748(1.0f);
        lbl_1_bss_2B4 = 1;
    }
    if (cam->yHi > cam->yHiTarget) {
        cam->yHi -= lbl_1_bss_2B0;
        if (cam->yHi < cam->yHiTarget) {
            cam->yHi = cam->yHiTarget;
        }
    }
    if (cam->yHi < cam->yHiTarget) {
        cam->yHi += lbl_1_bss_2B0;
        if (cam->yHi > cam->yHiTarget) {
            cam->yHi = cam->yHiTarget;
        }
    }
    if (cam->yLo > cam->yLoTarget) {
        cam->yLo -= lbl_1_bss_2B0;
        if (cam->yLo < cam->yLoTarget) {
            cam->yLo = cam->yLoTarget;
        }
    }
    if (cam->yLo < cam->yLoTarget) {
        cam->yLo += lbl_1_bss_2B0;
        if (cam->yLo > cam->yLoTarget) {
            cam->yLo = cam->yLoTarget;
        }
    }
}

/* Frames the box between the x and height ranges and the depths zFar..zNear. */
void fn_1_4834(M756_CAMOBJ *cam, float zFar, float zNear)
{
    M756_FITVIEW view;
    M756_VECTOR targets;
    M756_FITTARGET box[8];
    float depth;
    s32 i;

    fn_1_13E90(&view);
    fn_1_13F9C(&view, 1);
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    box[0].pos.z = box[1].pos.z = box[2].pos.z = box[3].pos.z = zFar;
    box[4].pos.z = box[5].pos.z = box[6].pos.z = box[7].pos.z = zNear;
    box[0].pos.x = box[1].pos.x = box[4].pos.x = box[5].pos.x = cam->xHi;
    box[2].pos.x = box[3].pos.x = box[6].pos.x = box[7].pos.x = cam->xLo;
    box[0].pos.y = box[2].pos.y = box[4].pos.y = box[6].pos.y = cam->yHi;
    box[1].pos.y = box[3].pos.y = box[5].pos.y = box[7].pos.y = cam->yLo;
    for (i = 0; i < 8; i++) {
        M756_FITTARGET *t = &box[i];
        t->radius = 500.0f;
        fn_1_5858(&targets, (u32 *)targets.data + targets.size, 1, (u32 *)&t);
    }
    depth = (zFar - zNear) / 10.0;
    if (depth > 100.0) {
        depth = 100.0f;
    }
    view.top = 40.0f + (50.0f + depth);
    fn_1_12F20(&cam->cam, &view, &targets);
    if (&targets && M756_VecData(&targets)) {
        M756_VecFree(&targets);
    }
}

M756_VECTOR *fn_1_4A20(M756_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M756_VecData(vec)) {
            M756_VecFree(vec);
        }
        if (del > 0) {
            fn_1_12308(vec);
        }
    }
    return vec;
}

M756_VECTOR *fn_1_4AB4(M756_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M756_VecData(vec)) {
            M756_VecFree(vec);
        }
        if (del > 0) {
            fn_1_12308(vec);
        }
    }
    return vec;
}

void fn_1_900C(HuVecF *pos, u8 *done);

/* Follows the players: the far end of the box is the player furthest ahead, the near end
 * eases over one second to the hindmost player still running. */
void fn_1_4B40(M756_CAMOBJ *cam)
{
    HuVecF pos[4];
    u8 done[4];
    float zFar;
    float zNear;
    s32 farIdx;
    s32 nearIdx;
    s32 running;
    s32 i;

    if (!lbl_1_bss_2B6) {
        lbl_1_bss_2B5 = 0;
        lbl_1_bss_2B6 = 1;
    }
    fn_1_900C(pos, done);
    zFar = -10000.0f;
    farIdx = 0;
    for (i = 0; i < 4; i++) {
        if (pos[i].z > zFar) {
            zFar = pos[i].z;
            farIdx = i;
        }
    }
    zNear = zFar;
    nearIdx = farIdx;
    running = 0;
    for (i = 0; i < 4; i++) {
        if (!done[i]) {
            if (pos[i].z < zNear) {
                zNear = pos[i].z;
                nearIdx = i;
            }
            running++;
        }
    }
    M756_CamRangeX(cam, pos, done);
    fn_1_45F4(cam, pos, done);
    if (!lbl_1_bss_2BC) {
        lbl_1_bss_2B8 = fn_1_1748(1.0f);
        lbl_1_bss_2BC = 1;
    }
    if (running == 4) {
        cam->focusFrom.x = pos[nearIdx].x;
        cam->focusFrom.y = pos[nearIdx].y;
        cam->focusFrom.z = pos[nearIdx].z;
        cam->focus = cam->focusFrom;
        cam->focusTimer = lbl_1_bss_2B8;
        cam->focusIdx = nearIdx;
    }
    else {
        double t;
        double s;
        double n;
        if (nearIdx != cam->focusIdx) {
            cam->focusFrom.x = cam->focus.x;
            cam->focusFrom.y = cam->focus.y;
            cam->focusFrom.z = cam->focus.z;
            cam->focusIdx = nearIdx;
            cam->focusTimer = lbl_1_bss_2B8;
        }
        if (--cam->focusTimer < 0) {
            cam->focusTimer = 0;
        }
        t = cam->focusTimer;
        s = lbl_1_bss_2B8 - cam->focusTimer;
        n = lbl_1_bss_2B8;
        cam->focus.x = (s * pos[nearIdx].x + cam->focusFrom.x * t) / n;
        cam->focus.y = (s * pos[nearIdx].y + cam->focusFrom.y * t) / n;
        cam->focus.z = (s * pos[nearIdx].z + cam->focusFrom.z * t) / n;
    }
    fn_1_4834(cam, zFar, cam->focus.z);
}

/* Gives the shadow scene the four players to frame. */
void fn_1_50A0(M756_CAMOBJ *cam)
{
    M756_FITVIEW view;
    M756_VECTOR targets;
    HuVecF pos[4];
    u8 done[4];
    s32 i;

    fn_1_13E90(&view);
    fn_1_13F9C(&view, 1);
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_900C(pos, done);
    for (i = 0; i < 4; i++) {
        M756_FITTARGET *t = &lbl_1_bss_2C0[i];
        t->pos.x = pos[i].x;
        t->pos.y = pos[i].y;
        t->pos.z = pos[i].z;
        t->radius = 500.0f;
        fn_1_5858(&targets, (u32 *)targets.data + targets.size, 1, (u32 *)&t);
    }
    fn_1_22E78(cam->shadow, &targets, 1);
    if (&targets && M756_VecData(&targets)) {
        M756_VecFree(&targets);
    }
}

/* Following, eased: 5% of the way to the framed position each frame. */
void fn_1_51DC(M756_CAMOBJ *cam)
{
    M756_CAMQUAT from;
    M756_CAMQUAT to;
    fn_1_14C90(&cam->cam, &from);
    fn_1_4B40(cam);
    fn_1_14C90(&cam->cam, &to);
    fn_1_14CF4(&cam->cam, &from, &to, 0.05f);
    fn_1_12E68(&cam->cam, 1);
}

/* Following, directly. */
void fn_1_524C(M756_CAMOBJ *cam)
{
    fn_1_4B40(cam);
    fn_1_12E68(&cam->cam, 1);
}

const HuVecF lbl_1_rodata_184 = { 0.0f, 700.0f, 3000.0f };
const HuVecF lbl_1_rodata_190 = { 0.0f, 200.0f, 0.0f };
const HuVecF lbl_1_rodata_19C = { 0.0f, 770.0f, 3300.0f };
const HuVecF lbl_1_rodata_1A8 = { 0.0f, 200.0f, 0.0f };
const HuVecF lbl_1_rodata_1B4 = { 0.0f, 700.0f, -1000.0f };

/* Looks at the goomba in focusObj from behind and above, eased. */
void fn_1_5288(M756_CAMOBJ *cam)
{
    HuVecF *at = &cam->focusObj->pos;
    M756_CAMERA look;
    M756_CAMQUAT from;
    M756_CAMQUAT to;

    PSVECAdd(at, &lbl_1_rodata_184, &look.pos);
    PSVECAdd(at, &lbl_1_rodata_190, &look.target);
    look.up.x = 0.0f;
    look.up.y = 1.0f;
    look.up.z = 0.0f;
    fn_1_14C90(&cam->cam, &from);
    fn_1_14C90(&look, &to);
    fn_1_14CF4(&cam->cam, &from, &to, 0.05f);
    fn_1_12E68(&cam->cam, 1);
}

/* Puts the camera behind the stage looking at it, and holds it there. */
void fn_1_5358(M756_CAMOBJ *cam, s32 arg)
{
    PSVECAdd(&lbl_1_rodata_1B4, &lbl_1_rodata_19C, &cam->cam.pos);
    PSVECAdd(&lbl_1_rodata_1B4, &lbl_1_rodata_1A8, &cam->cam.target);
    cam->cam.up.x = 0.0f;
    cam->cam.up.y = 1.0f;
    cam->cam.up.z = 0.0f;
    fn_1_12E68(&cam->cam, 1);
    cam->unk34 = 0;
    cam->focusObj = NULL;
    cam->state = lbl_1_data_230;
}

void fn_1_5438(M756_CAMOBJ *cam) { }

void fn_1_56CC(M756_CAMOBJ *cam);

/* Channel 0 starts the opening camera motion, 2 switches to direct following. */
void fn_1_543C(M756_CAMOBJ *cam, s32 ch)
{
    switch (ch) {
        case 0:
            fn_1_56CC(cam);
            cam->state = lbl_1_data_23C;
            break;
        case 1:
            cam->listener.eventId &= ~(1 << ch);
            break;
        case 2:
            cam->state = lbl_1_data_248;
            cam->listener.eventId &= ~(1 << ch);
            break;
        case 3:
            cam->listener.eventId &= ~(1 << ch);
            break;
        case 4:
            cam->listener.eventId &= ~(1 << ch);
            break;
    }
}

/* Each frame: the shadow scene frames the players, then the state runs. */
void fn_1_5574(M756_CAMOBJ *cam)
{
    M756_FITVIEW view;
    M756_VECTOR targets;
    HuVecF pos[4];
    u8 done[4];
    s32 i;

    fn_1_13E90(&view);
    fn_1_13F9C(&view, 1);
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_900C(pos, done);
    for (i = 0; i < 4; i++) {
        M756_FITTARGET *t = &lbl_1_bss_2C0[i];
        HuVecF *p = &pos[i];
        t->pos.x = p->x;
        t->pos.y = p->y;
        t->pos.z = p->z;
        t->radius = 500.0f;
        fn_1_5858(&targets, (u32 *)targets.data + targets.size, 1, (u32 *)&t);
    }
    fn_1_22E78(cam->shadow, &targets, 1);
    if (&targets && M756_VecData(&targets)) {
        M756_VecFree(&targets);
    }
    if (fn_1_120C0(&cam->state)) {
        M756_CALLPTMF(cam->state, cam);
    }
    fn_1_158DC(&cam->debug, 0, 1);
}

/* The opening: a camera motion played on camera 1. */
void fn_1_56CC(M756_CAMOBJ *cam)
{
    s16 mot = Hu3DMotionCreate(HuDataSelHeapReadNum(0x860006, HU_MEMNUM_OVL, HEAP_MODEL));
    cam->motion = Hu3DModelCameraCreate(mot, 1);
    Hu3DModelLayerSet(cam->motion, 0);
    Hu3DCameraMotionStart(cam->motion, 1);
}

void fn_1_5740(M756_CAMOBJ *cam)
{
    Hu3DModelKill(cam->motion);
    cam->motion = -1;
}

void *fn_1_5778(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_20 = NULL;
        if (del > 0) {
            fn_1_12308(obj);
        }
    }
    return obj;
}

M756_VECTOR *fn_1_57D4(M756_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M756_VecData(vec)) {
            M756_VecFree(vec);
        }
        if (del > 0) {
            fn_1_12308(vec);
        }
    }
    return vec;
}

/* vector<u32>::insert(pos, num, value) */
void fn_1_5858(M756_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M756_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}

M756_FITTARGET lbl_1_bss_228[8];
void __construct_array(void *block, void *ctor, void *dtor, u32 size, u32 num);
M756_FITTARGET *fn_1_5C6C(M756_FITTARGET *t);

void fn_1_5C10(void)
{
    __construct_array(lbl_1_bss_228, fn_1_5C6C, NULL, sizeof(M756_FITTARGET), 4);
    __construct_array(lbl_1_bss_2C0, fn_1_5C6C, NULL, sizeof(M756_FITTARGET), 4);
}

M756_PTMF lbl_1_data_218 = { 0, -1, fn_1_51DC };
M756_PTMF lbl_1_data_224 = { 0, -1, fn_1_51DC };
M756_PTMF lbl_1_data_230 = { 0, -1, fn_1_5438 };
M756_PTMF lbl_1_data_23C = { 0, -1, fn_1_4364 };
M756_PTMF lbl_1_data_248 = { 0, -1, fn_1_524C };
void *lbl_1_data_254[5] = { NULL, NULL, fn_1_4298, fn_1_543C, fn_1_5574 };

/* ---- sixth file (5C6C-70BC): effect sprites, particle sprays and ground ripples ---- */

M756_SPRITES *lbl_1_bss_1C;
M756_DTORLINK lbl_1_bss_300;
M756_LINKNODE lbl_1_bss_30C;
float lbl_1_bss_314;
s8 lbl_1_bss_318;
float lbl_1_bss_31C;
s8 lbl_1_bss_320;
M756_DTORLINK lbl_1_bss_324;
M756_LINKNODE lbl_1_bss_330;

void *lbl_1_data_2A0[6];

const u32 lbl_1_rodata_1C8[3] = { 0x860014, 0x860015, 0x860016 };
const GXColor lbl_1_rodata_1EC = { 0xFF, 0xFF, 0xFF, 0xFF };
const GXColor lbl_1_rodata_228 = { 0, 0, 0, 0 };
const GXVtxDescList lbl_1_rodata_22C[3] = { { GX_VA_POS, GX_DIRECT }, { GX_VA_TEX0, GX_DIRECT }, { GX_VA_NULL, GX_NONE } };
const GXVtxAttrFmtList lbl_1_rodata_244[3] = { { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 }, { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 },
    { GX_VA_NULL, GX_POS_XYZ, GX_F32, 0 } };

M756_FITTARGET *fn_1_5C6C(M756_FITTARGET *t)
{
    return t;
}

M756_SPRITES *fn_1_5C70(M756_SPRITES *spr)
{
    M756_SPRITES *self = spr;
    s32 i;

    fn_1_1D548(&self->listener.node);
    self->listener.vtbl = lbl_1_data_50;
    self->listener.eventId = 0;
    fn_1_1D60C(&self->listener.node, &lbl_1_bss_3B4);
    lbl_1_bss_1C = spr;
    spr->listener.vtbl = lbl_1_data_2A0;
    for (i = 0; i < 3; i++) {
        spr->anims[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_rodata_1C8[i], HU_MEMNUM_OVL, HEAP_MODEL));
        HuSprAnimLock(spr->anims[i]);
    }
    return spr;
}

void fn_1_6084(void);
void fn_1_6748(void);

M756_SPRITES *fn_1_5D54(M756_SPRITES *spr, s16 del)
{
    s32 i;

    if (spr) {
        spr->listener.vtbl = lbl_1_data_2A0;
        fn_1_6084();
        fn_1_6748();
        for (i = 0; i < 3; i++) {
            HuSprAnimKill(spr->anims[i]);
        }
        if (spr->anims) {
            lbl_1_bss_1C = NULL;
        }
        if (spr) {
            spr->listener.vtbl = lbl_1_data_50;
            if (spr) {
                fn_1_1D554(&spr->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_12308(spr);
        }
    }
    return spr;
}

ANIMDATA *fn_1_5E24(s32 no)
{
    M756_SPRITES *spr = lbl_1_bss_1C;
    return spr->anims[no];
}

void fn_1_5E5C(M756_SPRITES *spr, s32 ch)
{
    spr->listener.eventId &= ~(1 << ch);
}

void fn_1_6154(void);
void fn_1_6834(void);

void fn_1_5E74(M756_SPRITES *spr)
{
    fn_1_6154();
    fn_1_6834();
}

void fn_1_6260(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);

/* A spray of ten particles at pos moving with vel. */
M756_SPRAY *fn_1_5E98(M756_SPRAY *spray, HuVecF *pos, HuVecF *vel)
{
    ANIMDATA *anim;

    fn_1_1D548(&spray->node);
    spray->pos = *pos;
    spray->vel = *vel;
    fn_1_1D60C(&spray->node, &lbl_1_bss_30C);
    anim = lbl_1_bss_1C->anims[2];
    spray->model = Hu3DParticleCreate(anim, 10);
    Hu3DModelPosSetV(spray->model, &spray->pos);
    Hu3DModelLayerSet(spray->model, 7);
    Hu3DParticleScaleSet(spray->model, 30.0f + 50.0f * fn_1_21AE8());
    Hu3DParticleHookSet(spray->model, fn_1_6260);
    Hu3DParticleTPLvlSet(spray->model, 0.0f);
    Hu3DParticleBlendModeSet(spray->model, HU3D_PARTICLE_BLEND_NORMAL);
    spray->unk24 = 0;
    return spray;
}

M756_LINKNODE *fn_1_5FC4(M756_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1D554(node, 0);
        if (del > 0) {
            fn_1_12308(node);
        }
    }
    return node;
}

static inline void M756_SprayDelete(M756_SPRAY *spray)
{
    Hu3DModelKill(spray->model);
    if (spray) {
        fn_1_1D554(&spray->node, 0);
    }
}

M756_SPRAY *fn_1_601C(M756_SPRAY *spray, s16 del)
{
    if (spray) {
        M756_SprayDelete(spray);
        if (del > 0) {
            fn_1_12308(spray);
        }
    }
    return spray;
}

/* Deletes every spray. */
void fn_1_6084(void)
{
    u8 empty;

    do {
        M756_LINKNODE *node = lbl_1_bss_30C.next;
        M756_SPRAY *spray = (M756_SPRAY *)node;
        if (spray) {
            M756_SprayDelete(spray);
            fn_1_12308(spray);
        }
        empty = 0;
        if (lbl_1_bss_30C.prev == &lbl_1_bss_30C && lbl_1_bss_30C.prev == lbl_1_bss_30C.next) {
            empty = 1;
        }
    } while (!empty);
}

void fn_1_6E20(M756_LINKNODE *head, void (*func)(void *));
void fn_1_6184(M756_SPRAY *spray);

void fn_1_6154(void)
{
    fn_1_6E20(&lbl_1_bss_30C, (void (*)(void *))fn_1_6184);
}

/* Falls under gravity; deleted once below -100 and falling. */
void fn_1_6184(M756_SPRAY *spray)
{
    HU3D_PARTICLE *particle = Hu3DData[spray->model].hookData;
    (void)particle;
    spray->vel.y -= 0.27240694444444447;
    PSVECAdd(&spray->vel, &spray->pos, &spray->pos);
    Hu3DModelPosSetV(spray->model, &spray->pos);
    if (spray->pos.y < -100.0f && spray->vel.y < 0.0f && spray) {
        M756_SprayDelete(spray);
        fn_1_12308(spray);
    }
}

/* The spray's particles: on the first frame each gets a random speed (up to 50 per second
 * per axis), a random drift and size; then they move and fade by a quarter of their age. */
void fn_1_6260(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];
    HU3D_PARTICLE_DATA *data;

    if (particle->count == 0) {
        for (data = particle->data; data != end; data++) {
            if (!lbl_1_bss_318) {
                lbl_1_bss_314 = 50.0 / fn_1_1748(1.0f);
                lbl_1_bss_318 = 1;
            }
            if (!lbl_1_bss_320) {
                lbl_1_bss_31C = 50.0f;
                lbl_1_bss_320 = 1;
            }
            data->vel.x = lbl_1_bss_314 * fn_1_21B48(-1.0f, 1.0f);
            data->vel.y = lbl_1_bss_314 * fn_1_21B48(-1.0f, 1.0f);
            data->vel.z = lbl_1_bss_314 * fn_1_21B48(-1.0f, 1.0f);
            data->pos.x = fn_1_21B48(-lbl_1_bss_31C, lbl_1_bss_31C);
            data->pos.y = fn_1_21B48(4.0f * -lbl_1_bss_31C, 2.0f * lbl_1_bss_31C);
            data->pos.z = fn_1_21B48(-lbl_1_bss_31C, lbl_1_bss_31C);
            data->color.r = lbl_1_rodata_1EC.r;
            data->color.g = lbl_1_rodata_1EC.g;
            data->color.b = lbl_1_rodata_1EC.b;
            data->color.a = lbl_1_rodata_1EC.a;
            data->scale = 30.0f + 50.0f * fn_1_21AE8();
        }
    }
    for (data = particle->data; data != end; data++) {
        s32 alpha;
        PSVECAdd(&data->vel, &data->pos, &data->pos);
        alpha = data->color.a - particle->emitCnt / 4;
        if (alpha < 0) {
            alpha = 0;
            data->scale = 0.0f;
            particle->dataCnt = -1;
        }
        data->color.a = alpha;
    }
    particle->emitCnt++;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_6704(HU3D_MODEL *model, Mtx *mtx);

/* A ripple at pos, growing to 500 over a second. */
M756_RIPPLE *fn_1_655C(M756_RIPPLE *ripple, HuVecF *pos)
{
    fn_1_1D548(&ripple->node);
    fn_1_1EF78(&ripple->model, (HU3D_MODEL_HOOK)fn_1_6704);
    ripple->pos = *pos;
    fn_1_1D60C(&ripple->node, &lbl_1_bss_330);
    fn_1_1F880(&ripple->model, ripple);
    fn_1_1F6D4(&ripple->model, 3);
    ripple->alpha = 0;
    ripple->frame = 0;
    ripple->scale = 0.0f;
    ripple->maxScale = 500.0f;
    return ripple;
}

M756_LINKNODE *fn_1_6628(M756_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1D554(node, 0);
        if (del > 0) {
            fn_1_12308(node);
        }
    }
    return node;
}

static inline void M756_RippleDelete(M756_RIPPLE *ripple)
{
    if (&ripple->model && &ripple->model) {
        fn_1_1F2F8(&ripple->model, -1);
    }
    if (ripple) {
        fn_1_1D554(&ripple->node, 0);
    }
}

M756_RIPPLE *fn_1_6680(M756_RIPPLE *ripple, s16 del)
{
    if (ripple) {
        M756_RippleDelete(ripple);
        if (del > 0) {
            fn_1_12308(ripple);
        }
    }
    return ripple;
}

void fn_1_6998(M756_RIPPLE *ripple, Mtx *mtx);

void fn_1_6704(HU3D_MODEL *model, Mtx *mtx)
{
    M756_RIPPLE *ripple = model->hookData;
    fn_1_6998(ripple, mtx);
}

/* Deletes every ripple. */
void fn_1_6748(void)
{
    u8 empty;

    do {
        M756_LINKNODE *node = lbl_1_bss_330.next;
        M756_RIPPLE *ripple = (M756_RIPPLE *)node;
        if (ripple) {
            M756_RippleDelete(ripple);
            fn_1_12308(ripple);
        }
        empty = 0;
        if (lbl_1_bss_330.prev == &lbl_1_bss_330 && lbl_1_bss_330.prev == lbl_1_bss_330.next) {
            empty = 1;
        }
    } while (!empty);
}

void fn_1_6E80(M756_LINKNODE *list, void (*func)(M756_LINKNODE *));
void fn_1_6864(M756_RIPPLE *ripple);

void fn_1_6834(void)
{
    fn_1_6E80(&lbl_1_bss_330, (void (*)(M756_LINKNODE *))fn_1_6864);
}

void fn_1_688C(M756_RIPPLE *ripple);

void fn_1_6864(M756_RIPPLE *ripple)
{
    fn_1_688C(ripple);
}

/* Grows over a second and fades as it grows; deleted when gone. */
void fn_1_688C(M756_RIPPLE *ripple)
{
    ripple->scale = ripple->maxScale * (ripple->frame / fn_1_1748(1.0f));
    ripple->alpha = 255.0 * (1.0 - ripple->scale / ripple->maxScale);
    if (ripple->alpha < 0 && ripple) {
        M756_RippleDelete(ripple);
        fn_1_12308(ripple);
    }
    ripple->frame++;
}

/* Draws the ripple: a textured square on the ground, black with the ripple's alpha. */
void fn_1_6998(M756_RIPPLE *ripple, Mtx *mtx)
{
    Mtx m;
    GXColor col;
    GXColor tev;
    ANIMDATA *anim;

    PSMTXScale(m, ripple->scale, 1.0f, ripple->scale);
    mtxTransCat(m, ripple->pos.x, 0.0f, ripple->pos.z);
    PSMTXConcat(*mtx, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    anim = lbl_1_bss_1C->anims[1];
    HuSprTexLoad(anim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    PSMTXIdentity(m);
    GXLoadTexMtxImm(m, GX_TEXMTX0, GX_MTX2x4);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    col = lbl_1_rodata_228;
    col.a = ripple->alpha;
    tev = col;
    GXSetTevColor(GX_TEVREG0, tev);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ONE);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_BACK);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_ALWAYS, 0xFF);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_INV);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)lbl_1_rodata_22C);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)lbl_1_rodata_244);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-0.5f, 1.0f, -0.5f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(0.5f, 1.0f, -0.5f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(0.5f, 1.0f, 0.5f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(-0.5f, 1.0f, 0.5f);
    GXTexCoord2f32(1.0f, 1.0f);
}

void *fn_1_6DC4(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_1C = NULL;
        if (del > 0) {
            fn_1_12308(obj);
        }
    }
    return obj;
}

void fn_1_6FC8(M756_LINKNODE *it, M756_LINKNODE *end, void (*func)(void *));

void fn_1_6E20(M756_LINKNODE *head, void (*func)(void *))
{
    M756_LINKNODE *end = head;
    M756_LINKNODE *first = head->prev;
    M756_LINKNODE *f = first;
    fn_1_6FC8(f, end, func);
}

/* Calls func on every node of list, moving each to the back first, so that func may delete it. */
void fn_1_6E80(M756_LINKNODE *list, void (*func)(M756_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M756_LINKNODE tmp;
        fn_1_1D548(&tmp);
        fn_1_1D63C(list, &tmp);
        while (!(tmp.next == &tmp && tmp.next == tmp.prev)) {
            M756_LINKNODE *node = tmp.next;
            fn_1_1D5B8(node);
            fn_1_1D60C(node, list);
            func(node);
        }
        fn_1_1D554(&tmp, 0);
    }
}

M756_LINKNODE *fn_1_6F70(M756_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1D554(node, 0);
        if (del > 0) {
            fn_1_12308(node);
        }
    }
    return node;
}

void fn_1_6FC8(M756_LINKNODE *it, M756_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M756_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

M756_LINKNODE *fn_1_70BC(M756_LINKNODE *node, s16 del);

void fn_1_7028(void)
{
    M756_LINKNODE *spray = &lbl_1_bss_30C;
    M756_LINKNODE *ripple = &lbl_1_bss_330;
    fn_1_1D548(spray);
    fn_1_12038(spray, (void (*)(void *, s32))fn_1_70BC, &lbl_1_bss_300);
    fn_1_1D548(ripple);
    fn_1_12038(ripple, (void (*)(void *, s32))fn_1_6F70, &lbl_1_bss_324);
}

void *lbl_1_data_2A0[6] = { NULL, NULL, fn_1_5D54, fn_1_5E5C, fn_1_5E74, NULL };

/* ---- seventh file (70BC-7F4C): the stage and the things floating beside the course ---- */

M756_STAGE *lbl_1_bss_18;
M756_DTORLINK lbl_1_bss_338;
M756_LINKNODE lbl_1_bss_344;

void *lbl_1_data_2B8[6];

M756_LINKNODE *fn_1_70BC(M756_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1D554(node, 0);
        if (del > 0) {
            fn_1_12308(node);
        }
    }
    return node;
}

M756_FLOATER *fn_1_76B8(M756_FLOATER *floater, M756_MODEL *src, HuVecF *pos);

M756_STAGE *fn_1_7114(M756_STAGE *stage)
{
    M756_STAGE *self = stage;
    HuVecF pos;
    s32 i;
    void *obj;

    fn_1_1D548(&self->listener.node);
    self->listener.vtbl = lbl_1_data_50;
    self->listener.eventId = 0;
    fn_1_1D60C(&self->listener.node, &lbl_1_bss_3B4);
    lbl_1_bss_18 = stage;
    stage->listener.vtbl = lbl_1_data_2B8;
    fn_1_1EE94(&stage->models[0], 0x860000);
    fn_1_1EE94(&stage->models[1], 0x860001);
    fn_1_1EE94(&stage->models[2], 0x860002);
    fn_1_1EE94(&stage->models[3], 0x860013);
    fn_1_1EE94(&stage->models[4], 0x860003);
    fn_1_1EE94(&stage->models[5], 0x860004);
    fn_1_1EE94(&stage->models[6], 0x860005);
    Hu3DModelLightInfoSet(stage->models[0].id, 1);
    fn_1_1F6D4(&stage->models[0], 5);
    fn_1_1F340(&stage->models[0], HU3D_MOTATTR_LOOP);
    fn_1_1F340(&stage->models[0], HU3D_MOTATTR_SHAPE_LOOP);
    fn_1_1FEC0(&stage->models[0]);
    fn_1_1F340(&stage->models[0], HU3D_ATTR_NOCULL);
    fn_1_1F6D4(&stage->models[1], 0);
    fn_1_1F340(&stage->models[1], HU3D_MOTATTR_LOOP);
    fn_1_1F340(&stage->models[1], HU3D_MOTATTR_SHAPE_LOOP);
    fn_1_1F340(&stage->models[1], HU3D_ATTR_NOCULL);
    fn_1_1F6D4(&stage->models[2], 1);
    fn_1_1F340(&stage->models[2], HU3D_MOTATTR_LOOP);
    fn_1_1F340(&stage->models[2], HU3D_MOTATTR_SHAPE_LOOP);
    fn_1_1F340(&stage->models[2], HU3D_ATTR_NOCULL);
    fn_1_1F340(&stage->models[3], HU3D_MOTATTR_SHAPE_LOOP);
    fn_1_1F340(&stage->models[3], HU3D_ATTR_DISPOFF);
    fn_1_1F6D4(&stage->models[4], 0);
    fn_1_1F340(&stage->models[4], HU3D_MOTATTR_LOOP);
    fn_1_1F340(&stage->models[4], HU3D_MOTATTR_SHAPE_LOOP);
    fn_1_1F340(&stage->models[4], HU3D_ATTR_NOCULL);
    fn_1_1F6D4(&stage->models[5], 0);
    fn_1_1F340(&stage->models[5], HU3D_MOTATTR_LOOP);
    fn_1_1F340(&stage->models[5], HU3D_MOTATTR_SHAPE_LOOP);
    fn_1_1F340(&stage->models[5], HU3D_ATTR_NOCULL);
    fn_1_1F6D4(&stage->models[6], 0);
    fn_1_1F340(&stage->models[6], HU3D_MOTATTR_LOOP);
    fn_1_1F340(&stage->models[6], HU3D_MOTATTR_SHAPE_LOOP);
    fn_1_1F340(&stage->models[6], HU3D_ATTR_NOCULL);
    /* Fifteen pairs of floaters, one on each side every 1000 units. */
    for (i = 0; i < 15; i++) {
        pos.y = 0.0f;
        pos.z = (i + 1) * 10 * 100;
        pos.x = 2000.0f;
        obj = fn_1_12208(0x34);
        if (obj) {
            obj = fn_1_76B8(obj, &stage->models[3], &pos);
        }
        pos.x = -2000.0f;
        obj = fn_1_12208(0x34);
        if (obj) {
            obj = fn_1_76B8(obj, &stage->models[3], &pos);
        }
    }
    return stage;
}

void fn_1_7AD0(void);

M756_STAGE *fn_1_7464(M756_STAGE *stage, s16 del)
{
    s32 i;

    if (stage) {
        stage->listener.vtbl = lbl_1_data_2B8;
        for (i = 6; i >= 0; i--) {
            if (&stage->models[i]) {
                if (&stage->models[i]) {
                    fn_1_1F2F8(&stage->models[i], -1);
                }
            }
        }
        if (stage->models) {
            lbl_1_bss_18 = NULL;
        }
        if (stage) {
            stage->listener.vtbl = lbl_1_data_50;
            if (stage) {
                fn_1_1D554(&stage->listener.node, 0);
            }
        }
        if (del > 0) {
            fn_1_12308(stage);
        }
    }
    return stage;
}

void fn_1_7BBC(void);

void fn_1_75FC(M756_STAGE *stage)
{
    fn_1_7BBC();
}

/* Channel 4 (the results) deletes the floaters and hides the course models. */
void fn_1_761C(M756_STAGE *stage, s32 ch)
{
    stage->listener.eventId &= ~(1 << ch);
    switch (ch) {
        case 0:
            break;
        case 4:
            fn_1_7AD0();
            fn_1_1F340(&stage->models[1], HU3D_ATTR_DISPOFF);
            fn_1_1F340(&stage->models[2], HU3D_ATTR_DISPOFF);
            fn_1_1F340(&stage->models[6], HU3D_ATTR_DISPOFF);
            fn_1_1F340(&stage->models[5], HU3D_ATTR_DISPOFF);
            fn_1_1F340(&stage->models[4], HU3D_ATTR_DISPOFF);
            break;
    }
}

/* A random turn speed of -150..150 degrees per second, at least 50 per second either way. */
static inline float M756_FloaterSpeed(void)
{
    float frames = fn_1_920(1);
    return (fn_1_21B10(300.0f) - 150.0f) / frames;
}

M756_FLOATER *fn_1_76B8(M756_FLOATER *floater, M756_MODEL *src, HuVecF *pos)
{
    s16 id;
    float speedX;
    float speedZ;
    float phaseX;
    float phaseZ;

    fn_1_1D548(&floater->node);
    floater->pos = *pos;
    fn_1_1F194(&floater->model, src);
    fn_1_1D60C(&floater->node, &lbl_1_bss_344);
    id = floater->model.id;
    Hu3DModelScaleSet(id, 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(id, 2);
    Hu3DModelAttrSet(id, HU3D_ATTR_NOCULL);
    speedX = M756_FloaterSpeed();
    speedZ = M756_FloaterSpeed();
    if (speedX < 0.0f) {
        speedX -= 50.0 / fn_1_920(1);
    }
    if (speedX > 0.0f) {
        speedX += 50.0 / fn_1_920(1);
    }
    if (speedZ < 0.0f) {
        speedZ -= 50.0 / fn_1_920(1);
    }
    if (speedZ > 0.0f) {
        speedZ += 50.0 / fn_1_920(1);
    }
    floater->speed.x = speedX;
    floater->speed.y = 0.0f;
    floater->speed.z = speedZ;
    phaseZ = fn_1_21B10(360.0f) - 180.0f;
    phaseX = fn_1_21B10(360.0f) - 180.0f;
    floater->phase.x = phaseX;
    floater->phase.y = 0.0f;
    floater->phase.z = phaseZ;
    fn_1_1F460(&floater->model, &floater->pos);
    fn_1_1F460(&floater->model, &floater->phase);
    return floater;
}

M756_LINKNODE *fn_1_7A78(M756_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1D554(node, 0);
        if (del > 0) {
            fn_1_12308(node);
        }
    }
    return node;
}

static inline void M756_FloaterDelete(M756_FLOATER *floater)
{
    if (&floater->model && &floater->model) {
        fn_1_1F2F8(&floater->model, -1);
    }
    if (floater) {
        fn_1_1D554(&floater->node, 0);
    }
}

/* Deletes every floater. */
void fn_1_7AD0(void)
{
    u8 empty;

    do {
        M756_LINKNODE *node = lbl_1_bss_344.next;
        M756_FLOATER *floater = (M756_FLOATER *)node;
        if (floater) {
            M756_FloaterDelete(floater);
            fn_1_12308(floater);
        }
        empty = 0;
        if (lbl_1_bss_344.prev == &lbl_1_bss_344 && lbl_1_bss_344.prev == lbl_1_bss_344.next) {
            empty = 1;
        }
    } while (!empty);
}

void fn_1_7E34(M756_LINKNODE *head, void (*func)(void *));
void fn_1_7BEC(M756_FLOATER *floater);

void fn_1_7BBC(void)
{
    fn_1_7E34(&lbl_1_bss_344, (void (*)(void *))fn_1_7BEC);
}

void fn_1_7C24(M756_FLOATER *floater);
void fn_1_7D08(M756_FLOATER *floater);

void fn_1_7BEC(M756_FLOATER *floater)
{
    fn_1_7C24(floater);
    fn_1_7D08(floater);
}

/* Advances the two phases, wrapped to -180..180. */
void fn_1_7C24(M756_FLOATER *floater)
{
    floater->phase.x += floater->speed.x;
    floater->phase.z += floater->speed.z;
    if (floater->phase.x < -180.0f) {
        floater->phase.x += 360.0f;
    }
    if (floater->phase.x > 180.0f) {
        floater->phase.x -= 360.0f;
    }
    if (floater->phase.z < -180.0f) {
        floater->phase.z += 360.0f;
    }
    if (floater->phase.z > 180.0f) {
        floater->phase.z -= 360.0f;
    }
}

/* Tilts the model up to 10 degrees about x and z with the phases. */
void fn_1_7D08(M756_FLOATER *floater)
{
    HuVecF rot;
    rot.x = 10.0 * sin((M_PI * floater->phase.x) / 180.0);
    rot.y = 0.0f;
    rot.z = 10.0 * sin((M_PI * floater->phase.z) / 180.0);
    fn_1_1F4F0(&floater->model, &rot);
    fn_1_1F460(&floater->model, &floater->pos);
}

void *fn_1_7DD8(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_18 = NULL;
        if (del > 0) {
            fn_1_12308(obj);
        }
    }
    return obj;
}

void fn_1_7E94(M756_LINKNODE *it, M756_LINKNODE *end, void (*func)(void *));

void fn_1_7E34(M756_LINKNODE *head, void (*func)(void *))
{
    M756_LINKNODE *end = head;
    M756_LINKNODE *first = head->prev;
    M756_LINKNODE *f = first;
    fn_1_7E94(f, end, func);
}

void fn_1_7E94(M756_LINKNODE *it, M756_LINKNODE *end, void (*func)(void *))
{
    while (it != end) {
        func(it);
        {
            M756_LINKNODE *next = it->prev;
            it = next;
        }
    }
}

M756_LINKNODE *fn_1_7F4C(M756_LINKNODE *node, s16 del);

void fn_1_7EF4(void)
{
    M756_LINKNODE *head = &lbl_1_bss_344;
    fn_1_1D548(head);
    fn_1_12038(head, (void (*)(void *, s32))fn_1_7F4C, &lbl_1_bss_338);
}

void *lbl_1_data_2B8[6] = { NULL, NULL, fn_1_7464, fn_1_761C, fn_1_75FC, NULL };

/* ---- eighth file (7F4C-BC5C): the players ---- */

struct M756_SCORE_s;
struct M756_SCORE_s *lbl_1_bss_28;
s32 lbl_1_bss_350;
s32 lbl_1_bss_354;
s32 lbl_1_bss_358;
M756_JUMPER *lbl_1_bss_35C;
M756_DTORLINK lbl_1_bss_360;
M756_LINKNODE lbl_1_bss_36C;
float lbl_1_bss_374;
s8 lbl_1_bss_378;

M756_PTMF lbl_1_data_2D0;
M756_PTMF lbl_1_data_30C;
M756_PTMF lbl_1_data_318;
M756_PTMF lbl_1_data_324;
M756_PTMF lbl_1_data_330;
M756_PTMF lbl_1_data_33C;
M756_PTMF lbl_1_data_348;
HuVecF lbl_1_data_354 = { 1.0f, 0.0f, 0.0f };
/* Where the five splash sprays start, from the landing point. */
HuVecF lbl_1_data_360[5] = { { -318.0f, 0.0f, -60.0f }, { -65.0f, 0.0f, -50.0f }, { 0.0f, 0.0f, 156.0f },
    { -65.0f, 0.0f, -50.0f }, { -318.0f, 0.0f, -60.0f } };

/* The board model of each player and the character face texture of each character. */
const u32 lbl_1_rodata_2F8[4] = { 0x860007, 0x860008, 0x860009, 0x86000A };
const u32 lbl_1_rodata_308[14] = { 0x860019, 0x86001A, 0x86001B, 0x86001C, 0x86001D, 0x86001E, 0x86001F, 0x860020,
    0x860021, 0x860022, 0x860023, 0x860024, 0x860025, 0x860026 };
const s32 lbl_1_rodata_350[4] = { 0, 1, 2, 3 };
/* Computer players by difficulty: jump height (times 100, plus 3.5), pitch to hold, start distance. */
const float lbl_1_rodata_4A0[4] = { 1.5f, 1.5f, 1.2f, 1.0f };
const float lbl_1_rodata_4B0[4] = { 0.5f, 0.5f, 0.3f, 0.5f };
const float lbl_1_rodata_4C0[4] = { 20.0f, 20.0f, 15.0f, 10.0f };
const float lbl_1_rodata_4D0[4] = { 10.0f, 50.0f, 40.0f, 35.0f };
const float lbl_1_rodata_4E0[4] = { 9.0f, 7.0f, 5.0f, 3.0f };

/* The same angle helpers as fn_1_0 and fn_1_B8. */
float fn_1_7FA4(float a, float b)
{
    s32 angA = M756_DegToAng(a);
    s32 angB = M756_DegToAng(b);
    s32 diff = M756_AngWrap(angA - angB);
    return M756_AngToDeg(diff);
}

float fn_1_805C(float a, float b, float max)
{
    s32 angA = M756_DegToAng(a);
    s32 angB = M756_DegToAng(b);
    float diff = M756_AngToDeg(M756_AngWrap(angA - angB));
    float out;
    if (diff < -max) {
        out = -max;
    }
    else if (diff > max) {
        out = max;
    }
    else {
        out = diff;
    }
    return out;
}

/* The start position of player i: x = 800 * i - 1200 at the top of the ramp. */
void fn_1_81C0(HuVecF *out, s32 i)
{
    out->x = i * 800 - 1200;
    out->y = 700.0f;
    out->z = -1000.0f;
}

M756_JUMPER *fn_1_87D0(M756_JUMPER *jumper, s16 del);

/* Deletes every player. */
void fn_1_8220(void)
{
    u8 empty;

    do {
        M756_LINKNODE *node = lbl_1_bss_36C.next;
        fn_1_87D0((M756_JUMPER *)node, 1);
        empty = 0;
        if (lbl_1_bss_36C.prev == &lbl_1_bss_36C && lbl_1_bss_36C.prev == lbl_1_bss_36C.next) {
            empty = 1;
        }
    } while (!empty);
}

s16 fn_1_891C(M756_JUMPER *jumper, u32 dataNum);
void fn_1_C04C(struct M756_SCORE_s *score, s32 player, s32 charNo);
void fn_1_C390(struct M756_SCORE_s *score, s32 player, float dist);
void fn_1_B288(M756_JUMPER *jumper);
void fn_1_9714(M756_JUMPER *jumper, s32 motion, s32 unused);

M756_JUMPER *fn_1_82C4(M756_JUMPER *jumper, s32 no)
{
    s16 anim;
    void *data;
    s32 pad;

    fn_1_1D548(&jumper->node);
    jumper->done = 0;
    jumper->winner = 0;
    fn_1_1F080(&jumper->chr, GwPlayerConf[no].charNo, 2);
    fn_1_1EE94(&jumper->board, lbl_1_rodata_2F8[no]);
    fn_1_1EE94(&jumper->shadow, 0x86000B);
    fn_1_1EE94(&jumper->splash, 0x860012);
    jumper->unk74 = 0;
    jumper->frame = 0;
    jumper->vibTimer = 0;
    jumper->splashed = 0;
    jumper->maxZ = 0.0f;
    jumper->comJumped = 0;
    jumper->attack = 0.0f;
    jumper->motions.cap = 0;
    jumper->motions.size = 0;
    jumper->motions.data = NULL;
    fn_1_1D60C(&jumper->node, &lbl_1_bss_36C);
    jumper->no = no;
    jumper->charNo = GwPlayerConf[no].charNo;
    jumper->comDif = GwPlayerConf[no].comDif;
    if (GwPlayerConf[no].type) {
        pad = -1;
    }
    else {
        pad = GwPlayerConf[no].padNo;
    }
    jumper->padNo = pad;
    jumper->motion = -1;
    jumper->motions.size = 0;
    fn_1_3D00(&jumper->motions, 7);
    fn_1_891C(jumper, 0xAA0074);
    fn_1_891C(jumper, 0xAA0075);
    fn_1_891C(jumper, 0xAA0076);
    fn_1_891C(jumper, 0xAA0020);
    fn_1_891C(jumper, 0xB00000);
    fn_1_891C(jumper, 0xB00006);
    fn_1_891C(jumper, 0xAA0031);
    CharMotionDataClose(jumper->charNo);
    jumper->pos.x = no * 800 - 1200;
    jumper->pos.y = 700.0f;
    jumper->pos.z = -1000.0f;
    fn_1_1F6D4(&jumper->chr, 6);
    fn_1_1F70C(&jumper->chr, 1);
    fn_1_1F460(&jumper->chr, &jumper->pos);
    fn_1_1FD98(&jumper->chr);
    fn_1_1F6D4(&jumper->board, 6);
    fn_1_1F70C(&jumper->board, 1);
    fn_1_1F340(&jumper->board, HU3D_MOTATTR_PAUSE);
    fn_1_1FD98(&jumper->board);
    data = HuDataSelHeapReadNum(lbl_1_rodata_308[jumper->charNo], HU_MEMNUM_OVL, HEAP_MODEL);
    anim = Hu3DAnimCreate(data, jumper->board.id, "kao");
    Hu3DAnimAttrSet(anim, HU3D_ANIM_ATTR_LOOP);
    fn_1_1F6D4(&jumper->shadow, 3);
    fn_1_1F70C(&jumper->shadow, 1);
    fn_1_1F340(&jumper->shadow, HU3D_MOTATTR_PAUSE);
    fn_1_1F6D4(&jumper->splash, 7);
    fn_1_1F70C(&jumper->splash, 1);
    fn_1_1F340(&jumper->splash, HU3D_MOTATTR_PAUSE);
    fn_1_1F340(&jumper->splash, HU3D_ATTR_DISPOFF);
    jumper->yaw = 0.0f;
    jumper->pitch = 0.0f;
    jumper->score = 0.0f;
    jumper->state = lbl_1_data_2D0;
    jumper->speed = jumper->rise = 0.0;
    jumper->vel.x = jumper->vel.y = jumper->vel.z = 0.0f;
    jumper->dispPos = jumper->pos;
    jumper->prevPos = jumper->dispPos;
    Hu3DModelHookSet(jumper->chr.id, CharModelItemHookGet(jumper->charNo, 4, 4), jumper->board.id);
    jumper->onBoard = 1;
    fn_1_C04C(lbl_1_bss_28, jumper->no, jumper->charNo);
    fn_1_C390(lbl_1_bss_28, jumper->no, 0.0f);
    fn_1_B288(jumper);
    fn_1_9714(jumper, 0, 0);
    return jumper;
}

M756_JUMPER *fn_1_87D0(M756_JUMPER *jumper, s16 del)
{
    if (jumper) {
        if (&jumper->motions) {
            if (&jumper->motions && &jumper->motions && M756_VecData(&jumper->motions)) {
                M756_VecFree(&jumper->motions);
            }
        }
        if (&jumper->splash && &jumper->splash) {
            fn_1_1F2F8(&jumper->splash, -1);
        }
        if (&jumper->shadow && &jumper->shadow) {
            fn_1_1F2F8(&jumper->shadow, -1);
        }
        if (&jumper->board && &jumper->board) {
            fn_1_1F2F8(&jumper->board, -1);
        }
        if (&jumper->chr && &jumper->chr) {
            fn_1_1F2F8(&jumper->chr, -1);
        }
        if (jumper) {
            fn_1_1D554(&jumper->node, 0);
        }
        if (del > 0) {
            fn_1_12308(jumper);
        }
    }
    return jumper;
}

/* Loads a character motion and keeps its id. */
s16 fn_1_891C(M756_JUMPER *jumper, u32 dataNum)
{
    s16 mot = CharMotionCreate(jumper->charNo, dataNum);
    s16 *end = (s16 *)jumper->motions.data + jumper->motions.size;
    fn_1_3950(&jumper->motions, end, 1, &mot);
    return mot;
}

void fn_1_BCB4(M756_LINKNODE *head, void (*func)(void *));
void fn_1_92E0(M756_JUMPER *jumper);

void fn_1_8998(void)
{
    fn_1_BCB4(&lbl_1_bss_36C, (void (*)(void *))fn_1_92E0);
}

/* Ranks the players by distance and records the result for the board. */
void fn_1_89C8(void)
{
    M756_JUMPER *jumpers[4];
    s32 scores[4];
    s32 order[4];
    M756_LINKNODE *head = &lbl_1_bss_36C;
    M756_JUMPER *jumper = (M756_JUMPER *)lbl_1_bss_36C.prev;
    s32 tmp;
    s32 no;
    s32 rank;
    s32 ties;
    s32 i;
    s32 j;
    s32 k;

    lbl_1_bss_35C = NULL;
    order[0] = lbl_1_rodata_350[0];
    order[1] = lbl_1_rodata_350[1];
    order[2] = lbl_1_rodata_350[2];
    order[3] = lbl_1_rodata_350[3];
    for (i = 0; (M756_LINKNODE *)jumper != head; i++) {
        jumpers[i] = jumper;
        scores[i] = jumper->score;
        jumper = (M756_JUMPER *)jumper->node.prev;
    }
    for (j = 0; j < 3; j++) {
        for (k = 0; k < 3; k++) {
            if (scores[k] < scores[k + 1]) {
                tmp = scores[k];
                scores[k] = scores[k + 1];
                scores[k + 1] = tmp;
                tmp = order[k];
                order[k] = order[k + 1];
                order[k + 1] = tmp;
            }
        }
    }
    if (!_CheckFlag(0x30002)) {
        ties = 1;
        for (i = 1; i < 4; i++) {
            if (scores[0] == scores[i]) {
                ties++;
            }
        }
        if (ties == 4) {
            for (i = 0; i < 4; i++) {
                no = jumpers[order[i]]->no;
                if (!_CheckFlag(0x10010)) {
                    GwPlayer[no].unk32 = 3;
                }
            }
            return;
        }
        if (ties == 1) {
            lbl_1_bss_35C = jumpers[order[0]];
        }
        for (i = 0; i < ties; i++) {
            jumpers[order[i]]->winner = 1;
            fn_1_1E6D8(jumpers[order[i]]->no);
        }
    }
    else {
        for (i = 0; i < 4; i++) {
            /* Mario Party 7 keeps a 32-bit score at 0x34 of the player record. */
            *(s32 *)&GwPlayer[jumpers[order[i]]->no].capsuleUseNum = scores[i];
            printf("player %d=%d\n", jumpers[order[i]]->no, scores[i]);
        }
    }
    rank = 0;
    for (i = 0; i < 4; i++) {
        no = jumpers[order[i]]->no;
        if (!_CheckFlag(0x10010)) {
            GwPlayer[no].unk32 = rank;
        }
        printf("player %d rank %d test %d\n", jumpers[order[i]]->no, rank, scores[i]);
        if (i < 3 && scores[i] != scores[i + 1]) {
            rank++;
        }
    }
}

/* The furthest distance of a human player who has finished, 0 if none. */
s32 fn_1_8DE4(void)
{
    M756_JUMPER *jumper = (M756_JUMPER *)lbl_1_bss_36C.prev;
    M756_LINKNODE *head = &lbl_1_bss_36C;

    while ((M756_LINKNODE *)jumper != head) {
        if (jumper->winner && jumper->padNo >= 0) {
            return jumper->score;
        }
        jumper = (M756_JUMPER *)jumper->node.prev;
    }
    return 0;
}

void fn_1_8EF8(M756_JUMPER *jumper);

/* The results: every player back on the stage, the camera on the winner. */
void fn_1_8E70(void)
{
    M756_JUMPER *jumper = (M756_JUMPER *)lbl_1_bss_36C.prev;
    M756_LINKNODE *head = &lbl_1_bss_36C;

    while ((M756_LINKNODE *)jumper != head) {
        fn_1_8EF8(jumper);
        jumper = (M756_JUMPER *)jumper->node.prev;
    }
    fn_1_5358(lbl_1_bss_20, (s32)lbl_1_bss_35C);
}

/* Puts the player in a row on the stage for the results. */
void fn_1_8EF8(M756_JUMPER *jumper)
{
    fn_1_1FE90(&jumper->board);
    fn_1_1F340(&jumper->board, HU3D_ATTR_DISPOFF);
    fn_1_1FD98(&jumper->chr);
    jumper->fallPos.x = -300.0 + jumper->no * 200;
    jumper->fallPos.y = 700.0f;
    jumper->fallPos.z = -1000.0f;
    jumper->fallPitch = jumper->fallYaw = 0.0f;
    fn_1_9714(jumper, 4, 0);
    jumper->state = lbl_1_data_30C;
}

/* Every player's position and whether it has finished. */
void fn_1_900C(HuVecF *pos, u8 *done)
{
    M756_JUMPER *jumper = (M756_JUMPER *)lbl_1_bss_36C.prev;
    M756_LINKNODE *head = &lbl_1_bss_36C;
    s32 i;

    for (i = 0; (M756_LINKNODE *)jumper != head; i++) {
        pos[i].x = jumper->dispPos.x;
        pos[i].y = jumper->dispPos.y;
        pos[i].z = jumper->dispPos.z;
        done[i] = jumper->done;
        jumper = (M756_JUMPER *)jumper->node.prev;
    }
}

void fn_1_9660(M756_JUMPER *jumper, s32 motion, u8 once);

void fn_1_90A4(M756_JUMPER *jumper)
{
    fn_1_9660(jumper, 4, 0);
}

/* Waiting at the top: ready, and away on channel 2. */
void fn_1_90D4(M756_JUMPER *jumper)
{
    fn_1_9660(jumper, 0, 0);
    if (fn_1_1E180() == 2) {
        jumper->state = lbl_1_data_318;
    }
}

void fn_1_91F8(M756_JUMPER *jumper);
void fn_1_926C(M756_JUMPER *jumper);

/* The end: winners cheer, the others are sad. TRUE when nobody won. */
u8 fn_1_9150(void)
{
    M756_JUMPER *jumper = (M756_JUMPER *)lbl_1_bss_36C.prev;
    M756_LINKNODE *head = &lbl_1_bss_36C;
    u8 none = 1;
    s16 chars[4];
    s32 n = 0;

    while ((M756_LINKNODE *)jumper != head) {
        chars[n++] = jumper->charNo;
        if (jumper->winner) {
            fn_1_91F8(jumper);
            none = 0;
        }
        else {
            fn_1_926C(jumper);
        }
        jumper = (M756_JUMPER *)jumper->node.prev;
    }
    return none;
}

void fn_1_91F8(M756_JUMPER *jumper)
{
    jumper->state = lbl_1_data_324;
}

void fn_1_923C(M756_JUMPER *jumper)
{
    fn_1_9660(jumper, 5, 1);
}

void fn_1_926C(M756_JUMPER *jumper)
{
    jumper->state = lbl_1_data_330;
}

void fn_1_92B0(M756_JUMPER *jumper)
{
    fn_1_9660(jumper, 6, 1);
}

void fn_1_9334(M756_JUMPER *jumper);
void fn_1_95D0(M756_JUMPER *jumper);

void fn_1_92E0(M756_JUMPER *jumper)
{
    M756_CALLPTMF(jumper->state, jumper);
    jumper->frame++;
    fn_1_9334(jumper);
    fn_1_95D0(jumper);
}

const HuVecF lbl_1_rodata_368 = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_374 = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_380 = { 1.0f, 1.0f, 0.0f };

/* Places the models: on the board the character rides it; once off, the board floats
 * where it fell. The shadow fades out with height. */
void fn_1_9334(M756_JUMPER *jumper)
{
    HuVecF rot = lbl_1_rodata_368;
    float h;
    float scale;

    rot.x = jumper->pitch;
    rot.y = jumper->yaw;
    if (jumper->onBoard) {
        jumper->dispPos.x = jumper->pos.x;
        jumper->dispPos.y = jumper->pos.y;
        jumper->dispPos.z = jumper->pos.z;
        fn_1_1F4F0(&jumper->chr, &rot);
        fn_1_1F460(&jumper->chr, &jumper->pos);
        if (jumper->pos.y > 0.0f) {
            fn_1_1F6D4(&jumper->chr, 6);
            fn_1_1F6D4(&jumper->board, 6);
        }
        else {
            fn_1_1F6D4(&jumper->chr, 2);
            fn_1_1F6D4(&jumper->board, 2);
        }
    }
    else {
        HuVecF fallRot;
        fn_1_1F4F0(&jumper->board, &rot);
        fn_1_1F460(&jumper->board, &jumper->pos);
        jumper->dispPos.x = jumper->fallPos.x;
        jumper->dispPos.y = jumper->fallPos.y;
        jumper->dispPos.z = jumper->fallPos.z;
        fallRot = lbl_1_rodata_374;
        fallRot.x = jumper->fallPitch;
        fallRot.y = jumper->fallYaw;
        fn_1_1F4F0(&jumper->chr, &fallRot);
        fn_1_1F460(&jumper->chr, &jumper->fallPos);
        fn_1_1F6D4(&jumper->chr, 2);
        fn_1_1F6D4(&jumper->board, 2);
    }
    h = 100.0f + jumper->pos.y;
    if (h > 0.0f) {
        scale = 1.0f;
    }
    else {
        scale = (75.0f + h) / 75.0f;
        if (scale < 0.0f) {
            fn_1_1F340(&jumper->shadow, HU3D_ATTR_DISPOFF);
            return;
        }
    }
    {
        HuVecF pos;
        HuVecF size;
        fn_1_1F69C(&jumper->shadow, scale);
        pos = jumper->pos;
        pos.y = -5.0f;
        fn_1_1F460(&jumper->shadow, &pos);
        size = lbl_1_rodata_380;
        size.z = cos((M_PI * jumper->pitch) / 180.0);
        fn_1_1F60C(&jumper->shadow, &size);
    }
}

u8 fn_1_BB70(M756_JUMPER *jumper);

/* Rumbles the pad for a while after the splash. */
void fn_1_95D0(M756_JUMPER *jumper)
{
    u8 ok = fn_1_BB70(jumper);
    if (!ok || !jumper->vibTimer) {
        return;
    }
    if (jumper->padNo >= 0) {
        jumper->vibTimer--;
        omVibrate(jumper->no, 20, 7, 3);
    }
}

/* Plays motion i (once, or looped), shifting over 8 frames, unless it plays. */
void fn_1_9660(M756_JUMPER *jumper, s32 motion, u8 once)
{
    s16 *mot = fn_1_38D8(&jumper->motions, motion);
    s16 motId = *mot;
    if (jumper->motion != motion) {
        u32 attr;
        fn_1_1F378(&jumper->chr, HU3D_MOTATTR_PAUSE);
        if (!once) {
            attr = HU3D_MOTATTR_LOOP;
        }
        else {
            attr = HU3D_MOTATTR_NONE;
        }
        CharMotionShiftSet(jumper->charNo, motId, 0.0f, 8.0f, attr);
        jumper->motion = motion;
    }
}

/* Sets motion i at once. */
void fn_1_9714(M756_JUMPER *jumper, s32 motion, s32 unused)
{
    s16 *mot = fn_1_38D8(&jumper->motions, motion);
    s16 motId = *mot;
    if (jumper->motion != motion) {
        fn_1_1F378(&jumper->chr, HU3D_MOTATTR_PAUSE);
        CharMotionSet(jumper->charNo, motId);
        jumper->motion = motion;
    }
}

static inline void M756_JumperLoop(M756_JUMPER *jumper, s32 motion)
{
    s16 *mot = fn_1_38D8(&jumper->motions, motion);
    s16 motId = *mot;
    if (jumper->motion != motion) {
        fn_1_1F378(&jumper->chr, HU3D_MOTATTR_PAUSE);
        CharMotionShiftSet(jumper->charNo, motId, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        jumper->motion = motion;
    }
}

/* Waiting (unused): motion 0 looped, and the play state on channel 2. */
void fn_1_979C(M756_JUMPER *jumper)
{
    M756_JumperLoop(jumper, 0);
    if (fn_1_1E180() == 2) {
        jumper->state = lbl_1_data_33C;
    }
}

void fn_1_B72C(M756_JUMPER *jumper, HuVecF *stick);
u8 fn_1_AACC(M756_JUMPER *jumper, HuVecF *stick);

/* Playing: read the stick, fly, and pick the motion: falling once off the board, riding on
 * the ramp, gliding (its frame follows the pitch) in the air. */
void fn_1_9880(M756_JUMPER *jumper)
{
    u8 unused = 0;
    HuVecF stick;
    float target;

    fn_1_B72C(jumper, &stick);
    fn_1_AACC(jumper, &stick);
    jumper->prevPos.x = jumper->pos.x;
    jumper->prevPos.y = jumper->pos.y;
    jumper->prevPos.z = jumper->pos.z;
    if (!jumper->onBoard) {
        M756_JumperLoop(jumper, 3);
        return;
    }
    if (jumper->pos.z < 0.0f) {
        M756_JumperLoop(jumper, 1);
        jumper->unkCC = 0;
        jumper->motTime = 10.0f;
        return;
    }
    target = 10.0f;
    M756_JumperLoop(jumper, 2);
    {
        float x = stick.x;
        float ax = x < 0.0f ? -x : x;
        if (ax > 0.1) {
            if (stick.x > 0.0f) {
                target = 1.0f;
            }
            else {
                target = 20.0f;
            }
        }
    }
    if (!lbl_1_bss_378) {
        lbl_1_bss_374 = 60.0 / fn_1_90C(1.0);
        lbl_1_bss_378 = 1;
    }
    if (jumper->motTime > target) {
        jumper->motTime -= lbl_1_bss_374;
        if (jumper->motTime < target) {
            jumper->motTime = target;
        }
    }
    else {
        jumper->motTime += lbl_1_bss_374;
        if (jumper->motTime > target) {
            jumper->motTime = target;
        }
    }
    CharMotionStartEndSet(jumper->charNo, jumper->motTime, jumper->motTime);
    CharMotionTimeSet(jumper->charNo, jumper->motTime);
}

/* TRUE when all four players are in the water. */
u8 fn_1_9BE8(void)
{
    M756_JUMPER *jumper = (M756_JUMPER *)lbl_1_bss_36C.prev;
    M756_LINKNODE *head = &lbl_1_bss_36C;
    s32 n = 0;

    while ((M756_LINKNODE *)jumper != head) {
        if (jumper->done) {
            n++;
        }
        jumper = (M756_JUMPER *)jumper->node.prev;
    }
    if (n == 4) {
        return 1;
    }
    return 0;
}

void fn_1_9C6C(M756_JUMPER *jumper)
{
    jumper->state = lbl_1_data_348;
}

/* The stick turns the pitch (50 degrees per second, slowing near its limits of -10 and
 * 75); on the ramp the speed only grows. Gravity follows the pitch. */
static inline void M756_JumperPitch(M756_JUMPER *jumper, float x)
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

void fn_1_9CB0(M756_JUMPER *jumper, float x)
{
    M756_JumperPitch(jumper, x);
}

/* Drag, growing with the angle of attack, slower in the water. */
static inline void M756_JumperDrag(M756_JUMPER *jumper)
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

void fn_1_9F50(M756_JUMPER *jumper)
{
    M756_JumperDrag(jumper);
}

/* Lift: more with a smaller angle of attack, and near the water (ground effect). */
static inline void M756_JumperLift(M756_JUMPER *jumper)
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

void fn_1_A118(M756_JUMPER *jumper)
{
    M756_JumperLift(jumper);
}

/* The angle of attack: the pitch against the direction of flight. */
static inline void M756_JumperAttack(M756_JUMPER *jumper)
{
    float path = 0.0f;
    float d2 = jumper->vel.y * jumper->vel.y + jumper->vel.z * jumper->vel.z;
    if (d2 > 1.0) {
        path = 180.0 * (atan2(-jumper->vel.y, jumper->vel.z) / M_PI);
    }
    jumper->attack = M756_AngToDeg(M756_AngWrap(M756_DegToAng(jumper->pitch) - M756_DegToAng(path)));
}

void fn_1_A228(M756_JUMPER *jumper)
{
    M756_JumperAttack(jumper);
}


/* Moves the player and handles the water: the board drops away when the player goes under
 * -200 (the distance is scored then), and the splash comes when it first goes under 0. */
void fn_1_A3E8(M756_JUMPER *jumper)
{
    HuVecF move;
    HuVecF vel;
    Mtx rot;

    move.x = 0.0f;
    move.z = 100.0 * jumper->speed;
    move.y = 100.0 * jumper->rise;
    PSMTXRotAxisRad(rot, &lbl_1_data_354, 0.017453292f * jumper->pitch);
    PSMTXMultVecSR(rot, &move, &vel);
    jumper->vel.y = 0.5 * (jumper->vel.y + vel.y);
    jumper->vel.z = 0.5 * (jumper->vel.z + vel.z);
    if (jumper->pos.z > 0.0f) {
        jumper->pos.y += jumper->vel.y;
    }
    else if (jumper->vel.y < 0.0f) {
        jumper->vel.y = 0.0f;
    }
    if (jumper->pos.y < -200.0f) {
        if (!jumper->done) {
            float dist;
            jumper->done = 1;
            if (jumper->pos.z > jumper->maxZ) {
                jumper->maxZ = jumper->pos.z;
            }
            jumper->score = jumper->maxZ;
            dist = jumper->maxZ;
            if (dist < 0.0f) {
                dist = 0.0f;
            }
            fn_1_C390(lbl_1_bss_28, jumper->no, dist);
        }
        jumper->pos.y = -200.0f;
        jumper->vel.y = 0.0f;
        jumper->vel.z = 0.0f;
        if (jumper->onBoard) {
            jumper->onBoard = 0;
            jumper->fallPos.x = jumper->pos.x;
            jumper->fallPos.y = jumper->pos.y;
            jumper->fallPos.z = jumper->pos.z;
            jumper->fallYaw = jumper->yaw;
            jumper->fallPitch = jumper->pitch;
            Hu3DModelHookReset(jumper->chr.id);
        }
        else {
            jumper->fallYaw -= 180.0f / fn_1_1748(1.0f);
            if (jumper->fallYaw < -90.0f) {
                jumper->fallYaw = -90.0f;
            }
            jumper->fallPitch = jumper->fallPitch * 0.9;
            jumper->fallPos.y += 3.0f;
            if (jumper->fallPos.y < 0.0f) {
                jumper->fallPos.z += 2.0f;
                jumper->fallPos.x -= 4.0f;
            }
            else {
                jumper->fallPos.y = 0.0f;
            }
            if (jumper->fallPos.y > -30.0f && (jumper->frame & 0x1F) == 0) {
                void *obj = fn_1_12208(0x28);
                if (obj) {
                    obj = fn_1_655C(obj, &jumper->fallPos);
                }
            }
        }
    }
    else if (!jumper->done) {
        float dist;
        jumper->pos.z += jumper->vel.z;
        if (jumper->pos.z > jumper->maxZ) {
            jumper->maxZ = jumper->pos.z;
        }
        dist = jumper->maxZ;
        if (dist < 0.0f) {
            dist = 0.0f;
        }
        fn_1_C390(lbl_1_bss_28, jumper->no, dist);
    }
    if (jumper->pos.y > 0.0f) {
        jumper->splashed = 0;
    }
    else if (!jumper->splashed) {
        HuVecF scale;
        HuVecF sprayVel;
        float pitch;
        s32 i;

        fn_1_EE68(1, 0x6A3, &jumper->pos);
        fn_1_1F378(&jumper->splash, HU3D_ATTR_DISPOFF);
        fn_1_1F378(&jumper->splash, HU3D_MOTATTR_PAUSE);
        scale.x = 1.0f;
        pitch = jumper->pitch;
        if (pitch < 0.0f) {
            pitch = -pitch;
        }
        scale.y = 0.5f + pitch / 30.0f;
        scale.z = cos((M_PI * jumper->pitch) / 180.0);
        fn_1_1F60C(&jumper->splash, &scale);
        jumper->splashed = 1;
        jumper->vibTimer = fn_1_90C(0.5);
        sprayVel = jumper->vel;
        sprayVel.z *= 0.5f;
        sprayVel.y *= -1.0f;
        sprayVel.y += 100.0f / fn_1_1748(1.0f);
        for (i = 0; i < 5; i++) {
            void *obj;
            HuVecF pos = jumper->pos;
            pos.x += lbl_1_data_360[i].x;
            pos.y = 0.0f;
            pos.z = pos.z + lbl_1_data_360[i].z * cos((M_PI * jumper->pitch) / 180.0);
            obj = fn_1_12208(0x28);
            if (obj) {
                obj = fn_1_5E98(obj, &pos, &sprayVel);
            }
        }
    }
    {
        HuVecF pos = jumper->pos;
        pos.y = 0.0f;
        fn_1_1F460(&jumper->splash, &pos);
    }
}

/* One frame of flight: the board comes off once far down the course, then pitch, angle of
 * attack, lift and drag; in the water the pitch levels out, and going backwards it noses up. */
u8 fn_1_AACC(M756_JUMPER *jumper, HuVecF *stick)
{
    if (jumper->pos.z > 500.0f) {
        fn_1_1FE90(&jumper->chr);
    }
    if (jumper->pos.y < -100.0f) {
        stick->x = 0.0f;
    }
    M756_JumperPitch(jumper, stick->x);
    M756_JumperAttack(jumper);
    M756_JumperLift(jumper);
    M756_JumperDrag(jumper);
    if (jumper->pos.y < -100.0f) {
        jumper->pitch = jumper->pitch - 0.016666666666666666 * jumper->pitch;
    }
    else if (jumper->speed < 0.0) {
        jumper->pitch = jumper->pitch - 0.016666666666666666 * (3000.0 * jumper->speed);
        if (jumper->pitch > 75.0f) {
            jumper->pitch = 75.0f;
        }
    }
    fn_1_A3E8(jumper);
    return 1;
}

/* The computer player's flight plan for its difficulty. */
void fn_1_B288(M756_JUMPER *jumper)
{
    float h;
    jumper->comStick = 0.0f;
    jumper->comJumpY = 100.0 * (lbl_1_rodata_4B0[jumper->comDif] + (3.5 + fn_1_21B10(lbl_1_rodata_4A0[jumper->comDif])));
    jumper->comPitch = lbl_1_rodata_4D0[jumper->comDif] + fn_1_21B10(lbl_1_rodata_4C0[jumper->comDif]);
    jumper->comDecay = 0.15 + fn_1_21B10(0.1f);
    jumper->comOfs = 4.0 + fn_1_21B10(4.0f);
    jumper->comGain = 0.05 + fn_1_21B10(0.15f);
    h = 100.0f * lbl_1_rodata_4E0[jumper->comDif];
    jumper->comStartZ = 8.0f + h * fn_1_21B10(2.0f);
}

/* Before its jump: pull up toward the planned pitch, easing off once there. */
static inline float M756_ComClimb(M756_JUMPER *jumper)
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

float fn_1_B434(M756_JUMPER *jumper)
{
    return M756_ComClimb(jumper);
}

/* After the jump, each difficulty steers the pitch its own way. */
static inline float M756_ComGlide(M756_JUMPER *jumper)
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

/* The computer player's stick: nothing until it reaches its start distance. */
void fn_1_B4F8(M756_JUMPER *jumper, float *x)
{
    if (jumper->comStartZ > jumper->pos.z) {
        *x = 0.0f;
    }
    else if (!jumper->comJumped) {
        *x = M756_ComClimb(jumper);
    }
    else {
        *x = M756_ComGlide(jumper);
    }
}

/* The stick on channel 2: the computer's plan, or the pad's x (or -y when y is the larger). */
void fn_1_B72C(M756_JUMPER *jumper, HuVecF *stick)
{
    stick->x = 0.0f;
    stick->y = 0.0f;
    stick->z = 0.0f;
    if (fn_1_1E180() == 2) {
        float x = 0.0f;
        float y = 0.0f;
        if (jumper->padNo < 0) {
            fn_1_B4F8(jumper, &stick->x);
        }
        else {
            float ax;
            float ay;
            x = HuPadStkXf[jumper->padNo];
            y = HuPadStkYf[jumper->padNo];
            ax = fabs(x);
            ay = fabs(y);
            if (ay > ax) {
                x = -y;
            }
            stick->x = x;
            stick->y = 0.0f;
            stick->z = 0.0f;
        }
    }
}

/* The direction of a point seen from the middle, in degrees. */
float fn_1_BAA8(HuVecF *pos)
{
    float angle = 90.0 + 180.0 * (atan2(pos->x, pos->z) / M_PI);
    if (angle > 180.0f) {
        angle -= 360.0f;
    }
    return angle;
}

u8 fn_1_BB70(M756_JUMPER *jumper)
{
    return 1;
}

M756_LINKNODE *fn_1_BB78(M756_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1D554(node, 0);
        if (del > 0) {
            fn_1_12308(node);
        }
    }
    return node;
}

M756_LINKNODE *fn_1_BC5C(M756_LINKNODE *node, s16 del);

void fn_1_BBD0(void)
{
    M756_LINKNODE *head = &lbl_1_bss_36C;
    lbl_1_bss_350 = fn_1_920(2);
    lbl_1_bss_354 = 210;
    lbl_1_bss_358 = 210;
    fn_1_1D548(head);
    fn_1_12038(head, (void (*)(void *, s32))fn_1_BC5C, &lbl_1_bss_360);
}

M756_PTMF lbl_1_data_2D0 = { 0, -1, fn_1_90D4 };
M756_PTMF lbl_1_data_30C = { 0, -1, fn_1_90A4 };
M756_PTMF lbl_1_data_318 = { 0, -1, fn_1_9880 };
M756_PTMF lbl_1_data_324 = { 0, -1, fn_1_923C };
M756_PTMF lbl_1_data_330 = { 0, -1, fn_1_92B0 };
M756_PTMF lbl_1_data_33C = { 0, -1, fn_1_9880 };
M756_PTMF lbl_1_data_348 = { 0, -1, fn_1_9880 };
