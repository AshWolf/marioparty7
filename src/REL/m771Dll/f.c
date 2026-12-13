#include "REL/nomath.h"
#include "REL/m771Dll.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/mg/score.h"

typedef struct M771ScorePlayer_s {
    s32 value;
    float x;
    float y;
    HUSPR_GROUPID boxId;
    HUSPR_GROUPID grpId;
    MGSCORE *score;
    s32 mode;
    float scale;
} M771_SCOREPLAYER;

typedef struct M771ScoreWork_s {
    s32 mode;
    M771_SCOREPLAYER player[4];
} M771_SCOREWORK;

void fn_1_EFCC(OMOBJ *obj);
void fn_1_F008(OMOBJ *obj);
void fn_1_F030(OMOBJ *obj);
void fn_1_F2A4(OMOBJ *obj);
void fn_1_F4A0(M771_SCOREPLAYER *player);

extern OMOBJ *lbl_1_bss_6A8;
extern OMOBJMAN *lbl_1_bss_6A4;
extern OMOBJ *lbl_1_bss_6A0;

void fn_1_EF40(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M771_SCOREWORK *work;
    obj = omAddObjEx(objman, 20, 0, 0, -1, fn_1_EFCC);
    lbl_1_bss_6A8 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M771_SCOREWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M771_SCOREWORK));
}

void fn_1_EFC8(void)
{
}

void fn_1_EFCC(OMOBJ *obj)
{
    fn_1_F030(obj);
    obj->objFunc = fn_1_F008;
}

void fn_1_F008(OMOBJ *obj)
{
    fn_1_F2A4(obj);
}

HuVecF lbl_1_data_750[4] = {
    { 72.0f, 421.0f, 0.0f },
    { 216.66667f, 421.0f, 0.0f },
    { 361.33334f, 421.0f, 0.0f },
    { 506.0f, 421.0f, 0.0f },
};

void fn_1_F030(OMOBJ *obj)
{
    M771_SCOREPLAYER *player;
    HUSPR_GROUPID grpId;
    s32 i;
    s32 j;
    MGSCORE *score;
    HUSPR_GROUPID boxId;
    M771_SCOREWORK *work;
    ANIMDATA *anim;
    ANIMDATA *anim2;
    work = obj->data;
    anim = HuSprAnimDataRead(0x95000F);
    anim2 = HuSprAnimDataRead(0xBA0019);
    for (i = 0; i < 4; i++) {
        player = &work->player[i];
        boxId = MgScoreBoxCreateChar(112, 48, GwPlayerConf[i].charNo);
        player->boxId = boxId;
        MgScoreBoxCharColorSet(boxId, i);
        MgScoreBoxDispSet(boxId, FALSE);
        MgScoreBoxTPLvlSet(boxId, 0.0f);
        score = MgScoreCreate(0xBA001A, -1, TRUE);
        player->score = score;
        MgScoreDigitNumSet(score, 2);
        MgScoreDispOff(score);
        MgScoreColorSet(score, 255, 216, 21);
        MgScorePriSet(score, 10);
        player->mode = 0;
        player->scale = 1.0f;
        grpId = HuSprGrpCreate(2);
        player->grpId = grpId;
        HuSprGrpMemberSet(grpId, 0, HuSprCreate(anim, 50, 0));
        HuSprPosSet(grpId, 0, -11.0f, 0.0f);
        HuSprGrpMemberSet(grpId, 1, HuSprCreate(anim2, 50, 0));
        HuSprPosSet(grpId, 1, 4.0f, 0.0f);
        HuSprBankSet(grpId, 1, 15);
        HuSprColorSet(grpId, 1, 255, 255, 255);
        for (j = 0; j < 2; j++) {
            HuSprAttrSet(grpId, j, HUSPR_ATTR_NOANIM);
            HuSprAttrSet(grpId, j, HUSPR_ATTR_DISPOFF);
        }
        player->x = lbl_1_data_750[i].x;
        player->y = lbl_1_data_750[i].y;
        fn_1_F4A0(player);
    }
}

void fn_1_F2A4(OMOBJ *obj)
{
    M771_SCOREPLAYER *player;
    s32 i;
    M771_SCOREWORK *work;
    MGSCORE *score;
    s32 j;
    HUSPR_GROUPID boxId;
    HUSPR_GROUPID grpId;
    work = obj->data;
    switch (work->mode) {
        case 0:
            break;
        case 1:
            for (i = 0; i < 4; i++) {
                player = &work->player[i];
                boxId = player->boxId;
                MgScoreBoxDispSet(boxId, TRUE);
                MgScoreBoxTPLvlSet(boxId, 1.0f);
                score = player->score;
                MgScoreDispOn(score);
                grpId = player->grpId;
                for (j = 0; j < 2; j++) {
                    HuSprAttrReset(grpId, j, HUSPR_ATTR_DISPOFF);
                }
            }
            work->mode++;
        case 2:
            for (i = 0; i < 4; i++) {
                player = &work->player[i];
                switch (player->mode) {
                    case 0:
                        break;
                    case 1:
                        player->mode++;
                        player->scale = 1.0f;
                    case 2:
                        if ((player->scale += 0.2) < 1.8) {
                            break;
                        }
                        player->mode++;
                    case 3:
                        if ((player->scale -= 0.1) > 1.0) {
                            break;
                        }
                        player->mode = 0;
                        player->scale = 1.0f;
                        break;
                }
                score = player->score;
                if (player->value > 99) {
                    player->value = 99;
                }
                MgScoreValueIntSet(score, player->value);
                MgScoreDigitScaleSet(score, player->scale, player->scale);
            }
            break;
    }
}

void fn_1_F4A0(M771_SCOREPLAYER *player)
{
    float x = player->x;
    float y = player->y;
    MgScoreBoxPosSet(player->boxId, x, y);
    MgScorePosSet(player->score, 37.0f + (39.0f + (-56.0f + x)), y);
    HuSprGrpPosSet(player->grpId, x, y);
}

void fn_1_F54C(void)
{
    M771_SCOREWORK *work;
    if (lbl_1_bss_6A8 != NULL) {
        work = lbl_1_bss_6A8->data;
        if (work->mode == 0) {
            work->mode++;
        }
    }
}

void fn_1_F5A0(s32 no, s32 value)
{
    M771_SCOREPLAYER *player;
    M771_SCOREWORK *work;
    if (lbl_1_bss_6A8 != NULL) {
        work = lbl_1_bss_6A8->data;
        if (work->mode != 0) {
            player = &work->player[no];
            value += player->value;
            if (value > 99) {
                value = 99;
            }
            player->value = value;
            player->mode = 1;
        }
    }
}

s32 fn_1_F61C(s32 no)
{
    s32 value = 0;
    M771_SCOREWORK *work;
    if (lbl_1_bss_6A8 != NULL) {
        work = lbl_1_bss_6A8->data;
        value = work->player[no].value;
    }
    return value;
}

void fn_1_F674(s32 no, float *x, float *y)
{
    M771_SCOREPLAYER *player;
    M771_SCOREWORK *work;
    if (lbl_1_bss_6A8 != NULL) {
        work = lbl_1_bss_6A8->data;
        player = &work->player[no];
        *x = player->x;
        *y = player->y;
    }
}
