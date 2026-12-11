#include "math.h"
#include "REL/m721dll.h"

void fn_1_D8(void);
void fn_1_18C(void);
void fn_1_96C(void);
void fn_1_A74(void);
void fn_1_AD4(void);
void fn_1_C68(void);
void fn_1_15F4(void);
void fn_1_1748(void);
void fn_1_174C(void);
void fn_1_1780(M721_WORK *work);
void fn_1_1C9C(M721_WORK *work);
void fn_1_1DCC(M721_WORK *work);
void fn_1_1FC0(M721_WORK *work);
M721_LANE *fn_1_20EC(M721_WORK *work, s32 no);
M721_BLOCK *fn_1_22B4(M721_WORK *work, M721_LANE *lane, s32 no);
void fn_1_24F0(M721_WORK *work);
void fn_1_26D4(M721_WORK *work);
void fn_1_278C(M721_WORK *work);
void fn_1_2B10(M721_WORK *work);
void fn_1_2C34(M721_WORK *work);
void fn_1_2CE4(void);
int fn_1_2E4C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_2EF4(M721_WORK *work);
void fn_1_34E4(M721_WORK *work);
void fn_1_3740(M721_WORK *work);
void fn_1_384C(MGPLAYER *player);
void fn_1_38C0(M721_WORK *work);
void fn_1_3AD0(M721_WORK *work, M721_PLAYER *player);
M721_ITEM *fn_1_3BA8(M721_WORK *work);
void fn_1_3C0C(M721_WORK *work, M721_BLOCK *block);
void fn_1_3AF4(M721_WORK *work);
s32 fn_1_3F94(M721_WORK *work, M721_ITEM *item);
s32 fn_1_40DC(M721_WORK *work, M721_ITEM *item);
s32 fn_1_4250(M721_WORK *work, M721_ITEM *item);
s32 fn_1_4258(M721_WORK *work, M721_ITEM *item);
void fn_1_4504(M721_WORK *work, M721_ITEM *item);
s32 fn_1_4668(M721_WORK *work, M721_ITEM *item);
int fn_1_4710(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_47B0(M721_WORK *work, M721_ITEM *item);
void fn_1_4898(M721_WORK *work, M721_ITEM *item);
void fn_1_4908(M721_WORK *work, M721_ITEM *item);
s32 fn_1_4DB8(M721_WORK *work, M721_ITEM *item);
void fn_1_5278(M721_WORK *work, M721_ITEM *item);
s32 fn_1_52F8(M721_WORK *work, M721_ITEM *item);
void fn_1_5398(M721_WORK *work, M721_ITEM *item);
void fn_1_58A8(M721_WORK *work);
float fn_1_62D4(s32 time, s32 max);
float fn_1_632C(s32 time, s32 max);
float fn_1_63DC(s32 time, s32 max);
float fn_1_647C(s32 time, s32 max);
HuVecF fn_1_653C(float t, HuVecF *a, HuVecF *b);
void fn_1_65B4(M721_WORK *work);
s32 fn_1_6AD8(s32 seNo, s16 mdlId, s16 camNo);
s32 fn_1_6C68(s32 seNo, s16 mdlId, s16 camNo);
void fn_1_6EB0(M721_WORK *work);
void fn_1_71AC(M721_WORK *work, M721_COM *com);
void fn_1_7208(M721_WORK *work, M721_COM *com);
void fn_1_8AE0(M721_WORK *work, M721_COM *com);
void fn_1_8BCC(M721_WORK *work, M721_COM *com);

MGSEQ_PARAM lbl_1_data_0 = { 30, 2, (MGSEQ_FUNC)fn_1_D8, (MGSEQ_FUNC)fn_1_18C, (MGSEQ_FUNC)fn_1_96C, (MGSEQ_FUNC)fn_1_A74,
    (MGSEQ_FUNC)fn_1_AD4, (MGSEQ_FUNC)fn_1_C68, (MGSEQ_FUNC)fn_1_15F4, (MGSEQ_FUNC)fn_1_1748, (MGSEQ_FUNC)fn_1_174C };

M721_WORK lbl_1_bss_8;
s32 lbl_1_bss_4;
s32 lbl_1_bss_0;

void ObjectSetup(void)
{
    lbl_1_bss_8.objman = MgActorObjectSetup();
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_D8(void)
{
    M721_WORK *work = &lbl_1_bss_8;
    s32 i;

    fn_1_1780(work);
    fn_1_1C9C(work);
    fn_1_1DCC(work);
    fn_1_1FC0(work);
    fn_1_2EF4(work);
    fn_1_3AF4(work);
    for (i = 0; i < 4; i++) {
        MgPlayerAttrSet(work->player[i].mgPlayer, 1);
    }
    work->seq.mode = 0;
    work->seq.time = 0;
    lbl_1_bss_4 = -1;
    MgActorExec();
    MgSeqModeNext();
}

void fn_1_18C(void)
{
    M721_WORK *work = &lbl_1_bss_8;
    M721_SEQ *seq = &work->seq;
    s32 i;
    HuVecF pos[3];
    HuVecF target[3];
    HuVecF dir;
    HuVecF xAxis = { 1.0f, 0.0f, 0.0f };
    HuVecF yAxis = { 0.0f, 1.0f, 0.0f };

    switch (seq->mode) {
        case 0:
            if (seq->time == 0) {
                MgSeqModeChangeOff();
            }
            if (seq->time++ > 60) {
                seq->mode++;
                seq->time = 0;
            }
            break;
        case 1:
            if (seq->time == 0) {
                MgPlayerAttrReset(work->mainPlayer->mgPlayer, 1);
            }
            if (seq->time < 5) {
                MgPlayerPadSet(work->mainPlayer->mgPlayer, 0, 0, 0x100, 0x100);
            }
            else if (seq->time < 14) {
                MgPlayerPadSet(work->mainPlayer->mgPlayer, 0, 0, 0, 0);
            }
            if (seq->time == 14) {
                MgPlayerPadSet(work->mainPlayer->mgPlayer, 0, 0, 0x100, 0);
                seq->mode++;
                seq->time = 0;
            }
            else {
                seq->time++;
            }
            break;
        case 2:
            if (seq->time == 0) {
                MgPlayerPadSet(work->mainPlayer->mgPlayer, 0, 0, 0, 0);
                MgPlayerAttrSet(work->mainPlayer->mgPlayer, 1);
            }
            seq->time++;
            fn_1_38C0(work);
            fn_1_278C(work);
            fn_1_58A8(work);
            if (work->item[0].mode == 6) {
                Hu3DModelAttrReset(work->model[3], 0x40000002);
                Hu3DModelAttrReset(work->model[3], 0x40000001);
                Hu3DModelAttrReset(work->model[0], 0x40000002);
                Hu3DModelAttrSet(work->model[0], 0x40000001);
                Hu3DModelAttrReset(work->model[2], 0x40000002);
                Hu3DModelAttrSet(work->model[2], 0x40000001);
                HuAudFXPlay(0x595);
                seq->mode++;
                seq->time = 0;
            }
            break;
        case 3:
            pos[0] = (HuVecF) { 0.0f, 945.0f, 2380.0f };
            target[0] = (HuVecF) { 0.0f, 655.0f, 0.0f };
            pos[1] = (HuVecF) { 0.0f, 2255.0f, 4255.0f };
            target[1] = (HuVecF) { 0.0f, 365.0f, 0.0f };
            pos[2] = fn_1_653C(fn_1_647C(seq->time, 60), &pos[0], &pos[1]);
            target[2] = fn_1_653C(fn_1_647C(seq->time, 60), &target[0], &target[1]);
            PSVECSubtract(&pos[2], &target[2], &dir);
            work->cam.zoom = PSVECMag(&dir);
            PSVECNormalize(&dir, &dir);
            work->cam.center = target[2];
            work->cam.rot.x = 180.0f * acosf(PSVECDotProduct(&yAxis, &dir)) / M_PI - 90.0;
            work->cam.rot.y = 180.0f * acosf(PSVECDotProduct(&xAxis, &dir)) / M_PI - 90.0;
            work->cam.rot.z = 0.0f;
            omCameraViewSetMulti(3, &work->cam);
            fn_1_278C(work);
            fn_1_58A8(work);
            if (seq->time++ > 60) {
                seq->mode++;
                seq->time = 0;
            }
            break;
        case 4:
            fn_1_278C(work);
            fn_1_58A8(work);
            if (seq->time == 0) {
                work->stage.lane[0].speed = 17.777779f;
                work->stage.lane[2].speed = 17.777779f;
                lbl_1_bss_0 = HuAudFXPlay(0x59A);
            }
            if (seq->time++ >= 90) {
                work->stage.lane[0].speed = 0.0f;
                work->stage.lane[2].speed = 0.0f;
                seq->mode++;
                seq->time = 0;
                HuAudFXStop(lbl_1_bss_0);
            }
            if (seq->unkC != 0) {
                for (i = 0; i < 3; i++) {
                    if (Hu3DMotionEndCheck(work->other[i]->model) == 1 && Hu3DMotionIDGet(work->other[i]->model) != work->other[i]->mot[0]) {
                        CharMotionShiftSet(work->other[i]->charNo, work->other[i]->mot[0], 0.0f, 8.0f, 0x40000001);
                    }
                }
            }
            if (work->item[0].mode == 5 && seq->unkC == 0) {
                for (i = 0; i < 3; i++) {
                    CharMotionShiftSet(work->other[i]->charNo, work->other[i]->mot[3], 0.0f, 8.0f, 0);
                    omVibrate(work->other[i]->no, 20, 7, 3);
                }
                seq->unkC = 1;
            }
            break;
        case 5:
        case 99:
            seq->time = 90;
            seq->mode = 0;
            MgSeqModeChangeOn();
            MgSeqModeNext();
            break;
    }
    if (seq->mode == 1 || seq->mode == 2 || seq->mode == 3) {
        MgActorExec();
    }
    fn_1_6EB0(work);
}

void fn_1_96C(void)
{
    M721_WORK *work = &lbl_1_bss_8;
    M721_SEQ *seq = &work->seq;
    s32 i;

    if (lbl_1_bss_4 == -1) {
        lbl_1_bss_4 = HuAudBGMPlay(0x34);
    }
    if (seq->time != 0) {
        seq->time--;
        if (seq->time == 0) {
            for (i = 0; i < 4; i++) {
                MgPlayerAttrReset(work->player[i].mgPlayer, 1);
            }
            work->stage.lane[0].speed = 4.1666665f;
            work->stage.lane[1].speed = 4.1666665f;
            work->stage.lane[2].speed = 4.1666665f;
            fn_1_2C34(work);
            lbl_1_bss_0 = HuAudFXPlay(0x599);
        }
    }
    fn_1_6EB0(work);
}

void fn_1_A74(void)
{
    M721_WORK *work = &lbl_1_bss_8;

    fn_1_278C(work);
    fn_1_34E4(work);
    fn_1_58A8(work);
    if (work->unk130C == 3) {
        MgSeqModeNext();
    }
    MgActorExec();
    fn_1_6EB0(work);
}

void fn_1_AD4(void)
{
    M721_WORK *work = &lbl_1_bss_8;
    s32 i;
    M721_SEQ *seq = &work->seq;
    u16 mode;

    if (lbl_1_bss_4 != -1) {
        HuAudSStreamFadeOut(lbl_1_bss_4, 1000);
        lbl_1_bss_4 = -1;
    }
    for (i = 0; i < 4; i++) {
        MgPlayerAttrSet(work->player[i].mgPlayer, 1);
    }
    work->stage.lane[0].speed = 0.0f;
    work->stage.lane[1].speed = 0.0f;
    work->stage.lane[2].speed = 0.0f;
    HuAudFXStop(lbl_1_bss_0);
    for (i = 0; i < 24; i++) {
        mode = work->item[i].mode;
        if (mode == 2 || mode == 3 || mode == 1 || mode == 4) {
            fn_1_4504(work, &work->item[i]);
            work->item[i].mode = 5;
        }
    }
    seq->time = 0;
    seq->mode = 0;
    fn_1_278C(work);
    fn_1_34E4(work);
    fn_1_58A8(work);
    MgActorExec();
    MgSeqModeNext();
    fn_1_6EB0(work);
}

static inline void fn_1_C68_win(s32 no)
{
    if (!_CheckFlag(FLAG_MG_CIRCUIT)) {
        GwPlayer[no].unk32 = 10;
    }
}

void fn_1_C68(void)
{
    M721_WORK *work = &lbl_1_bss_8;
    M721_SEQ *seq = &work->seq;
    s32 i;
    float t;
    HuVecF pos[3];
    HuVecF target[3];
    HuVecF actorPos;
    HuVecF dir;
    s16 winner[3] = { -1, -1, -1 };
    HuVecF xAxis = { 1.0f, 0.0f, 0.0f };
    HuVecF yAxis = { 0.0f, 1.0f, 0.0f };

    switch (seq->mode) {
        case 0:
            if (work->unk130C < 3) {
                MgSeqModeChangeOff();
                seq->mode = 2;
            }
            else {
                seq->mode = 6;
                seq->time = 120;
            }
            break;
        case 1:
            break;
        case 2:
            seq->mode = 3;
            for (i = 0; i < 4; i++) {
                if (work->player[i].unk24 == 0 && work->player[i].mgPlayer->mode != 0) {
                    seq->mode = 2;
                    break;
                }
            }
            break;
        case 3:
            MgPlayerColDisable(work->mainPlayer->mgPlayer->actor);
            MgPlayerColDisable(work->other[0]->mgPlayer->actor);
            MgPlayerColDisable(work->other[1]->mgPlayer->actor);
            MgPlayerColDisable(work->other[2]->mgPlayer->actor);
            for (i = 0; i < 4; i++) {
                Hu3DModelRotGet(work->player[i].model, &seq->rot[i]);
                if (work->player[i].unk24 == 0 && !(fabs(seq->rot[i].y) < 3.0)) {
                    CharMotionShiftSet(work->player[i].charNo, work->player[i].mot[5], 0.0f, 8.0f, 0x40000001);
                }
            }
            seq->time = 0;
            seq->mode++;
        case 4:
            t = fn_1_647C(seq->time, 30);
            for (i = 0; i < 4; i++) {
                if (work->player[i].unk24 == 0) {
                    Hu3DModelRotSet(work->player[i].model, 0.0f, seq->rot[i].y - seq->rot[i].y * t, 0.0f);
                }
            }
            seq->time++;
            if (seq->time > 30) {
                seq->mode++;
            }
            break;
        case 5:
            for (i = 0; i < 4; i++) {
                if (work->player[i].unk24 == 0 && !(fabs(seq->rot[i].y) < 3.0)) {
                    CharMotionShiftSet(work->player[i].charNo, work->player[i].mot[0], 0.0f, 8.0f, 0x40000001);
                }
            }
            MgSeqModeChangeOn();
            seq->time = 90;
            seq->mode++;
            break;
        case 6:
            seq->time--;
            if (seq->time == 0) {
                seq->mode = 7;
                seq->mode2 = 1;
            }
            break;
        case 7:
            break;
    }
    if (seq->mode < 7) {
        fn_1_278C(work);
        fn_1_34E4(work);
        fn_1_58A8(work);
        MgActorExec();
        return;
    }
    if (work->unk130C == 3) {
        switch (seq->mode2) {
            case 1:
                MgSeqModeChangeOff();
                MgPlayerComStkOn(work->mainPlayer->mgPlayer);
                seq->mode2++;
                MgActorExec();
                break;
            case 2:
                MgActorPosGet(work->mainPlayer->mgPlayer->actor, &actorPos);
                actorPos.x = 0.0f;
                actorPos.z = 0.0f;
                if (MgActorVecChase(work->mainPlayer->mgPlayer, &actorPos, 10.0f, 5.0f) == 1) {
                    seq->time = 0;
                    seq->mode2++;
                }
                MgActorExec();
                break;
            case 3:
                if (seq->time == 0) {
                    Hu3DModelRotSet(work->mainPlayer->model, 0.0f, 0.0f, 0.0f);
                }
                seq->time++;
                pos[0] = (HuVecF) { 0.0f, 2255.0f, 4255.0f };
                target[0] = (HuVecF) { 0.0f, 365.0f, 0.0f };
                pos[1] = (HuVecF) { 0.0f, 1135.0f, 1795.0f };
                target[1] = (HuVecF) { 0.0f, 715.0f, 0.0f };
                pos[2] = fn_1_653C(fn_1_647C(seq->time, 30), &pos[0], &pos[1]);
                target[2] = fn_1_653C(fn_1_647C(seq->time, 30), &target[0], &target[1]);
                PSVECSubtract(&pos[2], &target[2], &dir);
                work->cam.zoom = PSVECMag(&dir);
                PSVECNormalize(&dir, &dir);
                work->cam.center = target[2];
                work->cam.rot.x = 180.0f * acosf(PSVECDotProduct(&yAxis, &dir)) / M_PI - 90.0;
                work->cam.rot.y = 180.0f * acosf(PSVECDotProduct(&xAxis, &dir)) / M_PI - 90.0;
                work->cam.rot.z = 0.0f;
                omCameraViewSetMulti(3, &work->cam);
                if (seq->time == 30) {
                    seq->mode2++;
                }
                break;
            case 4:
                seq->mode = 0;
                MgSeqWinSet(work->mainPlayer->charNo, -1, -1, -1);
                fn_1_C68_win(work->mainPlayer->no);
                MgSeqModeChangeOn();
                MgSeqModeNext();
                break;
        }
    }
    else {
        seq->mode = 0;
        MgSeqWinSet(work->other[0]->charNo, work->other[1]->charNo, work->other[2]->charNo, -1);
        fn_1_C68_win(work->other[0]->no);
        fn_1_C68_win(work->other[1]->no);
        fn_1_C68_win(work->other[2]->no);
        MgSeqModeNext();
    }
    fn_1_6EB0(work);
}

void fn_1_15F4(void)
{
    M721_WORK *work = &lbl_1_bss_8;
    M721_SEQ *seq = &work->seq;
    s32 i;

    if (work->unk130C == 3) {
        if (seq->mode == 0) {
            CharMotionShiftSet(work->mainPlayer->charNo, work->mainPlayer->mot[1], 0.0f, 8.0f, 0);
            seq->mode++;
        }
    }
    else if (seq->mode == 0) {
        CharMotionShiftSet(work->mainPlayer->charNo, work->mainPlayer->mot[2], 0.0f, 8.0f, 0);
        for (i = 0; i < 3; i++) {
            if (work->other[i]->unk24 == 0) {
                CharMotionShiftSet(work->other[i]->charNo, work->other[i]->mot[1], 0.0f, 8.0f, 0);
            }
        }
        seq->mode++;
    }
    fn_1_6EB0(work);
}

void fn_1_1748(void)
{
}

void fn_1_174C(void)
{
    HuAudAllStop();
    Hu3DModelAllKill();
    Hu3DLightAllKill();
    omOvlReturnEx(1, 1);
}

void fn_1_1780(M721_WORK *work)
{
    HuVecF shadowPos;
    HuVecF shadowTarget;
    HuVecF shadowUp;
    HuVecF dir;
    HuVecF xAxis = { 1.0f, 0.0f, 0.0f };
    HuVecF yAxis = { 0.0f, 1.0f, 0.0f };
    HuVecF camPos;
    HuVecF camTarget;
    OMOBJ *obj;

    Hu3DCameraCreate(3);
    Hu3DCameraPerspectiveSet(1, 20.0f, 20.0f, 30000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    Hu3DCameraPerspectiveSet(2, 20.0f, 20.0f, 30000.0f, 1.2f);
    Hu3DCameraViewportSet(2, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(2, 0, 0, 640, 480);
    obj = omAddObjEx(work->objman, 0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 2;
    camPos = (HuVecF) { 0.0f, 945.0f, 2380.0f };
    camTarget = (HuVecF) { 0.0f, 655.0f, 0.0f };
    PSVECSubtract(&camPos, &camTarget, &dir);
    work->cam.zoom = PSVECMag(&dir);
    PSVECNormalize(&dir, &dir);
    work->cam.center = camTarget;
    work->cam.rot.x = 180.0f * acosf(PSVECDotProduct(&yAxis, &dir)) / M_PI - 90.0;
    work->cam.rot.y = 180.0f * acosf(PSVECDotProduct(&xAxis, &dir)) / M_PI - 90.0;
    work->cam.rot.z = 0.0f;
    omCameraViewSetMulti(3, &work->cam);
    Hu3DShadowMultiCreate(15.0f, 4000.0f, 5000.0f, 3);
    Hu3DShadowMultiTPLvlSet(0.3f, 1);
    Hu3DShadowMultiTPLvlSet(0.8f, 2);
    shadowPos = (HuVecF) { 0.0f, 4900.0f, 1.0f };
    shadowUp = (HuVecF) { 0.0f, 1.0f, 0.0f };
    shadowTarget = (HuVecF) { 0.0f, 0.0f, 0.0f };
    Hu3DShadowMultiPosSet(&shadowPos, &shadowUp, &shadowTarget, 1);
    shadowPos.y += 700.0f;
    Hu3DShadowMultiPosSet(&shadowPos, &shadowUp, &shadowTarget, 2);
    Hu3DShadowMultiSizeSet(480, 3);
}

void fn_1_1C9C(M721_WORK *work)
{
    work->lightPos = (HuVecF) { 0.0f, 3200.0f, 4000.0f };
    work->lightDir = (HuVecF) { 0.0f, -1.6f, -2.0f };
    work->lightCol = (GXColor) { 255, 255, 255, 0 };
    PSVECNormalize(&work->lightDir, &work->lightDir);
    work->light = Hu3DGLightCreateV(&work->lightPos, &work->lightDir, &work->lightCol);
    Hu3DGLightStaticSet(work->light, 1);
}

s32 lbl_1_data_48[12] = {
    DATA_MAKE_NUM(0x63, 0), DATA_MAKE_NUM(0x63, 1), DATA_MAKE_NUM(0x63, 2), DATA_MAKE_NUM(0x63, 3),
    DATA_MAKE_NUM(0x63, 4), DATA_MAKE_NUM(0x63, 5), DATA_MAKE_NUM(0x63, 6), DATA_MAKE_NUM(0x63, 7),
    DATA_MAKE_NUM(0x63, 14), DATA_MAKE_NUM(0x63, 19), DATA_MAKE_NUM(0x63, 20), DATA_MAKE_NUM(0x63, 21),
};

void fn_1_1DCC(M721_WORK *work)
{
    s32 i;
    s16 model;

    for (i = 0; i < 12; i++) {
        model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_48[i], HU_MEMNUM_OVL, HEAP_MODEL));
        work->model[i] = model;
        Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
        Hu3DModelAttrSet(model, 1);
        Hu3DModelAttrSet(model, 0x40000002);
        Hu3DModelAttrSet(model, 0x40000001);
    }
    for (i = 0; i < 4; i++) {
        work->jointMot[i] = Hu3DJointMotion(work->model[8], HuDataSelHeapReadNum(DATA_MAKE_NUM(0x63, 15) + i, HU_MEMNUM_OVL, HEAP_MODEL));
    }
    for (i = 0; i < 3; i++) {
        model = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x63, 11) + i, HU_MEMNUM_OVL, HEAP_MODEL));
        work->colMdl[i] = model;
        Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
        Hu3DModelAttrSet(model, 1);
    }
    MgActorColMapInit(work->colMdl, 3, 64);
}

