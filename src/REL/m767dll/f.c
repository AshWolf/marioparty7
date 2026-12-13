#include "REL/nomath.h"
#include "REL/m767dll.h"

#define M767_ABS(x) (((x) >= 0.0f) ? (x) : -(x))
#define M767_WRAP(a) (((a) > 180.0f) ? ((a) - 360.0f) : (((a) <= -180.0f) ? (360.0f + (a)) : (a)))

HuVecF lbl_1_data_4B8[5] = {
    { -400.0f, 0.0f, -200.0f },
    { 0.0f, 0.0f, -200.0f },
    { 400.0f, 0.0f, -200.0f },
    { -200.0f, 0.0f, 300.0f },
    { 200.0f, 0.0f, 300.0f },
};

void fn_1_AA70(M767_STAGEOBJ *obj);

void fn_1_9E68(M767_STAGEOBJ *obj, M767_STAGE *stage, s16 idx)
{
    M767_STAGE *stage2;
    M767_WORK *work;
    M767_CAMERA *camera;
    s16 mdlId;
    HSF_MATERIAL *material;
    s32 num;
    s32 i;
    HuVecF pos;

    stage2 = stage;
    work = stage2->work;
    camera = &work->camera;
    memset(obj, 0, sizeof(M767_STAGEOBJ));
    obj->stage = stage;
    obj->idx = idx;
    obj->pos = lbl_1_data_4B8[idx];
    obj->pos.y = 3000.0f;
    obj->rot = (HuVecF) { 0.0f, 0.0f, 0.0f };
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x91000B, HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mdlIdA = mdlId;
    Hu3DModelPosSetV(mdlId, &obj->pos);
    Hu3DModelRotSetV(mdlId, &obj->rot);
    Hu3DModelCameraSet(mdlId, camera->cameraBit);
    Hu3DModelLayerSet(mdlId, 1);
    Hu3DModelScaleSet(mdlId, 0.75f, 0.75f, 0.75f);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x91000C, HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mdlIdB = mdlId;
    Hu3DModelPosSet(mdlId, obj->pos.x, 0.0f, obj->pos.z);
    Hu3DModelRotSetV(mdlId, &obj->rot);
    Hu3DModelCameraSet(mdlId, camera->cameraBit);
    Hu3DModelScaleSet(mdlId, 0.75f, 0.75f, 0.75f);
    Hu3DModelLayerSet(mdlId, 1);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x91000D, HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mdlIdC = mdlId;
    pos = obj->pos;
    pos.y = 0.0f;
    Hu3DModelPosSetV(mdlId, &pos);
    Hu3DModelRotSetV(mdlId, &obj->rot);
    Hu3DModelCameraSet(mdlId, camera->cameraBit);
    Hu3DModelScaleSet(mdlId, 1.5f, 1.5f, 1.5f);
    Hu3DModelLayerSet(mdlId, 1);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    material = Hu3DData[mdlId].hsf->material;
    num = Hu3DData[mdlId].hsf->materialNum;
    for (i = 0; i < num; material++, i++) {
        material->color[0] = material->color[1] = material->color[2] = 255;
        material->invAlpha = 1.0f;
    }
}

void fn_1_A1FC(M767_STAGEOBJ *obj)
{
    Hu3DModelKill(obj->mdlIdC);
    Hu3DModelKill(obj->mdlIdB);
    Hu3DModelKill(obj->mdlIdA);
    memset(obj, 0, sizeof(M767_STAGEOBJ));
}

static inline void fn_1_A24C_Pan(s32 seNo, HuVecF pos)
{
    HuVecF *p = &pos;
    fn_1_7C0(seNo, p, 0, 1);
}

