#include "REL/m786dll.h"

typedef struct M786_MOTDATA_s {
    s32 mdlNo;
    s32 dataNum;
} M786_MOTDATA;

MGSEQ_PARAM lbl_1_data_0 = { 300, 2, fn_1_D8, fn_1_20C, fn_1_274, fn_1_3F4, fn_1_4BC, fn_1_594, fn_1_90C, fn_1_A50, fn_1_AAC };
s32 lbl_1_data_28[45] = {
    0x00A40000, 0x00A40001, 0x00A40002, 0x00A40003, 0x00A40004, 0x00A40005, 0x00A40006, 0x00A40007, 0x00A40008,
    0x00A40009, 0x00A4000A, 0x00A4000B, 0x00A4000C, 0x00A4000D, 0x00A4000E, 0x00A4000F, 0x00A40012, 0x00A40017,
    0x00A4001C, 0x00A4001D, 0x00A4001E, 0x00A4001F, 0x00A40020, 0x00A40021, 0x00A40022, 0x00A40023, 0x00A40024,
    0x00A40024, 0x00A40026, 0x00A40027, 0x00A40028, 0x00A40029, 0x00A4002A, 0x00A4002B, 0x00A4002C, 0x00A4002D,
    0x00A4002E, 0x00A4002F, 0x00A40030, 0x00A40031, 0x00A40011, 0x00A40035, 0x00A4003A, 0x00A4003B, 0x00A4003C,
};
M786_MOTDATA lbl_1_data_DC[9] = {
    { 0x10, 0x00A40013 },
    { 0x10, 0x00A40014 },
    { 0x10, 0x00A40015 },
    { 0x10, 0x00A40016 },
    { 0x11, 0x00A40018 },
    { 0x11, 0x00A40019 },
    { 0x11, 0x00A4001A },
    { 0x11, 0x00A4001B },
    { 0x2C, 0x00A4003D },
};
char lbl_1_data_124[] = "koopa";
char lbl_1_data_12A[] = "rgbkoopa";
u32 lbl_1_data_1BC[9] = { 0x00B00000, 0x00B00001, 0x00B00002, 0x00B00028, 0x00AA0035, 0x00B00013, 0x00B00006, 0x00AA0058, 0x00AA00BA };
s32 lbl_1_data_2B8[28] = { 1, 60, 60, 10, 9, 8, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7 };
char lbl_1_data_328[] = "a-itemhook-body";

s32 lbl_1_bss_18;
s32 lbl_1_bss_1C;
M786_WORK lbl_1_bss_20;


void ObjectSetup(void)
{
    lbl_1_bss_20.objman = MgActorObjectSetup();
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_D8(s16 mode, s16 time)
{
    M786_WORK *work = &lbl_1_bss_20;
    u8 round;

    if (_CheckFlag(0x30001)) {
        round = 0;
    }
    else {
        round = M786_GW_ROUND;
    }
    work->practice = (round == 0) ? 1 : 0;
    work->round = (round == 0) ? 0 : round - 1;
    work->end = 0;
    fn_1_B20(work);
    fn_1_1154(work);
    fn_1_102C(work);
    fn_1_C594(work);
    if (work->practice == 0) {
        fn_1_12C4(work);
        fn_1_1530(work);
        fn_1_36A8(work);
        fn_1_7E3C(work);
        fn_1_2880(work);
    }
    fn_1_CD1C(work);
    lbl_1_bss_1C = -1;
    lbl_1_bss_18 = -1;
    MgActorExec();
    MgSeqModeNext();
}

void fn_1_20C(s16 mode, s16 time)
{
    M786_WORK *work = &lbl_1_bss_20;

    if (work->practice == 1) {
        fn_1_D13C(work, time);
    }
    else {
        fn_1_E33C(work, time);
    }
    fn_1_12588(work);
}

void fn_1_274(s16 mode, s16 time)
{
    M786_WORK *work = &lbl_1_bss_20;
    M786_PLAYER *player = &work->player;
    s32 i;

    if (lbl_1_bss_1C == -1) {
        if (work->meter.count < 50) {
            lbl_1_bss_1C = HuAudBGMPlay(0x46);
        }
        else {
            lbl_1_bss_1C = HuAudBGMPlay(0x47);
        }
    }
    if (time == 0) {
        MgPlayerAttrReset(player->mgp, 1);
    }
    if (time == 0 && work->practice == 1) {
        Hu3DModelAttrReset(work->model[2], 0x40000002);
        HuAudFXPlay(0x7BA);
    }
    (void)(time == 30);
    if (time == 60) {
        CharMotionShiftSet(player->charNo, player->mot[0], 0.0f, 16.0f, 0x40000001);
        for (i = 0; i < 2; i++) {
            fn_1_579C(work, &work->koopa[i], 0);
        }
    }
    fn_1_317C(work);
    fn_1_257C(work);
    fn_1_6690(work);
    fn_1_12588(work);
}

void fn_1_3F4(s16 mode, s16 time)
{
    M786_WORK *work = &lbl_1_bss_20;

    if (time == 0) {
        fn_1_2D38(work);
        fn_1_B4C8(work);
    }
    if (work->player.com == 1) {
        MgSeqModeNext();
    }
    else if (work->meter.state == 0 && work->meter.count == 100) {
        work->end = 1;
        work->player.unk18 = 1;
        MgSeqModeNext();
    }
    fn_1_317C(work);
    fn_1_257C(work);
    fn_1_6690(work);
    fn_1_AF24(work);
    fn_1_CA08(work);
    fn_1_B5B0(work);
    fn_1_12588(work);
    MgActorExec();
}

void fn_1_4BC(s16 mode, s16 time)
{
    M786_WORK *work = &lbl_1_bss_20;

    if (work->end == 1 && lbl_1_bss_1C != -1) {
        HuAudSStreamFadeOut(lbl_1_bss_1C, 1000);
        lbl_1_bss_1C = -1;
    }
    if (work->player.com == 0) {
        MgPlayerAttrSet(work->player.mgp, 1);
    }
    fn_1_1F04(work);
    fn_1_5C54(work);
    fn_1_8234(work);
    fn_1_317C(work);
    fn_1_257C(work);
    fn_1_6690(work);
    fn_1_AF24(work);
    fn_1_CA08(work);
    fn_1_12588(work);
    MgActorExec();
    MgSeqModeNext();
}

void fn_1_594(s16 mode, s16 time)
{
    M786_WORK *work = &lbl_1_bss_20;
    M786_STAGE *wseq = &work->stage;
    M786_PLAYER *player = &work->player;
    float rotY;

    if (time == 0) {
        MgSeqModeChangeOff();
    }
    if (work->end == 1) {
        if (time == 0) {
            fn_1_E750(work);
        }
        fn_1_E7C8(work, time);
    }
    else {
        if (time == 0) {
            wseq->step = 0;
            wseq->time = 0;
        }
        switch (wseq->step) {
            case 0:
                if (time == 60) {
                    if (player->com == 0) {
                        MgPlayerColDisable(player->mgp->actor);
                        Hu3DModelRotGet(player->mdlId, &player->rot);
                        rotY = player->rot.y;
                        if (fabs(rotY) > 5.0) {
                            CharMotionShiftSet(player->charNo, player->mot[1], 0.0f, 8.0f, 0x40000001);
                            wseq->time = 30;
                            wseq->step = 1;
                        }
                        else {
                            wseq->step = 2;
                        }
                    }
                    else {
                        wseq->step = 2;
                    }
                }
                break;
            case 1:
                wseq->time--;
                Hu3DModelRotSet(player->mdlId, 0.0f, player->rot.y * fn_1_11750(wseq->time, 30), 0.0f);
                if (wseq->time == 0) {
                    CharMotionShiftSet(player->charNo, player->mot[0], 0.0f, 8.0f, 0x40000001);
                    wseq->step++;
                }
                break;
            case 2:
                fn_1_B7C4(work, &work->ctrl);
                if (work->ctrl.num == 0) {
                    wseq->playerStart = (HuVecF) { 0.0f, 0.0f, 0.0f };
                    fn_1_52E8(work, &wseq->playerStart);
                    wseq->step++;
                }
                break;
            case 3:
                fn_1_B7C4(work, &work->ctrl);
                if (work->ctrl.num == 0 && time > 150) {
                    if (player->com == 0) {
                        CharMotionShiftSet(player->charNo, player->mot[7], 0.0f, 8.0f, 0);
                    }
                    Hu3DMotionShiftSet(work->koopa[0].mdl, work->koopa[0].mot[2], 0.0f, 8.0f, 0);
                    fn_1_12110(0x352, work->koopa[0].hookMdl, 1);
                    MgSeqModeNext();
                }
                break;
        }
    }
    fn_1_8234(work);
    fn_1_317C(work);
    fn_1_257C(work);
    fn_1_6690(work);
    fn_1_AF24(work);
    fn_1_CA08(work);
    fn_1_12588(work);
    MgActorExec();
}

void fn_1_90C(s16 mode, s16 time)
{
    M786_WORK *work = &lbl_1_bss_20;

    if (time == 0) {
        MgSeqModeChangeOff();
        if (work->end == 1) {
            HuAudJinglePlay(0x6D);
        }
    }
    if (work->end == 1) {
        fn_1_FCE4(work, time);
    }
    fn_1_317C(work);
    fn_1_6690(work);
    if (time == 209) {
        if (work->end == 1) {
            MgSeqModeChangeOff();
        }
        else {
            WipeCreate(2, 0x89, 60);
            if (lbl_1_bss_1C != -1) {
                HuAudSStreamFadeOut(lbl_1_bss_1C, 1000);
                HuAudFXAllStop();
                lbl_1_bss_1C = -1;
            }
        }
    }
    if (time > 209 && work->end == 0 && !WipeCheckEnd()) {
        MgSeqModeSet(10);
    }
    if (time == 360 && work->end == 1) {
        MgSeqModeNext();
    }
    fn_1_12588(work);
}

void fn_1_A50(s16 mode, s16 time)
{
    M786_WORK *work = &lbl_1_bss_20;

    if (work->end == 1) {
        fn_1_FCE4(work, 0);
    }
    fn_1_6690(work);
    if (work->end == 0) {
        MgSeqModeNext();
    }
}

void fn_1_AAC(s16 mode, s16 time)
{
    M786_WORK *work = &lbl_1_bss_20;

    if (!_CheckFlag(0x30001)) {
        M786_GW_ROUND = (u8)work->meter.count + 1;
    }
    HuAudAllStop();
    Hu3DModelAllKill();
    Hu3DLightAllKill();
    omOvlReturnEx(1, 1);
}

void fn_1_B20(M786_WORK *work)
{
    OMOBJ *obj;
    HuVecF pos;
    HuVecF target;
    HuVecF shadowPos;
    HuVecF shadowUp;
    HuVecF shadowTarget;

    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 40.0f, 10.0f, 30000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    obj = omAddObjEx(work->objman, 0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 1;
    if (work->practice == 1) {
        pos = (HuVecF) { 0.0f, -40.0f, 185.0f };
        target = (HuVecF) { 0.0f, 30.0f, 10.0f };
    }
    else {
        pos = (HuVecF) { 0.0f, 1800.0f, 2120.0f };
        target = (HuVecF) { 0.0f, 0.0f, 0.0f };
    }
    fn_1_E48(work, &pos, &target);
    Hu3DShadowMultiCreate(15.0f, 4000.0f, 5000.0f, 1);
    Hu3DShadowMultiTPLvlSet(1, 0.2f);
    shadowPos = (HuVecF) { 0.0f, 4900.0f, 1.0f };
    shadowUp = (HuVecF) { 0.0f, 1.0f, 0.0f };
    shadowTarget = (HuVecF) { 0.0f, 0.0f, 0.0f };
    Hu3DShadowMultiPosSet(&shadowPos, &shadowUp, &shadowTarget, 1);
    Hu3DShadowMultiSizeSet(480, 1);
}

void fn_1_E48(M786_WORK *work, HuVecF *pos, HuVecF *target)
{
    HuVecF dir;
    HuVecF xAxis = { -1.0f, 0.0f, 0.0f };
    HuVecF yAxis = { 0.0f, 1.0f, 0.0f };

    PSVECSubtract(pos, target, &dir);
    work->cam.zoom = PSVECMag(&dir);
    PSVECNormalize(&dir, &dir);
    work->cam.center = *target;
    work->cam.rot.x = 180.0f * (float)acos(PSVECDotProduct(&yAxis, &dir)) / M_PI - 90.0;
    work->cam.rot.y = 180.0f * (float)acos(PSVECDotProduct(&xAxis, &dir)) / M_PI - 90.0;
    work->cam.rot.z = 0.0f;
    omCameraViewSetMulti(1, &work->cam);
}

void fn_1_102C(M786_WORK *work)
{
    HuVecF target = { 0.0f, 0.0f, 0.0f };

    work->lightPos = (HuVecF) { 1000.0f, 3200.0f, 4000.0f };
    PSVECSubtract(&target, &work->lightPos, &work->lightDir);
    PSVECNormalize(&work->lightDir, &work->lightDir);
    work->lightCol = (GXColor) { 255, 255, 255, 255 };
    PSVECNormalize(&work->lightDir, &work->lightDir);
    work->light = Hu3DGLightCreateV(&work->lightPos, &work->lightDir, &work->lightCol);
    Hu3DGLightStaticSet(work->light, 1);
}

void fn_1_1154(M786_WORK *work)
{
    HU3D_MODELID mdlId;
    s32 i;

    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0xA4, 0x10), HU_MEMNUM_OVL, HEAP_MODEL));
    work->colMdl[0] = mdlId;
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrSet(mdlId, 1);
    for (i = 1; i < 5; i++) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0xA4, 0x32), HU_MEMNUM_OVL, HEAP_MODEL));
        work->colMdl[i] = mdlId;
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
        Hu3DModelAttrSet(mdlId, 1);
    }
    MgActorColMapInit(work->colMdl, 5, 16);
    MgActorAltColSet();
}

void fn_1_12C4(M786_WORK *work)
{
    HU3D_MODELID mdlId;
    s32 i;

    for (i = 0; i < 45; i++) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_28[i], HU_MEMNUM_OVL, HEAP_MODEL));
        work->model[i] = mdlId;
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
        Hu3DModelCameraSet(mdlId, 1);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DModelAttrSet(mdlId, 1);
        Hu3DModelAttrSet(mdlId, 0x40000002);
    }
    for (i = 0; i < 9; i++) {
        work->koopaMot[i] = Hu3DJointMotion(work->model[lbl_1_data_DC[i].mdlNo], HuDataSelHeapReadNum(lbl_1_data_DC[i].dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    }
    Hu3DModelShadowMapSet(work->model[0]);
    work->stage.block[0].mdl[0] = work->model[44];
    work->stage.block[1].mdl[0] = work->model[42];
    work->stage.block[1].no = 1;
    work->stage.block[1].mdl[1] = Hu3DModelLink(work->model[43]);
    work->stage.block[1].mdl[2] = Hu3DModelLink(work->model[29]);
    for (i = 2; i < 7; i++) {
        work->stage.block[i].no = i;
        work->stage.block[i].mdl[0] = Hu3DModelLink(work->model[42]);
        work->stage.block[i].mdl[1] = Hu3DModelLink(work->model[43]);
        work->stage.block[i].mdl[2] = Hu3DModelLink(work->model[29]);
    }
    work->anim[0] = HuSprAnimRead(HuDataSelHeapReadNum(DATA_MAKE_NUM(0xA4, 0x39), HU_MEMNUM_OVL, HEAP_MODEL));
    work->anim[1] = HuSprAnimRead(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x2B, 0x01), HU_MEMNUM_OVL, HEAP_MODEL));
}

void fn_1_1530(M786_WORK *work)
{
    M786_METER *meter = &work->meter;
    HU3D_MODELID mdlId;
    ANIMDATA *anim;
    s32 i;
    float speed;

    for (i = 0; i < 10; i++) {
        meter->mdl[i] = work->model[i + 5];
        Hu3DModelAttrReset(meter->mdl[i], 0x40000002);
        if (i == 0 || i == 9) {
            Hu3DModelAttrReset(meter->mdl[i], 0x40000002);
            Hu3DModelAttrSet(meter->mdl[i], 0x40000001);
            if (i == 0) {
                speed = 0.02f;
            }
            else {
                speed = 1.0f;
            }
            Hu3DMotionSpeedSet(meter->mdl[i], speed);
        }
    }
    meter->baseMdl = work->model[40];
    meter->topMdl = work->model[3];
    meter->ropeMdl = work->model[4];
    meter->wallMdl[0] = work->model[15];
    meter->wallMdl[1] = Hu3DModelLink(work->model[15]);
    Hu3DModelAttrReset(meter->topMdl, 0x40000002);
    Hu3DModelAttrSet(meter->topMdl, 0x40000001);
    Hu3DModelAttrReset(meter->ropeMdl, 1);
    Hu3DModelAttrSet(meter->wallMdl[0], 1);
    Hu3DModelAttrReset(meter->wallMdl[0], 0x40000002);
    Hu3DModelAttrSet(meter->wallMdl[0], 0x40000001);
    Hu3DModelAttrSet(meter->wallMdl[1], 1);
    Hu3DModelAttrReset(meter->wallMdl[1], 0x40000002);
    Hu3DModelAttrSet(meter->wallMdl[1], 0x40000001);
    meter->corner[0] = (HuVecF) { -670.0f, 0.0f, -670.0f };
    meter->corner[1] = (HuVecF) { 670.0f, 0.0f, -670.0f };
    meter->corner[2] = (HuVecF) { -670.0f, 0.0f, 670.0f };
    meter->corner[3] = (HuVecF) { 670.0f, 0.0f, 670.0f };
    mdlId = work->model[0];
    Hu3DModelAttrReset(mdlId, 1);
    Hu3DModelAttrSet(mdlId, 0x40000001);
    mdlId = work->model[1];
    Hu3DModelAttrReset(mdlId, 1);
    Hu3DModelAttrReset(mdlId, 0x40000001);
    mdlId = work->model[2];
    Hu3DModelAttrReset(mdlId, 1);
    Hu3DModelAttrReset(mdlId, 0x40000001);
    mdlId = work->model[40];
    Hu3DModelAttrReset(mdlId, 1);
    meter->grp = HuSprGrpCreate(3);
    for (i = 0; i < 2; i++) {
        anim = HuSprAnimRead(HuDataSelHeapReadNum(DATA_MAKE_NUM(0xA4, 0x37) + i, HU_MEMNUM_OVL, HEAP_MODEL));
        meter->spr[i] = HuSprCreate(anim, 100 - i * 2, 0);
        HuSprGrpMemberSet(meter->grp, i, meter->spr[i]);
        HuSprTPLvlSet(meter->grp, i, 0.75f);
    }
    HuSprPosSet(meter->grp, 0, 64.0f, 236.0f);
    HuSprAttrReset(meter->grp, 0, 4);
    HuSprPosSet(meter->grp, 1, 41.0f, 420.0f);
    HuSprAttrReset(meter->grp, 1, 4);
    meter->spr[2] = HuSprCreate(anim, 99, 0);
    HuSprGrpMemberSet(meter->grp, 2, meter->spr[2]);
    HuSprPosSet(meter->grp, 2, 41.0f, 420.0f);
    HuSprAttrSet(meter->grp, 2, 4);
    HuSprTPLvlSet(meter->grp, 2, 0.5f);
    meter->markOn = 0;
    meter->markPos = 400.0f * work->round;
    meter->count = work->round;
    meter->pos = 400.0f * work->round;
    meter->mode = 0;
    meter->state = 0;
    meter->timer = 0;
    meter->se = -1;
    fn_1_1A4C(meter, meter->pos);
}

void fn_1_1A4C(M786_METER *meter, float pos)
{
    float min = -2000.0f;
    float max = 10000.0f;
    float y;
    s32 i;

    for (i = 0; i < 10; i++) {
        if (pos >= min && pos < max) {
            Hu3DModelAttrReset(meter->mdl[i], 1);
            Hu3DModelPosSet(meter->mdl[i], 0.0f, -pos, 0.0f);
        }
        else {
            Hu3DModelAttrSet(meter->mdl[i], 1);
        }
        min += 4000.0f;
        max += 4000.0f;
    }
    Hu3DModelPosSet(meter->baseMdl, 0.0f, -pos, 0.0f);
    Hu3DModelPosSet(meter->ropeMdl, 0.0f, -pos, 0.0f);
    if (pos > 3000.0f) {
        for (y = pos; y > 2000.0f; y -= 4000.0f) { }
        if (pos < 38000.0f) {
            Hu3DModelPosSet(meter->wallMdl[0], 0.0f, -y, 0.0f);
            Hu3DModelAttrReset(meter->wallMdl[0], 1);
        }
        else {
            Hu3DModelAttrSet(meter->wallMdl[0], 1);
        }
        if (pos > 6000.0f) {
            Hu3DModelPosSet(meter->wallMdl[1], 0.0f, -y - 4000.0f, 0.0f);
            Hu3DModelAttrReset(meter->wallMdl[1], 1);
        }
    }
    else {
        Hu3DModelAttrSet(meter->wallMdl[0], 1);
        Hu3DModelAttrSet(meter->wallMdl[1], 1);
    }
    if (pos >= 15200.0f && pos <= 38000.0f) {
        Hu3DModelAttrReset(meter->topMdl, 1);
        Hu3DModelPosSet(meter->topMdl, 0.0f, -7000.0f * (pos - 15200.0f) / 22800.0f, 0.0f);
    }
    else {
        Hu3DModelAttrSet(meter->topMdl, 1);
    }
    HuSprPosSet(meter->grp, 1, 41.0f, 420.0f - 0.00875f * pos);
}

