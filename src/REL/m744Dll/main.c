#include "dolphin.h"
/* math.h's sqrtf: its static 0.5/3.0 doubles sit at the top of the target's .rodata. */
#pragma cplusplus on
extern inline float fn_1_MslSqrtf(float x)
{
    static const double _half = .5;
    static const double _three = 3.0;
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}
#pragma cplusplus reset

#define fn_1_B1F4 fn_1_B1F4_hdr
#define fn_1_CE78 fn_1_CE78_hdr
#include "REL/m744Dll.h"
#undef fn_1_B1F4
#undef fn_1_CE78

s32 fn_1_B1F4(s32 no, HuVecF pos, HuVecF target);
s16 fn_1_CE78(M744_EFFECT *eff, ANIMDATA *anim);

void fn_1_1C0(s16 mode, s16 frameNo);
void fn_1_368(s16 mode, s16 frameNo);
void fn_1_680(s16 mode, s16 frameNo);
void fn_1_71C(s16 mode, s16 frameNo);
void fn_1_87C(s16 mode, s16 frameNo);
void fn_1_938(s16 mode, s16 frameNo);
void fn_1_F98(s16 mode, s16 frameNo);
void fn_1_1148(s16 mode, s16 frameNo);
void fn_1_114C(s16 mode, s16 frameNo);
void fn_1_11A4(void);
void fn_1_1260(void);
void fn_1_1348(void);
void fn_1_13FC(void);
void fn_1_1484(void);
void fn_1_14B0(void);
void fn_1_1840(void);
void fn_1_18B8(void);
void fn_1_1994(void);
void fn_1_1E80(void);
void fn_1_2A0C(void);
s32 fn_1_3058(void *arg);
void fn_1_30B0(void);
void fn_1_31F8(s32 arg0);
void fn_1_33F8(s32 no, s32 time, s32 maxTime, void *arg);
void fn_1_363C(void);
void fn_1_41E4(HuVecF pos);
HuVecF fn_1_5DC0(void);
void fn_1_2DCC(void *arg);
void fn_1_42C4(HuVecF pos);
s32 fn_1_3984(void *arg);
void fn_1_3B0C(M744_SPARK *spark, ANIMDATA *anim);
void fn_1_3CD8(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
s32 fn_1_43A4(void *arg);
void fn_1_53BC(HuVecF pos);
void fn_1_80F4(M744_TEAM *team);
s32 fn_1_8080(void *arg);
void fn_1_3A84(void);
void fn_1_50E4(void);
s32 fn_1_51C8(void *arg);
void fn_1_525C(HuVecF pos, float rotY, s32 charNo);
void fn_1_571C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
s32 fn_1_5344(void *arg);
void fn_1_5578(void);
void fn_1_5BFC(void);
s32 fn_1_5D40(void *arg);
void fn_1_6050(void);
void fn_1_6224(void);
void fn_1_7FB8(void);
s32 fn_1_81A4(void *arg);
s32 fn_1_8238(void *arg);
void fn_1_8378(OMOBJ *obj);
void fn_1_8A30(M744_TEAM *team, s32 no);
s32 fn_1_8C0C(void *arg);

MGSEQ_PARAM lbl_1_data_0 = { 30, 0, fn_1_1C0, fn_1_368, fn_1_680, fn_1_71C, fn_1_87C, fn_1_938, fn_1_F98, fn_1_1148, fn_1_114C };
s32 lbl_1_data_28[18] = {
    DATA_MAKE_NUM(0x7A, 0x00), DATA_MAKE_NUM(0x7A, 0x01), DATA_MAKE_NUM(0x7A, 0x02), DATA_MAKE_NUM(0x7A, 0x03),
    DATA_MAKE_NUM(0x7A, 0x04), DATA_MAKE_NUM(0x7A, 0x05), DATA_MAKE_NUM(0x7A, 0x06), DATA_MAKE_NUM(0x7A, 0x07),
    DATA_MAKE_NUM(0x7A, 0x0F), DATA_MAKE_NUM(0x7A, 0x08), DATA_MAKE_NUM(0x7A, 0x09), DATA_MAKE_NUM(0x7A, 0x10),
    DATA_MAKE_NUM(0x7A, 0x11), DATA_MAKE_NUM(0x7A, 0x12), DATA_MAKE_NUM(0x7A, 0x0A), DATA_MAKE_NUM(0x7A, 0x0B),
    DATA_MAKE_NUM(0x7A, 0x0C), DATA_MAKE_NUM(0x7A, 0x14),
};
s32 lbl_1_data_70[1] = { DATA_MAKE_NUM(0x7A, 0x13) };
s32 lbl_1_data_74[6] = {
    DATA_MAKE_NUM(0x7A, 0x15), DATA_MAKE_NUM(0x7A, 0x17), DATA_MAKE_NUM(0x7A, 0x16),
    DATA_MAKE_NUM(0x7A, 0x18), DATA_MAKE_NUM(0x7A, 0x19), DATA_MAKE_NUM(0x7A, 0x1A),
};
HuVecF lbl_1_data_8C[2] = { { 1.6e-05f, 204.57527f, 302.955017f }, { 1.6e-05f, 204.57527f, 302.955017f } };
HuVecF lbl_1_data_A4[2] = { { -2e-06f, 251.0927f, -78.850494f }, { -2e-06f, 361.0927f, -78.850494f } };

s32 lbl_1_bss_0;
M744_WORK lbl_1_bss_4;
OMOBJMAN *lbl_1_bss_668;

void ObjectSetup(void)
{
    M744_WORK *work = &lbl_1_bss_4;
    OMOBJ *obj;
    s32 i;

    fn_1_13FC();
    lbl_1_bss_668 = omInitObjMan(10, 0x2002);
    omGameSysInit(lbl_1_bss_668);
    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(lbl_1_bss_668, 256, 0, 0, 0, fn_1_8378);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M744_PLAYER), HU_MEMNUM_OVL);
        obj->work[0] = i;
        work->player[i] = obj->data;
    }
    Hu3DBGColorSet(0, 0, 0);
    Hu3DNoSyncSet(1);
    fn_1_B16C(lbl_1_bss_668, 0x7E00);
    fn_1_11A4();
    fn_1_1260();
    fn_1_1348();
    fn_1_AC58();
    fn_1_C4E4(100);
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_1C0(s16 mode, s16 frameNo)
{
    M744_WORK *work = &lbl_1_bss_4;
    s32 i;
    s32 team;

    fn_1_14B0();
    fn_1_1840();
    fn_1_1E80();
    fn_1_2A0C();
    fn_1_3A84();
    fn_1_50E4();
    fn_1_7FB8();
    fn_1_C5E0(fn_1_3058, work);
    fn_1_18B8();
    work->team[0].player[0] = NULL;
    work->team[0].player[1] = NULL;
    work->team[1].player[0] = NULL;
    work->team[1].player[1] = NULL;
    for (i = 0; i < 4; i++) {
        team = work->player[i]->team;
        if (work->team[team].player[0] == NULL) {
            work->team[team].player[0] = work->player[i];
        }
        else {
            work->team[team].player[1] = work->player[i];
            Hu3DModelRotSet(work->player[i]->mdlId, 0.0f, 180.0f, 0.0f);
        }
    }
    fn_1_8A30(&work->team[0], 0);
    fn_1_8A30(&work->team[1], 1);
    fn_1_1994();
    work->task[0] = fn_1_C5E0(fn_1_8C0C, &work->team[0]);
    work->task[1] = fn_1_C5E0(fn_1_8C0C, &work->team[1]);
    HuPrcChildCreate(fn_1_1484, 0x2001, 0x8000, 0, lbl_1_bss_668);
    fn_1_6050();
    MgSeqModeNext();
}

void fn_1_368(s16 mode, s16 frameNo)
{
    M744_WORK *work = &lbl_1_bss_4;

    switch (work->seqMode[0]) {
        case 0:
            MgSeqModeChangeOff();
            work->timer = 0;
            work->unk5A0 = 0;
            work->unk5A4 = 0;
            work->seqMode[0]++;
            break;
        case 1:
            if (!WipeCheckEnd()) {
                work->seqMode[0]++;
            }
            break;
        case 2:
            Hu3DModelAttrReset(work->mdlId[12], 0x40000002);
            Hu3DModelAttrReset(work->mdlId[13], 0x40000080);
            fn_1_C5E0(fn_1_5344, work);
            fn_1_C5E0(fn_1_81A4, work);
            Hu3DModelAttrReset(work->mdlId[10], 0x40000002);
            HuAudFXPlay(0x654);
            work->seqMode[0]++;
        case 3:
            if (Hu3DMotionTimeGet(work->mdlId[12]) >= 66.0f) {
                HuAudFXPlay(0x655);
                work->unk5C6 = 1;
                Hu3DModelAttrReset(work->mdlId2, 1);
                omVibrate(0, 60, 7, 3);
                omVibrate(1, 60, 7, 3);
                omVibrate(2, 60, 7, 3);
                omVibrate(3, 60, 7, 3);
                work->seqMode[0]++;
            }
            break;
        case 4:
            work->timer++;
            if (work->timer <= 15) {
                fn_1_B488(0, fn_1_A824(fn_1_A9A4(work->timer, 15), &lbl_1_data_A4[0], &lbl_1_data_A4[1]));
            }
            if (work->timer < 30) {
                fn_1_363C();
            }
            else {
                work->unk5A0++;
                if (work->unk5A0 > work->timer / 10) {
                    fn_1_363C();
                    work->unk5A0 = 0;
                }
            }
            if (work->timer >= 60) {
                work->timer = 0;
                work->seqMode[0]++;
            }
            break;
        case 5:
            work->timer++;
            if (work->timer >= 30) {
                work->unk5C6 = 0;
                fn_1_BFFC(0, 120, fn_1_33F8, NULL);
                work->unk5A0 = 0;
                work->seqMode[0]++;
            }
            break;
        case 6:
            if (fn_1_C040(0)) {
                work->timer = 0;
                work->seqMode[0]++;
            }
            break;
        case 7:
            work->timer++;
            if (work->timer >= 30) {
                MgSeqModeNext();
            }
            break;
    }
}

