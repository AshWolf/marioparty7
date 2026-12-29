#include "REL/m720DLL.h"
#include "REL/m720DLL_vec.h"

/* ---- 3D sound (no RCS Id: the end of the game's own files) ---- */

M720_PANINFO lbl_1_data_790[16] = { { 48, 80, 1.2f } };
M720_VOLINFO lbl_1_data_850 = { 32, 110, 20000.0f, 100.0f };

static inline HU3D_CAMERA *M720_CameraGet(u16 mask)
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

static inline M720_PANINFO *M720_PanInfoGet(u16 mask)
{
    s32 i;
    M720_PANINFO *info = lbl_1_data_790;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            return info;
        }
    }
    return lbl_1_data_790;
}

static inline s32 M720_VolumeCalc(float dist)
{
    M720_VOLINFO *vol = &lbl_1_data_850;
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

static inline void M720_PanSet(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    s32 i;
    M720_PANINFO *info = lbl_1_data_790;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            info->panMin = panMin;
            info->panMax = panMax;
            info->aspect = aspect;
        }
    }
}

static inline float M720_Project(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M720_PANINFO *info)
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

static inline s16 M720_PanCalc(HuVecF *screen, M720_PANINFO *info)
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

static inline float M720_CameraDist(u16 mask, HuVecF *pos)
{
    HU3D_CAMERA *cam = M720_CameraGet(mask);
    HuVecF dir;
    PSVECSubtract(&cam->pos, pos, &dir);
    return PSVECMag(&dir);
}

/* Pan of a 3D position as seen from the first camera in mask. */
static inline s16 M720_PanGet(u16 mask, HuVecF *pos)
{
    M720_PANINFO *info = M720_PanInfoGet(mask);
    HU3D_CAMERA *cam = M720_CameraGet(mask);
    HuVecF screen;
    M720_Project(pos, &screen, cam, info);
    return M720_PanCalc(&screen, info);
}

HU3D_CAMERA *fn_1_10B64(u16 mask)
{
    return M720_CameraGet(mask);
}

M720_PANINFO *fn_1_10BC8(u16 mask)
{
    return M720_PanInfoGet(mask);
}

float fn_1_10C2C(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M720_PANINFO *info)
{
    return M720_Project(pos, out, cam, info);
}

s32 fn_1_10D80(float dist)
{
    return M720_VolumeCalc(dist);
}

s16 fn_1_10E74(HuVecF *screen, M720_PANINFO *info)
{
    return M720_PanCalc(screen, info);
}

s32 fn_1_10F64(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_10F8C(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_10FB4(s32 volMin, s32 volMax, float distNear, float distFar)
{
    M720_VOLINFO *vol = &lbl_1_data_850;
    vol->volMin = volMin;
    vol->volMax = volMax;
    vol->distNear = distNear;
    vol->distFar = distFar;
}

void fn_1_10FE0(void) { }

void fn_1_10FE4(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    M720_PanSet(mask, panMin, panMax, aspect);
}

void fn_1_11044(s32 layout)
{
    switch (layout) {
        case 0:
            M720_PanSet(1, 48, 80, 1.2f);
            break;
        case 1:
            M720_PanSet(3, 48, 80, 2.4f);
            break;
        case 2:
            M720_PanSet(1, 48, 64, 0.6f);
            M720_PanSet(2, 64, 80, 0.6f);
            break;
        case 3:
            M720_PanSet(5, 48, 64, 1.2f);
            M720_PanSet(10, 64, 80, 1.2f);
            break;
        case 4:
            M720_PanSet(1, 48, 56, 0.3f);
            M720_PanSet(2, 56, 64, 0.3f);
            M720_PanSet(4, 64, 72, 0.3f);
            M720_PanSet(8, 72, 80, 0.3f);
            break;
    }
}

s32 fn_1_1146C(u16 camMask, HuVecF *pos)
{
    return M720_VolumeCalc(M720_CameraDist(camMask, pos));
}

s16 fn_1_115F0(u16 mask, HuVecF *pos)
{
    return M720_PanGet(mask, pos);
}

void fn_1_11888(u16 mask, HuVecF *pos, s32 *vol, s32 *pan)
{
    M720_PANINFO *info = M720_PanInfoGet(mask);
    HU3D_CAMERA *cam = M720_CameraGet(mask);
    HuVecF screen;
    float dist = M720_Project(pos, &screen, cam, info);
    *vol = (s16)M720_VolumeCalc(dist);
    *pan = M720_PanCalc(&screen, info);
}

s32 fn_1_11C68(u16 mask, s32 seId, HuVecF *pos)
{
    return HuAudFXPlayPan(seId, M720_PanGet(mask, pos));
}

void fn_1_11F28(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    HuAudFXPlayDelayPan(seId, M720_PanGet(mask, pos), delay);
}

s32 fn_1_121F0(u16 mask, s32 seId, HuVecF *pos)
{
    M720_PANINFO *info = M720_PanInfoGet(mask);
    HU3D_CAMERA *cam = M720_CameraGet(mask);
    HuVecF screen;
    float dist = M720_Project(pos, &screen, cam, info);
    s32 vol = M720_VolumeCalc(dist);
    return HuAudFXPlayVolPan(seId, vol, M720_PanCalc(&screen, info));
}

void fn_1_125E8(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    M720_PANINFO *info = M720_PanInfoGet(mask);
    HU3D_CAMERA *cam = M720_CameraGet(mask);
    HuVecF screen;
    float dist = M720_Project(pos, &screen, cam, info);
    s32 vol = M720_VolumeCalc(dist);
    HuAudFXPlayDelayVolPan(seId, vol, M720_PanCalc(&screen, info), delay);
}

s16 fn_1_129E8(u16 mask, s32 seNo, HuVecF *pos)
{
    s16 pan = M720_PanGet(mask, pos);
    HuAudFXPanning(seNo, pan);
    return pan;
}

void fn_1_12CB8(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M720_PanGet(mask, pos));
}

BOOL fn_1_12F78(u16 mask, s32 seNo, HuVecF *pos)
{
    return HuAudFXVolSet(seNo, M720_VolumeCalc(M720_CameraDist(mask, pos))) == 0;
}

void fn_1_13118(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoiceVolSet(charNo, M720_VolumeCalc(M720_CameraDist(mask, pos)));
}

void fn_1_132B0(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M720_PanGet(mask, pos));
    CharModelVoiceVolSet(charNo, M720_VolumeCalc(M720_CameraDist(mask, pos)));
}

BOOL fn_1_136FC(s32 seNo, s16 pitch)
{
    return HuAudFXPitchSet(seNo, pitch) == 0;
}

/* ---- Sprite animation cache: std::map<u32 dataNum, ANIMDATA *> ---- */

M720_TREE *lbl_1_bss_78;

#define M720_TREE_PARENT(node) ((M720_TREENODE *)((node)->parentColor & ~1))
#define M720_TREE_RED(node) ((node)->parentColor & 1)
#define M720_TREE_END(tree) ((M720_TREENODE *)&(tree)->root)

static inline M720_TREE *M720_AnimCacheCreate(void)
{
    M720_TREE *tree = lbl_1_bss_78;
    if (tree == NULL) {
        tree = fn_1_14F80(sizeof(M720_TREE));
        if (tree) {
            u8 comp;
            u8 alloc;
            lbl_1_bss_78 = tree;
            fn_1_144E0(tree, &comp, &alloc);
        }
    }
    return tree;
}

static inline void M720_TreeClear(M720_TREE *tree)
{
    if (tree && tree->root) {
        fn_1_14074(tree, tree->root);
    }
}

