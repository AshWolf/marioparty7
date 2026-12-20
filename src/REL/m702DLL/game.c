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

/* ---- effect.cpp: sparks that fly out, fall and fade past a radius ---- */



extern void *lbl_1_data_C8[];
extern void *lbl_1_data_EC[];

s32 lbl_1_bss_28;
float lbl_1_bss_2C;
float lbl_1_bss_30;
float lbl_1_bss_34;
u8 lbl_1_bss_38;
M702_EFFECT *lbl_1_bss_3C;

static const HuVecF lbl_1_rodata_E0 = { 0.0f, 0.0f, 0.0f };

static const u32 lbl_1_rodata_128[] = { GX_VA_POS, GX_INDEX8, GX_VA_CLR0, GX_INDEX8, GX_VA_NULL, 0 };
static const GXVtxAttrFmtList lbl_1_rodata_140[] = {
    { GX_VA_POS, GX_POS_XYZ, GX_S16, 6 },
    { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0 },
    { GX_VA_NULL, 0, 0, 0 },
};
/* A star of 13 points in s16 with 6 fraction bits. */
static const s16 lbl_1_rodata_180[32] ATTRIBUTE_ALIGN(32) = {
    0x0000, 0x0000, 0x0000, 0x4000, 0x2037, 0x0037, 0x2000, 0x4000,
    0x0037, 0xE000, 0x20C9, 0x0000, 0xC000, 0xE0C9, 0x00C9, 0xE000,
    0xC000, 0x00C9, 0x2000, 0xE037, 0x0000, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
};
static const u8 lbl_1_rodata_1C0[32] ATTRIBUTE_ALIGN(32) = { 0, 0, 0, 0x0F };
static const u8 lbl_1_rodata_1E0[32] ATTRIBUTE_ALIGN(32) = {
    0xA0, 0x00, 0x0E, 0x00, 0x00, 0x01, 0x01, 0x02, 0x01, 0x03, 0x01, 0x04, 0x01, 0x05, 0x01, 0x06,
    0x01, 0x07, 0x01, 0x08, 0x01, 0x09, 0x01, 0x0A, 0x01, 0x0B, 0x01, 0x0C, 0x01, 0x01, 0x01, 0x00,
};

static const char lbl_1_data_10C[] = "Memory allocation failure";

s32 fn_1_17F8(M702_PARTICLE *p)
{
    HuVecF center;
    HuVecF diff;
    float dist;

    p->vel.y += 0.5 * lbl_1_bss_2C;
    p->vel.x *= fn_1_20BCC(0.8f, 1.2f);
    p->vel.y *= fn_1_20BCC(0.8f, 1.2f);
    p->vel.z *= fn_1_20BCC(0.8f, 1.2f);
    PSVECAdd(&p->vel, &p->pos, &p->pos);
    center = lbl_1_rodata_E0;
    center.y = lbl_1_bss_30 + lbl_1_bss_34;
    PSVECSubtract(&p->pos, &center, &diff);
    dist = PSVECMag(&diff);
    return dist > lbl_1_bss_30;
}

