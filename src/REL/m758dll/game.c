#include "REL/nomath.h"
#include "REL/m758dll.h"

M758_CAMPOS lbl_1_data_28[1] = {
    { { 0.0f, 2711.135f, 3017.465f }, { 0.0f, 112.414f, -0.014f } }
};

s32 lbl_1_data_40[6] = {
    0x00B00000, 0x00B00001, 0x00B0001F, 0x00AA0031, 0x00B00017, 0x00B00018
};

HU3D_PARMAN_PARAM lbl_1_data_58 = {
    25, 0, 1.0f, 45.0f, 0.0f,
    { 0.0f, -0.03f, 0.0f },
    2.0f, 0.5f, 35.0f, 0.99f,
    2,
    { { 255, 255, 255, 255 }, { 255, 255, 64, 255 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 255, 128, 128, 0 }, { 255, 64, 32, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }
};

void fn_1_1728(void);
void fn_1_1900(void);
void fn_1_1934(s32 no);
void fn_1_1CC8(void);
void fn_1_24DC(void);
int fn_1_272C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_7C88(s32 no);
void fn_1_938C(M758_COM *com, s32 stkX, s32 stkY, s32 btnDown, s32 btn);
s32 fn_1_93A0(s32 no);
s32 fn_1_63AC(M758_FISH *fish);
void fn_1_45D0(M758_FISH *fish);
void fn_1_564C(M758_FISH *fish);
void fn_1_6674(void);
void fn_1_653C(s32 cellNo, M758_FISH *fish);
int fn_1_70FC(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
s32 fn_1_9540(s32 seNo, s16 mdlId, s16 camNo, s32 seId);
s32 fn_1_9684(s32 seNo, s16 mdlId, s16 camNo, s32 seId);
void fn_1_2B1C(void);
void fn_1_3D30(void);
void fn_1_7490(void);
s32 fn_1_74FC(HU3D_MODELID *mdlP);
void fn_1_7C80(void);

static const GXColor lbl_1_rodata_60 = { 255, 255, 255, 0 };
static const float lbl_1_rodata_64[3] = { 0.8f, 0.8f, 0.8f };

void fn_1_3D8(void)
{
    fn_1_1728();
    fn_1_1900();
    fn_1_7490();
    fn_1_1CC8();
    fn_1_2B1C();
    MgActorExec();
    lbl_1_bss_4D8 = 0;
    lbl_1_bss_4D4 = 0;
    lbl_1_bss_4CC = 0;
    lbl_1_bss_4C8 = 0;
    lbl_1_bss_4D0 = 0;
    lbl_1_bss_C = -1;
}

BOOL fn_1_46C(void)
{
    s32 i;
    BOOL ret = FALSE;

    for (i = 0; i < 2; i++) {
        MgPlayerAttrReset(lbl_1_bss_1408[i].player, 1);
    }
    fn_1_24DC();
    fn_1_3D30();
    MgActorExec();
    lbl_1_bss_4D0++;
    return ret;
}

BOOL fn_1_4F8(void)
{
    s32 i;
    s32 k;
    s32 j;
    s32 count;
    BOOL ret;
    BOOL chk;

    ret = FALSE;
    lbl_1_bss_4D4++;
    for (i = 0; i < 2; i++) {
        MgPlayerAttrSet(lbl_1_bss_1408[i].player, 1);
        if (lbl_1_bss_4D4 == 140) {
            CharMotionShiftSet(lbl_1_bss_1408[i].charNo, lbl_1_bss_1408[i].motId[5], 0.0f, 8.0f, 0);
        }
        if (lbl_1_bss_4D4 > 140 && Hu3DMotionEndCheck(lbl_1_bss_1408[i].mdlId) && lbl_1_bss_1408[i].motF == 0) {
            CharMotionShiftSet(lbl_1_bss_1408[i].charNo, lbl_1_bss_1408[i].motId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            lbl_1_bss_1408[i].motF = 1;
        }
    }
    if (lbl_1_bss_4D4 == 100) {
        for (k = 0; k < 4; k++) {
            for (j = 0; j < 4; j++) {
                Hu3DModelAttrReset(lbl_1_bss_10[k][j], HU3D_MOTATTR_PAUSE);
                Hu3DMotionTimeSet(lbl_1_bss_10[k][j], 0.0f);
            }
        }
        HuAudFXPlay(0x6AB);
    }
    if (lbl_1_bss_4D4 >= 120) {
        count = 0;
        for (i = 0; i < lbl_1_bss_4F4; i++) {
            chk = MgActorVecChaseAlways(lbl_1_bss_4F8[i].actor, &lbl_1_bss_4F8[i].target, 6.6666665f, 10.0f);
            if (chk) {
                if (lbl_1_bss_4F8[i].moveF == 0) {
                    Hu3DMotionShiftSet(lbl_1_bss_4F8[i].mdlId, lbl_1_bss_4F8[i].motId[3], frandmod(17), 8.0f, HU3D_MOTATTR_LOOP);
                    lbl_1_bss_4F8[i].moveF = 1;
                    lbl_1_bss_4F8[i].rotSpeed = frandmod(2) ? 1 : -1;
                    if (lbl_1_bss_4F8[i].actor->pos.x >= 540.0f || lbl_1_bss_4F8[i].actor->pos.x <= -540.0f || lbl_1_bss_4F8[i].actor->pos.z >= 540.0f
                        || lbl_1_bss_4F8[i].actor->pos.z <= -540.0f) {
                        lbl_1_bss_4F8[i].rotSpeed = 0.0f;
                    }
                }
                else {
                    lbl_1_bss_4F8[i].rotY += lbl_1_bss_4F8[i].rotSpeed;
                    lbl_1_bss_4F8[i].actor->rotY = lbl_1_bss_4F8[i].rotY;
                }
                count++;
                lbl_1_bss_30[lbl_1_bss_4F8[i].cellNo].unk0 = 0;
            }
        }
    }
    if (count == lbl_1_bss_4F4) {
        lbl_1_bss_4D4 = 0;
        ret = TRUE;
    }
    MgActorExec();
    return ret;
}

void fn_1_A34(void)
{
    s32 i;

    if (lbl_1_bss_4D4 <= 118) {
        for (i = 0; i < lbl_1_bss_4F4; i++) {
            lbl_1_bss_4F8[i].rotY += lbl_1_bss_4F8[i].rotSpeed;
            lbl_1_bss_4F8[i].actor->rotY = lbl_1_bss_4F8[i].rotY;
            if (lbl_1_bss_4D4 == 118) {
                lbl_1_bss_4F8[i].rotSpeed = 1.0f;
                lbl_1_bss_4F8[i].unk50 = 5;
            }
        }
    }
    if (++lbl_1_bss_4D4 >= 119) {
        for (i = 0; i < 2; i++) {
            MgPlayerAttrReset(lbl_1_bss_1408[i].player, 1);
        }
        Hu3DModelPosSet(lbl_1_bss_4E0, 0.0f, 0.0f, 0.0f);
    }
    MgActorExec();
    if (lbl_1_bss_C == -1) {
        lbl_1_bss_C = HuAudBGMPlay(0x3A);
    }
}

void fn_1_BE8(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        MgPlayerAttrSet(lbl_1_bss_1408[i].player, 1);
        MgPlayerAttrSet(lbl_1_bss_1408[i].player, 2);
        lbl_1_bss_1398[i].unk4 = 0;
        lbl_1_bss_1408[i].motF = 0;
    }
    if (lbl_1_bss_4C8 == 0) {
        Hu3DModelPosSet(lbl_1_bss_4E0, 0.0f, 150.0f, 0.0f);
        Hu3DModelPosSet(lbl_1_bss_4DC, 0.0f, -500.0f, 0.0f);
    }
    lbl_1_bss_4C8 = 1;
    lbl_1_bss_4C4 = 0;
    lbl_1_bss_4B8 = 0.0f;
    lbl_1_bss_4D8 = 0;
    lbl_1_bss_4D4 = 0;
    if (lbl_1_bss_C != -1) {
        HuAudSStreamFadeOut(lbl_1_bss_C, 1000);
        lbl_1_bss_C = -1;
    }
    fn_1_24DC();
    fn_1_3D30();
    MgActorExec();
}

BOOL fn_1_DA0(void)
{
    float rot[2];
    s32 i;
    s32 doneNum;
    s32 groundNum;
    BOOL result;
    MGPLAYER *player;
    s32 playerNo;
    s32 playerNo2;
    float speed;

    result = FALSE;
    speed = 4.0f;
    doneNum = 0;
    if (lbl_1_bss_4D4 == 0) {
        while (TRUE) {
            groundNum = 0;
            fn_1_24DC();
            fn_1_3D30();
            for (i = 0; i < 2; i++) {
                player = lbl_1_bss_1408[i].player;
                if ((lbl_1_bss_1408[i].player->actor->colGroundAttr & 0x407F) && player->mode == MGPLAYER_MODE_WALK) {
                    groundNum++;
                }
            }
            if (groundNum == 2) {
                break;
            }
            MgActorExec();
            HuPrcVSleep();
        }
        for (i = 0; i < 2; i++) {
            if (lbl_1_bss_1408[i].player->actor->rotY > 180.0f) {
                lbl_1_bss_1408[i].player->actor->rotY -= 360.0f;
            }
            else if (lbl_1_bss_1408[i].player->actor->rotY < -180.0f) {
                lbl_1_bss_1408[i].player->actor->rotY += 360.0f;
            }
            rot[i] = lbl_1_bss_1408[i].player->actor->rotY;
            if (rot[i] <= 3.0f && rot[i] >= -3.0f) {
                lbl_1_bss_4BC[i] = 0.0f;
            }
            else if (rot[i] > 3.0f && rot[i] <= 180.0f) {
                lbl_1_bss_4BC[i] = -speed;
            }
            else {
                lbl_1_bss_4BC[i] = speed;
            }
            if (lbl_1_bss_4BC[i] <= -speed || lbl_1_bss_4BC[i] >= speed) {
                CharMotionShiftSet(lbl_1_bss_1408[i].charNo, lbl_1_bss_1408[i].motId[1], 0.0f, 8.0f, 0);
                lbl_1_bss_1408[i].motF = 1;
                lbl_1_bss_4D8++;
            }
        }
        lbl_1_bss_4D4 = 1;
    }
    else if (lbl_1_bss_4D4 == 1) {
        if (lbl_1_bss_4D8 != 0) {
            for (i = 0; i < 2; i++) {
                MgPlayerAttrSet(lbl_1_bss_1408[i].player, MGPLAYER_ATTR_COMSTK);
                lbl_1_bss_1408[i].player->actor->rotY += lbl_1_bss_4BC[i];
                if (lbl_1_bss_4BC[i] <= -speed) {
                    if (lbl_1_bss_1408[i].player->actor->rotY <= 0.0f) {
                        lbl_1_bss_1408[i].player->actor->rotY = 0.0f;
                        if (lbl_1_bss_1408[i].motF) {
                            CharMotionShiftSet(lbl_1_bss_1408[i].charNo, lbl_1_bss_1408[i].motId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                            lbl_1_bss_1408[i].motF = 0;
                        }
                    }
                }
                else if (lbl_1_bss_4BC[i] >= speed) {
                    if (lbl_1_bss_1408[i].player->actor->rotY >= 0.0f) {
                        lbl_1_bss_1408[i].player->actor->rotY = 0.0f;
                        if (lbl_1_bss_1408[i].motF) {
                            CharMotionShiftSet(lbl_1_bss_1408[i].charNo, lbl_1_bss_1408[i].motId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                            lbl_1_bss_1408[i].motF = 0;
                        }
                    }
                }
            }
        }
        for (i = 0; i < 2; i++) {
            if (lbl_1_bss_1408[i].motF == 0) {
                doneNum++;
            }
        }
        if (doneNum == 2) {
            lbl_1_bss_4D4 = 2;
        }
    }
    else if (lbl_1_bss_4C8 == 2) {
        lbl_1_bss_4D4 = 0;
        result = TRUE;
        if (lbl_1_bss_1408[0].score > lbl_1_bss_1408[1].score) {
            CharMotionShiftSet(lbl_1_bss_1408[0].charNo, lbl_1_bss_1408[0].motId[2], 0.0f, 8.0f, 0);
            CharMotionShiftSet(lbl_1_bss_1408[1].charNo, lbl_1_bss_1408[1].motId[3], 0.0f, 8.0f, 0);
            MgSeqWinSet(GwPlayerConf[lbl_1_bss_1400[0]].charNo, -1, -1, -1);
            playerNo = lbl_1_bss_1400[0];
            if (!_CheckFlag(0x10010)) {
                GwPlayer[playerNo].unk32 = 10;
            }
        }
        else if (lbl_1_bss_1408[1].score > lbl_1_bss_1408[0].score) {
            CharMotionShiftSet(lbl_1_bss_1408[1].charNo, lbl_1_bss_1408[1].motId[2], 0.0f, 8.0f, 0);
            CharMotionShiftSet(lbl_1_bss_1408[0].charNo, lbl_1_bss_1408[0].motId[3], 0.0f, 8.0f, 0);
            MgSeqWinSet(GwPlayerConf[lbl_1_bss_1400[1]].charNo, -1, -1, -1);
            playerNo2 = lbl_1_bss_1400[1];
            if (!_CheckFlag(0x10010)) {
                GwPlayer[playerNo2].unk32 = 10;
            }
        }
        else {
            CharMotionShiftSet(lbl_1_bss_1408[0].charNo, lbl_1_bss_1408[0].motId[3], 0.0f, 8.0f, 0);
            CharMotionShiftSet(lbl_1_bss_1408[1].charNo, lbl_1_bss_1408[1].motId[3], 0.0f, 8.0f, 0);
            MgSeqWinSet(-1, -1, -1, -1);
        }
    }
    fn_1_24DC();
    fn_1_3D30();
    MgActorExec();
    return result;
}

void fn_1_16D0(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        Hu3DModelAttrReset(lbl_1_bss_1408[i].mdlId, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_1724(void) { }


void fn_1_1728(void)
{
    HuVecF *posP;
    HuVecF *dirP;

    Hu3DAmbColorSet(lbl_1_rodata_64[0], lbl_1_rodata_64[1], lbl_1_rodata_64[2]);
    {
        HuVecF pos = { 0.0f, 3000.0f, 0.1f };
        posP = &pos;
        lbl_1_bss_1510 = *posP;
    }
    {
        HuVecF dir = { 0.0f, -1.0f, -0.1f };
        dirP = &dir;
        lbl_1_bss_1504 = *dirP;
    }
    lbl_1_bss_1500.r = lbl_1_rodata_60.r;
    lbl_1_bss_1500.g = lbl_1_rodata_60.g;
    lbl_1_bss_1500.b = lbl_1_rodata_60.b;
    lbl_1_bss_1500.a = 255;
    lbl_1_bss_151C[0] = Hu3DGLightCreateV(&lbl_1_bss_1510, &lbl_1_bss_1504, &lbl_1_bss_1500);
    lbl_1_bss_14F4[0] = lbl_1_bss_1500.r;
    lbl_1_bss_14F4[1] = lbl_1_bss_1500.g;
    lbl_1_bss_14F4[2] = lbl_1_bss_1500.b;
    Hu3DGLightStaticSet(lbl_1_bss_151C[0], TRUE);
    Hu3DGLightInfinitytSet(lbl_1_bss_151C[0]);
}

void fn_1_18FC(void) { }


void fn_1_1900(void)
{
    fn_1_1934(0);
    omCameraViewSet(&lbl_1_bss_14D8);
}

void fn_1_1930(void) { }


void fn_1_1934(s32 no)
{
    HuVecF eye;
    HuVecF target;
    HuVecF d;
    HuVecF rot;
    float zoom;

    eye = lbl_1_data_28[no].eye;
    target = lbl_1_data_28[no].target;
    d.x = eye.x - target.x;
    d.y = eye.y - target.y;
    d.z = eye.z - target.z;
    rot.x = 180.0 * (atan2(-d.y, sqrtf(d.x * d.x + d.z * d.z)) / M_PI);
    rot.y = 180.0 * (atan2(d.x, d.z) / M_PI);
    rot.z = 0.0f;
    zoom = sqrtf(d.z * d.z + (d.x * d.x + d.y * d.y));
    lbl_1_bss_14D8.center = target;
    lbl_1_bss_14D8.rot = rot;
    lbl_1_bss_14D8.zoom = zoom;
}

void fn_1_1CC8(void)
{
    MGACTOR_PARAM param;
    float w;
    float h;
    float x;
    float y;
    s32 i;
    s32 j;

    for (i = 0; i < 8; i++) {
        if (GwPlayerConf[i].grpNo == 0) {
            lbl_1_bss_1400[0] = i;
            break;
        }
    }
    for (i = 0; i < 8; i++) {
        if (GwPlayerConf[i].grpNo == 1) {
            lbl_1_bss_1400[1] = i;
            break;
        }
    }
    for (i = 0; i < 2; i++) {
        param.height = 150.0f;
        param.radius = 40.0f;
        param.param = i;
        param.type = 0;
        param.attr = 0;
        param.narrowHook = fn_1_272C;
        param.correctHookParam = 0;
        param.correctHook = NULL;
        lbl_1_bss_1408[i].charNo = GwPlayerConf[lbl_1_bss_1400[i]].charNo;
        lbl_1_bss_1408[i].padNo = GwPlayerConf[lbl_1_bss_1400[i]].padNo;
        lbl_1_bss_1398[i].unk0 = GwPlayerConf[lbl_1_bss_1400[i]].comDif;
        lbl_1_bss_1398[i].unk4 = GwPlayerConf[lbl_1_bss_1400[i]].type;
        lbl_1_bss_1398[i].unk8 = 0;
        lbl_1_bss_1398[i].unkC = 0;
        lbl_1_bss_1398[i].unk10 = -1;
        lbl_1_bss_1398[i].unk14 = 0;
        lbl_1_bss_1408[i].player = MgPlayerCreate(lbl_1_bss_1400[i], &param, 2, 1, 0x33, NULL);
        MgPlayerAttrSet(lbl_1_bss_1408[i].player, MGPLAYER_ATTR_COMSTK);
        lbl_1_bss_1408[i].player->actor->pos.x = (i == 0) ? -540.0f : 540.0f;
        lbl_1_bss_1408[i].player->actor->pos.z = (i == 0) ? -540.0f : 540.0f;
        lbl_1_bss_1408[i].player->actor->rotY = (i == 0) ? 0.0f : 180.0f;
        lbl_1_bss_1408[i].mdlId = lbl_1_bss_1408[i].player->actor->mdlId;
        Hu3DModelCameraSet(lbl_1_bss_1408[i].mdlId, HU3D_CAM0);
        Hu3DModelShadowSet(lbl_1_bss_1408[i].mdlId);
        Hu3DModelLayerSet(lbl_1_bss_1408[i].mdlId, 1);
        CharEffectLayerSet(5);
        for (j = 0; j < 6; j++) {
            lbl_1_bss_1408[i].motId[j] = CharMotionCreate(lbl_1_bss_1408[i].charNo, lbl_1_data_40[j]);
        }
        CharMotionSet(lbl_1_bss_1408[i].charNo, lbl_1_bss_1408[i].motId[4]);
        CharMotionDataClose(lbl_1_bss_1408[i].charNo);
        Hu3DModelAttrSet(lbl_1_bss_1408[i].mdlId, HU3D_MOTATTR_LOOP);
        lbl_1_bss_1408[i].motF = 0;
        lbl_1_bss_1408[i].hitF = 0;
        lbl_1_bss_1408[i].unk1C = 0;
        lbl_1_bss_1408[i].unk20 = 0;
        lbl_1_bss_1408[i].score = 0;
        lbl_1_bss_1408[i].unk64 = 0;
        MgPlayerVibrateCreate(lbl_1_bss_1408[i].player);
        w = 96.0f;
        h = 48.0f;
        x = (i == 0) ? 16.0f + w / 2.0f : 560.0f - w / 2.0f;
        y = 40.0f + h / 2.0f - 4.0f;
        lbl_1_bss_4B4[i] = MgScoreBoxCreateChar(w, h, lbl_1_bss_1408[i].charNo);
        MgScoreBoxPosSet(lbl_1_bss_4B4[i], x, y);
        MgScoreBoxDispSet(lbl_1_bss_4B4[i], FALSE);
        if (i == 0) {
            MgScoreBoxColorSet(lbl_1_bss_4B4[i], 250, 0, 30);
        }
        else {
            MgScoreBoxColorSet(lbl_1_bss_4B4[i], 0, 50, 250);
        }
        lbl_1_bss_4AC[i] = MgScoreCreate(0xBA001A, -1, TRUE);
        MgScoreDigitNumSet(lbl_1_bss_4AC[i], 2);
        MgScorePosSet(lbl_1_bss_4AC[i], 4.0f + x, y);
        MgScoreValueIntSet(lbl_1_bss_4AC[i], lbl_1_bss_1408[i].score);
        MgScoreDispOff(lbl_1_bss_4AC[i]);
    }
}

void fn_1_24DC(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_1398[i].unk4) {
            fn_1_7C88(i);
        }
        if (lbl_1_bss_4D0 == 0) {
            MgScoreBoxDispSet(lbl_1_bss_4B4[i], TRUE);
            MgScoreDispOn(lbl_1_bss_4AC[i]);
        }
        MgScoreValueIntSet(lbl_1_bss_4AC[i], lbl_1_bss_1408[i].score);
        if (lbl_1_bss_1408[i].player->actor->pos.x > 540.0f) {
            lbl_1_bss_1408[i].player->actor->pos.x = 540.0f;
        }
        else if (lbl_1_bss_1408[i].player->actor->pos.x < -540.0f) {
            lbl_1_bss_1408[i].player->actor->pos.x = -540.0f;
        }
        if (lbl_1_bss_1408[i].player->actor->pos.z > 540.0f) {
            lbl_1_bss_1408[i].player->actor->pos.z = 540.0f;
        }
        else if (lbl_1_bss_1408[i].player->actor->pos.z < -540.0f) {
            lbl_1_bss_1408[i].player->actor->pos.z = -540.0f;
        }
        lbl_1_bss_1408[i].hitF = 0;
    }
}

int fn_1_272C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    HuVecF vel;
    Mtx mtx;
    float len;
    MGPLAYER *player;

    player = lbl_1_bss_1408[a->paramB].player;
    if (b->type == 5) {
        lbl_1_bss_1408[a->paramB].hitF = 1;
    }
    if (player->mode == 5) {
        return 1;
    }
    if (b->colResult == 1) {
        return 1;
    }
    if (b->type == 5) {
        vel = a->normPos;
        if (player->actor->velY > 0.0f || !MgPlayerModeAttrCheck(player, 0x10)) {
            return 1;
        }
        vel.y = 0.0f;
        player->actor->velY = (player->actor->gravity) ? player->actor->gravity + player->actor->gravity * ((-1.0f + sqrtf(1.0f + 8.0f * (15000.0f / player->actor->gravity))) / 2.0f) : 0.0f;
        player->actor->rotY += frandmod(90) - 45.0f;
        if (!MgPlayerModeAttrCheck(player, 0xC)) {
            len = PSVECMag(&vel) / 2.0f;
        }
        else {
            len = PSVECMag(&player->actor->forceB);
        }
        if (len < 4.0f) {
            len = 4.0f;
        }
        player->actor->forceB.x = player->actor->forceB.y = 0.0f;
        player->actor->forceB.z = len;
        PSMTXRotRad(mtx, 'Y', 0.017453292f * player->actor->rotY);
        PSMTXMultVec(mtx, &player->actor->forceB, &player->actor->forceB);
        MgPlayerAttrSet(player, MGPLAYER_ATTR_ANGLELOCK | MGPLAYER_ATTR_MOVEOFF);
        MgPlayerModeAttrSet(player, 0xC);
        MgPlayerColAttrSet(player, 2);
    }
    return 1;
}

void fn_1_2B1C(void)
{
    MGACTOR_PARAM param;
    s32 i;
    s32 range;
    s32 j;
    s32 dataNum;

    lbl_1_bss_4F4 = 25;
    lbl_1_bss_4F0 = lbl_1_bss_4EC = 0;
    lbl_1_bss_4E8 = lbl_1_bss_4E4 = 0;
    for (i = 0; i < 26; i++) {
        if (i < 6) {
            lbl_1_bss_30[i].pos.x = 130.0f * (i - 3);
            lbl_1_bss_30[i].pos.x += 50.0f + frandmod(30);
            lbl_1_bss_30[i].pos.z = -800.0f - frandmod(100);
            lbl_1_bss_30[i].start.x = lbl_1_bss_30[i].pos.x;
            lbl_1_bss_30[i].end.x = lbl_1_bss_30[i].pos.x;
            if (i == 0 || i == 5) {
                range = 150;
            }
            else if (i == 1 || i == 4) {
                range = 300;
            }
            else {
                range = 450;
            }
            lbl_1_bss_30[i].start.z = -630.0f + frandmod(range);
            lbl_1_bss_30[i].end.z = -630.0f;
            lbl_1_bss_30[i].rotY = 0.0f;
        }
        else if (i < 12) {
            lbl_1_bss_30[i].pos.x = 130.0f * (i - 9);
            lbl_1_bss_30[i].pos.x += 50.0f + frandmod(30);
            lbl_1_bss_30[i].pos.z = 800.0f + frandmod(100);
            lbl_1_bss_30[i].start.x = lbl_1_bss_30[i].pos.x;
            lbl_1_bss_30[i].end.x = lbl_1_bss_30[i].pos.x;
            if (i == 6 || i == 11) {
                range = 150;
            }
            else if (i == 7 || i == 10) {
                range = 300;
            }
            else {
                range = 450;
            }
            lbl_1_bss_30[i].start.z = 630.0f - frandmod(range);
            lbl_1_bss_30[i].end.z = 630.0f;
            lbl_1_bss_30[i].rotY = 180.0f;
        }
        else if (i < 18) {
            lbl_1_bss_30[i].pos.x = -800.0f - frandmod(100);
            lbl_1_bss_30[i].pos.z = 130.0f * (i - 15);
            lbl_1_bss_30[i].pos.z += 50.0f + frandmod(30);
            if (i == 12 || i == 17) {
                range = 150;
            }
            else if (i == 13 || i == 16) {
                range = 300;
            }
            else {
                range = 450;
            }
            lbl_1_bss_30[i].start.x = -630.0f + frandmod(range);
            lbl_1_bss_30[i].end.x = -630.0f;
            lbl_1_bss_30[i].start.z = lbl_1_bss_30[i].pos.z;
            lbl_1_bss_30[i].end.z = lbl_1_bss_30[i].pos.z;
            lbl_1_bss_30[i].rotY = 90.0f;
        }
        else if (i < 24) {
            lbl_1_bss_30[i].pos.x = 800.0f + frandmod(100);
            lbl_1_bss_30[i].pos.z = 130.0f * (i - 21);
            lbl_1_bss_30[i].pos.z += 50.0f + frandmod(30);
            if (i == 18 || i == 23) {
                range = 150;
            }
            else if (i == 19 || i == 22) {
                range = 300;
            }
            else {
                range = 450;
            }
            lbl_1_bss_30[i].start.x = 630.0f - frandmod(range);
            lbl_1_bss_30[i].end.x = 630.0f;
            lbl_1_bss_30[i].start.z = lbl_1_bss_30[i].pos.z;
            lbl_1_bss_30[i].end.z = lbl_1_bss_30[i].pos.z;
            lbl_1_bss_30[i].rotY = -90.0f;
        }
        else if (i == 24) {
            lbl_1_bss_30[i].pos.x = 800.0f;
            lbl_1_bss_30[i].pos.z = -800.0f;
            lbl_1_bss_30[i].start.x = 630.0f;
            lbl_1_bss_30[i].start.z = -630.0f;
            lbl_1_bss_30[i].end.x = 630.0f;
            lbl_1_bss_30[i].end.z = -630.0f;
            lbl_1_bss_30[i].rotY = -45.0f;
        }
        else if (i == 25) {
            lbl_1_bss_30[i].pos.x = -800.0f;
            lbl_1_bss_30[i].pos.z = 800.0f;
            lbl_1_bss_30[i].start.x = -630.0f;
            lbl_1_bss_30[i].start.z = 630.0f;
            lbl_1_bss_30[i].end.x = -630.0f;
            lbl_1_bss_30[i].end.z = 630.0f;
            lbl_1_bss_30[i].rotY = 135.0f;
        }
        lbl_1_bss_30[i].unk0 = 0;
    }
    for (i = 0; i < 26; i++) {
        if (i < 25) {
            dataNum = 0x88000E;
        }
        else {
            dataNum = 0x880013;
        }
        lbl_1_bss_4F8[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(lbl_1_bss_4F8[i].mdlId, HU3D_CAM0);
        if (i < 25) {
            for (j = 0; j < 4; j++) {
                lbl_1_bss_4F8[i].motId[j] = Hu3DJointMotion(lbl_1_bss_4F8[i].mdlId, HuDataSelHeapReadNum(j + 0x88000F, HU_MEMNUM_OVL, HEAP_MODEL));
            }
            Hu3DMotionSet(lbl_1_bss_4F8[i].mdlId, lbl_1_bss_4F8[i].motId[2]);
            Hu3DModelShadowSet(lbl_1_bss_4F8[i].mdlId);
        }
        else {
            for (j = 0; j < 4; j++) {
                lbl_1_bss_4F8[i].motId[j] = Hu3DJointMotion(lbl_1_bss_4F8[i].mdlId, HuDataSelHeapReadNum(j + 0x880014, HU_MEMNUM_OVL, HEAP_MODEL));
            }
            Hu3DMotionSet(lbl_1_bss_4F8[i].mdlId, lbl_1_bss_4F8[i].motId[2]);
            Hu3DModelAttrSet(lbl_1_bss_4F8[i].mdlId, HU3D_ATTR_DISPOFF);
        }
        Hu3DModelAttrSet(lbl_1_bss_4F8[i].mdlId, HU3D_MOTATTR_LOOP);
        param.height = 70.0f;
        param.radius = 50.0f;
        param.param = i;
        param.type = 5;
        param.attr = 0;
        param.narrowHook = fn_1_70FC;
        param.correctHookParam = 0;
        param.correctHook = NULL;
        lbl_1_bss_4F8[i].actor = MgActorCreate(&param, lbl_1_bss_4F8[i].mdlId);
        lbl_1_bss_4F8[i].actor->gravity = 150.0f;
        fn_1_653C(fn_1_63AC(&lbl_1_bss_4F8[i]), &lbl_1_bss_4F8[i]);
        lbl_1_bss_4F8[i].pos.y = 50.0f;
        lbl_1_bss_4F8[i].target.y = 0.0f;
        MgActorPosSetRaw(lbl_1_bss_4F8[i].actor, &lbl_1_bss_4F8[i].pos);
        MgActorRotYSet(lbl_1_bss_4F8[i].actor, lbl_1_bss_4F8[i].rotY);
        lbl_1_bss_4F8[i].unk10 = 0;
        lbl_1_bss_4F8[i].moveF = 0;
        lbl_1_bss_4F8[i].unk44 = 0;
        lbl_1_bss_4F8[i].unk4C = 0;
        lbl_1_bss_4F8[i].unk50 = 0;
        lbl_1_bss_4F8[i].unk54 = 0;
        lbl_1_bss_4F8[i].unk58 = 0;
        lbl_1_bss_4F8[i].unk5C = 0;
        lbl_1_bss_4F8[i].unk60 = 0;
        lbl_1_bss_4F8[i].unk68 = -1;
        lbl_1_bss_4F8[i].unk88 = 0;
        lbl_1_bss_4F8[i].unk8C = 0;
        lbl_1_bss_4F8[i].mdlId2 = Hu3DModelCreate(HuDataSelHeapReadNum(0x880018, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(lbl_1_bss_4F8[i].mdlId2, HU3D_CAM0);
        Hu3DModelAttrSet(lbl_1_bss_4F8[i].mdlId2, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_4F8[i].mdlId2, HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(lbl_1_bss_4F8[i].mdlId2, 5);
    }
    lbl_1_bss_4F8[25].unk44 = frandmod(181) + 420;
    lbl_1_bss_4F8[25].unk4C = -1;
    lbl_1_bss_4F8[25].unk50 = -1;
    lbl_1_bss_4DE = Hu3DModelCreate(HuDataSelHeapReadNum(0x88000E, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_4DE, HU3D_CAM0);
    Hu3DModelPosSet(lbl_1_bss_4DE, lbl_1_bss_4F8[25].actor->pos.x, lbl_1_bss_4F8[25].actor->pos.y - 300.0f, lbl_1_bss_4F8[25].actor->pos.z);
    Hu3DModelRotSet(lbl_1_bss_4DE, 0.0f, lbl_1_bss_4F8[25].actor->rotY, 0.0f);
    Hu3DModelShadowSet(lbl_1_bss_4DE);
    Hu3DParManInit();
    lbl_1_bss_4A8 = Hu3DParManCreate(HuSprAnimRead(HuDataSelHeapReadNum(0x2B0001, HU_MEMNUM_OVL, HEAP_MODEL)), 100, &lbl_1_data_58);
    Hu3DParManAttrSet(lbl_1_bss_4A8, 0x65);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(lbl_1_bss_4A8), 1);
    Hu3DParManRotSet(lbl_1_bss_4A8, 90.0f, 0.0f, 0.0f);
    Hu3DParManPosSet(lbl_1_bss_4A8, lbl_1_bss_4F8[25].actor->pos.x, 20.0f + lbl_1_bss_4F8[25].actor->pos.y, lbl_1_bss_4F8[25].actor->pos.z);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(lbl_1_bss_4A8), HU3D_CAM0);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(lbl_1_bss_4A8), 7);
}

void fn_1_3D30(void)
{
    s32 i;
    s32 j;
    s32 k;
    s32 j2;
    s32 k2;
    s32 num;
    s32 outNum;

    num = 0;
    if (lbl_1_bss_4C8 != 0) {
        outNum = 0;
        if (++lbl_1_bss_4C4 >= 420) {
            lbl_1_bss_4C8 = 2;
        }
        fn_1_6674();
        for (i = 0; i < 26; i++) {
            lbl_1_bss_4F8[i].unk88 = 0;
            if (lbl_1_bss_4F8[i].actor->pos.x < -750.0f || lbl_1_bss_4F8[i].actor->pos.x > 750.0f || lbl_1_bss_4F8[i].actor->pos.z < -750.0f
                || lbl_1_bss_4F8[i].actor->pos.z > 750.0f) {
                Hu3DModelAttrSet(lbl_1_bss_4F8[i].mdlId, HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrSet(lbl_1_bss_4F8[i].mdlId, HU3D_ATTR_DISPOFF);
                MgPlayerDespawnSet(lbl_1_bss_4F8[i].actor);
                outNum++;
            }
            else if (lbl_1_bss_4C8 == 2) {
                if (i < 25) {
                    Hu3DMotionShiftSet(lbl_1_bss_4F8[i].mdlId, lbl_1_bss_4F8[i].motId[3], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                }
                else {
                    Hu3DMotionShiftSet(lbl_1_bss_4F8[i].mdlId, lbl_1_bss_4F8[i].motId[3], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                }
                MgPlayerDespawnSet(lbl_1_bss_4F8[i].actor);
            }
        }
        if (outNum == 26) {
            lbl_1_bss_4C8 = 2;
        }
        lbl_1_bss_4B8 += 0.01f;
        if (lbl_1_bss_4B8 > 5.0f) {
            lbl_1_bss_4B8 = 5.0f;
        }
    }
    if (lbl_1_bss_4C8 != 2) {
        for (i = 0; i < lbl_1_bss_4F4; i++) {
            if (lbl_1_bss_4E4 == lbl_1_bss_4F8[i].unk68 && lbl_1_bss_4F8[i].unk4C < 0) {
                num++;
            }
        }
        for (i = 0; i < lbl_1_bss_4F4; i++) {
            if (i < 25) {
                if (num == 5 && lbl_1_bss_4E4 == lbl_1_bss_4F8[i].unk68 && lbl_1_bss_4F8[i].unk4C < 0) {
                    lbl_1_bss_4F8[i].unk4C = 0;
                    for (j = 0; j < 4; j++) {
                        for (k = 0; k < 4; k++) {
                            s32 row[2];
                            s32 col[2];

                            row[0] = (lbl_1_bss_4F8[i].unk80 & 0xF0) >> 4;
                            col[0] = lbl_1_bss_4F8[i].unk80 & 0xF;
                            row[1] = (lbl_1_bss_4F8[i].unk84 & 0xF0) >> 4;
                            col[1] = lbl_1_bss_4F8[i].unk84 & 0xF;
                            if ((row[0] == j && col[0] == k) || (row[1] == j && col[1] == k)) {
                                Hu3DModelAttrReset(lbl_1_bss_10[j][k], HU3D_MOTATTR_PAUSE);
                                Hu3DMotionTimeSet(lbl_1_bss_10[j][k], 0.0f);
                                lbl_1_bss_8 = fn_1_9540(0x6AA, lbl_1_bss_10[j][k], 1, -1);
                                fn_1_9684(-1, lbl_1_bss_10[j][k], 1, lbl_1_bss_8);
                            }
                        }
                    }
                }
                fn_1_45D0(&lbl_1_bss_4F8[i]);
            }
            else {
                fn_1_564C(&lbl_1_bss_4F8[i]);
            }
            if (lbl_1_bss_4F8[i].actor->pos.x < 540.0f && lbl_1_bss_4F8[i].actor->pos.x > -540.0f && lbl_1_bss_4F8[i].actor->pos.z < 540.0f
                && lbl_1_bss_4F8[i].actor->pos.z > -540.0f) {
                lbl_1_bss_4F8[i].unk88 = 1;
            }
        }
        if (lbl_1_bss_4F8[25].unk50 == -1 && lbl_1_bss_4F8[25].unk44 == lbl_1_bss_4D0) {
            lbl_1_bss_4F8[25].unk4C = 0;
            lbl_1_bss_4F8[i].unk44 = 0;
            lbl_1_bss_4F4++;
            for (j2 = 0; j2 < 4; j2++) {
                for (k2 = 0; k2 < 4; k2++) {
                    s32 row[2];
                    s32 col[2];

                    row[0] = (lbl_1_bss_4F8[25].unk80 & 0xF0) >> 4;
                    col[0] = lbl_1_bss_4F8[25].unk80 & 0xF;
                    row[1] = (lbl_1_bss_4F8[25].unk84 & 0xF0) >> 4;
                    col[1] = lbl_1_bss_4F8[25].unk84 & 0xF;
                    if ((row[0] == j2 && col[0] == k2) || (row[1] == j2 && col[1] == k2)) {
                        Hu3DModelAttrReset(lbl_1_bss_10[j2][k2], HU3D_MOTATTR_PAUSE);
                        Hu3DMotionTimeSet(lbl_1_bss_10[j2][k2], 0.0f);
                        lbl_1_bss_8 = fn_1_9540(0x6AA, lbl_1_bss_10[j2][k2], 1, -1);
                        fn_1_9684(-1, lbl_1_bss_10[j2][k2], 1, lbl_1_bss_8);
                    }
                }
            }
            Hu3DModelAttrReset(lbl_1_bss_4F8[25].mdlId, HU3D_ATTR_DISPOFF);
            Hu3DParManAttrReset(lbl_1_bss_4A8, 1);
        }
    }
}

void fn_1_45D0(M758_FISH *fish)
{
    HuVecF pos;
    s32 hitF;
    s32 action;

    hitF = FALSE;
    if (fish->unk4C < 0) {
        return;
    }
    if (fish->unk54 == -1) {
        fish->unk50 = 10;
    }
    if (fish->unk44 == 0 && fish->unk50 != -1 && fish->unk50 < 10) {
        if (fish->unk50 == 5) {
            action = 2;
        }
        else {
            action = frandmod(3);
            if (lbl_1_bss_4C8) {
                action = 2;
            }
        }
        if (action == 0) {
            if (fish->unk50 != 0) {
                fish->unk50 = 0;
            }
            else {
                fish->unk50 = frandmod(2) ? 1 : 2;
            }
        }
        else if (action == 1) {
            if (fish->unk50 != 1) {
                fish->unk50 = 1;
            }
            else {
                fish->unk50 = frandmod(2) ? 0 : 2;
            }
        }
        else {
            if (fish->unk50 != 2) {
                fish->unk50 = 2;
            }
            else {
                fish->unk50 = frandmod(2) ? 0 : 1;
            }
            if (lbl_1_bss_4C8) {
                fish->unk50 = 2;
            }
        }
    }
    switch (fish->unk50) {
        case -1:
            MgActorColAttrSet(fish->actor, 2);
            fish->actor->velY = 0.0f;
            fish->actor->pos.y = 100.0f;
            if (++fish->unk44 >= 20) {
                if (MgActorVecChaseAlways(fish->actor, &fish->end, 10.0f, 10.0f)) {
                    fish->unk50 = 0;
                    fish->unk44 = 0;
                    fish->unk88 = 0;
                    fish->unk8C = 0;
                    MgActorColAttrReset(fish->actor, 2);
                    if (++lbl_1_bss_4E8 == 5) {
                        lbl_1_bss_4E4++;
                        lbl_1_bss_4E8 = 0;
                    }
                    lbl_1_bss_30[fish->cellNo].unk0 = 0;
                }
            }
            break;
        case 0:
            if (fish->unk44 == 0) {
                Hu3DMotionShiftSet(fish->mdlId, fish->motId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                fish->unk44 = 45;
            }
            else {
                fish->unk44--;
            }
            break;
        case 1:
            if (fish->unk44 == 0) {
                Hu3DMotionShiftSet(fish->mdlId, fish->motId[3], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                fish->unk44 = frandmod(121) + 60;
                fish->rotSpeed = frandmod(2) ? 1 : -1;
            }
            else {
                fish->rotY += fish->rotSpeed;
                fish->actor->rotY = fish->rotY;
                fish->unk44--;
                if (fish->unk44 == 0) {
                    fish->rotSpeed = 1.0f;
                }
            }
            break;
        case 2:
            if (fish->unk44 == 0) {
                fish->moveF = frandmod(2);
                if (fish->moveF) {
                    Hu3DMotionShiftSet(fish->mdlId, fish->motId[1], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                    fish->speed = 2.0f;
                }
                else {
                    Hu3DMotionShiftSet(fish->mdlId, fish->motId[2], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                    fish->speed = 4.0f;
                }
                if (fish->rotSpeed == 0.0f) {
                    fish->unk58 = frandmod(2) ? 1 : -1;
                    fish->unk50 = 3;
                    fish->unk48 = 10;
                    fish->rotSpeed = 30.0f + frandmod(150);
                    fish->rotSpeed = fish->rotSpeed / fish->unk48;
                }
                fish->unk44 = frandmod(181) + 120;
                fish->unk10 = 0;
                if (frandmod(2)) {
                    fish->unk10 = frandmod(fish->unk44 - 60) + 30;
                }
                if (lbl_1_bss_4C8) {
                    Hu3DMotionShiftSet(fish->mdlId, fish->motId[2], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                    fish->unk44 = 216000;
                    fish->unk10 = 0;
                    fish->unk50 = 2;
                    fish->rotSpeed = 0.0f;
                }
            }
            else {
                fish->unk44--;
                if (fish->unk88) {
                    if (fish->actor->pos.x > 540.0f) {
                        fish->actor->pos.x = 540.0f;
                        hitF = TRUE;
                    }
                    if (fish->actor->pos.x < -540.0f) {
                        fish->actor->pos.x = -540.0f;
                        hitF = TRUE;
                    }
                    if (fish->actor->pos.z > 540.0f) {
                        fish->actor->pos.z = 540.0f;
                        hitF = TRUE;
                    }
                    if (fish->actor->pos.z < -540.0f) {
                        fish->actor->pos.z = -540.0f;
                        hitF = TRUE;
                    }
                }
                if ((fish->actor->colGroundAttr & 0xBF80) || fish->unk54 != 0 || hitF) {
                    if (fish->rotY >= -45.0f && fish->rotY < 45.0f) {
                        if (fish->rotY < 0.0f) {
                            fish->unk58 = -1;
                        }
                        else {
                            fish->unk58 = 1;
                        }
                    }
                    else if (fish->rotY >= 45.0f && fish->rotY < 135.0f) {
                        if (fish->rotY < 90.0f) {
                            fish->unk58 = -1;
                        }
                        else {
                            fish->unk58 = 1;
                        }
                    }
                    else if (fish->rotY < -45.0f && fish->rotY >= -135.0f) {
                        if (fish->rotY < -90.0f) {
                            fish->unk58 = -1;
                        }
                        else {
                            fish->unk58 = 1;
                        }
                    }
                    else if (fish->rotY > 0.0f) {
                        fish->unk58 = -1;
                    }
                    else {
                        fish->unk58 = 1;
                    }
                    fish->unk50 = 3;
                    fish->unk48 = (fish->unk54 == 2) ? 40 : 20;
                    if (lbl_1_bss_4C8) {
                        fish->unk48 = 8;
                    }
                    fish->rotSpeed = 90.0f + frandmod(90);
                    fish->rotSpeed = fish->rotSpeed / fish->unk48;
                }
                else {
                    fish->unk58 = 0;
                }
                if (fish->unk10 > 0 && fish->unk44 == fish->unk10) {
                    if (fish->moveF) {
                        Hu3DMotionShiftSet(fish->mdlId, fish->motId[2], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                        fish->speed = 4.0f;
                    }
                    else {
                        Hu3DMotionShiftSet(fish->mdlId, fish->motId[1], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                        fish->speed = 2.0f;
                    }
                    fish->unk10 = -1;
                }
            }
            break;
        case 3:
            if (fish->unk58 < 0) {
                fish->rotY -= fish->rotSpeed;
                if (fish->rotY < -180.0f) {
                    fish->rotY += 360.0f;
                }
            }
            else {
                fish->rotY += fish->rotSpeed;
                if (fish->rotY > 180.0f) {
                    fish->rotY -= 360.0f;
                }
            }
            if (--fish->unk48 == 0) {
                fish->unk50 = 2;
                fish->rotSpeed = 0.0f;
                if (fish->unk54 == 2) {
                    fish->unk44 = 0;
                }
            }
            fish->actor->rotY = fish->rotY;
            break;
        case 10:
            Hu3DModelAttrSet(fish->mdlId, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrReset(fish->mdlId, HU3D_ATTR_DISPOFF);
            fish->unk64 = 0;
            fish->unk5C = 0;
            fish->unk44 = 45;
            fish->unk50++;
            break;
        case 11:
            Hu3DModelAttrSet(fish->mdlId, HU3D_MOTATTR_PAUSE);
            fish->unk44--;
            if (fish->unk44 == 2) {
                Hu3DModelAttrReset(fish->mdlId2, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(fish->mdlId2, HU3D_MOTATTR_PAUSE);
                Hu3DMotionTimeSet(fish->mdlId2, 0.0f);
                pos = fish->actor->pos;
                pos.y -= 30.0f;
                pos.z += 30.0f;
                Hu3DModelPosSetV(fish->mdlId2, &pos);
            }
            else if (fish->unk44 == 0) {
                fn_1_653C(fn_1_63AC(fish), fish);
                MgPlayerSpawnSet(fish->actor, &fish->pos);
                Hu3DModelScaleSet(fish->mdlId, 1.0f, 1.0f, 1.0f);
                Hu3DModelAttrReset(fish->mdlId, HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrSet(fish->mdlId, HU3D_ATTR_DISPOFF);
            }
            else if (fish->unk44 == -15) {
                Hu3DMotionSet(fish->mdlId, fish->motId[2]);
                Hu3DModelAttrReset(fish->mdlId, HU3D_ATTR_DISPOFF);
                fish->unk44 = 0;
                fish->unk4C = -1;
                fish->unk50 = -1;
                fish->unk68 = lbl_1_bss_4EC;
                if (++lbl_1_bss_4F0 == 5) {
                    lbl_1_bss_4EC++;
                    lbl_1_bss_4F0 = 0;
                }
            }
            break;
    }
    if (fish->unk50 < 10) {
        switch (fish->unk5C) {
            case 0:
                if (fish->unk60 == -2) {
                    Hu3DMotionShiftSet(fish->mdlId, fish->motId[1], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                    fish->unk64 = 8;
                    fish->unk60 = 0;
                    fish->unk5C++;
                }
                break;
            case 1:
                if (fish->unk64 % 2 == 0) {
                    Hu3DModelAttrSet(fish->mdlId, HU3D_ATTR_DISPOFF);
                }
                else {
                    Hu3DModelAttrReset(fish->mdlId, HU3D_ATTR_DISPOFF);
                }
                Hu3DModelScaleSet(fish->mdlId, 1.0f, 0.5f + 0.0625f * fish->unk64, 1.0f);
                if (--fish->unk64 < 0) {
                    fish->unk64 = 90;
                    fish->unk5C++;
                }
                break;
            case 2:
                if (fish->unk64 % 2 == 0) {
                    Hu3DModelAttrSet(fish->mdlId, HU3D_ATTR_DISPOFF);
                }
                else {
                    Hu3DModelAttrReset(fish->mdlId, HU3D_ATTR_DISPOFF);
                }
                if (--fish->unk64 == 0) {
                    fish->unk64 = 8;
                    fish->unk5C++;
                }
                break;
            case 3:
                if (fish->unk64 % 2 == 0) {
                    Hu3DModelAttrSet(fish->mdlId, HU3D_ATTR_DISPOFF);
                }
                else {
                    Hu3DModelAttrReset(fish->mdlId, HU3D_ATTR_DISPOFF);
                }
                Hu3DModelScaleSet(fish->mdlId, 1.0f, 1.0f - 0.0625f * fish->unk64, 1.0f);
                if (--fish->unk64 < 0) {
                    Hu3DModelAttrReset(fish->mdlId, HU3D_ATTR_DISPOFF);
                    fish->unk64 = 0;
                    fish->unk60 = 0;
                    fish->unk5C = 0;
                    if (fish->moveF) {
                        Hu3DMotionShiftSet(fish->mdlId, fish->motId[1], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                        fish->speed = 2.0f;
                    }
                    else {
                        Hu3DMotionShiftSet(fish->mdlId, fish->motId[2], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                        fish->speed = 4.0f;
                    }
                }
                break;
        }
        if (fish->unk5C > 0) {
            fish->speed = 1.0f;
        }
    }
    if (fish->unk50 == 2) {
        fish->actor->rotY = fish->rotY;
        fish->actor->push.x = fish->actor->push.y = 0.0f;
        if (lbl_1_bss_4C8) {
            fish->speed = 10.0f + lbl_1_bss_4B8;
        }
        fish->actor->push.z = fish->speed;
    }
    fish->unk54 = 0;
}

void fn_1_564C(M758_FISH *fish)
{
    HuVecF pos;
    s32 hitF;
    s32 action;

    hitF = FALSE;
    if (fish->unk4C < 0) {
        return;
    }
    if (fish->unk54 == -1) {
        fish->unk50 = 10;
    }
    switch (fish->unk50) {
        case -1:
            MgActorColAttrSet(fish->actor, 2);
            fish->actor->velY = 0.0f;
            fish->actor->pos.y = 100.0f;
            if (++fish->unk44 >= 20) {
                if (fish->unk44 == 20) {
                    lbl_1_bss_8 = fn_1_9540(0x6AD, fish->mdlId, 1, -1);
                    fn_1_9684(-1, fish->mdlId, 1, lbl_1_bss_8);
                }
                if (MgActorVecChaseAlways(fish->actor, &fish->end, 10.0f, 10.0f)) {
                    fish->unk50 = 0;
                    fish->unk44 = 0;
                    fish->unk88 = 0;
                    fish->unk8C = 0;
                    MgActorColAttrReset(fish->actor, 2);
                    lbl_1_bss_30[fish->cellNo].unk0 = 0;
                    fish->rotSpeed = 1.0f;
                }
            }
            break;
        case 0:
            if (fish->unk44 == 0) {
                Hu3DMotionShiftSet(fish->mdlId, fish->motId[2], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                fish->speed = 4.0f;
                if (fish->rotSpeed == 0.0f) {
                    fish->unk58 = frandmod(2) ? 1 : -1;
                    fish->unk50 = 1;
                    fish->unk48 = (fish->unk54 == 2) ? 40 : 20;
                    if (lbl_1_bss_4C8) {
                        fish->unk48 = 8;
                    }
                    fish->rotSpeed = 30.0f + frandmod(150);
                    fish->rotSpeed = fish->rotSpeed / fish->unk48;
                }
                fish->unk44 = frandmod(181) + 120;
                if (lbl_1_bss_4C8) {
                    fish->unk44 = 216000;
                    fish->unk50 = 0;
                    fish->rotSpeed = 0.0f;
                }
            }
            else {
                fish->unk44--;
                if (fish->unk88) {
                    if (fish->actor->pos.x > 540.0f) {
                        fish->actor->pos.x = 540.0f;
                        hitF = TRUE;
                    }
                    if (fish->actor->pos.x < -540.0f) {
                        fish->actor->pos.x = -540.0f;
                        hitF = TRUE;
                    }
                    if (fish->actor->pos.z > 540.0f) {
                        fish->actor->pos.z = 540.0f;
                        hitF = TRUE;
                    }
                    if (fish->actor->pos.z < -540.0f) {
                        fish->actor->pos.z = -540.0f;
                        hitF = TRUE;
                    }
                }
                if ((fish->actor->colGroundAttr & 0xBF80) || fish->unk54 != 0 || hitF) {
                    if (fish->rotY >= -45.0f && fish->rotY < 45.0f) {
                        if (fish->rotY < 0.0f) {
                            fish->unk58 = -1;
                        }
                        else {
                            fish->unk58 = 1;
                        }
                    }
                    else if (fish->rotY >= 45.0f && fish->rotY < 135.0f) {
                        if (fish->rotY < 90.0f) {
                            fish->unk58 = -1;
                        }
                        else {
                            fish->unk58 = 1;
                        }
                    }
                    else if (fish->rotY < -45.0f && fish->rotY >= -135.0f) {
                        if (fish->rotY < -90.0f) {
                            fish->unk58 = -1;
                        }
                        else {
                            fish->unk58 = 1;
                        }
                    }
                    else if (fish->rotY > 0.0f) {
                        fish->unk58 = -1;
                    }
                    else {
                        fish->unk58 = 1;
                    }
                    fish->unk50 = 1;
                    fish->unk48 = 10;
                    fish->rotSpeed = 90.0f + frandmod(90);
                    fish->rotSpeed = fish->rotSpeed / fish->unk48;
                }
                else {
                    fish->unk58 = 0;
                }
            }
            break;
        case 1:
            if (fish->unk58 < 0) {
                fish->rotY -= fish->rotSpeed;
                if (fish->rotY < -180.0f) {
                    fish->rotY += 360.0f;
                }
            }
            else {
                fish->rotY += fish->rotSpeed;
                if (fish->rotY > 180.0f) {
                    fish->rotY -= 360.0f;
                }
            }
            if (--fish->unk48 == 0) {
                fish->unk50 = 0;
                fish->rotSpeed = 0.0f;
                if (fish->unk54 == 2) {
                    fish->unk44 = 0;
                }
            }
            fish->actor->rotY = fish->rotY;
            break;
        case 10:
            Hu3DModelAttrSet(fish->mdlId, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrReset(fish->mdlId, HU3D_ATTR_DISPOFF);
            fish->unk64 = 0;
            fish->unk5C = 0;
            fish->unk44 = 45;
            fish->unk50++;
            break;
        case 11:
            Hu3DModelAttrSet(fish->mdlId, HU3D_MOTATTR_PAUSE);
            fish->unk44--;
            if (fish->unk44 == 2) {
                Hu3DModelAttrReset(fish->mdlId2, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(fish->mdlId2, HU3D_MOTATTR_PAUSE);
                Hu3DMotionTimeSet(fish->mdlId2, 0.0f);
                pos = fish->actor->pos;
                pos.y -= 30.0f;
                pos.z += 30.0f;
                Hu3DModelPosSetV(fish->mdlId2, &pos);
            }
            else if (fish->unk44 == 0) {
                fn_1_63AC(fish);
                MgPlayerSpawnSet(fish->actor, &fish->pos);
                Hu3DModelScaleSet(fish->mdlId, 1.0f, 1.0f, 1.0f);
                Hu3DModelAttrReset(fish->mdlId, HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrSet(fish->mdlId, HU3D_ATTR_DISPOFF);
            }
            else if (fish->unk44 == -15) {
                Hu3DMotionSet(fish->mdlId, fish->motId[2]);
                Hu3DModelAttrReset(fish->mdlId, HU3D_ATTR_DISPOFF);
                fish->unk44 = 0;
                fish->unk4C = -1;
                fish->unk50 = -1;
            }
            break;
    }
    if (fish->unk50 < 10) {
        switch (fish->unk5C) {
            case 0:
                if (fish->unk60 == -2) {
                    Hu3DMotionShiftSet(fish->mdlId, fish->motId[1], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                    fish->unk64 = 8;
                    fish->unk60 = 0;
                    fish->unk5C++;
                }
                break;
            case 1:
                if (fish->unk64 % 2 == 0) {
                    Hu3DModelAttrSet(fish->mdlId, HU3D_ATTR_DISPOFF);
                }
                else {
                    Hu3DModelAttrReset(fish->mdlId, HU3D_ATTR_DISPOFF);
                }
                Hu3DModelScaleSet(fish->mdlId, 1.0f, 0.5f + 0.0625f * fish->unk64, 1.0f);
                if (--fish->unk64 < 0) {
                    fish->unk64 = 90;
                    fish->unk5C++;
                }
                break;
            case 2:
                if (fish->unk64 % 2 == 0) {
                    Hu3DModelAttrSet(fish->mdlId, HU3D_ATTR_DISPOFF);
                }
                else {
                    Hu3DModelAttrReset(fish->mdlId, HU3D_ATTR_DISPOFF);
                }
                if (--fish->unk64 == 0) {
                    fish->unk64 = 8;
                    fish->unk5C++;
                }
                break;
            case 3:
                if (fish->unk64 % 2 == 0) {
                    Hu3DModelAttrSet(fish->mdlId, HU3D_ATTR_DISPOFF);
                }
                else {
                    Hu3DModelAttrReset(fish->mdlId, HU3D_ATTR_DISPOFF);
                }
                Hu3DModelScaleSet(fish->mdlId, 1.0f, 1.0f - 0.0625f * fish->unk64, 1.0f);
                if (--fish->unk64 < 0) {
                    Hu3DMotionShiftSet(fish->mdlId, fish->motId[2], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                    Hu3DModelAttrReset(fish->mdlId, HU3D_ATTR_DISPOFF);
                    fish->unk64 = 0;
                    fish->unk60 = 0;
                    fish->unk5C = 0;
                    fish->speed = 4.0f;
                }
                break;
        }
        if (fish->unk5C > 0) {
            fish->speed = 2.0f;
        }
    }
    if (fish->unk50 == 0) {
        if (fish->unk44 % 5 == 0) {
            action = frandmod(3);
            if (action == 1) {
                fish->rotY += frandmod(30);
            }
            else if (action == 2) {
                fish->rotY -= frandmod(30);
            }
        }
        fish->actor->rotY = fish->rotY;
        fish->actor->push.x = fish->actor->push.y = 0.0f;
        if (lbl_1_bss_4C8) {
            fish->speed = 10.0f + lbl_1_bss_4B8;
        }
        fish->actor->push.z = fish->speed;
    }
    fish->unk54 = 0;
    Hu3DModelPosSet(lbl_1_bss_4DE, fish->actor->pos.x, fish->actor->pos.y - 300.0f, fish->actor->pos.z);
    Hu3DModelRotSet(lbl_1_bss_4DE, 0.0f, fish->actor->rotY, 0.0f);
    Hu3DParManPosSet(lbl_1_bss_4A8, fish->actor->pos.x, 20.0f + fish->actor->pos.y, fish->actor->pos.z);
}

s32 fn_1_63AC(M758_FISH *fish)
{
    s32 cellTbl[26];
    s32 idx;
    s32 i;
    s32 num;

    num = 0;
    for (i = 0; i < 26; i++) {
        if (lbl_1_bss_30[i].unk0 == 0) {
            cellTbl[num] = i;
            num++;
        }
    }
    idx = frandmod(num);
    fish->pos = lbl_1_bss_30[cellTbl[idx]].pos;
    fish->target = lbl_1_bss_30[cellTbl[idx]].start;
    fish->end = lbl_1_bss_30[cellTbl[idx]].end;
    fish->rotY = lbl_1_bss_30[cellTbl[idx]].rotY;
    lbl_1_bss_30[cellTbl[idx]].unk0 = 1;
    fish->cellNo = cellTbl[idx];
    return cellTbl[idx];
}

void fn_1_653C(s32 cellNo, M758_FISH *fish)
{
    switch (cellNo) {
        case 0:
        case 1:
            fish->unk80 = 0;
            fish->unk84 = 1;
            break;
        case 2:
        case 3:
            fish->unk80 = 1;
            fish->unk84 = 2;
            break;
        case 4:
        case 5:
            fish->unk80 = 2;
            fish->unk84 = 3;
            break;
        case 6:
        case 7:
            fish->unk80 = 0x23;
            fish->unk84 = 0x22;
            break;
        case 8:
        case 9:
            fish->unk80 = 0x23;
            fish->unk84 = 0x21;
            break;
        case 10:
        case 11:
            fish->unk80 = 0x21;
            fish->unk84 = 0x20;
            break;
        case 12:
        case 13:
            fish->unk80 = 0x13;
            fish->unk84 = 0x12;
            break;
        case 14:
        case 15:
            fish->unk80 = 0x13;
            fish->unk84 = 0x11;
            break;
        case 16:
        case 17:
            fish->unk80 = 0x11;
            fish->unk84 = 0x10;
            break;
        case 18:
        case 19:
            fish->unk80 = 0x30;
            fish->unk84 = 0x31;
            break;
        case 20:
        case 21:
            fish->unk80 = 0x31;
            fish->unk84 = 0x32;
            break;
        case 22:
        case 23:
            fish->unk80 = 0x32;
            fish->unk84 = 0x33;
            break;
        case 24:
            fish->unk80 = 3;
            fish->unk84 = 0x30;
            break;
        case 25:
            fish->unk80 = 0x10;
            fish->unk84 = 0x23;
            break;
    }
}

void fn_1_6674(void)
{
    HuVecF pos;
    s32 row;
    s32 col;
    s32 i;

    for (i = 0; i < 26; i++) {
        pos = lbl_1_bss_4F8[i].actor->pos;
        row = col = -1;
        if (pos.z < -640.0f && pos.z > -660.0f) {
            if (pos.x >= -650.0f && pos.x < -325.0f) {
                if (Hu3DMotionEndCheck(lbl_1_bss_10[0][0])) {
                    Hu3DModelAttrReset(lbl_1_bss_10[0][0], HU3D_MOTATTR_PAUSE);
                    Hu3DMotionTimeSet(lbl_1_bss_10[0][0], 0.0f);
                    row = 0;
                    col = 0;
                }
            } else if (pos.x >= -325.0f && pos.x < 0.0f) {
                if (Hu3DMotionEndCheck(lbl_1_bss_10[0][1])) {
                    Hu3DModelAttrReset(lbl_1_bss_10[0][1], HU3D_MOTATTR_PAUSE);
                    Hu3DMotionTimeSet(lbl_1_bss_10[0][1], 0.0f);
                    row = 0;
                    col = 1;
                }
            } else if (pos.x >= 0.0f && pos.x < 325.0f) {
                if (Hu3DMotionEndCheck(lbl_1_bss_10[0][2])) {
                    Hu3DModelAttrReset(lbl_1_bss_10[0][2], HU3D_MOTATTR_PAUSE);
                    Hu3DMotionTimeSet(lbl_1_bss_10[0][2], 0.0f);
                    row = 0;
                    col = 2;
                }
            } else if (pos.x >= 325.0f && pos.x <= 650.0f) {
                if (Hu3DMotionEndCheck(lbl_1_bss_10[0][3])) {
                    Hu3DModelAttrReset(lbl_1_bss_10[0][3], HU3D_MOTATTR_PAUSE);
                    Hu3DMotionTimeSet(lbl_1_bss_10[0][3], 0.0f);
                    row = 0;
                    col = 3;
                }
            }
        }
        else if (pos.z > 640.0f && pos.z < 660.0f) {
            if (pos.x >= -650.0f && pos.x < -325.0f) {
                if (Hu3DMotionEndCheck(lbl_1_bss_10[2][3])) {
                    Hu3DModelAttrReset(lbl_1_bss_10[2][3], HU3D_MOTATTR_PAUSE);
                    Hu3DMotionTimeSet(lbl_1_bss_10[2][3], 0.0f);
                    row = 2;
                    col = 3;
                }
            } else if (pos.x >= -325.0f && pos.x < 0.0f) {
                if (Hu3DMotionEndCheck(lbl_1_bss_10[2][2])) {
                    Hu3DModelAttrReset(lbl_1_bss_10[2][2], HU3D_MOTATTR_PAUSE);
                    Hu3DMotionTimeSet(lbl_1_bss_10[2][2], 0.0f);
                    row = 2;
                    col = 2;
                }
            } else if (pos.x >= 0.0f && pos.x < 325.0f) {
                if (Hu3DMotionEndCheck(lbl_1_bss_10[2][1])) {
                    Hu3DModelAttrReset(lbl_1_bss_10[2][1], HU3D_MOTATTR_PAUSE);
                    Hu3DMotionTimeSet(lbl_1_bss_10[2][1], 0.0f);
                    row = 2;
                    col = 1;
                }
            } else if (pos.x >= 325.0f && pos.x <= 650.0f) {
                if (Hu3DMotionEndCheck(lbl_1_bss_10[2][0])) {
                    Hu3DModelAttrReset(lbl_1_bss_10[2][0], HU3D_MOTATTR_PAUSE);
                    Hu3DMotionTimeSet(lbl_1_bss_10[2][0], 0.0f);
                    row = 2;
                    col = 0;
                }
            }
        }
        if (pos.x < -640.0f && pos.x > -660.0f) {
            if (pos.z >= -650.0f && pos.z < -325.0f) {
                if (Hu3DMotionEndCheck(lbl_1_bss_10[1][3])) {
                    Hu3DModelAttrReset(lbl_1_bss_10[1][3], HU3D_MOTATTR_PAUSE);
                    Hu3DMotionTimeSet(lbl_1_bss_10[1][3], 0.0f);
                    row = 1;
                    col = 3;
                }
            } else if (pos.z >= -325.0f && pos.z < 0.0f) {
                if (Hu3DMotionEndCheck(lbl_1_bss_10[1][2])) {
                    Hu3DModelAttrReset(lbl_1_bss_10[1][2], HU3D_MOTATTR_PAUSE);
                    Hu3DMotionTimeSet(lbl_1_bss_10[1][2], 0.0f);
                    row = 1;
                    col = 2;
                }
            } else if (pos.z >= 0.0f && pos.z < 325.0f) {
                if (Hu3DMotionEndCheck(lbl_1_bss_10[1][1])) {
                    Hu3DModelAttrReset(lbl_1_bss_10[1][1], HU3D_MOTATTR_PAUSE);
                    Hu3DMotionTimeSet(lbl_1_bss_10[1][1], 0.0f);
                    row = 1;
                    col = 1;
                }
            } else if (pos.z >= 325.0f && pos.z <= 650.0f) {
                if (Hu3DMotionEndCheck(lbl_1_bss_10[1][0])) {
                    Hu3DModelAttrReset(lbl_1_bss_10[1][0], HU3D_MOTATTR_PAUSE);
                    Hu3DMotionTimeSet(lbl_1_bss_10[1][0], 0.0f);
                    row = 1;
                    col = 0;
                }
            }
        }
        else if (pos.x > 640.0f && pos.x < 660.0f) {
            if (pos.z >= -650.0f && pos.z < -325.0f) {
                if (Hu3DMotionEndCheck(lbl_1_bss_10[3][0])) {
                    Hu3DModelAttrReset(lbl_1_bss_10[3][0], HU3D_MOTATTR_PAUSE);
                    Hu3DMotionTimeSet(lbl_1_bss_10[3][0], 0.0f);
                    row = 3;
                    col = 0;
                }
            } else if (pos.z >= -325.0f && pos.z < 0.0f) {
                if (Hu3DMotionEndCheck(lbl_1_bss_10[3][1])) {
                    Hu3DModelAttrReset(lbl_1_bss_10[3][1], HU3D_MOTATTR_PAUSE);
                    Hu3DMotionTimeSet(lbl_1_bss_10[3][1], 0.0f);
                    row = 3;
                    col = 1;
                }
            } else if (pos.z >= 0.0f && pos.z < 325.0f) {
                if (Hu3DMotionEndCheck(lbl_1_bss_10[3][2])) {
                    Hu3DModelAttrReset(lbl_1_bss_10[3][2], HU3D_MOTATTR_PAUSE);
                    Hu3DMotionTimeSet(lbl_1_bss_10[3][2], 0.0f);
                    row = 3;
                    col = 2;
                }
            } else if (pos.z >= 325.0f && pos.z <= 650.0f) {
                if (Hu3DMotionEndCheck(lbl_1_bss_10[3][3])) {
                    Hu3DModelAttrReset(lbl_1_bss_10[3][3], HU3D_MOTATTR_PAUSE);
                    Hu3DMotionTimeSet(lbl_1_bss_10[3][3], 0.0f);
                    row = 3;
                    col = 3;
                }
            }
        }
        if (row >= 0 && col >= 0) {
            lbl_1_bss_8 = fn_1_9540(0x6AA, lbl_1_bss_10[row][col], 1, -1);
            fn_1_9684(-1, lbl_1_bss_10[row][col], 1, lbl_1_bss_8);
        }
    }
}

int fn_1_70FC(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    HuVecF vel;

    PSVECAdd(&a->normPos, &b->normPos, &vel);
    PSVECScale(&vel, &vel, 0.3f);
    vel.y = a->normPos.y;
    a->normPos = vel;
    lbl_1_bss_4F8[a->paramB].unk54 = (b->type != 0) ? 1 : 2;
    if (b->type == 0) {
        if (lbl_1_bss_1408[b->paramB].player->mode == 5) {
            s16 motId = (b->paramB == 0) ? 0x1E : 0x35;
            if (motId == Hu3DMotionIDGet(lbl_1_bss_1408[b->paramB].mdlId) && Hu3DMotionTimeGet(lbl_1_bss_1408[b->paramB].mdlId) >= 12.0f
                && lbl_1_bss_1408[b->paramB].player->actor->pos.y > 10.0f) {
                if (lbl_1_bss_4F8[a->paramB].unk8C == 0) {
                    s32 seNo = (a->paramB == 25) ? 0x6AE : 0x6AC;
                    lbl_1_bss_8 = fn_1_9540(seNo, lbl_1_bss_4F8[a->paramB].mdlId, 1, -1);
                    fn_1_9684(-1, lbl_1_bss_4F8[a->paramB].mdlId, 1, lbl_1_bss_8);
                }
                lbl_1_bss_4F8[a->paramB].unk54 = -1;
                lbl_1_bss_4F8[a->paramB].unk8C = 1;
                Hu3DModelScaleSet(lbl_1_bss_4F8[a->paramB].mdlId, 1.0f, 0.1f, 1.0f);
                Hu3DModelAttrSet(lbl_1_bss_4F8[a->paramB].mdlId, HU3D_MOTATTR_PAUSE);
                MgPlayerDespawnSet(lbl_1_bss_4F8[a->paramB].actor);
                lbl_1_bss_1408[b->paramB].score += (a->paramB < 25) ? 1 : 3;
            }
        }
        else if (lbl_1_bss_1408[b->paramB].player->mode == 1 || lbl_1_bss_1408[b->paramB].player->mode == 2) {
            if (a->colResult == 1) {
                lbl_1_bss_4F8[a->paramB].unk60 = -2;
            }
        }
    }
    return 1;
}

void fn_1_7490(void)
{
    s32 num = 0;
    HU3D_MODELID mdl[16];

    num += fn_1_74FC(&mdl[num]);
    MgActorColMapInit(mdl, num, num + 30);
}

void fn_1_74DC(void)
{
    fn_1_7C80();
}

s32 fn_1_74FC(HU3D_MODELID *mdlP)
{
    s32 i;
    HU3D_MODELID mdlId;
    s32 j;
    s32 num = 0;
    HU3D_MODELID hookMdlId;
    float speed;
    HuVecF posTbl[4][4] = {
        { { -555.0f, 0.0f, -730.0f }, { -185.0f, 0.0f, -730.0f }, { 185.0f, 0.0f, -730.0f }, { 555.0f, 0.0f, -730.0f } },
        { { -740.0f, 0.0f, 645.0f }, { -740.0f, 0.0f, 255.0f }, { -740.0f, 0.0f, -155.0f }, { -740.0f, 0.0f, -545.0f } },
        { { 555.0f, 0.0f, 830.0f }, { 185.0f, 0.0f, 830.0f }, { -185.0f, 0.0f, 830.0f }, { -555.0f, 0.0f, 830.0f } },
        { { 740.0f, 0.0f, -545.0f }, { 740.0f, 0.0f, -155.0f }, { 740.0f, 0.0f, 255.0f }, { 740.0f, 0.0f, 645.0f } },
    };

    for (i = 0; i < 4; i++) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(i + 0x880000, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(mdlId, 1);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelLayerSet(mdlId, 4);
        if (i == 1) {
            Hu3DModelShadowMapSet(mdlId);
        }
        if (i >= 2) {
            Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (j == 0) {
                lbl_1_bss_10[i][j] = Hu3DModelCreate(HuDataSelHeapReadNum(0x880005, HU_MEMNUM_OVL, HEAP_MODEL));
            }
            else if (j == 1) {
                lbl_1_bss_10[i][j] = Hu3DModelCreate(HuDataSelHeapReadNum(0x880004, HU_MEMNUM_OVL, HEAP_MODEL));
                if (i == 1 || i == 3) {
                    Hu3DModelScaleSet(lbl_1_bss_10[i][j], 1.1081f, 1.0f, 1.0f);
                }
            }
            else if (j == 2) {
                lbl_1_bss_10[i][j] = Hu3DModelCreate(HuDataSelHeapReadNum(0x880004, HU_MEMNUM_OVL, HEAP_MODEL));
                if (i == 1 || i == 3) {
                    Hu3DModelScaleSet(lbl_1_bss_10[i][j], 1.1081f, 1.0f, 1.0f);
                }
            }
            else if (j == 3) {
                lbl_1_bss_10[i][j] = Hu3DModelCreate(HuDataSelHeapReadNum(0x880006, HU_MEMNUM_OVL, HEAP_MODEL));
            }
            Hu3DModelPosSetV(lbl_1_bss_10[i][j], &posTbl[i][j]);
            Hu3DModelRotSet(lbl_1_bss_10[i][j], 0.0f, 90.0f * i, 0.0f);
            Hu3DModelCameraSet(lbl_1_bss_10[i][j], 1);
            Hu3DModelLayerSet(lbl_1_bss_10[i][j], 3);
            Hu3DModelAttrSet(lbl_1_bss_10[i][j], HU3D_MOTATTR_PAUSE);
        }
    }
    for (i = 0; i < 3; i++) {
        if (i < 2) {
            mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(i + 0x880007, HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
            if (i != 0) {
                lbl_1_bss_4DC = mdlId;
            }
        }
        else {
            mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x880009, HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelPosSet(mdlId, 0.0f, 150.0f, 0.0f);
            lbl_1_bss_4E0 = mdlId;
        }
        Hu3DModelCameraSet(mdlId, 1);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        *mdlP = mdlId;
        mdlP++;
        num++;
    }
    for (i = 0; i < 2; i++) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x88000A, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(mdlId, 1);
        if (i == 0) {
            Hu3DModelPosSet(mdlId, -733.379f, 0.0f, -663.62f);
        }
        else {
            Hu3DModelPosSet(mdlId, -636.62f, 0.0f, -733.379f);
        }
        Hu3DMotionTimeSet(mdlId, frandmod(180));
        speed = 1.0f + frandmod(2);
        Hu3DMotionSpeedSet(mdlId, speed);
        Hu3DModelRotSet(mdlId, 0.0f, 45.0f, 0.0f);
        Hu3DModelLayerSet(mdlId, 4);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        hookMdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x88000B, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelHookSet(mdlId, "itemhook", hookMdlId);
        Hu3DMotionSpeedSet(hookMdlId, speed);
        Hu3DModelAttrSet(hookMdlId, HU3D_MOTATTR_LOOP);
    }
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x88000D, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(mdlId, 1);
    Hu3DModelPosSet(mdlId, 700.0f, 300.0f, -680.0f);
    Hu3DModelScaleSet(mdlId, 1.5f, 1.5f, 1.5f);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x88000C, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(mdlId, 1);
    Hu3DModelPosSet(mdlId, 730.0f, 300.0f, -540.0f);
    Hu3DModelScaleSet(mdlId, 1.3f, 1.3f, 1.3f);
    return num;
}

void fn_1_7C80(void) { }


void fn_1_7C84(void) { }


void fn_1_7C88(s32 no)
{
    HuVecF fishPos;
    HuVecF playerPos;
    HuVecF diff;
    float dist;
    float mag;

    fn_1_938C(&lbl_1_bss_1398[no], 0, 0, 0, 0);
    if (MgPlayerModeAttrCheck(lbl_1_bss_1408[no].player, 2)) {
        return;
    }
    if (lbl_1_bss_1408[no].player->mode == 0 && lbl_1_bss_1398[no].unkC > 0) {
        lbl_1_bss_1398[no].unkC--;
        return;
    }
    if (lbl_1_bss_1408[no].player->actor->colGroundAttr & 0x407F) {
        if (lbl_1_bss_1408[no].player->mode != 5) {
            if (lbl_1_bss_1398[no].unk8 == 0) {
                lbl_1_bss_1398[no].unk10 = fn_1_93A0(no);
                lbl_1_bss_1398[no].unk8 = 15;
            }
            else {
                lbl_1_bss_1398[no].unk8--;
            }
        }
        playerPos = lbl_1_bss_1408[no].player->actor->pos;
        fishPos = lbl_1_bss_4F8[lbl_1_bss_1398[no].unk10].actor->pos;
        playerPos.y = fishPos.y = 0.0f;
        PSVECSubtract(&fishPos, &playerPos, &diff);
        lbl_1_bss_1398[no].unk30 = 180.0 * (atan2(diff.x, diff.z) / M_PI);
        if (lbl_1_bss_1408[no].player->mode != 5 && !MgPlayerModeAttrCheck(lbl_1_bss_1408[no].player, 1)) {
            dist = PSVECMag(&diff);
            if (lbl_1_bss_1398[no].unk0 == 3) {
                mag = 56.0f;
                fn_1_938C(&lbl_1_bss_1398[no], mag * sin(M_PI * lbl_1_bss_1398[no].unk30 / 180.0), mag * -cos(M_PI * lbl_1_bss_1398[no].unk30 / 180.0), 0, 0);
                if (dist < 100.0f) {
                    MGPLAYER *player = lbl_1_bss_1408[no].player;
                    MgActorVelYSet(player->actor, (player->actor->gravity) ? player->actor->gravity + player->actor->gravity * ((-1.0f + sqrtf(1.0f + 8.0f * ((100.0f * 180.0f) / player->actor->gravity))) / 2.0f) : 0.0f);
                }
            }
            else if (lbl_1_bss_1398[no].unk0 == 2) {
                mag = 46.0f;
                fn_1_938C(&lbl_1_bss_1398[no], mag * sin(M_PI * lbl_1_bss_1398[no].unk30 / 180.0), mag * -cos(M_PI * lbl_1_bss_1398[no].unk30 / 180.0), 0, 0);
                if (dist < 110.0f) {
                    MGPLAYER *player = lbl_1_bss_1408[no].player;
                    MgActorVelYSet(player->actor, (player->actor->gravity) ? player->actor->gravity + player->actor->gravity * ((-1.0f + sqrtf(1.0f + 8.0f * ((100.0f * 200.0f) / player->actor->gravity))) / 2.0f) : 0.0f);
                }
            }
            else if (lbl_1_bss_1398[no].unk0 == 1) {
                mag = 46.0f;
                fn_1_938C(&lbl_1_bss_1398[no], mag * sin(M_PI * lbl_1_bss_1398[no].unk30 / 180.0), mag * -cos(M_PI * lbl_1_bss_1398[no].unk30 / 180.0), 0, 0);
                if (dist < 110.0f) {
                    MGPLAYER *player = lbl_1_bss_1408[no].player;
                    MgActorVelYSet(player->actor, (player->actor->gravity) ? player->actor->gravity + player->actor->gravity * ((-1.0f + sqrtf(1.0f + 8.0f * ((100.0f * 200.0f) / player->actor->gravity))) / 2.0f) : 0.0f);
                }
            }
            else {
                mag = 41.0f;
                fn_1_938C(&lbl_1_bss_1398[no], mag * sin(M_PI * lbl_1_bss_1398[no].unk30 / 180.0), mag * -cos(M_PI * lbl_1_bss_1398[no].unk30 / 180.0), 0, 0);
                if (dist < 130.0f) {
                    MGPLAYER *player = lbl_1_bss_1408[no].player;
                    MgActorVelYSet(player->actor, (player->actor->gravity) ? player->actor->gravity + player->actor->gravity * ((-1.0f + sqrtf(1.0f + 8.0f * ((100.0f * 220.0f) / player->actor->gravity))) / 2.0f) : 0.0f);
                }
            }
        }
        if (lbl_1_bss_1408[no].player->actor->colGroundAttr & 0xBF80) {
            lbl_1_bss_1398[no].unk8 = 0;
        }
    }
    else if (!MgPlayerModeAttrCheck(lbl_1_bss_1408[no].player, 0xC)) {
        if (lbl_1_bss_1398[no].unk0 == 3) {
            if (lbl_1_bss_1408[no].player->actor->pos.y > 80.0f) {
                fn_1_938C(&lbl_1_bss_1398[no], 56.0 * sin(M_PI * lbl_1_bss_1398[no].unk30 / 180.0), 56.0 * -cos(M_PI * lbl_1_bss_1398[no].unk30 / 180.0), 0, 0);
                if (lbl_1_bss_1408[no].player->actor->pos.y > 120.0f) {
                    fn_1_938C(&lbl_1_bss_1398[no], 56.0 * sin(M_PI * lbl_1_bss_1398[no].unk30 / 180.0), 56.0 * -cos(M_PI * lbl_1_bss_1398[no].unk30 / 180.0), 0x100, 0);
                    lbl_1_bss_1398[no].unk8 = 0;
                    lbl_1_bss_1398[no].unkC = 0;
                }
            }
        }
        else if (lbl_1_bss_1398[no].unk0 == 2) {
            if (lbl_1_bss_1408[no].player->actor->pos.y > 85.0f) {
                fn_1_938C(&lbl_1_bss_1398[no], 56.0 * sin(M_PI * lbl_1_bss_1398[no].unk30 / 180.0), 56.0 * -cos(M_PI * lbl_1_bss_1398[no].unk30 / 180.0), 0, 0);
                if (lbl_1_bss_1408[no].player->actor->pos.y > 120.0f) {
                    fn_1_938C(&lbl_1_bss_1398[no], 56.0 * sin(M_PI * lbl_1_bss_1398[no].unk30 / 180.0), 56.0 * -cos(M_PI * lbl_1_bss_1398[no].unk30 / 180.0), 0x100, 0);
                    lbl_1_bss_1398[no].unk8 = 0;
                    lbl_1_bss_1398[no].unkC = 0;
                }
            }
        }
        else if (lbl_1_bss_1398[no].unk0 == 1) {
            if (lbl_1_bss_1408[no].player->actor->pos.y > 90.0f) {
                fn_1_938C(&lbl_1_bss_1398[no], 56.0 * sin(M_PI * lbl_1_bss_1398[no].unk30 / 180.0), 56.0 * -cos(M_PI * lbl_1_bss_1398[no].unk30 / 180.0), 0, 0);
                if (lbl_1_bss_1408[no].player->actor->pos.y > 120.0f) {
                    fn_1_938C(&lbl_1_bss_1398[no], 56.0 * sin(M_PI * lbl_1_bss_1398[no].unk30 / 180.0), 56.0 * -cos(M_PI * lbl_1_bss_1398[no].unk30 / 180.0), 0x100, 0);
                    lbl_1_bss_1398[no].unk8 = 0;
                    lbl_1_bss_1398[no].unkC = 15;
                }
            }
        }
        else {
            if (lbl_1_bss_1408[no].player->actor->pos.y > 150.0f) {
                fn_1_938C(&lbl_1_bss_1398[no], 56.0 * sin(M_PI * lbl_1_bss_1398[no].unk30 / 180.0), 56.0 * -cos(M_PI * lbl_1_bss_1398[no].unk30 / 180.0), 0, 0);
                if (lbl_1_bss_1408[no].player->actor->pos.y > 170.0f) {
                    fn_1_938C(&lbl_1_bss_1398[no], 56.0 * sin(M_PI * lbl_1_bss_1398[no].unk30 / 180.0), 56.0 * -cos(M_PI * lbl_1_bss_1398[no].unk30 / 180.0), 0x100, 0);
                    lbl_1_bss_1398[no].unk8 = 0;
                    lbl_1_bss_1398[no].unkC = 30;
                }
            }
        }
    }
    MgPlayerPadSet(lbl_1_bss_1408[no].player, lbl_1_bss_1398[no].stkX, lbl_1_bss_1398[no].stkY, lbl_1_bss_1398[no].btnDown, lbl_1_bss_1398[no].btn);
}

void fn_1_938C(M758_COM *com, s32 stkX, s32 stkY, s32 btnDown, s32 btn)
{
    com->stkX = stkX;
    com->stkY = stkY;
    com->btnDown = btnDown;
    com->btn = btn;
}

s32 fn_1_93A0(s32 no)
{
    HuVecF fishPos;
    HuVecF playerPos;
    HuVecF diff;
    s32 i;
    s32 count;
    s32 nearest;
    float dist;
    float minDist;

    nearest = 0;
    playerPos = lbl_1_bss_1408[no].player->actor->pos;
    playerPos.y = 0.0f;
    count = 0;
    for (i = 0; i < lbl_1_bss_4F4; i++) {
        if (lbl_1_bss_4F8[i].unk4C >= 0 && lbl_1_bss_4F8[i].unk8C != 1 && lbl_1_bss_4F8[i].unk88 != 0) {
            fishPos = lbl_1_bss_4F8[i].actor->pos;
            fishPos.y = 0.0f;
            PSVECSubtract(&fishPos, &playerPos, &diff);
            dist = PSVECMag(&diff);
            if (count == 0) {
                minDist = dist;
                nearest = i;
                count = 1;
            }
            else if (dist < minDist) {
                minDist = dist;
                nearest = i;
                count++;
            }
        }
    }
    return nearest;
}

s32 fn_1_9540(s32 seNo, s16 mdlId, s16 camNo, s32 seId)
{
    HuVecF pos;
    HuVecF pos2d;
    float scale;
    float x;
    s32 id;
    s32 panMin = 48;
    s16 pan;
    s32 panMax = 80;

    scale = 576.0f / (panMax - panMin);
    pos = Hu3DData[mdlId].pos;
    Hu3D3Dto2D(&pos, camNo, &pos2d);
    x = pos2d.x;
    pan = panMin + (s32)(x / scale);
    if (pan < panMin) {
        pan = panMin;
    }
    if (pan > panMax) {
        pan = panMax;
    }
    if (seNo == -1) {
        id = seId;
    }
    else {
        id = HuAudFXPlay(seNo);
    }
    HuAudFXPanning(id, pan);
    return id;
}

s32 fn_1_9684(s32 seNo, s16 mdlId, s16 camNo, s32 seId)
{
    HuVecF pos;
    HuVecF pos2d;
    float scale;
    float y;
    s32 id;
    s32 volMin = 104;
    s16 vol;
    s32 volMax = 127;

    scale = 480.0f / (volMax - volMin);
    pos = Hu3DData[mdlId].pos;
    Hu3D3Dto2D(&pos, camNo, &pos2d);
    y = pos2d.y;
    vol = volMin + (s32)(y / scale);
    if (vol < volMin) {
        vol = volMin;
    }
    if (vol > volMax) {
        vol = volMax;
    }
    if (seNo == -1) {
        id = seId;
    }
    else {
        id = HuAudFXPlay(seNo);
    }
    HuAudFXVolSet(id, vol);
    return id;
}

void fn_1_97C8(void)
{
    HuPrcVSleep();
}
