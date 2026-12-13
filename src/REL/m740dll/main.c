#include "REL/m740dll.h"

typedef struct M740_PLAYER_s {
    MGPLAYER *player; // 0x00
    s16 unk4; // 0x04
    s16 no; // 0x06
    s16 slot; // 0x08
    s16 grpNo; // 0x0A
    s16 charNo; // 0x0C
    s16 padNo; // 0x0E
    s32 motNo; // 0x10
    s32 time; // 0x14
    s32 unk18; // 0x18
    s32 unk1C; // 0x1C
    s16 type; // 0x20
    s16 comDif; // 0x22
    s16 unk24; // 0x24
    u8 unk26[2];
    s32 unk28; // 0x28
} M740_PLAYER; // size 0x2C

typedef struct M740_TEAM_s {
    s16 no; // 0x00
    s16 playerNo[2]; // 0x02
    HU3D_MODELID mdlId[5]; // 0x06
    HU3D_MOTIONID motId[5][6]; // 0x10
    s32 motNo[5]; // 0x4C
    s16 unk60; // 0x60
    s16 unk62; // 0x62
    u16 unk64[4]; // 0x64
    u16 unk6C[4]; // 0x6C
    u16 unk74[4]; // 0x74
    s16 mode; // 0x7C
    u8 unk7E[2];
    float unk80; // 0x80
    float unk84; // 0x84
    u8 unk88[4];
    s16 unk8C; // 0x8C
    u16 unk8E; // 0x8E
    s16 unk90; // 0x90
    u8 unk92[2];
    s32 unk94; // 0x94
    s16 particleId[4]; // 0x98
} M740_TEAM; // size 0xA0

typedef struct M740_LEAF_s {
    HuVecF pos; // 0x00
    HuVecF vel; // 0x0C
    HuVecF rot; // 0x18
    float tpLvl; // 0x24
    HU3D_MODELID mdlId; // 0x28
    u8 unk2A[2];
} M740_LEAF; // size 0x2C

typedef struct M740_SCORE_s {
    s16 grpId; // 0x00
    s16 mode; // 0x02
    s16 time; // 0x04
    s16 unk6; // 0x06
    float scale; // 0x08
    u16 unkC; // 0x0C
    u8 unkE[2];
} M740_SCORE; // size 0x10

typedef struct M740_STAGE_s {
    u32 unk0; // 0x00
    OMOBJ *obj; // 0x04
    s16 unk8; // 0x08
    HU3D_MODELID treeMdl[3][2]; // 0x0A
    HU3D_MODELID treeShadowMdl[3][2]; // 0x16
    HU3D_MODELID unk22[4][2]; // 0x22
    HU3D_MODELID unk32[4][2]; // 0x32
    s16 unk42[4][2]; // 0x42
    s16 unk52[4][2]; // 0x52
    s16 unk62[4]; // 0x62
    u8 unk6A[2];
    HuVecF unk6C[4][2]; // 0x6C
    s32 motId; // 0xCC
    s32 motId2; // 0xD0
    HU3D_MODELID unkD4[2]; // 0xD4
    HU3D_MODELID unkD8[2]; // 0xD8
    HU3D_MODELID unkDC[2]; // 0xDC
    HU3D_MODELID unkE0[2]; // 0xE0
    u8 unkE4[4];
    s32 motId3; // 0xE8
    s32 motId4; // 0xEC
} M740_STAGE; // size 0xF0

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

extern s32 lbl_1_data_384;
extern HuVecF lbl_1_data_400;
extern HuVecF lbl_1_data_418;
extern HuVecF lbl_1_data_424;
extern HuVecF lbl_1_data_43C;
extern HuVecF lbl_1_data_448;
extern HuVecF lbl_1_data_470[2];

s32 lbl_1_bss_1A84[2];
u16 lbl_1_bss_1A78[6];
u8 lbl_1_bss_1A60[0x18];
M740_STAGE *lbl_1_bss_1A5C;
M740_LEAF lbl_1_bss_94[150];
M740_SCORE lbl_1_bss_54[4];
u8 lbl_1_bss_48[0xC];
M740_CAMERA *lbl_1_bss_44;
u8 lbl_1_bss_40[4];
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

