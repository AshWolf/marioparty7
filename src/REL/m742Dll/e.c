#include "REL/nomath.h"
#include "REL/m742Dll.h"

s32 fn_1_2194(s32 no);
void fn_1_F004(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_F2DC(HU3D_MODEL *model, Mtx *mtx);
void fn_1_F6B0(s32 no, HuVecF *center, float range, float base, float height, s32 num);

extern OMOBJ *lbl_1_bss_FB0;

void fn_1_EEB8(OMOBJ *obj)
{
    s32 mdlId;
    HU3D_PARTICLE_DATA *data;
    s32 i;
    HU3D_PARTICLE *particle;
    s32 j;
    ANIMDATA *anim;
    u32 camBit;
    for (i = 0; i < 2; i++) {
        anim = HuSprAnimRead(HuDataSelHeapReadNum(0x780014, HU_MEMNUM_OVL, HEAP_MODEL));
        mdlId = Hu3DParticleCreate(anim, 128);
        obj->mdlId[i] = mdlId;
        particle = Hu3DData[mdlId].hookData;
        Hu3DParticleColSet(mdlId, 218, 203, 158);
        Hu3DParticleBlendModeSet(mdlId, 0);
        Hu3DParticleHookSet(mdlId, fn_1_F004);
        camBit = fn_1_2194(i);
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

void fn_1_F004(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 i;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                data->time++;
                data->scale = 10.0 + 5.0 * M742_RANDF();
                data->zRot = 0.0f;
                data->color.a = 180;
            case 1:
                data->scale += 4.0;
                data->zRot += 0.008726646192371845;
                data->color.a -= 4;
                if (data->pos.y < -100.0 || data->scale <= 0.0f || data->color.a > 240) {
                    data->time = -1;
                    data->scale = 0.0f;
                    break;
                }
                VECAdd(&data->pos, &data->accel, &data->pos);
                data->accel.x *= 0.95;
                data->accel.y -= 0.1;
                data->accel.z *= 0.95;
                break;
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
    PPCSync();
}

void fn_1_F218(OMOBJ *obj)
{
    s32 i;
    s16 mdlId;
    HU3D_MODEL *model;
    M742_PLAYERSUB **list;
    for (i = 0; i < 2; i++) {
        mdlId = Hu3DHookFuncCreate(fn_1_F2DC);
        obj->mdlId[i + 2] = mdlId;
        Hu3DModelCameraSet(mdlId, fn_1_2194(i));
        Hu3DModelLayerSet(mdlId, 3);
        model = &Hu3DData[mdlId];
        list = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M742_PLAYERSUB *) * 4, HU_MEMNUM_OVL);
        model->hookData = list;
        memset(list, 0, sizeof(M742_PLAYERSUB *) * 4);
    }
}

void fn_1_F2DC(HU3D_MODEL *model, Mtx *mtx)
{
    M742_PLAYERSUB *sub;
    s32 i;
    s32 j;
    M742_PLAYERSUB **list;
    float angle;
    float radius;
    float x;
    float z;
    HuVecF pos;
    Mtx m;
    list = model->hookData;
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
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
    for (i = 0; i < 4; i++) {
        sub = list[i];
        if (sub != NULL && sub->on) {
            radius = sub->radius;
            VECAdd(sub->pos, sub->ofs, &pos);
            MTXTrans(m, pos.x, pos.y, pos.z);
            MTXConcat(*mtx, m, m);
            GXLoadPosMtxImm(m, GX_PNMTX0);
            GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 22);
            GXPosition3f32(0.0f, 0.0f, 0.0f);
            GXColor1u32(0x80);
            for (j = 0, angle = 0.0f; j < 20; j++, angle += 18.0) {
                z = radius * cos(M_PI * angle / 180.0);
                x = radius * sin(M_PI * angle / 180.0);
                GXPosition3f32(x, 0.0f, z);
                GXColor1u32(0x50);
            }
            GXPosition3f32(0.0f, 0.0f, radius);
            GXColor1u32(0x50);
            GXEnd();
        }
    }
}

void fn_1_F5EC(s32 no, HuVecF *pos, HuVecF *vel)
{
    OMOBJ *obj;
    s32 mdlId;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 i;
    obj = lbl_1_bss_FB0;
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

void fn_1_F6B0(s32 no, HuVecF *center, float range, float base, float height, s32 num)
{
    float x;
    float z;
    float angle;
    float r;
    s32 i;
    s32 j;
    OMOBJ *obj;
    s32 mdlId;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    HuVecF pos;
    HuVecF vel;
    for (i = 0; i < num; i++) {
        angle = 360.0 * M742_RANDF();
        r = base + range * M742_RANDF();
        x = r * sin(M_PI * angle / 180.0);
        z = r * cos(M_PI * angle / 180.0);
        pos.x = center->x + x;
        pos.y = center->y + height * M742_RANDF();
        pos.z = center->z + z;
        vel.x = 0.1 * x + 0.1 * M742_RANDS();
        vel.y = 2.0 + 2.0 * M742_RANDF();
        vel.z = 0.1 * z + 0.1 * M742_RANDS();
        obj = lbl_1_bss_FB0;
        mdlId = obj->mdlId[no];
        particle = Hu3DData[mdlId].hookData;
        data = particle->data;
        for (j = 0; j < particle->maxCnt; j++, data++) {
            if (data->time < 0) {
                data->time = 0;
                data->pos = pos;
                data->accel = vel;
                break;
            }
        }
    }
}

void fn_1_FA88(M742_PLAYERSUB *sub)
{
    OMOBJ *obj;
    HU3D_MODEL *model;
    s16 mdlId;
    M742_PLAYERSUB **list;
    M742_PLAYERSUB **entry;
    s32 i;
    if (sub != NULL) {
        obj = lbl_1_bss_FB0;
        mdlId = obj->mdlId[sub->no + 2];
        model = &Hu3DData[mdlId];
        list = model->hookData;
        for (entry = list, i = 0; i < 4; i++, entry++) {
            if (*entry == NULL) {
                *entry = sub;
                break;
            }
        }
    }
}

