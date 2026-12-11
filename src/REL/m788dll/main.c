#include "math.h"
#include "REL/m788dll.h"


MGSEQ_PARAM lbl_1_data_0 = { 0, 0, fn_1_268, fn_1_384, fn_1_4FC, fn_1_B1C, fn_1_11E8, fn_1_1244, fn_1_1780, fn_1_1860, fn_1_1864 };
void (*lbl_1_data_28[4])(M788_PLAYER *player) = { fn_1_5D50, fn_1_5FAC, fn_1_6208, fn_1_6468 };
u32 lbl_1_data_38[12] = { 0x10000, 0x10001, 0x10002, 0x10003, 0x10004, 0x10005, 0x10006, 0x10007, 0x10008, 0x10009, 0x1000A, 0x1000B };
u32 lbl_1_data_68[9] = { 0xA60003, 0xA60004, 0xA60005, 0xA60006, 0xA60007, 0xA60008, 0xA60009, 0xA6000A, 0xA6000B };
u32 lbl_1_data_8C[3] = { 0xA60014, 0xA60015, 0xA60016 };
M788_MOTTBL lbl_1_data_98[4] = { { 0xB00000, 0x40000001 }, { 0xB00001, 0x40000001 }, { 0xB00006, 0 }, { 0xB00007, 0 } };
M788_MOTTBL lbl_1_data_B8[3] = { { 0xA6000D, 0x40000001 }, { 0xA6000E, 0x40000001 }, { 0xA6000F, 0 } };
M788_MOTTBL lbl_1_data_D0[3] = { { 0xA60011, 0x40000001 }, { 0xA60012, 0x40000001 }, { 0xA60013, 0 } };
M788_CAM lbl_1_data_E8[4] = {
    { { 0, 970, 400 }, { 0, 1, 0 }, { 0, 681, -250 }, -90, -90, 45, 0 },
    { { 0, 1500, 2752 }, { 0, 1, 0 }, { 0, 1500, -2180 }, -90, -90, 15, 0 },
    { { 0, 462, -81 }, { 0, 1, 0 }, { 0, 441, -171 }, -90, -90, 45, 0 },
    { 0 },
};

/* .bss is emitted in reverse order of definition */
M788_WORK *lbl_1_bss_F8;
M788_CELL lbl_1_bss_38[12];
M788_CAM lbl_1_bss_4;
s16 lbl_1_bss_0;


#pragma push
#pragma auto_inline on
void fn_1_A0(void)
{
    s32 i = 0;
    fn_1_144();
    fn_1_19B0();
    fn_1_2A7C();
    fn_1_2B30();
    fn_1_2BFC();
    fn_1_3C94();
    fn_1_2D0C();
    fn_1_474C();
    fn_1_66C4();
    fn_1_8A4C();
    for (i = 0; i < 2; i++) {
        fn_1_8A50(lbl_1_data_8C[i], i);
    }
    for (i = 0; i < 4; i++) {
        fn_1_8E48(i);
    }
    fn_1_9154();
    fn_1_92C0();
}

void fn_1_144(void)
{
    if (_CheckFlag(0x30007)) {
        W->f04 = 1;
    } else if (_CheckFlag(0x30006)) {
        W->f08 = 1;
    }
}

void ObjectSetup(void)
{
    W = HuMemDirectMallocNum(HEAP_HEAP, 0x210, HU_MEMNUM_OVL);
    memset(W, 0, 0x210);
    W->func = fn_1_560;
    W->objman = omInitObjMan(0x100, 0x2000);
    omGameSysInit(W->objman);
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_268(s16 mode, s16 frameNo)
{
    OSReport("----------------M788_MINIGAMEDLLSTART--------------------\n");
    fn_1_9388();
    fn_1_A0();
    MgSeqModeNext();
}
#pragma pop

void fn_1_384(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        MgSeqModeChangeOff();
    }
    if (!WipeCheckEnd()) {
        if (W->time <= 60.0f) {
            fn_1_4C14(W->time);
            fn_1_4EE8(W->time);
            W->cam.time = 0.0f;
        } else if (W->time > 60.0f && W->time <= 120.0f) {
            fn_1_1DC0(60.0f, 0, 1);
        }
        if (W->time > 120.0f) {
            MgSeqModeNext();
        }
        W->time += 1.0f;
    }
}

void fn_1_4FC(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        W->time = 0.0f;
        W->streamNo = HuAudBGMPlay(0x39);
    }
}

void fn_1_560(void)
{
    s32 i = 0;
    switch (W->mode) {
        case 0:
            if (W->player[W->playerNo]->com == 0) {
                HuMCSessionSet(W->player[W->playerNo]->padNo);
            }
            W->mic->func = (M788_MICFUNC)fn_1_9650;
            W->mode++;
            break;
        case 1:
            fn_1_3E30(W->time / 60.0f);
            W->time += 1.0f;
            if (W->time == 1.0f) {
                HuAudFXPlay(0x7CD);
            }
            if (W->time == 60.0f) {
                W->mode++;
                W->time = 0.0f;
            }
            break;
        case 2:
            HuMCListenerKill();
            if (W->player[W->playerNo]->com == 0) {
                HuMCListenerCreate(W->mic->ctxYes, fn_1_9474, W->player[W->playerNo]->padNo);
                HuMCSelWinCreate(-10001.0f, -10003.0f);
                HuMCSelWinItemSet(0x2D0029, 1, W->player[W->playerNo]->padNo);
                HuWinDispOn(W->winId);
                HuWinMesSet(W->winId, 0x2B0000);
                HuWinInsertMesSet(W->winId, lbl_1_data_38[W->player[W->playerNo]->charNo], 0);
            }
            fn_1_9334();
            for (i = 0; i < 4; i++) {
                MgScoreBoxDispSet(W->player[i]->scoreGrp, 1);
                MgScoreDispOn(W->player[i]->scoreObj);
            }
            W->mode++;
            break;
        case 3:
            if (W->mic->resp == 1) {
                W->mic->resp = 0;
                HuWinDispOff(W->winId);
                HuMCListenerKill();
                if (W->player[W->playerNo]->com == 0) {
                    HuMCListenerCreate(W->mic->ctxWords, fn_1_952C, W->player[W->playerNo]->padNo);
                    HuMCSelWinCreate(-10001.0f, -10003.0f);
                    HuMCSelWinItemSet(0x2D0020, 9, W->player[W->playerNo]->padNo);
                }
                fn_1_9334();
                W->func = fn_1_B98;
                W->mic->unk0 = 0;
                W->mic->unk8 = 0.0f;
                W->mode = 0;
            }
            if (W->player[W->playerNo]->com != 0) {
                fn_1_5644();
            }
            MgTimerParamSet(W->timer, 1200, 0, 0);
            break;
    }
}

void fn_1_B1C(s16 mode, s16 frameNo)
{
    M788_STEPFUNC func;
    s32 unused = 0;
    if (frameNo == 0) {
        MgSeqModeChangeOff();
    }
    if (W->func) {
        func = W->func;
        func();
    } else {
        MgSeqModeNext();
    }
}

void fn_1_B98(void)
{
    W->time += 1.0f;
    fn_1_5644();
    fn_1_9410();
    fn_1_2F1C(W->time);
    fn_1_8108(W->time);
    fn_1_42DC();
    fn_1_8BDC();
    fn_1_91E8();
    if (MgTimerDoneCheck(W->timer)) {
        W->mic->func = NULL;
        HuMCListenerKill();
        if (!fn_1_8578() && !fn_1_3C0C()) {
            W->func = fn_1_C94;
        }
    }
}

void fn_1_C94(void)
{
    s32 i = 0;
    switch (W->mode) {
        case 0:
            MgTimerRecordDispOff(W->timer);
            W->mode++;
            W->time = 0.0f;
            break;
        case 1:
            W->cam.time = 0.0f;
            if (W->playerNo + 1 < 4) {
                W->mode++;
                for (i = 0; i < 4; i++) {
                    if (W->player[i]) {
                        W->player[i]->mode = 0;
                        W->player[i]->unk3 = 0;
                        W->player[i]->unk20 = 0.0f;
                    }
                }
                for (i = W->playerNo + 1; i < 4; i++) {
                    if (W->player[i] != NULL) {
                        W->playerNo = i;
                        break;
                    }
                }
            } else {
                W->mode = 5;
            }
            break;
        case 2:
            fn_1_3E30(1.0f - W->time / 60.0f);
            W->time += 1.0f;
            if (W->time == 1.0f) {
                HuAudFXPlay(0x7CE);
            }
            if (W->time == 60.0f) {
                W->mode++;
                W->time = 0.0f;
            }
            break;
        case 3:
            fn_1_1DC0(60.0f, 1, 0);
            fn_1_522C(W->time);
            if (W->time > 30.0f && W->time <= 100.0f) {
                fn_1_4C14(W->time);
                fn_1_4EE8(W->time);
            } else if (W->time > 100.0f) {
                fn_1_3E90();
                fn_1_4000();
                fn_1_6AD4();
                fn_1_6D08();
                fn_1_785C();
                fn_1_7C78();
                W->cam.time = 0.0f;
                W->mode++;
            }
            W->time += 1.0f;
            break;
        case 4:
            if (fn_1_1DC0(60.0f, 0, 1)) {
                W->mode = 0;
                W->cam.time = 0.0f;
                W->time = 0.0f;
                W->func = fn_1_560;
            }
            break;
        case 5:
            W->func = NULL;
            W->mode = 0;
            W->cam.time = 0.0f;
            W->time = 0.0f;
            break;
    }
}

void fn_1_11E8(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        HuMCListenerKill();
        HuAudSStreamFadeOut(W->streamNo, 1000);
        W->streamNo = 0;
    }
}

void fn_1_1244(s16 mode, s16 frameNo)
{
    M788_PLAYER *player;
    s32 i = 0;
    s32 j = 0;
    s32 num = 0;
    s16 winner[4] = { -1, -1, -1, -1 };
    float score[4] = { -1.0f, -1.0f, -1.0f, -1.0f };
    float max = -1.0f;
    float temp = 0.0f;
    if (frameNo == 0) {
        MgSeqModeChangeOff();
    }
    switch (W->mode) {
        case 0:
            for (i = 0; i < 4; i++) {
                player = W->player[i];
                if (player != NULL) {
                    player->pos.x = 200.0f * player->playerNo - 300.0f;
                    player->pos.y = 100.0f;
                    player->pos.z = -800.0f;
                    player->rot.x = 0.0f;
                    player->rot.y = 0.0f;
                    player->rot.z = 0.0f;
                    Hu3DModelPosSet(player->mdlId, player->pos.x, player->pos.y, player->pos.z);
                    Hu3DModelRotSet(player->mdlId, player->rot.x, player->rot.y, player->rot.z);
                }
            }
            W->mode++;
            break;
        case 1:
            if (fn_1_1DC0(60.0f, 1, 2)) {
                W->mode++;
            }
            break;
        case 2:
            for (i = 0; i < 4; i++) {
                player = W->player[i];
                if (player) {
                    temp = player->score;
                    if (max < temp) {
                        max = player->score;
                    }
                }
            }
            for (i = 0; i < 4; i++) {
                player = W->player[i];
                if (player && max == player->score) {
                    player->win = 1;
                    winner[num] = player->charNo;
                    score[num] = player->score;
                    num++;
                }
            }
            if (score[0] == score[1] == score[2] == score[3]) {
                MgSeqDrawSet();
                for (i = 0; i < 4; i++) {
                    W->player[i]->win = 0;
                }
            } else {
                MgSeqWinSet(winner[0], winner[1], winner[2], winner[3]);
                for (i = 0; i < 4; i++) {
                    for (j = 0; j < 4; j++) {
                        player = W->player[j];
                        if (player->charNo == winner[i]) {
                            s32 playerNo = player->playerNo;
                            if (!_CheckFlag(0x10010)) {
                                GwPlayer[playerNo].unk32 = 10;
                            }
                        }
                    }
                }
            }
            W->mode++;
            break;
        case 3:
            W->mode = 0;
            lbl_1_bss_0 = 0;
            MgSeqModeNext();
            break;
    }
}