void fn_1_1D8C(M786_WORK *work, M786_METER *meter, s32 add)
{
    if (meter->state == 0) {
        if (meter->count + add > 100) {
            add = 100 - meter->count;
        }
        meter->state = 1;
        meter->add = add;
        meter->rest = 400.0f * add;
        meter->brake = 0.0f;
        meter->speed = 0.0f;
        meter->time = 0.0f;
        meter->timer = 15;
        meter->camX = work->cam.center.x;
        meter->camY = work->cam.center.y;
        meter->target = meter->pos + meter->rest;
        meter->mode = 1;
        Hu3DModelAttrReset(work->model[0], 0x40000002);
        Hu3DMotionSpeedSet(work->model[0], 0.001f);
        if (lbl_1_bss_18 != -1) {
            HuAudFXStop(lbl_1_bss_18);
            lbl_1_bss_18 = -1;
        }
        if (meter->se == -1) {
            meter->se = HuAudFXPlay(0x7BC);
        }
    }
}

void fn_1_1F04(M786_WORK *work)
{
    M786_METER *meter = &work->meter;

    if (meter->state != 0) {
        meter->state = 0;
        meter->count = meter->pos / 400.0f;
        meter->mode = 0;
        Hu3DModelAttrSet(work->model[0], 0x40000002);
        Hu3DModelAttrReset(work->model[1], 0x40000002);
        Hu3DMotionTimeSet(work->model[1], 0.0f);
        if (meter->se != -1) {
            HuAudFXStop(meter->se);
            meter->se = -1;
        }
        HuAudFXPlay(0x7BD);
    }
}

void fn_1_1FD0(M786_WORK *work, M786_METER *meter)
{
    float amp;

    switch (meter->mode) {
        case 0:
            if (meter->timer != 0) {
                meter->timer--;
                amp = 12.0f * fn_1_11750(meter->timer, 15);
                work->cam.center.y = meter->camY + amp * sin(M_PI * (meter->timer * 720 / 15) / 180.0);
                omCameraViewSetMulti(1, &work->cam);
            }
            break;
        case 1:
            meter->time += 1.0f;
            meter->speed = 33.333332f - 33.333332f * cos(M_PI * (90.0f * meter->time / 60.0f) / 180.0);
            if (meter->speed >= 33.333332f) {
                meter->speed = 33.333332f;
            }
            meter->brake += meter->speed;
            if (meter->time >= 60.0f) {
                meter->state = 2;
                meter->mode = 2;
            }
            Hu3DMotionSpeedSet(work->model[0], sin(M_PI * (90.0f * meter->time / 60.0f) / 180.0));
            break;
        case 3:
            meter->speed = 33.333332f - 33.333332f * cos(M_PI * (90.0f * meter->time / 60.0f) / 180.0);
            if (meter->time > 0.0f) {
                meter->time -= 1.0f;
            }
            else {
                meter->mode = 4;
            }
            Hu3DMotionSpeedSet(work->model[0], sin(M_PI * (90.0f * meter->time / 60.0f) / 180.0));
            break;
    }
    if (meter->mode != 0) {
        meter->pos += meter->speed;
        meter->rest -= meter->speed;
        meter->count = meter->pos / 400.0f;
        if (meter->rest < meter->brake && meter->mode < 3) {
            meter->state = 3;
            meter->mode = 3;
            Hu3DModelAttrReset(work->model[1], 0x40000002);
            Hu3DMotionTimeSet(work->model[1], 0.0f);
        }
        work->cam.center.y = meter->camY + 3.0f * meter->speed;
        omCameraViewSetMulti(1, &work->cam);
        if (meter->rest <= 0.0f) {
            meter->state = 0;
            meter->rest = 0.0f;
            meter->pos = meter->target;
            meter->count = meter->pos / 400.0f;
            meter->mode = 0;
            if (meter->count != 100) {
                fn_1_2D38(work);
            }
            meter->markPos = meter->pos;
            HuSprAttrSet(meter->grp, 2, 4);
            Hu3DModelAttrSet(work->model[0], 0x40000002);
            if (meter->se != -1) {
                HuAudFXStop(meter->se);
                meter->se = -1;
            }
            HuAudFXPlay(0x7BD);
        }
        fn_1_1A4C(meter, meter->pos);
    }
}

void fn_1_24EC(M786_WORK *work, s32 add)
{
    M786_METER *meter = &work->meter;

    meter->markTime = 0;
    meter->markOn = 1;
    meter->markTarget = meter->markPos + 400.0f * add;
    if (meter->markTarget > 40000.0f) {
        meter->markTarget = 40000.0f;
    }
}

void fn_1_257C(M786_WORK *work)
{
    M786_METER *meter = &work->meter;
    s32 add;
    float ofs;
    float scale;

    if (fn_1_2BCC(work) == 1 && meter->state == 0 && MgSeqModeGet() == 5) {
        add = fn_1_2C20(work);
        if (meter->state == 0) {
            if (meter->count + add > 100) {
                add = 100 - meter->count;
            }
            meter->state = 1;
            meter->add = add;
            meter->rest = 400.0f * add;
            meter->brake = 0.0f;
            meter->speed = 0.0f;
            meter->time = 0.0f;
            meter->timer = 15;
            meter->camX = work->cam.center.x;
            meter->camY = work->cam.center.y;
            meter->target = meter->pos + meter->rest;
            meter->mode = 1;
            Hu3DModelAttrReset(work->model[0], 0x40000002);
            Hu3DMotionSpeedSet(work->model[0], 0.001f);
            if (lbl_1_bss_18 != -1) {
                HuAudFXStop(lbl_1_bss_18);
                lbl_1_bss_18 = -1;
            }
            if (meter->se == -1) {
                meter->se = HuAudFXPlay(0x7BC);
            }
        }
    }
    if (meter->markOn == 1) {
        if (meter->markTime == 0) {
            HuSprAttrReset(meter->grp, 2, 4);
        }
        meter->markTime++;
        ofs = (meter->markTarget - meter->markPos) * fn_1_11858(meter->markTime, 15);
        HuSprPosSet(meter->grp, 2, 41.0f, 420.0f - 0.00875f * (meter->markPos + ofs));
        scale = 0.15 * sin(M_PI * (180.0f * fn_1_11750(meter->markTime, 15)) / 180.0);
        HuSprScaleSet(meter->grp, 2, 1.0f - scale, 1.0 + scale);
        if (meter->markTime == 15) {
            meter->markOn = 0;
            meter->markPos = meter->markTarget;
        }
    }
    fn_1_1FD0(work, meter);
}

void fn_1_2880(M786_WORK *work)
{
    M786_OBJ2 *obj;
    HU3D_MODELID mdlId;
    s32 i;
    s32 j;

    work->obj2[0].basePos = (HuVecF) { -475.0f, 350.0f, -475.0f };
    work->obj2[1].basePos = (HuVecF) { 475.0f, 350.0f, -475.0f };
    work->obj2[2].basePos = (HuVecF) { -475.0f, 350.0f, 475.0f };
    work->obj2[3].basePos = (HuVecF) { 475.0f, 350.0f, 475.0f };
    for (i = 0; i < 4; i++) {
        obj = &work->obj2[i];
        obj->no = i;
        obj->type = 0;
        obj->num = 0;
        obj->time = 0;
        obj->pos = obj->basePos;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->se = -1;
        for (j = 0; j < 10; j++) {
            if (i == 0) {
                mdlId = work->model[j + 30];
                obj->mdl[j] = mdlId;
            }
            else {
                mdlId = Hu3DModelLink(work->model[j + 30]);
                obj->mdl[j] = mdlId;
            }
            Hu3DModelAttrSet(mdlId, 1);
            Hu3DModelPosSetV(mdlId, &obj->pos);
            Hu3DModelScaleSetV(mdlId, &obj->scale);
            Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
            Hu3DModelShadowSet(mdlId);
        }
        mdlId = work->colMdl[i + 1];
        obj->baseMdl = mdlId;
        Hu3DModelPosSetV(mdlId, &obj->pos);
        Hu3DModelScaleSet(mdlId, obj->scale.x, obj->scale.y, obj->scale.z);
        fn_1_2B1C(work, obj, frandmod(10) + 1);
    }
}

void fn_1_2B1C(M786_WORK *work, M786_OBJ2 *obj, s32 num)
{
    obj->oldNum = obj->num;
    if (obj->oldNum == num) {
        obj->num = num + 1;
        if (obj->num > 10) {
            obj->num = 1;
        }
    }
    else {
        obj->num = num;
    }
    if (obj->oldNum != 0) {
        Hu3DModelAttrSet(obj->mdl[obj->oldNum - 1], 1);
    }
    Hu3DModelAttrReset(obj->mdl[obj->num - 1], 1);
}

s32 fn_1_2BCC(M786_WORK *work)
{
    s32 result = 1;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (work->obj2[i].type != 1) {
            result = 0;
            break;
        }
    }
    return result;
}

s32 fn_1_2C20(M786_WORK *work)
{
    s32 sum = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        sum += work->obj2[i].num;
    }
    return sum;
}

void fn_1_2C68(M786_WORK *work)
{
    M786_OBJ2 *obj;
    s32 i;

    for (i = 0; i < 4; i++) {
        obj = &work->obj2[i];
        if (obj->type == 2) {
            obj->type = 1;
            if (obj->se != -1) {
                HuAudFXStop(obj->se);
                obj->se = -1;
            }
        }
    }
}

void fn_1_2CEC(M786_WORK *work, M786_OBJ2 *obj)
{
    obj->type = 1;
    if (obj->se != -1) {
        HuAudFXStop(obj->se);
        obj->se = -1;
    }
}

void fn_1_2D38(M786_WORK *work)
{
    M786_OBJ2 *obj;
    s32 i;

    for (i = 0; i < 4; i++) {
        obj = &work->obj2[i];
        if (obj->type == 1 || obj->type == 0) {
            obj->type = 2;
            obj->time = 0;
            if (obj->se == -1) {
                obj->se = fn_1_12110(0x7BE, obj->mdl[0], 1);
            }
        }
    }
}

void fn_1_2DD4(M786_WORK *work, M786_OBJ2 *obj)
{
    s32 num;

    obj->time++;
    if (obj->time > 4) {
        obj->time = 0;
        num = frandmod(10) + 1;
        obj->oldNum = obj->num;
        if (obj->oldNum == num) {
            obj->num = num + 1;
            if (obj->num > 10) {
                obj->num = 1;
            }
        }
        else {
            obj->num = num;
        }
        if (obj->oldNum != 0) {
            Hu3DModelAttrSet(obj->mdl[obj->oldNum - 1], 1);
        }
        Hu3DModelAttrReset(obj->mdl[obj->num - 1], 1);
    }
}

void fn_1_2EAC(M786_WORK *work, s32 no)
{
    M786_OBJ2 *obj = &work->obj2[no];
    M786_METER *meter;
    s32 add;

    if (obj->type == 2) {
        obj->time = 0;
        obj->type = 3;
        omVibrate(work->player.no, 20, 7, 3);
        add = obj->num;
        meter = &work->meter;
        meter->markTime = 0;
        meter->markOn = 1;
        meter->markTarget = meter->markPos + 400.0f * add;
        if (meter->markTarget > 40000.0f) {
            meter->markTarget = 40000.0f;
        }
        if (obj->se != -1) {
            HuAudFXStop(obj->se);
            obj->se = -1;
        }
        fn_1_12110(0x7BF, obj->mdl[0], 1);
    }
}

void fn_1_2FDC(M786_WORK *work, M786_OBJ2 *obj)
{
    float s = sin(M_PI * (180.0 * fn_1_11750(obj->time, 15)) / 180.0);

    obj->scale.x = 1.0f + s;
    obj->scale.y = 1.0f - 0.5f * s;
    obj->scale.z = 1.0f + s;
    obj->pos = obj->basePos;
    obj->pos.y += 150.0f * (1.5f * s);
    Hu3DModelPosSetV(obj->mdl[obj->num - 1], &obj->pos);
    Hu3DModelScaleSetV(obj->mdl[obj->num - 1], &obj->scale);
    Hu3DModelPosSetV(obj->baseMdl, &obj->pos);
    Hu3DModelScaleSet(obj->baseMdl, obj->scale.x, obj->scale.y, obj->scale.z);
    obj->time++;
    if (obj->time > 15) {
        obj->type = 1;
        if (obj->se != -1) {
            HuAudFXStop(obj->se);
            obj->se = -1;
        }
    }
}

void fn_1_317C(M786_WORK *work)
{
    M786_OBJ2 *obj;
    s32 num;
    float s;
    s32 i;

    for (i = 0; i < 4; i++) {
        obj = &work->obj2[i];
        switch (obj->type) {
            case 2:
                obj->time++;
                if (obj->time > 4) {
                    obj->time = 0;
                    num = frandmod(10) + 1;
                    obj->oldNum = obj->num;
                    if (obj->oldNum == num) {
                        obj->num = num + 1;
                        if (obj->num > 10) {
                            obj->num = 1;
                        }
                    }
                    else {
                        obj->num = num;
                    }
                    if (obj->oldNum != 0) {
                        Hu3DModelAttrSet(obj->mdl[obj->oldNum - 1], 1);
                    }
                    Hu3DModelAttrReset(obj->mdl[obj->num - 1], 1);
                }
                break;
            case 3:
                s = sin(M_PI * (180.0 * fn_1_11750(obj->time, 15)) / 180.0);
                obj->scale.x = 1.0f + s;
                obj->scale.y = 1.0f - 0.5f * s;
                obj->scale.z = 1.0f + s;
                obj->pos = obj->basePos;
                obj->pos.y += 150.0f * (1.5f * s);
                Hu3DModelPosSetV(obj->mdl[obj->num - 1], &obj->pos);
                Hu3DModelScaleSetV(obj->mdl[obj->num - 1], &obj->scale);
                Hu3DModelPosSetV(obj->baseMdl, &obj->pos);
                Hu3DModelScaleSet(obj->baseMdl, obj->scale.x, obj->scale.y, obj->scale.z);
                obj->time++;
                if (obj->time > 15) {
                    obj->type = 1;
                    if (obj->se != -1) {
                        HuAudFXStop(obj->se);
                        obj->se = -1;
                    }
                }
                break;
        }
        fn_1_3430(work, obj);
    }
}

void fn_1_3430(M786_WORK *work, M786_OBJ2 *obj)
{
    M786_OBJ *o;
    HuVecF max;
    HuVecF min;
    s32 i;

    min.x = obj->pos.x - 75.0f * obj->scale.x;
    max.x = obj->pos.x + 75.0f * obj->scale.x;
    min.y = obj->pos.y - 75.0f * obj->scale.y;
    max.y = obj->pos.y + 75.0f * obj->scale.y;
    min.z = obj->pos.z - 75.0f * obj->scale.z;
    max.z = obj->pos.z + 75.0f * obj->scale.z;
    for (i = 0; i < 12; i++) {
        o = &work->obj[i];
        switch (o->type) {
            case 1:
                if (fn_1_9840(min, max, o->pos, 50.0f) == 1) {
                    o->flag |= 1 << (obj->no + 19);
                }
                break;
            case 3:
                if (o->state < 2) {
                    if (fn_1_9840(min, max, o->pos, 50.0f) == 1) {
                        o->flag |= 1 << (obj->no + 19);
                    }
                }
                break;
        }
    }
}

void fn_1_36A8(M786_WORK *work)
{
    M786_KOOPA *koopa;
    HU3D_MODELID mdlId;
    s32 mdlNo;
    s32 i;
    s32 j;
    HuVecF pos[2] = { { 0.0f, 0.0f, -1000.0f }, { 0.0f, 0.0f, 1000.0f } };
    HuVecF rot[2] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, -180.0f, 0.0f } };
    s32 border[2] = { 0, 0 };

    for (i = 0; i < 2; i++) {
        koopa = &work->koopa[i];
        koopa->no = i;
        if (i == 0) {
            mdlNo = 16;
        }
        else {
            mdlNo = 17;
        }
        mdlId = work->model[mdlNo];
        koopa->mdl = mdlId;
        Hu3DModelAttrReset(mdlId, 1);
        Hu3DModelAttrReset(mdlId, 0x40000002);
        Hu3DModelAttrSet(mdlId, 0x40000001);
        if (i == 0) {
            Hu3DMotionSet(mdlId, work->koopaMot[0]);
        }
        else {
            Hu3DMotionSet(mdlId, work->koopaMot[4]);
        }
        if (i == 0) {
            mdlId = work->model[19];
            koopa->hookMdl = mdlId;
        }
        else if (i == 1) {
            mdlId = work->model[18];
            koopa->hookMdl = mdlId;
        }
        else {
            mdlId = Hu3DModelLink(work->model[18]);
            koopa->hookMdl = mdlId;
        }
        Hu3DModelAttrReset(mdlId, 0x40000002);
        Hu3DModelAttrSet(mdlId, 0x40000001);
        if (i == 0) {
            Hu3DModelHookSet(mdlId, lbl_1_data_124, koopa->mdl);
            Hu3DModelPosSet(koopa->mdl, 0.0f, -50.0f, -50.0f);
        }
        else {
            Hu3DModelHookSet(mdlId, lbl_1_data_12A, koopa->mdl);
        }
        Hu3DModelPosSetV(mdlId, &pos[i]);
        Hu3DModelRotSetV(mdlId, &rot[i]);
        for (j = 0; j < 3; j++) {
            if (i == 0) {
                koopa->subMdl[j] = work->model[j + 20];
            }
            else {
                koopa->subMdl[j] = Hu3DModelLink(work->model[j + 20]);
            }
            Hu3DModelAttrSet(koopa->subMdl[j], 1);
            Hu3DModelAttrReset(koopa->subMdl[j], 0x40000001);
            Hu3DModelAttrReset(koopa->subMdl[j], 0x40000002);
            Hu3DModelPosSetV(koopa->subMdl[j], &pos[i]);
            Hu3DModelRotSetV(koopa->subMdl[j], &rot[i]);
            if (j == 0) {
                Hu3DMotionTimeSet(koopa->subMdl[j], 14.0f);
            }
        }
        koopa->mot = work->koopaMot;
        koopa->oldPos = pos[i];
        koopa->basePos = koopa->oldPos;
        koopa->pos = koopa->basePos;
        koopa->targetRot = rot[i];
        koopa->rot = koopa->targetRot;
        koopa->rotY = koopa->rot.y;
        koopa->unk9C = 0;
        koopa->unkA0 = 0;
        koopa->radius = 50.0f;
        koopa->item = -1;
        koopa->shakeOn = 0;
        if (koopa->no == 0 || koopa->no == 2) {
            koopa->dir = 1;
        }
        else {
            koopa->dir = -1;
        }
        koopa->speed = 0.0f;
        if (work->meter.count >= border[i]) {
            koopa->mode = 1;
            Hu3DModelAttrReset(koopa->hookMdl, 1);
            Hu3DModelAttrReset(koopa->subMdl[0], 1);
        }
        else {
            koopa->mode = 0;
            Hu3DModelAttrSet(koopa->hookMdl, 1);
            Hu3DModelAttrSet(koopa->subMdl[0], 1);
        }
        koopa->timer = frandmod(240);
        fn_1_7884(work, koopa);
    }
}

void fn_1_3B58(M786_WORK *work)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        fn_1_3BB0(work, &work->koopa[i]);
    }
}

void fn_1_3BB0(M786_WORK *work, M786_KOOPA *koopa)
{
    if (koopa->mode != 0 && koopa->mode != 1 && koopa->mode != 8) {
        koopa->mode = 1;
        koopa->radius = 50.0f;
        if (koopa->speed > 0.0f) {
            koopa->sub = 0;
        }
        else {
            koopa->speed = 0.0f;
            koopa->sub = 1;
        }
    }
}

void fn_1_3C2C(M786_WORK *work, M786_KOOPA *koopa)
{
    float base;
    float pos;
    HuVecF ofs;
    Mtx mtx;

    fn_1_3DB4(koopa);
    if (koopa->no < 2) {
        base = koopa->pos.x;
    }
    else {
        base = koopa->pos.z;
    }
    pos = base;
    if (koopa->speed > 0.0f) {
        koopa->speed -= 0.44444445f;
        pos += koopa->speed * koopa->dir;
        if (koopa->no < 2) {
            koopa->pos.x = pos;
        }
        else {
            koopa->pos.z = pos;
        }
    }
    else {
        koopa->speed = 0.0f;
        koopa->sub = 1;
    }
    ofs = (HuVecF) { 0.0f, 0.0f, 100.0f };
    MTXRotRad(mtx, 'Y', MTXDegToRad(koopa->rotY));
    MTXMultVec(mtx, &ofs, &ofs);
    VECAdd(&koopa->pos, &ofs, &koopa->headPos);
}

void fn_1_3DB4(M786_KOOPA *koopa)
{
    koopa->pos.y = koopa->basePos.y + 25.0 * sin(M_PI * (360.0f * fn_1_11750(koopa->timer, 240)) / 180.0);
    if (koopa->timer < 240) {
        koopa->timer++;
    }
    else {
        koopa->timer = 0;
    }
}

