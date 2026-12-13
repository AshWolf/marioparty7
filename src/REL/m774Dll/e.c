#include "REL/nomath.h"
#include "REL/m774Dll.h"

typedef struct M774EffPart_s {
    s32 active; /* 0x00 */
    u32 color; /* 0x04 */
    float size; /* 0x08 */
    float speed; /* 0x0C */
    float scale; /* 0x10 */
    HuVecF pos; /* 0x14 */
} M774_EFFPART;

typedef struct M774WaterView_s {
    Mtx mtx; /* 0x00 */
    Mtx mtx1; /* 0x30 */
    Mtx mtx2; /* 0x60 */
    Mtx mtx3; /* 0x90 */
    float scrollX; /* 0xC0 */
    float scrollZ; /* 0xC4 */
} M774_WATERVIEW;

typedef struct M774Water_s {
    GXTexObj texObj; /* 0x00 */
    void *texBuf; /* 0x20 */
    ANIMDATA *anim1; /* 0x24 */
    ANIMDATA *anim2; /* 0x28 */
    M774_WATERVIEW view[2]; /* 0x2C */
} M774_WATER;

typedef struct M774EffWork_s {
    ANIMDATA *anim; /* 0x000 */
    M774_EFFPART part[80]; /* 0x004 */
    s32 waterOn; /* 0xA04 */
    M774_WATER water; /* 0xA08 */
} M774_EFFWORK;

void fn_1_D100(OMOBJMAN *objman);
void fn_1_D1C0(void);
void fn_1_D1C4(OMOBJ *obj);
void fn_1_D1FC(OMOBJ *obj);
void fn_1_D334(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_D4B0(OMOBJ *obj);
void fn_1_D5C0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_D720(OMOBJ *obj);
void fn_1_D79C(OMOBJ *obj);
void fn_1_D82C(HU3D_MODEL *model, Mtx *mtx);
s32 fn_1_DB78(u32 bit);
void fn_1_DBBC(OMOBJ *obj);
void fn_1_DC80(OMOBJ *obj);
void fn_1_DCF8(HU3D_MODEL *model, Mtx *mtx);
void fn_1_DD28(HU3D_MODEL *model, Mtx *mtx);
void fn_1_DD58(OMOBJ *obj, M774_WATER *water);
void fn_1_DE94(u32 camBit, HuVecF *pos, float *far);
void fn_1_DF10(u32 camBit, M774_WATER *water);
void fn_1_E1C0(M774_WATER *water);
void fn_1_E220(u32 camBit, GXTexObj *texObj, GXTexMapID map, u32 mtxId, Mtx mtx);
void fn_1_E3BC(u32 camBit, M774_WATER *water, GXTexMapID map, u32 mtxId);
void fn_1_E464(u32 camBit, M774_WATER *water, GXTexMapID map, u32 mtxId);
void fn_1_E50C(GXIndTexStageID stage, GXTexMapID map, GXTexCoordID coord);
void fn_1_E55C(HU3D_MODEL *model, Mtx *mtx);
void fn_1_E5DC(HU3D_MODEL *model, Mtx *mtx);
void fn_1_ED28(M774_WATER *water);
void fn_1_EDB0(s32 no, HuVecF *pos, HuVecF *vel);
void fn_1_EE74(HuVecF *pos);
void fn_1_F1C4(HuVecF *pos, u8 alpha, float size, float scale, float speed);

u32 fn_1_1774(u32 no);
CAMLIB_CAM *fn_1_30BC(u32 camBit);

extern OMOBJ *lbl_1_bss_15F8;
extern OMOBJMAN *lbl_1_bss_15FC;

void fn_1_D100(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M774_EFFWORK *work;
    lbl_1_bss_15FC = objman;
    obj = omAddObjEx(lbl_1_bss_15FC, 16, 7, 0, -1, fn_1_D1C4);
    lbl_1_bss_15F8 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M774_EFFWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M774_EFFWORK));
    fn_1_D1FC(obj);
    fn_1_D4B0(obj);
    fn_1_D720(obj);
    fn_1_DBBC(obj);
}

void fn_1_D1C0(void) { }

void fn_1_D1C4(OMOBJ *obj)
{
    fn_1_D79C(obj);
    fn_1_DC80(obj);
}

