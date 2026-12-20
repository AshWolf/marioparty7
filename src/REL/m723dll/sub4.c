#include "REL/m723dll.h"

/* The screen effect: each frame copies the picture and draws it back through three
   scrolling indirect textures, so the scene wobbles as if seen through water. */

/* Two RGBA4 colours of the disc. */
const u16 lbl_1_rodata_DA0[2] = { 0xACE7, 0x24E2 };
const GXColor lbl_1_rodata_DA4 = { 0x08, 0x08, 0x08, 0x18 };

M723_PTMF lbl_1_data_100 = { 0, -1, fn_1_82CC };
M723_PTMF lbl_1_data_10C = { 0, -1, fn_1_8640 };
M723_PTMF lbl_1_data_118 = { 0, -1, fn_1_8900 };
/* The vtable, then the draw hook's vtable (fn_1_9418 moves this back to the screen). */
void *lbl_1_data_124[7] = { NULL, NULL, fn_1_8284, NULL, NULL, fn_1_9418, fn_1_8DE0 };

static inline void M723_ScreenStateSet(M723_SCREEN *this, M723_PTMF state)
{
    this->state = state;
}

M723_SCREEN *fn_1_7B58(M723_SCREEN *this)
{
    fn_1_3A0(&this->base, 0x6C, 0, 0);
    fn_1_54C(&this->hook, 2);
    this->base.vtbl = (M723_VTBL *)lbl_1_data_124;
    this->hook.vtbl = (M723_VTBL *)&lbl_1_data_124[3];
    memset(&this->w, 0, sizeof(M723_SCREENWORK));
    fn_1_7CB0(this);
    return this;
}

M723_SCREEN *fn_1_7BD8(M723_SCREEN *this, s16 del)
{
    s32 i;

    if (this) {
        this->base.vtbl = (M723_VTBL *)lbl_1_data_124;
        this->hook.vtbl = (M723_VTBL *)&lbl_1_data_124[3];
        HuMemDirectFree(this->w.screenBuf);
        for (i = 0; i < 5; i++) {
            if (this->w.anim[i]) {
                HuSprAnimKill(this->w.anim[i]);
            }
        }
        HuMemDirectFree(this->w.indBuf);
        HuSprAnimKill(this->w.maskAnim);
        fn_1_5E4(&this->hook, 0);
        fn_1_458(&this->base, 0);
        if (del > 0) {
            fn_1_3AE4(this);
        }
    }
    return this;
}

