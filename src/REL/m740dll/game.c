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


extern s32 lbl_1_bss_1A84[2];
extern u16 lbl_1_bss_1A78[6];
extern M740_STAGE *lbl_1_bss_1A5C;
extern M740_LEAF lbl_1_bss_94[150];
extern M740_SCORE lbl_1_bss_54[4];
extern M740_CAMERA *lbl_1_bss_44;
extern M740_PLAYER *lbl_1_bss_30[4];
extern s32 lbl_1_bss_2C;
extern s32 lbl_1_bss_28;
extern s16 lbl_1_bss_24;
extern M740_TEAM *lbl_1_bss_1C[2];
extern ANIMDATA *lbl_1_bss_18;
extern s32 lbl_1_bss_14;
extern s32 lbl_1_bss_10;
extern MGTIMER *lbl_1_bss_C;
extern MGTIMER *lbl_1_bss_8;
extern OMOBJMAN *lbl_1_bss_4;
extern s32 lbl_1_bss_0;
extern const u8 lbl_1_rodata_50[12];
extern const s32 lbl_1_rodata_5C[15];
extern const s32 lbl_1_rodata_98[2][5];
extern const s32 lbl_1_rodata_C0[5][6];
extern const float lbl_1_rodata_138[51][2];
extern const s16 lbl_1_rodata_2D0[51][2];
extern const float lbl_1_rodata_39C[2];
extern const float lbl_1_rodata_3A4[4];
extern const s32 lbl_1_rodata_3B4[10];
void *fn_1_A0(s32 prio, u32 size, OMOBJ_FUNC func);
void fn_1_140(OMOBJ *obj, OMOBJ_FUNC func);
void fn_1_2CC(void);
void fn_1_2F0(void);
void fn_1_368(void);
void fn_1_36C(void);
void fn_1_3E0(void);
void fn_1_3E4(void);
void fn_1_438(void);
void fn_1_43C(void);
void fn_1_440(void);
void fn_1_444(void);
void fn_1_448(s16 cameraBit, HuVecF *pos, s16 seId);
void fn_1_668(int seNo);
void fn_1_690(s16 pan, s16 seId);
void fn_1_6C4(void);
void fn_1_7B0(OMOBJ *obj);
void fn_1_A04(OMOBJ *obj);
void fn_1_B20(OMOBJ *obj);
void fn_1_1014(OMOBJ *obj);

