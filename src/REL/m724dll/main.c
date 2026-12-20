#include "REL/m724dll.h"

/* The game object, the base class and the stage. One player plays alone against a team
   of three; the stage has smoking chimneys and lights. */

MGSEQ_PARAM lbl_1_data_0 = { 0, 2, fn_1_1C8, fn_1_1E8, fn_1_1EC, fn_1_1F0, fn_1_1F4, fn_1_1F8, fn_1_1FC, fn_1_200, fn_1_204 };
char lbl_1_data_28[] = "******* Sequence Manager Example ObjectSetup *********\n";
char lbl_1_data_60[] = "mg724-stage";
char lbl_1_data_6C[] = "mg724-mini";
char *lbl_1_data_78[] = { lbl_1_data_60, lbl_1_data_6C, NULL };
char lbl_1_data_84[] = "mg724-null-lighta";
char lbl_1_data_96[] = "mg724-null-lightb";
char lbl_1_data_A8[] = "mg724-null-lghtc";
char lbl_1_data_B9[] = "mg724-null-kemuA1";
char lbl_1_data_CB[] = "mg724-null-kemuA2";
char lbl_1_data_DD[] = "mg724-null-kemuA3";
char lbl_1_data_EF[] = "mg724-null-kemuB1";
char lbl_1_data_101[] = "mg724-null-kemuB2";

M724_WORK lbl_1_bss_0;

const double lbl_1_rodata_0[2] = { 0.5, 3.0 };

/* The stage models: data number, model to link (-1 loads it), layer, shadow flags, attributes,
   position, rotation and the objects that take the shadow map. */
