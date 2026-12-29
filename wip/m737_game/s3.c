/* ---- file 3: the four cheering spectators, the board and ObjectSetup ---- */

/* A spectator at a corner of the stage (0x60, event id 5), with its reflection in the floor. It
 * stands, jumps when the game starts, and cheers (its team won) or droops (lost or a draw) at
 * the end. */
typedef struct M737_FAN_s {
    M737_LISTENER listener; /* 0x00 */
    M737_MOTMODEL model; /* 0x10 */
    HuVecF pos; /* 0x20 */
    HuVecF rot; /* 0x2C */
    u32 motion; /* 0x38 */
    M737_MOTMODEL *mirror; /* 0x3C: the reflection (scaled -1 in y) */
    float time; /* 0x40: seconds */
    float frame; /* 0x44 */
    u8 idle; /* 0x48 */
    u8 pad49[3];
    M737_PTMF state; /* 0x4C */
    M737_EVDISPATCH disp; /* 0x58 */
} M737_FAN;

/* The board (0x1A4, event id 8; its global is lbl_1_bss_0): who aims at which crate, where the
 * 18 crates are, which team holds each and which are still there, and the teams' scores. */
typedef struct M737_BOARD_s {
    M737_LISTENER listener; /* 0x00 */
    s32 unk10; /* 0x10 */
    s32 unk14[4]; /* 0x14 */
    u8 flag24[4]; /* 0x24 */
    s32 unk28[4]; /* 0x28 */
    s32 unk38[4]; /* 0x38 */
    s32 target[4]; /* 0x48: the crate each player is after, or -1 */
    s32 unk58[4]; /* 0x58 */
    HuVecF cratePos[18]; /* 0x68 */
    s32 owner[18]; /* 0x140: the team holding each crate, or -1 */
    u8 present[18]; /* 0x188 */
    u8 pad19A[2];
    s32 score[2]; /* 0x19C */
} M737_BOARD;

/* The crates a team may go for (fn_1_7A78): its own, the free ones, and those held by the other
 * side. */
typedef struct M737_CRATELIST_s {
    u32 pad0; /* 0x00 */
    s32 numOwn; /* 0x04 */
    s32 own[18]; /* 0x08 */
    s32 numFree; /* 0x50 */
    s32 free[18]; /* 0x54 */
    s32 numOther; /* 0x9C */
    s32 other[18]; /* 0xA0 */
} M737_CRATELIST;

static inline void M737_Bind1(M737_EVDISPATCH *disp, M737_PTMF ptmf, void *obj, s32 key)
{
    M737_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_7528(disp, &bound, key);
}

/* Change both the spectator's and its reflection's motion (looped) unless it is already playing;
 * the droop (0x730006) plays slowed down. */
static inline void M737_FanMot(M737_FAN *fan, u32 dataNum, u8 loop)
{
    if (fan->motion != dataNum) {
        fn_1_27994(&fan->model, dataNum, 8.0f, 0.0f, loop == 0 ? 0 : HU3D_MOTATTR_LOOP);
        fn_1_27994(fan->mirror, dataNum, 8.0f, 0.0f, loop == 0 ? 0 : HU3D_MOTATTR_LOOP);
        if (dataNum == 0x730006) {
            fn_1_26F8C(&fan->model, 0.26f, 1);
            fn_1_26F8C(fan->mirror, 0.26f, 1);
        }
        fan->motion = dataNum;
    }
}

