#include "REL/m702DLL.h"
#include "REL/m702DLL_vec.h"

/* Forward declarations of game functions defined later in this file. */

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
    if (fn_1_3C00(&sphere.pos)) {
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
    { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA4, 0 },
    { GX_VA_NULL, 0, 0, 0 },
};
/* Spark vertices: s16 with 6 fraction bits. */
static const s16 lbl_1_rodata_180[32] ATTRIBUTE_ALIGN(32) = {
    0, 0, 16384, 8247, 55, 8192, 16384, 55, -8192, 8393, 0, -16384,
    -7991, 201, -8192, -16384, 201, 8192, -8137, 0, 0, 0, 0, 0,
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
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ONE);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 0xFF);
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

#ifdef __MWERKS__
asm M702_EFFECT *fn_1_2980(M702_HOOKOBJ *hook, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_2864
}
#else
M702_EFFECT *fn_1_2980(M702_HOOKOBJ *hook, s16 del)
{
    return fn_1_2864((M702_EFFECT *)((u8 *)hook - 0x10), del);
}
#endif

#ifdef __MWERKS__
asm void fn_1_2988(M702_HOOKOBJ *hook, Mtx view)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_2150
}
#else
void fn_1_2988(M702_HOOKOBJ *hook, Mtx view)
{
    fn_1_2150((M702_EFFECT *)((u8 *)hook - 0x10), view);
}
#endif

#ifdef __MWERKS__
asm M702_EFFECT *fn_1_2990(M702_HOOKOBJ *hook, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_1C08
}
#else
M702_EFFECT *fn_1_2990(M702_HOOKOBJ *hook, s16 del)
{
    return fn_1_1C08((M702_EFFECT *)((u8 *)hook - 0x10), del);
}
#endif

void *lbl_1_data_C8[] = { NULL, NULL, fn_1_1C08, fn_1_1F68, NULL, NULL, fn_1_2990, fn_1_2988, fn_1_2150 };
void *lbl_1_data_EC[] = { NULL, NULL, fn_1_2864, NULL, NULL, NULL, fn_1_2980, NULL };

/* ---- game.cpp: the world, its factory and the minigame script ---- */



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

#ifdef __MWERKS__
asm void fn_1_3268(M702_THREAD *thread)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_2E68
}
#else
void fn_1_3268(M702_THREAD *thread)
{
    fn_1_2E68((M702_GAME *)((u8 *)thread - 0x30));
}
#endif

#ifdef __MWERKS__
asm M702_GAME *fn_1_3270(M702_THREAD *thread, s16 del)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_2CDC
}
#else
M702_GAME *fn_1_3270(M702_THREAD *thread, s16 del)
{
    return fn_1_2CDC((M702_GAME *)((u8 *)thread - 0x30), del);
}
#endif

void ObjectSetup(void)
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

/* ---- player.cpp: the four players ---- */



extern void *lbl_1_data_2DC[];

HuVecF lbl_1_data_168[4] = { 0 };
HuVecF lbl_1_data_198[4] = { 0 };
HuVecF lbl_1_data_1C8[4] = { 0 };
HuVecF lbl_1_data_1F8 = { 0 };

M702_PTMF lbl_1_data_204 = { 0, -1, fn_1_4688 };
M702_PTMF lbl_1_data_210 = { 0, -1, fn_1_4BD4 };
M702_PTMF lbl_1_data_21C = { 0, -1, fn_1_4CF8 };
M702_PTMF lbl_1_data_228 = { 0, -1, fn_1_6020 };
M702_PTMF lbl_1_data_234 = { 0, -1, fn_1_6104 };
M702_PTMF lbl_1_data_240 = { 0, -1, fn_1_4684 };
M702_PTMF lbl_1_data_24C = { 0, -1, fn_1_475C };
M702_PTMF lbl_1_data_258 = { 0, -1, fn_1_4994 };
M702_PTMF lbl_1_data_264 = { 0, -1, fn_1_4684 };
M702_PTMF lbl_1_data_270 = { 0, -1, fn_1_4DC4 };
M702_PTMF lbl_1_data_27C = { 0, -1, fn_1_4CF8 };
M702_PTMF lbl_1_data_288 = { 0, -1, fn_1_5088 };
M702_PTMF lbl_1_data_294 = { 0, -1, fn_1_4CF8 };
M702_PTMF lbl_1_data_2A0 = { 0, -1, fn_1_5A4C };
M702_PTMF lbl_1_data_2AC = { 0, -1, fn_1_5C14 };
M702_PTMF lbl_1_data_2B8 = { 0, -1, fn_1_5CA4 };
M702_PTMF lbl_1_data_2C4 = { 0, -1, fn_1_61E8 };
M702_PTMF lbl_1_data_2D0 = { 0, -1, fn_1_4684 };

static const u32 lbl_1_rodata_278[8] = {
    0x00B00000, 0x00AA0020, 0x00AA0021, 0x00AA0077, 0x00AA0069, 0x00B0000E, 0x00B00015, 0x00AA0022,
};

s32 lbl_1_bss_90;
float lbl_1_bss_94; /* gravity */
float lbl_1_bss_98; /* arena radius */
float lbl_1_bss_9C; /* arena height */
s32 lbl_1_bss_A0;
s32 lbl_1_bss_A4;
s32 lbl_1_bss_A8;
M702_DTORLINK lbl_1_bss_AC;
M702_VECTOR lbl_1_bss_B8; /* vector<GPlayer *> */
s32 lbl_1_bss_C4; /* players still in */
float lbl_1_bss_C8; /* attack reach */
float lbl_1_bss_CC; /* run speed */
float lbl_1_bss_D0; /* knock-back speed */

#define M702_PLAYERS ((M702_GPLAYER **)lbl_1_bss_B8.data)
#define M702_CALLPTMF(ptmf, obj) ((void (*)(M702_GPLAYER *))(ptmf).func)(obj)
#define M702_CTRLCALL(ctrl, slot) ((void (*)(M702_CTRL *))(ctrl)->vtbl[slot])(ctrl)

void fn_1_37EC(void)
{
    HuVecF *pos = lbl_1_data_168;
    M702_GPLAYER *player;
    s32 i;

    lbl_1_bss_B8.size = 0;
    for (i = 0; i < 4; i++) {
        player = fn_1_F3B0(sizeof(M702_GPLAYER));
        if (player != NULL) {
            player = fn_1_3DE0(player, i, pos++);
        }
        fn_1_1368(&lbl_1_bss_B8, (u32 *)lbl_1_bss_B8.data + lbl_1_bss_B8.size, 1, (u32 *)&player);
    }
    CharEffectLayerSet(3);
    lbl_1_bss_C4 = lbl_1_bss_B8.size;
}

void fn_1_38CC(void)
{
    M702_PTMF state = lbl_1_data_204;
    fn_1_3CC0(&state);
}

void fn_1_391C(void)
{
    M702_GPLAYER *player;
    s32 num = lbl_1_bss_B8.size;
    s32 i;

    for (i = 0; i < num; i++) {
        player = M702_PLAYERS[i];
        player->active = FALSE;
        M702_CTRLCALL(player->ctrl, 3);
        player->state = lbl_1_data_210;
        player->next = lbl_1_data_21C;
    }
    fn_1_19708(0, fn_1_41CC);
}

void fn_1_3A30(void)
{
    M702_PTMF state = lbl_1_data_228;
    fn_1_3CC0(&state);
}

void fn_1_3A80(void)
{
    M702_PTMF state = lbl_1_data_234;
    fn_1_3CC0(&state);
}

/* Fills out with a sphere for each player still in. */
void fn_1_3AD0(M702_VECTOR *out)
{
    M702_GPLAYER *player;
    M702_SPHERE sphere;
    s32 num;
    s32 i;

    fn_1_69B0(out);
    num = lbl_1_bss_B8.size;
    for (i = 0; i < num; i++) {
        player = M702_PLAYERS[i];
        if (!player->out) {
            float radius = fn_1_20528(&player->player) / 3.0f;
            sphere.pos = player->sphere.pos;
            sphere.radius = radius;
            fn_1_6308(out, (M702_SPHERE *)out->data + out->size, 1, &sphere);
        }
    }
}

M702_GPLAYER *fn_1_3BC8(s32 no)
{
    return M702_PLAYERS[no];
}

/* The last player in: TRUE with its position when only one is left. */
BOOL fn_1_3C00(HuVecF *pos)
{
    M702_GPLAYER *player;
    s32 num;
    s32 i;

    if (lbl_1_bss_C4 != 1) {
        return FALSE;
    }
    num = lbl_1_bss_B8.size;
    for (i = 0; i < num; i++) {
        player = M702_PLAYERS[i];
        if (!player->out) {
            pos->x = player->sphere.pos.x;
            pos->y = player->sphere.pos.y;
            pos->z = player->sphere.pos.z;
            return TRUE;
        }
    }
    return FALSE;
}

/* for_each(players, mem_fun(state)) */
void fn_1_3CC0(M702_PTMF *state)
{
    M702_PTMF func = *state;
    M702_GPLAYER **it = M702_PLAYERS;
    M702_GPLAYER **end = M702_PLAYERS + lbl_1_bss_B8.size;

    for (; it != end; it++) {
        M702_CALLPTMF(func, *it);
    }
}

s32 fn_1_3DD0(void)
{
    return lbl_1_bss_C4;
}