void fn_1_1958(M702_PARTICLE *p, Mtx view, Mtx inv)
{
    Mtx m;
    Mtx scale;
    float s = p->scale;

    PSMTXTransApply(inv, m, p->pos.x, p->pos.y, p->pos.z);
    PSMTXScale(scale, s, s, s);
    PSMTXConcat(m, scale, m);
    PSMTXConcat(view, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
}

M702_EFFECT *fn_1_19F4(M702_EFFECT *effect)
{
    M702_DLNODE *first;
    M702_DLNODE *last;
    M702_DLNODE *result;

    lbl_1_bss_3C = effect;
    fn_1_18D44(&effect->base, 5);
    fn_1_1B2D8(&effect->hook);
    effect->base.vtbl = lbl_1_data_EC;
    effect->hook.vtbl = lbl_1_data_EC + 4;
    effect->base.vtbl = lbl_1_data_C8;
    effect->hook.vtbl = lbl_1_data_C8 + 4;
    fn_1_27B8(&effect->list);
    fn_1_1D28C(&effect->hook.model, 2);
    fn_1_1D254(&effect->hook.model, 3);
    last = &effect->list.head;
    first = effect->list.head.next;
    fn_1_2498(&result, &effect->list, &first, &last);
    return effect;
}

M702_DLIST *fn_1_1AE0(M702_DLIST *list, s16 del)
{
    M702_DLNODE *first;
    M702_DLNODE *last;
    M702_DLNODE *result;

    if (list != NULL) {
        if (list != NULL && list != NULL) {
            last = &list->head;
            first = list->head.next;
            fn_1_2498(&result, list, &first, &last);
        }
        if (del > 0) {
            fn_1_F4B0(list);
        }
    }
    return list;
}

M702_DLIST *fn_1_1B78(M702_DLIST *list, s16 del)
{
    M702_DLNODE *first;
    M702_DLNODE *last;
    M702_DLNODE *result;

    if (list != NULL) {
        if (list != NULL) {
            last = &list->head;
            first = list->head.next;
            fn_1_2498(&result, list, &first, &last);
        }
        if (del > 0) {
            fn_1_F4B0(list);
        }
    }
    return list;
}

M702_EFFECT *fn_1_1C08(M702_EFFECT *effect, s16 del)
{
    M702_DLNODE *first;
    M702_DLNODE *last;
    M702_DLNODE *result;

    if (effect != NULL) {
        effect->base.vtbl = lbl_1_data_C8;
        effect->hook.vtbl = lbl_1_data_C8 + 4;
        if (&effect->list != NULL && &effect->list != NULL && &effect->list != NULL) {
            last = &effect->list.head;
            first = effect->list.head.next;
            fn_1_2498(&result, &effect->list, &first, &last);
        }
        if (effect != NULL) {
            effect->base.vtbl = lbl_1_data_EC;
            effect->hook.vtbl = lbl_1_data_EC + 4;
            fn_1_1B32C(&effect->hook, 0);
            fn_1_18E20(&effect->base, 0);
        }
        if (effect != NULL) {
            lbl_1_bss_3C = NULL;
        }
        if (del > 0) {
            fn_1_F4B0(effect);
        }
    }
    return effect;
}

void fn_1_1D24(Vec *pos, s32 count)
{
    M702_EFFECT *effect = lbl_1_bss_3C;
    M702_PARTICLE p;
    Mtx rot;
    HuVecF dir;
    M702_DLNODE *where;
    M702_DLNODE *result;
    float speed;
    s32 num;
    s32 i;

    if (effect == NULL) {
        return;
    }
    num = fn_1_20BCC(1.0f, count);
    for (i = 0; i < num; i++) {
        p.pos = *(HuVecF *)pos;
        p.scale = 100.0f * fn_1_20BCC(0.01f, 0.05f);
        dir.x = 1.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
        PSMTXRotRad(rot, 'y', fn_1_20B94(6.2831855f));
        PSMTXMultVecSR(rot, &dir, &dir);
        PSMTXRotRad(rot, 'x', fn_1_20B94(6.2831855f));
        PSMTXMultVecSR(rot, &dir, &dir);
        speed = fn_1_2940(fn_1_20BCC(0.5f, 1.0f));
        PSVECScale(&dir, &p.vel, speed);
        PSVECScale(&dir, &dir, 40.0f);
        PSVECAdd(&dir, &p.pos, &p.pos);
        where = &effect->list.head;
        fn_1_25FC(&result, &effect->list, &where, &p);
    }
}

void fn_1_1F68(M702_EFFECT *effect)
{
    M702_DLNODE *it;
    M702_DLNODE *result;
    M702_PARTICLE *p;
    HuVecF center;
    HuVecF diff;

    if (effect->list.size == 0) {
        return;
    }
    it = effect->list.head.next;
    while (it != &effect->list.head) {
        p = &((M702_PNODE *)it)->p;
        p->vel.y += 0.5 * lbl_1_bss_2C;
        p->vel.x *= fn_1_20BCC(0.8f, 1.2f);
        p->vel.y *= fn_1_20BCC(0.8f, 1.2f);
        p->vel.z *= fn_1_20BCC(0.8f, 1.2f);
        PSVECAdd(&p->vel, &p->pos, &p->pos);
        center = lbl_1_rodata_E0;
        center.y = lbl_1_bss_30 + lbl_1_bss_34;
        PSVECSubtract(&p->pos, &center, &diff);
        if (PSVECMag(&diff) > lbl_1_bss_30) {
            fn_1_2574(&result, &effect->list, &it);
            it = result;
        }
        else {
            it = it->next;
        }
    }
}

void fn_1_2150(M702_EFFECT *effect, Mtx view)
{
    Mtx inv;
    Mtx m;
    Mtx scale;
    M702_DLNODE *it;
    M702_PARTICLE *p;
    float s;

    if (effect->list.size == 0) {
        return;
    }
    fn_1_2270(effect);
    PSMTXTranspose(view, inv);
    for (it = effect->list.head.next; it != &effect->list.head; it = it->next) {
        p = &((M702_PNODE *)it)->p;
        s = p->scale;
        PSMTXTransApply(inv, m, p->pos.x, p->pos.y, p->pos.z);
        PSMTXScale(scale, s, s, s);
        PSMTXConcat(m, scale, m);
        PSMTXConcat(view, m, m);
        GXLoadPosMtxImm(m, GX_PNMTX0);
        fn_1_23E4(effect);
    }
}

void fn_1_2270(M702_EFFECT *effect)
{
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_ALWAYS, 0xFF);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)lbl_1_rodata_128);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)lbl_1_rodata_140);
    GXSetArray(GX_VA_POS, (void *)lbl_1_rodata_180, 3 * sizeof(s16));
    GXSetArray(GX_VA_CLR0, (void *)lbl_1_rodata_1C0, 2);
}

