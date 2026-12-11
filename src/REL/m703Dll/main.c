#include "REL/m703Dll.h"
#include "math.h"
#include "stdio.h"
#include "game/pad.h"
#include "game/wipe.h"
#include "game/flag.h"
#include "game/hsfex.h"
#include "game/mg/actman.h"

typedef struct M703_PLAYER_s {
    s32 no; // 0x00
    s32 unk4; // 0x04
    s32 charNo; // 0x08
    s32 unkC; // 0x0C
    s32 mdlId; // 0x10
    s32 unk14; // 0x14
    s32 unk18; // 0x18
    s32 unk1C; // 0x1C
    s32 unk20; // 0x20
    s32 unk24; // 0x24
    s32 unk28; // 0x28
    s32 unk2C; // 0x2C
    s32 unk30; // 0x30
    HuVecF pos; // 0x34
    HuVecF unk40; // 0x40
    HuVecF unk4C; // 0x4C
    HuVecF unk58; // 0x58
    s32 unk64; // 0x64
    s32 unk68; // 0x68
    float unk6C; // 0x6C
    float unk70; // 0x70
    float unk74; // 0x74
    float unk78; // 0x78
    float unk7C; // 0x7C
    float unk80; // 0x80
    float unk84; // 0x84
    float unk88; // 0x88
    float unk8C[4]; // 0x8C
    float unk9C; // 0x9C
    s16 unkA0; // 0xA0
    s16 unkA2; // 0xA2
    s32 unkA4; // 0xA4
    s16 unkA8; // 0xA8
    s16 unkAA; // 0xAA
} M703_PLAYER;

typedef struct M703_HURDLE_s {
    s32 unk0; // 0x00
    s32 unk4; // 0x04
    u8 unk8[0x28]; // 0x08
    float z; // 0x30
    u8 unk34[0x18]; // 0x34
} M703_HURDLE; // size 0x4C

typedef struct M703_RECORD_s {
    s32 num; // 0x00
    float a[3]; // 0x04
    float b[3]; // 0x10
    s32 unk1C; // 0x1C
    s16 unk20; // 0x20
} M703_RECORD; // size 0x24

typedef struct M703_GAME_s {
    s32 unk0;
    s32 unk4;
    float speed;
} M703_GAME;

typedef struct M703_MODEL_s {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s16 mdlId;
} M703_MODEL; // size 0x10

typedef struct M703_UNKB90_s {
    u8 unk0[0x14];
    s16 mdlId;
    s16 unk16;
} M703_UNKB90; // size 0x18

#define FLT_TO_RATE (1.0f / 60.0f)

extern M703_HURDLE lbl_1_bss_210[32];
extern M703_RECORD lbl_1_bss_D0[7];
extern M703_GAME lbl_1_bss_C1C;
extern MGPLAYER *lbl_1_bss_C28[4];
extern OMOBJ *lbl_1_bss_C38;
extern s32 lbl_1_bss_C58;
extern s32 lbl_1_bss_1CC;
extern s32 lbl_1_bss_4;
extern s32 lbl_1_bss_C;
extern s32 lbl_1_bss_0;
extern s32 lbl_1_bss_8;
extern s32 lbl_1_bss_1C;
extern s32 lbl_1_bss_20;
extern s32 lbl_1_bss_24;
extern s32 lbl_1_bss_28;
extern OMOBJ *lbl_1_bss_C3C[4];
extern M703_MODEL lbl_1_bss_1D0[4];
extern M703_UNKB90 lbl_1_bss_B90[4];
extern s32 lbl_1_bss_BF0[4];
extern HuVecF lbl_1_data_74[4];
extern HuVecF lbl_1_data_A4[4];
extern s32 lbl_1_data_14C;
extern s32 lbl_1_data_180;
extern s32 lbl_1_data_184;
extern s32 lbl_1_data_188;
extern s32 lbl_1_data_18C;