void fn_1_3E60(M786_WORK *work, M786_KOOPA *koopa)
{
    if (koopa->mode == 0) {
        koopa->mode = 8;
        koopa->sub = 0;
        koopa->moveTime = 0;
        koopa->moveEnd = koopa->basePos;
        koopa->moveStart = koopa->moveEnd;
        koopa->pos = koopa->moveStart;
        koopa->pos.y = koopa->basePos.y + 25.0 * sin(M_PI * (360.0f * fn_1_11750(koopa->timer, 240)) / 180.0);
        if (koopa->timer < 240) {
            koopa->timer++;
        }
        else {
            koopa->timer = 0;
        }
        koopa->moveEnd.y = koopa->pos.y;
        switch (koopa->no) {
            case 1:
                koopa->moveStart.x = koopa->moveEnd.x = -work->koopa[0].pos.x;
                koopa->dir = work->koopa[0].dir * -1;
                break;
            case 2:
                koopa->moveStart.z = koopa->moveEnd.z = work->koopa[0].pos.x;
                koopa->dir = work->koopa[0].dir;
                break;
            case 3:
                koopa->moveStart.z = koopa->moveEnd.z = -work->koopa[0].pos.x;
                koopa->dir = work->koopa[0].dir * -1;
                break;
        }
        koopa->moveStart.y = -3000.0f;
    }
}

void fn_1_4018(M786_WORK *work, M786_KOOPA *koopa)
{
    HuVecF ofs;
    Mtx mtx;
    float t;

    switch (koopa->sub) {
        case 0:
            Hu3DModelAttrReset(koopa->hookMdl, 1);
            Hu3DModelAttrReset(koopa->subMdl[0], 1);
            koopa->sub++;
        case 1:
            ofs = (HuVecF) { 0.0f, 0.0f, 100.0f };
            MTXRotRad(mtx, 'Y', MTXDegToRad(koopa->rotY));
            MTXMultVec(mtx, &ofs, &ofs);
            VECAdd(&koopa->pos, &ofs, &koopa->headPos);
            t = fn_1_11858(koopa->moveTime, 120);
            koopa->pos = fn_1_119B8(t, &koopa->moveStart, &koopa->moveEnd);
            koopa->moveTime++;
            if (koopa->moveTime > 120) {
                koopa->sub++;
            }
            break;
        case 2:
            koopa->mode = 2;
            if (koopa->mode != 0 && koopa->mode != 1 && koopa->mode != 8) {
                koopa->mode = 1;
                koopa->radius = 50.0f;
                if (koopa->speed > 0.0f) {
                    koopa->sub = 0;
                }
                else {
                    koopa->speed = 0.0f;
                    koopa->sub = 1;
                }
            }
            break;
    }
}

void fn_1_4204(M786_WORK *work)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        fn_1_425C(work, &work->koopa[i]);
    }
}

void fn_1_425C(M786_WORK *work, M786_KOOPA *koopa)
{
    if (koopa->mode == 1) {
        koopa->mode = 2;
        koopa->sub = 0;
        koopa->speed = 0.0f;
        koopa->radius = 50.0f;
    }
}

void fn_1_429C(M786_WORK *work, M786_KOOPA *koopa)
{
    float base;
    float pos;
    HuVecF ofs;
    Mtx mtx;

    switch (koopa->sub) {
        case 0:
            koopa->pos.y = koopa->basePos.y + 25.0 * sin(M_PI * (360.0f * fn_1_11750(koopa->timer, 240)) / 180.0);
            if (koopa->timer < 240) {
                koopa->timer++;
            }
            else {
                koopa->timer = 0;
            }
            if (koopa->no < 2) {
                base = koopa->pos.x;
            }
            else {
                base = koopa->pos.z;
            }
            pos = base;
            if ((koopa->dir == 1 && pos > 400.0f) || (koopa->dir == -1 && pos < -400.0f)) {
                koopa->speed -= 0.22222222f;
                if (koopa->speed <= 0.0f) {
                    koopa->dir *= -1;
                    koopa->speed = 0.0f;
                }
            }
            else if (koopa->speed < 6.6666665f) {
                koopa->speed += 0.22222222f;
            }
            else {
                koopa->speed = 6.6666665f;
            }
            pos += koopa->speed * koopa->dir;
            if (koopa->no < 2) {
                koopa->pos.x = pos;
            }
            else {
                koopa->pos.z = pos;
            }
            koopa->headPos.x = koopa->headPos.z = 0.0f;
            koopa->headPos.y = koopa->pos.y;
            ofs = (HuVecF) { 0.0f, 0.0f, 1100.0f };
            MTXRotRad(mtx, 'Y', MTXDegToRad(koopa->rotY));
            MTXMultVec(mtx, &ofs, &ofs);
            VECAdd(&koopa->basePos, &ofs, &koopa->headPos);
            if (koopa->unkA0 == 1) {
                fn_1_5C8C(work, koopa);
            }
            break;
    }
}

void fn_1_4574(M786_WORK *work, M786_KOOPA *koopa, s32 a, s32 b)
{
    if (koopa->mode == 1) {
        koopa->mode = 3;
        koopa->sub = 0;
        koopa->unkC0 = a;
        koopa->unkC4 = b;
        koopa->radius = 15.0f;
    }
}

void fn_1_45AC(M786_WORK *work, M786_KOOPA *koopa)
{
    HuVecF dir;
    float dist;

    switch (koopa->sub) {
        case 0:
            koopa->pos.y = koopa->basePos.y + 25.0 * sin(M_PI * (360.0f * fn_1_11750(koopa->timer, 240)) / 180.0);
            if (koopa->timer < 240) {
                koopa->timer++;
            }
            else {
                koopa->timer = 0;
            }
            koopa->headPos = work->player.mgp->actor->pos;
            VECSubtract(&koopa->headPos, &koopa->pos, &dir);
            dist = VECMag(&dir);
            koopa->headPos.y = koopa->pos.y + dist * dist / 8000.0f;
            koopa->unkC0--;
            if (koopa->unkC0 == 0) {
                koopa->unk9C = 1;
                koopa->sub++;
            }
            break;
        case 1:
            if (fn_1_82B8(work, koopa) == 0) {
                break;
            }
            VECSubtract(&koopa->headPos, &koopa->pos, &dir);
            VECNormalize(&dir, &dir);
            VECScale(&dir, &koopa->recoil, 25.0f);
            koopa->recoilPos = koopa->pos;
            koopa->unkC0 = 0;
            koopa->sub++;
            fn_1_12110(0x7C1, koopa->hookMdl, 1);
        case 2:
            koopa->unkC0 = 0;
            koopa->sub++;
        case 3:
            if (koopa->unkC0 <= 16) {
                koopa->unkC0++;
                koopa->pos.x = koopa->recoilPos.x - koopa->recoil.x * sin(M_PI * (180.0f * fn_1_11750(koopa->unkC0, 16)) / 180.0);
                koopa->pos.y = koopa->recoilPos.y - koopa->recoil.y * sin(M_PI * (180.0f * fn_1_11750(koopa->unkC0, 16)) / 180.0);
                koopa->pos.z = koopa->recoilPos.z - koopa->recoil.z * sin(M_PI * (180.0f * fn_1_11750(koopa->unkC0, 16)) / 180.0);
                break;
            }
            koopa->pos = koopa->recoilPos;
            koopa->unk9C = 0;
            koopa->sub++;
        case 4:
            koopa->unkC4--;
            if (koopa->unkC4 != 0) {
                koopa->unkC0 = 16;
                koopa->sub = 0;
            }
            else if (koopa->mode != 0 && koopa->mode != 1 && koopa->mode != 8) {
                koopa->mode = 1;
                koopa->radius = 50.0f;
                if (koopa->speed > 0.0f) {
                    koopa->sub = 0;
                }
                else {
                    koopa->speed = 0.0f;
                    koopa->sub = 1;
                }
            }
            break;
    }
    switch (koopa->sub) {
        case 0:
        case 1:
        case 4:
            if (koopa->unkA0 == 1) {
                fn_1_5C8C(work, koopa);
            }
            break;
    }
}

void fn_1_49F8(M786_WORK *work)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        fn_1_4A50(work, &work->koopa[i]);
    }
}

void fn_1_4A50(M786_WORK *work, M786_KOOPA *koopa)
{
    if (koopa->mode == 1) {
        koopa->mode = 4;
        koopa->sub = 0;
        koopa->radius = 8.0f;
    }
}

void fn_1_4A80(M786_WORK *work, M786_KOOPA *koopa)
{
    HuVecF ofs;
    Mtx mtx;
    float diff;

    koopa->pos.y = koopa->basePos.y + 25.0 * sin(M_PI * (360.0f * fn_1_11750(koopa->timer, 240)) / 180.0);
    if (koopa->timer < 240) {
        koopa->timer++;
    }
    else {
        koopa->timer = 0;
    }
    ofs = (HuVecF) { 0.0f, 0.0f, 1100.0f };
    MTXRotRad(mtx, 'Y', MTXDegToRad(koopa->rotY));
    MTXMultVec(mtx, &ofs, &ofs);
    VECAdd(&koopa->pos, &ofs, &koopa->headPos);
    switch (koopa->sub) {
        case 0:
            diff = koopa->rot.y - koopa->rotY;
            if (fabs(diff) < 0.01f) {
                koopa->sub++;
            }
            break;
        case 1:
            koopa->target = fn_1_8F5C(work, koopa);
            if (koopa->target != NULL) {
                if (koopa->pos.x >= 0.0f) {
                    koopa->dir = 1;
                }
                else {
                    koopa->dir = -1;
                }
                koopa->unkD0 = 0;
                fn_1_12110(0x7C5, koopa->hookMdl, 1);
                koopa->sub++;
            }
            break;
        case 2:
            koopa->unkD0++;
            if (koopa->unkD0 > 83) {
                if ((koopa->dir == 1 && koopa->pos.x > 400.0f) || (koopa->dir == -1 && koopa->pos.x < -400.0f)) {
                    koopa->speed -= 0.11111111f;
                    if (koopa->speed <= 0.0f) {
                        koopa->dir *= -1;
                        koopa->speed = 0.0f;
                    }
                }
                else if (koopa->speed < 1.6666666f) {
                    koopa->speed += 0.11111111f;
                }
                else {
                    koopa->speed = 1.6666666f;
                }
                koopa->pos.x += koopa->speed * koopa->dir;
            }
            if (koopa->target->type == 0) {
                if (koopa->mode != 0 && koopa->mode != 1 && koopa->mode != 8) {
                    koopa->mode = 1;
                    koopa->radius = 50.0f;
                    if (koopa->speed > 0.0f) {
                        koopa->sub = 0;
                    }
                    else {
                        koopa->speed = 0.0f;
                        koopa->sub = 1;
                    }
                }
            }
            break;
    }
    switch (koopa->sub) {
        case 0:
            if (koopa->unkA0 == 1) {
                fn_1_5C8C(work, koopa);
            }
            break;
    }
}

void fn_1_4EA8(M786_WORK *work, M786_KOOPA *koopa, s32 a, s32 b)
{
    if (koopa->mode == 1) {
        koopa->mode = 5;
        koopa->sub = 0;
        koopa->unkC8 = a;
        koopa->unkCC = b;
        koopa->radius = 15.0f;
    }
}

void fn_1_4EE0(M786_WORK *work, M786_KOOPA *koopa)
{
    HuVecF dir;

    switch (koopa->sub) {
        case 0:
            koopa->pos.y = koopa->basePos.y + 25.0 * sin(M_PI * (360.0f * fn_1_11750(koopa->timer, 240)) / 180.0);
            if (koopa->timer < 240) {
                koopa->timer++;
            }
            else {
                koopa->timer = 0;
            }
            koopa->headPos = work->player.mgp->actor->pos;
            koopa->headPos.y = koopa->pos.y;
            koopa->unkC8--;
            if (koopa->unkC8 == 0) {
                koopa->unk9C = 1;
                koopa->sub++;
            }
            break;
        case 1:
            if (fn_1_9DF0(work, koopa) == 0) {
                break;
            }
            VECSubtract(&koopa->headPos, &koopa->pos, &dir);
            VECNormalize(&dir, &dir);
            VECScale(&dir, &koopa->recoil, 25.0f);
            koopa->recoilPos = koopa->pos;
            koopa->unkC8 = 0;
            koopa->sub++;
            fn_1_12110(0x7C3, koopa->hookMdl, 1);
        case 2:
            koopa->unkC8 = 0;
            koopa->sub++;
        case 3:
            if (koopa->unkC8 <= 16) {
                koopa->unkC8++;
                koopa->pos.x = koopa->recoilPos.x - koopa->recoil.x * sin(M_PI * (180.0f * fn_1_11750(koopa->unkC8, 16)) / 180.0);
                koopa->pos.y = koopa->recoilPos.y - koopa->recoil.y * sin(M_PI * (180.0f * fn_1_11750(koopa->unkC8, 16)) / 180.0);
                koopa->pos.z = koopa->recoilPos.z - koopa->recoil.z * sin(M_PI * (180.0f * fn_1_11750(koopa->unkC8, 16)) / 180.0);
                break;
            }
            koopa->pos = koopa->recoilPos;
            koopa->unk9C = 0;
            koopa->sub++;
        case 4:
            koopa->unkCC--;
            if (koopa->unkCC != 0) {
                koopa->unkC8 = 16;
                koopa->sub = 0;
            }
            else if (koopa->mode != 0 && koopa->mode != 1 && koopa->mode != 8) {
                koopa->mode = 1;
                koopa->radius = 50.0f;
                if (koopa->speed > 0.0f) {
                    koopa->sub = 0;
                }
                else {
                    koopa->speed = 0.0f;
                    koopa->sub = 1;
                }
            }
            break;
    }
    switch (koopa->sub) {
        case 0:
        case 1:
        case 4:
            if (koopa->unkA0 == 1) {
                fn_1_5C8C(work, koopa);
            }
            break;
    }
}

void fn_1_52E8(M786_WORK *work, HuVecF *target)
{
    M786_KOOPA *koopa = &work->koopa[0];
    M786_KOOPA *other;
    float diff;
    s32 dir;
    s32 i;

    koopa->moveEnd = koopa->pos;
    koopa->moveStart = koopa->moveEnd;
    koopa->moveStart.x = target->x;
    koopa->mode = 6;
    koopa->sub = 0;
    koopa->moveTime2 = 0;
    diff = fabs(koopa->pos.x - target->x);
    koopa->moveMax = (s32)(30.0f * fn_1_11750(diff, 1045)) + 30;
    if (koopa->pos.x < target->x) {
        dir = 1;
    }
    else {
        dir = -1;
    }
    koopa->dir = dir;
    for (i = 1; i < 2; i++) {
        other = &work->koopa[i];
        if (other->mode == 2 || other->mode == 1) {
            other->moveEnd = other->pos;
            other->moveStart = other->moveEnd;
            switch (i) {
                case 1:
                    other->moveStart.x = -koopa->moveStart.x;
                    other->dir = koopa->dir * -1;
                    break;
                case 2:
                    other->moveStart.z = koopa->moveStart.x;
                    other->dir = koopa->dir;
                    break;
                case 3:
                    other->moveStart.z = -koopa->moveStart.x;
                    other->dir = koopa->dir * -1;
                    break;
            }
            other->mode = 6;
            other->sub = 0;
            other->moveTime2 = 0;
            other->moveMax = koopa->moveMax;
        }
    }
}

void fn_1_5514(M786_WORK *work, M786_KOOPA *koopa)
{
    HuVecF ofs;
    Mtx mtx;
    float t;

    switch (koopa->sub) {
        case 0:
            ofs = (HuVecF) { 0.0f, 0.0f, 800.0f };
            MTXRotRad(mtx, 'Y', MTXDegToRad(koopa->rotY));
            MTXMultVec(mtx, &ofs, &ofs);
            VECAdd(&koopa->moveStart, &ofs, &koopa->headPos);
            koopa->headPos.y = koopa->pos.y;
            t = fn_1_118F8(koopa->moveTime2, koopa->moveMax);
            koopa->pos = fn_1_119B8(t, &koopa->moveEnd, &koopa->moveStart);
            koopa->pos.y = koopa->basePos.y + 25.0 * sin(M_PI * (360.0f * fn_1_11750(koopa->timer, 240)) / 180.0);
            if (koopa->timer < 240) {
                koopa->timer++;
            }
            else {
                koopa->timer = 0;
            }
            koopa->moveTime2++;
            if (koopa->moveTime2 > koopa->moveMax) {
                if (koopa->mode != 0 && koopa->mode != 1 && koopa->mode != 8) {
                    koopa->mode = 1;
                    koopa->radius = 50.0f;
                    if (koopa->speed > 0.0f) {
                        koopa->sub = 0;
                    }
                    else {
                        koopa->speed = 0.0f;
                        koopa->sub = 1;
                    }
                }
            }
            break;
    }
}

void fn_1_573C(M786_WORK *work, s32 item)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        fn_1_579C(work, &work->koopa[i], item);
    }
}

void fn_1_579C(M786_WORK *work, M786_KOOPA *koopa, s32 item)
{
    if (koopa->mode == 1 && koopa->item != item) {
        koopa->nextItem = item;
        koopa->mode = 7;
        if (koopa->item == -1) {
            koopa->sub = 10;
        }
        else {
            koopa->sub = 0;
        }
    }
}

void fn_1_57E4(M786_WORK *work, M786_KOOPA *koopa)
{
    HuVecF ofs;
    Mtx mtx;
    float t;
    s32 no;

    koopa->pos.y = koopa->basePos.y + 25.0 * sin(M_PI * (360.0f * fn_1_11750(koopa->timer, 240)) / 180.0);
    if (koopa->timer < 240) {
        koopa->timer++;
    }
    else {
        koopa->timer = 0;
    }
    ofs = (HuVecF) { 0.0f, 0.0f, 1100.0f };
    MTXRotRad(mtx, 'Y', MTXDegToRad(koopa->rotY));
    MTXMultVec(mtx, &ofs, &ofs);
    VECAdd(&koopa->pos, &ofs, &koopa->headPos);
    switch (koopa->sub) {
        case 0:
            Hu3DModelAttrReset(koopa->subMdl[0], 0x40000004);
            Hu3DModelAttrReset(koopa->subMdl[0], 0x40000002);
            koopa->itemTime = 0;
            koopa->sub++;
            break;
        case 1:
            t = fn_1_11750(koopa->itemTime, 15);
            Hu3DModelScaleSet(koopa->subMdl[1], 1.0f, 1.0f, 1.0 - t);
            Hu3DModelScaleSet(koopa->subMdl[2], 1.0f, 1.0f, 1.0 - t);
            koopa->itemTime++;
            if (koopa->itemTime > 15) {
                Hu3DModelAttrSet(koopa->subMdl[1], 1);
                Hu3DModelAttrSet(koopa->subMdl[2], 1);
                koopa->sub++;
            }
            break;
        case 2:
            if (Hu3DMotionEndCheck(koopa->subMdl[0]) == 1) {
                if (koopa->nextItem == -1) {
                    koopa->item = koopa->nextItem;
                    koopa->sub = 20;
                }
                else {
                    koopa->sub = 10;
                }
            }
            break;
        case 10:
            Hu3DModelAttrSet(koopa->subMdl[0], 0x40000004);
            Hu3DModelAttrReset(koopa->subMdl[0], 0x40000002);
            koopa->itemTime = 0;
            if (koopa->nextItem == 0) {
                no = 2;
            }
            else {
                no = 1;
            }
            Hu3DModelAttrReset(koopa->subMdl[no], 1);
            Hu3DModelScaleSet(koopa->subMdl[1], 1.0f, 1.0f, 0.01f);
            Hu3DModelScaleSet(koopa->subMdl[2], 1.0f, 1.0f, 0.01f);
            koopa->sub++;
            break;
        case 11:
            t = fn_1_11750(koopa->itemTime, 15);
            Hu3DModelScaleSet(koopa->subMdl[1], 1.0f, 1.0f, t);
            Hu3DModelScaleSet(koopa->subMdl[2], 1.0f, 1.0f, t);
            koopa->itemTime++;
            if (koopa->itemTime > 15) {
                koopa->sub++;
            }
            break;
        case 12:
            if (Hu3DMotionEndCheck(koopa->subMdl[0]) == 1) {
                koopa->item = koopa->nextItem;
                koopa->sub = 20;
            }
            break;
        case 20:
            if (koopa->mode != 0 && koopa->mode != 1 && koopa->mode != 8) {
                koopa->mode = 1;
                koopa->radius = 50.0f;
                if (koopa->speed > 0.0f) {
                    koopa->sub = 0;
                }
                else {
                    koopa->speed = 0.0f;
                    koopa->sub = 1;
                }
            }
            break;
    }
}

void fn_1_5C54(M786_WORK *work)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        work->koopa[i].unkA0 = 1;
    }
}

void fn_1_5C8C(M786_WORK *work, M786_KOOPA *koopa)
{
    koopa->unk9C = 0;
    if (koopa->mode != 0 && koopa->mode != 1 && koopa->mode != 8) {
        koopa->mode = 1;
        koopa->radius = 50.0f;
        if (koopa->speed > 0.0f) {
            koopa->sub = 0;
        }
        else {
            koopa->speed = 0.0f;
            koopa->sub = 1;
        }
    }
}

void fn_1_5D10(M786_KOOPA *koopa, s32 max, float amp)
{
    koopa->shakeOn = 1;
    koopa->shakeMax = max;
    koopa->shakeTime = 0;
    koopa->shakeAmp = amp;
}

HuVecF fn_1_5D2C(M786_KOOPA *koopa)
{
    HuVecF pos = koopa->pos;
    float amp;

    if (koopa->shakeOn == 0) {
        return pos;
    }
    koopa->shakeTime++;
    amp = koopa->shakeAmp * sin(M_PI * (90.0f + 90.0f * fn_1_11750(koopa->shakeTime, koopa->shakeMax)) / 180.0);
    pos.x += amp * sin(M_PI * (koopa->shakeTime * 45) / 180.0);
    pos.y += (0.5f * amp) * sin(M_PI * (koopa->shakeTime * 90) / 180.0);
    if (koopa->shakeTime >= koopa->shakeMax) {
        koopa->shakeOn = 0;
    }
    return pos;
}

