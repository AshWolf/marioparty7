#include "math.h"
#include "dolphin.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/wipe.h"
#include "game/mg/seqman.h"

/* Defined in the DOL (0x80005B60); no shared header declares it yet. */
int rand8(void);

/* Player state (OMOBJ data, 0xFC bytes) */
typedef struct M778Player_s {
    /* 0x00 */ s32 no;
    /* 0x04 */ s32 partnerNo;
    /* 0x08 */ s32 charNo;
    /* 0x0C */ s32 grpNo;
    /* 0x10 */ s32 padNo;
    /* 0x14 */ s32 btn;
    /* 0x18 */ s16 mdlId;
    /* 0x1A */ s16 motId[9];
    /* 0x2C */ s16 motNo;
    /* 0x2E */ s16 order;
    /* 0x30 */ s32 arrived;
    /* 0x34 */ HuVecF pos;
    /* 0x40 */ HuVecF vel;
    /* 0x4C */ HuVecF unk4C;
    /* 0x58 */ HuVecF unk58;
    /* 0x64 */ HuVecF unk64;
    /* 0x70 */ HuVecF unk70;
    /* 0x7C */ float timer;
    /* 0x80 */ HuVecF dir;
    /* 0x8C */ HuVecF rot;
    /* 0x98 */ float rotSpeed;
    /* 0x9C */ HuVecF bezier[3];
    /* 0xC0 */ float bezierT;
    /* 0xC4 */ float bezierMax;
    /* 0xC8 */ s32 com;
    /* 0xCC */ s32 comDif;
    /* 0xD0 */ float comParam[6];
    /* 0xE8 */ float unkE8;
    /* 0xEC */ float unkEC;
    /* 0xF0 */ s32 out;
    /* 0xF4 */ s32 hit;
    /* 0xF8 */ s32 jumpState;
} M778_PLAYER;

/* Rolling bar state (OMOBJ data, 0x1C8 bytes) */
typedef struct M778Bar_s {
    /* 0x000 */ s16 mdlId;
    /* 0x002 */ s16 hitMdlId;
    /* 0x004 */ s32 moving;
    /* 0x008 */ s16 frame;
    /* 0x00C */ HuVecF point[8];
    /* 0x06C */ HuVecF vel[8];
    /* 0x0CC */ HuVecF prevPoint[8];
    /* 0x12C */ HuVecF prevVel[8];
    /* 0x18C */ HuVecF center;
    /* 0x198 */ HuVecF axis;
    /* 0x1A4 */ float angle[8];
    /* 0x1C4 */ s32 count;
} M778_BAR;

/* Arm on each side of the stage (OMOBJ data) */
typedef struct M778Arm_s {
    /* 0x00 */ s16 mdlId;
    /* 0x02 */ s16 motId[3];
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 state;
    /* 0x10 */ s16 timer;
} M778_ARM;

typedef struct M778Sound_s {
    /* 0x00 */ s32 num;
    /* 0x04 */ float x[8];
    /* 0x24 */ float z[8];
    /* 0x44 */ s32 seNo;
    /* 0x48 */ s16 pitch;
} M778_SOUND;

/* Mario Party 7 keeps GwPlayer entries 0x110 bytes apart; the shared header still has the 0x108 Mario Party 6 layout. */
typedef struct M778GwPlayer_s {
    u8 unk0[0x32];
    s16 unk32;
    u8 unk34[0x110 - 0x34];
} M778_GWPLAYER;
#define M778GwPlayer ((M778_GWPLAYER *)GwPlayer)

#define M778_PAN(x) (64.0f + 63.0f * (0.25f * ((x) / 525.0f)) + 0.5)

/* .data */
HuVecF lbl_1_data_0[8] = {
    { -525.0f, 0.0f, 0.0f },
    { -375.0f, 0.0f, 0.0f },
    { -225.0f, 0.0f, 0.0f },
    { -75.0f, 0.0f, 0.0f },
    { 75.0f, 0.0f, 0.0f },
    { 225.0f, 0.0f, 0.0f },
    { 375.0f, 0.0f, 0.0f },
    { 525.0f, 0.0f, 0.0f },
};

HuVecF lbl_1_data_60[8] = {
    { -525.0f, -120.0f, 240.0f },
    { -375.0f, -120.0f, 240.0f },
    { -225.0f, -120.0f, 240.0f },
    { -75.0f, -120.0f, 240.0f },
    { 75.0f, -120.0f, 240.0f },
    { 225.0f, -120.0f, 240.0f },
    { 375.0f, -120.0f, 240.0f },
    { 525.0f, -120.0f, 240.0f },
};

HuVecF lbl_1_data_C0[2] = {
    { -150.0f, 0.0f, 0.0f },
    { 155.0f, 0.0f, 0.0f },
};

