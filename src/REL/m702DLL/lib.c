#include "REL/m702DLL.h"

/* ---- 3D sound (no RCS Id: the end of the game's own files) ---- */

M702_PANINFO lbl_1_data_408[16] = { { 48, 80, 1.2f } };
M702_VOLINFO lbl_1_data_4C8 = { 32, 110, 20000.0f, 100.0f };

static inline HU3D_CAMERA *M702_CameraGet(u16 mask)
{
    s32 i;
    HU3D_CAMERA *cam = Hu3DCamera;
    for (i = 0; i < 16; i++, cam++) {
        if (mask & (1 << i)) {
            return cam;
        }
    }
    return Hu3DCamera;
}

static inline M702_PANINFO *M702_PanInfoGet(u16 mask)
{
    s32 i;
    M702_PANINFO *info = lbl_1_data_408;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            return info;
        }
    }
    return lbl_1_data_408;
}

static inline s32 M702_VolumeCalc(float dist)
{
    M702_VOLINFO *vol = &lbl_1_data_4C8;
    float t;
    if (dist < vol->distNear) {
        dist = vol->distNear;
    }
    if (dist > vol->distFar) {
        dist = vol->distFar;
    }
    t = 1.0 - (dist - vol->distNear) / (vol->distFar - vol->distNear);
    t *= t;
    return vol->volMin + t * (vol->volMax - vol->volMin);
}

static inline void M702_PanSet(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    s32 i;
    M702_PANINFO *info = lbl_1_data_408;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            info->panMin = panMin;
            info->panMax = panMax;
            info->aspect = aspect;
        }
    }
}

static inline float M702_Project(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M702_PANINFO *info)
{
    Mtx lookAt;
    HuVecF local;
    float t;
    float z;

    C_MTXLookAt(lookAt, &cam->pos, &cam->up, &cam->target);
    PSMTXMultVec(lookAt, pos, &local);
    t = tan(0.017453292f * (cam->fov * 0.5f));
    z = local.z;
    t = t * fabs(z);
    out->x = local.x / (t * info->aspect);
    out->y = local.y / t;
    out->z = -local.z;
    PSVECSubtract(pos, &cam->pos, &local);
    return PSVECMag(&local);
}

static inline s16 M702_PanCalc(HuVecF *screen, M702_PANINFO *info)
{
    s32 mid = (info->panMax + info->panMin) / 2;
    s32 half = (info->panMax - info->panMin) / 2;
    s32 pan = mid + half * screen->x;
    if (pan < info->panMin) {
        pan = info->panMin;
    }
    else if (pan > info->panMax) {
        pan = info->panMax;
    }
    return pan;
}

static inline float M702_CameraDist(u16 mask, HuVecF *pos)
{
    HU3D_CAMERA *cam = M702_CameraGet(mask);
    HuVecF dir;
    PSVECSubtract(&cam->pos, pos, &dir);
    return PSVECMag(&dir);
}

/* Pan of a 3D position as seen from the first camera in mask. */
static inline s16 M702_PanGet(u16 mask, HuVecF *pos)
{
    M702_PANINFO *info = M702_PanInfoGet(mask);
    HU3D_CAMERA *cam = M702_CameraGet(mask);
    HuVecF screen;
    M702_Project(pos, &screen, cam, info);
    return M702_PanCalc(&screen, info);
}

HU3D_CAMERA *fn_1_AF0C(u16 mask)
{
    return M702_CameraGet(mask);
}

M702_PANINFO *fn_1_AF70(u16 mask)
{
    return M702_PanInfoGet(mask);
}

float fn_1_AFD4(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M702_PANINFO *info)
{
    return M702_Project(pos, out, cam, info);
}

s32 fn_1_B128(float dist)
{
    return M702_VolumeCalc(dist);
}

s16 fn_1_B21C(HuVecF *screen, M702_PANINFO *info)
{
    return M702_PanCalc(screen, info);
}

