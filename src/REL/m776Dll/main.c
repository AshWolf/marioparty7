#define omVibrate omVibrate_s16
#include "REL/nomath.h"
#include "dolphin.h"
#include "string.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/animdata.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "game/gamemes.h"
#include "game/esprite.h"
#include "game/hsfex.h"
#include "game/wipe.h"
#include "game/flag.h"
#include "game/window.h"
#include "game/process.h"
#include "game/printfunc.h"

#undef omVibrate
void omVibrate(s32 playerNo, s16 duration, s16 off, s16 on);

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

typedef struct M776_SND_s {
    s32 num; // 0x0
    float vol[3]; // 0x4
    s32 seId[3]; // 0x10
    s32 seNo; // 0x1C
} M776_SND; // size 0x20

void ObjectSetup(void);
void fn_1_20AC(s16 mode, s16 frameNo);
void fn_1_20B0(s16 mode, s16 frameNo);
void fn_1_20B4(s16 mode, s16 frameNo);
void fn_1_20B8(s16 mode, s16 frameNo);
void fn_1_20BC(s16 mode, s16 frameNo);
void fn_1_20C0(s16 mode, s16 frameNo);
void fn_1_20C4(s16 mode, s16 frameNo);
void fn_1_2130(s32 no, s32 seId, float vol);
void fn_1_20F4(s32 no, s32 seId);
void fn_1_21CC(s32 no);
void fn_1_ABA4(s32 a, float b, float c, s32 d);
void fn_1_ABE4(void);
void fn_1_9CF4(void);
void fn_1_AB84(void);
void fn_1_A830(s16 mode, s16 frameNo);
void fn_1_A908(s16 mode, s16 frameNo);

typedef struct M776_HIST_s {
    s32 x; // 0x0
    s32 y; // 0x4
    s32 ofsX; // 0x8
    s32 ofsY; // 0xC
    s32 type; // 0x10
    s32 val; // 0x14
    s32 time; // 0x18
    float scale; // 0x1C
    s32 count; // 0x20
} M776_HIST; // size 0x24

typedef struct M776_SCORE_s {
    s32 type; // 0x0
    s32 val; // 0x4
    s32 time; // 0x8
    float x; // 0xC
    float y; // 0x10
    float scale; // 0x14
} M776_SCORE; // size 0x18

typedef struct M776_WORK7FE4_s {
    s32 no; // 0x0
    s32 playerNo; // 0x4
    s32 charNo; // 0x8
    s32 padNo; // 0xC
    s32 comDif; // 0x10
    s32 unk14; // 0x14
    s32 unk18; // 0x18
    s32 unk1C; // 0x1C
    s32 unk20; // 0x20
    s32 unk24; // 0x24
    s32 unk28; // 0x28
    s32 unk2C; // 0x2C
    s32 unk30; // 0x30
    s32 unk34; // 0x34
    s32 unk38; // 0x38
    s32 unk3C; // 0x3C
    s32 unk40; // 0x40
    s32 unk44; // 0x44
    M776_SCORE score[16]; // 0x48
    s32 unk1C8; // 0x1C8
    s32 unk1CC; // 0x1CC
    u8 unk1D0[4];
    M776_HIST hist[32]; // 0x1D4
    s32 histHead; // 0x654
    s32 histTail; // 0x658
    s32 unk65C; // 0x65C
    float unk660; // 0x660
    s32 unk664; // 0x664
    s32 unk668; // 0x668
} M776_WORK7FE4; // size 0x66C

typedef struct M776_LOTENT_s {
    s32 type; // 0x0
    float unk4; // 0x4
    s32 weight; // 0x8
} M776_LOTENT; // size 0xC

typedef struct M776_ENT_s {
    s32 no; // 0x0
    float x; // 0x4
    float z; // 0x8
    float a; // 0xC
    float b; // 0x10
    float unk14; // 0x14
    float unk18; // 0x18
    s32 active; // 0x1C
    s32 unk20; // 0x20
    s32 unk24; // 0x24
    s32 unk28; // 0x28
    s32 unk2C; // 0x2C
    u8 unk30; // 0x30
    u8 unk31; // 0x31
    u8 unk32; // 0x32
    u8 unk33; // 0x33
    struct M776_ENT_s *link[10]; // 0x34
    s32 unk5C; // 0x5C
    struct M776_ENT_s *link2[10]; // 0x60
    s32 unk88; // 0x88
    s32 unk8C; // 0x8C
    float unk90; // 0x90
    s32 unk94; // 0x94
    s32 unk98; // 0x98
    u8 unk9C; // 0x9C
    u8 unk9D; // 0x9D
    u8 unk9E; // 0x9E
    u8 unk9F; // 0x9F
    s32 unkA0; // 0xA0
    s32 unkA4; // 0xA4
    s32 unkA8; // 0xA8
    float unkAC; // 0xAC
} M776_ENT; // size 0xB0

typedef struct M776_QUEUE_s {
    float r; // 0x0
    s32 active; // 0x4
    s32 unk8; // 0x8
    s32 unkC; // 0xC
} M776_QUEUE; // size 0x10

typedef struct M776_LEVELEV_s {
    s32 type; // 0x0
    float f4; // 0x4
    s32 i8; // 0x8
    s32 iC; // 0xC
    float f10; // 0x10
} M776_LEVELEV; // size 0x14

typedef struct M776_LEVEL_s {
    s32 unk0; // 0x0
    float scale; // 0x4
    float unk8; // 0x8
    float unkC; // 0xC
    float unk10; // 0x10
    float unk14; // 0x14
    float unk18; // 0x18
    float unk1C; // 0x1C
    s32 unk20; // 0x20
    s32 unk24; // 0x24
    M776_LOTENT lot[12]; // 0x28
    M776_LEVELEV ev[8]; // 0xB8
} M776_LEVEL; // size 0x158

typedef struct M776_WORK99BC_s {
    M776_ENT ent[256]; // 0x0
    M776_ENT *cur; // 0xB000
    M776_QUEUE queue[32]; // 0xB004
    s16 head; // 0xB204
    s16 tail; // 0xB206
    float unkB208; // 0xB208
    float unkB20C; // 0xB20C
    s32 unkB210; // 0xB210
    s32 unkB214; // 0xB214
    s32 unkB218; // 0xB218
    float baseA; // 0xB21C
    float baseB; // 0xB220
    float unkB224; // 0xB224
    float unkB228; // 0xB228
    float unkB22C; // 0xB22C
    float unkB230; // 0xB230
    float unkB234; // 0xB234
    float rotCos; // 0xB238
    float rotSin; // 0xB23C
    s32 unkB240; // 0xB240
    s32 unkB244; // 0xB244
    s32 unkB248; // 0xB248
    float unkB24C; // 0xB24C
    float unkB250; // 0xB250
    float unkB254; // 0xB254
    float unkB258; // 0xB258
    M776_LOTENT lot[12]; // 0xB25C
    s32 unkB2EC; // 0xB2EC
    s32 unkB2F0; // 0xB2F0
    s32 unkB2F4; // 0xB2F4
    float unkB2F8; // 0xB2F8
    u8 unkB2FC[4];
} M776_WORK99BC; // size 0xB300
M776_WORK99BC *fn_1_AC14(s32 no);

typedef struct M776_WORK9994_s {
    s32 num; // 0x0
    s32 num2; // 0x4
    s32 mode; // 0x8
    s32 time; // 0xC
    u8 unk10[4];
    s32 unk14; // 0x14
    float unk18; // 0x18
    float unk1C; // 0x1C
    s32 unk20; // 0x20
    s32 unk24; // 0x24
} M776_WORK9994; // size 0x28

void fn_1_904(OMOBJ *obj);
void fn_1_2240(OMOBJ *obj);
void fn_1_9354(OMOBJ *obj);
void fn_1_ACC(OMOBJ *obj);
void fn_1_41EC(HU3D_MODEL *modelP, Mtx *mtx);
void fn_1_8590(s16 layerNo);
M776_WORK9994 *fn_1_AC08(void);
M776_WORK7FE4 *fn_1_AC30(s32 no);
void fn_1_9CE4(OMOBJ *obj);
void fn_1_AE2C(s32 no);
void fn_1_AC44(s32 no, s32 *outMode, float *outF, s32 *outVal);
void fn_1_B8A8(s32 no, M776_ENT *ent);
void fn_1_BE94(s32 no);
void fn_1_11B34(s32 no);
void fn_1_11424(s32 no, s32 a, s32 b, float r, float pos, float c);
void fn_1_AB28(s32 mode);
void fn_1_FC6C(s32 a, float b, float c, s32 d);
void fn_1_B53C(s32 no);
void fn_1_BB84(s32 no);
void fn_1_10D0C(void);
void fn_1_10DEC(void);
void fn_1_112CC(void);
void fn_1_1228C(void);
void fn_1_122F0(s32 mode);

#define M776_EPS (-0.0078125f)
#define M776_RANDVAL(w) ((!(w)->unkB2EC || !(w)->unkB2F0) ? 0.0f : (w)->unkB2EC + ((w)->unkB2F0 - (w)->unkB2EC + 1) * (rand8() / 256.0f))
#define M776_CHK(w) ((w)->unkB210 >= 10 && (w)->unkB214 >= 60)

extern s32 lbl_1_data_A0;
extern MGSEQ_PARAM lbl_1_data_B8;
extern s32 lbl_1_bss_40BC;

typedef struct M776_BSS18_s {
    s32 unk0;
    u8 unk4[0x38];
} M776_BSS18;

typedef struct M776_BSS4494_s {
    s32 no; // 0x0
    s32 colNo; // 0x4
    float x; // 0x8
    float unkC; // 0xC
    float unk10; // 0x10
    float unk14; // 0x14
    float unk18; // 0x18
    float unk1C; // 0x1C
    Vec axis; // 0x20
    float unk2C; // 0x2C
} M776_BSS4494; // size 0x30

extern M776_BSS18 lbl_1_bss_18;
extern s32 lbl_1_data_A8;
extern s32 lbl_1_bss_10;
extern s32 lbl_1_bss_4054[26];

typedef struct M776_ESPRITE_s {
    s16 unk0;
    s16 animNo;
} M776_ESPRITE;

typedef struct M776_ESPANIM_s {
    u8 unk0[8];
    ANIMDATA *anim;
} M776_ESPANIM;

extern M776_ESPRITE esprite[400];
extern M776_ESPANIM espanim[400];
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);
extern M776_BSS4494 lbl_1_bss_4494[256];
extern u8 lbl_1_bss_74A4[0x5A0];
extern u8 lbl_1_bss_7A44[0x5A0];
extern const M776_LEVEL lbl_1_rodata_A1C8[100];
extern const M776_LEVEL lbl_1_rodata_12828[4];
extern const M776_LEVEL lbl_1_rodata_12D88[10];
extern s16 lbl_1_data_9C;
extern s32 lbl_1_data_B0[2];
extern MGTIMER *lbl_1_bss_4;
extern u32 lbl_1_bss_749C;
extern s32 lbl_1_bss_8;
extern OMOBJMAN *lbl_1_bss_40C0;
extern OMOBJ *lbl_1_bss_40C8;
extern u32 lbl_1_data_A4;
extern s16 lbl_1_data_98;
extern s32 lbl_1_bss_40C4;
extern s32 lbl_1_bss_0;
extern u32 lbl_1_bss_C;
extern s32 lbl_1_bss_14;
extern s16 lbl_1_data_9A;
extern s32 lbl_1_data_AC;
extern char lbl_1_data_128[];
extern OMOBJ *lbl_1_bss_40CC;
extern OMOBJ *lbl_1_bss_40D0;
extern M776_WORK7FE4 lbl_1_bss_7FE4[4];
extern M776_WORK9994 lbl_1_bss_9994;
extern M776_WORK99BC lbl_1_bss_99BC[4];
float lbl_1_bss_54[4096];
M776_SND lbl_1_bss_40D4[30];

float fn_1_0(float x)
{
    return lbl_1_bss_54[((s32)(0.5 * (0.3183098861837907 * (4096.0f * x)) - 0.5) + 0x40000000) % 4096];
}

float fn_1_84(float x)
{
    return lbl_1_bss_54[((s32)(0.5 * (0.3183098861837907 * (4096.0f * x)) - 0.5) + 0x40000000 - 0x400) % 4096];
}

float fn_1_10C(float x)
{
    return lbl_1_bss_54[((s32)(0.0027777778f * (4096.0f * x) - 0.5f) + 0x40000000) % 4096];
}

float fn_1_180(float x)
{
    return lbl_1_bss_54[((s32)(0.0027777778f * (4096.0f * x) - 0.5f) + 0x40000000 - 0x400) % 4096];
}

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

void fn_1_298(void)
{
    omPauseChk();
}

void fn_1_2B8(void)
{
    s16 i;
    s32 zoom;
    for (i = 0; i < lbl_1_data_A0; i++) {
        CenterM[i].x += 5.0 * (((HuPadBtn[0] & PAD_BUTTON_RIGHT) != 0) - ((HuPadBtn[0] & PAD_BUTTON_LEFT) != 0));
        CenterM[i].y += 10.0 * (((HuPadBtn[0] & PAD_BUTTON_UP) != 0) - ((HuPadBtn[0] & PAD_BUTTON_DOWN) != 0));
        zoom = 0;
        if ((HuPadBtn[0] & PAD_BUTTON_Y) && CZoomM[i] > 25.0f) {
            zoom = 1;
        }
        CZoomM[i] += 25.0 * (((HuPadBtn[0] & PAD_BUTTON_X) != 0) - zoom);
        CZoomM[i] = (CZoomM[i] <= 0.0f) ? 25.0f : CZoomM[i];
        CRotM[i].y += HuPadSubStkX[0] / 32.0;
        CRotM[i].x += HuPadSubStkY[0] / -32.0;
    }
}

void fn_1_634(ANIMDATA *anim, s16 bmpNo, s16 mapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, u8 mipmap, GXTexFilter minFilt, GXTexFilter magFilt, float minLod, float maxLod, float lodBias)
{
    ANIMBMP *bmp = &anim->bmp[bmpNo];
    s16 w = bmp->sizeX / 2;
    s16 h = bmp->sizeY / 2;
    GXTexObj tex;
    GXTlutObj tlut;
    switch (bmp->dataFmt & ANIM_BMP_FMTMASK) {
        case ANIM_BMP_RGBA8:
            GXInitTexObj(&tex, bmp->data, w, h, GX_TF_RGBA8, wrapS, wrapT, mipmap);
            break;
        case ANIM_BMP_RGB565:
        case ANIM_BMP_RGB5A3:
            GXInitTexObj(&tex, bmp->data, w, h, GX_TF_RGB5A3, wrapS, wrapT, mipmap);
            break;
        case ANIM_BMP_C8:
            GXInitTlutObj(&tlut, bmp->palData, GX_TL_RGB5A3, bmp->palNum);
            GXLoadTlut(&tlut, mapId);
            GXInitTexObjCI(&tex, bmp->data, w, h, GX_TF_C8, wrapS, wrapT, mipmap, mapId);
            break;
        case ANIM_BMP_C4:
            GXInitTlutObj(&tlut, bmp->palData, GX_TL_RGB5A3, bmp->palNum);
            GXLoadTlut(&tlut, mapId);
            GXInitTexObjCI(&tex, bmp->data, w, h, GX_TF_C4, wrapS, wrapT, mipmap, mapId);
            break;
        case ANIM_BMP_IA8:
            GXInitTexObj(&tex, bmp->data, w, h, GX_TF_IA8, wrapS, wrapT, mipmap);
            break;
        case ANIM_BMP_IA4:
            GXInitTexObj(&tex, bmp->data, w, h, GX_TF_IA4, wrapS, wrapT, mipmap);
            break;
        case ANIM_BMP_I8:
            GXInitTexObj(&tex, bmp->data, w, h, GX_TF_I8, wrapS, wrapT, mipmap);
            break;
        case ANIM_BMP_I4:
            GXInitTexObj(&tex, bmp->data, w, h, GX_TF_I4, wrapS, wrapT, mipmap);
            break;
        case ANIM_BMP_A8:
            GXInitTexObj(&tex, bmp->data, w, h, GX_CTF_A8, wrapS, wrapT, mipmap);
            break;
        case ANIM_BMP_CMPR:
            GXInitTexObj(&tex, bmp->data, w, h, GX_TF_CMPR, wrapS, wrapT, mipmap);
            break;
    }
    GXInitTexObjLOD(&tex, minFilt, magFilt, minLod, maxLod, lodBias, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&tex, mapId);
}

void fn_1_904(OMOBJ *obj) { }

float fn_1_908(float x, float a, float b, float c)
{
    float total = c / 2.0f + (a / 2.0f + b);
    return (x < a) ? (1.0f + x) / 2.0f * x / a / total
        : (x < a + b) ? (1.0f + a) / 2.0f * a / a / total + (x - a) / total
        : (x < c + (a + b) - 1.0f) ? 1.0f - (1.0f + (c + (a + b) - x - 1.0f)) / 2.0f * (c + (a + b) - 1.0f - x - 1.0f) / (c - 1.0f) / total
        : 1.0f;
}

