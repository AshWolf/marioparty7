/* math.h is kept out: its sqrtf static doubles are not in this file's .rodata. */
#define _MATH_H
#define M_PI 3.141592653589793

#include "REL/m788dll.h"

void fn_1_B0EC(M788_BLK *blk)
{
    M788_FB *fb;
    s32 i = 0;
    HSF_DATA *hsf;
    HSF_MATERIAL *mat;
    HU3D_MODEL *model;
    model = &Hu3DData[blk->mdlId];
    hsf = model->hsf;
    mat = hsf->material;
    Hu3DModelMatHookSet(blk->mdlId, fn_1_B200);
    for (i = 0; i < hsf->materialNum; i++, mat++) {
        mat->flags |= 0x2000;
    }
    if (!blk->fb) {
        fb = HuMemDirectMallocNum(HEAP_HEAP, 0x18, HU_MEMNUM_OVL);
        memset(fb, 0, 0x18);
        fb->tpLvl = 255.0f;
        fb->w = 640;
        fb->h = 480;
        fb->buf = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(fb->w, fb->h, GX_TF_RGB565, GX_FALSE, 0), HU_MEMNUM_OVL);
        blk->fb = fb;
    }
}

void fn_1_B200(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material)
{
    M788_FB *fb;
    s32 i = 0;
    s32 mdlId = 0;
    HU3D_CAMERA *camera = &Hu3DCamera[Hu3DCameraNo];
    s16 unusedA = 0;
    s16 unusedB = 0;
    GXColor color;
    Mtx lightMtx;
    Mtx invMtx;
    Mtx objMtx;
    Mtx texMtx;
    while (drawObj->model != &Hu3DData[mdlId]) {
        mdlId++;
    }
    while (mdlId != W->blk[i]->mdlId) {
        i++;
    }
    fb = W->blk[i]->fb;
    GXDrawDone();
    Hu3DFbCopyExec(0, 0, fb->w, fb->h, GX_TF_RGB565, 0, fb->buf);
    GXPixModeSync();
    GXSetNumTexGens(2);
    GXSetNumTevStages(2);
    GXSetTevKAlphaSel(GX_TEVSTAGE0, GX_TEV_KASEL_1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    Hu3DMatLightSet(drawObj->model, 0, material->hiliteScale);
    C_MTXLightPerspective(lightMtx, camera->fov, camera->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXInverse(Hu3DCameraMtx, invMtx);
    PSMTXConcat(invMtx, drawObj->matrix, objMtx);
    PSMTXConcat(lightMtx, Hu3DCameraMtx, texMtx);
    PSMTXConcat(texMtx, objMtx, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX1, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
    color.r = color.g = color.b = 0xFF;
    color.a = fb->tpLvl;
    GXSetTevColor(GX_TEVREG2, color);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR0A0);
    GXSetTevKAlphaSel(GX_TEVSTAGE1, GX_TEV_KASEL_1);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_TEXC, GX_CC_CPREV, GX_CC_A2, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    Hu3DTexLoad(fb->buf, fb->w, fb->h, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, TRUE, GX_TEXMAP1);
}

void fn_1_B584(M788_BLK *blk)
{
    Hu3DModelMatHookSet(blk->mdlId, NULL);
    if (blk->fb) {
        if (blk->fb->buf) {
            HuMemDirectFree(blk->fb->buf);
            blk->fb->buf = NULL;
        }
        if (blk->fb) {
            HuMemDirectFree(blk->fb);
            blk->fb = NULL;
        }
    }
}

void fn_1_B608(M788_BLK *blk, float tp)
{
    if (blk->fb) {
        if (tp < 0.0f) {
            tp = 0.0f;
        }
        if (tp > 255.0f) {
            tp = 255.0f;
        }
        blk->fb->tpLvl = tp;
    }
}

void fn_1_BB04(s32 *list, s32 a, s32 b);

#pragma push
#pragma auto_inline on
void fn_1_B660(s32 *list, s32 left, s32 right)
{
    s32 i;
    s32 last;
    if (left >= right) {
        return;
    }
    fn_1_BB04(list, left, (left + right) / 2);
    last = left;
    for (i = left + 1; i <= right; i++) {
        if (list[i] < list[left]) {
            fn_1_BB04(list, ++last, i);
        }
    }
    fn_1_BB04(list, left, last);
    fn_1_B660(list, left, last - 1);
    fn_1_B660(list, last + 1, right);
}
#pragma pop

void fn_1_BB04(s32 *list, s32 a, s32 b)
{
    s32 temp = list[a];
    list[a] = list[b];
    list[b] = temp;
}

float fn_1_BB38(float a, float b, float c)
{
    float t = (b - a) / (c - a);
    t = 1.0f - t;
    return t * t;
}
