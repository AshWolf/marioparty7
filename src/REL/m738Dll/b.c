#include "REL/nomath.h"
#include "REL/m738Dll.h"
#include "game/audio.h"
#include "game/hsfex.h"
#include "game/gamework.h"
#include "game/charman.h"

double tan(double x);

typedef struct M738LightWork_s {
    s16 lightId; /* 0x00 */
    void (*hook)(OMOBJ *obj); /* 0x04 */
    HuVecF pos; /* 0x08 */
    HuVecF target; /* 0x14 */
    HuVecF dir; /* 0x20 */
    GXColor color; /* 0x2C */
} M738_LIGHTWORK;

typedef struct M738FogParam_s {
    s32 layerNo; /* 0x00 */
    s32 camBit; /* 0x04 */
    s32 type; /* 0x08 */
    float start; /* 0x0C */
    float end; /* 0x10 */
    GXColor color; /* 0x14 */
} M738_FOGPARAM;

typedef struct M738FogWork_s {
    M738_FOGPARAM *param; /* 0x00 */
    void (*hook)(OMOBJ *obj); /* 0x04 */
    float rate; /* 0x08 */
} M738_FOGWORK;

typedef struct M738CamFit_s {
    HuVecF dir; /* 0x00 */
    HuVecF up; /* 0x0C */
    float fov; /* 0x18 */
    s32 w; /* 0x1C */
    s32 h; /* 0x20 */
    s32 marginX; /* 0x24 */
    s32 marginY; /* 0x28 */
} M738_CAMFIT;

typedef struct M738CamFitPt_s {
    u32 bit; /* 0x00 */
    HuVecF pos; /* 0x04 */
    float radius; /* 0x10 */
} M738_CAMFITPT;

typedef struct M738SoundParam_s {
    u32 bit; /* 0x00 */
    s32 panMin; /* 0x04 */
    s32 panMax; /* 0x08 */
    s32 volMin; /* 0x0C */
    s32 volMid; /* 0x10 */
    s32 volMax; /* 0x14 */
    float distFar; /* 0x18 */
    float distMid; /* 0x1C */
    float distNear; /* 0x20 */
} M738_SOUNDPARAM;

typedef struct M738SoundSe_s {
    s32 id; /* 0x00 */
    s32 seNo; /* 0x04 */
    u32 camBit; /* 0x08 */
    s32 panOn; /* 0x0C */
    s32 volOn; /* 0x10 */
    HuVecF *pos; /* 0x14 */
} M738_SOUNDSE;

typedef struct M738SoundWork_s {
    M738_SOUNDPARAM *param; /* 0x00 */
    void (*hook)(OMOBJ *obj); /* 0x04 */
    M738_SOUNDSE se[64]; /* 0x08 */
} M738_SOUNDWORK;

extern OMOBJ *lbl_1_bss_360;
extern OMOBJ *lbl_1_bss_35C;
extern OMOBJ *lbl_1_bss_358;
extern OMOBJ *lbl_1_bss_354;
extern OMOBJ *lbl_1_bss_350;

HuVecF lbl_1_data_138 = { 0.0f, -1.0f, 0.0f };
GXColor lbl_1_data_144 = { 0x00, 0x00, 0x00, 0x00 };

void fn_1_11CC(OMOBJ *obj);
void fn_1_12D8(OMOBJ *obj);
void fn_1_16EC(OMOBJ *obj);
void fn_1_1744(s16 layerNo);
void fn_1_1C24(OMOBJ *obj);
void fn_1_1E38(OMOBJ *obj, s32 bit, s32 camNo);
void fn_1_1F30(OMOBJ *obj, s32 bit, s32 camNo);
void fn_1_2314(u32 camBit, HuVecF *dir, HuVecF *target, float near, float dist);
void fn_1_2768(u32 camBit, float x, float y, float w, float h);
void fn_1_27E8(u32 camBit, float x, float y, float w, float h);
void fn_1_2898(HuVecF *dir);
void fn_1_4A88(void);
void fn_1_3574(OMOBJ *obj);
void fn_1_35DC(OMOBJ *obj);
void fn_1_3634(OMOBJ *obj);
s32 fn_1_38B8(u32 camBit, HuVecF *pos);
s32 fn_1_3AD8(u32 camBit, HuVecF *pos);
void fn_1_4A10(u32 camBit, s32 seNo, s32 seId, HuVecF *pos, s32 panOn, s32 volOn);
extern s32 lbl_1_bss_210[80];
extern s32 lbl_1_bss_D0[80];

