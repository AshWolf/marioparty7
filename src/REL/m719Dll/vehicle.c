#include "REL/nomath.h"
#include "REL/m719Dll.h"

HuVecF lbl_1_data_640[19] = {
    { 0.0f, 0.5f, -2000.0f },
    { 0.0f, 0.5f, -3500.0f },
    { 0.0f, 0.5f, -4000.0f },
    { 0.0f, 0.5f, -5000.0f },
    { 0.0f, 0.5f, -5000.0f },
    { 0.0f, 0.5f, -6000.0f },
    { 0.0f, 0.5f, -7000.0f },
    { 0.0f, 0.5f, -8000.0f },
    { 0.0f, 0.5f, -9000.0f },
    { 0.0f, 0.5f, -9000.0f },
    { 0.0f, 0.5f, -10000.0f },
    { 0.0f, 0.5f, -12000.0f },
    { 0.0f, 0.5f, -14000.0f },
    { 0.0f, 0.5f, -15000.0f },
    { 0.0f, 0.5f, -15000.0f },
    { 0.0f, 0.5f, -16000.0f },
    { 0.0f, 0.5f, -17500.0f },
    { 0.0f, 0.5f, -18000.0f },
    { 0.0f, 0.5f, -19500.0f },
};

HuVecF lbl_1_data_724[9] = {
    { 0.0f, 0.0f, -4500.0f },
    { 0.0f, 0.0f, -7500.0f },
    { 0.0f, 0.0f, -10500.0f },
    { 0.0f, 0.0f, -13000.0f },
    { 0.0f, 0.0f, -13000.0f },
    { 0.0f, 0.0f, -14500.0f },
    { 0.0f, 0.0f, -17000.0f },
    { 0.0f, 0.0f, -17000.0f },
    { 0.0f, 0.0f, -18500.0f },
};

float lbl_1_data_790[4] = { -450.0f, -150.0f, 150.0f, 450.0f };
s32 lbl_1_data_7A0 = 300;
s32 lbl_1_data_7A4 = 30;

#pragma auto_inline on
void fn_1_8F18(HuVecF *pos)
{
    lbl_1_bss_200.x = pos->x;
    lbl_1_bss_200.y = pos->y;
    lbl_1_bss_200.z = pos->z;
}

void fn_1_8F4C(HuVecF *up)
{
    lbl_1_bss_1F4.x = up->x;
    lbl_1_bss_1F4.y = up->y;
    lbl_1_bss_1F4.z = up->z;
}

void fn_1_8F80(HuVecF *target)
{
    lbl_1_bss_1E8.x = target->x;
    lbl_1_bss_1E8.y = target->y;
    lbl_1_bss_1E8.z = target->z;
}

void fn_1_8FB4(void)
{
    Hu3DShadowPosSet(&lbl_1_bss_200, &lbl_1_bss_1F4, &lbl_1_bss_1E8);
}

void fn_1_8FEC(HuVecF *pos)
{
    fn_1_8F18(pos);
    lbl_1_bss_1E8.x = pos->x;
    lbl_1_bss_1E8.y = -100.0f;
    lbl_1_bss_1E8.z = pos->z - 150.0;
    fn_1_8FB4();
}

void fn_1_90AC(void)
{
    M719_VEHICLE *work = lbl_1_bss_20C->data;

    Hu3DMotionTimeSet(work->unk14, 0.0f);
    Hu3DModelAttrSet(work->unk14, HU3D_MOTATTR_PAUSE);
}

void fn_1_9104(void)
{
    M719_VEHICLE *work = lbl_1_bss_20C->data;

    while (1) {
        HuPrcVSleep();
        work->unk28 = work->unk28 * (1.0 - sin(M_PI / 2 * ((float)lbl_1_bss_1E0 / (float)lbl_1_data_7A0)));
        lbl_1_bss_1E0++;
        if (lbl_1_bss_1E0 == lbl_1_data_7A0) {
            lbl_1_bss_1E0 = 0;
            HuPrcEnd();
        }
    }
}

void fn_1_9214(void)
{
    M719_VEHICLE *work = lbl_1_bss_20C->data;

    while (1) {
        HuPrcVSleep();
        work->unk28 = 150.0 * (1.0 - cos(M_PI / 2 * ((float)lbl_1_bss_1E4 / (float)lbl_1_data_7A4)));
        lbl_1_bss_1E4++;
        if (lbl_1_bss_1E4 == lbl_1_data_7A4) {
            lbl_1_bss_1E4 = 0;
            HuPrcEnd();
        }
    }
}