M702_GPLAYER *fn_1_3DE0(M702_GPLAYER *player, s32 no, HuVecF *pos)
{
    M702_CTRL *ctrl;
    float radius;

    fn_1_1F5B4(&player->player, no, 4);
    fn_1_18D44(&player->base, 0);
    player->vtbl = lbl_1_data_2DC;
    player->base.vtbl = lbl_1_data_2DC + 2;
    player->state = lbl_1_data_240;
    player->next = lbl_1_rodata_8D8;
    player->hook = CharModelItemHookGet(fn_1_1F6E4(&player->player), 16, 0);
    player->out = FALSE;
    player->active = TRUE;
    radius = 0.5f * fn_1_20528(&player->player) + 10.0;
    player->sphere.pos = *pos;
    player->sphere.radius = radius;
    player->attack.pos = *pos;
    player->attack.radius = 0.0f;
    player->count = 0;
    fn_1_658(&player->lerp, 0.0f, 0);
    player->speed = 60.0f;
    player->turn = 240.0f;
    if (fn_1_1F71C(&player->player)) {
        ctrl = fn_1_F3B0(0x20);
        if (ctrl != NULL) {
            ctrl = fn_1_84C(ctrl, player);
        }
    }
    else {
        ctrl = fn_1_F3B0(8);
        if (ctrl != NULL) {
            ctrl->vtbl = lbl_1_data_50;
            ctrl->player = player;
            ctrl->vtbl = lbl_1_data_64;
        }
    }
    player->ctrl = ctrl;
    fn_1_1D28C(&player->player.chr.model, 2);
    fn_1_1D254(&player->player.chr.model, 2);
    fn_1_127CC(&player->player.chr, (u32 *)lbl_1_rodata_278, 8);
    player->vel.x = 0.0f;
    player->vel.y = 0.0f;
    player->vel.z = 0.0f;
    player->rot.x = 0.0f;
    player->rot.y = 0.0f;
    player->rot.z = 0.0f;
    fn_1_1CFE0(&player->player.chr.model, &player->sphere.pos);
    fn_1_1D070(&player->player.chr.model, &player->rot);
    fn_1_12884(&player->player.chr, 0xB00000, 0x40000001);
    return player;
}

M702_GPLAYER *fn_1_40D0(M702_GPLAYER *player, s16 del)
{
    M702_CTRL *ctrl;

    if (player != NULL) {
        player->vtbl = lbl_1_data_2DC;
        player->base.vtbl = lbl_1_data_2DC + 2;
        if (&player->ctrl != NULL) {
            ctrl = player->ctrl;
            if (ctrl != NULL) {
                ((M702_CTRL *(*)(M702_CTRL *, s16))ctrl->vtbl[2])(ctrl, 1);
            }
        }
        fn_1_18E20(&player->base, 0);
        fn_1_1F61C(&player->player, 0);
        if (del > 0) {
            fn_1_F4B0(player);
        }
    }
    return player;
}

void fn_1_418C(M702_GPLAYER *player)
{
    M702_CALLPTMF(player->state, player);
    fn_1_5FC8(player);
}

/* After event 0 objects update: push players apart, then test attacks, pair by pair. */
void fn_1_41CC(void)
{
    M702_VECTOR players;
    M702_PAIRFUNC func;
    M702_PAIRFUNC push;
    M702_PAIRFUNC hit;

    players.cap = 0;
    players.size = 0;
    players.data = NULL;
    fn_1_19990(0, &players);
    func = (M702_PAIRFUNC)fn_1_43AC;
    push = func;
    fn_1_70FC(&players, &push);
    func = (M702_PAIRFUNC)fn_1_445C;
    hit = func;
    fn_1_70FC(&players, &hit);
    if (players.data != NULL) {
        fn_1_F4B0(players.data);
    }
}

M702_VECTOR *fn_1_428C(M702_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        if (vec != NULL && vec != NULL && vec->data != NULL) {
            fn_1_F4B0(vec->data);
        }
        if (del > 0) {
            fn_1_F4B0(vec);
        }
    }
    return vec;
}

M702_VECTOR *fn_1_4320(M702_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        if (vec != NULL && vec->data != NULL) {
            fn_1_F4B0(vec->data);
        }
        if (del > 0) {
            fn_1_F4B0(vec);
        }
    }
    return vec;
}

static inline M702_GPLAYER *M702_ListenerPlayer(M702_LISTENER *base)
{
    return base != NULL ? (M702_GPLAYER *)((u8 *)base - 0x18) : NULL;
}

void fn_1_43AC(M702_LISTENER *a, M702_LISTENER *b)
{
    M702_GPLAYER *pa = M702_ListenerPlayer(a);
    M702_GPLAYER *pb = M702_ListenerPlayer(b);

    if (pa->out == pb->out) {
        fn_1_21734(&pa->sphere, &pb->sphere, 0.5f, 1.0f);
    }
}

void fn_1_445C(M702_LISTENER *a, M702_LISTENER *b)
{
    M702_GPLAYER *pa = M702_ListenerPlayer(a);
    M702_GPLAYER *pb = M702_ListenerPlayer(b);

    if (pa->out || pb->out) {
        return;
    }
    if (pa->attack.radius <= 0.0f && pb->attack.radius <= 0.0f) {
        return;
    }
    if (pa->attack.radius > 0.0f && fn_1_21734(&pa->attack, &pb->sphere, 0.0f, 1.0f)) {
        fn_1_1F764(&pa->player, 0, fn_1_3254(0.1));
        pb->sphere.pos.z = 0.0f;
        fn_1_4F0C(pb, &pa->sphere.pos);
    }
    if (pb->attack.radius > 0.0f && fn_1_21734(&pb->attack, &pa->sphere, 0.0f, 1.0f)) {
        fn_1_1F764(&pb->player, 0, fn_1_3254(0.1));
        pa->sphere.pos.z = 0.0f;
        fn_1_4F0C(pa, &pb->sphere.pos);
    }
}

void fn_1_4684(M702_GPLAYER *player) { }

/* Intro: walk in from the start position. */
void fn_1_4688(M702_GPLAYER *player)
{
    fn_1_69C(&player->lerp, 0.0f, 1.0f, fn_1_3254(0.5));
    fn_1_12954(&player->player.chr, 0xAA0020, 0.0f, fn_1_3254(0.5), 0x40000001);
    player->state = lbl_1_data_24C;
}

static inline void M702_VecLerp(HuVecF *out, HuVecF *a, HuVecF *b, float t)
{
    out->x = (1.0 - t) * a->x + t * b->x;
    out->y = (1.0 - t) * a->y + t * b->y;
    out->z = (1.0 - t) * a->z + t * b->z;
}

void fn_1_475C(M702_GPLAYER *player)
{
    s32 no = player->player.playerNo;
    HuVecF *from = &lbl_1_data_168[no];
    HuVecF *to = &lbl_1_data_198[no];
    float t = fn_1_578(&player->lerp);

    M702_VecLerp(&player->sphere.pos, from, to, t);
    if (player->lerp.cur > player->lerp.max) {
        fn_1_69C(&player->lerp, 0.0f, 1.0f, fn_1_75C(3));
        player->state = lbl_1_data_258;
    }
}

void fn_1_4994(M702_GPLAYER *player)
{
    s32 no = player->player.playerNo;
    HuVecF *from = &lbl_1_data_198[no];
    HuVecF *to = &lbl_1_data_1C8[no];
    float t = 0.5 * (1.0 - cos(M_PI * fn_1_578(&player->lerp)));

    M702_VecLerp(&player->sphere.pos, from, to, t);
    if (player->lerp.cur > player->lerp.max) {
        player->state = lbl_1_data_264;
    }
}

/* Play: run the action, move, and keep inside the arena. */
void fn_1_4BD4(M702_GPLAYER *player)
{
    HuVecF d;
    float max;
    float dist;

    if (fn_1_F268(&player->next)) {
        M702_CALLPTMF(player->next, player);
        if (player->out) {
            fn_1_594C(player);
            return;
        }
    }
    fn_1_5520(player);
    if (!player->active) {
        PSVECSubtract(&player->sphere.pos, &lbl_1_data_1F8, &d);
        max = lbl_1_bss_98 - 10.0;
        dist = PSVECMag(&d);
        if (dist > max) {
            PSVECScale(&d, &d, max / dist);
            PSVECAdd(&lbl_1_data_1F8, &d, &player->sphere.pos);
        }
    }
}

void fn_1_4CF8(M702_GPLAYER *player)
{
    M702_CTRLCALL(player->ctrl, 4);
}

/* Starts an attack. */
void fn_1_4D40(M702_GPLAYER *player)
{
    fn_1_12884(&player->player.chr, 0xAA0077, 0);
    fn_1_C010(2, 0x4F8, &player->sphere.pos);
    player->next = lbl_1_data_270;
}

void fn_1_4DC4(M702_GPLAYER *player)
{
    float half;
    float t;
    float reach;

    fn_1_1DD24(&player->player.chr.model, player->hook, &player->attack.pos);
    half = 0.5 * fn_1_12B28(&player->player.chr);
    t = fn_1_12ABC(&player->player.chr) / half;
    if (t <= 1.0) {
        reach = lbl_1_bss_C8 * t;
    }
    else {
        reach = 0.0f;
    }
    player->attack.radius = reach;
    if (fn_1_12B5C(&player->player.chr)) {
        player->attack.radius = 0.0f;
        M702_CTRLCALL(player->ctrl, 3);
        player->next = lbl_1_data_27C;
    }
}