static inline HuVecF *M738LightDirGet(void)
{
    M738_LIGHTWORK *work = lbl_1_bss_35C->data;
    return &work->dir;
}

void fn_1_1108(OMOBJMAN *objman)
{
    OMOBJ *obj;
    void *work;
    obj = omAddObjEx(objman, 22, 0, 0, -1, fn_1_11CC);
    lbl_1_bss_360 = obj;
    lbl_1_bss_35C = lbl_1_bss_358 = lbl_1_bss_354 = lbl_1_bss_350 = NULL;
    work = HuMemDirectMallocNum(HEAP_HEAP, 4, HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, 4);
    fn_1_4A88();
}

void fn_1_11C8(void) { }

void fn_1_11CC(OMOBJ *obj) { }

void fn_1_11D0(OMOBJMAN *objman, HuVecF *pos, HuVecF *target, GXColor *color)
{
    OMOBJ *obj;
    M738_LIGHTWORK *work;
    obj = omAddObjEx(objman, 24, 0, 0, -1, fn_1_12D8);
    lbl_1_bss_35C = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M738_LIGHTWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M738_LIGHTWORK));
    work->pos = *pos;
    work->target = *target;
    work->color = *color;
    work->lightId = -1;
    VECSubtract(&work->target, &work->pos, &work->dir);
    VECNormalize(&work->dir, &work->dir);
}

void fn_1_12D8(OMOBJ *obj)
{
    M738_LIGHTWORK *work = lbl_1_bss_35C->data;
    if (work->hook != NULL) {
        work->hook(obj);
    }
}

void fn_1_1330(void)
{
    M738_LIGHTWORK *work = lbl_1_bss_35C->data;
    work->lightId = Hu3DGLightCreateV(&work->pos, &work->dir, &work->color);
    Hu3DGLightInfinitytSet(work->lightId);
    Hu3DGLightStaticSet(work->lightId, TRUE);
    fn_1_2898(&work->dir);
}

void fn_1_1394(s32 mdlId, char *name)
{
    M738_LIGHTWORK *work = lbl_1_bss_35C->data;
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
        fn_1_2898(&work->dir);
    }
}

void fn_1_1448(void (*hook)(OMOBJ *obj))
{
    M738_LIGHTWORK *work = lbl_1_bss_35C->data;
    work->hook = hook;
}

void fn_1_1470(HuVecF *pos)
{
    M738_LIGHTWORK *work = lbl_1_bss_35C->data;
    work->pos = *pos;
    Hu3DGLightPosSetV(work->lightId, &work->pos, &work->dir);
}

void fn_1_14D8(HuVecF *dir)
{
    M738_LIGHTWORK *work = lbl_1_bss_35C->data;
    work->dir = *dir;
    Hu3DGLightPosSetV(work->lightId, &work->pos, &work->dir);
}

HuVecF *fn_1_1540(void)
{
    M738_LIGHTWORK *work = lbl_1_bss_35C->data;
    return &work->dir;
}

void fn_1_1568(s32 r, s32 g, s32 b, s32 a)
{
    M738_LIGHTWORK *work = lbl_1_bss_35C->data;
    work->color.r = r;
    work->color.g = g;
    work->color.b = b;
    work->color.a = a;
    Hu3DGLightColorSet(work->lightId, r, g, b, a);
}

void fn_1_15EC(OMOBJMAN *objman, M738_FOGPARAM *param)
{
    s32 i;
    M738_FOGWORK *work;
    OMOBJ *obj;
    obj = omAddObjEx(objman, 26, 0, 0, -1, fn_1_16EC);
    lbl_1_bss_358 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M738_FOGWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M738_FOGWORK));
    work->param = param;
    work->rate = 1.0f;
    for (i = 0; param->layerNo != -1; i++, param++) {
        if (i == 0) {
            Hu3DFogSet(param->start, param->end, param->color.r, param->color.g, param->color.b);
        }
        Hu3DLayerHookSet(param->layerNo, fn_1_1744);
    }
}

void fn_1_16EC(OMOBJ *obj)
{
    M738_FOGWORK *work = lbl_1_bss_358->data;
    if (work->hook != NULL) {
        work->hook(obj);
    }
}

