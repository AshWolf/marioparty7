#include "math.h"
#include "string.h"
#include "dolphin.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/mg/actman.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"

typedef struct M705_CAMERA_s {
    HuVecF pos; // 0x00
    HuVecF target; // 0x0C
    u8 unk18[4]; // 0x18
} M705_CAMERA; // size 0x1C

typedef struct M705_GAME_s {
    OMOBJ *mdlObj; // 0x00
    s16 unk4; // 0x04
    s16 motId; // 0x06
    s16 unk8; // 0x08
    s16 unkA; // 0x0A
    float unkC[6]; // 0x0C
    u32 score[4]; // 0x24
    HU3D_MODELID animMdlId[4]; // 0x34
    s32 animMotId[4]; // 0x3C
} M705_GAME; // size 0x4C

typedef struct M705_PLAYER_s {
    MGPLAYER *player; // 0x00
    s16 unk4; // 0x04
    s16 no; // 0x06
    s16 playerNo; // 0x08
    s16 grpNo; // 0x0A
    s16 charNo; // 0x0C
    s16 padNo; // 0x0E
    s32 motNo; // 0x10
    s32 time; // 0x14
    s16 unk18; // 0x18
    s16 unk1A; // 0x1A
    s16 unk1C; // 0x1C
    s16 unk1E; // 0x1E
    float unk20; // 0x20
    s16 unk24[3]; // 0x24
    s16 type; // 0x2A
    s16 comDif; // 0x2C
    s16 unk2E; // 0x2E
    s16 unk30; // 0x30
    u8 unk32[2]; // 0x32
} M705_PLAYER; // size 0x34

void fn_1_52C(OMOBJ *obj);
void fn_1_634(OMOBJ *obj);
void fn_1_684(OMOBJ *obj);
void fn_1_D5C(OMOBJ *obj);
void fn_1_11D0(OMOBJ *obj);
void fn_1_2E70(OMOBJ *obj);
void fn_1_2288(OMOBJ *obj);
void fn_1_261C(OMOBJ *obj);

void fn_1_3158(OMOBJ *obj);
void fn_1_32A0(OMOBJ *obj);
void fn_1_3308(OMOBJ *obj);
void fn_1_37A0(OMOBJ *obj);
void fn_1_510C(OMOBJ *obj);
void fn_1_5B20(OMOBJ *obj);
void fn_1_5CA0(OMOBJ *obj);
void fn_1_46E8(OMOBJ *obj);

void fn_1_284(s16 mode, s16 frameNo);
void fn_1_2FC(s16 mode, s16 frameNo);
void fn_1_300(s16 mode, s16 frameNo);
void fn_1_374(s16 mode, s16 frameNo);
void fn_1_378(s16 mode, s16 frameNo);
void fn_1_3CC(s16 mode, s16 frameNo);
void fn_1_3D0(s16 mode, s16 frameNo);
void fn_1_3D4(s16 mode, s16 frameNo);
void fn_1_3D8(s16 mode, s16 frameNo);
void fn_1_2A9C(MGPLAYER *player);
void fn_1_2B24(MGPLAYER *player);