/* Knocked back from pos. */
void fn_1_4F0C(M702_GPLAYER *player, HuVecF *pos)
{
    HuVecF dir;

    if (player->active) {
        return;
    }
    PSVECSubtract(pos, &player->sphere.pos, &dir);
    dir.z = 0.0f;
    PSVECNormalize(&dir, &dir);
    player->rot.x = -60.0f * dir.y;
    player->rot.y = 90.0f * dir.x;
    PSVECScale(&dir, &player->vel, -lbl_1_bss_D0);
    fn_1_12954(&player->player.chr, 0xAA0069, 0.0f, fn_1_3254(0.3), 0);
    player->active = TRUE;
    player->count = fn_1_3254(0.6);
    player->attack.radius = 0.0f;
    fn_1_1F764(&player->player, 2, 0x18);
    player->next = lbl_1_data_288;
}

void fn_1_5088(M702_GPLAYER *player)
{
    HuVecF d;
    BOOL done;

    fn_1_1D24(&player->sphere.pos, 3);
    PSVECSubtract(&lbl_1_data_1F8, &player->sphere.pos, &d);
    if (PSVECMag(&d) > lbl_1_bss_98) {
        lbl_1_bss_C4--;
        player->out = TRUE;
        return;
    }
    done = FALSE;
    if (player->count > 0 && --player->count == 0) {
        done = TRUE;
    }
    if (done) {
        player->active = FALSE;
        M702_CTRLCALL(player->ctrl, 3);
        player->next = lbl_1_data_294;
    }
}

/* Moves by the stick. */
void fn_1_51D4(M702_GPLAYER *player, float x, float y)
{
    HuVecF stick;
    HuVecF vel;
    float mag;

    stick.x = x;
    stick.y = y;
    stick.z = 0.0f;
    mag = PSVECMag(&stick);
    if (mag < 0.2) {
        if (fn_1_12BA0(&player->player.chr)) {
            fn_1_12954(&player->player.chr, 0xAA0020, 0.0f, fn_1_3254(0.4), 0x40000001);
        }
        return;
    }
    if (mag > 1.0) {
        mag = 1.0f;
        PSVECNormalize(&stick, &stick);
    }
    PSVECScale(&stick, &vel, lbl_1_bss_CC);
    player->vel.x = (1.0 - mag) * player->vel.x + mag * vel.x;
    player->vel.y = (1.0 - mag) * player->vel.y + mag * vel.y;
    player->vel.z = (1.0 - mag) * player->vel.z + mag * vel.z;
    player->rot.x += 0.2 * (mag * (-60.0f * stick.y - player->rot.x));
    player->rot.y += 0.2 * (mag * (90.0f * stick.x - player->rot.y));
    if (fn_1_12BA0(&player->player.chr)) {
        fn_1_12954(&player->player.chr, 0xAA0021, 0.0f, fn_1_3254(0.4), 0x40000001);
    }
}

static inline float M702_Approach0(float value, double step)
{
    double abs = fabs(value);
    double d = step < abs ? step : abs;
    float sign = value == 0.0f ? 0.0f : (value < 0.0f ? -1.0f : 1.0f);
    return value - sign * d;
}

void fn_1_5520(M702_GPLAYER *player)
{
    float speed;
    double step;
    double decel;

    player->vel.z = 0.0f;
    PSVECAdd(&player->vel, &player->sphere.pos, &player->sphere.pos);
    player->sphere.pos.z = 0.0f;
    speed = PSVECMag(&player->vel);
    if (speed > 0.0) {
        decel = fn_1_6F40(4.0) / fn_1_3254(1.5);
        decel = speed < decel ? speed : decel;
        PSVECScale(&player->vel, &player->vel, (speed - (float)decel) / speed);
    }
    step = fn_1_6F2C(9.0);
    player->rot.x = M702_Approach0(player->rot.x, step);
    player->rot.y = M702_Approach0(player->rot.y, step);
    player->rot.z = 0.0f;
    player->speed -= speed;
    if (player->speed <= 0.0f) {
        fn_1_1D24(&player->sphere.pos, 3);
        player->speed = 100.0f * fn_1_20BCC(0.4f, 0.8f);
    }
    player->turn -= speed;
    if (player->turn <= 0.0f) {
        player->turn = 100.0f * fn_1_20BCC(1.6f, 3.2f);
    }
}

/* Out of the ring: fall. */
void fn_1_594C(M702_GPLAYER *player)
{
    fn_1_12954(&player->player.chr, 0xB0000E, 0.0f, fn_1_3254(0.5), 0);
    player->vel.z = fn_1_2940(fn_1_20BCC(-0.2f, -2.0f));
    fn_1_C010(2, 0x4F7, &player->sphere.pos);
    player->next = lbl_1_rodata_8D8;
    player->state = lbl_1_data_2A0;
}

void fn_1_5A4C(M702_GPLAYER *player)
{
    float x;

    player->vel.y -= lbl_1_bss_94;
    PSVECAdd(&player->vel, &player->sphere.pos, &player->sphere.pos);
    x = player->sphere.pos.x;
    player->sphere.pos.x = x < -750.0f ? -750.0f : (x > 750.0f ? 750.0f : x);
    player->rot.x *= 0.9;
    if (player->sphere.pos.y <= 0.0f) {
        player->sphere.pos.y = 0.0f;
        player->vel.x = 0.0f;
        player->vel.y = 0.0f;
        player->vel.z = 0.0f;
        fn_1_1D254(&player->player.chr.model, 5);
        fn_1_12954(&player->player.chr, 0xB00015, 0.0f, fn_1_3254(0.4), 0x40000001);
        fn_1_1F764(&player->player, 1, 0x18);
        player->state = lbl_1_data_2AC;
    }
}

void fn_1_5C14(M702_GPLAYER *player)
{
    float x = player->sphere.pos.x;

    player->sphere.pos.x = x < -750.0f ? -750.0f : (x > 750.0f ? 750.0f : x);
    player->sphere.pos.y = 0.0f;
}

/* Game over: the players still in gather at the centre. */
void fn_1_5CA4(M702_GPLAYER *player)
{
    HuVecF target;
    HuVecF d;
    float dist;
    double step;

    if (lbl_1_bss_C4 < 4) {
        target = lbl_1_data_1F8;
        target.y += lbl_1_bss_98 * 0.5f;
        PSVECSubtract(&target, &player->sphere.pos, &d);
        dist = PSVECMag(&d);
        if (dist > 100.0) {
            PSVECScale(&d, &player->vel, fn_1_6F40(0.1) / dist);
            PSVECAdd(&player->vel, &player->sphere.pos, &player->sphere.pos);
        }
    }
    step = fn_1_6F2C(45.0);
    player->rot.x = M702_Approach0(player->rot.x, step);
    player->rot.y = M702_Approach0(player->rot.y, step);
}

void fn_1_5FC8(M702_GPLAYER *player)
{
    fn_1_1CFE0(&player->player.chr.model, &player->sphere.pos);
    fn_1_1D070(&player->player.chr.model, &player->rot);
    fn_1_D060(2, fn_1_1F6E4(&player->player), &player->sphere.pos);
}

/* Time up. */
void fn_1_6020(M702_GPLAYER *player)
{
    if (player->out) {
        return;
    }
    if (lbl_1_bss_C4 < 4) {
        fn_1_1C258(player->player.playerNo);
    }
    player->attack.radius = 0.0f;
    fn_1_12954(&player->player.chr, 0xAA0020, 0.0f, fn_1_3254(0.4), 0x40000001);
    player->state = lbl_1_data_2B8;
}

/* Win pose. */
void fn_1_6104(M702_GPLAYER *player)
{
    if (player->out || lbl_1_bss_C4 >= 4) {
        return;
    }
    fn_1_1D24(&player->sphere.pos, 12);
    fn_1_12954(&player->player.chr, 0xAA0022, 0.0f, fn_1_3254(0.2), 0);
    fn_1_1E01C(&player->player.chr.model, 1.25f, 1);
    player->state = lbl_1_data_2C4;
}

void fn_1_61E8(M702_GPLAYER *player)
{
    if (fn_1_1E1C4(&player->player.chr.model)) {
        fn_1_1DE1C(&player->player.chr.model, 35.0f, 75.0f);
        fn_1_1CEC0(&player->player.chr.model, 0x40000001);
        player->state = lbl_1_data_2D0;
    }
}

M702_CTRL **fn_1_628C(M702_CTRL **owner, s16 del)
{
    M702_CTRL *ctrl;

    if (owner != NULL) {
        ctrl = *owner;
        if (ctrl != NULL) {
            ((M702_CTRL *(*)(M702_CTRL *, s16))ctrl->vtbl[2])(ctrl, 1);
        }
        if (del > 0) {
            fn_1_F4B0(owner);
        }
    }
    return owner;
}

/* vector<sphere>::insert(pos, num, value) */
void fn_1_6308(M702_VECTOR *vec, M702_SPHERE *pos, u32 num, M702_SPHERE *value)
{
    M702_VectorInsert(vec, pos, num, value, sizeof(M702_SPHERE), 0x0FFFFFFF);
}

void fn_1_69B0(M702_VECTOR *vec)
{
    vec->size = 0;
}

M702_VECTOR *fn_1_6A0C(M702_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        vec->size = 0;
        if (vec->data != NULL) {
            fn_1_F4B0(vec->data);
        }
        if (del > 0) {
            fn_1_F4B0(vec);
        }
    }
    return vec;
}

