#include "REL/m735DLL.h"
#include "REL/m735DLL_vec.h"

/* ---- 3D sound (no RCS Id: the end of the game's own files) ---- */

M735_PANINFO lbl_1_data_FD8[16] = { { 48, 80, 1.2f } };
M735_VOLINFO lbl_1_data_1098 = { 32, 110, 20000.0f, 100.0f };

static inline HU3D_CAMERA *M735_CameraGet(u16 mask)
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

static inline M735_PANINFO *M735_PanInfoGet(u16 mask)
{
    s32 i;
    M735_PANINFO *info = lbl_1_data_FD8;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            return info;
        }
    }
    return lbl_1_data_FD8;
}

static inline s32 M735_VolumeCalc(float dist)
{
    M735_VOLINFO *vol = &lbl_1_data_1098;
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

static inline void M735_PanSet(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    s32 i;
    M735_PANINFO *info = lbl_1_data_FD8;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            info->panMin = panMin;
            info->panMax = panMax;
            info->aspect = aspect;
        }
    }
}

static inline float M735_Project(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M735_PANINFO *info)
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

static inline s16 M735_PanCalc(HuVecF *screen, M735_PANINFO *info)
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

static inline float M735_CameraDist(u16 mask, HuVecF *pos)
{
    HU3D_CAMERA *cam = M735_CameraGet(mask);
    HuVecF dir;
    PSVECSubtract(&cam->pos, pos, &dir);
    return PSVECMag(&dir);
}

/* Pan of a 3D position as seen from the first camera in mask. */
static inline s16 M735_PanGet(u16 mask, HuVecF *pos)
{
    M735_PANINFO *info = M735_PanInfoGet(mask);
    HU3D_CAMERA *cam = M735_CameraGet(mask);
    HuVecF screen;
    M735_Project(pos, &screen, cam, info);
    return M735_PanCalc(&screen, info);
}

HU3D_CAMERA *fn_1_12E54(u16 mask)
{
    return M735_CameraGet(mask);
}

M735_PANINFO *fn_1_12EB8(u16 mask)
{
    return M735_PanInfoGet(mask);
}

float fn_1_12F1C(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M735_PANINFO *info)
{
    return M735_Project(pos, out, cam, info);
}

s32 fn_1_13070(float dist)
{
    return M735_VolumeCalc(dist);
}

s16 fn_1_13164(HuVecF *screen, M735_PANINFO *info)
{
    return M735_PanCalc(screen, info);
}

s32 fn_1_13254(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_1327C(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_132A4(s32 volMin, s32 volMax, float distNear, float distFar)
{
    M735_VOLINFO *vol = &lbl_1_data_1098;
    vol->volMin = volMin;
    vol->volMax = volMax;
    vol->distNear = distNear;
    vol->distFar = distFar;
}

void fn_1_132D0(void) { }

void fn_1_132D4(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    M735_PanSet(mask, panMin, panMax, aspect);
}

void fn_1_13334(s32 layout)
{
    switch (layout) {
        case 0:
            M735_PanSet(1, 48, 80, 1.2f);
            break;
        case 1:
            M735_PanSet(3, 48, 80, 2.4f);
            break;
        case 2:
            M735_PanSet(1, 48, 64, 0.6f);
            M735_PanSet(2, 64, 80, 0.6f);
            break;
        case 3:
            M735_PanSet(5, 48, 64, 1.2f);
            M735_PanSet(10, 64, 80, 1.2f);
            break;
        case 4:
            M735_PanSet(1, 48, 56, 0.3f);
            M735_PanSet(2, 56, 64, 0.3f);
            M735_PanSet(4, 64, 72, 0.3f);
            M735_PanSet(8, 72, 80, 0.3f);
            break;
    }
}

s32 fn_1_1375C(u16 camMask, HuVecF *pos)
{
    return M735_VolumeCalc(M735_CameraDist(camMask, pos));
}

s16 fn_1_138E0(u16 mask, HuVecF *pos)
{
    return M735_PanGet(mask, pos);
}

void fn_1_13B78(u16 mask, HuVecF *pos, s32 *vol, s32 *pan)
{
    M735_PANINFO *info = M735_PanInfoGet(mask);
    HU3D_CAMERA *cam = M735_CameraGet(mask);
    HuVecF screen;
    float dist = M735_Project(pos, &screen, cam, info);
    *vol = (s16)M735_VolumeCalc(dist);
    *pan = M735_PanCalc(&screen, info);
}

s32 fn_1_13F58(u16 mask, s32 seId, HuVecF *pos)
{
    return HuAudFXPlayPan(seId, M735_PanGet(mask, pos));
}

void fn_1_14218(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    HuAudFXPlayDelayPan(seId, M735_PanGet(mask, pos), delay);
}

s32 fn_1_144E0(u16 mask, s32 seId, HuVecF *pos)
{
    M735_PANINFO *info = M735_PanInfoGet(mask);
    HU3D_CAMERA *cam = M735_CameraGet(mask);
    HuVecF screen;
    float dist = M735_Project(pos, &screen, cam, info);
    s32 vol = M735_VolumeCalc(dist);
    return HuAudFXPlayVolPan(seId, vol, M735_PanCalc(&screen, info));
}

void fn_1_148D8(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    M735_PANINFO *info = M735_PanInfoGet(mask);
    HU3D_CAMERA *cam = M735_CameraGet(mask);
    HuVecF screen;
    float dist = M735_Project(pos, &screen, cam, info);
    s32 vol = M735_VolumeCalc(dist);
    HuAudFXPlayDelayVolPan(seId, vol, M735_PanCalc(&screen, info), delay);
}

s16 fn_1_14CD8(u16 mask, s32 seNo, HuVecF *pos)
{
    s16 pan = M735_PanGet(mask, pos);
    HuAudFXPanning(seNo, pan);
    return pan;
}

void fn_1_14FA8(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M735_PanGet(mask, pos));
}

BOOL fn_1_15268(u16 mask, s32 seNo, HuVecF *pos)
{
    return HuAudFXVolSet(seNo, M735_VolumeCalc(M735_CameraDist(mask, pos))) == 0;
}

void fn_1_15408(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoiceVolSet(charNo, M735_VolumeCalc(M735_CameraDist(mask, pos)));
}

void fn_1_155A0(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M735_PanGet(mask, pos));
    CharModelVoiceVolSet(charNo, M735_VolumeCalc(M735_CameraDist(mask, pos)));
}

BOOL fn_1_159EC(s32 seNo, s16 pitch)
{
    return HuAudFXPitchSet(seNo, pitch) == 0;
}

/* ---- Sprite animation cache: std::map<u32 dataNum, ANIMDATA *> ---- */

M735_TREE *lbl_1_bss_178;

#define M735_TREE_PARENT(node) ((M735_TREENODE *)((node)->parentColor & ~1))
#define M735_TREE_RED(node) ((node)->parentColor & 1)
#define M735_TREE_END(tree) ((M735_TREENODE *)&(tree)->root)

static inline M735_TREE *M735_AnimCacheCreate(void)
{
    M735_TREE *tree = lbl_1_bss_178;
    if (tree == NULL) {
        tree = fn_1_172F8(sizeof(M735_TREE));
        if (tree) {
            u8 comp;
            u8 alloc;
            lbl_1_bss_178 = tree;
            fn_1_167D0(tree, &comp, &alloc);
        }
    }
    return tree;
}

static inline void M735_TreeClear(M735_TREE *tree)
{
    if (tree && tree->root) {
        fn_1_16364(tree, tree->root);
    }
}