void fn_1_A24C(M767_STAGEOBJ *obj)
{
    M767_STAGE *stage;
    M767_WORK *work;
    M767_PLAYER *player;
    M767_CAMERA *camera;
    s32 seNo;
    float t;
    float rotY;
    HuVecF effPos;
    HuVecF pos2D;

    stage = obj->stage;
    work = stage->work;
    player = &work->player[0];
    camera = &work->camera;
    switch (obj->mode) {
        case 0:
            Hu3DModelAttrSet(obj->mdlIdA, HU3D_ATTR_DISPOFF);
            break;
        case 10:
            Hu3DModelAttrReset(obj->mdlIdA, HU3D_ATTR_DISPOFF);
            obj->pos.y = 3000.0f;
            obj->vel = 0.0f;
            obj->mode++;
            obj->time = 0;
        case 11:
            if (obj->pos.y > 100.0f && obj->pos.y + obj->vel <= 100.0f) {
                Hu3DModelAttrReset(obj->mdlIdC, HU3D_ATTR_DISPOFF);
                Hu3DMotionSpeedSet(obj->mdlIdC, 1.0f);
            }
            if (obj->pos.y > 1000.0f && obj->pos.y + obj->vel <= 1000.0f) {
                Hu3DMotionSpeedSet(obj->mdlIdB, 1.0f);
            }
            obj->vel -= 1.5f;
            obj->pos.y += obj->vel;
            if (obj->pos.y <= 0.0f) {
                obj->pos.y = 0.0f;
                effPos = obj->pos;
                effPos.y = 5.0f;
                if (obj->idx == 0) {
                    fn_1_46B4(camera, 30, 20.0f, 0.95f, 90.0f);
                    omVibrate(player->unk10, 30, 7, 3);
                }
                obj->mode++;
                obj->time = 0;
            }
            break;
        case 12:
            t = obj->time / 15.0f;
            obj->pos.y = 5.0 * (1.0 + HuSin(3.0f * (360.0f * t)));
            obj->pos.y *= 1.0f - t;
            obj->rot.z = 5.0 * HuSin(3.0f * (360.0f * t));
            obj->rot.z *= 1.0f - t;
            if (obj->time > 15) {
                obj->mode++;
                obj->time = 0;
            }
            break;
        case 13:
            if (obj->time > 15) {
                Hu3DModelAttrSet(obj->mdlIdC, HU3D_ATTR_DISPOFF);
                obj->mode = 20;
                obj->time = 0;
            }
            break;
        case 20:
            break;
        case 30:
            if (obj->time == 0) {
                seNo = fn_1_590(0x702);
                Hu3D3Dto2D(&obj->pos, camera->cameraBit, &pos2D);
                fn_1_A24C_Pan(seNo, pos2D);
            }
            t = obj->time / 30.0f;
            obj->pos.y = 5.0 * (1.0 + HuSin(3.0f * (360.0f * t)));
            obj->pos.y *= 1.0f - t;
            obj->rot.z = 5.0 * HuSin(3.0f * (360.0f * t));
            obj->rot.z *= 1.0f - t;
            if (obj->time > 30) {
                obj->pos.y = 0.0f;
                obj->rot.z = 0.0f;
                obj->mode = 20;
                obj->time = 0;
            }
            break;
        case 40:
            Hu3DMotionSpeedSet(obj->mdlIdA, 1.0f);
            omVibrate(player->unk10, 30, 4, 4);
            obj->mode++;
            obj->time = 0;
            break;
        case 50:
            t = obj->time / 30.0f;
            obj->rot.y = M767_WRAP(1080.0f * t);
            Hu3DModelScaleSet(obj->mdlIdA, 0.75f * (1.0f - t), 0.75f * (1.0f + t), 0.75f * (1.0f - t));
            Hu3DModelScaleSet(obj->mdlIdB, 0.75f * (1.0f - t), 1.0f, 0.75f * (1.0f - t));
            if (obj->time >= 30) {
                obj->mode = 0;
                obj->time = 0;
            }
            break;
    }
    player->unkE8 = 0;
    fn_1_AA70(obj);
    Hu3DModelPosSetV(obj->mdlIdA, &obj->pos);
    Hu3DModelRotSetV(obj->mdlIdA, &obj->rot);
    Hu3DModelRotSet(obj->mdlIdB, 0.0f, obj->rot.y, 0.0f);
    obj->time++;
}

void fn_1_AA70(M767_STAGEOBJ *obj)
{
    M767_STAGE *stage;
    M767_WORK *work;
    M767_PLAYER *player;
    M767_CAMERA *camera;
    float pushX;
    float pushZ;
    float dx;
    float dz;

    stage = obj->stage;
    work = stage->work;
    player = &work->player[0];
    camera = &work->camera;
    if (obj->mode != 0) {
        pushX = pushZ = 99999.99f;
        dx = player->pos.x - obj->pos.x;
        dz = player->pos.z - obj->pos.z;
        if (M767_ABS(dx) < 160.0f) {
            pushX = (dx < 0.0f) ? -160.0f - dx : 160.0f - dx;
        }
        if (dz < 0.0f && dz > -250.0f) {
            pushZ = -250.0f - dz;
        }
        if (dz >= 0.0f && dz < 160.0f) {
            pushZ = 160.0f - dz;
        }
        if (M767_ABS(pushX) < 1000.0f && M767_ABS(pushZ) < 1000.0f) {
            if (M767_ABS(pushX) < M767_ABS(pushZ)) {
                player->pos.x += pushX;
            }
            else {
                player->pos.z += pushZ;
            }
            if (M767_ABS(pushX) || M767_ABS(pushZ)) {
                player->unkE8 = 1;
            }
        }
    }
}
