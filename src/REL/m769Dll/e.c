#include "REL/nomath.h"
#include "REL/m769Dll.h"

s32 fn_1_1244(s32 no);
void fn_1_CBD0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_CE38(HU3D_MODEL *model, Mtx *mtx);
void fn_1_D390(OMOBJ *obj);
void fn_1_D3D4(OMOBJ *obj);
void fn_1_D40C(OMOBJ *obj);
void fn_1_D680(OMOBJ *obj);
void fn_1_D930(OMOBJ *obj);
void fn_1_DAEC(OMOBJ *obj);

extern OMOBJ *lbl_1_bss_B30;
extern OMOBJ *lbl_1_bss_B38;

void fn_1_CA84(OMOBJ *obj)
{
    s32 mdlId;
    HU3D_PARTICLE_DATA *data;
    s32 i;
    HU3D_PARTICLE *particle;
    s32 j;
    ANIMDATA *anim;
    u32 camBit;
    for (i = 0; i < 4; i++) {
        anim = HuSprAnimRead(HuDataSelHeapReadNum(0x930025, HU_MEMNUM_OVL, HEAP_MODEL));
        mdlId = Hu3DParticleCreate(anim, 128);
        obj->mdlId[i] = mdlId;
        particle = Hu3DData[mdlId].hookData;
        Hu3DParticleColSet(mdlId, 239, 237, 233);
        Hu3DParticleBlendModeSet(mdlId, 0);
        Hu3DParticleHookSet(mdlId, fn_1_CBD0);
        camBit = fn_1_1244(i);
        Hu3DModelCameraSet(mdlId, camBit);
        Hu3DModelLayerSet(mdlId, 5);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        data = particle->data;
        for (j = 0; j < particle->maxCnt; j++, data++) {
            data->time = -1;
            data->scale = 0.0f;
        }
    }
}

void fn_1_CBD0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 i;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                data->time++;
                data->scale = 30.0 + 5.0 * M769_RANDF();
                data->zRot = 0.0f;
                data->color.a = 120;
            case 1:
                data->scale += 4.0;
                data->zRot += 0.008726646192371845;
                data->color.a -= 8;
                if (data->scale <= 0.0f || data->color.a > 240) {
                    data->time = -1;
                    data->scale = 0.0f;
                    break;
                }
                VECAdd(&data->pos, &data->accel, &data->pos);
                break;
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
    PPCSync();
}

void fn_1_CD78(OMOBJ *obj)
{
    s32 i;
    s32 mdlId;
    HU3D_MODEL *model;
    M769_PLAYERSUB **list;
    for (i = 0; i < 4; i++) {
        mdlId = Hu3DHookFuncCreate(fn_1_CE38);
        obj->mdlId[i + 4] = mdlId;
        Hu3DModelCameraSet(mdlId, fn_1_1244(i));
        Hu3DModelLayerSet(mdlId, 2);
        model = &Hu3DData[mdlId];
        list = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M769_PLAYERSUB *) * 2, HU_MEMNUM_OVL);
        model->hookData = list;
        memset(list, 0, sizeof(M769_PLAYERSUB *) * 2);
    }
}

void fn_1_CE38(HU3D_MODEL *model, Mtx *mtx)
{
    M769_PLAYERSUB *sub;
    s32 i;
    s32 j;
    M769_PLAYERSUB **list;
    float angle;
    float radius;
    float x;
    float z;
    HuVecF pos;
    Mtx m;
    list = model->hookData;
    GXSetCullMode(GX_CULL_NONE);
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
    for (i = 0; i < 2; i++) {
        sub = list[i];
        if (sub != NULL && sub->unk0) {
            radius = sub->unk8;
            VECAdd(sub->pos, sub->ofs, &pos);
            MTXRotRad(m, 'x', 0.017453292f * sub->unkC);
            MTXTransApply(m, m, pos.x, pos.y, pos.z);
            MTXConcat(*mtx, m, m);
            GXLoadPosMtxImm(m, GX_PNMTX0);
            GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 18);
            GXPosition3f32(0.0f, 0.0f, 0.0f);
            GXColor1u32(0xA0);
            for (j = 0, angle = 0.0f; j < 16; j++, angle += 22.5) {
                z = radius * cos(M_PI * angle / 180.0);
                x = radius * sin(M_PI * angle / 180.0);
                GXPosition3f32(x, 0.0f, z);
                GXColor1u32(0x10);
            }
            GXPosition3f32(0.0f, 0.0f, radius);
            GXColor1u32(0x10);
            GXEnd();
        }
    }
}

void fn_1_D19C(s32 no, HuVecF *pos, HuVecF *vel)
{
    OMOBJ *obj;
    s32 mdlId;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 i;
    obj = lbl_1_bss_B30;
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

void fn_1_D260(M769_PLAYERSUB *sub)
{
    OMOBJ *obj;
    HU3D_MODEL *model;
    s32 mdlId;
    M769_PLAYERSUB **list;
    M769_PLAYERSUB **entry;
    s32 i;
    if (sub != NULL) {
        obj = lbl_1_bss_B30;
        mdlId = obj->mdlId[sub->no + 4];
        model = &Hu3DData[mdlId];
        list = model->hookData;
        for (entry = list, i = 0; i < 2; i++, entry++) {
            if (*entry == NULL) {
                *entry = sub;
                break;
            }
        }
    }
}

void fn_1_D304(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M769_SCOREWORK *work;
    obj = omAddObjEx(objman, 20, 0, 0, -1, fn_1_D390);
    lbl_1_bss_B38 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M769_SCOREWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M769_SCOREWORK));
}

void fn_1_D38C(void) { }

void fn_1_D390(OMOBJ *obj)
{
    fn_1_D40C(obj);
    fn_1_D930(obj);
    obj->objFunc = fn_1_D3D4;
}

void fn_1_D3D4(OMOBJ *obj)
{
    fn_1_D680(obj);
    fn_1_DAEC(obj);
}
