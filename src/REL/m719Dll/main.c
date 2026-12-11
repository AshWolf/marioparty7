#include "REL/m719Dll.h"
#include "math.h"
#include "game/window.h"

typedef struct M719Se_s {
    s32 num;
    float pan[3];
    float vol[3];
    s32 seNo;
} M719_SE;

void fn_1_73C(void);
void fn_1_87C(void);
void fn_1_9BC(void);
void fn_1_AFC(void);
void fn_1_13F0(OMOBJ *obj);
void fn_1_4B0(OMOBJ *obj);
void fn_1_6204(OMOBJ *obj);
void fn_1_689C(OMOBJ *obj);
void fn_1_68F8(OMOBJ *obj);
void fn_1_11E4(OMOBJ *obj);
void fn_1_5414(M719_PLAYER *player, s32 on);
void fn_1_3BC0(M719_PLAYER *player);
void fn_1_4394(M719_PLAYER *player);
void fn_1_4B44(M719_PLAYER *player);
void fn_1_36F0(M719_PLAYER *player, s32 mode);
void fn_1_1828(OMOBJ *obj);
void fn_1_2AAC(void);
s32 fn_1_55F0(M719_PLAYER *player, s32 (*tbl)[4]);
void fn_1_7300(void);
void fn_1_71F0(M719_PLAYER *player, s32 type);
void fn_1_6FA4(s16 mode, s16 frameNo);
void fn_1_6FC4(s16 mode, s16 frameNo);
void fn_1_6FC8(s16 mode, s16 frameNo);
void fn_1_7008(s16 mode, s16 frameNo);
void fn_1_700C(s16 mode, s16 frameNo);
void fn_1_704C(s16 mode, s16 frameNo);
void fn_1_7050(s16 mode, s16 frameNo);
void fn_1_7054(s16 mode, s16 frameNo);
void fn_1_70BC(s16 mode, s16 frameNo);
void fn_1_70FC(void);
void fn_1_71A0(void);
void fn_1_7328(HUMC_RESPONSE *resp);
void fn_1_7434(HUMC_RESPONSE *resp);

s32 lbl_1_data_0 = -1;
s32 lbl_1_data_4[50] = {
    0xB00000, 0xB00006, 0xAA005C, 0xAA005A, 0x4F0000, 0x4F0006, 0x49005C, 0x49005A, 0xE10000, 0xE10006, 0xDB005C, 0xDB005A,
    0x10D0000, 0x10D0006, 0x107005C, 0x107005A, 0x1050000, 0x1050006, 0xFF005C, 0xFF005A, 0x240000, 0x240006, 0x1E005C, 0x1E005A,
    0xFE0000, 0xFE0006, 0xF8005C, 0xF8005A, 0x480000, 0x480006, 0x42005C, 0x42005A, 0xEE0000, 0xEE0006, 0xE8005C, 0xE8005A,
    0x410000, 0x410006, 0x3B005C, 0x3B005A, 0x1D0000, 0x1D0006, 0x17005C, 0x17005A, 0x3A0000, 0x3A0006, 0x34005C, 0x34005A,
    0x01020407, 0,
};
float lbl_1_data_CC[4][2] = { { 100.0f, 60.0f }, { 100.0f, 110.0f }, { 100.0f, 160.0f }, { 100.0f, 210.0f } };
OM_CAMERA_VIEW lbl_1_data_EC[5] = {
    { { 0.0f, 150.0f, -20000.0f }, { -40.0f, 0.0f, 0.0f }, 6000.0f },
    { { 0.0f, 0.0f, 0.0f }, { -18.0f, 0.0f, 0.0f }, 3625.0f },
    { { 0.0f, 750.0f, 500.0f }, { -33.0f, 0.0f, 0.0f }, 3675.0f },
    { { 0.0f, 425.0f, -20000.0f }, { -24.204556f, 0.0f, 0.0f }, 4725.0f },
    { { 0.0f, 100.0f, -21500.0f }, { -5.0f, 0.0f, 0.0f }, 6025.0f },
};
s32 lbl_1_data_178[4] = { 0, 0, 0, 0 };
MGSEQ_PARAM lbl_1_data_188 = { 0, 0, fn_1_6FA4, fn_1_6FC4, fn_1_6FC8, fn_1_7008, fn_1_700C, fn_1_704C, fn_1_7050, fn_1_7054, fn_1_70BC };
s32 lbl_1_data_1B0 = 300;
s32 lbl_1_data_1B4 = -2;
s32 lbl_1_data_1B8 = 300;
s32 lbl_1_data_1BC = -4;
s32 lbl_1_data_1C0 = 300;
s32 lbl_1_data_1C4 = -6;
s32 lbl_1_data_1C8 = 300;
s32 lbl_1_data_1CC[12] = { 0x10000, 0x10001, 0x10002, 0x10003, 0x10004, 0x10005, 0x10006, 0x10007, 0x10008, 0x10009, 0x1000A, 0x1000B };

s32 lbl_1_bss_280[39][4];
s32 lbl_1_bss_234[19];
s32 lbl_1_bss_210[9];
OMOBJ *lbl_1_bss_20C;
HuVecF lbl_1_bss_200;
HuVecF lbl_1_bss_1F4;
HuVecF lbl_1_bss_1E8;
s32 lbl_1_bss_1E4;
s32 lbl_1_bss_1E0;
s32 lbl_1_bss_1DC;
OMOBJ *lbl_1_bss_1D8;
HU3D_PARMANID lbl_1_bss_158[64];
s32 lbl_1_bss_154;
s16 lbl_1_bss_150[2];
HUMC_CONTEXT_CALLBACK lbl_1_bss_148[2];
OMOBJMAN *lbl_1_bss_140;
OMOBJ *lbl_1_bss_13C;
OMOBJ *lbl_1_bss_138;
OMOBJ *lbl_1_bss_128[4];
OMOBJ *lbl_1_bss_124;
M719_SE lbl_1_bss_24[8];
s32 lbl_1_bss_20;
s32 lbl_1_bss_1C;
s32 lbl_1_bss_18;
HUWINID lbl_1_bss_14;
float lbl_1_bss_10;
s32 lbl_1_bss_C;
s32 lbl_1_bss_8;
s32 lbl_1_bss_4;
s32 lbl_1_bss_0;

void fn_1_A0(void)
{
    float stkX;
    float stkY;
    float subStkX = HuPadSubStkXf[0];
    float subStkY = HuPadSubStkYf[0];

    stkX = ((HuPadBtn[0] & PAD_BUTTON_RIGHT) != 0) - ((HuPadBtn[0] & PAD_BUTTON_LEFT) != 0);
    stkY = ((HuPadBtn[0] & PAD_BUTTON_UP) != 0) - ((HuPadBtn[0] & PAD_BUTTON_DOWN) != 0);

    Center.x += 25.0 * stkX * cos(M_PI * CRot.y / 180.0);
    Center.y += 25.0 * stkY;
    Center.z += 25.0 * -stkX * sin(M_PI * CRot.y / 180.0);
    CZoom += 25.0 * (-((HuPadBtn[0] & PAD_BUTTON_X) != 0) + ((HuPadBtn[0] & PAD_BUTTON_Y) != 0));
    CRot.x += -subStkY;
    CRot.y += subStkX;
}

void fn_1_384(s32 no)
{
    CZoom = lbl_1_data_EC[no].zoom;
    Center.x = lbl_1_data_EC[no].center.x;
    Center.y = lbl_1_data_EC[no].center.y;
    Center.z = lbl_1_data_EC[no].center.z;
    CRot.x = lbl_1_data_EC[no].rot.x;
    CRot.y = lbl_1_data_EC[no].rot.y;
    CRot.z = lbl_1_data_EC[no].rot.z;
}

void fn_1_468(s32 no, s16 time)
{
    omCameraViewMove(&lbl_1_data_EC[no], 60, time);
}

void fn_1_4AC(void)
{
}

void fn_1_4B0(OMOBJ *obj)
{
    s32 i;
    s32 seNo;

    for (i = 0; i < 8; i++) {
        s32 seIds[8] = { 0x589, 0x58A, 0x58B, 0x58C, 0x58D, 0x58E, 0x58F, 0x590 };

        if (lbl_1_bss_24[i].num > 3) {
            lbl_1_bss_24[i].num = 3;
        }
        if (lbl_1_bss_24[i].num > 0) {
            if (seIds[i] != -1) {
                seNo = HuAudFXPlay(seIds[i]);
                lbl_1_bss_24[i].seNo = seNo;
                HuAudFXPanning(seNo, 64.0f + 63.0f * (0.25f * (lbl_1_bss_24[i].pan[lbl_1_bss_24[i].num - 1] / 440.0f)) + 0.5);
            }
            lbl_1_bss_24[i].num--;
        }
    }
}

void fn_1_678(s32 no, s32 on)
{
    if (on) {
        MgScoreBoxDispSet(((M719_PLAYER *)lbl_1_bss_128[no]->data)->scoreBox, TRUE);
        MgScoreDispOn(((M719_PLAYER *)lbl_1_bss_128[no]->data)->score);
    }
    else {
        MgScoreBoxDispSet(((M719_PLAYER *)lbl_1_bss_128[no]->data)->scoreBox, FALSE);
        MgScoreDispOff(((M719_PLAYER *)lbl_1_bss_128[no]->data)->score);
    }
}

void fn_1_73C(void)
{
    M719_PLAYER *player = lbl_1_bss_128[0]->data;

    while (TRUE) {
        HuPrcVSleep();
        player->scoreOfs *= 1.0 - sin(M_PI / 2 * ((float)lbl_1_bss_8 / (float)lbl_1_data_1B0));
        MgScoreBoxPosSet(player->scoreBox, player->boxX + player->scoreOfs, player->boxY);
        MgScorePosSet(player->score, player->scoreX + player->scoreOfs, player->scoreY);
        lbl_1_bss_8++;
        if (lbl_1_bss_8 == lbl_1_data_1B0) {
            lbl_1_bss_8 = 0;
            HuPrcEnd();
        }
    }
}

