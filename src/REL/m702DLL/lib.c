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

BOOL fn_1_DAA4(s32 seNo, s16 pitch)
{
    return HuAudFXPitchSet(seNo, pitch) == 0;
}

/* ---- Sprite animation cache: std::map<u32 dataNum, ANIMDATA *> ---- */

M702_TREE *lbl_1_bss_100;

void *fn_1_F3B0(u32 size);
void fn_1_F4B0(void *ptr);
M702_TREE *fn_1_E888(M702_TREE *tree, u8 *comp, u8 *alloc);
void fn_1_E41C(M702_TREE *tree, M702_TREENODE *node);
void fn_1_E310(M702_TREENODE **result, M702_TREE *tree, u32 *key);
M702_TREEPAIR *fn_1_E1E8(M702_TREE *tree, u32 *key);
M702_TREENODE *fn_1_E8C8(M702_TREE *tree, M702_TREENODE *parent, u8 left, u8 leftmost, M702_TREEPAIR *pair);
void fn_1_EA30(M702_TREENODE *node, M702_TREENODE *root);
void fn_1_EE70(M702_TREENODE *node, M702_TREENODE **root);
void fn_1_EF38(M702_TREENODE *node, M702_TREENODE **root);

#define M702_TREE_PARENT(node) ((M702_TREENODE *)((node)->parentColor & ~1))
#define M702_TREE_RED(node) ((node)->parentColor & 1)
#define M702_TREE_END(tree) ((M702_TREENODE *)&(tree)->root)

static inline M702_TREE *M702_AnimCacheCreate(void)
{
    M702_TREE *tree = lbl_1_bss_100;
    if (tree == NULL) {
        tree = fn_1_F3B0(sizeof(M702_TREE));
        if (tree) {
            u8 comp;
            u8 alloc;
            lbl_1_bss_100 = tree;
            fn_1_E888(tree, &comp, &alloc);
        }
    }
    return tree;
}

static inline void M702_TreeClear(M702_TREE *tree)
{
    if (tree && tree->root) {
        fn_1_E41C(tree, tree->root);
    }
}

