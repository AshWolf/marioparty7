#include "REL/m717dll.h"

/* The game object, the base class and the stage. The four players take turns; the camera
   swings round at the start and at the end. */

MGSEQ_PARAM lbl_1_data_0 = { 0, 0, fn_1_1AC, fn_1_1CC, fn_1_1D0, fn_1_1D4, fn_1_1D8, fn_1_1DC, fn_1_1E0, fn_1_1E4, fn_1_1E8 };
char lbl_1_data_28[] = "******* Sequence Manager Example ObjectSetup *********\n";
char lbl_1_data_60[] = "move_all-updown-floor";
char *lbl_1_data_78[] = { lbl_1_data_60, NULL };
char lbl_1_data_80[] = "m717-null9";
char lbl_1_data_8B[] = "m717-null10";
char lbl_1_data_97[] = "m717-null11";
char lbl_1_data_A3[] = "m717-null12";
char lbl_1_data_AF[] = "m717-null13";
char lbl_1_data_BB[] = "m717-null14";
char lbl_1_data_C7[] = "m717-null15";
char lbl_1_data_D3[] = "m717-null16";
char lbl_1_data_DF[] = "m717-null17";
char lbl_1_data_EB[] = "m717-null18";
char lbl_1_data_F7[] = "m717-null19";
char lbl_1_data_103[] = "m717-null20";
char lbl_1_data_10F[] = "m717-null21";
char *lbl_1_data_11C[13] = {
    lbl_1_data_80, lbl_1_data_8B, lbl_1_data_97, lbl_1_data_A3, lbl_1_data_AF, lbl_1_data_BB, lbl_1_data_C7,
    lbl_1_data_D3, lbl_1_data_DF, lbl_1_data_EB, lbl_1_data_F7, lbl_1_data_103, lbl_1_data_10F,
};
/* Message numbers of the character names. */
u32 lbl_1_data_150[12] = { 0x10000, 0x10001, 0x10002, 0x10003, 0x10004, 0x10005, 0x10006, 0x10007, 0x10008, 0x10009, 0x1000A,
    0x1000B };

M717_WORK lbl_1_bss_0;

