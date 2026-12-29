#include "REL/m726DLL.h"
#include "REL/m726DLL_vec.h"

/* ---- 3D sound (no RCS Id: the end of the game's own files) ---- */

M726_PANINFO lbl_1_data_750[16] = { { 48, 80, 1.2f } };
M726_VOLINFO lbl_1_data_810 = { 32, 110, 20000.0f, 100.0f };

static inline HU3D_CAMERA *M726_CameraGet(u16 mask)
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

static inline M726_PANINFO *M726_PanInfoGet(u16 mask)
{
    s32 i;
    M726_PANINFO *info = lbl_1_data_750;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            return info;
        }
    }
    return lbl_1_data_750;
}

static inline s32 M726_VolumeCalc(float dist)
{
    M726_VOLINFO *vol = &lbl_1_data_810;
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

static inline void M726_PanSet(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    s32 i;
    M726_PANINFO *info = lbl_1_data_750;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            info->panMin = panMin;
            info->panMax = panMax;
            info->aspect = aspect;
        }
    }
}

static inline float M726_Project(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M726_PANINFO *info)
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

static inline s16 M726_PanCalc(HuVecF *screen, M726_PANINFO *info)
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

static inline float M726_CameraDist(u16 mask, HuVecF *pos)
{
    HU3D_CAMERA *cam = M726_CameraGet(mask);
    HuVecF dir;
    PSVECSubtract(&cam->pos, pos, &dir);
    return PSVECMag(&dir);
}

/* Pan of a 3D position as seen from the first camera in mask. */
static inline s16 M726_PanGet(u16 mask, HuVecF *pos)
{
    M726_PANINFO *info = M726_PanInfoGet(mask);
    HU3D_CAMERA *cam = M726_CameraGet(mask);
    HuVecF screen;
    M726_Project(pos, &screen, cam, info);
    return M726_PanCalc(&screen, info);
}

HU3D_CAMERA *fn_1_12A4C(u16 mask)
{
    return M726_CameraGet(mask);
}

M726_PANINFO *fn_1_12AB0(u16 mask)
{
    return M726_PanInfoGet(mask);
}

float fn_1_12B14(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M726_PANINFO *info)
{
    return M726_Project(pos, out, cam, info);
}

s32 fn_1_12C68(float dist)
{
    return M726_VolumeCalc(dist);
}

s16 fn_1_12D5C(HuVecF *screen, M726_PANINFO *info)
{
    return M726_PanCalc(screen, info);
}

s32 fn_1_12E4C(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_12E74(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_12E9C(s32 volMin, s32 volMax, float distNear, float distFar)
{
    M726_VOLINFO *vol = &lbl_1_data_810;
    vol->volMin = volMin;
    vol->volMax = volMax;
    vol->distNear = distNear;
    vol->distFar = distFar;
}

void fn_1_12EC8(void) { }

void fn_1_12ECC(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    M726_PanSet(mask, panMin, panMax, aspect);
}

void fn_1_12F2C(s32 layout)
{
    switch (layout) {
        case 0:
            M726_PanSet(1, 48, 80, 1.2f);
            break;
        case 1:
            M726_PanSet(3, 48, 80, 2.4f);
            break;
        case 2:
            M726_PanSet(1, 48, 64, 0.6f);
            M726_PanSet(2, 64, 80, 0.6f);
            break;
        case 3:
            M726_PanSet(5, 48, 64, 1.2f);
            M726_PanSet(10, 64, 80, 1.2f);
            break;
        case 4:
            M726_PanSet(1, 48, 56, 0.3f);
            M726_PanSet(2, 56, 64, 0.3f);
            M726_PanSet(4, 64, 72, 0.3f);
            M726_PanSet(8, 72, 80, 0.3f);
            break;
    }
}

s32 fn_1_13354(u16 camMask, HuVecF *pos)
{
    return M726_VolumeCalc(M726_CameraDist(camMask, pos));
}

s16 fn_1_134D8(u16 mask, HuVecF *pos)
{
    return M726_PanGet(mask, pos);
}

void fn_1_13770(u16 mask, HuVecF *pos, s32 *vol, s32 *pan)
{
    M726_PANINFO *info = M726_PanInfoGet(mask);
    HU3D_CAMERA *cam = M726_CameraGet(mask);
    HuVecF screen;
    float dist = M726_Project(pos, &screen, cam, info);
    *vol = (s16)M726_VolumeCalc(dist);
    *pan = M726_PanCalc(&screen, info);
}

s32 fn_1_13B50(u16 mask, s32 seId, HuVecF *pos)
{
    return HuAudFXPlayPan(seId, M726_PanGet(mask, pos));
}

void fn_1_13E10(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    HuAudFXPlayDelayPan(seId, M726_PanGet(mask, pos), delay);
}

s32 fn_1_140D8(u16 mask, s32 seId, HuVecF *pos)
{
    M726_PANINFO *info = M726_PanInfoGet(mask);
    HU3D_CAMERA *cam = M726_CameraGet(mask);
    HuVecF screen;
    float dist = M726_Project(pos, &screen, cam, info);
    s32 vol = M726_VolumeCalc(dist);
    return HuAudFXPlayVolPan(seId, vol, M726_PanCalc(&screen, info));
}

void fn_1_144D0(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    M726_PANINFO *info = M726_PanInfoGet(mask);
    HU3D_CAMERA *cam = M726_CameraGet(mask);
    HuVecF screen;
    float dist = M726_Project(pos, &screen, cam, info);
    s32 vol = M726_VolumeCalc(dist);
    HuAudFXPlayDelayVolPan(seId, vol, M726_PanCalc(&screen, info), delay);
}

s16 fn_1_148D0(u16 mask, s32 seNo, HuVecF *pos)
{
    s16 pan = M726_PanGet(mask, pos);
    HuAudFXPanning(seNo, pan);
    return pan;
}

void fn_1_14BA0(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M726_PanGet(mask, pos));
}

BOOL fn_1_14E60(u16 mask, s32 seNo, HuVecF *pos)
{
    return HuAudFXVolSet(seNo, M726_VolumeCalc(M726_CameraDist(mask, pos))) == 0;
}

void fn_1_15000(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoiceVolSet(charNo, M726_VolumeCalc(M726_CameraDist(mask, pos)));
}

void fn_1_15198(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M726_PanGet(mask, pos));
    CharModelVoiceVolSet(charNo, M726_VolumeCalc(M726_CameraDist(mask, pos)));
}

BOOL fn_1_155E4(s32 seNo, s16 pitch)
{
    return HuAudFXPitchSet(seNo, pitch) == 0;
}

/* ---- Sprite animation cache: std::map<u32 dataNum, ANIMDATA *> ---- */

M726_TREE *lbl_1_bss_58;

#define M726_TREE_PARENT(node) ((M726_TREENODE *)((node)->parentColor & ~1))
#define M726_TREE_RED(node) ((node)->parentColor & 1)
#define M726_TREE_END(tree) ((M726_TREENODE *)&(tree)->root)

static inline M726_TREE *M726_AnimCacheCreate(void)
{
    M726_TREE *tree = lbl_1_bss_58;
    if (tree == NULL) {
        tree = fn_1_16E68(sizeof(M726_TREE));
        if (tree) {
            u8 comp;
            u8 alloc;
            lbl_1_bss_58 = tree;
            fn_1_163C8(tree, &comp, &alloc);
        }
    }
    return tree;
}

static inline void M726_TreeClear(M726_TREE *tree)
{
    if (tree && tree->root) {
        fn_1_15F5C(tree, tree->root);
    }
}