const M724_STAGEMDL lbl_1_rodata_18[19] = {
    { 0x660000, -1, -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x660001, -1, 2, 1, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, lbl_1_data_78 },
    { 0x660004, -1, -1, 0, 0, { 0, 0 }, 0x1, { -100.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x660005, -1, -1, 0, 0, { 0, 0 }, 0x1, { 100.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x66000F, -1, 2, 0, 1, { 0, 0 }, 0x40000003, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x660002, -1, 2, 0, 0, { 0, 0 }, 0x40000002, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x660003, -1, 2, 0, 0, { 0, 0 }, 0x40000002, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x660006, -1, 2, 1, 0, { 0, 0 }, 0x0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x660007, -1, 2, 0, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0, 8, 2, 0, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0, 8, 2, 0, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x660008, -1, 3, 0, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0, 11, 3, 0, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0, 11, 3, 0, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x660009, -1, 3, 0, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x66000A, -1, 3, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x66000B, -1, 3, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0, 16, 3, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x66000C, -1, -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
};
/* The wall outline of the room: eight segments. */
const HuVecF lbl_1_rodata_3A8[16] = {
    { -460.0f, 0.0f, -545.0f },
    { -640.0f, 0.0f, -360.0f },
    { -640.0f, 0.0f, 360.0f },
    { -460.0f, 0.0f, 515.0f },
    { 460.0f, 0.0f, 515.0f },
    { 640.0f, 0.0f, 360.0f },
    { 640.0f, 0.0f, -360.0f },
    { 460.0f, 0.0f, -545.0f },
    { -640.0f, 0.0f, -360.0f },
    { -640.0f, 0.0f, 360.0f },
    { -460.0f, 0.0f, 515.0f },
    { 460.0f, 0.0f, 515.0f },
    { 640.0f, 0.0f, 360.0f },
    { 640.0f, 0.0f, -360.0f },
    { 460.0f, 0.0f, -545.0f },
    { -460.0f, 0.0f, -545.0f },
};
/* Not used: two camera eye and target pairs. */
const HuVecF lbl_1_rodata_468[4] = {
    { 0.0f, 2019.0f, 922.0f },
    { 0.0f, -175.0f, 70.0f },
    { -55.0f, 807.0f, 1059.0f },
    { 2075.0f, 650.0f, 70.0f },
};

void ObjectSetup(void)
{
    OSReport(lbl_1_data_28);
    memset(&lbl_1_bss_0, 0, sizeof(M724_WORK));
    lbl_1_bss_0.objman = MgActorObjectSetup();
    fn_1_178();
    lbl_1_bss_0.timer = NULL;
    lbl_1_bss_0.timer = MgTimerCreate(0);
    MgTimerParamSet(lbl_1_bss_0.timer, 1800, 0, 0);
    MgTimerPosSet(lbl_1_bss_0.timer, 524.0f, 61.0f);
    MgSeqCreate(&lbl_1_data_0);
    MgSeqModeHookAdd(4, fn_1_310);
}

void fn_1_178(void)
{
    M724_GAME *game = fn_1_3C5C(sizeof(M724_GAME));

    if (game) {
        game = fn_1_518(game);
    }
    lbl_1_bss_0.game = game;
}

void fn_1_1C8(s16 mode, s16 time)
{
    MgSeqModeNext();
}

void fn_1_1E8(s16 mode, s16 time) { }

void fn_1_1EC(s16 mode, s16 time) { }

void fn_1_1F0(s16 mode, s16 time) { }

void fn_1_1F4(s16 mode, s16 time) { }

void fn_1_1F8(s16 mode, s16 time) { }

void fn_1_1FC(s16 mode, s16 time) { }

void fn_1_200(s16 mode, s16 time) { }

void fn_1_204(s16 mode, s16 time)
{
    s32 i;
    M724_COLMAN *colman;

    fn_1_7C5C(lbl_1_bss_0.solo, 1);
    for (i = 0; i < 3; i++) {
        fn_1_A448(lbl_1_bss_0.team[i], 1);
    }
    fn_1_E3C4(lbl_1_bss_0.box[0], 1);
    fn_1_F9F4(lbl_1_bss_0.box[1], 1);
    fn_1_749C(lbl_1_bss_0.wall, 1);
    colman = lbl_1_bss_0.colman;
    if (colman) {
        fn_1_3CBC(colman);
    }
    fn_1_5FC(lbl_1_bss_0.game, 1);
    fn_1_40A8();
    if (lbl_1_bss_0.timer) {
        MgTimerKill(lbl_1_bss_0.timer);
    }
    GMesClose();
    HuAudAllStop();
}

void fn_1_310(s16 mode, s16 time)
{
    s32 frame = MgSeqFrameNoGet();

    if (frame == 0 && lbl_1_bss_0.timer) {
        MgTimerModeOnSet(lbl_1_bss_0.timer, 1);
    }
}

u32 lbl_1_data_148[4] = { 0, 0, 0, 0 };

M724_BASE *fn_1_36C(M724_BASE *this, s16 prio, u16 mdlNum, u16 mtnNum)
{
    s32 i;

    this->vtbl = (M724_VTBL *)lbl_1_data_148;
    this->prio = prio;
    this->mdlNum = mdlNum;
    this->mtnNum = mtnNum;
    this->obj = omAddObjEx(lbl_1_bss_0.objman, prio, mdlNum, mtnNum, -1, fn_1_4D0);
    this->obj->work[0] = (u32)this;
    for (i = 0; i < mdlNum; i++) {
        this->obj->mdlId[i] = -1;
    }
    return this;
}

M724_BASE *fn_1_424(M724_BASE *this, s16 del)
{
    s32 i;

    if (this) {
        this->vtbl = (M724_VTBL *)lbl_1_data_148;
        for (i = 0; i < this->mdlNum; i++) {
            Hu3DModelKill(this->obj->mdlId[i]);
        }
        if (this->obj) {
            omDelObjEx(lbl_1_bss_0.objman, this->obj);
        }
        if (del > 0) {
            fn_1_3CBC(this);
        }
    }
    return this;
}

void fn_1_4D0(OMOBJ *obj)
{
    M724_BASE *this = (M724_BASE *)obj->work[0];

    ((void (*)(M724_BASE *))this->vtbl->func[0])(this);
}

M724_VTBL lbl_1_data_13C = { NULL, NULL, { fn_1_E9C } };

M724_GAME *fn_1_518(M724_GAME *this)
{
    s32 i;

    this->base.vtbl = (M724_VTBL *)lbl_1_data_148;
    this->base.prio = 0x66;
    this->base.mdlNum = 19;
    this->base.mtnNum = 3;
    this->base.obj = omAddObjEx(lbl_1_bss_0.objman, 0x66, 19, 3, -1, fn_1_4D0);
    this->base.obj->work[0] = (u32)this;
    for (i = 0; i < 19; i++) {
        this->base.obj->mdlId[i] = -1;
    }
    this->base.vtbl = &lbl_1_data_13C;
    memset(&this->bgmNo, 0, 0x5C);
    lbl_1_bss_0.game = this;
    fn_1_70C(this);
    return this;
}

M724_GAME *fn_1_5FC(M724_GAME *this, s16 del)
{
    s32 i;
    s32 j;
    s32 k;

    if (this) {
        this->base.vtbl = &lbl_1_data_13C;
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 10; j++) {
                Hu3DModelKill(this->smokeMdl[i][j]);
            }
        }
        if (this) {
            this->base.vtbl = (M724_VTBL *)lbl_1_data_148;
            for (k = 0; k < this->base.mdlNum; k++) {
                Hu3DModelKill(this->base.obj->mdlId[k]);
            }
            if (this->base.obj) {
                omDelObjEx(lbl_1_bss_0.objman, this->base.obj);
            }
        }
        if (del > 0) {
            fn_1_3CBC(this);
        }
    }
    return this;
}

static inline M724_COLMAN *M724_ColmanCtor(M724_COLMAN *this)
{
    this->num = 0;
    return this;
}

static inline void M724_SoloComOn(M724_SOLO *solo)
{
    solo->com.comF = TRUE;
}

static inline void M724_SoloComDifSet(M724_SOLO *solo, s16 comDif)
{
    solo->com.comDif = comDif;
}

static inline void M724_TeamComDifSet(M724_TEAM *team, s16 comDif)
{
    team->com.comDif = comDif;
}

/* Sets up the stage, the lights, the shadow, the players and the smoke. */
void fn_1_70C(M724_GAME *this)
{
    HuVecF shadowPos;
    HuVecF shadowUp;
    HuVecF shadowTarget;
    M724_COLMAN *colman;
    M724_WALL *wall;
    M724_SOLO *solo;
    M724_TEAM *team;
    M724_BOX *obj;
    s32 i;
    s32 teamNo;
    s32 j;
    s32 k;
    s32 l;
    s16 mdl;
    float maxTime;

    this->bgmNo = -1;
    fn_1_3D48();
    Hu3DLighInit();
    shadowPos.x = 1000.0f;
    shadowPos.y = 15000.0f;
    shadowPos.z = 0.0f;
    shadowUp.x = 0.0f;
    shadowUp.y = 1.0f;
    shadowUp.z = 0.0f;
    shadowTarget.x = 0.0f;
    shadowTarget.y = 0.0f;
    shadowTarget.z = -0.1f;
    Hu3DShadowCreate(8.5f, 10.0f, 25000.0f);
    Hu3DShadowTPLvlSet(0.5f);
    Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
    Hu3DShadowSizeSet(480);
    fn_1_13C0(this);
    fn_1_1654(this);
    Hu3DModelLightInfoSet(this->base.obj->mdlId[1], 1);
    colman = fn_1_3C5C(sizeof(M724_COLMAN));
    if (colman) {
        colman = M724_ColmanCtor(colman);
    }
    lbl_1_bss_0.colman = colman;
    wall = fn_1_3C5C(sizeof(M724_WALL));
    if (wall) {
        wall = fn_1_7460(wall);
    }
    lbl_1_bss_0.wall = wall;
    fn_1_74E8(lbl_1_bss_0.wall, (HuVecF *)lbl_1_rodata_3A8, 8);
    teamNo = 1;
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].grpNo == 0) {
            solo = fn_1_3C5C(sizeof(M724_SOLO));
            if (solo) {
                solo = fn_1_7B94(solo, i, GwPlayerConf[i].grpNo);
            }
            lbl_1_bss_0.solo = solo;
            if (GwPlayerConf[i].type) {
                M724_SoloComOn(lbl_1_bss_0.solo);
                M724_SoloComDifSet(lbl_1_bss_0.solo, GwPlayerConf[i].comDif);
            }
        }
        else {
            team = fn_1_3C5C(sizeof(M724_TEAM));
            if (team) {
                team = fn_1_A294(team, i, teamNo);
            }
            lbl_1_bss_0.team[teamNo - 1] = team;
            if (GwPlayerConf[i].type) {
                fn_1_B314(lbl_1_bss_0.team[teamNo - 1]);
                M724_TeamComDifSet(lbl_1_bss_0.team[teamNo - 1], GwPlayerConf[i].comDif);
            }
            teamNo++;
        }
    }
    {
        s16 mdl1[1] = { 0 };
        HuVecF pos1 = { 0.0f, 0.0f, -2000.0f };

        mdl1[0] = this->base.obj->mdlId[2];
        obj = fn_1_3C5C(sizeof(M724_BOX));
        if (obj) {
            obj = fn_1_E2A4(obj, mdl1, &pos1);
        }
        lbl_1_bss_0.box[0] = obj;
    }
    {
        s16 mdl2[1] = { 0 };
        HuVecF pos2 = { 300.0f, 0.0f, -2000.0f };

        mdl2[0] = this->base.obj->mdlId[3];
        obj = fn_1_3C5C(sizeof(M724_BOX));
        if (obj) {
            obj = fn_1_F8D4(obj, mdl2, &pos2);
        }
        lbl_1_bss_0.box[1] = obj;
    }
    {
        char *lightName[3] = { lbl_1_data_84, lbl_1_data_96, lbl_1_data_A8 };
        s16 lightMdlA[3] = { 0, 0, 0 };
        s16 lightMdlB[3] = { 0, 0, 0 };
        HuVecF pos;

        lightMdlA[0] = this->base.obj->mdlId[8];
        lightMdlA[1] = this->base.obj->mdlId[9];
        lightMdlA[2] = this->base.obj->mdlId[10];
        lightMdlB[0] = this->base.obj->mdlId[11];
        lightMdlB[1] = this->base.obj->mdlId[12];
        lightMdlB[2] = this->base.obj->mdlId[13];
        for (j = 0; j < 3; j++) {
            Hu3DModelObjPosGet(this->base.obj->mdlId[18], lightName[j], &pos);
            Hu3DModelPosSetV(lightMdlA[j], &pos);
            Hu3DModelPosSetV(lightMdlB[j], &pos);
        }
    }
    {
        char *smokeName[3] = { lbl_1_data_B9, lbl_1_data_CB, lbl_1_data_DD };
        HuVecF pos;

        for (k = 0; k < 3; k++) {
            for (l = 0; l < 10; l++) {
                mdl = Hu3DModelLink(this->base.obj->mdlId[15]);
                Hu3DModelAttrReset(mdl, 1);
                Hu3DModelAttrSet(mdl, 0x40000001);
                Hu3DModelLayerSet(mdl, 3);
                Hu3DModelObjPosGet(this->base.obj->mdlId[18], smokeName[k], &pos);
                Hu3DModelPosSetV(mdl, &pos);
                if (k == 0 && l == 0) {
                    maxTime = Hu3DMotionMaxTimeGet(mdl);
                }
                Hu3DMotionTimeSet(mdl, fn_1_1980((maxTime / 10.0f) * k, maxTime, l, 10));
                this->smokeMdl[k][l] = mdl;
            }
        }
    }
    {
        char *smokeName2[2] = { lbl_1_data_EF, lbl_1_data_101 };
        s16 smokeMdl2[2] = { 0, 0 };
        HuVecF pos;

        smokeMdl2[0] = this->base.obj->mdlId[16];
        smokeMdl2[1] = this->base.obj->mdlId[17];
        for (i = 0; i < 2; i++) {
            Hu3DModelObjPosGet(this->base.obj->mdlId[18], smokeName2[i], &pos);
            Hu3DModelPosSetV(smokeMdl2[i], &pos);
        }
    }
    fn_1_4130(0x66000D);
    fn_1_4130(0x66000E);
    this->introF = TRUE;
}