const M717_STAGEMDL lbl_1_rodata_18[35] = {
    { 0x600000, -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x600002, 0, 1, 0, { 0, 0 }, 0x40000002, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x600003, 0, 0, 0, { 0, 0 }, 0x40000002, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x600004, 0, 0, 0, { 0, 0 }, 0x40000002, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x600005, 0, 0, 0, { 0, 0 }, 0x40000002, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x600006, 0, 1, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x600007, 0, 0, 1, { 0, 0 }, 0x40000002, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x60000B, 0, 1, 0, { 0, 0 }, 0x0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, lbl_1_data_78 },
    { 0x60000C, 0, 1, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, lbl_1_data_78 },
    { 0x60000D, 0, 1, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, lbl_1_data_78 },
    { 0x600017, 0, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x600018, 0, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x60000E, 0, 0, 1, { 0, 0 }, 0x40000002, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x60000F, 0, 0, 0, { 0, 0 }, 0x40000002, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x600010, 0, 0, 1, { 0, 0 }, 0x40000002, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x600011, 0, 0, 0, { 0, 0 }, 0x40000002, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x600012, 0, 0, 1, { 0, 0 }, 0x40000002, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x600013, 0, 0, 0, { 0, 0 }, 0x40000002, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x600014, 0, 0, 1, { 0, 0 }, 0x40000002, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x600015, 0, 0, 0, { 0, 0 }, 0x40000002, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x600016, 0, 0, 0, { 0, 0 }, 0x40000002, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x600019, 0, 0, 1, { 0, 0 }, 0x40000001, { 150.0f, 0.0f, 1550.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x60002A, 0, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x600021, 0, 0, 1, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x600022, 0, 0, 1, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x600023, 0, 0, 1, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x600024, 0, 0, 1, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x600025, 0, 0, 1, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x600026, 0, 0, 1, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x600027, 0, 0, 1, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x600028, 0, 0, 1, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x600029, 0, 0, 1, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x600009, 0, 0, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x60000A, 0, 0, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x60002F, 3, 0, 0, { 0, 0 }, 0x40000002, { 0.0f, 0.0f, 0.0f }, { 0.0f, 2.0f, 0.0f }, NULL },
};
const M717_STAGEMOT lbl_1_rodata_61C[8] = {
    { 0x60001A, 21, 1 },
    { 0x60001B, 21, 0 },
    { 0x60001C, 21, 0 },
    { 0x60001D, 21, 0 },
    { 0x60001E, 21, 0 },
    { 0x60001F, 21, 0 },
    { 0x600020, 21, 0 },
    { 0x60002B, 22, 1 },
};
const u32 lbl_1_rodata_65C[1] = { 0x60002E };
const s16 lbl_1_rodata_660[1] = { 0 };
/* The camera at the start (into the room) and at the end. */
const M717_CAMKEY lbl_1_rodata_664[2] = {
    { { 0.0f, 1142.0f, 3166.0f }, { 0.0f, -800.0f, -525.0f }, { 0.0f, 1348.0f, 3268.0f }, { 0.0f, -75.0f, -275.0f } },
    { { 0.0f, 1348.0f, 3268.0f }, { 0.0f, -75.0f, -275.0f }, { 0.0f, 931.0f, 2488.0f }, { 0.0f, -75.0f, 400.0f } },
};
const M717_DECOR lbl_1_rodata_6C4[13] = {
    { 22, { 0, 0 }, 45.0f, { 0.0f, 12.0f, 15.0f } },
    { 35, { 0, 0 }, 45.0f, { 0.0f, 12.0f, 15.0f } },
    { -1, { 0, 0 }, 45.0f, { 0.0f, 1.0f, 0.0f } },
    { 22, { 0, 0 }, 45.0f, { 0.0f, 1.0f, 0.0f } },
    { 35, { 0, 0 }, 90.0f, { 0.0f, 1.0f, 0.0f } },
    { 22, { 0, 0 }, 90.0f, { 0.0f, 1.0f, 0.0f } },
    { 22, { 0, 0 }, 315.0f, { 0.0f, 12.0f, 15.0f } },
    { 22, { 0, 0 }, 315.0f, { 0.0f, 12.0f, 15.0f } },
    { 22, { 0, 0 }, 315.0f, { 0.0f, 12.0f, 15.0f } },
    { 35, { 0, 0 }, 315.0f, { 0.0f, 1.0f, 0.0f } },
    { -1, { 0, 0 }, 270.0f, { 0.0f, 1.0f, 0.0f } },
    { 35, { 0, 0 }, 270.0f, { 0.0f, 1.0f, 0.0f } },
    { -1, { 0, 0 }, 270.0f, { 0.0f, 1.0f, 0.0f } },
};

void ObjectSetup(void)
{
    OSReport(lbl_1_data_28);
    memset(&lbl_1_bss_0, 0, sizeof(M717_WORK));
    lbl_1_bss_0.objman = MgActorObjectSetup();
    fn_1_168();
    lbl_1_bss_0.timer = NULL;
    lbl_1_bss_0.timer = MgTimerCreate(0);
    MgTimerParamSet(lbl_1_bss_0.timer, 900, 0, 0);
    MgTimerPosSet(lbl_1_bss_0.timer, 524.0f, 61.0f);
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_168(void)
{
    M717_GAME *game = fn_1_3E24(sizeof(M717_GAME));

    if (game) {
        game = fn_1_604(game);
    }
}

void fn_1_1AC(s16 mode, s16 time)
{
    MgSeqModeNext();
}

void fn_1_1CC(s16 mode, s16 time) { }

void fn_1_1D0(s16 mode, s16 time) { }

void fn_1_1D4(s16 mode, s16 time) { }

void fn_1_1D8(s16 mode, s16 time) { }

void fn_1_1DC(s16 mode, s16 time) { }

void fn_1_1E0(s16 mode, s16 time) { }

void fn_1_1E4(s16 mode, s16 time) { }

void fn_1_1E8(s16 mode, s16 time)
{
    s32 i;
    M717_COLMAN *colman;

    fn_1_C174(lbl_1_bss_0.pieces, 1);
    fn_1_CCA0(lbl_1_bss_0.mes, 1);
    fn_1_10B7C(lbl_1_bss_0.obj2C, 1);
    fn_1_9DA0(lbl_1_bss_0.score, 1);
    fn_1_A778(lbl_1_bss_0.board, 1);
    fn_1_E934(lbl_1_bss_0.obj34, 1);
    for (i = 0; i < 4; i++) {
        fn_1_6E88(lbl_1_bss_0.player[i], 1);
    }
    colman = lbl_1_bss_0.colman;
    if (colman) {
        fn_1_3E84(colman);
    }
    fn_1_6E8(lbl_1_bss_0.game, 1);
    fn_1_4408();
    if (lbl_1_bss_0.timer) {
        MgTimerKill(lbl_1_bss_0.timer);
    }
    GMesClose();
    HuAudAllStop();
}

u32 lbl_1_data_1DC[3] = { 0, 0, 0 };

M717_BASE *fn_1_31C(M717_BASE *this, s16 prio, u16 mdlNum, u16 mtnNum)
{
    s32 i;

    this->vtbl = (M717_VTBL *)lbl_1_data_1DC;
    this->prio = prio;
    this->mdlNum = mdlNum;
    this->mtnNum = mtnNum;
    this->obj = omAddObjEx(lbl_1_bss_0.objman, prio, mdlNum, mtnNum, -1, fn_1_480);
    this->obj->work[0] = (u32)this;
    for (i = 0; i < mdlNum; i++) {
        this->obj->mdlId[i] = -1;
    }
    return this;
}

M717_BASE *fn_1_3D4(M717_BASE *this, s16 del)
{
    s32 i;

    if (this) {
        this->vtbl = (M717_VTBL *)lbl_1_data_1DC;
        for (i = 0; i < this->mdlNum; i++) {
            Hu3DModelKill(this->obj->mdlId[i]);
        }
        if (this->obj) {
            omDelObjEx(lbl_1_bss_0.objman, this->obj);
        }
        if (del > 0) {
            fn_1_3E84(this);
        }
    }
    return this;
}

void fn_1_480(OMOBJ *obj)
{
    M717_BASE *this = (M717_BASE *)obj->work[0];

    ((void (*)(M717_BASE *))this->vtbl->func[0])(this);
}

u32 lbl_1_data_1D0[3] = { 0, 0, 0 };

M717_HOOKMDL *fn_1_4C8(M717_HOOKMDL *this, s16 layer)
{
    this->vtbl = (M717_VTBL *)lbl_1_data_1D0;
    memset(&this->model, 0, 8);
    this->mdlId = Hu3DHookFuncCreate(fn_1_5B4);
    this->model = &Hu3DData[this->mdlId];
    this->model->hookData = this;
    Hu3DModelLayerSet(this->mdlId, layer);
    return this;
}

M717_HOOKMDL *fn_1_554(M717_HOOKMDL *this, s16 del)
{
    if (this) {
        this->vtbl = (M717_VTBL *)lbl_1_data_1D0;
        Hu3DModelKill(this->mdlId);
        if (del > 0) {
            fn_1_3E84(this);
        }
    }
    return this;
}

void fn_1_5B4(HU3D_MODEL *model, Mtx *mtx)
{
    M717_HOOKMDL *this = model->hookData;

    ((void (*)(M717_HOOKMDL *, Mtx *))this->vtbl->func[0])(this, mtx);
}

M717_VTBL lbl_1_data_1C4 = { NULL, NULL, { fn_1_10F4 } };

M717_GAME *fn_1_604(M717_GAME *this)
{
    s32 i;

    this->base.vtbl = (M717_VTBL *)lbl_1_data_1DC;
    this->base.prio = 0x6C;
    this->base.mdlNum = 36;
    this->base.mtnNum = 8;
    this->base.obj = omAddObjEx(lbl_1_bss_0.objman, 0x6C, 36, 8, -1, fn_1_480);
    this->base.obj->work[0] = (u32)this;
    for (i = 0; i < 36; i++) {
        this->base.obj->mdlId[i] = -1;
    }
    this->base.vtbl = &lbl_1_data_1C4;
    memset(&this->anim, 0, 0x5C);
    lbl_1_bss_0.game = this;
    fn_1_850(this);
    return this;
}

M717_GAME *fn_1_6E8(M717_GAME *this, s16 del)
{
    s32 i;
    s32 j;
    s32 k;

    if (this) {
        this->base.vtbl = &lbl_1_data_1C4;
        HuWinKill(this->winId);
        for (i = 0; i < 13; i++) {
            if (this->decorMdl[i] != -1) {
                Hu3DModelKill(this->decorMdl[i]);
                Hu3DModelKill(this->decorMdl2[i]);
            }
        }
        for (j = 0; j < 1; j++) {
            if (this->anim[j]) {
                HuSprAnimKill(this->anim[j]);
                this->anim[j] = NULL;
            }
        }
        if (this) {
            this->base.vtbl = (M717_VTBL *)lbl_1_data_1DC;
            for (k = 0; k < this->base.mdlNum; k++) {
                Hu3DModelKill(this->base.obj->mdlId[k]);
            }
            if (this->base.obj) {
                omDelObjEx(lbl_1_bss_0.objman, this->base.obj);
            }
        }
        if (del > 0) {
            fn_1_3E84(this);
        }
    }
    return this;
}

static inline void M717_PlayerComOn(M717_PLAYER *player)
{
    player->comF = TRUE;
}

static inline void M717_PlayerComDifSet(M717_PLAYER *player, s16 comDif)
{
    player->comDif = comDif;
}

/* Sets up the light, the shadow, the stage, the players and the pieces. */
void fn_1_850(M717_GAME *this)
{
    HuVecF shadowPos;
    HuVecF shadowUp;
    HuVecF shadowTarget;
    HuVecF pos;
    s16 lightId;
    s32 i;
    s32 j;
    s16 mdl;
    s16 joint;
    s16 stageMdl;
    float maxTime;
    float winX;
    float winY;

    this->bgmNo = -1;
    fn_1_3F10();
    Hu3DLighInit();
    lightId = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -0.5f, -1.0f, 0x80, 0x80, 0x80);
    Hu3DGLightInfinitytSet(lightId);
    shadowPos.x = 0.0f;
    shadowPos.y = 15000.0f;
    shadowPos.z = 1500.0f;
    shadowUp.x = 0.0f;
    shadowUp.y = 1.0f;
    shadowUp.z = 0.0f;
    shadowTarget.x = 0.0f;
    shadowTarget.y = 0.0f;
    shadowTarget.z = 1499.9f;
    Hu3DShadowCreate(8.5f, 5000.0f, 23000.0f);
    Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
    fn_1_1774(this);
    fn_1_1AB8(this);
    fn_1_1BAC(this);
    fn_1_1A44(this);
    {
        M717_COLMAN *colman = fn_1_3E24(sizeof(M717_COLMAN));

        if (colman) {
            colman = fn_1_D984(colman);
        }
        lbl_1_bss_0.colman = colman;
    }
    {
        s16 pieceMdl[9] = { 0 };
        M717_PIECES *pieces;

        pieceMdl[0] = this->base.obj->mdlId[20];
        pieceMdl[1] = this->base.obj->mdlId[12];
        pieceMdl[2] = this->base.obj->mdlId[14];
        pieceMdl[3] = this->base.obj->mdlId[16];
        pieceMdl[4] = this->base.obj->mdlId[18];
        pieceMdl[5] = this->base.obj->mdlId[13];
        pieceMdl[6] = this->base.obj->mdlId[15];
        pieceMdl[7] = this->base.obj->mdlId[17];
        pieceMdl[8] = this->base.obj->mdlId[19];
        pieces = fn_1_3E24(0x284);
        if (pieces) {
            pieces = fn_1_BFAC(pieces, pieceMdl);
        }
        lbl_1_bss_0.pieces = pieces;
    }
    for (i = 0; i < 4; i++) {
        M717_PLAYER *player = fn_1_3E24(sizeof(M717_PLAYER));

        if (player) {
            player = fn_1_6DD8(player, i, i);
        }
        lbl_1_bss_0.player[i] = player;
        if (GwPlayerConf[i].type) {
            M717_PlayerComOn(lbl_1_bss_0.player[i]);
            M717_PlayerComDifSet(lbl_1_bss_0.player[i], GwPlayerConf[i].comDif);
        }
    }
    {
        s16 floorMdl;
        s16 motId[7] = { 0 };
        M717_OBJ34 *obj34;

        floorMdl = this->base.obj->mdlId[21];
        motId[0] = this->base.obj->mtnId[0];
        motId[1] = this->base.obj->mtnId[1];
        motId[2] = this->base.obj->mtnId[2];
        motId[3] = this->base.obj->mtnId[3];
        motId[4] = this->base.obj->mtnId[4];
        motId[5] = this->base.obj->mtnId[5];
        motId[6] = this->base.obj->mtnId[6];
        obj34 = fn_1_3E24(0x60);
        if (obj34) {
            obj34 = fn_1_E878(obj34, floorMdl, motId);
        }
        lbl_1_bss_0.obj34 = obj34;
    }
    {
        s16 boardMdl[2] = { 0 };
        M717_BOARD *board;

        boardMdl[0] = this->base.obj->mdlId[10];
        boardMdl[1] = this->base.obj->mdlId[11];
        board = fn_1_3E24(0x40C);
        if (board) {
            board = fn_1_A5B0(board, boardMdl);
        }
        lbl_1_bss_0.board = board;
    }
    {
        M717_SCORE *score = fn_1_3E24(0x94);

        if (score) {
            score = fn_1_9D3C(score);
        }
        lbl_1_bss_0.score = score;
    }
    {
        M717_OBJ2C *obj2C = fn_1_3E24(0x24);

        if (obj2C) {
            obj2C = fn_1_10B18(obj2C);
        }
        lbl_1_bss_0.obj2C = obj2C;
    }
    {
        M717_MES *mes = fn_1_3E24(0x2C);

        if (mes) {
            mes = fn_1_CC3C(mes);
        }
        lbl_1_bss_0.mes = mes;
    }
    {
        float w = 544.0f;
        float h = 94.0f;

        winX = (576.0f - w) * 0.5f;
        winY = (480.0f - h) * 0.5f;
        this->winId = HuWinExCreateFrame(winX, 346.0f, w, h, -1, 1);
    }
    HuWinPriSet(this->winId, 50);
    HuWinAttrSet(this->winId, 0x4000);
    HuWinDispOff(this->winId);
    stageMdl = this->base.obj->mdlId[1];
    for (j = 0; j < 13; j++) {
        if (lbl_1_rodata_6C4[j].mdlNo == 35) {
            mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x60002C, HU_MEMNUM_OVL, HEAP_MODEL));
            joint = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x60002D, HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DMotionSet(mdl, joint);
        }
        else if (lbl_1_rodata_6C4[j].mdlNo != -1) {
            mdl = Hu3DModelLink(this->base.obj->mdlId[lbl_1_rodata_6C4[j].mdlNo]);
        }
        else {
            this->decorMdl[j] = -1;
            continue;
        }
        Hu3DModelLayerSet(mdl, 0);
        Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdl, 0x40000001);
        Hu3DModelAttrReset(mdl, 0x40000002);
        maxTime = Hu3DMotionMaxTimeGet(mdl);
        Hu3DMotionTimeSet(mdl, frandf() * maxTime);
        Hu3DModelObjPosGet(stageMdl, lbl_1_data_11C[j], &pos);
        Hu3DModelPosSetV(mdl, &pos);
        Hu3DModelRotSet(mdl, 0.0f, lbl_1_rodata_6C4[j].rotY, 0.0f);
        this->decorMdl[j] = mdl;
        mdl = Hu3DModelLink(this->base.obj->mdlId[34]);
        Hu3DModelLayerSet(mdl, 3);
        Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
        PSVECAdd(&pos, &lbl_1_rodata_6C4[j].ofs, &pos);
        Hu3DModelPosSetV(mdl, &pos);
        Hu3DModelScaleSet(mdl, 0.8f, 1.0f, 0.8f);
        this->decorMdl2[j] = mdl;
    }
    this->startF = TRUE;
}

