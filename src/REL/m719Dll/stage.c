#include "REL/nomath.h"
#include "REL/m719Dll.h"

HuVecF lbl_1_data_370[30] = {
    { 940.0f, 70.0f, -500.0f },
    { 1070.0f, 140.0f, -500.0f },
    { 1200.0f, 210.0f, -500.0f },
    { 940.0f, 70.0f, -2400.0f },
    { 1070.0f, 140.0f, -2400.0f },
    { 1200.0f, 210.0f, -2400.0f },
    { 940.0f, 70.0f, -10000.0f },
    { 1070.0f, 140.0f, -10000.0f },
    { 1200.0f, 210.0f, -10000.0f },
    { -900.0f, 70.0f, -18360.0f },
    { -1030.0f, 140.0f, -18360.0f },
    { -1160.0f, 210.0f, -18360.0f },
    { 900.0f, 70.0f, -18360.0f },
    { 1030.0f, 140.0f, -18360.0f },
    { 1160.0f, 210.0f, -18360.0f },
    { -1080.0f, 70.0f, -20700.0f },
    { -1210.0f, 140.0f, -20700.0f },
    { -1340.0f, 210.0f, -20700.0f },
    { 1080.0f, 70.0f, -20700.0f },
    { 1210.0f, 140.0f, -20700.0f },
    { 1340.0f, 210.0f, -20700.0f },
    { -740.0f, 70.0f, -22135.0f },
    { -740.0f, 140.0f, -22265.0f },
    { -740.0f, 210.0f, -22395.0f },
    { 0.0f, 70.0f, -22220.0f },
    { 0.0f, 140.0f, -22350.0f },
    { 0.0f, 210.0f, -22480.0f },
    { 740.0f, 70.0f, -22135.0f },
    { 740.0f, 140.0f, -22265.0f },
    { 740.0f, 210.0f, -22395.0f },
};

HuVecF lbl_1_data_4D8[30] = {
    { 0.0f, 0.0f, 500.0f },
    { 0.0f, 0.0f, 500.0f },
    { 0.0f, 0.0f, 500.0f },
    { 0.0f, 0.0f, 1000.0f },
    { 0.0f, 0.0f, 1000.0f },
    { 0.0f, 0.0f, 1000.0f },
    { 0.0f, 0.0f, 1000.0f },
    { 0.0f, 0.0f, 1000.0f },
    { 0.0f, 0.0f, 1000.0f },
    { 0.0f, 0.0f, 1020.0f },
    { 0.0f, 0.0f, 1020.0f },
    { 0.0f, 0.0f, 1020.0f },
    { 0.0f, 0.0f, 1020.0f },
    { 0.0f, 0.0f, 1020.0f },
    { 0.0f, 0.0f, 1020.0f },
    { 0.0f, 0.0f, 1000.0f },
    { 0.0f, 0.0f, 1000.0f },
    { 0.0f, 0.0f, 1000.0f },
    { 0.0f, 0.0f, 1000.0f },
    { 0.0f, 0.0f, 1000.0f },
    { 0.0f, 0.0f, 1000.0f },
    { 290.0f, 0.0f, 75.0f },
    { 290.0f, 0.0f, 75.0f },
    { 290.0f, 0.0f, 75.0f },
    { 350.0f, 0.0f, 0.0f },
    { 350.0f, 0.0f, 0.0f },
    { 350.0f, 0.0f, 0.0f },
    { 290.0f, 0.0f, 75.0f },
    { 290.0f, 0.0f, 75.0f },
    { 290.0f, 0.0f, 75.0f },
};