void fn_1_1780(s16 mode, s16 frameNo)
{
    M788_PLAYER *player;
    s32 i;
    if (frameNo == 0) {
        for (i = 0; i < 4; i++) {
            player = W->player[i];
            if (player) {
                if (player->win) {
                    CharMotionShiftSet(player->charNo, player->mot[2], 0.0f, 0.0f, player->motTbl[2][1]);
                } else {
                    CharMotionShiftSet(player->charNo, player->mot[3], 0.0f, 0.0f, player->motTbl[3][1]);
                }
            }
        }
        return;
    }
}

void fn_1_1860(s16 mode, s16 frameNo)
{
}

void fn_1_1864(s16 mode, s16 frameNo)
{
    s32 i = 0;
    OSReport("----------------M788_MINIGAMEDLLEND--------------------\n");
    Hu3DModelAllKill();
    Hu3DLightAllKill();
    for (i = 0; i < 18; i++) {
        fn_1_B584(W->blk[i]);
        if (W->blk[i]) {
            HuMemDirectFree(W->blk[i]);
            W->blk[i] = NULL;
        }
    }
    fn_1_9758();
    if (W->mic) {
        HuMemDirectFree(W->mic);
        W->mic = NULL;
    }
    if (W) {
        HuMemDirectFree(W);
        W = NULL;
    }
    omOvlReturnEx(1, 1);
}

void fn_1_19B0(void)
{
    Hu3DCameraCreate(1);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    fn_1_1A48(&lbl_1_data_E8[0]);
}

void fn_1_1A48(M788_CAM *cam)
{
    W->cam = *cam;
    Hu3DCameraPerspectiveSet(1, cam->fov, 60.0f, 25000.0f, 1.2f);
    Hu3DCameraPosSet(1, cam->pos.x, cam->pos.y, cam->pos.z, cam->up.x, cam->up.y, cam->up.z, cam->target.x, cam->target.y, cam->target.z);
}

static inline void fn_1_1A48_inl(M788_CAM *cam)
{
    W->cam = *cam;
    Hu3DCameraPerspectiveSet(1, cam->fov, 60.0f, 25000.0f, 1.2f);
    Hu3DCameraPosSet(1, cam->pos.x, cam->pos.y, cam->pos.z, cam->up.x, cam->up.y, cam->up.z, cam->target.x, cam->target.y, cam->target.z);
}

M788_CAM fn_1_1B44(u32 from, u32 to, float time)
{
    M788_CAM delta;
    delta.pos.x = (lbl_1_data_E8[to].pos.x - lbl_1_data_E8[from].pos.x) / time;
    delta.pos.y = (lbl_1_data_E8[to].pos.y - lbl_1_data_E8[from].pos.y) / time;
    delta.pos.z = (lbl_1_data_E8[to].pos.z - lbl_1_data_E8[from].pos.z) / time;
    delta.up.x = (lbl_1_data_E8[to].up.x - lbl_1_data_E8[from].up.x) / time;
    delta.up.y = (lbl_1_data_E8[to].up.y - lbl_1_data_E8[from].up.y) / time;
    delta.up.z = (lbl_1_data_E8[to].up.z - lbl_1_data_E8[from].up.z) / time;
    delta.target.x = (lbl_1_data_E8[to].target.x - lbl_1_data_E8[from].target.x) / time;
    delta.target.y = (lbl_1_data_E8[to].target.y - lbl_1_data_E8[from].target.y) / time;
    delta.target.z = (lbl_1_data_E8[to].target.z - lbl_1_data_E8[from].target.z) / time;
    delta.fov = (lbl_1_data_E8[to].fov - lbl_1_data_E8[from].fov) / time;
    return delta;
}

static inline M788_CAM fn_1_1B44_inl(u32 from, u32 to, float time)
{
    M788_CAM delta;
    delta.pos.x = (lbl_1_data_E8[to].pos.x - lbl_1_data_E8[from].pos.x) / time;
    delta.pos.y = (lbl_1_data_E8[to].pos.y - lbl_1_data_E8[from].pos.y) / time;
    delta.pos.z = (lbl_1_data_E8[to].pos.z - lbl_1_data_E8[from].pos.z) / time;
    delta.up.x = (lbl_1_data_E8[to].up.x - lbl_1_data_E8[from].up.x) / time;
    delta.up.y = (lbl_1_data_E8[to].up.y - lbl_1_data_E8[from].up.y) / time;
    delta.up.z = (lbl_1_data_E8[to].up.z - lbl_1_data_E8[from].up.z) / time;
    delta.target.x = (lbl_1_data_E8[to].target.x - lbl_1_data_E8[from].target.x) / time;
    delta.target.y = (lbl_1_data_E8[to].target.y - lbl_1_data_E8[from].target.y) / time;
    delta.target.z = (lbl_1_data_E8[to].target.z - lbl_1_data_E8[from].target.z) / time;
    delta.fov = (lbl_1_data_E8[to].fov - lbl_1_data_E8[from].fov) / time;
    return delta;
}

s32 fn_1_1DC0(float time, u32 from, u32 to)
{
    float angle;
    M788_CAM delta;
    if (W->cam.time < time) {
        delta = fn_1_1B44_inl(from, to, time);
        if (to == 1) {
    W->cam.pos.x += delta.pos.x;
    W->cam.pos.y += delta.pos.y;
    W->cam.pos.z += delta.pos.z;
    W->cam.target.x += delta.target.x;
    W->cam.target.y += delta.target.y;
    W->cam.target.z += delta.target.z;
    W->cam.up.x += delta.up.x;
    W->cam.up.y += delta.up.y;
    W->cam.up.z += delta.up.z;
    W->cam.fov += delta.fov;
        } else {
            angle = 90.0f / time * W->cam.time;
            if (angle >= 90.0f) {
                angle = 90.0f;
            }
            W->cam.pos.x = lbl_1_data_E8[from].pos.x + (lbl_1_data_E8[to].pos.x - lbl_1_data_E8[from].pos.x) * sin(3.141592653589793 * angle / 180.0);
            W->cam.pos.y = lbl_1_data_E8[from].pos.y + (lbl_1_data_E8[to].pos.y - lbl_1_data_E8[from].pos.y) * sin(3.141592653589793 * angle / 180.0);
            W->cam.pos.z = lbl_1_data_E8[from].pos.z + (lbl_1_data_E8[to].pos.z - lbl_1_data_E8[from].pos.z) * sin(3.141592653589793 * angle / 180.0);
            W->cam.target.x = lbl_1_data_E8[from].target.x + (lbl_1_data_E8[to].target.x - lbl_1_data_E8[from].target.x) * sin(3.141592653589793 * angle / 180.0);
            W->cam.target.y = lbl_1_data_E8[from].target.y + (lbl_1_data_E8[to].target.y - lbl_1_data_E8[from].target.y) * sin(3.141592653589793 * angle / 180.0);
            W->cam.target.z = lbl_1_data_E8[from].target.z + (lbl_1_data_E8[to].target.z - lbl_1_data_E8[from].target.z) * sin(3.141592653589793 * angle / 180.0);
            W->cam.up.x = lbl_1_data_E8[from].up.x + (lbl_1_data_E8[to].up.x - lbl_1_data_E8[from].up.x) * sin(3.141592653589793 * angle / 180.0);
            W->cam.up.y = lbl_1_data_E8[from].up.y + (lbl_1_data_E8[to].up.y - lbl_1_data_E8[from].up.y) * sin(3.141592653589793 * angle / 180.0);
            W->cam.up.z = lbl_1_data_E8[from].up.z + (lbl_1_data_E8[to].up.z - lbl_1_data_E8[from].up.z) * sin(3.141592653589793 * angle / 180.0);
            W->cam.fov = lbl_1_data_E8[from].fov + (lbl_1_data_E8[to].fov - lbl_1_data_E8[from].fov) * sin(3.141592653589793 * angle / 180.0);
        }
        fn_1_1A48_inl(&W->cam);
        W->cam.time += 1.0f;
        return 0;
    } else {
        W->cam.pos.x = lbl_1_data_E8[to].pos.x;
        W->cam.pos.y = lbl_1_data_E8[to].pos.y;
        W->cam.pos.z = lbl_1_data_E8[to].pos.z;
        W->cam.target.x = lbl_1_data_E8[to].target.x;
        W->cam.target.y = lbl_1_data_E8[to].target.y;
        W->cam.target.z = lbl_1_data_E8[to].target.z;
        W->cam.up.x = lbl_1_data_E8[to].up.x;
        W->cam.up.y = lbl_1_data_E8[to].up.y;
        W->cam.up.z = lbl_1_data_E8[to].up.z;
        W->cam.fov = lbl_1_data_E8[to].fov;
        fn_1_1A48_inl(&W->cam);
        return 1;
    }
}

void fn_1_2A7C(void)
{
    HuVecF pos = { -2000.0f, 10000.0f, -400.0f };
    HuVecF dir = { -0.4f, -0.8f, -0.8f };
    GXColor color = { 0xC0, 0xC0, 0xC0, 0x00 };
    HU3D_LIGHTID lightId = Hu3DGLightCreateV(&pos, &dir, &color);
    Hu3DGLightStaticSet(lightId, 1);
    Hu3DGLightInfinitytSet(lightId);
}

void fn_1_2B30(void)
{
    s32 unused = 0;
    HuVecF pos = { -500.0f, 5000.0f, 500.0f };
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HuVecF target = { -500.0f, 0.0f, -100.0f };
    Hu3DShadowCreate(30.0f, 20.0f, 10000.0f);
    Hu3DShadowTPLvlSet(1.0f);
    Hu3DShadowPosSet(&pos, &up, &target);
}

void fn_1_2BFC(void)
{
    s32 i = 0;
    W->mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0xA60000, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(W->mdlId[0], 0x40000001);
    Hu3DModelShadowMapSet(W->mdlId[0]);
    for (i = 0; i < 10; i++) {
        if (W->mdlId[i] != 0) {
            Hu3DModelCameraSet(W->mdlId[i], 1);
            Hu3DModelLayerSet(W->mdlId[i], 0);
            Hu3DModelAttrSet(W->mdlId[i], 0x4000);
        }
    }
}

void fn_1_2D0C(void)
{
    M788_OBJ *obj;
    s32 i = 0;
    for (i = 0; i < 5; i++) {
        obj = HuMemDirectMallocNum(HEAP_HEAP, 0x60, HU_MEMNUM_OVL);
        W->obj[i] = obj;
        memset(obj, 0, 0x60);
        obj->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0xA60002, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(obj->mdlId, 1);
        Hu3DModelLayerSet(obj->mdlId, 0);
        Hu3DModelAttrSet(obj->mdlId, 0x4000);
        obj->f40 = 1;
        obj->f20 = 0;
        obj->func = fn_1_3084;
        obj->unk10 = 25.0f;
        obj->unk4 = 0.0f;
        obj->unk8 = 0.0f;
        obj->unk18 = 0.0f;
        obj->unk1C = 0.0f;
        obj->unk20 = 0.0f;
        obj->pos.x = 0.0f;
        obj->pos.y = 1000.0f;
        obj->pos.z = -1000.0f;
        obj->dest.x = 0.0f;
        obj->dest.y = 0.0f;
        obj->dest.z = 0.0f;
        obj->rot.x = 0.0f;
        obj->rot.y = 0.0f;
        obj->rot.z = 0.0f;
        Hu3DModelPosSet(obj->mdlId, obj->pos.x, obj->pos.y, obj->pos.z);
        Hu3DModelRotSet(obj->mdlId, obj->rot.x, obj->rot.y, obj->rot.z);
        Hu3DModelAttrSet(obj->mdlId, 1);
    }
}

