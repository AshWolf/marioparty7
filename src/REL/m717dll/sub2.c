#include "REL/m717dll.h"

/* The camera module (motions, quake, sway and follow for each camera) and the players.
   A player walks onto the stage by a script, rides the lift when it is their turn and pulls
   the lever; the computer pulls it when the chosen piece passes the right spot. */

unsigned int lbl_1_data_1F0[8] = { 0xB00000, 0xB00001, 0xB00002, 0xAA00AB, 0xAA00AC, 0xAA00AD, 0xB00006, 0xB00007 };
float lbl_1_data_210 = 980.665f;
char lbl_1_data_214[] = "m717-null1";
char lbl_1_data_21F[] = "m717-null2";
char lbl_1_data_22A[] = "m717-null3";
char lbl_1_data_235[] = "m717-null22";
char lbl_1_data_241[] = "m717-null25";
char lbl_1_data_24D[] = "m717-null26";
char lbl_1_data_259[] = "m717-null27";
char lbl_1_data_265[] = "m717-null28";
char lbl_1_data_271[] = "m717-null29";
char lbl_1_data_27D[] = "m717-null23";
char lbl_1_data_289[] = "m717-null24";
char lbl_1_data_295[] = "m717-null5";
char lbl_1_data_2A0[] = "m717-null6";
char lbl_1_data_2AB[] = "m717-null7";
char lbl_1_data_2B6[] = "m717-null8";
/* The stage objects the walk scripts go to; their positions are read at setup. */
char *lbl_1_data_2C4[16] = {
    NULL,
    lbl_1_data_214,
    lbl_1_data_21F,
    lbl_1_data_22A,
    lbl_1_data_235,
    lbl_1_data_241,
    lbl_1_data_24D,
    lbl_1_data_259,
    lbl_1_data_265,
    lbl_1_data_271,
    lbl_1_data_27D,
    lbl_1_data_289,
    lbl_1_data_295,
    lbl_1_data_2A0,
    lbl_1_data_2AB,
    lbl_1_data_2B6,
};
HuVecF lbl_1_data_304[16] = { { 0.0f, 0.0f, 1200.0f } };

M717_CAMWORK lbl_1_bss_40;
float lbl_1_bss_F0;

/* Viewport of each camera: x, y, width, height. */
const float lbl_1_rodata_888[4][4] = {
    { 0.0f, 0.0f, 640.0f, 480.0f },
    { 322.0f, 2.0f, 316.0f, 476.0f },
    { 636.0f, 476.0f, 0.0f, 0.0f },
    { 636.0f, 476.0f, 0.0f, 0.0f },
};
/* Starting eye and target of each camera. */
const float lbl_1_rodata_8C8[4][6] = {
    { 0.0f, 1142.0f, 3166.0f, 0.0f, -800.0f, -525.0f },
    { 1065.0f, 717.0f, 112.0f, 825.0f, 150.0f, -975.0f },
    { 0.0f, 1577.0f, 1401.0f, 0.0f, 150.0f, 0.0f },
    { 0.0f, 1500.0f, 1500.0f, 0.0f, 0.0f, 0.0f },
};

void fn_1_3F10(void)
{
    s32 i;
    s32 j;
    s32 k;
    s32 bit;
    s32 l;

    memset(&lbl_1_bss_40, 0, sizeof(M717_CAMWORK));
    for (i = 0; i < 16; i++) {
        lbl_1_bss_40.mot[i] = -1;
    }
    lbl_1_bss_40.motNum = 0;
    for (j = 0; j < 1; j++) {
        fn_1_4270(j);
    }
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 20.0f, 100.0f, 40000.0f, 1.3333334f);
    for (k = 0, bit = 1; k < 1; k++, bit <<= 1) {
        Hu3DCameraViewportSet(bit, lbl_1_rodata_888[k][0], lbl_1_rodata_888[k][1], lbl_1_rodata_888[k][2], lbl_1_rodata_888[k][3], 0.0f,
            1.0f);
        Hu3DCameraScissorSet(bit, lbl_1_rodata_888[k][0], lbl_1_rodata_888[k][1], lbl_1_rodata_888[k][2], lbl_1_rodata_888[k][3]);
    }
    omAddObjEx(lbl_1_bss_0.objman, 0x7FDA, 0, 0, -1, fn_1_6540);
    for (l = 0; l < 1; l++) {
        HuVecF pos;
        HuVecF target;

        pos.x = lbl_1_rodata_8C8[l][0];
        pos.y = lbl_1_rodata_8C8[l][1];
        pos.z = lbl_1_rodata_8C8[l][2];
        target.x = lbl_1_rodata_8C8[l][3];
        target.y = lbl_1_rodata_8C8[l][4];
        target.z = lbl_1_rodata_8C8[l][5];
        fn_1_63CC(pos, target, l);
    }
}

void fn_1_4270(s32 camNo)
{
    M717_CAMERA *cam = &lbl_1_bss_40.cam[camNo];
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

void fn_1_4408(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 1; i++) {
        fn_1_44B0(i);
    }
    for (j = 0; j < lbl_1_bss_40.motNum; j++) {
        Hu3DMotionKill(lbl_1_bss_40.mot[j]);
        lbl_1_bss_40.mot[j] = -1;
    }
    lbl_1_bss_40.motNum = 0;
}

void fn_1_44B0(s32 camNo)
{
    M717_CAMERA *cam = &lbl_1_bss_40.cam[camNo];
    s32 i;

    for (i = 0; i < lbl_1_bss_40.motNum; i++) {
        Hu3DModelKill(cam->mdl[i]);
        cam->mdl[i] = -1;
    }
}

void fn_1_4530(s32 dataNum)
{
    s32 i;

    if (lbl_1_bss_40.motNum < 16) {
        lbl_1_bss_40.mot[lbl_1_bss_40.motNum] = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
        for (i = 0; i < 1; i++) {
            M717_CAMERA *cam = &lbl_1_bss_40.cam[i];

            cam->mdl[lbl_1_bss_40.motNum] = Hu3DModelCameraCreate(lbl_1_bss_40.mot[lbl_1_bss_40.motNum], 1 << i);
            Hu3DCameraMotionOff(cam->mdl[lbl_1_bss_40.motNum]);
        }
        lbl_1_bss_40.motNum++;
    }
}

