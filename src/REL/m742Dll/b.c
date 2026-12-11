#include "REL/nomath.h"
#include "string.h"
#include "dolphin.h"
#include "game/object.h"
#include "game/hu3d.h"
#include "game/data.h"
#include "game/memory.h"
#include "REL/camlib.h"
#include "game/audio.h"
#include "game/hsfex.h"
#include "game/gamework.h"
#include "game/charman.h"

double tan(double x);

void fn_1_2770(OMOBJMAN *objman);
void fn_1_2838(OMOBJMAN *objman, HuVecF *pos, HuVecF *target, GXColor *color);
void fn_1_2998(void);
void fn_1_2F20(OMOBJMAN *objman, u32 camBit, float fov, float near, float far, float dist, CAMLIB_CAMVIEW *view);
void fn_1_3C24(CAMLIB_CAMHOOK hook);
void fn_1_4070(u32 camBit, void *data);
s32 fn_1_45C8(u32 camBit);
void fn_1_4BC4(OMOBJMAN *objman, void *param);
float fn_1_6468(float a, float b, float t);
void fn_1_693C(HuVecF *a, HuVecF *b, float t, HuVecF *out);

typedef struct CamLibLightWork_s {
    s16 lightId; /* 0x00 */
    void (*hook)(OMOBJ *obj); /* 0x04 */
    HuVecF pos; /* 0x08 */
    HuVecF target; /* 0x14 */
    HuVecF dir; /* 0x20 */
    GXColor color; /* 0x2C */
} CAMLIB_LIGHTWORK;

typedef struct CamLibFogParam_s {
    s32 layerNo; /* 0x00 */
    s32 camBit; /* 0x04 */
    s32 type; /* 0x08 */
    float start; /* 0x0C */
    float end; /* 0x10 */
    GXColor color; /* 0x14 */
} CAMLIB_FOGPARAM;

typedef struct CamLibFogWork_s {
    CAMLIB_FOGPARAM *param; /* 0x00 */
    void (*hook)(OMOBJ *obj); /* 0x04 */
    float rate; /* 0x08 */
} CAMLIB_FOGWORK;

typedef struct CamLibCamFit_s {
    HuVecF dir; /* 0x00 */
    HuVecF up; /* 0x0C */
    float fov; /* 0x18 */
    s32 w; /* 0x1C */
    s32 h; /* 0x20 */
    s32 marginX; /* 0x24 */
    s32 marginY; /* 0x28 */
} CAMLIB_CAMFIT;

typedef struct CamLibCamFitPt_s {
    u32 bit; /* 0x00 */
    HuVecF pos; /* 0x04 */
    float radius; /* 0x10 */
} CAMLIB_CAMFITPT;

typedef struct CamLibSoundParam_s {
    u32 bit; /* 0x00 */
    s32 panMin; /* 0x04 */
    s32 panMax; /* 0x08 */
    s32 volMin; /* 0x0C */
    s32 volMid; /* 0x10 */
    s32 volMax; /* 0x14 */
    float distFar; /* 0x18 */
    float distMid; /* 0x1C */
    float distNear; /* 0x20 */
} CAMLIB_SOUNDPARAM;

typedef struct CamLibSoundSe_s {
    s32 id; /* 0x00 */
    s32 seNo; /* 0x04 */
    u32 camBit; /* 0x08 */
    s32 panOn; /* 0x0C */
    s32 volOn; /* 0x10 */
    HuVecF *pos; /* 0x14 */
} CAMLIB_SOUNDSE;

typedef struct CamLibSoundWork_s {
    CAMLIB_SOUNDPARAM *param; /* 0x00 */
    void (*hook)(OMOBJ *obj); /* 0x04 */
    CAMLIB_SOUNDSE se[64]; /* 0x08 */
} CAMLIB_SOUNDWORK;

extern OMOBJ *lbl_1_bss_638;
extern OMOBJ *lbl_1_bss_634;
extern OMOBJ *lbl_1_bss_630;
extern OMOBJ *lbl_1_bss_62C;
extern OMOBJ *lbl_1_bss_628;
extern s32 lbl_1_bss_4E8[80];
extern s32 lbl_1_bss_3A8[80];

HuVecF lbl_1_data_158 = { 0.0f, -1.0f, 0.0f };
GXColor lbl_1_data_164 = { 0x00, 0x00, 0x00, 0x00 };

