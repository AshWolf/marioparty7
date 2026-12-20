#include "REL/m717dll.h"

/* The scores, the darts, the wall with its four targets and the microphone prompt.
   A dart flies at the wall; one that hits a target scores its points and sticks to it. */

/* Score box position of each player (x, y). */
const float lbl_1_rodata_1180[4][2] = { { 0.0f, 360.0f }, { 143.33333f, 360.0f }, { 286.66666f, 360.0f }, { 430.0f, 360.0f } };
/* Score y when hidden and when shown. */
const s32 lbl_1_rodata_11A0[2] = { 504, 420 };

extern M717_PTMF lbl_1_data_64C;
extern M717_VTBL lbl_1_data_658;
extern char lbl_1_data_668[];
extern char lbl_1_data_678[];
extern M717_PTMF lbl_1_data_68C;
extern M717_PTMF lbl_1_data_698;
extern M717_PTMF lbl_1_data_6A4;
extern M717_VTBL lbl_1_data_6B0;

M717_PTMF lbl_1_data_4D8 = { 0, -1, fn_1_A2EC };
M717_PTMF lbl_1_data_4E4 = { 0, -1, fn_1_A3C4 };
M717_VTBL lbl_1_data_4F0 = { NULL, NULL, { fn_1_A2A4 } };
M717_PTMF lbl_1_data_500 = { 0, -1, fn_1_AF48 };
M717_PTMF lbl_1_data_50C = { 0, -1, fn_1_BDB8 };
char lbl_1_data_518[] = "all-fukiya-null";
M717_PTMF lbl_1_data_528 = { 0, -1, fn_1_AF48 };
M717_PTMF lbl_1_data_534 = { 0, -1, fn_1_AF4C };
M717_PTMF lbl_1_data_540 = { 0, -1, fn_1_B4A8 };
M717_PTMF lbl_1_data_54C = { 0, -1, fn_1_B6E8 };
M717_PTMF lbl_1_data_558 = { 0, -1, fn_1_BDB8 };
M717_VTBL lbl_1_data_564 = { NULL, NULL, { fn_1_BD00 } };
char lbl_1_data_570[] = "all-trgfck10";
char lbl_1_data_57D[] = "all-trgfck20";
char lbl_1_data_58A[] = "all-trgfck30";
char lbl_1_data_597[] = "all-trgfck50";
/* Object each target's arm holds it by. */
char *lbl_1_data_5A4[4] = { lbl_1_data_570, lbl_1_data_57D, lbl_1_data_58A, lbl_1_data_597 };
char lbl_1_data_5B4[] = "all-trgt-point10";
char lbl_1_data_5C5[] = "all-trgt-point20";
char lbl_1_data_5D6[] = "all-trgt-point30";
char lbl_1_data_5E7[] = "all-trgt-point50";
/* Object at the centre of each target. */
char *lbl_1_data_5F8[4] = { lbl_1_data_5B4, lbl_1_data_5C5, lbl_1_data_5D6, lbl_1_data_5E7 };
M717_PTMF lbl_1_data_608 = { 0, -1, fn_1_CB98 };
char lbl_1_data_614[] = "m717-trgt-point0";

/* Stores a vector into a float[3]-style field (the game indexes the copy's members). */
#define M717_VecStore(dst, src) \
    { \
        ((float *)&(dst))[0] = (src).x; \
        ((float *)&(dst))[1] = (src).y; \
        ((float *)&(dst))[2] = (src).z; \
    }

static inline HuVecF *M717_VecRef(HuVecF *v)
{
    return v;
}

static inline void M717_ScoreStateSet(M717_SCORE *this, M717_PTMF state)
{
    this->state = state;
}

static inline s32 M717_PlayerCharNo(M717_PLAYER *player)
{
    s32 charNo = player->charNo;

    return charNo;
}

static inline s16 M717_TurnNo(M717_GAME *game)
{
    return game->turnNo;
}

M717_SCORE *fn_1_9D3C(M717_SCORE *this)
{
    fn_1_31C(&this->base, 0x6A, 0, 0);
    this->base.vtbl = &lbl_1_data_4F0;
    memset(&this->w, 0, sizeof(M717_SCOREWORK));
    fn_1_9E40(this);
    return this;
}

M717_SCORE *fn_1_9DA0(M717_SCORE *this, s16 del)
{
    s32 i;

    if (this) {
        this->base.vtbl = &lbl_1_data_4F0;
        for (i = 0; i < 4; i++) {
            MgScoreBoxKill(this->w.player[i].boxId);
            MgScoreKill(this->w.player[i].num);
        }
        fn_1_3D4(&this->base, 0);
        if (del > 0) {
            fn_1_3E84(this);
        }
    }
    return this;
}

/* Makes a box and a number for each player, hidden. */
void fn_1_9E40(M717_SCORE *this)
{
    s32 i;
    MGSCORE *num;
    HUSPR_GROUPID boxId;
    M717_PLAYER *player;

    for (i = 0; i < 4; i++) {
        s16 charNo;

        player = lbl_1_bss_0.player[i];
        charNo = M717_PlayerCharNo(player);
        boxId = MgScoreBoxCreateChar(0x68, 0x30, charNo);
        MgScoreBoxCharColorSet(boxId, i);
        MgScoreBoxTPLvlSet(boxId, 0.8f);
        MgScoreBoxPosSet(boxId, 52.0f + (21.0f + lbl_1_rodata_1180[i][0]), 24.0f + (36.0f + lbl_1_rodata_1180[i][1]));
        MgScoreBoxDispSet(boxId, FALSE);
        this->w.player[i].boxId = boxId;
        num = MgScoreCreate(0xBA001A, -1, TRUE);
        MgScoreDigitNumSet(num, 3);
        MgScoreSpeedSet(num, 0);
        MgScoreTPLvlSet(num, 1.0f);
        MgScorePosSet(num, 48.0f + (21.0f + lbl_1_rodata_1180[i][0]), 24.0f + (36.0f + lbl_1_rodata_1180[i][1]));
        MgScoreColorSet(num, 255, 216, 21);
        MgScoreDispOff(num);
        this->w.player[i].num = num;
    }
    this->w.hideF = TRUE;
    M717_ScoreStateSet(this, lbl_1_data_4D8);
}

