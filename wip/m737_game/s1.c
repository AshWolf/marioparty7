/* ---- file 1: the controllers, the floor reflection and the effects ---- */

/* A pad controller (0x4C). */
typedef struct M737_PADCTRL_s {
    M737_CTRL base; /* 0x00 */
    s32 padNo; /* 0x48 */
} M737_PADCTRL;

/* A computer controller (0x10C): goes for a crate (preferring the kind the board asks for, and
 * one its partner is not after), sometimes waits on it, and presses A next to it. */
typedef struct M737_COMCTRL_s {
    M737_CTRL base; /* 0x00 */
    s32 level; /* 0x48 */
    s32 target; /* 0x4C: the crate it goes for */
    HuVecF goal; /* 0x50 */
    float time; /* 0x5C: seconds since the round started */
    float wait; /* 0x60 */
    float waitTime; /* 0x64 */
    float roam; /* 0x68 */
    float roamTime; /* 0x6C */
    s32 history[32]; /* 0x70: the crates it has gone for */
    s32 numHistory; /* 0xF0 */
    s32 mode; /* 0xF4: -1 press at once, 0 roam first, 1 pick again, 2 wait then press */
    M737_PTMF state; /* 0xF8 */
    M737_EVDISPATCH disp; /* 0x104 */
} M737_COMCTRL;

/* The floor reflection (0x44, event id 6; its global is lbl_1_bss_8): camera 1's picture copied
 * into a texture each frame, drawn on the floor by the stage model. */
typedef struct M737_SCRCOPY_s {
    M737_LISTENER listener; /* 0x00 */
    M737_HOOKOBJ hook; /* 0x10 */
    GXTexObj tex; /* 0x18 */
    M737_VECTOR buf; /* 0x38: vector<u8> */
} M737_SCRCOPY;

/* A puff of dust (0x1C, event id 5). */
typedef struct M737_DUST_s {
    M737_LISTENER listener; /* 0x00 */
    M737_PARTICLE part; /* 0x10 */
} M737_DUST;

/* Bubbles (0x28), not an object of their own. */
typedef struct M737_BUBBLES_s {
    s16 id; /* 0x00 */
    u8 pad2[2];
    ANIMDATA *anim; /* 0x04 */
    HU3D_PARTICLE *particle; /* 0x08 */
    HuVecF pos; /* 0x0C */
    HuVecF drift; /* 0x18 */
    u8 active; /* 0x24 */
    u8 stop; /* 0x25: no new bubbles */
    u8 pad26[2];
} M737_BUBBLES;

/* Steam rising from the two vents (0x1C, event id 6). */
typedef struct M737_STEAM_s {
    M737_LISTENER listener; /* 0x00 */
    M737_PARTICLE part; /* 0x10 */
} M737_STEAM;

/* Sparks (0x1C, event id 6). */
typedef struct M737_SPARKS_s {
    M737_LISTENER listener; /* 0x00 */
    M737_PARTICLE part; /* 0x10 */
} M737_SPARKS;

static inline void M737_Bind(M737_EVDISPATCH *disp, M737_PTMF ptmf, void *obj, s32 key)
{
    M737_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_1608(disp, &bound, key);
}

/* Read the controller's input (vtbl[3]). */
void fn_1_0(M737_CTRL *ctrl)
{
    ctrl->input.x = 0.0f;
    ctrl->input.y = 0.0f;
    ctrl->input.mag = 0.0f;
    ctrl->input.btn = 0;
    ctrl->input.btnHeld = 0;
    ((void (*)(M737_CTRL *, M737_INPUT *))ctrl->vtbl[3])(ctrl, &ctrl->input);
}

M737_PADCTRL *fn_1_80(M737_PADCTRL *ctrl, M737_GPLAYER *player)
{
    ctrl->base.vtbl = lbl_1_data_D0;
    ctrl->base.player = player;
    fn_1_18538(&ctrl->base.pad, 2, 0.0f);
    ctrl->base.vtbl = lbl_1_data_BC;
    ctrl->padNo = GwPlayerConf[player->playerNo].padNo;
    return ctrl;
}

void fn_1_11C(M737_PADCTRL *ctrl, M737_INPUT *input)
{
    s32 padNo = ctrl->padNo;
    float x = HuPadStkXf[padNo];
    float y = HuPadStkYf[padNo];
    input->x = x;
    input->y = y;
    input->mag = sqrtf(x * x + y * y);
    input->btn = HuPadBtnDown[padNo];
    input->btnHeld = HuPadBtn[padNo];
}

