#include "REL/m756DLL.h"
#include "REL/m756DLL_vec.h"

/* ---- 3D sound (no RCS Id: the end of the game's own files) ---- */

M756_PANINFO lbl_1_data_480[16] = { { 48, 80, 1.2f } };
M756_VOLINFO lbl_1_data_540 = { 32, 110, 20000.0f, 100.0f };

static inline HU3D_CAMERA *M756_CameraGet(u16 mask)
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

static inline M756_PANINFO *M756_PanInfoGet(u16 mask)
{
    s32 i;
    M756_PANINFO *info = lbl_1_data_480;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            return info;
        }
    }
    return lbl_1_data_480;
}

static inline s32 M756_VolumeCalc(float dist)
{
    M756_VOLINFO *vol = &lbl_1_data_540;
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

static inline void M756_PanSet(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    s32 i;
    M756_PANINFO *info = lbl_1_data_480;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            info->panMin = panMin;
            info->panMax = panMax;
            info->aspect = aspect;
        }
    }
}

static inline float M756_Project(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M756_PANINFO *info)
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

static inline s16 M756_PanCalc(HuVecF *screen, M756_PANINFO *info)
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

static inline float M756_CameraDist(u16 mask, HuVecF *pos)
{
    HU3D_CAMERA *cam = M756_CameraGet(mask);
    HuVecF dir;
    PSVECSubtract(&cam->pos, pos, &dir);
    return PSVECMag(&dir);
}

/* Pan of a 3D position as seen from the first camera in mask. */
static inline s16 M756_PanGet(u16 mask, HuVecF *pos)
{
    M756_PANINFO *info = M756_PanInfoGet(mask);
    HU3D_CAMERA *cam = M756_CameraGet(mask);
    HuVecF screen;
    M756_Project(pos, &screen, cam, info);
    return M756_PanCalc(&screen, info);
}

HU3D_CAMERA *fn_1_DD64(u16 mask)
{
    return M756_CameraGet(mask);
}

M756_PANINFO *fn_1_DDC8(u16 mask)
{
    return M756_PanInfoGet(mask);
}

float fn_1_DE2C(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M756_PANINFO *info)
{
    return M756_Project(pos, out, cam, info);
}

s32 fn_1_DF80(float dist)
{
    return M756_VolumeCalc(dist);
}

s16 fn_1_E074(HuVecF *screen, M756_PANINFO *info)
{
    return M756_PanCalc(screen, info);
}

s32 fn_1_E164(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_E18C(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_E1B4(s32 volMin, s32 volMax, float distNear, float distFar)
{
    M756_VOLINFO *vol = &lbl_1_data_540;
    vol->volMin = volMin;
    vol->volMax = volMax;
    vol->distNear = distNear;
    vol->distFar = distFar;
}

void fn_1_E1E0(void) { }

void fn_1_E1E4(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    M756_PanSet(mask, panMin, panMax, aspect);
}

void fn_1_E244(s32 layout)
{
    switch (layout) {
        case 0:
            M756_PanSet(1, 48, 80, 1.2f);
            break;
        case 1:
            M756_PanSet(3, 48, 80, 2.4f);
            break;
        case 2:
            M756_PanSet(1, 48, 64, 0.6f);
            M756_PanSet(2, 64, 80, 0.6f);
            break;
        case 3:
            M756_PanSet(5, 48, 64, 1.2f);
            M756_PanSet(10, 64, 80, 1.2f);
            break;
        case 4:
            M756_PanSet(1, 48, 56, 0.3f);
            M756_PanSet(2, 56, 64, 0.3f);
            M756_PanSet(4, 64, 72, 0.3f);
            M756_PanSet(8, 72, 80, 0.3f);
            break;
    }
}

s32 fn_1_E66C(u16 camMask, HuVecF *pos)
{
    return M756_VolumeCalc(M756_CameraDist(camMask, pos));
}

s16 fn_1_E7F0(u16 mask, HuVecF *pos)
{
    return M756_PanGet(mask, pos);
}

void fn_1_EA88(u16 mask, HuVecF *pos, s32 *vol, s32 *pan)
{
    M756_PANINFO *info = M756_PanInfoGet(mask);
    HU3D_CAMERA *cam = M756_CameraGet(mask);
    HuVecF screen;
    float dist = M756_Project(pos, &screen, cam, info);
    *vol = (s16)M756_VolumeCalc(dist);
    *pan = M756_PanCalc(&screen, info);
}

s32 fn_1_EE68(u16 mask, s32 seId, HuVecF *pos)
{
    return HuAudFXPlayPan(seId, M756_PanGet(mask, pos));
}

void fn_1_F128(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    HuAudFXPlayDelayPan(seId, M756_PanGet(mask, pos), delay);
}

s32 fn_1_F3F0(u16 mask, s32 seId, HuVecF *pos)
{
    M756_PANINFO *info = M756_PanInfoGet(mask);
    HU3D_CAMERA *cam = M756_CameraGet(mask);
    HuVecF screen;
    float dist = M756_Project(pos, &screen, cam, info);
    s32 vol = M756_VolumeCalc(dist);
    return HuAudFXPlayVolPan(seId, vol, M756_PanCalc(&screen, info));
}

void fn_1_F7E8(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    M756_PANINFO *info = M756_PanInfoGet(mask);
    HU3D_CAMERA *cam = M756_CameraGet(mask);
    HuVecF screen;
    float dist = M756_Project(pos, &screen, cam, info);
    s32 vol = M756_VolumeCalc(dist);
    HuAudFXPlayDelayVolPan(seId, vol, M756_PanCalc(&screen, info), delay);
}

s16 fn_1_FBE8(u16 mask, s32 seNo, HuVecF *pos)
{
    s16 pan = M756_PanGet(mask, pos);
    HuAudFXPanning(seNo, pan);
    return pan;
}

void fn_1_FEB8(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M756_PanGet(mask, pos));
}

BOOL fn_1_10178(u16 mask, s32 seNo, HuVecF *pos)
{
    return HuAudFXVolSet(seNo, M756_VolumeCalc(M756_CameraDist(mask, pos))) == 0;
}

void fn_1_10318(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoiceVolSet(charNo, M756_VolumeCalc(M756_CameraDist(mask, pos)));
}

void fn_1_104B0(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M756_PanGet(mask, pos));
    CharModelVoiceVolSet(charNo, M756_VolumeCalc(M756_CameraDist(mask, pos)));
}

BOOL fn_1_108FC(s32 seNo, s16 pitch)
{
    return HuAudFXPitchSet(seNo, pitch) == 0;
}

/* ---- Sprite animation cache: std::map<u32 dataNum, ANIMDATA *> ---- */

M756_TREE *lbl_1_bss_380;

#define M756_TREE_PARENT(node) ((M756_TREENODE *)((node)->parentColor & ~1))
#define M756_TREE_RED(node) ((node)->parentColor & 1)
#define M756_TREE_END(tree) ((M756_TREENODE *)&(tree)->root)

static inline M756_TREE *M756_AnimCacheCreate(void)
{
    M756_TREE *tree = lbl_1_bss_380;
    if (tree == NULL) {
        tree = fn_1_12208(sizeof(M756_TREE));
        if (tree) {
            u8 comp;
            u8 alloc;
            lbl_1_bss_380 = tree;
            fn_1_116E0(tree, &comp, &alloc);
        }
    }
    return tree;
}

static inline void M756_TreeClear(M756_TREE *tree)
{
    if (tree && tree->root) {
        fn_1_11274(tree, tree->root);
    }
}

