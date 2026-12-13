#include "math.h"
#include "string.h"
#include "stdio.h"
#include "dolphin.h"
#include "game/mic.h"
#include "game/audio.h"
#include "game/gamemes.h"
#include "game/hu3d.h"
#include "game/data.h"
#include "game/main.h"
#include "game/charman.h"
#include "game/gamework.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/mg/seqman.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/wipe.h"
#include "game/mg/timer.h"

typedef struct M785Work_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 padNo;
    /* 0x14 */ s32 comDif;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ u8 unk1C[0x3C];
} M785_WORK;

typedef struct M785Slot_s {
    s32 used;
    float value;
} M785_SLOT;

typedef struct M785Unk70_s {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} M785_UNK70;

void fn_1_3BF8(s16 mode, s16 frameNo);
void fn_1_3BFC(s16 mode, s16 frameNo);
void fn_1_3C00(s16 mode, s16 frameNo);
void fn_1_3C04(s16 mode, s16 frameNo);
void fn_1_3C08(s16 mode, s16 frameNo);
void fn_1_3C0C(s16 mode, s16 frameNo);
void fn_1_3C10(s16 mode, s16 frameNo);
void fn_1_4D50(s16 mode, s16 frameNo);
void fn_1_4E94(s16 mode, s16 frameNo);

/* Not referenced by any code in the target */
s16 lbl_1_data_0[14][2] = { { 0xAC, 0 }, { 0x4B, 0 }, { 0xDD, 0 }, { 0x109, 0 }, { 0x101, 0 }, { 0x20, 0 }, { 0xFA, 0 }, { 0x44, 0 }, { 0xEA, 0 }, { 0xD6, 0 }, { 0x3D, 0 }, { 0xD6, 0 }, { 0xD6, 0 }, { 0xD6, 0 } };
u32 lbl_1_data_38[12] = { 0xB00000, 0xAA007B, 0xB0001D, 0xB0001E, 0xB0001D, 0xB0001E, 0, 1, 1, 1, 0, 0 };
u8 lbl_1_data_68[6] = { 3, 3, 3, 3, 3, 3 };
u8 lbl_1_data_6E[6] = { 0, 1, 1, 1, 1, 1 };
u8 lbl_1_data_74[6] = { 8, 8, 8, 8, 8, 8 };
s32 lbl_1_data_7C[7] = { 0, 0, 0, 0, 0, 0, 0xFFFF0000 };
s32 lbl_1_data_98 = -1;
u32 lbl_1_data_9C = 0xFFFFFFFF;
s32 lbl_1_data_A0 = -1;
s32 lbl_1_data_A4 = 1;
s32 lbl_1_data_A8 = -1;
s32 lbl_1_data_AC = 300;
s32 lbl_1_data_B0 = -1;
s32 lbl_1_data_B4 = 5;
s32 lbl_1_data_B8[5] = { 0, 1, 2, 3, 4 };
s32 lbl_1_data_CC[5] = { 0, 1, 2, 3, 4 };
s32 lbl_1_data_E0[5] = { 0, 0, 0, 0, 0 };
MGSEQ_PARAM lbl_1_data_F4 = { 0, 0, fn_1_4D50, fn_1_3BF8, fn_1_3BFC, fn_1_3C00, fn_1_3C04, fn_1_3C08, fn_1_3C0C, fn_1_3C10, fn_1_4E94 };
/* Not referenced by any code in the target */
float lbl_1_data_11C[6] = { 0.0f, 5000.0f, 0.0f, 0.0f, -0.5f, -1.0f };
u8 lbl_1_data_134[4] = { 0xB0, 0xB0, 0xFF, 0xFF };

M785_SLOT lbl_1_bss_110[4][16];
M785_UNK70 lbl_1_bss_70[8];
s32 lbl_1_bss_50;
s32 lbl_1_bss_3C;
s32 lbl_1_bss_10;
s32 lbl_1_bss_14;
s32 lbl_1_bss_18;
s32 lbl_1_bss_1C;
s32 lbl_1_bss_40;
s32 lbl_1_bss_44;
OMOBJ *lbl_1_bss_64;
OMOBJ *lbl_1_bss_60;
s32 lbl_1_bss_5C;
s32 lbl_1_bss_0;
OMOBJMAN *lbl_1_bss_58;
OMOBJ *lbl_1_bss_68;
OMOBJ *lbl_1_bss_6C;
GAMEMESID lbl_1_bss_54;
s32 lbl_1_bss_C;
MGTIMER *lbl_1_bss_8;
HUPROCESS *lbl_1_bss_4;
HUMC_RESPONSE *lbl_1_bss_28;
s32 lbl_1_bss_24;
s32 lbl_1_bss_20;
HUMC_CONTEXT_CALLBACK lbl_1_bss_48;
HUMC_CONTEXTID lbl_1_bss_4C;
HUMC_CONTEXTID lbl_1_bss_4E;

static inline float VecLen2D(float x, float z)
{
    return sqrtf(x * x + z * z);
}

/* Length of the 2D vector (x, z). */
float fn_1_0(float x, float z)
{
    return sqrtf(x * x + z * z);
}

/* Clamps the 2D vector (*x, *z) to at most max long. */
void fn_1_134(float *x, float *z, float max)
{
    float len = VecLen2D(*x, *z);
    if (len > max) {
        *x = max * (*x / len);
        *z = max * (*z / len);
    }
}

/* Clamps the integer 2D vector (*x, *z) to at most max long. */
void fn_1_2DC(s32 *x, s32 *z, float max)
{
    float len = VecLen2D(*x, *z);
    if (len > max) {
        *x = max * (*x / len);
        *z = max * (*z / len);
    }
}

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];
void ObjectSetup(void);