void fn_1_6AB0(void)
{
    float top;

    lbl_1_bss_90 = 3600;
    lbl_1_bss_94 = 0.27240694f;
    lbl_1_bss_98 = 500.0f;
    lbl_1_bss_9C = 180.0f;
    lbl_1_bss_A0 = 120;
    lbl_1_bss_A4 = 210;
    lbl_1_bss_A8 = 210;
    lbl_1_bss_B8.cap = 0;
    lbl_1_bss_B8.size = 0;
    lbl_1_bss_B8.data = NULL;
    fn_1_F1E0(&lbl_1_bss_B8, (void (*)(void *, s32))fn_1_6FCC, &lbl_1_bss_AC);
    lbl_1_bss_C8 = 80.0f;
    lbl_1_bss_CC = fn_1_6F74(4);
    lbl_1_bss_D0 = fn_1_6F74(4);
    lbl_1_data_168[0].x = -210.0f;
    lbl_1_data_168[1].x = -70.0f;
    lbl_1_data_168[2].x = 70.0f;
    lbl_1_data_168[3].x = 210.0f;
    lbl_1_data_198[0].x = -170.0f;
    lbl_1_data_198[0].y = 120.0f;
    lbl_1_data_198[0].z = 0.0f;
    lbl_1_data_198[1].x = -50.0f;
    lbl_1_data_198[1].y = 100.0f;
    lbl_1_data_198[1].z = -50.0f;
    lbl_1_data_198[2].x = 50.0f;
    lbl_1_data_198[2].y = 100.0f;
    lbl_1_data_198[2].z = 50.0f;
    lbl_1_data_198[3].x = 170.0f;
    lbl_1_data_198[3].y = 120.0f;
    lbl_1_data_198[3].z = 0.0f;
    lbl_1_data_1C8[0].x = -150.0f;
    lbl_1_data_1C8[0].y = lbl_1_bss_98 + lbl_1_bss_9C + 150.0;
    lbl_1_data_1C8[1].x = 150.0f;
    lbl_1_data_1C8[1].y = lbl_1_bss_98 + lbl_1_bss_9C + 150.0;
    lbl_1_data_1C8[2].x = -150.0f;
    lbl_1_data_1C8[2].y = lbl_1_bss_98 + lbl_1_bss_9C - 150.0;
    lbl_1_data_1C8[3].x = 150.0f;
    lbl_1_data_1C8[3].y = lbl_1_bss_98 + lbl_1_bss_9C - 150.0;
    lbl_1_data_1F8.y = lbl_1_bss_98 + lbl_1_bss_9C;
}

double fn_1_6F2C(double perSec)
{
    return (1.0 / 60.0) * perSec;
}

double fn_1_6F40(double perSec)
{
    double v = 100.0 * perSec;
    return (1.0 / 60.0) * v;
}

s32 fn_1_6F74(s32 perSec)
{
    return (1.0 / 60.0) * (perSec * 100);
}

M702_VECTOR *fn_1_6FCC(M702_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        if (vec != NULL && vec != NULL && vec->data != NULL) {
            fn_1_F4B0(vec->data);
        }
        if (del > 0) {
            fn_1_F4B0(vec);
        }
    }
    return vec;
}

M702_VECTOR *fn_1_7060(M702_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        if (vec != NULL && vec->data != NULL) {
            fn_1_F4B0(vec->data);
        }
        if (del > 0) {
            fn_1_F4B0(vec);
        }
    }
    return vec;
}

#ifdef __MWERKS__
asm void fn_1_70EC(M702_LISTENER *base)
{
    nofralloc
    subi r3, r3, 0x18
    b fn_1_418C
}
#else
void fn_1_70EC(M702_LISTENER *base)
{
    fn_1_418C((M702_GPLAYER *)((u8 *)base - 0x18));
}
#endif

#ifdef __MWERKS__
asm M702_GPLAYER *fn_1_70F4(M702_LISTENER *base, s16 del)
{
    nofralloc
    subi r3, r3, 0x18
    b fn_1_40D0
}
#else
M702_GPLAYER *fn_1_70F4(M702_LISTENER *base, s16 del)
{
    return fn_1_40D0((M702_GPLAYER *)((u8 *)base - 0x18), del);
}
#endif

/* Calls func on every pair of elements (i < j). */
void fn_1_70FC(M702_VECTOR *vec, M702_PAIRFUNC *func)
{
    void **it = (void **)vec->data;
    void **end = (void **)vec->data + vec->size;
    void **last = end - 1;
    void **a;
    void **b;

    while (it != last) {
        a = it++;
        for (b = it; b != end;) {
            void *other = *b++;
            (*func)(*a, other);
        }
    }
}

void *lbl_1_data_2DC[] = { NULL, NULL, NULL, NULL, fn_1_70F4, fn_1_70EC, fn_1_40D0, fn_1_418C };

/* ---- bubble.cpp: the bubble field around a rising blob ---- */

extern void *lbl_1_data_378[];


s32 lbl_1_bss_D8;
float lbl_1_bss_DC; /* gravity, also the bubbles' speed toward the blob */
float lbl_1_bss_E0; /* blob start depth */
float lbl_1_bss_E4; /* blob rise */
float lbl_1_bss_E8; /* bubble radius */
float lbl_1_bss_EC; /* blob radius */
float lbl_1_bss_F0; /* bubble scale */
float lbl_1_bss_F4; /* bubble depth range */

u8 lbl_1_data_338 = 0;

M702_PTMF lbl_1_data_33C = { 0, -1, fn_1_7260 };
M702_PTMF lbl_1_data_348 = { 0, -1, fn_1_7350 };

