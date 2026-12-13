#include "math.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "REL/m729dll.h"

void fn_1_D8(s16 mode, s16 frameNo);
void fn_1_16C(s16 mode, s16 frameNo);
void fn_1_854(s16 mode, s16 frameNo);
void fn_1_8D8(s16 mode, s16 frameNo);
void fn_1_9D4(s16 mode, s16 frameNo);
void fn_1_B28(s16 mode, s16 frameNo);
void fn_1_DE4(s16 mode, s16 frameNo);
void fn_1_1098(s16 mode, s16 frameNo);
void fn_1_10D8(s16 mode, s16 frameNo);
void fn_1_1124(M729_GAME *work);
void fn_1_1560(M729_GAME *work);
void fn_1_1794(HUMC_RESPONSE *resp);
void fn_1_184C(M729_GAME *work);
void fn_1_18C8(M729_GAME *work);
void fn_1_193C(M729_GAME *work);
void fn_1_1980(M729_GAME *work);
void fn_1_19C8(M729_GAME *work);
void fn_1_1C54(M729_GAME *work);
void fn_1_1EE8(M729_GAME *work);
s32 fn_1_1FB8(M729_GAME *work);
void fn_1_2074(M729_GAME *work);
void fn_1_21B4(M729_GAME *work);
void fn_1_22F4(M729_GAME *work);
void fn_1_2398(M729_GAME *work);
void fn_1_2924(void);
void fn_1_2B10(M729_GAME *work);
void fn_1_2E18(M729_GAME *work, s16 no);
void fn_1_2CDC(M729_GAME *work, s16 no);
void fn_1_427C(M729_GAME *work, s16 no);
void fn_1_3160(M729_GAME *work, M729_OBJ2 *obj);
void fn_1_37D4(M729_GAME *work, M729_OBJ2 *obj);
void fn_1_4434(M729_GAME *work, s16 no);
s32 fn_1_8E88(s32 seNo, s16 mdlId, s16 camNo);
void fn_1_51E0(M729_GAME *work, s16 no);
void fn_1_5628(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
void fn_1_5B20(M729_GAME *work, s16 no);
void fn_1_5C14(M729_GAME *work, s16 no);
void fn_1_5E00(M729_GAME *work, s16 no);
void fn_1_4720(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
void fn_1_3B54(M729_GAME *work);
void fn_1_3C34(M729_GAME *work);
void fn_1_4884(M729_GAME *work);
void fn_1_4BE4(M729_GAME *work);
void fn_1_5EE8(M729_GAME *work);
void fn_1_61F8(M729_GAME *work);
int fn_1_74C8(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_9328(M729_GAME *game, M729_COM *com);
void fn_1_9370(M729_GAME *game);
void fn_1_735C(M729_GAME *work);
s32 fn_1_603C(M729_GAME *work, s16 no);
void fn_1_C3F8(M729_GAME *game, M729_COM *com);
void fn_1_77A8(M729_GAME *work, M729_PLAYER *player);
void fn_1_76F4(M729_GAME *work, M729_PLAYER *player);
s32 fn_1_760C(M729_GAME *work, M729_PLAYER *player, s16 no);
void fn_1_C36C(M729_GAME *game, M729_COM *com);
void fn_1_6B00(M729_GAME *work);
void fn_1_73F4(M729_GAME *work);
void fn_1_7824(M729_GAME *work);
float fn_1_8684(s32 time, s32 max);
float fn_1_86DC(s32 time, s32 max);
float fn_1_878C(s32 time, s32 max);
float fn_1_882C(s32 time, s32 max);
HuVecF fn_1_88EC(float t, HuVecF *a, HuVecF *b);
void fn_1_902C(M729_GAME *work);

MGSEQ_PARAM lbl_1_data_0 = { 30, 2, fn_1_D8, fn_1_16C, fn_1_854, fn_1_8D8, fn_1_9D4, fn_1_B28, fn_1_DE4, fn_1_1098, fn_1_10D8 };
char lbl_1_data_28[] = "/mic/ctx/m729_words";
s32 lbl_1_data_3C[14] = {
    DATA_MAKE_NUM(0x6B, 0x00), DATA_MAKE_NUM(0x6B, 0x01), DATA_MAKE_NUM(0x6B, 0x02), DATA_MAKE_NUM(0x6B, 0x03),
    DATA_MAKE_NUM(0x6B, 0x06), DATA_MAKE_NUM(0x6B, 0x07), DATA_MAKE_NUM(0x6B, 0x08), DATA_MAKE_NUM(0x6B, 0x09),
    DATA_MAKE_NUM(0x6B, 0x10), DATA_MAKE_NUM(0x6B, 0x0B), DATA_MAKE_NUM(0x6B, 0x14), DATA_MAKE_NUM(0x6B, 0x16),
    DATA_MAKE_NUM(0x6B, 0x17), DATA_MAKE_NUM(0x6B, 0x0A),
};
s32 lbl_1_data_74[8][2] = {
    { 9, DATA_MAKE_NUM(0x6B, 0x0C) }, { 9, DATA_MAKE_NUM(0x6B, 0x0D) }, { 9, DATA_MAKE_NUM(0x6B, 0x0E) },
    { 9, DATA_MAKE_NUM(0x6B, 0x0F) }, { 8, DATA_MAKE_NUM(0x6B, 0x11) }, { 8, DATA_MAKE_NUM(0x6B, 0x12) },
    { 8, DATA_MAKE_NUM(0x6B, 0x13) }, { 10, DATA_MAKE_NUM(0x6B, 0x15) },
};

HU3D_PARMAN_PARAM lbl_1_data_B4 = { 75, 0, 4.0f, 30.0f, 15.0f, { 0.0f, 0.0f, 0.0f }, 2.0f, 1.01f, 75.0f, 0.99f, 2,
    { { 0x30, 0x30, 0x08, 0xFF }, { 0x40, 0x30, 0x08, 0xFF }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } } };

M729_GAME lbl_1_bss_10;
s32 lbl_1_bss_C;
s32 lbl_1_bss_8;
s16 lbl_1_bss_0[4];

void ObjectSetup(void)
{
    lbl_1_bss_10.objman = MgActorObjectSetup();
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_D8(s16 mode, s16 frameNo)
{
    M729_GAME *work = &lbl_1_bss_10;

    fn_1_1124(work);
    fn_1_19C8(work);
    fn_1_1560(work);
    fn_1_1C54(work);
    fn_1_6B00(work);
    fn_1_2B10(work);
    fn_1_4884(work);
    fn_1_184C(work);
    work->seq.mode = 0;
    work->seq.time = 90;
    lbl_1_bss_C = -1;
    MgActorExec();
    MgSeqModeNext();
}

void fn_1_16C(s16 mode, s16 frameNo)
{
    M729_GAME *work = &lbl_1_bss_10;
    M729_SEQ *seq = &work->seq;
    s32 i;
    HuVecF pos[3];
    HuVecF target[3];
    HuVecF dir;
    HuVecF xAxis = { -1.0f, 0.0f, 0.0f };
    HuVecF yAxis = { 0.0f, 1.0f, 0.0f };
    float t;

    switch (seq->mode) {
        case 0:
            if (seq->time == 90) {
                MgSeqModeChangeOff();
            }
            seq->time--;
            if (seq->time == 60) {
                fn_1_2E18(work, 0);
            }
            if (seq->time == 0) {
                seq->mode++;
            }
            break;
        case 1:
            pos[0] = (HuVecF) { 130.0f, 140.0f, 130.0f };
            pos[1] = (HuVecF) { 0.0f, 2000.0f, 1100.0f };
            target[0] = (HuVecF) { -640.0f, 210.0f, -640.0f };
            target[1] = (HuVecF) { 0.0f, 0.0f, -135.0f };
            t = fn_1_882C(seq->time, 60);
            pos[2] = fn_1_88EC(t, &pos[0], &pos[1]);
            target[2] = fn_1_88EC(t, &target[0], &target[1]);
            PSVECSubtract(&pos[2], &target[2], &dir);
            work->camera.zoom = PSVECMag(&dir);
            PSVECNormalize(&dir, &dir);
            work->camera.center = target[2];
            work->camera.rot.x = 180.0f * acosf(PSVECDotProduct(&yAxis, &dir)) / M_PI - 90.0;
            work->camera.rot.y = 180.0f * acosf(PSVECDotProduct(&xAxis, &dir)) / M_PI - 90.0;
            work->camera.rot.z = 0.0f;
            omCameraViewSetMulti(HU3D_CAM0, &work->camera);
            seq->time++;
            if (seq->time > 60) {
                for (i = 0; i < 3; i++) {
                    work->unk1E8[i]->mgp->actor->gravity = work->unk1E8[i]->unk3C;
                    seq->time = 90;
                }
                seq->mode++;
            }
            break;
        case 2:
            seq->time--;
            t = (1000.0f - work->unk1E8[0]->mgp->actor->pos.y) / 950.0f;
            if (t < 0.0f) {
                t = 0.0f;
            }
            Hu3DShadowMultiTPLvlSet(0.3f * t, HU3D_CAM0);
            if (seq->time == 0) {
                for (i = 0; i < 3; i++) {
                    seq->scale[i] = work->unk1E8[i]->mgp->actor->rotY;
                    seq->motNo[i] = work->unk1E8[i]->mgp->omObj->mtnId[0];
                    work->unk1E8[i]->mgp->omObj->mtnId[0] = work->unk1E8[i]->mgp->omObj->mtnId[1];
                    CharMotionShiftSet(work->unk1E8[i]->charNo, work->unk1E8[i]->mot[5], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                }
                Hu3DShadowMultiTPLvlSet(0.3f, HU3D_CAM0);
                seq->time = 30;
                seq->mode++;
            }
            break;
        case 3:
            seq->time--;
            t = fn_1_8684(seq->time, 30);
            for (i = 0; i < 3; i++) {
                work->unk1E8[i]->mgp->actor->rotY = seq->scale[i] * t;
            }
            if (seq->time == 0) {
                for (i = 0; i < 3; i++) {
                    work->unk1E8[i]->mgp->omObj->mtnId[0] = seq->motNo[i];
                    CharMotionShiftSet(work->unk1E8[i]->charNo, work->unk1E8[i]->mot[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                }
                seq->mode++;
            }
            break;
        case 4:
            seq->mode = 0;
            seq->time = 0;
            MgSeqModeChangeOn();
            MgSeqModeNext();
            break;
    }
    fn_1_3C34(work);
    MgActorExec();
    fn_1_902C(work);
}

void fn_1_854(s16 mode, s16 frameNo)
{
    M729_GAME *work = &lbl_1_bss_10;
    M729_SEQ *seq = &work->seq;

    if (lbl_1_bss_C == -1) {
        lbl_1_bss_C = HuAudBGMPlay(0x39);
    }
    switch (seq->mode) {
        case 0:
        case 1:
        case 2:
            break;
    }
    fn_1_3C34(work);
    fn_1_902C(work);
}

void fn_1_8D8(s16 mode, s16 frameNo)
{
    M729_GAME *work = &lbl_1_bss_10;
    s32 i;

    if (frameNo == 0) {
        fn_1_4BE4(work);
        fn_1_1EE8(work);
        for (i = 0; i < 3; i++) {
            MgPlayerAttrReset(work->unk1E8[i]->mgp, MGPLAYER_ATTR_COMSTK);
        }
        fn_1_18C8(work);
        work->winF = 1;
    }
    for (i = 0; i < 3; i++) {
        if (work->unk1E8[i]->unk48 == 0) {
            break;
        }
    }
    if (i == 3) {
        MgSeqModeNext();
    }
    fn_1_2398(work);
    fn_1_3C34(work);
    fn_1_61F8(work);
    fn_1_73F4(work);
    fn_1_7824(work);
    fn_1_902C(work);
    MgActorExec();
}

void fn_1_9D4(s16 mode, s16 frameNo)
{
    M729_GAME *work = &lbl_1_bss_10;
    M729_SEQ *seq = &work->seq;
    s32 i;

    if (lbl_1_bss_C != -1) {
        HuAudSStreamFadeOut(lbl_1_bss_C, 1000);
        lbl_1_bss_C = -1;
    }
    fn_1_193C(work);
    fn_1_2074(work);
    if ((u32)MgSeqTimerValueGet() == 0) {
        fn_1_3B54(work);
    }
    fn_1_5EE8(work);
    for (i = 0; i < 3; i++) {
        if (work->unk1E8[i]->unk48 == 0) {
            MgPlayerAttrSet(work->unk1E8[i]->mgp, MGPLAYER_ATTR_COMSTK);
        }
    }
    CharMotionShiftSet(work->unk1E4->charNo, work->unk1E4->mot[5], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    fn_1_2398(work);
    fn_1_3C34(work);
    fn_1_61F8(work);
    fn_1_73F4(work);
    fn_1_7824(work);
    MgActorExec();
    fn_1_902C(work);
    MgSeqModeNext();
}

void fn_1_B28(s16 mode, s16 frameNo)
{
    M729_GAME *work = &lbl_1_bss_10;
    M729_SEQ *seq = &work->seq;
    s32 i;
    s32 flag;
    s32 winF;
    s32 no0;
    s32 no1;
    s32 no2;
    s32 no3;

    flag = 0;
    if (frameNo <= 30) {
        Hu3DModelRotSet(work->unk1E4->mdlId, 0.0f, 90.0f - 45.0f * fn_1_8684(frameNo, 30), 0.0f);
        if (frameNo == 30) {
            CharMotionShiftSet(work->unk1E4->charNo, work->unk1E4->mot[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        }
    }
    if (frameNo >= 180) {
        for (i = 0; i < 3; i++) {
            if (work->unk1E8[i]->unk18 == 0) {
                break;
            }
        }
        if (i == 3) {
            flag = 1;
        }
    }
    if (flag == 1) {
        for (i = 0; i < 3; i++) {
            if (work->unk1E8[i]->unk48 == 0) {
                break;
            }
        }
        if (i == 3) {
            winF = 0;
        }
        else {
            winF = 1;
        }
        work->winF = winF;
        if (work->winF == 0) {
            MgSeqWinSet(work->unk1E4->charNo, -1, -1, -1);
            no0 = work->unk1E4->no;
            if (!_CheckFlag(FLAG_MG_CIRCUIT)) {
                GwPlayer[no0].unk32 = 10;
            }
        }
        else {
            MgSeqWinSet(work->unk1E8[0]->charNo, work->unk1E8[1]->charNo, work->unk1E8[2]->charNo, -1);
            no1 = work->unk1E8[0]->no;
            if (!_CheckFlag(FLAG_MG_CIRCUIT)) {
                GwPlayer[no1].unk32 = 10;
            }
            no2 = work->unk1E8[1]->no;
            if (!_CheckFlag(FLAG_MG_CIRCUIT)) {
                GwPlayer[no2].unk32 = 10;
            }
            no3 = work->unk1E8[2]->no;
            if (!_CheckFlag(FLAG_MG_CIRCUIT)) {
                GwPlayer[no3].unk32 = 10;
            }
        }
        MgSeqModeNext();
    }
    fn_1_2398(work);
    fn_1_3C34(work);
    fn_1_61F8(work);
    fn_1_7824(work);
    fn_1_902C(work);
    MgActorExec();
}

void fn_1_DE4(s16 mode, s16 frameNo)
{
    M729_GAME *work = &lbl_1_bss_10;
    M729_SEQ *seq = &work->seq;
    s32 i;
    HuVecF pos;

    if (frameNo == 0) {
        seq->mode = 0;
        seq->time = 120;
    }
    switch (seq->mode) {
        case 0:
            if (work->winF == 0) {
                CharMotionShiftSet(work->unk1E4->charNo, work->unk1E4->mot[3], 0.0f, 8.0f, 0);
                Hu3DMotionShiftSet(work->stage.mdlIdA, work->stage.mot[1], 0.0f, 8.0f, 0);
                for (i = 0; i < 3; i++) {
                    if (work->unk1E8[i]->unk48 == 0) {
                        CharMotionShiftSet(work->unk1E8[i]->charNo, work->unk1E8[i]->mot[4], 0.0f, 8.0f, 0);
                    }
                }
            }
            else {
                CharMotionShiftSet(work->unk1E4->charNo, work->unk1E4->mot[4], 0.0f, 8.0f, 0);
                Hu3DMotionShiftSet(work->stage.mdlIdA, work->stage.mot[2], 0.0f, 8.0f, 0);
                for (i = 0; i < 3; i++) {
                    if (work->unk1E8[i]->unk48 == 0) {
                        CharMotionShiftSet(work->unk1E8[i]->charNo, work->unk1E8[i]->mot[3], 0.0f, 8.0f, 0);
                    }
                }
            }
            seq->mode++;
            break;
        case 1:
            if (work->winF == 1 && frameNo > 50 && frameNo < 65) {
                Hu3DModelPosGet(work->stage.mdlIdA, &pos);
                pos.z -= 2.0f;
                Hu3DModelPosSetV(work->stage.mdlIdA, &pos);
            }
            break;
    }
    fn_1_3C34(work);
    fn_1_7824(work);
    fn_1_902C(work);
    MgActorExec();
}

void fn_1_1098(s16 mode, s16 frameNo)
{
    M729_GAME *work = &lbl_1_bss_10;

    fn_1_3C34(work);
    fn_1_902C(work);
    MgActorExec();
}

void fn_1_10D8(s16 mode, s16 frameNo)
{
    M729_GAME *work = &lbl_1_bss_10;

    HuAudAllStop();
    Hu3DModelAllKill();
    Hu3DLightAllKill();
    fn_1_1980(work);
    omOvlReturnEx(1, 1);
}

void fn_1_1124(M729_GAME *work)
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
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 35.0f, 20.0f, 30000.0f, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(HU3D_CAM0, 0, 0, 640, 480);
    obj = omAddObjEx(work->objman, 0x7FDA, 0, 0, -1, omOutViewMulti);
    omOutViewMultiCntSet(obj, 1);
    {
        HuVecF tmp = { 130.0f, 140.0f, 130.0f };
        HuVecF *tmpP = &tmp;
        camPos = *tmpP;
    }
    {
        HuVecF tmp = { -640.0f, 210.0f, -640.0f };
        HuVecF *tmpP = &tmp;
        camTarget = *tmpP;
    }
    PSVECSubtract(&camPos, &camTarget, &dir);
    work->camera.zoom = PSVECMag(&dir);
    PSVECNormalize(&dir, &dir);
    work->camera.center = camTarget;
    work->camera.rot.x = 180.0f * acosf(PSVECDotProduct(&yAxis, &dir)) / M_PI - 90.0;
    work->camera.rot.y = 180.0f * acosf(PSVECDotProduct(&xAxis, &dir)) / M_PI - 90.0;
    work->camera.rot.z = 0.0f;
    omCameraViewSetMulti(HU3D_CAM0, &work->camera);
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

void fn_1_1560(M729_GAME *work)
{
    {
        HuVecF tmp = { 0.0f, 350.0f, 0.0f };
        HuVecF *tmpP = &tmp;
        work->lightPos = *tmpP;
    }
    {
        HuVecF tmp = { 0.0f, -1.0f, 1.0f };
        HuVecF *tmpP = &tmp;
        work->lightDir = *tmpP;
    }
    {
        GXColor tmp = { 0x7F, 0x33, 0x26, 0x00 };
        GXColor *tmpP = &tmp;
        work->lightColor = *tmpP;
    }
    PSVECNormalize(&work->lightDir, &work->lightDir);
    work->light[0] = Hu3DGLightCreateV(&work->lightPos, &work->lightDir, &work->lightColor);
    Hu3DGLightPointSet(work->light[0], 500.0f, 0.5f, GX_DA_MEDIUM);
    Hu3DGLightStaticSet(work->light[0], TRUE);
    {
        HuVecF tmp = { 0.0f, 3200.0f, 4000.0f };
        HuVecF *tmpP = &tmp;
        work->lightPos = *tmpP;
    }
    {
        HuVecF tmp = { 0.0f, -1.6f, -2.0f };
        HuVecF *tmpP = &tmp;
        work->lightDir = *tmpP;
    }
    {
        GXColor tmp = { 0x7F, 0x7F, 0x7F, 0x00 };
        GXColor *tmpP = &tmp;
        work->lightColor = *tmpP;
    }
    PSVECNormalize(&work->lightDir, &work->lightDir);
    work->light[1] = Hu3DGLightCreateV(&work->lightPos, &work->lightDir, &work->lightColor);
    Hu3DGLightStaticSet(work->light[1], TRUE);
}

void fn_1_1794(HUMC_RESPONSE *resp)
{
    M729_GAME *work = &lbl_1_bss_10;

    if (resp->result != 0 || resp->nbrWords == 0) {
        return;
    }
    if (resp->conf >= 3000) {
        switch (resp->itemP[0]) {
            case 0:
                fn_1_6FE8(work, 1);
                break;
            case 1:
                fn_1_6FE8(work, 2);
                break;
            case 2:
                fn_1_6FE8(work, 3);
                break;
        }
    }
}

void fn_1_184C(M729_GAME *work)
{
    if (work->unk1E4->com->type == 0) {
        work->mcInit = HuMCInit(0);
        HuMCConfThresholdSet(100);
        HuMCSelWinCreate(HUMC_SEL_POS_LEFT, HUMC_SEL_POS_TOP);
        work->ctxId = HuMCContextCreate(lbl_1_data_28);
    }
}

void fn_1_18C8(M729_GAME *work)
{
    if (work->unk1E4->com->type == 0) {
        HuMCSelWinItemSet(0x2D000D, 3, work->unk1E4->padNo);
        HuMCListenerCreate(work->ctxId, fn_1_1794, work->unk1E4->padNo);
    }
}

void fn_1_193C(M729_GAME *work)
{
    if (work->unk1E4->com->type == 0) {
        HuMCSelWinKill();
        HuMCListenerKill();
    }
}

void fn_1_1980(M729_GAME *work)
{
    if (work->unk1E4->com->type == 0) {
        HuMCContextKill(work->ctxId);
        HuMCClose();
    }
}

void fn_1_19C8(M729_GAME *work)
{
    s32 i;
    s16 mdlId;

    for (i = 0; i < 14; i++) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_3C[i], HU_MEMNUM_OVL, HEAP_MODEL));
        work->mdlId[i] = mdlId;
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
        Hu3DModelCameraSet(mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    }
    for (i = 0; i < 8; i++) {
        work->mot[i] = Hu3DJointMotion(work->mdlId[lbl_1_data_74[i][0]], HuDataSelHeapReadNum(lbl_1_data_74[i][1], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    for (i = 0; i < 2; i++) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x6B, 0x04) + i, HU_MEMNUM_OVL, HEAP_MODEL));
        work->colMdlId[i] = mdlId;
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    }
    MgActorColMapInit(work->colMdlId, 2, 20);
}

void fn_1_1C54(M729_GAME *work)
{
    M729_STAGE *stage = &work->stage;
    s16 mdlId;
    MGACTOR_PARAM param;
    HuVecF pos = { 0.0f, 200.0f, -690.0f };

    stage->mdlId[0] = work->mdlId[1];
    stage->mdlId[1] = work->colMdlId[0];
    stage->mdlId[2] = work->mdlId[3];
    stage->mdlId[3] = work->mdlId[2];
    stage->flag = 1;
    stage->rotVel = 0.0f;
    stage->rot = 0.0f;
    stage->wait = 0;
    stage->unk24 = 0;
    Hu3DModelAttrReset(work->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(work->mdlId[0], HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(work->mdlId[0], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(stage->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(stage->mdlId[2], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(stage->mdlId[3], HU3D_ATTR_DISPOFF);
    Hu3DModelShadowMapSet(stage->mdlId[0]);
    mdlId = work->mdlId[9];
    stage->mdlIdA = mdlId;
    stage->mot = &work->mot[0];
    Hu3DModelPosSetV(mdlId, &pos);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DMotionSet(mdlId, stage->mot[0]);
    mdlId = work->mdlId[6];
    stage->mdlIdB = mdlId;
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DMotionTimeSet(mdlId, 8.0f);
    fn_1_2924();
    stage->mdlIdC = Hu3DModelLink(work->mdlId[6]);
    Hu3DModelAttrSet(stage->mdlIdC, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(stage->mdlIdC, HU3D_MOTATTR_PAUSE);
    param.height = 150.0f;
    param.radius = 83.333336f;
    param.param = 11;
    param.type = 2;
    param.attr = 2;
    param.narrowHook = NULL;
    param.correctHookParam = 0;
    param.correctHook = NULL;
    stage->actor = MgActorCreate(&param, stage->mdlIdC);
    pos.y = 0.0f;
    MgActorPosSet(stage->actor, &pos);
    stage->actor->gravity = 0.0f;
}

void fn_1_1EE8(M729_GAME *work)
{
    M729_STAGE *stage = &work->stage;

    stage->mode = 1;
    stage->wait = 16;
    Hu3DMotionTimeSet(stage->mdlIdB, 8.0f);
    Hu3DMotionStartEndSet(stage->mdlIdB, 0.0f, 15.0f);
    Hu3DModelAttrSet(stage->mdlIdB, HU3D_MOTATTR_PAUSE);
    Hu3DMotionShiftSet(stage->mdlIdA, stage->mot[3], 8.0f, 8.0f, HU3D_MOTATTR_PAUSE);
    lbl_1_bss_8 = HuAudFXPlay(0x5D6);
    HuAudFXPlay(0x5DB);
}

#pragma auto_inline on
s32 fn_1_1FB8(M729_GAME *work)
{
    M729_STAGE *stage = &work->stage;

    if (stage->mode == 2) {
        stage->mode = 3;
        stage->wait = 8;
        stage->flag ^= 1;
        if (stage->flag == 0) {
            Hu3DModelAttrSet(stage->mdlIdA, HU3D_MOTATTR_REV);
            Hu3DModelAttrSet(stage->mdlIdB, HU3D_MOTATTR_REV);
        }
        else {
            Hu3DModelAttrReset(stage->mdlIdA, HU3D_MOTATTR_REV);
            Hu3DModelAttrReset(stage->mdlIdB, HU3D_MOTATTR_REV);
        }
        HuAudFXPlay(0x5DB);
        return 1;
    }
    return 0;
}

void fn_1_2074(M729_GAME *work)
{
    M729_STAGE *stage = &work->stage;

    stage->mode = 4;
    if (stage->flag != 0) {
        Hu3DMotionStartEndSet(stage->mdlIdB, 8.0f, 15.0f);
        Hu3DMotionStartEndSet(stage->mdlIdA, 8.0f, 15.0f);
        Hu3DModelAttrSet(stage->mdlIdB, HU3D_MOTATTR_REV);
        Hu3DModelAttrSet(stage->mdlIdA, HU3D_MOTATTR_REV);
    }
    else {
        Hu3DMotionStartEndSet(stage->mdlIdB, 0.0f, 8.0f);
        Hu3DMotionStartEndSet(stage->mdlIdA, 0.0f, 8.0f);
        Hu3DModelAttrReset(stage->mdlIdB, HU3D_MOTATTR_REV);
        Hu3DModelAttrReset(stage->mdlIdA, HU3D_MOTATTR_REV);
    }
    Hu3DMotionSpeedSet(stage->mdlIdA, 0.5f);
    Hu3DMotionSpeedSet(stage->mdlIdB, 0.5f);
    stage->wait = 16;
    HuAudFXPlay(0x5DB);
}

void fn_1_21B4(M729_GAME *work)
{
    M729_STAGE *stage = &work->stage;

    stage->rot += stage->rotVel;
    while (stage->rot >= 180.0f) {
        stage->rot -= 360.0f;
    }
    while (stage->rot < -180.0f) {
        stage->rot += 360.0f;
    }
    Hu3DModelRotSet(stage->mdlId[0], 0.0f, stage->rot, 0.0f);
    Hu3DModelRotSet(stage->mdlId[1], 0.0f, stage->rot, 0.0f);
    Hu3DModelRotSet(stage->mdlId[2], 0.0f, -stage->rot, 0.0f);
    Hu3DModelRotSet(stage->mdlId[3], 0.0f, stage->rot, 0.0f);
}

void fn_1_22F4(M729_GAME *work)
{
    M729_STAGE *stage = &work->stage;
    MGACTOR *actor;
    s32 i;
    float rotY;

    for (i = 0; i < 3; i++) {
        actor = work->unk1E8[i]->mgp->actor;
        if (actor->colGroundAttr & 0x407F) {
            MgActorRotYGet(actor, &rotY);
            rotY += stage->rotVel;
            MgActorRotYSet(actor, rotY);
        }
    }
}

void fn_1_2398(M729_GAME *work)
{
    M729_STAGE *stage = &work->stage;
    float scale;

    switch (stage->mode) {
        case 0:
            break;
        case 1:
            if (stage->mot[3] == Hu3DMotionIDGet(stage->mdlIdA)) {
                if (stage->wait > 16) {
                    stage->wait--;
                }
                else if (stage->wait == 16) {
                    Hu3DModelAttrReset(stage->mdlIdB, HU3D_MOTATTR_REV);
                    Hu3DModelAttrReset(stage->mdlIdA, HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrReset(stage->mdlIdB, HU3D_MOTATTR_PAUSE);
                    Hu3DMotionSpeedSet(stage->mdlIdA, 0.5f);
                    Hu3DMotionSpeedSet(stage->mdlIdB, 0.5f);
                    stage->wait--;
                }
                else {
                    stage->wait--;
                    stage->rotVel = (2.0 / M_PI) * fn_1_8684(16 - stage->wait, 16);
                    if (stage->wait == 0) {
                        stage->mode = 2;
                        Hu3DMotionSpeedSet(stage->mdlIdA, 1.0f);
                        Hu3DMotionSpeedSet(stage->mdlIdB, 1.0f);
                        Hu3DMotionStartEndSet(stage->mdlIdA, 0.0f, 15.0f);
                        Hu3DMotionStartEndSet(stage->mdlIdB, 0.0f, 15.0f);
                    }
                }
            }
            break;
        case 2:
            scale = 0.98f - 0.02 * sin(M_PI * (360.0f * fn_1_8684(stage->unk24, 90)) / 180.0);
            Hu3DModelScaleSet(stage->mdlIdA, 1.0f, scale, 1.0f);
            if (stage->unk24 < 90) {
                stage->unk24++;
            }
            else {
                stage->unk24 = 0;
            }
            break;
        case 3:
            stage->wait--;
            stage->rotVel = (4.0 / M_PI) * fn_1_8684(stage->wait, 16);
            stage->rotVel = (stage->flag == 0) ? -(2.0 / M_PI) + stage->rotVel : (2.0 / M_PI) - stage->rotVel;
            if (stage->wait == 0) {
                stage->mode = 2;
            }
            break;
        case 4:
            if (stage->wait > 0) {
                stage->wait--;
                stage->rotVel = (2.0 / M_PI) * fn_1_8684(stage->wait, 16);
            }
            else if (Hu3DMotionEndCheck(stage->mdlIdB) == 1) {
                if (stage->wait != 0) {
                    stage->wait--;
                }
                else {
                    Hu3DMotionShiftSet(stage->mdlIdA, stage->mot[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                    Hu3DMotionSpeedSet(stage->mdlIdA, 1.0f);
                    stage->mode = 0;
                }
                if (lbl_1_bss_8 != -1) {
                    HuAudFXStop(lbl_1_bss_8);
                    lbl_1_bss_8 = -1;
                }
            }
            break;
    }
    if (stage->mode != 0) {
        fn_1_21B4(work);
        fn_1_22F4(work);
    }
}
#pragma auto_inline reset

void fn_1_2924(void)
{
    HuVecF pos[4] = {
        { 265.0f, 410.0f, -610.0f },
        { 610.0f, 410.0f, -270.0f },
        { -265.0f, 410.0f, -610.0f },
        { -610.0f, 410.0f, -270.0f },
    };
    ANIMDATA *anim;
    s32 i;

    Hu3DParManInit();
    anim = HuSprAnimRead(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x6B, 0x18), HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 0; i < 4; i++) {
        lbl_1_bss_0[i] = Hu3DParManCreate(anim, 300, &lbl_1_data_B4);
        Hu3DParManAttrSet(lbl_1_bss_0[i], 100);
        Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(lbl_1_bss_0[i]), 1);
        Hu3DParManRotSet(lbl_1_bss_0[i], -90.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(Hu3DParManModelIDGet(lbl_1_bss_0[i]), HU3D_CAM0);
        Hu3DModelLayerSet(Hu3DParManModelIDGet(lbl_1_bss_0[i]), 7);
        Hu3DParManPosSet(lbl_1_bss_0[i], pos[i].x, pos[i].y, pos[i].z);
    }
}

void fn_1_2B10(M729_GAME *work)
{
    M729_OBJ2 *obj;
    s16 mdlId;
    s32 i;

    for (i = 0; i < 2; i++) {
        obj = &work->obj2[i];
        obj->idx = i;
        obj->actor = NULL;
        mdlId = (i == 0) ? work->mdlId[8] : Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_3C[8], HU_MEMNUM_OVL, HEAP_MODEL));
        obj->mdlId = mdlId;
        obj->mot = &work->mot[0];
        Hu3DModelScaleSet(mdlId, 1.25f, 1.25f, 1.25f);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        mdlId = Hu3DModelLink(work->mdlId[7]);
        obj->mdlId2 = mdlId;
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, (i == 1) ? 0.0f : 90.0f, 0.0f);
        obj->anim = HuSprAnimRead(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x6B, 0x18), HU_MEMNUM_OVL, HEAP_MODEL));
        fn_1_427C(work, i);
        fn_1_2CDC(work, i);
    }
}

#pragma auto_inline on
void fn_1_2CDC(M729_GAME *work, s16 no)
{
    M729_OBJ2 *obj = &work->obj2[no];
    HuVecF pos[2] = { { -650.0f, 0.0f, -650.0f }, { 650.0f, 0.0f, -650.0f } };
    float rot[2] = { 45.0f, -45.0f };

    obj->type = 0;
    obj->pos = pos[no];
    obj->rot = rot[no];
    Hu3DModelPosSetV(obj->mdlId, &obj->pos);
    Hu3DModelRotSet(obj->mdlId, 0.0f, obj->rot, 0.0f);
    Hu3DMotionSet(obj->mdlId, obj->mot[4]);
    Hu3DModelAttrSet(obj->mdlId, HU3D_MOTATTR_LOOP);
    obj->timer = frandmod(300) + 120;
}

void fn_1_2E18(M729_GAME *work, s16 no)
{
    M729_OBJ2 *obj = &work->obj2[no];

    obj->type = 1;
    Hu3DMotionShiftSet(obj->mdlId, obj->mot[6], 0.0f, 8.0f, 0);
    Hu3DModelAttrReset(obj->mdlId, HU3D_MOTATTR_LOOP);
    obj->unk5C = 15;
}

s16 fn_1_2EA4(M729_GAME *work)
{
    s16 no = -1;
    s16 i;

    for (i = 0; i < 2; i++) {
        if (work->obj2[i].type >= 2 && work->obj2[i ^ 1].type < 2) {
            no = i ^ 1;
            break;
        }
    }
    if (no == -1 && work->obj2[0].type < 2 && work->obj2[1].type < 2) {
        no = (frandmod(10) < 5) ? 0 : 1;
    }
    return no;
}

s32 fn_1_2F88(M729_GAME *work)
{
    M729_OBJ2 *obj;
    s16 no;

    if ((u32)MgSeqTimerValueGet() < 60) {
        return 0;
    }
    no = fn_1_2EA4(work);
    if (no != -1) {
        obj = &work->obj2[no];
        obj->type = 2;
        Hu3DMotionStartEndSet(obj->mdlId2, 0.0f, 14.0f);
        Hu3DMotionTimeSet(obj->mdlId2, 0.0f);
        Hu3DModelAttrReset(obj->mdlId2, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(obj->mdlId2, HU3D_MOTATTR_PAUSE);
        HuAudFXPlay((no == 0) ? 0x5DC : 0x5DD);
        return 1;
    }
    return 0;
}

void fn_1_3118(M729_GAME *work, M729_OBJ2 *obj)
{
    if (Hu3DMotionEndCheck(obj->mdlId2) == 1) {
        fn_1_3160(work, obj);
    }
}

void fn_1_3160(M729_GAME *work, M729_OBJ2 *obj)
{
    Mtx mtx;

    obj->timer = 15;
    obj->type = 3;
    obj->mode = 0;
    {
        HuVecF tmp = { 0.0f, 0.0f, 13.333333f };
        HuVecF *tmpP = &tmp;
        obj->vel = *tmpP;
    }
    PSMTXRotRad(mtx, 'Y', 0.017453292f * obj->rot);
    PSMTXMultVec(mtx, &obj->vel, &obj->vel);
    Hu3DMotionSet(obj->mdlId, obj->mot[5]);
    Hu3DModelAttrSet(obj->mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelShadowSet(obj->mdlId);
    fn_1_37D4(work, obj);
}

void fn_1_324C(M729_GAME *work, M729_OBJ2 *obj)
{
    HuVecF dest[2] = { { 700.0f, 0.0f, 700.0f }, { -700.0f, 0.0f, 700.0f } };
    float t;
    float mag;

    switch (obj->mode) {
        case 0:
            obj->timer--;
            PSVECAdd(&obj->pos, &obj->vel, &obj->pos);
            MgActorPosSetRaw(obj->actor, &obj->pos);
            if (obj->timer == 0) {
                obj->start = obj->pos;
                obj->end.x = obj->end.z = -450.0 * sin(M_PI / 4.0);
                if (obj->idx != 0) {
                    obj->end.x = -obj->end.x;
                }
                obj->timer = 24;
                obj->mode++;
                fn_1_4434(work, obj->idx);
            }
            break;
        case 1:
            obj->timer--;
            t = fn_1_878C(24 - obj->timer, 24);
            obj->pos = fn_1_88EC(t, &obj->start, &obj->end);
            obj->pos.y = 200.0 * sin(M_PI * (180.0f * t) / 180.0);
            MgActorPosSetRaw(obj->actor, &obj->pos);
            if (obj->timer == 0) {
                fn_1_4434(work, obj->idx);
                obj->timer = 15;
                obj->mode++;
            }
            else if (obj->timer == 7) {
                Hu3DMotionStartEndSet(obj->mdlId2, 29.0f, 49.0f);
                Hu3DMotionTimeSet(obj->mdlId2, 29.0f);
                HuAudFXPlay((obj->idx == 0) ? 0x5DE : 0x5DF);
            }
            break;
        case 2:
            obj->timer--;
            t = fn_1_8684(15 - obj->timer, 15);
            PSVECAdd(&obj->pos, &obj->vel, &obj->pos);
            obj->pos.y = 50.0 * sin(M_PI * (180.0f * t) / 180.0);
            if (obj->pos.y) {
                obj->pos.y = -obj->pos.y;
            }
            MgActorPosSetRaw(obj->actor, &obj->pos);
            if (obj->timer == 0) {
                fn_1_4434(work, obj->idx);
                obj->timer = 14;
                obj->mode++;
            }
            break;
        case 3:
            PSVECAdd(&obj->pos, &obj->vel, &obj->pos);
            MgActorPosSetRaw(obj->actor, &obj->pos);
            if (obj->timer-- == 0) {
                fn_1_4434(work, obj->idx);
                obj->timer = 14;
            }
            mag = PSVECMag(&obj->pos);
            if (mag > 450.0f) {
                obj->start = obj->pos;
                obj->end = dest[obj->idx];
                obj->timer = 30;
                obj->mode++;
            }
            break;
        case 4:
            obj->timer--;
            t = fn_1_8684(30 - obj->timer, 30);
            obj->pos = fn_1_88EC(t, &obj->start, &obj->end);
            obj->pos.y = 200.0 * sin(M_PI * (180.0f * t) / 180.0);
            MgActorPosSetRaw(obj->actor, &obj->pos);
            if (obj->timer == 0) {
                obj->timer = 30;
                obj->mode++;
            }
            break;
        case 5:
            obj->timer--;
            PSVECAdd(&obj->pos, &obj->vel, &obj->pos);
            MgActorPosSetRaw(obj->actor, &obj->pos);
            if (obj->timer == 0) {
                Hu3DModelAttrSet(obj->mdlId, HU3D_ATTR_DISPOFF);
                MgPlayerColDisable(obj->actor);
                obj->actor = NULL;
                Hu3DModelShadowReset(obj->mdlId);
                obj->type = 4;
                obj->timer = 255;
            }
            break;
    }
}

int fn_1_37CC(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    return 0;
}

void fn_1_37D4(M729_GAME *work, M729_OBJ2 *obj)
{
    HuVecF pos;
    HuVecF rot;
    MGACTOR_PARAM param;

    param.height = 250.0f;
    param.radius = 125.0f;
    param.param = obj->idx + 4;
    param.type = 0;
    param.attr = 2;
    param.narrowHook = fn_1_37CC;
    param.correctHookParam = 0;
    param.correctHook = NULL;
    Hu3DModelPosGet(obj->mdlId, &pos);
    Hu3DModelRotGet(obj->mdlId, &rot);
    obj->actor = MgActorCreate(&param, obj->mdlId);
    MgActorPosSet(obj->actor, &pos);
    MgActorRotYSet(obj->actor, rot.y);
    obj->actor->gravity = 0.0f;
}

void fn_1_38A8(M729_GAME *work, M729_OBJ2 *obj)
{
    HuVecF startPos[2] = { { -800.0f, 0.0f, -800.0f }, { 800.0f, 0.0f, -800.0f } };
    HuVecF endPos[2] = { { -650.0f, 0.0f, -650.0f }, { 650.0f, 0.0f, -650.0f } };
    float rot[2] = { 45.0f, -45.0f };

    Hu3DModelAttrReset(obj->mdlId, HU3D_ATTR_DISPOFF);
    obj->type = 5;
    obj->pos = startPos[obj->idx];
    obj->rot = rot[obj->idx];
    obj->start = obj->pos;
    obj->end = endPos[obj->idx];
    Hu3DModelPosSetV(obj->mdlId, &obj->pos);
    Hu3DModelRotSet(obj->mdlId, 0.0f, obj->rot, 0.0f);
    Hu3DMotionSet(obj->mdlId, obj->mot[4]);
    Hu3DModelAttrSet(obj->mdlId, HU3D_MOTATTR_LOOP);
    obj->timer = 45;
}

void fn_1_3A40(M729_GAME *work, M729_OBJ2 *obj)
{
    float t;

    obj->timer--;
    t = fn_1_8684(45 - obj->timer, 45);
    obj->pos = fn_1_88EC(t, &obj->start, &obj->end);
    Hu3DModelPosSetV(obj->mdlId, &obj->pos);
    if (obj->timer == 0) {
        fn_1_2E18(work, obj->idx);
    }
}

void fn_1_3B54(M729_GAME *work)
{
    M729_OBJ2 *obj;
    s16 i;

    for (i = 0; i < 2; i++) {
        obj = &work->obj2[i];
        if (obj->type == 3 && obj->mode < 4) {
            if (obj->actor != NULL) {
                MgPlayerColDisable(obj->actor);
            }
            obj->type = 6;
            Hu3DMotionShiftSet(obj->mdlId, obj->mot[4], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        }
        else if (obj->type == 2) {
            obj->type = 6;
        }
    }
}

void fn_1_3C30(void)
{
}

void fn_1_3C34(M729_GAME *work)
{
    M729_OBJ2 *obj;
    s16 i;

    for (i = 0; i < 2; i++) {
        obj = &work->obj2[i];
        switch (obj->type) {
            case 0:
                if (obj->timer != 0) {
                    obj->timer--;
                    if (obj->timer == 0) {
                        fn_1_2E18(work, i);
                    }
                }
                break;
            case 1:
                if (obj->unk5C != 0) {
                    obj->unk5C--;
                    if (obj->unk5C == 0) {
                        fn_1_8E88(0x378, obj->mdlId, 1);
                    }
                }
                if (Hu3DMotionEndCheck(obj->mdlId) == 1 && obj->mot[6] == Hu3DMotionIDGet(obj->mdlId)) {
                    fn_1_2CDC(work, i);
                }
                break;
            case 2:
                fn_1_3118(work, obj);
                break;
            case 3:
                fn_1_324C(work, obj);
                break;
            case 4:
                if (obj->timer != 0) {
                    obj->timer--;
                }
                else {
                    fn_1_38A8(work, obj);
                }
                break;
            case 5:
                fn_1_3A40(work, obj);
                break;
            case 6:
                break;
        }
    }
}

void fn_1_427C(M729_GAME *work, s16 no)
{
    M729_OBJ2 *obj = &work->obj2[no];
    HU3D_MODELID mdlId;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 i;

    mdlId = Hu3DParticleCreate(obj->anim, 32);
    obj->parMdl = mdlId;
    Hu3DParticleHookSet(mdlId, fn_1_4720);
    Hu3DParticleBlendModeSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(mdlId, 1);
    particle = Hu3DData[obj->parMdl].hookData;
    particle->work = obj;
    data = particle->data;
    for (i = 0; i < 32; i++, data++) {
        data->time = 0;
        data->parManId = 0;
        data->scale = 0.0f;
        data->vel.x = data->vel.y = data->vel.z = 0.0f;
    }
    particle->dataCnt = 0;
    particle->emitCnt = 0;
}

void fn_1_4434(M729_GAME *work, s16 no)
{
    M729_OBJ2 *obj = &work->obj2[no];
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *end;
    s32 count;

    particle = Hu3DData[obj->parMdl].hookData;
    end = &particle->data[particle->maxCnt];
    count = 0;
    for (data = particle->data; data != end; data++) {
        if (data->time == 0) {
            data->pos = obj->pos;
            data->vel.x = sin(M_PI * (270.0f + 45.0f * count) / 180.0) * (4.0f + frandmod(6));
            data->vel.y = 4.0f;
            data->vel.z = cos(M_PI * (270.0f + 45.0f * count) / 180.0) * (4.0f + frandmod(6));
            {
                GXColor tmp = { 0xE0, 0xE0, 0xE0, 0x7F };
                GXColor *tmpP = &tmp;
                data->color = *tmpP;
            }
            data->zRot = 0.0f;
            data->scale = 60.0f + frandmod(50);
            data->scaleBase = data->scale;
            data->time = 1;
            count++;
            if (count == 8) {
                break;
            }
        }
    }
    fn_1_8E88(0x377, obj->mdlId, 1);
}
#pragma auto_inline reset

void fn_1_4720(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *end;
    s32 alpha;

    end = &particleP->data[particleP->maxCnt];
    for (data = particleP->data; data != end; data++) {
        if (data->time != 0) {
            data->vel.x *= 0.95f;
            data->vel.y *= 0.99f;
            data->vel.z *= 0.95f;
            PSVECAdd(&data->vel, &data->pos, &data->pos);
            alpha = data->color.a - 4.0f;
            if (alpha < 1) {
                alpha = 0;
                data->scale = 0.0f;
                data->time = 0;
            }
            data->color.a = alpha;
            data->scale = data->scaleBase;
            data->scaleBase += 1.0f;
        }
    }
    DCStoreRangeNoSync(particleP->data, particleP->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_4884(M729_GAME *work)
{
    HuVecF pos[2] = { { -730.0f, 85.0f, 0.0f }, { 730.0f, 85.0f, 0.0f } };
    float rot[2] = { 90.0f, -90.0f };
    M729_OBJ *obj;
    s32 i;
    s32 j;
    s16 mdlId;
    MGACTOR_PARAM param;

    for (i = 0; i < 2; i++) {
        obj = &work->obj[i];
        obj->idx = i;
        obj->mot = &work->mot[0];
        obj->type = 0;
        obj->rot = rot[i];
        obj->rotOfs = 0.0f;
        obj->rotVel = 0.0f;
        obj->flag = 0;
        obj->basePos = pos[i];
        obj->actor2 = NULL;
        mdlId = Hu3DModelLink(work->mdlId[10]);
        obj->mdlId = mdlId;
        Hu3DMotionSet(mdlId, obj->mot[7]);
        Hu3DModelPosSetV(mdlId, &obj->basePos);
        Hu3DModelRotSet(mdlId, 0.0f, obj->rot, 0.0f);
        Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        mdlId = Hu3DModelLink(work->mdlId[4]);
        obj->mdlId2 = mdlId;
        Hu3DModelPosSetV(mdlId, &obj->basePos);
        Hu3DModelRotSet(mdlId, 0.0f, obj->rot, 0.0f);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
        mdlId = Hu3DModelLink(work->mdlId[5]);
        obj->mdlId3 = mdlId;
        Hu3DModelPosSet(mdlId, obj->basePos.x, 0.0f, obj->basePos.z);
        Hu3DModelRotSet(mdlId, 0.0f, obj->rot, 0.0f);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        for (j = 0; j < 2; j++) {
            mdlId = Hu3DModelLink(work->mdlId[j + 11]);
            obj->mdlIdSub[j] = mdlId;
        }
        obj->anim = HuSprAnimRead(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x6B, 0x18), HU_MEMNUM_OVL, HEAP_MODEL));
        fn_1_51E0(work, i);
        param.height = 150.0f;
        param.radius = 125.0f;
        param.param = i + 9;
        param.type = 2;
        param.attr = 2;
        param.narrowHook = NULL;
        param.correctHookParam = 0;
        param.correctHook = NULL;
        obj->actor = MgActorCreate(&param, obj->mdlId2);
        MgActorPosSet(obj->actor, &obj->basePos);
        MgActorRotYSet(obj->actor, obj->rot);
        obj->actor->gravity = 0.0f;
    }
}

#pragma auto_inline on
void fn_1_4BE4(M729_GAME *work)
{
    s16 i;

    for (i = 0; i < 2; i++) {
        work->obj[i].type = 2;
    }
}

void fn_1_4C24(M729_GAME *work, s16 no)
{
    M729_OBJ *obj = &work->obj[no];

    if (obj->flag == 0) {
        if (obj->rotOfs < 37.5f) {
            if (obj->rotVel < 1.25f) {
                obj->rotVel += 0.20833333f;
            }
            else {
                obj->rotVel = 1.25f;
            }
        }
        else {
            obj->flag = 1;
        }
    }
    else if (obj->rotOfs > -37.5f) {
        if (obj->rotVel > -1.25f) {
            obj->rotVel -= 0.20833333f;
        }
        else {
            obj->rotVel = -1.25f;
        }
    }
    else {
        obj->flag = 0;
    }
    obj->rotOfs += obj->rotVel;
    obj->actor->rotY = obj->rot + obj->rotOfs;
    Hu3DModelRotSet(obj->mdlId, 0.0f, obj->rot + obj->rotOfs, 0.0f);
    Hu3DModelRotSet(obj->mdlId3, 0.0f, obj->rot - obj->rotOfs, 0.0f);
}

s32 fn_1_4DC0(M729_GAME *work)
{
    M729_OBJ *obj;
    s16 i;

    if ((u32)MgSeqTimerValueGet() < 60) {
        return 0;
    }
    if (work->obj[0].type != 2 || work->obj[1].type != 2) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        obj = &work->obj[i];
        obj->type = 3;
        obj->timer = 0;
        Hu3DModelAttrReset(obj->mdlId2, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrReset(obj->mdlId2, HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(obj->mdlId2, 0.0f);
    }
    HuAudFXPlay(0x5D7);
    HuAudFXPlay(0x5D8);
    return 1;
}

void fn_1_4EAC(M729_GAME *work, s16 no)
{
    M729_OBJ *obj = &work->obj[no];
    float rot;
    float scale;
    HuVecF pos;
    HuVecF ofs;
    Mtx mtx;

    obj->timer++;
    if (obj->timer >= 3) {
        if (obj->timer == 3) {
            rot = obj->rot + obj->rotOfs;
            obj->pos = obj->basePos;
            {
                HuVecF tmp = { 0.0f, 0.0f, 11.666667f };
                HuVecF *tmpP = &tmp;
                obj->dir = *tmpP;
            }
            PSMTXRotRad(mtx, 'Y', 0.017453292f * rot);
            PSMTXMultVec(mtx, &obj->dir, &obj->dir);
            Hu3DModelPosSetV(obj->mdlId, &obj->pos);
            Hu3DModelRotSet(obj->mdlId, 0.0f, rot, 0.0f);
            Hu3DModelAttrReset(obj->mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(obj->mdlId, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrSet(obj->mdlId, HU3D_MOTATTR_LOOP);
            Hu3DModelScaleSet(obj->mdlId, 0.1f, 0.1f, 0.1f);
            {
                HuVecF tmp = { 0.0f, 0.0f, 130.0f };
                HuVecF *tmpP = &tmp;
                ofs = *tmpP;
            }
            PSMTXRotRad(mtx, 'Y', 0.017453292f * rot);
            PSMTXMultVec(mtx, &ofs, &ofs);
            PSVECAdd(&obj->basePos, &ofs, &pos);
            Hu3DModelPosSetV(obj->mdlIdSub[0], &pos);
            Hu3DModelRotSet(obj->mdlIdSub[0], 0.0f, rot, 0.0f);
            Hu3DModelAttrReset(obj->mdlIdSub[0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(obj->mdlIdSub[0], HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrReset(obj->mdlIdSub[0], HU3D_MOTATTR_LOOP);
            Hu3DMotionTimeSet(obj->mdlIdSub[0], 0.0f);
        }
        else if (obj->timer > 3 && obj->timer < 14) {
            scale = fn_1_8684(obj->timer - 3, 10);
            Hu3DModelScaleSet(obj->mdlId, scale, scale, scale);
        }
        else if (obj->timer == 14) {
            fn_1_5B20(work, no);
            obj->type = 4;
            obj->unk5C = 0;
            Hu3DModelShadowSet(obj->mdlId);
        }
    }
    PSVECAdd(&obj->pos, &obj->dir, &obj->pos);
    if (obj->timer != 14) {
        Hu3DModelPosSetV(obj->mdlId, &obj->pos);
    }
    else {
        MgActorPosSetRaw(obj->actor2, &obj->pos);
    }
}

void fn_1_51E0(M729_GAME *work, s16 no)
{
    M729_OBJ *obj = &work->obj[no];
    HU3D_MODELID mdlId;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 i;

    mdlId = Hu3DParticleCreate(obj->anim, 20);
    obj->parMdl = mdlId;
    Hu3DParticleHookSet(mdlId, fn_1_5628);
    Hu3DParticleBlendModeSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(mdlId, 1);
    particle = Hu3DData[obj->parMdl].hookData;
    particle->work = obj;
    data = particle->data;
    for (i = 0; i < 20; i++, data++) {
        data->time = 0;
        data->parManId = 0;
        data->scale = 0.0f;
        data->vel.x = data->vel.y = data->vel.z = 0.0f;
    }
    particle->dataCnt = 0;
    particle->emitCnt = 0;
}

void fn_1_5398(M729_GAME *work, s16 no)
{
    static const HuVecF ofs1 = { 0.0f, 0.0f, 25.0f };
    static const HuVecF ofs2 = { 0.0f, 0.0f, 90.0f };
    M729_OBJ *obj = &work->obj[no];
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *end;
    Mtx mtxX;
    Mtx mtxY;
    Mtx mtx;
    HuVecF vec;

    particle = Hu3DData[obj->parMdl].hookData;
    end = &particle->data[particle->maxCnt];
    for (data = particle->data; data != end; data++) {
        if (data->time == 0) {
            PSMTXRotRad(mtxX, 'X', 0.017453292f * (frandmod(180) - 90.0f));
            PSMTXRotRad(mtxY, 'Y', 0.017453292f * (frandmod(360) - 180.0f));
            PSMTXConcat(mtxY, mtxX, mtx);
            PSMTXMultVec(mtx, &ofs1, &vec);
            PSVECAdd(&obj->pos, &vec, &vec);
            data->pos = vec;
            PSMTXRotRad(mtxY, 'Y', 0.017453292f * (obj->rot + obj->rotOfs));
            PSMTXMultVec(mtxY, &ofs2, &vec);
            PSVECSubtract(&data->pos, &vec, &data->pos);
            {
                GXColor tmp = { 0xFF, 0xFF, 0xFF, 0xC0 };
                GXColor *tmpP = &tmp;
                data->color = *tmpP;
            }
            data->zRot = frandmod(360);
            data->scale = frandmod(100) + 100;
            data->time = 1;
            data->parManId = 3;
            break;
        }
    }
}

void fn_1_5628(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *end;
    s32 alpha;

    end = &particleP->data[particleP->maxCnt];
    for (data = particleP->data; data != end; data++) {
        if (data->time != 0) {
            alpha = data->color.a;
            alpha -= data->parManId;
            if (alpha < 0) {
                alpha = 0;
                data->scale = 0.0f;
                data->time = 0;
            }
            data->color.a = alpha;
            data->zRot = 1.0f + data->zRot;
        }
    }
    DCStoreRangeNoSync(particleP->data, particleP->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_56F8(M729_GAME *work, s16 no)
{
    M729_OBJ *obj = &work->obj[no];
    HuVecF vec;
    float mag;

    PSVECAdd(&obj->pos, &obj->dir, &obj->pos);
    MgActorPosSetRaw(obj->actor2, &obj->pos);
    if (obj->unk5C++ > 14) {
        fn_1_5398(work, no);
        obj->unk5C = 0;
    }
    vec = obj->pos;
    vec.y = 0.0f;
    mag = PSVECMag(&vec);
    if (mag > 650.0f) {
        fn_1_5C14(work, no);
    }
}

int fn_1_5A30(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    M729_GAME *work = &lbl_1_bss_10;
    s16 no = a->paramB - 6;
    s32 flag = 1;
    M729_OBJ *obj = &work->obj[no];

    if (obj->type == 8) {
        return 0;
    }
    if (b->paramB >= 4) {
        if (b->paramB >= 9 && no == b->paramB - 9) {
            flag = 0;
        }
        if (b->paramB >= 6 && b->paramB < 8 && work->obj[b->paramB - 6].type == 8) {
            flag = 0;
        }
        if (flag) {
            fn_1_5C14(work, no);
        }
    }
    return 0;
}

void fn_1_5B20(M729_GAME *work, s16 no)
{
    M729_OBJ *obj = &work->obj[no];
    HuVecF pos;
    HuVecF rot;
    MGACTOR_PARAM param;

    param.height = 40.0f;
    param.radius = 70.0f;
    param.param = no + 6;
    param.type = 0;
    param.attr = 2;
    param.narrowHook = fn_1_5A30;
    param.correctHookParam = 0;
    param.correctHook = NULL;
    obj->actor2 = MgActorCreate(&param, obj->mdlId);
    Hu3DModelPosGet(obj->mdlId, &pos);
    MgActorPosSet(obj->actor2, &pos);
    Hu3DModelRotGet(obj->mdlId, &rot);
    MgActorRotYSet(obj->actor2, rot.y);
    obj->actor2->gravity = 0.0f;
}

void fn_1_5C14(M729_GAME *work, s16 no)
{
    M729_OBJ *obj = &work->obj[no];

    if (obj->type != 5) {
        obj->actor2 != NULL;
        obj->type = 5;
        Hu3DModelAttrReset(obj->mdlIdSub[1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(obj->mdlIdSub[1], HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrReset(obj->mdlIdSub[1], HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(obj->mdlIdSub[1], 8.0f);
        Hu3DMotionSpeedSet(obj->mdlIdSub[1], 0.8f);
        Hu3DModelPosSet(obj->mdlIdSub[1], obj->pos.x, 0.0f, obj->pos.z);
        obj->timer = 0;
    }
}

void fn_1_5CF8(M729_GAME *work, s16 no)
{
    M729_OBJ *obj = &work->obj[no];

    if (obj->timer == 0) {
        if (obj->actor2 != NULL) {
            MgPlayerColDisable(obj->actor2);
            fn_1_5E00(work, no);
        }
        fn_1_8E88(0x5D9, obj->mdlId, 1);
    }
    if (obj->timer == 3) {
        Hu3DModelAttrSet(obj->mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelShadowReset(obj->mdlId);
    }
    if (obj->timer == 14) {
        MgPlayerColDisable(obj->actor2);
        obj->actor2 = NULL;
    }
    if (Hu3DMotionEndCheck(obj->mdlIdSub[1]) == 1) {
        Hu3DModelAttrSet(obj->mdlIdSub[1], HU3D_ATTR_DISPOFF);
        obj->type = 6;
        obj->timer = 30;
    }
    obj->timer++;
}

int fn_1_5DF8(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    return 0;
}

void fn_1_5E00(M729_GAME *work, s16 no)
{
    M729_OBJ *obj = &work->obj[no];
    HuVecF pos;
    HuVecF rot;
    MGACTOR_PARAM param;

    param.height = 200.0f;
    param.radius = 100.0f;
    param.param = 8;
    param.type = 1;
    param.attr = 2;
    param.narrowHook = fn_1_5DF8;
    param.correctHookParam = 0;
    param.correctHook = NULL;
    obj->actor2 = MgActorCreate(&param, obj->mdlIdSub[1]);
    Hu3DModelPosGet(obj->mdlIdSub[1], &pos);
    MgActorPosSet(obj->actor2, &pos);
    Hu3DModelRotGet(obj->mdlIdSub[1], &rot);
    MgActorRotYSet(obj->actor2, rot.y);
    obj->actor2->gravity = 0.0f;
}

void fn_1_5EE8(M729_GAME *work)
{
    M729_OBJ *obj;
    s16 i;

    for (i = 0; i < 2; i++) {
        obj = &work->obj[i];
        if (obj->type != 8) {
            if (obj->actor2 != NULL) {
                MgPlayerColDisable(obj->actor2);
            }
            obj->timer = 0;
            if (obj->type == 4) {
                obj->timer = 30;
            }
            else if (obj->type == 5) {
                Hu3DModelAttrSet(obj->mdlId, HU3D_ATTR_DISPOFF);
            }
            obj->type = 7;
        }
    }
}

void fn_1_5FA8(M729_GAME *work, s16 no)
{
    M729_OBJ *obj = &work->obj[no];
    float tp;

    if (obj->timer != 0) {
        obj->timer--;
        tp = fn_1_8684(obj->timer, 30);
        Hu3DModelTPLvlSet(obj->mdlId, tp);
        if (obj->timer == 0) {
            Hu3DModelAttrSet(obj->mdlId, HU3D_ATTR_DISPOFF);
        }
    }
}

s32 fn_1_603C(M729_GAME *work, s16 no)
{
    M729_OBJ *obj = &work->obj[no];

    if (obj->type != 8 && obj->type != 5) {
        obj->type = 8;
        obj->actor2 != NULL;
        obj->timer = 0;
    }
    return (obj->type == 8) ? 1 : 0;
}

void fn_1_60C4(M729_GAME *work, s16 no)
{
    M729_OBJ *obj = &work->obj[no];
    float t;

    if (obj->timer == 0) {
        MgPlayerColDisable(obj->actor2);
        obj->actor2 = NULL;
        fn_1_8E88(0x5DA, obj->mdlId, 1);
    }
    obj->timer++;
    if (obj->timer <= 30) {
        t = fn_1_8684(30 - obj->timer, 30);
        Hu3DModelTPLvlSet(obj->mdlId, t);
        Hu3DModelShadowReset(obj->mdlId);
    }
    if (obj->timer <= 30) {
        t = fn_1_8684(obj->timer, 30);
        Hu3DModelPosSet(obj->mdlId, obj->pos.x, obj->pos.y + 200.0f * t, obj->pos.z);
    }
    else {
        Hu3DModelTPLvlSet(obj->mdlId, 1.0f);
        Hu3DModelAttrSet(obj->mdlId, HU3D_ATTR_DISPOFF);
        obj->type = 6;
        obj->timer = 30;
    }
}

void fn_1_61F8(M729_GAME *work)
{
    M729_OBJ *obj;
    s16 i;

    for (i = 0; i < 2; i++) {
        obj = &work->obj[i];
        switch (obj->type) {
            case 0:
            case 1:
                break;
            case 2:
                fn_1_4C24(work, i);
                break;
            case 3:
                fn_1_4EAC(work, i);
                break;
            case 4:
                fn_1_56F8(work, i);
                break;
            case 5:
                fn_1_5CF8(work, i);
                break;
            case 6:
                if (obj->timer != 0) {
                    obj->timer--;
                }
                else {
                    obj->type = 1;
                }
                break;
            case 7:
                fn_1_5FA8(work, i);
                break;
            case 8:
                fn_1_60C4(work, i);
                break;
        }
    }
    if (work->obj[0].type == 1 && work->obj[1].type == 1) {
        fn_1_4BE4(work);
    }
}
#pragma auto_inline reset

s32 lbl_1_data_144[6] = { 0xB00000, 0xAA007B, 0xB0001B, 0xB0001F, 0xAA0031, 0xB00001 };

void fn_1_6B00(M729_GAME *work)
{
    s32 comNum = 0;
    HuVecF pos[4] = {
        { -570.0f, 570.0f, 0.0f },
        { -200.0f, 1500.0f, 0.0f },
        { 0.0f, 1500.0f, -200.0f },
        { 200.0f, 1500.0f, 0.0f },
    };
    float rot[4] = { 90.0f, -90.0f, 180.0f, 90.0f };
    float height[12] = { 0.0f, 0.0f, 40.0f, 0.0f, 0.0f, 40.0f, 40.0f, -40.0f, -40.0f, -40.0f, 0.0f, -20.0f };
    MGACTOR_PARAM param;
    M729_PLAYER *player;
    s32 i;
    s32 j;

    param.height = 150.0f;
    param.radius = 50.0f;
    param.param = 0;
    param.type = 0;
    param.attr = 0;
    param.narrowHook = fn_1_74C8;
    param.correctHookParam = 0;
    param.correctHook = NULL;
    for (i = 0; i < 4; i++) {
        player = &work->player[i];
        player->no = i;
        player->charNo = GwPlayerConf[i].charNo;
        player->padNo = GwPlayerConf[i].padNo;
        player->com = &work->com[i];
        player->com->type = GwPlayerConf[i].type;
        player->com->dif = GwPlayerConf[i].comDif;
        player->com->player = player;
        if (GwPlayerConf[i].grpNo == 0) {
            player->mgp = NULL;
            player->mdlId = CharModelCreate(player->charNo, 2);
            player->unk18 = 0;
            player->unk14 = 0;
            work->unk1E4 = player;
        }
        else {
            param.type = 0;
            param.param = i;
            player->mgp = MgPlayerCreate(i, &param, 2, 1, 0x23, NULL);
            player->mdlId = player->mgp->actor->mdlId;
            work->unk1E8[comNum++] = player;
        }
        for (j = 0; j < 6; j++) {
            work->charMot[i][j] = CharMotionCreate(player->charNo, lbl_1_data_144[j]);
        }
        CharMotionDataClose(player->charNo);
        player->mot = work->charMot[i];
    }
    player = work->unk1E4;
    CharMotionSet(player->charNo, player->mot[0]);
    CharModelAttrReset(player->charNo, HU3D_ATTR_DISPOFF);
    CharModelAttrReset(player->charNo, HU3D_MOTATTR_PAUSE);
    CharModelAttrSet(player->charNo, HU3D_MOTATTR_LOOP);
    if (player->charNo == 3) {
        pos[0].x -= 10.0f;
    }
    if (player->charNo == 7 || player->charNo == 9) {
        pos[0].x += 20.0f;
    }
    Hu3DModelPosSetV(player->mdlId, &pos[0]);
    Hu3DModelRotSet(player->mdlId, 0.0f, rot[0], 0.0f);
    fn_1_9328(work, player->com);
    for (i = 0; i < 3; i++) {
        player = work->unk1E8[i];
        player->unk48 = 0;
        MgActorPosSet(player->mgp->actor, &pos[i + 1]);
        MgActorRotYSet(player->mgp->actor, rot[i + 1]);
        MgPlayerAttrSet(work->unk1E8[i]->mgp, MGPLAYER_ATTR_COMSTK);
        Hu3DModelShadowSet(player->mdlId);
        player->unk3C = player->mgp->actor->gravity;
        player->mgp->actor->gravity = 0.0f;
        fn_1_C36C(work, player->com);
    }
    Hu3DModelPosSet(work->mdlId[13], 0.0f, height[work->unk1E4->charNo], 0.0f);
    Hu3DModelAttrReset(work->mdlId[13], HU3D_ATTR_DISPOFF);
}

#pragma auto_inline on
s32 fn_1_6FE8(M729_GAME *work, s32 type)
{
    M729_PLAYER *player = work->unk1E4;
    s32 result = 0;

    player->unk14 = type;
    switch (player->unk14) {
        case 0:
            break;
        case 1:
            if (fn_1_4DC0(work) == 1) {
                fn_1_735C(work);
                result = 1;
            }
            player->unk14 = 0;
            break;
        case 2:
            if (fn_1_2F88(work) == 1) {
                fn_1_735C(work);
                result = 1;
            }
            player->unk14 = 0;
            break;
        case 3:
            if (fn_1_1FB8(work) == 1) {
                fn_1_735C(work);
                result = 1;
            }
            player->unk14 = 0;
            break;
    }
    return result;
}
#pragma auto_inline reset

void fn_1_735C(M729_GAME *work)
{
    M729_PLAYER *player = work->unk1E4;

    if (player->unk18 == 0) {
        player->unk18 = 1;
        CharMotionShiftSet(player->charNo, player->mot[1], 0.0f, 8.0f, 0);
        Hu3DModelAttrReset(work->mdlId[13], HU3D_MOTATTR_PAUSE);
        Hu3DMotionTimeSet(work->mdlId[13], 0.0f);
    }
}

void fn_1_73F4(M729_GAME *work)
{
    M729_PLAYER *player = work->unk1E4;

    if (player->com->type == 1 && (u32)MgSeqModeGet() == 5) {
        fn_1_9370(work);
    }
    switch (player->unk18) {
        case 0:
            break;
        case 1:
            if (Hu3DMotionEndCheck(player->mdlId) == 1 && player->mot[1] == Hu3DMotionIDGet(player->mdlId)) {
                CharMotionShiftSet(player->charNo, player->mot[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                player->unk18 = 0;
            }
            break;
    }
}

int fn_1_74C8(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    M729_GAME *work = &lbl_1_bss_10;
    M729_PLAYER *player = &work->player[a->paramB];
    s16 no;

    if ((player->mgp->actor->colGroundAttr & 0x407F) == 0 && b->paramB >= 6 && b->paramB < 8) {
        no = b->paramB - 6;
        if (fn_1_760C(work, player, no) == 1 && fn_1_603C(work, no) == 1) {
            return 1;
        }
    }
    if (b->paramB >= 4 && b->paramB < 9) {
        fn_1_76F4(work, player);
    }
    return 0;
}

s32 fn_1_760C(M729_GAME *work, M729_PLAYER *player, s16 no)
{
    HuVecF diff;
    HuVecF up = { 0.0f, 1.0f, 0.0f };

    PSVECSubtract(&player->mgp->actor->pos, &work->obj[no].pos, &diff);
    OSReport("ply:%f, ky:%f, dy:%f\n", player->mgp->actor->pos.y, work->obj[no].pos.y, diff.y);
    return (diff.y >= 50.0f) ? 1 : 0;
}

void fn_1_76F4(M729_GAME *work, M729_PLAYER *player)
{
    if ((u32)MgSeqModeGet() < 6 && player->unk18 != 1) {
        player->unk18 = 1;
        player->unk1C = 0;
        player->unk20 = 0;
        player->unk30 = player->unk24;
        player->unk30.z = 1200.0f;
        player->unk30.x *= 1.5f;
        omVibrate(player->no, 20, 20, 0);
        player->unk48 = 1;
    }
}

#pragma auto_inline on
void fn_1_77A8(M729_GAME *work, M729_PLAYER *player)
{
    if (player->mgp->actor->pos.y < 0.0f && player->unk18 != 2) {
        player->unk18 = 2;
        if ((u32)MgSeqModeGet() == 5) {
            MgPlayerAttrSet(player->mgp, MGPLAYER_ATTR_COMSTK);
        }
        Hu3DModelShadowReset(player->mdlId);
    }
}

void fn_1_7824(M729_GAME *work)
{
    M729_SEQ *seq = &work->seq;
    M729_PLAYER *player;
    s32 i;
    HuVecF pos;
    HuVecF rot;

    for (i = 0; i < 3; i++) {
        player = work->unk1E8[i];
        if (player->com->type == 1 && (u32)MgSeqModeGet() == 5) {
            fn_1_C3F8(work, player->com);
        }
        switch (player->unk18) {
            case 0:
                fn_1_77A8(work, player);
                if ((u32)MgSeqModeGet() >= 6) {
                    if ((player->mgp->actor->colGroundAttr & 0x407F) && player->mgp->mode == 0 && !(player->mgp->modeAttr & 1)) {
                        player->unk18 = 5;
                        player->unk44 = player->mgp->actor->rotY;
                        while (player->unk44 >= 180.0f) {
                            player->unk44 -= 360.0f;
                        }
                        while (player->unk44 < -180.0f) {
                            player->unk44 += 360.0f;
                        }
                        player->unk20 = 30;
                        seq->motNo[i] = player->mgp->omObj->mtnId[0];
                        player->mgp->omObj->mtnId[0] = player->mgp->omObj->mtnId[1];
                        CharMotionShiftSet(player->charNo, player->mot[5], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                    }
                    else {
                        MgPlayerHitModeSet(player->mgp);
                    }
                }
                break;
            case 1:
                if (player->unk20 == 0) {
                    MgPlayerColDisable(player->mgp->actor);
                    CharMotionShiftSet(player->charNo, player->mot[2], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                    Hu3DModelPosGet(player->mdlId, &player->unk24);
                    Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
                    Hu3DModelScaleSet(player->mdlId, 1.0f, 1.0f, 1.0f);
                }
                pos = fn_1_88EC(fn_1_8684(player->unk20, 45), &player->unk24, &player->unk30);
                pos.y = player->unk24.y + 1500.0f * fn_1_878C(player->unk20, 45);
                Hu3DModelPosSetV(player->mdlId, &pos);
                Hu3DModelRotGet(player->mdlId, &rot);
                rot.y += 15.0f;
                Hu3DModelRotSetV(player->mdlId, &rot);
                if (player->unk20 < 45) {
                    player->unk20++;
                }
                else {
                    Hu3DModelAttrSet(player->mdlId, HU3D_ATTR_DISPOFF);
                    player->unk18 = 4;
                }
                break;
            case 2:
                if (!(player->mgp->actor->pos.y < -150.0f)) {
                    break;
                }
                player->unk18 = 3;
                player->unk40 = player->mgp->actor->velY;
                MgPlayerColDisable(player->mgp->actor);
                CharMotionShiftSet(player->charNo, player->mot[2], 0.0f, 24.0f, HU3D_MOTATTR_LOOP);
                omVibrate(player->no, 20, 20, 0);
                player->unk48 = 1;
            case 3:
                player->unk40 -= player->unk3C;
                Hu3DModelPosGet(player->mdlId, &pos);
                pos.y += player->unk40 / 100.0f;
                Hu3DModelPosSetV(player->mdlId, &pos);
                if (pos.y < -3000.0f) {
                    player->unk18 = 4;
                    Hu3DModelAttrSet(player->mdlId, HU3D_ATTR_DISPOFF);
                }
                break;
            case 5:
                if (player->unk20 != 0) {
                    player->unk20--;
                    player->mgp->actor->rotY = player->unk44 * fn_1_8684(player->unk20, 30);
                    if (player->unk20 == 0) {
                        player->mgp->omObj->mtnId[0] = seq->motNo[i];
                        CharMotionShiftSet(player->charNo, player->mot[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                    }
                }
                break;
        }
    }
}
#pragma auto_inline reset

void fn_1_7D60(float *time, HuVecF *pos, HuVecF *out, s32 num)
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

HuVecF fn_1_838C(float t, float *time, HuVecF *pos, HuVecF *coef, s32 num)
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

float fn_1_8684(s32 time, s32 max)
{
    return (float)time / max;
}

float fn_1_86DC(s32 time, s32 max)
{
    return 1.0 - cos(M_PI * (0.5f * time) / max);
}

float fn_1_878C(s32 time, s32 max)
{
    return sin(M_PI * (0.5f * time) / max);
}

float fn_1_882C(s32 time, s32 max)
{
    return 1.0 - 0.5 * (1.0 + cos(M_PI * time / max));
}

HuVecF fn_1_88EC(float t, HuVecF *a, HuVecF *b)
{
    HuVecF ret;

    ret.x = a->x + t * (b->x - a->x);
    ret.y = a->y + t * (b->y - a->y);
    ret.z = a->z + t * (b->z - a->z);
    return ret;
}

void fn_1_8964(M729_GAME *work)
{
    HuVecF pos;

    fontcolor = 3;
    if (HuPadTrigL[0] == 0) {
        work->camera.rot.x -= HuPadStkY[0] / 56.0f;
        work->camera.rot.y += HuPadStkX[0] / 56.0f;
        print8(16, 60, 1.5f, "RotX (L-stk) : %.1f", work->camera.rot.x);
        print8(16, 75, 1.5f, "RotY (L-stk) : %.1f", work->camera.rot.y);
    }
    else {
        work->camera.center.x += HuPadStkX[0] / 56.0f;
        work->camera.center.z -= HuPadStkY[0] / 56.0f;
        if (HuPadBtn[0] & PAD_BUTTON_Y) {
            work->camera.center.y += 1.0f;
        }
        if (HuPadBtn[0] & PAD_BUTTON_X) {
            work->camera.center.y -= 1.0f;
        }
        print8(16, 60, 1.5f, "PosX (L-trg+L-stkLR) : %.1f", work->camera.center.x);
        print8(16, 75, 1.5f, "PosZ (L-trg+L-stkUD) : %.1f", work->camera.center.z);
        print8(16, 90, 1.5f, "PosY (L-trg+Y/X-btn) : %.1f", work->camera.center.y);
    }
    work->camera.zoom -= 10.0 * (HuPadSubStkY[0] / 44.0f);
    omCameraViewSetMulti(HU3D_CAM0, &work->camera);
    print8(16, 105, 1.5f, "Zoom (C-stk) : %.1f", work->camera.zoom);
    pos.x = work->camera.center.x + work->camera.zoom * (sin(M_PI * work->camera.rot.y / 180.0) * cos(M_PI * work->camera.rot.x / 180.0));
    pos.y = work->camera.center.y + work->camera.zoom * -sin(M_PI * work->camera.rot.x / 180.0);
    pos.z = work->camera.center.z + work->camera.zoom * (cos(M_PI * work->camera.rot.y / 180.0) * cos(M_PI * work->camera.rot.x / 180.0));
    fontcolor = 15;
    print8(16, 140, 1.5f, "CamPosX : %.1f", pos.x);
    print8(16, 155, 1.5f, "CamPosY : %.1f", pos.y);
    print8(16, 170, 1.5f, "CamPosZ : %.1f", pos.z);
    pos.z -= 100.0f;
}

s32 fn_1_8E88(s32 seNo, s16 mdlId, s16 camNo)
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
    if ((u32)MgSeqModeGet() == 9) {
        return -1;
    }
    seId = HuAudFXPlay(seNo);
    HuAudFXPanning(seId, pan);
    return seId;
}

void fn_1_902C(M729_GAME *work)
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
    volScale = 1300.0f / (volMax - volMin);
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
        z = 650.0f + pos.z;
        if (z < 0.0f) {
            z = 0.0f;
        }
        else if (z > 1300.0f) {
            z = 1300.0f;
        }
        vol = volMin + (s32)(z / volScale);
        CharModelVoiceVolSet(work->player[i].charNo, vol);
    }
}