s16 lbl_1_data_30[4][2] = { { 70, 90 }, { 60, 80 }, { 50, 75 }, { 30, 60 } };
float lbl_1_data_40[4] = { 0.7f, 0.85f, 2.0f, 2.0f };
char lbl_1_data_50[] = "mashin_move_A-Null3";
char lbl_1_data_64[] = "mashin_move_A-Null5";
char lbl_1_data_78[] = "mashin_move_A-Null6";
char lbl_1_data_8C[] = "mashin_move_A-Null4";
char lbl_1_data_A0[] = "mashin_move_A-null7";
char lbl_1_data_B4[] = "mashin_move_A-null8";
char lbl_1_data_C8[] = "mashin_move_A-null9";
char lbl_1_data_DC[] = "mashin_move_A-null10";
char *lbl_1_data_F4[] = { lbl_1_data_50, lbl_1_data_64, lbl_1_data_78, lbl_1_data_8C, lbl_1_data_A0, lbl_1_data_B4, lbl_1_data_C8, lbl_1_data_DC };
char lbl_1_data_114[] = "mashin_move_A-null1";
char lbl_1_data_128[] = "mashin_move_A-null2";
char *lbl_1_data_13C[] = { lbl_1_data_114, lbl_1_data_128 };
char lbl_1_data_144[] = "null1";
char lbl_1_data_14A[] = "null2";
char lbl_1_data_150[] = "null3";
char lbl_1_data_156[] = "null4";
char lbl_1_data_15C[] = "null5";
char lbl_1_data_162[] = "null6";
char lbl_1_data_168[] = "null7";
char lbl_1_data_16E[] = "null8";
char *lbl_1_data_174[] = { lbl_1_data_144, lbl_1_data_14A, lbl_1_data_150, lbl_1_data_156, lbl_1_data_15C, lbl_1_data_162, lbl_1_data_168, lbl_1_data_16E };
char lbl_1_data_194[] = "null11";
char lbl_1_data_19B[] = "null12";
char lbl_1_data_1A2[] = "null13";
char *lbl_1_data_1AC[] = { lbl_1_data_194, lbl_1_data_19B, lbl_1_data_1A2 };
char lbl_1_data_1B8[] = "null16";
char lbl_1_data_1BF[] = "null17";
char lbl_1_data_1C6[] = "null18";
char lbl_1_data_1CD[] = "null20";
char *lbl_1_data_1D4[] = { lbl_1_data_1B8, lbl_1_data_1BF, lbl_1_data_1C6, lbl_1_data_1CD };
char lbl_1_data_1E4[] = "null24";
char lbl_1_data_1EB[] = "null25";
char lbl_1_data_1F2[] = "null26";
char lbl_1_data_1F9[] = "null27";
char lbl_1_data_200[] = "null28";
char *lbl_1_data_208[] = { lbl_1_data_1E4, lbl_1_data_1EB, lbl_1_data_1F2, lbl_1_data_1F9, lbl_1_data_200 };
char lbl_1_data_21C[] = "null29";
char lbl_1_data_223[] = "null34";
char lbl_1_data_22A[] = "null37";
char *lbl_1_data_234[] = { lbl_1_data_21C, lbl_1_data_223, lbl_1_data_22A };
char lbl_1_data_240[] = "null30";
char lbl_1_data_247[] = "null33";
char lbl_1_data_24E[] = "null38";
char *lbl_1_data_258[] = { lbl_1_data_240, lbl_1_data_247, lbl_1_data_24E };
char lbl_1_data_264[] = "null31";
char lbl_1_data_26B[] = "null35";
char lbl_1_data_272[] = "null39";
char lbl_1_data_279[] = "null43";
char *lbl_1_data_280[] = { lbl_1_data_264, lbl_1_data_26B, lbl_1_data_272, lbl_1_data_279 };
char lbl_1_data_290[] = "null32";
char lbl_1_data_297[] = "null36";
char lbl_1_data_29E[] = "null40";
char *lbl_1_data_2A8[] = { lbl_1_data_290, lbl_1_data_297, lbl_1_data_29E };
char *lbl_1_data_2B4[] = { lbl_1_data_21C, lbl_1_data_247, lbl_1_data_22A, lbl_1_data_240, lbl_1_data_223, lbl_1_data_24E, lbl_1_data_264, lbl_1_data_26B, lbl_1_data_272, lbl_1_data_279, lbl_1_data_290, lbl_1_data_297, lbl_1_data_29E };
char lbl_1_data_2E8[] = "null44";
char lbl_1_data_2EF[] = "null45";
char lbl_1_data_2F6[] = "null46";
char lbl_1_data_2FD[] = "null47";
char lbl_1_data_304[] = "null48";
char lbl_1_data_30B[] = "null49";
char lbl_1_data_312[] = "null50";
char lbl_1_data_319[] = "null51";
char *lbl_1_data_320[4][2] = { { lbl_1_data_2E8, lbl_1_data_2EF }, { lbl_1_data_2F6, lbl_1_data_2FD }, { lbl_1_data_304, lbl_1_data_30B }, { lbl_1_data_312, lbl_1_data_319 } };
char lbl_1_data_340[] = "null52";
char lbl_1_data_347[] = "null55";
char *lbl_1_data_350[] = { lbl_1_data_340, lbl_1_data_347 };
char lbl_1_data_358[] = "null53";
char lbl_1_data_35F[] = "null54";
char lbl_1_data_366[] = "null56";
char lbl_1_data_36D[] = "null57";
char *lbl_1_data_374[] = { lbl_1_data_358, lbl_1_data_35F, lbl_1_data_366, lbl_1_data_36D };
s32 lbl_1_data_384 = 18000;
s32 lbl_1_data_388[12] = { 0x760045, 0x760046, 0x760047, 0x760048, 0x760049, 0x76004A, 0x76004B, 0x76004C, 0x76004D, 0x76004E, 0x76004F, 0x760050 };
s32 lbl_1_data_3B8[4] = { 0x760041, 0x760042, 0x760043, 0x760044 };
u16 lbl_1_data_3C8[6] = { 0x100, 0x200, 0x400, 0x800, 0x40, 0x20 };
u16 lbl_1_data_3D4[6] = { 0xE60, 0xD60, 0xB60, 0x760, 0xF20, 0xF40 };
float lbl_1_data_3E0[4][2] = { { 80.0f, 190.0f }, { 170.0f, 200.0f }, { 354.0f, 190.0f }, { 444.0f, 200.0f } };
HuVecF lbl_1_data_400 = { 800.0f, 1300.0f, 600.0f };
HuVecF lbl_1_data_40C = { 900.0f, 1140.0f, 1850.0f };
HuVecF lbl_1_data_418 = { 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_424 = { -130.0f, 0.0f, -340.0f };
HuVecF lbl_1_data_430 = { -260.0f, 0.0f, -680.0f };
HuVecF lbl_1_data_43C = { 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_448 = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_454 = { 0.0f, 0.0f, -5400.0f };
HuVecF lbl_1_data_460 = { 0.0f, 500.0f, 1800.0f };
u16 lbl_1_data_46C[2] = { 1, 2 };
HuVecF lbl_1_data_470[2] = { { 0.0f, 0.0f, 5800.0f }, { 0.0f, 0.0f, 5800.0f } };
HuVecF lbl_1_data_488 = { 0.0f, 0.0f, -5350.0f };
HuVecF lbl_1_data_494[4] = { { -150.0f, 1.0f, -4500.0f }, { 150.0f, 1.0f, -4500.0f }, { -150.0f, 1.0f, -4500.0f }, { 150.0f, 1.0f, -4500.0f } };
unsigned int lbl_1_data_4C4[5] = { 0xAA009B, 0xB00000, 0xB00006, 0xAA0031, 0 };
s16 lbl_1_data_4D8 = 1;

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

#pragma push
#pragma auto_inline on
u16 fn_1_1728(M740_CAMERA *work, u16 no)
{
    if (work->z[no] <= 10.0f + work->center[no].z) {
        return 1;
    } else {
        return 0;
    }
}
#pragma pop

void fn_1_1774(OMOBJ *obj)
{
    M740_CAMERA *work = obj->data;

    Hu3DCameraCreate(3);
    Hu3DCameraPerspectiveSet(3, 45.0f, 200.0f, 15000.0f, 1.2f);
    Hu3DCameraScissorSet(2, 0, 0, 0, 0);
    lbl_1_data_418 = lbl_1_data_400;
    lbl_1_data_43C = lbl_1_data_424;
    work->z[0] = work->z[1] = work->center[0].z = work->center[1].z = lbl_1_data_470[0].z;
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


void fn_1_1CC0(OMOBJ *obj);
void fn_1_1EF0(OMOBJ *obj);
void fn_1_1FBC(OMOBJ *obj);
void fn_1_203C(OMOBJ *obj);

void fn_1_19B4(OMOBJ *obj)
{
    M740_CAMERA *work = obj->data;
    float t = work->time / 60.0f;
    float split = 640.0f + -320.0f * t;
    float width = 640.0f * t;
    float x1 = (640.0f + -304.0f * t) / 2 - 320.0f;
    float x2 = 640.0f - 3.0f * width / 4 - 8.0f * t;

    fn_1_1168(work, 0);
    fn_1_1168(work, 1);
    Hu3DCameraViewportSet(1, x1, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    if (split > 2.0f) {
        Hu3DCameraScissorSet(1, 0, 0, (u32)split - 1, 480);
    } else {
        Hu3DCameraScissorSet(1, 0, 0, 0, 480);
    }
    if (work->time >= 1) {
        Hu3DCameraViewportSet(2, x2, 0.0f, width, 480.0f, 0.0f, 1.0f);
        if (split > 2.0f) {
            Hu3DCameraScissorSet(2, (u32)split + 1, 0, 639 - (u32)split, 480);
        } else {
            Hu3DCameraScissorSet(2, 0, 0, 0, 480);
        }
    }
    work->time++;
    if (work->time > 60) {
        work->time = 0;
        fn_1_140(obj, fn_1_1CC0);
        return;
    }
}

void fn_1_1CC0(OMOBJ *obj)
{
    M740_CAMERA *work = obj->data;
    float t = work->time / 80.0f;

    work->time++;
    lbl_1_data_418.x = lbl_1_data_400.x + t * (lbl_1_data_40C.x - lbl_1_data_400.x);
    lbl_1_data_418.y = lbl_1_data_400.y + t * (lbl_1_data_40C.y - lbl_1_data_400.y);
    lbl_1_data_418.z = lbl_1_data_400.z + t * (lbl_1_data_40C.z - lbl_1_data_400.z);
    lbl_1_data_43C.x = lbl_1_data_424.x + t * (lbl_1_data_430.x - lbl_1_data_424.x);
    lbl_1_data_43C.y = lbl_1_data_424.y + t * (lbl_1_data_430.y - lbl_1_data_424.y);
    lbl_1_data_43C.z = lbl_1_data_424.z + t * (lbl_1_data_430.z - lbl_1_data_424.z);
    fn_1_1168(work, 0);
    fn_1_1168(work, 1);
    if (work->time > 80) {
        work->time = 0;
        fn_1_140(obj, fn_1_1EF0);
        return;
    }
}

void fn_1_1EF0(OMOBJ *obj)
{
    M740_CAMERA *work = obj->data;
    GXColor color = { 0, 0, 0, 0x80 };

    work->time++;
    if (work->time == 30) {
        MgSeqModeNext();
    }
    if (MgSeqModeGet() == 6 && lbl_1_bss_24 != -1) {
        work->time = 0;
        fn_1_140(obj, fn_1_1FBC);
    } else {
        fn_1_1168(work, 0);
        fn_1_1168(work, 1);
    }
}

void fn_1_1FBC(OMOBJ *obj)
{
    M740_CAMERA *work = obj->data;

    fn_1_1168(work, 0);
    fn_1_1168(work, 1);
    if (MgSeqModeGet() == 7) {
        work->time = 0;
        fn_1_140(obj, fn_1_203C);
    } else {
        work->time++;
    }
}

void fn_1_203C(OMOBJ *obj)
{
    M740_CAMERA *work = obj->data;
    HuVecF pos;
    HuVecF up;
    HuVecF target;
    s32 camBit;

    if (work->time == 0) {
        WipeCreate(2, 0, 60);
    } else if (work->time == 60) {
        if (lbl_1_bss_24 == 0) {
            Hu3DCameraScissorSet(2, 0, 0, 0, 0);
            Hu3DCameraKill(2);
            Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
            Hu3DCameraScissorSet(1, 0, 0, 640, 480);
        } else {
            Hu3DCameraScissorSet(1, 0, 0, 0, 0);
            Hu3DCameraKill(1);
            Hu3DCameraViewportSet(2, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
            Hu3DCameraScissorSet(2, 0, 0, 640, 480);
        }
        WipeCreate(1, 5, 60);
    }
    if (work->time >= 60) {
        if (lbl_1_bss_24 == 0) {
            camBit = 1;
        } else {
            camBit = 2;
        }
        work->target[lbl_1_bss_24].x = lbl_1_data_454.x;
        work->target[lbl_1_bss_24].y = lbl_1_data_454.y;
        work->target[lbl_1_bss_24].z = lbl_1_data_454.z;
        work->pos[lbl_1_bss_24].x = work->target[lbl_1_bss_24].x + lbl_1_data_460.x;
        work->pos[lbl_1_bss_24].y = work->target[lbl_1_bss_24].y + lbl_1_data_460.y;
        work->pos[lbl_1_bss_24].z = work->target[lbl_1_bss_24].z + lbl_1_data_460.z;
        Hu3DCameraPosSetV((u16)camBit, &work->pos[lbl_1_bss_24], &lbl_1_data_448, &work->target[lbl_1_bss_24]);
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        target = work->center[lbl_1_bss_24];
        pos.x = -400.0f + target.x;
        pos.y = 6000.0f + target.y;
        pos.z = -200.0f + target.z;
        Hu3DShadowMultiPosSet(&pos, &up, &target, camBit);
    }
    work->time++;
}

void fn_1_2434(void)
{
}

#pragma push
#pragma auto_inline on
void fn_1_2438(M740_STAGE *work, s16 side)
{
    float z;
    s32 i;
    s32 count = 0;

    if (MgSeqModeGet() < 5 && side == 1 && lbl_1_bss_1C[0]->mode < 2) {
        for (i = 0; i < 51; i++) {
            Hu3DModelAttrSet(work->obj->mdlId[lbl_1_rodata_2D0[i][side]], 1);
        }
        return;
    }
    z = lbl_1_bss_44->z[side];
    for (i = 0; i < 51; i++) {
        if (z <= lbl_1_rodata_138[i][0] && z >= lbl_1_rodata_138[i][1]) {
            Hu3DModelAttrReset(work->obj->mdlId[lbl_1_rodata_2D0[i][side]], 1);
            count++;
        } else {
            Hu3DModelAttrSet(work->obj->mdlId[lbl_1_rodata_2D0[i][side]], 1);
        }
    }
    if (MgSeqModeGet() > 7 || (MgSeqModeGet() == 7 && MgSeqFrameNoGet() >= 60)) {
        Hu3DModelAttrSet(work->obj->mdlId[lbl_1_rodata_2D0[2][side]], 1);
        Hu3DModelAttrSet(work->obj->mdlId[lbl_1_rodata_2D0[3][side]], 1);
    }
}
#pragma pop


void fn_1_267C(void)
{
    ANIMDATA *anim2[4];
    ANIMDATA *anim1[12];
    ANIMDATA *anim3;
    HUSPR_GROUPID grpId;
    s32 j;
    s32 i;

    for (i = 0; i < 12; i++) {
        anim1[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_388[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    for (i = 0; i < 4; i++) {
        anim2[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_3B8[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    anim3 = HuSprAnimRead(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x76, 0x51), HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 0; i < 4; i++) {
        grpId = lbl_1_bss_54[i].grpId = HuSprGrpCreate(15);
        HuSprGrpPosSet(grpId, lbl_1_data_3E0[i][0], lbl_1_data_3E0[i][1]);
        for (j = 0; j < 12; j++) {
            HuSprGrpMemberSet(grpId, j, HuSprCreate(anim1[j], 60, 0));
            HuSprPosSet(grpId, j, 0.0f, -5.0f);
            HuSprAttrSet(grpId, j, HUSPR_ATTR_DISPOFF);
        }
        for (j = 0; j < 2; j++) {
            HuSprGrpMemberSet(grpId, j + 12, HuSprCreate(anim2[(i % 2) * 2 + j], 70, 0));
            HuSprAttrSet(grpId, j + 12, HUSPR_ATTR_DISPOFF);
            HuSprTPLvlSet(grpId, j + 12, 0.75f);
        }
        HuSprGrpMemberSet(grpId, 14, HuSprCreate(anim3, 50, 0));
        HuSprAttrSet(grpId, 14, HUSPR_ATTR_DISPOFF);
        lbl_1_bss_54[i].unk6 = -1;
        lbl_1_bss_54[i].mode = 4;
        lbl_1_bss_54[i].scale = 0.0f;
    }
}

void fn_1_2938(void)
{
    M740_SCORE *score;
    s16 member;
    float tpLvl;
    s32 i;

    for (i = 0; i < 4; i++) {
        score = &lbl_1_bss_54[i];
        member = score->unkC * 2;
        switch (score->mode) {
            case 0:
                break;
            case 1:
                score->scale += 0.2;
                if (score->scale >= 1.0f) {
                    score->scale = 1.0f;
                    score->mode = 0;
                }
                HuSprScaleSet(score->grpId, member, score->scale, score->scale);
                HuSprScaleSet(score->grpId, 12, score->scale, score->scale);
                break;
            case 2:
                score->time--;
                if (score->time <= 0) {
                    HuSprAttrSet(score->grpId, score->unk6 + 1, HUSPR_ATTR_DISPOFF);
                    HuSprAttrSet(score->grpId, 13, HUSPR_ATTR_DISPOFF);
                    score->mode = 4;
                    score->scale = 0.0f;
                }
                break;
            case 3:
                tpLvl = 3.0f * score->time / 60.0f;
                if (tpLvl > 1.0f) {
                    tpLvl = 1.0f;
                }
                HuSprTPLvlSet(score->grpId, 14, tpLvl);
                score->time--;
                if (score->time <= 0) {
                    HuSprAttrSet(score->grpId, 14, HUSPR_ATTR_DISPOFF);
                    score->mode = 0;
                }
                break;
            case 4:
                HuSprAttrSet(score->grpId, 13, HUSPR_ATTR_DISPOFF);
                break;
        }
    }
}

void fn_1_2B70(s16 team, s16 side, s16 mode)
{
    M740_SCORE *score = &lbl_1_bss_54[team * 2 + side];
    s16 member;
    s32 i;

    score->mode = mode;
    member = score->unkC * 2;
    for (i = 0; i < 12; i++) {
        HuSprAttrSet(score->grpId, i, HUSPR_ATTR_DISPOFF);
    }
    for (i = 0; i < 2; i++) {
        HuSprAttrSet(score->grpId, i + 12, HUSPR_ATTR_DISPOFF);
    }
    HuSprAttrSet(score->grpId, 14, HUSPR_ATTR_DISPOFF);
    switch (mode) {
        case 1:
            score->scale = 0.0f;
            HuSprAttrReset(score->grpId, member, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(score->grpId, 12, HUSPR_ATTR_DISPOFF);
            HuSprScaleSet(score->grpId, member, 0.0f, 0.0f);
            HuSprScaleSet(score->grpId, 12, 0.0f, 0.0f);
            score->unk6 = member;
            break;
        case 2:
            score->time = 8;
            score->scale = 1.0f;
            HuSprAttrReset(score->grpId, member + 1, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(score->grpId, 13, HUSPR_ATTR_DISPOFF);
            HuSprScaleSet(score->grpId, 12, score->scale, score->scale);
            break;
        case 3:
            score->time = 60;
            score->scale = 1.0f;
            HuSprAttrReset(score->grpId, member, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(score->grpId, 12, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(score->grpId, 14, HUSPR_ATTR_DISPOFF);
            HuSprScaleSet(score->grpId, member, score->scale, score->scale);
            HuSprScaleSet(score->grpId, 12, score->scale, score->scale);
            break;
    }
}

#pragma push
#pragma auto_inline on
void fn_1_2DB0(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        HuSprGrpKill(lbl_1_bss_54[i].grpId);
    }
}
#pragma pop


void fn_1_4AD0(OMOBJ *obj);

void fn_1_2E00(OMOBJ *obj)
{
    Mtx mtx;
    HuVecF pos;
    HuVecF rot;
    HU3D_MODELID mdlList[104];
    float maxTime;
    HU3D_MODELID mdl2;
    HU3D_MODELID mdl1;
    s32 j;
    s32 i;
    s32 k;
    M740_STAGE *work = obj->data;

    work->obj = omAddObjEx(lbl_1_bss_4, 0x7FDA, 115, 0, -1, NULL);
    for (i = 0; i < 15; i++) {
        work->obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_5C[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(work->obj->mdlId[i], HU3D_ATTR_DISPOFF);
    }
    Hu3DModelShadowMapSet(work->obj->mdlId[0]);
    Hu3DModelAttrReset(work->obj->mdlId[0], HU3D_ATTR_DISPOFF);
    k = 15;
    work->obj->mdlId[k] = Hu3DModelLink(work->obj->mdlId[1]);
    Hu3DModelShadowMapSet(work->obj->mdlId[1]);
    Hu3DModelCameraSet(work->obj->mdlId[1], 1);
    Hu3DModelShadowMapSet(work->obj->mdlId[k]);
    Hu3DModelCameraSet(work->obj->mdlId[k++], 2);
    work->obj->mdlId[k] = Hu3DModelLink(work->obj->mdlId[2]);
    Hu3DModelCameraSet(work->obj->mdlId[2], 1);
    Hu3DModelCameraSet(work->obj->mdlId[k++], 2);
    work->obj->mdlId[k] = Hu3DModelLink(work->obj->mdlId[3]);
    Hu3DModelCameraSet(work->obj->mdlId[3], 1);
    Hu3DModelCameraSet(work->obj->mdlId[k++], 2);
    work->obj->mdlId[k] = Hu3DModelLink(work->obj->mdlId[4]);
    Hu3DModelShadowMapSet(work->obj->mdlId[4]);
    Hu3DModelCameraSet(work->obj->mdlId[4], 1);
    Hu3DModelShadowMapSet(work->obj->mdlId[k]);
    Hu3DModelCameraSet(work->obj->mdlId[k++], 2);
    work->obj->mdlId[k] = Hu3DModelLink(work->obj->mdlId[5]);
    Hu3DModelCameraSet(work->obj->mdlId[5], 1);
    Hu3DModelCameraSet(work->obj->mdlId[k++], 2);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            work->obj->mdlId[k] = Hu3DModelLink(work->obj->mdlId[6]);
            Hu3DModelObjMtxGet(work->obj->mdlId[0], lbl_1_data_174[j], mtx);
            Hu3DMtxTransGet(mtx, &pos);
            Hu3DMtxRotGet(mtx, &rot);
            Hu3DModelPosSetV(work->obj->mdlId[k], &pos);
            Hu3DModelRotSetV(work->obj->mdlId[k], &rot);
            Hu3DModelCameraSet(work->obj->mdlId[k++], lbl_1_data_46C[i]);
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            work->obj->mdlId[k] = Hu3DModelLink(work->obj->mdlId[7]);
            Hu3DModelObjMtxGet(work->obj->mdlId[0], lbl_1_data_1AC[j], mtx);
            Hu3DMtxTransGet(mtx, &pos);
            Hu3DMtxRotGet(mtx, &rot);
            Hu3DModelPosSetV(work->obj->mdlId[k], &pos);
            Hu3DModelRotSetV(work->obj->mdlId[k], &rot);
            Hu3DModelShadowMapSet(work->obj->mdlId[k]);
            Hu3DModelCameraSet(work->obj->mdlId[k++], lbl_1_data_46C[i]);
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            work->obj->mdlId[k] = Hu3DModelLink(work->obj->mdlId[8]);
            Hu3DModelObjMtxGet(work->obj->mdlId[0], lbl_1_data_1D4[j], mtx);
            Hu3DMtxTransGet(mtx, &pos);
            Hu3DMtxRotGet(mtx, &rot);
            Hu3DModelPosSetV(work->obj->mdlId[k], &pos);
            Hu3DModelRotSetV(work->obj->mdlId[k], &rot);
            Hu3DModelCameraSet(work->obj->mdlId[k++], lbl_1_data_46C[i]);
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            work->obj->mdlId[k] = Hu3DModelLink(work->obj->mdlId[9]);
            Hu3DModelObjMtxGet(work->obj->mdlId[0], lbl_1_data_208[j], mtx);
            Hu3DMtxTransGet(mtx, &pos);
            Hu3DMtxRotGet(mtx, &rot);
            Hu3DModelPosSetV(work->obj->mdlId[k], &pos);
            Hu3DModelRotSetV(work->obj->mdlId[k], &rot);
            Hu3DModelAttrSet(work->obj->mdlId[k], HU3D_MOTATTR_LOOP);
            Hu3DModelCameraSet(work->obj->mdlId[k++], lbl_1_data_46C[i]);
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            work->obj->mdlId[k] = Hu3DModelLink(work->obj->mdlId[10]);
            Hu3DModelObjMtxGet(work->obj->mdlId[0], lbl_1_data_234[j], mtx);
            Hu3DMtxTransGet(mtx, &pos);
            Hu3DMtxRotGet(mtx, &rot);
            Hu3DModelPosSetV(work->obj->mdlId[k], &pos);
            Hu3DModelRotSetV(work->obj->mdlId[k], &rot);
            Hu3DModelCameraSet(work->obj->mdlId[k++], lbl_1_data_46C[i]);
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            work->obj->mdlId[k] = Hu3DModelLink(work->obj->mdlId[11]);
            Hu3DModelObjMtxGet(work->obj->mdlId[0], lbl_1_data_258[j], mtx);
            Hu3DMtxTransGet(mtx, &pos);
            Hu3DMtxRotGet(mtx, &rot);
            Hu3DModelPosSetV(work->obj->mdlId[k], &pos);
            Hu3DModelRotSetV(work->obj->mdlId[k], &rot);
            Hu3DModelCameraSet(work->obj->mdlId[k++], lbl_1_data_46C[i]);
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            work->obj->mdlId[k] = Hu3DModelLink(work->obj->mdlId[12]);
            Hu3DModelObjMtxGet(work->obj->mdlId[0], lbl_1_data_280[j], mtx);
            Hu3DMtxTransGet(mtx, &pos);
            Hu3DMtxRotGet(mtx, &rot);
            Hu3DModelPosSetV(work->obj->mdlId[k], &pos);
            Hu3DModelRotSetV(work->obj->mdlId[k], &rot);
            Hu3DModelCameraSet(work->obj->mdlId[k++], lbl_1_data_46C[i]);
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            work->obj->mdlId[k] = Hu3DModelLink(work->obj->mdlId[13]);
            Hu3DModelObjMtxGet(work->obj->mdlId[0], lbl_1_data_2A8[j], mtx);
            Hu3DMtxTransGet(mtx, &pos);
            Hu3DMtxRotGet(mtx, &rot);
            Hu3DModelPosSetV(work->obj->mdlId[k], &pos);
            Hu3DModelRotSetV(work->obj->mdlId[k], &rot);
            Hu3DModelCameraSet(work->obj->mdlId[k++], lbl_1_data_46C[i]);
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 13; j++) {
            work->obj->mdlId[k] = Hu3DModelLink(work->obj->mdlId[14]);
            Hu3DModelObjMtxGet(work->obj->mdlId[0], lbl_1_data_2B4[j], mtx);
            Hu3DMtxTransGet(mtx, &pos);
            Hu3DMtxRotGet(mtx, &rot);
            Hu3DModelPosSetV(work->obj->mdlId[k], &pos);
            Hu3DModelRotSetV(work->obj->mdlId[k], &rot);
            Hu3DModelCameraSet(work->obj->mdlId[k++], lbl_1_data_46C[i]);
        }
    }
    Hu3DModelAttrSet(work->obj->mdlId[2], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(work->obj->mdlId[5], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(work->obj->mdlId[16], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(work->obj->mdlId[19], HU3D_MOTATTR_LOOP);
    for (i = 6; i < 15; i++) {
        Hu3DModelAttrSet(work->obj->mdlId[i], HU3D_ATTR_DISPOFF);
    }
    k = 0;
    MgActorColMapInit(mdlList, k, 4);
    fn_1_267C();
    work->treeMdl[0][0] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x76, 0x52), HU_MEMNUM_OVL, HEAP_MODEL));
    work->treeShadowMdl[0][0] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x76, 0x57), HU_MEMNUM_OVL, HEAP_MODEL));
    work->motId = Hu3DJointMotion(work->treeMdl[0][0], HuDataSelHeapReadNum(DATA_MAKE_NUM(0x76, 0x53), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(work->treeMdl[0][0], work->motId);
    maxTime = Hu3DMotionMaxTimeGet(work->treeMdl[0][0]);
    Hu3DMotionTimeSet(work->treeMdl[0][0], maxTime * frandf());
    Hu3DModelAttrSet(work->treeMdl[0][0], HU3D_MOTATTR_LOOP);
    Hu3DModelPosGet(work->obj->mdlId[36], &pos);
    pos.y = 110.0f;
    Hu3DModelPosSetV(work->treeMdl[0][0], &pos);
    Hu3DModelCameraSet(work->treeMdl[0][0], 1);
    pos.y = 120.0f;
    Hu3DModelPosSetV(work->treeShadowMdl[0][0], &pos);
    Hu3DModelCameraSet(work->treeShadowMdl[0][0], 1);
    work->treeMdl[0][1] = Hu3DModelLink(work->treeMdl[0][0]);
    work->treeShadowMdl[0][1] = Hu3DModelLink(work->treeShadowMdl[0][0]);
    pos.y = 110.0f;
    Hu3DModelPosSetV(work->treeMdl[0][1], &pos);
    Hu3DModelCameraSet(work->treeMdl[0][1], 2);
    pos.y = 120.0f;
    Hu3DModelPosSetV(work->treeShadowMdl[0][1], &pos);
    Hu3DModelCameraSet(work->treeShadowMdl[0][1], 2);
    Hu3DMotionTimeSet(work->treeMdl[0][1], maxTime * frandf());
    for (i = 1; i < 3; i++) {
        Hu3DModelPosGet(work->obj->mdlId[i + 36], &pos);
        for (k = 0; k < 2; k++) {
            work->treeMdl[i][k] = Hu3DModelLink(work->treeMdl[0][0]);
            work->treeShadowMdl[i][k] = Hu3DModelLink(work->treeShadowMdl[0][0]);
            pos.y = 110.0f;
            Hu3DModelPosSetV(work->treeMdl[i][k], &pos);
            Hu3DModelCameraSet(work->treeMdl[i][k], lbl_1_data_46C[k]);
            pos.y = 120.0f;
            Hu3DModelPosSetV(work->treeShadowMdl[i][k], &pos);
            Hu3DModelCameraSet(work->treeShadowMdl[i][k], lbl_1_data_46C[k]);
            Hu3DMotionTimeSet(work->treeMdl[i][k], maxTime * frandf());
        }
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelObjPosGet(lbl_1_bss_1A5C->obj->mdlId[0], lbl_1_data_320[i][0], &pos);
        work->unk6C[i][0] = pos;
        Hu3DModelObjPosGet(lbl_1_bss_1A5C->obj->mdlId[0], lbl_1_data_320[i][1], &pos);
        work->unk6C[i][1] = pos;
    }
    mdl1 = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x76, 0x54), HU_MEMNUM_OVL, HEAP_MODEL));
    mdl2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x76, 0x57), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelScaleSet(mdl2, 1.2f, 1.0f, 1.2f);
    work->motId2 = Hu3DJointMotion(mdl1, HuDataSelHeapReadNum(DATA_MAKE_NUM(0x76, 0x55), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(mdl1, work->motId2);
    maxTime = Hu3DMotionMaxTimeGet(mdl1);
    Hu3DModelAttrSet(mdl1, HU3D_MOTATTR_LOOP);
    for (i = 0; i < 4; i++) {
        pos = work->unk6C[i][0];
        for (k = 0; k < 2; k++) {
            work->unk42[i][k] = 0;
            work->unk22[i][k] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x76, 0x54), HU_MEMNUM_OVL, HEAP_MODEL));
            work->motId2 = Hu3DJointMotion(work->unk22[i][k], HuDataSelHeapReadNum(DATA_MAKE_NUM(0x76, 0x55), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DMotionSet(work->unk22[i][k], work->motId2);
            Hu3DModelAttrSet(work->unk22[i][k], HU3D_MOTATTR_LOOP);
            work->unk32[i][k] = Hu3DModelLink(mdl2);
            pos.y = 0.0f;
            Hu3DModelPosSetV(work->unk22[i][k], &pos);
            Hu3DModelCameraSet(work->unk22[i][k], lbl_1_data_46C[k]);
            pos.y = 10.0f;
            Hu3DModelPosSetV(work->unk32[i][k], &pos);
            Hu3DModelCameraSet(work->unk32[i][k], lbl_1_data_46C[k]);
            Hu3DMotionTimeSet(work->unk22[i][k], maxTime * frandf());
        }
    }
    Hu3DModelAttrSet(mdl1, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdl2, HU3D_ATTR_DISPOFF);
    work->unk42[0][0] = work->unk42[0][1] = 2;
    work->unk42[1][0] = work->unk42[1][1] = 0;
    work->unk42[2][0] = work->unk42[2][1] = 0;
    work->unk42[3][0] = work->unk42[3][1] = 3;
    work->unk62[0] = 1;
    Hu3DModelRotSet(work->unk22[0][0], 0.0f, 180.0f, 0.0f);
    Hu3DModelRotSet(work->unk22[0][1], 0.0f, 180.0f, 0.0f);
    work->unk62[1] = 0;
    work->unk62[2] = 0;
    work->unk62[3] = 1;
    Hu3DModelRotSet(work->unk22[3][0], 0.0f, 270.0f, 0.0f);
    Hu3DModelRotSet(work->unk22[3][1], 0.0f, 270.0f, 0.0f);
    for (i = 0; i < 4; i++) {
        for (k = 0; k < 2; k++) {
            work->unk52[i][k] = 0;
        }
    }
    work->unk8 = 0;
    fn_1_140(obj, fn_1_4AD0);
}

void fn_1_41C4(M740_STAGE *work)
{
    HuVecF playerPos;
    HuVecF treePos;
    HuVecF pos;
    float rotY;
    float dz;
    float dx;
    float t0;
    float t1;
    float angle;
    s16 side;
    s32 j;
    s32 i;

    for (i = 0; i < 2; i++) {
        Hu3DModelPosGet(lbl_1_bss_1C[i]->mdlId[0], &playerPos);
        for (j = 0; j < 3; j++) {
            Hu3DModelPosGet(work->treeMdl[j][i], &treePos);
            dx = playerPos.x - treePos.x;
            dz = playerPos.z - treePos.z;
            t0 = atan2(dz, dx);
            t1 = t0;
            angle = t1;
            rotY = 90.0 + 180.0 * (-angle / M_PI);
            Hu3DModelRotSet(work->treeMdl[j][i], 0.0f, rotY, 0.0f);
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            Hu3DModelPosGet(work->unk22[j][i], &pos);
            side = work->unk62[j];
            switch (work->unk42[j][i]) {
                case 0:
                    if (work->unk52[j][i] > 0) {
                        work->unk52[j][i]--;
                        angle = 180.0f - 180.0f * work->unk52[j][i] / 30.0f;
                        Hu3DModelRotSet(work->unk22[j][i], 0.0f, angle, 0.0f);
                        if (work->unk52[j][i] == 0) {
                            work->unk42[j][i] = 2;
                        }
                    } else if (work->unk6C[j][1 - side].z > pos.z) {
                        pos.z += 5.0f;
                        if (work->unk6C[j][1 - side].z < pos.z) {
                            pos.z = work->unk6C[j][1 - side].z;
                            work->unk52[j][i] = 30;
                        }
                    }
                    break;
                case 1:
                    if (work->unk52[j][i] > 0) {
                        work->unk52[j][i]--;
                        angle = 270.0f - 180.0f * work->unk52[j][i] / 30.0f;
                        Hu3DModelRotSet(work->unk22[j][i], 0.0f, angle, 0.0f);
                        if (work->unk52[j][i] == 0) {
                            work->unk42[j][i] = 3;
                        }
                    } else if (work->unk6C[j][1 - side].x > pos.x) {
                        pos.x += 5.0f;
                        if (work->unk6C[j][1 - side].x < pos.x) {
                            pos.x = work->unk6C[j][1 - side].x;
                            work->unk52[j][i] = 30;
                        }
                    }
                    break;
                case 2:
                    if (work->unk52[j][i] > 0) {
                        work->unk52[j][i]--;
                        angle = -(180.0f * work->unk52[j][i] / 30.0f);
                        Hu3DModelRotSet(work->unk22[j][i], 0.0f, angle, 0.0f);
                        if (work->unk52[j][i] == 0) {
                            work->unk42[j][i] = 0;
                        }
                    } else if (work->unk6C[j][side].z < pos.z) {
                        pos.z -= 5.0f;
                        if (work->unk6C[j][side].z > pos.z) {
                            pos.z = work->unk6C[j][side].z;
                            work->unk52[j][i] = 30;
                        }
                    }
                    break;
                case 3:
                    if (work->unk52[j][i] > 0) {
                        work->unk52[j][i]--;
                        angle = 90.0f - 180.0f * work->unk52[j][i] / 30.0f;
                        Hu3DModelRotSet(work->unk22[j][i], 0.0f, angle, 0.0f);
                        if (work->unk52[j][i] == 0) {
                            work->unk42[j][i] = 1;
                        }
                    } else if (work->unk6C[j][side].x < pos.x) {
                        pos.x -= 5.0f;
                        if (work->unk6C[j][side].x > pos.x) {
                            pos.x = work->unk6C[j][side].x;
                            work->unk52[j][i] = 30;
                        }
                    }
                    break;
            }
            Hu3DModelPosSetV(work->unk22[j][i], &pos);
            pos.y = 10.0f;
            Hu3DModelPosSetV(work->unk32[j][i], &pos);
        }
    }
}


void fn_1_58F0(OMOBJ *obj);

void fn_1_4AD0(OMOBJ *obj)
{
    M740_STAGE *work = obj->data;

    fn_1_2438(work, 0);
    fn_1_2438(work, 1);
    fn_1_41C4(work);
    fn_1_2938();
    MgSeqModeGet() == 5;
    if (MgSeqModeGet() == 6 && lbl_1_data_4D8 == 1) {
        fn_1_2DB0();
        lbl_1_data_4D8 = 0;
    }
    if (MgSeqModeGet() == 7) {
        work->unk8 = 0;
        fn_1_140(obj, fn_1_58F0);
    } else {
        work->unk8++;
    }
}

#pragma push
#pragma auto_inline on
void fn_1_4EB0(void)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        lbl_1_bss_94[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_3B4[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelScaleSet(lbl_1_bss_94[i].mdlId, 0.75f, 1.0f, 0.75f);
    }
    for (; i < 150; i++) {
        lbl_1_bss_94[i].mdlId = Hu3DModelLink(lbl_1_bss_94[i % 10].mdlId);
        Hu3DModelScaleSet(lbl_1_bss_94[i].mdlId, 0.75f, 1.0f, 0.75f);
    }
    for (i = 0; i < 150; i++) {
        lbl_1_bss_94[i].pos.x = 1200.0f * (frandf() - 0.5f);
        lbl_1_bss_94[i].pos.z = -4800.0f + 1000.0f * (frandf() - 0.5f);
        lbl_1_bss_94[i].pos.y = 10.0f + 540.0f * frandf();
        lbl_1_bss_94[i].pos.y += 540.0f;
        lbl_1_bss_94[i].rot.x = 360.0f * frandf();
        lbl_1_bss_94[i].rot.y = 360.0f * frandf();
        lbl_1_bss_94[i].rot.z = 360.0f * frandf();
        lbl_1_bss_94[i].vel.x = lbl_1_bss_94[i].vel.z = 0.0f;
        lbl_1_bss_94[i].vel.y = 1.5f;
        lbl_1_bss_94[i].tpLvl = 1.0f;
        Hu3DModelCameraSet(lbl_1_bss_94[i].mdlId, lbl_1_data_46C[lbl_1_bss_24]);
    }
}
#pragma pop

void fn_1_520C(void)
{
    s32 i;

    for (i = 0; i < 150; i++) {
        lbl_1_bss_94[i].vel.x += frandf() - 0.5f;
        if (lbl_1_bss_94[i].vel.x < -lbl_1_bss_94[i].vel.y) {
            lbl_1_bss_94[i].vel.x = -lbl_1_bss_94[i].vel.y;
        } else if (lbl_1_bss_94[i].vel.x > lbl_1_bss_94[i].vel.y) {
            lbl_1_bss_94[i].vel.x = lbl_1_bss_94[i].vel.y;
        }
        lbl_1_bss_94[i].vel.z += frandf() - 0.5f;
        if (lbl_1_bss_94[i].vel.z < -1.5f) {
            lbl_1_bss_94[i].vel.z = -1.5f;
        } else if (lbl_1_bss_94[i].vel.z > 1.5f) {
            lbl_1_bss_94[i].vel.z = 1.5f;
        }
        if (lbl_1_bss_94[i].pos.y < 550.0f && lbl_1_bss_94[i].pos.y > 10.0f) {
            lbl_1_bss_94[i].vel.y += 0.05f;
        }
        if (lbl_1_bss_94[i].pos.y < 110.0f && lbl_1_bss_94[i].pos.y > 10.0f) {
            lbl_1_bss_94[i].tpLvl -= 0.015f;
        }
        lbl_1_bss_94[i].pos.x += lbl_1_bss_94[i].vel.x;
        lbl_1_bss_94[i].pos.y -= 1.5f + lbl_1_bss_94[i].vel.y;
        lbl_1_bss_94[i].pos.z += lbl_1_bss_94[i].vel.z;
        lbl_1_bss_94[i].rot.x += 0.05f * (5.0f + 110.0f * frandf());
        if (lbl_1_bss_94[i].rot.x > 180.0f) {
            lbl_1_bss_94[i].rot.x -= 360.0f;
        }
        lbl_1_bss_94[i].rot.y += 0.1f * (5.0f + 110.0f * frandf());
        if (lbl_1_bss_94[i].rot.y > 180.0f) {
            lbl_1_bss_94[i].rot.y -= 360.0f;
        }
        if (lbl_1_bss_94[i].tpLvl <= 0.0f || lbl_1_bss_94[i].pos.y <= 10.0f) {
            lbl_1_bss_94[i].pos.x = 1200.0f * (frandf() - 0.5f);
            lbl_1_bss_94[i].pos.z = -4800.0f + 1000.0f * (frandf() - 0.5f);
            lbl_1_bss_94[i].pos.y = 10.0f + 540.0f * frandf();
            lbl_1_bss_94[i].pos.y += 540.0f;
            lbl_1_bss_94[i].vel.x = lbl_1_bss_94[i].vel.z = 0.0f;
            lbl_1_bss_94[i].vel.y = 1.5f;
            lbl_1_bss_94[i].tpLvl = 1.0f;
        }
        Hu3DModelPosSetV(lbl_1_bss_94[i].mdlId, &lbl_1_bss_94[i].pos);
        Hu3DModelRotSetV(lbl_1_bss_94[i].mdlId, &lbl_1_bss_94[i].rot);
        Hu3DModelTPLvlSet(lbl_1_bss_94[i].mdlId, lbl_1_bss_94[i].tpLvl);
    }
}


void fn_1_58F0(OMOBJ *obj)
{
    M740_STAGE *work = obj->data;
    HuVecF pos;
    s32 i;

    if (lbl_1_bss_24 != -1 && work->unk8 >= 60) {
        fn_1_2438(work, lbl_1_bss_24);
    } else {
        fn_1_2438(work, 0);
        fn_1_2438(work, 1);
        fn_1_41C4(work);
    }
    if (lbl_1_bss_24 != -1 && work->unk8 == 60) {
        for (i = 0; i < 51; i++) {
            Hu3DModelAttrSet(work->obj->mdlId[lbl_1_rodata_2D0[i][1 - lbl_1_bss_24]], HU3D_ATTR_DISPOFF);
        }
    }
    work->unk8++;
    if (work->unk8 == 60 && lbl_1_bss_24 != -1) {
        for (i = 0; i < 3; i++) {
            Hu3DModelKill(work->treeMdl[i][1 - lbl_1_bss_24]);
            Hu3DModelKill(work->treeShadowMdl[i][1 - lbl_1_bss_24]);
            Hu3DModelKill(work->treeMdl[i][lbl_1_bss_24]);
            Hu3DModelKill(work->treeShadowMdl[i][lbl_1_bss_24]);
        }
        for (i = 0; i < 4; i++) {
            Hu3DModelKill(work->unk22[i][1 - lbl_1_bss_24]);
            Hu3DModelKill(work->unk32[i][1 - lbl_1_bss_24]);
            Hu3DModelKill(work->unk22[i][lbl_1_bss_24]);
            Hu3DModelKill(work->unk32[i][lbl_1_bss_24]);
        }
    }
    if (lbl_1_bss_24 != -1 && work->unk8 == 60) {
        for (i = 0; i < 2; i++) {
            work->unkD4[i] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x76, 0x52), HU_MEMNUM_OVL, HEAP_MODEL));
            work->unkD8[i] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x76, 0x57), HU_MEMNUM_OVL, HEAP_MODEL));
            work->motId3 = Hu3DJointMotion(work->unkD4[i], HuDataSelHeapReadNum(DATA_MAKE_NUM(0x76, 0x53), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DMotionSet(work->unkD4[i], work->motId3);
            Hu3DModelAttrSet(work->unkD4[i], HU3D_MOTATTR_LOOP);
            Hu3DModelObjPosGet(lbl_1_bss_1A5C->obj->mdlId[0], lbl_1_data_350[i], &pos);
            pos.y = 0.0f;
            Hu3DModelPosSetV(work->unkD4[i], &pos);
            Hu3DModelRotSet(work->unkD4[i], 0.0f, lbl_1_rodata_39C[i], 0.0f);
            Hu3DModelCameraSet(work->unkD4[i], lbl_1_data_46C[lbl_1_bss_24]);
            pos.y = 10.0f;
            Hu3DModelPosSetV(work->unkD8[i], &pos);
            Hu3DModelCameraSet(work->unkD8[i], lbl_1_data_46C[lbl_1_bss_24]);
            Hu3DMotionTimeSet(work->unkD4[i], Hu3DMotionMaxTimeGet(work->unkD4[i]) * frandf());
        }
        for (i = 0; i < 4; i++) {
            work->unkDC[i] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x76, 0x54), HU_MEMNUM_OVL, HEAP_MODEL));
            work->unkE0[i] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x76, 0x57), HU_MEMNUM_OVL, HEAP_MODEL));
            work->motId4 = Hu3DJointMotion(work->unkDC[i], HuDataSelHeapReadNum(DATA_MAKE_NUM(0x76, 0x56), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DMotionSet(work->unkDC[i], work->motId4);
            Hu3DModelAttrSet(work->unkDC[i], HU3D_MOTATTR_LOOP);
            Hu3DModelObjPosGet(lbl_1_bss_1A5C->obj->mdlId[0], lbl_1_data_374[i], &pos);
            pos.y = 0.0f;
            Hu3DModelPosSetV(work->unkDC[i], &pos);
            Hu3DModelRotSet(work->unkDC[i], 0.0f, lbl_1_rodata_3A4[i], 0.0f);
            Hu3DModelCameraSet(work->unkDC[i], lbl_1_data_46C[lbl_1_bss_24]);
            pos.y = 10.0f;
            Hu3DModelPosSetV(work->unkE0[i], &pos);
            Hu3DModelCameraSet(work->unkE0[i], lbl_1_data_46C[lbl_1_bss_24]);
            Hu3DMotionTimeSet(work->unkDC[i], Hu3DMotionMaxTimeGet(work->unkDC[i]) * frandf());
        }
    }
    if (work->unk8 == 60 && lbl_1_bss_24 != -1) {
        if (lbl_1_bss_10) {
            GWMgRecordSet(6, lbl_1_data_384);
        }
        fn_1_4EB0();
    }
    if (work->unk8 > 60 && lbl_1_bss_24 != -1) {
        fn_1_520C();
    }
}

