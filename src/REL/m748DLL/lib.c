#include "REL/m748DLL.h"
#include "REL/m748DLL_vec.h"

/* ---- 3D sound (no RCS Id: the end of the game's own files) ---- */

M748_PANINFO lbl_1_data_1D0[16] = { { 48, 80, 1.2f } };
M748_VOLINFO lbl_1_data_290 = { 32, 110, 20000.0f, 100.0f };

static inline HU3D_CAMERA *M748_CameraGet(u16 mask)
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

static inline M748_PANINFO *M748_PanInfoGet(u16 mask)
{
    s32 i;
    M748_PANINFO *info = lbl_1_data_1D0;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            return info;
        }
    }
    return lbl_1_data_1D0;
}

static inline s32 M748_VolumeCalc(float dist)
{
    M748_VOLINFO *vol = &lbl_1_data_290;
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

static inline void M748_PanSet(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    s32 i;
    M748_PANINFO *info = lbl_1_data_1D0;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            info->panMin = panMin;
            info->panMax = panMax;
            info->aspect = aspect;
        }
    }
}

static inline float M748_Project(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M748_PANINFO *info)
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

static inline s16 M748_PanCalc(HuVecF *screen, M748_PANINFO *info)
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

static inline float M748_CameraDist(u16 mask, HuVecF *pos)
{
    HU3D_CAMERA *cam = M748_CameraGet(mask);
    HuVecF dir;
    PSVECSubtract(&cam->pos, pos, &dir);
    return PSVECMag(&dir);
}

/* Pan of a 3D position as seen from the first camera in mask. */
static inline s16 M748_PanGet(u16 mask, HuVecF *pos)
{
    M748_PANINFO *info = M748_PanInfoGet(mask);
    HU3D_CAMERA *cam = M748_CameraGet(mask);
    HuVecF screen;
    M748_Project(pos, &screen, cam, info);
    return M748_PanCalc(&screen, info);
}

HU3D_CAMERA *fn_1_DF48(u16 mask)
{
    return M748_CameraGet(mask);
}

M748_PANINFO *fn_1_DFAC(u16 mask)
{
    return M748_PanInfoGet(mask);
}

float fn_1_E010(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M748_PANINFO *info)
{
    return M748_Project(pos, out, cam, info);
}

s32 fn_1_E164(float dist)
{
    return M748_VolumeCalc(dist);
}

s16 fn_1_E258(HuVecF *screen, M748_PANINFO *info)
{
    return M748_PanCalc(screen, info);
}

s32 fn_1_E348(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_E370(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_E398(s32 volMin, s32 volMax, float distNear, float distFar)
{
    M748_VOLINFO *vol = &lbl_1_data_290;
    vol->volMin = volMin;
    vol->volMax = volMax;
    vol->distNear = distNear;
    vol->distFar = distFar;
}

void fn_1_E3C4(void) { }

void fn_1_E3C8(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    M748_PanSet(mask, panMin, panMax, aspect);
}

void fn_1_E428(s32 layout)
{
    switch (layout) {
        case 0:
            M748_PanSet(1, 48, 80, 1.2f);
            break;
        case 1:
            M748_PanSet(3, 48, 80, 2.4f);
            break;
        case 2:
            M748_PanSet(1, 48, 64, 0.6f);
            M748_PanSet(2, 64, 80, 0.6f);
            break;
        case 3:
            M748_PanSet(5, 48, 64, 1.2f);
            M748_PanSet(10, 64, 80, 1.2f);
            break;
        case 4:
            M748_PanSet(1, 48, 56, 0.3f);
            M748_PanSet(2, 56, 64, 0.3f);
            M748_PanSet(4, 64, 72, 0.3f);
            M748_PanSet(8, 72, 80, 0.3f);
            break;
    }
}

s32 fn_1_E850(u16 camMask, HuVecF *pos)
{
    return M748_VolumeCalc(M748_CameraDist(camMask, pos));
}

s16 fn_1_E9D4(u16 mask, HuVecF *pos)
{
    return M748_PanGet(mask, pos);
}

void fn_1_EC6C(u16 mask, HuVecF *pos, s32 *vol, s32 *pan)
{
    M748_PANINFO *info = M748_PanInfoGet(mask);
    HU3D_CAMERA *cam = M748_CameraGet(mask);
    HuVecF screen;
    float dist = M748_Project(pos, &screen, cam, info);
    *vol = (s16)M748_VolumeCalc(dist);
    *pan = M748_PanCalc(&screen, info);
}

s32 fn_1_F04C(u16 mask, s32 seId, HuVecF *pos)
{
    return HuAudFXPlayPan(seId, M748_PanGet(mask, pos));
}

void fn_1_F30C(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    HuAudFXPlayDelayPan(seId, M748_PanGet(mask, pos), delay);
}

s32 fn_1_F5D4(u16 mask, s32 seId, HuVecF *pos)
{
    M748_PANINFO *info = M748_PanInfoGet(mask);
    HU3D_CAMERA *cam = M748_CameraGet(mask);
    HuVecF screen;
    float dist = M748_Project(pos, &screen, cam, info);
    s32 vol = M748_VolumeCalc(dist);
    return HuAudFXPlayVolPan(seId, vol, M748_PanCalc(&screen, info));
}

void fn_1_F9CC(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    M748_PANINFO *info = M748_PanInfoGet(mask);
    HU3D_CAMERA *cam = M748_CameraGet(mask);
    HuVecF screen;
    float dist = M748_Project(pos, &screen, cam, info);
    s32 vol = M748_VolumeCalc(dist);
    HuAudFXPlayDelayVolPan(seId, vol, M748_PanCalc(&screen, info), delay);
}

s16 fn_1_FDCC(u16 mask, s32 seNo, HuVecF *pos)
{
    s16 pan = M748_PanGet(mask, pos);
    HuAudFXPanning(seNo, pan);
    return pan;
}

void fn_1_1009C(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M748_PanGet(mask, pos));
}

BOOL fn_1_1035C(u16 mask, s32 seNo, HuVecF *pos)
{
    return HuAudFXVolSet(seNo, M748_VolumeCalc(M748_CameraDist(mask, pos))) == 0;
}

void fn_1_104FC(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoiceVolSet(charNo, M748_VolumeCalc(M748_CameraDist(mask, pos)));
}

void fn_1_10694(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M748_PanGet(mask, pos));
    CharModelVoiceVolSet(charNo, M748_VolumeCalc(M748_CameraDist(mask, pos)));
}

BOOL fn_1_10AE0(s32 seNo, s16 pitch)
{
    return HuAudFXPitchSet(seNo, pitch) == 0;
}

/* ---- Sprite animation cache: std::map<u32 dataNum, ANIMDATA *> ---- */

M748_TREE *lbl_1_bss_460;


#define M748_TREE_PARENT(node) ((M748_TREENODE *)((node)->parentColor & ~1))
#define M748_TREE_RED(node) ((node)->parentColor & 1)
#define M748_TREE_END(tree) ((M748_TREENODE *)&(tree)->root)

static inline M748_TREE *M748_AnimCacheCreate(void)
{
    M748_TREE *tree = lbl_1_bss_460;
    if (tree == NULL) {
        tree = fn_1_1361C(sizeof(M748_TREE));
        if (tree) {
            u8 comp;
            u8 alloc;
            lbl_1_bss_460 = tree;
            fn_1_12AF4(tree, &comp, &alloc);
        }
    }
    return tree;
}

static inline void M748_TreeClear(M748_TREE *tree)
{
    if (tree && tree->root) {
        fn_1_12688(tree, tree->root);
    }
}

static inline ANIMDATA *M748_AnimCacheGet(u32 dataNum)
{
    M748_TREE *tree = lbl_1_bss_460;
    M748_TREENODE *it;
    ANIMDATA *anim;
    fn_1_1257C(&it, tree, &dataNum);
    if (it != M748_TREE_END(tree)) {
        return it->value;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_12454(tree, &dataNum)->value = anim;
    HuSprAnimLock(anim);
    return anim;
}

u16 lbl_1_bss_458; /* cameras whose viewport keeps the screen shape */
u16 lbl_1_data_2A0 = 0xFFFF; /* cameras kept inside the safe area */
s32 lbl_1_data_2A4 = 2; /* overlap between viewports in pixels */
float lbl_1_data_2A8 = 1.2f; /* aspect ratio */
float lbl_1_data_2AC[16] = {
    45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f,
    45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f, 45.0f,
}; /* each camera's last field of view */

static const s32 lbl_1_rodata_380 = 0;

static const s32 lbl_1_rodata_384 = 0;

static const s32 lbl_1_rodata_388 = 0;

static const s32 lbl_1_rodata_38C = 0;

extern float lbl_1_data_2A8;


void fn_1_10B18(u16 mask)
{
    M748_CameraOff(mask);
}

void fn_1_10C3C(u16 mask, float aspect)
{
    M748_CameraAspectSet(mask, aspect);
}

float fn_1_10D08(float *x0, float *x1, float y0, float y1)
{
    return M748_FitAspect(x0, x1, y0, y1);
}

void fn_1_10E1C(float *a, float *b, float max, float min)
{
    M748_Clamp(a, b, max, min);
}

void fn_1_10FB8(u16 mask, s32 x0, s32 x1, s32 y0, s32 y1)
{
    float w;
    float h;
    float fx0;
    float fx1;
    float fy0;
    float fy1;
    float aspect;

    if (x1 <= x0 || y1 <= y0 || x1 <= 0 || y1 <= 0 || x0 >= 640 || y0 >= 480) {
        M748_CameraOff(mask);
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
    aspect = lbl_1_data_2A8;
    if (lbl_1_data_2A0 & mask) {
        M748_Clamp(&fx0, &fx1, 640.0f, 17.777779f);
        M748_Clamp(&fy0, &fy1, 480.0f, 40.0f);
    }
    if (lbl_1_bss_458 & mask) {
        aspect = M748_FitAspect(&fy0, &fy1, fx0, fx1);
    }
    Hu3DCameraViewportSet(mask, fx0, fy0, fx1 - fx0, fy1 - fy0, 0.0f, 1.0f);
    Hu3DCameraScissorSet(mask, x0, y0, w, h);
    M748_CameraAspectSet(mask, aspect);
}

void fn_1_1173C(s32 layout)
{
    fn_1_11A0C(2);
    switch (layout) {
        case 0:
            fn_1_1183C(TRUE);
            fn_1_118F8(2.057143f);
            fn_1_118B4(1);
            fn_1_118D4(2);
            break;
        case 1:
            fn_1_1183C(TRUE);
            fn_1_118F8(0.6333333f);
            fn_1_118B4(1);
            fn_1_118D4(2);
            break;
        case 2:
            fn_1_1183C(TRUE);
            fn_1_118F8(1.0857143f);
            fn_1_118B4(1);
            fn_1_118D4(14);
            break;
        case 3:
            fn_1_1183C(FALSE);
            fn_1_118F8(0.3f);
            fn_1_118B4(1);
            fn_1_118D4(14);
            break;
    }
}

void fn_1_1183C(BOOL on)
{
    lbl_1_data_2A0 = on ? 0xFFFF : 0;
}

void fn_1_11878(BOOL on)
{
    lbl_1_bss_458 = on ? 0xFFFF : 0;
}

void fn_1_118B4(u16 mask)
{
    lbl_1_bss_458 |= mask;
}

void fn_1_118D4(u16 mask)
{
    lbl_1_bss_458 &= ~mask;
}

void fn_1_118F8(float aspect)
{
    lbl_1_data_2A8 = aspect;
}

float fn_1_11908(float h, float w)
{
    return (276480.0f * h) / (307200.0f * w);
}

void fn_1_11930(s32 *xs, s32 *ys, s32 nx, s32 ny)
{
    u16 bit = 1;
    s32 num = 0;
    s32 i;
    s32 j;

    for (j = 0; j < ny; j++) {
        for (i = 0; i < nx; i++) {
            fn_1_10FB8(bit, xs[i * 2], xs[i * 2 + 1], ys[j * 2], ys[j * 2 + 1]);
            if (++num >= 16) {
                return;
            }
            bit <<= 1;
        }
    }
}

void fn_1_11A0C(s32 overlap)
{
    lbl_1_data_2A4 = overlap;
}

s32 fn_1_11A1C(void)
{
    return lbl_1_data_2A4;
}

void fn_1_11A2C(s32 x)
{
    s32 y = lbl_1_rodata_380;
    fn_1_11B7C(&x, &y, 1, 0);
}

void fn_1_11A70(s32 y)
{
    s32 x = lbl_1_rodata_384;
    fn_1_11B7C(&x, &y, 0, 1);
}

void fn_1_11AB4(s32 x, s32 y)
{
    fn_1_11B7C(&x, &y, 1, 1);
}

void fn_1_11AEC(s32 *xs, s32 nx)
{
    s32 y = lbl_1_rodata_388;
    fn_1_11B7C(xs, &y, nx, 0);
}

void fn_1_11B34(s32 *ys, s32 ny)
{
    s32 x = lbl_1_rodata_38C;
    fn_1_11B7C(&x, ys, 0, ny);
}

void fn_1_11B7C(s32 *xs, s32 *ys, s32 nx, s32 ny)
{
    s32 cellsX[(16 + 1) * 2];
    s32 cellsY[(16 + 1) * 2];
    s32 *px = cellsX;
    s32 *py = cellsY;
    s32 lo = lbl_1_data_2A4 / 2;
    s32 hi = lbl_1_data_2A4 - lo;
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
            fn_1_10FB8(bit, cellsX[i * 2], cellsX[i * 2 + 1], cellsY[j * 2], cellsY[j * 2 + 1]);
            if (++num >= 16) {
                return;
            }
            bit <<= 1;
        }
    }
}