#define M778_DATANUM(dir, file) (((dir) << 16) | (file))
#define M778_MOT(dir) \
    { M778_DATANUM(dir, 0x00), M778_DATANUM(dir, 0x03), M778_DATANUM(dir - 6, 0x6D), M778_DATANUM(dir, 0x02), M778_DATANUM(dir - 6, 0x35), \
      M778_DATANUM(dir - 6, 0x6E), M778_DATANUM(dir, 0x15), M778_DATANUM(dir, 0x06), M778_DATANUM(dir - 6, 0x31) }

u32 lbl_1_data_D8[12][9] = {
    M778_MOT(0xB0),
    M778_MOT(0x4F),
    M778_MOT(0xE1),
    M778_MOT(0x10D),
    M778_MOT(0x105),
    M778_MOT(0x24),
    M778_MOT(0xFE),
    M778_MOT(0x48),
    M778_MOT(0xEE),
    M778_MOT(0x41),
    M778_MOT(0x1D),
    M778_MOT(0x3A),
};

OM_CAMERA_VIEW lbl_1_data_288[4] = {
    { { 0.0f, 175.0f, 0.0f }, { -15.15f, 0.0f, 0.0f }, 3250.0f },
    { { 175.0f, 250.0f, 0.0f }, { -31.095001f, 31.78125f, 0.0f }, 3950.0f },
    { { 0.0f, 175.0f, 0.0f }, { -15.15f, 0.0f, 0.0f }, 3250.0f },
    { { 0.0f, 170.0f, 0.0f }, { -15.15f, 0.0f, 0.0f }, 3350.0f },
};
s32 lbl_1_data_2F8 = 1;

HuVecF lbl_1_data_2FC = { 0.0f, 5000.0f, 0.0f };
HuVecF lbl_1_data_308 = { -0.1f, -1.0f, -0.4f };
s32 lbl_1_data_314[2] = { -1, -1 };

void fn_1_4C88(s16 mode, s16 frameNo);
void fn_1_4D70(s16 mode, s16 frameNo);
void fn_1_4D74(s16 mode, s16 frameNo);
void fn_1_4DB4(s16 mode, s16 frameNo);
void fn_1_4DB8(s16 mode, s16 frameNo);
void fn_1_4DF8(s16 mode, s16 frameNo);
void fn_1_4DFC(s16 mode, s16 frameNo);
void fn_1_4E00(s16 mode, s16 frameNo);
void fn_1_4E30(s16 mode, s16 frameNo);

MGSEQ_PARAM lbl_1_data_31C = { 0, 0, fn_1_4C88, fn_1_4D70, fn_1_4D74, fn_1_4DB4, fn_1_4DB8, fn_1_4DF8, fn_1_4DFC, fn_1_4E00, fn_1_4E30 };

char *lbl_1_data_404[8] = {
    "rollbar_hitmodel-point1",
    "rollbar_hitmodel-point2",
    "rollbar_hitmodel-point3",
    "rollbar_hitmodel-point4",
    "rollbar_hitmodel-point5",
    "rollbar_hitmodel-point6",
    "rollbar_hitmodel-point7",
    "rollbar_hitmodel-point8",
};

HuVecF lbl_1_data_424[2] = {
    { 780.0f, -120.0f, -350.0f },
    { -780.0f, -120.0f, -350.0f },
};

/* .bss */
s32 lbl_1_bss_0;
s32 lbl_1_bss_4;
OMOBJ *lbl_1_bss_8;
s32 lbl_1_bss_C;
s32 lbl_1_bss_10;
M778_SOUND lbl_1_bss_14[3];
s32 lbl_1_bss_F8;
s32 lbl_1_bss_FC;
OMOBJ *lbl_1_bss_100;
OMOBJ *lbl_1_bss_104;
OMOBJ *lbl_1_bss_108[2];
OMOBJ *lbl_1_bss_110[8];
OMOBJ *lbl_1_bss_130;
OMOBJ *lbl_1_bss_134;
OMOBJMAN *lbl_1_bss_138;
s32 lbl_1_bss_13C;
s32 lbl_1_bss_140;

void fn_1_36C(OMOBJ *obj);
void fn_1_954(OMOBJ *obj);
void fn_1_2BEC(OMOBJ *obj);

static inline float fn_1_Bezier(float a, float b, float c, float t)
{
    return c * (t * t) + (a * ((1.0f - t) * (1.0f - t)) + b * (2.0f * t * (1.0f - t)));
}

void fn_1_0(s32 no)
{
    CZoom = lbl_1_data_288[no].zoom;
    Center.x = lbl_1_data_288[no].center.x;
    Center.y = lbl_1_data_288[no].center.y;
    Center.z = lbl_1_data_288[no].center.z;
    CRot.x = lbl_1_data_288[no].rot.x;
    CRot.y = lbl_1_data_288[no].rot.y;
    CRot.z = lbl_1_data_288[no].rot.z;
}