void fn_1_6C30(OMOBJ *obj);
void fn_1_6CB0(OMOBJ *obj);
void fn_1_6D14(OMOBJ *obj);
void fn_1_6D98(OMOBJ *obj);
void fn_1_6E28(OMOBJ *obj);
void fn_1_6F4C(OMOBJ *obj);
void fn_1_7080(OMOBJ *obj);
void fn_1_6FAC(OMOBJ *obj);
void fn_1_7FF8(OMOBJ *obj);
void fn_1_88C8(OMOBJ *obj);
void fn_1_1168(M740_CAMERA *work, u16 no);

#pragma push
#pragma auto_inline on
void fn_1_6840(M740_PLAYER *player, s32 motNo, float shift, u32 attr)
{
    if (player->motNo != motNo) {
        player->motNo = motNo;
        CharMotionShiftSet(player->charNo, player->player->omObj->mtnId[motNo], 0.0f, shift, attr);
    }
}

void fn_1_68BC(OMOBJ *obj)
{
    M740_PLAYER *work = obj->data;
    s32 camBit;
    s32 flag;
    MGACTOR_PARAM param = { 0 };

    work->time = 0;
    work->charNo = GwPlayerConf[work->no].charNo;
    flag = 1;
    if (GwPlayerConf[work->no].grpNo != 0 && GwPlayerConf[work->no].grpNo != 2) {
        flag = 0;
    }
    work->grpNo = (flag) ? 0 : 1;
    work->padNo = GwPlayerConf[work->no].padNo;
    work->comDif = GwPlayerConf[work->no].comDif;
    work->unk4 = 0;
    work->unk18 = 0;
    work->unk1C = 0;
    camBit = (work->grpNo == 0) ? 1 : 2;
    if (work->grpNo == 0) {
        lbl_1_bss_1C[0]->playerNo[lbl_1_bss_2C] = work->no;
        work->slot = lbl_1_bss_2C++;
    } else {
        lbl_1_bss_1C[1]->playerNo[lbl_1_bss_28 - 2] = work->no;
        work->slot = lbl_1_bss_28++;
    }
    param.height = 150.0f;
    param.radius = 40.0f;
    param.param = work->no;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = NULL;
    param.correctHook = NULL;
    work->player = MgPlayerCreate(work->no, &param, 4, camBit, 1, lbl_1_data_4C4);
    work->type = GwPlayerConf[work->no].type;
    MgPlayerComStkOn(work->player);
    Hu3DModelCameraSet(work->player->actor->mdlId, camBit);
    MgPlayerDespawn(work->player);
    Hu3DModelShadowSet(work->player->actor->mdlId);
    work->player->actor->gravity = 0.0f;
    Hu3DModelAttrSet(work->player->actor->mdlId, HU3D_ATTR_DISPOFF);
    fn_1_6840(work, 0, 5.0f, 0x40000001);
    fn_1_140(obj, fn_1_6C30);
}