void fn_1_2834(OMOBJ *obj);
void fn_1_2940(OMOBJ *obj);
void fn_1_2D54(OMOBJ *obj);
void fn_1_2DAC(s16 layerNo);
void fn_1_328C(OMOBJ *obj);
void fn_1_34A0(OMOBJ *obj, s32 bit, s32 camNo);
void fn_1_3598(OMOBJ *obj, s32 bit, s32 camNo);
void fn_1_397C(u32 camBit, HuVecF *dir, HuVecF *target, float near, float dist);
void fn_1_3E88(u32 camBit, float x, float y, float w, float h);
void fn_1_3F08(u32 camBit, float x, float y, float w, float h);
void fn_1_3FB8(HuVecF *dir);
void fn_1_6174(void);
void fn_1_4C60(OMOBJ *obj);
void fn_1_4CC8(OMOBJ *obj);
void fn_1_4D20(OMOBJ *obj);
s32 fn_1_4FA4(u32 camBit, HuVecF *pos);
s32 fn_1_51C4(u32 camBit, HuVecF *pos);
void fn_1_60FC(u32 camBit, s32 seNo, s32 seId, HuVecF *pos, s32 panOn, s32 volOn);

static inline HuVecF *CamLibLightDirGet(void)
{
    CAMLIB_LIGHTWORK *work = lbl_1_bss_634->data;
    return &work->dir;
}

void fn_1_2770(OMOBJMAN *objman)
{
    OMOBJ *obj;
    void *work;
    obj = omAddObjEx(objman, 22, 0, 0, -1, fn_1_2834);
    lbl_1_bss_638 = obj;
    lbl_1_bss_634 = lbl_1_bss_630 = lbl_1_bss_62C = lbl_1_bss_628 = NULL;
    work = HuMemDirectMallocNum(HEAP_HEAP, 4, HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, 4);
    fn_1_6174();
}

void fn_1_2830(void) { }

void fn_1_2834(OMOBJ *obj) { }

void fn_1_2838(OMOBJMAN *objman, HuVecF *pos, HuVecF *target, GXColor *color)
{
    OMOBJ *obj;
    CAMLIB_LIGHTWORK *work;
    obj = omAddObjEx(objman, 24, 0, 0, -1, fn_1_2940);
    lbl_1_bss_634 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(CAMLIB_LIGHTWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(CAMLIB_LIGHTWORK));
    work->pos = *pos;
    work->target = *target;
    work->color = *color;
    work->lightId = -1;
    VECSubtract(&work->target, &work->pos, &work->dir);
    VECNormalize(&work->dir, &work->dir);
}

void fn_1_2940(OMOBJ *obj)
{
    CAMLIB_LIGHTWORK *work = lbl_1_bss_634->data;
    if (work->hook != NULL) {
        work->hook(obj);
    }
}

void fn_1_2998(void)
{
    CAMLIB_LIGHTWORK *work = lbl_1_bss_634->data;
    work->lightId = Hu3DGLightCreateV(&work->pos, &work->dir, &work->color);
    Hu3DGLightInfinitytSet(work->lightId);
    Hu3DGLightStaticSet(work->lightId, TRUE);
    fn_1_3FB8(&work->dir);
}

void fn_1_29FC(s32 mdlId, char *name)
{
    CAMLIB_LIGHTWORK *work = lbl_1_bss_634->data;
    void *light = &Hu3DGlobalLight;
    Hu3DModelLightInfoSet(mdlId, 1);
    if (name != NULL) {
        work->lightId = Hu3DModelLightIdGet(mdlId, name);
    }
    else {
        work->lightId = 0;
    }
    if (work->lightId >= 0) {
        Hu3DGLightParamGet(work->lightId, &work->pos, &work->dir, &work->color);
        fn_1_3FB8(&work->dir);
    }
}

void fn_1_2AB0(void (*hook)(OMOBJ *obj))
{
    CAMLIB_LIGHTWORK *work = lbl_1_bss_634->data;
    work->hook = hook;
}

void fn_1_2AD8(HuVecF *pos)
{
    CAMLIB_LIGHTWORK *work = lbl_1_bss_634->data;
    work->pos = *pos;
    Hu3DGLightPosSetV(work->lightId, &work->pos, &work->dir);
}

void fn_1_2B40(HuVecF *dir)
{
    CAMLIB_LIGHTWORK *work = lbl_1_bss_634->data;
    work->dir = *dir;
    Hu3DGLightPosSetV(work->lightId, &work->pos, &work->dir);
}

HuVecF *fn_1_2BA8(void)
{
    CAMLIB_LIGHTWORK *work = lbl_1_bss_634->data;
    return &work->dir;
}

void fn_1_2BD0(s32 r, s32 g, s32 b, s32 a)
{
    CAMLIB_LIGHTWORK *work = lbl_1_bss_634->data;
    work->color.r = r;
    work->color.g = g;
    work->color.b = b;
    work->color.a = a;
    Hu3DGLightColorSet(work->lightId, r, g, b, a);
}

