#include "REL/m740dll.h"

typedef struct M740_PLAYER_s {
    MGPLAYER *player; // 0x00
    s16 unk4; // 0x04
    s16 no; // 0x06
    s16 unk8; // 0x08
    s16 grpNo; // 0x0A
    u8 unkC[0x2C - 0xC];
} M740_PLAYER; // size 0x2C

typedef struct M740_TEAM_s {
    s16 no; // 0x00
    s16 playerNo[2]; // 0x02
    s16 mdlId; // 0x06
    u8 unk8[0x7C - 0x8];
    s16 mode; // 0x7C
    u8 unk7E[2];
    float unk80; // 0x80
    u8 unk84[0xA0 - 0x84];
} M740_TEAM; // size 0xA0

void fn_1_2CC(void);
void fn_1_7B0(OMOBJ *obj);
void fn_1_A04(OMOBJ *obj);
void fn_1_B20(OMOBJ *obj);
void fn_1_1014(OMOBJ *obj);
void fn_1_1774(OMOBJ *obj);
void fn_1_1898(OMOBJ *obj);
void fn_1_1918(OMOBJ *obj);
void fn_1_19B4(OMOBJ *obj);
void fn_1_2E00(OMOBJ *obj);
void fn_1_68BC(OMOBJ *obj);
void fn_1_7728(OMOBJ *obj);

extern MGSEQ_PARAM lbl_1_data_0;
extern s32 lbl_1_data_28;
extern s32 lbl_1_data_384;
extern HuVecF lbl_1_data_400;
extern HuVecF lbl_1_data_418;
extern HuVecF lbl_1_data_424;
extern HuVecF lbl_1_data_43C;
extern HuVecF lbl_1_data_448;
extern HuVecF lbl_1_data_470;

s32 lbl_1_bss_1A84[2];
u16 lbl_1_bss_1A78[6];
OMOBJ *lbl_1_bss_1A5C;
u8 lbl_1_bss_94[0x19C8];
u8 lbl_1_bss_54[0x40];
M740_CAMERA *lbl_1_bss_44;
M740_PLAYER *lbl_1_bss_30[4];
s32 lbl_1_bss_2C;
s32 lbl_1_bss_28;
s16 lbl_1_bss_24;
M740_TEAM *lbl_1_bss_1C[2];
ANIMDATA *lbl_1_bss_18;
s32 lbl_1_bss_14;
s32 lbl_1_bss_10;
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
    lightId = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, -1.0f, -1.0f, -1.0f, 255, 255, 255);
    Hu3DGLightInfinitytSet(lightId);
    {
        HuVecF pos = { -100.0f, 8000.0f, 0.0f };
        HuVecF up = { 0.0f, 1.0f, 0.0f };
        HuVecF target = { 0.0f, 0.0f, 0.0f };
        Hu3DShadowMultiCreate(24.0f, 100.0f, 10000.0f, 3);
        Hu3DShadowMultiColSet(50, 70, 90, 3);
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
        HuPrcVSleep();
    }
}

void fn_1_2F0(void)
{
    OMOBJ *obj;

    obj = omAddObjEx(lbl_1_bss_4, 100, 0, 0, 0, fn_1_7B0);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M740_MAIN), HU_MEMNUM_OVL);
    memset(obj->data, 0, sizeof(M740_MAIN));
    MgSeqModeNext();
}

void fn_1_368(void)
{
}

void fn_1_36C(void)
{
    if (lbl_1_data_28 == -1) {
        if (lbl_1_bss_0 == 5) {
            lbl_1_data_28 = HuAudSStreamPlay(0x3D);
        }
        lbl_1_bss_0++;
    }
}

void fn_1_3E0(void)
{
}

void fn_1_3E4(void)
{
    if (lbl_1_data_28 != -1) {
        HuAudSStreamFadeOut(lbl_1_data_28, 1000);
        lbl_1_data_28 = -1;
    }
}

