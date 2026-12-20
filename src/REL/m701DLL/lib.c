#include "REL/m701DLL.h"
#include "REL/m701DLL_vec.h"

/* ---- 3D sound (no RCS Id: the end of the game's own files) ---- */

M701_PANINFO lbl_1_data_7D8[16] = { { 48, 80, 1.2f } };
M701_VOLINFO lbl_1_data_898 = { 32, 110, 20000.0f, 100.0f };

static inline HU3D_CAMERA *M701_CameraGet(u16 mask)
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

static inline M701_PANINFO *M701_PanInfoGet(u16 mask)
{
    s32 i;
    M701_PANINFO *info = lbl_1_data_7D8;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            return info;
        }
    }
    return lbl_1_data_7D8;
}

static inline s32 M701_VolumeCalc(float dist)
{
    M701_VOLINFO *vol = &lbl_1_data_898;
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

static inline void M701_PanSet(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    s32 i;
    M701_PANINFO *info = lbl_1_data_7D8;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            info->panMin = panMin;
            info->panMax = panMax;
            info->aspect = aspect;
        }
    }
}

static inline float M701_Project(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M701_PANINFO *info)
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

static inline s16 M701_PanCalc(HuVecF *screen, M701_PANINFO *info)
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

static inline float M701_CameraDist(u16 mask, HuVecF *pos)
{
    HU3D_CAMERA *cam = M701_CameraGet(mask);
    HuVecF dir;
    PSVECSubtract(&cam->pos, pos, &dir);
    return PSVECMag(&dir);
}

/* Pan of a 3D position as seen from the first camera in mask. */
static inline s16 M701_PanGet(u16 mask, HuVecF *pos)
{
    M701_PANINFO *info = M701_PanInfoGet(mask);
    HU3D_CAMERA *cam = M701_CameraGet(mask);
    HuVecF screen;
    M701_Project(pos, &screen, cam, info);
    return M701_PanCalc(&screen, info);
}

HU3D_CAMERA *fn_1_DC50(u16 mask)
{
    return M701_CameraGet(mask);
}

M701_PANINFO *fn_1_DCB4(u16 mask)
{
    return M701_PanInfoGet(mask);
}

float fn_1_DD18(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M701_PANINFO *info)
{
    return M701_Project(pos, out, cam, info);
}

s32 fn_1_DE6C(float dist)
{
    return M701_VolumeCalc(dist);
}

s16 fn_1_DF60(HuVecF *screen, M701_PANINFO *info)
{
    return M701_PanCalc(screen, info);
}

s32 fn_1_E050(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_E078(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_E0A0(s32 volMin, s32 volMax, float distNear, float distFar)
{
    M701_VOLINFO *vol = &lbl_1_data_898;
    vol->volMin = volMin;
    vol->volMax = volMax;
    vol->distNear = distNear;
    vol->distFar = distFar;
}

void fn_1_E0CC(void) { }

void fn_1_E0D0(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    M701_PanSet(mask, panMin, panMax, aspect);
}

void fn_1_E130(s32 layout)
{
    switch (layout) {
        case 0:
            M701_PanSet(1, 48, 80, 1.2f);
            break;
        case 1:
            M701_PanSet(3, 48, 80, 2.4f);
            break;
        case 2:
            M701_PanSet(1, 48, 64, 0.6f);
            M701_PanSet(2, 64, 80, 0.6f);
            break;
        case 3:
            M701_PanSet(5, 48, 64, 1.2f);
            M701_PanSet(10, 64, 80, 1.2f);
            break;
        case 4:
            M701_PanSet(1, 48, 56, 0.3f);
            M701_PanSet(2, 56, 64, 0.3f);
            M701_PanSet(4, 64, 72, 0.3f);
            M701_PanSet(8, 72, 80, 0.3f);
            break;
    }
}

s32 fn_1_E558(u16 camMask, HuVecF *pos)
{
    return M701_VolumeCalc(M701_CameraDist(camMask, pos));
}

s16 fn_1_E6DC(u16 mask, HuVecF *pos)
{
    return M701_PanGet(mask, pos);
}

void fn_1_E974(u16 mask, HuVecF *pos, s32 *vol, s32 *pan)
{
    M701_PANINFO *info = M701_PanInfoGet(mask);
    HU3D_CAMERA *cam = M701_CameraGet(mask);
    HuVecF screen;
    float dist = M701_Project(pos, &screen, cam, info);
    *vol = (s16)M701_VolumeCalc(dist);
    *pan = M701_PanCalc(&screen, info);
}

s32 fn_1_ED54(u16 mask, s32 seId, HuVecF *pos)
{
    return HuAudFXPlayPan(seId, M701_PanGet(mask, pos));
}

void fn_1_F014(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    HuAudFXPlayDelayPan(seId, M701_PanGet(mask, pos), delay);
}

s32 fn_1_F2DC(u16 mask, s32 seId, HuVecF *pos)
{
    M701_PANINFO *info = M701_PanInfoGet(mask);
    HU3D_CAMERA *cam = M701_CameraGet(mask);
    HuVecF screen;
    float dist = M701_Project(pos, &screen, cam, info);
    s32 vol = M701_VolumeCalc(dist);
    return HuAudFXPlayVolPan(seId, vol, M701_PanCalc(&screen, info));
}

void fn_1_F6D4(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    M701_PANINFO *info = M701_PanInfoGet(mask);
    HU3D_CAMERA *cam = M701_CameraGet(mask);
    HuVecF screen;
    float dist = M701_Project(pos, &screen, cam, info);
    s32 vol = M701_VolumeCalc(dist);
    HuAudFXPlayDelayVolPan(seId, vol, M701_PanCalc(&screen, info), delay);
}

s16 fn_1_FAD4(u16 mask, s32 seNo, HuVecF *pos)
{
    s16 pan = M701_PanGet(mask, pos);
    HuAudFXPanning(seNo, pan);
    return pan;
}

void fn_1_FDA4(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M701_PanGet(mask, pos));
}

BOOL fn_1_10064(u16 mask, s32 seNo, HuVecF *pos)
{
    return HuAudFXVolSet(seNo, M701_VolumeCalc(M701_CameraDist(mask, pos))) == 0;
}

void fn_1_10204(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoiceVolSet(charNo, M701_VolumeCalc(M701_CameraDist(mask, pos)));
}

void fn_1_1039C(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M701_PanGet(mask, pos));
    CharModelVoiceVolSet(charNo, M701_VolumeCalc(M701_CameraDist(mask, pos)));
}

BOOL fn_1_107E8(s32 seNo, s16 pitch)
{
    return HuAudFXPitchSet(seNo, pitch) == 0;
}

/* ---- Sprite animation cache: std::map<u32 dataNum, ANIMDATA *> ---- */

M701_TREE *lbl_1_bss_D8;


#define M701_TREE_PARENT(node) ((M701_TREENODE *)((node)->parentColor & ~1))
#define M701_TREE_RED(node) ((node)->parentColor & 1)
#define M701_TREE_END(tree) ((M701_TREENODE *)&(tree)->root)

static inline M701_TREE *M701_AnimCacheCreate(void)
{
    M701_TREE *tree = lbl_1_bss_D8;
    if (tree == NULL) {
        tree = fn_1_1206C(sizeof(M701_TREE));
        if (tree) {
            u8 comp;
            u8 alloc;
            lbl_1_bss_D8 = tree;
            fn_1_115CC(tree, &comp, &alloc);
        }
    }
    return tree;
}

static inline void M701_TreeClear(M701_TREE *tree)
{
    if (tree && tree->root) {
        fn_1_11160(tree, tree->root);
    }
}