void fn_1_2C54(OMOBJMAN *objman, CAMLIB_FOGPARAM *param)
{
    s32 i;
    CAMLIB_FOGWORK *work;
    OMOBJ *obj;
    obj = omAddObjEx(objman, 26, 0, 0, -1, fn_1_2D54);
    lbl_1_bss_630 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(CAMLIB_FOGWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(CAMLIB_FOGWORK));
    work->param = param;
    work->rate = 1.0f;
    for (i = 0; param->layerNo != -1; i++, param++) {
        if (i == 0) {
            Hu3DFogSet(param->start, param->end, param->color.r, param->color.g, param->color.b);
        }
        Hu3DLayerHookSet(param->layerNo, fn_1_2DAC);
    }
}

void fn_1_2D54(OMOBJ *obj)
{
    CAMLIB_FOGWORK *work = lbl_1_bss_630->data;
    if (work->hook != NULL) {
        work->hook(obj);
    }
}

void fn_1_2DAC(s16 layerNo)
{
    CAMLIB_FOGWORK *work;
    CAMLIB_FOGPARAM *param;
    float end;
    float fov;
    float near;
    float far;
    work = lbl_1_bss_630->data;
    for (param = work->param; param->layerNo != -1; param++) {
        if (param->layerNo == layerNo) {
            Hu3DCameraPerspectiveGet(param->camBit, &fov, &near, &far);
            end = param->start + (work->rate * (param->end - param->start));
            GXSetFog(param->type, param->start, end, near, far, param->color);
            break;
        }
    }
}

void fn_1_2EA0(void (*hook)(OMOBJ *obj))
{
    CAMLIB_FOGWORK *work;
    if (lbl_1_bss_630 != NULL) {
        work = lbl_1_bss_630->data;
        work->hook = hook;
    }
}

void fn_1_2EE0(float rate)
{
    CAMLIB_FOGWORK *work;
    if (lbl_1_bss_630 != NULL) {
        work = lbl_1_bss_630->data;
        work->rate = rate;
    }
}

void fn_1_2F20(OMOBJMAN *objman, u32 camBit, float fov, float near, float far, float dist, CAMLIB_CAMVIEW *view)
{
    CAMLIB_CAM *cam;
    CAMLIB_CAMWORK *work;
    OMOBJ *obj;
    s32 i;
    u32 bit;
    s32 num;
    num = 0;
    obj = omAddObjEx(objman, 28, 0, 0, -1, fn_1_328C);
    lbl_1_bss_62C = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(CAMLIB_CAMWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(CAMLIB_CAMWORK));
    work->camBit = camBit;
    work->shadowDist = dist;
    work->shadowFov = 10.0f;
    work->shadowCol = lbl_1_data_164;
    if (lbl_1_bss_634 == NULL) {
        work->lightDir = lbl_1_data_158;
    }
    else {
        work->lightDir = *CamLibLightDirGet();
    }
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (camBit & bit) {
            num = i + 1;
            cam = &work->cam[i];
            cam->view = *view;
            cam->view2 = *view;
            cam->pos = view->pos;
            cam->pos.z = cam->pos.z - 1000.0;
            cam->up.x = cam->up.z = 0.0f;
            cam->up.y = 1.0f;
            cam->target = view->pos;
            cam->fov = fov;
            cam->near = near;
            cam->far = far;
            cam->aspect = 1.2f;
            cam->vpX = cam->scX = 0.0f;
            cam->vpY = cam->scY = 0.0f;
            cam->vpW = cam->scW = 640.0f;
            cam->vpH = cam->scH = 480.0f;
        }
    }
    Hu3DCameraCreate(camBit);
    Hu3DCameraPerspectiveSet(camBit, fov, near, far, 1.2f);
    omCameraViewSetMulti(camBit, (OM_CAMERA_VIEW *)view);
    obj = omAddObjEx(objman, 29, 0, 0, -1, omOutViewMulti);
    obj->work[0] = num;
    omOutViewMulti(obj);
}

void fn_1_328C(OMOBJ *obj)
{
    CAMLIB_CAM *cam;
    CAMLIB_CAMWORK *work;
    s32 i;
    u32 bit;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (work->camBit & bit) {
            cam = &work->cam[i];
            Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
            Hu3DCameraPerspectiveGet(bit, &cam->fov, &cam->near, &cam->far);
            if (work->shadowDist > 0.0) {
                fn_1_397C(work->camBit, &work->lightDir, &cam->target, work->shadowFov, work->shadowDist);
                Hu3DShadowColSet(work->shadowCol.r, work->shadowCol.g, work->shadowCol.b);
            }
            if (work->cam[i].animOn) {
                fn_1_34A0(obj, bit, i);
            }
            if (work->hook != NULL) {
                work->hook(obj, bit, i);
            }
            CenterM[i] = cam->view.pos;
            CRotM[i] = cam->view.rot;
            CZoomM[i] = cam->view.zoom;
            Hu3DCameraPerspectiveSet(bit, cam->fov, cam->near, cam->far, cam->aspect);
            Hu3DCameraViewportSet(bit, cam->vpX, cam->vpY, cam->vpW, cam->vpH, 0.0f, 1.0f);
            Hu3DCameraScissorSet(bit, cam->scX, cam->scY, cam->scW, cam->scH);
        }
    }
}

