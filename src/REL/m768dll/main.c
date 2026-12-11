#include "REL/m768dll.h"

void fn_1_100(s16 mode, s16 frameNo);
void fn_1_198(s16 mode, s16 frameNo);
void fn_1_1F8(s16 mode, s16 frameNo);
void fn_1_264(s16 mode, s16 frameNo);
void fn_1_2E8(s16 mode, s16 frameNo);
void fn_1_378(s16 mode, s16 frameNo);
void fn_1_3D4(s16 mode, s16 frameNo);
void fn_1_45C(s16 mode, s16 frameNo);
void fn_1_4B0(s16 mode, s16 frameNo);
void fn_1_554(s16 mode, s16 frameNo);

s32 lbl_1_data_0 = 1;
MGSEQ_PARAM lbl_1_data_4 = { 30, 0, fn_1_100, fn_1_1F8, fn_1_264, fn_1_378, fn_1_3D4, fn_1_45C, fn_1_4B0, fn_1_554, fn_1_198 };
s32 lbl_1_data_2C[1] = { 0 };
HuVecF lbl_1_data_30 = { 0.0f, -250.0f, 1000.0f };
HuVecF lbl_1_data_3C = { 0.0f, 0.0f, 0.0f };
GXColor lbl_1_data_48 = { 0xE5, 0x7F, 0x7F, 0xFF };
HuVecF lbl_1_data_4C = { 0.0f, 2000.0f, 100.0f };
HuVecF lbl_1_data_58 = { 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_64 = { 0.0f, 1.0f, 0.0f };

s16 lbl_1_bss_8;
OMOBJMAN *lbl_1_bss_4;
M768_WORK *lbl_1_bss_0;

void ObjectSetup(void)
{
    lbl_1_bss_4 = omInitObjMan(0x200, 0x2000);
    omGameSysInit(lbl_1_bss_4);
    MgSeqCreate(&lbl_1_data_4);
    MgSeqModeHookAdd(4, fn_1_2E8);
}

void fn_1_100(s16 mode, s16 frameNo)
{
    M768_WORK *work;
    work = lbl_1_bss_0 = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M768_WORK), HU_MEMNUM_OVL);
    memset(lbl_1_bss_0, 0, sizeof(M768_WORK));
    fn_1_79C(work, lbl_1_bss_4);
    work->mode = 0;
    work->unk10 = 0;
    work->time = work->unk14 = 0;
    fn_1_AB3C(work);
    MgSeqModeNext();
}

void fn_1_198(s16 mode, s16 frameNo)
{
    M768_WORK *work = lbl_1_bss_0;
    MgSeqModeChangeOff();
    fn_1_9EC(work);
    HuMemDirectFree(lbl_1_bss_0);
    lbl_1_bss_0 = NULL;
    MgSeqModeNext();
}

void fn_1_1F8(s16 mode, s16 frameNo)
{
    M768_WORK *work = lbl_1_bss_0;
    MgSeqModeChangeOff();
    if (fn_1_ADDC(work)) {
        lbl_1_bss_8 = 0;
        MgSeqModeNext();
    }
    work->mode = 1;
    fn_1_A9C(work, 0);
}

void fn_1_264(s16 mode, s16 frameNo)
{
    M768_WORK *work = lbl_1_bss_0;
    GAMEMESID mesId;
    MgSeqModeChangeOn();
    mesId = MgSeqTimerGMesIDGet();
    if (work->bgmNo < 0) {
        work->bgmNo = fn_1_71C(0x42);
    }
    lbl_1_bss_8++;
    work->mode = 2;
    fn_1_A9C(work, 0);
}

void fn_1_2E8(s16 mode, s16 frameNo)
{
    s32 i;
    M768_WORK *work = lbl_1_bss_0;
    M768_PLAYER *player;
    MgSeqModeChangeOn();
    work->mode = 3;
    for (i = 0; i < 1; i++) {
        player = &work->player[i];
        player->unk4 = 0;
    }
    fn_1_A9C(work, 0);
    lbl_1_data_0 = 1;
}

void fn_1_378(s16 mode, s16 frameNo)
{
    M768_WORK *work = lbl_1_bss_0;
    work->unk2C0 = 1;
    work->mode = 4;
    MgSeqModeChangeOff();
    if (fn_1_A9C(work, 1)) {
        MgSeqModeNext();
    }
}

void fn_1_3D4(s16 mode, s16 frameNo)
{
    M768_WORK *work = lbl_1_bss_0;
    M768_STAGE *stage = &work->stage;
    M768_MODEL *model = &work->model;
    MgSeqModeChangeOff();
    MgSeqModeNext();
    if (lbl_1_data_0) {
        lbl_1_data_0 = 0;
    }
    work->unk2C0 = 0;
    work->mode = 5;
    fn_1_A9C(work, 0);
}