M737_FAN *fn_1_62CC(M737_FAN *fan, s32 no, u32 dataNum, HuVecF *pos, HuVecF *rot)
{
    M737_MOTMODEL *mirror;
    HuVecF scale0 = lbl_1_rodata_250;
    HuVecF scale1 = lbl_1_rodata_25C;
    HuVecF scale2 = lbl_1_rodata_268;

    fn_1_21CB4(&fan->listener, 5);
    fn_1_27524(&fan->model, dataNum);
    fan->listener.vtbl = lbl_1_data_2FC;
    fan->pos = *pos;
    fan->rot = *rot;
    fan->motion = -1;
    fan->time = 0.0f;
    fan->idle = 0;
    fn_1_20FE4(&fan->disp, 0);
    M737_Bind1(&fan->disp, lbl_1_data_230, fan, 1);
    M737_Bind1(&fan->disp, lbl_1_data_23C, fan, 3);
    M737_Bind1(&fan->disp, lbl_1_data_248, fan, 8);
    M737_Bind1(&fan->disp, lbl_1_data_254, fan, 10);
    fn_1_261C4(&fan->model.model, 0);
    fn_1_25F50(&fan->model.model, &fan->pos);
    fn_1_25FE0(&fan->model.model, &fan->rot);
    fn_1_261FC(&fan->model.model, 2);
    fn_1_277DC(&fan->model, (u32 *)lbl_1_rodata_240, 4);
    mirror = fn_1_1802C(sizeof(M737_MOTMODEL));
    if (mirror) {
        mirror = fn_1_27524(mirror, dataNum);
    }
    fn_1_261C4(&mirror->model, 0);
    fn_1_25F50(&mirror->model, &fan->pos);
    fn_1_25FE0(&mirror->model, &fan->rot);
    if (no & 1) {
        fn_1_260FC(&mirror->model, &scale0);
        fn_1_25E30(&mirror->model, 0x800000);
    }
    else {
        fn_1_260FC(&fan->model.model, &scale1);
        fn_1_25E30(&fan->model.model, 0x800000);
        fn_1_260FC(&mirror->model, &scale2);
    }
    fn_1_261FC(&mirror->model, 2);
    fn_1_277DC(mirror, (u32 *)lbl_1_rodata_240, 4);
    fan->mirror = mirror;
    fn_1_278A0(&fan->model, 0x730004, 0);
    fn_1_278A0(fan->mirror, 0x730004, 0);
    fan->motion = 0x730004;
    M737_SETSTATE(fan, lbl_1_data_260);
    return fan;
}

void fn_1_67A8(M737_FAN *fan, u32 dataNum, u8 loop)
{
    M737_FanMot(fan, dataNum, loop);
}

/* Delete a spectator. */
M737_FAN *fn_1_68B4(M737_FAN *fan, s16 del)
{
    if (fan) {
        fan->listener.vtbl = lbl_1_data_2FC;
        fn_1_276B4(fan->mirror, 1);
        fn_1_21078(&fan->disp, -1);
        fn_1_276B4(&fan->model, 0);
        fn_1_21D90(&fan->listener, 0);
        if (del > 0) {
            fn_1_1812C(fan);
        }
    }
    return fan;
}

/* The spectator's update: run its state. */
void fn_1_693C(M737_FAN *fan)
{
    if (fn_1_17EE4(&fan->state)) {
        M737_CALLPTMF1(fan->state, fan);
    }
}

/* Spectator state: standing. */
void fn_1_6984(M737_FAN *fan)
{
    fan->idle = 1;
}

/* Spectator state: drooping; after the slowed motion's 30 frames, stand again. */
void fn_1_6990(M737_FAN *fan)
{
    fan->frame += 0.26f;
    if (fan->frame >= 30.0f) {
        M737_FanMot(fan, 0x730004, 1);
        M737_SETSTATE(fan, lbl_1_data_26C);
    }
}

/* Spectator state: cheering; after 102 frames, stand again. */
void fn_1_6A9C(M737_FAN *fan)
{
    fan->frame += 1.0f;
    if (fan->frame >= 102.0f) {
        M737_FanMot(fan, 0x730004, 1);
        M737_SETSTATE(fan, lbl_1_data_278);
    }
}

/* The result for the spectator: a draw (-1) droops everyone; otherwise the spectators on the
 * winning team's side (team 0 left, team 1 right) cheer and the others droop. With noState the
 * motion changes but the state does not. */
void fn_1_6BA8(M737_FAN *fan, s32 winner, u8 noState)
{
    fan->idle = 0;
    fan->frame = 0.0f;
    if (winner == -1) {
        M737_FanMot(fan, 0x730006, 1);
        if (!noState) {
            M737_SETSTATE(fan, lbl_1_data_284);
        }
    }
    else if (winner == 0) {
        if (fan->pos.x < 0.0f) {
            M737_FanMot(fan, 0x730005, 1);
            if (!noState) {
                M737_SETSTATE(fan, lbl_1_data_290);
            }
        }
        else {
            M737_FanMot(fan, 0x730006, 1);
            if (!noState) {
                M737_SETSTATE(fan, lbl_1_data_29C);
            }
        }
    }
    else {
        if (fan->pos.x > 0.0f) {
            M737_FanMot(fan, 0x730005, 1);
            if (!noState) {
                M737_SETSTATE(fan, lbl_1_data_2A8);
            }
        }
        else {
            M737_FanMot(fan, 0x730006, 1);
            if (!noState) {
                M737_SETSTATE(fan, lbl_1_data_2B4);
            }
        }
    }
}