void fn_1_1744(s16 layerNo)
{
    M738_FOGWORK *work;
    M738_FOGPARAM *param;
    float end;
    float fov;
    float near;
    float far;
    work = lbl_1_bss_358->data;
    for (param = work->param; param->layerNo != -1; param++) {
        if (param->layerNo == layerNo) {
            Hu3DCameraPerspectiveGet(param->camBit, &fov, &near, &far);
            end = param->start + (work->rate * (param->end - param->start));
            GXSetFog(param->type, param->start, end, near, far, param->color);
            break;
        }
    }
}

void fn_1_1838(void (*hook)(OMOBJ *obj))
{
    M738_FOGWORK *work;
    if (lbl_1_bss_358 != NULL) {
        work = lbl_1_bss_358->data;
        work->hook = hook;
    }
}

void fn_1_1878(float rate)
{
    M738_FOGWORK *work;
    if (lbl_1_bss_358 != NULL) {
        work = lbl_1_bss_358->data;
        work->rate = rate;
    }
}

void fn_1_18B8(OMOBJMAN *objman, u32 camBit, float fov, float near, float far, float dist, M738_CAMVIEW *view)
{
    M738_CAM *cam;
    M738_CAMWORK *work;
    OMOBJ *obj;
    s32 i;
    u32 bit;
    s32 num;
    num = 0;
    obj = omAddObjEx(objman, 28, 0, 0, -1, fn_1_1C24);
    lbl_1_bss_354 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M738_CAMWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M738_CAMWORK));
    work->camBit = camBit;
    work->shadowDist = dist;
    work->shadowFov = 20.0f;
    work->shadowCol = lbl_1_data_144;
    if (lbl_1_bss_35C == NULL) {
        work->lightDir = lbl_1_data_138;
    }
    else {
        work->lightDir = *M738LightDirGet();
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

void fn_1_1C24(OMOBJ *obj)
{
    M738_CAM *cam;
    M738_CAMWORK *work;
    s32 i;
    u32 bit;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (work->camBit & bit) {
            cam = &work->cam[i];
            Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
            Hu3DCameraPerspectiveGet(bit, &cam->fov, &cam->near, &cam->far);
            if (work->shadowDist > 0.0) {
                fn_1_2314(work->camBit, &work->lightDir, &cam->target, work->shadowFov, work->shadowDist);
                Hu3DShadowColSet(work->shadowCol.r, work->shadowCol.g, work->shadowCol.b);
            }
            if (work->cam[i].animOn) {
                fn_1_1E38(obj, bit, i);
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

void fn_1_1E38(OMOBJ *obj, s32 bit, s32 camNo)
{
    M738_CAM *cam;
    M738_CAMWORK *work;
    work = obj->data;
    cam = &work->cam[camNo];
    fn_1_1F30(obj, bit, camNo);
    if (Hu3DMotionEndCheck(cam->mdlId)) {
        Hu3DModelKill(cam->mdlId);
        cam->view2.pos = CenterM[camNo];
        cam->view2.rot = CRotM[camNo];
        cam->view2.zoom = CZoomM[camNo];
        cam->animOn = 0;
    }
}

inline void fn_1_1F30(OMOBJ *obj, s32 bit, s32 camNo)
{
    M738_CAM *cam;
    M738_CAMWORK *work;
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

static inline float M738Tanf(float x)
{
    return tan(x);
}

void fn_1_2314(u32 camBit, HuVecF *dir, HuVecF *target, float fov, float dist)
{
    static const HuVecF upTbl[2] = { { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f } };
    const HuVecF *up;
    float rad;
    float len;
    HuVecF pos;
    HuVecF dirN;
    up = upTbl;
    rad = (M_PI * (fov / 2.0f)) / 180.0;
    len = dist / M738Tanf(rad);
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

s32 fn_1_24C0(u32 bit)
{
    s32 i;
    for (i = 0; i < 16; i++, bit >>= 1) {
        if (bit & 1) {
            return i;
        }
    }
    return 0;
}

static inline s32 fn_1_24C0_i(u32 bit)
{
    s32 i;
    for (i = 0; i < 16; i++, bit >>= 1) {
        if (bit & 1) {
            return i;
        }
    }
    return 0;
}

void fn_1_2504(M738_CAMHOOK hook)
{
    M738_CAMWORK *work = lbl_1_bss_354->data;
    work->hook = hook;
}

void fn_1_252C(u32 camBit, float aspect)
{
    OMOBJ *obj;
    M738_CAMWORK *work;
    s32 i;
    u32 bit;
    M738_CAM *cam;
    obj = lbl_1_bss_354;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (camBit & bit) {
            cam = &work->cam[i];
            cam->aspect = aspect;
        }
    }
}

void fn_1_25A0(u32 camBit, float x, float y, float w, float h)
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
    fn_1_2768(camBit, x + ofsX, y + ofsY, w + addW, h + addH);
    fn_1_27E8(camBit, x, y, w, h);
}

void fn_1_2768(u32 camBit, float x, float y, float w, float h)
{
    OMOBJ *obj;
    M738_CAMWORK *work;
    s32 i;
    u32 bit;
    M738_CAM *cam;
    obj = lbl_1_bss_354;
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

void fn_1_27E8(u32 camBit, float x, float y, float w, float h)
{
    OMOBJ *obj;
    M738_CAMWORK *work;
    s32 i;
    u32 bit;
    M738_CAM *cam;
    obj = lbl_1_bss_354;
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

void fn_1_2868(float fov)
{
    OMOBJ *obj;
    M738_CAMWORK *work;
    obj = lbl_1_bss_354;
    work = obj->data;
    work->shadowFov = fov;
}

void fn_1_2898(HuVecF *dir)
{
    OMOBJ *obj;
    M738_CAMWORK *work;
    obj = lbl_1_bss_354;
    if (obj != NULL) {
        work = obj->data;
        work->lightDir = *dir;
    }
}

HuVecF *fn_1_28E8(void)
{
    OMOBJ *obj;
    M738_CAMWORK *work;
    obj = lbl_1_bss_354;
    work = obj->data;
    return &work->lightDir;
}

void fn_1_2918(u8 r, u8 g, u8 b)
{
    OMOBJ *obj;
    M738_CAMWORK *work;
    obj = lbl_1_bss_354;
    work = obj->data;
    work->shadowCol.r = r;
    work->shadowCol.g = g;
    work->shadowCol.b = b;
}

void fn_1_2950(u32 camBit, void *data)
{
    OMOBJ *obj;
    M738_CAMWORK *work;
    s32 motId;
    s32 i;
    u32 bit;
    M738_CAM *cam;
    obj = lbl_1_bss_354;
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

void fn_1_2A08(u32 camBit)
{
    OMOBJ *obj;
    M738_CAMWORK *work;
    s32 i;
    u32 bit;
    M738_CAM *cam;
    obj = lbl_1_bss_354;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (camBit & bit) {
            cam = &work->cam[i];
            if (cam->animOn) {
                fn_1_1F30(obj, bit, i);
                Hu3DModelKill(cam->mdlId);
                cam->view2.pos = CenterM[i];
                cam->view2.rot = CRotM[i];
                cam->view2.zoom = CZoomM[i];
                cam->animOn = 0;
            }
        }
    }
}

s32 fn_1_2EA8(u32 camBit)
{
    OMOBJ *obj;
    M738_CAMWORK *work;
    s32 i;
    u32 bit;
    obj = lbl_1_bss_354;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if ((camBit & bit) && work->cam[i].animOn) {
            return 1;
        }
    }
    return 0;
}

double fn_1_2F2C(u32 camBit, M738_CAMFIT *fit, M738_CAMFITPT *pts, s32 num, HuVecF *out)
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
    double tanVal;
    double tanX;
    double tanY;
    double zMin;
    double rx;
    double ry;
    double distX;
    double distY;
    double dist;
    double h;
    M738_CAMFITPT *pt;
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
    if (distX > distY) {
        h = (max.x - min.x) * (tanY / tanX);
        max.y = min.y + h;
    }
    center.x = (min.x + max.x) / 2.0f;
    center.y = (min.y + max.y) / 2.0f;
    center.z = zMin;
    MTXMultVecSR(inv, &center, &center);
    VECNormalize(&fit->dir, &dir);
    VECScale(&dir, &dir, dist);
    VECSubtract(&center, &dir, out);
    return dist;
}

void fn_1_34D8(OMOBJMAN *objman, void *param)
{
    OMOBJ *obj;
    M738_SOUNDWORK *work;
    obj = omAddObjEx(objman, 30, 0, 0, -1, fn_1_3574);
    lbl_1_bss_350 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M738_SOUNDWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M738_SOUNDWORK));
    work->param = param;
    fn_1_35DC(obj);
}

void fn_1_3574(OMOBJ *obj)
{
    M738_SOUNDWORK *work = lbl_1_bss_350->data;
    fn_1_3634(obj);
    if (work->hook != NULL) {
        work->hook(obj);
    }
}

void fn_1_35DC(OMOBJ *obj)
{
    M738_SOUNDWORK *work;
    M738_SOUNDSE *se;
    s32 i;
    work = lbl_1_bss_350->data;
    for (se = work->se, i = 0; i < 64; i++, se++) {
        se->id = -1;
    }
}

void fn_1_3634(OMOBJ *obj)
{
    M738_SOUNDWORK *work;
    M738_SOUNDSE *se;
    s32 i;
    work = lbl_1_bss_350->data;
    for (se = work->se, i = 0; i < 64; i++, se++) {
        if (se->id != -1) {
            if (HuAudFXStatusGet(se->id) != 2) {
                se->id = -1;
            }
            else {
                if (se->panOn) {
                    HuAudFXPanning(se->id, fn_1_38B8(se->camBit, se->pos));
                }
                if (se->volOn) {
                    HuAudFXVolSet(se->id, fn_1_3AD8(se->camBit, se->pos));
                }
            }
        }
    }
}

void fn_1_3704(void (*hook)(OMOBJ *obj))
{
    M738_SOUNDWORK *work;
    if (lbl_1_bss_350 != NULL) {
        work = lbl_1_bss_350->data;
        work->hook = hook;
    }
}

s32 fn_1_3770(u32 camBit, float x);

s32 fn_1_3744(float x)
{
    return fn_1_3770(1, x);
}

inline s32 fn_1_3770(u32 camBit, float x)
{
    M738_SOUNDWORK *work;
    M738_SOUNDPARAM *param;
    s32 pan;
    pan = 64;
    if (lbl_1_bss_350 != NULL) {
        work = lbl_1_bss_350->data;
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

s32 fn_1_388C(HuVecF *pos)
{
    return fn_1_38B8(1, pos);
}

inline s32 fn_1_38B8(u32 camBit, HuVecF *pos)
{
    M738_CAMWORK *work;
    M738_CAM *cam;
    HuVecF pos2d;
    float x;
    work = lbl_1_bss_354->data;
    cam = &work->cam[fn_1_24C0_i(camBit)];
    Hu3D3Dto2D(pos, camBit, &pos2d);
    x = pos2d.x / 576.0f;
    x = (0.9f * cam->vpX) + (x * (0.9f * cam->vpW));
    return fn_1_3770(camBit, x);
}

s32 fn_1_3AAC(HuVecF *pos)
{
    return fn_1_3AD8(1, pos);
}

inline s32 fn_1_3AD8(u32 camBit, HuVecF *pos)
{
    M738_SOUNDWORK *work;
    M738_CAMWORK *camWork;
    M738_CAM *cam;
    M738_SOUNDPARAM *param;
    Mtx mtx;
    HuVecF v;
    float z;
    float t;
    s32 vol;
    vol = 127;
    if (lbl_1_bss_350 != NULL) {
        work = lbl_1_bss_350->data;
        camWork = lbl_1_bss_354->data;
        cam = &camWork->cam[fn_1_24C0_i(camBit)];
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

s32 fn_1_3D70(u32 camBit, s32 seNo, HuVecF *pos);

s32 fn_1_3D3C(s32 seNo, HuVecF *pos)
{
    return fn_1_3D70(1, seNo, pos);
}

s32 fn_1_3D70(u32 camBit, s32 seNo, HuVecF *pos)
{
    s32 seId;
    s32 i;
    u32 bit;
    seId = -1;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (camBit & bit) {
            seId = HuAudFXPlayVolPan(seNo, fn_1_3AD8(bit, pos), fn_1_38B8(bit, pos));
        }
    }
    return seId;
}

s32 fn_1_4244(u32 camBit, s32 seNo, HuVecF *pos);

s32 fn_1_4210(s32 seNo, HuVecF *pos)
{
    return fn_1_4244(1, seNo, pos);
}

s32 fn_1_4244(u32 camBit, s32 seNo, HuVecF *pos)
{
    s32 seId;
    s32 i;
    u32 bit;
    s32 pan;
    seId = -1;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (camBit & bit) {
            seId = HuAudFXPlayPan(seNo, fn_1_38B8(bit, pos));
        }
    }
    return seId;
}

s32 fn_1_44C8(u32 camBit, s32 seNo, HuVecF *pos, s32 panOn, s32 volOn);

s32 fn_1_4484(s32 seNo, HuVecF *pos, s32 panOn, s32 volOn)
{
    return fn_1_44C8(1, seNo, pos, panOn, volOn);
}

s32 fn_1_44C8(u32 camBit, s32 seNo, HuVecF *pos, s32 panOn, s32 volOn)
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
                pan = fn_1_38B8(bit, pos);
            }
            else {
                pan = 64;
            }
            if (volOn) {
                vol = fn_1_3AD8(bit, pos);
            }
            else {
                vol = 127;
            }
            seId = HuAudFXPlayVolPan(seNo, vol, pan);
            fn_1_4A10(bit, seNo, seId, pos, panOn, volOn);
        }
    }
    return seId;
}

