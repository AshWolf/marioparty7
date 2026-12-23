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
void * ObjectSetup();
void * fn_1_4054();
void * fn_1_40D4();
void * fn_1_4298();
void * fn_1_4364();
void * fn_1_4430();
void * fn_1_45F4();
void * fn_1_4834();
void * fn_1_4A20();
void * fn_1_4AB4();
void * fn_1_4B40();
void * fn_1_50A0();
void * fn_1_51DC();
void * fn_1_524C();
void * fn_1_5288();
void * fn_1_5358();
void * fn_1_5438();
void * fn_1_543C();
void * fn_1_5574();
void * fn_1_56CC();
void * fn_1_5740();
void * fn_1_5778();
void * fn_1_57D4();
void * fn_1_5C10();
void * fn_1_5C6C();
void * fn_1_5C70();
void * fn_1_5D54();
void * fn_1_5E24();
void * fn_1_5E5C();
void * fn_1_5E74();
void * fn_1_5E98();
void * fn_1_5FC4();
void * fn_1_601C();
void * fn_1_6084();
void * fn_1_6154();
void * fn_1_6184();
void * fn_1_6260();
void * fn_1_655C();
void * fn_1_6628();
void * fn_1_6680();
void * fn_1_6704();
void * fn_1_6748();
void * fn_1_6834();
void * fn_1_6864();
void * fn_1_688C();
void * fn_1_6998();
void * fn_1_6DC4();
void * fn_1_6E20();
void * fn_1_6E80();
void * fn_1_6F70();
void * fn_1_6FC8();
void * fn_1_7028();
void * fn_1_70BC();
void * fn_1_7114();
void * fn_1_7464();
void * fn_1_75FC();
void * fn_1_761C();
void * fn_1_76B8();
void * fn_1_7A78();
void * fn_1_7AD0();
void * fn_1_7BBC();
void * fn_1_7BEC();
void * fn_1_7C24();
void * fn_1_7D08();
void * fn_1_7DD8();
void * fn_1_7E34();
void * fn_1_7E94();
void * fn_1_7EF4();
void * fn_1_7F4C();
void * fn_1_7FA4();
void * fn_1_805C();
void * fn_1_81C0();
void fn_1_8220();
void * fn_1_82C4();
void * fn_1_87D0();
void * fn_1_891C();
void fn_1_8998();
void fn_1_89C8();
float fn_1_8DE4();
void fn_1_8E70();
void * fn_1_8EF8();
void * fn_1_900C();
void * fn_1_90A4();
void * fn_1_90D4();
u8 fn_1_9150();
void * fn_1_91F8();
void * fn_1_923C();
void * fn_1_926C();
void * fn_1_92B0();
void * fn_1_92E0();
void * fn_1_9334();
void * fn_1_95D0();
void * fn_1_9660();
void * fn_1_9714();
void * fn_1_979C();
void * fn_1_9880();
u8 fn_1_9BE8();
void * fn_1_9C6C();
void * fn_1_9CB0();
void * fn_1_9F50();
void * fn_1_A118();
void * fn_1_A228();
void * fn_1_A3E8();
void * fn_1_AACC();
void * fn_1_B288();
void * fn_1_B434();
void * fn_1_B4F8();
void * fn_1_B72C();
void * fn_1_BAA8();
void * fn_1_BB70();
void * fn_1_BB78();
void * fn_1_BBD0();
void * fn_1_BC5C();
void * fn_1_BCB4();
void * fn_1_BD14();
void * fn_1_BD74();
void * fn_1_BE3C();
void * fn_1_C04C();
void * fn_1_C390();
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

M756_LINKNODE *fn_1_1874(M756_LINKNODE *node, s16 del);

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
