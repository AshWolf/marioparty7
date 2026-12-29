#include "REL/m753DLL.h"
#include "REL/m753DLL_vec.h"

/* ---- 3D sound (no RCS Id: the end of the game's own files) ---- */

M753_PANINFO lbl_1_data_9D0[16] = { { 48, 80, 1.2f } };
M753_VOLINFO lbl_1_data_A90 = { 32, 110, 20000.0f, 100.0f };

static inline HU3D_CAMERA *M753_CameraGet(u16 mask)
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

static inline M753_PANINFO *M753_PanInfoGet(u16 mask)
{
    s32 i;
    M753_PANINFO *info = lbl_1_data_9D0;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            return info;
        }
    }
    return lbl_1_data_9D0;
}

static inline s32 M753_VolumeCalc(float dist)
{
    M753_VOLINFO *vol = &lbl_1_data_A90;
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

static inline void M753_PanSet(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    s32 i;
    M753_PANINFO *info = lbl_1_data_9D0;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            info->panMin = panMin;
            info->panMax = panMax;
            info->aspect = aspect;
        }
    }
}

static inline float M753_Project(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M753_PANINFO *info)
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

static inline s16 M753_PanCalc(HuVecF *screen, M753_PANINFO *info)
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

static inline float M753_CameraDist(u16 mask, HuVecF *pos)
{
    HU3D_CAMERA *cam = M753_CameraGet(mask);
    HuVecF dir;
    PSVECSubtract(&cam->pos, pos, &dir);
    return PSVECMag(&dir);
}

/* Pan of a 3D position as seen from the first camera in mask. */
static inline s16 M753_PanGet(u16 mask, HuVecF *pos)
{
    M753_PANINFO *info = M753_PanInfoGet(mask);
    HU3D_CAMERA *cam = M753_CameraGet(mask);
    HuVecF screen;
    M753_Project(pos, &screen, cam, info);
    return M753_PanCalc(&screen, info);
}

HU3D_CAMERA *fn_1_16320(u16 mask)
{
    return M753_CameraGet(mask);
}

M753_PANINFO *fn_1_16384(u16 mask)
{
    return M753_PanInfoGet(mask);
}

float fn_1_163E8(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M753_PANINFO *info)
{
    return M753_Project(pos, out, cam, info);
}

s32 fn_1_1653C(float dist)
{
    return M753_VolumeCalc(dist);
}

s16 fn_1_16630(HuVecF *screen, M753_PANINFO *info)
{
    return M753_PanCalc(screen, info);
}

s32 fn_1_16720(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_16748(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_16770(s32 volMin, s32 volMax, float distNear, float distFar)
{
    M753_VOLINFO *vol = &lbl_1_data_A90;
    vol->volMin = volMin;
    vol->volMax = volMax;
    vol->distNear = distNear;
    vol->distFar = distFar;
}

void fn_1_1679C(void) { }

void fn_1_167A0(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    M753_PanSet(mask, panMin, panMax, aspect);
}

void fn_1_16800(s32 layout)
{
    switch (layout) {
        case 0:
            M753_PanSet(1, 48, 80, 1.2f);
            break;
        case 1:
            M753_PanSet(3, 48, 80, 2.4f);
            break;
        case 2:
            M753_PanSet(1, 48, 64, 0.6f);
            M753_PanSet(2, 64, 80, 0.6f);
            break;
        case 3:
            M753_PanSet(5, 48, 64, 1.2f);
            M753_PanSet(10, 64, 80, 1.2f);
            break;
        case 4:
            M753_PanSet(1, 48, 56, 0.3f);
            M753_PanSet(2, 56, 64, 0.3f);
            M753_PanSet(4, 64, 72, 0.3f);
            M753_PanSet(8, 72, 80, 0.3f);
            break;
    }
}

s32 fn_1_16C28(u16 camMask, HuVecF *pos)
{
    return M753_VolumeCalc(M753_CameraDist(camMask, pos));
}

s16 fn_1_16DAC(u16 mask, HuVecF *pos)
{
    return M753_PanGet(mask, pos);
}

void fn_1_17044(u16 mask, HuVecF *pos, s32 *vol, s32 *pan)
{
    M753_PANINFO *info = M753_PanInfoGet(mask);
    HU3D_CAMERA *cam = M753_CameraGet(mask);
    HuVecF screen;
    float dist = M753_Project(pos, &screen, cam, info);
    *vol = (s16)M753_VolumeCalc(dist);
    *pan = M753_PanCalc(&screen, info);
}

s32 fn_1_17424(u16 mask, s32 seId, HuVecF *pos)
{
    return HuAudFXPlayPan(seId, M753_PanGet(mask, pos));
}

void fn_1_176E4(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    HuAudFXPlayDelayPan(seId, M753_PanGet(mask, pos), delay);
}

s32 fn_1_179AC(u16 mask, s32 seId, HuVecF *pos)
{
    M753_PANINFO *info = M753_PanInfoGet(mask);
    HU3D_CAMERA *cam = M753_CameraGet(mask);
    HuVecF screen;
    float dist = M753_Project(pos, &screen, cam, info);
    s32 vol = M753_VolumeCalc(dist);
    return HuAudFXPlayVolPan(seId, vol, M753_PanCalc(&screen, info));
}

void fn_1_17DA4(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    M753_PANINFO *info = M753_PanInfoGet(mask);
    HU3D_CAMERA *cam = M753_CameraGet(mask);
    HuVecF screen;
    float dist = M753_Project(pos, &screen, cam, info);
    s32 vol = M753_VolumeCalc(dist);
    HuAudFXPlayDelayVolPan(seId, vol, M753_PanCalc(&screen, info), delay);
}

s16 fn_1_181A4(u16 mask, s32 seNo, HuVecF *pos)
{
    s16 pan = M753_PanGet(mask, pos);
    HuAudFXPanning(seNo, pan);
    return pan;
}

void fn_1_18474(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M753_PanGet(mask, pos));
}

BOOL fn_1_18734(u16 mask, s32 seNo, HuVecF *pos)
{
    return HuAudFXVolSet(seNo, M753_VolumeCalc(M753_CameraDist(mask, pos))) == 0;
}

void fn_1_188D4(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoiceVolSet(charNo, M753_VolumeCalc(M753_CameraDist(mask, pos)));
}

void fn_1_18A6C(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M753_PanGet(mask, pos));
    CharModelVoiceVolSet(charNo, M753_VolumeCalc(M753_CameraDist(mask, pos)));
}

BOOL fn_1_18EB8(s32 seNo, s16 pitch)
{
    return HuAudFXPitchSet(seNo, pitch) == 0;
}

/* ---- Sprite animation cache: std::map<u32 dataNum, ANIMDATA *> ---- */

M753_TREE *lbl_1_bss_148;

#define M753_TREE_PARENT(node) ((M753_TREENODE *)((node)->parentColor & ~1))
#define M753_TREE_RED(node) ((node)->parentColor & 1)
#define M753_TREE_END(tree) ((M753_TREENODE *)&(tree)->root)

static inline M753_TREE *M753_AnimCacheCreate(void)
{
    M753_TREE *tree = lbl_1_bss_148;
    if (tree == NULL) {
        tree = fn_1_1A73C(sizeof(M753_TREE));
        if (tree) {
            u8 comp;
            u8 alloc;
            lbl_1_bss_148 = tree;
            fn_1_19C9C(tree, &comp, &alloc);
        }
    }
    return tree;
}

static inline void M753_TreeClear(M753_TREE *tree)
{
    if (tree && tree->root) {
        fn_1_19830(tree, tree->root);
    }
}

