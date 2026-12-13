#include "REL/nomath.h"
#include "REL/m768dll.h"

char lbl_1_data_160[3][16] = { "reel_hook02", "reel_hook00", "reel_hook01" };
HuVecF lbl_1_data_190[3] = { { -250.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 250.0f, 0.0f, 0.0f } };
s16 lbl_1_data_1B4[6] = { 30, 20, 10 };

#define M768_CLAMP(v, lo, hi) (((v) > (hi)) ? (hi) : (((v) < (lo)) ? (lo) : (v)))
#define M768_WRAP(a) (((a) > 180.0f) ? ((a) - 360.0f) : (((a) <= -180.0f) ? (360.0f + (a)) : (a)))

void fn_1_8E48(s16 mdlId, float alpha);
void fn_1_9FA0(M768_OBJECT *object, s16 no);
void fn_1_AA88(M768_OBJECT *object, s16 no);

void fn_1_8E48(s16 mdlId, float alpha)
{
    HSF_MATERIAL *material = Hu3DData[mdlId].hsf->material;
    s32 num = Hu3DData[mdlId].hsf->materialNum;
    s32 i;
    for (i = 0; i < num; material++, i++) {
        material->invAlpha = alpha;
    }
}

#define M768_OBJMDL(field, dataNum, attr)                                       \
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL)); \
    field = mdlId;                                                              \
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);                                   \
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);                                   \
    Hu3DModelCameraSet(mdlId, work2->camera.cameraBit);                         \
    Hu3DModelLayerSet(mdlId, 0);                                                \
    attr(mdlId, HU3D_MOTATTR_LOOP);                                             \
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF)

void fn_1_8EC8(M768_OBJECT *object, M768_WORK *work)
{
    M768_WORK *work2;
    s16 mdlId;
    s32 i;

    work2 = work;
    memset(object, 0, sizeof(M768_OBJECT));
    object->work = work;
    M768_OBJMDL(object->mdlId0, 0x92000B, Hu3DModelAttrReset);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    M768_OBJMDL(object->mdlId4, 0x920011, Hu3DModelAttrSet);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    M768_OBJMDL(object->mdlId5, 0x92000E, Hu3DModelAttrReset);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    M768_OBJMDL(object->mdlId, 0x920010, Hu3DModelAttrReset);
    Hu3DMotionTimeSet(mdlId, 0.0f);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    for (i = 0; i < 3; i++) {
        M768_OBJMDL(object->mdlId1[i], 0x92000C, Hu3DModelAttrSet);
        Hu3DMotionSpeedSet(mdlId, 0.0f);
        M768_OBJMDL(object->mdlId2[i], 0x92000D, Hu3DModelAttrSet);
        Hu3DMotionSpeedSet(mdlId, 0.0f);
        M768_OBJMDL(object->mdlId3[i], 0x92000F, Hu3DModelAttrReset);
        Hu3DMotionSpeedSet(mdlId, 0.0f);
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x920012, HU_MEMNUM_OVL, HEAP_MODEL));
        object->mdlId6[i] = mdlId;
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, (i == 1) ? 180.0f : ((i == 0) ? -15.0f : 15.0f), 0.0f);
        Hu3DModelCameraSet(mdlId, work2->camera.cameraBit);
        Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
        Hu3DModelLayerSet(mdlId, 1);
        Hu3DMotionSpeedSet(mdlId, 0.0f);
        Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        object->unk58[i] = -1;
    }
}

void fn_1_9610(M768_OBJECT *object)
{
    s32 i;
    for (i = 0; i < 3; i++) {
        Hu3DModelKill(object->mdlId6[i]);
        Hu3DModelKill(object->mdlId1[i]);
        Hu3DModelKill(object->mdlId2[i]);
        Hu3DModelKill(object->mdlId3[i]);
    }
    Hu3DModelKill(object->mdlId);
    Hu3DModelKill(object->mdlId5);
    Hu3DModelKill(object->mdlId4);
    Hu3DModelKill(object->mdlId0);
    memset(object, 0, sizeof(M768_OBJECT));
}