void fn_1_23E4(M702_EFFECT *effect)
{
    GXCallDisplayList((void *)lbl_1_rodata_1E0, 0x20);
}

M702_DLIST *fn_1_2410(M702_DLIST *list, s16 del)
{
    M702_DLNODE *first;
    M702_DLNODE *last;
    M702_DLNODE *result;

    if (list != NULL) {
        last = &list->head;
        first = list->head.next;
        fn_1_2498(&result, list, &first, &last);
        if (del > 0) {
            fn_1_F4B0(list);
        }
    }
    return list;
}

M702_DLNODE **fn_1_2498(M702_DLNODE **result, M702_DLIST *list, M702_DLNODE **first, M702_DLNODE **last)
{
    M702_DLNODE *tail;
    M702_DLNODE *head;
    M702_DLNODE *node;

    if (*first == *last) {
        *result = *last;
        return result;
    }
    tail = (*last)->prev;
    head = *first;
    head->prev->next = tail->next;
    tail->next->prev = head->prev;
    while (*first != *last) {
        node = *first;
        *first = node->next;
        fn_1_F4B0(node);
        list->size--;
    }
    *result = *last;
    return result;
}

M702_DLNODE **fn_1_2574(M702_DLNODE **result, M702_DLIST *list, M702_DLNODE **pos)
{
    M702_DLNODE *node = *pos;

    *pos = node->next;
    node->prev->next = node->next;
    node->next->prev = node->prev;
    fn_1_F4B0(node);
    list->size--;
    *result = *pos;
    return result;
}