void fn_1_5F20(M786_WORK *work, M786_KOOPA *koopa)
{
    koopa->mode = 10;
    koopa->sub = 0;
    koopa->unkE8 = 0;
    koopa->headPos = koopa->pos;
    koopa->headPos.y -= 500.0f;
    koopa->headPos.x -= 50.0f;
}

void fn_1_5F84(M786_WORK *work, M786_KOOPA *koopa)
{
    float t;

    switch (koopa->sub) {
        case 0:
            koopa->pos.y = koopa->basePos.y + 25.0 * sin(M_PI * (360.0f * fn_1_11750(koopa->timer, 240)) / 180.0);
            if (koopa->timer < 240) {
                koopa->timer++;
            }
            else {
                koopa->timer = 0;
            }
            t = fn_1_117A8(koopa->unkE8, 120);
            koopa->pos.y -= 800.0f * t;
            koopa->unkE8++;
            if (koopa->unkE8 > 120) {
                Hu3DModelAttrSet(koopa->hookMdl, 1);
                Hu3DModelAttrSet(koopa->subMdl[0], 1);
                Hu3DModelAttrSet(koopa->subMdl[1], 1);
                Hu3DModelAttrSet(koopa->subMdl[2], 1);
                koopa->sub++;
            }
            break;
        case 1:
            break;
    }
}

void fn_1_60DC(M786_WORK *work, M786_KOOPA *koopa)
{
    koopa->mode = 11;
    koopa->headPos = koopa->pos;
    1000.0f + koopa->headPos.x;
    koopa->headPos.y -= 200.0f;
    koopa->headPos.z -= 10.0f;
    koopa->basePos = koopa->pos;
    koopa->sub = 0;
    koopa->unkEC = 0;
}

void fn_1_616C(M786_WORK *work, M786_KOOPA *koopa)
{
    float t;

    switch (koopa->sub) {
        case 0:
            t = fn_1_118F8(koopa->unkEC, 60);
            koopa->pos.x = koopa->basePos.x - 400.0f * t;
            t = fn_1_117A8(koopa->unkEC, 60);
            koopa->pos.y = koopa->basePos.y + 160.0f * t;
            koopa->unkEC++;
            if (koopa->unkEC > 60) {
                koopa->unkEC = 0;
                koopa->basePos = koopa->pos;
                koopa->sub++;
            }
            break;
        case 1:
            t = fn_1_117A8(koopa->unkEC, 60);
            koopa->pos.x = koopa->basePos.x + 1500.0f * t;
            t = fn_1_11858(koopa->unkEC, 60);
            koopa->pos.y = koopa->basePos.y + 160.0f * t;
            koopa->headPos = koopa->pos;
            koopa->headPos.x += 1000.0f;
            koopa->headPos.y -= 280.0f;
            koopa->headPos.z -= 10.0f;
            koopa->unkEC++;
            if (koopa->unkEC > 60) {
                koopa->sub++;
            }
            break;
    }
}

void fn_1_633C(M786_WORK *work, M786_KOOPA *koopa)
{
    koopa->mode = 12;
    koopa->sub = 0;
    koopa->unkEC = 0;
    koopa->basePos = (HuVecF) { 0.0f, 0.0f, -1000.0f };
    koopa->moveStart = (HuVecF) { 0.0f, 0.0f, -1000.0f };
    koopa->moveEnd = (HuVecF) { 2500.0f, 200.0f, -1000.0f };
    koopa->rotY = 0.0f;
    koopa->rot = (HuVecF) { 0.0f, -90.0f, 0.0f };
    koopa->headPos = (HuVecF) { 0.0f, 0.0f, -0.0f };
    koopa->speed = 0.0f;
    koopa->radius = 15.0f;
}

void fn_1_64DC(M786_WORK *work, M786_KOOPA *koopa)
{
    float t;

    switch (koopa->sub) {
        case 0:
            koopa->unkEC++;
            t = fn_1_11858(koopa->unkEC, 90);
            koopa->pos = fn_1_119B8(t, &koopa->moveEnd, &koopa->moveStart);
            koopa->pos.y = koopa->basePos.y + 25.0 * sin(M_PI * (360.0f * fn_1_11750(koopa->timer, 240)) / 180.0);
            if (koopa->timer < 240) {
                koopa->timer++;
            }
            else {
                koopa->timer = 0;
            }
            if (koopa->unkEC > 90) {
                koopa->sub++;
            }
            break;
        case 1:
            if (koopa->mode != 0 && koopa->mode != 1 && koopa->mode != 8) {
                koopa->mode = 1;
                koopa->radius = 50.0f;
                if (koopa->speed > 0.0f) {
                    koopa->sub = 0;
                }
                else {
                    koopa->speed = 0.0f;
                    koopa->sub = 1;
                }
            }
            break;
    }
}

void fn_1_6690(M786_WORK *work)
{
    M786_KOOPA *koopa;
    HuVecF dir;
    HuVecF pos;
    Mtx mtxY;
    Mtx mtxX;
    float mag;
    float speed;
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        koopa = &work->koopa[i];
        if (koopa->unk9C == 0) {
            VECSubtract(&koopa->headPos, &koopa->pos, &dir);
            VECNormalize(&dir, &dir);
            koopa->targetRot.y = fn_1_10DD4(180.0 * (atan2(dir.x, dir.z) / M_PI));
            if (koopa->targetRot.y >= -45.0f && koopa->targetRot.y < 45.0f) {
                koopa->targetRot.x = fn_1_10DD4(180.0 * (atan2(-dir.y, dir.z) / M_PI));
            }
            else if (koopa->targetRot.y >= 45.0f && koopa->targetRot.y < 135.0f) {
                koopa->targetRot.x = fn_1_10DD4(180.0 * (atan2(-dir.y, dir.x) / M_PI));
            }
            else if (koopa->targetRot.y >= -135.0f && koopa->targetRot.y < -45.0f) {
                koopa->targetRot.x = fn_1_10DD4(180.0 * (atan2(-dir.y, -dir.x) / M_PI));
            }
            else {
                koopa->targetRot.x = fn_1_10DD4(180.0 * (atan2(-dir.y, -dir.z) / M_PI));
            }
            VECSubtract(&koopa->targetRot, &koopa->rot, &dir);
            dir.x = fn_1_10DD4(dir.x);
            dir.y = fn_1_10DD4(dir.y);
            dir.z = 0.0f;
            mag = VECMag(&dir);
            if (mag > 0.01f) {
                VECNormalize(&dir, &dir);
                VECScale(&dir, &dir, mag / koopa->radius);
            }
            VECAdd(&koopa->rot, &dir, &koopa->rot);
            dir = (HuVecF) { 0.0f, 0.0f, 1.0f };
            MTXRotRad(mtxX, 'X', MTXDegToRad(koopa->rot.x));
            MTXRotRad(mtxY, 'Y', MTXDegToRad(koopa->rot.y));
            MTXMultVec(mtxX, &dir, &dir);
            MTXMultVec(mtxY, &dir, &koopa->front);
        }
        switch (koopa->mode) {
            case 0:
                break;
            case 1:
                fn_1_3C2C(work, koopa);
                break;
            case 2:
                fn_1_429C(work, koopa);
                break;
            case 3:
                fn_1_45AC(work, koopa);
                break;
            case 4:
                fn_1_4A80(work, koopa);
                break;
            case 5:
                fn_1_4EE0(work, koopa);
                break;
            case 6:
                fn_1_5514(work, koopa);
                break;
            case 7:
                fn_1_57E4(work, koopa);
                break;
            case 8:
                fn_1_4018(work, koopa);
                break;
            case 9:
                break;
            case 10:
                fn_1_5F84(work, koopa);
                break;
            case 11:
                fn_1_616C(work, koopa);
                break;
            case 12:
                fn_1_64DC(work, koopa);
                break;
        }
        if (koopa->mode != 0) {
            pos = fn_1_5D2C(koopa);
            Hu3DModelPosSetV(koopa->hookMdl, &pos);
            Hu3DModelRotSetV(koopa->hookMdl, &koopa->rot);
            for (j = 0; j < 3; j++) {
                Hu3DModelRotSetV(koopa->subMdl[j], &koopa->rot);
                Hu3DModelPosSetV(koopa->subMdl[j], &pos);
            }
            VECSubtract(&koopa->oldPos, &koopa->pos, &dir);
            speed = fabs(VECMag(&dir));
            if (work->meter.state != 0) {
                speed += work->meter.speed / 3.0f;
            }
            if (speed < 6.6666665f) {
                speed = 1.8f;
            }
            else {
                speed = 1.8f + (speed - 6.6666665f) / 3.0f;
                if (speed > 3.0f) {
                    speed = 3.0f;
                }
            }
            Hu3DMotionSpeedSet(koopa->hookMdl, speed);
            koopa->oldPos = koopa->pos;
        }
    }
    if (Hu3DMotionIDGet(work->koopa[0].mdl) == work->koopa[0].mot[1] && Hu3DMotionEndCheck(work->koopa[0].mdl) == 1) {
        if (lbl_1_bss_1C != -1) {
            HuAudSStreamFadeOut(lbl_1_bss_1C, 1000);
            lbl_1_bss_1C = -1;
        }
        if (work->koopa[0].motWait != 0) {
            work->koopa[0].motWait--;
            if (work->koopa[0].motWait == 0) {
                Hu3DMotionShiftSet(work->koopa[0].mdl, work->koopa[0].mot[0], 0.0f, 16.0f, 0x40000001);
            }
        }
    }
}

void fn_1_7884(M786_WORK *work, M786_KOOPA *koopa)
{
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 i;

    koopa->parMdl = Hu3DParticleCreate(work->anim[0], 12);
    Hu3DModelAttrSet(koopa->parMdl, 1);
    Hu3DModelLayerSet(koopa->parMdl, 1);
    Hu3DModelCameraSet(koopa->parMdl, 1);
    Hu3DParticleColSet(koopa->parMdl, 0xE0, 0xE0, 0xE0);
    Hu3DParticleScaleSet(koopa->parMdl, 1.0f);
    Hu3DParticleBlendModeSet(koopa->parMdl, 0);
    Hu3DParticleTPLvlSet(koopa->parMdl, 1.0f);
    Hu3DParticleHookSet(koopa->parMdl, fn_1_7CD8);
    particle = Hu3DData[koopa->parMdl].hookData;
    particle->work = koopa;
    data = particle->data;
    for (i = 0; i < 12; i++, data++) {
        data->scale = 0.0f;
        data->time = 0;
        data->parManId = 0;
    }
}

void fn_1_79A0(M786_WORK *work, M786_KOOPA *koopa, HuVecF *pos)
{
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 i;
    float speed;
    float angle;

    particle = Hu3DData[koopa->parMdl].hookData;
    particle->work = koopa;
    data = particle->data;
    for (i = 0; i < 12; i++, data++) {
        data->time = 1;
        data->parManId = 0;
        speed = 4.0 + 0.2f * sin(M_PI * frandmod(180) / 180.0);
        angle = 360.0f * i / 12.0f + 15.0 * sin(M_PI * frandmod(180) / 180.0);
        data->pos.x = 30.0 * cos(M_PI * angle / 180.0);
        data->pos.y = 30.0 * sin(M_PI * angle / 180.0);
        data->pos.z = 0.0f;
        data->vel.x = speed * cos(M_PI * angle / 180.0);
        data->vel.y = speed * sin(M_PI * angle / 180.0);
        data->vel.z = 1.0f;
        data->zRot = 0.0f;
        data->scale = 80.0f;
        data->color.a = 0xE0;
    }
    Hu3DModelAttrReset(koopa->parMdl, 1);
    Hu3DModelScaleSet(koopa->parMdl, 1.0f, 1.0f, 1.0f);
    Hu3DModelRotSet(koopa->parMdl, koopa->rot.x, koopa->rot.y, koopa->rot.z);
    Hu3DModelPosSet(koopa->parMdl, pos->x, pos->y, pos->z);
}

