#include "REL/nomath.h"
#include "REL/m738Dll.h"

float lbl_1_data_1138[3] = { 288.0f, 424.0f, 0.0f };
char lbl_1_data_1144[2][2][8] = {
    { "point_a", "point_b" },
    { "point_c", "point_d" },
};

void fn_1_D318(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M738_TIMERWORK *work;
    obj = omAddObjEx(objman, 20, 0, 0, -1, fn_1_D3A4);
    lbl_1_bss_DE8 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M738_TIMERWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M738_TIMERWORK));
}

void fn_1_D3A0(void)
{
}

void fn_1_D3A4(OMOBJ *obj)
{
    fn_1_D5F0(obj);
    obj->objFunc = fn_1_D3E0;
}

void fn_1_D3E0(OMOBJ *obj)
{
    fn_1_D418(obj);
    fn_1_D910(obj);
}

void fn_1_D418(OMOBJ *obj)
{
    M738_TIMERPOINT *point;
    s32 j;
    s32 i;
    s32 div;
    M738_TIMERWORK *work;
    s32 value;
    s32 mdlId;
    s32 blink;
    s32 bank;
    void *data;
    work = obj->data;
    mdlId = fn_1_C498();
    switch (work->pointMode) {
        case 0:
            if (mdlId < 0) {
                break;
            }
            work->pointMode++;
            data = HuDataSelHeapReadNum(0x74000E, HU_MEMNUM_OVL, HEAP_MODEL);
            for (i = 0; i < 2; i++) {
                point = &work->point[i];
                for (j = 0; j < 2; j++) {
                    point->animId[j] = Hu3DAnimCreate(data, mdlId, lbl_1_data_1144[i][j]);
                    Hu3DAnimAttrSet(point->animId[j], 1);
                }
            }
        case 1:
            for (i = 0; i < 2; i++) {
                point = &work->point[i];
                blink = 0;
                if (point->timer != 0) {
                    point->timer--;
                    if ((point->timer & 0xF) > 5) {
                        blink = 1;
                    }
                }
                value = point->value;
                div = 1;
                for (j = 0; j < 1; j++) {
                    div *= 10;
                }
                for (j = 0; j < 2; j++) {
                    if (j < 1 && div > point->value) {
                        bank = 2;
                    }
                    else {
                        bank = blink + value / div * 3;
                    }
                    Hu3DAnimBankSet(point->animId[j], bank);
                    value %= div;
                    div /= 10;
                }
            }
            break;
    }
}

void fn_1_D5F0(OMOBJ *obj)
{
    M738_TIMERWORK *work;
    MGSCORE *score;
    HUSPR_GROUPID grpId;
    s32 i;
    HUSPR_GROUPID boxId;
    ANIMDATA *anim;
    work = obj->data;
    work->time = fn_1_FD4();
    boxId = MgScoreBoxCreate(136, 32);
    work->boxId = boxId;
    MgScoreBoxPosSet(boxId, lbl_1_data_1138[0], lbl_1_data_1138[1]);
    MgScoreBoxDispSet(boxId, FALSE);
    score = MgScoreCreate(0xBA0019, -1, TRUE);
    work->score[0] = score;
    MgScoreDigitNumSet(score, 1);
    MgScoreDispOff(score);
    MgScorePosSet(score, lbl_1_data_1138[0] - 48.0f, lbl_1_data_1138[1]);
    MgScoreColorSet(score, 255, 255, 255);
    MgScorePriSet(score, 10);
    score = MgScoreCreate(0xBA0019, -1, TRUE);
    work->score[1] = score;
    MgScoreDigitNumSet(score, 2);
    MgScoreDispOff(score);
    MgScorePosSet(score, lbl_1_data_1138[0] - 16.0f, lbl_1_data_1138[1]);
    MgScoreColorSet(score, 255, 255, 255);
    MgScorePriSet(score, 10);
    score = MgScoreCreate(0xBA0019, -1, TRUE);
    work->score[2] = score;
    MgScoreDigitNumSet(score, 2);
    MgScoreDispOff(score);
    MgScorePosSet(score, 32.0f + lbl_1_data_1138[0], lbl_1_data_1138[1]);
    MgScoreColorSet(score, 255, 255, 255);
    MgScorePriSet(score, 10);
    grpId = HuSprGrpCreate(2);
    work->grpId = grpId;
    HuSprGrpPosSet(grpId, lbl_1_data_1138[0], lbl_1_data_1138[1]);
    anim = work->score[0]->digitAnim;
    HuSprGrpMemberSet(grpId, 0, HuSprCreate(anim, 50, 10));
    HuSprPosSet(grpId, 0, -32.0f, 0.0f);
    HuSprColorSet(grpId, 0, 255, 255, 255);
    HuSprGrpMemberSet(grpId, 1, HuSprCreate(anim, 50, 11));
    HuSprPosSet(grpId, 1, 16.0f, 0.0f);
    HuSprColorSet(grpId, 1, 255, 255, 255);
    for (i = 0; i < 2; i++) {
        HuSprAttrSet(grpId, i, 1);
        HuSprAttrSet(grpId, i, 4);
    }
}