M748_TREE *fn_1_11D48(void)
{
    return M748_AnimCacheCreate();
}

M748_TREE *fn_1_11DC8(M748_TREE *tree, s16 del)
{
    if (tree) {
        M748_TreeClear(tree);
        if (del > 0) {
            fn_1_1371C(tree);
        }
    }
    return tree;
}

void fn_1_11E4C(void)
{
    M748_TREE *tree = lbl_1_bss_460;
    if (tree) {
        M748_TreeClear(tree);
        if (tree) {
            lbl_1_bss_460 = NULL;
        }
        fn_1_1371C(tree);
    }
}

ANIMDATA *fn_1_11EE8(u32 dataNum)
{
    return M748_AnimCacheGet(dataNum);
}

M748_TREE *fn_1_11FA8(void)
{
    return M748_AnimCacheCreate();
}

void fn_1_12028(void)
{
    M748_TREE *tree = lbl_1_bss_460;
    if (tree) {
        M748_TreeClear(tree);
        if (tree) {
            lbl_1_bss_460 = NULL;
        }
        fn_1_1371C(tree);
    }
}

void fn_1_120C4(u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    while (dataNum != end) {
        M748_AnimCacheGet(*dataNum++);
    }
}

ANIMDATA *fn_1_121B4(u32 dataNum)
{
    return M748_AnimCacheGet(dataNum);
}

void fn_1_12290(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT)
{
    ANIMDATA *anim = M748_AnimCacheGet(dataNum);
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

M748_TREE *fn_1_123D8(M748_TREE *tree, s16 del)
{
    if (tree) {
        M748_TreeClear(tree);
        if (del > 0) {
            fn_1_1371C(tree);
        }
    }
    return tree;
}

/* operator[]: find the key or insert it with a NULL value. */
M748_TREEPAIR *fn_1_12454(M748_TREE *tree, u32 *key)
{
    M748_TREENODE *found = NULL;
    M748_TREENODE *parent = M748_TREE_END(tree);
    M748_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M748_TREEPAIR pair;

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
        return (M748_TREEPAIR *)&fn_1_12B34(tree, parent, left, leftmost, &pair)->key;
    }
    return (M748_TREEPAIR *)&found->key;
}