void fn_1_E4(OMOBJ *obj)
{
    s32 i;
    M778_PLAYER *work;
    s32 seNo;
    float posX;

    for (i = 0; i < 3; i++) {
        s32 seTbl[3] = { 0x785, 0x786, 0x787 };
        if (lbl_1_bss_14[i].num > 8) {
            lbl_1_bss_14[i].num = 8;
        }
        if (lbl_1_bss_14[i].num > 0) {
            if (seTbl[i] != -1) {
                seNo = HuAudFXPlay(seTbl[i]);
                lbl_1_bss_14[i].seNo = seNo;
                HuAudFXPanning(seNo, M778_PAN(lbl_1_bss_14[i].x[lbl_1_bss_14[i].num - 1]));
                HuAudFXPitchSet(lbl_1_bss_14[1].seNo, lbl_1_bss_14[1].pitch);
            }
            lbl_1_bss_14[i].num--;
        }
    }
    for (i = 0; i < 8; i++) {
        HuVecF pos;
        work = lbl_1_bss_110[i]->data;
        Hu3DModelPosGet(work->mdlId, &pos);
        posX = pos.x;
        CharModelVoicePanSet(work->charNo, M778_PAN(posX));
    }
}

void fn_1_35C(OMOBJ *obj)
{
    obj->objFunc = fn_1_36C;
}

