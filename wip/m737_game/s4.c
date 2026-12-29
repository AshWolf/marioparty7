/* ---- file 4: the stage camera and the players ---- */

/* A camera easing toward a goal position and target (0x3C). */
typedef struct M737_EASECAM_s {
    M737_CAMERA cam; /* 0x00 */
    HuVecF pos; /* 0x24 */
    HuVecF target; /* 0x30 */
} M737_EASECAM;

/* The stage camera (0x98, event id 8): Hu3D camera 2 looks at the stage, and camera 1 renders its
 * reflection in the floor (a second copy of the stage model). */
typedef struct M737_STAGECAM_s {
    M737_LISTENER listener; /* 0x00 */
    M737_MODEL model; /* 0x10 */
    u8 pad12[2];
    M737_EASECAM view; /* 0x14 */
    u8 pad50[0x10];
    M737_CAMERA mirror; /* 0x60 */
    M737_EVDISPATCH disp; /* 0x84 */
    M737_PTMF state; /* 0x8C */
} M737_STAGECAM;

/* The stick and buttons a controller reads each frame. */
typedef struct M737_INPUT_s {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float mag; /* 0x08 */
    u32 btn; /* 0x0C: pressed this frame */
    u32 btnHeld; /* 0x10 */
} M737_INPUT;

typedef struct M737_GPLAYER_s M737_GPLAYER;

/* A controller: fills its input each frame (vtbl[3]); vtbl[4] resets it. */
typedef struct M737_CTRL_s {
    void **vtbl; /* 0x00 */
    M737_INPUT input; /* 0x04 */
    u32 pad18[2]; /* 0x18 */
    M737_GPLAYER *player; /* 0x20 */
    M737_COMPAD pad; /* 0x24 */
} M737_CTRL;

/* A player (0x90, event id 2). The two teams are a player and their partner (slots 0-1 and
 * 2-3); a player picks up crates and drops them on the board to score. */
struct M737_GPLAYER_s {
    M737_LISTENER listener; /* 0x00 */
    s16 model; /* 0x10 */
    s16 charModel; /* 0x12 */
    s32 playerNo; /* 0x14 */
    MGPLAYER *actor; /* 0x18 */
    M737_CTRL *ctrl; /* 0x1C */
    HuVecF pos; /* 0x20 */
    HuVecF rot; /* 0x2C */
    float rotY; /* 0x38 */
    u8 pad3C[0xC];
    u8 idle; /* 0x48 */
    u8 pad49[3];
    s32 hits; /* 0x4C */
    u8 free; /* 0x50: not holding a crate */
    u8 match; /* 0x51: the crate held is the one asked for */
    u8 pad52[2];
    s32 want; /* 0x54: the kind of the crate held, or -1 */
    u8 grab; /* 0x58 */
    u8 done; /* 0x59 */
    u8 pad5A[2];
    struct M737_CRATE_s *crate; /* 0x5C */
    s32 slot; /* 0x60 */
    s32 team; /* 0x64 */
    M737_EVDISPATCH disp; /* 0x68 */
    M737_PTMF state; /* 0x70 */
    s32 stateNo; /* 0x7C */
    u32 motNo; /* 0x80 */
    M737_VECTOR mots; /* 0x84: s16 motion ids */
};

static inline void M737_Bind4(M737_EVDISPATCH *disp, M737_PTMF ptmf, void *obj, s32 key)
{
    M737_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_85D8(disp, &bound, key);
}

static inline void M737_Bind5(M737_EVDISPATCH *disp, M737_PTMF ptmf, void *obj, s32 key)
{
    M737_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_C410(disp, &bound, key);
}

/* The player states, filled in on first use: 0 idle, 1 waiting, 2 landing, 3 reset, 4 playing,
 * 5 none, 6 result motion, 7 grabbing, 8 finished. */