MGSEQ_PARAM lbl_1_data_0 = { 20, 0, fn_1_284, fn_1_2FC, fn_1_300, fn_1_374, fn_1_378, fn_1_3CC, fn_1_3D0, fn_1_3D4, fn_1_3D8 };
s32 lbl_1_data_28[2] = { -1, 0 };
char lbl_1_data_30[] = "mg705-null-cha01";
char lbl_1_data_41[] = "mg705-null-cha2";
char lbl_1_data_51[] = "mg705-null-cha3";
char lbl_1_data_61[] = "mg705-null-cha4";
char *lbl_1_data_74[] = { lbl_1_data_30, lbl_1_data_41, lbl_1_data_51, lbl_1_data_61 };
char lbl_1_data_84[] = "mg705-null-A";
char lbl_1_data_91[] = "mg705-null-A1";
char lbl_1_data_9F[] = "mg705-null-A2";
char lbl_1_data_AD[] = "mg705-null-A3";
char lbl_1_data_BB[] = "mg705-null-A4";
char *lbl_1_data_CC[] = { lbl_1_data_84, lbl_1_data_91, lbl_1_data_9F, lbl_1_data_AD, lbl_1_data_BB };
char lbl_1_data_E0[] = "mg705-null-A5";
char lbl_1_data_EE[] = "mg705-null-A6";
char lbl_1_data_FC[] = "mg705-null-A7";
char lbl_1_data_10A[] = "mg705-null-A8";
char lbl_1_data_118[] = "mg705-null-A9";
char *lbl_1_data_128[] = { lbl_1_data_E0, lbl_1_data_EE, lbl_1_data_FC, lbl_1_data_10A, lbl_1_data_118 };
MGSCORE *lbl_1_data_13C[4] = { NULL };
HUSPR_GROUPID lbl_1_data_14C[4] = { 0 };
HuVecF lbl_1_data_154 = { 0.0f, 100.0f, 1000.0f };
HuVecF lbl_1_data_160 = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_16C[9] = {
    { 0.0f, 200.0f, 0.0f },
    { -300.0f, 10.0f, 0.0f },
    { -100.0f, 10.0f, 0.0f },
    { 100.0f, 10.0f, 0.0f },
    { 300.0f, 10.0f, 0.0f },
    { 0.0f, 1.0f, 1420.0f },
    { 0.0f, 1.0f, 1310.0f },
    { -135.0f, 1.0f, 1470.0f },
    { 135.0f, 1.0f, 1470.0f },
};
unsigned int lbl_1_data_1D8[7] = { 0xB00000, 0xB0000B, 0xB0001D, 0xB0001E, 0xB00006, 0xB00007, 0 };
MGPLAYER_MODE_FUNC lbl_1_data_1F4[MGPLAYER_MODE_MAX] = { fn_1_2A9C, fn_1_2B24 };
s32 lbl_1_data_23C[4] = { 1, 1, 8, 2 };
HU3D_PARMAN_PARAM lbl_1_data_24C[4] = {
    { 40, 0, 0.025f, 90.0f, 90.0f, { 0.0f, 0.05f, 0.0f }, 1.0f, 0.98f, 60.0f, 0.98f, 1,
      { { 255, 255, 255, 112 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
      { { 255, 255, 255, 48 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } } },
    { 40, 0, 0.025f, 90.0f, 90.0f, { 0.0f, 0.05f, 0.0f }, 1.0f, 0.98f, 60.0f, 0.98f, 1,
      { { 255, 255, 255, 112 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
      { { 255, 255, 255, 48 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } } },
    { 40, 0, 0.2f, 90.0f, 90.0f, { 0.0f, 0.05f, 0.0f }, 1.0f, 0.98f, 60.0f, 0.98f, 1,
      { { 255, 255, 255, 255 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
      { { 255, 255, 255, 64 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } } },
    { 40, 0, 0.05f, 90.0f, 90.0f, { 0.0f, 0.05f, 0.0f }, 1.0f, 0.98f, 60.0f, 0.98f, 1,
      { { 255, 255, 255, 255 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
      { { 255, 255, 255, 64 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } } },
};

s16 lbl_1_bss_C8[4][6];
M705_GAME *lbl_1_bss_C4;
s16 lbl_1_bss_BC[4];
M705_PLAYER *lbl_1_bss_AC[4];
s32 lbl_1_bss_A8;
s16 lbl_1_bss_A4;
u8 lbl_1_bss_98[0xC]; /* unused in the target */
void *lbl_1_bss_94;
ANIMDATA *lbl_1_bss_90;
s32 lbl_1_bss_8C; /* unused in the target */
HU3D_PARMANID lbl_1_bss_C[4][16];
s32 lbl_1_bss_8;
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

void fn_1_260(void);

void ObjectSetup(void)
{
    lbl_1_bss_4 = MgActorObjectSetup();
    {
        HuVecF pos = { -100.0f, 8000.0f, 0.0f };
        HuVecF up = { 0.0f, 1.0f, 0.0f };
        HuVecF target = { 0.0f, 0.0f, 0.0f };
        Hu3DShadowMultiCreate(24.0f, 10.0f, 10000.0f, 1);
        Hu3DShadowMultiColSet(0, 0, 0, 1);
        Hu3DShadowMultiPosSet(&pos, &up, &target, 1);
        Hu3DShadowMultiTPLvlSet(0.5f, 1);
    }
    HuPrcChildCreate(fn_1_260, 100, 0x3000, 0, lbl_1_bss_4);
}

void fn_1_260(void)
{
    MgSeqCreate(&lbl_1_data_0);
    while (TRUE) {
        MgActorExec();
        HuPrcVSleep();
    }
}

void fn_1_284(s16 mode, s16 frameNo)
{
    OMOBJ *obj;

    obj = omAddObjEx(lbl_1_bss_4, 100, 0, 0, 0, fn_1_52C);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, 4, HU_MEMNUM_OVL);
    memset(obj->data, 0, 4);
    MgSeqModeNext();
}

void fn_1_2FC(s16 mode, s16 frameNo)
{
}

void fn_1_300(s16 mode, s16 frameNo)
{
    if (lbl_1_data_28[0] == -1) {
        if (lbl_1_bss_0 == 5) {
            lbl_1_data_28[0] = HuAudSStreamPlay(0x35);
        }
        lbl_1_bss_0++;
    }
}

void fn_1_374(s16 mode, s16 frameNo)
{
}

void fn_1_378(s16 mode, s16 frameNo)
{
    if (lbl_1_data_28[0] != -1) {
        HuAudSStreamFadeOut(lbl_1_data_28[0], 1000);
        lbl_1_data_28[0] = -1;
    }
}

void fn_1_3CC(s16 mode, s16 frameNo)
{
}

void fn_1_3D0(s16 mode, s16 frameNo)
{
}

void fn_1_3D4(s16 mode, s16 frameNo)
{
}

void fn_1_3D8(s16 mode, s16 frameNo)
{
}

/* An unreferenced zero word in the target (0x44) */
const float lbl_1_rodata_44 = 0.0f;

static const u8 boxColorTbl[4][3] = {
    { 0xFF, 0x0F, 0x14 },
    { 0x10, 0x97, 0xFF },
    { 0x00, 0xF6, 0x0C },
    { 0xFC, 0xE4, 0x05 },
};
static const float comJumpRateTbl[4] = { 0.4f, 0.6f, 0.8f, 1.0f };
static const s32 fileTbl[16] = {
    DATA_MAKE_NUM(0x54, 0x01), DATA_MAKE_NUM(0x54, 0x02), DATA_MAKE_NUM(0x54, 0x03), DATA_MAKE_NUM(0x54, 0x04),
    DATA_MAKE_NUM(0x54, 0x05), DATA_MAKE_NUM(0x54, 0x06), DATA_MAKE_NUM(0x54, 0x07), DATA_MAKE_NUM(0x54, 0x08),
    DATA_MAKE_NUM(0x54, 0x09), DATA_MAKE_NUM(0x54, 0x1C), DATA_MAKE_NUM(0x54, 0x13), DATA_MAKE_NUM(0x54, 0x00),
    DATA_MAKE_NUM(0x54, 0x0A), DATA_MAKE_NUM(0x54, 0x0B), DATA_MAKE_NUM(0x54, 0x0C), DATA_MAKE_NUM(0x54, 0x0D),
};
static const s32 layerTbl[6] = { 2, 3, 4, 5, 7, 7 };
static const s32 cameraTbl[6] = { 1, 1, 1, 1, 1, 1 };
static const float scrollPosTbl[6][2] = {
    { -46.0f, -1929.0f },
    { -140.0f, -1674.0f },
    { -215.0f, -1280.0f },
    { -393.0f, -591.0f },
    { -327.0f, 805.0f },
    { -409.0f, 1149.0f },
};
static const float posTbl[6] = { 100.0f, 300.0f, 600.0f, 400.0f, 200.0f, 500.0f };
static const float scrollSpeedTbl[6] = { 2.0f, 3.0f, 5.0f, 8.0f, 17.0f, 30.0f };
static const s16 orderTbl[6] = { 0, 1, 2, 1, 3, 1 };

static inline void fn_1_SePlayPos(s16 cameraBit, HuVecF *pos, s16 seId)
{
    HuVecF pos2D;
    s16 pan;

    Hu3D3Dto2D(pos, cameraBit, &pos2D);
    if (cameraBit == 1) {
        if (pos2D.x > 449.0f) {
            pan = 80;
        } else if (pos2D.x < 126.0f) {
            pan = 48;
        } else {
            pan = 48.0f + 32.0f * (pos2D.x - 126.0f) / 323.0f;
        }
    }
    HuAudFXPlayVolPan(seId, 127, pan);
}

void fn_1_3DC(s16 cameraBit, HuVecF *pos, s16 seId)
{
    fn_1_SePlayPos(cameraBit, pos, seId);
}

void fn_1_4D0(int seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_4F8(s16 pan, s16 seId)
{
    HuAudFXPlayVolPan(seId, 127, pan);
}

void fn_1_52C(OMOBJ *obj)
{
    s32 i;

    fn_1_A0(60, sizeof(M705_CAMERA), fn_1_D5C);
    lbl_1_bss_C4 = fn_1_A0(10, sizeof(M705_GAME), fn_1_11D0);
    lbl_1_bss_A8 = 1;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_AC[i] = fn_1_A0(30, sizeof(M705_PLAYER), fn_1_2E70);
        lbl_1_bss_AC[i]->no = i;
        lbl_1_bss_C4->score[i] = 0;
    }
    Hu3DReflectNoSet(4);
    lbl_1_bss_A4 = 0;
    fn_1_140(obj, fn_1_634);
}

void fn_1_634(OMOBJ *obj)
{
    void *work = obj->data;

    if (MgSeqModeGet() == MGSEQ_MODE_FADEIN) {
        fn_1_140(obj, fn_1_684);
        return;
    }
}

void fn_1_684(OMOBJ *obj)
{
    void *work = obj->data;
    s32 i;
    s32 j;
    s32 memberNo;
    HUSPRID sprId;
    s32 sizeX;
    s32 playerNo;
    s16 score;

    if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
        if (lbl_1_bss_8 == 0) {
            lbl_1_bss_8 = 1;
            for (i = 0; i < 4; i++) {
                ANIMDATA *anim[2];
                u8 charNo;
                sizeX = 0x88;
                {
                    s32 boxPos[4][2] = { { 86, 59 }, { 490, 59 }, { 86, 421 }, { 490, 421 } };
                    {
                    s32 scorePos[4][2] = { { 74, 59 }, { 482, 59 }, { 74, 421 }, { 482, 421 } };
                    charNo = lbl_1_bss_AC[i]->charNo;
                    lbl_1_data_14C[i] = MgScoreBoxCreateCharMulti(sizeX, 48, 1, &charNo);
                    MgScoreBoxPosSet(lbl_1_data_14C[i], boxPos[i][0], boxPos[i][1]);
                    MgScoreBoxColorSet(lbl_1_data_14C[i], boxColorTbl[i][0], boxColorTbl[i][1], boxColorTbl[i][2]);
                    lbl_1_data_13C[i] = MgScoreCreate(0xBA001A, -1, TRUE);
                    MgScoreUnitSet(lbl_1_data_13C[i], 16);
                    MgScoreDigitNumSet(lbl_1_data_13C[i], 2);
                    MgScorePosSet(lbl_1_data_13C[i], scorePos[i][0] + 40, scorePos[i][1]);
                    MgScoreColorSet(lbl_1_data_13C[i], 255, 216, 21);
                    anim[0] = HuSprAnimDataRead(DATA_MAKE_NUM(0x54, 0x15));
                    anim[1] = HuSprAnimDataRead(DATA_MAKE_NUM(0x54, 0x16));
                    lbl_1_bss_BC[i] = HuSprGrpCreate(4);
                    memberNo = 0;
                    sprId = HuSprCreate(anim[0], 49, 0);
                    HuSprGrpMemberSet(lbl_1_bss_BC[i], memberNo, sprId);
                    HuSprPosSet(lbl_1_bss_BC[i], memberNo, 0.0f, 0.0f);
                    memberNo++;
                    sprId = HuSprCreate(anim[1], 49, 15);
                    HuSprGrpMemberSet(lbl_1_bss_BC[i], memberNo, sprId);
                    HuSprPosSet(lbl_1_bss_BC[i], memberNo, 20.0f, 0.0f);
                    memberNo++;
                    HuSprGrpPosSet(lbl_1_bss_BC[i], scorePos[i][0], scorePos[i][1]);
                    HuSprGrpDrawNoSet(lbl_1_bss_BC[i], 0);
                    HuSprGrpAttrSet(lbl_1_bss_BC[i], HUSPR_ATTR_DISPOFF);
                    }
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                HuSprGrpAttrReset(lbl_1_bss_BC[i], HUSPR_ATTR_DISPOFF);
                MgScoreValueIntSet(lbl_1_data_13C[i], lbl_1_bss_C4->score[i]);
            }
        }
    }
    if (MgSeqModeGet() == MGSEQ_MODE_FINISH) {
        for (i = 0; i < 4; i++) {
            HuSprGrpAttrReset(lbl_1_bss_BC[i], HUSPR_ATTR_DISPOFF);
            MgScoreValueIntSet(lbl_1_data_13C[i], lbl_1_bss_C4->score[i]);
        }
        if (lbl_1_bss_A4 != 0) {
            for (j = 0; j < 4; j++) {
                if (lbl_1_bss_C4->score[lbl_1_bss_AC[j]->playerNo] != 0) {
                    lbl_1_bss_AC[j]->unk4 = 1;
                    score = lbl_1_bss_C4->score[lbl_1_bss_AC[j]->playerNo];
                    playerNo = lbl_1_bss_AC[j]->playerNo;
                    GwPlayer[playerNo].star = score;
                }
            }
            fn_1_140(obj, NULL);
            return;
        }
    }
}

void fn_1_D5C(OMOBJ *obj)
{
    M705_CAMERA *work = obj->data;

    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 50.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    work->target.x = lbl_1_data_16C[0].x;
    work->target.y = lbl_1_data_16C[0].y;
    work->target.z = lbl_1_data_16C[0].z;
    work->pos.x = work->target.x + lbl_1_data_154.x;
    work->pos.y = work->target.y + lbl_1_data_154.y;
    work->pos.z = work->target.z + lbl_1_data_154.z;
    Hu3DCameraPosSetV(1, &work->pos, &lbl_1_data_160, &work->target);
    {
        HuVecF pos;
        HuVecF up;
        HuVecF target;
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        target = work->target;
        pos.x = 100.0f + target.x;
        pos.y = 2000.0f + target.y;
        pos.z = target.z;
        Hu3DShadowMultiPosSet(&pos, &up, &target, 1);
    }
    fn_1_140(obj, NULL);
}

void fn_1_F50(OMOBJ *obj)
{
    M705_CAMERA *work = obj->data;
    GXColor color = { 0, 0, 0, 128 };

    work->target.x = lbl_1_data_16C[0].x;
    work->target.y = lbl_1_data_16C[0].y;
    work->target.z = lbl_1_data_16C[0].z;
    work->pos.x = work->target.x + lbl_1_data_154.x;
    work->pos.y = work->target.y + lbl_1_data_154.y;
    work->pos.z = work->target.z + lbl_1_data_154.z;
    Hu3DCameraPosSetV(1, &work->pos, &lbl_1_data_160, &work->target);
    {
        HuVecF pos;
        HuVecF up;
        HuVecF target;
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        target = work->target;
        pos.x = 100.0f + target.x;
        pos.y = 2000.0f + target.y;
        pos.z = target.z;
        Hu3DShadowMultiPosSet(&pos, &up, &target, 1);
    }
}

static inline void fn_1_ShuffleOrder(s16 grp)
{
    s32 i;
    s32 j;
    s32 k;
    s32 tmp;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 6; j++) {
            if (j % 2 == 0) {
                k = frandmod(3) * 2;
                tmp = lbl_1_bss_C8[grp][k];
                lbl_1_bss_C8[grp][k] = lbl_1_bss_C8[grp][j];
                lbl_1_bss_C8[grp][j] = tmp;
            }
        }
    }
}

void fn_1_10D0(s16 grp)
{
    fn_1_ShuffleOrder(grp);
}

void fn_1_11D0(OMOBJ *obj)
{
    M705_GAME *work;
    s32 i;
    s32 j;
    float maxTime;
    HU3D_MODELID mdlList[100];
    COL_ATTRPARAM colParam;
    HuVecF objPos;
    HuVecF pos;

    work = obj->data;
    frandom(OSGetTick());
    work->mdlObj = omAddObjEx(lbl_1_bss_4, 0x7FDA, 58, 0, -1, NULL);
    for (i = 0; i < 16; i++) {
        work->mdlObj->mdlId[i] = Hu3DModelCreateData(fileTbl[i]);
    }
    for (j = 0; j < 4; j++) {
        Hu3DModelScaleSet(work->mdlObj->mdlId[j + 12], 1.2f, 1.2f, 1.2f);
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            work->mdlObj->mdlId[16 + i * 4 + j] = Hu3DModelLink(work->mdlObj->mdlId[j + 12]);
            Hu3DModelScaleSet(work->mdlObj->mdlId[16 + i * 4 + j], 1.2f, 1.2f, 1.2f);
        }
    }
    Hu3DModelLayerSet(work->mdlObj->mdlId[0], 6);
    Hu3DModelLayerSet(work->mdlObj->mdlId[1], 6);
    Hu3DModelLayerSet(work->mdlObj->mdlId[2], 3);
    Hu3DModelLayerSet(work->mdlObj->mdlId[3], 2);
    Hu3DModelLayerSet(work->mdlObj->mdlId[4], 0);
    Hu3DModelLayerSet(work->mdlObj->mdlId[8], 1);
    Hu3DModelCameraSet(work->mdlObj->mdlId[0], 1);
    Hu3DModelCameraSet(work->mdlObj->mdlId[1], 1);
    Hu3DModelCameraSet(work->mdlObj->mdlId[2], 1);
    Hu3DModelCameraSet(work->mdlObj->mdlId[3], 1);
    Hu3DModelCameraSet(work->mdlObj->mdlId[4], 1);
    Hu3DModelCameraSet(work->mdlObj->mdlId[8], 1);
    for (j = 0; j < 3; j++) {
        work->mdlObj->mdlId[j + 28] = Hu3DModelLink(work->mdlObj->mdlId[7]);
        Hu3DModelLayerSet(work->mdlObj->mdlId[j + 28], layerTbl[0]);
        Hu3DModelCameraSet(work->mdlObj->mdlId[j + 28], cameraTbl[0]);
    }
    for (j = 0; j < 3; j++) {
        work->mdlObj->mdlId[j + 31] = Hu3DModelLink(work->mdlObj->mdlId[6]);
        Hu3DModelLayerSet(work->mdlObj->mdlId[j + 31], layerTbl[1]);
        Hu3DModelCameraSet(work->mdlObj->mdlId[j + 31], cameraTbl[1]);
    }
    for (i = 2; i < 6; i++) {
        for (j = 0; j < 3; j++) {
            work->mdlObj->mdlId[28 + i * 3 + j] = Hu3DModelLink(work->mdlObj->mdlId[5]);
            Hu3DModelLayerSet(work->mdlObj->mdlId[28 + i * 3 + j], layerTbl[i]);
            Hu3DModelCameraSet(work->mdlObj->mdlId[28 + i * 3 + j], cameraTbl[i]);
        }
    }
    Hu3DModelAttrSet(work->mdlObj->mdlId[5], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work->mdlObj->mdlId[6], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work->mdlObj->mdlId[7], HU3D_ATTR_DISPOFF);
    Hu3DModelShadowMapSet(work->mdlObj->mdlId[0]);
    Hu3DModelAttrSet(work->mdlObj->mdlId[11], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work->mdlObj->mdlId[10], HU3D_ATTR_DISPOFF);
    for (i = 0; i < 4; i++) {
        Hu3DModelObjPosGet(lbl_1_bss_C4->mdlObj->mdlId[10], lbl_1_data_74[i], &pos);
        pos.y += 295.96802f;
        for (j = 0; j < 4; j++) {
            Hu3DModelPosSetV(work->mdlObj->mdlId[12 + i * 4 + j], &pos);
            Hu3DModelAttrSet(work->mdlObj->mdlId[12 + i * 4 + j], HU3D_ATTR_DISPOFF);
            Hu3DModelLayerSet(work->mdlObj->mdlId[12 + i * 4 + j], 6);
            Hu3DModelCameraSet(work->mdlObj->mdlId[12 + i * 4 + j], 1);
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            work->mdlObj->mdlId[46 + i * 4 + j] = Hu3DModelLink(work->mdlObj->mdlId[9]);
            Hu3DModelLayerSet(work->mdlObj->mdlId[46 + i * 4 + j], 6);
            Hu3DModelCameraSet(work->mdlObj->mdlId[46 + i * 4 + j], 1);
            Hu3DModelAttrSet(work->mdlObj->mdlId[46 + i * 4 + j], HU3D_ATTR_DISPOFF);
        }
    }
    Hu3DModelAttrSet(work->mdlObj->mdlId[9], HU3D_ATTR_DISPOFF);
    for (i = 0; i < 6; i++) {
        work->unkC[i] = posTbl[i] + 50.0f * frandf();
    }
    j = 0;
    mdlList[j++] = work->mdlObj->mdlId[11];
    MgActorColMapInit(mdlList, j, 4);
    MgActorColMapAttrParamGet(&colParam, 1);
    colParam.type = 1;
    colParam.speed = 1.0f;
    colParam.yDeviate = 0.0f;
    colParam.maxDot = 0.0f;
    colParam.attr = 0;
    MgActorColMapAttrParamSet(&colParam, 1);
    MgActorColMapMaskSet(11, 1);
    Hu3DModelLightInfoSet(work->mdlObj->mdlId[4], 1);
    work->motId = Hu3DMotionCreateData(DATA_MAKE_NUM(0x54, 0x14));
    work->unk8 = 0;
    Hu3DParManInit();
    lbl_1_bss_94 = HuDataSelHeapReadNum(DATA_MAKE_NUM(0x54, 0x17), HU_MEMNUM_OVL, HEAP_MODEL);
    lbl_1_bss_90 = HuSprAnimRead(lbl_1_bss_94);
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            lbl_1_bss_C[j][i] = Hu3DParManCreate(lbl_1_bss_90, lbl_1_data_23C[i % 4], &lbl_1_data_24C[i % 4]);
        }
        for (j = 0; j < 4; j++) {
            Hu3DParManAttrReset(lbl_1_bss_C[j][i], 0xFF);
            Hu3DParManAttrSet(lbl_1_bss_C[j][i], 1);
            if (i % 4 >= 2) {
                Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(lbl_1_bss_C[j][i]), 1);
            } else {
                Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(lbl_1_bss_C[j][i]), 0);
            }
            Hu3DParManRotSet(lbl_1_bss_C[j][i], 0.0f, 0.0f, 0.0f);
            Hu3DModelLayerSet(Hu3DParManModelIDGet(lbl_1_bss_C[j][i]), 7);
            Hu3DModelCameraSet(Hu3DParManModelIDGet(lbl_1_bss_C[j][i]), 1);
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 6; j++) {
            lbl_1_bss_C8[i][j] = orderTbl[j];
        }
        fn_1_ShuffleOrder(i);
    }
    work->animMdlId[0] = Hu3DModelCreateData(DATA_MAKE_NUM(0x54, 0x18));
    work->animMotId[0] = Hu3DJointMotionData(work->animMdlId[0], DATA_MAKE_NUM(0x54, 0x19));
    Hu3DMotionSet(work->animMdlId[0], work->animMotId[0]);
    maxTime = Hu3DMotionMaxTimeGet(work->animMdlId[0]);
    Hu3DMotionTimeSet(work->animMdlId[0], maxTime * frandf());
    Hu3DModelAttrSet(work->animMdlId[0], HU3D_MOTATTR_LOOP);
    Hu3DModelObjPosGet(work->mdlObj->mdlId[2], lbl_1_data_CC[0], &objPos);
    Hu3DModelPosSetV(work->animMdlId[0], &objPos);
    Hu3DModelScaleSet(work->animMdlId[0], 0.6f, 0.6f, 0.6f);
    Hu3DModelLayerSet(work->animMdlId[0], 3);
    Hu3DModelCameraSet(work->animMdlId[0], 1);
    work->animMdlId[2] = Hu3DModelCreateData(DATA_MAKE_NUM(0x54, 0x1A));
    work->animMotId[2] = Hu3DJointMotionData(work->animMdlId[2], DATA_MAKE_NUM(0x54, 0x1B));
    Hu3DMotionSet(work->animMdlId[2], work->animMotId[2]);
    maxTime = Hu3DMotionMaxTimeGet(work->animMdlId[2]);
    Hu3DMotionTimeSet(work->animMdlId[2], maxTime * frandf());
    Hu3DModelAttrSet(work->animMdlId[2], HU3D_MOTATTR_LOOP);
    Hu3DModelObjPosGet(work->mdlObj->mdlId[2], lbl_1_data_CC[1], &objPos);
    Hu3DModelPosSetV(work->animMdlId[2], &objPos);
    Hu3DModelScaleSet(work->animMdlId[2], 0.6f, 0.6f, 0.6f);
    Hu3DModelLayerSet(work->animMdlId[2], 3);
    Hu3DModelCameraSet(work->animMdlId[2], 1);
    work->animMdlId[1] = Hu3DModelCreateData(DATA_MAKE_NUM(0x54, 0x18));
    work->animMotId[1] = Hu3DJointMotionData(work->animMdlId[1], DATA_MAKE_NUM(0x54, 0x19));
    Hu3DMotionSet(work->animMdlId[1], work->animMotId[1]);
    maxTime = Hu3DMotionMaxTimeGet(work->animMdlId[1]);
    Hu3DMotionTimeSet(work->animMdlId[1], maxTime * frandf());
    Hu3DModelAttrSet(work->animMdlId[1], HU3D_MOTATTR_LOOP);
    Hu3DModelObjPosGet(work->mdlObj->mdlId[3], lbl_1_data_128[0], &objPos);
    Hu3DModelPosSetV(work->animMdlId[1], &objPos);
    Hu3DModelScaleSet(work->animMdlId[1], 0.45f, 0.45f, 0.45f);
    Hu3DModelLayerSet(work->animMdlId[1], 2);
    Hu3DModelCameraSet(work->animMdlId[1], 1);
    work->animMdlId[3] = Hu3DModelCreateData(DATA_MAKE_NUM(0x54, 0x1A));
    work->animMotId[3] = Hu3DJointMotionData(work->animMdlId[3], DATA_MAKE_NUM(0x54, 0x1B));
    Hu3DMotionSet(work->animMdlId[3], work->animMotId[3]);
    maxTime = Hu3DMotionMaxTimeGet(work->animMdlId[3]);
    Hu3DMotionTimeSet(work->animMdlId[3], maxTime * frandf());
    Hu3DModelAttrSet(work->animMdlId[3], HU3D_MOTATTR_LOOP);
    Hu3DModelObjPosGet(work->mdlObj->mdlId[3], lbl_1_data_128[1], &objPos);
    Hu3DModelPosSetV(work->animMdlId[3], &objPos);
    Hu3DModelScaleSet(work->animMdlId[3], 0.45f, 0.45f, 0.45f);
    Hu3DModelLayerSet(work->animMdlId[3], 2);
    Hu3DModelCameraSet(work->animMdlId[3], 1);
    work->unkA = 0;
    fn_1_140(obj, fn_1_2288);
}