M702_DLNODE **fn_1_25FC(M702_DLNODE **result, M702_DLIST *list, M702_DLNODE **pos, M702_PARTICLE *value)
{
    M702_PNODE *node;
    M702_DLNODE *at;

    node = fn_1_F3B0(sizeof(M702_PNODE));
    if (node == NULL) {
        fprintf(M702_STDERR, lbl_1_data_10C);
        fn_800F6464();
    }
    if (&node->p != NULL) {
        node->p = *value;
    }
    at = *pos;
    at->prev->next = &node->link;
    node->link.prev = at->prev;
    at->prev = &node->link;
    node->link.next = at;
    list->size++;
    *result = &node->link;
    return result;
}

M702_DLIST *fn_1_27B8(M702_DLIST *list)
{
    list->size = 0;
    list->head.next = &list->head;
    list->head.prev = &list->head;
    return list;
}

void fn_1_27EC(void)
{
    lbl_1_bss_28 = fn_1_75C(60);
    lbl_1_bss_2C = 0.27240694f;
    lbl_1_bss_30 = 500.0f;
    lbl_1_bss_34 = 180.0f;
}

M702_EFFECT *fn_1_2864(M702_EFFECT *effect, s16 del)
{
    if (effect != NULL) {
        effect->base.vtbl = lbl_1_data_EC;
        effect->hook.vtbl = lbl_1_data_EC + 4;
        fn_1_1B32C(&effect->hook, 0);
        fn_1_18E20(&effect->base, 0);
        if (del > 0) {
            fn_1_F4B0(effect);
        }
    }
    return effect;
}

void *fn_1_28E4(void *obj, s16 del)
{
    if (obj != NULL) {
        lbl_1_bss_3C = NULL;
        if (del > 0) {
            fn_1_F4B0(obj);
        }
    }
    return obj;
}

float fn_1_2940(float speed)
{
    float perSec = 100.0f * speed;
    return (1.0 / 60.0) * perSec;
}

M702_EFFECT *fn_1_2980(M702_HOOKOBJ *hook, s16 del)
{
    return fn_1_2864((M702_EFFECT *)((u8 *)hook - 0x10), del);
}

void fn_1_2988(M702_HOOKOBJ *hook, Mtx view)
{
    fn_1_2150((M702_EFFECT *)((u8 *)hook - 0x10), view);
}

M702_EFFECT *fn_1_2990(M702_HOOKOBJ *hook, s16 del)
{
    return fn_1_1C08((M702_EFFECT *)((u8 *)hook - 0x10), del);
}

void *lbl_1_data_C8[] = { NULL, NULL, fn_1_1C08, fn_1_1F68, NULL, NULL, fn_1_2990, fn_1_2988, fn_1_2150 };
void *lbl_1_data_EC[] = { NULL, NULL, fn_1_2864, NULL, NULL, NULL, fn_1_2980, NULL };

/* ---- game.cpp: the world, its factory and the minigame script ---- */


void fn_1_37EC(void);
void *fn_1_96F8(void *obj);
void fn_1_38CC(void);
void fn_1_391C(void);
void fn_1_3A30(void);
void fn_1_3A80(void);
s32 fn_1_3DD0(void);

extern void *lbl_1_data_128[];

M702_FACTORY *lbl_1_bss_44;
s32 lbl_1_bss_48;
s32 lbl_1_bss_4C;
s32 lbl_1_bss_50;
s32 lbl_1_bss_54;
float lbl_1_bss_58;
float lbl_1_bss_5C;
float lbl_1_bss_60;

M702_OWNER *fn_1_2998(M702_OWNER *owner, s16 del)
{
    if (owner != NULL) {
        if (owner->ptr != NULL) {
            fn_1_F4B0(owner->ptr);
        }
        if (del > 0) {
            fn_1_F4B0(owner);
        }
    }
    return owner;
}

M702_FACTORY *fn_1_2A30(M702_FACTORY *factory)
{
    lbl_1_bss_44 = factory;
    return factory;
}

