#include "REL/m780Dll.h"
#include "math.h"
#include "game/flag.h"
#include "game/mg/seqman.h"

typedef struct M780_SOUND_s {
    s32 num; // 0x00
    float x[8]; // 0x04
    float z[8]; // 0x24
    s32 seNo; // 0x44
} M780_SOUND; // Size 0x48

void fn_1_5CA8(s16 mode, s16 frameNo);
void fn_1_5CC8(s16 mode, s16 frameNo);
void fn_1_5EE4(s16 mode, s16 frameNo);
void fn_1_5F24(s16 mode, s16 frameNo);
void fn_1_5F28(s16 mode, s16 frameNo);
void fn_1_5F68(s16 mode, s16 frameNo);
void fn_1_5F6C(s16 mode, s16 frameNo);
void fn_1_5F70(s16 mode, s16 frameNo);
void fn_1_5FA0(s16 mode, s16 frameNo);

MGSEQ_PARAM lbl_1_data_0 = { 0, 0, fn_1_5CA8, fn_1_5CC8, fn_1_5EE4, fn_1_5F24, fn_1_5F28, fn_1_5F68, fn_1_5F6C, fn_1_5F70, fn_1_5FA0 };
s32 lbl_1_data_28[8] = { 0 };
HuVecF lbl_1_data_48 = { 0.0f, 5000.0f, 0.0f };
HuVecF lbl_1_data_54 = { -0.1f, -1.0f, -0.4f };
u32 lbl_1_data_60[12] = {
    DATA_MAKE_NUM(0xAF, 0), DATA_MAKE_NUM(0x4E, 0), DATA_MAKE_NUM(0xE0, 0), DATA_MAKE_NUM(0x10C, 0),
    DATA_MAKE_NUM(0x104, 0), DATA_MAKE_NUM(0x23, 0), DATA_MAKE_NUM(0xFD, 0), DATA_MAKE_NUM(0x47, 0),
    DATA_MAKE_NUM(0xED, 0), DATA_MAKE_NUM(0x40, 0), DATA_MAKE_NUM(0x1C, 0), DATA_MAKE_NUM(0x39, 0),
};
u32 lbl_1_data_90[12] = {
    DATA_MAKE_NUM(0x9E, 0x00), DATA_MAKE_NUM(0x9E, 0x01), DATA_MAKE_NUM(0x9E, 0x02), DATA_MAKE_NUM(0x9E, 0x03),
    DATA_MAKE_NUM(0x9E, 0x04), DATA_MAKE_NUM(0x9E, 0x05), DATA_MAKE_NUM(0x9E, 0x06), DATA_MAKE_NUM(0x9E, 0x07),
    DATA_MAKE_NUM(0x9E, 0x08), DATA_MAKE_NUM(0x9E, 0x09), DATA_MAKE_NUM(0x9E, 0x0A), DATA_MAKE_NUM(0x9E, 0x0B),
};
HuVecF lbl_1_data_C0[8] = {
    { -700.0f, 0.0f, 0.0f },
    { -500.0f, 0.0f, 0.0f },
    { -300.0f, 0.0f, 0.0f },
    { -100.0f, 0.0f, 0.0f },
    { 100.0f, 0.0f, 0.0f },
    { 300.0f, 0.0f, 0.0f },
    { 500.0f, 0.0f, 0.0f },
    { 700.0f, 0.0f, 0.0f },
};

#define M780_MOT(dir) { DATA_MAKE_NUM(dir, 0x00), DATA_MAKE_NUM(dir, 0x06), DATA_MAKE_NUM(dir - 6, 0x31) }