int _prolog(void)
{
    const VoidFunc *ctor = _ctors;
    while (*ctor != 0) {
        (*ctor)();
        ctor++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    const VoidFunc *dtor = _dtors;
    while (*dtor != 0) {
        (*dtor)();
        dtor++;
    }
}

void fn_1_3E78(OMOBJ *obj);
void fn_1_4268(OMOBJ *obj);
void fn_1_D00(OMOBJ *obj);
void fn_1_3C40(OMOBJ *obj);
void fn_1_156C(OMOBJ *obj);

void fn_1_5CC(void)
{
    s32 zoomIn;

    Center.x += 5.0 * (((HuPadBtn[0] & PAD_BUTTON_RIGHT) != 0) - ((HuPadBtn[0] & PAD_BUTTON_LEFT) != 0));
    Center.y += 25.0 * (((HuPadBtn[0] & PAD_BUTTON_UP) != 0) - ((HuPadBtn[0] & PAD_BUTTON_DOWN) != 0));
    zoomIn = 0;
    if ((HuPadBtn[0] & PAD_BUTTON_Y) && CZoom > 25.0f) {
        zoomIn = 1;
    }
    CZoom += 25.0 * (((HuPadBtn[0] & PAD_BUTTON_X) != 0) - zoomIn);
    CZoom = CZoom <= 0.0f ? 25.0f : CZoom;
    CRot.y += HuPadSubStkX[0] / 32.0;
    CRot.x += HuPadSubStkY[0] / -32.0;
}

void fn_1_8C8(s32 list, s32 pad)
{
    HuMCSelWinContextKill();
    HuMCListenerCreate(list == 0 ? lbl_1_bss_4E : lbl_1_bss_4C, lbl_1_bss_48, pad);
}

static inline void fn_1_SelWinOpen(s32 padNo)
{
    if (!lbl_1_bss_24) {
        HuMCSelWinCreate(-10001.0f, -10003.0f);
        HuMCSelWinItemSet(lbl_1_bss_20 == 0 ? 0x29000F : 0x29000A, lbl_1_bss_20 == 0 ? 1 : 5, padNo);
        lbl_1_bss_24 = 1;
    }
}

void fn_1_93C(s32 unused, s32 padNo)
{
    fn_1_SelWinOpen(padNo);
}

void fn_1_A08(void)
{
    if (lbl_1_bss_24) {
        HuMCSelWinKill();
        HuMCSelWinContextKill();
        lbl_1_bss_24 = 0;
    }
}

void fn_1_A50(HUMC_RESPONSE *resp)
{
    s32 i;
    HUMC_RESPONSE_WORD *word;

    if (HuMCUnkResponseCheck()) {
        OSReport("nbest\n");
        lbl_1_data_B0 = -3;
        return;
    }
    printf("\nresult:%d\n", resp->result);
    printf("confLvl:%d\n", resp->conf);
    for (i = 0; i < resp->nbrWords; i++) {
        printf("wordNum %d wordNo %d\n", resp->nbrWords, resp->itemP ? resp->itemP[0] : -1);
    }
    for (i = 0; i < -9; i++) {
        word = &resp->words[i];
        if (word) {
            printf("%d:confLvl %d wordNum %d wordNo %d \n", i, word->conf, word->nbrWords, word->itemP ? word->itemP[0] : -1);
        }
    }
    if (resp->result != 0 || resp->nbrWords == 0) {
        return;
    }
    if (resp->conf < 3000) {
        lbl_1_data_B0 = -2;
    } else {
        switch (resp->itemP[0]) {
            case 0:
                lbl_1_data_B0 = 0;
                break;
            case 1:
                lbl_1_data_B0 = 1;
                break;
            case 2:
                lbl_1_data_B0 = 2;
                break;
            case 3:
                lbl_1_data_B0 = 3;
                break;
            case 4:
                lbl_1_data_B0 = 4;
                break;
        }
    }
}

/* Not referenced by any code in the target */
float lbl_1_data_194[2] = { 90.0f, 90.0f };

void fn_1_C58(s32 no, float value)
{
    s32 i;

    for (i = 0; i < (no != 0 ? 3 : 16); i++) {
        if (!lbl_1_bss_110[no][i].used) {
            lbl_1_bss_110[no][i].used = 1;
            lbl_1_bss_110[no][i].value = value;
            break;
        }
    }
}

void fn_1_D00(OMOBJ *obj)
{
    s32 shiftId;
    s32 motId;
    M785_WORK *work;
    s32 unk14;
    s32 unk10;
    s32 unkC;
    s32 unk8;

    work = obj->data;
    unk14 = 0;
    unk10 = 0;
    unkC = 0;
    unk8 = work->unk0;
    lbl_1_bss_5C = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    motId = Hu3DMotionIDGet(lbl_1_bss_64->mdlId[0]);
    shiftId = Hu3DMotionShiftIDGet(lbl_1_bss_64->mdlId[0]);
    if (Hu3DMotionEndCheck(lbl_1_bss_64->mdlId[0]) && motId >= lbl_1_bss_64->mtnId[1] && motId <= lbl_1_bss_64->mtnId[5]
        && (shiftId == -1 || shiftId < lbl_1_bss_64->mtnId[1] || shiftId > lbl_1_bss_64->mtnId[5])) {
        Hu3DMotionShiftSet(lbl_1_bss_64->mdlId[0], lbl_1_bss_64->mtnId[0], lbl_1_data_7C[0], lbl_1_data_74[0],
            lbl_1_data_6E[0] ? 0 : HU3D_MOTATTR_LOOP);
    }
    if (Hu3DMotionEndCheck(lbl_1_bss_60->mdlId[0]) && lbl_1_bss_60->mtnId[1] == Hu3DMotionIDGet(lbl_1_bss_60->mdlId[0])
        && lbl_1_bss_60->mtnId[0] != Hu3DMotionShiftIDGet(lbl_1_bss_60->mdlId[0])) {
        Hu3DMotionShiftSet(lbl_1_bss_60->mdlId[0], lbl_1_bss_60->mtnId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    }
}

float fn_1_FD0(float t, float in, float mid, float out)
{
    float total = out / 2.0f + (in / 2.0f + mid);
    return t < in ? (1.0f + t) / 2.0f * t / in / total
        : t < in + mid ? (1.0f + in) / 2.0f * in / in / total + (t - in) / total
        : t < out + (in + mid) - 1.0f ? 1.0f - (1.0f + (out + (in + mid) - t - 1.0f)) / 2.0f * (out + (in + mid) - 1.0f - t - 1.0f) / (out - 1.0f) / total
        : 1.0f;
}

void fn_1_1194(void)
{
    M785_WORK *work = lbl_1_bss_64->data;
    s32 mode;

    if (HuMCMicGet() == 1) {
        HuMCSelWinContextSet(lbl_1_bss_20 == 0 ? lbl_1_bss_4E : lbl_1_bss_4C, NULL, work->padNo);
        lbl_1_data_B0 = HuMCSelWinChoiceGet();
        lbl_1_bss_28 = HuMCCurResponseGet();
        if (lbl_1_bss_28->result == -1 || lbl_1_bss_28->conf < 3000) {
            lbl_1_data_B0 = -2;
        } else if (HuMCUnkResponseCheck()) {
            lbl_1_data_B0 = -3;
            lbl_1_data_B0 = HuMCNewResponseGet(0x29000A);
            if (lbl_1_data_B0 == -1) {
                lbl_1_data_B0 = -4;
                while (lbl_1_data_B0 != -1) {
                    HuPrcVSleep();
                }
            }
        }
    } else {
        mode = 0;
        fn_1_SelWinOpen(work->padNo);
        HuMCSelWinContextSet(lbl_1_bss_20 == 0 ? lbl_1_bss_4E : lbl_1_bss_4C, NULL, work->padNo);
        while (1) {
            lbl_1_bss_28 = HuMCCurResponseGet();
            if (lbl_1_bss_28->result == 0) {
                lbl_1_data_B0 = lbl_1_bss_28->itemP[0];
                break;
            }
            mode = HuMCSelModeGet();
            HuPrcVSleep();
            if (mode != 0 && (HuPadBtnDown[work->padNo] & PAD_TRIGGER_R)) {
                HuMCResponseGet2();
                HuPrcVSleep();
                fn_1_SelWinOpen(work->padNo);
                HuMCSelWinContextSet(lbl_1_bss_20 == 0 ? lbl_1_bss_4E : lbl_1_bss_4C, NULL, work->padNo);
                HuPrcVSleep();
            }
        }
    }
    while (lbl_1_data_B0 != -1) {
        HuPrcVSleep();
    }
}

void fn_1_156C(OMOBJ *obj)
{
    M785_WORK *work;
    s32 i;

    work = lbl_1_bss_64->data;
    lbl_1_bss_5C = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    lbl_1_data_9C++;
    lbl_1_data_9C %= 0xF0000000;
    if (lbl_1_bss_3C > 0) {
        float scale;
        lbl_1_bss_3C++;
        lbl_1_bss_3C = lbl_1_bss_3C >= 60 ? 0 : lbl_1_bss_3C;
        scale = 1.0 + 0.1 * (1.0 + sin(M_PI * (360.0f * (lbl_1_bss_3C / 60.0f)) / 180.0));
        Hu3DModelScaleSet(lbl_1_bss_60->mdlId[7], scale, scale, scale);
    }
    if (lbl_1_bss_5C != MGSEQ_MODE_MAIN) {
        return;
    }
    lbl_1_bss_10++;
    switch (lbl_1_bss_C) {
        case 0:
            if (lbl_1_bss_10 == 1) {
                lbl_1_data_A8 = HuWinExCreate(16.0f, 346.0f, 544, 68, 0);
                HuWinExOpen(lbl_1_data_A8);
                if (work->padNo != -1) {
                    HuWinActivePadSet(lbl_1_data_A8, work->padNo == 0 ? 1 : work->padNo == 1 ? 2 : work->padNo == 2 ? 4 : work->padNo == 3 ? 8 : 15);
                }
                HuWinMesSet(lbl_1_data_A8, 0x290006);
                if (work->padNo == -1) {
                    HuWinComKeyWait(0x100, 0x100, 0x100, 0x100, 60);
                }
                Hu3DMotionShiftSet(lbl_1_bss_60->mdlId[0], lbl_1_bss_60->mtnId[1], 0.0f, 8.0f, 0);
                lbl_1_bss_10++;
            }
            if (lbl_1_bss_10 == 3) {
                HuWinMesSet(lbl_1_data_A8, 0x290007);
                if (work->padNo == -1) {
                    HuWinComKeyWait(0x100, 0x100, 0x100, 0x100, 60);
                }
                Hu3DMotionShiftSet(lbl_1_bss_60->mdlId[0], lbl_1_bss_60->mtnId[1], 0.0f, 8.0f, 0);
                lbl_1_bss_10++;
            }
            if (lbl_1_bss_10 == 6) {
                HuWinMesSet(lbl_1_data_A8, 0x290000);
                if (work->padNo == -1) {
                    HuWinComKeyWait(0x100, 0x100, 0x100, 0x100, 60);
                }
                Hu3DMotionShiftSet(lbl_1_bss_60->mdlId[0], lbl_1_bss_60->mtnId[1], 0.0f, 8.0f, 0);
                lbl_1_bss_C++;
                lbl_1_bss_10 = 0;
            } else if (HuWinStatGet(lbl_1_data_A8) != 0) {
                lbl_1_bss_10--;
            }
            break;
        case 1:
            if (work->padNo == -1) {
                if (lbl_1_bss_10 >= 60) {
                    lbl_1_bss_4 = NULL;
                    lbl_1_data_B0 = -1;
                    lbl_1_bss_C++;
                    lbl_1_bss_10 = 0;
                    Hu3DMotionShiftSet(lbl_1_bss_64->mdlId[0], lbl_1_bss_64->mtnId[1], lbl_1_data_7C[1], lbl_1_data_74[1],
                        lbl_1_data_6E[1] ? 0 : HU3D_MOTATTR_LOOP);
                    lbl_1_bss_20 = 1;
                }
            } else {
                if (lbl_1_bss_10 == 1) {
                    lbl_1_bss_4 = HuPrcChildCreate(fn_1_1194, 0x66, 0x1800, 0, lbl_1_bss_58);
                }
                if (lbl_1_data_B0 > -1) {
                    if (lbl_1_bss_24) {
                        HuMCSelWinKill();
                        HuMCSelWinContextKill();
                        lbl_1_bss_24 = 0;
                    }
                    if (lbl_1_bss_4) {
                        HuMCSelWinContextKill();
                        HuPrcKill(lbl_1_bss_4);
                    }
                    lbl_1_bss_4 = NULL;
                    lbl_1_data_B0 = -1;
                    lbl_1_bss_C++;
                    lbl_1_bss_10 = 0;
                    Hu3DMotionShiftSet(lbl_1_bss_64->mdlId[0], lbl_1_bss_64->mtnId[1], lbl_1_data_7C[1], lbl_1_data_74[1],
                        lbl_1_data_6E[1] ? 0 : HU3D_MOTATTR_LOOP);
                    lbl_1_bss_20 = 1;
                } else if (lbl_1_data_B0 < -1) {
                    lbl_1_data_B0 = -1;
                }
            }
            break;
        case 2:
            if (lbl_1_bss_10 == 1) {
                Hu3DMotionShiftSet(lbl_1_bss_60->mdlId[0], lbl_1_bss_60->mtnId[1], 0.0f, 8.0f, 0);
                HuWinMesSet(lbl_1_data_A8, 0x290001);
            }
            if (lbl_1_bss_10 != 1 && HuWinStatGet(lbl_1_data_A8) == 0) {
                lbl_1_bss_44++;
                for (i = 0; i < lbl_1_data_B4; i++) {
                    s32 mdlId = lbl_1_bss_60->mdlId[i + 2];
                    if (lbl_1_bss_40 == 0) {
                        s32 time;
                        float t;
                        time = lbl_1_bss_44 - i * 30;
                        time = time < 0 ? 0 : time;
                        if (time == 0) {
                            Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
                        } else {
                            t = time > 40 ? 1.0f : time / 40.0f;
                            t = 0.5f * t + 0.5f * (1.0f - (1.0f - t) * (1.0f - t));
                            Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
                            Hu3DModelAttrSet(mdlId, 0x400000);
                            Hu3DModelPosSet(mdlId, 150.0f * (i - (lbl_1_data_B4 - 1) * 0.5f), 275.0f + 500.0f * (1.0f - t), -120.0f);
                            Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 1.5f * (360.0f * (1.0f - t)));
                            if (time == 5) {
                                HuAudFXPlay(0x7B1);
                            }
                        }
                        if (lbl_1_bss_44 == lbl_1_data_B4 * 30 + 55) {
                            lbl_1_bss_40++;
                            lbl_1_bss_44 = 0;
                        }
                    } else if (lbl_1_bss_40 == 1) {
                        float t;
                        t = lbl_1_bss_44 < 15 ? lbl_1_bss_44 / 15.0f
                            : lbl_1_bss_44 < 165 ? 1.0f
                            : lbl_1_bss_44 < 180 ? 1.0f - (lbl_1_bss_44 - 165) / 15.0f
                            : 0.0f;
                        if (lbl_1_bss_44 == 1 || lbl_1_bss_44 == 165) {
                            HuAudFXPlay(0x7B2);
                        }
                        Hu3DModelRotSet(mdlId, 0.0f, 180.0f * t, 0.0f);
                        Hu3DModelAttrReset(mdlId, 0x400000);
                        if (lbl_1_bss_44 >= 190) {
                            lbl_1_bss_40++;
                        }
                    }
                }
                if (lbl_1_bss_40 == 2) {
                    lbl_1_bss_C++;
                    lbl_1_bss_10 = 0;
                }
            }
            break;
        case 3:
            if (lbl_1_bss_10 == 1) {
                do {
                    lbl_1_bss_14 = rand8() % lbl_1_data_B4;
                } while (lbl_1_data_E0[lbl_1_bss_14] != 0);
                lbl_1_data_E0[lbl_1_bss_14] = 1;
                {
                s32 mdlId;
                mdlId = lbl_1_bss_60->mdlId[7];
                Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelPosSet(mdlId, 150.0f * (lbl_1_bss_14 - (lbl_1_data_B4 - 1) * 0.5f), 275.0f, -120.0f);
                }
                HuAudFXPlay(0x7B3);
                HuWinMesSet(lbl_1_data_A8, 0x290002);
                Hu3DMotionShiftSet(lbl_1_bss_60->mdlId[0], lbl_1_bss_60->mtnId[1], 0.0f, 8.0f, 0);
                lbl_1_data_B0 = -1;
            } else if (lbl_1_bss_10 == 2) {
                if (HuWinStatGet(lbl_1_data_A8) == 0) {
                    if (lbl_1_bss_8 && lbl_1_bss_8) {
                        MgTimerKill(lbl_1_bss_8);
                        lbl_1_bss_8 = NULL;
                    }
                    lbl_1_bss_8 = MgTimerCreate(0);
                    MgTimerParamSet(lbl_1_bss_8, 600, 0, 0);
                    MgTimerRecordDispOn(lbl_1_bss_8);
                    MgTimerModeOnSet(lbl_1_bss_8, 1);
                    if (work->padNo != -1) {
                        lbl_1_bss_4 = HuPrcChildCreate(fn_1_1194, 0x66, 0x1800, 0, lbl_1_bss_58);
                    }
                } else {
                    lbl_1_bss_10 = 1;
                }
            }
            lbl_1_bss_3C = lbl_1_bss_3C == 0 ? 1 : lbl_1_bss_3C;
            if (lbl_1_bss_10 < 2) {
                break;
            }
            if (work->padNo == -1 && lbl_1_bss_10 == 110) {
                s32 comRate[4] = { 50, 50, 75, 90 };
                lbl_1_data_B0 = rand8() / 255.0f <= comRate[work->comDif] / 100.0f ? lbl_1_data_CC[lbl_1_bss_14] : (lbl_1_data_CC[lbl_1_bss_14] + 1) % 5;
            }
            if (lbl_1_data_B0 > -1) {
                Hu3DMotionShiftSet(lbl_1_bss_64->mdlId[0], lbl_1_bss_64->mtnId[1], lbl_1_data_7C[1], lbl_1_data_74[1],
                    lbl_1_data_6E[1] ? 0 : HU3D_MOTATTR_LOOP);
                lbl_1_bss_18 = lbl_1_data_B0;
                lbl_1_bss_C++;
                lbl_1_bss_10 = 0;
            }
            if (lbl_1_data_B0 == -2) {
                MgTimerModeOffSet(lbl_1_bss_8);
                HuWinMesSet(lbl_1_data_A8, 0x290005);
                Hu3DMotionShiftSet(lbl_1_bss_60->mdlId[0], lbl_1_bss_60->mtnId[1], 0.0f, 8.0f, 0);
                lbl_1_bss_C = 7;
                break;
            }
            if (lbl_1_data_B0 == -3) {
                MgTimerModeOffSet(lbl_1_bss_8);
            }
            if (lbl_1_data_B0 == -4) {
                MgTimerModeOnSet(lbl_1_bss_8, 1);
                lbl_1_data_B0 = -1;
            }
            if (lbl_1_bss_C == 3 && lbl_1_bss_10 > 2 && MgTimerDoneCheck(lbl_1_bss_8)) {
                HuWinMesSet(lbl_1_data_A8, 0x290009);
                Hu3DMotionShiftSet(lbl_1_bss_60->mdlId[0], lbl_1_bss_60->mtnId[1], 0.0f, 8.0f, 0);
                lbl_1_bss_C = 9;
                lbl_1_bss_10 = 0;
            }
            if (lbl_1_bss_C != 3) {
                MgTimerModeOnSet(lbl_1_bss_8, 1);
                lbl_1_bss_8->stopF = TRUE;
                if (lbl_1_bss_24) {
                    HuMCSelWinKill();
                    HuMCSelWinContextKill();
                    lbl_1_bss_24 = 0;
                }
                if (lbl_1_bss_4) {
                    HuMCSelWinContextKill();
                    HuPrcKill(lbl_1_bss_4);
                }
                lbl_1_bss_4 = NULL;
                lbl_1_data_B0 = -1;
            }
            break;
        case 7:
            if (HuWinStatGet(lbl_1_data_A8) == 0) {
                MgTimerModeOnSet(lbl_1_bss_8, 1);
                lbl_1_data_B0 = -1;
                lbl_1_bss_C = 3;
            } else {
                lbl_1_bss_10--;
            }
            break;
        case 4:
            Hu3DModelAttrSet(lbl_1_bss_60->mdlId[7], HU3D_ATTR_DISPOFF);
            if (lbl_1_bss_10 == 1) {
                if (lbl_1_bss_18 == lbl_1_data_CC[lbl_1_bss_14]) {
                    lbl_1_bss_C = 5;
                    lbl_1_bss_10 = 0;
                    lbl_1_bss_1C++;
                } else {
                    lbl_1_bss_C = 6;
                    lbl_1_bss_10 = 0;
                }
            }
            break;
        case 5:
            if (lbl_1_bss_10 == 1) {
                if (lbl_1_data_B4 <= lbl_1_bss_1C) {
                    HuWinMesSet(lbl_1_data_A8, 0x290008);
                } else {
                    HuWinMesSet(lbl_1_data_A8, 0x290003);
                }
                Hu3DMotionShiftSet(lbl_1_bss_60->mdlId[0], lbl_1_bss_60->mtnId[1], 0.0f, 8.0f, 0);
                HuAudFXPlay(12);
            }
            if (lbl_1_bss_10 <= 45) {
                Hu3DModelRotSet(lbl_1_bss_60->mdlId[lbl_1_bss_14 + 2], 0.0f, 180.0f * (lbl_1_bss_10 / 45.0f), 0.0f);
            }
            if (lbl_1_bss_10 >= 150) {
                if (lbl_1_data_B4 <= lbl_1_bss_1C) {
                    lbl_1_bss_C = 10;
                    lbl_1_bss_10 = 0;
                } else {
                    lbl_1_bss_C = 3;
                    lbl_1_bss_10 = 0;
                }
            }
            break;
        case 6:
            if (lbl_1_bss_10 == 1) {
                HuWinMesSet(lbl_1_data_A8, 0x290004);
                Hu3DMotionShiftSet(lbl_1_bss_60->mdlId[0], lbl_1_bss_60->mtnId[1], 0.0f, 8.0f, 0);
                HuAudFXPlay(13);
            }
            if (lbl_1_bss_10 <= 45) {
                Hu3DModelRotSet(lbl_1_bss_60->mdlId[lbl_1_bss_14 + 2], 0.0f, 180.0f * (lbl_1_bss_10 / 45.0f), 0.0f);
            }
            if (lbl_1_bss_10 >= 55 && lbl_1_bss_10 <= 100) {
                for (i = 0; i < lbl_1_data_B4; i++) {
                    if (lbl_1_data_E0[i] == 0) {
                        Hu3DModelRotSet(lbl_1_bss_60->mdlId[i + 2], 0.0f, 180.0f * ((lbl_1_bss_10 - 55) / 45.0f), 0.0f);
                    }
                }
                if (lbl_1_bss_10 == 55) {
                    HuAudFXPlay(0x7B2);
                }
            }
            if (lbl_1_bss_10 >= 150) {
                lbl_1_bss_C = 11;
                lbl_1_bss_10 = 0;
            }
            break;
        case 9:
            Hu3DModelAttrSet(lbl_1_bss_60->mdlId[7], HU3D_ATTR_DISPOFF);
            if (HuWinStatGet(lbl_1_data_A8) != 0) {
                lbl_1_bss_10--;
                break;
            }
            if (lbl_1_bss_10 >= 55 && lbl_1_bss_10 <= 100) {
                for (i = 0; i < lbl_1_data_B4; i++) {
                    if (lbl_1_data_E0[i] == 0 || i == lbl_1_bss_14) {
                        Hu3DModelRotSet(lbl_1_bss_60->mdlId[i + 2], 0.0f, 180.0f * ((lbl_1_bss_10 - 55) / 45.0f), 0.0f);
                    }
                }
                if (lbl_1_bss_10 == 55) {
                    HuAudFXPlay(0x7B2);
                }
            }
            if (lbl_1_bss_10 >= 150) {
                lbl_1_data_B0 = -1;
                lbl_1_bss_C = 11;
                lbl_1_bss_10 = 0;
            }
            break;
        case 10:
            if (lbl_1_bss_10 == 1 && lbl_1_data_A8 != -1) {
                HuAudSStreamAllFadeOut(1000);
                HuWinExClose(lbl_1_data_A8);
                lbl_1_data_A8 = -1;
            }
            if (lbl_1_bss_10 == 40) {
                Hu3DMotionShiftSet(lbl_1_bss_64->mdlId[0], lbl_1_bss_64->mtnId[4], lbl_1_data_7C[4], lbl_1_data_74[4],
                    lbl_1_data_6E[4] ? 0 : HU3D_MOTATTR_LOOP);
                {
                    s32 playerNo = work->unk4;
                    if (!_CheckFlag(0x10010)) {
                        GwPlayer[playerNo].unk32 = 10;
                    }
                }
                HuAudJinglePlay(0x68);
            }
            if (lbl_1_bss_10 == 1) {
                HuAudFXPlay(0x7B1);
            }
            if (lbl_1_bss_10 > 0 && lbl_1_bss_10 < 40) {
                for (i = 0; i < lbl_1_data_B4; i++) {
                    s32 mdlId = lbl_1_bss_60->mdlId[i + 2];
                    s32 time;
                    float t;
                    time = lbl_1_bss_10;
                    t = time > 40 ? 1.0f : time / 40.0f;
                    t = 1.0f - t;
                    if (lbl_1_bss_10 >= 39) {
                        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
                    } else {
                        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
                    }
                    Hu3DModelAttrSet(mdlId, 0x400000);
                    Hu3DModelPosSet(mdlId, 150.0f * (i - (lbl_1_data_B4 - 1) * 0.5f), 275.0f + 500.0f * (1.0f - t), -120.0f);
                    Hu3DModelRotSet(mdlId, 0.0f, 180.0f, 1.5f * (360.0f * (1.0f - t)));
                }
            }
            if (lbl_1_bss_10 >= 280) {
                lbl_1_bss_C = 12;
                lbl_1_bss_10 = 0;
            }
            break;
        case 11:
            if (lbl_1_bss_10 == 1 && lbl_1_data_A8 != -1) {
                HuAudSStreamAllFadeOut(1000);
                HuWinExClose(lbl_1_data_A8);
                lbl_1_data_A8 = -1;
            }
            if (lbl_1_bss_10 == 40) {
                Hu3DMotionShiftSet(lbl_1_bss_64->mdlId[0], lbl_1_bss_64->mtnId[5], lbl_1_data_7C[5], lbl_1_data_74[5],
                    lbl_1_data_6E[5] ? 0 : HU3D_MOTATTR_LOOP);
                {
                    s32 playerNo = work->unk4;
                    if (!_CheckFlag(0x10010)) {
                        GwPlayer[playerNo].unk32 = 0;
                    }
                }
                HuAudJinglePlay(0x69);
            }
            if (lbl_1_bss_10 == 1) {
                HuAudFXPlay(0x7B1);
            }
            if (lbl_1_bss_10 > 0 && lbl_1_bss_10 <= 40) {
                for (i = 0; i < lbl_1_data_B4; i++) {
                    s32 mdlId = lbl_1_bss_60->mdlId[i + 2];
                    s32 time;
                    float t;
                    time = lbl_1_bss_10;
                    t = time > 40 ? 1.0f : time / 40.0f;
                    t = 1.0f - t;
                    if (lbl_1_bss_10 >= 40) {
                        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
                    } else {
                        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
                    }
                    Hu3DModelAttrSet(mdlId, 0x400000);
                    Hu3DModelPosSet(mdlId, 150.0f * (i - (lbl_1_data_B4 - 1) * 0.5f), 275.0f + 500.0f * (1.0f - t), -120.0f);
                    Hu3DModelRotSet(mdlId, 0.0f, 180.0f, 1.5f * (360.0f * (1.0f - t)));
                }
            }
            if (lbl_1_bss_10 >= 250) {
                lbl_1_bss_C = 12;
                lbl_1_bss_10 = 0;
            }
            break;
        case 12:
            MgSeqModeSet(MGSEQ_MODE_FADEOUT);
            break;
    }
}

void fn_1_3BF8(s16 mode, s16 frameNo)
{
}

void fn_1_3BFC(s16 mode, s16 frameNo)
{
}

void fn_1_3C00(s16 mode, s16 frameNo)
{
}

void fn_1_3C04(s16 mode, s16 frameNo)
{
}

void fn_1_3C08(s16 mode, s16 frameNo)
{
}

void fn_1_3C0C(s16 mode, s16 frameNo)
{
}

void fn_1_3C10(s16 mode, s16 frameNo)
{
    if (frameNo >= 60) {
        MgSeqModeNext();
    }
}

void fn_1_3C40(OMOBJ *obj)
{
    s32 frame;
    s32 i;
    M785_WORK *work;

    frame = MgSeqFrameNoGet();
    work = lbl_1_bss_64->data;
    lbl_1_bss_5C = MgSeqModeGet();
    frame = MgSeqFrameNoGet();
    lbl_1_bss_5C = MgSeqModeGet();
    switch (lbl_1_bss_5C) {
        case MGSEQ_MODE_FADEIN:
            if (frame == 1) {
                HuAudSStreamPlay(0x3E);
            }
            if (!WipeCheckEnd() && frame >= 120) {
                MgSeqModeSet(MGSEQ_MODE_MAIN);
            }
            break;
        case MGSEQ_MODE_START:
            if (lbl_1_data_A0 == -1) {
                GMesStatGet(MgSeqTimerGMesIDGet()) & 0x10;
            }
            break;
        case MGSEQ_MODE_MAIN:
            frame == 0;
            break;
        case MGSEQ_MODE_FINISH:
            lbl_1_bss_C = 2;
            frame == 1;
            if (lbl_1_data_A0 != -1 && (GMesStatGet(MgSeqTimerGMesIDGet()) & 0x10)) {
                HuAudSStreamFadeOut(lbl_1_data_A0, 100);
                lbl_1_data_A0 = -1;
            }
            if (frame >= 20 && lbl_1_bss_8) {
                MgTimerDispOff(lbl_1_bss_8);
                lbl_1_bss_8 = NULL;
            }
            break;
        case MGSEQ_MODE_PREWIN:
            if (frame >= 60) {
                if (lbl_1_data_98 == -1) {
                    lbl_1_data_98 = 4;
                }
                MgSeqModeNext();
            }
            break;
        case MGSEQ_MODE_WINNER:
            if (frame == 0) {
                lbl_1_bss_C = 3;
                for (i = 0; i < 4; i++) {
                    lbl_1_data_98 == (i > 0);
                }
            }
            break;
        case MGSEQ_MODE_EXIT:
            break;
    }
}

void fn_1_3E78(OMOBJ *obj)
{
    s32 list[4] = { 0, 1, 2, 3 };
    M785_WORK *work;
    s32 i;
    s32 j;
    s32 playerNo;
    s32 count;

    count = 0;
    work = obj->data;
    memset(work, 0, sizeof(M785_WORK));
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (i == GwPlayerConf[j].grpNo) {
                list[count] = j;
                count++;
            }
        }
    }
    work->unk0 = obj->work[0];
    work->unk4 = list[work->unk0];
    if (work->unk4 == 4) {
        work->unk4 = work->unk0;
    }
    work->unkC = GwPlayerConf[work->unk4].charNo;
    work->unk8 = work->unkC;
    work->padNo = GwPlayerConf[work->unk4].type ? -1 : GwPlayerConf[work->unk4].padNo;
    work->comDif = work->padNo != -1 ? 0 : GwPlayerConf[work->unk4].comDif;
    work->unk18 = 1;
    for (i = 0, playerNo = -1; i < (GwSystem.unk0C_6 ? 8 : 4); i++) {
        if (work->unkC == GwPlayer[i].charNo) {
            playerNo = i;
        }
    }
    if (playerNo != -1) {
        work->unk18 = GwSystem.unk0C_6 ? GwPlayer[playerNo % 4].unk0D_2 : (GwSystem.tagF ? 1 : GwPlayer[playerNo].unk0D_2);
    }
    obj->mdlId[0] = CharModelCreate(work->unkC, 1);
    for (i = 0; i < 6; i++) {
        obj->mtnId[i] = CharMotionCreate(work->unkC, lbl_1_data_38[i]);
    }
    Hu3DMotionShiftSet(lbl_1_bss_64->mdlId[0], lbl_1_bss_64->mtnId[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    omSetTra(obj, -200.0f, 10.0f, 0.0f);
    omSetRot(obj, 0.0f, 90.0f, 0.0f);
    Hu3DModelLayerSet(obj->mdlId[0], 3);
    CharEffectLayerSet(3);
    Hu3DModelShadowSet(obj->mdlId[0]);
    Hu3DModelAmbSet(obj->mdlId[0], 1.1f, 1.1f, 1.1f);
    obj->objFunc = fn_1_D00;
}

void fn_1_4268(OMOBJ *obj)
{
    s32 mdlNo;
    s32 i;
    M785_WORK *work;
    s32 j;

    work = lbl_1_bss_64->data;
    mdlNo = 0;
    obj->mdlId[mdlNo] = Hu3DModelCreateData(DATA_MAKE_NUM(0xA3, 0));
    Hu3DModelLayerSet(obj->mdlId[mdlNo], 3);
    obj->mtnId[0] = Hu3DJointMotionData(obj->mdlId[mdlNo], DATA_MAKE_NUM(0xA3, 1));
    obj->mtnId[1] = Hu3DJointMotionData(obj->mdlId[mdlNo], DATA_MAKE_NUM(0xA3, 2));
    obj->mtnId[2] = Hu3DJointMotionData(obj->mdlId[mdlNo], DATA_MAKE_NUM(0xA3, 3));
    obj->mtnId[3] = Hu3DJointMotionData(obj->mdlId[mdlNo], DATA_MAKE_NUM(0xA3, 4));
    Hu3DMotionSet(obj->mdlId[mdlNo], obj->mtnId[0]);
    Hu3DModelAttrSet(obj->mdlId[mdlNo], HU3D_MOTATTR_LOOP);
    Hu3DModelShadowSet(obj->mdlId[mdlNo]);
    Hu3DModelAmbSet(obj->mdlId[mdlNo], 1.1f, 1.1f, 1.1f);
    omSetTra(obj, 200.0f, 10.0f, 0.0f);
    omSetRot(obj, 0.0f, -60.0f, 0.0f);
    mdlNo = 1;
    obj->mdlId[mdlNo] = Hu3DModelCreateData(DATA_MAKE_NUM(0xA3, 11));
    Hu3DModelLayerSet(obj->mdlId[mdlNo], 1);
    Hu3DModelAttrSet(obj->mdlId[mdlNo], HU3D_MOTATTR_LOOP);
    Hu3DModelShadowMapObjSet(obj->mdlId[mdlNo], "m785_07-floor");
    Hu3DModelShadowMapObjSet(obj->mdlId[mdlNo], "m785_07-dai01");
    Hu3DModelShadowMapObjSet(obj->mdlId[mdlNo], "m785_07-dai02");
    Hu3DModelShadowMapObjSet(obj->mdlId[mdlNo], "m785_07-dai03");
    lbl_1_data_B4 = work->unk18 == 0 ? 5 : (work->unk18 == 1 ? 4 : (work->unk18 == 2 ? 4 : 3));
    for (i = 0; i < lbl_1_data_B4; i++) {
        s32 mdlList[5] = { DATA_MAKE_NUM(0xA3, 5), DATA_MAKE_NUM(0xA3, 6), DATA_MAKE_NUM(0xA3, 7), DATA_MAKE_NUM(0xA3, 8), DATA_MAKE_NUM(0xA3, 9) };
        mdlNo = i + 2;
        do {
            lbl_1_data_CC[i] = rand8() % 5;
            for (j = 0; j < i; j++) {
                if (lbl_1_data_CC[i] == lbl_1_data_CC[j]) {
                    break;
                }
            }
        } while (j != i);
        obj->mdlId[mdlNo] = Hu3DModelCreateData(mdlList[lbl_1_data_CC[i]]);
        Hu3DModelLayerSet(obj->mdlId[mdlNo], 2);
        Hu3DModelAttrSet(obj->mdlId[mdlNo], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(obj->mdlId[mdlNo], HU3D_ATTR_DISPOFF);
        Hu3DModelShadowSet(obj->mdlId[mdlNo]);
    }
    mdlNo = 7;
    obj->mdlId[mdlNo] = Hu3DModelCreateData(DATA_MAKE_NUM(0xA3, 10));
    Hu3DModelLayerSet(obj->mdlId[mdlNo], 4);
    Hu3DModelAttrSet(obj->mdlId[mdlNo], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(obj->mdlId[mdlNo], HU3D_ATTR_DISPOFF);
    mdlNo = 8;
    obj->mdlId[mdlNo] = Hu3DModelCreateData(DATA_MAKE_NUM(0xA3, 12));
    Hu3DModelLayerSet(obj->mdlId[mdlNo], 1);
    Hu3DModelAttrSet(obj->mdlId[mdlNo], HU3D_MOTATTR_PAUSE);
    Hu3DModelShadowSet(obj->mdlId[mdlNo]);
    {
        s32 timeList[12] = { 20, 1, 1, 20, 20, 1, 1, 30, 30, 30, 20, 20 };
        Hu3DMotionTimeSet(obj->mdlId[mdlNo], timeList[work->unkC]);
    }
    mdlNo = 9;
    obj->mdlId[mdlNo] = Hu3DModelCreateData(DATA_MAKE_NUM(0xA3, 13));
    Hu3DModelLayerSet(obj->mdlId[mdlNo], 1);
    Hu3DModelAttrSet(obj->mdlId[mdlNo], HU3D_MOTATTR_LOOP);
    obj->objFunc = fn_1_156C;
}

void fn_1_48B0(OMOBJ *obj)
{
    obj->objFunc = fn_1_3C40;
}

void ObjectSetup(void)
{
    s32 i;

    OSReport("******* M785 ObjectSetup *********\n");
    lbl_1_bss_58 = omInitObjMan(600, 0x2000);
    omSystemKeyCheckSetup(lbl_1_bss_58);
    omSysPauseEnable(FALSE);
    for (i = 0; i < 8; i++) {
        lbl_1_bss_70[i].unk0 = 0;
        lbl_1_bss_70[i].unk10 = -1;
    }
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 45.0f, 10.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(HU3D_CAM0, 0, 0, 640, 480);
    CZoom = 825.0f;
    Center.x = 0.0f;
    Center.y = 150.0f;
    Center.z = 0.0f;
    CRot.x = 0.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Hu3DLighInit();
    {
        HuVecF lightPos = { 0.0f, 5000.0f, 0.0f };
        HuVecF lightDir = { 0.125f, -1.0f, -0.5f };
        HuVecF unkVec = { 0.0f, -1.0f, -1.0f };
        HuVecF shadowPos;
        HuVecF shadowUp;
        HuVecF shadowTarget;
        GXColor lightColor = { 255, 255, 255, 255 };
        GXColor unkColor = { 192, 192, 255, 255 };

        lbl_1_bss_50 = Hu3DGLightCreateV(&lightPos, &lightDir, &lightColor);
        Hu3DGLightStaticSet(lbl_1_bss_50, TRUE);
        Hu3DGLightInfinitytSet(lbl_1_bss_50);
        shadowPos.x = 0.0f;
        shadowPos.y = 20000.0f;
        shadowPos.z = -2500.0f;
        shadowUp.x = 0.0f;
        shadowUp.y = 1.0f;
        shadowUp.z = 0.0f;
        shadowTarget.x = 0.0f;
        shadowTarget.y = 0.0f;
        shadowTarget.z = 0.01f;
        Hu3DShadowMultiCreate(2.5f, 15000.0f, 23000.0f, 1);
        Hu3DShadowMultiTPLvlSet(0.5f, 1);
        Hu3DShadowMultiPosSet(&shadowPos, &shadowUp, &shadowTarget, 1);
        Hu3DShadowMultiColSet(0, 0, 0, 1);
    }
    lbl_1_bss_54 = -1;
    lbl_1_data_98 = -1;
    HuWinInit(0);
    HuMCInit(GWLanguageGet());
    HuMCConfThresholdSet(100);
    lbl_1_bss_4E = HuMCContextCreate("/mic/ctx/m785_words01");
    lbl_1_bss_4C = HuMCContextCreate("/mic/ctx/m785_words02");
    lbl_1_bss_48 = fn_1_A50;
    MgSeqCreate(&lbl_1_data_F4);
}

void fn_1_4D50(s16 mode, s16 frameNo)
{
    s32 i;
    OMOBJ *obj;

    lbl_1_bss_60 = omAddObjEx(lbl_1_bss_58, 0x65, 10, 4, 1, fn_1_4268);
    for (i = 0; i < 1; i++) {
        obj = lbl_1_bss_64 = omAddObjEx(lbl_1_bss_58, 0x64, 2, 6, 0, fn_1_3E78);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M785_WORK), 0x10000000);
        obj->work[0] = i;
    }
    lbl_1_bss_68 = omAddObjEx(lbl_1_bss_58, 0x7FDA, 0, 0, -1, omOutView);
    lbl_1_bss_68->work[0] = 1;
    lbl_1_bss_6C = omAddObjEx(lbl_1_bss_58, 0x66, 0, 0, -1, fn_1_48B0);
    MgSeqModeNext();
}

void fn_1_4E94(s16 mode, s16 frameNo)
{
    MgSeqModeNext();
    if (lbl_1_bss_8) {
        MgTimerKill(lbl_1_bss_8);
        lbl_1_bss_8 = NULL;
    }
    if (lbl_1_bss_4) {
        HuMCSelWinContextKill();
        HuPrcKill(lbl_1_bss_4);
    }
    lbl_1_bss_4 = NULL;
    HuMCContextKill(lbl_1_bss_4E);
    HuMCContextKill(lbl_1_bss_4C);
    HuMCClose();
    if (lbl_1_bss_54 >= 0) {
        GMesKill(lbl_1_bss_54);
    }
    GMesClose();
    HuAudAllStop();
    omOvlReturnEx(lbl_1_data_A4, 1);
}