void fn_1_ACC(OMOBJ *obj)
{
    float speed[11] = { 0.0f, 0.5f, 0.6f, 0.7f, 0.8f, 0.9f, 1.0f, 1.2f, 1.5f, 1.8f, 2.0f };
    s32 width[5] = { 0 };
    s32 sprNo[5] = { 14, 15, 16, 17, 19 };
    M776_WORK9994 *sys;
    M776_WORK7FE4 *player;
    M776_WORK99BC *work;
    HU3D_MODEL *modelP;
    ANIMBMP *bmp;
    s32 i;
    s32 j;
    s32 btn;
    s32 n;
    s32 numOn;
    s32 numOff;
    s32 total;
    s32 x;
    s32 y;
    s32 w;
    float t;
    float mt;
    float r;
    float scale;
    float alpha;
    float fade;
    float rise;
    sys = fn_1_AC08();
    lbl_1_data_A4++;
    lbl_1_data_A4 %= 0xF0000000;
    lbl_1_bss_40C4 = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    memset(lbl_1_bss_7A44, 0, sizeof(lbl_1_bss_7A44));
    memset(lbl_1_bss_74A4, 0, sizeof(lbl_1_bss_74A4));
    for (i = 0; i < sys->num; i++) {
        player = fn_1_AC30(i);
        work = fn_1_AC14(i);
        if (player->padNo == -1) {
            fn_1_ABA4(i, 0.0f, 0.0f, 0);
        } else if (lbl_1_bss_40C4 <= 3) {
            fn_1_ABA4(i, 0.0f, 0.0f, 0);
            player->unk18 = (HuPadBtn[player->padNo] & PAD_BUTTON_A) ? 1 : 0;
        } else {
            btn = (HuPadBtn[player->padNo] & PAD_BUTTON_A) ? 1 : 0;
            fn_1_ABA4(i, HuPadStkXf[player->padNo], -HuPadStkYf[player->padNo], btn);
        }
    }
    fn_1_ABE4();
    numOn = 0;
    numOff = 0;
    for (i = 0; i < sys->num; i++) {
        player = fn_1_AC30(i);
        work = fn_1_AC14(i);
        t = Hu3DMotionTimeGet(lbl_1_bss_40C8->mdlId[i + 15]);
        Hu3DModelScaleSet(lbl_1_bss_40C8->mdlId[i + 7], work->unkB20C * 0.0625f, work->unkB20C * 0.0625f, work->unkB20C * 0.0625f);
        Hu3DModelRotSet(lbl_1_bss_40C8->mdlId[i + 7], 0.0f, 0.0f, work->unkB234);
        modelP = &Hu3DData[lbl_1_bss_40C8->mdlId[i + 13]];
        if (sys->mode == 3 && sys->time == 1) {
            Hu3DMotionStartEndSet(lbl_1_bss_40C8->mdlId[i + 13], 201.0f, 340.0f);
            Hu3DMotionSpeedSet(lbl_1_bss_40C8->mdlId[i + 13], 1.0f);
            Hu3DModelAttrReset(lbl_1_bss_40C8->mdlId[i + 13], 0x40000002);
            Hu3DModelAttrReset(lbl_1_bss_40C8->mdlId[i + 13], 0x40000001);
        } else if (201.0f != modelP->motWork.start || Hu3DMotionEndCheck(lbl_1_bss_40C8->mdlId[i + 13])) {
            if (201.0f == modelP->motWork.start && Hu3DMotionEndCheck(lbl_1_bss_40C8->mdlId[i + 13])) {
                Hu3DMotionStartEndSet(lbl_1_bss_40C8->mdlId[i + 13], 0.0f, 20.0f);
                Hu3DMotionTimeSet(lbl_1_bss_40C8->mdlId[i + 13], 0.0f);
                Hu3DModelAttrSet(lbl_1_bss_40C8->mdlId[i + 13], 0x40000001);
                Hu3DModelAttrSet(lbl_1_bss_40C8->mdlId[i + 13], 0x40000002);
            } else if (work->unkB210 == 0) {
                Hu3DMotionTimeSet(lbl_1_bss_40C8->mdlId[i + 13], 0.0f);
                Hu3DModelAttrSet(lbl_1_bss_40C8->mdlId[i + 13], 0x40000002);
            } else {
                n = (work->unkB210 > 10) ? 10 : work->unkB210;
                Hu3DMotionStartEndSet(lbl_1_bss_40C8->mdlId[i + 13], n * 20 - 19, n * 20);
                Hu3DMotionSpeedSet(lbl_1_bss_40C8->mdlId[i + 13], speed[n]);
                Hu3DModelAttrReset(lbl_1_bss_40C8->mdlId[i + 13], 0x40000002);
                Hu3DModelAttrSet(lbl_1_bss_40C8->mdlId[i + 13], 0x40000001);
            }
        }
        if (work->unkB210 >= 8 && lbl_1_data_98 == -1
            && (sys->mode == 2 || sys->mode == 1 || sys->mode == 3 || (sys->mode == 4 && sys->time <= 60))) {
            numOn++;
            if (0.0f == t && (work->unkB214 > 2 || work->unkB210 >= 9)) {
                Hu3DModelAttrReset(lbl_1_bss_40C8->mdlId[i + 15], 0x40000002);
            } else if (t > 0.0f && 80.0f == t) {
                Hu3DMotionTimeSet(lbl_1_bss_40C8->mdlId[i + 15], 60.0f);
            }
        } else {
            if (0.0f == t || t > 80.0f) {
                numOff++;
            }
            if (0.0f == t) {
                Hu3DModelAttrSet(lbl_1_bss_40C8->mdlId[i + 15], 0x40000002);
            }
        }
        if (0.0f != work->unkB258) {
            mt = Hu3DMotionTimeGet(lbl_1_bss_40C8->mdlId[i + 9]);
            mt += 60.0f * (12.5f * work->unkB258 / 100.0f);
            mt += (mt >= 60.0f) ? -60 : ((mt < 0.0f) ? 60 : 0);
            Hu3DMotionTimeSet(lbl_1_bss_40C8->mdlId[i + 9], mt);
            work->unkB258 = 0.0f;
        }
        r = -work->unkB234;
        while (r < 0.0f || r > 60.0f) {
            r += (r < 0.0f) ? 60 : ((r > 60.0f) ? -60 : 0);
        }
        Hu3DMotionTimeSet(lbl_1_bss_40C8->mdlId[i + 11], 60.0f * (r / 60.0f));
    }
    if (numOn > 0) {
        fn_1_20F4(23, -1);
    } else if (numOff >= sys->num) {
        fn_1_21CC(23);
    }
    for (j = 0; j < 6; j++) {
        espDispOff(lbl_1_bss_4054[j + 14]);
    }
    if (sys->num == 1) {
        player = fn_1_AC30(0);
        total = 0;
        x = 0;
        y = 280;
        if ((sys->mode == 1 && sys->unk20 == 0) || sys->mode == 3) {
            s32 flag = 0;
            if (sys->mode == 3 && sys->time < 20) {
                flag = 1;
            }
            scale = flag ? 1.0f - (1.0f - sys->time / 20.0f) * (1.0f - sys->time / 20.0f) : 1.0f;
            if (sys->mode == 3) {
                alpha = scale;
            } else {
                alpha = (90 - sys->time > 10) ? 1.0f : 1.0f - (1.0f - (90 - sys->time) / 10.0f) * (1.0f - (90 - sys->time) / 10.0f);
            }
            if (sys->mode == 1) {
                fade = (sys->time < 15) ? sys->time / 15.0f : 1.0f;
            } else if (sys->mode == 3) {
                fade = (sys->time > 75) ? (90 - sys->time) / 15.0f : 1.0f;
            } else {
                fade = 1.0f;
            }
            if (sys->mode == 1) {
                rise = (sys->time < 15) ? 1.0f + sys->time / 15.0f : 2.0f;
            } else if (sys->mode == 3) {
                rise = (sys->time > 75) ? 1.0f - (90 - sys->time) / 15.0f : 0.0f;
            } else {
                rise = 0.0f;
            }
            fade = cos(M_PI * (90.0f * (1.0f - fade)) / 180.0);
            rise = 1.0 + -cos(M_PI * (90.0f * rise) / 180.0);
            if (sys->mode == 3) {
                sprNo[0] = 18;
            }
            for (j = 0; j < 5; j++) {
                bmp = espanim[esprite[lbl_1_bss_4054[sprNo[j]]].animNo].anim->bmp;
                if (j == 1 && player->unk3C + 1 < 100) {
                    continue;
                }
                if (j == 2 && player->unk3C + 1 < 10) {
                    continue;
                }
                if (j == 4 && sys->mode != 3) {
                    continue;
                }
                w = (j == 0 || j == 4) ? bmp->sizeX : bmp->sizeX / 10 - 10;
                width[j] = w;
                total += width[j];
            }
            x = 288.0f - total * 0.5f;
            for (j = 0; j < 5; j++) {
                if (j == 1 && player->unk3C + 1 < 100) {
                    continue;
                }
                if (j == 2 && player->unk3C + 1 < 10) {
                    continue;
                }
                if (j == 4 && sys->mode != 3) {
                    continue;
                }
                espDispOn(lbl_1_bss_4054[sprNo[j]]);
                espPosSet(lbl_1_bss_4054[sprNo[j]], 288.0f + (2.0f - scale) * (x + (width[j] / 2 - 288)), y + 32.0f * rise);
                espScaleSet(lbl_1_bss_4054[sprNo[j]], 2.0f - scale, fade);
                espTPLvlSet(lbl_1_bss_4054[sprNo[j]], alpha);
                x += width[j];
                if (j == 1) {
                    espBankSet(lbl_1_bss_4054[sprNo[j]], ((player->unk3C + 1) / 100) % 10);
                }
                if (j == 2) {
                    espBankSet(lbl_1_bss_4054[sprNo[j]], ((player->unk3C + 1) / 10) % 10);
                }
                if (j == 3) {
                    espBankSet(lbl_1_bss_4054[sprNo[j]], (player->unk3C + 1) % 10);
                }
            }
        }
    }
}

void fn_1_20AC(s16 mode, s16 frameNo) { }

void fn_1_20B0(s16 mode, s16 frameNo) { }

void fn_1_20B4(s16 mode, s16 frameNo) { }

void fn_1_20B8(s16 mode, s16 frameNo) { }

void fn_1_20BC(s16 mode, s16 frameNo) { }

void fn_1_20C0(s16 mode, s16 frameNo) { }

void fn_1_20C4(s16 mode, s16 frameNo)
{
    if (frameNo >= 60) {
        MgSeqModeNext();
    }
}

void fn_1_20F4(s32 no, s32 seId)
{
    fn_1_2130(no, seId, 0.0f);
}

void fn_1_2130(s32 no, s32 seId, float vol)
{
    if (lbl_1_bss_40D4[no].num < 3) {
        lbl_1_bss_40D4[no].seId[lbl_1_bss_40D4[no].num] = seId;
        lbl_1_bss_40D4[no].vol[lbl_1_bss_40D4[no].num] = vol;
        lbl_1_bss_40D4[no].num++;
    }
}

void fn_1_21CC(s32 no)
{
    if (lbl_1_bss_40D4[no].seNo != -1) {
        HuAudFXStop(lbl_1_bss_40D4[no].seNo);
    }
    lbl_1_bss_40D4[no].seNo = -1;
}