u32 lbl_1_data_120[12][3] = {
    M780_MOT(0xB0),
    M780_MOT(0x4F),
    M780_MOT(0xE1),
    M780_MOT(0x10D),
    M780_MOT(0x105),
    M780_MOT(0x24),
    M780_MOT(0xFE),
    M780_MOT(0x48),
    M780_MOT(0xEE),
    M780_MOT(0x41),
    M780_MOT(0x1D),
    M780_MOT(0x3A),
};
float lbl_1_data_1B0[4] = { 25.0f, 35.0f, 40.0f, 40.0f };
float lbl_1_data_1C0[4] = { 95.0f, 95.0f, 95.0f, 95.0f };
float lbl_1_data_1D0[8][2] = {
    { 100.0f, 414.0f },
    { 100.0f, 364.0f },
    { 100.0f, 314.0f },
    { 100.0f, 264.0f },
    { 100.0f, 214.0f },
    { 100.0f, 164.0f },
    { 100.0f, 114.0f },
    { 100.0f, 64.0f },
};
char *lbl_1_data_258[8] = {
    "m780_01-charahook",
    "m780_01-charahook",
    "m780_02-charahook",
    "m780_02-charahook",
    "m780_03-charahook",
    "m780_03-charahook",
    "m780_04-charahook",
    "m780_04-charahook",
};
u32 lbl_1_data_278[8] = {
    DATA_MAKE_NUM(0x9E, 0x0C), DATA_MAKE_NUM(0x9E, 0x0C), DATA_MAKE_NUM(0x9E, 0x11), DATA_MAKE_NUM(0x9E, 0x11),
    DATA_MAKE_NUM(0x9E, 0x16), DATA_MAKE_NUM(0x9E, 0x16), DATA_MAKE_NUM(0x9E, 0x1B), DATA_MAKE_NUM(0x9E, 0x1B),
};

#define M780_HOOKMOT(n) { DATA_MAKE_NUM(0x9E, n), DATA_MAKE_NUM(0x9E, n + 1), DATA_MAKE_NUM(0x9E, n + 2), DATA_MAKE_NUM(0x9E, n + 3) }