static inline ANIMDATA *M701_AnimCacheGet(u32 dataNum)
{
    M701_TREE *tree = lbl_1_bss_D8;
    M701_TREENODE *it;
    ANIMDATA *anim;
    fn_1_11054(&it, tree, &dataNum);
    if (it != M701_TREE_END(tree)) {
        return it->value;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_10F2C(tree, &dataNum)->value = anim;
    HuSprAnimLock(anim);
    return anim;
}

M701_TREE *fn_1_10820(void)
{
    return M701_AnimCacheCreate();
}

M701_TREE *fn_1_108A0(M701_TREE *tree, s16 del)
{
    if (tree) {
        M701_TreeClear(tree);
        if (del > 0) {
            fn_1_1216C(tree);
        }
    }
    return tree;
}

void fn_1_10924(void)
{
    M701_TREE *tree = lbl_1_bss_D8;
    if (tree) {
        M701_TreeClear(tree);
        if (tree) {
            lbl_1_bss_D8 = NULL;
        }
        fn_1_1216C(tree);
    }
}

ANIMDATA *fn_1_109C0(u32 dataNum)
{
    return M701_AnimCacheGet(dataNum);
}

M701_TREE *fn_1_10A80(void)
{
    return M701_AnimCacheCreate();
}

void fn_1_10B00(void)
{
    M701_TREE *tree = lbl_1_bss_D8;
    if (tree) {
        M701_TreeClear(tree);
        if (tree) {
            lbl_1_bss_D8 = NULL;
        }
        fn_1_1216C(tree);
    }
}

void fn_1_10B9C(u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    while (dataNum != end) {
        M701_AnimCacheGet(*dataNum++);
    }
}

ANIMDATA *fn_1_10C8C(u32 dataNum)
{
    return M701_AnimCacheGet(dataNum);
}

void fn_1_10D68(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT)
{
    ANIMDATA *anim = M701_AnimCacheGet(dataNum);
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

M701_TREE *fn_1_10EB0(M701_TREE *tree, s16 del)
{
    if (tree) {
        M701_TreeClear(tree);
        if (del > 0) {
            fn_1_1216C(tree);
        }
    }
    return tree;
}

/* operator[]: find the key or insert it with a NULL value. */
M701_TREEPAIR *fn_1_10F2C(M701_TREE *tree, u32 *key)
{
    M701_TREENODE *found = NULL;
    M701_TREENODE *parent = M701_TREE_END(tree);
    M701_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M701_TREEPAIR pair;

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
        return (M701_TREEPAIR *)&fn_1_1160C(tree, parent, left, leftmost, &pair)->key;
    }
    return (M701_TREEPAIR *)&found->key;
}

/* find(): lower bound, then end() unless the keys are equal. */
void fn_1_11054(M701_TREENODE **result, M701_TREE *tree, u32 *key)
{
    M701_TREENODE *node = tree->root;
    M701_TREENODE *lower = M701_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M701_TREE_END(tree) || *key < lower->key) {
        *result = M701_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

void fn_1_11DA0(void *alloc);
void fn_1_11DA4(M701_TREE *tree);
void fn_1_11DD0(void *alloc, void *pair);

/* Destroys a subtree (the target inlines two levels of the recursion). */
void fn_1_11160(M701_TREE *tree, M701_TREENODE *node)
{
    if (node->left) {
        fn_1_11160(tree, node->left);
    }
    if (node->right) {
        fn_1_11160(tree, node->right);
    }
    fn_1_11DD0(fn_1_115C8(tree), &node->key);
    fn_1_11DA8(fn_1_115C0(tree), node, 1);
}

void *fn_1_115C0(M701_TREE *tree)
{
    return &tree->root;
}

void *fn_1_115C8(M701_TREE *tree)
{
    return tree;
}

M701_TREE *fn_1_115CC(M701_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M701_TREE_END(tree);
    return tree;
}

M701_TREENODE *fn_1_1160C(M701_TREE *tree, M701_TREENODE *parent, u8 left, u8 leftmost, M701_TREEPAIR *pair)
{
    M701_TREENODE *node;
    if (tree->size > (u32)-2) {
        fprintf(M701_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1206C(sizeof(M701_TREENODE));
    if (node == NULL) {
        fprintf(M701_STDERR, "Memory allocation failure");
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
    fn_1_11774(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* Red-black rebalance after an insert. */
void fn_1_11774(M701_TREENODE *x, M701_TREENODE *root)
{
    M701_TREENODE *y;
    x->parentColor |= 1;
    while (x != root && M701_TREE_RED(M701_TREE_PARENT(x))) {
        M701_TREENODE *parent = M701_TREE_PARENT(x);
        M701_TREENODE *grand = M701_TREE_PARENT(parent);
        if (parent == grand->left) {
            y = grand->right;
            if (y && M701_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->right) {
                    x = parent;
                    fn_1_11C7C(x, &root);
                }
                M701_TREE_PARENT(x)->parentColor &= ~1;
                M701_TREE_PARENT(M701_TREE_PARENT(x))->parentColor |= 1;
                fn_1_11BB4(M701_TREE_PARENT(M701_TREE_PARENT(x)), &root);
            }
        }
        else {
            y = grand->left;
            if (y && M701_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->left) {
                    x = parent;
                    fn_1_11BB4(x, &root);
                }
                M701_TREE_PARENT(x)->parentColor &= ~1;
                M701_TREE_PARENT(M701_TREE_PARENT(x))->parentColor |= 1;
                fn_1_11C7C(M701_TREE_PARENT(M701_TREE_PARENT(x)), &root);
            }
        }
    }
    root->parentColor &= ~1;
}

/* Rotate right. */
void fn_1_11BB4(M701_TREENODE *x, M701_TREENODE **root)
{
    M701_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M701_TREE_PARENT(x)->left) {
        M701_TREE_PARENT(x)->left = y;
    }
    else {
        M701_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* Rotate left. */
void fn_1_11C7C(M701_TREENODE *x, M701_TREENODE **root)
{
    M701_TREENODE *y = x->right;
    if (*root == x) {
        *root = y;
    }
    x->right = y->left;
    if (y->left) {
        y->left->parentColor = (u32)x | (y->left->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M701_TREE_PARENT(x)->left) {
        M701_TREE_PARENT(x)->left = y;
    }
    else {
        M701_TREE_PARENT(x)->right = y;
    }
    y->left = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

M701_TREE *fn_1_11D44(M701_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_D8 = NULL;
        if (del > 0) {
            fn_1_1216C(tree);
        }
    }
    return tree;
}

void fn_1_11DA0(void *alloc) { }

void fn_1_11DA4(M701_TREE *tree) { }

void fn_1_11DA8(void *alloc, M701_TREENODE *node, s32 num)
{
    fn_1_1216C(node);
}

void fn_1_11DD0(void *alloc, void *pair) { }

/* ---- heap.cpp ---- */

extern const s32 lbl_1_rodata_248; /* heap size */
extern const s32 lbl_1_rodata_24C; /* heap kind */

M701_MEMMAN *lbl_1_bss_E0;


static inline void *M701_HeapAlloc(s32 size)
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

void *fn_1_11DD4(s32 size)
{
    return M701_HeapAlloc(size);
}

void fn_1_11E58(void)
{
    if (lbl_1_bss_E0 == NULL) {
        s32 size = lbl_1_rodata_248;
        lbl_1_bss_E0 = fn_1_122C8(M701_HeapAlloc(size), size);
    }
}

/* __register_global_object */

/* __destroy_global_chain */

/* ---- MSL pointer-to-member runtime (ptmf), as in m717 sub6 ---- */
#ifdef __MWERKS__
/* __ptmf_test: nonzero if the member pointer is set. */
asm s32 fn_1_11F24(register void *ptmf)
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
asm s32 fn_1_11F54(register void *a, register void *b)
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
asm void fn_1_11F90(void)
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
asm void fn_1_11FC4(void)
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
asm void fn_1_11FF8(void)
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
asm void fn_1_12020(void)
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
asm void *fn_1_12048(register s32 offset, register void *src, register void *dst)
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

void *fn_1_1206C(u32 size)
{
    void *ptr;
    if (lbl_1_bss_E0 == NULL) {
        fn_1_11E58();
    }
    ptr = fn_1_124B8(lbl_1_bss_E0, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void *fn_1_120EC(u32 size)
{
    void *ptr;
    if (lbl_1_bss_E0 == NULL) {
        fn_1_11E58();
    }
    ptr = fn_1_124B8(lbl_1_bss_E0, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void fn_1_1216C(void *ptr)
{
    if (!lbl_1_bss_E0) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_12318(lbl_1_bss_E0, ptr);
}

void fn_1_121D0(void *ptr)
{
    if (!lbl_1_bss_E0) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_12318(lbl_1_bss_E0, ptr);
}

/* ---- heap.cpp: the block allocator ---- */

/* Takes size bytes from a free block, splitting it when 32 bytes or more are left. */
void *fn_1_12234(M701_MEMMAN *man, M701_MEMBLOCK *block, s32 size)
{
    M701_MEMBLOCK *rest;
    s32 restSize;
    if (block == NULL) {
        return NULL;
    }
    restSize = block->size - size;
    if (restSize < 32) {
        block->size = -block->size;
        return block + 1;
    }
    rest = (M701_MEMBLOCK *)((u8 *)block + size);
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

M701_MEMMAN *fn_1_122C8(void *buf, s32 size)
{
    M701_MEMMAN *man = buf;
    fn_1_12440(man, man + 1, size - sizeof(M701_MEMMAN));
    return man;
}

void fn_1_12318(M701_MEMMAN *man, void *ptr)
{
    M701_MEMBLOCK *block;
    M701_MEMBLOCK *next;
    M701_MEMBLOCK *prev;
    if (ptr == NULL) {
        return;
    }
    block = (M701_MEMBLOCK *)ptr - 1;
    block->size = -block->size;
    block->freeNext = man->freeList;
    man->freeList = block;
    next = block->next;
    if (next->size > 0 && next > block) {
        block->size += next->size;
        block->next = next->next;
        next->next->prev = block;
        fn_1_123FC(man, next);
    }
    prev = block->prev;
    if (prev->size > 0 && prev < block) {
        prev->size += block->size;
        prev->next = block->next;
        prev->next->prev = prev;
        fn_1_123FC(man, block);
    }
}

/* Unlinks a block from the free list. */
void fn_1_123FC(M701_MEMMAN *man, M701_MEMBLOCK *block)
{
    M701_MEMBLOCK **link;
    man->freeNum--;
    for (link = &man->freeList; *link != block; link = &(*link)->freeNext) { }
    *link = block->freeNext;
}

void fn_1_12440(M701_MEMMAN *man, void *start, s32 size)
{
    M701_MEMBLOCK *first = (M701_MEMBLOCK *)(((u32)start + 31) & ~31);
    size = (size - ((u32)first - (u32)start)) & ~31;
    man->freeList = first;
    man->freeNum = 1;
    man->first = first;
    first->next = first;
    first->prev = first;
    first->size = size;
    first->freeNext = NULL;
}

void *fn_1_124B8(M701_MEMMAN *man, u32 size)
{
    size = ((size + 31) & ~31) + sizeof(M701_MEMBLOCK);
    return fn_1_12234(man, fn_1_12520(man, size), size);
}

/* First fit: removes and returns the first free block of at least size bytes. */
M701_MEMBLOCK *fn_1_12520(M701_MEMMAN *man, u32 size)
{
    M701_MEMBLOCK **link = &man->freeList;
    while (*link) {
        M701_MEMBLOCK *block = *link;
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

static inline float M701_AngleWrap(M701_WRAPANGLE *a, float x)
{
    if (x < a->min) {
        return a->max - fmod(a->min - x, a->range);
    }
    else if (x >= a->max) {
        return a->min + fmod(x - a->max, a->range);
    }
    return x;
}

M701_COMPAD *fn_1_12578(M701_COMPAD *pad, u16 camBit, float dir)
{
    pad->camBit = camBit;
    fn_1_12CB8(&pad->dir, -3.1415927f, 3.1415927f, dir);
    pad->stickX = 0.0f;
    pad->stickY = 0.0f;
    pad->btnDown = 0;
    pad->btn = 0;
    return pad;
}

M701_COMPAD *fn_1_1260C(M701_COMPAD *pad, s16 del)
{
    if (pad && del > 0) {
        fn_1_1216C(pad);
    }
    return pad;
}

void fn_1_12658(M701_COMPAD *pad, float dir)
{
    fn_1_12B28(&pad->dir, dir);
    pad->stickX = 0.0f;
    pad->stickY = 0.0f;
    pad->btnDown = 0;
    pad->btn = 0;
}

void fn_1_126C0(M701_COMPAD *pad, u32 btn)
{
    pad->btn |= btn;
}

void fn_1_126D0(M701_COMPAD *pad, u32 btn)
{
    pad->btnDown |= btn;
}

void fn_1_126E0(M701_COMPAD *pad)
{
    pad->btnDown |= 0x200;
}

void fn_1_126F0(M701_COMPAD *pad)
{
    pad->btnDown |= 0x100;
}

void fn_1_12700(M701_COMPAD *pad)
{
    pad->btn |= 0x100;
}

/* Turns the stick toward dir (seen from the pad's camera) at the given rate (0.1 to 1). */
void fn_1_12710(M701_COMPAD *pad, HuVecF *dir, float rate)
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

    v = lbl_1_rodata_984;
    v.x = dir->x;
    v.z = dir->z;
    Hu3DCameraPosGet(pad->camBit, &pos, &up, &target);
    target.y = pos.y;
    C_MTXLookAt(mtx, &pos, &up, &target);
    PSMTXMultVecSR(mtx, &v, &v);
    ang = atan2(v.x, v.z);
    half = fn_1_12B64(&pad->dir, ang) * 0.5f;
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
    fn_1_12BA0(&pad->dir, ang, r);
    pad->stickX = mag * sin(fn_1_12CB0(&pad->dir));
    pad->stickY = -mag * cos(fn_1_12CB0(&pad->dir));
}

static inline float M701_Clamp1(float x)
{
    if (x < -1.0f) {
        return -1.0f;
    }
    if (x > 1.0f) {
        return 1.0f;
    }
    return x;
}

/* Hands the stick and buttons to the minigame player, then lets the stick settle. */
void fn_1_12940(M701_COMPAD *pad, MGPLAYER *player)
{
    s32 x = 56.0f * M701_Clamp1(pad->stickX / 10.0f);
    s32 y = 56.0f * M701_Clamp1(pad->stickY / 10.0f);

    MgPlayerPadSet(player, x, y, pad->btnDown, pad->btn | pad->btnDown);
    fn_1_12ADC(pad);
}

void fn_1_12ADC(M701_COMPAD *pad)
{
    pad->stickX = pad->stickX * 0.9;
    pad->stickY = pad->stickY * 0.9;
    pad->btnDown = 0;
    pad->btn = 0;
}

void fn_1_12B28(M701_WRAPANGLE *a, float x)
{
    a->value = fn_1_12C14(a, x);
}

float fn_1_12B64(M701_WRAPANGLE *a, float x)
{
    return fn_1_12E1C(a, a->value, x);
}

void fn_1_12BA0(M701_WRAPANGLE *a, float x, double rate)
{
    float d = fn_1_12E1C(a, a->value, x);
    a->value = fn_1_12C14(a, a->value + rate * d);
}

float fn_1_12C14(M701_WRAPANGLE *a, float x)
{
    return M701_AngleWrap(a, x);
}

float fn_1_12CB0(M701_WRAPANGLE *a)
{
    return a->value;
}

M701_WRAPANGLE *fn_1_12CB8(M701_WRAPANGLE *a, float lo, float hi, float x)
{
    a->min = lo < hi ? lo : hi;
    a->max = lo > hi ? lo : hi;
    a->range = a->max - a->min;
    a->value = M701_AngleWrap(a, x);
    return a;
}

/* The shortest signed step from one angle to another. */
float fn_1_12E1C(M701_WRAPANGLE *a, float from, float to)
{
    float t = M701_AngleWrap(a, to);
    float f = M701_AngleWrap(a, from);
    float d = t - f;
    float ad = d < 0.0f ? -d : d;

    if (ad < a->range * 0.5f) {
        return d;
    }
    return (a->range - ad) * (d < 0.0f ? 1 : -1);
}

/* ---- camera.cpp ---- */


/* Turns the view: pitch about the camera's right axis, then yaw about world Y. */
void fn_1_13034(M701_CAMERA *cam, float pitch, float yaw)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    Mtx pitchMtx;
    Mtx yawMtx;

    fn_1_13418(cam, &right, &up, &back);
    PSMTXRotAxisRad(pitchMtx, &right, 0.017453292f * pitch);
    PSMTXRotRad(yawMtx, 'Y', 0.017453292f * yaw);
    PSMTXConcat(pitchMtx, yawMtx, rot);
    PSMTXMultVecSR(rot, &back, &back);
    PSMTXMultVecSR(rot, &up, &cam->up);
    PSVECSubtract(&cam->pos, &back, &cam->target);
}

/* Sets the pitch (degrees) about the camera's right axis. */
void fn_1_130F8(M701_CAMERA *cam, float pitch)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    float xx, zz;
    float len;

    fn_1_13418(cam, &right, &up, &back);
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
void fn_1_13350(M701_CAMERA *cam, float roll)
{
    HuVecF dir;
    Mtx rot;
    PSVECSubtract(&cam->target, &cam->pos, &dir);
    PSMTXRotAxisRad(rot, &dir, 0.017453292f * roll);
    PSMTXMultVec(rot, &cam->up, &cam->up);
}

/* Levels the camera: up becomes perpendicular to the right axis in the horizontal plane. */
void fn_1_133BC(M701_CAMERA *cam)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    fn_1_13418(cam, &right, &up, &back);
    right.y = 0.0f;
    PSVECCrossProduct(&back, &right, &cam->up);
}

void fn_1_13418(M701_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back)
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

void fn_1_134C0(M701_CAMERA *cam, Mtx out)
{
    C_MTXLookAt(out, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(out, out);
}


/* Moves the camera by a vector given in view space. */
void fn_1_13514(M701_CAMERA *cam, HuVecF *ofs)
{
    Mtx m;
    HuVecF world;
    C_MTXLookAt(m, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(m, m);
    PSMTXMultVecSR(m, ofs, &world);
    fn_1_1357C(cam, &world);
}

void fn_1_1357C(M701_CAMERA *cam, HuVecF *ofs)
{
    PSVECAdd(ofs, &cam->target, &cam->target);
    PSVECAdd(ofs, &cam->pos, &cam->pos);
}

void fn_1_135D0(M701_CAMERA *cam)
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
void fn_1_13664(M701_CAMERA *cam, HuVecF *pos)
{
    HuVecF ofs;
    PSVECSubtract(pos, &cam->pos, &ofs);
    cam->pos.x = pos->x;
    cam->pos.y = pos->y;
    cam->pos.z = pos->z;
    PSVECAdd(&cam->target, &ofs, &cam->target);
}

/* Moves the camera to the point t of the way from a to b, keeping the view direction. */
void fn_1_136D0(M701_CAMERA *cam, HuVecF *a, HuVecF *b, float t)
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

void fn_1_13788(M701_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosSetV(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_137C8(M701_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_13808(M701_CAMERA *cam)
{
    Hu3DShadowPosSet(&cam->pos, &cam->up, &cam->target);
}

/* ---- camera_ut0.cpp ---- */


static inline void M701_CamFitInit(M701_CAMFIT *fit)
{
    fit->pts.cap = 0;
    fit->pts.size = 0;
    fit->pts.data = NULL;
    fit->rad.cap = 0;
    fit->rad.size = 0;
    fit->rad.data = NULL;
}

static inline void M701_CamFitKill(M701_CAMFIT *fit)
{
    if (fit->rad.data) {
        fn_1_1216C(fit->rad.data);
    }
    fn_1_1558C(&fit->pts, 0);
}

/* Moves cam so that every target sphere fits in the view; returns the distance. */
float fn_1_13840(M701_CAMERA *cam, M701_FITVIEW *view, M701_VECTOR *targets)
{
    M701_CAMFIT fit;
    float dist;
    M701_CamFitInit(&fit);
    fn_1_13D54(&fit, cam, view, targets);
    dist = fit.dist;
    M701_CamFitKill(&fit);
    return dist;
}

M701_CAMFIT *fn_1_1390C(M701_CAMFIT *fit, s16 del)
{
    if (fit) {
        if (&fit->rad && &fit->rad && &fit->rad && fit->rad.data) {
            fn_1_1216C(fit->rad.data);
        }
        if (&fit->pts && &fit->pts) {
            fn_1_1558C(&fit->pts, 0);
        }
        if (del > 0) {
            fn_1_1216C(fit);
        }
    }
    return fit;
}

M701_VECTOR *fn_1_139D8(M701_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1216C(vec->data);
        }
        if (del > 0) {
            fn_1_1216C(vec);
        }
    }
    return vec;
}

M701_VECTOR *fn_1_13A6C(M701_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1216C(vec->data);
        }
        if (del > 0) {
            fn_1_1216C(vec);
        }
    }
    return vec;
}

/* As fn_1_13840 for one target. */
float fn_1_13AF8(M701_CAMERA *cam, M701_FITVIEW *view, M701_FITTARGET *target)
{
    M701_VECTOR targets;
    M701_CAMFIT fit;
    float dist;
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_14AEC(&targets, 1, &target);
    M701_CamFitInit(&fit);
    fn_1_13D54(&fit, cam, view, &targets);
    dist = fit.dist;
    M701_CamFitKill(&fit);
    if (targets.data) {
        fn_1_1216C(targets.data);
    }
    return dist;
}

M701_VECTOR *fn_1_13C34(M701_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1216C(vec->data);
        }
        if (del > 0) {
            fn_1_1216C(vec);
        }
    }
    return vec;
}

M701_VECTOR *fn_1_13CC8(M701_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1216C(vec->data);
        }
        if (del > 0) {
            fn_1_1216C(vec);
        }
    }
    return vec;
}


void fn_1_13D54(M701_CAMFIT *fit, M701_CAMERA *cam, M701_FITVIEW *view, M701_VECTOR *targets)
{
    if (fn_1_13DE4(fit, cam, targets) > 0) {
        fn_1_13FAC(fit, view);
        fn_1_1414C(fit);
        fn_1_14424(fit);
        fn_1_144F8(fit, view);
        fn_1_14808(fit, cam);
    }
}

/* Collects the targets with a radius, in view space. */
s32 fn_1_13DE4(M701_CAMFIT *fit, M701_CAMERA *cam, M701_VECTOR *targets)
{
    s32 num = targets->size;
    s32 i;
    if (num <= 0) {
        return 0;
    }
    C_MTXLookAt(fit->view, &cam->pos, &cam->up, &cam->target);
    fn_1_15530(&fit->pts);
    fit->rad.size = 0;
    fn_1_1530C(&fit->pts, num);
    fn_1_14BE4(&fit->rad, num);
    for (i = 0; i < num; i++) {
        M701_FITTARGET *target = ((M701_FITTARGET **)targets->data)[i];
        float radius = target->radius;
        if (!(radius <= 0.0f)) {
            fn_1_14D18(&fit->pts, (HuVecF *)fit->pts.data + fit->pts.size, 1, &target->pos);
            fn_1_3970(&fit->rad, (u32 *)fit->rad.data + fit->rad.size, 1, (u32 *)&radius);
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

void fn_1_13FAC(M701_CAMFIT *fit, M701_FITVIEW *view)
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
void fn_1_1414C(M701_CAMFIT *fit)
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

void fn_1_14424(M701_CAMFIT *fit)
{
    fit->halfW = (fit->maxX - fit->minX) * 0.5f / fit->scaleX;
    fit->halfH = (fit->maxY - fit->minY) * 0.5f / fit->scaleY;
    fit->dist = (fit->halfW > fit->halfH) ? fit->halfW : fit->halfH;
}

/* Widens the bounds to the view's aspect ratio and adds the margins. */
void fn_1_144F8(M701_CAMFIT *fit, M701_FITVIEW *view)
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

void fn_1_14808(M701_CAMFIT *fit, M701_CAMERA *cam)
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

void fn_1_148D0(M701_FITVIEW *view)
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
void fn_1_14964(M701_FITVIEW *view, u16 bit)
{
    float fov;
    float near;
    float far;
    Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
    Hu3DCameraPerspectiveSet(bit, 57.29578f * view->fov, near, far, view->w / view->h);
}

/* Reads the fov of a Hu3D camera into the view (in radians). */
void fn_1_149DC(M701_FITVIEW *view, u16 bit)
{
    float tmp;
    Hu3DCameraPerspectiveGet(bit, &view->fov, &tmp, &tmp);
    view->fov = 0.017453292f * view->fov;
}

M701_VECTOR *fn_1_14A34(M701_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_1558C(vec, 0);
        }
        if (del > 0) {
            fn_1_1216C(vec);
        }
    }
    return vec;
}

M701_VECTOR *fn_1_14A94(M701_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1558C(vec, 0);
        if (del > 0) {
            fn_1_1216C(vec);
        }
    }
    return vec;
}

void fn_1_14AEC(M701_VECTOR *vec, s32 num, void *value)
{
    if (num) {
        u32 *data;
        u32 n;
        if ((u32)num > 0x3FFFFFFF) {
            fprintf(M701_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_1206C(num * 4);
        if (data == NULL) {
            fprintf(M701_STDERR, "Memory allocation failure");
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

void fn_1_14BE4(M701_VECTOR *vec, u32 num)
{
    M701_VectorReserve(vec, num, 4, 0x3FFFFFFF);
}

void fn_1_14D18(M701_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    M701_VectorInsert(vec, pos, num, value, sizeof(HuVecF), 0x15555555);
}

void fn_1_1530C(M701_VECTOR *vec, u32 num)
{
    M701_VectorReserve(vec, num, sizeof(HuVecF), 0x15555555);
}

void fn_1_15530(M701_VECTOR *vec)
{
    vec->size = 0;
}

void *fn_1_1558C(M701_VECTOR *vec, s16 del)
{
    if (vec) {
        vec->size = 0;
        if (vec->data) {
            fn_1_1216C(vec->data);
        }
        if (del > 0) {
            fn_1_1216C(vec);
        }
    }
    return vec;
}

/* ---- camera_ut1.cpp ---- */

static inline void M701_CamFromQuat(M701_CAMERA *cam, HuVecF *pos, Quaternion *rot)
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

void fn_1_15630(M701_CAMERA *cam, M701_CAMQUAT *src)
{
    M701_CamFromQuat(cam, &src->pos, &src->rot);
}

void fn_1_156D0(M701_CAMERA *cam, M701_CAMQUAT *dst)
{
    Mtx m;
    fn_1_134C0(cam, m);
    dst->pos.x = cam->pos.x;
    dst->pos.y = cam->pos.y;
    dst->pos.z = cam->pos.z;
    C_QUATMtx(&dst->rot, m);
}

/* Blends two cameras given as position and orientation. */
void fn_1_15734(M701_CAMERA *cam, M701_CAMQUAT *a, M701_CAMQUAT *b, float t)
{
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    C_QUATSlerp(&a->rot, &b->rot, &rot, t);
    PSVECScale(&a->pos, &va, 1.0f - t);
    PSVECScale(&b->pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M701_CamFromQuat(cam, &pos, &rot);
}

/* Blends two look-at cameras. */
void fn_1_15844(M701_CAMERA *cam, M701_CAMERA *a, M701_CAMERA *b, float t)
{
    Mtx m;
    M701_CAMQUAT qa;
    M701_CAMQUAT qb;
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    fn_1_134C0(a, m);
    qa.pos.x = a->pos.x;
    qa.pos.y = a->pos.y;
    qa.pos.z = a->pos.z;
    C_QUATMtx(&qa.rot, m);
    fn_1_134C0(b, m);
    qb.pos.x = b->pos.x;
    qb.pos.y = b->pos.y;
    qb.pos.z = b->pos.z;
    C_QUATMtx(&qb.rot, m);
    C_QUATSlerp(&qa.rot, &qb.rot, &rot, t);
    PSVECScale(&qa.pos, &va, 1.0f - t);
    PSVECScale(&qb.pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M701_CamFromQuat(cam, &pos, &rot);
}

/* ---- chara_motion.cpp ---- */


void *lbl_1_data_978[8] = { NULL, NULL, NULL, NULL, fn_1_15D2C, fn_1_15D24, fn_1_15A4C, fn_1_15CC4 };

M701_CAMMOTION *fn_1_159B4(M701_CAMMOTION *cam, u32 dataNum, u16 camBit)
{
    cam->model.id = -1;
    fn_1_1B4D0(&cam->listener, 1002);
    cam->vtbl = lbl_1_data_978;
    cam->listener.vtbl = &lbl_1_data_978[2];
    cam->motion = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_15ADC(cam, camBit);
    fn_1_1F64C(&cam->model, 0x40000002);
    return cam;
}

M701_CAMMOTION *fn_1_15A4C(M701_CAMMOTION *cam, s16 del)
{
    if (cam) {
        cam->vtbl = lbl_1_data_978;
        cam->listener.vtbl = &lbl_1_data_978[2];
        Hu3DMotionKill(cam->motion);
        fn_1_1B5AC(&cam->listener, 0);
        if (cam) {
            fn_1_1F604(&cam->model, -1);
        }
        if (del > 0) {
            fn_1_1216C(cam);
        }
    }
    return cam;
}

void fn_1_15ADC(M701_CAMMOTION *cam, u16 camBit)
{
    fn_1_1F604(&cam->model, Hu3DModelCameraCreate(cam->motion, camBit));
    Hu3DCameraMotionStart(cam->model.id, camBit);
    fn_1_1F9E0(&cam->model, 0);
    fn_1_207A8(&cam->model, 1.0f, 1);
}

void fn_1_15B68(M701_CAMMOTION *cam, u16 camBit)
{
    if (fn_1_15C18(cam)) {
        Hu3DCameraMotionOn(cam->model.id, camBit);
    }
}

void fn_1_15BC4(M701_CAMMOTION *cam)
{
    if (fn_1_15C18(cam)) {
        Hu3DCameraMotionOff(cam->model.id);
    }
}

u8 fn_1_15C18(M701_CAMMOTION *cam)
{
    return cam->model.id != -1;
}

/* Playback position from 0 to 1. */
float fn_1_15C4C(M701_CAMMOTION *cam)
{
    float max;
    if (cam->model.id == -1) {
        return 0.0f;
    }
    max = fn_1_2070C(&cam->model);
    return fn_1_20620(&cam->model) / max;
}

/* Frees the camera model once the motion has ended. */
void fn_1_15CC4(M701_CAMMOTION *cam)
{
    if (cam->model.id != -1 && fn_1_20950(&cam->model)) {
        fn_1_1F604(&cam->model, -1);
    }
}

#ifdef __MWERKS__
asm void fn_1_15D24(M701_LISTENER *listener)
{
    nofralloc
    subi r3, r3, 4
    b fn_1_15CC4
}
#else
void fn_1_15D24(M701_LISTENER *listener)
{
    fn_1_15CC4((M701_CAMMOTION *)((u8 *)listener - 4));
}
#endif

#ifdef __MWERKS__
asm M701_CAMMOTION *fn_1_15D2C(M701_LISTENER *listener, s16 del)
{
    nofralloc
    subi r3, r3, 4
    b fn_1_15A4C
}
#else
M701_CAMMOTION *fn_1_15D2C(M701_LISTENER *listener, s16 del)
{
    return fn_1_15A4C((M701_CAMMOTION *)((u8 *)listener - 4), del);
}
#endif

M701_MODEL *fn_1_15D34(M701_MODEL *model, s16 del)
{
    if (model) {
        fn_1_1F604(model, -1);
        if (del > 0) {
            fn_1_1216C(model);
        }
    }
    return model;
}


/* Motion id for a data number, loading it the first time it is asked for. */


/* ---- debug.cpp ---- */

void fn_1_15D8C(void) { }

void fn_1_15D90(void) { }

M701_DEBUGCAM *fn_1_15D94(M701_DEBUGCAM *dbg)
{
    dbg->flag7 = 0;
    dbg->flag6 = 0;
    dbg->flag5 = 1;
    fn_1_135D0(&dbg->cam);
    return dbg;
}

void fn_1_15DF8(M701_DEBUGCAM *dbg, s32 a, s32 b) { }

M701_CAMERA *fn_1_15DFC(M701_CAMERA *dst, M701_CAMERA *src)
{
    *dst = *src;
    return dst;
}

/* ---- event.cpp: CEventBroadcaster and its std::map / std::set / priority_queue code ---- */

M701_BROADCASTER *lbl_1_bss_E8;
void *lbl_1_bss_10;

/* CEventReceiver vtables: slot 3 is OnEvent, pure in the base. */
void *lbl_1_data_9D0[4] = { NULL, NULL, fn_1_16C30, NULL };
void *lbl_1_data_9E0[4] = { NULL, NULL, fn_1_1A1EC, NULL };


#define M701_SET_END(set) ((M701_TREENODE *)&(set)->root)
#define M701_SET_PARENT(node, parent) ((node)->parentColor = (u32)(parent) | ((node)->parentColor & 1))

static inline M701_TREENODE *M701_TreeMin(M701_TREENODE *node)
{
    while (node->left) {
        node = node->left;
    }
    return node;
}

/* In-order successor; the header (end) follows the last node. */
static inline M701_TREENODE *M701_TreeNext(M701_TREENODE *node)
{
    M701_TREENODE *parent;
    if (node->right) {
        return M701_TreeMin(node->right);
    }
    while (node != (parent = M701_TREE_PARENT(node))->left) {
        node = parent;
    }
    return parent;
}

/* Links a new node under parent and rebalances. */
static inline void M701_TreeLink(u32 *size, M701_TREENODE **rootp, M701_TREENODE **leftmostp, M701_TREENODE *parent, u8 left,
    u8 leftmost, M701_TREENODE *node)
{
    node->right = NULL;
    node->left = NULL;
    M701_SET_PARENT(node, parent);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    (*size)++;
    fn_1_11774(node, *rootp);
    if (leftmost) {
        *leftmostp = node;
    }
}

static inline void M701_BroadcasterInit(M701_BROADCASTER *bc)
{
    u8 comp;
    u8 alloc;
    u8 qcomp;
    M701_VECTOR empty;
    fn_1_17F78(&bc->channels, &comp, &alloc);
    empty.cap = 0;
    empty.size = 0;
    empty.data = NULL;
    fn_1_1AEE8(&bc->queue, &qcomp, &empty);
    fn_1_1A464(&empty, 0);
    lbl_1_bss_E8 = bc;
    bc->frame = 0;
    bc->time = 0.0f;
}

M701_BROADCASTER *fn_1_15E5C(M701_BROADCASTER *bc)
{
    M701_BroadcasterInit(bc);
    return bc;
}

M701_EVQUEUE *fn_1_15F14(M701_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue && queue) {
            fn_1_1A464(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_1216C(queue);
        }
    }
    return queue;
}

M701_EVQUEUE *fn_1_15F7C(M701_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue) {
            fn_1_1A464(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_1216C(queue);
        }
    }
    return queue;
}

M701_VECTOR *fn_1_15FDC(M701_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1A464(vec, 0);
        if (del > 0) {
            fn_1_1216C(vec);
        }
    }
    return vec;
}

M701_TREE *fn_1_16034(M701_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_17644(map, (M701_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_1216C(map);
        }
    }
    return map;
}

static inline void M701_BroadcasterKill(M701_BROADCASTER *bc)
{
    lbl_1_bss_E8 = NULL;
    if (&bc->queue && &bc->queue && &bc->queue) {
        fn_1_1A464(&bc->queue.events, 0);
    }
    if (bc && bc && bc->channels.root) {
        fn_1_17644(&bc->channels, (M701_CHNODE *)bc->channels.root);
    }
}

M701_BROADCASTER *fn_1_160B8(M701_BROADCASTER *bc, s16 del)
{
    if (bc) {
        M701_BroadcasterKill(bc);
        if (del > 0) {
            fn_1_1216C(bc);
        }
    }
    return bc;
}

/* Subscribes value to channel ch, adding the channel the first time. */
void fn_1_16184(M701_TREE *map, s32 ch, void *value)
{
    M701_INSRESULT result;
    M701_CHNODE *it;
    fn_1_17480(&it, map, &ch);
    if (it == (M701_CHNODE *)M701_TREE_END(map)) {
        M701_SET set;
        M701_CHPAIR pair;
        M701_CHPAIR copy;
        M701_INSRESULT ins;
        u8 comp;
        u8 alloc;
        fn_1_18658(&set, &comp, &alloc);
        fn_1_1A0B4(&pair, ch, &set);
        copy.ch = pair.ch;
        fn_1_18554(&copy.set, &pair.set);
        fn_1_17E24(&ins, map, &copy);
        it = ins.node;
        if (copy.set.root) {
            fn_1_17FB8(&copy.set, copy.set.root);
        }
        if (pair.set.root) {
            fn_1_17FB8(&pair.set, pair.set.root);
        }
        if (set.root) {
            fn_1_17FB8(&set, set.root);
        }
    }
    fn_1_18418(&result, &it->set, &value);
}

M701_CHPAIR *fn_1_16330(M701_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_17FB8(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_1216C(pair);
        }
    }
    return pair;
}

M701_CHPAIR *fn_1_163C4(M701_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_17FB8(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_1216C(pair);
        }
    }
    return pair;
}

/* Unsubscribes value from every channel. */
void fn_1_16458(M701_TREE *map, void *value)
{
    M701_TREENODE *it = map->leftmost;
    M701_TREENODE *end = M701_TREE_END(map);
    while (it != end) {
        fn_1_173E4(&((M701_CHNODE *)it)->set, &value);
        fn_1_1758C(&it);
    }
}

void *fn_1_164E8(void *owner)
{
    M701_BROADCASTER *bc;
    lbl_1_bss_10 = owner;
    bc = fn_1_1206C(sizeof(M701_BROADCASTER));
    if (bc) {
        M701_BroadcasterInit(bc);
    }
    return owner;
}

void *fn_1_165BC(void *owner, s16 del)
{
    if (owner) {
        M701_BROADCASTER *bc = lbl_1_bss_E8;
        if (bc) {
            M701_BroadcasterKill(bc);
            fn_1_1216C(bc);
        }
        if (owner) {
            lbl_1_bss_10 = NULL;
        }
        if (del > 0) {
            fn_1_1216C(owner);
        }
    }
    return owner;
}

/* Advances the clock one frame and delivers the queued messages that are due. */
void fn_1_166C0(void)
{
    M701_BROADCASTER *bc = lbl_1_bss_E8;
    float time;
    if (bc) {
        bc->frame++;
        time = fn_1_1A244(bc->frame);
        bc->time = time;
        while (bc->queue.events.size) {
            M701_EVENT *event = bc->queue.events.data;
            if (event->time > time) {
                break;
            }
            fn_1_16790(bc, (M701_EVMSG *)event);
            fn_1_1ADD0(&bc->queue);
        }
    }
}

static inline void M701_Dispatch(M701_BROADCASTER *bc, M701_EVMSG *msg)
{
    M701_CHNODE *it;
    fn_1_17480(&it, &bc->channels, &msg->ch);
    if (it != (M701_CHNODE *)M701_TREE_END(&bc->channels) && it->set.size) {
        M701_EVFUNC func;
        M701_TREENODE *node;
        M701_TREENODE *end = M701_SET_END(&it->set);
        func.func = fn_1_16958;
        func.msg = msg;
        for (node = it->set.leftmost; node != end; fn_1_1758C(&node)) {
            func.func((M701_EVRECV *)node->key, func.msg);
        }
    }
    else {
        printf("CEventBroadcaster::WARNING\nlistener not found in ch.%d\n", msg->ch);
    }
}

void fn_1_16790(M701_BROADCASTER *bc, M701_EVMSG *msg)
{
    M701_Dispatch(bc, msg);
}

u8 fn_1_16958(M701_EVRECV *recv, M701_EVMSG *msg)
{
    ((void (*)(M701_EVRECV *, M701_EVMSG *))recv->vtbl[3])(recv, msg);
    return 0;
}

static inline void M701_Send(M701_EVMSG *msg, float delay)
{
    M701_BROADCASTER *bc = lbl_1_bss_E8;
    if (bc) {
        if (delay > 0.0f) {
            M701_EVENT event;
            float time = bc->time + delay;
            event.ch = msg->ch;
            event.p1 = msg->p1;
            event.p2 = msg->p2;
            event.time = time;
            fn_1_1AE54(&bc->queue, &event);
        }
        else {
            M701_Dispatch(bc, msg);
        }
    }
}

void fn_1_16998(M701_EVMSG *msg, float delay)
{
    M701_Send(msg, delay);
}

/* CEventReceiver ctor and dtor. */
M701_EVRECV *fn_1_16C14(M701_EVRECV *recv)
{
    recv->vtbl = lbl_1_data_9E0;
    recv->vtbl = lbl_1_data_9D0;
    return recv;
}

M701_EVRECV *fn_1_16C30(M701_EVRECV *recv, s16 del)
{
    if (recv) {
        M701_BROADCASTER *bc;
        recv->vtbl = lbl_1_data_9D0;
        bc = lbl_1_bss_E8;
        if (bc) {
            fn_1_16458(&bc->channels, recv);
        }
        if (recv) {
            recv->vtbl = lbl_1_data_9E0;
        }
        if (del > 0) {
            fn_1_1216C(recv);
        }
    }
    return recv;
}

void fn_1_16D1C(M701_EVRECV *recv, s32 ch)
{
    fn_1_16184(&lbl_1_bss_E8->channels, ch, recv);
}

void fn_1_16D70(s32 ch, s32 p1, s32 p2, float delay)
{
    M701_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = p2;
    M701_Send(&msg, delay);
}

void fn_1_17034(s32 ch, s32 p1, float delay)
{
    M701_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = 0;
    M701_Send(&msg, delay);
}

M701_TREE *fn_1_172EC(M701_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_17644(map, (M701_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_1216C(map);
        }
    }
    return map;
}

M701_SET *fn_1_17368(M701_SET *set, s16 del)
{
    if (set) {
        if (set->root) {
            fn_1_17FB8(set, set->root);
        }
        if (del > 0) {
            fn_1_1216C(set);
        }
    }
    return set;
}

/* set::erase(value): 1 if it was there. */
u8 fn_1_173E4(M701_SET *set, void **value)
{
    M701_TREENODE *it;
    fn_1_18698(&it, set, value);
    if (it == M701_SET_END(set)) {
        return 0;
    }
    fn_1_19198(set, &it);
    return 1;
}

/* map::find (signed keys). */
void fn_1_17480(M701_CHNODE **result, M701_TREE *map, s32 *ch)
{
    M701_CHNODE *node = (M701_CHNODE *)map->root;
    M701_CHNODE *lower = (M701_CHNODE *)M701_TREE_END(map);
    while (node) {
        if (!(node->ch < *ch)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == (M701_CHNODE *)M701_TREE_END(map) || *ch < lower->ch) {
        *result = (M701_CHNODE *)M701_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* iterator++ */
void fn_1_1758C(M701_TREENODE **it)
{
    *it = M701_TreeNext(*it);
}

/* Destroys a channel subtree with its listener sets. */
void fn_1_17644(M701_TREE *map, M701_CHNODE *node)
{
    if (node->left) {
        fn_1_17644(map, node->left);
    }
    if (node->right) {
        fn_1_17644(map, node->right);
    }
    fn_1_16330((M701_CHPAIR *)&node->ch, -1);
    fn_1_1216C(node);
}

void *fn_1_17E0C(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_17E14(void *tree)
{
    return tree;
}

void *fn_1_17E18(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_17E20(void *tree)
{
    return tree;
}

/* map::insert(pair) */
void fn_1_17E24(M701_INSRESULT *result, M701_TREE *map, void *pair)
{
    M701_CHPAIR *value = pair;
    M701_CHNODE *found = NULL;
    M701_CHNODE *parent = (M701_CHNODE *)M701_TREE_END(map);
    M701_CHNODE *node = (M701_CHNODE *)map->root;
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
        result->node = fn_1_18780(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void *fn_1_17F78(M701_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M701_TREE_END(map);
    return map;
}

void fn_1_17FB8(M701_SET *set, M701_TREENODE *node)
{
    if (node->left) {
        fn_1_17FB8(set, node->left);
    }
    if (node->right) {
        fn_1_17FB8(set, node->right);
    }
    fn_1_1216C(node);
}

/* set::insert(value) */
void fn_1_18418(M701_INSRESULT *result, M701_SET *set, void **value)
{
    M701_TREENODE *found = NULL;
    M701_TREENODE *parent = M701_SET_END(set);
    M701_TREENODE *node = set->root;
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
        result->node = fn_1_188C0(set, parent, left, leftmost, value);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

/* set copy constructor */
M701_SET *fn_1_18554(M701_SET *dst, M701_SET *src)
{
    dst->size = src->size;
    dst->root = src->root;
    dst->leftmost = src->leftmost;
    if (src->root) {
        dst->root = fn_1_18A0C(dst, src->root);
        M701_SET_PARENT(dst->root, M701_SET_END(dst));
        dst->leftmost = M701_TreeMin(dst->root);
    }
    else {
        dst->leftmost = M701_SET_END(dst);
    }
    return dst;
}

void *fn_1_18658(M701_SET *set, u8 *comp, u8 *alloc)
{
    set->size = 0;
    set->root = NULL;
    set->leftmost = M701_SET_END(set);
    return set;
}

/* set::find */
void fn_1_18698(M701_TREENODE **result, M701_SET *set, void **value)
{
    M701_TREENODE *node = set->root;
    M701_TREENODE *lower = M701_SET_END(set);
    while (node) {
        if (!(node->key < (u32)*value)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M701_SET_END(set) || (u32)*value < lower->key) {
        *result = M701_SET_END(set);
    }
    else {
        *result = lower;
    }
}


M701_CHNODE *fn_1_18780(M701_TREE *map, M701_CHNODE *parent, u8 left, u8 leftmost, void *pair)
{
    M701_CHNODE *node;
    if (map->size > (u32)-2) {
        fprintf(M701_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1206C(sizeof(M701_CHNODE));
    if (node == NULL) {
        fprintf(M701_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    fn_1_1A2F0(&map->root, (M701_CHPAIR *)&node->ch, pair);
    M701_TreeLink(&map->size, &map->root, &map->leftmost, (M701_TREENODE *)parent, left, leftmost, (M701_TREENODE *)node);
    return node;
}

M701_TREENODE *fn_1_188C0(M701_SET *set, M701_TREENODE *parent, u8 left, u8 leftmost, void **value)
{
    M701_TREENODE *node;
    if (set->size > (u32)-2) {
        fprintf(M701_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1206C(0x10);
    if (node == NULL) {
        fprintf(M701_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = (u32)*value;
    }
    M701_TreeLink(&set->size, &set->root, &set->leftmost, parent, left, leftmost, node);
    return node;
}

/* Copies a listener subtree. */
M701_TREENODE *fn_1_18A0C(M701_SET *set, M701_TREENODE *src)
{
    M701_TREENODE *node = fn_1_1206C(0x10);
    if (node == NULL) {
        fprintf(M701_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    node->right = NULL;
    node->left = NULL;
    node->key = src->key;
    node->parentColor = (node->parentColor & ~1) | (src->parentColor & 1);
    if (src->left) {
        node->left = fn_1_18A0C(set, src->left);
        M701_SET_PARENT(node->left, node);
    }
    if (src->right) {
        node->right = fn_1_18A0C(set, src->right);
        M701_SET_PARENT(node->right, node);
    }
    return node;
}

void fn_1_190FC(u32 *parentColor, u8 red)
{
    if (red) {
        *parentColor |= 1;
    }
    else {
        *parentColor &= ~1;
    }
}

void fn_1_19128(M701_TREENODE *node, u8 red)
{
    if (red) {
        node->parentColor |= 1;
    }
    else {
        node->parentColor &= ~1;
    }
}

u8 fn_1_19154(M701_TREENODE *node)
{
    return (node->parentColor & 1) != 0;
}

void fn_1_19184(u32 *parentColor, M701_TREENODE *parent)
{
    *parentColor = (u32)parent | (*parentColor & 1);
}

/* set::erase(iterator) */
void fn_1_19198(M701_SET *set, M701_TREENODE **it)
{
    M701_TREENODE *node = *it;
    if (*it == set->leftmost) {
        *it = M701_TreeNext(*it);
        set->leftmost = *it;
    }
    fn_1_192D4(node, set->root);
    fn_1_1216C(node);
    set->size--;
}

/* Unlinks z from the tree whose root is given and restores the red-black rules. */
void fn_1_192D4(M701_TREENODE *z, M701_TREENODE *root)
{
    M701_TREENODE *y = z;
    M701_TREENODE *x;
    M701_TREENODE *xParent;
    M701_TREENODE *w;
    M701_TREENODE *zParent;
    u32 color;

    if (y->left == NULL) {
        x = y->right;
    }
    else if (y->right == NULL) {
        x = y->left;
    }
    else {
        y = M701_TreeMin(y->right);
        x = y->right;
    }
    zParent = M701_TREE_PARENT(z);
    if (y != z) {
        M701_SET_PARENT(z->left, y);
        y->left = z->left;
        if (y != z->right) {
            xParent = M701_TREE_PARENT(y);
            if (x) {
                M701_SET_PARENT(x, xParent);
            }
            xParent->left = x;
            y->right = z->right;
            M701_SET_PARENT(z->right, y);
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
            M701_SET_PARENT(x, xParent);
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
    if (M701_TREE_RED(z)) {
        return;
    }
    while (x != root && (x == NULL || !M701_TREE_RED(x))) {
        if (x == xParent->left) {
            w = xParent->right;
            if (M701_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_11C7C(xParent, &root);
                w = xParent->right;
            }
            if ((w->left == NULL || !M701_TREE_RED(w->left)) && (w->right == NULL || !M701_TREE_RED(w->right))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M701_TREE_PARENT(xParent);
            }
            else {
                if (w->right == NULL || !M701_TREE_RED(w->right)) {
                    if (w->left) {
                        w->left->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_11BB4(w, &root);
                    w = xParent->right;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->right) {
                    w->right->parentColor &= ~1;
                }
                fn_1_11C7C(xParent, &root);
                break;
            }
        }
        else {
            w = xParent->left;
            if (M701_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_11BB4(xParent, &root);
                w = xParent->left;
            }
            if ((w->right == NULL || !M701_TREE_RED(w->right)) && (w->left == NULL || !M701_TREE_RED(w->left))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M701_TREE_PARENT(xParent);
            }
            else {
                if (w->left == NULL || !M701_TREE_RED(w->left)) {
                    if (w->right) {
                        w->right->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_11C7C(w, &root);
                    w = xParent->left;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->left) {
                    w->left->parentColor &= ~1;
                }
                fn_1_11BB4(xParent, &root);
                break;
            }
        }
    }
    if (x) {
        x->parentColor &= ~1;
    }
}

void *fn_1_1A0B4(void *pair, s32 ch, M701_SET *set)
{
    M701_CHPAIR *p = pair;
    p->ch = ch;
    fn_1_18554(&p->set, set);
    return p;
}

M701_SET *fn_1_1A10C(M701_SET *set, s16 del)
{
    if (set) {
        if (set && set->root) {
            fn_1_17FB8(set, set->root);
        }
        if (del > 0) {
            fn_1_1216C(set);
        }
    }
    return set;
}

void *fn_1_1A190(void *owner, s16 del)
{
    if (owner) {
        lbl_1_bss_10 = NULL;
        if (del > 0) {
            fn_1_1216C(owner);
        }
    }
    return owner;
}

M701_EVRECV *fn_1_1A1EC(M701_EVRECV *recv, s16 del)
{
    if (recv) {
        recv->vtbl = lbl_1_data_9E0;
        if (del > 0) {
            fn_1_1216C(recv);
        }
    }
    return recv;
}

/* Frames to seconds. */
float fn_1_1A244(float frames)
{
    return 0.016666666666666666 * frames;
}

void fn_1_1A25C(void *alloc) { }
void fn_1_1A260(void *alloc) { }
void fn_1_1A264(void *alloc) { }
void fn_1_1A268(void *alloc) { }
void fn_1_1A26C(void *alloc) { }

void fn_1_1A270(void *alloc, void *ptr)
{
    fn_1_1216C(ptr);
}

void fn_1_1A298(void *alloc) { }

void fn_1_1A29C(void *alloc, void *ptr)
{
    fn_1_1216C(ptr);
}

void fn_1_1A2C4(void *alloc, void *pair)
{
    fn_1_16330(pair, -1);
}


void fn_1_1A2F0(void *alloc, M701_CHPAIR *dst, M701_CHPAIR *src)
{
    if (dst) {
        fn_1_1A344(dst, src);
    }
}


void *fn_1_1A344(M701_CHPAIR *dst, M701_CHPAIR *src)
{
    dst->ch = src->ch;
    fn_1_1A390(&dst->set, &src->set);
    return dst;
}

M701_SET *fn_1_1A390(M701_SET *dst, M701_SET *src)
{
    fn_1_18554(dst, src);
    return dst;
}

void fn_1_1A3CC(void *alloc, u32 *ptr, u32 *value)
{
    if (ptr) {
        *ptr = *value;
    }
}

void *fn_1_1A400(void *alloc, u32 num)
{
    void *ptr = fn_1_1206C(num * 16);
    if (ptr == NULL) {
        fprintf(M701_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    return ptr;
}


void *fn_1_1A464(M701_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1A4F0(vec);
        if (vec->data) {
            fn_1_1216C(vec->data);
        }
        if (del > 0) {
            fn_1_1216C(vec);
        }
    }
    return vec;
}

void fn_1_1A4F0(M701_VECTOR *vec)
{
    vec->size = 0;
}

/* vector::assign(first, last) into an empty vector */
void fn_1_1A54C(M701_VECTOR *vec, M701_EVENT *first, M701_EVENT *last, u8 *alloc)
{
    u32 num = last - first;
    if (num) {
        M701_EVENT *data;
        u32 i;
        if (num > 0x0FFFFFFF) {
            fprintf(M701_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_1206C(num * sizeof(M701_EVENT));
        if (data == NULL) {
            fprintf(M701_STDERR, "Memory allocation failure");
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

void fn_1_1A6CC(M701_VECTOR *vec, M701_EVENT *pos, s32 num, M701_EVENT *value)
{
    M701_VectorInsert(vec, pos, num, value, sizeof(M701_EVENT), 0x0FFFFFFF);
}

/* priority_queue::pop */
void fn_1_1ADD0(M701_EVQUEUE *queue)
{
    u8 comp = queue->comp;
    M701_EVENT *data = queue->events.data;
    fn_1_1B0F4(data, data + queue->events.size, &comp);
    queue->events.size--;
}

/* priority_queue::push */
void fn_1_1AE54(M701_EVQUEUE *queue, M701_EVENT *event)
{
    u8 comp;
    M701_EVENT *data;
    fn_1_1A6CC(&queue->events, (M701_EVENT *)queue->events.data + queue->events.size, 1, event);
    comp = queue->comp;
    data = queue->events.data;
    fn_1_1AFCC(data, data + queue->events.size, &comp);
}

M701_EVQUEUE *fn_1_1AEE8(M701_EVQUEUE *queue, u8 *comp, M701_VECTOR *src)
{
    u8 alloc;
    u8 heapComp;
    M701_EVENT *data;
    queue->events.cap = 0;
    queue->events.size = 0;
    queue->events.data = NULL;
    data = src->data;
    fn_1_1A54C(&queue->events, data, data + src->size, &alloc);
    queue->comp = *comp;
    heapComp = queue->comp;
    data = queue->events.data;
    fn_1_1B218(data, data + queue->events.size, &heapComp);
    return queue;
}

/* push_heap: the earliest time on top. */
void fn_1_1AFCC(M701_EVENT *first, M701_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 hole;
    s32 parent;
    M701_EVENT value;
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
void fn_1_1B0F4(M701_EVENT *first, M701_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    M701_EVENT value;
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
        fn_1_1B3A0(first, num, 0, &value, comp);
    }
}

/* make_heap */
void fn_1_1B218(M701_EVENT *first, M701_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 parent;
    if (num < 2) {
        return;
    }
    for (parent = (num - 2) / 2;; parent--) {
        s32 child = 2 * parent + 2;
        M701_EVENT value;
        if (child == num || first[child].time > first[child - 1].time) {
            child--;
        }
        if (first[parent].time > first[child].time) {
            value = first[parent];
            first[parent] = first[child];
            fn_1_1B3A0(first, num, child, &value, comp);
        }
        if (parent == 0) {
            break;
        }
    }
}

/* Sifts value down from hole. */
void fn_1_1B3A0(M701_EVENT *first, s32 len, s32 hole, M701_EVENT *value, u8 *comp)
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

M701_GOBJMAN *lbl_1_bss_C;


void *lbl_1_data_A60[4] = { NULL, NULL, fn_1_1B5AC, NULL };
void *lbl_1_data_AD8[4] = { NULL, NULL, fn_1_1DAB8, NULL };

void *fn_1_1B48C(void *a, void *b)
{
    return b;
}

void fn_1_1B494(char *msg)
{
    fprintf(M701_STDERR, msg);
    fn_800F6464();
}

/* CEventListener: a list node in the game object manager under its event id. */
M701_LISTENER *fn_1_1B4D0(M701_LISTENER *obj, s32 eventId)
{
    fn_1_1DB70(&obj->node);
    obj->vtbl = lbl_1_data_A60;
    obj->eventId = eventId;
    fn_1_1B954(lbl_1_bss_C, obj);
    return obj;
}

M701_LISTENER *fn_1_1B554(M701_LISTENER *obj, s16 del)
{
    if (obj) {
        fn_1_1DB7C(&obj->node, 0);
        if (del > 0) {
            fn_1_1216C(obj);
        }
    }
    return obj;
}

M701_LISTENER *fn_1_1B5AC(M701_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_A60;
        if (obj) {
            fn_1_1DB7C(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_1216C(obj);
        }
    }
    return obj;
}

M701_GOBJMAN *fn_1_1B618(M701_GOBJMAN *man)
{
    u8 comp[6];
    lbl_1_bss_C = man;
    fn_1_1CE0C(&man->lists, &comp[4], &comp[5]);
    fn_1_1D40C(&man->pre, &comp[2], &comp[3]);
    fn_1_1D40C(&man->post, &comp[0], &comp[1]);
    return man;
}

M701_TREE *fn_1_1B6A4(M701_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1CE4C(map, map->root);
        }
        if (del > 0) {
            fn_1_1216C(map);
        }
    }
    return map;
}

/* Deletes every object still registered, then the lists and the hooks. */
M701_GOBJMAN *fn_1_1B728(M701_GOBJMAN *man, s16 del)
{
    if (man) {
        M701_TREENODE *it = man->lists.leftmost;
        M701_TREENODE *end = M701_TREE_END(&man->lists);
        while (it != end) {
            M701_LINKNODE *head = it->value;
            M701_LINKNODE *head2;
            while (!(head->next == head && head->next == head->prev)) {
                M701_LISTENER *obj = (M701_LISTENER *)head->prev;
                if (obj) {
                    ((void *(*)(M701_LISTENER *, s16))obj->vtbl[2])(obj, 1);
                }
            }
            head2 = it->value;
            if (head2) {
                fn_1_1DB7C(head2, 0);
                fn_1_1216C(head2);
            }
            fn_1_1758C(&it);
        }
        if (&man->post && &man->post && man->post.root) {
            fn_1_1CE4C(&man->post, man->post.root);
        }
        if (&man->pre && &man->pre && man->pre.root) {
            fn_1_1CE4C(&man->pre, man->pre.root);
        }
        if (man && man && man->lists.root) {
            fn_1_1C84C(&man->lists, man->lists.root);
        }
        if (man) {
            lbl_1_bss_C = NULL;
        }
        if (del > 0) {
            fn_1_1216C(man);
        }
    }
    return man;
}

/* Adds obj to the list of its event id, making the list the first time. */
void fn_1_1B954(M701_GOBJMAN *man, M701_LISTENER *obj)
{
    M701_TREENODE *it;
    s32 id = obj->eventId;
    fn_1_1C3C8(&it, &man->lists, &id);
    if (it == M701_TREE_END(&man->lists)) {
        M701_LINKNODE *head = fn_1_1206C(sizeof(M701_LINKNODE));
        M701_TREEPAIR pair;
        M701_INSRESULT result;
        if (head) {
            fn_1_1DB70(head);
        }
        pair.key = obj->eventId;
        pair.value = head;
        fn_1_1CCB8(&result, &man->lists, &pair);
        it = result.node;
    }
    fn_1_1DC34(&obj->node, it->value);
}

void fn_1_1BA3C(M701_LINKNODE *node)
{
    M701_LISTENER *obj = (M701_LISTENER *)node;
    ((void (*)(M701_LISTENER *))obj->vtbl[3])(obj);
}

/* Runs one event id: its pre hook, every object's update, its post hook. */
void fn_1_1BA70(M701_GOBJMAN *man, M701_TREEPAIR *pair)
{
    s32 id = pair->key;
    M701_TREENODE *it;
    if (fn_1_1C028(id)) {
        fn_1_1C740(&it, &man->pre, &id);
        if (it != M701_TREE_END(&man->pre)) {
            ((void (*)(void))fn_1_1C4D4(&man->pre, &id)->value)();
        }
        fn_1_1D8B4(pair->value, fn_1_1BA3C);
        fn_1_1C740(&it, &man->post, &id);
        if (it != M701_TREE_END(&man->post)) {
            ((void (*)(void))fn_1_1C4D4(&man->post, &id)->value)();
        }
    }
}

/* Runs every event id in order. */
void fn_1_1BBDC(void)
{
    M701_GOBJMAN *man = lbl_1_bss_C;
    M701_TREENODE *it = man->lists.leftmost;
    M701_TREENODE *end = M701_TREE_END(&man->lists);
    while (it != end) {
        fn_1_1BA70(man, (M701_TREEPAIR *)&it->key);
        fn_1_1758C(&it);
    }
}

static inline void M701_HookSet(M701_TREE *map, s32 id, void (*func)(void))
{
    if (func == NULL) {
        fn_1_1C5FC(map, &id);
    }
    else {
        M701_TREENODE *it;
        fn_1_1C740(&it, map, &id);
        if (it == M701_TREE_END(map)) {
            M701_TREEPAIR pair;
            M701_INSRESULT result;
            pair.key = id;
            pair.value = func;
            fn_1_1D2B8(&result, map, &pair);
        }
        else {
            fn_1_1C4D4(map, &id)->value = func;
        }
    }
}

void fn_1_1BD8C(s32 id, void (*func)(void))
{
    M701_HookSet(&lbl_1_bss_C->pre, id, func);
}

void fn_1_1BE94(s32 id, void (*func)(void))
{
    M701_HookSet(&lbl_1_bss_C->post, id, func);
}

static inline M701_LINKNODE *M701_ListGet(s32 id)
{
    M701_GOBJMAN *man = lbl_1_bss_C;
    M701_TREENODE *it;
    fn_1_1C3C8(&it, &man->lists, &id);
    if (it == M701_TREE_END(&man->lists)) {
        return NULL;
    }
    return it->value;
}

M701_LINKNODE *fn_1_1BF9C(s32 id)
{
    return M701_ListGet(id);
}

/* Number of objects with the event id. */
s32 fn_1_1C028(s32 id)
{
    M701_LINKNODE *head = M701_ListGet(id);
    M701_LINKNODE *node;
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
void fn_1_1C11C(s32 id, M701_VECTOR *out)
{
    M701_LINKNODE *head;
    M701_LINKNODE *node;
    out->size = 0;
    head = M701_ListGet(id);
    if (head) {
        for (node = head->next; node != head; node = node->next) {
            fn_1_3970(out, (u32 *)out->data + out->size, 1, (u32 *)&node);
        }
    }
}

M701_TREE *fn_1_1C24C(M701_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1CE4C(map, map->root);
        }
        if (del > 0) {
            fn_1_1216C(map);
        }
    }
    return map;
}

M701_TREE *fn_1_1C2C8(M701_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1C84C(map, map->root);
        }
        if (del > 0) {
            fn_1_1216C(map);
        }
    }
    return map;
}

M701_TREE *fn_1_1C34C(M701_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1C84C(map, map->root);
        }
        if (del > 0) {
            fn_1_1216C(map);
        }
    }
    return map;
}

/* map<s32, ...>::find */
static inline void M701_MapFindS32(M701_TREENODE **result, M701_TREE *map, s32 *key)
{
    M701_TREENODE *node = map->root;
    M701_TREENODE *lower = M701_TREE_END(map);
    while (node) {
        if (!((s32)node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M701_TREE_END(map) || *key < (s32)lower->key) {
        *result = M701_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* map<s32, ...>::insert: the parent for a new key, or the node holding it. */
static inline M701_TREENODE *M701_MapInsertPosS32(M701_TREE *map, s32 key, M701_TREENODE **parentp, u8 *leftp, u8 *leftmostp)
{
    M701_TREENODE *found = NULL;
    M701_TREENODE *parent = M701_TREE_END(map);
    M701_TREENODE *node = map->root;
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

void fn_1_1C3C8(M701_TREENODE **result, M701_TREE *map, s32 *key)
{
    M701_MapFindS32(result, map, key);
}

/* operator[] */
M701_TREEPAIR *fn_1_1C4D4(M701_TREE *map, s32 *key)
{
    M701_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M701_TREENODE *found = M701_MapInsertPosS32(map, *key, &parent, &left, &leftmost);
    if (found == NULL) {
        M701_TREEPAIR pair;
        pair.key = *key;
        pair.value = NULL;
        return (M701_TREEPAIR *)&fn_1_1D5B4(map, parent, left, leftmost, &pair)->key;
    }
    return (M701_TREEPAIR *)&found->key;
}

/* erase(key) */
u8 fn_1_1C5FC(M701_TREE *map, s32 *key)
{
    M701_TREENODE *it;
    M701_MapFindS32(&it, map, key);
    if (it == M701_TREE_END(map)) {
        return 0;
    }
    fn_1_1D71C(map, &it);
    return 1;
}

void fn_1_1C740(M701_TREENODE **result, M701_TREE *map, s32 *key)
{
    M701_MapFindS32(result, map, key);
}


void fn_1_1C84C(M701_TREE *map, M701_TREENODE *node)
{
    if (node->left) {
        fn_1_1C84C(map, node->left);
    }
    if (node->right) {
        fn_1_1C84C(map, node->right);
    }
    fn_1_1216C(node);
}

void *fn_1_1CCAC(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1CCB4(void *tree)
{
    return tree;
}

void fn_1_1CCB8(M701_INSRESULT *result, M701_TREE *map, M701_TREEPAIR *pair)
{
    M701_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M701_TREENODE *found = M701_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1D44C(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1CE0C(M701_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M701_TREE_END(map);
}

void fn_1_1CE4C(M701_TREE *map, M701_TREENODE *node)
{
    if (node->left) {
        fn_1_1CE4C(map, node->left);
    }
    if (node->right) {
        fn_1_1CE4C(map, node->right);
    }
    fn_1_1216C(node);
}

void *fn_1_1D2AC(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1D2B4(void *tree)
{
    return tree;
}

void fn_1_1D2B8(M701_INSRESULT *result, M701_TREE *map, M701_TREEPAIR *pair)
{
    M701_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M701_TREENODE *found = M701_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1D5B4(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1D40C(M701_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M701_TREE_END(map);
}

static inline M701_TREENODE *M701_MapNodeNew(M701_TREE *map, M701_TREENODE *parent, u8 left, u8 leftmost, M701_TREEPAIR *pair)
{
    M701_TREENODE *node;
    if (map->size > (u32)-2) {
        fprintf(M701_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1206C(sizeof(M701_TREENODE));
    if (node == NULL) {
        fprintf(M701_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M701_TreeLink(&map->size, &map->root, &map->leftmost, parent, left, leftmost, node);
    return node;
}

M701_TREENODE *fn_1_1D44C(M701_TREE *map, M701_TREENODE *parent, u8 left, u8 leftmost, M701_TREEPAIR *pair)
{
    return M701_MapNodeNew(map, parent, left, leftmost, pair);
}

M701_TREENODE *fn_1_1D5B4(M701_TREE *map, M701_TREENODE *parent, u8 left, u8 leftmost, M701_TREEPAIR *pair)
{
    return M701_MapNodeNew(map, parent, left, leftmost, pair);
}

/* erase(iterator) */
void fn_1_1D71C(M701_TREE *map, M701_TREENODE **it)
{
    M701_TREENODE *node = *it;
    if (*it == map->leftmost) {
        *it = M701_TreeNext(*it);
        map->leftmost = *it;
    }
    fn_1_192D4(node, map->root);
    fn_1_1216C(node);
    map->size--;
}

void *fn_1_1D858(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_C = NULL;
        if (del > 0) {
            fn_1_1216C(obj);
        }
    }
    return obj;
}

/* Calls func on every node; each node is moved back to the list first, so func may unlink it. */
void fn_1_1D8B4(M701_LINKNODE *list, void (*func)(M701_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M701_LINKNODE tmp;
        fn_1_1DB70(&tmp);
        fn_1_1DC64(list, &tmp);
        while (!(tmp.next == &tmp && tmp.next == tmp.prev)) {
            M701_LINKNODE *node = tmp.next;
            fn_1_1DBE0(node);
            fn_1_1DC34(node, list);
            func(node);
        }
        fn_1_1DB7C(&tmp, 0);
    }
}

M701_LINKNODE *fn_1_1D9A4(M701_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1DB7C(node, 0);
        if (del > 0) {
            fn_1_1216C(node);
        }
    }
    return node;
}

void fn_1_1D9FC(void *alloc) { }
void fn_1_1DA00(void *alloc) { }
void fn_1_1DA04(void *alloc) { }
void fn_1_1DA08(void *alloc) { }

void fn_1_1DA0C(void *alloc, void *ptr)
{
    fn_1_1216C(ptr);
}

void fn_1_1DA34(void *alloc) { }

void fn_1_1DA38(void *alloc, void *ptr)
{
    fn_1_1216C(ptr);
}

void fn_1_1DA60(void *alloc) { }

/* A model drawn by a hook function: vtbl[3](self, mtx) draws it. */
M701_HOOKOBJ *fn_1_1DA64(M701_HOOKOBJ *obj)
{
    fn_1_1F284(&obj->model, fn_1_1DB2C);
    obj->vtbl = lbl_1_data_AD8;
    fn_1_1FB8C(&obj->model, obj);
    return obj;
}

M701_HOOKOBJ *fn_1_1DAB8(M701_HOOKOBJ *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_AD8;
        if (obj && obj) {
            fn_1_1F604(&obj->model, -1);
        }
        if (del > 0) {
            fn_1_1216C(obj);
        }
    }
    return obj;
}

void fn_1_1DB2C(HU3D_MODEL *model, Mtx *mtx)
{
    M701_HOOKOBJ *obj = model->hookData;
    ((void (*)(M701_HOOKOBJ *, Mtx *))obj->vtbl[3])(obj, mtx);
}

void fn_1_1DB70(M701_LINKNODE *node)
{
    node->next = node;
    node->prev = node;
}


M701_LINKNODE *fn_1_1DB7C(M701_LINKNODE *node, s16 del)
{
    if (node) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        if (del > 0) {
            fn_1_1216C(node);
        }
    }
    return node;
}

void fn_1_1DBE0(M701_LINKNODE *node)
{
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = node;
    node->prev = node;
}

/* Links node right after head. */
void fn_1_1DC04(M701_LINKNODE *node, M701_LINKNODE *head)
{
    node->prev = head;
    node->next = head->next;
    head->next->prev = node;
    head->next = node;
}

/* Links node right before head (the end of the list). */
void fn_1_1DC34(M701_LINKNODE *node, M701_LINKNODE *head)
{
    node->next = head;
    node->prev = head->prev;
    head->prev->next = node;
    head->prev = node;
}

/* Moves every node of src to the end of dst. */
void fn_1_1DC64(M701_LINKNODE *src, M701_LINKNODE *dst)
{
    if (!(src->next == src && src->next == src->prev)) {
        M701_LINKNODE *first = src->next;
        M701_LINKNODE *last = src->prev;
        src->next = src;
        src->prev = src;
        first->prev = dst->prev;
        last->next = dst;
        dst->prev->next = first;
        dst->prev = last;
    }
}


/* list::sort(comp) */
void fn_1_1DCEC(M701_LINKNODE *list, u8 (*comp)(M701_LINKNODE *, M701_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M701_LINKNODE *node;
        M701_LINKNODE *prev;
        list->prev->next = NULL;
        node = fn_1_1DDA4(comp, list->next);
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
M701_LINKNODE *fn_1_1DDA4(u8 (*comp)(M701_LINKNODE *, M701_LINKNODE *), M701_LINKNODE *list)
{
    M701_LINKNODE *second;
    if (list == NULL) {
        return NULL;
    }
    if (list->next == NULL) {
        return list;
    }
    second = fn_1_1E44C(&list);
    list = fn_1_1DDA4(comp, list);
    second = fn_1_1DDA4(comp, second);
    return fn_1_1E4A0(comp, list, second);
}

/* Splits the chain in half and returns the second half. */
M701_LINKNODE *fn_1_1E44C(M701_LINKNODE **list)
{
    M701_LINKNODE *fast = *list;
    M701_LINKNODE *second;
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

M701_LINKNODE *fn_1_1E4A0(u8 (*comp)(M701_LINKNODE *, M701_LINKNODE *), M701_LINKNODE *a, M701_LINKNODE *b)
{
    M701_LINKNODE head;
    M701_LINKNODE *tail = &head;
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

M701_MGCORE *lbl_1_bss_5C;
u8 lbl_1_bss_FC;
u8 lbl_1_bss_FD;
s32 lbl_1_bss_F4;

void *lbl_1_data_AE8[6] = { NULL, NULL, fn_1_1E5D0, NULL, fn_1_1F084, NULL };


#define M701_GW_MGNO (*(u16 *)((u8 *)&GwSystem + 0x40))

M701_MGCORE *fn_1_1E54C(M701_MGCORE *core)
{
    s32 i;
    lbl_1_bss_5C = core;
    core->vtbl = lbl_1_data_AE8;
    core->timer = 0;
    core->retVal = 1;
    fn_1_23310();
    for (i = 0; i < 8; i++) {
        core->players[i] = -1;
    }
    return core;
}

/* On a minigame that is not a 1-player one, the players listed as winners get unk32 = 10. */
M701_MGCORE *fn_1_1E5D0(M701_MGCORE *core, s16 del)
{
    if (core) {
        core->vtbl = lbl_1_data_AE8;
        if (MgDataTbl[M701_GW_MGNO].type != 3) {
            M701_MGCORE *cur = lbl_1_bss_5C;
            s32 i;
            for (i = 0; i < 8; i++) {
                s32 player = cur->players[i];
                if (player >= 0 && !_CheckFlag(0x10010)) {
                    GwPlayer[player].unk32 = 10;
                }
            }
        }
        if (core) {
            lbl_1_bss_5C = NULL;
        }
        if (del > 0) {
            fn_1_1216C(core);
        }
    }
    return core;
}

void fn_1_1E6D8(M701_MGCORE *core, s32 objMax, s32 prio)
{
    OMOBJMAN *objman = omInitObjMan(objMax, prio);
    omGameSysInit(objman);
    ((void (*)(M701_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_1E7D8);
}

void fn_1_1E75C(M701_MGCORE *core)
{
    OMOBJMAN *objman = MgActorObjectSetup();
    ((void (*)(M701_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_1E7D8);
}

/* Leave the music playing on exit. */
void fn_1_1E7C4(void)
{
    lbl_1_bss_FD = 1;
}

void fn_1_1E7D8(OMOBJ *obj)
{
    if (omSysExitReq && !WipeCheckEnd()) {
        fn_1_1EE94();
        if (!lbl_1_bss_FD) {
            HuAudFadeOut(1000);
        }
        obj->objFunc = fn_1_1E8E8;
    }
    else {
        fn_1_1E87C(lbl_1_bss_5C);
    }
}

static inline u8 M701_CoreUpdate(M701_MGCORE *core)
{
    u8 done;
    ((void (*)(M701_MGCORE *))core->vtbl[4])(core);
    done = FALSE;
    if (core->timer > 0 && --core->timer == 0) {
        done = TRUE;
    }
    return done;
}

u8 fn_1_1E87C(M701_MGCORE *core)
{
    return M701_CoreUpdate(core);
}

void fn_1_1E8E8(OMOBJ *obj)
{
    M701_MGCORE *core = lbl_1_bss_5C;
    if (WipeCheckEnd()) {
        M701_CoreUpdate(core);
    }
    else {
        s32 ret;
        ((void (*)(M701_MGCORE *))core->vtbl[5])(core);
        if (core) {
            ((void *(*)(M701_MGCORE *, s16))core->vtbl[2])(core, 1);
        }
        CharModelKill(-1);
        if (!lbl_1_bss_FC) {
            ret = 1;
        }
        else {
            ret = core->retVal;
        }
        omOvlReturnEx(ret, 1);
    }
}

/* Adds a winner. */
void fn_1_1E9E4(s32 player)
{
    s32 *players = lbl_1_bss_5C->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (players[i] < 0) {
            players[i] = player;
            break;
        }
    }
}

BOOL fn_1_1EA58(s32 player)
{
    s32 *players = lbl_1_bss_5C->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (player == players[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_1EACC(void)
{
    M701_MGCORE *core = lbl_1_bss_5C;
    core->gmesId = GMesCreate(2, 0);
}

void fn_1_1EB2C(void)
{
    M701_MGCORE *core = lbl_1_bss_5C;
    core->gmesId = GMesCreate(2, 1);
}

BOOL fn_1_1EB8C(void)
{
    M701_MGCORE *core = lbl_1_bss_5C;
    BOOL done = FALSE;
    if (!GMesStatGet(-1) && core->timer == 0) {
        done = TRUE;
    }
    return done;
}

/* Shows the winners, sorted by team then by player. */
void fn_1_1EC08(void)
{
    M701_MGCORE *core = lbl_1_bss_5C;
    s32 *players;
    s32 num;
    s32 i;
    s32 j;
    s32 charNo[8];
    core->timer = lbl_1_bss_F4;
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

void fn_1_1EDE8(s32 mes)
{
    if (!_CheckFlag(0x10010)) {
        M701_MGCORE *core = lbl_1_bss_5C;
        core->gmesId = GMesCreate(14, mes);
        HuAudJinglePlay(0x67);
    }
}

void fn_1_1EE68(void)
{
    WipeCreate(1, 5, 60);
}

void fn_1_1EE94(void)
{
    WipeCreate(2, 0, 60);
}

void fn_1_1EEC0(void)
{
    lbl_1_bss_FC = 1;
    omSysExitReq = 1;
}

void fn_1_1EEE4(void) { }

/* Fades out to black and waits on the thread. */
void fn_1_1EEE8(M701_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0, 60);
    while (WipeCheckEnd()) {
        fn_1_234E4(thread, 0);
    }
}

void fn_1_1EF48(M701_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(1, 5, 60);
    while (WipeCheckEnd()) {
        fn_1_234E4(thread, 0);
    }
}

void *fn_1_1EFA8(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_5C = NULL;
        if (del > 0) {
            fn_1_1216C(obj);
        }
    }
    return obj;
}


s32 lbl_1_bss_F0;
s32 lbl_1_bss_F8;

void fn_1_1F004(void)
{
    lbl_1_bss_F0 = fn_1_2680(2);
    lbl_1_bss_F4 = fn_1_2658(3.5);
    lbl_1_bss_F8 = fn_1_2658(3.5);
}

void fn_1_1F084(M701_MGCORE *core) { }

u8 lbl_1_bss_100;
u8 lbl_1_bss_101;

/* Applies the global model attributes (no shadow, no fog) to a new model. */
static inline void M701_ModelAttrInit(M701_MODEL *model)
{
    if (lbl_1_bss_100) {
        fn_1_1F64C(model, 0x4000);
    }
    if (lbl_1_bss_101) {
        fn_1_1F64C(model, 0x40000040);
        fn_1_1F64C(model, 0x40000001);
    }
}

void fn_1_1F088(M701_MODEL *model)
{
    M701_ModelAttrInit(model);
}

M701_MODEL *fn_1_1F104(M701_MODEL *model, void *data)
{
    model->id = Hu3DModelCreate(data);
    M701_ModelAttrInit(model);
    return model;
}


M701_MODEL *fn_1_1F1A0(M701_MODEL *model, u32 dataNum)
{
    model->id = -1;
    fn_1_1F1E4(model, dataNum);
    return model;
}

void fn_1_1F1E4(M701_MODEL *model, u32 dataNum)
{
    fn_1_1F604(model, Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, 2)));
    M701_ModelAttrInit(model);
}

M701_MODEL *fn_1_1F284(M701_MODEL *model, HU3D_MODEL_HOOK func)
{
    model->id = Hu3DHookFuncCreate(func);
    M701_ModelAttrInit(model);
    return model;
}

/* Character model flag by model type. */
s32 fn_1_1F320(s32 type)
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

M701_MODEL *fn_1_1F38C(M701_MODEL *model, s32 charNo, s32 type)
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
    M701_ModelAttrInit(model);
    return model;
}

M701_MODEL *fn_1_1F4A0(M701_MODEL *model, M701_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M701_ModelAttrInit(model);
    return model;
}

M701_MODEL *fn_1_1F550(M701_MODEL *model, M701_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M701_ModelAttrInit(model);
    return model;
}

void fn_1_1F604(M701_MODEL *model, s16 id)
{
    if (model->id >= 0) {
        Hu3DModelKill(model->id);
    }
    model->id = id;
}

void fn_1_1F64C(M701_MODEL *model, u32 attr)
{
    Hu3DModelAttrSet(model->id, attr);
}

void fn_1_1F684(M701_MODEL *model, u32 attr)
{
    Hu3DModelAttrReset(model->id, attr);
}

u32 fn_1_1F6BC(M701_MODEL *model)
{
    return Hu3DModelAttrGet(model->id);
}

void fn_1_1F6F0(M701_MODEL *model, M701_XFORMOBJ *obj)
{
    s16 id = model->id;
    Hu3DModelPosSet(id, obj->pos.x, obj->pos.y, obj->pos.z);
    Hu3DModelRotSet(id, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(id, obj->scale.x, obj->scale.y, obj->scale.z);
}

void fn_1_1F76C(M701_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosSet(model->id, pos->x, pos->y, pos->z);
}

void fn_1_1F7B4(M701_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosGet(model->id, pos);
}

void fn_1_1F7FC(M701_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotSet(model->id, rot->x, rot->y, rot->z);
}

void fn_1_1F844(M701_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotGet(model->id, rot);
}

void fn_1_1F88C(M701_MODEL *model, float rotY)
{
    Hu3DModelRotSet(model->id, 0.0f, rotY, 0.0f);
}

float fn_1_1F8DC(M701_MODEL *model)
{
    HuVecF rot;
    Hu3DModelRotGet(model->id, &rot);
    return rot.y;
}

void fn_1_1F918(M701_MODEL *model, HuVecF *scale)
{
    Hu3DModelScaleSet(model->id, scale->x, scale->y, scale->z);
}

void fn_1_1F960(M701_MODEL *model, float scale)
{
    Hu3DModelScaleSet(model->id, scale, scale, scale);
}

void fn_1_1F9A8(M701_MODEL *model, float tpLvl)
{
    Hu3DModelTPLvlSet(model->id, tpLvl);
}

void fn_1_1F9E0(M701_MODEL *model, s16 layer)
{
    Hu3DModelLayerSet(model->id, layer);
}

void fn_1_1FA18(M701_MODEL *model, u16 camBit)
{
    Hu3DModelCameraSet(model->id, camBit);
}

u8 fn_1_1FA50(M701_MODEL *model, u16 camBit)
{
    return Hu3DModelCameraInfoSet(model->id, camBit) != 0;
}

s16 fn_1_1FA9C(M701_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color)
{
    s16 lightId = Hu3DModelLightIdGet(model->id, objName);
    return Hu3DGLightParamGet(lightId, pos, dir, color);
}

void fn_1_1FB04(M701_MODEL *model, u8 dynamic)
{
    Hu3DModelLightInfoSet(model->id, !dynamic);
}

void fn_1_1FB48(M701_MODEL *model, HuVecF *amb)
{
    HU3D_MODEL *data = &Hu3DData[model->id];
    data->ambR = amb->x;
    data->ambG = amb->y;
    data->ambB = amb->z;
}

void fn_1_1FB8C(M701_MODEL *model, void *hookData)
{
    Hu3DData[model->id].hookData = hookData;
}

MtxPtr fn_1_1FBAC(M701_MODEL *model)
{
    return Hu3DData[model->id].mtx;
}

void fn_1_1FBCC(M701_MODEL *model, Mtx mtx)
{
    MtxPtr src = Hu3DData[model->id].mtx;
    PSMTXCopy(mtx, src);
}

void fn_1_1FC34(M701_MODEL *model, char *objName, Mtx mtx)
{
    Hu3DModelObjMtxGet(model->id, objName, mtx);
}

HSF_OBJECT *fn_1_1FC78(M701_MODEL *model, char *objName)
{
    return Hu3DModelObjPtrGet(model->id, objName);
}

static inline void M701_ModelObjNames(M701_MODEL *model, M701_VECTOR *out)
{
    out->size = 0;
    if (model->id >= 0) {
        HSF_DATA *hsf = Hu3DData[model->id].hsf;
        HSF_OBJECT *obj = hsf->object;
        s32 i;
        for (i = 0; i < hsf->objectNum; i++, obj++) {
            fn_1_3970(out, (u32 *)out->data + out->size, 1, (u32 *)obj);
        }
    }
}

/* Lists the names of the model's objects. */
void fn_1_1FCC4(M701_MODEL *model, M701_VECTOR *out)
{
    M701_ModelObjNames(model, out);
}


/* Lists the names of the model's objects but one. */
void fn_1_1FD70(M701_MODEL *model, M701_VECTOR *out, char *exclude)
{
    M701_VECTOR names;
    names.cap = 0;
    names.size = 0;
    names.data = NULL;
    fn_1_14AEC(&names, 1, &exclude);
    fn_1_1FF28(model, out, &names);
    if (names.data) {
        fn_1_1216C(names.data);
    }
}

M701_VECTOR *fn_1_1FE08(M701_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1216C(vec->data);
        }
        if (del > 0) {
            fn_1_1216C(vec);
        }
    }
    return vec;
}

M701_VECTOR *fn_1_1FE9C(M701_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1216C(vec->data);
        }
        if (del > 0) {
            fn_1_1216C(vec);
        }
    }
    return vec;
}


/* Lists the names of the model's objects that are not in exclude. */
void fn_1_1FF28(M701_MODEL *model, M701_VECTOR *out, M701_VECTOR *exclude)
{
    u32 i;
    M701_ModelObjNames(model, out);
    if (out->size && exclude->size) {
        for (i = 0; i < exclude->size; i++) {
            char **it;
            for (it = out->data; it != (char **)out->data + out->size; it++) {
                if (strcmp(((char **)exclude->data)[i], *it) == 0) {
                    it = fn_1_20CB0(out, it) - 1;
                }
            }
        }
    }
}

void fn_1_200A4(M701_MODEL *model)
{
    Hu3DModelShadowSet(model->id);
}

#define M701_OBJ_SCALE(obj) ((HuVecF *)((u8 *)(obj) + 0x34))

void fn_1_200D4(M701_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData |= 0x400;
}

void fn_1_20138(M701_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x400;
}

void fn_1_2019C(M701_MODEL *model)
{
    Hu3DModelShadowReset(model->id);
}


void fn_1_201CC(M701_MODEL *model)
{
    Hu3DModelShadowMapSet(model->id);
}

void fn_1_201FC(M701_MODEL *model, char *objName)
{
    Hu3DModelShadowMapObjSet(model->id, objName);
}

void fn_1_20234(M701_MODEL *model)
{
    Hu3DModelShadowMapReset(model->id);
}

void fn_1_20264(M701_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x8;
}

void fn_1_202C8(M701_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags |= 0x400;
}

void fn_1_20328(M701_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags &= ~0x400;
}

/* Hides an object (flag 0x400 and scale 0). */
void fn_1_20388(M701_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags |= 0x400;
    scale = M701_OBJ_SCALE(obj);
    scale->x = 0.0f;
    scale->y = 0.0f;
    scale->z = 0.0f;
}

void fn_1_2041C(M701_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags &= ~0x400;
    scale = M701_OBJ_SCALE(obj);
    scale->x = 1.0f;
    scale->y = 1.0f;
    scale->z = 1.0f;
}

void fn_1_204B0(M701_MODEL *model, char *objName, HuVecF *pos)
{
    Hu3DModelObjPosGet(model->id, objName, pos);
}

void fn_1_20500(M701_MODEL *model, float time)
{
    Hu3DMotionTimeSet(model->id, time);
}

void fn_1_20538(M701_MODEL *model, float time)
{
    Hu3DMotionOverlayTimeSet(model->id, time);
}

void fn_1_20570(M701_MODEL *model, float time)
{
    Hu3DMotionShapeTimeSet(model->id, time);
}

void fn_1_205A8(M701_MODEL *model, float start, float end)
{
    if (Hu3DMotionShiftIDGet(model->id) < 0) {
        Hu3DMotionStartEndSet(model->id, start, end);
    }
    else {
        Hu3DMotionShiftStartEndSet(model->id, start, end);
    }
}

float fn_1_20620(M701_MODEL *model)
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

float fn_1_206A4(M701_MODEL *model)
{
    return Hu3DMotionOverlayTimeGet(model->id);
}

float fn_1_206D8(M701_MODEL *model)
{
    return Hu3DMotionShapeTimeGet(model->id);
}

float fn_1_2070C(M701_MODEL *model)
{
    return Hu3DMotionMaxTimeGet(model->id);
}

float fn_1_20740(M701_MODEL *model)
{
    return Hu3DMotionOverlayMaxTimeGet(model->id);
}

float fn_1_20774(M701_MODEL *model)
{
    return Hu3DMotionShapeMaxTimeGet(model->id);
}

/* Motion speed, in frames per frame or (perSecond) frames per second. */
void fn_1_207A8(M701_MODEL *model, float speed, u8 perSecond)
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

void fn_1_208B0(M701_MODEL *model, float speed, u8 perSecond)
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

BOOL fn_1_20950(M701_MODEL *model)
{
    BOOL end = FALSE;
    if (Hu3DMotionShiftIDGet(model->id) < 0 && Hu3DMotionEndCheck(model->id)) {
        end = TRUE;
    }
    return end;
}

/* Shape motion end check (a looping shape motion never ends). */
u8 fn_1_209B8(M701_MODEL *model)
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

u8 fn_1_20AE0(M701_MODEL *model)
{
    return Hu3DMotionOverlayEndCheck(model->id) != 0;
}

void fn_1_20B24(M701_MODEL *model)
{
    Hu3DMotionCalc(model->id);
}

void fn_1_20B54(M701_MODEL *model)
{
    Hu3DMotionOverlayReset(model->id);
}

void fn_1_20B84(M701_MODEL *model, char *objName, u32 attr)
{
    Hu3DMotionNoMotSet(model->id, objName, attr);
}

void fn_1_20BC4(M701_MODEL *model, char *objName, s16 hookId)
{
    Hu3DModelHookSet(model->id, objName, hookId);
}

void fn_1_20C04(M701_MODEL *model)
{
    Hu3DModelHookReset(model->id);
}

/* Moves model id to an object's position on this model. */
void fn_1_20C34(M701_MODEL *model, char *objName, s16 id)
{
    HuVecF pos;
    Hu3DModelObjPosGet(model->id, objName, &pos);
    Hu3DModelPosSet(id, pos.x, pos.y, pos.z);
}

void fn_1_20C88(void)
{
    lbl_1_bss_100 = 1;
}

void fn_1_20C9C(void)
{
    lbl_1_bss_101 = 1;
}

/* vector<char *>::erase */
char **fn_1_20CB0(M701_VECTOR *vec, char **pos)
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

void fn_1_20D40(M701_MT *mt, u32 seed)
{
    mt->mt[0] = seed;
    for (mt->index = 1; mt->index < 624; mt->index++) {
        mt->mt[mt->index] = 1812433253 * (mt->mt[mt->index - 1] ^ (mt->mt[mt->index - 1] >> 30)) + mt->index;
    }
}

void fn_1_20DB4(M701_MT *mt, u32 *key, u32 keyLen)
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

static inline u32 M701_MTNext(M701_MT *mt)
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

u32 fn_1_20F78(M701_MT *mt)
{
    return M701_MTNext(mt);
}

s32 fn_1_21104(M701_MT *mt)
{
    return M701_MTNext(mt) >> 1;
}

/* [0, 1] */
float fn_1_2129C(M701_MT *mt)
{
    return 2.3283064e-10f * (float)M701_MTNext(mt);
}

/* [0, 1) */
float fn_1_21460(M701_MT *mt)
{
    return 2.3283064e-10f * (float)M701_MTNext(mt);
}

/* (0, 1) */
float fn_1_21624(M701_MT *mt)
{
    return 2.3283064e-10f * (0.5f + (float)M701_MTNext(mt));
}

/* [0, 1) with 53-bit resolution */
double fn_1_217F8(M701_MT *mt)
{
    u32 a = M701_MTNext(mt) >> 5;
    u32 b = M701_MTNext(mt) >> 6;
    return 1.1102230246251565e-16 * (67108864.0 * a + b);
}

/* [0, 1) with 23-bit resolution */
float fn_1_21B70(M701_MT *mt)
{
    return 1.1920929e-07f * (float)(M701_MTNext(mt) >> 9);
}

/* ---- the player object (random.cpp holds the rest) ---- */


/* Pad number, or -1 for a computer player. */
static inline s32 M701_PlayerPad(M701_PLAYER *player)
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


static const u32 lbl_1_rodata_CC0[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };

/* TRUE when every human player's pad is unplugged or has rumble on. */


/* vector<u16>(num, value) */


/* ---- random.cpp ---- */

M701_MT lbl_1_bss_108;

void fn_1_21D40(u32 seed)
{
    fn_1_20D40(&lbl_1_bss_108, seed);
}

s32 fn_1_21D70(void)
{
    return fn_1_21104(&lbl_1_bss_108);
}

/* [0, max) */
s32 fn_1_21D98(s32 max)
{
    s32 value;
    if (max == 0) {
        value = 0;
    }
    else {
        value = fn_1_21104(&lbl_1_bss_108) % max;
    }
    return value;
}

float fn_1_21DF4(void)
{
    return fn_1_21B70(&lbl_1_bss_108);
}

float fn_1_21E1C(float max)
{
    return max * fn_1_217F8(&lbl_1_bss_108);
}

float fn_1_21E54(float min, float max)
{
    return min + (max - min) * fn_1_2129C(&lbl_1_bss_108);
}

void fn_1_21EA4(void)
{
    fn_1_20D40(&lbl_1_bss_108, 5489);
}
