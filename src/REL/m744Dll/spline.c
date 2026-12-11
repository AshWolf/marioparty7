#include "REL/m744Dll.h"

void fn_1_9F00(float *time, HuVecF *pos, HuVecF *param, s32 num)
{
    s32 i;
    float *delta;
    HuVecF *speed;
    HuVecF t;

    delta = HuMemDirectMallocNum(HEAP_HEAP, num * sizeof(float), HU_MEMNUM_OVL);
    speed = HuMemDirectMallocNum(HEAP_HEAP, num * sizeof(HuVecF), HU_MEMNUM_OVL);
    param[0].x = 0.0f;
    param[0].y = 0.0f;
    param[0].z = 0.0f;
    param[num - 1].x = 0.0f;
    param[num - 1].y = 0.0f;
    param[num - 1].z = 0.0f;
    for (i = 0; i < num - 1; i++) {
        delta[i] = time[i + 1] - time[i];
        speed[i + 1].x = (pos[i + 1].x - pos[i].x) / delta[i];
        speed[i + 1].y = (pos[i + 1].y - pos[i].y) / delta[i];
        speed[i + 1].z = (pos[i + 1].z - pos[i].z) / delta[i];
    }
    param[1].x = (speed[2].x - speed[1].x) - (delta[0] * param[0].x);
    param[1].y = (speed[2].y - speed[1].y) - (delta[0] * param[0].y);
    param[1].z = (speed[2].z - speed[1].z) - (delta[0] * param[0].z);
    speed[1].x = 2.0f * (time[2] - time[0]);
    speed[1].y = 2.0f * (time[2] - time[0]);
    speed[1].z = 2.0f * (time[2] - time[0]);
    for (i = 1; i < num - 2; i++) {
        t.x = delta[i] / speed[i].x;
        t.y = delta[i] / speed[i].y;
        t.z = delta[i] / speed[i].z;
        param[i + 1].x = (speed[i + 2].x - speed[i + 1].x) - (t.x * param[i].x);
        param[i + 1].y = (speed[i + 2].y - speed[i + 1].y) - (t.y * param[i].y);
        param[i + 1].z = (speed[i + 2].z - speed[i + 1].z) - (t.z * param[i].z);
        speed[i + 1].x = (2.0f * (time[i + 2] - time[i])) - (t.x * delta[i]);
        speed[i + 1].y = (2.0f * (time[i + 2] - time[i])) - (t.y * delta[i]);
        speed[i + 1].z = (2.0f * (time[i + 2] - time[i])) - (t.z * delta[i]);
    }
    param[num - 2].x -= delta[num - 2] * param[num - 1].x;
    param[num - 2].y -= delta[num - 2] * param[num - 1].y;
    param[num - 2].z -= delta[num - 2] * param[num - 1].z;
    for (i = num - 2; i > 0; i--) {
        param[i].x = (param[i].x - (delta[i] * param[i + 1].x)) / speed[i].x;
        param[i].y = (param[i].y - (delta[i] * param[i + 1].y)) / speed[i].y;
        param[i].z = (param[i].z - (delta[i] * param[i + 1].z)) / speed[i].z;
    }
    HuMemDirectFree(speed);
    HuMemDirectFree(delta);
}

HuVecF fn_1_A52C(float t, float *time, HuVecF *pos, HuVecF *param, s32 num)
{
    HuVecF out;
    s32 i;
    s32 max;
    s32 idx;
    float dt;
    float frac;

    for (i = 0, max = num - 1; i < max;) {
        idx = (i + max) / 2;
        if (time[idx] < t) {
            i = idx + 1;
        }
        else {
            max = idx;
        }
    }
    if (i > 0) {
        i--;
    }
    dt = time[i + 1] - time[i];
    frac = t - time[i];
    out.x = pos[i].x + (frac * ((frac * ((3.0f * param[i].x) + ((frac * (param[i + 1].x - param[i].x)) / dt))) + (((pos[i + 1].x - pos[i].x) / dt) - (dt * ((2.0f * param[i].x) + param[i + 1].x)))));
    out.y = pos[i].y + (frac * ((frac * ((3.0f * param[i].y) + ((frac * (param[i + 1].y - param[i].y)) / dt))) + (((pos[i + 1].y - pos[i].y) / dt) - (dt * ((2.0f * param[i].y) + param[i + 1].y)))));
    out.z = pos[i].z + (frac * ((frac * ((3.0f * param[i].z) + ((frac * (param[i + 1].z - param[i].z)) / dt))) + (((pos[i + 1].z - pos[i].z) / dt) - (dt * ((2.0f * param[i].z) + param[i + 1].z)))));
    return out;
}

HuVecF fn_1_A824(float t, HuVecF *a, HuVecF *b)
{
    HuVecF out;

    out.x = a->x + t * (b->x - a->x);
    out.y = a->y + t * (b->y - a->y);
    out.z = a->z + t * (b->z - a->z);
    return out;
}

float fn_1_A89C(s32 a, s32 b)
{
    return (float)a / (float)b;
}

float fn_1_A8F4(s32 a, s32 b)
{
    return 1.0 - cos(M_PI * (0.5f * a) / b);
}

float fn_1_A9A4(s32 a, s32 b)
{
    return sin(M_PI * (0.5f * a) / b);
}

float fn_1_AA44(s32 a, s32 b)
{
    return 1.0 - 0.5 * (1.0 + cos(M_PI * a / b));
}

HuVecF fn_1_AB04(float t, HuVecF *a, HuVecF *b, float tMid, float yMid)
{
    HuVecF time = { 0.0f, 0.5f, 1.0f };
    HuVecF y;
    HuVecF out;

    time.y = tMid;
    y.x = a->y;
    y.y = yMid;
    y.z = b->y;
    out.x = a->x + t * (b->x - a->x);
    out.z = a->z + t * (b->z - a->z);
    out.y = y.z * ((t - time.x) / (time.z - time.x)) * ((t - time.y) / (time.z - time.y))
        + (y.x * ((t - time.y) / (time.x - time.y)) * ((t - time.z) / (time.x - time.z))
            + y.y * ((t - time.x) / (time.y - time.x)) * ((t - time.z) / (time.y - time.z)));
    return out;
}