void fn_1_87C(void)
{
    M719_PLAYER *player = lbl_1_bss_128[1]->data;

    while (TRUE) {
        HuPrcVSleep();
        player->scoreOfs *= 1.0 - sin(M_PI / 2 * ((float)lbl_1_data_1B4 / (float)lbl_1_data_1B8));
        MgScoreBoxPosSet(player->scoreBox, player->boxX + player->scoreOfs, player->boxY);
        MgScorePosSet(player->score, player->scoreX + player->scoreOfs, player->scoreY);
        lbl_1_data_1B4++;
        if (lbl_1_data_1B4 == lbl_1_data_1B8) {
            lbl_1_data_1B4 = -2;
            HuPrcEnd();
        }
    }
}

void fn_1_9BC(void)
{
    M719_PLAYER *player = lbl_1_bss_128[2]->data;

    while (TRUE) {
        HuPrcVSleep();
        player->scoreOfs *= 1.0 - sin(M_PI / 2 * ((float)lbl_1_data_1BC / (float)lbl_1_data_1C0));
        MgScoreBoxPosSet(player->scoreBox, player->boxX + player->scoreOfs, player->boxY);
        MgScorePosSet(player->score, player->scoreX + player->scoreOfs, player->scoreY);
        lbl_1_data_1BC++;
        if (lbl_1_data_1BC == lbl_1_data_1C0) {
            lbl_1_data_1BC = -4;
            HuPrcEnd();
        }
    }
}

void fn_1_AFC(void)
{
    M719_PLAYER *player = lbl_1_bss_128[3]->data;

    while (TRUE) {
        HuPrcVSleep();
        player->scoreOfs *= 1.0 - sin(M_PI / 2 * ((float)lbl_1_data_1C4 / (float)lbl_1_data_1C8));
        MgScoreBoxPosSet(player->scoreBox, player->boxX + player->scoreOfs, player->boxY);
        MgScorePosSet(player->score, player->scoreX + player->scoreOfs, player->scoreY);
        lbl_1_data_1C4++;
        if (lbl_1_data_1C4 == lbl_1_data_1C8) {
            lbl_1_data_1C4 = -6;
            HuPrcEnd();
        }
    }
}

void fn_1_C3C(s32 no, s32 on)
{
    M719_PLAYER *player = lbl_1_bss_128[no]->data;

    if (on) {
        MgScoreBoxDispSet(((M719_PLAYER *)lbl_1_bss_128[no]->data)->scoreBox, TRUE);
        MgScoreDispOn(((M719_PLAYER *)lbl_1_bss_128[no]->data)->score);
        player->scoreOfs = -150.0f;
        MgScoreBoxPosSet(player->scoreBox, player->boxX + player->scoreOfs, player->boxY);
        MgScorePosSet(player->score, player->scoreX + player->scoreOfs, player->scoreY);
        switch (no) {
            case 0:
                HuPrcChildCreate(fn_1_73C, 15, 0x4000, 0, (HUPROCESS *)lbl_1_bss_140);
                break;
            case 1:
                HuPrcChildCreate(fn_1_87C, 15, 0x4000, 0, (HUPROCESS *)lbl_1_bss_140);
                break;
            case 2:
                HuPrcChildCreate(fn_1_9BC, 15, 0x4000, 0, (HUPROCESS *)lbl_1_bss_140);
                break;
            case 3:
                HuPrcChildCreate(fn_1_AFC, 15, 0x4000, 0, (HUPROCESS *)lbl_1_bss_140);
                break;
        }
    }
    else {
        MgScoreBoxDispSet(((M719_PLAYER *)lbl_1_bss_128[no]->data)->scoreBox, FALSE);
        MgScoreDispOff(((M719_PLAYER *)lbl_1_bss_128[no]->data)->score);
    }
}

void fn_1_E24(s32 on)
{
    M719_PLAYER *player;
    M719_PLAYER *player2;
    M719_PLAYER *player3;
    M719_PLAYER *player4;

    if (on) {
        player = lbl_1_bss_128[0]->data;
        MgScoreBoxDispSet(((M719_PLAYER *)lbl_1_bss_128[0]->data)->scoreBox, TRUE);
        MgScoreDispOn(((M719_PLAYER *)lbl_1_bss_128[0]->data)->score);
        player->scoreOfs = -150.0f;
        MgScoreBoxPosSet(player->scoreBox, player->boxX + player->scoreOfs, player->boxY);
        MgScorePosSet(player->score, player->scoreX + player->scoreOfs, player->scoreY);
        HuPrcChildCreate(fn_1_73C, 15, 0x4000, 0, (HUPROCESS *)lbl_1_bss_140);
        player2 = lbl_1_bss_128[1]->data;
        MgScoreBoxDispSet(((M719_PLAYER *)lbl_1_bss_128[1]->data)->scoreBox, TRUE);
        MgScoreDispOn(((M719_PLAYER *)lbl_1_bss_128[1]->data)->score);
        player2->scoreOfs = -150.0f;
        MgScoreBoxPosSet(player2->scoreBox, player2->boxX + player2->scoreOfs, player2->boxY);
        MgScorePosSet(player2->score, player2->scoreX + player2->scoreOfs, player2->scoreY);
        HuPrcChildCreate(fn_1_87C, 15, 0x4000, 0, (HUPROCESS *)lbl_1_bss_140);
        player3 = lbl_1_bss_128[2]->data;
        MgScoreBoxDispSet(((M719_PLAYER *)lbl_1_bss_128[2]->data)->scoreBox, TRUE);
        MgScoreDispOn(((M719_PLAYER *)lbl_1_bss_128[2]->data)->score);
        player3->scoreOfs = -150.0f;
        MgScoreBoxPosSet(player3->scoreBox, player3->boxX + player3->scoreOfs, player3->boxY);
        MgScorePosSet(player3->score, player3->scoreX + player3->scoreOfs, player3->scoreY);
        HuPrcChildCreate(fn_1_9BC, 15, 0x4000, 0, (HUPROCESS *)lbl_1_bss_140);
        player4 = lbl_1_bss_128[3]->data;
        MgScoreBoxDispSet(((M719_PLAYER *)lbl_1_bss_128[3]->data)->scoreBox, TRUE);
        MgScoreDispOn(((M719_PLAYER *)lbl_1_bss_128[3]->data)->score);
        player4->scoreOfs = -150.0f;
        MgScoreBoxPosSet(player4->scoreBox, player4->boxX + player4->scoreOfs, player4->boxY);
        MgScorePosSet(player4->score, player4->scoreX + player4->scoreOfs, player4->scoreY);
        HuPrcChildCreate(fn_1_AFC, 15, 0x4000, 0, (HUPROCESS *)lbl_1_bss_140);
    }
    else {
        MgScoreBoxDispSet(((M719_PLAYER *)lbl_1_bss_128[0]->data)->scoreBox, FALSE);
        MgScoreDispOff(((M719_PLAYER *)lbl_1_bss_128[0]->data)->score);
        MgScoreBoxDispSet(((M719_PLAYER *)lbl_1_bss_128[1]->data)->scoreBox, FALSE);
        MgScoreDispOff(((M719_PLAYER *)lbl_1_bss_128[1]->data)->score);
        MgScoreBoxDispSet(((M719_PLAYER *)lbl_1_bss_128[2]->data)->scoreBox, FALSE);
        MgScoreDispOff(((M719_PLAYER *)lbl_1_bss_128[2]->data)->score);
        MgScoreBoxDispSet(((M719_PLAYER *)lbl_1_bss_128[3]->data)->scoreBox, FALSE);
        MgScoreDispOff(((M719_PLAYER *)lbl_1_bss_128[3]->data)->score);
    }
}

void fn_1_11E4(OMOBJ *obj)
{
    M719_GAME *game = obj->data;
    float winW;
    float winH;
    float winX;
    float winY;

    CZoom = lbl_1_data_EC[0].zoom;
    Center.x = lbl_1_data_EC[0].center.x;
    Center.y = lbl_1_data_EC[0].center.y;
    Center.z = lbl_1_data_EC[0].center.z;
    CRot.x = lbl_1_data_EC[0].rot.x;
    CRot.y = lbl_1_data_EC[0].rot.y;
    CRot.z = lbl_1_data_EC[0].rot.z;
    lbl_1_bss_18 = 0;
    lbl_1_bss_20 = 0;
    game->unk0 = game->unk2 = 0;
    game->state = 0;
    winW = 544.0f;
    winH = 94.0f;
    winX = (576.0f - winW) / 2.0f;
    winY = (480.0f - winH) / 2.0f;
    lbl_1_bss_14 = HuWinExCreateFrame(winX, 346.0f, winW, winH, -1, 1);
    HuWinAttrSet(lbl_1_bss_14, 0x4000);
    HuWinDispOff(lbl_1_bss_14);
    obj->objFunc = fn_1_13F0;
}

