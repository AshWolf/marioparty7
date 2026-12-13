#include "REL/nomath.h"
#include "REL/m769Dll.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/mg/score.h"

typedef struct M769ScorePlayer_s {
    s32 value;
    float x;
    float y;
    s32 boxId;
    s32 grpId;
    MGSCORE *score;
    s32 mode;
    float scale;
} M769_SCOREPLAYER;

typedef struct M769ScoreBtn_s {
    s32 on;
    s32 unk4;
    s32 unk8;
    s32 grpId;
    float x;
    float y;
} M769_SCOREBTN;

typedef struct M769ScoreWork_s {
    s32 mode;
    M769_SCOREPLAYER player[4];
    s32 unk84;
    M769_SCOREBTN btn[4];
} M769_SCOREWORK;

void fn_1_D87C(M769_SCOREPLAYER *player);
void fn_1_DF04(OMOBJ *obj);
void fn_1_DF40(OMOBJ *obj);
void fn_1_E0F8(OMOBJ *obj);
void fn_1_FA60(M769_COLBODY *body, void *user);
s32 fn_1_EFFC(M769_COL *a, M769_COL *b);

extern OMOBJ *lbl_1_bss_B38;
extern OMOBJ *lbl_1_bss_B40;

HuVecF lbl_1_data_AE0[4] = {
    { 72.0f, 60.0f, 0.0f },
    { 216.66667f, 60.0f, 0.0f },
    { 361.33334f, 60.0f, 0.0f },
    { 506.0f, 60.0f, 0.0f },
};

HuVecF lbl_1_data_B10[4] = {
    { 72.0f, 336.0f, 0.0f },
    { 216.0f, 336.0f, 0.0f },
    { 360.0f, 336.0f, 0.0f },
    { 504.0f, 336.0f, 0.0f },
};

void fn_1_D40C(OMOBJ *obj)
{
    M769_SCOREPLAYER *player;
    s32 i;
    s32 grpId;
    s32 j;
    MGSCORE *score;
    s32 boxId;
    M769_SCOREWORK *work;
    ANIMDATA *anim;
    ANIMDATA *anim2;
    work = obj->data;
    anim = HuSprAnimDataRead(0x930007);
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
        player->grpId = grpId = HuSprGrpCreate(2);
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
        player->x = lbl_1_data_AE0[i].x;
        player->y = lbl_1_data_AE0[i].y;
        fn_1_D87C(player);
    }
}

