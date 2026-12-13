#include "REL/nomath.h"
#include "REL/m766dll.h"

extern s32 lbl_1_bss_24;

HuVecF lbl_1_data_490 = { 0.0f, 2000.0f, -25987.5f };
HuVecF lbl_1_data_49C = { 0.0f, 0.0f, -26087.5f };
HuVecF lbl_1_data_4A8 = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_4B4 = { 0.0f, 2000.0f, 100.0f };
HuVecF lbl_1_data_4C0 = { 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_4CC = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_4D8 = { 0.0f, 0.0f, 0.0f };

void fn_1_FB0C(M766_WORK *work)
{
    M766_STAGE *model = &work->stage;
    M766_EFFECT *effect = &work->effect;
    M766_CAMERA *camera = &work->camera;
    M766_PLAYER *player = &work->player[0];
    s32 i;
    Hu3DMotionSet(model->mdlId5, model->motId[0]);
    Hu3DModelRotSet(model->mdlId5, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(model->mdlId5, HU3D_ATTR_DISPOFF);
    model->unk6C = (HuVecF) { 0.0f, 0.0f, -26807.5f };
    Hu3DMotionTimeSet(model->mdlId2[0], Hu3DMotionMaxTimeGet(model->mdlId2[0]));
    Hu3DMotionTimeSet(model->mdlId1, 0.0f);
    Hu3DMotionTimeSet(effect->mdlId4C, Hu3DMotionMaxTimeGet(effect->mdlId4C));
    Hu3DMotionTimeSet(model->mdlId2[1], Hu3DMotionMaxTimeGet(model->mdlId2[1]));
    camera->unkC = camera->unk24 = camera->unk3C = (HuVecF) { 0.0f, 205.0f, -26087.5f };
    camera->unk18 = camera->unk30 = camera->unk48 = (HuVecF) { 0.0f, 200.0f, -27237.5f };
    camera->unk78 = 40.0f;
    camera->unk8 = 1;
    fn_1_9AE0(player, 0, 0);
    *player->pos = (HuVecF) { 0.0f, 0.0f, 0.0f };
    player->rot->y = *player->unk64 = 0.0f;
    Hu3DModelAttrSet(player->mdlId, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 16; i++) {
        effect->obj[i].unk14 = 0;
    }
    Hu3DShadowPosSet(&lbl_1_data_490, &lbl_1_data_4A8, &lbl_1_data_49C);
    Hu3DModelShadowSet(model->mdlId5);
    work->unk10 = 0;
    work->unk14 = 0;
    if (work->seNo < 0) {
        work->seNo = fn_1_5EC(0x6F1);
    }
    lbl_1_bss_24 = -1;
}

void fn_1_10FF8(M766_WORK *work)
{
    M766_STAGE *model = &work->stage;
    M766_EFFECT *effect = &work->effect;
    M766_CAMERA *camera = &work->camera;
    fn_1_11E30(work);
    work->unk10 = 0;
    work->unk14 = 0;
}

s32 fn_1_11050(M766_WORK *work)
{
    M766_PLAYER *player = &work->player[0];
    if (player->unk70) {
        return fn_1_110A4(work);
    }
    else {
        return fn_1_1164C(work);
    }
}