M702_FACTORY *fn_1_2A40(M702_FACTORY *factory, s16 del)
{
    if (factory != NULL) {
        if (factory != NULL) {
            lbl_1_bss_44 = NULL;
        }
        if (del > 0) {
            fn_1_F4B0(factory);
        }
    }
    return factory;
}

void fn_1_2AA4(M702_FACTORY *factory)
{
    M702_GAMECAM *cam = fn_1_F3B0(0xA8);

    if (cam != NULL) {
        cam = fn_1_0(cam);
    }
}

void fn_1_2AE8(M702_FACTORY *factory)
{
    void *obj = fn_1_F3B0(0x28);

    if (obj != NULL) {
        obj = fn_1_3358(obj);
    }
}

void fn_1_2B2C(M702_FACTORY *factory)
{
    fn_1_37EC();
}

void fn_1_2B4C(M702_FACTORY *factory)
{
    void *obj = fn_1_F3B0(0x4C);

    if (obj != NULL) {
        obj = fn_1_96F8(obj);
    }
}

void fn_1_2B90(M702_FACTORY *factory)
{
    M702_EFFECT *effect = fn_1_F3B0(sizeof(M702_EFFECT));

    if (effect != NULL) {
        effect = fn_1_19F4(effect);
    }
}

M702_FACTORY *fn_1_2BD4(M702_FACTORY *factory, s16 del)
{
    if (factory != NULL) {
        lbl_1_bss_44 = NULL;
        if (del > 0) {
            fn_1_F4B0(factory);
        }
    }
    return factory;
}

M702_GAME *fn_1_2C30(M702_GAME *game)
{
    M702_WORLD *world;

    fn_1_1BDC0(&game->core);
    fn_1_21C80(&game->thread, 0x8000);
    game->core.vtbl = lbl_1_data_128;
    game->thread.vtbl = lbl_1_data_128 + 6;
    world = fn_1_F3B0(sizeof(M702_WORLD));
    if (world != NULL) {
        fn_1_18E8C(&world->man);
        fn_1_22328(&world->timer, 0);
        fn_1_2A30(&world->factory);
    }
    game->world = world;
    return game;
}

M702_GAME *fn_1_2CDC(M702_GAME *game, s16 del)
{
    M702_WORLD *world;

    if (game != NULL) {
        game->core.vtbl = lbl_1_data_128;
        game->thread.vtbl = lbl_1_data_128 + 6;
        if (&game->world != NULL) {
            world = game->world;
            if (world != NULL) {
                fn_1_2A40(&world->factory, -1);
                fn_1_223C0(&world->timer, -1);
                fn_1_18F9C(&world->man, -1);
                fn_1_F4B0(world);
            }
        }
        fn_1_21CFC(&game->thread, 0);
        fn_1_1BE44(&game->core, 0);
        if (del > 0) {
            fn_1_F4B0(game);
        }
    }
    return game;
}

void fn_1_2DA8(M702_GAME *game)
{
    M702_FACTORY *factory;

    fn_1_20AB8(OSGetTick());
    factory = &game->world->factory;
    fn_1_2AA4(factory);
    fn_1_2AE8(factory);
    fn_1_2B4C(factory);
    fn_1_2B90(factory);
    fn_1_2B2C(factory);
    fn_1_B38C(2, 0x30, 0x50, 1.2f);
}

void fn_1_2E34(M702_GAME *game)
{
    fn_1_21DA8(&game->thread, 0);
    fn_1_19450();
}