u32 lbl_1_data_298[8][4] = {
    M780_HOOKMOT(0x0D),
    M780_HOOKMOT(0x0D),
    M780_HOOKMOT(0x12),
    M780_HOOKMOT(0x12),
    M780_HOOKMOT(0x17),
    M780_HOOKMOT(0x17),
    M780_HOOKMOT(0x1C),
    M780_HOOKMOT(0x1C),
};
M780_RAIN lbl_1_data_318[5] = {
    { { -900.0f, 0.0f, 0.0f }, { 900.0f, 3000.0f, 10000.0f }, 5000.0f, 0.0f, 0.0f, -0.5f, 750, NULL, 5000.0f, 32, 1 },
    { { 1000.0f, -850.0f, -2500.0f }, { 3000.0f, 3000.0f, 12500.0f }, 5000.0f, 0.0f, 0.0f, -0.5f, 500, NULL, 5000.0f, 32, 1 },
    { { -1000.0f, -850.0f, 10000.0f }, { 1000.0f, 3000.0f, 12500.0f }, 5000.0f, 0.0f, 0.0f, -0.5f, 250, NULL, 5000.0f, 32, 1 },
    { { -900.0f, 0.0f, -2500.0f }, { 900.0f, 3000.0f, 0.0f }, 5000.0f, 0.0f, 0.0f, -0.5f, 750, NULL, 5000.0f, 32, 0 },
    { { -1200.0f, -850.0f, -2500.0f }, { -900.0f, 3000.0f, 12500.0f }, 5000.0f, 0.0f, 0.0f, -0.5f, 250, NULL, 5000.0f, 32, 0 },
};
M780_RAIN lbl_1_data_444[5] = {
    { { -900.0f, 0.0f, 0.0f }, { 900.0f, 3000.0f, 10000.0f }, 800.0f, 0.0f, 0.0f, 1.0f, 750, NULL, 800.0f, 128, 0 },
    { { 1000.0f, -850.0f, -2500.0f }, { 3000.0f, 3000.0f, 12500.0f }, 800.0f, 0.0f, 0.0f, 1.0f, 500, NULL, 800.0f, 128, 0 },
    { { -1000.0f, -850.0f, 10000.0f }, { 1000.0f, 3000.0f, 12500.0f }, 800.0f, 0.0f, 0.0f, 1.0f, 250, NULL, 800.0f, 128, 0 },
    { { -900.0f, 0.0f, -2500.0f }, { 900.0f, 3000.0f, 0.0f }, 800.0f, 0.0f, 0.0f, 1.0f, 750, NULL, 800.0f, 128, 0 },
    { { -1200.0f, -850.0f, -2500.0f }, { -900.0f, 3000.0f, 12500.0f }, 800.0f, 0.0f, 0.0f, 1.0f, 250, NULL, 800.0f, 128, 0 },
};
u8 lbl_1_data_570[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
OM_CAMERA_VIEW lbl_1_data_578[8] = {
    { { 820.0f, -219.0f, 3896.0f }, { -38.0f, -47.0f, 0.0f }, 29000.0f },
    { { 544.64325f, -835.71533f, 9337.123f }, { -38.72727f, -44.88623f, 0.0f }, 7450.0f },
    { { 185.0f, 1700.0f, -1713.0f }, { -28.0f, -35.0f, 0.0f }, 5000.0f },
    { { 800.0f, -800.0f, -1300.0f }, { -42.0f, -35.0f, 0.0f }, 7150.0f },
    { { 800.0f, -800.0f, 10000.0f }, { -42.0f, -90.0f, 0.0f }, 7150.0f },
    { { 800.0f, -800.0f, 0.0f }, { -42.0f, -90.0f, 0.0f }, 7000.0f },
    { { 800.0f, -800.0f, 10000.0f }, { -42.0f, -90.0f, 0.0f }, 7000.0f },
    { { 0.0f, 0.0f, 10000.0f }, { 0.0f, 0.0f, 0.0f }, 7200.0f },
};
s32 lbl_1_data_658 = 250;

s32 lbl_1_bss_374;
OMOBJMAN *lbl_1_bss_370;
OMOBJ *lbl_1_bss_368[2];
OMOBJ *lbl_1_bss_364;
OMOBJ *lbl_1_bss_344[8];
OMOBJ *lbl_1_bss_324[8];
OMOBJ *lbl_1_bss_320;
s32 lbl_1_bss_31C;
s32 lbl_1_bss_318;
s32 lbl_1_bss_314;
s32 lbl_1_bss_310;
s32 lbl_1_bss_2F0[8];
s32 lbl_1_bss_2D0[8];
s32 lbl_1_bss_2CC;
M780_SOUND lbl_1_bss_44[9];
s32 lbl_1_bss_40;
s32 lbl_1_bss_3C;
HuVecF lbl_1_bss_30;
HuVecF lbl_1_bss_24;
HuVecF lbl_1_bss_18;
u8 lbl_1_bss_14;
s32 lbl_1_bss_10;
s32 lbl_1_bss_C;
s32 lbl_1_bss_4[2];
s32 lbl_1_bss_0;

void fn_1_0(HuVecF *pos)
{
    lbl_1_bss_30.x = pos->x;
    lbl_1_bss_30.y = pos->y;
    lbl_1_bss_30.z = pos->z;
}

void fn_1_34(HuVecF *up)
{
    lbl_1_bss_24.x = up->x;
    lbl_1_bss_24.y = up->y;
    lbl_1_bss_24.z = up->z;
}

void fn_1_68(HuVecF *target)
{
    lbl_1_bss_18.x = target->x;
    lbl_1_bss_18.y = target->y;
    lbl_1_bss_18.z = target->z;
}

void fn_1_9C(void)
{
    Hu3DShadowPosSet(&lbl_1_bss_30, &lbl_1_bss_24, &lbl_1_bss_18);
}

void fn_1_D4(HuVecF *pos)
{
    lbl_1_bss_30.x = pos->x;
    lbl_1_bss_30.y = pos->y;
    lbl_1_bss_30.z = pos->z;
    lbl_1_bss_18.x = pos->x;
    lbl_1_bss_18.y = -100.0f;
    lbl_1_bss_18.z = pos->z - 150.0;
    Hu3DShadowPosSet(&lbl_1_bss_30, &lbl_1_bss_24, &lbl_1_bss_18);
}

void fn_1_194(s32 *data, s32 a, s32 b)
{
    s32 temp = data[a];
    data[a] = data[b];
    data[b] = temp;
}

void fn_1_1C8(float *data, s32 a, s32 b)
{
    float temp = data[a];
    data[a] = data[b];
    data[b] = temp;
}

void fn_1_204(s32 *idx, float *key, s32 num)
{
    s32 pivot = rand8() % num;
    s32 last;
    s32 i;

    if (num <= 1) {
        return;
    }
    fn_1_194(idx, 0, pivot);
    fn_1_1C8(key, 0, pivot);
    last = 0;
    for (i = 1; i < num; i++) {
        if (key[i] < key[0]) {
            last++;
            fn_1_194(idx, last, i);
            fn_1_1C8(key, last, i);
        }
    }
    fn_1_194(idx, 0, last);
    fn_1_1C8(key, 0, last);
    fn_1_204(idx, key, last);
    fn_1_204(idx + last + 1, key + last + 1, num - last - 1);
}

void fn_1_598(void)
{
    float stkX = HuPadStkXf[0];
    float stkY = HuPadStkYf[0];
    float subStkX = HuPadSubStkXf[0];
    float subStkY = HuPadSubStkYf[0];

    if ((HuPadBtn[0] & PAD_BUTTON_LEFT) || (HuPadBtn[0] & PAD_BUTTON_RIGHT)) {
        stkX = ((HuPadBtn[0] & PAD_BUTTON_RIGHT) != 0) - ((HuPadBtn[0] & PAD_BUTTON_LEFT) != 0);
    }
    Center.x += 25.0 * stkX * cos(M_PI * CRot.y / 180.0);
    Center.y += 25.0 * stkY;
    Center.z += 25.0 * -stkX * sin(M_PI * CRot.y / 180.0);
    CZoom += 25.0 * (-((HuPadBtn[0] & PAD_BUTTON_UP) != 0) + ((HuPadBtn[0] & PAD_BUTTON_DOWN) != 0));
    CRot.x += -subStkY;
    CRot.y += subStkX;
}

void fn_1_864(s32 no)
{
    CZoom = lbl_1_data_578[no].zoom;
    Center.x = lbl_1_data_578[no].center.x;
    Center.y = lbl_1_data_578[no].center.y;
    Center.z = lbl_1_data_578[no].center.z;
    CRot.x = lbl_1_data_578[no].rot.x;
    CRot.y = lbl_1_data_578[no].rot.y;
    CRot.z = lbl_1_data_578[no].rot.z;
}

void fn_1_948(s32 no)
{
    omCameraViewMove(&lbl_1_data_578[no], 60, 3);
}

void fn_1_988(void)
{
}

void fn_1_98C(OMOBJ *obj)
{
    s32 i;
    s32 seNo;
    s16 pan;

    for (i = 0; i < 9; i++) {
        s32 seTbl[9] = { 0x78D, 0x78E, 0x78F, 0x791, 0x792, 0x13, 0x17, 0x14, 0x793 };
        if (lbl_1_bss_44[i].num > 8) {
            lbl_1_bss_44[i].num = 8;
        }
        if (lbl_1_bss_44[i].num > 0) {
            if (seTbl[i] != -1) {
                seNo = HuAudFXPlay(seTbl[i]);
                lbl_1_bss_44[i].seNo = seNo;
                if (i == 3 || i == 4) {
                    HuVecF pos = { 0.0f, 0.0f, 0.0f };
                    HuVecF pos2d;
                    pos.x = lbl_1_bss_44[i].x[lbl_1_bss_44[i].num - 1];
                    pos.z = lbl_1_bss_44[i].z[lbl_1_bss_44[i].num - 1];
                    Hu3D3Dto2D(&pos, 1, &pos2d);
                    pan = 64.0f + 63.0f * (0.25f * (2.0f * (pos2d.x / 576.0f) - 1.0f)) + 0.5;
                    HuAudFXPanning(seNo, pan);
                }
            }
            lbl_1_bss_44[i].num--;
        }
    }
}

void fn_1_CF0(OMOBJ *obj);
void fn_1_ED8(OMOBJ *obj);

void fn_1_C08(OMOBJ *obj)
{
    fn_1_864(0);
    lbl_1_bss_318 = 0;
    lbl_1_bss_314 = 0;
    lbl_1_bss_310 = 0;
    obj->objFunc = fn_1_CF0;
}