void fn_1_6C30(OMOBJ *obj)
{
    M740_PLAYER *work = obj->data;

    work->time++;
    if (MgSeqModeGet() == 5) {
        work->player->actor->gravity = 0.0f;
        work->time = 0;
        fn_1_140(obj, fn_1_6CB0);
        return;
    }
}

void fn_1_6CB0(OMOBJ *obj)
{
    M740_PLAYER *work = obj->data;

    if (MgSeqModeGet() == 5) {
        MgPlayerComStkOff(work->player);
        work->time = 0;
        fn_1_140(obj, fn_1_6D14);
        return;
    }
}

void fn_1_6D14(OMOBJ *obj)
{
    M740_PLAYER *work = obj->data;

    work->time++;
    if (work->type) {
        fn_1_7080(obj);
    }
    if (MgSeqModeGet() == 6) {
        MgPlayerComStkOn(work->player);
        work->time = 0;
        fn_1_140(obj, fn_1_6D98);
        return;
    }
}

void fn_1_6D98(OMOBJ *obj)
{
    M740_PLAYER *work = obj->data;

    work->time++;
    if (MgSeqModeGet() == 7) {
        work->time = 0;
        if (lbl_1_bss_24 != -1) {
            fn_1_140(obj, fn_1_6E28);
            return;
        } else {
            fn_1_140(obj, fn_1_6F4C);
            return;
        }
    }
}