void fn_1_13F0(OMOBJ *obj)
{
    M719_GAME *game = obj->data;
    M719_VEHICLE *vehicle = lbl_1_bss_20C->data;
    s32 i;
    M719_PLAYER *players[4];

    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_128[i]->data;
    }
    switch (lbl_1_bss_1C) {
        case 2:
            if (lbl_1_bss_0 == 0) {
                MgSeqModeChangeOff();
                if (lbl_1_bss_24[7].num < 3) {
                    lbl_1_bss_24[7].pan[lbl_1_bss_24[7].num] = 0.0f;
                    lbl_1_bss_24[7].vol[lbl_1_bss_24[7].num] = 0.0f;
                    lbl_1_bss_24[7].num++;
                }
                for (i = 0; i < 4; i++) {
                    fn_1_36F0(players[i], 1);
                }
                HuPrcChildCreate(fn_1_7D9C, 15, 0x4000, 0, (HUPROCESS *)lbl_1_bss_140);
            }
            else if (lbl_1_bss_0 == 60) {
                omCameraViewMove(&lbl_1_data_EC[1], 120, 3);
            }
            else if (lbl_1_bss_0 == 180) {
                for (i = 0; i < 4; i++) {
                    Hu3DMotionAttrSet(players[i]->motId[2], 1);
                    if (players[i]->curMot != players[i]->motId[2]) {
                        CharMotionShiftSet(players[i]->charNo, players[i]->motId[2], 0.0f, 4.0f, 0x40000001);
                        players[i]->curMot = players[i]->motId[2];
                    }
                }
                HuAudBGMPlay(0x6B);
            }
            else if (lbl_1_bss_0 == 270) {
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            }
            else if (lbl_1_bss_0 == 330) {
                if (lbl_1_bss_24[7].seNo != -1) {
                    HuAudFXStop(lbl_1_bss_24[7].seNo);
                }
                CZoom = lbl_1_data_EC[2].zoom;
                Center.x = lbl_1_data_EC[2].center.x;
                Center.y = lbl_1_data_EC[2].center.y;
                Center.z = lbl_1_data_EC[2].center.z;
                CRot.x = lbl_1_data_EC[2].rot.x;
                CRot.y = lbl_1_data_EC[2].rot.y;
                CRot.z = lbl_1_data_EC[2].rot.z;
                WipeCreate(WIPE_MODE_IN, 5, 60);
                fn_1_96E0(vehicle);
                fn_1_9A1C(vehicle);
                fn_1_AAEC();
                for (i = 0; i < 4; i++) {
                    if (players[i]->no == 0) {
                        fn_1_36F0(players[i], 3);
                    }
                    else {
                        fn_1_36F0(players[i], 2);
                    }
                }
                obj->objFunc = fn_1_1828;
            }
            break;
    }
}

void fn_1_1828(OMOBJ *obj)
{
    M719_GAME *game = obj->data;
    M719_VEHICLE *vehicle = lbl_1_bss_20C->data;
    s32 i;
    M719_PLAYER *player;
    float t;
    float halfW;
    M719_PLAYER *players[4];

    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_128[i]->data;
    }
    lbl_1_bss_1C = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    switch (lbl_1_bss_1C) {
        case 2:
            if (!WipeCheckEnd()) {
                MgSeqModeChangeOn();
            }
            break;
        case 4:
            break;
        case 5:
            player = players[lbl_1_bss_20];
            switch (game->state) {
                case 0:
                    if (!WipeCheckEnd() || omSysExitReq) {
                        if (player->unkDC != 3) {
                            fn_1_36F0(player, 3);
                        }
                        else {
                            if (player->unk92 == 0) {
                            if (lbl_1_bss_24[0].num < 3) {
                                lbl_1_bss_24[0].pan[lbl_1_bss_24[0].num] = player->pos.x;
                                lbl_1_bss_24[0].vol[lbl_1_bss_24[0].num] = player->pos.z;
                                lbl_1_bss_24[0].num++;
                            }
                            }
                            if (player->unk92 > player->unk94) {
                                if (player->type == 0) {
                                    HuWinDispOn(lbl_1_bss_14);
                                    HuWinMesSet(lbl_1_bss_14, 0x2B0000);
                                    HuWinInsertMesSet(lbl_1_bss_14, lbl_1_data_1CC[player->charNo], 0);
                                    fn_1_71F0(player, 0);
                                }
                                game->state = 1;
                            }
                            else {
                                t = (float)player->unk92 / (float)player->unk94;
                                player->pos.z = 1150.0f;
                                player->pos.z -= 1000.0 * sin(M_PI / 2 * t);
                                Hu3DModelPosSetV(player->unk10, &player->pos);
                                Hu3DModelPosSetV(player->model, &player->pos);
                                player->unk64 = 10.0 * cos(M_PI / 2 * t);
                                player->unk92++;
                            }
                        }
                    }
                    break;
                case 1:
                    if (player->type != 0) {
                        game->unk0 = 0;
                        game->unk2 = 210;
                        game->state = 2;
                    }
                    else if (lbl_1_bss_154 & PAD_BUTTON_A) {
                        HuWinDispOff(lbl_1_bss_14);
                        HuMCSelWinKill();
                        game->unk0 = 0;
                        game->unk2 = 210;
                        game->state = 2;
                    }
                    break;
                case 2:
                    if (game->unk0 > game->unk2) {
                        game->unk0 = game->unk2 = 0;
                        fn_1_71F0(player, 1);
                        fn_1_932C(1);
                        fn_1_E24(1);
                        game->state = 3;
                    }
                    else if (game->unk0 == 0) {
                        Hu3DModelAttrReset(vehicle->model2, HU3D_MOTATTR_PAUSE);
                        game->unk0++;
                    }
                    else {
                        if (game->unk0 == 60) {
                            if (lbl_1_bss_24[2].num < 3) {
                                lbl_1_bss_24[2].pan[lbl_1_bss_24[2].num] = 0.0f;
                                lbl_1_bss_24[2].vol[lbl_1_bss_24[2].num] = 0.0f;
                                lbl_1_bss_24[2].num++;
                            }
                        }
                        if (game->unk0 == 120) {
                            if (lbl_1_bss_24[2].num < 3) {
                                lbl_1_bss_24[2].pan[lbl_1_bss_24[2].num] = 0.0f;
                                lbl_1_bss_24[2].vol[lbl_1_bss_24[2].num] = 0.0f;
                                lbl_1_bss_24[2].num++;
                            }
                        }
                        if (game->unk0 == 180) {
                            if (lbl_1_bss_24[0].seNo != -1) {
                                HuAudFXStop(lbl_1_bss_24[0].seNo);
                            }
                            if (lbl_1_bss_24[3].num < 3) {
                                lbl_1_bss_24[3].pan[lbl_1_bss_24[3].num] = 0.0f;
                                lbl_1_bss_24[3].vol[lbl_1_bss_24[3].num] = 0.0f;
                                lbl_1_bss_24[3].num++;
                            }
                            if (lbl_1_bss_24[1].num < 3) {
                                lbl_1_bss_24[1].pan[lbl_1_bss_24[1].num] = player->pos.x;
                                lbl_1_bss_24[1].vol[lbl_1_bss_24[1].num] = player->pos.z;
                                lbl_1_bss_24[1].num++;
                            }
                        }
                        game->unk0++;
                    }
                    break;
                case 3:
                    player->unkDC = 4;
                    HuAudFXPanning(lbl_1_bss_24[1].seNo, 0.5 + (64.0f + 63.0f * (0.25f * (player->pos.x / 440.0f))));
                    if (player->type != 0) {
                        lbl_1_bss_154 = fn_1_55F0(player, lbl_1_bss_280);
                    }
                    switch (lbl_1_bss_154) {
                        case 3:
                            if (player->unk74 != 0 && player->unk78 != 3) {
                                player->unk78 = 2;
                                if (lbl_1_bss_24[6].num < 3) {
                                    lbl_1_bss_24[6].pan[lbl_1_bss_24[6].num] = player->pos.x;
                                    lbl_1_bss_24[6].vol[lbl_1_bss_24[6].num] = player->pos.z;
                                    lbl_1_bss_24[6].num++;
                                }
                            }
                            break;
                        case 2:
                            if (player->unk4C == 2) {
                                player->unk4C = 0;
                                player->unk48 = 0;
                                player->unk4A = 15;
                            }
                            if (player->unk60 == 0) {
                                if (player->unk50 == 3) {
                                    player->unk60 = 4;
                                    player->unk5C = 0;
                                    player->unk5E = 45;
                                }
                                else {
                                    player->unk60 = 2;
                                    player->unk5C = 0;
                                    player->unk5E = 45;
                                }
                            }
                            break;
                        case 1:
                            if (player->unk4C == 2) {
                                player->unk4C = 1;
                                player->unk48 = 0;
                                player->unk4A = 15;
                            }
                            if (player->unk60 == 0) {
                                if (player->unk50 == 0) {
                                    player->unk60 = 3;
                                    player->unk5C = 0;
                                    player->unk5E = 45;
                                }
                                else {
                                    player->unk60 = 1;
                                    player->unk5C = 0;
                                    player->unk5E = 45;
                                }
                            }
                            break;
                    }
                    halfW = (lbl_1_data_790[1] - lbl_1_data_790[0]) / 2.0f;
                    for (i = 0; i < 19; i++) {
                        player->unk90 &= ~1;
                        if (lbl_1_data_640[i].z > player->pos.z) {
                            continue;
                        }
                        if (fabs(lbl_1_data_640[i].x - player->pos.x) > halfW) {
                            continue;
                        }
                        if (player->pos.z - 150.0 - 30.494087096407146 - (30.0 + lbl_1_data_640[i].z) < 0.001f) {
                            player->unk90 |= 1;
                            if (lbl_1_bss_234[i] == 0) {
                                player->unk70 += 90.0f;
                                lbl_1_bss_234[i] = 1;
                                if (lbl_1_bss_24[4].num < 3) {
                                    lbl_1_bss_24[4].pan[lbl_1_bss_24[4].num] = lbl_1_data_640[i].x;
                                    lbl_1_bss_24[4].vol[lbl_1_bss_24[4].num] = lbl_1_data_640[i].z;
                                    lbl_1_bss_24[4].num++;
                                }
                            }
                            if (player->unk70 > 420.0f) {
                                player->unk70 = 420.0f;
                            }
                            break;
                        }
                    }
                    if (player->unk78 != 2) {
                        for (i = 0; i < 9; i++) {
                            player->unk90 &= ~2;
                            if (lbl_1_data_724[i].z > player->pos.z) {
                                continue;
                            }
                            if (fabs(lbl_1_data_724[i].x - player->pos.x) > halfW) {
                                continue;
                            }
                            if (player->pos.z - 150.0 - 30.494087096407146 - (50.0 + lbl_1_data_724[i].z) < 0.001f) {
                                player->unk90 |= 2;
                                player->unk78 = 1;
                                if (lbl_1_bss_210[i] == 0) {
                                    lbl_1_bss_210[i] = 1;
                                    if (lbl_1_bss_24[5].num < 3) {
                                        lbl_1_bss_24[5].pan[lbl_1_bss_24[5].num] = lbl_1_data_724[i].x;
                                        lbl_1_bss_24[5].vol[lbl_1_bss_24[5].num] = lbl_1_data_724[i].z;
                                        lbl_1_bss_24[5].num++;
                                    }
                                }
                                break;
                            }
                        }
                    }
                    if (player->unk70 <= 0.0f) {
                        player->unk70 = 0.0f;
                        player->unk78 = 3;
                    }
                    else {
                        player->unk70 -= 1.0f;
                    }
                    if (player->unk98 >= 200.0) {
                        game->state = 5;
                        player->unk92 = 0;
                        player->unk94 = 120;
                        player->unkDC = 5;
                        if (lbl_1_bss_24[7].num < 3) {
                            lbl_1_bss_24[7].pan[lbl_1_bss_24[7].num] = 0.0f;
                            lbl_1_bss_24[7].vol[lbl_1_bss_24[7].num] = 0.0f;
                            lbl_1_bss_24[7].num++;
                        }
                        if (lbl_1_bss_24[1].seNo != -1) {
                            HuAudFXStop(lbl_1_bss_24[1].seNo);
                        }
                    }
                    else if (0.0 == player->unk70 && 0.0 == player->unk64) {
                        game->state = 4;
                        player->unk92 = 0;
                        player->unk94 = 60;
                        player->unkDC = 5;
                        if (lbl_1_bss_24[1].seNo != -1) {
                            HuAudFXStop(lbl_1_bss_24[1].seNo);
                        }
                    }
                    break;
                case 4:
                    if (player->unk92 > player->unk94) {
                        game->unk0 = 0;
                        game->unk2 = 0;
                        game->state = 6;
                    }
                    else {
                        player->unk92++;
                    }
                    break;
                case 5:
                    if (player->unk92 > player->unk94) {
                        game->unk0 = 0;
                        game->unk2 = 0;
                        game->state = 6;
                        player->unk64 = 0.0f;
                    }
                    else {
                        if (player->unk92 == 0) {
                            fn_1_932C(0);
                            fn_1_5414(player, 0);
                            vehicle->unk24 = 0.0f;
                        }
                        player->pos.z -= 0.016666668f * (100.0f * player->unk64);
                        if (300.0 + player->pos.z < -20000.0) {
                            player->unk64 *= 0.95;
                        }
                        Hu3DModelPosSetV(player->unk10, &player->pos);
                        Hu3DModelPosSetV(player->model, &player->pos);
                        Hu3DModelRotSetV(player->unk10, &player->rot);
                        Hu3DModelRotSet(player->model, player->rot.x, 180.0 + player->rot.y, player->rot.z);
                        player->unk92++;
                    }
                    break;
                case 6:
                    fn_1_7300();
                    if (lbl_1_bss_20 < 3) {
                        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
                        game->state = 7;
                    }
                    else {
                        game->state = 8;
                    }
                    break;
                case 7:
                    if (!WipeCheckEnd()) {
                            CZoom = lbl_1_data_EC[2].zoom;
                            Center.x = lbl_1_data_EC[2].center.x;
                            Center.y = lbl_1_data_EC[2].center.y;
                            Center.z = lbl_1_data_EC[2].center.z;
                            CRot.x = lbl_1_data_EC[2].rot.x;
                            CRot.y = lbl_1_data_EC[2].rot.y;
                            CRot.z = lbl_1_data_EC[2].rot.z;
                        lbl_1_bss_200.z = 0.0f;
                        lbl_1_bss_1E8.z = -800.0f;
                        fn_1_8FB4();
                        Hu3DMotionTimeSet(vehicle->model2, 0.0f);
                        Hu3DModelAttrSet(vehicle->model2, HU3D_MOTATTR_PAUSE);
                        fn_1_E24(0);
                        fn_1_9444(0);
                        fn_1_90AC();
                        fn_1_36F0(player, 6);
                        if (lbl_1_bss_24[7].seNo != -1) {
                            HuAudFXStop(lbl_1_bss_24[7].seNo);
                        }
                        lbl_1_bss_20++;
                        WipeCreate(WIPE_MODE_IN, 5, 60);
                        fn_1_96E0(vehicle);
                        fn_1_9A1C(vehicle);
                        fn_1_AAEC();
                        fn_1_5414(player, 0);
                        lbl_1_bss_154 = 0;
                        game->state = 0;
                    }
                    break;
                case 8:
                    MgSeqModeNext();
                    break;
            }
            break;
        case 6:
            if (lbl_1_bss_0 == 0) {
                fn_1_7300();
            }
            obj->objFunc = (OMOBJ_FUNC)fn_1_2AAC;
            break;
    }
}