void fn_1_1FC0(M721_WORK *work)
{
    M721_STAGE *stage = &work->stage;
    s32 i;
    s32 j;
    M721_LANE *lane;

    Hu3DModelCameraSet(work->model[0], 1);
    Hu3DModelAttrReset(work->model[0], 1);
    Hu3DModelCameraSet(work->model[1], 1);
    Hu3DModelAttrReset(work->model[1], 1);
    Hu3DModelAttrReset(work->model[1], 0x40000002);
    Hu3DModelShadowMapSet(work->model[1]);
    Hu3DModelCameraSet(work->model[2], 1);
    Hu3DModelAttrReset(work->model[2], 1);
    Hu3DModelCameraSet(work->model[3], 1);
    Hu3DModelAttrReset(work->model[3], 1);
    for (i = 0; i < 3; i++) {
        lane = fn_1_20EC(work, i);
        for (j = 0; j < 10; j++) {
            lane->block[j] = fn_1_22B4(work, lane, j);
        }
    }
    fn_1_24F0(work);
    fn_1_26D4(work);
    fn_1_2B10(work);
}

M721_LANE *fn_1_20EC(M721_WORK *work, s32 no)
{
    M721_STAGE *stage = &work->stage;
    M721_LANE *lane = &stage->lane[no];

    lane->no = no;
    lane->pos.x = -600.0f + ((no == 1) ? 1200.0f : 0.0f);
    lane->pos.y = 700.0f;
    lane->pos.z = 600.0f - 400.0f * no;
    lane->unk24 = 0.0f;
    lane->dir = (no == 1) ? -1 : 1;
    lane->speed = 0.0f;
    lane->unk50 = 0;
    switch (no) {
        case 0:
        case 2:
            lane->pos.x -= 500.0f;
            break;
        case 1:
            lane->pos.x += 300.0f;
            break;
    }
    lane->ofs.x = 100.0f;
    lane->ofs.y = 0.0f;
    lane->ofs.z = -200.0f;
    return lane;
}

