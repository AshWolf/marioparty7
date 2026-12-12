#include "REL/nomath.h"
#include "REL/m765dll.h"

extern M765_WORK *lbl_1_bss_0;

/* Almost matching: the target uses r4 instead of r3 as its scratch register (r3, the unused
   first parameter, seems to stay live). Everything else matches. */
void fn_1_5688(void *unused, s16 *arg)
{
    M765_WORK *work = lbl_1_bss_0;
    M765_EFFECT *effect = &work->effect;
    M765_CAMERA *camera = &work->camera;
    M765_OBJECT *object;
    s32 i;
    s16 *p;
    s32 no;
    s32 seNo;
    HuVecF *tmpP;
    HuVecF pos;
    HuVecF scr;
    HuVecF tmp;
    if (arg) {
        p = arg;
        no = *p;
        if (no >= 0 && no < 9) {
            object = &effect->object[no];
            if (object->mode == 2) {
                for (i = 0; i < 4; i++) {
                    if (effect->unk1390[i] == 0) {
                        object->time = 300;
                        pos = object->pos;
                        pos.y += 75.0f;
                        effect->unk1390[i] = 1;
                        effect->unk12B0[i] = pos;
                        break;
                    }
                }
                if (work->mode == 4) {
                    Hu3D3Dto2D(&object->pos, camera->cameraBit, &scr);
                    seNo = fn_1_5DC(0x6D9);
                    tmp = scr;
                    tmpP = &tmp;
                    fn_1_80C(seNo, tmpP, 1, 1);
                }
                object->time = 300;
                if (object->col) {
                    MgPlayerColDisable(object->col);
                    object->col = NULL;
                }
            }
        }
    }
}

void fn_1_581C(M765_OBJECT *object, s16 no, M765_EFFECT *effect)
{
    M765_EFFECT *eff = effect;
    M765_WORK *work = eff->work;
    M765_CAMERA *camera = &work->camera;
    HU3D_MODELID mdlId;
    memset(object, 0, sizeof(M765_OBJECT));
    object->effect = effect;
    object->no = no;
    object->no2 = no;
    if (object == &effect->object[0]) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x8F001A, HU_MEMNUM_OVL, HEAP_MODEL));
        object->mdlId = mdlId;
    }
    else {
        mdlId = Hu3DModelLink(effect->object[0].mdlId);
        object->mdlId = mdlId;
    }
    object->pos = (HuVecF) { 0.0f, 0.0f, 0.0f };
    Hu3DModelPosSetV(mdlId, &object->pos);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, work->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 4.0f);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    object->col = NULL;
}

void fn_1_5998(M765_OBJECT *object)
{
    M765_EFFECT *effect = object->effect;
    M765_WORK *work = effect->work;
    if (object->col) {
        MgPlayerColDisable(object->col);
        object->col = NULL;
    }
    Hu3DModelKill(object->mdlId);
    memset(object, 0, sizeof(M765_OBJECT));
}