void fn_1_2F1C(s16 time)
{
    s32 i = 0;
    M788_OBJ *obj;
    M788_OBJFUNC func;
    for (i = 0; i < 5; i++) {
        obj = W->obj[i];
        if (obj->func) {
            func = obj->func;
            func(obj, time);
        }
    }
}

void fn_1_2FA8(u16 no)
{
    M788_OBJ *obj;
    M788_ENT *ent;
    s32 i = 0;
    ent = &W->ent[no - 1];
    for (i = 0; i < 5; i++) {
        obj = W->obj[i];
        if (!obj->f20 && !W->f10) {
            obj->f80 = 1;
            obj->dest.x = ent->pos.x;
            obj->dest.y = ent->pos.y;
            obj->dest.z = ent->pos.z;
            break;
        }
    }
}

void fn_1_3084(M788_OBJ *obj, s16 time)
{
    HuVecF pos;
    if (obj->f80) {
        W->f10 = 1;
        obj->f80 = 0;
        obj->f10 = 1;
        obj->f40 = 0;
        obj->f20 = 1;
        obj->unk4 = time;
        obj->unk8 = time;
        obj->unk18 = sqrt((obj->dest.x - obj->pos.x) * (obj->dest.x - obj->pos.x)) / 10.0;
        obj->unk1C = sqrt((obj->dest.y - obj->pos.y) * (obj->dest.y - obj->pos.y)) / 10.0;
        obj->unk20 = sqrt((obj->dest.z - obj->pos.z) * (obj->dest.z - obj->pos.z)) / 10.0;
        obj->rot.x = (obj->dest.x > 0.0f) ? 1.0f : -1.0f;
        obj->rot.y = 1.0f;
        obj->rot.z = -1.0f;
        if (obj->dest.x > 100.0f) {
            obj->amp.x = 200.0f;
        } else if (obj->dest.x < 100.0f && obj->dest.x > -100.0f) {
            obj->amp.x = 0.0f;
        } else if (obj->dest.x < -100.0f) {
            obj->amp.x = -200.0f;
        }
        if (obj->dest.y > 1700.0f) {
            obj->amp.y = 400.0f;
        } else if (obj->dest.y > 1450.0f && obj->dest.y < 1700.0f) {
            obj->amp.y = 300.0f;
        } else if (obj->dest.y < 1400.0f) {
            obj->amp.y = 200.0f;
        }
        Hu3DModelAttrReset(obj->mdlId, 1);
        HuAudFXPlay(0x7CF);
    }
    if (obj->f20) {
        if (time - obj->unk4 < 12.0f) {
            obj->angle += 18.0f;
            obj->pos.x += obj->unk18 * obj->rot.x;
            obj->pos.y += obj->unk1C * obj->rot.y;
            obj->pos.z += obj->unk20 * obj->rot.z;
            obj->vis.x = pos.x = obj->pos.x + obj->amp.x * sin(3.141592653589793 * obj->angle / 180.0);
            obj->vis.y = pos.y = obj->pos.y + obj->amp.y * sin(3.141592653589793 * obj->angle / 180.0);
            obj->vis.z = pos.z = obj->pos.z;
        }
        if (obj->f40 || time - obj->unk4 >= 10.0f) {
            W->eff[0]->pos.x = obj->dest.x;
            W->eff[0]->pos.y = obj->dest.y;
            W->eff[0]->pos.z = 150.0f + obj->dest.z;
            if (!obj->f40) {
                W->eff[0]->func = fn_1_8C70;
            }
            Hu3DModelAttrSet(obj->mdlId, 1);
            obj->f20 = 0;
            obj->f40 = 0;
            obj->pos.x = 0.0f;
            obj->pos.y = 1000.0f;
            obj->pos.z = -1000.0f;
            obj->amp.x = obj->amp.y = obj->amp.z = 0.0f;
            obj->dest.x = obj->dest.y = obj->dest.z = 0.0f;
            obj->unk18 = obj->unk1C = obj->unk20 = 0.0f;
            obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
            obj->angle = 0.0f;
            obj->unk4 = 0.0f;
        }
    }
    if (time - obj->unk8 >= 20.0f || time - obj->unk8 < 0.0f) {
        if (W->f10 && obj->f10) {
            W->f10 = 0;
            obj->f10 = 0;
            obj->unk8 = 0.0f;
        }
    }
    Hu3DModelPosSet(obj->mdlId, pos.x, pos.y, pos.z);
    Hu3DModelRotSet(obj->mdlId, obj->rot.x, obj->rot.y, obj->rot.z);
}

s32 fn_1_3C0C(void)
{
    s32 i = 0;
    M788_OBJ *obj;
    for (i = 0; i < 5; i++) {
        obj = W->obj[i];
        if (obj->f80 || obj->f20) {
            return 1;
        }
    }
    return 0;
}

void fn_1_3C94(void)
{
    s32 i = 0;
    for (i = 0; i < 9; i++) {
        W->ent[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_68[i], HU_MEMNUM_OVL, HEAP_MODEL));
        W->ent[i].no = i;
        Hu3DModelCameraSet(W->ent[i].mdlId, 1);
        Hu3DModelLayerSet(W->ent[i].mdlId, 0);
        Hu3DModelPosSet(W->ent[i].mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(W->ent[i].mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrSet(W->ent[i].mdlId, 0x4000);
        Hu3DModelTPLvlSet(W->ent[i].mdlId, 0.0f);
    }
    fn_1_3E90();
}

void fn_1_3E30(float t)
{
    s32 i = 0;
    for (i = 0; i < 9; i++) {
        Hu3DModelTPLvlSet(W->ent[i].mdlId, t);
    }
}

void fn_1_3E90(void)
{
    s32 i = 0;
    s32 j = 0;
    s32 unused = 0;
    s32 list[9];
    s32 list2[9];
    for (i = 0; i < 9; i++) {
        list[i] = frand() & 0xFF;
        list2[i] = W->ent[i].no = list[i];
        for (j = 0; j < i; j++) {
            if (W->ent[i].no == W->ent[j].no) {
                i--;
                break;
            }
        }
    }
    fn_1_B660(list, 0, 8);
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            if (W->ent[i].no == list[j]) {
                W->ent[i].no = -j;
                break;
            }
        }
    }
    fn_1_4000();
}

void fn_1_4000(void)
{
    s32 i = 0;
    s32 no;
    for (i = 0; i < 9; i++) {
        if (W->ent[i].no < 0) {
            W->ent[i].no *= -1;
        }
        no = W->ent[i].no;
        W->ent[i].pos.x = -300.0f + 300.0f * (no % 3);
        W->ent[i].pos.y = 1740.0f + -270.0f * (no / 3);
        W->ent[i].pos.z = -2200.0f;
        W->ent[i].rot.x = 0.0f;
        W->ent[i].rot.y = 0.0f;
        W->ent[i].rot.z = 0.0f;
        Hu3DModelPosSet(W->ent[i].mdlId, W->ent[i].pos.x, W->ent[i].pos.y, W->ent[i].pos.z);
        Hu3DModelRotSet(W->ent[i].mdlId, W->ent[i].rot.x, W->ent[i].rot.y, W->ent[i].rot.z);
    }
}

void fn_1_42DC(void)
{
    M788_BLK *blk;
    M788_OBJ *obj;
    s32 i;
    s32 j;
    HuVecF d;
    float dist3;
    float dist2;
    for (i = 0; i < 18; i++) {
        blk = W->blk[i];
        if (blk->active != 0) {
            for (j = 0; j < 5; j++) {
                obj = W->obj[j];
                d.x = (blk->pos.x - obj->pos.x) * (blk->pos.x - obj->pos.x);
                d.y = (blk->pos.y - obj->pos.y) * (blk->pos.y - obj->pos.y);
                d.z = (blk->pos.z - obj->pos.z) * (blk->pos.z - obj->pos.z);
                dist3 = sqrt(d.x + d.y + d.z);
                dist2 = sqrt(d.x + d.y);
                if (dist3 <= obj->unk10 + blk->radius) {
                    blk->func = (M788_BLKFUNC)fn_1_8760;
                    obj->f40 = 1;
                } else if (dist2 <= obj->unk10 + blk->radius && obj->pos.z - blk->radius < blk->pos.z + blk->radius) {
                    blk->func = (M788_BLKFUNC)fn_1_8760;
                    obj->f40 = 1;
                }
            }
        }
    }
}

void fn_1_474C(void)
{
    s32 i = 0;
    for (i = 0; i < 4; i++) {
        W->player[i] = fn_1_47F8(i);
    }
    for (i = 0; i < 4; i++) {
        if (W->player[i] != NULL) {
            W->playerNo = i;
            break;
        }
    }
}

M788_PLAYER *fn_1_47F8(s16 no)
{
    M788_PLAYER *player;
    s32 i = 0;
    player = HuMemDirectMallocNum(HEAP_HEAP, 0x58, HU_MEMNUM_OVL);
    memset(player, 0, 0x58);
    player->playerNo = no;
    player->charNo = GwPlayerConf[no].charNo;
    player->mdlId = CharModelCreate(player->charNo, 4);
    player->unk3C.x = 0.0f;
    player->unk3C.y = 0.0f;
    player->unk3C.z = 0.0f;
    player->pos.x = 150.0f + 150.0f * player->playerNo;
    player->pos.y = 100.0f;
    player->pos.z = -850.0f;
    player->grpNo = GwPlayerConf[no].grpNo;
    player->com = GwPlayerConf[no].type;
    player->comDif = GwPlayerConf[no].comDif;
    player->padNo = GwPlayerConf[no].padNo;
    Hu3DModelLayerSet(player->mdlId, 0);
    Hu3DModelShadowSet(player->mdlId);
    Hu3DModelAttrSet(player->mdlId, 0x4000);
    player->motTbl = lbl_1_data_98;
    for (i = 0; i < 4; i++) {
        player->mot[i] = CharMotionCreate(player->charNo, player->motTbl[i][0]);
    }
    CharMotionShiftSet(player->charNo, player->mot[0], 0.0f, 0.0f, player->motTbl[0][1]);
    Hu3DModelPosSet(player->mdlId, player->pos.x, player->pos.y, player->pos.z);
    player->scoreGrp = MgScoreBoxCreateChar(0x5A, 0x30, player->charNo);
    MgScoreBoxCharColorSet(player->scoreGrp, no);
    MgScoreBoxDispSet(player->scoreGrp, 0);
    MgScoreBoxTPLvlSet(player->scoreGrp, 1.0f);
    player->scoreObj = MgScoreCreate(0xBA001A, -1, 1);
    MgScoreDigitNumSet(player->scoreObj, 2);
    MgScoreValueIntSet(player->scoreObj, 0);
    MgScoreTPLvlSet(player->scoreObj, 1.0f);
    MgScoreDispOff(player->scoreObj);
    MgScorePriSet(player->scoreObj, 10);
    player->scoreFunc = fn_1_9260;
    switch (no) {
        case 0:
            MgScoreBoxPosSet(player->scoreGrp, 65.0f, 61.0f);
            MgScorePosSet(player->scoreObj, 70.0f, 61.0f);
            break;
        case 1:
            MgScoreBoxPosSet(player->scoreGrp, 190.0f, 61.0f);
            MgScorePosSet(player->scoreObj, 197.0f, 61.0f);
            break;
        case 2:
            MgScoreBoxPosSet(player->scoreGrp, 390.0f, 61.0f);
            MgScorePosSet(player->scoreObj, 395.0f, 61.0f);
            break;
        case 3:
            MgScoreBoxPosSet(player->scoreGrp, 512.0f, 61.0f);
            MgScorePosSet(player->scoreObj, 518.0f, 61.0f);
            break;
    }
    return player;
}