static inline ANIMDATA *M720_AnimCacheGet(u32 dataNum)
{
    M720_TREE *tree = lbl_1_bss_78;
    M720_TREENODE *it;
    ANIMDATA *anim;
    fn_1_13F68(&it, tree, &dataNum);
    if (it != M720_TREE_END(tree)) {
        return it->value;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_13E40(tree, &dataNum)->value = anim;
    HuSprAnimLock(anim);
    return anim;
}

M720_TREE *fn_1_13734(void)
{
    return M720_AnimCacheCreate();
}

M720_TREE *fn_1_137B4(M720_TREE *tree, s16 del)
{
    if (tree) {
        M720_TreeClear(tree);
        if (del > 0) {
            fn_1_15080(tree);
        }
    }
    return tree;
}

void fn_1_13838(void)
{
    M720_TREE *tree = lbl_1_bss_78;
    if (tree) {
        M720_TreeClear(tree);
        if (tree) {
            lbl_1_bss_78 = NULL;
        }
        fn_1_15080(tree);
    }
}

ANIMDATA *fn_1_138D4(u32 dataNum)
{
    return M720_AnimCacheGet(dataNum);
}

M720_TREE *fn_1_13994(void)
{
    return M720_AnimCacheCreate();
}

void fn_1_13A14(void)
{
    M720_TREE *tree = lbl_1_bss_78;
    if (tree) {
        M720_TreeClear(tree);
        if (tree) {
            lbl_1_bss_78 = NULL;
        }
        fn_1_15080(tree);
    }
}

void fn_1_13AB0(u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    while (dataNum != end) {
        M720_AnimCacheGet(*dataNum++);
    }
}

ANIMDATA *fn_1_13BA0(u32 dataNum)
{
    return M720_AnimCacheGet(dataNum);
}

void fn_1_13C7C(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT)
{
    ANIMDATA *anim = M720_AnimCacheGet(dataNum);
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

M720_TREE *fn_1_13DC4(M720_TREE *tree, s16 del)
{
    if (tree) {
        M720_TreeClear(tree);
        if (del > 0) {
            fn_1_15080(tree);
        }
    }
    return tree;
}

/* operator[]: find the key or insert it with a NULL value. */
M720_TREEPAIR *fn_1_13E40(M720_TREE *tree, u32 *key)
{
    M720_TREENODE *found = NULL;
    M720_TREENODE *parent = M720_TREE_END(tree);
    M720_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M720_TREEPAIR pair;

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
        return (M720_TREEPAIR *)&fn_1_14520(tree, parent, left, leftmost, &pair)->key;
    }
    return (M720_TREEPAIR *)&found->key;
}

/* find(): lower bound, then end() unless the keys are equal. */
void fn_1_13F68(M720_TREENODE **result, M720_TREE *tree, u32 *key)
{
    M720_TREENODE *node = tree->root;
    M720_TREENODE *lower = M720_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M720_TREE_END(tree) || *key < lower->key) {
        *result = M720_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

void fn_1_14CB4(void *alloc);
void fn_1_14CB8(M720_TREE *tree);
void fn_1_14CE4(void *alloc, void *pair);

/* Destroys a subtree (the target inlines two levels of the recursion). */
void fn_1_14074(M720_TREE *tree, M720_TREENODE *node)
{
    if (node->left) {
        fn_1_14074(tree, node->left);
    }
    if (node->right) {
        fn_1_14074(tree, node->right);
    }
    fn_1_14CE4(fn_1_144DC(tree), &node->key);
    fn_1_14CBC(fn_1_144D4(tree), node, 1);
}

void *fn_1_144D4(M720_TREE *tree)
{
    return &tree->root;
}

void *fn_1_144DC(M720_TREE *tree)
{
    return tree;
}

M720_TREE *fn_1_144E0(M720_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M720_TREE_END(tree);
    return tree;
}

M720_TREENODE *fn_1_14520(M720_TREE *tree, M720_TREENODE *parent, u8 left, u8 leftmost, M720_TREEPAIR *pair)
{
    M720_TREENODE *node;
    if (tree->size > (u32)-2) {
        fprintf(M720_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_14F80(sizeof(M720_TREENODE));
    if (node == NULL) {
        fprintf(M720_STDERR, "Memory allocation failure");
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
    fn_1_14688(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* Red-black rebalance after an insert. */
void fn_1_14688(M720_TREENODE *x, M720_TREENODE *root)
{
    M720_TREENODE *y;
    x->parentColor |= 1;
    while (x != root && M720_TREE_RED(M720_TREE_PARENT(x))) {
        M720_TREENODE *parent = M720_TREE_PARENT(x);
        M720_TREENODE *grand = M720_TREE_PARENT(parent);
        if (parent == grand->left) {
            y = grand->right;
            if (y && M720_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->right) {
                    x = parent;
                    fn_1_14B90(x, &root);
                }
                M720_TREE_PARENT(x)->parentColor &= ~1;
                M720_TREE_PARENT(M720_TREE_PARENT(x))->parentColor |= 1;
                fn_1_14AC8(M720_TREE_PARENT(M720_TREE_PARENT(x)), &root);
            }
        }
        else {
            y = grand->left;
            if (y && M720_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->left) {
                    x = parent;
                    fn_1_14AC8(x, &root);
                }
                M720_TREE_PARENT(x)->parentColor &= ~1;
                M720_TREE_PARENT(M720_TREE_PARENT(x))->parentColor |= 1;
                fn_1_14B90(M720_TREE_PARENT(M720_TREE_PARENT(x)), &root);
            }
        }
    }
    root->parentColor &= ~1;
}

/* Rotate right. */
void fn_1_14AC8(M720_TREENODE *x, M720_TREENODE **root)
{
    M720_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M720_TREE_PARENT(x)->left) {
        M720_TREE_PARENT(x)->left = y;
    }
    else {
        M720_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* Rotate left. */
void fn_1_14B90(M720_TREENODE *x, M720_TREENODE **root)
{
    M720_TREENODE *y = x->right;
    if (*root == x) {
        *root = y;
    }
    x->right = y->left;
    if (y->left) {
        y->left->parentColor = (u32)x | (y->left->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M720_TREE_PARENT(x)->left) {
        M720_TREE_PARENT(x)->left = y;
    }
    else {
        M720_TREE_PARENT(x)->right = y;
    }
    y->left = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

M720_TREE *fn_1_14C58(M720_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_78 = NULL;
        if (del > 0) {
            fn_1_15080(tree);
        }
    }
    return tree;
}

void fn_1_14CB4(void *alloc) { }

void fn_1_14CB8(M720_TREE *tree) { }

void fn_1_14CBC(void *alloc, M720_TREENODE *node, s32 num)
{
    fn_1_15080(node);
}

void fn_1_14CE4(void *alloc, void *pair) { }

/* ---- heap.cpp ---- */

extern const s32 lbl_1_rodata_6C0; /* heap size (game.c) */
const s32 lbl_1_rodata_D38 = 1; /* heap kind */

M720_MEMMAN *lbl_1_bss_80;

static inline void *M720_HeapAlloc(s32 size)
{
    void *ptr;
    switch (lbl_1_rodata_D38) {
        case 0:
            ptr = HuMemDirectMallocNum(HEAP_HEAP, size, 0x10000000);
            break;
        default:
            ptr = HuMemDirectMallocNum(HEAP_MODEL, size, 0x10000000);
            break;
    }
    return ptr;
}

void *fn_1_14CE8(s32 size)
{
    return M720_HeapAlloc(size);
}

void fn_1_14D6C(void)
{
    if (lbl_1_bss_80 == NULL) {
        s32 size = lbl_1_rodata_6C0;
        lbl_1_bss_80 = fn_1_151DC(M720_HeapAlloc(size), size);
    }
}

/* ---- MSL pointer-to-member runtime (ptmf), as in m717 sub6 ---- */
#ifdef __MWERKS__
/* __ptmf_test: nonzero if the member pointer is set. */
asm s32 fn_1_14E38(register void *ptmf)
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
asm s32 fn_1_14E68(register void *a, register void *b)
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
asm void fn_1_14EA4(void)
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
asm void fn_1_14ED8(void)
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
asm void fn_1_14F0C(void)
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
asm void fn_1_14F34(void)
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
asm void *fn_1_14F5C(register s32 offset, register void *src, register void *dst)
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

void *fn_1_14F80(u32 size)
{
    void *ptr;
    if (lbl_1_bss_80 == NULL) {
        fn_1_14D6C();
    }
    ptr = fn_1_153CC(lbl_1_bss_80, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void *fn_1_15000(u32 size)
{
    void *ptr;
    if (lbl_1_bss_80 == NULL) {
        fn_1_14D6C();
    }
    ptr = fn_1_153CC(lbl_1_bss_80, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void fn_1_15080(void *ptr)
{
    if (!lbl_1_bss_80) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_1522C(lbl_1_bss_80, ptr);
}

void fn_1_150E4(void *ptr)
{
    if (!lbl_1_bss_80) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_1522C(lbl_1_bss_80, ptr);
}

/* ---- heap.cpp: the block allocator ---- */

/* Takes size bytes from a free block, splitting it when 32 bytes or more are left. */
void *fn_1_15148(M720_MEMMAN *man, M720_MEMBLOCK *block, s32 size)
{
    M720_MEMBLOCK *rest;
    s32 restSize;
    if (block == NULL) {
        return NULL;
    }
    restSize = block->size - size;
    if (restSize < 32) {
        block->size = -block->size;
        return block + 1;
    }
    rest = (M720_MEMBLOCK *)((u8 *)block + size);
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

M720_MEMMAN *fn_1_151DC(void *buf, s32 size)
{
    M720_MEMMAN *man = buf;
    fn_1_15354(man, man + 1, size - sizeof(M720_MEMMAN));
    return man;
}

void fn_1_1522C(M720_MEMMAN *man, void *ptr)
{
    M720_MEMBLOCK *block;
    M720_MEMBLOCK *next;
    M720_MEMBLOCK *prev;
    if (ptr == NULL) {
        return;
    }
    block = (M720_MEMBLOCK *)ptr - 1;
    block->size = -block->size;
    block->freeNext = man->freeList;
    man->freeList = block;
    next = block->next;
    if (next->size > 0 && next > block) {
        block->size += next->size;
        block->next = next->next;
        next->next->prev = block;
        fn_1_15310(man, next);
    }
    prev = block->prev;
    if (prev->size > 0 && prev < block) {
        prev->size += block->size;
        prev->next = block->next;
        prev->next->prev = prev;
        fn_1_15310(man, block);
    }
}

/* Unlinks a block from the free list. */
void fn_1_15310(M720_MEMMAN *man, M720_MEMBLOCK *block)
{
    M720_MEMBLOCK **link;
    man->freeNum--;
    for (link = &man->freeList; *link != block; link = &(*link)->freeNext) { }
    *link = block->freeNext;
}

void fn_1_15354(M720_MEMMAN *man, void *start, s32 size)
{
    M720_MEMBLOCK *first = (M720_MEMBLOCK *)(((u32)start + 31) & ~31);
    size = (size - ((u32)first - (u32)start)) & ~31;
    man->freeList = first;
    man->freeNum = 1;
    man->first = first;
    first->next = first;
    first->prev = first;
    first->size = size;
    first->freeNext = NULL;
}

void *fn_1_153CC(M720_MEMMAN *man, u32 size)
{
    size = ((size + 31) & ~31) + sizeof(M720_MEMBLOCK);
    return fn_1_15148(man, fn_1_15434(man, size), size);
}

/* First fit: removes and returns the first free block of at least size bytes. */
M720_MEMBLOCK *fn_1_15434(M720_MEMMAN *man, u32 size)
{
    M720_MEMBLOCK **link = &man->freeList;
    while (*link) {
        M720_MEMBLOCK *block = *link;
        if (block->size >= size) {
            *link = block->freeNext;
            return block;
        }
        link = &block->freeNext;
    }
    return NULL;
}

/* ---- camera.cpp ---- */

static inline float M720_AngleWrap(M720_WRAPANGLE *a, float x)
{
    if (x < a->min) {
        return a->max - fmod(a->min - x, a->range);
    }
    else if (x >= a->max) {
        return a->min + fmod(x - a->max, a->range);
    }
    return x;
}

static inline float M720_Clamp1(float x)
{
    if (x < -1.0f) {
        return -1.0f;
    }
    if (x > 1.0f) {
        return 1.0f;
    }
    return x;
}

const HuVecF lbl_1_rodata_D84 = { 0.0f, 0.0f, 0.0f };

/* from m701DLL/lib:fn_1_12578 */
M720_COMPAD *fn_1_1548C(M720_COMPAD *pad, u16 camBit, float dir)
{
    pad->camBit = camBit;
    fn_1_15BCC(&pad->dir, -3.1415927f, 3.1415927f, dir);
    pad->stickX = 0.0f;
    pad->stickY = 0.0f;
    pad->btnDown = 0;
    pad->btn = 0;
    return pad;
}

/* from m701DLL/lib:fn_1_1260C */
M720_COMPAD *fn_1_15520(M720_COMPAD *pad, s16 del)
{
    if (pad && del > 0) {
        fn_1_15080(pad);
    }
    return pad;
}

/* from m701DLL/lib:fn_1_12658 */
void fn_1_1556C(M720_COMPAD *pad, float dir)
{
    fn_1_15A3C(&pad->dir, dir);
    pad->stickX = 0.0f;
    pad->stickY = 0.0f;
    pad->btnDown = 0;
    pad->btn = 0;
}

/* from m701DLL/lib:fn_1_126C0 */
void fn_1_155D4(M720_COMPAD *pad, u32 btn)
{
    pad->btn |= btn;
}

/* from m701DLL/lib:fn_1_126D0 */
void fn_1_155E4(M720_COMPAD *pad, u32 btn)
{
    pad->btnDown |= btn;
}

/* from m701DLL/lib:fn_1_126E0 */
void fn_1_155F4(M720_COMPAD *pad)
{
    pad->btnDown |= 0x200;
}

/* from m701DLL/lib:fn_1_126F0 */
void fn_1_15604(M720_COMPAD *pad)
{
    pad->btnDown |= 0x100;
}

/* from m701DLL/lib:fn_1_12700 */
void fn_1_15614(M720_COMPAD *pad)
{
    pad->btn |= 0x100;
}

/* from m701DLL/lib:fn_1_12710 */
void fn_1_15624(M720_COMPAD *pad, HuVecF *dir, float rate)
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

    v = lbl_1_rodata_D84;
    v.x = dir->x;
    v.z = dir->z;
    Hu3DCameraPosGet(pad->camBit, &pos, &up, &target);
    target.y = pos.y;
    C_MTXLookAt(mtx, &pos, &up, &target);
    PSMTXMultVecSR(mtx, &v, &v);
    ang = atan2(v.x, v.z);
    half = fn_1_15A78(&pad->dir, ang) * 0.5f;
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
    fn_1_15AB4(&pad->dir, ang, r);
    pad->stickX = mag * sin(fn_1_15BC4(&pad->dir));
    pad->stickY = -mag * cos(fn_1_15BC4(&pad->dir));
}

/* from m701DLL/lib:fn_1_12940 */
void fn_1_15854(M720_COMPAD *pad, MGPLAYER *player)
{
    s32 x = 56.0f * M720_Clamp1(pad->stickX / 10.0f);
    s32 y = 56.0f * M720_Clamp1(pad->stickY / 10.0f);

    MgPlayerPadSet(player, x, y, pad->btnDown, pad->btn | pad->btnDown);
    fn_1_159F0(pad);
}

/* from m701DLL/lib:fn_1_12ADC */
void fn_1_159F0(M720_COMPAD *pad)
{
    pad->stickX = pad->stickX * 0.9;
    pad->stickY = pad->stickY * 0.9;
    pad->btnDown = 0;
    pad->btn = 0;
}

/* from m701DLL/lib:fn_1_12B28 */
void fn_1_15A3C(M720_WRAPANGLE *a, float x)
{
    a->value = fn_1_15B28(a, x);
}

/* from m701DLL/lib:fn_1_12B64 */
float fn_1_15A78(M720_WRAPANGLE *a, float x)
{
    return fn_1_15D30(a, a->value, x);
}

/* from m701DLL/lib:fn_1_12BA0 */
void fn_1_15AB4(M720_WRAPANGLE *a, float x, double rate)
{
    float d = fn_1_15D30(a, a->value, x);
    a->value = fn_1_15B28(a, a->value + rate * d);
}

/* from m701DLL/lib:fn_1_14CE4 */
float fn_1_15B28(M720_WRAPANGLE *a, float x)
{
    return M720_AngleWrap(a, x);
}

/* from m701DLL/lib:fn_1_12CB0 */
float fn_1_15BC4(M720_WRAPANGLE *a)
{
    return a->value;
}

/* from m701DLL/lib:fn_1_12CB8 */
M720_WRAPANGLE *fn_1_15BCC(M720_WRAPANGLE *a, float lo, float hi, float x)
{
    a->min = lo < hi ? lo : hi;
    a->max = lo > hi ? lo : hi;
    a->range = a->max - a->min;
    a->value = M720_AngleWrap(a, x);
    return a;
}

/* from m701DLL/lib:fn_1_12E1C */
float fn_1_15D30(M720_WRAPANGLE *a, float from, float to)
{
    float t = M720_AngleWrap(a, to);
    float f = M720_AngleWrap(a, from);
    float d = t - f;
    float ad = d < 0.0f ? -d : d;

    if (ad < a->range * 0.5f) {
        return d;
    }
    return (a->range - ad) * (d < 0.0f ? 1 : -1);
}

/* Turns the view: pitch about the camera's right axis, then yaw about world Y. */
void fn_1_15F48(M720_CAMERA *cam, float pitch, float yaw)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    Mtx pitchMtx;
    Mtx yawMtx;

    fn_1_1632C(cam, &right, &up, &back);
    PSMTXRotAxisRad(pitchMtx, &right, 0.017453292f * pitch);
    PSMTXRotRad(yawMtx, 'Y', 0.017453292f * yaw);
    PSMTXConcat(pitchMtx, yawMtx, rot);
    PSMTXMultVecSR(rot, &back, &back);
    PSMTXMultVecSR(rot, &up, &cam->up);
    PSVECSubtract(&cam->pos, &back, &cam->target);
}

/* Sets the pitch (degrees) about the camera's right axis. */
void fn_1_1600C(M720_CAMERA *cam, float pitch)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    float xx, zz;
    float len;

    fn_1_1632C(cam, &right, &up, &back);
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
void fn_1_16264(M720_CAMERA *cam, float roll)
{
    HuVecF dir;
    Mtx rot;
    PSVECSubtract(&cam->target, &cam->pos, &dir);
    PSMTXRotAxisRad(rot, &dir, 0.017453292f * roll);
    PSMTXMultVec(rot, &cam->up, &cam->up);
}

/* Levels the camera: up becomes perpendicular to the right axis in the horizontal plane. */
void fn_1_162D0(M720_CAMERA *cam)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    fn_1_1632C(cam, &right, &up, &back);
    right.y = 0.0f;
    PSVECCrossProduct(&back, &right, &cam->up);
}

void fn_1_1632C(M720_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back)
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

void fn_1_163D4(M720_CAMERA *cam, Mtx out)
{
    C_MTXLookAt(out, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(out, out);
}

/* Moves the camera by a vector given in view space. */
void fn_1_16428(M720_CAMERA *cam, HuVecF *ofs)
{
    Mtx m;
    HuVecF world;
    C_MTXLookAt(m, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(m, m);
    PSMTXMultVecSR(m, ofs, &world);
    fn_1_16490(cam, &world);
}

void fn_1_16490(M720_CAMERA *cam, HuVecF *ofs)
{
    PSVECAdd(ofs, &cam->target, &cam->target);
    PSVECAdd(ofs, &cam->pos, &cam->pos);
}

void fn_1_164E4(M720_CAMERA *cam)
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
void fn_1_16578(M720_CAMERA *cam, HuVecF *pos)
{
    HuVecF ofs;
    PSVECSubtract(pos, &cam->pos, &ofs);
    cam->pos.x = pos->x;
    cam->pos.y = pos->y;
    cam->pos.z = pos->z;
    PSVECAdd(&cam->target, &ofs, &cam->target);
}

/* Moves the camera to the point t of the way from a to b, keeping the view direction. */
void fn_1_165E4(M720_CAMERA *cam, HuVecF *a, HuVecF *b, float t)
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

void fn_1_1669C(M720_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosSetV(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_166DC(M720_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_1671C(M720_CAMERA *cam)
{
    Hu3DShadowPosSet(&cam->pos, &cam->up, &cam->target);
}

/* ---- camera_ut0.cpp ---- */

static inline void M720_CamFitInit(M720_CAMFIT *fit)
{
    fit->pts.cap = 0;
    fit->pts.size = 0;
    fit->pts.data = NULL;
    fit->rad.cap = 0;
    fit->rad.size = 0;
    fit->rad.data = NULL;
}

static inline void M720_CamFitKill(M720_CAMFIT *fit)
{
    if (fit->rad.data) {
        fn_1_15080(fit->rad.data);
    }
    fn_1_184A0(&fit->pts, 0);
}

/* Moves cam so that every target sphere fits in the view; returns the distance. */
float fn_1_16754(M720_CAMERA *cam, M720_FITVIEW *view, M720_VECTOR *targets)
{
    M720_CAMFIT fit;
    float dist;
    M720_CamFitInit(&fit);
    fn_1_16C68(&fit, cam, view, targets);
    dist = fit.dist;
    M720_CamFitKill(&fit);
    return dist;
}

M720_CAMFIT *fn_1_16820(M720_CAMFIT *fit, s16 del)
{
    if (fit) {
        if (&fit->rad && &fit->rad && &fit->rad && fit->rad.data) {
            fn_1_15080(fit->rad.data);
        }
        if (&fit->pts && &fit->pts) {
            fn_1_184A0(&fit->pts, 0);
        }
        if (del > 0) {
            fn_1_15080(fit);
        }
    }
    return fit;
}

M720_VECTOR *fn_1_168EC(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_15080(vec->data);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

M720_VECTOR *fn_1_16980(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_15080(vec->data);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

/* As fn_1_16754 for one target. */
float fn_1_16A0C(M720_CAMERA *cam, M720_FITVIEW *view, M720_FITTARGET *target)
{
    M720_VECTOR targets;
    M720_CAMFIT fit;
    float dist;
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_17A00(&targets, 1, &target);
    M720_CamFitInit(&fit);
    fn_1_16C68(&fit, cam, view, &targets);
    dist = fit.dist;
    M720_CamFitKill(&fit);
    if (targets.data) {
        fn_1_15080(targets.data);
    }
    return dist;
}

M720_VECTOR *fn_1_16B48(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_15080(vec->data);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

M720_VECTOR *fn_1_16BDC(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_15080(vec->data);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

void fn_1_16C68(M720_CAMFIT *fit, M720_CAMERA *cam, M720_FITVIEW *view, M720_VECTOR *targets)
{
    if (fn_1_16CF8(fit, cam, targets) > 0) {
        fn_1_16EC0(fit, view);
        fn_1_17060(fit);
        fn_1_17338(fit);
        fn_1_1740C(fit, view);
        fn_1_1771C(fit, cam);
    }
}

/* Collects the targets with a radius, in view space. */
s32 fn_1_16CF8(M720_CAMFIT *fit, M720_CAMERA *cam, M720_VECTOR *targets)
{
    s32 num = targets->size;
    s32 i;
    if (num <= 0) {
        return 0;
    }
    C_MTXLookAt(fit->view, &cam->pos, &cam->up, &cam->target);
    fn_1_18444(&fit->pts);
    fit->rad.size = 0;
    fn_1_18220(&fit->pts, num);
    fn_1_17AF8(&fit->rad, num);
    for (i = 0; i < num; i++) {
        M720_FITTARGET *target = ((M720_FITTARGET **)targets->data)[i];
        float radius = target->radius;
        if (!(radius <= 0.0f)) {
            fn_1_17C2C(&fit->pts, (HuVecF *)fit->pts.data + fit->pts.size, 1, &target->pos);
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

void fn_1_16EC0(M720_CAMFIT *fit, M720_FITVIEW *view)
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
void fn_1_17060(M720_CAMFIT *fit)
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

void fn_1_17338(M720_CAMFIT *fit)
{
    fit->halfW = (fit->maxX - fit->minX) * 0.5f / fit->scaleX;
    fit->halfH = (fit->maxY - fit->minY) * 0.5f / fit->scaleY;
    fit->dist = (fit->halfW > fit->halfH) ? fit->halfW : fit->halfH;
}

/* Widens the bounds to the view's aspect ratio and adds the margins. */
void fn_1_1740C(M720_CAMFIT *fit, M720_FITVIEW *view)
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
void fn_1_1771C(M720_CAMFIT *fit, M720_CAMERA *cam)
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

void fn_1_177E4(M720_FITVIEW *view)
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
void fn_1_17878(M720_FITVIEW *view, u16 bit)
{
    float fov;
    float near;
    float far;
    Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
    Hu3DCameraPerspectiveSet(bit, 57.29578f * view->fov, near, far, view->w / view->h);
}

/* Reads the fov of a Hu3D camera into the view (in radians). */
void fn_1_178F0(M720_FITVIEW *view, u16 bit)
{
    float tmp;
    Hu3DCameraPerspectiveGet(bit, &view->fov, &tmp, &tmp);
    view->fov = 0.017453292f * view->fov;
}

M720_VECTOR *fn_1_17948(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_184A0(vec, 0);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

M720_VECTOR *fn_1_179A8(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_184A0(vec, 0);
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

void fn_1_17A00(M720_VECTOR *vec, s32 num, void *value)
{
    if (num) {
        u32 *data;
        u32 n;
        if ((u32)num > 0x3FFFFFFF) {
            fprintf(M720_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_14F80(num * 4);
        if (data == NULL) {
            fprintf(M720_STDERR, "Memory allocation failure");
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
void fn_1_17AF8(M720_VECTOR *vec, u32 num)
{
    M720_VectorReserve(vec, num, 4, 0x3FFFFFFF);
}

void fn_1_17C2C(M720_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    M720_VectorInsert(vec, pos, num, value, sizeof(HuVecF), 0x15555555);
}

void fn_1_18220(M720_VECTOR *vec, u32 num)
{
    M720_VectorReserve(vec, num, sizeof(HuVecF), 0x15555555);
}

void fn_1_18444(M720_VECTOR *vec)
{
    vec->size = 0;
}

void *fn_1_184A0(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        vec->size = 0;
        if (vec->data) {
            fn_1_15080(vec->data);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}
/* from m756DLL lib fn_1_15498 */
extern void *lbl_1_data_930[8];
M720_CAMMOTION *fn_1_18544(M720_CAMMOTION *cam, u32 dataNum, u16 camBit)
{
    cam->model.id = -1;
    fn_1_1FE90(&cam->listener, 1002);
    cam->vtbl = lbl_1_data_930;
    cam->listener.vtbl = &lbl_1_data_930[2];
    cam->motion = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_1866C(cam, camBit);
    fn_1_2400C(&cam->model, 0x40000002);
    return cam;
}

/* from m756DLL lib fn_1_15530 */
M720_CAMMOTION *fn_1_185DC(M720_CAMMOTION *cam, s16 del)
{
    if (cam) {
        cam->vtbl = lbl_1_data_930;
        cam->listener.vtbl = &lbl_1_data_930[2];
        Hu3DMotionKill(cam->motion);
        fn_1_1FF6C(&cam->listener, 0);
        if (cam) {
            fn_1_23FC4(&cam->model, -1);
        }
        if (del > 0) {
            fn_1_15080(cam);
        }
    }
    return cam;
}

/* from m756DLL lib fn_1_155C0 */
void fn_1_1866C(M720_CAMMOTION *cam, u16 camBit)
{
    fn_1_23FC4(&cam->model, Hu3DModelCameraCreate(cam->motion, camBit));
    Hu3DCameraMotionStart(cam->model.id, camBit);
    fn_1_243A0(&cam->model, 0);
    fn_1_25168(&cam->model, 1.0f, 1);
}

/* from m756DLL lib fn_1_1771C */
void fn_1_186F8(M720_CAMMOTION *cam, u16 camBit)
{
    if (fn_1_187A8(cam)) {
        Hu3DCameraMotionOn(cam->model.id, camBit);
    }
}

/* from m756DLL lib fn_1_156A8 */
void fn_1_18754(M720_CAMMOTION *cam)
{
    if (fn_1_187A8(cam)) {
        Hu3DCameraMotionOff(cam->model.id);
    }
}

/* from m756DLL lib fn_1_19D7C */
u8 fn_1_187A8(M720_CAMMOTION *cam)
{
    return cam->model.id != -1;
}

/* from m756DLL lib fn_1_15730 */
float fn_1_187DC(M720_CAMMOTION *cam)
{
    float max;
    if (cam->model.id == -1) {
        return 0.0f;
    }
    max = fn_1_250CC(&cam->model);
    return fn_1_24FE0(&cam->model) / max;
}

/* from m756DLL lib fn_1_17878 */
void fn_1_18854(M720_CAMMOTION *cam)
{
    if (cam->model.id != -1 && fn_1_25310(&cam->model)) {
        fn_1_23FC4(&cam->model, -1);
    }
}

/* from m756DLL lib fn_1_15808 */
void fn_1_188B4(M720_LISTENER *listener)
{
    fn_1_18854((M720_CAMMOTION *)((u8 *)listener - 4));
}

/* from m756DLL lib fn_1_15810 */
M720_CAMMOTION *fn_1_188BC(M720_LISTENER *listener, s16 del)
{
    return fn_1_185DC((M720_CAMMOTION *)((u8 *)listener - 4), del);
}

/* from m756DLL lib fn_1_15818 */
M720_MODEL *fn_1_188C4(M720_MODEL *model, s16 del)
{
    if (model) {
        fn_1_23FC4(model, -1);
        if (del > 0) {
            fn_1_15080(model);
        }
    }
    return model;
}
/* camera motion vtable: rtti words, then dtor/event entries */
void *lbl_1_data_930[8] = { NULL, NULL, NULL, NULL, fn_1_188BC, fn_1_188B4, fn_1_185DC, fn_1_18854 };



/* ---- camera_ut1.cpp ---- */

static inline void M720_CamFromQuat(M720_CAMERA *cam, HuVecF *pos, Quaternion *rot)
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

/* ---- chara_motion.cpp ---- */

/* Motion names by the low 16 bits of their data number, for the warning in fn_1_191A8. */
char *lbl_1_data_11BC[196] = {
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

M720_CHARMODEL *fn_1_1891C(M720_CHARMODEL *chr, s32 charNo, s32 type)
{
    fn_1_23D4C(&chr->model, charNo, type);
    chr->charNo = charNo;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    CharMotionDataClose(chr->charNo);
    return chr;
}

M720_VECTOR *fn_1_189A8(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_199EC(vec, 0);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

M720_VECTOR *fn_1_18A08(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_199EC(vec, 0);
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

M720_CHARMODEL *fn_1_18A60(M720_CHARMODEL *chr)
{
    chr->model.id = -1;
    chr->charNo = -1;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    return chr;
}

M720_CHARMODEL *fn_1_18AB8(M720_CHARMODEL *chr, s16 del)
{
    if (chr) {
        M720_CHARMOTFUNC func;
        func.func = CharMotionKill;
        func.charNo = chr->charNo;
        fn_1_1933C(chr->motions.data, (M720_CHARMOT *)chr->motions.data + chr->motions.size, &func);
        CharMotionDataClose(chr->charNo);
        if (&chr->motions && &chr->motions) {
            fn_1_199EC(&chr->motions, 0);
        }
        if (chr && chr) {
            fn_1_23FC4(&chr->model, -1);
        }
        if (del > 0) {
            fn_1_15080(chr);
        }
    }
    return chr;
}

void fn_1_18BCC(M720_CHARMODEL *chr, s16 id, s32 charNo)
{
    fn_1_23FC4(&chr->model, id);
    chr->charNo = charNo;
}

static inline s16 M720_CharMotAdd(M720_CHARMODEL *chr, u32 dataNum)
{
    s16 motId = CharMotionCreate(chr->charNo, dataNum);
    M720_CHARMOT entry;
    entry.dataNum = dataNum;
    entry.motId = motId;
    fn_1_193B4(&chr->motions, (M720_CHARMOT *)chr->motions.data + chr->motions.size, 1, &entry);
    CharMotionDataClose(chr->charNo);
    return motId;
}

void fn_1_18C10(M720_CHARMODEL *chr, u32 dataNum)
{
    M720_CharMotAdd(chr, dataNum);
}

void fn_1_18CA0(M720_CHARMODEL *chr, u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    u32 *p;
    for (p = dataNum; p != end; p++) {
        M720_CharMotAdd(chr, *p);
    }
}

void fn_1_18D58(M720_CHARMODEL *chr, u32 dataNum, u32 attr)
{
    s16 cur;
    s16 motId;
    if (CharMotionEndCheck(chr->charNo)) {
        cur = -1;
    }
    else {
        cur = Hu3DMotionIDGet(chr->model.id);
    }
    motId = fn_1_191A8(chr, dataNum);
    if (motId != cur) {
        CharMotionSet(chr->charNo, motId);
        fn_1_24044(&chr->model, (0x40000007 & ~attr) | 0x40000000);
        fn_1_2400C(&chr->model, attr & 0x40000007);
    }
}

void fn_1_18E28(M720_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr)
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
    motId = fn_1_191A8(chr, dataNum);
    if (motId != cur) {
        CharModelAttrSet(chr->charNo, 0x40000002);
        CharMotionShiftSet(chr->charNo, motId, shift, start, attr);
    }
}

void fn_1_18F18(M720_CHARMODEL *chr, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_191A8(chr, dataNum), attr);
}

void fn_1_18F54(M720_CHARMODEL *chr, float time)
{
    CharMotionTimeSet(chr->charNo, time);
}

float fn_1_18F90(M720_CHARMODEL *chr)
{
    if (CharMotionShiftIDGet(chr->charNo) >= 0) {
        return CharMotionShiftTimeGet(chr->charNo) - 1.0f;
    }
    return CharMotionTimeGet(chr->charNo);
}

float fn_1_18FFC(M720_CHARMODEL *chr)
{
    return CharMotionMaxTimeGet(chr->charNo);
}

u8 fn_1_19030(M720_CHARMODEL *chr)
{
    return CharMotionEndCheck(chr->charNo) != 0;
}

u32 fn_1_19074(M720_CHARMODEL *chr)
{
    return (u32)(s32)(s16)CharMotionShiftIDGet(chr->charNo) >> 31;
}

void fn_1_190B0(M720_CHARMODEL *chr, u32 dataNum)
{
    s16 id = chr->model.id;
    Hu3DMotionOverlaySet(id, fn_1_191A8(chr, dataNum));
}

void fn_1_19104(M720_CHARMODEL *chr)
{
    CharModelAttrReset(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 1);
}

void fn_1_1914C(M720_CHARMODEL *chr)
{
    CharModelAttrSet(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 0);
}

u8 fn_1_19194(M720_CHARMOT *entry, u32 dataNum)
{
    return entry->dataNum == dataNum;
}

/* Motion id for a data number, loading it the first time it is asked for. */
s16 fn_1_191A8(M720_CHARMODEL *chr, u32 dataNum)
{
    M720_CHARMOT *begin = chr->motions.data;
    M720_CHARMOT *end = begin + chr->motions.size;
    M720_CHARMOT *it;
    for (it = begin; it != end; it++) {
        if (fn_1_19194(it, dataNum)) {
            break;
        }
    }
    if (it == end) {
        printf("****** Requested %s is not registered.\n", lbl_1_data_11BC[dataNum & 0xFFFF]);
        M720_CharMotAdd(chr, dataNum);
        return ((M720_CHARMOT *)chr->motions.data)[chr->motions.size - 1].motId;
    }
    return it->motId;
}

void fn_1_1933C(M720_CHARMOT *begin, M720_CHARMOT *end, M720_CHARMOTFUNC *func)
{
    for (; begin != end; begin++) {
        func->func(func->charNo, begin->motId);
    }
}

void fn_1_193B4(M720_VECTOR *vec, M720_CHARMOT *pos, s32 num, M720_CHARMOT *value)
{
    M720_VectorInsert(vec, pos, num, value, sizeof(M720_CHARMOT), 0x1FFFFFFF);
}

void *fn_1_199EC(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_19A78(vec);
        if (vec->data) {
            fn_1_15080(vec->data);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

void fn_1_19A78(M720_VECTOR *vec)
{
    vec->size = 0;
}

/* ---- debug.cpp ---- */

void fn_1_19AD4(void) { }

void fn_1_19AD8(void) { }

M720_DEBUGCAM *fn_1_19ADC(M720_DEBUGCAM *dbg)
{
    dbg->flag7 = 0;
    dbg->flag6 = 0;
    dbg->flag5 = 1;
    fn_1_164E4(&dbg->cam);
    return dbg;
}

void fn_1_19B40(M720_DEBUGCAM *dbg, s32 a, s32 b) { }

M720_CAMERA *fn_1_19B44(M720_CAMERA *dst, M720_CAMERA *src)
{
    *dst = *src;
    return dst;
}

/* ---- event.cpp: CEventBroadcaster and its std::map / std::set / priority_queue code ---- */

M720_BROADCASTER *lbl_1_bss_88;
void *lbl_1_bss_1C;

/* CEventReceiver vtables: slot 3 is OnEvent, pure in the base. */
void *lbl_1_data_1568[4] = { NULL, NULL, fn_1_1A978, NULL };
extern void *lbl_1_data_160[];

#define M720_SET_END(set) ((M720_TREENODE *)&(set)->root)
#define M720_SET_PARENT(node, parent) ((node)->parentColor = (u32)(parent) | ((node)->parentColor & 1))

static inline M720_TREENODE *M720_TreeMin(M720_TREENODE *node)
{
    while (node->left) {
        node = node->left;
    }
    return node;
}

/* In-order successor; the header (end) follows the last node. */
static inline M720_TREENODE *M720_TreeNext(M720_TREENODE *node)
{
    M720_TREENODE *parent;
    if (node->right) {
        return M720_TreeMin(node->right);
    }
    while (node != (parent = M720_TREE_PARENT(node))->left) {
        node = parent;
    }
    return parent;
}

/* Links a new node under parent and rebalances. */
static inline void M720_TreeLink(u32 *size, M720_TREENODE **rootp, M720_TREENODE **leftmostp, M720_TREENODE *parent, u8 left,
    u8 leftmost, M720_TREENODE *node)
{
    node->right = NULL;
    node->left = NULL;
    M720_SET_PARENT(node, parent);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    (*size)++;
    fn_1_14688(node, *rootp);
    if (leftmost) {
        *leftmostp = node;
    }
}

static inline void M720_BroadcasterInit(M720_BROADCASTER *bc)
{
    u8 comp;
    u8 alloc;
    u8 qcomp;
    M720_VECTOR empty;
    fn_1_1BCC0(&bc->channels, &comp, &alloc);
    empty.cap = 0;
    empty.size = 0;
    empty.data = NULL;
    fn_1_1EBD8(&bc->queue, &qcomp, &empty);
    fn_1_1E154(&empty, 0);
    lbl_1_bss_88 = bc;
    bc->frame = 0;
    bc->time = 0.0f;
}

M720_BROADCASTER *fn_1_19BA4(M720_BROADCASTER *bc)
{
    M720_BroadcasterInit(bc);
    return bc;
}

M720_EVQUEUE *fn_1_19C5C(M720_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue && queue) {
            fn_1_1E154(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_15080(queue);
        }
    }
    return queue;
}

M720_EVQUEUE *fn_1_19CC4(M720_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue) {
            fn_1_1E154(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_15080(queue);
        }
    }
    return queue;
}

M720_VECTOR *fn_1_19D24(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1E154(vec, 0);
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

M720_TREE *fn_1_19D7C(M720_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1B38C(map, (M720_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_15080(map);
        }
    }
    return map;
}

static inline void M720_BroadcasterKill(M720_BROADCASTER *bc)
{
    lbl_1_bss_88 = NULL;
    if (&bc->queue && &bc->queue && &bc->queue) {
        fn_1_1E154(&bc->queue.events, 0);
    }
    if (bc && bc && bc->channels.root) {
        fn_1_1B38C(&bc->channels, (M720_CHNODE *)bc->channels.root);
    }
}

M720_BROADCASTER *fn_1_19E00(M720_BROADCASTER *bc, s16 del)
{
    if (bc) {
        M720_BroadcasterKill(bc);
        if (del > 0) {
            fn_1_15080(bc);
        }
    }
    return bc;
}

/* Subscribes value to channel ch, adding the channel the first time. */
void fn_1_19ECC(M720_TREE *map, s32 ch, void *value)
{
    M720_INSRESULT result;
    M720_CHNODE *it;
    fn_1_1B1C8(&it, map, &ch);
    if (it == (M720_CHNODE *)M720_TREE_END(map)) {
        M720_SET set;
        M720_CHPAIR pair;
        M720_CHPAIR copy;
        M720_INSRESULT ins;
        u8 comp;
        u8 alloc;
        fn_1_1C3A0(&set, &comp, &alloc);
        fn_1_1DDFC(&pair, ch, &set);
        copy.ch = pair.ch;
        fn_1_1C29C(&copy.set, &pair.set);
        fn_1_1BB6C(&ins, map, &copy);
        it = ins.node;
        if (copy.set.root) {
            fn_1_1BD00(&copy.set, copy.set.root);
        }
        if (pair.set.root) {
            fn_1_1BD00(&pair.set, pair.set.root);
        }
        if (set.root) {
            fn_1_1BD00(&set, set.root);
        }
    }
    fn_1_1C160(&result, &it->set, &value);
}

M720_CHPAIR *fn_1_1A078(M720_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_1BD00(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_15080(pair);
        }
    }
    return pair;
}

M720_CHPAIR *fn_1_1A10C(M720_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_1BD00(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_15080(pair);
        }
    }
    return pair;
}

/* Unsubscribes value from every channel. */
void fn_1_1A1A0(M720_TREE *map, void *value)
{
    M720_TREENODE *it = map->leftmost;
    M720_TREENODE *end = M720_TREE_END(map);
    while (it != end) {
        fn_1_1B12C(&((M720_CHNODE *)it)->set, &value);
        fn_1_1B2D4(&it);
    }
}

void *fn_1_1A230(void *owner)
{
    M720_BROADCASTER *bc;
    lbl_1_bss_1C = owner;
    bc = fn_1_14F80(sizeof(M720_BROADCASTER));
    if (bc) {
        M720_BroadcasterInit(bc);
    }
    return owner;
}

void *fn_1_1A304(void *owner, s16 del)
{
    if (owner) {
        M720_BROADCASTER *bc = lbl_1_bss_88;
        if (bc) {
            M720_BroadcasterKill(bc);
            fn_1_15080(bc);
        }
        if (owner) {
            lbl_1_bss_1C = NULL;
        }
        if (del > 0) {
            fn_1_15080(owner);
        }
    }
    return owner;
}

/* Advances the clock one frame and delivers the queued messages that are due. */
void fn_1_1A408(void)
{
    M720_BROADCASTER *bc = lbl_1_bss_88;
    float time;
    if (bc) {
        bc->frame++;
        time = fn_1_1DF34(bc->frame);
        bc->time = time;
        while (bc->queue.events.size) {
            M720_EVENT *event = bc->queue.events.data;
            if (event->time > time) {
                break;
            }
            fn_1_1A4D8(bc, (M720_EVMSG *)event);
            fn_1_1EAC0(&bc->queue);
        }
    }
}

static inline void M720_Dispatch(M720_BROADCASTER *bc, M720_EVMSG *msg)
{
    M720_CHNODE *it;
    fn_1_1B1C8(&it, &bc->channels, &msg->ch);
    if (it != (M720_CHNODE *)M720_TREE_END(&bc->channels) && it->set.size) {
        M720_EVFUNC func;
        M720_TREENODE *node;
        M720_TREENODE *end = M720_SET_END(&it->set);
        func.func = fn_1_1A6A0;
        func.msg = msg;
        for (node = it->set.leftmost; node != end; fn_1_1B2D4(&node)) {
            func.func((M720_EVRECV *)node->key, func.msg);
        }
    }
    else {
        printf("CEventBroadcaster::WARNING\nlistener not found in ch.%d\n", msg->ch);
    }
}

void fn_1_1A4D8(M720_BROADCASTER *bc, M720_EVMSG *msg)
{
    M720_Dispatch(bc, msg);
}

u8 fn_1_1A6A0(M720_EVRECV *recv, M720_EVMSG *msg)
{
    ((void (*)(M720_EVRECV *, M720_EVMSG *))recv->vtbl[3])(recv, msg);
    return 0;
}

static inline void M720_Send(M720_EVMSG *msg, float delay)
{
    M720_BROADCASTER *bc = lbl_1_bss_88;
    if (bc) {
        if (delay > 0.0f) {
            M720_EVENT event;
            float time = bc->time + delay;
            event.ch = msg->ch;
            event.p1 = msg->p1;
            event.p2 = msg->p2;
            event.time = time;
            fn_1_1EB44(&bc->queue, &event);
        }
        else {
            M720_Dispatch(bc, msg);
        }
    }
}

void fn_1_1A6E0(M720_EVMSG *msg, float delay)
{
    M720_Send(msg, delay);
}

/* CEventReceiver ctor and dtor. */
M720_EVRECV *fn_1_1A95C(M720_EVRECV *recv)
{
    recv->vtbl = lbl_1_data_160;
    recv->vtbl = lbl_1_data_1568;
    return recv;
}

M720_EVRECV *fn_1_1A978(M720_EVRECV *recv, s16 del)
{
    if (recv) {
        M720_BROADCASTER *bc;
        recv->vtbl = lbl_1_data_1568;
        bc = lbl_1_bss_88;
        if (bc) {
            fn_1_1A1A0(&bc->channels, recv);
        }
        if (recv) {
            recv->vtbl = lbl_1_data_160;
        }
        if (del > 0) {
            fn_1_15080(recv);
        }
    }
    return recv;
}

void fn_1_1AA64(M720_EVRECV *recv, s32 ch)
{
    fn_1_19ECC(&lbl_1_bss_88->channels, ch, recv);
}

void fn_1_1AAB8(s32 ch, s32 p1, s32 p2, float delay)
{
    M720_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = p2;
    M720_Send(&msg, delay);
}

void fn_1_1AD7C(s32 ch, s32 p1, float delay)
{
    M720_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = 0;
    M720_Send(&msg, delay);
}

M720_TREE *fn_1_1B034(M720_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1B38C(map, (M720_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_15080(map);
        }
    }
    return map;
}

M720_SET *fn_1_1B0B0(M720_SET *set, s16 del)
{
    if (set) {
        if (set->root) {
            fn_1_1BD00(set, set->root);
        }
        if (del > 0) {
            fn_1_15080(set);
        }
    }
    return set;
}

/* set::erase(value): 1 if it was there. */
u8 fn_1_1B12C(M720_SET *set, void **value)
{
    M720_TREENODE *it;
    fn_1_1C3E0(&it, set, value);
    if (it == M720_SET_END(set)) {
        return 0;
    }
    fn_1_1CEE0(set, &it);
    return 1;
}

/* map::find (signed keys). */
void fn_1_1B1C8(M720_CHNODE **result, M720_TREE *map, s32 *ch)
{
    M720_CHNODE *node = (M720_CHNODE *)map->root;
    M720_CHNODE *lower = (M720_CHNODE *)M720_TREE_END(map);
    while (node) {
        if (!(node->ch < *ch)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == (M720_CHNODE *)M720_TREE_END(map) || *ch < lower->ch) {
        *result = (M720_CHNODE *)M720_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* iterator++ */
void fn_1_1B2D4(M720_TREENODE **it)
{
    *it = M720_TreeNext(*it);
}

/* Destroys a channel subtree with its listener sets. */
void fn_1_1B38C(M720_TREE *map, M720_CHNODE *node)
{
    if (node->left) {
        fn_1_1B38C(map, node->left);
    }
    if (node->right) {
        fn_1_1B38C(map, node->right);
    }
    fn_1_1A078((M720_CHPAIR *)&node->ch, -1);
    fn_1_15080(node);
}

void *fn_1_1BB54(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1BB5C(void *tree)
{
    return tree;
}

void *fn_1_1BB60(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1BB68(void *tree)
{
    return tree;
}

/* map::insert(pair) */
void fn_1_1BB6C(M720_INSRESULT *result, M720_TREE *map, void *pair)
{
    M720_CHPAIR *value = pair;
    M720_CHNODE *found = NULL;
    M720_CHNODE *parent = (M720_CHNODE *)M720_TREE_END(map);
    M720_CHNODE *node = (M720_CHNODE *)map->root;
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
        result->node = fn_1_1C4C8(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void *fn_1_1BCC0(M720_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M720_TREE_END(map);
    return map;
}

void fn_1_1BD00(M720_SET *set, M720_TREENODE *node)
{
    if (node->left) {
        fn_1_1BD00(set, node->left);
    }
    if (node->right) {
        fn_1_1BD00(set, node->right);
    }
    fn_1_15080(node);
}

/* set::insert(value) */
void fn_1_1C160(M720_INSRESULT *result, M720_SET *set, void **value)
{
    M720_TREENODE *found = NULL;
    M720_TREENODE *parent = M720_SET_END(set);
    M720_TREENODE *node = set->root;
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
        result->node = fn_1_1C608(set, parent, left, leftmost, value);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

/* set copy constructor */
M720_SET *fn_1_1C29C(M720_SET *dst, M720_SET *src)
{
    dst->size = src->size;
    dst->root = src->root;
    dst->leftmost = src->leftmost;
    if (src->root) {
        dst->root = fn_1_1C754(dst, src->root);
        M720_SET_PARENT(dst->root, M720_SET_END(dst));
        dst->leftmost = M720_TreeMin(dst->root);
    }
    else {
        dst->leftmost = M720_SET_END(dst);
    }
    return dst;
}

void *fn_1_1C3A0(M720_SET *set, u8 *comp, u8 *alloc)
{
    set->size = 0;
    set->root = NULL;
    set->leftmost = M720_SET_END(set);
    return set;
}

/* set::find */
void fn_1_1C3E0(M720_TREENODE **result, M720_SET *set, void **value)
{
    M720_TREENODE *node = set->root;
    M720_TREENODE *lower = M720_SET_END(set);
    while (node) {
        if (!(node->key < (u32)*value)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M720_SET_END(set) || (u32)*value < lower->key) {
        *result = M720_SET_END(set);
    }
    else {
        *result = lower;
    }
}

M720_CHNODE *fn_1_1C4C8(M720_TREE *map, M720_CHNODE *parent, u8 left, u8 leftmost, void *pair)
{
    M720_CHNODE *node;
    if (map->size > (u32)-2) {
        fprintf(M720_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_14F80(sizeof(M720_CHNODE));
    if (node == NULL) {
        fprintf(M720_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    fn_1_1DFE0(&map->root, (M720_CHPAIR *)&node->ch, pair);
    M720_TreeLink(&map->size, &map->root, &map->leftmost, (M720_TREENODE *)parent, left, leftmost, (M720_TREENODE *)node);
    return node;
}

M720_TREENODE *fn_1_1C608(M720_SET *set, M720_TREENODE *parent, u8 left, u8 leftmost, void **value)
{
    M720_TREENODE *node;
    if (set->size > (u32)-2) {
        fprintf(M720_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_14F80(0x10);
    if (node == NULL) {
        fprintf(M720_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = (u32)*value;
    }
    M720_TreeLink(&set->size, &set->root, &set->leftmost, parent, left, leftmost, node);
    return node;
}

/* Copies a listener subtree. */
M720_TREENODE *fn_1_1C754(M720_SET *set, M720_TREENODE *src)
{
    M720_TREENODE *node = fn_1_14F80(0x10);
    if (node == NULL) {
        fprintf(M720_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    node->right = NULL;
    node->left = NULL;
    node->key = src->key;
    node->parentColor = (node->parentColor & ~1) | (src->parentColor & 1);
    if (src->left) {
        node->left = fn_1_1C754(set, src->left);
        M720_SET_PARENT(node->left, node);
    }
    if (src->right) {
        node->right = fn_1_1C754(set, src->right);
        M720_SET_PARENT(node->right, node);
    }
    return node;
}

void fn_1_1CE44(u32 *parentColor, u8 red)
{
    if (red) {
        *parentColor |= 1;
    }
    else {
        *parentColor &= ~1;
    }
}

void fn_1_1CE70(M720_TREENODE *node, u8 red)
{
    if (red) {
        node->parentColor |= 1;
    }
    else {
        node->parentColor &= ~1;
    }
}

u8 fn_1_1CE9C(M720_TREENODE *node)
{
    return (node->parentColor & 1) != 0;
}

void fn_1_1CECC(u32 *parentColor, M720_TREENODE *parent)
{
    *parentColor = (u32)parent | (*parentColor & 1);
}

/* set::erase(iterator) */
void fn_1_1CEE0(M720_SET *set, M720_TREENODE **it)
{
    M720_TREENODE *node = *it;
    if (*it == set->leftmost) {
        *it = M720_TreeNext(*it);
        set->leftmost = *it;
    }
    fn_1_1D01C(node, set->root);
    fn_1_15080(node);
    set->size--;
}

/* Unlinks z from the tree whose root is given and restores the red-black rules. */
void fn_1_1D01C(M720_TREENODE *z, M720_TREENODE *root)
{
    M720_TREENODE *y = z;
    M720_TREENODE *x;
    M720_TREENODE *xParent;
    M720_TREENODE *w;
    M720_TREENODE *zParent;
    u32 color;

    if (y->left == NULL) {
        x = y->right;
    }
    else if (y->right == NULL) {
        x = y->left;
    }
    else {
        y = M720_TreeMin(y->right);
        x = y->right;
    }
    zParent = M720_TREE_PARENT(z);
    if (y != z) {
        M720_SET_PARENT(z->left, y);
        y->left = z->left;
        if (y != z->right) {
            xParent = M720_TREE_PARENT(y);
            if (x) {
                M720_SET_PARENT(x, xParent);
            }
            xParent->left = x;
            y->right = z->right;
            M720_SET_PARENT(z->right, y);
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
            M720_SET_PARENT(x, xParent);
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
    if (M720_TREE_RED(z)) {
        return;
    }
    while (x != root && (x == NULL || !M720_TREE_RED(x))) {
        if (x == xParent->left) {
            w = xParent->right;
            if (M720_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_14B90(xParent, &root);
                w = xParent->right;
            }
            if ((w->left == NULL || !M720_TREE_RED(w->left)) && (w->right == NULL || !M720_TREE_RED(w->right))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M720_TREE_PARENT(xParent);
            }
            else {
                if (w->right == NULL || !M720_TREE_RED(w->right)) {
                    if (w->left) {
                        w->left->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_14AC8(w, &root);
                    w = xParent->right;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->right) {
                    w->right->parentColor &= ~1;
                }
                fn_1_14B90(xParent, &root);
                break;
            }
        }
        else {
            w = xParent->left;
            if (M720_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_14AC8(xParent, &root);
                w = xParent->left;
            }
            if ((w->right == NULL || !M720_TREE_RED(w->right)) && (w->left == NULL || !M720_TREE_RED(w->left))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M720_TREE_PARENT(xParent);
            }
            else {
                if (w->left == NULL || !M720_TREE_RED(w->left)) {
                    if (w->right) {
                        w->right->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_14B90(w, &root);
                    w = xParent->left;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->left) {
                    w->left->parentColor &= ~1;
                }
                fn_1_14AC8(xParent, &root);
                break;
            }
        }
    }
    if (x) {
        x->parentColor &= ~1;
    }
}

void *fn_1_1DDFC(void *pair, s32 ch, M720_SET *set)
{
    M720_CHPAIR *p = pair;
    p->ch = ch;
    fn_1_1C29C(&p->set, set);
    return p;
}

M720_SET *fn_1_1DE54(M720_SET *set, s16 del)
{
    if (set) {
        if (set && set->root) {
            fn_1_1BD00(set, set->root);
        }
        if (del > 0) {
            fn_1_15080(set);
        }
    }
    return set;
}

void *fn_1_1DED8(void *owner, s16 del)
{
    if (owner) {
        lbl_1_bss_1C = NULL;
        if (del > 0) {
            fn_1_15080(owner);
        }
    }
    return owner;
}

/* Frames to seconds. */
float fn_1_1DF34(float frames)
{
    return 0.016666666666666666 * frames;
}

void fn_1_1DF4C(void *alloc) { }
void fn_1_1DF50(void *alloc) { }
void fn_1_1DF54(void *alloc) { }
void fn_1_1DF58(void *alloc) { }
void fn_1_1DF5C(void *alloc) { }

void fn_1_1DF60(void *alloc, void *ptr)
{
    fn_1_15080(ptr);
}

void fn_1_1DF88(void *alloc) { }

void fn_1_1DF8C(void *alloc, void *ptr)
{
    fn_1_15080(ptr);
}

void fn_1_1DFB4(void *alloc, void *pair)
{
    fn_1_1A078(pair, -1);
}

void fn_1_1DFE0(void *alloc, M720_CHPAIR *dst, M720_CHPAIR *src)
{
    if (dst) {
        fn_1_1E034(dst, src);
    }
}

void *fn_1_1E034(M720_CHPAIR *dst, M720_CHPAIR *src)
{
    dst->ch = src->ch;
    fn_1_1E080(&dst->set, &src->set);
    return dst;
}

M720_SET *fn_1_1E080(M720_SET *dst, M720_SET *src)
{
    fn_1_1C29C(dst, src);
    return dst;
}

void fn_1_1E0BC(void *alloc, u32 *ptr, u32 *value)
{
    if (ptr) {
        *ptr = *value;
    }
}

void *fn_1_1E0F0(void *alloc, u32 num)
{
    void *ptr = fn_1_14F80(num * 16);
    if (ptr == NULL) {
        fprintf(M720_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    return ptr;
}

void *fn_1_1E154(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1E1E0(vec);
        if (vec->data) {
            fn_1_15080(vec->data);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

void fn_1_1E1E0(M720_VECTOR *vec)
{
    vec->size = 0;
}

/* vector::assign(first, last) into an empty vector */
void fn_1_1E23C(M720_VECTOR *vec, M720_EVENT *first, M720_EVENT *last, u8 *alloc)
{
    u32 num = last - first;
    if (num) {
        M720_EVENT *data;
        u32 i;
        if (num > 0x0FFFFFFF) {
            fprintf(M720_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_14F80(num * sizeof(M720_EVENT));
        if (data == NULL) {
            fprintf(M720_STDERR, "Memory allocation failure");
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

void fn_1_1E3BC(M720_VECTOR *vec, M720_EVENT *pos, s32 num, M720_EVENT *value)
{
    M720_VectorInsert(vec, pos, num, value, sizeof(M720_EVENT), 0x0FFFFFFF);
}

/* priority_queue::pop */
void fn_1_1EAC0(M720_EVQUEUE *queue)
{
    u8 comp = queue->comp;
    M720_EVENT *data = queue->events.data;
    fn_1_1EDE4(data, data + queue->events.size, &comp);
    queue->events.size--;
}

/* priority_queue::push */
void fn_1_1EB44(M720_EVQUEUE *queue, M720_EVENT *event)
{
    u8 comp;
    M720_EVENT *data;
    fn_1_1E3BC(&queue->events, (M720_EVENT *)queue->events.data + queue->events.size, 1, event);
    comp = queue->comp;
    data = queue->events.data;
    fn_1_1ECBC(data, data + queue->events.size, &comp);
}

M720_EVQUEUE *fn_1_1EBD8(M720_EVQUEUE *queue, u8 *comp, M720_VECTOR *src)
{
    u8 alloc;
    u8 heapComp;
    M720_EVENT *data;
    queue->events.cap = 0;
    queue->events.size = 0;
    queue->events.data = NULL;
    data = src->data;
    fn_1_1E23C(&queue->events, data, data + src->size, &alloc);
    queue->comp = *comp;
    heapComp = queue->comp;
    data = queue->events.data;
    fn_1_1EF08(data, data + queue->events.size, &heapComp);
    return queue;
}

/* push_heap: the earliest time on top. */
void fn_1_1ECBC(M720_EVENT *first, M720_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 hole;
    s32 parent;
    M720_EVENT value;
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
void fn_1_1EDE4(M720_EVENT *first, M720_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    M720_EVENT value;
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
        fn_1_1F090(first, num, 0, &value, comp);
    }
}

/* make_heap */
void fn_1_1EF08(M720_EVENT *first, M720_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 parent;
    if (num < 2) {
        return;
    }
    for (parent = (num - 2) / 2;; parent--) {
        s32 child = 2 * parent + 2;
        M720_EVENT value;
        if (child == num || first[child].time > first[child - 1].time) {
            child--;
        }
        if (first[parent].time > first[child].time) {
            value = first[parent];
            first[parent] = first[child];
            fn_1_1F090(first, num, child, &value, comp);
        }
        if (parent == 0) {
            break;
        }
    }
}

/* Sifts value down from hole. */
void fn_1_1F090(M720_EVENT *first, s32 len, s32 hole, M720_EVENT *value, u8 *comp)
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

M720_GOBJMAN *lbl_1_bss_18;

void *lbl_1_data_1630[4] = { NULL, NULL, fn_1_1FF6C, NULL };

void *fn_1_1F17C(void *a, void *b)
{
    return b;
}

void fn_1_1F184(char *msg)
{
    fprintf(M720_STDERR, msg);
    fn_800F6464();
}

/* ---- Event dispatcher: a receiver that passes each event on to the handlers registered for
 * its first parameter (a std::multimap<s32, handler *>). Not in m702. ---- */

void *lbl_1_data_15E8[4] = { NULL, NULL, fn_1_1F254, fn_1_1F3FC };

M720_EVDISPATCH *fn_1_1F1C0(M720_EVDISPATCH *disp, s32 ch)
{
    M720_TREE *tree;
    u8 comp;
    u8 alloc;

    fn_1_1A95C(&disp->base);
    disp->base.vtbl = lbl_1_data_15E8;
    tree = fn_1_14F80(sizeof(M720_TREE));
    if (tree != NULL) {
        tree = fn_1_1FCE0(tree, &comp, &alloc);
    }
    disp->handlers = tree;
    fn_1_1AA64(&disp->base, ch);
    return disp;
}

static inline void M720_HandlersKill(M720_TREE *tree)
{
    if (tree != NULL) {
        if (tree != NULL && tree != NULL && tree->root != NULL) {
            fn_1_1F7A0(tree, tree->root);
        }
        fn_1_15080(tree);
    }
}

M720_EVDISPATCH *fn_1_1F254(M720_EVDISPATCH *disp, s16 del)
{
    M720_TREE *tree;
    M720_TREENODE *it;
    M720_TREENODE *end;
    M720_EVHANDLER *handler;

    if (disp != NULL) {
        disp->base.vtbl = lbl_1_data_15E8;
        tree = disp->handlers;
        it = tree->leftmost;
        end = M720_TREE_END(tree);
        while (it != end) {
            handler = it->value;
            if (handler != NULL) {
                handler = ((M720_EVHANDLER *(*)(M720_EVHANDLER *, s16))handler->vtbl[2])(handler, 1);
            }
            fn_1_1B2D4(&it);
        }
        if (&disp->handlers != NULL) {
            M720_HandlersKill(disp->handlers);
        }
        fn_1_1A978(&disp->base, 0);
        if (del > 0) {
            fn_1_15080(disp);
        }
    }
    return disp;
}

/* Registers handler for events whose first parameter is key. */
void fn_1_1F394(M720_EVDISPATCH *disp, M720_EVHANDLER *handler, s32 key)
{
    M720_TREEPAIR pair;
    M720_TREENODE *result;

    pair.key = key;
    pair.value = handler;
    fn_1_1FC0C(&result, disp->handlers, &pair);
}

void fn_1_1F3FC(M720_EVDISPATCH *disp, M720_EVMSG *msg)
{
    M720_TREE *tree = disp->handlers;
    M720_TREENODE *it;
    M720_TREENODE *last;
    M720_EVHANDLER *handler;

    fn_1_1F670(&it, tree, &msg->p1);
    fn_1_1F708(&last, tree, &msg->p1);
    while (it != last) {
        handler = it->value;
        ((void (*)(M720_EVHANDLER *, M720_EVMSG *))handler->vtbl[3])(handler, msg);
        fn_1_1B2D4(&it);
    }
}

M720_TREE **fn_1_1F4A4(M720_TREE **owner, s16 del)
{
    if (owner != NULL) {
        M720_HandlersKill(*owner);
        if (del > 0) {
            fn_1_15080(owner);
        }
    }
    return owner;
}

M720_TREE *fn_1_1F544(M720_TREE *tree, s16 del)
{
    if (tree != NULL) {
        if (tree != NULL && tree->root != NULL) {
            fn_1_1F7A0(tree, tree->root);
        }
        if (del > 0) {
            fn_1_15080(tree);
        }
    }
    return tree;
}

void fn_1_1F5C8(void *alloc, M720_TREENODE *node)
{
    fn_1_15080(node);
}

void fn_1_1F5F0(void *alloc, M720_TREEPAIR *pair) { }

M720_TREE *fn_1_1F5F4(M720_TREE *tree, s16 del)
{
    if (tree != NULL) {
        if (tree->root != NULL) {
            fn_1_1F7A0(tree, tree->root);
        }
        if (del > 0) {
            fn_1_15080(tree);
        }
    }
    return tree;
}

/* lower_bound */
M720_TREENODE **fn_1_1F670(M720_TREENODE **result, M720_TREE *tree, s32 *key)
{
    M720_TREENODE *node = tree->root;
    M720_TREENODE *lower = M720_TREE_END(tree);

    while (node != NULL) {
        if (!((s32)node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    *result = lower;
    return result;
}

/* upper_bound */
M720_TREENODE **fn_1_1F708(M720_TREENODE **result, M720_TREE *tree, s32 *key)
{
    M720_TREENODE *node = tree->root;
    M720_TREENODE *upper = M720_TREE_END(tree);

    while (node != NULL) {
        if (*key < (s32)node->key) {
            upper = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    *result = upper;
    return result;
}

/* Deletes node and everything below it. */
void fn_1_1F7A0(M720_TREE *tree, M720_TREENODE *node)
{
    if (node->left != NULL) {
        fn_1_1F7A0(tree, node->left);
    }
    if (node->right != NULL) {
        fn_1_1F7A0(tree, node->right);
    }
    fn_1_1F5F0(fn_1_1FC08(tree), (M720_TREEPAIR *)&node->key);
    fn_1_1F5C8(fn_1_1FC00(tree), node);
}

void *fn_1_1FC00(M720_TREE *tree)
{
    return &tree->root;
}

void *fn_1_1FC08(M720_TREE *tree)
{
    return tree;
}

/* insert (equal keys allowed) */
M720_TREENODE **fn_1_1FC0C(M720_TREENODE **result, M720_TREE *tree, M720_TREEPAIR *pair)
{
    M720_TREENODE *parent = M720_TREE_END(tree);
    M720_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;

    while (node != NULL) {
        parent = node;
        if ((s32)pair->key < (s32)node->key) {
            node = node->left;
            left = TRUE;
        }
        else {
            node = node->right;
            left = FALSE;
            leftmost = FALSE;
        }
    }
    *result = fn_1_1FD20(tree, parent, left, leftmost, pair);
    return result;
}

M720_TREE *fn_1_1FCE0(M720_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M720_TREE_END(tree);
    return tree;
}

M720_TREENODE *fn_1_1FD20(M720_TREE *tree, M720_TREENODE *parent, u8 left, u8 leftmost, M720_TREEPAIR *pair)
{
    M720_TREENODE *node;

    if (tree->size > (u32)-2) {
        fprintf(M720_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_14F80(sizeof(M720_TREENODE));
    if (node == NULL) {
        fprintf(M720_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M720_TreeLink(&tree->size, &tree->root, &tree->leftmost, parent, left, leftmost, node);
    return node;
}

void fn_1_1FE88(void *alloc) { }

void fn_1_1FE8C(void *alloc) { }

/* CEventListener: a list node in the game object manager under its event id. */
M720_LISTENER *fn_1_1FE90(M720_LISTENER *obj, s32 eventId)
{
    fn_1_22530(&obj->node);
    obj->vtbl = lbl_1_data_1630;
    obj->eventId = eventId;
    fn_1_20314(lbl_1_bss_18, obj);
    return obj;
}

M720_LISTENER *fn_1_1FF14(M720_LISTENER *obj, s16 del)
{
    if (obj) {
        fn_1_2253C(&obj->node, 0);
        if (del > 0) {
            fn_1_15080(obj);
        }
    }
    return obj;
}

M720_LISTENER *fn_1_1FF6C(M720_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_1630;
        if (obj) {
            fn_1_2253C(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_15080(obj);
        }
    }
    return obj;
}

M720_GOBJMAN *fn_1_1FFD8(M720_GOBJMAN *man)
{
    u8 comp[6];
    lbl_1_bss_18 = man;
    fn_1_217CC(&man->lists, &comp[4], &comp[5]);
    fn_1_21DCC(&man->pre, &comp[2], &comp[3]);
    fn_1_21DCC(&man->post, &comp[0], &comp[1]);
    return man;
}

M720_TREE *fn_1_20064(M720_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_2180C(map, map->root);
        }
        if (del > 0) {
            fn_1_15080(map);
        }
    }
    return map;
}

/* Deletes every object still registered, then the lists and the hooks. */
M720_GOBJMAN *fn_1_200E8(M720_GOBJMAN *man, s16 del)
{
    if (man) {
        M720_TREENODE *it = man->lists.leftmost;
        M720_TREENODE *end = M720_TREE_END(&man->lists);
        while (it != end) {
            M720_LINKNODE *head = it->value;
            M720_LINKNODE *head2;
            while (!(head->next == head && head->next == head->prev)) {
                M720_LISTENER *obj = (M720_LISTENER *)head->prev;
                if (obj) {
                    ((void *(*)(M720_LISTENER *, s16))obj->vtbl[2])(obj, 1);
                }
            }
            head2 = it->value;
            if (head2) {
                fn_1_2253C(head2, 0);
                fn_1_15080(head2);
            }
            fn_1_1B2D4(&it);
        }
        if (&man->post && &man->post && man->post.root) {
            fn_1_2180C(&man->post, man->post.root);
        }
        if (&man->pre && &man->pre && man->pre.root) {
            fn_1_2180C(&man->pre, man->pre.root);
        }
        if (man && man && man->lists.root) {
            fn_1_2120C(&man->lists, man->lists.root);
        }
        if (man) {
            lbl_1_bss_18 = NULL;
        }
        if (del > 0) {
            fn_1_15080(man);
        }
    }
    return man;
}

/* Adds obj to the list of its event id, making the list the first time. */
void fn_1_20314(M720_GOBJMAN *man, M720_LISTENER *obj)
{
    M720_TREENODE *it;
    s32 id = obj->eventId;
    fn_1_20D88(&it, &man->lists, &id);
    if (it == M720_TREE_END(&man->lists)) {
        M720_LINKNODE *head = fn_1_14F80(sizeof(M720_LINKNODE));
        M720_TREEPAIR pair;
        M720_INSRESULT result;
        if (head) {
            fn_1_22530(head);
        }
        pair.key = obj->eventId;
        pair.value = head;
        fn_1_21678(&result, &man->lists, &pair);
        it = result.node;
    }
    fn_1_225F4(&obj->node, it->value);
}

void fn_1_203FC(M720_LINKNODE *node)
{
    M720_LISTENER *obj = (M720_LISTENER *)node;
    ((void (*)(M720_LISTENER *))obj->vtbl[3])(obj);
}

/* Runs one event id: its pre hook, every object's update, its post hook. */
void fn_1_20430(M720_GOBJMAN *man, M720_TREEPAIR *pair)
{
    s32 id = pair->key;
    M720_TREENODE *it;
    if (fn_1_209E8(id)) {
        fn_1_21100(&it, &man->pre, &id);
        if (it != M720_TREE_END(&man->pre)) {
            ((void (*)(void))fn_1_20E94(&man->pre, &id)->value)();
        }
        fn_1_22274(pair->value, fn_1_203FC);
        fn_1_21100(&it, &man->post, &id);
        if (it != M720_TREE_END(&man->post)) {
            ((void (*)(void))fn_1_20E94(&man->post, &id)->value)();
        }
    }
}

/* Runs every event id in order. */
void fn_1_2059C(void)
{
    M720_GOBJMAN *man = lbl_1_bss_18;
    M720_TREENODE *it = man->lists.leftmost;
    M720_TREENODE *end = M720_TREE_END(&man->lists);
    while (it != end) {
        fn_1_20430(man, (M720_TREEPAIR *)&it->key);
        fn_1_1B2D4(&it);
    }
}

static inline void M720_HookSet(M720_TREE *map, s32 id, void (*func)(void))
{
    if (func == NULL) {
        fn_1_20FBC(map, &id);
    }
    else {
        M720_TREENODE *it;
        fn_1_21100(&it, map, &id);
        if (it == M720_TREE_END(map)) {
            M720_TREEPAIR pair;
            M720_INSRESULT result;
            pair.key = id;
            pair.value = func;
            fn_1_21C78(&result, map, &pair);
        }
        else {
            fn_1_20E94(map, &id)->value = func;
        }
    }
}

void fn_1_2074C(s32 id, void (*func)(void))
{
    M720_HookSet(&lbl_1_bss_18->pre, id, func);
}

void fn_1_20854(s32 id, void (*func)(void))
{
    M720_HookSet(&lbl_1_bss_18->post, id, func);
}

static inline M720_LINKNODE *M720_ListGet(s32 id)
{
    M720_GOBJMAN *man = lbl_1_bss_18;
    M720_TREENODE *it;
    fn_1_20D88(&it, &man->lists, &id);
    if (it == M720_TREE_END(&man->lists)) {
        return NULL;
    }
    return it->value;
}

M720_LINKNODE *fn_1_2095C(s32 id)
{
    return M720_ListGet(id);
}

/* Number of objects with the event id. */
s32 fn_1_209E8(s32 id)
{
    M720_LINKNODE *head = M720_ListGet(id);
    M720_LINKNODE *node;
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
void fn_1_20ADC(s32 id, M720_VECTOR *out)
{
    M720_LINKNODE *head;
    M720_LINKNODE *node;
    out->size = 0;
    head = M720_ListGet(id);
    if (head) {
        for (node = head->next; node != head; node = node->next) {
            fn_1_64F8(out, (u32 *)out->data + out->size, 1, (u32 *)&node);
        }
    }
}

M720_TREE *fn_1_20C0C(M720_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_2180C(map, map->root);
        }
        if (del > 0) {
            fn_1_15080(map);
        }
    }
    return map;
}

M720_TREE *fn_1_20C88(M720_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_2120C(map, map->root);
        }
        if (del > 0) {
            fn_1_15080(map);
        }
    }
    return map;
}

M720_TREE *fn_1_20D0C(M720_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_2120C(map, map->root);
        }
        if (del > 0) {
            fn_1_15080(map);
        }
    }
    return map;
}

/* map<s32, ...>::find */
static inline void M720_MapFindS32(M720_TREENODE **result, M720_TREE *map, s32 *key)
{
    M720_TREENODE *node = map->root;
    M720_TREENODE *lower = M720_TREE_END(map);
    while (node) {
        if (!((s32)node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M720_TREE_END(map) || *key < (s32)lower->key) {
        *result = M720_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* map<s32, ...>::insert: the parent for a new key, or the node holding it. */
static inline M720_TREENODE *M720_MapInsertPosS32(M720_TREE *map, s32 key, M720_TREENODE **parentp, u8 *leftp, u8 *leftmostp)
{
    M720_TREENODE *found = NULL;
    M720_TREENODE *parent = M720_TREE_END(map);
    M720_TREENODE *node = map->root;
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

void fn_1_20D88(M720_TREENODE **result, M720_TREE *map, s32 *key)
{
    M720_MapFindS32(result, map, key);
}

/* operator[] */
M720_TREEPAIR *fn_1_20E94(M720_TREE *map, s32 *key)
{
    M720_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M720_TREENODE *found = M720_MapInsertPosS32(map, *key, &parent, &left, &leftmost);
    if (found == NULL) {
        M720_TREEPAIR pair;
        pair.key = *key;
        pair.value = NULL;
        return (M720_TREEPAIR *)&fn_1_21F74(map, parent, left, leftmost, &pair)->key;
    }
    return (M720_TREEPAIR *)&found->key;
}

/* erase(key) */
u8 fn_1_20FBC(M720_TREE *map, s32 *key)
{
    M720_TREENODE *it;
    M720_MapFindS32(&it, map, key);
    if (it == M720_TREE_END(map)) {
        return 0;
    }
    fn_1_220DC(map, &it);
    return 1;
}

void fn_1_21100(M720_TREENODE **result, M720_TREE *map, s32 *key)
{
    M720_MapFindS32(result, map, key);
}

void fn_1_2120C(M720_TREE *map, M720_TREENODE *node)
{
    if (node->left) {
        fn_1_2120C(map, node->left);
    }
    if (node->right) {
        fn_1_2120C(map, node->right);
    }
    fn_1_15080(node);
}

void *fn_1_2166C(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_21674(void *tree)
{
    return tree;
}

void fn_1_21678(M720_INSRESULT *result, M720_TREE *map, M720_TREEPAIR *pair)
{
    M720_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M720_TREENODE *found = M720_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_21E0C(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_217CC(M720_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M720_TREE_END(map);
}

void fn_1_2180C(M720_TREE *map, M720_TREENODE *node)
{
    if (node->left) {
        fn_1_2180C(map, node->left);
    }
    if (node->right) {
        fn_1_2180C(map, node->right);
    }
    fn_1_15080(node);
}

void *fn_1_21C6C(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_21C74(void *tree)
{
    return tree;
}

void fn_1_21C78(M720_INSRESULT *result, M720_TREE *map, M720_TREEPAIR *pair)
{
    M720_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M720_TREENODE *found = M720_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_21F74(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_21DCC(M720_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M720_TREE_END(map);
}

static inline M720_TREENODE *M720_MapNodeNew(M720_TREE *map, M720_TREENODE *parent, u8 left, u8 leftmost, M720_TREEPAIR *pair)
{
    M720_TREENODE *node;
    if (map->size > (u32)-2) {
        fprintf(M720_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_14F80(sizeof(M720_TREENODE));
    if (node == NULL) {
        fprintf(M720_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M720_TreeLink(&map->size, &map->root, &map->leftmost, parent, left, leftmost, node);
    return node;
}

M720_TREENODE *fn_1_21E0C(M720_TREE *map, M720_TREENODE *parent, u8 left, u8 leftmost, M720_TREEPAIR *pair)
{
    return M720_MapNodeNew(map, parent, left, leftmost, pair);
}

M720_TREENODE *fn_1_21F74(M720_TREE *map, M720_TREENODE *parent, u8 left, u8 leftmost, M720_TREEPAIR *pair)
{
    return M720_MapNodeNew(map, parent, left, leftmost, pair);
}

/* erase(iterator) */
void fn_1_220DC(M720_TREE *map, M720_TREENODE **it)
{
    M720_TREENODE *node = *it;
    if (*it == map->leftmost) {
        *it = M720_TreeNext(*it);
        map->leftmost = *it;
    }
    fn_1_1D01C(node, map->root);
    fn_1_15080(node);
    map->size--;
}

void *fn_1_22218(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_18 = NULL;
        if (del > 0) {
            fn_1_15080(obj);
        }
    }
    return obj;
}

/* Calls func on every node; each node is moved back to the list first, so func may unlink it. */
void fn_1_22274(M720_LINKNODE *list, void (*func)(M720_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M720_LINKNODE tmp;
        fn_1_22530(&tmp);
        fn_1_22624(list, &tmp);
        while (!(tmp.next == &tmp && tmp.next == tmp.prev)) {
            M720_LINKNODE *node = tmp.next;
            fn_1_225A0(node);
            fn_1_225F4(node, list);
            func(node);
        }
        fn_1_2253C(&tmp, 0);
    }
}

M720_LINKNODE *fn_1_22364(M720_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_2253C(node, 0);
        if (del > 0) {
            fn_1_15080(node);
        }
    }
    return node;
}

void fn_1_223BC(void *alloc) { }
void fn_1_223C0(void *alloc) { }
void fn_1_223C4(void *alloc) { }
void fn_1_223C8(void *alloc) { }

void fn_1_223CC(void *alloc, void *ptr)
{
    fn_1_15080(ptr);
}

void fn_1_223F4(void *alloc) { }

void fn_1_223F8(void *alloc, void *ptr)
{
    fn_1_15080(ptr);
}

void fn_1_22420(void *alloc) { }

M720_HOOKOBJ *fn_1_22478(M720_HOOKOBJ *obj, s16 del);
void *lbl_1_data_16A8[4] = { NULL, NULL, fn_1_22478, NULL };

/* from m777DLL/lib:fn_1_1AAE0 */
M720_HOOKOBJ *fn_1_22424(M720_HOOKOBJ *obj)
{
    fn_1_23C44(&obj->model, fn_1_224EC);
    obj->vtbl = lbl_1_data_16A8;
    fn_1_2454C(&obj->model, obj);
    return obj;
}

/* from m777DLL/lib:fn_1_1AB34 */
M720_HOOKOBJ *fn_1_22478(M720_HOOKOBJ *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_16A8;
        if (obj && obj) {
            fn_1_23FC4(&obj->model, -1);
        }
        if (del > 0) {
            fn_1_15080(obj);
        }
    }
    return obj;
}

/* from m777DLL/lib:fn_1_1ABA8 */
void fn_1_224EC(HU3D_MODEL *model, Mtx *mtx)
{
    M720_HOOKOBJ *obj = model->hookData;
    ((void (*)(M720_HOOKOBJ *, Mtx *))obj->vtbl[3])(obj, mtx);
}

void fn_1_22530(M720_LINKNODE *node)
{
    node->next = node;
    node->prev = node;
}

M720_LINKNODE *fn_1_2253C(M720_LINKNODE *node, s16 del)
{
    if (node) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        if (del > 0) {
            fn_1_15080(node);
        }
    }
    return node;
}

void fn_1_225A0(M720_LINKNODE *node)
{
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = node;
    node->prev = node;
}

/* Links node right after head. */
void fn_1_225C4(M720_LINKNODE *node, M720_LINKNODE *head)
{
    node->prev = head;
    node->next = head->next;
    head->next->prev = node;
    head->next = node;
}

/* Links node right before head (the end of the list). */
void fn_1_225F4(M720_LINKNODE *node, M720_LINKNODE *head)
{
    node->next = head;
    node->prev = head->prev;
    head->prev->next = node;
    head->prev = node;
}

/* Moves every node of src to the end of dst. */
void fn_1_22624(M720_LINKNODE *src, M720_LINKNODE *dst)
{
    if (!(src->next == src && src->next == src->prev)) {
        M720_LINKNODE *first = src->next;
        M720_LINKNODE *last = src->prev;
        src->next = src;
        src->prev = src;
        first->prev = dst->prev;
        last->next = dst;
        dst->prev->next = first;
        dst->prev = last;
    }
}

/* list::sort(comp) */
void fn_1_226AC(M720_LINKNODE *list, u8 (*comp)(M720_LINKNODE *, M720_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M720_LINKNODE *node;
        M720_LINKNODE *prev;
        list->prev->next = NULL;
        node = fn_1_22764(comp, list->next);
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
M720_LINKNODE *fn_1_22764(u8 (*comp)(M720_LINKNODE *, M720_LINKNODE *), M720_LINKNODE *list)
{
    M720_LINKNODE *second;
    if (list == NULL) {
        return NULL;
    }
    if (list->next == NULL) {
        return list;
    }
    second = fn_1_22E0C(&list);
    list = fn_1_22764(comp, list);
    second = fn_1_22764(comp, second);
    return fn_1_22E60(comp, list, second);
}

/* Splits the chain in half and returns the second half. */
M720_LINKNODE *fn_1_22E0C(M720_LINKNODE **list)
{
    M720_LINKNODE *fast = *list;
    M720_LINKNODE *second;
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

M720_LINKNODE *fn_1_22E60(u8 (*comp)(M720_LINKNODE *, M720_LINKNODE *), M720_LINKNODE *a, M720_LINKNODE *b)
{
    M720_LINKNODE head;
    M720_LINKNODE *tail = &head;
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

M720_MGCORE *lbl_1_bss_C;
u8 lbl_1_bss_9C;
u8 lbl_1_bss_9D;
s32 lbl_1_bss_94;

void *lbl_1_data_16B8[6] = { NULL, NULL, fn_1_22F90, NULL, fn_1_23A44, NULL };

#define M720_GW_MGNO (*(u16 *)((u8 *)&GwSystem + 0x40))

M720_MGCORE *fn_1_22F0C(M720_MGCORE *core)
{
    s32 i;
    lbl_1_bss_C = core;
    core->vtbl = lbl_1_data_16B8;
    core->timer = 0;
    core->retVal = 1;
    fn_1_29324();
    for (i = 0; i < 8; i++) {
        core->players[i] = -1;
    }
    return core;
}

/* On a minigame that is not a 1-player one, the players listed as winners get unk32 = 10. */
M720_MGCORE *fn_1_22F90(M720_MGCORE *core, s16 del)
{
    if (core) {
        core->vtbl = lbl_1_data_16B8;
        if (MgDataTbl[M720_GW_MGNO].type != 3) {
            M720_MGCORE *cur = lbl_1_bss_C;
            s32 i;
            for (i = 0; i < 8; i++) {
                s32 player = cur->players[i];
                if (player >= 0 && !_CheckFlag(0x10010)) {
                    GwPlayer[player].unk32 = 10;
                }
            }
        }
        if (core) {
            lbl_1_bss_C = NULL;
        }
        if (del > 0) {
            fn_1_15080(core);
        }
    }
    return core;
}

void fn_1_23098(M720_MGCORE *core, s32 objMax, s32 prio)
{
    OMOBJMAN *objman = omInitObjMan(objMax, prio);
    omGameSysInit(objman);
    ((void (*)(M720_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_23198);
}

void fn_1_2311C(M720_MGCORE *core)
{
    OMOBJMAN *objman = MgActorObjectSetup();
    ((void (*)(M720_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_23198);
}

/* Leave the music playing on exit. */
void fn_1_23184(void)
{
    lbl_1_bss_9D = 1;
}

void fn_1_23198(OMOBJ *obj)
{
    if (omSysExitReq && !WipeCheckEnd()) {
        fn_1_23854();
        if (!lbl_1_bss_9D) {
            HuAudFadeOut(1000);
        }
        obj->objFunc = fn_1_232A8;
    }
    else {
        fn_1_2323C(lbl_1_bss_C);
    }
}

static inline u8 M720_CoreUpdate(M720_MGCORE *core)
{
    u8 done;
    ((void (*)(M720_MGCORE *))core->vtbl[4])(core);
    done = FALSE;
    if (core->timer > 0 && --core->timer == 0) {
        done = TRUE;
    }
    return done;
}

u8 fn_1_2323C(M720_MGCORE *core)
{
    return M720_CoreUpdate(core);
}

void fn_1_232A8(OMOBJ *obj)
{
    M720_MGCORE *core = lbl_1_bss_C;
    if (WipeCheckEnd()) {
        M720_CoreUpdate(core);
    }
    else {
        s32 ret;
        ((void (*)(M720_MGCORE *))core->vtbl[5])(core);
        if (core) {
            ((void *(*)(M720_MGCORE *, s16))core->vtbl[2])(core, 1);
        }
        CharModelKill(-1);
        if (!lbl_1_bss_9C) {
            ret = 1;
        }
        else {
            ret = core->retVal;
        }
        omOvlReturnEx(ret, 1);
    }
}

/* Adds a winner. */
void fn_1_233A4(s32 player)
{
    s32 *players = lbl_1_bss_C->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (players[i] < 0) {
            players[i] = player;
            break;
        }
    }
}

BOOL fn_1_23418(s32 player)
{
    s32 *players = lbl_1_bss_C->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (player == players[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_2348C(void)
{
    M720_MGCORE *core = lbl_1_bss_C;
    core->gmesId = GMesCreate(2, 0);
}

void fn_1_234EC(void)
{
    M720_MGCORE *core = lbl_1_bss_C;
    core->gmesId = GMesCreate(2, 1);
}

u8 fn_1_2354C(void)
{
    M720_MGCORE *core = lbl_1_bss_C;
    u8 done = FALSE;
    if (!GMesStatGet(-1) && core->timer == 0) {
        done = TRUE;
    }
    return done;
}

/* Shows the winners, sorted by team then by player. */
void fn_1_235C8(void)
{
    M720_MGCORE *core = lbl_1_bss_C;
    s32 *players;
    s32 num;
    s32 i;
    s32 j;
    s32 charNo[8];
    core->timer = lbl_1_bss_94;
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

void fn_1_237A8(s32 mes)
{
    if (!_CheckFlag(0x10010)) {
        M720_MGCORE *core = lbl_1_bss_C;
        core->gmesId = GMesCreate(14, mes);
        HuAudJinglePlay(0x67);
    }
}

void fn_1_23828(void)
{
    WipeCreate(1, 5, 60);
}

void fn_1_23854(void)
{
    WipeCreate(2, 0, 60);
}

void fn_1_23880(void)
{
    lbl_1_bss_9C = 1;
    omSysExitReq = 1;
}

void fn_1_238A4(void) { }

/* Fades out to black and waits on the thread. */
void fn_1_238A8(M720_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0, 60);
    while (WipeCheckEnd()) {
        fn_1_294F8(thread, 0);
    }
}

void fn_1_23908(M720_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(1, 5, 60);
    while (WipeCheckEnd()) {
        fn_1_294F8(thread, 0);
    }
}

void *fn_1_23968(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_C = NULL;
        if (del > 0) {
            fn_1_15080(obj);
        }
    }
    return obj;
}

s32 lbl_1_bss_90;
s32 lbl_1_bss_98;

void fn_1_239C4(void)
{
    lbl_1_bss_90 = fn_1_26D4(2);
    lbl_1_bss_94 = fn_1_26C0(3.5);
    lbl_1_bss_98 = fn_1_26C0(3.5);
}

void fn_1_23A44(M720_MGCORE *core) { }

u8 lbl_1_bss_A0;
u8 lbl_1_bss_A1;

/* Applies the global model attributes (no shadow, no fog) to a new model. */
static inline void M720_ModelAttrInit(M720_MODEL *model)
{
    if (lbl_1_bss_A0) {
        fn_1_2400C(model, 0x4000);
    }
    if (lbl_1_bss_A1) {
        fn_1_2400C(model, 0x40000040);
        fn_1_2400C(model, 0x40000001);
    }
}

void fn_1_23A48(M720_MODEL *model)
{
    M720_ModelAttrInit(model);
}

M720_MODEL *fn_1_23AC4(M720_MODEL *model, void *data)
{
    model->id = Hu3DModelCreate(data);
    M720_ModelAttrInit(model);
    return model;
}

M720_MODEL *fn_1_23B60(M720_MODEL *model, u32 dataNum)
{
    model->id = -1;
    fn_1_23BA4(model, dataNum);
    return model;
}

void fn_1_23BA4(M720_MODEL *model, u32 dataNum)
{
    fn_1_23FC4(model, Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, 2)));
    M720_ModelAttrInit(model);
}

M720_MODEL *fn_1_23C44(M720_MODEL *model, HU3D_MODEL_HOOK func)
{
    model->id = Hu3DHookFuncCreate(func);
    M720_ModelAttrInit(model);
    return model;
}

/* Character model flag by model type. */
s32 fn_1_23CE0(s32 type)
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

M720_MODEL *fn_1_23D4C(M720_MODEL *model, s32 charNo, s32 type)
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
    M720_ModelAttrInit(model);
    return model;
}

M720_MODEL *fn_1_23E60(M720_MODEL *model, M720_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M720_ModelAttrInit(model);
    return model;
}

M720_MODEL *fn_1_23F10(M720_MODEL *model, M720_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M720_ModelAttrInit(model);
    return model;
}

void fn_1_23FC4(M720_MODEL *model, s16 id)
{
    if (model->id >= 0) {
        Hu3DModelKill(model->id);
    }
    model->id = id;
}

void fn_1_2400C(M720_MODEL *model, u32 attr)
{
    Hu3DModelAttrSet(model->id, attr);
}

void fn_1_24044(M720_MODEL *model, u32 attr)
{
    Hu3DModelAttrReset(model->id, attr);
}

u32 fn_1_2407C(M720_MODEL *model)
{
    return Hu3DModelAttrGet(model->id);
}

void fn_1_240B0(M720_MODEL *model, M720_XFORMOBJ *obj)
{
    s16 id = model->id;
    Hu3DModelPosSet(id, obj->pos.x, obj->pos.y, obj->pos.z);
    Hu3DModelRotSet(id, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(id, obj->scale.x, obj->scale.y, obj->scale.z);
}

void fn_1_2412C(M720_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosSet(model->id, pos->x, pos->y, pos->z);
}

void fn_1_24174(M720_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosGet(model->id, pos);
}

void fn_1_241BC(M720_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotSet(model->id, rot->x, rot->y, rot->z);
}

void fn_1_24204(M720_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotGet(model->id, rot);
}

void fn_1_2424C(M720_MODEL *model, float rotY)
{
    Hu3DModelRotSet(model->id, 0.0f, rotY, 0.0f);
}

float fn_1_2429C(M720_MODEL *model)
{
    HuVecF rot;
    Hu3DModelRotGet(model->id, &rot);
    return rot.y;
}

void fn_1_242D8(M720_MODEL *model, HuVecF *scale)
{
    Hu3DModelScaleSet(model->id, scale->x, scale->y, scale->z);
}

void fn_1_24320(M720_MODEL *model, float scale)
{
    Hu3DModelScaleSet(model->id, scale, scale, scale);
}

void fn_1_24368(M720_MODEL *model, float tpLvl)
{
    Hu3DModelTPLvlSet(model->id, tpLvl);
}

void fn_1_243A0(M720_MODEL *model, s16 layer)
{
    Hu3DModelLayerSet(model->id, layer);
}

void fn_1_243D8(M720_MODEL *model, u16 camBit)
{
    Hu3DModelCameraSet(model->id, camBit);
}

u8 fn_1_24410(M720_MODEL *model, u16 camBit)
{
    return Hu3DModelCameraInfoSet(model->id, camBit) != 0;
}

s16 fn_1_2445C(M720_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color)
{
    s16 lightId = Hu3DModelLightIdGet(model->id, objName);
    return Hu3DGLightParamGet(lightId, pos, dir, color);
}

void fn_1_244C4(M720_MODEL *model, u8 dynamic)
{
    Hu3DModelLightInfoSet(model->id, !dynamic);
}

void fn_1_24508(M720_MODEL *model, HuVecF *amb)
{
    HU3D_MODEL *data = &Hu3DData[model->id];
    data->ambR = amb->x;
    data->ambG = amb->y;
    data->ambB = amb->z;
}

void fn_1_2454C(M720_MODEL *model, void *hookData)
{
    Hu3DData[model->id].hookData = hookData;
}

MtxPtr fn_1_2456C(M720_MODEL *model)
{
    return Hu3DData[model->id].mtx;
}

void fn_1_2458C(M720_MODEL *model, Mtx mtx)
{
    MtxPtr src = Hu3DData[model->id].mtx;
    PSMTXCopy(mtx, src);
}

void fn_1_245F4(M720_MODEL *model, char *objName, Mtx mtx)
{
    Hu3DModelObjMtxGet(model->id, objName, mtx);
}

HSF_OBJECT *fn_1_24638(M720_MODEL *model, char *objName)
{
    return Hu3DModelObjPtrGet(model->id, objName);
}

static inline void M720_ModelObjNames(M720_MODEL *model, M720_VECTOR *out)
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
void fn_1_24684(M720_MODEL *model, M720_VECTOR *out)
{
    M720_ModelObjNames(model, out);
}

/* Lists the names of the model's objects but one. */
void fn_1_24730(M720_MODEL *model, M720_VECTOR *out, char *exclude)
{
    M720_VECTOR names;
    names.cap = 0;
    names.size = 0;
    names.data = NULL;
    fn_1_17A00(&names, 1, &exclude);
    fn_1_248E8(model, out, &names);
    if (names.data) {
        fn_1_15080(names.data);
    }
}

M720_VECTOR *fn_1_247C8(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_15080(vec->data);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

M720_VECTOR *fn_1_2485C(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_15080(vec->data);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

/* Lists the names of the model's objects that are not in exclude. */
void fn_1_248E8(M720_MODEL *model, M720_VECTOR *out, M720_VECTOR *exclude)
{
    u32 i;
    M720_ModelObjNames(model, out);
    if (out->size && exclude->size) {
        for (i = 0; i < exclude->size; i++) {
            char **it;
            for (it = out->data; it != (char **)out->data + out->size; it++) {
                if (strcmp(((char **)exclude->data)[i], *it) == 0) {
                    it = fn_1_25670(out, it) - 1;
                }
            }
        }
    }
}

void fn_1_24A64(M720_MODEL *model)
{
    Hu3DModelShadowSet(model->id);
}

#define M720_OBJ_SCALE(obj) ((HuVecF *)((u8 *)(obj) + 0x34))

void fn_1_24A94(M720_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData |= 0x400;
}

void fn_1_24AF8(M720_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x400;
}

void fn_1_24B5C(M720_MODEL *model)
{
    Hu3DModelShadowReset(model->id);
}

void fn_1_24B8C(M720_MODEL *model)
{
    Hu3DModelShadowMapSet(model->id);
}

void fn_1_24BBC(M720_MODEL *model, char *objName)
{
    Hu3DModelShadowMapObjSet(model->id, objName);
}

void fn_1_24BF4(M720_MODEL *model)
{
    Hu3DModelShadowMapReset(model->id);
}

void fn_1_24C24(M720_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x8;
}

void fn_1_24C88(M720_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags |= 0x400;
}

void fn_1_24CE8(M720_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags &= ~0x400;
}

/* Hides an object (flag 0x400 and scale 0). */
void fn_1_24D48(M720_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags |= 0x400;
    scale = M720_OBJ_SCALE(obj);
    scale->x = 0.0f;
    scale->y = 0.0f;
    scale->z = 0.0f;
}

void fn_1_24DDC(M720_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags &= ~0x400;
    scale = M720_OBJ_SCALE(obj);
    scale->x = 1.0f;
    scale->y = 1.0f;
    scale->z = 1.0f;
}

void fn_1_24E70(M720_MODEL *model, char *objName, HuVecF *pos)
{
    Hu3DModelObjPosGet(model->id, objName, pos);
}

void fn_1_24EC0(M720_MODEL *model, float time)
{
    Hu3DMotionTimeSet(model->id, time);
}

void fn_1_24EF8(M720_MODEL *model, float time)
{
    Hu3DMotionOverlayTimeSet(model->id, time);
}

void fn_1_24F30(M720_MODEL *model, float time)
{
    Hu3DMotionShapeTimeSet(model->id, time);
}

void fn_1_24F68(M720_MODEL *model, float start, float end)
{
    if (Hu3DMotionShiftIDGet(model->id) < 0) {
        Hu3DMotionStartEndSet(model->id, start, end);
    }
    else {
        Hu3DMotionShiftStartEndSet(model->id, start, end);
    }
}

float fn_1_24FE0(M720_MODEL *model)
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

float fn_1_25064(M720_MODEL *model)
{
    return Hu3DMotionOverlayTimeGet(model->id);
}

float fn_1_25098(M720_MODEL *model)
{
    return Hu3DMotionShapeTimeGet(model->id);
}

float fn_1_250CC(M720_MODEL *model)
{
    return Hu3DMotionMaxTimeGet(model->id);
}

float fn_1_25100(M720_MODEL *model)
{
    return Hu3DMotionOverlayMaxTimeGet(model->id);
}

float fn_1_25134(M720_MODEL *model)
{
    return Hu3DMotionShapeMaxTimeGet(model->id);
}

/* Motion speed, in frames per frame or (perSecond) frames per second. */
void fn_1_25168(M720_MODEL *model, float speed, u8 perSecond)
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

void fn_1_25270(M720_MODEL *model, float speed, u8 perSecond)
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

BOOL fn_1_25310(M720_MODEL *model)
{
    BOOL end = FALSE;
    if (Hu3DMotionShiftIDGet(model->id) < 0 && Hu3DMotionEndCheck(model->id)) {
        end = TRUE;
    }
    return end;
}

/* Shape motion end check (a looping shape motion never ends). */
u8 fn_1_25378(M720_MODEL *model)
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

u8 fn_1_254A0(M720_MODEL *model)
{
    return Hu3DMotionOverlayEndCheck(model->id) != 0;
}

void fn_1_254E4(M720_MODEL *model)
{
    Hu3DMotionCalc(model->id);
}

void fn_1_25514(M720_MODEL *model)
{
    Hu3DMotionOverlayReset(model->id);
}

void fn_1_25544(M720_MODEL *model, char *objName, u32 attr)
{
    Hu3DMotionNoMotSet(model->id, objName, attr);
}

void fn_1_25584(M720_MODEL *model, char *objName, s16 hookId)
{
    Hu3DModelHookSet(model->id, objName, hookId);
}

void fn_1_255C4(M720_MODEL *model)
{
    Hu3DModelHookReset(model->id);
}

/* Moves model id to an object's position on this model. */
void fn_1_255F4(M720_MODEL *model, char *objName, s16 id)
{
    HuVecF pos;
    Hu3DModelObjPosGet(model->id, objName, &pos);
    Hu3DModelPosSet(id, pos.x, pos.y, pos.z);
}

void fn_1_25648(void)
{
    lbl_1_bss_A0 = 1;
}

void fn_1_2565C(void)
{
    lbl_1_bss_A1 = 1;
}

/* vector<char *>::erase(pos) (in m732 this one is game code, fn_1_91E4) */
char **fn_1_25670(M720_VECTOR *vec, char **pos)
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
M720_MOTMODEL *fn_1_25700(M720_MOTMODEL *mm, u32 dataNum)
{
    fn_1_23B60(&mm->model, dataNum);
    mm->mots.cap = 0;
    mm->mots.size = 0;
    mm->mots.data = NULL;
    return mm;
}

/* from m777DLL lib fn_1_1E7C4 */
M720_VECTOR *fn_1_2576C(M720_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        if (vec != NULL) {
            fn_1_26614(vec, 0);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

/* from m777DLL lib fn_1_1E824 */
M720_VECTOR *fn_1_257CC(M720_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        fn_1_26614(vec, 0);
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

/* from m777DLL lib fn_1_1E87C */
M720_MOTMODEL *fn_1_25824(M720_MOTMODEL *mm, M720_MODEL *src)
{
    fn_1_23F10(&mm->model, src);
    mm->mots.cap = 0;
    mm->mots.size = 0;
    mm->mots.data = NULL;
    return mm;
}

/* from m777DLL lib fn_1_1E8E8 */
M720_MOTMODEL *fn_1_25890(M720_MOTMODEL *mm, s16 del)
{
    if (mm != NULL) {
        if (&mm->mots != NULL) {
            fn_1_26614(&mm->mots, 0);
        }
        if (mm != NULL) {
            fn_1_23FC4(&mm->model, -1);
        }
        if (del > 0) {
            fn_1_15080(mm);
        }
    }
    return mm;
}

/* from m777DLL lib fn_1_1E974 */
void fn_1_2591C(M720_MOTMODEL *mm, u32 dataNum)
{
    void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
    s16 motId = Hu3DJointMotion(mm->model.id, data);
    M720_MOTENT ent;
    ent.dataNum = dataNum;
    ent.motId = motId;
    fn_1_25FDC(&mm->mots, (M720_MOTENT *)mm->mots.data + mm->mots.size, 1, &ent);
}

/* from m777DLL lib fn_1_1EA10 */
void fn_1_259B8(M720_MOTMODEL *mm, u32 *list, s32 num)
{
    u32 *end = list + num;
    u32 *p;
    for (p = list; p != end; p++) {
        u32 dataNum = *p;
        void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
        s16 motId = Hu3DJointMotion(mm->model.id, data);
        M720_MOTENT ent;
        ent.dataNum = dataNum;
        ent.motId = motId;
        fn_1_25FDC(&mm->mots, (M720_MOTENT *)mm->mots.data + mm->mots.size, 1, &ent);
    }
}

/* from m777DLL lib fn_1_1EAD4 */
void fn_1_25A7C(M720_MOTMODEL *mm, u32 dataNum, u32 attr)
{
    s16 cur = Hu3DMotionEndCheck(mm->model.id) ? -1 : Hu3DMotionIDGet(mm->model.id);
    s16 motId = fn_1_25E60(mm, dataNum);
    if (motId != cur) {
        u32 set;
        u32 reset;
        Hu3DMotionSet(mm->model.id, motId);
        Hu3DMotionSpeedSet(mm->model.id, 1.0f);
        set = attr & (HU3D_MOTATTR | 7);
        reset = (~attr & (HU3D_MOTATTR | 7)) | HU3D_MOTATTR;
        fn_1_24044(&mm->model, reset);
        fn_1_2400C(&mm->model, set);
    }
}

/* from m777DLL lib fn_1_1EBC8 */
void fn_1_25B70(M720_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr)
{
    s16 cur = Hu3DMotionEndCheck(mm->model.id) ? -1 : Hu3DMotionIDGet(mm->model.id);
    s16 shift = Hu3DMotionShiftIDGet(mm->model.id);
    s16 target = shift > 0 ? shift : cur;
    s16 motId = fn_1_25E60(mm, dataNum);
    if (motId != target) {
        fn_1_2400C(&mm->model, HU3D_MOTATTR | 2);
        Hu3DMotionShiftSet(mm->model.id, motId, end, start, attr);
        Hu3DMotionShiftSpeedSet(mm->model.id, 1.0f);
    }
}

/* from m777DLL lib fn_1_1ECDC */
void fn_1_25C84(M720_MOTMODEL *mm, u32 dataNum)
{
    Hu3DMotionOverlaySet(mm->model.id, fn_1_25E60(mm, dataNum));
    Hu3DMotionOverlaySpeedSet(mm->model.id, 1.0f);
}

/* from m777DLL lib fn_1_1ED54 */
void fn_1_25CFC(M720_MOTMODEL *mm, u32 dataNum, u32 attr)
{
    Hu3DMotionShapeSet(mm->model.id, fn_1_25E60(mm, dataNum));
    Hu3DMotionShapeSpeedSet(mm->model.id, 1.0f);
    fn_1_24044(&mm->model, HU3D_MOTATTR | 0x1C0);
    fn_1_2400C(&mm->model, attr & (HU3D_MOTATTR | 0x1C0));
    if ((attr & ~HU3D_MOTATTR) & (HU3D_MOTATTR | 0x100)) {
        fn_1_24F30(&mm->model, fn_1_25134(&mm->model));
    }
}

/* from m777DLL lib fn_1_1EE24 */
void fn_1_25DCC(M720_MOTMODEL *mm, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_25E60(mm, dataNum), attr);
}

/* from m777DLL lib fn_1_1EE60 */
u8 fn_1_25E08(M720_MOTMODEL *mm)
{
    return Hu3DMotionShiftIDGet(mm->model.id) < 0;
}

/* from m777DLL lib fn_1_1EEA4 */
u8 fn_1_25E4C(M720_MOTENT *ent, u32 dataNum)
{
    return ent->dataNum == dataNum;
}

/* from m777DLL lib fn_1_1EEB8 */
s16 fn_1_25E60(M720_MOTMODEL *mm, u32 dataNum)
{
    M720_MOTENT *ent = mm->mots.data;
    M720_MOTENT *end = (M720_MOTENT *)mm->mots.data + mm->mots.size;
    u8 (*pred)(M720_MOTENT *, u32) = fn_1_25E4C;

    while (ent != end && !pred(ent, dataNum)) {
        ent++;
    }
    if (ent == end) {
        void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
        M720_MOTENT newEnt;
        newEnt.dataNum = dataNum;
        newEnt.motId = Hu3DJointMotion(mm->model.id, data);
        fn_1_25FDC(&mm->mots, (M720_MOTENT *)mm->mots.data + mm->mots.size, 1, &newEnt);
        return ((M720_MOTENT *)mm->mots.data)[mm->mots.size - 1].motId;
    }
    return ent->motId;
}

/* from m777DLL lib fn_1_1F034 */
void fn_1_25FDC(M720_VECTOR *vec, M720_MOTENT *pos, u32 num, M720_MOTENT *value)
{
    M720_VectorInsert(vec, pos, num, value, sizeof(M720_MOTENT), 0x1FFFFFFF);
}

/* from m756DLL lib fn_1_19F48 */
void *fn_1_26614(M720_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_266A0(vec);
        if (vec->data) {
            fn_1_15080(vec->data);
        }
        if (del > 0) {
            fn_1_15080(vec);
        }
    }
    return vec;
}

/* from m756DLL lib fn_1_19FD4 */
void fn_1_266A0(M720_VECTOR *vec)
{
    vec->size = 0;
}


/* ---- mt19937.cpp ---- */

static const u32 lbl_1_rodata_1140[2] = { 0, 0x9908B0DF };

void fn_1_266FC(M720_MT *mt, u32 seed)
{
    mt->mt[0] = seed;
    for (mt->index = 1; mt->index < 624; mt->index++) {
        mt->mt[mt->index] = 1812433253 * (mt->mt[mt->index - 1] ^ (mt->mt[mt->index - 1] >> 30)) + mt->index;
    }
}

void fn_1_26770(M720_MT *mt, u32 *key, u32 keyLen)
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

static inline u32 M720_MTNext(M720_MT *mt)
{
    u32 y;
    if (mt->index >= 624) {
        u32 kk;
        for (kk = 0; kk < 624 - 397; kk++) {
            y = (mt->mt[kk] & 0x80000000) | (mt->mt[kk + 1] & 0x7FFFFFFF);
            mt->mt[kk] = mt->mt[kk + 397] ^ (y >> 1) ^ lbl_1_rodata_1140[y & 1];
        }
        for (; kk < 623; kk++) {
            y = (mt->mt[kk] & 0x80000000) | (mt->mt[kk + 1] & 0x7FFFFFFF);
            mt->mt[kk] = mt->mt[kk + (397 - 624)] ^ (y >> 1) ^ lbl_1_rodata_1140[y & 1];
        }
        y = (mt->mt[623] & 0x80000000) | (mt->mt[0] & 0x7FFFFFFF);
        mt->mt[623] = mt->mt[396] ^ (y >> 1) ^ lbl_1_rodata_1140[y & 1];
        mt->index = 0;
    }
    y = mt->mt[mt->index++];
    y ^= (y >> 11);
    y ^= (y << 7) & 0x9D2C5680;
    y ^= (y << 15) & 0xEFC60000;
    y ^= (y >> 18);
    return y;
}

u32 fn_1_26934(M720_MT *mt)
{
    return M720_MTNext(mt);
}

s32 fn_1_26AC0(M720_MT *mt)
{
    return M720_MTNext(mt) >> 1;
}

/* [0, 1] */
float fn_1_26C58(M720_MT *mt)
{
    return 2.3283064e-10f * (float)M720_MTNext(mt);
}

/* [0, 1) */
float fn_1_26E1C(M720_MT *mt)
{
    return 2.3283064e-10f * (float)M720_MTNext(mt);
}

/* (0, 1) */
float fn_1_26FE0(M720_MT *mt)
{
    return 2.3283064e-10f * (0.5f + (float)M720_MTNext(mt));
}

/* [0, 1) with 53-bit resolution */
double fn_1_271B4(M720_MT *mt)
{
    u32 a = M720_MTNext(mt) >> 5;
    u32 b = M720_MTNext(mt) >> 6;
    return 1.1102230246251565e-16 * (67108864.0 * a + b);
}

/* [0, 1) with 23-bit resolution */
float fn_1_2752C(M720_MT *mt)
{
    return 1.1920929e-07f * (float)(M720_MTNext(mt) >> 9);
}

/* ---- the player object (random.cpp holds the rest) ---- */

M720_PLAYER *fn_1_276FC(M720_PLAYER *player, s32 playerNo, s32 type)
{
    fn_1_277BC(player, playerNo);
    fn_1_1891C(&player->chr, GwPlayerConf[playerNo].charNo, type);
    return player;
}

M720_PLAYER *fn_1_27764(M720_PLAYER *player, s16 del)
{
    if (player) {
        fn_1_18AB8(&player->chr, 0);
        if (del > 0) {
            fn_1_15080(player);
        }
    }
    return player;
}

void fn_1_277BC(M720_PLAYER *player, s32 playerNo)
{
    player->playerNo = playerNo;
}

/* Pad number, or -1 for a computer player. */
static inline s32 M720_PlayerPad(M720_PLAYER *player)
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

s32 fn_1_277C4(M720_PLAYER *player)
{
    s32 pad;
    if (fn_1_27864(player)) {
        pad = -1;
    }
    else {
        pad = GwPlayerConf[player->playerNo].padNo;
    }
    return pad;
}

s16 fn_1_2782C(M720_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].charNo;
}

s16 fn_1_27848(M720_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].grpNo;
}

u8 fn_1_27864(M720_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].type != 0;
}

s16 fn_1_27890(M720_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].comDif;
}

u8 lbl_1_data_1758 = TRUE;
s16 lbl_1_data_175A = 0;

void fn_1_278AC(M720_PLAYER *player, s32 kind, s16 time)
{
    if (lbl_1_data_1758) {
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

static const u32 lbl_1_rodata_1178[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };

/* TRUE when every human player's pad is unplugged or has rumble on. */
BOOL fn_1_2797C(void)
{
    M720_VECTOR pads;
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
    fn_1_285B0(&pads, 4, (u16 *)&lbl_1_data_175A);
    pads.size = 0;
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].type == 0) {
            fn_1_1FD8(&pads, (s16 *)pads.data + pads.size, 1, &GwPlayerConf[i].padNo);
        }
    }
    num = pads.size;
    if (num <= 0) {
        if (pads.data) {
            fn_1_15080(pads.data);
        }
        return TRUE;
    }
    count = 0;
    for (i = 0; i < num; i++) {
        s16 pad = ((s16 *)pads.data)[i];
        if (HuPadStatGet(pad) != 0 || (HuPadRumbleGet() & lbl_1_rodata_1178[pad])) {
            count++;
        }
    }
    result = (num == count);
    if (pads.data) {
        fn_1_15080(pads.data);
    }
    return result;
}

u16 fn_1_27B34(M720_PLAYER *player)
{
    s32 pad = M720_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtn[pad];
}

u16 fn_1_27BE4(M720_PLAYER *player)
{
    s32 pad = M720_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtnDown[pad];
}

u16 fn_1_27C94(M720_PLAYER *player)
{
    s32 pad = M720_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtnRep[pad];
}

float fn_1_27D44(M720_PLAYER *player)
{
    s32 pad = M720_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadStkXf[pad];
}

float fn_1_27E0C(M720_PLAYER *player)
{
    s32 pad = M720_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadStkYf[pad];
}

float fn_1_27ED4(M720_PLAYER *player)
{
    s32 pad = M720_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadSubStkXf[pad];
}

float fn_1_27F9C(M720_PLAYER *player)
{
    s32 pad = M720_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadSubStkYf[pad];
}

float fn_1_28064(M720_PLAYER *player)
{
    s32 pad = M720_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadTrigLf[pad];
}

float fn_1_2812C(M720_PLAYER *player)
{
    s32 pad = M720_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadTrigRf[pad];
}

u8 fn_1_281F4(M720_PLAYER *player)
{
    s32 pad = M720_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStk[pad];
}

u8 fn_1_282A0(M720_PLAYER *player)
{
    s32 pad = M720_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStkRep[pad];
}

u8 fn_1_2834C(M720_PLAYER *player)
{
    s32 pad = M720_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStkDown[pad];
}

u16 fn_1_283F8(M720_PLAYER *player)
{
    s32 pad = M720_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadStkDirGet(pad);
}

u16 fn_1_284A4(M720_PLAYER *player)
{
    s32 pad = M720_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadSubStkDirGet(pad);
}

float fn_1_28550(M720_PLAYER *player)
{
    return CharModelHeightGet(GwPlayerConf[player->playerNo].charNo);
}

void fn_1_285A0(u8 on)
{
    lbl_1_data_1758 = on;
}

/* vector<u16>(num, value) */
void fn_1_285B0(M720_VECTOR *vec, u32 num, u16 *value)
{
    if (num) {
        u16 *data;
        if (num > 0x7FFFFFFF) {
            fprintf(M720_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_14F80(num * 2);
        if (data == NULL) {
            fprintf(M720_STDERR, "Memory allocation failure");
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

/* ---- random.cpp ---- */

M720_MT lbl_1_bss_A8;

void fn_1_286AC(u32 seed)
{
    fn_1_266FC(&lbl_1_bss_A8, seed);
}

s32 fn_1_286DC(void)
{
    return fn_1_26AC0(&lbl_1_bss_A8);
}

/* [0, max) */
s32 fn_1_28704(s32 max)
{
    s32 value;
    if (max == 0) {
        value = 0;
    }
    else {
        value = fn_1_26AC0(&lbl_1_bss_A8) % max;
    }
    return value;
}

float fn_1_28760(void)
{
    return fn_1_2752C(&lbl_1_bss_A8);
}

float fn_1_28788(float max)
{
    return max * fn_1_271B4(&lbl_1_bss_A8);
}

float fn_1_287C0(float min, float max)
{
    return min + (max - min) * fn_1_26C58(&lbl_1_bss_A8);
}

void fn_1_28810(void)
{
    fn_1_266FC(&lbl_1_bss_A8, 5489);
}

/* The library's static initialisers, in target order. */
__declspec(section ".ctors") static void (*const lbl_1_lib_ctors[])(void) = { fn_1_239C4, fn_1_28810, };
