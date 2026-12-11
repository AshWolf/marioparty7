#include "REL/m736dll.h"

typedef struct M736_PLAYER_s {
    MGPLAYER *player; // 0x00
    u8 unk4[0x1C - 0x4];
    s16 unk1C; // 0x1C
    s16 no; // 0x1E
    u8 unk20[2];
    s16 grpNo; // 0x22
    u8 unk24[0x62 - 0x24];
    s16 unk62; // 0x62
    u8 unk64[0x7C - 0x64];
} M736_PLAYER; // size 0x7C

typedef struct M736_ROCKET_s {
    s16 no; // 0x00
    s16 mdlId; // 0x02
    u8 unk4[0x1DC - 0x4];
    s16 playerNo[2]; // 0x1DC
    u8 unk1E0[0x1FC - 0x1E0];
} M736_ROCKET; // size 0x1FC

typedef struct M736_STAGE_s {
    struct M736_STAGEOBJ_s *unk0; // 0x00
    u8 unk4[0xC - 0x4];
} M736_STAGE; // size 0xC

typedef struct M736_STAGEOBJ_s {
    u8 unk0[0x40];
    struct {
        u8 unk0[4];
        s16 mdlId; // 0x04
    } *unk40; // 0x40
} M736_STAGEOBJ;

void fn_1_2CC(void);
void fn_1_6C8(OMOBJ *obj);
void fn_1_840(OMOBJ *obj);
void fn_1_964(OMOBJ *obj);
void fn_1_E58(OMOBJ *obj);
void fn_1_158C(OMOBJ *obj);
void fn_1_179C(OMOBJ *obj);
void fn_1_1804(OMOBJ *obj);
void fn_1_1920(OMOBJ *obj);
void fn_1_1CC0(OMOBJ *obj);
void fn_1_1ED0(OMOBJ *obj);
void fn_1_20F4(OMOBJ *obj);
void fn_1_215C(OMOBJ *obj);
void fn_1_27A8(OMOBJ *obj);
void fn_1_2838(OMOBJ *obj);
void fn_1_2604(OMOBJ *obj);
void fn_1_2CA0(OMOBJ *obj);
void fn_1_52F8(OMOBJ *obj);
void fn_1_9558(void);

extern MGSEQ_PARAM lbl_1_data_0;
extern s32 lbl_1_data_28;
extern s32 lbl_1_data_30;
extern HuVecF lbl_1_data_19E8;
extern HuVecF lbl_1_data_19F4;
extern HuVecF lbl_1_data_1A00[2];
extern HuVecF lbl_1_data_1A18;
extern HuVecF lbl_1_data_1A24[2];
extern HuVecF lbl_1_data_1A3C[4];
extern HuVecF lbl_1_data_1A6C[4];
extern HuVecF lbl_1_data_1A9C[4];

M736_STAGE *lbl_1_bss_50;
s16 lbl_1_bss_4C;
M736_ROCKET *lbl_1_bss_44[2];
M736_PLAYER *lbl_1_bss_34[4];
s32 lbl_1_bss_30;
s32 lbl_1_bss_2C;
s16 lbl_1_bss_28;
s32 lbl_1_bss_24;
s16 lbl_1_bss_20;
s32 lbl_1_bss_18[2];
s32 lbl_1_bss_10[2];
MGTIMER *lbl_1_bss_C;
MGTIMER *lbl_1_bss_8;
OMOBJMAN *lbl_1_bss_4;
s32 lbl_1_bss_0;

void *fn_1_A0(s32 prio, u32 size, OMOBJ_FUNC func)
{
    OMOBJ *obj;

    obj = omAddObjEx(lbl_1_bss_4, prio, 0, 0, 0, func);
    if (size != 0) {
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
        memset(obj->data, 0, size);
    } else {
        obj->data = NULL;
    }
    return obj->data;
}

void fn_1_140(OMOBJ *obj, OMOBJ_FUNC func)
{
    obj->objFunc = func;
}