void fn_1_2AAC(void)
{
    M719_VEHICLE *vehicle;
    s32 i;
    s32 j;
    float maxScore;
    M719_PLAYER *players[4];

    lbl_1_bss_1C = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    vehicle = lbl_1_bss_20C->data;
    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_128[i]->data;
    }
    if (lbl_1_bss_1C >= 7) {
        for (i = 0; i < 4; i++) {
            HuPadBtn[players[i]->padNo] &= ~PAD_BUTTON_A;
            HuPadBtnDown[players[i]->padNo] &= ~PAD_BUTTON_A;
        }
    }
    if (lbl_1_bss_1C == 7) {
        if (lbl_1_bss_0 == 0) {
            WipeCreate(2, 0, 60);
        }
        if (lbl_1_bss_0 == 60) {
            maxScore = -1.0f;
            for (i = 0; i < 4; i++) {
                if (maxScore < players[i]->unk98) {
                    maxScore = players[i]->unk98;
                }
            }
            for (i = 0; i < 4; i++) {
                if (maxScore == players[i]->unk98) {
                    lbl_1_bss_18++;
                    lbl_1_data_178[i] = 1;
                }
            }
            if (lbl_1_bss_24[7].seNo != -1) {
                HuAudFXStop(lbl_1_bss_24[7].seNo);
            }
            switch (lbl_1_bss_18) {
                case 1:
                    for (i = 0; i < 4; i++) {
                        if (lbl_1_data_178[i]) {
                            players[i]->pos.x = 0.0f;
                            players[i]->pos.y = 0.0f;
                            players[i]->pos.z = -19400.0f;
                        }
                        else {
                            players[i]->pos.x = i * 100;
                            players[i]->pos.y = 0.0f;
                            players[i]->pos.z = 1150.0f;
                            Hu3DModelAttrSet(players[i]->unk10, HU3D_ATTR_DISPOFF);
                        }
                    }
                    break;
                case 2:
                    for (i = 0, j = 0; i < 4; i++) {
                        if (lbl_1_data_178[i]) {
                            players[i]->pos.x = -150.0 + j * 300;
                            players[i]->pos.y = 0.0f;
                            players[i]->pos.z = -19400.0f;
                            j++;
                        }
                        else {
                            players[i]->pos.x = i * 100;
                            players[i]->pos.y = 0.0f;
                            players[i]->pos.z = 1150.0f;
                            Hu3DModelAttrSet(players[i]->unk10, HU3D_ATTR_DISPOFF);
                        }
                    }
                    break;
                case 3:
                    for (i = 0, j = 0; i < 4; i++) {
                        if (lbl_1_data_178[i]) {
                            players[i]->pos.x = j * 300 - 300;
                            players[i]->pos.y = 0.0f;
                            players[i]->pos.z = -19400.0f;
                            j++;
                        }
                        else {
                            players[i]->pos.x = i * 100;
                            players[i]->pos.y = 0.0f;
                            players[i]->pos.z = 1150.0f;
                            Hu3DModelAttrSet(players[i]->unk10, HU3D_ATTR_DISPOFF);
                        }
                    }
                    break;
                case 4:
                    for (i = 0; i < 4; i++) {
                        players[i]->pos.x = -450.0 + players[i]->no * 300;
                        players[i]->pos.y = 0.0f;
                        players[i]->pos.z = -19400.0f;
                    }
                    break;
            }
            for (i = 0; i < 4; i++) {
                float x;
                float z;

                Hu3DModelPosSetV(players[i]->unk10, &players[i]->pos);
                fn_1_36F0(players[i], 7);
                x = players[i]->pos.x;
                z = players[i]->pos.z;
                CharModelVoicePanSet(players[i]->charNo, 0.5 + (64.0f + 63.0f * (0.25f * (x / 400.0f))));
                Hu3DModelAttrReset(players[i]->model, HU3D_ATTR_DISPOFF);
                Hu3DModelPosSet(players[i]->model, players[i]->pos.x, players[i]->pos.y, players[i]->pos.z - 200.0);
                Hu3DModelRotSet(players[i]->model, 0.0f, 135.0f, 0.0f);
                fn_1_5414(players[i], 0);
                fn_1_9444(0);
                MgScoreBoxDispSet(players[i]->scoreBox, FALSE);
                MgScoreDispOff(players[i]->score);
            }
            CZoom = lbl_1_data_EC[4].zoom;
            Center.x = lbl_1_data_EC[4].center.x;
            Center.y = lbl_1_data_EC[4].center.y;
            Center.z = lbl_1_data_EC[4].center.z;
            CRot.x = lbl_1_data_EC[4].rot.x;
            CRot.y = lbl_1_data_EC[4].rot.y;
            CRot.z = lbl_1_data_EC[4].rot.z;
            lbl_1_bss_200.z = -19400.0f;
            lbl_1_bss_1E8.z = -19700.0f;
            fn_1_8FB4();
            for (i = 0; i < 19; i++) {
                Hu3DModelAttrSet(vehicle->mdlA[i], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(vehicle->mdlB[i], HU3D_ATTR_DISPOFF);
            }
            for (i = 0; i < 9; i++) {
                Hu3DModelAttrSet(vehicle->mdlC[i], HU3D_ATTR_DISPOFF);
            }
        }
        else if (lbl_1_bss_0 == 120) {
            WipeCreate(1, 5, 60);
            Hu3DModelAttrReset(vehicle->unk10, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(vehicle->unk10, HU3D_MOTATTR_PAUSE);
        }
        else if (lbl_1_bss_0 == 180) {
            MgSeqModeNext();
            MgSeqWinSet(lbl_1_data_178[0] ? players[0]->charNo : -1, lbl_1_data_178[1] ? players[1]->charNo : -1,
                lbl_1_data_178[2] ? players[2]->charNo : -1, lbl_1_data_178[3] ? players[3]->charNo : -1);
            for (i = 0; i < 4; i++) {
                CharMotionShiftSet(players[i]->charNo, players[i]->motId[lbl_1_data_178[i] ? 1 : 0], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                if (lbl_1_data_178[i]) {
                    s32 playerNo = players[i]->no;

                    if (!_CheckFlag(0x10010)) {
                        GwPlayer[playerNo].unk32 = 10;
                    }
                }
            }
            if (lbl_1_bss_24[7].num < 3) {
                lbl_1_bss_24[7].pan[lbl_1_bss_24[7].num] = 0.0f;
                lbl_1_bss_24[7].vol[lbl_1_bss_24[7].num] = 0.0f;
                lbl_1_bss_24[7].num++;
            }
        }
    }
}

void fn_1_36F0(M719_PLAYER *player, s32 mode)
{
    switch (mode) {
        case 1:
            if (player->unkDC == 1) {
                break;
            }
            player->unkDC = 1;
            player->pos.x = -450.0 + player->no * 300;
            player->pos.y = 0.0f;
            player->pos.z = 0.0f;
            Hu3DModelPosSetV(player->model, &player->pos);
            Hu3DModelPosSet(player->unk10, player->pos.x, player->pos.y, 200.0 + player->pos.z);
            player->unk28.x = player->unk28.y = player->unk28.z = 0.0f;
            player->rot.x = player->rot.z = 0.0f;
            player->rot.y = -45.0f;
            Hu3DModelRotSet(player->model, player->rot.x, 180.0 + player->rot.y, player->rot.z);
            Hu3DModelAttrSet(player->unk10, 0x40000001);
            if (player->curMot != player->motId[0]) {
                CharMotionSet(player->charNo, player->motId[0]);
                player->curMot = player->motId[0];
            }
            break;
        case 2:
            if (player->unkDC == 2) {
                break;
            }
            player->unkDC = 2;
            player->unk28.x = player->unk28.y = player->unk28.z = 0.0f;
            player->pos.x = lbl_1_data_790[1];
            player->pos.z = 1150.0f;
            Hu3DModelPosSetV(player->unk10, &player->pos);
            Hu3DModelPosSetV(player->model, &player->pos);
            Hu3DModelAttrSet(player->unk10, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(player->model, HU3D_ATTR_DISPOFF);
            break;
        case 3:
            if (player->unkDC == 3) {
                break;
            }
            player->unkDC = 3;
            player->unk50 = 1;
            player->pos.x = lbl_1_data_790[player->unk50];
            player->pos.y = 0.0f;
            player->pos.z = 1150.0f;
            Hu3DModelPosSetV(player->unk10, &player->pos);
            Hu3DModelPosSetV(player->model, &player->pos);
            player->unk28.x = player->unk28.y = player->unk28.z = 0.0f;
            player->rot.x = player->rot.z = 0.0f;
            player->rot.y = 180.0f;
            Hu3DModelRotSetV(player->unk10, &player->rot);
            Hu3DModelRotSet(player->model, player->rot.x, 180.0 + player->rot.y, player->rot.z);
            Hu3DModelAttrReset(player->unk10, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(player->model, HU3D_ATTR_DISPOFF);
            Hu3DModelShadowReset(player->unk10);
            if (player->curMot != player->motId[3]) {
                CharMotionSet(player->charNo, player->motId[3]);
                player->curMot = player->motId[3];
            }
            Hu3DMotionTimeSet(player->unk10, Hu3DMotionMaxTimeGet(player->unk10) / 2.0 - 1.0);
            Hu3DModelAttrSet(player->unk10, 0x40000002);
            player->unk92 = 0;
            player->unk94 = 60;
            break;
        case 4:
            if (player->unkDC == 4) {
                break;
            }
            player->unkDC = 4;
            break;
        case 6:
            if (player->unkDC == 6) {
                break;
            }
            player->unkDC = 6;
            player->unk28.x = player->unk28.y = player->unk28.z = 0.0f;
            player->pos.x = lbl_1_data_790[1];
            player->pos.z = 1150.0f;
            Hu3DModelPosSetV(player->unk10, &player->pos);
            Hu3DModelPosSetV(player->model, &player->pos);
            Hu3DModelAttrSet(player->unk10, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(player->model, HU3D_ATTR_DISPOFF);
            break;
        case 7:
            if (player->unkDC == 7) {
                break;
            }
            player->unkDC = 7;
            Hu3DModelAttrReset(player->unk10, HU3D_ATTR_DISPOFF);
            Hu3DModelShadowSet(player->unk10);
            player->rot.x = player->rot.y = player->rot.z = 0.0f;
            Hu3DModelRotSetV(player->unk10, &player->rot);
            Hu3DModelAttrSet(player->unk10, 0x40000001);
            CharMotionSet(player->charNo, player->motId[0]);
            player->curMot = player->motId[0];
            break;
    }
}

void fn_1_3BC0(M719_PLAYER *player)
{
    float time1;
    float time0;
    float time5;
    float time4;
    float time6;
    float time7;
    float t1;
    float t0;
    float t5;
    float t4;
    float t6;
    float t7;

    switch (player->unk4C) {
        case 2:
            Hu3DMotionTimeSet(player->model, 9.0f);
            break;
        case 1:
            if (player->unk48 > player->unk4A) {
                lbl_1_bss_154 = 0;
                player->unk48 = 0;
                player->unk4A = 0;
                player->unk4C = 3;
            }
            else {
                t1 = (float)player->unk48 / (float)player->unk4A;
                time1 = (1.0 + t1) / 2.0 * Hu3DMotionMaxTimeGet(player->unk10);
                Hu3DMotionTimeSet(player->unk10, time1);
                time1 = (1.0 + t1) / 2.0 * Hu3DMotionMaxTimeGet(player->model);
                Hu3DMotionTimeSet(player->model, time1);
                player->unk48++;
            }
            break;
        case 0:
            if (player->unk48 > player->unk4A) {
                lbl_1_bss_154 = 0;
                player->unk48 = 0;
                player->unk4A = 0;
                player->unk4C = 3;
            }
            else {
                t0 = -1.0 * (float)player->unk48 / (float)player->unk4A;
                time0 = (1.0 + t0) / 2.0 * Hu3DMotionMaxTimeGet(player->unk10);
                Hu3DMotionTimeSet(player->unk10, time0);
                time0 = (1.0 + t0) / 2.0 * Hu3DMotionMaxTimeGet(player->model);
                Hu3DMotionTimeSet(player->model, time0);
                player->unk48++;
            }
            break;
        case 3:
            if (player->unk48 > player->unk4A) {
                player->unk48 = 0;
                player->unk4A = 15;
                if (Hu3DMotionTimeGet(player->model) < 10.0) {
                    player->unk4C = 4;
                }
                else {
                    player->unk4C = 5;
                }
            }
            else {
                player->unk48++;
            }
            break;
        case 5:
            if (player->unk48 > player->unk4A) {
                player->unk48 = 0;
                player->unk4A = 15;
                player->unk4C = 6;
            }
            else {
                t5 = (float)player->unk48 / (float)player->unk4A;
                time5 = (1.0 - t5) * Hu3DMotionMaxTimeGet(player->unk10);
                Hu3DMotionTimeSet(player->unk10, time5);
                time5 = (1.0 - t5) * Hu3DMotionMaxTimeGet(player->model);
                Hu3DMotionTimeSet(player->model, time5);
                player->unk48++;
            }
            break;
        case 4:
            if (player->unk48 > player->unk4A) {
                player->unk48 = 0;
                player->unk4A = 15;
                player->unk4C = 7;
            }
            else {
                t4 = (float)player->unk48 / (float)player->unk4A;
                time4 = t4 * Hu3DMotionMaxTimeGet(player->unk10);
                Hu3DMotionTimeSet(player->unk10, time4);
                time4 = t4 * Hu3DMotionMaxTimeGet(player->model);
                Hu3DMotionTimeSet(player->model, time4);
                player->unk48++;
            }
            break;
        case 6:
            if (player->unk48 > player->unk4A) {
                player->unk48 = 0;
                player->unk4A = 0;
                player->unk4C = 2;
            }
            else {
                t6 = -1.0 * (1.0 - (float)player->unk48 / (float)player->unk4A);
                time6 = (1.0 + t6) / 2.0 * Hu3DMotionMaxTimeGet(player->unk10);
                Hu3DMotionTimeSet(player->unk10, time6);
                time6 = (1.0 + t6) / 2.0 * Hu3DMotionMaxTimeGet(player->model);
                Hu3DMotionTimeSet(player->model, time6);
                player->unk48++;
            }
            break;
        case 7:
            if (player->unk48 > player->unk4A) {
                player->unk48 = 0;
                player->unk4A = 0;
                player->unk4C = 2;
            }
            else {
                t7 = 1.0 - (float)player->unk48 / (float)player->unk4A;
                time7 = (1.0 + t7) / 2.0 * Hu3DMotionMaxTimeGet(player->unk10);
                Hu3DMotionTimeSet(player->unk10, time7);
                time7 = (1.0 + t7) / 2.0 * Hu3DMotionMaxTimeGet(player->model);
                Hu3DMotionTimeSet(player->model, time7);
                player->unk48++;
            }
            break;
    }
}

void fn_1_4394(M719_PLAYER *player)
{
    float t1;
    float t2;
    float a1;
    float a2;
    float a3;
    float a4;
    float d1;
    float d2;
    float t3;
    float amp3;
    float t4;
    float amp4;

    switch (player->unk60) {
        case 0:
            break;
        case 1:
            if (player->unk5C > player->unk5E) {
                player->unk5C = 0;
                player->unk5E = 0;
                player->unk60 = 0;
            }
            else {
                t1 = (float)player->unk5C / (float)player->unk5E;
                a1 = M_PI / 2 + M_PI * t1;
                if (player->unk5C == 0) {
                    lbl_1_bss_10 = 0.0f;
                    lbl_1_bss_C = player->unk50;
                }
                d1 = lbl_1_data_790[lbl_1_bss_C] - lbl_1_data_790[lbl_1_bss_C - 1];
                if (lbl_1_bss_10 < 0.5 && t1 >= 0.5) {
                    player->unk50--;
                }
                player->pos.x = lbl_1_data_790[lbl_1_bss_C - 1] + d1 * (1.0 + sin(a1)) / 2.0;
                player->rot.y = 180.0 + -20.0 * cos(a1);
                player->unk5C++;
                lbl_1_bss_10 = t1;
            }
            break;
        case 2:
            if (player->unk5C > player->unk5E) {
                player->unk5C = 0;
                player->unk5E = 0;
                player->unk60 = 0;
            }
            else {
                t2 = (float)player->unk5C / (float)player->unk5E;
                a2 = M_PI * t2 - M_PI / 2;
                if (player->unk5C == 0) {
                    lbl_1_bss_10 = 0.0f;
                    lbl_1_bss_C = player->unk50;
                }
                d2 = lbl_1_data_790[lbl_1_bss_C + 1] - lbl_1_data_790[lbl_1_bss_C];
                if (lbl_1_bss_10 < 0.5 && t2 >= 0.5) {
                    player->unk50++;
                }
                player->pos.x = lbl_1_data_790[lbl_1_bss_C] + d2 * (1.0 + sin(a2)) / 2.0;
                player->rot.y = 180.0 + -20.0 * cos(a2);
                player->unk5C++;
                lbl_1_bss_10 = t2;
            }
            break;
        case 3:
            if (player->unk5C > player->unk5E) {
                player->unk50 = 0;
                player->unk5C = 0;
                player->unk5E = 0;
                player->unk60 = 0;
            }
            else {
                t3 = (float)player->unk5C / (float)player->unk5E;
                a3 = M_PI / 2 + 2.0 * M_PI * t3;
                amp3 = 62.5f;
                player->pos.x = lbl_1_data_790[0] + amp3 * (sin(a3) - 1.0) / 2.0;
                player->rot.y = 180.0 + -10.0 * cos(a3);
                player->unk5C++;
            }
            break;
        case 4:
            if (player->unk5C > player->unk5E) {
                player->unk50 = 3;
                player->unk5C = 0;
                player->unk5E = 0;
                player->unk60 = 0;
            }
            else {
                t4 = (float)player->unk5C / (float)player->unk5E;
                a4 = 2.0 * M_PI * t4 - M_PI / 2;
                amp4 = 62.5f;
                player->pos.x = lbl_1_data_790[3] + amp4 * (1.0 + sin(a4)) / 2.0;
                player->rot.y = 180.0 + -10.0 * cos(a4);
                player->unk5C++;
            }
            break;
    }
}

void fn_1_4B44(M719_PLAYER *player)
{
    float rotY;

    switch (player->unk78) {
        case 0:
            player->unk68 = 10.0f;
            break;
        case 1:
            if (player->unk90 & 2) {
                player->unk6C = 0;
                player->unk6E = 240;
                player->unk68 = 6.0f;
                player->unk90 &= ~2;
            }
            else if (player->unk6C == player->unk6E) {
                player->unk78 = 0;
                player->unk6C = player->unk6E = 0;
            }
            else {
                player->unk6C++;
            }
            break;
        case 2:
            if (player->unk74) {
                player->unk6C = 0;
                player->unk6E = 180;
                player->unk68 = 16.0f;
                fn_1_5414(player, TRUE);
                fn_1_94F4();
                player->unk74 = 0;
            }
            else if (player->unk6C == player->unk6E) {
                player->unk78 = 0;
                player->unk6C = player->unk6E = 0;
                fn_1_5414(player, FALSE);
            }
            else {
                Mtx mtx;
                HuVecF rot;
                HuVecF ofsL = { -33.0f, 12.5f, 105.5f };
                HuVecF ofsR = { 33.0f, 12.5f, 105.5f };

                Hu3DModelRotGet(player->model, &rot);
                rotY = rot.y;
                if (rotY >= 360.0) {
                    rotY -= 360.0;
                }
                else if (rotY <= -360.0f) {
                    rotY += 360.0;
                }
                PSMTXRotRad(mtx, 'y', 0.017453292f * rotY);
                PSMTXMultVecSR(mtx, &ofsL, &ofsL);
                PSMTXMultVecSR(mtx, &ofsR, &ofsR);
                fn_1_76F0(player->unk8C, player->pos.x + ofsL.x, player->pos.y + ofsL.y, player->pos.z + ofsL.z);
                fn_1_76F0(player->unk8E, player->pos.x + ofsR.x, player->pos.y + ofsR.y, player->pos.z + ofsR.z);
                player->unk6C++;
            }
            break;
        case 3:
            player->unk68 = 0.0f;
            fn_1_5414(player, FALSE);
            if (player->unk70 > 0.0) {
                player->unk78 = 0;
            }
            break;
    }
    switch (player->unk78) {
        case 0:
            if (player->unk64 < 0.0) {
                player->unk64 = 0.0f;
            }
            else if (player->unk64 < player->unk68) {
                player->unk64 += player->unk68 / 90.0;
            }
            else {
                player->unk64 -= player->unk68 / 90.0;
            }
            break;
        case 1:
            if (player->unk64 < 0.0) {
                player->unk64 = 0.0f;
            }
            else if (player->unk64 < player->unk68) {
                player->unk64 += player->unk68 / 90.0;
            }
            else {
                player->unk64 = player->unk68;
            }
            break;
        case 2:
            if (player->unk64 < 0.0) {
                player->unk64 = 0.0f;
            }
            else if (player->unk64 < player->unk68) {
                player->unk64 = player->unk68;
            }
            else {
                player->unk64 = player->unk68;
            }
            break;
        case 3:
            player->unk64 -= 0.16666666666666666;
            if (player->unk64 < 0.0) {
                player->unk64 = 0.0f;
            }
            break;
    }
}

void fn_1_5008(HSF_OBJECT *obj, HSF_TRANSFORM *transform, Mtx *prev, Mtx *curr)
{
    M719_PLAYER *player = lbl_1_bss_128[lbl_1_bss_20]->data;
    Mtx mtx;

    if (omPauseChk() + omUPauseFlag == 0) {
        transform->rot.x = player->wheelRotL - (100.0 * (0.5322222222222222 * player->unk64)) / 60.0;
        if (transform->rot.x <= -360.0) {
            transform->rot.x += 360.0;
        }
    }
    PSMTXScale(mtx, transform->scale.x, transform->scale.y, transform->scale.z);
    mtxRotCat(mtx, transform->rot.x, transform->rot.y, transform->rot.z);
    mtxTransCat(mtx, transform->pos.x, transform->pos.y, transform->pos.z);
    PSMTXConcat(*prev, mtx, *curr);
    player->wheelRotL = transform->rot.x;
}

void fn_1_5154(HSF_OBJECT *obj, HSF_TRANSFORM *transform, Mtx *prev, Mtx *curr)
{
    M719_PLAYER *player = lbl_1_bss_128[lbl_1_bss_20]->data;
    Mtx mtx;

    if (omPauseChk() + omUPauseFlag == 0 && lbl_1_bss_1C < 6) {
        transform->rot.x = player->wheelRotR - (100.0 * (0.5322222222222222 * player->unk64)) / 60.0;
        if (transform->rot.x <= -360.0) {
            transform->rot.x += 360.0;
        }
    }
    PSMTXScale(mtx, transform->scale.x, transform->scale.y, transform->scale.z);
    mtxRotCat(mtx, transform->rot.x, transform->rot.y, transform->rot.z);
    mtxTransCat(mtx, transform->pos.x, transform->pos.y, transform->pos.z);
    PSMTXConcat(*prev, mtx, *curr);
    player->wheelRotR = transform->rot.x;
}

void fn_1_52B4(HSF_OBJECT *obj, HSF_TRANSFORM *transform, Mtx *prev, Mtx *curr)
{
    M719_PLAYER *player = lbl_1_bss_128[lbl_1_bss_20]->data;
    Mtx mtx;

    if (omPauseChk() + omUPauseFlag == 0 && lbl_1_bss_1C < 6) {
        transform->rot.x = player->wheelRotRear - (100.0 * (0.5933333333333333 * player->unk64)) / 60.0;
        if (transform->rot.x <= -360.0) {
            transform->rot.x += 360.0;
        }
    }
    PSMTXScale(mtx, transform->scale.x, transform->scale.y, transform->scale.z);
    mtxRotCat(mtx, transform->rot.x, transform->rot.y, transform->rot.z);
    mtxTransCat(mtx, transform->pos.x, transform->pos.y, transform->pos.z);
    PSMTXConcat(*prev, mtx, *curr);
    player->wheelRotRear = transform->rot.x;
}

void fn_1_5414(M719_PLAYER *player, s32 on)
{
    float rotY;

    if (on) {
        Mtx mtx;
        HuVecF rot;
        HuVecF ofsL = { -33.0f, 12.5f, 105.5f };
        HuVecF ofsR = { 33.0f, 12.5f, 105.5f };

        Hu3DModelRotGet(player->model, &rot);
        rotY = rot.y;
        if (rotY >= 360.0) {
            rotY -= 360.0;
        }
        else if (rotY <= -360.0f) {
            rotY += 360.0;
        }
        PSMTXRotRad(mtx, 'y', 0.017453292f * rotY);
        PSMTXMultVecSR(mtx, &ofsL, &ofsL);
        PSMTXMultVecSR(mtx, &ofsR, &ofsR);
        fn_1_76F0(player->unk8C, player->pos.x + ofsL.x, player->pos.y + ofsL.y, player->pos.z + ofsL.z);
        fn_1_76F0(player->unk8E, player->pos.x + ofsR.x, player->pos.y + ofsR.y, player->pos.z + ofsR.z);
        Hu3DModelAttrReset(player->unk88, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(player->unk8A, HU3D_ATTR_DISPOFF);
        fn_1_769C(player->unk8C);
        fn_1_769C(player->unk8E);
    }
    else {
        Hu3DModelAttrSet(player->unk88, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(player->unk8A, HU3D_ATTR_DISPOFF);
        fn_1_7778(player->unk8C);
        fn_1_7778(player->unk8E);
    }
}

s32 fn_1_55F0(M719_PLAYER *player, s32 (*tbl)[4])
{
    M719_NODE *node;
    s32 lane;
    s32 row;
    s32 result;
    float max;

    result = 0;
    if (player->unkC0 >= player->unkC2) {
        row = player->unk54 + 1;
        if (row >= 39) {
            node = player->unkC8;
            node->child[1]->val = 0.0f;
            node->child[0]->val = 0.0f;
            node->child[2]->val = 0.0f;
        }
        else {
            node = player->unkC8;
            lane = player->unk50;
            node->child[1]->val = (lane >= 0 && lane <= 3) ? (double)lbl_1_bss_280[row][lane] : 0.0;
            node->child[0]->val = (lane <= 0) ? 0.0 : (double)lbl_1_bss_280[row][lane - 1];
            node->child[2]->val = (lane >= 3) ? 0.0 : (double)lbl_1_bss_280[row][lane + 1];
        }
        row = player->unk54 + 2;
        if (row >= 39) {
            node = player->unkC8->child[0];
            node->child[1]->val = node->child[0]->val = node->child[2]->val = 0.0f;
            node = player->unkC8->child[1];
            node->child[1]->val = node->child[0]->val = node->child[2]->val = 0.0f;
            node = player->unkC8->child[2];
            node->child[1]->val = node->child[0]->val = node->child[2]->val = 0.0f;
        }
        else {
            node = player->unkC8->child[0];
            lane = player->unk50 - 1;
            node->child[1]->val = (lane >= 0 && lane <= 3) ? (double)lbl_1_bss_280[row][lane] : 0.0;
            node->child[0]->val = (lane <= 0) ? 0.0 : (double)lbl_1_bss_280[row][lane - 1];
            node->child[2]->val = (lane >= 3) ? 0.0 : (double)lbl_1_bss_280[row][lane + 1];
            node = player->unkC8->child[1];
            lane = player->unk50;
            node->child[1]->val = (lane >= 0 && lane <= 3) ? (double)lbl_1_bss_280[row][lane] : 0.0;
            node->child[0]->val = (lane <= 0) ? 0.0 : (double)lbl_1_bss_280[row][lane - 1];
            node->child[2]->val = (lane >= 3) ? 0.0 : (double)lbl_1_bss_280[row][lane + 1];
            node = player->unkC8->child[2];
            lane = player->unk50 + 1;
            node->child[1]->val = (lane >= 0 && lane <= 3) ? (double)lbl_1_bss_280[row][lane] : 0.0;
            node->child[0]->val = (lane <= 0) ? 0.0 : (double)lbl_1_bss_280[row][lane - 1];
            node->child[2]->val = (lane >= 3) ? 0.0 : (double)lbl_1_bss_280[row][lane + 1];
        }
        if ((player->comDif == 0 && player->unk98 >= 80.0) || (player->comDif == 1 && player->unk98 >= 100.0)
            || (player->comDif == 2 && player->unk98 >= 155.0)) {
            M719_NODE *node2;

            node2 = player->unkC8;
            node2->child[1]->val *= -1.0;
            node2->child[0]->val *= -1.0;
            node2->child[2]->val *= -1.0;
            node2 = player->unkC8->child[0];
            node2->child[1]->val *= -1.0;
            node2->child[0]->val *= -1.0;
            node2->child[2]->val *= -1.0;
            node2 = player->unkC8->child[1];
            node2->child[1]->val *= -1.0;
            node2->child[0]->val *= -1.0;
            node2->child[2]->val *= -1.0;
            node2 = player->unkC8->child[2];
            node2->child[1]->val *= -1.0;
            node2->child[0]->val *= -1.0;
            node2->child[2]->val *= -1.0;
        }
        player->unkD0 = player->unkC8->child[0]->val + player->unkCC * (player->unkC8->child[0]->child[2]->val + (player->unkC8->child[0]->child[0]->val + player->unkC8->child[0]->child[1]->val));
        player->unkD4 = player->unkC8->child[1]->val + player->unkCC * (player->unkC8->child[1]->child[2]->val + (player->unkC8->child[1]->child[0]->val + player->unkC8->child[1]->child[1]->val));
        player->unkD8 = player->unkC8->child[2]->val + player->unkCC * (player->unkC8->child[2]->child[2]->val + (player->unkC8->child[2]->child[0]->val + player->unkC8->child[2]->child[1]->val));
        max = (player->unkD4 > ((player->unkD0 > player->unkD8) ? player->unkD0 : player->unkD8))
            ? player->unkD4
            : ((player->unkD0 > player->unkD8) ? player->unkD0 : player->unkD8);
        if (max == player->unkD4) {
            result = 0;
        }
        else if (max == player->unkD0) {
            result = 1;
        }
        else if (max == player->unkD8) {
            result = 2;
        }
        if (player->unk74 != 0 && player->unk78 == 1
            && (player->comDif == 3 || (player->comDif == 2 && player->unk98 <= 107.0))) {
            result = 3;
        }
        player->unkC0 = 0;
        switch (player->comDif) {
            case 0:
                player->unkC2 = 90;
                break;
            case 1:
                player->unkC2 = 45;
                break;
            case 2:
                player->unkC2 = 15;
                break;
            case 3:
                player->unkC2 = 0;
                break;
        }
    }
    else {
        player->unkC0++;
    }
    return result;
}

void fn_1_6204(OMOBJ *obj)
{
    M719_PLAYER *player;
    s32 i;
    M719_PLAYER *first;
    M719_PLAYER *first2;
    float boxY;
    float scoreY;
    s32 fileTbl[4] = { DATA_MAKE_NUM(0x61, 0), DATA_MAKE_NUM(0x61, 1), DATA_MAKE_NUM(0x61, 2), DATA_MAKE_NUM(0x61, 3) };

    player = obj->data;
    player->unk10 = CharModelCreate(player->charNo, 8);
    Hu3DModelLayerSet(player->unk10, 1);
    Hu3DModelShadowSet(player->unk10);
    player->motId = HuMemDirectMallocNum(HEAP_HEAP, 8, HU_MEMNUM_OVL);
    for (i = 0; i < 4; i++) {
        player->motId[i] = CharMotionCreate(player->charNo, ((s32(*)[4])lbl_1_data_4)[player->charNo][i]);
    }
    CharMotionSet(player->charNo, player->motId[0]);
    player->curMot = player->motId[0];
    player->model = Hu3DModelCreate(HuDataSelHeapReadNum(fileTbl[player->no], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(player->model, HU3D_MOTATTR_PAUSE);
    Hu3DMotionTimeSet(player->model, 9.0f);
    player->unk4C = 2;
    player->unk60 = 0;
    player->unk54 = player->unk58 = 0;
    Hu3DObjHiliteMapSet(player->model, "wheel_fl", fn_1_5008);
    Hu3DObjHiliteMapSet(player->model, "wheel_fr", fn_1_5154);
    Hu3DObjHiliteMapSet(player->model, "rear_wheel", fn_1_52B4);
    player->unk64 = 0.0f;
    player->unk68 = 10.0f;
    player->unk6C = player->unk6E = 0;
    player->unk78 = 0;
    player->wheelRotL = player->wheelRotR = player->wheelRotRear = 0.0f;
    player->unk70 = 420.0f;
    player->unk74 = 1;
    if (player->no == 0) {
        player->unk88 = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x61, 0xD), HU_MEMNUM_OVL, HEAP_MODEL));
        player->unk8A = Hu3DModelLink(player->unk88);
    }
    else {
        first = lbl_1_bss_128[0]->data;
        player->unk88 = first->unk88;
        player->unk8A = first->unk8A;
    }
    Hu3DModelHookSet(player->model, "fx_itemhook2", player->unk88);
    Hu3DModelHookSet(player->model, "fx_itemhook1", player->unk8A);
    Hu3DModelAttrSet(player->unk88, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(player->unk8A, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(player->unk88, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(player->unk8A, HU3D_ATTR_DISPOFF);
    if (player->no == 0) {
        player->unk8C = fn_1_74EC();
        player->unk8E = fn_1_74EC();
    }
    else {
        first2 = lbl_1_bss_128[0]->data;
        player->unk8C = first2->unk8C;
        player->unk8E = first2->unk8E;
    }
    player->unkDC = 0;
    fn_1_36F0(player, 1);
    player->unk90 = 0;
    if (player->type != 0) {
        player->unkC4 = 0;
        player->unkCC = 0.33333334f;
        player->unkD0 = player->unkD4 = player->unkD8 = 0.0f;
        player->unkC8 = player->unkC8;
        player->unkC8 = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M719_NODE), HU_MEMNUM_OVL);
        player->unkC8->child[0] = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M719_NODE), HU_MEMNUM_OVL);
        player->unkC8->child[1] = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M719_NODE), HU_MEMNUM_OVL);
        player->unkC8->child[2] = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M719_NODE), HU_MEMNUM_OVL);
        player->unkC8->child[0] = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M719_NODE), HU_MEMNUM_OVL);
        player->unkC8->child[0]->child[0] = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M719_NODE), HU_MEMNUM_OVL);
        player->unkC8->child[0]->child[1] = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M719_NODE), HU_MEMNUM_OVL);
        player->unkC8->child[0]->child[2] = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M719_NODE), HU_MEMNUM_OVL);
        player->unkC8->child[1] = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M719_NODE), HU_MEMNUM_OVL);
        player->unkC8->child[1]->child[0] = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M719_NODE), HU_MEMNUM_OVL);
        player->unkC8->child[1]->child[1] = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M719_NODE), HU_MEMNUM_OVL);
        player->unkC8->child[1]->child[2] = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M719_NODE), HU_MEMNUM_OVL);
        player->unkC8->child[2] = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M719_NODE), HU_MEMNUM_OVL);
        player->unkC8->child[2]->child[0] = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M719_NODE), HU_MEMNUM_OVL);
        player->unkC8->child[2]->child[1] = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M719_NODE), HU_MEMNUM_OVL);
        player->unkC8->child[2]->child[2] = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M719_NODE), HU_MEMNUM_OVL);
        player->unkC0 = 0;
        player->unkC2 = 0;
        switch (player->comDif) {
            case 0:
            case 1:
            case 2:
            case 3:
                break;
        }
    }
    player->unk98 = 0.0f;
    boxY = lbl_1_data_CC[player->no][1];
    scoreY = lbl_1_data_CC[player->no][1];
    player->scoreBox = MgScoreBoxCreateChar(164, 48, player->charNo);
    player->boxX = 98.0f;
    player->boxY = boxY;
    MgScoreBoxPosSet(player->scoreBox, 98.0f, boxY);
    MgScoreBoxCharColorSet(player->scoreBox, player->grpNo);
    MgScoreBoxTPLvlSet(player->scoreBox, 1.0f);
    MgScoreBoxDispSet(player->scoreBox, FALSE);
    player->score = MgScoreCreate(DATA_MAKE_NUM(0xBA, 0x19), DATA_MAKE_NUM(0xBA, 0x1E), FALSE);
    MgScoreDigitNumSet(player->score, 5);
    player->scoreX = 64.0f;
    player->scoreY = scoreY;
    MgScorePosSet(player->score, 64.0f, scoreY);
    MgScoreSpeedSet(player->score, 2);
    MgScoreColorSet(player->score, 255, 216, 21);
    MgScoreValueSet(player->score, player->unk98);
    MgScoreDispOff(player->score);
    obj->objFunc = fn_1_689C;
}