static const u32 lbl_1_rodata_494[] = { GX_VA_POS, GX_INDEX8, GX_VA_CLR0, GX_INDEX8, GX_VA_NULL, 0 };
static const GXVtxAttrFmtList lbl_1_rodata_4AC[] = {
    { GX_VA_POS, GX_POS_XYZ, GX_S16, 6 },
    { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA4, 0 },
    { GX_VA_NULL, 0, 0, 0 },
};
static const GXVtxAttrFmtList lbl_1_rodata_560[] = {
    { GX_VA_POS, GX_POS_XYZ, GX_S16, 6 },
    { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0 },
    { GX_VA_NULL, 0, 0, 0 },
};
static const s16 lbl_1_rodata_4E0[32] ATTRIBUTE_ALIGN(32) = {
    0, 0, 16384, 8247, 55, 8192, 16384, 55, -8192, 8393, 0, -16384,
    -7991, 201, -8192, -16384, 201, 8192, -8137, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
};
static const u8 lbl_1_rodata_520[32] ATTRIBUTE_ALIGN(32) = {
    0x00, 0x0F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static const u8 lbl_1_rodata_540[32] ATTRIBUTE_ALIGN(32) = {
    0xA0, 0x00, 0x0E, 0x00, 0x00, 0x01, 0x01, 0x02, 0x01, 0x03, 0x01, 0x04, 0x01, 0x05, 0x01, 0x06,
    0x01, 0x07, 0x01, 0x08, 0x01, 0x09, 0x01, 0x0A, 0x01, 0x0B, 0x01, 0x0C, 0x01, 0x01, 0x01, 0x00,
};
static const s16 lbl_1_rodata_5A0[64] ATTRIBUTE_ALIGN(32) = {
    0, 0, 16384, 2879, 22, 15360, 8247, 41, 12544, 12585, 55, 8192,
    15382, 63, 2816, 16384, 63, -2816, 15594, 55, -8192, 12759, 41, -12544,
    8393, 22, -15360, 3009, 0, -16384, -2623, 234, -15360, -7991, 215, -12544,
    -12329, 201, -8192, -15126, 193, -2816, -16384, 193, 2816, -15338, 201, 8192,
    -12503, 215, 12544, -8137, 234, 15360, -2753, 0, 0, 0, 0, 0,
    0, 0, 0, 0,
};
static const u8 lbl_1_rodata_620[128] ATTRIBUTE_ALIGN(32) = {
    0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2C, 0x00, 0x00, 0x00, 0x57, 0x00, 0x00,
    0x00, 0x80, 0x00, 0x00, 0x00, 0xA4, 0x00, 0x00, 0x00, 0xC3, 0x00, 0x00, 0x00, 0xDD, 0x00, 0x00,
    0x00, 0xF0, 0x00, 0x00, 0x00, 0xFB, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x2C, 0xFB, 0x00, 0x00,
    0x57, 0xF0, 0x00, 0x00, 0x80, 0xDD, 0x00, 0x00, 0xA4, 0xC3, 0x00, 0x00, 0xC3, 0xA4, 0x00, 0x00,
    0xDD, 0x80, 0x00, 0x00, 0xF0, 0x57, 0x00, 0x00, 0xFB, 0x2C, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,
    0xFB, 0x00, 0x00, 0x00, 0xF0, 0x00, 0x00, 0x00, 0xDD, 0x00, 0x00, 0x00, 0xC3, 0x00, 0x00, 0x00,
    0xA4, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x57, 0x00, 0x00, 0x00, 0x2C, 0x00, 0x00, 0x00,
    0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static const u8 lbl_1_rodata_6A0[64] ATTRIBUTE_ALIGN(32) = {
    0xA0, 0x00, 0x1D, 0x00, 0x00, 0x0A, 0x01, 0x0B, 0x02, 0x0C, 0x03, 0x0D, 0x04, 0x0E, 0x05, 0x0F,
    0x06, 0x10, 0x07, 0x11, 0x08, 0x12, 0x09, 0x13, 0x0A, 0x14, 0x0B, 0x15, 0x0C, 0x16, 0x0D, 0x17,
    0x0E, 0x18, 0x0F, 0x19, 0x10, 0x1A, 0x11, 0x1B, 0x12, 0x1C, 0x13, 0x1D, 0x14, 0x1E, 0x15, 0x1F,
    0x16, 0x20, 0x17, 0x21, 0x18, 0x22, 0x19, 0x23, 0x1A, 0x24, 0x1B, 0x01, 0x01, 0x00, 0x00, 0x00,
};
static const u8 lbl_1_rodata_6E0[64] ATTRIBUTE_ALIGN(32) = {
    0xA0, 0x00, 0x1D, 0x00, 0x00, 0x1C, 0x01, 0x1D, 0x02, 0x1E, 0x03, 0x1F, 0x04, 0x20, 0x05, 0x21,
    0x06, 0x22, 0x07, 0x23, 0x08, 0x24, 0x09, 0x01, 0x0A, 0x02, 0x0B, 0x03, 0x0C, 0x04, 0x0D, 0x05,
    0x0E, 0x06, 0x0F, 0x07, 0x10, 0x08, 0x11, 0x09, 0x12, 0x0A, 0x13, 0x0B, 0x14, 0x0C, 0x15, 0x0D,
    0x16, 0x0E, 0x17, 0x0F, 0x18, 0x10, 0x19, 0x11, 0x1A, 0x12, 0x1B, 0x13, 0x01, 0x00, 0x00, 0x00,
};
static const u8 lbl_1_rodata_720[96] ATTRIBUTE_ALIGN(32) = {
    0xA0, 0x00, 0x26, 0x00, 0x1C, 0x01, 0x1C, 0x02, 0x1C, 0x03, 0x1C, 0x04, 0x1C, 0x05, 0x1C, 0x06,
    0x1C, 0x07, 0x1C, 0x08, 0x1C, 0x09, 0x1C, 0x0A, 0x1C, 0x0B, 0x1C, 0x0C, 0x1C, 0x0D, 0x1C, 0x0E,
    0x1C, 0x0F, 0x1C, 0x10, 0x1C, 0x11, 0x1C, 0x12, 0x1C, 0x13, 0x1C, 0x14, 0x1C, 0x15, 0x1C, 0x16,
    0x1C, 0x17, 0x1C, 0x18, 0x1C, 0x19, 0x1C, 0x1A, 0x1C, 0x1B, 0x1C, 0x1C, 0x1C, 0x1D, 0x1C, 0x1E,
    0x1C, 0x1F, 0x1C, 0x20, 0x1C, 0x21, 0x1C, 0x22, 0x1C, 0x23, 0x1C, 0x24, 0x1C, 0x01, 0x1C, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static const u8 lbl_1_rodata_780[96] ATTRIBUTE_ALIGN(32) = {
    0xA0, 0x00, 0x26, 0x00, 0x1C, 0x01, 0x00, 0x02, 0x00, 0x03, 0x00, 0x04, 0x00, 0x05, 0x00, 0x06,
    0x00, 0x07, 0x00, 0x08, 0x00, 0x09, 0x00, 0x0A, 0x00, 0x0B, 0x00, 0x0C, 0x00, 0x0D, 0x00, 0x0E,
    0x00, 0x0F, 0x00, 0x10, 0x00, 0x11, 0x00, 0x12, 0x00, 0x13, 0x00, 0x14, 0x00, 0x15, 0x00, 0x16,
    0x00, 0x17, 0x00, 0x18, 0x00, 0x19, 0x00, 0x1A, 0x00, 0x1B, 0x00, 0x1C, 0x00, 0x1D, 0x00, 0x1E,
    0x00, 0x1F, 0x00, 0x20, 0x00, 0x21, 0x00, 0x22, 0x00, 0x23, 0x00, 0x24, 0x00, 0x01, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};


M702_BUBBLE *fn_1_71A4(M702_BUBBLE *bubble, HuVecF *pos)
{
    bubble->sphere.pos = *pos;
    bubble->sphere.radius = lbl_1_bss_E8;
    bubble->prev = bubble->sphere.pos;
    bubble->phase = fn_1_20B94(6.2831855f);
    bubble->vel.x = 0.0f;
    bubble->vel.y = 0.0f;
    bubble->vel.z = 0.0f;
    return bubble;
}

/* Drifts, then moves toward target at most lbl_1_bss_DC. */
void fn_1_7260(M702_BUBBLE *bubble, HuVecF *target)
{
    HuVecF d;
    float dist;

    PSVECAdd(&bubble->vel, &bubble->sphere.pos, &bubble->sphere.pos);
    PSVECSubtract(target, &bubble->sphere.pos, &d);
    dist = PSVECMag(&d);
    if (dist < lbl_1_bss_DC) {
        bubble->sphere.pos.x = target->x;
        bubble->sphere.pos.y = target->y;
        bubble->sphere.pos.z = target->z;
    }
    else {
        PSVECScale(&d, &d, lbl_1_bss_DC / dist);
        PSVECAdd(&d, &bubble->sphere.pos, &bubble->sphere.pos);
    }
}

/* Keeps the bubble above the floor and near the blob's depth, and wobbles its size. */
void fn_1_7350(M702_BUBBLE *bubble, HuVecF *center)
{
    float y = bubble->sphere.pos.y;
    float zmax;
    float zmin;
    float z;
    float wobble;

    bubble->sphere.pos.y = y > lbl_1_bss_E8 ? y : lbl_1_bss_E8;
    zmax = center->z + lbl_1_bss_F4;
    zmin = center->z - lbl_1_bss_F4;
    z = bubble->sphere.pos.z;
    bubble->sphere.pos.z = z < zmin ? zmin : (z > zmax ? zmax : z);
    PSVECSubtract(&bubble->sphere.pos, &bubble->prev, &bubble->vel);
    PSVECScale(&bubble->vel, &bubble->vel, 0.99f);
    bubble->prev.x = bubble->sphere.pos.x;
    bubble->prev.y = bubble->sphere.pos.y;
    bubble->prev.z = bubble->sphere.pos.z;
    bubble->phase += 6.283185307179586 / fn_1_75C(5);
    wobble = 1.0 + 0.1 * sin(bubble->phase);
    bubble->sphere.radius = lbl_1_bss_F0 * (wobble * lbl_1_bss_E8);
}

void fn_1_758C(M702_BUBBLE *bubble, Mtx view, Mtx inv)
{
    Mtx m;
    Mtx scale;
    float s = 2.1f * bubble->sphere.radius;

    PSMTXTransApply(inv, m, bubble->sphere.pos.x, bubble->sphere.pos.y, bubble->sphere.pos.z);
    PSMTXScale(scale, s, s, s);
    PSMTXConcat(m, scale, m);
    PSMTXConcat(view, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
}

static inline float M702_Max0(float v)
{
    return v > 0.0f ? v : 0.0f;
}

/* The bubble's light from the blob: neg gets the -x and -y parts, pos the +x and +y parts. */
static inline void M702_BubbleLight(M702_BUBBLE *bubble, Mtx view, M702_SPHERE *light, u8 *neg, u8 *pos)
{
    HuVecF d;
    float near;
    float range;
    float dist;
    float t;
    float level;

    PSVECSubtract(&bubble->sphere.pos, &light->pos, &d);
    near = bubble->sphere.radius + light->radius;
    range = 4.0f * bubble->sphere.radius;
    dist = PSVECMag(&d);
    if ((dist - near) / range < 0.0f) {
        t = 0.0f;
    }
    else if ((dist - near) / range > 1.0f) {
        t = 1.0f;
    }
    else {
        t = (dist - near) / range;
    }
    level = (s32)((1.0 - t) * 16.0 + t * 48.0);
    PSVECNormalize(&d, &d);
    PSMTXMultVecSR(view, &d, &d);
    neg[0] = level * M702_Max0(-d.x);
    neg[1] = level * M702_Max0(-d.y);
    pos[0] = level * M702_Max0(d.x);
    pos[1] = level * M702_Max0(d.y);
}

void fn_1_7648(M702_BUBBLE *bubble, Mtx view, M702_SPHERE *light, u8 *neg, u8 *pos)
{
    M702_BubbleLight(bubble, view, light, neg, pos);
}

static inline void M702_TexBufInit(M702_TEXBUF *tex, u32 size, GXTexFmt fmt)
{
    tex->buf.cap = 0;
    tex->buf.size = 0;
    tex->buf.data = NULL;
    fn_1_A474(&tex->buf, size, &lbl_1_data_338);
    GXInitTexObj(&tex->tex, tex->buf.data, 320, 240, fmt, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&tex->tex, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
}

M702_BUBBLES *fn_1_79E8(M702_BUBBLES *obj)
{
    M702_BUBBLE *bubble;
    HuVecF pos;
    s32 i;

    fn_1_18D44(&obj->base, 3);
    fn_1_1B2D8(&obj->hook);
    obj->base.vtbl = lbl_1_data_EC;
    obj->hook.vtbl = lbl_1_data_EC + 4;
    obj->base.vtbl = lbl_1_data_378;
    obj->hook.vtbl = lbl_1_data_378 + 4;
    obj->state = 0;
    fn_1_658(&obj->lerp, 0.0f, 0);
    obj->wait = fn_1_75C(3);
    obj->se = -1;
    obj->bubbles.cap = 0;
    obj->bubbles.size = 0;
    obj->bubbles.data = NULL;
    M702_TexBufInit(&obj->color, GXGetTexBufferSize(320, 240, GX_TF_IA8, GX_FALSE, 0), GX_TF_IA8);
    M702_TexBufInit(&obj->alpha, GXGetTexBufferSize(320, 240, GX_TF_I8, GX_FALSE, 0), GX_TF_I8);
    fn_1_1D28C(&obj->hook.model, 1);
    fn_1_1D254(&obj->hook.model, 0);
    obj->blob.pos.x = 0.0f;
    obj->blob.pos.y = -lbl_1_bss_E0;
    obj->blob.pos.z = 0.0f;
    obj->blob.radius = 0.0f;
    lbl_1_bss_F0 = 2.0f;
    lbl_1_bss_F4 = lbl_1_bss_E0;
    fn_1_A56C(&obj->bubbles, 720);
    for (i = 0; i < 720; i++) {
        pos.z = 100.0f * fn_1_20BCC(-1.0f, 1.0f);
        pos.y = 100.0 * (10.0 + (20.0 * i) / 720.0);
        pos.x = 100.0f * fn_1_20BCC(-8.0f, 8.0f);
        bubble = fn_1_F3B0(sizeof(M702_BUBBLE));
        if (bubble != NULL) {
            bubble = fn_1_71A4(bubble, &pos);
        }
        fn_1_1368(&obj->bubbles, (u32 *)obj->bubbles.data + obj->bubbles.size, 1, (u32 *)&bubble);
    }
    return obj;
}

M702_VECTOR *fn_1_7FAC(M702_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        if (vec != NULL && vec != NULL && vec != NULL && vec->data != NULL) {
            fn_1_F4B0(vec->data);
        }
        if (del > 0) {
            fn_1_F4B0(vec);
        }
    }
    return vec;
}

M702_VECTOR *fn_1_8048(M702_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        if (vec != NULL && vec != NULL && vec->data != NULL) {
            fn_1_F4B0(vec->data);
        }
        if (del > 0) {
            fn_1_F4B0(vec);
        }
    }
    return vec;
}

M702_VECTOR *fn_1_80DC(M702_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        if (vec != NULL && vec->data != NULL) {
            fn_1_F4B0(vec->data);
        }
        if (del > 0) {
            fn_1_F4B0(vec);
        }
    }
    return vec;
}

void fn_1_8168(M702_BUBBLES *obj)
{
    M702_BUBBLE **it;
    M702_BUBBLE **end;
    M702_PTMF func;

    fn_1_8410(obj);
    func = lbl_1_data_33C;
    end = (M702_BUBBLE **)obj->bubbles.data + obj->bubbles.size;
    for (it = (M702_BUBBLE **)obj->bubbles.data; it != end; it++) {
        ((void (*)(M702_BUBBLE *, HuVecF *))func.func)(*it, &obj->blob.pos);
    }
    fn_1_8818(obj);
    func = lbl_1_data_348;
    end = (M702_BUBBLE **)obj->bubbles.data + obj->bubbles.size;
    for (it = (M702_BUBBLE **)obj->bubbles.data; it != end; it++) {
        ((void (*)(M702_BUBBLE *, HuVecF *))func.func)(*it, &obj->blob.pos);
    }
}

void fn_1_8410(M702_BUBBLES *obj)
{
    BOOL done;
    float t;
    float from;
    float to;
    float s;
    float level;
    float ratio;
    float t4;

    switch (obj->state) {
        case 0:
            obj->se = fn_1_B30C(0x4F5);
            obj->state = 1;
            break;
        case 1:
            done = FALSE;
            if (obj->wait > 0 && --obj->wait == 0) {
                done = TRUE;
            }
            if (done) {
                fn_1_69C(&obj->lerp, 0.0f, 1.0f, fn_1_75C(4));
                obj->state = 2;
                fn_1_B334(obj->se);
                obj->se = -1;
            }
            break;
        case 2:
            fn_1_578(&obj->lerp);
            t = obj->lerp.value;
            from = -lbl_1_bss_E0;
            to = lbl_1_bss_E0 + lbl_1_bss_E4;
            s = 0.5 * (1.0 - cos(M_PI * t));
            level = (1.0 - s) * from + s * to;
            ratio = (level > 0.0f ? level : 0.0f) / to;
            if (obj->blob.pos.y <= 0.0f && level > 0.0f) {
                obj->se = fn_1_B30C(0x4F6);
            }
            obj->blob.pos.y = level;
            obj->blob.radius = (1.0 - ratio) * 0.0 + ratio * lbl_1_bss_EC;
            lbl_1_bss_F0 = (1.0 - t) * 2.0 + t * 1.0;
            t4 = (t * t) * (t * t);
            lbl_1_bss_F4 = (1.0 - t4) * lbl_1_bss_E0 + t4 * 60.000003814697266;
            if (obj->lerp.cur > obj->lerp.max) {
                fn_1_B334(obj->se);
                obj->se = -1;
                obj->state = 3;
            }
            break;
        case 3:
        case 4:
            break;
    }
}

/* Pushes overlapping bubbles apart (sweep along x), then out of the players and the blob. */
void fn_1_8818(M702_BUBBLES *obj)
{
    M702_BUBBLE **it;
    M702_BUBBLE **jt;
    M702_BUBBLE **end;
    M702_BUBBLE *a;
    M702_BUBBLE *b;
    M702_VECTOR players;
    u32 i;

    fn_1_A950((M702_BUBBLE **)obj->bubbles.data, (M702_BUBBLE **)obj->bubbles.data + obj->bubbles.size, fn_1_8C2C);
    players.cap = 0;
    players.size = 0;
    players.data = NULL;
    fn_1_3AD0(&players);
    end = (M702_BUBBLE **)obj->bubbles.data + obj->bubbles.size;
    for (it = (M702_BUBBLE **)obj->bubbles.data; it != end; it++) {
        for (jt = it + 1; jt != end; jt++) {
            a = *it;
            b = *jt;
            if (a->sphere.pos.x + a->sphere.radius <= b->sphere.pos.x - b->sphere.radius) {
                break;
            }
            if (a->sphere.pos.z - a->sphere.radius < b->sphere.pos.z + b->sphere.radius
                && a->sphere.pos.z + a->sphere.radius > b->sphere.pos.z - b->sphere.radius
                && a->sphere.pos.y - a->sphere.radius < b->sphere.pos.y + b->sphere.radius
                && a->sphere.pos.y + a->sphere.radius > b->sphere.pos.y - b->sphere.radius) {
                fn_1_21734(&a->sphere, &b->sphere, 0.5f, 1.0f);
            }
        }
        for (i = 0; i < players.size; i++) {
            fn_1_21734(&(*it)->sphere, (M702_SPHERE *)players.data + i, 1.0f, 1.0f);
        }
        fn_1_21734(&(*it)->sphere, &obj->blob, 1.0f, 1.0f);
    }
    fn_1_A950((M702_BUBBLE **)obj->bubbles.data, (M702_BUBBLE **)obj->bubbles.data + obj->bubbles.size, fn_1_8B5C);
    fn_1_6A0C(&players, 0);
}

BOOL fn_1_8B5C(M702_BUBBLE *a, M702_BUBBLE *b)
{
    return a->sphere.pos.z < b->sphere.pos.z;
}

M702_VECTOR *fn_1_8B74(M702_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        if (vec != NULL) {
            fn_1_6A0C(vec, 0);
        }
        if (del > 0) {
            fn_1_F4B0(vec);
        }
    }
    return vec;
}

M702_VECTOR *fn_1_8BD4(M702_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        fn_1_6A0C(vec, 0);
        if (del > 0) {
            fn_1_F4B0(vec);
        }
    }
    return vec;
}