void fn_1_4C14(s32 time)
{
    M788_PLAYER *player = W->player[W->playerNo];
    switch (player->mode) {
        case 0:
            CharMotionShiftSet(player->charNo, player->mot[1], 0.0f, 0.0f, player->motTbl[1][1]);
            player->mode++;
            break;
        case 1:
            player->unk3C.x = -5.0f;
            if (player->rot.y > -90.0f) {
                player->rot.y -= 18.0f;
            } else if (player->rot.y < -90.0f) {
                player->rot.y += 18.0f;
            }
            if (player->pos.x > 0.0f) {
                player->pos.x += player->unk3C.x;
            }
            if (player->rot.y <= -90.0f && player->pos.x <= 0.0f) {
                player->mode++;
            }
            break;
        case 2:
            player->unk3C.z = 10.0f;
            player->unk3C.y = 8.333333f;
            if (player->rot.y > -180.0f) {
                player->rot.y -= 18.0f;
            }
            if (player->pos.z > -1100.0f) {
                player->pos.z -= player->unk3C.z;
            }
            if (player->pos.y < 250.0f) {
                player->pos.y += player->unk3C.y;
            }
            if (player->rot.y <= -180.0f && player->pos.z <= -1100.0f) {
                CharMotionShiftSet(player->charNo, player->mot[0], 0.0f, 0.0f, player->motTbl[0][1]);
                player->mode++;
            }
            break;
    }
    Hu3DModelPosSet(player->mdlId, player->pos.x, player->pos.y, player->pos.z);
    Hu3DModelRotSet(player->mdlId, player->rot.x, player->rot.y, player->rot.z);
}

void fn_1_4EE8(s32 time)
{
    M788_PLAYER *player;
    s32 i = 0;
    for (i = W->playerNo + 1; i < 4; i++) {
        if (W->player[i]) {
            player = W->player[i];
            switch (player->mode) {
                case 0:
                    CharMotionShiftSet(player->charNo, player->mot[1], 0.0f, 0.0f, player->motTbl[1][1]);
                    player->mode++;
                    break;
                case 1:
                    player->unk3C.x = -5.0f;
                    if (player->rot.y < -90.0f) {
                        player->rot.y += 18.0f;
                    } else if (player->rot.y > -90.0f) {
                        player->rot.y -= 18.0f;
                    }
                    if (player->pos.x > 150.0f * ((player->playerNo + 1) - (W->playerNo + 1))) {
                        player->pos.x += player->unk3C.x;
                    }
                    if (player->rot.y <= -90.0f && player->pos.x <= 150.0f * ((player->playerNo + 1) - (W->playerNo + 1))) {
                        player->mode++;
                    }
                    break;
                case 2:
                    if (player->rot.y > -180.0f) {
                        player->rot.y -= 18.0f;
                    }
                    if (player->rot.y <= -180.0f) {
                        player->rot.y = -180.0f;
                        player->mode++;
                    }
                    break;
                case 3:
                    CharMotionShiftSet(player->charNo, player->mot[0], 0.0f, 0.0f, player->motTbl[0][1]);
                    player->mode++;
                    break;
            }
            Hu3DModelPosSet(player->mdlId, player->pos.x, player->pos.y, player->pos.z);
            Hu3DModelRotSet(player->mdlId, player->rot.x, player->rot.y, player->rot.z);
        }
    }
}

void fn_1_522C(s32 time)
{
    M788_PLAYER *player;
    if (W->player[W->playerNo - 1]) {
        player = W->player[W->playerNo - 1];
        switch (player->mode) {
            case 0:
                CharMotionShiftSet(player->charNo, player->mot[1], 0.0f, 0.0f, player->motTbl[1][1]);
                player->mode++;
                break;
            case 1:
                if (player->rot.y < 0.0f) {
                    player->rot.y += 18.0f;
                }
                if (player->rot.y >= 0.0f) {
                    player->mode++;
                }
                break;
            case 2:
                player->unk3C.z = 15.0f;
                player->unk3C.y = -12.5f;
                if (player->pos.y > 100.0f) {
                    player->pos.y += player->unk3C.y;
                }
                if (player->pos.z < -850.0f) {
                    player->pos.z += player->unk3C.z;
                }
                if (player->pos.y <= 100.0f && player->pos.z >= -850.0f) {
                    player->mode++;
                }
                break;
            case 3:
                player->unk3C.x = (-1.0f * (150.0f * (4 - player->playerNo))) / 30.0f;
                if (player->pos.x > -150.0f * (4 - player->playerNo)) {
                    player->pos.x += player->unk3C.x;
                }
                if (player->rot.y > -90.0f) {
                    player->rot.y -= 18.0f;
                }
                if (player->pos.x <= -150.0f * (4 - player->playerNo)) {
                    player->mode++;
                }
                break;
            case 4:
                if (player->rot.y > -180.0f) {
                    player->rot.y -= 18.0f;
                }
                if (player->rot.y <= -180.0f) {
                    player->mode++;
                }
                break;
            case 5:
                CharMotionShiftSet(player->charNo, player->mot[0], 0.0f, 0.0f, player->motTbl[0][1]);
                player->mode++;
                break;
        }
        Hu3DModelPosSet(player->mdlId, player->pos.x, player->pos.y, player->pos.z);
        Hu3DModelRotSet(player->mdlId, player->rot.x, player->rot.y, player->rot.z);
    }
}

void fn_1_5644(void)
{
    M788_PLAYER *player;
    s32 no;
    M788_PFUNC func;
    no = W->playerNo;
    player = W->player[no];
    if (player->com) {
        lbl_1_data_28[player->comDif](player);
        if (player->func) {
            func = player->func;
            func(player);
        }
    }
}

s32 fn_1_56F4(M788_PLAYER *player)
{
    M788_BLK *blk;
    s32 i = 0;
    switch (player->comDif) {
        case 0:
            if (player->score >= 5) {
                return frandmod(10);
            }
            break;
        case 1:
            if (player->score >= 10) {
                return frandmod(10);
            }
            break;
        case 2:
            if (player->score >= 14) {
                return frandmod(10);
            }
            break;
        case 3:
            if (player->score >= 18) {
                return frandmod(10);
            }
            break;
    }
    if (player->comDif >= 2) {
        for (i = 0; i < 18; i++) {
            blk = W->blk[i];
            if (blk->unk8 != 0 && blk->unk5 != 0) {
                if (blk->pos.y >= 1700.0f) {
                    if (blk->pos.x > -400.0f && blk->pos.x < -200.0f) {
                        return 0;
                    }
                    if (blk->pos.x > -100.0f && blk->pos.x < 100.0f) {
                        return 1;
                    }
                    if (blk->pos.x > 200.0f && blk->pos.x < 300.0f) {
                        return 2;
                    }
                }
                if (blk->pos.y >= 1400.0f && blk->pos.y <= 1500.0f) {
                    if (blk->pos.x > -400.0f && blk->pos.x < -200.0f) {
                        return 3;
                    }
                    if (blk->pos.x > -100.0f && blk->pos.x < 100.0f) {
                        return 4;
                    }
                    if (blk->pos.x > 200.0f && blk->pos.x < 300.0f) {
                        return 5;
                    }
                }
                if (blk->pos.y >= 1100.0f && blk->pos.y <= 1280.0f) {
                    if (blk->pos.x > -400.0f && blk->pos.x < -200.0f) {
                        return 6;
                    }
                    if (blk->pos.x > -100.0f && blk->pos.x < 100.0f) {
                        return 7;
                    }
                    if (blk->pos.x > 200.0f && blk->pos.x < 300.0f) {
                        return 8;
                    }
                }
            }
        }
    }
    for (i = 0; i < 18; i++) {
        blk = W->blk[i];
        if (blk->unk8 != 0) {
            if (blk->pos.y >= 1700.0f) {
                if (blk->pos.x > -400.0f && blk->pos.x < -200.0f) {
                    return 0;
                }
                if (blk->pos.x > -100.0f && blk->pos.x < 100.0f) {
                    return 1;
                }
                if (blk->pos.x > 200.0f && blk->pos.x < 300.0f) {
                    return 2;
                }
            }
            if (blk->pos.y >= 1400.0f && blk->pos.y <= 1500.0f) {
                if (blk->pos.x > -400.0f && blk->pos.x < -200.0f) {
                    return 3;
                }
                if (blk->pos.x > -100.0f && blk->pos.x < 100.0f) {
                    return 4;
                }
                if (blk->pos.x > 200.0f && blk->pos.x < 300.0f) {
                    return 5;
                }
            }
            if (blk->pos.y >= 1100.0f && blk->pos.y <= 1280.0f) {
                if (blk->pos.x > -400.0f && blk->pos.x < -200.0f) {
                    return 6;
                }
                if (blk->pos.x > -100.0f && blk->pos.x < 100.0f) {
                    return 7;
                }
                if (blk->pos.x > 200.0f && blk->pos.x < 300.0f) {
                    return 8;
                }
            }
        }
    }
}

void fn_1_5D50(M788_PLAYER *player)
{
    M788_MIC *mic;
    s32 i = 0;
    s32 sel;
    mic = W->mic;
    switch (player->unk3) {
        case 0:
            if (player->unk20 >= 0.0f) {
                mic->resp = 1;
                player->unk20 = 0.0f;
                player->unk3++;
            }
            break;
        case 1:
            sel = fn_1_56F4(player);
            if ((s32)player->unk20 % 40 == 0 && (s32)frandmod(400) >= 200 && mic->unk0 == 0) {
                mic->resp = frandmod(8);
                mic->unk0 = 1;
                return;
            }
            for (i = 0; i < 9; i++) {
                if (W->ent[i].no == sel && player->unk20 >= 170.0f) {
                    if (mic->unk0 == 0) {
                        mic->resp = i + 1;
                    }
                    player->unk20 = 0.0f;
                }
            }
            if (MgTimerValueGet(W->timer) == 0) {
                mic->resp = 0;
                player->unk20 = 0.0f;
                player->unk3++;
            }
            break;
    }
    player->unk20 += 1.0f;
    if (mic->unk0 != 0) {
        mic->unk8 += 1.0f;
    }
    if (mic->unk8 >= 60.0f) {
        mic->unk8 = 0.0f;
        mic->unk0 = 0;
    }
}