M721_BLOCK *fn_1_22B4(M721_WORK *work, M721_LANE *lane, s32 no)
{
    M721_BLOCK *block = &work->stage.block[lane->no * 10 + no];
    s32 i;
    HuVecF pos;

    block->flag = 0;
    block->no = lane->no * 10 + no;
    block->lane = lane;
    block->kind = 0;
    for (i = 0; i < 4; i++) {
        block->model[i] = Hu3DModelLink(work->model[i + 4]);
        if (i >= 1 && i <= 3) {
            Hu3DModelCameraSet(block->model[i], 1);
            Hu3DModelShadowSet(block->model[i]);
        }
    }
    block->ofs = 200.0f * no + lane->unk24;
    block->pos.x = lane->pos.x + ((lane->dir > 0.0f) ? block->ofs : -block->ofs);
    block->pos.y = lane->pos.y;
    block->pos.z = lane->pos.z;
    pos.x = block->pos.x + lane->ofs.x;
    pos.y = block->pos.y + lane->ofs.y;
    pos.z = block->pos.z + lane->ofs.z;
    Hu3DModelPosSetV(block->model[0], &pos);
    Hu3DModelRotSet(block->model[0], 0.0f, (lane->dir > 0.0f) ? 0.0f : 180.0f, 0.0f);
    Hu3DModelAttrReset(block->model[0], 1);
    Hu3DModelCameraSet(block->model[0], 2);
    Hu3DModelShadowMapSet(block->model[0]);
    return block;
}