void fn_1_45C(s16 mode, s16 frameNo)
{
    M768_WORK *work = lbl_1_bss_0;
    MgSeqModeChangeOff();
    MgSeqModeNext();
    fn_1_B8A8(work);
    work->mode = 6;
    fn_1_A9C(work, 0);
}

void fn_1_4B0(s16 mode, s16 frameNo)
{
    M768_WORK *work = lbl_1_bss_0;
    GAMEMESID mesId;
    MgSeqModeChangeOff();
    mesId = MgSeqTimerGMesIDGet();
    if (work->bgmNo >= 0 && (GMesStatGet(mesId) & 0x10)) {
        fn_1_6CC(work->bgmNo, 1000);
        work->bgmNo = -1;
    }
    if (fn_1_B900(work)) {
        MgSeqModeNext();
    }
    work->mode = 7;
    fn_1_A9C(work, 0);
}

void fn_1_554(s16 mode, s16 frameNo)
{
    M768_WORK *work = lbl_1_bss_0;
    MgSeqModeChangeOn();
    work->mode = 8;
    fn_1_A9C(work, 0);
}

s32 fn_1_59C(int seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_5C4(int seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_5EC(int seNo, s32 speed)
{
    HuAudFXFadeOut(seNo, speed);
}

void fn_1_61C(int seNo, s16 pan)
{
    HuAudFXPanning(seNo, pan);
}

void fn_1_64C(Vec *pos, Vec *heading, float sndDist, float sndSpeed, float startDis, float frontSurDis, float backSurDis)
{
    HuAudFXListnerSetEX(pos, heading, sndDist, sndSpeed, startDis, frontSurDis, backSurDis);
}

s32 fn_1_6A4(s16 streamId)
{
    return HuAudSStreamPlay(streamId);
}

void fn_1_6CC(s32 streamNo, s32 speed)
{
    HuAudSStreamFadeOut(streamNo, speed);
}

void fn_1_6FC(void)
{
    HuAudAllStop();
}

s32 fn_1_71C(s16 streamId)
{
    return HuAudBGMPlay(streamId);
}

s32 fn_1_744(s16 streamId)
{
    return HuAudJinglePlay(streamId);
}

s32 fn_1_76C(s16 streamId, s16 chanNo)
{
    return HuAudSStreamChanPlay(streamId, chanNo);
}

void fn_1_79C(M768_WORK *work, OMOBJMAN *objman)
{
    M768_STAGE *stage = &work->stage;
    s32 i;
    HuVecF dir;
    memset(work, 0, sizeof(M768_WORK));
    work->objman = objman;
    work->time = 1800;
    work->mesId = -1;
    work->bgmNo = -1;
    work->seNo = -1;
    fn_1_3488(&work->camera, work);
    dir = (HuVecF) { -lbl_1_data_30.x, -lbl_1_data_30.y, -lbl_1_data_30.z };
    PSVECNormalize(&dir, &lbl_1_data_3C);
    work->lightId = Hu3DGLightCreateV(&lbl_1_data_30, &lbl_1_data_3C, &lbl_1_data_48);
    Hu3DGLightStaticSet(work->lightId, 1);
    Hu3DGLightInfinitytSet(work->lightId);
    Hu3DAmbColorSet(1.0f, 0.9f, 0.9f);
    fn_1_25F8(&work->model, work);
    fn_1_187C(&work->stage, work);
    for (i = 0; i < 1; i++) {
        fn_1_4A50(&work->player[i], i, work);
    }
    fn_1_8EC8(&work->object, work);
    Hu3DBGColorSet(0, 0, 0);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_PREV, 60);
    Hu3DNoSyncSet(1);
    Hu3DShadowCreate(55.0f, 20.0f, 50000.0f);
    Hu3DShadowTPLvlSet(0.6f);
    Hu3DShadowSizeSet(200);
    Hu3DShadowPosSet(&lbl_1_data_4C, &lbl_1_data_64, &lbl_1_data_58);
    fn_1_C948();
    fn_1_D5EC();
    CharEffectLayerSet(2);
}

void fn_1_9EC(M768_WORK *work)
{
    s32 i;
    fn_1_C998();
    Hu3DGLightKill(work->lightId);
    for (i = 0; i < 1; i++) {
        fn_1_4E30(&work->player[i]);
    }
    fn_1_9610(&work->object);
    fn_1_2DD8(&work->model);
    fn_1_1BC0(&work->stage);
    fn_1_36AC(&work->camera);
    if (work->mesId >= 0) {
        GMesKill(work->mesId);
    }
    GMesClose();
    memset(work, 0, sizeof(M768_WORK));
    fn_1_6FC();
}

s32 fn_1_A9C(M768_WORK *work, s32 arg1)
{
    M768_STAGE *stage = &work->stage;
    M768_CAMERA *camera = &work->camera;
    s32 i;
    s32 result = 0;
    HuVecF pos;
    fn_1_36DC(&work->camera);
    fn_1_1C3C(&work->stage);
    fn_1_2EE4(&work->model);
    for (i = 0; i < 1; i++) {
        fn_1_4EA8(&work->player[i]);
    }
    fn_1_96C4(&work->object);
    if (work->mode == 4) {
        pos = lbl_1_data_30;
        pos.x = camera->unk30.x + lbl_1_data_30.x;
        pos.z = camera->unk30.z + lbl_1_data_30.z;
        Hu3DGLightPosSetV(work->lightId, &pos, &lbl_1_data_3C);
    }
    if (work->player[0].unkB4 || work->player[0].unkB8) {
        result = 1;
    }
    work->unk2C4++;
    if (work->mode == 4) {
        work->unk2C8++;
    }
    return result;
}

void fn_1_BE4(s16 mdlId, s16 axis, HuVecF *dir, float t)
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
    q = fn_1_CFC(&axisV, dir);
    C_QUATMtx(&qCur, mtx);
    PSQUATMultiply(&q, &qCur, &qNew);
    C_QUATSlerp(&qCur, &qNew, &qNew, t);
    PSMTXQuat(rot, &qNew);
    PSMTXCopy(rot, mtx);
}