void fn_1_5FAC(M788_PLAYER *player)
{
    M788_MIC *mic;
    s32 i = 0;
    s32 sel;
    mic = W->mic;
    switch (player->unk3) {
        case 0:
            if (player->unk20 >= 0.0f) {
                mic->resp = 1;
                player->unk20 = 0.0f;
                player->unk3++;
            }
            break;
        case 1:
            sel = fn_1_56F4(player);
            if ((s32)player->unk20 % 80 == 0 && (s32)frandmod(400) >= 300 && mic->unk0 == 0) {
                mic->resp = frandmod(8);
                mic->unk0 = 1;
                return;
            }
            for (i = 0; i < 9; i++) {
                if (W->ent[i].no == sel && player->unk20 >= 90.0f) {
                    if (mic->unk0 == 0) {
                        mic->resp = i + 1;
                    }
                    player->unk20 = 0.0f;
                }
            }
            if (MgTimerValueGet(W->timer) == 0) {
                mic->resp = 0;
                player->unk20 = 0.0f;
                player->unk3++;
            }
            break;
    }
    player->unk20 += 1.0f;
    if (mic->unk0 != 0) {
        mic->unk8 += 1.0f;
    }
    if (mic->unk8 >= 60.0f) {
        mic->unk8 = 0.0f;
        mic->unk0 = 0;
    }
}

void fn_1_6208(M788_PLAYER *player)
{
    M788_MIC *mic;
    s32 i = 0;
    s32 sel;
    mic = W->mic;
    switch (player->unk3) {
        case 0:
            if (player->unk20 >= 0.0f) {
                mic->resp = 1;
                player->unk20 = 0.0f;
                player->unk3++;
            }
            break;
        case 1:
            sel = fn_1_56F4(player);
            if ((s32)player->unk20 % 70 == 0 && (s32)frandmod(400) >= 325 && mic->unk0 == 0) {
                mic->resp = frandmod(8);
                mic->unk0 = 1;
                return;
            }
            for (i = 0; i < 9; i++) {
                if (W->ent[i].no == sel && player->unk20 >= 100.0f) {
                    if (mic->unk0 == 0) {
                        mic->resp = i + 1;
                    }
                    player->unk20 = 0.0f;
                }
            }
            if (MgTimerValueGet(W->timer) == 0) {
                mic->resp = 0;
                player->unk20 = 0.0f;
                player->unk3++;
            }
            break;
    }
    player->unk20 += 1.0f;
    if (mic->unk0 != 0) {
        mic->unk8 += 1.0f;
    }
    if (mic->unk8 >= 60.0f) {
        mic->unk8 = 0.0f;
        mic->unk0 = 0;
    }
}

void fn_1_6468(M788_PLAYER *player)
{
    M788_MIC *mic;
    s32 i = 0;
    s32 sel;
    mic = W->mic;
    switch (player->unk3) {
        case 0:
            if (player->unk20 >= 0.0f) {
                mic->resp = 1;
                player->unk20 = 0.0f;
                player->unk3++;
            }
            break;
        case 1:
            sel = fn_1_56F4(player);
            if ((s32)player->unk20 % 65 == 0 && (s32)frandmod(400) >= 350 && mic->unk0 == 0) {
                mic->resp = frandmod(8);
                mic->unk0 = 1;
                return;
            }
            for (i = 0; i < 9; i++) {
                if (W->ent[i].no == sel && player->unk20 >= 70.0f) {
                    if (mic->unk0 == 0) {
                        mic->resp = i + 1;
                    }
                    player->unk20 = 0.0f;
                }
            }
            if (MgTimerValueGet(W->timer) == 0) {
                mic->resp = 0;
                player->unk20 = 0.0f;
                player->unk3++;
            }
            break;
    }
    player->unk20 += 1.0f;
    if (mic->unk0 != 0) {
        mic->unk8 += 1.0f;
    }
    if (mic->unk8 >= 60.0f) {
        mic->unk8 = 0.0f;
        mic->unk0 = 0;
    }
}


void fn_1_66C4(void)
{
    s32 i = 0;
    s32 unused = 0;
    for (i = 0; i < 18; i++) {
        W->blk[i] = HuMemDirectMallocNum(HEAP_HEAP, 0x4C, HU_MEMNUM_OVL);
        memset(W->blk[i], 0, 0x4C);
    }
    fn_1_67BC();
    for (i = 0; i < 18; i++) {
        fn_1_6928(W->blk[i]);
        fn_1_6BC8(1, W->blk[i]);
    }
    fn_1_6AD4();
    fn_1_6C68();
    fn_1_6D08();
    fn_1_785C();
    fn_1_7C78();
}

void fn_1_67BC(void)
{
    s32 i = 0;
    s32 j = 0;
    s32 b[18];
    s32 a[18];
    for (i = 0; i < 18; i++) {
        b[i] = a[i] = frand() & 0xFF;
        for (j = 0; j < i; j++) {
            if (a[i] == a[j]) {
                i--;
                break;
            }
        }
    }
    fn_1_B660(b, 0, 17);
    for (i = 0; i < 18; i++) {
        for (j = 0; j < 18; j++) {
            if (a[i] == b[j]) {
                a[i] = -j;
                break;
            }
        }
    }
    for (i = 0; i < 18; i++) {
        W->blk[i]->unk5 = (a[i] > -3) ? 1 : 0;
    }
}

void fn_1_6928(M788_BLK *blk)
{
    s32 i;
    s32 cntA = 0;
    s32 cntB = 0;
    s16 mdlB;
    s16 mdlA;
    if (cntA == 0 && blk->unk5) {
        mdlA = Hu3DModelCreate(HuDataSelHeapReadNum(0xA60010, HU_MEMNUM_OVL, HEAP_MODEL));
        blk->mdlId = mdlA;
    } else if (cntB == 0 && !blk->unk5) {
        mdlB = Hu3DModelCreate(HuDataSelHeapReadNum(0xA6000C, HU_MEMNUM_OVL, HEAP_MODEL));
        blk->mdlId = mdlB;
    }
    if (cntA < 3 && blk->unk5) {
        if (blk->mdlId == 0) {
            blk->mdlId = Hu3DModelLink(mdlA);
        }
        blk->unk5 = 1;
        blk->unkC = 3;
        blk->motTbl = lbl_1_data_D0;
        cntA++;
    } else if (cntB < 15 && !blk->unk5) {
        if (blk->mdlId == 0) {
            blk->mdlId = Hu3DModelLink(mdlB);
        }
        blk->unk5 = 0;
        blk->unkC = 1;
        blk->motTbl = lbl_1_data_B8;
        cntB++;
    }
    Hu3DModelLayerSet(blk->mdlId, 0);
    Hu3DModelAttrSet(blk->mdlId, 0x4000);
    for (i = 0; i < 3; i++) {
        blk->mot[i] = Hu3DJointMotion(blk->mdlId, HuDataSelHeapReadNum(blk->motTbl[i][0], HU_MEMNUM_OVL, HEAP_MODEL));
    }
}

void fn_1_6AD4(void)
{
    M788_BLK *blk;
    s32 i = 0;
    for (i = 0; i < 18; i++) {
        blk = W->blk[i];
        if (blk) {
            blk->unk0 = 0;
            blk->active = 1;
            blk->unk8 = 0;
            blk->unk4 = 0;
            blk->unk6 = 0;
            blk->unk7 = 0;
            blk->unk34 = 0.0f;
            blk->unk3C = 4.0f;
            blk->radius = 50.0f;
            blk->func = fn_1_819C;
            blk->unk38 = 1.0f;
            Hu3DModelTPLvlSet(blk->mdlId, 1.0f);
        }
    }
}

void fn_1_6BC8(u8 no, M788_BLK *blk)
{
    Hu3DModelAttrReset(blk->mdlId, 0x40000001);
    Hu3DMotionSet(blk->mdlId, blk->mot[no]);
    Hu3DModelAttrSet(blk->mdlId, blk->motTbl[no][1]);
    Hu3DMotionTimeSet(blk->mdlId, 0.0f);
    Hu3DMotionSpeedSet(blk->mdlId, 1.0f);
}

void fn_1_6C68(void)
{
    s32 unused1 = 0;
    s32 unused2 = 0;
    s32 unused3 = 0;
    W->f80 = frand() & 1;
    W->f40 = frand() & 1;
    W->f20 = frand() & 1;
}

void fn_1_6D08(void)
{
    s32 i = 0;
    s32 j = 0;
    s32 retry = 1;
    s32 cnt3 = 0;
    s32 cnt2 = 0;
    s32 cnt1 = 0;
    s32 cnt0 = 0;
    s32 cntA = 0;
    s32 cntB = 0;
    s32 cntC = 0;
    s32 r;
    s32 keys[12];
    memset(lbl_1_bss_38, 0, sizeof(lbl_1_bss_38));
    for (i = 0; i < 12; i++) {
        lbl_1_bss_38[i].f01 = 1;
    retryA:
        r = frandmod(8);
        switch (r) {
            case 0:
                if (cnt3 >= 2) {
                    goto retryA;
                }
                lbl_1_bss_38[i].f80 = 1;
                lbl_1_bss_38[i].f40 = 1;
                lbl_1_bss_38[i].f20 = 1;
                lbl_1_bss_38[i].kind = 3;
                cnt3++;
                break;
            case 1:
                if (cnt2 >= 4) {
                    goto retryA;
                }
                lbl_1_bss_38[i].f80 = 1;
                lbl_1_bss_38[i].f40 = 1;
                lbl_1_bss_38[i].f20 = 0;
                lbl_1_bss_38[i].kind = 2;
                cnt2++;
                break;
            case 2:
                if (cnt2 >= 4) {
                    goto retryA;
                }
                lbl_1_bss_38[i].f80 = 1;
                lbl_1_bss_38[i].f40 = 0;
                lbl_1_bss_38[i].f20 = 1;
                lbl_1_bss_38[i].kind = 2;
                cnt2++;
                break;
            case 3:
                if (cnt2 >= 4) {
                    goto retryA;
                }
                lbl_1_bss_38[i].f80 = 0;
                lbl_1_bss_38[i].f40 = 1;
                lbl_1_bss_38[i].f20 = 1;
                lbl_1_bss_38[i].kind = 2;
                cnt2++;
                break;
            case 4:
                if (cnt1 >= 4) {
                    goto retryA;
                }
                lbl_1_bss_38[i].f80 = 1;
                lbl_1_bss_38[i].f40 = 0;
                lbl_1_bss_38[i].f20 = 0;
                lbl_1_bss_38[i].kind = 1;
                cnt1++;
                break;
            case 5:
                if (cnt1 >= 4) {
                    goto retryA;
                }
                lbl_1_bss_38[i].f80 = 0;
                lbl_1_bss_38[i].f40 = 1;
                lbl_1_bss_38[i].f20 = 0;
                lbl_1_bss_38[i].kind = 1;
                cnt1++;
                break;
            case 6:
                if (cnt1 >= 4) {
                    goto retryA;
                }
                lbl_1_bss_38[i].f80 = 0;
                lbl_1_bss_38[i].f40 = 0;
                lbl_1_bss_38[i].f20 = 1;
                lbl_1_bss_38[i].kind = 1;
                cnt1++;
                break;
            case 7:
                if (cnt0 >= 2) {
                    goto retryA;
                }
                lbl_1_bss_38[i].f80 = 0;
                lbl_1_bss_38[i].f40 = 0;
                lbl_1_bss_38[i].f20 = 0;
                lbl_1_bss_38[i].kind = 0;
                lbl_1_bss_38[i].f01 = 0;
                cnt0++;
                break;
            default:
                goto retryA;
        }
    retryB:
        r = frandmod(3);
        switch (r) {
            case 0:
                if (cntA >= 4) {
                    goto retryB;
                }
                lbl_1_bss_38[i].f08 = 1;
                lbl_1_bss_38[i].f10 = W->f80;
                cntA++;
                break;
            case 1:
                if (cntB >= 4) {
                    goto retryB;
                }
                lbl_1_bss_38[i].f04 = 1;
                lbl_1_bss_38[i].f10 = W->f40;
                cntB++;
                break;
            case 2:
                if (cntC >= 4) {
                    goto retryB;
                }
                lbl_1_bss_38[i].f02 = 1;
                lbl_1_bss_38[i].f10 = W->f20;
                cntC++;
                break;
            default:
                goto retryB;
        }
        retry = 1;
        while (retry) {
            retry = 0;
            lbl_1_bss_38[i].key = keys[i] = frand() & 0xFF;
            for (j = 0; j < i; j++) {
                if (lbl_1_bss_38[i].key == lbl_1_bss_38[j].key) {
                    retry = 1;
                    break;
                }
            }
        }
    }
    fn_1_B660(keys, 0, 11);
    for (i = 0; i < 12; i++) {
        for (j = 0; j < 12; j++) {
            if (lbl_1_bss_38[i].key == keys[j]) {
                lbl_1_bss_38[i].key = -j;
            }
        }
    }
    for (i = 0; i < 12; i++) {
        lbl_1_bss_38[i].key *= -1;
    }
    fn_1_74B8();
}

