#include "REL/nomath.h"
#include "REL/m767dll.h"

HuVecF lbl_1_data_30 = { 0.0f, -250.0f, 1000.0f };
HuVecF lbl_1_data_3C = { 0.0f, 0.0f, 0.0f };
GXColor lbl_1_data_48 = { 0xE5, 0x7F, 0x7F, 0xFF };
HuVecF lbl_1_data_4C = { 0.0f, 2000.0f, 100.0f };
HuVecF lbl_1_data_58 = { 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_64 = { 0.0f, 1.0f, 0.0f };

void fn_1_968(M767_WORK *work, OMOBJMAN *objman)
{
    M767_STAGE *stage = &work->stage;
    s32 i;
    HuVecF dir;
    memset(work, 0, sizeof(M767_WORK));
    work->objman = objman;
    work->time = 1800;
    work->unk390 = (HuVecF) { 0.0f, 0.0f, 0.0f };
    work->mesId = -1;
    work->bgmNo = -1;
    work->seNo = -1;
    fn_1_3F58(&work->camera, work);
    dir = (HuVecF) { -lbl_1_data_30.x, -lbl_1_data_30.y, -lbl_1_data_30.z };
    PSVECNormalize(&dir, &lbl_1_data_3C);
    work->lightId = Hu3DGLightCreateV(&lbl_1_data_30, &lbl_1_data_3C, &lbl_1_data_48);
    Hu3DGLightStaticSet(work->lightId, 1);
    Hu3DGLightInfinitytSet(work->lightId);
    Hu3DAmbColorSet(1.0f, 0.9f, 0.9f);
    fn_1_30C8(&work->model, work);
    fn_1_1B18(&work->stage, work);
    for (i = 0; i < 1; i++) {
        fn_1_5520(&work->player[i], i, work);
    }
    Hu3DBGColorSet(0, 0, 0);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_PREV, 60);
    Hu3DNoSyncSet(1);
    Hu3DShadowCreate(55.0f, 20.0f, 50000.0f);
    Hu3DShadowTPLvlSet(0.6f);
    Hu3DShadowSizeSet(200);
    Hu3DShadowPosSet(&lbl_1_data_4C, &lbl_1_data_64, &lbl_1_data_58);
    fn_1_ADD8();
    fn_1_BD9C();
    CharEffectLayerSet(2);
}

void fn_1_BF0(M767_WORK *work)
{
    s32 i;
    fn_1_AE28();
    Hu3DGLightKill(work->lightId);
    for (i = 0; i < 1; i++) {
        fn_1_58F0(&work->player[i]);
    }
    fn_1_38A8(&work->model);
    fn_1_1F4C(&work->stage);
    fn_1_417C(&work->camera);
    if (work->mesId >= 0) {
        GMesKill(work->mesId);
    }
    GMesClose();
    memset(work, 0, sizeof(M767_WORK));
    fn_1_720();
}

s32 fn_1_C98(M767_WORK *work, s32 arg1)
{
    M767_STAGE *stage = &work->stage;
    M767_CAMERA *camera = &work->camera;
    s32 i;
    s32 result = 0;
    HuVecF pos;
    fn_1_41AC(&work->camera);
    for (i = 0; i < 1; i++) {
        fn_1_5968(&work->player[i]);
    }
    fn_1_1FEC(&work->stage);
    fn_1_39B4(&work->model);
    if (work->mode == 4) {
        pos = lbl_1_data_30;
        pos.x = camera->unk30.x + lbl_1_data_30.x;
        pos.z = camera->unk30.z + lbl_1_data_30.z;
        Hu3DGLightPosSetV(work->lightId, &pos, &lbl_1_data_3C);
    }
    if (work->player[0].unkD0 || work->player[0].unkD4) {
        result = 1;
    }
    work->unk3A0++;
    if (work->mode == 4) {
        work->unk3A4++;
    }
    return result;
}

#pragma auto_inline on
Quaternion fn_1_DD8(HuVecF *a, HuVecF *b)
{
    Quaternion q;
    HuVecF cross;
    float dot;
    float s;
    PSVECCrossProduct(a, b, &cross);
    dot = PSVECDotProduct(a, b);
    if (((dot >= 0.0f) ? dot : -dot) < 0.9999999f) {
        s = sqrtf(2.0f * (1.0f + dot));
        q.x = cross.x / s;
        q.y = cross.y / s;
        q.z = cross.z / s;
        q.w = s / 2.0f;
    }
    else if (dot < 0.0f) {
        q.x = 0.0f;
        q.y = 1.0f;
        q.z = 0.0f;
        q.w = 0.0f;
    }
    else {
        q.x = 0.0f;
        q.y = 0.0f;
        q.z = 0.0f;
        q.w = 1.0f;
    }
    return q;
}
#pragma auto_inline reset

