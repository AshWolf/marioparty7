#include "REL/m724dll.h"

float lbl_1_data_158[2] = { 980.665f, 0.0f };
float lbl_1_bss_30[2];

/* Math and sound helpers shared by the m724 classes. */

float fn_1_1980(float start, float end, s32 time, s32 maxTime)
{
    return start + (time * (end - start)) / maxTime;
}

float fn_1_19E4(float start, float end, s32 time, s32 maxTime)
{
    return start + ((end - start) * (((time + 1) * time) >> 1)) / (((maxTime + 1) * maxTime) >> 1);
}

float fn_1_1A60(float start, float end, s32 time, s32 maxTime)
{
    return start + ((end - start) * ((time * ((maxTime * 2 - time) + 1)) >> 1)) / (((maxTime + 1) * maxTime) >> 1);
}

float fn_1_1AE4(float start, float mid, float end, float t)
{
    return end * (t * t) + (start * ((1.0f - t) * (1.0f - t)) + mid * ((2.0f * (1.0f - t)) * t));
}

float fn_1_1B48(float pos, float *speed)
{
    float old = *speed;

    *speed = *speed - lbl_1_bss_30[0];
    old = 0.5f * (old + *speed);
    return pos + old;
}

static inline float M724_Lerp(float start, float end, s32 time, s32 maxTime)
{
    return start + (time * (end - start)) / maxTime;
}

HuVecF fn_1_1B9C(HuVecF start, HuVecF end, s32 time, s32 maxTime)
{
    HuVecF out;

    out.x = M724_Lerp(start.x, end.x, time, maxTime);
    out.y = M724_Lerp(start.y, end.y, time, maxTime);
    out.z = M724_Lerp(start.z, end.z, time, maxTime);
    return out;
}

static inline float M724_LerpIn(float start, float end, s32 time, s32 maxTime)
{
    return start + ((end - start) * (((time + 1) * time) >> 1)) / (((maxTime + 1) * maxTime) >> 1);
}

HuVecF fn_1_1DB8(HuVecF start, HuVecF end, s32 time, s32 maxTime)
{
    HuVecF out;

    out.x = M724_LerpIn(start.x, end.x, time, maxTime);
    out.y = M724_LerpIn(start.y, end.y, time, maxTime);
    out.z = M724_LerpIn(start.z, end.z, time, maxTime);
    return out;
}

static inline float M724_LerpOut(float start, float end, s32 time, s32 maxTime)
{
    return start + ((end - start) * ((time * ((maxTime * 2 - time) + 1)) >> 1)) / (((maxTime + 1) * maxTime) >> 1);
}

HuVecF fn_1_201C(HuVecF start, HuVecF end, s32 time, s32 maxTime)
{
    HuVecF out;

    out.x = M724_LerpOut(start.x, end.x, time, maxTime);
    out.y = M724_LerpOut(start.y, end.y, time, maxTime);
    out.z = M724_LerpOut(start.z, end.z, time, maxTime);
    return out;
}

static inline float M724_Bezier(float start, float mid, float end, float t)
{
    return end * (t * t) + (start * ((1.0f - t) * (1.0f - t)) + mid * ((2.0f * (1.0f - t)) * t));
}

HuVecF fn_1_2298(HuVecF start, HuVecF mid, HuVecF end, float t)
{
    HuVecF out;

    out.x = M724_Bezier(start.x, mid.x, end.x, t);
    out.y = M724_Bezier(start.y, mid.y, end.y, t);
    out.z = M724_Bezier(start.z, mid.z, end.z, t);
    return out;
}

void fn_1_250C(HuVecF *in, HuVecF *out)
{
    float len = sqrtf(in->x * in->x + in->z * in->z);
    float scale;

    if (0.0f == len) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
    }
    else {
        scale = 1.0f / len;
        out->x = in->x * scale;
        out->y = 0.0f;
        out->z = in->z * scale;
    }
}

void fn_1_26BC(float *angle)
{
    do {
        if (*angle < 0.0f) {
            *angle += 360.0f;
        }
        else if (*angle >= 360.0f) {
            *angle -= 360.0f;
        }
    } while (*angle < 0.0f || *angle >= 360.0f);
}