void fn_1_7CD8(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 i;
    s32 done;
    float t;

    done = 0;
    data = particle->data;
    for (i = 0; i < 12; i++, data++) {
        if (data->time != 0) {
            data->parManId++;
            if (data->parManId > 30) {
                data->time = 0;
                done = 1;
            }
            else {
                t = fn_1_11858(data->parManId, 30);
                PSVECAdd(&data->pos, &data->vel, &data->pos);
                PSVECScale(&data->vel, &data->vel, 0.98f);
                data->vel.y += 0.1f;
                data->scale *= 1.01;
                data->color.a = 224.0f - 224.0f * fn_1_11750(data->parManId, 30);
            }
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
    if (done) {
        Hu3DModelAttrSet(((M786_KOOPA *)particle->work)->parMdl, 1);
    }
}

void fn_1_7E3C(M786_WORK *work)
{
    M786_OBJ *obj;
    s32 i;

    for (i = 0; i < 12; i++) {
        obj = &work->obj[i];
        obj->no = i;
        obj->type = 0;
        obj->se = -1;
    }
    for (i = 0; i < 6; i++) {
        if (i == 0) {
            work->slot[i].no = -1;
            work->slot[i].mdl[0] = work->model[23];
            work->slot[i].mdl[1] = work->model[24];
            work->slot[i].mdl[2] = work->model[25];
        }
        else {
            work->slot[i].no = -1;
            work->slot[i].mdl[0] = Hu3DModelLink(work->model[23]);
            work->slot[i].mdl[1] = Hu3DModelLink(work->model[24]);
            work->slot[i].mdl[2] = Hu3DModelLink(work->model[25]);
        }
        Hu3DModelShadowSet(work->slot[i].mdl[0]);
    }
    for (; i < 8; i++) {
        if (i == 6) {
            work->slot[i].no = -1;
            work->slot[i].mdl[0] = work->model[26];
            work->slot[i].mdl[1] = work->model[27];
        }
        else {
            work->slot[i].no = -1;
            work->slot[i].mdl[0] = Hu3DModelLink(work->model[26]);
            work->slot[i].mdl[1] = Hu3DModelLink(work->model[27]);
        }
    }
    for (; i < 14; i++) {
        if (i == 8) {
            work->slot[i].no = -1;
            work->slot[i].mdl[0] = work->model[28];
            work->slot[i].mdl[1] = work->model[29];
        }
        else {
            work->slot[i].no = -1;
            work->slot[i].mdl[0] = Hu3DModelLink(work->model[28]);
            work->slot[i].mdl[1] = Hu3DModelLink(work->model[29]);
        }
        work->slot[i].mdl[2] = fn_1_AFD4(work);
        Hu3DModelShadowSet(work->slot[i].mdl[0]);
    }
}

M786_OBJ *fn_1_8094(M786_WORK *work, s32 type)
{
    M786_OBJ *obj = NULL;
    s16 none = -1;
    s32 start;
    s32 end;
    s32 i;

    for (i = 0; i < 12; i++) {
        if (work->obj[i].type == 0) {
            obj = &work->obj[i];
            break;
        }
    }
    if (obj == NULL) {
        return NULL;
    }
    switch (type) {
        case 0:
            start = 0;
            end = 6;
            break;
        case 1:
            start = 6;
            end = 8;
            break;
        case 2:
            start = 8;
            end = 14;
            break;
    }
    for (i = start; i < end; i++) {
        if (work->slot[i].no == -1) {
            work->slot[i].no = obj->no;
            obj->mdl[0] = work->slot[i].mdl[0];
            obj->mdl[1] = work->slot[i].mdl[1];
            obj->mdl[2] = work->slot[i].mdl[2];
            break;
        }
    }
    if (i == end) {
        obj = NULL;
    }
    return obj;
}

void fn_1_81D8(M786_WORK *work, M786_OBJ *obj)
{
    s32 i;

    obj->type = 0;
    for (i = 0; i < 14; i++) {
        if (work->slot[i].no == obj->no) {
            work->slot[i].no = -1;
        }
    }
}

void fn_1_8234(M786_WORK *work)
{
    M786_OBJ *obj;
    s32 i;

    for (i = 0; i < 12; i++) {
        obj = &work->obj[i];
        if (obj->type == 1 || obj->type == 3) {
            obj->flag |= 0x800000;
        }
        else if (obj->type == 2 && obj->state < 2) {
            obj->state = 10;
        }
    }
}

s32 fn_1_82B8(M786_WORK *work, M786_KOOPA *koopa)
{
    M786_OBJ *obj;
    HuVecF vec;
    Mtx mtxX;
    Mtx mtxY;
    HU3D_MODELID mdlId;
    s32 i;

    obj = fn_1_8094(work, 0);
    if (obj == NULL) {
        return 0;
    }
    obj->rot = koopa->rot;
    MTXRotRad(mtxY, 'Y', MTXDegToRad(obj->rot.y));
    MTXRotRad(mtxX, 'X', MTXDegToRad(obj->rot.x));
    vec = (HuVecF) { 0.0f, 100.0f, 261.0f };
    MTXMultVec(mtxX, &vec, &vec);
    MTXMultVec(mtxY, &vec, &vec);
    VECAdd(&koopa->pos, &vec, &obj->pos);
    vec = (HuVecF) { 0.0f, 0.0f, 10.0f };
    MTXMultVec(mtxX, &vec, &vec);
    MTXMultVec(mtxY, &vec, &vec);
    obj->vel = vec;
    fn_1_79A0(work, koopa, &obj->pos);
    for (i = 0; i < 2; i++) {
        mdlId = obj->mdl[i];
        Hu3DModelAttrReset(mdlId, 1);
        Hu3DModelAttrReset(mdlId, 0x40000002);
        Hu3DModelAttrSet(mdlId, 0x40000001);
        Hu3DMotionSpeedSet(mdlId, 1.0f);
        Hu3DModelPosSetV(mdlId, &obj->pos);
        obj->rot = koopa->rot;
        obj->rot.y = fn_1_10DD4(180.0 * (atan2(obj->vel.x, obj->vel.z) / M_PI));
        Hu3DModelRotSetV(mdlId, &obj->rot);
        Hu3DModelScaleSet(mdlId, 0.1f, 0.1f, 0.1f);
    }
    obj->type = 1;
    obj->owner = koopa->no;
    obj->flag = 0;
    obj->state = 0;
    obj->time = 0;
    return 1;
}

void fn_1_886C(M786_WORK *work, M786_OBJ *obj)
{
    HuVecF vec;
    HuVecF dir;
    Mtx mtxY;
    Mtx mtxX;
    float t;
    float dist;

    switch (obj->state) {
        case 0:
            obj->time++;
            t = fn_1_11750(obj->time, 5);
            Hu3DModelScaleSet(obj->mdl[0], t, t, t);
            Hu3DModelScaleSet(obj->mdl[1], t, t, t);
            if (obj->time < 5) {
                break;
            }
            obj->state++;
        case 1:
            obj->rot.x += 0.2f;
            MTXRotRad(mtxX, 'X', MTXDegToRad(obj->rot.x));
            MTXRotRad(mtxY, 'Y', MTXDegToRad(obj->rot.y));
            dir = (HuVecF) { 0.0f, 0.0f, 10.0f };
            vec = dir;
            MTXMultVec(mtxX, &vec, &vec);
            MTXMultVec(mtxY, &vec, &obj->vel);
            VECAdd(&obj->pos, &obj->vel, &obj->pos);
            Hu3DModelPosSetV(obj->mdl[0], &obj->pos);
            Hu3DModelPosSetV(obj->mdl[1], &obj->pos);
            Hu3DModelRotSetV(obj->mdl[0], &obj->rot);
            Hu3DModelRotSetV(obj->mdl[1], &obj->rot);
            obj->flag |= fn_1_8BC8(work, obj);
            vec = obj->pos;
            vec.y = 0.0f;
            dist = VECMag(&vec);
            if (dist > 1750.0f || obj->flag != 0) {
                obj->state++;
            }
            break;
        case 2:
            Hu3DModelAttrSet(obj->mdl[0], 1);
            Hu3DModelAttrSet(obj->mdl[1], 1);
            Hu3DModelAttrReset(obj->mdl[2], 1);
            Hu3DModelAttrReset(obj->mdl[2], 0x40000002);
            Hu3DModelAttrReset(obj->mdl[2], 0x40000001);
            Hu3DMotionTimeSet(obj->mdl[2], 0.0f);
            Hu3DMotionSpeedSet(obj->mdl[2], 2.0f);
            Hu3DModelPosSetV(obj->mdl[2], &obj->pos);
            fn_1_12110(0x7C2, obj->mdl[0], 1);
            obj->state++;
            break;
        case 3:
            if (Hu3DMotionEndCheck(obj->mdl[2]) == 1) {
                Hu3DModelAttrSet(obj->mdl[2], 1);
                obj->state++;
            }
            break;
        case 4:
            fn_1_81D8(work, obj);
            break;
    }
}

u32 fn_1_8BC8(M786_WORK *work, M786_OBJ *obj)
{
    HuVecF pos;
    HuVecF dir;
    float dist;
    M786_KOOPA *koopa;
    M786_OBJ *other;
    u32 mask = 0;
    s32 i;

    if (work->player.com == 0) {
        pos = work->player.mgp->actor->pos;
        VECSubtract(&pos, &obj->pos, &dir);
        dir.y = 0.0f;
        dist = VECMag(&dir);
        if (dist < 98.0f && fabs(pos.y - obj->pos.y) < 110.0) {
            mask = 1;
            fn_1_C830(work, obj);
        }
    }
    for (i = 0; i < 2; i++) {
        koopa = &work->koopa[i];
        if (koopa->mode != 0 && koopa->no != obj->owner) {
            VECSubtract(&koopa->pos, &obj->pos, &dir);
            dist = VECMag(&dir);
            if (dist < 300.0f) {
                mask |= 1 << (i + 1);
                koopa->shakeOn = 1;
                koopa->shakeMax = 30;
                koopa->shakeTime = 0;
                koopa->shakeAmp = 7.0f;
            }
        }
    }
    for (i = 0; i < 12; i++) {
        other = &work->obj[i];
        if (obj->no != other->no && other->type == 1 && other->state < 2) {
            VECSubtract(&other->pos, &obj->pos, &dir);
            dist = VECMag(&dir);
            if (dist < 100.0f) {
                mask |= 1 << (i + 5);
                other->flag |= 1 << (obj->no + 5);
            }
        }
    }
    for (i = 0; i < 4; i++) {
        VECSubtract(&work->meter.corner[i], &obj->pos, &dir);
        dir.y = 0.0f;
        dist = VECMag(&dir);
        if (dist < 100.0f) {
            mask |= 0x20000;
        }
    }
    if (fn_1_9840((HuVecF) { 550.0f, 0.0f, 550.0f }, (HuVecF) { -550.0f, -100.0f, -550.0f }, obj->pos, 50.0f) == 1) {
        mask |= 0x40000;
    }
    return mask;
}

M786_OBJ *fn_1_8F5C(M786_WORK *work, M786_KOOPA *koopa)
{
    HuVecF dir;
    M786_OBJ *obj;
    HU3D_MODELID mdlId;

    obj = fn_1_8094(work, 1);
    if (obj == NULL) {
        return NULL;
    }
    VECSubtract(&koopa->headPos, &koopa->pos, &dir);
    VECNormalize(&dir, &dir);
    VECNormalize(&dir, &dir);
    VECScale(&dir, &dir, 373.0f);
    dir.y += 120.0f;
    obj->vel = dir;
    VECAdd(&koopa->pos, &dir, &obj->pos);
    mdlId = obj->mdl[(koopa->no == 0) ? 1 : 0];
    Hu3DModelAttrReset(mdlId, 1);
    Hu3DModelAttrReset(mdlId, 0x40000002);
    Hu3DModelAttrReset(mdlId, 0x40000001);
    Hu3DModelPosSetV(mdlId, &obj->pos);
    Hu3DModelRotSet(mdlId, 0.0f, koopa->rot.y, 0.0f);
    Hu3DMotionTimeSet(mdlId, 0.0f);
    obj->type = 2;
    obj->owner = koopa->no;
    obj->flag = 0;
    obj->state = 0;
    obj->time = 0;
    return obj;
}

u32 fn_1_9104(M786_WORK *work, M786_OBJ *obj)
{
    HuVecF pos;
    M786_OBJ *other;
    u32 mask = 0;
    s32 i;

    if (obj->time < 82) {
        return mask;
    }
    if (obj->time < 91) {
        switch (obj->owner) {
            case 0:
                obj->boxMin.x = obj->pos.x - 50.0f;
                obj->boxMax.x = 50.0f + obj->pos.x;
                obj->boxMin.z = obj->pos.z;
                obj->boxMax.z = obj->pos.z + 255.0f * (obj->time - 82);
                obj->boxMin.y = obj->pos.y - 50.0f;
                obj->boxMax.y = 50.0f + obj->pos.y;
                break;
            case 1:
                obj->boxMin.x = obj->pos.x - 50.0f;
                obj->boxMax.x = 50.0f + obj->pos.x;
                obj->boxMin.z = obj->pos.z;
                obj->boxMax.z = obj->pos.z - 255.0f * (obj->time - 82);
                obj->boxMin.y = obj->pos.y - 50.0f;
                obj->boxMax.y = 50.0f + obj->pos.y;
                break;
            case 2:
                obj->boxMin.x = obj->pos.x;
                obj->boxMax.x = obj->pos.x - 255.0f * (obj->time - 82);
                obj->boxMin.z = obj->pos.z - 50.0f;
                obj->boxMax.z = 50.0f + obj->pos.z;
                obj->boxMin.y = obj->pos.y - 50.0f;
                obj->boxMax.y = 50.0f + obj->pos.y;
                break;
            case 3:
                obj->boxMin.x = obj->pos.x;
                obj->boxMax.x = obj->pos.x + 255.0f * (obj->time - 82);
                obj->boxMin.z = obj->pos.z - 50.0f;
                obj->boxMax.z = 50.0f + obj->pos.z;
                obj->boxMin.y = obj->pos.y - 50.0f;
                obj->boxMax.y = 50.0f + obj->pos.y;
                break;
        }
    }
    else {
        switch (obj->owner) {
            case 0:
                obj->boxMin.x = obj->pos.x - 50.0f;
                obj->boxMax.x = 50.0f + obj->pos.x;
                obj->boxMin.z = obj->pos.z;
                obj->boxMax.z = 2550.0f + obj->pos.z;
                obj->boxMin.y = obj->pos.y - 50.0f;
                obj->boxMax.y = 50.0f + obj->pos.y;
                break;
            case 1:
                obj->boxMin.x = obj->pos.x - 50.0f;
                obj->boxMax.x = 50.0f + obj->pos.x;
                obj->boxMin.z = obj->pos.z;
                obj->boxMax.z = obj->pos.z - 2550.0f;
                obj->boxMin.y = obj->pos.y - 50.0f;
                obj->boxMax.y = 50.0f + obj->pos.y;
                break;
        }
    }
    if (work->player.com == 0) {
        pos = work->player.mgp->actor->pos;
        if (fn_1_9840(obj->boxMin, obj->boxMax, pos, 48.0f) == 1) {
            mask = 1;
            fn_1_C830(work, obj);
        }
    }
    for (i = 0; i < 12; i++) {
        other = &work->obj[i];
        if (obj->no != other->no && other->type == 1 && other->state < 2) {
            pos = other->pos;
            if (fn_1_9840(obj->boxMin, obj->boxMax, pos, 50.0f) == 1) {
                mask |= 1 << (i + 5);
                other->flag |= 1 << (obj->no + 5);
            }
        }
    }
    for (i = 0; i < 12; i++) {
        other = &work->obj[i];
        if (obj->no != other->no && other->type == 3 && other->state < 2) {
            pos = other->pos;
            if (fn_1_9840(obj->boxMin, obj->boxMax, pos, 50.0f) == 1) {
                mask |= 1 << (i + 5);
                other->flag |= 1 << (obj->no + 5);
            }
        }
    }
    return mask;
}

s32 fn_1_9840(HuVecF a, HuVecF b, HuVecF pos, float r)
{
    float minX;
    float maxX;
    float minY;
    float maxY;
    float minZ;
    float maxZ;
    s32 result = 0;

    minX = (a.x < b.x) ? a.x : b.x;
    maxX = (a.x < b.x) ? b.x : a.x;
    minY = (a.y < b.y) ? a.y : b.y;
    maxY = (a.y < b.y) ? b.y : a.y;
    minZ = (a.z < b.z) ? a.z : b.z;
    maxZ = (a.z < b.z) ? b.z : a.z;
    if (minX < pos.x + r && maxX > pos.x - r && minZ < pos.z + r && maxZ > pos.z - r && minY < pos.y + r && maxY > pos.y - r) {
        result = 1;
    }
    return result;
}

void fn_1_9A40(M786_WORK *work, M786_OBJ *obj)
{
    M786_KOOPA *koopa;
    float t;

    koopa = &work->koopa[obj->owner];
    VECAdd(&koopa->pos, &obj->vel, &obj->pos);
    Hu3DModelPosSetV(obj->mdl[(obj->owner == 0) ? 1 : 0], &obj->pos);
    obj->time++;
    switch (obj->state) {
        case 0:
            if (obj->time == 82) {
                obj->se = fn_1_12110(0x7C6, obj->mdl[0], 1);
                obj->state++;
            }
            break;
        case 1:
            if (obj->se != -1) {
                fn_1_12358(obj->se, obj->mdl[0], 1);
            }
            if (Hu3DMotionTimeGet(obj->mdl[(obj->owner == 0) ? 1 : 0]) < 276.0f) {
                obj->flag |= fn_1_9104(work, obj);
            }
            if (Hu3DMotionTimeGet(obj->mdl[(obj->owner == 0) ? 1 : 0]) == 272.0f && obj->se != -1) {
                HuAudFXStop(obj->se);
                obj->se = -1;
            }
            if (Hu3DMotionEndCheck(obj->mdl[(obj->owner == 0) ? 1 : 0]) == 1) {
                obj->state++;
            }
            break;
        case 2:
            Hu3DModelAttrSet(obj->mdl[(obj->owner == 0) ? 1 : 0], 1);
            fn_1_81D8(work, obj);
            break;
        case 10:
            obj->time = 0;
            obj->state++;
            if (obj->se != -1) {
                HuAudFXStop(obj->se);
                obj->se = -1;
            }
            break;
        case 11:
            t = fn_1_11750(obj->time, 8);
            Hu3DModelScaleSet(obj->mdl[0], 1.001 - t, 1.0f, 1.0f);
            Hu3DModelScaleSet(obj->mdl[1], 1.001 - t, 1.0f, 1.0f);
            if (obj->time == 8) {
                Hu3DModelAttrSet(obj->mdl[(obj->owner == 0) ? 1 : 0], 1);
                fn_1_81D8(work, obj);
            }
            break;
    }
}

s32 fn_1_9DF0(M786_WORK *work, M786_KOOPA *koopa)
{
    M786_OBJ *obj;
    HuVecF vec;
    Mtx mtxX;
    Mtx mtxY;
    HU3D_MODELID mdlId;

    obj = fn_1_8094(work, 2);
    if (obj == NULL) {
        return 0;
    }
    MTXRotRad(mtxY, 'Y', MTXDegToRad(koopa->rot.y));
    MTXRotRad(mtxX, 'X', MTXDegToRad(koopa->rot.x));
    vec = (HuVecF) { 0.0f, 100.0f, 261.0f };
    MTXMultVec(mtxX, &vec, &vec);
    MTXMultVec(mtxY, &vec, &vec);
    VECAdd(&koopa->pos, &vec, &obj->pos);
    vec = (HuVecF) { 0.0f, 0.0f, 5.0f };
    MTXMultVec(mtxX, &vec, &vec);
    MTXMultVec(mtxY, &vec, &vec);
    obj->vel = vec;
    fn_1_79A0(work, koopa, &obj->pos);
    fn_1_B0FC(obj);
    mdlId = obj->mdl[0];
    Hu3DModelAttrReset(mdlId, 1);
    Hu3DModelAttrReset(mdlId, 0x40000002);
    Hu3DModelAttrSet(mdlId, 0x40000001);
    Hu3DModelPosSetV(mdlId, &obj->pos);
    obj->rot = koopa->rot;
    Hu3DModelRotSetV(mdlId, &obj->rot);
    obj->type = 3;
    obj->owner = koopa->no;
    obj->dir = (HuVecF) { 0.0f, 0.0f, 5.0f };
    obj->flag = 0;
    obj->state = 0;
    obj->time = 0;
    return 1;
}

void fn_1_A33C(M786_WORK *work, M786_OBJ *obj)
{
    HuVecF vec;
    HuVecF rot;
    Mtx mtxY;
    Mtx mtxX;
    float mag;
    float dist;

    switch (obj->state) {
        case 0:
            obj->time++;
            VECSubtract(&work->player.mgp->actor->pos, &obj->pos, &vec);
            rot.y = fn_1_10DD4(180.0 * (atan2(vec.x, vec.z) / M_PI));
            if (rot.y >= -45.0f && rot.y < 45.0f) {
                rot.x = fn_1_10DD4(180.0 * (atan2(-vec.y, vec.z) / M_PI));
            }
            else if (rot.y >= 45.0f && rot.y < 135.0f) {
                rot.x = fn_1_10DD4(180.0 * (atan2(-vec.y, vec.x) / M_PI));
            }
            else if (rot.y >= -135.0f && rot.y < -45.0f) {
                rot.x = fn_1_10DD4(180.0 * (atan2(-vec.y, -vec.x) / M_PI));
            }
            else {
                rot.x = fn_1_10DD4(180.0 * (atan2(-vec.y, -vec.z) / M_PI));
            }
            VECSubtract(&rot, &obj->rot, &vec);
            vec.x = fn_1_10DD4(vec.x);
            vec.y = fn_1_10DD4(vec.y);
            vec.z = 0.0f;
            mag = VECMag(&vec);
            if (mag < 120.0f && mag > 1.0f) {
                VECNormalize(&vec, &vec);
                VECScale(&vec, &vec, 1.0f);
                VECAdd(&obj->rot, &vec, &obj->rot);
            }
            else if (mag <= 1.0f) {
                VECAdd(&obj->rot, &vec, &obj->rot);
            }
            MTXRotRad(mtxY, 'Y', MTXDegToRad(obj->rot.y));
            MTXRotRad(mtxX, 'X', MTXDegToRad(obj->rot.x));
            MTXMultVec(mtxX, &obj->dir, &vec);
            MTXMultVec(mtxY, &vec, &obj->vel);
            if (obj->time > 120) {
                obj->state++;
            }
        case 1:
            VECAdd(&obj->pos, &obj->vel, &obj->pos);
            obj->dir.z += 0.13333334f;
            Hu3DModelPosSetV(obj->mdl[0], &obj->pos);
            Hu3DModelRotSetV(obj->mdl[0], &obj->rot);
            obj->flag |= fn_1_A8F0(work, obj);
            vec = obj->pos;
            vec.y = 0.0f;
            dist = VECMag(&vec);
            if (dist > 1750.0f || obj->flag != 0) {
                obj->time = 0;
                obj->state++;
            }
            break;
        case 2:
            fn_1_B168(obj);
            Hu3DModelPosSet(obj->mdl[1], obj->pos.x, obj->pos.y - 100.0f, obj->pos.z);
            Hu3DModelAttrReset(obj->mdl[1], 1);
            Hu3DModelAttrReset(obj->mdl[1], 0x40000002);
            Hu3DModelAttrReset(obj->mdl[1], 0x40000001);
            Hu3DMotionTimeSet(obj->mdl[1], 5.0f);
            Hu3DModelAttrSet(obj->mdl[0], 1);
            obj->time = 0;
            fn_1_12110(0x7C4, obj->mdl[0], 1);
            obj->state++;
            break;
        case 3:
            obj->time++;
            if (obj->time < 16) {
                fn_1_AE74(work, obj);
            }
            if (Hu3DMotionEndCheck(obj->mdl[1]) == 1) {
                Hu3DModelAttrSet(obj->mdl[1], 1);
                fn_1_81D8(work, obj);
            }
            break;
    }
}

u32 fn_1_A8F0(M786_WORK *work, M786_OBJ *obj)
{
    HuVecF pos;
    HuVecF dir;
    float dist;
    M786_KOOPA *koopa;
    M786_OBJ *other;
    u32 mask = 0;
    s32 i;

    if (work->player.com == 0) {
        pos = work->player.mgp->actor->pos;
        VECSubtract(&pos, &obj->pos, &dir);
        dir.y = 0.0f;
        dist = VECMag(&dir);
        if (dist < 86.0f && fabs(pos.y - obj->pos.y) < 98.0) {
            mask = 1;
            fn_1_C830(work, obj);
        }
    }
    for (i = 0; i < 2; i++) {
        koopa = &work->koopa[i];
        if (koopa->mode != 0 && koopa->no != obj->owner) {
            VECSubtract(&koopa->pos, &obj->pos, &dir);
            dist = VECMag(&dir);
            if (dist < 300.0f) {
                mask |= 1 << (i + 1);
                koopa->shakeOn = 1;
                koopa->shakeMax = 30;
                koopa->shakeTime = 0;
                koopa->shakeAmp = 7.0f;
            }
        }
    }
    for (i = 0; i < 12; i++) {
        other = &work->obj[i];
        if (obj->no != other->no && other->type == 3 && other->state < 2) {
            VECSubtract(&other->pos, &obj->pos, &dir);
            dist = VECMag(&dir);
            if (dist < 100.0f) {
                mask |= 1 << (i + 5);
                other->flag |= 1 << (obj->no + 5);
            }
        }
    }
    for (i = 0; i < 4; i++) {
        VECSubtract(&work->meter.corner[i], &obj->pos, &dir);
        dir.y = 0.0f;
        dist = VECMag(&dir);
        if (dist < 100.0f) {
            mask |= 0x20000;
        }
    }
    if (fn_1_9840((HuVecF) { 550.0f, 0.0f, 550.0f }, (HuVecF) { -550.0f, -100.0f, -550.0f }, obj->pos, 50.0f) == 1) {
        mask |= 0x40000;
    }
    return mask;
}

void fn_1_AE74(M786_WORK *work, M786_OBJ *obj)
{
    HuVecF pos;
    HuVecF dir;
    float dist;

    pos = work->player.mgp->actor->pos;
    VECSubtract(&pos, &obj->pos, &dir);
    dir.y = 0.0f;
    dist = VECMag(&dir);
    if (dist < 120.0f) {
        fn_1_C830(work, obj);
    }
}

void fn_1_AF24(M786_WORK *work)
{
    M786_OBJ *obj;
    s32 i;

    for (i = 0; i < 12; i++) {
        obj = &work->obj[i];
        switch (obj->type) {
            case 0:
                break;
            case 1:
                fn_1_886C(work, obj);
                break;
            case 2:
                fn_1_9A40(work, obj);
                break;
            case 3:
                fn_1_A33C(work, obj);
                break;
        }
    }
}

HU3D_MODELID fn_1_AFD4(M786_WORK *work)
{
    HU3D_MODELID mdlId;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 i;

    mdlId = Hu3DParticleCreate(work->anim[0], 32);
    Hu3DModelAttrSet(mdlId, 1);
    Hu3DModelLayerSet(mdlId, 1);
    Hu3DModelCameraSet(mdlId, 1);
    Hu3DParticleColSet(mdlId, 0xE0, 0xE0, 0xE0);
    Hu3DParticleScaleSet(mdlId, 1.0f);
    Hu3DParticleBlendModeSet(mdlId, 0);
    Hu3DParticleTPLvlSet(mdlId, 1.0f);
    Hu3DParticleHookSet(mdlId, fn_1_B1A0);
    particle = Hu3DData[mdlId].hookData;
    particle->dataCnt = 0;
    particle->emitCnt = 0;
    data = particle->data;
    for (i = 0; i < 32; i++, data++) {
        data->scale = 0.0f;
        data->time = -1;
        data->parManId = 0;
    }
    return mdlId;
}

void fn_1_B0FC(M786_OBJ *obj)
{
    HU3D_PARTICLE *particle;

    particle = Hu3DData[obj->mdl[2]].hookData;
    particle->work = obj;
    particle->dataCnt = 1;
    particle->emitCnt = 0;
    Hu3DModelAttrReset(obj->mdl[2], 1);
}

void fn_1_B168(M786_OBJ *obj)
{
    HU3D_PARTICLE *particle;

    particle = Hu3DData[obj->mdl[2]].hookData;
    particle->dataCnt = 0;
}

void fn_1_B1A0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M786_OBJ *obj = particle->work;
    HU3D_PARTICLE_DATA *data;
    HuVecF pos;
    GXColor color = { 0xE0, 0xE0, 0xE0, 0xE0 };
    float t;
    s32 i;

    if (particle->dataCnt == 1) {
        if (particle->emitCnt == 0) {
            data = particle->data;
            for (i = 0; i < 32; i++, data++) {
                if (data->time < 0) {
                    pos = obj->vel;
                    VECNormalize(&pos, &pos);
                    VECScale(&pos, &pos, 40.0f);
                    VECSubtract(&obj->pos, &pos, &pos);
                    data->pos = pos;
                    data->vel.y = 0.0f;
                    data->scale = 75.0f;
                    data->time = 0;
                    data->color = color;
                    break;
                }
            }
            particle->emitCnt = 2;
        }
        else {
            particle->emitCnt--;
        }
    }
    data = particle->data;
    for (i = 0; i < 32; i++, data++) {
        if (data->time < 0) {
            continue;
        }
        data->time++;
        t = data->time / 30.0f;
        data->pos.y += data->vel.y;
        data->vel.y += 0.1;
        data->color.r = 224.0f * (1.0f - t);
        data->color.g = 224.0f * (1.0f - t);
        data->color.b = 224.0f * (1.0f - t);
        data->color.a = 224.0f * (1.0f - t);
        data->scale *= 1.05f;
        if (data->time > 30) {
            data->scale = 0.0f;
            data->time = -1;
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_B4C8(M786_WORK *work)
{
    M786_CTRL *ctrl = &work->ctrl;
    M786_KOOPA *koopa;
    s32 i;

    ctrl->mode = 0;
    ctrl->time = 0;
    ctrl->timer = 0;
    ctrl->wait = frandmod(90) + 90;
    ctrl->unk18 = 0;
    ctrl->unk1C = 0;
    ctrl->unk20 = 0;
    ctrl->start = 0;
    for (i = 0; i < 2; i++) {
        koopa = &work->koopa[i];
        if (koopa->mode == 1) {
            koopa->mode = 2;
            koopa->sub = 0;
            koopa->speed = 0.0f;
            koopa->radius = 50.0f;
        }
    }
}

void fn_1_B5B0(M786_WORK *work)
{
    M786_CTRL *ctrl = &work->ctrl;
    M786_KOOPA *koopa;
    s32 i;

    ctrl->timer++;
    fn_1_B7C4(work, ctrl);
    fn_1_B9A0(work, ctrl);
    fn_1_B7C4(work, ctrl);
    switch (ctrl->mode) {
        case 0:
            if (ctrl->start == 1) {
                for (i = 0; i < 2; i++) {
                    koopa = &work->koopa[i];
                    if (koopa->mode != 0 && koopa->mode != 1 && koopa->mode != 8) {
                        koopa->mode = 1;
                        koopa->radius = 50.0f;
                        if (koopa->speed > 0.0f) {
                            koopa->sub = 0;
                        }
                        else {
                            koopa->speed = 0.0f;
                            koopa->sub = 1;
                        }
                    }
                }
                ctrl->mode = 1;
            }
            else if (ctrl->timer > ctrl->wait) {
                ctrl->mode = fn_1_B85C(work, ctrl);
                ctrl->time = 0;
            }
            else if (ctrl->num == 0) {
                for (i = 0; i < 2; i++) {
                    koopa = &work->koopa[i];
                    if (koopa->mode == 1) {
                        koopa->mode = 2;
                        koopa->sub = 0;
                        koopa->speed = 0.0f;
                        koopa->radius = 50.0f;
                    }
                }
            }
            break;
        case 1:
            if (ctrl->num == 0) {
                ctrl->mode = 0;
            }
            break;
        case 2:
        case 3:
        case 5:
        case 6:
        case 7:
            fn_1_BD00(work, ctrl);
            break;
        case 4:
            fn_1_C230(work, ctrl);
            break;
    }
}

void fn_1_B7C4(M786_WORK *work, M786_CTRL *ctrl)
{
    M786_KOOPA *koopa;
    s32 i;

    ctrl->num = 2;
    ctrl->cnt = 0;
    for (i = 0; i < 2; i++) {
        koopa = &work->koopa[i];
        if (koopa->mode == 0) {
            ctrl->cnt++;
            ctrl->num--;
        }
        else if (koopa->mode == 1 && koopa->sub == 1) {
            ctrl->num--;
        }
    }
}

s32 fn_1_B85C(M786_WORK *work, M786_CTRL *ctrl)
{
    s32 mode;
    s32 rand;

    if (ctrl->cnt == 0) {
        rand = frandmod(10);
        if (rand < 3) {
            mode = 4;
        }
        else if (rand < 5) {
            mode = 3;
        }
        else if (rand < 7) {
            mode = 2;
        }
        else {
            mode = (frandmod(10) < 5) ? 6 : 7;
        }
    }
    else if (frandmod(10) < 5) {
        if (ctrl->unk1C < 2) {
            mode = 2;
            ctrl->unk1C++;
            ctrl->unk20 = 0;
        }
        else {
            mode = 3;
            ctrl->unk20++;
            ctrl->unk1C = 0;
        }
    }
    else if (ctrl->unk20 < 2) {
        mode = 3;
        ctrl->unk20++;
        ctrl->unk1C = 0;
    }
    else {
        mode = 2;
        ctrl->unk1C++;
        ctrl->unk20 = 0;
    }
    return mode;
}

void fn_1_B9A0(M786_WORK *work, M786_CTRL *ctrl)
{
    M786_KOOPA *koopa;
    s32 item;

    if (ctrl->start == 0 && work->meter.count >= 50 && ctrl->cnt == 1) {
        ctrl->start = 1;
        ctrl->koopaNo = 1;
        ctrl->step = 0;
    }
    if (ctrl->start == 0) {
        return;
    }
    switch (ctrl->step) {
        case 0:
            if (ctrl->num != 0) {
                break;
            }
            Hu3DMotionShiftSet(work->koopa[0].mdl, work->koopa[0].mot[1], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
            work->koopa[0].motWait = 30;
            fn_1_12110(0x34F, work->koopa[0].hookMdl, 1);
            koopa = &work->koopa[ctrl->koopaNo];
            if (koopa->mode == 0) {
                koopa->mode = 8;
                koopa->sub = 0;
                koopa->moveTime = 0;
                koopa->moveEnd = koopa->basePos;
                koopa->moveStart = koopa->moveEnd;
                koopa->pos = koopa->moveStart;
                koopa->pos.y = koopa->basePos.y + 25.0 * sin(M_PI * (360.0f * fn_1_11750(koopa->timer, 240)) / 180.0);
                if (koopa->timer < 240) {
                    koopa->timer++;
                }
                else {
                    koopa->timer = 0;
                }
                koopa->oldPos.y = koopa->pos.y;
                switch (koopa->no) {
                    case 1:
                        koopa->moveEnd.x = koopa->moveStart.x = -work->koopa[0].pos.x;
                        koopa->dir = work->koopa[0].dir * -1;
                        break;
                    case 2:
                        koopa->moveEnd.z = koopa->moveStart.z = work->koopa[0].pos.x;
                        koopa->dir = work->koopa[0].dir;
                        break;
                    case 3:
                        koopa->moveEnd.z = koopa->moveStart.z = -work->koopa[0].pos.x;
                        koopa->dir = work->koopa[0].dir * -1;
                        break;
                }
                koopa->moveStart.y = -3000.0f;
            }
            ctrl->step++;
            break;
        case 1:
            if (work->koopa[ctrl->koopaNo].mode == 1) {
                item = work->koopa[0].item;
                koopa = &work->koopa[ctrl->koopaNo];
                if (koopa->mode == 1 && koopa->item != item) {
                    koopa->nextItem = item;
                    koopa->mode = 7;
                    if (koopa->item == -1) {
                        koopa->sub = 10;
                    }
                    else {
                        koopa->sub = 0;
                    }
                }
                ctrl->step++;
            }
            break;
        case 2:
            if (work->koopa[ctrl->koopaNo].mode == 1) {
                ctrl->start = 0;
                if (lbl_1_bss_1C == -1) {
                    lbl_1_bss_1C = HuAudBGMPlay(0x47);
                }
            }
            break;
    }
}

void fn_1_BD00(M786_WORK *work, M786_CTRL *ctrl)
{
    M786_KOOPA *koopa;
    s32 wait;
    s32 i;

    switch (ctrl->time) {
        case 0:
            if (ctrl->num == 0) {
                ctrl->time++;
                break;
            }
            for (i = 0; i < 2; i++) {
                koopa = &work->koopa[i];
                if (koopa->mode != 0 && koopa->mode != 1 && koopa->mode != 8) {
                    koopa->mode = 1;
                    koopa->radius = 50.0f;
                    if (koopa->speed > 0.0f) {
                        koopa->sub = 0;
                    }
                    else {
                        koopa->speed = 0.0f;
                        koopa->sub = 1;
                    }
                }
            }
            break;
        case 1:
            if (work->koopa[0].item != 0) {
                for (i = 0; i < 2; i++) {
                    koopa = &work->koopa[i];
                    if (koopa->mode == 1 && koopa->item != 0) {
                        koopa->nextItem = 0;
                        koopa->mode = 7;
                        if (koopa->item == -1) {
                            koopa->sub = 10;
                        }
                        else {
                            koopa->sub = 0;
                        }
                    }
                }
                ctrl->time++;
            }
            else {
                ctrl->time = 3;
            }
            break;
        case 2:
            if (ctrl->num == 0) {
                ctrl->time++;
            }
            break;
        case 3:
            if (ctrl->mode == 2) {
                if (work->koopa[0].mode == 1) {
                    work->koopa[0].mode = 3;
                    work->koopa[0].sub = 0;
                    work->koopa[0].unkC0 = 60;
                    work->koopa[0].unkC4 = 3;
                    work->koopa[0].radius = 15.0f;
                }
                wait = frandmod(4) * 34 + 60;
                if (work->koopa[1].mode == 1) {
                    work->koopa[1].mode = 3;
                    work->koopa[1].sub = 0;
                    work->koopa[1].unkC0 = wait;
                    work->koopa[1].unkC4 = 3;
                    work->koopa[1].radius = 15.0f;
                }
                ctrl->time += 2;
            }
            else if (ctrl->mode == 3) {
                if (work->koopa[0].mode == 1) {
                    work->koopa[0].mode = 5;
                    work->koopa[0].sub = 0;
                    work->koopa[0].unkC8 = 60;
                    work->koopa[0].unkCC = 3;
                    work->koopa[0].radius = 15.0f;
                }
                wait = frandmod(4) * 34 + 60;
                if (work->koopa[1].mode == 1) {
                    work->koopa[1].mode = 5;
                    work->koopa[1].sub = 0;
                    work->koopa[1].unkC8 = wait;
                    work->koopa[1].unkCC = 3;
                    work->koopa[1].radius = 15.0f;
                }
                ctrl->time += 2;
            }
            else {
                switch (ctrl->mode) {
                    case 5:
                        if (work->koopa[0].mode == 1) {
                            work->koopa[0].mode = 3;
                            work->koopa[0].sub = 0;
                            work->koopa[0].unkC0 = 60;
                            work->koopa[0].unkC4 = 3;
                            work->koopa[0].radius = 15.0f;
                        }
                        wait = frandmod(3) * 34 + 60;
                        if (work->koopa[1].mode == 1) {
                            work->koopa[1].mode = 3;
                            work->koopa[1].sub = 0;
                            work->koopa[1].unkC0 = wait;
                            work->koopa[1].unkC4 = 3;
                            work->koopa[1].radius = 15.0f;
                        }
                        break;
                    case 6:
                        if (work->koopa[0].mode == 1) {
                            work->koopa[0].mode = 3;
                            work->koopa[0].sub = 0;
                            work->koopa[0].unkC0 = 60;
                            work->koopa[0].unkC4 = 3;
                            work->koopa[0].radius = 15.0f;
                        }
                        wait = frandmod(3) * 34 + 60;
                        if (work->koopa[1].mode == 1) {
                            work->koopa[1].mode = 5;
                            work->koopa[1].sub = 0;
                            work->koopa[1].unkC8 = wait;
                            work->koopa[1].unkCC = 3;
                            work->koopa[1].radius = 15.0f;
                        }
                        break;
                    case 7:
                        if (work->koopa[0].mode == 1) {
                            work->koopa[0].mode = 5;
                            work->koopa[0].sub = 0;
                            work->koopa[0].unkC8 = 60;
                            work->koopa[0].unkCC = 3;
                            work->koopa[0].radius = 15.0f;
                        }
                        wait = frandmod(3) * 34 + 60;
                        if (work->koopa[1].mode == 1) {
                            work->koopa[1].mode = 3;
                            work->koopa[1].sub = 0;
                            work->koopa[1].unkC0 = wait;
                            work->koopa[1].unkC4 = 3;
                            work->koopa[1].radius = 15.0f;
                        }
                        break;
                }
                ctrl->time += 2;
            }
            break;
        case 5:
            if (ctrl->num == 0) {
                ctrl->timer = 0;
                if (ctrl->unk18 == 0) {
                    ctrl->wait = frandmod(90) + 90;
                }
                else {
                    ctrl->wait = frandmod(60) + 120;
                }
                ctrl->unk18 ^= 1;
                ctrl->mode = 0;
            }
            break;
    }
}

void fn_1_C230(M786_WORK *work, M786_CTRL *ctrl)
{
    M786_PLAYER *player = &work->player;
    M786_KOOPA *koopa;
    HuVecF pos;
    s32 i;

    switch (ctrl->time) {
        case 0:
            if (ctrl->num == 0) {
                ctrl->time++;
                break;
            }
            for (i = 0; i < 2; i++) {
                koopa = &work->koopa[i];
                if (koopa->mode != 0 && koopa->mode != 1 && koopa->mode != 8) {
                    koopa->mode = 1;
                    koopa->radius = 50.0f;
                    if (koopa->speed > 0.0f) {
                        koopa->sub = 0;
                    }
                    else {
                        koopa->speed = 0.0f;
                        koopa->sub = 1;
                    }
                }
            }
            break;
        case 1:
            if (work->koopa[0].item != 1) {
                for (i = 0; i < 2; i++) {
                    koopa = &work->koopa[i];
                    if (koopa->mode == 1 && koopa->item != 1) {
                        koopa->nextItem = 1;
                        koopa->mode = 7;
                        if (koopa->item == -1) {
                            koopa->sub = 10;
                        }
                        else {
                            koopa->sub = 0;
                        }
                    }
                }
                ctrl->time++;
            }
            else {
                ctrl->time = 3;
            }
            break;
        case 2:
            if (ctrl->num == 0) {
                ctrl->time++;
            }
            break;
        case 3:
            if (fabs(player->mgp->actor->pos.x) < 140.0) {
                pos.y = pos.z = 0.0f;
                pos.x = (player->mgp->actor->pos.x > 0.0f) ? 140.0f : -140.0f;
            }
            else {
                pos = player->mgp->actor->pos;
            }
            fn_1_52E8(work, &pos);
            ctrl->time++;
            break;
        case 4:
            if (ctrl->num == 0) {
                for (i = 0; i < 2; i++) {
                    koopa = &work->koopa[i];
                    if (koopa->mode == 1) {
                        koopa->mode = 4;
                        koopa->sub = 0;
                        koopa->radius = 8.0f;
                    }
                }
                ctrl->time++;
            }
            break;
        case 5:
            if (ctrl->num == 0) {
                ctrl->timer = 0;
                ctrl->wait = frandmod(90) + 90;
                ctrl->mode = 0;
            }
            break;
    }
}

void fn_1_C594(M786_WORK *work)
{
    HuVecF pos = { 0.0f, 0.0f, 400.0f };
    float rotY = -180.0f;
    MGACTOR_PARAM param;
    M786_PLAYER *player;
    s32 i;
    s32 j;

    param.height = 120.0f;
    param.radius = 60.0f;
    param.param = 0;
    param.type = 0;
    param.attr = 0;
    param.narrowHook = NULL;
    param.correctHookParam = 0;
    param.correctHook = NULL;
    i = 0;
    player = &work->player;
    player->no = i;
    player->charNo = GwPlayerConf[i].charNo;
    player->padNo = GwPlayerConf[i].padNo;
    player->unk18 = 0;
    player->mode = 0;
    player->hitMask = 0;
    player->comWork = &work->com;
    player->comWork->unk0 = GwPlayerConf[i].type;
    player->comWork->player = player;
    if (player->charNo == 6) {
        param.height *= 1.2;
        param.radius *= 1.5;
    }
    player->mgp = MgPlayerCreate(i, &param, 2, 1, 3, NULL);
    player->mdlId = player->mgp->actor->mdlId;
    if (player->charNo == 6) {
        Hu3DModelScaleSet(player->mdlId, 0.9f, 0.9f, 0.9f);
    }
    for (j = 0; j < 9; j++) {
        work->mot[j] = CharMotionCreate(player->charNo, lbl_1_data_1BC[j]);
    }
    player->mot = work->mot;
    CharMotionDataClose(player->charNo);
    MgActorPosSet(player->mgp->actor, &pos);
    MgActorRotYSet(player->mgp->actor, rotY);
    MgPlayerAttrSet(player->mgp, 1);
    Hu3DModelShadowSet(player->mdlId);
    if (player->comWork->unk0 != 0) {
        fn_1_17C2C(work, player->comWork);
    }
}

void fn_1_C830(M786_WORK *work, M786_OBJ *obj)
{
    M786_PLAYER *player = &work->player;

    if (work->unk1204 == 0 && player->unk18 != 1 && player->mode == 0) {
        player->hitMask |= 1 << obj->no;
        player->unk28 = (obj->type == 1) ? 1 : 0;
        player->mode = 2;
        player->time = 0;
        player->com = 1;
        MgPlayerColDisable(player->mgp->actor);
        CharMotionShiftSet(player->charNo, player->mot[player->unk28 ? 5 : 4], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        Hu3DModelPosGet(player->mdlId, &player->pos);
        player->endPos = player->pos;
        player->endPos.x = 0.0f;
        player->endPos.z = 2000.0f;
        omVibrate(player->no, 20, 20, 0);
    }
}

void fn_1_C988(M786_WORK *work)
{
    M786_PLAYER *player = &work->player;

    if (player->mode == 0) {
        MgPlayerColDisable(player->mgp->actor);
        CharMotionShiftSet(player->charNo, player->mot[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        player->unk18 = 1;
    }
}

void fn_1_CA08(M786_WORK *work)
{
    M786_PLAYER *player = &work->player;
    M786_OBJ2 *obj2;
    M786_METER *meter;
    HuVecF pos;
    HuVecF rot;
    float y;
    float t;
    s32 num;
    u16 idx;

    if (player->comWork->unk0 != 0 && MgSeqModeGet() == 5) {
        fn_1_17D18(work, player->comWork);
    }
    switch (player->mode) {
        case 0:
            if ((player->mgp->actor->colGroundAttr & 0x400) && player->mgp->actor->colMesh != 0) {
                y = 50.0f + player->mgp->actor->pos.y;
                if (player->mgp->actor->velY > 1400.0f && y <= 275.0f) {
                    player->mgp->actor->velY = 0.0f;
                    player->mgp->timer = 0.0f;
                    player->mgp->subMode = 2;
                    idx = player->mgp->actor->colMesh - 1;
                    obj2 = &work->obj2[idx];
                    if (obj2->type == 2) {
                        obj2->time = 0;
                        obj2->type = 3;
                        omVibrate(work->player.no, 20, 7, 3);
                        num = obj2->num;
                        meter = &work->meter;
                        meter->markTime = 0;
                        meter->markOn = 1;
                        meter->markTarget = meter->markPos + 400.0f * num;
                        if (meter->markTarget > 40000.0f) {
                            meter->markTarget = 40000.0f;
                        }
                        if (obj2->se != -1) {
                            HuAudFXStop(obj2->se);
                            obj2->se = -1;
                        }
                        fn_1_12110(0x7BF, obj2->mdl[0], 1);
                    }
                }
            }
            break;
        case 2:
            t = fn_1_11750(player->time, 45);
            pos = fn_1_119B8(t, &player->pos, &player->endPos);
            pos.y = player->pos.y + 1200.0f * fn_1_11858(player->time, 45);
            Hu3DModelPosSetV(player->mdlId, &pos);
            if (player->unk28 == 0) {
                Hu3DModelRotGet(player->mdlId, &rot);
                rot.y += 15.0f;
                Hu3DModelRotSetV(player->mdlId, &rot);
            }
            if (player->time < 45) {
                player->time++;
            }
            else {
                CharMotionSet(player->charNo, player->mot[0]);
                CharModelAttrSet(player->charNo, 1);
                player->mode = 3;
            }
            break;
        case 4:
            break;
    }
}

void fn_1_CD1C(M786_WORK *work)
{
    M786_STAGE *stage = &work->stage;
    HU3D_MODELID mdlId;
    HuVecF pos;

    stage->unk0 = 0;
    stage->step = 0;
    stage->unk438 = 0;
    if (work->practice == 1) {
        Hu3DCameraPerspectiveSet(1, 60.0f, 10.0f, 30000.0f, 1.2f);
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0xA4, 0x33), HU_MEMNUM_OVL, HEAP_MODEL));
        stage->mdl[0] = mdlId;
        Hu3DModelAttrReset(mdlId, 1);
        Hu3DModelAttrReset(mdlId, 0x40000002);
        Hu3DModelAttrSet(mdlId, 0x40000001);
        Hu3DModelCameraSet(mdlId, 1);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0xA4, 0x34), HU_MEMNUM_OVL, HEAP_MODEL));
        stage->mdl[1] = mdlId;
        Hu3DModelAttrReset(mdlId, 1);
        Hu3DModelAttrSet(mdlId, 0x40000002);
        Hu3DModelAttrReset(mdlId, 0x40000001);
        Hu3DModelCameraSet(mdlId, 1);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0xA4, 0x36), HU_MEMNUM_OVL, HEAP_MODEL));
        stage->mdl[2] = mdlId;
        Hu3DModelAttrReset(mdlId, 1);
        Hu3DModelAttrReset(mdlId, 0x40000002);
        Hu3DModelAttrSet(mdlId, 0x40000001);
        Hu3DModelCameraSet(mdlId, 1);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
        pos = (HuVecF) { 0.0f, -58.0f, 200.0f };
        mdlId = work->player.mdlId;
        Hu3DModelPosSetV(mdlId, &pos);
        Hu3DModelScaleSet(mdlId, 0.066f, 0.066f, 0.066f);
        Hu3DModelRotSet(mdlId, 0.0f, -180.0f, 0.0f);
        Hu3DModelAttrSet(mdlId, 1);
        return;
    }
    Hu3DMotionTimeSet(work->model[2], 19.0f);
}