Quaternion fn_1_CFC(HuVecF *from, HuVecF *to)
{
    float dot;
    Mtx mtx;
    Quaternion q;
    Quaternion qId;
    HuVecF c;
    dot = PSVECDotProduct(from, to);
    if (((dot >= 0.0f) ? dot : -dot) < 0.9999999f) {
        return fn_1_FB0(from, to, dot);
    }
    if (dot < 0.0f) {
        HuVecF a = { 0.0f, 1.0f, 0.0f };
        HuVecF b = { 0.0f, 0.0f, 1.0f };
        dot = PSVECDotProduct(&a, from);
        if (((dot >= 0.0f) ? dot : -dot) < 0.9999999f) {
            q = fn_1_FB0(&a, from, dot);
            PSMTXQuat(mtx, &q);
            PSMTXMultVec(mtx, &b, &c);
        }
        else {
            dot = PSVECDotProduct(&b, from);
            q = fn_1_FB0(&b, from, dot);
            PSMTXQuat(mtx, &q);
            PSMTXMultVec(mtx, &a, &c);
        }
        dot = PSVECDotProduct(&c, from);
        q = fn_1_FB0(from, &c, dot);
        PSMTXIdentity(mtx);
        C_QUATMtx(&qId, mtx);
        C_QUATSlerp(&qId, &q, &q, 0.001f);
        PSMTXQuat(mtx, &q);
        PSMTXMultVec(mtx, from, &c);
        dot = PSVECDotProduct(&c, to);
        return fn_1_FB0(&c, to, dot);
    }
    PSMTXIdentity(mtx);
    C_QUATMtx(&q, mtx);
    return q;
}

Quaternion fn_1_FB0(HuVecF *a, HuVecF *b, float dot)
{
    Quaternion q;
    HuVecF cross;
    float s;
    PSVECCrossProduct(a, b, &cross);
    dot = PSVECDotProduct(a, b);
    s = sqrtf(2.0f * (1.0f + dot));
    q.x = cross.x / s;
    q.y = cross.y / s;
    q.z = cross.z / s;
    q.w = s / 2.0f;
    return q;
}

#pragma auto_inline on
HuVecF fn_1_1240(HuVecF *a, HuVecF *b)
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

void fn_1_12BC(HuVecF *a, HuVecF *b)
{
    HuVecF proj;
    float lenProj;
    float lenB;
    proj = fn_1_1240(a, b);
    lenProj = PSVECMag(&proj);
    lenB = PSVECMag(b);
    if (lenProj > lenB) {
        PSVECScale(&proj, &proj, lenB / lenProj);
    }
    PSVECSubtract(b, &proj, &proj);
    PSVECAdd(a, &proj, a);
}

void fn_1_13B4(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *out)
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

s32 fn_1_159C(HuVecF *n, float d, HuVecF *a, HuVecF *b, u16 *flag)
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

float fn_1_1760(float a, float b, float t)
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

