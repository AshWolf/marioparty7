#include "REL/nomath.h"
#include "REL/m772Dll.h"

s32 fn_1_A594(u32 no);
void fn_1_A634(u32 no, HuVecF *pos);
void fn_1_DE54(OMOBJMAN *objman);
void fn_1_DF0C(void);
void fn_1_DF10(OMOBJ *obj);
void fn_1_DF14(OMOBJ *obj);
void fn_1_E01C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_E198(OMOBJ *obj);
void fn_1_E2A0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_E500(OMOBJ *obj);
void fn_1_E5A0(HU3D_MODEL *model, Mtx *mtx);
void fn_1_E950(HuVecF *pos, HuVecF *vel);
void fn_1_EA10(HuVecF *center, float radius, s32 num);
void fn_1_EE74(s32 parManId, s32 colorNo, s32 time);
void fn_1_EF74(s32 parManId);
void fn_1_F08C(M772_SHADOW *line);

GXColor lbl_1_data_1258[4] = {
    { 0x9E, 0xF9, 0x9E, 0xFF },
    { 0xFD, 0xF9, 0xC9, 0xFF },
    { 0xFB, 0xC9, 0xDF, 0xFF },
    { 0xC7, 0xA8, 0xE4, 0xFF },
};
extern OMOBJMAN *lbl_1_bss_1B3C;
extern OMOBJ *lbl_1_bss_1B38;

void fn_1_DE54(OMOBJMAN *objman)
{
    OMOBJ *obj;
    s32 *work;
    lbl_1_bss_1B3C = objman;
    obj = omAddObjEx(lbl_1_bss_1B3C, 18, 3, 0, -1, fn_1_DF10);
    lbl_1_bss_1B38 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(s32), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(s32));
    fn_1_DF14(obj);
    fn_1_E198(obj);
    fn_1_E500(obj);
}

void fn_1_DF0C(void)
{
}

void fn_1_DF10(OMOBJ *obj)
{
}

void fn_1_DF14(OMOBJ *obj)
{
    HU3D_PARTICLE_DATA *data;
    s32 mdlId;
    HU3D_PARTICLE *particle;
    s32 i;
    ANIMDATA *anim;
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x96001C, HU_MEMNUM_OVL, HEAP_MODEL));
    mdlId = Hu3DParticleCreate(anim, 80);
    obj->mdlId[0] = mdlId;
    particle = Hu3DData[mdlId].hookData;
    Hu3DParticleBlendModeSet(mdlId, 0);
    Hu3DParticleHookSet(mdlId, fn_1_E01C);
    Hu3DModelLayerSet(mdlId, 5);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

void fn_1_E01C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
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
                data->scale = 30.0 + 10.0 * M772_RANDF();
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

void fn_1_E198(OMOBJ *obj)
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
    Hu3DParticleHookSet(mdlId, fn_1_E2A0);
    Hu3DModelLayerSet(mdlId, 6);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

void fn_1_E2A0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 i;
    s32 active;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time < 0) {
            continue;
        }
        active = fn_1_A594(data->parManId);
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
        fn_1_A634(data->parManId, &data->pos);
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

void fn_1_E500(OMOBJ *obj)
{
    s32 mdlId;
    HU3D_MODEL *model;
    M772_SHADOW **list;
    mdlId = Hu3DHookFuncCreate(fn_1_E5A0);
    obj->mdlId[2] = mdlId;
    Hu3DModelLayerSet(mdlId, 1);
    model = &Hu3DData[mdlId];
    list = HuMemDirectMallocNum(HEAP_HEAP, 40 * sizeof(M772_SHADOW *), HU_MEMNUM_OVL);
    model->hookData = list;
    memset(list, 0, 40 * sizeof(M772_SHADOW *));
}