s32 fn_1_B30C(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_B334(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_B35C(s32 volMin, s32 volMax, float distNear, float distFar)
{
    M702_VOLINFO *vol = &lbl_1_data_4C8;
    vol->volMin = volMin;
    vol->volMax = volMax;
    vol->distNear = distNear;
    vol->distFar = distFar;
}

void fn_1_B388(void) { }

void fn_1_B38C(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    M702_PanSet(mask, panMin, panMax, aspect);
}

void fn_1_B3EC(s32 layout)
{
    switch (layout) {
        case 0:
            M702_PanSet(1, 48, 80, 1.2f);
            break;
        case 1:
            M702_PanSet(3, 48, 80, 2.4f);
            break;
        case 2:
            M702_PanSet(1, 48, 64, 0.6f);
            M702_PanSet(2, 64, 80, 0.6f);
            break;
        case 3:
            M702_PanSet(5, 48, 64, 1.2f);
            M702_PanSet(10, 64, 80, 1.2f);
            break;
        case 4:
            M702_PanSet(1, 48, 56, 0.3f);
            M702_PanSet(2, 56, 64, 0.3f);
            M702_PanSet(4, 64, 72, 0.3f);
            M702_PanSet(8, 72, 80, 0.3f);
            break;
    }
}

s32 fn_1_B814(u16 camMask, HuVecF *pos)
{
    return M702_VolumeCalc(M702_CameraDist(camMask, pos));
}

s16 fn_1_B998(u16 mask, HuVecF *pos)
{
    return M702_PanGet(mask, pos);
}

void fn_1_BC30(u16 mask, HuVecF *pos, s32 *vol, s32 *pan)
{
    M702_PANINFO *info = M702_PanInfoGet(mask);
    HU3D_CAMERA *cam = M702_CameraGet(mask);
    HuVecF screen;
    float dist = M702_Project(pos, &screen, cam, info);
    *vol = (s16)M702_VolumeCalc(dist);
    *pan = M702_PanCalc(&screen, info);
}

s32 fn_1_C010(u16 mask, s32 seId, HuVecF *pos)
{
    return HuAudFXPlayPan(seId, M702_PanGet(mask, pos));
}

void fn_1_C2D0(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    HuAudFXPlayDelayPan(seId, M702_PanGet(mask, pos), delay);
}

s32 fn_1_C598(u16 mask, s32 seId, HuVecF *pos)
{
    M702_PANINFO *info = M702_PanInfoGet(mask);
    HU3D_CAMERA *cam = M702_CameraGet(mask);
    HuVecF screen;
    float dist = M702_Project(pos, &screen, cam, info);
    s32 vol = M702_VolumeCalc(dist);
    return HuAudFXPlayVolPan(seId, vol, M702_PanCalc(&screen, info));
}

void fn_1_C990(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    M702_PANINFO *info = M702_PanInfoGet(mask);
    HU3D_CAMERA *cam = M702_CameraGet(mask);
    HuVecF screen;
    float dist = M702_Project(pos, &screen, cam, info);
    s32 vol = M702_VolumeCalc(dist);
    HuAudFXPlayDelayVolPan(seId, vol, M702_PanCalc(&screen, info), delay);
}

s16 fn_1_CD90(u16 mask, s32 seNo, HuVecF *pos)
{
    s16 pan = M702_PanGet(mask, pos);
    HuAudFXPanning(seNo, pan);
    return pan;
}

void fn_1_D060(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M702_PanGet(mask, pos));
}

BOOL fn_1_D320(u16 mask, s32 seNo, HuVecF *pos)
{
    return HuAudFXVolSet(seNo, M702_VolumeCalc(M702_CameraDist(mask, pos))) == 0;
}

void fn_1_D4C0(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoiceVolSet(charNo, M702_VolumeCalc(M702_CameraDist(mask, pos)));
}

void fn_1_D658(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M702_PanGet(mask, pos));
    CharModelVoiceVolSet(charNo, M702_VolumeCalc(M702_CameraDist(mask, pos)));
}