void fn_1_932C(s32 on)
{
    M719_VEHICLE *work = lbl_1_bss_20C->data;

    if (on) {
        if (Hu3DModelAttrGet(work->meter) & HU3D_ATTR_DISPOFF) {
            Hu3DModelAttrReset(work->meter, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(work->unk14, HU3D_ATTR_DISPOFF);
            work->unk28 = 150.0f;
            fn_1_9538(2400.0f, 430.0 + work->unk28);
            HuPrcChildCreate(fn_1_9104, 15, 0x4000, 0, lbl_1_bss_140);
        }
    }
    else {
        if (!(Hu3DModelAttrGet(work->meter) & HU3D_ATTR_DISPOFF)) {
            work->unk28 = 0.0f;
            HuPrcChildCreate(fn_1_9214, 15, 0x4000, 0, lbl_1_bss_140);
        }
    }
}

void fn_1_9444(s32 on)
{
    M719_VEHICLE *work = lbl_1_bss_20C->data;

    if (on) {
        if (Hu3DModelAttrGet(work->meter) & HU3D_ATTR_DISPOFF) {
            Hu3DModelAttrReset(work->meter, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(work->unk14, HU3D_ATTR_DISPOFF);
            work->unk28 = 0.0f;
        }
    }
    else {
        if (!(Hu3DModelAttrGet(work->meter) & HU3D_ATTR_DISPOFF)) {
            Hu3DModelAttrSet(work->meter, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(work->unk14, HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_94F4(void)
{
    M719_VEHICLE *work = lbl_1_bss_20C->data;

    Hu3DModelAttrReset(work->unk14, HU3D_MOTATTR_PAUSE);
}

void fn_1_9538(float dist, float side)
{
    M719_VEHICLE *work = lbl_1_bss_20C->data;
    HuVecF camPos;
    HuVecF target;
    HuVecF up;
    HuVecF pos;
    HuVecF dir = { 0.0f, 0.0f, -1.0f };
    HuVecF cross;

    if (!(Hu3DModelAttrGet(work->meter) & HU3D_ATTR_DISPOFF)) {
        omOutView(lbl_1_bss_20C);
        Hu3DCameraPosGet(1, &camPos, &up, &target);
        PSVECSubtract(&target, &camPos, &dir);
        PSVECCrossProduct(&dir, &up, &cross);
        PSVECNormalize(&dir, &dir);
        PSVECNormalize(&cross, &cross);
        PSVECScale(&dir, &dir, dist);
        PSVECScale(&cross, &cross, side);
        pos = camPos;
        PSVECAdd(&pos, &dir, &pos);
        PSVECAdd(&pos, &cross, &pos);
        Hu3DModelPosSetV(work->meter, &pos);
        Hu3DModelRotSet(work->meter, CRot.x, CRot.y, CRot.z);
        Hu3DModelPosGet(work->meter, &camPos);
        Hu3DModelPosSet(work->unk14, camPos.x, camPos.y, camPos.z);
        Hu3DModelRotSet(work->unk14, CRot.x, CRot.y, CRot.z);
    }
}
#pragma auto_inline reset

void fn_1_96E0(M719_VEHICLE *work)
{
    s32 i;
    s32 lane;
    s32 lane2;
    s32 prev;
    s32 pair;
    s32 prev2;

    lane2 = -1;
    prev2 = -1;
    pair = 0;
    i = 0;
    prev = frandmod(4);
    for (; i < 19; i++) {
        if (i < 18 && lbl_1_data_640[i].z == lbl_1_data_640[i + 1].z) {
            switch (prev) {
                case 0:
                    if (frandmod(2) == 0) {
                        lane = 1;
                        lane2 = 2;
                    }
                    else {
                        lane = 2;
                        lane2 = 3;
                    }
                    break;
                case 1:
                    lane = 2;
                    lane2 = 3;
                    break;
                case 2:
                    lane = 0;
                    lane2 = 1;
                    break;
                case 3:
                    if (frandmod(2) == 0) {
                        lane = 0;
                        lane2 = 1;
                    }
                    else {
                        lane = 1;
                        lane2 = 2;
                    }
                    break;
            }
            lbl_1_data_640[i].x = lbl_1_data_790[lane];
            prev = lane;
            lbl_1_bss_234[i] = 0;
            lbl_1_data_640[i + 1].x = lbl_1_data_790[lane2];
            prev2 = lane2;
            lbl_1_bss_234[i + 1] = 0;
            i++;
            pair = 1;
        }
        else {
            if (pair) {
                do {
                    lane = frandmod(4);
                } while (lane == prev || lane == prev2);
            }
            else {
                do {
                    lane = frandmod(4);
                } while (prev == lane);
            }
            lbl_1_data_640[i].x = lbl_1_data_790[lane];
            prev = lane;
            lbl_1_bss_234[i] = 0;
            pair = 0;
        }
    }
    for (i = 0; i < 19; i++) {
        Hu3DModelPosSetV(work->mdlA[i], &lbl_1_data_640[i]);
        Hu3DModelAttrReset(work->mdlA[i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(work->mdlA[i], HU3D_MOTATTR_LOOP);
        Hu3DModelTPLvlSet(work->mdlA[i], 1.0f);
        Hu3DModelLayerSet(work->mdlA[i], 1);
        Hu3DModelPosSetV(work->mdlB[i], &lbl_1_data_640[i]);
        Hu3DModelAttrSet(work->mdlB[i], HU3D_MOTATTR_PAUSE);
        Hu3DMotionTimeSet(work->mdlB[i], 0.0f);
        Hu3DModelLayerSet(work->mdlB[i], 2);
    }
}

void fn_1_9A1C(M719_VEHICLE *work)
{
    s32 i;
    s32 lane;
    s32 lane2;
    s32 prev;
    s32 pair;
    s32 prev2;
    s32 alt;

    lane2 = -1;
    prev2 = -1;
    pair = 0;
    alt = (frandmod(2) == 0) ? 1 : 0;
    i = 0;
    prev = frandmod(4);
    for (; i < 9; i++) {
        if (i < 8 && lbl_1_data_724[i].z == lbl_1_data_724[i + 1].z) {
            if (alt) {
                switch (prev) {
                    case 0:
                        if (frandmod(2) == 0) {
                            lane = 1;
                            lane2 = 2;
                        }
                        else {
                            lane = 2;
                            lane2 = 3;
                        }
                        break;
                    case 1:
                        lane = 2;
                        lane2 = 3;
                        break;
                    case 2:
                        lane = 0;
                        lane2 = 1;
                        break;
                    case 3:
                        if (frandmod(2) == 0) {
                            lane = 0;
                            lane2 = 1;
                        }
                        else {
                            lane = 1;
                            lane2 = 2;
                        }
                        break;
                }
                lbl_1_data_724[i].x = lbl_1_data_790[lane];
                prev = lane;
                lbl_1_bss_210[i] = 0;
                lbl_1_data_724[i + 1].x = lbl_1_data_790[lane2];
                prev2 = lane2;
                lbl_1_bss_210[i + 1] = 0;
                i++;
                pair = 1;
            }
            else {
                switch (prev) {
                    case 0:
                        lane = 1;
                        lane2 = 3;
                        break;
                    case 1:
                        lane = 0;
                        if (frandmod(2) == 0) {
                            lane2 = 2;
                        }
                        else {
                            lane2 = 3;
                        }
                        break;
                    case 2:
                        lane2 = 3;
                        if (frandmod(2) == 0) {
                            lane = 0;
                        }
                        else {
                            lane = 1;
                        }
                        break;
                    case 3:
                        lane = 0;
                        lane2 = 2;
                        break;
                }
                lbl_1_data_724[i].x = lbl_1_data_790[lane];
                prev = lane;
                lbl_1_bss_210[i] = 0;
                lbl_1_data_724[i + 1].x = lbl_1_data_790[lane2];
                prev2 = lane2;
                lbl_1_bss_210[i + 1] = 0;
                i++;
                pair = 1;
            }
            alt = (alt == 1) ? 0 : 1;
        }
        else {
            if (pair) {
                do {
                    lane = frandmod(4);
                } while (lane == prev || lane == prev2);
            }
            else {
                do {
                    lane = frandmod(4);
                } while (prev == lane);
            }
            lbl_1_data_724[i].x = lbl_1_data_790[lane];
            prev = lane;
            lbl_1_bss_210[i] = 0;
            pair = 0;
        }
    }
    for (i = 0; i < 9; i++) {
        Hu3DModelPosSetV(work->mdlC[i], &lbl_1_data_724[i]);
        Hu3DModelAttrReset(work->mdlC[i], HU3D_ATTR_DISPOFF);
    }
}

#pragma auto_inline on
void fn_1_9E08(float r, float g, float b, float a)
{
    s32 i;
    M719_VEHICLE *work;
    HSF_BUFFER *color;

    work = lbl_1_bss_20C->data;
    color = Hu3DModelObjPtrGet(work->meter, "m719_08-meter2")->mesh.color;
    for (i = 0; i < color->count; i++) {
        ((u8 *)color->data)[i * 4] = r * work->color[i * 4];
        ((u8 *)color->data)[i * 4 + 1] = g * work->color[i * 4 + 1];
        ((u8 *)color->data)[i * 4 + 2] = b * work->color[i * 4 + 2];
        ((u8 *)color->data)[i * 4 + 3] = a * work->color[i * 4 + 3];
    }
}
#pragma auto_inline reset

void fn_1_9FD0(OMOBJ *obj)
{
    M719_VEHICLE *work;
    s32 i;
    HSF_BUFFER *color;
    s32 j;
    HuVecF pos;
    HuVecF up;
    HuVecF target;

    work = obj->data;
    work->model = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x61, 0x6), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(work->model, 0);
    Hu3DModelShadowMapSet(work->model);
    work->unk10 = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x61, 0xA), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(work->unk10, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work->unk10, HU3D_MOTATTR_PAUSE);
    work->model2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x61, 0x9), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrReset(work->model2, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(work->model2, HU3D_MOTATTR_PAUSE);
    work->mdlA = HuMemDirectMallocNum(HEAP_HEAP, 19 * sizeof(s16), HU_MEMNUM_OVL);
    work->mdlB = HuMemDirectMallocNum(HEAP_HEAP, 19 * sizeof(s16), HU_MEMNUM_OVL);
    for (i = 0; i < 19; i++) {
        if (i == 0) {
            work->mdlA[0] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x61, 0x4), HU_MEMNUM_OVL, HEAP_MODEL));
            work->mdlB[0] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x61, 0xB), HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            work->mdlA[i] = Hu3DModelLink(work->mdlA[0]);
            work->mdlB[i] = Hu3DModelLink(work->mdlB[0]);
        }
        Hu3DModelAttrSet(work->mdlA[i], 0x4000);
        Hu3DModelAttrSet(work->mdlB[i], 0x4000);
    }
    fn_1_96E0(work);
    work->mdlC = HuMemDirectMallocNum(HEAP_HEAP, 9 * sizeof(s16), HU_MEMNUM_OVL);
    for (i = 0; i < 9; i++) {
        if (i == 0) {
            work->mdlC[0] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x61, 0x5), HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            work->mdlC[i] = Hu3DModelLink(work->mdlC[0]);
        }
        Hu3DModelAttrSet(work->mdlC[i], 0x4000);
    }
    fn_1_9A1C(work);
    work->unk14 = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x61, 0x8), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(work->unk14, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(work->unk14, HU3D_ATTR_DISPOFF);
    work->meter = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_MAKE_NUM(0x61, 0x7), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(work->meter, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(work->meter, HU3D_ATTR_DISPOFF);
    color = Hu3DModelObjPtrGet(work->meter, "m719_08-meter2")->mesh.color;
    work->colorNum = color->count;
    work->color = HuMemDirectMallocNum(HEAP_HEAP, color->count * 4, HU_MEMNUM_OVL);
    for (j = 0; j < color->count; j++) {
        work->color[j * 4] = ((u8 *)color->data)[j * 4];
        work->color[j * 4 + 1] = ((u8 *)color->data)[j * 4 + 1];
        work->color[j * 4 + 2] = ((u8 *)color->data)[j * 4 + 2];
        work->color[j * 4 + 3] = ((u8 *)color->data)[j * 4 + 3];
    }
    Hu3DModelLayerSet(work->unk14, 2);
    Hu3DModelLayerSet(work->meter, 1);
    work->unk16 = 0;
    work->unk18 = 20;
    work->unk28 = 150.0f;
    work->unk24 = 0.0f;
    pos.x = 0.0f;
    pos.y = 10000.0f;
    pos.z = 0.0f;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = -800.0f;
    Hu3DShadowCreate(17.0f, 5000.0f, 13000.0f);
    Hu3DShadowPosSet(&pos, &up, &target);
    lbl_1_bss_200 = pos;
    lbl_1_bss_1F4 = up;
    lbl_1_bss_1E8 = target;
    obj->objFunc = fn_1_A4C8;
}

void fn_1_A4C8(OMOBJ *obj)
{
    M719_VEHICLE *work;
    M719_PLAYER *player;
    s32 i;
    float camZ;
    float camZ2;
    float side;
    HuVecF pos;

    work = obj->data;
    player = lbl_1_bss_128[lbl_1_bss_20]->data;
    camZ = Center.z + CZoom * (cos(0.017453292f * CRot.y) * cos(0.017453292f * CRot.x));
    work->unk20 = player->pos.z - camZ;
    lbl_1_bss_1C = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    if (player->unkDC == 3) {
        camZ2 = Center.z + CZoom * (cos(0.017453292f * CRot.y) * cos(0.017453292f * CRot.x));
        work->unk1C = player->pos.z - camZ2;
        work->unk24 = 0.0f;
    }
    else if (player->unkDC == 5) {
        work->unk16 = 0;
        work->unk18 = 20;
    }
    else if (player->unkDC == 4) {
        if (player->unk78 == 2) {
            if (work->unk16 >= work->unk18) {
                work->unk24 = player->unk64 * (work->unk20 / work->unk1C);
            }
            else {
                work->unk24 = 6.0f;
                work->unk16++;
            }
        }
        else {
            work->unk24 = player->unk64;
        }
        Center.z -= 1.6666667f * work->unk24;
    }
    lbl_1_bss_1E8.z -= 1.6666667f * work->unk24;
    lbl_1_bss_200.z -= 1.6666667f * work->unk24;
    Hu3DShadowPosSet(&lbl_1_bss_200, &lbl_1_bss_1F4, &lbl_1_bss_1E8);
    side = 430.0 + work->unk28;
    fn_1_9538(2400.0f, side);
    Hu3DMotionTimeSet(work->meter, Hu3DMotionMaxTimeGet(work->meter) - player->unk70);
    for (i = 0; i < 19; i++) {
        if (lbl_1_bss_234[i] != 0) {
            Hu3DModelAttrReset(work->mdlB[i], HU3D_MOTATTR_PAUSE);
            Hu3DModelPosGet(work->mdlA[i], &pos);
            Hu3DModelPosSet(work->mdlA[i], pos.x, pos.y - Hu3DMotionTimeGet(work->mdlB[i]) / 30.0f, pos.z);
            Hu3DModelTPLvlSet(work->mdlA[i], 1.0 - Hu3DMotionTimeGet(work->mdlB[i]) / 30.0f);
        }
    }
    if (lbl_1_bss_1C == 7 && lbl_1_bss_0 == 60) {
        obj->objFunc = NULL;
    }
}

void fn_1_AA78(void) { }

void fn_1_AA7C(void)
{
    lbl_1_bss_20C = omAddObjEx(lbl_1_bss_140, 102, 0, 0, -1, fn_1_9FD0);
    lbl_1_bss_20C->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M719_VEHICLE), HU_MEMNUM_OVL);
}

void fn_1_AAEC(void)
{
    s32 i;
    s32 j;
    s32 k;
    float z;

    for (k = 0; k < 39; k++) {
        z = 100.0f * (-(k + 1) * 5);
        lbl_1_bss_280[k][0] = lbl_1_bss_280[k][1] = lbl_1_bss_280[k][2] = lbl_1_bss_280[k][3] = 0;
        for (i = 0; i < 19; i++) {
            if (z == lbl_1_data_640[i].z) {
                for (j = 0; j < 4; j++) {
                    if (lbl_1_data_790[j] == lbl_1_data_640[i].x) {
                        lbl_1_bss_280[k][j] = 1;
                    }
                }
            }
        }
        for (i = 0; i < 9; i++) {
            if (z == lbl_1_data_724[i].z) {
                for (j = 0; j < 4; j++) {
                    if (lbl_1_data_790[j] == lbl_1_data_724[i].x) {
                        lbl_1_bss_280[k][j] = -1;
                    }
                }
            }
        }
    }
}

void fn_1_ACF0(void) { }
