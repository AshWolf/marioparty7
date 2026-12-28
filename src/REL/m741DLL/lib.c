#include "REL/m741DLL.h"
#include "REL/m741DLL_vec.h"


/* ---- 3D sound (no RCS Id: the end of the game's own files) ---- */

M741_PANINFO lbl_1_data_1C0[16] = { { 48, 80, 1.2f } };
M741_VOLINFO lbl_1_data_280 = { 32, 110, 20000.0f, 100.0f };

static inline HU3D_CAMERA *M741_CameraGet(u16 mask)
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

static inline M741_PANINFO *M741_PanInfoGet(u16 mask)
{
    s32 i;
    M741_PANINFO *info = lbl_1_data_1C0;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            return info;
        }
    }
    return lbl_1_data_1C0;
}

static inline s32 M741_VolumeCalc(float dist)
{
    M741_VOLINFO *vol = &lbl_1_data_280;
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

static inline void M741_PanSet(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    s32 i;
    M741_PANINFO *info = lbl_1_data_1C0;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            info->panMin = panMin;
            info->panMax = panMax;
            info->aspect = aspect;
        }
    }
}

static inline float M741_Project(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M741_PANINFO *info)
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

static inline s16 M741_PanCalc(HuVecF *screen, M741_PANINFO *info)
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

static inline float M741_CameraDist(u16 mask, HuVecF *pos)
{
    HU3D_CAMERA *cam = M741_CameraGet(mask);
    HuVecF dir;
    PSVECSubtract(&cam->pos, pos, &dir);
    return PSVECMag(&dir);
}

/* Pan of a 3D position as seen from the first camera in mask. */
static inline s16 M741_PanGet(u16 mask, HuVecF *pos)
{
    M741_PANINFO *info = M741_PanInfoGet(mask);
    HU3D_CAMERA *cam = M741_CameraGet(mask);
    HuVecF screen;
    M741_Project(pos, &screen, cam, info);
    return M741_PanCalc(&screen, info);
}

HU3D_CAMERA *fn_1_B688(u16 mask)
{
    return M741_CameraGet(mask);
}

M741_PANINFO *fn_1_B6EC(u16 mask)
{
    return M741_PanInfoGet(mask);
}

float fn_1_B750(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M741_PANINFO *info)
{
    return M741_Project(pos, out, cam, info);
}

s32 fn_1_B8A4(float dist)
{
    return M741_VolumeCalc(dist);
}

s16 fn_1_B998(HuVecF *screen, M741_PANINFO *info)
{
    return M741_PanCalc(screen, info);
}

s32 fn_1_BA88(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_BAB0(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_BAD8(s32 volMin, s32 volMax, float distNear, float distFar)
{
    M741_VOLINFO *vol = &lbl_1_data_280;
    vol->volMin = volMin;
    vol->volMax = volMax;
    vol->distNear = distNear;
    vol->distFar = distFar;
}

void fn_1_BB04(void) { }

void fn_1_BB08(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    M741_PanSet(mask, panMin, panMax, aspect);
}

void fn_1_BB68(s32 layout)
{
    switch (layout) {
        case 0:
            M741_PanSet(1, 48, 80, 1.2f);
            break;
        case 1:
            M741_PanSet(3, 48, 80, 2.4f);
            break;
        case 2:
            M741_PanSet(1, 48, 64, 0.6f);
            M741_PanSet(2, 64, 80, 0.6f);
            break;
        case 3:
            M741_PanSet(5, 48, 64, 1.2f);
            M741_PanSet(10, 64, 80, 1.2f);
            break;
        case 4:
            M741_PanSet(1, 48, 56, 0.3f);
            M741_PanSet(2, 56, 64, 0.3f);
            M741_PanSet(4, 64, 72, 0.3f);
            M741_PanSet(8, 72, 80, 0.3f);
            break;
    }
}

s32 fn_1_BF90(u16 camMask, HuVecF *pos)
{
    return M741_VolumeCalc(M741_CameraDist(camMask, pos));
}

s16 fn_1_C114(u16 mask, HuVecF *pos)
{
    return M741_PanGet(mask, pos);
}

void fn_1_C3AC(u16 mask, HuVecF *pos, s32 *vol, s32 *pan)
{
    M741_PANINFO *info = M741_PanInfoGet(mask);
    HU3D_CAMERA *cam = M741_CameraGet(mask);
    HuVecF screen;
    float dist = M741_Project(pos, &screen, cam, info);
    *vol = (s16)M741_VolumeCalc(dist);
    *pan = M741_PanCalc(&screen, info);
}

s32 fn_1_C78C(u16 mask, s32 seId, HuVecF *pos)
{
    return HuAudFXPlayPan(seId, M741_PanGet(mask, pos));
}

void fn_1_CA4C(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    HuAudFXPlayDelayPan(seId, M741_PanGet(mask, pos), delay);
}

s32 fn_1_CD14(u16 mask, s32 seId, HuVecF *pos)
{
    M741_PANINFO *info = M741_PanInfoGet(mask);
    HU3D_CAMERA *cam = M741_CameraGet(mask);
    HuVecF screen;
    float dist = M741_Project(pos, &screen, cam, info);
    s32 vol = M741_VolumeCalc(dist);
    return HuAudFXPlayVolPan(seId, vol, M741_PanCalc(&screen, info));
}

void fn_1_D10C(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    M741_PANINFO *info = M741_PanInfoGet(mask);
    HU3D_CAMERA *cam = M741_CameraGet(mask);
    HuVecF screen;
    float dist = M741_Project(pos, &screen, cam, info);
    s32 vol = M741_VolumeCalc(dist);
    HuAudFXPlayDelayVolPan(seId, vol, M741_PanCalc(&screen, info), delay);
}

s16 fn_1_D50C(u16 mask, s32 seNo, HuVecF *pos)
{
    s16 pan = M741_PanGet(mask, pos);
    HuAudFXPanning(seNo, pan);
    return pan;
}

void fn_1_D7DC(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M741_PanGet(mask, pos));
}

BOOL fn_1_DA9C(u16 mask, s32 seNo, HuVecF *pos)
{
    return HuAudFXVolSet(seNo, M741_VolumeCalc(M741_CameraDist(mask, pos))) == 0;
}

void fn_1_DC3C(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoiceVolSet(charNo, M741_VolumeCalc(M741_CameraDist(mask, pos)));
}

void fn_1_DDD4(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M741_PanGet(mask, pos));
    CharModelVoiceVolSet(charNo, M741_VolumeCalc(M741_CameraDist(mask, pos)));
}

BOOL fn_1_E220(s32 seNo, s16 pitch)
{
    return HuAudFXPitchSet(seNo, pitch) == 0;
}

/* ---- Sprite animation cache: std::map<u32 dataNum, ANIMDATA *> ---- */

M741_TREE *lbl_1_bss_D0;


#define M741_TREE_PARENT(node) ((M741_TREENODE *)((node)->parentColor & ~1))
#define M741_TREE_RED(node) ((node)->parentColor & 1)
#define M741_TREE_END(tree) ((M741_TREENODE *)&(tree)->root)

static inline M741_TREE *M741_AnimCacheCreate(void)
{
    M741_TREE *tree = lbl_1_bss_D0;
    if (tree == NULL) {
        tree = fn_1_10D5C(sizeof(M741_TREE));
        if (tree) {
            u8 comp;
            u8 alloc;
            lbl_1_bss_D0 = tree;
            fn_1_10234(tree, &comp, &alloc);
        }
    }
    return tree;
}

static inline void M741_TreeClear(M741_TREE *tree)
{
    if (tree && tree->root) {
        fn_1_FDC8(tree, tree->root);
    }
}

static inline ANIMDATA *M741_AnimCacheGet(u32 dataNum)
{
    M741_TREE *tree = lbl_1_bss_D0;
    M741_TREENODE *it;
    ANIMDATA *anim;
    fn_1_FCBC(&it, tree, &dataNum);
    if (it != M741_TREE_END(tree)) {
        return it->value;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_FB94(tree, &dataNum)->value = anim;
    HuSprAnimLock(anim);
    return anim;
}

u16 lbl_1_bss_C8; /* cameras whose viewport keeps the screen shape */
u16 lbl_1_data_290 = 0xFFFF; /* cameras kept inside the safe area */
s32 lbl_1_data_294 = 2; /* overlap between viewports in pixels */
float lbl_1_data_298 = 1.2f; /* aspect ratio */
float lbl_1_data_29C[16] = {
    45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f,
    45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f,
}; /* each camera's last field of view */


static const s32 lbl_1_rodata_380 = 0;
static const s32 lbl_1_rodata_384 = 0;
static const s32 lbl_1_rodata_388 = 0;
static const s32 lbl_1_rodata_38C = 0;

static inline void M741_CameraFovSave(u16 mask)
{
    float fov;
    float near;
    float far;
    u16 bit = 1;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (mask & bit) {
            Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
            if (fov > 0.0f) {
                lbl_1_data_29C[i] = fov;
            }
        }
        bit <<= 1;
    }
}

static inline void M741_CameraAspectSet(u16 mask, float aspect)
{
    float fov;
    float near;
    float far;
    u16 bit = 1;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (mask & bit) {
            Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
            if (fov <= 0.0f) {
                fov = lbl_1_data_29C[i];
            }
            Hu3DCameraPerspectiveSet(bit, fov, near, far, aspect);
        }
        bit <<= 1;
    }
}