void fn_1_34A0(OMOBJ *obj, s32 bit, s32 camNo)
{
    CAMLIB_CAM *cam;
    CAMLIB_CAMWORK *work;
    work = obj->data;
    cam = &work->cam[camNo];
    fn_1_3598(obj, bit, camNo);
    if (Hu3DMotionEndCheck(cam->mdlId)) {
        Hu3DModelKill(cam->mdlId);
        cam->view2.pos = CenterM[camNo];
        cam->view2.rot = CRotM[camNo];
        cam->view2.zoom = CZoomM[camNo];
        cam->animOn = 0;
    }
}

inline void fn_1_3598(OMOBJ *obj, s32 bit, s32 camNo)
{
    CAMLIB_CAM *cam;
    CAMLIB_CAMWORK *work;
    HuVecF dir;
    work = obj->data;
    cam = &work->cam[camNo];
    CenterM[camNo] = cam->target;
    dir.x = cam->pos.x - cam->target.x;
    dir.y = cam->pos.y - cam->target.y;
    dir.z = cam->pos.z - cam->target.z;
    CRotM[camNo].x = 180.0 * (atan2(-dir.y, sqrtf((dir.x * dir.x) + (dir.z * dir.z))) / M_PI);
    CRotM[camNo].y = 180.0 * (atan2(dir.x, dir.z) / M_PI);
    CRotM[camNo].z = 0.0f;
    CZoomM[camNo] = sqrtf((dir.z * dir.z) + ((dir.x * dir.x) + (dir.y * dir.y)));
    cam->view.pos = CenterM[camNo];
    cam->view.rot = CRotM[camNo];
    cam->view.zoom = CZoomM[camNo];
}

static inline float CamLibTanf(float x)
{
    return tan(x);
}

void fn_1_397C(u32 camBit, HuVecF *dir, HuVecF *target, float fov, float dist)
{
    static const HuVecF upTbl[2] = { { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f } };
    const HuVecF *up;
    float rad;
    float len;
    HuVecF pos;
    HuVecF dirN;
    up = upTbl;
    rad = (M_PI * (fov / 2.0f)) / 180.0;
    len = dist / CamLibTanf(rad);
    VECNormalize(dir, &dirN);
    VECScale(&dirN, &pos, len);
    VECSubtract(target, &pos, &pos);
    if (fabs(dirN.y) > 0.5) {
        up++;
    }
    Hu3DShadowMultiCreate(fov, len - dist, len + dist, camBit);
    Hu3DShadowMultiPosSet(&pos, (HuVecF *)up, target, camBit);
    Hu3DShadowMultiSizeSet(480, camBit);
    Hu3DShadowMultiTPLvlSet(0.4f, camBit);
}

s32 fn_1_3B28(u32 bit)
{
    s32 i;
    for (i = 0; i < 16; i++, bit >>= 1) {
        if (bit & 1) {
            return i;
        }
    }
    return 0;
}

static inline s32 fn_1_3B28_i(u32 bit)
{
    s32 i;
    for (i = 0; i < 16; i++, bit >>= 1) {
        if (bit & 1) {
            return i;
        }
    }
    return 0;
}

u32 fn_1_3B6C(void)
{
    CAMLIB_CAMWORK *work = lbl_1_bss_62C->data;
    return work->camBit;
}

CAMLIB_CAM *fn_1_3B94(u32 camBit)
{
    OMOBJ *obj = lbl_1_bss_62C;
    CAMLIB_CAM *cam = NULL;
    CAMLIB_CAMWORK *work;
    if (obj != NULL) {
        work = obj->data;
        cam = &work->cam[fn_1_3B28_i(camBit)];
    }
    return cam;
}

void fn_1_3C24(CAMLIB_CAMHOOK hook)
{
    CAMLIB_CAMWORK *work = lbl_1_bss_62C->data;
    work->hook = hook;
}

void fn_1_3C4C(u32 camBit, float aspect)
{
    OMOBJ *obj;
    CAMLIB_CAMWORK *work;
    s32 i;
    u32 bit;
    CAMLIB_CAM *cam;
    obj = lbl_1_bss_62C;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (camBit & bit) {
            cam = &work->cam[i];
            cam->aspect = aspect;
        }
    }
}

void fn_1_3CC0(u32 camBit, float x, float y, float w, float h)
{
    float addW;
    float addH;
    float ofsX;
    float ofsY;
    ofsX = 0.0f;
    ofsY = 0.0f;
    addW = 32.0 * (1.0 - (w / 640.0f));
    addH = 80.0 * (1.0 - (h / 480.0f));
    if (x + (0.5 * w) >= 320.0) {
        ofsX = -addW;
    }
    if (y + (0.5 * h) >= 240.0) {
        ofsY = -addH;
    }
    fn_1_3E88(camBit, x + ofsX, y + ofsY, w + addW, h + addH);
    fn_1_3F08(camBit, x, y, w, h);
}

