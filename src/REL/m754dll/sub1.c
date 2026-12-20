#include "math.h"
#include "REL/m754dll.h"

/* Camera module: two cameras (one per team), camera motions, quake, sway and moves. */

const float lbl_1_rodata_5E0[16] = { 2.0f, 2.0f, 636.0f, 476.0f, 636.0f, 2.0f, 0.0f, 0.0f, 636.0f, 476.0f, 0.0f, 0.0f, 636.0f, 476.0f, 0.0f, 0.0f };
const float lbl_1_rodata_620[24] = {
    -267.0f, 1236.0f, 970.0f, -1228.0f, -50.0f, 2156.0f,
    -267.0f, 1236.0f, 970.0f, -1228.0f, -50.0f, 2156.0f,
};

void fn_1_3884(void)
{
    s32 i;
    s32 j;
    s32 k;
    s32 bit;
    s32 l;
    HuVecF pos;
    HuVecF target;

    memset(&lbl_1_bss_28, 0, 0x134);
    for (i = 0; i < 16; i++) {
        lbl_1_bss_28.motId[i] = -1;
    }
    lbl_1_bss_28.motNum = 0;
    for (j = 0; j < 2; j++) {
        fn_1_3BF4(j);
    }
    Hu3DCameraCreate(3);
    Hu3DCameraPerspectiveSet(3, 30.0f, 100.0f, 40000.0f, lbl_1_rodata_5E0[2] / lbl_1_rodata_5E0[3]);
    for (k = 0, bit = 1; k < 2; k++, bit <<= 1) {
        Hu3DCameraViewportSet(bit, lbl_1_rodata_5E0[k * 4], lbl_1_rodata_5E0[k * 4 + 1], lbl_1_rodata_5E0[k * 4 + 2], lbl_1_rodata_5E0[k * 4 + 3], 0.0f, 1.0f);
        Hu3DCameraScissorSet(bit, lbl_1_rodata_5E0[k * 4], lbl_1_rodata_5E0[k * 4 + 1], lbl_1_rodata_5E0[k * 4 + 2], lbl_1_rodata_5E0[k * 4 + 3]);
    }
    omAddObjEx(lbl_1_bss_0.objman, 0x7FDA, 0, 0, -1, fn_1_5EC4);
    for (l = 0; l < 2; l++) {
        pos.x = lbl_1_rodata_620[l * 6];
        pos.y = lbl_1_rodata_620[l * 6 + 1];
        pos.z = lbl_1_rodata_620[l * 6 + 2];
        target.x = lbl_1_rodata_620[l * 6 + 3];
        target.y = lbl_1_rodata_620[l * 6 + 4];
        target.z = lbl_1_rodata_620[l * 6 + 5];
        fn_1_5D50(pos, target, l);
    }
}

void fn_1_3BF4(s32 camNo)
{
    M754_CAM *cam = &lbl_1_bss_28.cam[camNo];
    s32 i;

    for (i = 0; i < 16; i++) {
        cam->mdlId[i] = -1;
    }
    cam->motNo = -1;
    cam->mode = 0;
    cam->quakePower = 0.0f;
    cam->pos.x = cam->pos.y = cam->pos.z = 0.0f;
    cam->target.x = cam->target.y = cam->target.z = 0.0f;
    cam->swayAngle = 0.0f;
    cam->stopF = 0;
    CRotM[camNo].x = 0.0f;
    CRotM[camNo].y = 0.0f;
    CRotM[camNo].z = 0.0f;
    CenterM[camNo].x = 0.0f;
    CenterM[camNo].y = 150.0f;
    CenterM[camNo].z = 0.0f;
    CZoomM[camNo] = 8000.0f;
}

void fn_1_3D8C(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        fn_1_3E34(i);
    }
    for (j = 0; j < lbl_1_bss_28.motNum; j++) {
        Hu3DMotionKill(lbl_1_bss_28.motId[j]);
        lbl_1_bss_28.motId[j] = -1;
    }
    lbl_1_bss_28.motNum = 0;
}

