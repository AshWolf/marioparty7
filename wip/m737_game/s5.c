/* ---- file 5: the judge, the round timer, the score rows, the sign and the crates ---- */

/* The round timer (its global is lbl_1_bss_18): ten seconds a round. */
typedef struct M737_ROUNDTIMER_s {
    M737_TIMER timer; /* 0x00 */
} M737_ROUNDTIMER;

/* The two score rows (its global is lbl_1_bss_1C): a row of three icons per team, under the
 * team's two characters. */
typedef struct M737_SCORES_s {
    M737_ICONROW *rows[2]; /* 0x00 */
} M737_SCORES;

/* The sign over the board (0x88, event id 0): shows the crate kind each round asks for, in a
 * shuffled order, fading in through a ripple of the floor reflection. */
typedef struct M737_SIGN_s {
    M737_LISTENER listener; /* 0x00 */
    M737_MODEL *models[6]; /* 0x10: one per kind */
    u8 pad28[0xC];
    float scroll; /* 0x34 */
    float warp; /* 0x38 */
    float tpLvl; /* 0x3C */
    M737_VECTOR order; /* 0x40: vector<s32>, the kinds in the order shown */
    s32 next; /* 0x4C */
    ANIMDATA *anims[2]; /* 0x50: the ripple maps */
    s32 anim; /* 0x58 */
    float zoom; /* 0x5C */
    s32 time; /* 0x60 */
    s32 kind; /* 0x64: the kind shown */
    u8 ready; /* 0x68 */
    u8 pad69;
    s16 lights[6]; /* 0x6A */
    M737_PTMF state; /* 0x78 */
    M737_MODEL *frame; /* 0x84 */
} M737_SIGN;

/* The judge (0x50, event id 0; its global is lbl_1_bss_2C): runs the rounds. Each round the
 * sign asks for a kind; a team that gets two of it scores; three points win, else five rounds. */
typedef struct M737_JUDGE_s {
    M737_LISTENER listener; /* 0x00 */
    M737_ROUNDTIMER *timer; /* 0x10 */
    M737_SIGN *sign; /* 0x14 */
    u8 timeUp; /* 0x18 */
    u8 over; /* 0x19 */
    u8 pad1A[2];
    s32 round; /* 0x1C */
    s32 kind; /* 0x20: the kind asked for */
    s32 points[2]; /* 0x24 */
    u8 won[2]; /* 0x2C */
    u8 pad2E[2];
    s32 winner; /* 0x30: the team that scored this round */
    u8 done; /* 0x34 */
    u8 pad35[3];
    M737_EVDISPATCH disp; /* 0x38 */
    M737_PTMF state; /* 0x40 */
    s32 stateNo; /* 0x4C */
} M737_JUDGE;

/* A crate (0x94, event id 3): rises into its place on the wall at the start; a player picks it
 * up; a crate of the kind asked for flies to the team's side and stays there. */
struct M737_CRATE_s {
    M737_LISTENER listener; /* 0x00 */
    M737_MODEL model; /* 0x10 */
    u8 pad12[2];
    HuVecF home; /* 0x14 */
    HuVecF pos; /* 0x20 */
    HuVecF rot; /* 0x2C */
    float fall; /* 0x38 */
    s32 slot; /* 0x3C */
    s32 kind; /* 0x40 */
    u8 gone; /* 0x44: held by a player */
    u8 lit; /* 0x45: a player is next to it (this frame) */
    u8 pad46[2];
    float time; /* 0x48 */
    float scale; /* 0x4C */
    u8 carried; /* 0x50: cleared off the wall */
    u8 match; /* 0x51: scored */
    u8 pad52[2];
    s32 unk54; /* 0x54 */
    s32 step; /* 0x58 */
    s32 owner; /* 0x5C: the scoring player's team times two */
    s32 place; /* 0x60: which of the team's two places */
    u8 settled; /* 0x64 */
    u8 pad65[3];
    s32 rise; /* 0x68 */
    float dist; /* 0x6C */
    HuVecF vel; /* 0x70 */
    M737_BUBBLES *bubbles; /* 0x7C */
    M737_EVDISPATCH disp; /* 0x80 */
    M737_PTMF state; /* 0x88 */
};
typedef struct M737_CRATE_s M737_CRATE;

static inline void M737_Bind5b(M737_EVDISPATCH *disp, M737_PTMF ptmf, void *obj, s32 key)
{
    M737_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_FA7C(disp, &bound, key);
}

static inline void M737_Bind6(M737_EVDISPATCH *disp, M737_PTMF ptmf, void *obj, s32 key)
{
    M737_BOUND bound;
    bound.ptmf = ptmf;
    bound.obj = obj;
    fn_1_12B14(disp, &bound, key);
}

/* The judge's states, filled in on first use. */
static inline M737_PTMF *M737_JudgeStates(void)
{
    if (!lbl_1_bss_60) {
        ((M737_PTMF *)lbl_1_data_5F8)[0] = lbl_1_data_568;
        ((M737_PTMF *)lbl_1_data_5F8)[1] = lbl_1_data_574;
        ((M737_PTMF *)lbl_1_data_5F8)[2] = lbl_1_data_580;
        ((M737_PTMF *)lbl_1_data_5F8)[3] = lbl_1_data_58C;
        ((M737_PTMF *)lbl_1_data_5F8)[4] = lbl_1_data_598;
        ((M737_PTMF *)lbl_1_data_5F8)[5] = lbl_1_data_5A4;
        ((M737_PTMF *)lbl_1_data_5F8)[6] = lbl_1_data_5B0;
        ((M737_PTMF *)lbl_1_data_5F8)[7] = lbl_1_data_5BC;
        ((M737_PTMF *)lbl_1_data_5F8)[8] = lbl_1_data_5C8;
        ((M737_PTMF *)lbl_1_data_5F8)[9] = lbl_1_data_5D4;
        ((M737_PTMF *)lbl_1_data_5F8)[10] = lbl_1_data_5E0;
        ((M737_PTMF *)lbl_1_data_5F8)[11] = lbl_1_data_5EC;
        lbl_1_bss_60 = 1;
    }
    return (M737_PTMF *)lbl_1_data_5F8;
}

static inline void M737_JudgeSet(M737_JUDGE *judge, s32 no)
{
    judge->state = M737_JudgeStates()[no];
    judge->stateNo = no;
}

static inline u8 M737_SignReady(M737_SIGN *sign)
{
    return sign->ready;
}