void fn_1_3E88(u32 camBit, float x, float y, float w, float h)
{
    OMOBJ *obj;
    CAMLIB_CAMWORK *work;
    s32 i;
    u32 bit;
    CAMLIB_CAM *cam;
    obj = lbl_1_bss_62C;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (camBit & bit) {
            cam = &work->cam[i];
            cam->vpX = x;
            cam->vpY = y;
            cam->vpW = w;
            cam->vpH = h;
        }
    }
}

void fn_1_3F08(u32 camBit, float x, float y, float w, float h)
{
    OMOBJ *obj;
    CAMLIB_CAMWORK *work;
    s32 i;
    u32 bit;
    CAMLIB_CAM *cam;
    obj = lbl_1_bss_62C;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (camBit & bit) {
            cam = &work->cam[i];
            cam->scX = x;
            cam->scY = y;
            cam->scW = w;
            cam->scH = h;
        }
    }
}

void fn_1_3F88(float fov)
{
    OMOBJ *obj;
    CAMLIB_CAMWORK *work;
    obj = lbl_1_bss_62C;
    work = obj->data;
    work->shadowFov = fov;
}

void fn_1_3FB8(HuVecF *dir)
{
    OMOBJ *obj;
    CAMLIB_CAMWORK *work;
    obj = lbl_1_bss_62C;
    if (obj != NULL) {
        work = obj->data;
        work->lightDir = *dir;
    }
}

HuVecF *fn_1_4008(void)
{
    OMOBJ *obj;
    CAMLIB_CAMWORK *work;
    obj = lbl_1_bss_62C;
    work = obj->data;
    return &work->lightDir;
}

void fn_1_4038(u8 r, u8 g, u8 b)
{
    OMOBJ *obj;
    CAMLIB_CAMWORK *work;
    obj = lbl_1_bss_62C;
    work = obj->data;
    work->shadowCol.r = r;
    work->shadowCol.g = g;
    work->shadowCol.b = b;
}

void fn_1_4070(u32 camBit, void *data)
{
    OMOBJ *obj;
    CAMLIB_CAMWORK *work;
    s32 motId;
    s32 i;
    u32 bit;
    CAMLIB_CAM *cam;
    obj = lbl_1_bss_62C;
    work = obj->data;
    motId = Hu3DMotionCreate(data);
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (camBit & bit) {
            cam = &work->cam[i];
            cam->unk4 = motId;
            cam->mdlId = Hu3DModelCameraCreate(motId, bit);
            Hu3DCameraMotionStart(cam->mdlId, bit);
            cam->animOn = 1;
        }
    }
}

void fn_1_4128(u32 camBit)
{
    OMOBJ *obj;
    CAMLIB_CAMWORK *work;
    s32 i;
    u32 bit;
    CAMLIB_CAM *cam;
    obj = lbl_1_bss_62C;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (camBit & bit) {
            cam = &work->cam[i];
            if (cam->animOn) {
                fn_1_3598(obj, bit, i);
                Hu3DModelKill(cam->mdlId);
                cam->view2.pos = CenterM[i];
                cam->view2.rot = CRotM[i];
                cam->view2.zoom = CZoomM[i];
                cam->animOn = 0;
            }
        }
    }
}

s32 fn_1_45C8(u32 camBit)
{
    OMOBJ *obj;
    CAMLIB_CAMWORK *work;
    s32 i;
    u32 bit;
    obj = lbl_1_bss_62C;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if ((camBit & bit) && work->cam[i].animOn) {
            return 1;
        }
    }
    return 0;
}