void fn_1_22F8(OMOBJ *obj);
void fn_1_1AFC(OMOBJ *obj);
void fn_1_1484(OMOBJ *obj);
void fn_1_2064(OMOBJ *obj);

float lbl_1_data_0[4] = { -300.0f, -100.0f, 100.0f, 300.0f };
float lbl_1_data_10[4] = { -1100.0f, -1100.0f, -1100.0f, -1100.0f };
OM_CAMERA_VIEW lbl_1_data_20[3] = {
    { { 0.0f, 275.0f, 0.0f }, { -4.6825f, 1.5625f, 0.0f }, 1500.0f },
    { { 325.0f, 400.0f, 0.0f }, { -38.1575f, 40.4375f, 0.0f }, 3725.0f },
    { { -300.0f, 100.0f, -435.0f }, { -17.1875f, 90.0f, 0.0f }, 2375.0f },
};

void fn_1_A0(void)
{
    Center.x += 25.0 * (((HuPadBtn[0] & PAD_BUTTON_RIGHT) != 0) - ((HuPadBtn[0] & PAD_BUTTON_LEFT) != 0));
    Center.y += 25.0 * (((HuPadBtn[0] & PAD_BUTTON_UP) != 0) - ((HuPadBtn[0] & PAD_BUTTON_DOWN) != 0));
    CZoom += 25.0 * (((HuPadBtn[0] & PAD_BUTTON_X) != 0) - ((HuPadBtn[0] & PAD_BUTTON_Y) != 0));
    CRot.y += HuPadSubStkX[0] / 32.0;
    CRot.x += HuPadSubStkY[0] / -32.0;
}

void fn_1_314(s32 no)
{
    CZoom = lbl_1_data_20[no].zoom;
    Center.x = lbl_1_data_20[no].center.x;
    Center.y = lbl_1_data_20[no].center.y;
    Center.z = lbl_1_data_20[no].center.z;
    CRot.x = lbl_1_data_20[no].rot.x;
    CRot.y = lbl_1_data_20[no].rot.y;
    CRot.z = lbl_1_data_20[no].rot.z;
}

void fn_1_3F8(s32 no)
{
    omCameraViewMove(&lbl_1_data_20[no], 60, 3);
}

static inline void fn_1_VelUpdate(M703_PLAYER *work, MGPLAYER *player)
{
    int mesh;
    HuVecF pos;

    MgActorPosGet(player->actor, &pos);
    work->pos = pos;
    if (work->unk14 != 0 || (pos.y > -1000.0 && pos.y <= 1.0)) {
        player->actor->vel.z = FLT_TO_RATE * (100.0 * (lbl_1_bss_C1C.speed + ((work->unk24 != 0) ? 0.5 : 0.0)));
    }
    else {
        player->actor->vel.z = 0.0f;
    }
    if (MgActorModeSet(player->actor, &mesh) && mesh != 0 && mesh != 1 && mesh != 0x42U) {
        player->actor->vel.z = FLT_TO_RATE * (100.0f * lbl_1_bss_C1C.speed);
        if ((mesh - 2) % 2 == 0) {
            work->unk14 = 0;
        }
        else {
            work->unk14 = 1;
        }
    }
}

void fn_1_438(M703_PLAYER *work, MGPLAYER *player)
{
    fn_1_VelUpdate(work, player);
}

double exp(double x);

static inline float fn_1_Sigmoid(float x)
{
    return 1.0 / (1.0 + exp(-x));
}