static inline void fn_1_MeterRun(M786_WORK *work)
{
    M786_METER *meter;
    float d;
    float s;
    s32 all;
    s32 sum;
    s32 i;

    fn_1_317C(work);
    meter = &work->meter;
    all = 1;
    for (i = 0; i < 4; i++) {
        if (work->obj2[i].type != 1) {
            all = 0;
            break;
        }
    }
    if (all == 1 && meter->state == 0 && MgSeqModeGet() == 5) {
        sum = 0;
        for (i = 0; i < 4; i++) {
            sum += work->obj2[i].num;
        }
        if (meter->state == 0) {
            if (meter->count + sum > 100) {
                sum = 100 - meter->count;
            }
            meter->state = 1;
            meter->add = sum;
            meter->rest = 400.0f * sum;
            meter->brake = 0.0f;
            meter->speed = 0.0f;
            meter->time = 0.0f;
            meter->timer = 15;
            meter->camX = work->cam.center.x;
            meter->camY = work->cam.center.y;
            meter->target = meter->pos + meter->rest;
            meter->mode = 1;
            Hu3DModelAttrReset(work->model[0], 0x40000002);
            Hu3DMotionSpeedSet(work->model[0], 0.001f);
            if (lbl_1_bss_18 != -1) {
                HuAudFXStop(lbl_1_bss_18);
                lbl_1_bss_18 = -1;
            }
            if (meter->se == -1) {
                meter->se = HuAudFXPlay(0x7BC);
            }
        }
    }
    if (meter->markOn == 1) {
        if (meter->markTime == 0) {
            HuSprAttrReset(meter->grp, 2, 4);
        }
        meter->markTime++;
        d = (meter->markTarget - meter->markPos) * fn_1_11858(meter->markTime, 15);
        HuSprPosSet(meter->grp, 2, 41.0f, 420.0f - 0.00875f * (meter->markPos + d));
        s = 0.15 * sin(M_PI * (180.0f * fn_1_11750(meter->markTime, 15)) / 180.0);
        HuSprScaleSet(meter->grp, 2, 1.0f - s, 1.0 + s);
        if (meter->markTime == 15) {
            meter->markOn = 0;
            meter->markPos = meter->markTarget;
        }
    }
    fn_1_1FD0(work, meter);
    fn_1_6690(work);
}