static inline void M741_CameraOff(u16 mask)
{
    M741_CameraFovSave(mask);
    Hu3DCameraViewportSet(mask, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(mask, 0, 0, 0, 0);
    Hu3DCameraKill(mask);
}

static inline float M741_FitAspect(float *x0, float *x1, float y0, float y1)
{
    float h = y1 - y0;
    float w = *x1 - *x0;

    if (480.0f * h > 640.0f * w) {
        w = 480.0f * h / 640.0f - w;
        *x0 -= w * 0.5f;
        *x1 += w * 0.5f;
        return lbl_1_data_298;
    }
    return fn_1_F048(h, w);
}

static inline void M741_Clamp(float *a, float *b, float max, float min)
{
    float lo = *a;
    float hi = *b;
    float minv = min;
    float maxv = max - min;
    float under = lo < minv ? minv - lo : 0.0f;
    float over = hi > maxv ? hi - maxv : 0.0f;
    float shift = under > over ? under : over;
    float c;

    lo = (lo < minv ? minv : (lo > maxv ? maxv : lo)) - shift;
    c = hi < minv ? minv : (hi > maxv ? maxv : hi);
    hi = shift + c;
    *a = lo;
    *b = hi;
}


void fn_1_E258(u16 mask)
{
    M741_CameraOff(mask);
}


void fn_1_E37C(u16 mask, float aspect)
{
    M741_CameraAspectSet(mask, aspect);
}


float fn_1_E448(float *x0, float *x1, float y0, float y1)
{
    return M741_FitAspect(x0, x1, y0, y1);
}


void fn_1_E55C(float *a, float *b, float max, float min)
{
    M741_Clamp(a, b, max, min);
}


void fn_1_E6F8(u16 mask, s32 x0, s32 x1, s32 y0, s32 y1)
{
    float w;
    float h;
    float fx0;
    float fx1;
    float fy0;
    float fy1;
    float aspect;

    if (x1 <= x0 || y1 <= y0 || x1 <= 0 || y1 <= 0 || x0 >= 640 || y0 >= 480) {
        M741_CameraOff(mask);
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
    aspect = lbl_1_data_298;
    if (lbl_1_data_290 & mask) {
        M741_Clamp(&fx0, &fx1, 640.0f, 17.777779f);
        M741_Clamp(&fy0, &fy1, 480.0f, 40.0f);
    }
    if (lbl_1_bss_C8 & mask) {
        aspect = M741_FitAspect(&fy0, &fy1, fx0, fx1);
    }
    Hu3DCameraViewportSet(mask, fx0, fy0, fx1 - fx0, fy1 - fy0, 0.0f, 1.0f);
    Hu3DCameraScissorSet(mask, x0, y0, w, h);
    M741_CameraAspectSet(mask, aspect);
}


void fn_1_EE7C(s32 layout)
{
    fn_1_F14C(2);
    switch (layout) {
        case 0:
            fn_1_EF7C(TRUE);
            fn_1_F038(2.057143f);
            fn_1_EFF4(1);
            fn_1_F014(2);
            break;
        case 1:
            fn_1_EF7C(TRUE);
            fn_1_F038(0.6333333f);
            fn_1_EFF4(1);
            fn_1_F014(2);
            break;
        case 2:
            fn_1_EF7C(TRUE);
            fn_1_F038(1.0857143f);
            fn_1_EFF4(1);
            fn_1_F014(14);
            break;
        case 3:
            fn_1_EF7C(FALSE);
            fn_1_F038(0.3f);
            fn_1_EFF4(1);
            fn_1_F014(14);
            break;
    }
}


void fn_1_EF7C(BOOL on)
{
    lbl_1_data_290 = on ? 0xFFFF : 0;
}


void fn_1_EFB8(BOOL on)
{
    lbl_1_bss_C8 = on ? 0xFFFF : 0;
}


void fn_1_EFF4(u16 mask)
{
    lbl_1_bss_C8 |= mask;
}


void fn_1_F014(u16 mask)
{
    lbl_1_bss_C8 &= ~mask;
}


void fn_1_F038(float aspect)
{
    lbl_1_data_298 = aspect;
}


float fn_1_F048(float h, float w)
{
    return (276480.0f * h) / (307200.0f * w);
}


void fn_1_F070(s32 *xs, s32 *ys, s32 nx, s32 ny)
{
    u16 bit = 1;
    s32 num = 0;
    s32 i;
    s32 j;

    for (j = 0; j < ny; j++) {
        for (i = 0; i < nx; i++) {
            fn_1_E6F8(bit, xs[i * 2], xs[i * 2 + 1], ys[j * 2], ys[j * 2 + 1]);
            if (++num >= 16) {
                return;
            }
            bit <<= 1;
        }
    }
}


void fn_1_F14C(s32 overlap)
{
    lbl_1_data_294 = overlap;
}


s32 fn_1_F15C(void)
{
    return lbl_1_data_294;
}


void fn_1_F16C(s32 x)
{
    s32 y = lbl_1_rodata_380;
    fn_1_F2BC(&x, &y, 1, 0);
}


void fn_1_F1B0(s32 y)
{
    s32 x = lbl_1_rodata_384;
    fn_1_F2BC(&x, &y, 0, 1);
}


void fn_1_F1F4(s32 x, s32 y)
{
    fn_1_F2BC(&x, &y, 1, 1);
}


void fn_1_F22C(s32 *xs, s32 nx)
{
    s32 y = lbl_1_rodata_388;
    fn_1_F2BC(xs, &y, nx, 0);
}


void fn_1_F274(s32 *ys, s32 ny)
{
    s32 x = lbl_1_rodata_38C;
    fn_1_F2BC(&x, ys, 0, ny);
}


void fn_1_F2BC(s32 *xs, s32 *ys, s32 nx, s32 ny)
{
    s32 cellsX[(16 + 1) * 2];
    s32 cellsY[(16 + 1) * 2];
    s32 *px = cellsX;
    s32 *py = cellsY;
    s32 lo = lbl_1_data_294 / 2;
    s32 hi = lbl_1_data_294 - lo;
    u16 bit;
    s32 num;
    s32 i;
    s32 j;

    *px++ = 0;
    for (i = 0; i < nx; i++) {
        *px++ = xs[i] - lo;
        *px++ = xs[i] + hi;
    }
    *px = 640;
    *py++ = 0;
    for (i = 0; i < ny; i++) {
        *py++ = ys[i] - lo;
        *py++ = ys[i] + hi;
    }
    *py = 480;
    bit = 1;
    num = 0;
    for (j = 0; j < ny + 1; j++) {
        for (i = 0; i < nx + 1; i++) {
            fn_1_E6F8(bit, cellsX[i * 2], cellsX[i * 2 + 1], cellsY[j * 2], cellsY[j * 2 + 1]);
            if (++num >= 16) {
                return;
            }
            bit <<= 1;
        }
    }
}




























M741_TREE *fn_1_F488(void)
{
    return M741_AnimCacheCreate();
}

M741_TREE *fn_1_F508(M741_TREE *tree, s16 del)
{
    if (tree) {
        M741_TreeClear(tree);
        if (del > 0) {
            fn_1_10E5C(tree);
        }
    }
    return tree;
}

void fn_1_F58C(void)
{
    M741_TREE *tree = lbl_1_bss_D0;
    if (tree) {
        M741_TreeClear(tree);
        if (tree) {
            lbl_1_bss_D0 = NULL;
        }
        fn_1_10E5C(tree);
    }
}

ANIMDATA *fn_1_F628(u32 dataNum)
{
    return M741_AnimCacheGet(dataNum);
}

M741_TREE *fn_1_F6E8(void)
{
    return M741_AnimCacheCreate();
}

void fn_1_F768(void)
{
    M741_TREE *tree = lbl_1_bss_D0;
    if (tree) {
        M741_TreeClear(tree);
        if (tree) {
            lbl_1_bss_D0 = NULL;
        }
        fn_1_10E5C(tree);
    }
}

void fn_1_F804(u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    while (dataNum != end) {
        M741_AnimCacheGet(*dataNum++);
    }
}

ANIMDATA *fn_1_F8F4(u32 dataNum)
{
    return M741_AnimCacheGet(dataNum);
}

void fn_1_F9D0(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT)
{
    ANIMDATA *anim = M741_AnimCacheGet(dataNum);
    s32 no;
    if (bmpNo < 0) {
        no = 0;
    }
    else if (bmpNo >= anim->bmpNum) {
        no = anim->bmpNum - 1;
    }
    else {
        no = bmpNo;
    }
    HuSprTexLoad(anim, no, texMapId, wrapS, wrapT, 1);
}

M741_TREE *fn_1_FB18(M741_TREE *tree, s16 del)
{
    if (tree) {
        M741_TreeClear(tree);
        if (del > 0) {
            fn_1_10E5C(tree);
        }
    }
    return tree;
}

/* operator[]: find the key or insert it with a NULL value. */
M741_TREEPAIR *fn_1_FB94(M741_TREE *tree, u32 *key)
{
    M741_TREENODE *found = NULL;
    M741_TREENODE *parent = M741_TREE_END(tree);
    M741_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M741_TREEPAIR pair;

    while (node) {
        parent = node;
        if (*key < node->key) {
            node = node->left;
            left = TRUE;
        }
        else {
            found = parent;
            node = node->right;
            left = FALSE;
            leftmost = FALSE;
        }
    }
    if (found == NULL || found->key < *key) {
        pair.key = *key;
        pair.value = NULL;
        return (M741_TREEPAIR *)&fn_1_10274(tree, parent, left, leftmost, &pair)->key;
    }
    return (M741_TREEPAIR *)&found->key;
}

/* find(): lower bound, then end() unless the keys are equal. */
void fn_1_FCBC(M741_TREENODE **result, M741_TREE *tree, u32 *key)
{
    M741_TREENODE *node = tree->root;
    M741_TREENODE *lower = M741_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M741_TREE_END(tree) || *key < lower->key) {
        *result = M741_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

void fn_1_10A0C(M741_TREE *tree);

/* Destroys a subtree (the target inlines two levels of the recursion). */
void fn_1_FDC8(M741_TREE *tree, M741_TREENODE *node)
{
    if (node->left) {
        fn_1_FDC8(tree, node->left);
    }
    if (node->right) {
        fn_1_FDC8(tree, node->right);
    }
    fn_1_10A38(fn_1_10230(tree), &node->key);
    fn_1_10A10(fn_1_10228(tree), node, 1);
}

void *fn_1_10228(M741_TREE *tree)
{
    return &tree->root;
}

void *fn_1_10230(M741_TREE *tree)
{
    return tree;
}

M741_TREE *fn_1_10234(M741_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M741_TREE_END(tree);
    return tree;
}

M741_TREENODE *fn_1_10274(M741_TREE *tree, M741_TREENODE *parent, u8 left, u8 leftmost, M741_TREEPAIR *pair)
{
    M741_TREENODE *node;
    if (tree->size > (u32)-2) {
        fprintf(M741_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_10D5C(sizeof(M741_TREENODE));
    if (node == NULL) {
        fprintf(M741_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    node->right = NULL;
    node->left = NULL;
    node->parentColor = (u32)parent | (node->parentColor & 1);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    tree->size++;
    fn_1_103DC(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* Red-black rebalance after an insert. */
void fn_1_103DC(M741_TREENODE *x, M741_TREENODE *root)
{
    M741_TREENODE *y;
    x->parentColor |= 1;
    while (x != root && M741_TREE_RED(M741_TREE_PARENT(x))) {
        M741_TREENODE *parent = M741_TREE_PARENT(x);
        M741_TREENODE *grand = M741_TREE_PARENT(parent);
        if (parent == grand->left) {
            y = grand->right;
            if (y && M741_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->right) {
                    x = parent;
                    fn_1_108E4(x, &root);
                }
                M741_TREE_PARENT(x)->parentColor &= ~1;
                M741_TREE_PARENT(M741_TREE_PARENT(x))->parentColor |= 1;
                fn_1_1081C(M741_TREE_PARENT(M741_TREE_PARENT(x)), &root);
            }
        }
        else {
            y = grand->left;
            if (y && M741_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->left) {
                    x = parent;
                    fn_1_1081C(x, &root);
                }
                M741_TREE_PARENT(x)->parentColor &= ~1;
                M741_TREE_PARENT(M741_TREE_PARENT(x))->parentColor |= 1;
                fn_1_108E4(M741_TREE_PARENT(M741_TREE_PARENT(x)), &root);
            }
        }
    }
    root->parentColor &= ~1;
}

/* Rotate right. */
void fn_1_1081C(M741_TREENODE *x, M741_TREENODE **root)
{
    M741_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M741_TREE_PARENT(x)->left) {
        M741_TREE_PARENT(x)->left = y;
    }
    else {
        M741_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* Rotate left. */
void fn_1_108E4(M741_TREENODE *x, M741_TREENODE **root)
{
    M741_TREENODE *y = x->right;
    if (*root == x) {
        *root = y;
    }
    x->right = y->left;
    if (y->left) {
        y->left->parentColor = (u32)x | (y->left->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M741_TREE_PARENT(x)->left) {
        M741_TREE_PARENT(x)->left = y;
    }
    else {
        M741_TREE_PARENT(x)->right = y;
    }
    y->left = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

M741_TREE *fn_1_109AC(M741_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_D0 = NULL;
        if (del > 0) {
            fn_1_10E5C(tree);
        }
    }
    return tree;
}

void fn_1_10A08(void *alloc) { }

void fn_1_10A0C(M741_TREE *tree) { }

void fn_1_10A10(void *alloc, M741_TREENODE *node, s32 num)
{
    fn_1_10E5C(node);
}

void fn_1_10A38(void *alloc, void *pair) { }

/* ---- heap.cpp ---- */

extern const s32 lbl_1_rodata_190; /* heap size (game rodata 0x190, 0x10000) */
const s32 lbl_1_rodata_3A0 = 1; /* heap kind */

M741_MEMMAN *lbl_1_bss_D8;


static inline void *M741_HeapAlloc(s32 size)
{
    void *ptr;
    switch (lbl_1_rodata_3A0) {
        case 0:
            ptr = HuMemDirectMallocNum(HEAP_HEAP, size, 0x10000000);
            break;
        default:
            ptr = HuMemDirectMallocNum(HEAP_MODEL, size, 0x10000000);
            break;
    }
    return ptr;
}

void *fn_1_10A3C(s32 size)
{
    return M741_HeapAlloc(size);
}

void fn_1_10AC0(void)
{
    if (lbl_1_bss_D8 == NULL) {
        s32 size = lbl_1_rodata_190;
        lbl_1_bss_D8 = fn_1_10FB8(M741_HeapAlloc(size), size);
    }
}

/* __register_global_object */
M741_DTORLINK *lbl_1_bss_E0;

void fn_1_10B8C(void *obj, void (*dtor)(void *, s32), M741_DTORLINK *link)
{
    link->next = lbl_1_bss_E0;
    link->dtor = dtor;
    link->obj = obj;
    lbl_1_bss_E0 = link;
}

/* __destroy_global_chain */
void fn_1_10BB4(void)
{
    M741_DTORLINK *link;
    while ((link = lbl_1_bss_E0) != NULL) {
        lbl_1_bss_E0 = link->next;
        link->dtor(link->obj, -1);
    }
}

/* ---- MSL pointer-to-member runtime (ptmf), as in m717 sub6 ---- */
#ifdef __MWERKS__
/* __ptmf_test: nonzero if the member pointer is set. */
asm s32 fn_1_10C14(register void *ptmf)
{
    nofralloc
    lwz r5, 0x0(r3)
    lwz r6, 0x4(r3)
    lwz r7, 0x8(r3)
    li r3, 1
    cmpwi r5, 0
    cmpwi cr6, r6, 0
    cmpwi cr7, r7, 0
    bnelr
    bnelr cr6
    bnelr cr7
    li r3, 0
    blr
}

/* __ptmf_cmpr: nonzero if the two member pointers differ. */
asm s32 fn_1_10C44(register void *a, register void *b)
{
    nofralloc
    lwz r5, 0x0(r3)
    lwz r6, 0x0(r4)
    lwz r7, 0x4(r3)
    lwz r8, 0x4(r4)
    lwz r9, 0x8(r3)
    lwz r10, 0x8(r4)
    li r3, 1
    cmpw r5, r6
    cmpw cr6, r7, r8
    cmpw cr7, r9, r10
    bnelr
    bnelr cr6
    bnelr cr7
    li r3, 0
    blr
}

/* __ptmf_scall: call through the member pointer in r12, object in r3. */
asm void fn_1_10C80(void)
{
    nofralloc
    lwz r0, 0x0(r12)
    lwz r11, 0x4(r12)
    lwz r12, 0x8(r12)
    cmpwi r11, 0
    add r3, r3, r0
    blt @call
    lwzx r12, r3, r12
    add r12, r12, r11
    lwz r0, 0x4(r12)
    lwz r12, 0x0(r12)
    add r3, r3, r0
@call:
    mtctr r12
    bctr
}

/* __ptmf_scall4: as above with the object in r4. */
asm void fn_1_10CB4(void)
{
    nofralloc
    lwz r0, 0x0(r12)
    lwz r11, 0x4(r12)
    lwz r12, 0x8(r12)
    cmpwi r11, 0
    add r4, r4, r0
    blt @call
    lwzx r12, r4, r12
    add r12, r12, r11
    lwz r0, 0x4(r12)
    lwz r12, 0x0(r12)
    add r4, r4, r0
@call:
    mtctr r12
    bctr
}

/* __ptmf_scall (new-style vtables), object in r3. */
asm void fn_1_10CE8(void)
{
    nofralloc
    lwz r0, 0x0(r12)
    lwz r11, 0x4(r12)
    lwz r12, 0x8(r12)
    add r3, r3, r0
    cmpwi r11, 0
    blt @call
    lwzx r12, r3, r12
    lwzx r12, r12, r11
@call:
    mtctr r12
    bctr
}

/* Same, object in r4. */
asm void fn_1_10D10(void)
{
    nofralloc
    lwz r0, 0x0(r12)
    lwz r11, 0x4(r12)
    lwz r12, 0x8(r12)
    add r4, r4, r0
    cmpwi r11, 0
    blt @call
    lwzx r12, r4, r12
    lwzx r12, r12, r11
@call:
    mtctr r12
    bctr
}

/* __ptmf_cast: copy a member pointer, adding a base-class offset to its this delta. */
asm void *fn_1_10D38(register s32 offset, register void *src, register void *dst)
{
    nofralloc
    lwz r0, 0x0(r4)
    add r0, r0, r3
    stw r0, 0x0(r5)
    lwz r0, 0x4(r4)
    stw r0, 0x4(r5)
    lwz r0, 0x8(r4)
    stw r0, 0x8(r5)
    mr r3, r5
    blr
}
#endif

/* ---- new.cpp: operator new / new[] / delete / delete[] on the engine heap ---- */

void *fn_1_10D5C(u32 size)
{
    void *ptr;
    if (lbl_1_bss_D8 == NULL) {
        fn_1_10AC0();
    }
    ptr = fn_1_111A8(lbl_1_bss_D8, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void *fn_1_10DDC(u32 size)
{
    void *ptr;
    if (lbl_1_bss_D8 == NULL) {
        fn_1_10AC0();
    }
    ptr = fn_1_111A8(lbl_1_bss_D8, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void fn_1_10E5C(void *ptr)
{
    if (!lbl_1_bss_D8) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_11008(lbl_1_bss_D8, ptr);
}

void fn_1_10EC0(void *ptr)
{
    if (!lbl_1_bss_D8) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_11008(lbl_1_bss_D8, ptr);
}

/* ---- heap.cpp: the block allocator ---- */

/* Takes size bytes from a free block, splitting it when 32 bytes or more are left. */
void *fn_1_10F24(M741_MEMMAN *man, M741_MEMBLOCK *block, s32 size)
{
    M741_MEMBLOCK *rest;
    s32 restSize;
    if (block == NULL) {
        return NULL;
    }
    restSize = block->size - size;
    if (restSize < 32) {
        block->size = -block->size;
        return block + 1;
    }
    rest = (M741_MEMBLOCK *)((u8 *)block + size);
    rest->next = block->next;
    rest->prev = block;
    block->next->prev = rest;
    block->next = rest;
    block->size = -size;
    rest->size = restSize;
    rest->freeNext = man->freeList;
    man->freeList = rest;
    man->freeNum++;
    return block + 1;
}

M741_MEMMAN *fn_1_10FB8(void *buf, s32 size)
{
    M741_MEMMAN *man = buf;
    fn_1_11130(man, man + 1, size - sizeof(M741_MEMMAN));
    return man;
}

void fn_1_11008(M741_MEMMAN *man, void *ptr)
{
    M741_MEMBLOCK *block;
    M741_MEMBLOCK *next;
    M741_MEMBLOCK *prev;
    if (ptr == NULL) {
        return;
    }
    block = (M741_MEMBLOCK *)ptr - 1;
    block->size = -block->size;
    block->freeNext = man->freeList;
    man->freeList = block;
    next = block->next;
    if (next->size > 0 && next > block) {
        block->size += next->size;
        block->next = next->next;
        next->next->prev = block;
        fn_1_110EC(man, next);
    }
    prev = block->prev;
    if (prev->size > 0 && prev < block) {
        prev->size += block->size;
        prev->next = block->next;
        prev->next->prev = prev;
        fn_1_110EC(man, block);
    }
}

/* Unlinks a block from the free list. */
void fn_1_110EC(M741_MEMMAN *man, M741_MEMBLOCK *block)
{
    M741_MEMBLOCK **link;
    man->freeNum--;
    for (link = &man->freeList; *link != block; link = &(*link)->freeNext) { }
    *link = block->freeNext;
}

void fn_1_11130(M741_MEMMAN *man, void *start, s32 size)
{
    M741_MEMBLOCK *first = (M741_MEMBLOCK *)(((u32)start + 31) & ~31);
    size = (size - ((u32)first - (u32)start)) & ~31;
    man->freeList = first;
    man->freeNum = 1;
    man->first = first;
    first->next = first;
    first->prev = first;
    first->size = size;
    first->freeNext = NULL;
}

void *fn_1_111A8(M741_MEMMAN *man, u32 size)
{
    size = ((size + 31) & ~31) + sizeof(M741_MEMBLOCK);
    return fn_1_10F24(man, fn_1_11210(man, size), size);
}

/* First fit: removes and returns the first free block of at least size bytes. */
M741_MEMBLOCK *fn_1_11210(M741_MEMMAN *man, u32 size)
{
    M741_MEMBLOCK **link = &man->freeList;
    while (*link) {
        M741_MEMBLOCK *block = *link;
        if (block->size >= size) {
            *link = block->freeNext;
            return block;
        }
        link = &block->freeNext;
    }
    return NULL;
}

/* ---- computer pad: a stick that turns toward a direction relative to the camera ---- */

const HuVecF lbl_1_rodata_984 = { 0.0f, 0.0f, 0.0f };

/* Turns the stick toward dir (seen from the pad's camera) at the given rate (0.1 to 1). */

/* Hands the stick and buttons to the minigame player, then lets the stick settle. */








/* The shortest signed step from one angle to another. */

/* ---- camera.cpp ---- */


/* Turns the view: pitch about the camera's right axis, then yaw about world Y. */
void fn_1_11268(M741_CAMERA *cam, float pitch, float yaw)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    Mtx pitchMtx;
    Mtx yawMtx;

    fn_1_1164C(cam, &right, &up, &back);
    PSMTXRotAxisRad(pitchMtx, &right, 0.017453292f * pitch);
    PSMTXRotRad(yawMtx, 'Y', 0.017453292f * yaw);
    PSMTXConcat(pitchMtx, yawMtx, rot);
    PSMTXMultVecSR(rot, &back, &back);
    PSMTXMultVecSR(rot, &up, &cam->up);
    PSVECSubtract(&cam->pos, &back, &cam->target);
}

/* Sets the pitch (degrees) about the camera's right axis. */
void fn_1_1132C(M741_CAMERA *cam, float pitch)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    float xx, zz;
    float len;

    fn_1_1164C(cam, &right, &up, &back);
    pitch = 0.017453292f * pitch;
    xx = back.x * back.x;
    zz = back.z * back.z;
    len = sqrtf(xx + zz);
    pitch = pitch - atan2(-back.y, len);
    PSMTXRotAxisRad(rot, &right, pitch);
    PSMTXMultVecSR(rot, &back, &back);
    PSMTXMultVecSR(rot, &up, &cam->up);
    PSVECSubtract(&cam->pos, &back, &cam->target);
}

/* Rolls the camera about its view direction. */
void fn_1_11584(M741_CAMERA *cam, float roll)
{
    HuVecF dir;
    Mtx rot;
    PSVECSubtract(&cam->target, &cam->pos, &dir);
    PSMTXRotAxisRad(rot, &dir, 0.017453292f * roll);
    PSMTXMultVec(rot, &cam->up, &cam->up);
}

/* Levels the camera: up becomes perpendicular to the right axis in the horizontal plane. */
void fn_1_115F0(M741_CAMERA *cam)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    fn_1_1164C(cam, &right, &up, &back);
    right.y = 0.0f;
    PSVECCrossProduct(&back, &right, &cam->up);
}

void fn_1_1164C(M741_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back)
{
    Mtx lookAt;
    C_MTXLookAt(lookAt, &cam->pos, &cam->up, &cam->target);
    right->x = lookAt[0][0];
    right->y = lookAt[0][1];
    right->z = lookAt[0][2];
    up->x = lookAt[1][0];
    up->y = lookAt[1][1];
    up->z = lookAt[1][2];
    back->x = lookAt[2][0];
    back->y = lookAt[2][1];
    back->z = lookAt[2][2];
}

void fn_1_116F4(M741_CAMERA *cam, Mtx out)
{
    C_MTXLookAt(out, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(out, out);
}


/* Moves the camera by a vector given in view space. */
void fn_1_11748(M741_CAMERA *cam, HuVecF *ofs)
{
    Mtx m;
    HuVecF world;
    C_MTXLookAt(m, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(m, m);
    PSMTXMultVecSR(m, ofs, &world);
    fn_1_117B0(cam, &world);
}

void fn_1_117B0(M741_CAMERA *cam, HuVecF *ofs)
{
    PSVECAdd(ofs, &cam->target, &cam->target);
    PSVECAdd(ofs, &cam->pos, &cam->pos);
}

void fn_1_11804(M741_CAMERA *cam)
{
    cam->up.x = 0.0f;
    cam->up.y = 1.0f;
    cam->up.z = 0.0f;
    cam->pos.x = 0.0f;
    cam->pos.y = 0.0f;
    cam->pos.z = 5000.0f;
    cam->target.x = 0.0f;
    cam->target.y = 0.0f;
    cam->target.z = 0.0f;
}

/* Moves the camera to pos, keeping the view direction. */
void fn_1_11898(M741_CAMERA *cam, HuVecF *pos)
{
    HuVecF ofs;
    PSVECSubtract(pos, &cam->pos, &ofs);
    cam->pos.x = pos->x;
    cam->pos.y = pos->y;
    cam->pos.z = pos->z;
    PSVECAdd(&cam->target, &ofs, &cam->target);
}

/* Moves the camera to the point t of the way from a to b, keeping the view direction. */
void fn_1_11904(M741_CAMERA *cam, HuVecF *a, HuVecF *b, float t)
{
    HuVecF va;
    HuVecF pos;
    HuVecF ofs;
    PSVECScale(a, &va, 1.0f - t);
    PSVECScale(b, &pos, t);
    PSVECAdd(&va, &pos, &pos);
    PSVECSubtract(&pos, &cam->pos, &ofs);
    cam->pos.x = pos.x;
    cam->pos.y = pos.y;
    cam->pos.z = pos.z;
    PSVECAdd(&cam->target, &ofs, &cam->target);
}

void fn_1_119BC(M741_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosSetV(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_119FC(M741_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_11A3C(M741_CAMERA *cam)
{
    Hu3DShadowPosSet(&cam->pos, &cam->up, &cam->target);
}

/* ---- camera_ut0.cpp ---- */


static inline void M741_CamFitInit(M741_CAMFIT *fit)
{
    fit->pts.cap = 0;
    fit->pts.size = 0;
    fit->pts.data = NULL;
    fit->rad.cap = 0;
    fit->rad.size = 0;
    fit->rad.data = NULL;
}

static inline void M741_CamFitKill(M741_CAMFIT *fit)
{
    if (fit->rad.data) {
        fn_1_10E5C(fit->rad.data);
    }
    fn_1_13A58(&fit->pts, 0);
}

/* Moves cam so that every target sphere fits in the view; returns the distance. */
float fn_1_11A74(M741_CAMERA *cam, M741_FITVIEW *view, M741_VECTOR *targets)
{
    M741_CAMFIT fit;
    float dist;
    M741_CamFitInit(&fit);
    fn_1_11E68(&fit, cam, view, targets);
    dist = fit.dist;
    M741_CamFitKill(&fit);
    return dist;
}

M741_CAMFIT *fn_1_11B40(M741_CAMFIT *fit, s16 del)
{
    if (fit) {
        if (&fit->rad && &fit->rad && &fit->rad && fit->rad.data) {
            fn_1_10E5C(fit->rad.data);
        }
        if (&fit->pts && &fit->pts) {
            fn_1_13A58(&fit->pts, 0);
        }
        if (del > 0) {
            fn_1_10E5C(fit);
        }
    }
    return fit;
}

M741_VECTOR *fn_1_11C0C(M741_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_10E5C(vec->data);
        }
        if (del > 0) {
            fn_1_10E5C(vec);
        }
    }
    return vec;
}

M741_VECTOR *fn_1_11CA0(M741_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_10E5C(vec->data);
        }
        if (del > 0) {
            fn_1_10E5C(vec);
        }
    }
    return vec;
}

/* As fn_1_11A74 for one target. */
float fn_1_11D2C(M741_CAMERA *cam, M741_FITVIEW *view, M741_FITTARGET *target)
{
    M741_VECTOR targets;
    M741_CAMFIT fit;
    float dist;
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_12C00(&targets, 1, &target);
    M741_CamFitInit(&fit);
    fn_1_11E68(&fit, cam, view, &targets);
    dist = fit.dist;
    M741_CamFitKill(&fit);
    if (targets.data) {
        fn_1_10E5C(targets.data);
    }
    return dist;
}









void fn_1_11E68(M741_CAMFIT *fit, M741_CAMERA *cam, M741_FITVIEW *view, M741_VECTOR *targets)
{
    if (fn_1_11EF8(fit, cam, targets) > 0) {
        fn_1_120C0(fit, view);
        fn_1_12260(fit);
        fn_1_12538(fit);
        fn_1_1260C(fit, view);
        fn_1_1291C(fit, cam);
    }
}

/* Collects the targets with a radius, in view space. */
s32 fn_1_11EF8(M741_CAMFIT *fit, M741_CAMERA *cam, M741_VECTOR *targets)
{
    s32 num = targets->size;
    s32 i;
    if (num <= 0) {
        return 0;
    }
    C_MTXLookAt(fit->view, &cam->pos, &cam->up, &cam->target);
    fn_1_139FC(&fit->pts);
    fit->rad.size = 0;
    fn_1_137D8(&fit->pts, num);
    fn_1_130B0(&fit->rad, num);
    for (i = 0; i < num; i++) {
        M741_FITTARGET *target = ((M741_FITTARGET **)targets->data)[i];
        float radius = target->radius;
        if (!(radius <= 0.0f)) {
            fn_1_131E4(&fit->pts, (HuVecF *)fit->pts.data + fit->pts.size, 1, &target->pos);
            fn_1_12CF8(&fit->rad, (u32 *)fit->rad.data + fit->rad.size, 1, (u32 *)&radius);
        }
    }
    num = fit->pts.size;
    if (num <= 0) {
        return 0;
    }
    if (num > 1) {
        PSMTXMultVecArraySR(fit->view, fit->pts.data, fit->pts.data, num);
    }
    else {
        PSMTXMultVecSR(fit->view, fit->pts.data, fit->pts.data);
    }
    return num;
}

void fn_1_120C0(M741_CAMFIT *fit, M741_FITVIEW *view)
{
    s32 num = fit->pts.size;
    HuVecF *pts = fit->pts.data;
    float *rad = fit->rad.data;
    s32 i;
    fit->minDepth = pts[0].z - rad[0];
    for (i = 1; i < num; i++) {
        float depth = ((HuVecF *)fit->pts.data)[i].z - ((float *)fit->rad.data)[i];
        fit->minDepth = (fit->minDepth < depth) ? fit->minDepth : depth;
    }
    fit->aspect = view->w / view->h;
    fit->tanHalf = tan(view->fov * 0.5f);
    fit->scaleX = fit->aspect * (fit->tanHalf * ((view->w - (view->left + view->right)) / view->w));
    fit->scaleY = fit->tanHalf * ((view->h - (view->top + view->bottom)) / view->h);
}

/* Bounds of the spheres projected onto the nearest depth. */
void fn_1_12260(M741_CAMFIT *fit)
{
    s32 num = fit->pts.size;
    s32 i;
    fit->minX = ((HuVecF *)fit->pts.data)[0].x;
    fit->maxX = ((HuVecF *)fit->pts.data)[0].x;
    fit->maxY = ((HuVecF *)fit->pts.data)[0].y;
    fit->minY = ((HuVecF *)fit->pts.data)[0].y;
    for (i = 0; i < num; i++) {
        HuVecF *pt = &((HuVecF *)fit->pts.data)[i];
        float dz = pt->z - fit->minDepth;
        float hx, hy, v;
        if (dz < 0.0f) {
            continue;
        }
        hx = fit->scaleX * dz + ((float *)fit->rad.data)[i];
        hy = fit->scaleY * dz + ((float *)fit->rad.data)[i];
        v = pt->x - hx;
        fit->minX = (fit->minX < v) ? fit->minX : v;
        v = pt->x + hx;
        fit->maxX = (fit->maxX > v) ? fit->maxX : v;
        v = pt->y + hy;
        fit->maxY = (fit->maxY > v) ? fit->maxY : v;
        v = pt->y - hy;
        fit->minY = (fit->minY < v) ? fit->minY : v;
    }
}

void fn_1_12538(M741_CAMFIT *fit)
{
    fit->halfW = (fit->maxX - fit->minX) * 0.5f / fit->scaleX;
    fit->halfH = (fit->maxY - fit->minY) * 0.5f / fit->scaleY;
    fit->dist = (fit->halfW > fit->halfH) ? fit->halfW : fit->halfH;
}

/* Widens the bounds to the view's aspect ratio and adds the margins. */
void fn_1_1260C(M741_CAMFIT *fit, M741_FITVIEW *view)
{
    float innerW = view->w - (view->left + view->right);
    float innerH = view->h - (view->top + view->bottom);
    float extra;
    float align;
    if (fit->halfW > fit->halfH) {
        fit->halfW = fit->maxX - fit->minX;
        fit->halfH = fit->halfW * (innerH / innerW);
        extra = fit->halfH - (fit->maxY - fit->minY);
        align = view->alignY;
        if (align < 0.0f) {
            align = 0.0f;
        }
        else if (align > 1.0f) {
            align = 1.0f;
        }
        fit->maxY = fit->maxY + (1.0 - align) * extra;
        fit->minY -= align * extra;
    }
    else if (fit->halfH > fit->halfW) {
        fit->halfH = fit->maxY - fit->minY;
        fit->halfW = fit->halfH * (innerW / innerH);
        extra = fit->halfW - (fit->maxX - fit->minX);
        align = view->alignX;
        if (align < 0.0f) {
            align = 0.0f;
        }
        else if (align > 1.0f) {
            align = 1.0f;
        }
        fit->minX -= align * extra;
        fit->maxX = fit->maxX + (1.0 - align) * extra;
    }
    fit->minX -= fit->halfW * (view->left / innerW);
    fit->maxX += fit->halfW * (view->right / innerW);
    fit->maxY += fit->halfH * (view->top / innerH);
    fit->minY -= fit->halfH * (view->bottom / innerH);
}

void fn_1_1291C(M741_CAMFIT *fit, M741_CAMERA *cam)
{
    cam->target.x = (fit->minX + fit->maxX) * 0.5f;
    cam->target.y = (fit->maxY + fit->minY) * 0.5f;
    cam->target.z = fit->minDepth;
    cam->pos.x = cam->target.x;
    cam->pos.y = cam->target.y;
    cam->pos.z = cam->target.z + fit->dist;
    PSMTXTranspose(fit->view, fit->view);
    PSMTXMultVecSR(fit->view, &cam->target, &cam->target);
    PSMTXMultVecSR(fit->view, &cam->pos, &cam->pos);
}

void fn_1_129E4(M741_FITVIEW *view)
{
    view->w = 576.0f;
    view->h = 480.0f;
    view->left = 16.0f;
    view->right = 16.0f;
    view->top = 40.0f;
    view->bottom = 40.0f;
    view->fov = 0.7853982f;
    view->alignX = 0.5f;
    view->alignY = 0.5f;
}

/* Applies the view's fov and aspect to a Hu3D camera. */
void fn_1_12A78(M741_FITVIEW *view, u16 bit)
{
    float fov;
    float near;
    float far;
    Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
    Hu3DCameraPerspectiveSet(bit, 57.29578f * view->fov, near, far, view->w / view->h);
}

/* Reads the fov of a Hu3D camera into the view (in radians). */
void fn_1_12AF0(M741_FITVIEW *view, u16 bit)
{
    float tmp;
    Hu3DCameraPerspectiveGet(bit, &view->fov, &tmp, &tmp);
    view->fov = 0.017453292f * view->fov;
}

M741_VECTOR *fn_1_12B48(M741_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_13A58(vec, 0);
        }
        if (del > 0) {
            fn_1_10E5C(vec);
        }
    }
    return vec;
}

M741_VECTOR *fn_1_12BA8(M741_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_13A58(vec, 0);
        if (del > 0) {
            fn_1_10E5C(vec);
        }
    }
    return vec;
}



/* from m727DLL/lib:fn_1_1033C */
void fn_1_12C00(M741_VECTOR *vec, s32 num, void *value)
{
    u32 *data;
    u32 *p;
    u32 n;

    if (num == 0) {
        return;
    }
    if ((u32)num > 0x3FFFFFFF) {
        fprintf(M741_STDERR, "vector length error\n");
        fn_800F6464();
    }
    data = fn_1_10D5C(num * 4);
    if (data == NULL) {
        fprintf(M741_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    vec->data = data;
    vec->size = num;
    vec->cap = num;
    for (n = num, p = vec->data; n != 0; n--) {
        *p++ = *(u32 *)value;
    }
}

/* from m727DLL/lib:fn_1_10434 */
void fn_1_12CF8(M741_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M741_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}

/* from m727DLL/lib:fn_1_107EC */
void fn_1_130B0(M741_VECTOR *vec, u32 num)
{
    M741_VectorReserve(vec, num, 4, 0x3FFFFFFF);
}

void fn_1_131E4(M741_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    M741_VectorInsert(vec, pos, num, value, sizeof(HuVecF), 0x15555555);
}

void fn_1_137D8(M741_VECTOR *vec, u32 num)
{
    M741_VectorReserve(vec, num, sizeof(HuVecF), 0x15555555);
}

void fn_1_139FC(M741_VECTOR *vec)
{
    vec->size = 0;
}

void *fn_1_13A58(M741_VECTOR *vec, s16 del)
{
    if (vec) {
        vec->size = 0;
        if (vec->data) {
            fn_1_10E5C(vec->data);
        }
        if (del > 0) {
            fn_1_10E5C(vec);
        }
    }
    return vec;
}

/* ---- camera_ut1.cpp ---- */

static inline void M741_CamFromQuat(M741_CAMERA *cam, HuVecF *pos, Quaternion *rot)
{
    Mtx m;
    PSMTXQuat(m, rot);
    cam->up.x = m[0][1];
    cam->up.y = m[1][1];
    cam->up.z = m[2][1];
    cam->pos.x = pos->x;
    cam->pos.y = pos->y;
    cam->pos.z = pos->z;
    cam->target.x = pos->x - m[0][2];
    cam->target.y = pos->y - m[1][2];
    cam->target.z = pos->z - m[2][2];
}

void fn_1_13AFC(M741_CAMERA *cam, M741_CAMQUAT *src)
{
    M741_CamFromQuat(cam, &src->pos, &src->rot);
}

void fn_1_13B9C(M741_CAMERA *cam, M741_CAMQUAT *dst)
{
    Mtx m;
    fn_1_116F4(cam, m);
    dst->pos.x = cam->pos.x;
    dst->pos.y = cam->pos.y;
    dst->pos.z = cam->pos.z;
    C_QUATMtx(&dst->rot, m);
}

/* Blends two cameras given as position and orientation. */
void fn_1_13C00(M741_CAMERA *cam, M741_CAMQUAT *a, M741_CAMQUAT *b, float t)
{
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    C_QUATSlerp(&a->rot, &b->rot, &rot, t);
    PSVECScale(&a->pos, &va, 1.0f - t);
    PSVECScale(&b->pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M741_CamFromQuat(cam, &pos, &rot);
}

/* Blends two look-at cameras. */
void fn_1_13D10(M741_CAMERA *cam, M741_CAMERA *a, M741_CAMERA *b, float t)
{
    Mtx m;
    M741_CAMQUAT qa;
    M741_CAMQUAT qb;
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    fn_1_116F4(a, m);
    qa.pos.x = a->pos.x;
    qa.pos.y = a->pos.y;
    qa.pos.z = a->pos.z;
    C_QUATMtx(&qa.rot, m);
    fn_1_116F4(b, m);
    qb.pos.x = b->pos.x;
    qb.pos.y = b->pos.y;
    qb.pos.z = b->pos.z;
    C_QUATMtx(&qb.rot, m);
    C_QUATSlerp(&qa.rot, &qb.rot, &rot, t);
    PSVECScale(&qa.pos, &va, 1.0f - t);
    PSVECScale(&qb.pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M741_CamFromQuat(cam, &pos, &rot);
}

/* ---- chara_motion.cpp ---- */


/* ---- tagged points (M741_TAGPT) ---- */
M741_TAGPT *lbl_1_bss_E8;

M741_TAGPT *fn_1_13E80(M741_TAGPT *pt, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    fn_1_142E8(pt);
    pt->v[3] = 1.0f;
    return pt;
}

M741_TAGPT *fn_1_13EF8(M741_TAGPT *pt, M741_TAGPT *src)
{
    fn_1_1406C(pt, src);
    fn_1_142E8(pt);
    return pt;
}

M741_TAGPT *fn_1_13F3C(M741_TAGPT *pt, float *v, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    pt->v[0] = v[0];
    pt->v[1] = v[1];
    pt->v[2] = v[2];
    pt->v[3] = v[3];
    fn_1_142E8(pt);
    return pt;
}

M741_TAGPT *fn_1_13FD0(M741_TAGPT *pt, HuVecF *v, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    pt->v[0] = v->x;
    pt->v[1] = v->y;
    pt->v[2] = v->z;
    fn_1_142E8(pt);
    pt->v[3] = 1.0f;
    return pt;
}

void fn_1_1406C(M741_TAGPT *pt, M741_TAGPT *src)
{
    pt->v[0] = src->v[0];
    pt->v[1] = src->v[1];
    pt->v[2] = src->v[2];
    pt->v[3] = src->v[3];
    pt->id = src->id;
    pt->flagA = src->flagA;
    pt->flagB = src->flagB;
}

void fn_1_140D4(M741_TAGPT *pt, float *v)
{
    pt->v[0] = v[0];
    pt->v[1] = v[1];
    pt->v[2] = v[2];
    pt->v[3] = v[3];
}

void fn_1_140F8(M741_TAGPT *pt, HuVecF *v)
{
    pt->v[0] = v->x;
    pt->v[1] = v->y;
    pt->v[2] = v->z;
}

M741_TAGPT *fn_1_14114(M741_TAGPT *pt, s16 del)
{
    if (pt != NULL) {
        fn_1_14308(pt);
        if (del > 0) {
            fn_1_10E5C(pt);
        }
    }
    return pt;
}

/* Every point with flag A and this id, appended to out. */
void fn_1_14168(M741_VECTOR *out, s32 id)
{
    M741_TAGPT *pt;
    for (pt = lbl_1_bss_E8; pt != NULL; pt = pt->next) {
        if (pt->flagA && pt->id == id) {
            fn_1_12CF8(out, (u32 *)out->data + out->size, 1, (u32 *)&pt);
        }
    }
}

/* Every point with flag B and this id, appended to out. */
void fn_1_14228(M741_VECTOR *out, s32 id)
{
    M741_TAGPT *pt;
    for (pt = lbl_1_bss_E8; pt != NULL; pt = pt->next) {
        if (pt->flagB && pt->id == id) {
            fn_1_12CF8(out, (u32 *)out->data + out->size, 1, (u32 *)&pt);
        }
    }
}

void fn_1_142E8(M741_TAGPT *pt)
{
    pt->next = lbl_1_bss_E8;
    lbl_1_bss_E8 = pt;
}

void fn_1_14308(M741_TAGPT *pt)
{
    M741_TAGPT **link = &lbl_1_bss_E8;
    while (*link != pt) {
        link = &(*link)->next;
    }
    *link = pt->next;
}

void fn_1_14344(M741_TAGPT *pt, s32 id)
{
    pt->id = id;
}

void fn_1_14354(M741_TAGPT *pt)
{
    pt->flagA = 0;
}

void fn_1_14368(M741_TAGPT *pt)
{
    pt->flagA = 1;
}

void fn_1_1437C(M741_TAGPT *pt)
{
    pt->flagB = 0;
}

void fn_1_14390(M741_TAGPT *pt)
{
    pt->flagB = 1;
}

void *lbl_1_data_3E8[8] = { NULL, NULL, NULL, NULL, fn_1_1471C, fn_1_14714, fn_1_1443C, fn_1_146B4 };

M741_CAMMOTION *fn_1_143A4(M741_CAMMOTION *cam, u32 dataNum, u16 camBit)
{
    cam->model.id = -1;
    fn_1_1B060(&cam->listener, 1002);
    cam->vtbl = lbl_1_data_3E8;
    cam->listener.vtbl = &lbl_1_data_3E8[2];
    cam->motion = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_144CC(cam, camBit);
    fn_1_1F678(&cam->model, 0x40000002);
    return cam;
}

M741_CAMMOTION *fn_1_1443C(M741_CAMMOTION *cam, s16 del)
{
    if (cam) {
        cam->vtbl = lbl_1_data_3E8;
        cam->listener.vtbl = &lbl_1_data_3E8[2];
        Hu3DMotionKill(cam->motion);
        fn_1_1B13C(&cam->listener, 0);
        if (cam) {
            fn_1_1F630(&cam->model, -1);
        }
        if (del > 0) {
            fn_1_10E5C(cam);
        }
    }
    return cam;
}

void fn_1_144CC(M741_CAMMOTION *cam, u16 camBit)
{
    fn_1_1F630(&cam->model, Hu3DModelCameraCreate(cam->motion, camBit));
    Hu3DCameraMotionStart(cam->model.id, camBit);
    fn_1_1FA0C(&cam->model, 0);
    fn_1_207D4(&cam->model, 1.0f, 1);
}

void fn_1_14558(M741_CAMMOTION *cam, u16 camBit)
{
    if (fn_1_14608(cam)) {
        Hu3DCameraMotionOn(cam->model.id, camBit);
    }
}

void fn_1_145B4(M741_CAMMOTION *cam)
{
    if (fn_1_14608(cam)) {
        Hu3DCameraMotionOff(cam->model.id);
    }
}

u8 fn_1_14608(M741_CAMMOTION *cam)
{
    return cam->model.id != -1;
}

/* Playback position from 0 to 1. */
float fn_1_1463C(M741_CAMMOTION *cam)
{
    float max;
    if (cam->model.id == -1) {
        return 0.0f;
    }
    max = fn_1_20738(&cam->model);
    return fn_1_2064C(&cam->model) / max;
}

/* Frees the camera model once the motion has ended. */
void fn_1_146B4(M741_CAMMOTION *cam)
{
    if (cam->model.id != -1 && fn_1_2097C(&cam->model)) {
        fn_1_1F630(&cam->model, -1);
    }
}

#ifdef __MWERKS__
asm void fn_1_14714(M741_LISTENER *listener)
{
    nofralloc
    subi r3, r3, 4
    b fn_1_146B4
}
#else
void fn_1_14714(M741_LISTENER *listener)
{
    fn_1_146B4((M741_CAMMOTION *)((u8 *)listener - 4));
}
#endif

#ifdef __MWERKS__
asm M741_CAMMOTION *fn_1_1471C(M741_LISTENER *listener, s16 del)
{
    nofralloc
    subi r3, r3, 4
    b fn_1_1443C
}
#else
M741_CAMMOTION *fn_1_1471C(M741_LISTENER *listener, s16 del)
{
    return fn_1_1443C((M741_CAMMOTION *)((u8 *)listener - 4), del);
}
#endif

M741_MODEL *fn_1_14724(M741_MODEL *model, s16 del)
{
    if (model) {
        fn_1_1F630(model, -1);
        if (del > 0) {
            fn_1_10E5C(model);
        }
    }
    return model;
}

static inline s16 M741_CharMotAdd(M741_CHARMODEL *chr, u32 dataNum)
{
    s16 motId = CharMotionCreate(chr->charNo, dataNum);
    M741_CHARMOT entry;
    entry.dataNum = dataNum;
    entry.motId = motId;
    fn_1_15214(&chr->motions, (M741_CHARMOT *)chr->motions.data + chr->motions.size, 1, &entry);
    CharMotionDataClose(chr->charNo);
    return motId;
}

char *lbl_1_data_C74[196] = {
    "c000m1_300", "c000m1_301", "c000m1_302", "c000m1_303", "c000m1_304", "c000m1_305",
    "c000m1_306", "c000m1_307", "c000m1_308", "c000m1_309", "c000m1_310", "c000m1_311",
    "c000m1_312", "c000m1_315", "c000m1_316", "c000m1_317", "c000m1_318", "c000m1_319",
    "c000m1_320", "c000m1_321", "c000m1_322", "c000m1_323", "c000m1_324", "c000m1_325",
    "c000m1_326", "c000m1_327", "c000m1_328", "c000m1_332", "c000m1_333", "c000m1_336",
    "c000m1_339", "c000m1_340", "c000m1_341", "c000m1_346", "c000m1_347", "c000m1_349",
    "c000m1_350", "c000m1_351", "c000m1_354", "c000m1_355", "c000m1_356", "c000m1_357",
    "c000m1_358", "c000m1_359", "c000m1_360", "c000m1_361", "c000m1_367", "c000m1_368",
    "c000m1_376", "c000m1_381", "c000m1_382", "c000m1_385", "c000m1_398", "c000m1_399",
    "c000m1_404", "c000m1_405", "c000m1_406", "c000m1_422", "c000m1_423", "c000m1_424",
    "c000m1_425", "c000m1_426", "c000m1_427", "c000m1_435", "c000m1_436", "c000m1_437",
    "c000m1_438", "c000m1_439", "c000m1_440", "c000m1_441", "c000m1_442", "c000m1_443",
    "c000m1_444", "c000m1_453", "c000m1_454", "c000m1_458", "c000m1_461", "c000m1_462",
    "c000m1_464", "c000m1_468", "c000m1_480", "c000m1_483", "c000m1_484", "c000m1_485",
    "c000m1_489", "c000m1_492", "c000m1_493", "c000m1_505", "c000m1_600", "c000m1_601",
    "c000m1_603", "c000m1_604", "c000m1_605", "c000m1_608", "c000m1_609", "c000m1_610",
    "c000m1_611", "c000m1_612", "c000m1_613", "c000m1_614", "c000m1_623", "c000m1_624",
    "c000m1_648", "c000m1_650", "c000m1_668", "c000m1_671", "c000m1_678", "c000m1_700",
    "c000m1_701", "c000m1_702", "c000m1_703", "c000m1_704", "c000m1_705", "c000m1_706",
    "c000m1_707", "c000m1_708", "c000m1_709", "c000m1_710", "c000m1_711", "c000m1_712",
    "c000m1_713", "c000m1_714", "c000m1_715", "c000m1_716", "c000m1_717", "c000m1_719",
    "c000m1_720", "c000m1_721", "c000m1_722", "c000m1_723", "c000m1_724", "c000m1_725",
    "c000m1_726", "c000m1_727", "c000m1_728", "c000m1_729", "c000m1_730", "c000m1_731",
    "c000m1_732", "c000m1_733", "c000m1_734", "c000m1_735", "c000m1_736", "c000m1_737",
    "c000m1_738", "c000m1_739", "c000m1_740", "c000m1_741", "c000m1_742", "c000m1_743",
    "c000m1_744", "c000m1_745", "c000m1_746", "c000m1_749", "c000m1_750", "c000m1_751",
    "c000m1_752", "c000m1_753", "c000m1_754", "c000m1_755", "c000m1_756", "c000m1_757",
    "c000m1_758", "c000m1_759", "c000m1_760", "c000m1_761", "c000m1_762", "c000m1_763",
    "c000m1_764", "c000m1_765", "c000m1_766", "c000m1_767", "c000m1_768", "c000m1_769",
    "c000m1_770", "c000m1_771", "c000m1_772", "c000m1_773", "c000m1_774", "c000m1_775",
    "c000m1_776", "c000m1_777", "c000m1_778", "c000m1_779", "c000m1_780", "c000m1_781",
    "c000m1_782", "c000m1_783", "c000m1_784", "c000m1_785", "c000m1_786", "c000m1_787",
    "c000m1_788", "c000m1_789", "c000m1_790", "c000m1_eye",
};

M741_CHARMODEL *fn_1_1477C(M741_CHARMODEL *chr, s32 charNo, s32 type)
{
    fn_1_1F3B8(&chr->model, charNo, type);
    chr->charNo = charNo;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    CharMotionDataClose(chr->charNo);
    return chr;
}


M741_VECTOR *fn_1_14808(M741_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_1584C(vec, 0);
        }
        if (del > 0) {
            fn_1_10E5C(vec);
        }
    }
    return vec;
}


M741_VECTOR *fn_1_14868(M741_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1584C(vec, 0);
        if (del > 0) {
            fn_1_10E5C(vec);
        }
    }
    return vec;
}


M741_CHARMODEL *fn_1_148C0(M741_CHARMODEL *chr)
{
    chr->model.id = -1;
    chr->charNo = -1;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    return chr;
}


M741_CHARMODEL *fn_1_14918(M741_CHARMODEL *chr, s16 del)
{
    if (chr) {
        M741_CHARMOTFUNC func;
        func.func = CharMotionKill;
        func.charNo = chr->charNo;
        fn_1_1519C(chr->motions.data, (M741_CHARMOT *)chr->motions.data + chr->motions.size, &func);
        CharMotionDataClose(chr->charNo);
        if (&chr->motions && &chr->motions) {
            fn_1_1584C(&chr->motions, 0);
        }
        if (chr && chr) {
            fn_1_1F630(&chr->model, -1);
        }
        if (del > 0) {
            fn_1_10E5C(chr);
        }
    }
    return chr;
}


void fn_1_14A2C(M741_CHARMODEL *chr, s16 id, s32 charNo)
{
    fn_1_1F630(&chr->model, id);
    chr->charNo = charNo;
}


void fn_1_14A70(M741_CHARMODEL *chr, u32 dataNum)
{
    M741_CharMotAdd(chr, dataNum);
}


void fn_1_14B00(M741_CHARMODEL *chr, u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    u32 *p;
    for (p = dataNum; p != end; p++) {
        M741_CharMotAdd(chr, *p);
    }
}


void fn_1_14BB8(M741_CHARMODEL *chr, u32 dataNum, u32 attr)
{
    s16 cur;
    s16 motId;
    if (CharMotionEndCheck(chr->charNo)) {
        cur = -1;
    }
    else {
        cur = Hu3DMotionIDGet(chr->model.id);
    }
    motId = fn_1_15008(chr, dataNum);
    if (motId != cur) {
        CharMotionSet(chr->charNo, motId);
        fn_1_1F6B0(&chr->model, (0x40000007 & ~attr) | 0x40000000);
        fn_1_1F678(&chr->model, attr & 0x40000007);
    }
}


void fn_1_14C88(M741_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr)
{
    s16 cur;
    s16 shiftId;
    s16 motId;
    if (CharMotionEndCheck(chr->charNo)) {
        cur = -1;
    }
    else {
        cur = Hu3DMotionIDGet(chr->model.id);
    }
    shiftId = CharMotionShiftIDGet(chr->charNo);
    if (shiftId >= 0) {
        cur = shiftId;
    }
    motId = fn_1_15008(chr, dataNum);
    if (motId != cur) {
        CharModelAttrSet(chr->charNo, 0x40000002);
        CharMotionShiftSet(chr->charNo, motId, shift, start, attr);
    }
}


void fn_1_14D78(M741_CHARMODEL *chr, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_15008(chr, dataNum), attr);
}


void fn_1_14DB4(M741_CHARMODEL *chr, float time)
{
    CharMotionTimeSet(chr->charNo, time);
}


float fn_1_14DF0(M741_CHARMODEL *chr)
{
    if (CharMotionShiftIDGet(chr->charNo) >= 0) {
        return CharMotionShiftTimeGet(chr->charNo) - 1.0f;
    }
    return CharMotionTimeGet(chr->charNo);
}


float fn_1_14E5C(M741_CHARMODEL *chr)
{
    return CharMotionMaxTimeGet(chr->charNo);
}


u8 fn_1_14E90(M741_CHARMODEL *chr)
{
    return CharMotionEndCheck(chr->charNo) != 0;
}


u32 fn_1_14ED4(M741_CHARMODEL *chr)
{
    return (u32)(s32)(s16)CharMotionShiftIDGet(chr->charNo) >> 31;
}


void fn_1_14F10(M741_CHARMODEL *chr, u32 dataNum)
{
    s16 id = chr->model.id;
    Hu3DMotionOverlaySet(id, fn_1_15008(chr, dataNum));
}


void fn_1_14F64(M741_CHARMODEL *chr)
{
    CharModelAttrReset(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 1);
}


void fn_1_14FAC(M741_CHARMODEL *chr)
{
    CharModelAttrSet(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 0);
}


u8 fn_1_14FF4(M741_CHARMOT *entry, u32 dataNum)
{
    return entry->dataNum == dataNum;
}


s16 fn_1_15008(M741_CHARMODEL *chr, u32 dataNum)
{
    M741_CHARMOT *begin = chr->motions.data;
    M741_CHARMOT *end = begin + chr->motions.size;
    M741_CHARMOT *it;
    for (it = begin; it != end; it++) {
        if (fn_1_14FF4(it, dataNum)) {
            break;
        }
    }
    if (it == end) {
        printf("****** Requested %s is not registered.\n", lbl_1_data_C74[dataNum & 0xFFFF]);
        M741_CharMotAdd(chr, dataNum);
        return ((M741_CHARMOT *)chr->motions.data)[chr->motions.size - 1].motId;
    }
    return it->motId;
}


void fn_1_1519C(M741_CHARMOT *begin, M741_CHARMOT *end, M741_CHARMOTFUNC *func)
{
    for (; begin != end; begin++) {
        func->func(func->charNo, begin->motId);
    }
}


void fn_1_15214(M741_VECTOR *vec, M741_CHARMOT *pos, s32 num, M741_CHARMOT *value)
{
    M741_VectorInsert(vec, pos, num, value, sizeof(M741_CHARMOT), 0x1FFFFFFF);
}


void *fn_1_1584C(M741_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_158D8(vec);
        if (vec->data) {
            fn_1_10E5C(vec->data);
        }
        if (del > 0) {
            fn_1_10E5C(vec);
        }
    }
    return vec;
}


void fn_1_158D8(M741_VECTOR *vec)
{
    vec->size = 0;
}


/* Motion id for a data number, loading it the first time it is asked for. */


/* ---- debug.cpp ---- */




void fn_1_15934(void) { }

void fn_1_15938(void) { }

M741_DEBUGCAM *fn_1_1593C(M741_DEBUGCAM *dbg)
{
    dbg->flag7 = 0;
    dbg->flag6 = 0;
    dbg->flag5 = 1;
    fn_1_11804(&dbg->cam);
    return dbg;
}

void fn_1_159A0(M741_DEBUGCAM *dbg, s32 a, s32 b) { }

M741_CAMERA *fn_1_159A4(M741_CAMERA *dst, M741_CAMERA *src)
{
    *dst = *src;
    return dst;
}

/* ---- event.cpp: CEventBroadcaster and its std::map / std::set / priority_queue code ---- */

M741_BROADCASTER *lbl_1_bss_F0;
void *lbl_1_bss_C;

/* CEventReceiver vtables: slot 3 is OnEvent, pure in the base. */
void *lbl_1_data_1020[4] = { NULL, NULL, fn_1_167D8, NULL };
void *lbl_1_data_1030[4] = { NULL, NULL, fn_1_19D94, NULL };


#define M741_SET_END(set) ((M741_TREENODE *)&(set)->root)
#define M741_SET_PARENT(node, parent) ((node)->parentColor = (u32)(parent) | ((node)->parentColor & 1))

static inline M741_TREENODE *M741_TreeMin(M741_TREENODE *node)
{
    while (node->left) {
        node = node->left;
    }
    return node;
}

/* In-order successor; the header (end) follows the last node. */
static inline M741_TREENODE *M741_TreeNext(M741_TREENODE *node)
{
    M741_TREENODE *parent;
    if (node->right) {
        return M741_TreeMin(node->right);
    }
    while (node != (parent = M741_TREE_PARENT(node))->left) {
        node = parent;
    }
    return parent;
}

/* Links a new node under parent and rebalances. */
static inline void M741_TreeLink(u32 *size, M741_TREENODE **rootp, M741_TREENODE **leftmostp, M741_TREENODE *parent, u8 left,
    u8 leftmost, M741_TREENODE *node)
{
    node->right = NULL;
    node->left = NULL;
    M741_SET_PARENT(node, parent);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    (*size)++;
    fn_1_103DC(node, *rootp);
    if (leftmost) {
        *leftmostp = node;
    }
}

static inline void M741_BroadcasterInit(M741_BROADCASTER *bc)
{
    u8 comp;
    u8 alloc;
    u8 qcomp;
    M741_VECTOR empty;
    fn_1_17B20(&bc->channels, &comp, &alloc);
    empty.cap = 0;
    empty.size = 0;
    empty.data = NULL;
    fn_1_1AA78(&bc->queue, &qcomp, &empty);
    fn_1_19FF4(&empty, 0);
    lbl_1_bss_F0 = bc;
    bc->frame = 0;
    bc->time = 0.0f;
}

M741_BROADCASTER *fn_1_15A04(M741_BROADCASTER *bc)
{
    M741_BroadcasterInit(bc);
    return bc;
}

M741_EVQUEUE *fn_1_15ABC(M741_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue && queue) {
            fn_1_19FF4(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_10E5C(queue);
        }
    }
    return queue;
}

M741_EVQUEUE *fn_1_15B24(M741_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue) {
            fn_1_19FF4(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_10E5C(queue);
        }
    }
    return queue;
}

M741_VECTOR *fn_1_15B84(M741_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_19FF4(vec, 0);
        if (del > 0) {
            fn_1_10E5C(vec);
        }
    }
    return vec;
}

M741_TREE *fn_1_15BDC(M741_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_171EC(map, (M741_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_10E5C(map);
        }
    }
    return map;
}

static inline void M741_BroadcasterKill(M741_BROADCASTER *bc)
{
    lbl_1_bss_F0 = NULL;
    if (&bc->queue && &bc->queue && &bc->queue) {
        fn_1_19FF4(&bc->queue.events, 0);
    }
    if (bc && bc && bc->channels.root) {
        fn_1_171EC(&bc->channels, (M741_CHNODE *)bc->channels.root);
    }
}

M741_BROADCASTER *fn_1_15C60(M741_BROADCASTER *bc, s16 del)
{
    if (bc) {
        M741_BroadcasterKill(bc);
        if (del > 0) {
            fn_1_10E5C(bc);
        }
    }
    return bc;
}

/* Subscribes value to channel ch, adding the channel the first time. */
void fn_1_15D2C(M741_TREE *map, s32 ch, void *value)
{
    M741_INSRESULT result;
    M741_CHNODE *it;
    fn_1_17028(&it, map, &ch);
    if (it == (M741_CHNODE *)M741_TREE_END(map)) {
        M741_SET set;
        M741_CHPAIR pair;
        M741_CHPAIR copy;
        M741_INSRESULT ins;
        u8 comp;
        u8 alloc;
        fn_1_18200(&set, &comp, &alloc);
        fn_1_19C5C(&pair, ch, &set);
        copy.ch = pair.ch;
        fn_1_180FC(&copy.set, &pair.set);
        fn_1_179CC(&ins, map, &copy);
        it = ins.node;
        if (copy.set.root) {
            fn_1_17B60(&copy.set, copy.set.root);
        }
        if (pair.set.root) {
            fn_1_17B60(&pair.set, pair.set.root);
        }
        if (set.root) {
            fn_1_17B60(&set, set.root);
        }
    }
    fn_1_17FC0(&result, &it->set, &value);
}

M741_CHPAIR *fn_1_15ED8(M741_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_17B60(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_10E5C(pair);
        }
    }
    return pair;
}

M741_CHPAIR *fn_1_15F6C(M741_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_17B60(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_10E5C(pair);
        }
    }
    return pair;
}

/* Unsubscribes value from every channel. */
void fn_1_16000(M741_TREE *map, void *value)
{
    M741_TREENODE *it = map->leftmost;
    M741_TREENODE *end = M741_TREE_END(map);
    while (it != end) {
        fn_1_16F8C(&((M741_CHNODE *)it)->set, &value);
        fn_1_17134(&it);
    }
}

void *fn_1_16090(void *owner)
{
    M741_BROADCASTER *bc;
    lbl_1_bss_C = owner;
    bc = fn_1_10D5C(sizeof(M741_BROADCASTER));
    if (bc) {
        M741_BroadcasterInit(bc);
    }
    return owner;
}

void *fn_1_16164(void *owner, s16 del)
{
    if (owner) {
        M741_BROADCASTER *bc = lbl_1_bss_F0;
        if (bc) {
            M741_BroadcasterKill(bc);
            fn_1_10E5C(bc);
        }
        if (owner) {
            lbl_1_bss_C = NULL;
        }
        if (del > 0) {
            fn_1_10E5C(owner);
        }
    }
    return owner;
}

/* Advances the clock one frame and delivers the queued messages that are due. */
void fn_1_16268(void)
{
    M741_BROADCASTER *bc = lbl_1_bss_F0;
    float time;
    if (bc) {
        bc->frame++;
        time = fn_1_17E4(bc->frame);
        bc->time = time;
        while (bc->queue.events.size) {
            M741_EVENT *event = bc->queue.events.data;
            if (event->time > time) {
                break;
            }
            fn_1_16338(bc, (M741_EVMSG *)event);
            fn_1_1A960(&bc->queue);
        }
    }
}

static inline void M741_Dispatch(M741_BROADCASTER *bc, M741_EVMSG *msg)
{
    M741_CHNODE *it;
    fn_1_17028(&it, &bc->channels, &msg->ch);
    if (it != (M741_CHNODE *)M741_TREE_END(&bc->channels) && it->set.size) {
        M741_EVFUNC func;
        M741_TREENODE *node;
        M741_TREENODE *end = M741_SET_END(&it->set);
        func.func = fn_1_16500;
        func.msg = msg;
        for (node = it->set.leftmost; node != end; fn_1_17134(&node)) {
            func.func((M741_EVRECV *)node->key, func.msg);
        }
    }
    else {
        printf("CEventBroadcaster::WARNING\nlistener not found in ch.%d\n", msg->ch);
    }
}

void fn_1_16338(M741_BROADCASTER *bc, M741_EVMSG *msg)
{
    M741_Dispatch(bc, msg);
}

u8 fn_1_16500(M741_EVRECV *recv, M741_EVMSG *msg)
{
    ((void (*)(M741_EVRECV *, M741_EVMSG *))recv->vtbl[3])(recv, msg);
    return 0;
}

static inline void M741_Send(M741_EVMSG *msg, float delay)
{
    M741_BROADCASTER *bc = lbl_1_bss_F0;
    if (bc) {
        if (delay > 0.0f) {
            M741_EVENT event;
            float time = bc->time + delay;
            event.ch = msg->ch;
            event.p1 = msg->p1;
            event.p2 = msg->p2;
            event.time = time;
            fn_1_1A9E4(&bc->queue, &event);
        }
        else {
            M741_Dispatch(bc, msg);
        }
    }
}

void fn_1_16540(M741_EVMSG *msg, float delay)
{
    M741_Send(msg, delay);
}

/* CEventReceiver ctor and dtor. */
M741_EVRECV *fn_1_167BC(M741_EVRECV *recv)
{
    recv->vtbl = lbl_1_data_1030;
    recv->vtbl = lbl_1_data_1020;
    return recv;
}

M741_EVRECV *fn_1_167D8(M741_EVRECV *recv, s16 del)
{
    if (recv) {
        M741_BROADCASTER *bc;
        recv->vtbl = lbl_1_data_1020;
        bc = lbl_1_bss_F0;
        if (bc) {
            fn_1_16000(&bc->channels, recv);
        }
        if (recv) {
            recv->vtbl = lbl_1_data_1030;
        }
        if (del > 0) {
            fn_1_10E5C(recv);
        }
    }
    return recv;
}

void fn_1_168C4(M741_EVRECV *recv, s32 ch)
{
    fn_1_15D2C(&lbl_1_bss_F0->channels, ch, recv);
}

void fn_1_16918(s32 ch, s32 p1, s32 p2, float delay)
{
    M741_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = p2;
    M741_Send(&msg, delay);
}

void fn_1_16BDC(s32 ch, s32 p1, float delay)
{
    M741_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = 0;
    M741_Send(&msg, delay);
}

M741_TREE *fn_1_16E94(M741_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_171EC(map, (M741_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_10E5C(map);
        }
    }
    return map;
}

M741_SET *fn_1_16F10(M741_SET *set, s16 del)
{
    if (set) {
        if (set->root) {
            fn_1_17B60(set, set->root);
        }
        if (del > 0) {
            fn_1_10E5C(set);
        }
    }
    return set;
}

/* set::erase(value): 1 if it was there. */
u8 fn_1_16F8C(M741_SET *set, void **value)
{
    M741_TREENODE *it;
    fn_1_18240(&it, set, value);
    if (it == M741_SET_END(set)) {
        return 0;
    }
    fn_1_18D40(set, &it);
    return 1;
}

/* map::find (signed keys). */
void fn_1_17028(M741_CHNODE **result, M741_TREE *map, s32 *ch)
{
    M741_CHNODE *node = (M741_CHNODE *)map->root;
    M741_CHNODE *lower = (M741_CHNODE *)M741_TREE_END(map);
    while (node) {
        if (!(node->ch < *ch)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == (M741_CHNODE *)M741_TREE_END(map) || *ch < lower->ch) {
        *result = (M741_CHNODE *)M741_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* iterator++ */
void fn_1_17134(M741_TREENODE **it)
{
    *it = M741_TreeNext(*it);
}

/* Destroys a channel subtree with its listener sets. */
void fn_1_171EC(M741_TREE *map, M741_CHNODE *node)
{
    if (node->left) {
        fn_1_171EC(map, node->left);
    }
    if (node->right) {
        fn_1_171EC(map, node->right);
    }
    fn_1_15ED8((M741_CHPAIR *)&node->ch, -1);
    fn_1_10E5C(node);
}

void *fn_1_179B4(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_179BC(void *tree)
{
    return tree;
}

void *fn_1_179C0(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_179C8(void *tree)
{
    return tree;
}

/* map::insert(pair) */
void fn_1_179CC(M741_INSRESULT *result, M741_TREE *map, void *pair)
{
    M741_CHPAIR *value = pair;
    M741_CHNODE *found = NULL;
    M741_CHNODE *parent = (M741_CHNODE *)M741_TREE_END(map);
    M741_CHNODE *node = (M741_CHNODE *)map->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    while (node) {
        parent = node;
        if (value->ch < node->ch) {
            node = node->left;
            left = TRUE;
        }
        else {
            found = parent;
            node = node->right;
            left = FALSE;
            leftmost = FALSE;
        }
    }
    if (found == NULL || found->ch < value->ch) {
        result->node = fn_1_18328(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void *fn_1_17B20(M741_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M741_TREE_END(map);
    return map;
}

void fn_1_17B60(M741_SET *set, M741_TREENODE *node)
{
    if (node->left) {
        fn_1_17B60(set, node->left);
    }
    if (node->right) {
        fn_1_17B60(set, node->right);
    }
    fn_1_10E5C(node);
}

/* set::insert(value) */
void fn_1_17FC0(M741_INSRESULT *result, M741_SET *set, void **value)
{
    M741_TREENODE *found = NULL;
    M741_TREENODE *parent = M741_SET_END(set);
    M741_TREENODE *node = set->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    while (node) {
        parent = node;
        if ((u32)*value < node->key) {
            node = node->left;
            left = TRUE;
        }
        else {
            found = parent;
            node = node->right;
            left = FALSE;
            leftmost = FALSE;
        }
    }
    if (found == NULL || found->key < (u32)*value) {
        result->node = fn_1_18468(set, parent, left, leftmost, value);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

/* set copy constructor */
M741_SET *fn_1_180FC(M741_SET *dst, M741_SET *src)
{
    dst->size = src->size;
    dst->root = src->root;
    dst->leftmost = src->leftmost;
    if (src->root) {
        dst->root = fn_1_185B4(dst, src->root);
        M741_SET_PARENT(dst->root, M741_SET_END(dst));
        dst->leftmost = M741_TreeMin(dst->root);
    }
    else {
        dst->leftmost = M741_SET_END(dst);
    }
    return dst;
}

void *fn_1_18200(M741_SET *set, u8 *comp, u8 *alloc)
{
    set->size = 0;
    set->root = NULL;
    set->leftmost = M741_SET_END(set);
    return set;
}

/* set::find */
void fn_1_18240(M741_TREENODE **result, M741_SET *set, void **value)
{
    M741_TREENODE *node = set->root;
    M741_TREENODE *lower = M741_SET_END(set);
    while (node) {
        if (!(node->key < (u32)*value)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M741_SET_END(set) || (u32)*value < lower->key) {
        *result = M741_SET_END(set);
    }
    else {
        *result = lower;
    }
}


M741_CHNODE *fn_1_18328(M741_TREE *map, M741_CHNODE *parent, u8 left, u8 leftmost, void *pair)
{
    M741_CHNODE *node;
    if (map->size > (u32)-2) {
        fprintf(M741_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_10D5C(sizeof(M741_CHNODE));
    if (node == NULL) {
        fprintf(M741_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    fn_1_19E80(&map->root, (M741_CHPAIR *)&node->ch, pair);
    M741_TreeLink(&map->size, &map->root, &map->leftmost, (M741_TREENODE *)parent, left, leftmost, (M741_TREENODE *)node);
    return node;
}

M741_TREENODE *fn_1_18468(M741_SET *set, M741_TREENODE *parent, u8 left, u8 leftmost, void **value)
{
    M741_TREENODE *node;
    if (set->size > (u32)-2) {
        fprintf(M741_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_10D5C(0x10);
    if (node == NULL) {
        fprintf(M741_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = (u32)*value;
    }
    M741_TreeLink(&set->size, &set->root, &set->leftmost, parent, left, leftmost, node);
    return node;
}

/* Copies a listener subtree. */
M741_TREENODE *fn_1_185B4(M741_SET *set, M741_TREENODE *src)
{
    M741_TREENODE *node = fn_1_10D5C(0x10);
    if (node == NULL) {
        fprintf(M741_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    node->right = NULL;
    node->left = NULL;
    node->key = src->key;
    node->parentColor = (node->parentColor & ~1) | (src->parentColor & 1);
    if (src->left) {
        node->left = fn_1_185B4(set, src->left);
        M741_SET_PARENT(node->left, node);
    }
    if (src->right) {
        node->right = fn_1_185B4(set, src->right);
        M741_SET_PARENT(node->right, node);
    }
    return node;
}

void fn_1_18CA4(u32 *parentColor, u8 red)
{
    if (red) {
        *parentColor |= 1;
    }
    else {
        *parentColor &= ~1;
    }
}

void fn_1_18CD0(M741_TREENODE *node, u8 red)
{
    if (red) {
        node->parentColor |= 1;
    }
    else {
        node->parentColor &= ~1;
    }
}

u8 fn_1_18CFC(M741_TREENODE *node)
{
    return (node->parentColor & 1) != 0;
}

void fn_1_18D2C(u32 *parentColor, M741_TREENODE *parent)
{
    *parentColor = (u32)parent | (*parentColor & 1);
}

/* set::erase(iterator) */
void fn_1_18D40(M741_SET *set, M741_TREENODE **it)
{
    M741_TREENODE *node = *it;
    if (*it == set->leftmost) {
        *it = M741_TreeNext(*it);
        set->leftmost = *it;
    }
    fn_1_18E7C(node, set->root);
    fn_1_10E5C(node);
    set->size--;
}

/* Unlinks z from the tree whose root is given and restores the red-black rules. */
void fn_1_18E7C(M741_TREENODE *z, M741_TREENODE *root)
{
    M741_TREENODE *y = z;
    M741_TREENODE *x;
    M741_TREENODE *xParent;
    M741_TREENODE *w;
    M741_TREENODE *zParent;
    u32 color;

    if (y->left == NULL) {
        x = y->right;
    }
    else if (y->right == NULL) {
        x = y->left;
    }
    else {
        y = M741_TreeMin(y->right);
        x = y->right;
    }
    zParent = M741_TREE_PARENT(z);
    if (y != z) {
        M741_SET_PARENT(z->left, y);
        y->left = z->left;
        if (y != z->right) {
            xParent = M741_TREE_PARENT(y);
            if (x) {
                M741_SET_PARENT(x, xParent);
            }
            xParent->left = x;
            y->right = z->right;
            M741_SET_PARENT(z->right, y);
        }
        else {
            xParent = y;
        }
        if (zParent->left == z) {
            zParent->left = y;
        }
        else {
            zParent->right = y;
        }
        if (root == z) {
            root = y;
        }
        color = y->parentColor & 1;
        y->parentColor = (u32)zParent | (z->parentColor & 1);
        z->parentColor = (z->parentColor & ~1) | color;
    }
    else {
        xParent = zParent;
        if (x) {
            M741_SET_PARENT(x, xParent);
        }
        if (zParent->left == z) {
            zParent->left = x;
        }
        else {
            zParent->right = x;
        }
        if (root == z) {
            root = x;
        }
    }
    if (M741_TREE_RED(z)) {
        return;
    }
    while (x != root && (x == NULL || !M741_TREE_RED(x))) {
        if (x == xParent->left) {
            w = xParent->right;
            if (M741_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_108E4(xParent, &root);
                w = xParent->right;
            }
            if ((w->left == NULL || !M741_TREE_RED(w->left)) && (w->right == NULL || !M741_TREE_RED(w->right))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M741_TREE_PARENT(xParent);
            }
            else {
                if (w->right == NULL || !M741_TREE_RED(w->right)) {
                    if (w->left) {
                        w->left->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_1081C(w, &root);
                    w = xParent->right;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->right) {
                    w->right->parentColor &= ~1;
                }
                fn_1_108E4(xParent, &root);
                break;
            }
        }
        else {
            w = xParent->left;
            if (M741_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_1081C(xParent, &root);
                w = xParent->left;
            }
            if ((w->right == NULL || !M741_TREE_RED(w->right)) && (w->left == NULL || !M741_TREE_RED(w->left))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M741_TREE_PARENT(xParent);
            }
            else {
                if (w->left == NULL || !M741_TREE_RED(w->left)) {
                    if (w->right) {
                        w->right->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_108E4(w, &root);
                    w = xParent->left;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->left) {
                    w->left->parentColor &= ~1;
                }
                fn_1_1081C(xParent, &root);
                break;
            }
        }
    }
    if (x) {
        x->parentColor &= ~1;
    }
}

void *fn_1_19C5C(void *pair, s32 ch, M741_SET *set)
{
    M741_CHPAIR *p = pair;
    p->ch = ch;
    fn_1_180FC(&p->set, set);
    return p;
}

M741_SET *fn_1_19CB4(M741_SET *set, s16 del)
{
    if (set) {
        if (set && set->root) {
            fn_1_17B60(set, set->root);
        }
        if (del > 0) {
            fn_1_10E5C(set);
        }
    }
    return set;
}

void *fn_1_19D38(void *owner, s16 del)
{
    if (owner) {
        lbl_1_bss_C = NULL;
        if (del > 0) {
            fn_1_10E5C(owner);
        }
    }
    return owner;
}

M741_EVRECV *fn_1_19D94(M741_EVRECV *recv, s16 del)
{
    if (recv) {
        recv->vtbl = lbl_1_data_1030;
        if (del > 0) {
            fn_1_10E5C(recv);
        }
    }
    return recv;
}


void fn_1_19DEC(void *alloc) { }
void fn_1_19DF0(void *alloc) { }
void fn_1_19DF4(void *alloc) { }
void fn_1_19DF8(void *alloc) { }
void fn_1_19DFC(void *alloc) { }

void fn_1_19E00(void *alloc, void *ptr)
{
    fn_1_10E5C(ptr);
}

void fn_1_19E28(void *alloc) { }

void fn_1_19E2C(void *alloc, void *ptr)
{
    fn_1_10E5C(ptr);
}

void fn_1_19E54(void *alloc, void *pair)
{
    fn_1_15ED8(pair, -1);
}


void fn_1_19E80(void *alloc, M741_CHPAIR *dst, M741_CHPAIR *src)
{
    if (dst) {
        fn_1_19ED4(dst, src);
    }
}


void *fn_1_19ED4(M741_CHPAIR *dst, M741_CHPAIR *src)
{
    dst->ch = src->ch;
    fn_1_19F20(&dst->set, &src->set);
    return dst;
}

M741_SET *fn_1_19F20(M741_SET *dst, M741_SET *src)
{
    fn_1_180FC(dst, src);
    return dst;
}

void fn_1_19F5C(void *alloc, u32 *ptr, u32 *value)
{
    if (ptr) {
        *ptr = *value;
    }
}

void *fn_1_19F90(void *alloc, u32 num)
{
    void *ptr = fn_1_10D5C(num * 16);
    if (ptr == NULL) {
        fprintf(M741_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    return ptr;
}


void *fn_1_19FF4(M741_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1A080(vec);
        if (vec->data) {
            fn_1_10E5C(vec->data);
        }
        if (del > 0) {
            fn_1_10E5C(vec);
        }
    }
    return vec;
}

void fn_1_1A080(M741_VECTOR *vec)
{
    vec->size = 0;
}

/* vector::assign(first, last) into an empty vector */
void fn_1_1A0DC(M741_VECTOR *vec, M741_EVENT *first, M741_EVENT *last, u8 *alloc)
{
    u32 num = last - first;
    if (num) {
        M741_EVENT *data;
        u32 i;
        if (num > 0x0FFFFFFF) {
            fprintf(M741_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_10D5C(num * sizeof(M741_EVENT));
        if (data == NULL) {
            fprintf(M741_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        vec->data = data;
        vec->cap = num;
        for (i = 0; i < num; i++) {
            data[i] = first[i];
        }
        vec->size = num;
    }
}

void fn_1_1A25C(M741_VECTOR *vec, M741_EVENT *pos, s32 num, M741_EVENT *value)
{
    M741_VectorInsert(vec, pos, num, value, sizeof(M741_EVENT), 0x0FFFFFFF);
}

/* priority_queue::pop */
void fn_1_1A960(M741_EVQUEUE *queue)
{
    u8 comp = queue->comp;
    M741_EVENT *data = queue->events.data;
    fn_1_1AC84(data, data + queue->events.size, &comp);
    queue->events.size--;
}

/* priority_queue::push */
void fn_1_1A9E4(M741_EVQUEUE *queue, M741_EVENT *event)
{
    u8 comp;
    M741_EVENT *data;
    fn_1_1A25C(&queue->events, (M741_EVENT *)queue->events.data + queue->events.size, 1, event);
    comp = queue->comp;
    data = queue->events.data;
    fn_1_1AB5C(data, data + queue->events.size, &comp);
}

M741_EVQUEUE *fn_1_1AA78(M741_EVQUEUE *queue, u8 *comp, M741_VECTOR *src)
{
    u8 alloc;
    u8 heapComp;
    M741_EVENT *data;
    queue->events.cap = 0;
    queue->events.size = 0;
    queue->events.data = NULL;
    data = src->data;
    fn_1_1A0DC(&queue->events, data, data + src->size, &alloc);
    queue->comp = *comp;
    heapComp = queue->comp;
    data = queue->events.data;
    fn_1_1ADA8(data, data + queue->events.size, &heapComp);
    return queue;
}

/* push_heap: the earliest time on top. */
void fn_1_1AB5C(M741_EVENT *first, M741_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 hole;
    s32 parent;
    M741_EVENT value;
    if (num < 2) {
        return;
    }
    hole = num - 1;
    parent = (hole - 1) / 2;
    if (first[parent].time > first[hole].time) {
        value = first[hole];
        do {
            first[hole] = first[parent];
            hole = parent;
            if (hole == 0) {
                break;
            }
            parent = (parent - 1) / 2;
        } while (first[parent].time > value.time);
        first[hole] = value;
    }
}

/* pop_heap */
void fn_1_1AC84(M741_EVENT *first, M741_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    M741_EVENT value;
    if (num < 2) {
        return;
    }
    last--;
    if (num == 2) {
        value = *first;
        *first = *last;
        *last = value;
    }
    else {
        num--;
        value = *last;
        *last = *first;
        fn_1_1AF30(first, num, 0, &value, comp);
    }
}

/* make_heap */
void fn_1_1ADA8(M741_EVENT *first, M741_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 parent;
    if (num < 2) {
        return;
    }
    for (parent = (num - 2) / 2;; parent--) {
        s32 child = 2 * parent + 2;
        M741_EVENT value;
        if (child == num || first[child].time > first[child - 1].time) {
            child--;
        }
        if (first[parent].time > first[child].time) {
            value = first[parent];
            first[parent] = first[child];
            fn_1_1AF30(first, num, child, &value, comp);
        }
        if (parent == 0) {
            break;
        }
    }
}

/* Sifts value down from hole. */
void fn_1_1AF30(M741_EVENT *first, s32 len, s32 hole, M741_EVENT *value, u8 *comp)
{
    s32 child = 2 * (hole + 1);
    while (child <= len) {
        if (child == len || first[child].time > first[child - 1].time) {
            child--;
        }
        if (!(value->time > first[child].time)) {
            break;
        }
        first[hole] = first[child];
        hole = child;
        child = 2 * (child + 1);
    }
    first[hole] = *value;
}

/* ---- game_object.cpp / game_object_man.cpp / linknode.cpp ---- */

M741_GOBJMAN *lbl_1_bss_68;


void *lbl_1_data_10B0[4] = { NULL, NULL, fn_1_1B13C, NULL };

void *fn_1_1B01C(void *a, void *b)
{
    return b;
}

void fn_1_1B024(char *msg)
{
    fprintf(M741_STDERR, msg);
    fn_800F6464();
}

/* CEventListener: a list node in the game object manager under its event id. */
M741_LISTENER *fn_1_1B060(M741_LISTENER *obj, s32 eventId)
{
    fn_1_1D5F4(&obj->node);
    obj->vtbl = lbl_1_data_10B0;
    obj->eventId = eventId;
    fn_1_1B4E4(lbl_1_bss_68, obj);
    return obj;
}

M741_LISTENER *fn_1_1B0E4(M741_LISTENER *obj, s16 del)
{
    if (obj) {
        fn_1_1D600(&obj->node, 0);
        if (del > 0) {
            fn_1_10E5C(obj);
        }
    }
    return obj;
}

M741_LISTENER *fn_1_1B13C(M741_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_10B0;
        if (obj) {
            fn_1_1D600(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_10E5C(obj);
        }
    }
    return obj;
}

M741_GOBJMAN *fn_1_1B1A8(M741_GOBJMAN *man)
{
    u8 comp[6];
    lbl_1_bss_68 = man;
    fn_1_1C99C(&man->lists, &comp[4], &comp[5]);
    fn_1_1CF9C(&man->pre, &comp[2], &comp[3]);
    fn_1_1CF9C(&man->post, &comp[0], &comp[1]);
    return man;
}

M741_TREE *fn_1_1B234(M741_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1C9DC(map, map->root);
        }
        if (del > 0) {
            fn_1_10E5C(map);
        }
    }
    return map;
}

/* Deletes every object still registered, then the lists and the hooks. */
M741_GOBJMAN *fn_1_1B2B8(M741_GOBJMAN *man, s16 del)
{
    if (man) {
        M741_TREENODE *it = man->lists.leftmost;
        M741_TREENODE *end = M741_TREE_END(&man->lists);
        while (it != end) {
            M741_LINKNODE *head = it->value;
            M741_LINKNODE *head2;
            while (!(head->next == head && head->next == head->prev)) {
                M741_LISTENER *obj = (M741_LISTENER *)head->prev;
                if (obj) {
                    ((void *(*)(M741_LISTENER *, s16))obj->vtbl[2])(obj, 1);
                }
            }
            head2 = it->value;
            if (head2) {
                fn_1_1D600(head2, 0);
                fn_1_10E5C(head2);
            }
            fn_1_17134(&it);
        }
        if (&man->post && &man->post && man->post.root) {
            fn_1_1C9DC(&man->post, man->post.root);
        }
        if (&man->pre && &man->pre && man->pre.root) {
            fn_1_1C9DC(&man->pre, man->pre.root);
        }
        if (man && man && man->lists.root) {
            fn_1_1C3DC(&man->lists, man->lists.root);
        }
        if (man) {
            lbl_1_bss_68 = NULL;
        }
        if (del > 0) {
            fn_1_10E5C(man);
        }
    }
    return man;
}

/* Adds obj to the list of its event id, making the list the first time. */
void fn_1_1B4E4(M741_GOBJMAN *man, M741_LISTENER *obj)
{
    M741_TREENODE *it;
    s32 id = obj->eventId;
    fn_1_1BF58(&it, &man->lists, &id);
    if (it == M741_TREE_END(&man->lists)) {
        M741_LINKNODE *head = fn_1_10D5C(sizeof(M741_LINKNODE));
        M741_TREEPAIR pair;
        M741_INSRESULT result;
        if (head) {
            fn_1_1D5F4(head);
        }
        pair.key = obj->eventId;
        pair.value = head;
        fn_1_1C848(&result, &man->lists, &pair);
        it = result.node;
    }
    fn_1_1D6B8(&obj->node, it->value);
}

void fn_1_1B5CC(M741_LINKNODE *node)
{
    M741_LISTENER *obj = (M741_LISTENER *)node;
    ((void (*)(M741_LISTENER *))obj->vtbl[3])(obj);
}

/* Runs one event id: its pre hook, every object's update, its post hook. */
void fn_1_1B600(M741_GOBJMAN *man, M741_TREEPAIR *pair)
{
    s32 id = pair->key;
    M741_TREENODE *it;
    if (fn_1_1BBB8(id)) {
        fn_1_1C2D0(&it, &man->pre, &id);
        if (it != M741_TREE_END(&man->pre)) {
            ((void (*)(void))fn_1_1C064(&man->pre, &id)->value)();
        }
        fn_1_1D444(pair->value, fn_1_1B5CC);
        fn_1_1C2D0(&it, &man->post, &id);
        if (it != M741_TREE_END(&man->post)) {
            ((void (*)(void))fn_1_1C064(&man->post, &id)->value)();
        }
    }
}

/* Runs every event id in order. */
void fn_1_1B76C(void)
{
    M741_GOBJMAN *man = lbl_1_bss_68;
    M741_TREENODE *it = man->lists.leftmost;
    M741_TREENODE *end = M741_TREE_END(&man->lists);
    while (it != end) {
        fn_1_1B600(man, (M741_TREEPAIR *)&it->key);
        fn_1_17134(&it);
    }
}

static inline void M741_HookSet(M741_TREE *map, s32 id, void (*func)(void))
{
    if (func == NULL) {
        fn_1_1C18C(map, &id);
    }
    else {
        M741_TREENODE *it;
        fn_1_1C2D0(&it, map, &id);
        if (it == M741_TREE_END(map)) {
            M741_TREEPAIR pair;
            M741_INSRESULT result;
            pair.key = id;
            pair.value = func;
            fn_1_1CE48(&result, map, &pair);
        }
        else {
            fn_1_1C064(map, &id)->value = func;
        }
    }
}

void fn_1_1B91C(s32 id, void (*func)(void))
{
    M741_HookSet(&lbl_1_bss_68->pre, id, func);
}

void fn_1_1BA24(s32 id, void (*func)(void))
{
    M741_HookSet(&lbl_1_bss_68->post, id, func);
}

static inline M741_LINKNODE *M741_ListGet(s32 id)
{
    M741_GOBJMAN *man = lbl_1_bss_68;
    M741_TREENODE *it;
    fn_1_1BF58(&it, &man->lists, &id);
    if (it == M741_TREE_END(&man->lists)) {
        return NULL;
    }
    return it->value;
}

M741_LINKNODE *fn_1_1BB2C(s32 id)
{
    return M741_ListGet(id);
}

/* Number of objects with the event id. */
s32 fn_1_1BBB8(s32 id)
{
    M741_LINKNODE *head = M741_ListGet(id);
    M741_LINKNODE *node;
    s32 num;
    if (head == NULL) {
        return 0;
    }
    num = 0;
    for (node = head->next; node != head; node = node->next) {
        num++;
    }
    return num;
}

/* Collects the objects with the event id into out. */
void fn_1_1BCAC(s32 id, M741_VECTOR *out)
{
    M741_LINKNODE *head;
    M741_LINKNODE *node;
    out->size = 0;
    head = M741_ListGet(id);
    if (head) {
        for (node = head->next; node != head; node = node->next) {
            fn_1_12CF8(out, (u32 *)out->data + out->size, 1, (u32 *)&node);
        }
    }
}

M741_TREE *fn_1_1BDDC(M741_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1C9DC(map, map->root);
        }
        if (del > 0) {
            fn_1_10E5C(map);
        }
    }
    return map;
}

M741_TREE *fn_1_1BE58(M741_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1C3DC(map, map->root);
        }
        if (del > 0) {
            fn_1_10E5C(map);
        }
    }
    return map;
}

M741_TREE *fn_1_1BEDC(M741_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1C3DC(map, map->root);
        }
        if (del > 0) {
            fn_1_10E5C(map);
        }
    }
    return map;
}

/* map<s32, ...>::find */
static inline void M741_MapFindS32(M741_TREENODE **result, M741_TREE *map, s32 *key)
{
    M741_TREENODE *node = map->root;
    M741_TREENODE *lower = M741_TREE_END(map);
    while (node) {
        if (!((s32)node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M741_TREE_END(map) || *key < (s32)lower->key) {
        *result = M741_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* map<s32, ...>::insert: the parent for a new key, or the node holding it. */
static inline M741_TREENODE *M741_MapInsertPosS32(M741_TREE *map, s32 key, M741_TREENODE **parentp, u8 *leftp, u8 *leftmostp)
{
    M741_TREENODE *found = NULL;
    M741_TREENODE *parent = M741_TREE_END(map);
    M741_TREENODE *node = map->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    while (node) {
        parent = node;
        if (key < (s32)node->key) {
            node = node->left;
            left = TRUE;
        }
        else {
            found = parent;
            node = node->right;
            left = FALSE;
            leftmost = FALSE;
        }
    }
    *parentp = parent;
    *leftp = left;
    *leftmostp = leftmost;
    if (found == NULL || (s32)found->key < key) {
        return NULL;
    }
    return found;
}

void fn_1_1BF58(M741_TREENODE **result, M741_TREE *map, s32 *key)
{
    M741_MapFindS32(result, map, key);
}

/* operator[] */
M741_TREEPAIR *fn_1_1C064(M741_TREE *map, s32 *key)
{
    M741_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M741_TREENODE *found = M741_MapInsertPosS32(map, *key, &parent, &left, &leftmost);
    if (found == NULL) {
        M741_TREEPAIR pair;
        pair.key = *key;
        pair.value = NULL;
        return (M741_TREEPAIR *)&fn_1_1D144(map, parent, left, leftmost, &pair)->key;
    }
    return (M741_TREEPAIR *)&found->key;
}

/* erase(key) */
u8 fn_1_1C18C(M741_TREE *map, s32 *key)
{
    M741_TREENODE *it;
    M741_MapFindS32(&it, map, key);
    if (it == M741_TREE_END(map)) {
        return 0;
    }
    fn_1_1D2AC(map, &it);
    return 1;
}

void fn_1_1C2D0(M741_TREENODE **result, M741_TREE *map, s32 *key)
{
    M741_MapFindS32(result, map, key);
}


void fn_1_1C3DC(M741_TREE *map, M741_TREENODE *node)
{
    if (node->left) {
        fn_1_1C3DC(map, node->left);
    }
    if (node->right) {
        fn_1_1C3DC(map, node->right);
    }
    fn_1_10E5C(node);
}

void *fn_1_1C83C(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1C844(void *tree)
{
    return tree;
}

void fn_1_1C848(M741_INSRESULT *result, M741_TREE *map, M741_TREEPAIR *pair)
{
    M741_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M741_TREENODE *found = M741_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1CFDC(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1C99C(M741_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M741_TREE_END(map);
}

void fn_1_1C9DC(M741_TREE *map, M741_TREENODE *node)
{
    if (node->left) {
        fn_1_1C9DC(map, node->left);
    }
    if (node->right) {
        fn_1_1C9DC(map, node->right);
    }
    fn_1_10E5C(node);
}

void *fn_1_1CE3C(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1CE44(void *tree)
{
    return tree;
}

void fn_1_1CE48(M741_INSRESULT *result, M741_TREE *map, M741_TREEPAIR *pair)
{
    M741_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M741_TREENODE *found = M741_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1D144(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1CF9C(M741_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M741_TREE_END(map);
}

static inline M741_TREENODE *M741_MapNodeNew(M741_TREE *map, M741_TREENODE *parent, u8 left, u8 leftmost, M741_TREEPAIR *pair)
{
    M741_TREENODE *node;
    if (map->size > (u32)-2) {
        fprintf(M741_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_10D5C(sizeof(M741_TREENODE));
    if (node == NULL) {
        fprintf(M741_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M741_TreeLink(&map->size, &map->root, &map->leftmost, parent, left, leftmost, node);
    return node;
}

M741_TREENODE *fn_1_1CFDC(M741_TREE *map, M741_TREENODE *parent, u8 left, u8 leftmost, M741_TREEPAIR *pair)
{
    return M741_MapNodeNew(map, parent, left, leftmost, pair);
}

M741_TREENODE *fn_1_1D144(M741_TREE *map, M741_TREENODE *parent, u8 left, u8 leftmost, M741_TREEPAIR *pair)
{
    return M741_MapNodeNew(map, parent, left, leftmost, pair);
}

/* erase(iterator) */
void fn_1_1D2AC(M741_TREE *map, M741_TREENODE **it)
{
    M741_TREENODE *node = *it;
    if (*it == map->leftmost) {
        *it = M741_TreeNext(*it);
        map->leftmost = *it;
    }
    fn_1_18E7C(node, map->root);
    fn_1_10E5C(node);
    map->size--;
}

void *fn_1_1D3E8(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_68 = NULL;
        if (del > 0) {
            fn_1_10E5C(obj);
        }
    }
    return obj;
}

/* Calls func on every node; each node is moved back to the list first, so func may unlink it. */
void fn_1_1D444(M741_LINKNODE *list, void (*func)(M741_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M741_LINKNODE tmp;
        fn_1_1D5F4(&tmp);
        fn_1_1D6E8(list, &tmp);
        while (!(tmp.next == &tmp && tmp.next == tmp.prev)) {
            M741_LINKNODE *node = tmp.next;
            fn_1_1D664(node);
            fn_1_1D6B8(node, list);
            func(node);
        }
        fn_1_1D600(&tmp, 0);
    }
}

M741_LINKNODE *fn_1_1D534(M741_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1D600(node, 0);
        if (del > 0) {
            fn_1_10E5C(node);
        }
    }
    return node;
}

void fn_1_1D58C(void *alloc) { }
void fn_1_1D590(void *alloc) { }
void fn_1_1D594(void *alloc) { }
void fn_1_1D598(void *alloc) { }

void fn_1_1D59C(void *alloc, void *ptr)
{
    fn_1_10E5C(ptr);
}

void fn_1_1D5C4(void *alloc) { }

void fn_1_1D5C8(void *alloc, void *ptr)
{
    fn_1_10E5C(ptr);
}





void fn_1_1D5F0(void *alloc) { }

void fn_1_1D5F4(M741_LINKNODE *node)
{
    node->next = node;
    node->prev = node;
}


M741_LINKNODE *fn_1_1D600(M741_LINKNODE *node, s16 del)
{
    if (node) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        if (del > 0) {
            fn_1_10E5C(node);
        }
    }
    return node;
}

void fn_1_1D664(M741_LINKNODE *node)
{
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = node;
    node->prev = node;
}

/* Links node right after head. */
void fn_1_1D688(M741_LINKNODE *node, M741_LINKNODE *head)
{
    node->prev = head;
    node->next = head->next;
    head->next->prev = node;
    head->next = node;
}

/* Links node right before head (the end of the list). */
void fn_1_1D6B8(M741_LINKNODE *node, M741_LINKNODE *head)
{
    node->next = head;
    node->prev = head->prev;
    head->prev->next = node;
    head->prev = node;
}

/* Moves every node of src to the end of dst. */
void fn_1_1D6E8(M741_LINKNODE *src, M741_LINKNODE *dst)
{
    if (!(src->next == src && src->next == src->prev)) {
        M741_LINKNODE *first = src->next;
        M741_LINKNODE *last = src->prev;
        src->next = src;
        src->prev = src;
        first->prev = dst->prev;
        last->next = dst;
        dst->prev->next = first;
        dst->prev = last;
    }
}


/* list::sort(comp) */
void fn_1_1D770(M741_LINKNODE *list, u8 (*comp)(M741_LINKNODE *, M741_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M741_LINKNODE *node;
        M741_LINKNODE *prev;
        list->prev->next = NULL;
        node = fn_1_1D828(comp, list->next);
        list->next = node;
        prev = list;
        while (node) {
            node->prev = prev;
            prev = node;
            node = node->next;
        }
        list->prev = prev;
        prev->next = list;
    }
}


/* Merge sort of a NULL-terminated chain. */
M741_LINKNODE *fn_1_1D828(u8 (*comp)(M741_LINKNODE *, M741_LINKNODE *), M741_LINKNODE *list)
{
    M741_LINKNODE *second;
    if (list == NULL) {
        return NULL;
    }
    if (list->next == NULL) {
        return list;
    }
    second = fn_1_1DED0(&list);
    list = fn_1_1D828(comp, list);
    second = fn_1_1D828(comp, second);
    return fn_1_1DF24(comp, list, second);
}

/* Splits the chain in half and returns the second half. */
M741_LINKNODE *fn_1_1DED0(M741_LINKNODE **list)
{
    M741_LINKNODE *fast = *list;
    M741_LINKNODE *second;
    if (fast) {
        fast = fast->next;
    }
    while (fast) {
        list = &(*list)->next;
        fast = fast->next;
        if (fast) {
            fast = fast->next;
        }
    }
    second = *list;
    *list = NULL;
    return second;
}

M741_LINKNODE *fn_1_1DF24(u8 (*comp)(M741_LINKNODE *, M741_LINKNODE *), M741_LINKNODE *a, M741_LINKNODE *b)
{
    M741_LINKNODE head;
    M741_LINKNODE *tail = &head;
    while (a && b) {
        if (comp(a, b)) {
            tail->next = a;
            tail = a;
            a = a->next;
        }
        else {
            tail->next = b;
            tail = b;
            b = b->next;
        }
    }
    if (a == NULL) {
        tail->next = b;
    }
    else {
        tail->next = a;
    }
    return head.next;
}


/* ---- minigame_core.cpp ---- */

extern M741_MGCORE *lbl_1_bss_10; /* game.c */
u8 lbl_1_bss_11C;
u8 lbl_1_bss_11D;
s32 lbl_1_bss_114;

M741_LISTENER *fn_1_1E2F0(M741_LISTENER *obj, s16 del);
void fn_1_1E2EC(void);
void *lbl_1_data_1128[6] = { NULL, NULL, fn_1_1E2F0, NULL, fn_1_1E2EC, NULL };
void *lbl_1_data_1140[6] = { NULL, NULL, fn_1_1E3E0, NULL, fn_1_1EE94, NULL };


#define M741_GW_MGNO (*(u16 *)((u8 *)&GwSystem + 0x40))

/* The minigame_core event list (as m756/m748). */
M741_DTORLINK lbl_1_bss_F8;
M741_LINKNODE lbl_1_bss_104;
s32 lbl_1_bss_10C;
M741_LINKNODE *fn_1_1E294(M741_LINKNODE *vec, s16 del);

static inline M741_LISTENER *M741_ListFirst(void)
{
    M741_LINKNODE *node = lbl_1_bss_104.prev;
    M741_LINKNODE *n = node;
    return (M741_LISTENER *)n;
}

/* from m727DLL/lib:fn_1_1B334 */
void fn_1_1DFD0(s32 ch)
{
    M741_LISTENER *it = M741_ListFirst();
    M741_LINKNODE *end = &lbl_1_bss_104;

    lbl_1_bss_10C = ch;
    while ((M741_LINKNODE *)it != end) {
        it->eventId |= 1 << ch;
        ((void (*)(M741_LISTENER *, s32))it->vtbl[3])(it, ch);
        {
            M741_LINKNODE *next = it->node.prev;
            it = (M741_LISTENER *)next;
        }
    }
}

/* from m727DLL/lib:fn_1_1B3CC */
BOOL fn_1_1E068(void)
{
    M741_LISTENER *it = M741_ListFirst();
    M741_LINKNODE *end = &lbl_1_bss_104;

    while ((M741_LINKNODE *)it != end) {
        s32 ch = lbl_1_bss_10C;
        if (it->eventId & (1 << ch)) {
            return FALSE;
        }
        {
            M741_LINKNODE *next = it->node.prev;
            it = (M741_LISTENER *)next;
        }
    }
    return TRUE;
}

/* from m727DLL/lib:fn_1_1B458 */
void fn_1_1E0F4(void)
{
    M741_LISTENER *it = M741_ListFirst();
    M741_LINKNODE *end = &lbl_1_bss_104;

    while ((M741_LINKNODE *)it != end) {
        ((void (*)(M741_LISTENER *))it->vtbl[4])(it);
        {
            M741_LINKNODE *next = it->node.prev;
            it = (M741_LISTENER *)next;
        }
    }
}

/* from m727DLL/lib:fn_1_1B4C8 */
void fn_1_1E164(void)
{
    while (!(lbl_1_bss_104.prev == &lbl_1_bss_104 && lbl_1_bss_104.prev == lbl_1_bss_104.next)) {
        M741_LINKNODE *node = lbl_1_bss_104.next;
        M741_LISTENER *last = (M741_LISTENER *)node;
        if (last) {
            last = ((M741_LISTENER * (*)(M741_LISTENER *, s16)) last->vtbl[2])(last, 1);
        }
    }
}

/* from m727DLL/lib:fn_1_1B590 */
s32 fn_1_1E22C(void)
{
    return lbl_1_bss_10C;
}

/* from m727DLL/lib:fn_1_1B5A0 */
void fn_1_1E23C(void)
{
    M741_LINKNODE *head = &lbl_1_bss_104;
    fn_1_1D5F4(head);
    fn_1_10B8C(head, (void (*)(void *, s32))fn_1_1E294, &lbl_1_bss_F8);
}

/* from m727DLL/lib:fn_1_1B5F8 */
M741_LINKNODE *fn_1_1E294(M741_LINKNODE *vec, s16 del)
{
    if (vec) {
        fn_1_1D600(vec, 0);
        if (del > 0) {
            fn_1_10E5C(vec);
        }
    }
    return vec;
}

/* from m727DLL/lib:fn_1_A89C */
void fn_1_1E2EC(void) { }

/* from m727DLL/lib:fn_1_1B654 */
M741_LISTENER *fn_1_1E2F0(M741_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_1128;
        if (obj) {
            fn_1_1D600(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_10E5C(obj);
        }
    }
    return obj;
}

M741_MGCORE *fn_1_1E35C(M741_MGCORE *core)
{
    s32 i;
    lbl_1_bss_10 = core;
    core->vtbl = lbl_1_data_1140;
    core->timer = 0;
    core->retVal = 1;
    fn_1_27B2C();
    for (i = 0; i < 8; i++) {
        core->players[i] = -1;
    }
    return core;
}

/* On a minigame that is not a 1-player one, the players listed as winners get unk32 = 10. */
M741_MGCORE *fn_1_1E3E0(M741_MGCORE *core, s16 del)
{
    if (core) {
        core->vtbl = lbl_1_data_1140;
        if (MgDataTbl[M741_GW_MGNO].type != 3) {
            M741_MGCORE *cur = lbl_1_bss_10;
            s32 i;
            for (i = 0; i < 8; i++) {
                s32 player = cur->players[i];
                if (player >= 0 && !_CheckFlag(0x10010)) {
                    GwPlayer[player].unk32 = 10;
                }
            }
        }
        if (core) {
            lbl_1_bss_10 = NULL;
        }
        if (del > 0) {
            fn_1_10E5C(core);
        }
    }
    return core;
}

void fn_1_1E4E8(M741_MGCORE *core, s32 objMax, s32 prio)
{
    OMOBJMAN *objman = omInitObjMan(objMax, prio);
    omGameSysInit(objman);
    ((void (*)(M741_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_1E5E8);
}

void fn_1_1E56C(M741_MGCORE *core)
{
    OMOBJMAN *objman = MgActorObjectSetup();
    ((void (*)(M741_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_1E5E8);
}

/* Leave the music playing on exit. */
void fn_1_1E5D4(void)
{
    lbl_1_bss_11D = 1;
}

void fn_1_1E5E8(OMOBJ *obj)
{
    if (omSysExitReq && !WipeCheckEnd()) {
        fn_1_1ECA4();
        if (!lbl_1_bss_11D) {
            HuAudFadeOut(1000);
        }
        obj->objFunc = fn_1_1E6F8;
    }
    else {
        fn_1_1E68C(lbl_1_bss_10);
    }
}

static inline u8 M741_CoreUpdate(M741_MGCORE *core)
{
    u8 done;
    ((void (*)(M741_MGCORE *))core->vtbl[4])(core);
    done = FALSE;
    if (core->timer > 0 && --core->timer == 0) {
        done = TRUE;
    }
    return done;
}

u8 fn_1_1E68C(M741_MGCORE *core)
{
    return M741_CoreUpdate(core);
}

void fn_1_1E6F8(OMOBJ *obj)
{
    M741_MGCORE *core = lbl_1_bss_10;
    if (WipeCheckEnd()) {
        M741_CoreUpdate(core);
    }
    else {
        s32 ret;
        ((void (*)(M741_MGCORE *))core->vtbl[5])(core);
        if (core) {
            ((void *(*)(M741_MGCORE *, s16))core->vtbl[2])(core, 1);
        }
        CharModelKill(-1);
        if (!lbl_1_bss_11C) {
            ret = 1;
        }
        else {
            ret = core->retVal;
        }
        omOvlReturnEx(ret, 1);
    }
}

/* Adds a winner. */
void fn_1_1E7F4(s32 player)
{
    s32 *players = lbl_1_bss_10->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (players[i] < 0) {
            players[i] = player;
            break;
        }
    }
}

BOOL fn_1_1E868(s32 player)
{
    s32 *players = lbl_1_bss_10->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (player == players[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_1E8DC(void)
{
    M741_MGCORE *core = lbl_1_bss_10;
    core->gmesId = GMesCreate(2, 0);
}

void fn_1_1E93C(void)
{
    M741_MGCORE *core = lbl_1_bss_10;
    core->gmesId = GMesCreate(2, 1);
}

u8 fn_1_1E99C(void)
{
    M741_MGCORE *core = lbl_1_bss_10;
    BOOL done = FALSE;
    if (!GMesStatGet(-1) && core->timer == 0) {
        done = TRUE;
    }
    return done;
}

/* Shows the winners, sorted by team then by player. */
void fn_1_1EA18(void)
{
    M741_MGCORE *core = lbl_1_bss_10;
    s32 *players;
    s32 num;
    s32 i;
    s32 j;
    s32 charNo[8];
    core->timer = lbl_1_bss_114;
    players = core->players;
    for (num = 0; num < 8; num++) {
        if (players[num] < 0) {
            break;
        }
        players[num] = players[num] | (GwPlayerConf[players[num]].grpNo << 16);
    }
    if (num == 0) {
        GMesCreate(2, 2);
        return;
    }
    for (i = 1; i < num; i++) {
        for (j = i; j >= 1 && players[j - 1] > players[j]; j--) {
            s32 tmp = players[j - 1];
            players[j - 1] = players[j];
            players[j] = tmp;
        }
    }
    for (i = 0; i < num; i++) {
        players[i] &= 0xFFFF;
    }
    for (i = 0; i < 8; i++) {
        if (players[i] < 0) {
            charNo[i] = -1;
        }
        else {
            charNo[i] = GwPlayerConf[players[i]].charNo;
        }
    }
    GMesCreate(4, 3, charNo[0], charNo[1], charNo[2], charNo[3], charNo[4], charNo[5], charNo[6], charNo[7]);
}

void fn_1_1EBF8(s32 mes)
{
    if (!_CheckFlag(0x10010)) {
        M741_MGCORE *core = lbl_1_bss_10;
        core->gmesId = GMesCreate(14, mes);
        HuAudJinglePlay(0x67);
    }
}

void fn_1_1EC78(void)
{
    WipeCreate(1, 5, 60);
}

void fn_1_1ECA4(void)
{
    WipeCreate(2, 0, 60);
}

void fn_1_1ECD0(void)
{
    lbl_1_bss_11C = 1;
    omSysExitReq = 1;
}

void fn_1_1ECF4(void) { }

/* Fades out to black and waits on the thread. */
void fn_1_1ECF8(M741_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0, 60);
    while (WipeCheckEnd()) {
        fn_1_27D00(thread, 0);
    }
}

void fn_1_1ED58(M741_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(1, 5, 60);
    while (WipeCheckEnd()) {
        fn_1_27D00(thread, 0);
    }
}

void *fn_1_1EDB8(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_10 = NULL;
        if (del > 0) {
            fn_1_10E5C(obj);
        }
    }
    return obj;
}


s32 lbl_1_bss_110;
s32 lbl_1_bss_118;

void fn_1_1EE14(void)
{
    lbl_1_bss_110 = fn_1_F4(2);
    lbl_1_bss_114 = fn_1_E0(3.5);
    lbl_1_bss_118 = fn_1_E0(3.5);
}

void fn_1_1EE94(M741_MGCORE *core) { }

/* ---- textures built from an ANIMDATA's bitmaps (one bitmap per mip level) ---- */
/* Empty iterator-tag objects of the byte vector's range insert. */

u8 lbl_1_bss_120;
u8 lbl_1_bss_121;

/* Applies the global model attributes (no shadow, no fog) to a new model. */
static inline void M741_ModelAttrInit(M741_MODEL *model)
{
    if (lbl_1_bss_120) {
        fn_1_1F678(model, 0x4000);
    }
    if (lbl_1_bss_121) {
        fn_1_1F678(model, 0x40000040);
        fn_1_1F678(model, 0x40000001);
    }
}

#define M741_DEG2ANG 182.04444444444445
#define M741_ANG2DEG 0.0054931640625

static inline s32 M741_AngWrap(s32 ang)
{
    return (s32)(u16)(ang - 0x8000) - 0x8000;
}

static inline float M741_AngToDeg(s32 ang)
{
    return M741_ANG2DEG * ang;
}

static inline s32 M741_DegToAng(float rad)
{
    return (s32)(M741_DEG2ANG * rad);
}

/* from m727DLL/lib:fn_1_1C1FC */
float fn_1_1EE98(float a, float b)
{
    s32 angA = M741_DegToAng(a);
    s32 angB = M741_DegToAng(b);
    s32 diff = M741_AngWrap(angA - angB);
    return M741_AngToDeg(diff);
}

/* from m727DLL/lib:fn_1_1C2B4 */
float fn_1_1EF50(float a, float b, float max)
{
    s32 angA = M741_DegToAng(a);
    s32 angB = M741_DegToAng(b);
    float diff = M741_AngToDeg(M741_AngWrap(angA - angB));
    float out;
    if (diff < -max) {
        out = -max;
    }
    else if (diff > max) {
        out = max;
    }
    else {
        out = diff;
    }
    return out;
}

void fn_1_1F0B4(M741_MODEL *model)
{
    M741_ModelAttrInit(model);
}

M741_MODEL *fn_1_1F130(M741_MODEL *model, void *data)
{
    model->id = Hu3DModelCreate(data);
    M741_ModelAttrInit(model);
    return model;
}


M741_MODEL *fn_1_1F1CC(M741_MODEL *model, u32 dataNum)
{
    model->id = -1;
    fn_1_1F210(model, dataNum);
    return model;
}

void fn_1_1F210(M741_MODEL *model, u32 dataNum)
{
    fn_1_1F630(model, Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, 2)));
    M741_ModelAttrInit(model);
}

M741_MODEL *fn_1_1F2B0(M741_MODEL *model, HU3D_MODEL_HOOK func)
{
    model->id = Hu3DHookFuncCreate(func);
    M741_ModelAttrInit(model);
    return model;
}

/* Character model flag by model type. */
s32 fn_1_1F34C(s32 type)
{
    s32 flag = 0;
    switch (type) {
        case 0:
            flag = 1;
            break;
        case 1:
            flag = 2;
            break;
        case 2:
            flag = 4;
            break;
        case 3:
            flag = 8;
            break;
        case 4:
            flag = 16;
            break;
    }
    return flag;
}

M741_MODEL *fn_1_1F3B8(M741_MODEL *model, s32 charNo, s32 type)
{
    s32 flag = 0;
    switch (type) {
        case 0:
            flag = 1;
            break;
        case 1:
            flag = 2;
            break;
        case 2:
            flag = 4;
            break;
        case 3:
            flag = 8;
            break;
        case 4:
            flag = 16;
            break;
    }
    model->id = CharModelCreate(charNo, flag);
    M741_ModelAttrInit(model);
    return model;
}

M741_MODEL *fn_1_1F4CC(M741_MODEL *model, M741_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M741_ModelAttrInit(model);
    return model;
}

M741_MODEL *fn_1_1F57C(M741_MODEL *model, M741_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M741_ModelAttrInit(model);
    return model;
}

void fn_1_1F630(M741_MODEL *model, s16 id)
{
    if (model->id >= 0) {
        Hu3DModelKill(model->id);
    }
    model->id = id;
}

void fn_1_1F678(M741_MODEL *model, u32 attr)
{
    Hu3DModelAttrSet(model->id, attr);
}

void fn_1_1F6B0(M741_MODEL *model, u32 attr)
{
    Hu3DModelAttrReset(model->id, attr);
}

u32 fn_1_1F6E8(M741_MODEL *model)
{
    return Hu3DModelAttrGet(model->id);
}

void fn_1_1F71C(M741_MODEL *model, M741_XFORMOBJ *obj)
{
    s16 id = model->id;
    Hu3DModelPosSet(id, obj->pos.x, obj->pos.y, obj->pos.z);
    Hu3DModelRotSet(id, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(id, obj->scale.x, obj->scale.y, obj->scale.z);
}

void fn_1_1F798(M741_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosSet(model->id, pos->x, pos->y, pos->z);
}

void fn_1_1F7E0(M741_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosGet(model->id, pos);
}

void fn_1_1F828(M741_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotSet(model->id, rot->x, rot->y, rot->z);
}

void fn_1_1F870(M741_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotGet(model->id, rot);
}

void fn_1_1F8B8(M741_MODEL *model, float rotY)
{
    Hu3DModelRotSet(model->id, 0.0f, rotY, 0.0f);
}

float fn_1_1F908(M741_MODEL *model)
{
    HuVecF rot;
    Hu3DModelRotGet(model->id, &rot);
    return rot.y;
}

void fn_1_1F944(M741_MODEL *model, HuVecF *scale)
{
    Hu3DModelScaleSet(model->id, scale->x, scale->y, scale->z);
}

void fn_1_1F98C(M741_MODEL *model, float scale)
{
    Hu3DModelScaleSet(model->id, scale, scale, scale);
}

void fn_1_1F9D4(M741_MODEL *model, float tpLvl)
{
    Hu3DModelTPLvlSet(model->id, tpLvl);
}

void fn_1_1FA0C(M741_MODEL *model, s16 layer)
{
    Hu3DModelLayerSet(model->id, layer);
}

void fn_1_1FA44(M741_MODEL *model, u16 camBit)
{
    Hu3DModelCameraSet(model->id, camBit);
}

u8 fn_1_1FA7C(M741_MODEL *model, u16 camBit)
{
    return Hu3DModelCameraInfoSet(model->id, camBit) != 0;
}

s16 fn_1_1FAC8(M741_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color)
{
    s16 lightId = Hu3DModelLightIdGet(model->id, objName);
    return Hu3DGLightParamGet(lightId, pos, dir, color);
}

/* Returns the number of lights the model has. */
s32 fn_1_1FB30(M741_MODEL *model, u8 dynamic)
{
    return Hu3DModelLightInfoSet(model->id, !dynamic);
}

void fn_1_1FB74(M741_MODEL *model, HuVecF *amb)
{
    HU3D_MODEL *data = &Hu3DData[model->id];
    data->ambR = amb->x;
    data->ambG = amb->y;
    data->ambB = amb->z;
}

void fn_1_1FBB8(M741_MODEL *model, void *hookData)
{
    Hu3DData[model->id].hookData = hookData;
}

MtxPtr fn_1_1FBD8(M741_MODEL *model)
{
    return Hu3DData[model->id].mtx;
}

void fn_1_1FBF8(M741_MODEL *model, Mtx mtx)
{
    MtxPtr src = Hu3DData[model->id].mtx;
    PSMTXCopy(mtx, src);
}

void fn_1_1FC60(M741_MODEL *model, char *objName, Mtx mtx)
{
    Hu3DModelObjMtxGet(model->id, objName, mtx);
}

HSF_OBJECT *fn_1_1FCA4(M741_MODEL *model, char *objName)
{
    return Hu3DModelObjPtrGet(model->id, objName);
}

static inline void M741_ModelObjNames(M741_MODEL *model, M741_VECTOR *out)
{
    out->size = 0;
    if (model->id >= 0) {
        HSF_DATA *hsf = Hu3DData[model->id].hsf;
        HSF_OBJECT *obj = hsf->object;
        s32 i;
        for (i = 0; i < hsf->objectNum; i++, obj++) {
            fn_1_12CF8(out, (u32 *)out->data + out->size, 1, (u32 *)obj);
        }
    }
}

/* Lists the names of the model's objects. */
void fn_1_1FCF0(M741_MODEL *model, M741_VECTOR *out)
{
    M741_ModelObjNames(model, out);
}


/* Lists the names of the model's objects but one. */
void fn_1_1FD9C(M741_MODEL *model, M741_VECTOR *out, char *exclude)
{
    M741_VECTOR names;
    names.cap = 0;
    names.size = 0;
    names.data = NULL;
    fn_1_12C00(&names, 1, &exclude);
    fn_1_1FF54(model, out, &names);
    if (names.data) {
        fn_1_10E5C(names.data);
    }
}

M741_VECTOR *fn_1_1FE34(M741_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_10E5C(vec->data);
        }
        if (del > 0) {
            fn_1_10E5C(vec);
        }
    }
    return vec;
}

M741_VECTOR *fn_1_1FEC8(M741_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_10E5C(vec->data);
        }
        if (del > 0) {
            fn_1_10E5C(vec);
        }
    }
    return vec;
}


/* Lists the names of the model's objects that are not in exclude. */
void fn_1_1FF54(M741_MODEL *model, M741_VECTOR *out, M741_VECTOR *exclude)
{
    u32 i;
    M741_ModelObjNames(model, out);
    if (out->size && exclude->size) {
        for (i = 0; i < exclude->size; i++) {
            char **it;
            for (it = out->data; it != (char **)out->data + out->size; it++) {
                if (strcmp(((char **)exclude->data)[i], *it) == 0) {
                    it = fn_1_20CDC(out, it) - 1;
                }
            }
        }
    }
}

void fn_1_200D0(M741_MODEL *model)
{
    Hu3DModelShadowSet(model->id);
}

#define M741_OBJ_SCALE(obj) ((HuVecF *)((u8 *)(obj) + 0x34))

void fn_1_20100(M741_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData |= 0x400;
}

void fn_1_20164(M741_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x400;
}

void fn_1_201C8(M741_MODEL *model)
{
    Hu3DModelShadowReset(model->id);
}


void fn_1_201F8(M741_MODEL *model)
{
    Hu3DModelShadowMapSet(model->id);
}

void fn_1_20228(M741_MODEL *model, char *objName)
{
    Hu3DModelShadowMapObjSet(model->id, objName);
}

void fn_1_20260(M741_MODEL *model)
{
    Hu3DModelShadowMapReset(model->id);
}

void fn_1_20290(M741_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x8;
}

void fn_1_202F4(M741_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags |= 0x400;
}

void fn_1_20354(M741_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags &= ~0x400;
}

/* Hides an object (flag 0x400 and scale 0). */
void fn_1_203B4(M741_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags |= 0x400;
    scale = M741_OBJ_SCALE(obj);
    scale->x = 0.0f;
    scale->y = 0.0f;
    scale->z = 0.0f;
}

void fn_1_20448(M741_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags &= ~0x400;
    scale = M741_OBJ_SCALE(obj);
    scale->x = 1.0f;
    scale->y = 1.0f;
    scale->z = 1.0f;
}

HuVecF *fn_1_204DC(M741_MODEL *model, char *objName, HuVecF *pos)
{
    Hu3DModelObjPosGet(model->id, objName, pos);
    return pos;
}

void fn_1_2052C(M741_MODEL *model, float time)
{
    Hu3DMotionTimeSet(model->id, time);
}

void fn_1_20564(M741_MODEL *model, float time)
{
    Hu3DMotionOverlayTimeSet(model->id, time);
}

void fn_1_2059C(M741_MODEL *model, float time)
{
    Hu3DMotionShapeTimeSet(model->id, time);
}

void fn_1_205D4(M741_MODEL *model, float start, float end)
{
    if (Hu3DMotionShiftIDGet(model->id) < 0) {
        Hu3DMotionStartEndSet(model->id, start, end);
    }
    else {
        Hu3DMotionShiftStartEndSet(model->id, start, end);
    }
}

float fn_1_2064C(M741_MODEL *model)
{
    float time;
    if (Hu3DMotionShiftIDGet(model->id) < 0) {
        time = Hu3DMotionTimeGet(model->id);
    }
    else {
        time = Hu3DMotionShiftTimeGet(model->id) - 1.0f;
    }
    return time;
}

float fn_1_206D0(M741_MODEL *model)
{
    return Hu3DMotionOverlayTimeGet(model->id);
}

float fn_1_20704(M741_MODEL *model)
{
    return Hu3DMotionShapeTimeGet(model->id);
}

float fn_1_20738(M741_MODEL *model)
{
    return Hu3DMotionMaxTimeGet(model->id);
}

float fn_1_2076C(M741_MODEL *model)
{
    return Hu3DMotionOverlayMaxTimeGet(model->id);
}

float fn_1_207A0(M741_MODEL *model)
{
    return Hu3DMotionShapeMaxTimeGet(model->id);
}

/* Motion speed, in frames per frame or (perSecond) frames per second. */
void fn_1_207D4(M741_MODEL *model, float speed, u8 perSecond)
{
    float s;
    s32 i;
    if (perSecond) {
        s = 0.016666666666666666 * (60.0f * speed);
    }
    else {
        s = speed;
    }
    Hu3DMotionSpeedSet(model->id, s);
    Hu3DMotionShiftSpeedSet(model->id, s);
    for (i = 0; i < 4; i++) {
        if (Hu3DData[model->id].motIdCluster[i] >= 0) {
            Hu3DMotionClusterSpeedSet(model->id, i, s);
        }
    }
}

void fn_1_208DC(M741_MODEL *model, float speed, u8 perSecond)
{
    float s;
    if (perSecond) {
        s = 0.016666666666666666 * (60.0f * speed);
    }
    else {
        s = speed;
    }
    Hu3DMotionShapeSpeedSet(model->id, s);
}

BOOL fn_1_2097C(M741_MODEL *model)
{
    BOOL end = FALSE;
    if (Hu3DMotionShiftIDGet(model->id) < 0 && Hu3DMotionEndCheck(model->id)) {
        end = TRUE;
    }
    return end;
}

/* Shape motion end check (a looping shape motion never ends). */
u8 fn_1_209E4(M741_MODEL *model)
{
    u32 attr;
    float time;
    if (Hu3DMotionShapeIDGet(model->id) < 0) {
        return TRUE;
    }
    attr = Hu3DModelMotionAttrGet(model->id) & ~0x40000000;
    if (attr & 0x40000040) {
        return FALSE;
    }
    time = Hu3DMotionShapeTimeGet(model->id);
    if (attr & 0x40000100) {
        return time <= 0.0f;
    }
    return time >= Hu3DMotionShapeMaxTimeGet(model->id);
}

u8 fn_1_20B0C(M741_MODEL *model)
{
    return Hu3DMotionOverlayEndCheck(model->id) != 0;
}

void fn_1_20B50(M741_MODEL *model)
{
    Hu3DMotionCalc(model->id);
}

void fn_1_20B80(M741_MODEL *model)
{
    Hu3DMotionOverlayReset(model->id);
}

void fn_1_20BB0(M741_MODEL *model, char *objName, u32 attr)
{
    Hu3DMotionNoMotSet(model->id, objName, attr);
}

void fn_1_20BF0(M741_MODEL *model, char *objName, s16 hookId)
{
    Hu3DModelHookSet(model->id, objName, hookId);
}

void fn_1_20C30(M741_MODEL *model)
{
    Hu3DModelHookReset(model->id);
}

/* Moves model id to an object's position on this model. */
void fn_1_20C60(M741_MODEL *model, char *objName, s16 id)
{
    HuVecF pos;
    Hu3DModelObjPosGet(model->id, objName, &pos);
    Hu3DModelPosSet(id, pos.x, pos.y, pos.z);
}

void fn_1_20CB4(void)
{
    lbl_1_bss_120 = 1;
}

void fn_1_20CC8(void)
{
    lbl_1_bss_121 = 1;
}


/* from m727DLL/lib:fn_1_1E040 */
char **fn_1_20CDC(M741_VECTOR *vec, char **pos)
{
    u32 *end = (u32 *)vec->data + vec->size;
    u32 *dst;
    u32 *src;
    if (end - (u32 *)pos - 1) {
        dst = (u32 *)pos;
        for (src = (u32 *)pos + 1; src < end; src++, dst++) {
            *dst = *src;
        }
    }
    vec->size--;
    return pos;
}

/* ---- a model with its own loaded motions (M741_MOTMODEL) ---- */
M741_MOTMODEL *fn_1_20D6C(M741_MOTMODEL *mm, u32 dataNum)
{
    fn_1_1F1CC(&mm->model, dataNum);
    mm->mots.cap = 0;
    mm->mots.size = 0;
    mm->mots.data = NULL;
    return mm;
}


M741_VECTOR *fn_1_20DD8(M741_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        if (vec != NULL) {
            fn_1_21C80(vec, 0);
        }
        if (del > 0) {
            fn_1_10E5C(vec);
        }
    }
    return vec;
}


M741_VECTOR *fn_1_20E38(M741_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        fn_1_21C80(vec, 0);
        if (del > 0) {
            fn_1_10E5C(vec);
        }
    }
    return vec;
}


M741_MOTMODEL *fn_1_20E90(M741_MOTMODEL *mm, M741_MODEL *src)
{
    fn_1_1F57C(&mm->model, src);
    mm->mots.cap = 0;
    mm->mots.size = 0;
    mm->mots.data = NULL;
    return mm;
}


M741_MOTMODEL *fn_1_20EFC(M741_MOTMODEL *mm, s16 del)
{
    if (mm != NULL) {
        if (&mm->mots != NULL) {
            fn_1_21C80(&mm->mots, 0);
        }
        if (mm != NULL) {
            fn_1_1F630(&mm->model, -1);
        }
        if (del > 0) {
            fn_1_10E5C(mm);
        }
    }
    return mm;
}


/* Loads a joint motion for the model and remembers it. */
void fn_1_20F88(M741_MOTMODEL *mm, u32 dataNum)
{
    void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
    s16 motId = Hu3DJointMotion(mm->model.id, data);
    M741_MOTENT ent;
    ent.dataNum = dataNum;
    ent.motId = motId;
    fn_1_21648(&mm->mots, (M741_MOTENT *)mm->mots.data + mm->mots.size, 1, &ent);
}


void fn_1_21024(M741_MOTMODEL *mm, u32 *list, s32 num)
{
    u32 *end = list + num;
    u32 *p;
    for (p = list; p != end; p++) {
        u32 dataNum = *p;
        void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
        s16 motId = Hu3DJointMotion(mm->model.id, data);
        M741_MOTENT ent;
        ent.dataNum = dataNum;
        ent.motId = motId;
        fn_1_21648(&mm->mots, (M741_MOTENT *)mm->mots.data + mm->mots.size, 1, &ent);
    }
}


/* Plays the motion (loading it first if needed) unless it is already playing. */
void fn_1_210E8(M741_MOTMODEL *mm, u32 dataNum, u32 attr)
{
    s16 cur = Hu3DMotionEndCheck(mm->model.id) ? -1 : Hu3DMotionIDGet(mm->model.id);
    s16 motId = fn_1_214CC(mm, dataNum);
    if (motId != cur) {
        u32 set;
        u32 reset;
        Hu3DMotionSet(mm->model.id, motId);
        Hu3DMotionSpeedSet(mm->model.id, 1.0f);
        set = attr & (HU3D_MOTATTR | 7);
        reset = (~attr & (HU3D_MOTATTR | 7)) | HU3D_MOTATTR;
        fn_1_1F6B0(&mm->model, reset);
        fn_1_1F678(&mm->model, set);
    }
}


/* Blends into the motion unless it is already playing or being blended to. */
void fn_1_211DC(M741_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr)
{
    s16 cur = Hu3DMotionEndCheck(mm->model.id) ? -1 : Hu3DMotionIDGet(mm->model.id);
    s16 shift = Hu3DMotionShiftIDGet(mm->model.id);
    s16 target = shift > 0 ? shift : cur;
    s16 motId = fn_1_214CC(mm, dataNum);
    if (motId != target) {
        fn_1_1F678(&mm->model, HU3D_MOTATTR | 2);
        Hu3DMotionShiftSet(mm->model.id, motId, end, start, attr);
        Hu3DMotionShiftSpeedSet(mm->model.id, 1.0f);
    }
}


void fn_1_212F0(M741_MOTMODEL *mm, u32 dataNum)
{
    Hu3DMotionOverlaySet(mm->model.id, fn_1_214CC(mm, dataNum));
    Hu3DMotionOverlaySpeedSet(mm->model.id, 1.0f);
}


void fn_1_21368(M741_MOTMODEL *mm, u32 dataNum, u32 attr)
{
    Hu3DMotionShapeSet(mm->model.id, fn_1_214CC(mm, dataNum));
    Hu3DMotionShapeSpeedSet(mm->model.id, 1.0f);
    fn_1_1F6B0(&mm->model, HU3D_MOTATTR | 0x1C0);
    fn_1_1F678(&mm->model, attr & (HU3D_MOTATTR | 0x1C0));
    if ((attr & ~HU3D_MOTATTR) & (HU3D_MOTATTR | 0x100)) {
        fn_1_2059C(&mm->model, fn_1_207A0(&mm->model));
    }
}


void fn_1_21438(M741_MOTMODEL *mm, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_214CC(mm, dataNum), attr);
}


u8 fn_1_21474(M741_MOTMODEL *mm)
{
    return Hu3DMotionShiftIDGet(mm->model.id) < 0;
}


/* find_if predicate: the entry for this data number. */
u8 fn_1_214B8(M741_MOTENT *ent, u32 dataNum)
{
    return ent->dataNum == dataNum;
}


/* The motion id for a data number, loading the motion the first time. */
s16 fn_1_214CC(M741_MOTMODEL *mm, u32 dataNum)
{
    M741_MOTENT *ent = mm->mots.data;
    M741_MOTENT *end = (M741_MOTENT *)mm->mots.data + mm->mots.size;
    u8 (*pred)(M741_MOTENT *, u32) = fn_1_214B8;

    while (ent != end && !pred(ent, dataNum)) {
        ent++;
    }
    if (ent == end) {
        void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
        M741_MOTENT newEnt;
        newEnt.dataNum = dataNum;
        newEnt.motId = Hu3DJointMotion(mm->model.id, data);
        fn_1_21648(&mm->mots, (M741_MOTENT *)mm->mots.data + mm->mots.size, 1, &newEnt);
        return ((M741_MOTENT *)mm->mots.data)[mm->mots.size - 1].motId;
    }
    return ent->motId;
}


/* vector<M741_MOTENT>::insert(pos, num, value) */
void fn_1_21648(M741_VECTOR *vec, M741_MOTENT *pos, u32 num, M741_MOTENT *value)
{
    M741_VectorInsert(vec, pos, num, value, sizeof(M741_MOTENT), 0x1FFFFFFF);
}


M741_VECTOR *fn_1_21C80(M741_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        fn_1_21D0C(vec);
        if (vec->data != NULL) {
            fn_1_10E5C(vec->data);
        }
        if (del > 0) {
            fn_1_10E5C(vec);
        }
    }
    return vec;
}


void fn_1_21D0C(M741_VECTOR *vec)
{
    vec->size = 0;
}


/* vector<char *>::erase */

/* ---- mt19937.cpp ---- */

static const u32 lbl_1_rodata_C88[2] = { 0, 0x9908B0DF };

void fn_1_21D68(M741_MT *mt, u32 seed)
{
    mt->mt[0] = seed;
    for (mt->index = 1; mt->index < 624; mt->index++) {
        mt->mt[mt->index] = 1812433253 * (mt->mt[mt->index - 1] ^ (mt->mt[mt->index - 1] >> 30)) + mt->index;
    }
}

void fn_1_21DDC(M741_MT *mt, u32 *key, u32 keyLen)
{
    u32 i;
    u32 j;
    u32 k;
    i = 1;
    j = 0;
    k = (keyLen < 624) ? 624 : keyLen;
    for (; k; k--) {
        mt->mt[i] = (mt->mt[i] ^ ((mt->mt[i - 1] ^ (mt->mt[i - 1] >> 30)) * 1664525)) + key[j] + j;
        i++;
        j++;
        if (i >= 624) {
            mt->mt[0] = mt->mt[623];
            i = 1;
        }
        if (j >= keyLen) {
            j = 0;
        }
    }
    for (k = 623; k; k--) {
        mt->mt[i] = (mt->mt[i] ^ ((mt->mt[i - 1] ^ (mt->mt[i - 1] >> 30)) * 1566083941)) - i;
        i++;
        if (i >= 624) {
            mt->mt[0] = mt->mt[623];
            i = 1;
        }
    }
    mt->mt[0] = 0x80000000;
}

static inline u32 M741_MTNext(M741_MT *mt)
{
    u32 y;
    if (mt->index >= 624) {
        u32 kk;
        for (kk = 0; kk < 624 - 397; kk++) {
            y = (mt->mt[kk] & 0x80000000) | (mt->mt[kk + 1] & 0x7FFFFFFF);
            mt->mt[kk] = mt->mt[kk + 397] ^ (y >> 1) ^ lbl_1_rodata_C88[y & 1];
        }
        for (; kk < 623; kk++) {
            y = (mt->mt[kk] & 0x80000000) | (mt->mt[kk + 1] & 0x7FFFFFFF);
            mt->mt[kk] = mt->mt[kk + (397 - 624)] ^ (y >> 1) ^ lbl_1_rodata_C88[y & 1];
        }
        y = (mt->mt[623] & 0x80000000) | (mt->mt[0] & 0x7FFFFFFF);
        mt->mt[623] = mt->mt[396] ^ (y >> 1) ^ lbl_1_rodata_C88[y & 1];
        mt->index = 0;
    }
    y = mt->mt[mt->index++];
    y ^= (y >> 11);
    y ^= (y << 7) & 0x9D2C5680;
    y ^= (y << 15) & 0xEFC60000;
    y ^= (y >> 18);
    return y;
}

u32 fn_1_21FA0(M741_MT *mt)
{
    return M741_MTNext(mt);
}

s32 fn_1_2212C(M741_MT *mt)
{
    return M741_MTNext(mt) >> 1;
}

/* [0, 1] */
float fn_1_222C4(M741_MT *mt)
{
    return 2.3283064e-10f * (float)M741_MTNext(mt);
}

/* [0, 1) */
float fn_1_22488(M741_MT *mt)
{
    return 2.3283064e-10f * (float)M741_MTNext(mt);
}

/* (0, 1) */
float fn_1_2264C(M741_MT *mt)
{
    return 2.3283064e-10f * (0.5f + (float)M741_MTNext(mt));
}

/* [0, 1) with 53-bit resolution */
double fn_1_22820(M741_MT *mt)
{
    u32 a = M741_MTNext(mt) >> 5;
    u32 b = M741_MTNext(mt) >> 6;
    return 1.1102230246251565e-16 * (67108864.0 * a + b);
}

/* [0, 1) with 23-bit resolution */
float fn_1_22B98(M741_MT *mt)
{
    return 1.1920929e-07f * (float)(M741_MTNext(mt) >> 9);
}


/* Pad number, or -1 for a computer player. */
static inline s32 M741_PlayerPad(M741_PLAYER *player)
{
    s32 pad;
    if (GwPlayerConf[player->playerNo].type != 0) {
        pad = -1;
    }
    else {
        pad = GwPlayerConf[player->playerNo].padNo;
    }
    return pad;
}
s16 lbl_1_data_11E2 = 0;

u8 lbl_1_data_11E0 = TRUE;

/* A particle model with a per-frame callback (hook): the particle's work pointer is this
   object, and the model hook calls the callback, then flushes the particle data. */
typedef struct M741_PARTICLES_s {
    M741_MODEL model; /* 0x00 */
    HU3D_PARTICLE_HOOK hook; /* 0x04 */
    void *user; /* 0x08 */
} M741_PARTICLES;

void fn_1_22F60(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
HU3D_PARTICLE *fn_1_22E7C(M741_PARTICLES *obj);

static inline HU3D_PARTICLE *M741_ParticleOf(M741_PARTICLES *obj)
{
    HU3D_MODELID id = obj->model.id;
    return Hu3DData[id].hookData;
}

M741_PARTICLES *fn_1_22D68(M741_PARTICLES *obj, HU3D_PARTICLE_HOOK hook, ANIMDATA *anim, s32 maxCnt)
{
    HU3D_PARTICLE *particle;
    obj->model.id = Hu3DParticleCreate(anim, maxCnt);
    obj->hook = hook;
    Hu3DParticleHookSet(obj->model.id, fn_1_22F60);
    Hu3DParticleBlendModeSet(obj->model.id, 0);
    particle = fn_1_22E7C(obj);
    particle->work = obj;
    return obj;
}

M741_PARTICLES *fn_1_22E04(M741_PARTICLES *obj, s16 del)
{
    if (obj) {
        Hu3DModelKill(obj->model.id);
        if (obj) {
            fn_1_1F630(&obj->model, -1);
        }
        if (del > 0) {
            fn_1_10E5C(obj);
        }
    }
    return obj;
}

HU3D_PARTICLE *fn_1_22E7C(M741_PARTICLES *obj)
{
    return M741_ParticleOf(obj);
}

HU3D_PARTICLE_DATA *fn_1_22EB4(M741_PARTICLES *obj)
{
    HU3D_PARTICLE *particle = M741_ParticleOf(obj);
    return particle->data;
}

HU3D_PARTICLE_DATA *fn_1_22F04(M741_PARTICLES *obj)
{
    HU3D_PARTICLE *particle = M741_ParticleOf(obj);
    return particle->data + particle->maxCnt;
}

void fn_1_22F60(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    M741_PARTICLES *obj = particleP->work;
    obj->hook(modelP, particleP, mtx);
    DCStoreRangeNoSync(particleP->data, particleP->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_22FC4(M741_PARTICLES *obj, float scale)
{
    Hu3DParticleScaleSet(obj->model.id, scale);
}

void fn_1_23008(M741_PARTICLES *obj, float tpLvl)
{
    Hu3DParticleTPLvlSet(obj->model.id, tpLvl);
}

void *fn_1_2304C(HU3D_PARTICLE *particle)
{
    M741_PARTICLES *obj = particle->work;
    return obj->user;
}

M741_PLAYER *fn_1_23068(M741_PLAYER *player, s32 playerNo, s32 type)
{
    fn_1_23128(player, playerNo);
    fn_1_1477C(&player->chr, GwPlayerConf[playerNo].charNo, type);
    return player;
}


M741_PLAYER *fn_1_230D0(M741_PLAYER *player, s16 del)
{
    if (player) {
        fn_1_14918(&player->chr, 0);
        if (del > 0) {
            fn_1_10E5C(player);
        }
    }
    return player;
}


void fn_1_23128(M741_PLAYER *player, s32 playerNo)
{
    player->playerNo = playerNo;
}


s32 fn_1_23130(M741_PLAYER *player)
{
    s32 pad;
    if (fn_1_231D0(player)) {
        pad = -1;
    }
    else {
        pad = GwPlayerConf[player->playerNo].padNo;
    }
    return pad;
}


s16 fn_1_23198(M741_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].charNo;
}


s16 fn_1_231B4(M741_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].grpNo;
}


u8 fn_1_231D0(M741_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].type != 0;
}


s16 fn_1_231FC(M741_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].comDif;
}


void fn_1_23218(M741_PLAYER *player, s32 kind, s16 time)
{
    if (lbl_1_data_11E0) {
        s32 no = player->playerNo;
        if (no >= 0) {
            switch (kind) {
                case 0:
                    omVibrate(no, time, 4, 4);
                    break;
                case 1:
                    omVibrate(no, time, 7, 3);
                    break;
                case 2:
                    omVibrate(no, time, 20, 0);
                    break;
            }
        }
    }
}


static const u32 lbl_1_rodata_790[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };

BOOL fn_1_232E8(void)
{
    M741_VECTOR pads;
    s32 i;
    s32 num;
    s32 count;
    BOOL result;
    if (!GwCommon.vibrateF) {
        return FALSE;
    }
    pads.cap = 0;
    pads.size = 0;
    pads.data = NULL;
    fn_1_240C0(&pads, 4, (u16 *)&lbl_1_data_11E2);
    pads.size = 0;
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].type == 0) {
            fn_1_241BC(&pads, (s16 *)pads.data + pads.size, 1, &GwPlayerConf[i].padNo);
        }
    }
    num = pads.size;
    if (num <= 0) {
        if (pads.data) {
            fn_1_10E5C(pads.data);
        }
        return TRUE;
    }
    count = 0;
    for (i = 0; i < num; i++) {
        s16 pad = ((s16 *)pads.data)[i];
        if (HuPadStatGet(pad) != 0 || (HuPadRumbleGet() & lbl_1_rodata_790[pad])) {
            count++;
        }
    }
    result = (num == count);
    if (pads.data) {
        fn_1_10E5C(pads.data);
    }
    return result;
}


M741_VECTOR *fn_1_234A0(M741_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_10E5C(vec->data);
        }
        if (del > 0) {
            fn_1_10E5C(vec);
        }
    }
    return vec;
}


M741_VECTOR *fn_1_23534(M741_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_10E5C(vec->data);
        }
        if (del > 0) {
            fn_1_10E5C(vec);
        }
    }
    return vec;
}


u16 fn_1_235C0(M741_PLAYER *player)
{
    s32 pad = M741_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtn[pad];
}


u16 fn_1_23670(M741_PLAYER *player)
{
    s32 pad = M741_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtnDown[pad];
}


u16 fn_1_23720(M741_PLAYER *player)
{
    s32 pad = M741_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtnRep[pad];
}


float fn_1_237D0(M741_PLAYER *player)
{
    s32 pad = M741_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadStkXf[pad];
}


float fn_1_23898(M741_PLAYER *player)
{
    s32 pad = M741_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadStkYf[pad];
}


float fn_1_23960(M741_PLAYER *player)
{
    s32 pad = M741_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadSubStkXf[pad];
}


float fn_1_23A28(M741_PLAYER *player)
{
    s32 pad = M741_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadSubStkYf[pad];
}


float fn_1_23AF0(M741_PLAYER *player)
{
    s32 pad = M741_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadTrigLf[pad];
}


float fn_1_23BB8(M741_PLAYER *player)
{
    s32 pad = M741_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadTrigRf[pad];
}


u8 fn_1_23C80(M741_PLAYER *player)
{
    s32 pad = M741_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStk[pad];
}


u8 fn_1_23D2C(M741_PLAYER *player)
{
    s32 pad = M741_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStkRep[pad];
}


u8 fn_1_23DD8(M741_PLAYER *player)
{
    s32 pad = M741_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStkDown[pad];
}


u16 fn_1_23E84(M741_PLAYER *player)
{
    s32 pad = M741_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadStkDirGet(pad);
}


u16 fn_1_23F30(M741_PLAYER *player)
{
    s32 pad = M741_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadSubStkDirGet(pad);
}


float fn_1_23FDC(M741_PLAYER *player)
{
    return CharModelHeightGet(GwPlayerConf[player->playerNo].charNo);
}


void fn_1_2402C(u8 on)
{
    lbl_1_data_11E0 = on;
}


M741_VECTOR *fn_1_2403C(M741_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec->data) {
            fn_1_10E5C(vec->data);
        }
        if (del > 0) {
            fn_1_10E5C(vec);
        }
    }
    return vec;
}


void fn_1_240C0(M741_VECTOR *vec, u32 num, u16 *value)
{
    if (num) {
        u16 *data;
        if (num > 0x7FFFFFFF) {
            fprintf(M741_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_10D5C(num * 2);
        if (data == NULL) {
            fprintf(M741_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        vec->data = data;
        vec->size = num;
        vec->cap = num;
        while (num--) {
            *data++ = *value;
        }
    }
}


void fn_1_241BC(M741_VECTOR *vec, s16 *pos, s32 num, s16 *value)
{
    M741_VectorInsert(vec, pos, num, value, sizeof(s16), 0x7FFFFFFF);
}

/* ---- the player object (random.cpp holds the rest) ---- */


/* Pad number, or -1 for a computer player. */


static const u32 lbl_1_rodata_CC0[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };

/* TRUE when every human player's pad is unplugged or has rumble on. */


/* vector<u16>(num, value) */


/* ---- random.cpp ---- */

M741_MT lbl_1_bss_128;




void fn_1_2456C(u32 seed)
{
    fn_1_21D68(&lbl_1_bss_128, seed);
}

s32 fn_1_2459C(void)
{
    return fn_1_2212C(&lbl_1_bss_128);
}

/* [0, max) */
s32 fn_1_245C4(s32 max)
{
    s32 value;
    if (max == 0) {
        value = 0;
    }
    else {
        value = fn_1_2212C(&lbl_1_bss_128) % max;
    }
    return value;
}

float fn_1_24620(void)
{
    return fn_1_22B98(&lbl_1_bss_128);
}

float fn_1_24648(float max)
{
    return max * fn_1_22820(&lbl_1_bss_128);
}

float fn_1_24680(float min, float max)
{
    return min + (max - min) * fn_1_222C4(&lbl_1_bss_128);
}

void fn_1_246D0(void)
{
    fn_1_21D68(&lbl_1_bss_128, 5489);
}

/* The library's static initialisers and its one finaliser, in target order. */
__declspec(section ".ctors") static void (*const lbl_1_lib_ctors[])(void) = {
    fn_1_1EE14, fn_1_246D0,
};
__declspec(section ".dtors") static void (*const lbl_1_lib_dtors[])(void) = {
    fn_1_10BB4,
};