void fn_1_3E34(s32 camNo)
{
    M754_CAM *cam = &lbl_1_bss_28.cam[camNo];
    s32 i;

    for (i = 0; i < lbl_1_bss_28.motNum; i++) {
        Hu3DModelKill(cam->mdlId[i]);
        cam->mdlId[i] = -1;
    }
}

void fn_1_3EB4(s32 dataNum)
{
    s32 i;
    M754_CAM *cam;

    if (lbl_1_bss_28.motNum < 16) {
        lbl_1_bss_28.motId[lbl_1_bss_28.motNum] = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
        for (i = 0; i < 2; i++) {
            cam = &lbl_1_bss_28.cam[i];
            cam->mdlId[lbl_1_bss_28.motNum] = Hu3DModelCameraCreate(lbl_1_bss_28.motId[lbl_1_bss_28.motNum], 1 << i);
            Hu3DCameraMotionOff(cam->mdlId[lbl_1_bss_28.motNum]);
        }
        lbl_1_bss_28.motNum++;
    }
}

void fn_1_3FC4(s16 no, s32 camNo)
{
    M754_CAM *cam = &lbl_1_bss_28.cam[camNo];

    if (cam->mdlId[no] != -1) {
        if (cam->motNo != -1) {
            Hu3DCameraMotionOff(cam->mdlId[cam->motNo]);
        }
        Hu3DCameraMotionStart(cam->mdlId[no], 1 << camNo);
        cam->motNo = no;
        cam->motF = 1;
    }
}

void fn_1_406C(s16 no, s32 camNo)
{
    M754_CAM *cam = &lbl_1_bss_28.cam[camNo];

    if (cam->mdlId[no] != -1) {
        if (cam->motNo != -1) {
            Hu3DCameraMotionOff(cam->mdlId[cam->motNo]);
        }
        Hu3DCameraMotionOn(cam->mdlId[no], 1 << camNo);
        cam->motNo = no;
        cam->motF = 1;
    }
}

void fn_1_4114(s32 camNo)
{
    M754_CAM *cam = &lbl_1_bss_28.cam[camNo];

    if (cam->motNo != -1) {
        Hu3DCameraMotionOff(cam->mdlId[cam->motNo]);
        cam->motNo = -1;
        cam->motF = 1;
    }
}

u8 fn_1_4180(s32 camNo)
{
    u8 ret = 0;
    M754_CAM *cam = &lbl_1_bss_28.cam[camNo];

    if (cam->motF == 0) {
        return ret;
    }
    if (cam->motF == 1) {
        ret = 1;
    }
    cam->motF = (Hu3DMotionEndCheck(cam->mdlId[cam->motNo]) == 1) ? 0 : 1;
    return ret;
}

/* Starts a camera quake that lasts time frames. */
void fn_1_4224(s32 time, float power, s32 camNo)
{
    M754_CAM *cam = &lbl_1_bss_28.cam[camNo];
    HuVecF pos;
    HuVecF target;
    HuVecF up;

    if (cam->motNo == -1) {
        if (cam->mode != 1) {
            Hu3DCameraPosGet(1 << camNo, &pos, &up, &target);
            cam->basePos.x = pos.x;
            cam->basePos.y = pos.y;
            cam->basePos.z = pos.z;
            cam->baseTarget.x = target.x;
            cam->baseTarget.y = target.y;
            cam->baseTarget.z = target.z;
            cam->quakeScale = 0.0f;
        }
        cam->mode = 1;
        cam->quakeTime = time;
        cam->quakePower = power;
        cam->quakeSpeed = 1.0f / time;
    }
}