void fn_1_D13C(M786_WORK *work, s16 start)
{
    M786_STAGE *stage = &work->stage;
    M786_METER *meter;
    HuVecF pos;
    float t;
    float d;
    float s;
    s32 all;
    s32 sum;
    s32 i;

    if (start == 0) {
        stage->camPos = (HuVecF) { 0.0f, -40.0f, 185.0f };
        stage->camTarget = (HuVecF) { 0.0f, 30.0f, 10.0f };
        Hu3DModelPosSet(stage->mdl[2], stage->camPos.x, stage->camPos.y, stage->camPos.z - 20.0f);
        MgSeqModeChangeOff();
        HuAudJinglePlay(0x6C);
        if (lbl_1_bss_18 == -1) {
            lbl_1_bss_18 = HuAudFXPlay(0x7B6);
        }
    }
    if (start == 0) {
        stage->step = 2;
        stage->time = 0;
    }
    switch (stage->step) {
        case 1:
            stage->time++;
            if (stage->time > 60) {
                stage->time = 0;
                stage->step++;
            }
            break;
        case 2:
            t = fn_1_117A8(stage->time, 420);
            stage->camPos = (HuVecF) { 0.0f, -40.0f, 185.0f };
            stage->camTarget = (HuVecF) { 0.0f, 30.0f, 10.0f };
            stage->camPos2 = (HuVecF) { 0.0f, -115.0f, 1100.0f };
            stage->camTarget2 = (HuVecF) { 0.0f, 230.0f, 10.0f };
            stage->camCurPos = fn_1_119B8(t, &stage->camPos, &stage->camPos2);
            stage->camCurTarget = fn_1_119B8(t, &stage->camTarget, &stage->camTarget2);
            fn_1_E48(work, &stage->camCurPos, &stage->camCurTarget);
            Hu3DModelPosSet(stage->mdl[2], stage->camCurPos.x, stage->camCurPos.y, stage->camCurPos.z - 20.0f);
            stage->time++;
            if (stage->time == 360) {
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            }
            if (stage->time > 420) {
                stage->step = 10;
            }
            break;
        case 10:
            stage->step++;
            break;
        case 11:
            if (WipeCheckEnd() == 0) {
                stage->step++;
            }
            break;
        case 12:
            stage->camPos = (HuVecF) { 0.0f, 40.0f, 170.0f };
            stage->camTarget = (HuVecF) { 0.0f, -70.0f, -40.0f };
            fn_1_E48(work, &stage->camPos, &stage->camTarget);
            Hu3DModelAttrSet(stage->mdl[2], 1);
            Hu3DModelAttrReset(work->player.mdlId, 1);
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 60);
            stage->step++;
            break;
        case 13:
            stage->step = 20;
            break;
        case 20:
            CharMotionSet(work->player.charNo, work->player.mot[2]);
            stage->playerStart = (HuVecF) { 0.0f, -58.0f, 250.0f };
            stage->playerEnd = (HuVecF) { 0.0f, -58.0f, -60.0f };
            stage->time = 0;
            stage->step++;
            break;
        case 21:
            if (stage->time == 100) {
                Hu3DModelAttrReset(stage->mdl[1], 0x40000002);
                Hu3DMotionSpeedSet(stage->mdl[1], 0.2f);
                HuAudFXPlay(0x7B8);
            }
            t = fn_1_11750(stage->time, 250);
            pos = fn_1_119B8(t, &stage->playerStart, &stage->playerEnd);
            Hu3DModelPosSetV(work->player.mdlId, &pos);
            Hu3DModelRotSet(work->player.mdlId, 0.0f, -180.0f, 0.0f);
            if (stage->time == 220) {
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
                if (lbl_1_bss_18 != -1) {
                    HuAudFXStop(lbl_1_bss_18);
                    lbl_1_bss_18 = -1;
                }
            }
            stage->time++;
            if (stage->time > 250) {
                stage->step = 30;
            }
            break;
        case 30:
            stage->step++;
            break;
        case 31:
            if (WipeCheckEnd() == 0) {
                stage->step = 40;
            }
            break;
        case 40:
            Hu3DModelKill(stage->mdl[0]);
            Hu3DModelKill(stage->mdl[1]);
            stage->step++;
            break;
        case 41:
            fn_1_12C4(work);
            fn_1_1530(work);
            fn_1_36A8(work);
            fn_1_7E3C(work);
            fn_1_2880(work);
            stage->camPos = (HuVecF) { 0.0f, 1800.0f, 2120.0f };
            stage->camTarget = (HuVecF) { 0.0f, 0.0f, 0.0f };
            fn_1_E48(work, &stage->camPos, &stage->camTarget);
            Hu3DCameraPerspectiveSet(1, 40.0f, 10.0f, 30000.0f, 1.2f);
            stage->playerStart = (HuVecF) { 0.0f, 0.0f, 1400.0f };
            if (work->player.charNo == 6) {
                Hu3DModelScaleSet(work->player.mdlId, 0.9f, 0.9f, 0.9f);
            }
            else {
                Hu3DModelScaleSet(work->player.mdlId, 1.0f, 1.0f, 1.0f);
            }
            Hu3DModelPosSetV(work->player.mdlId, &stage->playerStart);
            Hu3DModelAttrReset(work->model[41], 1);
            stage->step++;
            break;
        case 42:
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 60);
            if (lbl_1_bss_18 == -1) {
                lbl_1_bss_18 = HuAudFXPlay(0x7BB);
            }
            stage->step++;
            break;
        case 43:
            stage->step = 50;
            break;
        case 50:
            stage->playerEnd = (HuVecF) { 0.0f, 1.0f, 400.0f };
            stage->time = 0;
            stage->step++;
            break;
        case 51:
            t = fn_1_11750(stage->time, 90);
            pos = fn_1_119B8(t, &stage->playerStart, &stage->playerEnd);
            Hu3DModelPosSetV(work->player.mdlId, &pos);
            stage->time++;
            if (stage->time > 90) {
                stage->step++;
            }
            break;
        case 52:
            CharMotionShiftSet(work->player.charNo, work->player.mot[3], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
            Hu3DModelAttrReset(work->model[41], 0x40000002);
            HuAudFXPlay(0x7B9);
            stage->time = 0;
            stage->step++;
            break;
        case 53:
            stage->time++;
            if (stage->time == 60) {
                Hu3DModelAttrSet(work->model[41], 1);
                MgSeqModeChangeOn();
                MgSeqModeNext();
            }
            break;
    }
    if (stage->step >= 42) {
        fn_1_MeterRun(work);
    }
    fn_1_E2E4(stage);
}

void fn_1_E2E4(M786_STAGE *stage)
{
    stage->unk438++;
    switch (stage->unk438) {
        case 120:
        case 258:
            HuAudFXPlay(0x7B7);
            break;
    }
}