void fn_1_74B8(void)
{
    s32 i = 0;
    s32 j = 0;
    s32 nA = 0;
    s32 nB = 0;
    s32 nC = 0;
    u32 a[4];
    u32 b[4];
    u32 c[4];
    for (i = 0; i < 12; i++) {
        for (j = 0; j < 12; j++) {
            if (i == lbl_1_bss_38[j].key) {
                if (lbl_1_bss_38[j].f08) {
                    a[nA] = lbl_1_bss_38[j].key;
                    nA++;
                }
                if (lbl_1_bss_38[j].f04) {
                    b[nB] = lbl_1_bss_38[j].key;
                    nB++;
                }
                if (lbl_1_bss_38[j].f02) {
                    c[nC] = lbl_1_bss_38[j].key;
                    nC++;
                }
            }
        }
    }
    for (i = 0; i < 12; i++) {
        if (a[0] == lbl_1_bss_38[i].key && lbl_1_bss_38[i].kind == 0) {
            fn_1_770C(i, a);
        }
        if (b[0] == lbl_1_bss_38[i].key && lbl_1_bss_38[i].kind == 0) {
            fn_1_770C(i, b);
        }
        if (c[0] == lbl_1_bss_38[i].key && lbl_1_bss_38[i].kind == 0) {
            fn_1_770C(i, c);
        }
    }
}

void fn_1_770C(s32 no, u32 *list)
{
    s32 i;
    s32 j;
    u32 tmp;
    for (i = 0; i < 12; i++) {
        if (list[1] == lbl_1_bss_38[i].key) {
            if (lbl_1_bss_38[i].kind != 0) {
                tmp = lbl_1_bss_38[no].key;
                lbl_1_bss_38[no].key = lbl_1_bss_38[i].key;
                lbl_1_bss_38[i].key = tmp;
                return;
            }
            for (j = 0; j < 12; j++) {
                if (list[2] == lbl_1_bss_38[j].key) {
                    tmp = lbl_1_bss_38[no].key;
                    lbl_1_bss_38[no].key = lbl_1_bss_38[j].key;
                    lbl_1_bss_38[j].key = tmp;
                    return;
                }
            }
        }
    }
}

void fn_1_785C(void)
{
    M788_BLK *blk;
    s32 j = 0;
    s32 k = 0;
    s32 i = 0;
    s32 n = 0;
    for (i = 0; i < 12; i++) {
        for (j = 0; j < 12; j++) {
            if (i == lbl_1_bss_38[j].key) {
                for (k = 0; k < 3; k++) {
                    blk = W->blk[n];
                    if (lbl_1_bss_38[j].kind == 0) {
                        break;
                    }
                    if (!lbl_1_bss_38[j].f80 && !lbl_1_bss_38[j].f40 && !lbl_1_bss_38[j].f20) {
                        break;
                    }
                    blk->rot.y = lbl_1_bss_38[j].f10 ? 1.0f : -1.0f;
                    blk->pos.x = -500.0f * blk->rot.y;
                    blk->pos.z = -2150.0f;
                    if (lbl_1_bss_38[j].f08) {
                        blk->pos.y = 1740.0f;
                        blk->unk1 = 0;
                    } else if (lbl_1_bss_38[j].f04) {
                        blk->pos.y = 1470.0f;
                        blk->unk1 = 1;
                    } else if (lbl_1_bss_38[j].f02) {
                        blk->pos.y = 1200.0f;
                        blk->unk1 = 2;
                    }
                    blk->unk6 = lbl_1_bss_38[j].kind;
                    if (lbl_1_bss_38[j].f80) {
                        lbl_1_bss_38[j].f80 = 0;
                        blk->unk7 = 1;
                    } else if (lbl_1_bss_38[j].f40) {
                        lbl_1_bss_38[j].f40 = 0;
                        blk->unk7 = 2;
                    } else if (lbl_1_bss_38[j].f20) {
                        lbl_1_bss_38[j].f20 = 0;
                        blk->unk7 = 3;
                    }
                    blk->unk34 = 75.0f * (blk->unk7 - 1);
                    Hu3DModelPosSet(blk->mdlId, blk->pos.x, blk->pos.y, blk->pos.z);
                    Hu3DModelRotSet(blk->mdlId, blk->rot.x, 45.0f * blk->rot.y, blk->rot.z);
                    n++;
                }
            }
        }
    }
}

void fn_1_7C78(void)
{
    s32 i;
    s32 j;
    M788_BLK *blk;
    s32 k;
    s32 cntA = 0;
    s32 cntB = 0;
    s32 cntC = 0;
    s32 m = 0;
    s32 n = 0;
    s32 idxA;
    s32 idxB;
    s32 idxC;
    s32 sorted[3];
    s32 raw[3];
    float ofsA[3] = { 61.0f, 151.0f, 301.0f };
    float ofsB[3] = { 180.0f, 70.0f, 0.0f };
    for (i = 0; i < 3; i++) {
        raw[i] = sorted[i] = frand() & 0xFF;
        for (j = 0; j < i; j++) {
            if (raw[i] == raw[j]) {
                i--;
                break;
            }
        }
    }
    fn_1_B660(sorted, 0, 2);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (raw[i] == sorted[j]) {
                raw[i] = -j;
                break;
            }
        }
    }
    idxA = -raw[0];
    idxB = -raw[1];
    idxC = -raw[2];
    for (k = 0; k < 12; k++) {
        for (i = 0; i < 12; i++) {
            if (k == lbl_1_bss_38[i].key) {
                if (lbl_1_bss_38[i].f08) {
                    cntA++;
                } else if (lbl_1_bss_38[i].f04) {
                    cntB++;
                } else if (lbl_1_bss_38[i].f02) {
                    cntC++;
                }
                m = 0;
                for (j = 0; j < 3; j++) {
                    blk = W->blk[n];
                    if (lbl_1_bss_38[i].kind == 0) {
                        break;
                    }
                    if (lbl_1_bss_38[i].kind > m) {
                        if (lbl_1_bss_38[i].f08) {
                            blk->unk34 += 225.0f * (cntA - 1) + ofsA[idxA];
                            if (cntA > 1) {
                                blk->unk34 += ofsB[idxA];
                            }
                        } else if (lbl_1_bss_38[i].f04) {
                            blk->unk34 += 225.0f * (cntB - 1) + ofsA[idxB];
                            if (cntB > 1) {
                                blk->unk34 += ofsB[idxB];
                            }
                        } else if (lbl_1_bss_38[i].f02) {
                            blk->unk34 += 225.0f * (cntC - 1) + ofsA[idxC];
                            if (cntC > 1) {
                                blk->unk34 += ofsB[idxC];
                            }
                        }
                        m++;
                        n++;
                    }
                }
            }
        }
    }
}

void fn_1_8108(s16 time)
{
    s32 i = 0;
    s32 unused = 0;
    M788_BLK *blk;
    M788_BLKFUNC func;
    for (i = 0; i < 18; i++) {
        blk = W->blk[i];
        if (blk->func) {
            func = blk->func;
            func(blk, time);
        }
    }
}

s32 fn_1_819C(M788_BLK *blk, s16 time)
{
    s32 i;
    s32 r;
    float t;
    if (blk->pos.x > -1500.0f && blk->pos.x < 1500.0f && time > blk->unk34) {
        blk->unk8 = 1;
        blk->pos.x += blk->unk3C * blk->rot.y;
        Hu3DModelAttrReset(blk->mdlId, 1);
        Hu3DModelPosSet(blk->mdlId, blk->pos.x, blk->pos.y, blk->pos.z);
        Hu3DModelRotSet(blk->mdlId, blk->rot.x, 45.0f * blk->rot.y, blk->rot.z);
    } else {
        blk->unk8 = 0;
        r = frand() & 10;
        t = r / 10.0f;
        Hu3DModelAttrSet(blk->mdlId, 1);
        Hu3DMotionTimeSet(blk->mdlId, t);
        Hu3DMotionSpeedSet(blk->mdlId, 1.0f);
    }
    if (time == blk->unk34 - 60.0f) {
        for (i = 0; i < 4; i++) {
            if (!W->effB[i]->func) {
                switch (blk->unk1) {
                    case 0:
                        W->effB[i]->pos.y = 1690.0f;
                        break;
                    case 1:
                        W->effB[i]->pos.y = 1420.0f;
                        break;
                    case 2:
                        W->effB[i]->pos.y = 1150.0f;
                        break;
                }
                W->effB[i]->pos.x = blk->rot.y < 0.0f ? 500.0f : -500.0f;
                W->effB[i]->pos.z = -2010.0f;
                W->effB[i]->func = fn_1_9068;
                i = 4;
            }
        }
    }
    if (time > blk->unk34 + 1000.0f / blk->unk3C) {
        blk->active = 0;
        blk->unk8 = 0;
        blk->func = NULL;
        Hu3DModelAttrSet(blk->mdlId, 1);
    }
    return 0;
}

s32 fn_1_8578(void)
{
    M788_BLK *blk;
    s32 i = 0;
    s32 found = 0;
    s32 cnt = 0;
    for (i = 0; i < 18; i++) {
        blk = W->blk[i];
        if (blk->active) {
            fn_1_B0EC(blk);
            blk->unk38 = 1.0f;
            blk->active = 0;
            blk->unk3 = 1;
            cnt++;
        } else if (blk->unk3) {
            blk->unk38 -= 0.05f;
            fn_1_B608(blk, 255.0f * blk->unk38);
            cnt++;
            if (blk->unk38 <= 0.0f) {
                fn_1_B584(blk);
                Hu3DModelTPLvlSet(blk->mdlId, 0.0f);
                Hu3DModelAttrReset(blk->mdlId, 0x40000001);
                Hu3DMotionSet(blk->mdlId, blk->mot[1]);
                Hu3DModelAttrSet(blk->mdlId, blk->motTbl[1][1]);
                Hu3DMotionTimeSet(blk->mdlId, 0.0f);
                Hu3DMotionSpeedSet(blk->mdlId, 1.0f);
                Hu3DModelAttrSet(blk->mdlId, 1);
                blk->unk3 = 0;
                blk->unk8 = 0;
                blk->func = NULL;
                cnt--;
            }
        }
        if (cnt >= 3) {
            return 1;
        }
        if (blk->func != NULL) {
            found = 1;
        }
    }
    if (found) {
        return 1;
    }
    return 0;
}