static inline ANIMDATA *M735_AnimCacheGet(u32 dataNum)
{
    M735_TREE *tree = lbl_1_bss_178;
    M735_TREENODE *it;
    ANIMDATA *anim;
    fn_1_16258(&it, tree, &dataNum);
    if (it != M735_TREE_END(tree)) {
        return it->value;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_16130(tree, &dataNum)->value = anim;
    HuSprAnimLock(anim);
    return anim;
}

M735_TREE *fn_1_15A24(void)
{
    return M735_AnimCacheCreate();
}

M735_TREE *fn_1_15AA4(M735_TREE *tree, s16 del)
{
    if (tree) {
        M735_TreeClear(tree);
        if (del > 0) {
            fn_1_173F8(tree);
        }
    }
    return tree;
}

void fn_1_15B28(void)
{
    M735_TREE *tree = lbl_1_bss_178;
    if (tree) {
        M735_TreeClear(tree);
        if (tree) {
            lbl_1_bss_178 = NULL;
        }
        fn_1_173F8(tree);
    }
}

ANIMDATA *fn_1_15BC4(u32 dataNum)
{
    return M735_AnimCacheGet(dataNum);
}

M735_TREE *fn_1_15C84(void)
{
    return M735_AnimCacheCreate();
}

void fn_1_15D04(void)
{
    M735_TREE *tree = lbl_1_bss_178;
    if (tree) {
        M735_TreeClear(tree);
        if (tree) {
            lbl_1_bss_178 = NULL;
        }
        fn_1_173F8(tree);
    }
}

void fn_1_15DA0(u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    while (dataNum != end) {
        M735_AnimCacheGet(*dataNum++);
    }
}

ANIMDATA *fn_1_15E90(u32 dataNum)
{
    return M735_AnimCacheGet(dataNum);
}

void fn_1_15F6C(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT)
{
    ANIMDATA *anim = M735_AnimCacheGet(dataNum);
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

M735_TREE *fn_1_160B4(M735_TREE *tree, s16 del)
{
    if (tree) {
        M735_TreeClear(tree);
        if (del > 0) {
            fn_1_173F8(tree);
        }
    }
    return tree;
}

/* operator[]: find the key or insert it with a NULL value. */
M735_TREEPAIR *fn_1_16130(M735_TREE *tree, u32 *key)
{
    M735_TREENODE *found = NULL;
    M735_TREENODE *parent = M735_TREE_END(tree);
    M735_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M735_TREEPAIR pair;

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
        return (M735_TREEPAIR *)&fn_1_16810(tree, parent, left, leftmost, &pair)->key;
    }
    return (M735_TREEPAIR *)&found->key;
}

/* find(): lower bound, then end() unless the keys are equal. */
void fn_1_16258(M735_TREENODE **result, M735_TREE *tree, u32 *key)
{
    M735_TREENODE *node = tree->root;
    M735_TREENODE *lower = M735_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M735_TREE_END(tree) || *key < lower->key) {
        *result = M735_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

void fn_1_16FA4(void *alloc);
void fn_1_16FA8(M735_TREE *tree);
void fn_1_16FD4(void *alloc, void *pair);

/* Destroys a subtree (the target inlines two levels of the recursion). */
void fn_1_16364(M735_TREE *tree, M735_TREENODE *node)
{
    if (node->left) {
        fn_1_16364(tree, node->left);
    }
    if (node->right) {
        fn_1_16364(tree, node->right);
    }
    fn_1_16FD4(fn_1_167CC(tree), &node->key);
    fn_1_16FAC(fn_1_167C4(tree), node, 1);
}

void *fn_1_167C4(M735_TREE *tree)
{
    return &tree->root;
}

void *fn_1_167CC(M735_TREE *tree)
{
    return tree;
}

M735_TREE *fn_1_167D0(M735_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M735_TREE_END(tree);
    return tree;
}

M735_TREENODE *fn_1_16810(M735_TREE *tree, M735_TREENODE *parent, u8 left, u8 leftmost, M735_TREEPAIR *pair)
{
    M735_TREENODE *node;
    if (tree->size > (u32)-2) {
        fprintf(M735_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_172F8(sizeof(M735_TREENODE));
    if (node == NULL) {
        fprintf(M735_STDERR, "Memory allocation failure");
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
    fn_1_16978(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* Red-black rebalance after an insert. */
void fn_1_16978(M735_TREENODE *x, M735_TREENODE *root)
{
    M735_TREENODE *y;
    x->parentColor |= 1;
    while (x != root && M735_TREE_RED(M735_TREE_PARENT(x))) {
        M735_TREENODE *parent = M735_TREE_PARENT(x);
        M735_TREENODE *grand = M735_TREE_PARENT(parent);
        if (parent == grand->left) {
            y = grand->right;
            if (y && M735_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->right) {
                    x = parent;
                    fn_1_16E80(x, &root);
                }
                M735_TREE_PARENT(x)->parentColor &= ~1;
                M735_TREE_PARENT(M735_TREE_PARENT(x))->parentColor |= 1;
                fn_1_16DB8(M735_TREE_PARENT(M735_TREE_PARENT(x)), &root);
            }
        }
        else {
            y = grand->left;
            if (y && M735_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->left) {
                    x = parent;
                    fn_1_16DB8(x, &root);
                }
                M735_TREE_PARENT(x)->parentColor &= ~1;
                M735_TREE_PARENT(M735_TREE_PARENT(x))->parentColor |= 1;
                fn_1_16E80(M735_TREE_PARENT(M735_TREE_PARENT(x)), &root);
            }
        }
    }
    root->parentColor &= ~1;
}

/* Rotate right. */
void fn_1_16DB8(M735_TREENODE *x, M735_TREENODE **root)
{
    M735_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M735_TREE_PARENT(x)->left) {
        M735_TREE_PARENT(x)->left = y;
    }
    else {
        M735_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* Rotate left. */
void fn_1_16E80(M735_TREENODE *x, M735_TREENODE **root)
{
    M735_TREENODE *y = x->right;
    if (*root == x) {
        *root = y;
    }
    x->right = y->left;
    if (y->left) {
        y->left->parentColor = (u32)x | (y->left->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M735_TREE_PARENT(x)->left) {
        M735_TREE_PARENT(x)->left = y;
    }
    else {
        M735_TREE_PARENT(x)->right = y;
    }
    y->left = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

M735_TREE *fn_1_16F48(M735_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_178 = NULL;
        if (del > 0) {
            fn_1_173F8(tree);
        }
    }
    return tree;
}

void fn_1_16FA4(void *alloc) { }

void fn_1_16FA8(M735_TREE *tree) { }

void fn_1_16FAC(void *alloc, M735_TREENODE *node, s32 num)
{
    fn_1_173F8(node);
}

void fn_1_16FD4(void *alloc, void *pair) { }

/* ---- heap.cpp ---- */

extern const s32 lbl_1_rodata_6A0; /* heap size (game.c) */
const s32 lbl_1_rodata_B00 = 1; /* heap kind */

M735_MEMMAN *lbl_1_bss_180;

static inline void *M735_HeapAlloc(s32 size)
{
    void *ptr;
    switch (lbl_1_rodata_B00) {
        case 0:
            ptr = HuMemDirectMallocNum(HEAP_HEAP, size, 0x10000000);
            break;
        default:
            ptr = HuMemDirectMallocNum(HEAP_MODEL, size, 0x10000000);
            break;
    }
    return ptr;
}

void *fn_1_16FD8(s32 size)
{
    return M735_HeapAlloc(size);
}

void fn_1_1705C(void)
{
    if (lbl_1_bss_180 == NULL) {
        s32 size = lbl_1_rodata_6A0;
        lbl_1_bss_180 = fn_1_17554(M735_HeapAlloc(size), size);
    }
}

M735_DTORLINK *lbl_1_bss_188;

/* from m741DLL lib fn_1_10B8C */
void fn_1_17128(void *obj, void (*dtor)(void *, s32), M735_DTORLINK *link)
{
    link->next = lbl_1_bss_188;
    link->dtor = dtor;
    link->obj = obj;
    lbl_1_bss_188 = link;
}

/* from m741DLL lib fn_1_10BB4 */
void fn_1_17150(void)
{
    M735_DTORLINK *link;
    while ((link = lbl_1_bss_188) != NULL) {
        lbl_1_bss_188 = link->next;
        link->dtor(link->obj, -1);
    }
}

/* ---- MSL pointer-to-member runtime (ptmf), as in m717 sub6 ---- */
#ifdef __MWERKS__
/* __ptmf_test: nonzero if the member pointer is set. */
asm s32 fn_1_171B0(register void *ptmf)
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
asm s32 fn_1_171E0(register void *a, register void *b)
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
asm void fn_1_1721C(void)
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
asm void fn_1_17250(void)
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
asm void fn_1_17284(void)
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
asm void fn_1_172AC(void)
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
asm void *fn_1_172D4(register s32 offset, register void *src, register void *dst)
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

void *fn_1_172F8(u32 size)
{
    void *ptr;
    if (lbl_1_bss_180 == NULL) {
        fn_1_1705C();
    }
    ptr = fn_1_17744(lbl_1_bss_180, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void *fn_1_17378(u32 size)
{
    void *ptr;
    if (lbl_1_bss_180 == NULL) {
        fn_1_1705C();
    }
    ptr = fn_1_17744(lbl_1_bss_180, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void fn_1_173F8(void *ptr)
{
    if (!lbl_1_bss_180) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_175A4(lbl_1_bss_180, ptr);
}

void fn_1_1745C(void *ptr)
{
    if (!lbl_1_bss_180) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_175A4(lbl_1_bss_180, ptr);
}

/* ---- heap.cpp: the block allocator ---- */

/* Takes size bytes from a free block, splitting it when 32 bytes or more are left. */
void *fn_1_174C0(M735_MEMMAN *man, M735_MEMBLOCK *block, s32 size)
{
    M735_MEMBLOCK *rest;
    s32 restSize;
    if (block == NULL) {
        return NULL;
    }
    restSize = block->size - size;
    if (restSize < 32) {
        block->size = -block->size;
        return block + 1;
    }
    rest = (M735_MEMBLOCK *)((u8 *)block + size);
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

M735_MEMMAN *fn_1_17554(void *buf, s32 size)
{
    M735_MEMMAN *man = buf;
    fn_1_176CC(man, man + 1, size - sizeof(M735_MEMMAN));
    return man;
}

void fn_1_175A4(M735_MEMMAN *man, void *ptr)
{
    M735_MEMBLOCK *block;
    M735_MEMBLOCK *next;
    M735_MEMBLOCK *prev;
    if (ptr == NULL) {
        return;
    }
    block = (M735_MEMBLOCK *)ptr - 1;
    block->size = -block->size;
    block->freeNext = man->freeList;
    man->freeList = block;
    next = block->next;
    if (next->size > 0 && next > block) {
        block->size += next->size;
        block->next = next->next;
        next->next->prev = block;
        fn_1_17688(man, next);
    }
    prev = block->prev;
    if (prev->size > 0 && prev < block) {
        prev->size += block->size;
        prev->next = block->next;
        prev->next->prev = prev;
        fn_1_17688(man, block);
    }
}

/* Unlinks a block from the free list. */
void fn_1_17688(M735_MEMMAN *man, M735_MEMBLOCK *block)
{
    M735_MEMBLOCK **link;
    man->freeNum--;
    for (link = &man->freeList; *link != block; link = &(*link)->freeNext) { }
    *link = block->freeNext;
}

void fn_1_176CC(M735_MEMMAN *man, void *start, s32 size)
{
    M735_MEMBLOCK *first = (M735_MEMBLOCK *)(((u32)start + 31) & ~31);
    size = (size - ((u32)first - (u32)start)) & ~31;
    man->freeList = first;
    man->freeNum = 1;
    man->first = first;
    first->next = first;
    first->prev = first;
    first->size = size;
    first->freeNext = NULL;
}

void *fn_1_17744(M735_MEMMAN *man, u32 size)
{
    size = ((size + 31) & ~31) + sizeof(M735_MEMBLOCK);
    return fn_1_174C0(man, fn_1_177AC(man, size), size);
}

/* First fit: removes and returns the first free block of at least size bytes. */
M735_MEMBLOCK *fn_1_177AC(M735_MEMMAN *man, u32 size)
{
    M735_MEMBLOCK **link = &man->freeList;
    while (*link) {
        M735_MEMBLOCK *block = *link;
        if (block->size >= size) {
            *link = block->freeNext;
            return block;
        }
        link = &block->freeNext;
    }
    return NULL;
}

/* ---- camera.cpp ---- */

static inline float M735_AngleWrap(M735_WRAPANGLE *a, float x)
{
    if (x < a->min) {
        return a->max - fmod(a->min - x, a->range);
    }
    else if (x >= a->max) {
        return a->min + fmod(x - a->max, a->range);
    }
    return x;
}

static inline float M735_Clamp1(float x)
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
M735_COMPAD *fn_1_17804(M735_COMPAD *pad, u16 camBit, float dir)
{
    pad->camBit = camBit;
    fn_1_4C38(&pad->dir, -3.1415927f, 3.1415927f, dir);
    pad->stickX = 0.0f;
    pad->stickY = 0.0f;
    pad->btnDown = 0;
    pad->btn = 0;
    return pad;
}

/* from m701DLL/lib:fn_1_1260C */
M735_COMPAD *fn_1_17898(M735_COMPAD *pad, s16 del)
{
    if (pad && del > 0) {
        fn_1_173F8(pad);
    }
    return pad;
}

/* from m701DLL/lib:fn_1_12658 */
void fn_1_178E4(M735_COMPAD *pad, float dir)
{
    fn_1_17DB4(&pad->dir, dir);
    pad->stickX = 0.0f;
    pad->stickY = 0.0f;
    pad->btnDown = 0;
    pad->btn = 0;
}

/* from m701DLL/lib:fn_1_126C0 */
void fn_1_1794C(M735_COMPAD *pad, u32 btn)
{
    pad->btn |= btn;
}

/* from m701DLL/lib:fn_1_126D0 */
void fn_1_1795C(M735_COMPAD *pad, u32 btn)
{
    pad->btnDown |= btn;
}

/* from m701DLL/lib:fn_1_126E0 */
void fn_1_1796C(M735_COMPAD *pad)
{
    pad->btnDown |= 0x200;
}

/* from m701DLL/lib:fn_1_126F0 */
void fn_1_1797C(M735_COMPAD *pad)
{
    pad->btnDown |= 0x100;
}

/* from m701DLL/lib:fn_1_12700 */
void fn_1_1798C(M735_COMPAD *pad)
{
    pad->btn |= 0x100;
}

/* from m701DLL/lib:fn_1_12710 */
void fn_1_1799C(M735_COMPAD *pad, HuVecF *dir, float rate)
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
    half = fn_1_4D9C(&pad->dir, ang) * 0.5f;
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
    fn_1_4B38(&pad->dir, ang, r);
    pad->stickX = mag * sin(fn_1_4C30(&pad->dir));
    pad->stickY = -mag * cos(fn_1_4C30(&pad->dir));
}

/* from m701DLL/lib:fn_1_12940 */
void fn_1_17BCC(M735_COMPAD *pad, MGPLAYER *player)
{
    s32 x = 56.0f * M735_Clamp1(pad->stickX / 10.0f);
    s32 y = 56.0f * M735_Clamp1(pad->stickY / 10.0f);

    MgPlayerPadSet(player, x, y, pad->btnDown, pad->btn | pad->btnDown);
    fn_1_17D68(pad);
}

/* from m701DLL/lib:fn_1_12ADC */
void fn_1_17D68(M735_COMPAD *pad)
{
    pad->stickX = pad->stickX * 0.9;
    pad->stickY = pad->stickY * 0.9;
    pad->btnDown = 0;
    pad->btn = 0;
}

/* from m701DLL/lib:fn_1_12B28 */
void fn_1_17DB4(M735_WRAPANGLE *a, float x)
{
    a->value = fn_1_4B94(a, x);
}

/* from m701DLL/lib:fn_1_12B64 */

/* from m701DLL/lib:fn_1_12BA0 */

/* from m701DLL/lib:fn_1_16FD4 */

/* from m701DLL/lib:fn_1_12CB0 */

/* from m701DLL/lib:fn_1_14FA8 */

/* from m701DLL/lib:fn_1_12E1C */

/* Turns the view: pitch about the camera's right axis, then yaw about world Y. */
void fn_1_17DF0(M735_CAMERA *cam, float pitch, float yaw)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    Mtx pitchMtx;
    Mtx yawMtx;

    fn_1_181D4(cam, &right, &up, &back);
    PSMTXRotAxisRad(pitchMtx, &right, 0.017453292f * pitch);
    PSMTXRotRad(yawMtx, 'Y', 0.017453292f * yaw);
    PSMTXConcat(pitchMtx, yawMtx, rot);
    PSMTXMultVecSR(rot, &back, &back);
    PSMTXMultVecSR(rot, &up, &cam->up);
    PSVECSubtract(&cam->pos, &back, &cam->target);
}

/* Sets the pitch (degrees) about the camera's right axis. */
void fn_1_17EB4(M735_CAMERA *cam, float pitch)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    float xx, zz;
    float len;

    fn_1_181D4(cam, &right, &up, &back);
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
void fn_1_1810C(M735_CAMERA *cam, float roll)
{
    HuVecF dir;
    Mtx rot;
    PSVECSubtract(&cam->target, &cam->pos, &dir);
    PSMTXRotAxisRad(rot, &dir, 0.017453292f * roll);
    PSMTXMultVec(rot, &cam->up, &cam->up);
}

/* Levels the camera: up becomes perpendicular to the right axis in the horizontal plane. */
void fn_1_18178(M735_CAMERA *cam)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    fn_1_181D4(cam, &right, &up, &back);
    right.y = 0.0f;
    PSVECCrossProduct(&back, &right, &cam->up);
}

void fn_1_181D4(M735_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back)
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

void fn_1_1827C(M735_CAMERA *cam, Mtx out)
{
    C_MTXLookAt(out, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(out, out);
}

/* Moves the camera by a vector given in view space. */
void fn_1_182D0(M735_CAMERA *cam, HuVecF *ofs)
{
    Mtx m;
    HuVecF world;
    C_MTXLookAt(m, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(m, m);
    PSMTXMultVecSR(m, ofs, &world);
    fn_1_18338(cam, &world);
}

void fn_1_18338(M735_CAMERA *cam, HuVecF *ofs)
{
    PSVECAdd(ofs, &cam->target, &cam->target);
    PSVECAdd(ofs, &cam->pos, &cam->pos);
}

void fn_1_1838C(M735_CAMERA *cam)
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
void fn_1_18420(M735_CAMERA *cam, HuVecF *pos)
{
    HuVecF ofs;
    PSVECSubtract(pos, &cam->pos, &ofs);
    cam->pos.x = pos->x;
    cam->pos.y = pos->y;
    cam->pos.z = pos->z;
    PSVECAdd(&cam->target, &ofs, &cam->target);
}

/* Moves the camera to the point t of the way from a to b, keeping the view direction. */
void fn_1_1848C(M735_CAMERA *cam, HuVecF *a, HuVecF *b, float t)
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

void fn_1_18544(M735_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosSetV(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_18584(M735_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_185C4(M735_CAMERA *cam)
{
    Hu3DShadowPosSet(&cam->pos, &cam->up, &cam->target);
}

/* ---- camera_ut0.cpp ---- */

static inline void M735_CamFitInit(M735_CAMFIT *fit)
{
    fit->pts.cap = 0;
    fit->pts.size = 0;
    fit->pts.data = NULL;
    fit->rad.cap = 0;
    fit->rad.size = 0;
    fit->rad.data = NULL;
}

static inline void M735_CamFitKill(M735_CAMFIT *fit)
{
    if (fit->rad.data) {
        fn_1_173F8(fit->rad.data);
    }
    fn_1_5B94(&fit->pts, 0);
}

/* Moves cam so that every target sphere fits in the view; returns the distance. */
float fn_1_185FC(M735_CAMERA *cam, M735_FITVIEW *view, M735_VECTOR *targets)
{
    M735_CAMFIT fit;
    float dist;
    M735_CamFitInit(&fit);
    fn_1_18B10(&fit, cam, view, targets);
    dist = fit.dist;
    M735_CamFitKill(&fit);
    return dist;
}

M735_CAMFIT *fn_1_186C8(M735_CAMFIT *fit, s16 del)
{
    if (fit) {
        if (&fit->rad && &fit->rad && &fit->rad && fit->rad.data) {
            fn_1_173F8(fit->rad.data);
        }
        if (&fit->pts && &fit->pts) {
            fn_1_5B94(&fit->pts, 0);
        }
        if (del > 0) {
            fn_1_173F8(fit);
        }
    }
    return fit;
}

/* As fn_1_185FC for one target. */
float fn_1_188B4(M735_CAMERA *cam, M735_FITVIEW *view, M735_FITTARGET *target)
{
    M735_VECTOR targets;
    M735_CAMFIT fit;
    float dist;
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_197F0(&targets, 1, &target);
    M735_CamFitInit(&fit);
    fn_1_18B10(&fit, cam, view, &targets);
    dist = fit.dist;
    M735_CamFitKill(&fit);
    if (targets.data) {
        fn_1_173F8(targets.data);
    }
    return dist;
}

M735_VECTOR *fn_1_189F0(M735_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_173F8(vec->data);
        }
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

M735_VECTOR *fn_1_18A84(M735_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_173F8(vec->data);
        }
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

void fn_1_18B10(M735_CAMFIT *fit, M735_CAMERA *cam, M735_FITVIEW *view, M735_VECTOR *targets)
{
    if (fn_1_18BA0(fit, cam, targets) > 0) {
        fn_1_18D68(fit, view);
        fn_1_18F08(fit);
        fn_1_191E0(fit);
        fn_1_192B4(fit, view);
        fn_1_195C4(fit, cam);
    }
}

/* Collects the targets with a radius, in view space. */
s32 fn_1_18BA0(M735_CAMFIT *fit, M735_CAMERA *cam, M735_VECTOR *targets)
{
    s32 num = targets->size;
    s32 i;
    if (num <= 0) {
        return 0;
    }
    C_MTXLookAt(fit->view, &cam->pos, &cam->up, &cam->target);
    fn_1_5B38(&fit->pts);
    fit->rad.size = 0;
    fn_1_19A1C(&fit->pts, num);
    fn_1_198E8(&fit->rad, num);
    for (i = 0; i < num; i++) {
        M735_FITTARGET *target = ((M735_FITTARGET **)targets->data)[i];
        float radius = target->radius;
        if (!(radius <= 0.0f)) {
            fn_1_5544(&fit->pts, (HuVecF *)fit->pts.data + fit->pts.size, 1, &target->pos);
            fn_1_7610(&fit->rad, (u32 *)fit->rad.data + fit->rad.size, 1, (u32 *)&radius);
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

void fn_1_18D68(M735_CAMFIT *fit, M735_FITVIEW *view)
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
void fn_1_18F08(M735_CAMFIT *fit)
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

void fn_1_191E0(M735_CAMFIT *fit)
{
    fit->halfW = (fit->maxX - fit->minX) * 0.5f / fit->scaleX;
    fit->halfH = (fit->maxY - fit->minY) * 0.5f / fit->scaleY;
    fit->dist = (fit->halfW > fit->halfH) ? fit->halfW : fit->halfH;
}

/* Widens the bounds to the view's aspect ratio and adds the margins. */
void fn_1_192B4(M735_CAMFIT *fit, M735_FITVIEW *view)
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
void fn_1_195C4(M735_CAMFIT *fit, M735_CAMERA *cam)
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

void fn_1_1968C(M735_FITVIEW *view)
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
void fn_1_19720(M735_FITVIEW *view, u16 bit)
{
    float fov;
    float near;
    float far;
    Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
    Hu3DCameraPerspectiveSet(bit, 57.29578f * view->fov, near, far, view->w / view->h);
}

/* Reads the fov of a Hu3D camera into the view (in radians). */
void fn_1_19798(M735_FITVIEW *view, u16 bit)
{
    float tmp;
    Hu3DCameraPerspectiveGet(bit, &view->fov, &tmp, &tmp);
    view->fov = 0.017453292f * view->fov;
}

void fn_1_197F0(M735_VECTOR *vec, s32 num, void *value)
{
    if (num) {
        u32 *data;
        u32 n;
        if ((u32)num > 0x3FFFFFFF) {
            fprintf(M735_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_172F8(num * 4);
        if (data == NULL) {
            fprintf(M735_STDERR, "Memory allocation failure");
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
void fn_1_198E8(M735_VECTOR *vec, u32 num)
{
    M735_VectorReserve(vec, num, 4, 0x3FFFFFFF);
}

void fn_1_19A1C(M735_VECTOR *vec, u32 num)
{
    M735_VectorReserve(vec, num, sizeof(HuVecF), 0x15555555);
}

static inline void M735_CamFromQuat(M735_CAMERA *cam, HuVecF *pos, Quaternion *rot)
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

void fn_1_19C40(M735_CAMERA *cam, M735_CAMQUAT *src)
{
    M735_CamFromQuat(cam, &src->pos, &src->rot);
}

/* from m741DLL lib fn_1_13B9C */
void fn_1_19CE0(M735_CAMERA *cam, M735_CAMQUAT *dst)
{
    Mtx m;
    fn_1_1827C(cam, m);
    dst->pos.x = cam->pos.x;
    dst->pos.y = cam->pos.y;
    dst->pos.z = cam->pos.z;
    C_QUATMtx(&dst->rot, m);
}

/* from m741DLL lib fn_1_13C00 */
void fn_1_19D44(M735_CAMERA *cam, M735_CAMQUAT *a, M735_CAMQUAT *b, float t)
{
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    C_QUATSlerp(&a->rot, &b->rot, &rot, t);
    PSVECScale(&a->pos, &va, 1.0f - t);
    PSVECScale(&b->pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M735_CamFromQuat(cam, &pos, &rot);
}

/* from m741DLL lib fn_1_13D10 */
void fn_1_19E54(M735_CAMERA *cam, M735_CAMERA *a, M735_CAMERA *b, float t)
{
    Mtx m;
    M735_CAMQUAT qa;
    M735_CAMQUAT qb;
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    fn_1_1827C(a, m);
    qa.pos.x = a->pos.x;
    qa.pos.y = a->pos.y;
    qa.pos.z = a->pos.z;
    C_QUATMtx(&qa.rot, m);
    fn_1_1827C(b, m);
    qb.pos.x = b->pos.x;
    qb.pos.y = b->pos.y;
    qb.pos.z = b->pos.z;
    C_QUATMtx(&qb.rot, m);
    C_QUATSlerp(&qa.rot, &qb.rot, &rot, t);
    PSVECScale(&qa.pos, &va, 1.0f - t);
    PSVECScale(&qb.pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M735_CamFromQuat(cam, &pos, &rot);
}

/* from m756DLL lib fn_1_15498 */
extern void *lbl_1_data_1178[8];
M735_CAMMOTION *fn_1_19FC4(M735_CAMMOTION *cam, u32 dataNum, u16 camBit)
{
    cam->model.id = -1;
    fn_1_20CF8(&cam->listener, 1002);
    cam->vtbl = lbl_1_data_1178;
    cam->listener.vtbl = &lbl_1_data_1178[2];
    cam->motion = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_1A0EC(cam, camBit);
    fn_1_270B8(&cam->model, 0x40000002);
    return cam;
}

/* from m756DLL lib fn_1_15530 */
M735_CAMMOTION *fn_1_1A05C(M735_CAMMOTION *cam, s16 del)
{
    if (cam) {
        cam->vtbl = lbl_1_data_1178;
        cam->listener.vtbl = &lbl_1_data_1178[2];
        Hu3DMotionKill(cam->motion);
        fn_1_20DD4(&cam->listener, 0);
        if (cam) {
            fn_1_27070(&cam->model, -1);
        }
        if (del > 0) {
            fn_1_173F8(cam);
        }
    }
    return cam;
}

/* from m756DLL lib fn_1_155C0 */
void fn_1_1A0EC(M735_CAMMOTION *cam, u16 camBit)
{
    fn_1_27070(&cam->model, Hu3DModelCameraCreate(cam->motion, camBit));
    Hu3DCameraMotionStart(cam->model.id, camBit);
    fn_1_2744C(&cam->model, 0);
    fn_1_28214(&cam->model, 1.0f, 1);
}

/* from m756DLL lib fn_1_195C4 */
void fn_1_1A178(M735_CAMMOTION *cam, u16 camBit)
{
    if (fn_1_1A228(cam)) {
        Hu3DCameraMotionOn(cam->model.id, camBit);
    }
}

/* from m756DLL lib fn_1_156A8 */
void fn_1_1A1D4(M735_CAMMOTION *cam)
{
    if (fn_1_1A228(cam)) {
        Hu3DCameraMotionOff(cam->model.id);
    }
}

/* from m756DLL lib fn_1_1B85C */
u8 fn_1_1A228(M735_CAMMOTION *cam)
{
    return cam->model.id != -1;
}

/* from m756DLL lib fn_1_15730 */
float fn_1_1A25C(M735_CAMMOTION *cam)
{
    float max;
    if (cam->model.id == -1) {
        return 0.0f;
    }
    max = fn_1_28178(&cam->model);
    return fn_1_2808C(&cam->model) / max;
}

/* from m756DLL lib fn_1_19720 */
void fn_1_1A2D4(M735_CAMMOTION *cam)
{
    if (cam->model.id != -1 && fn_1_283BC(&cam->model)) {
        fn_1_27070(&cam->model, -1);
    }
}

/* from m756DLL lib fn_1_15808 */
void fn_1_1A334(M735_LISTENER *listener)
{
    fn_1_1A2D4((M735_CAMMOTION *)((u8 *)listener - 4));
}

/* from m756DLL lib fn_1_15810 */
M735_CAMMOTION *fn_1_1A33C(M735_LISTENER *listener, s16 del)
{
    return fn_1_1A05C((M735_CAMMOTION *)((u8 *)listener - 4), del);
}

/* from m756DLL lib fn_1_15818 */
M735_MODEL *fn_1_1A344(M735_MODEL *model, s16 del)
{
    if (model) {
        fn_1_27070(model, -1);
        if (del > 0) {
            fn_1_173F8(model);
        }
    }
    return model;
}
/* camera motion vtable: rtti words, then dtor/event entries */
void *lbl_1_data_1178[8] = { NULL, NULL, NULL, NULL, fn_1_1A33C, fn_1_1A334, fn_1_1A05C, fn_1_1A2D4 };

/* ---- camera_ut1.cpp ---- */

/* ---- chara_motion.cpp ---- */

/* Motion names by the low 16 bits of their data number, for the warning in fn_1_191A8. */

/* Motion id for a data number, loading it the first time it is asked for. */

/* ---- debug.cpp ---- */

char *lbl_1_data_1A04[196] = {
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

M735_CHARMODEL *fn_1_1A39C(M735_CHARMODEL *chr, s32 charNo, s32 type)
{
    fn_1_26DF8(&chr->model, charNo, type);
    chr->charNo = charNo;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    CharMotionDataClose(chr->charNo);
    return chr;
}

M735_VECTOR *fn_1_1A428(M735_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_1B4CC(vec, 0);
        }
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

M735_VECTOR *fn_1_1A488(M735_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1B4CC(vec, 0);
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

M735_CHARMODEL *fn_1_1A540(M735_CHARMODEL *chr)
{
    chr->model.id = -1;
    chr->charNo = -1;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    return chr;
}

M735_CHARMODEL *fn_1_1A598(M735_CHARMODEL *chr, s16 del)
{
    if (chr) {
        M735_CHARMOTFUNC func;
        func.func = CharMotionKill;
        func.charNo = chr->charNo;
        fn_1_1AE1C(chr->motions.data, (M735_CHARMOT *)chr->motions.data + chr->motions.size, &func);
        CharMotionDataClose(chr->charNo);
        if (&chr->motions && &chr->motions) {
            fn_1_1B4CC(&chr->motions, 0);
        }
        if (chr && chr) {
            fn_1_27070(&chr->model, -1);
        }
        if (del > 0) {
            fn_1_173F8(chr);
        }
    }
    return chr;
}

void fn_1_1A6AC(M735_CHARMODEL *chr, s16 id, s32 charNo)
{
    fn_1_27070(&chr->model, id);
    chr->charNo = charNo;
}

static inline s16 M735_CharMotAdd(M735_CHARMODEL *chr, u32 dataNum)
{
    s16 motId = CharMotionCreate(chr->charNo, dataNum);
    M735_CHARMOT entry;
    entry.dataNum = dataNum;
    entry.motId = motId;
    fn_1_1AE94(&chr->motions, (M735_CHARMOT *)chr->motions.data + chr->motions.size, 1, &entry);
    CharMotionDataClose(chr->charNo);
    return motId;
}

void fn_1_1A6F0(M735_CHARMODEL *chr, u32 dataNum)
{
    M735_CharMotAdd(chr, dataNum);
}

void fn_1_1A780(M735_CHARMODEL *chr, u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    u32 *p;
    for (p = dataNum; p != end; p++) {
        M735_CharMotAdd(chr, *p);
    }
}

void fn_1_1A838(M735_CHARMODEL *chr, u32 dataNum, u32 attr)
{
    s16 cur;
    s16 motId;
    if (CharMotionEndCheck(chr->charNo)) {
        cur = -1;
    }
    else {
        cur = Hu3DMotionIDGet(chr->model.id);
    }
    motId = fn_1_1AC88(chr, dataNum);
    if (motId != cur) {
        CharMotionSet(chr->charNo, motId);
        fn_1_270F0(&chr->model, (0x40000007 & ~attr) | 0x40000000);
        fn_1_270B8(&chr->model, attr & 0x40000007);
    }
}

void fn_1_1A908(M735_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr)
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
    motId = fn_1_1AC88(chr, dataNum);
    if (motId != cur) {
        CharModelAttrSet(chr->charNo, 0x40000002);
        CharMotionShiftSet(chr->charNo, motId, shift, start, attr);
    }
}

void fn_1_1A9F8(M735_CHARMODEL *chr, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_1AC88(chr, dataNum), attr);
}

void fn_1_1AA34(M735_CHARMODEL *chr, float time)
{
    CharMotionTimeSet(chr->charNo, time);
}

float fn_1_1AA70(M735_CHARMODEL *chr)
{
    if (CharMotionShiftIDGet(chr->charNo) >= 0) {
        return CharMotionShiftTimeGet(chr->charNo) - 1.0f;
    }
    return CharMotionTimeGet(chr->charNo);
}

float fn_1_1AADC(M735_CHARMODEL *chr)
{
    return CharMotionMaxTimeGet(chr->charNo);
}

u8 fn_1_1AB10(M735_CHARMODEL *chr)
{
    return CharMotionEndCheck(chr->charNo) != 0;
}

u32 fn_1_1AB54(M735_CHARMODEL *chr)
{
    return (u32)(s32)(s16)CharMotionShiftIDGet(chr->charNo) >> 31;
}

void fn_1_1AB90(M735_CHARMODEL *chr, u32 dataNum)
{
    s16 id = chr->model.id;
    Hu3DMotionOverlaySet(id, fn_1_1AC88(chr, dataNum));
}

void fn_1_1ABE4(M735_CHARMODEL *chr)
{
    CharModelAttrReset(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 1);
}

void fn_1_1AC2C(M735_CHARMODEL *chr)
{
    CharModelAttrSet(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 0);
}

u8 fn_1_1AC74(M735_CHARMOT *entry, u32 dataNum)
{
    return entry->dataNum == dataNum;
}

/* Motion id for a data number, loading it the first time it is asked for. */
s16 fn_1_1AC88(M735_CHARMODEL *chr, u32 dataNum)
{
    M735_CHARMOT *begin = chr->motions.data;
    M735_CHARMOT *end = begin + chr->motions.size;
    M735_CHARMOT *it;
    for (it = begin; it != end; it++) {
        if (fn_1_1AC74(it, dataNum)) {
            break;
        }
    }
    if (it == end) {
        printf("****** Requested %s is not registered.\n", lbl_1_data_1A04[dataNum & 0xFFFF]);
        M735_CharMotAdd(chr, dataNum);
        return ((M735_CHARMOT *)chr->motions.data)[chr->motions.size - 1].motId;
    }
    return it->motId;
}

void fn_1_1AE1C(M735_CHARMOT *begin, M735_CHARMOT *end, M735_CHARMOTFUNC *func)
{
    for (; begin != end; begin++) {
        func->func(func->charNo, begin->motId);
    }
}

void fn_1_1AE94(M735_VECTOR *vec, M735_CHARMOT *pos, s32 num, M735_CHARMOT *value)
{
    M735_VectorInsert(vec, pos, num, value, sizeof(M735_CHARMOT), 0x1FFFFFFF);
}

void *fn_1_1B4CC(M735_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1B558(vec);
        if (vec->data) {
            fn_1_173F8(vec->data);
        }
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

void fn_1_1B558(M735_VECTOR *vec)
{
    vec->size = 0;
}

/* ---- debug.cpp ---- */

void fn_1_1B5B4(void) { }

void fn_1_1B5B8(void) { }

M735_DEBUGCAM *fn_1_1B5BC(M735_DEBUGCAM *dbg)
{
    dbg->flag7 = 0;
    dbg->flag6 = 0;
    dbg->flag5 = 1;
    fn_1_1838C(&dbg->cam);
    return dbg;
}

void fn_1_1B620(M735_DEBUGCAM *dbg, s32 a, s32 b) { }

M735_CAMERA *fn_1_1B624(M735_CAMERA *dst, M735_CAMERA *src)
{
    *dst = *src;
    return dst;
}

/* ---- event.cpp: CEventBroadcaster and its std::map / std::set / priority_queue code ---- */

M735_BROADCASTER *lbl_1_bss_190;
void *lbl_1_bss_1C;

/* CEventReceiver vtables: slot 3 is OnEvent, pure in the base. */
void *lbl_1_data_1DB0[4] = { NULL, NULL, fn_1_1C458, NULL };
extern void *lbl_1_data_1DC0[];

#define M735_SET_END(set) ((M735_TREENODE *)&(set)->root)
#define M735_SET_PARENT(node, parent) ((node)->parentColor = (u32)(parent) | ((node)->parentColor & 1))

static inline M735_TREENODE *M735_TreeMin(M735_TREENODE *node)
{
    while (node->left) {
        node = node->left;
    }
    return node;
}

/* In-order successor; the header (end) follows the last node. */
static inline M735_TREENODE *M735_TreeNext(M735_TREENODE *node)
{
    M735_TREENODE *parent;
    if (node->right) {
        return M735_TreeMin(node->right);
    }
    while (node != (parent = M735_TREE_PARENT(node))->left) {
        node = parent;
    }
    return parent;
}

/* Links a new node under parent and rebalances. */
static inline void M735_TreeLink(u32 *size, M735_TREENODE **rootp, M735_TREENODE **leftmostp, M735_TREENODE *parent, u8 left,
    u8 leftmost, M735_TREENODE *node)
{
    node->right = NULL;
    node->left = NULL;
    M735_SET_PARENT(node, parent);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    (*size)++;
    fn_1_16978(node, *rootp);
    if (leftmost) {
        *leftmostp = node;
    }
}

static inline void M735_BroadcasterInit(M735_BROADCASTER *bc)
{
    u8 comp;
    u8 alloc;
    u8 qcomp;
    M735_VECTOR empty;
    fn_1_1D7A0(&bc->channels, &comp, &alloc);
    empty.cap = 0;
    empty.size = 0;
    empty.data = NULL;
    fn_1_20710(&bc->queue, &qcomp, &empty);
    fn_1_1FC8C(&empty, 0);
    lbl_1_bss_190 = bc;
    bc->frame = 0;
    bc->time = 0.0f;
}

M735_BROADCASTER *fn_1_1B684(M735_BROADCASTER *bc)
{
    M735_BroadcasterInit(bc);
    return bc;
}

M735_EVQUEUE *fn_1_1B73C(M735_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue && queue) {
            fn_1_1FC8C(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_173F8(queue);
        }
    }
    return queue;
}

M735_EVQUEUE *fn_1_1B7A4(M735_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue) {
            fn_1_1FC8C(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_173F8(queue);
        }
    }
    return queue;
}

M735_VECTOR *fn_1_1B804(M735_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1FC8C(vec, 0);
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

M735_TREE *fn_1_1B85C(M735_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1CE6C(map, (M735_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_173F8(map);
        }
    }
    return map;
}

static inline void M735_BroadcasterKill(M735_BROADCASTER *bc)
{
    lbl_1_bss_190 = NULL;
    if (&bc->queue && &bc->queue && &bc->queue) {
        fn_1_1FC8C(&bc->queue.events, 0);
    }
    if (bc && bc && bc->channels.root) {
        fn_1_1CE6C(&bc->channels, (M735_CHNODE *)bc->channels.root);
    }
}

M735_BROADCASTER *fn_1_1B8E0(M735_BROADCASTER *bc, s16 del)
{
    if (bc) {
        M735_BroadcasterKill(bc);
        if (del > 0) {
            fn_1_173F8(bc);
        }
    }
    return bc;
}

/* Subscribes value to channel ch, adding the channel the first time. */
void fn_1_1B9AC(M735_TREE *map, s32 ch, void *value)
{
    M735_INSRESULT result;
    M735_CHNODE *it;
    fn_1_1CCA8(&it, map, &ch);
    if (it == (M735_CHNODE *)M735_TREE_END(map)) {
        M735_SET set;
        M735_CHPAIR pair;
        M735_CHPAIR copy;
        M735_INSRESULT ins;
        u8 comp;
        u8 alloc;
        fn_1_1DE80(&set, &comp, &alloc);
        fn_1_1F8DC(&pair, ch, &set);
        copy.ch = pair.ch;
        fn_1_1DD7C(&copy.set, &pair.set);
        fn_1_1D64C(&ins, map, &copy);
        it = ins.node;
        if (copy.set.root) {
            fn_1_1D7E0(&copy.set, copy.set.root);
        }
        if (pair.set.root) {
            fn_1_1D7E0(&pair.set, pair.set.root);
        }
        if (set.root) {
            fn_1_1D7E0(&set, set.root);
        }
    }
    fn_1_1DC40(&result, &it->set, &value);
}

M735_CHPAIR *fn_1_1BB58(M735_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_1D7E0(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_173F8(pair);
        }
    }
    return pair;
}

M735_CHPAIR *fn_1_1BBEC(M735_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_1D7E0(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_173F8(pair);
        }
    }
    return pair;
}

/* Unsubscribes value from every channel. */
void fn_1_1BC80(M735_TREE *map, void *value)
{
    M735_TREENODE *it = map->leftmost;
    M735_TREENODE *end = M735_TREE_END(map);
    while (it != end) {
        fn_1_1CC0C(&((M735_CHNODE *)it)->set, &value);
        fn_1_1CDB4(&it);
    }
}

void *fn_1_1BD10(void *owner)
{
    M735_BROADCASTER *bc;
    lbl_1_bss_1C = owner;
    bc = fn_1_172F8(sizeof(M735_BROADCASTER));
    if (bc) {
        M735_BroadcasterInit(bc);
    }
    return owner;
}

void *fn_1_1BDE4(void *owner, s16 del)
{
    if (owner) {
        M735_BROADCASTER *bc = lbl_1_bss_190;
        if (bc) {
            M735_BroadcasterKill(bc);
            fn_1_173F8(bc);
        }
        if (owner) {
            lbl_1_bss_1C = NULL;
        }
        if (del > 0) {
            fn_1_173F8(owner);
        }
    }
    return owner;
}

/* Advances the clock one frame and delivers the queued messages that are due. */
void fn_1_1BEE8(void)
{
    M735_BROADCASTER *bc = lbl_1_bss_190;
    float time;
    if (bc) {
        bc->frame++;
        time = fn_1_1FA6C(bc->frame);
        bc->time = time;
        while (bc->queue.events.size) {
            M735_EVENT *event = bc->queue.events.data;
            if (event->time > time) {
                break;
            }
            fn_1_1BFB8(bc, (M735_EVMSG *)event);
            fn_1_205F8(&bc->queue);
        }
    }
}

static inline void M735_Dispatch(M735_BROADCASTER *bc, M735_EVMSG *msg)
{
    M735_CHNODE *it;
    fn_1_1CCA8(&it, &bc->channels, &msg->ch);
    if (it != (M735_CHNODE *)M735_TREE_END(&bc->channels) && it->set.size) {
        M735_EVFUNC func;
        M735_TREENODE *node;
        M735_TREENODE *end = M735_SET_END(&it->set);
        func.func = fn_1_1C180;
        func.msg = msg;
        for (node = it->set.leftmost; node != end; fn_1_1CDB4(&node)) {
            func.func((M735_EVRECV *)node->key, func.msg);
        }
    }
    else {
        printf("CEventBroadcaster::WARNING\nlistener not found in ch.%d\n", msg->ch);
    }
}

void fn_1_1BFB8(M735_BROADCASTER *bc, M735_EVMSG *msg)
{
    M735_Dispatch(bc, msg);
}

u8 fn_1_1C180(M735_EVRECV *recv, M735_EVMSG *msg)
{
    ((void (*)(M735_EVRECV *, M735_EVMSG *))recv->vtbl[3])(recv, msg);
    return 0;
}

static inline void M735_Send(M735_EVMSG *msg, float delay)
{
    M735_BROADCASTER *bc = lbl_1_bss_190;
    if (bc) {
        if (delay > 0.0f) {
            M735_EVENT event;
            float time = bc->time + delay;
            event.ch = msg->ch;
            event.p1 = msg->p1;
            event.p2 = msg->p2;
            event.time = time;
            fn_1_2067C(&bc->queue, &event);
        }
        else {
            M735_Dispatch(bc, msg);
        }
    }
}

void fn_1_1C1C0(M735_EVMSG *msg, float delay)
{
    M735_Send(msg, delay);
}

/* CEventReceiver ctor and dtor. */
M735_EVRECV *fn_1_1C43C(M735_EVRECV *recv)
{
    recv->vtbl = lbl_1_data_1DC0;
    recv->vtbl = lbl_1_data_1DB0;
    return recv;
}

M735_EVRECV *fn_1_1C458(M735_EVRECV *recv, s16 del)
{
    if (recv) {
        M735_BROADCASTER *bc;
        recv->vtbl = lbl_1_data_1DB0;
        bc = lbl_1_bss_190;
        if (bc) {
            fn_1_1BC80(&bc->channels, recv);
        }
        if (recv) {
            recv->vtbl = lbl_1_data_1DC0;
        }
        if (del > 0) {
            fn_1_173F8(recv);
        }
    }
    return recv;
}

void fn_1_1C544(M735_EVRECV *recv, s32 ch)
{
    fn_1_1B9AC(&lbl_1_bss_190->channels, ch, recv);
}

void fn_1_1C598(s32 ch, s32 p1, s32 p2, float delay)
{
    M735_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = p2;
    M735_Send(&msg, delay);
}

void fn_1_1C85C(s32 ch, s32 p1, float delay)
{
    M735_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = 0;
    M735_Send(&msg, delay);
}

M735_TREE *fn_1_1CB14(M735_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1CE6C(map, (M735_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_173F8(map);
        }
    }
    return map;
}

M735_SET *fn_1_1CB90(M735_SET *set, s16 del)
{
    if (set) {
        if (set->root) {
            fn_1_1D7E0(set, set->root);
        }
        if (del > 0) {
            fn_1_173F8(set);
        }
    }
    return set;
}

/* set::erase(value): 1 if it was there. */
u8 fn_1_1CC0C(M735_SET *set, void **value)
{
    M735_TREENODE *it;
    fn_1_1DEC0(&it, set, value);
    if (it == M735_SET_END(set)) {
        return 0;
    }
    fn_1_1E9C0(set, &it);
    return 1;
}

/* map::find (signed keys). */
void fn_1_1CCA8(M735_CHNODE **result, M735_TREE *map, s32 *ch)
{
    M735_CHNODE *node = (M735_CHNODE *)map->root;
    M735_CHNODE *lower = (M735_CHNODE *)M735_TREE_END(map);
    while (node) {
        if (!(node->ch < *ch)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == (M735_CHNODE *)M735_TREE_END(map) || *ch < lower->ch) {
        *result = (M735_CHNODE *)M735_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* iterator++ */
void fn_1_1CDB4(M735_TREENODE **it)
{
    *it = M735_TreeNext(*it);
}

/* Destroys a channel subtree with its listener sets. */
void fn_1_1CE6C(M735_TREE *map, M735_CHNODE *node)
{
    if (node->left) {
        fn_1_1CE6C(map, node->left);
    }
    if (node->right) {
        fn_1_1CE6C(map, node->right);
    }
    fn_1_1BB58((M735_CHPAIR *)&node->ch, -1);
    fn_1_173F8(node);
}

void *fn_1_1D634(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1D63C(void *tree)
{
    return tree;
}

void *fn_1_1D640(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1D648(void *tree)
{
    return tree;
}

/* map::insert(pair) */
void fn_1_1D64C(M735_INSRESULT *result, M735_TREE *map, void *pair)
{
    M735_CHPAIR *value = pair;
    M735_CHNODE *found = NULL;
    M735_CHNODE *parent = (M735_CHNODE *)M735_TREE_END(map);
    M735_CHNODE *node = (M735_CHNODE *)map->root;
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
        result->node = fn_1_1DFA8(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void *fn_1_1D7A0(M735_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M735_TREE_END(map);
    return map;
}

void fn_1_1D7E0(M735_SET *set, M735_TREENODE *node)
{
    if (node->left) {
        fn_1_1D7E0(set, node->left);
    }
    if (node->right) {
        fn_1_1D7E0(set, node->right);
    }
    fn_1_173F8(node);
}

/* set::insert(value) */
void fn_1_1DC40(M735_INSRESULT *result, M735_SET *set, void **value)
{
    M735_TREENODE *found = NULL;
    M735_TREENODE *parent = M735_SET_END(set);
    M735_TREENODE *node = set->root;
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
        result->node = fn_1_1E0E8(set, parent, left, leftmost, value);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

/* set copy constructor */
M735_SET *fn_1_1DD7C(M735_SET *dst, M735_SET *src)
{
    dst->size = src->size;
    dst->root = src->root;
    dst->leftmost = src->leftmost;
    if (src->root) {
        dst->root = fn_1_1E234(dst, src->root);
        M735_SET_PARENT(dst->root, M735_SET_END(dst));
        dst->leftmost = M735_TreeMin(dst->root);
    }
    else {
        dst->leftmost = M735_SET_END(dst);
    }
    return dst;
}

void *fn_1_1DE80(M735_SET *set, u8 *comp, u8 *alloc)
{
    set->size = 0;
    set->root = NULL;
    set->leftmost = M735_SET_END(set);
    return set;
}

/* set::find */
void fn_1_1DEC0(M735_TREENODE **result, M735_SET *set, void **value)
{
    M735_TREENODE *node = set->root;
    M735_TREENODE *lower = M735_SET_END(set);
    while (node) {
        if (!(node->key < (u32)*value)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M735_SET_END(set) || (u32)*value < lower->key) {
        *result = M735_SET_END(set);
    }
    else {
        *result = lower;
    }
}

M735_CHNODE *fn_1_1DFA8(M735_TREE *map, M735_CHNODE *parent, u8 left, u8 leftmost, void *pair)
{
    M735_CHNODE *node;
    if (map->size > (u32)-2) {
        fprintf(M735_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_172F8(sizeof(M735_CHNODE));
    if (node == NULL) {
        fprintf(M735_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    fn_1_1FB18(&map->root, (M735_CHPAIR *)&node->ch, pair);
    M735_TreeLink(&map->size, &map->root, &map->leftmost, (M735_TREENODE *)parent, left, leftmost, (M735_TREENODE *)node);
    return node;
}

M735_TREENODE *fn_1_1E0E8(M735_SET *set, M735_TREENODE *parent, u8 left, u8 leftmost, void **value)
{
    M735_TREENODE *node;
    if (set->size > (u32)-2) {
        fprintf(M735_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_172F8(0x10);
    if (node == NULL) {
        fprintf(M735_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = (u32)*value;
    }
    M735_TreeLink(&set->size, &set->root, &set->leftmost, parent, left, leftmost, node);
    return node;
}

/* Copies a listener subtree. */
M735_TREENODE *fn_1_1E234(M735_SET *set, M735_TREENODE *src)
{
    M735_TREENODE *node = fn_1_172F8(0x10);
    if (node == NULL) {
        fprintf(M735_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    node->right = NULL;
    node->left = NULL;
    node->key = src->key;
    node->parentColor = (node->parentColor & ~1) | (src->parentColor & 1);
    if (src->left) {
        node->left = fn_1_1E234(set, src->left);
        M735_SET_PARENT(node->left, node);
    }
    if (src->right) {
        node->right = fn_1_1E234(set, src->right);
        M735_SET_PARENT(node->right, node);
    }
    return node;
}

void fn_1_1E924(u32 *parentColor, u8 red)
{
    if (red) {
        *parentColor |= 1;
    }
    else {
        *parentColor &= ~1;
    }
}

void fn_1_1E950(M735_TREENODE *node, u8 red)
{
    if (red) {
        node->parentColor |= 1;
    }
    else {
        node->parentColor &= ~1;
    }
}

u8 fn_1_1E97C(M735_TREENODE *node)
{
    return (node->parentColor & 1) != 0;
}

void fn_1_1E9AC(u32 *parentColor, M735_TREENODE *parent)
{
    *parentColor = (u32)parent | (*parentColor & 1);
}

/* set::erase(iterator) */
void fn_1_1E9C0(M735_SET *set, M735_TREENODE **it)
{
    M735_TREENODE *node = *it;
    if (*it == set->leftmost) {
        *it = M735_TreeNext(*it);
        set->leftmost = *it;
    }
    fn_1_1EAFC(node, set->root);
    fn_1_173F8(node);
    set->size--;
}

/* Unlinks z from the tree whose root is given and restores the red-black rules. */
void fn_1_1EAFC(M735_TREENODE *z, M735_TREENODE *root)
{
    M735_TREENODE *y = z;
    M735_TREENODE *x;
    M735_TREENODE *xParent;
    M735_TREENODE *w;
    M735_TREENODE *zParent;
    u32 color;

    if (y->left == NULL) {
        x = y->right;
    }
    else if (y->right == NULL) {
        x = y->left;
    }
    else {
        y = M735_TreeMin(y->right);
        x = y->right;
    }
    zParent = M735_TREE_PARENT(z);
    if (y != z) {
        M735_SET_PARENT(z->left, y);
        y->left = z->left;
        if (y != z->right) {
            xParent = M735_TREE_PARENT(y);
            if (x) {
                M735_SET_PARENT(x, xParent);
            }
            xParent->left = x;
            y->right = z->right;
            M735_SET_PARENT(z->right, y);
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
            M735_SET_PARENT(x, xParent);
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
    if (M735_TREE_RED(z)) {
        return;
    }
    while (x != root && (x == NULL || !M735_TREE_RED(x))) {
        if (x == xParent->left) {
            w = xParent->right;
            if (M735_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_16E80(xParent, &root);
                w = xParent->right;
            }
            if ((w->left == NULL || !M735_TREE_RED(w->left)) && (w->right == NULL || !M735_TREE_RED(w->right))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M735_TREE_PARENT(xParent);
            }
            else {
                if (w->right == NULL || !M735_TREE_RED(w->right)) {
                    if (w->left) {
                        w->left->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_16DB8(w, &root);
                    w = xParent->right;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->right) {
                    w->right->parentColor &= ~1;
                }
                fn_1_16E80(xParent, &root);
                break;
            }
        }
        else {
            w = xParent->left;
            if (M735_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_16DB8(xParent, &root);
                w = xParent->left;
            }
            if ((w->right == NULL || !M735_TREE_RED(w->right)) && (w->left == NULL || !M735_TREE_RED(w->left))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M735_TREE_PARENT(xParent);
            }
            else {
                if (w->left == NULL || !M735_TREE_RED(w->left)) {
                    if (w->right) {
                        w->right->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_16E80(w, &root);
                    w = xParent->left;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->left) {
                    w->left->parentColor &= ~1;
                }
                fn_1_16DB8(xParent, &root);
                break;
            }
        }
    }
    if (x) {
        x->parentColor &= ~1;
    }
}

void *fn_1_1F8DC(void *pair, s32 ch, M735_SET *set)
{
    M735_CHPAIR *p = pair;
    p->ch = ch;
    fn_1_1DD7C(&p->set, set);
    return p;
}

M735_SET *fn_1_1F934(M735_SET *set, s16 del)
{
    if (set) {
        if (set && set->root) {
            fn_1_1D7E0(set, set->root);
        }
        if (del > 0) {
            fn_1_173F8(set);
        }
    }
    return set;
}

void *fn_1_1F9B8(void *owner, s16 del)
{
    if (owner) {
        lbl_1_bss_1C = NULL;
        if (del > 0) {
            fn_1_173F8(owner);
        }
    }
    return owner;
}

/* from m781DLL lib fn_1_19C24 */
M735_EVRECV *fn_1_1FA14(M735_EVRECV *recv, s16 del)
{
    if (recv) {
        recv->vtbl = lbl_1_data_1DC0;
        if (del > 0) {
            fn_1_173F8(recv);
        }
    }
    return recv;
}

/* Frames to seconds. */
float fn_1_1FA6C(float frames)
{
    return 0.016666666666666666 * frames;
}

void fn_1_1FA84(void *alloc) { }
void fn_1_1FA88(void *alloc) { }
void fn_1_1FA8C(void *alloc) { }
void fn_1_1FA90(void *alloc) { }
void fn_1_1FA94(void *alloc) { }

void fn_1_1FA98(void *alloc, void *ptr)
{
    fn_1_173F8(ptr);
}

void fn_1_1FAC0(void *alloc) { }

void fn_1_1FAC4(void *alloc, void *ptr)
{
    fn_1_173F8(ptr);
}

void fn_1_1FAEC(void *alloc, void *pair)
{
    fn_1_1BB58(pair, -1);
}

void fn_1_1FB18(void *alloc, M735_CHPAIR *dst, M735_CHPAIR *src)
{
    if (dst) {
        fn_1_1FB6C(dst, src);
    }
}

void *fn_1_1FB6C(M735_CHPAIR *dst, M735_CHPAIR *src)
{
    dst->ch = src->ch;
    fn_1_1FBB8(&dst->set, &src->set);
    return dst;
}

M735_SET *fn_1_1FBB8(M735_SET *dst, M735_SET *src)
{
    fn_1_1DD7C(dst, src);
    return dst;
}

void fn_1_1FBF4(void *alloc, u32 *ptr, u32 *value)
{
    if (ptr) {
        *ptr = *value;
    }
}

void *fn_1_1FC28(void *alloc, u32 num)
{
    void *ptr = fn_1_172F8(num * 16);
    if (ptr == NULL) {
        fprintf(M735_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    return ptr;
}

void *fn_1_1FC8C(M735_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1FD18(vec);
        if (vec->data) {
            fn_1_173F8(vec->data);
        }
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

void fn_1_1FD18(M735_VECTOR *vec)
{
    vec->size = 0;
}

/* vector::assign(first, last) into an empty vector */
void fn_1_1FD74(M735_VECTOR *vec, M735_EVENT *first, M735_EVENT *last, u8 *alloc)
{
    u32 num = last - first;
    if (num) {
        M735_EVENT *data;
        u32 i;
        if (num > 0x0FFFFFFF) {
            fprintf(M735_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_172F8(num * sizeof(M735_EVENT));
        if (data == NULL) {
            fprintf(M735_STDERR, "Memory allocation failure");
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

void fn_1_1FEF4(M735_VECTOR *vec, M735_EVENT *pos, s32 num, M735_EVENT *value)
{
    M735_VectorInsert(vec, pos, num, value, sizeof(M735_EVENT), 0x0FFFFFFF);
}

/* priority_queue::pop */
void fn_1_205F8(M735_EVQUEUE *queue)
{
    u8 comp = queue->comp;
    M735_EVENT *data = queue->events.data;
    fn_1_2091C(data, data + queue->events.size, &comp);
    queue->events.size--;
}

/* priority_queue::push */
void fn_1_2067C(M735_EVQUEUE *queue, M735_EVENT *event)
{
    u8 comp;
    M735_EVENT *data;
    fn_1_1FEF4(&queue->events, (M735_EVENT *)queue->events.data + queue->events.size, 1, event);
    comp = queue->comp;
    data = queue->events.data;
    fn_1_207F4(data, data + queue->events.size, &comp);
}

M735_EVQUEUE *fn_1_20710(M735_EVQUEUE *queue, u8 *comp, M735_VECTOR *src)
{
    u8 alloc;
    u8 heapComp;
    M735_EVENT *data;
    queue->events.cap = 0;
    queue->events.size = 0;
    queue->events.data = NULL;
    data = src->data;
    fn_1_1FD74(&queue->events, data, data + src->size, &alloc);
    queue->comp = *comp;
    heapComp = queue->comp;
    data = queue->events.data;
    fn_1_20A40(data, data + queue->events.size, &heapComp);
    return queue;
}

/* push_heap: the earliest time on top. */
void fn_1_207F4(M735_EVENT *first, M735_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 hole;
    s32 parent;
    M735_EVENT value;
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
void fn_1_2091C(M735_EVENT *first, M735_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    M735_EVENT value;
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
        fn_1_20BC8(first, num, 0, &value, comp);
    }
}

/* make_heap */
void fn_1_20A40(M735_EVENT *first, M735_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 parent;
    if (num < 2) {
        return;
    }
    for (parent = (num - 2) / 2;; parent--) {
        s32 child = 2 * parent + 2;
        M735_EVENT value;
        if (child == num || first[child].time > first[child - 1].time) {
            child--;
        }
        if (first[parent].time > first[child].time) {
            value = first[parent];
            first[parent] = first[child];
            fn_1_20BC8(first, num, child, &value, comp);
        }
        if (parent == 0) {
            break;
        }
    }
}

/* Sifts value down from hole. */
void fn_1_20BC8(M735_EVENT *first, s32 len, s32 hole, M735_EVENT *value, u8 *comp)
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

M735_GOBJMAN *lbl_1_bss_18;

void *lbl_1_data_1E40[4] = { NULL, NULL, fn_1_20DD4, NULL };

void *fn_1_20CB4(void *a, void *b)
{
    return b;
}

void fn_1_20CBC(char *msg)
{
    fprintf(M735_STDERR, msg);
    fn_800F6464();
}

/* ---- Event dispatcher: a receiver that passes each event on to the handlers registered for
 * its first parameter (a std::multimap<s32, handler *>). Not in m702. ---- */

/* Deletes node and everything below it. */

/* insert (equal keys allowed) */

/* CEventListener: a list node in the game object manager under its event id. */
M735_LISTENER *fn_1_20CF8(M735_LISTENER *obj, s32 eventId)
{
    fn_1_252C0(&obj->node);
    obj->vtbl = lbl_1_data_1E40;
    obj->eventId = eventId;
    fn_1_2117C(lbl_1_bss_18, obj);
    return obj;
}

M735_LISTENER *fn_1_20D7C(M735_LISTENER *obj, s16 del)
{
    if (obj) {
        fn_1_252CC(&obj->node, 0);
        if (del > 0) {
            fn_1_173F8(obj);
        }
    }
    return obj;
}

M735_LISTENER *fn_1_20DD4(M735_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_1E40;
        if (obj) {
            fn_1_252CC(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_173F8(obj);
        }
    }
    return obj;
}

M735_GOBJMAN *fn_1_20E40(M735_GOBJMAN *man)
{
    u8 comp[6];
    lbl_1_bss_18 = man;
    fn_1_22634(&man->lists, &comp[4], &comp[5]);
    fn_1_22C34(&man->pre, &comp[2], &comp[3]);
    fn_1_22C34(&man->post, &comp[0], &comp[1]);
    return man;
}

M735_TREE *fn_1_20ECC(M735_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_22674(map, map->root);
        }
        if (del > 0) {
            fn_1_173F8(map);
        }
    }
    return map;
}

/* Deletes every object still registered, then the lists and the hooks. */
M735_GOBJMAN *fn_1_20F50(M735_GOBJMAN *man, s16 del)
{
    if (man) {
        M735_TREENODE *it = man->lists.leftmost;
        M735_TREENODE *end = M735_TREE_END(&man->lists);
        while (it != end) {
            M735_LINKNODE *head = it->value;
            M735_LINKNODE *head2;
            while (!(head->next == head && head->next == head->prev)) {
                M735_LISTENER *obj = (M735_LISTENER *)head->prev;
                if (obj) {
                    ((void *(*)(M735_LISTENER *, s16))obj->vtbl[2])(obj, 1);
                }
            }
            head2 = it->value;
            if (head2) {
                fn_1_252CC(head2, 0);
                fn_1_173F8(head2);
            }
            fn_1_1CDB4(&it);
        }
        if (&man->post && &man->post && man->post.root) {
            fn_1_22674(&man->post, man->post.root);
        }
        if (&man->pre && &man->pre && man->pre.root) {
            fn_1_22674(&man->pre, man->pre.root);
        }
        if (man && man && man->lists.root) {
            fn_1_22074(&man->lists, man->lists.root);
        }
        if (man) {
            lbl_1_bss_18 = NULL;
        }
        if (del > 0) {
            fn_1_173F8(man);
        }
    }
    return man;
}

/* Adds obj to the list of its event id, making the list the first time. */
void fn_1_2117C(M735_GOBJMAN *man, M735_LISTENER *obj)
{
    M735_TREENODE *it;
    s32 id = obj->eventId;
    fn_1_21BF0(&it, &man->lists, &id);
    if (it == M735_TREE_END(&man->lists)) {
        M735_LINKNODE *head = fn_1_172F8(sizeof(M735_LINKNODE));
        M735_TREEPAIR pair;
        M735_INSRESULT result;
        if (head) {
            fn_1_252C0(head);
        }
        pair.key = obj->eventId;
        pair.value = head;
        fn_1_224E0(&result, &man->lists, &pair);
        it = result.node;
    }
    fn_1_25384(&obj->node, it->value);
}

void fn_1_21264(M735_LINKNODE *node)
{
    M735_LISTENER *obj = (M735_LISTENER *)node;
    ((void (*)(M735_LISTENER *))obj->vtbl[3])(obj);
}

/* Runs one event id: its pre hook, every object's update, its post hook. */
void fn_1_21298(M735_GOBJMAN *man, M735_TREEPAIR *pair)
{
    s32 id = pair->key;
    M735_TREENODE *it;
    if (fn_1_21850(id)) {
        fn_1_21F68(&it, &man->pre, &id);
        if (it != M735_TREE_END(&man->pre)) {
            ((void (*)(void))fn_1_21CFC(&man->pre, &id)->value)();
        }
        fn_1_230DC(pair->value, fn_1_21264);
        fn_1_21F68(&it, &man->post, &id);
        if (it != M735_TREE_END(&man->post)) {
            ((void (*)(void))fn_1_21CFC(&man->post, &id)->value)();
        }
    }
}

/* Runs every event id in order. */
void fn_1_21404(void)
{
    M735_GOBJMAN *man = lbl_1_bss_18;
    M735_TREENODE *it = man->lists.leftmost;
    M735_TREENODE *end = M735_TREE_END(&man->lists);
    while (it != end) {
        fn_1_21298(man, (M735_TREEPAIR *)&it->key);
        fn_1_1CDB4(&it);
    }
}

static inline void M735_HookSet(M735_TREE *map, s32 id, void (*func)(void))
{
    if (func == NULL) {
        fn_1_21E24(map, &id);
    }
    else {
        M735_TREENODE *it;
        fn_1_21F68(&it, map, &id);
        if (it == M735_TREE_END(map)) {
            M735_TREEPAIR pair;
            M735_INSRESULT result;
            pair.key = id;
            pair.value = func;
            fn_1_22AE0(&result, map, &pair);
        }
        else {
            fn_1_21CFC(map, &id)->value = func;
        }
    }
}

void fn_1_215B4(s32 id, void (*func)(void))
{
    M735_HookSet(&lbl_1_bss_18->pre, id, func);
}

void fn_1_216BC(s32 id, void (*func)(void))
{
    M735_HookSet(&lbl_1_bss_18->post, id, func);
}

static inline M735_LINKNODE *M735_ListGet(s32 id)
{
    M735_GOBJMAN *man = lbl_1_bss_18;
    M735_TREENODE *it;
    fn_1_21BF0(&it, &man->lists, &id);
    if (it == M735_TREE_END(&man->lists)) {
        return NULL;
    }
    return it->value;
}

M735_LINKNODE *fn_1_217C4(s32 id)
{
    return M735_ListGet(id);
}

/* Number of objects with the event id. */
s32 fn_1_21850(s32 id)
{
    M735_LINKNODE *head = M735_ListGet(id);
    M735_LINKNODE *node;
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
void fn_1_21944(s32 id, M735_VECTOR *out)
{
    M735_LINKNODE *head;
    M735_LINKNODE *node;
    out->size = 0;
    head = M735_ListGet(id);
    if (head) {
        for (node = head->next; node != head; node = node->next) {
            fn_1_7610(out, (u32 *)out->data + out->size, 1, (u32 *)&node);
        }
    }
}

M735_TREE *fn_1_21A74(M735_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_22674(map, map->root);
        }
        if (del > 0) {
            fn_1_173F8(map);
        }
    }
    return map;
}

M735_TREE *fn_1_21AF0(M735_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_22074(map, map->root);
        }
        if (del > 0) {
            fn_1_173F8(map);
        }
    }
    return map;
}

M735_TREE *fn_1_21B74(M735_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_22074(map, map->root);
        }
        if (del > 0) {
            fn_1_173F8(map);
        }
    }
    return map;
}

/* map<s32, ...>::find */
static inline void M735_MapFindS32(M735_TREENODE **result, M735_TREE *map, s32 *key)
{
    M735_TREENODE *node = map->root;
    M735_TREENODE *lower = M735_TREE_END(map);
    while (node) {
        if (!((s32)node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M735_TREE_END(map) || *key < (s32)lower->key) {
        *result = M735_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* map<s32, ...>::insert: the parent for a new key, or the node holding it. */
static inline M735_TREENODE *M735_MapInsertPosS32(M735_TREE *map, s32 key, M735_TREENODE **parentp, u8 *leftp, u8 *leftmostp)
{
    M735_TREENODE *found = NULL;
    M735_TREENODE *parent = M735_TREE_END(map);
    M735_TREENODE *node = map->root;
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

void fn_1_21BF0(M735_TREENODE **result, M735_TREE *map, s32 *key)
{
    M735_MapFindS32(result, map, key);
}

/* operator[] */
M735_TREEPAIR *fn_1_21CFC(M735_TREE *map, s32 *key)
{
    M735_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M735_TREENODE *found = M735_MapInsertPosS32(map, *key, &parent, &left, &leftmost);
    if (found == NULL) {
        M735_TREEPAIR pair;
        pair.key = *key;
        pair.value = NULL;
        return (M735_TREEPAIR *)&fn_1_22DDC(map, parent, left, leftmost, &pair)->key;
    }
    return (M735_TREEPAIR *)&found->key;
}

/* erase(key) */
u8 fn_1_21E24(M735_TREE *map, s32 *key)
{
    M735_TREENODE *it;
    M735_MapFindS32(&it, map, key);
    if (it == M735_TREE_END(map)) {
        return 0;
    }
    fn_1_22F44(map, &it);
    return 1;
}

void fn_1_21F68(M735_TREENODE **result, M735_TREE *map, s32 *key)
{
    M735_MapFindS32(result, map, key);
}

void fn_1_22074(M735_TREE *map, M735_TREENODE *node)
{
    if (node->left) {
        fn_1_22074(map, node->left);
    }
    if (node->right) {
        fn_1_22074(map, node->right);
    }
    fn_1_173F8(node);
}

void *fn_1_224D4(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_224DC(void *tree)
{
    return tree;
}

void fn_1_224E0(M735_INSRESULT *result, M735_TREE *map, M735_TREEPAIR *pair)
{
    M735_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M735_TREENODE *found = M735_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_22C74(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_22634(M735_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M735_TREE_END(map);
}

void fn_1_22674(M735_TREE *map, M735_TREENODE *node)
{
    if (node->left) {
        fn_1_22674(map, node->left);
    }
    if (node->right) {
        fn_1_22674(map, node->right);
    }
    fn_1_173F8(node);
}

void *fn_1_22AD4(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_22ADC(void *tree)
{
    return tree;
}

void fn_1_22AE0(M735_INSRESULT *result, M735_TREE *map, M735_TREEPAIR *pair)
{
    M735_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M735_TREENODE *found = M735_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_22DDC(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_22C34(M735_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M735_TREE_END(map);
}

static inline M735_TREENODE *M735_MapNodeNew(M735_TREE *map, M735_TREENODE *parent, u8 left, u8 leftmost, M735_TREEPAIR *pair)
{
    M735_TREENODE *node;
    if (map->size > (u32)-2) {
        fprintf(M735_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_172F8(sizeof(M735_TREENODE));
    if (node == NULL) {
        fprintf(M735_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M735_TreeLink(&map->size, &map->root, &map->leftmost, parent, left, leftmost, node);
    return node;
}

M735_TREENODE *fn_1_22C74(M735_TREE *map, M735_TREENODE *parent, u8 left, u8 leftmost, M735_TREEPAIR *pair)
{
    return M735_MapNodeNew(map, parent, left, leftmost, pair);
}

M735_TREENODE *fn_1_22DDC(M735_TREE *map, M735_TREENODE *parent, u8 left, u8 leftmost, M735_TREEPAIR *pair)
{
    return M735_MapNodeNew(map, parent, left, leftmost, pair);
}

/* erase(iterator) */
void fn_1_22F44(M735_TREE *map, M735_TREENODE **it)
{
    M735_TREENODE *node = *it;
    if (*it == map->leftmost) {
        *it = M735_TreeNext(*it);
        map->leftmost = *it;
    }
    fn_1_1EAFC(node, map->root);
    fn_1_173F8(node);
    map->size--;
}

void *fn_1_23080(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_18 = NULL;
        if (del > 0) {
            fn_1_173F8(obj);
        }
    }
    return obj;
}

/* Calls func on every node; each node is moved back to the list first, so func may unlink it. */
void fn_1_230DC(M735_LINKNODE *list, void (*func)(M735_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M735_LINKNODE tmp;
        fn_1_252C0(&tmp);
        fn_1_253B4(list, &tmp);
        while (!(tmp.next == &tmp && tmp.next == tmp.prev)) {
            M735_LINKNODE *node = tmp.next;
            fn_1_25330(node);
            fn_1_25384(node, list);
            func(node);
        }
        fn_1_252CC(&tmp, 0);
    }
}

M735_LINKNODE *fn_1_231CC(M735_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_252CC(node, 0);
        if (del > 0) {
            fn_1_173F8(node);
        }
    }
    return node;
}

void fn_1_23224(void *alloc) { }
void fn_1_23228(void *alloc) { }
void fn_1_2322C(void *alloc) { }
void fn_1_23230(void *alloc) { }

void fn_1_23234(void *alloc, void *ptr)
{
    fn_1_173F8(ptr);
}

void fn_1_2325C(void *alloc) { }

void fn_1_23260(void *alloc, void *ptr)
{
    fn_1_173F8(ptr);
}

void fn_1_23288(void *alloc) { }

M735_HOOKOBJ *fn_1_232E0(M735_HOOKOBJ *obj, s16 del);
void *lbl_1_data_1EB8[4] = { NULL, NULL, fn_1_232E0, NULL };

/* from m777DLL/lib:fn_1_1AAE0 */
M735_HOOKOBJ *fn_1_2328C(M735_HOOKOBJ *obj)
{
    fn_1_26CF0(&obj->model, fn_1_23354);
    obj->vtbl = lbl_1_data_1EB8;
    fn_1_275F8(&obj->model, obj);
    return obj;
}

/* from m777DLL/lib:fn_1_1AB34 */
M735_HOOKOBJ *fn_1_232E0(M735_HOOKOBJ *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_1EB8;
        if (obj && obj) {
            fn_1_27070(&obj->model, -1);
        }
        if (del > 0) {
            fn_1_173F8(obj);
        }
    }
    return obj;
}

/* from m777DLL/lib:fn_1_1ABA8 */
void fn_1_23354(HU3D_MODEL *model, Mtx *mtx)
{
    M735_HOOKOBJ *obj = model->hookData;
    ((void (*)(M735_HOOKOBJ *, Mtx *))obj->vtbl[3])(obj, mtx);
}

/* ---- camera layer hooks: map<u32 cam, map<u32 layer, list<M735_CAMHOOK *> *> *> ---- */

M735_TREE *lbl_1_bss_14C;
extern u8 lbl_1_bss_198;

M735_TREE *fn_1_23AF4(M735_TREE *mgr);
M735_TREE *fn_1_23BCC(M735_TREE *mgr, s16 del);
void fn_1_234B4(M735_TREE *mgr, s32 cam, s32 layer, M735_CAMHOOK *hook);
void fn_1_23700(s16 layer);
void fn_1_23870(M735_TREE *mgr);
void fn_1_23954(M735_TREE *layers, s32 camBit);
void fn_1_23A58(M735_HOOKLIST *list);
M735_HLNODE **fn_1_23D00(M735_HLNODE **result, M735_HOOKLIST *list, M735_HLNODE **first, M735_HLNODE **last);
void fn_1_23DDC(M735_HLNODE **result, M735_HOOKLIST *list, M735_HLNODE **pos, M735_CAMHOOK **hook);
M735_HOOKLIST *fn_1_23F50(M735_HOOKLIST *list);
void fn_1_2407C(M735_TREENODE **result, M735_TREE *tree, u32 *key);
void fn_1_24188(M735_TREENODE **result, M735_TREE *tree, u32 *key);
void fn_1_24294(M735_TREE *tree, M735_TREENODE *node);
void *fn_1_246F4(M735_TREE *tree);
void *fn_1_246FC(M735_TREE *tree);
void fn_1_24700(M735_INSRESULT *result, M735_TREE *map, M735_TREEPAIR *pair);
M735_TREE *fn_1_24854(M735_TREE *tree, u8 *comp, u8 *alloc);
void fn_1_24894(M735_TREE *tree, M735_TREENODE *node);
void *fn_1_24CF4(M735_TREE *tree);
void *fn_1_24CFC(M735_TREE *tree);
void fn_1_24D00(M735_INSRESULT *result, M735_TREE *map, M735_TREEPAIR *pair);
M735_TREE *fn_1_24E54(M735_TREE *tree, u8 *comp, u8 *alloc);
M735_TREENODE *fn_1_24E94(M735_TREE *tree, M735_TREENODE *parent, u8 left, u8 leftmost, M735_TREEPAIR *pair);
M735_TREENODE *fn_1_24FFC(M735_TREE *tree, M735_TREENODE *parent, u8 left, u8 leftmost, M735_TREEPAIR *pair);
void fn_1_25268(void *alloc, M735_TREENODE *node, s32 num);
void fn_1_25290(void *alloc, u32 *key);
void fn_1_25294(void *alloc, M735_TREENODE *node, s32 num);
void fn_1_252BC(void *alloc, u32 *key);

/* Makes the hook manager (lbl_1_bss_14C). */
void fn_1_23398(void)
{
    M735_TREE *mgr = fn_1_172F8(sizeof(M735_TREE));

    if (mgr) {
        mgr = fn_1_23AF4(mgr);
    }
}

void fn_1_233DC(void)
{
    fn_1_23BCC(lbl_1_bss_14C, 1);
}

/* Draws func(cam, layer, data) on camera cam's layer. */
void fn_1_23418(s32 cam, s32 layer, void (*func)(s16 cam, s16 layer, void *data), void *data)
{
    M735_CAMHOOK *hook;

    Hu3DCameraLayerHookSet(1 << cam, layer, fn_1_23700);
    hook = fn_1_172F8(sizeof(M735_CAMHOOK));
    hook->func = func;
    hook->data = data;
    fn_1_234B4(lbl_1_bss_14C, cam, layer, hook);
}

/* Adds hook to the list of the camera's layer, making the map and the list when missing. */
void fn_1_234B4(M735_TREE *mgr, s32 cam, s32 layer, M735_CAMHOOK *hook)
{
    M735_TREENODE *it;
    M735_TREE *layers;
    M735_HOOKLIST *list;
    M735_HLNODE *end;
    M735_HLNODE *result;
    M735_TREEPAIR pair;
    M735_INSRESULT res;
    u8 comp;
    u8 alloc;

    fn_1_2407C(&it, mgr, (u32 *)&cam);
    if (it == M735_TREE_END(mgr)) {
        layers = fn_1_172F8(sizeof(M735_TREE));
        if (layers) {
            layers = fn_1_24E54(layers, &comp, &alloc);
        }
        pair.key = cam;
        pair.value = layers;
        fn_1_24700(&res, mgr, &pair);
    }
    else {
        layers = it->value;
    }
    fn_1_24188(&it, layers, (u32 *)&layer);
    if (it == M735_TREE_END(layers)) {
        list = fn_1_172F8(sizeof(M735_HOOKLIST));
        if (list) {
            list = fn_1_23F50(list);
        }
        pair.key = layer;
        pair.value = list;
        fn_1_24D00(&res, layers, &pair);
    }
    else {
        list = it->value;
    }
    end = &list->head;
    fn_1_23DDC(&result, list, &end, &hook);
}

M735_HOOKLIST *fn_1_23670(M735_HOOKLIST *list, s16 del)
{
    M735_HLNODE *first;
    M735_HLNODE *last;
    M735_HLNODE *result;

    if (list) {
        if (list) {
            last = &list->head;
            first = list->head.next;
            fn_1_23D00(&result, list, &first, &last);
        }
        if (del > 0) {
            fn_1_173F8(list);
        }
    }
    return list;
}

/* The camera layer hook: runs every hook of the current camera's layer. */
void fn_1_23700(s16 layer)
{
    M735_TREE *mgr = lbl_1_bss_14C;
    M735_TREENODE *it;
    M735_TREE *layers;
    M735_HOOKLIST *list;
    M735_HLNODE *node;
    M735_HLNODE *end;
    M735_CAMHOOK *hook;
    u32 key;

    key = Hu3DCameraNo;
    fn_1_2407C(&it, mgr, &key);
    if (it == M735_TREE_END(mgr)) {
        return;
    }
    layers = it->value;
    key = layer;
    fn_1_24188(&it, layers, &key);
    if (it == M735_TREE_END(layers)) {
        return;
    }
    list = it->value;
    node = list->head.next;
    end = &list->head;
    while (node != end) {
        hook = ((M735_HOOKNODE *)node)->hook;
        hook->func(Hu3DCameraNo, layer, hook->data);
        node = node->next;
    }
}

/* Takes every camera's layer hooks down and frees the maps. */
void fn_1_23870(M735_TREE *mgr)
{
    M735_TREENODE *it = mgr->leftmost;
    M735_TREENODE *end = M735_TREE_END(mgr);
    M735_TREE *layers;

    while (it != end) {
        fn_1_23954(it->value, 1 << it->key);
        layers = it->value;
        if (layers) {
            if (layers && layers->root) {
                fn_1_24894(layers, layers->root);
            }
            fn_1_173F8(layers);
        }
        fn_1_1CDB4(&it);
    }
}

/* Frees every layer's hooks and list and resets the camera's layer hooks. */
void fn_1_23954(M735_TREE *layers, s32 camBit)
{
    M735_TREENODE *it = layers->leftmost;
    M735_TREENODE *end = M735_TREE_END(layers);
    M735_HOOKLIST *list;
    M735_HLNODE *first;
    M735_HLNODE *last;
    M735_HLNODE *result;

    while (it != end) {
        fn_1_23A58(it->value);
        list = it->value;
        if (list) {
            if (list && list) {
                last = &list->head;
                first = list->head.next;
                fn_1_23D00(&result, list, &first, &last);
            }
            fn_1_173F8(list);
        }
        Hu3DCameraLayerHookReset(camBit, it->key);
        fn_1_1CDB4(&it);
    }
}

/* Frees the hooks of a list. */
void fn_1_23A58(M735_HOOKLIST *list)
{
    M735_HLNODE *node = list->head.next;
    M735_HLNODE *end = &list->head;

    while (node != end) {
        fn_1_173F8(((M735_HOOKNODE *)node)->hook);
        node = node->next;
    }
}

M735_TREE *fn_1_23AF4(M735_TREE *mgr)
{
    u8 comp;
    u8 alloc;

    lbl_1_bss_14C = mgr;
    fn_1_24854(mgr, &comp, &alloc);
    return mgr;
}

M735_TREE *fn_1_23B48(M735_TREE *tree, s16 del)
{
    if (tree) {
        if (tree && tree->root) {
            fn_1_24294(tree, tree->root);
        }
        if (del > 0) {
            fn_1_173F8(tree);
        }
    }
    return tree;
}

M735_TREE *fn_1_23BCC(M735_TREE *mgr, s16 del)
{
    if (mgr) {
        fn_1_23870(mgr);
        if (mgr && mgr && mgr->root) {
            fn_1_24294(mgr, mgr->root);
        }
        if (mgr) {
            lbl_1_bss_14C = NULL;
        }
        if (del > 0) {
            fn_1_173F8(mgr);
        }
    }
    return mgr;
}

M735_HOOKLIST *fn_1_23C78(M735_HOOKLIST *list, s16 del)
{
    M735_HLNODE *first;
    M735_HLNODE *last;
    M735_HLNODE *result;

    if (list) {
        last = &list->head;
        first = list->head.next;
        fn_1_23D00(&result, list, &first, &last);
        if (del > 0) {
            fn_1_173F8(list);
        }
    }
    return list;
}

/* list::erase(first, last) */
M735_HLNODE **fn_1_23D00(M735_HLNODE **result, M735_HOOKLIST *list, M735_HLNODE **first, M735_HLNODE **last)
{
    M735_HLNODE *tail;
    M735_HLNODE *head;
    M735_HLNODE *node;

    if (*first == *last) {
        *result = *last;
        return result;
    }
    tail = (*last)->prev;
    head = *first;
    head->prev->next = tail->next;
    tail->next->prev = head->prev;
    while (*first != *last) {
        node = *first;
        *first = node->next;
        fn_1_173F8(node);
        list->size--;
    }
    *result = *last;
    return result;
}

/* list::insert(pos, hook) */
void fn_1_23DDC(M735_HLNODE **result, M735_HOOKLIST *list, M735_HLNODE **pos, M735_CAMHOOK **hook)
{
    u8 alloc = lbl_1_bss_198;
    M735_HOOKNODE *node = fn_1_172F8(sizeof(M735_HOOKNODE));
    M735_HLNODE *at;

    if (node == NULL) {
        fprintf(M735_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->hook) {
        node->hook = *hook;
    }
    at = *pos;
    at->prev->next = &node->link;
    node->link.prev = at->prev;
    at->prev = &node->link;
    node->link.next = at;
    list->size++;
    *result = &node->link;
}

M735_HOOKLIST *fn_1_23F50(M735_HOOKLIST *list)
{
    list->size = 0;
    list->head.next = &list->head;
    list->head.prev = &list->head;
    return list;
}

M735_TREE *fn_1_23F84(M735_TREE *tree, s16 del)
{
    if (tree) {
        if (tree->root) {
            fn_1_24894(tree, tree->root);
        }
        if (del > 0) {
            fn_1_173F8(tree);
        }
    }
    return tree;
}

M735_TREE *fn_1_24000(M735_TREE *tree, s16 del)
{
    if (tree) {
        if (tree->root) {
            fn_1_24294(tree, tree->root);
        }
        if (del > 0) {
            fn_1_173F8(tree);
        }
    }
    return tree;
}

/* map::find (the camera map) */
void fn_1_2407C(M735_TREENODE **result, M735_TREE *tree, u32 *key)
{
    M735_TREENODE *node = tree->root;
    M735_TREENODE *lower = M735_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M735_TREE_END(tree) || *key < lower->key) {
        *result = M735_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

/* map::find (a camera's layer map) */
void fn_1_24188(M735_TREENODE **result, M735_TREE *tree, u32 *key)
{
    M735_TREENODE *node = tree->root;
    M735_TREENODE *lower = M735_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M735_TREE_END(tree) || *key < lower->key) {
        *result = M735_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

/* Destroys a subtree of the camera map (the target inlines two levels of the recursion). */
void fn_1_24294(M735_TREE *tree, M735_TREENODE *node)
{
    if (node->left) {
        fn_1_24294(tree, node->left);
    }
    if (node->right) {
        fn_1_24294(tree, node->right);
    }
    fn_1_25290(fn_1_246FC(tree), &node->key);
    fn_1_25268(fn_1_246F4(tree), node, 1);
}

void *fn_1_246F4(M735_TREE *tree)
{
    return &tree->root;
}

void *fn_1_246FC(M735_TREE *tree)
{
    return tree;
}

/* map::insert(pair) (the camera map) */
void fn_1_24700(M735_INSRESULT *result, M735_TREE *map, M735_TREEPAIR *pair)
{
    M735_TREENODE *found = NULL;
    M735_TREENODE *parent = M735_TREE_END(map);
    M735_TREENODE *node = map->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    while (node) {
        parent = node;
        if (pair->key < node->key) {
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
    if (found == NULL || found->key < pair->key) {
        result->node = fn_1_24E94(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

M735_TREE *fn_1_24854(M735_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M735_TREE_END(tree);
    return tree;
}

/* Destroys a subtree of a layer map. */
void fn_1_24894(M735_TREE *tree, M735_TREENODE *node)
{
    if (node->left) {
        fn_1_24894(tree, node->left);
    }
    if (node->right) {
        fn_1_24894(tree, node->right);
    }
    fn_1_252BC(fn_1_24CFC(tree), &node->key);
    fn_1_25294(fn_1_24CF4(tree), node, 1);
}

void *fn_1_24CF4(M735_TREE *tree)
{
    return &tree->root;
}

void *fn_1_24CFC(M735_TREE *tree)
{
    return tree;
}

/* map::insert(pair) (a layer map) */
void fn_1_24D00(M735_INSRESULT *result, M735_TREE *map, M735_TREEPAIR *pair)
{
    M735_TREENODE *found = NULL;
    M735_TREENODE *parent = M735_TREE_END(map);
    M735_TREENODE *node = map->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    while (node) {
        parent = node;
        if (pair->key < node->key) {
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
    if (found == NULL || found->key < pair->key) {
        result->node = fn_1_24FFC(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

M735_TREE *fn_1_24E54(M735_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M735_TREE_END(tree);
    return tree;
}

static inline M735_TREENODE *M735_HookTreeInsert(M735_TREE *tree, M735_TREENODE *parent, u8 left, u8 leftmost, M735_TREEPAIR *pair)
{
    M735_TREENODE *node;
    if (tree->size > (u32)-2) {
        fprintf(M735_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_172F8(sizeof(M735_TREENODE));
    if (node == NULL) {
        fprintf(M735_STDERR, "Memory allocation failure");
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
    fn_1_16978(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

M735_TREENODE *fn_1_24E94(M735_TREE *tree, M735_TREENODE *parent, u8 left, u8 leftmost, M735_TREEPAIR *pair)
{
    return M735_HookTreeInsert(tree, parent, left, leftmost, pair);
}

M735_TREENODE *fn_1_24FFC(M735_TREE *tree, M735_TREENODE *parent, u8 left, u8 leftmost, M735_TREEPAIR *pair)
{
    return M735_HookTreeInsert(tree, parent, left, leftmost, pair);
}

M735_TREE *fn_1_25164(M735_TREE *mgr, s16 del)
{
    if (mgr) {
        lbl_1_bss_14C = NULL;
        if (del > 0) {
            fn_1_173F8(mgr);
        }
    }
    return mgr;
}

M735_PTROWNER *fn_1_251C0(M735_PTROWNER *owner, s16 del)
{
    if (owner) {
        if (owner->ptr) {
            fn_1_173F8(owner->ptr);
        }
        if (del > 0) {
            fn_1_173F8(owner);
        }
    }
    return owner;
}

void fn_1_25258(void *alloc) { }

void fn_1_2525C(void *alloc) { }

void fn_1_25260(void *alloc) { }

void fn_1_25264(void *alloc) { }

void fn_1_25268(void *alloc, M735_TREENODE *node, s32 num)
{
    fn_1_173F8(node);
}

void fn_1_25290(void *alloc, u32 *key) { }

void fn_1_25294(void *alloc, M735_TREENODE *node, s32 num)
{
    fn_1_173F8(node);
}

void fn_1_252BC(void *alloc, u32 *key) { }

void fn_1_252C0(M735_LINKNODE *node)
{
    node->next = node;
    node->prev = node;
}

M735_LINKNODE *fn_1_252CC(M735_LINKNODE *node, s16 del)
{
    if (node) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        if (del > 0) {
            fn_1_173F8(node);
        }
    }
    return node;
}

void fn_1_25330(M735_LINKNODE *node)
{
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = node;
    node->prev = node;
}

/* Links node right after head. */
void fn_1_25354(M735_LINKNODE *node, M735_LINKNODE *head)
{
    node->prev = head;
    node->next = head->next;
    head->next->prev = node;
    head->next = node;
}

/* Links node right before head (the end of the list). */
void fn_1_25384(M735_LINKNODE *node, M735_LINKNODE *head)
{
    node->next = head;
    node->prev = head->prev;
    head->prev->next = node;
    head->prev = node;
}

/* Moves every node of src to the end of dst. */
void fn_1_253B4(M735_LINKNODE *src, M735_LINKNODE *dst)
{
    if (!(src->next == src && src->next == src->prev)) {
        M735_LINKNODE *first = src->next;
        M735_LINKNODE *last = src->prev;
        src->next = src;
        src->prev = src;
        first->prev = dst->prev;
        last->next = dst;
        dst->prev->next = first;
        dst->prev = last;
    }
}

/* list::sort(comp) */
void fn_1_2543C(M735_LINKNODE *list, u8 (*comp)(M735_LINKNODE *, M735_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M735_LINKNODE *node;
        M735_LINKNODE *prev;
        list->prev->next = NULL;
        node = fn_1_254F4(comp, list->next);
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
M735_LINKNODE *fn_1_254F4(u8 (*comp)(M735_LINKNODE *, M735_LINKNODE *), M735_LINKNODE *list)
{
    M735_LINKNODE *second;
    if (list == NULL) {
        return NULL;
    }
    if (list->next == NULL) {
        return list;
    }
    second = fn_1_25B9C(&list);
    list = fn_1_254F4(comp, list);
    second = fn_1_254F4(comp, second);
    return fn_1_25BF0(comp, list, second);
}

/* Splits the chain in half and returns the second half. */
M735_LINKNODE *fn_1_25B9C(M735_LINKNODE **list)
{
    M735_LINKNODE *fast = *list;
    M735_LINKNODE *second;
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

M735_LINKNODE *fn_1_25BF0(u8 (*comp)(M735_LINKNODE *, M735_LINKNODE *), M735_LINKNODE *a, M735_LINKNODE *b)
{
    M735_LINKNODE head;
    M735_LINKNODE *tail = &head;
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

/* The listener list (from m741/m731): every listener, run per channel. */
M735_DTORLINK lbl_1_bss_1A0;
M735_LINKNODE lbl_1_bss_1AC;
s32 lbl_1_bss_1B4;

static inline M735_LISTENER *M735_ListFirst(void)
{
    M735_LINKNODE *node = lbl_1_bss_1AC.prev;
    M735_LINKNODE *n = node;
    return (M735_LISTENER *)n;
}

/* from m741DLL lib fn_1_1DFD0 */
void fn_1_25C9C(s32 ch)
{
    M735_LISTENER *it = M735_ListFirst();
    M735_LINKNODE *end = &lbl_1_bss_1AC;

    lbl_1_bss_1B4 = ch;
    while ((M735_LINKNODE *)it != end) {
        it->eventId |= 1 << ch;
        ((void (*)(M735_LISTENER *, s32))it->vtbl[3])(it, ch);
        {
            M735_LINKNODE *next = it->node.prev;
            it = (M735_LISTENER *)next;
        }
    }
}

/* from m741DLL lib fn_1_1E068 */
BOOL fn_1_25D34(void)
{
    M735_LISTENER *it = M735_ListFirst();
    M735_LINKNODE *end = &lbl_1_bss_1AC;

    while ((M735_LINKNODE *)it != end) {
        s32 ch = lbl_1_bss_1B4;
        if (it->eventId & (1 << ch)) {
            return FALSE;
        }
        {
            M735_LINKNODE *next = it->node.prev;
            it = (M735_LISTENER *)next;
        }
    }
    return TRUE;
}

/* from m741DLL lib fn_1_1E0F4 */
void fn_1_25DC0(void)
{
    M735_LISTENER *it = M735_ListFirst();
    M735_LINKNODE *end = &lbl_1_bss_1AC;

    while ((M735_LINKNODE *)it != end) {
        ((void (*)(M735_LISTENER *))it->vtbl[4])(it);
        {
            M735_LINKNODE *next = it->node.prev;
            it = (M735_LISTENER *)next;
        }
    }
}

/* from m741DLL lib fn_1_1E164 */
void fn_1_25E30(void)
{
    while (!(lbl_1_bss_1AC.prev == &lbl_1_bss_1AC && lbl_1_bss_1AC.prev == lbl_1_bss_1AC.next)) {
        M735_LINKNODE *node = lbl_1_bss_1AC.next;
        M735_LISTENER *last = (M735_LISTENER *)node;
        if (last) {
            last = ((M735_LISTENER * (*)(M735_LISTENER *, s16)) last->vtbl[2])(last, 1);
        }
    }
}

/* from m741DLL lib fn_1_1E22C */
s32 fn_1_25EF8(void)
{
    return lbl_1_bss_1B4;
}

/* from m731DLL lib fn_1_1F8B0 */
void fn_1_25F08(void)
{
    M735_LINKNODE *head = &lbl_1_bss_1AC;
    fn_1_252C0(head);
    fn_1_17128(head, (void (*)(void *, s32))fn_1_25F60, &lbl_1_bss_1A0);
}

/* The listener list head's destructor (registered by fn_1_25F08). */
M735_LINKNODE *fn_1_25F60(M735_LINKNODE *head, s16 del)
{
    if (head) {
        fn_1_252CC(head, 0);
        if (del > 0) {
            fn_1_173F8(head);
        }
    }
    return head;
}

/* ---- minigame_core.cpp ---- */

M735_MGCORE *lbl_1_bss_68;
u8 lbl_1_bss_1C4;
u8 lbl_1_bss_1C5;
s32 lbl_1_bss_1BC;

void *lbl_1_data_1F08[6] = { NULL, NULL, fn_1_2603C, NULL, fn_1_26AF0, NULL };

#define M735_GW_MGNO (*(u16 *)((u8 *)&GwSystem + 0x40))

M735_MGCORE *fn_1_25FB8(M735_MGCORE *core)
{
    s32 i;
    lbl_1_bss_68 = core;
    core->vtbl = lbl_1_data_1F08;
    core->timer = 0;
    core->retVal = 1;
    fn_1_2BD78();
    for (i = 0; i < 8; i++) {
        core->players[i] = -1;
    }
    return core;
}

/* On a minigame that is not a 1-player one, the players listed as winners get unk32 = 10. */
M735_MGCORE *fn_1_2603C(M735_MGCORE *core, s16 del)
{
    if (core) {
        core->vtbl = lbl_1_data_1F08;
        if (MgDataTbl[M735_GW_MGNO].type != 3) {
            M735_MGCORE *cur = lbl_1_bss_68;
            s32 i;
            for (i = 0; i < 8; i++) {
                s32 player = cur->players[i];
                if (player >= 0 && !_CheckFlag(0x10010)) {
                    GwPlayer[player].unk32 = 10;
                }
            }
        }
        if (core) {
            lbl_1_bss_68 = NULL;
        }
        if (del > 0) {
            fn_1_173F8(core);
        }
    }
    return core;
}

void fn_1_26144(M735_MGCORE *core, s32 objMax, s32 prio)
{
    OMOBJMAN *objman = omInitObjMan(objMax, prio);
    omGameSysInit(objman);
    ((void (*)(M735_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_26244);
}

void fn_1_261C8(M735_MGCORE *core)
{
    OMOBJMAN *objman = MgActorObjectSetup();
    ((void (*)(M735_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_26244);
}

/* Leave the music playing on exit. */
void fn_1_26230(void)
{
    lbl_1_bss_1C5 = 1;
}

void fn_1_26244(OMOBJ *obj)
{
    if (omSysExitReq && !WipeCheckEnd()) {
        fn_1_26900();
        if (!lbl_1_bss_1C5) {
            HuAudFadeOut(1000);
        }
        obj->objFunc = fn_1_26354;
    }
    else {
        fn_1_262E8(lbl_1_bss_68);
    }
}

static inline u8 M735_CoreUpdate(M735_MGCORE *core)
{
    u8 done;
    ((void (*)(M735_MGCORE *))core->vtbl[4])(core);
    done = FALSE;
    if (core->timer > 0 && --core->timer == 0) {
        done = TRUE;
    }
    return done;
}

u8 fn_1_262E8(M735_MGCORE *core)
{
    return M735_CoreUpdate(core);
}

void fn_1_26354(OMOBJ *obj)
{
    M735_MGCORE *core = lbl_1_bss_68;
    if (WipeCheckEnd()) {
        M735_CoreUpdate(core);
    }
    else {
        s32 ret;
        ((void (*)(M735_MGCORE *))core->vtbl[5])(core);
        if (core) {
            ((void *(*)(M735_MGCORE *, s16))core->vtbl[2])(core, 1);
        }
        CharModelKill(-1);
        if (!lbl_1_bss_1C4) {
            ret = 1;
        }
        else {
            ret = core->retVal;
        }
        omOvlReturnEx(ret, 1);
    }
}

/* Adds a winner. */
void fn_1_26450(s32 player)
{
    s32 *players = lbl_1_bss_68->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (players[i] < 0) {
            players[i] = player;
            break;
        }
    }
}

BOOL fn_1_264C4(s32 player)
{
    s32 *players = lbl_1_bss_68->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (player == players[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_26538(void)
{
    M735_MGCORE *core = lbl_1_bss_68;
    core->gmesId = GMesCreate(2, 0);
}

void fn_1_26598(void)
{
    M735_MGCORE *core = lbl_1_bss_68;
    core->gmesId = GMesCreate(2, 1);
}

u8 fn_1_265F8(void)
{
    M735_MGCORE *core = lbl_1_bss_68;
    u8 done = FALSE;
    if (!GMesStatGet(-1) && core->timer == 0) {
        done = TRUE;
    }
    return done;
}

/* Shows the winners, sorted by team then by player. */
void fn_1_26674(void)
{
    M735_MGCORE *core = lbl_1_bss_68;
    s32 *players;
    s32 num;
    s32 i;
    s32 j;
    s32 charNo[8];
    core->timer = lbl_1_bss_1BC;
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

void fn_1_26854(s32 mes)
{
    if (!_CheckFlag(0x10010)) {
        M735_MGCORE *core = lbl_1_bss_68;
        core->gmesId = GMesCreate(14, mes);
        HuAudJinglePlay(0x67);
    }
}

void fn_1_268D4(void)
{
    WipeCreate(1, 5, 60);
}

void fn_1_26900(void)
{
    WipeCreate(2, 0, 60);
}

void fn_1_2692C(void)
{
    lbl_1_bss_1C4 = 1;
    omSysExitReq = 1;
}

void fn_1_26950(void) { }

/* Fades out to black and waits on the thread. */
void fn_1_26954(M735_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0, 60);
    while (WipeCheckEnd()) {
        fn_1_2BF4C(thread, 0);
    }
}

void fn_1_269B4(M735_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(1, 5, 60);
    while (WipeCheckEnd()) {
        fn_1_2BF4C(thread, 0);
    }
}

void *fn_1_26A14(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_68 = NULL;
        if (del > 0) {
            fn_1_173F8(obj);
        }
    }
    return obj;
}

s32 lbl_1_bss_1B8;
s32 lbl_1_bss_1C0;

void fn_1_26A70(void)
{
    lbl_1_bss_1B8 = fn_1_30F4(2);
    lbl_1_bss_1BC = fn_1_2B98(3.5);
    lbl_1_bss_1C0 = fn_1_2B98(3.5);
}

void fn_1_26AF0(M735_MGCORE *core) { }

u8 lbl_1_bss_1C8;
u8 lbl_1_bss_1C9;

/* Applies the global model attributes (no shadow, no fog) to a new model. */
static inline void M735_ModelAttrInit(M735_MODEL *model)
{
    if (lbl_1_bss_1C8) {
        fn_1_270B8(model, 0x4000);
    }
    if (lbl_1_bss_1C9) {
        fn_1_270B8(model, 0x40000040);
        fn_1_270B8(model, 0x40000001);
    }
}

void fn_1_26AF4(M735_MODEL *model)
{
    M735_ModelAttrInit(model);
}

M735_MODEL *fn_1_26B70(M735_MODEL *model, void *data)
{
    model->id = Hu3DModelCreate(data);
    M735_ModelAttrInit(model);
    return model;
}

M735_MODEL *fn_1_26C0C(M735_MODEL *model, u32 dataNum)
{
    model->id = -1;
    fn_1_26C50(model, dataNum);
    return model;
}

void fn_1_26C50(M735_MODEL *model, u32 dataNum)
{
    fn_1_27070(model, Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, 2)));
    M735_ModelAttrInit(model);
}

M735_MODEL *fn_1_26CF0(M735_MODEL *model, HU3D_MODEL_HOOK func)
{
    model->id = Hu3DHookFuncCreate(func);
    M735_ModelAttrInit(model);
    return model;
}

/* Character model flag by model type. */
s32 fn_1_26D8C(s32 type)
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

M735_MODEL *fn_1_26DF8(M735_MODEL *model, s32 charNo, s32 type)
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
    M735_ModelAttrInit(model);
    return model;
}

M735_MODEL *fn_1_26F0C(M735_MODEL *model, M735_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M735_ModelAttrInit(model);
    return model;
}

M735_MODEL *fn_1_26FBC(M735_MODEL *model, M735_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M735_ModelAttrInit(model);
    return model;
}

void fn_1_27070(M735_MODEL *model, s16 id)
{
    if (model->id >= 0) {
        Hu3DModelKill(model->id);
    }
    model->id = id;
}

void fn_1_270B8(M735_MODEL *model, u32 attr)
{
    Hu3DModelAttrSet(model->id, attr);
}

void fn_1_270F0(M735_MODEL *model, u32 attr)
{
    Hu3DModelAttrReset(model->id, attr);
}

u32 fn_1_27128(M735_MODEL *model)
{
    return Hu3DModelAttrGet(model->id);
}

void fn_1_2715C(M735_MODEL *model, M735_XFORMOBJ *obj)
{
    s16 id = model->id;
    Hu3DModelPosSet(id, obj->pos.x, obj->pos.y, obj->pos.z);
    Hu3DModelRotSet(id, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(id, obj->scale.x, obj->scale.y, obj->scale.z);
}

void fn_1_271D8(M735_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosSet(model->id, pos->x, pos->y, pos->z);
}

void fn_1_27220(M735_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosGet(model->id, pos);
}

void fn_1_27268(M735_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotSet(model->id, rot->x, rot->y, rot->z);
}

void fn_1_272B0(M735_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotGet(model->id, rot);
}

void fn_1_272F8(M735_MODEL *model, float rotY)
{
    Hu3DModelRotSet(model->id, 0.0f, rotY, 0.0f);
}

float fn_1_27348(M735_MODEL *model)
{
    HuVecF rot;
    Hu3DModelRotGet(model->id, &rot);
    return rot.y;
}

void fn_1_27384(M735_MODEL *model, HuVecF *scale)
{
    Hu3DModelScaleSet(model->id, scale->x, scale->y, scale->z);
}

void fn_1_273CC(M735_MODEL *model, float scale)
{
    Hu3DModelScaleSet(model->id, scale, scale, scale);
}

void fn_1_27414(M735_MODEL *model, float tpLvl)
{
    Hu3DModelTPLvlSet(model->id, tpLvl);
}

void fn_1_2744C(M735_MODEL *model, s16 layer)
{
    Hu3DModelLayerSet(model->id, layer);
}

void fn_1_27484(M735_MODEL *model, u16 camBit)
{
    Hu3DModelCameraSet(model->id, camBit);
}

u8 fn_1_274BC(M735_MODEL *model, u16 camBit)
{
    return Hu3DModelCameraInfoSet(model->id, camBit) != 0;
}

s16 fn_1_27508(M735_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color)
{
    s16 lightId = Hu3DModelLightIdGet(model->id, objName);
    return Hu3DGLightParamGet(lightId, pos, dir, color);
}

void fn_1_27570(M735_MODEL *model, u8 dynamic)
{
    Hu3DModelLightInfoSet(model->id, !dynamic);
}

void fn_1_275B4(M735_MODEL *model, HuVecF *amb)
{
    HU3D_MODEL *data = &Hu3DData[model->id];
    data->ambR = amb->x;
    data->ambG = amb->y;
    data->ambB = amb->z;
}

void fn_1_275F8(M735_MODEL *model, void *hookData)
{
    Hu3DData[model->id].hookData = hookData;
}

MtxPtr fn_1_27618(M735_MODEL *model)
{
    return Hu3DData[model->id].mtx;
}

void fn_1_27638(M735_MODEL *model, Mtx mtx)
{
    MtxPtr src = Hu3DData[model->id].mtx;
    PSMTXCopy(mtx, src);
}

void fn_1_276A0(M735_MODEL *model, char *objName, Mtx mtx)
{
    Hu3DModelObjMtxGet(model->id, objName, mtx);
}

HSF_OBJECT *fn_1_276E4(M735_MODEL *model, char *objName)
{
    return Hu3DModelObjPtrGet(model->id, objName);
}

static inline void M735_ModelObjNames(M735_MODEL *model, M735_VECTOR *out)
{
    out->size = 0;
    if (model->id >= 0) {
        HSF_DATA *hsf = Hu3DData[model->id].hsf;
        HSF_OBJECT *obj = hsf->object;
        s32 i;
        for (i = 0; i < hsf->objectNum; i++, obj++) {
            fn_1_7610(out, (u32 *)out->data + out->size, 1, (u32 *)obj);
        }
    }
}

/* Lists the names of the model's objects. */
void fn_1_27730(M735_MODEL *model, M735_VECTOR *out)
{
    M735_ModelObjNames(model, out);
}

/* Lists the names of the model's objects but one. */
void fn_1_277DC(M735_MODEL *model, M735_VECTOR *out, char *exclude)
{
    M735_VECTOR names;
    names.cap = 0;
    names.size = 0;
    names.data = NULL;
    fn_1_197F0(&names, 1, &exclude);
    fn_1_27994(model, out, &names);
    if (names.data) {
        fn_1_173F8(names.data);
    }
}

M735_VECTOR *fn_1_27874(M735_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_173F8(vec->data);
        }
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

M735_VECTOR *fn_1_27908(M735_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_173F8(vec->data);
        }
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

/* Lists the names of the model's objects that are not in exclude. */
void fn_1_27994(M735_MODEL *model, M735_VECTOR *out, M735_VECTOR *exclude)
{
    u32 i;
    M735_ModelObjNames(model, out);
    if (out->size && exclude->size) {
        for (i = 0; i < exclude->size; i++) {
            char **it;
            for (it = out->data; it != (char **)out->data + out->size; it++) {
                if (strcmp(((char **)exclude->data)[i], *it) == 0) {
                    it = fn_1_2871C(out, it) - 1;
                }
            }
        }
    }
}

void fn_1_27B10(M735_MODEL *model)
{
    Hu3DModelShadowSet(model->id);
}

#define M735_OBJ_SCALE(obj) ((HuVecF *)((u8 *)(obj) + 0x34))

void fn_1_27B40(M735_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData |= 0x400;
}

void fn_1_27BA4(M735_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x400;
}

void fn_1_27C08(M735_MODEL *model)
{
    Hu3DModelShadowReset(model->id);
}

void fn_1_27C38(M735_MODEL *model)
{
    Hu3DModelShadowMapSet(model->id);
}

void fn_1_27C68(M735_MODEL *model, char *objName)
{
    Hu3DModelShadowMapObjSet(model->id, objName);
}

void fn_1_27CA0(M735_MODEL *model)
{
    Hu3DModelShadowMapReset(model->id);
}

void fn_1_27CD0(M735_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x8;
}

void fn_1_27D34(M735_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags |= 0x400;
}

void fn_1_27D94(M735_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags &= ~0x400;
}

/* Hides an object (flag 0x400 and scale 0). */
void fn_1_27DF4(M735_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags |= 0x400;
    scale = M735_OBJ_SCALE(obj);
    scale->x = 0.0f;
    scale->y = 0.0f;
    scale->z = 0.0f;
}

void fn_1_27E88(M735_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags &= ~0x400;
    scale = M735_OBJ_SCALE(obj);
    scale->x = 1.0f;
    scale->y = 1.0f;
    scale->z = 1.0f;
}

void fn_1_27F1C(M735_MODEL *model, char *objName, HuVecF *pos)
{
    Hu3DModelObjPosGet(model->id, objName, pos);
}

void fn_1_27F6C(M735_MODEL *model, float time)
{
    Hu3DMotionTimeSet(model->id, time);
}

void fn_1_27FA4(M735_MODEL *model, float time)
{
    Hu3DMotionOverlayTimeSet(model->id, time);
}

void fn_1_27FDC(M735_MODEL *model, float time)
{
    Hu3DMotionShapeTimeSet(model->id, time);
}

void fn_1_28014(M735_MODEL *model, float start, float end)
{
    if (Hu3DMotionShiftIDGet(model->id) < 0) {
        Hu3DMotionStartEndSet(model->id, start, end);
    }
    else {
        Hu3DMotionShiftStartEndSet(model->id, start, end);
    }
}

float fn_1_2808C(M735_MODEL *model)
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

float fn_1_28110(M735_MODEL *model)
{
    return Hu3DMotionOverlayTimeGet(model->id);
}

float fn_1_28144(M735_MODEL *model)
{
    return Hu3DMotionShapeTimeGet(model->id);
}

float fn_1_28178(M735_MODEL *model)
{
    return Hu3DMotionMaxTimeGet(model->id);
}

float fn_1_281AC(M735_MODEL *model)
{
    return Hu3DMotionOverlayMaxTimeGet(model->id);
}

float fn_1_281E0(M735_MODEL *model)
{
    return Hu3DMotionShapeMaxTimeGet(model->id);
}

/* Motion speed, in frames per frame or (perSecond) frames per second. */
void fn_1_28214(M735_MODEL *model, float speed, u8 perSecond)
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

void fn_1_2831C(M735_MODEL *model, float speed, u8 perSecond)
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

BOOL fn_1_283BC(M735_MODEL *model)
{
    BOOL end = FALSE;
    if (Hu3DMotionShiftIDGet(model->id) < 0 && Hu3DMotionEndCheck(model->id)) {
        end = TRUE;
    }
    return end;
}

/* Shape motion end check (a looping shape motion never ends). */
u8 fn_1_28424(M735_MODEL *model)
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

u8 fn_1_2854C(M735_MODEL *model)
{
    return Hu3DMotionOverlayEndCheck(model->id) != 0;
}

void fn_1_28590(M735_MODEL *model)
{
    Hu3DMotionCalc(model->id);
}

void fn_1_285C0(M735_MODEL *model)
{
    Hu3DMotionOverlayReset(model->id);
}

void fn_1_285F0(M735_MODEL *model, char *objName, u32 attr)
{
    Hu3DMotionNoMotSet(model->id, objName, attr);
}

void fn_1_28630(M735_MODEL *model, char *objName, s16 hookId)
{
    Hu3DModelHookSet(model->id, objName, hookId);
}

void fn_1_28670(M735_MODEL *model)
{
    Hu3DModelHookReset(model->id);
}

/* Moves model id to an object's position on this model. */
void fn_1_286A0(M735_MODEL *model, char *objName, s16 id)
{
    HuVecF pos;
    Hu3DModelObjPosGet(model->id, objName, &pos);
    Hu3DModelPosSet(id, pos.x, pos.y, pos.z);
}

void fn_1_286F4(void)
{
    lbl_1_bss_1C8 = 1;
}

void fn_1_28708(void)
{
    lbl_1_bss_1C9 = 1;
}

/* vector<char *>::erase(pos) (in m732 this one is game code, fn_1_91E4) */
char **fn_1_2871C(M735_VECTOR *vec, char **pos)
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
M735_MOTMODEL *fn_1_287AC(M735_MOTMODEL *mm, u32 dataNum)
{
    fn_1_26C0C(&mm->model, dataNum);
    mm->mots.cap = 0;
    mm->mots.size = 0;
    mm->mots.data = NULL;
    return mm;
}

/* from m777DLL lib fn_1_1E7C4 */
M735_VECTOR *fn_1_28818(M735_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        if (vec != NULL) {
            fn_1_296C0(vec, 0);
        }
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

/* from m777DLL lib fn_1_1E824 */
M735_VECTOR *fn_1_28878(M735_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        fn_1_296C0(vec, 0);
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

/* from m777DLL lib fn_1_1E87C */
M735_MOTMODEL *fn_1_288D0(M735_MOTMODEL *mm, M735_MODEL *src)
{
    fn_1_26FBC(&mm->model, src);
    mm->mots.cap = 0;
    mm->mots.size = 0;
    mm->mots.data = NULL;
    return mm;
}

/* from m777DLL lib fn_1_1E8E8 */
M735_MOTMODEL *fn_1_2893C(M735_MOTMODEL *mm, s16 del)
{
    if (mm != NULL) {
        if (&mm->mots != NULL) {
            fn_1_296C0(&mm->mots, 0);
        }
        if (mm != NULL) {
            fn_1_27070(&mm->model, -1);
        }
        if (del > 0) {
            fn_1_173F8(mm);
        }
    }
    return mm;
}

/* from m777DLL lib fn_1_1E974 */
void fn_1_289C8(M735_MOTMODEL *mm, u32 dataNum)
{
    void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
    s16 motId = Hu3DJointMotion(mm->model.id, data);
    M735_MOTENT ent;
    ent.dataNum = dataNum;
    ent.motId = motId;
    fn_1_29088(&mm->mots, (M735_MOTENT *)mm->mots.data + mm->mots.size, 1, &ent);
}

/* from m777DLL lib fn_1_1EA10 */
void fn_1_28A64(M735_MOTMODEL *mm, u32 *list, s32 num)
{
    u32 *end = list + num;
    u32 *p;
    for (p = list; p != end; p++) {
        u32 dataNum = *p;
        void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
        s16 motId = Hu3DJointMotion(mm->model.id, data);
        M735_MOTENT ent;
        ent.dataNum = dataNum;
        ent.motId = motId;
        fn_1_29088(&mm->mots, (M735_MOTENT *)mm->mots.data + mm->mots.size, 1, &ent);
    }
}

/* from m777DLL lib fn_1_1EAD4 */
void fn_1_28B28(M735_MOTMODEL *mm, u32 dataNum, u32 attr)
{
    s16 cur = Hu3DMotionEndCheck(mm->model.id) ? -1 : Hu3DMotionIDGet(mm->model.id);
    s16 motId = fn_1_28F0C(mm, dataNum);
    if (motId != cur) {
        u32 set;
        u32 reset;
        Hu3DMotionSet(mm->model.id, motId);
        Hu3DMotionSpeedSet(mm->model.id, 1.0f);
        set = attr & (HU3D_MOTATTR | 7);
        reset = (~attr & (HU3D_MOTATTR | 7)) | HU3D_MOTATTR;
        fn_1_270F0(&mm->model, reset);
        fn_1_270B8(&mm->model, set);
    }
}

/* from m777DLL lib fn_1_1EBC8 */
void fn_1_28C1C(M735_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr)
{
    s16 cur = Hu3DMotionEndCheck(mm->model.id) ? -1 : Hu3DMotionIDGet(mm->model.id);
    s16 shift = Hu3DMotionShiftIDGet(mm->model.id);
    s16 target = shift > 0 ? shift : cur;
    s16 motId = fn_1_28F0C(mm, dataNum);
    if (motId != target) {
        fn_1_270B8(&mm->model, HU3D_MOTATTR | 2);
        Hu3DMotionShiftSet(mm->model.id, motId, end, start, attr);
        Hu3DMotionShiftSpeedSet(mm->model.id, 1.0f);
    }
}

/* from m777DLL lib fn_1_1ECDC */
void fn_1_28D30(M735_MOTMODEL *mm, u32 dataNum)
{
    Hu3DMotionOverlaySet(mm->model.id, fn_1_28F0C(mm, dataNum));
    Hu3DMotionOverlaySpeedSet(mm->model.id, 1.0f);
}

/* from m777DLL lib fn_1_1ED54 */
void fn_1_28DA8(M735_MOTMODEL *mm, u32 dataNum, u32 attr)
{
    Hu3DMotionShapeSet(mm->model.id, fn_1_28F0C(mm, dataNum));
    Hu3DMotionShapeSpeedSet(mm->model.id, 1.0f);
    fn_1_270F0(&mm->model, HU3D_MOTATTR | 0x1C0);
    fn_1_270B8(&mm->model, attr & (HU3D_MOTATTR | 0x1C0));
    if ((attr & ~HU3D_MOTATTR) & (HU3D_MOTATTR | 0x100)) {
        fn_1_27FDC(&mm->model, fn_1_281E0(&mm->model));
    }
}

/* from m777DLL lib fn_1_1EE24 */
void fn_1_28E78(M735_MOTMODEL *mm, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_28F0C(mm, dataNum), attr);
}

/* from m777DLL lib fn_1_1EE60 */
u8 fn_1_28EB4(M735_MOTMODEL *mm)
{
    return Hu3DMotionShiftIDGet(mm->model.id) < 0;
}

/* from m777DLL lib fn_1_1EEA4 */
u8 fn_1_28EF8(M735_MOTENT *ent, u32 dataNum)
{
    return ent->dataNum == dataNum;
}

/* from m777DLL lib fn_1_1EEB8 */
s16 fn_1_28F0C(M735_MOTMODEL *mm, u32 dataNum)
{
    M735_MOTENT *ent = mm->mots.data;
    M735_MOTENT *end = (M735_MOTENT *)mm->mots.data + mm->mots.size;
    u8 (*pred)(M735_MOTENT *, u32) = fn_1_28EF8;

    while (ent != end && !pred(ent, dataNum)) {
        ent++;
    }
    if (ent == end) {
        void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
        M735_MOTENT newEnt;
        newEnt.dataNum = dataNum;
        newEnt.motId = Hu3DJointMotion(mm->model.id, data);
        fn_1_29088(&mm->mots, (M735_MOTENT *)mm->mots.data + mm->mots.size, 1, &newEnt);
        return ((M735_MOTENT *)mm->mots.data)[mm->mots.size - 1].motId;
    }
    return ent->motId;
}

/* from m777DLL lib fn_1_1F034 */
void fn_1_29088(M735_VECTOR *vec, M735_MOTENT *pos, u32 num, M735_MOTENT *value)
{
    M735_VectorInsert(vec, pos, num, value, sizeof(M735_MOTENT), 0x1FFFFFFF);
}

/* from m756DLL lib fn_1_19F48 */
void *fn_1_296C0(M735_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_2974C(vec);
        if (vec->data) {
            fn_1_173F8(vec->data);
        }
        if (del > 0) {
            fn_1_173F8(vec);
        }
    }
    return vec;
}

/* from m756DLL lib fn_1_19FD4 */
void fn_1_2974C(M735_VECTOR *vec)
{
    vec->size = 0;
}

/* ---- mt19937.cpp ---- */

static const u32 lbl_1_rodata_1140[2] = { 0, 0x9908B0DF };

void fn_1_297A8(M735_MT *mt, u32 seed)
{
    mt->mt[0] = seed;
    for (mt->index = 1; mt->index < 624; mt->index++) {
        mt->mt[mt->index] = 1812433253 * (mt->mt[mt->index - 1] ^ (mt->mt[mt->index - 1] >> 30)) + mt->index;
    }
}

void fn_1_2981C(M735_MT *mt, u32 *key, u32 keyLen)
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

static inline u32 M735_MTNext(M735_MT *mt)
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

u32 fn_1_299E0(M735_MT *mt)
{
    return M735_MTNext(mt);
}

s32 fn_1_29B6C(M735_MT *mt)
{
    return M735_MTNext(mt) >> 1;
}

/* [0, 1] */
float fn_1_29D04(M735_MT *mt)
{
    return 2.3283064e-10f * (float)M735_MTNext(mt);
}

/* [0, 1) */
float fn_1_29EC8(M735_MT *mt)
{
    return 2.3283064e-10f * (float)M735_MTNext(mt);
}

/* (0, 1) */
float fn_1_2A08C(M735_MT *mt)
{
    return 2.3283064e-10f * (0.5f + (float)M735_MTNext(mt));
}

/* [0, 1) with 53-bit resolution */
double fn_1_2A260(M735_MT *mt)
{
    u32 a = M735_MTNext(mt) >> 5;
    u32 b = M735_MTNext(mt) >> 6;
    return 1.1102230246251565e-16 * (67108864.0 * a + b);
}

/* [0, 1) with 23-bit resolution */
float fn_1_2A5D8(M735_MT *mt)
{
    return 1.1920929e-07f * (float)(M735_MTNext(mt) >> 9);
}

/* ---- the player object (random.cpp holds the rest) ---- */

/* Pad number, or -1 for a computer player. */
static inline s32 M735_PlayerPad(M735_PLAYER *player)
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

static const u32 lbl_1_rodata_1178[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };

/* TRUE when every human player's pad is unplugged or has rumble on. */

/* vector<u16>(num, value) */

/* ---- random.cpp ---- */

M735_MT lbl_1_bss_1D0;

void fn_1_2A7A8(u32 seed)
{
    fn_1_297A8(&lbl_1_bss_1D0, seed);
}

s32 fn_1_2A7D8(void)
{
    return fn_1_29B6C(&lbl_1_bss_1D0);
}

/* [0, max) */
s32 fn_1_2A800(s32 max)
{
    s32 value;
    if (max == 0) {
        value = 0;
    }
    else {
        value = fn_1_29B6C(&lbl_1_bss_1D0) % max;
    }
    return value;
}

float fn_1_2A85C(void)
{
    return fn_1_2A5D8(&lbl_1_bss_1D0);
}

float fn_1_2A884(float max)
{
    return max * fn_1_2A260(&lbl_1_bss_1D0);
}

float fn_1_2A8BC(float min, float max)
{
    return min + (max - min) * fn_1_29D04(&lbl_1_bss_1D0);
}

void fn_1_2A90C(void)
{
    fn_1_297A8(&lbl_1_bss_1D0, 5489);
}

/* The library's static initialisers and its one finaliser, in target order. */
__declspec(section ".ctors") static void (*const lbl_1_lib_ctors[])(void) = { fn_1_25F08, fn_1_26A70, fn_1_2A90C, };
__declspec(section ".dtors") static void (*const lbl_1_lib_dtors[])(void) = { fn_1_17150, };