static inline s32 M717_PlayerCharNo(M717_PLAYER *player)
{
    return player->charNo;
}

static inline s32 M717_PlayerNo(M717_PLAYER *player)
{
    return player->playerNo;
}

static inline s32 M717_ScoreGet(M717_SCORE *score, s32 no)
{
    return score->w.player[no].score;
}

static inline u16 M717_PiecesStateGet(M717_PIECES *pieces)
{
    return pieces->w.state;
}

static inline u16 M717_PiecesState(M717_PIECES *pieces)
{
    u16 state = M717_PiecesStateGet(pieces);

    return state;
}

/* The game sequence: a turn per player, each opened by a message window. */
void fn_1_10F4(M717_GAME *this)
{
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 m;
    s32 max;
    s32 frame;
    s32 score[4];
    s16 winChar[4];
    HUWINID winId;

    switch (MgSeqModeGet()) {
        case 0:
        case 1:
            break;
        case 2:
            switch (this->mode) {
                case 0:
                    MgSeqModeChangeOff();
                    this->mode++;
                    break;
                case 1:
                    if (this->introDoneF) {
                        this->mode = 0;
                        MgSeqModeNext();
                    }
                    break;
            }
            break;
        case 3:
            if (this->bgmNo == -1 && MgSeqFrameNoGet() == 3) {
                this->bgmNo = HuAudBGMPlay(60);
            }
            break;
        case 4:
            break;
        case 5:
            switch (this->mode) {
                case 0:
                    if (GwPlayerConf[this->turnNo].type) {
                        this->mode = 2;
                        this->mode2 = 0;
                        break;
                    }
                    winId = this->winId;
                    HuWinDispOn(winId);
                    HuWinMesSet(winId, 0x2B0000);
                    HuWinInsertMesSet(winId, lbl_1_data_150[M717_PlayerCharNo(lbl_1_bss_0.player[this->turnNo])], 0);
                    this->mesDoneF = 0;
                    fn_1_CDF0(lbl_1_bss_0.mes, this->turnNo, 0);
                    this->mode++;
                    break;
                case 1:
                    if (this->mesDoneF) {
                        HuWinDispOff(this->winId);
                        fn_1_CF64(lbl_1_bss_0.mes);
                        this->mode2 = 0;
                        this->mode++;
                    }
                    break;
                case 2:
                    if (++this->mode2 >= 30) {
                        this->mode++;
                    }
                    break;
                case 3:
                    fn_1_7AD4(lbl_1_bss_0.player[this->turnNo]);
                    fn_1_C4F8(lbl_1_bss_0.pieces);
                    fn_1_CDF0(lbl_1_bss_0.mes, this->turnNo, 1);
                    if (lbl_1_bss_0.timer) {
                        MgTimerParamSet(lbl_1_bss_0.timer, 900, 0, 0);
                        MgTimerModeOnSet(lbl_1_bss_0.timer, 1);
                    }
                    this->mode++;
                    break;
                case 4:
                    if (lbl_1_bss_0.board->w.doneF) {
                        if (lbl_1_bss_0.timer && lbl_1_bss_0.timer->stopF == 0) {
                            lbl_1_bss_0.timer->stopF = 1;
                            lbl_1_bss_0.timer->mode = 1;
                        }
                        lbl_1_bss_0.pieces->w.state = 1;
                        fn_1_CF64(lbl_1_bss_0.mes);
                        this->mode2 = 0;
                        this->mode++;
                    }
                    break;
                case 5:
                    if (++this->mode2 >= 60) {
                        this->mode2 = 0;
                        if (++this->turnNo >= 4) {
                            this->mode = 0xFF;
                            MgSeqModeNext();
                            this->mode = 0xFF;
                        }
                        else {
                            this->mode++;
                        }
                        this->doneMask = 0;
                        for (i = 0; i < 4; i++) {
                            fn_1_7B18(lbl_1_bss_0.player[i], this->turnNo);
                        }
                    }
                    break;
                case 6:
                    if (this->doneMask == 0x1F && M717_PiecesState(lbl_1_bss_0.pieces) == 5) {
                        this->mode = 0;
                    }
                    break;
            }
            break;
        case 6:
            if (this->bgmNo != -1 && (GMesStatGet(MgSeqTimerGMesIDGet()) & 0x10)) {
                HuAudSStreamFadeOut(this->bgmNo, 1000);
                this->bgmNo = -1;
            }
            frame = MgSeqFrameNoGet();
            if (frame == 0) {
                for (j = 0; j < 4; j++) {
                    score[j] = M717_ScoreGet(lbl_1_bss_0.score, j);
                }
                for (k = 1; k < 4; k++) {
                    if (max < score[k]) {
                        max = score[k];
                    }
                }
                if (max == 0) {
                    max = 10000000;
                }
                for (l = 0; l < 4; l++) {
                    if (max == score[l]) {
                        M717_PLAYER *player = lbl_1_bss_0.player[l];

                        this->winF[l] = 1;
                        winChar[l] = M717_PlayerCharNo(player);
                    }
                    else {
                        this->winF[l] = 0;
                        winChar[l] = -1;
                    }
                }
                for (m = 0; m < 4; m++) {
                    if (winChar[m] != -1) {
                        M717_PLAYER *player = lbl_1_bss_0.player[m];
                        s32 playerNo = M717_PlayerNo(player);

                        if (!_CheckFlag(0x10010)) {
                            GwPlayer[playerNo].unk32 = 10;
                        }
                    }
                }
                this->unk64 = this->time = this->mode2 = this->mode = 0;
                this->introDoneF = 0;
                MgSeqWinSet(winChar[0], winChar[1], winChar[2], winChar[3]);
            }
            break;
        case 7:
            switch (this->mode) {
                case 0:
                    if (this->introDoneF) {
                        this->mode++;
                        MgSeqModeNext();
                    }
                    break;
            }
            break;
        case 8:
        case 9:
            break;
    }
    MgActorExec();
    fn_1_DA44(lbl_1_bss_0.colman);
    fn_1_1C30(this);
}