double fn_1_464C(u32 camBit, CAMLIB_CAMFIT *fit, CAMLIB_CAMFITPT *pts, s32 num, HuVecF *out)
{
    Mtx mtx;
    Mtx inv;
    HuVecF min;
    HuVecF max;
    HuVecF eye = { 0.0f, 0.0f, 0.0f };
    HuVecF v2;
    HuVecF v3;
    HuVecF center;
    HuVecF dir;
    double aspect;
    double tanX;
    double tanY;
    double tanVal;
    double zMin;
    double rx;
    double ry;
    double distX;
    double distY;
    double dist;
    CAMLIB_CAMFITPT *pt;
    s32 i;
    MTXLookAt(mtx, &eye, &fit->up, &fit->dir);
    MTXInverse(mtx, inv);
    aspect = (double)fit->w / (double)fit->h;
    tanVal = tan(fit->fov / 2.0f);
    tanX = aspect * (tanVal * ((double)(fit->w - (fit->marginX * 2)) / (double)fit->w));
    tanY = tanVal * ((double)(fit->h - (fit->marginY * 2)) / (double)fit->h);
    for (pt = pts, i = 1; i < num; i++, pt++) {
        if (camBit & pt->bit) {
            break;
        }
    }
    if (i > num) {
        return 1000.0;
    }
    MTXMultVecSR(mtx, &pt->pos, &min);
    max = min;
    zMin = min.z - pt->radius;
    pt++;
    for (i = 1; i < num; i++, pt++) {
        if (camBit & pt->bit) {
            MTXMultVecSR(mtx, &pt->pos, &v2);
            zMin = (zMin < v2.z - pt->radius) ? zMin : (v2.z - pt->radius);
        }
    }
    for (pt = pts, i = 0; i < num; i++, pt++) {
        if (camBit & pt->bit) {
            MTXMultVecSR(mtx, &pt->pos, &v3);
            rx = pt->radius + (tanX * (v3.z - zMin));
            ry = pt->radius + (tanY * (v3.z - zMin));
            min.x = (min.x < v3.x - rx) ? min.x : (v3.x - rx);
            min.y = (min.y < v3.y - ry) ? min.y : (v3.y - ry);
            max.x = (max.x > v3.x + rx) ? max.x : (v3.x + rx);
            max.y = (max.y > v3.y + ry) ? max.y : (v3.y + ry);
        }
    }
    distX = ((max.x - min.x) / 2.0f) / tanX;
    distY = ((max.y - min.y) / 2.0f) / tanY;
    dist = (distX > distY) ? distX : distY;
    center.x = (min.x + max.x) / 2.0f;
    center.y = (min.y + max.y) / 2.0f;
    center.z = zMin;
    MTXMultVecSR(inv, &center, &center);
    VECNormalize(&fit->dir, &dir);
    VECScale(&dir, &dir, dist);
    VECSubtract(&center, &dir, out);
    return dist;
}

void fn_1_4BC4(OMOBJMAN *objman, void *param)
{
    OMOBJ *obj;
    CAMLIB_SOUNDWORK *work;
    obj = omAddObjEx(objman, 30, 0, 0, -1, fn_1_4C60);
    lbl_1_bss_628 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(CAMLIB_SOUNDWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(CAMLIB_SOUNDWORK));
    work->param = param;
    fn_1_4CC8(obj);
}

void fn_1_4C60(OMOBJ *obj)
{
    CAMLIB_SOUNDWORK *work = lbl_1_bss_628->data;
    fn_1_4D20(obj);
    if (work->hook != NULL) {
        work->hook(obj);
    }
}

void fn_1_4CC8(OMOBJ *obj)
{
    CAMLIB_SOUNDWORK *work;
    CAMLIB_SOUNDSE *se;
    s32 i;
    work = lbl_1_bss_628->data;
    for (se = work->se, i = 0; i < 64; i++, se++) {
        se->id = -1;
    }
}

void fn_1_4D20(OMOBJ *obj)
{
    CAMLIB_SOUNDWORK *work;
    CAMLIB_SOUNDSE *se;
    s32 i;
    work = lbl_1_bss_628->data;
    for (se = work->se, i = 0; i < 64; i++, se++) {
        if (se->id != -1) {
            if (HuAudFXStatusGet(se->id) != 2) {
                se->id = -1;
            }
            else {
                if (se->panOn) {
                    HuAudFXPanning(se->id, fn_1_4FA4(se->camBit, se->pos));
                }
                if (se->volOn) {
                    HuAudFXVolSet(se->id, fn_1_51C4(se->camBit, se->pos));
                }
            }
        }
    }
}

void fn_1_4DF0(void (*hook)(OMOBJ *obj))
{
    CAMLIB_SOUNDWORK *work;
    if (lbl_1_bss_628 != NULL) {
        work = lbl_1_bss_628->data;
        work->hook = hook;
    }
}

s32 fn_1_4E5C(u32 camBit, float x);

s32 fn_1_4E30(float x)
{
    return fn_1_4E5C(1, x);
}

inline s32 fn_1_4E5C(u32 camBit, float x)
{
    CAMLIB_SOUNDWORK *work;
    CAMLIB_SOUNDPARAM *param;
    s32 pan;
    pan = 64;
    if (lbl_1_bss_628 != NULL) {
        work = lbl_1_bss_628->data;
        for (param = work->param; param->bit != 0; param++) {
            if (param->bit & camBit) {
                x *= (param->panMax - param->panMin) / 576.0f;
                pan = param->panMin + x;
                if (pan < param->panMin) {
                    pan = param->panMin;
                }
                if (pan > param->panMax) {
                    pan = param->panMax;
                }
                break;
            }
        }
    }
    return pan;
}

s32 fn_1_4F78(HuVecF *pos)
{
    return fn_1_4FA4(1, pos);
}