static inline s32 M724_TeamOutF(M724_TEAM *team)
{
    return team->w.outF;
}

static inline s32 M724_TeamOutGet(M724_TEAM *team)
{
    return M724_TeamOutF(team);
}

static inline s16 M724_SoloCharNo(M724_SOLO *solo)
{
    return solo->charNo;
}

static inline s16 M724_SoloPlayerNo(M724_SOLO *solo)
{
    return solo->playerNo;
}

static inline s32 M724_TeamCharNo(M724_TEAM *team)
{
    return team->w.charNo;
}

static inline s32 M724_TeamPlayerNo(M724_TEAM *team)
{
    return team->w.playerNo;
}

/* The game's sequence: intro, play until the team is out or time runs out, results. */
void fn_1_E9C(M724_GAME *this)
{
    s32 i;
    u8 endF;
    u32 mask;
    s32 frame;
    u8 teamWinF;
    s16 win[4];
    s32 playerNo;
    u8 timeF;
    u8 okF;

    switch (MgSeqModeGet()) {
        case 0:
        case 1:
            break;
        case 2:
            switch (this->step) {
                case 0:
                    MgSeqModeChangeOff();
                    this->step++;
                    break;
                case 1:
                    if (this->introDoneF == 1) {
                        this->step = 0;
                        MgSeqModeNext();
                    }
                    break;
            }
            break;
        case 3:
            if (this->bgmNo == -1 && MgSeqFrameNoGet() == 17) {
                this->bgmNo = HuAudBGMPlay(0x39);
            }
            break;
        case 4:
            break;
        case 5:
            endF = FALSE;
            for (i = 0; i < 3; i++) {
                if (!M724_TeamOutGet(lbl_1_bss_0.team[i])) {
                    break;
                }
            }
            if (i == 3) {
                endF = TRUE;
            }
            if (lbl_1_bss_0.timer && MgTimerDoneCheck(lbl_1_bss_0.timer)) {
                endF = TRUE;
            }
            if (endF) {
                mask = 0;
                for (i = 0; i < 3; i++) {
                    if (!M724_TeamOutGet(lbl_1_bss_0.team[i])) {
                        mask |= 1 << (i + 1);
                    }
                }
                this->winMask = mask;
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
                teamWinF = FALSE;
                for (i = 0; i < 3; i++) {
                    if (!M724_TeamOutF(lbl_1_bss_0.team[i])) {
                        teamWinF = TRUE;
                    }
                    win[i + 1] = -1;
                }
                if (!teamWinF) {
                    win[0] = M724_SoloCharNo(lbl_1_bss_0.solo);
                    playerNo = M724_SoloPlayerNo(lbl_1_bss_0.solo);
                    if (!_CheckFlag(0x10010)) {
                        GwPlayer[playerNo].unk32 = 10;
                    }
                    this->soloWinF = TRUE;
                }
                else {
                    win[0] = -1;
                    for (i = 0; i < 3; i++) {
                        win[i + 1] = M724_TeamCharNo(lbl_1_bss_0.team[i]);
                        playerNo = M724_TeamPlayerNo(lbl_1_bss_0.team[i]);
                        if (!_CheckFlag(0x10010)) {
                            GwPlayer[playerNo].unk32 = 10;
                        }
                    }
                    this->soloWinF = FALSE;
                }
                this->step = 0;
                if (lbl_1_bss_0.timer && !lbl_1_bss_0.timer->stopF) {
                    lbl_1_bss_0.timer->stopF = TRUE;
                    lbl_1_bss_0.timer->mode = 1;
                }
                MgSeqWinSet(win[0], win[1], win[2], win[3]);
            }
            break;
        case 7:
            frame = MgSeqFrameNoGet();
            switch (this->step) {
                case 0:
                    if (!this->soloWinF) {
                        MgSeqModeChangeOff();
                        this->step = 3;
                    }
                    else {
                        fn_1_4220(1);
                        this->step = 1;
                    }
                    break;
                case 1:
                    if (fn_1_440C() == 1) {
                        fn_1_4398();
                        this->step++;
                    }
                    break;
                case 2:
                    if (frame >= 120) {
                        this->step = 0;
                        MgSeqModeNext();
                    }
                    break;
                case 3:
                    timeF = FALSE;
                    okF = FALSE;
                    if (frame >= 60) {
                        okF = TRUE;
                    }
                    if (frame >= 1800) {
                        timeF = TRUE;
                    }
                    if ((this->unk28 >> 4) == this->winMask) {
                        timeF = TRUE;
                    }
                    if (timeF && okF) {
                        MgSeqModeNext();
                    }
                    break;
            }
            break;
        case 8:
        case 9:
            break;
    }
}

