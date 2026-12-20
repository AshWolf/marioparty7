#include "REL/m724dll.h"

/* Camera module: camera motions, quake and sway. */

s16 lbl_1_bss_38[16];
s16 lbl_1_bss_58[16];
s16 lbl_1_bss_78;
s16 lbl_1_bss_7A;
u8 lbl_1_bss_7C;
s16 lbl_1_bss_7E;
s32 lbl_1_bss_80;
float lbl_1_bss_84;
float lbl_1_bss_88;
float lbl_1_bss_8C;
HuVecF lbl_1_bss_90;
HuVecF lbl_1_bss_9C;
float lbl_1_bss_A8;
u8 lbl_1_bss_AC;
HuVecF lbl_1_bss_B0;
HuVecF lbl_1_bss_BC;

void fn_1_3D48(void)
{
    s32 i;
    HuVecF pos;
    HuVecF target;

    for (i = 0; i < 16; i++) {
        lbl_1_bss_38[i] = lbl_1_bss_58[i] = -1;
    }
    lbl_1_bss_78 = 0;
    lbl_1_bss_7A = -1;
    lbl_1_bss_7E = 0;
    lbl_1_bss_84 = 0.0f;
    lbl_1_bss_90.x = lbl_1_bss_90.y = lbl_1_bss_90.z = 0.0f;
    lbl_1_bss_9C.x = lbl_1_bss_9C.y = lbl_1_bss_9C.z = 0.0f;
    lbl_1_bss_A8 = 0.0f;
    lbl_1_bss_AC = 0;
    CRot.x = -20.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 150.0f;
    Center.z = 0.0f;
    CZoom = 8000.0f;
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 20.0f, 60000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    omAddObjEx(lbl_1_bss_0.objman, 0x7FDA, 0, 0, -1, fn_1_5850);
    pos.x = 0.0f;
    pos.y = 1868.0f;
    pos.z = 983.0f;
    target.x = 0.0f;
    target.y = -375.0f;
    target.z = 0.0f;
    fn_1_51A4(pos, target);
}

void fn_1_40A8(void)
{
    s32 i;

    for (i = 0; i < lbl_1_bss_78; i++) {
        Hu3DModelKill(lbl_1_bss_58[i]);
        lbl_1_bss_38[i] = lbl_1_bss_58[i] = -1;
    }
}

void fn_1_4130(s32 dataNum)
{
    if (lbl_1_bss_78 < 16) {
        lbl_1_bss_38[lbl_1_bss_78] = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_58[lbl_1_bss_78] = Hu3DModelCameraCreate(lbl_1_bss_38[lbl_1_bss_78], 1);
        Hu3DCameraMotionOff(lbl_1_bss_58[lbl_1_bss_78]);
        lbl_1_bss_78++;
    }
}

void fn_1_4220(s16 no)
{
    if (lbl_1_bss_58[no] != -1) {
        if (lbl_1_bss_7A != -1) {
            Hu3DCameraMotionOff(lbl_1_bss_58[lbl_1_bss_7A]);
        }
        Hu3DCameraMotionStart(lbl_1_bss_58[no], 1);
        lbl_1_bss_7A = no;
        lbl_1_bss_7C = 1;
    }
}

void fn_1_42DC(s16 no)
{
    if (lbl_1_bss_58[no] != -1) {
        if (lbl_1_bss_7A != -1) {
            Hu3DCameraMotionOff(lbl_1_bss_58[lbl_1_bss_7A]);
        }
        Hu3DCameraMotionOn(lbl_1_bss_58[no], 1);
        lbl_1_bss_7A = no;
        lbl_1_bss_7C = 1;
    }
}

void fn_1_4398(void)
{
    if (lbl_1_bss_7A != -1) {
        Hu3DCameraMotionOff(lbl_1_bss_58[lbl_1_bss_7A]);
        lbl_1_bss_7A = -1;
        lbl_1_bss_7C = 0;
    }
}

u8 fn_1_440C(void)
{
    if (!lbl_1_bss_7C) {
        return 1;
    }
    {
        u8 motionF;

        if (Hu3DMotionEndCheck(lbl_1_bss_58[lbl_1_bss_7A]) == 1) {
            motionF = 0;
        }
        else {
            motionF = 1;
        }
        lbl_1_bss_7C = motionF;
    }
    return 0;
}

/* Starts a camera quake that lasts time frames. */
void fn_1_4494(s32 time, float power)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up;

    if (lbl_1_bss_7A == -1) {
        if (lbl_1_bss_7E == 0) {
            Hu3DCameraPosGet(1, &pos, &up, &target);
            lbl_1_bss_B0.x = pos.x;
            lbl_1_bss_B0.y = pos.y;
            lbl_1_bss_B0.z = pos.z;
            lbl_1_bss_BC.x = target.x;
            lbl_1_bss_BC.y = target.y;
            lbl_1_bss_BC.z = target.z;
            lbl_1_bss_8C = 0.0f;
        }
        lbl_1_bss_7E = 1;
        lbl_1_bss_80 = time;
        lbl_1_bss_84 = power;
        lbl_1_bss_88 = 1.0f / time;
    }
}

