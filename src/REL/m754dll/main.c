#include "REL/nomath.h"
#include "REL/m754dll.h"

/* The game object, the base classes and the shared math and sound helpers. */

MGSEQ_PARAM lbl_1_data_0 = { 0, 0, fn_1_1AC, fn_1_1CC, fn_1_1D0, fn_1_1D4, fn_1_1D8, fn_1_1DC, fn_1_1E0, fn_1_1E4, fn_1_1E8 };
char lbl_1_data_28[] = "******* Sequence Manager Example ObjectSetup *********\n";
const M754_VIEW *lbl_1_data_60[2] = { lbl_1_rodata_444, lbl_1_rodata_4C4 };

M754_WORK lbl_1_bss_0;
float lbl_1_bss_20[2];
M754_CAMWORK lbl_1_bss_28;
float lbl_1_bss_160;

const M754_STAGEMDL lbl_1_rodata_18[18] = {
    { 0x84000E, -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x840000, 2, 1, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x840001, 2, 0, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x840002, 3, 1, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x840007, 2, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x840008, 2, 1, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x840009, 2, 1, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x84000A, 2, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x84000B, 2, 1, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x84000C, 2, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x84000D, 2, 1, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x840003, 2, 0, 1, { 0, 0 }, 0x40000002, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x840004, 2, 0, 1, { 0, 0 }, 0x40000002, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x840005, 2, 0, 0, { 0, 0 }, 0x40000002, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x840006, 2, 0, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x84000F, -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x840010, -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x840011, -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
};
const s16 lbl_1_rodata_330[2] = { 0, 0 };
const HuVecF lbl_1_rodata_334[12] = {
    { -267.0f, 1236.0f, 970.0f },
    { -1228.0f, -50.0f, 2156.0f },
    { 1912.0f, 1162.0f, -3487.0f },
    { 951.0f, -125.0f, -2301.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { -1125.0f, 374.0f, 1209.0f },
    { -1125.0f, -125.0f, 3167.0f },
    { -1228.0f, 10000.0f, 2156.0f },
    { 0.0f, 0.0f, 0.0f },
    { 1125.0f, 10000.0f, -2525.0f },
    { 0.0f, 0.0f, 0.0f },
};
const M754_VIEW lbl_1_rodata_3C4[2] = {
    { { 0.0f, 0.0f, 640.0f, 480.0f }, { 0.0f, 0.0f, 640.0f, 480.0f }, { 0.0f, 0.0f, 319.0f, 480.0f }, { 0.0f, 0.0f, 336.0f, 480.0f } },
    { { 642.0f, 0.0f, 0.0f, 480.0f }, { 640.0f, 0.0f, 0.0f, 480.0f }, { 321.0f, 0.0f, 319.0f, 480.0f }, { 304.0f, 0.0f, 336.0f, 480.0f } },
};
const M754_VIEW lbl_1_rodata_444[2] = {
    { { 0.0f, 0.0f, 319.0f, 480.0f }, { 0.0f, 0.0f, 336.0f, 480.0f }, { 0.0f, 0.0f, 640.0f, 480.0f }, { 0.0f, 0.0f, 640.0f, 480.0f } },
    { { 321.0f, 0.0f, 319.0f, 480.0f }, { 304.0f, 0.0f, 336.0f, 480.0f }, { 642.0f, 0.0f, 0.0f, 480.0f }, { 640.0f, 0.0f, 0.0f, 480.0f } },
};
const M754_VIEW lbl_1_rodata_4C4[2] = {
    { { 0.0f, 0.0f, 319.0f, 480.0f }, { 0.0f, 0.0f, 336.0f, 480.0f }, { -2.0f, 0.0f, 0.0f, 480.0f }, { 0.0f, 0.0f, 0.0f, 480.0f } },
    { { 321.0f, 0.0f, 319.0f, 480.0f }, { 304.0f, 0.0f, 336.0f, 480.0f }, { 0.0f, 0.0f, 640.0f, 480.0f }, { 0.0f, 0.0f, 640.0f, 480.0f } },
};

void ObjectSetup(void)
{
    OSReport(lbl_1_data_28);
    memset(&lbl_1_bss_0, 0, sizeof(M754_WORK));
    lbl_1_bss_0.objman = MgActorObjectSetup();
    fn_1_168();
    lbl_1_bss_0.timer = NULL;
    lbl_1_bss_0.timer = MgTimerCreate(0);
    MgTimerParamSet(lbl_1_bss_0.timer, 1800, 0, 0);
    MgTimerPosSet(lbl_1_bss_0.timer, 288.0f, 61.0f);
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_168(void)
{
    M754_GAME *game = fn_1_3798(sizeof(M754_GAME));

    if (game) {
        game = fn_1_5A0(game);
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
    M754_COLMAN *p;

    fn_1_AD54(lbl_1_bss_0.stage, 1);
    for (i = 0; i < 2; i++) {
        fn_1_7D00(lbl_1_bss_0.player[i], 1);
    }
    p = lbl_1_bss_0.colman;
    if (p) {
        fn_1_37F8(p);
    }
    fn_1_684(lbl_1_bss_0.game, 1);
    fn_1_3D8C();
    if (lbl_1_bss_0.timer) {
        MgTimerKill(lbl_1_bss_0.timer);
    }
    GMesClose();
    HuAudAllStop();
}

M754_BASE *fn_1_2B8(M754_BASE *this, s16 prio, u16 mdlNum, u16 mtnNum)
{
    s32 i;

    this->vtbl = (M754_VTBL *)lbl_1_data_A8;
    this->prio = prio;
    this->mdlNum = mdlNum;
    this->mtnNum = mtnNum;
    this->obj = omAddObjEx(lbl_1_bss_0.objman, prio, mdlNum, mtnNum, -1, fn_1_41C);
    this->obj->work[0] = (u32)this;
    for (i = 0; i < mdlNum; i++) {
        this->obj->mdlId[i] = -1;
    }
    return this;
}

M754_BASE *fn_1_370(M754_BASE *this, s16 del)
{
    s32 i;

    if (this) {
        this->vtbl = (M754_VTBL *)lbl_1_data_A8;
        for (i = 0; i < this->mdlNum; i++) {
            Hu3DModelKill(this->obj->mdlId[i]);
        }
        if (this->obj) {
            omDelObjEx(lbl_1_bss_0.objman, this->obj);
        }
        if (del > 0) {
            fn_1_37F8(this);
        }
    }
    return this;
}

void fn_1_41C(OMOBJ *obj)
{
    M754_BASE *this = (M754_BASE *)obj->work[0];

    ((void (*)(M754_BASE *))this->vtbl->func[0])(this);
}

M754_HOOK *fn_1_464(M754_HOOK *this, s16 layer)
{
    this->vtbl = &lbl_1_data_9C;
    memset(&this->model, 0, 8);
    this->mdlId = Hu3DHookFuncCreate(fn_1_550);
    this->model = &Hu3DData[this->mdlId];
    this->model->hookData = this;
    Hu3DModelLayerSet(this->mdlId, layer);
    return this;
}

M754_HOOK *fn_1_4F0(M754_HOOK *this, s16 del)
{
    if (this) {
        this->vtbl = &lbl_1_data_9C;
        Hu3DModelKill(this->mdlId);
        if (del > 0) {
            fn_1_37F8(this);
        }
    }
    return this;
}

void fn_1_550(HU3D_MODEL *model, Mtx *mtx)
{
    M754_HOOK *this = model->hookData;

    ((void (*)(M754_HOOK *, Mtx *))this->vtbl->func[0])(this, mtx);
}

M754_GAME *fn_1_5A0(M754_GAME *this)
{
    s32 i;

    this->base.vtbl = (M754_VTBL *)lbl_1_data_A8;
    this->base.prio = 0x67;
    this->base.mdlNum = 18;
    this->base.mtnNum = 0;
    this->base.obj = omAddObjEx(lbl_1_bss_0.objman, 0x67, 18, 0, -1, fn_1_41C);
    this->base.obj->work[0] = (u32)this;
    for (i = 0; i < 18; i++) {
        this->base.obj->mdlId[i] = -1;
    }
    this->base.vtbl = &lbl_1_data_90;
    memset(&this->bgmNo, 0, 0x29C);
    lbl_1_bss_0.game = this;
    fn_1_7B0(this);
    return this;
}

M754_GAME *fn_1_684(M754_GAME *this, s16 del)
{
    s32 i;
    s32 j;
    s32 k;
    s32 l;

    if (this) {
        this->base.vtbl = &lbl_1_data_90;
        for (i = 0; i < 20; i++) {
            Hu3DModelKill(this->mdlA[i]);
        }
        for (j = 0; j < 30; j++) {
            Hu3DModelKill(this->mdlB[j]);
        }
        for (k = 0; k < 4; k++) {
            Hu3DModelKill(this->mdlC[k]);
        }
        if (this) {
            this->base.vtbl = (M754_VTBL *)lbl_1_data_A8;
            for (l = 0; l < this->base.mdlNum; l++) {
                Hu3DModelKill(this->base.obj->mdlId[l]);
            }
            if (this->base.obj) {
                omDelObjEx(lbl_1_bss_0.objman, this->base.obj);
            }
        }
        if (del > 0) {
            fn_1_37F8(this);
        }
    }
    return this;
}

static inline void M754_PlayerComOn(M754_PLAYER *player)
{
    player->b.comF = TRUE;
}

static inline void M754_PlayerComDifSet(M754_PLAYER *player, s32 comDif)
{
    player->b.comDif = comDif;
}

static inline void M754_PlayerSlotSet(M754_PLAYER *player, s32 slot)
{
    player->b.slot = slot;
}

void fn_1_7B0(M754_GAME *this)
{
    s16 lightId;
    HuVecF pos;
    HuVecF up;
    HuVecF target;
    s32 i;
    s32 j;
    s32 k;
    s32 no;
    s32 grpNo;
    s16 mdlId;
    s32 n;
    s32 m;
    s32 r;
    s32 l;
    M754_COLMAN *p;
    M754_STAGE *q;
    M754_PLAYER *player;

    this->bgmNo = -1;
    this->winner = -1;
    fn_1_3884();
    Hu3DLighInit();
    lightId = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -1.0f, 0xFF, 0xFF, 0xFF);
    Hu3DGLightInfinitytSet(lightId);
    pos.x = -1228.0f;
    pos.y = 10000.0f;
    pos.z = 2156.0f;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    target.x = -1228.0f;
    target.y = 0.0f;
    target.z = 2155.9f;
    Hu3DShadowMultiCreate(8.5f, 7000.0f, 11000.0f, 3);
    Hu3DShadowMultiTPLvlSet(0.5f, 3);
    Hu3DShadowMultiPosSet(&pos, &up, &target, 3);
    Hu3DShadowMultiColSet(0, 0, 0, 3);
    fn_1_10B4(this);
    for (i = 0; i < 20; i++) {
        mdlId = Hu3DModelLink(this->base.obj->mdlId[15]);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        this->mdlA[i] = mdlId;
    }
    for (j = 0; j < 30; j++) {
        mdlId = Hu3DModelLink(this->base.obj->mdlId[16]);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        this->mdlB[j] = mdlId;
    }
    for (k = 0; k < 4; k++) {
        mdlId = Hu3DModelLink(this->base.obj->mdlId[17]);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        this->mdlC[k] = mdlId;
    }
    fn_1_1384(this);
    p = fn_1_3798(0x7C);
    if (p) {
        p = fn_1_6E38(p);
    }
    lbl_1_bss_0.colman = p;
    {
        s16 colMdl[7] = { 0 };


        colMdl[0] = this->base.obj->mdlId[4];
        colMdl[1] = this->base.obj->mdlId[7];
        colMdl[2] = this->base.obj->mdlId[9];
        colMdl[3] = this->base.obj->mdlId[6];
        colMdl[4] = this->base.obj->mdlId[5];
        colMdl[5] = this->base.obj->mdlId[8];
        colMdl[6] = this->base.obj->mdlId[10];
        q = fn_1_3798(0x11C4);
        if (q) {
            q = fn_1_AB8C(q, colMdl);
        }
        lbl_1_bss_0.stage = q;
        {
            s32 order[2] = { 0, 1 };
            s32 teamOrder[2];

            n = 2;
            for (m = 0; m < 2; m++, n--) {
                r = frand() % n;
                teamOrder[m] = order[r];
                for (l = r; l < n - 1; l++) {
                    order[l] = order[l + 1];
                }
            }
            for (no = 0; no < 4; no++) {
                grpNo = GwPlayerConf[no].grpNo;
                if (grpNo >= 0 && grpNo < 2 && !lbl_1_bss_0.player[grpNo]) {
                    player = fn_1_3798(sizeof(M754_PLAYER));
                    if (player) {
                        player = fn_1_7B68(player, no, grpNo);
                    }
                    lbl_1_bss_0.player[grpNo] = player;
                    if (GwPlayerConf[no].type != 0) {
                        M754_PlayerComOn(lbl_1_bss_0.player[grpNo]);
                        M754_PlayerComDifSet(lbl_1_bss_0.player[grpNo], GwPlayerConf[no].comDif);
                        M754_PlayerSlotSet(lbl_1_bss_0.player[grpNo], teamOrder[grpNo]);
                    }
                }
            }
            this->startF = TRUE;
        }
    }
}

static inline HuVecF M754_PlayerPosGet(M754_PLAYER *player)
{
    return player->a.pos;
}

static inline void M754_VecSet(HuVecF *dst, HuVecF src)
{
    dst->x = src.x;
    dst->y = src.y;
    dst->z = src.z;
}

static inline void M754_VecCopy(HuVecF *dst, HuVecF *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline void M754_WinBonusSet(s32 playerNo)
{
    if (!_CheckFlag(0x10010)) {
        GwPlayer[playerNo].unk32 = 10;
    }
}

static inline s32 M754_PlayerNoGet(M754_PLAYER *player)
{
    return player->a.playerNo;
}

static inline s32 M754_PlayerCharNoGet(M754_PLAYER *player)
{
    return player->a.charNo;
}

void fn_1_D04(M754_GAME *this)
{
    s16 goal[2];
    HuVecF pos;
    HuVecF tmp;
    s16 num;
    s32 i;
    s32 frame;
    s16 winner;
    s32 frame2;
    M754_PLAYER *player;
    M754_PLAYER *winPlayer;

    switch (MgSeqModeGet()) {
        case 2:
            switch (this->state) {
                case 0:
                    MgSeqModeChangeOff();
                    this->state++;
                    break;
                case 1:
                    if (this->unk27E == 3) {
                        this->state = 0;
                        MgSeqModeNext();
                    }
                    break;
            }
            break;
        case 3:
            if (this->bgmNo == -1 && MgSeqFrameNoGet() == 4) {
                this->bgmNo = HuAudBGMPlay(60);
            }
            break;
        case 5:
            num = 0;
            for (i = 0; i < 2; i++) {
                player = lbl_1_bss_0.player[i];
                tmp = M754_PlayerPosGet(player);
                M754_VecCopy(&pos, &tmp);
                if (pos.z > 2000.0f) {
                    goal[num++] = i;
                }
            }
            if (MgSeqFrameNoGet() == 16200 && lbl_1_bss_0.timer) {
                MgTimerModeOnSet(lbl_1_bss_0.timer, 1);
                this->timerF = TRUE;
            }
            if (lbl_1_bss_0.timer && MgTimerDoneCheck(lbl_1_bss_0.timer)) {
                this->state = 0;
                this->camState = 0;
                MgSeqModeNext();
            }
            if (num != 0) {
                this->winner = goal[frand() % num];
                Hu3DModelAttrReset(this->base.obj->mdlId[12], 0x40000002);
                HuAudFXPlay(0x698);
                this->state = 0;
                this->camState = 0;
                MgSeqModeNext();
            }
            break;
        case 6:
            if (this->bgmNo != -1 && (GMesStatGet(MgSeqTimerGMesIDGet()) & 0x10)) {
                HuAudSStreamFadeOut(this->bgmNo, 1000);
                this->bgmNo = -1;
            }
            frame = MgSeqFrameNoGet();
            if (frame == 0) {
                winner = -1;
                if (this->winner != -1) {
                    winPlayer = lbl_1_bss_0.player[this->winner];
                    M754_WinBonusSet(M754_PlayerNoGet(winPlayer));
                    winner = M754_PlayerCharNoGet(winPlayer);
                }
                if (lbl_1_bss_0.timer && this->timerF && lbl_1_bss_0.timer->stopF == FALSE) {
                    lbl_1_bss_0.timer->stopF = TRUE;
                    lbl_1_bss_0.timer->mode = 1;
                }
                MgSeqWinSet(winner, -1, -1, -1);
            }
            break;
        case 7:
            frame2 = MgSeqFrameNoGet();
            if (this->winner != -1) {
                if (frame2 >= 90) {
                    MgSeqModeNext();
                }
            }
            else if (frame2 >= 60) {
                MgSeqModeNext();
            }
            break;
        case 9:
            break;
    }
    MgActorExec();
    fn_1_6EF8(lbl_1_bss_0.colman);
    fn_1_1498(this);
}

M754_VTBL lbl_1_data_90 = { NULL, NULL, { fn_1_D04 } };
M754_VTBL lbl_1_data_9C = { NULL, NULL, { NULL } };
u32 lbl_1_data_A8[4] = { 0, 0, 0, 0 };
float lbl_1_data_B8[2] = { 980.665f, 0.0f };

void fn_1_10B4(M754_GAME *this)
{
    s32 i;
    s32 j;

    for (i = 0; i < 18; i++) {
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

void fn_1_1384(M754_GAME *this)
{
    s32 n;
    s32 i;
    s32 j;
    s32 k;

    for (n = 0; n < 1; n++) {
        this->colMdl[n] = this->base.obj->mdlId[lbl_1_rodata_330[n]];
    }
    for (i = 0; i < 20; i++, n++) {
        this->colMdl[n] = this->mdlA[i];
    }
    for (j = 0; j < 30; j++, n++) {
        this->colMdl[n] = this->mdlB[j];
    }
    for (k = 0; k < 4; k++, n++) {
        this->colMdl[n] = this->mdlC[k];
    }
    MgActorColMapInit(this->colMdl, n, 2);
}

void fn_1_1498(M754_GAME *this)
{
    HuVecF pos;
    HuVecF target;
    HuVecF shadowPos;
    HuVecF shadowTarget;
    HuVecF shadowUp;
    HuVecF camPos;
    HuVecF camTarget;
    HuVecF camUp;
    HuVecF pos2;
    HuVecF target2;
    HuVecF tmp1;
    HuVecF tmp2;
    HuVecF tmp3;
    HuVecF tmp4;
    HuVecF tmp5;
    s32 frame;
    s32 i;
    s32 j;
    s32 bit;
    const M754_VIEW *view;
    float x;
    float y;
    float w;
    float h;
    s32 time;
    s32 k;
    s32 bit2;
    const M754_VIEW *view2;
    float x2;
    float y2;
    float w2;
    float h2;

    if (this->startF) {
        switch (MgSeqModeGet()) {
            case 2:
                frame = MgSeqFrameNoGet();
                switch (this->camState) {
                    case 0:
                        if (frame >= 90) {
                            this->camState++;
                        }
                        break;
                    case 1:
                        frame -= 90;
                        tmp1 = fn_1_2060(lbl_1_rodata_334[0], lbl_1_rodata_334[2], frame, 180);
                        M754_VecCopy(&pos, &tmp1);
                        tmp2 = fn_1_2060(lbl_1_rodata_334[1], lbl_1_rodata_334[3], frame, 180);
                        M754_VecCopy(&target, &tmp2);
                        if (frame >= 90) {
                            tmp3 = fn_1_2060(lbl_1_rodata_334[8], lbl_1_rodata_334[10], frame, 180);
                            M754_VecCopy(&shadowPos, &tmp3);
                            shadowUp.x = 0.0f;
                            shadowUp.y = 1.0f;
                            shadowUp.z = 0.0f;
                            shadowTarget.x = shadowPos.x;
                            shadowTarget.y = shadowPos.y;
                            shadowTarget.z = shadowPos.z;
                            shadowTarget.y = 0.0f;
                            shadowTarget.z -= 0.1f;
                            Hu3DShadowMultiPosSet(&shadowPos, &shadowUp, &shadowTarget, 3);
                        }
                        for (i = 0; i < 2; i++) {
                            fn_1_5D50(pos, target, i);
                        }
                        if (frame >= 180) {
                            Hu3DModelAttrReset(this->base.obj->mdlId[11], 0x40000002);
                            HuAudFXPlay(0x698);
                            this->camState++;
                        }
                        break;
                    case 2:
                        frame -= 270;
                        for (j = 0; j < 2; j++) {
                            bit = 1 << j;
                            view = &lbl_1_rodata_3C4[j];
                            x = fn_1_1E44(view->viewStart[0], view->viewEnd[0], frame, 60);
                            y = fn_1_1E44(view->viewStart[1], view->viewEnd[1], frame, 60);
                            w = fn_1_1E44(view->viewStart[2], view->viewEnd[2], frame, 60);
                            h = fn_1_1E44(view->viewStart[3], view->viewEnd[3], frame, 60);
                            Hu3DCameraViewportSet(bit, x, y, w, h, 0.0f, 1.0f);
                            if (j == 0) {
                                Hu3DCameraPerspectiveSet(3, 30.0f, 100.0f, 40000.0f, w / h);
                            }
                            x = fn_1_1E44(view->scissorStart[0], view->scissorEnd[0], frame, 60);
                            y = fn_1_1E44(view->scissorStart[1], view->scissorEnd[1], frame, 60);
                            w = fn_1_1E44(view->scissorStart[2], view->scissorEnd[2], frame, 60);
                            h = fn_1_1E44(view->scissorStart[3], view->scissorEnd[3], frame, 60);
                            Hu3DCameraScissorSet(bit, x, y, w, h);
                        }
                        if (frame >= 60) {
                            Hu3DModelAttrSet(this->base.obj->mdlId[11], 0x40000004);
                            Hu3DModelAttrReset(this->base.obj->mdlId[11], 0x40000002);
                            HuAudFXPlay(0x699);
                            this->camState++;
                        }
                        break;
                }
                break;
            case 6:
            case 7:
                switch (this->camState) {
                    case 0:
                        if (this->winner == -1) {
                            this->camState = 256;
                        }
                        else {
                            Hu3DCameraPosGet(1 << this->winner, &camPos, &camUp, &camTarget);
                            this->camPos.x = camPos.x;
                            this->camPos.y = camPos.y;
                            this->camPos.z = camPos.z;
                            this->camTarget.x = camTarget.x;
                            this->camTarget.y = camTarget.y;
                            this->camTarget.z = camTarget.z;
                            this->camState++;
                            Hu3DModelAttrReset(this->base.obj->mdlId[13], 0x40000002);
                            Hu3DModelAttrSet(this->base.obj->mdlId[13], 0x40000001);
                        }
                        break;
                    case 1:
                        this->camTime++;
                        time = this->camTime;
                        tmp4 = fn_1_2060(this->camPos, lbl_1_rodata_334[6], time, 60);
                        M754_VecCopy(&pos2, &tmp4);
                        tmp5 = fn_1_2060(this->camTarget, lbl_1_rodata_334[7], time, 60);
                        M754_VecCopy(&target2, &tmp5);
                        fn_1_5D50(pos2, target2, this->winner);
                        for (k = 0; k < 2; k++) {
                            bit2 = 1 << k;
                            view2 = &lbl_1_data_60[this->winner][k];
                            x2 = fn_1_1E44(view2->viewStart[0], view2->viewEnd[0], time, 60);
                            y2 = fn_1_1E44(view2->viewStart[1], view2->viewEnd[1], time, 60);
                            w2 = fn_1_1E44(view2->viewStart[2], view2->viewEnd[2], time, 60);
                            h2 = fn_1_1E44(view2->viewStart[3], view2->viewEnd[3], time, 60);
                            Hu3DCameraViewportSet(bit2, x2, y2, w2, h2, 0.0f, 1.0f);
                            if (k == this->winner) {
                                Hu3DCameraPerspectiveSet(3, 30.0f, 100.0f, 40000.0f, w2 / h2);
                            }
                            x2 = fn_1_1E44(view2->scissorStart[0], view2->scissorEnd[0], time, 60);
                            y2 = fn_1_1E44(view2->scissorStart[1], view2->scissorEnd[1], time, 60);
                            w2 = fn_1_1E44(view2->scissorStart[2], view2->scissorEnd[2], time, 60);
                            h2 = fn_1_1E44(view2->scissorStart[3], view2->scissorEnd[3], time, 60);
                            Hu3DCameraViewportSet(bit2, x2, y2, w2, h2, 0.0f, 1.0f);
                            Hu3DCameraScissorSet(bit2, x2, y2, w2, h2);
                        }
                        if (time >= 60) {
                            this->camState++;
                        }
                        break;
                }
                break;
        }
    }
}

/* Math and sound helpers shared by the m712 classes. */

float fn_1_1E44(float start, float end, s32 time, s32 maxTime)
{
    return start + (time * (end - start)) / maxTime;
}

float fn_1_1EA8(float start, float end, s32 time, s32 maxTime)
{
    return start + ((end - start) * (((time + 1) * time) >> 1)) / (((maxTime + 1) * maxTime) >> 1);
}

float fn_1_1F24(float start, float end, s32 time, s32 maxTime)
{
    return start + ((end - start) * ((time * ((maxTime * 2 - time) + 1)) >> 1)) / (((maxTime + 1) * maxTime) >> 1);
}

float fn_1_1FA8(float start, float mid, float end, float t)
{
    return end * (t * t) + (start * ((1.0f - t) * (1.0f - t)) + mid * ((2.0f * (1.0f - t)) * t));
}

float fn_1_200C(float pos, float *speed)
{
    float old = *speed;

    *speed = *speed - lbl_1_bss_20[0];
    old = 0.5f * (old + *speed);
    return pos + old;
}

static inline float M754_Lerp(float start, float end, s32 time, s32 maxTime)
{
    return start + (time * (end - start)) / maxTime;
}

HuVecF fn_1_2060(HuVecF start, HuVecF end, s32 time, s32 maxTime)
{
    HuVecF out;

    out.x = M754_Lerp(start.x, end.x, time, maxTime);
    out.y = M754_Lerp(start.y, end.y, time, maxTime);
    out.z = M754_Lerp(start.z, end.z, time, maxTime);
    return out;
}

static inline float M754_LerpIn(float start, float end, s32 time, s32 maxTime)
{
    return start + ((end - start) * (((time + 1) * time) >> 1)) / (((maxTime + 1) * maxTime) >> 1);
}

HuVecF fn_1_227C(HuVecF start, HuVecF end, s32 time, s32 maxTime)
{
    HuVecF out;

    out.x = M754_LerpIn(start.x, end.x, time, maxTime);
    out.y = M754_LerpIn(start.y, end.y, time, maxTime);
    out.z = M754_LerpIn(start.z, end.z, time, maxTime);
    return out;
}

static inline float M754_LerpOut(float start, float end, s32 time, s32 maxTime)
{
    return start + ((end - start) * ((time * ((maxTime * 2 - time) + 1)) >> 1)) / (((maxTime + 1) * maxTime) >> 1);
}

HuVecF fn_1_24E0(HuVecF start, HuVecF end, s32 time, s32 maxTime)
{
    HuVecF out;

    out.x = M754_LerpOut(start.x, end.x, time, maxTime);
    out.y = M754_LerpOut(start.y, end.y, time, maxTime);
    out.z = M754_LerpOut(start.z, end.z, time, maxTime);
    return out;
}

static inline float M754_Bezier(float start, float mid, float end, float t)
{
    return end * (t * t) + (start * ((1.0f - t) * (1.0f - t)) + mid * ((2.0f * (1.0f - t)) * t));
}

HuVecF fn_1_275C(HuVecF start, HuVecF mid, HuVecF end, float t)
{
    HuVecF out;

    out.x = M754_Bezier(start.x, mid.x, end.x, t);
    out.y = M754_Bezier(start.y, mid.y, end.y, t);
    out.z = M754_Bezier(start.z, mid.z, end.z, t);
    return out;
}

void fn_1_29D0(HuVecF *in, HuVecF *out)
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

void fn_1_2B80(float *angle)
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

void fn_1_2C20(HuVecF *angle)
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

float fn_1_2DF8(float x, float z)
{
    return sqrtf(x * x + z * z);
}

static inline float M754_Len2D(float x, float z)
{
    return sqrtf(x * x + z * z);
}

void fn_1_2F2C(float *x, float *z, float max)
{
    float fx;
    float fz;
    float len;

    fz = *z;
    fx = *x;
    len = M754_Len2D(fx, fz);

    if (len > max) {
        *x = max * (*x / len);
        *z = max * (*z / len);
    }
}

void fn_1_30D4(s32 *x, s32 *z, float max)
{
    float fx;
    float fz;
    float len;

    fz = *z;
    fx = *x;
    len = M754_Len2D(fx, fz);

    if (len > max) {
        *x = max * (*x / len);
        *z = max * (*z / len);
    }
}

void fn_1_3324(float *x, float *z, float max, float speed)
{
    float fx;
    float fz;
    float len;
    float clamp;

    fz = *z;
    fx = *x;
    len = M754_Len2D(fx, fz);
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
void fn_1_3500(HuVecF *pos, s32 cameraBit)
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

/* operator new */
void *fn_1_3798(u32 size)
{
    return HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
}

/* operator new[] */
void *fn_1_37C8(u32 size)
{
    return HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
}

/* operator delete */
void fn_1_37F8(void *p)
{
    HuMemDirectFree(p);
}

/* operator delete[] */
void fn_1_3820(void *p)
{
    HuMemDirectFree(p);
}

/* Static initializer: gravity per frame squared. */
void fn_1_3848(void)
{
    lbl_1_bss_20[0] = (1.0f / 60.0f) * ((1.0f / 60.0f) * lbl_1_data_B8[0]);
}

__declspec(section ".ctors") static void (*const lbl_1_ctors_0)(void) = fn_1_3848;