void fn_1_689C(OMOBJ *obj)
{
    M719_GAME *game = obj->data;

    lbl_1_bss_1C = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    obj->objFunc = fn_1_68F8;
}

void fn_1_68F8(OMOBJ *obj)
{
    M719_PLAYER *player = obj->data;
    s32 i;
    float z;

    lbl_1_bss_1C = MgSeqModeGet();
    Hu3DModelPosGet(player->unk10, &player->pos);
    Hu3DModelRotGet(player->unk10, &player->rot);
    switch (lbl_1_bss_1C) {
        case 3:
            break;
        case 5:
        case 6:
            if (player->unkDC == 4) {
                fn_1_3BC0(player);
                fn_1_4394(player);
                fn_1_4B44(player);
                player->pos.z -= 0.016666668f * (100.0f * player->unk64);
                player->unk98 = (player->pos.z - 150.0 < -20000.0) ? 200.0 : (-1.0 * (player->pos.z - 150.0)) / 100.0;
                player->unk98 = floor(100.0 * (0.005 + player->unk98)) / 100.0;
                MgScoreValueSet(player->score, player->unk98);
                player->unk58 = player->unk54;
                for (i = 0; i < 39; i++) {
                    z = 100.0f * (-(i + 1) * 5);
                    if (fabs(z - player->pos.z) < 250.0) {
                        player->unk54 = i;
                        break;
                    }
                    if (player->pos.z < -19500.0f) {
                        player->unk54 = 38;
                        break;
                    }
                }
                Hu3DModelPosSetV(player->unk10, &player->pos);
                Hu3DModelPosSetV(player->model, &player->pos);
                Hu3DModelRotSetV(player->unk10, &player->rot);
                Hu3DModelRotSet(player->model, player->rot.x, 180.0 + player->rot.y, player->rot.z);
            }
            else if (player->unkDC == 5) {
                fn_1_3BC0(player);
                fn_1_4394(player);
            }
        case 4:
            return;
        case 7:
            obj->objFunc = NULL;
    }
}