static inline M737_PTMF *M737_PlayerStates(void)
{
    if (!lbl_1_bss_58) {
        ((M737_PTMF *)lbl_1_data_454)[0] = lbl_1_data_3E8;
        ((M737_PTMF *)lbl_1_data_454)[1] = lbl_1_data_3F4;
        ((M737_PTMF *)lbl_1_data_454)[2] = lbl_1_data_400;
        ((M737_PTMF *)lbl_1_data_454)[3] = lbl_1_data_40C;
        ((M737_PTMF *)lbl_1_data_454)[4] = lbl_1_data_418;
        ((M737_PTMF *)lbl_1_data_454)[5] = lbl_1_data_424;
        ((M737_PTMF *)lbl_1_data_454)[6] = lbl_1_data_430;
        ((M737_PTMF *)lbl_1_data_454)[7] = lbl_1_data_43C;
        ((M737_PTMF *)lbl_1_data_454)[8] = lbl_1_data_448;
        lbl_1_bss_58 = 1;
    }
    return (M737_PTMF *)lbl_1_data_454;
}

static inline void M737_PlayerState(M737_GPLAYER *gp, s32 no)
{
    gp->state = M737_PlayerStates()[no];
    gp->stateNo = no;
}

/* Play one of the player's motions unless it is already playing (fn_1_AC7C, inlined). */
static inline void M737_PlayerMot(M737_GPLAYER *gp, u32 no, u8 loop, float shift)
{
    if (gp->motNo != no) {
        s16 mot = *fn_1_BF00(&gp->mots, no);
        Hu3DModelAttrSet(gp->model, HU3D_MOTATTR | 2);
        CharMotionShiftSet(gp->charModel, mot, 0.0f, shift, loop == 0 ? 0 : HU3D_MOTATTR_LOOP);
        CharMotionSpeedSet(gp->charModel, 1.0f);
        gp->motNo = no;
    }
}

/* Make a player's controller: the computer for a computer player, otherwise its pad. */
static inline M737_CTRL *M737_CtrlCreate(M737_GPLAYER *gp, s32 playerNo)
{
    M737_CTRL *ctrl;
    if (GwPlayerConf[playerNo].type != 0) {
        ctrl = fn_1_1802C(0x10C);
        if (ctrl) {
            ctrl = (M737_CTRL *)fn_1_380(ctrl, gp, GwPlayerConf[playerNo].comDif);
        }
        return ctrl;
    }
    else {
        ctrl = fn_1_1802C(0x4C);
        if (ctrl) {
            ctrl = (M737_CTRL *)fn_1_80(ctrl, gp);
        }
        return ctrl;
    }
}

/* The stage camera: camera 1 is a quarter of the screen (it renders the floor reflection) and
 * camera 2 the whole screen; both start at camera 1's position. */
M737_STAGECAM *fn_1_7D64(M737_STAGECAM *sc)
{
    HU3D_CAMERA *cam;
    HuVecF pos;
    HuVecF up;
    HuVecF dir;
    HuVecF normal;
    HuVecF refl;
    HuVecF target;

    fn_1_21CB4(&sc->listener, 8);
    sc->listener.vtbl = lbl_1_data_36C;
    fn_1_25984(&sc->model, 0x730000);
    fn_1_20FE4(&sc->disp, 0);
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 80.0f, 1.0f, 3000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 320.0f, 240.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 320, 240);
    fn_1_19590(&sc->mirror);
    Hu3DCameraCreate(2);
    Hu3DCameraViewportSet(2, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(2, 0, 0, 640, 480);
    fn_1_25E30(&sc->model, 1);
    Hu3DModelCameraInfoSet(sc->model.id, 2);
    fn_1_19590(&sc->view.cam);
    cam = &Hu3DCamera[1];
    sc->view.pos = cam->pos;
    sc->view.cam.pos = sc->view.pos;
    sc->view.cam.up = cam->up;
    sc->view.target = cam->target;
    sc->view.cam.target = sc->view.target;
    fn_1_19748(&sc->view.cam, 2);
    pos = lbl_1_rodata_2C0;
    up = lbl_1_rodata_2CC;
    PSVECSubtract(&sc->view.target, &sc->view.pos, &dir);
    PSVECNormalize(&dir, &dir);
    normal = lbl_1_rodata_2D8;
    C_VECReflect(&dir, &normal, &refl);
    PSVECAdd(&pos, &refl, &target);
    sc->mirror.pos = pos;
    sc->mirror.up = up;
    sc->mirror.target = target;
    fn_1_19748(&sc->mirror, 1);
    M737_Bind4(&sc->disp, lbl_1_data_348, sc, 9);
    M737_SETSTATE(sc, lbl_1_data_354);
    return sc;
}