void fn_1_7CB0(M723_SCREEN *this)
{
    PSMTXIdentity(this->w.mtx[0]);
    PSMTXIdentity(this->w.mtx[1]);
    PSMTXIdentity(this->w.mtx[2]);
    PSMTXIdentity(this->w.mtx[3]);
    this->w.screenBuf = HuMemDirectMallocNum(HEAP_HEAP, GXGetTexBufferSize(320, 240, GX_TF_RGB565, GX_FALSE, 0), HU_MEMNUM_OVL);
    GXInitTexObj(&this->w.screenTex, this->w.screenBuf, 320, 240, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    fn_1_7DC4(this);
    this->w.maskAnim = HuSprAnimRead(HuDataSelHeapReadNum(0x650032, HU_MEMNUM_OVL, HEAP_MODEL));
    this->w.speedX = 420.0f;
    this->w.speedZ = 420.0f;
    M723_ScreenStateSet(this, lbl_1_data_100);
}

/* Loads the five wave pictures and packs them as the levels of one mipmapped texture. */
void fn_1_7DC4(M723_SCREEN *this)
{
    s32 size[6] = { 0x80, 0x40, 0x20, 0x10, 0x8, -1 };
    u32 dataNum[5] = { 0x65002D, 0x65002E, 0x65002F, 0x650030, 0x650031 };
    s32 i;
    s32 j;
    s32 num;
    u32 bufSize;
    u8 *dst;
    ANIMBMP *bmp;

    num = 5;
    for (i = 0; i < 5; i++) {
        this->w.anim[i] = HuSprAnimRead(HuDataSelHeapReadNum(dataNum[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    bufSize = GXGetTexBufferSize(128, 128, GX_TF_IA8, GX_TRUE, 5);
    this->w.indBuf = HuMemDirectMallocNum(HEAP_MODEL, bufSize, HU_MEMNUM_OVL);
    dst = this->w.indBuf;
    for (j = 0; j < num; j++) {
        bmp = this->w.anim[j]->bmp;
        memcpy(dst, bmp->data, bmp->dataSize);
        dst += bmp->dataSize;
    }
    DCFlushRangeNoSync(this->w.indBuf, bufSize);
    GXInitTexObj(&this->w.indTex, this->w.indBuf, 128, 128, GX_TF_IA8, GX_REPEAT, GX_REPEAT, GX_TRUE);
    GXInitTexObjLOD(&this->w.indTex, GX_LIN_MIP_LIN, GX_LINEAR, 0.0f, 7.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
}

/* Reads the camera's eye and its far distance, scaled. */
static inline void M723_CameraGet(HuVecF *pos, float *far)
{
    HuVecF tmp;
    float fov;

    if (fn_1_44B8(0) == 1) {
        fn_1_445C(0);
    }
    Hu3DCameraPosGet(1, pos, &tmp, &tmp);
    Hu3DCameraPerspectiveGet(1, &fov, &fov, far);
    *far *= 1.8;
}

void fn_1_7F7C(HuVecF *pos, float *far)
{
    M723_CameraGet(pos, far);
}

/* Places the copy under the camera and scrolls the three wave layers. */
static inline void M723_ScreenMtxUpdate(M723_SCREEN *this)
{
    HuVecF tmp;
    HuVecF pos;
    float fov;
    float far;
    float scale;

    if (fn_1_44B8(0) == 1) {
        fn_1_445C(0);
    }
    Hu3DCameraPosGet(1, &pos, &tmp, &tmp);
    Hu3DCameraPerspectiveGet(1, &fov, &fov, &far);
    far *= 1.8;
    PSMTXScale(this->w.mtx[0], far, 1.0f, far);
    PSMTXTransApply(this->w.mtx[0], this->w.mtx[0], pos.x, 0.0f, pos.z);
    this->w.scrollX += 1500.0f / this->w.speedX;
    this->w.scrollZ += 1500.0f / this->w.speedZ;
    scale = far / 1500.0f;
    PSMTXScale(this->w.mtx[1], scale, scale, 1.0f);
    PSMTXTransApply(this->w.mtx[1], this->w.mtx[1], (pos.x - 0.5f * this->w.scrollX) / 1500.0f,
        (pos.z + 0.8f * this->w.scrollZ) / 1500.0f, 0.0f);
    PSMTXScale(this->w.mtx[2], scale, scale, 1.0f);
    PSMTXTransApply(this->w.mtx[2], this->w.mtx[2], (pos.x + this->w.scrollX) / 1500.0f, (pos.z + this->w.scrollZ) / 1500.0f, 0.0f);
    PSMTXScale(this->w.mtx[3], scale, scale, 1.0f);
    PSMTXTransApply(this->w.mtx[3], this->w.mtx[3], pos.x / 1500.0f, pos.z / 1500.0f, 0.0f);
}

void fn_1_8008(M723_SCREEN *this)
{
    M723_ScreenMtxUpdate(this);
}

void fn_1_8284(M723_SCREEN *this)
{
    if (fn_1_15CD4(&this->state)) {
        ((void (*)(M723_SCREEN *))this->state.func)((M723_SCREEN *)((u8 *)this + this->state.thisOfs));
    }
}

/* Intro: the waves speed up once the camera has swung round. */
void fn_1_82CC(M723_SCREEN *this)
{
    s32 frameNo;

    M723_ScreenMtxUpdate(this);
    switch (MgSeqModeGet()) {
        case 2:
            frameNo = MgSeqFrameNoGet();
            switch (this->w.mode) {
                case 0:
                    if (frameNo >= 230) {
                        this->w.time = 0;
                        this->w.mode++;
                    }
                    break;
                case 1:
                    this->w.time++;
                    this->w.speedZ = fn_1_1D90(420.0f, 60.0f, this->w.time, 60);
                    if (this->w.time >= 60) {
                        this->w.mode++;
                    }
                    break;
            }
            break;
        case 5:
            this->w.mode = 0;
            M723_ScreenStateSet(this, lbl_1_data_10C);
            break;
    }
}

/* The game. */
void fn_1_8640(M723_SCREEN *this)
{
    M723_ScreenMtxUpdate(this);
    if (MgSeqModeGet() != 5) {
        M723_ScreenStateSet(this, lbl_1_data_118);
    }
}

static inline u8 M723_GameUnk1E(M723_GAME *game)
{
    return game->unk1E;
}

static inline u8 M723_GameUnk1D(M723_GAME *game)
{
    return game->unk1D;
}

/* The end: the waves slow down again. */
void fn_1_8900(M723_SCREEN *this)
{
    switch (this->w.mode) {
        case 0:
            if (M723_GameUnk1E(lbl_1_bss_0.game) == 1) {
                if (M723_GameUnk1D(lbl_1_bss_0.game) == 0) {
                    this->w.speedZ = 420.0f;
                }
                this->w.mode++;
            }
            break;
    }
    M723_ScreenMtxUpdate(this);
}

/* Copies the frame and loads it as a projected texture. */
static inline void M723_ScreenCopyLoad(M723_SCREEN *this, GXTexMapID map, u32 texMtx, Mtx viewMtx)
{
    Mtx mtx;
    float tmp;
    float fov;

    GXSetTexCopySrc(0, 0, 640, 480);
    GXSetTexCopyDst(320, 240, GX_TF_RGB565, GX_TRUE);
    GXCopyTex(this->w.screenBuf, GX_FALSE);
    GXPixModeSync();
    GXLoadTexObj(&this->w.screenTex, map);
    Hu3DCameraPerspectiveGet(1, &fov, &tmp, &tmp);
    C_MTXLightPerspective(mtx, fov, 1.2f, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXConcat(mtx, viewMtx, mtx);
    GXLoadTexMtxImm(mtx, texMtx, GX_MTX3x4);
}

void fn_1_8BF0(M723_SCREEN *this, GXTexMapID map, u32 texMtx, Mtx viewMtx)
{
    M723_ScreenCopyLoad(this, map, texMtx, viewMtx);
}

static inline void M723_ScreenIndLoad(M723_SCREEN *this, GXTexMapID map, u32 texMtx)
{
    GXLoadTexObj(&this->w.indTex, map);
    GXLoadTexMtxImm(this->w.mtx[2], texMtx, GX_MTX2x4);
}

void fn_1_8CE4(M723_SCREEN *this, GXTexMapID map, u32 texMtx)
{
    M723_ScreenIndLoad(this, map, texMtx);
}

static inline void M723_ScreenMaskLoad(M723_SCREEN *this, s16 map, u32 texMtx)
{
    HuSprTexLoad(this->w.maskAnim, 0, map, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXLoadTexMtxImm(this->w.mtx[3], texMtx, GX_MTX2x4);
}

void fn_1_8D30(M723_SCREEN *this, s32 map, u32 texMtx)
{
    M723_ScreenMaskLoad(this, map, texMtx);
}

static inline void M723_IndStageSet(GXIndTexStageID stage, GXTexMapID map, GXTexCoordID coord)
{
    GXSetIndTexOrder(stage, coord, map);
    GXSetIndTexCoordScale(stage, GX_ITS_1, GX_ITS_1);
}

void fn_1_8D90(M723_SCREEN *this, GXIndTexStageID stage, GXTexMapID map, GXTexCoordID coord)
{
    M723_IndStageSet(stage, map, coord);
}

/* Indirect texture offsets of the three wave layers. */
const float lbl_1_rodata_E04[3][2][3] = {
    { { 0.03f, 0.0f, 0.0f }, { 0.0f, 0.03f, 0.0f } },
    { { 0.04f, 0.0f, 0.0f }, { 0.0f, 0.04f, 0.0f } },
    { { 0.05f, 0.0f, 0.0f }, { 0.0f, 0.05f, 0.0f } },
};

/* Draws the frame copy back through the waves. */
void fn_1_8DE0(M723_SCREEN *this, Mtx *mtx)
{
    Mtx modelMtx;
    GXColor kColor;

    PSMTXConcat(*mtx, this->w.mtx[0], modelMtx);
    GXLoadPosMtxImm(modelMtx, GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    M723_ScreenCopyLoad(this, GX_TEXMAP0, GX_TEXMTX0, modelMtx);
    M723_ScreenIndLoad(this, GX_TEXMAP1, GX_TEXMTX1);
    M723_ScreenMaskLoad(this, GX_TEXMAP2, GX_TEXMTX2);
    GXLoadTexMtxImm(this->w.mtx[1], GX_TEXMTX3, GX_MTX2x4);
    GXSetNumTexGens(4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX3, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD3, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX2, GX_FALSE, GX_PTIDENTITY);
    GXSetIndTexMtx(GX_ITM_0, (float(*)[3])lbl_1_rodata_E04[0], 0);
    GXSetIndTexMtx(GX_ITM_1, (float(*)[3])lbl_1_rodata_E04[1], 0);
    GXSetIndTexMtx(GX_ITM_2, (float(*)[3])lbl_1_rodata_E04[2], 0);
    GXSetNumIndStages(2);
    M723_IndStageSet(GX_INDTEXSTAGE0, GX_TEXMAP1, GX_TEXCOORD2);
    M723_IndStageSet(GX_INDTEXSTAGE1, GX_TEXMAP2, GX_TEXCOORD3);
    kColor = lbl_1_rodata_DA4;
    GXSetTevKColor(GX_KCOLOR0, kColor);
    GXSetNumTevStages(4);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevIndWarp(GX_TEVSTAGE1, GX_INDTEXSTAGE1, GX_TRUE, GX_FALSE, GX_ITM_1);
    GXSetTevKColorSel(GX_TEVSTAGE1, GX_TEV_KCSEL_K0);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_KONST, GX_CC_TEXA, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_CPREV, GX_CC_RASC, GX_CC_RASA, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevIndWarp(GX_TEVSTAGE3, GX_INDTEXSTAGE1, GX_TRUE, GX_FALSE, GX_ITM_2);
    GXSetTevKColorSel(GX_TEVSTAGE3, GX_TEV_KCSEL_K0_A);
    GXSetTevOrder(GX_TEVSTAGE3, GX_TEXCOORD2, GX_TEXMAP1, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE3, GX_CC_ZERO, GX_CC_KONST, GX_CC_TEXC, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE3, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
    GXSetTevAlphaOp(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_BACK);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0xFF, GX_AOP_OR, GX_ALWAYS, 0xFF);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_COPY);
    fn_1_9390(this);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevDirect(GX_TEVSTAGE1);
    GXSetTevDirect(GX_TEVSTAGE2);
    GXSetTevDirect(GX_TEVSTAGE3);
    GXSetNumIndStages(0);
}

static const GXVtxDescList lbl_1_rodata_E4C[] = {
    { GX_VA_POS, GX_INDEX8 },
    { GX_VA_CLR0, GX_INDEX8 },
    { GX_VA_TEX0, GX_INDEX8 },
    { GX_VA_NULL, GX_NONE },
};

static const GXVtxAttrFmtList lbl_1_rodata_E6C[] = {
    { GX_VA_POS, GX_POS_XYZ, GX_S16, 14 },
    { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA4, 0 },
    { GX_VA_TEX0, GX_TEX_ST, GX_S16, 14 },
    { GX_VA_NULL, 0, 0, 0 },
};

/* A disc of 30 points around the centre. */
static const s16 lbl_1_rodata_EC0[] = {
    0, 0, 0, 0, 0, 8192, -1761, 0, 8000, -3439, 0, 7434,
    -4957, 0, 6521, -6243, 0, 5303, -7237, 0, 3837, -7893, 0, 2191,
    -8179, 0, 443, -8084, 0, -1325, -7610, 0, -3032, -6780, 0, -4597,
    -5633, 0, -5947, -4223, 0, -7019, -2615, 0, -7763, -885, 0, -8143,
    885, 0, -8143, 2615, 0, -7763, 4223, 0, -7019, 5633, 0, -5947,
    6780, 0, -4597, 7610, 0, -3032, 8084, 0, -1325, 8179, 0, 443,
    7893, 0, 2191, 7237, 0, 3837, 6243, 0, 5303, 4957, 0, 6521,
    3439, 0, 7434, 1761, 0, 8000, 0, 0, 0, 0, 0, 0,
};

static const s16 lbl_1_rodata_F80[] = {
    8192, 8192, 8192, 16384, 6430, 16192, 4752, 15626,
    3234, 14713, 1948, 13495, 954, 12029, 298, 10383,
    12, 8635, 107, 6866, 581, 5159, 1411, 3594,
    2558, 2244, 3968, 1172, 5576, 428, 7306, 48,
    9077, 48, 10807, 428, 12415, 1172, 13825, 2244,
    14972, 3594, 15802, 5159, 16276, 6866, 16371, 8635,
    16085, 10383, 15429, 12029, 14435, 13495, 13149, 14713,
    11631, 15626, 9953, 16192, 0, 0, 0, 0,
};

static const u8 lbl_1_rodata_1000[] = {
    0xA0, 0x00, 0x1F, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x02, 0x00, 0x02, 0x03, 0x00, 0x03, 0x04,
    0x00, 0x04, 0x05, 0x00, 0x05, 0x06, 0x00, 0x06, 0x07, 0x00, 0x07, 0x08, 0x00, 0x08, 0x09, 0x00,
    0x09, 0x0A, 0x00, 0x0A, 0x0B, 0x00, 0x0B, 0x0C, 0x00, 0x0C, 0x0D, 0x00, 0x0D, 0x0E, 0x00, 0x0E,
    0x0F, 0x00, 0x0F, 0x10, 0x00, 0x10, 0x11, 0x00, 0x11, 0x12, 0x00, 0x12, 0x13, 0x00, 0x13, 0x14,
    0x00, 0x14, 0x15, 0x00, 0x15, 0x16, 0x00, 0x16, 0x17, 0x00, 0x17, 0x18, 0x00, 0x18, 0x19, 0x00,
    0x19, 0x1A, 0x00, 0x1A, 0x1B, 0x00, 0x1B, 0x1C, 0x00, 0x1C, 0x1D, 0x00, 0x1D, 0x01, 0x00, 0x01,
};

/* Draws the disc. */
void fn_1_9390(M723_SCREEN *this)
{
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)lbl_1_rodata_E4C);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)lbl_1_rodata_E6C);
    GXSetArray(GX_VA_POS, (void *)lbl_1_rodata_EC0, 6);
    GXSetArray(GX_VA_CLR0, (void *)lbl_1_rodata_DA0, 2);
    GXSetArray(GX_VA_TEX0, (void *)lbl_1_rodata_F80, 4);
    GXCallDisplayList((void *)lbl_1_rodata_1000, 0x60);
}

/* The draw hook's entry: moves this from the hook back to the screen. */
asm void fn_1_9418(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_8DE0
}