void fn_1_5FC(M703_PLAYER *work, MGPLAYER *player)
{
    float v;
    float lo;
    float hi;
    float dist;
    float sig;
    float sig2;
    float ax;
    float ay;
    s32 i;
    s32 stkX;
    s32 stkY;
    s32 sinV;
    s32 cosV;
    s32 btnDown;
    s32 btn;
    s32 flag;
    float arrA[8];
    float arrB[8];
    HuVecF pos;

    sinV = 56.0 * sin(M_PI * CRot.y / 180.0);
    cosV = 56.0 * cos(M_PI * CRot.y / 180.0);
    stkX = 0;
    stkY = 0;
    btnDown = 0;
    btn = 0;
    MgActorPosGet(player->actor, &pos);
    work->pos = pos;
    if (work->unk24 != 0) {
        stkX = 0;
        stkY = 0;
        btnDown = 0;
        btn = 0;
        return;
    }
    work->unk6C = 2000.0f;
    for (i = 0; i < 32; i++) {
        if (i % 4 == 0) {
            arrA[i / 4] = lbl_1_data_10[work->no];
            arrB[i / 4] = -1.0 * lbl_1_data_10[work->no];
        }
        if (lbl_1_bss_210[i].unk0) {
            dist = work->pos.z - lbl_1_bss_210[i].z;
            if (i % 4 == 0) {
                arrA[i / 4] = -(double)lbl_1_bss_210[i].z;
            }
            if (dist > 0.0 && dist < work->unk6C) {
                work->unk6C = dist;
                flag = lbl_1_bss_210[i].unk4 ? 1 : 0;
            }
        }
    }
    if (0.0 == player->actor->velY) {
        if (lbl_1_bss_C1C.speed < 8.0) {
            float x;
            float y;
            sig = fn_1_Sigmoid(4.0 * (pos.z + work->unk70) / work->unk70);
            x = sinV * sig;
            y = cosV * sig;
            stkX = x;
            stkY = y;
        }
        else {
            stkX = sinV;
            stkY = cosV;
        }
        work->unkA0++;
    }
    if (player->actor->velY < 0.0) {
        if (lbl_1_bss_C1C.speed < 6.0) {
            float x;
            float y;
            sig2 = fn_1_Sigmoid(4.0 * (pos.z + work->unk70) / work->unk70);
            x = sinV * sig2;
            y = cosV * sig2;
            stkX = x;
            stkY = y;
        }
        else if ((work->unk68 == 2 || work->unk68 == 3) && 6.0 <= lbl_1_bss_C1C.speed && lbl_1_bss_C1C.speed < 8.0) {
            v = work->unk6C;
            hi = work->unk74 + work->unk78;
            lo = work->unk74 - work->unk78 / 3.0f;
            if (v > hi) {
                v = hi;
            }
            if (v < lo) {
                v = lo;
            }
            ax = 2.0 * sinV / (hi - lo) * (v - lo) - sinV;
            ay = 2.0 * cosV / (hi - lo) * (v - lo) - cosV;
            stkX = (ax < 0.0f) ? 0.0f : ax;
            stkY = (ay < 0.0f) ? 0.0f : ay;
        }
        else if (flag) {
            stkX = 0;
            stkY = 0;
        }
        else {
            stkX = sinV / 4;
            stkY = cosV / 4;
        }
    }
    if (player->actor->velY > 0.0) {
        stkX = sinV / ((1.0 + lbl_1_bss_C1C.speed) / 2.0);
        stkY = cosV / ((1.0 + lbl_1_bss_C1C.speed) / 2.0);
        if (work->unk9C >= work->unk8C[(lbl_1_bss_C1C.speed <= 8.0) ? 2 : 1]) {
            btnDown = btn = 0;
            work->unk9C = 0.0f;
            work->unkA0 = 0;
        }
        else {
            btnDown = btn = PAD_BUTTON_A;
            work->unk9C += 1.0f;
        }
    }
    if (0.0 == player->actor->velY) {
        if (work->unk6C < work->unk74
            || ((work->unk68 == 0 || work->unk68 == 1) && work->pos.z > -20.0 + 20.0 * frandf() && work->unkA0 >= 180)) {
            if (!work->unkA4 || work->unkA0 >= work->unkAA) {
                work->unk9C = 1.0f;
                btn = btnDown = PAD_BUTTON_A;
                work->unkA0 = 0;
            }
        }
    }
    MgPlayerPadSet(player, stkX, stkY, btnDown | (HuPadBtnDown[player->padNo] & ~PAD_BUTTON_A), btn | (HuPadBtn[player->padNo] & ~PAD_BUTTON_A));
}