/* The judge. */
M737_JUDGE *fn_1_C5C8(M737_JUDGE *judge)
{
    s32 i;
    M737_ROUNDTIMER *timer;
    M737_SIGN *sign;

    fn_1_21CB4(&judge->listener, 0);
    lbl_1_bss_2C = judge;
    judge->listener.vtbl = lbl_1_data_690;
    judge->timeUp = 0;
    judge->over = 0;
    judge->round = 0;
    judge->winner = -1;
    judge->done = 0;
    fn_1_20FE4(&judge->disp, 0);
    M737_Bind5b(&judge->disp, lbl_1_data_538, judge, 0);
    M737_Bind5b(&judge->disp, lbl_1_data_544, judge, 7);
    M737_Bind5b(&judge->disp, lbl_1_data_550, judge, 8);
    M737_Bind5b(&judge->disp, lbl_1_data_55C, judge, 9);
    for (i = 0; i < 2; i++) {
        judge->points[i] = 0;
    }
    timer = fn_1_1802C(sizeof(M737_ROUNDTIMER));
    if (timer) {
        timer = fn_1_FEEC(timer);
    }
    judge->timer = timer;
    sign = fn_1_1802C(sizeof(M737_SIGN));
    if (sign) {
        sign = fn_1_100C0(sign);
    }
    judge->sign = sign;
    fn_1_C9BC(judge, 0);
    return judge;
}

M737_JUDGE *fn_1_C924(M737_JUDGE *judge, s16 del)
{
    if (judge) {
        judge->listener.vtbl = lbl_1_data_690;
        fn_1_FF74(judge->timer, 1);
        fn_1_21078(&judge->disp, -1);
        if (&judge->timer) {
            lbl_1_bss_2C = NULL;
        }
        fn_1_21D90(&judge->listener, 0);
        if (del > 0) {
            fn_1_1812C(judge);
        }
    }
    return judge;
}

/* Set the judge's state. */
void fn_1_C9BC(M737_JUDGE *judge, s32 no)
{
    M737_JudgeSet(judge, no);
}

/* The judge's update: run its state. */
void fn_1_CBF4(M737_JUDGE *judge)
{
    if (fn_1_17EE4(&judge->state)) {
        M737_CALLPTMF1(judge->state, judge);
    }
}

/* Judge state 0: nothing. */
void fn_1_CC3C(M737_JUDGE *judge)
{
}

/* Judge state 3: once the sign shows the kind, start the round. */
void fn_1_CC40(M737_JUDGE *judge)
{
    M737_BOARD *board;
    s32 i;

    if (M737_SignReady(judge->sign)) {
        judge->timeUp = 0;
        fn_1_FFE8(judge->timer);
        judge->kind = judge->sign->kind;
        board = lbl_1_bss_0;
        fn_1_7878(board, judge->kind);
        fn_1_78A0(board);
        for (i = 0; i < 2; i++) {
            judge->won[i] = 0;
        }
        judge->winner = -1;
        M737_JudgeSet(judge, 2);
        fn_1_1CBA0(0, 5, 0.0f);
    }
}

/* Judge state 2: the round runs until time is up or a team has two of the kind. */
void fn_1_CF40(M737_JUDGE *judge)
{
    u8 scored;

    if (fn_1_10098(judge->timer)) {
        judge->timeUp = 1;
    }
    scored = fn_1_D20C(judge);
    if (judge->timeUp || scored == 1) {
        fn_1_10048(judge->timer);
        fn_1_1CBA0(0, 6, 0.0f);
        M737_JudgeSet(judge, 10);
        judge->round++;
    }
}

/* Whether a team has two of the kind: it scores (both at once: one at random). */
u8 fn_1_D20C(M737_JUDGE *judge)
{
    u8 scored = 0;
    M737_BOARD *board = lbl_1_bss_0;
    s32 count[2] = { 0, 0 };
    s32 i;

    for (i = 0; i < 2; i++) {
        count[i] = fn_1_78D8(board, i);
    }
    if (count[0] >= 2 && count[1] >= 2) {
        judge->winner = fn_1_29850() & 1;
        judge->points[judge->winner]++;
        scored = 1;
    }
    else {
        if (count[0] >= 2) {
            judge->winner = 0;
            judge->points[0]++;
            scored = 1;
        }
        if (count[1] >= 2) {
            judge->winner = 1;
            judge->points[1]++;
            scored = 1;
        }
    }
    return scored;
}

/* Judge state 10: once every crate is settled, give the point and sound it. */
void fn_1_D328(M737_JUDGE *judge)
{
    M737_VECTOR crates;
    s32 n;
    M737_BOARD *board;
    s32 i;

    M737_VecInit(&crates);
    fn_1_22900(3, &crates);
    n = crates.size;
    board = lbl_1_bss_0;
    for (i = 0; i < n; i++) {
        M737_CRATE *crate = ((M737_CRATE **)crates.data)[i];
        if (!fn_1_7A6C(board, i) && !crate->settled) {
            if (crates.data) {
                fn_1_1812C(crates.data);
            }
            return;
        }
    }
    if (judge->winner != -1) {
        M737_SCORES *scores = lbl_1_bss_1C;
        fn_1_FE9C(scores, judge->winner, judge->points[judge->winner]);
        fn_1_13F88(lbl_1_data_688[judge->winner]);
    }
    M737_JudgeSet(judge, 9);
    if (crates.data) {
        fn_1_1812C(crates.data);
    }
}

/* Judge state 9: once every player is free, the fans and players react to the round. */
void fn_1_D6B0(M737_JUDGE *judge)
{
    M737_VECTOR players;
    M737_VECTOR fans;
    s32 numPlayers;
    s32 numFans;
    s32 i;

    M737_VecInit(&players);
    fn_1_22900(2, &players);
    numPlayers = players.size;
    for (i = 0; i < numPlayers; i++) {
        M737_GPLAYER *gp = ((M737_GPLAYER **)players.data)[i];
        if (!gp->free) {
            if (players.data) {
                fn_1_1812C(players.data);
            }
            return;
        }
    }
    M737_VecInit(&fans);
    fn_1_22900(5, &fans);
    numFans = fans.size;
    for (i = 0; i < numFans; i++) {
        fn_1_6BA8(((M737_FAN **)fans.data)[i], judge->winner, 0);
    }
    for (i = 0; i < numPlayers; i++) {
        fn_1_A3F0(((M737_GPLAYER **)players.data)[i], judge->winner);
    }
    if (judge->winner != -1) {
        fn_1_1C8DC(2, 1, (s32)&judge->winner, 0.0f);
    }
    M737_JudgeSet(judge, 11);
    if (fans.data) {
        fn_1_1812C(fans.data);
    }
    if (players.data) {
        fn_1_1812C(players.data);
    }
}

/* Judge state 11: once the fans are done, end the game at three points or five rounds; else
 * next round. */
