#include "REL/m767dll.h"

void fn_1_E8(s16 mode, s16 frameNo);
void fn_1_184(s16 mode, s16 frameNo);
void fn_1_1E4(s16 mode, s16 frameNo);
void fn_1_258(s16 mode, s16 frameNo);
void fn_1_2DC(s16 mode, s16 frameNo);
void fn_1_36C(s16 mode, s16 frameNo);
void fn_1_3C8(s16 mode, s16 frameNo);
void fn_1_450(s16 mode, s16 frameNo);
void fn_1_4A4(s16 mode, s16 frameNo);
void fn_1_548(s16 mode, s16 frameNo);

s32 lbl_1_data_0 = 1;
MGSEQ_PARAM lbl_1_data_4 = { 30, 0, fn_1_E8, fn_1_1E4, fn_1_258, fn_1_36C, fn_1_3C8, fn_1_450, fn_1_4A4, fn_1_548, fn_1_184 };
s32 lbl_1_data_2C[1] = { 0 };

HuVecF lbl_1_bss_10;
s32 lbl_1_bss_C;
s16 lbl_1_bss_8;
OMOBJMAN *lbl_1_bss_4;
M767_WORK *lbl_1_bss_0;

void ObjectSetup(void)
{
    lbl_1_bss_4 = MgActorObjectSetup();
    MgSeqCreate(&lbl_1_data_4);
    MgSeqModeHookAdd(4, fn_1_2DC);
}

void fn_1_E8(s16 mode, s16 frameNo)
{
    M767_WORK *work;
    MgSeqModeChangeOff();
    work = lbl_1_bss_0 = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M767_WORK), HU_MEMNUM_OVL);
    memset(lbl_1_bss_0, 0, sizeof(M767_WORK));
    fn_1_968(work, lbl_1_bss_4);
    work->mode = 0;
    work->unk10 = 0;
    work->time = work->unk14 = 0;
    fn_1_C484(work);
    MgSeqModeNext();
}

void fn_1_184(s16 mode, s16 frameNo)
{
    M767_WORK *work = lbl_1_bss_0;
    MgSeqModeChangeOff();
    fn_1_BF0(work);
    HuMemDirectFree(lbl_1_bss_0);
    lbl_1_bss_0 = NULL;
    MgSeqModeNext();
}

void fn_1_1E4(s16 mode, s16 frameNo)
{
    M767_WORK *work = lbl_1_bss_0;
    M767_STAGE *stage = &work->stage;
    MgSeqModeChangeOff();
    if (fn_1_C724(work)) {
        lbl_1_bss_8 = 0;
        MgSeqModeNext();
    }
    work->mode = 1;
    fn_1_C98(work, 0);
}

void fn_1_258(s16 mode, s16 frameNo)
{
    M767_WORK *work = lbl_1_bss_0;
    GAMEMESID mesId;
    MgSeqModeChangeOn();
    mesId = MgSeqTimerGMesIDGet();
    if (work->bgmNo < 0) {
        work->bgmNo = fn_1_740(0x42);
    }
    lbl_1_bss_8++;
    work->mode = 2;
    fn_1_C98(work, 0);
}

void fn_1_2DC(s16 mode, s16 frameNo)
{
    s32 i;
    M767_WORK *work = lbl_1_bss_0;
    M767_PLAYER *player;
    MgSeqModeChangeOn();
    work->mode = 3;
    for (i = 0; i < 1; i++) {
        player = &work->player[i];
        player->unk4 = 0;
    }
    fn_1_C98(work, 0);
    lbl_1_data_0 = 1;
}

void fn_1_36C(s16 mode, s16 frameNo)
{
    M767_WORK *work = lbl_1_bss_0;
    work->unk39C = 1;
    work->mode = 4;
    MgSeqModeChangeOff();
    if (fn_1_C98(work, 1)) {
        MgSeqModeNext();
    }
}

void fn_1_3C8(s16 mode, s16 frameNo)
{
    M767_WORK *work = lbl_1_bss_0;
    M767_STAGE *stage = &work->stage;
    M767_MODEL *model = &work->model;
    MgSeqModeChangeOff();
    MgSeqModeNext();
    if (lbl_1_data_0) {
        lbl_1_data_0 = 0;
    }
    work->unk39C = 0;
    work->mode = 5;
    fn_1_C98(work, 0);
}

void fn_1_450(s16 mode, s16 frameNo)
{
    M767_WORK *work = lbl_1_bss_0;
    MgSeqModeChangeOff();
    MgSeqModeNext();
    fn_1_CF2C(work);
    work->mode = 6;
    fn_1_C98(work, 0);
}

void fn_1_4A4(s16 mode, s16 frameNo)
{
    M767_WORK *work = lbl_1_bss_0;
    GAMEMESID mesId;
    MgSeqModeChangeOff();
    mesId = MgSeqTimerGMesIDGet();
    if (work->bgmNo >= 0 && (GMesStatGet(mesId) & 0x10)) {
        fn_1_6F0(work->bgmNo, 1000);
        work->bgmNo = -1;
    }
    if (fn_1_CF84(work)) {
        MgSeqModeNext();
    }
    work->mode = 7;
    fn_1_C98(work, 0);
}

void fn_1_548(s16 mode, s16 frameNo)
{
    M767_WORK *work = lbl_1_bss_0;
    MgSeqModeChangeOn();
    work->mode = 8;
    fn_1_C98(work, 0);
}

s32 fn_1_590(int seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_5B8(int seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_5E0(int seNo, s32 speed)
{
    HuAudFXFadeOut(seNo, speed);
}

void fn_1_610(int seNo, s16 pan)
{
    HuAudFXPanning(seNo, pan);
}

void fn_1_640(int seNo, s16 vol)
{
    HuAudFXVolSet(seNo, vol);
}

void fn_1_670(Vec *pos, Vec *heading, float sndDist, float sndSpeed, float startDis, float frontSurDis, float backSurDis)
{
    HuAudFXListnerSetEX(pos, heading, sndDist, sndSpeed, startDis, frontSurDis, backSurDis);
}

s32 fn_1_6C8(s16 streamId)
{
    return HuAudSStreamPlay(streamId);
}

void fn_1_6F0(s32 streamNo, s32 speed)
{
    HuAudSStreamFadeOut(streamNo, speed);
}

void fn_1_720(void)
{
    HuAudAllStop();
}

s32 fn_1_740(s16 streamId)
{
    return HuAudBGMPlay(streamId);
}

s32 fn_1_768(s16 streamId)
{
    return HuAudJinglePlay(streamId);
}

s32 fn_1_790(s16 streamId, s16 chanNo)
{
    return HuAudSStreamChanPlay(streamId, chanNo);
}

void fn_1_7C0(int seNo, HuVecF *pos, s32 vol, s32 pan)
{
    float x;
    float y;
    float vol2;
    if (pan) {
        x = 2.0f * (pos->x / 576.0f - 0.5f);
        x = 64.0f + 16.0f * x;
        HuAudFXPanning(seNo, x);
    }
    if (vol) {
        y = pos->y / 480.0f;
        y = (y > 1.0f) ? 1.0f : ((y < 0.0f) ? 0.0f : y);
        vol2 = 104.0f + 23.0f * y;
        HuAudFXVolSet(seNo, vol2);
    }
}
