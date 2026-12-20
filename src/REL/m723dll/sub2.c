#include "REL/m723dll.h"

/* The camera module: one camera with motion playback, quake, sway and placement from CRotM,
   CenterM and CZoomM. An indexed copy of m717's (sub2.c), without its follow mode. */

/* Viewport of each camera (x, y, width, height). */
const float lbl_1_rodata_C58[16] = { 0.0f, 0.0f, 640.0f, 480.0f, 322.0f, 2.0f, 0.0f, 0.0f, 636.0f, 476.0f, 0.0f, 0.0f, 636.0f, 476.0f, 0.0f, 0.0f };
/* Starting eye and target of each camera. */
const float lbl_1_rodata_C98[24] = {
    -1782.0f, 1025.0f, 690.0f, 100.0f, 900.0f, 690.0f,
    -1859.0f, 714.0f, 571.0f, 100.0f, 850.0f, 575.0f,
    -1859.0f, 714.0f, 571.0f, 100.0f, 850.0f, 575.0f,
    -1859.0f, 714.0f, 571.0f, 100.0f, 850.0f, 575.0f,
};

M723_CAMWORK lbl_1_bss_48;

void fn_1_3B70(void)
{
    s32 i;
    s32 j;
    s32 k;
    s32 bit;
    s32 l;

    memset(&lbl_1_bss_48, 0, sizeof(M723_CAMWORK));
    for (i = 0; i < 16; i++) {
        lbl_1_bss_48.mot[i] = -1;
    }
    lbl_1_bss_48.motNum = 0;
    for (j = 0; j < 1; j++) {
        fn_1_3ED0(j);
    }
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 20.0f, 100.0f, 40000.0f, 1.3333334f);
    for (k = 0, bit = 1; k < 1; k++, bit <<= 1) {
        Hu3DCameraViewportSet(bit, lbl_1_rodata_C58[k * 4 + 0], lbl_1_rodata_C58[k * 4 + 1], lbl_1_rodata_C58[k * 4 + 2], lbl_1_rodata_C58[k * 4 + 3], 0.0f,
            1.0f);
        Hu3DCameraScissorSet(bit, lbl_1_rodata_C58[k * 4 + 0], lbl_1_rodata_C58[k * 4 + 1], lbl_1_rodata_C58[k * 4 + 2], lbl_1_rodata_C58[k * 4 + 3]);
    }
    omAddObjEx(lbl_1_bss_0.objman, 0x7FDA, 0, 0, -1, fn_1_56D8);
    for (l = 0; l < 1; l++) {
        HuVecF pos;
        HuVecF target;

        pos.x = lbl_1_rodata_C98[l * 6 + 0];
        pos.y = lbl_1_rodata_C98[l * 6 + 1];
        pos.z = lbl_1_rodata_C98[l * 6 + 2];
        target.x = lbl_1_rodata_C98[l * 6 + 3];
        target.y = lbl_1_rodata_C98[l * 6 + 4];
        target.z = lbl_1_rodata_C98[l * 6 + 5];
        fn_1_5150(pos, target, l);
    }
}

void fn_1_3ED0(s32 camNo)
{
    M723_CAMERA *cam = &lbl_1_bss_48.cam[camNo];
    s32 i;

    for (i = 0; i < 16; i++) {
        cam->mdl[i] = -1;
    }
    cam->cur = -1;
    cam->mode = 0;
    cam->quakePower = 0.0f;
    cam->pos.x = cam->pos.y = cam->pos.z = 0.0f;
    cam->target.x = cam->target.y = cam->target.z = 0.0f;
    cam->swayAngle = 0.0f;
    cam->swayStopF = 0;
    CRotM[camNo].x = -20.0f;
    CRotM[camNo].y = 0.0f;
    CRotM[camNo].z = 0.0f;
    CenterM[camNo].x = 0.0f;
    CenterM[camNo].y = 150.0f;
    CenterM[camNo].z = 0.0f;
    CZoomM[camNo] = 8000.0f;
}

void fn_1_4068(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 1; i++) {
        fn_1_4110(i);
    }
    for (j = 0; j < lbl_1_bss_48.motNum; j++) {
        Hu3DMotionKill(lbl_1_bss_48.mot[j]);
        lbl_1_bss_48.mot[j] = -1;
    }
    lbl_1_bss_48.motNum = 0;
}

void fn_1_4110(s32 camNo)
{
    M723_CAMERA *cam = &lbl_1_bss_48.cam[camNo];
    s32 i;

    for (i = 0; i < lbl_1_bss_48.motNum; i++) {
        Hu3DModelKill(cam->mdl[i]);
        cam->mdl[i] = -1;
    }
}

