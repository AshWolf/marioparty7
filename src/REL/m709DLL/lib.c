#include "REL/m709DLL.h"
#include "REL/m709DLL_vec.h"

/* ---- 3D sound (no RCS Id: the end of the game's own files) ---- */

M709_PANINFO lbl_1_data_16B8[16] = { { 48, 80, 1.2f } };
M709_VOLINFO lbl_1_data_1778 = { 32, 110, 20000.0f, 100.0f };
u16 lbl_1_data_1788 = 0xFFFF; /* cameras kept inside the safe area */
s32 lbl_1_data_178C = 2; /* overlap between viewports in pixels */
float lbl_1_data_1790 = 1.2f; /* aspect ratio */
float lbl_1_data_1794[16] = {
    45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f,
    45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f,
}; /* each camera's last field of view */
u16 lbl_1_bss_B8; /* cameras whose viewport keeps the screen shape */
static const s32 lbl_1_rodata_2958 = 0;
static const s32 lbl_1_rodata_295C = 0;
static const s32 lbl_1_rodata_2960 = 0;
static const s32 lbl_1_rodata_2964 = 0;

static inline HU3D_CAMERA *M709_CameraGet(u16 mask)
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

static inline M709_PANINFO *M709_PanInfoGet(u16 mask)
{
    s32 i;
    M709_PANINFO *info = lbl_1_data_16B8;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            return info;
        }
    }
    return lbl_1_data_16B8;
}

static inline s32 M709_VolumeCalc(float dist)
{
    M709_VOLINFO *vol = &lbl_1_data_1778;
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

static inline void M709_PanSet(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    s32 i;
    M709_PANINFO *info = lbl_1_data_16B8;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            info->panMin = panMin;
            info->panMax = panMax;
            info->aspect = aspect;
        }
    }
}

static inline float M709_Project(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M709_PANINFO *info)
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

static inline s16 M709_PanCalc(HuVecF *screen, M709_PANINFO *info)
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

static inline float M709_CameraDist(u16 mask, HuVecF *pos)
{
    HU3D_CAMERA *cam = M709_CameraGet(mask);
    HuVecF dir;
    PSVECSubtract(&cam->pos, pos, &dir);
    return PSVECMag(&dir);
}

/* Pan of a 3D position as seen from the first camera in mask. */
static inline s16 M709_PanGet(u16 mask, HuVecF *pos)
{
    M709_PANINFO *info = M709_PanInfoGet(mask);
    HU3D_CAMERA *cam = M709_CameraGet(mask);
    HuVecF screen;
    M709_Project(pos, &screen, cam, info);
    return M709_PanCalc(&screen, info);
}

HU3D_CAMERA *fn_1_19184(u16 mask)
{
    return M709_CameraGet(mask);
}

M709_PANINFO *fn_1_191E8(u16 mask)
{
    return M709_PanInfoGet(mask);
}

float fn_1_1924C(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M709_PANINFO *info)
{
    return M709_Project(pos, out, cam, info);
}

s32 fn_1_193A0(float dist)
{
    return M709_VolumeCalc(dist);
}

s16 fn_1_19494(HuVecF *screen, M709_PANINFO *info)
{
    return M709_PanCalc(screen, info);
}

s32 fn_1_19584(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_195AC(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_195D4(s32 volMin, s32 volMax, float distNear, float distFar)
{
    M709_VOLINFO *vol = &lbl_1_data_1778;
    vol->volMin = volMin;
    vol->volMax = volMax;
    vol->distNear = distNear;
    vol->distFar = distFar;
}

void fn_1_19600(void) { }

void fn_1_19604(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    M709_PanSet(mask, panMin, panMax, aspect);
}

void fn_1_19664(s32 layout)
{
    switch (layout) {
        case 0:
            M709_PanSet(1, 48, 80, 1.2f);
            break;
        case 1:
            M709_PanSet(3, 48, 80, 2.4f);
            break;
        case 2:
            M709_PanSet(1, 48, 64, 0.6f);
            M709_PanSet(2, 64, 80, 0.6f);
            break;
        case 3:
            M709_PanSet(5, 48, 64, 1.2f);
            M709_PanSet(10, 64, 80, 1.2f);
            break;
        case 4:
            M709_PanSet(1, 48, 56, 0.3f);
            M709_PanSet(2, 56, 64, 0.3f);
            M709_PanSet(4, 64, 72, 0.3f);
            M709_PanSet(8, 72, 80, 0.3f);
            break;
    }
}

s32 fn_1_19A8C(u16 camMask, HuVecF *pos)
{
    return M709_VolumeCalc(M709_CameraDist(camMask, pos));
}

s16 fn_1_19C10(u16 mask, HuVecF *pos)
{
    return M709_PanGet(mask, pos);
}

void fn_1_19EA8(u16 mask, HuVecF *pos, s32 *vol, s32 *pan)
{
    M709_PANINFO *info = M709_PanInfoGet(mask);
    HU3D_CAMERA *cam = M709_CameraGet(mask);
    HuVecF screen;
    float dist = M709_Project(pos, &screen, cam, info);
    *vol = (s16)M709_VolumeCalc(dist);
    *pan = M709_PanCalc(&screen, info);
}

s32 fn_1_1A288(u16 mask, s32 seId, HuVecF *pos)
{
    return HuAudFXPlayPan(seId, M709_PanGet(mask, pos));
}

void fn_1_1A548(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    HuAudFXPlayDelayPan(seId, M709_PanGet(mask, pos), delay);
}

s32 fn_1_1A810(u16 mask, s32 seId, HuVecF *pos)
{
    M709_PANINFO *info = M709_PanInfoGet(mask);
    HU3D_CAMERA *cam = M709_CameraGet(mask);
    HuVecF screen;
    float dist = M709_Project(pos, &screen, cam, info);
    s32 vol = M709_VolumeCalc(dist);
    return HuAudFXPlayVolPan(seId, vol, M709_PanCalc(&screen, info));
}

void fn_1_1AC08(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    M709_PANINFO *info = M709_PanInfoGet(mask);
    HU3D_CAMERA *cam = M709_CameraGet(mask);
    HuVecF screen;
    float dist = M709_Project(pos, &screen, cam, info);
    s32 vol = M709_VolumeCalc(dist);
    HuAudFXPlayDelayVolPan(seId, vol, M709_PanCalc(&screen, info), delay);
}

s16 fn_1_1B008(u16 mask, s32 seNo, HuVecF *pos)
{
    s16 pan = M709_PanGet(mask, pos);
    HuAudFXPanning(seNo, pan);
    return pan;
}

void fn_1_1B2D8(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M709_PanGet(mask, pos));
}

BOOL fn_1_1B598(u16 mask, s32 seNo, HuVecF *pos)
{
    return HuAudFXVolSet(seNo, M709_VolumeCalc(M709_CameraDist(mask, pos))) == 0;
}

void fn_1_1B738(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoiceVolSet(charNo, M709_VolumeCalc(M709_CameraDist(mask, pos)));
}

void fn_1_1B8D0(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M709_PanGet(mask, pos));
    CharModelVoiceVolSet(charNo, M709_VolumeCalc(M709_CameraDist(mask, pos)));
}

BOOL fn_1_1BD1C(s32 seNo, s16 pitch)
{
    return HuAudFXPitchSet(seNo, pitch) == 0;
}

/* ---- Sprite animation cache: std::map<u32 dataNum, ANIMDATA *> ---- */

M709_TREE *lbl_1_bss_C0;

#define M709_TREE_PARENT(node) ((M709_TREENODE *)((node)->parentColor & ~1))
#define M709_TREE_RED(node) ((node)->parentColor & 1)
#define M709_TREE_END(tree) ((M709_TREENODE *)&(tree)->root)

static inline M709_TREE *M709_AnimCacheCreate(void)
{
    M709_TREE *tree = lbl_1_bss_C0;
    if (tree == NULL) {
        tree = fn_1_1E7D0(sizeof(M709_TREE));
        if (tree) {
            u8 comp;
            u8 alloc;
            lbl_1_bss_C0 = tree;
            fn_1_1DD30(tree, &comp, &alloc);
        }
    }
    return tree;
}

static inline void M709_TreeClear(M709_TREE *tree)
{
    if (tree && tree->root) {
        fn_1_1D8C4(tree, tree->root);
    }
}

static inline ANIMDATA *M709_AnimCacheGet(u32 dataNum)
{
    M709_TREE *tree = lbl_1_bss_C0;
    M709_TREENODE *it;
    ANIMDATA *anim;
    fn_1_1D7B8(&it, tree, &dataNum);
    if (it != M709_TREE_END(tree)) {
        return it->value;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_1D690(tree, &dataNum)->value = anim;
    HuSprAnimLock(anim);
    return anim;
}

void fn_1_1BD54(u16 mask)
{
    M709_CameraOff(mask);
}

void fn_1_1BE78(u16 mask, float aspect)
{
    M709_CameraAspectSet(mask, aspect);
}

float fn_1_1BF44(float *x0, float *x1, float y0, float y1)
{
    return M709_FitAspect(x0, x1, y0, y1);
}

void fn_1_1C058(float *a, float *b, float max, float min)
{
    M709_Clamp(a, b, max, min);
}

void fn_1_1C1F4(u16 mask, s32 x0, s32 x1, s32 y0, s32 y1)
{
    float w;
    float h;
    float fx0;
    float fx1;
    float fy0;
    float fy1;
    float aspect;

    if (x1 <= x0 || y1 <= y0 || x1 <= 0 || y1 <= 0 || x0 >= 640 || y0 >= 480) {
        M709_CameraOff(mask);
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
    aspect = lbl_1_data_1790;
    if (lbl_1_data_1788 & mask) {
        M709_Clamp(&fx0, &fx1, 640.0f, 17.777779f);
        M709_Clamp(&fy0, &fy1, 480.0f, 40.0f);
    }
    if (lbl_1_bss_B8 & mask) {
        aspect = M709_FitAspect(&fy0, &fy1, fx0, fx1);
    }
    Hu3DCameraViewportSet(mask, fx0, fy0, fx1 - fx0, fy1 - fy0, 0.0f, 1.0f);
    Hu3DCameraScissorSet(mask, x0, y0, w, h);
    M709_CameraAspectSet(mask, aspect);
}

void fn_1_1C978(s32 layout)
{
    fn_1_1CC48(2);
    switch (layout) {
        case 0:
            fn_1_1CA78(TRUE);
            fn_1_1CB34(2.057143f);
            fn_1_1CAF0(1);
            fn_1_1CB10(2);
            break;
        case 1:
            fn_1_1CA78(TRUE);
            fn_1_1CB34(0.6333333f);
            fn_1_1CAF0(1);
            fn_1_1CB10(2);
            break;
        case 2:
            fn_1_1CA78(TRUE);
            fn_1_1CB34(1.0857143f);
            fn_1_1CAF0(1);
            fn_1_1CB10(14);
            break;
        case 3:
            fn_1_1CA78(FALSE);
            fn_1_1CB34(0.3f);
            fn_1_1CAF0(1);
            fn_1_1CB10(14);
            break;
    }
}

void fn_1_1CA78(BOOL on)
{
    lbl_1_data_1788 = on ? 0xFFFF : 0;
}

void fn_1_1CAB4(BOOL on)
{
    lbl_1_bss_B8 = on ? 0xFFFF : 0;
}

void fn_1_1CAF0(u16 mask)
{
    lbl_1_bss_B8 |= mask;
}

void fn_1_1CB10(u16 mask)
{
    lbl_1_bss_B8 &= ~mask;
}

void fn_1_1CB34(float aspect)
{
    lbl_1_data_1790 = aspect;
}

float fn_1_1CB44(float h, float w)
{
    return (276480.0f * h) / (307200.0f * w);
}

void fn_1_1CB6C(s32 *xs, s32 *ys, s32 nx, s32 ny)
{
    u16 bit = 1;
    s32 num = 0;
    s32 i;
    s32 j;

    for (j = 0; j < ny; j++) {
        for (i = 0; i < nx; i++) {
            fn_1_1C1F4(bit, xs[i * 2], xs[i * 2 + 1], ys[j * 2], ys[j * 2 + 1]);
            if (++num >= 16) {
                return;
            }
            bit <<= 1;
        }
    }
}

void fn_1_1CC48(s32 overlap)
{
    lbl_1_data_178C = overlap;
}

s32 fn_1_1CC58(void)
{
    return lbl_1_data_178C;
}

void fn_1_1CC68(s32 x)
{
    s32 y = lbl_1_rodata_2958;
    fn_1_1CDB8(&x, &y, 1, 0);
}

void fn_1_1CCAC(s32 y)
{
    s32 x = lbl_1_rodata_295C;
    fn_1_1CDB8(&x, &y, 0, 1);
}

void fn_1_1CCF0(s32 x, s32 y)
{
    fn_1_1CDB8(&x, &y, 1, 1);
}

void fn_1_1CD28(s32 *xs, s32 nx)
{
    s32 y = lbl_1_rodata_2960;
    fn_1_1CDB8(xs, &y, nx, 0);
}

void fn_1_1CD70(s32 *ys, s32 ny)
{
    s32 x = lbl_1_rodata_2964;
    fn_1_1CDB8(&x, ys, 0, ny);
}

void fn_1_1CDB8(s32 *xs, s32 *ys, s32 nx, s32 ny)
{
    s32 cellsX[(16 + 1) * 2];
    s32 cellsY[(16 + 1) * 2];
    s32 *px = cellsX;
    s32 *py = cellsY;
    s32 lo = lbl_1_data_178C / 2;
    s32 hi = lbl_1_data_178C - lo;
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
            fn_1_1C1F4(bit, cellsX[i * 2], cellsX[i * 2 + 1], cellsY[j * 2], cellsY[j * 2 + 1]);
            if (++num >= 16) {
                return;
            }
            bit <<= 1;
        }
    }
}

M709_TREE *fn_1_1CF84(void)
{
    return M709_AnimCacheCreate();
}

M709_TREE *fn_1_1D004(M709_TREE *tree, s16 del)
{
    if (tree) {
        M709_TreeClear(tree);
        if (del > 0) {
            fn_1_1E8D0(tree);
        }
    }
    return tree;
}

void fn_1_1D088(void)
{
    M709_TREE *tree = lbl_1_bss_C0;
    if (tree) {
        M709_TreeClear(tree);
        if (tree) {
            lbl_1_bss_C0 = NULL;
        }
        fn_1_1E8D0(tree);
    }
}

ANIMDATA *fn_1_1D124(u32 dataNum)
{
    return M709_AnimCacheGet(dataNum);
}

M709_TREE *fn_1_1D1E4(void)
{
    return M709_AnimCacheCreate();
}

void fn_1_1D264(void)
{
    M709_TREE *tree = lbl_1_bss_C0;
    if (tree) {
        M709_TreeClear(tree);
        if (tree) {
            lbl_1_bss_C0 = NULL;
        }
        fn_1_1E8D0(tree);
    }
}

void fn_1_1D300(u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    while (dataNum != end) {
        M709_AnimCacheGet(*dataNum++);
    }
}

ANIMDATA *fn_1_1D3F0(u32 dataNum)
{
    return M709_AnimCacheGet(dataNum);
}

void fn_1_1D4CC(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT)
{
    ANIMDATA *anim = M709_AnimCacheGet(dataNum);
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

M709_TREE *fn_1_1D614(M709_TREE *tree, s16 del)
{
    if (tree) {
        M709_TreeClear(tree);
        if (del > 0) {
            fn_1_1E8D0(tree);
        }
    }
    return tree;
}

/* operator[]: find the key or insert it with a NULL value. */
M709_TREEPAIR *fn_1_1D690(M709_TREE *tree, u32 *key)
{
    M709_TREENODE *found = NULL;
    M709_TREENODE *parent = M709_TREE_END(tree);
    M709_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M709_TREEPAIR pair;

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
        return (M709_TREEPAIR *)&fn_1_1DD70(tree, parent, left, leftmost, &pair)->key;
    }
    return (M709_TREEPAIR *)&found->key;
}