#pragma auto_inline on
HuVecF fn_1_1148(HuVecF *a, HuVecF *b)
{
    HuVecF n;
    HuVecF proj;
    float d;
    PSVECNormalize(b, &n);
    d = PSVECDotProduct(&n, a);
    PSVECScale(&n, &proj, d);
    return proj;
}
#pragma auto_inline reset

void fn_1_11C4(HuVecF *a, HuVecF *b)
{
    HuVecF proj;
    float lenProj;
    float lenB;
    proj = fn_1_1148(a, b);
    lenProj = PSVECMag(&proj);
    lenB = PSVECMag(b);
    if (lenProj > lenB) {
        PSVECScale(&proj, &proj, lenB / lenProj);
    }
    PSVECSubtract(b, &proj, &proj);
    PSVECAdd(a, &proj, a);
}

void fn_1_12BC(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *out)
{
    HuVecF *pa = a;
    float lenCB;
    float lenAB;
    float lenCA;
    float t;
    float dotCA;
    float dotAB;
    HuVecF cb;
    HuVecF ab;
    HuVecF ca;
    HuVecF r;
    HuVecF nCB;
    HuVecF nAB;
    HuVecF nCA;
    PSVECSubtract(c, b, &cb);
    PSVECSubtract(pa, b, &ab);
    PSVECSubtract(c, pa, &ca);
    lenCB = PSVECMag(&cb);
    lenAB = PSVECMag(&ab);
    lenCA = PSVECMag(&ca);
    PSVECNormalize(&cb, &nCB);
    PSVECNormalize(&ab, &nAB);
    PSVECNormalize(&ca, &nCA);
    dotCA = PSVECDotProduct(&nCA, &nCB);
    dotAB = PSVECDotProduct(&nAB, &nCB);
    if (dotCA > 0.0f && dotAB > 0.0f) {
        t = PSVECDotProduct(&ab, &nCB);
        PSVECScale(&nCB, &r, t);
        PSVECAdd(&r, b, &r);
        *out = r;
    }
    else if (lenAB < lenCA) {
        *out = *b;
    }
    else {
        *out = *c;
    }
}

s32 fn_1_14A4(HuVecF *n, float d, HuVecF *a, HuVecF *b, u16 *flag)
{
    float da;
    float db;
    float t;
    s32 inA;
    s32 inB;
    HuVecF v;
    da = -PSVECDotProduct(a, n);
    db = -PSVECDotProduct(b, n);
    inA = d + da >= 0.0f;
    inB = d + db >= 0.0f;
    if (inA && inB) {
        return 1;
    }
    if (!inA && !inB) {
        return 0;
    }
    if (!inA) {
        PSVECSubtract(a, b, &v);
        t = (d + db) / (-da + db);
        PSVECScale(&v, &v, t);
        PSVECAdd(b, &v, a);
        *flag |= 1;
    }
    if (!inB) {
        PSVECSubtract(b, a, &v);
        t = (d + da) / (-db + da);
        PSVECScale(&v, &v, t);
        PSVECAdd(a, &v, b);
        *flag |= 2;
    }
    return 1;
}

float fn_1_1668(float a, float b, float t)
{
    float d;
    d = fmodf(b - a, 360.0f);
    if (d < 0.0f) {
        d += 360.0f;
    }
    if (d > 180.0f) {
        d -= 360.0f;
    }
    d = fmodf(a + t * d, 360.0f);
    if (d < 0.0f) {
        d += 360.0f;
    }
    return d;
}

void fn_1_1784(s16 mdlId, s16 axis, HuVecF *dir, float t)
{
    Mtx rot;
    Quaternion q;
    Quaternion qCur;
    Quaternion qNew;
    HuVecF axisV;
    MtxPtr mtx = Hu3DData[mdlId].mtx;
    if (axis == 0) {
        axisV.x = mtx[0][0];
        axisV.y = mtx[1][0];
        axisV.z = mtx[2][0];
    }
    else if (axis == 1) {
        axisV.x = mtx[0][1];
        axisV.y = mtx[1][1];
        axisV.z = mtx[2][1];
    }
    else {
        axisV.x = mtx[0][2];
        axisV.y = mtx[1][2];
        axisV.z = mtx[2][2];
    }
    q = fn_1_DD8(&axisV, dir);
    C_QUATMtx(&qCur, mtx);
    PSQUATMultiply(&q, &qCur, &qNew);
    C_QUATSlerp(&qCur, &qNew, &qNew, t);
    PSMTXQuat(rot, &qNew);
    PSMTXCopy(rot, mtx);
}