void ObjectSetup(void)
{
    HU3D_LIGHTID lightId;

    lbl_1_bss_4 = MgActorObjectSetup();
    lightId = Hu3DGLightCreate(-1000.0f, 8000.0f, -1000.0f, 1.0f, -8.0f, 1.0f, 255, 255, 255);
    Hu3DGLightInfinitytSet(lightId);
    {
        HuVecF pos = { -1000.0f, 8000.0f, -1000.0f };
        HuVecF up = { 0.0f, 1.0f, 0.0f };
        HuVecF target = { 0.0f, 0.0f, 0.0f };
        Hu3DShadowMultiCreate(24.0f, 10.0f, 10000.0f, 3);
        Hu3DShadowMultiColSet(0, 0, 0, 3);
        Hu3DShadowMultiPosSet(&pos, &up, &target, 3);
        Hu3DShadowMultiTPLvlSet(0.6f, 3);
    }
    HuPrcChildCreate(fn_1_2CC, 100, 0x3000, 0, lbl_1_bss_4);
}

void fn_1_2CC(void)
{
    MgSeqCreate(&lbl_1_data_0);
    while (1) {
        MgActorExec();
        fn_1_9558();
        HuPrcVSleep();
    }
}

void fn_1_2F4(void)
{
    OMOBJ *obj;

    obj = omAddObjEx(lbl_1_bss_4, 100, 0, 0, 0, fn_1_6C8);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M736_MAIN), HU_MEMNUM_OVL);
    memset(obj->data, 0, sizeof(M736_MAIN));
    MgSeqModeNext();
}

void fn_1_36C(void)
{
}

void fn_1_370(void)
{
    if (lbl_1_data_28 == -1) {
        if (lbl_1_bss_0 == 5) {
            lbl_1_data_28 = HuAudSStreamPlay(0x35);
        }
        lbl_1_bss_0++;
    }
}

void fn_1_3E4(void)
{
}

void fn_1_3E8(void)
{
    if (lbl_1_data_28 != -1) {
        HuAudSStreamFadeOut(lbl_1_data_28, 1000);
        lbl_1_data_28 = -1;
    }
}

void fn_1_43C(void)
{
}

void fn_1_440(void)
{
}

void fn_1_444(void)
{
}

void fn_1_448(void)
{
}

void fn_1_44C(s16 cameraBit, HuVecF *pos, s16 seId)
{
    HuVecF pos2D;
    s16 pan;
    u8 vol;

    Hu3D3Dto2D(pos, cameraBit, &pos2D);
    if (cameraBit == 1) {
        if (pos2D.x > 316.0f) {
            pan = 64;
        } else if (pos2D.x < 16.0f) {
            pan = 48;
        } else {
            pan = 48.0f + 16.0f * (pos2D.x - 16.0f) / 300.0f;
        }
    } else {
        if (pos2D.x > 624.0f) {
            pan = 80;
        } else if (pos2D.x < 324.0f) {
            pan = 64;
        } else {
            pan = 64.0f + 16.0f * (pos2D.x - 324.0f) / 300.0f;
        }
    }
    if (pos2D.x > 400.0f) {
        vol = 127;
    } else if (pos2D.x < 40.0f) {
        vol = 104;
    } else {
        vol = 104.0f + 23.0f * (pos2D.y - 40.0f) / 360.0f;
    }
    HuAudFXPlayVolPan(seId, vol, pan);
}

void fn_1_66C(int seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_694(s16 pan, s16 seId)
{
    HuAudFXPlayVolPan(seId, 127, pan);
}

void fn_1_6C8(OMOBJ *obj)
{
    M736_MAIN *work = obj->data;
    s32 i;

    fn_1_A0(60, sizeof(M736_CAMERA), fn_1_158C);
    lbl_1_bss_50 = fn_1_A0(10, sizeof(M736_STAGE), fn_1_2604);
    lbl_1_bss_30 = 0;
    lbl_1_bss_2C = 2;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_34[i] = fn_1_A0(20, sizeof(M736_PLAYER), fn_1_2CA0);
        lbl_1_bss_34[i]->no = i;
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_44[i] = fn_1_A0(30, sizeof(M736_ROCKET), fn_1_52F8);
        lbl_1_bss_44[i]->no = i;
    }
    lbl_1_data_30 = GWMgRecordGet(5);
    Hu3DReflectNoSet(2);
    lbl_1_bss_28 = -1;
    fn_1_140(obj, fn_1_840);
}