void fn_1_24F0(M721_WORK *work)
{
    s32 i;
    s32 j;
    M721_LANE *lane;
    M721_BLOCK *block;
    s32 tbl[3][5] = {
        { 0, 0, 0, 0, 0 },
        { 1, 1, 1, 1, 1 },
        { 0, 0, 0, 0, 0 },
    };
    s32 idx[5] = { 1, 3, 5, 7, 9 };
    HuVecF pos;

    for (i = 0; i < 3; i++) {
        lane = &work->stage.lane[i];
        for (j = 0; j < 5; j++) {
            if (tbl[i][j] != 0) {
                block = lane->block[idx[j]];
                block->flag |= 4;
                block->kind = tbl[i][j];
                Hu3DModelAttrReset(block->model[tbl[i][j]], 1);
                Hu3DModelPosGet(block->model[0], &pos);
                Hu3DModelPosSetV(block->model[tbl[i][j]], &pos);
            }
        }
    }
}

void fn_1_26D4(M721_WORK *work)
{
    s32 i;
    HuVecF pos[3] = {
        { 0.0f, 0.0f, -250.0f },
        { -350.0f, 0.0f, 250.0f },
        { 350.0f, 0.0f, 250.0f },
    };

    for (i = 0; i < 3; i++) {
        work->stage.hole[i].pos = pos[i];
        work->stage.hole[i].no = -1;
    }
}

void fn_1_278C(M721_WORK *work)
{
    s32 i;
    s32 j;
    M721_LANE *lane;
    M721_BLOCK *block;
    s32 rnd;
    HuVecF pos;

    for (i = 0; i < 3; i++) {
        lane = &work->stage.lane[i];
        lane->unk24 += lane->speed;
        if (lane->unk24 > 200.0f) {
            lane->unk24 -= 200.0f;
        }
        for (j = 0; j < 10; j++) {
            block = lane->block[j];
            block->ofs += lane->speed;
            if (block->ofs > 2000.0f) {
                block->ofs -= 2000.0f;
                lane->unk50 = 1;
            }
            block->pos.x = lane->pos.x + ((lane->dir > 0.0f) ? block->ofs : -block->ofs);
            pos.x = block->pos.x + lane->ofs.x;
            pos.y = block->pos.y + lane->ofs.y;
            pos.z = block->pos.z + lane->ofs.z;
            Hu3DModelPosSetV(block->model[0], &pos);
            if (block->flag & 4) {
                Hu3DModelPosSetV(block->model[block->kind], &pos);
            }
            if ((block->flag & 2) && Hu3DMotionEndCheck(block->model[0]) == 1) {
                block->flag &= ~2;
                Hu3DMotionTimeSet(block->model[0], 0.0f);
                Hu3DModelAttrSet(block->model[0], 0x40000002);
            }
            if (block->flag & 0x10) {
                block->timer--;
                if (block->timer == 0 && MgSeqModeGet() < 6) {
                    fn_1_3C0C(work, block);
                    block->flag &= ~0x10;
                }
            }
        }
        if (lane->unk50 == 1) {
            block = lane->block[9];
            for (j = 9; j > 0; j--) {
                lane->block[j] = lane->block[j - 1];
            }
            lane->block[0] = block;
            lane->unk50 = 0;
            if (block->flag & 4) {
                Hu3DModelAttrSet(block->model[block->kind], 1);
                Hu3DModelAttrSet(block->model[block->kind], 0x40000002);
                Hu3DMotionTimeSet(block->model[block->kind], 0.0f);
                block->kind = 0;
                block->flag &= ~0xC;
            }
            if (!(lane->block[1]->flag & 4)) {
                block->flag |= 4;
                rnd = frandmod(100);
                if (rnd < 55) {
                    block->kind = 1;
                }
                else if (rnd < 85) {
                    block->kind = 2;
                }
                else {
                    block->kind = 3;
                }
                Hu3DModelAttrReset(block->model[block->kind], 1);
            }
        }
    }
}

