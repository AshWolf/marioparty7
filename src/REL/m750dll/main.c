#include "REL/m750dll.h"

/* The game object (deals the rounds and keeps the score), the base classes and the shared
 * math and sound helpers. */

MGSEQ_PARAM lbl_1_data_0 = { 0, 0, fn_1_1C4, fn_1_1E4, fn_1_1E8, fn_1_1EC, fn_1_1F0, fn_1_1F4, fn_1_1F8, fn_1_1FC, fn_1_200 };
char lbl_1_data_28[] = "******* Sequence Manager Example ObjectSetup *********\n";

M750_WORK lbl_1_bss_0;
float lbl_1_bss_30[2];
M750_CAMWORK lbl_1_bss_38;
float lbl_1_bss_E8;

const M750_STAGEMDL lbl_1_rodata_18[25] = {
    { 0x800000, 2, 1, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x800001, 2, 0, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x800002, 2, 1, 0, { 0, 0 }, 0x40000001, { 0.0f, -500.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x800003, 2, 1, 0, { 0, 0 }, 0x40000001, { 0.0f, -500.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x800004, 2, 1, 0, { 0, 0 }, 0x40000001, { 0.0f, -500.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x800005, 2, 1, 0, { 0, 0 }, 0x40000001, { 0.0f, -500.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x800006, 2, 0, 0, { 0, 0 }, 0x40000002, { 0.0f, -3.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x800007, 3, 0, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x800008, 3, 0, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x800009, 3, 0, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x80000A, 2, 0, 0, { 0, 0 }, 0x40000001, { -50.0f, 50.0f, -180.0f }, { 0.0f, 0.0f, 182.0f }, NULL },
    { 0x80000B, 2, 0, 0, { 0, 0 }, 0x40000001, { -42.307693f, 50.0f, -180.0f }, { 0.0f, 0.0f, 182.0f }, NULL },
    { 0x80000C, 2, 0, 0, { 0, 0 }, 0x40000001, { -34.615387f, 50.0f, -180.0f }, { 0.0f, 0.0f, 182.0f }, NULL },
    { 0x80000D, 2, 0, 0, { 0, 0 }, 0x40000001, { -26.923077f, 50.0f, -180.0f }, { 0.0f, 0.0f, 182.0f }, NULL },
    { 0x80000E, 2, 0, 0, { 0, 0 }, 0x40000001, { -19.23077f, 50.0f, -180.0f }, { 0.0f, 0.0f, 182.0f }, NULL },
    { 0x80000F, 2, 0, 0, { 0, 0 }, 0x40000001, { -11.538464f, 50.0f, -180.0f }, { 0.0f, 0.0f, 182.0f }, NULL },
    { 0x800010, 2, 0, 0, { 0, 0 }, 0x40000001, { -3.8461533f, 50.0f, -180.0f }, { 0.0f, 0.0f, 182.0f }, NULL },
    { 0x800011, 2, 0, 0, { 0, 0 }, 0x40000001, { 3.8461533f, 50.0f, -180.0f }, { 0.0f, 0.0f, 182.0f }, NULL },
    { 0x800012, 2, 0, 0, { 0, 0 }, 0x40000001, { 11.53846f, 50.0f, -180.0f }, { 0.0f, 0.0f, 182.0f }, NULL },
    { 0x800013, 2, 0, 0, { 0, 0 }, 0x40000001, { 19.230766f, 50.0f, -180.0f }, { 0.0f, 0.0f, 182.0f }, NULL },
    { 0x800014, 2, 0, 0, { 0, 0 }, 0x40000001, { 26.923073f, 50.0f, -180.0f }, { 0.0f, 0.0f, 182.0f }, NULL },
    { 0x800015, 2, 0, 0, { 0, 0 }, 0x40000001, { 34.615379f, 50.0f, -180.0f }, { 0.0f, 0.0f, 182.0f }, NULL },
    { 0x800016, 2, 0, 0, { 0, 0 }, 0x40000001, { 42.307693f, 50.0f, -180.0f }, { 0.0f, 0.0f, 182.0f }, NULL },
    { 0x800017, 2, 0, 0, { 0, 0 }, 0x40000001, { 0.0f, 20.0f, 0.0f }, { 0.0f, 180.0f, 0.0f }, NULL },
    { 0x800021, 2, 0, 0, { 0, 0 }, 0x40000001, { 0.0f, 100.0f, -100.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
};
const M750_STAGEMOT lbl_1_rodata_464[4] = {
    { 0x800018, 23, 0 },
    { 0x800019, 23, 0 },
    { 0x80001A, 23, 0 },
    { 0x80001B, 23, 1 },
};
const u32 lbl_1_rodata_484[3] = { 0x80001E, 0x80001F, 0x800020 };
/* The shadow light's angle for each player's seat (and the middle). */
const float lbl_1_rodata_490[5] = { 59.6f, 20.0f, -20.0f, -59.6f, 0.0f };

void ObjectSetup(void)
{
    OSReport(lbl_1_data_28);
    memset(&lbl_1_bss_0, 0, sizeof(M750_WORK));
    lbl_1_bss_0.objman = omInitObjMan(0x100, 0x2000);
    omGameSysInit(lbl_1_bss_0.objman);
    fn_1_180();
    lbl_1_bss_0.timer = NULL;
    lbl_1_bss_0.timer = MgTimerCreate(0);
    MgTimerParamSet(lbl_1_bss_0.timer, 600, 0, 0);
    MgTimerPosSet(lbl_1_bss_0.timer, 288.0f, 419.0f);
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_180(void)
{
    M750_GAME *game = fn_1_4DF8(sizeof(M750_GAME));

    if (game) {
        game = fn_1_5E4(game);
    }
}

void fn_1_1C4(s16 mode, s16 time)
{
    MgSeqModeNext();
}

void fn_1_1E4(s16 mode, s16 time) { }

void fn_1_1E8(s16 mode, s16 time) { }

void fn_1_1EC(s16 mode, s16 time) { }

void fn_1_1F0(s16 mode, s16 time) { }

void fn_1_1F4(s16 mode, s16 time) { }

void fn_1_1F8(s16 mode, s16 time) { }

void fn_1_1FC(s16 mode, s16 time) { }

void fn_1_200(s16 mode, s16 time)
{
    s32 i;

    fn_1_EFA0(lbl_1_bss_0.score, 1);
    fn_1_9D2C(lbl_1_bss_0.result, 1);
    fn_1_E910(lbl_1_bss_0.hand, 1);
    fn_1_A794(lbl_1_bss_0.table, 1);
    fn_1_96EC(lbl_1_bss_0.deck, 1);
    for (i = 0; i < 4; i++) {
        fn_1_7E4C(lbl_1_bss_0.player[i], 1);
    }
    fn_1_6C8(lbl_1_bss_0.game, 1);
    fn_1_53DC();
    if (lbl_1_bss_0.timer) {
        MgTimerKill(lbl_1_bss_0.timer);
    }
    GMesClose();
    HuAudAllStop();
}

M750_BASE *fn_1_2FC(M750_BASE *this, s16 prio, u16 mdlNum, u16 mtnNum)
{
    s32 i;

    this->vtbl = (M750_VTBL *)lbl_1_data_A0;
    this->prio = prio;
    this->mdlNum = mdlNum;
    this->mtnNum = mtnNum;
    this->obj = omAddObjEx(lbl_1_bss_0.objman, prio, mdlNum, mtnNum, -1, fn_1_460);
    this->obj->work[0] = (u32)this;
    for (i = 0; i < mdlNum; i++) {
        this->obj->mdlId[i] = -1;
    }
    return this;
}

M750_BASE *fn_1_3B4(M750_BASE *this, s16 del)
{
    s32 i;

    if (this) {
        this->vtbl = (M750_VTBL *)lbl_1_data_A0;
        for (i = 0; i < this->mdlNum; i++) {
            Hu3DModelKill(this->obj->mdlId[i]);
        }
        if (this->obj) {
            omDelObjEx(lbl_1_bss_0.objman, this->obj);
        }
        if (del > 0) {
            fn_1_4E58(this);
        }
    }
    return this;
}

void fn_1_460(OMOBJ *obj)
{
    M750_BASE *this = (M750_BASE *)obj->work[0];

    ((void (*)(M750_BASE *))this->vtbl->func[0])(this);
}

M750_HOOK *fn_1_4A8(M750_HOOK *this, s16 layer)
{
    this->vtbl = &lbl_1_data_94;
    memset(&this->model, 0, 8);
    this->mdlId = Hu3DHookFuncCreate(fn_1_594);
    this->model = &Hu3DData[this->mdlId];
    this->model->hookData = this;
    Hu3DModelLayerSet(this->mdlId, layer);
    return this;
}

M750_HOOK *fn_1_534(M750_HOOK *this, s16 del)
{
    if (this) {
        this->vtbl = &lbl_1_data_94;
        Hu3DModelKill(this->mdlId);
        if (del > 0) {
            fn_1_4E58(this);
        }
    }
    return this;
}

void fn_1_594(HU3D_MODEL *model, Mtx *mtx)
{
    M750_HOOK *this = model->hookData;

    ((void (*)(M750_HOOK *, Mtx *))this->vtbl->func[0])(this, mtx);
}

M750_GAME *fn_1_5E4(M750_GAME *this)
{
    s32 i;

    this->base.vtbl = (M750_VTBL *)lbl_1_data_A0;
    this->base.prio = 0x6B;
    this->base.mdlNum = 25;
    this->base.mtnNum = 4;
    this->base.obj = omAddObjEx(lbl_1_bss_0.objman, 0x6B, 25, 4, -1, fn_1_460);
    this->base.obj->work[0] = (u32)this;
    for (i = 0; i < 25; i++) {
        this->base.obj->mdlId[i] = -1;
    }
    this->base.vtbl = &lbl_1_data_88;
    memset(&this->anim, 0, 0x40);
    lbl_1_bss_0.game = this;
    fn_1_7D8(this);
    return this;
}

M750_GAME *fn_1_6C8(M750_GAME *this, s16 del)
{
    s32 i;
    s32 j;

    if (this) {
        this->base.vtbl = &lbl_1_data_88;
        for (i = 0; i < 3; i++) {
            if (this->anim[i]) {
                HuSprAnimKill(this->anim[i]);
                this->anim[i] = NULL;
            }
        }
        if (this) {
            this->base.vtbl = (M750_VTBL *)lbl_1_data_A0;
            for (j = 0; j < this->base.mdlNum; j++) {
                Hu3DModelKill(this->base.obj->mdlId[j]);
            }
            if (this->base.obj) {
                omDelObjEx(lbl_1_bss_0.objman, this->base.obj);
            }
        }
        if (del > 0) {
            fn_1_4E58(this);
        }
    }
    return this;
}

static inline void M750_PlayerComOn(M750_PLAYER *player)
{
    player->b.comF = TRUE;
}

static inline void M750_PlayerComDifSet(M750_PLAYER *player, s32 comDif)
{
    player->b.comDif = comDif;
}

/* Sets up the stage, the light and the shadow, then creates every object of the game and
 * deals the turn order: players of the same team (looked up in team order 3, 2, 1, 0) sit
 * in a random order. */
void fn_1_7D8(M750_GAME *this)
{
    s16 lightId;
    s32 i;
    s32 no;
    s32 team;
    s32 num;
    s32 slot;
    s32 k;
    s32 n;
    float time;
    M750_PLAYER *player;
    M750_DECK *deck;
    M750_TABLE *table;
    M750_HAND *hand;
    M750_RESULT *result;
    M750_SCORE *score;
    HuVecF pos;
    HuVecF up;
    HuVecF target;

    this->bgmNo = -1;
    fn_1_4EE4();
    Hu3DLighInit();
    lightId = Hu3DGLightCreate(0.0f, 1000.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0xC0, 0xC0, 0xC0);
    Hu3DGLightSpotSet(lightId, 80.0f, 2);
    Hu3DGLightStaticSet(lightId, 1);
    pos.x = 0.0f;
    pos.y = 5000.0f;
    pos.z = -180.0f;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = -180.1f;
    Hu3DShadowCreate(8.5f, 1000.0f, 7000.0f);
    Hu3DShadowPosSet(&pos, &up, &target);
    Hu3DShadowSizeSet(480);
    fn_1_18A0(this);
    fn_1_1BE4(this);
    fn_1_1B70(this);
    {
        s16 mdl[3] = { 0 };

        mdl[0] = this->base.obj->mdlId[9];
        mdl[1] = this->base.obj->mdlId[8];
        mdl[2] = this->base.obj->mdlId[7];
        for (time = 0.0f, i = 0; i < 3; i++, time += 20.0f) {
            Hu3DMotionTimeSet(mdl[i], time);
        }
    }
    fn_1_3EDC(this->base.obj->mdlId[2], 0.3f, 0.3f, 0.5f);
    fn_1_3EDC(this->base.obj->mdlId[3], 0.3f, 0.3f, 0.5f);
    fn_1_3EDC(this->base.obj->mdlId[4], 0.3f, 0.3f, 0.5f);
    fn_1_3EDC(this->base.obj->mdlId[5], 0.3f, 0.3f, 0.5f);
    for (no = 0; no < 4; no++) {
        player = fn_1_4DF8(sizeof(M750_PLAYER));
        if (player) {
            player = fn_1_7D90(player, no, no);
        }
        lbl_1_bss_0.player[no] = player;
        if (GwPlayerConf[no].type != 0) {
            M750_PlayerComOn(lbl_1_bss_0.player[no]);
            M750_PlayerComDifSet(lbl_1_bss_0.player[no], GwPlayerConf[no].comDif);
        }
    }
    {
        s16 deckMdl = this->base.obj->mdlId[23];
        s16 mtn[4] = { 0 };

        mtn[0] = this->base.obj->mtnId[0];
        mtn[1] = this->base.obj->mtnId[1];
        mtn[2] = this->base.obj->mtnId[2];
        mtn[3] = this->base.obj->mtnId[3];
        deck = fn_1_4DF8(sizeof(M750_DECK));
        if (deck) {
            deck = fn_1_9630(deck, deckMdl, mtn);
        }
        lbl_1_bss_0.deck = deck;
    }
    {
        s16 cardMdl[13] = { 0 };
        s16 handMdl;

        cardMdl[0] = this->base.obj->mdlId[10];
        cardMdl[1] = this->base.obj->mdlId[11];
        cardMdl[2] = this->base.obj->mdlId[12];
        cardMdl[3] = this->base.obj->mdlId[13];
        cardMdl[4] = this->base.obj->mdlId[14];
        cardMdl[5] = this->base.obj->mdlId[15];
        cardMdl[6] = this->base.obj->mdlId[16];
        cardMdl[7] = this->base.obj->mdlId[17];
        cardMdl[8] = this->base.obj->mdlId[18];
        cardMdl[9] = this->base.obj->mdlId[19];
        cardMdl[10] = this->base.obj->mdlId[20];
        cardMdl[11] = this->base.obj->mdlId[21];
        cardMdl[12] = this->base.obj->mdlId[22];
        table = fn_1_4DF8(sizeof(M750_TABLE));
        if (table) {
            table = fn_1_A6F0(table, cardMdl);
        }
        lbl_1_bss_0.table = table;
        handMdl = this->base.obj->mdlId[24];
        hand = fn_1_4DF8(sizeof(M750_HAND));
        if (hand) {
            hand = fn_1_E89C(hand, handMdl);
        }
        lbl_1_bss_0.hand = hand;
    }
    result = fn_1_4DF8(sizeof(M750_RESULT));
    if (result) {
        result = fn_1_9CC8(result);
    }
    lbl_1_bss_0.result = result;
    score = fn_1_4DF8(sizeof(M750_SCORE));
    if (score) {
        score = fn_1_EF3C(score);
    }
    lbl_1_bss_0.score = score;
    {
        s32 teamOrder[4] = { 3, 2, 1, 0 };
        s32 list[4];
        s32 grp;
        s32 r;

        slot = 0;
        for (team = 0; team < 4 && slot < 4; team++) {
            num = 0;
            for (k = 0; k < 4; k++) {
                if ((grp = GwPlayer[k].unk0D_2) == teamOrder[team]) {
                    list[num++] = k;
                }
            }
            if (num != 0) {
                while (num > 0) {
                    r = frand() % num;
                    this->order[slot++] = list[r];
                    num--;
                    for (n = r; n < num; n++) {
                        list[n] = list[n + 1];
                    }
                }
            }
        }
    }
    this->prevTurn = 4;
    this->turn = this->order[0];
    fn_1_5504(0x80001C);
    fn_1_5504(0x80001D);
    this->startF = TRUE;
}

static inline s16 M750_TableModeGet(M750_TABLE *table)
{
    return table->mode;
}

static inline void M750_ShadowRotSet(float rot)
{
    HuVecF pos;
    HuVecF up;
    HuVecF target;

    pos.x = 0.0f;
    pos.y = 2000.0f;
    pos.z = 0.0f;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    target.x = -180.0f * sin(M_PI * rot / 180.0);
    target.y = 49.0f;
    target.z = -180.0f * cos(M_PI * rot / 180.0);
    Hu3DShadowPosSet(&pos, &up, &target);
}

static inline s32 M750_TableScoreGet(M750_TABLE *table)
{
    return table->score;
}

static inline s32 M750_PlayerNoGet(M750_PLAYER *player)
{
    return player->a.playerNo;
}

/* The game object's frame: the intro, then one turn per player per round (three rounds),
 * then the result and the winners. */
void fn_1_FD4(M750_GAME *this)
{
    s32 m;
    s32 l;
    s32 j;
    s32 k;
    s32 i;
    s32 turn;
    s32 score;
    M750_RESULT *result;
    s32 place;
    s32 no;
    u8 endF;
    float rot;
    float start;
    float end;

    switch (MgSeqModeGet()) {
        case 0:
            break;
        case 2:
            switch (this->state) {
                case 0:
                    MgSeqModeChangeOff();
                    this->state++;
                    break;
                case 1:
                    if (this->endF == TRUE) {
                        this->state = 0;
                        MgSeqModeNext();
                    }
                    break;
            }
            break;
        case 3:
            if (this->bgmNo == -1 && MgSeqFrameNoGet() == 0) {
                this->bgmNo = HuAudBGMPlay(62);
                this->state = this->time = 0;
            }
            break;
        case 5:
            switch (this->state) {
                case 0:
                    no = this->order[this->orderNo];
                    fn_1_B384(lbl_1_bss_0.table, no);
                    this->turn = no;
                    this->state++;
                    break;
                case 1:
                    if (M750_TableModeGet(lbl_1_bss_0.table) == 0) {
                        s16 turnNo = this->turn;

                        fn_1_B528(lbl_1_bss_0.table);
                        fn_1_8380(lbl_1_bss_0.player[turnNo]);
                        if (lbl_1_bss_0.timer) {
                            MgTimerParamSet(lbl_1_bss_0.timer, 600, 0, 0);
                            MgTimerModeOnSet(lbl_1_bss_0.timer, 1);
                        }
                        this->state++;
                    }
                    break;
                case 2:
                    if (M750_TableModeGet(lbl_1_bss_0.table) == 0) {
                        if (lbl_1_bss_0.timer && lbl_1_bss_0.timer->stopF == FALSE) {
                            lbl_1_bss_0.timer->stopF = TRUE;
                            lbl_1_bss_0.timer->mode = 1;
                        }
                        fn_1_B97C(lbl_1_bss_0.table);
                        fn_1_EB2C(lbl_1_bss_0.hand);
                        this->state++;
                    }
                    break;
                case 3:
                    if (M750_TableModeGet(lbl_1_bss_0.table) == 0) {
                        turn = this->turn;
                        score = this->score[turn];
                        endF = FALSE;
                        score += M750_TableScoreGet(lbl_1_bss_0.table);
                        result = lbl_1_bss_0.result;
                        result->player[turn].point = score;
                        result->player[turn].num++;
                        this->score[turn] = score;
                        if (++this->orderNo >= 4) {
                            this->orderNo = 0;
                            if (++this->round >= 3) {
                                endF = TRUE;
                            }
                            else {
                                fn_1_23FC(this);
                            }
                        }
                        if (endF) {
                            this->state = 0xFF;
                            this->time = 0;
                            this->unk48 = 0;
                        }
                        else {
                            this->state++;
                        }
                        fn_1_B4CC(lbl_1_bss_0.table);
                    }
                    break;
                case 4:
                    if (M750_TableModeGet(lbl_1_bss_0.table) == 0) {
                        this->prevTurn = this->turn;
                        this->turn = this->order[this->orderNo];
                        fn_1_B9C8(lbl_1_bss_0.table, this->prevTurn, this->turn);
                        this->time = 0;
                        this->state++;
                    }
                    break;
                case 5:
                    start = lbl_1_rodata_490[this->prevTurn];
                    end = lbl_1_rodata_490[this->turn];
                    rot = fn_1_2668(start, end, ++this->time, 30);
                    CRotM[0].y = rot;
                    {
                        HuVecF pos;
                        HuVecF up;
                        HuVecF target;

                        pos.x = 0.0f;
                        pos.y = 2000.0f;
                        pos.z = 0.0f;
                        up.x = 0.0f;
                        up.y = 1.0f;
                        up.z = 0.0f;
                        target.x = -180.0f * sin(M_PI * rot / 180.0);
                        target.y = 49.0f;
                        target.z = -180.0f * cos(M_PI * rot / 180.0);
                        Hu3DShadowPosSet(&pos, &up, &target);
                    }
                    if (this->time >= 30) {
                        this->time = 0;
                        this->state++;
                    }
                    break;
                case 6:
                    if (M750_TableModeGet(lbl_1_bss_0.table) == 0) {
                        this->state = this->time = 0;
                    }
                    break;
                case 0xFF:
                    if (++this->time >= 30) {
                        this->time = 0;
                        MgSeqModeNext();
                        this->state++;
                    }
                    break;
            }
            break;
        case 6:
            if (this->bgmNo != -1 && (GMesStatGet(MgSeqTimerGMesIDGet()) & 0x10)) {
                HuAudSStreamFadeOut(this->bgmNo, 1000);
                this->bgmNo = -1;
            }
            {
                s32 frame = MgSeqFrameNoGet();

                if (frame == 0) {
                    s16 rank[4];

                    place = 0;
                    for (i = 0; i < 4; i++) {
                        rank[i] = this->score[i];
                    }
                    for (j = 0; j < 3; j++) {
                        for (k = j + 1; k < 4; k++) {
                            if (rank[j] < rank[k]) {
                                s16 tmp = rank[j];

                                rank[j] = rank[k];
                                rank[k] = tmp;
                            }
                        }
                    }
                    for (l = 0; l < 4; l++) {
                        if (l > 0 && rank[l] == rank[l - 1]) {
                            continue;
                        }
                        for (m = 0; m < 4; m++) {
                            if (this->score[m] == rank[l]) {
                                s32 playerNo = M750_PlayerNoGet(lbl_1_bss_0.player[m]);

                                if (!_CheckFlag(FLAG_MG_CIRCUIT)) {
                                    GwPlayer[playerNo].unk32 = place;
                                }
                                if (l == 0) {
                                    this->winF[m] = TRUE;
                                }
                                else {
                                    this->winF[m] = FALSE;
                                }
                            }
                        }
                        place++;
                    }
                    this->state = this->time = 0;
                    this->endF = FALSE;
                }
            }
            break;
        case 7:
            if (this->endF) {
                MgSeqModeNext();
            }
            break;
        case 8:
            if (MgSeqFrameNoGet() == 0) {
                HuAudJinglePlay(104);
            }
            break;
        case 9:
            break;
    }
    MgActorExec();
    fn_1_1CD8(this);
}

M750_VTBL lbl_1_data_88 = { NULL, NULL, { fn_1_FD4 } };
M750_VTBL lbl_1_data_94 = { NULL, NULL, { NULL } };
u32 lbl_1_data_A0[4] = { 0, 0, 0, 0 };
float lbl_1_data_B0[2] = { 980.665f, 0.0f };

void fn_1_18A0(M750_GAME *this)
{
    s32 i;
    s32 j;

    for (i = 0; i < 25; i++) {
        this->base.obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_18[i].dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
        if (lbl_1_rodata_18[i].layer != -1) {
            Hu3DModelLayerSet(this->base.obj->mdlId[i], lbl_1_rodata_18[i].layer);
        }
        if (lbl_1_rodata_18[i].shadowMapF) {
            if (!lbl_1_rodata_18[i].objList) {
                Hu3DModelShadowMapSet(this->base.obj->mdlId[i]);
            }
            else {
                for (j = 0; lbl_1_rodata_18[i].objList[j]; j++) {
                    Hu3DModelShadowMapObjSet(this->base.obj->mdlId[i], lbl_1_rodata_18[i].objList[j]);
                }
            }
        }
        if (lbl_1_rodata_18[i].shadowF) {
            Hu3DModelShadowSet(this->base.obj->mdlId[i]);
        }
        if (lbl_1_rodata_18[i].attr) {
            Hu3DModelAttrSet(this->base.obj->mdlId[i], lbl_1_rodata_18[i].attr);
        }
        if (i == 0) {
            omSetTra(this->base.obj, lbl_1_rodata_18[i].pos.x, lbl_1_rodata_18[i].pos.y, lbl_1_rodata_18[i].pos.z);
            omSetRot(this->base.obj, lbl_1_rodata_18[i].rot.x, lbl_1_rodata_18[i].rot.y, lbl_1_rodata_18[i].rot.z);
        }
        else {
            Hu3DModelPosSetV(this->base.obj->mdlId[i], (HuVecF *)&lbl_1_rodata_18[i].pos);
            Hu3DModelRotSetV(this->base.obj->mdlId[i], (HuVecF *)&lbl_1_rodata_18[i].rot);
        }
    }
}

/* Loads the three sprite animations. */
void fn_1_1B70(M750_GAME *this)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        this->anim[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_rodata_484[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
}

/* Loads the stage motions. */
void fn_1_1BE4(M750_GAME *this)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        this->base.obj->mtnId[i] = Hu3DJointMotion(this->base.obj->mdlId[lbl_1_rodata_464[i].mdlNo], HuDataSelHeapReadNum(lbl_1_rodata_464[i].dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
        if (lbl_1_rodata_464[i].setF) {
            Hu3DMotionSet(this->base.obj->mdlId[lbl_1_rodata_464[i].mdlNo], this->base.obj->mtnId[i]);
        }
    }
}

/* The intro and the ending camera moves of the game object. */
void fn_1_1CD8(M750_GAME *this)
{
    HU3D_SHADOW *shadow;
    HU3D_SHADOW *shadow2;
    s32 frame;
    float rot;
    float rot2;
    float start;
    float end;
    float start2;
    float end2;

    if (this->startF) {
        switch (MgSeqModeGet()) {
            case 2:
                frame = MgSeqFrameNoGet();
                switch (this->time) {
                    case 0:
                        if (frame == 0) {
                            HuAudFXPlay(0x677);
                        }
                        if (frame >= 100) {
                            Hu3DModelAttrReset(this->base.obj->mdlId[6], 0x40000002);
                            HuAudFXPlay(0x678);
                            this->time++;
                        }
                        break;
                    case 1:
                        if (frame >= 240) {
                            fn_1_5614(0, 0);
                            this->time++;
                        }
                        break;
                    case 2:
                        if (fn_1_57D0(0) == 1) {
                            fn_1_5764(0);
                            shadow = &Hu3DShadowBuf[0];
                            shadow->near = 10.0f;
                            shadow->far = 2500.0f;
                            {
                                HuVecF pos;
                                HuVecF up;
                                HuVecF target;

                                pos.x = 0.0f;
                                pos.y = 2000.0f;
                                pos.z = 0.0f;
                                up.x = 0.0f;
                                up.y = 1.0f;
                                up.z = 0.0f;
                                target.x = 0.0f;
                                target.y = 0.0f;
                                target.z = -180.0f;
                                Hu3DShadowPosSet(&pos, &up, &target);
                            }
                            fn_1_B9C8(lbl_1_bss_0.table, this->prevTurn, this->turn);
                            this->time++;
                        }
                        break;
                    case 3:
                        start = lbl_1_rodata_490[this->prevTurn];
                        end = lbl_1_rodata_490[this->turn];
                        rot = fn_1_2668(start, end, ++this->time2, 30);
                        CRotM[0].y = rot;
                        {
                            HuVecF pos;
                            HuVecF up;
                            HuVecF target;

                            pos.x = 0.0f;
                            pos.y = 2000.0f;
                            pos.z = 0.0f;
                            up.x = 0.0f;
                            up.y = 1.0f;
                            up.z = 0.0f;
                            target.x = -180.0f * sin(M_PI * rot / 180.0);
                            target.y = 49.0f;
                            target.z = -180.0f * cos(M_PI * rot / 180.0);
                            Hu3DShadowPosSet(&pos, &up, &target);
                        }
                        if (this->time2 >= 30) {
                            this->time2 = 0;
                            this->time++;
                        }
                        break;
                    case 4:
                        if (M750_TableModeGet(lbl_1_bss_0.table) == 0) {
                            this->endF = TRUE;
                            this->time++;
                        }
                        break;
                }
                break;
            case 7:
                switch (this->time) {
                    case 0:
                        if (M750_TableModeGet(lbl_1_bss_0.table) == 0) {
                            fn_1_B9C8(lbl_1_bss_0.table, this->turn, 4);
                            this->time++;
                        }
                        break;
                    case 1:
                        start2 = lbl_1_rodata_490[this->turn];
                        end2 = 0.0f;
                        rot2 = fn_1_2668(start2, end2, ++this->time2, 30);
                        CRotM[0].y = rot2;
                        if (this->time2 >= 30) {
                            this->time2 = 0;
                            shadow2 = &Hu3DShadowBuf[0];
                            shadow2->near = 1000.0f;
                            shadow2->far = 7000.0f;
                            {
                                HuVecF pos;
                                HuVecF up;
                                HuVecF target;

                                pos.x = 0.0f;
                                pos.y = 5000.0f;
                                pos.z = -180.0f;
                                up.x = 0.0f;
                                up.y = 1.0f;
                                up.z = 0.0f;
                                target.x = 0.0f;
                                target.y = 0.0f;
                                target.z = -180.1f;
                                Hu3DShadowPosSet(&pos, &up, &target);
                            }
                            fn_1_5614(1, 0);
                            this->time++;
                        }
                        else {
                            {
                                HuVecF pos;
                                HuVecF up;
                                HuVecF target;

                                pos.x = 0.0f;
                                pos.y = 2000.0f;
                                pos.z = 0.0f;
                                up.x = 0.0f;
                                up.y = 1.0f;
                                up.z = 0.0f;
                                target.x = -180.0f * sin(M_PI * rot2 / 180.0);
                                target.y = 49.0f;
                                target.z = -180.0f * cos(M_PI * rot2 / 180.0);
                                Hu3DShadowPosSet(&pos, &up, &target);
                            }
                        }
                        break;
                    case 2:
                        if (fn_1_57D0(0) == 1) {
                            fn_1_5764(0);
                            this->time++;
                        }
                        break;
                    case 3:
                        if (++this->time2 >= 60) {
                            this->endF = TRUE;
                            this->time++;
                        }
                        break;
                }
                break;
        }
    }
}

/* Sorts the players by score, lowest first, into the turn order of the next round. */
void fn_1_23FC(M750_GAME *this)
{
    s32 tmp[2];
    s32 rank[4][2] = { { 0, 0 }, { 1, 0 }, { 2, 0 }, { 3, 0 } };
    s32 i;
    s32 j;
    s32 k;

    rank[0][1] = this->score[0];
    rank[1][1] = this->score[1];
    rank[2][1] = this->score[2];
    rank[3][1] = this->score[3];
    for (i = 0; i < 4; i++) {
        for (j = i + 1; j < 4; j++) {
            if (rank[i][1] > rank[j][1]) {
                tmp[0] = rank[i][0];
                tmp[1] = rank[i][1];
                rank[i][0] = rank[j][0];
                rank[i][1] = rank[j][1];
                rank[j][0] = tmp[0];
                rank[j][1] = tmp[1];
            }
        }
    }
    for (k = 0; k < 4; k++) {
        this->order[k] = rank[k][0];
    }
}

float fn_1_2588(float start, float end, s32 time, s32 maxTime)
{
    return start + (time * (end - start)) / maxTime;
}

float fn_1_25EC(float start, float end, s32 time, s32 maxTime)
{
    return start + ((end - start) * (((time + 1) * time) >> 1)) / (((maxTime + 1) * maxTime) >> 1);
}

float fn_1_2668(float start, float end, s32 time, s32 maxTime)
{
    return start + ((end - start) * ((time * ((maxTime * 2 - time) + 1)) >> 1)) / (((maxTime + 1) * maxTime) >> 1);
}

float fn_1_26EC(float start, float mid, float end, float t)
{
    return end * (t * t) + (start * ((1.0f - t) * (1.0f - t)) + mid * ((2.0f * (1.0f - t)) * t));
}

float fn_1_2750(float pos, float *speed)
{
    float old = *speed;

    *speed = *speed - lbl_1_bss_30[0];
    old = 0.5f * (old + *speed);
    return pos + old;
}

static inline float M750_Lerp(float start, float end, s32 time, s32 maxTime)
{
    return start + (time * (end - start)) / maxTime;
}

HuVecF fn_1_27A4(HuVecF start, HuVecF end, s32 time, s32 maxTime)
{
    HuVecF out;

    out.x = M750_Lerp(start.x, end.x, time, maxTime);
    out.y = M750_Lerp(start.y, end.y, time, maxTime);
    out.z = M750_Lerp(start.z, end.z, time, maxTime);
    return out;
}

static inline float M750_LerpIn(float start, float end, s32 time, s32 maxTime)
{
    return start + ((end - start) * (((time + 1) * time) >> 1)) / (((maxTime + 1) * maxTime) >> 1);
}

HuVecF fn_1_29C0(HuVecF start, HuVecF end, s32 time, s32 maxTime)
{
    HuVecF out;

    out.x = M750_LerpIn(start.x, end.x, time, maxTime);
    out.y = M750_LerpIn(start.y, end.y, time, maxTime);
    out.z = M750_LerpIn(start.z, end.z, time, maxTime);
    return out;
}

static inline float M750_LerpOut(float start, float end, s32 time, s32 maxTime)
{
    return start + ((end - start) * ((time * ((maxTime * 2 - time) + 1)) >> 1)) / (((maxTime + 1) * maxTime) >> 1);
}

HuVecF fn_1_2C24(HuVecF start, HuVecF end, s32 time, s32 maxTime)
{
    HuVecF out;

    out.x = M750_LerpOut(start.x, end.x, time, maxTime);
    out.y = M750_LerpOut(start.y, end.y, time, maxTime);
    out.z = M750_LerpOut(start.z, end.z, time, maxTime);
    return out;
}

static inline float M750_Bezier(float start, float mid, float end, float t)
{
    return end * (t * t) + (start * ((1.0f - t) * (1.0f - t)) + mid * ((2.0f * (1.0f - t)) * t));
}

HuVecF fn_1_2EA0(HuVecF start, HuVecF mid, HuVecF end, float t)
{
    HuVecF out;

    out.x = M750_Bezier(start.x, mid.x, end.x, t);
    out.y = M750_Bezier(start.y, mid.y, end.y, t);
    out.z = M750_Bezier(start.z, mid.z, end.z, t);
    return out;
}

void fn_1_3114(HuVecF *in, HuVecF *out)
{
    float len = sqrtf(in->x * in->x + in->z * in->z);
    float scale;

    if (0.0f == len) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
    }
    else {
        scale = 1.0f / len;
        out->x = in->x * scale;
        out->y = 0.0f;
        out->z = in->z * scale;
    }
}

void fn_1_32C4(float *angle)
{
    do {
        if (*angle < 0.0f) {
            *angle += 360.0f;
        }
        else if (*angle >= 360.0f) {
            *angle -= 360.0f;
        }
    } while (*angle < 0.0f || *angle >= 360.0f);
}

void fn_1_3364(HuVecF *angle)
{
    do {
        if (angle->x < 0.0f) {
            angle->x += 360.0f;
        }
        else if (angle->x >= 360.0f) {
            angle->x -= 360.0f;
        }
    } while (angle->x < 0.0f || angle->x >= 360.0f);
    do {
        if (angle->y < 0.0f) {
            angle->y += 360.0f;
        }
        else if (angle->y >= 360.0f) {
            angle->y -= 360.0f;
        }
    } while (angle->y < 0.0f || angle->y >= 360.0f);
    do {
        if (angle->z < 0.0f) {
            angle->z += 360.0f;
        }
        else if (angle->z >= 360.0f) {
            angle->z -= 360.0f;
        }
    } while (angle->z < 0.0f || angle->z >= 360.0f);
}

float fn_1_353C(float x, float z)
{
    return sqrtf(x * x + z * z);
}

static inline float M750_Len2D(float x, float z)
{
    return sqrtf(x * x + z * z);
}

void fn_1_3670(float *x, float *z, float max)
{
    float fx;
    float fz;
    float len;

    fz = *z;
    fx = *x;
    len = M750_Len2D(fx, fz);

    if (len > max) {
        *x = max * (*x / len);
        *z = max * (*z / len);
    }
}

void fn_1_3818(s32 *x, s32 *z, float max)
{
    float fx;
    float fz;
    float len;

    fz = *z;
    fx = *x;
    len = M750_Len2D(fx, fz);

    if (len > max) {
        *x = max * (*x / len);
        *z = max * (*z / len);
    }
}

void fn_1_3A68(float *x, float *z, float max, float speed)
{
    float fx;
    float fz;
    float len;
    float clamp;

    fz = *z;
    fx = *x;
    len = M750_Len2D(fx, fz);
    clamp = len;
    if (0.0f != clamp) {
        if (clamp > max) {
            clamp = max;
        }
        speed *= clamp / max;
        *x = speed * (*x / len);
        *z = speed * (*z / len);
    }
}

/* Moves pos sideways to where it shows on screen for the camera (cameraBit). */
void fn_1_3C44(HuVecF *pos, s32 cameraBit)
{
    Mtx mtx;
    HuVecF out = { 0.0f, 0.0f, 0.0f };
    HuVecF camPos;
    HuVecF camUp;
    HuVecF camTarget;
    HuVecF dir;
    HuVecF side;
    float scale;
    float len;
    float mag;

    out.x = pos->x;
    out.z = pos->z;
    Hu3DCameraPosGet(cameraBit, &camPos, &camUp, &camTarget);
    camTarget.y = camPos.y;
    PSVECSubtract(&camTarget, &camPos, &dir);
    len = sqrtf(dir.x * dir.x + dir.z * dir.z);
    if (0.0f == len) {
        side.x = 0.0f;
        side.y = 0.0f;
        side.z = 0.0f;
    }
    else {
        scale = 1.0f / len;
        side.x = dir.x * scale;
        side.y = 0.0f;
        side.z = dir.z * scale;
    }
    mag = PSVECMag(&dir);
    camTarget.x = camPos.x - mag * side.x;
    C_MTXLookAt(mtx, &camPos, &camUp, &camTarget);
    PSMTXMultVecSR(mtx, &out, &out);
    pos->x = out.x;
    pos->y = out.y;
    pos->z = out.z;
}


/* Sets the colour of every material of a model. */
void fn_1_3EDC(s16 mdlId, float r, float g, float b)
{
    HU3D_MODEL *model = &Hu3DData[mdlId];
    HSF_DATA *hsf = model->hsf;
    HSF_MATERIAL *material = hsf->material;
    s16 i;

    for (i = 0; i < hsf->materialNum; i++, material++) {
        material->color[0] = 255.0f * r;
        material->color[1] = 255.0f * g;
        material->color[2] = 255.0f * b;
    }
}

/* Where a camera's scissor box starts on the screen, from 0 to 1. */
static inline float M750_ScreenRatio(float ofs, s32 x, float scale, float size)
{
    return ofs + (x * scale) / size;
}

/* Plays a sound effect at pos: the volume follows the height on the screen, the pan the
 * side, inside the first camera of cameraBit. */
void fn_1_3FA8(s32 seNo, HuVecF *pos, float volMin, float volMax, float panMin, float panMax, s32 cameraBit)
{
    Mtx mtx;
    HuVecF camPos;
    HuVecF camUp;
    HuVecF camTarget;
    HuVecF dir;
    HuVecF side;
    float pan;
    float vol = volMax - volMin;
    float start;
    float scale;
    float len;
    float width;
    s32 i;
    u32 bit;
    HU3D_CAMERA *camera;

    Hu3DCameraPosGet(cameraBit, &camPos, &camUp, &camTarget);
    camTarget.y = camPos.y;
    PSVECSubtract(pos, &camPos, &dir);
    dir.y = 0.0f;
    len = sqrtf(dir.x * dir.x + dir.z * dir.z);
    if (0.0f == len) {
        side.x = 0.0f;
        side.y = 0.0f;
        side.z = 0.0f;
    }
    else {
        scale = 1.0f / len;
        side.x = dir.x * scale;
        side.y = 0.0f;
        side.z = dir.z * scale;
    }
    C_MTXLookAt(mtx, &camPos, &camUp, &camTarget);
    PSMTXMultVecSR(mtx, &side, &side);
    pan = (127.0f * (1.0f + side.x)) / 2.0f;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (cameraBit & bit) {
            camera = &Hu3DCamera[i];
            start = M750_ScreenRatio(0.0f, camera->scissorX, 1.0f, 640.0f);
            width = M750_ScreenRatio(0.0f, camera->scissorX + camera->scissorW, 1.0f, 640.0f) - start;
            pan = 127.0f * (start + pan * width);
            break;
        }
    }
    if (pan < panMin) {
        pan = panMin;
    }
    else if (pan > panMax) {
        pan = panMax;
    }
    Hu3D3Dto2D(pos, cameraBit, &side);
    if (side.y < 0.0f) {
        side.y = 0.0f;
    }
    else if (side.y > 480.0f) {
        side.y = 480.0f;
    }
    vol = volMin + (side.y / 480.0f) * vol;
    HuAudFXPlayVolPan(seNo, vol, pan);
}

/* Plays a sound effect at pos at a fixed volume, panned like fn_1_3FA8. */
void fn_1_44A4(s32 seNo, HuVecF *pos, s32 vol, float panMin, float panMax, s32 cameraBit)
{
    Mtx mtx;
    HuVecF camPos;
    HuVecF camUp;
    HuVecF camTarget;
    HuVecF dir;
    HuVecF side;
    float pan;
    float start;
    float scale;
    float len;
    float width;
    s32 i;
    u32 bit;
    HU3D_CAMERA *camera;

    Hu3DCameraPosGet(cameraBit, &camPos, &camUp, &camTarget);
    camTarget.y = camPos.y;
    PSVECSubtract(pos, &camPos, &dir);
    dir.y = 0.0f;
    len = sqrtf(dir.x * dir.x + dir.z * dir.z);
    if (0.0f == len) {
        side.x = 0.0f;
        side.y = 0.0f;
        side.z = 0.0f;
    }
    else {
        scale = 1.0f / len;
        side.x = dir.x * scale;
        side.y = 0.0f;
        side.z = dir.z * scale;
    }
    C_MTXLookAt(mtx, &camPos, &camUp, &camTarget);
    PSMTXMultVecSR(mtx, &side, &side);
    pan = (127.0f * (1.0f + side.x)) / 2.0f;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (cameraBit & bit) {
            camera = &Hu3DCamera[i];
            start = M750_ScreenRatio(0.0f, camera->scissorX, 1.0f, 640.0f);
            width = M750_ScreenRatio(0.0f, camera->scissorX + camera->scissorW, 1.0f, 640.0f) - start;
            pan = 127.0f * (start + pan * width);
            break;
        }
    }
    if (pan < panMin) {
        pan = panMin;
    }
    else if (pan > panMax) {
        pan = panMax;
    }
    HuAudFXPlayVolPan(seNo, vol, pan);
}

/* Updates the volume and the pan of a playing sound effect, like fn_1_3FA8. */
void fn_1_4904(s32 seId, HuVecF *pos, float volMin, float volMax, float panMin, float panMax, s32 cameraBit)
{
    Mtx mtx;
    HuVecF camPos;
    HuVecF camUp;
    HuVecF camTarget;
    HuVecF dir;
    HuVecF side;
    float pan;
    float vol = volMax - volMin;
    float start;
    float scale;
    float len;
    float width;
    s32 i;
    u32 bit;
    HU3D_CAMERA *camera;

    Hu3DCameraPosGet(cameraBit, &camPos, &camUp, &camTarget);
    camTarget.y = camPos.y;
    PSVECSubtract(pos, &camPos, &dir);
    dir.y = 0.0f;
    len = sqrtf(dir.x * dir.x + dir.z * dir.z);
    if (0.0f == len) {
        side.x = 0.0f;
        side.y = 0.0f;
        side.z = 0.0f;
    }
    else {
        scale = 1.0f / len;
        side.x = dir.x * scale;
        side.y = 0.0f;
        side.z = dir.z * scale;
    }
    C_MTXLookAt(mtx, &camPos, &camUp, &camTarget);
    PSMTXMultVecSR(mtx, &side, &side);
    pan = (1.0f + side.x) / 2.0f;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (cameraBit & bit) {
            camera = &Hu3DCamera[i];
            start = M750_ScreenRatio(0.0f, camera->scissorX, 1.0f, 640.0f);
            width = M750_ScreenRatio(0.0f, camera->scissorX + camera->scissorW, 1.0f, 640.0f) - start;
            pan = 127.0f * (start + pan * width);
            break;
        }
    }
    if (pan < panMin) {
        pan = panMin;
    }
    else if (pan > panMax) {
        pan = panMax;
    }
    Hu3D3Dto2D(pos, cameraBit, &side);
    if (side.y < 0.0f) {
        side.y = 0.0f;
    }
    else if (side.y > 480.0f) {
        side.y = 480.0f;
    }
    vol = volMin + (side.y / 480.0f) * vol;
    HuAudFXPanning(seId, pan);
    HuAudFXVolSet(seId, vol);
}

/* operator new */
void *fn_1_4DF8(u32 size)
{
    return HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
}

/* operator new[] */
void *fn_1_4E28(u32 size)
{
    return HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
}

/* operator delete */
void fn_1_4E58(void *p)
{
    HuMemDirectFree(p);
}

/* operator delete[] */
void fn_1_4E80(void *p)
{
    HuMemDirectFree(p);
}

/* Static initializer: gravity per frame squared. */
void fn_1_4EA8(void)
{
    lbl_1_bss_30[0] = (1.0f / 60.0f) * ((1.0f / 60.0f) * lbl_1_data_B0[0]);
}

__declspec(section ".ctors") static void (*const lbl_1_ctors_0)(void) = fn_1_4EA8;