BOOL fn_1_8C2C(M702_BUBBLE *a, M702_BUBBLE *b)
{
    return a->sphere.pos.x < b->sphere.pos.x;
}

/* Draws the bubbles lit by the blob, then the blob, then copies the frame to the two textures. */
void fn_1_8C44(M702_BUBBLES *obj, Mtx view)
{
    Mtx inv;
    Mtx m;
    Mtx scale;
    M702_BUBBLE **it;
    M702_BUBBLE **end;
    M702_BUBBLE *bubble;
    GXColor pos;
    GXColor neg;
    GXColor c0;
    GXColor c1;
    float s;

    fn_1_91C0(obj);
    PSMTXTranspose(view, inv);
    neg.b = 0;
    neg.a = 0;
    pos.b = 0xFF;
    pos.a = 0;
    end = (M702_BUBBLE **)obj->bubbles.data + obj->bubbles.size;
    for (it = (M702_BUBBLE **)obj->bubbles.data; it != end; it++) {
        bubble = *it;
        s = 2.1f * bubble->sphere.radius;
        PSMTXTransApply(inv, m, bubble->sphere.pos.x, bubble->sphere.pos.y, bubble->sphere.pos.z);
        PSMTXScale(scale, s, s, s);
        PSMTXConcat(m, scale, m);
        PSMTXConcat(view, m, m);
        GXLoadPosMtxImm(m, GX_PNMTX0);
        M702_BubbleLight(*it, view, &obj->blob, &neg.r, &pos.r);
        c0 = pos;
        c1 = neg;
        fn_1_9320(obj, &c1, &c0);
    }
    fn_1_940C(obj, view, inv);
    GXSetTexCopySrc(0, 0, 320, 240);
    GXSetTexCopyDst(320, 240, GX_CTF_RG8, GX_FALSE);
    GXCopyTex(obj->color.buf.data, GX_FALSE);
    GXPixModeSync();
    GXSetTexCopyDst(320, 240, GX_CTF_B8, GX_FALSE);
    GXCopyTex(obj->alpha.buf.data, GX_FALSE);
    GXPixModeSync();
}