const u8 lbl_1_rodata_50[12] = { 0xFF, 0x0F, 0x14, 0x10, 0x97, 0xFF, 0x00, 0xF6, 0x0C, 0xFC, 0xE4, 0x05 };

const s32 lbl_1_rodata_5C[15] = {
    DATA_MAKE_NUM(0x76, 0x0), DATA_MAKE_NUM(0x76, 0xA), DATA_MAKE_NUM(0x76, 0xE),
    DATA_MAKE_NUM(0x76, 0xB), DATA_MAKE_NUM(0x76, 0xC), DATA_MAKE_NUM(0x76, 0xD),
    DATA_MAKE_NUM(0x76, 0x1), DATA_MAKE_NUM(0x76, 0x2), DATA_MAKE_NUM(0x76, 0x3),
    DATA_MAKE_NUM(0x76, 0x4), DATA_MAKE_NUM(0x76, 0x5), DATA_MAKE_NUM(0x76, 0x6),
    DATA_MAKE_NUM(0x76, 0x7), DATA_MAKE_NUM(0x76, 0x8), DATA_MAKE_NUM(0x76, 0x9)
};

const s32 lbl_1_rodata_98[2][5] = {
    DATA_MAKE_NUM(0x76, 0x14), DATA_MAKE_NUM(0x76, 0x15), DATA_MAKE_NUM(0x76, 0x16),
    DATA_MAKE_NUM(0x76, 0x17), DATA_MAKE_NUM(0x76, 0x18), DATA_MAKE_NUM(0x76, 0xF),
    DATA_MAKE_NUM(0x76, 0x10), DATA_MAKE_NUM(0x76, 0x11), DATA_MAKE_NUM(0x76, 0x12),
    DATA_MAKE_NUM(0x76, 0x13)
};

const s32 lbl_1_rodata_C0[5][6] = {
    DATA_MAKE_NUM(0x76, 0x23), DATA_MAKE_NUM(0x76, 0x24), DATA_MAKE_NUM(0x76, 0x25),
    DATA_MAKE_NUM(0x76, 0x26), DATA_MAKE_NUM(0x76, 0x27), DATA_MAKE_NUM(0x76, 0x28),
    DATA_MAKE_NUM(0x76, 0x29), DATA_MAKE_NUM(0x76, 0x2A), DATA_MAKE_NUM(0x76, 0x2B),
    DATA_MAKE_NUM(0x76, 0x2C), DATA_MAKE_NUM(0x76, 0x2D), DATA_MAKE_NUM(0x76, 0x2E),
    DATA_MAKE_NUM(0x76, 0x2F), DATA_MAKE_NUM(0x76, 0x30), DATA_MAKE_NUM(0x76, 0x31),
    DATA_MAKE_NUM(0x76, 0x32), DATA_MAKE_NUM(0x76, 0x33), DATA_MAKE_NUM(0x76, 0x34),
    DATA_MAKE_NUM(0x76, 0x35), DATA_MAKE_NUM(0x76, 0x36), DATA_MAKE_NUM(0x76, 0x37),
    DATA_MAKE_NUM(0x76, 0x38), DATA_MAKE_NUM(0x76, 0x39), DATA_MAKE_NUM(0x76, 0x3A),
    DATA_MAKE_NUM(0x76, 0x3B), DATA_MAKE_NUM(0x76, 0x3C), DATA_MAKE_NUM(0x76, 0x3D),
    DATA_MAKE_NUM(0x76, 0x3E), DATA_MAKE_NUM(0x76, 0x3F), DATA_MAKE_NUM(0x76, 0x40)
};

