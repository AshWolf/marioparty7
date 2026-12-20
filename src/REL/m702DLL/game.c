#include "REL/m702DLL.h"
#include "REL/m702DLL_vec.h"

/* Forward declarations of game functions defined later in this file. */
M702_GPLAYER *fn_1_3BC8(s32 no);
u8 fn_1_3C00(M702_SPHERE *sphere);
void fn_1_51D4(M702_GPLAYER *player, float x, float y);
void fn_1_4D40(M702_GPLAYER *player);

/* ---- camera (static init fn_1_6E4) ---- */

M702_GAMECAM *lbl_1_bss_10;
s32 lbl_1_bss_0;
float lbl_1_bss_4;
float lbl_1_bss_8;
float lbl_1_bss_C;

void *lbl_1_data_0[4] = { NULL, NULL, fn_1_1C8, fn_1_464 };

/* Start and end views: position, then orientation. */
static const M702_CAMQUAT lbl_1_rodata_10[2] = {
    { { 0.0f, 617.334f, 1175.2021f }, { -0.1299815f, 0.0f, -0.0f, 0.9915165f } },
    { { 0.0f, 617.334f, 2015.2021f }, { 0.021872804f, 0.0f, 0.0f, 0.9997608f } },
};

M702_GAMECAM *fn_1_0(M702_GAMECAM *cam)
{
    lbl_1_bss_10 = cam;
    fn_1_18D44(&cam->base, 1);
    cam->base.vtbl = lbl_1_data_0;
    fn_1_658(&cam->lerp, 0.0f, 0);
    cam->start = lbl_1_rodata_10[0];
    cam->end = lbl_1_rodata_10[1];
    fn_1_13608(&cam->dbg);
    Hu3DCameraCreate(3);
    Hu3DCameraPerspectiveSet(3, 45.0f, 0.1f, 32768.0f, 1.2f);
    Hu3DBGColorSet(0x80, 0x80, 0);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 320.0f, 240.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 320, 240);
    fn_1_11C8C(&cam->cam, &cam->start);
    fn_1_11C8C(&cam->dbg.cam, (M702_CAMQUAT *)&lbl_1_rodata_10[1]);
    return cam;
}

M702_GAMECAM *fn_1_1C8(M702_GAMECAM *cam, s16 del)
{
    if (cam) {
        cam->base.vtbl = lbl_1_data_0;
        fn_1_18E20(&cam->base, 0);
        if (cam) {
            lbl_1_bss_10 = NULL;
        }
        if (del > 0) {
            fn_1_F4B0(cam);
        }
    }
    return cam;
}

/* Starts the move from start to end over sec seconds. */
void fn_1_244(M702_GAMECAM *cam, float sec)
{
    fn_1_69C(&cam->lerp, 0.0f, 1.0f, fn_1_6D0(sec));
}

/* Frames the arena from above the start view, then moves there over sec seconds. */
void fn_1_2A0(M702_GAMECAM *cam, float sec)
{
    M702_SPHERE sphere;
    M702_FITVIEW view;
    float dy;
    if (fn_1_3C00(&sphere)) {
        fn_1_11D2C(&cam->cam, &cam->start);
        sphere.pos.y -= 100.0f;
        sphere.radius = 400.0f;
        fn_1_11158(&view);
        fn_1_11264(&view, 2);
        fn_1_10380(&cam->cam, &view, (M702_FITTARGET *)&sphere);
        dy = 200.0f - cam->cam.pos.y;
        if (0.0f > dy) {
            dy = 0.0f;
        }
        cam->cam.pos.y += dy;
        cam->cam.target.y += dy;
        fn_1_11D2C(&cam->cam, &cam->end);
        fn_1_11C8C(&cam->cam, &cam->start);
        fn_1_69C(&cam->lerp, 0.0f, 1.0f, fn_1_6D0(sec));
    }
}

/* Has the move ended? */
u8 fn_1_444(M702_GAMECAM *cam)
{
    return cam->lerp.max < cam->lerp.cur;
}

void fn_1_464(M702_GAMECAM *cam)
{
    if (cam->lerp.cur <= cam->lerp.max) {
        float t = fn_1_578(&cam->lerp);
        t = (1.0 - cos(3.141592653589793 * t)) * 0.5;
        fn_1_11D90(&cam->cam, &cam->start, &cam->end, t);
    }
    fn_1_10010(&cam->cam, 3);
    fn_1_1366C(&cam->dbg, 0, 3);
}

M702_GAMECAM *fn_1_51C(M702_GAMECAM *cam, s16 del)
{
    if (cam) {
        lbl_1_bss_10 = NULL;
        if (del > 0) {
            fn_1_F4B0(cam);
        }
    }
    return cam;
}