/* Loads the stage models. */
void fn_1_1774(M717_GAME *this)
{
    s32 i;
    s32 j;

    for (i = 0; i < 35; i++) {
        this->base.obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_18[i].dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
        if (lbl_1_rodata_18[i].layer != -1) {
            Hu3DModelLayerSet(this->base.obj->mdlId[i], lbl_1_rodata_18[i].layer);
        }
        if (lbl_1_rodata_18[i].shadowMapF) {
            if (lbl_1_rodata_18[i].shadowObj == NULL) {
                Hu3DModelShadowMapSet(this->base.obj->mdlId[i]);
            }
            else {
                for (j = 0; lbl_1_rodata_18[i].shadowObj[j] != NULL; j++) {
                    Hu3DModelShadowMapObjSet(this->base.obj->mdlId[i], lbl_1_rodata_18[i].shadowObj[j]);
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

void fn_1_1A44(M717_GAME *this)
{
    s32 i;

    for (i = 0; i < 1; i++) {
        this->anim[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_rodata_65C[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
}

/* Loads the stage motions. */
void fn_1_1AB8(M717_GAME *this)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        this->base.obj->mtnId[i] = Hu3DJointMotion(this->base.obj->mdlId[lbl_1_rodata_61C[i].mdlNo],
            HuDataSelHeapReadNum(lbl_1_rodata_61C[i].dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
        if (lbl_1_rodata_61C[i].setF) {
            Hu3DMotionSet(this->base.obj->mdlId[lbl_1_rodata_61C[i].mdlNo], this->base.obj->mtnId[i]);
        }
    }
}

void fn_1_1BAC(M717_GAME *this)
{
    s32 i;
    HU3D_MODELID mdl[1];

    for (i = 0; i < 1; i++) {
        mdl[i] = this->base.obj->mdlId[lbl_1_rodata_660[i]];
    }
    MgActorColMapInit(mdl, 1, 40);
}

/* The camera and shadow at the start and the end. */
void fn_1_1C30(M717_GAME *this)
{
    const M717_CAMKEY *key;
    s32 time;
    HuVecF eye;
    HuVecF target;
    HuVecF up;
    HuVecF shadowTarget;

    if (!this->startF) {
        return;
    }
    switch (MgSeqModeGet()) {
        case 2:
            switch (this->mode2) {
                case 0:
                    if (this->doneMask & 0x10) {
                        this->mode2++;
                    }
                    break;
                case 1:
                    if (++this->time >= 60) {
                        this->time = 0;
                        this->mode2++;
                    }
                    break;
                case 2:
                    key = &lbl_1_rodata_664[0];
                    time = this->time + 1;
                    eye = fn_1_2898(key->eyeA, key->eyeB, time, 60);
                    target = fn_1_2898(key->targetA, key->targetB, time, 60);
                    fn_1_63CC(eye, target, 0);
                    eye.x = 0.0f;
                    eye.y = fn_1_22DC(15000.0f, 20000.0f, time, 60);
                    eye.z = fn_1_22DC(1500.0f, 0.0f, time, 60);
                    up.x = 0.0f;
                    up.y = 1.0f;
                    up.z = 0.0f;
                    shadowTarget.x = 0.0f;
                    shadowTarget.y = 0.0f;
                    shadowTarget.z = eye.z - 0.1f;
                    Hu3DShadowPosSet(&eye, &up, &shadowTarget);
                    if (time >= 60) {
                        this->time = 0;
                        this->mode2++;
                    }
                    else {
                        this->time = time;
                    }
                    break;
                case 3:
                    if (this->doneMask == 0x1F) {
                        this->mode2++;
                    }
                    break;
                case 4:
                    if (++this->time >= 60) {
                        this->introDoneF = 1;
                        this->time = 0;
                        this->mode2++;
                    }
                    break;
            }
            break;
        case 7:
            switch (this->mode2) {
                case 0:
                    key = &lbl_1_rodata_664[1];
                    time = this->time + 1;
                    eye = fn_1_2898(key->eyeA, key->eyeB, time, 60);
                    target = fn_1_2898(key->targetA, key->targetB, time, 60);
                    fn_1_63CC(eye, target, 0);
                    eye.x = 0.0f;
                    eye.y = fn_1_22DC(20000.0f, 10000.0f, time, 60);
                    eye.z = fn_1_22DC(0.0f, 500.0f, time, 60);
                    up.x = 0.0f;
                    up.y = 1.0f;
                    up.z = 0.0f;
                    shadowTarget.x = 0.0f;
                    shadowTarget.y = 0.0f;
                    shadowTarget.z = eye.z - 0.1f;
                    Hu3DShadowPosSet(&eye, &up, &shadowTarget);
                    if (time >= 60) {
                        this->time = 0;
                        this->mode2++;
                    }
                    else {
                        this->time = time;
                    }
                    break;
                case 1:
                    if (++this->time >= 30) {
                        this->introDoneF = 1;
                        this->time = 0;
                        this->mode2++;
                    }
                    break;
            }
            break;
    }
}