void fn_1_96C4(M768_OBJECT *object)
{
    M768_WORK *work;
    M768_PLAYER *player;
    M768_CAMERA *camera;
    M768_STAGE *stage;
    float t;
    s32 i;
    MtxPtr mtxP;
    Mtx mtx;

    work = object->work;
    player = &work->player[0];
    camera = &work->camera;
    stage = &work->stage;
    switch (object->mode) {
        case 0:
            Hu3DModelAttrSet(object->mdlId0, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(object->mdlId4, HU3D_ATTR_DISPOFF);
            for (i = 0; i < 3; i++) {
                Hu3DModelAttrSet(object->mdlId1[i], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(object->mdlId2[i], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(object->mdlId3[i], HU3D_ATTR_DISPOFF);
            }
            object->mode++;
            object->time = 0;
            break;
        case 1:
            break;
        case 20:
            Hu3DModelAttrReset(object->mdlId0, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(object->mdlId4, HU3D_ATTR_DISPOFF);
            for (i = 0; i < 3; i++) {
                Hu3DModelAttrReset(object->mdlId1[i], HU3D_ATTR_DISPOFF);
                Hu3DModelPosSet(object->mdlId3[i], lbl_1_data_190[i].x, 3000.0f, lbl_1_data_190[i].z);
                Hu3DModelPosSet(object->mdlId6[i], lbl_1_data_190[i].x, 0.0f, lbl_1_data_190[i].z);
                Hu3DModelAttrReset(object->mdlId3[i], HU3D_ATTR_DISPOFF);
            }
            Hu3DMotionSpeedSet(object->mdlId0, 0.6f);
            Hu3DModelAttrReset(object->mdlId5, HU3D_ATTR_DISPOFF);
            Hu3DMotionSpeedSet(object->mdlId5, 0.6f);
            object->mode++;
            object->time = 0;
            break;
        case 21:
            if (object->time == 48) {
                omVibrate(player->unk10, 30, 7, 3);
                fn_1_3BE4(camera, 30, 20.0f, 0.95f, 95.0f);
            }
            else if (object->time == 120) {
                Hu3DMotionSpeedSet(object->mdlId4, 1.0f);
            }
            if (object->time >= 180) {
                Hu3DModelAttrSet(object->mdlId5, HU3D_ATTR_DISPOFF);
                object->mode++;
                object->time = 0;
            }
            break;
        case 22:
            t = object->time / 30.0f;
            t = M768_CLAMP(t, 0.0f, 1.0f);
            for (i = 0; i < 3; i++) {
                Hu3DModelPosSet(object->mdlId3[i], lbl_1_data_190[i].x, 3000.0f * (1.0f - t), lbl_1_data_190[i].z);
            }
            if (object->time == 28) {
                for (i = 0; i < 3; i++) {
                    Hu3DModelAttrReset(object->mdlId6[i], HU3D_ATTR_DISPOFF);
                    Hu3DMotionSpeedSet(object->mdlId6[i], 1.0f);
                }
            }
            if (object->time >= 60) {
                Hu3DModelAttrReset(object->mdlId, HU3D_ATTR_DISPOFF);
                object->mode++;
                object->time = 0;
            }
            break;
        case 23:
            if (object->time >= 30) {
                for (i = 0; i < 3; i++) {
                    Hu3DModelAttrSet(object->mdlId6[i], HU3D_ATTR_DISPOFF);
                }
                object->mode = 40;
                object->time = 0;
            }
            break;
        case 40:
            for (i = 0; i < 3; i++) {
                object->unkC[i] = 20;
            }
            object->mode++;
            object->time = 0;
            break;
        case 41:
            break;
        case 60:
            Hu3DModelAttrReset(object->mdlId4, HU3D_MOTATTR_LOOP);
            Hu3DModelAttrSet(object->mdlId, HU3D_ATTR_DISPOFF);
            for (i = 0; i < 3; i++) {
                fn_1_CA2C(camera->cameraBit, &lbl_1_data_190[i], 1);
            }
            object->mode++;
            object->time = 0;
            break;
        case 61:
            t = object->time / 30.0f;
            for (i = 0; i < 3; i++) {
                Hu3DModelRotSet(object->mdlId3[i], 0.0f, M768_WRAP(1080.0f * t), 0.0f);
                Hu3DModelScaleSet(object->mdlId3[i], 1.0f - t, 1.0f + t, 1.0f - t);
                if (object->unk58[i] >= 0) {
                    fn_1_5C4(object->unk58[i]);
                    object->unk58[i] = -1;
                }
            }
            if (object->time >= 30) {
                Hu3DModelAttrSet(object->mdlId0, HU3D_MOTATTR_REV);
                Hu3DMotionSpeedSet(object->mdlId0, 1.2f);
                object->mode++;
                object->time = 0;
            }
            break;
        case 62:
            if (object->time >= 100) {
                Hu3DModelAttrSet(object->mdlId0, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(object->mdlId4, HU3D_ATTR_DISPOFF);
                for (i = 0; i < 3; i++) {
                    Hu3DModelAttrSet(object->mdlId1[i], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrSet(object->mdlId3[i], HU3D_ATTR_DISPOFF);
                }
                object->mode++;
                object->time = 0;
            }
            break;
        case 63:
            object->mode = 0;
            object->time = 0;
            break;
    }
    for (i = 0; i < 3; i++) {
        fn_1_9FA0(object, i);
    }
    for (i = 0; i < 3; i++) {
        Hu3DModelObjMtxGet(object->mdlId0, lbl_1_data_160[i], mtx);
        mtxP = Hu3DData[object->mdlId1[i]].mtx;
        MTXCopy(mtx, mtxP);
        mtxP = Hu3DData[object->mdlId2[i]].mtx;
        MTXCopy(mtx, mtxP);
    }
    object->time++;
}

void fn_1_9FA0(M768_OBJECT *object, s16 no)
{
    M768_WORK *work;
    M768_PLAYER *player;
    M768_CAMERA *camera;
    M768_STAGE *stage;
    s32 cur;
    s32 prev;
    s16 v;
    float t;
    s16 mdlIdA;
    HSF_MATERIAL *materialA;
    s32 numA;
    s32 iA;
    s16 mdlIdB;
    HSF_MATERIAL *materialB;
    s32 numB;
    s32 iB;

    work = object->work;
    player = &work->player[0];
    camera = &work->camera;
    stage = &work->stage;
    switch (object->unkC[no]) {
        case 0:
            object->unk4C[no] = 0.0f;
            object->unk14[no] = 0;
            break;
        case 20:
            if (object->unk58[no] < 0) {
                object->unk58[no] = fn_1_59C((no == 0) ? 0x717 : ((no == 1) ? 0x716 : 0x718));
            }
            object->unk4C[no] += 0.02f + 0.1f * object->unk4C[no];
            object->unk4C[no] = M768_CLAMP(object->unk4C[no], 0.0f, 1.0f);
            if (object->unk4C[no] >= 1.0f) {
                object->unkC[no] = 40;
                object->unk14[no] = 0;
            }
            break;
        case 40:
            object->unk4C[no] = 1.0f;
            break;
        case 60:
            if (object->unk58[no] >= 0) {
                fn_1_5C4(object->unk58[no]);
                object->unk58[no] = -1;
            }
            object->unk4C[no] -= 0.05f * object->unk4C[no];
            object->unk4C[no] = M768_CLAMP(object->unk4C[no], 0.2f, 1.0f);
            prev = object->unk20[no] % ((lbl_1_data_1B4[no] * 100) / 4);
            cur = object->unk20[no] + (s32)(100.0f * object->unk4C[no]);
            cur = cur % ((lbl_1_data_1B4[no] * 100) / 4);
            if (object->unk4C[no] <= 0.2f && cur < prev) {
                object->unk4C[no] = 0.0f;
                v = (object->unk20[no] / ((lbl_1_data_1B4[no] * 100) / 4)) % 4;
                if (v == 3) {
                    object->unkC[no] = 100;
                    object->unk14[no] = 0;
                    fn_1_59C((no == 0) ? 0x71D : ((no == 1) ? 0x71C : 0x71E));
                    if (no >= 2) {
                        player->unkB8 = 1;
                    }
                }
                else {
                    fn_1_59C((no == 0) ? 0x71A : ((no == 1) ? 0x719 : 0x71B));
                    object->unkC[no] = 80;
                    object->unk14[no] = 0;
                }
            }
            break;
        case 80:
            if (object->unk14[no] >= 30) {
                if (work->mode == 4) {
                    object->unkC[no] = 20;
                    object->unk14[no] = 0;
                }
                else {
                    object->unkC[no] = 0;
                    object->unk14[no] = 0;
                }
            }
            break;
        case 100:
            Hu3DModelAttrReset(object->mdlId2[no], HU3D_ATTR_DISPOFF);
            Hu3DMotionSpeedSet(object->mdlId2[no], 0.1f);
            mdlIdA = object->mdlId2[no];
            materialA = Hu3DData[mdlIdA].hsf->material;
            numA = Hu3DData[mdlIdA].hsf->materialNum;
            for (iA = 0; iA < numA; materialA++, iA++) {
                materialA->invAlpha = 1.0f;
            }
            object->unkC[no]++;
            object->unk14[no] = 0;
        case 101:
            Hu3DMotionSpeedSet(object->mdlId4, 10.0f);
            t = object->unk14[no] / 30.0f;
            t = 1.0f - M768_CLAMP(t, 0.0f, 1.0f);
            t = 0.5f + 0.5f * t;
            mdlIdB = object->mdlId2[no];
            materialB = Hu3DData[mdlIdB].hsf->material;
            numB = Hu3DData[mdlIdB].hsf->materialNum;
            for (iB = 0; iB < numB; materialB++, iB++) {
                materialB->invAlpha = t;
            }
            if (object->unk14[no] >= 30) {
                object->unkC[no]++;
                object->unk14[no] = 0;
            }
            break;
        case 102:
            Hu3DMotionSpeedSet(object->mdlId4, 10.0f);
            if (object->unk14[no] >= 90) {
                Hu3DMotionSpeedSet(object->mdlId4, 1.0f);
                object->unkC[no]++;
                object->unk14[no] = 0;
            }
            break;
        case 103:
            break;
    }
    object->unk20[no] += (s32)(100.0f * object->unk4C[no]);
    t = (float)(object->unk20[no] % (lbl_1_data_1B4[no] * 100)) / (float)(lbl_1_data_1B4[no] * 100);
    Hu3DMotionTimeSet(object->mdlId1[no], t * Hu3DMotionMaxTimeGet(object->mdlId1[no]));
    object->unk14[no]++;
}

void fn_1_AA88(M768_OBJECT *object, s16 no)
{
    Hu3DMotionTimeSet(object->mdlId3[no], 0.0f);
    Hu3DMotionSpeedSet(object->mdlId3[no], 1.0f);
    if (object->unkC[no] == 40) {
        object->unkC[no] = 60;
        object->unk14[no] = 0;
    }
}