void fn_1_6C14(void)
{
}

void ObjectSetup(void)
{
    M719_PLAYER *player;
    OMOBJ *obj;
    s32 i;
    s16 lightId;

    lbl_1_bss_140 = omInitObjMan(20, 0x4000);
    omGameSysInit(lbl_1_bss_140);
    lbl_1_bss_13C = omAddObjEx(lbl_1_bss_140, 101, 0, 0, -1, fn_1_11E4);
    lbl_1_bss_13C->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M719_GAME), HU_MEMNUM_OVL);
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_128[i] = omAddObjEx(lbl_1_bss_140, 100, 0, 0, -1, fn_1_6204);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M719_PLAYER), HU_MEMNUM_OVL);
        player = obj->data;
        player->no = i;
        obj->work[0] = i;
        player->charNo = GwPlayerConf[player->no].charNo;
        player->grpNo = GwPlayerConf[player->no].grpNo;
        player->padNo = GwPlayerConf[player->no].padNo;
        player->type = GwPlayerConf[player->no].type;
        player->comDif = GwPlayerConf[player->no].comDif;
    }
    fn_1_AA7C();
    fn_1_77CC();
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 20.0f, 20.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(HU3D_CAM0, 0, 0, 640, 480);
    lbl_1_bss_138 = omAddObjEx(lbl_1_bss_140, 0x7FDA, 0, 0, -1, omOutView);
    lbl_1_bss_124 = omAddObjEx(lbl_1_bss_140, 104, 0, 0, -1, fn_1_4B0);
    {
        HuVecF lightPos = { 0.0f, 300.0f, 500.0f };
        HuVecF lightDir = { 0.0f, -1.0f, -1.0f };
        GXColor lightCol = { 255, 255, 255, 255 };

        lightId = Hu3DGLightCreateV(&lightPos, &lightDir, &lightCol);
        Hu3DGLightStaticSet(lightId, 1);
        Hu3DGLightInfinitytSet(lightId);
    }
    fn_1_70FC();
    frandom(OSGetTime() & 0xFFFFFFFF);
    MgSeqCreate(&lbl_1_data_188);
}