static inline void fn_1_ScrollUpdate(M705_GAME *work)
{
    s32 i;
    s32 j;

    for (i = 0; i < 6; i++) {
        work->unkC[i] += 0.3f * scrollSpeedTbl[i];
        if (work->unkC[i] > 3200.0f) {
            work->unkC[i] -= 3200.0f;
        }
        for (j = 0; j < 3; j++) {
            Hu3DModelPosSet(work->mdlObj->mdlId[28 + i * 3 + j], 3200.0f * (j - 1) + work->unkC[i], scrollPosTbl[i][0], scrollPosTbl[i][1]);
        }
    }
}

void fn_1_2120(M705_GAME *work)
{
    fn_1_ScrollUpdate(work);
}

void fn_1_2288(OMOBJ *obj)
{
    M705_GAME *work;
    s32 i;
    s32 j;
    s32 playerNo;

    work = obj->data;
    fn_1_ScrollUpdate(work);
    if (work->unkA == 0) {
        work->unk4 = Hu3DModelCameraCreate(work->motId, 1);
        Hu3DCameraMotionOn(work->unk4, 1);
        Hu3DCameraMotionStart(work->unk4, 1);
        work->unk8 = 1;
    }
    if (MgSeqModeGet() == MGSEQ_MODE_FADEIN) {
        if (work->unk8 == 1 && Hu3DMotionEndCheck(work->unk4)) {
            for (i = 0; i < 4; i++) {
                Hu3DModelAttrReset(work->mdlObj->mdlId[i * 4 + 12], HU3D_ATTR_DISPOFF);
                Hu3DMotionTimeSet(work->mdlObj->mdlId[i * 4 + 12], 0.0f);
            }
            HuAudFXPlayVolPan(0x20, 127, 64);
            work->unk8 = 2;
        }
        if (work->unk8 == 2 && Hu3DMotionEndCheck(work->mdlObj->mdlId[12])) {
            MgSeqModeNext();
        }
    }
    if (MgSeqModeGet() == MGSEQ_MODE_MAIN || MgSeqModeGet() == MGSEQ_MODE_FINISH) {
        for (i = 0; i < 4; i++) {
            playerNo = lbl_1_bss_AC[i]->playerNo;
            for (j = 0; j < 4; j++) {
                Hu3DModelAttrSet(work->mdlObj->mdlId[12 + playerNo * 4 + j], HU3D_ATTR_DISPOFF);
            }
            Hu3DModelAttrReset(work->mdlObj->mdlId[12 + playerNo * 4 + lbl_1_bss_C8[playerNo][lbl_1_bss_AC[i]->unk18]], HU3D_ATTR_DISPOFF);
        }
    }
    if (MgSeqModeGet() == MGSEQ_MODE_FINISH && MgSeqFrameNoGet() >= 40) {
        lbl_1_bss_A4 = 1;
    }
    if (MgSeqModeGet() == MGSEQ_MODE_PREWIN) {
        work->unkA = 0;
        fn_1_140(obj, fn_1_261C);
    } else {
        work->unkA++;
    }
}