void fn_1_6E28(OMOBJ *obj)
{
    M740_PLAYER *work = obj->data;

    work->time++;
    if (work->time == 60) {
        fn_1_6840(work, 1, 5.0f, 0x40000001);
    }
    if (work->time >= 60) {
        Hu3DModelPosSetV(work->player->actor->mdlId, &lbl_1_data_494[work->slot]);
        Hu3DModelRotSet(work->player->actor->mdlId, 0.0f, 180.0f, 0.0f);
    }
    if (MgSeqModeGet() == 8) {
        fn_1_140(obj, fn_1_6FAC);
        return;
    }
}

void fn_1_6F4C(OMOBJ *obj)
{
    M740_PLAYER *work = obj->data;

    work->time++;
    if (MgSeqModeGet() == 8) {
        fn_1_140(obj, fn_1_6FAC);
        return;
    }
}

void fn_1_6FAC(OMOBJ *obj)
{
    M740_PLAYER *work = obj->data;

    if (work->unk4) {
        fn_1_6840(work, 2, 4.0f, 0);
    } else {
        fn_1_6840(work, 3, 4.0f, 0);
    }
}

void fn_1_7080(OMOBJ *obj)
{
    M740_PLAYER *work = obj->data;
    M740_TEAM *team;

    if (work->unk24 > 0) {
        work->unk24--;
        work->unk28 = 0;
    } else {
        if (frandf() > lbl_1_data_40[work->comDif]) {
            work->unk28 = lbl_1_data_3C8[frandmod(6)];
        } else {
            team = lbl_1_bss_1C[work->grpNo];
            work->unk28 = lbl_1_data_3C8[team->unk6C[team->unk62 / 3]];
        }
        work->unk24 = lbl_1_data_30[work->comDif][0] + frandmod(lbl_1_data_30[work->comDif][1] - lbl_1_data_30[work->comDif][0]);
    }
}