M737_COMCTRL *fn_1_380(M737_COMCTRL *ctrl, M737_GPLAYER *player, s32 level)
{
    ctrl->base.vtbl = lbl_1_data_D0;
    ctrl->base.player = player;
    fn_1_18538(&ctrl->base.pad, 2, 0.0f);
    ctrl->base.vtbl = lbl_1_data_A8;
    ctrl->level = level;
    ctrl->target = -1;
    ctrl->time = 0.0f;
    ctrl->mode = -1;
    fn_1_20FE4(&ctrl->disp, 0);
    M737_Bind(&ctrl->disp, lbl_1_data_0, ctrl, 4);
    M737_Bind(&ctrl->disp, lbl_1_data_C, ctrl, 5);
    M737_Bind(&ctrl->disp, lbl_1_data_18, ctrl, 8);
    ctrl->goal.x = 0.0f;
    ctrl->goal.y = 0.0f;
    ctrl->goal.z = 0.0f;
    ctrl->roam = 0.0f;
    ctrl->roamTime = 0.2f + fn_1_298FC(0.3f);
    M737_SETSTATE(ctrl, lbl_1_data_24);
    return ctrl;
}

/* Delete a computer controller. */
M737_COMCTRL *fn_1_66C(M737_COMCTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.vtbl = lbl_1_data_A8;
        fn_1_21078(&ctrl->disp, -1);
        if (ctrl) {
            ctrl->base.vtbl = lbl_1_data_D0;
            fn_1_185CC(&ctrl->base.pad, -1);
        }
        if (del > 0) {
            fn_1_1812C(ctrl);
        }
    }
    return ctrl;
}

/* The computer controller's input: run its state, then turn the pad toward the actor. */
void fn_1_6F0(M737_COMCTRL *ctrl, M737_INPUT *input)
{
    if (fn_1_17EE4(&ctrl->state)) {
        M737_CALLPTMF2(ctrl->state, ctrl, input);
    }
    fn_1_18900(&ctrl->base.pad, ctrl->base.player->actor);
    ctrl->time += 0.016666666666666666;
}

/* Computer state: nothing. */
void fn_1_78C(M737_COMCTRL *ctrl, M737_INPUT *input)
{
}

/* Computer state: roam for a moment, then pick a crate and go for it. */
void fn_1_790(M737_COMCTRL *ctrl, M737_INPUT *input)
{
    ctrl->roam += 0.016666666666666666;
    if (ctrl->roam >= ctrl->roamTime) {
        ctrl->roam = 0.0f;
        ctrl->roamTime = 0.2f + fn_1_298FC(0.3f);
        fn_1_D50(ctrl);
        ctrl->base.player->hits = 0;
        M737_SETSTATE(ctrl, lbl_1_data_30);
    }
}

/* Computer state: walk to the crate. Bumped too often, or another player after the same crate,
 * pick another; close enough (further when it may pick again), act by its mode. */
void fn_1_86C(M737_COMCTRL *ctrl, M737_INPUT *input)
{
    M737_GPLAYER *gp = ctrl->base.player;

    if (gp->free) {
        HuVecF pos = gp->pos;
        HuVecF d;
        float dist;
        float reach;
        M737_BOARD *board;
        s32 no;
        s32 hits;

        PSVECSubtract(&ctrl->goal, &pos, &d);
        dist = PSVECMag(&d);
        PSVECNormalize(&d, &d);
        PSVECScale(&d, &d, 10.0f);
        fn_1_186D0(&ctrl->base.pad, &d, 0.2f);
        board = lbl_1_bss_0;
        no = gp->playerNo;
        hits = gp->hits;
        if (hits > no * 4 + 4) {
            fn_1_D50(ctrl);
            gp->hits = 0;
        }
        else if (fn_1_7BD0(board, ctrl->target)) {
            fn_1_D50(ctrl);
            gp->hits = 0;
        }
        else {
            reach = 100.0f;
            if (ctrl->mode == 1 && dist > 300.0f) {
                reach = 400.0f;
            }
            if (!(dist > reach)) {
                if (ctrl->mode == -1) {
                    input->btn |= 0x100;
                    fn_1_18690(&ctrl->base.pad, input->btn);
                    fn_1_B04(ctrl);
                }
                else {
                    ctrl->history[ctrl->numHistory] = ctrl->target;
                    ctrl->numHistory++;
                    switch (ctrl->mode) {
                        case 0:
                            M737_SETSTATE(ctrl, lbl_1_data_3C);
                            break;
                        case 1:
                            fn_1_D50(ctrl);
                            break;
                        case 2:
                            input->btn |= 0x100;
                            fn_1_18690(&ctrl->base.pad, input->btn);
                            fn_1_B04(ctrl);
                            break;
                    }
                }
            }
        }
    }
}

/* Wait a little (by level) before going on. */
void fn_1_B04(M737_COMCTRL *ctrl)
{
    ctrl->wait = lbl_1_rodata_50[ctrl->level] + fn_1_298FC(0.1f);
    ctrl->waitTime = 0.0f;
    M737_SETSTATE(ctrl, lbl_1_data_48);
}