void fn_1_77CC(void)
{
    M719_STAGEOBJ *obj;
    s32 group;
    u32 i;
    M719_STAGE *stage;
    float minZ;
    float t2;
    float min;
    float maxZ;
    float ofs;
    float max;
    float maxX;
    float step;
    float t;
    float stepZ;
    float minX;
    float dx;
    float dz;

    lbl_1_bss_1D8 = omAddObjEx(lbl_1_bss_140, 103, 0, 0, -1, fn_1_8D10);
    lbl_1_bss_1D8->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M719_STAGE), HU_MEMNUM_OVL);
    ((M719_STAGE *)lbl_1_bss_1D8->data)->obj = HuMemDirectMallocNum(HEAP_HEAP, 120 * sizeof(M719_STAGEOBJ), HU_MEMNUM_OVL);
    for (i = 0; i < 120; i++) {
        obj = &((M719_STAGE *)lbl_1_bss_1D8->data)->obj[i];
        stage = lbl_1_bss_1D8->data;
        obj->no = i;
        group = (obj->no - obj->no % 4) / 4;
        ofs = 40.0f;
        obj->pos = lbl_1_data_370[group];
        if (0.0 != lbl_1_data_4D8[group].x) {
            min = lbl_1_data_370[group].x - lbl_1_data_4D8[group].x;
            max = lbl_1_data_370[group].x + lbl_1_data_4D8[group].x;
            t = 0.5 * frandf();
            step = (max - min) / 4.0f;
            min += ofs + step * (obj->no % 4);
            max = (min + step) - ofs;
            obj->pos.x = t * min + (1.0f - t) * max;
            dx = fabs(obj->pos.x - stage->obj[obj->no - 1].pos.x);
        }
        if (0.0 != lbl_1_data_4D8[group].z) {
            minZ = lbl_1_data_370[group].z - lbl_1_data_4D8[group].z;
            maxZ = lbl_1_data_370[group].z + lbl_1_data_4D8[group].z;
            if (0.0 == lbl_1_data_4D8[group].x) {
                t2 = 0.75 * frandf();
                stepZ = (maxZ - minZ) / 4.0f;
                minZ += ofs + stepZ * (obj->no % 4);
                maxZ = (minZ + stepZ) - ofs;
                obj->pos.z = t2 * minZ + (1.0f - t2) * maxZ;
                dz = fabs(obj->pos.z - stage->obj[obj->no - 1].pos.z);
            }
            else {
                minX = lbl_1_data_370[group].x - lbl_1_data_4D8[group].x;
                maxX = lbl_1_data_370[group].x + lbl_1_data_4D8[group].x;
                t2 = (maxX - obj->pos.x) / (maxX - minX);
                if (maxX >= 0.0f) {
                    obj->pos.z = t2 * minZ + (1.0f - t2) * maxZ;
                }
                else {
                    obj->pos.z = t2 * maxZ + (1.0f - t2) * minZ;
                }
            }
        }
    }
}

void fn_1_7D9C(void)
{
    M719_STAGEOBJ *obj;
    u32 i;
    M719_STAGE *stage;
    float margin;
    HuVecF pos2d;

    stage = lbl_1_bss_1D8->data;
    margin = 30.0f;
    while (1) {
        HuPrcVSleep();
        for (i = 0; i < 120; i++) {
            obj = &stage->obj[i];
            Hu3D3Dto2D(&obj->pos, 1, &pos2d);
            if (!(-margin <= pos2d.x && pos2d.x <= 576.0f + margin && -margin <= pos2d.y && pos2d.y <= 480.0f + margin)) {
                Hu3DModelAttrSet(obj->model, HU3D_ATTR_DISPOFF);
            }
            else {
                Hu3DModelAttrReset(obj->model, HU3D_ATTR_DISPOFF);
            }
        }
        if (MgSeqModeGet() == MGSEQ_MODE_PREWIN) {
            HuPrcEnd();
        }
    }
}

#pragma auto_inline on
void fn_1_7EA4(M719_STAGEOBJ *obj, HuVecF target)
{
    HuVecF dir;
    HuVecF unitZ = { 0.0f, 0.0f, 1.0f };
    HuVecF cross;
    float angle;

    PSVECSubtract(&target, &obj->pos, &dir);
    PSVECSubtract(&dir, &unitZ, &cross);
    PSVECNormalize(&dir, &dir);
    angle = acos(PSVECDotProduct(&dir, &unitZ));
    if (cross.x > 0.0f) {
        angle = -1.0 * angle;
    }
    Hu3DModelRotSet(obj->model, 0.0f, -(180.0 * (angle / M_PI)), 0.0f);
}