void fn_1_E33C(M786_WORK *work, s16 time)
{
    HuVecF pos = { 0.0f, 0.0f, 400.0f };

    if (time == 0 && work->meter.count < 5 && lbl_1_bss_18 == -1) {
        lbl_1_bss_18 = HuAudFXPlay(0x7BB);
    }
    if (time == 30) {
        CharMotionShiftSet(work->player.charNo, work->player.mot[3], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
    }
    if (time == 90) {
        MgSeqModeChangeOn();
        MgSeqModeNext();
    }
    fn_1_MeterRun(work);
}

void fn_1_E750(M786_WORK *work)
{
    M786_STAGE *stage = &work->stage;
    M786_BLOCK *block;
    s32 i;

    stage->step = 0;
    stage->time = 0;
    for (i = 1; i < 7; i++) {
        block = &stage->block[i];
        block->on = 0;
        block->unk70 = 0;
        block->unk50 = 0;
        block->se = -1;
    }
}

void fn_1_E7C8(M786_WORK *work, s16 frame)
{
    M786_STAGE *stage = &work->stage;
    M786_PLAYER *player = &work->player;
    M786_BLOCK *block;
    float t;
    float rotY;
    s32 playerNo;

    switch (stage->step) {
        case 0:
            stage->time++;
            if (stage->time == 60) {
                stage->step++;
            }
            break;
        case 1:
            fn_1_B7C4(work, &work->ctrl);
            if (work->ctrl.num == 0 && player->mgp->mode == 0) {
                stage->playerStart = (HuVecF) { 0.0f, 0.0f, 0.0f };
                fn_1_52E8(work, &stage->playerStart);
                stage->step++;
            }
            break;
        case 2:
            if (MgActorVecChase(player->mgp, &stage->playerStart, 10.0f, 5.0f) == 1) {
                MgPlayerColDisable(player->mgp->actor);
                Hu3DModelRotGet(player->mdlId, &player->rot);
                player->rot.y = fn_1_10DD4(player->rot.y);
                CharMotionShiftSet(player->charNo, player->mot[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                stage->time = 8;
                stage->step++;
            }
            break;
        case 3:
            fn_1_B7C4(work, &work->ctrl);
            if (stage->time > 0) {
                stage->time--;
                if (player->rot.y >= 0.0f) {
                    rotY = 180.0f - (180.0f - player->rot.y) * fn_1_11858(stage->time, 8);
                }
                else {
                    rotY = -180.0f - (-180.0f - player->rot.y) * fn_1_11858(stage->time, 8);
                }
                Hu3DModelRotSet(player->mdlId, 0.0f, rotY, 0.0f);
            }
            else if (work->ctrl.num == 0 && frame > 150) {
                stage->step++;
            }
            break;
        case 4:
            CharMotionShiftSet(player->charNo, player->mot[8], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
            stage->step++;
            stage->time = 20;
            break;
        case 5:
            stage->time--;
            if (stage->time == 0) {
                block = &stage->block[0];
                block->rot = (HuVecF) { 0.0f, 0.0f, 0.0f };
                block->scale = 0.01f;
                Hu3DModelObjPosGet(player->mdlId, lbl_1_data_328, &block->start);
                block->start.y += 50.0f;
                block->start.z -= 20.0f;
                block->end = block->start;
                block->end.y += 300.0f;
                Hu3DModelScaleSet(block->mdl[0], block->scale, block->scale, block->scale);
                Hu3DModelAttrReset(block->mdl[0], 1);
                Hu3DModelAttrReset(block->mdl[0], 0x40000002);
                Hu3DModelAttrSet(block->mdl[0], 0x40000001);
                block->pos = block->start;
                fn_1_10944(work, block);
                block->se = fn_1_12110(0x21, block->mdl[0], 1);
                fn_1_12110(0x22, block->mdl[0], 1);
                block->time = 0;
                stage->step++;
            }
            break;
        case 6:
            block = &stage->block[0];
            block->time++;
            block = &stage->block[0];
            t = fn_1_11858(block->time, 30);
            block->pos = fn_1_119B8(t, &block->start, &block->end);
            if (block->time <= 15) {
                block->scale = fn_1_11750(block->time, 15);
            }
            block->rot.y = 720.0f * fn_1_11750(block->time, 30);
            Hu3DModelPosSetV(block->mdl[0], &block->pos);
            Hu3DModelRotSetV(block->mdl[0], &block->rot);
            Hu3DModelScaleSet(block->mdl[0], block->scale, block->scale, block->scale);
            if (block->time == 30) {
                stage->time = 0;
                stage->time2 = 0;
                block->time = 0;
                stage->step++;
            }
            break;
        case 7:
            block = &stage->block[0];
            fn_1_FEF0(block);
            stage->time++;
            if (stage->time != 90) {
                break;
            }
            stage->time2 = 0;
            stage->time = 0;
            stage->step++;
            stage->camPos = (HuVecF) { 0.0f, 1800.0f, 2120.0f };
            stage->camTarget = (HuVecF) { 0.0f, 0.0f, 0.0f };
            stage->camPos2 = (HuVecF) { 0.0f, 1250.0f, 2220.0f };
            stage->camTarget2 = (HuVecF) { 0.0f, 250.0f, 0.0f };
        case 8:
            block = &stage->block[0];
            fn_1_FEF0(block);
            block->rotSpeed = 45.0f * fn_1_11750(stage->time2, 90);
            block->rot.y += block->rotSpeed;
            Hu3DModelRotSetV(block->mdl[0], &block->rot);
            stage->time2++;
            if (stage->time2 > 90) {
                stage->time2 = 0;
                stage->step++;
            }
            break;
        case 9:
            block = &stage->block[0];
            fn_1_FEF0(block);
            block->rot.y += block->rotSpeed;
            Hu3DModelRotSetV(block->mdl[0], &block->rot);
            stage->time++;
            if (stage->time > 30) {
                stage->time = 0;
                stage->step++;
                CharMotionShiftSet(player->charNo, player->mot[0], 0.0f, 60.0f, HU3D_MOTATTR_LOOP);
                HuAudFXStop(block->se);
                fn_1_12110(0x1F, block->mdl[0], 1);
            }
            break;
        case 10:
            if (stage->time < 30) {
                stage->time++;
                t = fn_1_118F8(stage->time, 30);
                stage->camCurPos = fn_1_119B8(t, &stage->camPos, &stage->camPos2);
                stage->camCurTarget = fn_1_119B8(t, &stage->camTarget, &stage->camTarget2);
                fn_1_E48(work, &stage->camCurPos, &stage->camCurTarget);
            }
            block = &stage->block[0];
            fn_1_FEF0(block);
            block->rot.y += block->rotSpeed;
            block->pos.y += 2000.0f * fn_1_11750(stage->time2, 30);
            Hu3DModelPosSetV(block->mdl[0], &block->pos);
            Hu3DModelRotSetV(block->mdl[0], &block->rot);
            stage->time2++;
            if (stage->time2 > 30) {
                Hu3DModelAttrSet(block->mdl[0], 1);
                fn_1_10A70(block);
                stage->time = 0;
                stage->step++;
            }
            break;
        case 11:
            stage->time++;
            if (stage->time > 60) {
                stage->time = 0;
                stage->time2 = 0;
                stage->count = 0;
                stage->step++;
            }
            break;
        case 12:
            if (fn_1_1038C(work) == 1) {
                stage->count++;
                if (stage->count < 4) {
                    work->koopa[0].shakeOn = 1;
                    work->koopa[0].shakeMax = 30;
                    work->koopa[0].shakeTime = 0;
                    work->koopa[0].shakeAmp = 20.0f;
                }
                else if (stage->count == 4) {
                    work->koopa[0].shakeOn = 1;
                    work->koopa[0].shakeMax = 600;
                    work->koopa[0].shakeTime = 0;
                    work->koopa[0].shakeAmp = 20.0f;
                }
                if (stage->count == 1) {
                    Hu3DMotionShiftSet(work->koopa[0].mdl, work->koopa[0].mot[3], 78.0f, 8.0f, HU3D_MOTATTR_NONE);
                    fn_1_12110(0x351, work->koopa[0].hookMdl, 1);
                    Hu3DMotionShiftSet(work->koopa[1].mdl, work->koopa[1].mot[5], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
                }
                if (stage->count == 2) {
                    Hu3DMotionShiftSet(work->koopa[0].mdl, work->koopa[0].mot[3], 78.0f, 8.0f, HU3D_MOTATTR_NONE);
                    fn_1_12110(0x351, work->koopa[0].hookMdl, 1);
                }
                if (stage->count == 21) {
                    stage->se = HuAudFXPlay(0x7CB);
                }
                if (stage->count > 20) {
                    fn_1_10324(work);
                }
            }
            if (work->koopa[1].mot[5] == (s16)Hu3DMotionIDGet(work->koopa[1].mdl) && Hu3DMotionEndCheck(work->koopa[1].mdl) == 1 && work->koopa[1].mode != 11) {
                work->koopa[1].mode = 11;
                work->koopa[1].headPos = work->koopa[1].pos;
                work->koopa[1].headPos.x = 1000.0f + work->koopa[1].headPos.x;
                work->koopa[1].headPos.y -= 200.0f;
                work->koopa[1].headPos.z -= 10.0f;
                work->koopa[1].basePos = work->koopa[1].pos;
                work->koopa[1].sub = 0;
                work->koopa[1].unkEC = 0;
            }
            stage->time++;
            if (stage->time == lbl_1_data_2B8[stage->time2]) {
                stage->time = 0;
                fn_1_FFA4(stage);
                stage->time2++;
                if (stage->time2 == 28) {
                    stage->time = 0;
                    stage->step = 15;
                }
            }
            break;
        case 15:
            if (fn_1_1038C(work) == 1) {
                fn_1_10324(work);
            }
            stage->time++;
            if (stage->time > 120) {
                work->koopa[0].mode = 10;
                work->koopa[0].sub = 0;
                work->koopa[0].unkE8 = 0;
                work->koopa[0].headPos = work->koopa[0].pos;
                work->koopa[0].headPos.y -= 500.0f;
                work->koopa[0].headPos.x -= 50.0f;
                fn_1_12110(0x354, work->koopa[0].hookMdl, 1);
                stage->time = 0;
                stage->step++;
            }
            break;
        case 16:
            fn_1_1038C(work);
            stage->time++;
            if (stage->time > 120) {
                stage->camPos = stage->camPos2;
                stage->camTarget = stage->camTarget2;
                stage->camPos2 = (HuVecF) { 0.0f, 465.0f, 1025.0f };
                stage->camTarget2 = (HuVecF) { 0.0f, 250.0f, 0.0f };
                CharMotionShiftSet(work->player.charNo, work->player.mot[1], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                work->koopa[1].mode = 12;
                work->koopa[1].sub = 0;
                work->koopa[1].unkEC = 0;
                work->koopa[1].basePos = (HuVecF) { 0.0f, 0.0f, -1000.0f };
                work->koopa[1].moveStart = (HuVecF) { 0.0f, 0.0f, -1000.0f };
                work->koopa[1].moveEnd = (HuVecF) { 2500.0f, 200.0f, -1000.0f };
                work->koopa[1].rotY = 0.0f;
                work->koopa[1].rot = (HuVecF) { 0.0f, -90.0f, 0.0f };
                work->koopa[1].headPos = (HuVecF) { 0.0f, 0.0f, -0.0f };
                work->koopa[1].speed = 0.0f;
                work->koopa[1].radius = 15.0f;
                fn_1_108DC(stage);
                HuAudFXStop(stage->se);
                stage->time = 0;
                stage->step++;
            }
            break;
        case 17:
            t = fn_1_118F8(stage->time, 30);
            stage->camCurPos = fn_1_119B8(t, &stage->camPos, &stage->camPos2);
            stage->camCurTarget = fn_1_119B8(t, &stage->camTarget, &stage->camTarget2);
            fn_1_E48(work, &stage->camCurPos, &stage->camCurTarget);
            Hu3DModelRotSet(work->player.mdlId, 0.0f, 180.0f - 180.0f * fn_1_118F8(stage->time, 30), 0.0f);
            stage->time++;
            if (stage->time == 22) {
                CharMotionShiftSet(work->player.charNo, work->player.mot[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            }
            if (stage->time > 30) {
                stage->step++;
            }
            break;
        case 18:
            CharMotionShiftSet(work->player.charNo, work->player.mot[6], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
            if (_CheckFlag(0x30001)) {
                MgSeqWinSet(work->player.charNo, -1, -1, -1);
            }
            playerNo = work->player.no;
            if (!_CheckFlag(0x10010)) {
                GwPlayer[playerNo].unk32 = 10;
            }
            MgSeqModeNext();
            stage->step = 0;
            break;
    }
}

void fn_1_FCE4(M786_WORK *work, s16 time)
{
    M786_STAGE *stage = &work->stage;
    M786_PLAYER *player = &work->player;
    M786_KOOPA *koopa = &work->koopa[1];

    switch (stage->step) {
        case 0:
            if (koopa->mode == 1) {
                stage->time = 0;
                stage->step++;
            }
        case 1:
            stage->time++;
            if (stage->time > 60) {
                Hu3DMotionShiftSet(koopa->mdl, koopa->mot[6], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
                stage->time = 0;
                stage->step++;
            }
            break;
        case 2:
            fn_1_FFA4(stage);
            stage->step++;
            break;
        case 3:
            if (fn_1_1038C(work) == 1) {
                Hu3DMotionShiftSet(koopa->mdl, koopa->mot[7], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
                koopa->mode = 10;
                koopa->sub = 0;
                koopa->unkE8 = 0;
                koopa->headPos = koopa->pos;
                koopa->headPos.y -= 500.0f;
                koopa->headPos.x -= 50.0f;
                if (stage->block[1].start.x > 0.0f) {
                    koopa->headPos.x = koopa->pos.x - 50.0f;
                }
                else {
                    koopa->headPos.x = 50.0f + koopa->pos.x;
                }
                stage->step++;
            }
            break;
        case 4:
            fn_1_1038C(work);
            break;
    }
}

void fn_1_FEF0(M786_BLOCK *block)
{
    block->pos.y = block->end.y + 50.0 * sin(M_PI * (360.0f * fn_1_11750(block->time, 180)) / 180.0);
    Hu3DModelPosSetV(block->mdl[0], &block->pos);
    block->time++;
    if (block->time > 180) {
        block->time = 0;
    }
}

void fn_1_FFA4(M786_STAGE *stage)
{
    M786_BLOCK *block;
    HuVecF dir;
    s32 i;

    for (i = 1; i < 7; i++) {
        block = &stage->block[i];
        if (block->on != 0) {
            continue;
        }
        block->start.x = frandmod(2000) - 1000.0f;
        block->start.y = 1500.0f;
        block->start.z = frandmod(2000) - 2000.0f;
        if (MgSeqModeGet() == 8) {
            block->end.x = 0.0f;
            block->end.y = 350.0f;
            block->end.z = -800.0f;
        }
        else {
            block->end.x = frandmod(150);
            if (block->start.x < 0.0f) {
                block->end.x *= -1.0f;
            }
            block->end.y = frandmod(150) + 200;
            block->end.z = -800.0f;
        }
        VECSubtract(&block->end, &block->start, &dir);
        block->rot.x = block->rot.y = 0.0f;
        block->rot.z = 180.0 * (atan2(dir.x, -dir.y) / M_PI);
        Hu3DModelRotSetV(block->mdl[0], &block->rot);
        Hu3DModelPosSetV(block->mdl[0], &block->start);
        Hu3DModelAttrReset(block->mdl[0], 1);
        Hu3DModelAttrReset(block->mdl[0], 0x40000002);
        Hu3DModelAttrReset(block->mdl[0], 0x40000001);
        Hu3DMotionSpeedSet(block->mdl[0], 1.0f);
        Hu3DModelScaleSet(block->mdl[0], 1.5f, 1.5f, 1.5f);
        Hu3DModelScaleSet(block->mdl[1], 1.5f, 1.5f, 1.5f);
        Hu3DMotionTimeSet(block->mdl[0], 0.0f);
        block->on = 1;
        block->time = 0;
        block->unk8 = 0;
        break;
    }
}

void fn_1_102A4(M786_WORK *work, HuVecF *pos)
{
    M786_STAGE *stage = &work->stage;
    M786_BLOCK *block;
    s32 i;

    for (i = 1; i < 7; i++) {
        block = &stage->block[i];
        if (block->unk70 == 0) {
            block->unk70 = 1;
            block->unk74 = 0;
            block->unk78 = *pos;
            break;
        }
    }
}

void fn_1_10324(M786_WORK *work)
{
    M786_STAGE *stage = &work->stage;
    M786_BLOCK *block;
    s32 i;

    for (i = 1; i < 7; i++) {
        block = &stage->block[i];
        if (block->unk50 == 0) {
            block->unk50 = 1;
            block->unk54 = 0;
            break;
        }
    }
}

s32 fn_1_1038C(M786_WORK *work)
{
    M786_BLOCK *block;
    s32 done;
    s32 i;
    float t;
    HuVecF pos2d;

    done = 0;
    for (i = 1; i < 7; i++) {
        block = &work->stage.block[i];
        if (block->on == 0) {
            continue;
        }
        if (block->unk8 != 0) {
            continue;
        }
        t = fn_1_11750(block->time, 40);
        block->pos = fn_1_119B8(t, &block->start, &block->end);
        Hu3DModelPosSetV(block->mdl[0], &block->pos);
        block->time++;
        Hu3D3Dto2D(&block->pos, 1, &pos2d);
        if (pos2d.x >= 0.0f && pos2d.x <= 576.0f && pos2d.y >= 0.0f && pos2d.y <= 480.0f && block->se == -1) {
            block->se = fn_1_12110(0x7C9, block->mdl[0], 1);
        }
        if (block->time > 40) {
            HuVecF pos;
            Hu3DModelAttrSet(block->mdl[0], 1);
            done = 1;
            block->on = 0;
            pos = block->pos;
            fn_1_102A4(work, &pos);
            fn_1_12110(0x7CA, block->mdl[0], 1);
            block->se = -1;
        }
    }
    for (i = 1; i < 7; i++) {
        block = &work->stage.block[i];
        if (block->unk70 == 0) {
            continue;
        }
        switch (block->unk74) {
            case 0:
                Hu3DModelAttrReset(block->mdl[1], 1);
                Hu3DModelAttrReset(block->mdl[1], 0x40000002);
                Hu3DModelAttrReset(block->mdl[1], 0x40000001);
                Hu3DMotionTimeSet(block->mdl[1], 0.0f);
                Hu3DModelPosSetV(block->mdl[1], &block->unk78);
                block->unk74++;
            case 1:
                if (Hu3DMotionEndCheck(block->mdl[1]) == 1) {
                    Hu3DModelAttrSet(block->mdl[1], 1);
                    block->unk70 = 0;
                }
                break;
        }
    }
    for (i = 1; i < 7; i++) {
        block = &work->stage.block[i];
        if (block->unk50 == 0) {
            continue;
        }
        switch (block->unk54) {
            case 0:
                Hu3DModelAttrReset(block->mdl[2], 1);
                Hu3DModelAttrReset(block->mdl[2], 0x40000002);
                Hu3DModelAttrReset(block->mdl[2], 0x40000001);
                block->unk54++;
            case 1:
                block->unk58 = 50.0f * frandmod(8) - 200.0f;
                block->unk5C = 50.0f * frandmod(8) - 200.0f;
                block->unk64 = work->koopa[0].pos;
                block->unk64.y += 150.0f;
                block->unk64.z += 200.0f;
                Hu3DMotionTimeSet(block->mdl[2], 0.0f);
                Hu3DModelPosSet(block->mdl[2], block->unk64.x + block->unk58, block->unk64.y + block->unk5C, block->unk64.z);
                Hu3DModelScaleSet(block->mdl[2], 1.0f, 1.0f, 1.0f);
                block->unk54++;
                break;
            case 2:
                block->unk64 = work->koopa[0].pos;
                block->unk64.y += 150.0f;
                block->unk64.z += 200.0f;
                Hu3DModelPosSet(block->mdl[2], block->unk64.x + block->unk58, block->unk64.y + block->unk5C, block->unk64.z);
                if (Hu3DMotionEndCheck(block->mdl[2]) == 1) {
                    block->unk54 = 1;
                }
                break;
        }
    }
    return done;
}

void fn_1_108DC(M786_STAGE *stage)
{
    s32 i;
    M786_BLOCK *block;

    for (i = 1; i < 7; i++) {
        block = &stage->block[i];
        block->on = 0;
        Hu3DModelAttrSet(block->mdl[2], 1);
    }
}

void fn_1_10944(M786_WORK *work, M786_BLOCK *block)
{
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 i;

    block->parMdl = Hu3DParticleCreate(work->anim[1], 64);
    Hu3DModelAttrReset(block->parMdl, 1);
    Hu3DModelLayerSet(block->parMdl, 1);
    Hu3DModelCameraSet(block->parMdl, 1);
    Hu3DParticleColSet(block->parMdl, 0xFF, 0xFF, 0xC0);
    Hu3DParticleScaleSet(block->parMdl, 1.0f);
    Hu3DParticleBlendModeSet(block->parMdl, 1);
    Hu3DParticleTPLvlSet(block->parMdl, 1.0f);
    Hu3DParticleHookSet(block->parMdl, fn_1_10AA0);
    particle = Hu3DData[block->parMdl].hookData;
    particle->work = block;
    data = particle->data;
    for (i = 0; i < 64; i++, data++) {
        data->vel.y = 0.0f;
        data->scale = 0.0f;
        data->time = 0;
        data->parManId = -1;
    }
}

void fn_1_10A70(M786_BLOCK *block)
{
    Hu3DModelKill(block->parMdl);
}

void fn_1_10AA0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    GXColor color = { 0xFF, 0xFF, 0xC0, 0xC0 };
    M786_BLOCK *block;
    HU3D_PARTICLE_DATA *data;
    s32 i;
    HuVecF dir;
    float t;

    block = particle->work;
    data = particle->data;
    for (i = 0; i < 64; i++, data++) {
        if (data->parManId < 0) {
            dir.x = frandmod(100) - 50.0f;
            dir.y = frandmod(100) - 50.0f;
            dir.z = frandmod(100) - 50.0f;
            PSVECNormalize(&dir, &dir);
            PSVECScale(&dir, &dir, 100.0f * block->scale);
            data->pos.x = dir.x + block->pos.x;
            data->pos.y = dir.y + block->pos.y;
            data->pos.z = dir.z + block->pos.z;
            data->vel.y = 0.0f;
            data->scale = block->scale * (20.0f + frandmod(20));
            data->parManId = block->scale * (frandmod(12) + 18);
            data->time = 0;
        }
        data->time++;
        t = data->time / data->parManId;
        data->pos.y += 0.016666668f * data->vel.y;
        data->vel.y += -16.333334f;
        data->color.a = 192.0f * (1.0f - t);
        if (data->time > data->parManId) {
            data->scale = 0.0f;
            data->parManId = -1;
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

float fn_1_10DD4(float angle)
{
    while (angle >= 180.0f) {
        angle -= 360.0f;
    }
    while (angle < -180.0f) {
        angle += 360.0f;
    }
    return angle;
}

void fn_1_10E2C(float *time, HuVecF *pos, HuVecF *out, s32 num)
{
    s32 i;
    float *diff;
    HuVecF *work;
    HuVecF tmp;

    diff = HuMemDirectMallocNum(HEAP_HEAP, num * sizeof(float), HU_MEMNUM_OVL);
    work = HuMemDirectMallocNum(HEAP_HEAP, num * sizeof(HuVecF), HU_MEMNUM_OVL);
    out[0].x = 0.0f;
    out[0].y = 0.0f;
    out[0].z = 0.0f;
    out[num - 1].x = 0.0f;
    out[num - 1].y = 0.0f;
    out[num - 1].z = 0.0f;
    for (i = 0; i < num - 1; i++) {
        diff[i] = time[i + 1] - time[i];
        work[i + 1].x = (pos[i + 1].x - pos[i].x) / diff[i];
        work[i + 1].y = (pos[i + 1].y - pos[i].y) / diff[i];
        work[i + 1].z = (pos[i + 1].z - pos[i].z) / diff[i];
    }
    out[1].x = work[2].x - work[1].x - diff[0] * out[0].x;
    out[1].y = work[2].y - work[1].y - diff[0] * out[0].y;
    out[1].z = work[2].z - work[1].z - diff[0] * out[0].z;
    work[1].x = 2.0f * (time[2] - time[0]);
    work[1].y = 2.0f * (time[2] - time[0]);
    work[1].z = 2.0f * (time[2] - time[0]);
    for (i = 1; i < num - 2; i++) {
        tmp.x = diff[i] / work[i].x;
        tmp.y = diff[i] / work[i].y;
        tmp.z = diff[i] / work[i].z;
        out[i + 1].x = work[i + 2].x - work[i + 1].x - tmp.x * out[i].x;
        out[i + 1].y = work[i + 2].y - work[i + 1].y - tmp.y * out[i].y;
        out[i + 1].z = work[i + 2].z - work[i + 1].z - tmp.z * out[i].z;
        work[i + 1].x = 2.0f * (time[i + 2] - time[i]) - tmp.x * diff[i];
        work[i + 1].y = 2.0f * (time[i + 2] - time[i]) - tmp.y * diff[i];
        work[i + 1].z = 2.0f * (time[i + 2] - time[i]) - tmp.z * diff[i];
    }
    out[num - 2].x -= diff[num - 2] * out[num - 1].x;
    out[num - 2].y -= diff[num - 2] * out[num - 1].y;
    out[num - 2].z -= diff[num - 2] * out[num - 1].z;
    for (i = num - 2; i > 0; i--) {
        out[i].x = (out[i].x - diff[i] * out[i + 1].x) / work[i].x;
        out[i].y = (out[i].y - diff[i] * out[i + 1].y) / work[i].y;
        out[i].z = (out[i].z - diff[i] * out[i + 1].z) / work[i].z;
    }
    HuMemDirectFree(work);
    HuMemDirectFree(diff);
}

HuVecF fn_1_11458(float t, float *time, HuVecF *pos, HuVecF *coef, s32 num)
{
    HuVecF ret;
    float h;
    float dt;
    s32 lo;
    s32 hi;
    s32 mid;

    lo = 0;
    hi = num - 1;
    while (lo < hi) {
        mid = (lo + hi) / 2;
        if (time[mid] < t) {
            lo = mid + 1;
        }
        else {
            hi = mid;
        }
    }
    if (lo > 0) {
        lo--;
    }
    h = time[lo + 1] - time[lo];
    dt = t - time[lo];
    ret.x = pos[lo].x + dt * (dt * (3.0f * coef[lo].x + dt * (coef[lo + 1].x - coef[lo].x) / h) + ((pos[lo + 1].x - pos[lo].x) / h - h * (2.0f * coef[lo].x + coef[lo + 1].x)));
    ret.y = pos[lo].y + dt * (dt * (3.0f * coef[lo].y + dt * (coef[lo + 1].y - coef[lo].y) / h) + ((pos[lo + 1].y - pos[lo].y) / h - h * (2.0f * coef[lo].y + coef[lo + 1].y)));
    ret.z = pos[lo].z + dt * (dt * (3.0f * coef[lo].z + dt * (coef[lo + 1].z - coef[lo].z) / h) + ((pos[lo + 1].z - pos[lo].z) / h - h * (2.0f * coef[lo].z + coef[lo + 1].z)));
    return ret;
}

float fn_1_11750(s32 time, s32 max)
{
    return (float)time / max;
}

float fn_1_117A8(s32 time, s32 max)
{
    return 1.0 - cos(M_PI * (0.5f * time) / max);
}

float fn_1_11858(s32 time, s32 max)
{
    return sin(M_PI * (0.5f * time) / max);
}

float fn_1_118F8(s32 time, s32 max)
{
    return 1.0 - 0.5 * (1.0 + cos(M_PI * time / max));
}

HuVecF fn_1_119B8(float t, HuVecF *a, HuVecF *b)
{
    HuVecF ret;

    ret.x = a->x + t * (b->x - a->x);
    ret.y = a->y + t * (b->y - a->y);
    ret.z = a->z + t * (b->z - a->z);
    return ret;
}

void fn_1_11A30(M786_WORK *work)
{
    HuVecF pos;

    fontcolor = 3;
    if (HuPadTrigL[0] == 0 && HuPadTrigR[0] == 0) {
        work->cam.rot.x -= HuPadSubStkY[0] / 44.0f;
        work->cam.rot.y += HuPadSubStkX[0] / 44.0f;
        print8(16, 60, 1.5f, "RotX (L-stk) : %.1f", work->cam.rot.x);
        print8(16, 75, 1.5f, "RotY (L-stk) : %.1f", work->cam.rot.y);
    }
    else if (HuPadTrigL[0] != 0) {
        work->cam.center.x += HuPadSubStkX[0] / 44.0f;
        work->cam.center.z -= HuPadSubStkY[0] / 44.0f;
        if (HuPadBtn[0] & PAD_BUTTON_Y) {
            work->cam.center.y += 1.0f;
        }
        if (HuPadBtn[0] & PAD_BUTTON_X) {
            work->cam.center.y -= 1.0f;
        }
        print8(16, 60, 1.5f, "PosX (L-trg+L-stkLR) : %.1f", work->cam.center.x);
        print8(16, 75, 1.5f, "PosZ (L-trg+L-stkUD) : %.1f", work->cam.center.z);
        print8(16, 90, 1.5f, "PosY (L-trg+Y/X-btn) : %.1f", work->cam.center.y);
    }
    else {
        work->cam.zoom -= 10.0 * (HuPadSubStkY[0] / 44.0f);
    }
    omCameraViewSetMulti(HU3D_CAM0, &work->cam);
    print8(16, 105, 1.5f, "Zoom (C-stk) : %.1f", work->cam.zoom);
    pos.x = work->cam.center.x + work->cam.zoom * (sin(M_PI * work->cam.rot.y / 180.0) * cos(M_PI * work->cam.rot.x / 180.0));
    pos.y = work->cam.center.y + work->cam.zoom * -sin(M_PI * work->cam.rot.x / 180.0);
    pos.z = work->cam.center.z + work->cam.zoom * (cos(M_PI * work->cam.rot.y / 180.0) * cos(M_PI * work->cam.rot.x / 180.0));
    fontcolor = 15;
    print8(16, 140, 1.5f, "CamPosX : %.1f", pos.x);
    print8(16, 155, 1.5f, "CamPosY : %.1f", pos.y);
    print8(16, 170, 1.5f, "CamPosZ : %.1f", pos.z);
    pos.z -= 100.0f;
}

s32 fn_1_11F80(s32 seNo, s16 mdlId, s16 camNo)
{
    HuVecF pos;
    HuVecF pos2d;
    float scale;
    float x;
    s32 seId;
    s32 panMin = 48;
    s32 pan;
    s32 panMax = 80;

    scale = 576.0f / (panMax - panMin);
    pos = Hu3DData[mdlId].pos;
    Hu3D3Dto2D(&pos, camNo, &pos2d);
    if (pos2d.x < 0.0f || pos2d.x > 576.0f) {
        return -1;
    }
    if (pos2d.y < 0.0f || pos2d.y > 480.0f) {
        return -1;
    }
    x = pos2d.x;
    pan = panMin + (s32)(x / scale);
    seId = HuAudFXPlay(seNo);
    HuAudFXPanning(seId, pan);
    return seId;
}

s32 fn_1_12110(s32 seNo, s16 mdlId, s16 camNo)
{
    HuVecF pos;
    HuVecF pos2d;
    float z;
    float scale;
    float x;
    s32 panMin = 48;
    s32 seId;
    s32 volMin;
    s32 pan;
    s32 vol;
    s32 panMax = 80;
    s32 volMax;

    scale = 576.0f / (panMax - panMin);
    pos = Hu3DData[mdlId].pos;
    Hu3D3Dto2D(&pos, camNo, &pos2d);
    if (pos2d.x < 0.0f || pos2d.x > 576.0f) {
        return -1;
    }
    if (pos2d.y < 0.0f || pos2d.y > 480.0f) {
        return -1;
    }
    x = pos2d.x;
    pan = panMin + (s32)(x / scale);
    seId = HuAudFXPlay(seNo);
    HuAudFXPanning(seId, pan);
    volMin = 104;
    volMax = 127;
    scale = 1200.0f / (volMax - volMin);
    z = 400.0f + pos.z;
    if (z < 0.0f) {
        z = 0.0f;
    }
    else if (z > 1200.0f) {
        z = 1200.0f;
    }
    vol = volMin + (s32)(z / scale);
    HuAudFXVolSet(seId, vol);
    return seId;
}



void fn_1_12358(s32 seId, s16 mdlId, s16 camNo)
{
    HuVecF pos;
    HuVecF pos2d;
    float z;
    float scale;
    float x;
    s32 panMin = 48;
    s32 volMin;
    s32 pan;
    s32 vol;
    s32 panMax = 80;
    s32 volMax;

    scale = 576.0f / (panMax - panMin);
    pos = Hu3DData[mdlId].pos;
    Hu3D3Dto2D(&pos, camNo, &pos2d);
    if (pos2d.x < 0.0f || pos2d.x > 576.0f) {
        return;
    }
    if (pos2d.y < 0.0f || pos2d.y > 480.0f) {
        return;
    }
    x = pos2d.x;
    pan = panMin + (s32)(x / scale);
    HuAudFXPanning(seId, pan);
    volMin = 104;
    volMax = 127;
    scale = 1400.0f / (volMax - volMin);
    z = 700.0f + pos.z;
    if (z < 0.0f) {
        z = 0.0f;
    }
    else if (z > 1400.0f) {
        z = 1400.0f;
    }
    vol = volMin + (s32)(z / scale);
    HuAudFXVolSet(seId, vol);
}

void fn_1_12588(M786_WORK *work)
{
    HuVecF pos;
    HuVecF pos2d;
    float z;
    float panScale;
    float volScale;
    float x;
    s32 pan;
    s32 panMin = 48;
    s32 volMin;
    s32 vol;
    s32 panMax = 80;
    s32 volMax;

    panScale = 576.0f / (panMax - panMin);
    volMin = 104;
    volMax = 127;
    pos = Hu3DData[work->player.mdlId].pos;
    Hu3D3Dto2D(&pos, HU3D_CAM0, &pos2d);
    pos2d.x = (pos2d.x < 0.0f) ? 0.0f : pos2d.x;
    pos2d.x = (pos2d.x > 576.0f) ? 576.0f : pos2d.x;
    if (MgSeqModeGet() >= 5) {
        pos2d.y = (pos2d.y < 0.0f) ? 0.0f : pos2d.y;
        pos2d.y = (pos2d.y > 480.0f) ? 480.0f : pos2d.y;
    }
    else if (pos2d.y < 0.0f || pos2d.y > 480.0f) {
        CharModelVoiceVolSet(work->player.charNo, 0);
        return;
    }
    x = pos2d.x;
    pan = panMin + (s32)(x / panScale);
    CharModelVoicePanSet(work->player.charNo, pan);
    if (MgSeqModeGet() >= 5) {
        z = 550.0f + pos.z;
        if (z < 0.0f) {
            z = 0.0f;
        }
        else if (z > 1100.0f) {
            z = 1100.0f;
        }
        volScale = 1100.0f / (volMax - volMin);
    }
    else {
        volScale = 480.0f / (volMax - volMin);
        z = pos2d.y;
    }
    vol = volMin + (s32)(z / volScale);
    CharModelVoiceVolSet(work->player.charNo, vol);
}