static inline void M717_ScoreShow(M717_SCORE *this)
{
    s32 i;
    MGSCORE *num;
    s16 boxId;

    for (i = 0; i < 4; i++) {
        boxId = this->w.player[i].boxId;
        num = this->w.player[i].num;
        MgScoreBoxDispSet(boxId, TRUE);
        MgScoreDispOn(num);
    }
}

void fn_1_A07C(M717_SCORE *this)
{
    M717_ScoreShow(this);
}

/* Shows each score and slides the boxes in or out, one after another. */
static inline void M717_ScoreUpdate(M717_SCORE *this)
{
    s32 i;
    s16 boxId;
    MGSCORE *num;
    s32 time;
    float y;

    for (i = 0; i < 4; i++) {
        boxId = this->w.player[i].boxId;
        num = this->w.player[i].num;
        MgScoreValueIntSet(num, this->w.player[i].score);
        time = this->w.time - i * 8;
        if (time > 60) {
            time = 60;
        }
        if (time != this->w.player[i].lastTime) {
            y = fn_1_22DC(lbl_1_rodata_11A0[0], lbl_1_rodata_11A0[1], time, 60);
            MgScoreBoxPosSet(boxId, 52.0f + (21.0f + lbl_1_rodata_1180[i][0]), y);
            MgScorePosSet(num, 48.0f + (21.0f + lbl_1_rodata_1180[i][0]), y);
            this->w.player[i].lastTime = time;
        }
    }
}

void fn_1_A0FC(M717_SCORE *this)
{
    M717_ScoreUpdate(this);
}

void fn_1_A2A4(M717_SCORE *this)
{
    if (fn_1_11828(&this->state)) {
        ((void (*)(M717_SCORE *))this->state.func)((M717_SCORE *)((u8 *)this + this->state.thisOfs));
    }
}

/* Waits for the game to start, then slides the scores in. */
void fn_1_A2EC(M717_SCORE *this)
{
    s32 i;
    MGSCORE *num;
    s16 boxId;

    switch (MgSeqModeGet()) {
        case 5:
            for (i = 0; i < 4; i++) {
                boxId = this->w.player[i].boxId;
                num = this->w.player[i].num;
                MgScoreBoxDispSet(boxId, TRUE);
                MgScoreDispOn(num);
            }
            this->w.hideF = FALSE;
            this->w.time = 92;
            M717_ScoreStateSet(this, lbl_1_data_4E4);
            break;
    }
}

void fn_1_A3C4(M717_SCORE *this)
{
    if (this->w.hideF) {
        if (this->w.time > 0) {
            this->w.time--;
        }
    } else if (this->w.time < 92) {
        this->w.time++;
    }
    M717_ScoreUpdate(this);
}

void fn_1_A5AC(void)
{
}

/* Collision groups of the four targets, then of the five darts. */
const u32 lbl_1_rodata_11D0[4] = { 0x20, 0x40, 0x80, 0x100 };
const u32 lbl_1_rodata_11E0[5] = { 0x1, 0x2, 0x4, 0x8, 0x10 };
/* What each dart collides with: the targets and the other darts. */
const u32 lbl_1_rodata_11F4[5] = { 0x1FE, 0x1FD, 0x1FB, 0x1F7, 0x1EF };
/* Points of each target. */
const s32 lbl_1_rodata_1208[4] = { 10, 20, 30, 50 };

static inline void M717_DartStateSet(M717_BOARD *this, s32 no, M717_PTMF state)
{
    this->w.dart[no].state = state;
}

static inline void M717_BoardStateSet(M717_BOARD *this, M717_PTMF state)
{
    this->state = state;
}

static inline s16 M717_GameMdlGet(M717_GAME *game, s32 no)
{
    return game->base.obj->mdlId[no];
}

M717_BOARD *fn_1_A5B0(M717_BOARD *this, s16 *mdl)
{
    s32 i;

    fn_1_31C(&this->base, 0x68, 0, 0);
    this->base.vtbl = &lbl_1_data_564;
    {
        M717_BOARDWORK *w = &this->w;

        __construct_array(w->dart, fn_1_A73C, fn_1_A6E4, sizeof(M717_DART), 5);
    }
    memset(&this->w, 0, sizeof(M717_BOARDWORK));
    for (i = 0; i < 2; i++) {
        this->w.mdl[i] = (s16)(s32)mdl[i];
    }
    fn_1_A82C(this);
    return this;
}

M717_BOARDWORK *fn_1_A680(M717_BOARDWORK *this, s16 del)
{
    if (this) {
        __destroy_arr(this->dart, fn_1_A6E4, sizeof(M717_DART), 5);
        if (del > 0) {
            fn_1_3E84(this);
        }
    }
    return this;
}