void fn_1_275C(HuVecF *angle)
{
    do {
        if (angle->x < 0.0f) {
            angle->x += 360.0f;
        }
        else if (angle->x >= 360.0f) {
            angle->x -= 360.0f;
        }
    } while (angle->x < 0.0f || angle->x >= 360.0f);
    do {
        if (angle->y < 0.0f) {
            angle->y += 360.0f;
        }
        else if (angle->y >= 360.0f) {
            angle->y -= 360.0f;
        }
    } while (angle->y < 0.0f || angle->y >= 360.0f);
    do {
        if (angle->z < 0.0f) {
            angle->z += 360.0f;
        }
        else if (angle->z >= 360.0f) {
            angle->z -= 360.0f;
        }
    } while (angle->z < 0.0f || angle->z >= 360.0f);
}

float fn_1_2934(float x, float z)
{
    return sqrtf(x * x + z * z);
}

static inline float M724_Len2D(float x, float z)
{
    return sqrtf(x * x + z * z);
}

void fn_1_2A68(float *x, float *z, float max)
{
    float fx;
    float fz;
    float len;

    fz = *z;
    fx = *x;
    len = M724_Len2D(fx, fz);

    if (len > max) {
        *x = max * (*x / len);
        *z = max * (*z / len);
    }
}

void fn_1_2C10(s32 *x, s32 *z, float max)
{
    float fx;
    float fz;
    float len;

    fz = *z;
    fx = *x;
    len = M724_Len2D(fx, fz);

    if (len > max) {
        *x = max * (*x / len);
        *z = max * (*z / len);
    }
}

void fn_1_2E60(float *x, float *z, float max, float speed)
{
    float fx;
    float fz;
    float len;
    float clamp;

    fz = *z;
    fx = *x;
    len = M724_Len2D(fx, fz);
    clamp = len;
    if (0.0f != clamp) {
        if (clamp > max) {
            clamp = max;
        }
        speed *= clamp / max;
        *x = speed * (*x / len);
        *z = speed * (*z / len);
    }
}

/* Moves pos sideways to where it shows on screen for the camera (cameraBit). */
/* Plays a sound panned by where pos sits left or right of the camera, and louder the lower it
   shows on screen (from volMin at the top to volMax at the bottom). */
void fn_1_303C(s32 seNo, HuVecF pos, float zMin, float zMax, float volMin, float volMax, float panMin, float panMax, s32 cameraBit)
{
    Mtx mtx;
    HuVecF camPos;
    HuVecF camUp;
    HuVecF camTarget;
    HuVecF dir;
    HuVecF side;
    float pan;
    float vol = volMax - volMin;
    float zRange = zMax - zMin;
    float scale;
    float len;

    Hu3DCameraPosGet(cameraBit, &camPos, &camUp, &camTarget);
    camTarget.y = camPos.y;
    PSVECSubtract(&pos, &camPos, &dir);
    dir.y = 0.0f;
    len = sqrtf(dir.x * dir.x + dir.z * dir.z);
    if (0.0f == len) {
        side.x = 0.0f;
        side.y = 0.0f;
        side.z = 0.0f;
    }
    else {
        scale = 1.0f / len;
        side.x = dir.x * scale;
        side.y = 0.0f;
        side.z = dir.z * scale;
    }
    C_MTXLookAt(mtx, &camPos, &camUp, &camTarget);
    PSMTXMultVecSR(mtx, &side, &side);
    pan = (127.0f * (1.0f + side.x)) / 2.0f;
    if (pan < panMin) {
        pan = panMin;
    }
    else if (pan > panMax) {
        pan = panMax;
    }
    PSMTXMultVecSR(mtx, &dir, &side);
    if (side.z < zMin) {
        side.z = zMin;
    }
    else if (side.z > zMax) {
        side.z = zMax;
    }
    vol = volMin + vol * ((side.z - zMin) / zRange);
    HuAudFXPlayVolPan(seNo, vol, pan);
}

