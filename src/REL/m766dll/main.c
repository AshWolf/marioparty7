#include "REL/m766dll.h"

void fn_1_E8(s16 mode, s16 frameNo);
void fn_1_180(s16 mode, s16 frameNo);
void fn_1_1DC(s16 mode, s16 frameNo);
void fn_1_248(s16 mode, s16 frameNo);
void fn_1_2CC(s16 mode, s16 frameNo);
void fn_1_36C(s16 mode, s16 frameNo);
void fn_1_3C8(s16 mode, s16 frameNo);
void fn_1_4AC(s16 mode, s16 frameNo);
void fn_1_500(s16 mode, s16 frameNo);
void fn_1_5A4(s16 mode, s16 frameNo);

s32 lbl_1_data_0 = 1;
MGSEQ_PARAM lbl_1_data_4 = { 30, 0, fn_1_E8, fn_1_1DC, fn_1_248, fn_1_36C, fn_1_3C8, fn_1_4AC, fn_1_500, fn_1_5A4, fn_1_180 };

M766_EFFWORK *lbl_1_bss_48;
s16 lbl_1_bss_28[16];
s32 lbl_1_bss_24;
s16 lbl_1_bss_22; // unreferenced padding
s16 lbl_1_bss_20;
s16 lbl_1_bss_18[4];
s32 lbl_1_bss_10[2];
s16 lbl_1_bss_A[3]; // unreferenced padding
s16 lbl_1_bss_8;
OMOBJMAN *lbl_1_bss_4;
M766_WORK *lbl_1_bss_0;

void ObjectSetup(void)
{
    lbl_1_bss_4 = MgActorObjectSetup();
    MgSeqCreate(&lbl_1_data_4);
    MgSeqModeHookAdd(4, fn_1_2CC);
}

void fn_1_E8(s16 mode, s16 frameNo)
{
    M766_WORK *work;
    work = lbl_1_bss_0 = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M766_WORK), HU_MEMNUM_OVL);
    memset(lbl_1_bss_0, 0, sizeof(M766_WORK));
    fn_1_9C4(work, lbl_1_bss_4);
    work->mode = 0;
    work->unk10 = 0;
    work->unkC = work->unk14 = 0;
    fn_1_FB0C(work);
    MgSeqModeNext();
}

void fn_1_180(s16 mode, s16 frameNo)
{
    M766_WORK *work = lbl_1_bss_0;
    fn_1_C80(work);
    HuMemDirectFree(lbl_1_bss_0);
    lbl_1_bss_0 = NULL;
    MgSeqModeNext();
}

void fn_1_1DC(s16 mode, s16 frameNo)
{
    M766_WORK *work = lbl_1_bss_0;
    MgSeqModeChangeOff();
    if (fn_1_FDF8(work)) {
        lbl_1_bss_8 = 0;
        MgSeqModeNext();
    }
    work->mode = 1;
    fn_1_D28(work, 0);
}

void fn_1_248(s16 mode, s16 frameNo)
{
    M766_WORK *work = lbl_1_bss_0;
    GAMEMESID mesId;
    MgSeqModeChangeOn();
    mesId = MgSeqTimerGMesIDGet();
    if (work->bgmNo < 0) {
        work->bgmNo = fn_1_79C(0x42);
    }
    lbl_1_bss_8++;
    work->mode = 2;
    fn_1_D28(work, 0);
}

void fn_1_2CC(s16 mode, s16 frameNo)
{
    s32 i;
    M766_WORK *work = lbl_1_bss_0;
    M766_PLAYER *player;
    MgSeqModeChangeOn();
    work->mode = 3;
    for (i = 0; i < 1; i++) {
        player = &work->player[i];
        fn_1_9AE0(player, 1, -1);
        player->unk74 = 1;
    }
    fn_1_D28(work, 0);
    lbl_1_data_0 = 1;
}

void fn_1_36C(s16 mode, s16 frameNo)
{
    M766_WORK *work = lbl_1_bss_0;
    work->unkF48 = 1;
    work->mode = 4;
    MgSeqModeChangeOff();
    if (fn_1_D28(work, 1)) {
        MgSeqModeNext();
    }
}

void fn_1_3C8(s16 mode, s16 frameNo)
{
    M766_WORK *work = lbl_1_bss_0;
    M766_EFFECT *effect = &work->effect;
    M766_STAGE *stage = &work->stage;
    s32 i;
    M766_PLAYER *player;
    M766_EFFOBJ *obj;
    MgSeqModeChangeOff();
    MgSeqModeNext();
    if (lbl_1_data_0) {
        for (i = 0; i < 1; i++) {
            player = &work->player[i];
            player->unk74 = 0;
            player->pad.type = 0;
        }
        for (i = 0; i < 16; i++) {
            obj = &effect->obj[i];
            obj->unk30 = 1;
        }
        lbl_1_data_0 = 0;
    }
    work->unkF48 = 0;
    work->mode = 5;
    fn_1_D28(work, 0);
}

void fn_1_4AC(s16 mode, s16 frameNo)
{
    M766_WORK *work = lbl_1_bss_0;
    MgSeqModeChangeOff();
    MgSeqModeNext();
    fn_1_10FF8(work);
    work->mode = 6;
    fn_1_D28(work, 0);
}

void fn_1_500(s16 mode, s16 frameNo)
{
    M766_WORK *work = lbl_1_bss_0;
    GAMEMESID mesId;
    MgSeqModeChangeOff();
    mesId = MgSeqTimerGMesIDGet();
    if (work->bgmNo >= 0 && (GMesStatGet(mesId) & 0x10)) {
        fn_1_74C(work->bgmNo, 1000);
        work->bgmNo = -1;
    }
    if (fn_1_11050(work)) {
        MgSeqModeNext();
    }
    work->mode = 7;
    fn_1_D28(work, 0);
}

void fn_1_5A4(s16 mode, s16 frameNo)
{
    M766_WORK *work = lbl_1_bss_0;
    MgSeqModeChangeOn();
    work->mode = 8;
    fn_1_D28(work, 0);
}

s32 fn_1_5EC(int seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_614(int seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_63C(int seNo, s32 speed)
{
    HuAudFXFadeOut(seNo, speed);
}

void fn_1_66C(int seNo, s16 pan)
{
    HuAudFXPanning(seNo, pan);
}

void fn_1_69C(int seNo, s16 vol)
{
    HuAudFXVolSet(seNo, vol);
}

void fn_1_6CC(Vec *pos, Vec *heading, float sndDist, float sndSpeed, float startDis, float frontSurDis, float backSurDis)
{
    HuAudFXListnerSetEX(pos, heading, sndDist, sndSpeed, startDis, frontSurDis, backSurDis);
}

s32 fn_1_724(s16 streamId)
{
    return HuAudSStreamPlay(streamId);
}

void fn_1_74C(s32 streamNo, s32 speed)
{
    HuAudSStreamFadeOut(streamNo, speed);
}

void fn_1_77C(void)
{
    HuAudAllStop();
}

s32 fn_1_79C(s16 streamId)
{
    return HuAudBGMPlay(streamId);
}

s32 fn_1_7C4(s16 streamId)
{
    return HuAudJinglePlay(streamId);
}

s32 fn_1_7EC(s16 streamId, s16 chanNo)
{
    return HuAudSStreamChanPlay(streamId, chanNo);
}

void fn_1_81C(int seNo, HuVecF *pos, s32 vol, s32 pan)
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
