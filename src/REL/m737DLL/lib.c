#include "REL/m737DLL.h"
#include "REL/m737DLL_vec.h"

/* ---- 3D sound (no RCS Id: the end of the game's own files) ---- */

M737_PANINFO lbl_1_data_810[16] = { { 48, 80, 1.2f } };
M737_VOLINFO lbl_1_data_8D0 = { 32, 110, 20000.0f, 100.0f };

static inline HU3D_CAMERA *M737_CameraGet(u16 mask)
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

static inline M737_PANINFO *M737_PanInfoGet(u16 mask)
{
    s32 i;
    M737_PANINFO *info = lbl_1_data_810;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            return info;
        }
    }
    return lbl_1_data_810;
}

static inline s32 M737_VolumeCalc(float dist)
{
    M737_VOLINFO *vol = &lbl_1_data_8D0;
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

static inline void M737_PanSet(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    s32 i;
    M737_PANINFO *info = lbl_1_data_810;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            info->panMin = panMin;
            info->panMax = panMax;
            info->aspect = aspect;
        }
    }
}

static inline float M737_Project(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M737_PANINFO *info)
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

static inline s16 M737_PanCalc(HuVecF *screen, M737_PANINFO *info)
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

static inline float M737_CameraDist(u16 mask, HuVecF *pos)
{
    HU3D_CAMERA *cam = M737_CameraGet(mask);
    HuVecF dir;
    PSVECSubtract(&cam->pos, pos, &dir);
    return PSVECMag(&dir);
}

/* Pan of a 3D position as seen from the first camera in mask. */
static inline s16 M737_PanGet(u16 mask, HuVecF *pos)
{
    M737_PANINFO *info = M737_PanInfoGet(mask);
    HU3D_CAMERA *cam = M737_CameraGet(mask);
    HuVecF screen;
    M737_Project(pos, &screen, cam, info);
    return M737_PanCalc(&screen, info);
}

HU3D_CAMERA *fn_1_13B88(u16 mask)
{
    return M737_CameraGet(mask);
}

M737_PANINFO *fn_1_13BEC(u16 mask)
{
    return M737_PanInfoGet(mask);
}

float fn_1_13C50(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M737_PANINFO *info)
{
    return M737_Project(pos, out, cam, info);
}

s32 fn_1_13DA4(float dist)
{
    return M737_VolumeCalc(dist);
}

s16 fn_1_13E98(HuVecF *screen, M737_PANINFO *info)
{
    return M737_PanCalc(screen, info);
}

s32 fn_1_13F88(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_13FB0(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_13FD8(s32 volMin, s32 volMax, float distNear, float distFar)
{
    M737_VOLINFO *vol = &lbl_1_data_8D0;
    vol->volMin = volMin;
    vol->volMax = volMax;
    vol->distNear = distNear;
    vol->distFar = distFar;
}

void fn_1_14004(void) { }

void fn_1_14008(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    M737_PanSet(mask, panMin, panMax, aspect);
}

void fn_1_14068(s32 layout)
{
    switch (layout) {
        case 0:
            M737_PanSet(1, 48, 80, 1.2f);
            break;
        case 1:
            M737_PanSet(3, 48, 80, 2.4f);
            break;
        case 2:
            M737_PanSet(1, 48, 64, 0.6f);
            M737_PanSet(2, 64, 80, 0.6f);
            break;
        case 3:
            M737_PanSet(5, 48, 64, 1.2f);
            M737_PanSet(10, 64, 80, 1.2f);
            break;
        case 4:
            M737_PanSet(1, 48, 56, 0.3f);
            M737_PanSet(2, 56, 64, 0.3f);
            M737_PanSet(4, 64, 72, 0.3f);
            M737_PanSet(8, 72, 80, 0.3f);
            break;
    }
}

s32 fn_1_14490(u16 camMask, HuVecF *pos)
{
    return M737_VolumeCalc(M737_CameraDist(camMask, pos));
}

s16 fn_1_14614(u16 mask, HuVecF *pos)
{
    return M737_PanGet(mask, pos);
}

void fn_1_148AC(u16 mask, HuVecF *pos, s32 *vol, s32 *pan)
{
    M737_PANINFO *info = M737_PanInfoGet(mask);
    HU3D_CAMERA *cam = M737_CameraGet(mask);
    HuVecF screen;
    float dist = M737_Project(pos, &screen, cam, info);
    *vol = (s16)M737_VolumeCalc(dist);
    *pan = M737_PanCalc(&screen, info);
}

s32 fn_1_14C8C(u16 mask, s32 seId, HuVecF *pos)
{
    return HuAudFXPlayPan(seId, M737_PanGet(mask, pos));
}

void fn_1_14F4C(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    HuAudFXPlayDelayPan(seId, M737_PanGet(mask, pos), delay);
}

s32 fn_1_15214(u16 mask, s32 seId, HuVecF *pos)
{
    M737_PANINFO *info = M737_PanInfoGet(mask);
    HU3D_CAMERA *cam = M737_CameraGet(mask);
    HuVecF screen;
    float dist = M737_Project(pos, &screen, cam, info);
    s32 vol = M737_VolumeCalc(dist);
    return HuAudFXPlayVolPan(seId, vol, M737_PanCalc(&screen, info));
}

void fn_1_1560C(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    M737_PANINFO *info = M737_PanInfoGet(mask);
    HU3D_CAMERA *cam = M737_CameraGet(mask);
    HuVecF screen;
    float dist = M737_Project(pos, &screen, cam, info);
    s32 vol = M737_VolumeCalc(dist);
    HuAudFXPlayDelayVolPan(seId, vol, M737_PanCalc(&screen, info), delay);
}

s16 fn_1_15A0C(u16 mask, s32 seNo, HuVecF *pos)
{
    s16 pan = M737_PanGet(mask, pos);
    HuAudFXPanning(seNo, pan);
    return pan;
}

void fn_1_15CDC(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M737_PanGet(mask, pos));
}

BOOL fn_1_15F9C(u16 mask, s32 seNo, HuVecF *pos)
{
    return HuAudFXVolSet(seNo, M737_VolumeCalc(M737_CameraDist(mask, pos))) == 0;
}

void fn_1_1613C(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoiceVolSet(charNo, M737_VolumeCalc(M737_CameraDist(mask, pos)));
}

void fn_1_162D4(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M737_PanGet(mask, pos));
    CharModelVoiceVolSet(charNo, M737_VolumeCalc(M737_CameraDist(mask, pos)));
}

BOOL fn_1_16720(s32 seNo, s16 pitch)
{
    return HuAudFXPitchSet(seNo, pitch) == 0;
}

/* ---- Sprite animation cache: std::map<u32 dataNum, ANIMDATA *> ---- */

M737_TREE *lbl_1_bss_78;

#define M737_TREE_PARENT(node) ((M737_TREENODE *)((node)->parentColor & ~1))
#define M737_TREE_RED(node) ((node)->parentColor & 1)
#define M737_TREE_END(tree) ((M737_TREENODE *)&(tree)->root)

static inline M737_TREE *M737_AnimCacheCreate(void)
{
    M737_TREE *tree = lbl_1_bss_78;
    if (tree == NULL) {
        tree = fn_1_1802C(sizeof(M737_TREE));
        if (tree) {
            u8 comp;
            u8 alloc;
            lbl_1_bss_78 = tree;
            fn_1_17504(tree, &comp, &alloc);
        }
    }
    return tree;
}

static inline void M737_TreeClear(M737_TREE *tree)
{
    if (tree && tree->root) {
        fn_1_17098(tree, tree->root);
    }
}