void fn_1_DAB0(M737_JUDGE *judge)
{
    M737_VECTOR fans;
    s32 n;
    s32 i;
    u8 won;

    M737_VecInit(&fans);
    fn_1_22900(5, &fans);
    n = fans.size;
    for (i = 0; i < n; i++) {
        M737_FAN *fan = ((M737_FAN **)fans.data)[i];
        if (!fan->idle) {
            if (fans.data) {
                fn_1_1812C(fans.data);
            }
            return;
        }
    }
    won = 0;
    for (i = 0; i < 2; i++) {
        if (judge->points[i] == 3) {
            judge->won[i] = 1;
            won = 1;
        }
    }
    if (won == 1) {
        judge->over = 1;
        M737_JudgeSet(judge, 0);
        if (fans.data) {
            fn_1_1812C(fans.data);
        }
        return;
    }
    if (judge->round >= 5) {
        judge->over = 1;
        M737_JudgeSet(judge, 0);
        if (fans.data) {
            fn_1_1812C(fans.data);
        }
        return;
    }
    M737_JudgeSet(judge, 6);
    if (fans.data) {
        fn_1_1812C(fans.data);
    }
}

/* Judge state 6: the sign fades out. */
void fn_1_E2A8(M737_JUDGE *judge)
{
    fn_1_1134C(judge->sign);
    M737_JudgeSet(judge, 8);
}

/* Judge state 8: once the sign is gone and every player is free, clear the crates. */
void fn_1_E508(M737_JUDGE *judge)
{
    M737_VECTOR players;
    s32 n;
    s32 i;

    if (M737_SignReady(judge->sign)) {
        M737_VecInit(&players);
        fn_1_22900(2, &players);
        n = players.size;
        for (i = 0; i < n; i++) {
            M737_GPLAYER *gp = ((M737_GPLAYER **)players.data)[i];
            if (!gp->free) {
                if (players.data) {
                    fn_1_1812C(players.data);
                }
                return;
            }
        }
        M737_JudgeSet(judge, 4);
        if (players.data) {
            fn_1_1812C(players.data);
        }
    }
}

/* Hide every crate of the kind asked for that is still on the wall, and the sign. */
static inline void M737_HideKind(M737_JUDGE *judge)
{
    M737_VECTOR crates;
    s32 n;
    s32 i;

    M737_VecInit(&crates);
    fn_1_22900(3, &crates);
    n = crates.size;
    for (i = 0; i < n; i++) {
        M737_CRATE *crate = ((M737_CRATE **)crates.data)[i];
        if (!crate->carried && judge->kind == crate->kind) {
            fn_1_1295C(crate);
        }
    }
    fn_1_112F4(judge->sign);
    if (crates.data) {
        fn_1_1812C(crates.data);
    }
}

void fn_1_E81C(M737_JUDGE *judge)
{
    M737_HideKind(judge);
}

/* Judge state 4: clear away every crate of the kind asked for that is still on the wall. */
void fn_1_E8EC(M737_JUDGE *judge)
{
    M737_VECTOR crates;
    s32 n;
    s32 i;

    M737_VecInit(&crates);
    fn_1_22900(3, &crates);
    n = crates.size;
    for (i = 0; i < n; i++) {
        M737_CRATE *crate = ((M737_CRATE **)crates.data)[i];
        if (!crate->carried && judge->kind == crate->kind) {
            fn_1_128A8(crate);
        }
    }
    M737_JudgeSet(judge, 5);
    if (crates.data) {
        fn_1_1812C(crates.data);
    }
}

/* Judge state 5: next round: the sign shows the next kind. */
void fn_1_EBE4(M737_JUDGE *judge)
{
    M737_BOARD *board;

    fn_1_1CBA0(0, 4, 0.0f);
    fn_1_10C28(judge->sign);
    board = lbl_1_bss_0;
    fn_1_79A4(board);
    M737_JudgeSet(judge, 3);
}

/* Judge state 1: nothing. */
void fn_1_EE90(M737_JUDGE *judge)
{
}

/* Judge state 7: once every crate is settled and the sign is ready, the judge is done. */
void fn_1_EE94(M737_JUDGE *judge)
{
    M737_VECTOR crates;
    s32 n;
    M737_BOARD *board;
    s32 i;

    M737_VecInit(&crates);
    fn_1_22900(3, &crates);
    n = crates.size;
    board = lbl_1_bss_0;
    for (i = 0; i < n; i++) {
        M737_CRATE *crate = ((M737_CRATE **)crates.data)[i];
        if (!fn_1_7A6C(board, i) && !crate->settled) {
            if (crates.data) {
                fn_1_1812C(crates.data);
            }
            return;
        }
    }
    if (!M737_SignReady(judge->sign)) {
        if (crates.data) {
            fn_1_1812C(crates.data);
        }
        return;
    }
    judge->done = 1;
    M737_JudgeSet(judge, 0);
    if (crates.data) {
        fn_1_1812C(crates.data);
    }
}

/* Event 0: stop. */
void fn_1_F204(M737_JUDGE *judge, M737_EVMSG *msg)
{
    M737_JudgeSet(judge, 1);
}

/* Event 7 (play): show the score rows and the first kind. */
void fn_1_F438(M737_JUDGE *judge, M737_EVMSG *msg)
{
    M737_SCORES *scores = lbl_1_bss_1C;
    M737_BOARD *board;

    fn_1_FE7C(scores);
    fn_1_113A8(judge->sign);
    board = lbl_1_bss_0;
    fn_1_79A4(board);
    M737_JudgeSet(judge, 3);
}

/* Event 8 (finish): stop the timer and wait for the crates. */
void fn_1_F6D8(M737_JUDGE *judge, M737_EVMSG *msg)
{
    fn_1_10048(judge->timer);
    M737_JudgeSet(judge, 7);
}

/* Event 9: hide the crates of the kind asked for, and the sign. */
void fn_1_F938(M737_JUDGE *judge, M737_EVMSG *msg)
{
    M737_HideKind(judge);
}

/* A singleton's destructor (the judge's). */
void *fn_1_FA20(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_2C = NULL;
        if (del > 0) {
            fn_1_1812C(obj);
        }
    }
    return obj;
}

