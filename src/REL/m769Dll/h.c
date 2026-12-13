#include "REL/nomath.h"
#include "REL/m769Dll.h"

void fn_1_10278(u16 bit, s32 x0, s32 x1, s32 y0, s32 y1);
void fn_1_10AFC(s32 on);
void fn_1_10B74(u16 bits);
void fn_1_10B94(u16 bits);
void fn_1_10BB8(float aspect);
float fn_1_10BC8(float w, float h);
void fn_1_10CCC(s32 gap);
void fn_1_10E3C(s32 *xs, s32 *ys, s32 nx, s32 ny);

u16 lbl_1_data_B58 = 0xFFFF;
s32 lbl_1_data_B5C = 2;
float lbl_1_data_B60 = 1.2f;
float lbl_1_data_B64[16] = { 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f };

extern u16 lbl_1_bss_B48;

static inline void M769CameraKill(u16 bit)
{
    u16 cur;
    s32 i;
    float fov;
    float near;
    float far;
    for (cur = 1, i = 0; i < 16; i++, cur <<= 1) {
        if (bit & cur) {
            Hu3DCameraPerspectiveGet(cur, &fov, &near, &far);
            if (fov > 0.0f) {
                lbl_1_data_B64[i] = fov;
            }
        }
    }
    Hu3DCameraViewportSet(bit, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(bit, 0, 0, 0, 0);
    Hu3DCameraKill(bit);
}

void fn_1_FDD8(u16 bit)
{
    u16 cur;
    s32 i;
    float fov;
    float near;
    float far;
    for (cur = 1, i = 0; i < 16; i++, cur <<= 1) {
        if (bit & cur) {
            Hu3DCameraPerspectiveGet(cur, &fov, &near, &far);
            if (fov > 0.0f) {
                lbl_1_data_B64[i] = fov;
            }
        }
    }
    Hu3DCameraViewportSet(bit, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(bit, 0, 0, 0, 0);
    Hu3DCameraKill(bit);
}

static inline void M769CameraAspectSet(u16 bit, float aspect)
{
    u16 cur;
    s32 i;
    float fov;
    float near;
    float far;
    for (cur = 1, i = 0; i < 16; i++, cur <<= 1) {
        if (bit & cur) {
            Hu3DCameraPerspectiveGet(cur, &fov, &near, &far);
            if (fov <= 0.0f) {
                fov = lbl_1_data_B64[i];
            }
            Hu3DCameraPerspectiveSet(cur, fov, near, far, aspect);
        }
    }
}

void fn_1_FEFC(u16 bit, float aspect)
{
    u16 cur;
    s32 i;
    float fov;
    float near;
    float far;
    for (cur = 1, i = 0; i < 16; i++, cur <<= 1) {
        if (bit & cur) {
            Hu3DCameraPerspectiveGet(cur, &fov, &near, &far);
            if (fov <= 0.0f) {
                fov = lbl_1_data_B64[i];
            }
            Hu3DCameraPerspectiveSet(cur, fov, near, far, aspect);
        }
    }
}

static inline float M769CameraFit(float b0, float b1, float *a0, float *a1)
{
    float sizeB;
    float sizeA;
    sizeB = b1 - b0;
    sizeA = *a1 - *a0;
    if (480.0f * sizeB > 640.0f * sizeA) {
        sizeA = (480.0f * sizeB) / 640.0f - sizeA;
        *a0 -= sizeA / 2;
        *a1 += sizeA / 2;
        return lbl_1_data_B60;
    }
    return fn_1_10BC8(sizeB, sizeA);
}

float fn_1_FFC8(float b0, float b1, float *a0, float *a1)
{
    float sizeB;
    float sizeA;
    sizeB = b1 - b0;
    sizeA = *a1 - *a0;
    if (480.0f * sizeB > 640.0f * sizeA) {
        sizeA = (480.0f * sizeB) / 640.0f - sizeA;
        *a0 -= sizeA / 2;
        *a1 += sizeA / 2;
        return lbl_1_data_B60;
    }
    return fn_1_10BC8(sizeB, sizeA);
}

#define M769_MAX(a, b) (((a) > (b)) ? (a) : (b))
#define M769_CLAMP(x, lo, hi) (((x) < (lo)) ? (lo) : (((x) > (hi)) ? (hi) : (x)))

static inline void M769CameraSafeArea(float *a0, float *a1, float size, float margin)
{
    float v0;
    float v1;
    float lo;
    float hi;
    float over0;
    float over1;
    float shift;
    v0 = *a0;
    v1 = *a1;
    lo = margin;
    hi = size - margin;
    over0 = (v0 < lo) ? lo - v0 : 0.0f;
    over1 = (v1 > hi) ? v1 - hi : 0.0f;
    shift = M769_MAX(over0, over1);
    v0 = M769_CLAMP(v0, lo, hi) - shift;
    v1 = shift + M769_CLAMP(v1, lo, hi);
    *a0 = v0;
    *a1 = v1;
}

void fn_1_100DC(float *a0, float *a1, float size, float margin)
{
    float v0;
    float v1;
    float lo;
    float hi;
    float over0;
    float over1;
    float shift;
    v0 = *a0;
    v1 = *a1;
    lo = margin;
    hi = size - margin;
    over0 = (v0 < lo) ? lo - v0 : 0.0f;
    over1 = (v1 > hi) ? v1 - hi : 0.0f;
    shift = M769_MAX(over0, over1);
    v0 = M769_CLAMP(v0, lo, hi) - shift;
    v1 = shift + M769_CLAMP(v1, lo, hi);
    *a0 = v0;
    *a1 = v1;
}

void fn_1_10278(u16 bit, s32 x0, s32 x1, s32 y0, s32 y1)
{
    float fy0;
    float fx0;
    float fx1;
    float fy1;
    float w;
    float h;
    float aspect;
    if (x1 <= x0 || y1 <= y0 || x1 <= 0 || y1 <= 0 || x0 >= 640 || y0 >= 480) {
        M769CameraKill(bit);
        return;
    }
    if (x0 < 0) {
        x0 = 0;
    }
    if (y0 < 0) {
        y0 = 0;
    }
    if (x1 > 640) {
        x1 = 640;
    }
    if (y1 > 480) {
        y1 = 480;
    }
    w = x1 - x0;
    h = y1 - y0;
    fx0 = x0;
    fx1 = x1;
    fy0 = y0;
    fy1 = y1;
    aspect = lbl_1_data_B60;
    if (lbl_1_data_B58 & bit) {
        M769CameraSafeArea(&fx0, &fx1, 640.0f, 17.777779f);
        M769CameraSafeArea(&fy0, &fy1, 480.0f, 40.0f);
    }
    if (lbl_1_bss_B48 & bit) {
        aspect = M769CameraFit(fx0, fx1, &fy0, &fy1);
    }
    Hu3DCameraViewportSet(bit, fx0, fy0, fx1 - fx0, fy1 - fy0, 0.0f, 1.0f);
    Hu3DCameraScissorSet(bit, x0, y0, w, h);
    M769CameraAspectSet(bit, aspect);
}

void fn_1_109FC(s32 mode)
{
    fn_1_10CCC(2);
    switch (mode) {
        case 0:
            fn_1_10AFC(1);
            fn_1_10BB8(2.057143f);
            fn_1_10B74(1);
            fn_1_10B94(2);
            break;
        case 1:
            fn_1_10AFC(1);
            fn_1_10BB8(0.6333333f);
            fn_1_10B74(1);
            fn_1_10B94(2);
            break;
        case 2:
            fn_1_10AFC(1);
            fn_1_10BB8(1.0857143f);
            fn_1_10B74(1);
            fn_1_10B94(14);
            break;
        case 3:
            fn_1_10AFC(0);
            fn_1_10BB8(0.3f);
            fn_1_10B74(1);
            fn_1_10B94(14);
            break;
    }
}

void fn_1_10AFC(s32 on)
{
    lbl_1_data_B58 = on ? 0xFFFF : 0;
}

void fn_1_10B38(s32 on)
{
    lbl_1_bss_B48 = on ? 0xFFFF : 0;
}

void fn_1_10B74(u16 bits)
{
    lbl_1_bss_B48 |= bits;
}

void fn_1_10B94(u16 bits)
{
    lbl_1_bss_B48 &= ~bits;
}

void fn_1_10BB8(float aspect)
{
    lbl_1_data_B60 = aspect;
}

float fn_1_10BC8(float w, float h)
{
    return (276480.0f * w) / (307200.0f * h);
}

static inline void M769CameraGridSet(s32 *xs, s32 *ys, s32 nx, s32 ny)
{
    u16 bit;
    s32 n;
    s32 i;
    s32 j;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    bit = 1;
    n = 0;
    for (j = 0; j < ny; j++) {
        for (i = 0; i < nx; i++) {
            x0 = xs[i * 2];
            x1 = xs[i * 2 + 1];
            y0 = ys[j * 2];
            y1 = ys[j * 2 + 1];
            fn_1_10278(bit, x0, x1, y0, y1);
            if (++n >= 16) {
                return;
            }
            bit <<= 1;
        }
    }
}

void fn_1_10BF0(s32 *xs, s32 *ys, s32 nx, s32 ny)
{
    u16 bit;
    s32 n;
    s32 i;
    s32 j;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    bit = 1;
    n = 0;
    for (j = 0; j < ny; j++) {
        for (i = 0; i < nx; i++) {
            x0 = xs[i * 2];
            x1 = xs[i * 2 + 1];
            y0 = ys[j * 2];
            y1 = ys[j * 2 + 1];
            fn_1_10278(bit, x0, x1, y0, y1);
            if (++n >= 16) {
                return;
            }
            bit <<= 1;
        }
    }
}

void fn_1_10CCC(s32 gap)
{
    lbl_1_data_B5C = gap;
}

s32 fn_1_10CDC(void)
{
    return lbl_1_data_B5C;
}

void fn_1_10CEC(s32 x)
{
    s32 y[1] = { 0 };
    fn_1_10E3C(&x, y, 1, 0);
}

void fn_1_10D30(s32 y)
{
    s32 x[1] = { 0 };
    fn_1_10E3C(x, &y, 0, 1);
}

void fn_1_10D74(s32 x, s32 y)
{
    fn_1_10E3C(&x, &y, 1, 1);
}

void fn_1_10DAC(s32 *xs, s32 nx)
{
    s32 y[1] = { 0 };
    fn_1_10E3C(xs, y, nx, 0);
}

void fn_1_10DF4(s32 *ys, s32 ny)
{
    s32 x[1] = { 0 };
    fn_1_10E3C(x, ys, 0, ny);
}

void fn_1_10E3C(s32 *xs, s32 *ys, s32 nx, s32 ny)
{
    s32 bufX[32];
    s32 bufY[32];
    s32 *px;
    s32 *py;
    s32 i;
    s32 half;
    s32 rest;
    half = lbl_1_data_B5C / 2;
    rest = lbl_1_data_B5C - half;
    px = bufX;
    py = bufY;
    *px++ = 0;
    for (i = 0; i < nx; i++) {
        *px++ = xs[i] - half;
        *px++ = xs[i] + rest;
    }
    *px = 640;
    *py++ = 0;
    for (i = 0; i < ny; i++) {
        *py++ = ys[i] - half;
        *py++ = ys[i] + rest;
    }
    *py = 480;
    M769CameraGridSet(bufX, bufY, nx + 1, ny + 1);
}