/* Model destructor. */
M737_MODEL *fn_1_8170(M737_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            fn_1_25DE8(model, -1);
        }
        if (del > 0) {
            fn_1_1812C(model);
        }
    }
    return model;
}

/* The stage camera's update: run its state and apply the view to camera 2. */
void fn_1_81D0(M737_STAGECAM *sc)
{
    if (fn_1_17EE4(&sc->state)) {
        M737_CALLPTMF1(sc->state, sc);
    }
    fn_1_19748(&sc->view.cam, 2);
}

void fn_1_8224(M737_STAGECAM *sc)
{
}

/* Stage camera state: follow the goal. */
void fn_1_8228(M737_STAGECAM *sc)
{
    fn_1_846C(sc, 1.0f);
}

/* Event 9: move to the result view (and its reflection). */
void fn_1_825C(M737_STAGECAM *sc, M737_EVMSG *msg)
{
    HuVecF from;
    HuVecF to;
    HuVecF pos;
    HuVecF up;
    HuVecF dir;
    HuVecF normal;
    HuVecF refl;
    HuVecF target;

    from.x = 0.0f;
    from.y = 1200.0f;
    from.z = 900.0f;
    to.x = 0.0f;
    to.y = 200.0f;
    to.z = 150.0f;
    pos = lbl_1_rodata_308;
    up = lbl_1_rodata_314;
    PSVECSubtract(&to, &from, &dir);
    PSVECNormalize(&dir, &dir);
    normal = lbl_1_rodata_320;
    C_VECReflect(&dir, &normal, &refl);
    PSVECAdd(&pos, &refl, &target);
    sc->mirror.pos = pos;
    sc->mirror.up = up;
    sc->mirror.target = target;
    fn_1_19748(&sc->mirror, 1);
    sc->view.pos.x = 0.0f;
    sc->view.pos.y = 900.0f;
    sc->view.pos.z = 1300.0f;
    sc->view.target.x = 0.0f;
    sc->view.target.y = 200.0f;
    sc->view.target.z = 50.0f;
    M737_SETSTATE(sc, lbl_1_data_360);
}

/* Ease the camera toward its goal. */
void fn_1_846C(M737_STAGECAM *sc, float rate)
{
    M737_EASECAM *view = &sc->view;
    HuVecF *pos = &view->cam.pos;
    HuVecF *target = &view->cam.target;

    pos->x += rate * (view->pos.x - pos->x);
    pos->y += rate * (view->pos.y - pos->y);
    pos->z += rate * (view->pos.z - pos->z);
    target->x += rate * (view->target.x - target->x);
    target->y += rate * (view->target.y - target->y);
    target->z += rate * (view->target.z - target->z);
}

/* Delete the stage camera. */
M737_STAGECAM *fn_1_8544(M737_STAGECAM *sc, s16 del)
{
    if (sc) {
        sc->listener.vtbl = lbl_1_data_36C;
        fn_1_21078(&sc->disp, -1);
        if (&sc->model && &sc->model) {
            fn_1_25DE8(&sc->model, -1);
        }
        fn_1_21D90(&sc->listener, 0);
        if (del > 0) {
            fn_1_1812C(sc);
        }
    }
    return sc;
}

