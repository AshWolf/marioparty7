#include "REL/nomath.h"
#include "REL/m773Dll.h"

GXColor lbl_1_data_530[4] = {
    { 0x9E, 0xF9, 0x9E, 0xFF },
    { 0xFD, 0xF9, 0xC9, 0xFF },
    { 0xFB, 0xC9, 0xDF, 0xFF },
    { 0xC7, 0xA8, 0xE4, 0xFF },
};
OMOBJMAN *lbl_1_bss_55C;
OMOBJ *lbl_1_bss_558;

void fn_1_C158(OMOBJMAN *objman)
{
    OMOBJ *obj;
    s32 *work;
    lbl_1_bss_55C = objman;
    obj = omAddObjEx(lbl_1_bss_55C, 16, 3, 0, -1, fn_1_C214);
    lbl_1_bss_558 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(s32), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(s32));
    fn_1_C218(obj);
    fn_1_C49C(obj);
    fn_1_C804(obj);
}

void fn_1_C210(void)
{
}

void fn_1_C214(OMOBJ *obj)
{
}

void fn_1_C218(OMOBJ *obj)
{
    HU3D_PARTICLE_DATA *data;
    s32 mdlId;
    HU3D_PARTICLE *particle;
    s32 i;
    ANIMDATA *anim;
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x97000E, HU_MEMNUM_OVL, HEAP_MODEL));
    mdlId = Hu3DParticleCreate(anim, 80);
    obj->mdlId[0] = mdlId;
    particle = Hu3DData[mdlId].hookData;
    Hu3DParticleBlendModeSet(mdlId, 0);
    Hu3DParticleHookSet(mdlId, fn_1_C320);
    Hu3DModelLayerSet(mdlId, 5);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

void fn_1_C320(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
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
                data->color.a = 64;
                data->scale = 40.0 + 20.0 * M773_RANDF();
            case 1:
                VECAdd(&data->pos, &data->accel, &data->pos);
                VECScale(&data->accel, &data->accel, 0.99f);
                alpha = data->color.a;
                alpha -= 4;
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

void fn_1_C49C(OMOBJ *obj)
{
    HU3D_PARTICLE_DATA *data;
    s32 mdlId;
    HU3D_PARTICLE *particle;
    s32 i;
    ANIMDATA *anim;
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x2B0008, HU_MEMNUM_OVL, HEAP_MODEL));
    mdlId = Hu3DParticleCreate(anim, 20);
    obj->mdlId[1] = mdlId;
    particle = Hu3DData[mdlId].hookData;
    Hu3DParticleBlendModeSet(mdlId, 0);
    Hu3DParticleHookSet(mdlId, fn_1_C5A4);
    Hu3DModelLayerSet(mdlId, 4);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

void fn_1_C5A4(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 i;
    s32 active;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time < 0) {
            continue;
        }
        active = fn_1_915C(data->parManId);
        if (data->time == 0) {
            data->time++;
            data->scale = data->accel.z;
            data->vel.x = (s32)frandmod(100) - 50;
            data->vel.y = (s32)frandmod(50);
            data->vel.z = (s32)frandmod(100) - 50;
        }
        if ((data->accel.y = data->accel.y - 1.0) < 0.0) {
            data->time++;
        }
        if (data->time < 20 && data->scale < 50.0) {
            data->scale += 6.0;
        }
        fn_1_91FC(data->parManId, &data->pos);
        VECAdd(&data->pos, &data->vel, &data->pos);
        if (data->time >= 15 && active) {
            data->time = 0;
            data->accel.z = 0.1f;
        }
        if (!active) {
            data->scale -= 10.0;
            if (data->scale <= 0.0) {
                data->scale = 0.0f;
                data->time = -1;
            }
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
    PPCSync();
}

void fn_1_C804(OMOBJ *obj)
{
    s32 mdlId;
    HU3D_MODEL *model;
    M773_LINE **lines;
    mdlId = Hu3DHookFuncCreate(fn_1_C8A4);
    obj->mdlId[2] = mdlId;
    Hu3DModelLayerSet(mdlId, 6);
    model = &Hu3DData[mdlId];
    lines = HuMemDirectMallocNum(HEAP_HEAP, 40 * sizeof(M773_LINE *), HU_MEMNUM_OVL);
    model->hookData = lines;
    memset(lines, 0, 40 * sizeof(M773_LINE *));
}