void fn_1_D1FC(OMOBJ *obj)
{
    s32 mdlId;
    HU3D_PARTICLE_DATA *data;
    s32 i;
    HU3D_PARTICLE *particle;
    s32 j;
    ANIMDATA *anim;
    u32 camBit;
    for (i = 0; i < 2; i++) {
        anim = HuSprAnimRead(HuDataSelHeapReadNum(0x98001D, HU_MEMNUM_OVL, HEAP_MODEL));
        mdlId = Hu3DParticleCreate(anim, 80);
        obj->mdlId[i] = mdlId;
        particle = Hu3DData[mdlId].hookData;
        Hu3DParticleBlendModeSet(mdlId, 0);
        Hu3DParticleHookSet(mdlId, fn_1_D334);
        camBit = fn_1_1774(i);
        Hu3DModelCameraSet(mdlId, camBit);
        Hu3DModelLayerSet(mdlId, 6);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        data = particle->data;
        for (j = 0; j < particle->maxCnt; j++, data++) {
            data->time = -1;
            data->scale = 0.0f;
        }
    }
}

void fn_1_D334(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 alpha;
    s32 i;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                data->time++;
                data->color.r = 255;
                data->color.g = 255;
                data->color.b = 255;
                data->color.a = 128;
                data->scale = 30.0 + 10.0 * M774_RANDF();
            case 1:
                VECAdd(&data->pos, &data->accel, &data->pos);
                VECScale(&data->accel, &data->accel, 0.99f);
                alpha = data->color.a;
                alpha -= 8;
                if (alpha < 0) {
                    alpha = 0;
                    data->scale = 0.0f;
                    data->time = -1;
                }
                data->color.a = alpha;
                break;
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
    PPCSync();
}

void fn_1_D4B0(OMOBJ *obj)
{
    HU3D_PARTICLE_DATA *data;
    s32 mdlId;
    HU3D_PARTICLE *particle;
    s32 i;
    ANIMDATA *anim;
    M774_EFFWORK *work;
    work = obj->data;
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x98001F, HU_MEMNUM_OVL, HEAP_MODEL));
    mdlId = Hu3DParticleCreate(anim, 80);
    obj->mdlId[2] = mdlId;
    particle = Hu3DData[mdlId].hookData;
    Hu3DParticleBlendModeSet(mdlId, 0);
    Hu3DParticleHookSet(mdlId, fn_1_D5C0);
    Hu3DModelLayerSet(mdlId, 6);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