void fn_1_D680(OMOBJ *obj)
{
    M769_SCOREPLAYER *player;
    s32 i;
    M769_SCOREWORK *work;
    MGSCORE *score;
    s32 j;
    s32 boxId;
    s32 grpId;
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

void fn_1_D87C(M769_SCOREPLAYER *player)
{
    float x = player->x;
    float y = player->y;
    MgScoreBoxPosSet(player->boxId, x, y);
    MgScorePosSet(player->score, 37.0f + (39.0f + (-56.0f + x)), y);
    HuSprGrpPosSet(player->grpId, x, y);
}

void fn_1_D930(OMOBJ *obj)
{
    M769_SCOREBTN *btn;
    s32 grpId;
    s32 i;
    s32 j;
    ANIMDATA *anim;
    M769_SCOREWORK *work;
    work = obj->data;
    work->unk84 = 0;
    anim = HuSprAnimDataRead(0x930026);
    for (i = 0; i < 4; i++) {
        btn = &work->btn[i];
        btn->on = 0;
        btn->unk4 = 0;
        btn->unk8 = 0;
        grpId = HuSprGrpCreate(2);
        btn->grpId = grpId;
        HuSprGrpMemberSet(grpId, 0, HuSprCreate(anim, 50, 0));
        HuSprPosSet(grpId, 0, -24.0f, 0.0f);
        HuSprBankSet(grpId, 0, 0);
        HuSprGrpMemberSet(grpId, 1, HuSprCreate(anim, 50, 0));
        HuSprPosSet(grpId, 1, 24.0f, 0.0f);
        HuSprBankSet(grpId, 1, 2);
        for (j = 0; j < 2; j++) {
            HuSprAttrSet(grpId, j, HUSPR_ATTR_NOANIM);
            HuSprAttrSet(grpId, j, HUSPR_ATTR_DISPOFF);
        }
        btn->x = lbl_1_data_B10[i].x;
        btn->y = lbl_1_data_B10[i].y;
        HuSprGrpPosSet(grpId, btn->x, btn->y);
    }
}

void fn_1_DAEC(OMOBJ *obj)
{
    M769_SCOREBTN *btn;
    s32 j;
    s32 i;
    s32 grpId;
    s32 bank;
    M769_SCOREWORK *work;
    work = obj->data;
    for (i = 0; i < 4; i++) {
        btn = &work->btn[i];
        grpId = btn->grpId;
        if (btn->on) {
            for (j = 0; j < 2; j++) {
                HuSprAttrReset(grpId, j, HUSPR_ATTR_DISPOFF);
            }
            bank = btn->unk4 ? 0 : 1;
            HuSprBankSet(grpId, 0, bank);
            bank = btn->unk8 ? 2 : 3;
            HuSprBankSet(grpId, 1, bank);
        }
        else {
            for (j = 0; j < 2; j++) {
                HuSprAttrSet(grpId, j, HUSPR_ATTR_DISPOFF);
            }
        }
    }
}

void fn_1_DBF4(void)
{
    M769_SCOREWORK *work;
    if (lbl_1_bss_B38 != NULL) {
        work = lbl_1_bss_B38->data;
        if (work->mode == 0) {
            work->mode++;
        }
    }
}

void fn_1_DC48(s32 no, s32 value)
{
    M769_SCOREPLAYER *player;
    M769_SCOREWORK *work;
    if (lbl_1_bss_B38 != NULL) {
        work = lbl_1_bss_B38->data;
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

s32 fn_1_DCC4(s32 no)
{
    s32 value = 0;
    M769_SCOREWORK *work;
    if (lbl_1_bss_B38 != NULL) {
        work = lbl_1_bss_B38->data;
        value = work->player[no].value;
    }
    return value;
}

void fn_1_DD1C(s32 no, float *x, float *y)
{
    M769_SCOREPLAYER *player;
    M769_SCOREWORK *work;
    if (lbl_1_bss_B38 != NULL) {
        work = lbl_1_bss_B38->data;
        player = &work->player[no];
        *x = player->x;
        *y = player->y;
    }
}

void fn_1_DD7C(s32 no, s32 on)
{
    M769_SCOREBTN *btn;
    M769_SCOREWORK *work;
    if (lbl_1_bss_B38 != NULL) {
        work = lbl_1_bss_B38->data;
        btn = &work->btn[no];
        btn->on = on;
    }
}

void fn_1_DDD0(s32 no, s32 on)
{
    M769_SCOREBTN *btn;
    M769_SCOREWORK *work;
    if (lbl_1_bss_B38 != NULL) {
        work = lbl_1_bss_B38->data;
        btn = &work->btn[no];
        btn->unk4 = on;
    }
}

void fn_1_DE24(s32 no, s32 on)
{
    M769_SCOREBTN *btn;
    M769_SCOREWORK *work;
    if (lbl_1_bss_B38 != NULL) {
        work = lbl_1_bss_B38->data;
        btn = &work->btn[no];
        btn->unk8 = on;
    }
}

void fn_1_DE78(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M769_COLWORK *work;
    obj = omAddObjEx(objman, 18, 0, 0, -1, fn_1_DF04);
    lbl_1_bss_B40 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M769_COLWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M769_COLWORK));
}

void fn_1_DF00(void)
{
}

void fn_1_DF04(OMOBJ *obj)
{
    fn_1_DF40(obj);
    obj->objFunc = fn_1_E0F8;
}

void fn_1_DF40(OMOBJ *obj)
{
    M769_COL *col;
    s32 i;
    M769_COLPARAM *param;
    M769_COLWORK *work;
    M769_COLBODY *body;
    s32 mdlNum;
    s32 actorNum;
    s16 mdlId[10];
    work = obj->data;
    mdlNum = 0;
    actorNum = 0;
    for (i = 0; i < 300; i++) {
        col = work->actor[i];
        if (col != NULL && col->type == 0 && col->u.actor.colOn) {
            col->u.actor.colNo = actorNum++;
        }
    }
    for (i = 0; i < 10; i++) {
        col = work->obj[i];
        if (col != NULL && col->type == 12) {
            mdlId[mdlNum] = col->u.map.mdlId;
            col->u.map.mdlNo = mdlNum++;
        }
    }
    ColMapInit(mdlId, mdlNum, actorNum);
    for (i = 0; i < 300; i++) {
        col = work->actor[i];
        if (col != NULL && col->type == 0 && col->u.actor.colOn) {
            body = (M769_COLBODY *)ColMapActorGetSafe(col->u.actor.colNo);
            param = &col->u.actor.param;
            param->unkC = body->unkC;
            param->unk1C = body->unk1C;
            param->unk20 = body->unk20;
            param->hook = fn_1_FA60;
            param->user = col;
            ColMapActorParamSet((COLBODY_PARAM *)param, col->u.actor.colNo);
        }
    }
    for (i = 0; i < 10; i++) {
        col = work->obj[i];
        if (col != NULL && col->type == 12) {
            ColMapMaskSet(col->u.map.mdlNo, col->u.map.mask);
        }
    }
}

void fn_1_E0F8(OMOBJ *obj)
{
    M769_COL *actor;
    M769_COL *col;
    M769_COL *entry;
    M769_COL *col2;
    s32 i;
    M769_COLWORK *work;
    s32 j;
    HuVecF *pos;
    M769_COL *entry2;
    u32 mask;
    work = obj->data;
    for (i = 0; i < 300; i++) {
        entry = work->actor[i];
        if (entry != NULL && entry->type == 0) {
            entry->u.actor.oldGround = entry->u.actor.ground;
            entry->u.actor.ground = NULL;
            entry->u.actor.unk58 = 0;
        }
    }
    for (j = 0; j < 10; j++) {
        entry2 = work->obj[j];
        if (entry2 != NULL) {
            col2 = entry2;
            col2->hit = 0;
        }
    }
    fn_800821B0();
    for (i = 0; i < 300; i++) {
        entry = work->actor[i];
        if (entry != NULL && entry->type == 0) {
            actor = entry;
            if (actor->u.actor.colOn) {
                actor->u.actor.pos->y -= 5.0;
                ColMapActorPosSet(actor->u.actor.pos, actor->u.actor.colNo);
            }
        }
    }
    ColMapActorExec();
    for (i = 0; i < 300; i++) {
        entry = work->actor[i];
        if (entry != NULL && entry->type == 0) {
            actor = entry;
            if (actor->u.actor.colOn) {
                ColMapActorPosGet(actor->u.actor.pos, actor->u.actor.colNo);
                if (actor->u.actor.ground == NULL) {
                    actor->u.actor.pos->y += 5.0;
                }
            }
        }
    }
    for (i = 0; i < 300; i++) {
        entry = work->actor[i];
        if (entry == NULL) {
            continue;
        }
        col = entry;
        if (!(col->flags & 1) || col->type != 0) {
            continue;
        }
        for (j = i + 1; j < 300; j++) {
            entry2 = work->actor[j];
            if (entry2 == NULL) {
                continue;
            }
            col2 = entry2;
            if (!(col2->flags & 1)) {
                continue;
            }
            mask = col->mask & col2->mask;
            if (!(mask & 0xF) || !(mask & ~0xF)) {
                continue;
            }
            if (col->owner != NULL && col->owner == col2->user) {
                continue;
            }
            if (col2->owner != NULL && col2->owner == col->user) {
                continue;
            }
            if (col2->type == 0) {
                fn_1_E914(entry, entry2);
            }
        }
        if (col->flags & 2) {
            continue;
        }
        for (j = 0; j < 10; j++) {
            entry2 = work->obj[j];
            if (entry2 == NULL) {
                continue;
            }
            col2 = entry2;
            if (!(col2->flags & 1)) {
                continue;
            }
            mask = col->mask & col2->mask;
            if (!(mask & 0xF) || !(mask & ~0xF)) {
                continue;
            }
            if (col->owner != NULL && col->owner == col2->user) {
                continue;
            }
            if (col2->owner != NULL && col2->owner == col->user) {
                continue;
            }
            switch (col2->type) {
                case 10:
                    if (fn_1_ED1C(entry, entry2)) {
                        col2->hit = 1;
                    }
                    break;
                case 11:
                    if (fn_1_EFFC(entry, entry2)) {
                        col2->hit = 1;
                    }
                    break;
            }
        }
    }
    for (i = 0; i < 300; i++) {
        entry = work->actor[i];
        if (entry == NULL) {
            continue;
        }
        col = entry;
        if (col->type == 0) {
            actor = entry;
            pos = actor->u.actor.pos;
            if ((M769_ISNAN(pos->x) || M769_ISINF(pos->x) || M769_ISNAN(pos->y) || M769_ISINF(pos->y) || M769_ISNAN(pos->z) || M769_ISINF(pos->z)) != 0) {
                *actor->u.actor.pos = actor->u.actor.oldPos;
            }
        }
        if (col->func != NULL) {
            col->func(col->user);
        }
        if (col->type == 0) {
            actor = entry;
            actor->u.actor.oldPos = *actor->u.actor.pos;
        }
    }
}