inline s32 fn_1_4FA4(u32 camBit, HuVecF *pos)
{
    CAMLIB_CAMWORK *work;
    CAMLIB_CAM *cam;
    HuVecF pos2d;
    float x;
    work = lbl_1_bss_62C->data;
    cam = &work->cam[fn_1_3B28_i(camBit)];
    Hu3D3Dto2D(pos, camBit, &pos2d);
    x = pos2d.x / 576.0f;
    x = (0.9f * cam->vpX) + (x * (0.9f * cam->vpW));
    return fn_1_4E5C(camBit, x);
}

s32 fn_1_5198(HuVecF *pos)
{
    return fn_1_51C4(1, pos);
}

inline s32 fn_1_51C4(u32 camBit, HuVecF *pos)
{
    CAMLIB_SOUNDWORK *work;
    CAMLIB_CAMWORK *camWork;
    CAMLIB_CAM *cam;
    CAMLIB_SOUNDPARAM *param;
    Mtx mtx;
    HuVecF v;
    float z;
    float t;
    s32 vol;
    vol = 127;
    if (lbl_1_bss_628 != NULL) {
        work = lbl_1_bss_628->data;
        camWork = lbl_1_bss_62C->data;
        cam = &camWork->cam[fn_1_3B28_i(camBit)];
        for (param = work->param; param->bit != 0; param++) {
            if (param->bit & camBit) {
                MTXLookAt(mtx, &cam->pos, &cam->up, &cam->target);
                MTXMultVec(mtx, pos, &v);
                z = -v.z;
                if (z < param->distMid) {
                    t = (param->distMid - z) / (param->distMid - param->distNear);
                    t *= (param->volMax - param->volMid);
                    vol = param->volMid + t;
                }
                else {
                    t = (z - param->distMid) / (param->distFar - param->distMid);
                    t *= (param->volMid - param->volMin);
                    vol = param->volMid - t;
                }
                if (vol < param->volMin) {
                    vol = param->volMin;
                }
                if (vol > param->volMax) {
                    vol = param->volMax;
                }
                break;
            }
        }
    }
    return vol;
}

s32 fn_1_545C(u32 camBit, s32 seNo, HuVecF *pos);

s32 fn_1_5428(s32 seNo, HuVecF *pos)
{
    return fn_1_545C(1, seNo, pos);
}

s32 fn_1_545C(u32 camBit, s32 seNo, HuVecF *pos)
{
    s32 seId;
    s32 i;
    u32 bit;
    seId = -1;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (camBit & bit) {
            seId = HuAudFXPlayVolPan(seNo, fn_1_51C4(bit, pos), fn_1_4FA4(bit, pos));
        }
    }
    return seId;
}

s32 fn_1_5930(u32 camBit, s32 seNo, HuVecF *pos);

s32 fn_1_58FC(s32 seNo, HuVecF *pos)
{
    return fn_1_5930(1, seNo, pos);
}

s32 fn_1_5930(u32 camBit, s32 seNo, HuVecF *pos)
{
    s32 seId;
    s32 i;
    u32 bit;
    s32 pan;
    seId = -1;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (camBit & bit) {
            seId = HuAudFXPlayPan(seNo, fn_1_4FA4(bit, pos));
        }
    }
    return seId;
}

s32 fn_1_5BB4(u32 camBit, s32 seNo, HuVecF *pos, s32 panOn, s32 volOn);

s32 fn_1_5B70(s32 seNo, HuVecF *pos, s32 panOn, s32 volOn)
{
    return fn_1_5BB4(1, seNo, pos, panOn, volOn);
}

s32 fn_1_5BB4(u32 camBit, s32 seNo, HuVecF *pos, s32 panOn, s32 volOn)
{
    s32 i;
    s32 seId;
    u32 bit;
    s32 pan;
    s32 vol;
    seId = -1;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (camBit & bit) {
            if (panOn) {
                pan = fn_1_4FA4(bit, pos);
            }
            else {
                pan = 64;
            }
            if (volOn) {
                vol = fn_1_51C4(bit, pos);
            }
            else {
                vol = 127;
            }
            seId = HuAudFXPlayVolPan(seNo, vol, pan);
            fn_1_60FC(bit, seNo, seId, pos, panOn, volOn);
        }
    }
    return seId;
}

void fn_1_60B0(s32 seNo, s32 seId, HuVecF *pos, s32 panOn, s32 volOn)
{
    fn_1_60FC(1, seNo, seId, pos, panOn, volOn);
}

void fn_1_60FC(u32 camBit, s32 seNo, s32 seId, HuVecF *pos, s32 panOn, s32 volOn)
{
    CAMLIB_SOUNDWORK *work;
    CAMLIB_SOUNDSE *se;
    s32 i;
    work = lbl_1_bss_628->data;
    for (se = work->se, i = 0; i < 64; i++, se++) {
        if (se->id == -1) {
            se->id = seId;
            se->seNo = seNo;
            se->camBit = camBit;
            se->panOn = panOn;
            se->volOn = volOn;
            se->pos = pos;
            break;
        }
    }
}