/* Plays a sound at a set volume, panned like fn_1_303C. */
void fn_1_33C4(s32 seNo, HuVecF pos, s32 vol, float panMin, float panMax, s32 cameraBit)
{
    Mtx mtx;
    HuVecF camPos;
    HuVecF camUp;
    HuVecF camTarget;
    HuVecF dir;
    HuVecF side;
    float pan;
    float scale;
    float len;

    Hu3DCameraPosGet(cameraBit, &camPos, &camUp, &camTarget);
    camTarget.y = camPos.y;
    PSVECSubtract(&pos, &camPos, &dir);
    dir.y = 0.0f;
    len = sqrtf(dir.x * dir.x + dir.z * dir.z);
    if (0.0f == len) {
        side.x = 0.0f;
        side.y = 0.0f;
        side.z = 0.0f;
    }
    else {
        scale = 1.0f / len;
        side.x = dir.x * scale;
        side.y = 0.0f;
        side.z = dir.z * scale;
    }
    C_MTXLookAt(mtx, &camPos, &camUp, &camTarget);
    PSMTXMultVecSR(mtx, &side, &side);
    pan = (127.0f * (1.0f + side.x)) / 2.0f;
    if (pan < panMin) {
        pan = panMin;
    }
    else if (pan > panMax) {
        pan = panMax;
    }
    HuAudFXPlayVolPan(seNo, vol, pan);
}

/* Re-pans and re-sets the volume of a playing sound the same way as fn_1_303C. */
void fn_1_3698(s32 seNo, HuVecF pos, float zMin, float zMax, float volMin, float volMax, float panMin, float panMax, s32 cameraBit)
{
    Mtx mtx;
    HuVecF camPos;
    HuVecF camUp;
    HuVecF camTarget;
    HuVecF dir;
    HuVecF side;
    float pan;
    float vol = volMax - volMin;
    float zRange = zMax - zMin;
    float scale;
    float len;

    Hu3DCameraPosGet(cameraBit, &camPos, &camUp, &camTarget);
    camTarget.y = camPos.y;
    PSVECSubtract(&pos, &camPos, &dir);
    dir.y = 0.0f;
    len = sqrtf(dir.x * dir.x + dir.z * dir.z);
    if (0.0f == len) {
        side.x = 0.0f;
        side.y = 0.0f;
        side.z = 0.0f;
    }
    else {
        scale = 1.0f / len;
        side.x = dir.x * scale;
        side.y = 0.0f;
        side.z = dir.z * scale;
    }
    C_MTXLookAt(mtx, &camPos, &camUp, &camTarget);
    PSMTXMultVecSR(mtx, &side, &side);
    pan = (127.0f * (1.0f + side.x)) / 2.0f;
    if (pan < panMin) {
        pan = panMin;
    }
    else if (pan > panMax) {
        pan = panMax;
    }
    PSMTXMultVecSR(mtx, &dir, &side);
    if (side.z < zMin) {
        side.z = zMin;
    }
    else if (side.z > zMax) {
        side.z = zMax;
    }
    vol = volMin + vol * ((side.z - zMin) / zRange);
    HuAudFXPanning(seNo, pan);
    HuAudFXVolSet(seNo, vol);
}

/* Returns how far pos lies in front of the camera (cameraBit), on the ground plane. */
float fn_1_3A30(HuVecF pos, s32 cameraBit)
{
    Mtx mtx;
    HuVecF camPos;
    HuVecF camUp;
    HuVecF camTarget;
    HuVecF dir;
    HuVecF side;
    float scale;
    float len;

    Hu3DCameraPosGet(cameraBit, &camPos, &camUp, &camTarget);
    camTarget.y = camPos.y;
    PSVECSubtract(&pos, &camPos, &dir);
    dir.y = 0.0f;
    len = sqrtf(dir.x * dir.x + dir.z * dir.z);
    if (0.0f == len) {
        side.x = 0.0f;
        side.y = 0.0f;
        side.z = 0.0f;
    }
    else {
        scale = 1.0f / len;
        side.x = dir.x * scale;
        side.y = 0.0f;
        side.z = dir.z * scale;
    }
    C_MTXLookAt(mtx, &camPos, &camUp, &camTarget);
    PSMTXMultVecSR(mtx, &dir, &side);
    return side.z;
}

/* operator new */
void *fn_1_3C5C(u32 size)
{
    return HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
}

/* operator new[] */
void *fn_1_3C8C(u32 size)
{
    return HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
}

/* operator delete */
void fn_1_3CBC(void *p)
{
    HuMemDirectFree(p);
}

/* operator delete[] */
void fn_1_3CE4(void *p)
{
    HuMemDirectFree(p);
}

/* Static initializer: gravity per frame squared. */
void fn_1_3D0C(void)
{
    lbl_1_bss_30[0] = (1.0f / 60.0f) * ((1.0f / 60.0f) * lbl_1_data_158[0]);
}

__declspec(section ".ctors") static void (*const lbl_1_ctors_0)(void) = fn_1_3D0C;