void fn_1_E5A0(HU3D_MODEL *model, Mtx *mtx)
{
    M772_SHADOW *shadow;
    s32 i;
    s32 j;
    M772_SHADOW **list;
    float angle;
    float radius;
    float x;
    float z;
    HuVecF *pos;
    GXColor inner;
    GXColor outer;
    Mtx m;
    list = model->hookData;
    GXSetCullMode(GX_CULL_BACK);
    GXSetZMode(GX_TRUE, GX_GREATER, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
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
    for (i = 0; i < 40; i++) {
        shadow = list[i];
        if (shadow != NULL && shadow->active) {
            *(u32 *)&inner = 0;
            inner.a = 176.0f * shadow->alpha;
            *(u32 *)&outer = 0;
            outer.a = 24.0f * shadow->alpha;
            radius = shadow->radius;
            pos = shadow->pos;
            MTXRotRad(m, 'z', 0.017453292f * shadow->rot);
            MTXTransApply(m, m, pos->x, pos->y, pos->z);
            MTXConcat(*mtx, m, m);
            GXLoadPosMtxImm(m, GX_PNMTX0);
            GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 18);
            GXPosition3f32(0.0f, 0.0f, 0.0f);
            GXColor1u32(*(u32 *)&inner);
            for (j = 0, angle = 0.0f; j < 16; j++, angle += 22.5) {
                z = radius * cos(M_PI * angle / 180.0);
                x = radius * sin(M_PI * angle / 180.0);
                GXPosition3f32(x, 0.0f, z);
                GXColor1u32(*(u32 *)&outer);
            }
            GXPosition3f32(0.0f, 0.0f, radius);
            GXColor1u32(*(u32 *)&outer);
        }
    }
}

void fn_1_E950(HuVecF *pos, HuVecF *vel)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE *particle;
    s32 i;
    OMOBJ *obj;
    s32 mdlId;
    obj = lbl_1_bss_1B38;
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

static inline void M772SmokeAdd(HuVecF *pos, HuVecF *vel)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE *particle;
    s32 i;
    OMOBJ *obj;
    s32 mdlId;
    obj = lbl_1_bss_1B38;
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

void fn_1_EA10(HuVecF *center, float radius, s32 num)
{
    s32 i;
    float s;
    float c;
    float angle;
    float step;
    HuVecF pos;
    HuVecF vel;
    angle = 360.0 * M772_RANDF();
    step = 360.0 / (float)num;
    for (i = 0; i < num; i++, angle += step) {
        s = sin(M_PI * angle / 180.0);
        c = cos(M_PI * angle / 180.0);
        pos.x = center->x + s * radius + 30.0 * M772_RANDS();
        pos.y = 10.0 + (center->y + 20.0 * M772_RANDF());
        pos.z = center->z + c * radius + 30.0 * M772_RANDS();
        vel.x = 2.0 * s + M772_RANDS();
        vel.y = 0.3 + 0.3 * M772_RANDF();
        vel.z = 2.0 * c + M772_RANDS();
        M772SmokeAdd(&pos, &vel);
    }
}

void fn_1_EE74(s32 parManId, s32 colorNo, s32 time)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE *particle;
    s32 i;
    OMOBJ *obj;
    s32 mdlId;
    obj = lbl_1_bss_1B38;
    mdlId = obj->mdlId[1];
    particle = Hu3DData[mdlId].hookData;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time < 0) {
            data->time = 0;
            data->parManId = parManId;
            data->color = lbl_1_data_1258[colorNo];
            data->accel.y = time;
            data->accel.z = 1.0f;
            break;
        }
    }
}

void fn_1_EF74(s32 parManId)
{
    HU3D_PARTICLE_DATA *data;
    s32 j;
    HU3D_PARTICLE *particle;
    s32 i;
    OMOBJ *obj;
    s32 mdlId;
    for (j = 0; j < 3; j++) {
        obj = lbl_1_bss_1B38;
        mdlId = obj->mdlId[1];
        particle = Hu3DData[mdlId].hookData;
        data = particle->data;
        for (i = 0; i < particle->maxCnt; i++, data++) {
            if (data->time < 0) {
                data->time = 0;
                data->parManId = parManId;
                data->color = lbl_1_data_1258[j];
                data->accel.y = j * 5;
                data->accel.z = 1.0f;
                break;
            }
        }
    }
}

void fn_1_F08C(M772_SHADOW *line)
{
    M772_SHADOW **p;
    s32 i;
    OMOBJ *obj;
    HU3D_MODEL *model;
    s32 mdlId;
    M772_SHADOW **list;
    if (line == NULL) {
        return;
    }
    obj = lbl_1_bss_1B38;
    mdlId = obj->mdlId[2];
    model = &Hu3DData[mdlId];
    list = model->hookData;
    p = list;
    for (i = 0; i < 40; i++, p++) {
        if (*p == NULL) {
            *p = line;
            break;
        }
    }
}