/* Register a member-function handler with a dispatcher (this file's copy for the judge). */
void fn_1_FA7C(M737_EVDISPATCH *disp, M737_BOUND *bound, s32 key)
{
    M737_PTMFHANDLER *handler = fn_1_1802C(sizeof(M737_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_F4;
        handler->vtbl = lbl_1_data_6A0;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_211B8(disp, (M737_EVHANDLER *)handler, key);
}

M737_PTMFHANDLER *fn_1_FB2C(M737_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_6A0;
        if (handler) {
            handler->vtbl = lbl_1_data_F4;
        }
        if (del > 0) {
            fn_1_1812C(handler);
        }
    }
    return handler;
}

void fn_1_FB98(M737_PTMFHANDLER *handler, M737_EVMSG *msg)
{
    M737_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* [0, max) */
s32 fn_1_FBE4(s32 max)
{
    return fn_1_29878(max);
}

/* The score rows, each at its corner with its team's two characters. */
M737_SCORES *fn_1_FC0C(M737_SCORES *scores)
{
    s32 pos[2][2];
    M737_BOARD *board;
    s32 team;

    lbl_1_bss_1C = scores;
    __construct_array(scores->rows, fn_1_11660, fn_1_115E4, sizeof(M737_ICONROW *), 2);
    *(M737_S32X4 *)pos = *(M737_S32X4 *)lbl_1_rodata_400;
    board = lbl_1_bss_0;
    for (team = 0; team < 2; team++) {
        u8 chars[2];
        s32 n = 0;
        s32 i;
        M737_ICONROW **holder;
        M737_ICONROW *row;

        for (i = 0; i < 4; i++) {
            if (team == fn_1_7934(board, i)) {
                M737_GPLAYER *gp = (M737_GPLAYER *)fn_1_78F8(board, i);
                chars[n++] = gp->charModel;
            }
        }
        holder = &scores->rows[team];
        row = fn_1_1802C(sizeof(M737_ICONROW));
        if (row) {
            row = fn_1_2AF7C(row, 3, chars, 2, NULL);
        }
        if (*holder != row) {
            M737_ICONROW *old = *holder;
            if (old) {
                M737_VDEL(old, 1);
            }
            *holder = row;
        }
        fn_1_2B610(*holder, pos[team][0], pos[team][1]);
        fn_1_2AC98(&(*holder)->box, team);
    }
    return scores;
}

/* Delete the score rows. */
M737_SCORES *fn_1_FE00(M737_SCORES *scores, s16 del)
{
    if (scores) {
        __destroy_arr(scores->rows, fn_1_115E4, sizeof(M737_ICONROW *), 2);
        if (scores) {
            lbl_1_bss_1C = NULL;
        }
        if (del > 0) {
            fn_1_1812C(scores);
        }
    }
    return scores;
}

/* Show the score rows. */
void fn_1_FE7C(M737_SCORES *scores)
{
    fn_1_2B7D0();
}

/* Light a team's icons up to its points. */
void fn_1_FE9C(M737_SCORES *scores, s32 team, s32 points)
{
    fn_1_2B284(scores->rows[team], points);
}

/* The round timer. */
M737_ROUNDTIMER *fn_1_FEEC(M737_ROUNDTIMER *timer)
{
    fn_1_2EBE4(&timer->timer, 0);
    lbl_1_bss_18 = timer;
    fn_1_2ECD0(&timer->timer, fn_1_1174C(10.0f), 0, 0);
    return timer;
}

M737_ROUNDTIMER *fn_1_FF74(M737_ROUNDTIMER *timer, s16 del)
{
    if (timer) {
        if (&timer->timer + 1) {
            lbl_1_bss_18 = NULL;
        }
        fn_1_2EC7C(&timer->timer, 0);
        if (del > 0) {
            fn_1_1812C(timer);
        }
    }
    return timer;
}

/* Start the timer again at ten seconds. */
void fn_1_FFE8(M737_ROUNDTIMER *timer)
{
    fn_1_2ECD0(&timer->timer, fn_1_1174C(10.0f), 0, 0);
    fn_1_2EE78(&timer->timer, 1);
}

/* Stop the timer. */
void fn_1_10048(M737_ROUNDTIMER *timer)
{
    fn_1_2EF2C(&timer->timer);
}

/* Hide the timer. */
void fn_1_10070(M737_ROUNDTIMER *timer)
{
    fn_1_2EEFC(&timer->timer);
}

/* Whether time is up. */
u8 fn_1_10098(M737_ROUNDTIMER *timer)
{
    return fn_1_2EFC4(&timer->timer);
}

/* The sign: the six kind models, lit from the front, in the frame; the kinds shuffled. */
M737_SIGN *fn_1_100C0(M737_SIGN *sign)
{
    HuVecF pos = *(HuVecF *)lbl_1_rodata_41C;
    HuVecF rot = *(HuVecF *)lbl_1_rodata_428;
    HuVecF lightPos;
    HuVecF lightDir;
    GXColor lightColor;
    HuVecF amb;
    M737_TEXHOLD *hold;
    s32 i;
    s32 k;
    s32 *first;
    s32 *last;
    s32 n;

    fn_1_21CB4(&sign->listener, 0);
    sign->listener.vtbl = lbl_1_data_704;
    M737_VecInit(&sign->order);
    sign->time = 0;
    sign->kind = -1;
    sign->ready = 0;
    sign->tpLvl = 0.0f;
    lightPos = *(HuVecF *)lbl_1_rodata_434;
    lightDir = *(HuVecF *)lbl_1_rodata_440;
    lightColor = *(GXColor *)lbl_1_rodata_44C;
    amb = *(HuVecF *)lbl_1_rodata_450;
    hold = lbl_1_bss_14;
    for (i = 0; i < 6; i++) {
        M737_MODEL *model = fn_1_1802C(sizeof(M737_MODEL));
        HuVecF scale;
        s16 id;

        if (model) {
            model = fn_1_25C84(model, ((M737_MODEL **)hold->kinds.data)[i]);
        }
        scale = *(HuVecF *)lbl_1_rodata_45C;
        fn_1_260FC(model, &scale);
        fn_1_25E30(model, 0x800000);
        fn_1_261FC(model, 1);
        fn_1_261C4(model, 5);
        fn_1_25E30(model, 1);
        fn_1_25E30(model, 0x400000);
        fn_1_25F50(model, &pos);
        fn_1_25FE0(model, &rot);
        fn_1_2618C(model, sign->tpLvl);
        id = model->id;
        sign->lights[i] = Hu3DLLightCreateV(id, &lightPos, &lightDir, lightColor);
        Hu3DLLightStaticSet(id, sign->lights[i], 1);
        Hu3DLLightInfinitytSet(id, sign->lights[i]);
        fn_1_2632C(model, &amb);
        Hu3DModelLightBitReset(model->id, 0);
        sign->models[i] = model;
    }
    for (k = 0; k < 6; k++) {
        fn_1_54BC(&sign->order, (u32 *)sign->order.data + sign->order.size, 1, (u32 *)&k);
    }
    last = (s32 *)sign->order.data + sign->order.size;
    first = sign->order.data;
    n = last - first;
    if (n > 1) {
        for (last--; first < last; first++, n--) {
            s32 *other = first + fn_1_29878(n);
            s32 tmp = *first;
            *first = *other;
            *other = tmp;
        }
    }
    sign->next = 0;
    sign->scroll = 0.0f;
    sign->warp = 0.0f;
    sign->anims[0] = ((ANIMDATA **)hold->anims.data)[0];
    sign->anims[1] = ((ANIMDATA **)hold->anims.data)[1];
    sign->anim = 0;
    sign->zoom = 0.0f;
    {
        M737_MODEL *frame = fn_1_1802C(sizeof(M737_MODEL));
        if (frame) {
            frame = fn_1_25984(frame, 0x730002);
        }
        sign->frame = frame;
    }
    fn_1_261C4(sign->frame, 0);
    fn_1_261FC(sign->frame, 2);
    fn_1_26370(sign->frame, sign);
    Hu3DModelMatHookSet(sign->frame->id, fn_1_10754);
    sign->state = lbl_1_data_6B0;
    return sign;
}

/* Delete the sign. */
M737_SIGN *fn_1_10634(M737_SIGN *sign, s16 del)
{
    s32 i;

    if (sign) {
        sign->listener.vtbl = lbl_1_data_704;
        for (i = 0; i < 6; i++) {
            Hu3DLLightKill(sign->models[i]->id, sign->lights[i]);
            if (sign->models[i]) {
                M737_MODEL *model = sign->models[i];
                if (model) {
                    fn_1_25DE8(model, -1);
                }
                fn_1_1812C(model);
            }
        }
        if (&sign->order && &sign->order && &sign->order && M737_VecData(&sign->order)) {
            M737_VecFree(&sign->order);
        }
        fn_1_21D90(&sign->listener, 0);
        if (del > 0) {
            fn_1_1812C(sign);
        }
    }
    return sign;
}

/* The sign frame's material hook. */
void fn_1_10754(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *mat)
{
    fn_1_10794(drawObj->model->hookData, drawObj, mat);
}

/* The sign frame's material: the floor reflection seen through a ripple map (scrolling while
 * the sign changes, or zoomed while it clears). */
void fn_1_10794(M737_SIGN *sign, HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *mat)
{
    M737_SCRCOPY *copy = lbl_1_bss_8;
    GXTexObj tex = copy->tex;
    Mtx m;
    Mtx s;
    float ind[2][3];
    float f;

    GXLoadTexObj(&tex, GX_TEXMAP0);
    if (sign->anim == 0) {
        HuSprTexLoad(sign->anims[sign->anim], 0, GX_TEXMAP1, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    }
    else {
        HuSprTexLoad(sign->anims[sign->anim], 0, GX_TEXMAP1, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    }
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_COPY);
    GXSetZCompLoc(GX_TRUE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumTexGens(2);
    PSMTXTrans(m, 1.0f, 0.0f, 0.0f);
    PSMTXScale(s, -1.0f, 1.0f, 1.0f);
    PSMTXConcat(m, s, m);
    GXLoadTexMtxImm(m, GX_TEXMTX0, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    memcpy(ind, lbl_1_rodata_46C, sizeof(ind));
    ind[0][0] = sign->warp;
    if (sign->anim == 0) {
        PSMTXTrans(m, 0.0f, sign->scroll, 0.0f);
        PSMTXScale(s, 1.0f, 8.0f, 1.0f);
    }
    else {
        f = 0.5f - 0.5f * sign->zoom;
        PSMTXTrans(m, f, f, 0.0f);
        PSMTXScale(s, sign->zoom, sign->zoom, 1.0f);
    }
    PSMTXConcat(m, s, m);
    GXLoadTexMtxImm(m, GX_TEXMTX1, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
    GXSetNumIndStages(1);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_1);
    GXSetIndTexMtx(GX_ITM_1, ind, 0);
    Hu3DMatLightSet(drawObj->model, 0, mat->hiliteScale);
}

/* The sign's update: run its state. */
void fn_1_10BDC(M737_SIGN *sign)
{
    if (fn_1_17EE4(&sign->state)) {
        M737_CALLPTMF1(sign->state, sign);
    }
}

/* Sign state: nothing. */
void fn_1_10C24(M737_SIGN *sign)
{
}

/* Show the next kind: only its model, fading in. */
static inline void M737_SignNext(M737_SIGN *sign)
{
    s32 i;

    sign->time = 0;
    sign->kind = -1;
    sign->ready = 0;
    sign->anim = 1;
    sign->scroll = 0.0f;
    sign->warp = 0.0f;
    sign->tpLvl = 0.0f;
    sign->zoom = 0.0f;
    sign->kind = ((s32 *)sign->order.data)[sign->next];
    sign->next++;
    for (i = 0; i < 6; i++) {
        fn_1_2618C(sign->models[i], sign->tpLvl);
        if (sign->kind == i) {
            fn_1_25E68(sign->models[i], 1);
        }
        else {
            fn_1_25E30(sign->models[i], 1);
        }
    }
    fn_1_13F88(0x60F);
    sign->state = lbl_1_data_6BC;
}

void fn_1_10C28(M737_SIGN *sign)
{
    M737_SignNext(sign);
}

/* Sign state: the kind fades in over half a second through a ripple. */
void fn_1_10D88(M737_SIGN *sign)
{
    sign->tpLvl = sign->time / 30.0f;
    fn_1_2618C(sign->models[sign->kind], sign->tpLvl);
    sign->scroll = sign->time / 15.0f;
    if (sign->time < 15.0f) {
        sign->warp = 0.1f * (sign->time / 15.0f);
    }
    else {
        sign->warp = 0.1f * (1.0f - (sign->time - 15.0f) / 15.0f);
    }
    if (sign->warp > 0.1f) {
        sign->warp = 0.1f;
    }
    sign->zoom = 1.0f - sign->time / 30.0f;
    sign->time++;
    if (sign->time > 30.0f) {
        sign->ready = 1;
        sign->state = lbl_1_data_6C8;
    }
}

/* Sign state: the kind fades out. */
void fn_1_11038(M737_SIGN *sign)
{
    u8 done;

    sign->tpLvl = sign->tpLvl + 0.05000000074505806 * -sign->tpLvl;
    done = 0;
    if (sign->tpLvl < 0.05f) {
        sign->tpLvl = 0.0f;
        done = 1;
    }
    fn_1_2618C(sign->models[sign->kind], sign->tpLvl);
    if (done) {
        sign->ready = 1;
        sign->state = lbl_1_data_6D4;
    }
}

/* Sign state: a ripple over the sign for a second. */
void fn_1_11124(M737_SIGN *sign)
{
    if (sign->time < 30.0f) {
        sign->warp = 0.4f * (sign->time / 30.0f);
    }
    else {
        sign->warp = 0.4f * (1.0f - (sign->time - 60.0f) / 30.0f);
    }
    if (sign->warp > 0.4f) {
        sign->warp = 0.4f;
    }
    sign->zoom = 1.0f - sign->time / 60.0f;
    sign->time++;
    if (sign->time > 60) {
        sign->ready = 1;
        sign->state = lbl_1_data_6E0;
    }
}

/* Hide every kind. */
void fn_1_112F4(M737_SIGN *sign)
{
    s32 i;
    for (i = 0; i < 6; i++) {
        fn_1_25E30(sign->models[i], 1);
    }
}

/* Start fading the kind out. */
void fn_1_1134C(M737_SIGN *sign)
{
    sign->tpLvl = 1.0f;
    sign->ready = 0;
    sign->state = lbl_1_data_6EC;
}

/* The first kind. */
void fn_1_113A8(M737_SIGN *sign)
{
    sign->time = 0;
    sign->kind = -1;
    sign->ready = 0;
    sign->anim = 1;
    sign->scroll = 0.0f;
    sign->warp = 0.0f;
    sign->zoom = 0.0f;
    M737_SignNext(sign);
}

/* Start the ripple. */
void fn_1_11558(M737_SIGN *sign)
{
    sign->time = 0;
    sign->ready = 0;
    sign->anim = 1;
    sign->scroll = 0.0f;
    sign->warp = 0.0f;
    sign->zoom = 0.0f;
    sign->state = lbl_1_data_6F8;
}

/* Delete what a pointer holds. */
M737_ICONROW **fn_1_115E4(M737_ICONROW **owner, s16 del)
{
    if (owner) {
        M737_ICONROW *row = *owner;
        if (row) {
            M737_VDEL(row, 1);
        }
        if (del > 0) {
            fn_1_1812C(owner);
        }
    }
    return owner;
}

/* An empty pointer holder. */
M737_ICONROW **fn_1_11660(M737_ICONROW **owner)
{
    fn_1_1168C(owner, NULL);
    return owner;
}

void fn_1_1168C(M737_ICONROW **owner, M737_ICONROW *row)
{
    *owner = row;
}

/* A singleton's destructor (the score rows'). */
void *fn_1_11694(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_1C = NULL;
        if (del > 0) {
            fn_1_1812C(obj);
        }
    }
    return obj;
}

/* A singleton's destructor (the round timer's). */
void *fn_1_116F0(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_18 = NULL;
        if (del > 0) {
            fn_1_1812C(obj);
        }
    }
    return obj;
}

/* Seconds to frames. */
float fn_1_1174C(float sec)
{
    return 60.0f * sec;
}

/* A crate in its slot on the wall: three rows of three each side, two deep. */
M737_CRATE *fn_1_11760(M737_CRATE *crate, M737_MODEL *src, s32 slot, s32 kind, HuVecF *home)
{
    M737_BOARD *board;
    float x;
    float y;
    M737_BUBBLES *bubbles;

    fn_1_21CB4(&crate->listener, 3);
    fn_1_25C84(&crate->model, src);
    crate->listener.vtbl = lbl_1_data_7EC;
    crate->home = *home;
    crate->slot = slot;
    crate->kind = kind;
    crate->gone = 0;
    crate->lit = 0;
    crate->time = 0.0f;
    crate->carried = 0;
    crate->match = 0;
    crate->unk54 = 0;
    crate->step = 0;
    crate->settled = 0;
    crate->rise = 0;
    fn_1_20FE4(&crate->disp, 0);
    fn_1_26888(&crate->model);
    fn_1_261C4(&crate->model, 3);
    fn_1_261FC(&crate->model, 3);
    fn_1_25E68(&crate->model, 1);
    crate->fall = -6.6666665f;
    M737_Bind6(&crate->disp, lbl_1_data_750, crate, 1);
    M737_Bind6(&crate->disp, lbl_1_data_75C, crate, 4);
    M737_Bind6(&crate->disp, lbl_1_data_768, crate, 5);
    board = lbl_1_bss_0;
    fn_1_79DC(board, slot, home);
    fn_1_7A40(board, slot, kind);
    x = (crate->slot / 9 != 0 ? 750.0f : -750.0f) + ((crate->slot & 1) != 0 ? 120.00001f : -120.00001f);
    y = 40.0f + 100.0f * (0.1f * ((crate->slot % 9) / 2));
    crate->pos.x = x;
    crate->pos.y = y;
    crate->pos.z = -300.0f;
    fn_1_25F50(&crate->model, &crate->pos);
    crate->rot.x = 0.0f;
    crate->rot.y = 0.0f;
    crate->rot.z = 180.0f;
    fn_1_25FE0(&crate->model, &crate->rot);
    bubbles = fn_1_1802C(sizeof(M737_BUBBLES));
    if (bubbles) {
        bubbles = fn_1_2198(bubbles, &crate->home);
    }
    crate->bubbles = bubbles;
    crate->state = lbl_1_data_774;
    return crate;
}

/* Delete a crate. */
M737_CRATE *fn_1_11C7C(M737_CRATE *crate, s16 del)
{
    if (crate) {
        crate->listener.vtbl = lbl_1_data_7EC;
        fn_1_2358(crate->bubbles, 1);
        fn_1_21078(&crate->disp, -1);
        if (&crate->model && &crate->model) {
            fn_1_25DE8(&crate->model, -1);
        }
        fn_1_21D90(&crate->listener, 0);
        if (del > 0) {
            fn_1_1812C(crate);
        }
    }
    return crate;
}

/* The crate's update: run its state; not lit unless a player says so again. */
void fn_1_11D1C(M737_CRATE *crate)
{
    if (fn_1_17EE4(&crate->state)) {
        M737_CALLPTMF1(crate->state, crate);
    }
    crate->lit = 0;
}

/* Crate state: nothing. */
void fn_1_11D6C(M737_CRATE *crate)
{
}

/* Crate state: after its turn (by slot), rise up out of the wall, then swing round and come
 * forward to its place; the first one there sounds. */
void fn_1_11D70(M737_CRATE *crate)
{
    if (!lbl_1_bss_69) {
        lbl_1_bss_68 = 0;
        lbl_1_bss_69 = 1;
    }
    crate->time += 0.016666666666666666;
    if (crate->time >= 0.2f * ((17 - crate->slot) % 9)) {
        if (crate->rise == 0) {
            crate->pos.y += (200.0f - crate->pos.y) / 6.0f;
            if (crate->pos.y > 190.0f) {
                crate->pos.y = 200.0f;
                crate->rise++;
            }
        }
        else {
            HuVecF target = crate->home;
            HuVecF d;
            float dist;

            target.y += 200.0f;
            crate->rot.y += 0.1f * -crate->rot.y;
            crate->pos.x += 0.1f * (target.x - crate->pos.x);
            crate->pos.y += 0.1f * (target.y - crate->pos.y);
            crate->pos.z += 0.1f * (target.z - crate->pos.z);
            PSVECSubtract(&target, &crate->pos, &d);
            dist = PSVECMag(&d);
            if (dist < 1.0f) {
                crate->rot.y = 0.0f;
                if (!lbl_1_bss_68) {
                    fn_1_13F88(0x60E);
                    lbl_1_bss_68 = 1;
                }
                crate->state = lbl_1_data_780;
            }
        }
        fn_1_25F50(&crate->model, &crate->pos);
        fn_1_25FE0(&crate->model, &crate->rot);
    }
}

/* Crate state: turn upright and drop into its place, with a puff of dust. */
void fn_1_12074(M737_CRATE *crate)
{
    crate->rot.z += -6.0;
    if (crate->rot.z < 0.0f) {
        crate->rot.z = 0.0f;
    }
    crate->pos.y += -5.0;
    if (crate->pos.y < -5.0f) {
        crate->pos = crate->home;
        crate->pos.y = -5.0f;
        fn_1_1C8DC(2, 0, (s32)&crate->pos, 0.0f);
        fn_1_26980(&crate->model);
        fn_1_269B0(&crate->model);
        crate->state = lbl_1_data_78C;
    }
    fn_1_25F50(&crate->model, &crate->pos);
    fn_1_25FE0(&crate->model, &crate->rot);
}

/* Set whether a player holds the crate. */
void fn_1_121B8(M737_CRATE *crate, u8 value)
{
    crate->gone = value;
}

/* Set whether a player is next to the crate. */
void fn_1_121C0(M737_CRATE *crate, u8 value)
{
    crate->lit = value;
}

/* Crate state: nothing. */
void fn_1_121C8(M737_CRATE *crate)
{
}

/* Crate state: shrink away; then it is settled. */
void fn_1_121CC(M737_CRATE *crate)
{
    if (fn_1_12600(crate)) {
        crate->settled = 1;
        crate->state = lbl_1_data_798;
    }
}

/* Crate state: shrink away, then come back on the scoring team's side, arcing over to its
 * place with a trail of bubbles, and grow there. */
void fn_1_12248(M737_CRATE *crate)
{
    u8 arrived = 0;
    M737_BOARD *board = lbl_1_bss_0;
    s32 place;

    (void)board;
    switch (crate->step) {
        case 0:
            if (!fn_1_12600(crate)) {
                break;
            }
            place = crate->place + (crate->owner & 2);
            crate->home.x = ((HuVecF *)lbl_1_rodata_524)[place].x;
            crate->home.y = ((HuVecF *)lbl_1_rodata_524)[place].y;
            crate->home.z = ((HuVecF *)lbl_1_rodata_524)[place].z;
            crate->home.y = crate->pos.y;
            PSVECSubtract(&crate->home, &crate->pos, &crate->vel);
            crate->dist = PSVECMag(&crate->vel);
            PSVECScale(&crate->vel, &crate->vel, 0.033333335f);
            fn_1_2788(crate->bubbles, &crate->pos);
            crate->step++;
        case 1: {
            HuVecF p;
            HuVecF d;
            float dist;
            float f;

            crate->pos.x += crate->vel.x;
            crate->pos.z += crate->vel.z;
            p = crate->pos;
            p.y = crate->home.y;
            PSVECSubtract(&crate->home, &p, &d);
            dist = PSVECMag(&d);
            if (dist / crate->dist - 0.5f < 0.0f) {
                f = -(dist / crate->dist - 0.5f);
            }
            else {
                f = dist / crate->dist - 0.5f;
            }
            crate->pos.y = 200.0f - 100.0f * (2.0f * f);
            if (dist < 50.0f) {
                place = crate->place + (crate->owner & 2);
                crate->pos.x = ((HuVecF *)lbl_1_rodata_524)[place].x;
                crate->pos.y = ((HuVecF *)lbl_1_rodata_524)[place].y;
                crate->pos.z = ((HuVecF *)lbl_1_rodata_524)[place].z;
                arrived = 1;
            }
            fn_1_2704(crate->bubbles, &crate->pos);
            fn_1_25F50(&crate->model, &crate->pos);
            if (!arrived) {
                break;
            }
            fn_1_1C8DC(2, 2, (s32)&crate->pos, 0.0f);
            fn_1_25E30(&crate->model, 0x400000);
            fn_1_25E68(&crate->model, 1);
            crate->settled = 1;
            crate->step++;
        }
        case 2:
            if (fn_1_126DC(crate)) {
                fn_1_291C(crate->bubbles);
                crate->state = lbl_1_data_7A4;
                crate->step++;
            }
            break;
    }
}

/* Shrink the crate; whether it is gone (then hidden). */
u8 fn_1_12600(M737_CRATE *crate)
{
    u8 done = 0;
    HuVecF scale;

    crate->scale -= 0.041666668f;
    if (crate->scale < 0.1f) {
        crate->scale = 0.0f;
        fn_1_25E30(&crate->model, 1);
        done = 1;
    }
    scale.x = crate->scale;
    scale.y = 1.0f;
    scale.z = crate->scale;
    fn_1_260FC(&crate->model, &scale);
    return done;
}

/* Grow the crate; whether it is full size. */
u8 fn_1_126DC(M737_CRATE *crate)
{
    u8 done = 0;
    HuVecF scale;

    crate->scale += 0.041666668f;
    if (crate->scale > 1.0f) {
        crate->scale = 1.0f;
        done = 1;
    }
    scale.x = crate->scale;
    scale.y = 1.0f;
    scale.z = crate->scale;
    fn_1_260FC(&crate->model, &scale);
    return done;
}

void fn_1_127AC(M737_CRATE *crate)
{
    if (crate->match == 1) {
    }
}

/* The crate scores for a team: it goes off the board and flies to the team's side. */
void fn_1_127BC(M737_CRATE *crate, s32 owner)
{
    M737_BOARD *board;

    crate->match = 1;
    crate->scale = 1.0f;
    crate->owner = owner;
    board = lbl_1_bss_0;
    crate->place = fn_1_78D8(board, crate->owner / 2);
    fn_1_7A60(board, crate->slot, 0);
    fn_1_15214(2, 0x613, &crate->pos);
    crate->state = lbl_1_data_7B0;
}

/* Clear the crate away. */
void fn_1_128A8(M737_CRATE *crate)
{
    M737_BOARD *board;

    crate->scale = 1.0f;
    crate->carried = 1;
    board = lbl_1_bss_0;
    fn_1_7A60(board, crate->slot, 0);
    crate->state = lbl_1_data_7BC;
}

/* Hide the crate. */
void fn_1_1295C(M737_CRATE *crate)
{
    fn_1_25E30(&crate->model, 1);
}

/* Event 1 (start): the crates rise; the first sounds. */
void fn_1_1298C(M737_CRATE *crate, M737_EVMSG *msg)
{
    if (!lbl_1_bss_6B) {
        lbl_1_bss_6A = 0;
        lbl_1_bss_6B = 1;
    }
    if (!lbl_1_bss_6A) {
        fn_1_13F88(0x60D);
        lbl_1_bss_6A = 1;
    }
    crate->state = lbl_1_data_7C8;
}

/* Event 4 (new round): a crate still on the wall is free again. */
void fn_1_12A50(M737_CRATE *crate, M737_EVMSG *msg)
{
    if (crate->carried != 1) {
        crate->gone = 0;
        crate->lit = 0;
        crate->settled = 0;
        crate->match = 0;
        crate->state = lbl_1_data_7D4;
    }
}

/* Event 5 (stop). */
void fn_1_12AC0(M737_CRATE *crate, M737_EVMSG *msg)
{
    crate->gone = 0;
    crate->lit = 0;
    crate->state = lbl_1_data_7E0;
}

/* Register a member-function handler with a dispatcher (this file's copy for the crates). */
void fn_1_12B14(M737_EVDISPATCH *disp, M737_BOUND *bound, s32 key)
{
    M737_PTMFHANDLER *handler = fn_1_1802C(sizeof(M737_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_F4;
        handler->vtbl = lbl_1_data_7FC;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_211B8(disp, (M737_EVHANDLER *)handler, key);
}

M737_PTMFHANDLER *fn_1_12BC4(M737_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_7FC;
        if (handler) {
            handler->vtbl = lbl_1_data_F4;
        }
        if (del > 0) {
            fn_1_1812C(handler);
        }
    }
    return handler;
}

void fn_1_12C30(M737_PTMFHANDLER *handler, M737_EVMSG *msg)
{
    M737_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

#define M737_LESS(x, pred) ((x) < *(pred)->pivot)
#define M737_NOTGREATER(x, pred) (!(*(pred)->pivot < (x)))

/* The players in order of their groups (fn_1_12C7C, inlined). */
static inline void M737_GroupOrder(s32 *order, s32 num)
{
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < num; i++) {
        order[i] = i | (GwPlayerConf[i].grpNo << 16);
    }
    fn_1_13080(order, order + num);
    for (j = 0; j < num; j++) {
        order[j] &= 7;
    }
    for (k = 0; k < num; k++) { }
}

void fn_1_12C7C(s32 *order, s32 num)
{
    M737_GroupOrder(order, num);
}

/* The first player of each group. */
void fn_1_12D30(s32 *out)
{
    s32 order[4];
    s32 i;

    M737_GroupOrder(order, 4);
    for (i = 0; i < 2; i++) {
        out[i] = order[i];
    }
}

void fn_1_12E0C(s32 *out)
{
    s32 order[4];
    s32 i;

    M737_GroupOrder(order, 4);
    for (i = 0; i < 2; i++) {
        out[i] = order[i];
    }
}

void fn_1_12EE8(s32 *out)
{
    s32 order[4];
    s32 i;

    M737_GroupOrder(order, 4);
    for (i = 0; i < 2; i++) {
        out[i] = order[i];
    }
}

void fn_1_12FC4(s32 *order)
{
    M737_GroupOrder(order, 8);
}

/* The pivot predicate std::sort passes to its partition. */
typedef struct M737_PIVOT_s {
    u8 op;
    s32 *pivot;
} M737_PIVOT;

typedef struct M737_S32X4_s {
    s32 v[4];
} M737_S32X4;

void fn_1_13080(s32 *first, s32 *last)
{
    s32 num;
    s32 *a;
    s32 *b;
    s32 *c;
    s32 *mid;
    s32 tmp;
    M737_PIVOT pred;

    for (;;) {
        num = last - first;
        if (num <= 1) {
            return;
        }
        if (num <= 20) {
            fn_1_13AE8(first, last);
            return;
        }
        if (!lbl_1_bss_74) {
            lbl_1_bss_70 = -4;
            lbl_1_bss_74 = 1;
        }
        a = first + (num / 4 + lbl_1_bss_70 % 5);
        if (++lbl_1_bss_70 >= 5) {
            lbl_1_bss_70 = -4;
        }
        b = first + (num * 3 / 4 + lbl_1_bss_70 % 5);
        if (++lbl_1_bss_70 >= 5) {
            lbl_1_bss_70 = -4;
        }
        c = last - 1;
        fn_1_132E4(a, b, c);
        pred.pivot = c;
        mid = fn_1_133D4(first, c, &pred);
        if (mid == first) {
            tmp = *mid;
            *mid = *c;
            *c = tmp;
            mid++;
            pred.pivot = first;
            first = fn_1_13700(mid, last, &pred);
            continue;
        }
        if (mid - first < last - mid) {
            fn_1_13080(first, mid);
            first = mid;
        }
        else {
            fn_1_13080(mid, last);
            last = mid;
        }
    }
}

void fn_1_132E4(s32 *a, s32 *b, s32 *c)
{
    u8 aLeC = *a <= *c;
    u8 cLeB = *c <= *b;
    s32 tmp;

    if (aLeC && cLeB) {
        return;
    }
    if (!aLeC && !cLeB) {
        tmp = *a;
        *a = *b;
        *b = tmp;
        return;
    }
    if (*b < *a) {
        tmp = *a;
        *a = *b;
        *b = tmp;
    }
    if (aLeC) {
        tmp = *b;
        *b = *c;
        *c = tmp;
    }
    else {
        tmp = *a;
        *a = *c;
        *c = tmp;
    }
}

s32 *fn_1_133D4(s32 *first, s32 *last, M737_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M737_LESS(*first, pred);
    last--;
    outLast = !M737_LESS(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M737_LESS(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M737_LESS(*first, pred)) {
                first++;
            }
            if (first == last) {
                return first;
            }
            last--;
        }
        tmp = *first;
        *first = *last;
        *last = tmp;
    }
    j = last;
    i = first + 1;
    for (;;) {
        while (M737_LESS(*i, pred)) {
            i++;
        }
        while (!M737_LESS(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

s32 *fn_1_13700(s32 *first, s32 *last, M737_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M737_NOTGREATER(*first, pred);
    last--;
    outLast = !M737_NOTGREATER(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M737_NOTGREATER(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M737_NOTGREATER(*first, pred)) {
                first++;
            }
            if (first == last) {
                return first;
            }
            last--;
        }
        tmp = *first;
        *first = *last;
        *last = tmp;
    }
    j = last;
    i = first + 1;
    for (;;) {
        while (M737_NOTGREATER(*i, pred)) {
            i++;
        }
        while (!M737_NOTGREATER(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

void fn_1_13AE8(s32 *first, s32 *last)
{
    s32 *end;
    s32 *it;
    s32 *min;
    s32 tmp;

    if (first == last) {
        return;
    }
    for (end = last - 1; first < end; first++) {
        min = first;
        if (first != last) {
            for (it = first + 1; it != last; it++) {
                if (*it < *min) {
                    min = it;
                }
            }
        }
        if (min != first) {
            tmp = *min;
            *min = *first;
            *first = tmp;
        }
    }
}