void fn_1_2E68(M702_GAME *game)
{
    M702_TIMER *timer;
    s32 stream;
    s32 i;

    fn_1_1C6DC();
    while (WipeStatGet()) {
        fn_1_21E2C(&game->thread, 0);
    }
    for (i = 0; i < fn_1_75C(3); i++) {
        fn_1_21E2C(&game->thread, 0);
    }
    fn_1_38CC();
    fn_1_244(lbl_1_bss_10, 4.0f);
    while (!fn_1_444(lbl_1_bss_10)) {
        fn_1_21E2C(&game->thread, 0);
    }
    stream = HuAudBGMPlay(60);
    fn_1_1C340();
    while (!fn_1_1C400()) {
        fn_1_21E2C(&game->thread, 0);
    }
    timer = &game->world->timer;
    fn_1_391C();
    fn_1_22414(timer, lbl_1_bss_54, 0, 0);
    fn_1_225BC(timer, 1);
    while (!fn_1_30A0(game)) {
        fn_1_21E2C(&game->thread, 0);
    }
    fn_1_22670(timer);
    fn_1_3A30();
    HuAudSStreamFadeOut(stream, 1000);
    fn_1_1C3A0();
    while (!fn_1_1C400()) {
        fn_1_21E2C(&game->thread, 0);
    }
    fn_1_2A0(lbl_1_bss_10, 2.0f);
    for (i = 0; i < fn_1_75C(2); i++) {
        fn_1_21E2C(&game->thread, 0);
    }
    fn_1_3A80();
    fn_1_1C47C();
    HuAudJinglePlay(fn_1_3DD0() < 4 ? 0x68 : 0x6A);
    for (i = 0; i < lbl_1_bss_50; i++) {
        fn_1_21E2C(&game->thread, 0);
    }
    fn_1_1C734();
    while (TRUE) {
        fn_1_21E2C(&game->thread, -1);
    }
}

u8 fn_1_30A0(M702_GAME *game)
{
    if (fn_1_3DD0() <= 1) {
        return TRUE;
    }
    return fn_1_22708(&game->world->timer);
}

void fn_1_30F0(M702_GAME *game) { }

M702_WORLD **fn_1_30F4(M702_WORLD **owner, s16 del)
{
    M702_WORLD *world;

    if (owner != NULL) {
        world = *owner;
        if (world != NULL) {
            fn_1_2A40(&world->factory, -1);
            fn_1_223C0(&world->timer, -1);
            fn_1_18F9C(&world->man, -1);
            fn_1_F4B0(world);
        }
        if (del > 0) {
            fn_1_F4B0(owner);
        }
    }
    return owner;
}

void fn_1_3180(void)
{
    lbl_1_bss_48 = 120;
    lbl_1_bss_4C = fn_1_3254(3.5);
    lbl_1_bss_50 = fn_1_3254(3.5);
    lbl_1_bss_54 = 3600;
    lbl_1_bss_58 = 0.27240694f;
    lbl_1_bss_5C = 500.0f;
    lbl_1_bss_60 = 180.0f;
}

double fn_1_3254(double sec)
{
    return 60.0 * sec;
}

void fn_1_3268(M702_THREAD *thread)
{
    fn_1_2E68((M702_GAME *)((u8 *)thread - 0x30));
}

M702_GAME *fn_1_3270(M702_THREAD *thread, s16 del)
{
    return fn_1_2CDC((M702_GAME *)((u8 *)thread - 0x30), del);
}

void fn_1_3278(void)
{
    M702_GAME *game = fn_1_F3B0(sizeof(M702_GAME));

    if (game != NULL) {
        game = fn_1_2C30(game);
    }
    fn_1_1BF4C(&game->core, 1, 0x2000);
}

void *lbl_1_data_128[] = { NULL, NULL, fn_1_2CDC, fn_1_2DA8, fn_1_2E34, fn_1_30F0, NULL, NULL, fn_1_3270, fn_1_3268, fn_1_2E68, NULL };

/* ---- sinit for a file with no code of its own ---- */

s32 lbl_1_bss_70;
s32 lbl_1_bss_74;
s32 lbl_1_bss_78;

void fn_1_32D8(void)
{
    lbl_1_bss_70 = fn_1_75C(2);
    lbl_1_bss_74 = fn_1_3254(3.5);
    lbl_1_bss_78 = fn_1_3254(3.5);
}