void fn_1_261C(OMOBJ *obj)
{
    M705_GAME *work;
    s32 i;
    s32 j;
    u32 attr;
    float maxTime;
    float tpLvl;

    work = obj->data;
    work->unkA++;
    if (MgSeqModeGet() == MGSEQ_MODE_PREWIN) {
        if (work->unkA == 60) {
            for (i = 0; i < 4; i++) {
                for (j = 0; j < 4; j++) {
                    attr = Hu3DModelAttrGet(work->mdlObj->mdlId[12 + i * 4 + j]);
                    if ((attr & HU3D_ATTR_DISPOFF) == 0) {
                        maxTime = Hu3DMotionMaxTimeGet(work->mdlObj->mdlId[12 + i * 4 + j]);
                        Hu3DMotionTimeSet(work->mdlObj->mdlId[12 + i * 4 + j], maxTime);
                        Hu3DModelAttrSet(work->mdlObj->mdlId[12 + i * 4 + j], HU3D_MOTATTR_PAUSE);
                        Hu3DModelAttrSet(work->mdlObj->mdlId[12 + i * 4 + j], HU3D_MOTATTR_REV);
                        Hu3DModelAttrReset(work->mdlObj->mdlId[12 + i * 4 + j], HU3D_MOTATTR_PAUSE);
                    }
                }
            }
        }
        if (work->unkA > 60) {
            maxTime = Hu3DMotionMaxTimeGet(work->mdlObj->mdlId[12]);
            if (work->unkA < (s32)maxTime + 60) {
                tpLvl = 5.0f * ((s32)maxTime + 60 - work->unkA) / maxTime;
                if (tpLvl > 1.0f) {
                    tpLvl = 1.0f;
                }
                for (i = 0; i < 4; i++) {
                    for (j = 0; j < 4; j++) {
                        Hu3DModelTPLvlSet(work->mdlObj->mdlId[12 + i * 4 + j], tpLvl);
                    }
                }
            }
            if (work->unkA == (s32)maxTime + 60) {
                for (i = 0; i < 4; i++) {
                    for (j = 0; j < 4; j++) {
                        Hu3DModelAttrSet(work->mdlObj->mdlId[12 + i * 4 + j], HU3D_ATTR_DISPOFF);
                    }
                }
                MgSeqModeNext();
            }
        }
    }
    if (MgSeqModeGet() == MGSEQ_MODE_WINNER && MgSeqFrameNoGet() == 1) {
        if (work->score[0] == 0 && work->score[1] == 0 && work->score[2] == 0 && work->score[3] == 0) {
            HuAudJinglePlay(0x69);
        } else {
            HuAudJinglePlay(0x68);
        }
    }
    fn_1_ScrollUpdate(work);
}

