#include "REL/nomath.h"
#include "REL/m771Dll.h"

void fn_1_E714(void);
void fn_1_E718(OMOBJ *obj);
void fn_1_E71C(OMOBJ *obj);
void fn_1_E83C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);

extern OMOBJ *lbl_1_bss_6A0;
extern OMOBJMAN *lbl_1_bss_6A4;

void fn_1_E66C(OMOBJMAN *objman)
{
    OMOBJ *obj;
    s32 *work;
    lbl_1_bss_6A4 = objman;
    obj = omAddObjEx(lbl_1_bss_6A4, 16, 1, 0, -1, fn_1_E718);
    lbl_1_bss_6A0 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(s32), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(s32));
    fn_1_E71C(obj);
}

void fn_1_E714(void)
{
}

void fn_1_E718(OMOBJ *obj)
{
}

void fn_1_E71C(OMOBJ *obj)
{
    HU3D_PARTICLE_DATA *data;
    s16 mdlId;
    HU3D_PARTICLE *particle;
    s32 i;
    ANIMDATA *anim;
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x95001F, HU_MEMNUM_OVL, HEAP_MODEL));
    mdlId = Hu3DParticleCreate(anim, 80);
    obj->mdlId[0] = mdlId;
    particle = Hu3DData[mdlId].hookData;
    Hu3DParticleColSet(mdlId, 255, 255, 255);
    Hu3DParticleBlendModeSet(mdlId, 0);
    Hu3DParticleHookSet(mdlId, fn_1_E83C);
    Hu3DModelLayerSet(mdlId, 4);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

void fn_1_E83C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 i;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                data->time++;
                data->scale = 50.0 + 20.0 * M771_RANDF();
                data->zRot = 0.0f;
                data->color.a = 100;
            case 1:
                data->scale += 4.0;
                data->zRot += 0.008726646192371845;
                data->color.a -= 3;
                if (data->pos.y < -100.0 || data->scale <= 0.0f || data->color.a == 0 || data->color.a > 240) {
                    data->time = -1;
                    data->scale = 0.0f;
                    break;
                }
                VECAdd(&data->pos, &data->accel, &data->pos);
                data->accel.x *= 0.98;
                data->accel.y -= 0.03;
                data->accel.z *= 0.98;
                break;
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
    PPCSync();
}

static inline void M771SmokeAdd(HuVecF *pos, HuVecF *vel)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE *particle;
    s32 i;
    OMOBJ *obj;
    s16 mdlId;
    obj = lbl_1_bss_6A0;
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

void fn_1_EA5C(HuVecF *pos, HuVecF *vel)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE *particle;
    s32 i;
    OMOBJ *obj;
    s16 mdlId;
    obj = lbl_1_bss_6A0;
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

void fn_1_EB20(HuVecF *center, float radius, s32 num)
{
    s32 i;
    float s;
    float c;
    float angle;
    HuVecF pos;
    HuVecF vel;
    for (i = 0; i < num; i++) {
        angle = 360.0 * M771_RANDF();
        s = sin(M_PI * angle / 180.0);
        c = cos(M_PI * angle / 180.0);
        pos.x = center->x + s * radius + 15.0 * M771_RANDS();
        pos.y = 20.0 + (center->y + 40.0 * M771_RANDF());
        pos.z = center->z + c * radius + 15.0 * M771_RANDS();
        vel.x = s + 2.0 * M771_RANDS();
        vel.y = 4.0 + 2.0 * M771_RANDF();
        vel.z = c + 2.0 * M771_RANDS();
        M771SmokeAdd(&pos, &vel);
    }
}