void fn_1_C8A4(HU3D_MODEL *model, Mtx *mtx)
{
    HuVecF *pos;
    M773_LINE *line;
    s32 i;
    M773_LINE **lines;
    u32 color;
    lines = model->hookData;
    color = 0xF0F0F0E0;
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 255, GX_AOP_OR, GX_ALWAYS, 255);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetLineWidth(18, GX_TO_ZERO);
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    for (i = 0; i < 40; i++) {
        line = lines[i];
        if (line != NULL && line->active) {
            GXBegin(GX_LINES, GX_VTXFMT0, 2);
            pos = &line->start;
            GXPosition3f32(pos->x, pos->y, pos->z);
            GXColor1u32(color);
            pos = &line->end;
            GXPosition3f32(pos->x, pos->y, pos->z);
            GXColor1u32(color);
        }
    }
    GXSetLineWidth(6, GX_TO_ZERO);
}

void fn_1_CAF4(HuVecF *pos, HuVecF *vel)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE *particle;
    s32 i;
    OMOBJ *obj;
    s32 mdlId;
    obj = lbl_1_bss_558;
    mdlId = obj->mdlId[0];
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

void fn_1_CBB4(s32 num, float radius, HuVecF *center)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE *particle;
    s32 j;
    s32 i;
    OMOBJ *obj;
    s32 mdlId;
    HuVecF pos;
    HuVecF vel;
    for (j = 0; j < num; j++) {
        pos.x = center->x + radius * M773_RANDS();
        pos.y = center->y + radius * M773_RANDS();
        pos.z = center->z + 10.0 * M773_RANDF();
        vel.x = 5.0 * M773_RANDS();
        vel.y = 2.0 + 4.0 * M773_RANDF();
        vel.z = 3.0 * M773_RANDS();
        obj = lbl_1_bss_558;
        mdlId = obj->mdlId[0];
        particle = Hu3DData[mdlId].hookData;
        data = particle->data;
        for (i = 0; i < particle->maxCnt; i++, data++) {
            if (data->time < 0) {
                data->time = 0;
                data->pos = pos;
                data->accel = vel;
                break;
            }
        }
    }
}

void fn_1_CEC0(s32 parManId, s32 colorNo, s32 time)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE *particle;
    s32 i;
    OMOBJ *obj;
    s32 mdlId;
    obj = lbl_1_bss_558;
    mdlId = obj->mdlId[1];
    particle = Hu3DData[mdlId].hookData;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time < 0) {
            data->time = 0;
            data->parManId = parManId;
            data->color = lbl_1_data_530[colorNo];
            data->accel.y = time;
            data->accel.z = 1.0f;
            break;
        }
    }
}

void fn_1_CFC0(s32 parManId)
{
    HU3D_PARTICLE_DATA *data;
    s32 j;
    HU3D_PARTICLE *particle;
    s32 i;
    OMOBJ *obj;
    s32 mdlId;
    for (j = 0; j < 3; j++) {
        obj = lbl_1_bss_558;
        mdlId = obj->mdlId[1];
        particle = Hu3DData[mdlId].hookData;
        data = particle->data;
        for (i = 0; i < particle->maxCnt; i++, data++) {
            if (data->time < 0) {
                data->time = 0;
                data->parManId = parManId;
                data->color = lbl_1_data_530[j];
                data->accel.y = j * 5;
                data->accel.z = 1.0f;
                break;
            }
        }
    }
}

void fn_1_D0D8(M773_LINE *line)
{
    M773_LINE **p;
    s32 i;
    OMOBJ *obj;
    HU3D_MODEL *model;
    s32 mdlId;
    M773_LINE **lines;
    obj = lbl_1_bss_558;
    mdlId = obj->mdlId[2];
    model = &Hu3DData[mdlId];
    lines = model->hookData;
    p = lines;
    for (i = 0; i < 40; i++, p++) {
        if (*p == NULL) {
            *p = line;
            break;
        }
    }
}