/* One frame of the camera quake. */
void fn_1_45E0(void)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF ofs;
    HuVecF posDiff;
    HuVecF targetDiff;

    Hu3DCameraPosGet(1, &pos, &up, &target);
    if (--lbl_1_bss_80 < 0) {
        lbl_1_bss_7E = 0;
        Hu3DCameraPosSetV(1, &lbl_1_bss_B0, &up, &lbl_1_bss_BC);
        return;
    }
    lbl_1_bss_8C += lbl_1_bss_88;
    if (lbl_1_bss_8C > 1.0f) {
        lbl_1_bss_8C = 1.0f;
    }
    ofs.x = -lbl_1_bss_84 + (lbl_1_bss_84 - -lbl_1_bss_84) * frandf();
    ofs.y = -lbl_1_bss_84 + (lbl_1_bss_84 - -lbl_1_bss_84) * frandf();
    ofs.z = 0.0f;
    PSVECScale(&ofs, &ofs, lbl_1_bss_8C);
    PSVECAdd(&lbl_1_bss_B0, &ofs, &lbl_1_bss_90);
    PSVECAdd(&lbl_1_bss_BC, &ofs, &lbl_1_bss_9C);
    PSVECSubtract(&lbl_1_bss_90, &pos, &posDiff);
    PSVECSubtract(&lbl_1_bss_9C, &target, &targetDiff);
    PSVECScale(&posDiff, &posDiff, 0.5f);
    PSVECScale(&targetDiff, &targetDiff, 0.5f);
    PSVECAdd(&posDiff, &pos, &pos);
    PSVECAdd(&targetDiff, &target, &target);
    Hu3DCameraPosSetV(1, &pos, &up, &target);
}

/* Starts the camera sway. */
void fn_1_4828(void)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up;

    if (lbl_1_bss_7A == -1) {
        if (lbl_1_bss_7E == 0) {
            Hu3DCameraPosGet(1, &pos, &up, &target);
            lbl_1_bss_B0.x = pos.x;
            lbl_1_bss_B0.y = pos.y;
            lbl_1_bss_B0.z = pos.z;
            lbl_1_bss_BC.x = target.x;
            lbl_1_bss_BC.y = target.y;
            lbl_1_bss_BC.z = target.z;
        }
        lbl_1_bss_7E = 2;
    }
}

/* One frame of the camera sway. */
void fn_1_48F0(void)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF tmp;
    float s;

    pos = lbl_1_bss_B0;
    target = lbl_1_bss_BC;
    lbl_1_bss_A8 += 0.5f;
    fn_1_26BC(&lbl_1_bss_A8);
    s = HuSin(lbl_1_bss_A8);
    pos.y += 100.0f * s;
    pos.x += 50.0f * s;
    tmp = fn_1_5048(pos, target);
    up.x = tmp.x;
    up.y = tmp.y;
    up.z = tmp.z;
    Hu3DCameraPosSetV(1, &pos, &up, &target);
    fn_1_4B90();
    if (lbl_1_bss_AC == 1 && (0.0f == lbl_1_bss_A8 || 180.0f == lbl_1_bss_A8)) {
        lbl_1_bss_AC = 0;
        lbl_1_bss_7E = 0;
    }
}

void fn_1_4AF8(HuVecF *pos, HuVecF *target)
{
    lbl_1_bss_B0.x = pos->x;
    lbl_1_bss_B0.y = pos->y;
    lbl_1_bss_B0.z = pos->z;
    lbl_1_bss_BC.x = target->x;
    lbl_1_bss_BC.y = target->y;
    lbl_1_bss_BC.z = target->z;
    fn_1_4B90();
}

/* Copies the camera's position into CRot, Center and CZoom. */
inline void fn_1_4B90(void)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF dir;
    HuVecF up0;
    HuVecF up1;
    float dot;
    float angle;
    float rotZ;

    Hu3DCameraPosGet(1, &pos, &up, &target);
    Center.x = target.x;
    Center.y = target.y;
    Center.z = target.z;
    PSVECSubtract(&pos, &target, &dir);
    CRot.x = HuAtan(-dir.y, sqrtf(dir.x * dir.x + dir.z * dir.z));
    CRot.y = HuAtan(dir.x, dir.z);
    if (lbl_1_bss_7A != -1) {
        up0 = fn_1_5048(pos, target);
        up1 = fn_1_5104(pos, target, up);
        dot = PSVECDotProduct(&up0, &up1);
        angle = acos(dot);
        rotZ = 57.29578f * angle;
        if (up.y < 0.0f) {
            rotZ = 360.0f - rotZ;
        }
        CRot.z = rotZ;
    }
    else {
        CRot.z = 0.0f;
    }
    CZoom = sqrtf(dir.z * dir.z + (dir.x * dir.x + dir.y * dir.y));
}