static inline ANIMDATA *M756_AnimCacheGet(u32 dataNum)
{
    M756_TREE *tree = lbl_1_bss_380;
    M756_TREENODE *it;
    ANIMDATA *anim;
    fn_1_11168(&it, tree, &dataNum);
    if (it != M756_TREE_END(tree)) {
        return it->value;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_11040(tree, &dataNum)->value = anim;
    HuSprAnimLock(anim);
    return anim;
}

static const s32 lbl_1_rodata_38C = 0;

static const s32 lbl_1_rodata_388 = 0;

static const s32 lbl_1_rodata_384 = 0;

static const s32 lbl_1_rodata_380 = 0;

M756_TREE *fn_1_10934(void)
{
    return M756_AnimCacheCreate();
}

M756_TREE *fn_1_109B4(M756_TREE *tree, s16 del)
{
    if (tree) {
        M756_TreeClear(tree);
        if (del > 0) {
            fn_1_12308(tree);
        }
    }
    return tree;
}

void fn_1_10A38(void)
{
    M756_TREE *tree = lbl_1_bss_380;
    if (tree) {
        M756_TreeClear(tree);
        if (tree) {
            lbl_1_bss_380 = NULL;
        }
        fn_1_12308(tree);
    }
}

ANIMDATA *fn_1_10AD4(u32 dataNum)
{
    return M756_AnimCacheGet(dataNum);
}

M756_TREE *fn_1_10B94(void)
{
    return M756_AnimCacheCreate();
}

void fn_1_10C14(void)
{
    M756_TREE *tree = lbl_1_bss_380;
    if (tree) {
        M756_TreeClear(tree);
        if (tree) {
            lbl_1_bss_380 = NULL;
        }
        fn_1_12308(tree);
    }
}

void fn_1_10CB0(u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    while (dataNum != end) {
        M756_AnimCacheGet(*dataNum++);
    }
}

ANIMDATA *fn_1_10DA0(u32 dataNum)
{
    return M756_AnimCacheGet(dataNum);
}

void fn_1_10E7C(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT)
{
    ANIMDATA *anim = M756_AnimCacheGet(dataNum);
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

M756_TREE *fn_1_10FC4(M756_TREE *tree, s16 del)
{
    if (tree) {
        M756_TreeClear(tree);
        if (del > 0) {
            fn_1_12308(tree);
        }
    }
    return tree;
}

/* operator[]: find the key or insert it with a NULL value. */
M756_TREEPAIR *fn_1_11040(M756_TREE *tree, u32 *key)
{
    M756_TREENODE *found = NULL;
    M756_TREENODE *parent = M756_TREE_END(tree);
    M756_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M756_TREEPAIR pair;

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
        return (M756_TREEPAIR *)&fn_1_11720(tree, parent, left, leftmost, &pair)->key;
    }
    return (M756_TREEPAIR *)&found->key;
}

/* find(): lower bound, then end() unless the keys are equal. */
void fn_1_11168(M756_TREENODE **result, M756_TREE *tree, u32 *key)
{
    M756_TREENODE *node = tree->root;
    M756_TREENODE *lower = M756_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M756_TREE_END(tree) || *key < lower->key) {
        *result = M756_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

void fn_1_11EB8(M756_TREE *tree);

/* Destroys a subtree (the target inlines two levels of the recursion). */
void fn_1_11274(M756_TREE *tree, M756_TREENODE *node)
{
    if (node->left) {
        fn_1_11274(tree, node->left);
    }
    if (node->right) {
        fn_1_11274(tree, node->right);
    }
    fn_1_11EE4(fn_1_116DC(tree), &node->key);
    fn_1_11EBC(fn_1_116D4(tree), node, 1);
}

void *fn_1_116D4(M756_TREE *tree)
{
    return &tree->root;
}

void *fn_1_116DC(M756_TREE *tree)
{
    return tree;
}

M756_TREE *fn_1_116E0(M756_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M756_TREE_END(tree);
    return tree;
}

M756_TREENODE *fn_1_11720(M756_TREE *tree, M756_TREENODE *parent, u8 left, u8 leftmost, M756_TREEPAIR *pair)
{
    M756_TREENODE *node;
    if (tree->size > (u32)-2) {
        fprintf(M756_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_12208(sizeof(M756_TREENODE));
    if (node == NULL) {
        fprintf(M756_STDERR, "Memory allocation failure");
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
    fn_1_11888(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* Red-black rebalance after an insert. */
void fn_1_11888(M756_TREENODE *x, M756_TREENODE *root)
{
    M756_TREENODE *y;
    x->parentColor |= 1;
    while (x != root && M756_TREE_RED(M756_TREE_PARENT(x))) {
        M756_TREENODE *parent = M756_TREE_PARENT(x);
        M756_TREENODE *grand = M756_TREE_PARENT(parent);
        if (parent == grand->left) {
            y = grand->right;
            if (y && M756_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->right) {
                    x = parent;
                    fn_1_11D90(x, &root);
                }
                M756_TREE_PARENT(x)->parentColor &= ~1;
                M756_TREE_PARENT(M756_TREE_PARENT(x))->parentColor |= 1;
                fn_1_11CC8(M756_TREE_PARENT(M756_TREE_PARENT(x)), &root);
            }
        }
        else {
            y = grand->left;
            if (y && M756_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->left) {
                    x = parent;
                    fn_1_11CC8(x, &root);
                }
                M756_TREE_PARENT(x)->parentColor &= ~1;
                M756_TREE_PARENT(M756_TREE_PARENT(x))->parentColor |= 1;
                fn_1_11D90(M756_TREE_PARENT(M756_TREE_PARENT(x)), &root);
            }
        }
    }
    root->parentColor &= ~1;
}

/* Rotate right. */
void fn_1_11CC8(M756_TREENODE *x, M756_TREENODE **root)
{
    M756_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M756_TREE_PARENT(x)->left) {
        M756_TREE_PARENT(x)->left = y;
    }
    else {
        M756_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* Rotate left. */
void fn_1_11D90(M756_TREENODE *x, M756_TREENODE **root)
{
    M756_TREENODE *y = x->right;
    if (*root == x) {
        *root = y;
    }
    x->right = y->left;
    if (y->left) {
        y->left->parentColor = (u32)x | (y->left->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M756_TREE_PARENT(x)->left) {
        M756_TREE_PARENT(x)->left = y;
    }
    else {
        M756_TREE_PARENT(x)->right = y;
    }
    y->left = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

M756_TREE *fn_1_11E58(M756_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_380 = NULL;
        if (del > 0) {
            fn_1_12308(tree);
        }
    }
    return tree;
}

void fn_1_11EB4(void *alloc) { }

void fn_1_11EB8(M756_TREE *tree) { }

void fn_1_11EBC(void *alloc, M756_TREENODE *node, s32 num)
{
    fn_1_12308(node);
}

void fn_1_11EE4(void *alloc, void *pair) { }

/* ---- heap.cpp ---- */

const s32 lbl_1_rodata_900 = 0xC0000; /* heap size */
const s32 lbl_1_rodata_908 = 1; /* heap kind */

M756_MEMMAN *lbl_1_bss_388;

static inline void *M756_HeapAlloc(s32 size)
{
    void *ptr;
    switch (lbl_1_rodata_908) {
        case 0:
            ptr = HuMemDirectMallocNum(HEAP_HEAP, size, 0x10000000);
            break;
        default:
            ptr = HuMemDirectMallocNum(HEAP_MODEL, size, 0x10000000);
            break;
    }
    return ptr;
}

void *fn_1_11EE8(s32 size)
{
    return M756_HeapAlloc(size);
}

void fn_1_11F6C(void)
{
    if (lbl_1_bss_388 == NULL) {
        s32 size = lbl_1_rodata_900;
        lbl_1_bss_388 = fn_1_12464(M756_HeapAlloc(size), size);
    }
}

/* __register_global_object */
M756_DTORLINK *lbl_1_bss_390;

void fn_1_12038(void *obj, void (*dtor)(void *, s32), M756_DTORLINK *link)
{
    link->next = lbl_1_bss_390;
    link->dtor = dtor;
    link->obj = obj;
    lbl_1_bss_390 = link;
}

/* __destroy_global_chain */
void fn_1_12060(void)
{
    M756_DTORLINK *link;
    while ((link = lbl_1_bss_390) != NULL) {
        lbl_1_bss_390 = link->next;
        link->dtor(link->obj, -1);
    }
}

/* ---- MSL pointer-to-member runtime (ptmf), as in m717 sub6 ---- */
#ifdef __MWERKS__
/* __ptmf_test: nonzero if the member pointer is set. */
asm s32 fn_1_120C0(register void *ptmf)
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
asm s32 fn_1_120F0(register void *a, register void *b)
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
asm void fn_1_1212C(void)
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
asm void fn_1_12160(void)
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
asm void fn_1_12194(void)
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
asm void fn_1_121BC(void)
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
asm void *fn_1_121E4(register s32 offset, register void *src, register void *dst)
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

void *fn_1_12208(u32 size)
{
    void *ptr;
    if (lbl_1_bss_388 == NULL) {
        fn_1_11F6C();
    }
    ptr = fn_1_12654(lbl_1_bss_388, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void *fn_1_12288(u32 size)
{
    void *ptr;
    if (lbl_1_bss_388 == NULL) {
        fn_1_11F6C();
    }
    ptr = fn_1_12654(lbl_1_bss_388, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void fn_1_12308(void *ptr)
{
    if (!lbl_1_bss_388) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_124B4(lbl_1_bss_388, ptr);
}

void fn_1_1236C(void *ptr)
{
    if (!lbl_1_bss_388) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_124B4(lbl_1_bss_388, ptr);
}

/* ---- heap.cpp: the block allocator ---- */

/* Takes size bytes from a free block, splitting it when 32 bytes or more are left. */
void *fn_1_123D0(M756_MEMMAN *man, M756_MEMBLOCK *block, s32 size)
{
    M756_MEMBLOCK *rest;
    s32 restSize;
    if (block == NULL) {
        return NULL;
    }
    restSize = block->size - size;
    if (restSize < 32) {
        block->size = -block->size;
        return block + 1;
    }
    rest = (M756_MEMBLOCK *)((u8 *)block + size);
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

M756_MEMMAN *fn_1_12464(void *buf, s32 size)
{
    M756_MEMMAN *man = buf;
    fn_1_125DC(man, man + 1, size - sizeof(M756_MEMMAN));
    return man;
}

void fn_1_124B4(M756_MEMMAN *man, void *ptr)
{
    M756_MEMBLOCK *block;
    M756_MEMBLOCK *next;
    M756_MEMBLOCK *prev;
    if (ptr == NULL) {
        return;
    }
    block = (M756_MEMBLOCK *)ptr - 1;
    block->size = -block->size;
    block->freeNext = man->freeList;
    man->freeList = block;
    next = block->next;
    if (next->size > 0 && next > block) {
        block->size += next->size;
        block->next = next->next;
        next->next->prev = block;
        fn_1_12598(man, next);
    }
    prev = block->prev;
    if (prev->size > 0 && prev < block) {
        prev->size += block->size;
        prev->next = block->next;
        prev->next->prev = prev;
        fn_1_12598(man, block);
    }
}

/* Unlinks a block from the free list. */
void fn_1_12598(M756_MEMMAN *man, M756_MEMBLOCK *block)
{
    M756_MEMBLOCK **link;
    man->freeNum--;
    for (link = &man->freeList; *link != block; link = &(*link)->freeNext) { }
    *link = block->freeNext;
}

void fn_1_125DC(M756_MEMMAN *man, void *start, s32 size)
{
    M756_MEMBLOCK *first = (M756_MEMBLOCK *)(((u32)start + 31) & ~31);
    size = (size - ((u32)first - (u32)start)) & ~31;
    man->freeList = first;
    man->freeNum = 1;
    man->first = first;
    first->next = first;
    first->prev = first;
    first->size = size;
    first->freeNext = NULL;
}

void *fn_1_12654(M756_MEMMAN *man, u32 size)
{
    size = ((size + 31) & ~31) + sizeof(M756_MEMBLOCK);
    return fn_1_123D0(man, fn_1_126BC(man, size), size);
}

/* First fit: removes and returns the first free block of at least size bytes. */
M756_MEMBLOCK *fn_1_126BC(M756_MEMMAN *man, u32 size)
{
    M756_MEMBLOCK **link = &man->freeList;
    while (*link) {
        M756_MEMBLOCK *block = *link;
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
void fn_1_12714(M756_CAMERA *cam, float pitch, float yaw)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    Mtx pitchMtx;
    Mtx yawMtx;

    fn_1_12AF8(cam, &right, &up, &back);
    PSMTXRotAxisRad(pitchMtx, &right, 0.017453292f * pitch);
    PSMTXRotRad(yawMtx, 'Y', 0.017453292f * yaw);
    PSMTXConcat(pitchMtx, yawMtx, rot);
    PSMTXMultVecSR(rot, &back, &back);
    PSMTXMultVecSR(rot, &up, &cam->up);
    PSVECSubtract(&cam->pos, &back, &cam->target);
}

/* Sets the pitch (degrees) about the camera's right axis. */
void fn_1_127D8(M756_CAMERA *cam, float pitch)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    float xx, zz;
    float len;

    fn_1_12AF8(cam, &right, &up, &back);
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
void fn_1_12A30(M756_CAMERA *cam, float roll)
{
    HuVecF dir;
    Mtx rot;
    PSVECSubtract(&cam->target, &cam->pos, &dir);
    PSMTXRotAxisRad(rot, &dir, 0.017453292f * roll);
    PSMTXMultVec(rot, &cam->up, &cam->up);
}

/* Levels the camera: up becomes perpendicular to the right axis in the horizontal plane. */
void fn_1_12A9C(M756_CAMERA *cam)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    fn_1_12AF8(cam, &right, &up, &back);
    right.y = 0.0f;
    PSVECCrossProduct(&back, &right, &cam->up);
}

void fn_1_12AF8(M756_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back)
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

void fn_1_12BA0(M756_CAMERA *cam, Mtx out)
{
    C_MTXLookAt(out, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(out, out);
}

/* Moves the camera by a vector given in view space. */
void fn_1_12BF4(M756_CAMERA *cam, HuVecF *ofs)
{
    Mtx m;
    HuVecF world;
    C_MTXLookAt(m, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(m, m);
    PSMTXMultVecSR(m, ofs, &world);
    fn_1_12C5C(cam, &world);
}

void fn_1_12C5C(M756_CAMERA *cam, HuVecF *ofs)
{
    PSVECAdd(ofs, &cam->target, &cam->target);
    PSVECAdd(ofs, &cam->pos, &cam->pos);
}

void fn_1_12CB0(M756_CAMERA *cam)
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
void fn_1_12D44(M756_CAMERA *cam, HuVecF *pos)
{
    HuVecF ofs;
    PSVECSubtract(pos, &cam->pos, &ofs);
    cam->pos.x = pos->x;
    cam->pos.y = pos->y;
    cam->pos.z = pos->z;
    PSVECAdd(&cam->target, &ofs, &cam->target);
}

/* Moves the camera to the point t of the way from a to b, keeping the view direction. */
void fn_1_12DB0(M756_CAMERA *cam, HuVecF *a, HuVecF *b, float t)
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

void fn_1_12E68(M756_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosSetV(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_12EA8(M756_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_12EE8(M756_CAMERA *cam)
{
    Hu3DShadowPosSet(&cam->pos, &cam->up, &cam->target);
}

/* ---- camera_ut0.cpp ---- */

static inline void M756_CamFitInit(M756_CAMFIT *fit)
{
    fit->pts.cap = 0;
    fit->pts.size = 0;
    fit->pts.data = NULL;
    fit->rad.cap = 0;
    fit->rad.size = 0;
    fit->rad.data = NULL;
}

static inline void M756_CamFitKill(M756_CAMFIT *fit)
{
    if (fit->rad.data) {
        fn_1_12308(fit->rad.data);
    }
    fn_1_14B4C(&fit->pts, 0);
}

/* Moves cam so that every target sphere fits in the view; returns the distance. */
float fn_1_12F20(M756_CAMERA *cam, M756_FITVIEW *view, M756_VECTOR *targets)
{
    M756_CAMFIT fit;
    float dist;
    M756_CamFitInit(&fit);
    fn_1_13314(&fit, cam, view, targets);
    dist = fit.dist;
    M756_CamFitKill(&fit);
    return dist;
}

M756_CAMFIT *fn_1_12FEC(M756_CAMFIT *fit, s16 del)
{
    if (fit) {
        if (&fit->rad && &fit->rad && &fit->rad && fit->rad.data) {
            fn_1_12308(fit->rad.data);
        }
        if (&fit->pts && &fit->pts) {
            fn_1_14B4C(&fit->pts, 0);
        }
        if (del > 0) {
            fn_1_12308(fit);
        }
    }
    return fit;
}

M756_VECTOR *fn_1_130B8(M756_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_12308(vec->data);
        }
        if (del > 0) {
            fn_1_12308(vec);
        }
    }
    return vec;
}

M756_VECTOR *fn_1_1314C(M756_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_12308(vec->data);
        }
        if (del > 0) {
            fn_1_12308(vec);
        }
    }
    return vec;
}

/* As fn_1_12F20 for one target. */
float fn_1_131D8(M756_CAMERA *cam, M756_FITVIEW *view, M756_FITTARGET *target)
{
    M756_VECTOR targets;
    M756_CAMFIT fit;
    float dist;
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_140AC(&targets, 1, &target);
    M756_CamFitInit(&fit);
    fn_1_13314(&fit, cam, view, &targets);
    dist = fit.dist;
    M756_CamFitKill(&fit);
    if (targets.data) {
        fn_1_12308(targets.data);
    }
    return dist;
}

void fn_1_13314(M756_CAMFIT *fit, M756_CAMERA *cam, M756_FITVIEW *view, M756_VECTOR *targets)
{
    if (fn_1_133A4(fit, cam, targets) > 0) {
        fn_1_1356C(fit, view);
        fn_1_1370C(fit);
        fn_1_139E4(fit);
        fn_1_13AB8(fit, view);
        fn_1_13DC8(fit, cam);
    }
}

/* Collects the targets with a radius, in view space. */
s32 fn_1_133A4(M756_CAMFIT *fit, M756_CAMERA *cam, M756_VECTOR *targets)
{
    s32 num = targets->size;
    s32 i;
    if (num <= 0) {
        return 0;
    }
    C_MTXLookAt(fit->view, &cam->pos, &cam->up, &cam->target);
    fn_1_14AF0(&fit->pts);
    fit->rad.size = 0;
    fn_1_148CC(&fit->pts, num);
    fn_1_141A4(&fit->rad, num);
    for (i = 0; i < num; i++) {
        M756_FITTARGET *target = ((M756_FITTARGET **)targets->data)[i];
        float radius = target->radius;
        if (!(radius <= 0.0f)) {
            fn_1_142D8(&fit->pts, (HuVecF *)fit->pts.data + fit->pts.size, 1, &target->pos);
            fn_1_5858(&fit->rad, (u32 *)fit->rad.data + fit->rad.size, 1, (u32 *)&radius);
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

void fn_1_1356C(M756_CAMFIT *fit, M756_FITVIEW *view)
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
void fn_1_1370C(M756_CAMFIT *fit)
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

void fn_1_139E4(M756_CAMFIT *fit)
{
    fit->halfW = (fit->maxX - fit->minX) * 0.5f / fit->scaleX;
    fit->halfH = (fit->maxY - fit->minY) * 0.5f / fit->scaleY;
    fit->dist = (fit->halfW > fit->halfH) ? fit->halfW : fit->halfH;
}

/* Widens the bounds to the view's aspect ratio and adds the margins. */
void fn_1_13AB8(M756_CAMFIT *fit, M756_FITVIEW *view)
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

void fn_1_13DC8(M756_CAMFIT *fit, M756_CAMERA *cam)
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

void fn_1_13E90(M756_FITVIEW *view)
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
void fn_1_13F24(M756_FITVIEW *view, u16 bit)
{
    float fov;
    float near;
    float far;
    Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
    Hu3DCameraPerspectiveSet(bit, 57.29578f * view->fov, near, far, view->w / view->h);
}

/* Reads the fov of a Hu3D camera into the view (in radians). */
void fn_1_13F9C(M756_FITVIEW *view, u16 bit)
{
    float tmp;
    Hu3DCameraPerspectiveGet(bit, &view->fov, &tmp, &tmp);
    view->fov = 0.017453292f * view->fov;
}

M756_VECTOR *fn_1_13FF4(M756_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_14B4C(vec, 0);
        }
        if (del > 0) {
            fn_1_12308(vec);
        }
    }
    return vec;
}

M756_VECTOR *fn_1_14054(M756_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_14B4C(vec, 0);
        if (del > 0) {
            fn_1_12308(vec);
        }
    }
    return vec;
}

void fn_1_140AC(M756_VECTOR *vec, s32 num, void *value)
{
    if (num) {
        u32 *data;
        u32 n;
        if ((u32)num > 0x3FFFFFFF) {
            fprintf(M756_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_12208(num * 4);
        if (data == NULL) {
            fprintf(M756_STDERR, "Memory allocation failure");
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


void fn_1_141A4(M756_VECTOR *vec, u32 num)
{
    M756_VectorReserve(vec, num, 4, 0x3FFFFFFF);
}

void fn_1_142D8(M756_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    M756_VectorInsert(vec, pos, num, value, sizeof(HuVecF), 0x15555555);
}

void fn_1_148CC(M756_VECTOR *vec, u32 num)
{
    M756_VectorReserve(vec, num, sizeof(HuVecF), 0x15555555);
}

void fn_1_14AF0(M756_VECTOR *vec)
{
    vec->size = 0;
}

void *fn_1_14B4C(M756_VECTOR *vec, s16 del)
{
    if (vec) {
        vec->size = 0;
        if (vec->data) {
            fn_1_12308(vec->data);
        }
        if (del > 0) {
            fn_1_12308(vec);
        }
    }
    return vec;
}

/* ---- camera_ut1.cpp ---- */

static inline void M756_CamFromQuat(M756_CAMERA *cam, HuVecF *pos, Quaternion *rot)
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

void fn_1_14BF0(M756_CAMERA *cam, M756_CAMQUAT *src)
{
    M756_CamFromQuat(cam, &src->pos, &src->rot);
}

void fn_1_14C90(M756_CAMERA *cam, M756_CAMQUAT *dst)
{
    Mtx m;
    fn_1_12BA0(cam, m);
    dst->pos.x = cam->pos.x;
    dst->pos.y = cam->pos.y;
    dst->pos.z = cam->pos.z;
    C_QUATMtx(&dst->rot, m);
}

/* Blends two cameras given as position and orientation. */
void fn_1_14CF4(M756_CAMERA *cam, M756_CAMQUAT *a, M756_CAMQUAT *b, float t)
{
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    C_QUATSlerp(&a->rot, &b->rot, &rot, t);
    PSVECScale(&a->pos, &va, 1.0f - t);
    PSVECScale(&b->pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M756_CamFromQuat(cam, &pos, &rot);
}

/* Blends two look-at cameras. */
void fn_1_14E04(M756_CAMERA *cam, M756_CAMERA *a, M756_CAMERA *b, float t)
{
    Mtx m;
    M756_CAMQUAT qa;
    M756_CAMQUAT qb;
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    fn_1_12BA0(a, m);
    qa.pos.x = a->pos.x;
    qa.pos.y = a->pos.y;
    qa.pos.z = a->pos.z;
    C_QUATMtx(&qa.rot, m);
    fn_1_12BA0(b, m);
    qb.pos.x = b->pos.x;
    qb.pos.y = b->pos.y;
    qb.pos.z = b->pos.z;
    C_QUATMtx(&qb.rot, m);
    C_QUATSlerp(&qa.rot, &qb.rot, &rot, t);
    PSVECScale(&qa.pos, &va, 1.0f - t);
    PSVECScale(&qb.pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M756_CamFromQuat(cam, &pos, &rot);
}

/* ---- chara_motion.cpp ---- */

/* ---- tagged points (M756_TAGPT) ---- */
M756_TAGPT *lbl_1_bss_398;

M756_TAGPT *fn_1_14F74(M756_TAGPT *pt, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    fn_1_153DC(pt);
    pt->v[3] = 1.0f;
    return pt;
}

M756_TAGPT *fn_1_14FEC(M756_TAGPT *pt, M756_TAGPT *src)
{
    fn_1_15160(pt, src);
    fn_1_153DC(pt);
    return pt;
}

M756_TAGPT *fn_1_15030(M756_TAGPT *pt, float *v, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    pt->v[0] = v[0];
    pt->v[1] = v[1];
    pt->v[2] = v[2];
    pt->v[3] = v[3];
    fn_1_153DC(pt);
    return pt;
}

M756_TAGPT *fn_1_150C4(M756_TAGPT *pt, HuVecF *v, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    pt->v[0] = v->x;
    pt->v[1] = v->y;
    pt->v[2] = v->z;
    fn_1_153DC(pt);
    pt->v[3] = 1.0f;
    return pt;
}

void fn_1_15160(M756_TAGPT *pt, M756_TAGPT *src)
{
    pt->v[0] = src->v[0];
    pt->v[1] = src->v[1];
    pt->v[2] = src->v[2];
    pt->v[3] = src->v[3];
    pt->id = src->id;
    pt->flagA = src->flagA;
    pt->flagB = src->flagB;
}

void fn_1_151C8(M756_TAGPT *pt, float *v)
{
    pt->v[0] = v[0];
    pt->v[1] = v[1];
    pt->v[2] = v[2];
    pt->v[3] = v[3];
}

void fn_1_151EC(M756_TAGPT *pt, HuVecF *v)
{
    pt->v[0] = v->x;
    pt->v[1] = v->y;
    pt->v[2] = v->z;
}

M756_TAGPT *fn_1_15208(M756_TAGPT *pt, s16 del)
{
    if (pt != NULL) {
        fn_1_153FC(pt);
        if (del > 0) {
            fn_1_12308(pt);
        }
    }
    return pt;
}

/* Every point with flag A and this id, appended to out. */
void fn_1_1525C(M756_VECTOR *out, s32 id)
{
    M756_TAGPT *pt;
    for (pt = lbl_1_bss_398; pt != NULL; pt = pt->next) {
        if (pt->flagA && pt->id == id) {
            fn_1_5858(out, (u32 *)out->data + out->size, 1, (u32 *)&pt);
        }
    }
}

/* Every point with flag B and this id, appended to out. */
void fn_1_1531C(M756_VECTOR *out, s32 id)
{
    M756_TAGPT *pt;
    for (pt = lbl_1_bss_398; pt != NULL; pt = pt->next) {
        if (pt->flagB && pt->id == id) {
            fn_1_5858(out, (u32 *)out->data + out->size, 1, (u32 *)&pt);
        }
    }
}

void fn_1_153DC(M756_TAGPT *pt)
{
    pt->next = lbl_1_bss_398;
    lbl_1_bss_398 = pt;
}

void fn_1_153FC(M756_TAGPT *pt)
{
    M756_TAGPT **link = &lbl_1_bss_398;
    while (*link != pt) {
        link = &(*link)->next;
    }
    *link = pt->next;
}

void fn_1_15438(M756_TAGPT *pt, s32 id)
{
    pt->id = id;
}

void fn_1_15448(M756_TAGPT *pt)
{
    pt->flagA = 0;
}

void fn_1_1545C(M756_TAGPT *pt)
{
    pt->flagA = 1;
}

void fn_1_15470(M756_TAGPT *pt)
{
    pt->flagB = 0;
}

void fn_1_15484(M756_TAGPT *pt)
{
    pt->flagB = 1;
}

void *lbl_1_data_658[8] = { NULL, NULL, NULL, NULL, fn_1_15810, fn_1_15808, fn_1_15530, fn_1_157A8 };

M756_CAMMOTION *fn_1_15498(M756_CAMMOTION *cam, u32 dataNum, u16 camBit)
{
    cam->model.id = -1;
    fn_1_1AFB4(&cam->listener, 1002);
    cam->vtbl = lbl_1_data_658;
    cam->listener.vtbl = &lbl_1_data_658[2];
    cam->motion = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_155C0(cam, camBit);
    fn_1_1F340(&cam->model, 0x40000002);
    return cam;
}

M756_CAMMOTION *fn_1_15530(M756_CAMMOTION *cam, s16 del)
{
    if (cam) {
        cam->vtbl = lbl_1_data_658;
        cam->listener.vtbl = &lbl_1_data_658[2];
        Hu3DMotionKill(cam->motion);
        fn_1_1B090(&cam->listener, 0);
        if (cam) {
            fn_1_1F2F8(&cam->model, -1);
        }
        if (del > 0) {
            fn_1_12308(cam);
        }
    }
    return cam;
}

void fn_1_155C0(M756_CAMMOTION *cam, u16 camBit)
{
    fn_1_1F2F8(&cam->model, Hu3DModelCameraCreate(cam->motion, camBit));
    Hu3DCameraMotionStart(cam->model.id, camBit);
    fn_1_1F6D4(&cam->model, 0);
    fn_1_2049C(&cam->model, 1.0f, 1);
}

void fn_1_1564C(M756_CAMMOTION *cam, u16 camBit)
{
    if (fn_1_156FC(cam)) {
        Hu3DCameraMotionOn(cam->model.id, camBit);
    }
}

void fn_1_156A8(M756_CAMMOTION *cam)
{
    if (fn_1_156FC(cam)) {
        Hu3DCameraMotionOff(cam->model.id);
    }
}

u8 fn_1_156FC(M756_CAMMOTION *cam)
{
    return cam->model.id != -1;
}

/* Playback position from 0 to 1. */
float fn_1_15730(M756_CAMMOTION *cam)
{
    float max;
    if (cam->model.id == -1) {
        return 0.0f;
    }
    max = fn_1_20400(&cam->model);
    return fn_1_20314(&cam->model) / max;
}

/* Frees the camera model once the motion has ended. */
void fn_1_157A8(M756_CAMMOTION *cam)
{
    if (cam->model.id != -1 && fn_1_20644(&cam->model)) {
        fn_1_1F2F8(&cam->model, -1);
    }
}

#ifdef __MWERKS__
asm void fn_1_15808(M756_LISTENER *listener)
{
    nofralloc
    subi r3, r3, 4
    b fn_1_157A8
}
#else
void fn_1_15808(M756_LISTENER *listener)
{
    fn_1_157A8((M756_CAMMOTION *)((u8 *)listener - 4));
}
#endif

#ifdef __MWERKS__
asm M756_CAMMOTION *fn_1_15810(M756_LISTENER *listener, s16 del)
{
    nofralloc
    subi r3, r3, 4
    b fn_1_15530
}
#else
M756_CAMMOTION *fn_1_15810(M756_LISTENER *listener, s16 del)
{
    return fn_1_15530((M756_CAMMOTION *)((u8 *)listener - 4), del);
}
#endif

M756_MODEL *fn_1_15818(M756_MODEL *model, s16 del)
{
    if (model) {
        fn_1_1F2F8(model, -1);
        if (del > 0) {
            fn_1_12308(model);
        }
    }
    return model;
}

/* Motion id for a data number, loading it the first time it is asked for. */

/* ---- debug.cpp ---- */

void fn_1_15870(void) { }

void fn_1_15874(void) { }

M756_DEBUGCAM *fn_1_15878(M756_DEBUGCAM *dbg)
{
    dbg->flag7 = 0;
    dbg->flag6 = 0;
    dbg->flag5 = 1;
    fn_1_12CB0(&dbg->cam);
    return dbg;
}

void fn_1_158DC(M756_DEBUGCAM *dbg, s32 a, s32 b) { }

M756_CAMERA *fn_1_158E0(M756_CAMERA *dst, M756_CAMERA *src)
{
    *dst = *src;
    return dst;
}

/* ---- event.cpp: CEventBroadcaster and its std::map / std::set / priority_queue code ---- */

M756_BROADCASTER *lbl_1_bss_3A0;
void *lbl_1_bss_3A4;

/* CEventReceiver vtables: slot 3 is OnEvent, pure in the base. */
void *lbl_1_data_6B0[4] = { NULL, NULL, fn_1_16714, NULL };
void *lbl_1_data_6C0[4] = { NULL, NULL, fn_1_19CD0, NULL };

#define M756_SET_END(set) ((M756_TREENODE *)&(set)->root)
#define M756_SET_PARENT(node, parent) ((node)->parentColor = (u32)(parent) | ((node)->parentColor & 1))

static inline M756_TREENODE *M756_TreeMin(M756_TREENODE *node)
{
    while (node->left) {
        node = node->left;
    }
    return node;
}

/* In-order successor; the header (end) follows the last node. */
static inline M756_TREENODE *M756_TreeNext(M756_TREENODE *node)
{
    M756_TREENODE *parent;
    if (node->right) {
        return M756_TreeMin(node->right);
    }
    while (node != (parent = M756_TREE_PARENT(node))->left) {
        node = parent;
    }
    return parent;
}

/* Links a new node under parent and rebalances. */
static inline void M756_TreeLink(u32 *size, M756_TREENODE **rootp, M756_TREENODE **leftmostp, M756_TREENODE *parent, u8 left,
    u8 leftmost, M756_TREENODE *node)
{
    node->right = NULL;
    node->left = NULL;
    M756_SET_PARENT(node, parent);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    (*size)++;
    fn_1_11888(node, *rootp);
    if (leftmost) {
        *leftmostp = node;
    }
}

static inline void M756_BroadcasterInit(M756_BROADCASTER *bc)
{
    u8 comp;
    u8 alloc;
    u8 qcomp;
    M756_VECTOR empty;
    fn_1_17A5C(&bc->channels, &comp, &alloc);
    empty.cap = 0;
    empty.size = 0;
    empty.data = NULL;
    fn_1_1A9CC(&bc->queue, &qcomp, &empty);
    fn_1_19F48(&empty, 0);
    lbl_1_bss_3A0 = bc;
    bc->frame = 0;
    bc->time = 0.0f;
}

M756_BROADCASTER *fn_1_15940(M756_BROADCASTER *bc)
{
    M756_BroadcasterInit(bc);
    return bc;
}

M756_EVQUEUE *fn_1_159F8(M756_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue && queue) {
            fn_1_19F48(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_12308(queue);
        }
    }
    return queue;
}

M756_EVQUEUE *fn_1_15A60(M756_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue) {
            fn_1_19F48(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_12308(queue);
        }
    }
    return queue;
}

M756_VECTOR *fn_1_15AC0(M756_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_19F48(vec, 0);
        if (del > 0) {
            fn_1_12308(vec);
        }
    }
    return vec;
}

M756_TREE *fn_1_15B18(M756_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_17128(map, (M756_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_12308(map);
        }
    }
    return map;
}

static inline void M756_BroadcasterKill(M756_BROADCASTER *bc)
{
    lbl_1_bss_3A0 = NULL;
    if (&bc->queue && &bc->queue && &bc->queue) {
        fn_1_19F48(&bc->queue.events, 0);
    }
    if (bc && bc && bc->channels.root) {
        fn_1_17128(&bc->channels, (M756_CHNODE *)bc->channels.root);
    }
}

M756_BROADCASTER *fn_1_15B9C(M756_BROADCASTER *bc, s16 del)
{
    if (bc) {
        M756_BroadcasterKill(bc);
        if (del > 0) {
            fn_1_12308(bc);
        }
    }
    return bc;
}

/* Subscribes value to channel ch, adding the channel the first time. */
void fn_1_15C68(M756_TREE *map, s32 ch, void *value)
{
    M756_INSRESULT result;
    M756_CHNODE *it;
    fn_1_16F64(&it, map, &ch);
    if (it == (M756_CHNODE *)M756_TREE_END(map)) {
        M756_SET set;
        M756_CHPAIR pair;
        M756_CHPAIR copy;
        M756_INSRESULT ins;
        u8 comp;
        u8 alloc;
        fn_1_1813C(&set, &comp, &alloc);
        fn_1_19B98(&pair, ch, &set);
        copy.ch = pair.ch;
        fn_1_18038(&copy.set, &pair.set);
        fn_1_17908(&ins, map, &copy);
        it = ins.node;
        if (copy.set.root) {
            fn_1_17A9C(&copy.set, copy.set.root);
        }
        if (pair.set.root) {
            fn_1_17A9C(&pair.set, pair.set.root);
        }
        if (set.root) {
            fn_1_17A9C(&set, set.root);
        }
    }
    fn_1_17EFC(&result, &it->set, &value);
}

M756_CHPAIR *fn_1_15E14(M756_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_17A9C(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_12308(pair);
        }
    }
    return pair;
}

M756_CHPAIR *fn_1_15EA8(M756_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_17A9C(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_12308(pair);
        }
    }
    return pair;
}

/* Unsubscribes value from every channel. */
void fn_1_15F3C(M756_TREE *map, void *value)
{
    M756_TREENODE *it = map->leftmost;
    M756_TREENODE *end = M756_TREE_END(map);
    while (it != end) {
        fn_1_16EC8(&((M756_CHNODE *)it)->set, &value);
        fn_1_17070(&it);
    }
}

void *fn_1_15FCC(void *owner)
{
    M756_BROADCASTER *bc;
    lbl_1_bss_3A4 = owner;
    bc = fn_1_12208(sizeof(M756_BROADCASTER));
    if (bc) {
        M756_BroadcasterInit(bc);
    }
    return owner;
}

void *fn_1_160A0(void *owner, s16 del)
{
    if (owner) {
        M756_BROADCASTER *bc = lbl_1_bss_3A0;
        if (bc) {
            M756_BroadcasterKill(bc);
            fn_1_12308(bc);
        }
        if (owner) {
            lbl_1_bss_3A4 = NULL;
        }
        if (del > 0) {
            fn_1_12308(owner);
        }
    }
    return owner;
}

/* Advances the clock one frame and delivers the queued messages that are due. */
void fn_1_161A4(void)
{
    M756_BROADCASTER *bc = lbl_1_bss_3A0;
    float time;
    if (bc) {
        bc->frame++;
        time = fn_1_19D28(bc->frame);
        bc->time = time;
        while (bc->queue.events.size) {
            M756_EVENT *event = bc->queue.events.data;
            if (event->time > time) {
                break;
            }
            fn_1_16274(bc, (M756_EVMSG *)event);
            fn_1_1A8B4(&bc->queue);
        }
    }
}

static inline void M756_Dispatch(M756_BROADCASTER *bc, M756_EVMSG *msg)
{
    M756_CHNODE *it;
    fn_1_16F64(&it, &bc->channels, &msg->ch);
    if (it != (M756_CHNODE *)M756_TREE_END(&bc->channels) && it->set.size) {
        M756_EVFUNC func;
        M756_TREENODE *node;
        M756_TREENODE *end = M756_SET_END(&it->set);
        func.func = fn_1_1643C;
        func.msg = msg;
        for (node = it->set.leftmost; node != end; fn_1_17070(&node)) {
            func.func((M756_EVRECV *)node->key, func.msg);
        }
    }
    else {
        printf("CEventBroadcaster::WARNING\nlistener not found in ch.%d\n", msg->ch);
    }
}

void fn_1_16274(M756_BROADCASTER *bc, M756_EVMSG *msg)
{
    M756_Dispatch(bc, msg);
}

u8 fn_1_1643C(M756_EVRECV *recv, M756_EVMSG *msg)
{
    ((void (*)(M756_EVRECV *, M756_EVMSG *))recv->vtbl[3])(recv, msg);
    return 0;
}

static inline void M756_Send(M756_EVMSG *msg, float delay)
{
    M756_BROADCASTER *bc = lbl_1_bss_3A0;
    if (bc) {
        if (delay > 0.0f) {
            M756_EVENT event;
            float time = bc->time + delay;
            event.ch = msg->ch;
            event.p1 = msg->p1;
            event.p2 = msg->p2;
            event.time = time;
            fn_1_1A938(&bc->queue, &event);
        }
        else {
            M756_Dispatch(bc, msg);
        }
    }
}

void fn_1_1647C(M756_EVMSG *msg, float delay)
{
    M756_Send(msg, delay);
}

/* CEventReceiver ctor and dtor. */
M756_EVRECV *fn_1_166F8(M756_EVRECV *recv)
{
    recv->vtbl = lbl_1_data_6C0;
    recv->vtbl = lbl_1_data_6B0;
    return recv;
}

M756_EVRECV *fn_1_16714(M756_EVRECV *recv, s16 del)
{
    if (recv) {
        M756_BROADCASTER *bc;
        recv->vtbl = lbl_1_data_6B0;
        bc = lbl_1_bss_3A0;
        if (bc) {
            fn_1_15F3C(&bc->channels, recv);
        }
        if (recv) {
            recv->vtbl = lbl_1_data_6C0;
        }
        if (del > 0) {
            fn_1_12308(recv);
        }
    }
    return recv;
}

void fn_1_16800(M756_EVRECV *recv, s32 ch)
{
    fn_1_15C68(&lbl_1_bss_3A0->channels, ch, recv);
}

void fn_1_16854(s32 ch, s32 p1, s32 p2, float delay)
{
    M756_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = p2;
    M756_Send(&msg, delay);
}

void fn_1_16B18(s32 ch, s32 p1, float delay)
{
    M756_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = 0;
    M756_Send(&msg, delay);
}

M756_TREE *fn_1_16DD0(M756_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_17128(map, (M756_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_12308(map);
        }
    }
    return map;
}

M756_SET *fn_1_16E4C(M756_SET *set, s16 del)
{
    if (set) {
        if (set->root) {
            fn_1_17A9C(set, set->root);
        }
        if (del > 0) {
            fn_1_12308(set);
        }
    }
    return set;
}

/* set::erase(value): 1 if it was there. */
u8 fn_1_16EC8(M756_SET *set, void **value)
{
    M756_TREENODE *it;
    fn_1_1817C(&it, set, value);
    if (it == M756_SET_END(set)) {
        return 0;
    }
    fn_1_18C7C(set, &it);
    return 1;
}

/* map::find (signed keys). */
void fn_1_16F64(M756_CHNODE **result, M756_TREE *map, s32 *ch)
{
    M756_CHNODE *node = (M756_CHNODE *)map->root;
    M756_CHNODE *lower = (M756_CHNODE *)M756_TREE_END(map);
    while (node) {
        if (!(node->ch < *ch)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == (M756_CHNODE *)M756_TREE_END(map) || *ch < lower->ch) {
        *result = (M756_CHNODE *)M756_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* iterator++ */
void fn_1_17070(M756_TREENODE **it)
{
    *it = M756_TreeNext(*it);
}

/* Destroys a channel subtree with its listener sets. */
void fn_1_17128(M756_TREE *map, M756_CHNODE *node)
{
    if (node->left) {
        fn_1_17128(map, node->left);
    }
    if (node->right) {
        fn_1_17128(map, node->right);
    }
    fn_1_15E14((M756_CHPAIR *)&node->ch, -1);
    fn_1_12308(node);
}

void *fn_1_178F0(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_178F8(void *tree)
{
    return tree;
}

void *fn_1_178FC(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_17904(void *tree)
{
    return tree;
}

/* map::insert(pair) */
void fn_1_17908(M756_INSRESULT *result, M756_TREE *map, void *pair)
{
    M756_CHPAIR *value = pair;
    M756_CHNODE *found = NULL;
    M756_CHNODE *parent = (M756_CHNODE *)M756_TREE_END(map);
    M756_CHNODE *node = (M756_CHNODE *)map->root;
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
        result->node = fn_1_18264(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void *fn_1_17A5C(M756_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M756_TREE_END(map);
    return map;
}

void fn_1_17A9C(M756_SET *set, M756_TREENODE *node)
{
    if (node->left) {
        fn_1_17A9C(set, node->left);
    }
    if (node->right) {
        fn_1_17A9C(set, node->right);
    }
    fn_1_12308(node);
}

/* set::insert(value) */
void fn_1_17EFC(M756_INSRESULT *result, M756_SET *set, void **value)
{
    M756_TREENODE *found = NULL;
    M756_TREENODE *parent = M756_SET_END(set);
    M756_TREENODE *node = set->root;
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
        result->node = fn_1_183A4(set, parent, left, leftmost, value);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

/* set copy constructor */
M756_SET *fn_1_18038(M756_SET *dst, M756_SET *src)
{
    dst->size = src->size;
    dst->root = src->root;
    dst->leftmost = src->leftmost;
    if (src->root) {
        dst->root = fn_1_184F0(dst, src->root);
        M756_SET_PARENT(dst->root, M756_SET_END(dst));
        dst->leftmost = M756_TreeMin(dst->root);
    }
    else {
        dst->leftmost = M756_SET_END(dst);
    }
    return dst;
}

void *fn_1_1813C(M756_SET *set, u8 *comp, u8 *alloc)
{
    set->size = 0;
    set->root = NULL;
    set->leftmost = M756_SET_END(set);
    return set;
}

/* set::find */
void fn_1_1817C(M756_TREENODE **result, M756_SET *set, void **value)
{
    M756_TREENODE *node = set->root;
    M756_TREENODE *lower = M756_SET_END(set);
    while (node) {
        if (!(node->key < (u32)*value)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M756_SET_END(set) || (u32)*value < lower->key) {
        *result = M756_SET_END(set);
    }
    else {
        *result = lower;
    }
}

M756_CHNODE *fn_1_18264(M756_TREE *map, M756_CHNODE *parent, u8 left, u8 leftmost, void *pair)
{
    M756_CHNODE *node;
    if (map->size > (u32)-2) {
        fprintf(M756_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_12208(sizeof(M756_CHNODE));
    if (node == NULL) {
        fprintf(M756_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    fn_1_19DD4(&map->root, (M756_CHPAIR *)&node->ch, pair);
    M756_TreeLink(&map->size, &map->root, &map->leftmost, (M756_TREENODE *)parent, left, leftmost, (M756_TREENODE *)node);
    return node;
}

M756_TREENODE *fn_1_183A4(M756_SET *set, M756_TREENODE *parent, u8 left, u8 leftmost, void **value)
{
    M756_TREENODE *node;
    if (set->size > (u32)-2) {
        fprintf(M756_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_12208(0x10);
    if (node == NULL) {
        fprintf(M756_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = (u32)*value;
    }
    M756_TreeLink(&set->size, &set->root, &set->leftmost, parent, left, leftmost, node);
    return node;
}

/* Copies a listener subtree. */
M756_TREENODE *fn_1_184F0(M756_SET *set, M756_TREENODE *src)
{
    M756_TREENODE *node = fn_1_12208(0x10);
    if (node == NULL) {
        fprintf(M756_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    node->right = NULL;
    node->left = NULL;
    node->key = src->key;
    node->parentColor = (node->parentColor & ~1) | (src->parentColor & 1);
    if (src->left) {
        node->left = fn_1_184F0(set, src->left);
        M756_SET_PARENT(node->left, node);
    }
    if (src->right) {
        node->right = fn_1_184F0(set, src->right);
        M756_SET_PARENT(node->right, node);
    }
    return node;
}

void fn_1_18BE0(u32 *parentColor, u8 red)
{
    if (red) {
        *parentColor |= 1;
    }
    else {
        *parentColor &= ~1;
    }
}

void fn_1_18C0C(M756_TREENODE *node, u8 red)
{
    if (red) {
        node->parentColor |= 1;
    }
    else {
        node->parentColor &= ~1;
    }
}

u8 fn_1_18C38(M756_TREENODE *node)
{
    return (node->parentColor & 1) != 0;
}

void fn_1_18C68(u32 *parentColor, M756_TREENODE *parent)
{
    *parentColor = (u32)parent | (*parentColor & 1);
}

/* set::erase(iterator) */
void fn_1_18C7C(M756_SET *set, M756_TREENODE **it)
{
    M756_TREENODE *node = *it;
    if (*it == set->leftmost) {
        *it = M756_TreeNext(*it);
        set->leftmost = *it;
    }
    fn_1_18DB8(node, set->root);
    fn_1_12308(node);
    set->size--;
}

/* Unlinks z from the tree whose root is given and restores the red-black rules. */
void fn_1_18DB8(M756_TREENODE *z, M756_TREENODE *root)
{
    M756_TREENODE *y = z;
    M756_TREENODE *x;
    M756_TREENODE *xParent;
    M756_TREENODE *w;
    M756_TREENODE *zParent;
    u32 color;

    if (y->left == NULL) {
        x = y->right;
    }
    else if (y->right == NULL) {
        x = y->left;
    }
    else {
        y = M756_TreeMin(y->right);
        x = y->right;
    }
    zParent = M756_TREE_PARENT(z);
    if (y != z) {
        M756_SET_PARENT(z->left, y);
        y->left = z->left;
        if (y != z->right) {
            xParent = M756_TREE_PARENT(y);
            if (x) {
                M756_SET_PARENT(x, xParent);
            }
            xParent->left = x;
            y->right = z->right;
            M756_SET_PARENT(z->right, y);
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
            M756_SET_PARENT(x, xParent);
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
    if (M756_TREE_RED(z)) {
        return;
    }
    while (x != root && (x == NULL || !M756_TREE_RED(x))) {
        if (x == xParent->left) {
            w = xParent->right;
            if (M756_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_11D90(xParent, &root);
                w = xParent->right;
            }
            if ((w->left == NULL || !M756_TREE_RED(w->left)) && (w->right == NULL || !M756_TREE_RED(w->right))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M756_TREE_PARENT(xParent);
            }
            else {
                if (w->right == NULL || !M756_TREE_RED(w->right)) {
                    if (w->left) {
                        w->left->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_11CC8(w, &root);
                    w = xParent->right;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->right) {
                    w->right->parentColor &= ~1;
                }
                fn_1_11D90(xParent, &root);
                break;
            }
        }
        else {
            w = xParent->left;
            if (M756_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_11CC8(xParent, &root);
                w = xParent->left;
            }
            if ((w->right == NULL || !M756_TREE_RED(w->right)) && (w->left == NULL || !M756_TREE_RED(w->left))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M756_TREE_PARENT(xParent);
            }
            else {
                if (w->left == NULL || !M756_TREE_RED(w->left)) {
                    if (w->right) {
                        w->right->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_11D90(w, &root);
                    w = xParent->left;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->left) {
                    w->left->parentColor &= ~1;
                }
                fn_1_11CC8(xParent, &root);
                break;
            }
        }
    }
    if (x) {
        x->parentColor &= ~1;
    }
}

void *fn_1_19B98(void *pair, s32 ch, M756_SET *set)
{
    M756_CHPAIR *p = pair;
    p->ch = ch;
    fn_1_18038(&p->set, set);
    return p;
}

M756_SET *fn_1_19BF0(M756_SET *set, s16 del)
{
    if (set) {
        if (set && set->root) {
            fn_1_17A9C(set, set->root);
        }
        if (del > 0) {
            fn_1_12308(set);
        }
    }
    return set;
}

void *fn_1_19C74(void *owner, s16 del)
{
    if (owner) {
        lbl_1_bss_3A4 = NULL;
        if (del > 0) {
            fn_1_12308(owner);
        }
    }
    return owner;
}

M756_EVRECV *fn_1_19CD0(M756_EVRECV *recv, s16 del)
{
    if (recv) {
        recv->vtbl = lbl_1_data_6C0;
        if (del > 0) {
            fn_1_12308(recv);
        }
    }
    return recv;
}

/* Frames to seconds. */
float fn_1_19D28(float frames)
{
    return 0.016666666666666666 * frames;
}

void fn_1_19D40(void *alloc) { }
void fn_1_19D44(void *alloc) { }
void fn_1_19D48(void *alloc) { }
void fn_1_19D4C(void *alloc) { }
void fn_1_19D50(void *alloc) { }

void fn_1_19D54(void *alloc, void *ptr)
{
    fn_1_12308(ptr);
}

void fn_1_19D7C(void *alloc) { }

void fn_1_19D80(void *alloc, void *ptr)
{
    fn_1_12308(ptr);
}

void fn_1_19DA8(void *alloc, void *pair)
{
    fn_1_15E14(pair, -1);
}

void fn_1_19DD4(void *alloc, M756_CHPAIR *dst, M756_CHPAIR *src)
{
    if (dst) {
        fn_1_19E28(dst, src);
    }
}

void *fn_1_19E28(M756_CHPAIR *dst, M756_CHPAIR *src)
{
    dst->ch = src->ch;
    fn_1_19E74(&dst->set, &src->set);
    return dst;
}

M756_SET *fn_1_19E74(M756_SET *dst, M756_SET *src)
{
    fn_1_18038(dst, src);
    return dst;
}

void fn_1_19EB0(void *alloc, u32 *ptr, u32 *value)
{
    if (ptr) {
        *ptr = *value;
    }
}

void *fn_1_19EE4(void *alloc, u32 num)
{
    void *ptr = fn_1_12208(num * 16);
    if (ptr == NULL) {
        fprintf(M756_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    return ptr;
}

void *fn_1_19F48(M756_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_19FD4(vec);
        if (vec->data) {
            fn_1_12308(vec->data);
        }
        if (del > 0) {
            fn_1_12308(vec);
        }
    }
    return vec;
}

void fn_1_19FD4(M756_VECTOR *vec)
{
    vec->size = 0;
}

/* vector::assign(first, last) into an empty vector */
void fn_1_1A030(M756_VECTOR *vec, M756_EVENT *first, M756_EVENT *last, u8 *alloc)
{
    u32 num = last - first;
    if (num) {
        M756_EVENT *data;
        u32 i;
        if (num > 0x0FFFFFFF) {
            fprintf(M756_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_12208(num * sizeof(M756_EVENT));
        if (data == NULL) {
            fprintf(M756_STDERR, "Memory allocation failure");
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

void fn_1_1A1B0(M756_VECTOR *vec, M756_EVENT *pos, s32 num, M756_EVENT *value)
{
    M756_VectorInsert(vec, pos, num, value, sizeof(M756_EVENT), 0x0FFFFFFF);
}

/* priority_queue::pop */
void fn_1_1A8B4(M756_EVQUEUE *queue)
{
    u8 comp = queue->comp;
    M756_EVENT *data = queue->events.data;
    fn_1_1ABD8(data, data + queue->events.size, &comp);
    queue->events.size--;
}

/* priority_queue::push */
void fn_1_1A938(M756_EVQUEUE *queue, M756_EVENT *event)
{
    u8 comp;
    M756_EVENT *data;
    fn_1_1A1B0(&queue->events, (M756_EVENT *)queue->events.data + queue->events.size, 1, event);
    comp = queue->comp;
    data = queue->events.data;
    fn_1_1AAB0(data, data + queue->events.size, &comp);
}

M756_EVQUEUE *fn_1_1A9CC(M756_EVQUEUE *queue, u8 *comp, M756_VECTOR *src)
{
    u8 alloc;
    u8 heapComp;
    M756_EVENT *data;
    queue->events.cap = 0;
    queue->events.size = 0;
    queue->events.data = NULL;
    data = src->data;
    fn_1_1A030(&queue->events, data, data + src->size, &alloc);
    queue->comp = *comp;
    heapComp = queue->comp;
    data = queue->events.data;
    fn_1_1ACFC(data, data + queue->events.size, &heapComp);
    return queue;
}

/* push_heap: the earliest time on top. */
void fn_1_1AAB0(M756_EVENT *first, M756_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 hole;
    s32 parent;
    M756_EVENT value;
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
void fn_1_1ABD8(M756_EVENT *first, M756_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    M756_EVENT value;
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
        fn_1_1AE84(first, num, 0, &value, comp);
    }
}

/* make_heap */
void fn_1_1ACFC(M756_EVENT *first, M756_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 parent;
    if (num < 2) {
        return;
    }
    for (parent = (num - 2) / 2;; parent--) {
        s32 child = 2 * parent + 2;
        M756_EVENT value;
        if (child == num || first[child].time > first[child - 1].time) {
            child--;
        }
        if (first[parent].time > first[child].time) {
            value = first[parent];
            first[parent] = first[child];
            fn_1_1AE84(first, num, child, &value, comp);
        }
        if (parent == 0) {
            break;
        }
    }
}

/* Sifts value down from hole. */
void fn_1_1AE84(M756_EVENT *first, s32 len, s32 hole, M756_EVENT *value, u8 *comp)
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

M756_GOBJMAN *lbl_1_bss_2C;

void *lbl_1_data_740[4] = { NULL, NULL, fn_1_1B090, NULL };

void *fn_1_1AF70(void *a, void *b)
{
    return b;
}

void fn_1_1AF78(char *msg)
{
    fprintf(M756_STDERR, msg);
    fn_800F6464();
}

/* CEventListener: a list node in the game object manager under its event id. */
M756_LISTENER *fn_1_1AFB4(M756_LISTENER *obj, s32 eventId)
{
    fn_1_1D548(&obj->node);
    obj->vtbl = lbl_1_data_740;
    obj->eventId = eventId;
    fn_1_1B438(lbl_1_bss_2C, obj);
    return obj;
}

M756_LISTENER *fn_1_1B038(M756_LISTENER *obj, s16 del)
{
    if (obj) {
        fn_1_1D554(&obj->node, 0);
        if (del > 0) {
            fn_1_12308(obj);
        }
    }
    return obj;
}

M756_LISTENER *fn_1_1B090(M756_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_740;
        if (obj) {
            fn_1_1D554(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_12308(obj);
        }
    }
    return obj;
}

M756_GOBJMAN *fn_1_1B0FC(M756_GOBJMAN *man)
{
    u8 comp[6];
    lbl_1_bss_2C = man;
    fn_1_1C8F0(&man->lists, &comp[4], &comp[5]);
    fn_1_1CEF0(&man->pre, &comp[2], &comp[3]);
    fn_1_1CEF0(&man->post, &comp[0], &comp[1]);
    return man;
}

M756_TREE *fn_1_1B188(M756_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1C930(map, map->root);
        }
        if (del > 0) {
            fn_1_12308(map);
        }
    }
    return map;
}

/* Deletes every object still registered, then the lists and the hooks. */
M756_GOBJMAN *fn_1_1B20C(M756_GOBJMAN *man, s16 del)
{
    if (man) {
        M756_TREENODE *it = man->lists.leftmost;
        M756_TREENODE *end = M756_TREE_END(&man->lists);
        while (it != end) {
            M756_LINKNODE *head = it->value;
            M756_LINKNODE *head2;
            while (!(head->next == head && head->next == head->prev)) {
                M756_LISTENER *obj = (M756_LISTENER *)head->prev;
                if (obj) {
                    ((void *(*)(M756_LISTENER *, s16))obj->vtbl[2])(obj, 1);
                }
            }
            head2 = it->value;
            if (head2) {
                fn_1_1D554(head2, 0);
                fn_1_12308(head2);
            }
            fn_1_17070(&it);
        }
        if (&man->post && &man->post && man->post.root) {
            fn_1_1C930(&man->post, man->post.root);
        }
        if (&man->pre && &man->pre && man->pre.root) {
            fn_1_1C930(&man->pre, man->pre.root);
        }
        if (man && man && man->lists.root) {
            fn_1_1C330(&man->lists, man->lists.root);
        }
        if (man) {
            lbl_1_bss_2C = NULL;
        }
        if (del > 0) {
            fn_1_12308(man);
        }
    }
    return man;
}

/* Adds obj to the list of its event id, making the list the first time. */
void fn_1_1B438(M756_GOBJMAN *man, M756_LISTENER *obj)
{
    M756_TREENODE *it;
    s32 id = obj->eventId;
    fn_1_1BEAC(&it, &man->lists, &id);
    if (it == M756_TREE_END(&man->lists)) {
        M756_LINKNODE *head = fn_1_12208(sizeof(M756_LINKNODE));
        M756_TREEPAIR pair;
        M756_INSRESULT result;
        if (head) {
            fn_1_1D548(head);
        }
        pair.key = obj->eventId;
        pair.value = head;
        fn_1_1C79C(&result, &man->lists, &pair);
        it = result.node;
    }
    fn_1_1D60C(&obj->node, it->value);
}

void fn_1_1B520(M756_LINKNODE *node)
{
    M756_LISTENER *obj = (M756_LISTENER *)node;
    ((void (*)(M756_LISTENER *))obj->vtbl[3])(obj);
}

/* Runs one event id: its pre hook, every object's update, its post hook. */
void fn_1_1B554(M756_GOBJMAN *man, M756_TREEPAIR *pair)
{
    s32 id = pair->key;
    M756_TREENODE *it;
    if (fn_1_1BB0C(id)) {
        fn_1_1C224(&it, &man->pre, &id);
        if (it != M756_TREE_END(&man->pre)) {
            ((void (*)(void))fn_1_1BFB8(&man->pre, &id)->value)();
        }
        fn_1_1D398(pair->value, fn_1_1B520);
        fn_1_1C224(&it, &man->post, &id);
        if (it != M756_TREE_END(&man->post)) {
            ((void (*)(void))fn_1_1BFB8(&man->post, &id)->value)();
        }
    }
}

/* Runs every event id in order. */
void fn_1_1B6C0(void)
{
    M756_GOBJMAN *man = lbl_1_bss_2C;
    M756_TREENODE *it = man->lists.leftmost;
    M756_TREENODE *end = M756_TREE_END(&man->lists);
    while (it != end) {
        fn_1_1B554(man, (M756_TREEPAIR *)&it->key);
        fn_1_17070(&it);
    }
}

static inline void M756_HookSet(M756_TREE *map, s32 id, void (*func)(void))
{
    if (func == NULL) {
        fn_1_1C0E0(map, &id);
    }
    else {
        M756_TREENODE *it;
        fn_1_1C224(&it, map, &id);
        if (it == M756_TREE_END(map)) {
            M756_TREEPAIR pair;
            M756_INSRESULT result;
            pair.key = id;
            pair.value = func;
            fn_1_1CD9C(&result, map, &pair);
        }
        else {
            fn_1_1BFB8(map, &id)->value = func;
        }
    }
}

void fn_1_1B870(s32 id, void (*func)(void))
{
    M756_HookSet(&lbl_1_bss_2C->pre, id, func);
}

void fn_1_1B978(s32 id, void (*func)(void))
{
    M756_HookSet(&lbl_1_bss_2C->post, id, func);
}

static inline M756_LINKNODE *M756_ListGet(s32 id)
{
    M756_GOBJMAN *man = lbl_1_bss_2C;
    M756_TREENODE *it;
    fn_1_1BEAC(&it, &man->lists, &id);
    if (it == M756_TREE_END(&man->lists)) {
        return NULL;
    }
    return it->value;
}

M756_LINKNODE *fn_1_1BA80(s32 id)
{
    return M756_ListGet(id);
}

/* Number of objects with the event id. */
s32 fn_1_1BB0C(s32 id)
{
    M756_LINKNODE *head = M756_ListGet(id);
    M756_LINKNODE *node;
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
void fn_1_1BC00(s32 id, M756_VECTOR *out)
{
    M756_LINKNODE *head;
    M756_LINKNODE *node;
    out->size = 0;
    head = M756_ListGet(id);
    if (head) {
        for (node = head->next; node != head; node = node->next) {
            fn_1_5858(out, (u32 *)out->data + out->size, 1, (u32 *)&node);
        }
    }
}

M756_TREE *fn_1_1BD30(M756_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1C930(map, map->root);
        }
        if (del > 0) {
            fn_1_12308(map);
        }
    }
    return map;
}

M756_TREE *fn_1_1BDAC(M756_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1C330(map, map->root);
        }
        if (del > 0) {
            fn_1_12308(map);
        }
    }
    return map;
}

M756_TREE *fn_1_1BE30(M756_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1C330(map, map->root);
        }
        if (del > 0) {
            fn_1_12308(map);
        }
    }
    return map;
}

/* map<s32, ...>::find */
static inline void M756_MapFindS32(M756_TREENODE **result, M756_TREE *map, s32 *key)
{
    M756_TREENODE *node = map->root;
    M756_TREENODE *lower = M756_TREE_END(map);
    while (node) {
        if (!((s32)node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M756_TREE_END(map) || *key < (s32)lower->key) {
        *result = M756_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* map<s32, ...>::insert: the parent for a new key, or the node holding it. */
static inline M756_TREENODE *M756_MapInsertPosS32(M756_TREE *map, s32 key, M756_TREENODE **parentp, u8 *leftp, u8 *leftmostp)
{
    M756_TREENODE *found = NULL;
    M756_TREENODE *parent = M756_TREE_END(map);
    M756_TREENODE *node = map->root;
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

void fn_1_1BEAC(M756_TREENODE **result, M756_TREE *map, s32 *key)
{
    M756_MapFindS32(result, map, key);
}

/* operator[] */
M756_TREEPAIR *fn_1_1BFB8(M756_TREE *map, s32 *key)
{
    M756_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M756_TREENODE *found = M756_MapInsertPosS32(map, *key, &parent, &left, &leftmost);
    if (found == NULL) {
        M756_TREEPAIR pair;
        pair.key = *key;
        pair.value = NULL;
        return (M756_TREEPAIR *)&fn_1_1D098(map, parent, left, leftmost, &pair)->key;
    }
    return (M756_TREEPAIR *)&found->key;
}

/* erase(key) */
u8 fn_1_1C0E0(M756_TREE *map, s32 *key)
{
    M756_TREENODE *it;
    M756_MapFindS32(&it, map, key);
    if (it == M756_TREE_END(map)) {
        return 0;
    }
    fn_1_1D200(map, &it);
    return 1;
}

void fn_1_1C224(M756_TREENODE **result, M756_TREE *map, s32 *key)
{
    M756_MapFindS32(result, map, key);
}

void fn_1_1C330(M756_TREE *map, M756_TREENODE *node)
{
    if (node->left) {
        fn_1_1C330(map, node->left);
    }
    if (node->right) {
        fn_1_1C330(map, node->right);
    }
    fn_1_12308(node);
}

void *fn_1_1C790(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1C798(void *tree)
{
    return tree;
}

void fn_1_1C79C(M756_INSRESULT *result, M756_TREE *map, M756_TREEPAIR *pair)
{
    M756_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M756_TREENODE *found = M756_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1CF30(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1C8F0(M756_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M756_TREE_END(map);
}

void fn_1_1C930(M756_TREE *map, M756_TREENODE *node)
{
    if (node->left) {
        fn_1_1C930(map, node->left);
    }
    if (node->right) {
        fn_1_1C930(map, node->right);
    }
    fn_1_12308(node);
}

void *fn_1_1CD90(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1CD98(void *tree)
{
    return tree;
}

void fn_1_1CD9C(M756_INSRESULT *result, M756_TREE *map, M756_TREEPAIR *pair)
{
    M756_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M756_TREENODE *found = M756_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1D098(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1CEF0(M756_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M756_TREE_END(map);
}

static inline M756_TREENODE *M756_MapNodeNew(M756_TREE *map, M756_TREENODE *parent, u8 left, u8 leftmost, M756_TREEPAIR *pair)
{
    M756_TREENODE *node;
    if (map->size > (u32)-2) {
        fprintf(M756_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_12208(sizeof(M756_TREENODE));
    if (node == NULL) {
        fprintf(M756_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M756_TreeLink(&map->size, &map->root, &map->leftmost, parent, left, leftmost, node);
    return node;
}

M756_TREENODE *fn_1_1CF30(M756_TREE *map, M756_TREENODE *parent, u8 left, u8 leftmost, M756_TREEPAIR *pair)
{
    return M756_MapNodeNew(map, parent, left, leftmost, pair);
}

M756_TREENODE *fn_1_1D098(M756_TREE *map, M756_TREENODE *parent, u8 left, u8 leftmost, M756_TREEPAIR *pair)
{
    return M756_MapNodeNew(map, parent, left, leftmost, pair);
}

/* erase(iterator) */
void fn_1_1D200(M756_TREE *map, M756_TREENODE **it)
{
    M756_TREENODE *node = *it;
    if (*it == map->leftmost) {
        *it = M756_TreeNext(*it);
        map->leftmost = *it;
    }
    fn_1_18DB8(node, map->root);
    fn_1_12308(node);
    map->size--;
}

void *fn_1_1D33C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_2C = NULL;
        if (del > 0) {
            fn_1_12308(obj);
        }
    }
    return obj;
}

/* Calls func on every node; each node is moved back to the list first, so func may unlink it. */
void fn_1_1D398(M756_LINKNODE *list, void (*func)(M756_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M756_LINKNODE tmp;
        fn_1_1D548(&tmp);
        fn_1_1D63C(list, &tmp);
        while (!(tmp.next == &tmp && tmp.next == tmp.prev)) {
            M756_LINKNODE *node = tmp.next;
            fn_1_1D5B8(node);
            fn_1_1D60C(node, list);
            func(node);
        }
        fn_1_1D554(&tmp, 0);
    }
}

M756_LINKNODE *fn_1_1D488(M756_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1D554(node, 0);
        if (del > 0) {
            fn_1_12308(node);
        }
    }
    return node;
}

void fn_1_1D4E0(void *alloc) { }
void fn_1_1D4E4(void *alloc) { }
void fn_1_1D4E8(void *alloc) { }
void fn_1_1D4EC(void *alloc) { }

void fn_1_1D4F0(void *alloc, void *ptr)
{
    fn_1_12308(ptr);
}

void fn_1_1D518(void *alloc) { }

void fn_1_1D51C(void *alloc, void *ptr)
{
    fn_1_12308(ptr);
}

void fn_1_1D544(void *alloc) { }

/* A model drawn by a hook function: vtbl[3](self, mtx) draws it. */

/* ---- texture helpers ---- */

void fn_1_1D548(M756_LINKNODE *node)
{
    node->next = node;
    node->prev = node;
}

M756_LINKNODE *fn_1_1D554(M756_LINKNODE *node, s16 del)
{
    if (node) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        if (del > 0) {
            fn_1_12308(node);
        }
    }
    return node;
}

void fn_1_1D5B8(M756_LINKNODE *node)
{
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = node;
    node->prev = node;
}

/* Links node right after head. */
void fn_1_1D5DC(M756_LINKNODE *node, M756_LINKNODE *head)
{
    node->prev = head;
    node->next = head->next;
    head->next->prev = node;
    head->next = node;
}

/* Links node right before head (the end of the list). */
void fn_1_1D60C(M756_LINKNODE *node, M756_LINKNODE *head)
{
    node->next = head;
    node->prev = head->prev;
    head->prev->next = node;
    head->prev = node;
}

/* Moves every node of src to the end of dst. */
void fn_1_1D63C(M756_LINKNODE *src, M756_LINKNODE *dst)
{
    if (!(src->next == src && src->next == src->prev)) {
        M756_LINKNODE *first = src->next;
        M756_LINKNODE *last = src->prev;
        src->next = src;
        src->prev = src;
        first->prev = dst->prev;
        last->next = dst;
        dst->prev->next = first;
        dst->prev = last;
    }
}

/* list::sort(comp) */
void fn_1_1D6C4(M756_LINKNODE *list, u8 (*comp)(M756_LINKNODE *, M756_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M756_LINKNODE *node;
        M756_LINKNODE *prev;
        list->prev->next = NULL;
        node = fn_1_1D77C(comp, list->next);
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
M756_LINKNODE *fn_1_1D77C(u8 (*comp)(M756_LINKNODE *, M756_LINKNODE *), M756_LINKNODE *list)
{
    M756_LINKNODE *second;
    if (list == NULL) {
        return NULL;
    }
    if (list->next == NULL) {
        return list;
    }
    second = fn_1_1DE24(&list);
    list = fn_1_1D77C(comp, list);
    second = fn_1_1D77C(comp, second);
    return fn_1_1DE78(comp, list, second);
}

/* Splits the chain in half and returns the second half. */
M756_LINKNODE *fn_1_1DE24(M756_LINKNODE **list)
{
    M756_LINKNODE *fast = *list;
    M756_LINKNODE *second;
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

M756_LINKNODE *fn_1_1DE78(u8 (*comp)(M756_LINKNODE *, M756_LINKNODE *), M756_LINKNODE *a, M756_LINKNODE *b)
{
    M756_LINKNODE head;
    M756_LINKNODE *tail = &head;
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

M756_DTORLINK lbl_1_bss_3A8;
M756_LINKNODE lbl_1_bss_3B4;
s32 lbl_1_bss_3BC;
static inline M756_LISTENER *M756_ListFirst(void)
{
    M756_LINKNODE *node = lbl_1_bss_3B4.prev;
    M756_LINKNODE *n = node;
    return (M756_LISTENER *)n;
}
void fn_1_1DF24(s32 ch)
{
    M756_LISTENER *it = M756_ListFirst();
    M756_LINKNODE *end = &lbl_1_bss_3B4;

    lbl_1_bss_3BC = ch;
    while ((M756_LINKNODE *)it != end) {
        it->eventId |= 1 << ch;
        ((void (*)(M756_LISTENER *, s32))it->vtbl[3])(it, ch);
        {
            M756_LINKNODE *next = it->node.prev;
            it = (M756_LISTENER *)next;
        }
    }
}
BOOL fn_1_1DFBC(void)
{
    M756_LISTENER *it = M756_ListFirst();
    M756_LINKNODE *end = &lbl_1_bss_3B4;

    while ((M756_LINKNODE *)it != end) {
        s32 ch = lbl_1_bss_3BC;
        if (it->eventId & (1 << ch)) {
            return FALSE;
        }
        {
            M756_LINKNODE *next = it->node.prev;
            it = (M756_LISTENER *)next;
        }
    }
    return TRUE;
}
void fn_1_1E048(void)
{
    M756_LISTENER *it = M756_ListFirst();
    M756_LINKNODE *end = &lbl_1_bss_3B4;

    while ((M756_LINKNODE *)it != end) {
        ((void (*)(M756_LISTENER *))it->vtbl[4])(it);
        {
            M756_LINKNODE *next = it->node.prev;
            it = (M756_LISTENER *)next;
        }
    }
}
void fn_1_1E0B8(void)
{
    while (!(lbl_1_bss_3B4.prev == &lbl_1_bss_3B4 && lbl_1_bss_3B4.prev == lbl_1_bss_3B4.next)) {
        M756_LINKNODE *node = lbl_1_bss_3B4.next;
        M756_LISTENER *last = (M756_LISTENER *)node;
        if (last) {
            last = ((M756_LISTENER * (*)(M756_LISTENER *, s16)) last->vtbl[2])(last, 1);
        }
    }
}
s32 fn_1_1E180(void)
{
    return lbl_1_bss_3BC;
}
void fn_1_1E190(void)
{
    M756_LINKNODE *head = &lbl_1_bss_3B4;
    fn_1_1D548(head);
    fn_1_12038(head, (void (*)(void *, s32))fn_1_1E1E8, &lbl_1_bss_3A8);
}
M756_LINKNODE *fn_1_1E1E8(M756_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1D554(node, 0);
        if (del > 0) {
            fn_1_12308(node);
        }
    }
    return node;
}


/* ---- minigame_core.cpp ---- */

M756_MGCORE *lbl_1_bss_30;
u8 lbl_1_bss_3CC;
u8 lbl_1_bss_3CD;
s32 lbl_1_bss_3C4;

void *lbl_1_data_7B8[6] = { NULL, NULL, fn_1_1E2C4, NULL, fn_1_1ED78, NULL };

#define M756_GW_MGNO (*(u16 *)((u8 *)&GwSystem + 0x40))

M756_MGCORE *fn_1_1E240(M756_MGCORE *core)
{
    s32 i;
    lbl_1_bss_30 = core;
    core->vtbl = lbl_1_data_7B8;
    core->timer = 0;
    core->retVal = 1;
    fn_1_2469C();
    for (i = 0; i < 8; i++) {
        core->players[i] = -1;
    }
    return core;
}

/* On a minigame that is not a 1-player one, the players listed as winners get unk32 = 10. */
M756_MGCORE *fn_1_1E2C4(M756_MGCORE *core, s16 del)
{
    if (core) {
        core->vtbl = lbl_1_data_7B8;
        if (MgDataTbl[M756_GW_MGNO].type != 3) {
            M756_MGCORE *cur = lbl_1_bss_30;
            s32 i;
            for (i = 0; i < 8; i++) {
                s32 player = cur->players[i];
                if (player >= 0 && !_CheckFlag(0x10010)) {
                    GwPlayer[player].unk32 = 10;
                }
            }
        }
        if (core) {
            lbl_1_bss_30 = NULL;
        }
        if (del > 0) {
            fn_1_12308(core);
        }
    }
    return core;
}

void fn_1_1E3CC(M756_MGCORE *core, s32 objMax, s32 prio)
{
    OMOBJMAN *objman = omInitObjMan(objMax, prio);
    omGameSysInit(objman);
    ((void (*)(M756_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_1E4CC);
}

void fn_1_1E450(M756_MGCORE *core)
{
    OMOBJMAN *objman = MgActorObjectSetup();
    ((void (*)(M756_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_1E4CC);
}

/* Leave the music playing on exit. */
void fn_1_1E4B8(void)
{
    lbl_1_bss_3CD = 1;
}

void fn_1_1E4CC(OMOBJ *obj)
{
    if (omSysExitReq && !WipeCheckEnd()) {
        fn_1_1EB88();
        if (!lbl_1_bss_3CD) {
            HuAudFadeOut(1000);
        }
        obj->objFunc = fn_1_1E5DC;
    }
    else {
        fn_1_1E570(lbl_1_bss_30);
    }
}

static inline u8 M756_CoreUpdate(M756_MGCORE *core)
{
    u8 done;
    ((void (*)(M756_MGCORE *))core->vtbl[4])(core);
    done = FALSE;
    if (core->timer > 0 && --core->timer == 0) {
        done = TRUE;
    }
    return done;
}

u8 fn_1_1E570(M756_MGCORE *core)
{
    return M756_CoreUpdate(core);
}

void fn_1_1E5DC(OMOBJ *obj)
{
    M756_MGCORE *core = lbl_1_bss_30;
    if (WipeCheckEnd()) {
        M756_CoreUpdate(core);
    }
    else {
        s32 ret;
        ((void (*)(M756_MGCORE *))core->vtbl[5])(core);
        if (core) {
            ((void *(*)(M756_MGCORE *, s16))core->vtbl[2])(core, 1);
        }
        CharModelKill(-1);
        if (!lbl_1_bss_3CC) {
            ret = 1;
        }
        else {
            ret = core->retVal;
        }
        omOvlReturnEx(ret, 1);
    }
}

/* Adds a winner. */
void fn_1_1E6D8(s32 player)
{
    s32 *players = lbl_1_bss_30->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (players[i] < 0) {
            players[i] = player;
            break;
        }
    }
}

BOOL fn_1_1E74C(s32 player)
{
    s32 *players = lbl_1_bss_30->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (player == players[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_1E7C0(void)
{
    M756_MGCORE *core = lbl_1_bss_30;
    core->gmesId = GMesCreate(2, 0);
}

void fn_1_1E820(void)
{
    M756_MGCORE *core = lbl_1_bss_30;
    core->gmesId = GMesCreate(2, 1);
}

BOOL fn_1_1E880(void)
{
    M756_MGCORE *core = lbl_1_bss_30;
    BOOL done = FALSE;
    if (!GMesStatGet(-1) && core->timer == 0) {
        done = TRUE;
    }
    return done;
}

/* Shows the winners, sorted by team then by player. */
void fn_1_1E8FC(void)
{
    M756_MGCORE *core = lbl_1_bss_30;
    s32 *players;
    s32 num;
    s32 i;
    s32 j;
    s32 charNo[8];
    core->timer = lbl_1_bss_3C4;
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

void fn_1_1EADC(s32 mes)
{
    if (!_CheckFlag(0x10010)) {
        M756_MGCORE *core = lbl_1_bss_30;
        core->gmesId = GMesCreate(14, mes);
        HuAudJinglePlay(0x67);
    }
}

void fn_1_1EB5C(void)
{
    WipeCreate(1, 5, 60);
}

void fn_1_1EB88(void)
{
    WipeCreate(2, 0, 60);
}

void fn_1_1EBB4(void)
{
    lbl_1_bss_3CC = 1;
    omSysExitReq = 1;
}

void fn_1_1EBD8(void) { }

/* Fades out to black and waits on the thread. */
void fn_1_1EBDC(M756_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0, 60);
    while (WipeCheckEnd()) {
        fn_1_24870(thread, 0);
    }
}

void fn_1_1EC3C(M756_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(1, 5, 60);
    while (WipeCheckEnd()) {
        fn_1_24870(thread, 0);
    }
}

void *fn_1_1EC9C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_30 = NULL;
        if (del > 0) {
            fn_1_12308(obj);
        }
    }
    return obj;
}

s32 lbl_1_bss_3C0;
s32 lbl_1_bss_3C8;

void fn_1_1ECF8(void)
{
    lbl_1_bss_3C0 = fn_1_920(2);
    lbl_1_bss_3C4 = fn_1_90C(3.5);
    lbl_1_bss_3C8 = fn_1_90C(3.5);
}

void fn_1_1ED78(M756_MGCORE *core) { }

/* ---- textures built from an ANIMDATA's bitmaps (one bitmap per mip level) ---- */

/* ANIM_BMP_* format to GXTexFmt, -1 for the palette formats. */

/* Copies every bitmap of anim into buf as the levels of one mipmapped texture. */

/* vector<u8>::insert(pos, first, last) */

/* vector<u8>::reserve(num) */

u8 lbl_1_bss_3D0;
u8 lbl_1_bss_3D1;

/* Applies the global model attributes (no shadow, no fog) to a new model. */
static inline void M756_ModelAttrInit(M756_MODEL *model)
{
    if (lbl_1_bss_3D0) {
        fn_1_1F340(model, 0x4000);
    }
    if (lbl_1_bss_3D1) {
        fn_1_1F340(model, 0x40000040);
        fn_1_1F340(model, 0x40000001);
    }
}

void fn_1_1ED7C(M756_MODEL *model)
{
    M756_ModelAttrInit(model);
}

M756_MODEL *fn_1_1EDF8(M756_MODEL *model, void *data)
{
    model->id = Hu3DModelCreate(data);
    M756_ModelAttrInit(model);
    return model;
}

M756_MODEL *fn_1_1EE94(M756_MODEL *model, u32 dataNum)
{
    model->id = -1;
    fn_1_1EED8(model, dataNum);
    return model;
}

void fn_1_1EED8(M756_MODEL *model, u32 dataNum)
{
    fn_1_1F2F8(model, Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, 2)));
    M756_ModelAttrInit(model);
}

M756_MODEL *fn_1_1EF78(M756_MODEL *model, HU3D_MODEL_HOOK func)
{
    model->id = Hu3DHookFuncCreate(func);
    M756_ModelAttrInit(model);
    return model;
}

/* Character model flag by model type. */
s32 fn_1_1F014(s32 type)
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

M756_MODEL *fn_1_1F080(M756_MODEL *model, s32 charNo, s32 type)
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
    M756_ModelAttrInit(model);
    return model;
}

M756_MODEL *fn_1_1F194(M756_MODEL *model, M756_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M756_ModelAttrInit(model);
    return model;
}

M756_MODEL *fn_1_1F244(M756_MODEL *model, M756_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M756_ModelAttrInit(model);
    return model;
}

void fn_1_1F2F8(M756_MODEL *model, s16 id)
{
    if (model->id >= 0) {
        Hu3DModelKill(model->id);
    }
    model->id = id;
}

void fn_1_1F340(M756_MODEL *model, u32 attr)
{
    Hu3DModelAttrSet(model->id, attr);
}

void fn_1_1F378(M756_MODEL *model, u32 attr)
{
    Hu3DModelAttrReset(model->id, attr);
}

u32 fn_1_1F3B0(M756_MODEL *model)
{
    return Hu3DModelAttrGet(model->id);
}

void fn_1_1F3E4(M756_MODEL *model, M756_XFORMOBJ *obj)
{
    s16 id = model->id;
    Hu3DModelPosSet(id, obj->pos.x, obj->pos.y, obj->pos.z);
    Hu3DModelRotSet(id, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(id, obj->scale.x, obj->scale.y, obj->scale.z);
}

void fn_1_1F460(M756_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosSet(model->id, pos->x, pos->y, pos->z);
}

void fn_1_1F4A8(M756_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosGet(model->id, pos);
}

void fn_1_1F4F0(M756_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotSet(model->id, rot->x, rot->y, rot->z);
}

void fn_1_1F538(M756_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotGet(model->id, rot);
}

void fn_1_1F580(M756_MODEL *model, float rotY)
{
    Hu3DModelRotSet(model->id, 0.0f, rotY, 0.0f);
}

float fn_1_1F5D0(M756_MODEL *model)
{
    HuVecF rot;
    Hu3DModelRotGet(model->id, &rot);
    return rot.y;
}

void fn_1_1F60C(M756_MODEL *model, HuVecF *scale)
{
    Hu3DModelScaleSet(model->id, scale->x, scale->y, scale->z);
}

void fn_1_1F654(M756_MODEL *model, float scale)
{
    Hu3DModelScaleSet(model->id, scale, scale, scale);
}

void fn_1_1F69C(M756_MODEL *model, float tpLvl)
{
    Hu3DModelTPLvlSet(model->id, tpLvl);
}

void fn_1_1F6D4(M756_MODEL *model, s16 layer)
{
    Hu3DModelLayerSet(model->id, layer);
}

void fn_1_1F70C(M756_MODEL *model, u16 camBit)
{
    Hu3DModelCameraSet(model->id, camBit);
}

u8 fn_1_1F744(M756_MODEL *model, u16 camBit)
{
    return Hu3DModelCameraInfoSet(model->id, camBit) != 0;
}

s16 fn_1_1F790(M756_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color)
{
    s16 lightId = Hu3DModelLightIdGet(model->id, objName);
    return Hu3DGLightParamGet(lightId, pos, dir, color);
}

/* Returns the number of lights the model has. */
s32 fn_1_1F7F8(M756_MODEL *model, u8 dynamic)
{
    return Hu3DModelLightInfoSet(model->id, !dynamic);
}

void fn_1_1F83C(M756_MODEL *model, HuVecF *amb)
{
    HU3D_MODEL *data = &Hu3DData[model->id];
    data->ambR = amb->x;
    data->ambG = amb->y;
    data->ambB = amb->z;
}

void fn_1_1F880(M756_MODEL *model, void *hookData)
{
    Hu3DData[model->id].hookData = hookData;
}

MtxPtr fn_1_1F8A0(M756_MODEL *model)
{
    return Hu3DData[model->id].mtx;
}

void fn_1_1F8C0(M756_MODEL *model, Mtx mtx)
{
    MtxPtr src = Hu3DData[model->id].mtx;
    PSMTXCopy(mtx, src);
}

void fn_1_1F928(M756_MODEL *model, char *objName, Mtx mtx)
{
    Hu3DModelObjMtxGet(model->id, objName, mtx);
}

HSF_OBJECT *fn_1_1F96C(M756_MODEL *model, char *objName)
{
    return Hu3DModelObjPtrGet(model->id, objName);
}

static inline void M756_ModelObjNames(M756_MODEL *model, M756_VECTOR *out)
{
    out->size = 0;
    if (model->id >= 0) {
        HSF_DATA *hsf = Hu3DData[model->id].hsf;
        HSF_OBJECT *obj = hsf->object;
        s32 i;
        for (i = 0; i < hsf->objectNum; i++, obj++) {
            fn_1_5858(out, (u32 *)out->data + out->size, 1, (u32 *)obj);
        }
    }
}

/* Lists the names of the model's objects. */
void fn_1_1F9B8(M756_MODEL *model, M756_VECTOR *out)
{
    M756_ModelObjNames(model, out);
}

/* Lists the names of the model's objects but one. */
void fn_1_1FA64(M756_MODEL *model, M756_VECTOR *out, char *exclude)
{
    M756_VECTOR names;
    names.cap = 0;
    names.size = 0;
    names.data = NULL;
    fn_1_140AC(&names, 1, &exclude);
    fn_1_1FC1C(model, out, &names);
    if (names.data) {
        fn_1_12308(names.data);
    }
}

M756_VECTOR *fn_1_1FAFC(M756_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_12308(vec->data);
        }
        if (del > 0) {
            fn_1_12308(vec);
        }
    }
    return vec;
}

M756_VECTOR *fn_1_1FB90(M756_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_12308(vec->data);
        }
        if (del > 0) {
            fn_1_12308(vec);
        }
    }
    return vec;
}

/* Lists the names of the model's objects that are not in exclude. */
void fn_1_1FC1C(M756_MODEL *model, M756_VECTOR *out, M756_VECTOR *exclude)
{
    u32 i;
    M756_ModelObjNames(model, out);
    if (out->size && exclude->size) {
        for (i = 0; i < exclude->size; i++) {
            char **it;
            for (it = out->data; it != (char **)out->data + out->size; it++) {
                if (strcmp(((char **)exclude->data)[i], *it) == 0) {
                    it = fn_1_209A4(out, it) - 1;
                }
            }
        }
    }
}

void fn_1_1FD98(M756_MODEL *model)
{
    Hu3DModelShadowSet(model->id);
}

#define M756_OBJ_SCALE(obj) ((HuVecF *)((u8 *)(obj) + 0x34))

void fn_1_1FDC8(M756_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData |= 0x400;
}

void fn_1_1FE2C(M756_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x400;
}

void fn_1_1FE90(M756_MODEL *model)
{
    Hu3DModelShadowReset(model->id);
}

void fn_1_1FEC0(M756_MODEL *model)
{
    Hu3DModelShadowMapSet(model->id);
}

void fn_1_1FEF0(M756_MODEL *model, char *objName)
{
    Hu3DModelShadowMapObjSet(model->id, objName);
}

void fn_1_1FF28(M756_MODEL *model)
{
    Hu3DModelShadowMapReset(model->id);
}

void fn_1_1FF58(M756_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x8;
}

void fn_1_1FFBC(M756_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags |= 0x400;
}

void fn_1_2001C(M756_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags &= ~0x400;
}

/* Hides an object (flag 0x400 and scale 0). */
void fn_1_2007C(M756_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags |= 0x400;
    scale = M756_OBJ_SCALE(obj);
    scale->x = 0.0f;
    scale->y = 0.0f;
    scale->z = 0.0f;
}

void fn_1_20110(M756_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags &= ~0x400;
    scale = M756_OBJ_SCALE(obj);
    scale->x = 1.0f;
    scale->y = 1.0f;
    scale->z = 1.0f;
}

HuVecF *fn_1_201A4(M756_MODEL *model, char *objName, HuVecF *pos)
{
    Hu3DModelObjPosGet(model->id, objName, pos);
    return pos;
}

void fn_1_201F4(M756_MODEL *model, float time)
{
    Hu3DMotionTimeSet(model->id, time);
}

void fn_1_2022C(M756_MODEL *model, float time)
{
    Hu3DMotionOverlayTimeSet(model->id, time);
}

void fn_1_20264(M756_MODEL *model, float time)
{
    Hu3DMotionShapeTimeSet(model->id, time);
}

void fn_1_2029C(M756_MODEL *model, float start, float end)
{
    if (Hu3DMotionShiftIDGet(model->id) < 0) {
        Hu3DMotionStartEndSet(model->id, start, end);
    }
    else {
        Hu3DMotionShiftStartEndSet(model->id, start, end);
    }
}

float fn_1_20314(M756_MODEL *model)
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

float fn_1_20398(M756_MODEL *model)
{
    return Hu3DMotionOverlayTimeGet(model->id);
}

float fn_1_203CC(M756_MODEL *model)
{
    return Hu3DMotionShapeTimeGet(model->id);
}

float fn_1_20400(M756_MODEL *model)
{
    return Hu3DMotionMaxTimeGet(model->id);
}

float fn_1_20434(M756_MODEL *model)
{
    return Hu3DMotionOverlayMaxTimeGet(model->id);
}

float fn_1_20468(M756_MODEL *model)
{
    return Hu3DMotionShapeMaxTimeGet(model->id);
}

/* Motion speed, in frames per frame or (perSecond) frames per second. */
void fn_1_2049C(M756_MODEL *model, float speed, u8 perSecond)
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

void fn_1_205A4(M756_MODEL *model, float speed, u8 perSecond)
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

BOOL fn_1_20644(M756_MODEL *model)
{
    BOOL end = FALSE;
    if (Hu3DMotionShiftIDGet(model->id) < 0 && Hu3DMotionEndCheck(model->id)) {
        end = TRUE;
    }
    return end;
}

/* Shape motion end check (a looping shape motion never ends). */
u8 fn_1_206AC(M756_MODEL *model)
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

u8 fn_1_207D4(M756_MODEL *model)
{
    return Hu3DMotionOverlayEndCheck(model->id) != 0;
}

void fn_1_20818(M756_MODEL *model)
{
    Hu3DMotionCalc(model->id);
}

void fn_1_20848(M756_MODEL *model)
{
    Hu3DMotionOverlayReset(model->id);
}

void fn_1_20878(M756_MODEL *model, char *objName, u32 attr)
{
    Hu3DMotionNoMotSet(model->id, objName, attr);
}

void fn_1_208B8(M756_MODEL *model, char *objName, s16 hookId)
{
    Hu3DModelHookSet(model->id, objName, hookId);
}

void fn_1_208F8(M756_MODEL *model)
{
    Hu3DModelHookReset(model->id);
}

/* Moves model id to an object's position on this model. */
void fn_1_20928(M756_MODEL *model, char *objName, s16 id)
{
    HuVecF pos;
    Hu3DModelObjPosGet(model->id, objName, &pos);
    Hu3DModelPosSet(id, pos.x, pos.y, pos.z);
}

void fn_1_2097C(void)
{
    lbl_1_bss_3D0 = 1;
}

void fn_1_20990(void)
{
    lbl_1_bss_3D1 = 1;
}

char **fn_1_209A4(M756_VECTOR *vec, char **pos)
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


/* ---- a model with its own loaded motions (M756_MOTMODEL) ---- */

/* Loads a joint motion for the model and remembers it. */

/* Plays the motion (loading it first if needed) unless it is already playing. */

/* Blends into the motion unless it is already playing or being blended to. */

/* find_if predicate: the entry for this data number. */

/* The motion id for a data number, loading the motion the first time. */

/* vector<M756_MOTENT>::insert(pos, num, value) */

/* vector<char *>::erase */

/* ---- mt19937.cpp ---- */

static const u32 lbl_1_rodata_C88[2] = { 0, 0x9908B0DF };

void fn_1_20A34(M756_MT *mt, u32 seed)
{
    mt->mt[0] = seed;
    for (mt->index = 1; mt->index < 624; mt->index++) {
        mt->mt[mt->index] = 1812433253 * (mt->mt[mt->index - 1] ^ (mt->mt[mt->index - 1] >> 30)) + mt->index;
    }
}

void fn_1_20AA8(M756_MT *mt, u32 *key, u32 keyLen)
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

static inline u32 M756_MTNext(M756_MT *mt)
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

u32 fn_1_20C6C(M756_MT *mt)
{
    return M756_MTNext(mt);
}

s32 fn_1_20DF8(M756_MT *mt)
{
    return M756_MTNext(mt) >> 1;
}

/* [0, 1] */
float fn_1_20F90(M756_MT *mt)
{
    return 2.3283064e-10f * (float)M756_MTNext(mt);
}

/* [0, 1) */
float fn_1_21154(M756_MT *mt)
{
    return 2.3283064e-10f * (float)M756_MTNext(mt);
}

/* (0, 1) */
float fn_1_21318(M756_MT *mt)
{
    return 2.3283064e-10f * (0.5f + (float)M756_MTNext(mt));
}

/* [0, 1) with 53-bit resolution */
double fn_1_214EC(M756_MT *mt)
{
    u32 a = M756_MTNext(mt) >> 5;
    u32 b = M756_MTNext(mt) >> 6;
    return 1.1102230246251565e-16 * (67108864.0 * a + b);
}

/* [0, 1) with 23-bit resolution */
float fn_1_21864(M756_MT *mt)
{
    return 1.1920929e-07f * (float)(M756_MTNext(mt) >> 9);
}

/* ---- the player object (random.cpp holds the rest) ---- */

/* Pad number, or -1 for a computer player. */

static const u32 lbl_1_rodata_CC0[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };

/* TRUE when every human player's pad is unplugged or has rumble on. */

/* vector<u16>(num, value) */

/* ---- random.cpp ---- */

M756_MT lbl_1_bss_3D8;

static const u32 lbl_1_rodata_7A8[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };

void fn_1_21A34(u32 seed)
{
    fn_1_20A34(&lbl_1_bss_3D8, seed);
}

s32 fn_1_21A64(void)
{
    return fn_1_20DF8(&lbl_1_bss_3D8);
}

/* [0, max) */
s32 fn_1_21A8C(s32 max)
{
    s32 value;
    if (max == 0) {
        value = 0;
    }
    else {
        value = fn_1_20DF8(&lbl_1_bss_3D8) % max;
    }
    return value;
}

float fn_1_21AE8(void)
{
    return fn_1_21864(&lbl_1_bss_3D8);
}

float fn_1_21B10(float max)
{
    return max * fn_1_214EC(&lbl_1_bss_3D8);
}

float fn_1_21B48(float min, float max)
{
    return min + (max - min) * fn_1_20F90(&lbl_1_bss_3D8);
}

void fn_1_21B98(void)
{
    fn_1_20A34(&lbl_1_bss_3D8, 5489);
}

/* The library's static initialisers and finaliser, in target order. */
__declspec(section ".ctors") static void (*const lbl_1_lib_ctors[])(void) = { fn_1_1E190, fn_1_1ECF8, fn_1_21B98, };
__declspec(section ".dtors") static void (*const lbl_1_lib_dtors[])(void) = { fn_1_12060, };