void fn_1_6174(void)
{
    s32 i;
    for (i = 0; i < 80; i++) {
        lbl_1_bss_4E8[i] = -1;
        lbl_1_bss_3A8[i] = -1;
    }
}

s32 fn_1_61CC(s32 dataNum)
{
    s32 i;
    s32 id;
    if (dataNum != -1) {
        for (i = 0; i < 80; i++) {
            id = lbl_1_bss_4E8[i];
            if (dataNum == id) {
                return i;
            }
            if (id == -1) {
                lbl_1_bss_4E8[i] = dataNum;
                return i;
            }
        }
    }
    return -1;
}

static inline s32 fn_1_61CC_i(s32 dataNum)
{
    s32 i;
    s32 id;
    if (dataNum != -1) {
        for (i = 0; i < 80; i++) {
            id = lbl_1_bss_4E8[i];
            if (dataNum == id) {
                return i;
            }
            if (id == -1) {
                lbl_1_bss_4E8[i] = dataNum;
                return i;
            }
        }
    }
    return -1;
}

s32 fn_1_6250(s32 dataNum)
{
    s32 idx;
    s32 mdlId;
    idx = fn_1_61CC_i(dataNum);
    if (idx >= 0) {
        mdlId = lbl_1_bss_3A8[idx];
        if (mdlId == -1) {
            mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_3A8[idx] = mdlId;
            return mdlId;
        }
        else {
            return Hu3DModelLink(mdlId);
        }
    }
    return -1;
}

s32 fn_1_6358(s32 mdlId, s32 dataNum)
{
    s32 idx;
    s32 motId;
    idx = fn_1_61CC_i(dataNum);
    if (idx >= 0) {
        motId = lbl_1_bss_3A8[idx];
        if (motId == -1) {
            motId = Hu3DJointMotion(mdlId, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_3A8[idx] = motId;
            return motId;
        }
        else {
            return motId;
        }
    }
    return -1;
}

float fn_1_6468(float a, float b, float t)
{
    float d;
    d = fmodf(b - a, 360);
    if (d < 0.0f) {
        d += 360.0f;
    }
    if (d > 180.0f) {
        d -= 360.0f;
    }
    d = fmodf(a + (t * d), 360);
    if (d < 0.0f) {
        d += 360.0f;
    }
    return d;
}


float fn_1_6584(float a, float b)
{
    float d;
    d = fmodf(b - a, 360);
    if (d < 0.0f) {
        d += 360.0f;
    }
    if (d > 180.0f) {
        d -= 360.0f;
    }
    return d;
}

float fn_1_6638(HuVecF *a, HuVecF *b)
{
    float dx;
    float dz;
    dx = b->x - a->x;
    dz = b->z - a->z;
    return 180.0 * (atan2(dx, dz) / M_PI);
}

static inline float fn_1_6638_i(HuVecF *a, HuVecF *b)
{
    float dx;
    float dz;
    dx = b->x - a->x;
    dz = b->z - a->z;
    return 180.0 * (atan2(dx, dz) / M_PI);
}

float fn_1_66D4(HuVecF *a, HuVecF *b)
{
    float angle;
    angle = fn_1_6638_i(a, b);
    if (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

float fn_1_67D0(HuVecF *a, HuVecF *b)
{
    float dx;
    float dz;
    dx = b->x - a->x;
    dz = b->z - a->z;
    return sqrtf(dx * dx + dz * dz);
}

void fn_1_693C(HuVecF *a, HuVecF *b, float t, HuVecF *out)
{
    out->x = a->x + t * (b->x - a->x);
    out->y = a->y + t * (b->y - a->y);
    out->z = a->z + t * (b->z - a->z);
}

extern int __float_nan[];
extern int __float_huge[];

static inline double CamLibSqrt(double x)
{
    if (x > 0.0) {
        double guess = __frsqrte(x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    }
    else if (x == 0) {
        return 0;
    }
    else if (x) {
        return *(float *)__float_nan;
    }
    return *(float *)__float_huge;
}

s32 fn_1_6994(HuVecF *start, HuVecF *end, float grav, float vy, HuVecF *vel)
{
    float dist;
    float h;
    float dy;
    float speed;
    dy = end->y - start->y;
    if (dy > 0.0) {
        h = 2.0 * grav * dy;
        if (vy < h) {
            vy = h;
        }
    }
    vel->x = end->x - start->x;
    vel->y = vy;
    vel->z = end->z - start->z;
    dist = PSVECMag(vel);
    if (0.0 == dist) {
        if (0.0 == dy) {
            vel->y = 0.0f;
        }
        return 1;
    }
    h = 2.0 * (dist - dy);
    if (h <= 0.0) {
        return 1;
    }
    speed = CamLibSqrt(grav * (dist * dist) / h);
    PSVECScale(vel, vel, speed / dist);
    vel->y = speed;
    return dist / speed;
}