void fn_1_4190(s32 dataNum)
{
    s32 i;

    if (lbl_1_bss_48.motNum < 16) {
        lbl_1_bss_48.mot[lbl_1_bss_48.motNum] = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
        for (i = 0; i < 1; i++) {
            M723_CAMERA *cam = &lbl_1_bss_48.cam[i];

            cam->mdl[lbl_1_bss_48.motNum] = Hu3DModelCameraCreate(lbl_1_bss_48.mot[lbl_1_bss_48.motNum], 1 << i);
            Hu3DCameraMotionOff(cam->mdl[lbl_1_bss_48.motNum]);
        }
        lbl_1_bss_48.motNum++;
    }
}

void fn_1_42A0(s16 no, s32 camNo)
{
    M723_CAMERA *cam = &lbl_1_bss_48.cam[camNo];

    if (cam->mdl[no] != -1) {
        if (cam->cur != -1) {
            Hu3DCameraMotionOff(cam->mdl[cam->cur]);
        }
        Hu3DCameraMotionStart(cam->mdl[no], 1 << camNo);
        cam->cur = no;
        cam->playF = 1;
    }
}

void fn_1_4348(s16 no, s32 camNo)
{
    M723_CAMERA *cam = &lbl_1_bss_48.cam[camNo];

    if (cam->mdl[no] != -1) {
        if (cam->cur != -1) {
            Hu3DCameraMotionOff(cam->mdl[cam->cur]);
        }
        Hu3DCameraMotionOn(cam->mdl[no], 1 << camNo);
        cam->cur = no;
        cam->playF = 1;
    }
}

void fn_1_43F0(s32 camNo)
{
    M723_CAMERA *cam = &lbl_1_bss_48.cam[camNo];

    if (cam->cur != -1) {
        Hu3DCameraMotionOff(cam->mdl[cam->cur]);
        cam->cur = -1;
        cam->playF = 1;
    }
}

/* Steps the camera's motion. */
void fn_1_445C(s32 camNo)
{
    M723_CAMERA *cam = &lbl_1_bss_48.cam[camNo];

    if (cam->cur != -1) {
        Hu3DCameraMotionExec(cam->mdl[cam->cur]);
    }
}

u8 fn_1_44B8(s32 camNo)
{
    u8 ret = 0;
    M723_CAMERA *cam = &lbl_1_bss_48.cam[camNo];
    u8 playF;

    if (!cam->playF) {
        return ret;
    }
    if (cam->playF == 1) {
        ret = 1;
    }
    if (Hu3DMotionEndCheck(cam->mdl[cam->cur]) == 1) {
        playF = 0;
    }
    else {
        playF = 1;
    }
    cam->playF = playF;
    return ret;
}