float fn_1_578(M702_LERP *lerp)
{
    float value = lerp->value;
    if (lerp->cur <= lerp->max) {
        double t = (double)++lerp->cur / (double)(lerp->max + 1);
        value = lerp->from * (1.0 - t) + lerp->to * t;
        lerp->value = value;
    }
    return value;
}

void fn_1_658(M702_LERP *lerp, float to, s32 max)
{
    fn_1_69C(lerp, lerp->value, to, max);
}

void fn_1_69C(M702_LERP *lerp, float from, float to, s32 max)
{
    lerp->max = max;
    lerp->cur = 0;
    if (max == 0) {
        lerp->value = to;
        lerp->from = to;
        lerp->to = to;
    }
    else {
        lerp->value = from;
        lerp->from = from;
        lerp->to = to;
    }
}

/* Seconds to frames. */
float fn_1_6D0(float sec)
{
    return 60.0f * sec;
}

void fn_1_6E4(void)
{
    lbl_1_bss_0 = fn_1_75C(60);
    lbl_1_bss_4 = 0.27240694f;
    lbl_1_bss_8 = 500.0f;
    lbl_1_bss_C = 180.0f;
}

s32 fn_1_75C(s32 sec)
{
    return sec * 60;
}

/* ---- player controllers (static init fn_1_1720) ---- */

s32 lbl_1_bss_18;
float lbl_1_bss_1C;
float lbl_1_bss_20; /* the arena's half size */
float lbl_1_bss_24;

/* Distance at which the computer attacks, by difficulty. */
float lbl_1_data_10[4];

static const M702_PTMF lbl_1_rodata_8D8 = { 0, 0, NULL };

void *lbl_1_data_50[5] = { NULL, NULL, fn_1_1190, fn_1_11E8, NULL };
void *lbl_1_data_64[5] = { NULL, NULL, fn_1_764, fn_1_11E8, fn_1_7D0 };
void *lbl_1_data_3C[5] = { NULL, NULL, fn_1_8DC, fn_1_948, fn_1_A20 };
M702_PTMF lbl_1_data_20 = { 0, -1, fn_1_D50 };
M702_PTMF lbl_1_data_30 = { 0, -1, fn_1_FB8 };
s32 lbl_1_data_2C = 0;

M702_CTRL *fn_1_764(M702_CTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->vtbl = lbl_1_data_64;
        if (ctrl) {
            ctrl->vtbl = lbl_1_data_50;
        }
        if (del > 0) {
            fn_1_F4B0(ctrl);
        }
    }
    return ctrl;
}

/* The pad: the stick moves, B attacks. */
void fn_1_7D0(M702_CTRL *ctrl)
{
    HuVecF stick;
    stick.x = fn_1_1FD1C(&ctrl->player->player);
    stick.y = fn_1_1FDE4(&ctrl->player->player);
    stick.z = 0.0f;
    fn_1_51D4(ctrl->player, stick.x, stick.y);
    if (fn_1_1FBBC(&ctrl->player->player) & PAD_BUTTON_B) {
        fn_1_4D40(ctrl->player);
    }
}

M702_CTRL *fn_1_84C(M702_CTRL *ctrl, M702_GPLAYER *player)
{
    ctrl->vtbl = lbl_1_data_50;
    ctrl->player = player;
    ctrl->vtbl = lbl_1_data_3C;
    ctrl->comDif = fn_1_1F748(&player->player);
    ctrl->state = lbl_1_rodata_8D8;
    ctrl->target = -1;
    ctrl->timer = 0;
    return ctrl;
}

M702_CTRL *fn_1_8DC(M702_CTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->vtbl = lbl_1_data_3C;
        if (ctrl) {
            ctrl->vtbl = lbl_1_data_50;
        }
        if (del > 0) {
            fn_1_F4B0(ctrl);
        }
    }
    return ctrl;
}

/* Seconds the computer waits before it picks a target, by difficulty. */
static const float lbl_1_rodata_AC[4] = { 1.6f, 1.2f, 0.5f, 0.3f };

void fn_1_948(M702_CTRL *ctrl)
{
    float wait;
    if (ctrl->target < 0) {
        wait = 0.0f;
    }
    else {
        wait = fn_1_6D0(fn_1_20B94(lbl_1_rodata_AC[ctrl->comDif]));
    }
    ctrl->timer = 1.0f + wait;
    ctrl->state = lbl_1_data_20;
}

void fn_1_A20(M702_CTRL *ctrl)
{
    if (fn_1_F268(&ctrl->state)) {
        ((void (*)(M702_CTRL *))ctrl->state.func)(ctrl);
    }
}