void fn_1_2A9C(MGPLAYER *player)
{
    if ((player->actor->colGroundAttr & 0x407F) != 0 && MgPlayerAttrCheck(player, MGPLAYER_ATTR_COMSTK) == 0
        && (HuPadBtnDown[player->padNo] & PAD_BUTTON_A)) {
        MgPlayerModeSet(player, MGPLAYER_MODE_JUMP);
    }
}

void fn_1_2B24(MGPLAYER *player)
{
    s32 num;

    switch (player->subMode) {
        case 0:
            if (player->motNo != 1) {
                CharMotionShiftSet(player->charNo, player->omObj->mtnId[1], 0.0f, 5.0f, 0);
                player->motNo = 1;
            }
            player->timer = 40.0f;
            MgPlayerAttrSet(player, MGPLAYER_ATTR_ANGLELOCK | MGPLAYER_ATTR_MOVEOFF);
            player->subMode = 1;
            break;
        case 1:
            if (player->timer > 0.0f) {
                player->timer -= 1.0f;
            }
            else {
                player->subMode = 2;
            }
            break;
        case 2:
            num = lbl_1_bss_C8[lbl_1_bss_AC[player->playerNo]->playerNo][lbl_1_bss_AC[player->playerNo]->unk18];
            if (num == 0) {
                if (player->motNo != 3) {
                    CharMotionShiftSet(player->charNo, player->omObj->mtnId[3], 0.0f, 5.0f, 0);
                    player->motNo = 3;
                }
            }
            else {
                if (player->motNo != 2) {
                    CharMotionShiftSet(player->charNo, player->omObj->mtnId[2], 0.0f, 5.0f, 0);
                    player->motNo = 2;
                }
            }
            player->timer = num * 10 + 90;
            player->subMode = 3;
            break;
        case 3:
            if (player->timer > 0.0f) {
                player->timer -= 1.0f;
            }
            else {
                MgPlayerAttrReset(player, MGPLAYER_ATTR_ANGLELOCK | MGPLAYER_ATTR_MOVEOFF);
                player->subMode = 4;
            }
            break;
        case 4:
            if (player->motNo != 0) {
                CharMotionShiftSet(player->charNo, player->omObj->mtnId[0], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
                player->motNo = 0;
            }
            MgPlayerModeSet(player, MGPLAYER_MODE_WALK);
            break;
    }
}

static inline void fn_1_MotionSet(M705_PLAYER *work, s32 motNo, float shift, u32 attr)
{
    if (work->motNo != motNo) {
        work->motNo = motNo;
        CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[motNo], 0.0f, shift, attr);
    }
}