void fn_1_8760(M788_BLK *blk, s16 time)
{
    s32 se;
    switch (blk->unk0) {
        case 0:
            W->eff[1]->pos.x = blk->pos.x;
            W->eff[1]->pos.y = blk->pos.y;
            W->eff[1]->pos.z = 100.0f + blk->pos.z;
            W->eff[1]->func = fn_1_8D5C;
            W->player[W->playerNo]->score += blk->unkC;
            Hu3DModelAttrReset(blk->mdlId, 0x40000001);
            Hu3DMotionSet(blk->mdlId, blk->mot[2]);
            Hu3DModelAttrSet(blk->mdlId, blk->motTbl[2][1]);
            Hu3DMotionTimeSet(blk->mdlId, 0.0f);
            Hu3DMotionSpeedSet(blk->mdlId, 1.0f);
            Hu3DModelRotSet(blk->mdlId, 0.0f, 0.0f, 0.0f);
            fn_1_B0EC(blk);
            blk->unk38 = 1.0f;
            if (blk->unk6) {
                se = HuAudFXPlay(0x7D1);
            } else {
                se = HuAudFXPlay(0x7D0);
            }
            fn_1_97A8(se, &blk->pos, 1);
            blk->unk0++;
            break;
        case 1:
            blk->unk38 -= 0.05f;
            fn_1_B608(blk, 255.0f * blk->unk38);
            if (blk->unk38 <= 0.0f) {
                Hu3DModelTPLvlSet(blk->mdlId, 0.0f);
                blk->unk0++;
            }
            break;
        case 2:
            fn_1_B584(blk);
            Hu3DModelAttrReset(blk->mdlId, 0x40000001);
            Hu3DMotionSet(blk->mdlId, blk->mot[1]);
            Hu3DModelAttrSet(blk->mdlId, blk->motTbl[1][1]);
            Hu3DMotionTimeSet(blk->mdlId, 0.0f);
            Hu3DMotionSpeedSet(blk->mdlId, 1.0f);
            Hu3DModelAttrSet(blk->mdlId, 1);
            blk->func = NULL;
            blk->unk0 = -1;
            blk->active = 0;
            blk->unk8 = 0;
            break;
    }
}

void fn_1_8A4C(void)
{
}

void fn_1_8A50(u32 dataNum, s32 no)
{
    M788_EFF *eff;
    eff = HuMemDirectMallocNum(HEAP_HEAP, 0x24, HU_MEMNUM_OVL);
    W->eff[no] = eff;
    memset(eff, 0, 0x24);
    eff->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(eff->mdlId, 1);
    Hu3DModelLayerSet(eff->mdlId, 2);
    eff->pos.x = 0.0f;
    eff->pos.y = 0.0f;
    eff->pos.z = 0.0f;
    eff->rot.x = 0.0f;
    eff->rot.y = 0.0f;
    eff->rot.z = 0.0f;
    eff->unk4 = 0.0f;
    eff->func = NULL;
    Hu3DModelAttrSet(eff->mdlId, 1);
    Hu3DModelAttrSet(eff->mdlId, 0x40000002);
    Hu3DModelAttrSet(eff->mdlId, 0x4000);
    Hu3DMotionTimeSet(eff->mdlId, 0.0f);
    Hu3DMotionSpeedSet(eff->mdlId, 1.0f);
    Hu3DModelPosSet(eff->mdlId, eff->pos.x, eff->pos.y, eff->pos.z);
    Hu3DModelRotSet(eff->mdlId, eff->rot.x, eff->rot.y, eff->rot.z);
}

void fn_1_8BDC(void)
{
    M788_EFF *eff;
    s32 i = 0;
    M788_EFFFUNC func;
    for (i = 0; i < 2; i++) {
        eff = W->eff[i];
        if (eff != NULL && eff->func) {
            func = eff->func;
            func(eff);
        }
    }
    fn_1_8FD8();
}

void fn_1_8C70(M788_EFF *eff)
{
    Hu3DModelAttrReset(eff->mdlId, 1);
    Hu3DModelAttrReset(eff->mdlId, 0x40000002);
    Hu3DMotionTimeSet(eff->mdlId, 0.0f);
    Hu3DMotionSpeedSet(eff->mdlId, 1.0f);
    eff->func = fn_1_8CE8;
}

void fn_1_8CE8(M788_EFF *eff)
{
    if (Hu3DMotionEndCheck(eff->mdlId)) {
        Hu3DModelAttrSet(eff->mdlId, 1);
        eff->func = NULL;
    }
    Hu3DModelPosSet(eff->mdlId, eff->pos.x, eff->pos.y, eff->pos.z);
    Hu3DModelRotSet(eff->mdlId, eff->rot.x, eff->rot.y, eff->rot.z);
}

void fn_1_8D5C(M788_EFF *eff)
{
    Hu3DModelAttrReset(eff->mdlId, 1);
    Hu3DModelAttrReset(eff->mdlId, 0x40000002);
    Hu3DMotionTimeSet(eff->mdlId, 0.0f);
    Hu3DMotionSpeedSet(eff->mdlId, 1.0f);
    eff->func = fn_1_8DD4;
}

void fn_1_8DD4(M788_EFF *eff)
{
    if (Hu3DMotionEndCheck(eff->mdlId)) {
        Hu3DModelAttrSet(eff->mdlId, 1);
        eff->func = NULL;
    }
    Hu3DModelPosSet(eff->mdlId, eff->pos.x, eff->pos.y, eff->pos.z);
    Hu3DModelRotSet(eff->mdlId, eff->rot.x, eff->rot.y, eff->rot.z);
}

void fn_1_8E48(s32 no)
{
    M788_EFF *eff;
    eff = HuMemDirectMallocNum(HEAP_HEAP, 0x24, HU_MEMNUM_OVL);
    W->effB[no] = eff;
    memset(eff, 0, 0x24);
    eff->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_8C[2], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(eff->mdlId, 1);
    Hu3DModelLayerSet(eff->mdlId, 2);
    eff->pos.x = 0.0f;
    eff->pos.y = 0.0f;
    eff->pos.z = 0.0f;
    eff->rot.x = 0.0f;
    eff->rot.y = 0.0f;
    eff->rot.z = 0.0f;
    eff->unk4 = 0.0f;
    eff->func = NULL;
    Hu3DModelAttrSet(eff->mdlId, 1);
    Hu3DModelAttrSet(eff->mdlId, 0x40000002);
    Hu3DModelAttrSet(eff->mdlId, 0x4000);
    Hu3DMotionTimeSet(eff->mdlId, 0.0f);
    Hu3DMotionSpeedSet(eff->mdlId, 1.0f);
    Hu3DModelPosSet(eff->mdlId, eff->pos.x, eff->pos.y, eff->pos.z);
    Hu3DModelRotSet(eff->mdlId, eff->rot.x, eff->rot.y, eff->rot.z);
}

void fn_1_8FD8(void)
{
    M788_EFF *eff;
    s32 i = 0;
    M788_EFFFUNC func;
    for (i = 0; i < 4; i++) {
        eff = W->effB[i];
        if (eff != NULL && eff->func) {
            func = eff->func;
            func(eff);
        }
    }
}

void fn_1_9068(M788_EFF *eff)
{
    Hu3DModelAttrReset(eff->mdlId, 1);
    Hu3DModelAttrReset(eff->mdlId, 0x40000002);
    Hu3DMotionTimeSet(eff->mdlId, 0.0f);
    Hu3DMotionSpeedSet(eff->mdlId, 1.0f);
    eff->func = fn_1_90E0;
}

void fn_1_90E0(M788_EFF *eff)
{
    if (Hu3DMotionEndCheck(eff->mdlId)) {
        Hu3DModelAttrSet(eff->mdlId, 1);
        eff->func = NULL;
    }
    Hu3DModelPosSet(eff->mdlId, eff->pos.x, eff->pos.y, eff->pos.z);
    Hu3DModelRotSet(eff->mdlId, eff->rot.x, eff->rot.y, eff->rot.z);
}


void fn_1_9154(void)
{
    HuVec2f size;
    HuWinMesMaxSizeGet(HuWinMesMaxNumGet(0x2B0000), &size, 0x2B0000);
    W->winId = HuWinExCreateFrame(-10000.0f, 346.0f, 0x220, size.y, -1, 1);
    HuWinDispOff(W->winId);
}

void fn_1_91E8(void)
{
    M788_PLAYER *player = W->player[W->playerNo];
    M788_SCOREFUNC func;
    if (player->scoreFunc) {
        func = player->scoreFunc;
        func(player->score);
    }
}

void fn_1_9260(s16 score)
{
    M788_PLAYER *player = W->player[W->playerNo];
    MgScoreValueIntSet(player->scoreObj, score);
}

void fn_1_92C0(void)
{
    MGTIMER *timer = MgTimerCreate(0);
    MgTimerParamSet(timer, 1200, 0, 0);
    MgTimerPosSet(timer, 288.0f, 61.0f);
    W->timer = timer;
}

void fn_1_9334(void)
{
    MgTimerModeOnSet(W->timer, 0);
    MgTimerParamSet(W->timer, 1200, 0, 0);
}

void fn_1_9388(void)
{
    M788_MIC *mic = HuMemDirectMallocNum(HEAP_HEAP, 0x10, HU_MEMNUM_OVL);
    memset(mic, 0, 0x10);
    HuMCInit(0);
    HuMCConfThresholdSet(100);
    mic->ctxYes = HuMCContextCreate("/mic/ctx/mg_yes");
    mic->ctxWords = HuMCContextCreate("/mic/ctx/m788_words");
    W->mic = mic;
}

s32 fn_1_9410(void)
{
    M788_MIC *mic = W->mic;
    M788_MICFUNC func;
    if (mic->func) {
        func = mic->func;
        return func(mic);
    } else {
        return 0;
    }
}

void fn_1_9474(HUMC_RESPONSE *resp)
{
    M788_MIC *mic = W->mic;
    if (resp->result != 0 || resp->nbrWords == 0) {
        return;
    }
    if (resp->conf < 2000) {
        mic->resp = 100;
        return;
    }
    mic->resp = 0;
    switch (resp->itemP[0]) {
        case 0:
            mic->resp = 1;
            break;
        default:
            mic->resp = 0;
            break;
    }
    OSReport("Result %d\n", resp->val);
}

void fn_1_952C(HUMC_RESPONSE *resp)
{
    M788_MIC *mic = W->mic;
    if (resp->result != 0 || resp->nbrWords == 0) {
        return;
    }
    if (resp->conf < 3000) {
        mic->resp = 100;
        return;
    }
    switch (resp->itemP[0]) {
        case 0:
            mic->resp = 1;
            break;
        case 1:
            mic->resp = 2;
            break;
        case 2:
            mic->resp = 3;
            break;
        case 3:
            mic->resp = 4;
            break;
        case 4:
            mic->resp = 5;
            break;
        case 5:
            mic->resp = 6;
            break;
        case 6:
            mic->resp = 7;
            break;
        case 7:
            mic->resp = 8;
            break;
        case 8:
            mic->resp = 9;
            break;
        default:
            mic->resp = 0;
            break;
    }
    OSReport("Result %d\n", resp->val);
}

void fn_1_9650(M788_MIC *mic)
{
    M788_OBJ *obj;
    M788_ENT *ent;
    s32 i;
    u16 no;
    if (mic->resp != 0 && mic->resp < 10) {
        no = mic->resp;
        i = 0;
        ent = &W->ent[no - 1];
        for (i = 0; i < 5; i++) {
            obj = W->obj[i];
            if (!obj->f20 && !W->f10) {
                obj->f80 = 1;
                obj->dest.x = ent->pos.x;
                obj->dest.y = ent->pos.y;
                obj->dest.z = ent->pos.z;
                break;
            }
        }
    }
    mic->resp = 0;
}