void fn_1_2240(OMOBJ *obj)
{
    M776_WORK9994 *sys;
    M776_WORK7FE4 *player;
    M776_WORK7FE4 *player2;
    s32 frame;
    s32 i;
    s32 sel;
    s32 result;
    s32 level;
    s32 winNo;
    s32 score;
    s32 choiceNum;
    s32 prev;
    s32 wait;
    s32 flag;
    s32 dpad1;
    s32 dpad2;
    float pan;
    HUWIN *win;
    char buf[64];
    frame = MgSeqFrameNoGet();
    sys = fn_1_AC08();
    lbl_1_bss_40C4 = MgSeqModeGet();
    for (i = 0; i < 30; i++) {
        s32 seTbl[30] = {
            0x763, 0x764, 0x765, 0x767, 0x768, 0x769, 0x76A, 0x76B, 0x76C, 0x76D,
            0x76E, 0x76F, 0x770, 0x773, 0x774, 0x775, 0x776, 0x777, 0x778, 0x779,
            0x77A, 0x77B, 0x77C, 0x77D, 0x77D, 0x77E, 0x77F, 0x780, 0x781, 0x782,
        };
        if ((i == 23 || i == 24) && lbl_1_bss_40D4[i].seNo != -1) {
            lbl_1_bss_40D4[i].num = 0;
        }
        if ((i == 23 || i == 24) && lbl_1_bss_40D4[i].num > 1) {
            lbl_1_bss_40D4[i].num = 1;
        }
        if (lbl_1_bss_40D4[i].num > 3) {
            lbl_1_bss_40D4[i].num = 3;
        }
        if (lbl_1_bss_40D4[i].num > 0) {
            if (seTbl[i] != -1) {
                lbl_1_bss_40D4[i].seNo = HuAudFXPlay(seTbl[i]);
                if (sys->num == 2 && lbl_1_bss_40D4[i].seId[lbl_1_bss_40D4[i].num - 1] >= 0) {
                    pan = (lbl_1_bss_40D4[i].seId[lbl_1_bss_40D4[i].num - 1] == 0) ? -0.5f : 0.5f;
                    lbl_1_bss_40D4[i].vol[lbl_1_bss_40D4[i].num - 1] = 0.5f * lbl_1_bss_40D4[i].vol[lbl_1_bss_40D4[i].num - 1] + pan;
                }
                HuAudFXPanning(lbl_1_bss_40D4[i].seNo, 0.5 + (64.0f + 21.0f * lbl_1_bss_40D4[i].vol[lbl_1_bss_40D4[i].num - 1]));
            }
            lbl_1_bss_40D4[i].num--;
        }
    }
    frame = MgSeqFrameNoGet();
    lbl_1_bss_40C4 = MgSeqModeGet();
    switch (lbl_1_bss_40C4) {
        case 0:
            break;
        case 2:
            if (!WipeCheckEnd()) {
                MgSeqModeNext();
            }
            break;
        case 5:
            if (frame == 0) {
                sys->time = 300;
            }
            if (sys->mode == 3) {
                if (sys->num == 1 && sys->time == 1) {
                    Hu3DMotionShiftSet(lbl_1_bss_40C8->mdlId[19], lbl_1_bss_40C8->mtnId[1], 0.0f, 8.0f, 0);
                }
                if (sys->num == 1 && sys->time == 61) {
                    Hu3DMotionShiftSet(lbl_1_bss_40C8->mdlId[19], lbl_1_bss_40C8->mtnId[0], 0.0f, 8.0f, 0x40000001);
                }
            }
            if (sys->unk14 != -1) {
                MgSeqModeNext();
            }
            break;
        case 6:
            if (frame == 10) {
                if (lbl_1_data_A0 == 1) {
                    player = fn_1_AC30(0);
                } else if (sys->unk14 == 0) {
                    player = fn_1_AC30(0);
                    winNo = player->playerNo;
                    if (!_CheckFlag(0x10010)) {
                        GwPlayer[winNo].unk32 = 10;
                    }
                    MgSeqWinSet(player->charNo, -1, -1, -1);
                } else if (sys->unk14 == 1) {
                    player = fn_1_AC30(1);
                    winNo = player->playerNo;
                    if (!_CheckFlag(0x10010)) {
                        GwPlayer[winNo].unk32 = 10;
                    }
                    MgSeqWinSet(player->charNo, -1, -1, -1);
                } else {
                    MgSeqWinSet(-1, -1, -1, -1);
                }
            }
            if (lbl_1_data_A8 != -1 && lbl_1_bss_10 == 0 && (GMesStatGet(MgSeqTimerGMesIDGet()) & 0x10)) {
                s32 record = 0;
                s32 better = 0;
                s32 human = 0;
                player = fn_1_AC30(0);
                if (sys->num == 1 && player->padNo != -1) {
                    human = 1;
                }
                if (human && lbl_1_bss_8 < (u32)player->unk30) {
                    better = 1;
                }
                if (better && !_CheckFlag(0x10010)) {
                    record = 1;
                }
                lbl_1_bss_C = record;
                if (sys->num == 2 || sys->unk14 == 0 || lbl_1_bss_C) {
                    HuAudSStreamPauseFadeOut(0, 1, 1000);
                    lbl_1_bss_10 = 1;
                }
            }
            break;
        case 7:
            player = fn_1_AC30(0);
            if (lbl_1_bss_C) {
                if (frame == 1) {
                    GWMgRecordSet(13, player->unk30);
                    lbl_1_data_9C = GMesCreate(14, player->unk30);
                    HuAudJinglePlay(0x67);
                    break;
                }
                if (frame >= 160 && lbl_1_bss_C && sys->unk14 && lbl_1_data_A8 != -1 && lbl_1_bss_10) {
                    HuAudSStreamPauseFadeOut(0, 0, 1000);
                    lbl_1_bss_10 = 0;
                }
                if (frame >= 180) {
                    MgSeqModeNext();
                }
            } else if (sys->num == 1 || frame >= 60) {
                MgSeqModeNext();
            }
            break;
        case 8:
            if (frame == 0) {
                MgSeqModeChangeOff();
                if (sys->num == 1) {
                    player = fn_1_AC30(0);
                    if (sys->unk14 == 0) {
                        HuAudJinglePlay(0x6D);
                        Hu3DMotionShiftSet(lbl_1_bss_40C8->mdlId[19], lbl_1_bss_40C8->mtnId[2], 0.0f, 8.0f, 0);
                        lbl_1_bss_18.unk0 = 1;
                        for (i = 0; i < 256; i++) {
                            lbl_1_bss_4494[i].no = i;
                            lbl_1_bss_4494[i].unkC = -1000.0f;
                        }
                    } else if (lbl_1_bss_C) {
                        Hu3DMotionShiftSet(lbl_1_bss_40C8->mdlId[19], lbl_1_bss_40C8->mtnId[2], 0.0f, 8.0f, 0);
                    } else {
                        CharFXPlay(player->charNo, 0x207);
                        Hu3DMotionShiftSet(lbl_1_bss_40C8->mdlId[19], lbl_1_bss_40C8->mtnId[3], 0.0f, 8.0f, 0);
                    }
                    if (lbl_1_bss_C) {
                        lbl_1_bss_8 = player->unk30;
                        lbl_1_bss_C = 0;
                    }
                }
            }
            player = fn_1_AC30(0);
            player2 = fn_1_AC30(1);
            if (lbl_1_data_98 == -1) {
                s32 cpuOnly;
                s32 time = (sys->num == 1) ? ((sys->unk14 == 0) ? 360 : 150) : 180;
                cpuOnly = 0;
                if (player->padNo == -1) {
                    flag = 1;
                    if (sys->num != 1 && player2->padNo != -1) {
                        flag = 0;
                    }
                    if (flag) {
                        cpuOnly = 1;
                    }
                }
                wait = cpuOnly ? 60 : 0;
                if (frame >= wait + time) {
                    s32 mesTbl[5] = { 0, 1, 2, 4, 8 };
                    if (lbl_1_bss_40D4[23].seNo != -1) {
                        HuAudFXStop(lbl_1_bss_40D4[23].seNo);
                    }
                    lbl_1_bss_40D4[23].seNo = -1;
                    if (lbl_1_bss_40D4[24].seNo != -1) {
                        HuAudFXStop(lbl_1_bss_40D4[24].seNo);
                    }
                    lbl_1_bss_40D4[24].seNo = -1;
                    if (player->padNo == -1 && (sys->num == 1 || player2->padNo == -1)) {
                        MgSeqModeNext();
                        break;
                    }
                    if (lbl_1_data_A8 != -1 && lbl_1_bss_10) {
                        HuAudSStreamPauseFadeOut(0, 0, 1000);
                        lbl_1_bss_10 = 0;
                    }
                    Hu3DModelAttrSet(lbl_1_bss_40C8->mdlId[15], 0x40000002);
                    Hu3DModelAttrSet(lbl_1_bss_40C8->mdlId[16], 0x40000002);
                    if (sys->num == 1) {
                        lbl_1_data_98 = HuWinExCreateFrame(148.0f, 195.0f, 280, 110, -1, 0);
                        lbl_1_data_9A = HuWinExCreateFrame(148.0f, 195.0f, 280, 110, -1, 1);
                    } else {
                        lbl_1_data_98 = HuWinExCreateFrame(198.0f, 205.0f, 180, 90, -1, 0);
                        lbl_1_data_9A = HuWinExCreateFrame(198.0f, 205.0f, 180, 90, -1, 1);
                    }
                    lbl_1_bss_18.unk0 = 0;
                    lbl_1_bss_14 = 0;
                    for (i = 0; i < sys->num; i++) {
                        Hu3DModelAttrSet(lbl_1_bss_40C8->mdlId[i + 13], 0x40000002);
                    }
                    HuWinExOpen(lbl_1_data_98);
                    win = &winData[lbl_1_data_9A];
                    HuWinAttrSet(lbl_1_data_9A, 0x800);
                    if (sys->num == 1) {
                        sprintf(buf, lbl_1_data_128, (player->unk3C / 5) * 5 + 1);
                        HuWinInsertMesSet(lbl_1_data_9A, (u32)buf, 0);
                    }
                    HuWinMesSet(lbl_1_data_9A, (sys->num == 1) ? ((player->unk3C >= 5 && sys->unk14 == 4) ? 0x280000 : 0x280001) : 0x280002);
                    HuWinBGTPLvlSet(lbl_1_data_9A, 0.0f);
                    HuWinMesSpeedSet(lbl_1_data_9A, 0);
                    HuWinPriSet(lbl_1_data_98, 100);
                    HuWinPriSet(lbl_1_data_9A, 98);
                    win->mesY += 10;
                    if (sys->num == 1 && (player->unk3C < 5 || sys->unk14 != 0)) {
                        win->mesY += 14;
                    }
                    if (sys->num == 2) {
                        win->mesY += 4;
                    }
                    HuWinDispOn(lbl_1_data_9A);
                }
            }
            if (lbl_1_data_98 != -1) {
                s32 cursorX[3] = { 0xEF, 0xE2, 0xEF };
                player = fn_1_AC30(0);
                player2 = fn_1_AC30((sys->num == 2) ? 1 : 0);
                level = player->unk3C;
                score = sys->unk14;
                choiceNum = (sys->num == 1 && player->unk3C >= 5 && sys->unk14 == 4) ? 3 : 2;
                sel = 0;
                while (!sel) {
                    prev = lbl_1_bss_14;
                    if (sys->num == 2 && player2->padNo != -1) {
                        dpad2 = ((HuPadDStkDown[player2->padNo] & PAD_BUTTON_UP) ? -1 : 0) + ((HuPadDStkDown[player2->padNo] & PAD_BUTTON_DOWN) ? 1 : 0);
                    } else {
                        dpad2 = 0;
                    }
                    if (player->padNo != -1) {
                        dpad1 = ((HuPadDStkDown[player->padNo] & PAD_BUTTON_UP) ? -1 : 0) + ((HuPadDStkDown[player->padNo] & PAD_BUTTON_DOWN) ? 1 : 0);
                    } else {
                        dpad1 = 0;
                    }
                    lbl_1_bss_14 = dpad1 + (dpad2 + lbl_1_bss_14);
                    lbl_1_bss_14 += (lbl_1_bss_14 < 0) ? choiceNum : ((lbl_1_bss_14 >= choiceNum) ? -choiceNum : 0);
                    if (player->padNo != -1 && (HuPadBtnDown[player->padNo] & PAD_BUTTON_A)) {
                        sel = 1;
                    } else if (sys->num == 2 && player2->padNo != -1 && (HuPadBtnDown[player2->padNo] & PAD_BUTTON_A)) {
                        sel = 1;
                    } else if (player->padNo != -1 && (HuPadBtnDown[player->padNo] & PAD_BUTTON_B)) {
                        sel = 2;
                    } else if (sys->num == 2 && player2->padNo != -1 && (HuPadBtnDown[player2->padNo] & PAD_BUTTON_B)) {
                        sel = 2;
                    } else {
                        sel = 0;
                    }
                    espDispOn(lbl_1_bss_4054[sys->num + 20]);
                    espTPLvlSet(lbl_1_bss_4054[sys->num + 20], 0.6f);
                    espPosSet(lbl_1_bss_4054[sys->num + 20], 292.0f,
                        lbl_1_bss_14 * 25 + cursorX[(sys->num == 1) ? ((player->unk3C >= 5 && sys->unk14 == 4) ? 1 : 0) : 2]);
                    if (prev != lbl_1_bss_14) {
                        HuAudFXPlay(0x25);
                    }
                    if (!sel) {
                        HuPrcVSleep();
                    }
                }
                if (sel) {
                    espDispOff(lbl_1_bss_4054[sys->num + 20]);
                    result = (sel == 2) ? -1 : lbl_1_bss_14;
                    if (result == -1) {
                        lbl_1_data_AC = 1;
                    }
                    result = (result == ((sys->num == 1 && player->unk3C >= 5 && sys->unk14 == 4) ? 2 : 1)) ? -1 : result;
                    HuWinExKill(lbl_1_data_98);
                    lbl_1_data_98 = -1;
                    HuWinExKill(lbl_1_data_9A);
                    lbl_1_data_9A = -1;
                    if (result == -1) {
                        MgSeqModeNext();
                        if (lbl_1_data_AC == -1) {
                            lbl_1_data_AC = 0;
                        }
                    } else {
                        s32 total = player->unk34;
                        if (sys->num == 1) {
                            Hu3DMotionShiftSet(lbl_1_bss_40C8->mdlId[19], lbl_1_bss_40C8->mtnId[0], 0.0f, 0.0f, 0x40000001);
                        }
                        for (i = 0; i < sys->num; i++) {
                            Hu3DModelAttrReset(lbl_1_bss_40C8->mdlId[i + 13], 0x40000002);
                        }
                        lbl_1_bss_18.unk0 = 0;
                        for (i = 0; i < 256; i++) {
                            lbl_1_bss_4494[i].no = i;
                            lbl_1_bss_4494[i].unkC = -1000.0f;
                        }
                        fn_1_AB28(lbl_1_data_A0);
                        fn_1_9CF4();
                        if (level >= 5 && score == 4 && result == 0) {
                            M776_WORK7FE4 *work = fn_1_AC30(0);
                            work->unk3C = (level / 5) * 5;
                            fn_1_AB84();
                            work->unk38 = total;
                            total = (total < 500) ? 0 : total - 500;
                            work->unk34 = total;
                            work->unk2C = total;
                            work->unk38 -= work->unk2C;
                        }
                        lbl_1_data_AC = -1;
                        HuAudFXPlay(0x27);
                        MgSeqModeSet(3);
                    }
                }
            }
            break;
        case 9:
            if (lbl_1_data_A8 != 0 && lbl_1_bss_10 == 0) {
                HuAudSStreamAllFadeOut(1000);
            }
            if (frame == 0 && lbl_1_data_AC != -1) {
                HuAudFXPlay((lbl_1_data_AC == 0) ? 0x27 : 0x28);
            }
            break;
        case 11:
            break;
    }
}

void fn_1_3B8C(OMOBJ *obj)
{
    obj->objFunc = fn_1_904;
}

void fn_1_3B9C(float x, float y, float z, float r, s32 cr, s32 cg, s32 cb, s32 ca, float s, float t)
{
    s32 i;
    float px;
    float py;

    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 49);
    for (i = 0; i < 49; i++) {
        py = y + r * cos(M_PI * ((i * 360) / 48) / 180.0);
        px = x + r * sin(M_PI * ((i * 360) / 48) / 180.0);
        GXPosition3f32(px, py, z);
        GXColor4u8(cr, cg, cb, ca);
        GXTexCoord2f32(s, t);
    }
}

void fn_1_3D98(s32 value, s32 align, s32 cr, s32 cg, s32 cb, s32 ca, float x, float y, float z, float w, float h, float texW, float texH, float cellS, float cellT, float s0, float t0, float digitS, float digitT)
{
    char buf[256];
    s32 len;
    s32 i;
    s32 j;
    s32 digit;

    sprintf(buf, "%d", value);
    len = strlen(buf);
    switch (align) {
        case 0:
            y += h / 2.0f;
            break;
        case 1:
            x -= w * len / 2.0f;
            y += h / 2.0f;
            break;
        case 2:
            x -= w * len;
            y += h / 2.0f;
            break;
    }
    GXBegin(GX_QUADS, GX_VTXFMT0, len * 4);
    for (i = 0; i < len; i++) {
        s32 ofsX[4] = { 0, 1, 1, 0 };
        s32 ofsY[4] = { 0, 0, 1, 1 };

        digit = (s8)buf[i] - '0';
        for (j = 0; j < 4; j++) {
            GXPosition3f32(x + w * (i + ofsX[j]), y - h * ofsY[j], z);
            GXColor4u8(cr, cg, cb, ca);
            GXTexCoord2f32((s0 + cellS * ofsX[j] + digitS * digit) / texW, (t0 + cellT * ofsY[j] + digitT * digit) / texH);
        }
    }
}

// fn_1_41EC has these bodies inlined.
static inline float fn_1_10C_inline(float x)
{
    return lbl_1_bss_54[((s32)(0.0027777778f * (4096.0f * x) - 0.5f) + 0x40000000) % 4096];
}

static inline float fn_1_180_inline(float x)
{
    return lbl_1_bss_54[((s32)(0.0027777778f * (4096.0f * x) - 0.5f) + 0x40000000 - 0x400) % 4096];
}

#define M776_TEXLOAD(n) HuSprTexLoad(espanim[esprite[lbl_1_bss_4054[n]].animNo].anim, 0, 0, 0, 0, 1)