const float lbl_1_rodata_138[51][2] = {
    { 7000.0f, -7000.0f },
    { 5000.0f, -1500.0f },
    { 3000.0f, -7000.0f },
    { 3000.0f, -7000.0f },
    { 1000.0f, -7000.0f },
    { 7000.0f, 5000.0f },
    { 7000.0f, 4000.0f },
    { 7000.0f, 2000.0f },
    { 7000.0f, -3000.0f },
    { 7000.0f, -4500.0f },
    { 4000.0f, -7000.0f },
    { -4000.0f, -7000.0f },
    { -4000.0f, -7000.0f },
    { 7000.0f, 4500.0f },
    { 7000.0f, 3500.0f },
    { 7000.0f, -4500.0f },
    { 7000.0f, 4500.0f },
    { 7000.0f, 1500.0f },
    { 7000.0f, -2000.0f },
    { 5500.0f, -4500.0f },
    { 7000.0f, 3000.0f },
    { 7000.0f, -1000.0f },
    { 7000.0f, -3500.0f },
    { 4000.0f, -7000.0f },
    { -4000.0f, -7000.0f },
    { 9000.0f, 7000.0f },
    { 7000.0f, -3000.0f },
    { 7000.0f, -7000.0f },
    { 7000.0f, 4500.0f },
    { 7000.0f, -2000.0f },
    { -1500.0f, -7000.0f },
    { 7000.0f, 4000.0f },
    { 7000.0f, -4500.0f },
    { -4000.0f, -7000.0f },
    { 4500.0f, 1500.0f },
    { 7000.0f, 2500.0f },
    { 7000.0f, -7000.0f },
    { -4000.0f, -7000.0f },
    { 9000.0f, 7000.0f },
    { 7000.0f, -3000.0f },
    { 7000.0f, -7000.0f },
    { 7000.0f, 4500.0f },
    { 7000.0f, -2000.0f },
    { -2500.0f, -7000.0f },
    { 7000.0f, 4000.0f },
    { 7000.0f, -4500.0f },
    { -4000.0f, -7000.0f },
    { 4500.0f, 1500.0f },
    { 7000.0f, 2500.0f },
    { 7000.0f, -7000.0f },
    { -4000.0f, -7000.0f }
};

const s16 lbl_1_rodata_2D0[51][2] = {
    { 1, 15 },
    { 2, 16 },
    { 3, 17 },
    { 4, 18 },
    { 5, 19 },
    { 20, 28 },
    { 21, 29 },
    { 22, 30 },
    { 23, 31 },
    { 24, 32 },
    { 25, 33 },
    { 26, 34 },
    { 27, 35 },
    { 36, 39 },
    { 37, 40 },
    { 38, 41 },
    { 42, 46 },
    { 43, 47 },
    { 44, 48 },
    { 45, 49 },
    { 50, 55 },
    { 51, 56 },
    { 52, 57 },
    { 53, 58 },
    { 54, 59 },
    { 60, 63 },
    { 61, 64 },
    { 62, 65 },
    { 66, 69 },
    { 67, 70 },
    { 68, 71 },
    { 72, 76 },
    { 73, 77 },
    { 74, 78 },
    { 75, 79 },
    { 80, 83 },
    { 81, 84 },
    { 82, 85 },
    { 86, 99 },
    { 87, 100 },
    { 88, 101 },
    { 89, 102 },
    { 90, 103 },
    { 91, 104 },
    { 92, 105 },
    { 93, 106 },
    { 94, 107 },
    { 95, 108 },
    { 96, 109 },
    { 97, 110 },
    { 98, 111 }
};

const float lbl_1_rodata_39C[2] = { 10.0f, -10.0f };

const float lbl_1_rodata_3A4[4] = { 16.0f, 18.0f, -16.0f, -18.0f };

const s32 lbl_1_rodata_3B4[10] = {
    DATA_MAKE_NUM(0x76, 0x19), DATA_MAKE_NUM(0x76, 0x1A), DATA_MAKE_NUM(0x76, 0x1B),
    DATA_MAKE_NUM(0x76, 0x1C), DATA_MAKE_NUM(0x76, 0x1D), DATA_MAKE_NUM(0x76, 0x1E),
    DATA_MAKE_NUM(0x76, 0x1F), DATA_MAKE_NUM(0x76, 0x20), DATA_MAKE_NUM(0x76, 0x21),
    DATA_MAKE_NUM(0x76, 0x22)
};