void fn_1_6FA4(s16 mode, s16 frameNo)
{
    MgSeqModeNext();
}

void fn_1_6FC4(s16 mode, s16 frameNo)
{
}

void fn_1_6FC8(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        lbl_1_data_0 = HuAudBGMPlay(0x49);
    }
}

void fn_1_7008(s16 mode, s16 frameNo)
{
}

void fn_1_700C(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        HuAudSStreamFadeOut(lbl_1_data_0, 1000);
    }
}

void fn_1_704C(s16 mode, s16 frameNo)
{
}

void fn_1_7050(s16 mode, s16 frameNo)
{
}

void fn_1_7054(s16 mode, s16 frameNo)
{
    if (frameNo == 0 && lbl_1_bss_24[7].seNo != -1) {
        HuAudFXStop(lbl_1_bss_24[7].seNo);
    }
    if (frameNo >= 60) {
        MgSeqModeNext();
    }
}

void fn_1_70BC(s16 mode, s16 frameNo)
{
    fn_1_71A0();
    MgSeqModeNext();
    HuAudAllStop();
    Hu3DModelAllKill();
    Hu3DLightAllKill();
    omOvlReturnEx(1, 1);
}

void fn_1_70F8(void)
{
}

s32 lbl_1_data_298[2][2] = { { 0x2D0029, 1 }, { 0x2D0005, 3 } };