void fn_1_7FB4(M719_STAGEOBJ *obj)
{
    s32 motTbl[1] = { DATA_MAKE_NUM(0x61, 0x10) };
    s32 j;
    M719_STAGEOBJ *first;

    obj->mot = HuMemDirectMallocNum(HEAP_HEAP, 1 * sizeof(s16), HU_MEMNUM_OVL);
    if (obj->no == 0) {
        obj->model = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x61, 0xF), HU_MEMNUM_OVL, HEAP_MODEL));
        for (j = 0; j < 1; j++) {
            obj->mot[j] = Hu3DJointMotion(obj->model, HuDataSelHeapReadNum(motTbl[j], HU_MEMNUM_OVL, HEAP_MODEL));
        }
    }
    else {
        first = &((M719_STAGE *)lbl_1_bss_1D8->data)->obj[0];
        obj->model = Hu3DModelLink(first->model);
        for (j = 0; j < 1; j++) {
            obj->mot[j] = first->mot[j];
        }
    }
    Hu3DModelPosSetV(obj->model, &obj->pos);
    Hu3DModelLayerSet(obj->model, 0);
    Hu3DModelShadowSet(obj->model);
    Hu3DMotionSet(obj->model, obj->mot[0]);
    Hu3DModelAttrSet(obj->model, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(obj->model, 0x4000);
    obj->time = 0;
    obj->maxTime = frandmod(60) + 60;
}

static inline BOOL M719MotionEndCheck(s16 mdlId)
{
    float maxTime = Hu3DMotionMaxTimeGet(mdlId);
    return Hu3DData[mdlId].motWork.speed + Hu3DMotionTimeGet(mdlId) >= maxTime;
}