/* find(): lower bound, then end() unless the keys are equal. */
void fn_1_1257C(M748_TREENODE **result, M748_TREE *tree, u32 *key)
{
    M748_TREENODE *node = tree->root;
    M748_TREENODE *lower = M748_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M748_TREE_END(tree) || *key < lower->key) {
        *result = M748_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

void fn_1_132C8(void *alloc);
void fn_1_132CC(M748_TREE *tree);
void fn_1_132F8(void *alloc, void *pair);

/* Destroys a subtree (the target inlines two levels of the recursion). */
void fn_1_12688(M748_TREE *tree, M748_TREENODE *node)
{
    if (node->left) {
        fn_1_12688(tree, node->left);
    }
    if (node->right) {
        fn_1_12688(tree, node->right);
    }
    fn_1_132F8(fn_1_12AF0(tree), &node->key);
    fn_1_132D0(fn_1_12AE8(tree), node, 1);
}

void *fn_1_12AE8(M748_TREE *tree)
{
    return &tree->root;
}

void *fn_1_12AF0(M748_TREE *tree)
{
    return tree;
}

M748_TREE *fn_1_12AF4(M748_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M748_TREE_END(tree);
    return tree;
}

M748_TREENODE *fn_1_12B34(M748_TREE *tree, M748_TREENODE *parent, u8 left, u8 leftmost, M748_TREEPAIR *pair)
{
    M748_TREENODE *node;
    if (tree->size > (u32)-2) {
        fprintf(M748_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1361C(sizeof(M748_TREENODE));
    if (node == NULL) {
        fprintf(M748_STDERR, "Memory allocation failure");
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
    fn_1_12C9C(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* Red-black rebalance after an insert. */
void fn_1_12C9C(M748_TREENODE *x, M748_TREENODE *root)
{
    M748_TREENODE *y;
    x->parentColor |= 1;
    while (x != root && M748_TREE_RED(M748_TREE_PARENT(x))) {
        M748_TREENODE *parent = M748_TREE_PARENT(x);
        M748_TREENODE *grand = M748_TREE_PARENT(parent);
        if (parent == grand->left) {
            y = grand->right;
            if (y && M748_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->right) {
                    x = parent;
                    fn_1_131A4(x, &root);
                }
                M748_TREE_PARENT(x)->parentColor &= ~1;
                M748_TREE_PARENT(M748_TREE_PARENT(x))->parentColor |= 1;
                fn_1_130DC(M748_TREE_PARENT(M748_TREE_PARENT(x)), &root);
            }
        }
        else {
            y = grand->left;
            if (y && M748_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->left) {
                    x = parent;
                    fn_1_130DC(x, &root);
                }
                M748_TREE_PARENT(x)->parentColor &= ~1;
                M748_TREE_PARENT(M748_TREE_PARENT(x))->parentColor |= 1;
                fn_1_131A4(M748_TREE_PARENT(M748_TREE_PARENT(x)), &root);
            }
        }
    }
    root->parentColor &= ~1;
}

/* Rotate right. */
void fn_1_130DC(M748_TREENODE *x, M748_TREENODE **root)
{
    M748_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M748_TREE_PARENT(x)->left) {
        M748_TREE_PARENT(x)->left = y;
    }
    else {
        M748_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* Rotate left. */
void fn_1_131A4(M748_TREENODE *x, M748_TREENODE **root)
{
    M748_TREENODE *y = x->right;
    if (*root == x) {
        *root = y;
    }
    x->right = y->left;
    if (y->left) {
        y->left->parentColor = (u32)x | (y->left->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M748_TREE_PARENT(x)->left) {
        M748_TREE_PARENT(x)->left = y;
    }
    else {
        M748_TREE_PARENT(x)->right = y;
    }
    y->left = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

M748_TREE *fn_1_1326C(M748_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_460 = NULL;
        if (del > 0) {
            fn_1_1371C(tree);
        }
    }
    return tree;
}

void fn_1_132C8(void *alloc) { }

void fn_1_132CC(M748_TREE *tree) { }

void fn_1_132D0(void *alloc, M748_TREENODE *node, s32 num)
{
    fn_1_1371C(node);
}

void fn_1_132F8(void *alloc, void *pair) { }

/* ---- heap.cpp ---- */

extern const s32 lbl_1_rodata_248; /* heap size */
extern const s32 lbl_1_rodata_24C; /* heap kind */

M748_MEMMAN *lbl_1_bss_468;
M748_DTORLINK *lbl_1_bss_470;


static inline void *M748_HeapAlloc(s32 size)
{
    void *ptr;
    switch (lbl_1_rodata_24C) {
        case 0:
            ptr = HuMemDirectMallocNum(HEAP_HEAP, size, 0x10000000);
            break;
        default:
            ptr = HuMemDirectMallocNum(HEAP_MODEL, size, 0x10000000);
            break;
    }
    return ptr;
}

void *fn_1_132FC(s32 size)
{
    return M748_HeapAlloc(size);
}

void fn_1_13380(void)
{
    if (lbl_1_bss_468 == NULL) {
        s32 size = lbl_1_rodata_248;
        lbl_1_bss_468 = fn_1_13878(M748_HeapAlloc(size), size);
    }
}

/* __register_global_object */
void fn_1_1344C(void *obj, void (*dtor)(void *, s32), M748_DTORLINK *link)
{
    link->next = lbl_1_bss_470;
    link->dtor = dtor;
    link->obj = obj;
    lbl_1_bss_470 = link;
}

/* __destroy_global_chain */
void fn_1_13474(void)
{
    M748_DTORLINK *link;
    while ((link = lbl_1_bss_470) != NULL) {
        lbl_1_bss_470 = link->next;
        link->dtor(link->obj, -1);
    }
}

/* ---- MSL pointer-to-member runtime (ptmf), as in m717 sub6 ---- */
#ifdef __MWERKS__
/* __ptmf_test: nonzero if the member pointer is set. */
asm s32 fn_1_134D4(register void *ptmf)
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
asm s32 fn_1_13504(register void *a, register void *b)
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
asm void fn_1_13540(void)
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
asm void fn_1_13574(void)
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
asm void fn_1_135A8(void)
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
asm void fn_1_135D0(void)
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
asm void *fn_1_135F8(register s32 offset, register void *src, register void *dst)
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

void *fn_1_1361C(u32 size)
{
    void *ptr;
    if (lbl_1_bss_468 == NULL) {
        fn_1_13380();
    }
    ptr = fn_1_13A68(lbl_1_bss_468, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void *fn_1_1369C(u32 size)
{
    void *ptr;
    if (lbl_1_bss_468 == NULL) {
        fn_1_13380();
    }
    ptr = fn_1_13A68(lbl_1_bss_468, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void fn_1_1371C(void *ptr)
{
    if (!lbl_1_bss_468) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_138C8(lbl_1_bss_468, ptr);
}

void fn_1_13780(void *ptr)
{
    if (!lbl_1_bss_468) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_138C8(lbl_1_bss_468, ptr);
}

/* ---- heap.cpp: the block allocator ---- */

/* Takes size bytes from a free block, splitting it when 32 bytes or more are left. */
void *fn_1_137E4(M748_MEMMAN *man, M748_MEMBLOCK *block, s32 size)
{
    M748_MEMBLOCK *rest;
    s32 restSize;
    if (block == NULL) {
        return NULL;
    }
    restSize = block->size - size;
    if (restSize < 32) {
        block->size = -block->size;
        return block + 1;
    }
    rest = (M748_MEMBLOCK *)((u8 *)block + size);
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

M748_MEMMAN *fn_1_13878(void *buf, s32 size)
{
    M748_MEMMAN *man = buf;
    fn_1_139F0(man, man + 1, size - sizeof(M748_MEMMAN));
    return man;
}

void fn_1_138C8(M748_MEMMAN *man, void *ptr)
{
    M748_MEMBLOCK *block;
    M748_MEMBLOCK *next;
    M748_MEMBLOCK *prev;
    if (ptr == NULL) {
        return;
    }
    block = (M748_MEMBLOCK *)ptr - 1;
    block->size = -block->size;
    block->freeNext = man->freeList;
    man->freeList = block;
    next = block->next;
    if (next->size > 0 && next > block) {
        block->size += next->size;
        block->next = next->next;
        next->next->prev = block;
        fn_1_139AC(man, next);
    }
    prev = block->prev;
    if (prev->size > 0 && prev < block) {
        prev->size += block->size;
        prev->next = block->next;
        prev->next->prev = prev;
        fn_1_139AC(man, block);
    }
}

/* Unlinks a block from the free list. */
void fn_1_139AC(M748_MEMMAN *man, M748_MEMBLOCK *block)
{
    M748_MEMBLOCK **link;
    man->freeNum--;
    for (link = &man->freeList; *link != block; link = &(*link)->freeNext) { }
    *link = block->freeNext;
}

void fn_1_139F0(M748_MEMMAN *man, void *start, s32 size)
{
    M748_MEMBLOCK *first = (M748_MEMBLOCK *)(((u32)start + 31) & ~31);
    size = (size - ((u32)first - (u32)start)) & ~31;
    man->freeList = first;
    man->freeNum = 1;
    man->first = first;
    first->next = first;
    first->prev = first;
    first->size = size;
    first->freeNext = NULL;
}

void *fn_1_13A68(M748_MEMMAN *man, u32 size)
{
    size = ((size + 31) & ~31) + sizeof(M748_MEMBLOCK);
    return fn_1_137E4(man, fn_1_13AD0(man, size), size);
}

/* First fit: removes and returns the first free block of at least size bytes. */
M748_MEMBLOCK *fn_1_13AD0(M748_MEMMAN *man, u32 size)
{
    M748_MEMBLOCK **link = &man->freeList;
    while (*link) {
        M748_MEMBLOCK *block = *link;
        if (block->size >= size) {
            *link = block->freeNext;
            return block;
        }
        link = &block->freeNext;
    }
    return NULL;
}

/* ---- camera.cpp ---- */


/* Turns the view: pitch about the camera's right axis, then yaw about world Y. */
void fn_1_13B28(M748_CAMERA *cam, float pitch, float yaw)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    Mtx pitchMtx;
    Mtx yawMtx;

    fn_1_13F0C(cam, &right, &up, &back);
    PSMTXRotAxisRad(pitchMtx, &right, 0.017453292f * pitch);
    PSMTXRotRad(yawMtx, 'Y', 0.017453292f * yaw);
    PSMTXConcat(pitchMtx, yawMtx, rot);
    PSMTXMultVecSR(rot, &back, &back);
    PSMTXMultVecSR(rot, &up, &cam->up);
    PSVECSubtract(&cam->pos, &back, &cam->target);
}

/* Sets the pitch (degrees) about the camera's right axis. */
void fn_1_13BEC(M748_CAMERA *cam, float pitch)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    float xx, zz;
    float len;

    fn_1_13F0C(cam, &right, &up, &back);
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
void fn_1_13E44(M748_CAMERA *cam, float roll)
{
    HuVecF dir;
    Mtx rot;
    PSVECSubtract(&cam->target, &cam->pos, &dir);
    PSMTXRotAxisRad(rot, &dir, 0.017453292f * roll);
    PSMTXMultVec(rot, &cam->up, &cam->up);
}

/* Levels the camera: up becomes perpendicular to the right axis in the horizontal plane. */
void fn_1_13EB0(M748_CAMERA *cam)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    fn_1_13F0C(cam, &right, &up, &back);
    right.y = 0.0f;
    PSVECCrossProduct(&back, &right, &cam->up);
}

void fn_1_13F0C(M748_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back)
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

void fn_1_13FB4(M748_CAMERA *cam, Mtx out)
{
    C_MTXLookAt(out, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(out, out);
}


/* Moves the camera by a vector given in view space. */
void fn_1_14008(M748_CAMERA *cam, HuVecF *ofs)
{
    Mtx m;
    HuVecF world;
    C_MTXLookAt(m, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(m, m);
    PSMTXMultVecSR(m, ofs, &world);
    fn_1_14070(cam, &world);
}

void fn_1_14070(M748_CAMERA *cam, HuVecF *ofs)
{
    PSVECAdd(ofs, &cam->target, &cam->target);
    PSVECAdd(ofs, &cam->pos, &cam->pos);
}

void fn_1_140C4(M748_CAMERA *cam)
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
void fn_1_14158(M748_CAMERA *cam, HuVecF *pos)
{
    HuVecF ofs;
    PSVECSubtract(pos, &cam->pos, &ofs);
    cam->pos.x = pos->x;
    cam->pos.y = pos->y;
    cam->pos.z = pos->z;
    PSVECAdd(&cam->target, &ofs, &cam->target);
}

/* Moves the camera to the point t of the way from a to b, keeping the view direction. */
void fn_1_141C4(M748_CAMERA *cam, HuVecF *a, HuVecF *b, float t)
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

void fn_1_1427C(M748_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosSetV(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_142BC(M748_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_142FC(M748_CAMERA *cam)
{
    Hu3DShadowPosSet(&cam->pos, &cam->up, &cam->target);
}

/* ---- camera_ut0.cpp ---- */


static inline void M748_CamFitInit(M748_CAMFIT *fit)
{
    fit->pts.cap = 0;
    fit->pts.size = 0;
    fit->pts.data = NULL;
    fit->rad.cap = 0;
    fit->rad.size = 0;
    fit->rad.data = NULL;
}

static inline void M748_CamFitKill(M748_CAMFIT *fit)
{
    if (fit->rad.data) {
        fn_1_1371C(fit->rad.data);
    }
    fn_1_164BC(&fit->pts, 0);
}

/* Moves cam so that every target sphere fits in the view; returns the distance. */
float fn_1_14334(M748_CAMERA *cam, M748_FITVIEW *view, M748_VECTOR *targets)
{
    M748_CAMFIT fit;
    float dist;
    M748_CamFitInit(&fit);
    fn_1_14848(&fit, cam, view, targets);
    dist = fit.dist;
    M748_CamFitKill(&fit);
    return dist;
}

M748_CAMFIT *fn_1_14400(M748_CAMFIT *fit, s16 del)
{
    if (fit) {
        if (&fit->rad && &fit->rad && &fit->rad && fit->rad.data) {
            fn_1_1371C(fit->rad.data);
        }
        if (&fit->pts && &fit->pts) {
            fn_1_164BC(&fit->pts, 0);
        }
        if (del > 0) {
            fn_1_1371C(fit);
        }
    }
    return fit;
}

M748_VECTOR *fn_1_144CC(M748_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1371C(vec->data);
        }
        if (del > 0) {
            fn_1_1371C(vec);
        }
    }
    return vec;
}

M748_VECTOR *fn_1_14560(M748_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1371C(vec->data);
        }
        if (del > 0) {
            fn_1_1371C(vec);
        }
    }
    return vec;
}

/* As fn_1_14334 for one target. */
float fn_1_145EC(M748_CAMERA *cam, M748_FITVIEW *view, M748_FITTARGET *target)
{
    M748_VECTOR targets;
    M748_CAMFIT fit;
    float dist;
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_15664(&targets, 1, &target);
    M748_CamFitInit(&fit);
    fn_1_14848(&fit, cam, view, &targets);
    dist = fit.dist;
    M748_CamFitKill(&fit);
    if (targets.data) {
        fn_1_1371C(targets.data);
    }
    return dist;
}

M748_VECTOR *fn_1_14728(M748_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1371C(vec->data);
        }
        if (del > 0) {
            fn_1_1371C(vec);
        }
    }
    return vec;
}

M748_VECTOR *fn_1_147BC(M748_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1371C(vec->data);
        }
        if (del > 0) {
            fn_1_1371C(vec);
        }
    }
    return vec;
}


void fn_1_14848(M748_CAMFIT *fit, M748_CAMERA *cam, M748_FITVIEW *view, M748_VECTOR *targets)
{
    if (fn_1_148D8(fit, cam, targets) > 0) {
        fn_1_14AA0(fit, view);
        fn_1_14C40(fit);
        fn_1_14F18(fit);
        fn_1_14FEC(fit, view);
        fn_1_152FC(fit, cam);
    }
}

/* Collects the targets with a radius, in view space. */
s32 fn_1_148D8(M748_CAMFIT *fit, M748_CAMERA *cam, M748_VECTOR *targets)
{
    s32 num = targets->size;
    s32 i;
    if (num <= 0) {
        return 0;
    }
    C_MTXLookAt(fit->view, &cam->pos, &cam->up, &cam->target);
    fn_1_16460(&fit->pts);
    fit->rad.size = 0;
    fn_1_1623C(&fit->pts, num);
    fn_1_15B14(&fit->rad, num);
    for (i = 0; i < num; i++) {
        M748_FITTARGET *target = ((M748_FITTARGET **)targets->data)[i];
        float radius = target->radius;
        if (!(radius <= 0.0f)) {
            fn_1_15C48(&fit->pts, (HuVecF *)fit->pts.data + fit->pts.size, 1, &target->pos);
            fn_1_1575C(&fit->rad, (u32 *)fit->rad.data + fit->rad.size, 1, (u32 *)&radius);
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

void fn_1_14AA0(M748_CAMFIT *fit, M748_FITVIEW *view)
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
void fn_1_14C40(M748_CAMFIT *fit)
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

void fn_1_14F18(M748_CAMFIT *fit)
{
    fit->halfW = (fit->maxX - fit->minX) * 0.5f / fit->scaleX;
    fit->halfH = (fit->maxY - fit->minY) * 0.5f / fit->scaleY;
    fit->dist = (fit->halfW > fit->halfH) ? fit->halfW : fit->halfH;
}

/* Widens the bounds to the view's aspect ratio and adds the margins. */
void fn_1_14FEC(M748_CAMFIT *fit, M748_FITVIEW *view)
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

void fn_1_152FC(M748_CAMFIT *fit, M748_CAMERA *cam)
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

void fn_1_153C4(M748_FITVIEW *view)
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
void fn_1_15458(M748_FITVIEW *view, u16 bit)
{
    float fov;
    float near;
    float far;
    Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
    Hu3DCameraPerspectiveSet(bit, 57.29578f * view->fov, near, far, view->w / view->h);
}

/* Reads the fov of a Hu3D camera into the view (in radians). */
void fn_1_154D0(M748_FITVIEW *view, u16 bit)
{
    float tmp;
    Hu3DCameraPerspectiveGet(bit, &view->fov, &tmp, &tmp);
    view->fov = 0.017453292f * view->fov;
}

M748_VECTOR *fn_1_15528(M748_VECTOR *vec, s16 del)
{
    if (vec) {
        if (*(void **)&vec->data) {
            void **p = &vec->data;
            fn_1_1371C(*p);
        }
        if (del > 0) {
            fn_1_1371C(vec);
        }
    }
    return vec;
}

M748_VECTOR *fn_1_155AC(M748_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_164BC(vec, 0);
        }
        if (del > 0) {
            fn_1_1371C(vec);
        }
    }
    return vec;
}

M748_VECTOR *fn_1_1560C(M748_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_164BC(vec, 0);
        if (del > 0) {
            fn_1_1371C(vec);
        }
    }
    return vec;
}

void fn_1_15664(M748_VECTOR *vec, s32 num, void *value)
{
    if (num) {
        u32 *data;
        u32 n;
        if ((u32)num > 0x3FFFFFFF) {
            fprintf(M748_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_1361C(num * 4);
        if (data == NULL) {
            fprintf(M748_STDERR, "Memory allocation failure");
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

void fn_1_1575C(M748_VECTOR *vec, u32 *pos, u32 num, u32 *value)
{
    M748_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}

void fn_1_15B14(M748_VECTOR *vec, u32 num)
{
    M748_VectorReserve(vec, num, 4, 0x3FFFFFFF);
}

void fn_1_15C48(M748_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    M748_VectorInsert(vec, pos, num, value, sizeof(HuVecF), 0x15555555);
}

void fn_1_1623C(M748_VECTOR *vec, u32 num)
{
    M748_VectorReserve(vec, num, sizeof(HuVecF), 0x15555555);
}

void fn_1_16460(M748_VECTOR *vec)
{
    vec->size = 0;
}

void *fn_1_164BC(M748_VECTOR *vec, s16 del)
{
    if (vec) {
        vec->size = 0;
        if (vec->data) {
            fn_1_1371C(vec->data);
        }
        if (del > 0) {
            fn_1_1371C(vec);
        }
    }
    return vec;
}

/* ---- camera_ut1.cpp ---- */

static inline void M748_CamFromQuat(M748_CAMERA *cam, HuVecF *pos, Quaternion *rot)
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



/* Blends two cameras given as position and orientation. */

/* Blends two look-at cameras. */

/* ---- chara_motion.cpp ---- */


/* Motion names by the low 16 bits of their data number, for the warning in fn_1_12CD4. */
char *lbl_1_data_E34[196] = {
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

void *lbl_1_data_3C0[8] = { NULL, NULL, NULL, NULL, fn_1_168D8, fn_1_168D0, fn_1_165F8, fn_1_16870 };

M748_CAMMOTION *fn_1_16560(M748_CAMMOTION *cam, u32 dataNum, u16 camBit)
{
    cam->model.id = -1;
    fn_1_1C07C(&cam->listener, 1002);
    cam->vtbl = lbl_1_data_3C0;
    cam->listener.vtbl = &lbl_1_data_3C0[2];
    cam->motion = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_16688(cam, camBit);
    fn_1_20408(&cam->model, 0x40000002);
    return cam;
}

M748_CAMMOTION *fn_1_165F8(M748_CAMMOTION *cam, s16 del)
{
    if (cam) {
        cam->vtbl = lbl_1_data_3C0;
        cam->listener.vtbl = &lbl_1_data_3C0[2];
        Hu3DMotionKill(cam->motion);
        fn_1_1C158(&cam->listener, 0);
        if (cam) {
            fn_1_203C0(&cam->model, -1);
        }
        if (del > 0) {
            fn_1_1371C(cam);
        }
    }
    return cam;
}

void fn_1_16688(M748_CAMMOTION *cam, u16 camBit)
{
    fn_1_203C0(&cam->model, Hu3DModelCameraCreate(cam->motion, camBit));
    Hu3DCameraMotionStart(cam->model.id, camBit);
    fn_1_2079C(&cam->model, 0);
    fn_1_21564(&cam->model, 1.0f, 1);
}

void fn_1_16714(M748_CAMMOTION *cam, u16 camBit)
{
    if (fn_1_167C4(cam)) {
        Hu3DCameraMotionOn(cam->model.id, camBit);
    }
}

void fn_1_16770(M748_CAMMOTION *cam)
{
    if (fn_1_167C4(cam)) {
        Hu3DCameraMotionOff(cam->model.id);
    }
}

u8 fn_1_167C4(M748_CAMMOTION *cam)
{
    return cam->model.id != -1;
}

/* Playback position from 0 to 1. */
float fn_1_167F8(M748_CAMMOTION *cam)
{
    float max;
    if (cam->model.id == -1) {
        return 0.0f;
    }
    max = fn_1_214C8(&cam->model);
    return fn_1_213DC(&cam->model) / max;
}

/* Frees the camera model once the motion has ended. */
void fn_1_16870(M748_CAMMOTION *cam)
{
    if (cam->model.id != -1 && fn_1_2170C(&cam->model)) {
        fn_1_203C0(&cam->model, -1);
    }
}

#ifdef __MWERKS__
asm void fn_1_168D0(M748_LISTENER *listener)
{
    nofralloc
    subi r3, r3, 4
    b fn_1_16870
}
#else
void fn_1_168D0(M748_LISTENER *listener)
{
    fn_1_16870((M748_CAMMOTION *)((u8 *)listener - 4));
}
#endif

#ifdef __MWERKS__
asm M748_CAMMOTION *fn_1_168D8(M748_LISTENER *listener, s16 del)
{
    nofralloc
    subi r3, r3, 4
    b fn_1_165F8
}
#else
M748_CAMMOTION *fn_1_168D8(M748_LISTENER *listener, s16 del)
{
    return fn_1_165F8((M748_CAMMOTION *)((u8 *)listener - 4), del);
}
#endif

M748_MODEL *fn_1_168E0(M748_MODEL *model, s16 del)
{
    if (model) {
        fn_1_203C0(model, -1);
        if (del > 0) {
            fn_1_1371C(model);
        }
    }
    return model;
}








static inline s16 M748_CharMotAdd(M748_CHARMODEL *chr, u32 dataNum)
{
    s16 motId = CharMotionCreate(chr->charNo, dataNum);
    M748_CHARMOT entry;
    entry.dataNum = dataNum;
    entry.motId = motId;
    fn_1_12EE0(&chr->motions, (M748_CHARMOT *)chr->motions.data + chr->motions.size, 1, &entry);
    CharMotionDataClose(chr->charNo);
    return motId;
}















/* Motion id for a data number, loading it the first time it is asked for. */





/* ---- debug.cpp ---- */

void fn_1_16938(void) { }

void fn_1_1693C(void) { }

M748_DEBUGCAM *fn_1_16940(M748_DEBUGCAM *dbg)
{
    dbg->flag7 = 0;
    dbg->flag6 = 0;
    dbg->flag5 = 1;
    fn_1_140C4(&dbg->cam);
    return dbg;
}

void fn_1_169A4(M748_DEBUGCAM *dbg, s32 a, s32 b) { }

M748_CAMERA *fn_1_169A8(M748_CAMERA *dst, M748_CAMERA *src)
{
    *dst = *src;
    return dst;
}

/* ---- event.cpp: CEventBroadcaster and its std::map / std::set / priority_queue code ---- */

M748_BROADCASTER *lbl_1_bss_478;
void *lbl_1_bss_47C;

/* CEventReceiver vtables: slot 3 is OnEvent, pure in the base. */
void *lbl_1_data_418[4] = { NULL, NULL, fn_1_177DC, NULL };
void *lbl_1_data_428[4] = { NULL, NULL, fn_1_1AD98, NULL };


#define M748_SET_END(set) ((M748_TREENODE *)&(set)->root)
#define M748_SET_PARENT(node, parent) ((node)->parentColor = (u32)(parent) | ((node)->parentColor & 1))

static inline M748_TREENODE *M748_TreeMin(M748_TREENODE *node)
{
    while (node->left) {
        node = node->left;
    }
    return node;
}

/* In-order successor; the header (end) follows the last node. */
static inline M748_TREENODE *M748_TreeNext(M748_TREENODE *node)
{
    M748_TREENODE *parent;
    if (node->right) {
        return M748_TreeMin(node->right);
    }
    while (node != (parent = M748_TREE_PARENT(node))->left) {
        node = parent;
    }
    return parent;
}

/* Links a new node under parent and rebalances. */
static inline void M748_TreeLink(u32 *size, M748_TREENODE **rootp, M748_TREENODE **leftmostp, M748_TREENODE *parent, u8 left,
    u8 leftmost, M748_TREENODE *node)
{
    node->right = NULL;
    node->left = NULL;
    M748_SET_PARENT(node, parent);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    (*size)++;
    fn_1_12C9C(node, *rootp);
    if (leftmost) {
        *leftmostp = node;
    }
}

static inline void M748_BroadcasterInit(M748_BROADCASTER *bc)
{
    u8 comp;
    u8 alloc;
    u8 qcomp;
    M748_VECTOR empty;
    fn_1_18B24(&bc->channels, &comp, &alloc);
    empty.cap = 0;
    empty.size = 0;
    empty.data = NULL;
    fn_1_1BA94(&bc->queue, &qcomp, &empty);
    fn_1_1B010(&empty, 0);
    lbl_1_bss_478 = bc;
    bc->frame = 0;
    bc->time = 0.0f;
}

M748_BROADCASTER *fn_1_16A08(M748_BROADCASTER *bc)
{
    M748_BroadcasterInit(bc);
    return bc;
}

M748_EVQUEUE *fn_1_16AC0(M748_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue && queue) {
            fn_1_1B010(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_1371C(queue);
        }
    }
    return queue;
}

M748_EVQUEUE *fn_1_16B28(M748_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue) {
            fn_1_1B010(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_1371C(queue);
        }
    }
    return queue;
}

M748_VECTOR *fn_1_16B88(M748_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1B010(vec, 0);
        if (del > 0) {
            fn_1_1371C(vec);
        }
    }
    return vec;
}

M748_TREE *fn_1_16BE0(M748_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_181F0(map, (M748_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_1371C(map);
        }
    }
    return map;
}

static inline void M748_BroadcasterKill(M748_BROADCASTER *bc)
{
    lbl_1_bss_478 = NULL;
    if (&bc->queue && &bc->queue && &bc->queue) {
        fn_1_1B010(&bc->queue.events, 0);
    }
    if (bc && bc && bc->channels.root) {
        fn_1_181F0(&bc->channels, (M748_CHNODE *)bc->channels.root);
    }
}

M748_BROADCASTER *fn_1_16C64(M748_BROADCASTER *bc, s16 del)
{
    if (bc) {
        M748_BroadcasterKill(bc);
        if (del > 0) {
            fn_1_1371C(bc);
        }
    }
    return bc;
}

/* Subscribes value to channel ch, adding the channel the first time. */
void fn_1_16D30(M748_TREE *map, s32 ch, void *value)
{
    M748_INSRESULT result;
    M748_CHNODE *it;
    fn_1_1802C(&it, map, &ch);
    if (it == (M748_CHNODE *)M748_TREE_END(map)) {
        M748_SET set;
        M748_CHPAIR pair;
        M748_CHPAIR copy;
        M748_INSRESULT ins;
        u8 comp;
        u8 alloc;
        fn_1_19204(&set, &comp, &alloc);
        fn_1_1AC60(&pair, ch, &set);
        copy.ch = pair.ch;
        fn_1_19100(&copy.set, &pair.set);
        fn_1_189D0(&ins, map, &copy);
        it = ins.node;
        if (copy.set.root) {
            fn_1_18B64(&copy.set, copy.set.root);
        }
        if (pair.set.root) {
            fn_1_18B64(&pair.set, pair.set.root);
        }
        if (set.root) {
            fn_1_18B64(&set, set.root);
        }
    }
    fn_1_18FC4(&result, &it->set, &value);
}

M748_CHPAIR *fn_1_16EDC(M748_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_18B64(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_1371C(pair);
        }
    }
    return pair;
}

M748_CHPAIR *fn_1_16F70(M748_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_18B64(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_1371C(pair);
        }
    }
    return pair;
}

/* Unsubscribes value from every channel. */
void fn_1_17004(M748_TREE *map, void *value)
{
    M748_TREENODE *it = map->leftmost;
    M748_TREENODE *end = M748_TREE_END(map);
    while (it != end) {
        fn_1_17F90(&((M748_CHNODE *)it)->set, &value);
        fn_1_18138(&it);
    }
}

void *fn_1_17094(void *owner)
{
    M748_BROADCASTER *bc;
    lbl_1_bss_47C = owner;
    bc = fn_1_1361C(sizeof(M748_BROADCASTER));
    if (bc) {
        M748_BroadcasterInit(bc);
    }
    return owner;
}

void *fn_1_17168(void *owner, s16 del)
{
    if (owner) {
        M748_BROADCASTER *bc = lbl_1_bss_478;
        if (bc) {
            M748_BroadcasterKill(bc);
            fn_1_1371C(bc);
        }
        if (owner) {
            lbl_1_bss_47C = NULL;
        }
        if (del > 0) {
            fn_1_1371C(owner);
        }
    }
    return owner;
}

/* Advances the clock one frame and delivers the queued messages that are due. */
void fn_1_1726C(void)
{
    M748_BROADCASTER *bc = lbl_1_bss_478;
    float time;
    if (bc) {
        bc->frame++;
        time = fn_1_1ADF0(bc->frame);
        bc->time = time;
        while (bc->queue.events.size) {
            M748_EVENT *event = bc->queue.events.data;
            if (event->time > time) {
                break;
            }
            fn_1_1733C(bc, (M748_EVMSG *)event);
            fn_1_1B97C(&bc->queue);
        }
    }
}

static inline void M748_Dispatch(M748_BROADCASTER *bc, M748_EVMSG *msg)
{
    M748_CHNODE *it;
    fn_1_1802C(&it, &bc->channels, &msg->ch);
    if (it != (M748_CHNODE *)M748_TREE_END(&bc->channels) && it->set.size) {
        M748_EVFUNC func;
        M748_TREENODE *node;
        M748_TREENODE *end = M748_SET_END(&it->set);
        func.func = fn_1_17504;
        func.msg = msg;
        for (node = it->set.leftmost; node != end; fn_1_18138(&node)) {
            func.func((M748_EVRECV *)node->key, func.msg);
        }
    }
    else {
        printf("CEventBroadcaster::WARNING\nlistener not found in ch.%d\n", msg->ch);
    }
}

void fn_1_1733C(M748_BROADCASTER *bc, M748_EVMSG *msg)
{
    M748_Dispatch(bc, msg);
}

u8 fn_1_17504(M748_EVRECV *recv, M748_EVMSG *msg)
{
    ((void (*)(M748_EVRECV *, M748_EVMSG *))recv->vtbl[3])(recv, msg);
    return 0;
}

static inline void M748_Send(M748_EVMSG *msg, float delay)
{
    M748_BROADCASTER *bc = lbl_1_bss_478;
    if (bc) {
        if (delay > 0.0f) {
            M748_EVENT event;
            float time = bc->time + delay;
            event.ch = msg->ch;
            event.p1 = msg->p1;
            event.p2 = msg->p2;
            event.time = time;
            fn_1_1BA00(&bc->queue, &event);
        }
        else {
            M748_Dispatch(bc, msg);
        }
    }
}

void fn_1_17544(M748_EVMSG *msg, float delay)
{
    M748_Send(msg, delay);
}

/* CEventReceiver ctor and dtor. */
M748_EVRECV *fn_1_177C0(M748_EVRECV *recv)
{
    recv->vtbl = lbl_1_data_428;
    recv->vtbl = lbl_1_data_418;
    return recv;
}

M748_EVRECV *fn_1_177DC(M748_EVRECV *recv, s16 del)
{
    if (recv) {
        M748_BROADCASTER *bc;
        recv->vtbl = lbl_1_data_418;
        bc = lbl_1_bss_478;
        if (bc) {
            fn_1_17004(&bc->channels, recv);
        }
        if (recv) {
            recv->vtbl = lbl_1_data_428;
        }
        if (del > 0) {
            fn_1_1371C(recv);
        }
    }
    return recv;
}

void fn_1_178C8(M748_EVRECV *recv, s32 ch)
{
    fn_1_16D30(&lbl_1_bss_478->channels, ch, recv);
}

void fn_1_1791C(s32 ch, s32 p1, s32 p2, float delay)
{
    M748_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = p2;
    M748_Send(&msg, delay);
}

void fn_1_17BE0(s32 ch, s32 p1, float delay)
{
    M748_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = 0;
    M748_Send(&msg, delay);
}

M748_TREE *fn_1_17E98(M748_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_181F0(map, (M748_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_1371C(map);
        }
    }
    return map;
}

M748_SET *fn_1_17F14(M748_SET *set, s16 del)
{
    if (set) {
        if (set->root) {
            fn_1_18B64(set, set->root);
        }
        if (del > 0) {
            fn_1_1371C(set);
        }
    }
    return set;
}

/* set::erase(value): 1 if it was there. */
u8 fn_1_17F90(M748_SET *set, void **value)
{
    M748_TREENODE *it;
    fn_1_19244(&it, set, value);
    if (it == M748_SET_END(set)) {
        return 0;
    }
    fn_1_19D44(set, &it);
    return 1;
}

/* map::find (signed keys). */
void fn_1_1802C(M748_CHNODE **result, M748_TREE *map, s32 *ch)
{
    M748_CHNODE *node = (M748_CHNODE *)map->root;
    M748_CHNODE *lower = (M748_CHNODE *)M748_TREE_END(map);
    while (node) {
        if (!(node->ch < *ch)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == (M748_CHNODE *)M748_TREE_END(map) || *ch < lower->ch) {
        *result = (M748_CHNODE *)M748_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* iterator++ */
void fn_1_18138(M748_TREENODE **it)
{
    *it = M748_TreeNext(*it);
}

/* Destroys a channel subtree with its listener sets. */
void fn_1_181F0(M748_TREE *map, M748_CHNODE *node)
{
    if (node->left) {
        fn_1_181F0(map, node->left);
    }
    if (node->right) {
        fn_1_181F0(map, node->right);
    }
    fn_1_16EDC((M748_CHPAIR *)&node->ch, -1);
    fn_1_1371C(node);
}

void *fn_1_189B8(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_189C0(void *tree)
{
    return tree;
}

void *fn_1_189C4(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_189CC(void *tree)
{
    return tree;
}

/* map::insert(pair) */
void fn_1_189D0(M748_INSRESULT *result, M748_TREE *map, void *pair)
{
    M748_CHPAIR *value = pair;
    M748_CHNODE *found = NULL;
    M748_CHNODE *parent = (M748_CHNODE *)M748_TREE_END(map);
    M748_CHNODE *node = (M748_CHNODE *)map->root;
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
        result->node = fn_1_1932C(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void *fn_1_18B24(M748_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M748_TREE_END(map);
    return map;
}

void fn_1_18B64(M748_SET *set, M748_TREENODE *node)
{
    if (node->left) {
        fn_1_18B64(set, node->left);
    }
    if (node->right) {
        fn_1_18B64(set, node->right);
    }
    fn_1_1371C(node);
}

/* set::insert(value) */
void fn_1_18FC4(M748_INSRESULT *result, M748_SET *set, void **value)
{
    M748_TREENODE *found = NULL;
    M748_TREENODE *parent = M748_SET_END(set);
    M748_TREENODE *node = set->root;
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
        result->node = fn_1_1946C(set, parent, left, leftmost, value);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

/* set copy constructor */
M748_SET *fn_1_19100(M748_SET *dst, M748_SET *src)
{
    dst->size = src->size;
    dst->root = src->root;
    dst->leftmost = src->leftmost;
    if (src->root) {
        dst->root = fn_1_195B8(dst, src->root);
        M748_SET_PARENT(dst->root, M748_SET_END(dst));
        dst->leftmost = M748_TreeMin(dst->root);
    }
    else {
        dst->leftmost = M748_SET_END(dst);
    }
    return dst;
}

void *fn_1_19204(M748_SET *set, u8 *comp, u8 *alloc)
{
    set->size = 0;
    set->root = NULL;
    set->leftmost = M748_SET_END(set);
    return set;
}

/* set::find */
void fn_1_19244(M748_TREENODE **result, M748_SET *set, void **value)
{
    M748_TREENODE *node = set->root;
    M748_TREENODE *lower = M748_SET_END(set);
    while (node) {
        if (!(node->key < (u32)*value)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M748_SET_END(set) || (u32)*value < lower->key) {
        *result = M748_SET_END(set);
    }
    else {
        *result = lower;
    }
}


M748_CHNODE *fn_1_1932C(M748_TREE *map, M748_CHNODE *parent, u8 left, u8 leftmost, void *pair)
{
    M748_CHNODE *node;
    if (map->size > (u32)-2) {
        fprintf(M748_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1361C(sizeof(M748_CHNODE));
    if (node == NULL) {
        fprintf(M748_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    fn_1_1AE9C(&map->root, (M748_CHPAIR *)&node->ch, pair);
    M748_TreeLink(&map->size, &map->root, &map->leftmost, (M748_TREENODE *)parent, left, leftmost, (M748_TREENODE *)node);
    return node;
}

M748_TREENODE *fn_1_1946C(M748_SET *set, M748_TREENODE *parent, u8 left, u8 leftmost, void **value)
{
    M748_TREENODE *node;
    if (set->size > (u32)-2) {
        fprintf(M748_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1361C(0x10);
    if (node == NULL) {
        fprintf(M748_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = (u32)*value;
    }
    M748_TreeLink(&set->size, &set->root, &set->leftmost, parent, left, leftmost, node);
    return node;
}

/* Copies a listener subtree. */
M748_TREENODE *fn_1_195B8(M748_SET *set, M748_TREENODE *src)
{
    M748_TREENODE *node = fn_1_1361C(0x10);
    if (node == NULL) {
        fprintf(M748_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    node->right = NULL;
    node->left = NULL;
    node->key = src->key;
    node->parentColor = (node->parentColor & ~1) | (src->parentColor & 1);
    if (src->left) {
        node->left = fn_1_195B8(set, src->left);
        M748_SET_PARENT(node->left, node);
    }
    if (src->right) {
        node->right = fn_1_195B8(set, src->right);
        M748_SET_PARENT(node->right, node);
    }
    return node;
}

void fn_1_19CA8(u32 *parentColor, u8 red)
{
    if (red) {
        *parentColor |= 1;
    }
    else {
        *parentColor &= ~1;
    }
}

void fn_1_19CD4(M748_TREENODE *node, u8 red)
{
    if (red) {
        node->parentColor |= 1;
    }
    else {
        node->parentColor &= ~1;
    }
}

u8 fn_1_19D00(M748_TREENODE *node)
{
    return (node->parentColor & 1) != 0;
}

void fn_1_19D30(u32 *parentColor, M748_TREENODE *parent)
{
    *parentColor = (u32)parent | (*parentColor & 1);
}

/* set::erase(iterator) */
void fn_1_19D44(M748_SET *set, M748_TREENODE **it)
{
    M748_TREENODE *node = *it;
    if (*it == set->leftmost) {
        *it = M748_TreeNext(*it);
        set->leftmost = *it;
    }
    fn_1_19E80(node, set->root);
    fn_1_1371C(node);
    set->size--;
}

/* Unlinks z from the tree whose root is given and restores the red-black rules. */
void fn_1_19E80(M748_TREENODE *z, M748_TREENODE *root)
{
    M748_TREENODE *y = z;
    M748_TREENODE *x;
    M748_TREENODE *xParent;
    M748_TREENODE *w;
    M748_TREENODE *zParent;
    u32 color;

    if (y->left == NULL) {
        x = y->right;
    }
    else if (y->right == NULL) {
        x = y->left;
    }
    else {
        y = M748_TreeMin(y->right);
        x = y->right;
    }
    zParent = M748_TREE_PARENT(z);
    if (y != z) {
        M748_SET_PARENT(z->left, y);
        y->left = z->left;
        if (y != z->right) {
            xParent = M748_TREE_PARENT(y);
            if (x) {
                M748_SET_PARENT(x, xParent);
            }
            xParent->left = x;
            y->right = z->right;
            M748_SET_PARENT(z->right, y);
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
            M748_SET_PARENT(x, xParent);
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
    if (M748_TREE_RED(z)) {
        return;
    }
    while (x != root && (x == NULL || !M748_TREE_RED(x))) {
        if (x == xParent->left) {
            w = xParent->right;
            if (M748_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_131A4(xParent, &root);
                w = xParent->right;
            }
            if ((w->left == NULL || !M748_TREE_RED(w->left)) && (w->right == NULL || !M748_TREE_RED(w->right))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M748_TREE_PARENT(xParent);
            }
            else {
                if (w->right == NULL || !M748_TREE_RED(w->right)) {
                    if (w->left) {
                        w->left->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_130DC(w, &root);
                    w = xParent->right;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->right) {
                    w->right->parentColor &= ~1;
                }
                fn_1_131A4(xParent, &root);
                break;
            }
        }
        else {
            w = xParent->left;
            if (M748_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_130DC(xParent, &root);
                w = xParent->left;
            }
            if ((w->right == NULL || !M748_TREE_RED(w->right)) && (w->left == NULL || !M748_TREE_RED(w->left))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M748_TREE_PARENT(xParent);
            }
            else {
                if (w->left == NULL || !M748_TREE_RED(w->left)) {
                    if (w->right) {
                        w->right->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_131A4(w, &root);
                    w = xParent->left;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->left) {
                    w->left->parentColor &= ~1;
                }
                fn_1_130DC(xParent, &root);
                break;
            }
        }
    }
    if (x) {
        x->parentColor &= ~1;
    }
}

void *fn_1_1AC60(void *pair, s32 ch, M748_SET *set)
{
    M748_CHPAIR *p = pair;
    p->ch = ch;
    fn_1_19100(&p->set, set);
    return p;
}

M748_SET *fn_1_1ACB8(M748_SET *set, s16 del)
{
    if (set) {
        if (set && set->root) {
            fn_1_18B64(set, set->root);
        }
        if (del > 0) {
            fn_1_1371C(set);
        }
    }
    return set;
}

void *fn_1_1AD3C(void *owner, s16 del)
{
    if (owner) {
        lbl_1_bss_47C = NULL;
        if (del > 0) {
            fn_1_1371C(owner);
        }
    }
    return owner;
}

M748_EVRECV *fn_1_1AD98(M748_EVRECV *recv, s16 del)
{
    if (recv) {
        recv->vtbl = lbl_1_data_428;
        if (del > 0) {
            fn_1_1371C(recv);
        }
    }
    return recv;
}

/* Frames to seconds. */
float fn_1_1ADF0(float frames)
{
    return 0.016666666666666666 * frames;
}

void fn_1_1AE08(void *alloc) { }
void fn_1_1AE0C(void *alloc) { }
void fn_1_1AE10(void *alloc) { }
void fn_1_1AE14(void *alloc) { }
void fn_1_1AE18(void *alloc) { }

void fn_1_1AE1C(void *alloc, void *ptr)
{
    fn_1_1371C(ptr);
}

void fn_1_1AE44(void *alloc) { }

void fn_1_1AE48(void *alloc, void *ptr)
{
    fn_1_1371C(ptr);
}

void fn_1_1AE70(void *alloc, void *pair)
{
    fn_1_16EDC(pair, -1);
}


void fn_1_1AE9C(void *alloc, M748_CHPAIR *dst, M748_CHPAIR *src)
{
    if (dst) {
        fn_1_1AEF0(dst, src);
    }
}


void *fn_1_1AEF0(M748_CHPAIR *dst, M748_CHPAIR *src)
{
    dst->ch = src->ch;
    fn_1_1AF3C(&dst->set, &src->set);
    return dst;
}

M748_SET *fn_1_1AF3C(M748_SET *dst, M748_SET *src)
{
    fn_1_19100(dst, src);
    return dst;
}

void fn_1_1AF78(void *alloc, u32 *ptr, u32 *value)
{
    if (ptr) {
        *ptr = *value;
    }
}

void *fn_1_1AFAC(void *alloc, u32 num)
{
    void *ptr = fn_1_1361C(num * 16);
    if (ptr == NULL) {
        fprintf(M748_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    return ptr;
}


void *fn_1_1B010(M748_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1B09C(vec);
        if (vec->data) {
            fn_1_1371C(vec->data);
        }
        if (del > 0) {
            fn_1_1371C(vec);
        }
    }
    return vec;
}

void fn_1_1B09C(M748_VECTOR *vec)
{
    vec->size = 0;
}

/* vector::assign(first, last) into an empty vector */
void fn_1_1B0F8(M748_VECTOR *vec, M748_EVENT *first, M748_EVENT *last, u8 *alloc)
{
    u32 num = last - first;
    if (num) {
        M748_EVENT *data;
        u32 i;
        if (num > 0x0FFFFFFF) {
            fprintf(M748_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_1361C(num * sizeof(M748_EVENT));
        if (data == NULL) {
            fprintf(M748_STDERR, "Memory allocation failure");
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

void fn_1_1B278(M748_VECTOR *vec, M748_EVENT *pos, s32 num, M748_EVENT *value)
{
    M748_VectorInsert(vec, pos, num, value, sizeof(M748_EVENT), 0x0FFFFFFF);
}

/* priority_queue::pop */
void fn_1_1B97C(M748_EVQUEUE *queue)
{
    u8 comp = queue->comp;
    M748_EVENT *data = queue->events.data;
    fn_1_1BCA0(data, data + queue->events.size, &comp);
    queue->events.size--;
}

/* priority_queue::push */
void fn_1_1BA00(M748_EVQUEUE *queue, M748_EVENT *event)
{
    u8 comp;
    M748_EVENT *data;
    fn_1_1B278(&queue->events, (M748_EVENT *)queue->events.data + queue->events.size, 1, event);
    comp = queue->comp;
    data = queue->events.data;
    fn_1_1BB78(data, data + queue->events.size, &comp);
}

M748_EVQUEUE *fn_1_1BA94(M748_EVQUEUE *queue, u8 *comp, M748_VECTOR *src)
{
    u8 alloc;
    u8 heapComp;
    M748_EVENT *data;
    queue->events.cap = 0;
    queue->events.size = 0;
    queue->events.data = NULL;
    data = src->data;
    fn_1_1B0F8(&queue->events, data, data + src->size, &alloc);
    queue->comp = *comp;
    heapComp = queue->comp;
    data = queue->events.data;
    fn_1_1BDC4(data, data + queue->events.size, &heapComp);
    return queue;
}

/* push_heap: the earliest time on top. */
void fn_1_1BB78(M748_EVENT *first, M748_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 hole;
    s32 parent;
    M748_EVENT value;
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
void fn_1_1BCA0(M748_EVENT *first, M748_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    M748_EVENT value;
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
        fn_1_1BF4C(first, num, 0, &value, comp);
    }
}

/* make_heap */
void fn_1_1BDC4(M748_EVENT *first, M748_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 parent;
    if (num < 2) {
        return;
    }
    for (parent = (num - 2) / 2;; parent--) {
        s32 child = 2 * parent + 2;
        M748_EVENT value;
        if (child == num || first[child].time > first[child - 1].time) {
            child--;
        }
        if (first[parent].time > first[child].time) {
            value = first[parent];
            first[parent] = first[child];
            fn_1_1BF4C(first, num, child, &value, comp);
        }
        if (parent == 0) {
            break;
        }
    }
}

/* Sifts value down from hole. */
void fn_1_1BF4C(M748_EVENT *first, s32 len, s32 hole, M748_EVENT *value, u8 *comp)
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

M748_GOBJMAN *lbl_1_bss_40;


void *lbl_1_data_4A8[4] = { NULL, NULL, fn_1_1C158, NULL };

void *fn_1_1C038(void *a, void *b)
{
    return b;
}

void fn_1_1C040(char *msg)
{
    fprintf(M748_STDERR, msg);
    fn_800F6464();
}

/* CEventListener: a list node in the game object manager under its event id. */
M748_LISTENER *fn_1_1C07C(M748_LISTENER *obj, s32 eventId)
{
    fn_1_1E610(&obj->node);
    obj->vtbl = lbl_1_data_4A8;
    obj->eventId = eventId;
    fn_1_1C500(lbl_1_bss_40, obj);
    return obj;
}

M748_LISTENER *fn_1_1C100(M748_LISTENER *obj, s16 del)
{
    if (obj) {
        fn_1_1E61C(&obj->node, 0);
        if (del > 0) {
            fn_1_1371C(obj);
        }
    }
    return obj;
}

M748_LISTENER *fn_1_1C158(M748_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_4A8;
        if (obj) {
            fn_1_1E61C(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_1371C(obj);
        }
    }
    return obj;
}

M748_GOBJMAN *fn_1_1C1C4(M748_GOBJMAN *man)
{
    u8 comp[6];
    lbl_1_bss_40 = man;
    fn_1_1D9B8(&man->lists, &comp[4], &comp[5]);
    fn_1_1DFB8(&man->pre, &comp[2], &comp[3]);
    fn_1_1DFB8(&man->post, &comp[0], &comp[1]);
    return man;
}

M748_TREE *fn_1_1C250(M748_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1D9F8(map, map->root);
        }
        if (del > 0) {
            fn_1_1371C(map);
        }
    }
    return map;
}

/* Deletes every object still registered, then the lists and the hooks. */
M748_GOBJMAN *fn_1_1C2D4(M748_GOBJMAN *man, s16 del)
{
    if (man) {
        M748_TREENODE *it = man->lists.leftmost;
        M748_TREENODE *end = M748_TREE_END(&man->lists);
        while (it != end) {
            M748_LINKNODE *head = it->value;
            M748_LINKNODE *head2;
            while (!(head->next == head && head->next == head->prev)) {
                M748_LISTENER *obj = (M748_LISTENER *)head->prev;
                if (obj) {
                    ((void *(*)(M748_LISTENER *, s16))obj->vtbl[2])(obj, 1);
                }
            }
            head2 = it->value;
            if (head2) {
                fn_1_1E61C(head2, 0);
                fn_1_1371C(head2);
            }
            fn_1_18138(&it);
        }
        if (&man->post && &man->post && man->post.root) {
            fn_1_1D9F8(&man->post, man->post.root);
        }
        if (&man->pre && &man->pre && man->pre.root) {
            fn_1_1D9F8(&man->pre, man->pre.root);
        }
        if (man && man && man->lists.root) {
            fn_1_1D3F8(&man->lists, man->lists.root);
        }
        if (man) {
            lbl_1_bss_40 = NULL;
        }
        if (del > 0) {
            fn_1_1371C(man);
        }
    }
    return man;
}

/* Adds obj to the list of its event id, making the list the first time. */
void fn_1_1C500(M748_GOBJMAN *man, M748_LISTENER *obj)
{
    M748_TREENODE *it;
    s32 id = obj->eventId;
    fn_1_1CF74(&it, &man->lists, &id);
    if (it == M748_TREE_END(&man->lists)) {
        M748_LINKNODE *head = fn_1_1361C(sizeof(M748_LINKNODE));
        M748_TREEPAIR pair;
        M748_INSRESULT result;
        if (head) {
            fn_1_1E610(head);
        }
        pair.key = obj->eventId;
        pair.value = head;
        fn_1_1D864(&result, &man->lists, &pair);
        it = result.node;
    }
    fn_1_1E6D4(&obj->node, it->value);
}

void fn_1_1C5E8(M748_LINKNODE *node)
{
    M748_LISTENER *obj = (M748_LISTENER *)node;
    ((void (*)(M748_LISTENER *))obj->vtbl[3])(obj);
}

/* Runs one event id: its pre hook, every object's update, its post hook. */
void fn_1_1C61C(M748_GOBJMAN *man, M748_TREEPAIR *pair)
{
    s32 id = pair->key;
    M748_TREENODE *it;
    if (fn_1_1CBD4(id)) {
        fn_1_1D2EC(&it, &man->pre, &id);
        if (it != M748_TREE_END(&man->pre)) {
            ((void (*)(void))fn_1_1D080(&man->pre, &id)->value)();
        }
        fn_1_1E460(pair->value, fn_1_1C5E8);
        fn_1_1D2EC(&it, &man->post, &id);
        if (it != M748_TREE_END(&man->post)) {
            ((void (*)(void))fn_1_1D080(&man->post, &id)->value)();
        }
    }
}

/* Runs every event id in order. */
void fn_1_1C788(void)
{
    M748_GOBJMAN *man = lbl_1_bss_40;
    M748_TREENODE *it = man->lists.leftmost;
    M748_TREENODE *end = M748_TREE_END(&man->lists);
    while (it != end) {
        fn_1_1C61C(man, (M748_TREEPAIR *)&it->key);
        fn_1_18138(&it);
    }
}

static inline void M748_HookSet(M748_TREE *map, s32 id, void (*func)(void))
{
    if (func == NULL) {
        fn_1_1D1A8(map, &id);
    }
    else {
        M748_TREENODE *it;
        fn_1_1D2EC(&it, map, &id);
        if (it == M748_TREE_END(map)) {
            M748_TREEPAIR pair;
            M748_INSRESULT result;
            pair.key = id;
            pair.value = func;
            fn_1_1DE64(&result, map, &pair);
        }
        else {
            fn_1_1D080(map, &id)->value = func;
        }
    }
}

void fn_1_1C938(s32 id, void (*func)(void))
{
    M748_HookSet(&lbl_1_bss_40->pre, id, func);
}

void fn_1_1CA40(s32 id, void (*func)(void))
{
    M748_HookSet(&lbl_1_bss_40->post, id, func);
}

static inline M748_LINKNODE *M748_ListGet(s32 id)
{
    M748_GOBJMAN *man = lbl_1_bss_40;
    M748_TREENODE *it;
    fn_1_1CF74(&it, &man->lists, &id);
    if (it == M748_TREE_END(&man->lists)) {
        return NULL;
    }
    return it->value;
}

M748_LINKNODE *fn_1_1CB48(s32 id)
{
    return M748_ListGet(id);
}

/* Number of objects with the event id. */
s32 fn_1_1CBD4(s32 id)
{
    M748_LINKNODE *head = M748_ListGet(id);
    M748_LINKNODE *node;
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
void fn_1_1CCC8(s32 id, M748_VECTOR *out)
{
    M748_LINKNODE *head;
    M748_LINKNODE *node;
    out->size = 0;
    head = M748_ListGet(id);
    if (head) {
        for (node = head->next; node != head; node = node->next) {
            fn_1_1575C(out, (u32 *)out->data + out->size, 1, (u32 *)&node);
        }
    }
}

M748_TREE *fn_1_1CDF8(M748_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1D9F8(map, map->root);
        }
        if (del > 0) {
            fn_1_1371C(map);
        }
    }
    return map;
}

M748_TREE *fn_1_1CE74(M748_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1D3F8(map, map->root);
        }
        if (del > 0) {
            fn_1_1371C(map);
        }
    }
    return map;
}

M748_TREE *fn_1_1CEF8(M748_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1D3F8(map, map->root);
        }
        if (del > 0) {
            fn_1_1371C(map);
        }
    }
    return map;
}

/* map<s32, ...>::find */
static inline void M748_MapFindS32(M748_TREENODE **result, M748_TREE *map, s32 *key)
{
    M748_TREENODE *node = map->root;
    M748_TREENODE *lower = M748_TREE_END(map);
    while (node) {
        if (!((s32)node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M748_TREE_END(map) || *key < (s32)lower->key) {
        *result = M748_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* map<s32, ...>::insert: the parent for a new key, or the node holding it. */
static inline M748_TREENODE *M748_MapInsertPosS32(M748_TREE *map, s32 key, M748_TREENODE **parentp, u8 *leftp, u8 *leftmostp)
{
    M748_TREENODE *found = NULL;
    M748_TREENODE *parent = M748_TREE_END(map);
    M748_TREENODE *node = map->root;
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

void fn_1_1CF74(M748_TREENODE **result, M748_TREE *map, s32 *key)
{
    M748_MapFindS32(result, map, key);
}

/* operator[] */
M748_TREEPAIR *fn_1_1D080(M748_TREE *map, s32 *key)
{
    M748_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M748_TREENODE *found = M748_MapInsertPosS32(map, *key, &parent, &left, &leftmost);
    if (found == NULL) {
        M748_TREEPAIR pair;
        pair.key = *key;
        pair.value = NULL;
        return (M748_TREEPAIR *)&fn_1_1E160(map, parent, left, leftmost, &pair)->key;
    }
    return (M748_TREEPAIR *)&found->key;
}

/* erase(key) */
u8 fn_1_1D1A8(M748_TREE *map, s32 *key)
{
    M748_TREENODE *it;
    M748_MapFindS32(&it, map, key);
    if (it == M748_TREE_END(map)) {
        return 0;
    }
    fn_1_1E2C8(map, &it);
    return 1;
}

void fn_1_1D2EC(M748_TREENODE **result, M748_TREE *map, s32 *key)
{
    M748_MapFindS32(result, map, key);
}


void fn_1_1D3F8(M748_TREE *map, M748_TREENODE *node)
{
    if (node->left) {
        fn_1_1D3F8(map, node->left);
    }
    if (node->right) {
        fn_1_1D3F8(map, node->right);
    }
    fn_1_1371C(node);
}

void *fn_1_1D858(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1D860(void *tree)
{
    return tree;
}

void fn_1_1D864(M748_INSRESULT *result, M748_TREE *map, M748_TREEPAIR *pair)
{
    M748_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M748_TREENODE *found = M748_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1DFF8(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1D9B8(M748_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M748_TREE_END(map);
}

void fn_1_1D9F8(M748_TREE *map, M748_TREENODE *node)
{
    if (node->left) {
        fn_1_1D9F8(map, node->left);
    }
    if (node->right) {
        fn_1_1D9F8(map, node->right);
    }
    fn_1_1371C(node);
}

void *fn_1_1DE58(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1DE60(void *tree)
{
    return tree;
}

void fn_1_1DE64(M748_INSRESULT *result, M748_TREE *map, M748_TREEPAIR *pair)
{
    M748_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M748_TREENODE *found = M748_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1E160(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1DFB8(M748_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M748_TREE_END(map);
}

static inline M748_TREENODE *M748_MapNodeNew(M748_TREE *map, M748_TREENODE *parent, u8 left, u8 leftmost, M748_TREEPAIR *pair)
{
    M748_TREENODE *node;
    if (map->size > (u32)-2) {
        fprintf(M748_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1361C(sizeof(M748_TREENODE));
    if (node == NULL) {
        fprintf(M748_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M748_TreeLink(&map->size, &map->root, &map->leftmost, parent, left, leftmost, node);
    return node;
}

M748_TREENODE *fn_1_1DFF8(M748_TREE *map, M748_TREENODE *parent, u8 left, u8 leftmost, M748_TREEPAIR *pair)
{
    return M748_MapNodeNew(map, parent, left, leftmost, pair);
}

M748_TREENODE *fn_1_1E160(M748_TREE *map, M748_TREENODE *parent, u8 left, u8 leftmost, M748_TREEPAIR *pair)
{
    return M748_MapNodeNew(map, parent, left, leftmost, pair);
}

/* erase(iterator) */
void fn_1_1E2C8(M748_TREE *map, M748_TREENODE **it)
{
    M748_TREENODE *node = *it;
    if (*it == map->leftmost) {
        *it = M748_TreeNext(*it);
        map->leftmost = *it;
    }
    fn_1_19E80(node, map->root);
    fn_1_1371C(node);
    map->size--;
}

void *fn_1_1E404(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_40 = NULL;
        if (del > 0) {
            fn_1_1371C(obj);
        }
    }
    return obj;
}

/* Calls func on every node; each node is moved back to the list first, so func may unlink it. */
void fn_1_1E460(M748_LINKNODE *list, void (*func)(M748_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M748_LINKNODE tmp;
        fn_1_1E610(&tmp);
        fn_1_1E704(list, &tmp);
        while (!(tmp.next == &tmp && tmp.next == tmp.prev)) {
            M748_LINKNODE *node = tmp.next;
            fn_1_1E680(node);
            fn_1_1E6D4(node, list);
            func(node);
        }
        fn_1_1E61C(&tmp, 0);
    }
}

M748_LINKNODE *fn_1_1E550(M748_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1E61C(node, 0);
        if (del > 0) {
            fn_1_1371C(node);
        }
    }
    return node;
}

void fn_1_1E5A8(void *alloc) { }
void fn_1_1E5AC(void *alloc) { }
void fn_1_1E5B0(void *alloc) { }
void fn_1_1E5B4(void *alloc) { }

void fn_1_1E5B8(void *alloc, void *ptr)
{
    fn_1_1371C(ptr);
}

void fn_1_1E5E0(void *alloc) { }

void fn_1_1E5E4(void *alloc, void *ptr)
{
    fn_1_1371C(ptr);
}

void fn_1_1E60C(void *alloc) { }

/* A model drawn by a hook function: vtbl[3](self, mtx) draws it. */



void fn_1_1E610(M748_LINKNODE *node)
{
    node->next = node;
    node->prev = node;
}


M748_LINKNODE *fn_1_1E61C(M748_LINKNODE *node, s16 del)
{
    if (node) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        if (del > 0) {
            fn_1_1371C(node);
        }
    }
    return node;
}

void fn_1_1E680(M748_LINKNODE *node)
{
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = node;
    node->prev = node;
}

/* Links node right after head. */
void fn_1_1E6A4(M748_LINKNODE *node, M748_LINKNODE *head)
{
    node->prev = head;
    node->next = head->next;
    head->next->prev = node;
    head->next = node;
}

/* Links node right before head (the end of the list). */
void fn_1_1E6D4(M748_LINKNODE *node, M748_LINKNODE *head)
{
    node->next = head;
    node->prev = head->prev;
    head->prev->next = node;
    head->prev = node;
}

/* Moves every node of src to the end of dst. */
void fn_1_1E704(M748_LINKNODE *src, M748_LINKNODE *dst)
{
    if (!(src->next == src && src->next == src->prev)) {
        M748_LINKNODE *first = src->next;
        M748_LINKNODE *last = src->prev;
        src->next = src;
        src->prev = src;
        first->prev = dst->prev;
        last->next = dst;
        dst->prev->next = first;
        dst->prev = last;
    }
}


/* list::sort(comp) */
void fn_1_1E78C(M748_LINKNODE *list, u8 (*comp)(M748_LINKNODE *, M748_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M748_LINKNODE *node;
        M748_LINKNODE *prev;
        list->prev->next = NULL;
        node = fn_1_1E844(comp, list->next);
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
M748_LINKNODE *fn_1_1E844(u8 (*comp)(M748_LINKNODE *, M748_LINKNODE *), M748_LINKNODE *list)
{
    M748_LINKNODE *second;
    if (list == NULL) {
        return NULL;
    }
    if (list->next == NULL) {
        return list;
    }
    second = fn_1_1EEEC(&list);
    list = fn_1_1E844(comp, list);
    second = fn_1_1E844(comp, second);
    return fn_1_1EF40(comp, list, second);
}

/* Splits the chain in half and returns the second half. */
M748_LINKNODE *fn_1_1EEEC(M748_LINKNODE **list)
{
    M748_LINKNODE *fast = *list;
    M748_LINKNODE *second;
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

M748_LINKNODE *fn_1_1EF40(u8 (*comp)(M748_LINKNODE *, M748_LINKNODE *), M748_LINKNODE *a, M748_LINKNODE *b)
{
    M748_LINKNODE head;
    M748_LINKNODE *tail = &head;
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

M748_MGCORE *lbl_1_bss_44;
u8 lbl_1_bss_4A4;
u8 lbl_1_bss_4A5;
s32 lbl_1_bss_49C;

void *lbl_1_data_520[6] = { NULL, NULL, fn_1_1F38C, NULL, fn_1_1FE40, NULL };


#define M748_GW_MGNO (*(u16 *)((u8 *)&GwSystem + 0x40))

M748_DTORLINK lbl_1_bss_480;
M748_LINKNODE lbl_1_bss_48C;
s32 lbl_1_bss_494;

static inline M748_LISTENER *M748_ListFirst(void)
{
    M748_LINKNODE *node = lbl_1_bss_48C.prev;
    M748_LINKNODE *n = node;
    return (M748_LISTENER *)n;
}

/* Sends channel ch to every listener. */
void fn_1_1EFEC(s32 ch)
{
    M748_LISTENER *it = M748_ListFirst();
    M748_LINKNODE *end = &lbl_1_bss_48C;

    lbl_1_bss_494 = ch;
    while ((M748_LINKNODE *)it != end) {
        it->eventId |= 1 << ch;
        ((void (*)(M748_LISTENER *, s32))it->vtbl[3])(it, ch);
        {
            M748_LINKNODE *next = it->node.prev;
            it = (M748_LISTENER *)next;
        }
    }
}

BOOL fn_1_1F084(void)
{
    M748_LISTENER *it = M748_ListFirst();
    M748_LINKNODE *end = &lbl_1_bss_48C;

    while ((M748_LINKNODE *)it != end) {
        s32 ch = lbl_1_bss_494;
        if (it->eventId & (1 << ch)) {
            return FALSE;
        }
        {
            M748_LINKNODE *next = it->node.prev;
            it = (M748_LISTENER *)next;
        }
    }
    return TRUE;
}

void fn_1_1F110(void)
{
    M748_LISTENER *it = M748_ListFirst();
    M748_LINKNODE *end = &lbl_1_bss_48C;

    while ((M748_LINKNODE *)it != end) {
        ((void (*)(M748_LISTENER *))it->vtbl[4])(it);
        {
            M748_LINKNODE *next = it->node.prev;
            it = (M748_LISTENER *)next;
        }
    }
}

void fn_1_1F180(void)
{
    u8 empty;

    do {
        M748_LINKNODE *node = lbl_1_bss_48C.next;
        M748_LISTENER *last = (M748_LISTENER *)node;
        if (last) {
            last = ((M748_LISTENER * (*)(M748_LISTENER *, s16)) last->vtbl[2])(last, 1);
        }
        empty = 0;
        if (lbl_1_bss_48C.prev == &lbl_1_bss_48C && lbl_1_bss_48C.prev == lbl_1_bss_48C.next) {
            empty = 1;
        }
    } while (!empty);
}

s32 fn_1_1F248(void)
{
    return lbl_1_bss_494;
}

void fn_1_1F258(void)
{
    M748_LINKNODE *head = &lbl_1_bss_48C;
    fn_1_1E610(head);
    fn_1_1344C(head, (void (*)(void *, s32))fn_1_1F2B0, &lbl_1_bss_480);
}

M748_LINKNODE *fn_1_1F2B0(M748_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1E61C(node, 0);
        if (del > 0) {
            fn_1_1371C(node);
        }
    }
    return node;
}

M748_MGCORE *fn_1_1F308(M748_MGCORE *core)
{
    s32 i;
    lbl_1_bss_44 = core;
    core->vtbl = lbl_1_data_520;
    core->timer = 0;
    core->retVal = 1;
    fn_1_23774();
    for (i = 0; i < 8; i++) {
        core->players[i] = -1;
    }
    return core;
}

/* On a minigame that is not a 1-player one, the players listed as winners get unk32 = 10. */
M748_MGCORE *fn_1_1F38C(M748_MGCORE *core, s16 del)
{
    if (core) {
        core->vtbl = lbl_1_data_520;
        if (MgDataTbl[M748_GW_MGNO].type != 3) {
            M748_MGCORE *cur = lbl_1_bss_44;
            s32 i;
            for (i = 0; i < 8; i++) {
                s32 player = cur->players[i];
                if (player >= 0 && !_CheckFlag(0x10010)) {
                    GwPlayer[player].unk32 = 10;
                }
            }
        }
        if (core) {
            lbl_1_bss_44 = NULL;
        }
        if (del > 0) {
            fn_1_1371C(core);
        }
    }
    return core;
}

void fn_1_1F494(M748_MGCORE *core, s32 objMax, s32 prio)
{
    OMOBJMAN *objman = omInitObjMan(objMax, prio);
    omGameSysInit(objman);
    ((void (*)(M748_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_1F594);
}

void fn_1_1F518(M748_MGCORE *core)
{
    OMOBJMAN *objman = MgActorObjectSetup();
    ((void (*)(M748_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_1F594);
}

/* Leave the music playing on exit. */
void fn_1_1F580(void)
{
    lbl_1_bss_4A5 = 1;
}

void fn_1_1F594(OMOBJ *obj)
{
    if (omSysExitReq && !WipeCheckEnd()) {
        fn_1_1FC50();
        if (!lbl_1_bss_4A5) {
            HuAudFadeOut(1000);
        }
        obj->objFunc = fn_1_1F6A4;
    }
    else {
        fn_1_1F638(lbl_1_bss_44);
    }
}

static inline u8 M748_CoreUpdate(M748_MGCORE *core)
{
    u8 done;
    ((void (*)(M748_MGCORE *))core->vtbl[4])(core);
    done = FALSE;
    if (core->timer > 0 && --core->timer == 0) {
        done = TRUE;
    }
    return done;
}

u8 fn_1_1F638(M748_MGCORE *core)
{
    return M748_CoreUpdate(core);
}

void fn_1_1F6A4(OMOBJ *obj)
{
    M748_MGCORE *core = lbl_1_bss_44;
    if (WipeCheckEnd()) {
        M748_CoreUpdate(core);
    }
    else {
        s32 ret;
        ((void (*)(M748_MGCORE *))core->vtbl[5])(core);
        if (core) {
            ((void *(*)(M748_MGCORE *, s16))core->vtbl[2])(core, 1);
        }
        CharModelKill(-1);
        if (!lbl_1_bss_4A4) {
            ret = 1;
        }
        else {
            ret = core->retVal;
        }
        omOvlReturnEx(ret, 1);
    }
}

/* Adds a winner. */
void fn_1_1F7A0(s32 player)
{
    s32 *players = lbl_1_bss_44->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (players[i] < 0) {
            players[i] = player;
            break;
        }
    }
}

BOOL fn_1_1F814(s32 player)
{
    s32 *players = lbl_1_bss_44->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (player == players[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_1F888(void)
{
    M748_MGCORE *core = lbl_1_bss_44;
    core->gmesId = GMesCreate(2, 0);
}

void fn_1_1F8E8(void)
{
    M748_MGCORE *core = lbl_1_bss_44;
    core->gmesId = GMesCreate(2, 1);
}

BOOL fn_1_1F948(void)
{
    M748_MGCORE *core = lbl_1_bss_44;
    BOOL done = FALSE;
    if (!GMesStatGet(-1) && core->timer == 0) {
        done = TRUE;
    }
    return done;
}

/* Shows the winners, sorted by team then by player. */
void fn_1_1F9C4(void)
{
    M748_MGCORE *core = lbl_1_bss_44;
    s32 *players;
    s32 num;
    s32 i;
    s32 j;
    s32 charNo[8];
    core->timer = lbl_1_bss_49C;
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

void fn_1_1FBA4(s32 mes)
{
    if (!_CheckFlag(0x10010)) {
        M748_MGCORE *core = lbl_1_bss_44;
        core->gmesId = GMesCreate(14, mes);
        HuAudJinglePlay(0x67);
    }
}

void fn_1_1FC24(void)
{
    WipeCreate(1, 5, 60);
}

void fn_1_1FC50(void)
{
    WipeCreate(2, 0, 60);
}

void fn_1_1FC7C(void)
{
    lbl_1_bss_4A4 = 1;
    omSysExitReq = 1;
}

void fn_1_1FCA0(void) { }

/* Fades out to black and waits on the thread. */
void fn_1_1FCA4(M748_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0, 60);
    while (WipeCheckEnd()) {
        fn_1_23948(thread, 0);
    }
}

void fn_1_1FD04(M748_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(1, 5, 60);
    while (WipeCheckEnd()) {
        fn_1_23948(thread, 0);
    }
}

void *fn_1_1FD64(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_44 = NULL;
        if (del > 0) {
            fn_1_1371C(obj);
        }
    }
    return obj;
}


s32 lbl_1_bss_498;
s32 lbl_1_bss_4A0;

void fn_1_1FDC0(void)
{
    lbl_1_bss_498 = fn_1_12E4(2);
    lbl_1_bss_49C = fn_1_1368(3.5);
    lbl_1_bss_4A0 = fn_1_1368(3.5);
}

void fn_1_1FE40(M748_MGCORE *core) { }

u8 lbl_1_bss_4A8;
u8 lbl_1_bss_4A9;

/* Applies the global model attributes (no shadow, no fog) to a new model. */
static inline void M748_ModelAttrInit(M748_MODEL *model)
{
    if (lbl_1_bss_4A8) {
        fn_1_20408(model, 0x4000);
    }
    if (lbl_1_bss_4A9) {
        fn_1_20408(model, 0x40000040);
        fn_1_20408(model, 0x40000001);
    }
}

void fn_1_1FE44(M748_MODEL *model)
{
    M748_ModelAttrInit(model);
}

M748_MODEL *fn_1_1FEC0(M748_MODEL *model, void *data)
{
    model->id = Hu3DModelCreate(data);
    M748_ModelAttrInit(model);
    return model;
}


M748_MODEL *fn_1_1FF5C(M748_MODEL *model, u32 dataNum)
{
    model->id = -1;
    fn_1_1FFA0(model, dataNum);
    return model;
}

void fn_1_1FFA0(M748_MODEL *model, u32 dataNum)
{
    fn_1_203C0(model, Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, 2)));
    M748_ModelAttrInit(model);
}

M748_MODEL *fn_1_20040(M748_MODEL *model, HU3D_MODEL_HOOK func)
{
    model->id = Hu3DHookFuncCreate(func);
    M748_ModelAttrInit(model);
    return model;
}

/* Character model flag by model type. */
s32 fn_1_200DC(s32 type)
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

M748_MODEL *fn_1_20148(M748_MODEL *model, s32 charNo, s32 type)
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
    M748_ModelAttrInit(model);
    return model;
}

M748_MODEL *fn_1_2025C(M748_MODEL *model, M748_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M748_ModelAttrInit(model);
    return model;
}

M748_MODEL *fn_1_2030C(M748_MODEL *model, M748_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M748_ModelAttrInit(model);
    return model;
}

void fn_1_203C0(M748_MODEL *model, s16 id)
{
    if (model->id >= 0) {
        Hu3DModelKill(model->id);
    }
    model->id = id;
}

void fn_1_20408(M748_MODEL *model, u32 attr)
{
    Hu3DModelAttrSet(model->id, attr);
}

void fn_1_20440(M748_MODEL *model, u32 attr)
{
    Hu3DModelAttrReset(model->id, attr);
}

u32 fn_1_20478(M748_MODEL *model)
{
    return Hu3DModelAttrGet(model->id);
}

void fn_1_204AC(M748_MODEL *model, M748_XFORMOBJ *obj)
{
    s16 id = model->id;
    Hu3DModelPosSet(id, obj->pos.x, obj->pos.y, obj->pos.z);
    Hu3DModelRotSet(id, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(id, obj->scale.x, obj->scale.y, obj->scale.z);
}

void fn_1_20528(M748_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosSet(model->id, pos->x, pos->y, pos->z);
}

void fn_1_20570(M748_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosGet(model->id, pos);
}

void fn_1_205B8(M748_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotSet(model->id, rot->x, rot->y, rot->z);
}

void fn_1_20600(M748_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotGet(model->id, rot);
}

void fn_1_20648(M748_MODEL *model, float rotY)
{
    Hu3DModelRotSet(model->id, 0.0f, rotY, 0.0f);
}

float fn_1_20698(M748_MODEL *model)
{
    HuVecF rot;
    Hu3DModelRotGet(model->id, &rot);
    return rot.y;
}

void fn_1_206D4(M748_MODEL *model, HuVecF *scale)
{
    Hu3DModelScaleSet(model->id, scale->x, scale->y, scale->z);
}

void fn_1_2071C(M748_MODEL *model, float scale)
{
    Hu3DModelScaleSet(model->id, scale, scale, scale);
}

void fn_1_20764(M748_MODEL *model, float tpLvl)
{
    Hu3DModelTPLvlSet(model->id, tpLvl);
}

void fn_1_2079C(M748_MODEL *model, s16 layer)
{
    Hu3DModelLayerSet(model->id, layer);
}

void fn_1_207D4(M748_MODEL *model, u16 camBit)
{
    Hu3DModelCameraSet(model->id, camBit);
}

u8 fn_1_2080C(M748_MODEL *model, u16 camBit)
{
    return Hu3DModelCameraInfoSet(model->id, camBit) != 0;
}

s16 fn_1_20858(M748_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color)
{
    s16 lightId = Hu3DModelLightIdGet(model->id, objName);
    return Hu3DGLightParamGet(lightId, pos, dir, color);
}

void fn_1_208C0(M748_MODEL *model, u8 dynamic)
{
    Hu3DModelLightInfoSet(model->id, !dynamic);
}

void fn_1_20904(M748_MODEL *model, HuVecF *amb)
{
    HU3D_MODEL *data = &Hu3DData[model->id];
    data->ambR = amb->x;
    data->ambG = amb->y;
    data->ambB = amb->z;
}

void fn_1_20948(M748_MODEL *model, void *hookData)
{
    Hu3DData[model->id].hookData = hookData;
}

MtxPtr fn_1_20968(M748_MODEL *model)
{
    return Hu3DData[model->id].mtx;
}

void fn_1_20988(M748_MODEL *model, Mtx mtx)
{
    MtxPtr src = Hu3DData[model->id].mtx;
    PSMTXCopy(mtx, src);
}

void fn_1_209F0(M748_MODEL *model, char *objName, Mtx mtx)
{
    Hu3DModelObjMtxGet(model->id, objName, mtx);
}

HSF_OBJECT *fn_1_20A34(M748_MODEL *model, char *objName)
{
    return Hu3DModelObjPtrGet(model->id, objName);
}

static inline void M748_ModelObjNames(M748_MODEL *model, M748_VECTOR *out)
{
    out->size = 0;
    if (model->id >= 0) {
        HSF_DATA *hsf = Hu3DData[model->id].hsf;
        HSF_OBJECT *obj = hsf->object;
        s32 i;
        for (i = 0; i < hsf->objectNum; i++, obj++) {
            fn_1_1575C(out, (u32 *)out->data + out->size, 1, (u32 *)obj);
        }
    }
}

/* Lists the names of the model's objects. */
void fn_1_20A80(M748_MODEL *model, M748_VECTOR *out)
{
    M748_ModelObjNames(model, out);
}


/* Lists the names of the model's objects but one. */
void fn_1_20B2C(M748_MODEL *model, M748_VECTOR *out, char *exclude)
{
    M748_VECTOR names;
    names.cap = 0;
    names.size = 0;
    names.data = NULL;
    fn_1_15664(&names, 1, &exclude);
    fn_1_20CE4(model, out, &names);
    if (names.data) {
        fn_1_1371C(names.data);
    }
}

M748_VECTOR *fn_1_20BC4(M748_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1371C(vec->data);
        }
        if (del > 0) {
            fn_1_1371C(vec);
        }
    }
    return vec;
}

M748_VECTOR *fn_1_20C58(M748_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1371C(vec->data);
        }
        if (del > 0) {
            fn_1_1371C(vec);
        }
    }
    return vec;
}


/* Lists the names of the model's objects that are not in exclude. */
void fn_1_20CE4(M748_MODEL *model, M748_VECTOR *out, M748_VECTOR *exclude)
{
    u32 i;
    M748_ModelObjNames(model, out);
    if (out->size && exclude->size) {
        for (i = 0; i < exclude->size; i++) {
            char **it;
            for (it = out->data; it != (char **)out->data + out->size; it++) {
                if (strcmp(((char **)exclude->data)[i], *it) == 0) {
                    it = fn_1_21A6C(out, it) - 1;
                }
            }
        }
    }
}

void fn_1_20E60(M748_MODEL *model)
{
    Hu3DModelShadowSet(model->id);
}

#define M748_OBJ_SCALE(obj) ((HuVecF *)((u8 *)(obj) + 0x34))

void fn_1_20E90(M748_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData |= 0x400;
}

void fn_1_20EF4(M748_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x400;
}

void fn_1_20F58(M748_MODEL *model)
{
    Hu3DModelShadowReset(model->id);
}

void fn_1_20F88(M748_MODEL *model)
{
    Hu3DModelShadowMapSet(model->id);
}

void fn_1_20FB8(M748_MODEL *model, char *objName)
{
    Hu3DModelShadowMapObjSet(model->id, objName);
}

void fn_1_20FF0(M748_MODEL *model)
{
    Hu3DModelShadowMapReset(model->id);
}

void fn_1_21020(M748_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x8;
}

void fn_1_21084(M748_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags |= 0x400;
}

void fn_1_210E4(M748_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags &= ~0x400;
}

/* Hides an object (flag 0x400 and scale 0). */
void fn_1_21144(M748_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags |= 0x400;
    scale = M748_OBJ_SCALE(obj);
    scale->x = 0.0f;
    scale->y = 0.0f;
    scale->z = 0.0f;
}

void fn_1_211D8(M748_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags &= ~0x400;
    scale = M748_OBJ_SCALE(obj);
    scale->x = 1.0f;
    scale->y = 1.0f;
    scale->z = 1.0f;
}

void fn_1_2126C(M748_MODEL *model, char *objName, HuVecF *pos)
{
    Hu3DModelObjPosGet(model->id, objName, pos);
}

void fn_1_212BC(M748_MODEL *model, float time)
{
    Hu3DMotionTimeSet(model->id, time);
}

void fn_1_212F4(M748_MODEL *model, float time)
{
    Hu3DMotionOverlayTimeSet(model->id, time);
}

void fn_1_2132C(M748_MODEL *model, float time)
{
    Hu3DMotionShapeTimeSet(model->id, time);
}

void fn_1_21364(M748_MODEL *model, float start, float end)
{
    if (Hu3DMotionShiftIDGet(model->id) < 0) {
        Hu3DMotionStartEndSet(model->id, start, end);
    }
    else {
        Hu3DMotionShiftStartEndSet(model->id, start, end);
    }
}

float fn_1_213DC(M748_MODEL *model)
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

float fn_1_21460(M748_MODEL *model)
{
    return Hu3DMotionOverlayTimeGet(model->id);
}

float fn_1_21494(M748_MODEL *model)
{
    return Hu3DMotionShapeTimeGet(model->id);
}

float fn_1_214C8(M748_MODEL *model)
{
    return Hu3DMotionMaxTimeGet(model->id);
}

float fn_1_214FC(M748_MODEL *model)
{
    return Hu3DMotionOverlayMaxTimeGet(model->id);
}

float fn_1_21530(M748_MODEL *model)
{
    return Hu3DMotionShapeMaxTimeGet(model->id);
}

/* Motion speed, in frames per frame or (perSecond) frames per second. */
void fn_1_21564(M748_MODEL *model, float speed, u8 perSecond)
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

void fn_1_2166C(M748_MODEL *model, float speed, u8 perSecond)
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

BOOL fn_1_2170C(M748_MODEL *model)
{
    BOOL end = FALSE;
    if (Hu3DMotionShiftIDGet(model->id) < 0 && Hu3DMotionEndCheck(model->id)) {
        end = TRUE;
    }
    return end;
}

/* Shape motion end check (a looping shape motion never ends). */
u8 fn_1_21774(M748_MODEL *model)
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

u8 fn_1_2189C(M748_MODEL *model)
{
    return Hu3DMotionOverlayEndCheck(model->id) != 0;
}

void fn_1_218E0(M748_MODEL *model)
{
    Hu3DMotionCalc(model->id);
}

void fn_1_21910(M748_MODEL *model)
{
    Hu3DMotionOverlayReset(model->id);
}

void fn_1_21940(M748_MODEL *model, char *objName, u32 attr)
{
    Hu3DMotionNoMotSet(model->id, objName, attr);
}

void fn_1_21980(M748_MODEL *model, char *objName, s16 hookId)
{
    Hu3DModelHookSet(model->id, objName, hookId);
}

void fn_1_219C0(M748_MODEL *model)
{
    Hu3DModelHookReset(model->id);
}

/* Moves model id to an object's position on this model. */
void fn_1_219F0(M748_MODEL *model, char *objName, s16 id)
{
    HuVecF pos;
    Hu3DModelObjPosGet(model->id, objName, &pos);
    Hu3DModelPosSet(id, pos.x, pos.y, pos.z);
}

void fn_1_21A44(void)
{
    lbl_1_bss_4A8 = 1;
}

void fn_1_21A58(void)
{
    lbl_1_bss_4A9 = 1;
}

/* vector<char *>::erase */
char **fn_1_21A6C(M748_VECTOR *vec, char **pos)
{
    char **end = (char **)vec->data + vec->size;
    if (end - pos - 1) {
        char **dst = pos;
        char **src = pos + 1;
        while (src < end) {
            *dst++ = *src++;
        }
    }
    vec->size--;
    return pos;
}

/* ---- mt19937.cpp ---- */

static const u32 lbl_1_rodata_C88[2] = { 0, 0x9908B0DF };

void fn_1_21AFC(M748_MT *mt, u32 seed)
{
    mt->mt[0] = seed;
    for (mt->index = 1; mt->index < 624; mt->index++) {
        mt->mt[mt->index] = 1812433253 * (mt->mt[mt->index - 1] ^ (mt->mt[mt->index - 1] >> 30)) + mt->index;
    }
}

void fn_1_21B70(M748_MT *mt, u32 *key, u32 keyLen)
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

static inline u32 M748_MTNext(M748_MT *mt)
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

u32 fn_1_21D34(M748_MT *mt)
{
    return M748_MTNext(mt);
}

s32 fn_1_21EC0(M748_MT *mt)
{
    return M748_MTNext(mt) >> 1;
}

/* [0, 1] */
float fn_1_22058(M748_MT *mt)
{
    return 2.3283064e-10f * (float)M748_MTNext(mt);
}

/* [0, 1) */
float fn_1_2221C(M748_MT *mt)
{
    return 2.3283064e-10f * (float)M748_MTNext(mt);
}

/* (0, 1) */
float fn_1_223E0(M748_MT *mt)
{
    return 2.3283064e-10f * (0.5f + (float)M748_MTNext(mt));
}

/* [0, 1) with 53-bit resolution */
double fn_1_225B4(M748_MT *mt)
{
    u32 a = M748_MTNext(mt) >> 5;
    u32 b = M748_MTNext(mt) >> 6;
    return 1.1102230246251565e-16 * (67108864.0 * a + b);
}

/* [0, 1) with 23-bit resolution */
float fn_1_2292C(M748_MT *mt)
{
    return 1.1920929e-07f * (float)(M748_MTNext(mt) >> 9);
}

/* ---- the player object (random.cpp holds the rest) ---- */






/* Pad number, or -1 for a computer player. */
static inline s32 M748_PlayerPad(M748_PLAYER *player)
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






u8 lbl_1_data_1360 = TRUE;
s16 lbl_1_data_1362 = 0;



static const u32 lbl_1_rodata_CC0[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };

/* TRUE when every human player's pad is unplugged or has rumble on. */




















/* vector<u16>(num, value) */


/* ---- random.cpp ---- */

M748_MT lbl_1_bss_4B0;

void fn_1_22AFC(u32 seed)
{
    fn_1_21AFC(&lbl_1_bss_4B0, seed);
}

s32 fn_1_22B2C(void)
{
    return fn_1_21EC0(&lbl_1_bss_4B0);
}

/* [0, max) */
s32 fn_1_22B54(s32 max)
{
    s32 value;
    if (max == 0) {
        value = 0;
    }
    else {
        value = fn_1_21EC0(&lbl_1_bss_4B0) % max;
    }
    return value;
}

float fn_1_22BB0(void)
{
    return fn_1_2292C(&lbl_1_bss_4B0);
}

float fn_1_22BD8(float max)
{
    return max * fn_1_225B4(&lbl_1_bss_4B0);
}

float fn_1_22C10(float min, float max)
{
    return min + (max - min) * fn_1_22058(&lbl_1_bss_4B0);
}

void fn_1_22C60(void)
{
    fn_1_21AFC(&lbl_1_bss_4B0, 5489);
}

/* ---- vector<u32> pieces and the listener list (written from asm) ---- */






/* TRUE once no listener still has the current channel's bit set. */


/* Deletes every listener. */


M748_LINKNODE *fn_1_1F2B0(M748_LINKNODE *node, s16 del);


