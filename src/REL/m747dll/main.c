#include "REL/m747dll.h"

/* The game object, the base class and the shared math and sound helpers. */

MGSEQ_PARAM lbl_1_data_0 = { 15, 0, fn_1_144, fn_1_164, fn_1_168, fn_1_16C, fn_1_170, fn_1_174, fn_1_178, fn_1_17C, fn_1_180 };
char lbl_1_data_28[] = "******* Sequence Manager Example ObjectSetup *********\n";
char lbl_1_data_60[] = "mg747-2F";
char *lbl_1_data_6C[] = { lbl_1_data_60, NULL };

M747_WORK lbl_1_bss_0;
float lbl_1_bss_40[2];
M747_CAMWORK lbl_1_bss_48;
float lbl_1_bss_E0;

const M747_STAGEMDL lbl_1_rodata_10[9] = {
    { 0x7D0000, -1, 0, 0, { 0, 0 }, 0x40000002, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x7D0001, -1, 0, 0, { 0, 0 }, 0x40000002, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x7D0002, 3, 1, 0, { 0, 0 }, 0x40000002, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x7D0003, 3, 1, 0, { 0, 0 }, 0x40000002, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x7D0005, 3, 1, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, lbl_1_data_6C },
    { 0x7D0006, -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x7D0007, -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x7D0008, -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x7D0004, -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, NULL },
};
const M747_STAGEMOT lbl_1_rodata_130[3] = {
    { 0x7D0009, 7, 0 },
    { 0x7D000A, 7, 0 },
    { 0x7D000B, 7, 1 },
};
const s16 lbl_1_rodata_148[2] = { 0, 1 };
/* The three wall outlines of the court: the left half, the right half and the whole court. */
const HuVecF lbl_1_rodata_14C[12] = {
    { -640.0f, 0.0f, -512.0f },
    { -775.0f, 0.0f, -325.0f },
    { -775.0f, 0.0f, 325.0f },
    { -640.0f, 0.0f, 512.0f },
    { -775.0f, 0.0f, -375.0f },
    { -775.0f, 0.0f, 375.0f },
    { -640.0f, 0.0f, 512.0f },
    { -50.0f, 0.0f, 512.0f },
    { -50.0f, 0.0f, 512.0f },
    { -50.0f, 0.0f, -512.0f },
    { -50.0f, 0.0f, -512.0f },
    { -640.0f, 0.0f, -512.0f },
};
const HuVecF lbl_1_rodata_1DC[12] = {
    { 640.0f, 0.0f, 512.0f },
    { 775.0f, 0.0f, 325.0f },
    { 775.0f, 0.0f, -425.0f },
    { 640.0f, 0.0f, -512.0f },
    { 50.0f, 0.0f, -512.0f },
    { 50.0f, 0.0f, 512.0f },
    { 50.0f, 0.0f, 512.0f },
    { 640.0f, 0.0f, 512.0f },
    { 775.0f, 0.0f, 375.0f },
    { 775.0f, 0.0f, -375.0f },
    { 640.0f, 0.0f, -512.0f },
    { 50.0f, 0.0f, -512.0f },
};
const HuVecF lbl_1_rodata_26C[16] = {
    { -640.0f, 0.0f, -512.0f },
    { -775.0f, 0.0f, -325.0f },
    { -775.0f, 0.0f, 325.0f },
    { -640.0f, 0.0f, 512.0f },
    { 640.0f, 0.0f, 512.0f },
    { 775.0f, 0.0f, 325.0f },
    { 775.0f, 0.0f, -425.0f },
    { 640.0f, 0.0f, -512.0f },
    { -775.0f, 0.0f, -375.0f },
    { -775.0f, 0.0f, 375.0f },
    { -640.0f, 0.0f, 512.0f },
    { 640.0f, 0.0f, 512.0f },
    { 775.0f, 0.0f, 375.0f },
    { 775.0f, 0.0f, -375.0f },
    { 640.0f, 0.0f, -512.0f },
    { -640.0f, 0.0f, -512.0f },
};
const s32 lbl_1_rodata_32C[3] = { 6, 6, 8 };
/* The intro camera: start position, start target, end position, end target. */
const HuVecF lbl_1_rodata_338[4] = {
    { 0.0f, 836.0f, 1290.0f },
    { 0.0f, 75.0f, 0.0f },
    { 0.0f, 1830.0f, 2380.0f },
    { 0.0f, 167.0f, -122.0f },
};

HuVecF *lbl_1_data_74[3] = { (HuVecF *)lbl_1_rodata_14C, (HuVecF *)lbl_1_rodata_1DC, (HuVecF *)lbl_1_rodata_26C };