void fn_1_71D8(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s16 i;
    s16 fade;
    float angle;
    float speed;

    if (particle->count >= 32) {
        particle->attr |= 2;
    } else if (particle->count != 0) {
        if (particle->count == 1) {
            data = particle->data;
            for (i = 0; i < particle->maxCnt; i++, data++) {
                angle = (360.0f * i) / particle->maxCnt;
                speed = 110.0f + 30.0f * frandf();
                data->pos.x = speed * HuSin(angle);
                data->pos.y = 5.0f;
                data->pos.z = 20.0 + speed * HuCos(angle);
                speed = 5.0f + frandf();
                data->vel.x = speed * HuSin(angle);
                data->vel.y = 0.0f;
                data->vel.z = speed * HuCos(angle);
                data->color.a = 255;
                data->scale = 40.0f + 25.0f * frandf();
            }
        }
        data = particle->data;
        for (i = 0; i < particle->maxCnt; i++, data++) {
            VECAdd(&data->vel, &data->pos, &data->pos);
            data->vel.x *= 0.85f;
            data->vel.z *= 0.85f;
            fade = 9;
            if (data->color.a > fade) {
                data->color.a -= fade;
            } else {
                data->color.a = 0;
            }
            data->scale *= 1.04f;
        }
    }
}

void fn_1_74FC(M740_TEAM *team, s32 i)
{
    HuVecF pos;

    Hu3DModelObjPosGet(team->mdlId[i + 1], lbl_1_data_F4[i + 4], &pos);
    Hu3DModelPosSetV(team->particleId[i], &pos);
    Hu3DParticleAttrReset(team->particleId[i], 2);
    Hu3DParticleCntSet(team->particleId[i], 0);
    Hu3DModelAttrReset(team->particleId[i], HU3D_ATTR_DISPOFF);
    Hu3DParticleAnimModeSet(team->particleId[i], 0);
}