/* Computer state: waiting; when done, press A and pick the next crate. */
void fn_1_BA4(M737_COMCTRL *ctrl, M737_INPUT *input)
{
    ctrl->waitTime += 0.016666666666666666;
    if (ctrl->waitTime >= ctrl->wait) {
        input->btn |= 0x100;
        fn_1_18690(&ctrl->base.pad, input->btn);
        fn_1_D50(ctrl);
        ctrl->base.player->hits = 0;
        M737_SETSTATE(ctrl, lbl_1_data_54);
    }
}

void fn_1_C70(M737_COMCTRL *ctrl)
{
    fn_1_D50(ctrl);
}

/* Pick a random mode: one of three, one of two from level 2 on. */
void fn_1_C98(M737_COMCTRL *ctrl)
{
    ctrl->mode = M737_ABS(fn_1_29850()) % 3;
    if (ctrl->level >= 2) {
        ctrl->mode = M737_ABS(fn_1_29850()) % 2;
    }
}

/* Pick the crate to go for. While the round is young (by level), and other crates are left, it
 * takes one of the partner kind, or else any other, avoiding its partner's; otherwise one of the
 * kind the board asks for. A crate it has already gone for is roamed to first. */
void fn_1_D50(M737_COMCTRL *ctrl)
{
    M737_BOARD *board;
    s32 team;
    s32 no;
    s32 kind;
    M737_CRATELIST list;
    u8 early;
    s32 partner;
    s32 avoid;
    s32 crate;
    s32 i;

    ctrl->mode = -1;
    board = lbl_1_bss_0;
    team = ctrl->base.player->team;
    no = ctrl->base.player->playerNo;
    kind = fn_1_7880(board);
    fn_1_7A78(board, kind, &list, (fn_1_29850() & 1) != 0);
    early = 0;
    if (ctrl->time < lbl_1_rodata_64[ctrl->level]) {
        early = 1;
    }
    for (partner = 0; partner < 4; partner++) {
        if (partner != no && team == fn_1_7934(board, partner)) {
            break;
        }
    }
    avoid = fn_1_7994(board, partner);
    crate = 0;
    if ((list.numFree != 0 || list.numOther != 0) && early == 1) {
        if (list.numOther != 0) {
            for (i = 0; i < list.numOther; i++) {
                crate = list.other[i];
                if (avoid != crate) {
                    break;
                }
            }
            ctrl->target = crate;
        }
        else {
            for (i = 0; i < list.numFree; i++) {
                crate = list.free[i];
                if (avoid != crate) {
                    break;
                }
            }
            ctrl->target = crate;
        }
        fn_1_7984(board, no, ctrl->target);
        ctrl->goal = fn_1_7A18(board, ctrl->target);
        ctrl->mode = M737_ABS(fn_1_29850()) % 3;
        if (ctrl->level >= 2) {
            ctrl->mode = M737_ABS(fn_1_29850()) % 2;
        }
        if (fn_1_13C0(ctrl, ctrl->target) == 1) {
            M737_SETSTATE(ctrl, lbl_1_data_60);
        }
        else {
            M737_SETSTATE(ctrl, lbl_1_data_6C);
        }
    }
    else {
        float best = 10000.0f;
        s32 near = -1;
        HuVecF pos = ctrl->base.player->pos;

        if (list.numOwn != 0) {
            for (i = 0; i < list.numOwn; i++) {
                s32 c = list.own[i];
                if (avoid != c) {
                    HuVecF cpos = fn_1_7A18(board, c);
                    HuVecF d;
                    float dist;
                    PSVECSubtract(&cpos, &pos, &d);
                    dist = PSVECMag(&d);
                    if (!(dist > best)) {
                        near = c;
                    }
                }
            }
        }
        if (near != -1 || (list.numFree == 0 && list.numOther == 0)) {
            for (i = 0; i < list.numOwn; i++) {
                crate = list.own[i];
                if (avoid != crate) {
                    break;
                }
            }
            ctrl->target = crate;
        }
        else {
            ctrl->mode = M737_ABS(fn_1_29850()) % 3;
            if (ctrl->level >= 2) {
                ctrl->mode = M737_ABS(fn_1_29850()) % 2;
            }
            if (list.numOther != 0) {
                for (i = 0; i < list.numOther; i++) {
                    crate = list.other[i];
                    if (avoid != crate) {
                        break;
                    }
                }
                ctrl->target = crate;
            }
            else {
                for (i = 0; i < list.numFree; i++) {
                    crate = list.free[i];
                    if (avoid != crate) {
                        break;
                    }
                }
                ctrl->target = crate;
            }
        }
        fn_1_7984(board, no, ctrl->target);
        ctrl->goal = fn_1_7A18(board, ctrl->target);
        if (fn_1_13C0(ctrl, ctrl->target) == 1) {
            M737_SETSTATE(ctrl, lbl_1_data_78);
        }
        else {
            M737_SETSTATE(ctrl, lbl_1_data_84);
        }
    }
}

/* Whether the computer has already gone for a crate. */
u8 fn_1_13C0(M737_COMCTRL *ctrl, s32 crate)
{
    s32 i;
    for (i = 0; i < ctrl->numHistory; i++) {
        if (ctrl->history[i] == crate) {
            return TRUE;
        }
    }
    return FALSE;
}