void fn_1_49C4(s32 seNo, s32 seId, HuVecF *pos, s32 panOn, s32 volOn)
{
    fn_1_4A10(1, seNo, seId, pos, panOn, volOn);
}

void fn_1_4A10(u32 camBit, s32 seNo, s32 seId, HuVecF *pos, s32 panOn, s32 volOn)
{
    M738_SOUNDWORK *work;
    M738_SOUNDSE *se;
    s32 i;
    work = lbl_1_bss_350->data;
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

void fn_1_4A88(void)
{
    s32 i;
    for (i = 0; i < 80; i++) {
        lbl_1_bss_210[i] = -1;
        lbl_1_bss_D0[i] = -1;
    }
}

s32 fn_1_4AE0(s32 dataNum)
{
    s32 i;
    s32 id;
    if (dataNum != -1) {
        for (i = 0; i < 80; i++) {
            id = lbl_1_bss_210[i];
            if (dataNum == id) {
                return i;
            }
            if (id == -1) {
                lbl_1_bss_210[i] = dataNum;
                return i;
            }
        }
    }
    return -1;
}

static inline s32 fn_1_4AE0_i(s32 dataNum)
{
    s32 i;
    s32 id;
    if (dataNum != -1) {
        for (i = 0; i < 80; i++) {
            id = lbl_1_bss_210[i];
            if (dataNum == id) {
                return i;
            }
            if (id == -1) {
                lbl_1_bss_210[i] = dataNum;
                return i;
            }
        }
    }
    return -1;
}

s32 fn_1_4B64(s32 dataNum)
{
    s32 idx;
    s32 mdlId;
    idx = fn_1_4AE0_i(dataNum);
    if (idx >= 0) {
        mdlId = lbl_1_bss_D0[idx];
        if (mdlId == -1) {
            mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_D0[idx] = mdlId;
            return mdlId;
        }
        else {
            return Hu3DModelLink(mdlId);
        }
    }
    return -1;
}

s32 fn_1_4C6C(s32 mdlId, s32 dataNum)
{
    s32 idx;
    s32 motId;
    idx = fn_1_4AE0_i(dataNum);
    if (idx >= 0) {
        motId = lbl_1_bss_D0[idx];
        if (motId == -1) {
            motId = Hu3DJointMotion(mdlId, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_D0[idx] = motId;
            return motId;
        }
        else {
            return motId;
        }
    }
    return -1;
}

float fn_1_4D7C(float a, float b, float t)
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


float fn_1_4E98(float a, float b)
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

float fn_1_4F4C(HuVecF *a, HuVecF *b)
{
    float dx;
    float dz;
    dx = b->x - a->x;
    dz = b->z - a->z;
    return 180.0 * (atan2(dx, dz) / M_PI);
}

static inline float fn_1_4F4C_i(HuVecF *a, HuVecF *b)
{
    float dx;
    float dz;
    dx = b->x - a->x;
    dz = b->z - a->z;
    return 180.0 * (atan2(dx, dz) / M_PI);
}

float fn_1_4FE8(HuVecF *a, HuVecF *b)
{
    float angle;
    angle = fn_1_4F4C_i(a, b);
    if (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

float fn_1_50E4(HuVecF *a, HuVecF *b)
{
    float dx;
    float dz;
    dx = b->x - a->x;
    dz = b->z - a->z;
    return sqrtf(dx * dx + dz * dz);
}

void fn_1_5250(HuVecF *a, HuVecF *b, float t, HuVecF *out)
{
    out->x = a->x + t * (b->x - a->x);
    out->y = a->y + t * (b->y - a->y);
    out->z = a->z + t * (b->z - a->z);
}

extern int __float_nan[];
extern int __float_huge[];

static inline double M738Sqrt(double x)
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

s32 fn_1_52A8(HuVecF *start, HuVecF *end, float grav, float vy, HuVecF *vel)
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
    speed = M738Sqrt(grav * (dist * dist) / h);
    PSVECScale(vel, vel, speed / dist);
    vel->y = speed;
    return dist / speed;
}

#define M738_MIN(a, b) (((b) < (a)) ? (b) : (a))
#define M738_MAX(a, b) (((b) > (a)) ? (b) : (a))
#define M738_CLAMP01(x) M738_MAX(M738_MIN(x, 1.0f), 0.0f)

s32 fn_1_5614(HuVecF *p0, HuVecF *p1, HuVecF *q0, HuVecF *q1, HuVecF *out0, HuVecF *out1);
void fn_1_5AEC(HuVecF *p0, HuVecF *p1, HuVecF *d0, HuVecF *q0, HuVecF *q1, HuVecF *d1, HuVecF *out0, HuVecF *out1);
void fn_1_5FFC(HuVecF *p0, HuVecF *d0, HuVecF *q0, HuVecF *d1, float s, float u, HuVecF *out0, HuVecF *out1);

void fn_1_5948(HuVecF *p, HuVecF *d, HuVecF *q, s32 noClamp, HuVecF *out, float *t);

s32 fn_1_5614(HuVecF *p0, HuVecF *p1, HuVecF *q0, HuVecF *q1, HuVecF *out0, HuVecF *out1)
{
    HuVecF d0;
    HuVecF d1;
    HuVecF r;
    float t;
    float s;
    float sq0;
    float a;
    float u;
    float sq1;
    float denom;
    float b;
    float c;
    t = 0.0f;
    PSVECSubtract(p1, p0, &d0);
    PSVECSubtract(q1, q0, &d1);
    sq0 = PSVECSquareMag(&d0);
    sq1 = PSVECSquareMag(&d1);
    if (sq0 < (0.1f * 0.1f)) {
        *out0 = *p0;
        fn_1_5948(q0, &d1, p0, 0, out1, &t);
    }
    else if (sq1 < (0.1f * 0.1f)) {
        *out1 = *q0;
        fn_1_5948(p0, &d0, q0, 0, out0, &t);
    }
    else {
        PSVECSubtract(q0, p0, &r);
        a = -PSVECDotProduct(&d0, &d1);
        denom = sq0 * sq1 - a * a;
        if (fabs(denom) < 0.1f) {
            fn_1_5AEC(p0, p1, &d0, q0, q1, &d1, out0, out1);
        }
        else {
            b = PSVECDotProduct(&d0, &r);
            c = -PSVECDotProduct(&d1, &r);
            s = (sq0 * c - b * a) / denom;
            u = (b - a * s) / sq0;
            PSVECScale(&d0, out0, u);
            PSVECAdd(out0, p0, out0);
            PSVECScale(&d1, out1, s);
            PSVECAdd(out1, q0, out1);
            if (u < 0.0f || u > 1.0f || s < 0.0f || s > 1.0f) {
                fn_1_5FFC(p0, &d0, q0, &d1, u, s, out0, out1);
            }
        }
    }
    return PSVECSquareDistance(out0, out1) < (0.1f * 0.1f);
}

inline void fn_1_5948(HuVecF *p, HuVecF *d, HuVecF *q, s32 noClamp, HuVecF *out, float *t)
{
    float sq;
    HuVecF v;
    sq = PSVECSquareMag(d);
    if (sq < (0.1f * 0.1f)) {
        *out = *p;
        return;
    }
    PSVECSubtract(q, p, &v);
    *t = PSVECDotProduct(d, &v) / sq;
    if (noClamp == 0) {
        *t = M738_CLAMP01(*t);
    }
    PSVECScale(d, out, *t);
    PSVECAdd(out, p, out);
}

void fn_1_5AEC(HuVecF *p0, HuVecF *p1, HuVecF *d0, HuVecF *q0, HuVecF *q1, HuVecF *d1, HuVecF *out0, HuVecF *out1)
{
    HuVecF v;
    float s[2];
    float t;
    fn_1_5948(p0, d0, q0, 1, out0, &s[0]);
    fn_1_5948(p0, d0, q1, 1, &v, &s[1]);
    if (s[0] < 0.0f && s[1] < 0.0f) {
        *out0 = *p0;
        if (s[0] < s[1]) {
            *out1 = *q1;
        }
        else {
            *out1 = *q0;
        }
    }
    else if (s[0] > 1.0f && s[1] > 1.0f) {
        *out0 = *p1;
        if (s[0] < s[1]) {
            *out1 = *q0;
        }
        else {
            *out1 = *q1;
        }
    }
    else {
        t = 0.5f * (M738_CLAMP01(s[0]) + M738_CLAMP01(s[1]));
        PSVECScale(d0, out0, t);
        PSVECAdd(out0, p0, out0);
        fn_1_5948(q0, d1, out0, 1, out1, &t);
    }
}

void fn_1_5FFC(HuVecF *p0, HuVecF *d0, HuVecF *q0, HuVecF *d1, float s, float u, HuVecF *out0, HuVecF *out1)
{
    if ((s < 0.0f || s > 1.0f) && (u < 0.0f || u > 1.0f)) {
        s = M738_CLAMP01(s);
        PSVECScale(d0, out0, s);
        PSVECAdd(out0, p0, out0);
        fn_1_5948(q0, d1, out0, 1, out1, &u);
        if (u < 0.0f || u > 1.0f) {
            u = M738_CLAMP01(u);
            PSVECScale(d1, out1, u);
            PSVECAdd(out1, q0, out1);
            fn_1_5948(p0, d0, out1, 0, out0, &s);
            fn_1_5948(q0, d1, out0, 0, out1, &u);
        }
    }
    else if (s < 0.0f || s > 1.0f) {
        s = M738_CLAMP01(s);
        PSVECScale(d0, out0, s);
        PSVECAdd(out0, p0, out0);
        fn_1_5948(q0, d1, out0, 0, out1, &u);
    }
    else if (u < 0.0f || u > 1.0f) {
        u = M738_CLAMP01(u);
        PSVECScale(d1, out1, u);
        PSVECAdd(out1, q0, out1);
        fn_1_5948(p0, d0, out1, 0, out0, &s);
    }
}

extern OMOBJ *lbl_1_bss_42C;
extern OMOBJ *lbl_1_bss_40C[8];
void fn_1_6C14(OMOBJ *obj);
void fn_1_6C64(OMOBJ *obj);
void fn_1_6E58(OMOBJ *obj);

void fn_1_6948(OMOBJMAN *objman)
{
    s32 i;
    s32 idx;
    s32 team;
    OMOBJ *obj;
    s32 changed;
    s32 teamTbl[8];
    s32 noTbl[8];
    s32 order[8];
    s32 teamMax[2];
    s32 num = fn_1_EFC();
    s32 cnt[2] = { 0, 0 };
    s32 teamIdx[2];
    changed = 0;
    for (i = 0; i < 8; i++) {
        lbl_1_bss_40C[i] = NULL;
    }
    lbl_1_bss_42C = omAddObjEx(objman, 14, 0, 0, -1, fn_1_6C64);
    fn_1_6C14(lbl_1_bss_42C);
    teamMax[0] = fn_1_F0C(0);
    teamMax[1] = fn_1_F0C(1);
    teamIdx[0] = 0;
    teamIdx[1] = teamMax[0];
    for (i = 0; i < 8; i++) {
        team = GwPlayerConf[i].grpNo;
        teamTbl[i] = team;
        if (team < 2 && cnt[team] < teamMax[team]) {
            cnt[team]++;
            idx = teamIdx[team]++;
            order[i] = idx;
            noTbl[idx] = i;
        }
    }
    if (cnt[0] != teamMax[0] || cnt[1] != teamMax[1]) {
        changed = 1;
    }
    if (changed) {
        for (i = 0; i < num; i++) {
            noTbl[i] = i;
            teamTbl[i] = (i < teamMax[0]) ? 0 : 1;
            order[i] = i;
        }
    }
    omMakeGroupEx(objman, 0, num);
    for (i = 0; i < num; i++) {
        obj = lbl_1_bss_40C[i] = omAddObjEx(objman, 10, 1, 4, 0, fn_1_6E58);
        obj->work[0] = idx = noTbl[i];
        obj->work[1] = team = teamTbl[idx];
        obj->work[2] = order[idx];
        fn_1_10DC(i, team, GwPlayerConf[idx].charNo);
    }
}

void fn_1_6BF0(void)
{
    CharModelKill(-1);
}