void fn_1_2F0(void);
void fn_1_368(void);
void fn_1_36C(void);
void fn_1_3E0(void);
void fn_1_3E4(void);
void fn_1_438(void);
void fn_1_43C(void);
void fn_1_440(void);
void fn_1_444(void);
MGSEQ_PARAM lbl_1_data_0 = { 0, 1, (MGSEQ_FUNC)fn_1_2F0, (MGSEQ_FUNC)fn_1_368, (MGSEQ_FUNC)fn_1_36C, (MGSEQ_FUNC)fn_1_3E0, (MGSEQ_FUNC)fn_1_3E4,
    (MGSEQ_FUNC)fn_1_438, (MGSEQ_FUNC)fn_1_43C, (MGSEQ_FUNC)fn_1_440, (MGSEQ_FUNC)fn_1_444 };
s32 lbl_1_data_28[2] = { -1, 0 };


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
    if (lbl_1_data_28[0] == -1) {
        if (lbl_1_bss_0 == 5) {
            lbl_1_data_28[0] = HuAudSStreamPlay(0x3D);
        }
        lbl_1_bss_0++;
    }
}

void fn_1_3E0(void)
{
}

void fn_1_3E4(void)
{
    if (lbl_1_data_28[0] != -1) {
        HuAudSStreamFadeOut(lbl_1_data_28[0], 1000);
        lbl_1_data_28[0] = -1;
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

const float lbl_1_rodata_3DC[1] = { 316.0f };
const float lbl_1_rodata_3E0[1] = { 16.0f };
const float lbl_1_rodata_3E4[1] = { 48.0f };
const float lbl_1_rodata_3E8[1] = { 300.0f };
const float lbl_1_rodata_3EC[1] = { 624.0f };
const float lbl_1_rodata_3F0[1] = { 324.0f };
const float lbl_1_rodata_3F4[1] = { 64.0f };
const float lbl_1_rodata_3F8[1] = { 400.0f };
const float lbl_1_rodata_3FC[1] = { 40.0f };
const float lbl_1_rodata_400[1] = { 104.0f };
const float lbl_1_rodata_404[1] = { 23.0f };
const float lbl_1_rodata_408[1] = { 360.0f };

void fn_1_448(s16 cameraBit, HuVecF *pos, s16 seId)
{
    HuVecF pos2D;
    s16 pan;
    u8 vol;

    Hu3D3Dto2D(pos, cameraBit, &pos2D);
    if (cameraBit == 1) {
        if (pos2D.x > lbl_1_rodata_3DC[0]) {
            pan = 64;
        } else if (pos2D.x < lbl_1_rodata_3E0[0]) {
            pan = 48;
        } else {
            pan = lbl_1_rodata_3E4[0] + lbl_1_rodata_3E0[0] * (pos2D.x - lbl_1_rodata_3E0[0]) / lbl_1_rodata_3E8[0];
        }
    } else {
        if (pos2D.x > lbl_1_rodata_3EC[0]) {
            pan = 80;
        } else if (pos2D.x < lbl_1_rodata_3F0[0]) {
            pan = 64;
        } else {
            pan = lbl_1_rodata_3F4[0] + lbl_1_rodata_3E0[0] * (pos2D.x - lbl_1_rodata_3F0[0]) / lbl_1_rodata_3E8[0];
        }
    }
    if (pos2D.x > lbl_1_rodata_3F8[0]) {
        vol = 127;
    } else if (pos2D.x < lbl_1_rodata_3FC[0]) {
        vol = 104;
    } else {
        vol = lbl_1_rodata_400[0] + lbl_1_rodata_404[0] * (pos2D.y - lbl_1_rodata_3FC[0]) / lbl_1_rodata_408[0];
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

extern const float lbl_1_rodata_430[1];

void fn_1_B20(OMOBJ *obj)
{
    M740_MAIN *work = obj->data;
    s32 i;
    s32 num;
    HuVecF pos0;
    HuVecF pos1;

    work->time++;
    Hu3DModelPosGet(lbl_1_bss_1C[0]->mdlId[0], &pos0);
    Hu3DModelPosGet(lbl_1_bss_1C[1]->mdlId[0], &pos1);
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
                } else if (frandf() >= lbl_1_rodata_430[0]) {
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

__declspec(section ".rodata") const float lbl_1_rodata_430[1] = { 0.5f };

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