static inline ANIMDATA *M737_AnimCacheGet(u32 dataNum)
{
    M737_TREE *tree = lbl_1_bss_78;
    M737_TREENODE *it;
    ANIMDATA *anim;
    fn_1_16F8C(&it, tree, &dataNum);
    if (it != M737_TREE_END(tree)) {
        return it->value;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_16E64(tree, &dataNum)->value = anim;
    HuSprAnimLock(anim);
    return anim;
}

M737_TREE *fn_1_16758(void)
{
    return M737_AnimCacheCreate();
}

M737_TREE *fn_1_167D8(M737_TREE *tree, s16 del)
{
    if (tree) {
        M737_TreeClear(tree);
        if (del > 0) {
            fn_1_1812C(tree);
        }
    }
    return tree;
}

void fn_1_1685C(void)
{
    M737_TREE *tree = lbl_1_bss_78;
    if (tree) {
        M737_TreeClear(tree);
        if (tree) {
            lbl_1_bss_78 = NULL;
        }
        fn_1_1812C(tree);
    }
}

ANIMDATA *fn_1_168F8(u32 dataNum)
{
    return M737_AnimCacheGet(dataNum);
}

M737_TREE *fn_1_169B8(void)
{
    return M737_AnimCacheCreate();
}

void fn_1_16A38(void)
{
    M737_TREE *tree = lbl_1_bss_78;
    if (tree) {
        M737_TreeClear(tree);
        if (tree) {
            lbl_1_bss_78 = NULL;
        }
        fn_1_1812C(tree);
    }
}

void fn_1_16AD4(u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    while (dataNum != end) {
        M737_AnimCacheGet(*dataNum++);
    }
}

ANIMDATA *fn_1_16BC4(u32 dataNum)
{
    return M737_AnimCacheGet(dataNum);
}

void fn_1_16CA0(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT)
{
    ANIMDATA *anim = M737_AnimCacheGet(dataNum);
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

M737_TREE *fn_1_16DE8(M737_TREE *tree, s16 del)
{
    if (tree) {
        M737_TreeClear(tree);
        if (del > 0) {
            fn_1_1812C(tree);
        }
    }
    return tree;
}

/* operator[]: find the key or insert it with a NULL value. */
M737_TREEPAIR *fn_1_16E64(M737_TREE *tree, u32 *key)
{
    M737_TREENODE *found = NULL;
    M737_TREENODE *parent = M737_TREE_END(tree);
    M737_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M737_TREEPAIR pair;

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
        return (M737_TREEPAIR *)&fn_1_17544(tree, parent, left, leftmost, &pair)->key;
    }
    return (M737_TREEPAIR *)&found->key;
}

/* find(): lower bound, then end() unless the keys are equal. */
void fn_1_16F8C(M737_TREENODE **result, M737_TREE *tree, u32 *key)
{
    M737_TREENODE *node = tree->root;
    M737_TREENODE *lower = M737_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M737_TREE_END(tree) || *key < lower->key) {
        *result = M737_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

void fn_1_17CD8(void *alloc);
void fn_1_17CDC(M737_TREE *tree);
void fn_1_17D08(void *alloc, void *pair);

/* Destroys a subtree (the target inlines two levels of the recursion). */
void fn_1_17098(M737_TREE *tree, M737_TREENODE *node)
{
    if (node->left) {
        fn_1_17098(tree, node->left);
    }
    if (node->right) {
        fn_1_17098(tree, node->right);
    }
    fn_1_17D08(fn_1_17500(tree), &node->key);
    fn_1_17CE0(fn_1_174F8(tree), node, 1);
}

void *fn_1_174F8(M737_TREE *tree)
{
    return &tree->root;
}

void *fn_1_17500(M737_TREE *tree)
{
    return tree;
}

M737_TREE *fn_1_17504(M737_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M737_TREE_END(tree);
    return tree;
}

M737_TREENODE *fn_1_17544(M737_TREE *tree, M737_TREENODE *parent, u8 left, u8 leftmost, M737_TREEPAIR *pair)
{
    M737_TREENODE *node;
    if (tree->size > (u32)-2) {
        fprintf(M737_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1802C(sizeof(M737_TREENODE));
    if (node == NULL) {
        fprintf(M737_STDERR, "Memory allocation failure");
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
    fn_1_176AC(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* Red-black rebalance after an insert. */
void fn_1_176AC(M737_TREENODE *x, M737_TREENODE *root)
{
    M737_TREENODE *y;
    x->parentColor |= 1;
    while (x != root && M737_TREE_RED(M737_TREE_PARENT(x))) {
        M737_TREENODE *parent = M737_TREE_PARENT(x);
        M737_TREENODE *grand = M737_TREE_PARENT(parent);
        if (parent == grand->left) {
            y = grand->right;
            if (y && M737_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->right) {
                    x = parent;
                    fn_1_17BB4(x, &root);
                }
                M737_TREE_PARENT(x)->parentColor &= ~1;
                M737_TREE_PARENT(M737_TREE_PARENT(x))->parentColor |= 1;
                fn_1_17AEC(M737_TREE_PARENT(M737_TREE_PARENT(x)), &root);
            }
        }
        else {
            y = grand->left;
            if (y && M737_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->left) {
                    x = parent;
                    fn_1_17AEC(x, &root);
                }
                M737_TREE_PARENT(x)->parentColor &= ~1;
                M737_TREE_PARENT(M737_TREE_PARENT(x))->parentColor |= 1;
                fn_1_17BB4(M737_TREE_PARENT(M737_TREE_PARENT(x)), &root);
            }
        }
    }
    root->parentColor &= ~1;
}

/* Rotate right. */
void fn_1_17AEC(M737_TREENODE *x, M737_TREENODE **root)
{
    M737_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M737_TREE_PARENT(x)->left) {
        M737_TREE_PARENT(x)->left = y;
    }
    else {
        M737_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* Rotate left. */
void fn_1_17BB4(M737_TREENODE *x, M737_TREENODE **root)
{
    M737_TREENODE *y = x->right;
    if (*root == x) {
        *root = y;
    }
    x->right = y->left;
    if (y->left) {
        y->left->parentColor = (u32)x | (y->left->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M737_TREE_PARENT(x)->left) {
        M737_TREE_PARENT(x)->left = y;
    }
    else {
        M737_TREE_PARENT(x)->right = y;
    }
    y->left = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

M737_TREE *fn_1_17C7C(M737_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_78 = NULL;
        if (del > 0) {
            fn_1_1812C(tree);
        }
    }
    return tree;
}

void fn_1_17CD8(void *alloc) { }

void fn_1_17CDC(M737_TREE *tree) { }

void fn_1_17CE0(void *alloc, M737_TREENODE *node, s32 num)
{
    fn_1_1812C(node);
}

void fn_1_17D08(void *alloc, void *pair) { }

/* ---- heap.cpp ---- */

extern const s32 lbl_1_rodata_2A8; /* heap size (game.c) */
const s32 lbl_1_rodata_5E8 = 1; /* heap kind */

M737_MEMMAN *lbl_1_bss_80;

static inline void *M737_HeapAlloc(s32 size)
{
    void *ptr;
    switch (lbl_1_rodata_5E8) {
        case 0:
            ptr = HuMemDirectMallocNum(HEAP_HEAP, size, 0x10000000);
            break;
        default:
            ptr = HuMemDirectMallocNum(HEAP_MODEL, size, 0x10000000);
            break;
    }
    return ptr;
}

void *fn_1_17D0C(s32 size)
{
    return M737_HeapAlloc(size);
}

void fn_1_17D90(void)
{
    if (lbl_1_bss_80 == NULL) {
        s32 size = lbl_1_rodata_2A8;
        lbl_1_bss_80 = fn_1_18288(M737_HeapAlloc(size), size);
    }
}

/* __register_global_object */
M737_DTORLINK *lbl_1_bss_88;

void fn_1_17E5C(void *obj, void (*dtor)(void *, s32), M737_DTORLINK *link)
{
    link->next = lbl_1_bss_88;
    link->dtor = dtor;
    link->obj = obj;
    lbl_1_bss_88 = link;
}

/* __destroy_global_chain */
void fn_1_17E84(void)
{
    M737_DTORLINK *link;
    while ((link = lbl_1_bss_88) != NULL) {
        lbl_1_bss_88 = link->next;
        link->dtor(link->obj, -1);
    }
}

/* ---- MSL pointer-to-member runtime (ptmf), as in m717 sub6 ---- */
#ifdef __MWERKS__
/* __ptmf_test: nonzero if the member pointer is set. */
asm s32 fn_1_17EE4(register void *ptmf)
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
asm s32 fn_1_17F14(register void *a, register void *b)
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
asm void fn_1_17F50(void)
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
asm void fn_1_17F84(void)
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
asm void fn_1_17FB8(void)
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
asm void fn_1_17FE0(void)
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
asm void *fn_1_18008(register s32 offset, register void *src, register void *dst)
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

void *fn_1_1802C(u32 size)
{
    void *ptr;
    if (lbl_1_bss_80 == NULL) {
        fn_1_17D90();
    }
    ptr = fn_1_18478(lbl_1_bss_80, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void *fn_1_180AC(u32 size)
{
    void *ptr;
    if (lbl_1_bss_80 == NULL) {
        fn_1_17D90();
    }
    ptr = fn_1_18478(lbl_1_bss_80, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void fn_1_1812C(void *ptr)
{
    if (!lbl_1_bss_80) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_182D8(lbl_1_bss_80, ptr);
}

void fn_1_18190(void *ptr)
{
    if (!lbl_1_bss_80) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_182D8(lbl_1_bss_80, ptr);
}

/* ---- heap.cpp: the block allocator ---- */

/* Takes size bytes from a free block, splitting it when 32 bytes or more are left. */
void *fn_1_181F4(M737_MEMMAN *man, M737_MEMBLOCK *block, s32 size)
{
    M737_MEMBLOCK *rest;
    s32 restSize;
    if (block == NULL) {
        return NULL;
    }
    restSize = block->size - size;
    if (restSize < 32) {
        block->size = -block->size;
        return block + 1;
    }
    rest = (M737_MEMBLOCK *)((u8 *)block + size);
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

M737_MEMMAN *fn_1_18288(void *buf, s32 size)
{
    M737_MEMMAN *man = buf;
    fn_1_18400(man, man + 1, size - sizeof(M737_MEMMAN));
    return man;
}

void fn_1_182D8(M737_MEMMAN *man, void *ptr)
{
    M737_MEMBLOCK *block;
    M737_MEMBLOCK *next;
    M737_MEMBLOCK *prev;
    if (ptr == NULL) {
        return;
    }
    block = (M737_MEMBLOCK *)ptr - 1;
    block->size = -block->size;
    block->freeNext = man->freeList;
    man->freeList = block;
    next = block->next;
    if (next->size > 0 && next > block) {
        block->size += next->size;
        block->next = next->next;
        next->next->prev = block;
        fn_1_183BC(man, next);
    }
    prev = block->prev;
    if (prev->size > 0 && prev < block) {
        prev->size += block->size;
        prev->next = block->next;
        prev->next->prev = prev;
        fn_1_183BC(man, block);
    }
}

/* Unlinks a block from the free list. */
void fn_1_183BC(M737_MEMMAN *man, M737_MEMBLOCK *block)
{
    M737_MEMBLOCK **link;
    man->freeNum--;
    for (link = &man->freeList; *link != block; link = &(*link)->freeNext) { }
    *link = block->freeNext;
}

void fn_1_18400(M737_MEMMAN *man, void *start, s32 size)
{
    M737_MEMBLOCK *first = (M737_MEMBLOCK *)(((u32)start + 31) & ~31);
    size = (size - ((u32)first - (u32)start)) & ~31;
    man->freeList = first;
    man->freeNum = 1;
    man->first = first;
    first->next = first;
    first->prev = first;
    first->size = size;
    first->freeNext = NULL;
}

void *fn_1_18478(M737_MEMMAN *man, u32 size)
{
    size = ((size + 31) & ~31) + sizeof(M737_MEMBLOCK);
    return fn_1_181F4(man, fn_1_184E0(man, size), size);
}

/* First fit: removes and returns the first free block of at least size bytes. */
M737_MEMBLOCK *fn_1_184E0(M737_MEMMAN *man, u32 size)
{
    M737_MEMBLOCK **link = &man->freeList;
    while (*link) {
        M737_MEMBLOCK *block = *link;
        if (block->size >= size) {
            *link = block->freeNext;
            return block;
        }
        link = &block->freeNext;
    }
    return NULL;
}

/* ---- camera.cpp ---- */

static inline float M737_AngleWrap(M737_WRAPANGLE *a, float x)
{
    if (x < a->min) {
        return a->max - fmod(a->min - x, a->range);
    }
    else if (x >= a->max) {
        return a->min + fmod(x - a->max, a->range);
    }
    return x;
}

static inline float M737_Clamp1(float x)
{
    if (x < -1.0f) {
        return -1.0f;
    }
    if (x > 1.0f) {
        return 1.0f;
    }
    return x;
}

const HuVecF lbl_1_rodata_634 = { 0.0f, 0.0f, 0.0f };

/* from m701DLL/lib:fn_1_12578 */
M737_COMPAD *fn_1_18538(M737_COMPAD *pad, u16 camBit, float dir)
{
    pad->camBit = camBit;
    fn_1_18C78(&pad->dir, -3.1415927f, 3.1415927f, dir);
    pad->stickX = 0.0f;
    pad->stickY = 0.0f;
    pad->btnDown = 0;
    pad->btn = 0;
    return pad;
}

/* from m701DLL/lib:fn_1_1260C */
M737_COMPAD *fn_1_185CC(M737_COMPAD *pad, s16 del)
{
    if (pad && del > 0) {
        fn_1_1812C(pad);
    }
    return pad;
}

/* from m701DLL/lib:fn_1_12658 */
void fn_1_18618(M737_COMPAD *pad, float dir)
{
    fn_1_18AE8(&pad->dir, dir);
    pad->stickX = 0.0f;
    pad->stickY = 0.0f;
    pad->btnDown = 0;
    pad->btn = 0;
}

/* from m701DLL/lib:fn_1_126C0 */
void fn_1_18680(M737_COMPAD *pad, u32 btn)
{
    pad->btn |= btn;
}

/* from m701DLL/lib:fn_1_126D0 */
void fn_1_18690(M737_COMPAD *pad, u32 btn)
{
    pad->btnDown |= btn;
}

/* from m701DLL/lib:fn_1_126E0 */
void fn_1_186A0(M737_COMPAD *pad)
{
    pad->btnDown |= 0x200;
}

/* from m701DLL/lib:fn_1_126F0 */
void fn_1_186B0(M737_COMPAD *pad)
{
    pad->btnDown |= 0x100;
}

/* from m701DLL/lib:fn_1_12700 */
void fn_1_186C0(M737_COMPAD *pad)
{
    pad->btn |= 0x100;
}

/* from m701DLL/lib:fn_1_12710 */
void fn_1_186D0(M737_COMPAD *pad, HuVecF *dir, float rate)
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

    v = lbl_1_rodata_634;
    v.x = dir->x;
    v.z = dir->z;
    Hu3DCameraPosGet(pad->camBit, &pos, &up, &target);
    target.y = pos.y;
    C_MTXLookAt(mtx, &pos, &up, &target);
    PSMTXMultVecSR(mtx, &v, &v);
    ang = atan2(v.x, v.z);
    half = fn_1_18B24(&pad->dir, ang) * 0.5f;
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
    fn_1_18B60(&pad->dir, ang, r);
    pad->stickX = mag * sin(fn_1_18C70(&pad->dir));
    pad->stickY = -mag * cos(fn_1_18C70(&pad->dir));
}

/* from m701DLL/lib:fn_1_12940 */
void fn_1_18900(M737_COMPAD *pad, MGPLAYER *player)
{
    s32 x = 56.0f * M737_Clamp1(pad->stickX / 10.0f);
    s32 y = 56.0f * M737_Clamp1(pad->stickY / 10.0f);

    MgPlayerPadSet(player, x, y, pad->btnDown, pad->btn | pad->btnDown);
    fn_1_18A9C(pad);
}

/* from m701DLL/lib:fn_1_12ADC */
void fn_1_18A9C(M737_COMPAD *pad)
{
    pad->stickX = pad->stickX * 0.9;
    pad->stickY = pad->stickY * 0.9;
    pad->btnDown = 0;
    pad->btn = 0;
}

/* from m701DLL/lib:fn_1_12B28 */
void fn_1_18AE8(M737_WRAPANGLE *a, float x)
{
    a->value = fn_1_18BD4(a, x);
}

/* from m701DLL/lib:fn_1_12B64 */
float fn_1_18B24(M737_WRAPANGLE *a, float x)
{
    return fn_1_18DDC(a, a->value, x);
}

/* from m701DLL/lib:fn_1_12BA0 */
void fn_1_18B60(M737_WRAPANGLE *a, float x, double rate)
{
    float d = fn_1_18DDC(a, a->value, x);
    a->value = fn_1_18BD4(a, a->value + rate * d);
}

/* from m701DLL/lib:fn_1_17D08 */
float fn_1_18BD4(M737_WRAPANGLE *a, float x)
{
    return M737_AngleWrap(a, x);
}

/* from m701DLL/lib:fn_1_12CB0 */
float fn_1_18C70(M737_WRAPANGLE *a)
{
    return a->value;
}

/* from m701DLL/lib:fn_1_12CB8 */
M737_WRAPANGLE *fn_1_18C78(M737_WRAPANGLE *a, float lo, float hi, float x)
{
    a->min = lo < hi ? lo : hi;
    a->max = lo > hi ? lo : hi;
    a->range = a->max - a->min;
    a->value = M737_AngleWrap(a, x);
    return a;
}

/* from m701DLL/lib:fn_1_12E1C */
float fn_1_18DDC(M737_WRAPANGLE *a, float from, float to)
{
    float t = M737_AngleWrap(a, to);
    float f = M737_AngleWrap(a, from);
    float d = t - f;
    float ad = d < 0.0f ? -d : d;

    if (ad < a->range * 0.5f) {
        return d;
    }
    return (a->range - ad) * (d < 0.0f ? 1 : -1);
}

/* Turns the view: pitch about the camera's right axis, then yaw about world Y. */
void fn_1_18FF4(M737_CAMERA *cam, float pitch, float yaw)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    Mtx pitchMtx;
    Mtx yawMtx;

    fn_1_193D8(cam, &right, &up, &back);
    PSMTXRotAxisRad(pitchMtx, &right, 0.017453292f * pitch);
    PSMTXRotRad(yawMtx, 'Y', 0.017453292f * yaw);
    PSMTXConcat(pitchMtx, yawMtx, rot);
    PSMTXMultVecSR(rot, &back, &back);
    PSMTXMultVecSR(rot, &up, &cam->up);
    PSVECSubtract(&cam->pos, &back, &cam->target);
}

/* Sets the pitch (degrees) about the camera's right axis. */
void fn_1_190B8(M737_CAMERA *cam, float pitch)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    float xx, zz;
    float len;

    fn_1_193D8(cam, &right, &up, &back);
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
void fn_1_19310(M737_CAMERA *cam, float roll)
{
    HuVecF dir;
    Mtx rot;
    PSVECSubtract(&cam->target, &cam->pos, &dir);
    PSMTXRotAxisRad(rot, &dir, 0.017453292f * roll);
    PSMTXMultVec(rot, &cam->up, &cam->up);
}

/* Levels the camera: up becomes perpendicular to the right axis in the horizontal plane. */
void fn_1_1937C(M737_CAMERA *cam)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    fn_1_193D8(cam, &right, &up, &back);
    right.y = 0.0f;
    PSVECCrossProduct(&back, &right, &cam->up);
}

void fn_1_193D8(M737_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back)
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

void fn_1_19480(M737_CAMERA *cam, Mtx out)
{
    C_MTXLookAt(out, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(out, out);
}

/* Moves the camera by a vector given in view space. */
void fn_1_194D4(M737_CAMERA *cam, HuVecF *ofs)
{
    Mtx m;
    HuVecF world;
    C_MTXLookAt(m, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(m, m);
    PSMTXMultVecSR(m, ofs, &world);
    fn_1_1953C(cam, &world);
}

void fn_1_1953C(M737_CAMERA *cam, HuVecF *ofs)
{
    PSVECAdd(ofs, &cam->target, &cam->target);
    PSVECAdd(ofs, &cam->pos, &cam->pos);
}

void fn_1_19590(M737_CAMERA *cam)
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
void fn_1_19624(M737_CAMERA *cam, HuVecF *pos)
{
    HuVecF ofs;
    PSVECSubtract(pos, &cam->pos, &ofs);
    cam->pos.x = pos->x;
    cam->pos.y = pos->y;
    cam->pos.z = pos->z;
    PSVECAdd(&cam->target, &ofs, &cam->target);
}

/* Moves the camera to the point t of the way from a to b, keeping the view direction. */
void fn_1_19690(M737_CAMERA *cam, HuVecF *a, HuVecF *b, float t)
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

void fn_1_19748(M737_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosSetV(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_19788(M737_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_197C8(M737_CAMERA *cam)
{
    Hu3DShadowPosSet(&cam->pos, &cam->up, &cam->target);
}

/* ---- camera_ut0.cpp ---- */

static inline void M737_CamFitInit(M737_CAMFIT *fit)
{
    fit->pts.cap = 0;
    fit->pts.size = 0;
    fit->pts.data = NULL;
    fit->rad.cap = 0;
    fit->rad.size = 0;
    fit->rad.data = NULL;
}

static inline void M737_CamFitKill(M737_CAMFIT *fit)
{
    if (fit->rad.data) {
        fn_1_1812C(fit->rad.data);
    }
    fn_1_1B54C(&fit->pts, 0);
}

/* Moves cam so that every target sphere fits in the view; returns the distance. */
float fn_1_19800(M737_CAMERA *cam, M737_FITVIEW *view, M737_VECTOR *targets)
{
    M737_CAMFIT fit;
    float dist;
    M737_CamFitInit(&fit);
    fn_1_19D14(&fit, cam, view, targets);
    dist = fit.dist;
    M737_CamFitKill(&fit);
    return dist;
}

M737_CAMFIT *fn_1_198CC(M737_CAMFIT *fit, s16 del)
{
    if (fit) {
        if (&fit->rad && &fit->rad && &fit->rad && fit->rad.data) {
            fn_1_1812C(fit->rad.data);
        }
        if (&fit->pts && &fit->pts) {
            fn_1_1B54C(&fit->pts, 0);
        }
        if (del > 0) {
            fn_1_1812C(fit);
        }
    }
    return fit;
}

M737_VECTOR *fn_1_19998(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1812C(vec->data);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

M737_VECTOR *fn_1_19A2C(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1812C(vec->data);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* As fn_1_19800 for one target. */
float fn_1_19AB8(M737_CAMERA *cam, M737_FITVIEW *view, M737_FITTARGET *target)
{
    M737_VECTOR targets;
    M737_CAMFIT fit;
    float dist;
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_1AAAC(&targets, 1, &target);
    M737_CamFitInit(&fit);
    fn_1_19D14(&fit, cam, view, &targets);
    dist = fit.dist;
    M737_CamFitKill(&fit);
    if (targets.data) {
        fn_1_1812C(targets.data);
    }
    return dist;
}

M737_VECTOR *fn_1_19BF4(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1812C(vec->data);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

M737_VECTOR *fn_1_19C88(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1812C(vec->data);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

void fn_1_19D14(M737_CAMFIT *fit, M737_CAMERA *cam, M737_FITVIEW *view, M737_VECTOR *targets)
{
    if (fn_1_19DA4(fit, cam, targets) > 0) {
        fn_1_19F6C(fit, view);
        fn_1_1A10C(fit);
        fn_1_1A3E4(fit);
        fn_1_1A4B8(fit, view);
        fn_1_1A7C8(fit, cam);
    }
}

/* Collects the targets with a radius, in view space. */
s32 fn_1_19DA4(M737_CAMFIT *fit, M737_CAMERA *cam, M737_VECTOR *targets)
{
    s32 num = targets->size;
    s32 i;
    if (num <= 0) {
        return 0;
    }
    C_MTXLookAt(fit->view, &cam->pos, &cam->up, &cam->target);
    fn_1_1B4F0(&fit->pts);
    fit->rad.size = 0;
    fn_1_1B2CC(&fit->pts, num);
    fn_1_1ABA4(&fit->rad, num);
    for (i = 0; i < num; i++) {
        M737_FITTARGET *target = ((M737_FITTARGET **)targets->data)[i];
        float radius = target->radius;
        if (!(radius <= 0.0f)) {
            fn_1_1ACD8(&fit->pts, (HuVecF *)fit->pts.data + fit->pts.size, 1, &target->pos);
            fn_1_54BC(&fit->rad, (u32 *)fit->rad.data + fit->rad.size, 1, (u32 *)&radius);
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

void fn_1_19F6C(M737_CAMFIT *fit, M737_FITVIEW *view)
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
void fn_1_1A10C(M737_CAMFIT *fit)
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

void fn_1_1A3E4(M737_CAMFIT *fit)
{
    fit->halfW = (fit->maxX - fit->minX) * 0.5f / fit->scaleX;
    fit->halfH = (fit->maxY - fit->minY) * 0.5f / fit->scaleY;
    fit->dist = (fit->halfW > fit->halfH) ? fit->halfW : fit->halfH;
}

/* Widens the bounds to the view's aspect ratio and adds the margins. */
void fn_1_1A4B8(M737_CAMFIT *fit, M737_FITVIEW *view)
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
void fn_1_1A7C8(M737_CAMFIT *fit, M737_CAMERA *cam)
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

void fn_1_1A890(M737_FITVIEW *view)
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
void fn_1_1A924(M737_FITVIEW *view, u16 bit)
{
    float fov;
    float near;
    float far;
    Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
    Hu3DCameraPerspectiveSet(bit, 57.29578f * view->fov, near, far, view->w / view->h);
}

/* Reads the fov of a Hu3D camera into the view (in radians). */
void fn_1_1A99C(M737_FITVIEW *view, u16 bit)
{
    float tmp;
    Hu3DCameraPerspectiveGet(bit, &view->fov, &tmp, &tmp);
    view->fov = 0.017453292f * view->fov;
}

M737_VECTOR *fn_1_1A9F4(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_1B54C(vec, 0);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

M737_VECTOR *fn_1_1AA54(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1B54C(vec, 0);
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

void fn_1_1AAAC(M737_VECTOR *vec, s32 num, void *value)
{
    if (num) {
        u32 *data;
        u32 n;
        if ((u32)num > 0x3FFFFFFF) {
            fprintf(M737_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_1802C(num * 4);
        if (data == NULL) {
            fprintf(M737_STDERR, "Memory allocation failure");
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
void fn_1_1ABA4(M737_VECTOR *vec, u32 num)
{
    M737_VectorReserve(vec, num, 4, 0x3FFFFFFF);
}

void fn_1_1ACD8(M737_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    M737_VectorInsert(vec, pos, num, value, sizeof(HuVecF), 0x15555555);
}

void fn_1_1B2CC(M737_VECTOR *vec, u32 num)
{
    M737_VectorReserve(vec, num, sizeof(HuVecF), 0x15555555);
}

void fn_1_1B4F0(M737_VECTOR *vec)
{
    vec->size = 0;
}

void *fn_1_1B54C(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        vec->size = 0;
        if (vec->data) {
            fn_1_1812C(vec->data);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}
/* from m756DLL lib fn_1_15498 */
extern void *lbl_1_data_9B0[8];
M737_CAMMOTION *fn_1_1B5F0(M737_CAMMOTION *cam, u32 dataNum, u16 camBit)
{
    cam->model.id = -1;
    fn_1_21CB4(&cam->listener, 1002);
    cam->vtbl = lbl_1_data_9B0;
    cam->listener.vtbl = &lbl_1_data_9B0[2];
    cam->motion = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_1B718(cam, camBit);
    fn_1_25E30(&cam->model, 0x40000002);
    return cam;
}

/* from m756DLL lib fn_1_15530 */
M737_CAMMOTION *fn_1_1B688(M737_CAMMOTION *cam, s16 del)
{
    if (cam) {
        cam->vtbl = lbl_1_data_9B0;
        cam->listener.vtbl = &lbl_1_data_9B0[2];
        Hu3DMotionKill(cam->motion);
        fn_1_21D90(&cam->listener, 0);
        if (cam) {
            fn_1_25DE8(&cam->model, -1);
        }
        if (del > 0) {
            fn_1_1812C(cam);
        }
    }
    return cam;
}

/* from m756DLL lib fn_1_155C0 */
void fn_1_1B718(M737_CAMMOTION *cam, u16 camBit)
{
    fn_1_25DE8(&cam->model, Hu3DModelCameraCreate(cam->motion, camBit));
    Hu3DCameraMotionStart(cam->model.id, camBit);
    fn_1_261C4(&cam->model, 0);
    fn_1_26F8C(&cam->model, 1.0f, 1);
}

/* from m756DLL lib fn_1_1A7C8 */
void fn_1_1B7A4(M737_CAMMOTION *cam, u16 camBit)
{
    if (fn_1_1B854(cam)) {
        Hu3DCameraMotionOn(cam->model.id, camBit);
    }
}

/* from m756DLL lib fn_1_156A8 */
void fn_1_1B800(M737_CAMMOTION *cam)
{
    if (fn_1_1B854(cam)) {
        Hu3DCameraMotionOff(cam->model.id);
    }
}

/* from m756DLL lib fn_1_1BBA0 */
u8 fn_1_1B854(M737_CAMMOTION *cam)
{
    return cam->model.id != -1;
}

/* from m756DLL lib fn_1_15730 */
float fn_1_1B888(M737_CAMMOTION *cam)
{
    float max;
    if (cam->model.id == -1) {
        return 0.0f;
    }
    max = fn_1_26EF0(&cam->model);
    return fn_1_26E04(&cam->model) / max;
}

/* from m756DLL lib fn_1_1A924 */
void fn_1_1B900(M737_CAMMOTION *cam)
{
    if (cam->model.id != -1 && fn_1_27134(&cam->model)) {
        fn_1_25DE8(&cam->model, -1);
    }
}

/* from m756DLL lib fn_1_15808 */
void fn_1_1B960(M737_LISTENER *listener)
{
    fn_1_1B900((M737_CAMMOTION *)((u8 *)listener - 4));
}

/* from m756DLL lib fn_1_15810 */
M737_CAMMOTION *fn_1_1B968(M737_LISTENER *listener, s16 del)
{
    return fn_1_1B688((M737_CAMMOTION *)((u8 *)listener - 4), del);
}

/* from m756DLL lib fn_1_15818 */
M737_MODEL *fn_1_1B970(M737_MODEL *model, s16 del)
{
    if (model) {
        fn_1_25DE8(model, -1);
        if (del > 0) {
            fn_1_1812C(model);
        }
    }
    return model;
}
/* camera motion vtable: rtti words, then dtor/event entries */
void *lbl_1_data_9B0[8] = { NULL, NULL, NULL, NULL, fn_1_1B968, fn_1_1B960, fn_1_1B688, fn_1_1B900 };



/* ---- camera_ut1.cpp ---- */

static inline void M737_CamFromQuat(M737_CAMERA *cam, HuVecF *pos, Quaternion *rot)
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



/* ---- event.cpp: CEventBroadcaster and its std::map / std::set / priority_queue code ---- */

M737_BROADCASTER *lbl_1_bss_90;
extern void *lbl_1_bss_C; /* game.c */

/* CEventReceiver vtables: slot 3 is OnEvent, pure in the base. */
void *lbl_1_data_A08[4] = { NULL, NULL, fn_1_1C79C, NULL };
extern void *lbl_1_data_F4[];

#define M737_SET_END(set) ((M737_TREENODE *)&(set)->root)
#define M737_SET_PARENT(node, parent) ((node)->parentColor = (u32)(parent) | ((node)->parentColor & 1))

static inline M737_TREENODE *M737_TreeMin(M737_TREENODE *node)
{
    while (node->left) {
        node = node->left;
    }
    return node;
}

/* In-order successor; the header (end) follows the last node. */
static inline M737_TREENODE *M737_TreeNext(M737_TREENODE *node)
{
    M737_TREENODE *parent;
    if (node->right) {
        return M737_TreeMin(node->right);
    }
    while (node != (parent = M737_TREE_PARENT(node))->left) {
        node = parent;
    }
    return parent;
}

/* Links a new node under parent and rebalances. */
static inline void M737_TreeLink(u32 *size, M737_TREENODE **rootp, M737_TREENODE **leftmostp, M737_TREENODE *parent, u8 left,
    u8 leftmost, M737_TREENODE *node)
{
    node->right = NULL;
    node->left = NULL;
    M737_SET_PARENT(node, parent);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    (*size)++;
    fn_1_176AC(node, *rootp);
    if (leftmost) {
        *leftmostp = node;
    }
}

static inline void M737_BroadcasterInit(M737_BROADCASTER *bc)
{
    u8 comp;
    u8 alloc;
    u8 qcomp;
    M737_VECTOR empty;
    fn_1_1DAE4(&bc->channels, &comp, &alloc);
    empty.cap = 0;
    empty.size = 0;
    empty.data = NULL;
    fn_1_209FC(&bc->queue, &qcomp, &empty);
    fn_1_1FF78(&empty, 0);
    lbl_1_bss_90 = bc;
    bc->frame = 0;
    bc->time = 0.0f;
}

M737_BROADCASTER *fn_1_1B9C8(M737_BROADCASTER *bc)
{
    M737_BroadcasterInit(bc);
    return bc;
}

M737_EVQUEUE *fn_1_1BA80(M737_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue && queue) {
            fn_1_1FF78(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_1812C(queue);
        }
    }
    return queue;
}

M737_EVQUEUE *fn_1_1BAE8(M737_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue) {
            fn_1_1FF78(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_1812C(queue);
        }
    }
    return queue;
}

M737_VECTOR *fn_1_1BB48(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1FF78(vec, 0);
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

M737_TREE *fn_1_1BBA0(M737_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1D1B0(map, (M737_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_1812C(map);
        }
    }
    return map;
}

static inline void M737_BroadcasterKill(M737_BROADCASTER *bc)
{
    lbl_1_bss_90 = NULL;
    if (&bc->queue && &bc->queue && &bc->queue) {
        fn_1_1FF78(&bc->queue.events, 0);
    }
    if (bc && bc && bc->channels.root) {
        fn_1_1D1B0(&bc->channels, (M737_CHNODE *)bc->channels.root);
    }
}

M737_BROADCASTER *fn_1_1BC24(M737_BROADCASTER *bc, s16 del)
{
    if (bc) {
        M737_BroadcasterKill(bc);
        if (del > 0) {
            fn_1_1812C(bc);
        }
    }
    return bc;
}

/* Subscribes value to channel ch, adding the channel the first time. */
void fn_1_1BCF0(M737_TREE *map, s32 ch, void *value)
{
    M737_INSRESULT result;
    M737_CHNODE *it;
    fn_1_1CFEC(&it, map, &ch);
    if (it == (M737_CHNODE *)M737_TREE_END(map)) {
        M737_SET set;
        M737_CHPAIR pair;
        M737_CHPAIR copy;
        M737_INSRESULT ins;
        u8 comp;
        u8 alloc;
        fn_1_1E1C4(&set, &comp, &alloc);
        fn_1_1FC20(&pair, ch, &set);
        copy.ch = pair.ch;
        fn_1_1E0C0(&copy.set, &pair.set);
        fn_1_1D990(&ins, map, &copy);
        it = ins.node;
        if (copy.set.root) {
            fn_1_1DB24(&copy.set, copy.set.root);
        }
        if (pair.set.root) {
            fn_1_1DB24(&pair.set, pair.set.root);
        }
        if (set.root) {
            fn_1_1DB24(&set, set.root);
        }
    }
    fn_1_1DF84(&result, &it->set, &value);
}

M737_CHPAIR *fn_1_1BE9C(M737_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_1DB24(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_1812C(pair);
        }
    }
    return pair;
}

M737_CHPAIR *fn_1_1BF30(M737_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_1DB24(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_1812C(pair);
        }
    }
    return pair;
}

/* Unsubscribes value from every channel. */
void fn_1_1BFC4(M737_TREE *map, void *value)
{
    M737_TREENODE *it = map->leftmost;
    M737_TREENODE *end = M737_TREE_END(map);
    while (it != end) {
        fn_1_1CF50(&((M737_CHNODE *)it)->set, &value);
        fn_1_1D0F8(&it);
    }
}

void *fn_1_1C054(void *owner)
{
    M737_BROADCASTER *bc;
    lbl_1_bss_C = owner;
    bc = fn_1_1802C(sizeof(M737_BROADCASTER));
    if (bc) {
        M737_BroadcasterInit(bc);
    }
    return owner;
}

void *fn_1_1C128(void *owner, s16 del)
{
    if (owner) {
        M737_BROADCASTER *bc = lbl_1_bss_90;
        if (bc) {
            M737_BroadcasterKill(bc);
            fn_1_1812C(bc);
        }
        if (owner) {
            lbl_1_bss_C = NULL;
        }
        if (del > 0) {
            fn_1_1812C(owner);
        }
    }
    return owner;
}

/* Advances the clock one frame and delivers the queued messages that are due. */
void fn_1_1C22C(void)
{
    M737_BROADCASTER *bc = lbl_1_bss_90;
    float time;
    if (bc) {
        bc->frame++;
        time = fn_1_1FD58(bc->frame);
        bc->time = time;
        while (bc->queue.events.size) {
            M737_EVENT *event = bc->queue.events.data;
            if (event->time > time) {
                break;
            }
            fn_1_1C2FC(bc, (M737_EVMSG *)event);
            fn_1_208E4(&bc->queue);
        }
    }
}

static inline void M737_Dispatch(M737_BROADCASTER *bc, M737_EVMSG *msg)
{
    M737_CHNODE *it;
    fn_1_1CFEC(&it, &bc->channels, &msg->ch);
    if (it != (M737_CHNODE *)M737_TREE_END(&bc->channels) && it->set.size) {
        M737_EVFUNC func;
        M737_TREENODE *node;
        M737_TREENODE *end = M737_SET_END(&it->set);
        func.func = fn_1_1C4C4;
        func.msg = msg;
        for (node = it->set.leftmost; node != end; fn_1_1D0F8(&node)) {
            func.func((M737_EVRECV *)node->key, func.msg);
        }
    }
    else {
        printf("CEventBroadcaster::WARNING\nlistener not found in ch.%d\n", msg->ch);
    }
}

void fn_1_1C2FC(M737_BROADCASTER *bc, M737_EVMSG *msg)
{
    M737_Dispatch(bc, msg);
}

u8 fn_1_1C4C4(M737_EVRECV *recv, M737_EVMSG *msg)
{
    ((void (*)(M737_EVRECV *, M737_EVMSG *))recv->vtbl[3])(recv, msg);
    return 0;
}

static inline void M737_Send(M737_EVMSG *msg, float delay)
{
    M737_BROADCASTER *bc = lbl_1_bss_90;
    if (bc) {
        if (delay > 0.0f) {
            M737_EVENT event;
            float time = bc->time + delay;
            event.ch = msg->ch;
            event.p1 = msg->p1;
            event.p2 = msg->p2;
            event.time = time;
            fn_1_20968(&bc->queue, &event);
        }
        else {
            M737_Dispatch(bc, msg);
        }
    }
}

void fn_1_1C504(M737_EVMSG *msg, float delay)
{
    M737_Send(msg, delay);
}

/* CEventReceiver ctor and dtor. */
M737_EVRECV *fn_1_1C780(M737_EVRECV *recv)
{
    recv->vtbl = lbl_1_data_F4;
    recv->vtbl = lbl_1_data_A08;
    return recv;
}

M737_EVRECV *fn_1_1C79C(M737_EVRECV *recv, s16 del)
{
    if (recv) {
        M737_BROADCASTER *bc;
        recv->vtbl = lbl_1_data_A08;
        bc = lbl_1_bss_90;
        if (bc) {
            fn_1_1BFC4(&bc->channels, recv);
        }
        if (recv) {
            recv->vtbl = lbl_1_data_F4;
        }
        if (del > 0) {
            fn_1_1812C(recv);
        }
    }
    return recv;
}

void fn_1_1C888(M737_EVRECV *recv, s32 ch)
{
    fn_1_1BCF0(&lbl_1_bss_90->channels, ch, recv);
}

void fn_1_1C8DC(s32 ch, s32 p1, s32 p2, float delay)
{
    M737_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = p2;
    M737_Send(&msg, delay);
}

void fn_1_1CBA0(s32 ch, s32 p1, float delay)
{
    M737_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = 0;
    M737_Send(&msg, delay);
}

M737_TREE *fn_1_1CE58(M737_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1D1B0(map, (M737_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_1812C(map);
        }
    }
    return map;
}

M737_SET *fn_1_1CED4(M737_SET *set, s16 del)
{
    if (set) {
        if (set->root) {
            fn_1_1DB24(set, set->root);
        }
        if (del > 0) {
            fn_1_1812C(set);
        }
    }
    return set;
}

/* set::erase(value): 1 if it was there. */
u8 fn_1_1CF50(M737_SET *set, void **value)
{
    M737_TREENODE *it;
    fn_1_1E204(&it, set, value);
    if (it == M737_SET_END(set)) {
        return 0;
    }
    fn_1_1ED04(set, &it);
    return 1;
}

/* map::find (signed keys). */
void fn_1_1CFEC(M737_CHNODE **result, M737_TREE *map, s32 *ch)
{
    M737_CHNODE *node = (M737_CHNODE *)map->root;
    M737_CHNODE *lower = (M737_CHNODE *)M737_TREE_END(map);
    while (node) {
        if (!(node->ch < *ch)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == (M737_CHNODE *)M737_TREE_END(map) || *ch < lower->ch) {
        *result = (M737_CHNODE *)M737_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* iterator++ */
void fn_1_1D0F8(M737_TREENODE **it)
{
    *it = M737_TreeNext(*it);
}

/* Destroys a channel subtree with its listener sets. */
void fn_1_1D1B0(M737_TREE *map, M737_CHNODE *node)
{
    if (node->left) {
        fn_1_1D1B0(map, node->left);
    }
    if (node->right) {
        fn_1_1D1B0(map, node->right);
    }
    fn_1_1BE9C((M737_CHPAIR *)&node->ch, -1);
    fn_1_1812C(node);
}

void *fn_1_1D978(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1D980(void *tree)
{
    return tree;
}

void *fn_1_1D984(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1D98C(void *tree)
{
    return tree;
}

/* map::insert(pair) */
void fn_1_1D990(M737_INSRESULT *result, M737_TREE *map, void *pair)
{
    M737_CHPAIR *value = pair;
    M737_CHNODE *found = NULL;
    M737_CHNODE *parent = (M737_CHNODE *)M737_TREE_END(map);
    M737_CHNODE *node = (M737_CHNODE *)map->root;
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
        result->node = fn_1_1E2EC(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void *fn_1_1DAE4(M737_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M737_TREE_END(map);
    return map;
}

void fn_1_1DB24(M737_SET *set, M737_TREENODE *node)
{
    if (node->left) {
        fn_1_1DB24(set, node->left);
    }
    if (node->right) {
        fn_1_1DB24(set, node->right);
    }
    fn_1_1812C(node);
}

/* set::insert(value) */
void fn_1_1DF84(M737_INSRESULT *result, M737_SET *set, void **value)
{
    M737_TREENODE *found = NULL;
    M737_TREENODE *parent = M737_SET_END(set);
    M737_TREENODE *node = set->root;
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
        result->node = fn_1_1E42C(set, parent, left, leftmost, value);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

/* set copy constructor */
M737_SET *fn_1_1E0C0(M737_SET *dst, M737_SET *src)
{
    dst->size = src->size;
    dst->root = src->root;
    dst->leftmost = src->leftmost;
    if (src->root) {
        dst->root = fn_1_1E578(dst, src->root);
        M737_SET_PARENT(dst->root, M737_SET_END(dst));
        dst->leftmost = M737_TreeMin(dst->root);
    }
    else {
        dst->leftmost = M737_SET_END(dst);
    }
    return dst;
}

void *fn_1_1E1C4(M737_SET *set, u8 *comp, u8 *alloc)
{
    set->size = 0;
    set->root = NULL;
    set->leftmost = M737_SET_END(set);
    return set;
}

/* set::find */
void fn_1_1E204(M737_TREENODE **result, M737_SET *set, void **value)
{
    M737_TREENODE *node = set->root;
    M737_TREENODE *lower = M737_SET_END(set);
    while (node) {
        if (!(node->key < (u32)*value)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M737_SET_END(set) || (u32)*value < lower->key) {
        *result = M737_SET_END(set);
    }
    else {
        *result = lower;
    }
}

M737_CHNODE *fn_1_1E2EC(M737_TREE *map, M737_CHNODE *parent, u8 left, u8 leftmost, void *pair)
{
    M737_CHNODE *node;
    if (map->size > (u32)-2) {
        fprintf(M737_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1802C(sizeof(M737_CHNODE));
    if (node == NULL) {
        fprintf(M737_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    fn_1_1FE04(&map->root, (M737_CHPAIR *)&node->ch, pair);
    M737_TreeLink(&map->size, &map->root, &map->leftmost, (M737_TREENODE *)parent, left, leftmost, (M737_TREENODE *)node);
    return node;
}

M737_TREENODE *fn_1_1E42C(M737_SET *set, M737_TREENODE *parent, u8 left, u8 leftmost, void **value)
{
    M737_TREENODE *node;
    if (set->size > (u32)-2) {
        fprintf(M737_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1802C(0x10);
    if (node == NULL) {
        fprintf(M737_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = (u32)*value;
    }
    M737_TreeLink(&set->size, &set->root, &set->leftmost, parent, left, leftmost, node);
    return node;
}

/* Copies a listener subtree. */
M737_TREENODE *fn_1_1E578(M737_SET *set, M737_TREENODE *src)
{
    M737_TREENODE *node = fn_1_1802C(0x10);
    if (node == NULL) {
        fprintf(M737_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    node->right = NULL;
    node->left = NULL;
    node->key = src->key;
    node->parentColor = (node->parentColor & ~1) | (src->parentColor & 1);
    if (src->left) {
        node->left = fn_1_1E578(set, src->left);
        M737_SET_PARENT(node->left, node);
    }
    if (src->right) {
        node->right = fn_1_1E578(set, src->right);
        M737_SET_PARENT(node->right, node);
    }
    return node;
}

void fn_1_1EC68(u32 *parentColor, u8 red)
{
    if (red) {
        *parentColor |= 1;
    }
    else {
        *parentColor &= ~1;
    }
}

void fn_1_1EC94(M737_TREENODE *node, u8 red)
{
    if (red) {
        node->parentColor |= 1;
    }
    else {
        node->parentColor &= ~1;
    }
}

u8 fn_1_1ECC0(M737_TREENODE *node)
{
    return (node->parentColor & 1) != 0;
}

void fn_1_1ECF0(u32 *parentColor, M737_TREENODE *parent)
{
    *parentColor = (u32)parent | (*parentColor & 1);
}

/* set::erase(iterator) */
void fn_1_1ED04(M737_SET *set, M737_TREENODE **it)
{
    M737_TREENODE *node = *it;
    if (*it == set->leftmost) {
        *it = M737_TreeNext(*it);
        set->leftmost = *it;
    }
    fn_1_1EE40(node, set->root);
    fn_1_1812C(node);
    set->size--;
}

/* Unlinks z from the tree whose root is given and restores the red-black rules. */
void fn_1_1EE40(M737_TREENODE *z, M737_TREENODE *root)
{
    M737_TREENODE *y = z;
    M737_TREENODE *x;
    M737_TREENODE *xParent;
    M737_TREENODE *w;
    M737_TREENODE *zParent;
    u32 color;

    if (y->left == NULL) {
        x = y->right;
    }
    else if (y->right == NULL) {
        x = y->left;
    }
    else {
        y = M737_TreeMin(y->right);
        x = y->right;
    }
    zParent = M737_TREE_PARENT(z);
    if (y != z) {
        M737_SET_PARENT(z->left, y);
        y->left = z->left;
        if (y != z->right) {
            xParent = M737_TREE_PARENT(y);
            if (x) {
                M737_SET_PARENT(x, xParent);
            }
            xParent->left = x;
            y->right = z->right;
            M737_SET_PARENT(z->right, y);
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
            M737_SET_PARENT(x, xParent);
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
    if (M737_TREE_RED(z)) {
        return;
    }
    while (x != root && (x == NULL || !M737_TREE_RED(x))) {
        if (x == xParent->left) {
            w = xParent->right;
            if (M737_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_17BB4(xParent, &root);
                w = xParent->right;
            }
            if ((w->left == NULL || !M737_TREE_RED(w->left)) && (w->right == NULL || !M737_TREE_RED(w->right))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M737_TREE_PARENT(xParent);
            }
            else {
                if (w->right == NULL || !M737_TREE_RED(w->right)) {
                    if (w->left) {
                        w->left->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_17AEC(w, &root);
                    w = xParent->right;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->right) {
                    w->right->parentColor &= ~1;
                }
                fn_1_17BB4(xParent, &root);
                break;
            }
        }
        else {
            w = xParent->left;
            if (M737_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_17AEC(xParent, &root);
                w = xParent->left;
            }
            if ((w->right == NULL || !M737_TREE_RED(w->right)) && (w->left == NULL || !M737_TREE_RED(w->left))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M737_TREE_PARENT(xParent);
            }
            else {
                if (w->left == NULL || !M737_TREE_RED(w->left)) {
                    if (w->right) {
                        w->right->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_17BB4(w, &root);
                    w = xParent->left;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->left) {
                    w->left->parentColor &= ~1;
                }
                fn_1_17AEC(xParent, &root);
                break;
            }
        }
    }
    if (x) {
        x->parentColor &= ~1;
    }
}

void *fn_1_1FC20(void *pair, s32 ch, M737_SET *set)
{
    M737_CHPAIR *p = pair;
    p->ch = ch;
    fn_1_1E0C0(&p->set, set);
    return p;
}

M737_SET *fn_1_1FC78(M737_SET *set, s16 del)
{
    if (set) {
        if (set && set->root) {
            fn_1_1DB24(set, set->root);
        }
        if (del > 0) {
            fn_1_1812C(set);
        }
    }
    return set;
}

void *fn_1_1FCFC(void *owner, s16 del)
{
    if (owner) {
        lbl_1_bss_C = NULL;
        if (del > 0) {
            fn_1_1812C(owner);
        }
    }
    return owner;
}

/* Frames to seconds. */
float fn_1_1FD58(float frames)
{
    return 0.016666666666666666 * frames;
}

void fn_1_1FD70(void *alloc) { }
void fn_1_1FD74(void *alloc) { }
void fn_1_1FD78(void *alloc) { }
void fn_1_1FD7C(void *alloc) { }
void fn_1_1FD80(void *alloc) { }

void fn_1_1FD84(void *alloc, void *ptr)
{
    fn_1_1812C(ptr);
}

void fn_1_1FDAC(void *alloc) { }

void fn_1_1FDB0(void *alloc, void *ptr)
{
    fn_1_1812C(ptr);
}

void fn_1_1FDD8(void *alloc, void *pair)
{
    fn_1_1BE9C(pair, -1);
}

void fn_1_1FE04(void *alloc, M737_CHPAIR *dst, M737_CHPAIR *src)
{
    if (dst) {
        fn_1_1FE58(dst, src);
    }
}

void *fn_1_1FE58(M737_CHPAIR *dst, M737_CHPAIR *src)
{
    dst->ch = src->ch;
    fn_1_1FEA4(&dst->set, &src->set);
    return dst;
}

M737_SET *fn_1_1FEA4(M737_SET *dst, M737_SET *src)
{
    fn_1_1E0C0(dst, src);
    return dst;
}

void fn_1_1FEE0(void *alloc, u32 *ptr, u32 *value)
{
    if (ptr) {
        *ptr = *value;
    }
}

void *fn_1_1FF14(void *alloc, u32 num)
{
    void *ptr = fn_1_1802C(num * 16);
    if (ptr == NULL) {
        fprintf(M737_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    return ptr;
}

void *fn_1_1FF78(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_20004(vec);
        if (vec->data) {
            fn_1_1812C(vec->data);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

void fn_1_20004(M737_VECTOR *vec)
{
    vec->size = 0;
}

/* vector::assign(first, last) into an empty vector */
void fn_1_20060(M737_VECTOR *vec, M737_EVENT *first, M737_EVENT *last, u8 *alloc)
{
    u32 num = last - first;
    if (num) {
        M737_EVENT *data;
        u32 i;
        if (num > 0x0FFFFFFF) {
            fprintf(M737_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_1802C(num * sizeof(M737_EVENT));
        if (data == NULL) {
            fprintf(M737_STDERR, "Memory allocation failure");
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

void fn_1_201E0(M737_VECTOR *vec, M737_EVENT *pos, s32 num, M737_EVENT *value)
{
    M737_VectorInsert(vec, pos, num, value, sizeof(M737_EVENT), 0x0FFFFFFF);
}

/* priority_queue::pop */
void fn_1_208E4(M737_EVQUEUE *queue)
{
    u8 comp = queue->comp;
    M737_EVENT *data = queue->events.data;
    fn_1_20C08(data, data + queue->events.size, &comp);
    queue->events.size--;
}

/* priority_queue::push */
void fn_1_20968(M737_EVQUEUE *queue, M737_EVENT *event)
{
    u8 comp;
    M737_EVENT *data;
    fn_1_201E0(&queue->events, (M737_EVENT *)queue->events.data + queue->events.size, 1, event);
    comp = queue->comp;
    data = queue->events.data;
    fn_1_20AE0(data, data + queue->events.size, &comp);
}

M737_EVQUEUE *fn_1_209FC(M737_EVQUEUE *queue, u8 *comp, M737_VECTOR *src)
{
    u8 alloc;
    u8 heapComp;
    M737_EVENT *data;
    queue->events.cap = 0;
    queue->events.size = 0;
    queue->events.data = NULL;
    data = src->data;
    fn_1_20060(&queue->events, data, data + src->size, &alloc);
    queue->comp = *comp;
    heapComp = queue->comp;
    data = queue->events.data;
    fn_1_20D2C(data, data + queue->events.size, &heapComp);
    return queue;
}

/* push_heap: the earliest time on top. */
void fn_1_20AE0(M737_EVENT *first, M737_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 hole;
    s32 parent;
    M737_EVENT value;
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
void fn_1_20C08(M737_EVENT *first, M737_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    M737_EVENT value;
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
        fn_1_20EB4(first, num, 0, &value, comp);
    }
}

/* make_heap */
void fn_1_20D2C(M737_EVENT *first, M737_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 parent;
    if (num < 2) {
        return;
    }
    for (parent = (num - 2) / 2;; parent--) {
        s32 child = 2 * parent + 2;
        M737_EVENT value;
        if (child == num || first[child].time > first[child - 1].time) {
            child--;
        }
        if (first[parent].time > first[child].time) {
            value = first[parent];
            first[parent] = first[child];
            fn_1_20EB4(first, num, child, &value, comp);
        }
        if (parent == 0) {
            break;
        }
    }
}

/* Sifts value down from hole. */
void fn_1_20EB4(M737_EVENT *first, s32 len, s32 hole, M737_EVENT *value, u8 *comp)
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

extern M737_GOBJMAN *lbl_1_bss_4; /* game.c */

void *lbl_1_data_AD0[4] = { NULL, NULL, fn_1_21D90, NULL };

void *fn_1_20FA0(void *a, void *b)
{
    return b;
}

void fn_1_20FA8(char *msg)
{
    fprintf(M737_STDERR, msg);
    fn_800F6464();
}

/* ---- Event dispatcher: a receiver that passes each event on to the handlers registered for
 * its first parameter (a std::multimap<s32, handler *>). Not in m702. ---- */

void *lbl_1_data_A88[4] = { NULL, NULL, fn_1_21078, fn_1_21220 };

M737_EVDISPATCH *fn_1_20FE4(M737_EVDISPATCH *disp, s32 ch)
{
    M737_TREE *tree;
    u8 comp;
    u8 alloc;

    fn_1_1C780(&disp->base);
    disp->base.vtbl = lbl_1_data_A88;
    tree = fn_1_1802C(sizeof(M737_TREE));
    if (tree != NULL) {
        tree = fn_1_21B04(tree, &comp, &alloc);
    }
    disp->handlers = tree;
    fn_1_1C888(&disp->base, ch);
    return disp;
}

static inline void M737_HandlersKill(M737_TREE *tree)
{
    if (tree != NULL) {
        if (tree != NULL && tree != NULL && tree->root != NULL) {
            fn_1_215C4(tree, tree->root);
        }
        fn_1_1812C(tree);
    }
}

M737_EVDISPATCH *fn_1_21078(M737_EVDISPATCH *disp, s16 del)
{
    M737_TREE *tree;
    M737_TREENODE *it;
    M737_TREENODE *end;
    M737_EVHANDLER *handler;

    if (disp != NULL) {
        disp->base.vtbl = lbl_1_data_A88;
        tree = disp->handlers;
        it = tree->leftmost;
        end = M737_TREE_END(tree);
        while (it != end) {
            handler = it->value;
            if (handler != NULL) {
                handler = ((M737_EVHANDLER *(*)(M737_EVHANDLER *, s16))handler->vtbl[2])(handler, 1);
            }
            fn_1_1D0F8(&it);
        }
        if (&disp->handlers != NULL) {
            M737_HandlersKill(disp->handlers);
        }
        fn_1_1C79C(&disp->base, 0);
        if (del > 0) {
            fn_1_1812C(disp);
        }
    }
    return disp;
}

/* Registers handler for events whose first parameter is key. */
void fn_1_211B8(M737_EVDISPATCH *disp, M737_EVHANDLER *handler, s32 key)
{
    M737_TREEPAIR pair;
    M737_TREENODE *result;

    pair.key = key;
    pair.value = handler;
    fn_1_21A30(&result, disp->handlers, &pair);
}

void fn_1_21220(M737_EVDISPATCH *disp, M737_EVMSG *msg)
{
    M737_TREE *tree = disp->handlers;
    M737_TREENODE *it;
    M737_TREENODE *last;
    M737_EVHANDLER *handler;

    fn_1_21494(&it, tree, &msg->p1);
    fn_1_2152C(&last, tree, &msg->p1);
    while (it != last) {
        handler = it->value;
        ((void (*)(M737_EVHANDLER *, M737_EVMSG *))handler->vtbl[3])(handler, msg);
        fn_1_1D0F8(&it);
    }
}

M737_TREE **fn_1_212C8(M737_TREE **owner, s16 del)
{
    if (owner != NULL) {
        M737_HandlersKill(*owner);
        if (del > 0) {
            fn_1_1812C(owner);
        }
    }
    return owner;
}

M737_TREE *fn_1_21368(M737_TREE *tree, s16 del)
{
    if (tree != NULL) {
        if (tree != NULL && tree->root != NULL) {
            fn_1_215C4(tree, tree->root);
        }
        if (del > 0) {
            fn_1_1812C(tree);
        }
    }
    return tree;
}

void fn_1_213EC(void *alloc, M737_TREENODE *node)
{
    fn_1_1812C(node);
}

void fn_1_21414(void *alloc, M737_TREEPAIR *pair) { }

M737_TREE *fn_1_21418(M737_TREE *tree, s16 del)
{
    if (tree != NULL) {
        if (tree->root != NULL) {
            fn_1_215C4(tree, tree->root);
        }
        if (del > 0) {
            fn_1_1812C(tree);
        }
    }
    return tree;
}

/* lower_bound */
M737_TREENODE **fn_1_21494(M737_TREENODE **result, M737_TREE *tree, s32 *key)
{
    M737_TREENODE *node = tree->root;
    M737_TREENODE *lower = M737_TREE_END(tree);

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
M737_TREENODE **fn_1_2152C(M737_TREENODE **result, M737_TREE *tree, s32 *key)
{
    M737_TREENODE *node = tree->root;
    M737_TREENODE *upper = M737_TREE_END(tree);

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
void fn_1_215C4(M737_TREE *tree, M737_TREENODE *node)
{
    if (node->left != NULL) {
        fn_1_215C4(tree, node->left);
    }
    if (node->right != NULL) {
        fn_1_215C4(tree, node->right);
    }
    fn_1_21414(fn_1_21A2C(tree), (M737_TREEPAIR *)&node->key);
    fn_1_213EC(fn_1_21A24(tree), node);
}

void *fn_1_21A24(M737_TREE *tree)
{
    return &tree->root;
}

void *fn_1_21A2C(M737_TREE *tree)
{
    return tree;
}

/* insert (equal keys allowed) */
M737_TREENODE **fn_1_21A30(M737_TREENODE **result, M737_TREE *tree, M737_TREEPAIR *pair)
{
    M737_TREENODE *parent = M737_TREE_END(tree);
    M737_TREENODE *node = tree->root;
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
    *result = fn_1_21B44(tree, parent, left, leftmost, pair);
    return result;
}

M737_TREE *fn_1_21B04(M737_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M737_TREE_END(tree);
    return tree;
}

M737_TREENODE *fn_1_21B44(M737_TREE *tree, M737_TREENODE *parent, u8 left, u8 leftmost, M737_TREEPAIR *pair)
{
    M737_TREENODE *node;

    if (tree->size > (u32)-2) {
        fprintf(M737_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1802C(sizeof(M737_TREENODE));
    if (node == NULL) {
        fprintf(M737_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M737_TreeLink(&tree->size, &tree->root, &tree->leftmost, parent, left, leftmost, node);
    return node;
}

void fn_1_21CAC(void *alloc) { }

void fn_1_21CB0(void *alloc) { }

/* CEventListener: a list node in the game object manager under its event id. */
M737_LISTENER *fn_1_21CB4(M737_LISTENER *obj, s32 eventId)
{
    fn_1_24354(&obj->node);
    obj->vtbl = lbl_1_data_AD0;
    obj->eventId = eventId;
    fn_1_22138(lbl_1_bss_4, obj);
    return obj;
}

M737_LISTENER *fn_1_21D38(M737_LISTENER *obj, s16 del)
{
    if (obj) {
        fn_1_24360(&obj->node, 0);
        if (del > 0) {
            fn_1_1812C(obj);
        }
    }
    return obj;
}

M737_LISTENER *fn_1_21D90(M737_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_AD0;
        if (obj) {
            fn_1_24360(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_1812C(obj);
        }
    }
    return obj;
}

M737_GOBJMAN *fn_1_21DFC(M737_GOBJMAN *man)
{
    u8 comp[6];
    lbl_1_bss_4 = man;
    fn_1_235F0(&man->lists, &comp[4], &comp[5]);
    fn_1_23BF0(&man->pre, &comp[2], &comp[3]);
    fn_1_23BF0(&man->post, &comp[0], &comp[1]);
    return man;
}

M737_TREE *fn_1_21E88(M737_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_23630(map, map->root);
        }
        if (del > 0) {
            fn_1_1812C(map);
        }
    }
    return map;
}

/* Deletes every object still registered, then the lists and the hooks. */
M737_GOBJMAN *fn_1_21F0C(M737_GOBJMAN *man, s16 del)
{
    if (man) {
        M737_TREENODE *it = man->lists.leftmost;
        M737_TREENODE *end = M737_TREE_END(&man->lists);
        while (it != end) {
            M737_LINKNODE *head = it->value;
            M737_LINKNODE *head2;
            while (!(head->next == head && head->next == head->prev)) {
                M737_LISTENER *obj = (M737_LISTENER *)head->prev;
                if (obj) {
                    ((void *(*)(M737_LISTENER *, s16))obj->vtbl[2])(obj, 1);
                }
            }
            head2 = it->value;
            if (head2) {
                fn_1_24360(head2, 0);
                fn_1_1812C(head2);
            }
            fn_1_1D0F8(&it);
        }
        if (&man->post && &man->post && man->post.root) {
            fn_1_23630(&man->post, man->post.root);
        }
        if (&man->pre && &man->pre && man->pre.root) {
            fn_1_23630(&man->pre, man->pre.root);
        }
        if (man && man && man->lists.root) {
            fn_1_23030(&man->lists, man->lists.root);
        }
        if (man) {
            lbl_1_bss_4 = NULL;
        }
        if (del > 0) {
            fn_1_1812C(man);
        }
    }
    return man;
}

/* Adds obj to the list of its event id, making the list the first time. */
void fn_1_22138(M737_GOBJMAN *man, M737_LISTENER *obj)
{
    M737_TREENODE *it;
    s32 id = obj->eventId;
    fn_1_22BAC(&it, &man->lists, &id);
    if (it == M737_TREE_END(&man->lists)) {
        M737_LINKNODE *head = fn_1_1802C(sizeof(M737_LINKNODE));
        M737_TREEPAIR pair;
        M737_INSRESULT result;
        if (head) {
            fn_1_24354(head);
        }
        pair.key = obj->eventId;
        pair.value = head;
        fn_1_2349C(&result, &man->lists, &pair);
        it = result.node;
    }
    fn_1_24418(&obj->node, it->value);
}

void fn_1_22220(M737_LINKNODE *node)
{
    M737_LISTENER *obj = (M737_LISTENER *)node;
    ((void (*)(M737_LISTENER *))obj->vtbl[3])(obj);
}

/* Runs one event id: its pre hook, every object's update, its post hook. */
void fn_1_22254(M737_GOBJMAN *man, M737_TREEPAIR *pair)
{
    s32 id = pair->key;
    M737_TREENODE *it;
    if (fn_1_2280C(id)) {
        fn_1_22F24(&it, &man->pre, &id);
        if (it != M737_TREE_END(&man->pre)) {
            ((void (*)(void))fn_1_22CB8(&man->pre, &id)->value)();
        }
        fn_1_24098(pair->value, fn_1_22220);
        fn_1_22F24(&it, &man->post, &id);
        if (it != M737_TREE_END(&man->post)) {
            ((void (*)(void))fn_1_22CB8(&man->post, &id)->value)();
        }
    }
}

/* Runs every event id in order. */
void fn_1_223C0(void)
{
    M737_GOBJMAN *man = lbl_1_bss_4;
    M737_TREENODE *it = man->lists.leftmost;
    M737_TREENODE *end = M737_TREE_END(&man->lists);
    while (it != end) {
        fn_1_22254(man, (M737_TREEPAIR *)&it->key);
        fn_1_1D0F8(&it);
    }
}

static inline void M737_HookSet(M737_TREE *map, s32 id, void (*func)(void))
{
    if (func == NULL) {
        fn_1_22DE0(map, &id);
    }
    else {
        M737_TREENODE *it;
        fn_1_22F24(&it, map, &id);
        if (it == M737_TREE_END(map)) {
            M737_TREEPAIR pair;
            M737_INSRESULT result;
            pair.key = id;
            pair.value = func;
            fn_1_23A9C(&result, map, &pair);
        }
        else {
            fn_1_22CB8(map, &id)->value = func;
        }
    }
}

void fn_1_22570(s32 id, void (*func)(void))
{
    M737_HookSet(&lbl_1_bss_4->pre, id, func);
}

void fn_1_22678(s32 id, void (*func)(void))
{
    M737_HookSet(&lbl_1_bss_4->post, id, func);
}

static inline M737_LINKNODE *M737_ListGet(s32 id)
{
    M737_GOBJMAN *man = lbl_1_bss_4;
    M737_TREENODE *it;
    fn_1_22BAC(&it, &man->lists, &id);
    if (it == M737_TREE_END(&man->lists)) {
        return NULL;
    }
    return it->value;
}

M737_LINKNODE *fn_1_22780(s32 id)
{
    return M737_ListGet(id);
}

/* Number of objects with the event id. */
s32 fn_1_2280C(s32 id)
{
    M737_LINKNODE *head = M737_ListGet(id);
    M737_LINKNODE *node;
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
void fn_1_22900(s32 id, M737_VECTOR *out)
{
    M737_LINKNODE *head;
    M737_LINKNODE *node;
    out->size = 0;
    head = M737_ListGet(id);
    if (head) {
        for (node = head->next; node != head; node = node->next) {
            fn_1_54BC(out, (u32 *)out->data + out->size, 1, (u32 *)&node);
        }
    }
}

M737_TREE *fn_1_22A30(M737_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_23630(map, map->root);
        }
        if (del > 0) {
            fn_1_1812C(map);
        }
    }
    return map;
}

M737_TREE *fn_1_22AAC(M737_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_23030(map, map->root);
        }
        if (del > 0) {
            fn_1_1812C(map);
        }
    }
    return map;
}

M737_TREE *fn_1_22B30(M737_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_23030(map, map->root);
        }
        if (del > 0) {
            fn_1_1812C(map);
        }
    }
    return map;
}

/* map<s32, ...>::find */
static inline void M737_MapFindS32(M737_TREENODE **result, M737_TREE *map, s32 *key)
{
    M737_TREENODE *node = map->root;
    M737_TREENODE *lower = M737_TREE_END(map);
    while (node) {
        if (!((s32)node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M737_TREE_END(map) || *key < (s32)lower->key) {
        *result = M737_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* map<s32, ...>::insert: the parent for a new key, or the node holding it. */
static inline M737_TREENODE *M737_MapInsertPosS32(M737_TREE *map, s32 key, M737_TREENODE **parentp, u8 *leftp, u8 *leftmostp)
{
    M737_TREENODE *found = NULL;
    M737_TREENODE *parent = M737_TREE_END(map);
    M737_TREENODE *node = map->root;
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

void fn_1_22BAC(M737_TREENODE **result, M737_TREE *map, s32 *key)
{
    M737_MapFindS32(result, map, key);
}

/* operator[] */
M737_TREEPAIR *fn_1_22CB8(M737_TREE *map, s32 *key)
{
    M737_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M737_TREENODE *found = M737_MapInsertPosS32(map, *key, &parent, &left, &leftmost);
    if (found == NULL) {
        M737_TREEPAIR pair;
        pair.key = *key;
        pair.value = NULL;
        return (M737_TREEPAIR *)&fn_1_23D98(map, parent, left, leftmost, &pair)->key;
    }
    return (M737_TREEPAIR *)&found->key;
}

/* erase(key) */
u8 fn_1_22DE0(M737_TREE *map, s32 *key)
{
    M737_TREENODE *it;
    M737_MapFindS32(&it, map, key);
    if (it == M737_TREE_END(map)) {
        return 0;
    }
    fn_1_23F00(map, &it);
    return 1;
}

void fn_1_22F24(M737_TREENODE **result, M737_TREE *map, s32 *key)
{
    M737_MapFindS32(result, map, key);
}

void fn_1_23030(M737_TREE *map, M737_TREENODE *node)
{
    if (node->left) {
        fn_1_23030(map, node->left);
    }
    if (node->right) {
        fn_1_23030(map, node->right);
    }
    fn_1_1812C(node);
}

void *fn_1_23490(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_23498(void *tree)
{
    return tree;
}

void fn_1_2349C(M737_INSRESULT *result, M737_TREE *map, M737_TREEPAIR *pair)
{
    M737_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M737_TREENODE *found = M737_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_23C30(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_235F0(M737_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M737_TREE_END(map);
}

void fn_1_23630(M737_TREE *map, M737_TREENODE *node)
{
    if (node->left) {
        fn_1_23630(map, node->left);
    }
    if (node->right) {
        fn_1_23630(map, node->right);
    }
    fn_1_1812C(node);
}

void *fn_1_23A90(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_23A98(void *tree)
{
    return tree;
}

void fn_1_23A9C(M737_INSRESULT *result, M737_TREE *map, M737_TREEPAIR *pair)
{
    M737_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M737_TREENODE *found = M737_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_23D98(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_23BF0(M737_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M737_TREE_END(map);
}

static inline M737_TREENODE *M737_MapNodeNew(M737_TREE *map, M737_TREENODE *parent, u8 left, u8 leftmost, M737_TREEPAIR *pair)
{
    M737_TREENODE *node;
    if (map->size > (u32)-2) {
        fprintf(M737_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1802C(sizeof(M737_TREENODE));
    if (node == NULL) {
        fprintf(M737_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M737_TreeLink(&map->size, &map->root, &map->leftmost, parent, left, leftmost, node);
    return node;
}

M737_TREENODE *fn_1_23C30(M737_TREE *map, M737_TREENODE *parent, u8 left, u8 leftmost, M737_TREEPAIR *pair)
{
    return M737_MapNodeNew(map, parent, left, leftmost, pair);
}

M737_TREENODE *fn_1_23D98(M737_TREE *map, M737_TREENODE *parent, u8 left, u8 leftmost, M737_TREEPAIR *pair)
{
    return M737_MapNodeNew(map, parent, left, leftmost, pair);
}

/* erase(iterator) */
void fn_1_23F00(M737_TREE *map, M737_TREENODE **it)
{
    M737_TREENODE *node = *it;
    if (*it == map->leftmost) {
        *it = M737_TreeNext(*it);
        map->leftmost = *it;
    }
    fn_1_1EE40(node, map->root);
    fn_1_1812C(node);
    map->size--;
}

void *fn_1_2403C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_4 = NULL;
        if (del > 0) {
            fn_1_1812C(obj);
        }
    }
    return obj;
}

/* Calls func on every node; each node is moved back to the list first, so func may unlink it. */
void fn_1_24098(M737_LINKNODE *list, void (*func)(M737_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M737_LINKNODE tmp;
        fn_1_24354(&tmp);
        fn_1_24448(list, &tmp);
        while (!(tmp.next == &tmp && tmp.next == tmp.prev)) {
            M737_LINKNODE *node = tmp.next;
            fn_1_243C4(node);
            fn_1_24418(node, list);
            func(node);
        }
        fn_1_24360(&tmp, 0);
    }
}

M737_LINKNODE *fn_1_24188(M737_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_24360(node, 0);
        if (del > 0) {
            fn_1_1812C(node);
        }
    }
    return node;
}

void fn_1_241E0(void *alloc) { }
void fn_1_241E4(void *alloc) { }
void fn_1_241E8(void *alloc) { }
void fn_1_241EC(void *alloc) { }

void fn_1_241F0(void *alloc, void *ptr)
{
    fn_1_1812C(ptr);
}

void fn_1_24218(void *alloc) { }

void fn_1_2421C(void *alloc, void *ptr)
{
    fn_1_1812C(ptr);
}

void fn_1_24244(void *alloc) { }

M737_HOOKOBJ *fn_1_2429C(M737_HOOKOBJ *obj, s16 del);
void *lbl_1_data_B48[4] = { NULL, NULL, fn_1_2429C, NULL };

/* from m777DLL/lib:fn_1_1AAE0 */
M737_HOOKOBJ *fn_1_24248(M737_HOOKOBJ *obj)
{
    fn_1_25A68(&obj->model, fn_1_24310);
    obj->vtbl = lbl_1_data_B48;
    fn_1_26370(&obj->model, obj);
    return obj;
}

/* from m777DLL/lib:fn_1_1AB34 */
M737_HOOKOBJ *fn_1_2429C(M737_HOOKOBJ *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_B48;
        if (obj && obj) {
            fn_1_25DE8(&obj->model, -1);
        }
        if (del > 0) {
            fn_1_1812C(obj);
        }
    }
    return obj;
}

/* from m777DLL/lib:fn_1_1ABA8 */
void fn_1_24310(HU3D_MODEL *model, Mtx *mtx)
{
    M737_HOOKOBJ *obj = model->hookData;
    ((void (*)(M737_HOOKOBJ *, Mtx *))obj->vtbl[3])(obj, mtx);
}

void fn_1_24354(M737_LINKNODE *node)
{
    node->next = node;
    node->prev = node;
}

M737_LINKNODE *fn_1_24360(M737_LINKNODE *node, s16 del)
{
    if (node) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        if (del > 0) {
            fn_1_1812C(node);
        }
    }
    return node;
}

void fn_1_243C4(M737_LINKNODE *node)
{
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = node;
    node->prev = node;
}

/* Links node right after head. */
void fn_1_243E8(M737_LINKNODE *node, M737_LINKNODE *head)
{
    node->prev = head;
    node->next = head->next;
    head->next->prev = node;
    head->next = node;
}

/* Links node right before head (the end of the list). */
void fn_1_24418(M737_LINKNODE *node, M737_LINKNODE *head)
{
    node->next = head;
    node->prev = head->prev;
    head->prev->next = node;
    head->prev = node;
}

/* Moves every node of src to the end of dst. */
void fn_1_24448(M737_LINKNODE *src, M737_LINKNODE *dst)
{
    if (!(src->next == src && src->next == src->prev)) {
        M737_LINKNODE *first = src->next;
        M737_LINKNODE *last = src->prev;
        src->next = src;
        src->prev = src;
        first->prev = dst->prev;
        last->next = dst;
        dst->prev->next = first;
        dst->prev = last;
    }
}

/* list::sort(comp) */
void fn_1_244D0(M737_LINKNODE *list, u8 (*comp)(M737_LINKNODE *, M737_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M737_LINKNODE *node;
        M737_LINKNODE *prev;
        list->prev->next = NULL;
        node = fn_1_24588(comp, list->next);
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
M737_LINKNODE *fn_1_24588(u8 (*comp)(M737_LINKNODE *, M737_LINKNODE *), M737_LINKNODE *list)
{
    M737_LINKNODE *second;
    if (list == NULL) {
        return NULL;
    }
    if (list->next == NULL) {
        return list;
    }
    second = fn_1_24C30(&list);
    list = fn_1_24588(comp, list);
    second = fn_1_24588(comp, second);
    return fn_1_24C84(comp, list, second);
}

/* Splits the chain in half and returns the second half. */
M737_LINKNODE *fn_1_24C30(M737_LINKNODE **list)
{
    M737_LINKNODE *fast = *list;
    M737_LINKNODE *second;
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

M737_LINKNODE *fn_1_24C84(u8 (*comp)(M737_LINKNODE *, M737_LINKNODE *), M737_LINKNODE *a, M737_LINKNODE *b)
{
    M737_LINKNODE head;
    M737_LINKNODE *tail = &head;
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

extern M737_MGCORE *lbl_1_bss_30; /* game.c */
u8 lbl_1_bss_A4;
u8 lbl_1_bss_A5;
s32 lbl_1_bss_9C;

void *lbl_1_data_B58[6] = { NULL, NULL, fn_1_24DB4, NULL, fn_1_25868, NULL };

#define M737_GW_MGNO (*(u16 *)((u8 *)&GwSystem + 0x40))

M737_MGCORE *fn_1_24D30(M737_MGCORE *core)
{
    s32 i;
    lbl_1_bss_30 = core;
    core->vtbl = lbl_1_data_B58;
    core->timer = 0;
    core->retVal = 1;
    fn_1_2C6A8();
    for (i = 0; i < 8; i++) {
        core->players[i] = -1;
    }
    return core;
}

/* On a minigame that is not a 1-player one, the players listed as winners get unk32 = 10. */
M737_MGCORE *fn_1_24DB4(M737_MGCORE *core, s16 del)
{
    if (core) {
        core->vtbl = lbl_1_data_B58;
        if (MgDataTbl[M737_GW_MGNO].type != 3) {
            M737_MGCORE *cur = lbl_1_bss_30;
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
            fn_1_1812C(core);
        }
    }
    return core;
}

void fn_1_24EBC(M737_MGCORE *core, s32 objMax, s32 prio)
{
    OMOBJMAN *objman = omInitObjMan(objMax, prio);
    omGameSysInit(objman);
    ((void (*)(M737_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_24FBC);
}

void fn_1_24F40(M737_MGCORE *core)
{
    OMOBJMAN *objman = MgActorObjectSetup();
    ((void (*)(M737_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_24FBC);
}

/* Leave the music playing on exit. */
void fn_1_24FA8(void)
{
    lbl_1_bss_A5 = 1;
}

void fn_1_24FBC(OMOBJ *obj)
{
    if (omSysExitReq && !WipeCheckEnd()) {
        fn_1_25678();
        if (!lbl_1_bss_A5) {
            HuAudFadeOut(1000);
        }
        obj->objFunc = fn_1_250CC;
    }
    else {
        fn_1_25060(lbl_1_bss_30);
    }
}

static inline u8 M737_CoreUpdate(M737_MGCORE *core)
{
    u8 done;
    ((void (*)(M737_MGCORE *))core->vtbl[4])(core);
    done = FALSE;
    if (core->timer > 0 && --core->timer == 0) {
        done = TRUE;
    }
    return done;
}

u8 fn_1_25060(M737_MGCORE *core)
{
    return M737_CoreUpdate(core);
}

void fn_1_250CC(OMOBJ *obj)
{
    M737_MGCORE *core = lbl_1_bss_30;
    if (WipeCheckEnd()) {
        M737_CoreUpdate(core);
    }
    else {
        s32 ret;
        ((void (*)(M737_MGCORE *))core->vtbl[5])(core);
        if (core) {
            ((void *(*)(M737_MGCORE *, s16))core->vtbl[2])(core, 1);
        }
        CharModelKill(-1);
        if (!lbl_1_bss_A4) {
            ret = 1;
        }
        else {
            ret = core->retVal;
        }
        omOvlReturnEx(ret, 1);
    }
}

/* Adds a winner. */
void fn_1_251C8(s32 player)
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

BOOL fn_1_2523C(s32 player)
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

void fn_1_252B0(void)
{
    M737_MGCORE *core = lbl_1_bss_30;
    core->gmesId = GMesCreate(2, 0);
}

void fn_1_25310(void)
{
    M737_MGCORE *core = lbl_1_bss_30;
    core->gmesId = GMesCreate(2, 1);
}

u8 fn_1_25370(void)
{
    M737_MGCORE *core = lbl_1_bss_30;
    u8 done = FALSE;
    if (!GMesStatGet(-1) && core->timer == 0) {
        done = TRUE;
    }
    return done;
}

/* Shows the winners, sorted by team then by player. */
void fn_1_253EC(void)
{
    M737_MGCORE *core = lbl_1_bss_30;
    s32 *players;
    s32 num;
    s32 i;
    s32 j;
    s32 charNo[8];
    core->timer = lbl_1_bss_9C;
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

void fn_1_255CC(s32 mes)
{
    if (!_CheckFlag(0x10010)) {
        M737_MGCORE *core = lbl_1_bss_30;
        core->gmesId = GMesCreate(14, mes);
        HuAudJinglePlay(0x67);
    }
}

void fn_1_2564C(void)
{
    WipeCreate(1, 5, 60);
}

void fn_1_25678(void)
{
    WipeCreate(2, 0, 60);
}

void fn_1_256A4(void)
{
    lbl_1_bss_A4 = 1;
    omSysExitReq = 1;
}

void fn_1_256C8(void) { }

/* Fades out to black and waits on the thread. */
void fn_1_256CC(M737_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0, 60);
    while (WipeCheckEnd()) {
        fn_1_2C87C(thread, 0);
    }
}

void fn_1_2572C(M737_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(1, 5, 60);
    while (WipeCheckEnd()) {
        fn_1_2C87C(thread, 0);
    }
}

void *fn_1_2578C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_30 = NULL;
        if (del > 0) {
            fn_1_1812C(obj);
        }
    }
    return obj;
}

s32 lbl_1_bss_98;
s32 lbl_1_bss_A0;

void fn_1_257E8(void)
{
    lbl_1_bss_98 = fn_1_6280(2);
    lbl_1_bss_9C = fn_1_626C(3.5);
    lbl_1_bss_A0 = fn_1_626C(3.5);
}

void fn_1_25868(M737_MGCORE *core) { }

u8 lbl_1_bss_A8;
u8 lbl_1_bss_A9;

/* Applies the global model attributes (no shadow, no fog) to a new model. */
static inline void M737_ModelAttrInit(M737_MODEL *model)
{
    if (lbl_1_bss_A8) {
        fn_1_25E30(model, 0x4000);
    }
    if (lbl_1_bss_A9) {
        fn_1_25E30(model, 0x40000040);
        fn_1_25E30(model, 0x40000001);
    }
}

void fn_1_2586C(M737_MODEL *model)
{
    M737_ModelAttrInit(model);
}

M737_MODEL *fn_1_258E8(M737_MODEL *model, void *data)
{
    model->id = Hu3DModelCreate(data);
    M737_ModelAttrInit(model);
    return model;
}

M737_MODEL *fn_1_25984(M737_MODEL *model, u32 dataNum)
{
    model->id = -1;
    fn_1_259C8(model, dataNum);
    return model;
}

void fn_1_259C8(M737_MODEL *model, u32 dataNum)
{
    fn_1_25DE8(model, Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, 2)));
    M737_ModelAttrInit(model);
}

M737_MODEL *fn_1_25A68(M737_MODEL *model, HU3D_MODEL_HOOK func)
{
    model->id = Hu3DHookFuncCreate(func);
    M737_ModelAttrInit(model);
    return model;
}

/* Character model flag by model type. */
s32 fn_1_25B04(s32 type)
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

M737_MODEL *fn_1_25B70(M737_MODEL *model, s32 charNo, s32 type)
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
    M737_ModelAttrInit(model);
    return model;
}

M737_MODEL *fn_1_25C84(M737_MODEL *model, M737_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M737_ModelAttrInit(model);
    return model;
}

M737_MODEL *fn_1_25D34(M737_MODEL *model, M737_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M737_ModelAttrInit(model);
    return model;
}

void fn_1_25DE8(M737_MODEL *model, s16 id)
{
    if (model->id >= 0) {
        Hu3DModelKill(model->id);
    }
    model->id = id;
}

void fn_1_25E30(M737_MODEL *model, u32 attr)
{
    Hu3DModelAttrSet(model->id, attr);
}

void fn_1_25E68(M737_MODEL *model, u32 attr)
{
    Hu3DModelAttrReset(model->id, attr);
}

u32 fn_1_25EA0(M737_MODEL *model)
{
    return Hu3DModelAttrGet(model->id);
}

void fn_1_25ED4(M737_MODEL *model, M737_XFORMOBJ *obj)
{
    s16 id = model->id;
    Hu3DModelPosSet(id, obj->pos.x, obj->pos.y, obj->pos.z);
    Hu3DModelRotSet(id, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(id, obj->scale.x, obj->scale.y, obj->scale.z);
}

void fn_1_25F50(M737_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosSet(model->id, pos->x, pos->y, pos->z);
}

void fn_1_25F98(M737_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosGet(model->id, pos);
}

void fn_1_25FE0(M737_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotSet(model->id, rot->x, rot->y, rot->z);
}

void fn_1_26028(M737_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotGet(model->id, rot);
}

void fn_1_26070(M737_MODEL *model, float rotY)
{
    Hu3DModelRotSet(model->id, 0.0f, rotY, 0.0f);
}

float fn_1_260C0(M737_MODEL *model)
{
    HuVecF rot;
    Hu3DModelRotGet(model->id, &rot);
    return rot.y;
}

void fn_1_260FC(M737_MODEL *model, HuVecF *scale)
{
    Hu3DModelScaleSet(model->id, scale->x, scale->y, scale->z);
}

void fn_1_26144(M737_MODEL *model, float scale)
{
    Hu3DModelScaleSet(model->id, scale, scale, scale);
}

void fn_1_2618C(M737_MODEL *model, float tpLvl)
{
    Hu3DModelTPLvlSet(model->id, tpLvl);
}

void fn_1_261C4(M737_MODEL *model, s16 layer)
{
    Hu3DModelLayerSet(model->id, layer);
}

void fn_1_261FC(M737_MODEL *model, u16 camBit)
{
    Hu3DModelCameraSet(model->id, camBit);
}

u8 fn_1_26234(M737_MODEL *model, u16 camBit)
{
    return Hu3DModelCameraInfoSet(model->id, camBit) != 0;
}

s16 fn_1_26280(M737_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color)
{
    s16 lightId = Hu3DModelLightIdGet(model->id, objName);
    return Hu3DGLightParamGet(lightId, pos, dir, color);
}

void fn_1_262E8(M737_MODEL *model, u8 dynamic)
{
    Hu3DModelLightInfoSet(model->id, !dynamic);
}

void fn_1_2632C(M737_MODEL *model, HuVecF *amb)
{
    HU3D_MODEL *data = &Hu3DData[model->id];
    data->ambR = amb->x;
    data->ambG = amb->y;
    data->ambB = amb->z;
}

void fn_1_26370(M737_MODEL *model, void *hookData)
{
    Hu3DData[model->id].hookData = hookData;
}

MtxPtr fn_1_26390(M737_MODEL *model)
{
    return Hu3DData[model->id].mtx;
}

void fn_1_263B0(M737_MODEL *model, Mtx mtx)
{
    MtxPtr src = Hu3DData[model->id].mtx;
    PSMTXCopy(mtx, src);
}

void fn_1_26418(M737_MODEL *model, char *objName, Mtx mtx)
{
    Hu3DModelObjMtxGet(model->id, objName, mtx);
}

HSF_OBJECT *fn_1_2645C(M737_MODEL *model, char *objName)
{
    return Hu3DModelObjPtrGet(model->id, objName);
}

static inline void M737_ModelObjNames(M737_MODEL *model, M737_VECTOR *out)
{
    out->size = 0;
    if (model->id >= 0) {
        HSF_DATA *hsf = Hu3DData[model->id].hsf;
        HSF_OBJECT *obj = hsf->object;
        s32 i;
        for (i = 0; i < hsf->objectNum; i++, obj++) {
            fn_1_54BC(out, (u32 *)out->data + out->size, 1, (u32 *)obj);
        }
    }
}

/* Lists the names of the model's objects. */
void fn_1_264A8(M737_MODEL *model, M737_VECTOR *out)
{
    M737_ModelObjNames(model, out);
}

/* Lists the names of the model's objects but one. */
void fn_1_26554(M737_MODEL *model, M737_VECTOR *out, char *exclude)
{
    M737_VECTOR names;
    names.cap = 0;
    names.size = 0;
    names.data = NULL;
    fn_1_1AAAC(&names, 1, &exclude);
    fn_1_2670C(model, out, &names);
    if (names.data) {
        fn_1_1812C(names.data);
    }
}

M737_VECTOR *fn_1_265EC(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1812C(vec->data);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

M737_VECTOR *fn_1_26680(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1812C(vec->data);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* Lists the names of the model's objects that are not in exclude. */
void fn_1_2670C(M737_MODEL *model, M737_VECTOR *out, M737_VECTOR *exclude)
{
    u32 i;
    M737_ModelObjNames(model, out);
    if (out->size && exclude->size) {
        for (i = 0; i < exclude->size; i++) {
            char **it;
            for (it = out->data; it != (char **)out->data + out->size; it++) {
                if (strcmp(((char **)exclude->data)[i], *it) == 0) {
                    it = fn_1_27494(out, it) - 1;
                }
            }
        }
    }
}

void fn_1_26888(M737_MODEL *model)
{
    Hu3DModelShadowSet(model->id);
}

#define M737_OBJ_SCALE(obj) ((HuVecF *)((u8 *)(obj) + 0x34))

void fn_1_268B8(M737_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData |= 0x400;
}

void fn_1_2691C(M737_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x400;
}

void fn_1_26980(M737_MODEL *model)
{
    Hu3DModelShadowReset(model->id);
}

void fn_1_269B0(M737_MODEL *model)
{
    Hu3DModelShadowMapSet(model->id);
}

void fn_1_269E0(M737_MODEL *model, char *objName)
{
    Hu3DModelShadowMapObjSet(model->id, objName);
}

void fn_1_26A18(M737_MODEL *model)
{
    Hu3DModelShadowMapReset(model->id);
}

void fn_1_26A48(M737_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x8;
}

void fn_1_26AAC(M737_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags |= 0x400;
}

void fn_1_26B0C(M737_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags &= ~0x400;
}

/* Hides an object (flag 0x400 and scale 0). */
void fn_1_26B6C(M737_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags |= 0x400;
    scale = M737_OBJ_SCALE(obj);
    scale->x = 0.0f;
    scale->y = 0.0f;
    scale->z = 0.0f;
}

void fn_1_26C00(M737_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags &= ~0x400;
    scale = M737_OBJ_SCALE(obj);
    scale->x = 1.0f;
    scale->y = 1.0f;
    scale->z = 1.0f;
}

void fn_1_26C94(M737_MODEL *model, char *objName, HuVecF *pos)
{
    Hu3DModelObjPosGet(model->id, objName, pos);
}

void fn_1_26CE4(M737_MODEL *model, float time)
{
    Hu3DMotionTimeSet(model->id, time);
}

void fn_1_26D1C(M737_MODEL *model, float time)
{
    Hu3DMotionOverlayTimeSet(model->id, time);
}

void fn_1_26D54(M737_MODEL *model, float time)
{
    Hu3DMotionShapeTimeSet(model->id, time);
}

void fn_1_26D8C(M737_MODEL *model, float start, float end)
{
    if (Hu3DMotionShiftIDGet(model->id) < 0) {
        Hu3DMotionStartEndSet(model->id, start, end);
    }
    else {
        Hu3DMotionShiftStartEndSet(model->id, start, end);
    }
}

float fn_1_26E04(M737_MODEL *model)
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

float fn_1_26E88(M737_MODEL *model)
{
    return Hu3DMotionOverlayTimeGet(model->id);
}

float fn_1_26EBC(M737_MODEL *model)
{
    return Hu3DMotionShapeTimeGet(model->id);
}

float fn_1_26EF0(M737_MODEL *model)
{
    return Hu3DMotionMaxTimeGet(model->id);
}

float fn_1_26F24(M737_MODEL *model)
{
    return Hu3DMotionOverlayMaxTimeGet(model->id);
}

float fn_1_26F58(M737_MODEL *model)
{
    return Hu3DMotionShapeMaxTimeGet(model->id);
}

/* Motion speed, in frames per frame or (perSecond) frames per second. */
void fn_1_26F8C(M737_MODEL *model, float speed, u8 perSecond)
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

void fn_1_27094(M737_MODEL *model, float speed, u8 perSecond)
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

BOOL fn_1_27134(M737_MODEL *model)
{
    BOOL end = FALSE;
    if (Hu3DMotionShiftIDGet(model->id) < 0 && Hu3DMotionEndCheck(model->id)) {
        end = TRUE;
    }
    return end;
}

/* Shape motion end check (a looping shape motion never ends). */
u8 fn_1_2719C(M737_MODEL *model)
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

u8 fn_1_272C4(M737_MODEL *model)
{
    return Hu3DMotionOverlayEndCheck(model->id) != 0;
}

void fn_1_27308(M737_MODEL *model)
{
    Hu3DMotionCalc(model->id);
}

void fn_1_27338(M737_MODEL *model)
{
    Hu3DMotionOverlayReset(model->id);
}

void fn_1_27368(M737_MODEL *model, char *objName, u32 attr)
{
    Hu3DMotionNoMotSet(model->id, objName, attr);
}

void fn_1_273A8(M737_MODEL *model, char *objName, s16 hookId)
{
    Hu3DModelHookSet(model->id, objName, hookId);
}

void fn_1_273E8(M737_MODEL *model)
{
    Hu3DModelHookReset(model->id);
}

/* Moves model id to an object's position on this model. */
void fn_1_27418(M737_MODEL *model, char *objName, s16 id)
{
    HuVecF pos;
    Hu3DModelObjPosGet(model->id, objName, &pos);
    Hu3DModelPosSet(id, pos.x, pos.y, pos.z);
}

void fn_1_2746C(void)
{
    lbl_1_bss_A8 = 1;
}

void fn_1_27480(void)
{
    lbl_1_bss_A9 = 1;
}

/* vector<char *>::erase(pos) (a game function in m732) */
char **fn_1_27494(M737_VECTOR *vec, char **pos)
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
M737_MOTMODEL *fn_1_27524(M737_MOTMODEL *mm, u32 dataNum)
{
    fn_1_25984(&mm->model, dataNum);
    mm->mots.cap = 0;
    mm->mots.size = 0;
    mm->mots.data = NULL;
    return mm;
}

/* from m777DLL lib fn_1_1E7C4 */
M737_VECTOR *fn_1_27590(M737_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        if (vec != NULL) {
            fn_1_28438(vec, 0);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* from m777DLL lib fn_1_1E824 */
M737_VECTOR *fn_1_275F0(M737_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        fn_1_28438(vec, 0);
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* from m777DLL lib fn_1_1E87C */
M737_MOTMODEL *fn_1_27648(M737_MOTMODEL *mm, M737_MODEL *src)
{
    fn_1_25D34(&mm->model, src);
    mm->mots.cap = 0;
    mm->mots.size = 0;
    mm->mots.data = NULL;
    return mm;
}

/* from m777DLL lib fn_1_1E8E8 */
M737_MOTMODEL *fn_1_276B4(M737_MOTMODEL *mm, s16 del)
{
    if (mm != NULL) {
        if (&mm->mots != NULL) {
            fn_1_28438(&mm->mots, 0);
        }
        if (mm != NULL) {
            fn_1_25DE8(&mm->model, -1);
        }
        if (del > 0) {
            fn_1_1812C(mm);
        }
    }
    return mm;
}

/* from m777DLL lib fn_1_1E974 */
void fn_1_27740(M737_MOTMODEL *mm, u32 dataNum)
{
    void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
    s16 motId = Hu3DJointMotion(mm->model.id, data);
    M737_MOTENT ent;
    ent.dataNum = dataNum;
    ent.motId = motId;
    fn_1_27E00(&mm->mots, (M737_MOTENT *)mm->mots.data + mm->mots.size, 1, &ent);
}

/* from m777DLL lib fn_1_1EA10 */
void fn_1_277DC(M737_MOTMODEL *mm, u32 *list, s32 num)
{
    u32 *end = list + num;
    u32 *p;
    for (p = list; p != end; p++) {
        u32 dataNum = *p;
        void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
        s16 motId = Hu3DJointMotion(mm->model.id, data);
        M737_MOTENT ent;
        ent.dataNum = dataNum;
        ent.motId = motId;
        fn_1_27E00(&mm->mots, (M737_MOTENT *)mm->mots.data + mm->mots.size, 1, &ent);
    }
}

/* from m777DLL lib fn_1_1EAD4 */
void fn_1_278A0(M737_MOTMODEL *mm, u32 dataNum, u32 attr)
{
    s16 cur = Hu3DMotionEndCheck(mm->model.id) ? -1 : Hu3DMotionIDGet(mm->model.id);
    s16 motId = fn_1_27C84(mm, dataNum);
    if (motId != cur) {
        u32 set;
        u32 reset;
        Hu3DMotionSet(mm->model.id, motId);
        Hu3DMotionSpeedSet(mm->model.id, 1.0f);
        set = attr & (HU3D_MOTATTR | 7);
        reset = (~attr & (HU3D_MOTATTR | 7)) | HU3D_MOTATTR;
        fn_1_25E68(&mm->model, reset);
        fn_1_25E30(&mm->model, set);
    }
}

/* from m777DLL lib fn_1_1EBC8 */
void fn_1_27994(M737_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr)
{
    s16 cur = Hu3DMotionEndCheck(mm->model.id) ? -1 : Hu3DMotionIDGet(mm->model.id);
    s16 shift = Hu3DMotionShiftIDGet(mm->model.id);
    s16 target = shift > 0 ? shift : cur;
    s16 motId = fn_1_27C84(mm, dataNum);
    if (motId != target) {
        fn_1_25E30(&mm->model, HU3D_MOTATTR | 2);
        Hu3DMotionShiftSet(mm->model.id, motId, end, start, attr);
        Hu3DMotionShiftSpeedSet(mm->model.id, 1.0f);
    }
}

/* from m777DLL lib fn_1_1ECDC */
void fn_1_27AA8(M737_MOTMODEL *mm, u32 dataNum)
{
    Hu3DMotionOverlaySet(mm->model.id, fn_1_27C84(mm, dataNum));
    Hu3DMotionOverlaySpeedSet(mm->model.id, 1.0f);
}

/* from m777DLL lib fn_1_1ED54 */
void fn_1_27B20(M737_MOTMODEL *mm, u32 dataNum, u32 attr)
{
    Hu3DMotionShapeSet(mm->model.id, fn_1_27C84(mm, dataNum));
    Hu3DMotionShapeSpeedSet(mm->model.id, 1.0f);
    fn_1_25E68(&mm->model, HU3D_MOTATTR | 0x1C0);
    fn_1_25E30(&mm->model, attr & (HU3D_MOTATTR | 0x1C0));
    if ((attr & ~HU3D_MOTATTR) & (HU3D_MOTATTR | 0x100)) {
        fn_1_26D54(&mm->model, fn_1_26F58(&mm->model));
    }
}

/* from m777DLL lib fn_1_1EE24 */
void fn_1_27BF0(M737_MOTMODEL *mm, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_27C84(mm, dataNum), attr);
}

/* from m777DLL lib fn_1_1EE60 */
u8 fn_1_27C2C(M737_MOTMODEL *mm)
{
    return Hu3DMotionShiftIDGet(mm->model.id) < 0;
}

/* from m777DLL lib fn_1_1EEA4 */
u8 fn_1_27C70(M737_MOTENT *ent, u32 dataNum)
{
    return ent->dataNum == dataNum;
}

/* from m777DLL lib fn_1_1EEB8 */
s16 fn_1_27C84(M737_MOTMODEL *mm, u32 dataNum)
{
    M737_MOTENT *ent = mm->mots.data;
    M737_MOTENT *end = (M737_MOTENT *)mm->mots.data + mm->mots.size;
    u8 (*pred)(M737_MOTENT *, u32) = fn_1_27C70;

    while (ent != end && !pred(ent, dataNum)) {
        ent++;
    }
    if (ent == end) {
        void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
        M737_MOTENT newEnt;
        newEnt.dataNum = dataNum;
        newEnt.motId = Hu3DJointMotion(mm->model.id, data);
        fn_1_27E00(&mm->mots, (M737_MOTENT *)mm->mots.data + mm->mots.size, 1, &newEnt);
        return ((M737_MOTENT *)mm->mots.data)[mm->mots.size - 1].motId;
    }
    return ent->motId;
}

/* from m777DLL lib fn_1_1F034 */
void fn_1_27E00(M737_VECTOR *vec, M737_MOTENT *pos, u32 num, M737_MOTENT *value)
{
    M737_VectorInsert(vec, pos, num, value, sizeof(M737_MOTENT), 0x1FFFFFFF);
}

/* from m756DLL lib fn_1_19F48 */
void *fn_1_28438(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_284C4(vec);
        if (vec->data) {
            fn_1_1812C(vec->data);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* from m756DLL lib fn_1_19FD4 */
void fn_1_284C4(M737_VECTOR *vec)
{
    vec->size = 0;
}


/* ---- mt19937.cpp ---- */

static const u32 lbl_1_rodata_970[2] = { 0, 0x9908B0DF };

void fn_1_28520(M737_MT *mt, u32 seed)
{
    mt->mt[0] = seed;
    for (mt->index = 1; mt->index < 624; mt->index++) {
        mt->mt[mt->index] = 1812433253 * (mt->mt[mt->index - 1] ^ (mt->mt[mt->index - 1] >> 30)) + mt->index;
    }
}

void fn_1_28594(M737_MT *mt, u32 *key, u32 keyLen)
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

static inline u32 M737_MTNext(M737_MT *mt)
{
    u32 y;
    if (mt->index >= 624) {
        u32 kk;
        for (kk = 0; kk < 624 - 397; kk++) {
            y = (mt->mt[kk] & 0x80000000) | (mt->mt[kk + 1] & 0x7FFFFFFF);
            mt->mt[kk] = mt->mt[kk + 397] ^ (y >> 1) ^ lbl_1_rodata_970[y & 1];
        }
        for (; kk < 623; kk++) {
            y = (mt->mt[kk] & 0x80000000) | (mt->mt[kk + 1] & 0x7FFFFFFF);
            mt->mt[kk] = mt->mt[kk + (397 - 624)] ^ (y >> 1) ^ lbl_1_rodata_970[y & 1];
        }
        y = (mt->mt[623] & 0x80000000) | (mt->mt[0] & 0x7FFFFFFF);
        mt->mt[623] = mt->mt[396] ^ (y >> 1) ^ lbl_1_rodata_970[y & 1];
        mt->index = 0;
    }
    y = mt->mt[mt->index++];
    y ^= (y >> 11);
    y ^= (y << 7) & 0x9D2C5680;
    y ^= (y << 15) & 0xEFC60000;
    y ^= (y >> 18);
    return y;
}

u32 fn_1_28758(M737_MT *mt)
{
    return M737_MTNext(mt);
}

s32 fn_1_288E4(M737_MT *mt)
{
    return M737_MTNext(mt) >> 1;
}

/* [0, 1] */
float fn_1_28A7C(M737_MT *mt)
{
    return 2.3283064e-10f * (float)M737_MTNext(mt);
}

/* [0, 1) */
float fn_1_28C40(M737_MT *mt)
{
    return 2.3283064e-10f * (float)M737_MTNext(mt);
}

/* (0, 1) */
float fn_1_28E04(M737_MT *mt)
{
    return 2.3283064e-10f * (0.5f + (float)M737_MTNext(mt));
}

/* [0, 1) with 53-bit resolution */
double fn_1_28FD8(M737_MT *mt)
{
    u32 a = M737_MTNext(mt) >> 5;
    u32 b = M737_MTNext(mt) >> 6;
    return 1.1102230246251565e-16 * (67108864.0 * a + b);
}

/* [0, 1) with 23-bit resolution */
float fn_1_29350(M737_MT *mt)
{
    return 1.1920929e-07f * (float)(M737_MTNext(mt) >> 9);
}

/* ---- the player object (random.cpp holds the rest) ---- */

/* Pad number, or -1 for a computer player. */
static inline s32 M737_PlayerPad(M737_PLAYER *player)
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


/* ---- particle.cpp: a Hu3D particle model with a C++ hook (as in m749) ---- */

/* Created with a hook (called as particle hook, with the particle) and the object it serves.
 * The particle's work word points back at this. */
M737_PARTICLE *fn_1_29520(M737_PARTICLE *part, HU3D_PARTICLE_HOOK hook, ANIMDATA *anim, s32 maxCnt)
{
    HU3D_PARTICLE *particle;

    part->model.id = Hu3DParticleCreate(anim, maxCnt);
    part->hook = hook;
    Hu3DParticleHookSet(part->model.id, fn_1_29718);
    Hu3DParticleBlendModeSet(part->model.id, 0);
    particle = fn_1_29634(part);
    particle->work = part;
    return part;
}

M737_PARTICLE *fn_1_295BC(M737_PARTICLE *part, s16 del)
{
    if (part) {
        Hu3DModelKill(part->model.id);
        if (part) {
            fn_1_25DE8(&part->model, -1);
        }
        if (del > 0) {
            fn_1_1812C(part);
        }
    }
    return part;
}

HU3D_PARTICLE *fn_1_29634(M737_PARTICLE *part)
{
    s16 id = part->model.id;
    return Hu3DData[id].hookData;
}

/* The first particle. */
HU3D_PARTICLE_DATA *fn_1_2966C(M737_PARTICLE *part)
{
    s16 id = part->model.id;
    HU3D_PARTICLE *particle = Hu3DData[id].hookData;
    return particle->data;
}

/* One past the last particle. */
HU3D_PARTICLE_DATA *fn_1_296BC(M737_PARTICLE *part)
{
    s16 id = part->model.id;
    HU3D_PARTICLE *particle = Hu3DData[id].hookData;
    return particle->data + particle->maxCnt;
}

/* The hook set on the particle: calls the owner's hook, then flushes the particle data. */
void fn_1_29718(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M737_PARTICLE *part = particle->work;
    part->hook(model, particle, mtx);
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_2977C(M737_PARTICLE *part, float scale)
{
    Hu3DParticleScaleSet(part->model.id, scale);
}

void fn_1_297C0(M737_PARTICLE *part, float tpLvl)
{
    Hu3DParticleTPLvlSet(part->model.id, tpLvl);
}

/* The object the particle serves. */
void *fn_1_29804(HU3D_PARTICLE *particle)
{
    M737_PARTICLE *part = particle->work;
    return part->obj;
}

/* ---- random.cpp ---- */

M737_MT lbl_1_bss_B0;

void fn_1_29820(u32 seed)
{
    fn_1_28520(&lbl_1_bss_B0, seed);
}

s32 fn_1_29850(void)
{
    return fn_1_288E4(&lbl_1_bss_B0);
}

/* [0, max) */
s32 fn_1_29878(s32 max)
{
    s32 value;
    if (max == 0) {
        value = 0;
    }
    else {
        value = fn_1_288E4(&lbl_1_bss_B0) % max;
    }
    return value;
}

float fn_1_298D4(void)
{
    return fn_1_29350(&lbl_1_bss_B0);
}

float fn_1_298FC(float max)
{
    return max * fn_1_28FD8(&lbl_1_bss_B0);
}

float fn_1_29934(float min, float max)
{
    return min + (max - min) * fn_1_28A7C(&lbl_1_bss_B0);
}

void fn_1_29984(void)
{
    fn_1_28520(&lbl_1_bss_B0, 5489);
}

__declspec(section ".ctors") static void (*const lbl_1_lib_ctors[])(void) = { fn_1_257E8, fn_1_29984 };
__declspec(section ".dtors") static void (*const lbl_1_lib_dtors[])(void) = { fn_1_17E84 };