static inline void M754_VecCopy(HuVecF *dst, HuVecF *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

/* One frame of the camera quake. */
void fn_1_4334(s32 camNo)
{
    M754_CAM *cam = &lbl_1_bss_28.cam[camNo];
    s32 bit = 1 << camNo;
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF ofs;
    HuVecF posDiff;
    HuVecF targetDiff;
    HuVecF tmp1;
    HuVecF tmp2;

    Hu3DCameraPosGet(bit, &pos, &up, &target);
    if (--cam->quakeTime < 0) {
        cam->mode = 0;
        tmp1 = fn_1_57BC(cam->basePos, cam->baseTarget);
        M754_VecCopy(&up, &tmp1);
        Hu3DCameraPosSetV(bit, &cam->basePos, &up, &cam->baseTarget);
    }
    else {
        cam->quakeScale += cam->quakeSpeed;
        if (cam->quakeScale > 1.0f) {
            cam->quakeScale = 1.0f;
        }
        ofs.x = -cam->quakePower + (cam->quakePower - -cam->quakePower) * frandf();
        ofs.y = -cam->quakePower + (cam->quakePower - -cam->quakePower) * frandf();
        ofs.z = 0.0f;
        PSVECScale(&ofs, &ofs, cam->quakeScale);
        PSVECAdd(&cam->basePos, &ofs, &cam->pos);
        PSVECAdd(&cam->baseTarget, &ofs, &cam->target);
        PSVECSubtract(&cam->pos, &pos, &posDiff);
        PSVECSubtract(&cam->target, &target, &targetDiff);
        PSVECScale(&posDiff, &posDiff, 0.5f);
        PSVECScale(&targetDiff, &targetDiff, 0.5f);
        PSVECAdd(&posDiff, &pos, &pos);
        PSVECAdd(&targetDiff, &target, &target);
        tmp2 = fn_1_57BC(pos, target);
        M754_VecCopy(&up, &tmp2);
        Hu3DCameraPosSetV(bit, &pos, &up, &target);
    }
}

/* Starts the camera sway. */
void fn_1_45D4(s32 camNo)
{
    M754_CAM *cam = &lbl_1_bss_28.cam[camNo];
    HuVecF pos;
    HuVecF target;
    HuVecF up;

    if (cam->motNo == -1) {
        if (cam->mode != 2) {
            Hu3DCameraPosGet(1 << camNo, &pos, &up, &target);
            cam->basePos.x = pos.x;
            cam->basePos.y = pos.y;
            cam->basePos.z = pos.z;
            cam->baseTarget.x = target.x;
            cam->baseTarget.y = target.y;
            cam->baseTarget.z = target.z;
        }
        cam->mode = 2;
    }
}

/* One frame of the camera sway. */
void fn_1_4680(s32 camNo)
{
    M754_CAM *cam = &lbl_1_bss_28.cam[camNo];
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF tmp;
    float s;

    pos = cam->basePos;
    target = cam->baseTarget;
    cam->swayAngle += 0.5f;
    fn_1_2B80(&cam->swayAngle);
    s = HuSin(cam->swayAngle);
    pos.y += 100.0f * s;
    pos.x += 50.0f * s;
    tmp = fn_1_57BC(pos, target);
    M754_VecCopy(&up, &tmp);
    Hu3DCameraPosSetV(1 << camNo, &pos, &up, &target);
    fn_1_4BA4(camNo);
    if (cam->stopF == 1 && (0.0f == cam->swayAngle || 180.0f == cam->swayAngle)) {
        cam->stopF = 0;
        cam->mode = 0;
    }
}

static inline void M754_VecCopyP(HuVecF *dst, HuVecF *src)
{
    HuVecF *p = src;

    dst->x = p->x;
    dst->y = p->y;
    dst->z = p->z;
}

/* Starts a camera move from where the camera is now. */
void fn_1_4864(s32 camNo)
{
    M754_CAM *cam = &lbl_1_bss_28.cam[camNo];
    HuVecF pos;
    HuVecF target;
    HuVecF up;

    if (cam->motNo == -1) {
        if (cam->mode != 3) {
            Hu3DCameraPosGet(1 << camNo, &pos, &up, &target);
            cam->pos.x = pos.x;
            cam->pos.y = pos.y;
            cam->pos.z = pos.z;
            M754_VecCopyP(&cam->basePos, &cam->pos);
            cam->target.x = target.x;
            cam->target.y = target.y;
            cam->target.z = target.z;
            M754_VecCopyP(&cam->baseTarget, &cam->target);
        }
        cam->mode = 3;
    }
}

void fn_1_4958(HuVecF *posVel, HuVecF *targetVel, s32 camNo)
{
    M754_CAM *cam = &lbl_1_bss_28.cam[camNo];

    PSVECAdd(&cam->posVel, posVel, &cam->posVel);
    PSVECAdd(&cam->targetVel, targetVel, &cam->targetVel);
}

/* One frame of a camera move. */
void fn_1_49C0(s32 camNo)
{
    M754_CAM *cam = &lbl_1_bss_28.cam[camNo];
    HuVecF pos = cam->basePos;
    HuVecF target = cam->baseTarget;
    HuVecF posDiff;
    HuVecF targetDiff;
    float rate = 0.2f;

    pos.x = cam->basePos.x;
    pos.y = cam->basePos.y;
    pos.z = cam->basePos.z;
    target.x = cam->baseTarget.x;
    target.y = cam->baseTarget.y;
    target.z = cam->baseTarget.z;
    PSVECAdd(&cam->pos, &cam->posVel, &cam->pos);
    PSVECSubtract(&cam->pos, &pos, &posDiff);
    PSVECScale(&posDiff, &posDiff, rate);
    PSVECAdd(&pos, &posDiff, &pos);
    PSVECAdd(&cam->target, &cam->targetVel, &cam->target);
    PSVECSubtract(&cam->target, &target, &targetDiff);
    PSVECScale(&targetDiff, &targetDiff, rate);
    PSVECAdd(&target, &targetDiff, &target);
    fn_1_5D50(pos, target, camNo);
    cam->posVel.x = cam->posVel.y = cam->posVel.z = 0.0f;
    cam->targetVel.x = cam->targetVel.y = cam->targetVel.z = 0.0f;
    if (cam->stopF == 1) {
        cam->stopF = 0;
        cam->mode = 0;
    }
}

static inline float M754_Acosf(float x)
{
    return acos(x);
}

static inline float M754_VecDot(HuVecF a, HuVecF b)
{
    return PSVECDotProduct(&a, &b);
}

const HuVecF lbl_1_rodata_6CC = { 0.0f, 1.0f, 0.0f };

/* Copies camNo's camera position into CRotM, CenterM and CZoomM. */
inline void fn_1_4BA4(s32 camNo)
{
    M754_CAM *cam = &lbl_1_bss_28.cam[camNo];
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF dir;
    float rotZ;
    float dot;
    float rad;

    Hu3DCameraPosGet(1 << camNo, &pos, &up, &target);
    CenterM[camNo].x = target.x;
    CenterM[camNo].y = target.y;
    CenterM[camNo].z = target.z;
    PSVECSubtract(&pos, &target, &dir);
    CRotM[camNo].x = HuAtan(-dir.y, sqrtf(dir.x * dir.x + dir.z * dir.z));
    CRotM[camNo].y = HuAtan(dir.x, dir.z);
    if (cam->motNo != -1) {
        HuVecF a = lbl_1_rodata_6CC;
        HuVecF b = up;

        dot = PSVECDotProduct(&a, &b);
        rad = acos(dot);
        rotZ = 57.29578f * rad;
        if (up.y < 0.0f) {
            rotZ = 360.0f - rotZ;
        }
        CRotM[camNo].z = rotZ;
    }
    else {
        CRotM[camNo].z = 0.0f;
    }
    CZoomM[camNo] = sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
}

/* fn_1_4BA4 as inlined into fn_1_5878 and fn_1_5F04. */
static inline void M754_CamRotGet(s32 camNo)
{
    M754_CAM *cam = &lbl_1_bss_28.cam[camNo];
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF dir;
    float rotZ;
    float dot;

    Hu3DCameraPosGet(1 << camNo, &pos, &up, &target);
    CenterM[camNo].x = target.x;
    CenterM[camNo].y = target.y;
    CenterM[camNo].z = target.z;
    PSVECSubtract(&pos, &target, &dir);
    CRotM[camNo].x = HuAtan(-dir.y, sqrtf(dir.x * dir.x + dir.z * dir.z));
    CRotM[camNo].y = HuAtan(dir.x, dir.z);
    if (cam->motNo != -1) {
        HuVecF a = lbl_1_rodata_6CC;
        HuVecF b = up;

        dot = PSVECDotProduct(&a, &b);
        rotZ = 57.29578f * M754_Acosf(dot);
        if (up.y < 0.0f) {
            rotZ = 360.0f - rotZ;
        }
        CRotM[camNo].z = rotZ;
    }
    else {
        CRotM[camNo].z = 0.0f;
    }
    CZoomM[camNo] = sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
}

/* Builds camNo's camera from CRotM, CenterM and CZoomM, rolled around the view by CRotM.z. */
void fn_1_5008(s32 camNo)
{
    HuVecF pos;
    HuVecF target;
    HuVecF rollUp;
    HuVecF up;
    HuVecF dir;
    float rotX;
    float rotY;
    float rotZ;

    rotX = CRotM[camNo].x;
    rotY = CRotM[camNo].y;
    rotZ = CRotM[camNo].z;
    pos.x = CenterM[camNo].x + CZoomM[camNo] * (HuSin(rotY) * HuCos(rotX));
    pos.y = CenterM[camNo].y + CZoomM[camNo] * -HuSin(rotX);
    pos.z = CenterM[camNo].z + CZoomM[camNo] * (HuCos(rotY) * HuCos(rotX));
    target.x = CenterM[camNo].x;
    target.y = CenterM[camNo].y;
    target.z = CenterM[camNo].z;
    up.x = HuSin(rotY) * HuSin(rotX);
    up.y = HuCos(rotX);
    up.z = HuCos(rotY) * HuSin(rotX);
    PSVECSubtract(&pos, &target, &dir);
    PSVECNormalize(&dir, &dir);
    rollUp.x = up.x * (dir.x * dir.x + (1.0f - dir.x * dir.x) * HuCos(rotZ))
        + up.y * (dir.x * dir.y * (1.0 - HuCos(rotZ)) - dir.z * HuSin(rotZ))
        + up.z * (dir.x * dir.z * (1.0 - HuCos(rotZ)) + dir.y * HuSin(rotZ));
    rollUp.y = up.x * (dir.x * dir.y * (1.0 - HuCos(rotZ)) + dir.z * HuSin(rotZ))
        + up.y * (dir.y * dir.y + (1.0f - dir.y * dir.y) * HuCos(rotZ))
        + up.z * (dir.y * dir.z * (1.0 - HuCos(rotZ)) - dir.x * HuSin(rotZ));
    rollUp.z = up.x * (dir.x * dir.z * (1.0 - HuCos(rotZ)) - dir.y * HuSin(rotZ))
        + up.y * (dir.y * dir.z * (1.0 - HuCos(rotZ)) + dir.x * HuSin(rotZ))
        + up.z * (dir.z * dir.z + (1.0f - dir.z * dir.z) * HuCos(rotZ));
    PSVECNormalize(&rollUp, &rollUp);
    Hu3DCameraPosSetV(1 << camNo, &pos, &rollUp, &target);
}

/* Up vector for a camera at pos looking at target. */
inline HuVecF fn_1_57BC(HuVecF pos, HuVecF target)
{
    HuVecF yAxis = { 0.0f, 1.0f, 0.0f };
    HuVecF up;
    HuVecF dir;
    HuVecF side;

    PSVECSubtract(&target, &pos, &dir);
    PSVECNormalize(&dir, &dir);
    PSVECCrossProduct(&yAxis, &dir, &side);
    PSVECNormalize(&side, &side);
    PSVECCrossProduct(&dir, &side, &up);
    PSVECNormalize(&up, &up);
    return up;
}

void fn_1_5878(HuVecF pos, HuVecF target, s32 camNo)
{
    M754_CAM *cam = &lbl_1_bss_28.cam[camNo];

    cam->basePos.x = pos.x;
    cam->basePos.y = pos.y;
    cam->basePos.z = pos.z;
    cam->baseTarget.x = target.x;
    cam->baseTarget.y = target.y;
    cam->baseTarget.z = target.z;
    M754_CamRotGet(camNo);
}

/* fn_1_57BC as inlined into fn_1_5D50: the original kept an unused pointer to pos. */
static inline HuVecF M754_UpGet(HuVecF pos, HuVecF target)
{
    HuVecF *posP = &pos;
    HuVecF yAxis = { 0.0f, 1.0f, 0.0f };
    HuVecF up;
    HuVecF dir;
    HuVecF side;

    (void)posP;
    PSVECSubtract(&target, &pos, &dir);
    PSVECNormalize(&dir, &dir);
    PSVECCrossProduct(&yAxis, &dir, &side);
    PSVECNormalize(&side, &side);
    PSVECCrossProduct(&dir, &side, &up);
    PSVECNormalize(&up, &up);
    return up;
}

/* Points camNo's camera from pos at target. */
void fn_1_5D50(HuVecF pos, HuVecF target, s32 camNo)
{
    HuVecF up;
    HuVecF tmp;
    HuVecF *p;

    tmp = M754_UpGet(pos, target);
    p = &tmp;
    up = *p;
    Hu3DCameraPosSetV(1 << camNo, &pos, &up, &target);
    fn_1_5878(pos, target, camNo);
}

/* fn_1_4334 as inlined into fn_1_5F04 (fn_1_57BC inlined too). */
static inline void M754_CamQuake(s32 camNo)
{
    M754_CAM *cam = &lbl_1_bss_28.cam[camNo];
    s32 bit = 1 << camNo;
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF ofs;
    HuVecF posDiff;
    HuVecF targetDiff;
    HuVecF tmp1;
    HuVecF tmp2;

    Hu3DCameraPosGet(bit, &pos, &up, &target);
    if (--cam->quakeTime < 0) {
        cam->mode = 0;
        tmp1 = fn_1_57BC(cam->basePos, cam->baseTarget);
        M754_VecCopy(&up, &tmp1);
        Hu3DCameraPosSetV(bit, &cam->basePos, &up, &cam->baseTarget);
    }
    else {
        cam->quakeScale += cam->quakeSpeed;
        if (cam->quakeScale > 1.0f) {
            cam->quakeScale = 1.0f;
        }
        ofs.x = -cam->quakePower + (cam->quakePower - -cam->quakePower) * frandf();
        ofs.y = -cam->quakePower + (cam->quakePower - -cam->quakePower) * frandf();
        ofs.z = 0.0f;
        PSVECScale(&ofs, &ofs, cam->quakeScale);
        PSVECAdd(&cam->basePos, &ofs, &cam->pos);
        PSVECAdd(&cam->baseTarget, &ofs, &cam->target);
        PSVECSubtract(&cam->pos, &pos, &posDiff);
        PSVECSubtract(&cam->target, &target, &targetDiff);
        PSVECScale(&posDiff, &posDiff, 0.5f);
        PSVECScale(&targetDiff, &targetDiff, 0.5f);
        PSVECAdd(&posDiff, &pos, &pos);
        PSVECAdd(&targetDiff, &target, &target);
        tmp2 = fn_1_57BC(pos, target);
        M754_VecCopy(&up, &tmp2);
        Hu3DCameraPosSetV(bit, &pos, &up, &target);
    }
}

/* Camera object: runs fn_1_5F04 for both cameras. */
void fn_1_5EC4(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        fn_1_5F04(i);
    }
}

void fn_1_5F04(s32 camNo)
{
    M754_CAM *cam = &lbl_1_bss_28.cam[camNo];

    if (cam->motNo != -1) {
        M754_CamRotGet(camNo);
    }
    switch (cam->mode) {
        case 0:
            fn_1_5008(camNo);
            break;
        case 1:
            M754_CamQuake(camNo);
            break;
        case 2:
            fn_1_4680(camNo);
            break;
        case 3:
            fn_1_49C0(camNo);
            break;
    }
}