void fn_1_680(s16 mode, s16 frameNo)
{
    M744_WORK *work = &lbl_1_bss_4;

    switch (work->seqMode[1]) {
        case 0:
            work->timer = 0;
            fn_1_31F8(1);
            work->seqMode[1]++;
        case 1:
            work->timer++;
            if (work->timer >= 15) {
                lbl_1_bss_0 = HuAudBGMPlay(0x35);
                work->seqMode[1]++;
            }
            break;
    }
}

void fn_1_71C(s16 mode, s16 frameNo)
{
    M744_WORK *work = &lbl_1_bss_4;
    s32 time[3] = { 300, 900, 1500 };

    switch (work->seqMode[2]) {
        case 0:
            work->timer = 0;
            work->unk4C2 = 0;
            work->team[0].player[0]->unkC = 1;
            work->team[0].player[1]->unkC = 1;
            work->team[1].player[0]->unkC = 1;
            work->team[1].player[1]->unkC = 1;
            work->unk5A0 = 0;
            work->seqMode[2]++;
        case 1:
            work->timer++;
            fn_1_6224();
            if (work->unk5A0 < 3 && work->timer >= (s32)(double)time[work->unk5A0]) {
                fn_1_C5E0(fn_1_5D40, &work->eff3[work->unk5A0]);
                work->eff3[work->unk5A0].on = 1;
                work->unk5A0++;
            }
            break;
    }
}

void fn_1_87C(s16 mode, s16 frameNo)
{
    M744_WORK *work = &lbl_1_bss_4;

    switch (work->seqMode[3]) {
        case 0:
            work->team[0].player[0]->unkC = 0;
            work->team[0].player[1]->unkC = 0;
            work->team[1].player[0]->unkC = 0;
            work->team[1].player[1]->unkC = 0;
            work->team[0].player[0]->mode = 0;
            work->team[0].player[1]->mode = 0;
            work->team[1].player[0]->mode = 0;
            work->team[1].player[1]->mode = 0;
            HuAudSStreamFadeOut(lbl_1_bss_0, 1000);
            work->seqMode[3]++;
            break;
    }
}

char lbl_1_data_DC[] = "hook_coin";

void fn_1_938(s16 mode, s16 frameNo)
{
    M744_WORK *work = &lbl_1_bss_4;
    HuVecF pos = { 4.4e-05f, 436.08618f, 904.55304f };
    HuVecF target = { -0.0f, 207.16833f, -43.745316f };
    HuVecF playerPos[4] = { { -315.0f, 0.0f, -150.0f }, { -115.0f, 0.0f, -150.0f }, { 115.0f, 0.0f, -150.0f }, { 315.0f, 0.0f, -150.0f } };
    HuVecF teamPos[2] = { { -185.0f, -63.0f, 125.0f }, { 185.0f, -63.0f, 125.0f } };
    M744_PLAYER *player;
    s32 i;
    float t;
    float x;
    float z;
    s16 pan;
    s16 vol;

    switch (work->seqMode[4]) {
        case 0:
            MgSeqModeChangeOff();
            if (!WipeCheckEnd()) {
                WipeColorSet(255, 255, 255);
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            }
            work->seqMode[4]++;
            break;
        case 1:
            if (!WipeCheckEnd()) {
                work->seqMode[4]++;
            }
            break;
        case 2:
            fn_1_B36C(0, pos);
            fn_1_B488(0, target);
            for (i = 0; i < 5; i++) {
                fn_1_B078(&work->team[0].col[i]);
                fn_1_B078(&work->team[1].col[i]);
            }
            for (i = 0; i < 2; i++) {
                fn_1_C69C(work->task[i]);
                Hu3DModelPosSetV(work->team[i].mdlId, &teamPos[i]);
                Hu3DModelRotSet(work->team[i].mdlId, 0.0f, 90.0f, 0.0f);
            }
            for (i = 0; i < 4; i++) {
                player = work->team[i / 2].player[i & 1];
                player->pos = playerPos[i];
                Hu3DModelPosSetV(player->mdlId, &player->pos);
                Hu3DModelRotSet(player->mdlId, 0.0f, 0.0f, 0.0f);
                CharMotionSet(player->charNo, player->mot[0]);
                player->mode = 3;
                x = player->pos.x / 450.0f;
                pan = 64.0f + 16.0f * x;
                if (pan < 48) {
                    pan = 48;
                }
                else if (pan > 80) {
                    pan = 80;
                }
                z = player->pos.z / 450.0f;
                vol = 116.0f + 12.0f * z;
                if (vol < 104) {
                    vol = 104;
                }
                else if (vol > 127) {
                    vol = 127;
                }
                CharModelVoicePanSet(player->charNo, pan);
                CharModelVoiceVolSet(player->charNo, vol);
            }
            Hu3DModelAttrSet(work->mdlId2, 1);
            Hu3DModelHookReset(work->team[0].mdlId);
            Hu3DModelHookReset(work->team[1].mdlId);
            Hu3DModelHookSet(work->team[0].mdlId, lbl_1_data_DC, work->team[0].mdlId3);
            Hu3DModelHookSet(work->team[1].mdlId, lbl_1_data_DC, work->team[1].mdlId3);
            Hu3DModelAttrSet(work->team[0].mdlId2, 1);
            Hu3DModelAttrSet(work->team[1].mdlId2, 1);
            if (work->team[0].score > 0) {
                Hu3DModelAttrReset(work->team[0].mdlId3, 1);
            }
            if (work->team[1].score > 0) {
                Hu3DModelAttrReset(work->team[1].mdlId3, 1);
            }
            t = work->team[0].score / 20.0f;
            if (t > 1.0f) {
                t = 1.0f;
            }
            Hu3DModelPosSet(work->team[0].mdlId3, 0.0f, 70.0f * t, 0.0f);
            t = work->team[1].score / 20.0f;
            if (t > 1.0f) {
                t = 1.0f;
            }
            Hu3DModelPosSet(work->team[1].mdlId3, 0.0f, 70.0f * t, 0.0f);
            Hu3DMotionSet(work->mdlId[12], work->mot[0]);
            Hu3DModelAttrReset(work->mdlId[12], 0x40000002);
            fn_1_C5E0(fn_1_8238, work);
            work->unk5A0 = 0;
            work->unk5A4 = 0;
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 60);
            work->seqMode[4]++;
            break;
        case 3:
            if (!WipeCheckEnd()) {
                MgSeqModeNext();
            }
            break;
    }
}

void fn_1_F98(s16 mode, s16 frameNo)
{
    M744_WORK *work = &lbl_1_bss_4;
    s32 mot[2] = { 4, 5 };
    M744_PLAYER *player;
    s32 i;
    s32 no;
    s16 score;
    s32 no2;
    s16 score2;

    switch (work->seqMode[5]) {
        case 0:
            if (work->team[0].score == 0 && work->team[1].score == 0) {
                HuAudJinglePlay(0x69);
            }
            else {
                HuAudJinglePlay(0x68);
            }
            for (i = 0; i < 2; i++) {
                player = work->team[i].player[0];
                CharMotionShiftSet(player->charNo, player->mot[mot[work->team[i].score == 0]], 0.0f, 10.0f, 0);
                score = work->team[i].score;
                no = player->playerNo;
                GwPlayer[no].star = score;
                player = work->team[i].player[1];
                CharMotionShiftSet(player->charNo, player->mot[mot[work->team[i].score == 0]], 0.0f, 10.0f, 0);
                score2 = work->team[i].score;
                no2 = player->playerNo;
                GwPlayer[no2].star = score2;
            }
            work->seqMode[5]++;
            break;
    }
}

void fn_1_1148(s16 mode, s16 frameNo) { }

void fn_1_114C(s16 mode, s16 frameNo)
{
    M744_WORK *work = &lbl_1_bss_4;

    fn_1_C870();
    fn_1_C2FC(&work->pool[0]);
    fn_1_C2FC(&work->pool[1]);
    fn_1_C2FC(&work->pool[2]);
    fn_1_C2FC(&work->pool2);
    fn_1_C2FC(&work->pool3);
}

void fn_1_11A4(void)
{
    fn_1_B1F4(0, lbl_1_data_8C[0], lbl_1_data_A4[0]);
    fn_1_BF70(0, 40.0f, 100.0f, 10000.0f, 1.2f);
}

void fn_1_1260(void)
{
    HuVecF pos = { 0.0f, 8000.0f, 2000.0f };
    HuVecF target = { 0.0f, 0.0f, 0.0f };
    HuVecF dir;
    s16 lightId;

    PSVECSubtract(&target, &pos, &dir);
    PSVECNormalize(&dir, &dir);
    lightId = Hu3DGLightCreate(pos.x, pos.y, pos.z, dir.x, dir.y, dir.z, 0xEF, 0xAF, 0x9F);
    Hu3DGLightStaticSet(lightId, 1);
    Hu3DGLightInfinitytSet(lightId);
    Hu3DAmbColorSet(1.0f, 1.0f, 1.0f);
}