void fn_1_104C(OMOBJ *obj)
{
    M703_PLAYER *work = obj->data;
    MGPLAYER *player = lbl_1_bss_C28[work->no];
    HuVecF pos;

    lbl_1_bss_1CC = MgSeqModeGet();
    lbl_1_bss_4 = MgSeqFrameNoGet();
    if (lbl_1_bss_1CC == 2) {
        MgPlayerAttrSet(player, 1);
        if (lbl_1_bss_4 == 140) {
            lbl_1_bss_C1C.speed = 4.0f;
            lbl_1_bss_C1C.unk0 = 1;
            Hu3DMotionSpeedSet(lbl_1_bss_C38->mdlId[6], lbl_1_bss_C1C.speed);
            if (work->no == 0 && lbl_1_bss_D0[4].num < 3) {
                lbl_1_bss_D0[4].a[lbl_1_bss_D0[4].num] = 0.0f;
                lbl_1_bss_D0[4].b[lbl_1_bss_D0[4].num] = 0.0f;
                lbl_1_bss_D0[4].num++;
            }
        }
        if (lbl_1_bss_4 >= 0 && lbl_1_bss_4 < 140) {
            MgActorColMapMaskSet(1, 0);
        }
        else if (lbl_1_bss_4 == 140) {
            MgActorColMapMaskSet(1, -1);
            CharMotionShiftSet(player->charNo, player->omObj->mtnId[2], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
        }
        else if (lbl_1_bss_4 > 140 && lbl_1_bss_4 < 230) {
            MgActorPosGet(player->actor, &pos);
            if (pos.z > -350.0f) {
                pos.z -= 7.4074077937338085;
                MgActorPosSetRaw(player->actor, &pos);
            }
        }
        else if (lbl_1_bss_4 == 230) {
            CharMotionShiftSet(player->charNo, player->omObj->mtnId[0], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
            MgPlayerModeSet(player, 1);
        }
    }
    else if (lbl_1_bss_1CC == 3) {
        if (0.0 == player->actor->velY) {
            MgPlayerPadSet(player, 0, 0, 0, 0);
            if (player->omObj->mtnId[4] == Hu3DMotionIDGet(obj->mdlId[0]) && 6.0f == Hu3DMotionTimeGet(obj->mdlId[0])) {
                CharMotionShiftSet(player->charNo, player->omObj->mtnId[2], 16.0f, 16.0f, HU3D_MOTATTR_LOOP);
                MgActorPosGet(player->actor, &work->unk4C);
                MgPlayerDespawn(player);
            }
        }
    }
    else if (lbl_1_bss_1CC == 5) {
        if (lbl_1_bss_4 == 0) {
            CharMotionShiftSet(player->charNo, player->omObj->mtnId[0], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
            MgPlayerSpawn(player, &work->unk4C);
            MgPlayerAttrReset(player, 1);
            obj->objFunc = fn_1_22F8;
        }
    }
}

void fn_1_1484(OMOBJ *obj)
{
    s32 lane;
    u32 elapsed;
    u32 len;
    u32 start;
    u32 end;
    M703_PLAYER *work = obj->data;
    MGPLAYER *player = lbl_1_bss_C28[work->no];
    float dx;
    float dy;
    HuVecF pos;

    MgActorPosGet(player->actor, &pos);
    lbl_1_bss_1CC = MgSeqModeGet();
    lbl_1_bss_4 = MgSeqFrameNoGet();
    if (!work->unk24) {
        work->unk24 = 1;
        omVibrate(work->no, 20, 7, 3);
        work->unk28 = lbl_1_bss_C;
        lbl_1_bss_C++;
        work->unk30 = lbl_1_data_14C;
        work->unk1C = 0;
        Hu3DModelAttrReset(work->mdlId, 1);
        Hu3DModelShadowReset(work->mdlId);
        MgPlayerModeSet(player, 6);
        if (lbl_1_bss_C58) {
            fn_1_8154(work->no);
        }
    }
    else {
        if (pos.y < -1000.0) {
            HuVecF vel = { 0.0f, 0.0f, 0.0f };
            MgActorVelSet(player->actor, &vel);
            MgActorGravitySet(player->actor, 0.0f);
            MgActorVelYSet(player->actor, 0.0f);
            MgActorPosSet(player->actor, &lbl_1_data_74[work->unk28]);
            MgActorRotYSet(player->actor, 90.0f);
            Hu3DModelAttrSet(lbl_1_bss_B90[work->no].mdlId, 1);
            lbl_1_bss_BF0[0] = 1;
            if (lbl_1_bss_D0[2].num < 3) {
                lbl_1_bss_D0[2].a[lbl_1_bss_D0[2].num] = 0.0f;
                lbl_1_bss_D0[2].b[lbl_1_bss_D0[2].num] = 0.0f;
                lbl_1_bss_D0[2].num++;
            }
        }
        else if (Hu3DMotionIDGet(work->mdlId) == player->omObj->mtnId[13]) {
            CharModelCryCreate(work->charNo, 1.0f, 1.0f);
        }
        if (!work->unk2C) {
            HuVecF jumpPos;
            start = work->unk30 + 120;
            end = 24.0 + start;
            len = end - start;
            elapsed = lbl_1_data_14C - start;
            dx = lbl_1_data_A4[0].x - lbl_1_data_74[0].x;
            dy = lbl_1_data_A4[0].y - lbl_1_data_74[0].y;
            jumpPos.x = lbl_1_data_74[0].x + dx * ((float)elapsed / (float)len);
            jumpPos.y = lbl_1_data_A4[0].y - dy * cos(M_PI * ((float)elapsed * (90.0f / (float)len)) / 180.0);
            jumpPos.z = pos.z;
            if (elapsed == 0) {
                CharMotionSet(player->charNo, player->omObj->mtnId[14]);
                Hu3DModelShadowSet(work->mdlId);
            }
            else if (elapsed == 1) {
                lane = 0;
                if (jumpPos.z == lbl_1_data_A4[0].z) {
                    lane = 0;
                }
                else if (jumpPos.z == lbl_1_data_A4[1].z) {
                    lane = 1;
                }
                else if (jumpPos.z == lbl_1_data_A4[2].z) {
                    lane = 2;
                }
                else {
                    lane = 3;
                }
                lbl_1_bss_1D0[lane].unk0 = 1;
                Hu3DMotionSpeedSet(lbl_1_bss_1D0[lane].mdlId, 1.0f);
                Hu3DMotionTimeSet(lbl_1_bss_1D0[lane].mdlId, 0.0f);
                Hu3DModelAttrReset(lbl_1_bss_1D0[lane].mdlId, 0x40000002);
                if (lbl_1_bss_D0[3].num < 3) {
                    lbl_1_bss_D0[3].a[lbl_1_bss_D0[3].num] = 0.0f;
                    lbl_1_bss_D0[3].b[lbl_1_bss_D0[3].num] = 0.0f;
                    lbl_1_bss_D0[3].num++;
                }
            }
            else if (elapsed < len) {
                MgActorPosSet(player->actor, &jumpPos);
            }
            else if (elapsed == len) {
                CharModelLandDustCreate(player->charNo, &jumpPos);
                work->unk2C = 1;
            }
        }
    }
    if (lbl_1_bss_1CC == 7 && work->unk2C) {
        obj->objFunc = fn_1_1AFC;
    }
}

void fn_1_1AFC(OMOBJ *obj)
{
    M703_PLAYER *work = obj->data;
    MGPLAYER *player = lbl_1_bss_C28[work->no];

    lbl_1_bss_1CC = MgSeqModeGet();
    lbl_1_bss_4 = MgSeqFrameNoGet();
    if (!lbl_1_bss_C58) {
        if (lbl_1_bss_1CC == 7 && lbl_1_bss_4 == 120) {
            player->actor->rotY = 90.0f;
            if (lbl_1_bss_C != 4) {
                CharMotionSet(player->charNo, player->omObj->mtnId[0]);
            }
        }
        if (lbl_1_bss_1CC == 8 && lbl_1_bss_4 == 0 && lbl_1_bss_8) {
            if (work->unk24) {
                CharMotionShiftSet(player->charNo, player->omObj->mtnId[6], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
            }
            else {
                CharMotionShiftSet(player->charNo, player->omObj->mtnId[5], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
            }
        }
    }
}

#define FLASH_FUNC(name, idx, counter, maxCount) \
    void name(void) \
    { \
        M703_PLAYER *work = lbl_1_bss_C3C[idx]->data; \
        if (counter >= maxCount) { \
            counter = 0; \
            work->unk18 = 0; \
            Hu3DModelAttrReset(work->mdlId, 1); \
            HuPrcEnd(); \
        } \
        else { \
            work->unk14 = 0; \
            if (counter % 2 == 0) { \
                Hu3DModelAttrSet(work->mdlId, 1); \
            } \
            else { \
                Hu3DModelAttrReset(work->mdlId, 1); \
            } \
            counter++; \
        } \
        HuPrcVSleep(); \
    }

FLASH_FUNC(fn_1_1C94, 0, lbl_1_bss_1C, lbl_1_data_180)
FLASH_FUNC(fn_1_1D88, 1, lbl_1_bss_20, lbl_1_data_184)
FLASH_FUNC(fn_1_1E7C, 2, lbl_1_bss_24, lbl_1_data_188)
FLASH_FUNC(fn_1_1F70, 3, lbl_1_bss_28, lbl_1_data_18C)

void fn_1_2064(OMOBJ *obj)
{
    M703_PLAYER *work = obj->data;
    MGPLAYER *player = lbl_1_bss_C28[work->no];
    HuVecF pos;

    MgActorPosGet(player->actor, &pos);
    lbl_1_bss_1CC = MgSeqModeGet();
    lbl_1_bss_4 = MgSeqFrameNoGet();
    fn_1_VelUpdate(work, player);
    if (lbl_1_bss_1CC == 5 && work->unk64) {
        fn_1_5FC(work, player);
    }
    if (!work->unk24 && pos.z > 200.0) {
        obj->objFunc = fn_1_1484;
    }
    else {
        if (!work->unk1C) {
            MgPlayerModeSet(player, 7);
        }
        work->unk1C++;
    }
}

void fn_1_22F8(OMOBJ *obj)
{
    M703_PLAYER *work = obj->data;
    MGPLAYER *player = lbl_1_bss_C28[work->no];
    HuVecF pos;

    MgActorPosGet(player->actor, &pos);
    lbl_1_bss_1CC = MgSeqModeGet();
    if (lbl_1_bss_0) {
        Hu3DModelAttrReset(obj->mdlId[0], 1);
        work->unk1C = 0;
        work->unk14 = 0;
        obj->objFunc = fn_1_1AFC;
        return;
    }
    if ((lbl_1_bss_1CC == 5 || lbl_1_bss_1CC == 6) && !work->unk24) {
        fn_1_VelUpdate(work, player);
    }
    if (lbl_1_bss_1CC == 5 && work->unk64) {
        fn_1_5FC(work, player);
    }
    if (work->unk14 && !work->unk18) {
        obj->objFunc = fn_1_2064;
    }
    else if (!work->unk24 && lbl_1_bss_1CC != 2 && pos.y < -75.0f && pos.z > 0.0) {
        obj->objFunc = fn_1_1484;
    }
    else if (1.0f == player->timer && 0.0f == player->actor->velY && lbl_1_bss_1CC == 5 && (player->actor->colGroundAttr & 1)
        && 1.0f != player->actor->colNorm.y) {
        player->actor->colNorm.x = 0.0f;
        player->actor->colNorm.y = 1.0f;
        player->actor->colNorm.z = 0.0f;
    }
}
