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
void fn_1_A830(s16 mode, s16 frameNo);
void fn_1_A908(s16 mode, s16 frameNo);

typedef struct M776_WORK7FE4_s {
    s32 no; // 0x0
    s32 playerNo; // 0x4
    s32 charNo; // 0x8
    s32 padNo; // 0xC
    s32 comDif; // 0x10
    s32 unk14; // 0x14
    u8 unk18[0x14];
    s32 unk2C; // 0x2C
    s32 unk30; // 0x30
    u8 unk34[8];
    s32 unk3C; // 0x3C
    u8 unk40[0x62C];
} M776_WORK7FE4; // size 0x66C

typedef struct M776_LOTENT_s {
    s32 type; // 0x0
    float unk4; // 0x4
    s32 weight; // 0x8
} M776_LOTENT; // size 0xC

typedef struct M776_ENT_s {
    u8 unk0[4];
    float x; // 0x4
    float z; // 0x8
    u8 unkC[0xC];
    float unk18; // 0x18
    s32 active; // 0x1C
    u8 unk20[0x90];
} M776_ENT; // size 0xB0

typedef struct M776_WORK99BC_s {
    M776_ENT ent[256]; // 0x0
    u8 unkB000[0x248];
    s32 unkB248; // 0xB248
    u8 unkB24C[0x10];
    M776_LOTENT lot[12]; // 0xB25C
    u8 unkB2EC[0x14];
} M776_WORK99BC; // size 0xB300

typedef struct M776_WORK9994_s {
    s32 num; // 0x0
    s32 num2; // 0x4
    u8 unk8[0xC];
    s32 unk14; // 0x14
    u8 unk18[8];
    s32 unk20; // 0x20
    u8 unk24[4];
} M776_WORK9994; // size 0x28

void fn_1_904(OMOBJ *obj);
void fn_1_2240(OMOBJ *obj);
void fn_1_9354(OMOBJ *obj);
M776_WORK9994 *fn_1_AC08(void);
M776_WORK7FE4 *fn_1_AC30(s32 no);
void fn_1_9CE4(OMOBJ *obj);
void fn_1_BE94(s32 no);
void fn_1_11B34(s32 no);
void fn_1_FC6C(s32 a, float b, float c, s32 d);
void fn_1_10D0C(void);
void fn_1_10DEC(void);
void fn_1_112CC(void);
void fn_1_1228C(void);
void fn_1_122F0(s32 mode);

extern s32 lbl_1_data_A0;
extern s16 lbl_1_data_9C;
extern s32 lbl_1_data_B0[2];
extern MGTIMER *lbl_1_bss_4;
extern u32 lbl_1_bss_749C;
extern s32 lbl_1_bss_8;
extern OMOBJMAN *lbl_1_bss_40C0;
extern OMOBJ *lbl_1_bss_40C8;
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