void fn_1_1348(void)
{
    HuVecF pos = { 0.0f, 1500.0f, 150.0f };
    HuVecF target = { 0.0f, 0.0f, 0.0f };
    HuVecF up = { 0.0f, 1.0f, 0.0f };

    Hu3DShadowCreate(40.0f, 100.0f, 5000.0f);
    Hu3DShadowPosSet(&pos, &up, &target);
}

void fn_1_13FC(void)
{
    M744_WORK *work = &lbl_1_bss_4;
    s32 i;

    memset(work, 0, sizeof(M744_WORK));
    for (i = 0; i < 18; i++) {
        work->mdlId[i] = -1;
    }
    for (i = 0; i < 1; i++) {
        work->mot[i] = -1;
    }
}

void fn_1_1484(void)
{
    M744_WORK *work = &lbl_1_bss_4;

    while (TRUE) {
        fn_1_AC7C();
        fn_1_C774();
        fn_1_30B0();
        HuPrcVSleep();
    }
}

static inline s16 fn_1_ModelGet(M744_WORK *work, s32 no)
{
    s16 mdlId;
    if (work->mdlId[no] < 0) {
        work->mdlId[no] = mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_28[no], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        mdlId = Hu3DModelLink(work->mdlId[no]);
    }
    return mdlId;
}

