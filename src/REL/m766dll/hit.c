#include "REL/nomath.h"
#include "REL/m766dll.h"

HuVecF lbl_1_data_30 = { 0.0f, -250.0f, 1000.0f };
HuVecF lbl_1_data_3C = { 0.0f, 0.0f, 0.0f };
GXColor lbl_1_data_48 = { 0xE5, 0x7F, 0x7F, 0xFF };

void fn_1_9C4(M766_WORK *work, OMOBJMAN *objman)
{
    s32 i;
    M766_EFFOBJ *obj;
    HuVecF dir;
    M766_EFFECT *effect = &work->effect;
    memset(work, 0, sizeof(M766_WORK));
    work->objman = objman;
    work->unkC = 1800;
    work->unkF3C = (HuVecF) { 0.0f, 0.0f, 0.0f };
    work->mesId = -1;
    work->bgmNo = -1;
    work->seNo = -1;
    fn_1_6078(&work->camera, work);
    dir = (HuVecF) { -lbl_1_data_30.x, -lbl_1_data_30.y, -lbl_1_data_30.z };
    PSVECNormalize(&dir, &lbl_1_data_3C);
    work->lightId = Hu3DGLightCreateV(&lbl_1_data_30, &lbl_1_data_3C, &lbl_1_data_48);
    Hu3DGLightStaticSet(work->lightId, 1);
    Hu3DGLightInfinitytSet(work->lightId);
    Hu3DAmbColorSet(1.0f, 0.9f, 0.9f);
    fn_1_5160(&work->stage, work);
    fn_1_186C(&work->effect, work);
    for (i = 0; i < 16; i++) {
        obj = &effect->obj[i];
        obj->unk30 = 1;
    }
    work->colNum = 0;
    work->colList[work->colNum++] = work->effect.mdlId34;
    ColMapKill();
    MgActorColMapInit(work->colList, work->colNum, 8);
    for (i = 0; i < 1; i++) {
        fn_1_7644(&work->player[i], i, work);
    }
    Hu3DBGColorSet(0, 0, 0);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_PREV, 60);
    Hu3DNoSyncSet(1);
    Hu3DShadowCreate(55.0f, 20.0f, 50000.0f);
    Hu3DShadowTPLvlSet(0.6f);
    Hu3DShadowSizeSet(200);
    fn_1_11F70();
    fn_1_128D0();
    CharEffectLayerSet(2);
}

void fn_1_C80(M766_WORK *work)
{
    s32 i;
    fn_1_11FC0();
    Hu3DGLightKill(work->lightId);
    for (i = 0; i < 1; i++) {
        fn_1_79E4(&work->player[i]);
    }
    fn_1_5940(&work->stage);
    fn_1_2034(&work->effect);
    fn_1_629C(&work->camera);
    if (work->mesId >= 0) {
        GMesKill(work->mesId);
    }
    GMesClose();
    memset(work, 0, sizeof(M766_WORK));
    fn_1_77C();
}

s32 fn_1_D28(M766_WORK *work, s32 arg1)
{
    M766_EFFECT *effect = &work->effect;
    M766_CAMERA *camera = &work->camera;
    s32 i;
    s32 result = 0;
    HuVecF lightPos;
    fn_1_62CC(&work->camera);
    fn_1_213C(&work->effect);
    fn_1_5A4C(&work->stage);
    for (i = 0; i < 1; i++) {
        fn_1_7A2C(&work->player[i]);
    }
    if (MgSeqModeGet() == 2 || MgSeqModeGet() == 3 || MgSeqModeGet() == 4 || MgSeqModeGet() == 5 || MgSeqModeGet() == 6
        || MgSeqModeGet() == 7 || MgSeqModeGet() == 8) {
        MgActorExec();
    }
    if (work->mode == 4) {
        lightPos = lbl_1_data_30;
        lightPos.x = camera->unk30.x + lbl_1_data_30.x;
        lightPos.z = camera->unk30.z + lbl_1_data_30.z;
        Hu3DGLightPosSetV(work->lightId, &lightPos, &lbl_1_data_3C);
    }
    if (work->player[0].unk6C || work->player[0].unk70) {
        result = 1;
    }
    work->unkF4C++;
    if (work->mode == 4) {
        work->unkF50++;
    }
    return result;
}

Quaternion fn_1_EC0(Vec *a, Vec *b)
{
    Quaternion q;
    Vec cross;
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

#pragma auto_inline on
HuVecF fn_1_1230(Vec *a, Vec *b)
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

void fn_1_12AC(Vec *a, Vec *b)
{
    HuVecF proj;
    float lenProj;
    float lenB;
    proj = fn_1_1230(a, b);
    lenProj = PSVECMag(&proj);
    lenB = PSVECMag(b);
    if (lenProj > lenB) {
        PSVECScale(&proj, &proj, lenB / lenProj);
    }
    PSVECSubtract(b, &proj, &proj);
    PSVECAdd(a, &proj, a);
}

void fn_1_13A4(Vec *a, Vec *b, Vec *c, Vec *out)
{
    Vec *pa = a;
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

s32 fn_1_158C(Vec *n, float d, Vec *a, Vec *b, u16 *flag)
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

float fn_1_1750(float a, float b, float t)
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