static inline ANIMDATA *M753_AnimCacheGet(u32 dataNum)
{
    M753_TREE *tree = lbl_1_bss_148;
    M753_TREENODE *it;
    ANIMDATA *anim;
    fn_1_19724(&it, tree, &dataNum);
    if (it != M753_TREE_END(tree)) {
        return it->value;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_195FC(tree, &dataNum)->value = anim;
    HuSprAnimLock(anim);
    return anim;
}

M753_TREE *fn_1_18EF0(void)
{
    return M753_AnimCacheCreate();
}

M753_TREE *fn_1_18F70(M753_TREE *tree, s16 del)
{
    if (tree) {
        M753_TreeClear(tree);
        if (del > 0) {
            fn_1_1A83C(tree);
        }
    }
    return tree;
}

void fn_1_18FF4(void)
{
    M753_TREE *tree = lbl_1_bss_148;
    if (tree) {
        M753_TreeClear(tree);
        if (tree) {
            lbl_1_bss_148 = NULL;
        }
        fn_1_1A83C(tree);
    }
}

ANIMDATA *fn_1_19090(u32 dataNum)
{
    return M753_AnimCacheGet(dataNum);
}

M753_TREE *fn_1_19150(void)
{
    return M753_AnimCacheCreate();
}

void fn_1_191D0(void)
{
    M753_TREE *tree = lbl_1_bss_148;
    if (tree) {
        M753_TreeClear(tree);
        if (tree) {
            lbl_1_bss_148 = NULL;
        }
        fn_1_1A83C(tree);
    }
}

void fn_1_1926C(u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    while (dataNum != end) {
        M753_AnimCacheGet(*dataNum++);
    }
}

ANIMDATA *fn_1_1935C(u32 dataNum)
{
    return M753_AnimCacheGet(dataNum);
}

void fn_1_19438(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT)
{
    ANIMDATA *anim = M753_AnimCacheGet(dataNum);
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

M753_TREE *fn_1_19580(M753_TREE *tree, s16 del)
{
    if (tree) {
        M753_TreeClear(tree);
        if (del > 0) {
            fn_1_1A83C(tree);
        }
    }
    return tree;
}

/* operator[]: find the key or insert it with a NULL value. */
M753_TREEPAIR *fn_1_195FC(M753_TREE *tree, u32 *key)
{
    M753_TREENODE *found = NULL;
    M753_TREENODE *parent = M753_TREE_END(tree);
    M753_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M753_TREEPAIR pair;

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
        return (M753_TREEPAIR *)&fn_1_19CDC(tree, parent, left, leftmost, &pair)->key;
    }
    return (M753_TREEPAIR *)&found->key;
}

/* find(): lower bound, then end() unless the keys are equal. */
void fn_1_19724(M753_TREENODE **result, M753_TREE *tree, u32 *key)
{
    M753_TREENODE *node = tree->root;
    M753_TREENODE *lower = M753_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M753_TREE_END(tree) || *key < lower->key) {
        *result = M753_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

void fn_1_1A470(void *alloc);
void fn_1_1A474(M753_TREE *tree);
void fn_1_1A4A0(void *alloc, void *pair);

/* Destroys a subtree (the target inlines two levels of the recursion). */
void fn_1_19830(M753_TREE *tree, M753_TREENODE *node)
{
    if (node->left) {
        fn_1_19830(tree, node->left);
    }
    if (node->right) {
        fn_1_19830(tree, node->right);
    }
    fn_1_1A4A0(fn_1_19C98(tree), &node->key);
    fn_1_1A478(fn_1_19C90(tree), node, 1);
}

void *fn_1_19C90(M753_TREE *tree)
{
    return &tree->root;
}

void *fn_1_19C98(M753_TREE *tree)
{
    return tree;
}

M753_TREE *fn_1_19C9C(M753_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M753_TREE_END(tree);
    return tree;
}

M753_TREENODE *fn_1_19CDC(M753_TREE *tree, M753_TREENODE *parent, u8 left, u8 leftmost, M753_TREEPAIR *pair)
{
    M753_TREENODE *node;
    if (tree->size > (u32)-2) {
        fprintf(M753_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1A73C(sizeof(M753_TREENODE));
    if (node == NULL) {
        fprintf(M753_STDERR, "Memory allocation failure");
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
    fn_1_19E44(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* Red-black rebalance after an insert. */
void fn_1_19E44(M753_TREENODE *x, M753_TREENODE *root)
{
    M753_TREENODE *y;
    x->parentColor |= 1;
    while (x != root && M753_TREE_RED(M753_TREE_PARENT(x))) {
        M753_TREENODE *parent = M753_TREE_PARENT(x);
        M753_TREENODE *grand = M753_TREE_PARENT(parent);
        if (parent == grand->left) {
            y = grand->right;
            if (y && M753_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->right) {
                    x = parent;
                    fn_1_1A34C(x, &root);
                }
                M753_TREE_PARENT(x)->parentColor &= ~1;
                M753_TREE_PARENT(M753_TREE_PARENT(x))->parentColor |= 1;
                fn_1_1A284(M753_TREE_PARENT(M753_TREE_PARENT(x)), &root);
            }
        }
        else {
            y = grand->left;
            if (y && M753_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->left) {
                    x = parent;
                    fn_1_1A284(x, &root);
                }
                M753_TREE_PARENT(x)->parentColor &= ~1;
                M753_TREE_PARENT(M753_TREE_PARENT(x))->parentColor |= 1;
                fn_1_1A34C(M753_TREE_PARENT(M753_TREE_PARENT(x)), &root);
            }
        }
    }
    root->parentColor &= ~1;
}

/* Rotate right. */
void fn_1_1A284(M753_TREENODE *x, M753_TREENODE **root)
{
    M753_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M753_TREE_PARENT(x)->left) {
        M753_TREE_PARENT(x)->left = y;
    }
    else {
        M753_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* Rotate left. */
void fn_1_1A34C(M753_TREENODE *x, M753_TREENODE **root)
{
    M753_TREENODE *y = x->right;
    if (*root == x) {
        *root = y;
    }
    x->right = y->left;
    if (y->left) {
        y->left->parentColor = (u32)x | (y->left->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M753_TREE_PARENT(x)->left) {
        M753_TREE_PARENT(x)->left = y;
    }
    else {
        M753_TREE_PARENT(x)->right = y;
    }
    y->left = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

M753_TREE *fn_1_1A414(M753_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_148 = NULL;
        if (del > 0) {
            fn_1_1A83C(tree);
        }
    }
    return tree;
}

void fn_1_1A470(void *alloc) { }

void fn_1_1A474(M753_TREE *tree) { }

void fn_1_1A478(void *alloc, M753_TREENODE *node, s32 num)
{
    fn_1_1A83C(node);
}

void fn_1_1A4A0(void *alloc, void *pair) { }

/* ---- heap.cpp ---- */

extern const s32 lbl_1_rodata_270; /* heap size (game.c) */
const s32 lbl_1_rodata_B10 = 1; /* heap kind */

M753_MEMMAN *lbl_1_bss_150;

static inline void *M753_HeapAlloc(s32 size)
{
    void *ptr;
    switch (lbl_1_rodata_B10) {
        case 0:
            ptr = HuMemDirectMallocNum(HEAP_HEAP, size, 0x10000000);
            break;
        default:
            ptr = HuMemDirectMallocNum(HEAP_MODEL, size, 0x10000000);
            break;
    }
    return ptr;
}

void *fn_1_1A4A4(s32 size)
{
    return M753_HeapAlloc(size);
}

void fn_1_1A528(void)
{
    if (lbl_1_bss_150 == NULL) {
        s32 size = lbl_1_rodata_270;
        lbl_1_bss_150 = fn_1_1A998(M753_HeapAlloc(size), size);
    }
}

/* ---- MSL pointer-to-member runtime (ptmf), as in m717 sub6 ---- */
#ifdef __MWERKS__
/* __ptmf_test: nonzero if the member pointer is set. */
asm s32 fn_1_1A5F4(register void *ptmf)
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
asm s32 fn_1_1A624(register void *a, register void *b)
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
asm void fn_1_1A660(void)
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
asm void fn_1_1A694(void)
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
asm void fn_1_1A6C8(void)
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
asm void fn_1_1A6F0(void)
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
asm void *fn_1_1A718(register s32 offset, register void *src, register void *dst)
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

void *fn_1_1A73C(u32 size)
{
    void *ptr;
    if (lbl_1_bss_150 == NULL) {
        fn_1_1A528();
    }
    ptr = fn_1_1AB88(lbl_1_bss_150, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void *fn_1_1A7BC(u32 size)
{
    void *ptr;
    if (lbl_1_bss_150 == NULL) {
        fn_1_1A528();
    }
    ptr = fn_1_1AB88(lbl_1_bss_150, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void fn_1_1A83C(void *ptr)
{
    if (!lbl_1_bss_150) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_1A9E8(lbl_1_bss_150, ptr);
}

void fn_1_1A8A0(void *ptr)
{
    if (!lbl_1_bss_150) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_1A9E8(lbl_1_bss_150, ptr);
}

/* ---- heap.cpp: the block allocator ---- */

/* Takes size bytes from a free block, splitting it when 32 bytes or more are left. */
void *fn_1_1A904(M753_MEMMAN *man, M753_MEMBLOCK *block, s32 size)
{
    M753_MEMBLOCK *rest;
    s32 restSize;
    if (block == NULL) {
        return NULL;
    }
    restSize = block->size - size;
    if (restSize < 32) {
        block->size = -block->size;
        return block + 1;
    }
    rest = (M753_MEMBLOCK *)((u8 *)block + size);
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

M753_MEMMAN *fn_1_1A998(void *buf, s32 size)
{
    M753_MEMMAN *man = buf;
    fn_1_1AB10(man, man + 1, size - sizeof(M753_MEMMAN));
    return man;
}

void fn_1_1A9E8(M753_MEMMAN *man, void *ptr)
{
    M753_MEMBLOCK *block;
    M753_MEMBLOCK *next;
    M753_MEMBLOCK *prev;
    if (ptr == NULL) {
        return;
    }
    block = (M753_MEMBLOCK *)ptr - 1;
    block->size = -block->size;
    block->freeNext = man->freeList;
    man->freeList = block;
    next = block->next;
    if (next->size > 0 && next > block) {
        block->size += next->size;
        block->next = next->next;
        next->next->prev = block;
        fn_1_1AACC(man, next);
    }
    prev = block->prev;
    if (prev->size > 0 && prev < block) {
        prev->size += block->size;
        prev->next = block->next;
        prev->next->prev = prev;
        fn_1_1AACC(man, block);
    }
}

/* Unlinks a block from the free list. */
void fn_1_1AACC(M753_MEMMAN *man, M753_MEMBLOCK *block)
{
    M753_MEMBLOCK **link;
    man->freeNum--;
    for (link = &man->freeList; *link != block; link = &(*link)->freeNext) { }
    *link = block->freeNext;
}

void fn_1_1AB10(M753_MEMMAN *man, void *start, s32 size)
{
    M753_MEMBLOCK *first = (M753_MEMBLOCK *)(((u32)start + 31) & ~31);
    size = (size - ((u32)first - (u32)start)) & ~31;
    man->freeList = first;
    man->freeNum = 1;
    man->first = first;
    first->next = first;
    first->prev = first;
    first->size = size;
    first->freeNext = NULL;
}

void *fn_1_1AB88(M753_MEMMAN *man, u32 size)
{
    size = ((size + 31) & ~31) + sizeof(M753_MEMBLOCK);
    return fn_1_1A904(man, fn_1_1ABF0(man, size), size);
}

/* First fit: removes and returns the first free block of at least size bytes. */
M753_MEMBLOCK *fn_1_1ABF0(M753_MEMMAN *man, u32 size)
{
    M753_MEMBLOCK **link = &man->freeList;
    while (*link) {
        M753_MEMBLOCK *block = *link;
        if (block->size >= size) {
            *link = block->freeNext;
            return block;
        }
        link = &block->freeNext;
    }
    return NULL;
}

/* ---- camera.cpp ---- */

static inline float M753_AngleWrap(M753_WRAPANGLE *a, float x)
{
    if (x < a->min) {
        return a->max - fmod(a->min - x, a->range);
    }
    else if (x >= a->max) {
        return a->min + fmod(x - a->max, a->range);
    }
    return x;
}

static inline float M753_Clamp1(float x)
{
    if (x < -1.0f) {
        return -1.0f;
    }
    if (x > 1.0f) {
        return 1.0f;
    }
    return x;
}

const HuVecF lbl_1_rodata_B5C = { 0.0f, 0.0f, 0.0f };

/* from m701DLL/lib:fn_1_12578 */
M753_COMPAD *fn_1_1AC48(M753_COMPAD *pad, u16 camBit, float dir)
{
    pad->camBit = camBit;
    fn_1_1B388(&pad->dir, -3.1415927f, 3.1415927f, dir);
    pad->stickX = 0.0f;
    pad->stickY = 0.0f;
    pad->btnDown = 0;
    pad->btn = 0;
    return pad;
}

/* from m701DLL/lib:fn_1_1260C */
M753_COMPAD *fn_1_1ACDC(M753_COMPAD *pad, s16 del)
{
    if (pad && del > 0) {
        fn_1_1A83C(pad);
    }
    return pad;
}

/* from m701DLL/lib:fn_1_12658 */
void fn_1_1AD28(M753_COMPAD *pad, float dir)
{
    fn_1_1B1F8(&pad->dir, dir);
    pad->stickX = 0.0f;
    pad->stickY = 0.0f;
    pad->btnDown = 0;
    pad->btn = 0;
}

/* from m701DLL/lib:fn_1_126C0 */
void fn_1_1AD90(M753_COMPAD *pad, u32 btn)
{
    pad->btn |= btn;
}

/* from m701DLL/lib:fn_1_126D0 */
void fn_1_1ADA0(M753_COMPAD *pad, u32 btn)
{
    pad->btnDown |= btn;
}

/* from m701DLL/lib:fn_1_126E0 */
void fn_1_1ADB0(M753_COMPAD *pad)
{
    pad->btnDown |= 0x200;
}

/* from m701DLL/lib:fn_1_126F0 */
void fn_1_1ADC0(M753_COMPAD *pad)
{
    pad->btnDown |= 0x100;
}

/* from m701DLL/lib:fn_1_12700 */
void fn_1_1ADD0(M753_COMPAD *pad)
{
    pad->btn |= 0x100;
}

/* from m701DLL/lib:fn_1_12710 */
void fn_1_1ADE0(M753_COMPAD *pad, HuVecF *dir, float rate)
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

    v = lbl_1_rodata_B5C;
    v.x = dir->x;
    v.z = dir->z;
    Hu3DCameraPosGet(pad->camBit, &pos, &up, &target);
    target.y = pos.y;
    C_MTXLookAt(mtx, &pos, &up, &target);
    PSMTXMultVecSR(mtx, &v, &v);
    ang = atan2(v.x, v.z);
    half = fn_1_1B234(&pad->dir, ang) * 0.5f;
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
    fn_1_1B270(&pad->dir, ang, r);
    pad->stickX = mag * sin(fn_1_1B380(&pad->dir));
    pad->stickY = -mag * cos(fn_1_1B380(&pad->dir));
}

/* from m701DLL/lib:fn_1_12940 */
void fn_1_1B010(M753_COMPAD *pad, MGPLAYER *player)
{
    s32 x = 56.0f * M753_Clamp1(pad->stickX / 10.0f);
    s32 y = 56.0f * M753_Clamp1(pad->stickY / 10.0f);

    MgPlayerPadSet(player, x, y, pad->btnDown, pad->btn | pad->btnDown);
    fn_1_1B1AC(pad);
}

/* from m701DLL/lib:fn_1_12ADC */
void fn_1_1B1AC(M753_COMPAD *pad)
{
    pad->stickX = pad->stickX * 0.9;
    pad->stickY = pad->stickY * 0.9;
    pad->btnDown = 0;
    pad->btn = 0;
}

/* from m701DLL/lib:fn_1_12B28 */
void fn_1_1B1F8(M753_WRAPANGLE *a, float x)
{
    a->value = fn_1_1B2E4(a, x);
}

/* from m701DLL/lib:fn_1_12B64 */
float fn_1_1B234(M753_WRAPANGLE *a, float x)
{
    return fn_1_1B4EC(a, a->value, x);
}

/* from m701DLL/lib:fn_1_12BA0 */
void fn_1_1B270(M753_WRAPANGLE *a, float x, double rate)
{
    float d = fn_1_1B4EC(a, a->value, x);
    a->value = fn_1_1B2E4(a, a->value + rate * d);
}

/* from m701DLL/lib:fn_1_1A4A0 */
float fn_1_1B2E4(M753_WRAPANGLE *a, float x)
{
    return M753_AngleWrap(a, x);
}

/* from m701DLL/lib:fn_1_12CB0 */
float fn_1_1B380(M753_WRAPANGLE *a)
{
    return a->value;
}

/* from m701DLL/lib:fn_1_12CB8 */
M753_WRAPANGLE *fn_1_1B388(M753_WRAPANGLE *a, float lo, float hi, float x)
{
    a->min = lo < hi ? lo : hi;
    a->max = lo > hi ? lo : hi;
    a->range = a->max - a->min;
    a->value = M753_AngleWrap(a, x);
    return a;
}

/* from m701DLL/lib:fn_1_12E1C */
float fn_1_1B4EC(M753_WRAPANGLE *a, float from, float to)
{
    float t = M753_AngleWrap(a, to);
    float f = M753_AngleWrap(a, from);
    float d = t - f;
    float ad = d < 0.0f ? -d : d;

    if (ad < a->range * 0.5f) {
        return d;
    }
    return (a->range - ad) * (d < 0.0f ? 1 : -1);
}

/* Turns the view: pitch about the camera's right axis, then yaw about world Y. */
void fn_1_1B704(M753_CAMERA *cam, float pitch, float yaw)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    Mtx pitchMtx;
    Mtx yawMtx;

    fn_1_1BAE8(cam, &right, &up, &back);
    PSMTXRotAxisRad(pitchMtx, &right, 0.017453292f * pitch);
    PSMTXRotRad(yawMtx, 'Y', 0.017453292f * yaw);
    PSMTXConcat(pitchMtx, yawMtx, rot);
    PSMTXMultVecSR(rot, &back, &back);
    PSMTXMultVecSR(rot, &up, &cam->up);
    PSVECSubtract(&cam->pos, &back, &cam->target);
}

/* Sets the pitch (degrees) about the camera's right axis. */
void fn_1_1B7C8(M753_CAMERA *cam, float pitch)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    float xx, zz;
    float len;

    fn_1_1BAE8(cam, &right, &up, &back);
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
void fn_1_1BA20(M753_CAMERA *cam, float roll)
{
    HuVecF dir;
    Mtx rot;
    PSVECSubtract(&cam->target, &cam->pos, &dir);
    PSMTXRotAxisRad(rot, &dir, 0.017453292f * roll);
    PSMTXMultVec(rot, &cam->up, &cam->up);
}

/* Levels the camera: up becomes perpendicular to the right axis in the horizontal plane. */
void fn_1_1BA8C(M753_CAMERA *cam)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    fn_1_1BAE8(cam, &right, &up, &back);
    right.y = 0.0f;
    PSVECCrossProduct(&back, &right, &cam->up);
}

void fn_1_1BAE8(M753_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back)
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

void fn_1_1BB90(M753_CAMERA *cam, Mtx out)
{
    C_MTXLookAt(out, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(out, out);
}

/* Moves the camera by a vector given in view space. */
void fn_1_1BBE4(M753_CAMERA *cam, HuVecF *ofs)
{
    Mtx m;
    HuVecF world;
    C_MTXLookAt(m, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(m, m);
    PSMTXMultVecSR(m, ofs, &world);
    fn_1_1BC4C(cam, &world);
}

void fn_1_1BC4C(M753_CAMERA *cam, HuVecF *ofs)
{
    PSVECAdd(ofs, &cam->target, &cam->target);
    PSVECAdd(ofs, &cam->pos, &cam->pos);
}

void fn_1_1BCA0(M753_CAMERA *cam)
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
void fn_1_1BD34(M753_CAMERA *cam, HuVecF *pos)
{
    HuVecF ofs;
    PSVECSubtract(pos, &cam->pos, &ofs);
    cam->pos.x = pos->x;
    cam->pos.y = pos->y;
    cam->pos.z = pos->z;
    PSVECAdd(&cam->target, &ofs, &cam->target);
}

/* Moves the camera to the point t of the way from a to b, keeping the view direction. */
void fn_1_1BDA0(M753_CAMERA *cam, HuVecF *a, HuVecF *b, float t)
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

void fn_1_1BE58(M753_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosSetV(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_1BE98(M753_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_1BED8(M753_CAMERA *cam)
{
    Hu3DShadowPosSet(&cam->pos, &cam->up, &cam->target);
}

/* ---- camera_ut0.cpp ---- */

static inline void M753_CamFitInit(M753_CAMFIT *fit)
{
    fit->pts.cap = 0;
    fit->pts.size = 0;
    fit->pts.data = NULL;
    fit->rad.cap = 0;
    fit->rad.size = 0;
    fit->rad.data = NULL;
}

static inline void M753_CamFitKill(M753_CAMFIT *fit)
{
    if (fit->rad.data) {
        fn_1_1A83C(fit->rad.data);
    }
    fn_1_4404(&fit->pts, 0);
}

/* Moves cam so that every target sphere fits in the view; returns the distance. */
float fn_1_1BF10(M753_CAMERA *cam, M753_FITVIEW *view, M753_VECTOR *targets)
{
    M753_CAMFIT fit;
    float dist;
    M753_CamFitInit(&fit);
    fn_1_1C304(&fit, cam, view, targets);
    dist = fit.dist;
    M753_CamFitKill(&fit);
    return dist;
}

M753_CAMFIT *fn_1_1BFDC(M753_CAMFIT *fit, s16 del)
{
    if (fit) {
        if (&fit->rad && &fit->rad && &fit->rad && fit->rad.data) {
            fn_1_1A83C(fit->rad.data);
        }
        if (&fit->pts && &fit->pts) {
            fn_1_4404(&fit->pts, 0);
        }
        if (del > 0) {
            fn_1_1A83C(fit);
        }
    }
    return fit;
}

/* As fn_1_1BF10 for one target. */
float fn_1_1C0A8(M753_CAMERA *cam, M753_FITVIEW *view, M753_FITTARGET *target)
{
    M753_VECTOR targets;
    M753_CAMFIT fit;
    float dist;
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_1CFE4(&targets, 1, &target);
    M753_CamFitInit(&fit);
    fn_1_1C304(&fit, cam, view, &targets);
    dist = fit.dist;
    M753_CamFitKill(&fit);
    if (targets.data) {
        fn_1_1A83C(targets.data);
    }
    return dist;
}

M753_VECTOR *fn_1_1C1E4(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1A83C(vec->data);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

M753_VECTOR *fn_1_1C278(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1A83C(vec->data);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

void fn_1_1C304(M753_CAMFIT *fit, M753_CAMERA *cam, M753_FITVIEW *view, M753_VECTOR *targets)
{
    if (fn_1_1C394(fit, cam, targets) > 0) {
        fn_1_1C55C(fit, view);
        fn_1_1C6FC(fit);
        fn_1_1C9D4(fit);
        fn_1_1CAA8(fit, view);
        fn_1_1CDB8(fit, cam);
    }
}

/* Collects the targets with a radius, in view space. */
s32 fn_1_1C394(M753_CAMFIT *fit, M753_CAMERA *cam, M753_VECTOR *targets)
{
    s32 num = targets->size;
    s32 i;
    if (num <= 0) {
        return 0;
    }
    C_MTXLookAt(fit->view, &cam->pos, &cam->up, &cam->target);
    fn_1_44FC(&fit->pts);
    fit->rad.size = 0;
    fn_1_1D210(&fit->pts, num);
    fn_1_1D0DC(&fit->rad, num);
    for (i = 0; i < num; i++) {
        M753_FITTARGET *target = ((M753_FITTARGET **)targets->data)[i];
        float radius = target->radius;
        if (!(radius <= 0.0f)) {
            fn_1_3E54(&fit->pts, (HuVecF *)fit->pts.data + fit->pts.size, 1, &target->pos);
            fn_1_230C(&fit->rad, (u32 *)fit->rad.data + fit->rad.size, 1, (u32 *)&radius);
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

void fn_1_1C55C(M753_CAMFIT *fit, M753_FITVIEW *view)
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
void fn_1_1C6FC(M753_CAMFIT *fit)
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

void fn_1_1C9D4(M753_CAMFIT *fit)
{
    fit->halfW = (fit->maxX - fit->minX) * 0.5f / fit->scaleX;
    fit->halfH = (fit->maxY - fit->minY) * 0.5f / fit->scaleY;
    fit->dist = (fit->halfW > fit->halfH) ? fit->halfW : fit->halfH;
}

/* Widens the bounds to the view's aspect ratio and adds the margins. */
void fn_1_1CAA8(M753_CAMFIT *fit, M753_FITVIEW *view)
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
void fn_1_1CDB8(M753_CAMFIT *fit, M753_CAMERA *cam)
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

void fn_1_1CE80(M753_FITVIEW *view)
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
void fn_1_1CF14(M753_FITVIEW *view, u16 bit)
{
    float fov;
    float near;
    float far;
    Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
    Hu3DCameraPerspectiveSet(bit, 57.29578f * view->fov, near, far, view->w / view->h);
}

/* Reads the fov of a Hu3D camera into the view (in radians). */
void fn_1_1CF8C(M753_FITVIEW *view, u16 bit)
{
    float tmp;
    Hu3DCameraPerspectiveGet(bit, &view->fov, &tmp, &tmp);
    view->fov = 0.017453292f * view->fov;
}

void fn_1_1CFE4(M753_VECTOR *vec, s32 num, void *value)
{
    if (num) {
        u32 *data;
        u32 n;
        if ((u32)num > 0x3FFFFFFF) {
            fprintf(M753_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_1A73C(num * 4);
        if (data == NULL) {
            fprintf(M753_STDERR, "Memory allocation failure");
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
void fn_1_1D0DC(M753_VECTOR *vec, u32 num)
{
    M753_VectorReserve(vec, num, 4, 0x3FFFFFFF);
}

void fn_1_1D210(M753_VECTOR *vec, u32 num)
{
    M753_VectorReserve(vec, num, sizeof(HuVecF), 0x15555555);
}

/* ---- camera_ut1.cpp ---- */

static inline void M753_CamFromQuat(M753_CAMERA *cam, HuVecF *pos, Quaternion *rot)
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

void fn_1_1D434(M753_CAMERA *cam, M753_CAMQUAT *src)
{
    M753_CamFromQuat(cam, &src->pos, &src->rot);
}

void fn_1_1D4D4(M753_CAMERA *cam, M753_CAMQUAT *dst)
{
    Mtx m;
    fn_1_1BB90(cam, m);
    dst->pos.x = cam->pos.x;
    dst->pos.y = cam->pos.y;
    dst->pos.z = cam->pos.z;
    C_QUATMtx(&dst->rot, m);
}

void fn_1_1D538(M753_CAMERA *cam, M753_CAMQUAT *a, M753_CAMQUAT *b, float t)
{
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    C_QUATSlerp(&a->rot, &b->rot, &rot, t);
    PSVECScale(&a->pos, &va, 1.0f - t);
    PSVECScale(&b->pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M753_CamFromQuat(cam, &pos, &rot);
}

void fn_1_1D648(M753_CAMERA *cam, M753_CAMERA *a, M753_CAMERA *b, float t)
{
    Mtx m;
    M753_CAMQUAT qa;
    M753_CAMQUAT qb;
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    fn_1_1BB90(a, m);
    qa.pos.x = a->pos.x;
    qa.pos.y = a->pos.y;
    qa.pos.z = a->pos.z;
    C_QUATMtx(&qa.rot, m);
    fn_1_1BB90(b, m);
    qb.pos.x = b->pos.x;
    qb.pos.y = b->pos.y;
    qb.pos.z = b->pos.z;
    C_QUATMtx(&qb.rot, m);
    C_QUATSlerp(&qa.rot, &qb.rot, &rot, t);
    PSVECScale(&qa.pos, &va, 1.0f - t);
    PSVECScale(&qb.pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M753_CamFromQuat(cam, &pos, &rot);
}


/* from m756DLL lib fn_1_15498 */
extern void *lbl_1_data_B70[8];
M753_CAMMOTION *fn_1_1D7B8(M753_CAMMOTION *cam, u32 dataNum, u16 camBit)
{
    cam->model.id = -1;
    fn_1_23F4C(&cam->listener, 1002);
    cam->vtbl = lbl_1_data_B70;
    cam->listener.vtbl = &lbl_1_data_B70[2];
    cam->motion = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_1D8E0(cam, camBit);
    fn_1_280C8(&cam->model, 0x40000002);
    return cam;
}

/* from m756DLL lib fn_1_15530 */
M753_CAMMOTION *fn_1_1D850(M753_CAMMOTION *cam, s16 del)
{
    if (cam) {
        cam->vtbl = lbl_1_data_B70;
        cam->listener.vtbl = &lbl_1_data_B70[2];
        Hu3DMotionKill(cam->motion);
        fn_1_24028(&cam->listener, 0);
        if (cam) {
            fn_1_28080(&cam->model, -1);
        }
        if (del > 0) {
            fn_1_1A83C(cam);
        }
    }
    return cam;
}

/* from m756DLL lib fn_1_155C0 */
void fn_1_1D8E0(M753_CAMMOTION *cam, u16 camBit)
{
    fn_1_28080(&cam->model, Hu3DModelCameraCreate(cam->motion, camBit));
    Hu3DCameraMotionStart(cam->model.id, camBit);
    fn_1_2845C(&cam->model, 0);
    fn_1_29224(&cam->model, 1.0f, 1);
}

/* from m756DLL lib fn_1_1CDB8 */
void fn_1_1D96C(M753_CAMMOTION *cam, u16 camBit)
{
    if (fn_1_1DA1C(cam)) {
        Hu3DCameraMotionOn(cam->model.id, camBit);
    }
}

/* from m756DLL lib fn_1_156A8 */
void fn_1_1D9C8(M753_CAMMOTION *cam)
{
    if (fn_1_1DA1C(cam)) {
        Hu3DCameraMotionOff(cam->model.id);
    }
}

/* from m756DLL lib fn_1_1DE38 */
u8 fn_1_1DA1C(M753_CAMMOTION *cam)
{
    return cam->model.id != -1;
}

/* from m756DLL lib fn_1_15730 */
float fn_1_1DA50(M753_CAMMOTION *cam)
{
    float max;
    if (cam->model.id == -1) {
        return 0.0f;
    }
    max = fn_1_29188(&cam->model);
    return fn_1_2909C(&cam->model) / max;
}

/* from m756DLL lib fn_1_1CF14 */
void fn_1_1DAC8(M753_CAMMOTION *cam)
{
    if (cam->model.id != -1 && fn_1_293CC(&cam->model)) {
        fn_1_28080(&cam->model, -1);
    }
}

/* from m756DLL lib fn_1_15808 */
void fn_1_1DB28(M753_LISTENER *listener)
{
    fn_1_1DAC8((M753_CAMMOTION *)((u8 *)listener - 4));
}

/* from m756DLL lib fn_1_15810 */
M753_CAMMOTION *fn_1_1DB30(M753_LISTENER *listener, s16 del)
{
    return fn_1_1D850((M753_CAMMOTION *)((u8 *)listener - 4), del);
}

/* from m756DLL lib fn_1_15818 */
M753_MODEL *fn_1_1DB38(M753_MODEL *model, s16 del)
{
    if (model) {
        fn_1_28080(model, -1);
        if (del > 0) {
            fn_1_1A83C(model);
        }
    }
    return model;
}
/* camera motion vtable: rtti words, then dtor/event entries */
void *lbl_1_data_B70[8] = { NULL, NULL, NULL, NULL, fn_1_1DB30, fn_1_1DB28, fn_1_1D850, fn_1_1DAC8 };





/* ---- chara_motion.cpp ---- */



/* ---- debug.cpp ---- */

void fn_1_1DB90(void) { }

void fn_1_1DB94(void) { }

M753_DEBUGCAM *fn_1_1DB98(M753_DEBUGCAM *dbg)
{
    dbg->flag7 = 0;
    dbg->flag6 = 0;
    dbg->flag5 = 1;
    fn_1_1BCA0(&dbg->cam);
    return dbg;
}

void fn_1_1DBFC(M753_DEBUGCAM *dbg, s32 a, s32 b) { }

M753_CAMERA *fn_1_1DC00(M753_CAMERA *dst, M753_CAMERA *src)
{
    *dst = *src;
    return dst;
}

/* ---- event.cpp: CEventBroadcaster and its std::map / std::set / priority_queue code ---- */

M753_BROADCASTER *lbl_1_bss_158;
extern void *lbl_1_bss_2C; /* game.c */

/* CEventReceiver vtables: slot 3 is OnEvent, pure in the base. */
void *lbl_1_data_BC8[4] = { NULL, NULL, fn_1_1EA34, NULL };
extern void *lbl_1_data_140[];

#define M753_SET_END(set) ((M753_TREENODE *)&(set)->root)
#define M753_SET_PARENT(node, parent) ((node)->parentColor = (u32)(parent) | ((node)->parentColor & 1))

static inline M753_TREENODE *M753_TreeMin(M753_TREENODE *node)
{
    while (node->left) {
        node = node->left;
    }
    return node;
}

/* In-order successor; the header (end) follows the last node. */
static inline M753_TREENODE *M753_TreeNext(M753_TREENODE *node)
{
    M753_TREENODE *parent;
    if (node->right) {
        return M753_TreeMin(node->right);
    }
    while (node != (parent = M753_TREE_PARENT(node))->left) {
        node = parent;
    }
    return parent;
}

/* Links a new node under parent and rebalances. */
static inline void M753_TreeLink(u32 *size, M753_TREENODE **rootp, M753_TREENODE **leftmostp, M753_TREENODE *parent, u8 left,
    u8 leftmost, M753_TREENODE *node)
{
    node->right = NULL;
    node->left = NULL;
    M753_SET_PARENT(node, parent);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    (*size)++;
    fn_1_19E44(node, *rootp);
    if (leftmost) {
        *leftmostp = node;
    }
}

static inline void M753_BroadcasterInit(M753_BROADCASTER *bc)
{
    u8 comp;
    u8 alloc;
    u8 qcomp;
    M753_VECTOR empty;
    fn_1_1FD7C(&bc->channels, &comp, &alloc);
    empty.cap = 0;
    empty.size = 0;
    empty.data = NULL;
    fn_1_22C94(&bc->queue, &qcomp, &empty);
    fn_1_22210(&empty, 0);
    lbl_1_bss_158 = bc;
    bc->frame = 0;
    bc->time = 0.0f;
}

M753_BROADCASTER *fn_1_1DC60(M753_BROADCASTER *bc)
{
    M753_BroadcasterInit(bc);
    return bc;
}

M753_EVQUEUE *fn_1_1DD18(M753_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue && queue) {
            fn_1_22210(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_1A83C(queue);
        }
    }
    return queue;
}

M753_EVQUEUE *fn_1_1DD80(M753_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue) {
            fn_1_22210(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_1A83C(queue);
        }
    }
    return queue;
}

M753_VECTOR *fn_1_1DDE0(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_22210(vec, 0);
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

M753_TREE *fn_1_1DE38(M753_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1F448(map, (M753_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_1A83C(map);
        }
    }
    return map;
}

static inline void M753_BroadcasterKill(M753_BROADCASTER *bc)
{
    lbl_1_bss_158 = NULL;
    if (&bc->queue && &bc->queue && &bc->queue) {
        fn_1_22210(&bc->queue.events, 0);
    }
    if (bc && bc && bc->channels.root) {
        fn_1_1F448(&bc->channels, (M753_CHNODE *)bc->channels.root);
    }
}

M753_BROADCASTER *fn_1_1DEBC(M753_BROADCASTER *bc, s16 del)
{
    if (bc) {
        M753_BroadcasterKill(bc);
        if (del > 0) {
            fn_1_1A83C(bc);
        }
    }
    return bc;
}

/* Subscribes value to channel ch, adding the channel the first time. */
void fn_1_1DF88(M753_TREE *map, s32 ch, void *value)
{
    M753_INSRESULT result;
    M753_CHNODE *it;
    fn_1_1F284(&it, map, &ch);
    if (it == (M753_CHNODE *)M753_TREE_END(map)) {
        M753_SET set;
        M753_CHPAIR pair;
        M753_CHPAIR copy;
        M753_INSRESULT ins;
        u8 comp;
        u8 alloc;
        fn_1_2045C(&set, &comp, &alloc);
        fn_1_21EB8(&pair, ch, &set);
        copy.ch = pair.ch;
        fn_1_20358(&copy.set, &pair.set);
        fn_1_1FC28(&ins, map, &copy);
        it = ins.node;
        if (copy.set.root) {
            fn_1_1FDBC(&copy.set, copy.set.root);
        }
        if (pair.set.root) {
            fn_1_1FDBC(&pair.set, pair.set.root);
        }
        if (set.root) {
            fn_1_1FDBC(&set, set.root);
        }
    }
    fn_1_2021C(&result, &it->set, &value);
}

M753_CHPAIR *fn_1_1E134(M753_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_1FDBC(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_1A83C(pair);
        }
    }
    return pair;
}

M753_CHPAIR *fn_1_1E1C8(M753_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_1FDBC(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_1A83C(pair);
        }
    }
    return pair;
}

/* Unsubscribes value from every channel. */
void fn_1_1E25C(M753_TREE *map, void *value)
{
    M753_TREENODE *it = map->leftmost;
    M753_TREENODE *end = M753_TREE_END(map);
    while (it != end) {
        fn_1_1F1E8(&((M753_CHNODE *)it)->set, &value);
        fn_1_1F390(&it);
    }
}

void *fn_1_1E2EC(void *owner)
{
    M753_BROADCASTER *bc;
    lbl_1_bss_2C = owner;
    bc = fn_1_1A73C(sizeof(M753_BROADCASTER));
    if (bc) {
        M753_BroadcasterInit(bc);
    }
    return owner;
}

void *fn_1_1E3C0(void *owner, s16 del)
{
    if (owner) {
        M753_BROADCASTER *bc = lbl_1_bss_158;
        if (bc) {
            M753_BroadcasterKill(bc);
            fn_1_1A83C(bc);
        }
        if (owner) {
            lbl_1_bss_2C = NULL;
        }
        if (del > 0) {
            fn_1_1A83C(owner);
        }
    }
    return owner;
}

/* Advances the clock one frame and delivers the queued messages that are due. */
void fn_1_1E4C4(void)
{
    M753_BROADCASTER *bc = lbl_1_bss_158;
    float time;
    if (bc) {
        bc->frame++;
        time = fn_1_21FF0(bc->frame);
        bc->time = time;
        while (bc->queue.events.size) {
            M753_EVENT *event = bc->queue.events.data;
            if (event->time > time) {
                break;
            }
            fn_1_1E594(bc, (M753_EVMSG *)event);
            fn_1_22B7C(&bc->queue);
        }
    }
}

static inline void M753_Dispatch(M753_BROADCASTER *bc, M753_EVMSG *msg)
{
    M753_CHNODE *it;
    fn_1_1F284(&it, &bc->channels, &msg->ch);
    if (it != (M753_CHNODE *)M753_TREE_END(&bc->channels) && it->set.size) {
        M753_EVFUNC func;
        M753_TREENODE *node;
        M753_TREENODE *end = M753_SET_END(&it->set);
        func.func = fn_1_1E75C;
        func.msg = msg;
        for (node = it->set.leftmost; node != end; fn_1_1F390(&node)) {
            func.func((M753_EVRECV *)node->key, func.msg);
        }
    }
    else {
        printf("CEventBroadcaster::WARNING\nlistener not found in ch.%d\n", msg->ch);
    }
}

void fn_1_1E594(M753_BROADCASTER *bc, M753_EVMSG *msg)
{
    M753_Dispatch(bc, msg);
}

u8 fn_1_1E75C(M753_EVRECV *recv, M753_EVMSG *msg)
{
    ((void (*)(M753_EVRECV *, M753_EVMSG *))recv->vtbl[3])(recv, msg);
    return 0;
}

static inline void M753_Send(M753_EVMSG *msg, float delay)
{
    M753_BROADCASTER *bc = lbl_1_bss_158;
    if (bc) {
        if (delay > 0.0f) {
            M753_EVENT event;
            float time = bc->time + delay;
            event.ch = msg->ch;
            event.p1 = msg->p1;
            event.p2 = msg->p2;
            event.time = time;
            fn_1_22C00(&bc->queue, &event);
        }
        else {
            M753_Dispatch(bc, msg);
        }
    }
}

void fn_1_1E79C(M753_EVMSG *msg, float delay)
{
    M753_Send(msg, delay);
}

/* CEventReceiver ctor and dtor. */
M753_EVRECV *fn_1_1EA18(M753_EVRECV *recv)
{
    recv->vtbl = lbl_1_data_140;
    recv->vtbl = lbl_1_data_BC8;
    return recv;
}

M753_EVRECV *fn_1_1EA34(M753_EVRECV *recv, s16 del)
{
    if (recv) {
        M753_BROADCASTER *bc;
        recv->vtbl = lbl_1_data_BC8;
        bc = lbl_1_bss_158;
        if (bc) {
            fn_1_1E25C(&bc->channels, recv);
        }
        if (recv) {
            recv->vtbl = lbl_1_data_140;
        }
        if (del > 0) {
            fn_1_1A83C(recv);
        }
    }
    return recv;
}

void fn_1_1EB20(M753_EVRECV *recv, s32 ch)
{
    fn_1_1DF88(&lbl_1_bss_158->channels, ch, recv);
}

void fn_1_1EB74(s32 ch, s32 p1, s32 p2, float delay)
{
    M753_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = p2;
    M753_Send(&msg, delay);
}

void fn_1_1EE38(s32 ch, s32 p1, float delay)
{
    M753_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = 0;
    M753_Send(&msg, delay);
}

M753_TREE *fn_1_1F0F0(M753_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1F448(map, (M753_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_1A83C(map);
        }
    }
    return map;
}

M753_SET *fn_1_1F16C(M753_SET *set, s16 del)
{
    if (set) {
        if (set->root) {
            fn_1_1FDBC(set, set->root);
        }
        if (del > 0) {
            fn_1_1A83C(set);
        }
    }
    return set;
}

/* set::erase(value): 1 if it was there. */
u8 fn_1_1F1E8(M753_SET *set, void **value)
{
    M753_TREENODE *it;
    fn_1_2049C(&it, set, value);
    if (it == M753_SET_END(set)) {
        return 0;
    }
    fn_1_20F9C(set, &it);
    return 1;
}

/* map::find (signed keys). */
void fn_1_1F284(M753_CHNODE **result, M753_TREE *map, s32 *ch)
{
    M753_CHNODE *node = (M753_CHNODE *)map->root;
    M753_CHNODE *lower = (M753_CHNODE *)M753_TREE_END(map);
    while (node) {
        if (!(node->ch < *ch)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == (M753_CHNODE *)M753_TREE_END(map) || *ch < lower->ch) {
        *result = (M753_CHNODE *)M753_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* iterator++ */
void fn_1_1F390(M753_TREENODE **it)
{
    *it = M753_TreeNext(*it);
}

/* Destroys a channel subtree with its listener sets. */
void fn_1_1F448(M753_TREE *map, M753_CHNODE *node)
{
    if (node->left) {
        fn_1_1F448(map, node->left);
    }
    if (node->right) {
        fn_1_1F448(map, node->right);
    }
    fn_1_1E134((M753_CHPAIR *)&node->ch, -1);
    fn_1_1A83C(node);
}

void *fn_1_1FC10(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1FC18(void *tree)
{
    return tree;
}

void *fn_1_1FC1C(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1FC24(void *tree)
{
    return tree;
}

/* map::insert(pair) */
void fn_1_1FC28(M753_INSRESULT *result, M753_TREE *map, void *pair)
{
    M753_CHPAIR *value = pair;
    M753_CHNODE *found = NULL;
    M753_CHNODE *parent = (M753_CHNODE *)M753_TREE_END(map);
    M753_CHNODE *node = (M753_CHNODE *)map->root;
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
        result->node = fn_1_20584(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void *fn_1_1FD7C(M753_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M753_TREE_END(map);
    return map;
}

void fn_1_1FDBC(M753_SET *set, M753_TREENODE *node)
{
    if (node->left) {
        fn_1_1FDBC(set, node->left);
    }
    if (node->right) {
        fn_1_1FDBC(set, node->right);
    }
    fn_1_1A83C(node);
}

/* set::insert(value) */
void fn_1_2021C(M753_INSRESULT *result, M753_SET *set, void **value)
{
    M753_TREENODE *found = NULL;
    M753_TREENODE *parent = M753_SET_END(set);
    M753_TREENODE *node = set->root;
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
        result->node = fn_1_206C4(set, parent, left, leftmost, value);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

/* set copy constructor */
M753_SET *fn_1_20358(M753_SET *dst, M753_SET *src)
{
    dst->size = src->size;
    dst->root = src->root;
    dst->leftmost = src->leftmost;
    if (src->root) {
        dst->root = fn_1_20810(dst, src->root);
        M753_SET_PARENT(dst->root, M753_SET_END(dst));
        dst->leftmost = M753_TreeMin(dst->root);
    }
    else {
        dst->leftmost = M753_SET_END(dst);
    }
    return dst;
}

void *fn_1_2045C(M753_SET *set, u8 *comp, u8 *alloc)
{
    set->size = 0;
    set->root = NULL;
    set->leftmost = M753_SET_END(set);
    return set;
}

/* set::find */
void fn_1_2049C(M753_TREENODE **result, M753_SET *set, void **value)
{
    M753_TREENODE *node = set->root;
    M753_TREENODE *lower = M753_SET_END(set);
    while (node) {
        if (!(node->key < (u32)*value)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M753_SET_END(set) || (u32)*value < lower->key) {
        *result = M753_SET_END(set);
    }
    else {
        *result = lower;
    }
}

M753_CHNODE *fn_1_20584(M753_TREE *map, M753_CHNODE *parent, u8 left, u8 leftmost, void *pair)
{
    M753_CHNODE *node;
    if (map->size > (u32)-2) {
        fprintf(M753_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1A73C(sizeof(M753_CHNODE));
    if (node == NULL) {
        fprintf(M753_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    fn_1_2209C(&map->root, (M753_CHPAIR *)&node->ch, pair);
    M753_TreeLink(&map->size, &map->root, &map->leftmost, (M753_TREENODE *)parent, left, leftmost, (M753_TREENODE *)node);
    return node;
}

M753_TREENODE *fn_1_206C4(M753_SET *set, M753_TREENODE *parent, u8 left, u8 leftmost, void **value)
{
    M753_TREENODE *node;
    if (set->size > (u32)-2) {
        fprintf(M753_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1A73C(0x10);
    if (node == NULL) {
        fprintf(M753_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = (u32)*value;
    }
    M753_TreeLink(&set->size, &set->root, &set->leftmost, parent, left, leftmost, node);
    return node;
}

/* Copies a listener subtree. */
M753_TREENODE *fn_1_20810(M753_SET *set, M753_TREENODE *src)
{
    M753_TREENODE *node = fn_1_1A73C(0x10);
    if (node == NULL) {
        fprintf(M753_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    node->right = NULL;
    node->left = NULL;
    node->key = src->key;
    node->parentColor = (node->parentColor & ~1) | (src->parentColor & 1);
    if (src->left) {
        node->left = fn_1_20810(set, src->left);
        M753_SET_PARENT(node->left, node);
    }
    if (src->right) {
        node->right = fn_1_20810(set, src->right);
        M753_SET_PARENT(node->right, node);
    }
    return node;
}

void fn_1_20F00(u32 *parentColor, u8 red)
{
    if (red) {
        *parentColor |= 1;
    }
    else {
        *parentColor &= ~1;
    }
}

void fn_1_20F2C(M753_TREENODE *node, u8 red)
{
    if (red) {
        node->parentColor |= 1;
    }
    else {
        node->parentColor &= ~1;
    }
}

u8 fn_1_20F58(M753_TREENODE *node)
{
    return (node->parentColor & 1) != 0;
}

void fn_1_20F88(u32 *parentColor, M753_TREENODE *parent)
{
    *parentColor = (u32)parent | (*parentColor & 1);
}

/* set::erase(iterator) */
void fn_1_20F9C(M753_SET *set, M753_TREENODE **it)
{
    M753_TREENODE *node = *it;
    if (*it == set->leftmost) {
        *it = M753_TreeNext(*it);
        set->leftmost = *it;
    }
    fn_1_210D8(node, set->root);
    fn_1_1A83C(node);
    set->size--;
}

/* Unlinks z from the tree whose root is given and restores the red-black rules. */
void fn_1_210D8(M753_TREENODE *z, M753_TREENODE *root)
{
    M753_TREENODE *y = z;
    M753_TREENODE *x;
    M753_TREENODE *xParent;
    M753_TREENODE *w;
    M753_TREENODE *zParent;
    u32 color;

    if (y->left == NULL) {
        x = y->right;
    }
    else if (y->right == NULL) {
        x = y->left;
    }
    else {
        y = M753_TreeMin(y->right);
        x = y->right;
    }
    zParent = M753_TREE_PARENT(z);
    if (y != z) {
        M753_SET_PARENT(z->left, y);
        y->left = z->left;
        if (y != z->right) {
            xParent = M753_TREE_PARENT(y);
            if (x) {
                M753_SET_PARENT(x, xParent);
            }
            xParent->left = x;
            y->right = z->right;
            M753_SET_PARENT(z->right, y);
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
            M753_SET_PARENT(x, xParent);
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
    if (M753_TREE_RED(z)) {
        return;
    }
    while (x != root && (x == NULL || !M753_TREE_RED(x))) {
        if (x == xParent->left) {
            w = xParent->right;
            if (M753_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_1A34C(xParent, &root);
                w = xParent->right;
            }
            if ((w->left == NULL || !M753_TREE_RED(w->left)) && (w->right == NULL || !M753_TREE_RED(w->right))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M753_TREE_PARENT(xParent);
            }
            else {
                if (w->right == NULL || !M753_TREE_RED(w->right)) {
                    if (w->left) {
                        w->left->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_1A284(w, &root);
                    w = xParent->right;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->right) {
                    w->right->parentColor &= ~1;
                }
                fn_1_1A34C(xParent, &root);
                break;
            }
        }
        else {
            w = xParent->left;
            if (M753_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_1A284(xParent, &root);
                w = xParent->left;
            }
            if ((w->right == NULL || !M753_TREE_RED(w->right)) && (w->left == NULL || !M753_TREE_RED(w->left))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M753_TREE_PARENT(xParent);
            }
            else {
                if (w->left == NULL || !M753_TREE_RED(w->left)) {
                    if (w->right) {
                        w->right->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_1A34C(w, &root);
                    w = xParent->left;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->left) {
                    w->left->parentColor &= ~1;
                }
                fn_1_1A284(xParent, &root);
                break;
            }
        }
    }
    if (x) {
        x->parentColor &= ~1;
    }
}

void *fn_1_21EB8(void *pair, s32 ch, M753_SET *set)
{
    M753_CHPAIR *p = pair;
    p->ch = ch;
    fn_1_20358(&p->set, set);
    return p;
}

M753_SET *fn_1_21F10(M753_SET *set, s16 del)
{
    if (set) {
        if (set && set->root) {
            fn_1_1FDBC(set, set->root);
        }
        if (del > 0) {
            fn_1_1A83C(set);
        }
    }
    return set;
}

void *fn_1_21F94(void *owner, s16 del)
{
    if (owner) {
        lbl_1_bss_2C = NULL;
        if (del > 0) {
            fn_1_1A83C(owner);
        }
    }
    return owner;
}

/* Frames to seconds. */
float fn_1_21FF0(float frames)
{
    return 0.016666666666666666 * frames;
}

void fn_1_22008(void *alloc) { }
void fn_1_2200C(void *alloc) { }
void fn_1_22010(void *alloc) { }
void fn_1_22014(void *alloc) { }
void fn_1_22018(void *alloc) { }

void fn_1_2201C(void *alloc, void *ptr)
{
    fn_1_1A83C(ptr);
}

void fn_1_22044(void *alloc) { }

void fn_1_22048(void *alloc, void *ptr)
{
    fn_1_1A83C(ptr);
}

void fn_1_22070(void *alloc, void *pair)
{
    fn_1_1E134(pair, -1);
}

void fn_1_2209C(void *alloc, M753_CHPAIR *dst, M753_CHPAIR *src)
{
    if (dst) {
        fn_1_220F0(dst, src);
    }
}

void *fn_1_220F0(M753_CHPAIR *dst, M753_CHPAIR *src)
{
    dst->ch = src->ch;
    fn_1_2213C(&dst->set, &src->set);
    return dst;
}

M753_SET *fn_1_2213C(M753_SET *dst, M753_SET *src)
{
    fn_1_20358(dst, src);
    return dst;
}

void fn_1_22178(void *alloc, u32 *ptr, u32 *value)
{
    if (ptr) {
        *ptr = *value;
    }
}

void *fn_1_221AC(void *alloc, u32 num)
{
    void *ptr = fn_1_1A73C(num * 16);
    if (ptr == NULL) {
        fprintf(M753_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    return ptr;
}

void *fn_1_22210(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_2229C(vec);
        if (vec->data) {
            fn_1_1A83C(vec->data);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

void fn_1_2229C(M753_VECTOR *vec)
{
    vec->size = 0;
}

/* vector::assign(first, last) into an empty vector */
void fn_1_222F8(M753_VECTOR *vec, M753_EVENT *first, M753_EVENT *last, u8 *alloc)
{
    u32 num = last - first;
    if (num) {
        M753_EVENT *data;
        u32 i;
        if (num > 0x0FFFFFFF) {
            fprintf(M753_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_1A73C(num * sizeof(M753_EVENT));
        if (data == NULL) {
            fprintf(M753_STDERR, "Memory allocation failure");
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

void fn_1_22478(M753_VECTOR *vec, M753_EVENT *pos, s32 num, M753_EVENT *value)
{
    M753_VectorInsert(vec, pos, num, value, sizeof(M753_EVENT), 0x0FFFFFFF);
}

/* priority_queue::pop */
void fn_1_22B7C(M753_EVQUEUE *queue)
{
    u8 comp = queue->comp;
    M753_EVENT *data = queue->events.data;
    fn_1_22EA0(data, data + queue->events.size, &comp);
    queue->events.size--;
}

/* priority_queue::push */
void fn_1_22C00(M753_EVQUEUE *queue, M753_EVENT *event)
{
    u8 comp;
    M753_EVENT *data;
    fn_1_22478(&queue->events, (M753_EVENT *)queue->events.data + queue->events.size, 1, event);
    comp = queue->comp;
    data = queue->events.data;
    fn_1_22D78(data, data + queue->events.size, &comp);
}

M753_EVQUEUE *fn_1_22C94(M753_EVQUEUE *queue, u8 *comp, M753_VECTOR *src)
{
    u8 alloc;
    u8 heapComp;
    M753_EVENT *data;
    queue->events.cap = 0;
    queue->events.size = 0;
    queue->events.data = NULL;
    data = src->data;
    fn_1_222F8(&queue->events, data, data + src->size, &alloc);
    queue->comp = *comp;
    heapComp = queue->comp;
    data = queue->events.data;
    fn_1_22FC4(data, data + queue->events.size, &heapComp);
    return queue;
}

/* push_heap: the earliest time on top. */
void fn_1_22D78(M753_EVENT *first, M753_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 hole;
    s32 parent;
    M753_EVENT value;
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
void fn_1_22EA0(M753_EVENT *first, M753_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    M753_EVENT value;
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
        fn_1_2314C(first, num, 0, &value, comp);
    }
}

/* make_heap */
void fn_1_22FC4(M753_EVENT *first, M753_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 parent;
    if (num < 2) {
        return;
    }
    for (parent = (num - 2) / 2;; parent--) {
        s32 child = 2 * parent + 2;
        M753_EVENT value;
        if (child == num || first[child].time > first[child - 1].time) {
            child--;
        }
        if (first[parent].time > first[child].time) {
            value = first[parent];
            first[parent] = first[child];
            fn_1_2314C(first, num, child, &value, comp);
        }
        if (parent == 0) {
            break;
        }
    }
}

/* Sifts value down from hole. */
void fn_1_2314C(M753_EVENT *first, s32 len, s32 hole, M753_EVENT *value, u8 *comp)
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

extern M753_GOBJMAN *lbl_1_bss_20; /* game.c */

void *lbl_1_data_C90[4] = { NULL, NULL, fn_1_24028, NULL };

void *fn_1_23238(void *a, void *b)
{
    return b;
}

void fn_1_23240(char *msg)
{
    fprintf(M753_STDERR, msg);
    fn_800F6464();
}

/* ---- Event dispatcher: a receiver that passes each event on to the handlers registered for
 * its first parameter (a std::multimap<s32, handler *>). Not in m702. ---- */

void *lbl_1_data_C48[4] = { NULL, NULL, fn_1_23310, fn_1_234B8 };

M753_EVDISPATCH *fn_1_2327C(M753_EVDISPATCH *disp, s32 ch)
{
    M753_TREE *tree;
    u8 comp;
    u8 alloc;

    fn_1_1EA18(&disp->base);
    disp->base.vtbl = lbl_1_data_C48;
    tree = fn_1_1A73C(sizeof(M753_TREE));
    if (tree != NULL) {
        tree = fn_1_23D9C(tree, &comp, &alloc);
    }
    disp->handlers = tree;
    fn_1_1EB20(&disp->base, ch);
    return disp;
}

static inline void M753_HandlersKill(M753_TREE *tree)
{
    if (tree != NULL) {
        if (tree != NULL && tree != NULL && tree->root != NULL) {
            fn_1_2385C(tree, tree->root);
        }
        fn_1_1A83C(tree);
    }
}

M753_EVDISPATCH *fn_1_23310(M753_EVDISPATCH *disp, s16 del)
{
    M753_TREE *tree;
    M753_TREENODE *it;
    M753_TREENODE *end;
    M753_EVHANDLER *handler;

    if (disp != NULL) {
        disp->base.vtbl = lbl_1_data_C48;
        tree = disp->handlers;
        it = tree->leftmost;
        end = M753_TREE_END(tree);
        while (it != end) {
            handler = it->value;
            if (handler != NULL) {
                handler = ((M753_EVHANDLER *(*)(M753_EVHANDLER *, s16))handler->vtbl[2])(handler, 1);
            }
            fn_1_1F390(&it);
        }
        if (&disp->handlers != NULL) {
            M753_HandlersKill(disp->handlers);
        }
        fn_1_1EA34(&disp->base, 0);
        if (del > 0) {
            fn_1_1A83C(disp);
        }
    }
    return disp;
}

/* Registers handler for events whose first parameter is key. */
void fn_1_23450(M753_EVDISPATCH *disp, M753_EVHANDLER *handler, s32 key)
{
    M753_TREEPAIR pair;
    M753_TREENODE *result;

    pair.key = key;
    pair.value = handler;
    fn_1_23CC8(&result, disp->handlers, &pair);
}

void fn_1_234B8(M753_EVDISPATCH *disp, M753_EVMSG *msg)
{
    M753_TREE *tree = disp->handlers;
    M753_TREENODE *it;
    M753_TREENODE *last;
    M753_EVHANDLER *handler;

    fn_1_2372C(&it, tree, &msg->p1);
    fn_1_237C4(&last, tree, &msg->p1);
    while (it != last) {
        handler = it->value;
        ((void (*)(M753_EVHANDLER *, M753_EVMSG *))handler->vtbl[3])(handler, msg);
        fn_1_1F390(&it);
    }
}

M753_TREE **fn_1_23560(M753_TREE **owner, s16 del)
{
    if (owner != NULL) {
        M753_HandlersKill(*owner);
        if (del > 0) {
            fn_1_1A83C(owner);
        }
    }
    return owner;
}

M753_TREE *fn_1_23600(M753_TREE *tree, s16 del)
{
    if (tree != NULL) {
        if (tree != NULL && tree->root != NULL) {
            fn_1_2385C(tree, tree->root);
        }
        if (del > 0) {
            fn_1_1A83C(tree);
        }
    }
    return tree;
}

void fn_1_23684(void *alloc, M753_TREENODE *node)
{
    fn_1_1A83C(node);
}

void fn_1_236AC(void *alloc, M753_TREEPAIR *pair) { }

M753_TREE *fn_1_236B0(M753_TREE *tree, s16 del)
{
    if (tree != NULL) {
        if (tree->root != NULL) {
            fn_1_2385C(tree, tree->root);
        }
        if (del > 0) {
            fn_1_1A83C(tree);
        }
    }
    return tree;
}

/* lower_bound */
M753_TREENODE **fn_1_2372C(M753_TREENODE **result, M753_TREE *tree, s32 *key)
{
    M753_TREENODE *node = tree->root;
    M753_TREENODE *lower = M753_TREE_END(tree);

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
M753_TREENODE **fn_1_237C4(M753_TREENODE **result, M753_TREE *tree, s32 *key)
{
    M753_TREENODE *node = tree->root;
    M753_TREENODE *upper = M753_TREE_END(tree);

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
void fn_1_2385C(M753_TREE *tree, M753_TREENODE *node)
{
    if (node->left != NULL) {
        fn_1_2385C(tree, node->left);
    }
    if (node->right != NULL) {
        fn_1_2385C(tree, node->right);
    }
    fn_1_236AC(fn_1_23CC4(tree), (M753_TREEPAIR *)&node->key);
    fn_1_23684(fn_1_23CBC(tree), node);
}

void *fn_1_23CBC(M753_TREE *tree)
{
    return &tree->root;
}

void *fn_1_23CC4(M753_TREE *tree)
{
    return tree;
}

/* insert (equal keys allowed) */
M753_TREENODE **fn_1_23CC8(M753_TREENODE **result, M753_TREE *tree, M753_TREEPAIR *pair)
{
    M753_TREENODE *parent = M753_TREE_END(tree);
    M753_TREENODE *node = tree->root;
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
    *result = fn_1_23DDC(tree, parent, left, leftmost, pair);
    return result;
}

M753_TREE *fn_1_23D9C(M753_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M753_TREE_END(tree);
    return tree;
}

M753_TREENODE *fn_1_23DDC(M753_TREE *tree, M753_TREENODE *parent, u8 left, u8 leftmost, M753_TREEPAIR *pair)
{
    M753_TREENODE *node;

    if (tree->size > (u32)-2) {
        fprintf(M753_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1A73C(sizeof(M753_TREENODE));
    if (node == NULL) {
        fprintf(M753_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M753_TreeLink(&tree->size, &tree->root, &tree->leftmost, parent, left, leftmost, node);
    return node;
}

void fn_1_23F44(void *alloc) { }

void fn_1_23F48(void *alloc) { }

/* CEventListener: a list node in the game object manager under its event id. */
M753_LISTENER *fn_1_23F4C(M753_LISTENER *obj, s32 eventId)
{
    fn_1_265EC(&obj->node);
    obj->vtbl = lbl_1_data_C90;
    obj->eventId = eventId;
    fn_1_243D0(lbl_1_bss_20, obj);
    return obj;
}

M753_LISTENER *fn_1_23FD0(M753_LISTENER *obj, s16 del)
{
    if (obj) {
        fn_1_265F8(&obj->node, 0);
        if (del > 0) {
            fn_1_1A83C(obj);
        }
    }
    return obj;
}

M753_LISTENER *fn_1_24028(M753_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_C90;
        if (obj) {
            fn_1_265F8(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_1A83C(obj);
        }
    }
    return obj;
}

M753_GOBJMAN *fn_1_24094(M753_GOBJMAN *man)
{
    u8 comp[6];
    lbl_1_bss_20 = man;
    fn_1_25888(&man->lists, &comp[4], &comp[5]);
    fn_1_25E88(&man->pre, &comp[2], &comp[3]);
    fn_1_25E88(&man->post, &comp[0], &comp[1]);
    return man;
}

M753_TREE *fn_1_24120(M753_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_258C8(map, map->root);
        }
        if (del > 0) {
            fn_1_1A83C(map);
        }
    }
    return map;
}

/* Deletes every object still registered, then the lists and the hooks. */
M753_GOBJMAN *fn_1_241A4(M753_GOBJMAN *man, s16 del)
{
    if (man) {
        M753_TREENODE *it = man->lists.leftmost;
        M753_TREENODE *end = M753_TREE_END(&man->lists);
        while (it != end) {
            M753_LINKNODE *head = it->value;
            M753_LINKNODE *head2;
            while (!(head->next == head && head->next == head->prev)) {
                M753_LISTENER *obj = (M753_LISTENER *)head->prev;
                if (obj) {
                    ((void *(*)(M753_LISTENER *, s16))obj->vtbl[2])(obj, 1);
                }
            }
            head2 = it->value;
            if (head2) {
                fn_1_265F8(head2, 0);
                fn_1_1A83C(head2);
            }
            fn_1_1F390(&it);
        }
        if (&man->post && &man->post && man->post.root) {
            fn_1_258C8(&man->post, man->post.root);
        }
        if (&man->pre && &man->pre && man->pre.root) {
            fn_1_258C8(&man->pre, man->pre.root);
        }
        if (man && man && man->lists.root) {
            fn_1_252C8(&man->lists, man->lists.root);
        }
        if (man) {
            lbl_1_bss_20 = NULL;
        }
        if (del > 0) {
            fn_1_1A83C(man);
        }
    }
    return man;
}

/* Adds obj to the list of its event id, making the list the first time. */
void fn_1_243D0(M753_GOBJMAN *man, M753_LISTENER *obj)
{
    M753_TREENODE *it;
    s32 id = obj->eventId;
    fn_1_24E44(&it, &man->lists, &id);
    if (it == M753_TREE_END(&man->lists)) {
        M753_LINKNODE *head = fn_1_1A73C(sizeof(M753_LINKNODE));
        M753_TREEPAIR pair;
        M753_INSRESULT result;
        if (head) {
            fn_1_265EC(head);
        }
        pair.key = obj->eventId;
        pair.value = head;
        fn_1_25734(&result, &man->lists, &pair);
        it = result.node;
    }
    fn_1_266B0(&obj->node, it->value);
}

void fn_1_244B8(M753_LINKNODE *node)
{
    M753_LISTENER *obj = (M753_LISTENER *)node;
    ((void (*)(M753_LISTENER *))obj->vtbl[3])(obj);
}

/* Runs one event id: its pre hook, every object's update, its post hook. */
void fn_1_244EC(M753_GOBJMAN *man, M753_TREEPAIR *pair)
{
    s32 id = pair->key;
    M753_TREENODE *it;
    if (fn_1_24AA4(id)) {
        fn_1_251BC(&it, &man->pre, &id);
        if (it != M753_TREE_END(&man->pre)) {
            ((void (*)(void))fn_1_24F50(&man->pre, &id)->value)();
        }
        fn_1_26330(pair->value, fn_1_244B8);
        fn_1_251BC(&it, &man->post, &id);
        if (it != M753_TREE_END(&man->post)) {
            ((void (*)(void))fn_1_24F50(&man->post, &id)->value)();
        }
    }
}

/* Runs every event id in order. */
void fn_1_24658(void)
{
    M753_GOBJMAN *man = lbl_1_bss_20;
    M753_TREENODE *it = man->lists.leftmost;
    M753_TREENODE *end = M753_TREE_END(&man->lists);
    while (it != end) {
        fn_1_244EC(man, (M753_TREEPAIR *)&it->key);
        fn_1_1F390(&it);
    }
}

static inline void M753_HookSet(M753_TREE *map, s32 id, void (*func)(void))
{
    if (func == NULL) {
        fn_1_25078(map, &id);
    }
    else {
        M753_TREENODE *it;
        fn_1_251BC(&it, map, &id);
        if (it == M753_TREE_END(map)) {
            M753_TREEPAIR pair;
            M753_INSRESULT result;
            pair.key = id;
            pair.value = func;
            fn_1_25D34(&result, map, &pair);
        }
        else {
            fn_1_24F50(map, &id)->value = func;
        }
    }
}

void fn_1_24808(s32 id, void (*func)(void))
{
    M753_HookSet(&lbl_1_bss_20->pre, id, func);
}

void fn_1_24910(s32 id, void (*func)(void))
{
    M753_HookSet(&lbl_1_bss_20->post, id, func);
}

static inline M753_LINKNODE *M753_ListGet(s32 id)
{
    M753_GOBJMAN *man = lbl_1_bss_20;
    M753_TREENODE *it;
    fn_1_24E44(&it, &man->lists, &id);
    if (it == M753_TREE_END(&man->lists)) {
        return NULL;
    }
    return it->value;
}

M753_LINKNODE *fn_1_24A18(s32 id)
{
    return M753_ListGet(id);
}

/* Number of objects with the event id. */
s32 fn_1_24AA4(s32 id)
{
    M753_LINKNODE *head = M753_ListGet(id);
    M753_LINKNODE *node;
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
void fn_1_24B98(s32 id, M753_VECTOR *out)
{
    M753_LINKNODE *head;
    M753_LINKNODE *node;
    out->size = 0;
    head = M753_ListGet(id);
    if (head) {
        for (node = head->next; node != head; node = node->next) {
            fn_1_230C(out, (u32 *)out->data + out->size, 1, (u32 *)&node);
        }
    }
}

M753_TREE *fn_1_24CC8(M753_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_258C8(map, map->root);
        }
        if (del > 0) {
            fn_1_1A83C(map);
        }
    }
    return map;
}

M753_TREE *fn_1_24D44(M753_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_252C8(map, map->root);
        }
        if (del > 0) {
            fn_1_1A83C(map);
        }
    }
    return map;
}

M753_TREE *fn_1_24DC8(M753_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_252C8(map, map->root);
        }
        if (del > 0) {
            fn_1_1A83C(map);
        }
    }
    return map;
}

/* map<s32, ...>::find */
static inline void M753_MapFindS32(M753_TREENODE **result, M753_TREE *map, s32 *key)
{
    M753_TREENODE *node = map->root;
    M753_TREENODE *lower = M753_TREE_END(map);
    while (node) {
        if (!((s32)node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M753_TREE_END(map) || *key < (s32)lower->key) {
        *result = M753_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* map<s32, ...>::insert: the parent for a new key, or the node holding it. */
static inline M753_TREENODE *M753_MapInsertPosS32(M753_TREE *map, s32 key, M753_TREENODE **parentp, u8 *leftp, u8 *leftmostp)
{
    M753_TREENODE *found = NULL;
    M753_TREENODE *parent = M753_TREE_END(map);
    M753_TREENODE *node = map->root;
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

void fn_1_24E44(M753_TREENODE **result, M753_TREE *map, s32 *key)
{
    M753_MapFindS32(result, map, key);
}

/* operator[] */
M753_TREEPAIR *fn_1_24F50(M753_TREE *map, s32 *key)
{
    M753_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M753_TREENODE *found = M753_MapInsertPosS32(map, *key, &parent, &left, &leftmost);
    if (found == NULL) {
        M753_TREEPAIR pair;
        pair.key = *key;
        pair.value = NULL;
        return (M753_TREEPAIR *)&fn_1_26030(map, parent, left, leftmost, &pair)->key;
    }
    return (M753_TREEPAIR *)&found->key;
}

/* erase(key) */
u8 fn_1_25078(M753_TREE *map, s32 *key)
{
    M753_TREENODE *it;
    M753_MapFindS32(&it, map, key);
    if (it == M753_TREE_END(map)) {
        return 0;
    }
    fn_1_26198(map, &it);
    return 1;
}

void fn_1_251BC(M753_TREENODE **result, M753_TREE *map, s32 *key)
{
    M753_MapFindS32(result, map, key);
}

void fn_1_252C8(M753_TREE *map, M753_TREENODE *node)
{
    if (node->left) {
        fn_1_252C8(map, node->left);
    }
    if (node->right) {
        fn_1_252C8(map, node->right);
    }
    fn_1_1A83C(node);
}

void *fn_1_25728(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_25730(void *tree)
{
    return tree;
}

void fn_1_25734(M753_INSRESULT *result, M753_TREE *map, M753_TREEPAIR *pair)
{
    M753_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M753_TREENODE *found = M753_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_25EC8(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_25888(M753_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M753_TREE_END(map);
}

void fn_1_258C8(M753_TREE *map, M753_TREENODE *node)
{
    if (node->left) {
        fn_1_258C8(map, node->left);
    }
    if (node->right) {
        fn_1_258C8(map, node->right);
    }
    fn_1_1A83C(node);
}

void *fn_1_25D28(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_25D30(void *tree)
{
    return tree;
}

void fn_1_25D34(M753_INSRESULT *result, M753_TREE *map, M753_TREEPAIR *pair)
{
    M753_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M753_TREENODE *found = M753_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_26030(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_25E88(M753_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M753_TREE_END(map);
}

static inline M753_TREENODE *M753_MapNodeNew(M753_TREE *map, M753_TREENODE *parent, u8 left, u8 leftmost, M753_TREEPAIR *pair)
{
    M753_TREENODE *node;
    if (map->size > (u32)-2) {
        fprintf(M753_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1A73C(sizeof(M753_TREENODE));
    if (node == NULL) {
        fprintf(M753_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M753_TreeLink(&map->size, &map->root, &map->leftmost, parent, left, leftmost, node);
    return node;
}

M753_TREENODE *fn_1_25EC8(M753_TREE *map, M753_TREENODE *parent, u8 left, u8 leftmost, M753_TREEPAIR *pair)
{
    return M753_MapNodeNew(map, parent, left, leftmost, pair);
}

M753_TREENODE *fn_1_26030(M753_TREE *map, M753_TREENODE *parent, u8 left, u8 leftmost, M753_TREEPAIR *pair)
{
    return M753_MapNodeNew(map, parent, left, leftmost, pair);
}

/* erase(iterator) */
void fn_1_26198(M753_TREE *map, M753_TREENODE **it)
{
    M753_TREENODE *node = *it;
    if (*it == map->leftmost) {
        *it = M753_TreeNext(*it);
        map->leftmost = *it;
    }
    fn_1_210D8(node, map->root);
    fn_1_1A83C(node);
    map->size--;
}

void *fn_1_262D4(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_20 = NULL;
        if (del > 0) {
            fn_1_1A83C(obj);
        }
    }
    return obj;
}

/* Calls func on every node; each node is moved back to the list first, so func may unlink it. */
void fn_1_26330(M753_LINKNODE *list, void (*func)(M753_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M753_LINKNODE tmp;
        fn_1_265EC(&tmp);
        fn_1_266E0(list, &tmp);
        while (!(tmp.next == &tmp && tmp.next == tmp.prev)) {
            M753_LINKNODE *node = tmp.next;
            fn_1_2665C(node);
            fn_1_266B0(node, list);
            func(node);
        }
        fn_1_265F8(&tmp, 0);
    }
}

M753_LINKNODE *fn_1_26420(M753_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_265F8(node, 0);
        if (del > 0) {
            fn_1_1A83C(node);
        }
    }
    return node;
}

void fn_1_26478(void *alloc) { }
void fn_1_2647C(void *alloc) { }
void fn_1_26480(void *alloc) { }
void fn_1_26484(void *alloc) { }

void fn_1_26488(void *alloc, void *ptr)
{
    fn_1_1A83C(ptr);
}

void fn_1_264B0(void *alloc) { }

void fn_1_264B4(void *alloc, void *ptr)
{
    fn_1_1A83C(ptr);
}

void fn_1_264DC(void *alloc) { }

M753_HOOKOBJ *fn_1_26534(M753_HOOKOBJ *obj, s16 del);
void *lbl_1_data_D08[4] = { NULL, NULL, fn_1_26534, NULL };

/* from m777DLL/lib:fn_1_1AAE0 */
M753_HOOKOBJ *fn_1_264E0(M753_HOOKOBJ *obj)
{
    fn_1_27D00(&obj->model, fn_1_265A8);
    obj->vtbl = lbl_1_data_D08;
    fn_1_28608(&obj->model, obj);
    return obj;
}

/* from m777DLL/lib:fn_1_1AB34 */
M753_HOOKOBJ *fn_1_26534(M753_HOOKOBJ *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_D08;
        if (obj && obj) {
            fn_1_28080(&obj->model, -1);
        }
        if (del > 0) {
            fn_1_1A83C(obj);
        }
    }
    return obj;
}

/* from m777DLL/lib:fn_1_1ABA8 */
void fn_1_265A8(HU3D_MODEL *model, Mtx *mtx)
{
    M753_HOOKOBJ *obj = model->hookData;
    ((void (*)(M753_HOOKOBJ *, Mtx *))obj->vtbl[3])(obj, mtx);
}

void fn_1_265EC(M753_LINKNODE *node)
{
    node->next = node;
    node->prev = node;
}

M753_LINKNODE *fn_1_265F8(M753_LINKNODE *node, s16 del)
{
    if (node) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        if (del > 0) {
            fn_1_1A83C(node);
        }
    }
    return node;
}

void fn_1_2665C(M753_LINKNODE *node)
{
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = node;
    node->prev = node;
}

/* Links node right after head. */
void fn_1_26680(M753_LINKNODE *node, M753_LINKNODE *head)
{
    node->prev = head;
    node->next = head->next;
    head->next->prev = node;
    head->next = node;
}

/* Links node right before head (the end of the list). */
void fn_1_266B0(M753_LINKNODE *node, M753_LINKNODE *head)
{
    node->next = head;
    node->prev = head->prev;
    head->prev->next = node;
    head->prev = node;
}

/* Moves every node of src to the end of dst. */
void fn_1_266E0(M753_LINKNODE *src, M753_LINKNODE *dst)
{
    if (!(src->next == src && src->next == src->prev)) {
        M753_LINKNODE *first = src->next;
        M753_LINKNODE *last = src->prev;
        src->next = src;
        src->prev = src;
        first->prev = dst->prev;
        last->next = dst;
        dst->prev->next = first;
        dst->prev = last;
    }
}

/* list::sort(comp) */
void fn_1_26768(M753_LINKNODE *list, u8 (*comp)(M753_LINKNODE *, M753_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M753_LINKNODE *node;
        M753_LINKNODE *prev;
        list->prev->next = NULL;
        node = fn_1_26820(comp, list->next);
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
M753_LINKNODE *fn_1_26820(u8 (*comp)(M753_LINKNODE *, M753_LINKNODE *), M753_LINKNODE *list)
{
    M753_LINKNODE *second;
    if (list == NULL) {
        return NULL;
    }
    if (list->next == NULL) {
        return list;
    }
    second = fn_1_26EC8(&list);
    list = fn_1_26820(comp, list);
    second = fn_1_26820(comp, second);
    return fn_1_26F1C(comp, list, second);
}

/* Splits the chain in half and returns the second half. */
M753_LINKNODE *fn_1_26EC8(M753_LINKNODE **list)
{
    M753_LINKNODE *fast = *list;
    M753_LINKNODE *second;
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

M753_LINKNODE *fn_1_26F1C(u8 (*comp)(M753_LINKNODE *, M753_LINKNODE *), M753_LINKNODE *a, M753_LINKNODE *b)
{
    M753_LINKNODE head;
    M753_LINKNODE *tail = &head;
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

extern M753_MGCORE *lbl_1_bss_30; /* game.c */
u8 lbl_1_bss_16C;
u8 lbl_1_bss_16D;
s32 lbl_1_bss_164;

void *lbl_1_data_D18[6] = { NULL, NULL, fn_1_2704C, NULL, fn_1_27B00, NULL };

#define M753_GW_MGNO (*(u16 *)((u8 *)&GwSystem + 0x40))

M753_MGCORE *fn_1_26FC8(M753_MGCORE *core)
{
    s32 i;
    lbl_1_bss_30 = core;
    core->vtbl = lbl_1_data_D18;
    core->timer = 0;
    core->retVal = 1;
    fn_1_2C430();
    for (i = 0; i < 8; i++) {
        core->players[i] = -1;
    }
    return core;
}

/* On a minigame that is not a 1-player one, the players listed as winners get unk32 = 10. */
M753_MGCORE *fn_1_2704C(M753_MGCORE *core, s16 del)
{
    if (core) {
        core->vtbl = lbl_1_data_D18;
        if (MgDataTbl[M753_GW_MGNO].type != 3) {
            M753_MGCORE *cur = lbl_1_bss_30;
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
            fn_1_1A83C(core);
        }
    }
    return core;
}

void fn_1_27154(M753_MGCORE *core, s32 objMax, s32 prio)
{
    OMOBJMAN *objman = omInitObjMan(objMax, prio);
    omGameSysInit(objman);
    ((void (*)(M753_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_27254);
}

void fn_1_271D8(M753_MGCORE *core)
{
    OMOBJMAN *objman = MgActorObjectSetup();
    ((void (*)(M753_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_27254);
}

/* Leave the music playing on exit. */
void fn_1_27240(void)
{
    lbl_1_bss_16D = 1;
}

void fn_1_27254(OMOBJ *obj)
{
    if (omSysExitReq && !WipeCheckEnd()) {
        fn_1_27910();
        if (!lbl_1_bss_16D) {
            HuAudFadeOut(1000);
        }
        obj->objFunc = fn_1_27364;
    }
    else {
        fn_1_272F8(lbl_1_bss_30);
    }
}

static inline u8 M753_CoreUpdate(M753_MGCORE *core)
{
    u8 done;
    ((void (*)(M753_MGCORE *))core->vtbl[4])(core);
    done = FALSE;
    if (core->timer > 0 && --core->timer == 0) {
        done = TRUE;
    }
    return done;
}

u8 fn_1_272F8(M753_MGCORE *core)
{
    return M753_CoreUpdate(core);
}

void fn_1_27364(OMOBJ *obj)
{
    M753_MGCORE *core = lbl_1_bss_30;
    if (WipeCheckEnd()) {
        M753_CoreUpdate(core);
    }
    else {
        s32 ret;
        ((void (*)(M753_MGCORE *))core->vtbl[5])(core);
        if (core) {
            ((void *(*)(M753_MGCORE *, s16))core->vtbl[2])(core, 1);
        }
        CharModelKill(-1);
        if (!lbl_1_bss_16C) {
            ret = 1;
        }
        else {
            ret = core->retVal;
        }
        omOvlReturnEx(ret, 1);
    }
}

/* Adds a winner. */
void fn_1_27460(s32 player)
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

BOOL fn_1_274D4(s32 player)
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

void fn_1_27548(void)
{
    M753_MGCORE *core = lbl_1_bss_30;
    core->gmesId = GMesCreate(2, 0);
}

void fn_1_275A8(void)
{
    M753_MGCORE *core = lbl_1_bss_30;
    core->gmesId = GMesCreate(2, 1);
}

u8 fn_1_27608(void)
{
    M753_MGCORE *core = lbl_1_bss_30;
    u8 done = FALSE;
    if (!GMesStatGet(-1) && core->timer == 0) {
        done = TRUE;
    }
    return done;
}

/* Shows the winners, sorted by team then by player. */
void fn_1_27684(void)
{
    M753_MGCORE *core = lbl_1_bss_30;
    s32 *players;
    s32 num;
    s32 i;
    s32 j;
    s32 charNo[8];
    core->timer = lbl_1_bss_164;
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

void fn_1_27864(s32 mes)
{
    if (!_CheckFlag(0x10010)) {
        M753_MGCORE *core = lbl_1_bss_30;
        core->gmesId = GMesCreate(14, mes);
        HuAudJinglePlay(0x67);
    }
}

void fn_1_278E4(void)
{
    WipeCreate(1, 5, 60);
}

void fn_1_27910(void)
{
    WipeCreate(2, 0, 60);
}

void fn_1_2793C(void)
{
    lbl_1_bss_16C = 1;
    omSysExitReq = 1;
}

void fn_1_27960(void) { }

/* Fades out to black and waits on the thread. */
void fn_1_27964(M753_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0, 60);
    while (WipeCheckEnd()) {
        fn_1_2C604(thread, 0);
    }
}

void fn_1_279C4(M753_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(1, 5, 60);
    while (WipeCheckEnd()) {
        fn_1_2C604(thread, 0);
    }
}

void *fn_1_27A24(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_30 = NULL;
        if (del > 0) {
            fn_1_1A83C(obj);
        }
    }
    return obj;
}

s32 lbl_1_bss_160;
s32 lbl_1_bss_168;

void fn_1_27A80(void)
{
    lbl_1_bss_160 = fn_1_9C4(2);
    lbl_1_bss_164 = fn_1_810(3.5);
    lbl_1_bss_168 = fn_1_810(3.5);
}

void fn_1_27B00(M753_MGCORE *core) { }

u8 lbl_1_bss_170;
u8 lbl_1_bss_171;

/* Applies the global model attributes (no shadow, no fog) to a new model. */
static inline void M753_ModelAttrInit(M753_MODEL *model)
{
    if (lbl_1_bss_170) {
        fn_1_280C8(model, 0x4000);
    }
    if (lbl_1_bss_171) {
        fn_1_280C8(model, 0x40000040);
        fn_1_280C8(model, 0x40000001);
    }
}

void fn_1_27B04(M753_MODEL *model)
{
    M753_ModelAttrInit(model);
}

M753_MODEL *fn_1_27B80(M753_MODEL *model, void *data)
{
    model->id = Hu3DModelCreate(data);
    M753_ModelAttrInit(model);
    return model;
}

M753_MODEL *fn_1_27C1C(M753_MODEL *model, u32 dataNum)
{
    model->id = -1;
    fn_1_27C60(model, dataNum);
    return model;
}

void fn_1_27C60(M753_MODEL *model, u32 dataNum)
{
    fn_1_28080(model, Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, 2)));
    M753_ModelAttrInit(model);
}

M753_MODEL *fn_1_27D00(M753_MODEL *model, HU3D_MODEL_HOOK func)
{
    model->id = Hu3DHookFuncCreate(func);
    M753_ModelAttrInit(model);
    return model;
}

/* Character model flag by model type. */
s32 fn_1_27D9C(s32 type)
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

M753_MODEL *fn_1_27E08(M753_MODEL *model, s32 charNo, s32 type)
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
    M753_ModelAttrInit(model);
    return model;
}

M753_MODEL *fn_1_27F1C(M753_MODEL *model, M753_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M753_ModelAttrInit(model);
    return model;
}

M753_MODEL *fn_1_27FCC(M753_MODEL *model, M753_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M753_ModelAttrInit(model);
    return model;
}

void fn_1_28080(M753_MODEL *model, s16 id)
{
    if (model->id >= 0) {
        Hu3DModelKill(model->id);
    }
    model->id = id;
}

void fn_1_280C8(M753_MODEL *model, u32 attr)
{
    Hu3DModelAttrSet(model->id, attr);
}

void fn_1_28100(M753_MODEL *model, u32 attr)
{
    Hu3DModelAttrReset(model->id, attr);
}

u32 fn_1_28138(M753_MODEL *model)
{
    return Hu3DModelAttrGet(model->id);
}

void fn_1_2816C(M753_MODEL *model, M753_XFORMOBJ *obj)
{
    s16 id = model->id;
    Hu3DModelPosSet(id, obj->pos.x, obj->pos.y, obj->pos.z);
    Hu3DModelRotSet(id, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(id, obj->scale.x, obj->scale.y, obj->scale.z);
}

void fn_1_281E8(M753_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosSet(model->id, pos->x, pos->y, pos->z);
}

void fn_1_28230(M753_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosGet(model->id, pos);
}

void fn_1_28278(M753_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotSet(model->id, rot->x, rot->y, rot->z);
}

void fn_1_282C0(M753_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotGet(model->id, rot);
}

void fn_1_28308(M753_MODEL *model, float rotY)
{
    Hu3DModelRotSet(model->id, 0.0f, rotY, 0.0f);
}

float fn_1_28358(M753_MODEL *model)
{
    HuVecF rot;
    Hu3DModelRotGet(model->id, &rot);
    return rot.y;
}

void fn_1_28394(M753_MODEL *model, HuVecF *scale)
{
    Hu3DModelScaleSet(model->id, scale->x, scale->y, scale->z);
}

void fn_1_283DC(M753_MODEL *model, float scale)
{
    Hu3DModelScaleSet(model->id, scale, scale, scale);
}

void fn_1_28424(M753_MODEL *model, float tpLvl)
{
    Hu3DModelTPLvlSet(model->id, tpLvl);
}

void fn_1_2845C(M753_MODEL *model, s16 layer)
{
    Hu3DModelLayerSet(model->id, layer);
}

void fn_1_28494(M753_MODEL *model, u16 camBit)
{
    Hu3DModelCameraSet(model->id, camBit);
}

u8 fn_1_284CC(M753_MODEL *model, u16 camBit)
{
    return Hu3DModelCameraInfoSet(model->id, camBit) != 0;
}

s16 fn_1_28518(M753_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color)
{
    s16 lightId = Hu3DModelLightIdGet(model->id, objName);
    return Hu3DGLightParamGet(lightId, pos, dir, color);
}

void fn_1_28580(M753_MODEL *model, u8 dynamic)
{
    Hu3DModelLightInfoSet(model->id, !dynamic);
}

void fn_1_285C4(M753_MODEL *model, HuVecF *amb)
{
    HU3D_MODEL *data = &Hu3DData[model->id];
    data->ambR = amb->x;
    data->ambG = amb->y;
    data->ambB = amb->z;
}

void fn_1_28608(M753_MODEL *model, void *hookData)
{
    Hu3DData[model->id].hookData = hookData;
}

MtxPtr fn_1_28628(M753_MODEL *model)
{
    return Hu3DData[model->id].mtx;
}

void fn_1_28648(M753_MODEL *model, Mtx mtx)
{
    MtxPtr src = Hu3DData[model->id].mtx;
    PSMTXCopy(mtx, src);
}

void fn_1_286B0(M753_MODEL *model, char *objName, Mtx mtx)
{
    Hu3DModelObjMtxGet(model->id, objName, mtx);
}

HSF_OBJECT *fn_1_286F4(M753_MODEL *model, char *objName)
{
    return Hu3DModelObjPtrGet(model->id, objName);
}

static inline void M753_ModelObjNames(M753_MODEL *model, M753_VECTOR *out)
{
    out->size = 0;
    if (model->id >= 0) {
        HSF_DATA *hsf = Hu3DData[model->id].hsf;
        HSF_OBJECT *obj = hsf->object;
        s32 i;
        for (i = 0; i < hsf->objectNum; i++, obj++) {
            fn_1_230C(out, (u32 *)out->data + out->size, 1, (u32 *)obj);
        }
    }
}

/* Lists the names of the model's objects. */
void fn_1_28740(M753_MODEL *model, M753_VECTOR *out)
{
    M753_ModelObjNames(model, out);
}

/* Lists the names of the model's objects but one. */
void fn_1_287EC(M753_MODEL *model, M753_VECTOR *out, char *exclude)
{
    M753_VECTOR names;
    names.cap = 0;
    names.size = 0;
    names.data = NULL;
    fn_1_1CFE4(&names, 1, &exclude);
    fn_1_289A4(model, out, &names);
    if (names.data) {
        fn_1_1A83C(names.data);
    }
}

M753_VECTOR *fn_1_28884(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1A83C(vec->data);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

M753_VECTOR *fn_1_28918(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1A83C(vec->data);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

/* Lists the names of the model's objects that are not in exclude. */
void fn_1_289A4(M753_MODEL *model, M753_VECTOR *out, M753_VECTOR *exclude)
{
    u32 i;
    M753_ModelObjNames(model, out);
    if (out->size && exclude->size) {
        for (i = 0; i < exclude->size; i++) {
            char **it;
            for (it = out->data; it != (char **)out->data + out->size; it++) {
                if (strcmp(((char **)exclude->data)[i], *it) == 0) {
                    it = fn_1_2972C(out, it) - 1;
                }
            }
        }
    }
}

void fn_1_28B20(M753_MODEL *model)
{
    Hu3DModelShadowSet(model->id);
}

#define M753_OBJ_SCALE(obj) ((HuVecF *)((u8 *)(obj) + 0x34))

void fn_1_28B50(M753_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData |= 0x400;
}

void fn_1_28BB4(M753_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x400;
}

void fn_1_28C18(M753_MODEL *model)
{
    Hu3DModelShadowReset(model->id);
}

void fn_1_28C48(M753_MODEL *model)
{
    Hu3DModelShadowMapSet(model->id);
}

void fn_1_28C78(M753_MODEL *model, char *objName)
{
    Hu3DModelShadowMapObjSet(model->id, objName);
}

void fn_1_28CB0(M753_MODEL *model)
{
    Hu3DModelShadowMapReset(model->id);
}

void fn_1_28CE0(M753_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x8;
}

void fn_1_28D44(M753_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags |= 0x400;
}

void fn_1_28DA4(M753_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags &= ~0x400;
}

/* Hides an object (flag 0x400 and scale 0). */
void fn_1_28E04(M753_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags |= 0x400;
    scale = M753_OBJ_SCALE(obj);
    scale->x = 0.0f;
    scale->y = 0.0f;
    scale->z = 0.0f;
}

void fn_1_28E98(M753_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags &= ~0x400;
    scale = M753_OBJ_SCALE(obj);
    scale->x = 1.0f;
    scale->y = 1.0f;
    scale->z = 1.0f;
}

void fn_1_28F2C(M753_MODEL *model, char *objName, HuVecF *pos)
{
    Hu3DModelObjPosGet(model->id, objName, pos);
}

void fn_1_28F7C(M753_MODEL *model, float time)
{
    Hu3DMotionTimeSet(model->id, time);
}

void fn_1_28FB4(M753_MODEL *model, float time)
{
    Hu3DMotionOverlayTimeSet(model->id, time);
}

void fn_1_28FEC(M753_MODEL *model, float time)
{
    Hu3DMotionShapeTimeSet(model->id, time);
}

void fn_1_29024(M753_MODEL *model, float start, float end)
{
    if (Hu3DMotionShiftIDGet(model->id) < 0) {
        Hu3DMotionStartEndSet(model->id, start, end);
    }
    else {
        Hu3DMotionShiftStartEndSet(model->id, start, end);
    }
}

float fn_1_2909C(M753_MODEL *model)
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

float fn_1_29120(M753_MODEL *model)
{
    return Hu3DMotionOverlayTimeGet(model->id);
}

float fn_1_29154(M753_MODEL *model)
{
    return Hu3DMotionShapeTimeGet(model->id);
}

float fn_1_29188(M753_MODEL *model)
{
    return Hu3DMotionMaxTimeGet(model->id);
}

float fn_1_291BC(M753_MODEL *model)
{
    return Hu3DMotionOverlayMaxTimeGet(model->id);
}

float fn_1_291F0(M753_MODEL *model)
{
    return Hu3DMotionShapeMaxTimeGet(model->id);
}

/* Motion speed, in frames per frame or (perSecond) frames per second. */
void fn_1_29224(M753_MODEL *model, float speed, u8 perSecond)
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

void fn_1_2932C(M753_MODEL *model, float speed, u8 perSecond)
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

BOOL fn_1_293CC(M753_MODEL *model)
{
    BOOL end = FALSE;
    if (Hu3DMotionShiftIDGet(model->id) < 0 && Hu3DMotionEndCheck(model->id)) {
        end = TRUE;
    }
    return end;
}

/* Shape motion end check (a looping shape motion never ends). */
u8 fn_1_29434(M753_MODEL *model)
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

u8 fn_1_2955C(M753_MODEL *model)
{
    return Hu3DMotionOverlayEndCheck(model->id) != 0;
}

void fn_1_295A0(M753_MODEL *model)
{
    Hu3DMotionCalc(model->id);
}

void fn_1_295D0(M753_MODEL *model)
{
    Hu3DMotionOverlayReset(model->id);
}

void fn_1_29600(M753_MODEL *model, char *objName, u32 attr)
{
    Hu3DMotionNoMotSet(model->id, objName, attr);
}

void fn_1_29640(M753_MODEL *model, char *objName, s16 hookId)
{
    Hu3DModelHookSet(model->id, objName, hookId);
}

void fn_1_29680(M753_MODEL *model)
{
    Hu3DModelHookReset(model->id);
}

/* Moves model id to an object's position on this model. */
void fn_1_296B0(M753_MODEL *model, char *objName, s16 id)
{
    HuVecF pos;
    Hu3DModelObjPosGet(model->id, objName, &pos);
    Hu3DModelPosSet(id, pos.x, pos.y, pos.z);
}

void fn_1_29704(void)
{
    lbl_1_bss_170 = 1;
}

void fn_1_29718(void)
{
    lbl_1_bss_171 = 1;
}

/* vector<char *>::erase(pos) (a game function in m732) */
char **fn_1_2972C(M753_VECTOR *vec, char **pos)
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
M753_MOTMODEL *fn_1_297BC(M753_MOTMODEL *mm, u32 dataNum)
{
    fn_1_27C1C(&mm->model, dataNum);
    mm->mots.cap = 0;
    mm->mots.size = 0;
    mm->mots.data = NULL;
    return mm;
}

/* from m777DLL lib fn_1_1E7C4 */
M753_VECTOR *fn_1_29828(M753_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        if (vec != NULL) {
            fn_1_2A6D0(vec, 0);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

/* from m777DLL lib fn_1_1E824 */
M753_VECTOR *fn_1_29888(M753_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        fn_1_2A6D0(vec, 0);
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

/* from m777DLL lib fn_1_1E87C */
M753_MOTMODEL *fn_1_298E0(M753_MOTMODEL *mm, M753_MODEL *src)
{
    fn_1_27FCC(&mm->model, src);
    mm->mots.cap = 0;
    mm->mots.size = 0;
    mm->mots.data = NULL;
    return mm;
}

/* from m777DLL lib fn_1_1E8E8 */
M753_MOTMODEL *fn_1_2994C(M753_MOTMODEL *mm, s16 del)
{
    if (mm != NULL) {
        if (&mm->mots != NULL) {
            fn_1_2A6D0(&mm->mots, 0);
        }
        if (mm != NULL) {
            fn_1_28080(&mm->model, -1);
        }
        if (del > 0) {
            fn_1_1A83C(mm);
        }
    }
    return mm;
}

/* from m777DLL lib fn_1_1E974 */
void fn_1_299D8(M753_MOTMODEL *mm, u32 dataNum)
{
    void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
    s16 motId = Hu3DJointMotion(mm->model.id, data);
    M753_MOTENT ent;
    ent.dataNum = dataNum;
    ent.motId = motId;
    fn_1_2A098(&mm->mots, (M753_MOTENT *)mm->mots.data + mm->mots.size, 1, &ent);
}

/* from m777DLL lib fn_1_1EA10 */
void fn_1_29A74(M753_MOTMODEL *mm, u32 *list, s32 num)
{
    u32 *end = list + num;
    u32 *p;
    for (p = list; p != end; p++) {
        u32 dataNum = *p;
        void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
        s16 motId = Hu3DJointMotion(mm->model.id, data);
        M753_MOTENT ent;
        ent.dataNum = dataNum;
        ent.motId = motId;
        fn_1_2A098(&mm->mots, (M753_MOTENT *)mm->mots.data + mm->mots.size, 1, &ent);
    }
}

/* from m777DLL lib fn_1_1EAD4 */
void fn_1_29B38(M753_MOTMODEL *mm, u32 dataNum, u32 attr)
{
    s16 cur = Hu3DMotionEndCheck(mm->model.id) ? -1 : Hu3DMotionIDGet(mm->model.id);
    s16 motId = fn_1_29F1C(mm, dataNum);
    if (motId != cur) {
        u32 set;
        u32 reset;
        Hu3DMotionSet(mm->model.id, motId);
        Hu3DMotionSpeedSet(mm->model.id, 1.0f);
        set = attr & (HU3D_MOTATTR | 7);
        reset = (~attr & (HU3D_MOTATTR | 7)) | HU3D_MOTATTR;
        fn_1_28100(&mm->model, reset);
        fn_1_280C8(&mm->model, set);
    }
}

/* from m777DLL lib fn_1_1EBC8 */
void fn_1_29C2C(M753_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr)
{
    s16 cur = Hu3DMotionEndCheck(mm->model.id) ? -1 : Hu3DMotionIDGet(mm->model.id);
    s16 shift = Hu3DMotionShiftIDGet(mm->model.id);
    s16 target = shift > 0 ? shift : cur;
    s16 motId = fn_1_29F1C(mm, dataNum);
    if (motId != target) {
        fn_1_280C8(&mm->model, HU3D_MOTATTR | 2);
        Hu3DMotionShiftSet(mm->model.id, motId, end, start, attr);
        Hu3DMotionShiftSpeedSet(mm->model.id, 1.0f);
    }
}

/* from m777DLL lib fn_1_1ECDC */
void fn_1_29D40(M753_MOTMODEL *mm, u32 dataNum)
{
    Hu3DMotionOverlaySet(mm->model.id, fn_1_29F1C(mm, dataNum));
    Hu3DMotionOverlaySpeedSet(mm->model.id, 1.0f);
}

/* from m777DLL lib fn_1_1ED54 */
void fn_1_29DB8(M753_MOTMODEL *mm, u32 dataNum, u32 attr)
{
    Hu3DMotionShapeSet(mm->model.id, fn_1_29F1C(mm, dataNum));
    Hu3DMotionShapeSpeedSet(mm->model.id, 1.0f);
    fn_1_28100(&mm->model, HU3D_MOTATTR | 0x1C0);
    fn_1_280C8(&mm->model, attr & (HU3D_MOTATTR | 0x1C0));
    if ((attr & ~HU3D_MOTATTR) & (HU3D_MOTATTR | 0x100)) {
        fn_1_28FEC(&mm->model, fn_1_291F0(&mm->model));
    }
}

/* from m777DLL lib fn_1_1EE24 */
void fn_1_29E88(M753_MOTMODEL *mm, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_29F1C(mm, dataNum), attr);
}

/* from m777DLL lib fn_1_1EE60 */
u8 fn_1_29EC4(M753_MOTMODEL *mm)
{
    return Hu3DMotionShiftIDGet(mm->model.id) < 0;
}

/* from m777DLL lib fn_1_1EEA4 */
u8 fn_1_29F08(M753_MOTENT *ent, u32 dataNum)
{
    return ent->dataNum == dataNum;
}

/* from m777DLL lib fn_1_1EEB8 */
s16 fn_1_29F1C(M753_MOTMODEL *mm, u32 dataNum)
{
    M753_MOTENT *ent = mm->mots.data;
    M753_MOTENT *end = (M753_MOTENT *)mm->mots.data + mm->mots.size;
    u8 (*pred)(M753_MOTENT *, u32) = fn_1_29F08;

    while (ent != end && !pred(ent, dataNum)) {
        ent++;
    }
    if (ent == end) {
        void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
        M753_MOTENT newEnt;
        newEnt.dataNum = dataNum;
        newEnt.motId = Hu3DJointMotion(mm->model.id, data);
        fn_1_2A098(&mm->mots, (M753_MOTENT *)mm->mots.data + mm->mots.size, 1, &newEnt);
        return ((M753_MOTENT *)mm->mots.data)[mm->mots.size - 1].motId;
    }
    return ent->motId;
}

/* from m777DLL lib fn_1_1F034 */
void fn_1_2A098(M753_VECTOR *vec, M753_MOTENT *pos, u32 num, M753_MOTENT *value)
{
    M753_VectorInsert(vec, pos, num, value, sizeof(M753_MOTENT), 0x1FFFFFFF);
}

/* from m756DLL lib fn_1_19F48 */
void *fn_1_2A6D0(M753_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_2A75C(vec);
        if (vec->data) {
            fn_1_1A83C(vec->data);
        }
        if (del > 0) {
            fn_1_1A83C(vec);
        }
    }
    return vec;
}

/* from m756DLL lib fn_1_19FD4 */
void fn_1_2A75C(M753_VECTOR *vec)
{
    vec->size = 0;
}


/* ---- mt19937.cpp ---- */

static const u32 lbl_1_rodata_F10[2] = { 0, 0x9908B0DF };

void fn_1_2A7B8(M753_MT *mt, u32 seed)
{
    mt->mt[0] = seed;
    for (mt->index = 1; mt->index < 624; mt->index++) {
        mt->mt[mt->index] = 1812433253 * (mt->mt[mt->index - 1] ^ (mt->mt[mt->index - 1] >> 30)) + mt->index;
    }
}

void fn_1_2A82C(M753_MT *mt, u32 *key, u32 keyLen)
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

static inline u32 M753_MTNext(M753_MT *mt)
{
    u32 y;
    if (mt->index >= 624) {
        u32 kk;
        for (kk = 0; kk < 624 - 397; kk++) {
            y = (mt->mt[kk] & 0x80000000) | (mt->mt[kk + 1] & 0x7FFFFFFF);
            mt->mt[kk] = mt->mt[kk + 397] ^ (y >> 1) ^ lbl_1_rodata_F10[y & 1];
        }
        for (; kk < 623; kk++) {
            y = (mt->mt[kk] & 0x80000000) | (mt->mt[kk + 1] & 0x7FFFFFFF);
            mt->mt[kk] = mt->mt[kk + (397 - 624)] ^ (y >> 1) ^ lbl_1_rodata_F10[y & 1];
        }
        y = (mt->mt[623] & 0x80000000) | (mt->mt[0] & 0x7FFFFFFF);
        mt->mt[623] = mt->mt[396] ^ (y >> 1) ^ lbl_1_rodata_F10[y & 1];
        mt->index = 0;
    }
    y = mt->mt[mt->index++];
    y ^= (y >> 11);
    y ^= (y << 7) & 0x9D2C5680;
    y ^= (y << 15) & 0xEFC60000;
    y ^= (y >> 18);
    return y;
}

u32 fn_1_2A9F0(M753_MT *mt)
{
    return M753_MTNext(mt);
}

s32 fn_1_2AB7C(M753_MT *mt)
{
    return M753_MTNext(mt) >> 1;
}

/* [0, 1] */
float fn_1_2AD14(M753_MT *mt)
{
    return 2.3283064e-10f * (float)M753_MTNext(mt);
}

/* [0, 1) */
float fn_1_2AED8(M753_MT *mt)
{
    return 2.3283064e-10f * (float)M753_MTNext(mt);
}

/* (0, 1) */
float fn_1_2B09C(M753_MT *mt)
{
    return 2.3283064e-10f * (0.5f + (float)M753_MTNext(mt));
}

/* [0, 1) with 53-bit resolution */
double fn_1_2B270(M753_MT *mt)
{
    u32 a = M753_MTNext(mt) >> 5;
    u32 b = M753_MTNext(mt) >> 6;
    return 1.1102230246251565e-16 * (67108864.0 * a + b);
}

/* [0, 1) with 23-bit resolution */
float fn_1_2B5E8(M753_MT *mt)
{
    return 1.1920929e-07f * (float)(M753_MTNext(mt) >> 9);
}

/* ---- the player object (random.cpp holds the rest) ---- */

/* Pad number, or -1 for a computer player. */
static inline s32 M753_PlayerPad(M753_PLAYER *player)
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

M753_MT lbl_1_bss_178;

void fn_1_2B7B8(u32 seed)
{
    fn_1_2A7B8(&lbl_1_bss_178, seed);
}

s32 fn_1_2B7E8(void)
{
    return fn_1_2AB7C(&lbl_1_bss_178);
}

/* [0, max) */
s32 fn_1_2B810(s32 max)
{
    s32 value;
    if (max == 0) {
        value = 0;
    }
    else {
        value = fn_1_2AB7C(&lbl_1_bss_178) % max;
    }
    return value;
}

float fn_1_2B86C(void)
{
    return fn_1_2B5E8(&lbl_1_bss_178);
}

float fn_1_2B894(float max)
{
    return max * fn_1_2B270(&lbl_1_bss_178);
}

float fn_1_2B8CC(float min, float max)
{
    return min + (max - min) * fn_1_2AD14(&lbl_1_bss_178);
}

void fn_1_2B91C(void)
{
    fn_1_2A7B8(&lbl_1_bss_178, 5489);
}

__declspec(section ".ctors") static void (*const lbl_1_lib_ctors[])(void) = { fn_1_27A80, fn_1_2B91C };