void fn_1_75C4(M740_TEAM *team, s32 motNo, s32 mdl, u32 attr)
{
    float time;

    Hu3DMotionSet(team->mdlId[mdl], team->motId[mdl][motNo]);
    if (attr == HU3D_MOTATTR_LOOP) {
        Hu3DModelAttrSet(team->mdlId[mdl], HU3D_MOTATTR_LOOP);
    } else {
        Hu3DModelAttrReset(team->mdlId[mdl], HU3D_MOTATTR_LOOP);
    }
    team->motNo[mdl] = motNo;
    if (motNo == 5) {
        time = Hu3DMotionTimeGet(team->mdlId[0]);
        Hu3DMotionTimeSet(team->mdlId[mdl], time);
    }
}

void fn_1_76AC(M740_TEAM *team, float speed)
{
    s32 i;

    if (speed != team->unk80) {
        for (i = 0; i < 5; i++) {
            Hu3DMotionSpeedSet(team->mdlId[i], speed);
        }
        team->unk80 = speed;
    }
}

void fn_1_7728(OMOBJ *obj)
{
    M740_TEAM *work = obj->data;
    s32 i;
    s32 j;

    work->unk94 = 0;
    for (i = 0; i < 5; i++) {
        work->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_98[work->no][i], HU_MEMNUM_OVL, HEAP_MODEL));
        if (work->no == 0) {
            Hu3DModelCameraSet(work->mdlId[i], 1);
        } else {
            Hu3DModelCameraSet(work->mdlId[i], 2);
        }
        Hu3DModelShadowSet(work->mdlId[i]);
        for (j = 0; j < 6; j++) {
            work->motId[i][j] = Hu3DJointMotion(work->mdlId[i], HuDataSelHeapReadNum(lbl_1_rodata_C0[i][j], HU_MEMNUM_OVL, HEAP_MODEL));
        }
        fn_1_75C4(work, 0, i, HU3D_MOTATTR_LOOP);
        Hu3DMotionSpeedSet(work->mdlId[i], 3.0f);
    }
    Hu3DModelPosSetV(work->mdlId[0], &lbl_1_data_470[work->no]);
    work->unk84 = lbl_1_data_470[work->no].z;
    work->unk60 = 0;
    work->mode = 0;
    work->unk8C = 1;
    work->unk90 = 0;
    work->unk80 = 2.9f;
    for (i = 0; i < 4; i++) {
        work->unk64[i] = i;
        work->unk74[i] = i % 2;
    }
    for (i = 0; i < 4; i++) {
        work->unk6C[i] = lbl_1_bss_1A78[i];
    }
    work->unk62 = -1;
    for (i = 0; i < 4; i++) {
        work->particleId[i] = Hu3DParticleCreate(lbl_1_bss_18, 12);
        Hu3DModelScaleSet(work->particleId[i], 1.0f, 1.0f, 1.0f);
        Hu3DModelLayerSet(work->particleId[i], 1);
        Hu3DParticleColSet(work->particleId[i], 255, 255, 255);
        Hu3DParticleScaleSet(work->particleId[i], 1.0f);
        Hu3DParticleBlendModeSet(work->particleId[i], 0);
        Hu3DParticleHookSet(work->particleId[i], fn_1_71D8);
        Hu3DModelAttrSet(work->particleId[i], HU3D_ATTR_DISPOFF);
        Hu3DParticleTPLvlSet(work->particleId[i], 1.0f);
        Hu3DParticleCntSet(work->particleId[i], 0);
        Hu3DParticleAnimModeSet(work->particleId[i], 0);
        if (work->no == 0) {
            Hu3DModelCameraSet(work->particleId[i], 1);
        } else {
            Hu3DModelCameraSet(work->particleId[i], 2);
        }
    }
    fn_1_140(obj, fn_1_7FF8);
}

void fn_1_7B4C(M740_TEAM *team)
{
    s32 k;
    s32 i;
    s32 j;
    u16 tmp;

    for (k = 0; k < 10; k++) {
        for (i = 0; i < 4; i++) {
            j = frandmod(4);
            tmp = team->unk64[i];
            team->unk64[i] = team->unk64[j];
            team->unk64[j] = tmp;
        }
        for (i = 0; i < 4; i++) {
            j = frandmod(4);
            tmp = team->unk6C[i];
            team->unk6C[i] = team->unk6C[j];
            team->unk6C[j] = tmp;
        }
    }
}

void fn_1_7C30(s16 no, s16 flag)
{
    s32 i;
    HU3D_MODEL *model;
    Mtx mtx;
    HuVecF pos;
    HuVecF rot;

    Hu3DMotionCalc(lbl_1_bss_1C[no]->mdlId[0]);
    if (flag == 0) {
        for (i = 0; i < 2; i++) {
            Hu3DModelObjMtxGet(lbl_1_bss_1C[no]->mdlId[0], lbl_1_data_13C[i], mtx);
            Hu3DMtxTransGet(mtx, &pos);
            Hu3DMtxRotGet(mtx, &rot);
            model = &Hu3DData[lbl_1_bss_30[lbl_1_bss_1C[no]->playerNo[i]]->player->actor->mdlId];
            mtxRot(model->mtx, 0.0f, 180.0f, 0.0f);
            mtxRotCat(model->mtx, rot.x, rot.y, rot.z);
            Hu3DModelPosSetV(lbl_1_bss_30[lbl_1_bss_1C[no]->playerNo[i]]->player->actor->mdlId, &pos);
            Hu3DModelAttrReset(lbl_1_bss_30[lbl_1_bss_1C[no]->playerNo[i]]->player->actor->mdlId, HU3D_ATTR_DISPOFF);
        }
    } else {
        Hu3DModelPosGet(lbl_1_bss_1C[no]->mdlId[0], &pos);
    }
    lbl_1_bss_44->center[no] = pos;
    if (flag == 1) {
        Hu3DModelRotSet(lbl_1_bss_1C[no]->mdlId[0], 0.0f, 135.0f, 0.0f);
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelObjMtxGet(lbl_1_bss_1C[no]->mdlId[0], lbl_1_data_F4[i], mtx);
        Hu3DMtxTransGet(mtx, &pos);
        Hu3DMtxRotGet(mtx, &rot);
        model = &Hu3DData[lbl_1_bss_1C[no]->mdlId[i + 1]];
        mtxRot(model->mtx, 0.0f, 0.0f, 0.0f);
        mtxRotCat(model->mtx, rot.x, rot.y, rot.z);
        Hu3DModelPosSetV(lbl_1_bss_1C[no]->mdlId[i + 1], &pos);
    }
}