/* Event 5 (play): start over and pick a crate. */
void fn_1_140C(M737_COMCTRL *ctrl, M737_EVMSG *msg)
{
    M737_BOARD *board;
    s32 no;

    ctrl->time = 0.0f;
    ctrl->numHistory = 0;
    ctrl->roam = 0.0f;
    board = lbl_1_bss_0;
    no = ctrl->base.player->playerNo;
    fn_1_7984(board, no, -1);
    fn_1_D50(ctrl);
}

/* Event 4: stop. */
void fn_1_14A0(M737_COMCTRL *ctrl, M737_EVMSG *msg)
{
    M737_SETSTATE(ctrl, lbl_1_data_90);
}

/* Event 8: stop. */
void fn_1_14E4(M737_COMCTRL *ctrl, M737_EVMSG *msg)
{
    M737_SETSTATE(ctrl, lbl_1_data_9C);
}

/* Delete a pad controller. */
M737_PADCTRL *fn_1_1528(M737_PADCTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.vtbl = lbl_1_data_BC;
        if (ctrl) {
            ctrl->base.vtbl = lbl_1_data_D0;
            fn_1_185CC(&ctrl->base.pad, -1);
        }
        if (del > 0) {
            fn_1_1812C(ctrl);
        }
    }
    return ctrl;
}

/* Delete a controller. */
M737_CTRL *fn_1_15A0(M737_CTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->vtbl = lbl_1_data_D0;
        fn_1_185CC(&ctrl->pad, -1);
        if (del > 0) {
            fn_1_1812C(ctrl);
        }
    }
    return ctrl;
}

void fn_1_1604(M737_CTRL *ctrl)
{
}

/* Register a member-function handler with a dispatcher (this file's copy). */
void fn_1_1608(M737_EVDISPATCH *disp, M737_BOUND *bound, s32 key)
{
    M737_PTMFHANDLER *handler = fn_1_1802C(sizeof(M737_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_F4;
        handler->vtbl = lbl_1_data_E4;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_211B8(disp, (M737_EVHANDLER *)handler, key);
}

/* The event handler base's destructor. */
M737_EVHANDLER *fn_1_16B8(M737_EVHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_F4;
        if (del > 0) {
            fn_1_1812C(handler);
        }
    }
    return handler;
}

M737_PTMFHANDLER *fn_1_1710(M737_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_E4;
        if (handler) {
            handler->vtbl = lbl_1_data_F4;
        }
        if (del > 0) {
            fn_1_1812C(handler);
        }
    }
    return handler;
}

