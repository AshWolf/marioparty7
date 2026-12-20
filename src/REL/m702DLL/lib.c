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