void fn_1_840(OMOBJ *obj)
{
    M736_MAIN *work = obj->data;

    if (MgSeqModeGet() == 2 && MgSeqFrameNoGet() == 1) {
        lbl_1_bss_8 = MgTimerCreate(1);
        MgTimerParamSet(lbl_1_bss_8, 0, 0x4650, lbl_1_data_30);
        MgTimerPosSet(lbl_1_bss_8, 292.0f, 74.0f);
        MgTimerRecordDispOn(lbl_1_bss_8);
    }
    if (MgSeqModeGet() == 2 && MgSeqFrameNoGet() == 5) {
        HuAudFXPlayVolPan(0x60C, 127, 64);
    }
    if (MgSeqModeGet() >= 2 && lbl_1_bss_34[0]->unk62 >= 2) {
        work->time = 0;
        fn_1_140(obj, fn_1_964);
        return;
    }
}

void fn_1_964(OMOBJ *obj)
{
    M736_MAIN *work = obj->data;
    s32 i;
    s32 num;
    HuVecF pos0;
    HuVecF pos1;

    work->time++;
    Hu3DModelPosGet(lbl_1_bss_44[0]->mdlId, &pos0);
    Hu3DModelPosGet(lbl_1_bss_44[1]->mdlId, &pos1);
    if (MgSeqModeGet() == 5) {
        if (lbl_1_bss_24 == 0) {
            MgSeqModeChangeOff();
            lbl_1_bss_24 = 1;
            MgTimerModeOnSet(lbl_1_bss_8, 0);
        } else {
            if (MgTimerValueGet(lbl_1_bss_8) == 0x3F48) {
                lbl_1_bss_C = MgTimerCreate(0);
                MgTimerParamSet(lbl_1_bss_C, 0x708, 0, 0);
                MgTimerPosSet(lbl_1_bss_C, 288.0f, 418.0f);
                MgTimerRecordDispOn(lbl_1_bss_C);
                MgTimerModeOnSet(lbl_1_bss_C, 1);
            }
            if (MgTimerValueGet(lbl_1_bss_8) == 0x4650) {
                MgSeqModeNext();
            }
            if (pos0.z <= -3150.0f || pos1.z <= -3150.0f) {
                if (pos0.z < pos1.z) {
                    lbl_1_bss_28 = 0;
                } else if (pos0.z > pos1.z) {
                    lbl_1_bss_28 = 1;
                } else if (frandf() >= 0.5f) {
                    lbl_1_bss_28 = 0;
                } else {
                    lbl_1_bss_28 = 1;
                }
                if (MgTimerValueGet(lbl_1_bss_8) < lbl_1_data_30) {
                    if ((GwPlayerConf[lbl_1_bss_44[lbl_1_bss_28]->playerNo[0]].type == 0 || GwPlayerConf[lbl_1_bss_44[lbl_1_bss_28]->playerNo[1]].type == 0) && !_CheckFlag(0x10010)) {
                        lbl_1_bss_10[0] = 1;
                        lbl_1_data_30 = MgTimerValueGet(lbl_1_bss_8);
                        MgSeqRecordSet(lbl_1_data_30);
                    }
                }
                MgTimerModeOffSet(lbl_1_bss_8);
                MgSeqModeNext();
            }
        }
    }
    if (MgSeqModeGet() == 6 && MgSeqFrameNoGet() == 0) {
        s32 win[4] = { -1, -1, -1, -1 };
        num = 0;
        if (lbl_1_bss_C != NULL && !lbl_1_bss_C->stopF) {
            lbl_1_bss_C->stopF = TRUE;
            lbl_1_bss_C->mode = 1;
        }
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_28 == lbl_1_bss_34[i]->grpNo) {
                lbl_1_bss_34[i]->unk1C = 1;
                win[num] = lbl_1_bss_34[i]->player->charNo;
                num++;
                if (!_CheckFlag(0x10010)) {
                    GwPlayer[i].unk32 = 10;
                }
            }
        }
        MgSeqWinSet(win[0], win[1], win[2], win[3]);
        MgTimerModeOffSet(lbl_1_bss_8);
    }
    if (MgSeqModeGet() == 7) {
        work->time = 0;
        fn_1_140(obj, fn_1_E58);
        return;
    }
}