void fn_1_177C(M737_PTMFHANDLER *handler, M737_EVMSG *msg)
{
    M737_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* The floor reflection: a 320x240 RGB565 texture filled from camera 1's picture each frame. */
M737_SCRCOPY *fn_1_17C8(M737_SCRCOPY *copy)
{
    u32 size;
    M737_VECTOR *buf;

    lbl_1_bss_8 = copy;
    fn_1_21CB4(&copy->listener, 6);
    fn_1_24248(&copy->hook);
    copy->listener.vtbl = lbl_1_data_164;
    copy->hook.vtbl = lbl_1_data_164 + 4;
    copy->listener.vtbl = lbl_1_data_140;
    copy->hook.vtbl = lbl_1_data_140 + 4;
    size = GXGetTexBufferSize(320, 240, GX_TF_RGB565, GX_FALSE, 0);
    buf = &copy->buf;
    M737_VecInit(buf);
    fn_1_3B4C(buf, size, &lbl_1_data_108);
    fn_1_261FC(&copy->hook.model, 1);
    fn_1_261C4(&copy->hook.model, 6);
    GXInitTexObj(&copy->tex, copy->buf.data, 320, 240, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&copy->tex, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    return copy;
}

/* Vector destructor. */
M737_VECTOR *fn_1_1930(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M737_VecData(vec)) {
            M737_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* Vector destructor. */
M737_VECTOR *fn_1_19C4(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M737_VecData(vec)) {
            M737_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* Delete the floor reflection, putting the TEV and texture coordinates back. */
M737_SCRCOPY *fn_1_1A50(M737_SCRCOPY *copy, s16 del)
{
    if (copy) {
        copy->listener.vtbl = lbl_1_data_140;
        copy->hook.vtbl = lbl_1_data_140 + 4;
        GXSetNumIndStages(0);
        GXSetTevDirect(GX_TEVSTAGE0);
        GXSetTevDirect(GX_TEVSTAGE1);
        GXSetTevDirect(GX_TEVSTAGE2);
        GXSetTexCoordScaleManually(GX_TEXCOORD0, GX_FALSE, 0, 0);
        GXSetTexCoordScaleManually(GX_TEXCOORD1, GX_FALSE, 0, 0);
        GXSetTexCoordScaleManually(GX_TEXCOORD2, GX_FALSE, 0, 0);
        if (&copy->buf && &copy->buf && &copy->buf && M737_VecData(&copy->buf)) {
            M737_VecFree(&copy->buf);
        }
        if (copy) {
            copy->listener.vtbl = lbl_1_data_164;
            copy->hook.vtbl = lbl_1_data_164 + 4;
            fn_1_2429C(&copy->hook, 0);
            fn_1_21D90(&copy->listener, 0);
        }
        if (copy) {
            lbl_1_bss_8 = NULL;
        }
        if (del > 0) {
            fn_1_1812C(copy);
        }
    }
    return copy;
}

void fn_1_1BC4(M737_SCRCOPY *copy)
{
}

/* The reflection's draw hook: project the picture onto the floor and copy camera 1's 320x240
 * picture into the texture. */
void fn_1_1BC8(M737_SCRCOPY *copy, Mtx view)
{
    HU3D_CAMERA *cam;
    Mtx proj;
    Mtx texMtx;

    GXLoadPosMtxImm(view, GX_PNMTX0);
    cam = &Hu3DCamera[0];
    GXSetNumTexGens(1);
    C_MTXLightPerspective(proj, cam->fov, cam->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXConcat(proj, view, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX0, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCopySrc(0, 0, 320, 240);
    GXSetTexCopyDst(320, 240, GX_TF_RGB565, GX_FALSE);
    GXCopyTex(copy->buf.data, GX_TRUE);
    Hu3DZClear();
}

/* A puff of dust at pos (32 particles). */
M737_DUST *fn_1_1CDC(M737_DUST *dust, ANIMDATA *anim, HuVecF *pos)
{
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *p;
    HU3D_PARTICLE_DATA *end;
    float a;

    fn_1_21CB4(&dust->listener, 5);
    dust->listener.vtbl = lbl_1_data_130;
    fn_1_29520(&dust->part, fn_1_2014, anim, 32);
    fn_1_25F50(&dust->part.model, pos);
    fn_1_261FC(&dust->part.model, 1);
    fn_1_261C4(&dust->part.model, 2);
    fn_1_2977C(&dust->part, 0.0f);
    fn_1_297C0(&dust->part, 0.0f);
    Hu3DParticleBlendModeSet(dust->part.model.id, 0);
    particle = fn_1_29634(&dust->part);
    p = particle->data;
    end = particle->data + particle->maxCnt;
    for (; p != end; p++) {
        a = fn_1_29934(-3.1415927f, 3.1415927f);
        p->vel.x = 7.0 * cos(a);
        p->vel.y = 0.33333334f;
        p->vel.z = 7.0 * sin(a);
        p->pos.x = 3.0f * p->vel.x;
        p->pos.y = 100.0f * fn_1_29934(0.0f, 0.5f);
        p->pos.z = 2.5f * p->vel.z;
        p->color.r = lbl_1_rodata_84.r;
        p->color.g = lbl_1_rodata_84.g;
        p->color.b = lbl_1_rodata_84.b;
        p->color.a = lbl_1_rodata_84.a;
        p->time = 0;
        p->parManId = (fn_1_29850() & 3) + 2;
        p->scale = 75.0f;
    }
    particle->dataCnt = 1;
    return dust;
}

M737_DUST *fn_1_1F2C(M737_DUST *dust, s16 del)
{
    if (dust) {
        dust->listener.vtbl = lbl_1_data_130;
        fn_1_295BC(&dust->part, 0);
        fn_1_21D90(&dust->listener, 0);
        if (del > 0) {
            fn_1_1812C(dust);
        }
    }
    return dust;
}

/* The dust's update: gone once no particle is left. */
void fn_1_1F9C(M737_DUST *dust)
{
    HU3D_PARTICLE *particle = fn_1_29634(&dust->part);
    if (particle->dataCnt == 0) {
        M737_DUST *p = dust;
        if (p) {
            M737_VDEL(p, 1);
        }
    }
}

/* The dust's particle hook: spread out and slow down, growing; fade in, then out. */
void fn_1_2014(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;
    s32 live = 0;
    HU3D_PARTICLE_DATA *p = particle->data;
    s32 a;

    for (; p != end; p++) {
        if (p->time >= 2) {
            continue;
        }
        PSVECAdd(&p->vel, &p->pos, &p->pos);
        p->vel.x *= 0.9f;
        p->vel.z *= 0.9f;
        p->scale += 0.16666666666666666;
        a = p->color.a;
        if (p->time == 0) {
            a += 8;
            if (a > 0x80) {
                a = 0x80;
                p->time++;
            }
        }
        else if (p->time == 1) {
            a -= p->parManId;
            if (a < 0) {
                a = 0;
                p->scale = 0.0f;
                p->time++;
            }
        }
        p->color.a = a;
        live++;
    }
    particle->dataCnt = live;
}

/* The bubbles' particle hook. */
void fn_1_2154(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M737_BUBBLES *b = particle->work;
    fn_1_24D8(b);
}

/* A new bubble near the place, of a random colour. */
static inline void M737_BubbleNew(M737_BUBBLES *b, HU3D_PARTICLE_DATA *p)
{
    u32 c;

    p->time = 0;
    p->parManId = (fn_1_29850() & 0xF) + 7;
    p->pos.x = b->pos.x + fn_1_298FC(50.0f);
    p->pos.y = b->pos.y;
    p->pos.z = b->pos.z + fn_1_298FC(50.0f);
    p->scale = 100.0f * (0.2f + fn_1_298FC(0.2f));
    p->zRot = 0.017453292f * fn_1_298FC(360.0f);
    c = fn_1_29850();
    p->color.r = c;
    p->color.g = c >> 8;
    p->color.b = c >> 16;
    p->color.a = 0;
}

/* Bubbles at pos (128 particles), hidden until started. */
M737_BUBBLES *fn_1_2198(M737_BUBBLES *b, HuVecF *pos)
{
    s16 id;

    b->active = 0;
    b->stop = 0;
    b->anim = ((ANIMDATA **)lbl_1_bss_14->anims.data)[2];
    id = Hu3DParticleCreate(b->anim, 128);
    b->particle = Hu3DData[id].hookData;
    b->particle->work = b;
    Hu3DParticleHookSet(id, fn_1_2154);
    Hu3DParticleColSet(id, 0xFF, 0xFF, 0xFF);
    Hu3DParticleTPLvlSet(id, 0.0f);
    Hu3DParticleBlendModeSet(id, 1);
    Hu3DParticleHookSet(id, fn_1_2154);
    Hu3DModelLayerSet(id, 5);
    Hu3DModelCameraSet(id, 3);
    Hu3DModelPosSet(id, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(id, 0.0f, 0.0f, 0.0f);
    b->pos.x = pos->x;
    b->pos.y = pos->y;
    b->pos.z = pos->z;
    b->drift.x = 0.0f;
    b->drift.y = 0.0f;
    b->drift.z = 0.0f;
    b->id = id;
    return b;
}

M737_BUBBLES *fn_1_2358(M737_BUBBLES *b, s16 del)
{
    if (b) {
        b->particle->work = NULL;
        Hu3DModelKill(b->id);
        if (del > 0) {
            fn_1_1812C(b);
        }
    }
    return b;
}

void fn_1_23B8(M737_BUBBLES *b, HU3D_PARTICLE_DATA *p)
{
    M737_BubbleNew(b, p);
}

/* The bubbles: fade in, then out, spinning as they sink; once stopped and all gone, hidden. */
void fn_1_24D8(M737_BUBBLES *b)
{
    HU3D_MODEL *model;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *p;
    u8 allGone;
    s32 i;
    s32 a;

    if (!b->active) {
        return;
    }
    model = &Hu3DData[b->id];
    particle = b->particle;
    allGone = 1;
    p = particle->data;
    for (i = 0; i < particle->maxCnt; i++, p++) {
        if (p->time == 0xFF) {
            if (b->stop) {
                continue;
            }
            M737_BubbleNew(b, p);
        }
        a = p->color.a;
        if (p->time == 0) {
            a += p->parManId;
            if (a > 0xFF) {
                a = 0xFF;
                p->time++;
            }
        }
        else {
            a -= p->parManId;
            if (a < 0) {
                a = 0;
                p->time = 0xFF;
            }
        }
        p->color.a = a;
        p->zRot += 0.017453292f;
        p->pos.y -= 1.6666666666666667;
        allGone = 0;
    }
    if (allGone == 1) {
        b->stop = 1;
        Hu3DModelAttrSet(b->id, 1);
    }
    (void)model;
}

/* Move the bubbles to pos and show them. */
void fn_1_2704(M737_BUBBLES *b, HuVecF *pos)
{
    b->pos.x = pos->x;
    b->pos.y = pos->y;
    b->pos.z = pos->z;
    b->active = 1;
    b->stop = 0;
    Hu3DModelAttrReset(b->id, 1);
}

void fn_1_276C(M737_BUBBLES *b, HuVecF *drift)
{
    b->drift.x = drift->x;
    b->drift.y = drift->y;
    b->drift.z = drift->z;
}

/* Start the bubbles at pos with every bubble new, at a random alpha. */
void fn_1_2788(M737_BUBBLES *b, HuVecF *pos)
{
    HU3D_PARTICLE *particle = b->particle;
    HU3D_PARTICLE_DATA *p = particle->data;
    s32 i;

    b->active = 1;
    b->stop = 0;
    b->pos.x = pos->x;
    b->pos.y = pos->y;
    b->pos.z = pos->z;
    for (i = 0; i < particle->maxCnt; i++, p++) {
        M737_BubbleNew(b, p);
        p->color.a = M737_ABS((u8)fn_1_29850());
    }
}

void fn_1_291C(M737_BUBBLES *b)
{
    b->stop = 1;
}

/* A new steam puff at the vent. */
static inline s32 M737_SteamNew(HU3D_PARTICLE_DATA *p)
{
    p->vel.x = 0.0f;
    p->vel.y = 0.0f;
    p->vel.z = 0.0f;
    p->scale = 50.0f;
    p->pos.x = fn_1_29934(-50.0f, 50.0f);
    p->pos.y = 0.5f * p->scale;
    p->pos.z = fn_1_29934(-50.0f, 50.0f);
    p->time = 0;
    p->parManId = 0.5f * (7.0f + fn_1_298FC(15.0f));
    p->zRot = fn_1_298FC(6.2831855f);
    p->color.a = 0;
    return 0;
}

s32 fn_1_2928(HU3D_PARTICLE_DATA *p)
{
    return M737_SteamNew(p);
}

/* Steam at pos (16 particles, blue-grey, additive). */
M737_STEAM *fn_1_2A50(M737_STEAM *steam, ANIMDATA *anim, HuVecF *pos)
{
    HU3D_PARTICLE_DATA *p;
    HU3D_PARTICLE_DATA *end;

    fn_1_21CB4(&steam->listener, 6);
    fn_1_29520(&steam->part, fn_1_2CE8, anim, 16);
    steam->listener.vtbl = lbl_1_data_120;
    Hu3DParticleColSet((steam ? &steam->part : (M737_PARTICLE *)NULL)->model.id, 0x40, 0x40, 0xE0);
    Hu3DParticleBlendModeSet((steam ? &steam->part : (M737_PARTICLE *)NULL)->model.id, 1);
    fn_1_261C4(&steam->part.model, 2);
    fn_1_261FC(&steam->part.model, 2);
    fn_1_25F50(&steam->part.model, pos);
    p = fn_1_2966C(&steam->part);
    end = fn_1_296BC(&steam->part);
    for (; p != end; p++) {
        M737_SteamNew(p);
        p->color.a = 0xFF;
    }
    return steam;
}

M737_STEAM *fn_1_2C74(M737_STEAM *steam, s16 del)
{
    if (steam) {
        steam->listener.vtbl = lbl_1_data_120;
        fn_1_295BC(&steam->part, 0);
        fn_1_21D90(&steam->listener, 0);
        if (del > 0) {
            fn_1_1812C(steam);
        }
    }
    return steam;
}

void fn_1_2CE4(M737_STEAM *steam)
{
}

/* The steam's particle hook. */
void fn_1_2CE8(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M737_STEAM *steam = particle->work;
    fn_1_2D38(steam, model, particle, mtx);
}

/* The steam: up to ten spent puffs start again each frame; each fades in, then out, shrinks,
 * rises under negative gravity (capped) and draws in toward the vent. */
void fn_1_2D38(M737_STEAM *steam, HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *p = particle->data;
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;
    s32 budget = 10;
    HU3D_PARTICLE_DATA *q = particle->data;
    HU3D_PARTICLE_DATA *qend = particle->data + particle->maxCnt;

    for (; q != qend; q++) {
        if (!(q->scale > 0.0f)) {
            M737_SteamNew(q);
            if (--budget < 0) {
                break;
            }
        }
    }
    for (; p != end; p++) {
        float vy;
        float dy;
        switch (p->time) {
            case 0:
                M737_SteamNew(p);
                p->time++;
            case 1:
                p->color.a += p->parManId;
                if (p->color.a < 0xE6) {
                    break;
                }
                p->color.a = 0xFF;
                p->time++;
            case 2:
                p->color.a -= p->parManId;
                if (p->color.a <= 0xF) {
                    p->color.a = 0;
                    p->time = 0;
                }
                break;
        }
        p->scale -= 0.08333333333333333;
        if (p->scale < 0.0f) {
            p->scale = 0.0f;
        }
        vy = p->vel.y;
        p->vel.y += 0.5f * lbl_1_bss_10;
        if (p->vel.y > 2.0f * lbl_1_bss_10) {
            p->vel.y = 3.0f * lbl_1_bss_10;
        }
        dy = 0.5f * (vy + p->vel.y);
        p->pos.y += dy;
        p->pos.x *= 0.95f;
        p->pos.z *= 0.95f;
    }
}

/* A new spark from the centre: thrown out and up, of a random colour. */
static inline s32 M737_SparkNew(HU3D_PARTICLE_DATA *p)
{
    float a = fn_1_29934(-3.1415927f, 3.1415927f);
    p->vel.x = 0.016666666666666666 * (100.0 * (2.0 * cos(a)));
    p->vel.y = 0.016666666666666666 * (100.0f * (1.0f + fn_1_298FC(5.0f)));
    p->vel.z = 0.016666666666666666 * (100.0 * (2.0 * sin(a)));
    p->pos.x = 0.0f;
    p->pos.y = 100.0f * fn_1_29934(0.0f, 0.5f);
    p->pos.z = 0.0f;
    p->scale = 100.0f * (0.3f + fn_1_298FC(0.4f));
    p->zRot = 0.017453292f * fn_1_298FC(360.0f);
    p->pos.x = 0.0f;
    p->pos.y = 0.0f;
    p->pos.z = 0.0f;
    p->time = 0;
    p->parManId = 0.5f * (7.0f + fn_1_298FC(15.0f));
    p->zRot = fn_1_298FC(6.2831855f);
    {
        u32 c = fn_1_29850();
        p->color.r = c;
        p->color.g = c >> 8;
        p->color.b = c >> 16;
    }
    p->color.a = 0xFF;
    return 0;
}

s32 fn_1_3184(HU3D_PARTICLE_DATA *p)
{
    return M737_SparkNew(p);
}

/* A burst of sparks at pos (32 particles, orange, additive). */
M737_SPARKS *fn_1_3414(M737_SPARKS *s, ANIMDATA *anim, HuVecF *pos)
{
    HU3D_PARTICLE_DATA *p;
    HU3D_PARTICLE_DATA *end;
    HU3D_PARTICLE *particle;

    fn_1_21CB4(&s->listener, 6);
    fn_1_29520(&s->part, fn_1_38AC, anim, 32);
    s->listener.vtbl = lbl_1_data_110;
    Hu3DParticleColSet((s ? &s->part : (M737_PARTICLE *)NULL)->model.id, 0xE0, 0x60, 0x30);
    Hu3DParticleBlendModeSet((s ? &s->part : (M737_PARTICLE *)NULL)->model.id, 1);
    fn_1_261C4(&s->part.model, 4);
    fn_1_261FC(&s->part.model, 3);
    fn_1_25F50(&s->part.model, pos);
    p = fn_1_2966C(&s->part);
    end = fn_1_296BC(&s->part);
    for (; p != end; p++) {
        M737_SparkNew(p);
    }
    particle = fn_1_29634(s ? &s->part : (M737_PARTICLE *)NULL);
    particle->dataCnt = 1;
    return s;
}

M737_SPARKS *fn_1_37AC(M737_SPARKS *s, s16 del)
{
    if (s) {
        s->listener.vtbl = lbl_1_data_110;
        fn_1_295BC(&s->part, 0);
        fn_1_21D90(&s->listener, 0);
        if (del > 0) {
            fn_1_1812C(s);
        }
    }
    return s;
}

/* The sparks' update: gone once no spark is left. */
void fn_1_381C(M737_SPARKS *s)
{
    HU3D_PARTICLE *particle = fn_1_29634(s ? &s->part : (M737_PARTICLE *)NULL);
    if (particle->dataCnt == 0) {
        M737_SPARKS *p = s;
        if (p) {
            M737_VDEL(p, 1);
        }
    }
}

/* The sparks' particle hook. */
void fn_1_38AC(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M737_SPARKS *s = particle->work;
    fn_1_38FC(s, model, particle, mtx);
}

/* The sparks: fall under gravity, spinning and slowing, until below -300; then fade out. */
void fn_1_38FC(M737_SPARKS *s, HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *p = particle->data;
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;

    particle->dataCnt = 0;
    for (; p != end; p++) {
        if (p->time >= 2) {
            continue;
        }
        if (p->time == 0) {
            if (p->pos.y > -300.0f) {
                float vy = p->vel.y;
                float dy;
                p->vel.y += -lbl_1_bss_10;
                dy = 0.5f * (vy + p->vel.y);
                p->zRot += 0.017453292f;
                p->vel.x *= 0.99f;
                p->vel.z *= 0.99f;
                p->pos.x += p->vel.x;
                p->pos.y += dy;
                p->pos.z += p->vel.z;
            }
            else {
                p->time++;
            }
        }
        else if (p->time == 1) {
            s32 a = p->color.a - 16;
            if (a < 0) {
                a = 0;
                p->time++;
            }
            p->color.a = a;
        }
        particle->dataCnt++;
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

/* Vector destructor. */
M737_VECTOR *fn_1_3AC8(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M737_VecData(vec)) {
            M737_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* vector<u8>(num, *value) */
void fn_1_3B4C(M737_VECTOR *vec, u32 num, void *value)
{
    u8 *data;
    s8 *p;
    u32 n;

    if (num == 0) {
        return;
    }
    if (num > M737_VecMaxU8(vec)) {
        fprintf(M737_STDERR, "vector length error\n");
        fn_800F6464();
    }
    data = fn_1_1802C(num);
    if (data == NULL) {
        fprintf(M737_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    vec->data = data;
    vec->size = num;
    vec->cap = num;
    for (n = num, p = vec->data; n != 0; n--) {
        *p++ = *(s8 *)value;
    }
}

/* File 1's static initialiser: the gravity per frame squared. */
void fn_1_3C44(void)
{
    lbl_1_bss_10 = 0.016666666666666666 * (0.016666666666666666 * lbl_1_data_10C);
}