void fn_1_9758(void)
{
    M788_MIC *mic = W->mic;
    HuMCSessionClose();
    HuMCResponseGet();
    HuMCContextKill(mic->ctxYes);
    HuMCContextKill(mic->ctxWords);
    HuMCClose();
}

void fn_1_97A8(s32 seNo, HuVecF *pos, s16 camBit)
{
    float scale;
    HuVecF pos2d;
    s32 panMin = 48;
    s32 panMax = 80;
    s32 pan;
    scale = 640.0f / (panMax - panMin);
    Hu3D3Dto2D(pos, camBit, &pos2d);
    if (pos2d.x <= 0.0f && pos2d.x >= 640.0f) {
    } else {
        return;
    }
    if (pos2d.y <= 0.0f && pos2d.y >= 480.0f) {
    } else {
        return;
    }
    pan = panMin + (s32)(pos2d.x / panMax);
    HuAudFXPanning(seNo, pan);
}

void fn_1_98FC(void)
{
    s32 unused = 0;
    HuVecF dir;
    float dist;
    float dist2;

    Hu3DCameraPosGet(1, &lbl_1_bss_4.pos, &lbl_1_bss_4.up, &lbl_1_bss_4.target);
    if (HuPadBtn[0] & 8) {
        lbl_1_bss_4.pos.y += 20.0f;
        lbl_1_bss_4.target.y += 20.0f;
    }
    if (HuPadBtn[0] & 4) {
        lbl_1_bss_4.pos.y -= 20.0f;
        lbl_1_bss_4.target.y -= 20.0f;
    }
    if (HuPadBtn[0] & 2) {
        lbl_1_bss_4.pos.x += 20.0f;
        lbl_1_bss_4.target.x += 20.0f;
    }
    if (HuPadBtn[0] & 1) {
        lbl_1_bss_4.pos.x -= 20.0f;
        lbl_1_bss_4.target.x -= 20.0f;
    }
    if (HuPadStkY[0] < -5 || HuPadStkY[0] > 5) {
        lbl_1_bss_4.pos.x += HuPadStkY[0] * cos(M_PI * (lbl_1_bss_4.unk24 - 90.0f) / 180.0);
        lbl_1_bss_4.target.x += HuPadStkY[0] * cos(M_PI * (lbl_1_bss_4.unk24 - 90.0f) / 180.0);
        lbl_1_bss_4.pos.y += HuPadStkY[0] * cos(M_PI * (lbl_1_bss_4.unk28 - 90.0f) / 180.0);
        lbl_1_bss_4.target.y += HuPadStkY[0] * cos(M_PI * (lbl_1_bss_4.unk28 - 90.0f) / 180.0);
        lbl_1_bss_4.pos.z += HuPadStkY[0] * sin(M_PI * (lbl_1_bss_4.unk24 - 90.0f) / 180.0);
        lbl_1_bss_4.target.z += HuPadStkY[0] * sin(M_PI * (lbl_1_bss_4.unk24 - 90.0f) / 180.0);
    }
    dist = sqrt((lbl_1_bss_F8->cam.target.z - lbl_1_bss_F8->cam.pos.z) * (lbl_1_bss_F8->cam.target.z - lbl_1_bss_F8->cam.pos.z));
    dist2 = sqrt((lbl_1_bss_4.target.z - lbl_1_bss_4.pos.z) * (lbl_1_bss_4.target.z - lbl_1_bss_4.pos.z)
        + (lbl_1_bss_4.target.y - lbl_1_bss_4.pos.y) * (lbl_1_bss_4.target.y - lbl_1_bss_4.pos.y));
    dir.x = lbl_1_bss_4.target.x - lbl_1_bss_4.pos.x;
    dir.y = lbl_1_bss_4.target.y - lbl_1_bss_4.pos.y;
    dir.z = lbl_1_bss_4.target.z - lbl_1_bss_4.pos.z;
    if (HuPadStkX[0] > 5) {
        lbl_1_bss_4.unk24 += 1.0f;
        if (lbl_1_bss_4.unk24 > 360.0f) {
            lbl_1_bss_4.unk24 = 0.0f;
        }
        lbl_1_bss_4.target.x = lbl_1_bss_4.pos.x + dist * cos(M_PI * (lbl_1_bss_4.unk24 - 90.0f) / 180.0);
        lbl_1_bss_4.target.z = lbl_1_bss_4.pos.z + dist * sin(M_PI * (lbl_1_bss_4.unk24 - 90.0f) / 180.0);
    }
    if (HuPadStkX[0] < -5) {
        lbl_1_bss_4.unk24 -= 1.0f;
        if (lbl_1_bss_4.unk24 > 360.0f) {
            lbl_1_bss_4.unk24 = 0.0f;
        }
        lbl_1_bss_4.target.x = lbl_1_bss_4.pos.x + dist * cos(M_PI * (lbl_1_bss_4.unk24 - 90.0f) / 180.0);
        lbl_1_bss_4.target.z = lbl_1_bss_4.pos.z + dist * sin(M_PI * (lbl_1_bss_4.unk24 - 90.0f) / 180.0);
    }
    if (HuPadSubStkX[0] < -32) {
        lbl_1_bss_4.unk24 -= 1.0f;
        if (lbl_1_bss_4.unk24 > 360.0f) {
            lbl_1_bss_4.unk24 = 0.0f;
        }
        lbl_1_bss_4.target.x = lbl_1_bss_4.pos.x + dist * cos(M_PI * (lbl_1_bss_4.unk24 - 90.0f) / 180.0);
        lbl_1_bss_4.target.z = lbl_1_bss_4.pos.z + dist * sin(M_PI * (lbl_1_bss_4.unk24 - 90.0f) / 180.0);
    }
    if (HuPadSubStkX[0] > 32) {
        lbl_1_bss_4.unk24 += 1.0f;
        if (lbl_1_bss_4.unk24 > 360.0f) {
            lbl_1_bss_4.unk24 = 0.0f;
        }
        lbl_1_bss_4.target.x = lbl_1_bss_4.pos.x + dist * cos(M_PI * (lbl_1_bss_4.unk24 - 90.0f) / 180.0);
        lbl_1_bss_4.target.z = lbl_1_bss_4.pos.z + dist * sin(M_PI * (lbl_1_bss_4.unk24 - 90.0f) / 180.0);
    }
    if (HuPadSubStkY[0] > 32) {
        lbl_1_bss_4.unk28 += 1.0f;
        if (lbl_1_bss_4.unk28 > 360.0f) {
            lbl_1_bss_4.unk28 = 0.0f;
        }
        lbl_1_bss_4.target.y = lbl_1_bss_4.pos.y + dist * cos(M_PI * (lbl_1_bss_4.unk28 - 90.0f) / 180.0);
        lbl_1_bss_4.target.z = lbl_1_bss_4.pos.z + dist * sin(M_PI * (lbl_1_bss_4.unk24 - 90.0f) / 180.0);
    }
    if (HuPadSubStkY[0] < -32) {
        lbl_1_bss_4.unk28 -= 1.0f;
        if (lbl_1_bss_4.unk28 < -360.0f) {
            lbl_1_bss_4.unk28 = 0.0f;
        }
        lbl_1_bss_4.target.y = lbl_1_bss_4.pos.y + dist * cos(M_PI * (lbl_1_bss_4.unk28 - 90.0f) / 180.0);
        lbl_1_bss_4.target.z = lbl_1_bss_4.pos.z + dist * sin(M_PI * (lbl_1_bss_4.unk24 - 90.0f) / 180.0);
    }
    Hu3DCameraPosSet(1, lbl_1_bss_4.pos.x, lbl_1_bss_4.pos.y, lbl_1_bss_4.pos.z, lbl_1_bss_4.up.x, lbl_1_bss_4.up.y, lbl_1_bss_4.up.z,
        lbl_1_bss_4.target.x, lbl_1_bss_4.target.y, lbl_1_bss_4.target.z);
    if (HuPadBtn[0] & 0x800) {
        lbl_1_bss_4.unk24 = 0.0f;
        lbl_1_bss_4.unk28 = 0.0f;
        lbl_1_bss_F8->cam = lbl_1_data_E8[0];
        Hu3DCameraPerspectiveSet(1, lbl_1_data_E8[0].fov, 60.0f, 25000.0f, 1.2f);
        Hu3DCameraPosSet(1, lbl_1_data_E8[0].pos.x, lbl_1_data_E8[0].pos.y, lbl_1_data_E8[0].pos.z, lbl_1_data_E8[0].up.x, lbl_1_data_E8[0].up.y,
            lbl_1_data_E8[0].up.z, lbl_1_data_E8[0].target.x, lbl_1_data_E8[0].target.y, lbl_1_data_E8[0].target.z);
    }
    if (HuPadBtn[0] & 0x200) {
        lbl_1_bss_4.unk24 = 0.0f;
        lbl_1_bss_4.unk28 = 0.0f;
        lbl_1_bss_F8->cam = lbl_1_data_E8[1];
        Hu3DCameraPerspectiveSet(1, lbl_1_data_E8[1].fov, 60.0f, 25000.0f, 1.2f);
        Hu3DCameraPosSet(1, lbl_1_data_E8[1].pos.x, lbl_1_data_E8[1].pos.y, lbl_1_data_E8[1].pos.z, lbl_1_data_E8[1].up.x, lbl_1_data_E8[1].up.y,
            lbl_1_data_E8[1].up.z, lbl_1_data_E8[1].target.x, lbl_1_data_E8[1].target.y, lbl_1_data_E8[1].target.z);
    }
    if (HuPadBtn[0] & 0x400) {
        lbl_1_bss_4.unk24 = 0.0f;
        lbl_1_bss_4.unk28 = 0.0f;
        lbl_1_bss_F8->cam = lbl_1_data_E8[2];
        Hu3DCameraPerspectiveSet(1, lbl_1_data_E8[2].fov, 60.0f, 25000.0f, 1.2f);
        Hu3DCameraPosSet(1, lbl_1_data_E8[2].pos.x, lbl_1_data_E8[2].pos.y, lbl_1_data_E8[2].pos.z, lbl_1_data_E8[2].up.x, lbl_1_data_E8[2].up.y,
            lbl_1_data_E8[2].up.z, lbl_1_data_E8[2].target.x, lbl_1_data_E8[2].target.y, lbl_1_data_E8[2].target.z);
    }
    print8(200, 100, 1.8f, "VECX:%f", lbl_1_bss_4.up.x);
    print8(200, 116, 1.8f, "VECY:%f", lbl_1_bss_4.up.y);
    print8(200, 132, 1.8f, "VECZ:%f", lbl_1_bss_4.up.z);
    print8(100, 300, 1.8f, "POSX:%f", lbl_1_bss_4.pos.x);
    print8(100, 316, 1.8f, "POSY:%f", lbl_1_bss_4.pos.y);
    print8(100, 332, 1.8f, "POSZ:%f", lbl_1_bss_4.pos.z);
    print8(100, 348, 1.8f, "LOOKX:%f", lbl_1_bss_4.target.x);
    print8(100, 364, 1.8f, "LOOKY:%f", lbl_1_bss_4.target.y);
    print8(100, 380, 1.8f, "LOOKZ:%f", lbl_1_bss_4.target.z);
    print8(100, 396, 1.8f, "XROT:%f", lbl_1_bss_4.unk24);
    print8(100, 412, 1.8f, "YROT:%f", lbl_1_bss_4.unk28);
    print8(100, 428, 1.8f, "ATAN:%f", 180.0 * (acos(dir.z / dist2) / M_PI));
}