void fn_1_E58(OMOBJ *obj)
{
    M736_MAIN *work = obj->data;

    work->time++;
    if (work->time > 60 && lbl_1_bss_10[0]) {
        MgTimerRecordSet(lbl_1_bss_8, -1);
    }
    work->time == (s16)60;
    if (MgSeqModeGet() == 7) {
        if (lbl_1_bss_28 == -1) {
            if (MgSeqFrameNoGet() == 60) {
                MgSeqModeNext();
            }
        } else if (lbl_1_bss_10[0]) {
            if (MgSeqFrameNoGet() == 270) {
                MgSeqModeNext();
            }
        } else if (MgSeqFrameNoGet() == 150) {
            MgSeqModeNext();
        }
    }
    MgSeqModeGet() == 8;
}

void fn_1_F68(M736_CAMERA *cam, HuVecF target1, HuVecF target2, HuVecF ofs, float zoom)
{
    HuVecF target;
    HuVecF pos;
    HuVecF up;

    if (MgSeqModeGet() < 5) {
        cam->z[0] = target1.z;
    } else {
        if (target1.z > 20.0f + cam->z[0]) {
            cam->z[0] += 4.0f;
        }
        if (target1.z < cam->z[0] - 20.0f) {
            cam->z[0] -= 4.0f;
        }
    }
    cam->target[0].x = target1.x;
    cam->target[0].y = target1.y;
    cam->target[0].z = cam->z[0];
    cam->pos[0].x = cam->target[0].x + ofs.x;
    cam->pos[0].y = cam->target[0].y + ofs.y;
    cam->pos[0].z = cam->target[0].z + ofs.z;
    Hu3DCameraPosSetV(1, &cam->pos[0], &lbl_1_data_1A18, &cam->target[0]);
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    target = cam->target[0];
    pos.x = target.x - 1000.0f * zoom / 4000.0f;
    pos.y = target.y + 8000.0f * zoom / 4000.0f;
    pos.z = target.z - 1000.0f * zoom / 4000.0f;
    Hu3DShadowMultiPosSet(&pos, &up, &target, 1);
    if (MgSeqModeGet() < 5) {
        cam->z[1] = target2.z;
    } else {
        if (target2.z > 20.0f + cam->z[1]) {
            cam->z[1] += 4.0f;
        }
        if (target2.z < cam->z[1] - 20.0f) {
            cam->z[1] -= 4.0f;
        }
    }
    cam->target[1].x = target2.x;
    cam->target[1].y = target2.y;
    cam->target[1].z = cam->z[1];
    cam->pos[1].x = cam->target[1].x + ofs.x;
    cam->pos[1].y = ofs.y;
    cam->pos[1].z = cam->target[1].z + ofs.z;
    Hu3DCameraPosSetV(2, &cam->pos[1], &lbl_1_data_1A18, &cam->target[1]);
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    target = cam->target[1];
    pos.x = target.x - 1000.0f * zoom / 4000.0f;
    pos.y = target.y + 8000.0f * zoom / 4000.0f;
    pos.z = target.z - 1000.0f * zoom / 4000.0f;
    Hu3DShadowMultiPosSet(&pos, &up, &target, 2);
}

#pragma push
#pragma auto_inline on
void fn_1_1350(M736_CAMERA *cam, HuVecF target1, HuVecF target2, HuVecF ofs, float zoom)
{
    HuVecF target;
    HuVecF pos;
    HuVecF up;
    HuVecF mdlPos;

    cam->target[0].x = target1.x;
    cam->target[0].y = target1.y;
    cam->target[0].z = target1.z;
    cam->pos[0].x = cam->target[0].x + ofs.x;
    cam->pos[0].y = cam->target[0].y + ofs.y;
    cam->pos[0].z = cam->target[0].z + ofs.z;
    Hu3DCameraPosSetV(1, &cam->pos[0], &lbl_1_data_1A18, &cam->target[0]);
    Hu3DModelPosGet(lbl_1_bss_50->unk0->unk40->mdlId, &mdlPos);
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    target = cam->target[0];
    pos.x = target.x - 400.0f * zoom / 4000.0f - 400.0f * (2.0f * mdlPos.y) / 8000.0f;
    pos.y = target.y + 8000.0f * zoom / 4000.0f + 2.0f * mdlPos.y;
    pos.z = target.z - 400.0f * zoom / 4000.0f - 400.0f * (2.0f * mdlPos.y) / 8000.0f;
    Hu3DShadowMultiPosSet(&pos, &up, &target, 1);
}