void fn_1_2B10(M721_WORK *work)
{
    M721_STAGE *stage = &work->stage;

    stage->hookMdl[0] = Hu3DModelLink(work->model[8]);
    stage->hookMdl[1] = Hu3DModelLink(work->model[8]);
    stage->hookMdl[2] = work->model[11];
    Hu3DModelHookSet(work->model[2], "hook1", stage->hookMdl[0]);
    Hu3DModelHookSet(work->model[2], "hook2", stage->hookMdl[1]);
    Hu3DModelRotSet(stage->hookMdl[0], 0.0f, -90.0f, 0.0f);
    Hu3DModelRotSet(stage->hookMdl[1], 0.0f, -90.0f, 0.0f);
    Hu3DModelRotSet(stage->hookMdl[2], 0.0f, 90.0f, 0.0f);
    Hu3DModelAttrReset(stage->hookMdl[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(stage->hookMdl[1], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(stage->hookMdl[2], HU3D_ATTR_DISPOFF);
}

void fn_1_2C34(M721_WORK *work)
{
    M721_STAGE *stage = &work->stage;
    s32 mode;

    OSReport(" check \n");
    if (frandmod(10) < 3) {
        mode = 1;
    } else {
        mode = 0;
    }
    stage->hookMode = mode;
    stage->hookWait = (frandmod(8) + 10) * 60;
    if (stage->hookMode) {
        stage->hookProc = HuPrcChildCreate(fn_1_2CE4, 0x2000, 0x2000, 0, work->objman);
    }
}

void fn_1_2CE4(void)
{
    M721_WORK *work = &lbl_1_bss_8;
    M721_STAGE *stage = &work->stage;
    float time;

    OSReport(" process , cnt %d \n", stage->hookWait);
    while (stage->hookWait != 0) {
        stage->hookWait--;
        HuPrcVSleep();
    }
    while (1) {
        time = Hu3DMotionTimeGet(work->model[2]);
        if (time == 0.0f || time == 300.0f) {
            break;
        }
        HuPrcVSleep();
    }
    Hu3DModelHookReset(stage->hookMdl[0]);
    Hu3DModelHookSet(work->model[2], "hook1", stage->hookMdl[2]);
    Hu3DModelAttrSet(stage->hookMdl[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(stage->hookMdl[2], HU3D_ATTR_DISPOFF);
    HuPrcSleep(60);
    while (1) {
        time = Hu3DMotionTimeGet(work->model[2]);
        if (time == 0.0f || time == 300.0f) {
            break;
        }
        HuPrcVSleep();
    }
    Hu3DModelHookReset(stage->hookMdl[2]);
    Hu3DModelHookSet(work->model[2], "hook1", stage->hookMdl[0]);
    Hu3DModelAttrSet(stage->hookMdl[2], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(stage->hookMdl[0], HU3D_ATTR_DISPOFF);
    HuPrcEnd();
}

int fn_1_2E4C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    M721_PLAYER *player = &lbl_1_bss_8.player[a->paramB];

    if (b->paramB >= 4 && b->paramB < 28) {
    }
    if (b->paramB == 28) {
        if (MgSeqModeGet() == 5) {
            player->unk24 = -1;
        }
        return 0;
    }
    return 1;
}

s32 lbl_1_data_A4[6] = { 0x00B00000, 0x00B0001F, 0x00AA0031, 0x00B00018, 0x00AA0035, 0x00B00001 };

void fn_1_2EF4(M721_WORK *work)
{
    HuVecF pos[4] = { { 0.0f, 700.0f, 0.0f }, { -400.0f, 0.0f, -400.0f }, { 0.0f, 0.0f, 400.0f }, { 400.0f, 0.0f, -400.0f } };
    MGACTOR_PARAM param;
    float rotY[4] = { 0.0f, 45.0f, 180.0f, -45.0f };
    s32 order[5] = { 1, 2, 3, 1, 2 };
    s16 i;
    s32 j;
    s32 k;

    param.height = 150.0f;
    param.radius = 55.0f;
    param.param = 0;
    param.type = 0;
    param.attr = 0;
    param.narrowHook = fn_1_2E4C;
    param.correctHookParam = 0;
    param.correctHook = NULL;
    for (i = 0; i < 4; i++) {
        param.type = (GwPlayerConf[i].grpNo == 0) ? 0 : 0;
        param.param = i;
        work->player[i].no = i;
        work->player[i].charNo = GwPlayerConf[i].charNo;
        work->player[i].padNo = GwPlayerConf[i].padNo;
        work->player[i].unk24 = 0;
        work->player[i].unk28 = 0;
        work->player[i].com = &work->com[i];
        work->player[i].com->type = GwPlayerConf[i].type;
        work->player[i].com->dif = GwPlayerConf[i].comDif;
        work->player[i].com->player = &work->player[i];
        if (GwPlayerConf[i].grpNo == 0) {
            fn_1_71AC(work, (M721_COM *)&work->player[i].com);
        } else {
            fn_1_8AE0(work, (M721_COM *)&work->player[i].com);
        }
        work->player[i].mgPlayer = MgPlayerCreate(i, &param, (GwPlayerConf[i].grpNo == 0) ? 2 : 4, (GwPlayerConf[i].grpNo == 0) ? 2 : 1, (GwPlayerConf[i].grpNo == 0) ? 0x13 : 0x21, NULL);
        work->player[i].model = work->player[i].mgPlayer->actor->mdlId;
        Hu3DModelShadowSet(work->player[i].model);
        MgPlayerVibrateCreate(work->player[i].mgPlayer);
        for (j = 0; j < 6; j++) {
            work->player[i].mot[j] = CharMotionCreate(work->player[i].charNo, lbl_1_data_A4[j]);
        }
        CharMotionDataClose(work->player[i].charNo);
    }
    for (j = 0, i = 0; i < 4; i++) {
        if (GwPlayerConf[i].grpNo == 0) {
            work->mainPlayer = &work->player[i];
        } else {
            work->other[j++] = &work->player[i];
        }
    }
    work->mainPlayer->mgPlayer->actor->pos = pos[0];
    work->mainPlayer->unk28 = 1;
    for (i = 0, k = 0; i < 3; i++, k++) {
        work->other[i]->mgPlayer->actor->pos = pos[order[k]];
        work->other[i]->mgPlayer->actor->rotY = rotY[order[k]];
    }
    work->mainPlayer->modeFunc = work->mainPlayer->mgPlayer->modeFunc[5];
    work->mainPlayer->mgPlayer->modeFunc[5] = (MGPLAYER_MODE_FUNC)fn_1_384C;
    work->unk130C = 0;
}

void fn_1_34E4(M721_WORK *work)
{
    M721_PLAYER *player;
    s32 i;
    HuVecF pos;
    HuVecF rot;

    player = work->mainPlayer;
    if (player->com->type == 1) {
        fn_1_7208(work, player->com);
    }
    fn_1_3740(work);
    fn_1_38C0(work);
    for (i = 0; i < 3; i++) {
        player = work->other[i];
        switch (player->unk24) {
            case 0:
                if (player->com->type == 1) {
                    fn_1_8BCC(work, player->com);
                }
                fn_1_3AD0(work, player);
                break;
            case -1:
                if (player->unk2C == 0) {
                    work->unk130C++;
                    MgPlayerColDisable(player->mgPlayer->actor);
                    CharMotionShiftSet(player->charNo, player->mot[4], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                    Hu3DModelPosGet(player->model, &player->unk34);
                    player->unk40 = player->unk34;
                    player->unk40.z = 2000.0f;
                    player->unk40.x *= 1.5;
                    player->unk30 = 0;
                    player->unk2C++;
                } else {
                    if (player->unk2C == 1) {
                        omVibrate(player->no, 20, 20, 0);
                        player->unk2C++;
                    }
                    pos = fn_1_653C(fn_1_62D4(player->unk30, 45), &player->unk34, &player->unk40);
                    pos.y = 700.0f * fn_1_63DC(player->unk30, 45);
                    Hu3DModelPosSetV(player->model, &pos);
                    Hu3DModelRotGet(player->model, &rot);
                    rot.y += 20.0f;
                    Hu3DModelRotSetV(player->model, &rot);
                    if (player->unk30 < 45) {
                        player->unk30++;
                    } else {
                        Hu3DModelAttrSet(player->model, HU3D_ATTR_DISPOFF);
                        player->unk24 = -2;
                    }
                }
                break;
        }
    }
}

void fn_1_3740(M721_WORK *work)
{
    MGACTOR *actor;
    HuVecF vel;

    actor = work->mainPlayer->mgPlayer->actor;
    if (actor->colGroundAttr & 0x407F) {
        vel.x = vel.y = vel.z = 0.0f;
        if (actor->pos.z > 200.0f) {
            vel.x = work->stage.lane[0].speed;
        } else if (actor->pos.z > -200.0f) {
            vel.x = -work->stage.lane[1].speed;
        } else {
            vel.x = work->stage.lane[2].speed;
        }
    } else {
        vel = (HuVecF) { 0.0f, 0.0f, 0.0f };
    }
    MgActorVelSet(actor, &vel);
}

void fn_1_384C(MGPLAYER *player)
{
    M721_WORK *work = &lbl_1_bss_8;
    s32 mode = player->subMode;

    work->mainPlayer->modeFunc(player);
    if (mode == 2 && player->subMode == 3) {
        player->work[2] = 1;
    }
}

void fn_1_38C0(M721_WORK *work)
{
    MGPLAYER *mgPlayer;
    M721_BLOCK *block;
    s32 laneNo;
    M721_LANE *lane;
    s32 i;
    HuVecF pos;

    mgPlayer = work->mainPlayer->mgPlayer;
    block = NULL;
    MgActorPosGet(mgPlayer->actor, &pos);
    if (pos.z > 200.0f) {
        laneNo = 0;
    } else if (pos.z > -200.0f) {
        laneNo = 1;
    } else {
        laneNo = 2;
    }
    work->mainPlayer->unk28 = laneNo;
    if (mgPlayer->work[2]) {
        mgPlayer->work[2] = 0;
        lane = &work->stage.lane[laneNo];
        for (i = 0; i < 10; i++) {
            if (lane->block[i]->pos.x <= pos.x && 200.0f + lane->block[i]->pos.x > pos.x) {
                block = lane->block[i];
                break;
            }
        }
        block->flag |= 2;
        block->timer = 0;
        Hu3DMotionTimeSet(block->model[0], 0.0f);
        Hu3DModelAttrReset(block->model[0], HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrReset(block->model[0], HU3D_MOTATTR_LOOP);
        if (block->flag & 4) {
            Hu3DModelAttrReset(block->model[block->kind], HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrReset(block->model[block->kind], HU3D_MOTATTR_LOOP);
            fn_1_6AD8(0x596, block->model[block->kind], 1);
            if (!(block->flag & 8)) {
                block->timer = 4;
                block->flag |= 0x10;
            }
            block->flag |= 8;
        }
    }
}

void fn_1_3AD0(M721_WORK *work, M721_PLAYER *player)
{
    if (player->mgPlayer->actor->colGroundAttr & 0x200) {
        player->unk24 = -1;
    }
}

void fn_1_3AF4(M721_WORK *work)
{
    s32 i;
    M721_ITEM *item;

    for (i = 0; i < 24; i++) {
        item = &work->item[i];
        item->model[0] = Hu3DModelLink(work->model[8]);
        item->model[1] = Hu3DModelLink(work->model[9]);
        item->model[2] = Hu3DModelLink(work->model[10]);
        Hu3DModelAttrSet(item->model[0], HU3D_ATTR_DISPOFF);
        Hu3DModelHookSet(item->model[0], "itemhook_C", item->model[1]);
        item->no = i;
        item->mode = 0;
        item->unk1C = 0;
    }
}

M721_ITEM *fn_1_3BA8(M721_WORK *work)
{
    s32 i;
    M721_ITEM *item;

    for (i = 0; i < 24; i++) {
        if (work->item[i].mode == 0) {
            break;
        }
    }
    if (i < 24) {
        item = &work->item[i];
    } else {
        item = NULL;
    }
    return item;
}

static inline M721_ITEM *fn_1_3BA8_inl(M721_WORK *work)
{
    s32 i;
    M721_ITEM *item;

    for (i = 0; i < 24; i++) {
        if (work->item[i].mode == 0) {
            break;
        }
    }
    if (i < 24) {
        item = &work->item[i];
    } else {
        item = NULL;
    }
    return item;
}

void fn_1_3C0C(M721_WORK *work, M721_BLOCK *block)
{
    HuVecF ofs[7] = { { 0.0f, -220.0f, 0.0f }, { -50.0f, -220.0f, 0.0f }, { 50.0f, -220.0f, 0.0f }, { -50.0f, -220.0f, 50.0f },
        { 50.0f, -220.0f, 50.0f }, { -50.0f, -220.0f, -50.0f }, { 50.0f, -220.0f, -50.0f } };
    float rotY[7] = { 0.0f, -90.0f, 90.0f, -45.0f, 45.0f, -135.0f, 135.0f };
    s32 num[3] = { 1, 2, 4 };
    HuVecF pos;
    s32 i;
    M721_ITEM *item;

    for (i = 0; i < num[block->kind - 1]; i++) {
        item = fn_1_3BA8_inl(work);
        if (item != NULL) {
            item->block = block;
            item->mode = (MgSeqModeGet() == 5) ? 1 : 6;
            item->unk4 = 0;
            item->unk8 = 0;
            item->unk1A = 0;
            pos.x = block->pos.x + block->lane->ofs.x + ofs[num[block->kind - 1] - 1 + i].x;
            pos.y = block->pos.y + block->lane->ofs.y + ofs[num[block->kind - 1] - 1 + i].y;
            pos.z = block->pos.z + block->lane->ofs.z + ofs[num[block->kind - 1] - 1 + i].z;
            if (pos.x <= -550.0f || pos.x >= 550.0f) {
                item->mode = 0;
            } else {
                Hu3DMotionSet(item->model[0], work->jointMot[0]);
                Hu3DModelPosSetV(item->model[0], &pos);
                Hu3DModelRotSet(item->model[0], 0.0f, rotY[num[block->kind - 1] - 1 + i], 0.0f);
                Hu3DModelScaleSet(item->model[0], 1.0f, 1.0f, 1.0f);
                Hu3DModelAttrReset(item->model[0], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(item->model[0], HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrSet(item->model[0], HU3D_MOTATTR_LOOP);
                Hu3DModelCameraSet(item->model[0], 1);
                Hu3DModelAttrReset(item->model[1], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(item->model[1], HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrSet(item->model[1], HU3D_MOTATTR_LOOP);
                Hu3DModelShadowSet(item->model[0]);
            }
        }
    }
}

s32 fn_1_3F94(M721_WORK *work, M721_ITEM *item)
{
    s32 result;
    s32 i;
    HuVecF playerPos;
    HuVecF itemPos;
    HuVecF dir;
    float dist;

    result = 1;
    for (i = 0; i < 3; i++) {
        if (work->other[i]->unk24 == 0) {
            Hu3DModelPosGet(work->other[i]->model, &playerPos);
            Hu3DModelPosGet(item->model[0], &itemPos);
            PSVECSubtract(&playerPos, &itemPos, &dir);
            dir.y = 0.0f;
            dist = PSVECMag(&dir);
            if (dist < 105.0f && fabs(playerPos.y - itemPos.y) < 150.0) {
                result = 0;
            }
        }
    }
    return result;
}

s32 fn_1_40DC(M721_WORK *work, M721_ITEM *item)
{
    s32 result;
    s32 i;
    HuVecF otherPos;
    HuVecF itemPos;
    HuVecF dir;
    float dist;

    result = 1;
    for (i = 0; i < 24; i++) {
        if (work->item[i].mode != 0 && work->item[i].mode != 5 && work->item[i].mode != 1 && item->no != i) {
            Hu3DModelPosGet(work->item[i].model[0], &otherPos);
            Hu3DModelPosGet(item->model[0], &itemPos);
            PSVECSubtract(&otherPos, &itemPos, &dir);
            dir.y = 0.0f;
            dist = PSVECMag(&dir);
            if (dist < 70.0f && fabs(otherPos.y - itemPos.y) < 100.0) {
                result = 0;
            }
        }
    }
    return result;
}

s32 fn_1_4250(M721_WORK *work, M721_ITEM *item)
{
    return 1;
}

static inline s32 fn_1_3F94_inl(M721_WORK *work, M721_ITEM *item)
{
    s32 result;
    s32 i;
    HuVecF playerPos;
    HuVecF itemPos;
    HuVecF dir;
    float dist;

    result = 1;
    for (i = 0; i < 3; i++) {
        if (work->other[i]->unk24 == 0) {
            Hu3DModelPosGet(work->other[i]->model, &playerPos);
            Hu3DModelPosGet(item->model[0], &itemPos);
            PSVECSubtract(&playerPos, &itemPos, &dir);
            dir.y = 0.0f;
            dist = PSVECMag(&dir);
            if (dist < 105.0f && fabs(playerPos.y - itemPos.y) < 150.0) {
                result = 0;
            }
        }
    }
    return result;
}

static inline s32 fn_1_40DC_inl(M721_WORK *work, M721_ITEM *item)
{
    s32 result;
    s32 i;
    HuVecF otherPos;
    HuVecF itemPos;
    HuVecF dir;
    float dist;

    result = 1;
    for (i = 0; i < 24; i++) {
        if (work->item[i].mode != 0 && work->item[i].mode != 5 && work->item[i].mode != 1 && item->no != i) {
            Hu3DModelPosGet(work->item[i].model[0], &otherPos);
            Hu3DModelPosGet(item->model[0], &itemPos);
            PSVECSubtract(&otherPos, &itemPos, &dir);
            dir.y = 0.0f;
            dist = PSVECMag(&dir);
            if (dist < 70.0f && fabs(otherPos.y - itemPos.y) < 100.0) {
                result = 0;
            }
        }
    }
    return result;
}

static inline s32 fn_1_4250_inl(M721_WORK *work, M721_ITEM *item)
{
    return 1;
}

s32 fn_1_4258(M721_WORK *work, M721_ITEM *item)
{
    s32 result = 1;

    if (!(result = fn_1_3F94_inl(work, item))) {
        return result;
    }
    if (!(result = fn_1_40DC_inl(work, item))) {
        return result;
    }
    if (!(result = fn_1_4250_inl(work, item))) {
        return result;
    }
    return result;
}

void fn_1_4504(M721_WORK *work, M721_ITEM *item)
{
    HuVecF pos;
    MGACTOR_PARAM param;

    param.height = 200.0f;
    param.radius = 100.0f;
    param.param = 28;
    param.type = 6;
    param.attr = 2;
    param.narrowHook = NULL;
    param.correctHookParam = 0;
    param.correctHook = NULL;
    if (item->unk4 != NULL) {
        MgPlayerColDisable(item->unk4);
        item->unk4 = NULL;
    }
    Hu3DModelPosGet(item->model[0], &pos);
    Hu3DModelPosSetV(item->model[2], &pos);
    Hu3DModelScaleSet(item->model[2], 1.0f, 1.0f, 0.75f);
    Hu3DModelAttrReset(item->model[2], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(item->model[2], HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(item->model[2], HU3D_MOTATTR_LOOP);
    Hu3DMotionTimeSet(item->model[2], 0.0f);
    item->unk8 = MgActorCreate(&param, item->model[2]);
    MgActorPosSet(item->unk8, &pos);
    MgActorGravitySet(item->unk8, 0.0f);
    item->unk1A = 0;
    fn_1_6C68(0x323, item->model[2], 1);
}

s32 fn_1_4668(M721_WORK *work, M721_ITEM *item)
{
    if (item->unk1A == 6) {
        Hu3DModelAttrSet(item->model[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(item->model[0], HU3D_MOTATTR_PAUSE);
    }
    if (item->unk1A == 25) {
        MgPlayerColDisable(item->unk8);
    }
    if (Hu3DMotionEndCheck(item->model[2]) == 1) {
        Hu3DModelAttrSet(item->model[2], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(item->model[2], HU3D_MOTATTR_PAUSE);
        return 0;
    }
    item->unk1A++;
    return 1;
}

int fn_1_4710(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    M721_ITEM *item = &lbl_1_bss_8.item[a->paramB - 4];

    if (b->paramB >= 0 && b->paramB < 4) {
        item->unk24 |= 1;
        return 1;
    }
    if (b->paramB == 28) {
        return 0;
    }
    if (b->paramB >= 4 && b->paramB < 28) {
        item->unk24 |= 2;
    }
    return 1;
}

void fn_1_47B0(M721_WORK *work, M721_ITEM *item)
{
    HuVecF pos;
    HuVecF rot;
    MGACTOR_PARAM param;

    param.height = 100.0f;
    param.radius = 50.0f;
    param.param = item->no + 4;
    param.type = 6;
    param.attr = 0;
    param.narrowHook = fn_1_4710;
    param.correctHookParam = 0;
    param.correctHook = NULL;
    Hu3DModelPosGet(item->model[0], &pos);
    Hu3DModelRotGet(item->model[0], &rot);
    item->unk4 = MgActorCreate(&param, item->model[0]);
    MgActorColAttrSet(item->unk4, 0x40);
    MgActorPosSet(item->unk4, &pos);
    MgActorRotYSet(item->unk4, rot.y);
    item->unk4->gravity = 0.0f;
    item->unk24 = 0;
}

void fn_1_4898(M721_WORK *work, M721_ITEM *item)
{
    item->unk1E = -1;
    item->unk1C = 0;
    Hu3DMotionShiftSet(item->model[0], work->jointMot[1], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
}

void fn_1_4908(M721_WORK *work, M721_ITEM *item)
{
    MGACTOR *actor;
    float rot;
    float diff;

    actor = item->unk4;
    if (item->unk1C == 0) {
        item->unk20 = frandmod(360) - 180.0f;
        item->unk1C = frandmod(60) + 30;
    }
    if (actor->rotY != item->unk20) {
        rot = actor->rotY;
        while (rot >= 180.0f) {
            rot -= 360.0f;
        }
        while (rot < -180.0f) {
            rot += 360.0f;
        }
        diff = item->unk20 - rot;
        while (diff >= 180.0f) {
            diff -= 360.0f;
        }
        while (diff < -180.0f) {
            diff += 360.0f;
        }
        if (diff > 6.0f) {
            diff = 6.0f;
        }
        if (diff < -6.0f) {
            diff = -6.0f;
        }
        rot += diff;
        actor->rotY = rot;
    } else {
        if (actor->colGroundAttr & 0x80) {
            if (actor->pos.x <= -500.0f) {
                item->unk20 = frandmod(180);
            }
            if (actor->pos.x >= 500.0f) {
                item->unk20 = frandmod(180) - 180.0f;
            }
            if (actor->pos.z >= 500.0f) {
                rot = 90.0f + frandmod(180);
                while (rot >= 180.0f) {
                    rot -= 360.0f;
                }
                while (rot < -180.0f) {
                    rot += 360.0f;
                }
                item->unk20 = rot;
            }
            if (actor->pos.z <= -500.0f) {
                item->unk20 = frandmod(180) - 90.0f;
            }
            item->unk1C = frandmod(60) + 30;
        } else if (item->unk24 & 2) {
            if (!fn_1_4DB8(work, item)) {
                item->unk1C--;
                actor->push = (HuVecF) { 0.0f, 0.0f, 5.0f };
            } else if (item->unk4->rotY == item->unk20) {
                item->unk1C--;
                actor->push = (HuVecF) { 0.0f, 0.0f, 5.0f };
            }
        } else {
            item->unk1C--;
            actor->push = (HuVecF) { 0.0f, 0.0f, 5.0f };
        }
        item->unk24 = 0;
    }
}

s32 fn_1_4DB8(M721_WORK *work, M721_ITEM *item)
{
    HuVecF dir;
    float angle[24];
    s32 i;
    M721_ITEM *other;
    s32 num;
    s32 left;
    s32 right;
    s32 ofs;
    float rot;
    float diff;

    num = 0;
    for (i = 0; i < 24; i++) {
        other = &work->item[i];
        if (i != item->no && other->mode != 0 && other->mode != 1 && other->mode != 5) {
            PSVECSubtract(&other->unk4->pos, &item->unk4->pos, &dir);
            dir.y = 0.0f;
            if (PSVECMag(&dir) < 105.0f) {
                rot = 180.0 * (atan2(dir.x, dir.z) / M_PI);
                while (rot >= 180.0f) {
                    rot -= 360.0f;
                }
                while (rot < -180.0f) {
                    rot += 360.0f;
                }
                angle[num++] = rot;
            }
        }
    }
    for (left = 0; left < 180; left++) {
        rot = item->unk4->rotY;
        rot -= left;
        while (rot >= 180.0f) {
            rot -= 360.0f;
        }
        while (rot < -180.0f) {
            rot += 360.0f;
        }
        for (i = 0; i < num; i++) {
            diff = angle[i] - rot;
            while (diff >= 180.0f) {
                diff -= 360.0f;
            }
            while (diff < -180.0f) {
                diff += 360.0f;
            }
            if (fabs(diff) < 90.0) {
                break;
            }
        }
        if (i == num) {
            break;
        }
    }
    for (right = 0; right < 180; right++) {
        rot = item->unk4->rotY;
        rot += right;
        while (rot >= 180.0f) {
            rot -= 360.0f;
        }
        while (rot < -180.0f) {
            rot += 360.0f;
        }
        for (i = 0; i < num; i++) {
            diff = angle[i] - rot;
            while (diff >= 180.0f) {
                diff -= 360.0f;
            }
            while (diff < -180.0f) {
                diff += 360.0f;
            }
            if (fabs(diff) < 90.0) {
                break;
            }
        }
        if (i == num) {
            break;
        }
    }
    if (left != 180 || right != 180) {
        if (right < left) {
            ofs = right;
        } else {
            ofs = -left;
        }
        diff = ofs;
        rot = item->unk4->rotY + diff;
        while (rot >= 180.0f) {
            rot -= 360.0f;
        }
        while (rot < -180.0f) {
            rot += 360.0f;
        }
        item->unk20 = rot;
        return 1;
    }
    return 0;
}

void fn_1_5278(M721_WORK *work, M721_ITEM *item)
{
    item->unk1E = fn_1_52F8(work, item);
    if (item->unk1E != -1) {
        Hu3DMotionShiftSet(item->model[0], work->jointMot[2], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    }
}

s32 fn_1_52F8(M721_WORK *work, M721_ITEM *item)
{
    MGACTOR *actor;
    s32 result;
    s32 i;
    s32 num;
    s32 list[3];

    actor = item->unk4;
    result = -1;
    num = 0;
    for (i = 0; i < 3; i++) {
        if (work->other[i]->unk24 == 0) {
            list[num] = i;
            num++;
        }
    }
    if (num) {
        result = list[frandmod(num)];
    }
    return result;
}

void fn_1_5398(M721_WORK *work, M721_ITEM *item)
{
    MGACTOR *actor;
    MGACTOR *target;
    HuVecF pos;
    HuVecF targetPos;
    HuVecF dir;
    float rot;
    float diff;

    actor = item->unk4;
    if (item->unk24 & 2) {
        fn_1_4DB8(work, item);
        rot = actor->rotY;
        while (rot >= 180.0f) {
            rot -= 360.0f;
        }
        while (rot < -180.0f) {
            rot += 360.0f;
        }
        diff = item->unk20 - rot;
        while (diff >= 180.0f) {
            diff -= 360.0f;
        }
        while (diff < -180.0f) {
            diff += 360.0f;
        }
        if (diff > 6.0f) {
            diff = 6.0f;
        }
        if (diff < -6.0f) {
            diff = -6.0f;
        }
        rot += diff;
        actor->rotY = rot;
        actor->push = (HuVecF) { 0.0f, 0.0f, 10.0f };
    } else if (item->unk1E != -1) {
        if (work->other[item->unk1E]->unk24 != 0) {
            item->unk1E = -1;
            Hu3DMotionShiftSet(item->model[0], work->jointMot[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        } else if (item->unk24 & 2) {
            fn_1_4DB8(work, item);
            actor->push = (HuVecF) { 0.0f, 0.0f, 10.0f };
        } else {
            target = work->other[item->unk1E]->mgPlayer->actor;
            MgActorPosGet(target, &targetPos);
            MgActorPosGet(actor, &pos);
            PSVECSubtract(&targetPos, &pos, &dir);
            dir.y = 0.0f;
            if (PSVECMag(&dir) > 107.0f) {
                if (Hu3DMotionShiftIDGet(item->model[0]) == -1 && work->jointMot[2] != Hu3DMotionIDGet(item->model[0])) {
                    Hu3DMotionShiftSet(item->model[0], work->jointMot[2], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                }
                item->unk20 = 180.0 * (atan2(dir.x, dir.z) / M_PI);
                rot = actor->rotY;
                while (rot >= 180.0f) {
                    rot -= 360.0f;
                }
                while (rot < -180.0f) {
                    rot += 360.0f;
                }
                diff = item->unk20 - rot;
                while (diff >= 180.0f) {
                    diff -= 360.0f;
                }
                while (diff < -180.0f) {
                    diff += 360.0f;
                }
                if (diff > 6.0f) {
                    diff = 6.0f;
                }
                if (diff < -6.0f) {
                    diff = -6.0f;
                }
                rot += diff;
                actor->rotY = rot;
                if (!(actor->colGroundAttr & 0x80)) {
                    actor->push = (HuVecF) { 0.0f, 0.0f, 10.0f };
                }
            } else {
                if (Hu3DMotionShiftIDGet(item->model[0]) == -1 && work->jointMot[0] != Hu3DMotionIDGet(item->model[0])) {
                    Hu3DMotionShiftSet(item->model[0], work->jointMot[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                }
            }
        }
    }
    item->unk24 = 0;
}

static inline s32 fn_1_4258_inl(M721_WORK *work, M721_ITEM *item)
{
    s32 result = 1;

    if (!(result = fn_1_3F94_inl(work, item))) {
        return result;
    }
    if (!(result = fn_1_40DC_inl(work, item))) {
        return result;
    }
    if (!(result = fn_1_4250_inl(work, item))) {
        return result;
    }
    return result;
}

static inline void fn_1_4504_inl(M721_WORK *work, M721_ITEM *item)
{
    HuVecF pos;
    MGACTOR_PARAM param;

    param.height = 200.0f;
    param.radius = 100.0f;
    param.param = 28;
    param.type = 6;
    param.attr = 2;
    param.narrowHook = NULL;
    param.correctHookParam = 0;
    param.correctHook = NULL;
    if (item->unk4 != NULL) {
        MgPlayerColDisable(item->unk4);
        item->unk4 = NULL;
    }
    Hu3DModelPosGet(item->model[0], &pos);
    Hu3DModelPosSetV(item->model[2], &pos);
    Hu3DModelScaleSet(item->model[2], 1.0f, 1.0f, 0.75f);
    Hu3DModelAttrReset(item->model[2], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(item->model[2], HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(item->model[2], HU3D_MOTATTR_LOOP);
    Hu3DMotionTimeSet(item->model[2], 0.0f);
    item->unk8 = MgActorCreate(&param, item->model[2]);
    MgActorPosSet(item->unk8, &pos);
    MgActorGravitySet(item->unk8, 0.0f);
    item->unk1A = 0;
    fn_1_6C68(0x323, item->model[2], 1);
}

static inline s32 fn_1_4668_inl(M721_WORK *work, M721_ITEM *item)
{
    if (item->unk1A == 6) {
        Hu3DModelAttrSet(item->model[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(item->model[0], HU3D_MOTATTR_PAUSE);
    }
    if (item->unk1A == 25) {
        MgPlayerColDisable(item->unk8);
    }
    if (Hu3DMotionEndCheck(item->model[2]) == 1) {
        Hu3DModelAttrSet(item->model[2], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(item->model[2], HU3D_MOTATTR_PAUSE);
        return 0;
    }
    item->unk1A++;
    return 1;
}

static inline void fn_1_47B0_inl(M721_WORK *work, M721_ITEM *item)
{
    HuVecF pos;
    HuVecF rot;
    MGACTOR_PARAM param;

    param.height = 100.0f;
    param.radius = 50.0f;
    param.param = item->no + 4;
    param.type = 6;
    param.attr = 0;
    param.narrowHook = fn_1_4710;
    param.correctHookParam = 0;
    param.correctHook = NULL;
    Hu3DModelPosGet(item->model[0], &pos);
    Hu3DModelRotGet(item->model[0], &rot);
    item->unk4 = MgActorCreate(&param, item->model[0]);
    MgActorColAttrSet(item->unk4, 0x40);
    MgActorPosSet(item->unk4, &pos);
    MgActorRotYSet(item->unk4, rot.y);
    item->unk4->gravity = 0.0f;
    item->unk24 = 0;
}

static inline void fn_1_4898_inl(M721_WORK *work, M721_ITEM *item)
{
    item->unk1E = -1;
    item->unk1C = 0;
    Hu3DMotionShiftSet(item->model[0], work->jointMot[1], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
}

static inline s32 fn_1_52F8_inl(M721_WORK *work, M721_ITEM *item)
{
    MGACTOR *actor;
    s32 result;
    s32 i;
    s32 num;
    s32 list[3];

    actor = item->unk4;
    result = -1;
    num = 0;
    for (i = 0; i < 3; i++) {
        if (work->other[i]->unk24 == 0) {
            list[num] = i;
            num++;
        }
    }
    if (num) {
        result = list[frandmod(num)];
    }
    return result;
}

static inline void fn_1_5278_inl(M721_WORK *work, M721_ITEM *item)
{
    item->unk1E = fn_1_52F8_inl(work, item);
    if (item->unk1E != -1) {
        Hu3DMotionShiftSet(item->model[0], work->jointMot[2], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    }
}

void fn_1_58A8(M721_WORK *work)
{
    s32 i;
    M721_ITEM *item;
    HuVecF pos;

    for (i = 0; i < 24; i++) {
        item = &work->item[i];
        switch (item->mode) {
            case 1:
            case 6:
                if (item->unk1A < 24) {
                    item->unk1A++;
                    Hu3DModelPosGet(item->model[0], &pos);
                    pos.y = 480.0f - 479.0f * fn_1_632C(item->unk1A, 24);
                    Hu3DModelPosSetV(item->model[0], &pos);
                    if (!fn_1_4258_inl(work, item)) {
                        fn_1_4504_inl(work, item);
                        item->mode = 5;
                    }
                } else if (item->mode == 6) {
                    Hu3DMotionSet(item->model[0], work->jointMot[3]);
                    item->unk1A = 60;
                    item->mode = 4;
                } else {
                    if (frandmod(11) < 5) {
                        fn_1_47B0_inl(work, item);
                        fn_1_4898_inl(work, item);
                        item->mode = 2;
                        item->unk1A = frandmod(60) + 120;
                    } else {
                        fn_1_47B0_inl(work, item);
                        fn_1_5278_inl(work, item);
                        item->mode = 3;
                        item->unk1A = frandmod(60) + 120;
                    }
                    fn_1_6C68(0x324, item->model[0], 1);
                }
                break;
            case 2:
                if (item->unk1A) {
                    item->unk1A--;
                    fn_1_4908(work, item);
                } else {
                    Hu3DMotionSet(item->model[0], work->jointMot[3]);
                    item->unk1A = 60;
                    item->mode = 4;
                }
                break;
            case 3:
                if (item->unk1A) {
                    item->unk1A--;
                    fn_1_5398(work, item);
                } else {
                    Hu3DMotionSet(item->model[0], work->jointMot[3]);
                    item->unk1A = 60;
                    item->mode = 4;
                }
                break;
            case 4:
                if (item->unk1A) {
                    item->unk1A--;
                } else {
                    fn_1_4504_inl(work, item);
                    item->mode = 5;
                }
                break;
            case 5:
                if (!fn_1_4668_inl(work, item)) {
                    item->mode = 0;
                }
                break;
        }
    }
}

float fn_1_62D4(s32 time, s32 max)
{
    return (float)time / max;
}

float fn_1_632C(s32 time, s32 max)
{
    return 1.0 - cos(M_PI * (0.5f * time) / max);
}

float fn_1_63DC(s32 time, s32 max)
{
    return sin(M_PI * (0.5f * time) / max);
}

float fn_1_647C(s32 time, s32 max)
{
    return 1.0 - 0.5 * (1.0 + cos(M_PI * time / max));
}

HuVecF fn_1_653C(float t, HuVecF *a, HuVecF *b)
{
    HuVecF ret;

    ret.x = a->x + t * (b->x - a->x);
    ret.y = a->y + t * (b->y - a->y);
    ret.z = a->z + t * (b->z - a->z);
    return ret;
}

void fn_1_65B4(M721_WORK *work)
{
    HuVecF pos;

    fontcolor = 3;
    if (HuPadTrigL[3] == 0) {
        work->cam.rot.x -= HuPadStkY[3] / 56.0f;
        work->cam.rot.y += HuPadStkX[3] / 56.0f;
        print8(16, 60, 1.5f, "RotX (L-stk) : %.1f", work->cam.rot.x);
        print8(16, 75, 1.5f, "RotY (L-stk) : %.1f", work->cam.rot.y);
    }
    else {
        work->cam.center.x += HuPadStkX[3] / 56.0f;
        work->cam.center.z -= HuPadStkY[3] / 56.0f;
        if (HuPadBtn[3] & PAD_BUTTON_Y) {
            work->cam.center.y += 1.0f;
        }
        if (HuPadBtn[3] & PAD_BUTTON_X) {
            work->cam.center.y -= 1.0f;
        }
        print8(16, 60, 1.5f, "PosX (L-trg+L-stkLR) : %.1f", work->cam.center.x);
        print8(16, 75, 1.5f, "PosZ (L-trg+L-stkUD) : %.1f", work->cam.center.z);
        print8(16, 90, 1.5f, "PosY (L-trg+Y/X-btn) : %.1f", work->cam.center.y);
    }
    work->cam.zoom -= 10.0 * (HuPadSubStkY[3] / 44.0f);
    omCameraViewSetMulti(HU3D_CAM0 | HU3D_CAM1, &work->cam);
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

s32 fn_1_6AD8(s32 seNo, s16 mdlId, s16 camNo)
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

s32 fn_1_6C68(s32 seNo, s16 mdlId, s16 camNo)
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


void fn_1_6EB0(M721_WORK *work)
{
    HuVecF pos;
    HuVecF pos2d;
    float z;
    float panScale;
    float volScale;
    float x;
    s32 i;
    s32 pan;
    s32 panMin = 48;
    s32 volMin;
    s32 vol;
    s32 panMax = 80;
    s32 volMax;

    panScale = 576.0f / (panMax - panMin);
    volMin = 104;
    volMax = 127;
    volScale = 1200.0f / (volMax - volMin);
    for (i = 0; i < 4; i++) {
        pos = Hu3DData[work->player[i].model].pos;
        Hu3D3Dto2D(&pos, HU3D_CAM0, &pos2d);
        pos2d.x = (pos2d.x < 0.0f) ? 0.0f : pos2d.x;
        pos2d.x = (pos2d.x > 576.0f) ? 576.0f : pos2d.x;
        pos2d.y = (pos2d.y < 0.0f) ? 0.0f : pos2d.y;
        pos2d.y = (pos2d.y > 480.0f) ? 480.0f : pos2d.y;
        x = pos2d.x;
        pan = panMin + (s32)(x / panScale);
        CharModelVoicePanSet(work->player[i].charNo, pan);
        z = 600.0f + pos.z;
        if (z < 0.0f) {
            z = 0.0f;
        }
        else if (z > 1200.0f) {
            z = 1200.0f;
        }
        vol = volMin + (s32)(z / volScale);
        CharModelVoiceVolSet(work->player[i].charNo, vol);
    }
}