/* The nearest player still in, other than this one. */
static inline void M702_ComTargetPick(M702_CTRL *ctrl)
{
    M702_VECTOR players;
    s32 i;
    s32 num;
    float best;
    HuVecF *pos;
    players.cap = 0;
    players.size = 0;
    players.data = NULL;
    fn_1_1270(&players, 3, &lbl_1_data_2C);
    players.size = 0;
    for (i = 0; i < 4; i++) {
        M702_GPLAYER *other;
        if (i == ctrl->player->player.playerNo) {
            continue;
        }
        other = fn_1_3BC8(i);
        if (other->out) {
            continue;
        }
        fn_1_1368(&players, (u32 *)players.data + players.size, 1, (u32 *)&other);
    }
    num = players.size;
    best = 2.0f * lbl_1_bss_20;
    pos = &ctrl->player->sphere.pos;
    ctrl->target = -1;
    for (i = 0; i < num; i++) {
        M702_GPLAYER *other = ((M702_GPLAYER **)players.data)[i];
        HuVecF d;
        float dist;
        PSVECSubtract(&other->sphere.pos, pos, &d);
        dist = PSVECMag(&d);
        if (dist < best) {
            best = dist;
            ctrl->target = other->player.playerNo;
        }
    }
    if (players.data) {
        fn_1_F4B0(players.data);
    }
}

void fn_1_A68(M702_CTRL *ctrl)
{
    M702_ComTargetPick(ctrl);
}

M702_VECTOR *fn_1_C30(M702_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_F4B0(vec->data);
        }
        if (del > 0) {
            fn_1_F4B0(vec);
        }
    }
    return vec;
}

M702_VECTOR *fn_1_CC4(M702_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_F4B0(vec->data);
        }
        if (del > 0) {
            fn_1_F4B0(vec);
        }
    }
    return vec;
}

/* State: wait, then pick the nearest target and chase it. */
void fn_1_D50(M702_CTRL *ctrl)
{
    u8 done = FALSE;
    if (ctrl->timer > 0 && --ctrl->timer == 0) {
        done = TRUE;
    }
    if (done) {
        M702_ComTargetPick(ctrl);
        ctrl->state = lbl_1_data_30;
    }
}

/* State: run at the target and attack once close enough. */
void fn_1_FB8(M702_CTRL *ctrl)
{
    M702_GPLAYER *target;
    M702_SPHERE *a;
    M702_SPHERE *b;
    HuVecF d;
    float r;
    float dist;
    if (ctrl->target < 0) {
        ctrl->state = lbl_1_rodata_8D8;
        return;
    }
    target = fn_1_3BC8(ctrl->target);
    if (target->out) {
        ((void (*)(M702_CTRL *))ctrl->vtbl[3])(ctrl);
        return;
    }
    a = &target->sphere;
    b = &ctrl->player->sphere;
    r = a->radius + b->radius;
    PSVECSubtract(&a->pos, &b->pos, &d);
    dist = PSVECMag(&d);
    d.z = 0.0f;
    PSVECNormalize(&d, &d);
    fn_1_51D4(ctrl->player, d.x, d.y);
    if (dist < r + lbl_1_data_10[ctrl->comDif]) {
        fn_1_4D40(ctrl->player);
        ctrl->state = lbl_1_rodata_8D8;
    }
}

M702_CTRL *fn_1_1190(M702_CTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->vtbl = lbl_1_data_50;
        if (del > 0) {
            fn_1_F4B0(ctrl);
        }
    }
    return ctrl;
}

void fn_1_11E8(M702_CTRL *ctrl) { }

M702_VECTOR *fn_1_11EC(M702_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec->data) {
            fn_1_F4B0(vec->data);
        }
        if (del > 0) {
            fn_1_F4B0(vec);
        }
    }
    return vec;
}

/* vector<u32>(num, value) */
void fn_1_1270(M702_VECTOR *vec, s32 num, void *value)
{
    if (num) {
        u32 *data;
        u32 n;
        if ((u32)num > 0x3FFFFFFF) {
            fprintf(M702_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_F3B0(num * 4);
        if (data == NULL) {
            fprintf(M702_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        vec->data = data;
        vec->size = num;
        vec->cap = num;
        for (n = num; n; n--) {
            *data++ = *(u32 *)value;
        }
    }
}

void fn_1_1368(M702_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M702_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}

void fn_1_1720(void)
{
    lbl_1_bss_18 = fn_1_75C(60);
    lbl_1_bss_1C = 0.27240694f;
    lbl_1_bss_20 = 500.0f;
    lbl_1_bss_24 = 180.0f;
    lbl_1_data_10[0] = 20.0f;
    lbl_1_data_10[1] = 40.0f;
    lbl_1_data_10[2] = 60.0f;
    lbl_1_data_10[3] = 80.0f;
}