static inline void M717_ColDtor(M717_COLOBJ *col, s16 del)
{
    if (col) {
        if (del > 0) {
            fn_1_3E84(col);
        }
    }
}

M717_DART *fn_1_A6E4(M717_DART *this, s16 del)
{
    if (this) {
        M717_ColDtor(&this->col, 0);
        if (del > 0) {
            fn_1_3E84(this);
        }
    }
    return this;
}

M717_DART *fn_1_A73C(M717_DART *this)
{
    memset(&this->col, 0, 4);
    return this;
}

static inline void M717_BoardWorkDtor(M717_BOARDWORK *this, s16 del)
{
    if (this) {
        __destroy_arr(this->dart, fn_1_A6E4, sizeof(M717_DART), 5);
        if (del > 0) {
            fn_1_3E84(this);
        }
    }
}

M717_BOARD *fn_1_A778(M717_BOARD *this, s16 del)
{
    s32 i;

    if (this) {
        this->base.vtbl = &lbl_1_data_564;
        for (i = 0; i < 5; i++) {
            Hu3DModelKill(this->w.dart[i].mdl);
        }
        M717_BoardWorkDtor(&this->w, 0);
        fn_1_3D4(&this->base, 0);
        if (del > 0) {
            fn_1_3E84(this);
        }
    }
    return this;
}