#pragma pop

void fn_1_158C(OMOBJ *obj)
{
    M736_CAMERA *cam = obj->data;

    Hu3DCameraCreate(3);
    Hu3DCameraPerspectiveSet(3, 45.0f, 400.0f, 5000.0f, 1.2f);
    Hu3DCameraViewportSet(3, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    lbl_1_data_1A24[0].x = (lbl_1_data_1A3C[0].x + lbl_1_data_1A3C[1].x) / 2.0f;
    lbl_1_data_1A24[0].z = (lbl_1_data_1A3C[0].z + lbl_1_data_1A3C[1].z) / 2.0f;
    cam->z[0] = lbl_1_data_1A24[0].z;
    cam->z[1] = lbl_1_data_1A24[0].z;
    fn_1_F68(cam, lbl_1_data_1A24[0], lbl_1_data_1A24[0], lbl_1_data_19E8, lbl_1_data_19E8.y);
    Hu3DCameraScissorSet(2, 0, 0, 0, 0);
    cam->time = 0;
    fn_1_140(obj, fn_1_179C);
}

void fn_1_179C(OMOBJ *obj)
{
    M736_CAMERA *cam = obj->data;

    cam->time++;
    if (cam->time > 30) {
        cam->time = 0;
        fn_1_140(obj, fn_1_1804);
        return;
    }
}

void fn_1_1804(OMOBJ *obj)
{
    M736_CAMERA *cam = obj->data;
    HuVecF pos;

    if (cam->time <= 10) {
        MgSeqModeChangeOff();
    }
    Hu3DModelPosGet(lbl_1_bss_44[0]->mdlId, &pos);
    pos.y = 0.0f;
    fn_1_F68(cam, pos, pos, lbl_1_data_19E8, lbl_1_data_19E8.y);
    if (lbl_1_bss_34[0]->unk62 >= 2) {
        cam->time = 0;
        fn_1_140(obj, fn_1_1920);
        return;
    }
}

void fn_1_1920(OMOBJ *obj)
{
    M736_CAMERA *cam = obj->data;
    float scissorW;
    float t;
    float vpW;
    float vpX1;
    float vpX2;
    HuVecF pos;

    t = cam->time / 60.0f;
    scissorW = 640.0f + -320.0f * t;
    vpW = 640.0f * t;
    vpX1 = (640.0f + -304.0f * t) / 2.0f - 320.0f;
    vpX2 = 640.0f - 3.0f * vpW / 4.0f - 8.0f * t;
    Hu3DModelPosGet(lbl_1_bss_44[0]->mdlId, &pos);
    pos.x = 0.0f;
    pos.y = 0.0f;
    fn_1_F68(cam, pos, pos, lbl_1_data_19E8, lbl_1_data_19E8.y);
    Hu3DCameraViewportSet(1, vpX1, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    if (scissorW > 2.0f) {
        Hu3DCameraScissorSet(1, 0, 0, (u32)scissorW - 1, 480);
    } else {
        Hu3DCameraScissorSet(1, 0, 0, 0, 480);
    }
    if (cam->time >= 1) {
        Hu3DCameraViewportSet(2, vpX2, 0.0f, vpW, 480.0f, 0.0f, 1.0f);
        if (scissorW > 2.0f) {
            Hu3DCameraScissorSet(2, (u32)scissorW + 1, 0, 639 - (u32)scissorW, 480);
        } else {
            Hu3DCameraScissorSet(2, 0, 0, 0, 480);
        }
    }
    cam->time++;
    if (cam->time > 60) {
        cam->time = 0;
        fn_1_140(obj, fn_1_1CC0);
        return;
    }
}

void fn_1_1CC0(OMOBJ *obj)
{
    M736_CAMERA *cam = obj->data;
    float t;
    HuVecF pos;
    HuVecF ofs;

    t = cam->time / 80.0f;
    cam->time++;
    Hu3DModelPosGet(lbl_1_bss_44[0]->mdlId, &pos);
    pos.z += -300.0f * t;
    pos.x = 0.0f;
    pos.y = 0.0f;
    ofs.x = lbl_1_data_19E8.x + t * (lbl_1_data_19F4.x - lbl_1_data_19E8.x);
    ofs.y = lbl_1_data_19E8.y + t * (lbl_1_data_19F4.y - lbl_1_data_19E8.y);
    ofs.z = lbl_1_data_19E8.z + t * (lbl_1_data_19F4.z - lbl_1_data_19E8.z);
    fn_1_F68(cam, pos, pos, ofs, ofs.y);
    if (cam->time > 80) {
        MgSeqModeNext();
        cam->time = 0;
        fn_1_140(obj, fn_1_1ED0);
        return;
    }
}

void fn_1_1ED0(OMOBJ *obj)
{
    M736_CAMERA *cam = obj->data;
    HuVecF pos0;
    HuVecF pos1;

    if (MgSeqModeGet() == 6) {
        if (lbl_1_bss_28 == -1) {
            fn_1_140(obj, NULL);
            return;
        }
        if (lbl_1_bss_28 == 0) {
            lbl_1_bss_4C = 1;
        } else {
            lbl_1_bss_4C = 2;
        }
        cam->time = 0;
        fn_1_140(obj, fn_1_20F4);
        return;
    }
    Hu3DModelPosGet(lbl_1_bss_44[0]->mdlId, &pos0);
    pos0.z += -300.0f;
    pos0.x = 0.0f;
    pos0.y = 0.0f;
    if (pos0.z > 2875.0f) {
        pos0.z = 2875.0f;
    }
    Hu3DModelPosGet(lbl_1_bss_44[1]->mdlId, &pos1);
    pos1.z += -300.0f;
    pos1.x = 0.0f;
    pos1.y = 0.0f;
    if (pos1.z > 2875.0f) {
        pos1.z = 2875.0f;
    }
    fn_1_F68(cam, pos0, pos1, lbl_1_data_19F4, lbl_1_data_19F4.y);
}

void fn_1_20F4(OMOBJ *obj)
{
    M736_CAMERA *cam = obj->data;

    if (MgSeqModeGet() == 7) {
        cam->time = 0;
        fn_1_140(obj, fn_1_215C);
    } else {
        cam->time++;
    }
}

void fn_1_215C(OMOBJ *obj)
{
    M736_CAMERA *cam = obj->data;
    HuVecF pos;
    HuVecF ofs;
    float zoom;

    if (cam->time == 0) {
        WipeCreate(2, 0, 60);
    } else if (cam->time == 60) {
        Hu3DCameraKill(2);
        Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
        Hu3DCameraScissorSet(1, 0, 0, 640, 480);
        WipeCreate(1, 5, 60);
    }
    if (cam->time >= 60) {
        if (lbl_1_bss_20 == 1) {
            lbl_1_bss_20++;
            cam->unk3C = 0;
        } else if (lbl_1_bss_20 > 1) {
            cam->unk3C++;
        }
        if (lbl_1_bss_28 == 0) {
            Hu3DModelPosGet(lbl_1_bss_34[lbl_1_bss_44[0]->playerNo[0]]->player->actor->mdlId, &pos);
        } else {
            Hu3DModelPosGet(lbl_1_bss_34[lbl_1_bss_44[1]->playerNo[0]]->player->actor->mdlId, &pos);
        }
        ofs = lbl_1_data_1A00[0];
        pos.y = 400.0f;
        pos.x = 0.0f;
        zoom = 1000.0f + (ofs.y + pos.y);
        fn_1_1350(cam, pos, pos, ofs, zoom);
    }
    cam->time++;
}

void fn_1_25DC(void)
{
    MgActorColMapMaskSet(0, 7);
}