void fn_1_91C0(M702_BUBBLES *obj)
{
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_C0, GX_CC_RASA, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0xFF);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)lbl_1_rodata_494);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)lbl_1_rodata_4AC);
    GXSetArray(GX_VA_POS, (void *)lbl_1_rodata_4E0, 3 * sizeof(s16));
    GXSetArray(GX_VA_CLR0, (void *)lbl_1_rodata_520, 2);
}

/* Draws one bubble twice: adding the pos light, then subtracting the neg light. */
void fn_1_9320(M702_BUBBLES *obj, GXColor *neg, GXColor *pos)
{
    GXColor c;

    c = *neg;
    GXSetTevColor(GX_TEVREG0, c);
    GXSetBlendMode(GX_BM_SUBTRACT, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
    GXCallDisplayList((void *)lbl_1_rodata_540, 0x20);
    c = *pos;
    GXSetTevColor(GX_TEVREG0, c);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
    GXCallDisplayList((void *)lbl_1_rodata_540, 0x20);
}

/* Draws the blob. */
void fn_1_940C(M702_BUBBLES *obj, Mtx view, Mtx inv)
{
    Mtx m;
    Mtx scale;
    float ratio = (lbl_1_bss_EC + 2.0f * lbl_1_bss_E8) / lbl_1_bss_EC;
    float s = ratio * obj->blob.radius;
    float y;

    if (s <= 0.0f) {
        return;
    }
    y = obj->blob.pos.y > 0.0f ? obj->blob.pos.y : 0.0f;
    PSMTXTransApply(inv, m, obj->blob.pos.x, y, obj->blob.pos.z);
    PSMTXScale(scale, s, s, s);
    PSMTXConcat(m, scale, m);
    PSMTXConcat(view, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)lbl_1_rodata_560);
    GXSetArray(GX_VA_POS, (void *)lbl_1_rodata_5A0, 3 * sizeof(s16));
    GXSetArray(GX_VA_CLR0, (void *)lbl_1_rodata_620, 4);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_RASA, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_2, GX_FALSE, GX_TEVPREV);
    GXSetBlendMode(GX_BM_SUBTRACT, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
    GXCallDisplayList((void *)lbl_1_rodata_6A0, 0x40);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
    GXCallDisplayList((void *)lbl_1_rodata_6E0, 0x40);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXCallDisplayList((void *)lbl_1_rodata_720, 0x60);
    PSMTXRotRad(m, 'x', 1.5707964f);
    PSMTXScaleApply(m, m, s, s, s);
    PSMTXTransApply(m, m, obj->blob.pos.x, 0.0f, obj->blob.pos.z);
    PSMTXConcat(view, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXCallDisplayList((void *)lbl_1_rodata_780, 0x60);
}

/* ---- water.cpp: the frame seen through the bubbles ---- */

extern void *lbl_1_data_354[];

static const float lbl_1_rodata_7EC[2][3] = { { 0.0f, -0.12f, 0.0f }, { 0.12f, 0.0f, 0.0f } };
static const GXColor lbl_1_rodata_804 = { 0x00, 0x00, 0x00, 0x64 };
static const GXColor lbl_1_rodata_808 = { 0x02, 0x49, 0xFF, 0x50 };
static const u32 lbl_1_rodata_80C[] = { GX_VA_POS, GX_DIRECT, GX_VA_TEX0, GX_DIRECT, GX_VA_NULL, 0 };
static const GXVtxAttrFmtList lbl_1_rodata_824[] = {
    { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 },
    { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 },
    { GX_VA_NULL, 0, 0, 0 },
};

M702_WATER *fn_1_96F8(M702_WATER *water)
{
    u32 size;
    M702_BUBBLES *bubbles;

    fn_1_18D44(&water->base, 4);
    fn_1_1B2D8(&water->hook);
    water->base.vtbl = lbl_1_data_EC;
    water->hook.vtbl = lbl_1_data_EC + 4;
    water->base.vtbl = lbl_1_data_354;
    water->hook.vtbl = lbl_1_data_354 + 4;
    size = GXGetTexBufferSize(640, 480, GX_TF_RGB565, GX_FALSE, 0);
    water->screen.buf.cap = 0;
    water->screen.buf.size = 0;
    water->screen.buf.data = NULL;
    fn_1_A474(&water->screen.buf, size, &lbl_1_data_338);
    water->anim = HuSprAnimRead(HuDataSelHeapReadNum(0x510003, HU_MEMNUM_OVL, HEAP_MODEL));
    water->scroll = 0.0f;
    bubbles = fn_1_F3B0(sizeof(M702_BUBBLES));
    if (bubbles != NULL) {
        bubbles = fn_1_79E8(bubbles);
    }
    fn_1_1D28C(&water->hook.model, 2);
    fn_1_1D254(&water->hook.model, 4);
    GXInitTexObj(&water->screen.tex, water->screen.buf.data, 640, 480, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&water->screen.tex, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    return water;
}

M702_WATER *fn_1_98A0(M702_WATER *water, s16 del)
{
    if (water != NULL) {
        water->base.vtbl = lbl_1_data_354;
        water->hook.vtbl = lbl_1_data_354 + 4;
        if (&water->screen != NULL && &water->screen != NULL && &water->screen != NULL && water->screen.buf.data != NULL) {
            fn_1_F4B0(water->screen.buf.data);
        }
        if (water != NULL) {
            water->base.vtbl = lbl_1_data_EC;
            water->hook.vtbl = lbl_1_data_EC + 4;
            fn_1_1B32C(&water->hook, 0);
            fn_1_18E20(&water->base, 0);
        }
        if (del > 0) {
            fn_1_F4B0(water);
        }
    }
    return water;
}

void fn_1_99A0(M702_WATER *water)
{
    water->scroll += 1.0 / fn_1_75C(20);
}

void fn_1_9A14(M702_WATER *water, Mtx view)
{
    fn_1_9A74(water);
    fn_1_9B78(water, view);
    fn_1_9C64(water);
    fn_1_9F38(water);
    fn_1_9FA8(water);
    fn_1_9EFC(water);
}

/* Loads the bubble textures and the wave sprite, and copies the frame drawn so far. */
void fn_1_9A74(M702_WATER *water)
{
    M702_VECTOR objs;
    M702_BUBBLES *bubbles;

    objs.cap = 0;
    objs.size = 0;
    objs.data = NULL;
    fn_1_19990(3, &objs);
    bubbles = *(M702_BUBBLES **)objs.data;
    GXLoadTexObj(&bubbles->color.tex, GX_TEXMAP0);
    GXLoadTexObj(&bubbles->alpha.tex, GX_TEXMAP1);
    HuSprTexLoad(water->anim, 0, GX_TEXMAP2, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetTexCopySrc(0, 0, 640, 480);
    GXSetTexCopyDst(640, 480, GX_TF_RGB565, GX_FALSE);
    GXCopyTex(water->screen.buf.data, GX_FALSE);
    GXPixModeSync();
    GXLoadTexObj(&water->screen.tex, GX_TEXMAP3);
    if (objs.data != NULL) {
        fn_1_F4B0(objs.data);
    }
}

void fn_1_9B78(M702_WATER *water, Mtx view)
{
    Mtx scale;
    Mtx m;

    GXSetNumTexGens(3);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    PSMTXScale(scale, 0.8f, 0.6f, 1.0f);
    PSMTXTrans(m, water->scroll, water->scroll, 0.0f);
    PSMTXConcat(scale, m, m);
    GXLoadTexMtxImm(m, GX_TEXMTX0, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
}

/* Stage 0 shades the bubbles, stage 1 warps the frame by them, stage 2 adds the waves. */
void fn_1_9C64(M702_WATER *water)
{
    GXColor color;

    GXSetNumChans(0);
    GXSetIndTexMtx(GX_ITM_0, (float(*)[3])lbl_1_rodata_7EC, 0);
    GXSetNumIndStages(1);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD0, GX_TEXMAP0);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    color = lbl_1_rodata_804;
    GXSetTevKColor(GX_KCOLOR0, color);
    color = lbl_1_rodata_808;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(3);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
    GXSetTevKColorSel(GX_TEVSTAGE0, GX_TEV_KCSEL_K0_A);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVREG1);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_TEXA, GX_CA_ZERO, GX_CA_KONST, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_COMP_A8_GT, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVREG1);
    GXSetTevIndWarp(GX_TEVSTAGE1, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD2, GX_TEXMAP2, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_A0, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevIndWarp(GX_TEVSTAGE2, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD0, GX_TEXMAP3, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_TEXC, GX_CC_C2, GX_CC_C1, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A1);
    GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
}

void fn_1_9EFC(M702_WATER *water)
{
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevDirect(GX_TEVSTAGE1);
    GXSetTevDirect(GX_TEVSTAGE2);
    GXSetNumIndStages(0);
}

void fn_1_9F38(M702_WATER *water)
{
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 0xFF);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
}

/* A full-screen quad. */
void fn_1_9FA8(M702_WATER *water)
{
    Mtx44 proj;
    Mtx m;

    C_MTXOrtho(proj, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    PSMTXIdentity(m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)lbl_1_rodata_80C);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)lbl_1_rodata_824);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(1.0f, 0.0f, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(1.0f, 1.0f, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(0.0f, 1.0f, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXEnd();
}

M702_BUBBLES *fn_1_A200(M702_BUBBLES *obj, s16 del)
{
    M702_BUBBLE **it;

    if (obj != NULL) {
        obj->base.vtbl = lbl_1_data_378;
        obj->hook.vtbl = lbl_1_data_378 + 4;
        if (&obj->alpha != NULL && &obj->alpha != NULL && &obj->alpha != NULL && &obj->alpha != NULL && obj->alpha.buf.data != NULL) {
            fn_1_F4B0(obj->alpha.buf.data);
        }
        if (&obj->color != NULL && &obj->color != NULL && &obj->color != NULL && &obj->color != NULL && obj->color.buf.data != NULL) {
            fn_1_F4B0(obj->color.buf.data);
        }
        if (&obj->bubbles != NULL) {
            for (it = (M702_BUBBLE **)obj->bubbles.data; it != (M702_BUBBLE **)obj->bubbles.data + obj->bubbles.size;) {
                fn_1_F4B0(*it++);
            }
            obj->bubbles.size = 0;
            if (&obj->bubbles != NULL && &obj->bubbles != NULL && &obj->bubbles != NULL && obj->bubbles.data != NULL) {
                fn_1_F4B0(obj->bubbles.data);
            }
        }
        if (obj != NULL) {
            obj->base.vtbl = lbl_1_data_EC;
            obj->hook.vtbl = lbl_1_data_EC + 4;
            fn_1_1B32C(&obj->hook, 0);
            fn_1_18E20(&obj->base, 0);
        }
        if (del > 0) {
            fn_1_F4B0(obj);
        }
    }
    return obj;
}

M702_VECTOR *fn_1_A3F0(M702_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        if (vec->data != NULL) {
            fn_1_F4B0(vec->data);
        }
        if (del > 0) {
            fn_1_F4B0(vec);
        }
    }
    return vec;
}

/* vector<u8>(num, *value) */
void fn_1_A474(M702_VECTOR *vec, u32 num, u8 *value)
{
    u8 *it;
    u32 n;

    if (num == 0) {
        return;
    }
    if (num > 0xFFFFFFFF) {
        fprintf(M702_STDERR, "vector length error\n");
        fn_800F6464();
    }
    vec->data = fn_1_F3B0(num);
    if (vec->data == NULL) {
        fprintf(M702_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    vec->size = num;
    vec->cap = num;
    for (it = vec->data, n = num; n != 0; n--) {
        *it++ = *value;
    }
}

/* vector<T *>::reserve(num) */
void fn_1_A56C(M702_VECTOR *vec, u32 num)
{
    M702_VectorReserve(vec, num, 4, 0x3FFFFFFF);
}

void fn_1_A6A0(void)
{
    lbl_1_bss_D8 = 3600;
    lbl_1_bss_DC = 0.27240694f;
    lbl_1_bss_E0 = 500.0f;
    lbl_1_bss_E4 = 180.0f;
    lbl_1_bss_E8 = 15.0f;
    lbl_1_bss_EC = lbl_1_bss_E0 - lbl_1_bss_E8;
}

#ifdef __MWERKS__
asm void fn_1_A73C(M702_HOOKOBJ *hook, Mtx view)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_8C44
}
#else
void fn_1_A73C(M702_HOOKOBJ *hook, Mtx view)
{
    fn_1_8C44((M702_BUBBLES *)((u8 *)hook - 0x10), view);
}
#endif

#ifdef __MWERKS__
asm M702_BUBBLES *fn_1_A744(M702_HOOKOBJ *hook, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_A200
}
#else
M702_BUBBLES *fn_1_A744(M702_HOOKOBJ *hook, s16 del)
{
    return fn_1_A200((M702_BUBBLES *)((u8 *)hook - 0x10), del);
}
#endif

#ifdef __MWERKS__
asm void fn_1_A74C(M702_HOOKOBJ *hook, Mtx view)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_9A14
}
#else
void fn_1_A74C(M702_HOOKOBJ *hook, Mtx view)
{
    fn_1_9A14((M702_WATER *)((u8 *)hook - 0x10), view);
}
#endif

#ifdef __MWERKS__
asm M702_WATER *fn_1_A754(M702_HOOKOBJ *hook, s16 del)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_98A0
}
#else
M702_WATER *fn_1_A754(M702_HOOKOBJ *hook, s16 del)
{
    return fn_1_98A0((M702_WATER *)((u8 *)hook - 0x10), del);
}
#endif