/* Spectator state: jumping at the start; two seconds on, stand again. */
void fn_1_70A0(M737_FAN *fan)
{
    fan->time += 0.016666666666666666;
    if (fan->time >= 2.0f) {
        M737_FanMot(fan, 0x730004, 1);
        M737_SETSTATE(fan, lbl_1_data_2C0);
    }
}

/* Event 1 (the opening): jump. */
void fn_1_71B0(M737_FAN *fan, M737_EVMSG *msg)
{
    M737_FanMot(fan, 0x730007, 1);
    M737_SETSTATE(fan, lbl_1_data_2CC);
}

/* Event 3: stand. */
void fn_1_728C(M737_FAN *fan, M737_EVMSG *msg)
{
    M737_FanMot(fan, 0x730004, 1);
    M737_SETSTATE(fan, lbl_1_data_2D8);
}

/* Event 8: stand. */
void fn_1_7368(M737_FAN *fan, M737_EVMSG *msg)
{
    M737_FanMot(fan, 0x730004, 1);
    M737_SETSTATE(fan, lbl_1_data_2E4);
}

/* Event 10: cheer. */
void fn_1_7444(M737_FAN *fan, M737_EVMSG *msg)
{
    fan->idle = 0;
    M737_FanMot(fan, 0x730005, 1);
    M737_SETSTATE(fan, lbl_1_data_2F0);
}

/* Register a member-function handler with a dispatcher (this file's copy). */
void fn_1_7528(M737_EVDISPATCH *disp, M737_BOUND *bound, s32 key)
{
    M737_PTMFHANDLER *handler = fn_1_1802C(sizeof(M737_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_F4;
        handler->vtbl = lbl_1_data_30C;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_211B8(disp, (M737_EVHANDLER *)handler, key);
}

M737_PTMFHANDLER *fn_1_75D8(M737_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_30C;
        if (handler) {
            handler->vtbl = lbl_1_data_F4;
        }
        if (del > 0) {
            fn_1_1812C(handler);
        }
    }
    return handler;
}

void fn_1_7644(M737_PTMFHANDLER *handler, M737_EVMSG *msg)
{
    M737_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

M737_BOARD *fn_1_7690(M737_BOARD *board)
{
    s32 i;

    fn_1_21CB4(&board->listener, 8);
    lbl_1_bss_0 = board;
    board->listener.vtbl = lbl_1_data_338;
    board->unk10 = -1;
    for (i = 0; i < 4; i++) {
        board->flag24[i] = 0;
        board->unk28[i] = 0;
        board->target[i] = -1;
        board->unk58[i] = -1;
    }
    for (i = 0; i < 18; i++) {
        board->cratePos[i].x = 0.0f;
        board->cratePos[i].y = 0.0f;
        board->cratePos[i].z = 0.0f;
        board->owner[i] = -1;
        board->present[i] = 1;
    }
    for (i = 0; i < 2; i++) {
        board->score[i] = 0;
    }
    return board;
}

M737_BOARD *fn_1_77F4(M737_BOARD *board, s16 del)
{
    if (board) {
        board->listener.vtbl = lbl_1_data_338;
        if (&board->unk10) {
            lbl_1_bss_0 = NULL;
        }
        fn_1_21D90(&board->listener, 0);
        if (del > 0) {
            fn_1_1812C(board);
        }
    }
    return board;
}

void fn_1_7874(M737_BOARD *board)
{
}

void fn_1_7878(M737_BOARD *board, s32 value)
{
    board->unk10 = value;
}

s32 fn_1_7880(M737_BOARD *board)
{
    return board->unk10;
}

/* Add a point to a team. */
void fn_1_7888(M737_BOARD *board, s32 team)
{
    board->score[team]++;
}

void fn_1_78A0(M737_BOARD *board)
{
    s32 i;
    for (i = 0; i < 2; i++) {
        board->score[i] = 0;
    }
}

s32 fn_1_78D8(M737_BOARD *board, s32 team)
{
    return board->score[team];
}

void fn_1_78E8(M737_BOARD *board, s32 i, s32 value)
{
    board->unk14[i] = value;
}

s32 fn_1_78F8(M737_BOARD *board, s32 i)
{
    return board->unk14[i];
}

void fn_1_7908(M737_BOARD *board, s32 i, u8 value)
{
    board->flag24[i] = value;
}

u8 fn_1_7918(M737_BOARD *board, s32 i)
{
    return board->flag24[i];
}

void fn_1_7924(M737_BOARD *board, s32 i, s32 value)
{
    board->unk28[i] = value;
}

s32 fn_1_7934(M737_BOARD *board, s32 i)
{
    return board->unk28[i];
}

void fn_1_7944(M737_BOARD *board, s32 i, s32 value)
{
    board->unk38[i] = value;
}

s32 fn_1_7954(M737_BOARD *board, s32 i)
{
    return board->unk38[i];
}

void fn_1_7964(M737_BOARD *board, s32 i, s32 crate)
{
    board->target[i] = crate;
}

s32 fn_1_7974(M737_BOARD *board, s32 i)
{
    return board->target[i];
}

void fn_1_7984(M737_BOARD *board, s32 i, s32 value)
{
    board->unk58[i] = value;
}

s32 fn_1_7994(M737_BOARD *board, s32 i)
{
    return board->unk58[i];
}

void fn_1_79A4(M737_BOARD *board)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        board->target[i] = -1;
    }
}