/* Register a member-function handler with a dispatcher (this file's first copy). */
void fn_1_85D8(M737_EVDISPATCH *disp, M737_BOUND *bound, s32 key)
{
    M737_PTMFHANDLER *handler = fn_1_1802C(sizeof(M737_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_F4;
        handler->vtbl = lbl_1_data_37C;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_211B8(disp, (M737_EVHANDLER *)handler, key);
}

M737_PTMFHANDLER *fn_1_8688(M737_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_37C;
        if (handler) {
            handler->vtbl = lbl_1_data_F4;
        }
        if (del > 0) {
            fn_1_1812C(handler);
        }
    }
    return handler;
}

void fn_1_86F4(M737_PTMFHANDLER *handler, M737_EVMSG *msg)
{
    M737_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

M737_CTRL *fn_1_8740(M737_GPLAYER *gp, s32 playerNo)
{
    return M737_CtrlCreate(gp, playerNo);
}

/* A player: its slot comes from where its number stands in order (slots 0-1 are team 0, 2-3 team
 * 1), it starts at its slot's place high above the stage and drops in when the game starts. */
M737_GPLAYER *fn_1_8808(M737_GPLAYER *gp, s32 playerNo, s32 *order)
{
    HuVecF start[4];
    s32 slot;
    M737_BOARD *board;
    M737_CTRL *ctrl;
    MGACTOR_PARAM param;

    fn_1_21CB4(&gp->listener, 2);
    gp->listener.vtbl = lbl_1_data_4C0;
    gp->playerNo = playerNo;
    gp->ctrl = NULL;
    gp->idle = 0;
    gp->hits = 0;
    gp->free = 1;
    gp->match = 0;
    gp->want = -1;
    gp->grab = 0;
    gp->done = 0;
    fn_1_20FE4(&gp->disp, 0);
    gp->motNo = -1;
    M737_VecInit(&gp->mots);
    memcpy(start, &lbl_1_rodata_348, sizeof(start));
    for (slot = 0; slot < 4; slot++) {
        if (playerNo == order[slot]) {
            break;
        }
    }
    gp->slot = slot;
    if (gp->slot < 2) {
        gp->team = 0;
    }
    else {
        gp->team = 1;
    }
    board = lbl_1_bss_0;
    fn_1_7924(board, playerNo, gp->team);
    fn_1_7944(board, playerNo, gp->slot);
    gp->pos = start[gp->slot];
    M737_Bind5(&gp->disp, lbl_1_data_394, gp, 2);
    M737_Bind5(&gp->disp, lbl_1_data_3A0, gp, 4);
    M737_Bind5(&gp->disp, lbl_1_data_3AC, gp, 5);
    M737_Bind5(&gp->disp, lbl_1_data_3B8, gp, 6);
    M737_Bind5(&gp->disp, lbl_1_data_3C4, gp, 8);
    M737_Bind5(&gp->disp, lbl_1_data_3D0, gp, 9);
    M737_Bind5(&gp->disp, lbl_1_data_3DC, gp, 10);
    ctrl = M737_CtrlCreate(gp, playerNo);
    if (gp->ctrl != ctrl) {
        M737_CTRL *old = gp->ctrl;
        if (old) {
            ((void *(*)(void *, s16))old->vtbl[2])(old, 1);
        }
        gp->ctrl = ctrl;
    }
    param.height = 150.0f;
    param.radius = 60.000004f;
    param.param = playerNo;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = (COL_NARROW_HOOK)fn_1_9184;
    param.correctHook = NULL;
    gp->actor = MgPlayerCreate(playerNo, &param, 0x10, 2, 0x33, NULL);
    gp->model = gp->actor->actor->mdlId;
    gp->charModel = gp->actor->charNo;
    Hu3DModelLayerSet(gp->model, 5);
    Hu3DModelCameraSet(gp->model, 3);
    CharEffectLayerSet(4);
    CharModelVoiceFlagSet(gp->charModel, 1);
    fn_1_AB74(gp);
    gp->rotY = 0.0f;
    gp->rot.x = 0.0f;
    gp->rot.y = 0.0f;
    gp->rot.z = 0.0f;
    MgActorPosSet(gp->actor->actor, &gp->pos);
    MgActorRotYSet(gp->actor->actor, gp->rotY);
    Hu3DModelRotSet(gp->model, 0.0f, gp->rotY, 0.0f);
    fn_1_AB40(gp);
    MgPlayerDespawn(gp->actor);
    MgPlayerVibrateCreate(gp->actor);
    fn_1_AC7C(gp, 0, 1, 8.0f);
    fn_1_920C(gp, 1);
    fn_1_78E8(board, gp->playerNo, (s32)gp);
    return gp;
}

/* Delete a player. */
M737_GPLAYER *fn_1_9088(M737_GPLAYER *gp, s16 del)
{
    if (gp) {
        gp->listener.vtbl = lbl_1_data_4C0;
        MgPlayerColDisable(gp->actor->actor);
        if (&gp->mots && &gp->mots && &gp->mots && M737_VecData(&gp->mots)) {
            M737_VecFree(&gp->mots);
        }
        fn_1_21078(&gp->disp, -1);
        if (&gp->ctrl) {
            M737_CTRL *ctrl = gp->ctrl;
            if (ctrl) {
                ((void *(*)(void *, s16))ctrl->vtbl[2])(ctrl, 1);
            }
        }
        fn_1_21D90(&gp->listener, 0);
        if (del > 0) {
            fn_1_1812C(gp);
        }
    }
    return gp;
}

/* The players' narrow collision hook: a player bumping another counts a hit for the other. */
BOOL fn_1_9184(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    M737_GPLAYER *other;

    if (b->type != 0) {
        return FALSE;
    }
    other = (M737_GPLAYER *)fn_1_78F8(lbl_1_bss_0, b->paramB);
    fn_1_91FC(other);
    return TRUE;
}

void fn_1_91FC(M737_GPLAYER *gp)
{
    gp->hits++;
}

void fn_1_920C(M737_GPLAYER *gp, s32 no)
{
    M737_PlayerState(gp, no);
}

/* The player's update: keep the actor and the model at the player's position around its state. */
void fn_1_93CC(M737_GPLAYER *gp)
{
    MgActorPosGet(gp->actor->actor, &gp->pos);
    if (fn_1_17EE4(&gp->state)) {
        M737_CALLPTMF1(gp->state, gp);
    }
    MgActorPosSetRaw(gp->actor->actor, &gp->pos);
    Hu3DModelPosSetV(gp->model, &gp->pos);
}

/* Whether a point is within reach of the player (100 across, 125 deep). */
u8 fn_1_9440(M737_GPLAYER *gp, HuVecF *pos)
{
    HuVecF d;
    float dx;
    float dz;

    PSVECSubtract(&gp->pos, pos, &d);
    dx = d.x < 0.0f ? -d.x : d.x;
    if (dx > 100.0f) {
        return FALSE;
    }
    dz = d.z < 0.0f ? -d.z : d.z;
    if (dz > 125.0f) {
        return FALSE;
    }
    return TRUE;
}

/* Push two players apart to 140 units, half each; the first one counts a hit. */
void fn_1_9524(M737_GPLAYER *gp, M737_GPLAYER *other)
{
    HuVecF otherPos = other->pos;
    HuVecF d;
    HuVecF half;
    HuVecF back;
    float len;

    PSVECSubtract(&gp->pos, &otherPos, &d);
    if (0.0f != d.x || 0.0f != d.z) {
        len = PSVECMag(&d);
        if (len < 140.0f) {
            PSVECScale(&d, &d, (140.0f - len) / len);
            PSVECScale(&d, &half, 0.5f);
            PSVECScale(&d, &back, -0.5f);
            PSVECAdd(&half, &gp->pos, &gp->pos);
            PSVECAdd(&back, &otherPos, &otherPos);
            other->pos = otherPos;
            gp->hits++;
        }
    }
}

/* Look for a crate within reach that nobody carries: mark it as this player's target, and when
 * grabbing, pick it up (noting whether it is the kind asked for). */
u8 fn_1_96B0(M737_GPLAYER *gp)
{
    M737_BOARD *board = lbl_1_bss_0;
    M737_VECTOR crates;
    s32 n;
    s32 i;

    M737_VecInit(&crates);
    fn_1_22900(3, &crates);
    n = crates.size;
    for (i = 0; i < n; i++) {
        struct M737_CRATE_s *crate = ((struct M737_CRATE_s **)crates.data)[i];
        if (!crate->carried) {
            HuVecF pos = crate->pos;
            if (crate->gone != 1 && fn_1_9440(gp, &pos)) {
                M737_BOARD *b = lbl_1_bss_0;
                fn_1_7964(b, gp->playerNo, i);
                if (gp->grab == 1) {
                    gp->want = crate->kind;
                    gp->match = fn_1_994C(gp);
                    fn_1_121B8(crate, 1, gp->team);
                    fn_1_7908(b, gp->playerNo, gp->match);
                    gp->crate = crate;
                    if (crates.data) {
                        fn_1_1812C(crates.data);
                    }
                    return TRUE;
                }
                fn_1_121C0(crate, 1, gp->team);
                break;
            }
        }
    }
    if (crates.data) {
        fn_1_1812C(crates.data);
    }
    return FALSE;
}

/* Whether the crate the player holds is the kind the board asks for. */
u8 fn_1_994C(M737_GPLAYER *gp)
{
    s32 kind = fn_1_7880(lbl_1_bss_0);
    u8 match = FALSE;
    if (kind == gp->want) {
        match = TRUE;
    }
    return match;
}

/* Player state 0: idle. */
void fn_1_99B4(M737_GPLAYER *gp)
{
    gp->idle = 1;
}

/* Player state 1: waiting. */
void fn_1_99C0(M737_GPLAYER *gp)
{
}

/* Player state 2: dropping in; on landing, a rumble and wait. */
void fn_1_99C4(M737_GPLAYER *gp)
{
    if (gp->pos.y < 20.0f) {
        omVibrate(gp->playerNo, 20, 7, 3);
        M737_PlayerState(gp, 1);
    }
}

/* Player state 3: clear the hit count. */
void fn_1_9BD4(M737_GPLAYER *gp)
{
    gp->hits = 0;
}

/* Player state 4: playing; the A button grabs (the actor's action flag 0x200). */
void fn_1_9BE0(M737_GPLAYER *gp)
{
    M737_CTRL *ctrl = gp->ctrl;
    u32 btn;
    float mag;

    fn_1_0(ctrl);
    btn = ctrl->input.btn;
    mag = ctrl->input.mag;
    if (MgPlayerColAttrCheck(gp->actor, 0x200)) {
        M737_PlayerState(gp, 7);
    }
}

/* Player state 7: grab whatever crate is in reach, drop it on the board, and play on. */
void fn_1_9E08(M737_GPLAYER *gp)
{
    gp->grab = 1;
    gp->free = 0;
    if (fn_1_96B0(gp)) {
        fn_1_AA20(gp);
    }
    ((void (*)(M737_CTRL *))gp->ctrl->vtbl[4])(gp->ctrl);
    gp->want = -1;
    gp->match = 0;
    gp->free = 1;
    gp->grab = 0;
    M737_PlayerState(gp, 4);
}

/* Player state 8: finished. */
void fn_1_A054(M737_GPLAYER *gp)
{
    gp->free = 1;
    M737_PlayerState(gp, 1);
}

/* Push this player apart from each of the others. */
void fn_1_A218(M737_GPLAYER *gp)
{
    M737_BOARD *board = lbl_1_bss_0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (gp->playerNo != i) {
            M737_GPLAYER *other = (M737_GPLAYER *)fn_1_78F8(board, i);
            HuVecF otherPos = other->pos;
            HuVecF d;
            HuVecF half;
            HuVecF back;
            float len;
            float s;

            PSVECSubtract(&gp->pos, &otherPos, &d);
            if (0.0f != d.x || 0.0f != d.z) {
                len = PSVECMag(&d);
                if (len < 140.0f) {
                    s = (140.0f - len) / len;
                    PSVECScale(&d, &d, s);
                    PSVECScale(&d, &half, 0.5f);
                    PSVECScale(&d, &back, -0.5f);
                    PSVECAdd(&half, &gp->pos, &gp->pos);
                    PSVECAdd(&back, &otherPos, &otherPos);
                    other->pos = otherPos;
                    gp->hits++;
                }
            }
        }
    }
}

/* The result for a player: their team won (motion 2) or not (motion 3), then the result state. */
void fn_1_A3F0(M737_GPLAYER *gp, s32 winner)
{
    fn_1_AB40(gp);
    gp->motNo = -1;
    if (winner == -1) {
        fn_1_AC7C(gp, 3, 0, 8.0f);
        M737_PlayerState(gp, 6);
    }
    else {
        if (winner == gp->team) {
            fn_1_AC7C(gp, 2, 0, 8.0f);
        }
        else {
            fn_1_AC7C(gp, 3, 0, 8.0f);
        }
        M737_PlayerState(gp, 6);
    }
}

/* Player state 6: when the result motion ends, stand. */
void fn_1_A814(M737_GPLAYER *gp)
{
    if (CharMotionEndCheck(gp->charModel)) {
        fn_1_AC7C(gp, 0, 1, 8.0f);
        M737_PlayerState(gp, 1);
    }
}

/* Drop the crate held on the board: one the board asked for scores a point for the team. */
void fn_1_AA20(M737_GPLAYER *gp)
{
    struct M737_CRATE_s *crate;
    u8 gone;

    fn_1_121B8(gp->crate, 0, gp->team);
    crate = gp->crate;
    gone = crate->match;
    if (gp->match == 1 && gone == 0) {
        fn_1_127BC(gp->crate, gp->slot);
        omVibrate(gp->playerNo, 20, 4, 4);
        fn_1_1C8DC(2, 2, (s32)&gp->pos, 0.0f);
        fn_1_7888(lbl_1_bss_0, gp->team);
        fn_1_15214(2, 0x610, &gp->pos);
    }
    fn_1_127AC(gp->crate);
}

/* Player state 5. */
void fn_1_AB00(M737_GPLAYER *gp)
{
}

void fn_1_AB04(M737_GPLAYER *gp)
{
    gp->motNo = -1;
    MgPlayerAttrReset(gp->actor, 1);
}

void fn_1_AB40(M737_GPLAYER *gp)
{
    MgPlayerAttrSet(gp->actor, 1);
}

/* Load the player's six motions. */
void fn_1_AB74(M737_GPLAYER *gp)
{
    gp->mots.size = 0;
    fn_1_AC08(gp, 0xB00000);
    fn_1_AC08(gp, 0xAA0038);
    fn_1_AC08(gp, 0xB0001D);
    fn_1_AC08(gp, 0xB0001E);
    fn_1_AC08(gp, 0xB0001F);
    fn_1_AC08(gp, 0xAA0031);
    CharMotionDataClose(gp->charModel);
}

void fn_1_AC08(M737_GPLAYER *gp, u32 dataNum)
{
    s16 mot = CharMotionCreate(gp->charModel, dataNum);
    fn_1_BF78(&gp->mots, (s16 *)gp->mots.data + gp->mots.size, 1, &mot);
}

void fn_1_AC7C(M737_GPLAYER *gp, u32 no, u8 loop, float shift)
{
    M737_PlayerMot(gp, no, loop, shift);
}

/* Event 2: spawn the player and let it drop in. */
void fn_1_AD3C(M737_GPLAYER *gp, M737_EVMSG *msg)
{
    Hu3DModelShadowSet(gp->model);
    MgPlayerSpawn(gp->actor, &gp->pos);
    M737_PlayerState(gp, 2);
}

/* Event 4. */
void fn_1_AF30(M737_GPLAYER *gp, M737_EVMSG *msg)
{
    M737_PlayerState(gp, 3);
}

/* Event 5: play. */
void fn_1_B0EC(M737_GPLAYER *gp, M737_EVMSG *msg)
{
    fn_1_7908(lbl_1_bss_0, gp->playerNo, 0);
    gp->want = -1;
    gp->match = 0;
    gp->free = 1;
    gp->grab = 0;
    gp->done = 0;
    MgPlayerSpawn(gp->actor, &gp->pos);
    gp->motNo = -1;
    MgPlayerAttrReset(gp->actor, 1);
    M737_PlayerState(gp, 4);
}

/* Event 6: the round is over. */
void fn_1_B350(M737_GPLAYER *gp, M737_EVMSG *msg)
{
    gp->done = 1;
    gp->free = 0;
    MgPlayerAttrSet(gp->actor, 1);
    M737_PlayerState(gp, 8);
}

/* Clear the player's look (stun, squash and hide). */
void fn_1_B54C(M737_GPLAYER *gp)
{
    MgPlayerModeAttrReset(gp->actor, 0x1F);
    MgPlayerAttrReset(gp->actor, 4);
    Hu3DModelScaleSet(gp->model, 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrReset(gp->model, 1);
    gp->actor->stunType = 0;
    gp->actor->stunTime = 0.0f;
}

/* Event 8: stop. */
void fn_1_B5E4(M737_GPLAYER *gp, M737_EVMSG *msg)
{
    MgPlayerAttrSet(gp->actor, 1);
    M737_PlayerState(gp, 0);
}

/* Event 9: back to the player's place in the result line-up, facing the camera. */
void fn_1_B7D0(M737_GPLAYER *gp, M737_EVMSG *msg)
{
    HuVecF place[4];

    memcpy(place, &lbl_1_rodata_3A4, sizeof(place));
    gp->pos = place[gp->slot];
    MgPlayerDespawn(gp->actor);
    MgActorPosSetHit(gp->actor, &gp->pos);
    MgPlayerModeAttrReset(gp->actor, 0x1F);
    MgPlayerAttrReset(gp->actor, 4);
    Hu3DModelScaleSet(gp->model, 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrReset(gp->model, 1);
    gp->actor->stunType = 0;
    gp->actor->stunTime = 0.0f;
    M737_PlayerMot(gp, 0, 1, 0.0f);
    gp->rotY = 0.0f;
    MgActorRotYSet(gp->actor->actor, gp->rotY);
    Hu3DModelRotSet(gp->model, 0.0f, gp->rotY, 0.0f);
    M737_PlayerState(gp, 1);
}

/* Event 10: the winner (p2 points at it): cheer for the player's team, otherwise droop. */
void fn_1_BB98(M737_GPLAYER *gp, M737_EVMSG *msg)
{
    s32 winner;

    MgPlayerAttrSet(gp->actor, 1);
    winner = *(s32 *)msg->p2;
    if (winner != -1) {
        if (winner == gp->team) {
            fn_1_BC28(gp, 1);
        }
        else {
            fn_1_BC28(gp, 0);
        }
    }
    else {
        fn_1_BC28(gp, 0);
    }
}

/* The win (motion 4, and a win for the player) or the loss (motion 5). */
void fn_1_BC28(M737_GPLAYER *gp, u8 won)
{
    if (won) {
        M737_PlayerMot(gp, 4, 0, 8.0f);
        fn_1_251C8(gp->playerNo);
    }
    else {
        M737_PlayerMot(gp, 5, 0, 8.0f);
    }
}

/* Vector destructor. */
M737_VECTOR *fn_1_BD5C(M737_VECTOR *vec, s16 del)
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
M737_VECTOR *fn_1_BDF0(M737_VECTOR *vec, s16 del)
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

/* Vector destructor. */
M737_VECTOR *fn_1_BE7C(M737_VECTOR *vec, s16 del)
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

/* vector<s16>::at */
s16 *fn_1_BF00(M737_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M737_STDERR, "vector::at index out of range");
        fn_800F6464();
    }
    return (s16 *)vec->data + i;
}

/* vector<s16>::insert(pos, num, *value) */
void fn_1_BF78(M737_VECTOR *vec, s16 *pos, s32 num, s16 *value)
{
    M737_VectorInsert(vec, pos, num, value, sizeof(s16), 0x7FFFFFFF);
}

M737_PTMFHANDLER *fn_1_C328(M737_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_528;
        if (handler) {
            handler->vtbl = lbl_1_data_F4;
        }
        if (del > 0) {
            fn_1_1812C(handler);
        }
    }
    return handler;
}

