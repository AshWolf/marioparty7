#include "REL/m750dll.h"
#include "game/gamemes.h"
#include "game/sprite.h"

/* The score board: one box per player in the screen corners, with three marks for the turns
 * played and the points. */

M750_PTMF lbl_1_data_210 = { 0, -1, fn_1_A480 };
M750_PTMF lbl_1_data_21C = { 0, -1, fn_1_A5E0 };
M750_VTBL lbl_1_data_228 = { NULL, NULL, { fn_1_A438 } };

M750_RESULT *fn_1_9CC8(M750_RESULT *this)
{
    fn_1_2FC(&this->base, 0x6A, 0, 0);
    this->base.vtbl = &lbl_1_data_228;
    memset(&this->player, 0, 0x80);
    fn_1_9DDC(this);
    return this;
}

M750_RESULT *fn_1_9D2C(M750_RESULT *this, s16 del)
{
    s32 i;

    if (this) {
        this->base.vtbl = &lbl_1_data_228;
        for (i = 0; i < 4; i++) {
            MgScoreBoxKill(this->player[i].boxId);
            HuSprGrpKill(this->player[i].grpId);
            MgScoreKill(this->player[i].score);
        }
        fn_1_3B4(&this->base, 0);
        if (del > 0) {
            fn_1_4E58(this);
        }
    }
    return this;
}

static inline ANIMDATA *M750_GameAnimGet(M750_GAME *game, s32 no)
{
    return game->anim[no];
}

static inline s32 M750_PlayerCharGet(M750_PLAYER *player)
{
    return player->a.charNo;
}

static inline void M750_ResultStateSet(M750_RESULT *this, M750_PTMF state)
{
    this->state = state;
}