/* find(): lower bound, then end() unless the keys are equal. */
void fn_1_1D7B8(M709_TREENODE **result, M709_TREE *tree, u32 *key)
{
    M709_TREENODE *node = tree->root;
    M709_TREENODE *lower = M709_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M709_TREE_END(tree) || *key < lower->key) {
        *result = M709_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

void fn_1_1E504(void *alloc);
void fn_1_1E508(M709_TREE *tree);
void fn_1_1E534(void *alloc, void *pair);

/* Destroys a subtree (the target inlines two levels of the recursion). */
void fn_1_1D8C4(M709_TREE *tree, M709_TREENODE *node)
{
    if (node->left) {
        fn_1_1D8C4(tree, node->left);
    }
    if (node->right) {
        fn_1_1D8C4(tree, node->right);
    }
    fn_1_1E534(fn_1_1DD2C(tree), &node->key);
    fn_1_1E50C(fn_1_1DD24(tree), node, 1);
}

void *fn_1_1DD24(M709_TREE *tree)
{
    return &tree->root;
}

void *fn_1_1DD2C(M709_TREE *tree)
{
    return tree;
}

M709_TREE *fn_1_1DD30(M709_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M709_TREE_END(tree);
    return tree;
}

M709_TREENODE *fn_1_1DD70(M709_TREE *tree, M709_TREENODE *parent, u8 left, u8 leftmost, M709_TREEPAIR *pair)
{
    M709_TREENODE *node;
    if (tree->size > (u32)-2) {
        fprintf(M709_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1E7D0(sizeof(M709_TREENODE));
    if (node == NULL) {
        fprintf(M709_STDERR, "Memory allocation failure");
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
    fn_1_1DED8(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* Red-black rebalance after an insert. */
void fn_1_1DED8(M709_TREENODE *x, M709_TREENODE *root)
{
    M709_TREENODE *y;
    x->parentColor |= 1;
    while (x != root && M709_TREE_RED(M709_TREE_PARENT(x))) {
        M709_TREENODE *parent = M709_TREE_PARENT(x);
        M709_TREENODE *grand = M709_TREE_PARENT(parent);
        if (parent == grand->left) {
            y = grand->right;
            if (y && M709_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->right) {
                    x = parent;
                    fn_1_1E3E0(x, &root);
                }
                M709_TREE_PARENT(x)->parentColor &= ~1;
                M709_TREE_PARENT(M709_TREE_PARENT(x))->parentColor |= 1;
                fn_1_1E318(M709_TREE_PARENT(M709_TREE_PARENT(x)), &root);
            }
        }
        else {
            y = grand->left;
            if (y && M709_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->left) {
                    x = parent;
                    fn_1_1E318(x, &root);
                }
                M709_TREE_PARENT(x)->parentColor &= ~1;
                M709_TREE_PARENT(M709_TREE_PARENT(x))->parentColor |= 1;
                fn_1_1E3E0(M709_TREE_PARENT(M709_TREE_PARENT(x)), &root);
            }
        }
    }
    root->parentColor &= ~1;
}

/* Rotate right. */
void fn_1_1E318(M709_TREENODE *x, M709_TREENODE **root)
{
    M709_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M709_TREE_PARENT(x)->left) {
        M709_TREE_PARENT(x)->left = y;
    }
    else {
        M709_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* Rotate left. */
void fn_1_1E3E0(M709_TREENODE *x, M709_TREENODE **root)
{
    M709_TREENODE *y = x->right;
    if (*root == x) {
        *root = y;
    }
    x->right = y->left;
    if (y->left) {
        y->left->parentColor = (u32)x | (y->left->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M709_TREE_PARENT(x)->left) {
        M709_TREE_PARENT(x)->left = y;
    }
    else {
        M709_TREE_PARENT(x)->right = y;
    }
    y->left = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

M709_TREE *fn_1_1E4A8(M709_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_C0 = NULL;
        if (del > 0) {
            fn_1_1E8D0(tree);
        }
    }
    return tree;
}

void fn_1_1E504(void *alloc) { }

void fn_1_1E508(M709_TREE *tree) { }

void fn_1_1E50C(void *alloc, M709_TREENODE *node, s32 num)
{
    fn_1_1E8D0(node);
}

void fn_1_1E534(void *alloc, void *pair) { }

/* ---- heap.cpp ---- */

extern const s32 lbl_1_rodata_1520; /* heap size (game.c) */
const s32 lbl_1_rodata_29B0 = 1; /* heap kind */

M709_MEMMAN *lbl_1_bss_C8;

static inline void *M709_HeapAlloc(s32 size)
{
    void *ptr;
    switch (lbl_1_rodata_29B0) {
        case 0:
            ptr = HuMemDirectMallocNum(HEAP_HEAP, size, 0x10000000);
            break;
        default:
            ptr = HuMemDirectMallocNum(HEAP_MODEL, size, 0x10000000);
            break;
    }
    return ptr;
}

void *fn_1_1E538(s32 size)
{
    return M709_HeapAlloc(size);
}

void fn_1_1E5BC(void)
{
    if (lbl_1_bss_C8 == NULL) {
        s32 size = lbl_1_rodata_1520;
        lbl_1_bss_C8 = fn_1_1EA2C(M709_HeapAlloc(size), size);
    }
}

/* ---- MSL pointer-to-member runtime (ptmf), as in m717 sub6 ---- */
#ifdef __MWERKS__
/* __ptmf_test: nonzero if the member pointer is set. */
asm s32 fn_1_1E688(register void *ptmf)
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
asm s32 fn_1_1E6B8(register void *a, register void *b)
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
asm void fn_1_1E6F4(void)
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
asm void fn_1_1E728(void)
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
asm void fn_1_1E75C(void)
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
asm void fn_1_1E784(void)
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
asm void *fn_1_1E7AC(register s32 offset, register void *src, register void *dst)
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

void *fn_1_1E7D0(u32 size)
{
    void *ptr;
    if (lbl_1_bss_C8 == NULL) {
        fn_1_1E5BC();
    }
    ptr = fn_1_1EC1C(lbl_1_bss_C8, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void *fn_1_1E850(u32 size)
{
    void *ptr;
    if (lbl_1_bss_C8 == NULL) {
        fn_1_1E5BC();
    }
    ptr = fn_1_1EC1C(lbl_1_bss_C8, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void fn_1_1E8D0(void *ptr)
{
    if (!lbl_1_bss_C8) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_1EA7C(lbl_1_bss_C8, ptr);
}

void fn_1_1E934(void *ptr)
{
    if (!lbl_1_bss_C8) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_1EA7C(lbl_1_bss_C8, ptr);
}

/* ---- heap.cpp: the block allocator ---- */

/* Takes size bytes from a free block, splitting it when 32 bytes or more are left. */
void *fn_1_1E998(M709_MEMMAN *man, M709_MEMBLOCK *block, s32 size)
{
    M709_MEMBLOCK *rest;
    s32 restSize;
    if (block == NULL) {
        return NULL;
    }
    restSize = block->size - size;
    if (restSize < 32) {
        block->size = -block->size;
        return block + 1;
    }
    rest = (M709_MEMBLOCK *)((u8 *)block + size);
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

M709_MEMMAN *fn_1_1EA2C(void *buf, s32 size)
{
    M709_MEMMAN *man = buf;
    fn_1_1EBA4(man, man + 1, size - sizeof(M709_MEMMAN));
    return man;
}

void fn_1_1EA7C(M709_MEMMAN *man, void *ptr)
{
    M709_MEMBLOCK *block;
    M709_MEMBLOCK *next;
    M709_MEMBLOCK *prev;
    if (ptr == NULL) {
        return;
    }
    block = (M709_MEMBLOCK *)ptr - 1;
    block->size = -block->size;
    block->freeNext = man->freeList;
    man->freeList = block;
    next = block->next;
    if (next->size > 0 && next > block) {
        block->size += next->size;
        block->next = next->next;
        next->next->prev = block;
        fn_1_1EB60(man, next);
    }
    prev = block->prev;
    if (prev->size > 0 && prev < block) {
        prev->size += block->size;
        prev->next = block->next;
        prev->next->prev = prev;
        fn_1_1EB60(man, block);
    }
}

/* Unlinks a block from the free list. */
void fn_1_1EB60(M709_MEMMAN *man, M709_MEMBLOCK *block)
{
    M709_MEMBLOCK **link;
    man->freeNum--;
    for (link = &man->freeList; *link != block; link = &(*link)->freeNext) { }
    *link = block->freeNext;
}

void fn_1_1EBA4(M709_MEMMAN *man, void *start, s32 size)
{
    M709_MEMBLOCK *first = (M709_MEMBLOCK *)(((u32)start + 31) & ~31);
    size = (size - ((u32)first - (u32)start)) & ~31;
    man->freeList = first;
    man->freeNum = 1;
    man->first = first;
    first->next = first;
    first->prev = first;
    first->size = size;
    first->freeNext = NULL;
}

void *fn_1_1EC1C(M709_MEMMAN *man, u32 size)
{
    size = ((size + 31) & ~31) + sizeof(M709_MEMBLOCK);
    return fn_1_1E998(man, fn_1_1EC84(man, size), size);
}

/* First fit: removes and returns the first free block of at least size bytes. */
M709_MEMBLOCK *fn_1_1EC84(M709_MEMMAN *man, u32 size)
{
    M709_MEMBLOCK **link = &man->freeList;
    while (*link) {
        M709_MEMBLOCK *block = *link;
        if (block->size >= size) {
            *link = block->freeNext;
            return block;
        }
        link = &block->freeNext;
    }
    return NULL;
}

/* ---- camera.cpp ---- */

static inline float M709_AngleWrap(M709_WRAPANGLE *a, float x)
{
    if (x < a->min) {
        return a->max - fmod(a->min - x, a->range);
    }
    else if (x >= a->max) {
        return a->min + fmod(x - a->max, a->range);
    }
    return x;
}

static inline float M709_Clamp1(float x)
{
    if (x < -1.0f) {
        return -1.0f;
    }
    if (x > 1.0f) {
        return 1.0f;
    }
    return x;
}

const HuVecF lbl_1_rodata_29FC = { 0.0f, 0.0f, 0.0f };

/* from m701DLL/lib:fn_1_12578 */
M709_COMPAD *fn_1_1ECDC(M709_COMPAD *pad, u16 camBit, float dir)
{
    pad->camBit = camBit;
    fn_1_1F41C(&pad->dir, -3.1415927f, 3.1415927f, dir);
    pad->stickX = 0.0f;
    pad->stickY = 0.0f;
    pad->btnDown = 0;
    pad->btn = 0;
    return pad;
}

/* from m701DLL/lib:fn_1_1260C */
M709_COMPAD *fn_1_1ED70(M709_COMPAD *pad, s16 del)
{
    if (pad && del > 0) {
        fn_1_1E8D0(pad);
    }
    return pad;
}

/* from m701DLL/lib:fn_1_12658 */
void fn_1_1EDBC(M709_COMPAD *pad, float dir)
{
    fn_1_1F28C(&pad->dir, dir);
    pad->stickX = 0.0f;
    pad->stickY = 0.0f;
    pad->btnDown = 0;
    pad->btn = 0;
}

/* from m701DLL/lib:fn_1_126C0 */
void fn_1_1EE24(M709_COMPAD *pad, u32 btn)
{
    pad->btn |= btn;
}

/* from m701DLL/lib:fn_1_126D0 */
void fn_1_1EE34(M709_COMPAD *pad, u32 btn)
{
    pad->btnDown |= btn;
}

/* from m701DLL/lib:fn_1_126E0 */
void fn_1_1EE44(M709_COMPAD *pad)
{
    pad->btnDown |= 0x200;
}

/* from m701DLL/lib:fn_1_126F0 */
void fn_1_1EE54(M709_COMPAD *pad)
{
    pad->btnDown |= 0x100;
}

/* from m701DLL/lib:fn_1_12700 */
void fn_1_1EE64(M709_COMPAD *pad)
{
    pad->btn |= 0x100;
}

/* from m701DLL/lib:fn_1_12710 */
void fn_1_1EE74(M709_COMPAD *pad, HuVecF *dir, float rate)
{
    HuVecF v;
    Mtx mtx;
    HuVecF pos;
    HuVecF up;
    HuVecF target;
    float ang;
    float half;
    float scale;
    float mag;
    float r;

    v = lbl_1_rodata_29FC;
    v.x = dir->x;
    v.z = dir->z;
    Hu3DCameraPosGet(pad->camBit, &pos, &up, &target);
    target.y = pos.y;
    C_MTXLookAt(mtx, &pos, &up, &target);
    PSMTXMultVecSR(mtx, &v, &v);
    ang = atan2(v.x, v.z);
    half = fn_1_1F2C8(&pad->dir, ang) * 0.5f;
    scale = 1.0 - fabs(half) / 3.141592653589793;
    mag = scale * PSVECMag(&v);
    if (rate < 0.1f) {
        r = 0.1f;
    }
    else if (rate > 1.0f) {
        r = 1.0f;
    }
    else {
        r = rate;
    }
    fn_1_1F304(&pad->dir, ang, r);
    pad->stickX = mag * sin(fn_1_1F414(&pad->dir));
    pad->stickY = -mag * cos(fn_1_1F414(&pad->dir));
}

/* from m701DLL/lib:fn_1_12940 */
void fn_1_1F0A4(M709_COMPAD *pad, MGPLAYER *player)
{
    s32 x = 56.0f * M709_Clamp1(pad->stickX / 10.0f);
    s32 y = 56.0f * M709_Clamp1(pad->stickY / 10.0f);

    MgPlayerPadSet(player, x, y, pad->btnDown, pad->btn | pad->btnDown);
    fn_1_1F240(pad);
}

/* from m701DLL/lib:fn_1_12ADC */
void fn_1_1F240(M709_COMPAD *pad)
{
    pad->stickX = pad->stickX * 0.9;
    pad->stickY = pad->stickY * 0.9;
    pad->btnDown = 0;
    pad->btn = 0;
}

/* from m701DLL/lib:fn_1_12B28 */
void fn_1_1F28C(M709_WRAPANGLE *a, float x)
{
    a->value = fn_1_1F378(a, x);
}

/* from m701DLL/lib:fn_1_12B64 */
float fn_1_1F2C8(M709_WRAPANGLE *a, float x)
{
    return fn_1_1F580(a, a->value, x);
}

/* from m701DLL/lib:fn_1_12BA0 */
void fn_1_1F304(M709_WRAPANGLE *a, float x, double rate)
{
    float d = fn_1_1F580(a, a->value, x);
    a->value = fn_1_1F378(a, a->value + rate * d);
}

/* from m701DLL/lib:fn_1_1E534 */
float fn_1_1F378(M709_WRAPANGLE *a, float x)
{
    return M709_AngleWrap(a, x);
}

/* from m701DLL/lib:fn_1_12CB0 */
float fn_1_1F414(M709_WRAPANGLE *a)
{
    return a->value;
}

/* from m701DLL/lib:fn_1_1B2D8 */
M709_WRAPANGLE *fn_1_1F41C(M709_WRAPANGLE *a, float lo, float hi, float x)
{
    a->min = lo < hi ? lo : hi;
    a->max = lo > hi ? lo : hi;
    a->range = a->max - a->min;
    a->value = M709_AngleWrap(a, x);
    return a;
}

/* from m701DLL/lib:fn_1_12E1C */
float fn_1_1F580(M709_WRAPANGLE *a, float from, float to)
{
    float t = M709_AngleWrap(a, to);
    float f = M709_AngleWrap(a, from);
    float d = t - f;
    float ad = d < 0.0f ? -d : d;

    if (ad < a->range * 0.5f) {
        return d;
    }
    return (a->range - ad) * (d < 0.0f ? 1 : -1);
}

/* Turns the view: pitch about the camera's right axis, then yaw about world Y. */
void fn_1_1F798(M709_CAMERA *cam, float pitch, float yaw)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    Mtx pitchMtx;
    Mtx yawMtx;

    fn_1_1FB7C(cam, &right, &up, &back);
    PSMTXRotAxisRad(pitchMtx, &right, 0.017453292f * pitch);
    PSMTXRotRad(yawMtx, 'Y', 0.017453292f * yaw);
    PSMTXConcat(pitchMtx, yawMtx, rot);
    PSMTXMultVecSR(rot, &back, &back);
    PSMTXMultVecSR(rot, &up, &cam->up);
    PSVECSubtract(&cam->pos, &back, &cam->target);
}

/* Sets the pitch (degrees) about the camera's right axis. */
void fn_1_1F85C(M709_CAMERA *cam, float pitch)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    float xx, zz;
    float len;

    fn_1_1FB7C(cam, &right, &up, &back);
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
void fn_1_1FAB4(M709_CAMERA *cam, float roll)
{
    HuVecF dir;
    Mtx rot;
    PSVECSubtract(&cam->target, &cam->pos, &dir);
    PSMTXRotAxisRad(rot, &dir, 0.017453292f * roll);
    PSMTXMultVec(rot, &cam->up, &cam->up);
}

/* Levels the camera: up becomes perpendicular to the right axis in the horizontal plane. */
void fn_1_1FB20(M709_CAMERA *cam)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    fn_1_1FB7C(cam, &right, &up, &back);
    right.y = 0.0f;
    PSVECCrossProduct(&back, &right, &cam->up);
}

void fn_1_1FB7C(M709_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back)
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

void fn_1_1FC24(M709_CAMERA *cam, Mtx out)
{
    C_MTXLookAt(out, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(out, out);
}

/* Moves the camera by a vector given in view space. */
void fn_1_1FC78(M709_CAMERA *cam, HuVecF *ofs)
{
    Mtx m;
    HuVecF world;
    C_MTXLookAt(m, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(m, m);
    PSMTXMultVecSR(m, ofs, &world);
    fn_1_1FCE0(cam, &world);
}

void fn_1_1FCE0(M709_CAMERA *cam, HuVecF *ofs)
{
    PSVECAdd(ofs, &cam->target, &cam->target);
    PSVECAdd(ofs, &cam->pos, &cam->pos);
}

void fn_1_1FD34(M709_CAMERA *cam)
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
void fn_1_1FDC8(M709_CAMERA *cam, HuVecF *pos)
{
    HuVecF ofs;
    PSVECSubtract(pos, &cam->pos, &ofs);
    cam->pos.x = pos->x;
    cam->pos.y = pos->y;
    cam->pos.z = pos->z;
    PSVECAdd(&cam->target, &ofs, &cam->target);
}

/* Moves the camera to the point t of the way from a to b, keeping the view direction. */
void fn_1_1FE34(M709_CAMERA *cam, HuVecF *a, HuVecF *b, float t)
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

void fn_1_1FEEC(M709_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosSetV(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_1FF2C(M709_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_1FF6C(M709_CAMERA *cam)
{
    Hu3DShadowPosSet(&cam->pos, &cam->up, &cam->target);
}

/* ---- camera_ut0.cpp ---- */

static inline void M709_CamFitInit(M709_CAMFIT *fit)
{
    fit->pts.cap = 0;
    fit->pts.size = 0;
    fit->pts.data = NULL;
    fit->rad.cap = 0;
    fit->rad.size = 0;
    fit->rad.data = NULL;
}

static inline void M709_CamFitKill(M709_CAMFIT *fit)
{
    if (fit->rad.data) {
        fn_1_1E8D0(fit->rad.data);
    }
    fn_1_21CF0(&fit->pts, 0);
}

/* Moves cam so that every target sphere fits in the view; returns the distance. */
float fn_1_1FFA4(M709_CAMERA *cam, M709_FITVIEW *view, M709_VECTOR *targets)
{
    M709_CAMFIT fit;
    float dist;
    M709_CamFitInit(&fit);
    fn_1_204B8(&fit, cam, view, targets);
    dist = fit.dist;
    M709_CamFitKill(&fit);
    return dist;
}

M709_CAMFIT *fn_1_20070(M709_CAMFIT *fit, s16 del)
{
    if (fit) {
        if (&fit->rad && &fit->rad && &fit->rad && fit->rad.data) {
            fn_1_1E8D0(fit->rad.data);
        }
        if (&fit->pts && &fit->pts) {
            fn_1_21CF0(&fit->pts, 0);
        }
        if (del > 0) {
            fn_1_1E8D0(fit);
        }
    }
    return fit;
}

M709_VECTOR *fn_1_2013C(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1E8D0(vec->data);
        }
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

M709_VECTOR *fn_1_201D0(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1E8D0(vec->data);
        }
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

/* As fn_1_1FFA4 for one target. */
float fn_1_2025C(M709_CAMERA *cam, M709_FITVIEW *view, M709_FITTARGET *target)
{
    M709_VECTOR targets;
    M709_CAMFIT fit;
    float dist;
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_21250(&targets, 1, &target);
    M709_CamFitInit(&fit);
    fn_1_204B8(&fit, cam, view, &targets);
    dist = fit.dist;
    M709_CamFitKill(&fit);
    if (targets.data) {
        fn_1_1E8D0(targets.data);
    }
    return dist;
}

M709_VECTOR *fn_1_20398(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1E8D0(vec->data);
        }
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

M709_VECTOR *fn_1_2042C(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1E8D0(vec->data);
        }
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

void fn_1_204B8(M709_CAMFIT *fit, M709_CAMERA *cam, M709_FITVIEW *view, M709_VECTOR *targets)
{
    if (fn_1_20548(fit, cam, targets) > 0) {
        fn_1_20710(fit, view);
        fn_1_208B0(fit);
        fn_1_20B88(fit);
        fn_1_20C5C(fit, view);
        fn_1_20F6C(fit, cam);
    }
}

/* Collects the targets with a radius, in view space. */
s32 fn_1_20548(M709_CAMFIT *fit, M709_CAMERA *cam, M709_VECTOR *targets)
{
    s32 num = targets->size;
    s32 i;
    if (num <= 0) {
        return 0;
    }
    C_MTXLookAt(fit->view, &cam->pos, &cam->up, &cam->target);
    fn_1_21C94(&fit->pts);
    fit->rad.size = 0;
    fn_1_21A70(&fit->pts, num);
    fn_1_21348(&fit->rad, num);
    for (i = 0; i < num; i++) {
        M709_FITTARGET *target = ((M709_FITTARGET **)targets->data)[i];
        float radius = target->radius;
        if (!(radius <= 0.0f)) {
            fn_1_2147C(&fit->pts, (HuVecF *)fit->pts.data + fit->pts.size, 1, &target->pos);
            fn_1_64F8(&fit->rad, (u32 *)fit->rad.data + fit->rad.size, 1, (u32 *)&radius);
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

void fn_1_20710(M709_CAMFIT *fit, M709_FITVIEW *view)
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
void fn_1_208B0(M709_CAMFIT *fit)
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

void fn_1_20B88(M709_CAMFIT *fit)
{
    fit->halfW = (fit->maxX - fit->minX) * 0.5f / fit->scaleX;
    fit->halfH = (fit->maxY - fit->minY) * 0.5f / fit->scaleY;
    fit->dist = (fit->halfW > fit->halfH) ? fit->halfW : fit->halfH;
}

/* Widens the bounds to the view's aspect ratio and adds the margins. */
void fn_1_20C5C(M709_CAMFIT *fit, M709_FITVIEW *view)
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


/* from m727DLL/lib:fn_1_FFD4 */
void fn_1_20F6C(M709_CAMFIT *fit, M709_CAMERA *cam)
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

void fn_1_21034(M709_FITVIEW *view)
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

/* from m727DLL/lib:fn_1_10130 */
void fn_1_210C8(M709_FITVIEW *view, u16 bit)
{
    float fov;
    float near;
    float far;
    Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
    Hu3DCameraPerspectiveSet(bit, 57.29578f * view->fov, near, far, view->w / view->h);
}

/* Reads the fov of a Hu3D camera into the view (in radians). */
void fn_1_21140(M709_FITVIEW *view, u16 bit)
{
    float tmp;
    Hu3DCameraPerspectiveGet(bit, &view->fov, &tmp, &tmp);
    view->fov = 0.017453292f * view->fov;
}

M709_VECTOR *fn_1_21198(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_21CF0(vec, 0);
        }
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

M709_VECTOR *fn_1_211F8(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_21CF0(vec, 0);
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

void fn_1_21250(M709_VECTOR *vec, s32 num, void *value)
{
    if (num) {
        u32 *data;
        u32 n;
        if ((u32)num > 0x3FFFFFFF) {
            fprintf(M709_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_1E7D0(num * 4);
        if (data == NULL) {
            fprintf(M709_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        vec->data = data;
        vec->size = num;
        vec->cap = num;
        for (n = num; n; n--) {
            *data++ = *(u32 *)value;
        }
    }
}

/* vector<T *>::reserve(num) */
void fn_1_21348(M709_VECTOR *vec, u32 num)
{
    M709_VectorReserve(vec, num, 4, 0x3FFFFFFF);
}

void fn_1_2147C(M709_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    M709_VectorInsert(vec, pos, num, value, sizeof(HuVecF), 0x15555555);
}

void fn_1_21A70(M709_VECTOR *vec, u32 num)
{
    M709_VectorReserve(vec, num, sizeof(HuVecF), 0x15555555);
}

void fn_1_21C94(M709_VECTOR *vec)
{
    vec->size = 0;
}

void *fn_1_21CF0(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        vec->size = 0;
        if (vec->data) {
            fn_1_1E8D0(vec->data);
        }
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}
/* from m756DLL lib fn_1_15498 */
extern void *lbl_1_data_18A8[8];
static inline void M709_CamFromQuat(M709_CAMERA *cam, HuVecF *pos, Quaternion *rot)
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

void fn_1_21D94(M709_CAMERA *cam, M709_CAMQUAT *src)
{
    M709_CamFromQuat(cam, &src->pos, &src->rot);
}

void fn_1_21E34(M709_CAMERA *cam, M709_CAMQUAT *dst)
{
    Mtx m;
    fn_1_1FC24(cam, m);
    dst->pos.x = cam->pos.x;
    dst->pos.y = cam->pos.y;
    dst->pos.z = cam->pos.z;
    C_QUATMtx(&dst->rot, m);
}

void fn_1_21E98(M709_CAMERA *cam, M709_CAMQUAT *a, M709_CAMQUAT *b, float t)
{
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    C_QUATSlerp(&a->rot, &b->rot, &rot, t);
    PSVECScale(&a->pos, &va, 1.0f - t);
    PSVECScale(&b->pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M709_CamFromQuat(cam, &pos, &rot);
}

void fn_1_21FA8(M709_CAMERA *cam, M709_CAMERA *a, M709_CAMERA *b, float t)
{
    Mtx m;
    M709_CAMQUAT qa;
    M709_CAMQUAT qb;
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    fn_1_1FC24(a, m);
    qa.pos.x = a->pos.x;
    qa.pos.y = a->pos.y;
    qa.pos.z = a->pos.z;
    C_QUATMtx(&qa.rot, m);
    fn_1_1FC24(b, m);
    qb.pos.x = b->pos.x;
    qb.pos.y = b->pos.y;
    qb.pos.z = b->pos.z;
    C_QUATMtx(&qb.rot, m);
    C_QUATSlerp(&qa.rot, &qb.rot, &rot, t);
    PSVECScale(&qa.pos, &va, 1.0f - t);
    PSVECScale(&qb.pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M709_CamFromQuat(cam, &pos, &rot);
}

M709_CAMMOTION *fn_1_22118(M709_CAMMOTION *cam, u32 dataNum, u16 camBit)
{
    cam->model.id = -1;
    fn_1_28E4C(&cam->listener, 1002);
    cam->vtbl = lbl_1_data_18A8;
    cam->listener.vtbl = &lbl_1_data_18A8[2];
    cam->motion = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_22240(cam, camBit);
    fn_1_2CFC8(&cam->model, 0x40000002);
    return cam;
}

/* from m756DLL lib fn_1_15530 */
M709_CAMMOTION *fn_1_221B0(M709_CAMMOTION *cam, s16 del)
{
    if (cam) {
        cam->vtbl = lbl_1_data_18A8;
        cam->listener.vtbl = &lbl_1_data_18A8[2];
        Hu3DMotionKill(cam->motion);
        fn_1_28F28(&cam->listener, 0);
        if (cam) {
            fn_1_2CF80(&cam->model, -1);
        }
        if (del > 0) {
            fn_1_1E8D0(cam);
        }
    }
    return cam;
}

/* from m756DLL lib fn_1_155C0 */
void fn_1_22240(M709_CAMMOTION *cam, u16 camBit)
{
    fn_1_2CF80(&cam->model, Hu3DModelCameraCreate(cam->motion, camBit));
    Hu3DCameraMotionStart(cam->model.id, camBit);
    fn_1_2D35C(&cam->model, 0);
    fn_1_2E124(&cam->model, 1.0f, 1);
}

/* from m756DLL lib fn_1_20F6C */
void fn_1_222CC(M709_CAMMOTION *cam, u16 camBit)
{
    if (fn_1_2237C(cam)) {
        Hu3DCameraMotionOn(cam->model.id, camBit);
    }
}

/* from m756DLL lib fn_1_156A8 */
void fn_1_22328(M709_CAMMOTION *cam)
{
    if (fn_1_2237C(cam)) {
        Hu3DCameraMotionOff(cam->model.id);
    }
}

/* from m756DLL lib fn_1_239B0 */
u8 fn_1_2237C(M709_CAMMOTION *cam)
{
    return cam->model.id != -1;
}

/* from m756DLL lib fn_1_15730 */
float fn_1_223B0(M709_CAMMOTION *cam)
{
    float max;
    if (cam->model.id == -1) {
        return 0.0f;
    }
    max = fn_1_2E088(&cam->model);
    return fn_1_2DF9C(&cam->model) / max;
}

/* from m756DLL lib fn_1_210C8 */
void fn_1_22428(M709_CAMMOTION *cam)
{
    if (cam->model.id != -1 && fn_1_2E2CC(&cam->model)) {
        fn_1_2CF80(&cam->model, -1);
    }
}

/* from m756DLL lib fn_1_15808 */
void fn_1_22488(M709_LISTENER *listener)
{
    fn_1_22428((M709_CAMMOTION *)((u8 *)listener - 4));
}

/* from m756DLL lib fn_1_15810 */
M709_CAMMOTION *fn_1_22490(M709_LISTENER *listener, s16 del)
{
    return fn_1_221B0((M709_CAMMOTION *)((u8 *)listener - 4), del);
}

/* from m756DLL lib fn_1_15818 */
M709_MODEL *fn_1_22498(M709_MODEL *model, s16 del)
{
    if (model) {
        fn_1_2CF80(model, -1);
        if (del > 0) {
            fn_1_1E8D0(model);
        }
    }
    return model;
}
/* camera motion vtable: rtti words, then dtor/event entries */
void *lbl_1_data_18A8[8] = { NULL, NULL, NULL, NULL, fn_1_22490, fn_1_22488, fn_1_221B0, fn_1_22428 };



/* ---- camera_ut1.cpp ---- */


/* ---- chara_motion.cpp ---- */

/* Motion names by the low 16 bits of their data number, for the warning in fn_1_22DDC. */
char *lbl_1_data_2134[196] = {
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

M709_CHARMODEL *fn_1_224F0(M709_CHARMODEL *chr, s32 charNo, s32 type)
{
    fn_1_2CD08(&chr->model, charNo, type);
    chr->charNo = charNo;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    CharMotionDataClose(chr->charNo);
    return chr;
}

M709_VECTOR *fn_1_2257C(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_23620(vec, 0);
        }
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

M709_VECTOR *fn_1_225DC(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_23620(vec, 0);
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

M709_MODEL *fn_1_22634(M709_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            fn_1_2CF80(model, -1);
        }
        if (del > 0) {
            fn_1_1E8D0(model);
        }
    }
    return model;
}

M709_CHARMODEL *fn_1_22694(M709_CHARMODEL *chr)
{
    chr->model.id = -1;
    chr->charNo = -1;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    return chr;
}

M709_CHARMODEL *fn_1_226EC(M709_CHARMODEL *chr, s16 del)
{
    if (chr) {
        M709_CHARMOTFUNC func;
        func.func = CharMotionKill;
        func.charNo = chr->charNo;
        fn_1_22F70(chr->motions.data, (M709_CHARMOT *)chr->motions.data + chr->motions.size, &func);
        CharMotionDataClose(chr->charNo);
        if (&chr->motions && &chr->motions) {
            fn_1_23620(&chr->motions, 0);
        }
        if (chr && chr) {
            fn_1_2CF80(&chr->model, -1);
        }
        if (del > 0) {
            fn_1_1E8D0(chr);
        }
    }
    return chr;
}

void fn_1_22800(M709_CHARMODEL *chr, s16 id, s32 charNo)
{
    fn_1_2CF80(&chr->model, id);
    chr->charNo = charNo;
}

static inline s16 M709_CharMotAdd(M709_CHARMODEL *chr, u32 dataNum)
{
    s16 motId = CharMotionCreate(chr->charNo, dataNum);
    M709_CHARMOT entry;
    entry.dataNum = dataNum;
    entry.motId = motId;
    fn_1_22FE8(&chr->motions, (M709_CHARMOT *)chr->motions.data + chr->motions.size, 1, &entry);
    CharMotionDataClose(chr->charNo);
    return motId;
}

void fn_1_22844(M709_CHARMODEL *chr, u32 dataNum)
{
    M709_CharMotAdd(chr, dataNum);
}

void fn_1_228D4(M709_CHARMODEL *chr, u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    u32 *p;
    for (p = dataNum; p != end; p++) {
        M709_CharMotAdd(chr, *p);
    }
}

void fn_1_2298C(M709_CHARMODEL *chr, u32 dataNum, u32 attr)
{
    s16 cur;
    s16 motId;
    if (CharMotionEndCheck(chr->charNo)) {
        cur = -1;
    }
    else {
        cur = Hu3DMotionIDGet(chr->model.id);
    }
    motId = fn_1_22DDC(chr, dataNum);
    if (motId != cur) {
        CharMotionSet(chr->charNo, motId);
        fn_1_2D000(&chr->model, (0x40000007 & ~attr) | 0x40000000);
        fn_1_2CFC8(&chr->model, attr & 0x40000007);
    }
}

void fn_1_22A5C(M709_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr)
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
    motId = fn_1_22DDC(chr, dataNum);
    if (motId != cur) {
        CharModelAttrSet(chr->charNo, 0x40000002);
        CharMotionShiftSet(chr->charNo, motId, shift, start, attr);
    }
}

void fn_1_22B4C(M709_CHARMODEL *chr, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_22DDC(chr, dataNum), attr);
}

void fn_1_22B88(M709_CHARMODEL *chr, float time)
{
    CharMotionTimeSet(chr->charNo, time);
}

float fn_1_22BC4(M709_CHARMODEL *chr)
{
    if (CharMotionShiftIDGet(chr->charNo) >= 0) {
        return CharMotionShiftTimeGet(chr->charNo) - 1.0f;
    }
    return CharMotionTimeGet(chr->charNo);
}

float fn_1_22C30(M709_CHARMODEL *chr)
{
    return CharMotionMaxTimeGet(chr->charNo);
}

u8 fn_1_22C64(M709_CHARMODEL *chr)
{
    return CharMotionEndCheck(chr->charNo) != 0;
}

u32 fn_1_22CA8(M709_CHARMODEL *chr)
{
    return (u32)(s32)(s16)CharMotionShiftIDGet(chr->charNo) >> 31;
}

void fn_1_22CE4(M709_CHARMODEL *chr, u32 dataNum)
{
    s16 id = chr->model.id;
    Hu3DMotionOverlaySet(id, fn_1_22DDC(chr, dataNum));
}

void fn_1_22D38(M709_CHARMODEL *chr)
{
    CharModelAttrReset(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 1);
}

void fn_1_22D80(M709_CHARMODEL *chr)
{
    CharModelAttrSet(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 0);
}

u8 fn_1_22DC8(M709_CHARMOT *entry, u32 dataNum)
{
    return entry->dataNum == dataNum;
}

/* Motion id for a data number, loading it the first time it is asked for. */
s16 fn_1_22DDC(M709_CHARMODEL *chr, u32 dataNum)
{
    M709_CHARMOT *begin = chr->motions.data;
    M709_CHARMOT *end = begin + chr->motions.size;
    M709_CHARMOT *it;
    for (it = begin; it != end; it++) {
        if (fn_1_22DC8(it, dataNum)) {
            break;
        }
    }
    if (it == end) {
        printf("****** Requested %s is not registered.\n", lbl_1_data_2134[dataNum & 0xFFFF]);
        M709_CharMotAdd(chr, dataNum);
        return ((M709_CHARMOT *)chr->motions.data)[chr->motions.size - 1].motId;
    }
    return it->motId;
}

void fn_1_22F70(M709_CHARMOT *begin, M709_CHARMOT *end, M709_CHARMOTFUNC *func)
{
    for (; begin != end; begin++) {
        func->func(func->charNo, begin->motId);
    }
}

void fn_1_22FE8(M709_VECTOR *vec, M709_CHARMOT *pos, s32 num, M709_CHARMOT *value)
{
    M709_VectorInsert(vec, pos, num, value, sizeof(M709_CHARMOT), 0x1FFFFFFF);
}

void *fn_1_23620(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_236AC(vec);
        if (vec->data) {
            fn_1_1E8D0(vec->data);
        }
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

void fn_1_236AC(M709_VECTOR *vec)
{
    vec->size = 0;
}

/* ---- debug.cpp ---- */

void fn_1_23708(void) { }

void fn_1_2370C(void) { }

M709_DEBUGCAM *fn_1_23710(M709_DEBUGCAM *dbg)
{
    dbg->flag7 = 0;
    dbg->flag6 = 0;
    dbg->flag5 = 1;
    fn_1_1FD34(&dbg->cam);
    return dbg;
}

void fn_1_23774(M709_DEBUGCAM *dbg, s32 a, s32 b) { }

M709_CAMERA *fn_1_23778(M709_CAMERA *dst, M709_CAMERA *src)
{
    *dst = *src;
    return dst;
}

/* ---- event.cpp: CEventBroadcaster and its std::map / std::set / priority_queue code ---- */

M709_BROADCASTER *lbl_1_bss_D0;
extern void *lbl_1_bss_14; /* game.c */

/* CEventReceiver vtables: slot 3 is OnEvent, pure in the base. */
void *lbl_1_data_24E0[4] = { NULL, NULL, fn_1_245AC, NULL };
void *lbl_1_data_24F0[4] = { NULL, NULL, fn_1_27B68, NULL };

#define M709_SET_END(set) ((M709_TREENODE *)&(set)->root)
#define M709_SET_PARENT(node, parent) ((node)->parentColor = (u32)(parent) | ((node)->parentColor & 1))

static inline M709_TREENODE *M709_TreeMin(M709_TREENODE *node)
{
    while (node->left) {
        node = node->left;
    }
    return node;
}

/* In-order successor; the header (end) follows the last node. */
static inline M709_TREENODE *M709_TreeNext(M709_TREENODE *node)
{
    M709_TREENODE *parent;
    if (node->right) {
        return M709_TreeMin(node->right);
    }
    while (node != (parent = M709_TREE_PARENT(node))->left) {
        node = parent;
    }
    return parent;
}

/* Links a new node under parent and rebalances. */
static inline void M709_TreeLink(u32 *size, M709_TREENODE **rootp, M709_TREENODE **leftmostp, M709_TREENODE *parent, u8 left,
    u8 leftmost, M709_TREENODE *node)
{
    node->right = NULL;
    node->left = NULL;
    M709_SET_PARENT(node, parent);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    (*size)++;
    fn_1_1DED8(node, *rootp);
    if (leftmost) {
        *leftmostp = node;
    }
}

static inline void M709_BroadcasterInit(M709_BROADCASTER *bc)
{
    u8 comp;
    u8 alloc;
    u8 qcomp;
    M709_VECTOR empty;
    fn_1_258F4(&bc->channels, &comp, &alloc);
    empty.cap = 0;
    empty.size = 0;
    empty.data = NULL;
    fn_1_28864(&bc->queue, &qcomp, &empty);
    fn_1_27DE0(&empty, 0);
    lbl_1_bss_D0 = bc;
    bc->frame = 0;
    bc->time = 0.0f;
}

M709_BROADCASTER *fn_1_237D8(M709_BROADCASTER *bc)
{
    M709_BroadcasterInit(bc);
    return bc;
}

M709_EVQUEUE *fn_1_23890(M709_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue && queue) {
            fn_1_27DE0(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_1E8D0(queue);
        }
    }
    return queue;
}

M709_EVQUEUE *fn_1_238F8(M709_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue) {
            fn_1_27DE0(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_1E8D0(queue);
        }
    }
    return queue;
}

M709_VECTOR *fn_1_23958(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_27DE0(vec, 0);
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

M709_TREE *fn_1_239B0(M709_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_24FC0(map, (M709_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_1E8D0(map);
        }
    }
    return map;
}

static inline void M709_BroadcasterKill(M709_BROADCASTER *bc)
{
    lbl_1_bss_D0 = NULL;
    if (&bc->queue && &bc->queue && &bc->queue) {
        fn_1_27DE0(&bc->queue.events, 0);
    }
    if (bc && bc && bc->channels.root) {
        fn_1_24FC0(&bc->channels, (M709_CHNODE *)bc->channels.root);
    }
}

M709_BROADCASTER *fn_1_23A34(M709_BROADCASTER *bc, s16 del)
{
    if (bc) {
        M709_BroadcasterKill(bc);
        if (del > 0) {
            fn_1_1E8D0(bc);
        }
    }
    return bc;
}

/* Subscribes value to channel ch, adding the channel the first time. */
void fn_1_23B00(M709_TREE *map, s32 ch, void *value)
{
    M709_INSRESULT result;
    M709_CHNODE *it;
    fn_1_24DFC(&it, map, &ch);
    if (it == (M709_CHNODE *)M709_TREE_END(map)) {
        M709_SET set;
        M709_CHPAIR pair;
        M709_CHPAIR copy;
        M709_INSRESULT ins;
        u8 comp;
        u8 alloc;
        fn_1_25FD4(&set, &comp, &alloc);
        fn_1_27A30(&pair, ch, &set);
        copy.ch = pair.ch;
        fn_1_25ED0(&copy.set, &pair.set);
        fn_1_257A0(&ins, map, &copy);
        it = ins.node;
        if (copy.set.root) {
            fn_1_25934(&copy.set, copy.set.root);
        }
        if (pair.set.root) {
            fn_1_25934(&pair.set, pair.set.root);
        }
        if (set.root) {
            fn_1_25934(&set, set.root);
        }
    }
    fn_1_25D94(&result, &it->set, &value);
}

M709_CHPAIR *fn_1_23CAC(M709_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_25934(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_1E8D0(pair);
        }
    }
    return pair;
}

M709_CHPAIR *fn_1_23D40(M709_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_25934(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_1E8D0(pair);
        }
    }
    return pair;
}

/* Unsubscribes value from every channel. */
void fn_1_23DD4(M709_TREE *map, void *value)
{
    M709_TREENODE *it = map->leftmost;
    M709_TREENODE *end = M709_TREE_END(map);
    while (it != end) {
        fn_1_24D60(&((M709_CHNODE *)it)->set, &value);
        fn_1_24F08(&it);
    }
}

void *fn_1_23E64(void *owner)
{
    M709_BROADCASTER *bc;
    lbl_1_bss_14 = owner;
    bc = fn_1_1E7D0(sizeof(M709_BROADCASTER));
    if (bc) {
        M709_BroadcasterInit(bc);
    }
    return owner;
}

void *fn_1_23F38(void *owner, s16 del)
{
    if (owner) {
        M709_BROADCASTER *bc = lbl_1_bss_D0;
        if (bc) {
            M709_BroadcasterKill(bc);
            fn_1_1E8D0(bc);
        }
        if (owner) {
            lbl_1_bss_14 = NULL;
        }
        if (del > 0) {
            fn_1_1E8D0(owner);
        }
    }
    return owner;
}

/* Advances the clock one frame and delivers the queued messages that are due. */
void fn_1_2403C(void)
{
    M709_BROADCASTER *bc = lbl_1_bss_D0;
    float time;
    if (bc) {
        bc->frame++;
        time = fn_1_27BC0(bc->frame);
        bc->time = time;
        while (bc->queue.events.size) {
            M709_EVENT *event = bc->queue.events.data;
            if (event->time > time) {
                break;
            }
            fn_1_2410C(bc, (M709_EVMSG *)event);
            fn_1_2874C(&bc->queue);
        }
    }
}

static inline void M709_Dispatch(M709_BROADCASTER *bc, M709_EVMSG *msg)
{
    M709_CHNODE *it;
    fn_1_24DFC(&it, &bc->channels, &msg->ch);
    if (it != (M709_CHNODE *)M709_TREE_END(&bc->channels) && it->set.size) {
        M709_EVFUNC func;
        M709_TREENODE *node;
        M709_TREENODE *end = M709_SET_END(&it->set);
        func.func = fn_1_242D4;
        func.msg = msg;
        for (node = it->set.leftmost; node != end; fn_1_24F08(&node)) {
            func.func((M709_EVRECV *)node->key, func.msg);
        }
    }
    else {
        printf("CEventBroadcaster::WARNING\nlistener not found in ch.%d\n", msg->ch);
    }
}

void fn_1_2410C(M709_BROADCASTER *bc, M709_EVMSG *msg)
{
    M709_Dispatch(bc, msg);
}

u8 fn_1_242D4(M709_EVRECV *recv, M709_EVMSG *msg)
{
    ((void (*)(M709_EVRECV *, M709_EVMSG *))recv->vtbl[3])(recv, msg);
    return 0;
}

static inline void M709_Send(M709_EVMSG *msg, float delay)
{
    M709_BROADCASTER *bc = lbl_1_bss_D0;
    if (bc) {
        if (delay > 0.0f) {
            M709_EVENT event;
            float time = bc->time + delay;
            event.ch = msg->ch;
            event.p1 = msg->p1;
            event.p2 = msg->p2;
            event.time = time;
            fn_1_287D0(&bc->queue, &event);
        }
        else {
            M709_Dispatch(bc, msg);
        }
    }
}

void fn_1_24314(M709_EVMSG *msg, float delay)
{
    M709_Send(msg, delay);
}

/* CEventReceiver ctor and dtor. */
M709_EVRECV *fn_1_24590(M709_EVRECV *recv)
{
    recv->vtbl = lbl_1_data_24F0;
    recv->vtbl = lbl_1_data_24E0;
    return recv;
}

M709_EVRECV *fn_1_245AC(M709_EVRECV *recv, s16 del)
{
    if (recv) {
        M709_BROADCASTER *bc;
        recv->vtbl = lbl_1_data_24E0;
        bc = lbl_1_bss_D0;
        if (bc) {
            fn_1_23DD4(&bc->channels, recv);
        }
        if (recv) {
            recv->vtbl = lbl_1_data_24F0;
        }
        if (del > 0) {
            fn_1_1E8D0(recv);
        }
    }
    return recv;
}

void fn_1_24698(M709_EVRECV *recv, s32 ch)
{
    fn_1_23B00(&lbl_1_bss_D0->channels, ch, recv);
}

void fn_1_246EC(s32 ch, s32 p1, s32 p2, float delay)
{
    M709_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = p2;
    M709_Send(&msg, delay);
}

void fn_1_249B0(s32 ch, s32 p1, float delay)
{
    M709_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = 0;
    M709_Send(&msg, delay);
}

M709_TREE *fn_1_24C68(M709_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_24FC0(map, (M709_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_1E8D0(map);
        }
    }
    return map;
}

M709_SET *fn_1_24CE4(M709_SET *set, s16 del)
{
    if (set) {
        if (set->root) {
            fn_1_25934(set, set->root);
        }
        if (del > 0) {
            fn_1_1E8D0(set);
        }
    }
    return set;
}

/* set::erase(value): 1 if it was there. */
u8 fn_1_24D60(M709_SET *set, void **value)
{
    M709_TREENODE *it;
    fn_1_26014(&it, set, value);
    if (it == M709_SET_END(set)) {
        return 0;
    }
    fn_1_26B14(set, &it);
    return 1;
}

/* map::find (signed keys). */
void fn_1_24DFC(M709_CHNODE **result, M709_TREE *map, s32 *ch)
{
    M709_CHNODE *node = (M709_CHNODE *)map->root;
    M709_CHNODE *lower = (M709_CHNODE *)M709_TREE_END(map);
    while (node) {
        if (!(node->ch < *ch)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == (M709_CHNODE *)M709_TREE_END(map) || *ch < lower->ch) {
        *result = (M709_CHNODE *)M709_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* iterator++ */
void fn_1_24F08(M709_TREENODE **it)
{
    *it = M709_TreeNext(*it);
}

/* Destroys a channel subtree with its listener sets. */
void fn_1_24FC0(M709_TREE *map, M709_CHNODE *node)
{
    if (node->left) {
        fn_1_24FC0(map, node->left);
    }
    if (node->right) {
        fn_1_24FC0(map, node->right);
    }
    fn_1_23CAC((M709_CHPAIR *)&node->ch, -1);
    fn_1_1E8D0(node);
}

void *fn_1_25788(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_25790(void *tree)
{
    return tree;
}

void *fn_1_25794(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_2579C(void *tree)
{
    return tree;
}

/* map::insert(pair) */
void fn_1_257A0(M709_INSRESULT *result, M709_TREE *map, void *pair)
{
    M709_CHPAIR *value = pair;
    M709_CHNODE *found = NULL;
    M709_CHNODE *parent = (M709_CHNODE *)M709_TREE_END(map);
    M709_CHNODE *node = (M709_CHNODE *)map->root;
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
        result->node = fn_1_260FC(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void *fn_1_258F4(M709_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M709_TREE_END(map);
    return map;
}

void fn_1_25934(M709_SET *set, M709_TREENODE *node)
{
    if (node->left) {
        fn_1_25934(set, node->left);
    }
    if (node->right) {
        fn_1_25934(set, node->right);
    }
    fn_1_1E8D0(node);
}

/* set::insert(value) */
void fn_1_25D94(M709_INSRESULT *result, M709_SET *set, void **value)
{
    M709_TREENODE *found = NULL;
    M709_TREENODE *parent = M709_SET_END(set);
    M709_TREENODE *node = set->root;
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
        result->node = fn_1_2623C(set, parent, left, leftmost, value);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

/* set copy constructor */
M709_SET *fn_1_25ED0(M709_SET *dst, M709_SET *src)
{
    dst->size = src->size;
    dst->root = src->root;
    dst->leftmost = src->leftmost;
    if (src->root) {
        dst->root = fn_1_26388(dst, src->root);
        M709_SET_PARENT(dst->root, M709_SET_END(dst));
        dst->leftmost = M709_TreeMin(dst->root);
    }
    else {
        dst->leftmost = M709_SET_END(dst);
    }
    return dst;
}

void *fn_1_25FD4(M709_SET *set, u8 *comp, u8 *alloc)
{
    set->size = 0;
    set->root = NULL;
    set->leftmost = M709_SET_END(set);
    return set;
}

/* set::find */
void fn_1_26014(M709_TREENODE **result, M709_SET *set, void **value)
{
    M709_TREENODE *node = set->root;
    M709_TREENODE *lower = M709_SET_END(set);
    while (node) {
        if (!(node->key < (u32)*value)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M709_SET_END(set) || (u32)*value < lower->key) {
        *result = M709_SET_END(set);
    }
    else {
        *result = lower;
    }
}

M709_CHNODE *fn_1_260FC(M709_TREE *map, M709_CHNODE *parent, u8 left, u8 leftmost, void *pair)
{
    M709_CHNODE *node;
    if (map->size > (u32)-2) {
        fprintf(M709_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1E7D0(sizeof(M709_CHNODE));
    if (node == NULL) {
        fprintf(M709_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    fn_1_27C6C(&map->root, (M709_CHPAIR *)&node->ch, pair);
    M709_TreeLink(&map->size, &map->root, &map->leftmost, (M709_TREENODE *)parent, left, leftmost, (M709_TREENODE *)node);
    return node;
}

M709_TREENODE *fn_1_2623C(M709_SET *set, M709_TREENODE *parent, u8 left, u8 leftmost, void **value)
{
    M709_TREENODE *node;
    if (set->size > (u32)-2) {
        fprintf(M709_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1E7D0(0x10);
    if (node == NULL) {
        fprintf(M709_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = (u32)*value;
    }
    M709_TreeLink(&set->size, &set->root, &set->leftmost, parent, left, leftmost, node);
    return node;
}

/* Copies a listener subtree. */
M709_TREENODE *fn_1_26388(M709_SET *set, M709_TREENODE *src)
{
    M709_TREENODE *node = fn_1_1E7D0(0x10);
    if (node == NULL) {
        fprintf(M709_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    node->right = NULL;
    node->left = NULL;
    node->key = src->key;
    node->parentColor = (node->parentColor & ~1) | (src->parentColor & 1);
    if (src->left) {
        node->left = fn_1_26388(set, src->left);
        M709_SET_PARENT(node->left, node);
    }
    if (src->right) {
        node->right = fn_1_26388(set, src->right);
        M709_SET_PARENT(node->right, node);
    }
    return node;
}

void fn_1_26A78(u32 *parentColor, u8 red)
{
    if (red) {
        *parentColor |= 1;
    }
    else {
        *parentColor &= ~1;
    }
}

void fn_1_26AA4(M709_TREENODE *node, u8 red)
{
    if (red) {
        node->parentColor |= 1;
    }
    else {
        node->parentColor &= ~1;
    }
}

u8 fn_1_26AD0(M709_TREENODE *node)
{
    return (node->parentColor & 1) != 0;
}

void fn_1_26B00(u32 *parentColor, M709_TREENODE *parent)
{
    *parentColor = (u32)parent | (*parentColor & 1);
}

/* set::erase(iterator) */
void fn_1_26B14(M709_SET *set, M709_TREENODE **it)
{
    M709_TREENODE *node = *it;
    if (*it == set->leftmost) {
        *it = M709_TreeNext(*it);
        set->leftmost = *it;
    }
    fn_1_26C50(node, set->root);
    fn_1_1E8D0(node);
    set->size--;
}

/* Unlinks z from the tree whose root is given and restores the red-black rules. */
void fn_1_26C50(M709_TREENODE *z, M709_TREENODE *root)
{
    M709_TREENODE *y = z;
    M709_TREENODE *x;
    M709_TREENODE *xParent;
    M709_TREENODE *w;
    M709_TREENODE *zParent;
    u32 color;

    if (y->left == NULL) {
        x = y->right;
    }
    else if (y->right == NULL) {
        x = y->left;
    }
    else {
        y = M709_TreeMin(y->right);
        x = y->right;
    }
    zParent = M709_TREE_PARENT(z);
    if (y != z) {
        M709_SET_PARENT(z->left, y);
        y->left = z->left;
        if (y != z->right) {
            xParent = M709_TREE_PARENT(y);
            if (x) {
                M709_SET_PARENT(x, xParent);
            }
            xParent->left = x;
            y->right = z->right;
            M709_SET_PARENT(z->right, y);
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
            M709_SET_PARENT(x, xParent);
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
    if (M709_TREE_RED(z)) {
        return;
    }
    while (x != root && (x == NULL || !M709_TREE_RED(x))) {
        if (x == xParent->left) {
            w = xParent->right;
            if (M709_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_1E3E0(xParent, &root);
                w = xParent->right;
            }
            if ((w->left == NULL || !M709_TREE_RED(w->left)) && (w->right == NULL || !M709_TREE_RED(w->right))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M709_TREE_PARENT(xParent);
            }
            else {
                if (w->right == NULL || !M709_TREE_RED(w->right)) {
                    if (w->left) {
                        w->left->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_1E318(w, &root);
                    w = xParent->right;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->right) {
                    w->right->parentColor &= ~1;
                }
                fn_1_1E3E0(xParent, &root);
                break;
            }
        }
        else {
            w = xParent->left;
            if (M709_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_1E318(xParent, &root);
                w = xParent->left;
            }
            if ((w->right == NULL || !M709_TREE_RED(w->right)) && (w->left == NULL || !M709_TREE_RED(w->left))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M709_TREE_PARENT(xParent);
            }
            else {
                if (w->left == NULL || !M709_TREE_RED(w->left)) {
                    if (w->right) {
                        w->right->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_1E3E0(w, &root);
                    w = xParent->left;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->left) {
                    w->left->parentColor &= ~1;
                }
                fn_1_1E318(xParent, &root);
                break;
            }
        }
    }
    if (x) {
        x->parentColor &= ~1;
    }
}

void *fn_1_27A30(void *pair, s32 ch, M709_SET *set)
{
    M709_CHPAIR *p = pair;
    p->ch = ch;
    fn_1_25ED0(&p->set, set);
    return p;
}

M709_SET *fn_1_27A88(M709_SET *set, s16 del)
{
    if (set) {
        if (set && set->root) {
            fn_1_25934(set, set->root);
        }
        if (del > 0) {
            fn_1_1E8D0(set);
        }
    }
    return set;
}

void *fn_1_27B0C(void *owner, s16 del)
{
    if (owner) {
        lbl_1_bss_14 = NULL;
        if (del > 0) {
            fn_1_1E8D0(owner);
        }
    }
    return owner;
}

M709_EVRECV *fn_1_27B68(M709_EVRECV *recv, s16 del)
{
    if (recv) {
        recv->vtbl = lbl_1_data_24F0;
        if (del > 0) {
            fn_1_1E8D0(recv);
        }
    }
    return recv;
}

/* Frames to seconds. */
float fn_1_27BC0(float frames)
{
    return 0.016666666666666666 * frames;
}

void fn_1_27BD8(void *alloc) { }
void fn_1_27BDC(void *alloc) { }
void fn_1_27BE0(void *alloc) { }
void fn_1_27BE4(void *alloc) { }
void fn_1_27BE8(void *alloc) { }

void fn_1_27BEC(void *alloc, void *ptr)
{
    fn_1_1E8D0(ptr);
}

void fn_1_27C14(void *alloc) { }

void fn_1_27C18(void *alloc, void *ptr)
{
    fn_1_1E8D0(ptr);
}

void fn_1_27C40(void *alloc, void *pair)
{
    fn_1_23CAC(pair, -1);
}

void fn_1_27C6C(void *alloc, M709_CHPAIR *dst, M709_CHPAIR *src)
{
    if (dst) {
        fn_1_27CC0(dst, src);
    }
}

void *fn_1_27CC0(M709_CHPAIR *dst, M709_CHPAIR *src)
{
    dst->ch = src->ch;
    fn_1_27D0C(&dst->set, &src->set);
    return dst;
}

M709_SET *fn_1_27D0C(M709_SET *dst, M709_SET *src)
{
    fn_1_25ED0(dst, src);
    return dst;
}

void fn_1_27D48(void *alloc, u32 *ptr, u32 *value)
{
    if (ptr) {
        *ptr = *value;
    }
}

void *fn_1_27D7C(void *alloc, u32 num)
{
    void *ptr = fn_1_1E7D0(num * 16);
    if (ptr == NULL) {
        fprintf(M709_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    return ptr;
}

void *fn_1_27DE0(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_27E6C(vec);
        if (vec->data) {
            fn_1_1E8D0(vec->data);
        }
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

void fn_1_27E6C(M709_VECTOR *vec)
{
    vec->size = 0;
}

/* vector::assign(first, last) into an empty vector */
void fn_1_27EC8(M709_VECTOR *vec, M709_EVENT *first, M709_EVENT *last, u8 *alloc)
{
    u32 num = last - first;
    if (num) {
        M709_EVENT *data;
        u32 i;
        if (num > 0x0FFFFFFF) {
            fprintf(M709_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_1E7D0(num * sizeof(M709_EVENT));
        if (data == NULL) {
            fprintf(M709_STDERR, "Memory allocation failure");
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

void fn_1_28048(M709_VECTOR *vec, M709_EVENT *pos, s32 num, M709_EVENT *value)
{
    M709_VectorInsert(vec, pos, num, value, sizeof(M709_EVENT), 0x0FFFFFFF);
}

/* priority_queue::pop */
void fn_1_2874C(M709_EVQUEUE *queue)
{
    u8 comp = queue->comp;
    M709_EVENT *data = queue->events.data;
    fn_1_28A70(data, data + queue->events.size, &comp);
    queue->events.size--;
}

/* priority_queue::push */
void fn_1_287D0(M709_EVQUEUE *queue, M709_EVENT *event)
{
    u8 comp;
    M709_EVENT *data;
    fn_1_28048(&queue->events, (M709_EVENT *)queue->events.data + queue->events.size, 1, event);
    comp = queue->comp;
    data = queue->events.data;
    fn_1_28948(data, data + queue->events.size, &comp);
}

M709_EVQUEUE *fn_1_28864(M709_EVQUEUE *queue, u8 *comp, M709_VECTOR *src)
{
    u8 alloc;
    u8 heapComp;
    M709_EVENT *data;
    queue->events.cap = 0;
    queue->events.size = 0;
    queue->events.data = NULL;
    data = src->data;
    fn_1_27EC8(&queue->events, data, data + src->size, &alloc);
    queue->comp = *comp;
    heapComp = queue->comp;
    data = queue->events.data;
    fn_1_28B94(data, data + queue->events.size, &heapComp);
    return queue;
}

/* push_heap: the earliest time on top. */
void fn_1_28948(M709_EVENT *first, M709_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 hole;
    s32 parent;
    M709_EVENT value;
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
void fn_1_28A70(M709_EVENT *first, M709_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    M709_EVENT value;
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
        fn_1_28D1C(first, num, 0, &value, comp);
    }
}

/* make_heap */
void fn_1_28B94(M709_EVENT *first, M709_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 parent;
    if (num < 2) {
        return;
    }
    for (parent = (num - 2) / 2;; parent--) {
        s32 child = 2 * parent + 2;
        M709_EVENT value;
        if (child == num || first[child].time > first[child - 1].time) {
            child--;
        }
        if (first[parent].time > first[child].time) {
            value = first[parent];
            first[parent] = first[child];
            fn_1_28D1C(first, num, child, &value, comp);
        }
        if (parent == 0) {
            break;
        }
    }
}

/* Sifts value down from hole. */
void fn_1_28D1C(M709_EVENT *first, s32 len, s32 hole, M709_EVENT *value, u8 *comp)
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

extern M709_GOBJMAN *lbl_1_bss_C; /* game.c */

void *lbl_1_data_2570[4] = { NULL, NULL, fn_1_28F28, NULL };

void *fn_1_28E08(void *a, void *b)
{
    return b;
}

void fn_1_28E10(char *msg)
{
    fprintf(M709_STDERR, msg);
    fn_800F6464();
}

/* CEventListener: a list node in the game object manager under its event id. */
M709_LISTENER *fn_1_28E4C(M709_LISTENER *obj, s32 eventId)
{
    fn_1_2B4EC(&obj->node);
    obj->vtbl = lbl_1_data_2570;
    obj->eventId = eventId;
    fn_1_292D0(lbl_1_bss_C, obj);
    return obj;
}

M709_LISTENER *fn_1_28ED0(M709_LISTENER *obj, s16 del)
{
    if (obj) {
        fn_1_2B4F8(&obj->node, 0);
        if (del > 0) {
            fn_1_1E8D0(obj);
        }
    }
    return obj;
}

M709_LISTENER *fn_1_28F28(M709_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_2570;
        if (obj) {
            fn_1_2B4F8(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_1E8D0(obj);
        }
    }
    return obj;
}

M709_GOBJMAN *fn_1_28F94(M709_GOBJMAN *man)
{
    u8 comp[6];
    lbl_1_bss_C = man;
    fn_1_2A788(&man->lists, &comp[4], &comp[5]);
    fn_1_2AD88(&man->pre, &comp[2], &comp[3]);
    fn_1_2AD88(&man->post, &comp[0], &comp[1]);
    return man;
}

M709_TREE *fn_1_29020(M709_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_2A7C8(map, map->root);
        }
        if (del > 0) {
            fn_1_1E8D0(map);
        }
    }
    return map;
}

/* Deletes every object still registered, then the lists and the hooks. */
M709_GOBJMAN *fn_1_290A4(M709_GOBJMAN *man, s16 del)
{
    if (man) {
        M709_TREENODE *it = man->lists.leftmost;
        M709_TREENODE *end = M709_TREE_END(&man->lists);
        while (it != end) {
            M709_LINKNODE *head = it->value;
            M709_LINKNODE *head2;
            while (!(head->next == head && head->next == head->prev)) {
                M709_LISTENER *obj = (M709_LISTENER *)head->prev;
                if (obj) {
                    ((void *(*)(M709_LISTENER *, s16))obj->vtbl[2])(obj, 1);
                }
            }
            head2 = it->value;
            if (head2) {
                fn_1_2B4F8(head2, 0);
                fn_1_1E8D0(head2);
            }
            fn_1_24F08(&it);
        }
        if (&man->post && &man->post && man->post.root) {
            fn_1_2A7C8(&man->post, man->post.root);
        }
        if (&man->pre && &man->pre && man->pre.root) {
            fn_1_2A7C8(&man->pre, man->pre.root);
        }
        if (man && man && man->lists.root) {
            fn_1_2A1C8(&man->lists, man->lists.root);
        }
        if (man) {
            lbl_1_bss_C = NULL;
        }
        if (del > 0) {
            fn_1_1E8D0(man);
        }
    }
    return man;
}

/* Adds obj to the list of its event id, making the list the first time. */
void fn_1_292D0(M709_GOBJMAN *man, M709_LISTENER *obj)
{
    M709_TREENODE *it;
    s32 id = obj->eventId;
    fn_1_29D44(&it, &man->lists, &id);
    if (it == M709_TREE_END(&man->lists)) {
        M709_LINKNODE *head = fn_1_1E7D0(sizeof(M709_LINKNODE));
        M709_TREEPAIR pair;
        M709_INSRESULT result;
        if (head) {
            fn_1_2B4EC(head);
        }
        pair.key = obj->eventId;
        pair.value = head;
        fn_1_2A634(&result, &man->lists, &pair);
        it = result.node;
    }
    fn_1_2B5B0(&obj->node, it->value);
}

void fn_1_293B8(M709_LINKNODE *node)
{
    M709_LISTENER *obj = (M709_LISTENER *)node;
    ((void (*)(M709_LISTENER *))obj->vtbl[3])(obj);
}

/* Runs one event id: its pre hook, every object's update, its post hook. */
void fn_1_293EC(M709_GOBJMAN *man, M709_TREEPAIR *pair)
{
    s32 id = pair->key;
    M709_TREENODE *it;
    if (fn_1_299A4(id)) {
        fn_1_2A0BC(&it, &man->pre, &id);
        if (it != M709_TREE_END(&man->pre)) {
            ((void (*)(void))fn_1_29E50(&man->pre, &id)->value)();
        }
        fn_1_2B230(pair->value, fn_1_293B8);
        fn_1_2A0BC(&it, &man->post, &id);
        if (it != M709_TREE_END(&man->post)) {
            ((void (*)(void))fn_1_29E50(&man->post, &id)->value)();
        }
    }
}

/* Runs every event id in order. */
void fn_1_29558(void)
{
    M709_GOBJMAN *man = lbl_1_bss_C;
    M709_TREENODE *it = man->lists.leftmost;
    M709_TREENODE *end = M709_TREE_END(&man->lists);
    while (it != end) {
        fn_1_293EC(man, (M709_TREEPAIR *)&it->key);
        fn_1_24F08(&it);
    }
}

static inline void M709_HookSet(M709_TREE *map, s32 id, void (*func)(void))
{
    if (func == NULL) {
        fn_1_29F78(map, &id);
    }
    else {
        M709_TREENODE *it;
        fn_1_2A0BC(&it, map, &id);
        if (it == M709_TREE_END(map)) {
            M709_TREEPAIR pair;
            M709_INSRESULT result;
            pair.key = id;
            pair.value = func;
            fn_1_2AC34(&result, map, &pair);
        }
        else {
            fn_1_29E50(map, &id)->value = func;
        }
    }
}

void fn_1_29708(s32 id, void (*func)(void))
{
    M709_HookSet(&lbl_1_bss_C->pre, id, func);
}

void fn_1_29810(s32 id, void (*func)(void))
{
    M709_HookSet(&lbl_1_bss_C->post, id, func);
}

static inline M709_LINKNODE *M709_ListGet(s32 id)
{
    M709_GOBJMAN *man = lbl_1_bss_C;
    M709_TREENODE *it;
    fn_1_29D44(&it, &man->lists, &id);
    if (it == M709_TREE_END(&man->lists)) {
        return NULL;
    }
    return it->value;
}

M709_LINKNODE *fn_1_29918(s32 id)
{
    return M709_ListGet(id);
}

/* Number of objects with the event id. */
s32 fn_1_299A4(s32 id)
{
    M709_LINKNODE *head = M709_ListGet(id);
    M709_LINKNODE *node;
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
void fn_1_29A98(s32 id, M709_VECTOR *out)
{
    M709_LINKNODE *head;
    M709_LINKNODE *node;
    out->size = 0;
    head = M709_ListGet(id);
    if (head) {
        for (node = head->next; node != head; node = node->next) {
            fn_1_64F8(out, (u32 *)out->data + out->size, 1, (u32 *)&node);
        }
    }
}

M709_TREE *fn_1_29BC8(M709_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_2A7C8(map, map->root);
        }
        if (del > 0) {
            fn_1_1E8D0(map);
        }
    }
    return map;
}

M709_TREE *fn_1_29C44(M709_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_2A1C8(map, map->root);
        }
        if (del > 0) {
            fn_1_1E8D0(map);
        }
    }
    return map;
}

M709_TREE *fn_1_29CC8(M709_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_2A1C8(map, map->root);
        }
        if (del > 0) {
            fn_1_1E8D0(map);
        }
    }
    return map;
}

/* map<s32, ...>::find */
static inline void M709_MapFindS32(M709_TREENODE **result, M709_TREE *map, s32 *key)
{
    M709_TREENODE *node = map->root;
    M709_TREENODE *lower = M709_TREE_END(map);
    while (node) {
        if (!((s32)node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M709_TREE_END(map) || *key < (s32)lower->key) {
        *result = M709_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* map<s32, ...>::insert: the parent for a new key, or the node holding it. */
static inline M709_TREENODE *M709_MapInsertPosS32(M709_TREE *map, s32 key, M709_TREENODE **parentp, u8 *leftp, u8 *leftmostp)
{
    M709_TREENODE *found = NULL;
    M709_TREENODE *parent = M709_TREE_END(map);
    M709_TREENODE *node = map->root;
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

void fn_1_29D44(M709_TREENODE **result, M709_TREE *map, s32 *key)
{
    M709_MapFindS32(result, map, key);
}

/* operator[] */
M709_TREEPAIR *fn_1_29E50(M709_TREE *map, s32 *key)
{
    M709_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M709_TREENODE *found = M709_MapInsertPosS32(map, *key, &parent, &left, &leftmost);
    if (found == NULL) {
        M709_TREEPAIR pair;
        pair.key = *key;
        pair.value = NULL;
        return (M709_TREEPAIR *)&fn_1_2AF30(map, parent, left, leftmost, &pair)->key;
    }
    return (M709_TREEPAIR *)&found->key;
}

/* erase(key) */
u8 fn_1_29F78(M709_TREE *map, s32 *key)
{
    M709_TREENODE *it;
    M709_MapFindS32(&it, map, key);
    if (it == M709_TREE_END(map)) {
        return 0;
    }
    fn_1_2B098(map, &it);
    return 1;
}

void fn_1_2A0BC(M709_TREENODE **result, M709_TREE *map, s32 *key)
{
    M709_MapFindS32(result, map, key);
}

void fn_1_2A1C8(M709_TREE *map, M709_TREENODE *node)
{
    if (node->left) {
        fn_1_2A1C8(map, node->left);
    }
    if (node->right) {
        fn_1_2A1C8(map, node->right);
    }
    fn_1_1E8D0(node);
}

void *fn_1_2A628(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_2A630(void *tree)
{
    return tree;
}

void fn_1_2A634(M709_INSRESULT *result, M709_TREE *map, M709_TREEPAIR *pair)
{
    M709_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M709_TREENODE *found = M709_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_2ADC8(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_2A788(M709_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M709_TREE_END(map);
}

void fn_1_2A7C8(M709_TREE *map, M709_TREENODE *node)
{
    if (node->left) {
        fn_1_2A7C8(map, node->left);
    }
    if (node->right) {
        fn_1_2A7C8(map, node->right);
    }
    fn_1_1E8D0(node);
}

void *fn_1_2AC28(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_2AC30(void *tree)
{
    return tree;
}

void fn_1_2AC34(M709_INSRESULT *result, M709_TREE *map, M709_TREEPAIR *pair)
{
    M709_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M709_TREENODE *found = M709_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_2AF30(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_2AD88(M709_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M709_TREE_END(map);
}

static inline M709_TREENODE *M709_MapNodeNew(M709_TREE *map, M709_TREENODE *parent, u8 left, u8 leftmost, M709_TREEPAIR *pair)
{
    M709_TREENODE *node;
    if (map->size > (u32)-2) {
        fprintf(M709_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1E7D0(sizeof(M709_TREENODE));
    if (node == NULL) {
        fprintf(M709_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M709_TreeLink(&map->size, &map->root, &map->leftmost, parent, left, leftmost, node);
    return node;
}

M709_TREENODE *fn_1_2ADC8(M709_TREE *map, M709_TREENODE *parent, u8 left, u8 leftmost, M709_TREEPAIR *pair)
{
    return M709_MapNodeNew(map, parent, left, leftmost, pair);
}

M709_TREENODE *fn_1_2AF30(M709_TREE *map, M709_TREENODE *parent, u8 left, u8 leftmost, M709_TREEPAIR *pair)
{
    return M709_MapNodeNew(map, parent, left, leftmost, pair);
}

/* erase(iterator) */
void fn_1_2B098(M709_TREE *map, M709_TREENODE **it)
{
    M709_TREENODE *node = *it;
    if (*it == map->leftmost) {
        *it = M709_TreeNext(*it);
        map->leftmost = *it;
    }
    fn_1_26C50(node, map->root);
    fn_1_1E8D0(node);
    map->size--;
}

void *fn_1_2B1D4(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_C = NULL;
        if (del > 0) {
            fn_1_1E8D0(obj);
        }
    }
    return obj;
}

/* Calls func on every node; each node is moved back to the list first, so func may unlink it. */
void fn_1_2B230(M709_LINKNODE *list, void (*func)(M709_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M709_LINKNODE tmp;
        fn_1_2B4EC(&tmp);
        fn_1_2B5E0(list, &tmp);
        while (!(tmp.next == &tmp && tmp.next == tmp.prev)) {
            M709_LINKNODE *node = tmp.next;
            fn_1_2B55C(node);
            fn_1_2B5B0(node, list);
            func(node);
        }
        fn_1_2B4F8(&tmp, 0);
    }
}

M709_LINKNODE *fn_1_2B320(M709_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_2B4F8(node, 0);
        if (del > 0) {
            fn_1_1E8D0(node);
        }
    }
    return node;
}

void fn_1_2B378(void *alloc) { }
void fn_1_2B37C(void *alloc) { }
void fn_1_2B380(void *alloc) { }
void fn_1_2B384(void *alloc) { }

void fn_1_2B388(void *alloc, void *ptr)
{
    fn_1_1E8D0(ptr);
}

void fn_1_2B3B0(void *alloc) { }

void fn_1_2B3B4(void *alloc, void *ptr)
{
    fn_1_1E8D0(ptr);
}

void fn_1_2B3DC(void *alloc) { }

M709_HOOKOBJ *fn_1_2B434(M709_HOOKOBJ *obj, s16 del);
void *lbl_1_data_25E8[4] = { NULL, NULL, fn_1_2B434, NULL };

/* from m777DLL/lib:fn_1_1AAE0 */
M709_HOOKOBJ *fn_1_2B3E0(M709_HOOKOBJ *obj)
{
    fn_1_2CC00(&obj->model, fn_1_2B4A8);
    obj->vtbl = lbl_1_data_25E8;
    fn_1_2D508(&obj->model, obj);
    return obj;
}

/* from m777DLL/lib:fn_1_1AB34 */
M709_HOOKOBJ *fn_1_2B434(M709_HOOKOBJ *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_25E8;
        if (obj && obj) {
            fn_1_2CF80(&obj->model, -1);
        }
        if (del > 0) {
            fn_1_1E8D0(obj);
        }
    }
    return obj;
}

/* from m777DLL/lib:fn_1_1ABA8 */
void fn_1_2B4A8(HU3D_MODEL *model, Mtx *mtx)
{
    M709_HOOKOBJ *obj = model->hookData;
    ((void (*)(M709_HOOKOBJ *, Mtx *))obj->vtbl[3])(obj, mtx);
}

void fn_1_2B4EC(M709_LINKNODE *node)
{
    node->next = node;
    node->prev = node;
}

M709_LINKNODE *fn_1_2B4F8(M709_LINKNODE *node, s16 del)
{
    if (node) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        if (del > 0) {
            fn_1_1E8D0(node);
        }
    }
    return node;
}

void fn_1_2B55C(M709_LINKNODE *node)
{
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = node;
    node->prev = node;
}

/* Links node right after head. */
void fn_1_2B580(M709_LINKNODE *node, M709_LINKNODE *head)
{
    node->prev = head;
    node->next = head->next;
    head->next->prev = node;
    head->next = node;
}

/* Links node right before head (the end of the list). */
void fn_1_2B5B0(M709_LINKNODE *node, M709_LINKNODE *head)
{
    node->next = head;
    node->prev = head->prev;
    head->prev->next = node;
    head->prev = node;
}

/* Moves every node of src to the end of dst. */
void fn_1_2B5E0(M709_LINKNODE *src, M709_LINKNODE *dst)
{
    if (!(src->next == src && src->next == src->prev)) {
        M709_LINKNODE *first = src->next;
        M709_LINKNODE *last = src->prev;
        src->next = src;
        src->prev = src;
        first->prev = dst->prev;
        last->next = dst;
        dst->prev->next = first;
        dst->prev = last;
    }
}

/* list::sort(comp) */
void fn_1_2B668(M709_LINKNODE *list, u8 (*comp)(M709_LINKNODE *, M709_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M709_LINKNODE *node;
        M709_LINKNODE *prev;
        list->prev->next = NULL;
        node = fn_1_2B720(comp, list->next);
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
M709_LINKNODE *fn_1_2B720(u8 (*comp)(M709_LINKNODE *, M709_LINKNODE *), M709_LINKNODE *list)
{
    M709_LINKNODE *second;
    if (list == NULL) {
        return NULL;
    }
    if (list->next == NULL) {
        return list;
    }
    second = fn_1_2BDC8(&list);
    list = fn_1_2B720(comp, list);
    second = fn_1_2B720(comp, second);
    return fn_1_2BE1C(comp, list, second);
}

/* Splits the chain in half and returns the second half. */
M709_LINKNODE *fn_1_2BDC8(M709_LINKNODE **list)
{
    M709_LINKNODE *fast = *list;
    M709_LINKNODE *second;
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

M709_LINKNODE *fn_1_2BE1C(u8 (*comp)(M709_LINKNODE *, M709_LINKNODE *), M709_LINKNODE *a, M709_LINKNODE *b)
{
    M709_LINKNODE head;
    M709_LINKNODE *tail = &head;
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

extern M709_MGCORE *lbl_1_bss_54; /* game.c */
u8 lbl_1_bss_E4;
u8 lbl_1_bss_E5;
s32 lbl_1_bss_DC;

void *lbl_1_data_25F8[6] = { NULL, NULL, fn_1_2BF4C, NULL, fn_1_2CA00, NULL };

#define M709_GW_MGNO (*(u16 *)((u8 *)&GwSystem + 0x40))

M709_MGCORE *fn_1_2BEC8(M709_MGCORE *core)
{
    s32 i;
    lbl_1_bss_54 = core;
    core->vtbl = lbl_1_data_25F8;
    core->timer = 0;
    core->retVal = 1;
    fn_1_31330();
    for (i = 0; i < 8; i++) {
        core->players[i] = -1;
    }
    return core;
}

/* On a minigame that is not a 1-player one, the players listed as winners get unk32 = 10. */
M709_MGCORE *fn_1_2BF4C(M709_MGCORE *core, s16 del)
{
    if (core) {
        core->vtbl = lbl_1_data_25F8;
        if (MgDataTbl[M709_GW_MGNO].type != 3) {
            M709_MGCORE *cur = lbl_1_bss_54;
            s32 i;
            for (i = 0; i < 8; i++) {
                s32 player = cur->players[i];
                if (player >= 0 && !_CheckFlag(0x10010)) {
                    GwPlayer[player].unk32 = 10;
                }
            }
        }
        if (core) {
            lbl_1_bss_54 = NULL;
        }
        if (del > 0) {
            fn_1_1E8D0(core);
        }
    }
    return core;
}

void fn_1_2C054(M709_MGCORE *core, s32 objMax, s32 prio)
{
    OMOBJMAN *objman = omInitObjMan(objMax, prio);
    omGameSysInit(objman);
    ((void (*)(M709_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_2C154);
}

void fn_1_2C0D8(M709_MGCORE *core)
{
    OMOBJMAN *objman = MgActorObjectSetup();
    ((void (*)(M709_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_2C154);
}

/* Leave the music playing on exit. */
void fn_1_2C140(void)
{
    lbl_1_bss_E5 = 1;
}

void fn_1_2C154(OMOBJ *obj)
{
    if (omSysExitReq && !WipeCheckEnd()) {
        fn_1_2C810();
        if (!lbl_1_bss_E5) {
            HuAudFadeOut(1000);
        }
        obj->objFunc = fn_1_2C264;
    }
    else {
        fn_1_2C1F8(lbl_1_bss_54);
    }
}

static inline u8 M709_CoreUpdate(M709_MGCORE *core)
{
    u8 done;
    ((void (*)(M709_MGCORE *))core->vtbl[4])(core);
    done = FALSE;
    if (core->timer > 0 && --core->timer == 0) {
        done = TRUE;
    }
    return done;
}

u8 fn_1_2C1F8(M709_MGCORE *core)
{
    return M709_CoreUpdate(core);
}

void fn_1_2C264(OMOBJ *obj)
{
    M709_MGCORE *core = lbl_1_bss_54;
    if (WipeCheckEnd()) {
        M709_CoreUpdate(core);
    }
    else {
        s32 ret;
        ((void (*)(M709_MGCORE *))core->vtbl[5])(core);
        if (core) {
            ((void *(*)(M709_MGCORE *, s16))core->vtbl[2])(core, 1);
        }
        CharModelKill(-1);
        if (!lbl_1_bss_E4) {
            ret = 1;
        }
        else {
            ret = core->retVal;
        }
        omOvlReturnEx(ret, 1);
    }
}

/* Adds a winner. */
void fn_1_2C360(s32 player)
{
    s32 *players = lbl_1_bss_54->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (players[i] < 0) {
            players[i] = player;
            break;
        }
    }
}

BOOL fn_1_2C3D4(s32 player)
{
    s32 *players = lbl_1_bss_54->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (player == players[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_2C448(void)
{
    M709_MGCORE *core = lbl_1_bss_54;
    core->gmesId = GMesCreate(2, 0);
}

void fn_1_2C4A8(void)
{
    M709_MGCORE *core = lbl_1_bss_54;
    core->gmesId = GMesCreate(2, 1);
}

u8 fn_1_2C508(void)
{
    M709_MGCORE *core = lbl_1_bss_54;
    u8 done = FALSE;
    if (!GMesStatGet(-1) && core->timer == 0) {
        done = TRUE;
    }
    return done;
}

/* Shows the winners, sorted by team then by player. */
void fn_1_2C584(void)
{
    M709_MGCORE *core = lbl_1_bss_54;
    s32 *players;
    s32 num;
    s32 i;
    s32 j;
    s32 charNo[8];
    core->timer = lbl_1_bss_DC;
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

void fn_1_2C764(s32 mes)
{
    if (!_CheckFlag(0x10010)) {
        M709_MGCORE *core = lbl_1_bss_54;
        core->gmesId = GMesCreate(14, mes);
        HuAudJinglePlay(0x67);
    }
}

void fn_1_2C7E4(void)
{
    WipeCreate(1, 5, 60);
}

void fn_1_2C810(void)
{
    WipeCreate(2, 0, 60);
}

void fn_1_2C83C(void)
{
    lbl_1_bss_E4 = 1;
    omSysExitReq = 1;
}

void fn_1_2C860(void) { }

/* Fades out to black and waits on the thread. */
void fn_1_2C864(M709_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0, 60);
    while (WipeCheckEnd()) {
        fn_1_31504(thread, 0);
    }
}

void fn_1_2C8C4(M709_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(1, 5, 60);
    while (WipeCheckEnd()) {
        fn_1_31504(thread, 0);
    }
}

void *fn_1_2C924(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_54 = NULL;
        if (del > 0) {
            fn_1_1E8D0(obj);
        }
    }
    return obj;
}

s32 lbl_1_bss_D8;
s32 lbl_1_bss_E0;

void fn_1_2C980(void)
{
    lbl_1_bss_D8 = fn_1_212C(2);
    lbl_1_bss_DC = fn_1_2134(3.5);
    lbl_1_bss_E0 = fn_1_2134(3.5);
}

void fn_1_2CA00(M709_MGCORE *core) { }

u8 lbl_1_bss_E8;
u8 lbl_1_bss_E9;

/* Applies the global model attributes (no shadow, no fog) to a new model. */
static inline void M709_ModelAttrInit(M709_MODEL *model)
{
    if (lbl_1_bss_E8) {
        fn_1_2CFC8(model, 0x4000);
    }
    if (lbl_1_bss_E9) {
        fn_1_2CFC8(model, 0x40000040);
        fn_1_2CFC8(model, 0x40000001);
    }
}

void fn_1_2CA04(M709_MODEL *model)
{
    M709_ModelAttrInit(model);
}

M709_MODEL *fn_1_2CA80(M709_MODEL *model, void *data)
{
    model->id = Hu3DModelCreate(data);
    M709_ModelAttrInit(model);
    return model;
}

M709_MODEL *fn_1_2CB1C(M709_MODEL *model, u32 dataNum)
{
    model->id = -1;
    fn_1_2CB60(model, dataNum);
    return model;
}

void fn_1_2CB60(M709_MODEL *model, u32 dataNum)
{
    fn_1_2CF80(model, Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, 2)));
    M709_ModelAttrInit(model);
}

M709_MODEL *fn_1_2CC00(M709_MODEL *model, HU3D_MODEL_HOOK func)
{
    model->id = Hu3DHookFuncCreate(func);
    M709_ModelAttrInit(model);
    return model;
}

/* Character model flag by model type. */
s32 fn_1_2CC9C(s32 type)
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

M709_MODEL *fn_1_2CD08(M709_MODEL *model, s32 charNo, s32 type)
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
    M709_ModelAttrInit(model);
    return model;
}

M709_MODEL *fn_1_2CE1C(M709_MODEL *model, M709_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M709_ModelAttrInit(model);
    return model;
}

M709_MODEL *fn_1_2CECC(M709_MODEL *model, M709_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M709_ModelAttrInit(model);
    return model;
}

void fn_1_2CF80(M709_MODEL *model, s16 id)
{
    if (model->id >= 0) {
        Hu3DModelKill(model->id);
    }
    model->id = id;
}

void fn_1_2CFC8(M709_MODEL *model, u32 attr)
{
    Hu3DModelAttrSet(model->id, attr);
}

void fn_1_2D000(M709_MODEL *model, u32 attr)
{
    Hu3DModelAttrReset(model->id, attr);
}

u32 fn_1_2D038(M709_MODEL *model)
{
    return Hu3DModelAttrGet(model->id);
}

void fn_1_2D06C(M709_MODEL *model, M709_XFORMOBJ *obj)
{
    s16 id = model->id;
    Hu3DModelPosSet(id, obj->pos.x, obj->pos.y, obj->pos.z);
    Hu3DModelRotSet(id, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(id, obj->scale.x, obj->scale.y, obj->scale.z);
}

void fn_1_2D0E8(M709_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosSet(model->id, pos->x, pos->y, pos->z);
}

void fn_1_2D130(M709_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosGet(model->id, pos);
}

void fn_1_2D178(M709_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotSet(model->id, rot->x, rot->y, rot->z);
}

void fn_1_2D1C0(M709_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotGet(model->id, rot);
}

void fn_1_2D208(M709_MODEL *model, float rotY)
{
    Hu3DModelRotSet(model->id, 0.0f, rotY, 0.0f);
}

float fn_1_2D258(M709_MODEL *model)
{
    HuVecF rot;
    Hu3DModelRotGet(model->id, &rot);
    return rot.y;
}

void fn_1_2D294(M709_MODEL *model, HuVecF *scale)
{
    Hu3DModelScaleSet(model->id, scale->x, scale->y, scale->z);
}

void fn_1_2D2DC(M709_MODEL *model, float scale)
{
    Hu3DModelScaleSet(model->id, scale, scale, scale);
}

void fn_1_2D324(M709_MODEL *model, float tpLvl)
{
    Hu3DModelTPLvlSet(model->id, tpLvl);
}

void fn_1_2D35C(M709_MODEL *model, s16 layer)
{
    Hu3DModelLayerSet(model->id, layer);
}

void fn_1_2D394(M709_MODEL *model, u16 camBit)
{
    Hu3DModelCameraSet(model->id, camBit);
}

u8 fn_1_2D3CC(M709_MODEL *model, u16 camBit)
{
    return Hu3DModelCameraInfoSet(model->id, camBit) != 0;
}

s16 fn_1_2D418(M709_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color)
{
    s16 lightId = Hu3DModelLightIdGet(model->id, objName);
    return Hu3DGLightParamGet(lightId, pos, dir, color);
}

void fn_1_2D480(M709_MODEL *model, u8 dynamic)
{
    Hu3DModelLightInfoSet(model->id, !dynamic);
}

void fn_1_2D4C4(M709_MODEL *model, HuVecF *amb)
{
    HU3D_MODEL *data = &Hu3DData[model->id];
    data->ambR = amb->x;
    data->ambG = amb->y;
    data->ambB = amb->z;
}

void fn_1_2D508(M709_MODEL *model, void *hookData)
{
    Hu3DData[model->id].hookData = hookData;
}

MtxPtr fn_1_2D528(M709_MODEL *model)
{
    return Hu3DData[model->id].mtx;
}

void fn_1_2D548(M709_MODEL *model, Mtx mtx)
{
    MtxPtr src = Hu3DData[model->id].mtx;
    PSMTXCopy(mtx, src);
}

void fn_1_2D5B0(M709_MODEL *model, char *objName, Mtx mtx)
{
    Hu3DModelObjMtxGet(model->id, objName, mtx);
}

HSF_OBJECT *fn_1_2D5F4(M709_MODEL *model, char *objName)
{
    return Hu3DModelObjPtrGet(model->id, objName);
}

static inline void M709_ModelObjNames(M709_MODEL *model, M709_VECTOR *out)
{
    out->size = 0;
    if (model->id >= 0) {
        HSF_DATA *hsf = Hu3DData[model->id].hsf;
        HSF_OBJECT *obj = hsf->object;
        s32 i;
        for (i = 0; i < hsf->objectNum; i++, obj++) {
            fn_1_64F8(out, (u32 *)out->data + out->size, 1, (u32 *)obj);
        }
    }
}

/* Lists the names of the model's objects. */
void fn_1_2D640(M709_MODEL *model, M709_VECTOR *out)
{
    M709_ModelObjNames(model, out);
}

/* Lists the names of the model's objects but one. */
void fn_1_2D6EC(M709_MODEL *model, M709_VECTOR *out, char *exclude)
{
    M709_VECTOR names;
    names.cap = 0;
    names.size = 0;
    names.data = NULL;
    fn_1_21250(&names, 1, &exclude);
    fn_1_2D8A4(model, out, &names);
    if (names.data) {
        fn_1_1E8D0(names.data);
    }
}

M709_VECTOR *fn_1_2D784(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1E8D0(vec->data);
        }
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

M709_VECTOR *fn_1_2D818(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1E8D0(vec->data);
        }
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

/* Lists the names of the model's objects that are not in exclude. */
void fn_1_2D8A4(M709_MODEL *model, M709_VECTOR *out, M709_VECTOR *exclude)
{
    u32 i;
    M709_ModelObjNames(model, out);
    if (out->size && exclude->size) {
        for (i = 0; i < exclude->size; i++) {
            char **it;
            for (it = out->data; it != (char **)out->data + out->size; it++) {
                if (strcmp(((char **)exclude->data)[i], *it) == 0) {
                    it = fn_1_2E62C(out, it) - 1;
                }
            }
        }
    }
}

void fn_1_2DA20(M709_MODEL *model)
{
    Hu3DModelShadowSet(model->id);
}

#define M709_OBJ_SCALE(obj) ((HuVecF *)((u8 *)(obj) + 0x34))

void fn_1_2DA50(M709_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData |= 0x400;
}

void fn_1_2DAB4(M709_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x400;
}

void fn_1_2DB18(M709_MODEL *model)
{
    Hu3DModelShadowReset(model->id);
}

void fn_1_2DB48(M709_MODEL *model)
{
    Hu3DModelShadowMapSet(model->id);
}

void fn_1_2DB78(M709_MODEL *model, char *objName)
{
    Hu3DModelShadowMapObjSet(model->id, objName);
}

void fn_1_2DBB0(M709_MODEL *model)
{
    Hu3DModelShadowMapReset(model->id);
}

void fn_1_2DBE0(M709_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x8;
}

void fn_1_2DC44(M709_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags |= 0x400;
}

void fn_1_2DCA4(M709_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags &= ~0x400;
}

/* Hides an object (flag 0x400 and scale 0). */
void fn_1_2DD04(M709_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags |= 0x400;
    scale = M709_OBJ_SCALE(obj);
    scale->x = 0.0f;
    scale->y = 0.0f;
    scale->z = 0.0f;
}

void fn_1_2DD98(M709_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags &= ~0x400;
    scale = M709_OBJ_SCALE(obj);
    scale->x = 1.0f;
    scale->y = 1.0f;
    scale->z = 1.0f;
}

void fn_1_2DE2C(M709_MODEL *model, char *objName, HuVecF *pos)
{
    Hu3DModelObjPosGet(model->id, objName, pos);
}

void fn_1_2DE7C(M709_MODEL *model, float time)
{
    Hu3DMotionTimeSet(model->id, time);
}

void fn_1_2DEB4(M709_MODEL *model, float time)
{
    Hu3DMotionOverlayTimeSet(model->id, time);
}

void fn_1_2DEEC(M709_MODEL *model, float time)
{
    Hu3DMotionShapeTimeSet(model->id, time);
}

void fn_1_2DF24(M709_MODEL *model, float start, float end)
{
    if (Hu3DMotionShiftIDGet(model->id) < 0) {
        Hu3DMotionStartEndSet(model->id, start, end);
    }
    else {
        Hu3DMotionShiftStartEndSet(model->id, start, end);
    }
}

float fn_1_2DF9C(M709_MODEL *model)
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

float fn_1_2E020(M709_MODEL *model)
{
    return Hu3DMotionOverlayTimeGet(model->id);
}

float fn_1_2E054(M709_MODEL *model)
{
    return Hu3DMotionShapeTimeGet(model->id);
}

float fn_1_2E088(M709_MODEL *model)
{
    return Hu3DMotionMaxTimeGet(model->id);
}

float fn_1_2E0BC(M709_MODEL *model)
{
    return Hu3DMotionOverlayMaxTimeGet(model->id);
}

float fn_1_2E0F0(M709_MODEL *model)
{
    return Hu3DMotionShapeMaxTimeGet(model->id);
}

/* Motion speed, in frames per frame or (perSecond) frames per second. */
void fn_1_2E124(M709_MODEL *model, float speed, u8 perSecond)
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

void fn_1_2E22C(M709_MODEL *model, float speed, u8 perSecond)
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

BOOL fn_1_2E2CC(M709_MODEL *model)
{
    BOOL end = FALSE;
    if (Hu3DMotionShiftIDGet(model->id) < 0 && Hu3DMotionEndCheck(model->id)) {
        end = TRUE;
    }
    return end;
}

/* Shape motion end check (a looping shape motion never ends). */
u8 fn_1_2E334(M709_MODEL *model)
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

u8 fn_1_2E45C(M709_MODEL *model)
{
    return Hu3DMotionOverlayEndCheck(model->id) != 0;
}

void fn_1_2E4A0(M709_MODEL *model)
{
    Hu3DMotionCalc(model->id);
}

void fn_1_2E4D0(M709_MODEL *model)
{
    Hu3DMotionOverlayReset(model->id);
}

void fn_1_2E500(M709_MODEL *model, char *objName, u32 attr)
{
    Hu3DMotionNoMotSet(model->id, objName, attr);
}

void fn_1_2E540(M709_MODEL *model, char *objName, s16 hookId)
{
    Hu3DModelHookSet(model->id, objName, hookId);
}

void fn_1_2E580(M709_MODEL *model)
{
    Hu3DModelHookReset(model->id);
}

/* Moves model id to an object's position on this model. */
void fn_1_2E5B0(M709_MODEL *model, char *objName, s16 id)
{
    HuVecF pos;
    Hu3DModelObjPosGet(model->id, objName, &pos);
    Hu3DModelPosSet(id, pos.x, pos.y, pos.z);
}

void fn_1_2E604(void)
{
    lbl_1_bss_E8 = 1;
}

void fn_1_2E618(void)
{
    lbl_1_bss_E9 = 1;
}

/* vector<char *>::erase(pos) (in m732 this one is game code, fn_1_91E4) */
char **fn_1_2E62C(M709_VECTOR *vec, char **pos)
{
    u32 *end = (u32 *)vec->data + vec->size;
    u32 *dst;
    u32 *src;
    u32 n = end - (u32 *)pos - 1;
    if (n) {
        dst = (u32 *)pos;
        for (src = (u32 *)pos + 1; src < end; src++, dst++) {
            *dst = *src;
        }
    }
    vec->size--;
    return pos;
}

/* from m777DLL lib fn_1_1E758 */
M709_MOTMODEL *fn_1_2E6BC(M709_MOTMODEL *mm, u32 dataNum)
{
    fn_1_2CB1C(&mm->model, dataNum);
    mm->mots.cap = 0;
    mm->mots.size = 0;
    mm->mots.data = NULL;
    return mm;
}

/* from m777DLL lib fn_1_1E7C4 */
M709_VECTOR *fn_1_2E728(M709_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        if (vec != NULL) {
            fn_1_2F5D0(vec, 0);
        }
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

/* from m777DLL lib fn_1_1E824 */
M709_VECTOR *fn_1_2E788(M709_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        fn_1_2F5D0(vec, 0);
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

/* from m777DLL lib fn_1_1E87C */
M709_MOTMODEL *fn_1_2E7E0(M709_MOTMODEL *mm, M709_MODEL *src)
{
    fn_1_2CECC(&mm->model, src);
    mm->mots.cap = 0;
    mm->mots.size = 0;
    mm->mots.data = NULL;
    return mm;
}

/* from m777DLL lib fn_1_1E8E8 */
M709_MOTMODEL *fn_1_2E84C(M709_MOTMODEL *mm, s16 del)
{
    if (mm != NULL) {
        if (&mm->mots != NULL) {
            fn_1_2F5D0(&mm->mots, 0);
        }
        if (mm != NULL) {
            fn_1_2CF80(&mm->model, -1);
        }
        if (del > 0) {
            fn_1_1E8D0(mm);
        }
    }
    return mm;
}

/* from m777DLL lib fn_1_1E974 */
void fn_1_2E8D8(M709_MOTMODEL *mm, u32 dataNum)
{
    void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
    s16 motId = Hu3DJointMotion(mm->model.id, data);
    M709_MOTENT ent;
    ent.dataNum = dataNum;
    ent.motId = motId;
    fn_1_2EF98(&mm->mots, (M709_MOTENT *)mm->mots.data + mm->mots.size, 1, &ent);
}

/* from m777DLL lib fn_1_1EA10 */
void fn_1_2E974(M709_MOTMODEL *mm, u32 *list, s32 num)
{
    u32 *end = list + num;
    u32 *p;
    for (p = list; p != end; p++) {
        u32 dataNum = *p;
        void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
        s16 motId = Hu3DJointMotion(mm->model.id, data);
        M709_MOTENT ent;
        ent.dataNum = dataNum;
        ent.motId = motId;
        fn_1_2EF98(&mm->mots, (M709_MOTENT *)mm->mots.data + mm->mots.size, 1, &ent);
    }
}

/* from m777DLL lib fn_1_1EAD4 */
void fn_1_2EA38(M709_MOTMODEL *mm, u32 dataNum, u32 attr)
{
    s16 cur = Hu3DMotionEndCheck(mm->model.id) ? -1 : Hu3DMotionIDGet(mm->model.id);
    s16 motId = fn_1_2EE1C(mm, dataNum);
    if (motId != cur) {
        u32 set;
        u32 reset;
        Hu3DMotionSet(mm->model.id, motId);
        Hu3DMotionSpeedSet(mm->model.id, 1.0f);
        set = attr & (HU3D_MOTATTR | 7);
        reset = (~attr & (HU3D_MOTATTR | 7)) | HU3D_MOTATTR;
        fn_1_2D000(&mm->model, reset);
        fn_1_2CFC8(&mm->model, set);
    }
}

/* from m777DLL lib fn_1_1EBC8 */
void fn_1_2EB2C(M709_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr)
{
    s16 cur = Hu3DMotionEndCheck(mm->model.id) ? -1 : Hu3DMotionIDGet(mm->model.id);
    s16 shift = Hu3DMotionShiftIDGet(mm->model.id);
    s16 target = shift > 0 ? shift : cur;
    s16 motId = fn_1_2EE1C(mm, dataNum);
    if (motId != target) {
        fn_1_2CFC8(&mm->model, HU3D_MOTATTR | 2);
        Hu3DMotionShiftSet(mm->model.id, motId, end, start, attr);
        Hu3DMotionShiftSpeedSet(mm->model.id, 1.0f);
    }
}

/* from m777DLL lib fn_1_1ECDC */
void fn_1_2EC40(M709_MOTMODEL *mm, u32 dataNum)
{
    Hu3DMotionOverlaySet(mm->model.id, fn_1_2EE1C(mm, dataNum));
    Hu3DMotionOverlaySpeedSet(mm->model.id, 1.0f);
}

/* from m777DLL lib fn_1_1ED54 */
void fn_1_2ECB8(M709_MOTMODEL *mm, u32 dataNum, u32 attr)
{
    Hu3DMotionShapeSet(mm->model.id, fn_1_2EE1C(mm, dataNum));
    Hu3DMotionShapeSpeedSet(mm->model.id, 1.0f);
    fn_1_2D000(&mm->model, HU3D_MOTATTR | 0x1C0);
    fn_1_2CFC8(&mm->model, attr & (HU3D_MOTATTR | 0x1C0));
    if ((attr & ~HU3D_MOTATTR) & (HU3D_MOTATTR | 0x100)) {
        fn_1_2DEEC(&mm->model, fn_1_2E0F0(&mm->model));
    }
}

/* from m777DLL lib fn_1_1EE24 */
void fn_1_2ED88(M709_MOTMODEL *mm, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_2EE1C(mm, dataNum), attr);
}

/* from m777DLL lib fn_1_1EE60 */
u8 fn_1_2EDC4(M709_MOTMODEL *mm)
{
    return Hu3DMotionShiftIDGet(mm->model.id) < 0;
}

/* from m777DLL lib fn_1_1EEA4 */
u8 fn_1_2EE08(M709_MOTENT *ent, u32 dataNum)
{
    return ent->dataNum == dataNum;
}

/* from m777DLL lib fn_1_1EEB8 */
s16 fn_1_2EE1C(M709_MOTMODEL *mm, u32 dataNum)
{
    M709_MOTENT *ent = mm->mots.data;
    M709_MOTENT *end = (M709_MOTENT *)mm->mots.data + mm->mots.size;
    u8 (*pred)(M709_MOTENT *, u32) = fn_1_2EE08;

    while (ent != end && !pred(ent, dataNum)) {
        ent++;
    }
    if (ent == end) {
        void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
        M709_MOTENT newEnt;
        newEnt.dataNum = dataNum;
        newEnt.motId = Hu3DJointMotion(mm->model.id, data);
        fn_1_2EF98(&mm->mots, (M709_MOTENT *)mm->mots.data + mm->mots.size, 1, &newEnt);
        return ((M709_MOTENT *)mm->mots.data)[mm->mots.size - 1].motId;
    }
    return ent->motId;
}

/* from m777DLL lib fn_1_1F034 */
void fn_1_2EF98(M709_VECTOR *vec, M709_MOTENT *pos, u32 num, M709_MOTENT *value)
{
    M709_VectorInsert(vec, pos, num, value, sizeof(M709_MOTENT), 0x1FFFFFFF);
}

/* from m756DLL lib fn_1_19F48 */
void *fn_1_2F5D0(M709_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_2F65C(vec);
        if (vec->data) {
            fn_1_1E8D0(vec->data);
        }
        if (del > 0) {
            fn_1_1E8D0(vec);
        }
    }
    return vec;
}

/* from m756DLL lib fn_1_19FD4 */
void fn_1_2F65C(M709_VECTOR *vec)
{
    vec->size = 0;
}


/* ---- mt19937.cpp ---- */

static const u32 lbl_1_rodata_2DB8[2] = { 0, 0x9908B0DF };

void fn_1_2F6B8(M709_MT *mt, u32 seed)
{
    mt->mt[0] = seed;
    for (mt->index = 1; mt->index < 624; mt->index++) {
        mt->mt[mt->index] = 1812433253 * (mt->mt[mt->index - 1] ^ (mt->mt[mt->index - 1] >> 30)) + mt->index;
    }
}

void fn_1_2F72C(M709_MT *mt, u32 *key, u32 keyLen)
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

static inline u32 M709_MTNext(M709_MT *mt)
{
    u32 y;
    if (mt->index >= 624) {
        u32 kk;
        for (kk = 0; kk < 624 - 397; kk++) {
            y = (mt->mt[kk] & 0x80000000) | (mt->mt[kk + 1] & 0x7FFFFFFF);
            mt->mt[kk] = mt->mt[kk + 397] ^ (y >> 1) ^ lbl_1_rodata_2DB8[y & 1];
        }
        for (; kk < 623; kk++) {
            y = (mt->mt[kk] & 0x80000000) | (mt->mt[kk + 1] & 0x7FFFFFFF);
            mt->mt[kk] = mt->mt[kk + (397 - 624)] ^ (y >> 1) ^ lbl_1_rodata_2DB8[y & 1];
        }
        y = (mt->mt[623] & 0x80000000) | (mt->mt[0] & 0x7FFFFFFF);
        mt->mt[623] = mt->mt[396] ^ (y >> 1) ^ lbl_1_rodata_2DB8[y & 1];
        mt->index = 0;
    }
    y = mt->mt[mt->index++];
    y ^= (y >> 11);
    y ^= (y << 7) & 0x9D2C5680;
    y ^= (y << 15) & 0xEFC60000;
    y ^= (y >> 18);
    return y;
}

u32 fn_1_2F8F0(M709_MT *mt)
{
    return M709_MTNext(mt);
}

s32 fn_1_2FA7C(M709_MT *mt)
{
    return M709_MTNext(mt) >> 1;
}

/* [0, 1] */
float fn_1_2FC14(M709_MT *mt)
{
    return 2.3283064e-10f * (float)M709_MTNext(mt);
}

/* [0, 1) */
float fn_1_2FDD8(M709_MT *mt)
{
    return 2.3283064e-10f * (float)M709_MTNext(mt);
}

/* (0, 1) */
float fn_1_2FF9C(M709_MT *mt)
{
    return 2.3283064e-10f * (0.5f + (float)M709_MTNext(mt));
}

/* [0, 1) with 53-bit resolution */
double fn_1_30170(M709_MT *mt)
{
    u32 a = M709_MTNext(mt) >> 5;
    u32 b = M709_MTNext(mt) >> 6;
    return 1.1102230246251565e-16 * (67108864.0 * a + b);
}

/* [0, 1) with 23-bit resolution */
float fn_1_304E8(M709_MT *mt)
{
    return 1.1920929e-07f * (float)(M709_MTNext(mt) >> 9);
}

/* ---- the player object (random.cpp holds the rest) ---- */

/* Pad number, or -1 for a computer player. */
static inline s32 M709_PlayerPad(M709_PLAYER *player)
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



/* ---- random.cpp ---- */

M709_MT lbl_1_bss_F0;

void fn_1_306B8(u32 seed)
{
    fn_1_2F6B8(&lbl_1_bss_F0, seed);
}

s32 fn_1_306E8(void)
{
    return fn_1_2FA7C(&lbl_1_bss_F0);
}

/* [0, max) */
s32 fn_1_30710(s32 max)
{
    s32 value;
    if (max == 0) {
        value = 0;
    }
    else {
        value = fn_1_2FA7C(&lbl_1_bss_F0) % max;
    }
    return value;
}

float fn_1_3076C(void)
{
    return fn_1_304E8(&lbl_1_bss_F0);
}

float fn_1_30794(float max)
{
    return max * fn_1_30170(&lbl_1_bss_F0);
}

float fn_1_307CC(float min, float max)
{
    return min + (max - min) * fn_1_2FC14(&lbl_1_bss_F0);
}

void fn_1_3081C(void)
{
    fn_1_2F6B8(&lbl_1_bss_F0, 5489);
}

/* The library's static initialisers, in target order. */
__declspec(section ".ctors") static void (*const lbl_1_lib_ctors[])(void) = { fn_1_2C980, fn_1_3081C, };