void fn_1_36C(OMOBJ *obj)
{
    M778_BAR *bar;
    M778_PLAYER *player;
    s32 i;
    s32 j;
    float dMag;
    float vMag;
    float dot;
    float radius;
    float t;
    M778_PLAYER *list[8];
    HuVecF v[8];
    HuVecF d[8];

    bar = lbl_1_bss_100->data;
    lbl_1_bss_FC = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    for (i = 0; i < 8; i++) {
        player = lbl_1_bss_110[i]->data;
        for (j = 0; j < 8u; j++) {
            if (player->order == j) {
                list[j] = lbl_1_bss_110[i]->data;
                break;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        PSVECSubtract(&list[i]->unk70, &bar->prevPoint[i], &d[i]);
        PSVECSubtract(&list[i]->vel, &bar->vel[i], &v[i]);
        dMag = PSVECSquareMag(&d[i]);
        vMag = PSVECSquareMag(&v[i]);
        dot = PSVECDotProduct(&d[i], &v[i]);
        radius = 7225.0f;
        t = (-dot - sqrt(dot * dot - vMag * (dMag - radius))) / vMag;
        if (0.0 <= t && t < 1.0 / 60.0) {
            list[i]->hit = TRUE;
        }
        else {
            list[i]->hit = FALSE;
        }
    }
    if (lbl_1_bss_10 && lbl_1_bss_FC == MGSEQ_MODE_MAIN && lbl_1_bss_140 == 6) {
        for (i = 0; i < 7; i++) {
            if (!list[i]->out) {
                lbl_1_bss_13C = list[i]->grpNo;
                break;
            }
        }
        for (j = i + 1; j < 8; j++) {
            if (!list[j]->out) {
                if (lbl_1_bss_13C != list[j]->grpNo) {
                    lbl_1_bss_13C = -1;
                }
                break;
            }
        }
    }
    if (lbl_1_bss_FC == MGSEQ_MODE_MAIN && lbl_1_bss_140 == 7) {
        for (i = 0; i < 8; i++) {
            if (!list[i]->out) {
                lbl_1_bss_13C = list[i]->grpNo;
                break;
            }
        }
    }
    if (lbl_1_bss_FC == MGSEQ_MODE_MAIN && lbl_1_bss_140 == 8) {
        lbl_1_bss_13C = -1;
    }
    if (lbl_1_bss_FC == MGSEQ_MODE_MAIN && bar->moving == FALSE) {
        MgSeqModeNext();
        obj->objFunc = fn_1_954;
    }
}

void fn_1_954(OMOBJ *obj)
{
    M778_BAR *bar;
    s32 i;
    s32 j;
    s32 k;
    s32 playerNo;
    s32 playerNo2;
    M778_PLAYER *list[8];

    bar = lbl_1_bss_100->data;
    lbl_1_bss_FC = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8u; j++) {
            if (j == ((M778_PLAYER *)lbl_1_bss_110[i]->data)->order) {
                list[j] = lbl_1_bss_110[i]->data;
            }
        }
    }
    if (lbl_1_bss_FC == MGSEQ_MODE_PREWIN) {
        if (lbl_1_bss_0 == 0) {
            WipeCreate(2, 0, 60);
        }
        else if (lbl_1_bss_0 == 60) {
            for (i = 0; i < 8; i++) {
                Hu3DMotionSet(list[i]->mdlId, list[i]->motId[0]);
                list[i]->rot.y = 0.0f;
                Hu3DModelRotSetV(list[i]->mdlId, &list[i]->rot);
                lbl_1_bss_110[i]->objFunc = fn_1_2BEC;
            }
            if (lbl_1_bss_140 < 8) {
                if (lbl_1_bss_10) {
                    for (i = 0, j = 0, k = 0; i < 8; i++) {
                        if (lbl_1_bss_13C == list[i]->grpNo) {
                            lbl_1_data_314[j] = list[i]->charNo;
                            Hu3DModelPosSetV(list[i]->mdlId, &lbl_1_data_C0[j]);
                            playerNo = list[i]->no;
                            if (!_CheckFlag(0x10010)) {
                                M778GwPlayer[playerNo].unk32 = 10;
                            }
                            j++;
                        }
                        else {
                            Hu3DModelPosSetV(list[i]->mdlId, &lbl_1_data_60[k + 1]);
                            k++;
                        }
                    }
                }
                else {
                    for (i = 0, j = 0; i < 8; i++) {
                        if (!list[i]->out) {
                            lbl_1_data_314[0] = list[i]->charNo;
                            lbl_1_data_314[1] = -1;
                            Hu3DModelPosSet(list[i]->mdlId, 0.0f, 0.0f, 0.0f);
                            playerNo2 = list[i]->no;
                            if (!_CheckFlag(0x10010)) {
                                M778GwPlayer[playerNo2].unk32 = 10;
                            }
                        }
                        else {
                            lbl_1_data_60[j].x += 75.0;
                            Hu3DModelPosSetV(list[i]->mdlId, &lbl_1_data_60[j]);
                            j++;
                        }
                    }
                }
            }
            else {
                lbl_1_data_314[0] = lbl_1_data_314[1] = -1;
                for (i = 0; i < 8; i++) {
                    Hu3DModelPosSetV(list[i]->mdlId, &lbl_1_data_60[i]);
                }
            }
            CZoom = lbl_1_data_288[2].zoom;
            Center.x = lbl_1_data_288[2].center.x;
            Center.y = lbl_1_data_288[2].center.y;
            Center.z = lbl_1_data_288[2].center.z;
            CRot.x = lbl_1_data_288[2].rot.x;
            CRot.y = lbl_1_data_288[2].rot.y;
            CRot.z = lbl_1_data_288[2].rot.z;
        }
        else if (lbl_1_bss_0 == 120) {
            WipeCreate(1, 5, 60);
        }
        else if (lbl_1_bss_0 == 180) {
            if (lbl_1_bss_140 == 8) {
                MgSeqWinSet(-1, -1, -1, -1);
            }
            else {
                MgSeqWinSet(lbl_1_data_314[0], lbl_1_data_314[1], -1, -1);
            }
            MgSeqModeNext();
        }
    }
    if (lbl_1_bss_FC == MGSEQ_MODE_WINNER && lbl_1_bss_0 == 0) {
        if (lbl_1_bss_140 == 8) {
            for (i = 0; i < 8; i++) {
                CharMotionShiftSet(list[i]->charNo, list[i]->motId[8], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
            }
        }
        else if (lbl_1_bss_10) {
            for (i = 0; i < 8; i++) {
                if (lbl_1_bss_13C == list[i]->grpNo) {
                    CharMotionShiftSet(list[i]->charNo, list[i]->motId[7], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
                }
                else {
                    CharMotionShiftSet(list[i]->charNo, list[i]->motId[8], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
                }
            }
        }
        else {
            for (i = 0; i < 8; i++) {
                if (!list[i]->out) {
                    CharMotionShiftSet(list[i]->charNo, list[i]->motId[7], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
                }
                else {
                    CharMotionShiftSet(list[i]->charNo, list[i]->motId[8], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
                }
            }
        }
    }
}

void fn_1_1584(OMOBJ *obj);

void fn_1_1134(OMOBJ *obj)
{
    M778_PLAYER *work;
    s32 i;
    M778_PLAYER *other;

    work = obj->data;
    work->out = FALSE;
    work->hit = FALSE;
    work->arrived = FALSE;
    work->mdlId = CharModelCreate(work->charNo, 8);
    CharEffectLayerSet(7);
    for (i = 0; i < 9; i++) {
        work->motId[i] = CharMotionCreate(work->charNo, lbl_1_data_D8[work->charNo][i]);
    }
    CharMotionSet(work->charNo, work->motId[0]);
    work->motNo = work->motId[0];
    for (i = 0; i < 8; i++) {
        other = lbl_1_bss_110[i]->data;
        if (work->no != other->no && work->padNo == other->padNo) {
            work->partnerNo = other->no;
            other->partnerNo = work->no;
            if (work->no < other->no) {
                work->btn = 0x4000;
                other->btn = 0x2000;
            }
            else {
                work->btn = 0x2000;
                other->btn = 0x4000;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (work->grpNo == i) {
            if (work->no < work->partnerNo) {
                work->order = work->grpNo * 2;
            }
            else {
                work->order = work->grpNo * 2 + 1;
            }
            Hu3DModelPosSetV(work->mdlId, &lbl_1_data_0[work->order]);
            break;
        }
    }
    Hu3DModelPosGet(work->mdlId, &work->pos);
    work->unk4C = work->pos;
    work->unk4C.y += 75.0;
    Hu3DModelLayerSet(work->mdlId, 0);
    Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelShadowSet(work->mdlId);
    work->dir.x = work->dir.y = work->dir.z = 0.0f;
    work->rot.x = work->rot.y = work->rot.z = 0.0f;
    work->jumpState = 0;
    if (work->com) {
        switch (work->comDif) {
            case 0:
                work->comParam[0] = 148.0f;
                work->comParam[1] = 10.0f;
                work->comParam[2] = 0.0f;
                work->comParam[3] = -1.0f;
                work->comParam[4] = 6.0f;
                work->comParam[5] = 1.0f;
                break;
            case 1:
                work->comParam[0] = 142.5f;
                work->comParam[1] = 20.0f;
                work->comParam[2] = 0.0f;
                work->comParam[3] = -1.0f;
                work->comParam[4] = 5.0f;
                work->comParam[5] = 1.0f;
                break;
            case 2:
                work->comParam[0] = 135.0f;
                work->comParam[1] = 15.0f;
                work->comParam[2] = 0.0f;
                work->comParam[3] = -1.0f;
                work->comParam[4] = 4.0f;
                work->comParam[5] = 1.0f;
                break;
            case 3:
                work->comParam[0] = 107.0f;
                work->comParam[1] = 16.0f;
                work->comParam[2] = 0.0f;
                work->comParam[3] = -1.0f;
                work->comParam[4] = 6.0f;
                work->comParam[5] = 0.0f;
                break;
        }
    }
    obj->objFunc = fn_1_1584;
}

void fn_1_226C(OMOBJ *obj, HuVecF *pos, HuVecF *vel);
void fn_1_26C4(OMOBJ *obj);

void fn_1_1584(OMOBJ *obj)
{
    M778_PLAYER *work;
    M778_BAR *bar;
    s16 delay;
    float speed;
    float maxTime;
    void *stage;
    HuVecF pos;
    HuVecF vel;

    work = obj->data;
    bar = lbl_1_bss_100->data;
    stage = lbl_1_bss_104->data;
    delay = 60;
    speed = 10.0f;
    lbl_1_bss_FC = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    HuPadBtnDown[work->padNo] &= ~work->btn;
    HuPadBtn[work->padNo] &= ~work->btn;
    if (lbl_1_bss_FC == MGSEQ_MODE_FADEIN) {
        if (lbl_1_bss_0 == 0) {
            work->pos.z -= 800.0;
            Hu3DModelPosSetV(work->mdlId, &work->pos);
            Hu3DModelRotSetV(work->mdlId, &work->rot);
            if (work->motNo != work->motId[0]) {
                CharMotionSet(work->charNo, work->motId[0]);
                work->motNo = work->motId[0];
            }
        }
        else if (delay == lbl_1_bss_0) {
            if (work->motNo != work->motId[3]) {
                CharMotionShiftSet(work->charNo, work->motId[3], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
                work->motNo = work->motId[3];
            }
            omCameraViewMove(&lbl_1_data_288[1], 82, 2);
        }
        else if (delay < lbl_1_bss_0 && !work->arrived) {
            if (work->pos.z > lbl_1_data_0[work->order].z) {
                work->pos.z = lbl_1_data_0[work->order].z;
                if (work->motNo != work->motId[0]) {
                    CharMotionShiftSet(work->charNo, work->motId[0], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
                    work->motNo = work->motId[0];
                }
                work->arrived = TRUE;
                if (work->order == 7) {
                    lbl_1_bss_4 = TRUE;
                }
            }
            work->pos.z += speed;
            Hu3DModelPosSetV(work->mdlId, &work->pos);
        }
        if (work->arrived) {
            work->unk58 = work->pos;
            pos = work->unk58;
            work->unk64 = work->vel;
            vel = work->unk64;
            work->unk70 = work->unk58;
            work->unk70.y += 75.0;
            if (90.0 <= bar->angle[work->order] && bar->angle[work->order] < 170.0) {
                HuPadBtnDown[work->padNo] |= work->btn;
            }
            if (work->timer < 10.0) {
                HuPadBtn[work->padNo] |= work->btn;
            }
            fn_1_226C(obj, &pos, &vel);
            pos.y += vel.y;
            if (pos.y < 0.0) {
                pos.y = 0.0f;
            }
            Hu3DModelPosSetV(work->mdlId, &pos);
            work->pos = pos;
            work->vel = vel;
            work->unk4C = work->pos;
            work->unk4C.y += 75.0;
        }
    }
    if (work->motNo == work->motId[1] || work->motNo == work->motId[2]) {
        maxTime = Hu3DMotionMaxTimeGet(work->mdlId);
        if (Hu3DData[work->mdlId].motWork.speed + Hu3DMotionTimeGet(work->mdlId) >= maxTime) {
            Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_PAUSE);
        }
    }
    if (lbl_1_bss_FC == MGSEQ_MODE_START) {
        obj->objFunc = fn_1_26C4;
    }
}

void fn_1_206C(OMOBJ *obj);

void fn_1_1B28(OMOBJ *obj)
{
    M778_BAR *bar;
    M778_PLAYER *work;
    float t;

    bar = lbl_1_bss_100->data;
    work = obj->data;
    lbl_1_bss_FC = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    if (0.0 == work->bezierT) {
        work->bezier[0].x = work->bezier[1].x = work->bezier[2].x = lbl_1_data_60[work->order].x;
        work->bezier[0].y = work->pos.y;
        work->bezier[1].y = 850.0f;
        work->bezier[2].y = 0.0f;
        work->bezier[0].z = work->pos.z;
        work->bezier[1].z = 600.0f;
        work->bezier[2].z = 1200.0f;
        work->rotSpeed = 2.0 + 6.0 * (1.0 - (bar->frame - 20.0) / 100.0);
    }
    t = work->bezierT / work->bezierMax;
    work->pos.x = fn_1_Bezier(work->bezier[0].x, work->bezier[1].x, work->bezier[2].x, t);
    work->pos.y = fn_1_Bezier(work->bezier[0].y, work->bezier[1].y, work->bezier[2].y, t);
    work->pos.z = fn_1_Bezier(work->bezier[0].z, work->bezier[1].z, work->bezier[2].z, t);
    work->bezierT += 1.0f;
    work->rot.x += 2.0;
    work->rot.y += work->rotSpeed;
    work->rot.z -= 2.0;
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    Hu3DModelRotSetV(work->mdlId, &work->rot);
    CharModelCryCreate(work->charNo, 1.0f, 1.0f);
    if (work->bezierT >= work->bezierMax) {
        work->pos.x = lbl_1_data_60[work->order].x;
        work->pos.y = lbl_1_data_60[work->order].y;
        work->pos.z = 1200.0 + lbl_1_data_60[work->order].z;
        work->rot.x = work->rot.z = 0.0f;
        work->rot.y = 180.0f;
        Hu3DModelPosSetV(work->mdlId, &work->pos);
        Hu3DModelRotSetV(work->mdlId, &work->rot);
        obj->objFunc = fn_1_206C;
    }
}

void fn_1_21EC(OMOBJ *obj);

void fn_1_206C(OMOBJ *obj)
{
    M778_PLAYER *work;
    HuVecF target;

    work = obj->data;
    lbl_1_bss_FC = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    if (work->motNo != work->motId[5]) {
        CharMotionSet(work->charNo, work->motId[5]);
        work->motNo = work->motId[5];
    }
    target = lbl_1_data_60[work->order];
    PSVECSubtract(&target, &work->pos, &work->dir);
    PSVECNormalize(&work->dir, &work->dir);
    work->pos.x += 4.0 * work->dir.x;
    work->pos.y += 4.0 * work->dir.y;
    work->pos.z += 4.0 * work->dir.z;
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    if (work->pos.z - lbl_1_data_60[work->order].z < 10.0) {
        obj->objFunc = fn_1_21EC;
    }
}

void fn_1_21EC(OMOBJ *obj)
{
    M778_PLAYER *work;

    work = obj->data;
    if (work->motNo != work->motId[6]) {
        CharMotionShiftSet(work->charNo, work->motId[6], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        work->motNo = work->motId[6];
    }
}

void fn_1_226C(OMOBJ *obj, HuVecF *pos, HuVecF *vel)
{
    M778_PLAYER *work;

    work = obj->data;
    if (work->jumpState == 0) {
        if (work->motNo != work->motId[0]) {
            CharMotionShiftSet(work->charNo, work->motId[0], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
            work->motNo = work->motId[0];
        }
        if (work->btn & HuPadBtnDown[work->padNo]) {
            work->jumpState = 2;
            work->timer = 1.0f;
        }
        else {
            vel->x = 0.0f;
            vel->y = 0.0f;
            vel->z = 0.0f;
            work->timer = 0.0f;
        }
    }
    else if (work->jumpState == 2) {
        if (work->motNo != work->motId[1]) {
            CharMotionShiftSet(work->charNo, work->motId[1], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
            work->motNo = work->motId[1];
        }
        if (!(work->btn & HuPadBtn[work->padNo]) || work->timer >= 10.0) {
            work->jumpState = 3;
        }
        else {
            vel->x = 0.0f;
            vel->y = 20.0f;
            vel->z = 0.0f;
            work->timer += 1.0f;
        }
    }
    else if (work->jumpState == 3) {
        if (work->motNo != work->motId[1]) {
            CharMotionShiftSet(work->charNo, work->motId[1], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
            work->motNo = work->motId[1];
        }
        if (pos->y + 3.0f * vel->y < 0.0f) {
            work->timer = 0.0f;
            work->jumpState = 4;
        }
        else {
            vel->x = 0.0f;
            vel->y -= 3.0f;
            vel->z = 0.0f;
            work->timer += 1.0f;
        }
    }
    else if (work->jumpState == 4) {
        if (work->motNo != work->motId[2]) {
            CharMotionShiftSet(work->charNo, work->motId[2], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
            work->motNo = work->motId[2];
        }
        if (work->timer >= 1.0 && (work->btn & HuPadBtnDown[work->padNo])) {
            work->jumpState = 2;
            work->timer = 1.0f;
        }
        else if (work->timer >= 8.0) {
            work->jumpState = 0;
            work->timer = 0.0f;
        }
        else {
            vel->x = 0.0f;
            vel->y -= 3.0f;
            vel->z = 0.0f;
            work->timer += 1.0f;
        }
    }
}

void fn_1_1B28(OMOBJ *obj);

void fn_1_26C4(OMOBJ *obj)
{
    M778_PLAYER *work;
    M778_BAR *bar;
    float maxTime;
    HuVecF pos;
    HuVecF vel;

    work = obj->data;
    bar = lbl_1_bss_100->data;
    lbl_1_bss_FC = MgSeqModeGet();
    work->unk58 = work->pos;
    pos = work->unk58;
    work->unk64 = work->vel;
    vel = work->unk64;
    work->unk70 = work->unk58;
    work->unk70.y += 75.0;
    if (work->com) {
        if (work->unkE8 <= bar->angle[work->order] && bar->angle[work->order] < 170.0) {
            HuPadBtnDown[work->padNo] |= work->btn;
        }
        else {
            HuPadBtnDown[work->padNo] &= ~work->btn;
        }
        if (work->timer < work->unkEC) {
            HuPadBtn[work->padNo] |= work->btn;
        }
        else {
            HuPadBtn[work->padNo] &= ~work->btn;
        }
    }
    if (lbl_1_bss_FC != MGSEQ_MODE_MAIN) {
        HuPadBtnDown[work->padNo] &= ~work->btn;
        HuPadBtn[work->padNo] &= ~work->btn;
    }
    fn_1_226C(obj, &pos, &vel);
    pos.y += vel.y;
    if (pos.y < 0.0) {
        pos.y = 0.0f;
    }
    Hu3DModelPosSetV(work->mdlId, &pos);
    work->pos = pos;
    work->vel = vel;
    work->unk4C = work->pos;
    work->unk4C.y += 75.0;
    if (work->hit) {
        work->jumpState = 10;
    }
    if (work->jumpState == 10) {
        if (lbl_1_bss_14[2].num < 8) {
            lbl_1_bss_14[2].x[lbl_1_bss_14[2].num] = work->pos.x;
            lbl_1_bss_14[2].z[lbl_1_bss_14[2].num] = work->pos.z;
            lbl_1_bss_14[2].num++;
        }
        lbl_1_bss_140++;
        work->out = TRUE;
        work->bezierT = 0.0f;
        work->bezierMax = 50.0 + 10.0 * (bar->frame - 20.0) / 100.0;
        if (work->motNo != work->motId[4]) {
            CharMotionShiftSet(work->charNo, work->motId[4], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
            work->motNo = work->motId[4];
        }
        obj->objFunc = fn_1_1B28;
    }
    if (work->motNo == work->motId[1] || work->motNo == work->motId[2]) {
        maxTime = Hu3DMotionMaxTimeGet(work->mdlId);
        if (Hu3DData[work->mdlId].motWork.speed + Hu3DMotionTimeGet(work->mdlId) >= maxTime) {
            Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_PAUSE);
        }
    }
}

void fn_1_2BEC(OMOBJ *obj)
{
    M778_PLAYER *work;
    float maxTime;

    work = obj->data;
    if (work->motNo == work->motId[7] || work->motNo != work->motId[8]) {
        maxTime = Hu3DMotionMaxTimeGet(work->mdlId);
        if (Hu3DData[work->mdlId].motWork.speed + Hu3DMotionTimeGet(work->mdlId) >= maxTime) {
            Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_PAUSE);
        }
    }
}

void fn_1_2E38(OMOBJ *obj);

void fn_1_2CA8(OMOBJ *obj)
{
    M778_ARM *work;

    work = obj->data;
    work->mdlId = Hu3DModelCreateData(0x9C0005);
    work->motId[0] = Hu3DJointMotionData(work->mdlId, 0x9C0006);
    work->motId[1] = Hu3DJointMotionData(work->mdlId, 0x9C0007);
    work->motId[2] = Hu3DJointMotionData(work->mdlId, 0x9C0008);
    if (obj->work[0] == 0) {
        Hu3DModelPosSetV(work->mdlId, &lbl_1_data_424[0]);
    }
    else {
        Hu3DModelPosSetV(work->mdlId, &lbl_1_data_424[1]);
    }
    Hu3DModelLayerSet(work->mdlId, 4);
    Hu3DModelShadowSet(work->mdlId);
    Hu3DMotionSet(work->mdlId, work->motId[2]);
    if (Hu3DData[work->mdlId].pos.x < 0.0f) {
        Hu3DMotionTimeSet(work->mdlId, 30.0f);
    }
    Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_PAUSE);
    work->state = 0;
    work->timer = 120;
    obj->objFunc = fn_1_2E38;
}

void fn_1_2E38(OMOBJ *obj)
{
    M778_ARM *work;
    M778_ARM *other;
    s32 side;
    s32 motNo;

    work = obj->data;
    lbl_1_bss_FC = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    if (lbl_1_bss_FC == MGSEQ_MODE_START) {
        work->timer = 120;
    }
    if (lbl_1_bss_FC == MGSEQ_MODE_FADEIN || lbl_1_bss_FC == MGSEQ_MODE_MAIN) {
        if (((M778_BAR *)lbl_1_bss_100->data)->moving) {
            Hu3DModelAttrReset(work->mdlId, HU3D_MOTATTR_PAUSE);
            work->state = 1;
        }
        else {
            Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_PAUSE);
            work->state = 0;
            work->timer = 120;
            Hu3DMotionSpeedSet(work->mdlId, 120.0 / work->timer);
        }
        if (Hu3DData[work->mdlId].pos.x > 0.0f) {
            if (Hu3DData[work->mdlId].motWork.speed + Hu3DMotionTimeGet(work->mdlId) >= Hu3DMotionMaxTimeGet(work->mdlId)) {
                other = lbl_1_bss_108[1]->data;
                work->timer -= (work->timer <= 20.0) ? 0.0 : 4.0;
                Hu3DMotionSpeedSet(work->mdlId, 120.0 / work->timer);
                Hu3DMotionSpeedSet(other->mdlId, 120.0 / work->timer);
            }
        }
    }
    else if (lbl_1_bss_FC == MGSEQ_MODE_PREWIN) {
        if (lbl_1_bss_0 == 60) {
            Hu3DMotionSet(work->mdlId, work->motId[0]);
            if (lbl_1_bss_140 == 8) {
                if (Hu3DData[work->mdlId].pos.x > 0.0f) {
                    side = 0;
                }
                else {
                    side = 1;
                }
                Hu3DModelPosSetV(work->mdlId, &lbl_1_data_C0[side]);
            }
            else if (Hu3DData[work->mdlId].pos.x > 0.0f) {
                Hu3DModelPosSet(work->mdlId, (lbl_1_data_0[0].x + lbl_1_data_0[1].x) / 2.0, lbl_1_data_0[1].y, lbl_1_data_0[1].z);
            }
            else {
                Hu3DModelPosSet(work->mdlId, (lbl_1_data_0[6].x + lbl_1_data_0[7].x) / 2.0, lbl_1_data_0[6].y, lbl_1_data_0[6].z);
            }
        }
    }
    else if (lbl_1_bss_FC == MGSEQ_MODE_WINNER) {
        if (lbl_1_bss_0 == 0) {
            Hu3DMotionShiftSet(work->mdlId, work->motId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        }
        if (Hu3DData[work->mdlId].motWork.speed + Hu3DMotionTimeGet(work->mdlId) >= Hu3DMotionMaxTimeGet(work->mdlId)) {
            if (rand8() > 127) {
                motNo = 1;
            }
            else {
                motNo = 0;
            }
            Hu3DMotionShiftSet(work->mdlId, work->motId[motNo], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        }
        Hu3DModelAttrReset(work->mdlId, HU3D_MOTATTR_PAUSE);
    }
}