void fn_1_D910(OMOBJ *obj)
{
    M738_TIMERWORK *work;
    s32 i;
    s32 value;
    s32 time;
    HUSPR_GROUPID grpId;
    work = obj->data;
    switch (work->mode) {
        case 0:
            if (fn_1_F88() == 0) {
                break;
            }
            if (MgSeqModeGet() != 3) {
                break;
            }
            work->mode++;
            work->tpLvl = 0.0f;
            MgScoreBoxDispSet(work->boxId, TRUE);
            MgScoreDispOn(work->score[0]);
            MgScoreDispOn(work->score[1]);
            MgScoreDispOn(work->score[2]);
            grpId = work->grpId;
            for (i = 0; i < 2; i++) {
                HuSprAttrReset(grpId, i, 4);
            }
        case 1:
            if ((work->tpLvl += 0.1) < 1.0) {
                break;
            }
            work->mode++;
            work->tpLvl = 1.0f;
        case 2:
            if (MgSeqModeGet() != 5) {
                break;
            }
            work->mode++;
        case 3:
            if (--work->time > 0) {
                break;
            }
            work->mode++;
        case 4:
            if ((work->tpLvl -= 0.1) <= 0.0) {
                work->mode++;
                work->tpLvl = 0.0f;
                MgScoreBoxDispSet(work->boxId, FALSE);
                MgScoreDispOff(work->score[0]);
                MgScoreDispOff(work->score[1]);
                MgScoreDispOff(work->score[2]);
                grpId = work->grpId;
                for (i = 0; i < 2; i++) {
                    HuSprAttrSet(grpId, i, 4);
                }
            }
            break;
        case 5:
            break;
    }
    MgScoreBoxTPLvlSet(work->boxId, work->tpLvl);
    MgScoreTPLvlSet(work->score[0], work->tpLvl);
    MgScoreTPLvlSet(work->score[1], work->tpLvl);
    MgScoreTPLvlSet(work->score[2], work->tpLvl);
    grpId = work->grpId;
    for (i = 0; i < 2; i++) {
        HuSprTPLvlSet(grpId, i, work->tpLvl);
    }
    time = work->time;
    value = time / 3600;
    time -= value * 3600;
    MgScoreValueIntSet(work->score[0], value);
    value = time / 60;
    MgScoreValueIntSet(work->score[1], value);
    value = time % 60;
    MgScoreValueIntSet(work->score[2], value * 100 / 60);
}

void fn_1_DC1C(s32 no, s32 add)
{
    M738_TIMERPOINT *point;
    OMOBJ *obj;
    M738_TIMERWORK *work;
    if (MgSeqModeGet() == 5) {
        obj = lbl_1_bss_DE8;
        work = obj->data;
        point = &work->point[no];
        add += point->value;
        if (add > 99) {
            add = 99;
        }
        point->value = add;
        point->timer = 90;
    }
}

s32 fn_1_DCA8(s32 no)
{
    OMOBJ *obj;
    M738_TIMERWORK *work;
    obj = lbl_1_bss_DE8;
    work = obj->data;
    return work->point[no].value;
}

s32 fn_1_DCDC(void)
{
    OMOBJ *obj;
    M738_TIMERWORK *work;
    obj = lbl_1_bss_DE8;
    work = obj->data;
    return work->time;
}