/* Up vector for a camera at pos looking at target. */
inline HuVecF fn_1_5048(HuVecF pos, HuVecF target)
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

/* fn_1_5048 as inlined into fn_1_51A4: the original kept an unused pointer to pos. */
HuVecF fn_1_5104(HuVecF pos, HuVecF target, HuVecF up)
{
    HuVecF out;
    HuVecF dir;
    HuVecF side;

    PSVECSubtract(&target, &pos, &dir);
    PSVECNormalize(&dir, &dir);
    PSVECCrossProduct(&up, &dir, &side);
    PSVECNormalize(&side, &side);
    PSVECCrossProduct(&dir, &side, &out);
    PSVECNormalize(&out, &out);
    return out;
}

static inline HuVecF M724_UpGet(HuVecF pos, HuVecF target)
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

void fn_1_51A4(HuVecF pos, HuVecF target)
{
    HuVecF up;
    HuVecF tmp;
    HuVecF *p;

    tmp = M724_UpGet(pos, target);
    p = &tmp;
    up = *p;
    Hu3DCameraPosSetV(1, &pos, &up, &target);
    fn_1_4B90();
}

/* One frame of the camera quake, inlined into fn_1_5850. */
static inline void M724_CameraQuake(void)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF ofs;
    HuVecF posDiff;
    HuVecF targetDiff;

    Hu3DCameraPosGet(1, &pos, &up, &target);
    if (--lbl_1_bss_80 < 0) {
        lbl_1_bss_7E = 0;
        Hu3DCameraPosSetV(1, &lbl_1_bss_B0, &up, &lbl_1_bss_BC);
        return;
    }
    lbl_1_bss_8C += lbl_1_bss_88;
    if (lbl_1_bss_8C > 1.0f) {
        lbl_1_bss_8C = 1.0f;
    }
    ofs.x = -lbl_1_bss_84 + (lbl_1_bss_84 - -lbl_1_bss_84) * frandf();
    ofs.y = -lbl_1_bss_84 + (lbl_1_bss_84 - -lbl_1_bss_84) * frandf();
    ofs.z = 0.0f;
    PSVECScale(&ofs, &ofs, lbl_1_bss_8C);
    PSVECAdd(&lbl_1_bss_B0, &ofs, &lbl_1_bss_90);
    PSVECAdd(&lbl_1_bss_BC, &ofs, &lbl_1_bss_9C);
    PSVECSubtract(&lbl_1_bss_90, &pos, &posDiff);
    PSVECSubtract(&lbl_1_bss_9C, &target, &targetDiff);
    PSVECScale(&posDiff, &posDiff, 0.5f);
    PSVECScale(&targetDiff, &targetDiff, 0.5f);
    PSVECAdd(&posDiff, &pos, &pos);
    PSVECAdd(&targetDiff, &target, &target);
    Hu3DCameraPosSetV(1, &pos, &up, &target);
}

/* Camera object: follows motions, CRot/Center/CZoom, quake and sway. */
void fn_1_5850(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF target;
    HuVecF rollUp;
    HuVecF up;
    HuVecF dir;
    float rotX;
    float rotY;
    float rotZ;

    if (lbl_1_bss_7A != -1) {
        fn_1_4B90();
    }
    if (lbl_1_bss_7E == 0) {
        rotX = CRot.x;
        rotY = CRot.y;
        rotZ = CRot.z;
        pos.x = Center.x + CZoom * (HuSin(rotY) * HuCos(rotX));
        pos.y = Center.y + CZoom * -HuSin(rotX);
        pos.z = Center.z + CZoom * (HuCos(rotY) * HuCos(rotX));
        target.x = Center.x;
        target.y = Center.y;
        target.z = Center.z;
        up.x = HuSin(rotY) * HuSin(rotX);
        up.y = HuCos(rotX);
        up.z = HuCos(rotY) * HuSin(rotX);
        PSVECSubtract(&pos, &target, &dir);
        PSVECNormalize(&dir, &dir);
        /* Rotate up around the view direction by CRot.z. */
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
        Hu3DCameraPosSetV(1, &pos, &rollUp, &target);
    }
    else if (lbl_1_bss_7E != 0 && lbl_1_bss_7A == -1) {
        /* The quake and sway steps (fn_1_45E0 and fn_1_48F0) inlined. */
        switch (lbl_1_bss_7E) {
            case 1:
                M724_CameraQuake();
                break;
            case 2:
                fn_1_48F0();
                break;
        }
    }
}