void fn_1_4640(s16 no, s32 camNo)
{
    M717_CAMERA *cam = &lbl_1_bss_40.cam[camNo];

    if (cam->mdl[no] != -1) {
        if (cam->cur != -1) {
            Hu3DCameraMotionOff(cam->mdl[cam->cur]);
        }
        Hu3DCameraMotionStart(cam->mdl[no], 1 << camNo);
        cam->cur = no;
        cam->playF = 1;
    }
}

void fn_1_46E8(s16 no, s32 camNo)
{
    M717_CAMERA *cam = &lbl_1_bss_40.cam[camNo];

    if (cam->mdl[no] != -1) {
        if (cam->cur != -1) {
            Hu3DCameraMotionOff(cam->mdl[cam->cur]);
        }
        Hu3DCameraMotionOn(cam->mdl[no], 1 << camNo);
        cam->cur = no;
        cam->playF = 1;
    }
}

void fn_1_4790(s32 camNo)
{
    M717_CAMERA *cam = &lbl_1_bss_40.cam[camNo];

    if (cam->cur != -1) {
        Hu3DCameraMotionOff(cam->mdl[cam->cur]);
        cam->cur = -1;
        cam->playF = 1;
    }
}

u8 fn_1_47FC(s32 camNo)
{
    u8 ret = 0;
    M717_CAMERA *cam = &lbl_1_bss_40.cam[camNo];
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
void fn_1_48A0(s32 time, float power, s32 camNo)
{
    M717_CAMERA *cam = &lbl_1_bss_40.cam[camNo];
    HuVecF pos;
    HuVecF up;
    HuVecF target;

    if (cam->cur == -1) {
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

static inline HuVecF M717_UpGet(HuVecF pos, HuVecF target)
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
static inline void M717_CameraQuake(s32 camNo)
{
    M717_CAMERA *cam = &lbl_1_bss_40.cam[camNo];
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
        up = M717_UpGet(cam->basePos, cam->baseTarget);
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
    up = M717_UpGet(pos, target);
    Hu3DCameraPosSetV(bit, &pos, &up, &target);
}

void fn_1_49B0(s32 camNo)
{
    M717_CAMERA *cam = &lbl_1_bss_40.cam[camNo];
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
        up = fn_1_5E38(cam->basePos, cam->baseTarget);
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
    up = fn_1_5E38(pos, target);
    Hu3DCameraPosSetV(bit, &pos, &up, &target);
}

/* Starts the camera sway. */
void fn_1_4C50(s32 camNo)
{
    M717_CAMERA *cam = &lbl_1_bss_40.cam[camNo];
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
void fn_1_4CFC(s32 camNo)
{
    M717_CAMERA *cam = &lbl_1_bss_40.cam[camNo];
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF tmp;
    float s;

    pos = cam->basePos;
    target = cam->baseTarget;
    cam->swayAngle += 0.5f;
    fn_1_2F38(&cam->swayAngle);
    s = HuSin(cam->swayAngle);
    pos.y += 100.0f * s;
    pos.x += 50.0f * s;
    tmp = fn_1_5E38(pos, target);
    up.x = tmp.x;
    up.y = tmp.y;
    up.z = tmp.z;
    Hu3DCameraPosSetV(1 << camNo, &pos, &up, &target);
    fn_1_5220(camNo);
    if (cam->swayStopF == 1 && (0.0f == cam->swayAngle || 180.0f == cam->swayAngle)) {
        cam->swayStopF = 0;
        cam->mode = 0;
    }
}

/* Starts following: the camera eases toward its position plus the offsets added each frame. */
void fn_1_4EE0(s32 camNo)
{
    M717_CAMERA *cam = &lbl_1_bss_40.cam[camNo];
    HuVecF pos;
    HuVecF up;
    HuVecF target;

    if (cam->cur == -1) {
        if (cam->mode != 3) {
            Hu3DCameraPosGet(1 << camNo, &pos, &up, &target);
            cam->pos.x = pos.x;
            cam->pos.y = pos.y;
            cam->pos.z = pos.z;
            {
                HuVecF *p = &cam->pos;

                cam->basePos.x = p->x;
                cam->basePos.y = p->y;
                cam->basePos.z = p->z;
            }
            cam->target.x = target.x;
            cam->target.y = target.y;
            cam->target.z = target.z;
            {
                HuVecF *p = &cam->target;

                cam->baseTarget.x = p->x;
                cam->baseTarget.y = p->y;
                cam->baseTarget.z = p->z;
            }
        }
        cam->mode = 3;
    }
}

void fn_1_4FD4(HuVecF *posOfs, HuVecF *targetOfs, s32 camNo)
{
    M717_CAMERA *cam = &lbl_1_bss_40.cam[camNo];

    PSVECAdd(&cam->posOfs, posOfs, &cam->posOfs);
    PSVECAdd(&cam->targetOfs, targetOfs, &cam->targetOfs);
}

/* One frame of following. */
void fn_1_503C(s32 camNo)
{
    M717_CAMERA *cam = &lbl_1_bss_40.cam[camNo];
    HuVecF pos = cam->basePos;
    HuVecF target = cam->baseTarget;
    HuVecF diff;
    float k = 0.2f;

    pos.x = cam->basePos.x;
    pos.y = cam->basePos.y;
    pos.z = cam->basePos.z;
    target.x = cam->baseTarget.x;
    target.y = cam->baseTarget.y;
    target.z = cam->baseTarget.z;
    PSVECAdd(&cam->pos, &cam->posOfs, &cam->pos);
    PSVECSubtract(&cam->pos, &pos, &diff);
    PSVECScale(&diff, &diff, k);
    PSVECAdd(&pos, &diff, &pos);
    PSVECAdd(&cam->target, &cam->targetOfs, &cam->target);
    PSVECSubtract(&cam->target, &target, &diff);
    PSVECScale(&diff, &diff, k);
    PSVECAdd(&target, &diff, &target);
    fn_1_63CC(pos, target, camNo);
    cam->posOfs.x = cam->posOfs.y = cam->posOfs.z = 0.0f;
    cam->targetOfs.x = cam->targetOfs.y = cam->targetOfs.z = 0.0f;
    if (cam->swayStopF == 1) {
        cam->swayStopF = 0;
        cam->mode = 0;
    }
}

/* Copies the camera's position into CRotM, CenterM and CZoomM. */
static inline void M717_CameraRotUpdate(s32 camNo)
{
    M717_CAMERA *cam = &lbl_1_bss_40.cam[camNo];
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

void fn_1_5220(s32 camNo)
{
    M717_CameraRotUpdate(camNo);
}

/* Places the camera from CRotM, CenterM and CZoomM. */
void fn_1_5684(s32 camNo)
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

/* Up vector for a camera at pos looking at target. */
HuVecF fn_1_5E38(HuVecF pos, HuVecF target)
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

/* Sets the camera's base eye and target and copies them into CRotM, CenterM and CZoomM. */
void fn_1_5EF4(HuVecF pos, HuVecF target, s32 camNo)
{
    M717_CAMERA *cam = &lbl_1_bss_40.cam[camNo];

    cam->basePos.x = pos.x;
    cam->basePos.y = pos.y;
    cam->basePos.z = pos.z;
    cam->baseTarget.x = target.x;
    cam->baseTarget.y = target.y;
    cam->baseTarget.z = target.z;
    M717_CameraRotUpdate(camNo);
}

/* Points a camera from pos at target. */
void fn_1_63CC(HuVecF pos, HuVecF target, s32 camNo)
{
    HuVecF up;
    HuVecF tmp;
    HuVecF *p;

    tmp = M717_UpGet(pos, target);
    p = &tmp;
    up = *p;
    Hu3DCameraPosSetV(1 << camNo, &pos, &up, &target);
    fn_1_5EF4(pos, target, camNo);
}

void fn_1_6540(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 1; i++) {
        fn_1_6580(i);
    }
}

/* One frame of a camera: follow its motion, or place it from CRotM, or quake, sway or follow. */
void fn_1_6580(s32 camNo)
{
    M717_CAMERA *cam = &lbl_1_bss_40.cam[camNo];

    if (cam->cur != -1) {
        M717_CameraRotUpdate(camNo);
        return;
    }
    switch (cam->mode) {
        case 0:
            fn_1_5684(camNo);
            break;
        case 1:
            M717_CameraQuake(camNo);
            break;
        case 2:
            fn_1_4CFC(camNo);
            break;
        case 3:
            fn_1_503C(camNo);
            break;
    }
}

/* Where each character's lift is among the stage models (7 means none). */
const s16 lbl_1_rodata_9B8[12] = { 8, 8, 7, 8, 8, 7, 7, 9, 8, 9, 8, 8 };
/* Where each player starts. */
const HuVecF lbl_1_rodata_9D0[4] = {
    { 0.0f, 0.0f, 2200.0f },
    { 0.0f, 0.0f, 2800.0f },
    { 0.0f, 0.0f, 2600.0f },
    { 0.0f, 0.0f, 2400.0f },
};
/* Walk scripts: onto the stage at the start, back to the stage, and off it. */
const M717_ACTION lbl_1_rodata_A00[10] = {
    { 8, -1, 0.0f, -1, 0 },
    { 0, 0, 0.0f, -1, 2 },
    { 0, 4, 0.0f, -1, 2 },
    { 0, 5, 0.0f, -1, 2 },
    { 0, 6, 0.0f, -1, 2 },
    { 0, 7, 0.0f, -1, 2 },
    { 2, -1, 180.0f, -1, 1 },
    { 5, -1, 0.0f, -1, 0 },
    { 4, -1, 0.0f, -1, -1 },
    { 7, -1, 0.0f, -1, -1 },
};
const M717_ACTION lbl_1_rodata_AC8[6] = {
    { 8, -1, 0.0f, -1, 0 },
    { 0, 0, 0.0f, -1, 2 },
    { 0, 4, 0.0f, -1, 2 },
    { 0, 3, 0.0f, -1, 2 },
    { 2, -1, 90.0f, -1, 1 },
    { 7, -1, 0.0f, -1, 0 },
};
const M717_ACTION lbl_1_rodata_B40[6] = {
    { 8, -1, 0.0f, -1, 0 },
    { 0, 0, 0.0f, -1, 2 },
    { 0, 4, 0.0f, -1, 2 },
    { 0, 2, 0.0f, -1, 2 },
    { 2, -1, 90.0f, -1, 1 },
    { 7, -1, 0.0f, -1, 0 },
};
const M717_ACTION lbl_1_rodata_BB8[6] = {
    { 8, -1, 0.0f, -1, 0 },
    { 0, 0, 0.0f, -1, 2 },
    { 0, 4, 0.0f, -1, 2 },
    { 0, 1, 0.0f, -1, 2 },
    { 2, -1, 90.0f, -1, 1 },
    { 7, -1, 0.0f, -1, 0 },
};
const M717_ACTION lbl_1_rodata_C30[9] = {
    { 8, -1, 0.0f, -1, 0 },
    { 0, 4, 0.0f, -1, 2 },
    { 0, 5, 0.0f, -1, 2 },
    { 0, 6, 0.0f, -1, 2 },
    { 0, 7, 0.0f, -1, 2 },
    { 2, -1, 180.0f, -1, 1 },
    { 5, -1, 0.0f, -1, 0 },
    { 4, -1, 0.0f, -1, -1 },
    { 7, -1, 0.0f, -1, -1 },
};
const M717_ACTION lbl_1_rodata_CE4[4] = {
    { 8, -1, 0.0f, -1, 0 },
    { 1, 3, 0.0f, -1, 1 },
    { 2, -1, 90.0f, -1, 1 },
    { 7, -1, 0.0f, -1, 0 },
};
const M717_ACTION lbl_1_rodata_D34[4] = {
    { 8, -1, 0.0f, -1, 0 },
    { 1, 2, 0.0f, -1, 1 },
    { 2, -1, 90.0f, -1, 1 },
    { 7, -1, 0.0f, -1, 0 },
};
const M717_ACTION lbl_1_rodata_D84[8] = {
    { 6, -1, 0.0f, -1, 0 },
    { 0, 8, 0.0f, -1, 2 },
    { 0, 9, 0.0f, -1, 2 },
    { 0, 10, 0.0f, -1, 2 },
    { 0, 11, 0.0f, -1, 2 },
    { 0, 12, 0.0f, -1, 2 },
    { 2, -1, 180.0f, -1, 1 },
    { 7, -1, 0.0f, -1, 0 },
};
const M717_ACTION lbl_1_rodata_E24[8] = {
    { 6, -1, 0.0f, -1, 0 },
    { 0, 8, 0.0f, -1, 2 },
    { 0, 9, 0.0f, -1, 2 },
    { 0, 10, 0.0f, -1, 2 },
    { 0, 11, 0.0f, -1, 2 },
    { 0, 13, 0.0f, -1, 2 },
    { 2, -1, 180.0f, -1, 1 },
    { 7, -1, 0.0f, -1, 0 },
};
const M717_ACTION lbl_1_rodata_EC4[8] = {
    { 6, -1, 0.0f, -1, 0 },
    { 0, 8, 0.0f, -1, 2 },
    { 0, 9, 0.0f, -1, 2 },
    { 0, 10, 0.0f, -1, 2 },
    { 0, 11, 0.0f, -1, 2 },
    { 0, 14, 0.0f, -1, 2 },
    { 2, -1, 180.0f, -1, 1 },
    { 7, -1, 0.0f, -1, 0 },
};
const M717_ACTION lbl_1_rodata_F64[7] = {
    { 6, -1, 0.0f, -1, 0 },
    { 0, 8, 0.0f, -1, 2 },
    { 0, 9, 0.0f, -1, 2 },
    { 0, 10, 0.0f, -1, 2 },
    { 0, 11, 0.0f, -1, 2 },
    { 0, 15, 0.0f, -1, 2 },
    { 7, -1, 0.0f, -1, 0 },
};
const M717_SCRIPT lbl_1_rodata_FF0[4] = {
    { lbl_1_rodata_A00, 10 },
    { lbl_1_rodata_AC8, 6 },
    { lbl_1_rodata_B40, 6 },
    { lbl_1_rodata_BB8, 6 },
};
const M717_SCRIPT lbl_1_rodata_1010[3] = {
    { lbl_1_rodata_C30, 9 },
    { lbl_1_rodata_CE4, 4 },
    { lbl_1_rodata_D34, 4 },
};
const M717_SCRIPT lbl_1_rodata_1028[4] = {
    { lbl_1_rodata_D84, 8 },
    { lbl_1_rodata_E24, 8 },
    { lbl_1_rodata_EC4, 8 },
    { lbl_1_rodata_F64, 7 },
};
/* Computer: chance in percent, by difficulty, of choosing each piece, of aiming off, the spot
   each piece is aimed at and which side it has to be on. */
const float lbl_1_rodata_1048[4][4] = {
    { 75.0f, 95.0f, 100.0f, 100.0f },
    { 50.0f, 85.0f, 100.0f, 100.0f },
    { 30.0f, 75.0f, 95.0f, 100.0f },
    { 0.0f, 40.0f, 85.0f, 100.0f },
};
const float lbl_1_rodata_1088[4] = { 45.0f, 60.0f, 75.0f, 90.0f };
const float lbl_1_rodata_1098[4] = { 180.0f, 260.0f, 80.0f, 150.0f };
const s32 lbl_1_rodata_10A8[4] = { 0, 1, 1, 0 };

M717_PTMF lbl_1_data_3C4 = { 0, -1, fn_1_8758 };
char lbl_1_data_3D0[] = "move_all-null-cha";
M717_PTMF lbl_1_data_3E4 = { 0, -1, fn_1_8B0C };
M717_PTMF lbl_1_data_3F0 = { 0, -1, fn_1_9154 };
M717_PTMF lbl_1_data_3FC = { 0, -1, fn_1_8E10 };
M717_PTMF lbl_1_data_408 = { 0, -1, fn_1_7F38 };
M717_PTMF lbl_1_data_414 = { 0, -1, fn_1_7F98 };
M717_PTMF lbl_1_data_420 = { 0, -1, fn_1_7FF8 };
M717_PTMF lbl_1_data_42C = { 0, -1, fn_1_81FC };
M717_PTMF lbl_1_data_438 = { 0, -1, fn_1_82C0 };
M717_PTMF lbl_1_data_444 = { 0, -1, fn_1_83EC };
M717_PTMF lbl_1_data_450 = { 0, -1, fn_1_8558 };
M717_PTMF lbl_1_data_45C = { 0, -1, fn_1_8224 };
M717_PTMF lbl_1_data_468 = { 0, -1, fn_1_826C };
M717_PTMF lbl_1_data_474 = { 0, -1, fn_1_94A4 };
M717_PTMF lbl_1_data_480 = { 0, -1, fn_1_94A4 };
M717_PTMF lbl_1_data_48C = { 0, -1, fn_1_9524 };
M717_PTMF lbl_1_data_498 = { 0, -1, fn_1_94A4 };
M717_PTMF lbl_1_data_4A4 = { 0, -1, fn_1_9524 };
M717_PTMF lbl_1_data_4B0 = { 0, -1, fn_1_94A4 };
M717_PTMF lbl_1_data_4BC = { 0, -1, fn_1_9524 };
M717_VTBL lbl_1_data_4C8 = { NULL, NULL, { fn_1_8710 } };

static inline void M717_PlayerStateSet(M717_PLAYER *this, M717_PTMF state)
{
    this->state = state;
}

static inline void M717_PlayerMotSet(M717_PLAYER *this, u32 mot, u8 forceF, u8 noLoopF, float shift)
{
    u32 attr;

    if (this->curMot != mot || forceF) {
        CharModelAttrSet(this->charNo, 0x40000002);
        if (!noLoopF) {
            attr = 0x40000001;
        }
        else {
            attr = 0;
        }
        CharMotionShiftSet(this->charNo, mot, 0.0f, shift, attr);
        this->curMot = mot;
    }
}

static inline s16 M717_GameMdlGet(M717_GAME *game, s32 no)
{
    s16 mdl = game->base.obj->mdlId[no];

    return mdl;
}

M717_PLAYER *fn_1_6DD8(M717_PLAYER *this, s32 playerNo, s32 no)
{
    fn_1_31C(&this->base, 0x66, 0, 0);
    this->base.vtbl = &lbl_1_data_4C8;
    memset(&this->mgPlayer, 0, 0x9C);
    memset(&this->comF, 0, 0x10);
    this->playerNo = playerNo;
    this->no = no;
    this->padNo = GwPlayerConf[playerNo].padNo;
    this->curMot = 8;
    fn_1_6F00(this);
    return this;
}

M717_PLAYER *fn_1_6E88(M717_PLAYER *this, s16 del)
{
    if (this) {
        this->base.vtbl = &lbl_1_data_4C8;
        Hu3DLLightKill(this->mdlId, this->lightId);
        Hu3DModelKill(this->mdlId);
        fn_1_3D4(&this->base, 0);
        if (del > 0) {
            fn_1_3E84(this);
        }
    }
    return this;
}

void fn_1_6F00(M717_PLAYER *this)
{
    s32 i;
    s32 j;
    s16 lightId;

    {
        MGACTOR_PARAM param;

        param.height = 150.0f;
        param.radius = 40.0f;
        param.param = this->no;
        param.type = 0;
        param.narrowHook = (COL_NARROW_HOOK)fn_1_9954;
        param.attr = 0;
        param.correctHookParam = 0;
        this->mgPlayer = MgPlayerCreate(this->playerNo, &param, 4, 1, 0xFFFFFFE3, NULL);
    }
    this->mdlId = this->mgPlayer->actor->mdlId;
    this->charNo = this->mgPlayer->charNo;
    MgPlayerVibrateCreate(this->mgPlayer);
    this->liftMdl = M717_GameMdlGet(lbl_1_bss_0.game, 7);
    {
        const HuVecF *start = &lbl_1_rodata_9D0[this->playerNo];

        this->pos.x = start->x;
        this->pos.y = start->y;
        this->pos.z = start->z;
    }
    MgActorPosSet(this->mgPlayer->actor, &this->pos);
    this->mgPlayer->actor->rotY = this->rotY = 180.0f;
    MgPlayerDespawn(this->mgPlayer);
    Hu3DModelPosSetV(this->mdlId, &this->pos);
    Hu3DModelRotSet(this->mdlId, 0.0f, 180.0f, 0.0f);
    this->prevPos.x = this->pos.x;
    this->prevPos.y = this->pos.y;
    this->prevPos.z = this->pos.z;
    Hu3DModelLayerSet(this->mdlId, 0);
    lightId = Hu3DLLightCreate(this->mdlId, 0.0f, 1000.0f, 100.0f, 0.0f, 0.0f, -1.0f, 0x88, 0x88, 0x88);
    Hu3DLLightInfinitytSet(this->mdlId, lightId);
    Hu3DLLightStaticSet(this->mdlId, lightId, 1);
    this->lightId = lightId;
    CharEffectLayerSet(2);
    CharModelVoiceFlagSet(this->charNo, 0);
    Hu3DModelShadowSet(this->mdlId);
    {
        s16 stageMdl = M717_GameMdlGet(lbl_1_bss_0.game, 1);
        HuVecF pos;

        for (i = 0; i < 16; i++) {
            if (lbl_1_data_2C4[i]) {
                Hu3DModelObjPosGet(stageMdl, lbl_1_data_2C4[i], &pos);
                lbl_1_data_304[i].x = pos.x;
                lbl_1_data_304[i].y = pos.y;
                lbl_1_data_304[i].z = pos.z;
            }
        }
    }
    for (j = 0; j < 8; j++) {
        this->motId[j] = (s16)CharMotionCreate(this->charNo, lbl_1_data_1F0[j]);
    }
    CharMotionDataClose(this->charNo);
    M717_PlayerStateSet(this, lbl_1_data_3C4);
}

void fn_1_7284(M717_PLAYER *this, u32 mot, u8 forceF, u8 noLoopF, float shift)
{
    u32 attr;

    if (this->curMot != mot || forceF) {
        CharModelAttrSet(this->charNo, 0x40000002);
        if (!noLoopF) {
            attr = 0x40000001;
        }
        else {
            attr = 0;
        }
        CharMotionShiftSet(this->charNo, mot, 0.0f, shift, attr);
        this->curMot = mot;
    }
}

static inline void M717_PlayerPadRead(M717_PLAYER *this)
{
    memset(&this->stkX, 0, 0xC);
    this->btnDown = HuPadBtnDown[this->padNo];
    this->btn = HuPadBtn[this->padNo];
    this->stkX = HuPadStkX[this->padNo];
    this->stkY = HuPadStkY[this->padNo];
}

void fn_1_733C(M717_PLAYER *this)
{
    memset(&this->stkX, 0, 0xC);
    this->btnDown = HuPadBtnDown[this->padNo];
    this->btn = HuPadBtn[this->padNo];
    this->stkX = HuPadStkX[this->padNo];
    this->stkY = HuPadStkY[this->padNo];
}

void fn_1_742C(M717_PLAYER *this)
{
    MgPlayerPadSet(this->mgPlayer, (s8)this->stkX, (s8)this->stkY,
        this->btnDown | (HuPadBtnDown[this->mgPlayer->padNo] & ~(PAD_BUTTON_A | PAD_BUTTON_B)),
        this->btn | (HuPadBtn[this->mgPlayer->padNo] & ~(PAD_BUTTON_A | PAD_BUTTON_B)));
}

static inline float M717_Fabs(float x)
{
    return fabs(x);
}

/* Walks toward target at speed; returns 1 once within radius. Turns to face the way. */
u8 fn_1_74DC(M717_PLAYER *this, HuVecF *target, float speed, float radius)
{
    HuVecF pos;
    HuVecF dir;
    HuVecF norm;
    float dist;
    float angle;
    float step;
    float turn;
    float absTurn;
    float limit = 0.001 + radius * radius;

    pos.x = this->pos.x;
    pos.y = this->pos.y;
    pos.z = this->pos.z;
    PSVECSubtract(target, &pos, &dir);
    dist = PSVECMag(&dir);
    if (dist < limit) {
        return 1;
    }
    PSVECNormalize(&dir, &norm);
    dir.y = 0.0f;
    fn_1_2D88(&dir, &dir);
    if (dir.z > 1.0f) {
        dir.z = 1.0f;
    }
    else if (dir.z < -1.0f) {
        dir.z = -1.0f;
    }
    angle = acos(dir.z);
    if (dir.x < 0.0f) {
        angle = -angle;
    }
    angle = (180.0f * angle) / 3.141592653589793;
    step = speed * (dist / speed);
    if (step > speed) {
        step = speed;
    }
    pos.x += norm.x * step;
    pos.y += norm.y * step;
    pos.z += norm.z * step;
    Hu3DModelPosSetV(this->mdlId, &pos);
    turn = angle - this->rotY;
    absTurn = M717_Fabs(turn);
    if (absTurn > 180.0f) {
        absTurn = 360.0f - absTurn;
        if (turn > 0.0f) {
            absTurn *= -1.0f;
        }
        turn = absTurn;
    }
    turn *= 0.2f;
    this->rotY += turn;
    fn_1_2F38(&this->rotY);
    Hu3DModelRotSet(this->mdlId, 0.0f, this->rotY, 0.0f);
    this->pos.x = pos.x;
    this->pos.y = pos.y;
    this->pos.z = pos.z;
    return 0;
}

/* Turns toward target by speed a frame; returns 1 once facing it. */
static inline u8 M717_TurnTo(M717_PLAYER *this, float target, float speed)
{
    float rotY = this->rotY;
    float diff = target - rotY;
    float absDiff = M717_Fabs(diff);
    u8 doneF = 0;

    if (absDiff > 180.0f) {
        absDiff = 360.0f - absDiff;
        if (diff > 0.0f) {
            absDiff *= -1.0f;
        }
        diff = absDiff;
    }
    if (diff > 0.0f) {
        if ((diff -= speed) < 0.0f) {
            rotY = target;
            doneF = 1;
        }
        else {
            rotY += speed;
        }
    }
    else {
        if ((diff += speed) > 0.0f) {
            rotY = target;
            doneF = 1;
        }
        else {
            rotY -= speed;
        }
    }
    fn_1_2F38(&rotY);
    Hu3DModelRotSet(this->mdlId, 0.0f, rotY, 0.0f);
    this->rotY = rotY;
    return doneF;
}

u8 fn_1_7840(M717_PLAYER *this, float target, float speed)
{
    float rotY = this->rotY;
    float diff = target - rotY;
    float absDiff = M717_Fabs(diff);
    u8 doneF = 0;

    if (absDiff > 180.0f) {
        absDiff = 360.0f - absDiff;
        if (diff > 0.0f) {
            absDiff *= -1.0f;
        }
        diff = absDiff;
    }
    if (diff > 0.0f) {
        if ((diff -= speed) < 0.0f) {
            rotY = target;
            doneF = 1;
        }
        else {
            rotY += speed;
        }
    }
    else {
        if ((diff += speed) > 0.0f) {
            rotY = target;
            doneF = 1;
        }
        else {
            rotY -= speed;
        }
    }
    fn_1_2F38(&rotY);
    Hu3DModelRotSet(this->mdlId, 0.0f, rotY, 0.0f);
    this->rotY = rotY;
    return doneF;
}

/* Keeps the player standing on the lift. */
static inline void M717_PlayerOnLift(M717_PLAYER *this)
{
    s16 mdl = this->liftMdl;
    HuVecF pos;

    Hu3DMotionCalc(mdl);
    Hu3DModelObjPosGet(mdl, lbl_1_data_3D0, &pos);
    Hu3DModelPosSetV(this->mdlId, &pos);
    this->pos.x = pos.x;
    this->pos.y = pos.y;
    this->pos.z = pos.z;
}

void fn_1_79F4(M717_PLAYER *this)
{
    s16 mdl = this->liftMdl;
    HuVecF pos;

    Hu3DMotionCalc(mdl);
    Hu3DModelObjPosGet(mdl, lbl_1_data_3D0, &pos);
    Hu3DModelPosSetV(this->mdlId, &pos);
    this->pos.x = pos.x;
    this->pos.y = pos.y;
    this->pos.z = pos.z;
}

static inline void M717_DoneSet(u16 bit)
{
    M717_GAME *game = lbl_1_bss_0.game;

    game->doneMask |= bit;
}

static inline s32 M717_BoardPullNum(M717_BOARD *board)
{
    return board->w.pullNum;
}

/* Starts pulling the lever if the board takes more pulls and the player is not pulling. */
u8 fn_1_7A68(M717_PLAYER *this)
{
    s32 num = M717_BoardPullNum(lbl_1_bss_0.board);

    if (num >= 5) {
        return 0;
    }
    if (this->pullMode == 0) {
        this->pullMode++;
        return 1;
    }
    return 0;
}

void fn_1_7AD4(M717_PLAYER *this)
{
    M717_PlayerStateSet(this, lbl_1_data_3E4);
}

/* A new turn starts: the player whose turn it was walks off, the next one walks on. */
void fn_1_7B18(M717_PLAYER *this, s32 turnNo)
{
    s32 diff = turnNo - this->playerNo;

    if (diff == 1) {
        this->waitNo = this->playerNo;
        fn_1_7C78(this);
        M717_PlayerStateSet(this, lbl_1_data_3F0);
    }
    else if (diff <= 0) {
        this->waitNo = fabs(diff);
        fn_1_7C78(this);
        M717_PlayerStateSet(this, lbl_1_data_3FC);
    }
    else {
        M717_DoneSet(1 << this->playerNo);
    }
}

void fn_1_7C78(M717_PLAYER *this)
{
    memset(&this->step, 0, 0x18);
}

/* Runs one frame of a walk script; returns 1 once it is done. */
static inline u8 M717_ScriptRun(M717_PLAYER *this, const M717_ACTION *list, s32 num)
{
    M717_PTMF func[9] = { { 0 } };
    s32 step;
    const M717_ACTION *act;

    func[0] = lbl_1_data_408;
    func[1] = lbl_1_data_414;
    func[2] = lbl_1_data_420;
    func[3] = lbl_1_data_42C;
    func[4] = lbl_1_data_438;
    func[5] = lbl_1_data_444;
    func[6] = lbl_1_data_450;
    func[7] = lbl_1_data_45C;
    func[8] = lbl_1_data_468;
    step = this->step;
    act = &list[step];
    if (step >= num) {
        return 1;
    }
    this->stepFunc = func[act->type];
    if (((u8 (*)(M717_PLAYER *, const M717_ACTION *))this->stepFunc.func)(
            (M717_PLAYER *)((u8 *)this + this->stepFunc.thisOfs), act)
        == 1) {
        this->stepTime = 0;
        step++;
    }
    this->step = step;
    if (act->motNo != -1) {
        M717_PlayerMotSet(this, this->motId[act->motNo], 0, 0, 4.0f);
    }
    if (step >= num) {
        return 1;
    }
    return 0;
}

u8 fn_1_7CAC(M717_PLAYER *this, const M717_ACTION *list, s32 num)
{
    M717_PTMF func[9] = { { 0 } };
    s32 step;
    const M717_ACTION *act;

    func[0] = lbl_1_data_408;
    func[1] = lbl_1_data_414;
    func[2] = lbl_1_data_420;
    func[3] = lbl_1_data_42C;
    func[4] = lbl_1_data_438;
    func[5] = lbl_1_data_444;
    func[6] = lbl_1_data_450;
    func[7] = lbl_1_data_45C;
    func[8] = lbl_1_data_468;
    step = this->step;
    act = &list[step];
    if (step >= num) {
        return 1;
    }
    this->stepFunc = func[act->type];
    if (((u8 (*)(M717_PLAYER *, const M717_ACTION *))this->stepFunc.func)(
            (M717_PLAYER *)((u8 *)this + this->stepFunc.thisOfs), act)
        == 1) {
        this->stepTime = 0;
        step++;
    }
    this->step = step;
    if (act->motNo != -1) {
        M717_PlayerMotSet(this, this->motId[act->motNo], 0, 0, 4.0f);
    }
    if (step >= num) {
        return 1;
    }
    return 0;
}

/* Script step 0: walk to a spot. */
u8 fn_1_7F38(M717_PLAYER *this, const M717_ACTION *act)
{
    return fn_1_74DC(this, &lbl_1_data_304[act->spot], 10.0f, 1.0f);
}

/* Script step 1: walk slowly to a spot. */
u8 fn_1_7F98(M717_PLAYER *this, const M717_ACTION *act)
{
    return fn_1_74DC(this, &lbl_1_data_304[act->spot], 3.0f, 1.0f);
}

/* Script step 2: turn to an angle. */
u8 fn_1_7FF8(M717_PLAYER *this, const M717_ACTION *act)
{
    return M717_TurnTo(this, act->angle, 3.0f);
}

/* Script step 3: wait. */
u8 fn_1_81FC(M717_PLAYER *this, const M717_ACTION *act)
{
    if (++this->stepTime >= act->time) {
        return 1;
    }
    return 0;
}

/* Script step 7: report that the player is in place. */
u8 fn_1_8224(M717_PLAYER *this, const M717_ACTION *act)
{
    M717_DoneSet(1 << this->playerNo);
    return 1;
}

static inline u16 M717_GameDoneMask(M717_GAME *game)
{
    return game->doneMask;
}

/* Script step 8: wait for the intro. */
u8 fn_1_826C(M717_PLAYER *this, const M717_ACTION *act)
{
    u16 mask = M717_GameDoneMask(lbl_1_bss_0.game);

    if (mask & 0x10) {
        return 1;
    }
    return 0;
}

/* Script step 4: pose, then stand. */
u8 fn_1_82C0(M717_PLAYER *this, const M717_ACTION *act)
{
    switch (this->stepTime) {
        case 0:
            M717_PlayerMotSet(this, this->motId[3], 1, 1, 4.0f);
            this->stepTime++;
            break;
        case 1:
            if (Hu3DMotionEndCheck(this->mdlId)) {
                M717_PlayerMotSet(this, this->motId[4], 1, 0, 4.0f);
                return 1;
            }
            break;
    }
    return 0;
}

/* Script step 5: ride the character's lift up. */
u8 fn_1_83EC(M717_PLAYER *this, const M717_ACTION *act)
{
    s16 mdlNo = lbl_1_rodata_9B8[this->charNo];
    s16 mdl = M717_GameMdlGet(lbl_1_bss_0.game, mdlNo);

    if (mdlNo == 7) {
        return 1;
    }
    switch (this->stepTime) {
        case 0:
            Hu3DModelAttrSet(this->liftMdl, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(mdl, 0x40000004);
            Hu3DMotionTimeSet(mdl, 0.0f);
            Hu3DModelAttrReset(mdl, 0x40000002);
            this->liftMdl = mdl;
            HuAudFXPlay(0x580);
            this->stepTime++;
            break;
        case 1:
            M717_PlayerOnLift(this);
            if (Hu3DMotionEndCheck(mdl)) {
                return 1;
            }
            break;
    }
    return 0;
}

/* Script step 6: ride the lift down and get off it. */
u8 fn_1_8558(M717_PLAYER *this, const M717_ACTION *act)
{
    s16 mdlNo = lbl_1_rodata_9B8[this->charNo];
    s16 mdl = M717_GameMdlGet(lbl_1_bss_0.game, mdlNo);

    if (mdlNo == 7) {
        M717_DoneSet(0x10);
        return 1;
    }
    switch (this->stepTime) {
        case 0:
            Hu3DModelAttrSet(mdl, 0x40000004);
            Hu3DModelAttrReset(mdl, 0x40000002);
            HuAudFXPlay(0x580);
            this->stepTime++;
            break;
        case 1:
            M717_PlayerOnLift(this);
            if (Hu3DMotionEndCheck(mdl)) {
                Hu3DModelAttrSet(mdl, HU3D_ATTR_DISPOFF);
                mdl = M717_GameMdlGet(lbl_1_bss_0.game, 7);
                Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(mdl, 0x40000002);
                this->liftMdl = mdl;
                M717_DoneSet(0x10);
                return 1;
            }
            break;
    }
    return 0;
}

void fn_1_8710(M717_PLAYER *this)
{
    if (fn_1_11828(&this->state)) {
        ((void (*)(M717_PLAYER *))this->state.func)((M717_PLAYER *)((u8 *)this + this->state.thisOfs));
    }
}

static inline void M717_PlayerPadSet(M717_PLAYER *this)
{
    MgPlayerPadSet(this->mgPlayer, 0, 0, HuPadBtnDown[this->mgPlayer->padNo] & ~(PAD_BUTTON_A | PAD_BUTTON_B),
        HuPadBtn[this->mgPlayer->padNo] & ~(PAD_BUTTON_A | PAD_BUTTON_B));
}

/* Intro: walk onto the stage by the player's script. */
void fn_1_8758(M717_PLAYER *this)
{
    M717_PlayerPadSet(this);
    switch (MgSeqModeGet()) {
        case 2:
            switch (this->mode) {
                case 0:
                    memset(&this->step, 0, 0x18);
                    this->mode++;
                    break;
                case 1:
                    if (M717_ScriptRun(this, lbl_1_rodata_FF0[this->playerNo].list, lbl_1_rodata_FF0[this->playerNo].num)) {
                        this->mode++;
                    }
                    break;
            }
            break;
        case 5:
            M717_PlayerStateSet(this, lbl_1_data_474);
            break;
    }
}

/* The player's turn: pull the lever to stop the pieces. */
void fn_1_8B0C(M717_PLAYER *this)
{
    M717_PlayerOnLift(this);
    if (this->comF == 1) {
        fn_1_995C(this);
    }
    else {
        M717_PlayerPadRead(this);
    }
    switch (this->pullMode) {
        case 1:
            M717_PlayerMotSet(this, this->motId[5], 1, 1, 4.0f);
            this->time = 0;
            this->pullMode++;
            break;
        case 2:
            if (++this->time >= 35) {
                fn_1_AC10(lbl_1_bss_0.board);
                this->time = 0;
                HuAudFXPlay(0x581);
                this->pullMode++;
            }
            break;
        case 3:
            if (Hu3DMotionEndCheck(this->mdlId)) {
                M717_PlayerMotSet(this, this->motId[4], 1, 0, 4.0f);
                this->time = 0;
                this->pullMode = 0;
            }
            break;
    }
    if (lbl_1_bss_0.board->w.doneF && this->pullMode == 0) {
        M717_PlayerStateSet(this, lbl_1_data_480);
    }
}

/* Walk back onto the stage after waiting. */
void fn_1_8E10(M717_PLAYER *this)
{
    if (M717_ScriptRun(this, lbl_1_rodata_1010[this->waitNo].list, lbl_1_rodata_1010[this->waitNo].num)) {
        if (MgSeqModeGet() == 6) {
            this->mode = 0;
            M717_PlayerStateSet(this, lbl_1_data_48C);
        }
        else {
            M717_PlayerStateSet(this, lbl_1_data_498);
        }
    }
}

/* Walk off the stage after the player's turn. */
void fn_1_9154(M717_PLAYER *this)
{
    if (M717_ScriptRun(this, lbl_1_rodata_1028[this->waitNo].list, lbl_1_rodata_1028[this->waitNo].num)) {
        if (MgSeqModeGet() == 6 || MgSeqModeGet() == 7) {
            this->mode = 0;
            M717_PlayerStateSet(this, lbl_1_data_4A4);
        }
        else {
            M717_PlayerStateSet(this, lbl_1_data_4B0);
        }
    }
}

/* Waiting: go to the results when the game ends. */
void fn_1_94A4(M717_PLAYER *this)
{
    if (MgSeqModeGet() == 6 || MgSeqModeGet() == 7) {
        this->mode = 0;
        M717_PlayerStateSet(this, lbl_1_data_4BC);
    }
}

/* Results: turn to the front, then cheer or slump. */
void fn_1_9524(M717_PLAYER *this)
{
    switch (MgSeqModeGet()) {
        case 6:
        case 7:
            switch (this->mode) {
                case 0:
                    MgPlayerDespawn(this->mgPlayer);
                    Hu3DModelAttrReset(this->mdlId, HU3D_ATTR_DISPOFF);
                    M717_PlayerMotSet(this, this->mgPlayer->omObj->mtnId[1], 0, 0, 4.0f);
                    this->mode++;
                    break;
                case 1:
                    if (M717_TurnTo(this, 0.0f, 3.0f)) {
                        M717_PlayerMotSet(this, this->mgPlayer->omObj->mtnId[0], 1, 0, 4.0f);
                        this->mode++;
                    }
                    break;
            }
            break;
        case 8:
            if (MgSeqFrameNoGet() == 0) {
                CharModelVoiceFlagSet(this->charNo, 1);
                if (lbl_1_bss_0.game->winF[this->playerNo]) {
                    M717_PlayerMotSet(this, this->motId[6], 1, 1, 4.0f);
                }
                else {
                    M717_PlayerMotSet(this, this->motId[7], 1, 1, 4.0f);
                }
            }
            break;
    }
}

s32 fn_1_9954(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    return 1;
}

static inline HuVecF M717_PiecePos(M717_PIECES *pieces, s32 no)
{
    return pieces->w.piece[no].pos;
}

static inline HuVecF M717_PieceBasePos(M717_PIECES *pieces, s32 no)
{
    return pieces->w.piece[no].basePos;
}

/* Computer: choose a piece, then pull the lever when it passes its spot. */
void fn_1_995C(M717_PLAYER *this)
{
    s32 i;
    float r;
    HuVecF pos;
    HuVecF basePos;
    float diff;
    s32 side;
    float absX;
    float hi;
    float lo;
    float w;

    switch (this->comMode) {
        case 0:
            r = 100.0f * frandf();
            for (i = 0; i < 4; i++) {
                if (r < lbl_1_rodata_1048[this->comDif][i]) {
                    break;
                }
            }
            this->comPiece = i;
            r = 100.0f * frandf();
            if (r >= lbl_1_rodata_1088[this->comDif]) {
                this->comOfs = -20.0f + 40.0f * frandf();
            }
            else {
                this->comOfs = 0.0f;
            }
            this->comMode++;
            break;
        case 1:
            pos = M717_PiecePos(lbl_1_bss_0.pieces, this->comPiece);
            basePos = M717_PieceBasePos(lbl_1_bss_0.pieces, this->comPiece);
            diff = pos.x - basePos.x;
            side = 0;
            absX = 0.0f;
            hi = this->comOfs + lbl_1_rodata_1098[this->comPiece];
            lo = hi;
            w = 4.0f + 4.0f * frandf();
            hi += w;
            lo -= w;
            if (diff < 0.0f) {
                if (pos.x < 0.0f) {
                    side = 1;
                }
                else {
                    side = 0;
                }
            }
            else {
                if (pos.x >= 0.0f) {
                    side = 1;
                }
                else {
                    side = 0;
                }
            }
            absX = M717_Fabs(pos.x);
            if (side == lbl_1_rodata_10A8[this->comPiece] && absX <= hi && absX >= lo) {
                if (M717_BoardPullNum(lbl_1_bss_0.board) < 5 && this->pullMode == 0) {
                    this->pullMode++;
                }
                this->comMode = 0;
            }
            break;
    }
}

void fn_1_9CF4(void) { }

void fn_1_9CF8(void) { }

void fn_1_9CFC(void) { }

/* Static initializer: gravity per frame squared. */
void fn_1_9D00(void)
{
    lbl_1_bss_F0 = (1.0f / 60.0f) * ((1.0f / 60.0f) * lbl_1_data_210);
}

__declspec(section ".ctors") static void (*const lbl_1_ctors_4)(void) = fn_1_9D00;