/* Starts a camera quake that lasts time frames. */
void fn_1_455C(s32 time, float power, s32 camNo)
{
    M723_CAMERA *cam = &lbl_1_bss_48.cam[camNo];
    HuVecF pos;
    HuVecF target;
    HuVecF up;

    if (cam->cur == -1) {
        if (cam->mode == 0) {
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

static inline HuVecF M723_UpGet(HuVecF pos, HuVecF target)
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

/* One frame of the camera quake. */
static inline void M723_CameraQuake(s32 camNo)
{
    M723_CAMERA *cam = &lbl_1_bss_48.cam[camNo];
    s32 bit = 1 << camNo;
    HuVecF pos;
    HuVecF up;
    HuVecF target;
    HuVecF ofs;
    HuVecF posDiff;
    HuVecF targetDiff;

    Hu3DCameraPosGet(bit, &pos, &up, &target);
    if (--cam->quakeTime < 0) {
        cam->mode = 0;
        up = M723_UpGet(cam->basePos, cam->baseTarget);
        Hu3DCameraPosSetV(bit, &cam->basePos, &up, &cam->baseTarget);
        return;
    }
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
    up = M723_UpGet(pos, target);
    Hu3DCameraPosSetV(bit, &pos, &up, &target);
}

void fn_1_466C(s32 camNo)
{
    M723_CAMERA *cam = &lbl_1_bss_48.cam[camNo];
    s32 bit = 1 << camNo;
    HuVecF pos;
    HuVecF up;
    HuVecF target;
    HuVecF ofs;
    HuVecF posDiff;
    HuVecF targetDiff;

    Hu3DCameraPosGet(bit, &pos, &up, &target);
    if (--cam->quakeTime < 0) {
        cam->mode = 0;
        up = fn_1_5094(cam->basePos, cam->baseTarget);
        Hu3DCameraPosSetV(bit, &cam->basePos, &up, &cam->baseTarget);
        return;
    }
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
    up = fn_1_5094(pos, target);
    Hu3DCameraPosSetV(bit, &pos, &up, &target);
}

/* Starts the camera sway. */
void fn_1_490C(s32 camNo)
{
    M723_CAMERA *cam = &lbl_1_bss_48.cam[camNo];
    HuVecF pos;
    HuVecF up;
    HuVecF target;

    if (cam->cur == -1) {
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
void fn_1_49B8(s32 camNo)
{
    M723_CAMERA *cam = &lbl_1_bss_48.cam[camNo];
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF tmp;
    float s;

    pos = cam->basePos;
    target = cam->baseTarget;
    cam->swayAngle += 0.5f;
    fn_1_2ACC(&cam->swayAngle);
    s = HuSin(cam->swayAngle);
    pos.y += 100.0f * s;
    pos.x += 50.0f * s;
    tmp = fn_1_5094(pos, target);
    up.x = tmp.x;
    up.y = tmp.y;
    up.z = tmp.z;
    Hu3DCameraPosSetV(1 << camNo, &pos, &up, &target);
    fn_1_4C30(camNo);
    if (cam->swayStopF == 1 && (0.0f == cam->swayAngle || 180.0f == cam->swayAngle)) {
        cam->swayStopF = 0;
        cam->mode = 0;
    }
}

/* Sets the base eye and target, then updates CRotM, CenterM and CZoomM. */
void fn_1_4B9C(HuVecF *posOfs, HuVecF *targetOfs, s32 camNo)
{
    M723_CAMERA *cam = &lbl_1_bss_48.cam[camNo];

    cam->basePos.x = posOfs->x;
    cam->basePos.y = posOfs->y;
    cam->basePos.z = posOfs->z;
    cam->baseTarget.x = targetOfs->x;
    cam->baseTarget.y = targetOfs->y;
    cam->baseTarget.z = targetOfs->z;
    fn_1_4C30(camNo);
}

/* Copies the camera's position into CRotM, CenterM and CZoomM. */
static inline void M723_CameraRotUpdate(s32 camNo)
{
    M723_CAMERA *cam = &lbl_1_bss_48.cam[camNo];
    HuVecF pos;
    HuVecF up;
    HuVecF target;
    HuVecF dir;
    float rotZ;

    Hu3DCameraPosGet(1 << camNo, &pos, &up, &target);
    CenterM[camNo].x = target.x;
    CenterM[camNo].y = target.y;
    CenterM[camNo].z = target.z;
    PSVECSubtract(&pos, &target, &dir);
    CRotM[camNo].x = HuAtan(-dir.y, sqrtf(dir.x * dir.x + dir.z * dir.z));
    CRotM[camNo].y = HuAtan(dir.x, dir.z);
    if (cam->cur != -1) {
        HuVecF yAxis = { 0.0f, 1.0f, 0.0f };
        HuVecF upCopy = up;

        rotZ = 57.29578f * acos(PSVECDotProduct(&yAxis, &upCopy));
        if (up.y < 0.0f) {
            rotZ = 360.0f - rotZ;
        }
        CRotM[camNo].z = rotZ;
    }
    else {
        CRotM[camNo].z = 0.0f;
    }
    CZoomM[camNo] = sqrtf(dir.z * dir.z + (dir.x * dir.x + dir.y * dir.y));
}

void fn_1_4C30(s32 camNo)
{
    M723_CameraRotUpdate(camNo);
}

/* Up vector for a camera at pos looking at target. */
HuVecF fn_1_5094(HuVecF pos, HuVecF target)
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

/* Points a camera from pos at target and copies it into CRotM, CenterM and CZoomM. */
void fn_1_5150(HuVecF pos, HuVecF target, s32 camNo)
{
    HuVecF up;
    HuVecF tmp;
    HuVecF *p;

    tmp = M723_UpGet(pos, target);
    p = &tmp;
    up = *p;
    Hu3DCameraPosSetV(1 << camNo, &pos, &up, &target);
    M723_CameraRotUpdate(camNo);
}

void fn_1_56D8(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 1; i++) {
        fn_1_5718(i);
    }
}

/* Places the camera from CRotM, CenterM and CZoomM. */
static inline void M723_CameraPlace(s32 camNo)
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
    /* Rotate up around the view direction by CRotM.z. */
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

/* One frame of a camera: follow its motion, or place it from CRotM, or quake or sway. */
void fn_1_5718(s32 camNo)
{
    M723_CAMERA *cam = &lbl_1_bss_48.cam[camNo];

    if (cam->cur != -1) {
        M723_CameraRotUpdate(camNo);
    }
    if (cam->mode == 0) {
        M723_CameraPlace(camNo);
    } else if (cam->mode != 0 && cam->cur == -1) {
        switch (cam->mode) {
            case 1:
                M723_CameraQuake(camNo);
                break;
            case 2:
                fn_1_49B8(camNo);
                break;
        }
    }
}