/* Makes the five darts at the blowpipe, hidden. */
void fn_1_A82C(M717_BOARD *this)
{
    u32 group[5] = { 0x1, 0x2, 0x4, 0x8, 0x10 };
    HuVecF pos;
    s16 mdl;
    s16 hitMdl;
    s32 i;
    M717_COLOBJ *col;

    mdl = M717_GameMdlGet(lbl_1_bss_0.game, 1);
    Hu3DModelObjPosGet(mdl, lbl_1_data_518, &pos);
    this->w.startPos.x = pos.x;
    this->w.startPos.y = pos.y;
    this->w.startPos.z = pos.z;
    for (i = 0; i < 5; i++) {
        mdl = Hu3DModelLink(this->w.mdl[0]);
        Hu3DModelAttrSet(mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdl, HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(mdl, 0);
        hitMdl = Hu3DModelLink(this->w.mdl[1]);
        Hu3DModelAttrSet(hitMdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(hitMdl, HU3D_MOTATTR_PAUSE);
        Hu3DMotionTimeSet(hitMdl, 0.0f);
        Hu3DModelLayerSet(hitMdl, 1);
        this->w.dart[i].mdl = mdl;
        this->w.dart[i].hitMdl = hitMdl;
        M717_VecStore(this->w.dart[i].pos, pos);
        this->w.dart[i].no = i;
        this->w.dart[i].mode = 0;
        M717_DartStateSet(this, i, lbl_1_data_500);
        col = &this->w.dart[i].col;
        col->active = FALSE;
        col->group = group[i];
        col->type = 3;
        col->mask = lbl_1_rodata_11F4[i];
        col->hit = 0;
        col->end.x = 10.0f;
        fn_1_D9C0(lbl_1_bss_0.colman, col);
    }
    M717_BoardStateSet(this, lbl_1_data_50C);
}

/* Puts all the darts back for the next player. */
void fn_1_AAC4(M717_BOARD *this, s32 playerNo)
{
    s32 i;
    s16 mdl;
    M717_COLOBJ *col;

    for (i = 0; i < 5; i++) {
        mdl = this->w.dart[i].mdl;
        Hu3DModelAttrSet(mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdl, HU3D_MOTATTR_PAUSE);
        M717_VecStore(this->w.dart[i].pos, this->w.startPos);
        this->w.dart[i].mode = 0;
        M717_DartStateSet(this, i, lbl_1_data_528);
        PSMTXIdentity(this->w.dart[i].mtx);
        col = &this->w.dart[i].col;
        col->active = FALSE;
    }
    this->w.playerNo = playerNo;
    this->w.pullNum = 0;
    this->w.doneF = FALSE;
}

/* Fires the next dart. */
void fn_1_AC10(M717_BOARD *this)
{
    s32 no;
    s16 mdl;
    M717_COLOBJ *col;

    if (this->w.pullNum < 5) {
        no = this->w.pullNum;
        mdl = this->w.dart[no].mdl;
        Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(mdl, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrSet(mdl, HU3D_MOTATTR_LOOP);
        Hu3DModelShadowSet(mdl);
        M717_VecStore(this->w.dart[no].pos, this->w.startPos);
        this->w.dart[no].rot.x = this->w.dart[no].rot.y = this->w.dart[no].rot.z = 0.0f;
        PSMTXIdentity(this->w.dart[no].mtx);
        this->w.dart[no].speed = 50.000004f;
        this->w.dart[no].mode = 1;
        this->w.dart[no].pieceNo = -1;
        this->w.dart[no].time = 0;
        M717_DartStateSet(this, no, lbl_1_data_534);
        col = &this->w.dart[no].col;
        col->active = TRUE;
        col->mask = lbl_1_rodata_11F4[no];
        col->pos.x = this->w.startPos.x;
        col->pos.y = this->w.startPos.y;
        col->pos.z = this->w.startPos.z;
        this->w.pullNum++;
    }
}

/* Runs each dart and places its model: one stuck to something follows its matrix. */
static inline void M717_DartUpdate(M717_BOARD *this)
{
    s32 i;
    s16 mdl;

    for (i = 0; i < 5; i++) {
        if (fn_1_11828(&this->w.dart[i].state)) {
            ((void (*)(M717_BOARD *, s32))this->w.dart[i].state.func)(
                (M717_BOARD *)((u8 *)this + this->w.dart[i].state.thisOfs), i);
        }
        mdl = this->w.dart[i].mdl;
        switch (this->w.dart[i].mode) {
            case 2:
            case 3:
                Hu3DModelMtxSet(mdl, &this->w.dart[i].mtx);
                Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
                break;
            default:
                Hu3DModelMtxSet(mdl, &this->w.dart[i].mtx);
                Hu3DModelPosSetV(mdl, &this->w.dart[i].pos);
                break;
        }
        mdl = this->w.dart[i].hitMdl;
        if (!(Hu3DModelAttrGet(mdl) & HU3D_ATTR_DISPOFF) && Hu3DMotionEndCheck(mdl)) {
            Hu3DModelAttrSet(mdl, HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_ADF4(M717_BOARD *this)
{
    M717_DartUpdate(this);
}

void fn_1_AF48(M717_BOARD *this, s32 no)
{
}

static inline HuVecF M717_WallPos(void)
{
    M717_PIECES *pieces = lbl_1_bss_0.pieces;

    return pieces->w.wallPos;
}

static inline HuVecF M717_WallRot(void)
{
    M717_PIECES *pieces = lbl_1_bss_0.pieces;

    return pieces->w.wallRot;
}

static inline void M717_WallHitSet(void)
{
    M717_PIECES *pieces = lbl_1_bss_0.pieces;

    pieces->w.wallHitF = TRUE;
}

static inline void M717_ScoreAdd(s32 points, s16 playerNo)
{
    M717_SCORE *score = lbl_1_bss_0.score;

    score->w.player[playerNo].score += points;
}

/* A flying dart: moves on until it reaches the wall or hits a target. */
void fn_1_AF4C(M717_BOARD *this, s32 no)
{
    Mtx mtx;
    HuVecF pos;
    HuVecF wallPos;
    HuVecF ofs;
    HuVecF effPos;
    s16 mdl;
    s32 time;

    pos = this->w.dart[no].pos;
    wallPos = M717_WallPos();
    pos.z -= this->w.dart[no].speed;
    M717_VecStore(this->w.dart[no].pos, pos);
    M717_VecStore(this->w.dart[no].col.pos, pos);
    if (pos.z <= wallPos.z || fn_1_B8D4(this, no)) {
        mdl = this->w.dart[no].mdl;
        Hu3DModelAttrSet(mdl, HU3D_MOTATTR_PAUSE);
        Hu3DModelShadowReset(mdl);
        this->w.dart[no].col.mask = 0;
        if (this->w.dart[no].pieceNo == -1) {
            PSVECSubtract(&pos, &wallPos, &ofs);
            ofs.z = 0.0f;
            PSVECAdd(&wallPos, &ofs, &pos);
            PSMTXTrans(mtx, pos.x, pos.y, pos.z);
            this->w.dart[no].mode = 2;
            M717_VecStore(this->w.dart[no].pos, ofs);
            PSMTXCopy(mtx, this->w.dart[no].mtx);
            M717_DartStateSet(this, no, lbl_1_data_540);
            M717_WallHitSet();
            fn_1_3B50(0x587, pos, 127, 48.0f, 80.0f, 1);
        } else {
            this->w.dart[no].mode = 3;
            M717_DartStateSet(this, no, lbl_1_data_54C);
            M717_ScoreAdd(lbl_1_rodata_1208[this->w.dart[no].pieceNo], this->w.playerNo);
        }
        mdl = this->w.dart[no].hitMdl;
        Hu3DMotionTimeSet(mdl, 0.0f);
        Hu3DModelAttrReset(mdl, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelPosSet(mdl, pos.x, pos.y, pos.z - 10.0f);
        if (no == 4) {
            this->w.doneF = TRUE;
        }
    } else {
        time = this->w.dart[no].time + 1;
        time %= 1;
        if (time == 0) {
            HuVecF effVel = { 0.0f, 0.0f, 0.0f };

            effPos.x = pos.x;
            effPos.y = pos.y;
            effPos.z = pos.z;
            effPos.x += -10.0f + 20.0f * frandf();
            effPos.y += -10.0f + 20.0f * frandf();
            effVel.x = -7.0f + 14.0f * frandf();
            effVel.y = -7.0f + 14.0f * frandf();
            fn_1_10D84(lbl_1_bss_0.obj2C, effPos, effVel, 30.0f);
        }
        this->w.dart[no].time = time;
    }
}

static inline float M717_Fabs(float x)
{
    return fabs(x);
}

/* A dart stuck in the wall: turns with it. */
void fn_1_B4A8(M717_BOARD *this, s32 no)
{
    Mtx mtx;
    Mtx rotMtx;
    HuVecF ofs;
    HuVecF wallPos;
    HuVecF wallRot;
    HuVecF pos;

    ofs = this->w.dart[no].pos;
    wallPos = M717_WallPos();
    wallRot = M717_WallRot();
    PSVECAdd(&ofs, &wallPos, &pos);
    PSMTXTrans(mtx, pos.x, pos.y, pos.z);
    wallRot.y = M717_Fabs(wallRot.y);
    PSMTXRotRad(rotMtx, 'Y', 0.017453292f * wallRot.y);
    PSMTXConcat(mtx, rotMtx, mtx);
    PSMTXCopy(mtx, this->w.dart[no].mtx);
    M717_VecStore(this->w.dart[no].rot, wallRot);
    Hu3DMtxTransGet(mtx, &pos);
    M717_VecStore(this->w.dart[no].col.pos, pos);
    if (wallRot.y >= 81.0f) {
        Hu3DModelAttrSet(this->w.dart[no].mdl, HU3D_ATTR_DISPOFF);
    }
}

static inline HuVecF M717_PiecePos(s32 no)
{
    M717_PIECES *pieces = lbl_1_bss_0.pieces;

    return pieces->w.piece[no].pos;
}

static inline HuVecF M717_PieceRot(s32 no)
{
    M717_PIECES *pieces = lbl_1_bss_0.pieces;

    return pieces->w.piece[no].rot;
}

/* A dart stuck in a target: swings with it. */
void fn_1_B6E8(M717_BOARD *this, s32 no)
{
    Mtx mtx;
    Mtx rotMtx;
    HuVecF ofs;
    HuVecF piecePos;
    HuVecF pieceRot;
    HuVecF pos;

    ofs = this->w.dart[no].pos;
    piecePos = M717_PiecePos(this->w.dart[no].pieceNo);
    pieceRot = M717_PieceRot(this->w.dart[no].pieceNo);
    PSVECAdd(&ofs, &piecePos, &pos);
    PSMTXTrans(mtx, pos.x, pos.y, pos.z);
    PSMTXRotRad(rotMtx, 'X', 0.017453292f * pieceRot.x);
    PSMTXConcat(mtx, rotMtx, mtx);
    PSMTXCopy(mtx, this->w.dart[no].mtx);
    M717_VecStore(this->w.dart[no].rot, pieceRot);
    Hu3DMtxTransGet(mtx, &pos);
    M717_VecStore(this->w.dart[no].col.pos, pos);
}

/* How far a dart is pushed aside by one already stuck there. */
const float lbl_1_rodata_126C[4] = { 5.0f, -275.0f, 0.0f, 10.0f };

/* Checks a flying dart against the targets: returns 1 once it sticks in one. */
u8 fn_1_B8D4(M717_BOARD *this, s32 no)
{
    Mtx mtx;
    HuVecF pos;
    HuVecF piecePos;
    HuVecF ofs;
    HuVecF hitPos;
    HuVecF tmp;
    float speed;
    float dz;
    s32 i;
    s32 j;
    M717_COLOBJ *col;

    col = &this->w.dart[no].col;
    pos = this->w.dart[no].pos;
    speed = this->w.dart[no].speed;
    if (!(col->hit & lbl_1_rodata_11F4[no])) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (col->hit & lbl_1_rodata_11D0[i]) {
            tmp = M717_PiecePos(i);
            piecePos.x = tmp.x;
            piecePos.y = tmp.y;
            piecePos.z = tmp.z;
            dz = piecePos.z - pos.z;
            if (M717_Fabs(dz) < speed && dz < 0.0f) {
                PSVECSubtract(&pos, &piecePos, &ofs);
                pos.x = ofs.x;
                pos.y = ofs.y;
                pos.z = ofs.z;
                pos.z = 0.0f;
                PSVECAdd(&pos, &piecePos, &hitPos);
                PSMTXTrans(mtx, hitPos.x, hitPos.y, hitPos.z);
                M717_VecStore(this->w.dart[no].pos, pos);
                PSMTXCopy(mtx, this->w.dart[no].mtx);
                this->w.dart[no].pieceNo = i;
                if (i == 3) {
                    fn_1_3B50(0x586, pos, 127, 48.0f, 80.0f, 1);
                } else {
                    fn_1_3B50(0x585, pos, 127, 48.0f, 80.0f, 1);
                }
                return 1;
            } else if (dz > 0.0f) {
                col->mask &= ~lbl_1_rodata_11D0[i];
            }
        }
    }
    for (j = 0; j < 5; j++) {
        if (no != j && (col->hit & lbl_1_rodata_11E0[j])
            && (this->w.dart[j].mode == 3 || this->w.dart[j].mode == 2)) {
            Hu3DMtxTransGet(this->w.dart[j].mtx, &piecePos);
            dz = piecePos.z - pos.z;
            if (!(dz > 0.0f) && !(dz < -50.000004f)) {
                if (this->w.dart[j].pos.x - pos.x < 0.0f) {
                    pos.x = lbl_1_rodata_126C[0] + piecePos.x;
                } else {
                    pos.x = piecePos.x - lbl_1_rodata_126C[0];
                }
                break;
            }
        }
    }
    return 0;
}

void fn_1_BD00(M717_BOARD *this)
{
    if (fn_1_11828(&this->state)) {
        ((void (*)(M717_BOARD *))this->state.func)((M717_BOARD *)((u8 *)this + this->state.thisOfs));
    }
}

void fn_1_BD48(M717_BOARD *this)
{
    switch (MgSeqModeGet()) {
        case 5:
            M717_BoardStateSet(this, lbl_1_data_558);
            break;
    }
}

static inline s32 M717_GameMode(M717_GAME *game)
{
    return game->mode;
}

/* Runs the darts; when the time runs out the turn ends. */
void fn_1_BDB8(M717_BOARD *this)
{
    s32 mode;

    M717_DartUpdate(this);
    mode = M717_GameMode(lbl_1_bss_0.game);
    if (mode == 4 && lbl_1_bss_0.timer && MgTimerDoneCheck(lbl_1_bss_0.timer)) {
        this->w.pullNum = 5;
        this->w.doneF = TRUE;
    }
}

void fn_1_BF5C(void)
{
}

void *fn_1_BF60(void *this, s16 del)
{
    if (this && del > 0) {
        fn_1_3E84(this);
    }
    return this;
}

/* Speed of each target's swing, and the radius it is hit within. */
const float lbl_1_rodata_127C[4] = { 0.5f, 0.75f, 1.0f, 1.25f };
const float lbl_1_rodata_128C[4] = { 63.7f, 55.9f, 48.1f, 39.9f };

static inline void M717_PiecesStateSet(M717_PIECES *this, M717_PTMF state)
{
    this->state = state;
}

M717_PIECES *fn_1_BFAC(M717_PIECES *this, s16 *mdl)
{
    s32 i;

    fn_1_31C(&this->base, 0x65, 0, 0);
    this->base.vtbl = &lbl_1_data_658;
    {
        M717_PIECESWORK *w = &this->w;

        __construct_array(w->piece, fn_1_C138, fn_1_C0E0, sizeof(M717_PIECE), 4);
    }
    memset(&this->w, 0, sizeof(M717_PIECESWORK));
    for (i = 0; i < 9; i++) {
        this->w.mdl[i] = (s16)(s32)mdl[i];
    }
    fn_1_C1FC(this);
    return this;
}

M717_PIECESWORK *fn_1_C07C(M717_PIECESWORK *this, s16 del)
{
    if (this) {
        __destroy_arr(this->piece, fn_1_C0E0, sizeof(M717_PIECE), 4);
        if (del > 0) {
            fn_1_3E84(this);
        }
    }
    return this;
}

M717_PIECE *fn_1_C0E0(M717_PIECE *this, s16 del)
{
    if (this) {
        M717_ColDtor(&this->col, 0);
        if (del > 0) {
            fn_1_3E84(this);
        }
    }
    return this;
}

M717_PIECE *fn_1_C138(M717_PIECE *this)
{
    memset(&this->col, 0, 4);
    return this;
}

static inline void M717_PiecesWorkDtor(M717_PIECESWORK *this, s16 del)
{
    if (this) {
        __destroy_arr(this->piece, fn_1_C0E0, sizeof(M717_PIECE), 4);
        if (del > 0) {
            fn_1_3E84(this);
        }
    }
}

M717_PIECES *fn_1_C174(M717_PIECES *this, s16 del)
{
    if (this) {
        this->base.vtbl = &lbl_1_data_658;
        M717_PiecesWorkDtor(&this->w, 0);
        fn_1_3D4(&this->base, 0);
        if (del > 0) {
            fn_1_3E84(this);
        }
    }
    return this;
}

/* Sets up the wall and hangs the four targets on their arms. */
void fn_1_C1FC(M717_PIECES *this)
{
    HuVecF pos;
    u32 group[4] = { 0x20, 0x40, 0x80, 0x100 };
    s16 mdl;
    s16 armMdl;
    s32 i;
    M717_COLOBJ *col;

    mdl = this->w.mdl[0];
    Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdl, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(mdl, HU3D_MOTATTR_LOOP);
    Hu3DModelObjPosGet(mdl, lbl_1_data_614, &pos);
    this->w.wallMdl = mdl;
    this->w.wallPos.x = pos.x;
    this->w.wallPos.y = pos.y;
    this->w.wallPos.z = pos.z;
    for (i = 0; i < 4; i++) {
        mdl = this->w.mdl[i + 1];
        armMdl = this->w.mdl[i + 5];
        Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(armMdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdl, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrSet(armMdl, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrReset(mdl, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(armMdl, HU3D_MOTATTR_LOOP);
        Hu3DMotionSpeedSet(armMdl, lbl_1_rodata_127C[i]);
        Hu3DModelHookSet(armMdl, lbl_1_data_5A4[i], mdl);
        Hu3DModelObjPosGet(mdl, lbl_1_data_5F8[i], &pos);
        this->w.piece[i].mdl = mdl;
        this->w.piece[i].mdl2 = armMdl;
        M717_VecStore(this->w.piece[i].basePos, pos);
        {
            HuVecF *src = M717_VecRef(&this->w.piece[i].basePos);

            M717_VecStore(this->w.piece[i].pos, *src);
        }
        col = &this->w.piece[i].col;
        col->active = TRUE;
        col->group = group[i];
        col->type = 3;
        col->mask = 0;
        col->hit = 0;
        col->end.x = lbl_1_rodata_128C[i];
        col->pos.x = pos.x;
        col->pos.y = pos.y;
        col->pos.z = pos.z;
        fn_1_D9C0(lbl_1_bss_0.colman, col);
    }
    this->w.seNo = -1;
    M717_PiecesStateSet(this, lbl_1_data_608);
}

/* Swings the targets out. */
void fn_1_C4F8(M717_PIECES *this)
{
    s32 i;
    s16 armMdl;

    for (i = 0; i < 4; i++) {
        armMdl = this->w.piece[i].mdl2;
        Hu3DModelAttrReset(armMdl, HU3D_MOTATTR_PAUSE);
        this->w.piece[i].mode = 0;
    }
    this->w.state = 0;
    this->w.seNo = HuAudFXPlay(0x583);
}

/* Moves the targets and the wall. state: 0 swinging, 1 stop, 2 stopped, 3 lower, 4 raise, 5 done. */
void fn_1_C584(M717_PIECES *this)
{
    HuVecF rot;
    HuVecF pos;
    Mtx mtx;
    s32 i;
    s32 doneNum;
    s16 mdl;
    s16 armMdl;
    M717_COLOBJ *col;

    doneNum = 0;
    for (i = 0; i < 4; i++) {
        mdl = this->w.piece[i].mdl;
        armMdl = this->w.piece[i].mdl2;
        col = &this->w.piece[i].col;
        switch (this->w.piece[i].mode) {
            case 0:
                if (Hu3DMotionEndCheck(armMdl)) {
                    Hu3DModelAttrSet(armMdl, HU3D_MOTATTR_REV);
                    Hu3DModelAttrReset(armMdl, HU3D_MOTATTR_PAUSE);
                    this->w.piece[i].mode++;
                }
                break;
            case 1:
                if (Hu3DMotionEndCheck(armMdl)) {
                    Hu3DModelAttrReset(armMdl, HU3D_MOTATTR_REV);
                    if (this->w.state == 1) {
                        Hu3DModelAttrSet(armMdl, HU3D_MOTATTR_PAUSE);
                        this->w.piece[i].mode++;
                    } else {
                        Hu3DModelAttrReset(armMdl, HU3D_MOTATTR_PAUSE);
                        this->w.piece[i].mode = 0;
                    }
                }
                break;
            case 2:
                if (this->w.state == 2) {
                    this->w.piece[i].mode++;
                } else {
                    doneNum++;
                }
                break;
            case 3:
                if (this->w.state == 3) {
                    this->w.piece[i].mode++;
                }
                break;
            case 4:
                Hu3DModelAttrReset(mdl, HU3D_MOTATTR_REV);
                Hu3DModelAttrReset(mdl, HU3D_MOTATTR_PAUSE);
                this->w.piece[i].mode++;
                break;
            case 5:
                if (Hu3DMotionEndCheck(mdl)) {
                    this->w.piece[i].mode++;
                }
                break;
            case 6:
                if (this->w.state == 4) {
                    Hu3DModelAttrSet(mdl, HU3D_MOTATTR_REV);
                    Hu3DModelAttrReset(mdl, HU3D_MOTATTR_PAUSE);
                    this->w.piece[i].mode++;
                } else {
                    doneNum++;
                }
                break;
            case 7:
                if (Hu3DMotionEndCheck(mdl)) {
                    this->w.piece[i].mode++;
                }
                break;
            case 8:
                doneNum++;
                break;
        }
        Hu3DMotionCalc(armMdl);
        Hu3DModelObjPosGet(armMdl, lbl_1_data_5F8[i], &pos);
        Hu3DMotionCalc(mdl);
        Hu3DModelObjMtxGet(mdl, lbl_1_data_5F8[i], mtx);
        Hu3DMtxRotGet(mtx, &rot);
        M717_VecStore(this->w.piece[i].basePos, this->w.piece[i].pos);
        M717_VecStore(this->w.piece[i].pos, pos);
        M717_VecStore(this->w.piece[i].rot, rot);
        col->pos.x = pos.x;
        col->pos.y = pos.y;
        col->pos.z = pos.z;
    }
    switch (this->w.state) {
        case 1:
            if (doneNum >= 4) {
                this->w.time = 0;
                this->w.state = 2;
                if (this->w.seNo != -1) {
                    HuAudFXStop(this->w.seNo);
                    this->w.seNo = -1;
                }
            }
            break;
        case 2:
            if (this->w.time >= 30) {
                this->w.state = 3;
                HuAudFXPlay(0x584);
                this->w.time = 0;
            } else {
                this->w.time++;
            }
            break;
        case 3:
            if (doneNum >= 4) {
                if (this->w.time >= 30) {
                    if (MgSeqModeGet() == 5) {
                        fn_1_AAC4(lbl_1_bss_0.board, M717_TurnNo(lbl_1_bss_0.game));
                    } else {
                        fn_1_AAC4(lbl_1_bss_0.board, 0);
                    }
                    this->w.state = 4;
                    HuAudFXPlay(0x584);
                    this->w.time = 0;
                } else {
                    this->w.time++;
                }
            }
            break;
        case 4:
            if (doneNum >= 4) {
                if (this->w.time >= 60) {
                    this->w.state = 5;
                    this->w.time = 0;
                } else {
                    this->w.time++;
                }
            }
            break;
    }
    mdl = this->w.wallMdl;
    Hu3DModelObjPosGet(mdl, lbl_1_data_614, &pos);
    Hu3DModelObjMtxGet(mdl, lbl_1_data_614, mtx);
    Hu3DMtxRotGet(mtx, &rot);
    this->w.wallPos.x = pos.x;
    this->w.wallPos.y = pos.y;
    this->w.wallPos.z = pos.z;
    this->w.wallRot.x = rot.x;
    this->w.wallRot.y = rot.y;
    this->w.wallRot.z = rot.z;
    if (this->w.wallHitF) {
        mdl = this->w.wallMdl;
        Hu3DModelAttrReset(mdl, HU3D_MOTATTR_REV);
        Hu3DMotionTimeSet(mdl, 0.0f);
        Hu3DModelAttrReset(mdl, HU3D_MOTATTR_PAUSE);
        this->w.wallHitF = FALSE;
    }
}

M717_PTMF lbl_1_data_64C = { 0, -1, fn_1_CC10 };
M717_VTBL lbl_1_data_658 = { NULL, NULL, { fn_1_CB50 } };
char lbl_1_data_668[] = "/mic/ctx/mg_yes";
char lbl_1_data_678[] = "/mic/ctx/m717_words";
M717_PTMF lbl_1_data_68C = { 0, -1, fn_1_D0EC };
M717_PTMF lbl_1_data_698 = { 0, -1, fn_1_D15C };
M717_PTMF lbl_1_data_6A4 = { 0, -1, fn_1_D1C8 };
M717_VTBL lbl_1_data_6B0 = { NULL, NULL, { fn_1_D0A4 } };

void fn_1_CB50(M717_PIECES *this)
{
    if (fn_1_11828(&this->state)) {
        ((void (*)(M717_PIECES *))this->state.func)((M717_PIECES *)((u8 *)this + this->state.thisOfs));
    }
}

void fn_1_CB98(M717_PIECES *this)
{
    fn_1_C584(this);
    switch (MgSeqModeGet()) {
        case 5:
            M717_PiecesStateSet(this, lbl_1_data_64C);
            break;
    }
}

void fn_1_CC10(M717_PIECES *this)
{
    fn_1_C584(this);
}

void fn_1_CC38(void)
{
}

/* One microphone question: its listener, its message and where the window goes. */
typedef struct M717_MICSEL_s {
    HUMC_CONTEXT_CALLBACK cb; // 0x0
    u32 mes; // 0x4
    s16 itemNum; // 0x8
    float x; // 0xC
    float y; // 0x10
} M717_MICSEL;

static inline void M717_MesStateSet(M717_MES *this, M717_PTMF state)
{
    this->state = state;
}

M717_MES *fn_1_CC3C(M717_MES *this)
{
    fn_1_31C(&this->base, 0x6B, 0, 0);
    this->base.vtbl = &lbl_1_data_6B0;
    memset(&this->w, 0, sizeof(M717_MESWORK));
    fn_1_CD38(this);
    return this;
}

M717_MES *fn_1_CCA0(M717_MES *this, s16 del)
{
    s32 i;

    if (this) {
        this->base.vtbl = &lbl_1_data_6B0;
        HuMCSessionClose();
        for (i = 0; i < 2; i++) {
            HuMCContextKill(this->w.ctx[i]);
        }
        HuMCClose();
        fn_1_3D4(&this->base, 0);
        if (del > 0) {
            fn_1_3E84(this);
        }
    }
    return this;
}

/* Starts the microphone and loads the two word lists. */
void fn_1_CD38(M717_MES *this)
{
    char *path[2] = { lbl_1_data_668, lbl_1_data_678 };
    s32 i;

    HuMCInit(0);
    for (i = 0; i < 2; i++) {
        this->w.ctx[i] = HuMCContextCreate(path[i]);
    }
    M717_MesStateSet(this, lbl_1_data_68C);
}

/* Asks the player whose turn it is a question by microphone: type 0 ready?, 1 fire. */
void fn_1_CDF0(M717_MES *this, s32 playerNo, s32 type)
{
    M717_MICSEL sel[2] = {
        { fn_1_D040, 0x2D0029, 1, HUMC_SEL_POS_RIGHT, HUMC_SEL_POS_BOTTOM },
        { fn_1_CFAC, 0x2D0004, 1, HUMC_SEL_POS_LEFT, HUMC_SEL_POS_TOP },
    };
    s32 padNo;
    HUWINID winId;

    if (GwPlayerConf[playerNo].type == 0) {
        if (this->w.activeF) {
            fn_1_CF64(this);
        }
        padNo = GwPlayerConf[playerNo].padNo;
        HuMCSelWinCreate(sel[type].x, sel[type].y);
        HuMCSessionSet(padNo);
        HuMCListenerCreate(this->w.ctx[type], sel[type].cb, padNo);
        winId = HuMCSelWinItemSet(sel[type].mes, sel[type].itemNum, padNo);
        HuWinPriSet(winId, 20);
        this->w.playerNo = playerNo;
        this->w.padNo = padNo;
        this->w.activeF = TRUE;
    }
}

void fn_1_CF64(M717_MES *this)
{
    if (this->w.activeF) {
        HuMCSelWinKill();
        HuMCResponseGet();
        HuMCListenerKill();
        this->w.activeF = FALSE;
    }
}

/* The player said the word: fire a dart. */
void fn_1_CFAC(HUMC_RESPONSE *resp)
{
    s16 turnNo;

    if (resp->result != HUMC_RESPONSE_READY || resp->nbrWords == 0) {
        return;
    }
    switch (resp->itemP[0]) {
        case 0:
            turnNo = M717_TurnNo(lbl_1_bss_0.game);
            fn_1_7A68(lbl_1_bss_0.player[turnNo]);
            break;
    }
}

/* The player said yes clearly enough: the message is done. */
void fn_1_D040(HUMC_RESPONSE *resp)
{
    M717_GAME *game;

    if (resp->result != HUMC_RESPONSE_READY || resp->nbrWords == 0) {
        return;
    }
    if (resp->conf >= 3000) {
        switch (resp->itemP[0]) {
            case 0:
                game = lbl_1_bss_0.game;
                game->mesDoneF = TRUE;
                break;
        }
    }
}

void fn_1_D0A4(M717_MES *this)
{
    if (fn_1_11828(&this->state)) {
        ((void (*)(M717_MES *))this->state.func)((M717_MES *)((u8 *)this + this->state.thisOfs));
    }
}

void fn_1_D0EC(M717_MES *this)
{
    switch (MgSeqModeGet()) {
        case 5:
            M717_MesStateSet(this, lbl_1_data_698);
            break;
    }
}

void fn_1_D15C(M717_MES *this)
{
    if (MgSeqModeGet() == 6) {
        M717_MesStateSet(this, lbl_1_data_6A4);
    }
}

void fn_1_D1C8(M717_MES *this)
{
}