void fn_1_41EC(HU3D_MODEL *modelP, Mtx *mtx)
{
    Mtx ortho;
    Mtx ident;
    Mtx rot;
    float projv[7];
    s32 unusedS[4] = { 0, 1, 1, 0 };
    s32 unusedT[4] = { 0, 0, 1, 1 };
    M776_WORK7FE4 *players[4];
    s32 ofsX[4] = { -1, 1, 1, -1 };
    s32 ofsY[4] = { 1, 1, -1, -1 };
    s32 texS[4] = { 0, 1, 1, 0 };
    s32 texT[4] = { 0, 0, 1, 1 };
    s32 colUnused[9][3] = { { 0, 0, 0 }, { 255, 60, 30 }, { 255, 255, 12 }, { 12, 160, 12 }, { 12, 192, 255 }, { 192, 8, 192 }, { 32, 48, 255 }, { 32, 32, 32 }, { 255, 255, 255 } };
    s32 lineCol[9][3] = { { 255, 255, 255 }, { 255, 255, 255 }, { 96, 96, 64 }, { 255, 255, 255 }, { 255, 255, 255 }, { 255, 255, 255 }, { 255, 255, 255 }, { 255, 255, 255 }, { 96, 96, 96 } };
    float unusedF1[4] = { 0.0f, 64.0f, 128.0f, 64.0f };
    float unusedF2[4] = { 0.0f, 0.0f, 0.0f, 64.0f };
    Vec pos;
    Vec scale;
    M776_WORK9994 *sys;
    M776_WORK7FE4 *player;
    M776_WORK99BC *work;
    M776_WORK7FE4 *p0;
    M776_ENT *e;
    M776_ENT *o;
    M776_SCORE *sc;
    M776_QUEUE *qe;
    s32 side;
    s32 i;
    s32 j;
    s32 k;
    s32 q;
    s32 n;
    s32 cnt;
    s32 alpha;
    s32 sprNo;
    s32 digit;
    s32 blend;
    s32 prevBlend;
    s32 idx;
    s32 white;
    float ringS;
    float ringC;
    float boost;
    float nx;
    float ny;
    float d;
    float t;
    float f28;
    float f25;
    float f23;
    float f27;
    float bright;
    float dot;
    float a1;
    float a2;
    float s1;
    float c1;
    float s2;
    float c2;

    side = (modelP == &Hu3DData[lbl_1_bss_40C8->mdlId[2]]) ? 0 : 1;
    sys = fn_1_AC08();
    for (i = 0; i < sys->num; i++) {
        players[i] = fn_1_AC30(i);
    }
    GXGetProjectionv(projv);
    MTXOrtho(ortho, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, -1.0f);
    GXSetProjection(ortho, GX_ORTHOGRAPHIC);
    MTXIdentity(ident);
    GXLoadPosMtxImm(ident, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetProjectionv(projv);
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    player = fn_1_AC30(side);
    work = fn_1_AC14(side);
    {
        s32 ringCol[11][3] = { { 0, 0, 0 }, { 255, 255, 255 }, { 255, 255, 255 }, { 255, 255, 255 }, { 255, 255, 255 }, { 255, 255, 255 }, { 224, 224, 0 },
            { 224, 224, 0 }, { 255, 96, 96 }, { 255, 96, 96 }, { 255, 0, 0 } };
        float ringFade[4] = { 1.0f, 0.5f, 0.2f, 0.05f };
        float ringGrow[11] = { 0.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 3.0f, 3.0f, 4.0f, 4.0f, 5.0f };
        s32 unusedI[3] = { 0, 1, 2 };

        cnt = 0;
        if (sys->num == 2) {
            M776_TEXLOAD(side + 24);
            GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 41);
            for (i = 0; i < 41; i++) {
                a1 = -work->unkB234 + 360.0f * (i / 40.0f);
                s1 = fn_1_180_inline(a1);
                a2 = -work->unkB234 + 360.0f * (i / 40.0f);
                c1 = fn_1_10C_inline(a2);
                s2 = fn_1_180_inline(360.0f * (i / 40.0f));
                c2 = fn_1_10C_inline(360.0f * (i / 40.0f));
                GXPosition3f32(64.0f * s1, 64.0f * c1, 0.713386f);
                GXColor4u8(255, 255, 255, 255);
                GXTexCoord2f32(0.5f + 0.5f * s2, 0.5f + 0.5f * -c2);
            }
        }
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        scale.x = scale.y = scale.z = 12.5f * work->unkB208;
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
        omPauseChk();
        boost = (work->unkB210 >= 10) ? 1.25f : 1.0f;
        ringS = boost * sin(3.141592653589793 * work->unkB2F8 / 180.0);
        ringC = ((work->unkB210 >= 10) ? 1.25f : 1.0f) * cos(3.141592653589793 * work->unkB2F8 / 180.0);
        M776_TEXLOAD(13);
        for (i = 0; i < 256; i++) {
            e = &work->ent[i];
            n = (work->unkB210 > 10) ? 10 : work->unkB210;
            if (!e || !e->active || !e->unk31) {
                continue;
            }
            pos.x = 12.5f * e->a;
            pos.y = 12.5f * e->b;
            pos.z = 0.0f;
            scale.x = scale.y = scale.z = 1.5f * (1.015625f * (12.5f * e->unk18)) * (1.0f + ringGrow[n] * ((e->unk31 < 4) ? ringFade[e->unk31] : 0.0f));
            alpha = (work->unkB210 >= 10 && lbl_1_data_A4 % 2) ? 255 : 255;
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            for (j = 0; j < 4; j++) {
                GXPosition3f32(pos.x + ringC * (scale.x * ofsX[j]) + ringS * (scale.y * ofsY[j]), pos.y - ringS * (scale.x * ofsX[j]) + ringC * (scale.y * ofsY[j]), pos.z - 8.0f);
                GXColor4u8(ringCol[n][0], ringCol[n][1], ringCol[n][2], alpha);
                GXTexCoord2f32(texS[j], texT[j]);
            }
        }
    }
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    omPauseChk();
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    for (i = 0; i < 256; i++) {
        white = 255;
        e = &work->ent[i];
        if (!e || !e->active) {
            continue;
        }
        pos.x = 12.5f * e->a;
        pos.y = 12.5f * e->b;
        pos.z = 0.0f;
        scale.x = scale.y = scale.z = 1.015625f * (12.5f * e->unk18);
        if (e->active == 1) {
            sprNo = e->unk20 + 1;
        } else {
            sprNo = (e->active == 2) ? 10 : ((e->active == 3) ? 11 : 1);
        }
        alpha = (e->active != 2 && e->unk2C) ? e->unkAC * ((e->unk2C % 2) * 255) : 255.0f * e->unkAC;
        M776_TEXLOAD(sprNo);
        cnt++;
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        for (j = 0; j < 4; j++) {
            GXPosition3f32(pos.x + scale.x * ofsX[j], pos.y + scale.y * ofsY[j], pos.z);
            GXColor4u8(white, white, white, alpha);
            GXTexCoord2f32(texS[j], texT[j]);
        }
        if (player->unk3C >= 75 && player->unk3C < 80 && e->unk2C == 0) {
            nx = e->a / work->unkB208;
            ny = (e->b - work->baseB) / work->baseB;
            d = sqrtf(nx * nx + ny * ny);
            t = d;
            t = (t < 0.75f) ? 0.0f : ((t < 1.0f) ? (t - 0.75f) / 0.25f : 1.0f);
            M776_TEXLOAD(12);
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            for (j = 0; j < 4; j++) {
                GXPosition3f32(pos.x + scale.x * ofsX[j], pos.y + scale.y * ofsY[j], pos.z);
                GXColor4u8(white, white, white, 255.0f * t);
                GXTexCoord2f32(texS[j], texT[j]);
            }
        }
    }
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    M776_TEXLOAD(23);
    omPauseChk();
    for (i = 0; i < 256; i++) {
        e = &work->ent[i];
        if (!e || !e->active || !e->unkA0) {
            continue;
        }
        pos.x = 12.5f * e->a;
        pos.y = 12.5f * e->b;
        pos.z = 0.0f;
        scale.x = scale.y = scale.z = 1.015625f * (12.5f * e->unk18) * (0.75f + 0.25f * e->unkA8 / 10.0f) * ((e->active == 1) ? 0.9f : 1.0f);
        alpha = e->unk2C ? (e->unk2C % 2) * 64 + 191 : 255;
        alpha = alpha * e->unkAC;
        digit = (e->unkA0 > 9) ? 9 : e->unkA0;
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        for (j = 0; j < 4; j++) {
            GXPosition3f32(pos.x + scale.x * ofsX[j], pos.y + scale.y * ofsY[j], pos.z);
            GXColor4u8(255, 255, 255, alpha);
            GXTexCoord2f32((digit + texS[j]) / 10.0f, texT[j]);
        }
    }
    fontcolor = 15;
    fontcolor = 15;
    M776_TEXLOAD(0);
    GXSetLineWidth(12, GX_TO_ZERO);
    omPauseChk();
    for (i = 0; i < 256; i++) {
        e = &work->ent[i];
        if (!e || !e->active) {
            continue;
        }
        for (j = 0; j < e->unk88; j++) {
            o = e->link2[j];
            if (!o || !o->active) {
                continue;
            }
            GXBegin(GX_LINES, GX_VTXFMT0, 2);
            GXPosition3f32(12.5f * e->a, 12.5f * e->b, 0.0f);
            GXColor4u8(lineCol[e->unk20][0], lineCol[e->unk20][1], lineCol[e->unk20][2], e->unk2C ? e->unkAC * ((e->unk2C % 2) * 255) : 255.0f * e->unkAC);
            GXTexCoord2f32(0.01171875f, 0.046875f);
            GXPosition3f32(12.5f * o->a, 12.5f * o->b, 0.0f);
            GXColor4u8(lineCol[o->unk20][0], lineCol[o->unk20][1], lineCol[o->unk20][2], o->unk2C ? o->unkAC * ((o->unk2C % 2) * 255) : 255.0f * o->unkAC);
            GXTexCoord2f32(0.01171875f, 0.046875f);
        }
    }
    GXSetLineWidth(6, GX_TO_ZERO);
    omPauseChk();
    blend = 1;
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXA, GX_CC_RASC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_2, GX_TRUE, GX_TEVPREV);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_FALSE);
    for (i = 0; i < 256; i++) {
        s32 flashCol[9][3] = { { 0, 0, 0 }, { 350, 60, 30 }, { 220, 220, 12 }, { 12, 160, 12 }, { 12, 160, 255 }, { 192, 8, 192 }, { 32, 48, 350 }, { 160, 160, 160 }, { 255, 255, 255 } };

        e = &work->ent[i];
        if (!e || !e->active || !e->unk2C) {
            continue;
        }
        f28 = 1.0f - 0.011111111f * e->unk2C;
        f23 = 40.0f + f28 * (f28 * (f28 * (f28 * (f28 * (f28 * f28))))) * ((e->unk2C % 2) ? 145 : 115);
        f23 = f23 * (e->unkAC * 0.00390625f);
        f25 = f28 * (f28 * f28);
        f25 = f25 * (f25 * f25);
        if (e->unk2C == 1) {
            f25 *= 0.5f;
        }
        pos.x = 12.5f * e->a;
        pos.y = 12.5f * e->b;
        pos.z = 0.0f;
        scale.x = 12.5f * (16.0f * f25 + (e->unk18 + 5.0f * e->unk18 * f28));
        scale.y = 12.5f * (0.375f * e->unk18);
        scale.z = 12.5f * e->unk18;
        blend = (e->unk20 == 7);
        if (blend != prevBlend) {
            GXSetBlendMode(blend ? GX_BM_SUBTRACT : GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
        }
        prevBlend = blend;
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        for (j = 0; j < 4; j++) {
            GXPosition3f32(pos.x + scale.x * ofsX[j], pos.y + scale.y * ofsY[j], pos.z);
            GXColor4u8(f23 * flashCol[e->unk20][0], f23 * flashCol[e->unk20][1], f23 * flashCol[e->unk20][2], 255);
            GXTexCoord2f32(((texS[j] << 6) + 192) * 0.00390625f, (texT[j] << 6) * 0.015625f);
        }
    }
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    if (sys->num == 1) {
        M776_TEXLOAD(1);
        for (k = player->unk1C8; k != player->unk1CC; k = (k + 1) % 16) {
            sc = &player->score[k];
            if (!sc->type) {
                continue;
            }
            f27 = 1.0f;
            if (sc->type == 1) {
                f27 = (sc->time < 15) ? sc->time / 15.0f : 1.0f;
                f27 = (1.0f - f27) * (1.0f - f27);
                f27 = 0.25f * ((sc->val / 10) / 10.0f) + (1.0f + 2.0f * f27 * ((sc->val / 10) / 10.0f));
            } else if (sc->type == 2) {
                a1 = 360.0f * ((sc->time % 60) / 60.0f);
                f27 = 1.0f + (1.0f - sc->time / 120.0f) * (0.5f + fn_1_180_inline(a1) * 0.5f);
            }
            fn_1_3D98(sc->val, 1, 255, 255, 255, 255.0f * sc->scale, 12.5f * sc->x, 12.5f * sc->y, 4.0f, 24.0f * f27, 24.0f * f27, 20.0f, 400.0f, 19.0f, 19.0f, 0.5f, 0.5f, 0.0f,
                20.0f);
        }
        M776_TEXLOAD(0);
    }
    pos.x = ((side == 0) ? 1 : -1) * (work->unkB24C * (1.0f - work->unkB254) + work->unkB250 * work->unkB254);
    omPauseChk();
    for (q = work->head, j = 0; q != work->tail; q = (q + 1) % 32) {
        qe = &work->queue[q];
        pos.x -= qe->r * ((side == 0) ? 1 : -1);
        scale.x = scale.y = scale.z = 1.015625f * (12.5f * qe->r);
        if (sys->num == 1 && player->unk3C >= 25 && player->unk3C < 30) {
            sprNo = 12;
        } else if (qe->active == 1) {
            sprNo = qe->unk8 + 1;
        } else {
            sprNo = (qe->active == 2) ? 10 : ((qe->active == 3) ? 11 : 1);
        }
        alpha = 255;
        M776_TEXLOAD(sprNo);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        for (j = 0; j < 4; j++) {
            GXPosition3f32(12.5f * (work->baseA + pos.x) + scale.x * ofsX[j], 12.5f * (work->baseB + qe->r) + scale.y * ofsY[j], 0.0f);
            GXColor4u8(255, 255, 255, alpha);
            GXTexCoord2f32(texS[j], texT[j]);
        }
        if (qe->unkC > 0) {
            M776_TEXLOAD(23);
            scale.x = scale.y = scale.z = 0.75f * (1.015625f * (12.5f * qe->r)) * ((qe->active == 1) ? 0.9f : 1.0f);
            digit = (qe->unkC > 9) ? 9 : qe->unkC;
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            for (j = 0; j < 4; j++) {
                GXPosition3f32(12.5f * (work->baseA + pos.x) + scale.x * ofsX[j], 12.5f * (work->baseB + qe->r) + scale.y * ofsY[j], 0.0f);
                GXColor4u8(255, 255, 255, alpha);
                GXTexCoord2f32((digit + texS[j]) / 10.0f, texT[j]);
            }
        }
        pos.x -= qe->r * ((side == 0) ? 1 : -1);
    }
    if (sys->num == 1) {
        p0 = fn_1_AC30(0);
        M776_TEXLOAD(1);
        fn_1_3D98((p0->unk24 - p0->unk28 < 0) ? 0 : p0->unk24 - p0->unk28, 1, 255, 255, 255, 255, 0.0f, 0.0f, 4.0f, 32.0f, 32.0f, 20.0f, 400.0f, 19.0f, 19.0f, 0.5f, 0.5f, 0.0f, 20.0f);
        fn_1_3D98(p0->unk30, 1, 0, 255, 0, 255, 406.0f, 325.0f, 15.0f, 40.0f * (((u32)p0->unk30 >= 1000000) ? 0.875f : 1.0f), 40.0f, 20.0f, 400.0f, 19.0f, 19.0f, 0.5f, 0.5f, 0.0f, 20.0f);
        fn_1_3D98(p0->unk2C + p0->unk38, 1, 255, 255, 255, 255, 406.0f, 268.0f, 15.0f, 40.0f * (((u32)(p0->unk2C + p0->unk38) >= 1000000) ? 0.875f : 1.0f), 40.0f, 20.0f, 400.0f, 19.0f,
            19.0f, 0.5f, 0.5f, 0.0f, 20.0f);
        fn_1_3D98(p0->unk3C + 1, 1, 255, 255, 255, 255, 429.0f, -237.0f, 15.0f, 40.0f, 40.0f, 20.0f, 400.0f, 19.0f, 19.0f, 0.5f, 0.5f, 0.0f, 20.0f);
    }
    for (i = 0; i < 256; i++) {
        if (lbl_1_bss_4494[i].no >= 256 && lbl_1_bss_18.unk0) {
            lbl_1_bss_4494[i].x = 900.0 * (rand8() / 255.0f - 0.5);
            lbl_1_bss_4494[i].unkC = 600.0f + rand8() * 150 / 255.0f;
            lbl_1_bss_4494[i].unk10 = 250.0f;
            lbl_1_bss_4494[i].unk14 = 600.0 * (rand8() / 255.0f - 0.5) * 0.00390625;
            lbl_1_bss_4494[i].unk18 = (-1200.0f + -100.0f * (rand8() / 255.0f)) * 0.00390625f;
            lbl_1_bss_4494[i].unk1C = 0.0f;
            lbl_1_bss_4494[i].axis.x = 4.0 * (rand8() / 255.0f - 0.5);
            lbl_1_bss_4494[i].axis.y = rand8() / 255.0f - 0.5;
            lbl_1_bss_4494[i].axis.z = 0.5 * (rand8() / 255.0f - 0.5);
            lbl_1_bss_4494[i].unk2C = 1.0f / (45.0f + 30.0f * (rand8() / 255.0f));
            if (0.0f == lbl_1_bss_4494[i].axis.x && 0.0f == lbl_1_bss_4494[i].axis.y && 0.0f == lbl_1_bss_4494[i].axis.z) {
                lbl_1_bss_4494[i].axis.x = 1.0f;
            }
            lbl_1_bss_4494[i].no = 0;
            lbl_1_bss_4494[i].colNo = rand8() % 5;
        }
        if (lbl_1_bss_4494[i].no < 256) {
            lbl_1_bss_4494[i].x += lbl_1_bss_4494[i].unk14;
            lbl_1_bss_4494[i].unkC += lbl_1_bss_4494[i].unk18;
            lbl_1_bss_4494[i].unk10 += lbl_1_bss_4494[i].unk1C;
            lbl_1_bss_4494[i].no++;
        }
    }
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_2, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ONE, GX_CC_RASC, GX_CC_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    for (i = 0; i < 256; i++) {
        Vec verts[5] = { { -1.0f, -1.0f, 0.0f }, { 1.0f, -1.0f, 0.0f }, { 1.0f, 1.0f, 0.0f }, { -1.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f } };
        Vec up = { 0.0f, 1.0f, -1.0f };
        s32 cfCol[5][3] = { { 243, 123, 109 }, { 253, 204, 28 }, { 44, 190, 46 }, { 75, 185, 234 }, { 182, 77, 243 } };
        Vec unusedAxis = { 1.0f, 0.0f, 0.0f };
        Vec out[5];

        if (lbl_1_bss_4494[i].no >= 256) {
            continue;
        }
        MTXRotAxisRad(rot, &lbl_1_bss_4494[i].axis, 0.017453292f * (360.0f * (lbl_1_bss_4494[i].no * lbl_1_bss_4494[i].unk2C)));
        MTXMultVecArray(rot, verts, out, 5);
        dot = VECDotProduct(&out[4], &up);
        GXBegin(GX_QUADS, GX_VTXFMT0, 8);
        for (j = 0; j < 2; j++) {
            bright = (j == 0) ? dot : -dot;
            bright = (bright < 0.0f) ? 0.5f : 0.5f + 0.6f * bright;
            bright = (bright > 1.0f) ? 1.0f : bright;
            for (k = 0; k < 4; k++) {
                idx = (j == 0) ? k : 3 - k;
                GXPosition3f32(12.0f * out[idx].x + lbl_1_bss_4494[i].x, 12.0f * out[idx].y + lbl_1_bss_4494[i].unkC, 12.0f * out[idx].z + lbl_1_bss_4494[i].unk10);
                GXColor4u8(bright * cfCol[lbl_1_bss_4494[i].colNo][0], bright * cfCol[lbl_1_bss_4494[i].colNo][1], bright * cfCol[lbl_1_bss_4494[i].colNo][2], 140);
                GXTexCoord2f32(0.0f, 0.0f);
            }
        }
    }
}