void fn_1_79DC(M737_BOARD *board, s32 crate, HuVecF *pos)
{
    board->cratePos[crate].x = pos->x;
    board->cratePos[crate].y = pos->y;
    board->cratePos[crate].z = pos->z;
}

HuVecF fn_1_7A18(M737_BOARD *board, s32 crate)
{
    return board->cratePos[crate];
}

void fn_1_7A40(M737_BOARD *board, s32 crate, s32 team)
{
    board->owner[crate] = team;
}

s32 fn_1_7A50(M737_BOARD *board, s32 crate)
{
    return board->owner[crate];
}

void fn_1_7A60(M737_BOARD *board, s32 crate, u8 present)
{
    board->present[crate] = present;
}

u8 fn_1_7A6C(M737_BOARD *board, s32 crate)
{
    return board->present[crate];
}

/* The crates still there that nobody is after, sorted for a team: its own, the others, and among
 * those the ones held by its rival (lbl_1_data_320). With reverse the crates are taken from the
 * last one. */
void fn_1_7A78(M737_BOARD *board, s32 team, M737_CRATELIST *out, u8 reverse)
{
    s32 rival = lbl_1_data_320[team];
    s32 i;

    out->numOwn = 0;
    out->numFree = 0;
    out->numOther = 0;
    for (i = 0; i < 18; i++) {
        s32 crate = i;
        if (reverse == 1) {
            crate = 17 - i;
        }
        if (board->present[crate] == 1) {
            u8 taken = 0;
            s32 k;
            for (k = 0; k < 4; k++) {
                s32 t = board->target[k];
                if (t == crate && t != -1 && crate != -1) {
                    taken = 1;
                }
            }
            if (taken != 1) {
                if (board->owner[crate] == team) {
                    out->own[out->numOwn++] = crate;
                }
                else {
                    out->free[out->numFree++] = crate;
                    if (board->owner[crate] == rival) {
                        out->other[out->numOther++] = crate;
                    }
                }
            }
        }
    }
}

/* Whether another player is already after a crate. */
u8 fn_1_7BD0(M737_BOARD *board, s32 crate)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        s32 t = board->target[i];
        if (t == crate && t != -1 && crate != -1) {
            return TRUE;
        }
    }
    return FALSE;
}

/* Destructor of the board's owner. */
void *fn_1_7C30(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_0 = NULL;
        if (del > 0) {
            fn_1_1812C(obj);
        }
    }
    return obj;
}

void ObjectSetup(void)
{
    M737_GAME *game = fn_1_1802C(sizeof(M737_GAME));
    if (game) {
        game = fn_1_596C(game);
    }
    fn_1_24F40(&game->core);
}

/* File 3's static initialiser: header constants. */
void fn_1_7CE4(void)
{
    lbl_1_bss_38 = fn_1_6280(2);
    lbl_1_bss_3C = fn_1_626C(3.5);
    lbl_1_bss_40 = fn_1_626C(3.5);
}