void fn_1_2DF4(M705_PLAYER *work, s32 motNo, float shift, u32 attr)
{
    fn_1_MotionSet(work, motNo, shift, attr);
}

/* A second, unpooled 10.0f in the target, after this function's template */
extern const float lbl_1_rodata_20C[1];

void fn_1_2E70(OMOBJ *obj)
{
    M705_PLAYER *work = obj->data;
    s32 i;
    MGACTOR_PARAM param = { 0 };

    work->time = 0;
    work->charNo = GwPlayerConf[work->no].charNo;
    work->grpNo = GwPlayerConf[work->no].grpNo;
    work->padNo = GwPlayerConf[work->no].padNo;
    work->comDif = GwPlayerConf[work->no].comDif;
    work->unk1C = 0;
    work->unk4 = 0;
    work->playerNo = work->no;
    work->unk18 = 0;
    work->unk1A = 0;
    for (i = 0; i < 3; i++) {
        work->unk24[i] = 0;
    }
    param.height = lbl_1_rodata_20C[0];
    param.radius = lbl_1_rodata_20C[0];
    param.param = work->no;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = NULL;
    param.correctHook = NULL;
    work->player = MgPlayerCreate(work->no, &param, 4, 1, 2, lbl_1_data_1D8);
    MgPlayerModeFuncSet(work->player, lbl_1_data_1F4);
    work->unk20 = 1.0f;
    work->type = GwPlayerConf[work->no].type;
    work->unk30 = 0;
    MgPlayerComStkOn(work->player);
    MgActorColMaskSet(work->player->actor, 1);
    Hu3DModelLayerSet(work->player->actor->mdlId, 6);
    Hu3DModelCameraSet(work->player->actor->mdlId, 1);
    CharEffectLayerSet(6);
    Hu3DModelShadowSet(work->player->actor->mdlId);
    if (work->motNo != 0) {
        work->motNo = 0;
        CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[0], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
    }
    MgActorColAttrReset(work->player->actor, 6);
    work->player->actor->gravity = 0.0f;
    fn_1_140(obj, fn_1_3158);
}

__declspec(section ".rodata") const float lbl_1_rodata_20C[1] = { 10.0f };

void fn_1_3158(OMOBJ *obj)
{
    M705_PLAYER *work;
    s32 i;
    HuVecF pos;

    work = obj->data;
    if (work->time == 0) {
        Hu3DModelObjPosGet(lbl_1_bss_C4->mdlObj->mdlId[10], lbl_1_data_74[work->playerNo], &pos);
        MgActorPosSet(work->player->actor, &pos);
        for (i = 0; i < 16; i++) {
            Hu3DParManPosSet(lbl_1_bss_C[work->playerNo][i], pos.x, 70.0f, 40.0f + pos.z);
        }
        MgActorColAttrReset(work->player->actor, 6);
        work->player->actor->gravity = 150.0f;
    }
    if (MgSeqModeGet() == MGSEQ_MODE_FADEIN) {
        work->time = 0;
        fn_1_140(obj, fn_1_32A0);
        return;
    }
    work->time++;
}