void fn_1_438(void)
{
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

void fn_1_448(s16 cameraBit, HuVecF *pos, s16 seId)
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

void fn_1_668(int seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_690(s16 pan, s16 seId)
{
    HuAudFXPlayVolPan(seId, 127, pan);
}

#pragma push
#pragma auto_inline on
void fn_1_6C4(void)
{
    s32 i;
    s32 j;
    s32 k;
    u16 tmp;

    for (i = 0; i < 6; i++) {
        lbl_1_bss_1A78[i] = i;
    }
    for (j = 0; j < 10; j++) {
        for (i = 0; i < 6; i++) {
            k = frandmod(6);
            tmp = lbl_1_bss_1A78[i];
            lbl_1_bss_1A78[i] = lbl_1_bss_1A78[k];
            lbl_1_bss_1A78[k] = tmp;
        }
    }
}
#pragma pop

void fn_1_7B0(OMOBJ *obj)
{
    s32 i;

    frandom(OSGetTick());
    fn_1_6C4();
    lbl_1_bss_44 = fn_1_A0(60, sizeof(M740_CAMERA), fn_1_1774);
    lbl_1_bss_1A5C = fn_1_A0(10, 0xF0, fn_1_2E00);
    lbl_1_bss_2C = 0;
    lbl_1_bss_28 = 2;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_30[i] = fn_1_A0(30, sizeof(M740_PLAYER), fn_1_68BC);
        lbl_1_bss_30[i]->no = i;
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_1C[i] = fn_1_A0(20, sizeof(M740_TEAM), fn_1_7728);
        lbl_1_bss_1C[i]->no = i;
    }
    lbl_1_data_384 = GWMgRecordGet(6);
    Hu3DReflectNoSet(0);
    lbl_1_bss_24 = -1;
    lbl_1_bss_18 = HuSprAnimRead(HuDataReadNum(DATA_MAKE_NUM(0x76, 0x58), HU_MEMNUM_OVL));
    fn_1_140(obj, fn_1_A04);
}

void fn_1_A04(OMOBJ *obj)
{
    M740_MAIN *work = obj->data;
    s32 se0;
    s32 se1;

    if (MgSeqModeGet() == 2) {
        lbl_1_bss_8 = MgTimerCreate(1);
        MgTimerParamSet(lbl_1_bss_8, 0, 0x4650, lbl_1_data_384);
        MgTimerPosSet(lbl_1_bss_8, 292.0f, 74.0f);
        MgTimerRecordDispOn(lbl_1_bss_8);
        se0 = HuAudFXPlayVolPan(0x62B, 127, 64);
        lbl_1_bss_1A84[0] = se0;
        se1 = HuAudFXPlayVolPan(0x62C, 127, 64);
        lbl_1_bss_1A84[1] = se1;
        work->time = 0;
        fn_1_140(obj, fn_1_B20);
        return;
    }
}

void fn_1_B20(OMOBJ *obj)
{
    M740_MAIN *work = obj->data;
    s32 i;
    s32 num;
    HuVecF pos0;
    HuVecF pos1;

    work->time++;
    Hu3DModelPosGet(lbl_1_bss_1C[0]->mdlId, &pos0);
    Hu3DModelPosGet(lbl_1_bss_1C[1]->mdlId, &pos1);
    if (MgSeqModeGet() == 5) {
        if (lbl_1_bss_14 == 0) {
            MgSeqModeChangeOff();
            lbl_1_bss_14 = 1;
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
            if (pos0.z <= -4400.0f || pos1.z <= -4400.0f) {
                if (pos0.z < pos1.z) {
                    lbl_1_bss_24 = 0;
                } else if (pos0.z > pos1.z) {
                    lbl_1_bss_24 = 1;
                } else if (frandf() >= 0.5f) {
                    lbl_1_bss_24 = 0;
                } else {
                    lbl_1_bss_24 = 1;
                }
                if (MgTimerValueGet(lbl_1_bss_8) < lbl_1_data_384) {
                    if ((GwPlayerConf[lbl_1_bss_1C[lbl_1_bss_24]->playerNo[0]].type == 0 || GwPlayerConf[lbl_1_bss_1C[lbl_1_bss_24]->playerNo[1]].type == 0) && !_CheckFlag(0x10010)) {
                        lbl_1_bss_10 = 1;
                        lbl_1_data_384 = MgTimerValueGet(lbl_1_bss_8);
                        MgSeqRecordSet(lbl_1_data_384);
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
            if (lbl_1_bss_24 == lbl_1_bss_30[i]->grpNo) {
                lbl_1_bss_30[i]->unk4 = 1;
                win[num] = lbl_1_bss_30[i]->player->charNo;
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
        fn_1_140(obj, fn_1_1014);
        return;
    }
}

void fn_1_1014(OMOBJ *obj)
{
    M740_MAIN *work = obj->data;
    s32 se0;
    s32 se1;

    work->time++;
    if (work->time > 60 && lbl_1_bss_10) {
        MgTimerRecordSet(lbl_1_bss_8, -1);
    }
    work->time == (s16)60;
    if (MgSeqModeGet() == 7) {
        if (lbl_1_bss_24 == -1) {
            if (MgSeqFrameNoGet() == 60) {
                MgSeqModeNext();
            }
        } else if (lbl_1_bss_10) {
            if (MgSeqFrameNoGet() == 270) {
                MgSeqModeNext();
            }
        } else if (MgSeqFrameNoGet() == 150) {
            MgSeqModeNext();
        }
    }
    MgSeqModeGet() == 8;
    if (MgSeqModeGet() == 10) {
        se0 = lbl_1_bss_1A84[0];
        HuAudFXStop(se0);
        se1 = lbl_1_bss_1A84[1];
        HuAudFXStop(se1);
    }
}

void fn_1_1168(M740_CAMERA *work, u16 no)
{
    HuVecF pos;
    HuVecF up;
    HuVecF target;
    s32 camBit;
    float t;

    if (no == 0) {
        camBit = 1;
    } else {
        camBit = 2;
    }
    if (work->z[no] > 100.0f + work->center[no].z) {
        work->z[no] -= 7.0f * sqrtf(work->zoom[no] * lbl_1_bss_1C[no]->unk80);
    } else if (work->z[no] > -10.0f + work->center[no].z) {
        t = (work->z[no] - work->center[no].z - -10.0f) / 110.0f;
        work->z[no] -= t * (7.0f * sqrtf(work->zoom[no] * lbl_1_bss_1C[no]->unk80));
    }
    work->target[no].x = work->center[no].x + lbl_1_data_43C.x;
    work->target[no].y = 200.0f + lbl_1_data_43C.y;
    work->target[no].z = work->z[no] + lbl_1_data_43C.z;
    work->pos[no].x = work->target[no].x + lbl_1_data_418.x - lbl_1_data_43C.x;
    work->pos[no].y = work->target[no].y + lbl_1_data_418.y - lbl_1_data_43C.y;
    work->pos[no].z = work->target[no].z + lbl_1_data_418.z - lbl_1_data_43C.z;
    Hu3DCameraPosSetV((u16)camBit, &work->pos[no], &lbl_1_data_448, &work->target[no]);
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    target = work->center[no];
    pos.x = -400.0f + target.x;
    pos.y = 6000.0f + target.y;
    pos.z = -200.0f + target.z;
    Hu3DShadowMultiPosSet(&pos, &up, &target, camBit);
}

s32 fn_1_1728(M740_CAMERA *work, u16 no)
{
    if (work->z[no] <= 10.0f + work->center[no].z) {
        return 1;
    } else {
        return 0;
    }
}

void fn_1_1774(OMOBJ *obj)
{
    M740_CAMERA *work = obj->data;

    Hu3DCameraCreate(3);
    Hu3DCameraPerspectiveSet(3, 45.0f, 200.0f, 15000.0f, 1.2f);
    Hu3DCameraScissorSet(2, 0, 0, 0, 0);
    lbl_1_data_418 = lbl_1_data_400;
    lbl_1_data_43C = lbl_1_data_424;
    work->z[0] = work->z[1] = work->center[0].z = work->center[1].z = lbl_1_data_470.z;
    work->zoom[0] = work->zoom[1] = 1.0f;
    work->time = 0;
    fn_1_140(obj, fn_1_1898);
}

void fn_1_1898(OMOBJ *obj)
{
    M740_CAMERA *work = obj->data;

    fn_1_1168(work, 0);
    fn_1_1168(work, 1);
    work->time++;
    if (work->time > 30) {
        work->time = 0;
        fn_1_140(obj, fn_1_1918);
        return;
    }
}

void fn_1_1918(OMOBJ *obj)
{
    M740_CAMERA *work = obj->data;

    if (work->time <= 10) {
        MgSeqModeChangeOff();
    }
    fn_1_1168(work, 0);
    fn_1_1168(work, 1);
    work->time++;
    if (lbl_1_bss_1C[0]->mode == 2) {
        work->time = 0;
        fn_1_140(obj, fn_1_19B4);
        return;
    }
}