void fn_1_70FC(void)
{
    HuMCInit(GWLanguageGet());
    HuMCConfThresholdSet(100);
    lbl_1_bss_150[0] = HuMCContextCreate("/mic/ctx/mg_yes");
    lbl_1_bss_150[1] = HuMCContextCreate("/mic/ctx/m719_words");
    lbl_1_bss_148[0] = fn_1_7434;
    lbl_1_bss_148[1] = fn_1_7328;
    HuMCThreadPriSet(17);
}

void fn_1_71A0(void)
{
    HuMCSessionClose();
    HuMCSelWinKill();
    HuMCResponseGet();
    HuMCListenerKill();
    HuMCContextKill(lbl_1_bss_150[0]);
    HuMCContextKill(lbl_1_bss_150[1]);
    HuMCClose();
}

void fn_1_71F0(M719_PLAYER *player, s32 type)
{
    HuMCListenerKill();
    switch (type) {
        case 0:
            HuMCSelWinCreate(-10001.0f, -10003.0f);
            break;
        case 1:
            HuMCSelWinCreate(-10000.0f, -10003.0f);
            break;
    }
    HuMCSessionSet(player->padNo);
    if (player->type == 0) {
        HuMCListenerCreate(lbl_1_bss_150[type], lbl_1_bss_148[type], player->padNo);
        HuMCSelWinItemSet(lbl_1_data_298[type][0], lbl_1_data_298[type][1], player->padNo);
    }
}

void fn_1_7300(void)
{
    HuMCSelWinKill();
    HuMCResponseGet();
    HuMCListenerKill();
}

void fn_1_7328(HUMC_RESPONSE *resp)
{
    if (((M719_PLAYER *)lbl_1_bss_128[lbl_1_bss_20]->data)->type != 0) {
        lbl_1_bss_154 = 0;
        return;
    }
    if (resp->result != 0 || resp->nbrWords == 0) {
        lbl_1_bss_154 = 0;
        return;
    }
    if (resp->conf < 3000) {
        lbl_1_bss_154 = 0;
        return;
    }
    switch (resp->itemP[0]) {
        case 0:
            lbl_1_bss_154 = 2;
            break;
        case 1:
            lbl_1_bss_154 = 1;
            break;
        case 2:
            lbl_1_bss_154 = 3;
            break;
        default:
            lbl_1_bss_154 = 0;
            break;
    }
}

void fn_1_7434(HUMC_RESPONSE *resp)
{
    if (((M719_PLAYER *)lbl_1_bss_128[lbl_1_bss_20]->data)->type != 0) {
        lbl_1_bss_154 = 0;
        return;
    }
    if (resp->result != 0 || resp->nbrWords == 0) {
        lbl_1_bss_154 = 0;
        return;
    }
    if (resp->conf < 3000) {
        lbl_1_bss_154 = 0;
        return;
    }
    switch (resp->itemP[0]) {
        case 0:
            lbl_1_bss_154 = 0x100;
            break;
    }
}