void fn_1_D5C0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 i;
    OMOBJ *obj;
    M774_EFFWORK *work;
    obj = lbl_1_bss_15F8;
    work = obj->data;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time == 0) {
            data->scale += 4.0f;
            data->color.a -= 2;
            if (data->color.a < 5) {
                data->time = -1;
                data->scale = 0.0f;
            }
            else {
                data->pos.x += data->accel.x;
                data->pos.y += data->accel.y;
                data->pos.z += data->accel.z;
                data->accel.x *= 0.9;
                data->accel.y -= 0.2;
                data->accel.z *= 0.9;
            }
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_D720(OMOBJ *obj)
{
    M774_EFFWORK *work;
    s32 mdlId;
    work = obj->data;
    mdlId = Hu3DHookFuncCreate(fn_1_D82C);
    obj->mdlId[3] = mdlId;
    Hu3DModelLayerSet(mdlId, 1);
    work->anim = HuSprAnimRead(HuDataSelHeapReadNum(0x98001E, HU_MEMNUM_OVL, HEAP_MODEL));
}

void fn_1_D79C(OMOBJ *obj)
{
    M774_EFFPART *part;
    GXColor *color;
    s32 i;
    s32 alpha;
    M774_EFFWORK *work;
    work = obj->data;
    for (i = 0; i < 80; i++) {
        part = &work->part[i];
        if (part->active) {
            part->scale += part->speed;
            color = (GXColor *)&part->color;
            alpha = color->a - 2;
            color->a = alpha;
            if (alpha <= 0) {
                part->active = 0;
            }
        }
    }
}

void fn_1_D82C(HU3D_MODEL *model, Mtx *mtx)
{
    float r;
    float x;
    float y;
    float z;
    M774_EFFPART *part;
    s32 i;
    u32 color;
    M774_EFFWORK *work;
    OMOBJ *obj;
    obj = lbl_1_bss_15F8;
    work = obj->data;
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    HuSprTexLoad(work->anim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    for (i = 0; i < 80; i++) {
        part = &work->part[i];
        if (part->active) {
            color = part->color;
            r = part->size * part->scale;
            x = part->pos.x;
            y = part->pos.y;
            z = part->pos.z;
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition3f32(x - r, y, z - r);
            GXColor1u32(color);
            GXTexCoord2f32(0.0f, 0.0f);
            GXPosition3f32(x + r, y, z - r);
            GXColor1u32(color);
            GXTexCoord2f32(1.0f, 0.0f);
            GXPosition3f32(x + r, y, z + r);
            GXColor1u32(color);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(x - r, y, z + r);
            GXColor1u32(color);
            GXTexCoord2f32(0.0f, 1.0f);
            GXEnd();
        }
    }
}

/* Not referenced by any code: the water setup's constants (plane height, copy format and
   size, texture scale) kept as a table. */
static const struct {
    double y;
    s32 fmt;
    s16 w;
    s16 h;
    float scale;
    u8 pad[0x1C];
} lbl_1_rodata_BF0 = { -420.0, GX_TF_RGB565, 320, 240, 600.0f };

static const u8 lbl_1_rodata_C20[4] = { 0, 0, 0, 0 };
static const GXColor lbl_1_rodata_C24 = { 2, 2, 2, 14 };

#pragma push
#pragma auto_inline on

s32 fn_1_DB78(u32 bit)
{
    s32 i;
    for (i = 0; i < 16; i++, bit >>= 1) {
        if (bit & 1) {
            return i;
        }
    }
    return 0;
}

void fn_1_DBBC(OMOBJ *obj)
{
    s32 mdlId;
    s32 i;
    M774_WATER *water;
    M774_EFFWORK *work;
    work = obj->data;
    water = &work->water;
    mdlId = Hu3DHookFuncCreate(fn_1_DCF8);
    obj->mdlId[4] = mdlId;
    Hu3DModelLayerSet(mdlId, 2);
    for (i = 0; i < 2; i++) {
        mdlId = Hu3DHookFuncCreate(fn_1_DD28);
        obj->mdlId[i + 5] = mdlId;
        Hu3DModelLayerSet(mdlId, 5);
        Hu3DModelCameraSet(mdlId, fn_1_1774(i));
    }
    fn_1_DD58(obj, water);
    work->waterOn = 1;
}

void fn_1_DC80(OMOBJ *obj)
{
    s32 i;
    M774_WATER *water;
    M774_EFFWORK *work;
    work = obj->data;
    water = &work->water;
    if (work->waterOn) {
        for (i = 0; i < 2; i++) {
            fn_1_DF10(fn_1_1774(i), water);
        }
    }
}

void fn_1_DCF8(HU3D_MODEL *model, Mtx *mtx)
{
    fn_1_E55C(model, mtx);
}

void fn_1_DD28(HU3D_MODEL *model, Mtx *mtx)
{
    fn_1_E5DC(model, mtx);
}

void fn_1_DD58(OMOBJ *obj, M774_WATER *water)
{
    s32 i;
    M774_WATERVIEW *view;
    u32 size;
    if (water->texBuf == NULL) {
        size = GXGetTexBufferSize(320, 240, GX_TF_RGB565, GX_FALSE, 0);
        water->texBuf = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
        water->anim1 = HuSprAnimRead(HuDataSelHeapReadNum(0x980020, HU_MEMNUM_OVL, HEAP_MODEL));
        water->anim2 = HuSprAnimRead(HuDataSelHeapReadNum(0x980021, HU_MEMNUM_OVL, HEAP_MODEL));
        for (i = 0; i < 2; i++) {
            view = &water->view[i];
            view->scrollX = 0.0f;
            view->scrollZ = 0.0f;
            MTXIdentity(view->mtx);
            MTXIdentity(view->mtx1);
            MTXIdentity(view->mtx2);
            MTXIdentity(view->mtx3);
        }
        GXInitTexObj(&water->texObj, water->texBuf, 320, 240, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    }
}

void fn_1_DE94(u32 camBit, HuVecF *pos, float *far)
{
    HuVecF tmp;
    float tmpF;
    Hu3DCameraPosGet(camBit, pos, &tmp, &tmp);
    Hu3DCameraPerspectiveGet(camBit, &tmpF, &tmpF, far);
    *far *= 0.4;
}

void fn_1_DF10(u32 camBit, M774_WATER *water)
{
    HuVecF pos;
    float far;
    float scale;
    M774_WATERVIEW *view;
    view = &water->view[fn_1_DB78(camBit)];
    fn_1_DE94(camBit, &pos, &far);
    MTXScale(view->mtx, far, 1.0f, far);
    MTXTransApply(view->mtx, view->mtx, pos.x, -420.0f, pos.z);
    view->scrollX -= 3.3333333333333335;
    view->scrollZ -= 0.5;
    scale = far / 600.0f;
    MTXScale(view->mtx1, scale, scale, 1.0f);
    MTXTransApply(view->mtx1, view->mtx1, (pos.x - 0.5 * view->scrollX) / 600.0, (pos.z + 0.8 * view->scrollZ) / 600.0, 0.0f);
    MTXScale(view->mtx2, scale, scale, 1.0f);
    MTXTransApply(view->mtx2, view->mtx2, (pos.x + view->scrollX) / 600.0f, (pos.z + view->scrollZ) / 600.0f, 0.0f);
    MTXScale(view->mtx3, scale, scale, 1.0f);
    MTXTransApply(view->mtx3, view->mtx3, pos.x / 600.0f, pos.z / 600.0f, 0.0f);
}

void fn_1_E1C0(M774_WATER *water)
{
    GXSetTexCopySrc(0, 0, 640, 480);
    GXSetTexCopyDst(320, 240, GX_TF_RGB565, GX_TRUE);
    GXCopyTex(water->texBuf, GX_FALSE);
    GXPixModeSync();
}

void fn_1_E220(u32 camBit, GXTexObj *texObj, GXTexMapID map, u32 mtxId, Mtx mtx)
{
    float x;
    float s0;
    float s1;
    float w;
    float scaleS;
    float transS;
    CAMLIB_CAM *cam;
    Mtx m;
    cam = fn_1_30BC(camBit);
    x = cam->vpX;
    w = cam->vpW - 2.5;
    if (camBit == 2) {
        x += 2.5;
    }
    GXLoadTexObj(texObj, map);
    s0 = x / 640.0;
    s1 = (x + w) / 640.0;
    scaleS = (s1 - s0) / 2.0;
    transS = (s0 + s1) / 2.0;
    C_MTXLightPerspective(m, cam->fov, cam->aspect, scaleS, -0.5f, transS, 0.5f);
    MTXConcat(m, mtx, m);
    GXLoadTexMtxImm(m, mtxId, GX_MTX3x4);
}

void fn_1_E3BC(u32 camBit, M774_WATER *water, GXTexMapID map, u32 mtxId)
{
    M774_WATERVIEW *view;
    view = &water->view[fn_1_DB78(camBit)];
    HuSprTexLoad(water->anim1, 0, map, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXLoadTexMtxImm(view->mtx2, mtxId, GX_MTX2x4);
}

void fn_1_E464(u32 camBit, M774_WATER *water, GXTexMapID map, u32 mtxId)
{
    M774_WATERVIEW *view;
    view = &water->view[fn_1_DB78(camBit)];
    HuSprTexLoad(water->anim2, 0, map, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXLoadTexMtxImm(view->mtx3, mtxId, GX_MTX2x4);
}

void fn_1_E50C(GXIndTexStageID stage, GXTexMapID map, GXTexCoordID coord)
{
    GXSetIndTexOrder(stage, coord, map);
    GXSetIndTexCoordScale(stage, GX_ITS_1, GX_ITS_1);
}

void fn_1_E55C(HU3D_MODEL *model, Mtx *mtx)
{
    OMOBJ *obj;
    M774_WATER *water;
    M774_EFFWORK *work;
    obj = lbl_1_bss_15F8;
    work = obj->data;
    water = &work->water;
    fn_1_E1C0(water);
}

static const float lbl_1_rodata_C78[3][2][3] = {
    { { 0.01f, 0.0f, 0.0f }, { 0.0f, 0.01f, 0.0f } },
    { { 0.02f, 0.0f, 0.0f }, { 0.0f, 0.02f, 0.0f } },
    { { 0.03f, 0.0f, 0.0f }, { 0.0f, 0.03f, 0.0f } },
};

void fn_1_E5DC(HU3D_MODEL *model, Mtx *mtx)
{
    Mtx m;
    M774_WATER *water;
    u32 camBit;
    OMOBJ *obj;
    M774_WATERVIEW *view;
    M774_EFFWORK *work;
    obj = lbl_1_bss_15F8;
    work = obj->data;
    water = &work->water;
    camBit = model->cameraBit;
    view = &water->view[fn_1_DB78(camBit)];
    MTXConcat(*mtx, view->mtx, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    fn_1_E220(camBit, &water->texObj, GX_TEXMAP0, GX_TEXMTX0, m);
    fn_1_E3BC(camBit, water, GX_TEXMAP1, GX_TEXMTX1);
    fn_1_E464(camBit, water, GX_TEXMAP2, GX_TEXMTX2);
    GXLoadTexMtxImm(view->mtx1, GX_TEXMTX3, GX_MTX2x4);
    GXSetNumTexGens(4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX3, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD3, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX2, GX_FALSE, GX_PTIDENTITY);
    GXSetIndTexMtx(GX_ITM_0, (float(*)[3])lbl_1_rodata_C78[0], 0);
    GXSetIndTexMtx(GX_ITM_1, (float(*)[3])lbl_1_rodata_C78[1], 0);
    GXSetIndTexMtx(GX_ITM_2, (float(*)[3])lbl_1_rodata_C78[2], 0);
    GXSetNumIndStages(2);
    fn_1_E50C(GX_INDTEXSTAGE0, GX_TEXMAP1, GX_TEXCOORD2);
    fn_1_E50C(GX_INDTEXSTAGE1, GX_TEXMAP2, GX_TEXCOORD3);
    GXSetTevKColor(GX_KCOLOR0, lbl_1_rodata_C24);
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
    GXSetTevAlphaIn(GX_TEVSTAGE3, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_BACK);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 255, GX_AOP_OR, GX_ALWAYS, 255);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    fn_1_ED28(water);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevDirect(GX_TEVSTAGE1);
    GXSetTevDirect(GX_TEVSTAGE2);
    GXSetTevDirect(GX_TEVSTAGE3);
    GXSetNumIndStages(0);
}

#pragma pop

static const GXVtxDescList lbl_1_rodata_CC0[] = {
    { GX_VA_POS, GX_INDEX8 },
    { GX_VA_CLR0, GX_INDEX8 },
    { GX_VA_TEX0, GX_INDEX8 },
    { GX_VA_NULL, GX_NONE },
};

static const GXVtxAttrFmtList lbl_1_rodata_CE0[] = {
    { GX_VA_POS, GX_POS_XYZ, GX_S16, 14 },
    { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA4, 0 },
    { GX_VA_TEX0, GX_TEX_ST, GX_S16, 14 },
    { GX_VA_NULL, 0, 0, 0 },
};

static const s16 lbl_1_rodata_D20[] = {
    0, 0, 0, 0, 0, 8192, -1761, 0, 8000, -3439, 0, 7434,
    -4957, 0, 6521, -6243, 0, 5303, -7237, 0, 3837, -7893, 0, 2191,
    -8179, 0, 443, -8084, 0, -1325, -7610, 0, -3032, -6780, 0, -4597,
    -5633, 0, -5947, -4223, 0, -7019, -2615, 0, -7763, -885, 0, -8143,
    885, 0, -8143, 2615, 0, -7763, 4223, 0, -7019, 5633, 0, -5947,
    6780, 0, -4597, 7610, 0, -3032, 8084, 0, -1325, 8179, 0, 443,
    7893, 0, 2191, 7237, 0, 3837, 6243, 0, 5303, 4957, 0, 6521,
    3439, 0, 7434, 1761, 0, 8000, 0, 0, 0, 0, 0, 0,
};

static const s16 lbl_1_rodata_DE0[] = {
    8192, 8192, 8192, 16384, 6430, 16192, 4752, 15626,
    3234, 14713, 1948, 13495, 954, 12029, 298, 10383,
    12, 8635, 107, 6866, 581, 5159, 1411, 3594,
    2558, 2244, 3968, 1172, 5576, 428, 7306, 48,
    9077, 48, 10807, 428, 12415, 1172, 13825, 2244,
    14972, 3594, 15802, 5159, 16276, 6866, 16371, 8635,
    16085, 10383, 15429, 12029, 14435, 13495, 13149, 14713,
    11631, 15626, 9953, 16192, 0, 0, 0, 0,
};

static const u8 lbl_1_rodata_E60[] = {
    0xA0, 0x00, 0x1F, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x02, 0x00, 0x02, 0x03, 0x00, 0x03, 0x04,
    0x00, 0x04, 0x05, 0x00, 0x05, 0x06, 0x00, 0x06, 0x07, 0x00, 0x07, 0x08, 0x00, 0x08, 0x09, 0x00,
    0x09, 0x0A, 0x00, 0x0A, 0x0B, 0x00, 0x0B, 0x0C, 0x00, 0x0C, 0x0D, 0x00, 0x0D, 0x0E, 0x00, 0x0E,
    0x0F, 0x00, 0x0F, 0x10, 0x00, 0x10, 0x11, 0x00, 0x11, 0x12, 0x00, 0x12, 0x13, 0x00, 0x13, 0x14,
    0x00, 0x14, 0x15, 0x00, 0x15, 0x16, 0x00, 0x16, 0x17, 0x00, 0x17, 0x18, 0x00, 0x18, 0x19, 0x00,
    0x19, 0x1A, 0x00, 0x1A, 0x1B, 0x00, 0x1B, 0x1C, 0x00, 0x1C, 0x1D, 0x00, 0x1D, 0x01, 0x00, 0x01,
};

void fn_1_ED28(M774_WATER *water)
{
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)lbl_1_rodata_CC0);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)lbl_1_rodata_CE0);
    GXSetArray(GX_VA_POS, (void *)lbl_1_rodata_D20, 6);
    GXSetArray(GX_VA_CLR0, (void *)lbl_1_rodata_C20, 2);
    GXSetArray(GX_VA_TEX0, (void *)lbl_1_rodata_DE0, 4);
    GXCallDisplayList((void *)lbl_1_rodata_E60, 0x60);
}

void fn_1_EDB0(s32 no, HuVecF *pos, HuVecF *vel)
{
    OMOBJ *obj;
    s32 mdlId;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 i;
    obj = lbl_1_bss_15F8;
    mdlId = obj->mdlId[no];
    particle = Hu3DData[mdlId].hookData;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time < 0) {
            data->time = 0;
            data->pos = *pos;
            data->accel = *vel;
            break;
        }
    }
}