void fn_1_8134(M719_STAGEOBJ *obj)
{
    s32 group;
    M719_GAME *game;
    M719_PLAYER *player;
    float t;
    float ofsL;
    float ofsR;
    float maxX;
    float minZ;
    float maxZ;
    float ofs;
    float ofs2;
    float minX;

    game = lbl_1_bss_13C->data;
    player = lbl_1_bss_128[lbl_1_bss_20]->data;
    lbl_1_bss_1C = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    if (lbl_1_bss_1C <= 6 || (lbl_1_bss_1C == 7 && lbl_1_bss_0 < 60)) {
        if (obj->time >= obj->maxTime) {
            obj->time = 0;
            if (game->state == 5 || (game->state == 6 && player->unk98 >= 200.0) || (game->state == 7 && player->unk98 >= 200.0)
                || (game->state == 8 && player->unk98 >= 200.0)) {
                obj->maxTime = Hu3DMotionMaxTimeGet(obj->model);
            }
            else if (game->state == 0 || game->state == 2 || game->state == 3) {
                obj->maxTime = frandmod(60) + 60;
            }
            if (M719MotionEndCheck(obj->model)) {
                Hu3DMotionTimeSet(obj->model, 0.0f);
            }
            Hu3DModelAttrReset(obj->model, HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP);
        }
        else {
            obj->time++;
            if (game->state == 5 || (game->state == 6 && player->unk98 >= 200.0) || (game->state == 7 && player->unk98 >= 200.0)
                || (game->state == 8 && player->unk98 >= 200.0)) {
                obj->time = obj->maxTime;
            }
        }
        fn_1_7EA4(obj, player->pos);
    }
    else if (lbl_1_bss_1C == 7 && lbl_1_bss_0 >= 60) {
        if (lbl_1_bss_0 == 60) {
            Hu3DModelAttrReset(obj->model, HU3D_ATTR_DISPOFF);
            if (obj->no > 35) {
                Hu3DModelAttrSet(obj->model, HU3D_ATTR_DISPOFF);
            }
            else {
                switch (obj->no % 3) {
                    case 0:
                        if (obj->no < 9) {
                            group = 21;
                        }
                        else if (obj->no < 27) {
                            group = 24;
                        }
                        else {
                            group = 27;
                        }
                        break;
                    case 1:
                        if (obj->no < 9) {
                            group = 22;
                        }
                        else if (obj->no < 27) {
                            group = 25;
                        }
                        else {
                            group = 28;
                        }
                        break;
                    case 2:
                        if (obj->no < 9) {
                            group = 23;
                        }
                        else if (obj->no < 27) {
                            group = 26;
                        }
                        else {
                            group = 29;
                        }
                        break;
                }
                obj->pos = lbl_1_data_370[group];
                switch (group) {
                    case 21:
                    case 22:
                    case 23:
                        ofs = -25.0f;
                        if (obj->no < 3) {
                            obj->pos.x = lbl_1_data_370[group].x;
                        }
                        else if (obj->no < 6) {
                            obj->pos.x = lbl_1_data_370[group].x + lbl_1_data_4D8[group].x / 2.0;
                        }
                        else {
                            obj->pos.x = lbl_1_data_370[group].x + lbl_1_data_4D8[group].x;
                        }
                        obj->pos.x += ofs;
                        switch (group) {
                            case 23:
                                obj->pos.x += 30.0;
                                break;
                            case 22:
                                obj->pos.x += 15.0;
                                break;
                        }
                        break;
                    case 24:
                    case 25:
                    case 26:
                        ofsL = -25.0f;
                        ofsR = 25.0f;
                        if (obj->no < 12) {
                            obj->pos.x = ofsR + (lbl_1_data_370[group].x - lbl_1_data_4D8[group].x);
                        }
                        else if (obj->no < 15) {
                            obj->pos.x = ofsL + (lbl_1_data_370[group].x - lbl_1_data_4D8[group].x / 2.0);
                        }
                        else if (obj->no < 18) {
                            obj->pos.x = ofsR + (lbl_1_data_370[group].x - lbl_1_data_4D8[group].x / 4.0);
                        }
                        else if (obj->no < 21) {
                            obj->pos.x = ofsL + (lbl_1_data_370[group].x + lbl_1_data_4D8[group].x / 4.0);
                        }
                        else if (obj->no < 24) {
                            obj->pos.x = ofsR + (lbl_1_data_370[group].x + lbl_1_data_4D8[group].x / 2.0);
                        }
                        else {
                            obj->pos.x = ofsL + (lbl_1_data_370[group].x + lbl_1_data_4D8[group].x);
                        }
                        break;
                    case 27:
                    case 28:
                    case 29:
                        ofs2 = 25.0f;
                        if (obj->no < 30) {
                            obj->pos.x = lbl_1_data_370[group].x - lbl_1_data_4D8[group].x;
                        }
                        else if (obj->no < 33) {
                            obj->pos.x = lbl_1_data_370[group].x - lbl_1_data_4D8[group].x / 2.0;
                        }
                        else {
                            obj->pos.x = lbl_1_data_370[group].x;
                        }
                        obj->pos.x += ofs2;
                        switch (group) {
                            case 29:
                                obj->pos.x -= 30.0;
                                break;
                            case 28:
                                obj->pos.x -= 15.0;
                                break;
                        }
                        break;
                }
                minZ = lbl_1_data_370[group].z - lbl_1_data_4D8[group].z;
                maxZ = lbl_1_data_370[group].z + lbl_1_data_4D8[group].z;
                minX = lbl_1_data_370[group].x - lbl_1_data_4D8[group].x;
                maxX = lbl_1_data_370[group].x + lbl_1_data_4D8[group].x;
                t = (maxX - obj->pos.x) / (maxX - minX);
                if (maxX >= 0.0f) {
                    obj->pos.z = t * minZ + (1.0f - t) * maxZ;
                }
                else {
                    obj->pos.z = t * maxZ + (1.0f - t) * minZ;
                }
                Hu3DModelPosSetV(obj->model, &obj->pos);
                Hu3DModelRotSet(obj->model, 0.0f, 0.0f, 0.0f);
                Hu3DMotionTimeSet(obj->model, 0.0f);
                Hu3DModelAttrSet(obj->model, HU3D_MOTATTR_PAUSE);
                obj->time = 0;
                obj->maxTime = obj->no;
            }
        }
    }
    else if (lbl_1_bss_1C == 8 && lbl_1_bss_0 == obj->maxTime) {
        Hu3DModelAttrReset(obj->model, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrSet(obj->model, HU3D_MOTATTR_LOOP);
    }
}

void fn_1_8D10(OMOBJ *obj)
{
    M719_STAGE *stage;
    u32 i;

    stage = obj->data;
    for (i = 0; i < 120; i++) {
        fn_1_7FB4(&stage->obj[i]);
    }
    obj->objFunc = fn_1_8EB8;
}
#pragma auto_inline reset

void fn_1_8EB8(OMOBJ *obj)
{
    u32 i;
    M719_STAGE *stage;

    stage = obj->data;
    for (i = 0; i < 120; i++) {
        fn_1_8134(&stage->obj[i]);
    }
}