static inline void M750_VecCopy(HuVecF *dst, HuVecF *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

/* Creates the four score boxes. */
void fn_1_9DDC(M750_RESULT *this)
{
    s32 i;
    s32 j;
    s16 boxId;
    MGSCORE *score;
    s16 grpId;
    s16 charNo;
    ANIMDATA *onAnim;
    ANIMDATA *offAnim;
    float ofs[4][2] = { { 0.0f, 0.0f }, { 382.0f, 0.0f }, { 0.0f, 360.0f }, { 382.0f, 360.0f } };
    HuVecF pos;

    onAnim = M750_GameAnimGet(lbl_1_bss_0.game, 1);
    offAnim = M750_GameAnimGet(lbl_1_bss_0.game, 2);
    for (i = 0; i < 4; i++) {
        charNo = M750_PlayerCharGet(lbl_1_bss_0.player[i]);
        boxId = MgScoreBoxCreateChar(160, 48, charNo);
        MgScoreBoxCharColorSet(boxId, i);
        pos.x = 80.0f + (17.0f + ofs[i][0]);
        pos.y = 24.0f + (36.0f + ofs[i][1]);
        pos.z = 0.0f;
        MgScoreBoxPosSet(boxId, pos.x, pos.y);
        MgScoreBoxDispSet(boxId, FALSE);
        this->player[i].boxId = boxId;
        M750_VecCopy(&this->player[i].pos, &pos);
        grpId = HuSprGrpCreate(6);
        HuSprGrpPosSet(grpId, pos.x - 30.0f, pos.y);
        for (j = 0; j < 3; j++) {
            HuSprGrpMemberSet(grpId, j, HuSprCreate(onAnim, 0, 0));
            HuSprPosSet(grpId, j, 24.0f * j, 0.0f);
            HuSprPriSet(grpId, j, 99);
            HuSprGrpMemberSet(grpId, j + 3, HuSprCreate(offAnim, 0, 0));
            HuSprPosSet(grpId, j + 3, 24.0f * j, 0.0f);
            HuSprPriSet(grpId, j + 3, 99);
        }
        HuSprGrpAttrSet(grpId, HUSPR_ATTR_DISPOFF);
        this->player[i].grpId = grpId;
        score = MgScoreCreate(0xBA001B, -1, TRUE);
        MgScoreDigitNumSet(score, 2);
        MgScoreSpeedSet(score, 0);
        MgScoreTPLvlSet(score, 1.0f);
        MgScoreDigitWidthSet(score, 21.0f);
        MgScorePosSet(score, 72.0f + (48.0f + (17.0f + ofs[i][0])), 24.0f + (36.0f + ofs[i][1]));
        MgScoreColorSet(score, 255, 216, 21);
        MgScoreDispOff(score);
        this->player[i].score = score;
    }
    M750_ResultStateSet(this, lbl_1_data_210);
}

/* Shows every box with its turn marks and points. */
void fn_1_A240(M750_RESULT *this)
{
    s32 i;
    s32 j;
    s16 boxId;
    MGSCORE *score;
    s16 grpId;
    s16 num;

    for (i = 0; i < 4; i++) {
        boxId = this->player[i].boxId;
        grpId = this->player[i].grpId;
        score = this->player[i].score;
        num = this->player[i].num;
        MgScoreBoxDispSet(boxId, TRUE);
        for (j = 0; j < 3; j++) {
            if (num > j) {
                HuSprAttrReset(grpId, j, HUSPR_ATTR_DISPOFF);
                HuSprAttrSet(grpId, j + 3, HUSPR_ATTR_DISPOFF);
            }
            else {
                HuSprAttrSet(grpId, j, HUSPR_ATTR_DISPOFF);
                HuSprAttrReset(grpId, j + 3, HUSPR_ATTR_DISPOFF);
            }
        }
        MgScoreValueIntSet(score, this->player[i].point);
        MgScoreDispOn(score);
    }
}

/* Updates the turn marks and points. */
void fn_1_A34C(M750_RESULT *this)
{
    s32 j;
    s32 i;
    s16 grpId;
    s16 num;
    MGSCORE *score;

    for (i = 0; i < 4; i++) {
        grpId = this->player[i].grpId;
        score = this->player[i].score;
        num = this->player[i].num;
        for (j = 0; j < 3; j++) {
            if (num > j) {
                HuSprAttrReset(grpId, j, HUSPR_ATTR_DISPOFF);
                HuSprAttrSet(grpId, j + 3, HUSPR_ATTR_DISPOFF);
            }
            else {
                HuSprAttrSet(grpId, j, HUSPR_ATTR_DISPOFF);
                HuSprAttrReset(grpId, j + 3, HUSPR_ATTR_DISPOFF);
            }
        }
        MgScoreValueIntSet(score, this->player[i].point);
    }
}

/* Per-frame update: runs the current state. */
void fn_1_A438(M750_RESULT *this)
{
    if (fn_1_FC4C(&this->state)) {
        ((void (*)(M750_RESULT *))this->state.func)((M750_RESULT *)((u8 *)this + this->state.thisOfs));
    }
}

/* State: hidden until the game starts. */
void fn_1_A480(M750_RESULT *this)
{
    s32 j;
    s32 i;
    s16 grpId;
    MGSCORE *score;
    s16 num;
    s16 boxId;

    switch (MgSeqModeGet()) {
        case 2:
            break;
        case 5:
            for (i = 0; i < 4; i++) {
                boxId = this->player[i].boxId;
                grpId = this->player[i].grpId;
                score = this->player[i].score;
                num = this->player[i].num;
                MgScoreBoxDispSet(boxId, TRUE);
                for (j = 0; j < 3; j++) {
                    if (num > j) {
                        HuSprAttrReset(grpId, j, HUSPR_ATTR_DISPOFF);
                        HuSprAttrSet(grpId, j + 3, HUSPR_ATTR_DISPOFF);
                    }
                    else {
                        HuSprAttrSet(grpId, j, HUSPR_ATTR_DISPOFF);
                        HuSprAttrReset(grpId, j + 3, HUSPR_ATTR_DISPOFF);
                    }
                }
                MgScoreValueIntSet(score, this->player[i].point);
                MgScoreDispOn(score);
            }
            M750_ResultStateSet(this, lbl_1_data_21C);
            break;
    }
}

/* State: shown. */
void fn_1_A5E0(M750_RESULT *this)
{
    s32 j;
    s32 i;
    s16 grpId;
    MGSCORE *score;
    s16 num;
    s16 boxId;

    for (i = 0; i < 4; i++) {
        boxId = this->player[i].boxId;
        grpId = this->player[i].grpId;
        score = this->player[i].score;
        num = this->player[i].num;
        MgScoreBoxDispSet(boxId, TRUE);
        for (j = 0; j < 3; j++) {
            if (num > j) {
                HuSprAttrReset(grpId, j, HUSPR_ATTR_DISPOFF);
                HuSprAttrSet(grpId, j + 3, HUSPR_ATTR_DISPOFF);
            }
            else {
                HuSprAttrSet(grpId, j, HUSPR_ATTR_DISPOFF);
                HuSprAttrReset(grpId, j + 3, HUSPR_ATTR_DISPOFF);
            }
        }
        MgScoreValueIntSet(score, this->player[i].point);
        MgScoreDispOn(score);
    }
}

void fn_1_A6EC(void) { }