GXColor lbl_1_data_10D8 = { 0xC0, 0xC0, 0xC0, 0x60 };

void fn_1_EE74(HuVecF *pos)
{
    float dx;
    float dz;
    OMOBJ *obj;
    M774_EFFWORK *work;
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE *particle;
    s32 i;
    s16 mdlId;
    obj = lbl_1_bss_15F8;
    work = obj->data;
    mdlId = obj->mdlId[2];
    particle = Hu3DData[mdlId].hookData;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time < 0) {
            data->time = 0;
            dx = 50.0 * M774_RANDS();
            dz = 50.0 * M774_RANDS();
            data->pos.x = pos->x + dx;
            data->pos.y = pos->y + 30.0 * M774_RANDF();
            data->pos.z = pos->z + dz;
            data->accel.x = 0.05 * dx;
            data->accel.y = 5.0 + 0.3 * M774_RANDF();
            data->accel.z = 0.05 * dz;
            data->scale = 40.0 + 20.0 * M774_RANDF();
            data->zRot = 360.0 * M774_RANDF();
            data->color = lbl_1_data_10D8;
            break;
        }
    }
}

void fn_1_F1C4(HuVecF *pos, u8 alpha, float size, float scale, float speed)
{
    M774_EFFPART *part;
    s32 i;
    M774_EFFWORK *work;
    OMOBJ *obj;
    obj = lbl_1_bss_15F8;
    work = obj->data;
    for (i = 0; i < 80; i++) {
        part = &work->part[i];
        if (!part->active) {
            part->active = 1;
            part->color = 0xFFFFFF00 + alpha;
            part->size = size;
            part->speed = speed;
            part->scale = scale;
            part->pos = *pos;
            break;
        }
    }
}