void ObjectSetup(void)
{
    OSReport(lbl_1_data_28);
    memset(&lbl_1_bss_0, 0, sizeof(M747_WORK));
    lbl_1_bss_0.objman = MgActorObjectSetup();
    fn_1_100();
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_100(void)
{
    M747_GAME *game = fn_1_40F4(sizeof(M747_GAME));

    if (game) {
        game = fn_1_434(game);
    }
}

void fn_1_144(s16 mode, s16 time)
{
    MgSeqModeNext();
}

void fn_1_164(s16 mode, s16 time) { }

void fn_1_168(s16 mode, s16 time) { }

void fn_1_16C(s16 mode, s16 time) { }

void fn_1_170(s16 mode, s16 time) { }

void fn_1_174(s16 mode, s16 time) { }

void fn_1_178(s16 mode, s16 time) { }

void fn_1_17C(s16 mode, s16 time) { }

void fn_1_180(s16 mode, s16 time)
{
    s32 i;
    s32 j;
    s32 k;
    M747_COLMAN *colman;

    for (i = 0; i < 7; i++) {
        fn_1_C388(lbl_1_bss_0.ball[i], 1);
    }
    for (j = 0; j < 2; j++) {
        fn_1_8248(lbl_1_bss_0.player[j], 1);
    }
    for (k = 0; k < 3; k++) {
        fn_1_7978(lbl_1_bss_0.wall[k], 1);
    }
    colman = lbl_1_bss_0.colman;
    if (colman) {
        fn_1_4154(colman);
    }
    fn_1_518(lbl_1_bss_0.game, 1);
    fn_1_46D8();
    GMesClose();
    HuAudAllStop();
}

M747_BASE *fn_1_288(M747_BASE *this, s16 prio, u16 mdlNum, u16 mtnNum)
{
    s32 i;

    this->vtbl = (M747_VTBL *)lbl_1_data_F0;
    this->prio = prio;
    this->mdlNum = mdlNum;
    this->mtnNum = mtnNum;
    this->obj = omAddObjEx(lbl_1_bss_0.objman, prio, mdlNum, mtnNum, -1, fn_1_3EC);
    this->obj->work[0] = (u32)this;
    for (i = 0; i < mdlNum; i++) {
        this->obj->mdlId[i] = -1;
    }
    return this;
}

M747_BASE *fn_1_340(M747_BASE *this, s16 del)
{
    s32 i;

    if (this) {
        this->vtbl = (M747_VTBL *)lbl_1_data_F0;
        for (i = 0; i < this->mdlNum; i++) {
            Hu3DModelKill(this->obj->mdlId[i]);
        }
        if (this->obj) {
            omDelObjEx(lbl_1_bss_0.objman, this->obj);
        }
        if (del > 0) {
            fn_1_4154(this);
        }
    }
    return this;
}

void fn_1_3EC(OMOBJ *obj)
{
    M747_BASE *this = (M747_BASE *)obj->work[0];

    ((void (*)(M747_BASE *))this->vtbl->func[0])(this);
}

M747_GAME *fn_1_434(M747_GAME *this)
{
    s32 i;

    this->base.vtbl = (M747_VTBL *)lbl_1_data_F0;
    this->base.prio = 0x67;
    this->base.mdlNum = 9;
    this->base.mtnNum = 3;
    this->base.obj = omAddObjEx(lbl_1_bss_0.objman, 0x67, 9, 3, -1, fn_1_3EC);
    this->base.obj->work[0] = (u32)this;
    for (i = 0; i < 9; i++) {
        this->base.obj->mdlId[i] = -1;
    }
    this->base.vtbl = &lbl_1_data_E4;
    memset(&this->bgmNo, 0, 0x118);
    lbl_1_bss_0.game = this;
    fn_1_604(this);
    return this;
}

M747_GAME *fn_1_518(M747_GAME *this, s16 del)
{
    s32 i;
    s32 j;

    if (this) {
        this->base.vtbl = &lbl_1_data_E4;
        for (i = 0; i < 15; i++) {
            Hu3DModelKill(this->spot[i].mdlId);
        }
        if (this) {
            this->base.vtbl = (M747_VTBL *)lbl_1_data_F0;
            for (j = 0; j < this->base.mdlNum; j++) {
                Hu3DModelKill(this->base.obj->mdlId[j]);
            }
            if (this->base.obj) {
                omDelObjEx(lbl_1_bss_0.objman, this->base.obj);
            }
        }
        if (del > 0) {
            fn_1_4154(this);
        }
    }
    return this;
}

static inline void M747_PlayerComOn(M747_PLAYER *player)
{
    player->b.comF = TRUE;
}

static inline void M747_PlayerComDifSet(M747_PLAYER *player, s16 comDif)
{
    player->b.comDif = comDif;
}

void fn_1_604(M747_GAME *this)
{
    HuVecF pos;
    HuVecF up;
    HuVecF target;
    s16 mdlId;
    s32 i;
    s32 grpNo;
    s32 no;
    s32 m;
    s32 k;
    M747_COLMAN *colman;
    M747_WALL *wall;
    M747_PLAYER *player;
    M747_BALL *ball;

    this->bgmNo = -1;
    this->winner = -1;
    fn_1_41E0();
    Hu3DLighInit();
    pos.x = 0.0f;
    pos.y = 15000.0f;
    pos.z = 0.0f;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = -0.1f;
    Hu3DShadowCreate(8.5f, 5000.0f, 18000.0f);
    Hu3DShadowPosSet(&pos, &up, &target);
    fn_1_11F4(this);
    fn_1_1458(this);
    fn_1_154C(this);
    Hu3DModelLightInfoSet(this->base.obj->mdlId[4], 1);
    Hu3DModelTPLvlSet(this->base.obj->mdlId[0], 0.0f);
    Hu3DModelTPLvlSet(this->base.obj->mdlId[1], 0.0f);
    MgActorColMapMaskSet(0, 2);
    MgActorColMapMaskSet(1, 1);
    colman = fn_1_40F4(0x7C);
    if (colman) {
        colman = fn_1_73E4(colman);
    }
    lbl_1_bss_0.colman = colman;
    for (i = 0; i < 3; i++) {
        wall = fn_1_40F4(sizeof(M747_WALL));
        if (wall) {
            wall = fn_1_793C(wall);
        }
        lbl_1_bss_0.wall[i] = wall;
        fn_1_79C4(lbl_1_bss_0.wall[i], lbl_1_data_74[i], lbl_1_rodata_32C[i]);
    }
    for (no = 0; no < 4; no++) {
        grpNo = GwPlayerConf[no].grpNo;
        if (grpNo >= 0 && grpNo < 2 && !lbl_1_bss_0.player[grpNo]) {
            player = fn_1_40F4(sizeof(M747_PLAYER));
            if (player) {
                player = fn_1_8124(player, no, grpNo);
            }
            lbl_1_bss_0.player[grpNo] = player;
            if (GwPlayerConf[no].type != 0) {
                M747_PlayerComOn(lbl_1_bss_0.player[grpNo]);
                M747_PlayerComDifSet(lbl_1_bss_0.player[grpNo], GwPlayerConf[no].comDif);
            }
        }
    }
    {
        s16 ballMdl[1] = { 0 };

        ballMdl[0] = this->base.obj->mdlId[6];
        {
            HuVecF ballPos[8] = {
                { 0.0f, 0.0f, 0.0f },
                { -200.0f, 0.0f, -300.0f },
                { -200.0f, 0.0f, 300.0f },
                { -550.0f, 0.0f, -150.0f },
                { 200.0f, 0.0f, -300.0f },
                { 200.0f, 0.0f, 300.0f },
                { 550.0f, 0.0f, 150.0f },
                { -200.0f, 0.0f, 150.0f },
            };

            for (k = 0; k < 8; k++) {
                ball = fn_1_40F4(sizeof(M747_BALL));
                if (ball) {
                    ball = fn_1_C238(ball, k, ballMdl, &ballPos[k]);
                }
                lbl_1_bss_0.ball[k] = ball;
            }
            {
                char *objName[15] = { "c01", "c02", "c03", "c04", "c05", "c06", "c07", "c08", "c09", "c10", "c11", "c12", "c13", "c14", "c15" };
                Mtx mtx;

                for (m = 0; m < 15; m++) {
                    mdlId = Hu3DModelLink(this->base.obj->mdlId[7]);
                    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
                    Hu3DModelLayerSet(mdlId, 3);
                    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
                    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
                    Hu3DModelShadowSet(mdlId);
                    Hu3DModelCameraSet(mdlId, 1);
                    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
                    Hu3DModelObjMtxGet(this->base.obj->mdlId[8], objName[m], mtx);
                    Hu3DModelMtxSet(mdlId, &mtx);
                    this->spot[m].mdlId = mdlId;
                    this->spot[m].showF = FALSE;
                    this->spot[m].time = frandf();
                }
            }
        }
    }
    this->startF = TRUE;
}

static inline HuVecF M747_BallPosGet(M747_BALL *ball)
{
    return ball->a.pos;
}

static inline HuVecF M747_BallVelGet(M747_BALL *ball)
{
    return ball->a.vel;
}

static inline void M747_VecCopy(HuVecF *dst, HuVecF *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline void M747_VecSet(HuVecF *dst, HuVecF src)
{
    dst->x = src.x;
    dst->y = src.y;
    dst->z = src.z;
}

static inline s32 M747_PlayerNoGet(M747_PLAYER *player)
{
    return player->a.playerNo;
}

static inline s32 M747_PlayerCharNoGet(M747_PLAYER *player)
{
    return player->a.charNo;
}

static inline void M747_WinBonusSet(s32 playerNo)
{
    if (!_CheckFlag(0x10010)) {
        GwPlayer[playerNo].unk32 = 10;
    }
}

/* Per-frame update of the game: the sequence modes, then every object. */
void fn_1_B60(M747_GAME *this)
{
    HuVecF ballPos;
    HuVecF vec;
    HuVecF tmp;
    HuVecF vel;
    HuVecF pos;
    s16 winList[4];
    s32 i;
    s32 k;
    s32 l;
    s32 left;
    s32 right;
    s32 winner;
    M747_PLAYER *player;
    s32 j;
    s32 leftNum;
    s32 rightNum;
    s32 frame;
    s32 frame2;

    switch (MgSeqModeGet()) {
        case 2:
            switch (this->state) {
                case 0:
                    MgSeqModeChangeOff();
                    this->seNo = HuAudFXPlay(0x669);
                    this->state++;
                    break;
                case 1:
                    if (this->introF) {
                        this->state = 0;
                        HuAudFXStop(this->seNo);
                        MgSeqModeNext();
                    }
                    break;
            }
            break;
        case 3:
            if (this->bgmNo == -1 && MgSeqFrameNoGet() == 4) {
                this->bgmNo = HuAudBGMPlay(0x35);
            }
            break;
        case 5:
            leftNum = 0;
            rightNum = 0;
            for (l = 0; l < 7; l++) {
                tmp = M747_BallPosGet(lbl_1_bss_0.ball[l]);
                M747_VecCopy(&ballPos, &tmp);
                if (ballPos.x < -0.0001f) {
                    leftNum++;
                }
                else if (ballPos.x > 0.0001f) {
                    rightNum++;
                }
            }
            if (leftNum != 3 || rightNum != 3) {
                this->decideF = TRUE;
            }
            else {
                this->decideF = FALSE;
            }
            break;
        case 6:
            if (this->bgmNo != -1 && (GMesStatGet(MgSeqTimerGMesIDGet()) & 0x10)) {
                HuAudSStreamFadeOut(this->bgmNo, 1000);
                this->bgmNo = -1;
            }
            switch (this->state) {
                case 0:
                    if (this->decideF) {
                        this->state++;
                    }
                    else {
                        this->state = 100;
                    }
                    break;
                case 1:
                    for (i = 0; i < 7; i++) {
                        vel = M747_BallVelGet(lbl_1_bss_0.ball[i]);
                        M747_VecCopy(&vec, &vel);
                        if (PSVECMag(&vec) > 0.0f) {
                            break;
                        }
                    }
                    if (i == 7) {
                        left = 0;
                        right = 0;
                        for (i = 0; i < 7; i++) {
                            pos = M747_BallPosGet(lbl_1_bss_0.ball[i]);
                            M747_VecCopy(&vec, &pos);
                            if (vec.x < -0.0001f) {
                                left++;
                            }
                            else if (vec.x > 0.0001f) {
                                right++;
                            }
                        }
                        if (left < right) {
                            winner = 0;
                        }
                        else if (left > right) {
                            winner = 1;
                        }
                        else {
                            winner = frand() & 1;
                        }
                        for (i = 0; i < 4; i++) {
                            if (winner == i) {
                                player = lbl_1_bss_0.player[i];
                                winList[i] = M747_PlayerCharNoGet(player);
                                M747_WinBonusSet(M747_PlayerNoGet(player));
                            }
                            else {
                                winList[i] = -1;
                            }
                        }
                        MgSeqWinSet(winList[0], winList[1], winList[2], winList[3]);
                        this->winner = winner;
                        this->state = 255;
                    }
                    break;
                case 100:
                    MgSeqWinSet(-1, -1, -1, -1);
                    this->state = 255;
                    break;
            }
            break;
        case 7:
            frame = MgSeqFrameNoGet();
            if (frame == 0) {
                this->state = 0;
            }
            switch (this->state) {
                case 0:
                    if (frame >= 60) {
                        MgSeqModeNext();
                        this->state++;
                    }
                    break;
            }
            break;
        case 8:
            frame2 = MgSeqFrameNoGet();
            if (frame2 == 0) {
                if (this->winner != -1) {
                    s32 netMdl[2] = { 2, 3 };

                    Hu3DModelAttrReset(this->base.obj->mdlId[netMdl[this->winner]], HU3D_MOTATTR_PAUSE);
                    {
                        s32 flagMdl[2] = { 0, 1 };

                        Hu3DModelAttrReset(this->base.obj->mdlId[flagMdl[this->winner]], HU3D_MOTATTR_PAUSE);
                        {
                            s32 seNo[2] = { 0x668, 0x667 };

                            HuAudFXPlay(seNo[this->winner]);
                        }
                    }
                }
                else {
                    Hu3DModelAttrReset(this->base.obj->mdlId[2], HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrReset(this->base.obj->mdlId[3], HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrReset(this->base.obj->mdlId[0], HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrReset(this->base.obj->mdlId[1], HU3D_MOTATTR_PAUSE);
                    HuAudFXPlay(0x667);
                    HuAudFXPlay(0x668);
                }
                this->seNo = HuAudFXPlay(0x669);
            }
            break;
        case 9:
            if (MgSeqFrameNoGet() == 0) {
                HuAudFXStop(this->seNo);
            }
            break;
    }
    MgActorExec();
    for (j = 0; j < 3; j++) {
        fn_1_7BE8(lbl_1_bss_0.wall[j]);
    }
    fn_1_74A4(lbl_1_bss_0.colman);
    fn_1_15D0(this);
    for (k = 0; k < 8; k++) {
        if (lbl_1_bss_0.ball[k]) {
            fn_1_C7F8(lbl_1_bss_0.ball[k]);
        }
    }
}

M747_VTBL lbl_1_data_E4 = { NULL, NULL, { fn_1_B60 } };
u32 lbl_1_data_F0[4] = { 0, 0, 0, 0 };
float lbl_1_data_100[2] = { 980.665f, 0.0f };

/* Loads the stage models. */
void fn_1_11F4(M747_GAME *this)
{
    s32 i;
    s32 j;

    for (i = 0; i < 9; i++) {
        this->base.obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_10[i].dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
        if (lbl_1_rodata_10[i].layer != -1) {
            Hu3DModelLayerSet(this->base.obj->mdlId[i], lbl_1_rodata_10[i].layer);
        }
        if (lbl_1_rodata_10[i].shadowMapF) {
            if (lbl_1_rodata_10[i].objList == 0) {
                Hu3DModelShadowMapSet(this->base.obj->mdlId[i]);
            }
            else {
                for (j = 0; lbl_1_rodata_10[i].objList[j] != 0; j++) {
                    Hu3DModelShadowMapObjSet(this->base.obj->mdlId[i], lbl_1_rodata_10[i].objList[j]);
                }
            }
        }
        if (lbl_1_rodata_10[i].shadowF) {
            Hu3DModelShadowSet(this->base.obj->mdlId[i]);
        }
        if (lbl_1_rodata_10[i].attr) {
            Hu3DModelAttrSet(this->base.obj->mdlId[i], lbl_1_rodata_10[i].attr);
        }
        if (i == 0) {
            omSetTra(this->base.obj, lbl_1_rodata_10[i].pos.x, lbl_1_rodata_10[i].pos.y, lbl_1_rodata_10[i].pos.z);
        }
        else {
            Hu3DModelPosSetV(this->base.obj->mdlId[i], (HuVecF *)&lbl_1_rodata_10[i].pos);
        }
    }
}

/* Loads the stage motions. */
void fn_1_1458(M747_GAME *this)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        this->base.obj->mtnId[i] = Hu3DJointMotion(this->base.obj->mdlId[lbl_1_rodata_130[i].mdlNo], HuDataSelHeapReadNum(lbl_1_rodata_130[i].dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
        if (lbl_1_rodata_130[i].setF) {
            Hu3DMotionSet(this->base.obj->mdlId[lbl_1_rodata_130[i].mdlNo], this->base.obj->mtnId[i]);
        }
    }
}

/* Gives the two court halves to the actor collision map. */
void fn_1_154C(M747_GAME *this)
{
    s16 colMdl[2];
    s32 i;

    for (i = 0; i < 2; i++) {
        colMdl[i] = this->base.obj->mdlId[lbl_1_rodata_148[i]];
    }
    MgActorColMapInit(colMdl, 2, 12);
}

/* Moves the intro camera and the spectators. */
void fn_1_15D0(M747_GAME *this)
{
    HuVecF camPos;
    HuVecF camTarget;
    HuVecF tmp1;
    HuVecF tmp2;
    s32 l;
    s32 frame;
    s32 k;
    const HuVecF *camTbl;
    s32 j;
    s32 i;
    s32 row;
    s32 frame2;
    s32 frame3;

    if (!this->startF) {
        return;
    }
    switch (MgSeqModeGet()) {
        case 2:
            frame = MgSeqFrameNoGet();
            switch (this->camState) {
                case 0:
                    if (frame >= 210) {
                        this->camState++;
                    }
                    break;
                case 1:
                    camTbl = lbl_1_rodata_338;
                    frame -= 210;
                    tmp1 = fn_1_1D84(camTbl[0], camTbl[2], frame, 60);
                    M747_VecCopy(&camPos, &tmp1);
                    tmp2 = fn_1_1D84(camTbl[1], camTbl[3], frame, 60);
                    M747_VecCopy(&camTarget, &tmp2);
                    fn_1_5758(camPos, camTarget, 0);
                    if (frame >= 60) {
                        this->camState++;
                    }
                    break;
                case 2:
                    frame -= 270;
                    if (frame >= 30) {
                        this->introF = TRUE;
                        this->camState++;
                    }
                    break;
            }
            for (i = 0; i < 15; i++) {
                if (!this->spot[i].showF) {
                    if ((this->spot[i].time -= 1.0f / 60.0f) < 0.0f) {
                        this->spot[i].showF = TRUE;
                        Hu3DModelAttrReset(this->spot[i].mdlId, HU3D_MOTATTR_PAUSE);
                    }
                }
            }
            break;
        case 7:
            frame2 = MgSeqFrameNoGet();
            if (frame2 == 0) {
                float wait[3][16] = {
            { 0.10000001f, 0.10000001f, 0.25f, 0.3f, 0.20000002f, 0.15f, 0.050000004f, 0.0f, 0.050000004f, 0.15f, 0.20000002f, 0.3f, 0.40000004f, 0.35000002f, 0.25f, 0.1f },
            { 0.40000004f, 0.20000002f, 0.050000004f, 0.0f, 0.10000001f, 0.15f, 0.25f, 0.3f, 0.35000002f, 0.45000002f, 0.5f, 0.6f, 0.70000005f, 0.65000004f, 0.55f, 0.1f },
            { 0.3f, 0.5f, 0.65000004f, 0.70000005f, 0.6f, 0.55f, 0.45000002f, 0.40000004f, 0.35000002f, 0.25f, 0.20000002f, 0.10000001f, 0.0f, 0.050000004f, 0.15f, 0.1f },
                };

                row = this->winner + 1;
                for (j = 0; j < 15; j++) {
                    Hu3DModelAttrReset(this->spot[j].mdlId, HU3D_MOTATTR_LOOP);
                    this->spot[j].mode = 0;
                    this->spot[j].wait = wait[row][j];
                    this->spot[j].time = wait[row][15];
                }
            }
            else {
                for (k = 0; k < 15; k++) {
                    if (this->spot[k].showF && Hu3DMotionEndCheck(this->spot[k].mdlId)) {
                        if (this->winner != -1) {
                            Hu3DMotionShiftSet(this->spot[k].mdlId, this->base.obj->mtnId[0], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
                        }
                        else {
                            Hu3DMotionShiftSet(this->spot[k].mdlId, this->base.obj->mtnId[2], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
                            this->spot[k].mode = 100;
                        }
                        this->spot[k].showF = FALSE;
                    }
                }
            }
            break;
        case 8:
        case 9:
            frame3 = MgSeqFrameNoGet();
            for (l = 0; l < 15; l++) {
                switch (this->spot[l].mode) {
                    case 0:
                        if ((this->spot[l].wait -= 1.0f / 60.0f) >= 0.0f) {
                            break;
                        }
                        Hu3DMotionShiftSet(this->spot[l].mdlId, this->base.obj->mtnId[1], 0.0f, 5.0f, HU3D_MOTATTR_NONE);
                        Hu3DModelAttrReset(this->spot[l].mdlId, HU3D_MOTATTR_LOOP);
                        this->spot[l].mode++;
                        break;
                    case 1:
                        if (Hu3DMotionEndCheck(this->spot[l].mdlId)) {
                            Hu3DMotionShiftSet(this->spot[l].mdlId, this->base.obj->mtnId[0], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
                            this->spot[l].wait = this->spot[l].time;
                            this->spot[l].mode = 0;
                        }
                        break;
                }
            }
            break;
    }
}

/* Math and sound helpers shared by the m747 classes. */

float fn_1_1B68(float start, float end, s32 time, s32 maxTime)
{
    return start + (time * (end - start)) / maxTime;
}

float fn_1_1BCC(float start, float end, s32 time, s32 maxTime)
{
    return start + ((end - start) * (((time + 1) * time) >> 1)) / (((maxTime + 1) * maxTime) >> 1);
}

float fn_1_1C48(float start, float end, s32 time, s32 maxTime)
{
    return start + ((end - start) * ((time * ((maxTime * 2 - time) + 1)) >> 1)) / (((maxTime + 1) * maxTime) >> 1);
}

float fn_1_1CCC(float start, float mid, float end, float t)
{
    return end * (t * t) + (start * ((1.0f - t) * (1.0f - t)) + mid * ((2.0f * (1.0f - t)) * t));
}

float fn_1_1D30(float pos, float *speed)
{
    float old = *speed;

    *speed = *speed - lbl_1_bss_40[0];
    old = 0.5f * (old + *speed);
    return pos + old;
}

static inline float M747_Lerp(float start, float end, s32 time, s32 maxTime)
{
    return start + (time * (end - start)) / maxTime;
}

HuVecF fn_1_1D84(HuVecF start, HuVecF end, s32 time, s32 maxTime)
{
    HuVecF out;

    out.x = M747_Lerp(start.x, end.x, time, maxTime);
    out.y = M747_Lerp(start.y, end.y, time, maxTime);
    out.z = M747_Lerp(start.z, end.z, time, maxTime);
    return out;
}

static inline float M747_LerpIn(float start, float end, s32 time, s32 maxTime)
{
    return start + ((end - start) * (((time + 1) * time) >> 1)) / (((maxTime + 1) * maxTime) >> 1);
}

HuVecF fn_1_1FA0(HuVecF start, HuVecF end, s32 time, s32 maxTime)
{
    HuVecF out;

    out.x = M747_LerpIn(start.x, end.x, time, maxTime);
    out.y = M747_LerpIn(start.y, end.y, time, maxTime);
    out.z = M747_LerpIn(start.z, end.z, time, maxTime);
    return out;
}

static inline float M747_LerpOut(float start, float end, s32 time, s32 maxTime)
{
    return start + ((end - start) * ((time * ((maxTime * 2 - time) + 1)) >> 1)) / (((maxTime + 1) * maxTime) >> 1);
}

HuVecF fn_1_2204(HuVecF start, HuVecF end, s32 time, s32 maxTime)
{
    HuVecF out;

    out.x = M747_LerpOut(start.x, end.x, time, maxTime);
    out.y = M747_LerpOut(start.y, end.y, time, maxTime);
    out.z = M747_LerpOut(start.z, end.z, time, maxTime);
    return out;
}

static inline float M747_Bezier(float start, float mid, float end, float t)
{
    return end * (t * t) + (start * ((1.0f - t) * (1.0f - t)) + mid * ((2.0f * (1.0f - t)) * t));
}

HuVecF fn_1_2480(HuVecF start, HuVecF mid, HuVecF end, float t)
{
    HuVecF out;

    out.x = M747_Bezier(start.x, mid.x, end.x, t);
    out.y = M747_Bezier(start.y, mid.y, end.y, t);
    out.z = M747_Bezier(start.z, mid.z, end.z, t);
    return out;
}

void fn_1_26F4(HuVecF *in, HuVecF *out)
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

void fn_1_28A4(float *angle)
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

void fn_1_2944(HuVecF *angle)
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

float fn_1_2B1C(float x, float z)
{
    return sqrtf(x * x + z * z);
}

static inline float M747_Len2D(float x, float z)
{
    return sqrtf(x * x + z * z);
}

void fn_1_2C50(float *x, float *z, float max)
{
    float fx;
    float fz;
    float len;

    fz = *z;
    fx = *x;
    len = M747_Len2D(fx, fz);

    if (len > max) {
        *x = max * (*x / len);
        *z = max * (*z / len);
    }
}

void fn_1_2DF8(s32 *x, s32 *z, float max)
{
    float fx;
    float fz;
    float len;

    fz = *z;
    fx = *x;
    len = M747_Len2D(fx, fz);

    if (len > max) {
        *x = max * (*x / len);
        *z = max * (*z / len);
    }
}

void fn_1_3048(float *x, float *z, float max, float speed)
{
    float fx;
    float fz;
    float len;
    float clamp;

    fz = *z;
    fx = *x;
    len = M747_Len2D(fx, fz);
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
void fn_1_3224(HuVecF *pos, s32 cameraBit)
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

/* Plays a sound panned by where pos sits left or right of the camera, and louder the lower it
   shows on screen (from volMin at the top to volMax at the bottom). */
void fn_1_34BC(s32 seNo, HuVecF pos, float volMin, float volMax, float panMin, float panMax, s32 cameraBit)
{
    Mtx mtx;
    HuVecF camPos;
    HuVecF camUp;
    HuVecF camTarget;
    HuVecF dir;
    HuVecF side;
    float pan;
    float vol = volMax - volMin;
    float scale;
    float len;

    Hu3DCameraPosGet(cameraBit, &camPos, &camUp, &camTarget);
    camTarget.y = camPos.y;
    PSVECSubtract(&pos, &camPos, &dir);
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
    if (pan < panMin) {
        pan = panMin;
    }
    else if (pan > panMax) {
        pan = panMax;
    }
    Hu3D3Dto2D(&pos, cameraBit, &side);
    if (side.y < 0.0f) {
        side.y = 0.0f;
    }
    else if (side.y > 480.0f) {
        side.y = 480.0f;
    }
    vol = volMin + (side.y / 480.0f) * vol;
    HuAudFXPlayVolPan(seNo, vol, pan);
}

/* Plays a sound at a set volume, panned like fn_1_34BC. */
void fn_1_3850(s32 seNo, HuVecF pos, s32 vol, float panMin, float panMax, s32 cameraBit)
{
    Mtx mtx;
    HuVecF camPos;
    HuVecF camUp;
    HuVecF camTarget;
    HuVecF dir;
    HuVecF side;
    float pan;
    float scale;
    float len;

    Hu3DCameraPosGet(cameraBit, &camPos, &camUp, &camTarget);
    camTarget.y = camPos.y;
    PSVECSubtract(&pos, &camPos, &dir);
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
    if (pan < panMin) {
        pan = panMin;
    }
    else if (pan > panMax) {
        pan = panMax;
    }
    HuAudFXPlayVolPan(seNo, vol, pan);
}

/* Re-pans and re-sets the volume of a playing sound the same way as fn_1_34BC. */
void fn_1_3B24(s32 seNo, HuVecF pos, float volMin, float volMax, float panMin, float panMax, s32 cameraBit)
{
    Mtx mtx;
    HuVecF camPos;
    HuVecF camUp;
    HuVecF camTarget;
    HuVecF dir;
    HuVecF side;
    float pan;
    float vol = volMax - volMin;
    float scale;
    float len;

    Hu3DCameraPosGet(cameraBit, &camPos, &camUp, &camTarget);
    camTarget.y = camPos.y;
    PSVECSubtract(&pos, &camPos, &dir);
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
    if (pan < panMin) {
        pan = panMin;
    }
    else if (pan > panMax) {
        pan = panMax;
    }
    Hu3D3Dto2D(&pos, cameraBit, &side);
    if (side.y < 0.0f) {
        side.y = 0.0f;
    }
    else if (side.y > 480.0f) {
        side.y = 480.0f;
    }
    vol = volMin + (side.y / 480.0f) * vol;
    HuAudFXPanning(seNo, pan);
    HuAudFXVolSet(seNo, vol);
}

/* Returns how far pos lies in front of the camera (cameraBit), on the ground plane. */
float fn_1_3EC8(HuVecF pos, s32 cameraBit)
{
    Mtx mtx;
    HuVecF camPos;
    HuVecF camUp;
    HuVecF camTarget;
    HuVecF dir;
    HuVecF side;
    float scale;
    float len;

    Hu3DCameraPosGet(cameraBit, &camPos, &camUp, &camTarget);
    camTarget.y = camPos.y;
    PSVECSubtract(&pos, &camPos, &dir);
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
    PSMTXMultVecSR(mtx, &dir, &side);
    return side.z;
}

/* operator new */
void *fn_1_40F4(u32 size)
{
    return HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
}

/* operator new[] */
void *fn_1_4124(u32 size)
{
    return HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
}

/* operator delete */
void fn_1_4154(void *p)
{
    HuMemDirectFree(p);
}

/* operator delete[] */
void fn_1_417C(void *p)
{
    HuMemDirectFree(p);
}

/* Static initializer: gravity per frame squared. */
void fn_1_41A4(void)
{
    lbl_1_bss_40[0] = (1.0f / 60.0f) * ((1.0f / 60.0f) * lbl_1_data_100[0]);
}

__declspec(section ".ctors") static void (*const lbl_1_ctors_0)(void) = fn_1_41A4;