/* Delete the controller a pointer holds. */
M737_CTRL **fn_1_C394(M737_CTRL **owner, s16 del)
{
    M737_CTRL *ctrl;

    if (owner) {
        ctrl = *owner;
        if (ctrl) {
            ctrl = ((void *(*)(void *, s16))ctrl->vtbl[2])(ctrl, 1);
        }
        if (del > 0) {
            fn_1_1812C(owner);
        }
    }
    return owner;
}

/* Register a member-function handler with a dispatcher (this file's second copy). */
void fn_1_C410(M737_EVDISPATCH *disp, M737_BOUND *bound, s32 key)
{
    M737_PTMFHANDLER *handler = fn_1_1802C(sizeof(M737_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_F4;
        handler->vtbl = lbl_1_data_528;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_211B8(disp, (M737_EVHANDLER *)handler, key);
}

void fn_1_C4C0(M737_PTMFHANDLER *handler, M737_EVMSG *msg)
{
    M737_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* File 4's static initialiser: header constants and the gravity per frame squared. */
void fn_1_C50C(void)
{
    lbl_1_bss_48 = fn_1_6280(2);
    lbl_1_bss_4C = fn_1_626C(3.5);
    lbl_1_bss_50 = fn_1_626C(3.5);
    lbl_1_bss_54 = 0.016666666666666666 * (0.016666666666666666 * lbl_1_data_390);
}