/* ---- stage.cpp: the stage models ---- */

void __construct_array(void *block, void *ctor, void *dtor, u32 size, u32 num);
void __destroy_arr(void *block, void *dtor, u32 size, u32 num);

extern void *lbl_1_data_158[];

M702_STAGE *lbl_1_bss_40;
s32 lbl_1_bss_80;
float lbl_1_bss_84;
float lbl_1_bss_88;
float lbl_1_bss_8C;

static void M702_ModelPtrReset(M702_MODEL **slot, M702_MODEL *model)
{
    M702_MODEL *old;

    if (*slot != model) {
        old = *slot;
        if (old != NULL) {
            if (old != NULL) {
                fn_1_1CE78(old, -1);
            }
            fn_1_F4B0(old);
        }
        *slot = model;
    }
}

M702_STAGE *fn_1_3358(M702_STAGE *stage)
{
    M702_MODEL *model;
    float speed;
    float frames;
    s32 i;

    lbl_1_bss_40 = stage;
    fn_1_18D44(&stage->base, 2);
    stage->base.vtbl = lbl_1_data_158;
    __construct_array(stage->model, fn_1_3700, fn_1_3684, sizeof(M702_MODEL *), 3);
    for (i = 0; i < 3; i++) {
        model = fn_1_F3B0(sizeof(M702_MODEL));
        if (model != NULL) {
            model = fn_1_1CA14(model, 0x510000 + i);
        }
        M702_ModelPtrReset(&stage->model[i], model);
    }
    for (i = 0; i < 3; i++) {
        fn_1_1D28C(stage->model[i], 2);
        fn_1_1D254(stage->model[i], 1);
    }
    fn_1_1CEC0(stage->model[1], 0x40000001);
    model = stage->model[0];
    frames = lbl_1_bss_80 + fn_1_75C(20);
    speed = fn_1_1DF80(model) / frames;
    fn_1_1E01C(model, speed, 0);
    fn_1_1D378(stage->model[2], 0);
    return stage;
}

M702_STAGE *fn_1_35EC(M702_STAGE *stage, s16 del)
{
    if (stage != NULL) {
        stage->base.vtbl = lbl_1_data_158;
        __destroy_arr(stage->model, fn_1_3684, sizeof(M702_MODEL *), 3);
        fn_1_18E20(&stage->base, 0);
        if (stage != NULL) {
            lbl_1_bss_40 = NULL;
        }
        if (del > 0) {
            fn_1_F4B0(stage);
        }
    }
    return stage;
}

void fn_1_3680(M702_STAGE *stage) { }

M702_MODEL **fn_1_3684(M702_MODEL **slot, s16 del)
{
    M702_MODEL *model;

    if (slot != NULL) {
        model = *slot;
        if (model != NULL) {
            if (model != NULL) {
                fn_1_1CE78(model, -1);
            }
            fn_1_F4B0(model);
        }
        if (del > 0) {
            fn_1_F4B0(slot);
        }
    }
    return slot;
}

M702_MODEL **fn_1_3700(M702_MODEL **slot)
{
    fn_1_372C(slot, NULL);
    return slot;
}

M702_MODEL **fn_1_372C(M702_MODEL **slot, M702_MODEL *model)
{
    *slot = model;
    return slot;
}

void *fn_1_3734(void *obj, s16 del)
{
    if (obj != NULL) {
        lbl_1_bss_40 = NULL;
        if (del > 0) {
            fn_1_F4B0(obj);
        }
    }
    return obj;
}

void fn_1_3790(void)
{
    lbl_1_bss_80 = 3600;
    lbl_1_bss_84 = 0.27240694f;
    lbl_1_bss_88 = 500.0f;
    lbl_1_bss_8C = 180.0f;
}

void *lbl_1_data_158[] = { NULL, NULL, fn_1_35EC, fn_1_3680 };