M702_VECTOR *fn_1_A75C(M702_VECTOR *vec, s16 del)
{
    void **it;

    if (vec != NULL) {
        for (it = (void **)vec->data; it != (void **)vec->data + vec->size;) {
            fn_1_F4B0(*it++);
        }
        vec->size = 0;
        if (vec != NULL && vec != NULL && vec != NULL && vec->data != NULL) {
            fn_1_F4B0(vec->data);
        }
        if (del > 0) {
            fn_1_F4B0(vec);
        }
    }
    return vec;
}

M702_VECTOR *fn_1_A830(M702_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        if (vec != NULL && vec != NULL && vec->data != NULL) {
            fn_1_F4B0(vec->data);
        }
        if (del > 0) {
            fn_1_F4B0(vec);
        }
    }
    return vec;
}

M702_VECTOR *fn_1_A8C4(M702_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        if (vec != NULL && vec->data != NULL) {
            fn_1_F4B0(vec->data);
        }
        if (del > 0) {
            fn_1_F4B0(vec);
        }
    }
    return vec;
}

s32 lbl_1_bss_F8;
s8 lbl_1_bss_FC;

#define M702_SWAP(a, b) \
    do {                \
        void *t_ = *(a); \
        *(a) = *(b);     \
        *(b) = t_;       \
    } while (0)

/* std::sort: quicksort with a jittered median of three, insertion sort below 21. */
void fn_1_A950(M702_BUBBLE **first, M702_BUBBLE **last, M702_LESS less)
{
    M702_BUBBLE **a;
    M702_BUBBLE **b;
    M702_BUBBLE **pivot;
    M702_BUBBLE **i;
    M702_BUBBLE **j;
    s32 n;

    while (TRUE) {
        n = last - first;
        if (n <= 1) {
            return;
        }
        if (n <= 20) {
            fn_1_AE50(first, last, less);
            return;
        }
        if (!lbl_1_bss_FC) {
            lbl_1_bss_F8 = -4;
            lbl_1_bss_FC = 1;
        }
        a = first + (n / 4 + lbl_1_bss_F8 % 5);
        if (++lbl_1_bss_F8 >= 5) {
            lbl_1_bss_F8 = -4;
        }
        b = first + ((n * 3) / 4 + lbl_1_bss_F8 % 5);
        if (++lbl_1_bss_F8 >= 5) {
            lbl_1_bss_F8 = -4;
        }
        pivot = last - 1;
        fn_1_AD30(a, b, pivot, less);
        i = first;
        j = pivot;
        while (less(*i, *pivot)) {
            i++;
        }
        while (--j != i && !less(*j, *pivot)) { }
        if (i < j) {
            M702_SWAP(i, j);
            i++;
            while (TRUE) {
                while (less(*i, *pivot)) {
                    i++;
                }
                do {
                    j--;
                } while (!less(*j, *pivot));
                if (i >= j) {
                    break;
                }
                M702_SWAP(i, j);
                i++;
            }
        }
        if (i == first) {
            /* Nothing was below the pivot: put it first and split off what equals it. */
            M702_SWAP(i, pivot);
            i++;
            j = last;
            if (!less(*first, *--j)) {
                while (i != last && !less(*first, *i)) {
                    i++;
                }
                if (i < j) {
                    M702_SWAP(i, j);
                }
            }
            if (i < j) {
                while (TRUE) {
                    while (!less(*first, *i)) {
                        i++;
                    }
                    do {
                        j--;
                    } while (less(*first, *j));
                    if (i >= j) {
                        break;
                    }
                    M702_SWAP(i, j);
                    i++;
                }
            }
            first = i;
            continue;
        }
        if (i - first < last - i) {
            fn_1_A950(first, i, less);
            first = i;
        }
        else {
            fn_1_A950(i, last, less);
            last = i;
        }
    }
}

/* Sorts a, b, c so that the median ends in c. */
void fn_1_AD30(M702_BUBBLE **a, M702_BUBBLE **b, M702_BUBBLE **c, M702_LESS less)
{
    BOOL ca = !less(*c, *a);
    BOOL bc = !less(*b, *c);

    if (ca && bc) {
        return;
    }
    if (!ca && !bc) {
        M702_SWAP(a, b);
        return;
    }
    if (less(*b, *a)) {
        M702_SWAP(a, b);
    }
    if (ca) {
        M702_SWAP(b, c);
    }
    else {
        M702_SWAP(a, c);
    }
}

/* Selection sort. */
void fn_1_AE50(M702_BUBBLE **first, M702_BUBBLE **last, M702_LESS less)
{
    M702_BUBBLE **it;
    M702_BUBBLE **min;

    if (first == last) {
        return;
    }
    for (; first < last - 1; first++) {
        it = first;
        min = it;
        if (it != last) {
            for (it++; it != last; it++) {
                if (less(*it, *min)) {
                    min = it;
                }
            }
        }
        if (min != first) {
            M702_SWAP(min, first);
        }
    }
}

void *lbl_1_data_354[] = { NULL, NULL, fn_1_98A0, fn_1_99A0, NULL, NULL, fn_1_A754, fn_1_A74C, fn_1_9A14 };
void *lbl_1_data_378[] = { NULL, NULL, fn_1_A200, fn_1_8168, NULL, NULL, fn_1_A744, fn_1_A73C, fn_1_8C44 };