void fn_1_7FF8(OMOBJ *obj)
{
    M740_TEAM *work = obj->data;
    s32 i;
    s32 j;
    HuVecF pos;

    work->unk94++;
    if (work->unk94 == 5) {
        for (i = 0; i < 5; i++) {
            fn_1_75C4(work, 4, i, HU3D_MOTATTR_LOOP);
        }
    } else if (work->unk94 == 60) {
        if (work->no == 0) {
            HuAudFXPlayVolPan(0x62D, 127, 64);
        }
        fn_1_75C4(work, 1, 1, 0);
    } else if (work->unk94 == 100) {
        if (work->no == 0) {
            HuAudFXPlayVolPan(0x62D, 127, 64);
        }
        fn_1_75C4(work, 1, 4, 0);
    } else if (work->unk94 == 140) {
        if (work->no == 0) {
            HuAudFXPlayVolPan(0x62D, 127, 64);
        }
        fn_1_75C4(work, 1, 2, 0);
    } else if (work->unk94 == 180) {
        if (work->no == 0) {
            HuAudFXPlayVolPan(0x62D, 127, 64);
        }
        fn_1_75C4(work, 1, 3, 0);
    }
    if (work->unk94 > 60 && work->motNo[1] == 1 && Hu3DMotionEndCheck(work->mdlId[1])) {
        fn_1_75C4(work, 5, 1, HU3D_MOTATTR_LOOP);
        fn_1_74FC(work, 0);
        if (work->no == 0) {
            HuAudFXPlayVolPan(0x635, 127, 64);
        }
    }
    if (work->unk94 > 100 && work->motNo[4] == 1 && Hu3DMotionEndCheck(work->mdlId[4])) {
        fn_1_75C4(work, 5, 4, HU3D_MOTATTR_LOOP);
        fn_1_74FC(work, 3);
        if (work->no == 0) {
            HuAudFXPlayVolPan(0x635, 127, 64);
        }
    }
    if (work->unk94 > 140 && work->motNo[2] == 1 && Hu3DMotionEndCheck(work->mdlId[2])) {
        fn_1_75C4(work, 5, 2, HU3D_MOTATTR_LOOP);
        fn_1_74FC(work, 1);
        if (work->no == 0) {
            HuAudFXPlayVolPan(0x635, 127, 64);
        }
    }
    if (work->unk94 > 180) {
        if (work->mode == 0) {
            if (Hu3DMotionEndCheck(work->mdlId[3])) {
                for (i = 0; i < 5; i++) {
                    fn_1_75C4(work, 2, i, 0);
                }
                fn_1_74FC(work, 2);
                if (work->no == 0) {
                    HuAudFXPlayVolPan(0x635, 127, 64);
                }
                work->mode = 1;
            }
        } else if (work->mode == 1 && Hu3DMotionEndCheck(work->mdlId[0])) {
            Hu3DModelPosGet(work->mdlId[0], &pos);
            work->unk84 -= 538.29f;
            pos.z = work->unk84;
            Hu3DModelPosSetV(work->mdlId[0], &pos);
            for (i = 0; i < 5; i++) {
                fn_1_75C4(work, 4, i, HU3D_MOTATTR_LOOP);
            }
            fn_1_7C30(work->no, 0);
            for (i = 0; i < 2; i++) {
                fn_1_74FC(work, i);
            }
            if (work->no == 0) {
                HuAudFXPlayVolPan(0x635, 127, 64);
            }
            fn_1_1168(lbl_1_bss_44, work->no);
            work->mode = 2;
            work->unk60 = 0;
        }
    }
    if (MgSeqModeGet() == 5) {
        fn_1_76AC(work, 3.0f);
        work->unk94 = 0;
        fn_1_140(obj, fn_1_88C8);
        return;
    }
    fn_1_7C30(work->no, 0);
}

u16 fn_1_8840(M740_PLAYER *work)
{
    s32 padNo = work->padNo;
    u16 btn = HuPadBtnDown[padNo];

    if (btn & 0x4000) {
        btn |= 0x40;
    }
    if (btn & 0x2000) {
        btn |= 0x20;
    }
    return btn;
}

u16 fn_1_88A8(s32 no)
{
    return lbl_1_bss_30[no]->unk28;
}


void fn_1_2B70(s16 team, s16 side, s16 mode);

void fn_1_88C8(OMOBJ *obj)
{
    M740_TEAM *work = obj->data;
    M740_PLAYER *player;
    s32 i;
    s32 mdl;
    s32 side;
    s32 cnt;
    s32 playerNo;
    s32 btnNo;
    s32 btn;
    s32 btn2;
    HuVecF pos;

    if (MgSeqModeGet() >= 5) {
        Hu3DModelPosGet(work->mdlId[0], &pos);
        fn_1_76AC(work, 3.0f);
        switch (work->unk62) {
            case -1:
                fn_1_7B4C(work);
                work->unk62 = 0;
                break;
            case 0:
            case 3:
            case 6:
            case 9:
                side = work->unk74[work->unk62 / 3];
                player = lbl_1_bss_30[work->playerNo[side]];
                lbl_1_bss_54[work->no * 2 + side].unkC = work->unk6C[work->unk62 / 3];
                if (MgSeqModeGet() == 5) {
                    fn_1_2B70(work->no, side, 1);
                    if (player->type) {
                        player->unk24 = lbl_1_data_30[player->comDif][0] + frandmod(lbl_1_data_30[player->comDif][1] - lbl_1_data_30[player->comDif][0]);
                    }
                }
                work->unk62++;
                break;
            case 1:
            case 4:
            case 7:
            case 10:
                side = work->unk74[work->unk62 / 3];
                playerNo = work->playerNo[side];
                player = lbl_1_bss_30[playerNo];
                btnNo = work->unk6C[work->unk62 / 3];
                if (player->unk18 > 0) {
                    player->unk18--;
                    fn_1_76AC(work, 10.0f);
                    break;
                }
                if (player->type) {
                    btn = btn2 = fn_1_88A8(playerNo);
                } else {
                    btn = btn2 = fn_1_8840(player);
                }
                if (MgSeqModeGet() == 5) {
                    if (btn & lbl_1_data_3D4[btnNo]) {
                        if (work->no == 0) {
                            HuAudFXPlayVolPan(0x633, 127, 64);
                        } else {
                            HuAudFXPlayVolPan(0x634, 127, 64);
                        }
                        omVibrate(playerNo, 30, 7, 3);
                        fn_1_2B70(work->no, side, 3);
                        player->unk18 = 60;
                    } else if (btn2 & lbl_1_data_3C8[btnNo]) {
                        if (work->no == 0) {
                            HuAudFXPlayVolPan(0x631, 127, 64);
                            HuAudFXPlayVolPan(0x62D, 127, 64);
                        } else {
                            HuAudFXPlayVolPan(0x632, 127, 64);
                            HuAudFXPlayVolPan(0x62E, 127, 64);
                        }
                        fn_1_2B70(work->no, side, 2);
                        mdl = work->unk64[work->unk62 / 3] + 1;
                        fn_1_75C4(work, 1, mdl, 0);
                        player->unk28 = 0;
                        work->unk62++;
                    }
                }
                break;
            case 2:
            case 5:
            case 8:
            case 11:
                side = work->unk74[work->unk62 / 3];
                player = lbl_1_bss_30[work->playerNo[side]];
                mdl = work->unk64[work->unk62 / 3] + 1;
                if (Hu3DMotionEndCheck(work->mdlId[mdl])) {
                    fn_1_75C4(work, 5, mdl, HU3D_MOTATTR_LOOP);
                    fn_1_74FC(work, mdl - 1);
                    if (work->no == 0) {
                        HuAudFXPlayVolPan(0x635, 127, 64);
                    } else {
                        HuAudFXPlayVolPan(0x636, 127, 64);
                    }
                    work->unk62++;
                }
                break;
            case 12:
                for (i = 0; i < 5; i++) {
                    fn_1_75C4(work, work->unk8C + 2, i, 0);
                }
                if (work->unk8C == 1) {
                    fn_1_76AC(work, 2.0f);
                    if (work->no == 0) {
                        HuAudFXPlayVolPan(0x62F, 127, 64);
                    } else {
                        HuAudFXPlayVolPan(0x630, 127, 64);
                    }
                }
                work->unk8E = 0;
                lbl_1_bss_44->zoom[work->no] = 1.0f + 2.0f * work->unk8C;
                work->unk62++;
                break;
            case 13:
                work->unk8E++;
                if (work->unk8C == 1) {
                    fn_1_76AC(work, 2.0f);
                    if (work->unk8E == 22.0f) {
                        for (i = 2; i < 4; i++) {
                            fn_1_74FC(work, i);
                        }
                        omVibrate(work->playerNo[0], 10, 7, 3);
                        omVibrate(work->playerNo[1], 10, 7, 3);
                        if (work->no == 0) {
                            HuAudFXPlayVolPan(0x635, 127, 64);
                        } else {
                            HuAudFXPlayVolPan(0x636, 127, 64);
                        }
                    }
                    if (work->unk8E == 23.0f) {
                        for (i = 0; i < 2; i++) {
                            fn_1_74FC(work, i);
                        }
                    }
                }
                cnt = 0;
                for (i = 1; i < 5; i++) {
                    if (Hu3DMotionEndCheck(work->mdlId[i])) {
                        cnt++;
                    }
                }
                if (cnt >= 4) {
                    Hu3DModelPosGet(work->mdlId[0], &pos);
                    if (work->unk8C == 0) {
                        work->unk84 -= 538.29f;
                    } else {
                        work->unk84 -= 1614.87f;
                    }
                    pos.z = work->unk84;
                    Hu3DModelPosSetV(work->mdlId[0], &pos);
                    for (i = 0; i < 5; i++) {
                        fn_1_75C4(work, 4, i, HU3D_MOTATTR_LOOP);
                    }
                    fn_1_7C30(work->no, 0);
                    if (work->unk8C != 1) {
                        for (i = 0; i < 4; i++) {
                            fn_1_74FC(work, i);
                        }
                        if (work->no == 0) {
                            HuAudFXPlayVolPan(0x635, 127, 64);
                        } else {
                            HuAudFXPlayVolPan(0x636, 127, 64);
                        }
                    }
                    fn_1_1168(lbl_1_bss_44, work->no);
                    work->unk62++;
                    work->unk8C = 1;
                }
                break;
            case 14:
                if (fn_1_1728(lbl_1_bss_44, work->no) == 1) {
                    work->unk62 = -1;
                }
                break;
        }
    }
    if (lbl_1_bss_24 != -1) {
        if (MgSeqModeGet() == 7 && MgSeqFrameNoGet() == 60 && work->no != lbl_1_bss_24) {
            for (i = 0; i < 5; i++) {
                Hu3DModelAttrSet(work->mdlId[i], HU3D_ATTR_DISPOFF);
            }
        }
        if (MgSeqModeGet() > 7 || (MgSeqModeGet() == 7 && MgSeqFrameNoGet() >= 60)) {
            Hu3DModelPosSetV(work->mdlId[0], &lbl_1_data_488);
            fn_1_7C30(work->no, 1);
        } else {
            fn_1_7C30(work->no, 0);
        }
    } else {
        fn_1_7C30(work->no, 0);
    }
}
#pragma pop
