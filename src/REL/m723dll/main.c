#include "REL/m723dll.h"

/* The game object, the base class and the stage. One player steers the boat down the
   river while the other three fire water cannons at the barrels on it. */

MGSEQ_PARAM lbl_1_data_0 = { 0, 2, fn_1_1D4, fn_1_1F4, fn_1_1F8, fn_1_1FC, fn_1_200, fn_1_204, fn_1_208, fn_1_20C, fn_1_210 };
char lbl_1_data_28[] = "******* Sequence Manager Example ObjectSetup *********\n";
char lbl_1_data_60[] = "mg723-ship";
char *lbl_1_data_6C[] = { lbl_1_data_60, NULL };
char lbl_1_data_74[] = "mg723-null-hou01";
char lbl_1_data_85[] = "mg723-null-hou2";
char lbl_1_data_95[] = "mg723-null-hou3";

M723_WORK lbl_1_bss_0;

extern M723_VTBL lbl_1_data_D0;
extern u32 lbl_1_data_DC[3];
extern u32 lbl_1_data_E8[3];

const M723_STAGEMDL lbl_1_rodata_18[65] = {
    { 0x650000, -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, -5000.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650001, -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, -5000.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x65001B, 3, 1, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, lbl_1_data_6C },
    { 0x65001C, 1, 0, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x65001D, 3, 0, 0, { 0, 0 }, 0x40000002, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650020, -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650021, 3, 0, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650022, 3, 0, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650023, 3, 0, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650024, 3, 0, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650025, 3, 0, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650026, 3, 0, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650027, 3, 0, 0, { 0, 0 }, 0x40000002, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650028, 3, 0, 0, { 0, 0 }, 0x40000002, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650029, 3, 0, 0, { 0, 0 }, 0x40000002, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x65002A, -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x65003C, 3, 0, 0, { 0, 0 }, 0x1, { 2300.0f, 1000.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x65003D, 3, 0, 0, { 0, 0 }, 0x1, { 2300.0f, 1000.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x65003E, 3, 0, 0, { 0, 0 }, 0x1, { 2300.0f, 1000.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x65003F, 3, 0, 0, { 0, 0 }, 0x1, { 2300.0f, 1000.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650033, 3, 0, 0, { 0, 0 }, 0x40000002, { 2000.0f, 1000.0f, 0.0f }, { 60.0f, 0.0f, 0.0f }, NULL },
    { 0x650034, 3, 0, 0, { 0, 0 }, 0x40000002, { 3000.0f, 1000.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650035, 3, 0, 0, { 0, 0 }, 0x40000002, { 2000.0f, 1000.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650036, 3, 0, 0, { 0, 0 }, 0x40000002, { 3000.0f, 1000.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650037, 3, 0, 0, { 0, 0 }, 0x40000002, { 2000.0f, 1000.0f, 0.0f }, { -60.0f, 0.0f, 0.0f }, NULL },
    { 0x650038, 3, 0, 0, { 0, 0 }, 0x40000002, { 3000.0f, 1000.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650039, 3, 0, 0, { 0, 0 }, 0x40000001, { 2000.0f, 1000.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x65003A, 1, 0, 0, { 0, 0 }, 0x40000001, { 2000.0f, -1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x65002B, -1, 0, 0, { 0, 0 }, 0x1, { 1000.0f, 1000.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x65002C, -1, 0, 0, { 0, 0 }, 0x1, { 1000.0f, 1000.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650002, 3, 0, 0, { 0, 0 }, 0x1, { 13000.0f, 0.0f, -4000.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650003, 1, 0, 0, { 0, 0 }, 0x1, { 13000.0f, 0.0f, -4000.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650004, 3, 0, 0, { 0, 0 }, 0x1, { 13000.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650005, 1, 0, 0, { 0, 0 }, 0x1, { 13000.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650006, 3, 0, 0, { 0, 0 }, 0x1, { 13000.0f, 0.0f, 1000.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650007, 1, 0, 0, { 0, 0 }, 0x1, { 13000.0f, 0.0f, 1000.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650008, 1, 0, 0, { 0, 0 }, 0x1, { 40000.0f, 0.0f, 2000.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650009, 1, 0, 0, { 0, 0 }, 0x1, { 40000.0f, 0.0f, 2000.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650040, -1, 0, 0, { 0, 0 }, 0x1, { 2000.0f, 0.0f, 1000.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650041, 3, 0, 0, { 0, 0 }, 0x1, { 2000.0f, 0.0f, 2000.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650042, -1, 0, 0, { 0, 0 }, 0x1, { 2000.0f, 0.0f, 3000.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x65000A, 3, 0, 0, { 0, 0 }, 0x0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x65000A, 3, 0, 0, { 0, 0 }, 0x0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 180.0f, 0.0f }, NULL },
    { 0x65001E, 3, 0, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x65001F, 3, 0, 0, { 0, 0 }, 0x40000001, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x65000B, 3, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x65000C, 3, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x65000D, 3, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650045, -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x65003B, 3, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650046, -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650044, -1, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x65000E, 3, 1, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x65000F, 3, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650010, 3, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650011, 3, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650012, 3, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650013, 3, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650014, 3, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650015, 3, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650016, 3, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650017, 3, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650018, 3, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x650019, 3, 0, 0, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
    { 0x65001A, 3, 0, 1, { 0, 0 }, 0x1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, NULL },
};
const u32 lbl_1_rodata_B44[1] = { 0x650043 };

void ObjectSetup(void)
{
    OSReport(lbl_1_data_28);
    memset(&lbl_1_bss_0, 0, sizeof(M723_WORK));
    lbl_1_bss_0.objman = omInitObjMan(0x50, 0x2000);
    omGameSysInit(lbl_1_bss_0.objman);
    fn_1_190();
    lbl_1_bss_0.timer = NULL;
    lbl_1_bss_0.timer = MgTimerCreate(0);
    MgTimerParamSet(lbl_1_bss_0.timer, 1800, 0, 0);
    MgTimerPosSet(lbl_1_bss_0.timer, 524.0f, 61.0f);
    MgSeqCreate(&lbl_1_data_0);
    MgSeqModeHookAdd(4, fn_1_344);
}

void fn_1_190(void)
{
    M723_GAME *game = fn_1_3A84(sizeof(M723_GAME));

    if (game) {
        game = fn_1_694(game);
    }
}

void fn_1_1D4(s16 mode, s16 time)
{
    MgSeqModeNext();
}

void fn_1_1F4(s16 mode, s16 time) { }

void fn_1_1F8(s16 mode, s16 time) { }

void fn_1_1FC(s16 mode, s16 time) { }

void fn_1_200(s16 mode, s16 time) { }

void fn_1_204(s16 mode, s16 time) { }

void fn_1_208(s16 mode, s16 time) { }

void fn_1_20C(s16 mode, s16 time) { }

void fn_1_210(s16 mode, s16 time)
{
    s32 i;
    s32 j;

    fn_1_7BD8(lbl_1_bss_0.obj3C, 1);
    fn_1_137F8(lbl_1_bss_0.obj38, 1);
    fn_1_12B54(lbl_1_bss_0.obj34, 1);
    fn_1_94DC(lbl_1_bss_0.solo, 1);
    for (i = 0; i < 3; i++) {
        fn_1_B2E0(lbl_1_bss_0.team[i], 1);
    }
    fn_1_EF70(lbl_1_bss_0.boat, 1);
    for (j = 0; j < 3; j++) {
        fn_1_DB2C(lbl_1_bss_0.swim[j], 1);
    }
    fn_1_778(lbl_1_bss_0.game, 1);
    fn_1_4068();
    if (lbl_1_bss_0.timer) {
        MgTimerKill(lbl_1_bss_0.timer);
    }
    GMesClose();
    HuAudAllStop();
}

/* Starts the timer when the game starts. */
void fn_1_344(s16 mode, s16 time)
{
    s32 frame = MgSeqFrameNoGet();

    if (frame == 0 && lbl_1_bss_0.timer) {
        MgTimerModeOnSet(lbl_1_bss_0.timer, 1);
    }
}

M723_BASE *fn_1_3A0(M723_BASE *this, s16 prio, u16 mdlNum, u16 mtnNum)
{
    s32 i;

    this->vtbl = (M723_VTBL *)lbl_1_data_DC;
    this->prio = prio;
    this->mdlNum = mdlNum;
    this->mtnNum = mtnNum;
    this->obj = omAddObjEx(lbl_1_bss_0.objman, prio, mdlNum, mtnNum, -1, fn_1_504);
    this->obj->work[0] = (u32)this;
    for (i = 0; i < mdlNum; i++) {
        this->obj->mdlId[i] = -1;
    }
    return this;
}

M723_BASE *fn_1_458(M723_BASE *this, s16 del)
{
    s32 i;

    if (this) {
        this->vtbl = (M723_VTBL *)lbl_1_data_DC;
        for (i = 0; i < this->mdlNum; i++) {
            Hu3DModelKill(this->obj->mdlId[i]);
        }
        if (this->obj) {
            omDelObjEx(lbl_1_bss_0.objman, this->obj);
        }
        if (del > 0) {
            fn_1_3AE4(this);
        }
    }
    return this;
}

void fn_1_504(OMOBJ *obj)
{
    M723_BASE *this = (M723_BASE *)obj->work[0];

    ((void (*)(M723_BASE *))this->vtbl->func[0])(this);
}

M723_HOOKMDL *fn_1_54C(M723_HOOKMDL *this, s16 layer)
{
    s16 mdl;

    this->vtbl = (M723_VTBL *)lbl_1_data_E8;
    memset(this, 0, 8);
    mdl = Hu3DHookFuncCreate(fn_1_644);
    this->model = &Hu3DData[mdl];
    this->model->hookData = this;
    Hu3DModelLayerSet(mdl, layer);
    this->mdl = mdl;
    return this;
}

M723_HOOKMDL *fn_1_5E4(M723_HOOKMDL *this, s16 del)
{
    if (this) {
        this->vtbl = (M723_VTBL *)lbl_1_data_E8;
        Hu3DModelKill(this->mdl);
        if (del > 0) {
            fn_1_3AE4(this);
        }
    }
    return this;
}

void fn_1_644(HU3D_MODEL *model, Mtx *mtx)
{
    M723_HOOKMDL *this = model->hookData;

    ((void (*)(M723_HOOKMDL *, Mtx *))this->vtbl->func[0])(this, mtx);
}

M723_GAME *fn_1_694(M723_GAME *this)
{
    s32 i;

    this->base.vtbl = (M723_VTBL *)lbl_1_data_DC;
    this->base.prio = 0x6D;
    this->base.mdlNum = 65;
    this->base.mtnNum = 3;
    this->base.obj = omAddObjEx(lbl_1_bss_0.objman, 0x6D, 65, 3, -1, fn_1_504);
    this->base.obj->work[0] = (u32)this;
    for (i = 0; i < 65; i++) {
        this->base.obj->mdlId[i] = -1;
    }
    this->base.vtbl = &lbl_1_data_D0;
    memset(&this->anim, 0, 0x28);
    lbl_1_bss_0.game = this;
    fn_1_888(this);
    return this;
}

M723_GAME *fn_1_778(M723_GAME *this, s16 del)
{
    s32 i;
    s32 k;

    if (this) {
        this->base.vtbl = &lbl_1_data_D0;
        for (i = 0; i < 1; i++) {
            if ((&this->anim)[i]) {
                HuSprAnimKill((&this->anim)[i]);
                (&this->anim)[i] = NULL;
            }
        }
        if (this) {
            this->base.vtbl = (M723_VTBL *)lbl_1_data_DC;
            for (k = 0; k < this->base.mdlNum; k++) {
                Hu3DModelKill(this->base.obj->mdlId[k]);
            }
            if (this->base.obj) {
                omDelObjEx(lbl_1_bss_0.objman, this->base.obj);
            }
        }
        if (del > 0) {
            fn_1_3AE4(this);
        }
    }
    return this;
}

static inline s16 M723_GameMdl(M723_GAME *this, s32 no)
{
    return this->base.obj->mdlId[no];
}

/* Sets up the lights, the stage and every object of the game. */
void fn_1_888(M723_GAME *this)
{
    s16 boatMdl[10] = { 0 };
    s16 swimMdl[3][3] = { { 0 } };
    char *swimObj[3] = { lbl_1_data_74, lbl_1_data_85, lbl_1_data_95 };
    s16 bankMdl[2] = { 0 };
    s16 sceneMdl[24] = { 0 };
    HuVecF shadowPos;
    HuVecF shadowTarget;
    HuVecF shadowUp;
    HuVecF pos;
    HuVecF swimPos;
    M723_COLMAN *colman;
    M723_BOAT *boat;
    M723_SWIM *swim;
    M723_SOLO *solo;
    M723_TEAM *team;
    M723_SPLASH *splash;
    M723_BANK *bank;
    M723_SCENE *scene;
    M723_SCREEN *screen;
    s32 i;
    s32 j;
    s32 grp;
    s16 grpNo;
    s16 light;
    s16 stageMdl;

    this->bgmId = -1;
    fn_1_3B70();
    Hu3DLighInit();
    light = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -1.0f, 0x80, 0x80, 0x80);
    Hu3DGLightInfinitytSet(light);
    shadowPos.x = 0.0f;
    shadowPos.y = 25000.0f;
    shadowPos.z = 3000.0f;
    shadowTarget.x = 0.0f;
    shadowTarget.y = 1.0f;
    shadowTarget.z = 0.0f;
    shadowUp.x = 0.1f;
    shadowUp.y = 0.0f;
    shadowUp.z = 800.0f;
    Hu3DShadowCreate(8.5f, 100.0f, 25000.0f);
    Hu3DShadowPosSet(&shadowPos, &shadowTarget, &shadowUp);
    fn_1_18DC(this);
    fn_1_1BAC(this);
    colman = fn_1_3A84(sizeof(M723_COLMAN));
    if (colman) {
        colman = fn_1_6700(colman);
    }
    lbl_1_bss_0.colman = colman;
    boatMdl[0] = M723_GameMdl(this, 26);
    boatMdl[1] = M723_GameMdl(this, 20);
    boatMdl[2] = M723_GameMdl(this, 22);
    boatMdl[3] = M723_GameMdl(this, 24);
    boatMdl[4] = M723_GameMdl(this, 27);
    boatMdl[5] = M723_GameMdl(this, 21);
    boatMdl[6] = M723_GameMdl(this, 23);
    boatMdl[7] = M723_GameMdl(this, 25);
    boatMdl[8] = M723_GameMdl(this, 49);
    boatMdl[9] = M723_GameMdl(this, 50);
    boat = fn_1_3A84(sizeof(M723_BOAT));
    if (boat) {
        boat = fn_1_ECC0(boat, boatMdl);
    }
    lbl_1_bss_0.boat = boat;
    swimMdl[0][0] = M723_GameMdl(this, 6);
    swimMdl[0][1] = M723_GameMdl(this, 9);
    swimMdl[0][2] = M723_GameMdl(this, 12);
    swimMdl[1][0] = M723_GameMdl(this, 7);
    swimMdl[1][1] = M723_GameMdl(this, 10);
    swimMdl[1][2] = M723_GameMdl(this, 13);
    swimMdl[2][0] = M723_GameMdl(this, 8);
    swimMdl[2][1] = M723_GameMdl(this, 11);
    swimMdl[2][2] = M723_GameMdl(this, 14);
    stageMdl = this->base.obj->mdlId[15];
    pos.x = pos.y = pos.z = 0.0f;
    for (i = 0; i < 3; i++) {
        Hu3DModelObjPosGet(stageMdl, swimObj[i], &pos);
        swim = fn_1_3A84(sizeof(M723_SWIM));
        if (swim) {
            swimPos = pos;
            swim = fn_1_DA54(swim, i, swimMdl[i], &swimPos);
        }
        lbl_1_bss_0.swim[i] = swim;
    }
    grp = 0;
    for (j = 0; j < 4; j++) {
        grpNo = GwPlayerConf[j].grpNo;
        if (grpNo == 0) {
            solo = fn_1_3A84(sizeof(M723_SOLO));
            if (solo) {
                solo = fn_1_9420(solo, j, grpNo);
            }
            lbl_1_bss_0.solo = solo;
            if (GwPlayerConf[j].type) {
                lbl_1_bss_0.solo->com.comF = 1;
                lbl_1_bss_0.solo->com.comDif = GwPlayerConf[j].comDif;
            }
        } else {
            team = fn_1_3A84(sizeof(M723_TEAM));
            if (team) {
                team = fn_1_B224(team, j, grp);
            }
            lbl_1_bss_0.team[grp] = team;
            if (GwPlayerConf[j].type) {
                lbl_1_bss_0.team[grp]->com.comF = 1;
                lbl_1_bss_0.team[grp]->com.comDif = GwPlayerConf[j].comDif;
            }
            grp++;
        }
    }
    splash = fn_1_3A84(sizeof(M723_SPLASH));
    if (splash) {
        splash = fn_1_145F8(splash);
    }
    lbl_1_bss_0.obj30 = splash;
    bankMdl[0] = M723_GameMdl(this, 0);
    bankMdl[1] = M723_GameMdl(this, 1);
    bank = fn_1_3A84(sizeof(M723_BANK));
    if (bank) {
        bank = fn_1_12AB0(bank, bankMdl);
    }
    lbl_1_bss_0.obj34 = bank;
    for (i = 0; i < 8; i++) {
        sceneMdl[i] = M723_GameMdl(this, 30 + i);
    }
    sceneMdl[8] = M723_GameMdl(this, 45);
    sceneMdl[9] = M723_GameMdl(this, 46);
    sceneMdl[10] = M723_GameMdl(this, 47);
    for (i = 0; i < 13; i++) {
        sceneMdl[11 + i] = M723_GameMdl(this, 52 + i);
    }
    scene = fn_1_3A84(sizeof(M723_SCENE));
    if (scene) {
        scene = fn_1_13754(scene, sceneMdl);
    }
    lbl_1_bss_0.obj38 = scene;
    screen = fn_1_3A84(sizeof(M723_SCREEN));
    if (screen) {
        screen = fn_1_7B58(screen);
    }
    lbl_1_bss_0.obj3C = screen;
    fn_1_4190(0x650047);
    this->stageF = TRUE;
}

static inline s32 M723_BoatSpotNum(M723_BOAT *boat)
{
    return boat->w.spotNum;
}

static inline s16 M723_SoloCharNo(M723_SOLO *solo)
{
    return solo->charNo;
}

static inline s16 M723_SoloPlayerNo(M723_SOLO *solo)
{
    return solo->playerNo;
}

void fn_1_12A0(M723_GAME *this)
{
    s16 winner[4] = { -1, -1, -1, -1 };
    HuVecF pos;
    HuVecF target;
    M723_TEAM *team;
    s32 frame;
    s32 playerNo;
    s32 i;

    switch (MgSeqModeGet()) {
        case 2:
            switch (this->mode) {
                case 0:
                    MgSeqModeChangeOff();
                    this->mode++;
                    break;
                case 1:
                    if (this->readyF == 1) {
                        this->mode++;
                        MgSeqModeNext();
                    }
                    break;
            }
            break;
        case 3:
            if (this->bgmId == -1 && MgSeqFrameNoGet() == 17) {
                this->bgmId = HuAudBGMPlay(0x3A);
                this->time = this->mode = 0;
            }
            break;
        case 5:
            if (lbl_1_bss_0.timer && MgTimerDoneCheck(lbl_1_bss_0.timer)) {
                MgSeqModeNext();
            }
            if (M723_BoatSpotNum(lbl_1_bss_0.boat) == 0) {
                this->unk1D = TRUE;
                MgSeqModeNext();
            }
            break;
        case 6:
            if (this->bgmId != -1 && (GMesStatGet(MgSeqTimerGMesIDGet()) & 0x10)) {
                HuAudSStreamFadeOut(this->bgmId, 1000);
                this->bgmId = -1;
            }
            frame = MgSeqFrameNoGet();
            if (frame == 0) {
                if (!this->unk1D) {
                    winner[0] = M723_SoloCharNo(lbl_1_bss_0.solo);
                    playerNo = M723_SoloPlayerNo(lbl_1_bss_0.solo);
                    if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                        GwPlayer[playerNo].unk32 = 10;
                    }
                } else {
                    for (i = 0; i < 3; i++) {
                        team = lbl_1_bss_0.team[i];
                        winner[i + 1] = team->charNo;
                        /* The game indexes GwPlayer here with a register it never sets; the
                           team player's own number is what it means. */
                        playerNo = team->playerNo;
                        if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                            GwPlayer[playerNo].unk32 = 10;
                        }
                    }
                }
                this->mode = 1;
                MgSeqWinSet(winner[0], winner[1], winner[2], winner[3]);
                if (lbl_1_bss_0.timer && lbl_1_bss_0.timer->stopF == 0) {
                    lbl_1_bss_0.timer->stopF = 1;
                    lbl_1_bss_0.timer->mode = 1;
                }
            }
            break;
        case 7:
            frame = MgSeqFrameNoGet();
            switch (this->mode) {
                case 1:
                    this->mode++;
                    break;
                case 2:
                    if (!GMesStatGet(MgSeqTimerGMesIDGet())) {
                        WipeCreate(2, 0, 60);
                        this->time = 0;
                        this->mode++;
                    }
                    break;
                case 3:
                    if (!WipeCheckEnd()) {
                        if (this->unk1D == 1) {
                            pos.x = 1859.0f;
                            pos.y = 752.0f;
                            pos.z = -19.0f;
                            target.x = 200.0f;
                            target.y = 225.0f;
                            target.z = 765.0f;
                            fn_1_5150(pos, target, 0);
                        } else {
                            Hu3DModelAttrSet(this->base.obj->mdlId[2], HU3D_ATTR_DISPOFF);
                            Hu3DModelAttrSet(this->base.obj->mdlId[3], HU3D_ATTR_DISPOFF);
                            Hu3DModelAttrSet(this->base.obj->mdlId[43], HU3D_ATTR_DISPOFF);
                            Hu3DModelAttrSet(this->base.obj->mdlId[44], HU3D_ATTR_DISPOFF);
                            pos.x = -2121.0f;
                            pos.y = 1351.0f;
                            pos.z = 369.0f;
                            target.x = -1548.0f;
                            target.y = 1361.0f;
                            target.z = 413.0f;
                            fn_1_5150(pos, target, 0);
                        }
                        this->unk1E = TRUE;
                        this->time = 0;
                        this->mode++;
                    }
                    break;
                case 4:
                    if (++this->time > 1) {
                        WipeCreate(1, 5, 60);
                        this->mode++;
                    }
                    break;
                case 5:
                    if (!WipeCheckEnd()) {
                        this->time = 0;
                        this->mode++;
                    }
                    break;
                case 6:
                    if (++this->time > 60) {
                        this->mode++;
                        MgSeqModeNext();
                    }
                    break;
            }
            break;
        case 9:
            if (MgSeqFrameNoGet() == 0) {
                HuAudFXStop(this->fxId);
            }
            break;
    }
    MgActorExec();
    fn_1_6EE8(lbl_1_bss_0.colman);
    fn_1_1C20(this);
}

/* Loads the stage models. */
void fn_1_18DC(M723_GAME *this)
{
    s32 i;
    s32 j;

    for (i = 0; i < 65; i++) {
        this->base.obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_18[i].dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
        if (lbl_1_rodata_18[i].layer != -1) {
            Hu3DModelLayerSet(this->base.obj->mdlId[i], lbl_1_rodata_18[i].layer);
        }
        if (lbl_1_rodata_18[i].shadowMapF) {
            if (!lbl_1_rodata_18[i].shadowObj) {
                Hu3DModelShadowMapSet(this->base.obj->mdlId[i]);
            }
            else {
                for (j = 0; lbl_1_rodata_18[i].shadowObj[j]; j++) {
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

/* Loads the splash particle texture. */
void fn_1_1BAC(M723_GAME *this)
{
    s32 i;

    for (i = 0; i < 1; i++) {
        (&this->anim)[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_rodata_B44[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
}

/* The opening camera, and showing the stage pieces again for the result. */
void fn_1_1C20(M723_GAME *this)
{
    s32 frame;

    if (this->stageF) {
        switch (MgSeqModeGet()) {
            case 2:
                frame = MgSeqFrameNoGet();
                switch (this->time) {
                    case 0:
                        fn_1_42A0(0, 0);
                        this->fxId = HuAudFXPlay(0x5A6);
                        this->time++;
                        break;
                    case 1:
                        if (!fn_1_44B8(0)) {
                            fn_1_43F0(0);
                            this->readyF = TRUE;
                            Hu3DModelAttrSet(this->base.obj->mdlId[3], HU3D_ATTR_DISPOFF);
                            Hu3DModelAttrSet(this->base.obj->mdlId[43], HU3D_ATTR_DISPOFF);
                            Hu3DModelAttrSet(this->base.obj->mdlId[44], HU3D_ATTR_DISPOFF);
                            this->time++;
                        }
                        break;
                }
                break;
            case 7:
                switch (this->mode2) {
                    case 0:
                        if (this->unk1E) {
                            Hu3DModelAttrReset(this->base.obj->mdlId[3], HU3D_ATTR_DISPOFF);
                            Hu3DModelAttrReset(this->base.obj->mdlId[43], HU3D_ATTR_DISPOFF);
                            Hu3DModelAttrReset(this->base.obj->mdlId[44], HU3D_ATTR_DISPOFF);
                            this->mode2++;
                        }
                        break;
                }
                break;
        }
    }
}

M723_VTBL lbl_1_data_D0 = { NULL, NULL, { fn_1_12A0 } };
u32 lbl_1_data_DC[3] = { 0, 0, 0 };
u32 lbl_1_data_E8[3] = { 0, 0, 0 };