static inline ANIMDATA *M702_AnimCacheGet(u32 dataNum)
{
    M702_TREE *tree = lbl_1_bss_100;
    M702_TREENODE *it;
    ANIMDATA *anim;
    fn_1_E310(&it, tree, &dataNum);
    if (it != M702_TREE_END(tree)) {
        return it->value;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_E1E8(tree, &dataNum)->value = anim;
    HuSprAnimLock(anim);
    return anim;
}

M702_TREE *fn_1_DADC(void)
{
    return M702_AnimCacheCreate();
}

M702_TREE *fn_1_DB5C(M702_TREE *tree, s16 del)
{
    if (tree) {
        M702_TreeClear(tree);
        if (del > 0) {
            fn_1_F4B0(tree);
        }
    }
    return tree;
}

void fn_1_DBE0(void)
{
    M702_TREE *tree = lbl_1_bss_100;
    if (tree) {
        M702_TreeClear(tree);
        if (tree) {
            lbl_1_bss_100 = NULL;
        }
        fn_1_F4B0(tree);
    }
}

ANIMDATA *fn_1_DC7C(u32 dataNum)
{
    return M702_AnimCacheGet(dataNum);
}

M702_TREE *fn_1_DD3C(void)
{
    return M702_AnimCacheCreate();
}

void fn_1_DDBC(void)
{
    M702_TREE *tree = lbl_1_bss_100;
    if (tree) {
        M702_TreeClear(tree);
        if (tree) {
            lbl_1_bss_100 = NULL;
        }
        fn_1_F4B0(tree);
    }
}

void fn_1_DE58(u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    while (dataNum != end) {
        M702_AnimCacheGet(*dataNum++);
    }
}

ANIMDATA *fn_1_DF48(u32 dataNum)
{
    return M702_AnimCacheGet(dataNum);
}

void fn_1_E024(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT)
{
    ANIMDATA *anim = M702_AnimCacheGet(dataNum);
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

M702_TREE *fn_1_E16C(M702_TREE *tree, s16 del)
{
    if (tree) {
        M702_TreeClear(tree);
        if (del > 0) {
            fn_1_F4B0(tree);
        }
    }
    return tree;
}

/* operator[]: find the key or insert it with a NULL value. */
M702_TREEPAIR *fn_1_E1E8(M702_TREE *tree, u32 *key)
{
    M702_TREENODE *found = NULL;
    M702_TREENODE *parent = M702_TREE_END(tree);
    M702_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M702_TREEPAIR pair;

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
        return (M702_TREEPAIR *)&fn_1_E8C8(tree, parent, left, leftmost, &pair)->key;
    }
    return (M702_TREEPAIR *)&found->key;
}

/* find(): lower bound, then end() unless the keys are equal. */
void fn_1_E310(M702_TREENODE **result, M702_TREE *tree, u32 *key)
{
    M702_TREENODE *node = tree->root;
    M702_TREENODE *lower = M702_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M702_TREE_END(tree) || *key < lower->key) {
        *result = M702_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

void *fn_1_E87C(M702_TREE *tree);
void *fn_1_E884(M702_TREE *tree);
void fn_1_F05C(void *alloc);
void fn_1_F060(M702_TREE *tree);
void fn_1_F064(void *alloc, M702_TREENODE *node, s32 num);
void fn_1_F08C(void *alloc, void *pair);

/* Destroys a subtree (the target inlines two levels of the recursion). */
void fn_1_E41C(M702_TREE *tree, M702_TREENODE *node)
{
    if (node->left) {
        fn_1_E41C(tree, node->left);
    }
    if (node->right) {
        fn_1_E41C(tree, node->right);
    }
    fn_1_F08C(fn_1_E884(tree), &node->key);
    fn_1_F064(fn_1_E87C(tree), node, 1);
}

void *fn_1_E87C(M702_TREE *tree)
{
    return &tree->root;
}

void *fn_1_E884(M702_TREE *tree)
{
    return tree;
}

M702_TREE *fn_1_E888(M702_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M702_TREE_END(tree);
    return tree;
}

M702_TREENODE *fn_1_E8C8(M702_TREE *tree, M702_TREENODE *parent, u8 left, u8 leftmost, M702_TREEPAIR *pair)
{
    M702_TREENODE *node;
    if (tree->size > (u32)-2) {
        fprintf(M702_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_F3B0(sizeof(M702_TREENODE));
    if (node == NULL) {
        fprintf(M702_STDERR, "Memory allocation failure");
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
    fn_1_EA30(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* Red-black rebalance after an insert. */
void fn_1_EA30(M702_TREENODE *x, M702_TREENODE *root)
{
    M702_TREENODE *y;
    x->parentColor |= 1;
    while (x != root && M702_TREE_RED(M702_TREE_PARENT(x))) {
        M702_TREENODE *parent = M702_TREE_PARENT(x);
        M702_TREENODE *grand = M702_TREE_PARENT(parent);
        if (parent == grand->left) {
            y = grand->right;
            if (y && M702_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->right) {
                    x = parent;
                    fn_1_EF38(x, &root);
                }
                M702_TREE_PARENT(x)->parentColor &= ~1;
                M702_TREE_PARENT(M702_TREE_PARENT(x))->parentColor |= 1;
                fn_1_EE70(M702_TREE_PARENT(M702_TREE_PARENT(x)), &root);
            }
        }
        else {
            y = grand->left;
            if (y && M702_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->left) {
                    x = parent;
                    fn_1_EE70(x, &root);
                }
                M702_TREE_PARENT(x)->parentColor &= ~1;
                M702_TREE_PARENT(M702_TREE_PARENT(x))->parentColor |= 1;
                fn_1_EF38(M702_TREE_PARENT(M702_TREE_PARENT(x)), &root);
            }
        }
    }
    root->parentColor &= ~1;
}

/* Rotate right. */
void fn_1_EE70(M702_TREENODE *x, M702_TREENODE **root)
{
    M702_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M702_TREE_PARENT(x)->left) {
        M702_TREE_PARENT(x)->left = y;
    }
    else {
        M702_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* Rotate left. */
void fn_1_EF38(M702_TREENODE *x, M702_TREENODE **root)
{
    M702_TREENODE *y = x->right;
    if (*root == x) {
        *root = y;
    }
    x->right = y->left;
    if (y->left) {
        y->left->parentColor = (u32)x | (y->left->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M702_TREE_PARENT(x)->left) {
        M702_TREE_PARENT(x)->left = y;
    }
    else {
        M702_TREE_PARENT(x)->right = y;
    }
    y->left = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

M702_TREE *fn_1_F000(M702_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_100 = NULL;
        if (del > 0) {
            fn_1_F4B0(tree);
        }
    }
    return tree;
}

void fn_1_F05C(void *alloc) { }

void fn_1_F060(M702_TREE *tree) { }

void fn_1_F064(void *alloc, M702_TREENODE *node, s32 num)
{
    fn_1_F4B0(node);
}

void fn_1_F08C(void *alloc, void *pair) { }

/* ---- heap.cpp ---- */

extern const s32 lbl_1_rodata_248; /* heap size */
extern const s32 lbl_1_rodata_24C; /* heap kind */

M702_MEMMAN *lbl_1_bss_108;
M702_DTORLINK *lbl_1_bss_110;

M702_MEMMAN *fn_1_F60C(void *buf, s32 size);
void fn_1_F65C(M702_MEMMAN *man, void *ptr);
void fn_1_F740(M702_MEMMAN *man, M702_MEMBLOCK *block);
void fn_1_F784(M702_MEMMAN *man, void *start, s32 size);
void *fn_1_F7FC(M702_MEMMAN *man, u32 size);
M702_MEMBLOCK *fn_1_F864(M702_MEMMAN *man, u32 size);

static inline void *M702_HeapAlloc(s32 size)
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

void *fn_1_F090(s32 size)
{
    return M702_HeapAlloc(size);
}

void fn_1_F114(void)
{
    if (lbl_1_bss_108 == NULL) {
        s32 size = lbl_1_rodata_248;
        lbl_1_bss_108 = fn_1_F60C(M702_HeapAlloc(size), size);
    }
}

/* __register_global_object */
void fn_1_F1E0(void *obj, void (*dtor)(void *, s32), M702_DTORLINK *link)
{
    link->next = lbl_1_bss_110;
    link->dtor = dtor;
    link->obj = obj;
    lbl_1_bss_110 = link;
}

/* __destroy_global_chain */
void fn_1_F208(void)
{
    M702_DTORLINK *link;
    while ((link = lbl_1_bss_110) != NULL) {
        lbl_1_bss_110 = link->next;
        link->dtor(link->obj, -1);
    }
}

/* ---- MSL pointer-to-member runtime (ptmf), as in m717 sub6 ---- */
#ifdef __MWERKS__
/* __ptmf_test: nonzero if the member pointer is set. */
asm s32 fn_1_F268(register void *ptmf)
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
asm s32 fn_1_F298(register void *a, register void *b)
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
asm void fn_1_F2D4(void)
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
asm void fn_1_F308(void)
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
asm void fn_1_F33C(void)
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
asm void fn_1_F364(void)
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
asm void *fn_1_F38C(register s32 offset, register void *src, register void *dst)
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

void *fn_1_F3B0(u32 size)
{
    void *ptr;
    if (lbl_1_bss_108 == NULL) {
        fn_1_F114();
    }
    ptr = fn_1_F7FC(lbl_1_bss_108, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void *fn_1_F430(u32 size)
{
    void *ptr;
    if (lbl_1_bss_108 == NULL) {
        fn_1_F114();
    }
    ptr = fn_1_F7FC(lbl_1_bss_108, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void fn_1_F4B0(void *ptr)
{
    if (!lbl_1_bss_108) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_F65C(lbl_1_bss_108, ptr);
}

void fn_1_F514(void *ptr)
{
    if (!lbl_1_bss_108) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_F65C(lbl_1_bss_108, ptr);
}

/* ---- heap.cpp: the block allocator ---- */

/* Takes size bytes from a free block, splitting it when 32 bytes or more are left. */
void *fn_1_F578(M702_MEMMAN *man, M702_MEMBLOCK *block, s32 size)
{
    M702_MEMBLOCK *rest;
    s32 restSize;
    if (block == NULL) {
        return NULL;
    }
    restSize = block->size - size;
    if (restSize < 32) {
        block->size = -block->size;
        return block + 1;
    }
    rest = (M702_MEMBLOCK *)((u8 *)block + size);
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

M702_MEMMAN *fn_1_F60C(void *buf, s32 size)
{
    M702_MEMMAN *man = buf;
    fn_1_F784(man, man + 1, size - sizeof(M702_MEMMAN));
    return man;
}

void fn_1_F65C(M702_MEMMAN *man, void *ptr)
{
    M702_MEMBLOCK *block;
    M702_MEMBLOCK *next;
    M702_MEMBLOCK *prev;
    if (ptr == NULL) {
        return;
    }
    block = (M702_MEMBLOCK *)ptr - 1;
    block->size = -block->size;
    block->freeNext = man->freeList;
    man->freeList = block;
    next = block->next;
    if (next->size > 0 && next > block) {
        block->size += next->size;
        block->next = next->next;
        next->next->prev = block;
        fn_1_F740(man, next);
    }
    prev = block->prev;
    if (prev->size > 0 && prev < block) {
        prev->size += block->size;
        prev->next = block->next;
        prev->next->prev = prev;
        fn_1_F740(man, block);
    }
}

/* Unlinks a block from the free list. */
void fn_1_F740(M702_MEMMAN *man, M702_MEMBLOCK *block)
{
    M702_MEMBLOCK **link;
    man->freeNum--;
    for (link = &man->freeList; *link != block; link = &(*link)->freeNext) { }
    *link = block->freeNext;
}

void fn_1_F784(M702_MEMMAN *man, void *start, s32 size)
{
    M702_MEMBLOCK *first = (M702_MEMBLOCK *)(((u32)start + 31) & ~31);
    size = (size - ((u32)first - (u32)start)) & ~31;
    man->freeList = first;
    man->freeNum = 1;
    man->first = first;
    first->next = first;
    first->prev = first;
    first->size = size;
    first->freeNext = NULL;
}

void *fn_1_F7FC(M702_MEMMAN *man, u32 size)
{
    size = ((size + 31) & ~31) + sizeof(M702_MEMBLOCK);
    return fn_1_F578(man, fn_1_F864(man, size), size);
}

/* First fit: removes and returns the first free block of at least size bytes. */
M702_MEMBLOCK *fn_1_F864(M702_MEMMAN *man, u32 size)
{
    M702_MEMBLOCK **link = &man->freeList;
    while (*link) {
        M702_MEMBLOCK *block = *link;
        if (block->size >= size) {
            *link = block->freeNext;
            return block;
        }
        link = &block->freeNext;
    }
    return NULL;
}

/* ---- camera.cpp ---- */

void fn_1_FCA0(M702_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back);

/* Turns the view: pitch about the camera's right axis, then yaw about world Y. */
void fn_1_F8BC(M702_CAMERA *cam, float pitch, float yaw)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    Mtx pitchMtx;
    Mtx yawMtx;

    fn_1_FCA0(cam, &right, &up, &back);
    PSMTXRotAxisRad(pitchMtx, &right, 0.017453292f * pitch);
    PSMTXRotRad(yawMtx, 'Y', 0.017453292f * yaw);
    PSMTXConcat(pitchMtx, yawMtx, rot);
    PSMTXMultVecSR(rot, &back, &back);
    PSMTXMultVecSR(rot, &up, &cam->up);
    PSVECSubtract(&cam->pos, &back, &cam->target);
}

/* Sets the pitch (degrees) about the camera's right axis. */
void fn_1_F980(M702_CAMERA *cam, float pitch)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    float xx, zz;
    float len;

    fn_1_FCA0(cam, &right, &up, &back);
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
void fn_1_FBD8(M702_CAMERA *cam, float roll)
{
    HuVecF dir;
    Mtx rot;
    PSVECSubtract(&cam->target, &cam->pos, &dir);
    PSMTXRotAxisRad(rot, &dir, 0.017453292f * roll);
    PSMTXMultVec(rot, &cam->up, &cam->up);
}

/* Levels the camera: up becomes perpendicular to the right axis in the horizontal plane. */
void fn_1_FC44(M702_CAMERA *cam)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    fn_1_FCA0(cam, &right, &up, &back);
    right.y = 0.0f;
    PSVECCrossProduct(&back, &right, &cam->up);
}

void fn_1_FCA0(M702_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back)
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

void fn_1_FD48(M702_CAMERA *cam, Mtx out)
{
    C_MTXLookAt(out, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(out, out);
}

void fn_1_FE04(M702_CAMERA *cam, HuVecF *ofs);

/* Moves the camera by a vector given in view space. */
void fn_1_FD9C(M702_CAMERA *cam, HuVecF *ofs)
{
    Mtx m;
    HuVecF world;
    C_MTXLookAt(m, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(m, m);
    PSMTXMultVecSR(m, ofs, &world);
    fn_1_FE04(cam, &world);
}

void fn_1_FE04(M702_CAMERA *cam, HuVecF *ofs)
{
    PSVECAdd(ofs, &cam->target, &cam->target);
    PSVECAdd(ofs, &cam->pos, &cam->pos);
}

void fn_1_FE58(M702_CAMERA *cam)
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
void fn_1_FEEC(M702_CAMERA *cam, HuVecF *pos)
{
    HuVecF ofs;
    PSVECSubtract(pos, &cam->pos, &ofs);
    cam->pos.x = pos->x;
    cam->pos.y = pos->y;
    cam->pos.z = pos->z;
    PSVECAdd(&cam->target, &ofs, &cam->target);
}

/* Moves the camera to the point t of the way from a to b, keeping the view direction. */
void fn_1_FF58(M702_CAMERA *cam, HuVecF *a, HuVecF *b, float t)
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

void fn_1_10010(M702_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosSetV(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_10050(M702_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_10090(M702_CAMERA *cam)
{
    Hu3DShadowPosSet(&cam->pos, &cam->up, &cam->target);
}

/* ---- camera_ut0.cpp ---- */

void fn_1_105DC(M702_CAMFIT *fit, M702_CAMERA *cam, M702_FITVIEW *view, M702_VECTOR *targets);
void *fn_1_11BE8(M702_VECTOR *vec, s16 del);
void fn_1_1270(M702_VECTOR *vec, s32 num, void *value);
void fn_1_11B8C(M702_VECTOR *vec);
void fn_1_11968(M702_VECTOR *vec, u32 num);
void fn_1_A56C(M702_VECTOR *vec, u32 num);
void fn_1_11374(M702_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value);
void fn_1_1368(M702_VECTOR *vec, float *pos, s32 num, float *value);

static inline void M702_CamFitInit(M702_CAMFIT *fit)
{
    fit->pts.cap = 0;
    fit->pts.size = 0;
    fit->pts.data = NULL;
    fit->rad.cap = 0;
    fit->rad.size = 0;
    fit->rad.data = NULL;
}

static inline void M702_CamFitKill(M702_CAMFIT *fit)
{
    if (fit->rad.data) {
        fn_1_F4B0(fit->rad.data);
    }
    fn_1_11BE8(&fit->pts, 0);
}

/* Moves cam so that every target sphere fits in the view; returns the distance. */
float fn_1_100C8(M702_CAMERA *cam, M702_FITVIEW *view, M702_VECTOR *targets)
{
    M702_CAMFIT fit;
    float dist;
    M702_CamFitInit(&fit);
    fn_1_105DC(&fit, cam, view, targets);
    dist = fit.dist;
    M702_CamFitKill(&fit);
    return dist;
}

M702_CAMFIT *fn_1_10194(M702_CAMFIT *fit, s16 del)
{
    if (fit) {
        if (&fit->rad && &fit->rad && &fit->rad && fit->rad.data) {
            fn_1_F4B0(fit->rad.data);
        }
        if (&fit->pts && &fit->pts) {
            fn_1_11BE8(&fit->pts, 0);
        }
        if (del > 0) {
            fn_1_F4B0(fit);
        }
    }
    return fit;
}

M702_VECTOR *fn_1_10260(M702_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_F4B0(vec->data);
        }
        if (del > 0) {
            fn_1_F4B0(vec);
        }
    }
    return vec;
}

M702_VECTOR *fn_1_102F4(M702_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_F4B0(vec->data);
        }
        if (del > 0) {
            fn_1_F4B0(vec);
        }
    }
    return vec;
}

/* As fn_1_100C8 for one target. */
float fn_1_10380(M702_CAMERA *cam, M702_FITVIEW *view, M702_FITTARGET *target)
{
    M702_VECTOR targets;
    M702_CAMFIT fit;
    float dist;
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_1270(&targets, 1, &target);
    M702_CamFitInit(&fit);
    fn_1_105DC(&fit, cam, view, &targets);
    dist = fit.dist;
    M702_CamFitKill(&fit);
    if (targets.data) {
        fn_1_F4B0(targets.data);
    }
    return dist;
}

M702_VECTOR *fn_1_104BC(M702_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_F4B0(vec->data);
        }
        if (del > 0) {
            fn_1_F4B0(vec);
        }
    }
    return vec;
}

M702_VECTOR *fn_1_10550(M702_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_F4B0(vec->data);
        }
        if (del > 0) {
            fn_1_F4B0(vec);
        }
    }
    return vec;
}

s32 fn_1_1066C(M702_CAMFIT *fit, M702_CAMERA *cam, M702_VECTOR *targets);
void fn_1_10834(M702_CAMFIT *fit, M702_FITVIEW *view);
void fn_1_109D4(M702_CAMFIT *fit);
void fn_1_10CAC(M702_CAMFIT *fit);
void fn_1_10D80(M702_CAMFIT *fit, M702_FITVIEW *view);
void fn_1_11090(M702_CAMFIT *fit, M702_CAMERA *cam);

void fn_1_105DC(M702_CAMFIT *fit, M702_CAMERA *cam, M702_FITVIEW *view, M702_VECTOR *targets)
{
    if (fn_1_1066C(fit, cam, targets) > 0) {
        fn_1_10834(fit, view);
        fn_1_109D4(fit);
        fn_1_10CAC(fit);
        fn_1_10D80(fit, view);
        fn_1_11090(fit, cam);
    }
}

/* Collects the targets with a radius, in view space. */
s32 fn_1_1066C(M702_CAMFIT *fit, M702_CAMERA *cam, M702_VECTOR *targets)
{
    s32 num = targets->size;
    s32 i;
    if (num <= 0) {
        return 0;
    }
    C_MTXLookAt(fit->view, &cam->pos, &cam->up, &cam->target);
    fn_1_11B8C(&fit->pts);
    fit->rad.size = 0;
    fn_1_11968(&fit->pts, num);
    fn_1_A56C(&fit->rad, num);
    for (i = 0; i < num; i++) {
        M702_FITTARGET *target = ((M702_FITTARGET **)targets->data)[i];
        float radius = target->radius;
        if (!(radius <= 0.0f)) {
            fn_1_11374(&fit->pts, (HuVecF *)fit->pts.data + fit->pts.size, 1, &target->pos);
            fn_1_1368(&fit->rad, (float *)fit->rad.data + fit->rad.size, 1, &radius);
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

void fn_1_10834(M702_CAMFIT *fit, M702_FITVIEW *view)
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
void fn_1_109D4(M702_CAMFIT *fit)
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

void fn_1_10CAC(M702_CAMFIT *fit)
{
    fit->halfW = (fit->maxX - fit->minX) * 0.5f / fit->scaleX;
    fit->halfH = (fit->maxY - fit->minY) * 0.5f / fit->scaleY;
    fit->dist = (fit->halfW > fit->halfH) ? fit->halfW : fit->halfH;
}

/* Widens the bounds to the view's aspect ratio and adds the margins. */
void fn_1_10D80(M702_CAMFIT *fit, M702_FITVIEW *view)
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

void fn_1_11090(M702_CAMFIT *fit, M702_CAMERA *cam)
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

void fn_1_11158(M702_FITVIEW *view)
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
void fn_1_111EC(M702_FITVIEW *view, u16 bit)
{
    float fov;
    float near;
    float far;
    Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
    Hu3DCameraPerspectiveSet(bit, 57.29578f * view->fov, near, far, view->w / view->h);
}

/* Reads the fov of a Hu3D camera into the view (in radians). */
void fn_1_11264(M702_FITVIEW *view, u16 bit)
{
    float tmp;
    Hu3DCameraPerspectiveGet(bit, &view->fov, &tmp, &tmp);
    view->fov = 0.017453292f * view->fov;
}

M702_VECTOR *fn_1_112BC(M702_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_11BE8(vec, 0);
        }
        if (del > 0) {
            fn_1_F4B0(vec);
        }
    }
    return vec;
}

M702_VECTOR *fn_1_1131C(M702_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_11BE8(vec, 0);
        if (del > 0) {
            fn_1_F4B0(vec);
        }
    }
    return vec;
}

/* Generic std::vector<POD> helpers: the target instantiates one copy of each per type. */
static inline void M702_VectorGrow(M702_VECTOR *vec, u32 newCap, u32 elemSize)
{
    u8 *data = fn_1_F3B0(newCap * elemSize);
    if (data == NULL) {
        fprintf(M702_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (vec->size) {
        memcpy(data, vec->data, vec->size * elemSize);
    }
    if (vec->data) {
        fn_1_F4B0(vec->data);
    }
    vec->data = data;
    vec->cap = newCap;
}

static inline void M702_VectorReserve(M702_VECTOR *vec, u32 num, u32 elemSize, u32 maxNum)
{
    if (num > vec->cap) {
        if (num > maxNum) {
            fprintf(M702_STDERR, "vector::reserve length error\n");
            fn_800F6464();
        }
        M702_VectorGrow(vec, num, elemSize);
    }
}

/* insert(pos, num, value) */
static inline void M702_VectorInsert(M702_VECTOR *vec, void *pos, u32 num, void *value, u32 elemSize, u32 maxNum)
{
    u32 index;
    u32 i;
    u8 *at;
    if (num == 0) {
        return;
    }
    if (num > maxNum || vec->size > maxNum - num) {
        fprintf(M702_STDERR, "vector::insert length error\n");
        fn_800F6464();
    }
    index = ((u8 *)pos - (u8 *)vec->data) / elemSize;
    if (vec->size + num > vec->cap) {
        u32 newCap = vec->cap ? vec->cap : 1;
        while (vec->size + num > newCap) {
            if (newCap < maxNum / 2) {
                newCap *= 2;
            }
            else {
                newCap = maxNum;
            }
        }
        M702_VectorGrow(vec, newCap, elemSize);
    }
    at = (u8 *)vec->data + index * elemSize;
    memmove(at + num * elemSize, at, (vec->size - index) * elemSize);
    for (i = 0; i < num; i++) {
        memcpy(at + i * elemSize, value, elemSize);
    }
    vec->size += num;
}

void fn_1_11374(M702_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    M702_VectorInsert(vec, pos, num, value, sizeof(HuVecF), 0x15555555);
}

void fn_1_11968(M702_VECTOR *vec, u32 num)
{
    M702_VectorReserve(vec, num, sizeof(HuVecF), 0x15555555);
}

void fn_1_11B8C(M702_VECTOR *vec)
{
    vec->size = 0;
}

void *fn_1_11BE8(M702_VECTOR *vec, s16 del)
{
    if (vec) {
        vec->size = 0;
        if (vec->data) {
            fn_1_F4B0(vec->data);
        }
        if (del > 0) {
            fn_1_F4B0(vec);
        }
    }
    return vec;
}

/* ---- camera_ut1.cpp ---- */

static inline void M702_CamFromQuat(M702_CAMERA *cam, HuVecF *pos, Quaternion *rot)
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

void fn_1_11C8C(M702_CAMERA *cam, M702_CAMQUAT *src)
{
    M702_CamFromQuat(cam, &src->pos, &src->rot);
}

void fn_1_11D2C(M702_CAMERA *cam, M702_CAMQUAT *dst)
{
    Mtx m;
    fn_1_FD48(cam, m);
    dst->pos.x = cam->pos.x;
    dst->pos.y = cam->pos.y;
    dst->pos.z = cam->pos.z;
    C_QUATMtx(&dst->rot, m);
}

/* Blends two cameras given as position and orientation. */
void fn_1_11D90(M702_CAMERA *cam, M702_CAMQUAT *a, M702_CAMQUAT *b, float t)
{
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    C_QUATSlerp(&a->rot, &b->rot, &rot, t);
    PSVECScale(&a->pos, &va, 1.0f - t);
    PSVECScale(&b->pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M702_CamFromQuat(cam, &pos, &rot);
}

/* Blends two look-at cameras. */
void fn_1_11EA0(M702_CAMERA *cam, M702_CAMERA *a, M702_CAMERA *b, float t)
{
    Mtx m;
    M702_CAMQUAT qa;
    M702_CAMQUAT qb;
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    fn_1_FD48(a, m);
    qa.pos.x = a->pos.x;
    qa.pos.y = a->pos.y;
    qa.pos.z = a->pos.z;
    C_QUATMtx(&qa.rot, m);
    fn_1_FD48(b, m);
    qb.pos.x = b->pos.x;
    qb.pos.y = b->pos.y;
    qb.pos.z = b->pos.z;
    C_QUATMtx(&qb.rot, m);
    C_QUATSlerp(&qa.rot, &qb.rot, &rot, t);
    PSVECScale(&qa.pos, &va, 1.0f - t);
    PSVECScale(&qb.pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M702_CamFromQuat(cam, &pos, &rot);
}

/* ---- chara_motion.cpp ---- */

void fn_1_18D44(M702_LISTENER *listener, s32 eventId);
M702_LISTENER *fn_1_18E20(M702_LISTENER *listener, s16 del);
void fn_1_1CE78(M702_MODEL *model, s16 id);
void fn_1_1CEC0(M702_MODEL *model, u32 attr);
void fn_1_1CEF8(M702_MODEL *model, u32 attr);
void fn_1_1D254(M702_MODEL *model, s16 layer);
void fn_1_1E01C(M702_MODEL *model, float speed, s32 flag);
float fn_1_1DE94(M702_MODEL *model);
float fn_1_1DF80(M702_MODEL *model);
BOOL fn_1_1E1C4(M702_MODEL *model);
void fn_1_1CC00(M702_MODEL *model, s32 charNo, s32 type);
M702_CAMMOTION *fn_1_120A8(M702_CAMMOTION *cam, s16 del);
void fn_1_12138(M702_CAMMOTION *cam, u16 camBit);
u8 fn_1_12274(M702_CAMMOTION *cam);
void fn_1_12320(M702_CAMMOTION *cam);
M702_CAMMOTION *fn_1_12388(M702_LISTENER *listener, s16 del);
void fn_1_12380(M702_LISTENER *listener);
void *fn_1_13518(M702_VECTOR *vec, s16 del);
void fn_1_135A4(M702_VECTOR *vec);
s16 fn_1_12CD4(M702_CHARMODEL *chr, u32 dataNum);
void fn_1_12E68(M702_CHARMOT *begin, M702_CHARMOT *end, M702_CHARMOTFUNC *func);
void fn_1_12EE0(M702_VECTOR *vec, M702_CHARMOT *pos, s32 num, M702_CHARMOT *value);

extern char *lbl_1_data_E34[];

void *lbl_1_data_5A8[8] = { NULL, NULL, NULL, NULL, fn_1_12388, fn_1_12380, fn_1_120A8, fn_1_12320 };

M702_CAMMOTION *fn_1_12010(M702_CAMMOTION *cam, u32 dataNum, u16 camBit)
{
    cam->model.id = -1;
    fn_1_18D44(&cam->listener, 1002);
    cam->vtbl = lbl_1_data_5A8;
    cam->listener.vtbl = &lbl_1_data_5A8[2];
    cam->motion = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_12138(cam, camBit);
    fn_1_1CEC0(&cam->model, 0x40000002);
    return cam;
}

M702_CAMMOTION *fn_1_120A8(M702_CAMMOTION *cam, s16 del)
{
    if (cam) {
        cam->vtbl = lbl_1_data_5A8;
        cam->listener.vtbl = &lbl_1_data_5A8[2];
        Hu3DMotionKill(cam->motion);
        fn_1_18E20(&cam->listener, 0);
        if (cam) {
            fn_1_1CE78(&cam->model, -1);
        }
        if (del > 0) {
            fn_1_F4B0(cam);
        }
    }
    return cam;
}

void fn_1_12138(M702_CAMMOTION *cam, u16 camBit)
{
    fn_1_1CE78(&cam->model, Hu3DModelCameraCreate(cam->motion, camBit));
    Hu3DCameraMotionStart(cam->model.id, camBit);
    fn_1_1D254(&cam->model, 0);
    fn_1_1E01C(&cam->model, 1.0f, 1);
}

void fn_1_121C4(M702_CAMMOTION *cam, u16 camBit)
{
    if (fn_1_12274(cam)) {
        Hu3DCameraMotionOn(cam->model.id, camBit);
    }
}

void fn_1_12220(M702_CAMMOTION *cam)
{
    if (fn_1_12274(cam)) {
        Hu3DCameraMotionOff(cam->model.id);
    }
}

u8 fn_1_12274(M702_CAMMOTION *cam)
{
    return cam->model.id != -1;
}

/* Playback position from 0 to 1. */
float fn_1_122A8(M702_CAMMOTION *cam)
{
    float max;
    if (cam->model.id == -1) {
        return 0.0f;
    }
    max = fn_1_1DF80(&cam->model);
    return fn_1_1DE94(&cam->model) / max;
}

/* Frees the camera model once the motion has ended. */
void fn_1_12320(M702_CAMMOTION *cam)
{
    if (cam->model.id != -1 && fn_1_1E1C4(&cam->model)) {
        fn_1_1CE78(&cam->model, -1);
    }
}

void fn_1_12380(M702_LISTENER *listener)
{
    fn_1_12320((M702_CAMMOTION *)((u8 *)listener - 4));
}

M702_CAMMOTION *fn_1_12388(M702_LISTENER *listener, s16 del)
{
    return fn_1_120A8((M702_CAMMOTION *)((u8 *)listener - 4), del);
}

M702_MODEL *fn_1_12390(M702_MODEL *model, s16 del)
{
    if (model) {
        fn_1_1CE78(model, -1);
        if (del > 0) {
            fn_1_F4B0(model);
        }
    }
    return model;
}

M702_CHARMODEL *fn_1_123E8(M702_CHARMODEL *chr, s32 charNo, s32 type)
{
    fn_1_1CC00(&chr->model, charNo, type);
    chr->charNo = charNo;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    CharMotionDataClose(chr->charNo);
    return chr;
}

M702_VECTOR *fn_1_12474(M702_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_13518(vec, 0);
        }
        if (del > 0) {
            fn_1_F4B0(vec);
        }
    }
    return vec;
}

M702_VECTOR *fn_1_124D4(M702_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_13518(vec, 0);
        if (del > 0) {
            fn_1_F4B0(vec);
        }
    }
    return vec;
}

M702_MODEL *fn_1_1252C(M702_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            fn_1_1CE78(model, -1);
        }
        if (del > 0) {
            fn_1_F4B0(model);
        }
    }
    return model;
}

M702_CHARMODEL *fn_1_1258C(M702_CHARMODEL *chr)
{
    chr->model.id = -1;
    chr->charNo = -1;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    return chr;
}

M702_CHARMODEL *fn_1_125E4(M702_CHARMODEL *chr, s16 del)
{
    if (chr) {
        M702_CHARMOTFUNC func;
        func.func = CharMotionKill;
        func.charNo = chr->charNo;
        fn_1_12E68(chr->motions.data, (M702_CHARMOT *)chr->motions.data + chr->motions.size, &func);
        CharMotionDataClose(chr->charNo);
        if (&chr->motions && &chr->motions) {
            fn_1_13518(&chr->motions, 0);
        }
        if (chr && chr) {
            fn_1_1CE78(&chr->model, -1);
        }
        if (del > 0) {
            fn_1_F4B0(chr);
        }
    }
    return chr;
}

void fn_1_126F8(M702_CHARMODEL *chr, s16 id, s32 charNo)
{
    fn_1_1CE78(&chr->model, id);
    chr->charNo = charNo;
}

static inline s16 M702_CharMotAdd(M702_CHARMODEL *chr, u32 dataNum)
{
    s16 motId = CharMotionCreate(chr->charNo, dataNum);
    M702_CHARMOT entry;
    entry.dataNum = dataNum;
    entry.motId = motId;
    fn_1_12EE0(&chr->motions, (M702_CHARMOT *)chr->motions.data + chr->motions.size, 1, &entry);
    CharMotionDataClose(chr->charNo);
    return motId;
}

void fn_1_1273C(M702_CHARMODEL *chr, u32 dataNum)
{
    M702_CharMotAdd(chr, dataNum);
}

void fn_1_127CC(M702_CHARMODEL *chr, u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    u32 *p;
    for (p = dataNum; p != end; p++) {
        M702_CharMotAdd(chr, *p);
    }
}

void fn_1_12884(M702_CHARMODEL *chr, u32 dataNum, u32 attr)
{
    s16 cur;
    s16 motId;
    if (CharMotionEndCheck(chr->charNo)) {
        cur = -1;
    }
    else {
        cur = Hu3DMotionIDGet(chr->model.id);
    }
    motId = fn_1_12CD4(chr, dataNum);
    if (motId != cur) {
        CharMotionSet(chr->charNo, motId);
        fn_1_1CEF8(&chr->model, (0x40000007 & ~attr) | 0x40000000);
        fn_1_1CEC0(&chr->model, attr & 0x40000007);
    }
}

void fn_1_12954(M702_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr)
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
    motId = fn_1_12CD4(chr, dataNum);
    if (motId != cur) {
        CharModelAttrSet(chr->charNo, 0x40000002);
        CharMotionShiftSet(chr->charNo, motId, shift, start, attr);
    }
}

void fn_1_12A44(M702_CHARMODEL *chr, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_12CD4(chr, dataNum), attr);
}

void fn_1_12A80(M702_CHARMODEL *chr, float time)
{
    CharMotionTimeSet(chr->charNo, time);
}

float fn_1_12ABC(M702_CHARMODEL *chr)
{
    if (CharMotionShiftIDGet(chr->charNo) >= 0) {
        return CharMotionShiftTimeGet(chr->charNo) - 1.0f;
    }
    return CharMotionTimeGet(chr->charNo);
}

float fn_1_12B28(M702_CHARMODEL *chr)
{
    return CharMotionMaxTimeGet(chr->charNo);
}

u8 fn_1_12B5C(M702_CHARMODEL *chr)
{
    return CharMotionEndCheck(chr->charNo) != 0;
}

u32 fn_1_12BA0(M702_CHARMODEL *chr)
{
    return (u32)(s32)(s16)CharMotionShiftIDGet(chr->charNo) >> 31;
}

void fn_1_12BDC(M702_CHARMODEL *chr, u32 dataNum)
{
    s16 id = chr->model.id;
    Hu3DMotionOverlaySet(id, fn_1_12CD4(chr, dataNum));
}

void fn_1_12C30(M702_CHARMODEL *chr)
{
    CharModelAttrReset(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 1);
}

void fn_1_12C78(M702_CHARMODEL *chr)
{
    CharModelAttrSet(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 0);
}

u8 fn_1_12CC0(M702_CHARMOT *entry, u32 dataNum)
{
    return entry->dataNum == dataNum;
}

/* Motion id for a data number, loading it the first time it is asked for. */
s16 fn_1_12CD4(M702_CHARMODEL *chr, u32 dataNum)
{
    M702_CHARMOT *begin = chr->motions.data;
    M702_CHARMOT *end = begin + chr->motions.size;
    M702_CHARMOT *it;
    for (it = begin; it != end; it++) {
        if (fn_1_12CC0(it, dataNum)) {
            break;
        }
    }
    if (it == end) {
        printf("****** Requested %s is not registered.\n", lbl_1_data_E34[dataNum & 0xFFFF]);
        M702_CharMotAdd(chr, dataNum);
        return ((M702_CHARMOT *)chr->motions.data)[chr->motions.size - 1].motId;
    }
    return it->motId;
}

void fn_1_12E68(M702_CHARMOT *begin, M702_CHARMOT *end, M702_CHARMOTFUNC *func)
{
    for (; begin != end; begin++) {
        func->func(func->charNo, begin->motId);
    }
}

void fn_1_12EE0(M702_VECTOR *vec, M702_CHARMOT *pos, s32 num, M702_CHARMOT *value)
{
    M702_VectorInsert(vec, pos, num, value, sizeof(M702_CHARMOT), 0x1FFFFFFF);
}

void *fn_1_13518(M702_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_135A4(vec);
        if (vec->data) {
            fn_1_F4B0(vec->data);
        }
        if (del > 0) {
            fn_1_F4B0(vec);
        }
    }
    return vec;
}

void fn_1_135A4(M702_VECTOR *vec)
{
    vec->size = 0;
}