/* Loads the stage models. */
void fn_1_13C0(M724_GAME *this)
{
    s32 i;
    s32 j;

    for (i = 0; i < 19; i++) {
        if (lbl_1_rodata_18[i].linkNo == -1) {
            this->base.obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_18[i].dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            this->base.obj->mdlId[i] = Hu3DModelLink(this->base.obj->mdlId[lbl_1_rodata_18[i].linkNo]);
        }
        if (lbl_1_rodata_18[i].layer != -1) {
            Hu3DModelLayerSet(this->base.obj->mdlId[i], lbl_1_rodata_18[i].layer);
        }
        if (lbl_1_rodata_18[i].shadowMapF) {
            if (lbl_1_rodata_18[i].objList == 0) {
                Hu3DModelShadowMapSet(this->base.obj->mdlId[i]);
            }
            else {
                for (j = 0; lbl_1_rodata_18[i].objList[j] != 0; j++) {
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
        Hu3DModelPosSetV(this->base.obj->mdlId[i], (HuVecF *)&lbl_1_rodata_18[i].pos);
        Hu3DModelRotSetV(this->base.obj->mdlId[i], (HuVecF *)&lbl_1_rodata_18[i].rot);
    }
}

const s16 lbl_1_rodata_518[1] = { 1 };

void fn_1_1654(M724_GAME *this)
{
    s16 colMdl[1];
    s32 i;

    for (i = 0; i < 1; i++) {
        colMdl[i] = this->base.obj->mdlId[lbl_1_rodata_518[i]];
    }
    MgActorColMapInit(colMdl, 1, 40);
}

/* The opening: the doors open and the chimneys start. */
void fn_1_16D8(M724_GAME *this)
{
    s32 frame;
    s16 mdl;
    s16 mdl2;

    if (!this->introF) {
        return;
    }
    switch ((s32)MgSeqModeGet()) {
    case 2:
        frame = MgSeqFrameNoGet();
        switch (this->introStep) {
            case 0:
                fn_1_4220(0);
                HuAudFXPlay(0x5A8);
                this->introStep++;
                break;
            case 1:
                if (frame >= 140) {
                    mdl = this->base.obj->mdlId[5];
                    Hu3DMotionTimeSet(mdl, 0.0f);
                    Hu3DModelAttrReset(mdl, 0x40000002);
                    Hu3DModelShadowMapSet(mdl);
                    mdl = this->base.obj->mdlId[6];
                    Hu3DMotionTimeSet(mdl, 0.0f);
                    Hu3DModelAttrReset(mdl, 0x40000002);
                    mdl = this->base.obj->mdlId[16];
                    Hu3DModelAttrReset(mdl, 1);
                    Hu3DMotionTimeSet(mdl, 0.0f);
                    Hu3DModelAttrReset(mdl, 0x40000002);
                    mdl = this->base.obj->mdlId[17];
                    Hu3DModelAttrReset(mdl, 1);
                    Hu3DMotionTimeSet(mdl, 0.0f);
                    Hu3DModelAttrReset(mdl, 0x40000002);
                    HuAudFXPlay(0x5A9);
                    this->introStep++;
                }
                break;
            case 2:
                if (frame >= 290) {
                    this->introStep++;
                }
                break;
            case 3:
                frame -= 290;
                if (frame >= 120) {
                    mdl2 = this->base.obj->mdlId[5];
                    Hu3DModelAttrSet(mdl2, 0x40000004);
                    Hu3DModelAttrReset(mdl2, 0x40000002);
                    Hu3DModelShadowMapReset(mdl2);
                    mdl2 = this->base.obj->mdlId[6];
                    Hu3DModelAttrSet(mdl2, 0x40000004);
                    Hu3DModelAttrReset(mdl2, 0x40000002);
                    this->introStep++;
                }
                break;
            case 4:
                if (Hu3DMotionEndCheck(this->base.obj->mdlId[5])) {
                    HuAudFXPlay(0x5AA);
                    this->introStep++;
                }
                break;
            case 5:
                frame -= 410;
                if (frame >= 120) {
                    if (fn_1_440C() == 1) {
                        fn_1_4398();
                    }
                    this->introDoneF = TRUE;
                }
                break;
        }
        break;
    }
}