static inline ANIMDATA *M726_AnimCacheGet(u32 dataNum)
{
    M726_TREE *tree = lbl_1_bss_58;
    M726_TREENODE *it;
    ANIMDATA *anim;
    fn_1_15E50(&it, tree, &dataNum);
    if (it != M726_TREE_END(tree)) {
        return it->value;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_15D28(tree, &dataNum)->value = anim;
    HuSprAnimLock(anim);
    return anim;
}

M726_TREE *fn_1_1561C(void)
{
    return M726_AnimCacheCreate();
}

M726_TREE *fn_1_1569C(M726_TREE *tree, s16 del)
{
    if (tree) {
        M726_TreeClear(tree);
        if (del > 0) {
            fn_1_16F68(tree);
        }
    }
    return tree;
}

void fn_1_15720(void)
{
    M726_TREE *tree = lbl_1_bss_58;
    if (tree) {
        M726_TreeClear(tree);
        if (tree) {
            lbl_1_bss_58 = NULL;
        }
        fn_1_16F68(tree);
    }
}

ANIMDATA *fn_1_157BC(u32 dataNum)
{
    return M726_AnimCacheGet(dataNum);
}

M726_TREE *fn_1_1587C(void)
{
    return M726_AnimCacheCreate();
}

void fn_1_158FC(void)
{
    M726_TREE *tree = lbl_1_bss_58;
    if (tree) {
        M726_TreeClear(tree);
        if (tree) {
            lbl_1_bss_58 = NULL;
        }
        fn_1_16F68(tree);
    }
}

void fn_1_15998(u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    while (dataNum != end) {
        M726_AnimCacheGet(*dataNum++);
    }
}

ANIMDATA *fn_1_15A88(u32 dataNum)
{
    return M726_AnimCacheGet(dataNum);
}

void fn_1_15B64(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT)
{
    ANIMDATA *anim = M726_AnimCacheGet(dataNum);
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

M726_TREE *fn_1_15CAC(M726_TREE *tree, s16 del)
{
    if (tree) {
        M726_TreeClear(tree);
        if (del > 0) {
            fn_1_16F68(tree);
        }
    }
    return tree;
}

/* operator[]: find the key or insert it with a NULL value. */
M726_TREEPAIR *fn_1_15D28(M726_TREE *tree, u32 *key)
{
    M726_TREENODE *found = NULL;
    M726_TREENODE *parent = M726_TREE_END(tree);
    M726_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M726_TREEPAIR pair;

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
        return (M726_TREEPAIR *)&fn_1_16408(tree, parent, left, leftmost, &pair)->key;
    }
    return (M726_TREEPAIR *)&found->key;
}

/* find(): lower bound, then end() unless the keys are equal. */
void fn_1_15E50(M726_TREENODE **result, M726_TREE *tree, u32 *key)
{
    M726_TREENODE *node = tree->root;
    M726_TREENODE *lower = M726_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M726_TREE_END(tree) || *key < lower->key) {
        *result = M726_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

void fn_1_16B9C(void *alloc);
void fn_1_16BA0(M726_TREE *tree);
void fn_1_16BCC(void *alloc, void *pair);

/* Destroys a subtree (the target inlines two levels of the recursion). */
void fn_1_15F5C(M726_TREE *tree, M726_TREENODE *node)
{
    if (node->left) {
        fn_1_15F5C(tree, node->left);
    }
    if (node->right) {
        fn_1_15F5C(tree, node->right);
    }
    fn_1_16BCC(fn_1_163C4(tree), &node->key);
    fn_1_16BA4(fn_1_163BC(tree), node, 1);
}

void *fn_1_163BC(M726_TREE *tree)
{
    return &tree->root;
}

void *fn_1_163C4(M726_TREE *tree)
{
    return tree;
}

M726_TREE *fn_1_163C8(M726_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M726_TREE_END(tree);
    return tree;
}

M726_TREENODE *fn_1_16408(M726_TREE *tree, M726_TREENODE *parent, u8 left, u8 leftmost, M726_TREEPAIR *pair)
{
    M726_TREENODE *node;
    if (tree->size > (u32)-2) {
        fprintf(M726_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_16E68(sizeof(M726_TREENODE));
    if (node == NULL) {
        fprintf(M726_STDERR, "Memory allocation failure");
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
    fn_1_16570(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* Red-black rebalance after an insert. */
void fn_1_16570(M726_TREENODE *x, M726_TREENODE *root)
{
    M726_TREENODE *y;
    x->parentColor |= 1;
    while (x != root && M726_TREE_RED(M726_TREE_PARENT(x))) {
        M726_TREENODE *parent = M726_TREE_PARENT(x);
        M726_TREENODE *grand = M726_TREE_PARENT(parent);
        if (parent == grand->left) {
            y = grand->right;
            if (y && M726_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->right) {
                    x = parent;
                    fn_1_16A78(x, &root);
                }
                M726_TREE_PARENT(x)->parentColor &= ~1;
                M726_TREE_PARENT(M726_TREE_PARENT(x))->parentColor |= 1;
                fn_1_169B0(M726_TREE_PARENT(M726_TREE_PARENT(x)), &root);
            }
        }
        else {
            y = grand->left;
            if (y && M726_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->left) {
                    x = parent;
                    fn_1_169B0(x, &root);
                }
                M726_TREE_PARENT(x)->parentColor &= ~1;
                M726_TREE_PARENT(M726_TREE_PARENT(x))->parentColor |= 1;
                fn_1_16A78(M726_TREE_PARENT(M726_TREE_PARENT(x)), &root);
            }
        }
    }
    root->parentColor &= ~1;
}

/* Rotate right. */
void fn_1_169B0(M726_TREENODE *x, M726_TREENODE **root)
{
    M726_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M726_TREE_PARENT(x)->left) {
        M726_TREE_PARENT(x)->left = y;
    }
    else {
        M726_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* Rotate left. */
void fn_1_16A78(M726_TREENODE *x, M726_TREENODE **root)
{
    M726_TREENODE *y = x->right;
    if (*root == x) {
        *root = y;
    }
    x->right = y->left;
    if (y->left) {
        y->left->parentColor = (u32)x | (y->left->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M726_TREE_PARENT(x)->left) {
        M726_TREE_PARENT(x)->left = y;
    }
    else {
        M726_TREE_PARENT(x)->right = y;
    }
    y->left = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

M726_TREE *fn_1_16B40(M726_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_58 = NULL;
        if (del > 0) {
            fn_1_16F68(tree);
        }
    }
    return tree;
}

void fn_1_16B9C(void *alloc) { }

void fn_1_16BA0(M726_TREE *tree) { }

void fn_1_16BA4(void *alloc, M726_TREENODE *node, s32 num)
{
    fn_1_16F68(node);
}

void fn_1_16BCC(void *alloc, void *pair) { }

/* ---- heap.cpp ---- */

extern const s32 lbl_1_rodata_8D0; /* heap size (game.c) */
const s32 lbl_1_rodata_B30 = 1; /* heap kind */

M726_MEMMAN *lbl_1_bss_60;

static inline void *M726_HeapAlloc(s32 size)
{
    void *ptr;
    switch (lbl_1_rodata_B30) {
        case 0:
            ptr = HuMemDirectMallocNum(HEAP_HEAP, size, 0x10000000);
            break;
        default:
            ptr = HuMemDirectMallocNum(HEAP_MODEL, size, 0x10000000);
            break;
    }
    return ptr;
}

void *fn_1_16BD0(s32 size)
{
    return M726_HeapAlloc(size);
}

void fn_1_16C54(void)
{
    if (lbl_1_bss_60 == NULL) {
        s32 size = lbl_1_rodata_8D0;
        lbl_1_bss_60 = fn_1_170C4(M726_HeapAlloc(size), size);
    }
}

/* ---- MSL pointer-to-member runtime (ptmf), as in m717 sub6 ---- */
#ifdef __MWERKS__
/* __ptmf_test: nonzero if the member pointer is set. */
asm s32 fn_1_16D20(register void *ptmf)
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
asm s32 fn_1_16D50(register void *a, register void *b)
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
asm void fn_1_16D8C(void)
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
asm void fn_1_16DC0(void)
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
asm void fn_1_16DF4(void)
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
asm void fn_1_16E1C(void)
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
asm void *fn_1_16E44(register s32 offset, register void *src, register void *dst)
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

void *fn_1_16E68(u32 size)
{
    void *ptr;
    if (lbl_1_bss_60 == NULL) {
        fn_1_16C54();
    }
    ptr = fn_1_172B4(lbl_1_bss_60, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void *fn_1_16EE8(u32 size)
{
    void *ptr;
    if (lbl_1_bss_60 == NULL) {
        fn_1_16C54();
    }
    ptr = fn_1_172B4(lbl_1_bss_60, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void fn_1_16F68(void *ptr)
{
    if (!lbl_1_bss_60) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_17114(lbl_1_bss_60, ptr);
}

void fn_1_16FCC(void *ptr)
{
    if (!lbl_1_bss_60) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_17114(lbl_1_bss_60, ptr);
}

/* ---- heap.cpp: the block allocator ---- */

/* Takes size bytes from a free block, splitting it when 32 bytes or more are left. */
void *fn_1_17030(M726_MEMMAN *man, M726_MEMBLOCK *block, s32 size)
{
    M726_MEMBLOCK *rest;
    s32 restSize;
    if (block == NULL) {
        return NULL;
    }
    restSize = block->size - size;
    if (restSize < 32) {
        block->size = -block->size;
        return block + 1;
    }
    rest = (M726_MEMBLOCK *)((u8 *)block + size);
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

M726_MEMMAN *fn_1_170C4(void *buf, s32 size)
{
    M726_MEMMAN *man = buf;
    fn_1_1723C(man, man + 1, size - sizeof(M726_MEMMAN));
    return man;
}

void fn_1_17114(M726_MEMMAN *man, void *ptr)
{
    M726_MEMBLOCK *block;
    M726_MEMBLOCK *next;
    M726_MEMBLOCK *prev;
    if (ptr == NULL) {
        return;
    }
    block = (M726_MEMBLOCK *)ptr - 1;
    block->size = -block->size;
    block->freeNext = man->freeList;
    man->freeList = block;
    next = block->next;
    if (next->size > 0 && next > block) {
        block->size += next->size;
        block->next = next->next;
        next->next->prev = block;
        fn_1_171F8(man, next);
    }
    prev = block->prev;
    if (prev->size > 0 && prev < block) {
        prev->size += block->size;
        prev->next = block->next;
        prev->next->prev = prev;
        fn_1_171F8(man, block);
    }
}

/* Unlinks a block from the free list. */
void fn_1_171F8(M726_MEMMAN *man, M726_MEMBLOCK *block)
{
    M726_MEMBLOCK **link;
    man->freeNum--;
    for (link = &man->freeList; *link != block; link = &(*link)->freeNext) { }
    *link = block->freeNext;
}

void fn_1_1723C(M726_MEMMAN *man, void *start, s32 size)
{
    M726_MEMBLOCK *first = (M726_MEMBLOCK *)(((u32)start + 31) & ~31);
    size = (size - ((u32)first - (u32)start)) & ~31;
    man->freeList = first;
    man->freeNum = 1;
    man->first = first;
    first->next = first;
    first->prev = first;
    first->size = size;
    first->freeNext = NULL;
}

void *fn_1_172B4(M726_MEMMAN *man, u32 size)
{
    size = ((size + 31) & ~31) + sizeof(M726_MEMBLOCK);
    return fn_1_17030(man, fn_1_1731C(man, size), size);
}

/* First fit: removes and returns the first free block of at least size bytes. */
M726_MEMBLOCK *fn_1_1731C(M726_MEMMAN *man, u32 size)
{
    M726_MEMBLOCK **link = &man->freeList;
    while (*link) {
        M726_MEMBLOCK *block = *link;
        if (block->size >= size) {
            *link = block->freeNext;
            return block;
        }
        link = &block->freeNext;
    }
    return NULL;
}

/* ---- camera.cpp ---- */

static inline float M726_AngleWrap(M726_WRAPANGLE *a, float x)
{
    if (x < a->min) {
        return a->max - fmod(a->min - x, a->range);
    }
    else if (x >= a->max) {
        return a->min + fmod(x - a->max, a->range);
    }
    return x;
}

static inline float M726_Clamp1(float x)
{
    if (x < -1.0f) {
        return -1.0f;
    }
    if (x > 1.0f) {
        return 1.0f;
    }
    return x;
}

const HuVecF lbl_1_rodata_B7C = { 0.0f, 0.0f, 0.0f };

/* from m701DLL/lib:fn_1_12578 */
M726_COMPAD *fn_1_17374(M726_COMPAD *pad, u16 camBit, float dir)
{
    pad->camBit = camBit;
    fn_1_17AB4(&pad->dir, -3.1415927f, 3.1415927f, dir);
    pad->stickX = 0.0f;
    pad->stickY = 0.0f;
    pad->btnDown = 0;
    pad->btn = 0;
    return pad;
}

/* from m701DLL/lib:fn_1_1260C */
M726_COMPAD *fn_1_17408(M726_COMPAD *pad, s16 del)
{
    if (pad && del > 0) {
        fn_1_16F68(pad);
    }
    return pad;
}

/* from m701DLL/lib:fn_1_12658 */
void fn_1_17454(M726_COMPAD *pad, float dir)
{
    fn_1_17924(&pad->dir, dir);
    pad->stickX = 0.0f;
    pad->stickY = 0.0f;
    pad->btnDown = 0;
    pad->btn = 0;
}

/* from m701DLL/lib:fn_1_126C0 */
void fn_1_174BC(M726_COMPAD *pad, u32 btn)
{
    pad->btn |= btn;
}

/* from m701DLL/lib:fn_1_126D0 */
void fn_1_174CC(M726_COMPAD *pad, u32 btn)
{
    pad->btnDown |= btn;
}

/* from m701DLL/lib:fn_1_126E0 */
void fn_1_174DC(M726_COMPAD *pad)
{
    pad->btnDown |= 0x200;
}

/* from m701DLL/lib:fn_1_126F0 */
void fn_1_174EC(M726_COMPAD *pad)
{
    pad->btnDown |= 0x100;
}

/* from m701DLL/lib:fn_1_12700 */
void fn_1_174FC(M726_COMPAD *pad)
{
    pad->btn |= 0x100;
}

/* from m701DLL/lib:fn_1_12710 */
void fn_1_1750C(M726_COMPAD *pad, HuVecF *dir, float rate)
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

    v = lbl_1_rodata_B7C;
    v.x = dir->x;
    v.z = dir->z;
    Hu3DCameraPosGet(pad->camBit, &pos, &up, &target);
    target.y = pos.y;
    C_MTXLookAt(mtx, &pos, &up, &target);
    PSMTXMultVecSR(mtx, &v, &v);
    ang = atan2(v.x, v.z);
    half = fn_1_17960(&pad->dir, ang) * 0.5f;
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
    fn_1_1799C(&pad->dir, ang, r);
    pad->stickX = mag * sin(fn_1_17AAC(&pad->dir));
    pad->stickY = -mag * cos(fn_1_17AAC(&pad->dir));
}

/* from m701DLL/lib:fn_1_12940 */
void fn_1_1773C(M726_COMPAD *pad, MGPLAYER *player)
{
    s32 x = 56.0f * M726_Clamp1(pad->stickX / 10.0f);
    s32 y = 56.0f * M726_Clamp1(pad->stickY / 10.0f);

    MgPlayerPadSet(player, x, y, pad->btnDown, pad->btn | pad->btnDown);
    fn_1_178D8(pad);
}

/* from m701DLL/lib:fn_1_12ADC */
void fn_1_178D8(M726_COMPAD *pad)
{
    pad->stickX = pad->stickX * 0.9;
    pad->stickY = pad->stickY * 0.9;
    pad->btnDown = 0;
    pad->btn = 0;
}

/* from m701DLL/lib:fn_1_12B28 */
void fn_1_17924(M726_WRAPANGLE *a, float x)
{
    a->value = fn_1_17A10(a, x);
}

/* from m701DLL/lib:fn_1_12B64 */
float fn_1_17960(M726_WRAPANGLE *a, float x)
{
    return fn_1_17C18(a, a->value, x);
}

/* from m701DLL/lib:fn_1_12BA0 */
void fn_1_1799C(M726_WRAPANGLE *a, float x, double rate)
{
    float d = fn_1_17C18(a, a->value, x);
    a->value = fn_1_17A10(a, a->value + rate * d);
}

/* from m701DLL/lib:fn_1_16BCC */
float fn_1_17A10(M726_WRAPANGLE *a, float x)
{
    return M726_AngleWrap(a, x);
}

/* from m701DLL/lib:fn_1_12CB0 */
float fn_1_17AAC(M726_WRAPANGLE *a)
{
    return a->value;
}

/* from m701DLL/lib:fn_1_12CB8 */
M726_WRAPANGLE *fn_1_17AB4(M726_WRAPANGLE *a, float lo, float hi, float x)
{
    a->min = lo < hi ? lo : hi;
    a->max = lo > hi ? lo : hi;
    a->range = a->max - a->min;
    a->value = M726_AngleWrap(a, x);
    return a;
}

/* from m701DLL/lib:fn_1_12E1C */
float fn_1_17C18(M726_WRAPANGLE *a, float from, float to)
{
    float t = M726_AngleWrap(a, to);
    float f = M726_AngleWrap(a, from);
    float d = t - f;
    float ad = d < 0.0f ? -d : d;

    if (ad < a->range * 0.5f) {
        return d;
    }
    return (a->range - ad) * (d < 0.0f ? 1 : -1);
}

/* Turns the view: pitch about the camera's right axis, then yaw about world Y. */
void fn_1_17E30(M726_CAMERA *cam, float pitch, float yaw)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    Mtx pitchMtx;
    Mtx yawMtx;

    fn_1_18214(cam, &right, &up, &back);
    PSMTXRotAxisRad(pitchMtx, &right, 0.017453292f * pitch);
    PSMTXRotRad(yawMtx, 'Y', 0.017453292f * yaw);
    PSMTXConcat(pitchMtx, yawMtx, rot);
    PSMTXMultVecSR(rot, &back, &back);
    PSMTXMultVecSR(rot, &up, &cam->up);
    PSVECSubtract(&cam->pos, &back, &cam->target);
}

/* Sets the pitch (degrees) about the camera's right axis. */
void fn_1_17EF4(M726_CAMERA *cam, float pitch)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    float xx, zz;
    float len;

    fn_1_18214(cam, &right, &up, &back);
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
void fn_1_1814C(M726_CAMERA *cam, float roll)
{
    HuVecF dir;
    Mtx rot;
    PSVECSubtract(&cam->target, &cam->pos, &dir);
    PSMTXRotAxisRad(rot, &dir, 0.017453292f * roll);
    PSMTXMultVec(rot, &cam->up, &cam->up);
}

/* Levels the camera: up becomes perpendicular to the right axis in the horizontal plane. */
void fn_1_181B8(M726_CAMERA *cam)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    fn_1_18214(cam, &right, &up, &back);
    right.y = 0.0f;
    PSVECCrossProduct(&back, &right, &cam->up);
}

void fn_1_18214(M726_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back)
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

void fn_1_182BC(M726_CAMERA *cam, Mtx out)
{
    C_MTXLookAt(out, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(out, out);
}

/* Moves the camera by a vector given in view space. */
void fn_1_18310(M726_CAMERA *cam, HuVecF *ofs)
{
    Mtx m;
    HuVecF world;
    C_MTXLookAt(m, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(m, m);
    PSMTXMultVecSR(m, ofs, &world);
    fn_1_18378(cam, &world);
}

void fn_1_18378(M726_CAMERA *cam, HuVecF *ofs)
{
    PSVECAdd(ofs, &cam->target, &cam->target);
    PSVECAdd(ofs, &cam->pos, &cam->pos);
}

void fn_1_183CC(M726_CAMERA *cam)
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
void fn_1_18460(M726_CAMERA *cam, HuVecF *pos)
{
    HuVecF ofs;
    PSVECSubtract(pos, &cam->pos, &ofs);
    cam->pos.x = pos->x;
    cam->pos.y = pos->y;
    cam->pos.z = pos->z;
    PSVECAdd(&cam->target, &ofs, &cam->target);
}

/* Moves the camera to the point t of the way from a to b, keeping the view direction. */
void fn_1_184CC(M726_CAMERA *cam, HuVecF *a, HuVecF *b, float t)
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

void fn_1_18584(M726_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosSetV(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_185C4(M726_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_18604(M726_CAMERA *cam)
{
    Hu3DShadowPosSet(&cam->pos, &cam->up, &cam->target);
}

/* ---- camera_ut0.cpp ---- */

static inline void M726_CamFitInit(M726_CAMFIT *fit)
{
    fit->pts.cap = 0;
    fit->pts.size = 0;
    fit->pts.data = NULL;
    fit->rad.cap = 0;
    fit->rad.size = 0;
    fit->rad.data = NULL;
}

static inline void M726_CamFitKill(M726_CAMFIT *fit)
{
    if (fit->rad.data) {
        fn_1_16F68(fit->rad.data);
    }
    fn_1_1A388(&fit->pts, 0);
}

/* Moves cam so that every target sphere fits in the view; returns the distance. */
float fn_1_1863C(M726_CAMERA *cam, M726_FITVIEW *view, M726_VECTOR *targets)
{
    M726_CAMFIT fit;
    float dist;
    M726_CamFitInit(&fit);
    fn_1_18B50(&fit, cam, view, targets);
    dist = fit.dist;
    M726_CamFitKill(&fit);
    return dist;
}

M726_CAMFIT *fn_1_18708(M726_CAMFIT *fit, s16 del)
{
    if (fit) {
        if (&fit->rad && &fit->rad && &fit->rad && fit->rad.data) {
            fn_1_16F68(fit->rad.data);
        }
        if (&fit->pts && &fit->pts) {
            fn_1_1A388(&fit->pts, 0);
        }
        if (del > 0) {
            fn_1_16F68(fit);
        }
    }
    return fit;
}

M726_VECTOR *fn_1_187D4(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_16F68(vec->data);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

M726_VECTOR *fn_1_18868(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_16F68(vec->data);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

/* As fn_1_1863C for one target. */
float fn_1_188F4(M726_CAMERA *cam, M726_FITVIEW *view, M726_FITTARGET *target)
{
    M726_VECTOR targets;
    M726_CAMFIT fit;
    float dist;
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_198E8(&targets, 1, &target);
    M726_CamFitInit(&fit);
    fn_1_18B50(&fit, cam, view, &targets);
    dist = fit.dist;
    M726_CamFitKill(&fit);
    if (targets.data) {
        fn_1_16F68(targets.data);
    }
    return dist;
}

M726_VECTOR *fn_1_18A30(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_16F68(vec->data);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

M726_VECTOR *fn_1_18AC4(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_16F68(vec->data);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

void fn_1_18B50(M726_CAMFIT *fit, M726_CAMERA *cam, M726_FITVIEW *view, M726_VECTOR *targets)
{
    if (fn_1_18BE0(fit, cam, targets) > 0) {
        fn_1_18DA8(fit, view);
        fn_1_18F48(fit);
        fn_1_19220(fit);
        fn_1_192F4(fit, view);
        fn_1_19604(fit, cam);
    }
}

/* Collects the targets with a radius, in view space. */
s32 fn_1_18BE0(M726_CAMFIT *fit, M726_CAMERA *cam, M726_VECTOR *targets)
{
    s32 num = targets->size;
    s32 i;
    if (num <= 0) {
        return 0;
    }
    C_MTXLookAt(fit->view, &cam->pos, &cam->up, &cam->target);
    fn_1_1A32C(&fit->pts);
    fit->rad.size = 0;
    fn_1_1A108(&fit->pts, num);
    fn_1_199E0(&fit->rad, num);
    for (i = 0; i < num; i++) {
        M726_FITTARGET *target = ((M726_FITTARGET **)targets->data)[i];
        float radius = target->radius;
        if (!(radius <= 0.0f)) {
            fn_1_19B14(&fit->pts, (HuVecF *)fit->pts.data + fit->pts.size, 1, &target->pos);
            fn_1_44A4(&fit->rad, (u32 *)fit->rad.data + fit->rad.size, 1, (u32 *)&radius);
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

void fn_1_18DA8(M726_CAMFIT *fit, M726_FITVIEW *view)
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
void fn_1_18F48(M726_CAMFIT *fit)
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

void fn_1_19220(M726_CAMFIT *fit)
{
    fit->halfW = (fit->maxX - fit->minX) * 0.5f / fit->scaleX;
    fit->halfH = (fit->maxY - fit->minY) * 0.5f / fit->scaleY;
    fit->dist = (fit->halfW > fit->halfH) ? fit->halfW : fit->halfH;
}

/* Widens the bounds to the view's aspect ratio and adds the margins. */
void fn_1_192F4(M726_CAMFIT *fit, M726_FITVIEW *view)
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
void fn_1_19604(M726_CAMFIT *fit, M726_CAMERA *cam)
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

void fn_1_196CC(M726_FITVIEW *view)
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
void fn_1_19760(M726_FITVIEW *view, u16 bit)
{
    float fov;
    float near;
    float far;
    Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
    Hu3DCameraPerspectiveSet(bit, 57.29578f * view->fov, near, far, view->w / view->h);
}

/* Reads the fov of a Hu3D camera into the view (in radians). */
void fn_1_197D8(M726_FITVIEW *view, u16 bit)
{
    float tmp;
    Hu3DCameraPerspectiveGet(bit, &view->fov, &tmp, &tmp);
    view->fov = 0.017453292f * view->fov;
}

M726_VECTOR *fn_1_19830(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_1A388(vec, 0);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

M726_VECTOR *fn_1_19890(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1A388(vec, 0);
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

void fn_1_198E8(M726_VECTOR *vec, s32 num, void *value)
{
    if (num) {
        u32 *data;
        u32 n;
        if ((u32)num > 0x3FFFFFFF) {
            fprintf(M726_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_16E68(num * 4);
        if (data == NULL) {
            fprintf(M726_STDERR, "Memory allocation failure");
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
void fn_1_199E0(M726_VECTOR *vec, u32 num)
{
    M726_VectorReserve(vec, num, 4, 0x3FFFFFFF);
}

void fn_1_19B14(M726_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    M726_VectorInsert(vec, pos, num, value, sizeof(HuVecF), 0x15555555);
}

void fn_1_1A108(M726_VECTOR *vec, u32 num)
{
    M726_VectorReserve(vec, num, sizeof(HuVecF), 0x15555555);
}

void fn_1_1A32C(M726_VECTOR *vec)
{
    vec->size = 0;
}

void *fn_1_1A388(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        vec->size = 0;
        if (vec->data) {
            fn_1_16F68(vec->data);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}
/* from m756DLL lib fn_1_15498 */
extern void *lbl_1_data_8F0[8];
M726_CAMMOTION *fn_1_1A42C(M726_CAMMOTION *cam, u32 dataNum, u16 camBit)
{
    cam->model.id = -1;
    fn_1_20BC0(&cam->listener, 1002);
    cam->vtbl = lbl_1_data_8F0;
    cam->listener.vtbl = &lbl_1_data_8F0[2];
    cam->motion = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_1A554(cam, camBit);
    fn_1_24D3C(&cam->model, 0x40000002);
    return cam;
}

/* from m756DLL lib fn_1_15530 */
M726_CAMMOTION *fn_1_1A4C4(M726_CAMMOTION *cam, s16 del)
{
    if (cam) {
        cam->vtbl = lbl_1_data_8F0;
        cam->listener.vtbl = &lbl_1_data_8F0[2];
        Hu3DMotionKill(cam->motion);
        fn_1_20C9C(&cam->listener, 0);
        if (cam) {
            fn_1_24CF4(&cam->model, -1);
        }
        if (del > 0) {
            fn_1_16F68(cam);
        }
    }
    return cam;
}

/* from m756DLL lib fn_1_155C0 */
void fn_1_1A554(M726_CAMMOTION *cam, u16 camBit)
{
    fn_1_24CF4(&cam->model, Hu3DModelCameraCreate(cam->motion, camBit));
    Hu3DCameraMotionStart(cam->model.id, camBit);
    fn_1_250D0(&cam->model, 0);
    fn_1_25E98(&cam->model, 1.0f, 1);
}

/* from m756DLL lib fn_1_19604 */
void fn_1_1A5E0(M726_CAMMOTION *cam, u16 camBit)
{
    if (fn_1_1A690(cam)) {
        Hu3DCameraMotionOn(cam->model.id, camBit);
    }
}

/* from m756DLL lib fn_1_156A8 */
void fn_1_1A63C(M726_CAMMOTION *cam)
{
    if (fn_1_1A690(cam)) {
        Hu3DCameraMotionOff(cam->model.id);
    }
}

/* from m756DLL lib fn_1_1AAAC */
u8 fn_1_1A690(M726_CAMMOTION *cam)
{
    return cam->model.id != -1;
}

/* from m756DLL lib fn_1_15730 */
float fn_1_1A6C4(M726_CAMMOTION *cam)
{
    float max;
    if (cam->model.id == -1) {
        return 0.0f;
    }
    max = fn_1_25DFC(&cam->model);
    return fn_1_25D10(&cam->model) / max;
}

/* from m756DLL lib fn_1_19760 */
void fn_1_1A73C(M726_CAMMOTION *cam)
{
    if (cam->model.id != -1 && fn_1_26040(&cam->model)) {
        fn_1_24CF4(&cam->model, -1);
    }
}

/* from m756DLL lib fn_1_15808 */
void fn_1_1A79C(M726_LISTENER *listener)
{
    fn_1_1A73C((M726_CAMMOTION *)((u8 *)listener - 4));
}

/* from m756DLL lib fn_1_15810 */
M726_CAMMOTION *fn_1_1A7A4(M726_LISTENER *listener, s16 del)
{
    return fn_1_1A4C4((M726_CAMMOTION *)((u8 *)listener - 4), del);
}

/* from m756DLL lib fn_1_15818 */
M726_MODEL *fn_1_1A7AC(M726_MODEL *model, s16 del)
{
    if (model) {
        fn_1_24CF4(model, -1);
        if (del > 0) {
            fn_1_16F68(model);
        }
    }
    return model;
}
/* camera motion vtable: rtti words, then dtor/event entries */
void *lbl_1_data_8F0[8] = { NULL, NULL, NULL, NULL, fn_1_1A7A4, fn_1_1A79C, fn_1_1A4C4, fn_1_1A73C };



/* ---- camera_ut1.cpp ---- */

static inline void M726_CamFromQuat(M726_CAMERA *cam, HuVecF *pos, Quaternion *rot)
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



/* ---- debug.cpp ---- */

void fn_1_1A804(void) { }

void fn_1_1A808(void) { }

M726_DEBUGCAM *fn_1_1A80C(M726_DEBUGCAM *dbg)
{
    dbg->flag7 = 0;
    dbg->flag6 = 0;
    dbg->flag5 = 1;
    fn_1_183CC(&dbg->cam);
    return dbg;
}

void fn_1_1A870(M726_DEBUGCAM *dbg, s32 a, s32 b) { }

M726_CAMERA *fn_1_1A874(M726_CAMERA *dst, M726_CAMERA *src)
{
    *dst = *src;
    return dst;
}

/* ---- event.cpp: CEventBroadcaster and its std::map / std::set / priority_queue code ---- */

M726_BROADCASTER *lbl_1_bss_68;
extern void *lbl_1_bss_C; /* game.c */

/* CEventReceiver vtables: slot 3 is OnEvent, pure in the base. */
void *lbl_1_data_948[4] = { NULL, NULL, fn_1_1B6A8, NULL };
extern void *lbl_1_data_214[];

#define M726_SET_END(set) ((M726_TREENODE *)&(set)->root)
#define M726_SET_PARENT(node, parent) ((node)->parentColor = (u32)(parent) | ((node)->parentColor & 1))

static inline M726_TREENODE *M726_TreeMin(M726_TREENODE *node)
{
    while (node->left) {
        node = node->left;
    }
    return node;
}

/* In-order successor; the header (end) follows the last node. */
static inline M726_TREENODE *M726_TreeNext(M726_TREENODE *node)
{
    M726_TREENODE *parent;
    if (node->right) {
        return M726_TreeMin(node->right);
    }
    while (node != (parent = M726_TREE_PARENT(node))->left) {
        node = parent;
    }
    return parent;
}

/* Links a new node under parent and rebalances. */
static inline void M726_TreeLink(u32 *size, M726_TREENODE **rootp, M726_TREENODE **leftmostp, M726_TREENODE *parent, u8 left,
    u8 leftmost, M726_TREENODE *node)
{
    node->right = NULL;
    node->left = NULL;
    M726_SET_PARENT(node, parent);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    (*size)++;
    fn_1_16570(node, *rootp);
    if (leftmost) {
        *leftmostp = node;
    }
}

static inline void M726_BroadcasterInit(M726_BROADCASTER *bc)
{
    u8 comp;
    u8 alloc;
    u8 qcomp;
    M726_VECTOR empty;
    fn_1_1C9F0(&bc->channels, &comp, &alloc);
    empty.cap = 0;
    empty.size = 0;
    empty.data = NULL;
    fn_1_1F908(&bc->queue, &qcomp, &empty);
    fn_1_1EE84(&empty, 0);
    lbl_1_bss_68 = bc;
    bc->frame = 0;
    bc->time = 0.0f;
}

M726_BROADCASTER *fn_1_1A8D4(M726_BROADCASTER *bc)
{
    M726_BroadcasterInit(bc);
    return bc;
}

M726_EVQUEUE *fn_1_1A98C(M726_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue && queue) {
            fn_1_1EE84(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_16F68(queue);
        }
    }
    return queue;
}

M726_EVQUEUE *fn_1_1A9F4(M726_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue) {
            fn_1_1EE84(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_16F68(queue);
        }
    }
    return queue;
}

M726_VECTOR *fn_1_1AA54(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1EE84(vec, 0);
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

M726_TREE *fn_1_1AAAC(M726_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1C0BC(map, (M726_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_16F68(map);
        }
    }
    return map;
}

static inline void M726_BroadcasterKill(M726_BROADCASTER *bc)
{
    lbl_1_bss_68 = NULL;
    if (&bc->queue && &bc->queue && &bc->queue) {
        fn_1_1EE84(&bc->queue.events, 0);
    }
    if (bc && bc && bc->channels.root) {
        fn_1_1C0BC(&bc->channels, (M726_CHNODE *)bc->channels.root);
    }
}

M726_BROADCASTER *fn_1_1AB30(M726_BROADCASTER *bc, s16 del)
{
    if (bc) {
        M726_BroadcasterKill(bc);
        if (del > 0) {
            fn_1_16F68(bc);
        }
    }
    return bc;
}

/* Subscribes value to channel ch, adding the channel the first time. */
void fn_1_1ABFC(M726_TREE *map, s32 ch, void *value)
{
    M726_INSRESULT result;
    M726_CHNODE *it;
    fn_1_1BEF8(&it, map, &ch);
    if (it == (M726_CHNODE *)M726_TREE_END(map)) {
        M726_SET set;
        M726_CHPAIR pair;
        M726_CHPAIR copy;
        M726_INSRESULT ins;
        u8 comp;
        u8 alloc;
        fn_1_1D0D0(&set, &comp, &alloc);
        fn_1_1EB2C(&pair, ch, &set);
        copy.ch = pair.ch;
        fn_1_1CFCC(&copy.set, &pair.set);
        fn_1_1C89C(&ins, map, &copy);
        it = ins.node;
        if (copy.set.root) {
            fn_1_1CA30(&copy.set, copy.set.root);
        }
        if (pair.set.root) {
            fn_1_1CA30(&pair.set, pair.set.root);
        }
        if (set.root) {
            fn_1_1CA30(&set, set.root);
        }
    }
    fn_1_1CE90(&result, &it->set, &value);
}

M726_CHPAIR *fn_1_1ADA8(M726_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_1CA30(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_16F68(pair);
        }
    }
    return pair;
}

M726_CHPAIR *fn_1_1AE3C(M726_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_1CA30(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_16F68(pair);
        }
    }
    return pair;
}

/* Unsubscribes value from every channel. */
void fn_1_1AED0(M726_TREE *map, void *value)
{
    M726_TREENODE *it = map->leftmost;
    M726_TREENODE *end = M726_TREE_END(map);
    while (it != end) {
        fn_1_1BE5C(&((M726_CHNODE *)it)->set, &value);
        fn_1_1C004(&it);
    }
}

void *fn_1_1AF60(void *owner)
{
    M726_BROADCASTER *bc;
    lbl_1_bss_C = owner;
    bc = fn_1_16E68(sizeof(M726_BROADCASTER));
    if (bc) {
        M726_BroadcasterInit(bc);
    }
    return owner;
}

void *fn_1_1B034(void *owner, s16 del)
{
    if (owner) {
        M726_BROADCASTER *bc = lbl_1_bss_68;
        if (bc) {
            M726_BroadcasterKill(bc);
            fn_1_16F68(bc);
        }
        if (owner) {
            lbl_1_bss_C = NULL;
        }
        if (del > 0) {
            fn_1_16F68(owner);
        }
    }
    return owner;
}

/* Advances the clock one frame and delivers the queued messages that are due. */
void fn_1_1B138(void)
{
    M726_BROADCASTER *bc = lbl_1_bss_68;
    float time;
    if (bc) {
        bc->frame++;
        time = fn_1_1EC64(bc->frame);
        bc->time = time;
        while (bc->queue.events.size) {
            M726_EVENT *event = bc->queue.events.data;
            if (event->time > time) {
                break;
            }
            fn_1_1B208(bc, (M726_EVMSG *)event);
            fn_1_1F7F0(&bc->queue);
        }
    }
}

static inline void M726_Dispatch(M726_BROADCASTER *bc, M726_EVMSG *msg)
{
    M726_CHNODE *it;
    fn_1_1BEF8(&it, &bc->channels, &msg->ch);
    if (it != (M726_CHNODE *)M726_TREE_END(&bc->channels) && it->set.size) {
        M726_EVFUNC func;
        M726_TREENODE *node;
        M726_TREENODE *end = M726_SET_END(&it->set);
        func.func = fn_1_1B3D0;
        func.msg = msg;
        for (node = it->set.leftmost; node != end; fn_1_1C004(&node)) {
            func.func((M726_EVRECV *)node->key, func.msg);
        }
    }
    else {
        printf("CEventBroadcaster::WARNING\nlistener not found in ch.%d\n", msg->ch);
    }
}

void fn_1_1B208(M726_BROADCASTER *bc, M726_EVMSG *msg)
{
    M726_Dispatch(bc, msg);
}

u8 fn_1_1B3D0(M726_EVRECV *recv, M726_EVMSG *msg)
{
    ((void (*)(M726_EVRECV *, M726_EVMSG *))recv->vtbl[3])(recv, msg);
    return 0;
}

static inline void M726_Send(M726_EVMSG *msg, float delay)
{
    M726_BROADCASTER *bc = lbl_1_bss_68;
    if (bc) {
        if (delay > 0.0f) {
            M726_EVENT event;
            float time = bc->time + delay;
            event.ch = msg->ch;
            event.p1 = msg->p1;
            event.p2 = msg->p2;
            event.time = time;
            fn_1_1F874(&bc->queue, &event);
        }
        else {
            M726_Dispatch(bc, msg);
        }
    }
}

void fn_1_1B410(M726_EVMSG *msg, float delay)
{
    M726_Send(msg, delay);
}

/* CEventReceiver ctor and dtor. */
M726_EVRECV *fn_1_1B68C(M726_EVRECV *recv)
{
    recv->vtbl = lbl_1_data_214;
    recv->vtbl = lbl_1_data_948;
    return recv;
}

M726_EVRECV *fn_1_1B6A8(M726_EVRECV *recv, s16 del)
{
    if (recv) {
        M726_BROADCASTER *bc;
        recv->vtbl = lbl_1_data_948;
        bc = lbl_1_bss_68;
        if (bc) {
            fn_1_1AED0(&bc->channels, recv);
        }
        if (recv) {
            recv->vtbl = lbl_1_data_214;
        }
        if (del > 0) {
            fn_1_16F68(recv);
        }
    }
    return recv;
}

void fn_1_1B794(M726_EVRECV *recv, s32 ch)
{
    fn_1_1ABFC(&lbl_1_bss_68->channels, ch, recv);
}

void fn_1_1B7E8(s32 ch, s32 p1, s32 p2, float delay)
{
    M726_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = p2;
    M726_Send(&msg, delay);
}

void fn_1_1BAAC(s32 ch, s32 p1, float delay)
{
    M726_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = 0;
    M726_Send(&msg, delay);
}

M726_TREE *fn_1_1BD64(M726_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1C0BC(map, (M726_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_16F68(map);
        }
    }
    return map;
}

M726_SET *fn_1_1BDE0(M726_SET *set, s16 del)
{
    if (set) {
        if (set->root) {
            fn_1_1CA30(set, set->root);
        }
        if (del > 0) {
            fn_1_16F68(set);
        }
    }
    return set;
}

/* set::erase(value): 1 if it was there. */
u8 fn_1_1BE5C(M726_SET *set, void **value)
{
    M726_TREENODE *it;
    fn_1_1D110(&it, set, value);
    if (it == M726_SET_END(set)) {
        return 0;
    }
    fn_1_1DC10(set, &it);
    return 1;
}

/* map::find (signed keys). */
void fn_1_1BEF8(M726_CHNODE **result, M726_TREE *map, s32 *ch)
{
    M726_CHNODE *node = (M726_CHNODE *)map->root;
    M726_CHNODE *lower = (M726_CHNODE *)M726_TREE_END(map);
    while (node) {
        if (!(node->ch < *ch)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == (M726_CHNODE *)M726_TREE_END(map) || *ch < lower->ch) {
        *result = (M726_CHNODE *)M726_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* iterator++ */
void fn_1_1C004(M726_TREENODE **it)
{
    *it = M726_TreeNext(*it);
}

/* Destroys a channel subtree with its listener sets. */
void fn_1_1C0BC(M726_TREE *map, M726_CHNODE *node)
{
    if (node->left) {
        fn_1_1C0BC(map, node->left);
    }
    if (node->right) {
        fn_1_1C0BC(map, node->right);
    }
    fn_1_1ADA8((M726_CHPAIR *)&node->ch, -1);
    fn_1_16F68(node);
}

void *fn_1_1C884(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1C88C(void *tree)
{
    return tree;
}

void *fn_1_1C890(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1C898(void *tree)
{
    return tree;
}

/* map::insert(pair) */
void fn_1_1C89C(M726_INSRESULT *result, M726_TREE *map, void *pair)
{
    M726_CHPAIR *value = pair;
    M726_CHNODE *found = NULL;
    M726_CHNODE *parent = (M726_CHNODE *)M726_TREE_END(map);
    M726_CHNODE *node = (M726_CHNODE *)map->root;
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
        result->node = fn_1_1D1F8(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void *fn_1_1C9F0(M726_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M726_TREE_END(map);
    return map;
}

void fn_1_1CA30(M726_SET *set, M726_TREENODE *node)
{
    if (node->left) {
        fn_1_1CA30(set, node->left);
    }
    if (node->right) {
        fn_1_1CA30(set, node->right);
    }
    fn_1_16F68(node);
}

/* set::insert(value) */
void fn_1_1CE90(M726_INSRESULT *result, M726_SET *set, void **value)
{
    M726_TREENODE *found = NULL;
    M726_TREENODE *parent = M726_SET_END(set);
    M726_TREENODE *node = set->root;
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
        result->node = fn_1_1D338(set, parent, left, leftmost, value);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

/* set copy constructor */
M726_SET *fn_1_1CFCC(M726_SET *dst, M726_SET *src)
{
    dst->size = src->size;
    dst->root = src->root;
    dst->leftmost = src->leftmost;
    if (src->root) {
        dst->root = fn_1_1D484(dst, src->root);
        M726_SET_PARENT(dst->root, M726_SET_END(dst));
        dst->leftmost = M726_TreeMin(dst->root);
    }
    else {
        dst->leftmost = M726_SET_END(dst);
    }
    return dst;
}

void *fn_1_1D0D0(M726_SET *set, u8 *comp, u8 *alloc)
{
    set->size = 0;
    set->root = NULL;
    set->leftmost = M726_SET_END(set);
    return set;
}

/* set::find */
void fn_1_1D110(M726_TREENODE **result, M726_SET *set, void **value)
{
    M726_TREENODE *node = set->root;
    M726_TREENODE *lower = M726_SET_END(set);
    while (node) {
        if (!(node->key < (u32)*value)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M726_SET_END(set) || (u32)*value < lower->key) {
        *result = M726_SET_END(set);
    }
    else {
        *result = lower;
    }
}

M726_CHNODE *fn_1_1D1F8(M726_TREE *map, M726_CHNODE *parent, u8 left, u8 leftmost, void *pair)
{
    M726_CHNODE *node;
    if (map->size > (u32)-2) {
        fprintf(M726_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_16E68(sizeof(M726_CHNODE));
    if (node == NULL) {
        fprintf(M726_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    fn_1_1ED10(&map->root, (M726_CHPAIR *)&node->ch, pair);
    M726_TreeLink(&map->size, &map->root, &map->leftmost, (M726_TREENODE *)parent, left, leftmost, (M726_TREENODE *)node);
    return node;
}

M726_TREENODE *fn_1_1D338(M726_SET *set, M726_TREENODE *parent, u8 left, u8 leftmost, void **value)
{
    M726_TREENODE *node;
    if (set->size > (u32)-2) {
        fprintf(M726_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_16E68(0x10);
    if (node == NULL) {
        fprintf(M726_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = (u32)*value;
    }
    M726_TreeLink(&set->size, &set->root, &set->leftmost, parent, left, leftmost, node);
    return node;
}

/* Copies a listener subtree. */
M726_TREENODE *fn_1_1D484(M726_SET *set, M726_TREENODE *src)
{
    M726_TREENODE *node = fn_1_16E68(0x10);
    if (node == NULL) {
        fprintf(M726_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    node->right = NULL;
    node->left = NULL;
    node->key = src->key;
    node->parentColor = (node->parentColor & ~1) | (src->parentColor & 1);
    if (src->left) {
        node->left = fn_1_1D484(set, src->left);
        M726_SET_PARENT(node->left, node);
    }
    if (src->right) {
        node->right = fn_1_1D484(set, src->right);
        M726_SET_PARENT(node->right, node);
    }
    return node;
}

void fn_1_1DB74(u32 *parentColor, u8 red)
{
    if (red) {
        *parentColor |= 1;
    }
    else {
        *parentColor &= ~1;
    }
}

void fn_1_1DBA0(M726_TREENODE *node, u8 red)
{
    if (red) {
        node->parentColor |= 1;
    }
    else {
        node->parentColor &= ~1;
    }
}

u8 fn_1_1DBCC(M726_TREENODE *node)
{
    return (node->parentColor & 1) != 0;
}

void fn_1_1DBFC(u32 *parentColor, M726_TREENODE *parent)
{
    *parentColor = (u32)parent | (*parentColor & 1);
}

/* set::erase(iterator) */
void fn_1_1DC10(M726_SET *set, M726_TREENODE **it)
{
    M726_TREENODE *node = *it;
    if (*it == set->leftmost) {
        *it = M726_TreeNext(*it);
        set->leftmost = *it;
    }
    fn_1_1DD4C(node, set->root);
    fn_1_16F68(node);
    set->size--;
}

/* Unlinks z from the tree whose root is given and restores the red-black rules. */
void fn_1_1DD4C(M726_TREENODE *z, M726_TREENODE *root)
{
    M726_TREENODE *y = z;
    M726_TREENODE *x;
    M726_TREENODE *xParent;
    M726_TREENODE *w;
    M726_TREENODE *zParent;
    u32 color;

    if (y->left == NULL) {
        x = y->right;
    }
    else if (y->right == NULL) {
        x = y->left;
    }
    else {
        y = M726_TreeMin(y->right);
        x = y->right;
    }
    zParent = M726_TREE_PARENT(z);
    if (y != z) {
        M726_SET_PARENT(z->left, y);
        y->left = z->left;
        if (y != z->right) {
            xParent = M726_TREE_PARENT(y);
            if (x) {
                M726_SET_PARENT(x, xParent);
            }
            xParent->left = x;
            y->right = z->right;
            M726_SET_PARENT(z->right, y);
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
            M726_SET_PARENT(x, xParent);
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
    if (M726_TREE_RED(z)) {
        return;
    }
    while (x != root && (x == NULL || !M726_TREE_RED(x))) {
        if (x == xParent->left) {
            w = xParent->right;
            if (M726_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_16A78(xParent, &root);
                w = xParent->right;
            }
            if ((w->left == NULL || !M726_TREE_RED(w->left)) && (w->right == NULL || !M726_TREE_RED(w->right))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M726_TREE_PARENT(xParent);
            }
            else {
                if (w->right == NULL || !M726_TREE_RED(w->right)) {
                    if (w->left) {
                        w->left->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_169B0(w, &root);
                    w = xParent->right;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->right) {
                    w->right->parentColor &= ~1;
                }
                fn_1_16A78(xParent, &root);
                break;
            }
        }
        else {
            w = xParent->left;
            if (M726_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_169B0(xParent, &root);
                w = xParent->left;
            }
            if ((w->right == NULL || !M726_TREE_RED(w->right)) && (w->left == NULL || !M726_TREE_RED(w->left))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M726_TREE_PARENT(xParent);
            }
            else {
                if (w->left == NULL || !M726_TREE_RED(w->left)) {
                    if (w->right) {
                        w->right->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_16A78(w, &root);
                    w = xParent->left;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->left) {
                    w->left->parentColor &= ~1;
                }
                fn_1_169B0(xParent, &root);
                break;
            }
        }
    }
    if (x) {
        x->parentColor &= ~1;
    }
}

void *fn_1_1EB2C(void *pair, s32 ch, M726_SET *set)
{
    M726_CHPAIR *p = pair;
    p->ch = ch;
    fn_1_1CFCC(&p->set, set);
    return p;
}

M726_SET *fn_1_1EB84(M726_SET *set, s16 del)
{
    if (set) {
        if (set && set->root) {
            fn_1_1CA30(set, set->root);
        }
        if (del > 0) {
            fn_1_16F68(set);
        }
    }
    return set;
}

void *fn_1_1EC08(void *owner, s16 del)
{
    if (owner) {
        lbl_1_bss_C = NULL;
        if (del > 0) {
            fn_1_16F68(owner);
        }
    }
    return owner;
}

/* Frames to seconds. */
float fn_1_1EC64(float frames)
{
    return 0.016666666666666666 * frames;
}

void fn_1_1EC7C(void *alloc) { }
void fn_1_1EC80(void *alloc) { }
void fn_1_1EC84(void *alloc) { }
void fn_1_1EC88(void *alloc) { }
void fn_1_1EC8C(void *alloc) { }

void fn_1_1EC90(void *alloc, void *ptr)
{
    fn_1_16F68(ptr);
}

void fn_1_1ECB8(void *alloc) { }

void fn_1_1ECBC(void *alloc, void *ptr)
{
    fn_1_16F68(ptr);
}

void fn_1_1ECE4(void *alloc, void *pair)
{
    fn_1_1ADA8(pair, -1);
}

void fn_1_1ED10(void *alloc, M726_CHPAIR *dst, M726_CHPAIR *src)
{
    if (dst) {
        fn_1_1ED64(dst, src);
    }
}

void *fn_1_1ED64(M726_CHPAIR *dst, M726_CHPAIR *src)
{
    dst->ch = src->ch;
    fn_1_1EDB0(&dst->set, &src->set);
    return dst;
}

M726_SET *fn_1_1EDB0(M726_SET *dst, M726_SET *src)
{
    fn_1_1CFCC(dst, src);
    return dst;
}

void fn_1_1EDEC(void *alloc, u32 *ptr, u32 *value)
{
    if (ptr) {
        *ptr = *value;
    }
}

void *fn_1_1EE20(void *alloc, u32 num)
{
    void *ptr = fn_1_16E68(num * 16);
    if (ptr == NULL) {
        fprintf(M726_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    return ptr;
}

void *fn_1_1EE84(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1EF10(vec);
        if (vec->data) {
            fn_1_16F68(vec->data);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

void fn_1_1EF10(M726_VECTOR *vec)
{
    vec->size = 0;
}

/* vector::assign(first, last) into an empty vector */
void fn_1_1EF6C(M726_VECTOR *vec, M726_EVENT *first, M726_EVENT *last, u8 *alloc)
{
    u32 num = last - first;
    if (num) {
        M726_EVENT *data;
        u32 i;
        if (num > 0x0FFFFFFF) {
            fprintf(M726_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_16E68(num * sizeof(M726_EVENT));
        if (data == NULL) {
            fprintf(M726_STDERR, "Memory allocation failure");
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

void fn_1_1F0EC(M726_VECTOR *vec, M726_EVENT *pos, s32 num, M726_EVENT *value)
{
    M726_VectorInsert(vec, pos, num, value, sizeof(M726_EVENT), 0x0FFFFFFF);
}

/* priority_queue::pop */
void fn_1_1F7F0(M726_EVQUEUE *queue)
{
    u8 comp = queue->comp;
    M726_EVENT *data = queue->events.data;
    fn_1_1FB14(data, data + queue->events.size, &comp);
    queue->events.size--;
}

/* priority_queue::push */
void fn_1_1F874(M726_EVQUEUE *queue, M726_EVENT *event)
{
    u8 comp;
    M726_EVENT *data;
    fn_1_1F0EC(&queue->events, (M726_EVENT *)queue->events.data + queue->events.size, 1, event);
    comp = queue->comp;
    data = queue->events.data;
    fn_1_1F9EC(data, data + queue->events.size, &comp);
}

M726_EVQUEUE *fn_1_1F908(M726_EVQUEUE *queue, u8 *comp, M726_VECTOR *src)
{
    u8 alloc;
    u8 heapComp;
    M726_EVENT *data;
    queue->events.cap = 0;
    queue->events.size = 0;
    queue->events.data = NULL;
    data = src->data;
    fn_1_1EF6C(&queue->events, data, data + src->size, &alloc);
    queue->comp = *comp;
    heapComp = queue->comp;
    data = queue->events.data;
    fn_1_1FC38(data, data + queue->events.size, &heapComp);
    return queue;
}

/* push_heap: the earliest time on top. */
void fn_1_1F9EC(M726_EVENT *first, M726_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 hole;
    s32 parent;
    M726_EVENT value;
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
void fn_1_1FB14(M726_EVENT *first, M726_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    M726_EVENT value;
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
        fn_1_1FDC0(first, num, 0, &value, comp);
    }
}

/* make_heap */
void fn_1_1FC38(M726_EVENT *first, M726_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 parent;
    if (num < 2) {
        return;
    }
    for (parent = (num - 2) / 2;; parent--) {
        s32 child = 2 * parent + 2;
        M726_EVENT value;
        if (child == num || first[child].time > first[child - 1].time) {
            child--;
        }
        if (first[parent].time > first[child].time) {
            value = first[parent];
            first[parent] = first[child];
            fn_1_1FDC0(first, num, child, &value, comp);
        }
        if (parent == 0) {
            break;
        }
    }
}

/* Sifts value down from hole. */
void fn_1_1FDC0(M726_EVENT *first, s32 len, s32 hole, M726_EVENT *value, u8 *comp)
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

extern M726_GOBJMAN *lbl_1_bss_4; /* game.c */

void *lbl_1_data_A10[4] = { NULL, NULL, fn_1_20C9C, NULL };

void *fn_1_1FEAC(void *a, void *b)
{
    return b;
}

void fn_1_1FEB4(char *msg)
{
    fprintf(M726_STDERR, msg);
    fn_800F6464();
}

/* ---- Event dispatcher: a receiver that passes each event on to the handlers registered for
 * its first parameter (a std::multimap<s32, handler *>). Not in m702. ---- */

void *lbl_1_data_9C8[4] = { NULL, NULL, fn_1_1FF84, fn_1_2012C };

M726_EVDISPATCH *fn_1_1FEF0(M726_EVDISPATCH *disp, s32 ch)
{
    M726_TREE *tree;
    u8 comp;
    u8 alloc;

    fn_1_1B68C(&disp->base);
    disp->base.vtbl = lbl_1_data_9C8;
    tree = fn_1_16E68(sizeof(M726_TREE));
    if (tree != NULL) {
        tree = fn_1_20A10(tree, &comp, &alloc);
    }
    disp->handlers = tree;
    fn_1_1B794(&disp->base, ch);
    return disp;
}

static inline void M726_HandlersKill(M726_TREE *tree)
{
    if (tree != NULL) {
        if (tree != NULL && tree != NULL && tree->root != NULL) {
            fn_1_204D0(tree, tree->root);
        }
        fn_1_16F68(tree);
    }
}

M726_EVDISPATCH *fn_1_1FF84(M726_EVDISPATCH *disp, s16 del)
{
    M726_TREE *tree;
    M726_TREENODE *it;
    M726_TREENODE *end;
    M726_EVHANDLER *handler;

    if (disp != NULL) {
        disp->base.vtbl = lbl_1_data_9C8;
        tree = disp->handlers;
        it = tree->leftmost;
        end = M726_TREE_END(tree);
        while (it != end) {
            handler = it->value;
            if (handler != NULL) {
                handler = ((M726_EVHANDLER *(*)(M726_EVHANDLER *, s16))handler->vtbl[2])(handler, 1);
            }
            fn_1_1C004(&it);
        }
        if (&disp->handlers != NULL) {
            M726_HandlersKill(disp->handlers);
        }
        fn_1_1B6A8(&disp->base, 0);
        if (del > 0) {
            fn_1_16F68(disp);
        }
    }
    return disp;
}

/* Registers handler for events whose first parameter is key. */
void fn_1_200C4(M726_EVDISPATCH *disp, M726_EVHANDLER *handler, s32 key)
{
    M726_TREEPAIR pair;
    M726_TREENODE *result;

    pair.key = key;
    pair.value = handler;
    fn_1_2093C(&result, disp->handlers, &pair);
}

void fn_1_2012C(M726_EVDISPATCH *disp, M726_EVMSG *msg)
{
    M726_TREE *tree = disp->handlers;
    M726_TREENODE *it;
    M726_TREENODE *last;
    M726_EVHANDLER *handler;

    fn_1_203A0(&it, tree, &msg->p1);
    fn_1_20438(&last, tree, &msg->p1);
    while (it != last) {
        handler = it->value;
        ((void (*)(M726_EVHANDLER *, M726_EVMSG *))handler->vtbl[3])(handler, msg);
        fn_1_1C004(&it);
    }
}

M726_TREE **fn_1_201D4(M726_TREE **owner, s16 del)
{
    if (owner != NULL) {
        M726_HandlersKill(*owner);
        if (del > 0) {
            fn_1_16F68(owner);
        }
    }
    return owner;
}

M726_TREE *fn_1_20274(M726_TREE *tree, s16 del)
{
    if (tree != NULL) {
        if (tree != NULL && tree->root != NULL) {
            fn_1_204D0(tree, tree->root);
        }
        if (del > 0) {
            fn_1_16F68(tree);
        }
    }
    return tree;
}

void fn_1_202F8(void *alloc, M726_TREENODE *node)
{
    fn_1_16F68(node);
}

void fn_1_20320(void *alloc, M726_TREEPAIR *pair) { }

M726_TREE *fn_1_20324(M726_TREE *tree, s16 del)
{
    if (tree != NULL) {
        if (tree->root != NULL) {
            fn_1_204D0(tree, tree->root);
        }
        if (del > 0) {
            fn_1_16F68(tree);
        }
    }
    return tree;
}

/* lower_bound */
M726_TREENODE **fn_1_203A0(M726_TREENODE **result, M726_TREE *tree, s32 *key)
{
    M726_TREENODE *node = tree->root;
    M726_TREENODE *lower = M726_TREE_END(tree);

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
M726_TREENODE **fn_1_20438(M726_TREENODE **result, M726_TREE *tree, s32 *key)
{
    M726_TREENODE *node = tree->root;
    M726_TREENODE *upper = M726_TREE_END(tree);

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
void fn_1_204D0(M726_TREE *tree, M726_TREENODE *node)
{
    if (node->left != NULL) {
        fn_1_204D0(tree, node->left);
    }
    if (node->right != NULL) {
        fn_1_204D0(tree, node->right);
    }
    fn_1_20320(fn_1_20938(tree), (M726_TREEPAIR *)&node->key);
    fn_1_202F8(fn_1_20930(tree), node);
}

void *fn_1_20930(M726_TREE *tree)
{
    return &tree->root;
}

void *fn_1_20938(M726_TREE *tree)
{
    return tree;
}

/* insert (equal keys allowed) */
M726_TREENODE **fn_1_2093C(M726_TREENODE **result, M726_TREE *tree, M726_TREEPAIR *pair)
{
    M726_TREENODE *parent = M726_TREE_END(tree);
    M726_TREENODE *node = tree->root;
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
    *result = fn_1_20A50(tree, parent, left, leftmost, pair);
    return result;
}

M726_TREE *fn_1_20A10(M726_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M726_TREE_END(tree);
    return tree;
}

M726_TREENODE *fn_1_20A50(M726_TREE *tree, M726_TREENODE *parent, u8 left, u8 leftmost, M726_TREEPAIR *pair)
{
    M726_TREENODE *node;

    if (tree->size > (u32)-2) {
        fprintf(M726_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_16E68(sizeof(M726_TREENODE));
    if (node == NULL) {
        fprintf(M726_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M726_TreeLink(&tree->size, &tree->root, &tree->leftmost, parent, left, leftmost, node);
    return node;
}

void fn_1_20BB8(void *alloc) { }

void fn_1_20BBC(void *alloc) { }

/* CEventListener: a list node in the game object manager under its event id. */
M726_LISTENER *fn_1_20BC0(M726_LISTENER *obj, s32 eventId)
{
    fn_1_23260(&obj->node);
    obj->vtbl = lbl_1_data_A10;
    obj->eventId = eventId;
    fn_1_21044(lbl_1_bss_4, obj);
    return obj;
}

M726_LISTENER *fn_1_20C44(M726_LISTENER *obj, s16 del)
{
    if (obj) {
        fn_1_2326C(&obj->node, 0);
        if (del > 0) {
            fn_1_16F68(obj);
        }
    }
    return obj;
}

M726_LISTENER *fn_1_20C9C(M726_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_A10;
        if (obj) {
            fn_1_2326C(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_16F68(obj);
        }
    }
    return obj;
}

M726_GOBJMAN *fn_1_20D08(M726_GOBJMAN *man)
{
    u8 comp[6];
    lbl_1_bss_4 = man;
    fn_1_224FC(&man->lists, &comp[4], &comp[5]);
    fn_1_22AFC(&man->pre, &comp[2], &comp[3]);
    fn_1_22AFC(&man->post, &comp[0], &comp[1]);
    return man;
}

M726_TREE *fn_1_20D94(M726_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_2253C(map, map->root);
        }
        if (del > 0) {
            fn_1_16F68(map);
        }
    }
    return map;
}

/* Deletes every object still registered, then the lists and the hooks. */
M726_GOBJMAN *fn_1_20E18(M726_GOBJMAN *man, s16 del)
{
    if (man) {
        M726_TREENODE *it = man->lists.leftmost;
        M726_TREENODE *end = M726_TREE_END(&man->lists);
        while (it != end) {
            M726_LINKNODE *head = it->value;
            M726_LINKNODE *head2;
            while (!(head->next == head && head->next == head->prev)) {
                M726_LISTENER *obj = (M726_LISTENER *)head->prev;
                if (obj) {
                    ((void *(*)(M726_LISTENER *, s16))obj->vtbl[2])(obj, 1);
                }
            }
            head2 = it->value;
            if (head2) {
                fn_1_2326C(head2, 0);
                fn_1_16F68(head2);
            }
            fn_1_1C004(&it);
        }
        if (&man->post && &man->post && man->post.root) {
            fn_1_2253C(&man->post, man->post.root);
        }
        if (&man->pre && &man->pre && man->pre.root) {
            fn_1_2253C(&man->pre, man->pre.root);
        }
        if (man && man && man->lists.root) {
            fn_1_21F3C(&man->lists, man->lists.root);
        }
        if (man) {
            lbl_1_bss_4 = NULL;
        }
        if (del > 0) {
            fn_1_16F68(man);
        }
    }
    return man;
}

/* Adds obj to the list of its event id, making the list the first time. */
void fn_1_21044(M726_GOBJMAN *man, M726_LISTENER *obj)
{
    M726_TREENODE *it;
    s32 id = obj->eventId;
    fn_1_21AB8(&it, &man->lists, &id);
    if (it == M726_TREE_END(&man->lists)) {
        M726_LINKNODE *head = fn_1_16E68(sizeof(M726_LINKNODE));
        M726_TREEPAIR pair;
        M726_INSRESULT result;
        if (head) {
            fn_1_23260(head);
        }
        pair.key = obj->eventId;
        pair.value = head;
        fn_1_223A8(&result, &man->lists, &pair);
        it = result.node;
    }
    fn_1_23324(&obj->node, it->value);
}

void fn_1_2112C(M726_LINKNODE *node)
{
    M726_LISTENER *obj = (M726_LISTENER *)node;
    ((void (*)(M726_LISTENER *))obj->vtbl[3])(obj);
}

/* Runs one event id: its pre hook, every object's update, its post hook. */
void fn_1_21160(M726_GOBJMAN *man, M726_TREEPAIR *pair)
{
    s32 id = pair->key;
    M726_TREENODE *it;
    if (fn_1_21718(id)) {
        fn_1_21E30(&it, &man->pre, &id);
        if (it != M726_TREE_END(&man->pre)) {
            ((void (*)(void))fn_1_21BC4(&man->pre, &id)->value)();
        }
        fn_1_22FA4(pair->value, fn_1_2112C);
        fn_1_21E30(&it, &man->post, &id);
        if (it != M726_TREE_END(&man->post)) {
            ((void (*)(void))fn_1_21BC4(&man->post, &id)->value)();
        }
    }
}

/* Runs every event id in order. */
void fn_1_212CC(void)
{
    M726_GOBJMAN *man = lbl_1_bss_4;
    M726_TREENODE *it = man->lists.leftmost;
    M726_TREENODE *end = M726_TREE_END(&man->lists);
    while (it != end) {
        fn_1_21160(man, (M726_TREEPAIR *)&it->key);
        fn_1_1C004(&it);
    }
}

static inline void M726_HookSet(M726_TREE *map, s32 id, void (*func)(void))
{
    if (func == NULL) {
        fn_1_21CEC(map, &id);
    }
    else {
        M726_TREENODE *it;
        fn_1_21E30(&it, map, &id);
        if (it == M726_TREE_END(map)) {
            M726_TREEPAIR pair;
            M726_INSRESULT result;
            pair.key = id;
            pair.value = func;
            fn_1_229A8(&result, map, &pair);
        }
        else {
            fn_1_21BC4(map, &id)->value = func;
        }
    }
}

void fn_1_2147C(s32 id, void (*func)(void))
{
    M726_HookSet(&lbl_1_bss_4->pre, id, func);
}

void fn_1_21584(s32 id, void (*func)(void))
{
    M726_HookSet(&lbl_1_bss_4->post, id, func);
}

static inline M726_LINKNODE *M726_ListGet(s32 id)
{
    M726_GOBJMAN *man = lbl_1_bss_4;
    M726_TREENODE *it;
    fn_1_21AB8(&it, &man->lists, &id);
    if (it == M726_TREE_END(&man->lists)) {
        return NULL;
    }
    return it->value;
}

M726_LINKNODE *fn_1_2168C(s32 id)
{
    return M726_ListGet(id);
}

/* Number of objects with the event id. */
s32 fn_1_21718(s32 id)
{
    M726_LINKNODE *head = M726_ListGet(id);
    M726_LINKNODE *node;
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
void fn_1_2180C(s32 id, M726_VECTOR *out)
{
    M726_LINKNODE *head;
    M726_LINKNODE *node;
    out->size = 0;
    head = M726_ListGet(id);
    if (head) {
        for (node = head->next; node != head; node = node->next) {
            fn_1_44A4(out, (u32 *)out->data + out->size, 1, (u32 *)&node);
        }
    }
}

M726_TREE *fn_1_2193C(M726_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_2253C(map, map->root);
        }
        if (del > 0) {
            fn_1_16F68(map);
        }
    }
    return map;
}

M726_TREE *fn_1_219B8(M726_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_21F3C(map, map->root);
        }
        if (del > 0) {
            fn_1_16F68(map);
        }
    }
    return map;
}

M726_TREE *fn_1_21A3C(M726_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_21F3C(map, map->root);
        }
        if (del > 0) {
            fn_1_16F68(map);
        }
    }
    return map;
}

/* map<s32, ...>::find */
static inline void M726_MapFindS32(M726_TREENODE **result, M726_TREE *map, s32 *key)
{
    M726_TREENODE *node = map->root;
    M726_TREENODE *lower = M726_TREE_END(map);
    while (node) {
        if (!((s32)node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M726_TREE_END(map) || *key < (s32)lower->key) {
        *result = M726_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* map<s32, ...>::insert: the parent for a new key, or the node holding it. */
static inline M726_TREENODE *M726_MapInsertPosS32(M726_TREE *map, s32 key, M726_TREENODE **parentp, u8 *leftp, u8 *leftmostp)
{
    M726_TREENODE *found = NULL;
    M726_TREENODE *parent = M726_TREE_END(map);
    M726_TREENODE *node = map->root;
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

void fn_1_21AB8(M726_TREENODE **result, M726_TREE *map, s32 *key)
{
    M726_MapFindS32(result, map, key);
}

/* operator[] */
M726_TREEPAIR *fn_1_21BC4(M726_TREE *map, s32 *key)
{
    M726_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M726_TREENODE *found = M726_MapInsertPosS32(map, *key, &parent, &left, &leftmost);
    if (found == NULL) {
        M726_TREEPAIR pair;
        pair.key = *key;
        pair.value = NULL;
        return (M726_TREEPAIR *)&fn_1_22CA4(map, parent, left, leftmost, &pair)->key;
    }
    return (M726_TREEPAIR *)&found->key;
}

/* erase(key) */
u8 fn_1_21CEC(M726_TREE *map, s32 *key)
{
    M726_TREENODE *it;
    M726_MapFindS32(&it, map, key);
    if (it == M726_TREE_END(map)) {
        return 0;
    }
    fn_1_22E0C(map, &it);
    return 1;
}

void fn_1_21E30(M726_TREENODE **result, M726_TREE *map, s32 *key)
{
    M726_MapFindS32(result, map, key);
}

void fn_1_21F3C(M726_TREE *map, M726_TREENODE *node)
{
    if (node->left) {
        fn_1_21F3C(map, node->left);
    }
    if (node->right) {
        fn_1_21F3C(map, node->right);
    }
    fn_1_16F68(node);
}

void *fn_1_2239C(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_223A4(void *tree)
{
    return tree;
}

void fn_1_223A8(M726_INSRESULT *result, M726_TREE *map, M726_TREEPAIR *pair)
{
    M726_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M726_TREENODE *found = M726_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_22B3C(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_224FC(M726_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M726_TREE_END(map);
}

void fn_1_2253C(M726_TREE *map, M726_TREENODE *node)
{
    if (node->left) {
        fn_1_2253C(map, node->left);
    }
    if (node->right) {
        fn_1_2253C(map, node->right);
    }
    fn_1_16F68(node);
}

void *fn_1_2299C(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_229A4(void *tree)
{
    return tree;
}

void fn_1_229A8(M726_INSRESULT *result, M726_TREE *map, M726_TREEPAIR *pair)
{
    M726_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M726_TREENODE *found = M726_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_22CA4(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_22AFC(M726_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M726_TREE_END(map);
}

static inline M726_TREENODE *M726_MapNodeNew(M726_TREE *map, M726_TREENODE *parent, u8 left, u8 leftmost, M726_TREEPAIR *pair)
{
    M726_TREENODE *node;
    if (map->size > (u32)-2) {
        fprintf(M726_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_16E68(sizeof(M726_TREENODE));
    if (node == NULL) {
        fprintf(M726_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M726_TreeLink(&map->size, &map->root, &map->leftmost, parent, left, leftmost, node);
    return node;
}

M726_TREENODE *fn_1_22B3C(M726_TREE *map, M726_TREENODE *parent, u8 left, u8 leftmost, M726_TREEPAIR *pair)
{
    return M726_MapNodeNew(map, parent, left, leftmost, pair);
}

M726_TREENODE *fn_1_22CA4(M726_TREE *map, M726_TREENODE *parent, u8 left, u8 leftmost, M726_TREEPAIR *pair)
{
    return M726_MapNodeNew(map, parent, left, leftmost, pair);
}

/* erase(iterator) */
void fn_1_22E0C(M726_TREE *map, M726_TREENODE **it)
{
    M726_TREENODE *node = *it;
    if (*it == map->leftmost) {
        *it = M726_TreeNext(*it);
        map->leftmost = *it;
    }
    fn_1_1DD4C(node, map->root);
    fn_1_16F68(node);
    map->size--;
}

void *fn_1_22F48(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_4 = NULL;
        if (del > 0) {
            fn_1_16F68(obj);
        }
    }
    return obj;
}

/* Calls func on every node; each node is moved back to the list first, so func may unlink it. */
void fn_1_22FA4(M726_LINKNODE *list, void (*func)(M726_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M726_LINKNODE tmp;
        fn_1_23260(&tmp);
        fn_1_23354(list, &tmp);
        while (!(tmp.next == &tmp && tmp.next == tmp.prev)) {
            M726_LINKNODE *node = tmp.next;
            fn_1_232D0(node);
            fn_1_23324(node, list);
            func(node);
        }
        fn_1_2326C(&tmp, 0);
    }
}

M726_LINKNODE *fn_1_23094(M726_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_2326C(node, 0);
        if (del > 0) {
            fn_1_16F68(node);
        }
    }
    return node;
}

void fn_1_230EC(void *alloc) { }
void fn_1_230F0(void *alloc) { }
void fn_1_230F4(void *alloc) { }
void fn_1_230F8(void *alloc) { }

void fn_1_230FC(void *alloc, void *ptr)
{
    fn_1_16F68(ptr);
}

void fn_1_23124(void *alloc) { }

void fn_1_23128(void *alloc, void *ptr)
{
    fn_1_16F68(ptr);
}

void fn_1_23150(void *alloc) { }

M726_HOOKOBJ *fn_1_231A8(M726_HOOKOBJ *obj, s16 del);
void *lbl_1_data_A88[4] = { NULL, NULL, fn_1_231A8, NULL };

/* from m777DLL/lib:fn_1_1AAE0 */
M726_HOOKOBJ *fn_1_23154(M726_HOOKOBJ *obj)
{
    fn_1_24974(&obj->model, fn_1_2321C);
    obj->vtbl = lbl_1_data_A88;
    fn_1_2527C(&obj->model, obj);
    return obj;
}

/* from m777DLL/lib:fn_1_1AB34 */
M726_HOOKOBJ *fn_1_231A8(M726_HOOKOBJ *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_A88;
        if (obj && obj) {
            fn_1_24CF4(&obj->model, -1);
        }
        if (del > 0) {
            fn_1_16F68(obj);
        }
    }
    return obj;
}

/* from m777DLL/lib:fn_1_1ABA8 */
void fn_1_2321C(HU3D_MODEL *model, Mtx *mtx)
{
    M726_HOOKOBJ *obj = model->hookData;
    ((void (*)(M726_HOOKOBJ *, Mtx *))obj->vtbl[3])(obj, mtx);
}

void fn_1_23260(M726_LINKNODE *node)
{
    node->next = node;
    node->prev = node;
}

M726_LINKNODE *fn_1_2326C(M726_LINKNODE *node, s16 del)
{
    if (node) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        if (del > 0) {
            fn_1_16F68(node);
        }
    }
    return node;
}

void fn_1_232D0(M726_LINKNODE *node)
{
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = node;
    node->prev = node;
}

/* Links node right after head. */
void fn_1_232F4(M726_LINKNODE *node, M726_LINKNODE *head)
{
    node->prev = head;
    node->next = head->next;
    head->next->prev = node;
    head->next = node;
}

/* Links node right before head (the end of the list). */
void fn_1_23324(M726_LINKNODE *node, M726_LINKNODE *head)
{
    node->next = head;
    node->prev = head->prev;
    head->prev->next = node;
    head->prev = node;
}

/* Moves every node of src to the end of dst. */
void fn_1_23354(M726_LINKNODE *src, M726_LINKNODE *dst)
{
    if (!(src->next == src && src->next == src->prev)) {
        M726_LINKNODE *first = src->next;
        M726_LINKNODE *last = src->prev;
        src->next = src;
        src->prev = src;
        first->prev = dst->prev;
        last->next = dst;
        dst->prev->next = first;
        dst->prev = last;
    }
}

/* list::sort(comp) */
void fn_1_233DC(M726_LINKNODE *list, u8 (*comp)(M726_LINKNODE *, M726_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M726_LINKNODE *node;
        M726_LINKNODE *prev;
        list->prev->next = NULL;
        node = fn_1_23494(comp, list->next);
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
M726_LINKNODE *fn_1_23494(u8 (*comp)(M726_LINKNODE *, M726_LINKNODE *), M726_LINKNODE *list)
{
    M726_LINKNODE *second;
    if (list == NULL) {
        return NULL;
    }
    if (list->next == NULL) {
        return list;
    }
    second = fn_1_23B3C(&list);
    list = fn_1_23494(comp, list);
    second = fn_1_23494(comp, second);
    return fn_1_23B90(comp, list, second);
}

/* Splits the chain in half and returns the second half. */
M726_LINKNODE *fn_1_23B3C(M726_LINKNODE **list)
{
    M726_LINKNODE *fast = *list;
    M726_LINKNODE *second;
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

M726_LINKNODE *fn_1_23B90(u8 (*comp)(M726_LINKNODE *, M726_LINKNODE *), M726_LINKNODE *a, M726_LINKNODE *b)
{
    M726_LINKNODE head;
    M726_LINKNODE *tail = &head;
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

extern M726_MGCORE *lbl_1_bss_2C; /* game.c */
u8 lbl_1_bss_7C;
u8 lbl_1_bss_7D;
s32 lbl_1_bss_74;

void *lbl_1_data_A98[6] = { NULL, NULL, fn_1_23CC0, NULL, fn_1_24774, NULL };

#define M726_GW_MGNO (*(u16 *)((u8 *)&GwSystem + 0x40))

M726_MGCORE *fn_1_23C3C(M726_MGCORE *core)
{
    s32 i;
    lbl_1_bss_2C = core;
    core->vtbl = lbl_1_data_A98;
    core->timer = 0;
    core->retVal = 1;
    fn_1_290A4();
    for (i = 0; i < 8; i++) {
        core->players[i] = -1;
    }
    return core;
}

/* On a minigame that is not a 1-player one, the players listed as winners get unk32 = 10. */
M726_MGCORE *fn_1_23CC0(M726_MGCORE *core, s16 del)
{
    if (core) {
        core->vtbl = lbl_1_data_A98;
        if (MgDataTbl[M726_GW_MGNO].type != 3) {
            M726_MGCORE *cur = lbl_1_bss_2C;
            s32 i;
            for (i = 0; i < 8; i++) {
                s32 player = cur->players[i];
                if (player >= 0 && !_CheckFlag(0x10010)) {
                    GwPlayer[player].unk32 = 10;
                }
            }
        }
        if (core) {
            lbl_1_bss_2C = NULL;
        }
        if (del > 0) {
            fn_1_16F68(core);
        }
    }
    return core;
}

void fn_1_23DC8(M726_MGCORE *core, s32 objMax, s32 prio)
{
    OMOBJMAN *objman = omInitObjMan(objMax, prio);
    omGameSysInit(objman);
    ((void (*)(M726_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_23EC8);
}

void fn_1_23E4C(M726_MGCORE *core)
{
    OMOBJMAN *objman = MgActorObjectSetup();
    ((void (*)(M726_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_23EC8);
}

/* Leave the music playing on exit. */
void fn_1_23EB4(void)
{
    lbl_1_bss_7D = 1;
}

void fn_1_23EC8(OMOBJ *obj)
{
    if (omSysExitReq && !WipeCheckEnd()) {
        fn_1_24584();
        if (!lbl_1_bss_7D) {
            HuAudFadeOut(1000);
        }
        obj->objFunc = fn_1_23FD8;
    }
    else {
        fn_1_23F6C(lbl_1_bss_2C);
    }
}

static inline u8 M726_CoreUpdate(M726_MGCORE *core)
{
    u8 done;
    ((void (*)(M726_MGCORE *))core->vtbl[4])(core);
    done = FALSE;
    if (core->timer > 0 && --core->timer == 0) {
        done = TRUE;
    }
    return done;
}

u8 fn_1_23F6C(M726_MGCORE *core)
{
    return M726_CoreUpdate(core);
}

void fn_1_23FD8(OMOBJ *obj)
{
    M726_MGCORE *core = lbl_1_bss_2C;
    if (WipeCheckEnd()) {
        M726_CoreUpdate(core);
    }
    else {
        s32 ret;
        ((void (*)(M726_MGCORE *))core->vtbl[5])(core);
        if (core) {
            ((void *(*)(M726_MGCORE *, s16))core->vtbl[2])(core, 1);
        }
        CharModelKill(-1);
        if (!lbl_1_bss_7C) {
            ret = 1;
        }
        else {
            ret = core->retVal;
        }
        omOvlReturnEx(ret, 1);
    }
}

/* Adds a winner. */
void fn_1_240D4(s32 player)
{
    s32 *players = lbl_1_bss_2C->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (players[i] < 0) {
            players[i] = player;
            break;
        }
    }
}

BOOL fn_1_24148(s32 player)
{
    s32 *players = lbl_1_bss_2C->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (player == players[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_241BC(void)
{
    M726_MGCORE *core = lbl_1_bss_2C;
    core->gmesId = GMesCreate(2, 0);
}

void fn_1_2421C(void)
{
    M726_MGCORE *core = lbl_1_bss_2C;
    core->gmesId = GMesCreate(2, 1);
}

u8 fn_1_2427C(void)
{
    M726_MGCORE *core = lbl_1_bss_2C;
    u8 done = FALSE;
    if (!GMesStatGet(-1) && core->timer == 0) {
        done = TRUE;
    }
    return done;
}

/* Shows the winners, sorted by team then by player. */
void fn_1_242F8(void)
{
    M726_MGCORE *core = lbl_1_bss_2C;
    s32 *players;
    s32 num;
    s32 i;
    s32 j;
    s32 charNo[8];
    core->timer = lbl_1_bss_74;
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

void fn_1_244D8(s32 mes)
{
    if (!_CheckFlag(0x10010)) {
        M726_MGCORE *core = lbl_1_bss_2C;
        core->gmesId = GMesCreate(14, mes);
        HuAudJinglePlay(0x67);
    }
}

void fn_1_24558(void)
{
    WipeCreate(1, 5, 60);
}

void fn_1_24584(void)
{
    WipeCreate(2, 0, 60);
}

void fn_1_245B0(void)
{
    lbl_1_bss_7C = 1;
    omSysExitReq = 1;
}

void fn_1_245D4(void) { }

/* Fades out to black and waits on the thread. */
void fn_1_245D8(M726_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0, 60);
    while (WipeCheckEnd()) {
        fn_1_29278(thread, 0);
    }
}

void fn_1_24638(M726_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(1, 5, 60);
    while (WipeCheckEnd()) {
        fn_1_29278(thread, 0);
    }
}

void *fn_1_24698(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_2C = NULL;
        if (del > 0) {
            fn_1_16F68(obj);
        }
    }
    return obj;
}

s32 lbl_1_bss_70;
s32 lbl_1_bss_78;

void fn_1_246F4(void)
{
    lbl_1_bss_70 = fn_1_73D0(2);
    lbl_1_bss_74 = fn_1_73BC(3.5);
    lbl_1_bss_78 = fn_1_73BC(3.5);
}

void fn_1_24774(M726_MGCORE *core) { }

u8 lbl_1_bss_80;
u8 lbl_1_bss_81;

/* Applies the global model attributes (no shadow, no fog) to a new model. */
static inline void M726_ModelAttrInit(M726_MODEL *model)
{
    if (lbl_1_bss_80) {
        fn_1_24D3C(model, 0x4000);
    }
    if (lbl_1_bss_81) {
        fn_1_24D3C(model, 0x40000040);
        fn_1_24D3C(model, 0x40000001);
    }
}

void fn_1_24778(M726_MODEL *model)
{
    M726_ModelAttrInit(model);
}

M726_MODEL *fn_1_247F4(M726_MODEL *model, void *data)
{
    model->id = Hu3DModelCreate(data);
    M726_ModelAttrInit(model);
    return model;
}

M726_MODEL *fn_1_24890(M726_MODEL *model, u32 dataNum)
{
    model->id = -1;
    fn_1_248D4(model, dataNum);
    return model;
}

void fn_1_248D4(M726_MODEL *model, u32 dataNum)
{
    fn_1_24CF4(model, Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, 2)));
    M726_ModelAttrInit(model);
}

M726_MODEL *fn_1_24974(M726_MODEL *model, HU3D_MODEL_HOOK func)
{
    model->id = Hu3DHookFuncCreate(func);
    M726_ModelAttrInit(model);
    return model;
}

/* Character model flag by model type. */
s32 fn_1_24A10(s32 type)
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

M726_MODEL *fn_1_24A7C(M726_MODEL *model, s32 charNo, s32 type)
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
    M726_ModelAttrInit(model);
    return model;
}

M726_MODEL *fn_1_24B90(M726_MODEL *model, M726_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M726_ModelAttrInit(model);
    return model;
}

M726_MODEL *fn_1_24C40(M726_MODEL *model, M726_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M726_ModelAttrInit(model);
    return model;
}

void fn_1_24CF4(M726_MODEL *model, s16 id)
{
    if (model->id >= 0) {
        Hu3DModelKill(model->id);
    }
    model->id = id;
}

void fn_1_24D3C(M726_MODEL *model, u32 attr)
{
    Hu3DModelAttrSet(model->id, attr);
}

void fn_1_24D74(M726_MODEL *model, u32 attr)
{
    Hu3DModelAttrReset(model->id, attr);
}

u32 fn_1_24DAC(M726_MODEL *model)
{
    return Hu3DModelAttrGet(model->id);
}

void fn_1_24DE0(M726_MODEL *model, M726_XFORMOBJ *obj)
{
    s16 id = model->id;
    Hu3DModelPosSet(id, obj->pos.x, obj->pos.y, obj->pos.z);
    Hu3DModelRotSet(id, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(id, obj->scale.x, obj->scale.y, obj->scale.z);
}

void fn_1_24E5C(M726_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosSet(model->id, pos->x, pos->y, pos->z);
}

void fn_1_24EA4(M726_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosGet(model->id, pos);
}

void fn_1_24EEC(M726_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotSet(model->id, rot->x, rot->y, rot->z);
}

void fn_1_24F34(M726_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotGet(model->id, rot);
}

void fn_1_24F7C(M726_MODEL *model, float rotY)
{
    Hu3DModelRotSet(model->id, 0.0f, rotY, 0.0f);
}

float fn_1_24FCC(M726_MODEL *model)
{
    HuVecF rot;
    Hu3DModelRotGet(model->id, &rot);
    return rot.y;
}

void fn_1_25008(M726_MODEL *model, HuVecF *scale)
{
    Hu3DModelScaleSet(model->id, scale->x, scale->y, scale->z);
}

void fn_1_25050(M726_MODEL *model, float scale)
{
    Hu3DModelScaleSet(model->id, scale, scale, scale);
}

void fn_1_25098(M726_MODEL *model, float tpLvl)
{
    Hu3DModelTPLvlSet(model->id, tpLvl);
}

void fn_1_250D0(M726_MODEL *model, s16 layer)
{
    Hu3DModelLayerSet(model->id, layer);
}

void fn_1_25108(M726_MODEL *model, u16 camBit)
{
    Hu3DModelCameraSet(model->id, camBit);
}

u8 fn_1_25140(M726_MODEL *model, u16 camBit)
{
    return Hu3DModelCameraInfoSet(model->id, camBit) != 0;
}

s16 fn_1_2518C(M726_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color)
{
    s16 lightId = Hu3DModelLightIdGet(model->id, objName);
    return Hu3DGLightParamGet(lightId, pos, dir, color);
}

void fn_1_251F4(M726_MODEL *model, u8 dynamic)
{
    Hu3DModelLightInfoSet(model->id, !dynamic);
}

void fn_1_25238(M726_MODEL *model, HuVecF *amb)
{
    HU3D_MODEL *data = &Hu3DData[model->id];
    data->ambR = amb->x;
    data->ambG = amb->y;
    data->ambB = amb->z;
}

void fn_1_2527C(M726_MODEL *model, void *hookData)
{
    Hu3DData[model->id].hookData = hookData;
}

MtxPtr fn_1_2529C(M726_MODEL *model)
{
    return Hu3DData[model->id].mtx;
}

void fn_1_252BC(M726_MODEL *model, Mtx mtx)
{
    MtxPtr src = Hu3DData[model->id].mtx;
    PSMTXCopy(mtx, src);
}

void fn_1_25324(M726_MODEL *model, char *objName, Mtx mtx)
{
    Hu3DModelObjMtxGet(model->id, objName, mtx);
}

HSF_OBJECT *fn_1_25368(M726_MODEL *model, char *objName)
{
    return Hu3DModelObjPtrGet(model->id, objName);
}

static inline void M726_ModelObjNames(M726_MODEL *model, M726_VECTOR *out)
{
    out->size = 0;
    if (model->id >= 0) {
        HSF_DATA *hsf = Hu3DData[model->id].hsf;
        HSF_OBJECT *obj = hsf->object;
        s32 i;
        for (i = 0; i < hsf->objectNum; i++, obj++) {
            fn_1_44A4(out, (u32 *)out->data + out->size, 1, (u32 *)obj);
        }
    }
}

/* Lists the names of the model's objects. */
void fn_1_253B4(M726_MODEL *model, M726_VECTOR *out)
{
    M726_ModelObjNames(model, out);
}

/* Lists the names of the model's objects but one. */
void fn_1_25460(M726_MODEL *model, M726_VECTOR *out, char *exclude)
{
    M726_VECTOR names;
    names.cap = 0;
    names.size = 0;
    names.data = NULL;
    fn_1_198E8(&names, 1, &exclude);
    fn_1_25618(model, out, &names);
    if (names.data) {
        fn_1_16F68(names.data);
    }
}

M726_VECTOR *fn_1_254F8(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_16F68(vec->data);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

M726_VECTOR *fn_1_2558C(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_16F68(vec->data);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

/* Lists the names of the model's objects that are not in exclude. */
void fn_1_25618(M726_MODEL *model, M726_VECTOR *out, M726_VECTOR *exclude)
{
    u32 i;
    M726_ModelObjNames(model, out);
    if (out->size && exclude->size) {
        for (i = 0; i < exclude->size; i++) {
            char **it;
            for (it = out->data; it != (char **)out->data + out->size; it++) {
                if (strcmp(((char **)exclude->data)[i], *it) == 0) {
                    it = fn_1_263A0(out, it) - 1;
                }
            }
        }
    }
}

void fn_1_25794(M726_MODEL *model)
{
    Hu3DModelShadowSet(model->id);
}

#define M726_OBJ_SCALE(obj) ((HuVecF *)((u8 *)(obj) + 0x34))

void fn_1_257C4(M726_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData |= 0x400;
}

void fn_1_25828(M726_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x400;
}

void fn_1_2588C(M726_MODEL *model)
{
    Hu3DModelShadowReset(model->id);
}

void fn_1_258BC(M726_MODEL *model)
{
    Hu3DModelShadowMapSet(model->id);
}

void fn_1_258EC(M726_MODEL *model, char *objName)
{
    Hu3DModelShadowMapObjSet(model->id, objName);
}

void fn_1_25924(M726_MODEL *model)
{
    Hu3DModelShadowMapReset(model->id);
}

void fn_1_25954(M726_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x8;
}

void fn_1_259B8(M726_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags |= 0x400;
}

void fn_1_25A18(M726_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags &= ~0x400;
}

/* Hides an object (flag 0x400 and scale 0). */
void fn_1_25A78(M726_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags |= 0x400;
    scale = M726_OBJ_SCALE(obj);
    scale->x = 0.0f;
    scale->y = 0.0f;
    scale->z = 0.0f;
}

void fn_1_25B0C(M726_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags &= ~0x400;
    scale = M726_OBJ_SCALE(obj);
    scale->x = 1.0f;
    scale->y = 1.0f;
    scale->z = 1.0f;
}

void fn_1_25BA0(M726_MODEL *model, char *objName, HuVecF *pos)
{
    Hu3DModelObjPosGet(model->id, objName, pos);
}

void fn_1_25BF0(M726_MODEL *model, float time)
{
    Hu3DMotionTimeSet(model->id, time);
}

void fn_1_25C28(M726_MODEL *model, float time)
{
    Hu3DMotionOverlayTimeSet(model->id, time);
}

void fn_1_25C60(M726_MODEL *model, float time)
{
    Hu3DMotionShapeTimeSet(model->id, time);
}

void fn_1_25C98(M726_MODEL *model, float start, float end)
{
    if (Hu3DMotionShiftIDGet(model->id) < 0) {
        Hu3DMotionStartEndSet(model->id, start, end);
    }
    else {
        Hu3DMotionShiftStartEndSet(model->id, start, end);
    }
}

float fn_1_25D10(M726_MODEL *model)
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

float fn_1_25D94(M726_MODEL *model)
{
    return Hu3DMotionOverlayTimeGet(model->id);
}

float fn_1_25DC8(M726_MODEL *model)
{
    return Hu3DMotionShapeTimeGet(model->id);
}

float fn_1_25DFC(M726_MODEL *model)
{
    return Hu3DMotionMaxTimeGet(model->id);
}

float fn_1_25E30(M726_MODEL *model)
{
    return Hu3DMotionOverlayMaxTimeGet(model->id);
}

float fn_1_25E64(M726_MODEL *model)
{
    return Hu3DMotionShapeMaxTimeGet(model->id);
}

/* Motion speed, in frames per frame or (perSecond) frames per second. */
void fn_1_25E98(M726_MODEL *model, float speed, u8 perSecond)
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

void fn_1_25FA0(M726_MODEL *model, float speed, u8 perSecond)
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

BOOL fn_1_26040(M726_MODEL *model)
{
    BOOL end = FALSE;
    if (Hu3DMotionShiftIDGet(model->id) < 0 && Hu3DMotionEndCheck(model->id)) {
        end = TRUE;
    }
    return end;
}

/* Shape motion end check (a looping shape motion never ends). */
u8 fn_1_260A8(M726_MODEL *model)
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

u8 fn_1_261D0(M726_MODEL *model)
{
    return Hu3DMotionOverlayEndCheck(model->id) != 0;
}

void fn_1_26214(M726_MODEL *model)
{
    Hu3DMotionCalc(model->id);
}

void fn_1_26244(M726_MODEL *model)
{
    Hu3DMotionOverlayReset(model->id);
}

void fn_1_26274(M726_MODEL *model, char *objName, u32 attr)
{
    Hu3DMotionNoMotSet(model->id, objName, attr);
}

void fn_1_262B4(M726_MODEL *model, char *objName, s16 hookId)
{
    Hu3DModelHookSet(model->id, objName, hookId);
}

void fn_1_262F4(M726_MODEL *model)
{
    Hu3DModelHookReset(model->id);
}

/* Moves model id to an object's position on this model. */
void fn_1_26324(M726_MODEL *model, char *objName, s16 id)
{
    HuVecF pos;
    Hu3DModelObjPosGet(model->id, objName, &pos);
    Hu3DModelPosSet(id, pos.x, pos.y, pos.z);
}

void fn_1_26378(void)
{
    lbl_1_bss_80 = 1;
}

void fn_1_2638C(void)
{
    lbl_1_bss_81 = 1;
}

/* vector<char *>::erase(pos) (a game function in m732) */
char **fn_1_263A0(M726_VECTOR *vec, char **pos)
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
M726_MOTMODEL *fn_1_26430(M726_MOTMODEL *mm, u32 dataNum)
{
    fn_1_24890(&mm->model, dataNum);
    mm->mots.cap = 0;
    mm->mots.size = 0;
    mm->mots.data = NULL;
    return mm;
}

/* from m777DLL lib fn_1_1E7C4 */
M726_VECTOR *fn_1_2649C(M726_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        if (vec != NULL) {
            fn_1_27344(vec, 0);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

/* from m777DLL lib fn_1_1E824 */
M726_VECTOR *fn_1_264FC(M726_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        fn_1_27344(vec, 0);
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

/* from m777DLL lib fn_1_1E87C */
M726_MOTMODEL *fn_1_26554(M726_MOTMODEL *mm, M726_MODEL *src)
{
    fn_1_24C40(&mm->model, src);
    mm->mots.cap = 0;
    mm->mots.size = 0;
    mm->mots.data = NULL;
    return mm;
}

/* from m777DLL lib fn_1_1E8E8 */
M726_MOTMODEL *fn_1_265C0(M726_MOTMODEL *mm, s16 del)
{
    if (mm != NULL) {
        if (&mm->mots != NULL) {
            fn_1_27344(&mm->mots, 0);
        }
        if (mm != NULL) {
            fn_1_24CF4(&mm->model, -1);
        }
        if (del > 0) {
            fn_1_16F68(mm);
        }
    }
    return mm;
}

/* from m777DLL lib fn_1_1E974 */
void fn_1_2664C(M726_MOTMODEL *mm, u32 dataNum)
{
    void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
    s16 motId = Hu3DJointMotion(mm->model.id, data);
    M726_MOTENT ent;
    ent.dataNum = dataNum;
    ent.motId = motId;
    fn_1_26D0C(&mm->mots, (M726_MOTENT *)mm->mots.data + mm->mots.size, 1, &ent);
}

/* from m777DLL lib fn_1_1EA10 */
void fn_1_266E8(M726_MOTMODEL *mm, u32 *list, s32 num)
{
    u32 *end = list + num;
    u32 *p;
    for (p = list; p != end; p++) {
        u32 dataNum = *p;
        void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
        s16 motId = Hu3DJointMotion(mm->model.id, data);
        M726_MOTENT ent;
        ent.dataNum = dataNum;
        ent.motId = motId;
        fn_1_26D0C(&mm->mots, (M726_MOTENT *)mm->mots.data + mm->mots.size, 1, &ent);
    }
}

/* from m777DLL lib fn_1_1EAD4 */
void fn_1_267AC(M726_MOTMODEL *mm, u32 dataNum, u32 attr)
{
    s16 cur = Hu3DMotionEndCheck(mm->model.id) ? -1 : Hu3DMotionIDGet(mm->model.id);
    s16 motId = fn_1_26B90(mm, dataNum);
    if (motId != cur) {
        u32 set;
        u32 reset;
        Hu3DMotionSet(mm->model.id, motId);
        Hu3DMotionSpeedSet(mm->model.id, 1.0f);
        set = attr & (HU3D_MOTATTR | 7);
        reset = (~attr & (HU3D_MOTATTR | 7)) | HU3D_MOTATTR;
        fn_1_24D74(&mm->model, reset);
        fn_1_24D3C(&mm->model, set);
    }
}

/* from m777DLL lib fn_1_1EBC8 */
void fn_1_268A0(M726_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr)
{
    s16 cur = Hu3DMotionEndCheck(mm->model.id) ? -1 : Hu3DMotionIDGet(mm->model.id);
    s16 shift = Hu3DMotionShiftIDGet(mm->model.id);
    s16 target = shift > 0 ? shift : cur;
    s16 motId = fn_1_26B90(mm, dataNum);
    if (motId != target) {
        fn_1_24D3C(&mm->model, HU3D_MOTATTR | 2);
        Hu3DMotionShiftSet(mm->model.id, motId, end, start, attr);
        Hu3DMotionShiftSpeedSet(mm->model.id, 1.0f);
    }
}

/* from m777DLL lib fn_1_1ECDC */
void fn_1_269B4(M726_MOTMODEL *mm, u32 dataNum)
{
    Hu3DMotionOverlaySet(mm->model.id, fn_1_26B90(mm, dataNum));
    Hu3DMotionOverlaySpeedSet(mm->model.id, 1.0f);
}

/* from m777DLL lib fn_1_1ED54 */
void fn_1_26A2C(M726_MOTMODEL *mm, u32 dataNum, u32 attr)
{
    Hu3DMotionShapeSet(mm->model.id, fn_1_26B90(mm, dataNum));
    Hu3DMotionShapeSpeedSet(mm->model.id, 1.0f);
    fn_1_24D74(&mm->model, HU3D_MOTATTR | 0x1C0);
    fn_1_24D3C(&mm->model, attr & (HU3D_MOTATTR | 0x1C0));
    if ((attr & ~HU3D_MOTATTR) & (HU3D_MOTATTR | 0x100)) {
        fn_1_25C60(&mm->model, fn_1_25E64(&mm->model));
    }
}

/* from m777DLL lib fn_1_1EE24 */
void fn_1_26AFC(M726_MOTMODEL *mm, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_26B90(mm, dataNum), attr);
}

/* from m777DLL lib fn_1_1EE60 */
u8 fn_1_26B38(M726_MOTMODEL *mm)
{
    return Hu3DMotionShiftIDGet(mm->model.id) < 0;
}

/* from m777DLL lib fn_1_1EEA4 */
u8 fn_1_26B7C(M726_MOTENT *ent, u32 dataNum)
{
    return ent->dataNum == dataNum;
}

/* from m777DLL lib fn_1_1EEB8 */
s16 fn_1_26B90(M726_MOTMODEL *mm, u32 dataNum)
{
    M726_MOTENT *ent = mm->mots.data;
    M726_MOTENT *end = (M726_MOTENT *)mm->mots.data + mm->mots.size;
    u8 (*pred)(M726_MOTENT *, u32) = fn_1_26B7C;

    while (ent != end && !pred(ent, dataNum)) {
        ent++;
    }
    if (ent == end) {
        void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
        M726_MOTENT newEnt;
        newEnt.dataNum = dataNum;
        newEnt.motId = Hu3DJointMotion(mm->model.id, data);
        fn_1_26D0C(&mm->mots, (M726_MOTENT *)mm->mots.data + mm->mots.size, 1, &newEnt);
        return ((M726_MOTENT *)mm->mots.data)[mm->mots.size - 1].motId;
    }
    return ent->motId;
}

/* from m777DLL lib fn_1_1F034 */
void fn_1_26D0C(M726_VECTOR *vec, M726_MOTENT *pos, u32 num, M726_MOTENT *value)
{
    M726_VectorInsert(vec, pos, num, value, sizeof(M726_MOTENT), 0x1FFFFFFF);
}

/* from m756DLL lib fn_1_19F48 */
void *fn_1_27344(M726_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_273D0(vec);
        if (vec->data) {
            fn_1_16F68(vec->data);
        }
        if (del > 0) {
            fn_1_16F68(vec);
        }
    }
    return vec;
}

/* from m756DLL lib fn_1_19FD4 */
void fn_1_273D0(M726_VECTOR *vec)
{
    vec->size = 0;
}


/* ---- mt19937.cpp ---- */

static const u32 lbl_1_rodata_EF0[2] = { 0, 0x9908B0DF };

void fn_1_2742C(M726_MT *mt, u32 seed)
{
    mt->mt[0] = seed;
    for (mt->index = 1; mt->index < 624; mt->index++) {
        mt->mt[mt->index] = 1812433253 * (mt->mt[mt->index - 1] ^ (mt->mt[mt->index - 1] >> 30)) + mt->index;
    }
}

void fn_1_274A0(M726_MT *mt, u32 *key, u32 keyLen)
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

static inline u32 M726_MTNext(M726_MT *mt)
{
    u32 y;
    if (mt->index >= 624) {
        u32 kk;
        for (kk = 0; kk < 624 - 397; kk++) {
            y = (mt->mt[kk] & 0x80000000) | (mt->mt[kk + 1] & 0x7FFFFFFF);
            mt->mt[kk] = mt->mt[kk + 397] ^ (y >> 1) ^ lbl_1_rodata_EF0[y & 1];
        }
        for (; kk < 623; kk++) {
            y = (mt->mt[kk] & 0x80000000) | (mt->mt[kk + 1] & 0x7FFFFFFF);
            mt->mt[kk] = mt->mt[kk + (397 - 624)] ^ (y >> 1) ^ lbl_1_rodata_EF0[y & 1];
        }
        y = (mt->mt[623] & 0x80000000) | (mt->mt[0] & 0x7FFFFFFF);
        mt->mt[623] = mt->mt[396] ^ (y >> 1) ^ lbl_1_rodata_EF0[y & 1];
        mt->index = 0;
    }
    y = mt->mt[mt->index++];
    y ^= (y >> 11);
    y ^= (y << 7) & 0x9D2C5680;
    y ^= (y << 15) & 0xEFC60000;
    y ^= (y >> 18);
    return y;
}

u32 fn_1_27664(M726_MT *mt)
{
    return M726_MTNext(mt);
}

s32 fn_1_277F0(M726_MT *mt)
{
    return M726_MTNext(mt) >> 1;
}

/* [0, 1] */
float fn_1_27988(M726_MT *mt)
{
    return 2.3283064e-10f * (float)M726_MTNext(mt);
}

/* [0, 1) */
float fn_1_27B4C(M726_MT *mt)
{
    return 2.3283064e-10f * (float)M726_MTNext(mt);
}

/* (0, 1) */
float fn_1_27D10(M726_MT *mt)
{
    return 2.3283064e-10f * (0.5f + (float)M726_MTNext(mt));
}

/* [0, 1) with 53-bit resolution */
double fn_1_27EE4(M726_MT *mt)
{
    u32 a = M726_MTNext(mt) >> 5;
    u32 b = M726_MTNext(mt) >> 6;
    return 1.1102230246251565e-16 * (67108864.0 * a + b);
}

/* [0, 1) with 23-bit resolution */
float fn_1_2825C(M726_MT *mt)
{
    return 1.1920929e-07f * (float)(M726_MTNext(mt) >> 9);
}

/* ---- the player object (random.cpp holds the rest) ---- */

/* Pad number, or -1 for a computer player. */
static inline s32 M726_PlayerPad(M726_PLAYER *player)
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

M726_MT lbl_1_bss_88;

void fn_1_2842C(u32 seed)
{
    fn_1_2742C(&lbl_1_bss_88, seed);
}

s32 fn_1_2845C(void)
{
    return fn_1_277F0(&lbl_1_bss_88);
}

/* [0, max) */
s32 fn_1_28484(s32 max)
{
    s32 value;
    if (max == 0) {
        value = 0;
    }
    else {
        value = fn_1_277F0(&lbl_1_bss_88) % max;
    }
    return value;
}

float fn_1_284E0(void)
{
    return fn_1_2825C(&lbl_1_bss_88);
}

float fn_1_28508(float max)
{
    return max * fn_1_27EE4(&lbl_1_bss_88);
}

float fn_1_28540(float min, float max)
{
    return min + (max - min) * fn_1_27988(&lbl_1_bss_88);
}

void fn_1_28590(void)
{
    fn_1_2742C(&lbl_1_bss_88, 5489);
}

__declspec(section ".ctors") static void (*const lbl_1_lib_ctors[])(void) = { fn_1_246F4, fn_1_28590 };
