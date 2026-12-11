#include "REL/m715dll.h"

s32 lbl_1_bss_0;
M715_WORK lbl_1_bss_4;

void fn_1_F4(s16 mode, s16 frameNo);
void fn_1_164(s16 mode, s16 frameNo);
void fn_1_574(s16 mode, s16 frameNo);
void fn_1_5E8(s16 mode, s16 frameNo);
void fn_1_648(s16 mode, s16 frameNo);
void fn_1_6D8(s16 mode, s16 frameNo);
void fn_1_AB0(s16 mode, s16 frameNo);
void fn_1_AFC(s16 mode, s16 frameNo);
void fn_1_B30(s16 mode, s16 frameNo);

MGSEQ_PARAM lbl_1_data_0 = { 0, 2, fn_1_F4, fn_1_164, fn_1_574, fn_1_5E8, fn_1_648, fn_1_6D8, fn_1_AB0, fn_1_AFC, fn_1_B30 };

void ObjectSetup(void)
{
    OMOBJMAN *objman = omInitObjMan(10, 0x2000);
    lbl_1_bss_4.objman = objman;
    omGameSysInit(objman);
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_F4(s16 mode, s16 frameNo)
{
    M715_WORK *work = &lbl_1_bss_4;

    fn_1_B7C(work);
    fn_1_15E4(work);
    fn_1_119C(work);
    fn_1_474C(work);
    fn_1_1744(work);
    fn_1_13F4(work);
    lbl_1_bss_0 = -1;
    MgSeqModeNext();
}

void fn_1_164(s16 mode, s16 frameNo)
{
    M715_WORK *work = &lbl_1_bss_4;
    M715_SEQ *seq = &work->seq;
    M715_GAME *game = &work->game;
    s32 i;

    if (frameNo == 0) {
        seq->state = 0;
        seq->timer = 30;
    }
    switch (seq->state) {
        case 0:
            if (seq->timer != 0) {
                seq->timer--;
            }
            else {
                MgSeqModeChangeOff();
                fn_1_53C4(work, game->player);
                seq->state++;
            }
            break;
        case 1:
            if (game->player->state == 6) {
                game->player->state = 2;
                fn_1_5508(work, 1);
                seq->timer = 0;
                seq->state++;
            }
            break;
        case 2:
            seq->timer++;
            if (seq->timer == 25) {
                fn_1_3D98(work, 4);
                Hu3DModelAttrReset(game->mdlId, HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrReset(game->lampMdlId[0], HU3D_MOTATTR_PAUSE);
                HuAudFXPlay(0x576);
            }
            else if (seq->timer == 35) {
            }
            else if (seq->timer == 45) {
            }
            else if (seq->timer == 75) {
                fn_1_35BC(work, game->host);
            }
            else if (seq->timer == 125) {
                fn_1_56C0(work, game->player);
                seq->state++;
            }
            break;
        case 3:
            if (game->player->state == 6) {
                for (i = 0; i < 4; i++) {
                    fn_1_4AE4(work, &work->player[i]);
                }
                fn_1_3EE8(work);
                seq->state++;
                seq->timer = 0;
            }
            break;
        case 4: {
            HuVecF camPos;
            HuVecF posA;
            HuVecF posB;
            HuVecF camTarget;
            HuVecF targetA;
            HuVecF targetB;
            float t;

            {
                HuVecF tmp = { 0.0f, 600.0f, 1600.0f };
                HuVecF *tmpP = &tmp;
                posA = *tmpP;
            }
            {
                HuVecF tmp = { 0.0f, 350.0f, 0.0f };
                HuVecF *tmpP = &tmp;
                targetA = *tmpP;
            }
            {
                HuVecF tmp = { -150.0f, 260.0f, 760.0f };
                HuVecF *tmpP = &tmp;
                posB = *tmpP;
            }
            {
                HuVecF tmp = { -150.0f, 140.0f, 0.0f };
                HuVecF *tmpP = &tmp;
                targetB = *tmpP;
            }
            t = fn_1_6AFC(seq->timer, 45);
            camPos = fn_1_6BBC(t, &posB, &posA);
            camTarget = fn_1_6BBC(t, &targetB, &targetA);
            fn_1_FB8(work, &camPos, &camTarget);
            seq->timer++;
            if (seq->timer > 45) {
                seq->state++;
            }
            break;
        }
        case 5:
            for (i = 0; i < 4; i++) {
                if (work->player[i].state != 0 && work->player[i].state != 6) {
                    break;
                }
            }
            if (i == 4) {
                MgSeqModeChangeOn();
                MgSeqModeNext();
            }
            break;
    }
    fn_1_598C(work);
    fn_1_2898(work);
    fn_1_7530(work);
}

void fn_1_574(s16 mode, s16 frameNo)
{
    M715_WORK *work = &lbl_1_bss_4;
    M715_SEQ *seq = &work->seq;

    if (lbl_1_bss_0 == -1) {
        lbl_1_bss_0 = HuAudBGMPlay(0x35);
    }
    fn_1_598C(work);
    fn_1_2898(work);
    fn_1_7530(work);
}

void fn_1_5E8(s16 mode, s16 frameNo)
{
    M715_WORK *work = &lbl_1_bss_4;

    if (frameNo == 0) {
        fn_1_1A2C(work, &work->game);
    }
    fn_1_598C(work);
    fn_1_2898(work);
    fn_1_7530(work);
}

void fn_1_648(s16 mode, s16 frameNo)
{
    M715_WORK *work = &lbl_1_bss_4;
    M715_GAME *game = &work->game;
    M715_SEQ *seq = &work->seq;

    if (lbl_1_bss_0 != -1) {
        HuAudSStreamFadeOut(lbl_1_bss_0, 1000);
        lbl_1_bss_0 = -1;
    }
    fn_1_598C(work);
    fn_1_2898(work);
    MgSeqModeNext();
    fn_1_7530(work);
}

void fn_1_6D8(s16 mode, s16 frameNo)
{
    M715_WORK *work = &lbl_1_bss_4;
    M715_SEQ *seq = &work->seq;
    M715_PLAYER *player;
    s32 i;
    s32 winNo;

    if (frameNo == 0) {
        seq->state = 0;
        seq->timer = 120;
        MgSeqModeChangeOff();
    }
    player = fn_1_5374(work, 3);
    switch (seq->state) {
        case 0:
            seq->timer--;
            if (seq->timer == 90) {
                for (i = 0; i < 5; i++) {
                    fn_1_3D98(work, i);
                }
            }
            else if (seq->timer == 30) {
                CharMotionShiftSet(player->charNo, player->mot[1], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                player->rotY = fn_1_5FD8(player->rotY);
            }
            else if (seq->timer < 30) {
                Hu3DModelRotSet(player->mdlId, 0.0f, player->rotY * fn_1_6954(seq->timer, 30), 0.0f);
                if (seq->timer == 0) {
                    CharMotionShiftSet(player->charNo, player->mot[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                    seq->timer = 60;
                    seq->state++;
                }
            }
            break;
        case 1: {
            HuVecF camPos;
            HuVecF posB;
            HuVecF posA;
            HuVecF camTarget;
            HuVecF targetB;
            HuVecF targetA;
            float t;

            seq->timer--;
            {
                HuVecF tmp = { 0.0f, 600.0f, 1600.0f };
                HuVecF *tmpP = &tmp;
                posA = *tmpP;
            }
            {
                HuVecF tmp = { 0.0f, 350.0f, 0.0f };
                HuVecF *tmpP = &tmp;
                targetA = *tmpP;
            }
            {
                HuVecF tmp = { 505.0f, 279.0f, 725.0f };
                HuVecF *tmpP = &tmp;
                posB = *tmpP;
            }
            {
                HuVecF tmp = { 505.0f, 160.0f, 90.0f };
                HuVecF *tmpP = &tmp;
                targetB = *tmpP;
            }
            t = fn_1_6AFC(60 - seq->timer, 60);
            camPos = fn_1_6BBC(t, &posA, &posB);
            camTarget = fn_1_6BBC(t, &targetA, &targetB);
            fn_1_FB8(work, &camPos, &camTarget);
            if (seq->timer == 0) {
                player = fn_1_5374(work, 3);
                CharMotionShiftSet(player->charNo, player->mot[8], 0.0f, 8.0f, 0);
                MgSeqWinSet(player->charNo, -1, -1, -1);
                winNo = player->playerNo;
                if (!_CheckFlag(FLAG_MG_CIRCUIT)) {
                    GwPlayer[winNo].unk32 = 10;
                }
                MgSeqModeChangeOn();
                MgSeqModeNext();
            }
            break;
        }
    }
    fn_1_598C(work);
    fn_1_2898(work);
    fn_1_7530(work);
}

void fn_1_AB0(s16 mode, s16 frameNo)
{
    M715_WORK *work = &lbl_1_bss_4;
    M715_SEQ *seq = &work->seq;

    fn_1_598C(work);
    fn_1_2898(work);
    fn_1_7530(work);
}

void fn_1_AFC(s16 mode, s16 frameNo)
{
    M715_WORK *work = &lbl_1_bss_4;

    fn_1_2898(work);
}

void fn_1_B30(s16 mode, s16 frameNo)
{
    M715_WORK *work = &lbl_1_bss_4;

    HuAudAllStop();
    Hu3DModelAllKill();
    Hu3DLightAllKill();
    fn_1_15AC(work);
    omOvlReturnEx(1, 1);
}

void fn_1_B7C(M715_WORK *work)
{
    HuVecF shadowPos;
    HuVecF shadowTarget;
    HuVecF shadowUp;
    HuVecF dir;
    HuVecF xAxis = { -1.0f, 0.0f, 0.0f };
    HuVecF yAxis = { 0.0f, 1.0f, 0.0f };
    HuVecF camPos;
    HuVecF camTarget;
    OMOBJ *obj;

    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 45.0f, 20.0f, 30000.0f, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(HU3D_CAM0, 0, 0, 640, 480);
    obj = omAddObjEx(work->objman, 0x7FDA, 0, 0, -1, omOutViewMulti);
    omOutViewMultiCntSet(obj, 1);
    {
        HuVecF tmp = { -150.0f, 260.0f, 760.0f };
        HuVecF *tmpP = &tmp;
        camPos = *tmpP;
    }
    {
        HuVecF tmp = { -150.0f, 140.0f, 0.0f };
        HuVecF *tmpP = &tmp;
        camTarget = *tmpP;
    }
    PSVECSubtract(&camPos, &camTarget, &dir);
    work->camView.zoom = PSVECMag(&dir);
    PSVECNormalize(&dir, &dir);
    work->camView.center = camTarget;
    work->camView.rot.x = 180.0f * acosf(PSVECDotProduct(&yAxis, &dir)) / M_PI - 90.0;
    work->camView.rot.y = 180.0f * acosf(PSVECDotProduct(&xAxis, &dir)) / M_PI - 90.0;
    work->camView.rot.z = 0.0f;
    omCameraViewSetMulti(HU3D_CAM0, &work->camView);
    Hu3DShadowMultiCreate(15.0f, 4000.0f, 5000.0f, HU3D_CAM0);
    Hu3DShadowMultiTPLvlSet(0.3f, HU3D_CAM0);
    {
        HuVecF tmp = { 0.0f, 4900.0f, 1.0f };
        HuVecF *tmpP = &tmp;
        shadowPos = *tmpP;
    }
    {
        HuVecF tmp = { 0.0f, 1.0f, 0.0f };
        HuVecF *tmpP = &tmp;
        shadowUp = *tmpP;
    }
    {
        HuVecF tmp = { 0.0f, 0.0f, 0.0f };
        HuVecF *tmpP = &tmp;
        shadowTarget = *tmpP;
    }
    Hu3DShadowMultiPosSet(&shadowPos, &shadowUp, &shadowTarget, HU3D_CAM0);
    Hu3DShadowMultiSizeSet(480, HU3D_CAM0);
}

void fn_1_FB8(M715_WORK *work, HuVecF *pos, HuVecF *target)
{
    HuVecF dir;
    HuVecF xAxis = { -1.0f, 0.0f, 0.0f };
    HuVecF yAxis = { 0.0f, 1.0f, 0.0f };

    PSVECSubtract(pos, target, &dir);
    work->camView.zoom = PSVECMag(&dir);
    PSVECNormalize(&dir, &dir);
    work->camView.center = *target;
    work->camView.rot.x = 180.0f * acosf(PSVECDotProduct(&yAxis, &dir)) / M_PI - 90.0;
    work->camView.rot.y = 180.0f * acosf(PSVECDotProduct(&xAxis, &dir)) / M_PI - 90.0;
    work->camView.rot.z = 0.0f;
    omCameraViewSetMulti(HU3D_CAM0, &work->camView);
}

void fn_1_119C(M715_WORK *work)
{
    {
        HuVecF tmp = { 1000.0f, 3200.0f, 4000.0f };
        HuVecF *tmpP = &tmp;
        work->lightPos = *tmpP;
    }
    {
        HuVecF tmp = { -1.0f, -3.2f, -4.0f };
        HuVecF *tmpP = &tmp;
        work->lightDir = *tmpP;
    }
    {
        GXColor tmp = { 255, 255, 255, 0 };
        GXColor *tmpP = &tmp;
        work->lightCol = *tmpP;
    }
    PSVECNormalize(&work->lightDir, &work->lightDir);
    work->lightId = Hu3DGLightCreateV(&work->lightPos, &work->lightDir, &work->lightCol);
    Hu3DGLightStaticSet(work->lightId, TRUE);
}

void fn_1_12CC(HUMC_RESPONSE *resp)
{
    s32 result;
    M715_WORK *work = &lbl_1_bss_4;

    result = 0;
    OSReport("Callback\n ");
    if (resp->result != 0 || resp->nbrWords == 0) {
        result = 0;
    }
    else if (resp->conf < 1000) {
        result = 0;
    }
    else {
        switch (resp->itemP[0]) {
            case 0:
                result = 1;
                break;
            case 1:
                result = 2;
                break;
            default:
                result = 1;
                break;
        }
    }
    if (work->micType == 2) {
        switch (result) {
            case 1:
                fn_1_5508(work, 1);
                break;
            case 2:
                fn_1_5508(work, 0);
                break;
        }
    }
    else {
        fn_1_5508(work, (result == 2) ? 0 : 1);
    }
}

void fn_1_13F4(M715_WORK *work)
{
    HuMCInit(0);
    work->micType = HuMCMicGet();
    HuMCConfThresholdSet(0);
    work->ctxId = HuMCContextCreate("/mic/ctx/m715_words");
    work->listenOn = 0;
}

void fn_1_144C(M715_WORK *work, M715_PLAYER *player)
{
    if (player->com->type == 0) {
        HuMCListenerKill();
        HuMCSessionSet(player->padNo);
        HuMCListenerCreate(work->ctxId, fn_1_12CC, player->padNo);
        if (work->micType == 2) {
            HuMCSelWinCreate(-10001.0f, -10002.0f);
            HuMCSelWinItemSet(0x2D0000, 1, player->padNo);
        }
        work->listenOn = 1;
    }
}

void fn_1_14FC(M715_WORK *work, M715_PLAYER *player)
{
    if (player->com->type == 0) {
        if (work->micType == 2) {
            HuMCSelWinItemSet(0x2D0000, 2, player->padNo);
        }
        work->listenOn = 1;
    }
}

void fn_1_1568(M715_WORK *work)
{
    if (work->listenOn == 1) {
        HuMCResponseGet();
        HuMCListenerKill();
        work->listenOn = 0;
    }
}

void fn_1_15AC(M715_WORK *work)
{
    HuMCSessionClose();
    HuMCContextKill(work->ctxId);
    HuMCClose();
}

s32 lbl_1_data_48[17] = { 0x5E0000, 0x5E0001, 0x5E0002, 0x5E0003, 0x5E0004, 0x5E0005, 0x5E0006, 0x5E0007, 0x5E0008, 0x5E0009, 0x5E000A, 0x5E000B, 0x5E000C, 0x5E000D, 0x5E000E, 0x5E000F, 0x5E0010 };

void fn_1_15E4(M715_WORK *work)
{
    s32 i;
    s16 mdlId;

    for (i = 0; i < 17; i++) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_48[i], HU_MEMNUM_OVL, HEAP_MODEL));
        work->mdlId[i] = mdlId;
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
        Hu3DModelCameraSet(mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    }
    mdlId = work->mdlId[0];
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    mdlId = work->mdlId[1];
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowMapSet(mdlId);
}

float lbl_1_data_8C[12] = { 30.0f, 30.0f, 80.0f, 30.0f, 30.0f, 80.0f, 80.0f, 0.0f, 15.0f, 0.0f, 30.0f, 35.0f };

void fn_1_1744(M715_WORK *work)
{
    M715_GAME *game = &work->game;
    M715_HOST *host = &work->host;
    s32 i;
    s16 mdlId;
    float time;
    u8 open;

    game->lampNo = 0;
    for (i = 0; i < 6; i++) {
        if (i == 0) {
            mdlId = work->mdlId[4];
            game->lampMdlId[i] = mdlId;
        }
        else {
            mdlId = Hu3DModelLink(work->mdlId[4]);
            game->lampMdlId[i] = mdlId;
        }
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionSpeedSet(mdlId, 2.0f);
    }
    game->posY = lbl_1_data_8C[work->player[3].charNo];
    mdlId = game->mdlId = work->mdlId[5];
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelPosSet(mdlId, 0.0f, game->posY, 0.0f);
    for (i = 0; i < 5; i++) {
        mdlId = game->boxMdlId[i] = work->mdlId[i + 6];
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(mdlId, (i == 4) ? 0.0f : 24.0f);
        game->boxOpen[i] = (i == 4) ? TRUE : FALSE;
    }
    for (i = 0; i < 2; i++) {
        mdlId = game->skyMdlId[i] = work->mdlId[i + 11];
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 13000.0f);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    }
    game->player = fn_1_5374(work, 0);
    game->host = host;
    fn_1_346C(work, game->host);
    fn_1_3F60(work, game);
    game->timer = MgTimerCreate(0);
    game->mode = 0;
    game->state = 0;
    game->lampOn = 0;
    game->round = 0;
}

void fn_1_1A2C(M715_WORK *work, M715_GAME *game)
{
    game->player = fn_1_5374(work, 0);
    fn_1_3CD0(work);
    MgTimerParamSet(game->timer, 900, 0, 0);
    MgTimerModeOnSet(game->timer, TRUE);
    game->mode = 2;
    game->state = 0;
}

void fn_1_1AA8(M715_WORK *work, M715_GAME *game)
{
    switch (game->state) {
        case 0:
            if (game->player->state == 6) {
                game->state++;
            }
            break;
        case 1:
            fn_1_1B1C(work, game);
            break;
    }
}

void fn_1_1B1C(M715_WORK *work, M715_GAME *game)
{
    fn_1_543C(work, game->player);
    game->mode = 3;
    game->state = 0;
}

void fn_1_1B64(M715_WORK *work, M715_GAME *game)
{
    if (MgTimerDoneCheck(game->timer) == TRUE) {
        fn_1_1568(work);
        if (game->player->answerNum == 0) {
            fn_1_1E38(work, game);
        }
        else {
            game->state = 2;
        }
    }
    if (game->host->state == 3) {
        MgTimerModeOffSet(game->timer);
        MgTimerRecordDispOff(game->timer);
        fn_1_21A8(work, game);
    }
    else {
        switch (game->state) {
            case 0:
                if (game->player->state == 3) {
                    game->lampOn = 1;
                    game->lampTime = 0;
                    if (game->player->answerNum == 5) {
                        MgTimerModeOffSet(game->timer);
                        MgTimerRecordDispOff(game->timer);
                        fn_1_1568(work);
                    }
                    game->state++;
                }
                else if (game->player->answer == 0) {
                    fn_1_1568(work);
                    MgTimerModeOffSet(game->timer);
                    MgTimerRecordDispOff(game->timer);
                    game->state = 2;
                }
                break;
            case 1:
                if (game->player->state == 6) {
                    if (game->player->answerNum == 5) {
                        game->state = 2;
                    }
                    else {
                        fn_1_543C(work, game->player);
                        game->state = 0;
                    }
                }
                break;
            case 2:
                if (game->lampOn == 0 && game->host->state == 0) {
                    fn_1_1F94(work, game);
                }
                break;
        }
    }
}

void fn_1_1D64(M715_WORK *work, M715_GAME *game)
{
    if (game->lampOn) {
        game->lampTime++;
        if (game->lampTime == 25) {
            Hu3DModelAttrReset(game->mdlId, HU3D_MOTATTR_PAUSE);
            Hu3DMotionTimeSet(game->mdlId, 0.0f);
            fn_1_3E5C(work);
            fn_1_3D98(work, game->player->answerNum - 1);
            HuAudFXPlay(0x576);
        }
        else if (game->lampTime == 35) {
        }
        else if (game->lampTime == 45) {
            fn_1_3584(work, game->host);
            game->lampOn = 0;
        }
    }
}

void fn_1_1E38(M715_WORK *work, M715_GAME *game)
{
    game->mode = 4;
    game->state = 0;
    game->wait = 30;
}

void fn_1_1E54(M715_WORK *work, M715_GAME *game)
{
    if (game->host->state == 3) {
        fn_1_21A8(work, game);
    }
    else {
        switch (game->state) {
            case 0:
                if (game->wait != 0) {
                    game->wait--;
                    if (game->wait == 0) {
                        game->state++;
                    }
                }
                break;
            case 1:
                fn_1_5508(work, 1);
                game->lampOn = 1;
                game->lampTime = 0;
                game->state++;
                break;
            case 2:
                if (game->player->state == 6) {
                    if (game->player->answerNum == 5) {
                        game->state = 3;
                    }
                    else {
                        game->state = 1;
                    }
                }
                break;
            case 3:
                if (game->lampOn == 0 && game->host->state == 0) {
                    fn_1_1F94(work, game);
                }
                break;
        }
    }
}

void fn_1_1F94(M715_WORK *work, M715_GAME *game)
{
    s32 i;

    game->mode = 5;
    game->round++;
    game->state = 0;
    fn_1_56C0(work, game->player);
    for (i = game->player->answerNum; i < 5; i++) {
        fn_1_3D98(work, i);
    }
}

void fn_1_201C(M715_WORK *work, M715_GAME *game)
{
    s32 i;

    switch (game->state) {
        case 0:
            if (game->player->state == 6 || game->player->state == 0) {
                for (i = 0; i < 4; i++) {
                    fn_1_4AE4(work, &work->player[i]);
                }
                fn_1_3EE8(work);
                game->state++;
            }
            break;
        case 1:
            for (i = 0; i < 4; i++) {
                if (work->player[i].state != 0 && work->player[i].state != 6) {
                    break;
                }
            }
            if (i == 4) {
                game->state++;
                game->wait = 1;
            }
            break;
        case 2:
            if (game->wait != 0) {
                game->wait--;
                if (game->wait == 0) {
                    fn_1_1A2C(work, game);
                }
            }
            break;
    }
}

void fn_1_21A8(M715_WORK *work, M715_GAME *game)
{
    s32 i;

    fn_1_1568(work);
    for (i = 0; i < 4; i++) {
        if (work->player[i].role != 3) {
            fn_1_5740(work, &work->player[i]);
        }
        else {
            fn_1_593C(work, &work->player[i]);
        }
    }
    game->lampOn = 0;
    game->mode = 6;
    game->state = 0;
}

void fn_1_226C(M715_WORK *work, M715_GAME *game)
{
    HuVecF camPos;
    HuVecF camTarget;
    float ofsX[4] = { 10.0f, 10.0f, -10.0f, -10.0f };
    float ofsY[4] = { 10.0f, -10.0f, 10.0f, -10.0f };

    switch (game->state) {
        case 0:
            MgSeqModeNext();
            game->camTime = 10;
            game->state++;
            break;
        case 1:
            game->wait = 3;
            {
                HuVecF tmp = { 0.0f, 600.0f, 1600.0f };
                HuVecF *tmpP = &tmp;
                camPos = *tmpP;
            }
            {
                HuVecF tmp = { 0.0f, 350.0f, 0.0f };
                HuVecF *tmpP = &tmp;
                camTarget = *tmpP;
            }
            camPos.x += ofsX[game->camTime % 4];
            camTarget.x += ofsX[game->camTime % 4];
            camPos.y += ofsY[game->camTime % 4];
            camTarget.y += ofsY[game->camTime % 4];
            fn_1_FB8(work, &camPos, &camTarget);
            game->state++;
            break;
        case 2:
            game->wait--;
            if (game->wait == 0) {
                game->camTime--;
                if (game->camTime != 0) {
                    game->state = 1;
                }
                else {
                    {
                        HuVecF tmp = { 0.0f, 600.0f, 1600.0f };
                        HuVecF *tmpP = &tmp;
                        camPos = *tmpP;
                    }
                    {
                        HuVecF tmp = { 0.0f, 350.0f, 0.0f };
                        HuVecF *tmpP = &tmp;
                        camTarget = *tmpP;
                    }
                    fn_1_FB8(work, &camPos, &camTarget);
                    game->state = 3;
                }
            }
            break;
        case 3:
            break;
    }
}

static inline void fn_1_226C_inl(M715_WORK *work, M715_GAME *game)
{
    HuVecF camPos;
    HuVecF camTarget;
    float ofsX[4] = { 10.0f, 10.0f, -10.0f, -10.0f };
    float ofsY[4] = { 10.0f, -10.0f, 10.0f, -10.0f };
    HuVecF *tmpP4;
    HuVecF *tmpP3;
    HuVecF *tmpP2;
    HuVecF *tmpP1;

    switch (game->state) {
        case 0:
            MgSeqModeNext();
            game->camTime = 10;
            game->state++;
            break;
        case 1:
            game->wait = 3;
            {
                HuVecF tmp = { 0.0f, 600.0f, 1600.0f };
                tmpP1 = &tmp;
                camPos = *tmpP1;
            }
            {
                HuVecF tmp = { 0.0f, 350.0f, 0.0f };
                tmpP2 = &tmp;
                camTarget = *tmpP2;
            }
            camPos.x += ofsX[game->camTime % 4];
            camTarget.x += ofsX[game->camTime % 4];
            camPos.y += ofsY[game->camTime % 4];
            camTarget.y += ofsY[game->camTime % 4];
            fn_1_FB8(work, &camPos, &camTarget);
            game->state++;
            break;
        case 2:
            game->wait--;
            if (game->wait == 0) {
                game->camTime--;
                if (game->camTime != 0) {
                    game->state = 1;
                }
                else {
                    {
                        HuVecF tmp = { 0.0f, 600.0f, 1600.0f };
                        tmpP3 = &tmp;
                        camPos = *tmpP3;
                    }
                    {
                        HuVecF tmp = { 0.0f, 350.0f, 0.0f };
                        tmpP4 = &tmp;
                        camTarget = *tmpP4;
                    }
                    fn_1_FB8(work, &camPos, &camTarget);
                    game->state = 3;
                }
            }
            break;
        case 3:
            break;
    }
}

void fn_1_2898(M715_WORK *work)
{
    M715_GAME *game = &work->game;
    M715_HOST *host = game->host;
    HuVecF pos;
    HuVecF rot;

    switch (game->mode) {
        case 0:
            break;
        case 2:
            fn_1_1AA8(work, game);
            break;
        case 3:
            fn_1_1B64(work, game);
            break;
        case 4:
            fn_1_1E54(work, game);
            break;
        case 5:
            fn_1_201C(work, game);
            break;
        case 6:
            fn_1_226C_inl(work, game);
            break;
    }
    fn_1_1D64(work, game);
    fn_1_3870(work, host);
    if (game->moveTime != 0) {
        game->moveTime--;
        pos.y = game->oldPosY + (game->posY - game->oldPosY) * fn_1_6954(30 - game->moveTime, 30);
        Hu3DModelPosSet(game->mdlId, 0.0f, pos.y, 0.0f);
    }
    Hu3DModelRotGet(game->skyMdlId[0], &rot);
    Hu3DModelRotSet(game->skyMdlId[0], 0.0f, rot.y + 0.002, 0.0f);
    Hu3DModelRotGet(game->skyMdlId[1], &rot);
    Hu3DModelRotSet(game->skyMdlId[1], 0.0f, rot.y + 0.001, 0.0f);
    fn_1_45CC(work, game);
}

void fn_1_346C(M715_WORK *work, M715_HOST *host)
{
    s16 mdlId;

    mdlId = host->mdlId = work->mdlId[2];
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DMotionSpeedSet(mdlId, 0.02f);
    Hu3DModelPosSet(mdlId, -250.0f, 212.0f, -250.0f);
    mdlId = host->mdlId2 = work->mdlId[3];
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    host->state = 0;
    host->count = 0;
    host->maxCount = frandmod(14) + 17;
    host->wait[0] = host->wait[1] = 0;
    host->time = 0;
    host->swayTime = 0;
}

void fn_1_3584(M715_WORK *work, M715_HOST *host)
{
    host->state = 1;
    if (host->wait[0] == 0) {
        host->wait[0] = 30;
    }
    else if (host->wait[1] == 0) {
        host->wait[1] = 30;
    }
}

void fn_1_35BC(M715_WORK *work, M715_HOST *host)
{
    s16 mdlId;

    host->state = 2;
    mdlId = host->mdlId;
    Hu3DMotionSpeedSet(mdlId, 0.02f);
    Hu3DMotionStartEndSet(mdlId, host->count, 1.0f + host->count);
    Hu3DMotionTimeSet(mdlId, host->count);
    host->time = 0;
    mdlId = work->mdlId[0];
    Hu3DMotionSpeedSet(mdlId, 0.02f);
    Hu3DMotionStartEndSet(mdlId, host->count, 1.0f + host->count);
    Hu3DMotionTimeSet(mdlId, host->count);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    host->count++;
    HuAudFXPlay(0x577);
}

void fn_1_378C(M715_WORK *work, M715_HOST *host)
{
    s16 mdlId;

    host->state = 3;
    Hu3DModelAttrSet(host->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(host->mdlId2, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(host->mdlId2, HU3D_MOTATTR_PAUSE);
    Hu3DMotionTimeSet(host->mdlId2, 0.0f);
    mdlId = work->mdlId[0];
    Hu3DMotionStartEndSet(mdlId, 32.0f, 199.0f);
    Hu3DMotionTimeSet(mdlId, 32.0f);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    HuAudFXPlay(0x578);
}

void fn_1_3870(M715_WORK *work, M715_HOST *host)
{
    float t;
    s32 i;

    if (host->count < 16) {
        host->swayTime++;
        t = fn_1_6954(host->swayTime, 360);
        host->rotZ = 2.0 * sin(M_PI * (360.0f * t) / 180.0);
        Hu3DModelRotSet(host->mdlId, 0.0f, 0.0f, host->rotZ);
        if (host->swayTime == 360) {
            host->swayTime = 0;
        }
    }
    switch (host->state) {
        case 0:
            break;
        case 1:
            for (i = 0; i < 2; i++) {
                if (host->wait[i] != 0) {
                    host->wait[i]--;
                    if (host->wait[i] == 0) {
                        if (host->count == host->maxCount) {
                            fn_1_378C(work, host);
                        }
                        else {
                            fn_1_35BC(work, host);
                        }
                    }
                }
            }
            break;
        case 2:
            host->time++;
            t = fn_1_6A5C(host->time, 50);
            Hu3DMotionTimeSet(host->mdlId, host->count + t - 1.0f);
            if (host->time == 50) {
                host->state = 0;
            }
            break;
        case 3:
            if (Hu3DMotionEndCheck(host->mdlId2) == TRUE) {
                Hu3DModelAttrSet(host->mdlId2, HU3D_ATTR_DISPOFF);
                host->state == 0;
            }
            break;
    }
}

void fn_1_3CD0(M715_WORK *work)
{
    M715_GAME *game = &work->game;
    s32 i;
    s16 mdlId;

    for (i = 0; i < game->boxNo + 1; i++) {
        if (game->boxOpen[i] == FALSE) {
            mdlId = game->boxMdlId[i];
            Hu3DMotionStartEndSet(mdlId, 24.0f, 49.0f);
            Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
            Hu3DMotionTimeSet(mdlId, 24.0f);
            game->boxOpen[i] = TRUE;
        }
    }
}

void fn_1_3D98(M715_WORK *work, s16 boxNo)
{
    M715_GAME *game = &work->game;
    s16 mdlId;

    if (game->boxOpen[boxNo] == TRUE) {
        game->boxNo = boxNo;
        mdlId = game->boxMdlId[boxNo];
        Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DMotionStartEndSet(mdlId, 0.0f, 24.0f);
        Hu3DMotionTimeSet(mdlId, 0.0f);
        game->boxOpen[boxNo] = FALSE;
    }
}

void fn_1_3E5C(M715_WORK *work)
{
    M715_GAME *game = &work->game;

    Hu3DModelAttrReset(game->lampMdlId[game->lampNo], HU3D_MOTATTR_PAUSE);
    Hu3DMotionTimeSet(game->lampMdlId[game->lampNo], 0.0f);
    game->lampNo++;
    if (game->lampNo == 6) {
        game->lampNo = 0;
    }
}

void fn_1_3EE8(M715_WORK *work)
{
    M715_PLAYER *player = fn_1_5374(work, 0);

    work->game.moveTime = 30;
    work->game.oldPosY = work->game.posY;
    work->game.posY = lbl_1_data_8C[player->charNo];
}

void fn_1_3F60(M715_WORK *work, M715_GAME *game)
{
    HuVecF vel;
    M715_CLOUD *cloud;
    s32 i;
    s32 mdlNo;
    s32 x;
    s32 y;
    s32 z;

    {
        HuVecF tmp = { -0.0f, 2.0f, 0.0f };
        HuVecF *tmpP = &tmp;
        vel = *tmpP;
    }
    cloud = game->cloud;
    for (i = 0; i < 3; cloud++, i++) {
        mdlNo = frandmod(4);
        cloud->mdlId = Hu3DModelLink(work->mdlId[mdlNo + 13]);
        x = frandmod(2400) - 1200;
        y = frandmod(1800) - 400;
        z = -1200;
        cloud->pos.x = x;
        cloud->pos.y = y;
        cloud->pos.z = z;
        cloud->vel = vel;
        cloud->vel.x -= 0.05 * frandmod(5);
        cloud->vel.y += 0.1f * frandmod(5) - 0.2f;
        cloud->time = frandmod(240);
        Hu3DModelPosSetV(cloud->mdlId, &cloud->pos);
        Hu3DModelAttrReset(cloud->mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(cloud->mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrSet(cloud->mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(cloud->mdlId, frandmod(100));
    }
    for (i = 0; i < 3; cloud++, i++) {
        mdlNo = frandmod(4);
        cloud->mdlId = Hu3DModelLink(work->mdlId[mdlNo + 13]);
        x = frandmod(3000) - 1500;
        y = frandmod(1800) - 400;
        z = -1700;
        cloud->pos.x = x;
        cloud->pos.y = y;
        cloud->pos.z = z;
        cloud->vel = vel;
        cloud->vel.x -= 0.05 * frandmod(5);
        cloud->vel.y += 0.1f * frandmod(5) - 0.2f;
        cloud->time = frandmod(240);
        Hu3DModelPosSetV(cloud->mdlId, &cloud->pos);
        Hu3DModelAttrReset(cloud->mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(cloud->mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrSet(cloud->mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(cloud->mdlId, frandmod(100));
    }
    for (i = 0; i < 3; cloud++, i++) {
        mdlNo = frandmod(4);
        cloud->mdlId = Hu3DModelLink(work->mdlId[mdlNo + 13]);
        x = frandmod(3400) - 1700;
        y = frandmod(1800) - 400;
        z = -2200;
        cloud->pos.x = x;
        cloud->pos.y = y;
        cloud->pos.z = z;
        cloud->vel = vel;
        cloud->vel.x -= 0.05 * frandmod(5);
        cloud->vel.y += 0.1f * frandmod(5) - 0.2f;
        cloud->time = frandmod(240);
        Hu3DModelPosSetV(cloud->mdlId, &cloud->pos);
        Hu3DModelAttrReset(cloud->mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(cloud->mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrSet(cloud->mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(cloud->mdlId, frandmod(100));
    }
}

void fn_1_45CC(M715_WORK *work, M715_GAME *game)
{
    Mtx mtx;
    HuVecF vel;
    M715_CLOUD *cloud;
    float angle;
    s32 i;

    for (i = 0; i < 9; i++) {
        cloud = &game->cloud[i];
        angle = 3.0 * sin(M_PI * (360.0f * fn_1_6954(cloud->time, 240)) / 180.0);
        PSMTXRotRad(mtx, 'Z', MTXDegToRad(angle));
        PSMTXMultVec(mtx, &cloud->vel, &vel);
        PSVECAdd(&cloud->pos, &vel, &cloud->pos);
        Hu3DModelPosSetV(cloud->mdlId, &cloud->pos);
        if (cloud->pos.y > 1200.0f) {
            cloud->pos.y -= 1600.0f;
            if (cloud->pos.x < -1700.0f) {
                cloud->pos.x += 3400.0f;
            }
        }
        cloud->time++;
        if (cloud->time > 240) {
            cloud->time = 0;
        }
    }
}

s32 lbl_1_data_D8[12] = { 0xB00000, 0xB00001, 0xB00002, 0xAA00AB, 0xAA00AC, 0xAA00AD, 0xB00018, 0xAA0054, 0xB00006, 0xB0001C, 0xAA003C, 0xB0001B };

HuVecF lbl_1_data_108[10] = {
    { -47.0f, 80.0f, 122.0f },
    { -5.0f, 75.0f, 120.0f },
    { 130.0f, 0.0f, 320.0f },
    { 500.0f, 0.0f, 160.0f },
    { 640.0f, 0.0f, -120.0f },
    { 470.0f, 0.0f, -400.0f },
    { 180.0f, 75.0f, -350.0f },
    { 180.0f, 75.0f, -180.0f },
    { 90.0f, 75.0f, 0.0f },
    { 520.0f, 0.0f, 180.0f },
};

void fn_1_474C(M715_WORK *work)
{
    HuVecF center = { -250.0f, 0.0f, -250.0f };
    s32 posNo[4] = { 8, 7, 3, 0 };
    HuVecF dir;
    s16 role[4] = { 1, 2, 3, 0 };
    M715_PLAYER *player;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        player = &work->player[i];
        player->playerNo = i;
        player->charNo = GwPlayerConf[i].charNo;
        player->padNo = GwPlayerConf[i].padNo;
        player->com = &work->com[i];
        player->com->type = GwPlayerConf[i].type;
        player->com->comDif = GwPlayerConf[i].comDif;
        player->com->player = player;
        player->role = role[i];
        player->state = 0;
        player->subState = 0;
        player->timer = frandmod(90);
        if (player->charNo != 8) {
            player->mdlId = CharModelCreate(player->charNo, 2);
        }
        else {
            player->mdlId = CharModelCreate(player->charNo, 1);
        }
        for (j = 0; j < 12; j++) {
            work->mot[i][j] = CharMotionCreate(player->charNo, lbl_1_data_D8[j]);
        }
        CharMotionDataClose(player->charNo);
        player->mot = work->mot[i];
        CharMotionSet(player->charNo, player->mot[0]);
        CharModelAttrReset(player->charNo, HU3D_ATTR_DISPOFF);
        CharModelAttrReset(player->charNo, HU3D_MOTATTR_PAUSE);
        CharModelAttrSet(player->charNo, HU3D_MOTATTR_LOOP);
        Hu3DModelPosSetV(player->mdlId, &lbl_1_data_108[posNo[i]]);
        Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
        PSVECSubtract(&lbl_1_data_108[posNo[i]], &center, &dir);
        if (i == 0) {
            player->rotY = -67.0f;
        }
        else if (i == 2) {
            player->rotY = fn_1_5FD8(90.0f + player->rotY);
        }
        else {
            player->rotY = fn_1_5FD8(180.0 * (atan2(dir.x, dir.z) / M_PI) - 90.0);
        }
        Hu3DModelRotSet(player->mdlId, 0.0f, player->rotY, 0.0f);
        Hu3DModelShadowSet(player->mdlId);
        if (player->com->type != 0) {
            fn_1_78F8(work, player->com);
        }
    }
}

void fn_1_4AE4(M715_WORK *work, M715_PLAYER *player)
{
    switch (player->role) {
        case 0:
            player->path[0] = lbl_1_data_108[0];
            player->path[1] = lbl_1_data_108[1];
            player->path[2] = lbl_1_data_108[2];
            player->path[3] = lbl_1_data_108[9];
            player->path[4] = lbl_1_data_108[3];
            fn_1_4EA0(player, 5);
            player->time = 0;
            player->endTime = 90;
            player->maxTime = 90;
            if (work->game.host->count < 15) {
                CharMotionShiftSet(player->charNo, player->mot[2], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            }
            else {
                CharMotionShiftSet(player->charNo, player->mot[9], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            }
            break;
        case 1:
        case 2:
            player->path[0] = lbl_1_data_108[6];
            player->path[1] = lbl_1_data_108[7];
            player->path[2] = lbl_1_data_108[8];
            player->path[3] = lbl_1_data_108[0];
            fn_1_4EA0(player, 4);
            player->time = (player->role == 1) ? 118 : 55;
            player->endTime = (player->role == 1) ? 180 : 120;
            player->maxTime = 180;
            CharMotionShiftSet(player->charNo, player->mot[1], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            break;
        case 3:
            player->path[0] = lbl_1_data_108[3];
            player->path[1] = lbl_1_data_108[4];
            player->path[2] = lbl_1_data_108[5];
            player->path[3] = lbl_1_data_108[6];
            player->path[4] = lbl_1_data_108[7];
            fn_1_4EA0(player, 5);
            player->time = 0;
            player->endTime = 90;
            player->maxTime = 90;
            CharMotionShiftSet(player->charNo, player->mot[2], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            break;
    }
    player->state = 5;
    player->role--;
    if (player->role < 0) {
        player->role = 3;
    }
}

void fn_1_4EA0(M715_PLAYER *player, s32 num)
{
    HuVecF diff;
    float total;
    float len;
    s32 i;

    player->pathTime[0] = 0.0f;
    player->pathTime[num - 1] = 1.0f;
    player->pathNum = num;
    total = 0.0f;
    for (i = 0; i < num - 1; i++) {
        PSVECSubtract(&player->path[i + 1], &player->path[i], &diff);
        len = PSVECMag(&diff);
        total += len;
    }
    len = 0.0f;
    for (i = 1; i < num - 1; i++) {
        PSVECSubtract(&player->path[i], &player->path[i - 1], &diff);
        len += PSVECMag(&diff);
        player->pathTime[i] = len / total;
    }
    fn_1_6030(player->pathTime, player->path, player->pathParam, num);
}

void fn_1_4FFC(M715_WORK *work, M715_PLAYER *player)
{
    float t;
    float dx;
    float dz;
    float angle;
    float rot;
    float diff;
    float atanVal;

    player->time++;
    t = fn_1_6954(player->time, player->maxTime);
    player->oldPos = player->pos;
    player->pos = fn_1_665C(t, player->pathTime, player->path, player->pathParam, player->pathNum);
    if (player->pos.y < 0.0f) {
        player->pos.y = 0.0f;
    }
    dz = player->pos.z - player->oldPos.z;
    dx = player->pos.x - player->oldPos.x;
    if (0.0f == dz) {
        if (dx >= 0.0f) {
            angle = 1.5707964f;
        }
        else {
            angle = -1.5707964f;
        }
    }
    else {
        atanVal = atan2(dx, dz);
        angle = atanVal;
    }
    rot = fn_1_5FD8(180.0f * angle / M_PI);
    diff = fn_1_5FD8(rot - player->rotY);
    if (diff > 6.0f) {
        diff = 6.0f;
    }
    if (diff < -6.0f) {
        diff = -6.0f;
    }
    player->rotY += diff;
    Hu3DModelPosSetV(player->mdlId, &player->pos);
    Hu3DModelRotSet(player->mdlId, 0.0f, player->rotY, 0.0f);
    if (player->time == player->endTime) {
        if (player->role == 0) {
            fn_1_53C4(work, player);
        }
        else if (work->game.host->count < 15) {
            CharMotionShiftSet(player->charNo, player->mot[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            player->state = 0;
            player->subState = 0;
        }
        else if (player->role == 3) {
            CharMotionShiftSet(player->charNo, player->mot[10], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            player->state = 0;
            player->jumpTime = 90;
            player->subState = 3;
        }
        else {
            CharMotionShiftSet(player->charNo, player->mot[7], 0.0f, 8.0f, 0);
            player->state = 0;
            player->subState = 1;
        }
    }
}

M715_PLAYER *fn_1_5374(M715_WORK *work, s16 role)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (work->player[i].role == role) {
            break;
        }
    }
    return &work->player[i];
}

void fn_1_53C4(M715_WORK *work, M715_PLAYER *player)
{
    player->state = 1;
    player->answerNum = 0;
    Hu3DMotionSpeedSet(player->mdlId, 0.5f);
    CharMotionShiftSet(player->charNo, player->mot[3], 0.0f, 8.0f, 0);
}

void fn_1_543C(M715_WORK *work, M715_PLAYER *player)
{
    player->state = 2;
    player->answer = -1;
    if (player->answerNum == 0) {
        fn_1_144C(work, player);
    }
}

void fn_1_5508(M715_WORK *work, s32 answer)
{
    M715_PLAYER *player = work->game.player;

    if (player->answerNum != 0 || answer != 0) {
        if (player->state == 2 || work->game.mode == 4) {
            player->answer = answer;
            player->state = 3;
            player->subState = 0;
        }
    }
}

void fn_1_5560(M715_WORK *work, M715_PLAYER *player)
{
    switch (player->subState) {
        case 0:
            if (player->answer == 1) {
                player->answerNum++;
                CharMotionShiftSet(player->charNo, player->mot[5], 0.0f, 8.0f, 0);
                if (MgSeqModeGet() == 5 && player->answerNum == 1 && work->game.mode != 4) {
                    fn_1_14FC(work, player);
                }
                player->subState++;
            }
            else {
                player->state = 6;
            }
            break;
        case 1:
            if (Hu3DMotionIDGet(player->mdlId) == player->mot[5] && Hu3DMotionEndCheck(player->mdlId) == TRUE) {
                CharMotionSet(player->charNo, player->mot[4]);
                Hu3DModelAttrSet(player->mdlId, HU3D_MOTATTR_LOOP);
                player->state = 6;
            }
            break;
    }
}

void fn_1_56C0(M715_WORK *work, M715_PLAYER *player)
{
    player->state = 4;
    CharMotionShiftSet(player->charNo, player->mot[3], 24.0f, 8.0f, HU3D_MOTATTR_REV);
    if (player->com->type != 0) {
        fn_1_79B0(work, player->com);
    }
}

void fn_1_5740(M715_WORK *work, M715_PLAYER *player)
{
    Mtx mtx;
    HuVecF center = { -250.0f, 0.0f, -250.0f };
    HuVecF dir;
    HuVecF jump = { 0.0f, 500.0f, 1000.0f };
    float rotY;

    player->state = 7;
    PSVECSubtract(&player->pos, &center, &dir);
    rotY = fn_1_5FD8(180.0 * (atan2(dir.x, dir.z) / M_PI));
    PSMTXRotRad(mtx, 'Y', MTXDegToRad(rotY));
    PSMTXMultVec(mtx, &jump, &jump);
    PSVECAdd(&player->pos, &jump, &player->jumpPos);
    player->jumpTime = 0;
    CharMotionSet(player->charNo, player->mot[11]);
    Hu3DModelRotSet(player->mdlId, 0.0f, rotY, 0.0f);
    if (work->micType == 2) {
        omVibrate(player->playerNo, 20, 20, 0);
    }
}

void fn_1_58AC(M715_WORK *work, M715_PLAYER *player)
{
    HuVecF pos;

    player->jumpTime++;
    if (player->jumpTime <= 30) {
        pos = fn_1_6BBC(fn_1_6A5C(player->jumpTime, 30), &player->pos, &player->jumpPos);
        Hu3DModelPosSetV(player->mdlId, &pos);
        if (player->jumpTime == 30) {
            CharMotionSet(player->charNo, player->mot[0]);
            Hu3DModelAttrSet(player->mdlId, HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_593C(M715_WORK *work, M715_PLAYER *player)
{
    CharMotionSet(player->charNo, player->mot[6]);
    Hu3DModelAttrReset(player->mdlId, HU3D_MOTATTR_LOOP);
    player->state = 6;
}

void fn_1_598C(M715_WORK *work)
{
    M715_PLAYER *player;
    s32 i;
    s32 answer;
    float diff;
    float scale;

    for (i = 0; i < 4; i++) {
        player = &work->player[i];
        if (player->com->type != 0 && player->state == 2) {
            answer = fn_1_7904(work, player->com);
            if (answer != -1) {
                fn_1_5508(work, answer);
            }
        }
        switch (player->state) {
            case 0:
                switch (player->subState) {
                    case 0:
                        if (work->game.host->count >= 15 && player->role != 0) {
                            CharMotionShiftSet(player->charNo, player->mot[7], 0.0f, 8.0f, 0);
                            player->subState++;
                        }
                        break;
                    case 1:
                        if (Hu3DMotionEndCheck(player->mdlId) == TRUE && Hu3DMotionIDGet(player->mdlId) == player->mot[7]) {
                            player->subState++;
                        }
                        break;
                    case 2:
                        if (player->charNo != 8) {
                            scale = 0.98f - 0.02 * sin(M_PI * (360.0f * fn_1_6954(player->timer, 90)) / 180.0);
                            Hu3DModelScaleSet(player->mdlId, 1.0f, scale, 1.0f);
                        }
                        else {
                            scale = 0.97f - 0.01 * sin(M_PI * (360.0f * fn_1_6954(player->timer, 90)) / 180.0);
                            Hu3DModelScaleSet(player->mdlId, scale, scale, scale);
                        }
                        if (player->timer < 90) {
                            player->timer++;
                        }
                        else {
                            player->timer = 0;
                        }
                        break;
                    case 3:
                        player->jumpTime--;
                        if (player->jumpTime == 0) {
                            CharMotionShiftSet(player->charNo, player->mot[7], 10.0f, 8.0f, 0);
                            player->subState = 1;
                        }
                        break;
                }
                break;
            case 1:
                diff = fn_1_5FD8(-67.0f - player->rotY);
                if (diff > 6.0f) {
                    diff = 6.0f;
                }
                if (diff < -6.0f) {
                    diff = -6.0f;
                }
                player->rotY += diff;
                Hu3DModelRotSet(player->mdlId, 0.0f, player->rotY, 0.0f);
                if (Hu3DMotionIDGet(player->mdlId) == player->mot[3] && Hu3DMotionEndCheck(player->mdlId) == TRUE) {
                    Hu3DMotionSpeedSet(player->mdlId, 1.0f);
                    CharMotionSet(player->charNo, player->mot[4]);
                    Hu3DModelAttrSet(player->mdlId, HU3D_MOTATTR_LOOP);
                    player->state = 6;
                }
                break;
            case 3:
                fn_1_5560(work, player);
                break;
            case 4:
                if (Hu3DMotionIDGet(player->mdlId) == player->mot[3] && Hu3DMotionEndCheck(player->mdlId) == TRUE) {
                    CharMotionSet(player->charNo, player->mot[0]);
                    Hu3DModelAttrSet(player->mdlId, HU3D_MOTATTR_LOOP);
                    player->state = 6;
                }
                break;
            case 5:
                fn_1_4FFC(work, player);
                break;
            case 7:
                fn_1_58AC(work, player);
                break;
        }
    }
}

float fn_1_5FD8(float angle)
{
    while (angle >= 180.0f) {
        angle -= 360.0f;
    }
    while (angle < -180.0f) {
        angle += 360.0f;
    }
    return angle;
}

void fn_1_6030(float *time, HuVecF *pos, HuVecF *param, s32 num)
{
    s32 i;
    float *delta;
    HuVecF *speed;
    HuVecF t;

    delta = HuMemDirectMallocNum(HEAP_HEAP, num * sizeof(float), HU_MEMNUM_OVL);
    speed = HuMemDirectMallocNum(HEAP_HEAP, num * sizeof(HuVecF), HU_MEMNUM_OVL);
    param[0].x = 0.0f;
    param[0].y = 0.0f;
    param[0].z = 0.0f;
    param[num - 1].x = 0.0f;
    param[num - 1].y = 0.0f;
    param[num - 1].z = 0.0f;
    for (i = 0; i < num - 1; i++) {
        delta[i] = time[i + 1] - time[i];
        speed[i + 1].x = (pos[i + 1].x - pos[i].x) / delta[i];
        speed[i + 1].y = (pos[i + 1].y - pos[i].y) / delta[i];
        speed[i + 1].z = (pos[i + 1].z - pos[i].z) / delta[i];
    }
    param[1].x = (speed[2].x - speed[1].x) - (delta[0] * param[0].x);
    param[1].y = (speed[2].y - speed[1].y) - (delta[0] * param[0].y);
    param[1].z = (speed[2].z - speed[1].z) - (delta[0] * param[0].z);
    speed[1].x = 2.0f * (time[2] - time[0]);
    speed[1].y = 2.0f * (time[2] - time[0]);
    speed[1].z = 2.0f * (time[2] - time[0]);
    for (i = 1; i < num - 2; i++) {
        t.x = delta[i] / speed[i].x;
        t.y = delta[i] / speed[i].y;
        t.z = delta[i] / speed[i].z;
        param[i + 1].x = (speed[i + 2].x - speed[i + 1].x) - (t.x * param[i].x);
        param[i + 1].y = (speed[i + 2].y - speed[i + 1].y) - (t.y * param[i].y);
        param[i + 1].z = (speed[i + 2].z - speed[i + 1].z) - (t.z * param[i].z);
        speed[i + 1].x = (2.0f * (time[i + 2] - time[i])) - (t.x * delta[i]);
        speed[i + 1].y = (2.0f * (time[i + 2] - time[i])) - (t.y * delta[i]);
        speed[i + 1].z = (2.0f * (time[i + 2] - time[i])) - (t.z * delta[i]);
    }
    param[num - 2].x -= delta[num - 2] * param[num - 1].x;
    param[num - 2].y -= delta[num - 2] * param[num - 1].y;
    param[num - 2].z -= delta[num - 2] * param[num - 1].z;
    for (i = num - 2; i > 0; i--) {
        param[i].x = (param[i].x - (delta[i] * param[i + 1].x)) / speed[i].x;
        param[i].y = (param[i].y - (delta[i] * param[i + 1].y)) / speed[i].y;
        param[i].z = (param[i].z - (delta[i] * param[i + 1].z)) / speed[i].z;
    }
    HuMemDirectFree(speed);
    HuMemDirectFree(delta);
}

HuVecF fn_1_665C(float t, float *time, HuVecF *pos, HuVecF *param, s32 num)
{
    HuVecF out;
    s32 i;
    s32 max;
    s32 idx;
    float dt;
    float frac;

    for (i = 0, max = num - 1; i < max;) {
        idx = (i + max) / 2;
        if (time[idx] < t) {
            i = idx + 1;
        }
        else {
            max = idx;
        }
    }
    if (i > 0) {
        i--;
    }
    dt = time[i + 1] - time[i];
    frac = t - time[i];
    out.x = pos[i].x + (frac * ((frac * ((3.0f * param[i].x) + ((frac * (param[i + 1].x - param[i].x)) / dt))) + (((pos[i + 1].x - pos[i].x) / dt) - (dt * ((2.0f * param[i].x) + param[i + 1].x)))));
    out.y = pos[i].y + (frac * ((frac * ((3.0f * param[i].y) + ((frac * (param[i + 1].y - param[i].y)) / dt))) + (((pos[i + 1].y - pos[i].y) / dt) - (dt * ((2.0f * param[i].y) + param[i + 1].y)))));
    out.z = pos[i].z + (frac * ((frac * ((3.0f * param[i].z) + ((frac * (param[i + 1].z - param[i].z)) / dt))) + (((pos[i + 1].z - pos[i].z) / dt) - (dt * ((2.0f * param[i].z) + param[i + 1].z)))));
    return out;
}

float fn_1_6954(s32 a, s32 b)
{
    return (float)a / (float)b;
}

float fn_1_69AC(s32 a, s32 b)
{
    return 1.0 - cos(M_PI * (0.5f * a) / b);
}

float fn_1_6A5C(s32 a, s32 b)
{
    return sin(M_PI * (0.5f * a) / b);
}

float fn_1_6AFC(s32 a, s32 b)
{
    return 1.0 - 0.5 * (1.0 + cos(M_PI * a / b));
}

HuVecF fn_1_6BBC(float t, HuVecF *a, HuVecF *b)
{
    HuVecF out;

    out.x = a->x + t * (b->x - a->x);
    out.y = a->y + t * (b->y - a->y);
    out.z = a->z + t * (b->z - a->z);
    return out;
}

void fn_1_6C34(M715_WORK *work)
{
    HuVecF pos;

    fontcolor = 3;
    if (HuPadTrigL[0] == 0) {
        work->camView.rot.x -= HuPadStkY[0] / 56.0f;
        work->camView.rot.y += HuPadStkX[0] / 56.0f;
        print8(16, 60, 1.5f, "RotX (L-stk) : %.1f", work->camView.rot.x);
        print8(16, 75, 1.5f, "RotY (L-stk) : %.1f", work->camView.rot.y);
    }
    else {
        work->camView.center.x += HuPadStkX[0] / 56.0f;
        work->camView.center.z -= HuPadStkY[0] / 56.0f;
        if (HuPadBtn[0] & PAD_BUTTON_Y) {
            work->camView.center.y += 1.0f;
        }
        if (HuPadBtn[0] & PAD_BUTTON_X) {
            work->camView.center.y -= 1.0f;
        }
        print8(16, 60, 1.5f, "PosX (L-trg+L-stkLR) : %.1f", work->camView.center.x);
        print8(16, 75, 1.5f, "PosZ (L-trg+L-stkUD) : %.1f", work->camView.center.z);
        print8(16, 90, 1.5f, "PosY (L-trg+Y/X-btn) : %.1f", work->camView.center.y);
    }
    work->camView.zoom -= 10.0 * (HuPadSubStkY[0] / 44.0f);
    omCameraViewSetMulti(HU3D_CAM0, &work->camView);
    print8(16, 105, 1.5f, "Zoom (C-stk) : %.1f", work->camView.zoom);
    pos.x = work->camView.center.x + work->camView.zoom * (sin(M_PI * work->camView.rot.y / 180.0) * cos(M_PI * work->camView.rot.x / 180.0));
    pos.y = work->camView.center.y + work->camView.zoom * -sin(M_PI * work->camView.rot.x / 180.0);
    pos.z = work->camView.center.z + work->camView.zoom * (cos(M_PI * work->camView.rot.y / 180.0) * cos(M_PI * work->camView.rot.x / 180.0));
    fontcolor = 15;
    print8(16, 140, 1.5f, "CamPosX : %.1f", pos.x);
    print8(16, 155, 1.5f, "CamPosY : %.1f", pos.y);
    print8(16, 170, 1.5f, "CamPosZ : %.1f", pos.z);
    pos.z -= 100.0f;
}

s32 fn_1_7158(s32 seNo, s16 mdlId, s16 camNo)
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

s32 fn_1_72E8(s32 seNo, s16 mdlId, s16 camNo)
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
    z = 600.0f + pos.z;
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

void fn_1_7530(M715_WORK *work)
{
    HuVecF pos;
    HuVecF pos2d;
    float z;
    float panScale;
    float volScale;
    float x;
    float t;
    s32 i;
    s32 vol;
    s32 jumpTime;
    s32 panMin = 48;
    s32 volMin;
    s32 pan;
    s32 panMax = 80;
    s32 volMax;

    panScale = 576.0f / (panMax - panMin);
    volMin = 104;
    volMax = 127;
    volScale = 800.0f / (volMax - volMin);
    for (i = 0; i < 4; i++) {
        pos = Hu3DData[work->player[i].mdlId].pos;
        Hu3D3Dto2D(&pos, HU3D_CAM0, &pos2d);
        pos2d.x = (pos2d.x < 0.0f) ? 0.0f : pos2d.x;
        pos2d.x = (pos2d.x > 576.0f) ? 576.0f : pos2d.x;
        pos2d.y = (pos2d.y < 0.0f) ? 0.0f : pos2d.y;
        pos2d.y = (pos2d.y > 480.0f) ? 480.0f : pos2d.y;
        x = pos2d.x;
        pan = panMin + (s32)(x / panScale);
        CharModelVoicePanSet(work->player[i].charNo, pan);
        z = 400.0f + pos.z;
        if (z < 0.0f) {
            z = 0.0f;
        }
        else if (z > 800.0f) {
            z = 800.0f;
        }
        vol = volMin + (s32)(z / volScale);
        if (work->player[i].state == 7) {
            jumpTime = work->player[i].jumpTime;
            if (jumpTime > 45) {
                jumpTime = 45;
            }
            t = jumpTime / 45.0f;
            vol = vol - vol * t;
        }
        CharModelVoiceVolSet(work->player[i].charNo, vol);
    }
}

void fn_1_78F8(M715_WORK *work, M715_COM *com)
{
    com->state = 0;
}

s32 fn_1_7904(M715_WORK *work, M715_COM *com)
{
    s32 answer = -1;

    switch (com->state) {
        case 0:
            fn_1_79BC(work, com);
            com->state++;
            break;
        case 1:
            if (com->timer != 0) {
                answer = 1;
                com->timer--;
            }
            else {
                answer = 0;
                com->state++;
            }
            break;
        case 2:
            break;
    }
    return answer;
}

void fn_1_79B0(M715_WORK *work, M715_COM *com)
{
    com->state = 0;
}

void fn_1_79BC(M715_WORK *work, M715_COM *com)
{
    switch (com->comDif) {
        case 0:
            com->timer = frandmod(3) + 3;
            break;
        case 1:
            com->timer = frandmod(3) + 3;
            if (work->game.host->count > 16) {
                if (frandmod(10) < 5) {
                    com->timer = frandmod(3) + 1;
                }
                else {
                    com->timer = frandmod(3) + 2;
                }
            }
            break;
        case 2:
            com->timer = frandmod(3) + 3;
            if (work->game.host->count > 16) {
                com->timer = frandmod(3) + 1;
            }
            break;
        case 3:
            com->timer = 1;
            if (work->game.host->count < 10) {
                com->timer = frandmod(3) + 3;
            }
            else if (work->game.host->count < 17) {
                com->timer = frandmod(2) + 2;
            }
            else if (work->game.host->count < 23) {
                com->timer = frandmod(2) + 1;
            }
            break;
    }
}