void fn_1_8590(s16 layerNo)
{
    Mtx mtx;
    Mtx proj;
    s32 unusedS[4] = { 0, 1, 1, 0 };
    s32 unusedT[4] = { 0, 0, 1, 1 };
    M776_HIST *hist;
    s32 j;
    s32 i;
    s32 idx;
    M776_WORK9994 *work9994;
    M776_WORK7FE4 *work;
    M776_WORK99BC *work99;
    s32 other;
    s32 tex;
    s32 alpha;
    float t;
    float scale;
    float dist;
    float size;
    s32 n;

    work9994 = fn_1_AC08();
    if (work9994->num == 1) {
        return;
    }
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZCompLoc(GX_FALSE);
    GXSetCullMode(GX_CULL_NONE);
    GXSetScissor(0, 0, 640, 480);
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    C_MTXOrtho(*(Mtx44 *)&proj, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, -1.0f);
    GXSetProjection(*(Mtx44 *)&proj, GX_ORTHOGRAPHIC);
    PSMTXIdentity(mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    {
        s32 ofsX[4] = { -1, 1, 1, -1 };
        s32 ofsY[4] = { 1, 1, -1, -1 };
        s32 texS[4] = { 0, 1, 1, 0 };
        s32 texT[4] = { 0, 0, 1, 1 };
        HuVecF pos;
        HuVecF out;
        HuVecF pos2;
        HuVecF out2;

        dist = 0.0f;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        Hu3D3Dto2D(&pos, 1, &out);
        pos2.x = 12.5f;
        pos2.y = 0.0f;
        pos2.z = 0.0f;
        Hu3D3Dto2D(&pos2, 1, &out2);
        dist = out2.x - out.x;
        for (i = 0; i < 2; i++) {
            work = fn_1_AC30(i);
            work99 = fn_1_AC14(i);
            other = 1 - i;
            for (idx = work->histHead; idx != work->histTail; idx++, idx %= 32) {
                hist = &work->hist[idx];
                if (hist->type == 0) {
                    continue;
                }
                t = hist->time / 30.0f;
                scale = 1.0f - ((t - 0.5f) * ((t - 0.5f) * (t - 0.5f))) * ((t < 0.5f) ? -1 : 1) / 0.125f;
                pos.x = 12.5f * hist->x;
                pos.y = 12.5f * hist->y;
                pos.z = 4.0f;
                Hu3D3Dto2D(&pos, (i == 0) ? 1 : 2, &out);
                out.x += (work9994->num == 1) ? 0 : ((i == 0) ? -144 : 144);
                pos2.x = 12.5f * (work99->baseA + hist->ofsX * ((other == 0) ? -1 : 1));
                pos2.y = 12.5f * (hist->ofsY + (work99->baseB + hist->scale));
                pos2.z = 0.0f;
                Hu3D3Dto2D(&pos2, (other == 0) ? 1 : 2, &out2);
                out2.x += (work9994->num == 1) ? 0 : ((other == 0) ? -144 : 144);
                out.x = out.x * (1.0f - t) + t * out2.x;
                out.y = out.y * (1.0f - t) + t * out2.y;
                size = (1.0f + scale) * (1.015625f * (hist->scale * dist));
                if (hist->type == 1) {
                    tex = hist->val + 1;
                } else {
                    tex = (hist->type == 2) ? 10 : (hist->type == 3) ? 11 : 1;
                }
                alpha = 0xFF;
                HuSprTexLoad(espanim[esprite[lbl_1_bss_4054[tex]].animNo].anim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                for (j = 0; j < 4; j++) {
                    GXPosition3f32((out.x + size * ofsX[j]) / 576.0f, (out.y + size * -ofsY[j]) / 480.0f, 0.0f);
                    GXColor4u8(0xFF, 0xFF, 0xFF, alpha);
                    GXTexCoord2f32(texS[j], texT[j]);
                }
                if (hist->type == 3 && hist->count > 0) {
                    HuSprTexLoad(espanim[esprite[lbl_1_bss_4054[23]].animNo].anim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
                    size = (1.0f + scale) * (0.75f * (1.015625f * (hist->scale * dist)));
                    n = (hist->count > 9) ? 9 : hist->count;
                    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                    for (j = 0; j < 4; j++) {
                        GXPosition3f32((out.x + size * ofsX[j]) / 576.0f, (out.y + size * -ofsY[j]) / 480.0f, 0.0f);
                        GXColor4u8(0xFF, 0xFF, 0xFF, alpha);
                        GXTexCoord2f32((n + texS[j]) / 10.0f, texT[j]);
                    }
                }
            }
        }
    }
}

void fn_1_9354(OMOBJ *obj)
{
    s32 i;
    s32 mdlNo;
    s32 cameraBit;
    M776_WORK9994 *work9994;
    M776_WORK7FE4 *work;
    M776_WORK7FE4 *work2;
    s32 cameraAll;

    work9994 = fn_1_AC08();
    cameraAll = (work9994->num == 1) ? 1 : 3;
    for (i = 0; i < work9994->num; i++) {
        cameraBit = (i == 0) ? 1 : 2;
        mdlNo = i;
        obj->mdlId[mdlNo] = Hu3DModelCreateData((i == 0) ? 0x9A0001 : 0x9A0002);
        Hu3DModelLayerSet(obj->mdlId[mdlNo], 0);
        Hu3DModelAttrSet(obj->mdlId[mdlNo], 0x40000001);
        Hu3DModelCameraSet(obj->mdlId[mdlNo], cameraBit);
        mdlNo = i + 9;
        obj->mdlId[mdlNo] = Hu3DModelCreateData((i == 0) ? 0x9A0004 : 0x9A0005);
        Hu3DModelLayerSet(obj->mdlId[mdlNo], 0);
        Hu3DModelAttrSet(obj->mdlId[mdlNo], 0x40000002);
        Hu3DModelCameraSet(obj->mdlId[mdlNo], cameraBit);
        mdlNo = i + 11;
        obj->mdlId[mdlNo] = (i == 0) ? Hu3DModelCreateData(0x9A0006) : Hu3DModelLink(obj->mdlId[11]);
        Hu3DModelLayerSet(obj->mdlId[mdlNo], 0);
        Hu3DModelAttrSet(obj->mdlId[mdlNo], 0x40000002);
        Hu3DModelCameraSet(obj->mdlId[mdlNo], cameraBit);
        mdlNo = i + 13;
        obj->mdlId[mdlNo] = (i == 0) ? Hu3DModelCreateData(0x9A0009) : Hu3DModelLink(obj->mdlId[13]);
        Hu3DModelLayerSet(obj->mdlId[mdlNo], 0);
        Hu3DModelAttrSet(obj->mdlId[mdlNo], 0x40000001);
        Hu3DModelCameraSet(obj->mdlId[mdlNo], cameraBit);
        mdlNo = i + 15;
        obj->mdlId[mdlNo] = Hu3DModelCreateData((work9994->num == 1) ? 0x9A000A : 0x9A000B);
        Hu3DModelLayerSet(obj->mdlId[mdlNo], 0);
        Hu3DModelAttrSet(obj->mdlId[mdlNo], 0x40000003);
        Hu3DModelCameraSet(obj->mdlId[mdlNo], cameraBit);
        if (work9994->num == 2) {
            Hu3DModelPosSet(obj->mdlId[mdlNo], ((i == 0) ? 1 : -1) * 185, -400.0f, 0.0f);
            Hu3DModelPosSet(obj->mdlId[mdlNo], ((i == 0) ? 1 : -1) * 160, 515.0f, 0.0f);
            Hu3DModelRotSet(obj->mdlId[mdlNo], 0.0f, 0.0f, 180.0f);
            Hu3DModelLayerSet(obj->mdlId[mdlNo], 2);
        }
        mdlNo = i + 7;
        obj->mdlId[mdlNo] = Hu3DModelCreateData((i == 0) ? 0x9A0007 : 0x9A0008);
        Hu3DModelLayerSet(obj->mdlId[mdlNo], 0);
        Hu3DModelAttrSet(obj->mdlId[mdlNo], 0x40000002);
        Hu3DModelCameraSet(obj->mdlId[mdlNo], cameraBit);
        mdlNo = i + 2;
        obj->mdlId[mdlNo] = Hu3DHookFuncCreate(fn_1_41EC);
        Hu3DModelLayerSet(obj->mdlId[mdlNo], 1);
        Hu3DModelCameraSet(obj->mdlId[mdlNo], cameraBit);
        mdlNo = i + 5;
        obj->mdlId[mdlNo] = Hu3DModelCreateData((work9994->num == 1) ? 0x9A000C : 0x9A000D);
        Hu3DModelLayerSet(obj->mdlId[mdlNo], 0);
        Hu3DModelCameraSet(obj->mdlId[mdlNo], cameraBit);
    }
    if (work9994->num == 1) {
        work = fn_1_AC30(0);
        mdlNo = 17;
        obj->mdlId[mdlNo] = Hu3DModelCreateData(0x9A000E);
        Hu3DModelLayerSet(obj->mdlId[mdlNo], 0);
        Hu3DModelAttrSet(obj->mdlId[mdlNo], 0x40000001);
        mdlNo = 4;
        obj->mdlId[mdlNo] = Hu3DModelCreateData(0x9A0003);
        Hu3DModelLayerSet(obj->mdlId[mdlNo], 0);
        Hu3DModelAttrSet(obj->mdlId[mdlNo], 0x40000001);
        obj->mdlId[19] = CharModelCreate(work->charNo, 2);
        obj->mtnId[0] = CharMotionCreate(work->charNo, 0xB00000);
        obj->mtnId[1] = CharMotionCreate(work->charNo, 0xB0001D);
        obj->mtnId[2] = CharMotionCreate(work->charNo, 0xB00006);
        obj->mtnId[3] = CharMotionCreate(work->charNo, (work->charNo == 4) ? 0xAA0031 : 0xB00007);
        Hu3DMotionShiftSet(lbl_1_bss_40C8->mdlId[19], lbl_1_bss_40C8->mtnId[0], 0.0f, 0.0f, 0x40000001);
        Hu3DModelPosSet(lbl_1_bss_40C8->mdlId[19], -400.0f, -200.0f, 80.0f);
        Hu3DModelRotSet(lbl_1_bss_40C8->mdlId[19], 0.0f, 135.0f, 0.0f);
        Hu3DModelLayerSet(lbl_1_bss_40C8->mdlId[19], 0);
    }
    Hu3DCameraLayerHookSet((work9994->num == 1) ? 1 : 2, 15, fn_1_8590);
    for (i = 0; i < 26; i++) {
        s32 dataNum[26] = {
            0x9A0000, 0xBA001A, 0x9A000F, 0x9A0012, 0x9A0011, 0x9A0010, 0x9A0014, 0x9A0013, 0x9A0016,
            0x9A0015, 0x9A0017, 0x9A0019, 0x9A001A, 0x9A001B, 0x9A001E, 0x9A001C, 0x9A001C, 0x9A001C,
            0x9A001F, 0x9A0020, 0xBA0017, 0x9A0021, 0x9A0022, 0x9A001D, 0x9A0023, 0x9A0024,
        };
        if (work9994->num == 2 && (i == 24 || i == 25)) {
            work2 = fn_1_AC30((i == 24) ? 0 : 1);
            dataNum[i] = work2->charNo + 0x9A0023;
        }
        lbl_1_bss_4054[i] = espEntry(dataNum[i], 99, 0);
        espDispOff(lbl_1_bss_4054[i]);
    }
    if (work9994->num == 1) {
        espDispOn(lbl_1_bss_4054[20]);
        espPosSet(lbl_1_bss_4054[20], 420.0f, 115.0f);
    }
    if (lbl_1_data_A8 == -1) {
        lbl_1_data_A8 = HuAudSStreamPlay(0x48);
    }
    lbl_1_bss_10 = 0;
    obj->objFunc = fn_1_ACC;
}

void fn_1_9CE4(OMOBJ *obj)
{
    obj->objFunc = fn_1_2240;
}

void fn_1_9CF4(void)
{
    s32 num = 0;
    s32 order[4] = { 0, 1, 2, 3 };
    M776_WORK9994 *work9994;
    M776_WORK7FE4 *work0;
    s32 i;
    s32 j;
    s32 grp;
    M776_WORK7FE4 *work;

    for (grp = 0; grp < 4; grp++) {
        for (j = 0; j < 4; j++) {
            if (grp == GwPlayerConf[j].grpNo) {
                order[num] = j;
                num++;
            }
        }
    }
    for (i = 0; i < lbl_1_data_A0; i++) {
        work = fn_1_AC30(i);
        work->no = i;
        work->playerNo = order[work->no];
        if (work->playerNo == 4) {
            work->playerNo = work->no;
        }
        work->charNo = GwPlayerConf[work->playerNo].charNo;
        work->padNo = GwPlayerConf[work->playerNo].type != 0 ? -1 : GwPlayerConf[work->playerNo].padNo;
        work->comDif = work->padNo != -1 ? 0 : GwPlayerConf[work->playerNo].comDif;
    }
    work9994 = fn_1_AC08();
    work0 = fn_1_AC30(0);
    work0->unk30 = lbl_1_bss_8;
}

// ObjectSetup has this body inlined.
static inline void fn_1_9CF4_inline(void)
{
    s32 num = 0;
    s32 order[4] = { 0, 1, 2, 3 };
    M776_WORK9994 *work9994;
    M776_WORK7FE4 *work0;
    s32 i;
    s32 j;
    s32 grp;
    M776_WORK7FE4 *work;

    for (grp = 0; grp < 4; grp++) {
        for (j = 0; j < 4; j++) {
            if (grp == GwPlayerConf[j].grpNo) {
                order[num] = j;
                num++;
            }
        }
    }
    for (i = 0; i < lbl_1_data_A0; i++) {
        work = fn_1_AC30(i);
        work->no = i;
        work->playerNo = order[work->no];
        if (work->playerNo == 4) {
            work->playerNo = work->no;
        }
        work->charNo = GwPlayerConf[work->playerNo].charNo;
        work->padNo = GwPlayerConf[work->playerNo].type != 0 ? -1 : GwPlayerConf[work->playerNo].padNo;
        work->comDif = work->padNo != -1 ? 0 : GwPlayerConf[work->playerNo].comDif;
    }
    work9994 = fn_1_AC08();
    work0 = fn_1_AC30(0);
    work0->unk30 = lbl_1_bss_8;
}

/* ObjectSetup reads the player count through two nested inlines: the mode copy sits in a
   stack slot, and the extra nesting level puts it below fn_1_9CF4_inline's work9994. */
static inline void M776_PlayerNumSet(s32 mode)
{
    lbl_1_data_A0 = (mode == 1) ? 2 : 1;
}

static inline void M776_SetupStart(void)
{
    M776_PlayerNumSet(GwSystem.masuCapsule[2]);
}

void ObjectSetup(void)
{
    M776_WORK7FE4 *work;
    s32 i;
    s32 cameraBit;

    cameraBit = 1;
    OSReport("****** M776 ObjectSetup *********\n");
    HuAudSndGrpSet(0x69);
    M776_SetupStart();
    cameraBit = (lbl_1_data_A0 == 1) ? 1 : 3;
    lbl_1_bss_40C0 = omInitObjMan(600, 0x2000);
    omGameSysInit(lbl_1_bss_40C0);
    for (i = 0; i < 30; i++) {
        lbl_1_bss_40D4[i].num = 0;
        lbl_1_bss_40D4[i].seNo = -1;
    }
    for (i = 0; i < 4096; i++) {
        lbl_1_bss_54[i] = cos(2.0 * (M_PI * i) / 4096.0);
    }
    Hu3DCameraCreate(cameraBit);
    if (lbl_1_data_A0 == 1) {
        Hu3DCameraPerspectiveSet(cameraBit, 20.0f, 100.0f, 15000.0f, 1.2f);
        Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
        Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    } else {
        Hu3DCameraPerspectiveSet(1, 20.0f, 100.0f, 15000.0f, 0.6f);
        Hu3DCameraViewportSet(1, 0.0f, 0.0f, 320.0f, 480.0f, 0.0f, 1.0f);
        Hu3DCameraScissorSet(1, 0, 0, 319, 480);
        Hu3DCameraPerspectiveSet(2, 20.0f, 100.0f, 15000.0f, 0.6f);
        Hu3DCameraViewportSet(2, 320.0f, 0.0f, 320.0f, 480.0f, 0.0f, 1.0f);
        Hu3DCameraScissorSet(2, 321, 0, 319, 480);
    }
    for (i = 0; i < lbl_1_data_A0; i++) {
        CZoomM[i] = (lbl_1_data_A0 == 1) ? 2700.0f : 2800.0f;
        CenterM[i].x = 0.0f;
        CenterM[i].y = (lbl_1_data_A0 == 1) ? 80.0f : 60.0f;
        CenterM[i].z = 0.0f;
        CRotM[i].x = 0.0f;
        CRotM[i].y = 0.0f;
        CRotM[i].z = 0.0f;
    }
    lbl_1_data_9C = -1;
    MgSeqCreate(&lbl_1_data_B8);
    lbl_1_bss_8 = GWMgRecordGet(13);
    memset(&lbl_1_bss_7A44, 0, sizeof(lbl_1_bss_7A44));
    memset(&lbl_1_bss_74A4, 0, sizeof(lbl_1_bss_74A4));
    fn_1_AB28(lbl_1_data_A0);
    fn_1_9CF4_inline();
    Hu3DLighInit();
    work = fn_1_AC30(0);
    {
        HuVecF pos = { 0.0f, 5000.0f, 0.0f };
        HuVecF dir1 = { 0.125f, -1.0f, -0.6f };
        HuVecF dir2 = { -0.0f, -0.25f, -1.0f };
        HuVecF shadowPos;
        HuVecF shadowUp;
        HuVecF shadowTarget;
        GXColor col = { 0xFF, 0xFF, 0xFF, 0xFF };
        GXColor col2 = { 0xC0, 0xC0, 0xFF, 0xFF };

        lbl_1_bss_40BC = Hu3DGLightCreateV(&pos, (lbl_1_data_A0 == 1 && work->charNo == 6) ? &dir2 : &dir1, &col);
        Hu3DGLightStaticSet(lbl_1_bss_40BC, 1);
        Hu3DGLightInfinitytSet(lbl_1_bss_40BC);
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
    lbl_1_bss_18.unk0 = 0;
    for (i = 0; i < 256; i++) {
        lbl_1_bss_4494[i].no = i;
        lbl_1_bss_4494[i].unkC = -1000.0f;
    }
}

void fn_1_A830(s16 mode, s16 frameNo)
{
    lbl_1_bss_40C8 = omAddObjEx(lbl_1_bss_40C0, 0x65, 0x15, 4, 1, fn_1_9354);
    lbl_1_bss_40CC = omAddObjEx(lbl_1_bss_40C0, 0x7FDA, 0, 0, -1, omOutViewMulti);
    lbl_1_bss_40CC->work[0] = lbl_1_data_A0;
    lbl_1_bss_40D0 = omAddObjEx(lbl_1_bss_40C0, 0x66, 0, 0, -1, fn_1_9CE4);
    MgSeqModeNext();
}

void fn_1_A908(s16 mode, s16 frameNo)
{
    MgSeqModeNext();
    if (lbl_1_bss_4) {
        MgTimerKill(lbl_1_bss_4);
        lbl_1_bss_4 = NULL;
    }
    if (lbl_1_data_9C >= 0) {
        GMesKill(lbl_1_data_9C);
    }
    GMesClose();
    HuAudAllStop();
    omOvlReturnEx(lbl_1_data_B0[0], 1);
}

s32 fn_1_A9A0(char *str, ...)
{
    return 0;
}

float fn_1_A9F4(float x, float y)
{
    return sqrtf(x * x + y * y);
}

void fn_1_AB28(s32 mode)
{
    memset(&lbl_1_bss_7FE4, 0, sizeof(lbl_1_bss_7FE4));
    memset(&lbl_1_bss_99BC, 0, sizeof(lbl_1_bss_99BC));
    fn_1_122F0(mode);
    fn_1_112CC();
    fn_1_1228C();
}

void fn_1_AB84(void)
{
    fn_1_1228C();
}

void fn_1_ABA4(s32 a, float b, float c, s32 d)
{
    fn_1_FC6C(a, b, c, d);
}

void fn_1_ABE4(void)
{
    fn_1_10D0C();
    fn_1_10DEC();
}

M776_WORK9994 *fn_1_AC08(void)
{
    return &lbl_1_bss_9994;
}

M776_WORK99BC *fn_1_AC14(s32 no)
{
    return &lbl_1_bss_99BC[no];
}

M776_WORK7FE4 *fn_1_AC30(s32 no)
{
    return &lbl_1_bss_7FE4[no];
}

void fn_1_AC44(s32 no, s32 *outMode, float *outF, s32 *outVal)
{
    M776_WORK99BC *work;
    s32 total;
    s32 type;
    s32 i;

    work = &lbl_1_bss_99BC[no];
    total = 0;
    for (i = 0; i < 12; i++) {
        total += work->lot[i].weight;
    }
    total = (total * rand8()) / 256;
    for (i = 0; i < 12; i++) {
        total -= work->lot[i].weight;
        if (total < 0) {
            type = work->lot[i].type;
            if (outF) {
                *outF = work->lot[i].unk4;
            }
            if (outMode && outVal) {
                switch (type) {
                    case 1:
                        *outMode = 1;
                        *outVal = (work->unkB248 * rand8()) / 256 + 1;
                        break;
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                        *outMode = 1;
                        *outVal = type - 1;
                        break;
                    case 8:
                        *outMode = 1;
                        *outVal = (rand8() % 2) ? 7 : 8;
                        break;
                    case 9:
                        *outMode = 1;
                        *outVal = 7;
                        break;
                    case 10:
                        *outMode = 1;
                        *outVal = 8;
                        break;
                    case 11:
                        *outMode = 2;
                        *outVal = 0;
                        break;
                    case 12:
                        *outMode = 3;
                        *outVal = 0;
                        break;
                }
            }
            return;
        }
    }
}

void fn_1_FC6C(s32 no, float stick, float c, s32 btn)
{
    M776_WORK7FE4 *works[4];
    s32 i;
    M776_WORK7FE4 *player;
    M776_WORK99BC *work;
    s32 mode2;
    for (i = 0; i < lbl_1_bss_9994.num; i++) {
        works[i] = &lbl_1_bss_7FE4[i];
    }
    if (lbl_1_bss_9994.mode == 2 || lbl_1_bss_9994.mode == 3
        || (lbl_1_bss_9994.mode == 1 && lbl_1_bss_9994.num == 1 && lbl_1_bss_7FE4[0].unk3C > 0)) {
        player = works[no];
        work = &lbl_1_bss_99BC[no];
        mode2 = lbl_1_bss_9994.mode == 2;
        if (player->padNo == -1) {
            float dist[180] = { 0.0f };
            s32 entNo[180] = { 0 };
            float score[180] = { 0.0f };
            if (player->padNo == -1) {
                btn = 0;
                c = stick = btn;
            }
            if (work->cur) {
                float best = -1000000.0f;
                s32 bestNo = -1;
                s32 holdMax[4] = { 300, 300, 70, 45 };
                s32 delay[4] = { 40, 30, 15, 2 };
                float thresh[4] = { 0.35f, 0.4f, 0.5f, 0.6f };
                float gain[4] = { 0.5f, 0.75f, 1.0f, 1.0f };
                s32 dif;
                s32 j;
                M776_ENT *ent;
                dif = (player->padNo == -1) ? player->comDif : 3;
                for (i = 0; i < 256; i++) {
                    ent = &work->ent[i];
                    if (ent && ent->active && ent->unk2C < 80 && ent->unk98 > 0) {
                        float len = sqrtf(ent->a * ent->a + ent->b * ent->b);
                        float span = 180.0 * (180.0 * (ent->unk18 / (M_PI * len))) / 360.0;
                        float angle = 180.0 * (180.0 * (atan2(ent->a, -ent->b) / M_PI)) / 360.0;
                        for (j = 0; j < 2.0f * span; j++) {
                            s32 k = (j + ((s32)(0.5f + angle) - (s32)(0.5f + span) + 900)) % 180;
                            if (0.0f == dist[k] || len > dist[k]) {
                                dist[k] = len;
                                entNo[k] = i;
                            }
                        }
                    }
                }
                for (i = 0; i < 180; i++) {
                    float weight = 1.0 - fabs(i - 90) / 90.0;
                    float edge;
                    float side;
                    s32 same;
                    s32 near;
                    s32 bonus;
                    s32 group;
                    if (0.0f == dist[i]) {
                        edge = 200.0f;
                    } else {
                        if (2.0f * work->cur->unk18 + (dist[i] + work->ent[entNo[i]].unk18) < work->unkB20C) {
                            edge = 5.0f * (dist[i] - work->unkB208);
                        } else {
                            edge = -5.0f * (dist[i] - work->unkB208) - 500.0f;
                        }
                    }
                    same = 0;
                    near = 0;
                    if (dist[i] > 0.0f && work->cur->unk20) {
                        near = 1;
                    }
                    if (near && work->cur->unk20 == work->ent[entNo[i]].unk20) {
                        same = 1;
                    }
                    bonus = same ? 1800 : 0;
                    side = (weight > thresh[dif]) ? 128.0f * weight : 0.0f;
                    score[i] = 600.0f + (side + bonus) + 5.0f * edge;
                    if (score[i] > best) {
                        best = score[i];
                        bestNo = i;
                    }
                    ((float(*)[180])lbl_1_bss_7A44)[no][i] = score[i];
                    group = (0.0f == dist[i]) ? -1 : work->ent[entNo[i]].unk20;
                    ((s32(*)[180])lbl_1_bss_74A4)[no][i] = group;
                }
                if (player->unk65C == 0) {
                    player->unk65C = 1;
                    player->unk660 = 360.0f * (bestNo / 180.0f) - 180.0f - work->unkB234;
                    player->unk660 += (player->unk660 < -180.0f) ? 360 : ((player->unk660 >= 180.0f) ? -360 : 0);
                    player->unk668 = 0;
                    player->unk664 = 0;
                } else {
                    float target = 360.0f * (bestNo / 180.0f) - 180.0f - work->unkB234;
                    float diff;
                    target += (target < -180.0f) ? 360 : ((target >= 180.0f) ? -360 : 0);
                    diff = target - player->unk660;
                    diff += (diff < -180.0f) ? 360 : ((diff >= 180.0f) ? -360 : 0);
                    if (fabs(diff) < 2.0) {
                        player->unk668++;
                        player->unk664 = 0;
                    } else {
                        player->unk668++;
                        player->unk664++;
                        if (player->unk664 >= 5 && player->unk668 > 20) {
                            player->unk65C = 1;
                            player->unk660 = target;
                            player->unk668 = 0;
                            player->unk664 = 0;
                        }
                    }
                }
                if (player->unk65C != 0 && 0.0f == stick) {
                    float rot = player->unk660 + work->unkB234;
                    float t;
                    s32 wait;
                    rot += (rot < -180.0f) ? 360 : ((rot >= 180.0f) ? -360 : 0);
                    wait = delay[dif];
                    if (player->unk668 < wait) {
                        t = 0.0f;
                    } else {
                        t = (player->unk668 < wait + 5) ? (player->unk668 + 1 - wait) / 6.0f : 1.0f;
                    }
                    stick = 0.25f * (rot / 2.75f) * t;
                    stick = (stick < -1.0f) ? -1.0f : ((stick > 1.0f) ? 1.0f : stick);
                    stick *= gain[dif];
                    if (player->unk668 > holdMax[dif]) {
                        btn = 1;
                        player->unk668 = 0;
                    }
                }
            }
        }
        stick = (stick < -1.0f) ? -1.0f : ((stick > 1.0f) ? 1.0f : stick);
        if (mode2) {
            work->unkB240 -= (work->unkB240 > 0);
        }
        if (player->unk18 == 0 && btn) {
            if (!work->cur) {
                fn_1_B53C(no);
                work->unkB240 = work->unkB244;
            }
            if (mode2) {
                player->unk20 = 3;
            }
            fn_1_BB84(no);
        }
        if (player->unk20 == 1 && !work->cur) {
            work->unkB240 = 0;
            player->unk20 = 0;
        }
        if (work->unkB240 == 0) {
            fn_1_B53C(no);
            work->unkB240 = work->unkB244;
        }
        player->unk18 = btn;
        if (lbl_1_bss_9994.num == 1 && player->unk3C >= 35 && player->unk3C < 40) {
            work->unkB230 += 2.75f * (0.5f + 0.75f * -stick);
        } else {
            work->unkB230 += 2.75f * -stick;
        }
        player->unk20 -= (player->unk20 > 0);
    }
}

void fn_1_10D0C(void)
{
    M776_WORK7FE4 *works[4];
    s32 i;
    s32 j;

    for (i = 0; i < lbl_1_bss_9994.num; i++) {
        works[i] = &lbl_1_bss_7FE4[i];
    }
    lbl_1_bss_749C++;
    lbl_1_bss_749C %= 0xF0000000;
    for (j = 0; j < lbl_1_bss_9994.num2; j++) {
        fn_1_BE94(j);
    }
}

void fn_1_112CC(void)
{
    M776_WORK7FE4 *work;
    s32 i;

    for (i = 0; i < lbl_1_bss_9994.num; i++) {
        work = &lbl_1_bss_7FE4[i];
        memset(work, 0, sizeof(M776_WORK7FE4));
        work->unk14 = 0;
        work->unk3C = (lbl_1_bss_9994.num == 1) ? 0 : 0;
        work->unk2C = 0;
        work->unk30 = 0;
    }
}

void fn_1_1137C(s32 no, float r)
{
    M776_ENT *ent;
    s32 i;
    M776_WORK99BC *work;

    work = &lbl_1_bss_99BC[no];
    for (i = 0; i < 256; i++) {
        ent = &work->ent[i];
        if (ent->active) {
            if (ent->x * ent->x + ent->z * ent->z >= (r - ent->unk18) * (r - ent->unk18)) {
                ent->active = 0;
            }
        }
    }
}

// fn_1_11B34 has this body inlined.
static inline void fn_1_1137C_inline(s32 no, float r)
{
    M776_ENT *ent;
    s32 i;
    M776_WORK99BC *work;

    work = &lbl_1_bss_99BC[no];
    for (i = 0; i < 256; i++) {
        ent = &work->ent[i];
        if (ent->active) {
            if (ent->x * ent->x + ent->z * ent->z >= (r - ent->unk18) * (r - ent->unk18)) {
                ent->active = 0;
            }
        }
    }
}

void fn_1_12228(void)
{
    s32 i;

    memset(&lbl_1_bss_99BC, 0, sizeof(lbl_1_bss_99BC));
    for (i = 0; i < lbl_1_bss_9994.num2; i++) {
        fn_1_11B34(i);
    }
}

void fn_1_1228C(void)
{
    s32 i;

    memset(&lbl_1_bss_99BC, 0, sizeof(lbl_1_bss_99BC));
    for (i = 0; i < lbl_1_bss_9994.num2; i++) {
        fn_1_11B34(i);
    }
}

void fn_1_122F0(s32 num)
{
    memset(&lbl_1_bss_9994, 0, sizeof(lbl_1_bss_9994));
    lbl_1_bss_9994.unk14 = -1;
    lbl_1_bss_9994.num2 = num;
    lbl_1_bss_9994.num = num;
    lbl_1_bss_9994.unk20 = 1;
}

float fn_1_12364(float x)
{
    return cos(x);
}

float fn_1_12390(float x)
{
    return sin(x);
}

float fn_1_123BC(float x)
{
    volatile float y;

    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}

void fn_1_B8A8(s32 no, M776_ENT *ent)
{
    M776_ENT *other;
    M776_ENT *best;
    s32 i;
    M776_WORK99BC *work;
    float d;
    float rr;

    work = &lbl_1_bss_99BC[no];
    best = NULL;
    if (!ent || ent->active == 0) {
        return;
    }
    for (i = 0; i < 256; i++) {
        other = &work->ent[i];
        if (other != ent && other->active && other->b >= 0.0f && ent->a - ent->unk18 - other->unk18 - M776_EPS < other->a
            && other->a < ent->a + ent->unk18 + other->unk18 + M776_EPS) {
            if (!best || best->b < other->b) {
                best = other;
            }
        }
    }
    if (best && ent->b < best->b) {
        d = best->a - ent->a;
        rr = best->unk18 + ent->unk18 + M776_EPS;
        d = d * d;
        rr = rr * rr;
        ent->b = best->b + sqrtf(rr - d);
    }
    ent->x = work->rotSin * ent->a + work->rotCos * ent->b;
    ent->z = -work->rotCos * ent->a + work->rotSin * ent->b;
}

void fn_1_BB84(s32 no)
{
    M776_ENT *ent;
    M776_ENT *other;
    M776_WORK99BC *work;
    M776_ENT *best;
    s32 i;
    float d;
    float rr;

    work = &lbl_1_bss_99BC[no];
    ent = work->cur;
    best = NULL;
    if (!ent || ent->active == 0) {
        return;
    }
    for (i = 0; i < 256; i++) {
        other = &work->ent[i];
        if (other != ent && other->active && ent->b > other->b && other->b >= 0.0f && ent->a - ent->unk18 - other->unk18 - M776_EPS < other->a
            && other->a < ent->a + ent->unk18 + other->unk18 + M776_EPS) {
            if (!best || best->b < other->b) {
                best = other;
            }
        }
    }
    if (best) {
        d = best->a - ent->a;
        rr = best->unk18 + ent->unk18 + M776_EPS;
        d = d * d;
        rr = rr * rr;
        ent->b = best->b + sqrtf(rr - d);
    } else {
        ent->b = M776_EPS + work->unkB208;
    }
    ent->x = work->rotSin * ent->a + work->rotCos * ent->b;
    ent->z = -work->rotCos * ent->a + work->rotSin * ent->b;
    ent->unk14 = work->unkB224;
}

void fn_1_BE94(s32 no)
{
    M776_ENT *fall[256];
    M776_ENT *stk[256];
    s32 stkIdx[256];
    M776_ENT *group[256];
    s32 visited[256] = { 0 };
    M776_ENT *stk2[256];
    s32 stkIdx2[256];
    float dist[256] = { 0 };
    s32 lnk[2][256] = { 0 };
    M776_ENT *bestList[256];
    M776_LEVELEV ev[3] = { { 2, 0.0f, 0, 0, 1.7f }, { 2, 3.4f, -6, 0, 1.7f }, { 2, 6.8f, -12, 0, 1.7f } };
    M776_WORK9994 *sys;
    M776_WORK99BC *work;
    M776_WORK7FE4 *player;
    M776_ENT *ent;
    M776_ENT *ent2;
    M776_ENT *e;
    M776_ENT *c;
    M776_HIST *hist;
    M776_WORK99BC *other;
    M776_WORK7FE4 *otherPlayer;
    M776_SCORE *sc;
    M776_QUEUE *qe;
    M776_ENT *prevCur;
    s32 nFall;
    s32 nBest;
    s32 bestVal;
    s32 i;
    s32 j;
    s32 k;
    s32 q;
    s32 m;
    s32 head;
    s32 tail;
    s32 p;
    s32 depth;
    s32 cnt;
    s32 nGroup;
    s32 maxT;
    s32 minT;
    s32 bonus;
    s32 hi;
    s32 found;
    s32 prevB210;
    s32 sum;
    s32 lv;
    s32 prevLv;
    s32 big;
    u8 prev31;
    float sx;
    float sz;
    float f20;
    float rad;
    float rad2;
    float lenSq;
    float inv;
    float dx;
    float dz;
    float rsum;
    float rmin;
    float rmax;
    float dAng;
    float cosD;
    float sinD;
    float px;
    float pz;
    float limSq;
    float r;
    float pos;
    float ang;

    sys = &lbl_1_bss_9994;
    work = &lbl_1_bss_99BC[no];
    player = &lbl_1_bss_7FE4[no];
    nFall = 0;
    nBest = 0;
    bestVal = 0;
    prevCur = work->cur;
    for (i = 0; i < 256; i++) {
        ent = &work->ent[i];
        if (!ent || !ent->active) {
            continue;
        }
        ent->unkA8 -= (ent->unkA8 > 0);
        big = lbl_1_bss_9994.mode == 3 && player->unk3C < 99 && player->unk3C % 5 == 4 && sys->time >= 45;
        ent->unkAC += big ? -0.022222223f : 0.03125f;
        ent->unkAC = (ent->unkAC < 0.0f) ? 0.0f : ((ent->unkAC > 1.0f) ? 1.0f : ent->unkAC);
        if (ent->unk2C != 0 && ++ent->unk2C >= 90) {
            if (ent->unkA0 == 0) {
                if (ent->active == 2) {
                    fn_1_2130(0x1B, no, ent->x * 0.03125f);
                }
                if (sys->num == 2 && ent->active == 3 && ent->unkA0 == 0 && player->histHead != (player->histTail + 1) % 32) {
                    hist = &player->hist[player->histTail];
                    other = &lbl_1_bss_99BC[1 - no];
                    otherPlayer = &lbl_1_bss_7FE4[1 - no];
                    f20 = 0.0f;
                    if (other->head != other->tail) {
                        for (k = 0, q = other->head; k < 5 && q != other->tail; k++, q = (q + 1) % 32) {
                            f20 += 2.0f * other->queue[q].r;
                        }
                    }
                    hist->x = ent->a;
                    hist->y = ent->b;
                    hist->ofsX = f20 + ent->unk18;
                    hist->ofsY = 0;
                    hist->time = 0;
                    hist->type = ent->active;
                    hist->val = ent->unk20;
                    hist->scale = ent->unk18;
                    hist->count = (ent->unkA4 + 1 > 9) ? 9 : ent->unkA4 + 1;
                    player->histTail = (player->histTail + 1) % 32;
                    fn_1_2130(0x1A, no, hist->x * 0.03125f);
                }
                ent->active = 0;
            } else {
                ent->unk2C = 0;
            }
        }
        if (ent && ent->active) {
            ent->unk94 += (ent->unk94 > 0 && ent->unk94 < 0x7FFFFFFF);
            ent->unk98 += (ent->unk98 > 0 && ent->unk98 < 0x7FFF) ? 1 : 0;
            ent->unk9D = 0;
            if (ent->unk94 != 0 && (nBest == 0 || bestVal <= ent->unk94)) {
                nBest = (bestVal != ent->unk94) ? 0 : nBest;
                bestVal = ent->unk94;
                bestList[nBest] = ent;
                nBest++;
            }
        }
    }
    work->cur = NULL;
    for (i = 0; i < nBest; i++) {
        e = bestList[i];
        e->unk9D = 1;
        work->cur = e;
    }
    if (!work->cur || prevCur != work->cur) {
        player->unk65C = 0;
    }
    for (i = 0; i < 256; i++) {
        ent = &work->ent[i];
        if (!ent || !ent->active) {
            continue;
        }
        rmax = work->unkB208 + ent->unk18;
        rmin = M776_EPS + (work->unkB208 + ent->unk18);
        if (ent->unk30 == 0) {
            ent->unk14 += work->unkB228;
        }
        ent->unk5C = 0;
        ent->unk88 = 0;
        ent->unk14 = (ent->unk14 > work->unkB224) ? work->unkB224 : ((ent->unk14 < -work->unkB224) ? -work->unkB224 : ent->unk14);
        inv = 1.0f / fn_1_123BC(ent->x * ent->x + ent->z * ent->z);
        ent->x = ent->x + -ent->unk14 * (ent->x * inv);
        ent->z = ent->z + -ent->unk14 * (ent->z * inv);
        inv = ent->x * ent->x + ent->z * ent->z;
        if (inv <= rmax * rmax) {
            if (inv <= 0.0f) {
                ent->x = 0.125f;
                ent->z = 0.0f;
                inv = ent->x * ent->x + ent->z * ent->z;
            }
            if (inv < rmin * rmin) {
                inv = 1.0f / fn_1_123BC(inv);
                ent->x = inv * (ent->x * rmin);
                ent->z = inv * (ent->z * rmin);
            }
            ent->unk14 = 0.0f;
            ent->unk94 = 0;
            if (ent->unk98 == 0) {
                fn_1_2130(2, no, ent->x * 0.03125f);
            }
            ent->unk98 = (ent->unk98 == 0) ? 1 : ent->unk98;
            ent->link[ent->unk5C] = NULL;
            ent->unk5C++;
            fall[nFall] = ent;
            nFall++;
        }
    }
    head = -1;
    tail = -1;
    for (i = 0; i < 256; i++) {
        e = &work->ent[i];
        lnk[1][i] = -1;
        lnk[0][i] = -1;
        if (e && e->active) {
            dist[i] = e->x * e->x + e->z * e->z;
        }
    }
    for (i = 0; i < 256; i++) {
        e = &work->ent[i];
        if (!e || !e->active) {
            continue;
        }
        if (head == -1) {
            head = tail = i;
            continue;
        }
        for (k = head, p = -1; k != -1 && dist[i] > dist[k]; p = k, k = lnk[1][k]) { }
        if (k != -1) {
            lnk[1][i] = k;
            lnk[0][i] = lnk[0][k];
            if (lnk[0][k] != -1) {
                lnk[1][lnk[0][k]] = i;
            }
            lnk[0][k] = i;
            if (lnk[0][i] == -1) {
                head = i;
            }
        } else {
            lnk[1][i] = -1;
            lnk[0][i] = p;
            if (p != -1) {
                lnk[1][p] = i;
            }
        }
        if (lnk[1][i] == -1) {
            tail = i;
        }
    }
    for (i = tail; i != -1; i = lnk[0][i]) {
        ent = &work->ent[i];
        if (!ent || !ent->active) {
            continue;
        }
        for (k = i; k != -1; k = lnk[0][k]) {
            ent2 = &work->ent[k];
            if (i == k || !ent2 || !ent2->active) {
                continue;
            }
            if (ent->x == ent2->x && ent->z == ent2->z) {
                ent2->z += 0.001f;
            }
            dx = ent2->x - ent->x;
            dz = ent2->z - ent->z;
            rsum = ent->unk18 + ent2->unk18;
            rmin = M776_EPS + rsum;
            rmax = 0.0625f + rsum;
            lenSq = dx * dx + dz * dz;
            if (!(lenSq <= rmax * rmax)) {
                continue;
            }
            if (lenSq <= rsum * rsum) {
                inv = 1.0f / fn_1_123BC(lenSq);
                if (lenSq < rmin * rmin) {
                    if (ent->x * ent->x + ent->z * ent->z < ent2->x * ent2->x + ent2->z * ent2->z) {
                        ent2->x = ent->x + rmin * (dx * inv);
                        ent2->z = ent->z + rmin * (dz * inv);
                    } else {
                        ent->x = ent2->x - rmin * (dx * inv);
                        ent->z = ent2->z - rmin * (dz * inv);
                    }
                }
                if (ent->unk94 == 0 || ent2->unk94 == 0) {
                    if (ent2 && ent->unk5C < 10) {
                        ent->link[ent->unk5C] = ent2;
                        ent->unk5C++;
                    }
                    if (ent && ent2->unk5C < 10) {
                        ent2->link[ent2->unk5C] = ent;
                        ent2->unk5C++;
                    }
                    if ((ent->unk94 || ent->unk9F) && ent->active == 1 && ent2->active == 1 && (ent2->unk20 == 8 || ent2->unk20 == 7)) {
                        ent2->unk33 = 1;
                    }
                    if ((ent2->unk94 || ent2->unk9F) && ent2->active == 1 && ent->active == 1 && (ent->unk20 == 8 || ent->unk20 == 7)) {
                        ent->unk33 = 1;
                    }
                    if (ent2->active == 2 && ent->active != 2 && ent2->unk2C == 0 && ent->unk98 <= 6 && ent->active != 0 && ent->unk9E == 1) {
                        ent2->unk33 = 1;
                        ent->unk9E = 0;
                    }
                    if (ent->active == 2 && ent2->active != 2 && ent->unk2C == 0 && ent2->unk98 <= 4 && ent2->active != 0 && ent2->unk9E == 1) {
                        ent->unk33 = 1;
                        ent2->unk9E = 0;
                    }
                    ent->unk94 = 0;
                    if (ent->unk98 == 0) {
                        fn_1_2130(2, no, ent->x * 0.03125f);
                        ent->unk98 = 1;
                    }
                    ent2->unk94 = 0;
                    if (ent2->unk98 == 0) {
                        fn_1_2130(2, no, ent->x * 0.03125f);
                        ent2->unk98 = 1;
                    }
                    ent->unk9F = 0;
                    ent2->unk9F = 0;
                }
            }
            if (ent && ent2->active == 1 && ent2->unk20 == ent->unk20 && ent2->unk88 < 10 && ent->unk94 == 0 && ent2->unk94 == 0
                && (sys->mode == 3 || (ent->unkAC > 0.2f && ent2->unkAC > 0.2f))) {
                ent2->link2[ent2->unk88] = ent;
                ent2->unk88++;
            }
            if (ent2 && ent->active == 1 && ent->unk20 == ent2->unk20 && ent->unk88 < 10 && ent->unk94 == 0 && ent2->unk94 == 0
                && (sys->mode == 3 || (ent->unkAC > 0.2f && ent2->unkAC > 0.2f))) {
                ent->link2[ent->unk88] = ent2;
                ent->unk88++;
            }
        }
    }
    for (i = 0; i < 256; i++) {
        e = &work->ent[i];
        if (!e || !e->active) {
            continue;
        }
        e->unk30 = 0;
        e->unk8C = 0;
        if (!e->unk33) {
            continue;
        }
        if (e->active == 1 && e->unk20 == 8) {
            e->unk20 = 7;
            fn_1_2130(0x1D, no, e->x * 0.03125f);
        } else if (e->active == 1 && e->unk20 == 7) {
            e->unk20 = 8;
            fn_1_2130(0x1D, no, e->x * 0.03125f);
        } else if (e->active == 2) {
            e->unk2C = 0x58;
            if (e->unkA0 > 1) {
                fn_1_2130(0x1C, no, e->x * 0.03125f);
            }
            e->unkA0 -= (e->unkA0 > 0);
            e->unkA8 = 10;
        }
        e->unk33 = 0;
    }
    depth = 0;
    for (j = 0; j < nFall; j++) {
        depth = 0;
        stk2[depth] = fall[j];
        stkIdx2[depth] = 0;
        stk2[depth]->unk30 = 1;
        while (depth >= 0) {
            c = stk2[depth];
            if (c->unk5C <= stkIdx2[depth]) {
                depth--;
                if (depth >= 0) {
                    stkIdx2[depth]++;
                }
            } else if (!c->link[stkIdx2[depth]] || !c->link[stkIdx2[depth]]->active || c->link[stkIdx2[depth]]->unk30) {
                stkIdx2[depth]++;
            } else {
                stk2[depth + 1] = c->link[stkIdx2[depth]];
                stkIdx2[depth + 1] = 0;
                depth++;
                c = stk2[depth];
                c->unk30 = 1;
            }
        }
    }
    for (i = 0; i < 256; i++) {
        e = &work->ent[i];
        cnt = 0;
        sx = 0.0f;
        sz = 0.0f;
        nGroup = 0;
        depth = 0;
        maxT = -1;
        minT = -1;
        bonus = 0;
        if (!e || !e->active || e->active != 1 || visited[i]) {
            continue;
        }
        depth = 0;
        stk[depth] = e;
        stkIdx[depth] = 0;
        group[nGroup] = e;
        nGroup++;
        cnt = 1;
        sx = e->a;
        sz = e->b;
        while (depth >= 0) {
            c = stk[depth];
            if (c->unk88 <= stkIdx[depth]) {
                depth--;
                if (depth >= 0) {
                    stkIdx[depth]++;
                }
            } else if (!c->link2[stkIdx[depth]] || !c->link2[stkIdx[depth]]->active || visited[c->link2[stkIdx[depth]]->no]) {
                stkIdx[depth]++;
            } else {
                stk[depth + 1] = c->link2[stkIdx[depth]];
                stkIdx[depth + 1] = 0;
                depth++;
                c = stk[depth];
                visited[c->no] = 1;
                group[nGroup] = c;
                nGroup++;
                cnt++;
                sx += c->a;
                sz += c->b;
                minT = (minT == -1 || minT >= c->unk2C) ? c->unk2C : minT;
                maxT = (maxT == -1 || maxT <= c->unk2C) ? c->unk2C : maxT;
                if (!visited[e->no]) {
                    minT = (minT == -1 || minT >= e->unk2C) ? e->unk2C : minT;
                    maxT = (maxT == -1 || maxT <= e->unk2C) ? e->unk2C : maxT;
                    visited[e->no] = 1;
                }
            }
        }
        visited[e->no] = 1;
        for (j = 0; j < nGroup; j++) {
            c = group[j];
            c->unk2C = (cnt >= 5 && maxT == 0) ? 1 : ((maxT == -1) ? c->unk2C : ((maxT == 0) ? c->unk2C : maxT));
            c->unk8C = cnt;
            c->unk94 = c->unk2C ? 0 : c->unk94;
            bonus += (c->unk2C == 1 && (!c->unk9C || (c->unkA8 < 10 && c->unkA0 > 0))) ? 1 : 0;
            if (c->unk2C == 1 && c->unkA8 < 10) {
                if (c->unkA0 > 1) {
                    fn_1_2130(0x1C, no, c->x * 0.03125f);
                }
                c->unkA0 -= (c->unkA0 > 0);
                c->unkA8 = 10;
            }
        }
        if (cnt >= 5) {
            bonus -= (minT == 0) ? 4 : 0;
        }
        if (cnt >= 5 && maxT == 0) {
            hi = -1;
            omVibrate(player->playerNo, 5, 5, 0);
            while (bonus > 0) {
                player->unk40 += bonus;
                bonus = 0;
                if (player->unk40 > 10) {
                    bonus = player->unk40 + bonus - 10;
                    player->unk40 = 10;
                }
                player->unk44 = ((sys->num == 1) ? player->unk3C / 2 : 0) + 210;
                hi = (hi == -1 || hi <= player->unk40 - 1) ? player->unk40 - 1 : hi;
                if (sys->num == 1) {
                    player->unk2C += player->unk40 * 10;
                    player->unk2C = ((u32)player->unk2C > 999999) ? 999999 : player->unk2C;
                    player->unk30 = ((u32)player->unk2C > (u32)player->unk30) ? player->unk2C : player->unk30;
                    k = (player->unk1CC + 15) % 16;
                    if (player->unk1C8 != player->unk1CC && player->score[k].type == 1) {
                        player->score[k].type = 3;
                        player->score[k].time = 0;
                    }
                    k = player->unk1CC;
                    player->score[k].type = (player->unk40 != 10) ? 1 : 2;
                    player->score[k].val = player->unk40 * 10;
                    player->score[k].time = 0;
                    player->score[k].x = sx / cnt;
                    player->score[k].y = sz / cnt + ((player->score[k].type == 2) ? 4 : 0);
                    player->score[k].scale = 1.0f;
                    player->unk1CC++;
                    player->unk1CC %= 16;
                    player->unk1C8 += (player->unk1C8 == player->unk1CC) ? 1 : 0;
                    player->unk1C8 %= 16;
                }
                if (player->unk40 == 10) {
                    player->unk40 = 0;
                    player->unk44 = 0;
                }
            }
            fn_1_2130(hi + 3, no, (sx / cnt) * 0.03125f);
        }
        bonus = 0;
    }
    for (i = 0; i < 256; i++) {
        e = &work->ent[i];
        found = 0;
        if (!e || !e->active || e->active != 3) {
            continue;
        }
        for (j = 0; j < e->unk5C; j++) {
            c = e->link[j];
            if (c && c->active == 1 && c->unk2C == 1) {
                found = 1;
            }
        }
        if (found) {
            e->unk2C = 0x5A;
            if (e->unkA0 > 1) {
                fn_1_2130(0x1C, no, e->x * 0.03125f);
            }
            e->unkA0 -= (e->unkA0 > 0);
            e->unkA8 = 10;
        }
    }
    dAng = work->unkB230;
    work->unkB234 += work->unkB230;
    work->unkB234 += (work->unkB234 < -180.0f) ? 360 : ((work->unkB234 >= 180.0f) ? -360 : 0);
    work->unkB230 = 0.0f;
    work->rotCos = fn_1_12390(3.141592653589793 * work->unkB234 / 180.0);
    work->rotSin = fn_1_12364(3.141592653589793 * work->unkB234 / 180.0);
    sinD = fn_1_12390(3.141592653589793 * -dAng / 180.0);
    cosD = fn_1_12364(3.141592653589793 * -dAng / 180.0);
    for (i = 0; i < 256; i++) {
        e = &work->ent[i];
        if (!e || !e->active) {
            continue;
        }
        if (e->unk2C && !e->unk9C && !e->unkA0) {
            e->unk9C = 1;
            if (e->active == 1 || e->active == 3) {
                player->unk28++;
            }
        }
        if (!e->unk30) {
            px = e->x;
            pz = e->z;
            e->x = cosD * px - sinD * pz;
            e->z = sinD * px + cosD * pz;
        } else {
            e->unk90 += dAng;
        }
        e->a = work->rotSin * e->x - work->rotCos * e->z;
        e->b = work->rotCos * e->x + work->rotSin * e->z;
    }
    limSq = work->unkB20C * work->unkB20C;
    prevB210 = work->unkB210;
    work->unkB210 = 0;
    for (i = 0; i < 256; i++) {
        e = &work->ent[i];
        prev31 = e->unk31;
        if (!e || !e->active) {
            continue;
        }
        if (!e->unk94 && !e->unk9F && !e->unk2C && e->x * e->x + e->z * e->z > (limSq - e->unk18 * e->unk18) - 2.0f * (work->unkB20C * e->unk18)) {
            if (e->unk31 || e->unk32 > 5) {
                work->unkB210++;
                e->unk31 += (e->unk31 < 255) ? 1 : 0;
            }
            e->unk32 = 0;
        } else {
            e->unk31 = 0;
            e->unk32 += (e->unk32 < (u8)255);
        }
    }
    work->unkB210 = (work->unkB210 > 10) ? 10 : work->unkB210;
    work->unkB214 = (prevB210 != work->unkB210) ? 0 : work->unkB214 + 1;
    work->unkB218 = (prevB210 < work->unkB210) ? 0 : work->unkB218 + 1;
    if (work->unkB210 > 0 && work->unkB218 == 1) {
        fn_1_2130(work->unkB210 + 12, no, 0.0f);
        if (work->unkB210 > 5) {
            omVibrate(player->playerNo, 6, 2, 1);
        }
    }
    player->unk44 -= (player->unk44 > 0) ? 1 : 0;
    if (sys->num == 1 && player->unk40 && !player->unk44 && player->score[(player->unk1CC + 15) % 16].type == 1) {
        player->score[(player->unk1CC + 15) % 16].type = 0;
    }
    player->unk40 = (player->unk44 == 0) ? 0 : player->unk40;
    if (sys->num == 1) {
        for (k = player->unk1C8; k != player->unk1CC; k = (k + 1) % 16) {
            sc = &player->score[k];
            if (sc->type) {
                sc->time++;
                sc->y += (sc->type == 2) ? 0.1f : 0.05f;
                sc->scale = (sc->type == 1) ? (float)((sc->time < player->unk3C / 2 + 150) ? 1 : sc->time % 2)
                                            : ((sc->type == 2) ? 2.0f * (1.0f - sc->time / 120.0f) : ((sc->type == 3) ? 0.6f * (1.0f - sc->time / 6.0f) : 0.0f));
                sc->scale = (sc->scale < 0.0f) ? 0.0f : ((sc->scale > 1.0f) ? 1.0f : sc->scale);
                if ((sc->type == 1 && sc->time >= player->unk3C / 2 + 218) || (sc->type == 2 && sc->time >= 120) || (sc->type == 3 && sc->time >= 6)) {
                    sc->type = 0;
                }
            }
            if (sc->type == 0 && k == player->unk1C8 && player->unk1C8 != player->unk1CC) {
                player->unk1C8++;
                player->unk1C8 %= 16;
            }
        }
    }
    if (sys->num == 2) {
        for (k = player->histHead; k != player->histTail; k = (k + 1) % 32) {
            hist = &player->hist[k];
            if (hist->type) {
                if (hist->time >= 30) {
                    other = &lbl_1_bss_99BC[1 - no];
                    otherPlayer = &lbl_1_bss_7FE4[1 - no];
                    if (other->head != other->tail) {
                        for (j = 0, q = other->head; j < 4; j++) {
                            if ((q + 1) % 32 == other->tail) {
                                break;
                            }
                            q++;
                            q %= 32;
                        }
                        m = (other->tail + 30) % 32;
                        while (1) {
                            memcpy(&other->queue[(m + 1) % 32], &other->queue[m], sizeof(M776_QUEUE));
                            if (m == q) {
                                break;
                            }
                            m--;
                            m += (m < 0) ? 32 : 0;
                        }
                        qe = &other->queue[q];
                        qe->r = hist->scale;
                        qe->active = hist->type;
                        qe->unk8 = hist->val;
                        qe->unkC = hist->count;
                    }
                    hist->type = 0;
                } else {
                    hist->time++;
                }
            }
            if (hist->type == 0 && k == player->histHead && player->histHead != player->histTail) {
                player->histHead++;
                player->histHead %= 32;
            }
        }
    }
    work->unkB258 = work->unkB24C * (1.0f - work->unkB254) + work->unkB250 * work->unkB254;
    work->unkB254 += 0.5f / (work->unkB250 - work->unkB24C);
    work->unkB254 = (work->unkB254 > 1.0f) ? 1.0f : work->unkB254;
    work->unkB258 = (work->unkB24C * (1.0f - work->unkB254) + work->unkB250 * work->unkB254) - work->unkB258;
    player->unk38 -= ((u32)player->unk38 >= 10) ? 10 : 0;
    if (sys->num == 1 && player->unk3C >= 85 && player->unk3C < 90) {
        for (i = 0; i < 3; i++) {
            r = ev[i].f10;
            pos = ev[i].f4 + ((ev[i].f4 >= 0.0f) ? work->unkB208 + r : work->unkB20C - r);
            fn_1_11424(no, 2.0 * (3.141592653589793 * pos) / (2.0f * r) + ev[i].i8, ev[i].iC, r, pos, 11.25f * i);
        }
    }
    if (sys->num == 1 && ((player->unk3C >= 80 && player->unk3C < 85) || (player->unk3C >= 95 && player->unk3C < 100)) && sys->mode == 2
        && sys->time % (((player->unk3C < 95) ? 2 : 5) * 60) == 45) {
        for (i = 0; i < 256; i++) {
            e = &work->ent[i];
            if (e->active) {
                continue;
            }
            ang = (player->unk3C < 95) ? 30.0f + rand8() * 300 / 255.0f : 30.0f + rand8() * 300 / 255.0f;
            memset(e, 0, sizeof(M776_ENT));
            e->no = i;
            e->a = (work->baseB - 2.0f) * -fn_1_12390(3.141592653589793 * ang / 180.0);
            e->b = (work->baseB - 2.0f) * fn_1_12364(3.141592653589793 * ang / 180.0);
            e->x = work->rotSin * e->a + work->rotCos * e->b;
            e->z = -work->rotCos * e->a + work->rotSin * e->b;
            e->unk14 = -work->unkB224 * 0.5f;
            e->active = 1;
            if (player->unk3C < 95) {
                fn_1_AC44(no, &e->active, &e->unk18, &e->unk20);
                e->unk18 = 1.6f;
                e->unk20 = rand8() * work->unkB248 / 256 + 1;
                e->unkA4 = e->unkA0 = 0;
            } else {
                e->unk18 = 2.1f;
                e->unk20 = (rand8() % 2) ? 8 : 7;
                e->unkA4 = e->unkA0 = 2;
            }
            e->unk24 = 0;
            e->unk28 = 0;
            e->unk2C = 0;
            e->unk30 = 0;
            e->unk5C = 0;
            e->unk88 = 0;
            e->unk90 = 0.0f;
            e->unk94 = 0;
            e->unk98 = 32;
            e->unkAC = 0.0f;
            e->unk32 = 255;
            e->unk9E = 1;
            e->unk33 = 0;
            e->unk9F = 1;
            fn_1_2130(1, no, 0.0f);
            break;
        }
    }
    if (sys->num == 2 && no == 1) {
        sum = lbl_1_bss_99BC[0].unkB210 + lbl_1_bss_99BC[1].unkB210;
        sys->unk1C = sys->unk18;
        sys->unk18 = sys->unk18 + ((lbl_1_bss_7FE4[0].unk28 + lbl_1_bss_7FE4[1].unk28) * ((sum >= 20) ? 40 : 60 - sum)) / 60.0f;
        lbl_1_bss_7FE4[0].unk28 = lbl_1_bss_7FE4[1].unk28 = 0;
        if (no == 1) {
            prevLv = sys->unk1C / 15.0f;
            lv = sys->unk18 / 15.0f;
            if (prevLv != lv) {
                for (j = 0; j < 2; j++) {
                    other = &lbl_1_bss_99BC[j];
                    otherPlayer = &lbl_1_bss_7FE4[j];
                    switch (lv) {
                        case 4:
                            other->unkB248 = 4;
                            break;
                    }
                    other->unkB244 = (lv < 10) ? 80.0f - lv * 25 / 10.0f
                                               : ((lv < 20) ? 55.0f - (lv - 10) * 15 / 10.0f
                                                            : ((lv < 30) ? 40.0f - (lv - 20) * 15 / 10.0f : ((lv < 40) ? 35.0f - (lv - 30) * 10 / 10.0f : 25.0f)));
                    if (other->tail == other->head) {
                        continue;
                    }
                    if ((lv <= 6 && lv % 1 == 0) || (lv <= 12 && lv % 2 == 0) || (lv > 12 && lv % 3 == 0)) {
                        qe = &other->queue[(other->tail + 31) % 32];
                        qe->r = 2.1f + ((lv == 4) ? 1.0f : lv / 24.0f);
                        qe->active = 3;
                        qe->unk8 = 0;
                        qe->unkC = 1;
                    }
                }
            }
        }
    }
    work->unkB2F8 += 3.0f * ((work->unkB210 >= 10) ? 1.0f + ((work->unkB214 < 60) ? 1.0f : ((work->unkB214 > 120) ? 0.5f : 0.5f + 0.5f * (1.0f - (work->unkB214 / 60.0f - 1.0f)))) : 1.0f);
    work->unkB2F8 -= (work->unkB2F8 >= 360.0f) ? 360 : 0;
}

// Copies of fn_1_12364 and fn_1_12390 that fn_1_11424 has inlined.
static inline float fn_1_12364_inline(float x)
{
    return cos(x);
}

static inline float fn_1_12390_inline(float x)
{
    return sin(x);
}

void fn_1_AE2C(s32 no)
{
    M776_WORK99BC *work;
    M776_WORK7FE4 *player;
    M776_QUEUE *q;

    work = &lbl_1_bss_99BC[no];
    player = &lbl_1_bss_7FE4[no];
    if ((work->tail + 1) % 32 != work->head) {
        q = &work->queue[work->tail];
        fn_1_AC44(no, &q->active, &q->r, &q->unk8);
        q->unkC = (q->active != 3 && !(lbl_1_bss_9994.num == 1 && q->active == 2 && player->unk3C >= 40 && player->unk3C < 45)) ? 0.0f : M776_RANDVAL(work);
        if (lbl_1_bss_9994.num == 1) {
            if (player->unk3C >= 45 && player->unk3C < 50 && work->unkB2F4 % 6 == 3) {
                q->r = 2.1f;
                q->unkC = M776_RANDVAL(work);
            }
            if ((player->unk3C >= 65 && player->unk3C < 70) || (player->unk3C >= 90 && player->unk3C < 95)) {
                q->r = 2.0f;
                q->unkC = M776_RANDVAL(work);
            }
            if (player->unk3C >= 55 && player->unk3C < 60 && q->active == 2) {
                q->unkC = M776_RANDVAL(work);
            }
            if (player->unk3C >= 70 && player->unk3C < 75) {
                s32 tbl[6] = { 1, 2, 3, 4, 6, 5 };

                q->unk8 = tbl[work->unkB2F4 % 6];
            }
        }
        work->tail++;
        work->tail %= 32;
        work->unkB2F4++;
    }
}

void fn_1_B53C(s32 no)
{
    M776_ENT *ent;
    M776_WORK99BC *work;
    M776_QUEUE *q;
    s32 i;

    work = &lbl_1_bss_99BC[no];
    if (work->tail != work->head) {
        q = &work->queue[work->head];
        for (i = 0; i < 256; i++) {
            ent = &work->ent[i];
            if (ent->active == 0) {
                memset(ent, 0, sizeof(M776_ENT));
                ent->no = i;
                ent->unk18 = q->r;
                ent->x = ent->a = work->baseA + 0.01f * (rand8() / 255.0f - 0.5f);
                ent->z = ent->b = work->baseB + ent->unk18;
                ent->x = work->rotSin * ent->a + work->rotCos * ent->b;
                ent->z = -work->rotCos * ent->a + work->rotSin * ent->b;
                ent->a = work->rotSin * ent->x - work->rotCos * ent->z;
                ent->b = work->rotCos * ent->x + work->rotSin * ent->z;
                ent->unk14 = 0.0f;
                ent->active = q->active;
                ent->unk20 = q->unk8;
                ent->unkA4 = ent->unkA0 = q->unkC;
                ent->unk24 = 0;
                ent->unk28 = 0;
                ent->unk2C = 0;
                ent->unk30 = 0;
                ent->unk5C = 0;
                ent->unk88 = 0;
                ent->unk90 = 0.0f;
                ent->unk94 = 1;
                ent->unk98 = 0;
                ent->unkAC = 1.0f;
                ent->unk32 = 0xFF;
                ent->unk9E = 1;
                ent->unk33 = 0;
                fn_1_2130(1, no, 0.0f);
                if (!work->cur) {
                    work->cur = ent;
                }
                work->unkB24C = work->unkB250 - 2.0f * ent->unk18;
                work->unkB250 = -ent->unk18;
                work->unkB254 = 0.0f;
                fn_1_2130(0, no, 0.0f);
                fn_1_B8A8(no, ent);
                break;
            }
        }
        work->head++;
        work->head %= 32;
        fn_1_AE2C(no);
    }
}

void fn_1_10DEC(void)
{
    M776_WORK99BC *works[2];
    M776_WORK7FE4 *players[2];
    M776_WORK9994 *sys = &lbl_1_bss_9994;
    s32 i;

    for (i = 0; i < 2; i++) {
        works[i] = &lbl_1_bss_99BC[i];
    }
    for (i = 0; i < 2; i++) {
        players[i] = &lbl_1_bss_7FE4[i];
    }
    i = 0;
    switch (sys->mode) {
        case 0:
            sys->mode++;
            sys->time = 0;
            break;
        case 1:
            if (players[i]->unk3C > 0) {
                sys->time += (sys->time < 0x7FFFFFFF);
            }
            if (sys->time >= ((players[i]->unk3C > 0) ? 90 : 150)) {
                sys->mode++;
                sys->time = 0;
            }
            break;
        case 2:
            sys->time += (sys->time < 0x7FFFFFFF);
            if (sys->num == 1 && players[i]->unk28 >= players[i]->unk24) {
                sys->mode = 3;
                sys->time = 0;
                break;
            }
            if (M776_CHK(works[0]) || (sys->num == 2 && M776_CHK(works[1]))) {
                sys->mode = 4;
                sys->time = 0;
                sys->unk14 = (sys->num == 1) ? 4 : (!M776_CHK(works[0]) ? 0 : (!M776_CHK(works[1]) ? 1 : 4));
            }
            break;
        case 3:
            sys->time += (sys->time < 0x7FFFFFFF);
            if (sys->time == 1) {
                fn_1_20F4(0x19, 0);
                omVibrate(players[i]->playerNo, 9, 1, 1);
            }
            if (sys->time >= 90) {
                if (players[i]->unk3C >= (sys->unk24 ? 3 : 99)) {
                    sys->mode = 5;
                    sys->time = 0;
                    sys->unk14 = 0;
                    break;
                }
                players[i]->unk3C += (players[i]->unk3C < 99);
                lbl_1_bss_9994.unk20 = 0;
                if (players[i]->unk3C % 5 == 0) {
                    players[i]->unk34 = players[i]->unk2C;
                }
                fn_1_11B34(i);
                sys->mode = 1;
                sys->time = 0;
            }
            break;
        case 4:
            sys->time += (sys->time < 0x7FFFFFFF);
            break;
        case 5:
            sys->time += (sys->time < 0x7FFFFFFF);
            break;
    }
}

void fn_1_11424(s32 no, s32 count, s32 type, float r, float pos, float ang)
{
    s32 lastVal = -1;
    s32 lastVal2 = -1;
    M776_ENT *ent;
    M776_WORK99BC *work = &lbl_1_bss_99BC[no];
    M776_ENT *other;
    M776_WORK7FE4 *player = &lbl_1_bss_7FE4[no];
    s32 i;
    s32 j;
    s32 n;
    s32 k0;
    s32 k1;
    s32 k2;
    s32 used[256] = { 0 };
    float dist;

    dist = pos;
    dist = (dist < work->unkB208 + r) ? work->unkB208 + r : dist;
    for (i = 0, n = 0; i < 256; i++) {
        ent = &work->ent[i];
        if (ent->active == 0) {
            memset(ent, 0, sizeof(M776_ENT));
            ent->no = i;
            ent->x = dist * fn_1_12390_inline((ang / M_PI / 2.0 + 2.0 * M_PI * n / count));
            ent->z = dist * fn_1_12364_inline((ang / M_PI / 2.0 + 2.0 * M_PI * n / count));
            ent->a = work->rotSin * ent->x - work->rotCos * ent->z;
            ent->b = work->rotCos * ent->x + work->rotSin * ent->z;
            ent->unk18 = r;
            for (j = 0; j < 256; j++) {
                other = &work->ent[j];
                if (i != j && other && other->active && used[j] == 0
                    && (ent->x - other->x) * (ent->x - other->x) + (ent->z - other->z) * (ent->z - other->z)
                        < (ent->unk18 + other->unk18) * (ent->unk18 + other->unk18)) {
                    break;
                }
            }
            if (j == 256) {
                used[i] = 1;
                ent->unk14 = work->unkB224;
                switch (type) {
                    case 0:
                        k0 = 0;
                        do {
                            fn_1_AC44(no, &ent->active, NULL, &ent->unk20);
                            k0++;
                        } while (lastVal == ent->unk20 && k0 < 256);
                        lastVal = ent->unk20;
                        break;
                    case 1:
                        ent->active = 1;
                        k1 = 0;
                        do {
                            ent->unk20 = (work->unkB248 * rand8()) / 256 + 1;
                            k1++;
                        } while (lastVal == ent->unk20 && k1 < 256);
                        lastVal = ent->unk20;
                        break;
                    case 8:
                        ent->active = 1;
                        k2 = 0;
                        do {
                            ent->unk20 = rand8() % 2 + 7;
                            k2++;
                        } while (lastVal == ent->unk20 && lastVal == lastVal2 && k2 < 256);
                        lastVal2 = lastVal;
                        lastVal = ent->unk20;
                        break;
                    case 11:
                        ent->active = 2;
                        ent->unk20 = 0;
                        break;
                    case 12:
                        ent->active = 3;
                        ent->unk20 = 0;
                        ent->unkA0 = ent->unkA4 = (ent->active != 3) ? 0.0f : M776_RANDVAL(work);
                        break;
                }
                ent->unk24 = 0;
                ent->unk28 = 0;
                ent->unk2C = 0;
                ent->unk30 = 0;
                ent->unk5C = 0;
                ent->unk88 = 0;
                ent->unk94 = 0;
                ent->unk98 = 0x20;
                ent->unk33 = 0;
                ent->unk32 = 0xFF;
                ent->unkAC = 0.0f;
                ent->unk9E = 0;
                if (ent->active == 3 && ent->unkA0 == 0) {
                    ent->unkA0 = ent->unkA4 = 1;
                }
                if (player->unk3C >= 40 && player->unk3C < 45 && ent->active == 2) {
                    ent->unkA0 = ent->unkA4 = 1;
                }
                if (player->unk3C >= 55 && player->unk3C < 60 && ent->active == 2) {
                    ent->unkA0 = ent->unkA4 = 1;
                }
            }
            n++;
            if (n >= count) {
                break;
            }
        }
    }
}

void fn_1_11B34(s32 no)
{
    M776_WORK99BC *work;
    const M776_LEVEL *level;
    s32 i;
    M776_WORK7FE4 *player;
    const M776_LEVELEV *ev;
    s32 idx;
    M776_WORK9994 *sys;
    float r;
    float pos;

    sys = &lbl_1_bss_9994;
    work = &lbl_1_bss_99BC[no];
    player = &lbl_1_bss_7FE4[no];
    level = (sys->num == 1) ? &lbl_1_rodata_A1C8[player->unk3C] : lbl_1_rodata_12D88;
    if (sys->unk24 && player->unk3C < 4) {
        level = &lbl_1_rodata_12828[player->unk3C];
    }
    player->unk28 = 0;
    player->unk24 = 50;
    if (player->unk3C % 5 == 0) {
        player->unk40 = player->unk44 = 0;
        player->unk1C8 = player->unk1CC = 0;
    }
    work->lot[0].type = 1;
    work->lot[0].unk4 = 1.0f;
    work->lot[0].weight = 1;
    work->unkB208 = 7.0f;
    work->unkB20C = 10.0f;
    work->baseA = 0.0f;
    work->baseB = 32.0f;
    work->unkB228 = 0.015625f;
    work->unkB224 = 0.25f;
    work->unkB22C = 0.015625f;
    work->unkB244 = 75;
    work->unkB248 = 5;
    work->unkB240 = work->unkB244;
    work->unkB2EC = 1;
    work->unkB2F0 = 1;
    if (player->unk3C % 5 == 0) {
        work->unkB2F4 = 0;
    }
    if (level->unk0 != 0) {
        player->unk24 = level->unk0;
        work->unkB208 = level->unkC * level->scale;
        work->unkB20C = level->unk10 * level->scale;
        work->baseB = level->unk14 * level->scale;
        work->unkB224 = level->unk18 * level->scale;
        work->unkB228 = level->unk1C;
        work->unkB244 = level->unk20;
        work->unkB248 = level->unk24;
        memcpy(work->lot, level->lot, sizeof(work->lot));
        for (i = 0; i < 12; i++) {
            work->lot[i].unk4 = level->scale * ((work->lot[i].unk4 == 0.0f) ? level->unk8 : work->lot[i].unk4);
        }
        for (i = 0; i < 8; i++) {
            ev = &level->ev[i];
            if (ev->type == 0) {
                break;
            }
            switch (ev->type) {
                case 1:
                    fn_1_1137C_inline(no, ev->f4);
                    break;
                case 2:
                    r = (ev->f10 == 0.0f) ? level->unk8 * level->scale : ev->f10 * level->scale;
                    pos = ev->f4 + ((ev->f4 >= 0.0f) ? work->unkB208 + r : work->unkB20C - r);
                    fn_1_11424(no, ev->i8 + 2.0 * (M_PI * pos) / (2.0f * r), ev->iC, r, pos, i * 3);
                    break;
                case 3:
                    work->unkB2EC = ev->f4;
                    work->unkB2F0 = ev->i8;
                    break;
            }
        }
    }
    for (i = 0; i < 256; i++) {
        work->ent[i].no = i;
    }
    if (player->unk3C % 5 == 0) {
        work->head = work->tail = 0;
    } else {
        idx = work->head;
        for (i = 0; i < 4; i++) {
            if (idx == work->tail) {
                break;
            }
            idx++;
            idx %= 32;
        }
        work->unkB2F4 -= (work->tail - idx + 64) % 32;
        work->unkB2F4 = (work->unkB2F4 < 0) ? 0 : work->unkB2F4;
        work->tail = idx;
    }
    for (i = 0; i < 31; i++) {
        fn_1_AE2C(no);
    }
}