void fn_1_32A0(OMOBJ *obj)
{
    M705_PLAYER *work = obj->data;

    if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
        work->time = 0;
        fn_1_140(obj, fn_1_3308);
        return;
    }
    work->time++;
}

void fn_1_3308(OMOBJ *obj)
{
    M705_PLAYER *work = obj->data;

    if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
        MgPlayerComStkOff(work->player);
        fn_1_140(obj, fn_1_37A0);
        return;
    }
}

static inline void fn_1_OrderUpdate(M705_PLAYER *work)
{
    if (work->unk1A > 0) {
        work->unk1A--;
    }
    else {
        work->unk18++;
        if (work->unk18 >= 6) {
            work->unk18 = 0;
            fn_1_ShuffleOrder(work->playerNo);
        }
        work->unk1A = 6;
    }
}

void fn_1_3364(M705_PLAYER *work)
{
    fn_1_OrderUpdate(work);
}

static inline void fn_1_EffectUpdate(M705_PLAYER *work)
{
    s32 i;
    HuVecF pos;
    float tpLvl;
    float rot;

    for (i = 0; i < 3; i++) {
        Hu3DModelObjPosGet(lbl_1_bss_C4->mdlObj->mdlId[10], lbl_1_data_74[work->playerNo], &pos);
        if (work->unk24[i] > 0) {
            pos.y = 80.0f + (200.0f * work->unk24[i]) / 15.0f;
            Hu3DModelPosSetV(lbl_1_bss_C4->mdlObj->mdlId[46 + work->playerNo * 4 + i], &pos);
            rot = work->unk24[i] * 5 + i * 30;
            Hu3DModelRotSet(lbl_1_bss_C4->mdlObj->mdlId[46 + work->playerNo * 4 + i], 0.0f, rot, 0.0f);
            tpLvl = (5.0f * work->unk24[i]) / 15.0f;
            if (tpLvl > 1.0f) {
                tpLvl = 1.0f;
            }
            Hu3DModelTPLvlSet(lbl_1_bss_C4->mdlObj->mdlId[46 + work->playerNo * 4 + i], tpLvl);
            Hu3DModelAttrReset(lbl_1_bss_C4->mdlObj->mdlId[46 + work->playerNo * 4 + i], HU3D_ATTR_DISPOFF);
            work->unk24[i]--;
        }
        else {
            Hu3DModelAttrSet(lbl_1_bss_C4->mdlObj->mdlId[46 + work->playerNo * 4 + i], HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_34AC(M705_PLAYER *work)
{
    fn_1_EffectUpdate(work);
}

void fn_1_37A0(OMOBJ *obj)
{
    M705_PLAYER *work = obj->data;
    s32 i;
    HuVecF pos;

    if (work->player->mode == MGPLAYER_MODE_JUMP) {
        if (work->unk1C == 0) {
            work->unk1C = 2;
            work->unk1E = 0;
            fn_1_OrderUpdate(work);
        }
        else if (work->unk1C == 2) {
            if (work->unk1E < 26) {
                fn_1_OrderUpdate(work);
            }
            if (work->unk1E == 26) {
                if (lbl_1_bss_C4->score[work->playerNo] < 99) {
                    lbl_1_bss_C4->score[work->playerNo] += lbl_1_bss_C8[work->playerNo][work->unk18];
                }
                Hu3DModelPosGet(lbl_1_bss_C4->mdlObj->mdlId[12 + work->playerNo * 4], &pos);
                fn_1_SePlayPos(1, &pos, 27);
                omVibrate(work->player->playerNo, 8, 7, 3);
                for (i = 0; i < 4; i++) {
                    Hu3DMotionTimeSet(lbl_1_bss_C4->mdlObj->mdlId[12 + work->playerNo * 4 + i], 0.0f);
                }
                work->unk1C = 1;
            }
            work->unk1E++;
        }
        else if (work->unk1C == 1) {
            if (work->unk1E == 41 && lbl_1_bss_C8[work->playerNo][work->unk18] > 0) {
                work->unk24[0] = 15;
                Hu3DModelPosGet(lbl_1_bss_C4->mdlObj->mdlId[12 + work->playerNo * 4], &pos);
                fn_1_SePlayPos(1, &pos, 2);
            }
            if (work->unk1E == 51 && lbl_1_bss_C8[work->playerNo][work->unk18] > 1) {
                work->unk24[1] = 15;
                Hu3DModelPosGet(lbl_1_bss_C4->mdlObj->mdlId[12 + work->playerNo * 4], &pos);
                fn_1_SePlayPos(1, &pos, 2);
            }
            if (work->unk1E == 61 && lbl_1_bss_C8[work->playerNo][work->unk18] > 2) {
                work->unk24[2] = 15;
                Hu3DModelPosGet(lbl_1_bss_C4->mdlObj->mdlId[12 + work->playerNo * 4], &pos);
                fn_1_SePlayPos(1, &pos, 2);
            }
            if (work->unk1E == lbl_1_bss_C8[work->playerNo][work->unk18] * 10 + 41) {
                if (lbl_1_bss_C8[work->playerNo][work->unk18] > 0) {
                    for (i = 0; i < 16; i++) {
                        Hu3DParticleAnimModeSet(Hu3DParManModelIDGet(lbl_1_bss_C[work->playerNo][i]), i);
                        Hu3DParManAttrReset(lbl_1_bss_C[work->playerNo][i], 1);
                        Hu3DParManAttrSet(lbl_1_bss_C[work->playerNo][i], 100);
                    }
                }
            }
            else if (work->unk1E == lbl_1_bss_C8[work->playerNo][work->unk18] * 10 + 130) {
                for (i = 0; i < 16; i++) {
                    Hu3DParManAttrReset(lbl_1_bss_C[work->playerNo][i], 100);
                    Hu3DParManAttrSet(lbl_1_bss_C[work->playerNo][i], 1);
                }
            }
            work->unk1E++;
        }
    }
    else {
        if (work->unk1C != 0) {
            fn_1_ShuffleOrder(work->playerNo);
            work->unk18 = 0;
            work->unk1C = 0;
            work->unk1E = 0;
        }
        fn_1_OrderUpdate(work);
        if (work->type != 0) {
            fn_1_5CA0(obj);
        }
    }
    fn_1_EffectUpdate(work);
    if (MgSeqModeGet() == MGSEQ_MODE_FINISH) {
        MgPlayerComStkOn(work->player);
        MgActorColAttrSet(work->player->actor, 4);
        fn_1_140(obj, fn_1_46E8);
        return;
    }
}

void fn_1_46E8(OMOBJ *obj)
{
    M705_PLAYER *work = obj->data;
    s32 i;
    HuVecF pos;

    if (work->unk1C == 2) {
        if (work->unk1E == 26) {
            if (lbl_1_bss_C4->score[work->playerNo] < 99) {
                lbl_1_bss_C4->score[work->playerNo] += lbl_1_bss_C8[work->playerNo][work->unk18];
            }
            Hu3DModelPosGet(lbl_1_bss_C4->mdlObj->mdlId[12 + work->playerNo * 4], &pos);
            fn_1_SePlayPos(1, &pos, 27);
            omVibrate(work->player->playerNo, 8, 7, 3);
            for (i = 0; i < 4; i++) {
                Hu3DMotionTimeSet(lbl_1_bss_C4->mdlObj->mdlId[12 + work->playerNo * 4 + i], 0.0f);
            }
            work->unk1C = 1;
        }
        work->unk1E++;
    }
    else if (work->unk1C == 1) {
        if (work->unk1E == 41 && lbl_1_bss_C8[work->playerNo][work->unk18] > 0) {
            work->unk24[0] = 15;
            Hu3DModelPosGet(lbl_1_bss_C4->mdlObj->mdlId[12 + work->playerNo * 4], &pos);
            fn_1_SePlayPos(1, &pos, 2);
        }
        if (work->unk1E == 51 && lbl_1_bss_C8[work->playerNo][work->unk18] > 1) {
            work->unk24[1] = 15;
            Hu3DModelPosGet(lbl_1_bss_C4->mdlObj->mdlId[12 + work->playerNo * 4], &pos);
            fn_1_SePlayPos(1, &pos, 2);
        }
        if (work->unk1E == 61 && lbl_1_bss_C8[work->playerNo][work->unk18] > 2) {
            work->unk24[2] = 15;
            Hu3DModelPosGet(lbl_1_bss_C4->mdlObj->mdlId[12 + work->playerNo * 4], &pos);
            fn_1_SePlayPos(1, &pos, 2);
        }
        if (work->unk1E == lbl_1_bss_C8[work->playerNo][work->unk18] * 10 + 41) {
            if (lbl_1_bss_C8[work->playerNo][work->unk18] > 0) {
                for (i = 0; i < 16; i++) {
                    Hu3DParticleAnimModeSet(Hu3DParManModelIDGet(lbl_1_bss_C[work->playerNo][i]), i);
                    Hu3DParManAttrReset(lbl_1_bss_C[work->playerNo][i], 1);
                    Hu3DParManAttrSet(lbl_1_bss_C[work->playerNo][i], 100);
                }
            }
        }
        else if (work->unk1E == lbl_1_bss_C8[work->playerNo][work->unk18] * 10 + 130) {
            for (i = 0; i < 16; i++) {
                Hu3DParManAttrReset(lbl_1_bss_C[work->playerNo][i], 100);
                Hu3DParManAttrSet(lbl_1_bss_C[work->playerNo][i], 1);
            }
        }
        work->unk1E++;
    }
    fn_1_EffectUpdate(work);
    if (MgSeqModeGet() == MGSEQ_MODE_PREWIN && lbl_1_bss_A4 != 0) {
        work->time = 0;
        fn_1_140(obj, fn_1_510C);
        return;
    }
}

void fn_1_510C(OMOBJ *obj)
{
    M705_PLAYER *work = obj->data;
    s32 i;
    HuVecF pos;

    work->time++;
    if (work->unk1C == 2) {
        if (work->unk1E == 26) {
            if (lbl_1_bss_C4->score[work->playerNo] < 99) {
                lbl_1_bss_C4->score[work->playerNo] += lbl_1_bss_C8[work->playerNo][work->unk18];
            }
            Hu3DModelPosGet(lbl_1_bss_C4->mdlObj->mdlId[12 + work->playerNo * 4], &pos);
            fn_1_SePlayPos(1, &pos, 27);
            omVibrate(work->player->playerNo, 8, 7, 3);
            for (i = 0; i < 4; i++) {
                Hu3DMotionTimeSet(lbl_1_bss_C4->mdlObj->mdlId[12 + work->playerNo * 4 + i], 0.0f);
            }
            work->unk1C = 1;
        }
        work->unk1E++;
    }
    else if (work->unk1C == 1) {
        if (work->unk1E == 41 && lbl_1_bss_C8[work->playerNo][work->unk18] > 0) {
            work->unk24[0] = 15;
            Hu3DModelPosGet(lbl_1_bss_C4->mdlObj->mdlId[12 + work->playerNo * 4], &pos);
            fn_1_SePlayPos(1, &pos, 2);
        }
        if (work->unk1E == 51 && lbl_1_bss_C8[work->playerNo][work->unk18] > 1) {
            work->unk24[1] = 15;
            Hu3DModelPosGet(lbl_1_bss_C4->mdlObj->mdlId[12 + work->playerNo * 4], &pos);
            fn_1_SePlayPos(1, &pos, 2);
        }
        if (work->unk1E == 61 && lbl_1_bss_C8[work->playerNo][work->unk18] > 2) {
            work->unk24[2] = 15;
            Hu3DModelPosGet(lbl_1_bss_C4->mdlObj->mdlId[12 + work->playerNo * 4], &pos);
            fn_1_SePlayPos(1, &pos, 2);
        }
        if (work->unk1E == lbl_1_bss_C8[work->playerNo][work->unk18] * 10 + 41) {
            if (lbl_1_bss_C8[work->playerNo][work->unk18] > 0) {
                for (i = 0; i < 16; i++) {
                    Hu3DParticleAnimModeSet(Hu3DParManModelIDGet(lbl_1_bss_C[work->playerNo][i]), i);
                    Hu3DParManAttrReset(lbl_1_bss_C[work->playerNo][i], 1);
                    Hu3DParManAttrSet(lbl_1_bss_C[work->playerNo][i], 100);
                }
            }
        }
        else if (work->unk1E == lbl_1_bss_C8[work->playerNo][work->unk18] * 10 + 130) {
            for (i = 0; i < 16; i++) {
                Hu3DParManAttrReset(lbl_1_bss_C[work->playerNo][i], 100);
                Hu3DParManAttrSet(lbl_1_bss_C[work->playerNo][i], 1);
            }
        }
        work->unk1E++;
    }
    fn_1_EffectUpdate(work);
    if (MgSeqModeGet() == MGSEQ_MODE_WINNER) {
        fn_1_140(obj, fn_1_5B20);
        return;
    }
}

void fn_1_5B20(OMOBJ *obj)
{
    M705_PLAYER *work = obj->data;

    if (work->unk4 != 0) {
        fn_1_MotionSet(work, 4, 4.0f, 0);
    }
    else {
        fn_1_MotionSet(work, 5, 4.0f, 0);
    }
}

static inline s16 fn_1_ComWaitShort(void)
{
    return frandmod(30);
}

s16 fn_1_5BF4(void)
{
    return fn_1_ComWaitShort();
}

static inline s16 fn_1_ComWaitLong(void)
{
    return frandmod(30) + 45;
}

s16 fn_1_5C1C(void)
{
    return fn_1_ComWaitLong();
}

static inline s16 fn_1_ComJumpCheck(M705_PLAYER *work)
{
    if (frandf() > comJumpRateTbl[work->comDif]) {
        return 0;
    }
    return 1;
}

s16 fn_1_5C48(M705_PLAYER *work)
{
    if (frandf() > comJumpRateTbl[work->comDif]) {
        return 0;
    }
    return 1;
}

void fn_1_5CA0(OMOBJ *obj)
{
    M705_PLAYER *work = obj->data;

    if (work->player->mode != MGPLAYER_MODE_JUMP) {
        if (work->unk2E > 0) {
            work->unk2E--;
        }
        else if (fn_1_ComJumpCheck(work) == 0) {
            work->unk2E = fn_1_ComWaitLong();
        }
        else {
            MgPlayerPadSet(work->player, 0, 0, PAD_BUTTON_A, PAD_BUTTON_A);
            work->unk2E = fn_1_ComWaitShort();
        }
    }
}