void fn_1_14B0(void)
{
    M744_WORK *work = &lbl_1_bss_4;
    s32 *data = lbl_1_data_28;
    s32 *motData = lbl_1_data_70;
    s16 mdlId;
    s16 motId;

    if (work->mdlId[5] < 0) {
        mdlId = work->mdlId[5] = Hu3DModelCreate(HuDataSelHeapReadNum(data[5], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        mdlId = Hu3DModelLink(work->mdlId[5]);
    }
    Hu3DModelShadowMapSet(mdlId);
    Hu3DModelLayerSet(mdlId, 1);
    if (work->mdlId[6] < 0) {
        mdlId = work->mdlId[6] = Hu3DModelCreate(HuDataSelHeapReadNum(data[6], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        mdlId = Hu3DModelLink(work->mdlId[6]);
    }
    Hu3DModelLayerSet(mdlId, 1);
    if (work->mdlId[7] < 0) {
        mdlId = work->mdlId[7] = Hu3DModelCreate(HuDataSelHeapReadNum(data[7], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        mdlId = Hu3DModelLink(work->mdlId[7]);
    }
    Hu3DModelLayerSet(mdlId, 1);
    if (work->mdlId[10] < 0) {
        mdlId = work->mdlId[10] = Hu3DModelCreate(HuDataSelHeapReadNum(data[10], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        mdlId = Hu3DModelLink(work->mdlId[10]);
    }
    Hu3DModelLayerSet(mdlId, 6);
    Hu3DModelAttrSet(mdlId, 0x40000002);
    if (work->mdlId[11] < 0) {
        mdlId = work->mdlId[11] = Hu3DModelCreate(HuDataSelHeapReadNum(data[11], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        mdlId = Hu3DModelLink(work->mdlId[11]);
    }
    Hu3DModelLayerSet(mdlId, 1);
    if (work->mdlId[12] < 0) {
        mdlId = work->mdlId[12] = Hu3DModelCreate(HuDataSelHeapReadNum(data[12], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        mdlId = Hu3DModelLink(work->mdlId[12]);
    }
    Hu3DModelPosSet(mdlId, 0.0f, 110.0f, -640.0f);
    Hu3DModelAttrSet(mdlId, 0x40000002);
    Hu3DModelLayerSet(mdlId, 1);
    if (work->mot[0] < 0) {
        motId = work->mot[0] = Hu3DJointMotion(mdlId, HuDataSelHeapReadNum(motData[0], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        motId = work->mot[0];
    }
    if (work->mdlId[13] < 0) {
        mdlId = work->mdlId[13] = Hu3DModelCreate(HuDataSelHeapReadNum(data[13], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        mdlId = Hu3DModelLink(work->mdlId[13]);
    }
    Hu3DModelPosSet(mdlId, 0.0f, 110.0f, -640.0f);
    Hu3DModelAttrSet(mdlId, 0x40000080);
    Hu3DModelAttrSet(mdlId, 0x40000040);
    Hu3DModelLayerSet(mdlId, 1);
    if (work->mdlId[9] < 0) {
        mdlId = work->mdlId[9] = Hu3DModelCreate(HuDataSelHeapReadNum(data[9], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        mdlId = Hu3DModelLink(work->mdlId[9]);
    }
    Hu3DModelAttrSet(mdlId, 0x40000001);
    Hu3DModelLayerSet(mdlId, 1);
    if (work->mdlId[8] < 0) {
        mdlId = work->mdlId[8] = Hu3DModelCreate(HuDataSelHeapReadNum(data[8], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        mdlId = Hu3DModelLink(work->mdlId[8]);
    }
    Hu3DModelLayerSet(mdlId, 1);
}

void fn_1_1840(void)
{
    M744_WORK *work = &lbl_1_bss_4;
    s32 i;

    for (i = 0; i < 6; i++) {
        work->anim[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_74[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
}

void fn_1_18B8(void)
{
    M744_WORK *work = &lbl_1_bss_4;
    HuVecF pos[6] = {
        { -310.0f, 182.0f, -580.0f }, { 310.0f, 182.0f, -580.0f }, { -606.0f, 346.0f, -165.0f },
        { 606.0f, 346.0f, -165.0f }, { -606.0f, 346.0f, 165.0f }, { 606.0f, 346.0f, 165.0f },
    };
    s16 mdlId;
    s32 i;

    for (i = 0; i < 6; i++) {
        mdlId = fn_1_C89C(&work->eff[i], work->anim[0]);
        Hu3DModelPosSetV(mdlId, &pos[i]);
        Hu3DModelAttrReset(mdlId, 1);
        Hu3DModelLayerSet(mdlId, 6);
        fn_1_CE70(&work->eff[i], 1);
    }
    fn_1_5578();
    fn_1_5BFC();
}

void fn_1_1994(void)
{
    M744_WORK *work = &lbl_1_bss_4;
    float scale[5] = { 1.4f, 1.0f, 1.0f, 1.2f, 1.2f };
    float posX[2] = { 102.0f, 476.0f };
    s32 i;
    M744_SCORE *score;
    s16 mdlId;
    s32 j;
    s32 *data = lbl_1_data_28;
    s16 sprId;
    s16 boxId;
    u8 charNo[2];

    for (i = 0; i < 2; i++) {
        if (work->mdlId[i] < 0) {
            mdlId = work->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(data[i], HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            mdlId = Hu3DModelLink(work->mdlId[i]);
        }
        work->team[i].mdlId = mdlId;
        Hu3DModelAttrReset(mdlId, 1);
        Hu3DModelPosSetV(mdlId, &work->team[i].pos);
        Hu3DModelRotSetV(mdlId, &work->team[i].rot);
        Hu3DModelShadowSet(mdlId);
        Hu3DModelLayerSet(mdlId, 4);
        if (work->mdlId[2] < 0) {
            mdlId = work->mdlId[2] = Hu3DModelCreate(HuDataSelHeapReadNum(data[2], HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            mdlId = Hu3DModelLink(work->mdlId[2]);
        }
        work->team[i].mdlId2 = mdlId;
        Hu3DModelLayerSet(mdlId, 4);
        Hu3DModelAttrSet(mdlId, 0x40000002);
        Hu3DMotionTimeSet(mdlId, 0.0f);
        if (work->mdlId[3] < 0) {
            mdlId = work->mdlId[3] = Hu3DModelCreate(HuDataSelHeapReadNum(data[3], HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            mdlId = Hu3DModelLink(work->mdlId[3]);
        }
        work->team[i].mdlId3 = mdlId;
        Hu3DModelAttrSet(mdlId, 1);
        Hu3DModelLayerSet(mdlId, 4);
    }
    Hu3DModelHookSet(work->team[0].mdlId, lbl_1_data_DC, work->team[0].mdlId2);
    Hu3DModelHookSet(work->team[1].mdlId, lbl_1_data_DC, work->team[1].mdlId2);
    for (i = 0; i < 2; i++) {
        charNo[0] = work->team[i].player[0]->charNo;
        charNo[1] = work->team[i].player[1]->charNo;
        score = &work->score[i];
        score->team = &work->team[i];
        score->boxId = boxId = MgScoreBoxCreateCharMulti(164, 56, 2, charNo);
        if (i == 0) {
            MgScoreBoxCharColorSet(boxId, 0);
        }
        else {
            MgScoreBoxCharColorSet(boxId, 1);
        }
        MgScoreBoxPosSet(boxId, posX[i], 60.0f);
        MgScoreBoxDispSet(boxId, 0);
        score->grpId = HuSprGrpCreate(4);
        j = 0;
        sprId = HuSprCreate(work->anim[2], 99, 0);
        HuSprGrpMemberSet(score->grpId, j, sprId);
        HuSprPosSet(score->grpId, j, 0.0f, 0.0f);
        j++;
        sprId = HuSprCreate(work->anim[1], 99, 15);
        HuSprGrpMemberSet(score->grpId, j, sprId);
        HuSprPosSet(score->grpId, j, 20.0f, 0.0f);
        j++;
        for (; j < 4; j++) {
            sprId = HuSprCreate(work->anim[1], 99, 0);
            HuSprGrpMemberSet(score->grpId, j, sprId);
            HuSprPosSet(score->grpId, j, 20.0f + 20.0f * (j - 1), 0.0f);
            HuSprColorSet(score->grpId, j, 255, 255, 0);
        }
        HuSprGrpPosSet(score->grpId, 8.0f + posX[i], 60.0f);
        HuSprGrpDrawNoSet(score->grpId, 0);
        HuSprGrpAttrSet(score->grpId, 4);
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            mdlId = fn_1_CE78(&work->team[i].player[j]->eff, work->anim[3]);
            Hu3DModelLayerSet(mdlId, 6);
        }
    }
}

void fn_1_1E80(void)
{
    M744_OBJ *obj;
    M744_WORK *work = &lbl_1_bss_4;
    s32 i;
    s16 mdlId;
    M744_POOL *pool = &work->pool[0];
    s32 a;
    s32 b;
    s32 *data = lbl_1_data_28;
    s32 tmp;

    fn_1_C064(pool, 30, sizeof(M744_OBJ));
    for (i = 0; i < 30; i++) {
        obj = fn_1_C25C(pool, i);
        if (work->mdlId[14] < 0) {
            mdlId = work->mdlId[14] = Hu3DModelCreate(HuDataSelHeapReadNum(data[14], HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            mdlId = Hu3DModelLink(work->mdlId[14]);
        }
        Hu3DModelAttrSet(mdlId, 1);
        obj->mdlId = mdlId;
        obj->pos.x = 0.0f;
        obj->pos.y = 1000.0f;
        obj->pos.z = 0.0f;
        obj->rot.x = 0.0f;
        obj->rot.y = 0.0f;
        obj->rot.z = 0.0f;
        obj->value = 1;
        Hu3DModelLayerSet(mdlId, 4);
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x7A, 0x0D), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(mdlId, 1);
        obj->mdlId2 = mdlId;
        Hu3DModelAttrSet(mdlId, 0x40000002);
        obj->maxTime = Hu3DMotionMaxTimeGet(mdlId);
        Hu3DModelLayerSet(mdlId, 3);
        Hu3DModelPosSetV(obj->mdlId, &obj->pos);
        Hu3DModelRotSetV(obj->mdlId, &obj->rot);
        Hu3DModelPosSet(obj->mdlId2, obj->pos.x, 0.2f, obj->pos.z);
        Hu3DModelRotSetV(obj->mdlId2, &obj->rot);
        Hu3DModelScaleSet(obj->mdlId2, 2.0f, 1.0f, 1.0f);
    }
    work->unk494 = 0;
    for (i = 0; i < 4; i++) {
        work->order[i] = i;
    }
    for (i = 0; i < 8; i++) {
        a = frandmod(4);
        b = frandmod(4);
        tmp = work->order[a];
        work->order[a] = work->order[b];
        work->order[b] = tmp;
    }
}

void fn_1_20FC(void *arg)
{
    M744_OBJ *obj = arg;
    s16 pan;
    s16 vol;
    float t;
    float x;
    float z;

    switch (obj->mode) {
        case 0:
            obj->timer++;
            t = fn_1_A8F4(obj->timer, 195);
            obj->rot.y -= 5.0f;
            if (obj->rot.y < 180.0f) {
                obj->rot.y += 180.0f;
            }
            obj->pos.y = 1500.0 - 1500.0f * t;
            Hu3DMotionTimeSet(obj->mdlId2, obj->maxTime * t);
            if (obj->timer >= 195) {
                x = obj->pos.x / 450.0f;
                pan = 64.0f + 16.0f * x;
                if (pan < 48) {
                    pan = 48;
                }
                else if (pan > 80) {
                    pan = 80;
                }
                z = obj->pos.z / 450.0f;
                vol = 116.0f + 12.0f * z;
                if (vol < 104) {
                    vol = 104;
                }
                else if (vol > 127) {
                    vol = 127;
                }
                HuAudFXPlayVolPan(0x656, vol, pan);
                Hu3DModelAttrSet(obj->mdlId2, 1);
                obj->mode = 1;
                obj->timer = 0;
                fn_1_41E4(obj->pos);
            }
            break;
        case 1:
            obj->timer++;
            if (obj->timer >= 15) {
                obj->mode = 2;
                obj->timer = 0;
            }
            break;
        case 2:
            obj->timer++;
            t = fn_1_A8F4(obj->timer, 15);
            obj->pos.y = -(50.0f * t);
            if (obj->timer >= 15) {
                obj->dead = 1;
            }
            break;
    }
}

s32 fn_1_23D0(void *arg)
{
    M744_OBJ *obj = arg;

    Hu3DModelPosSetV(obj->mdlId, &obj->pos);
    Hu3DModelRotSetV(obj->mdlId, &obj->rot);
    Hu3DModelPosSet(obj->mdlId2, obj->pos.x, 0.2f, obj->pos.z);
    Hu3DModelRotSetV(obj->mdlId2, &obj->rot);
    return obj->dead;
}

void fn_1_2440(M744_COL *self, M744_COL *other, float depth)
{
    M744_OBJ *obj = self->arg;
    s16 pan;
    s16 vol;
    float x;
    float z;

    if (self->pos->y <= 150.0f && self->pos->y >= 0.0f) {
        switch (other->unk30) {
            case 1:
            case 2:
                if (obj->mode == 0 || obj->mode == 1) {
                    x = obj->pos.x / 450.0f;
                    pan = 64.0f + 16.0f * x;
                    if (pan < 48) {
                        pan = 48;
                    }
                    else if (pan > 80) {
                        pan = 80;
                    }
                    z = obj->pos.z / 450.0f;
                    vol = 116.0f + 12.0f * z;
                    if (vol < 104) {
                        vol = 104;
                    }
                    else if (vol > 127) {
                        vol = 127;
                    }
                    if (obj->value == 1) {
                        HuAudFXPlayVolPan(2, vol, pan);
                    }
                    else {
                        HuAudFXPlayVolPan(6, vol, pan);
                    }
                    CharEffectCoinGlowCreate(fn_1_BFD4(0), self->pos);
                    obj->team = other->unk30 - 1;
                    obj->depth = depth;
                    obj->mode = 3;
                    obj->dead = 1;
                }
                else if (obj->mode == 3 && depth > obj->depth) {
                    obj->team = other->unk30 - 1;
                    obj->depth = depth;
                }
                break;
        }
    }
}

s32 fn_1_2674(void *arg)
{
    M744_OBJ *obj = arg;
    M744_WORK *work = &lbl_1_bss_4;

    if (obj->dead) {
        if (obj->mode == 3) {
            work->team[obj->team].score += obj->value;
            omVibrate(work->team[obj->team].player[0]->playerNo, 20, 4, 4);
            omVibrate(work->team[obj->team].player[1]->playerNo, 20, 4, 4);
            fn_1_80F4(&work->team[obj->team]);
        }
        Hu3DModelAttrSet(obj->mdlId, 1);
        Hu3DModelAttrSet(obj->mdlId2, 1);
        return 1;
    }
    return 0;
}

#pragma auto_inline on
void fn_1_2764(void)
{
    M744_OBJ *obj;
    M744_WORK *work;
    M744_POOL *pool;
    s32 id;

    work = &lbl_1_bss_4;
    pool = &work->pool[0];
    id = fn_1_C148(pool);
    if (id != -1) {
        obj = fn_1_C25C(pool, id);
        obj->pos = fn_1_5DC0();
        obj->rot.y = 180.0f * M744_RAND();
        Hu3DModelPosSetV(obj->mdlId, &obj->pos);
        Hu3DModelRotSetV(obj->mdlId, &obj->rot);
        Hu3DModelPosSet(obj->mdlId2, obj->pos.x, 0.2f, obj->pos.z);
        Hu3DModelRotSetV(obj->mdlId2, &obj->rot);
        Hu3DMotionTimeSet(obj->mdlId2, 0.0f);
        Hu3DModelAttrReset(obj->mdlId, 1);
        Hu3DModelAttrReset(obj->mdlId2, 1);
        fn_1_C434(pool, id, fn_1_2674);
        fn_1_AFB8(&obj->col, obj, (M744_COLFUNC)fn_1_20FC, fn_1_23D0, fn_1_2440, &obj->pos);
        fn_1_B0C0(&obj->col, 50.0f, 3);
        fn_1_B164(&obj->col, 2);
        obj->timer = 0;
        obj->dead = 0;
        obj->mode = 0;
        obj->depth = 0.0f;
    }
}
#pragma auto_inline reset

#pragma auto_inline on
void fn_1_2934(void)
{
    M744_WORK *work = &lbl_1_bss_4;
    s32 i;
    s32 a;
    s32 b;
    s32 tmp;

    a = frandmod(3);
    b = 0;
    tmp = work->order[a];
    work->order[a] = work->order[b];
    work->order[b] = tmp;
    for (i = 0; i < 4; i++) {
        a = frandmod(3) + 1;
        b = frandmod(3) + 1;
        tmp = work->order[a];
        work->order[a] = work->order[b];
        work->order[b] = tmp;
    }
}
#pragma auto_inline reset

void fn_1_2A0C(void)
{
    M744_OBJ *obj;
    s16 mdlId;
    M744_WORK *work = &lbl_1_bss_4;
    s32 i;
    M744_POOL *pool = &work->pool[1];
    s32 *data = lbl_1_data_28;

    fn_1_C064(pool, 5, sizeof(M744_OBJ));
    for (i = 0; i < 5; i++) {
        obj = fn_1_C25C(pool, i);
        if (work->mdlId[15] < 0) {
            mdlId = work->mdlId[15] = Hu3DModelCreate(HuDataSelHeapReadNum(data[15], HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            mdlId = Hu3DModelLink(work->mdlId[15]);
        }
        Hu3DModelAttrSet(mdlId, 1);
        obj->mdlId = mdlId;
        obj->pos.x = 0.0f;
        obj->pos.y = 1500.0f;
        obj->pos.z = 0.0f;
        obj->rot.x = 0.0f;
        obj->rot.y = 0.0f;
        obj->rot.z = 0.0f;
        obj->value = 5;
        Hu3DModelLayerSet(mdlId, 4);
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x7A, 0x0E), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(mdlId, 1);
        obj->mdlId2 = mdlId;
        Hu3DModelAttrSet(mdlId, 0x40000002);
        obj->maxTime = Hu3DMotionMaxTimeGet(mdlId);
        Hu3DModelLayerSet(mdlId, 3);
        Hu3DModelPosSetV(obj->mdlId, &obj->pos);
        Hu3DModelRotSetV(obj->mdlId, &obj->rot);
        Hu3DModelPosSet(obj->mdlId2, obj->pos.x, 0.2f, obj->pos.z);
        Hu3DModelRotSetV(obj->mdlId2, &obj->rot);
        Hu3DModelScaleSet(obj->mdlId2, 2.0f, 1.0f, 2.0f);
    }
}

#pragma auto_inline on
void fn_1_2BFC(void)
{
    M744_OBJ *obj;
    M744_WORK *work;
    M744_POOL *pool;
    s32 id;

    work = &lbl_1_bss_4;
    pool = &work->pool[1];
    id = fn_1_C148(pool);
    if (id != -1) {
        obj = fn_1_C25C(pool, id);
        obj->pos = fn_1_5DC0();
        obj->rot.y = 180.0f * M744_RAND();
        obj->timer = 0;
        Hu3DModelPosSetV(obj->mdlId, &obj->pos);
        Hu3DModelRotSetV(obj->mdlId, &obj->rot);
        Hu3DModelPosSet(obj->mdlId2, obj->pos.x, 0.2f, obj->pos.z);
        Hu3DModelRotSetV(obj->mdlId2, &obj->rot);
        Hu3DMotionTimeSet(obj->mdlId2, 0.0f);
        Hu3DModelAttrReset(obj->mdlId, 1);
        Hu3DModelAttrReset(obj->mdlId2, 1);
        fn_1_C434(pool, id, fn_1_2674);
        fn_1_AFB8(&obj->col, obj, (M744_COLFUNC)fn_1_2DCC, fn_1_23D0, fn_1_2440, &obj->pos);
        fn_1_B0C0(&obj->col, 50.0f, 3);
        fn_1_B164(&obj->col, 2);
        obj->dead = 0;
        obj->mode = 0;
        obj->depth = 0.0f;
    }
}
#pragma auto_inline reset

void fn_1_2DCC(void *arg)
{
    M744_OBJ *obj = arg;
    s16 pan;
    s16 vol;
    float t;
    float x;
    float z;

    switch (obj->mode) {
        case 0:
            obj->timer++;
            t = fn_1_A8F4(obj->timer, 195);
            obj->pos.y = 1500.0 - 1500.0f * t;
            Hu3DMotionTimeSet(obj->mdlId2, obj->maxTime * t);
            if (obj->timer >= 195) {
                x = obj->pos.x / 450.0f;
                pan = 64.0f + 16.0f * x;
                if (pan < 48) {
                    pan = 48;
                }
                else if (pan > 80) {
                    pan = 80;
                }
                z = obj->pos.z / 450.0f;
                vol = 116.0f + 12.0f * z;
                if (vol < 104) {
                    vol = 104;
                }
                else if (vol > 127) {
                    vol = 127;
                }
                HuAudFXPlayVolPan(0x656, vol, pan);
                Hu3DModelAttrSet(obj->mdlId2, 1);
                obj->mode = 1;
                obj->timer = 0;
                fn_1_42C4(obj->pos);
            }
            break;
        case 1:
            obj->timer++;
            if (obj->timer >= 15) {
                obj->mode = 2;
                obj->timer = 0;
            }
            break;
        case 2:
            obj->timer++;
            t = fn_1_A8F4(obj->timer, 15);
            obj->pos.y = -(110.0f * t);
            if (obj->timer >= 15) {
                obj->dead = 1;
            }
            break;
    }
}

s32 fn_1_3058(void *arg)
{
    M744_WORK *work = arg;

    fn_1_C364(&work->pool[0]);
    fn_1_C364(&work->pool[1]);
    fn_1_C364(&work->pool[2]);
    fn_1_C364(&work->pool2);
    fn_1_C364(&work->pool3);
    return 0;
}

void fn_1_30B0(void)
{
    M744_WORK *work = &lbl_1_bss_4;
    s32 j;
    s32 i;
    s32 num;
    s16 grpId;
    s32 digit[10];

    if (work->scoreOn) {
        for (i = 0; i < 2; i++) {
            if (work->score[i].disp < work->score[i].team->score) {
                work->score[i].disp++;
            }
            num = work->score[i].disp;
            grpId = work->score[i].grpId;
            for (j = 1; j >= 0; j--) {
                digit[j] = num % 10;
                num /= 10;
            }
            for (j = 0; j < 2; j++) {
                HuSprBankSet(grpId, j + 2, digit[j]);
                HuSprAttrReset(grpId, j + 2, 4);
            }
        }
    }
}

static inline void fn_1_ScoreNumSet(s16 grpId, s32 num)
{
    s32 j;
    s32 digit[10];

    for (j = 1; j >= 0; j--) {
        digit[j] = num % 10;
        num /= 10;
    }
    for (j = 0; j < 2; j++) {
        HuSprBankSet(grpId, j + 2, digit[j]);
        HuSprAttrReset(grpId, j + 2, 4);
    }
}

void fn_1_31F8(s32 on)
{
    M744_WORK *work = &lbl_1_bss_4;

    work->scoreOn = on;
    if (work->scoreOn) {
        HuSprGrpAttrReset(work->score[0].grpId, 4);
        fn_1_ScoreNumSet(work->score[0].grpId, work->score[0].disp);
        HuSprGrpAttrReset(work->score[1].grpId, 4);
        fn_1_ScoreNumSet(work->score[1].grpId, work->score[1].disp);
        MgScoreBoxDispSet(work->score[0].boxId, 1);
        MgScoreBoxDispSet(work->score[1].boxId, 1);
    }
    else {
        HuSprGrpAttrSet(work->score[0].grpId, 4);
        HuSprGrpAttrSet(work->score[1].grpId, 4);
        MgScoreBoxDispSet(work->score[0].boxId, 0);
        MgScoreBoxDispSet(work->score[1].boxId, 0);
    }
}

void fn_1_33F8(s32 no, s32 time, s32 maxTime, void *arg)
{
    HuVecF pos[2] = { { 1.7e-05f, 173.52715f, 324.03796f }, { 5.2e-05f, 1576.4031f, 1076.1704f } };
    HuVecF target[2] = { { -1e-06f, 243.39124f, -60.59085f }, { 0.0f, 94.0f, -42.0f } };
    HuVecF posTbl[4] = { { -149.0f, 1500.0f, 47.0f }, { -31.0f, 1500.0f, -89.0f }, { 53.0f, 1500.0f, 210.0f }, { 176.0f, 1500.0f, 131.0f } };
    s32 timeTbl[4] = { 0, 10, 25, 30 };
    M744_WORK *work = &lbl_1_bss_4;
    float t;

    t = fn_1_AA44(time, maxTime);
    fn_1_B36C(no, fn_1_A824(t, &lbl_1_data_8C[1], &pos[1]));
    fn_1_B488(no, fn_1_A824(t, &lbl_1_data_A4[1], &target[1]));
    if (work->unk5A0 < 4 && time >= timeTbl[work->unk5A0]) {
        fn_1_53BC(posTbl[work->unk5A0]);
        work->unk5A0++;
    }
}

void fn_1_363C(void)
{
    M744_OBJ *obj;
    M744_POOL *pool;
    s32 id;
    M744_WORK *work;
    float radius;
    float angle;

    work = &lbl_1_bss_4;
    pool = &work->pool[0];
    id = fn_1_C148(pool);
    if (id != -1) {
        obj = fn_1_C25C(pool, id);
        radius = 10.0f * M744_RAND();
        angle = (M_PI * (10.0f * (s32)frandmod(36))) / 180.0;
        obj->start.x = radius * sin(angle);
        obj->start.y = 200.0f;
        obj->start.z = -640.0 + radius * cos(angle);
        radius = 120.0f * M744_RAND();
        angle = (M_PI * (10.0f * (s32)frandmod(36))) / 180.0;
        obj->end.x = radius * sin(angle);
        obj->end.y = 1200.0f;
        obj->end.z = -640.0 + radius * cos(angle);
        obj->rot.y = 360.0f * M744_RAND();
        obj->timer = 0;
        obj->pos = obj->start;
        Hu3DModelPosSetV(obj->mdlId, &obj->pos);
        Hu3DModelRotSetV(obj->mdlId, &obj->rot);
        Hu3DModelAttrReset(obj->mdlId, 1);
        Hu3DModelScaleSet(obj->mdlId, 0.75f, 0.75f, 0.75f);
        fn_1_C434(pool, id, fn_1_3984);
    }
}

s32 fn_1_3984(void *arg)
{
    M744_OBJ *obj = arg;
    float t;

    obj->timer++;
    t = fn_1_A9A4(obj->timer, 30);
    obj->rot.y -= 5.0f;
    if (obj->rot.y < 180.0f) {
        obj->rot.y += 180.0f;
    }
    obj->pos = fn_1_A824(t, &obj->start, &obj->end);
    Hu3DModelPosSetV(obj->mdlId, &obj->pos);
    Hu3DModelRotSetV(obj->mdlId, &obj->rot);
    return t >= 1.0f;
}

void fn_1_3A84(void)
{
    s32 i;
    M744_WORK *work = &lbl_1_bss_4;
    M744_POOL *pool = &work->pool[2];
    M744_SPARK *spark;

    fn_1_C064(pool, 30, sizeof(M744_SPARK));
    for (i = 0; i < 30; i++) {
        spark = fn_1_C25C(pool, i);
        fn_1_3B0C(spark, work->anim[3]);
    }
}

void fn_1_3B0C(M744_SPARK *spark, ANIMDATA *anim)
{
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 i;

    spark->mdlId = Hu3DParticleCreate(anim, 12);
    particle = Hu3DData[spark->mdlId].hookData;
    particle->work = spark;
    data = particle->data;
    for (i = 0; i < 12; i++, data++) {
        data->scale = 0.0f;
        data->time = 0;
        data->parManId = 0;
    }
    particle->dataCnt = 0;
    particle->emitCnt = 0;
    spark->pos.x = 0.0f;
    spark->pos.y = 0.0f;
    spark->pos.z = 0.0f;
    spark->unkE = 0;
    spark->unk12 = 0;
    Hu3DParticleHookSet(spark->mdlId, fn_1_3CD8);
    Hu3DParticleBlendModeSet(spark->mdlId, 0);
    Hu3DParticleColSet(spark->mdlId, 255, 255, 255);
    Hu3DModelAttrSet(spark->mdlId, 1);
    Hu3DModelPosSet(spark->mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(spark->mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(spark->mdlId, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(spark->mdlId, 6);
}

void fn_1_3CD8(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    M744_SPARK *spark;
    s32 i;
    s32 alpha;
    float angle;
    float t;
    float speed;

    spark = particle->work;
    if (spark->unkE) {
        data = particle->data;
        for (i = 0; i < 12; i++, data++) {
            data->time = 1;
            data->parManId = 0;
            data->pos.x = 0.0f;
            data->pos.y = 0.0f;
            data->pos.z = 0.0f;
            data->time = 1;
            if (spark->unk14) {
                data->scale = 80.0f;
            }
            else {
                data->scale = 40.0f;
            }
            speed = 1.0f + 0.2f * M744_RAND();
            angle = (M_PI * (360.0f * i / 12.0f + 15.0f * M744_RAND())) / 180.0;
            data->pos.x = 20.0 * sin(angle);
            data->pos.y = 0.0f;
            data->pos.z = 20.0 * cos(angle);
            data->vel.x = speed * sin(angle);
            data->vel.z = speed * cos(angle);
            data->vel.y = 0.5f;
            data->zRot = 360.0f * M744_RAND();
        }
        spark->unkE = 0;
        spark->unk10 = 0;
    }
    data = particle->data;
    for (i = 0; i < 12; i++, data++) {
        if (data->time) {
            data->parManId++;
            t = fn_1_A9A4(data->parManId, 60);
            if (spark->unk14) {
                data->scale = 80.0f + 60.0f * t;
            }
            else {
                data->scale = 40.0f + 30.0f * t;
            }
            data->pos.x += data->vel.x;
            data->pos.y += data->vel.y;
            data->pos.z += data->vel.z;
            data->vel.x *= 0.995f;
            data->vel.y *= 0.995f;
            data->vel.z *= 0.995f;
            alpha = 255.0f * (1.0f - t);
            if (alpha > 255) {
                alpha = 255;
            }
            if (alpha < 0) {
                alpha = 0;
            }
            data->color.a = alpha;
            data->zRot += 0.01f;
            while (data->zRot > 180.0f) {
                data->zRot -= 360.0f;
            }
            if (data->parManId >= 60) {
                data->scale = 0.0f;
                data->time = 0;
            }
        }
    }
    if (spark->unk12) {
        spark->unk10++;
        if (spark->unk10 >= 60) {
            spark->unk12 = 0;
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_41E4(HuVecF pos)
{
    M744_SPARK *spark;
    M744_POOL *pool;
    s32 id;
    M744_WORK *work;

    work = &lbl_1_bss_4;
    pool = &work->pool[2];
    id = fn_1_C148(pool);
    if (id != -1) {
        spark = fn_1_C25C(pool, id);
        fn_1_C434(pool, id, fn_1_43A4);
        spark->unkE = 1;
        spark->unk12 = 1;
        Hu3DModelAttrReset(spark->mdlId, 1);
        Hu3DModelPosSetV(spark->mdlId, &pos);
        Hu3DModelScaleSet(spark->mdlId, 1.0f, 1.0f, 1.0f);
        spark->unk14 = 0;
    }
}

void fn_1_42C4(HuVecF pos)
{
    M744_SPARK *spark;
    M744_POOL *pool;
    s32 id;
    M744_WORK *work;

    work = &lbl_1_bss_4;
    pool = &work->pool[2];
    id = fn_1_C148(pool);
    if (id != -1) {
        spark = fn_1_C25C(pool, id);
        fn_1_C434(pool, id, fn_1_43A4);
        spark->unkE = 1;
        spark->unk12 = 1;
        Hu3DModelAttrReset(spark->mdlId, 1);
        Hu3DModelPosSetV(spark->mdlId, &pos);
        Hu3DModelScaleSet(spark->mdlId, 1.5f, 1.0f, 1.5f);
        spark->unk14 = 1;
    }
}

s32 fn_1_43A4(void *arg)
{
    M744_SPARK *spark = arg;

    return spark->unk12 == 0;
}

static inline float fn_1_sqrtf(float x)
{
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}

static inline float fn_1_atan2f(float x, float z)
{
    if (z == 0.0f) {
        if (x >= 0.0f) {
            return 1.5707964f;
        }
        else {
            return -1.5707964f;
        }
    }
    else {
        volatile float y = atan2(x, z);
        return y;
    }
}

void fn_1_43CC(M744_PLAYER *player)
{
    M744_WORK *work = &lbl_1_bss_4;
    HuVecF pos;
    s32 waitMin[4] = { 60, 30, 20, 15 };
    s32 waitRand[4] = { 60, 30, 20, 15 };
    s32 coinChance[4] = { 55, 40, 25, 10 };
    s32 moveChance[4] = { 75, 50, 25, 0 };
    M744_OBJ *target;
    M744_COL *col;
    M744_OBJ *best;
    M744_OBJ *best2;
    M744_COL *bestCol;
    M744_COL *bestCol2;
    s32 n;
    float dx;
    float dz;
    float dist;
    float angle;
    float speed;
    float r;
    float bestDist;
    float bestDist2;

    player->mode = 0;
    switch (player->comMode) {
        case 0x00:
            player->comMode = 0x30;
            player->comMax = frandmod(30) + 30;
        case 0x30:
            player->comTimer = 0;
            player->comMode++;
        case 0x31:
            player->comTimer++;
            if ((s16)player->comTimer >= player->comMax) {
                if ((s32)frandmod(100) < moveChance[player->unkA]) {
                    player->comMode = 0x50;
                }
                else {
                    player->comMode = 0x10;
                }
            }
            break;
        case 0x10:
            if (player->unkA < 2) {
                Hu3DModelPosGet(player->mdlId, &pos);
            }
            else {
                Hu3DModelPosGet(work->team[player->team].mdlId, &pos);
            }
            bestDist2 = 1000000.0f;
            bestDist = 1000000.0f;
            best = NULL;
            best2 = NULL;
            bestCol = NULL;
            bestCol2 = NULL;
            for (col = fn_1_B110(); col; col = fn_1_B138()) {
                if ((u32)col->unk30 != 3) {
                    continue;
                }
                target = col->arg;
                dist = (target->pos.x - pos.x) * (target->pos.x - pos.x) + (target->pos.z - pos.z) * (target->pos.z - pos.z);
                if (target->mode == 0) {
                    n = 210 - target->timer;
                    r = 10.0f * n;
                    if (r * r < dist) {
                        continue;
                    }
                }
                else if (target->mode == 1) {
                    n = 15 - target->timer;
                    r = 10.0f * n;
                    if (r * r < dist) {
                        continue;
                    }
                }
                else {
                    continue;
                }
                if (dist < bestDist) {
                    best2 = best;
                    best = target;
                    bestDist2 = bestDist;
                    bestDist = dist;
                    bestCol2 = bestCol;
                    bestCol = col;
                }
            }
            if (best == NULL) {
                player->comMax = waitMin[player->unkA] + frandmod(waitRand[player->unkA]);
                player->comMode = 0x30;
                break;
            }
            target = best;
            col = bestCol;
            if (best2) {
                if (best->value == 1 && (s32)frandmod(100) < coinChance[player->unkA]) {
                    target = best2;
                    col = bestCol2;
                }
                if (best2->value == 5) {
                    target = best2;
                    col = bestCol2;
                }
            }
            dx = target->pos.x - pos.x;
            dz = target->pos.z - pos.z;
            dist = fn_1_sqrtf(dx * dx + dz * dz);
            player->comCol = col;
            if (dist < 75.0f) {
                player->comMode = 0x40;
                break;
            }
            angle = fn_1_atan2f(dx, dz);
            speed = 5.0f;
            player->comVel.x = speed * sin(angle);
            player->comVel.z = speed * cos(angle);
            player->comTarget = target->pos;
            player->comMax = dist / speed;
            player->comMode = 0x20;
            break;
        case 0x20:
            player->comTimer = 0;
            player->comMode++;
        case 0x21:
            player->comTimer++;
            player->vel.x = player->comVel.x;
            player->vel.z = player->comVel.z;
            player->mode = 2;
            if ((s16)player->comTimer >= player->comMax) {
                player->comMax = waitMin[player->unkA] + frandmod(waitRand[player->unkA]);
                player->comMode = 0x30;
                break;
            }
            if (fn_1_B0CC(player->comCol) == 0) {
                player->comMax = waitMin[player->unkA] + frandmod(waitRand[player->unkA]);
                player->comMode = 0x30;
                break;
            }
            if (player->unkA < 2) {
                Hu3DModelPosGet(player->mdlId, &pos);
            }
            else {
                Hu3DModelPosGet(work->team[player->team].mdlId, &pos);
            }
            target = player->comCol->arg;
            dist = (target->pos.x - pos.x) * (target->pos.x - pos.x) + (target->pos.z - pos.z) * (target->pos.z - pos.z);
            if (dist < 5625.0f) {
                player->comMode = 0x40;
            }
            break;
        case 0x40:
            player->comTimer = 0;
            player->comMax = 90;
            player->comMode++;
        case 0x41:
            player->comTimer++;
            if ((s16)player->comTimer >= player->comMax) {
                player->comMax = waitMin[player->unkA] + frandmod(waitRand[player->unkA]);
                player->comMode = 0x30;
                break;
            }
            if (fn_1_B0CC(player->comCol) == 0) {
                player->comMax = waitMin[player->unkA] + frandmod(waitRand[player->unkA]);
                player->comMode = 0x30;
                break;
            }
            break;
        case 0x50:
            Hu3DModelPosGet(player->mdlId, &pos);
            dist = 450.0 * sin(M_PI * (0.5f * M744_RAND()));
            angle = (M_PI * (12.0f * (s32)frandmod(30))) / 180.0;
            dx = dist * sin(angle) - pos.x;
            dz = dist * cos(angle) - pos.z;
            dist = fn_1_sqrtf(dx * dx + dz * dz);
            if (dist > 450.0f) {
                dist = 450.0f;
            }
            angle = fn_1_atan2f(dx, dz);
            speed = 5.0f;
            player->comVel.x = speed * sin(angle);
            player->comVel.z = speed * cos(angle);
            player->comMax = dist / speed;
            player->comTimer = 0;
            player->comMode++;
            break;
        case 0x51:
            player->comTimer++;
            player->vel.x = player->comVel.x;
            player->vel.z = player->comVel.z;
            player->mode = 2;
            if ((s16)player->comTimer >= player->comMax) {
                player->comMax = waitMin[player->unkA] + frandmod(waitRand[player->unkA]);
                player->comMode = 0x30;
            }
            break;
        case 0x60:
            player->comMax = frandmod(5) + 5;
            player->comTimer = 0;
            player->comMode++;
        case 0x61:
            player->comTimer++;
            if ((s16)player->comTimer >= player->comMax) {
                player->comMode = 0x10;
            }
            break;
    }
}

typedef struct M744_SPLASH_s {
    s16 mdlId; // 0x0
    s16 time; // 0x2
    s16 maxTime; // 0x4
    float motMax; // 0x8
} M744_SPLASH; // size 0xC

void fn_1_50E4(void)
{
    M744_WORK *work = &lbl_1_bss_4;
    s16 mdlId;
    M744_SPLASH *splash;
    s32 i;
    s32 *data;
    M744_POOL *pool;

    pool = &work->pool2;
    data = lbl_1_data_28;
    fn_1_C064(pool, 128, sizeof(M744_SPLASH));
    for (i = 0; i < 128; i++) {
        splash = fn_1_C25C(pool, i);
        if (work->mdlId[17] < 0) {
            mdlId = work->mdlId[17] = Hu3DModelCreate(HuDataSelHeapReadNum(data[17], HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            mdlId = Hu3DModelLink(work->mdlId[17]);
        }
        splash->mdlId = mdlId;
        splash->motMax = Hu3DMotionMaxTimeGet(mdlId);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(mdlId, 2);
    }
}

s32 fn_1_51C8(void *arg)
{
    M744_SPLASH *splash = arg;
    float t;

    splash->time++;
    t = fn_1_A8F4(splash->time, splash->maxTime);
    Hu3DMotionTimeSet(splash->mdlId, splash->motMax * t);
    if (splash->time >= splash->maxTime) {
        Hu3DModelAttrSet(splash->mdlId, HU3D_ATTR_DISPOFF);
        return 1;
    }
    return 0;
}

void fn_1_525C(HuVecF pos, float rotY, s32 charNo)
{
    M744_WORK *work = &lbl_1_bss_4;
    M744_POOL *pool = &work->pool2;
    s32 id;
    M744_SPLASH *splash;

    id = fn_1_C148(pool);
    if (id != -1) {
        splash = fn_1_C25C(pool, id);
        fn_1_C434(pool, id, fn_1_51C8);
        pos.y = 0.1f;
        Hu3DModelPosSetV(splash->mdlId, &pos);
        Hu3DModelRotSet(splash->mdlId, 0.0f, rotY, 0.0f);
        Hu3DMotionTimeSet(splash->mdlId, 0.0f);
        Hu3DModelAttrReset(splash->mdlId, HU3D_ATTR_DISPOFF);
        splash->time = 0;
        splash->maxTime = 180;
    }
}

s32 fn_1_5344(void *arg)
{
    M744_WORK *work = arg;

    if (Hu3DMotionShapeTimeGet(work->mdlId[13]) >= 180.0f) {
        Hu3DMotionShapeStartEndSet(work->mdlId[13], 180.0f, Hu3DMotionShapeMaxTimeGet(work->mdlId[13]));
        return 1;
    }
    return 0;
}

void fn_1_53BC(HuVecF pos)
{
    M744_WORK *work = &lbl_1_bss_4;
    M744_POOL *pool = &work->pool[0];
    s32 id;
    M744_OBJ *obj;

    id = fn_1_C148(pool);
    if (id != -1) {
        obj = fn_1_C25C(pool, id);
        obj->pos = pos;
        obj->rot.y = 180.0f * ((s32)frandmod(10001) / 10000.0f);
        Hu3DModelPosSetV(obj->mdlId, &obj->pos);
        Hu3DModelRotSetV(obj->mdlId, &obj->rot);
        Hu3DModelPosSet(obj->mdlId2, obj->pos.x, 0.2f, obj->pos.z);
        Hu3DModelRotSetV(obj->mdlId2, &obj->rot);
        Hu3DMotionTimeSet(obj->mdlId2, 0.0f);
        Hu3DModelAttrReset(obj->mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(obj->mdlId2, HU3D_ATTR_DISPOFF);
        fn_1_C434(pool, id, fn_1_2674);
        fn_1_AFB8(&obj->col, obj, (M744_COLFUNC)fn_1_20FC, fn_1_23D0, fn_1_2440, &obj->pos);
        fn_1_B0C0(&obj->col, 50.0f, 4);
        fn_1_B164(&obj->col, 2);
        obj->timer = 0;
        obj->dead = 0;
        obj->mode = 0;
        obj->depth = 0.0f;
    }
}

void fn_1_5578(void)
{
    M744_WORK *work = &lbl_1_bss_4;
    s16 mdlId;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 i;

    mdlId = Hu3DParticleCreate(work->anim[4], 32);
    work->mdlId2 = mdlId;
    particle = Hu3DData[mdlId].hookData;
    particle->work = &work->mdlId2;
    data = particle->data;
    for (i = 0; i < 32; i++, data++) {
        data->scale = 0.0f;
        data->time = 0;
        data->parManId = 0;
    }
    particle->dataCnt = 0;
    particle->emitCnt = 0;
    work->unk5C6 = 0;
    work->unk5C8 = 0;
    work->unk5CC = 25.0f;
    Hu3DParticleHookSet(mdlId, fn_1_571C);
    Hu3DParticleBlendModeSet(mdlId, 1);
    Hu3DParticleColSet(mdlId, 255, 255, 255);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelPosSet(mdlId, 0.0f, 110.0f, -640.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(mdlId, 6);
}

typedef struct M744_FOUNTAIN_s {
    s16 mdlId; // 0x0
    s16 on; // 0x2
    s16 timer; // 0x4
    float power; // 0x8
} M744_FOUNTAIN;

void fn_1_571C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    M744_FOUNTAIN *fountain;
    s32 i;
    s32 alpha;
    float speed;
    float angle;
    float t;

    fountain = particle->work;
    if (fountain->on) {
        if (fountain->power < 50.0f) {
            fountain->power += 0.25f;
        }
        fountain->timer++;
        fountain->timer = 0;
        data = particle->data;
        for (i = 0; i < 32; i++, data++) {
            if (data->time == 0) {
                data->time = 1;
                data->parManId = 0;
                speed = fountain->power * ((s32)frandmod(10001) / 10000.0f);
                angle = 2.0 * (M_PI * ((s32)frandmod(10001) / 10000.0f));
                data->pos.x = speed * sin(angle);
                data->pos.y = 200.0f;
                data->pos.z = speed * cos(angle);
                speed = (fountain->power * (5.0f * ((s32)frandmod(10001) / 10000.0f))) / 50.0f;
                data->vel.x = speed * sin(angle);
                data->vel.z = speed * cos(angle);
                data->vel.y = 40.0f - (20.0f * fountain->power) / 50.0f;
                data->zRot = 360.0f * ((s32)frandmod(10001) / 10000.0f);
                data->scale = 30.0f + 50.0f * ((s32)frandmod(10001) / 10000.0f);
                break;
            }
        }
    }
    data = particle->data;
    for (i = 0; i < 32; i++, data++) {
        if (data->time != 0) {
            data->parManId++;
            t = fn_1_A9A4(data->parManId, 30);
            data->pos.x += data->vel.x;
            data->pos.y += data->vel.y;
            data->pos.z += data->vel.z;
            data->vel.x *= 1.01f;
            data->vel.y *= 0.95f;
            data->vel.z *= 1.01f;
            alpha = 255.0 * sin(M_PI * fn_1_A89C(data->parManId, 30));
            if (alpha > 255) {
                alpha = 255;
            }
            if (alpha < 0) {
                alpha = 0;
            }
            data->color.a = alpha;
            if (data->parManId & 1) {
                data->color.a = 0;
            }
            data->zRot += 0.25f;
            while (data->zRot > 180.0f) {
                data->zRot -= 360.0f;
            }
            if (data->parManId > 30) {
                data->scale = 0.0f;
                data->time = 0;
            }
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_5BFC(void)
{
    s32 i;
    M744_WORK *work = &lbl_1_bss_4;
    HuVecF pos[8] = {
        { -451.0f, 40.0f, -592.0f },
        { 454.0f, 40.0f, -503.0f },
        { 350.0f, 40.0f, -442.0f },
        { -651.0f, 40.0f, -49.0f },
        { -570.0f, 40.0f, 52.0f },
        { 602.0f, 40.0f, -53.0f },
        { -456.0f, 40.0f, 471.0f },
        { 457.0f, 40.0f, 340.0f },
    };
    HuVecF tmp;
    s32 a;
    s32 b;
    s16 mdlId;

    for (i = 0; i < 8; i++) {
        a = frandmod(8);
        b = frandmod(8);
        tmp = pos[a];
        pos[a] = pos[b];
        pos[b] = tmp;
    }
    for (i = 0; i < 3; i++) {
        mdlId = fn_1_D4D0(&work->eff3[i], work->anim[5]);
        Hu3DModelPosSetV(mdlId, &pos[i]);
    }
}

s32 fn_1_5D40(void *arg)
{
    M744_EFFECT3 *eff = arg;

    if (eff->unk20 < 32) {
        eff->unk4 = 1;
    }
    else if (eff->unk20 < 128) {
        eff->unk4 = 4;
    }
    else if (eff->unk20 < 896) {
        eff->unk4 = 10;
    }
    else {
        eff->unk4 = 1;
    }
    if (eff->unk20 >= 1024) {
        return 1;
    }
    return 0;
}

#pragma auto_inline on
HuVecF fn_1_5DC0(void)
{
    M744_WORK *work = &lbl_1_bss_4;
    HuVecF pos;
    float radius;
    float angle;

    radius = 450.0 * sin(M_PI * (0.5f * ((s32)frandmod(10001) / 10000.0f)));
    angle = (M_PI * (90.0f * work->order[work->unk494] + 6.0f * (s32)frandmod(15))) / 180.0;
    pos.x = radius * sin(angle);
    pos.y = 1500.0f;
    pos.z = radius * cos(angle);
    work->unk494++;
    if (work->unk494 > 3) {
        work->unk494 = 0;
        fn_1_2934();
    }
    return pos;
}
#pragma auto_inline reset

void fn_1_6050(void)
{
    s32 i;
    s32 n;
    M744_WORK *work = &lbl_1_bss_4;
    s32 j;
    s32 a;
    s32 b;
    s32 ofs;
    u8 tmp;
    u8 buf[36];
    s32 num[9] = { 7, 0, 3, 10, 1, 2, 11, 1, 1 };

    ofs = 0;
    for (j = 0; j < 3; j++) {
        for (i = 0, n = 0; i < num[j * 3]; i++, n++) {
            buf[n] = 1;
        }
        for (i = 0; i < num[j * 3 + 1]; i++, n++) {
            buf[n] = 2;
        }
        for (i = 0; i < num[j * 3 + 2]; i++, n++) {
            buf[n] = 0;
        }
        for (i = 0; i < n * 2; i++) {
            a = frandmod(n);
            b = frandmod(n);
            tmp = buf[a];
            buf[a] = buf[b];
            buf[b] = tmp;
        }
        for (i = 0; i < n; i++) {
            work->unk49E[i + ofs] = buf[i];
        }
        ofs += n;
    }
    if (work->unk49E[35] == 0) {
        work->unk49E[35] = 1;
    }
}

#pragma auto_inline on
void fn_1_6224(void)
{
    M744_WORK *work = &lbl_1_bss_4;
    float time;

    if (work->unk4C2 < 10) {
        time = (work->unk4C2 * 600) / 10;
        if (work->timer >= time) {
            switch (work->unk49E[work->unk4C2]) {
                case 1:
                    fn_1_2764();
                    break;
                case 2:
                    fn_1_2BFC();
                    break;
            }
            work->unk4C2++;
        }
    }
    else if (work->unk4C2 < 23) {
        time = ((work->unk4C2 - 10) * 600) / 13;
        if (work->timer >= 600.0f + time) {
            switch (work->unk49E[work->unk4C2]) {
                case 1:
                    fn_1_2764();
                    break;
                case 2:
                    fn_1_2BFC();
                    break;
            }
            work->unk4C2++;
        }
    }
    else if (work->unk4C2 < 36) {
        time = ((work->unk4C2 - 23) * 420) / 13;
        if (work->timer >= 600.0f + (600.0f + time)) {
            switch (work->unk49E[work->unk4C2]) {
                case 1:
                    fn_1_2764();
                    break;
                case 2:
                    fn_1_2BFC();
                    break;
            }
            work->unk4C2++;
        }
    }
}
#pragma auto_inline reset

typedef struct M744_RING_s {
    M744_TEAM *team; // 0x0
    s16 mdlId; // 0x4
} M744_RING; // size 0x8

void fn_1_7FB8(void)
{
    M744_WORK *work = &lbl_1_bss_4;
    s32 i;
    s16 mdlId;
    M744_RING *ring;
    s32 *data;
    M744_POOL *pool;

    pool = &work->pool3;
    data = lbl_1_data_28;
    fn_1_C064(pool, 10, sizeof(M744_RING));
    for (i = 0; i < 10; i++) {
        ring = fn_1_C25C(pool, i);
        if (work->mdlId[4] < 0) {
            mdlId = work->mdlId[4] = Hu3DModelCreate(HuDataSelHeapReadNum(data[4], HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            mdlId = Hu3DModelLink(work->mdlId[4]);
        }
        ring->mdlId = mdlId;
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(mdlId, 6);
    }
}

s32 fn_1_8080(void *arg)
{
    M744_RING *ring = arg;

    Hu3DModelPosSetV(ring->mdlId, &ring->team->pos);
    Hu3DModelRotSetV(ring->mdlId, &ring->team->rot);
    if (Hu3DMotionEndCheck(ring->mdlId)) {
        Hu3DModelAttrSet(ring->mdlId, HU3D_ATTR_DISPOFF);
        return 1;
    }
    return 0;
}

void fn_1_80F4(M744_TEAM *team)
{
    M744_WORK *work = &lbl_1_bss_4;
    M744_POOL *pool = &work->pool3;
    s32 id;
    M744_RING *ring;

    id = fn_1_C148(pool);
    if (id != -1) {
        ring = fn_1_C25C(pool, id);
        fn_1_C434(pool, id, fn_1_8080);
        Hu3DModelPosSetV(ring->mdlId, &team->pos);
        Hu3DModelRotSetV(ring->mdlId, &team->rot);
        Hu3DMotionTimeSet(ring->mdlId, 0.0f);
        Hu3DModelAttrReset(ring->mdlId, HU3D_ATTR_DISPOFF);
        ring->team = team;
    }
}

s32 fn_1_81A4(void *arg)
{
    s16 mdlId;
    M744_WORK *work = arg;

    mdlId = work->mdlId[10];
    if (Hu3DMotionTimeGet(mdlId) >= 180.0) {
        Hu3DMotionStartEndSet(mdlId, 180.0f, Hu3DMotionMaxTimeGet(mdlId));
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        return 1;
    }
    return 0;
}

s32 fn_1_8238(void *arg)
{
    M744_WORK *work = arg;
    s32 result = 0;
    float t;

    switch (work->unk5A0) {
        case 0:
            if (Hu3DMotionTimeGet(work->mdlId[12]) > 55.0f) {
                Hu3DModelAttrSet(work->mdlId[13], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(work->mdlId[10], HU3D_MOTATTR_PAUSE);
                work->unk5A8 = Hu3DMotionTimeGet(work->mdlId[10]);
                HuAudFXPlay(0x659);
                work->unk5A0++;
            }
            break;
        case 1:
            work->unk5A4++;
            t = work->unk5A4 / 60.0f;
            Hu3DMotionTimeSet(work->mdlId[10], work->unk5A8 + (279.0f - work->unk5A8) * t);
            if (work->unk5A4 >= 60) {
                result = 1;
            }
            break;
    }
    return result;
}
