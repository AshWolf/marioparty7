#include "REL/m732DLL.h"
#include "REL/m732DLL_vec.h"

/* ---- 3D sound (no RCS Id: the end of the game's own files) ---- */

M732_PANINFO lbl_1_data_6E8[16] = { { 48, 80, 1.2f } };
M732_VOLINFO lbl_1_data_7A8 = { 32, 110, 20000.0f, 100.0f };

static inline HU3D_CAMERA *M732_CameraGet(u16 mask)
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

static inline M732_PANINFO *M732_PanInfoGet(u16 mask)
{
    s32 i;
    M732_PANINFO *info = lbl_1_data_6E8;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            return info;
        }
    }
    return lbl_1_data_6E8;
}

static inline s32 M732_VolumeCalc(float dist)
{
    M732_VOLINFO *vol = &lbl_1_data_7A8;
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

static inline void M732_PanSet(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    s32 i;
    M732_PANINFO *info = lbl_1_data_6E8;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            info->panMin = panMin;
            info->panMax = panMax;
            info->aspect = aspect;
        }
    }
}

static inline float M732_Project(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M732_PANINFO *info)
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

static inline s16 M732_PanCalc(HuVecF *screen, M732_PANINFO *info)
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

static inline float M732_CameraDist(u16 mask, HuVecF *pos)
{
    HU3D_CAMERA *cam = M732_CameraGet(mask);
    HuVecF dir;
    PSVECSubtract(&cam->pos, pos, &dir);
    return PSVECMag(&dir);
}

/* Pan of a 3D position as seen from the first camera in mask. */
static inline s16 M732_PanGet(u16 mask, HuVecF *pos)
{
    M732_PANINFO *info = M732_PanInfoGet(mask);
    HU3D_CAMERA *cam = M732_CameraGet(mask);
    HuVecF screen;
    M732_Project(pos, &screen, cam, info);
    return M732_PanCalc(&screen, info);
}

HU3D_CAMERA *fn_1_EA94(u16 mask)
{
    return M732_CameraGet(mask);
}

M732_PANINFO *fn_1_EAF8(u16 mask)
{
    return M732_PanInfoGet(mask);
}

float fn_1_EB5C(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M732_PANINFO *info)
{
    return M732_Project(pos, out, cam, info);
}

s32 fn_1_ECB0(float dist)
{
    return M732_VolumeCalc(dist);
}

s16 fn_1_EDA4(HuVecF *screen, M732_PANINFO *info)
{
    return M732_PanCalc(screen, info);
}

s32 fn_1_EE94(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_EEBC(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_EEE4(s32 volMin, s32 volMax, float distNear, float distFar)
{
    M732_VOLINFO *vol = &lbl_1_data_7A8;
    vol->volMin = volMin;
    vol->volMax = volMax;
    vol->distNear = distNear;
    vol->distFar = distFar;
}

void fn_1_EF10(void) { }

void fn_1_EF14(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    M732_PanSet(mask, panMin, panMax, aspect);
}

void fn_1_EF74(s32 layout)
{
    switch (layout) {
        case 0:
            M732_PanSet(1, 48, 80, 1.2f);
            break;
        case 1:
            M732_PanSet(3, 48, 80, 2.4f);
            break;
        case 2:
            M732_PanSet(1, 48, 64, 0.6f);
            M732_PanSet(2, 64, 80, 0.6f);
            break;
        case 3:
            M732_PanSet(5, 48, 64, 1.2f);
            M732_PanSet(10, 64, 80, 1.2f);
            break;
        case 4:
            M732_PanSet(1, 48, 56, 0.3f);
            M732_PanSet(2, 56, 64, 0.3f);
            M732_PanSet(4, 64, 72, 0.3f);
            M732_PanSet(8, 72, 80, 0.3f);
            break;
    }
}

s32 fn_1_F39C(u16 camMask, HuVecF *pos)
{
    return M732_VolumeCalc(M732_CameraDist(camMask, pos));
}

s16 fn_1_F520(u16 mask, HuVecF *pos)
{
    return M732_PanGet(mask, pos);
}

void fn_1_F7B8(u16 mask, HuVecF *pos, s32 *vol, s32 *pan)
{
    M732_PANINFO *info = M732_PanInfoGet(mask);
    HU3D_CAMERA *cam = M732_CameraGet(mask);
    HuVecF screen;
    float dist = M732_Project(pos, &screen, cam, info);
    *vol = (s16)M732_VolumeCalc(dist);
    *pan = M732_PanCalc(&screen, info);
}

s32 fn_1_FB98(u16 mask, s32 seId, HuVecF *pos)
{
    return HuAudFXPlayPan(seId, M732_PanGet(mask, pos));
}

void fn_1_FE58(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    HuAudFXPlayDelayPan(seId, M732_PanGet(mask, pos), delay);
}

s32 fn_1_10120(u16 mask, s32 seId, HuVecF *pos)
{
    M732_PANINFO *info = M732_PanInfoGet(mask);
    HU3D_CAMERA *cam = M732_CameraGet(mask);
    HuVecF screen;
    float dist = M732_Project(pos, &screen, cam, info);
    s32 vol = M732_VolumeCalc(dist);
    return HuAudFXPlayVolPan(seId, vol, M732_PanCalc(&screen, info));
}

void fn_1_10518(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    M732_PANINFO *info = M732_PanInfoGet(mask);
    HU3D_CAMERA *cam = M732_CameraGet(mask);
    HuVecF screen;
    float dist = M732_Project(pos, &screen, cam, info);
    s32 vol = M732_VolumeCalc(dist);
    HuAudFXPlayDelayVolPan(seId, vol, M732_PanCalc(&screen, info), delay);
}

s16 fn_1_10918(u16 mask, s32 seNo, HuVecF *pos)
{
    s16 pan = M732_PanGet(mask, pos);
    HuAudFXPanning(seNo, pan);
    return pan;
}

void fn_1_10BE8(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M732_PanGet(mask, pos));
}

BOOL fn_1_10EA8(u16 mask, s32 seNo, HuVecF *pos)
{
    return HuAudFXVolSet(seNo, M732_VolumeCalc(M732_CameraDist(mask, pos))) == 0;
}

void fn_1_11048(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoiceVolSet(charNo, M732_VolumeCalc(M732_CameraDist(mask, pos)));
}

void fn_1_111E0(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M732_PanGet(mask, pos));
    CharModelVoiceVolSet(charNo, M732_VolumeCalc(M732_CameraDist(mask, pos)));
}

BOOL fn_1_1162C(s32 seNo, s16 pitch)
{
    return HuAudFXPitchSet(seNo, pitch) == 0;
}

/* ---- Sprite animation cache: std::map<u32 dataNum, ANIMDATA *> ---- */

M732_TREE *lbl_1_bss_80;

#define M732_TREE_PARENT(node) ((M732_TREENODE *)((node)->parentColor & ~1))
#define M732_TREE_RED(node) ((node)->parentColor & 1)
#define M732_TREE_END(tree) ((M732_TREENODE *)&(tree)->root)

static inline M732_TREE *M732_AnimCacheCreate(void)
{
    M732_TREE *tree = lbl_1_bss_80;
    if (tree == NULL) {
        tree = fn_1_12EB0(sizeof(M732_TREE));
        if (tree) {
            u8 comp;
            u8 alloc;
            lbl_1_bss_80 = tree;
            fn_1_12410(tree, &comp, &alloc);
        }
    }
    return tree;
}

static inline void M732_TreeClear(M732_TREE *tree)
{
    if (tree && tree->root) {
        fn_1_11FA4(tree, tree->root);
    }
}

static inline ANIMDATA *M732_AnimCacheGet(u32 dataNum)
{
    M732_TREE *tree = lbl_1_bss_80;
    M732_TREENODE *it;
    ANIMDATA *anim;
    fn_1_11E98(&it, tree, &dataNum);
    if (it != M732_TREE_END(tree)) {
        return it->value;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_11D70(tree, &dataNum)->value = anim;
    HuSprAnimLock(anim);
    return anim;
}

M732_TREE *fn_1_11664(void)
{
    return M732_AnimCacheCreate();
}

M732_TREE *fn_1_116E4(M732_TREE *tree, s16 del)
{
    if (tree) {
        M732_TreeClear(tree);
        if (del > 0) {
            fn_1_12FB0(tree);
        }
    }
    return tree;
}

void fn_1_11768(void)
{
    M732_TREE *tree = lbl_1_bss_80;
    if (tree) {
        M732_TreeClear(tree);
        if (tree) {
            lbl_1_bss_80 = NULL;
        }
        fn_1_12FB0(tree);
    }
}

ANIMDATA *fn_1_11804(u32 dataNum)
{
    return M732_AnimCacheGet(dataNum);
}

M732_TREE *fn_1_118C4(void)
{
    return M732_AnimCacheCreate();
}

void fn_1_11944(void)
{
    M732_TREE *tree = lbl_1_bss_80;
    if (tree) {
        M732_TreeClear(tree);
        if (tree) {
            lbl_1_bss_80 = NULL;
        }
        fn_1_12FB0(tree);
    }
}

void fn_1_119E0(u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    while (dataNum != end) {
        M732_AnimCacheGet(*dataNum++);
    }
}

ANIMDATA *fn_1_11AD0(u32 dataNum)
{
    return M732_AnimCacheGet(dataNum);
}

void fn_1_11BAC(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT)
{
    ANIMDATA *anim = M732_AnimCacheGet(dataNum);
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

M732_TREE *fn_1_11CF4(M732_TREE *tree, s16 del)
{
    if (tree) {
        M732_TreeClear(tree);
        if (del > 0) {
            fn_1_12FB0(tree);
        }
    }
    return tree;
}

/* operator[]: find the key or insert it with a NULL value. */
M732_TREEPAIR *fn_1_11D70(M732_TREE *tree, u32 *key)
{
    M732_TREENODE *found = NULL;
    M732_TREENODE *parent = M732_TREE_END(tree);
    M732_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M732_TREEPAIR pair;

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
        return (M732_TREEPAIR *)&fn_1_12450(tree, parent, left, leftmost, &pair)->key;
    }
    return (M732_TREEPAIR *)&found->key;
}

/* find(): lower bound, then end() unless the keys are equal. */
void fn_1_11E98(M732_TREENODE **result, M732_TREE *tree, u32 *key)
{
    M732_TREENODE *node = tree->root;
    M732_TREENODE *lower = M732_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M732_TREE_END(tree) || *key < lower->key) {
        *result = M732_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

void fn_1_12BE4(void *alloc);
void fn_1_12BE8(M732_TREE *tree);
void fn_1_12C14(void *alloc, void *pair);

/* Destroys a subtree (the target inlines two levels of the recursion). */
void fn_1_11FA4(M732_TREE *tree, M732_TREENODE *node)
{
    if (node->left) {
        fn_1_11FA4(tree, node->left);
    }
    if (node->right) {
        fn_1_11FA4(tree, node->right);
    }
    fn_1_12C14(fn_1_1240C(tree), &node->key);
    fn_1_12BEC(fn_1_12404(tree), node, 1);
}

void *fn_1_12404(M732_TREE *tree)
{
    return &tree->root;
}

void *fn_1_1240C(M732_TREE *tree)
{
    return tree;
}

M732_TREE *fn_1_12410(M732_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M732_TREE_END(tree);
    return tree;
}

M732_TREENODE *fn_1_12450(M732_TREE *tree, M732_TREENODE *parent, u8 left, u8 leftmost, M732_TREEPAIR *pair)
{
    M732_TREENODE *node;
    if (tree->size > (u32)-2) {
        fprintf(M732_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_12EB0(sizeof(M732_TREENODE));
    if (node == NULL) {
        fprintf(M732_STDERR, "Memory allocation failure");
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
    fn_1_125B8(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* Red-black rebalance after an insert. */
void fn_1_125B8(M732_TREENODE *x, M732_TREENODE *root)
{
    M732_TREENODE *y;
    x->parentColor |= 1;
    while (x != root && M732_TREE_RED(M732_TREE_PARENT(x))) {
        M732_TREENODE *parent = M732_TREE_PARENT(x);
        M732_TREENODE *grand = M732_TREE_PARENT(parent);
        if (parent == grand->left) {
            y = grand->right;
            if (y && M732_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->right) {
                    x = parent;
                    fn_1_12AC0(x, &root);
                }
                M732_TREE_PARENT(x)->parentColor &= ~1;
                M732_TREE_PARENT(M732_TREE_PARENT(x))->parentColor |= 1;
                fn_1_129F8(M732_TREE_PARENT(M732_TREE_PARENT(x)), &root);
            }
        }
        else {
            y = grand->left;
            if (y && M732_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->left) {
                    x = parent;
                    fn_1_129F8(x, &root);
                }
                M732_TREE_PARENT(x)->parentColor &= ~1;
                M732_TREE_PARENT(M732_TREE_PARENT(x))->parentColor |= 1;
                fn_1_12AC0(M732_TREE_PARENT(M732_TREE_PARENT(x)), &root);
            }
        }
    }
    root->parentColor &= ~1;
}

/* Rotate right. */
void fn_1_129F8(M732_TREENODE *x, M732_TREENODE **root)
{
    M732_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M732_TREE_PARENT(x)->left) {
        M732_TREE_PARENT(x)->left = y;
    }
    else {
        M732_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* Rotate left. */
void fn_1_12AC0(M732_TREENODE *x, M732_TREENODE **root)
{
    M732_TREENODE *y = x->right;
    if (*root == x) {
        *root = y;
    }
    x->right = y->left;
    if (y->left) {
        y->left->parentColor = (u32)x | (y->left->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M732_TREE_PARENT(x)->left) {
        M732_TREE_PARENT(x)->left = y;
    }
    else {
        M732_TREE_PARENT(x)->right = y;
    }
    y->left = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

M732_TREE *fn_1_12B88(M732_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_80 = NULL;
        if (del > 0) {
            fn_1_12FB0(tree);
        }
    }
    return tree;
}

void fn_1_12BE4(void *alloc) { }

void fn_1_12BE8(M732_TREE *tree) { }

void fn_1_12BEC(void *alloc, M732_TREENODE *node, s32 num)
{
    fn_1_12FB0(node);
}

void fn_1_12C14(void *alloc, void *pair) { }

/* ---- heap.cpp ---- */

extern const s32 lbl_1_rodata_270; /* heap size (game.c) */
const s32 lbl_1_rodata_528 = 1; /* heap kind */

M732_MEMMAN *lbl_1_bss_88;

static inline void *M732_HeapAlloc(s32 size)
{
    void *ptr;
    switch (lbl_1_rodata_528) {
        case 0:
            ptr = HuMemDirectMallocNum(HEAP_HEAP, size, 0x10000000);
            break;
        default:
            ptr = HuMemDirectMallocNum(HEAP_MODEL, size, 0x10000000);
            break;
    }
    return ptr;
}

void *fn_1_12C18(s32 size)
{
    return M732_HeapAlloc(size);
}

void fn_1_12C9C(void)
{
    if (lbl_1_bss_88 == NULL) {
        s32 size = lbl_1_rodata_270;
        lbl_1_bss_88 = fn_1_1310C(M732_HeapAlloc(size), size);
    }
}

/* ---- MSL pointer-to-member runtime (ptmf), as in m717 sub6 ---- */
#ifdef __MWERKS__
/* __ptmf_test: nonzero if the member pointer is set. */
asm s32 fn_1_12D68(register void *ptmf)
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
asm s32 fn_1_12D98(register void *a, register void *b)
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
asm void fn_1_12DD4(void)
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
asm void fn_1_12E08(void)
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
asm void fn_1_12E3C(void)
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
asm void fn_1_12E64(void)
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
asm void *fn_1_12E8C(register s32 offset, register void *src, register void *dst)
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

void *fn_1_12EB0(u32 size)
{
    void *ptr;
    if (lbl_1_bss_88 == NULL) {
        fn_1_12C9C();
    }
    ptr = fn_1_132FC(lbl_1_bss_88, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void *fn_1_12F30(u32 size)
{
    void *ptr;
    if (lbl_1_bss_88 == NULL) {
        fn_1_12C9C();
    }
    ptr = fn_1_132FC(lbl_1_bss_88, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void fn_1_12FB0(void *ptr)
{
    if (!lbl_1_bss_88) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_1315C(lbl_1_bss_88, ptr);
}

void fn_1_13014(void *ptr)
{
    if (!lbl_1_bss_88) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_1315C(lbl_1_bss_88, ptr);
}

/* ---- heap.cpp: the block allocator ---- */

/* Takes size bytes from a free block, splitting it when 32 bytes or more are left. */
void *fn_1_13078(M732_MEMMAN *man, M732_MEMBLOCK *block, s32 size)
{
    M732_MEMBLOCK *rest;
    s32 restSize;
    if (block == NULL) {
        return NULL;
    }
    restSize = block->size - size;
    if (restSize < 32) {
        block->size = -block->size;
        return block + 1;
    }
    rest = (M732_MEMBLOCK *)((u8 *)block + size);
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

M732_MEMMAN *fn_1_1310C(void *buf, s32 size)
{
    M732_MEMMAN *man = buf;
    fn_1_13284(man, man + 1, size - sizeof(M732_MEMMAN));
    return man;
}

void fn_1_1315C(M732_MEMMAN *man, void *ptr)
{
    M732_MEMBLOCK *block;
    M732_MEMBLOCK *next;
    M732_MEMBLOCK *prev;
    if (ptr == NULL) {
        return;
    }
    block = (M732_MEMBLOCK *)ptr - 1;
    block->size = -block->size;
    block->freeNext = man->freeList;
    man->freeList = block;
    next = block->next;
    if (next->size > 0 && next > block) {
        block->size += next->size;
        block->next = next->next;
        next->next->prev = block;
        fn_1_13240(man, next);
    }
    prev = block->prev;
    if (prev->size > 0 && prev < block) {
        prev->size += block->size;
        prev->next = block->next;
        prev->next->prev = prev;
        fn_1_13240(man, block);
    }
}

/* Unlinks a block from the free list. */
void fn_1_13240(M732_MEMMAN *man, M732_MEMBLOCK *block)
{
    M732_MEMBLOCK **link;
    man->freeNum--;
    for (link = &man->freeList; *link != block; link = &(*link)->freeNext) { }
    *link = block->freeNext;
}

void fn_1_13284(M732_MEMMAN *man, void *start, s32 size)
{
    M732_MEMBLOCK *first = (M732_MEMBLOCK *)(((u32)start + 31) & ~31);
    size = (size - ((u32)first - (u32)start)) & ~31;
    man->freeList = first;
    man->freeNum = 1;
    man->first = first;
    first->next = first;
    first->prev = first;
    first->size = size;
    first->freeNext = NULL;
}

void *fn_1_132FC(M732_MEMMAN *man, u32 size)
{
    size = ((size + 31) & ~31) + sizeof(M732_MEMBLOCK);
    return fn_1_13078(man, fn_1_13364(man, size), size);
}

/* First fit: removes and returns the first free block of at least size bytes. */
M732_MEMBLOCK *fn_1_13364(M732_MEMMAN *man, u32 size)
{
    M732_MEMBLOCK **link = &man->freeList;
    while (*link) {
        M732_MEMBLOCK *block = *link;
        if (block->size >= size) {
            *link = block->freeNext;
            return block;
        }
        link = &block->freeNext;
    }
    return NULL;
}

/* ---- camera.cpp ---- */

static inline float M732_AngleWrap(M732_WRAPANGLE *a, float x)
{
    if (x < a->min) {
        return a->max - fmod(a->min - x, a->range);
    }
    else if (x >= a->max) {
        return a->min + fmod(x - a->max, a->range);
    }
    return x;
}

static inline float M732_Clamp1(float x)
{
    if (x < -1.0f) {
        return -1.0f;
    }
    if (x > 1.0f) {
        return 1.0f;
    }
    return x;
}

const HuVecF lbl_1_rodata_574 = { 0.0f, 0.0f, 0.0f };

/* from m701DLL/lib:fn_1_12578 */
M732_COMPAD *fn_1_133BC(M732_COMPAD *pad, u16 camBit, float dir)
{
    pad->camBit = camBit;
    fn_1_13AFC(&pad->dir, -3.1415927f, 3.1415927f, dir);
    pad->stickX = 0.0f;
    pad->stickY = 0.0f;
    pad->btnDown = 0;
    pad->btn = 0;
    return pad;
}

/* from m701DLL/lib:fn_1_1260C */
M732_COMPAD *fn_1_13450(M732_COMPAD *pad, s16 del)
{
    if (pad && del > 0) {
        fn_1_12FB0(pad);
    }
    return pad;
}

/* from m701DLL/lib:fn_1_12658 */
void fn_1_1349C(M732_COMPAD *pad, float dir)
{
    fn_1_1396C(&pad->dir, dir);
    pad->stickX = 0.0f;
    pad->stickY = 0.0f;
    pad->btnDown = 0;
    pad->btn = 0;
}

/* from m701DLL/lib:fn_1_126C0 */
void fn_1_13504(M732_COMPAD *pad, u32 btn)
{
    pad->btn |= btn;
}

/* from m701DLL/lib:fn_1_126D0 */
void fn_1_13514(M732_COMPAD *pad, u32 btn)
{
    pad->btnDown |= btn;
}

/* from m701DLL/lib:fn_1_126E0 */
void fn_1_13524(M732_COMPAD *pad)
{
    pad->btnDown |= 0x200;
}

/* from m701DLL/lib:fn_1_126F0 */
void fn_1_13534(M732_COMPAD *pad)
{
    pad->btnDown |= 0x100;
}

/* from m701DLL/lib:fn_1_12700 */
void fn_1_13544(M732_COMPAD *pad)
{
    pad->btn |= 0x100;
}

/* from m701DLL/lib:fn_1_12710 */
void fn_1_13554(M732_COMPAD *pad, HuVecF *dir, float rate)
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

    v = lbl_1_rodata_574;
    v.x = dir->x;
    v.z = dir->z;
    Hu3DCameraPosGet(pad->camBit, &pos, &up, &target);
    target.y = pos.y;
    C_MTXLookAt(mtx, &pos, &up, &target);
    PSMTXMultVecSR(mtx, &v, &v);
    ang = atan2(v.x, v.z);
    half = fn_1_139A8(&pad->dir, ang) * 0.5f;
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
    fn_1_139E4(&pad->dir, ang, r);
    pad->stickX = mag * sin(fn_1_13AF4(&pad->dir));
    pad->stickY = -mag * cos(fn_1_13AF4(&pad->dir));
}

/* from m701DLL/lib:fn_1_12940 */
void fn_1_13784(M732_COMPAD *pad, MGPLAYER *player)
{
    s32 x = 56.0f * M732_Clamp1(pad->stickX / 10.0f);
    s32 y = 56.0f * M732_Clamp1(pad->stickY / 10.0f);

    MgPlayerPadSet(player, x, y, pad->btnDown, pad->btn | pad->btnDown);
    fn_1_13920(pad);
}

/* from m701DLL/lib:fn_1_12ADC */
void fn_1_13920(M732_COMPAD *pad)
{
    pad->stickX = pad->stickX * 0.9;
    pad->stickY = pad->stickY * 0.9;
    pad->btnDown = 0;
    pad->btn = 0;
}

/* from m701DLL/lib:fn_1_12B28 */
void fn_1_1396C(M732_WRAPANGLE *a, float x)
{
    a->value = fn_1_13A58(a, x);
}

/* from m701DLL/lib:fn_1_12B64 */
float fn_1_139A8(M732_WRAPANGLE *a, float x)
{
    return fn_1_13C60(a, a->value, x);
}

/* from m701DLL/lib:fn_1_12BA0 */
void fn_1_139E4(M732_WRAPANGLE *a, float x, double rate)
{
    float d = fn_1_13C60(a, a->value, x);
    a->value = fn_1_13A58(a, a->value + rate * d);
}

/* from m701DLL/lib:fn_1_12C14 */
float fn_1_13A58(M732_WRAPANGLE *a, float x)
{
    return M732_AngleWrap(a, x);
}

/* from m701DLL/lib:fn_1_12CB0 */
float fn_1_13AF4(M732_WRAPANGLE *a)
{
    return a->value;
}

/* from m701DLL/lib:fn_1_12CB8 */
M732_WRAPANGLE *fn_1_13AFC(M732_WRAPANGLE *a, float lo, float hi, float x)
{
    a->min = lo < hi ? lo : hi;
    a->max = lo > hi ? lo : hi;
    a->range = a->max - a->min;
    a->value = M732_AngleWrap(a, x);
    return a;
}

/* from m701DLL/lib:fn_1_12E1C */
float fn_1_13C60(M732_WRAPANGLE *a, float from, float to)
{
    float t = M732_AngleWrap(a, to);
    float f = M732_AngleWrap(a, from);
    float d = t - f;
    float ad = d < 0.0f ? -d : d;

    if (ad < a->range * 0.5f) {
        return d;
    }
    return (a->range - ad) * (d < 0.0f ? 1 : -1);
}

/* Turns the view: pitch about the camera's right axis, then yaw about world Y. */
void fn_1_13E78(M732_CAMERA *cam, float pitch, float yaw)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    Mtx pitchMtx;
    Mtx yawMtx;

    fn_1_1425C(cam, &right, &up, &back);
    PSMTXRotAxisRad(pitchMtx, &right, 0.017453292f * pitch);
    PSMTXRotRad(yawMtx, 'Y', 0.017453292f * yaw);
    PSMTXConcat(pitchMtx, yawMtx, rot);
    PSMTXMultVecSR(rot, &back, &back);
    PSMTXMultVecSR(rot, &up, &cam->up);
    PSVECSubtract(&cam->pos, &back, &cam->target);
}

/* Sets the pitch (degrees) about the camera's right axis. */
void fn_1_13F3C(M732_CAMERA *cam, float pitch)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    float xx, zz;
    float len;

    fn_1_1425C(cam, &right, &up, &back);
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
void fn_1_14194(M732_CAMERA *cam, float roll)
{
    HuVecF dir;
    Mtx rot;
    PSVECSubtract(&cam->target, &cam->pos, &dir);
    PSMTXRotAxisRad(rot, &dir, 0.017453292f * roll);
    PSMTXMultVec(rot, &cam->up, &cam->up);
}

/* Levels the camera: up becomes perpendicular to the right axis in the horizontal plane. */
void fn_1_14200(M732_CAMERA *cam)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    fn_1_1425C(cam, &right, &up, &back);
    right.y = 0.0f;
    PSVECCrossProduct(&back, &right, &cam->up);
}

void fn_1_1425C(M732_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back)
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

void fn_1_14304(M732_CAMERA *cam, Mtx out)
{
    C_MTXLookAt(out, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(out, out);
}

/* Moves the camera by a vector given in view space. */
void fn_1_14358(M732_CAMERA *cam, HuVecF *ofs)
{
    Mtx m;
    HuVecF world;
    C_MTXLookAt(m, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(m, m);
    PSMTXMultVecSR(m, ofs, &world);
    fn_1_143C0(cam, &world);
}

void fn_1_143C0(M732_CAMERA *cam, HuVecF *ofs)
{
    PSVECAdd(ofs, &cam->target, &cam->target);
    PSVECAdd(ofs, &cam->pos, &cam->pos);
}

void fn_1_14414(M732_CAMERA *cam)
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
void fn_1_144A8(M732_CAMERA *cam, HuVecF *pos)
{
    HuVecF ofs;
    PSVECSubtract(pos, &cam->pos, &ofs);
    cam->pos.x = pos->x;
    cam->pos.y = pos->y;
    cam->pos.z = pos->z;
    PSVECAdd(&cam->target, &ofs, &cam->target);
}

/* Moves the camera to the point t of the way from a to b, keeping the view direction. */
void fn_1_14514(M732_CAMERA *cam, HuVecF *a, HuVecF *b, float t)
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

void fn_1_145CC(M732_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosSetV(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_1460C(M732_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_1464C(M732_CAMERA *cam)
{
    Hu3DShadowPosSet(&cam->pos, &cam->up, &cam->target);
}

/* ---- camera_ut0.cpp ---- */

static inline void M732_CamFitInit(M732_CAMFIT *fit)
{
    fit->pts.cap = 0;
    fit->pts.size = 0;
    fit->pts.data = NULL;
    fit->rad.cap = 0;
    fit->rad.size = 0;
    fit->rad.data = NULL;
}

static inline void M732_CamFitKill(M732_CAMFIT *fit)
{
    if (fit->rad.data) {
        fn_1_12FB0(fit->rad.data);
    }
    fn_1_163D0(&fit->pts, 0);
}

/* Moves cam so that every target sphere fits in the view; returns the distance. */
float fn_1_14684(M732_CAMERA *cam, M732_FITVIEW *view, M732_VECTOR *targets)
{
    M732_CAMFIT fit;
    float dist;
    M732_CamFitInit(&fit);
    fn_1_14B98(&fit, cam, view, targets);
    dist = fit.dist;
    M732_CamFitKill(&fit);
    return dist;
}

M732_CAMFIT *fn_1_14750(M732_CAMFIT *fit, s16 del)
{
    if (fit) {
        if (&fit->rad && &fit->rad && &fit->rad && fit->rad.data) {
            fn_1_12FB0(fit->rad.data);
        }
        if (&fit->pts && &fit->pts) {
            fn_1_163D0(&fit->pts, 0);
        }
        if (del > 0) {
            fn_1_12FB0(fit);
        }
    }
    return fit;
}

M732_VECTOR *fn_1_1481C(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_12FB0(vec->data);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

M732_VECTOR *fn_1_148B0(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_12FB0(vec->data);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

/* As fn_1_14684 for one target. */
float fn_1_1493C(M732_CAMERA *cam, M732_FITVIEW *view, M732_FITTARGET *target)
{
    M732_VECTOR targets;
    M732_CAMFIT fit;
    float dist;
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_15930(&targets, 1, &target);
    M732_CamFitInit(&fit);
    fn_1_14B98(&fit, cam, view, &targets);
    dist = fit.dist;
    M732_CamFitKill(&fit);
    if (targets.data) {
        fn_1_12FB0(targets.data);
    }
    return dist;
}

M732_VECTOR *fn_1_14A78(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_12FB0(vec->data);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

M732_VECTOR *fn_1_14B0C(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_12FB0(vec->data);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

void fn_1_14B98(M732_CAMFIT *fit, M732_CAMERA *cam, M732_FITVIEW *view, M732_VECTOR *targets)
{
    if (fn_1_14C28(fit, cam, targets) > 0) {
        fn_1_14DF0(fit, view);
        fn_1_14F90(fit);
        fn_1_15268(fit);
        fn_1_1533C(fit, view);
        fn_1_1564C(fit, cam);
    }
}

/* Collects the targets with a radius, in view space. */
s32 fn_1_14C28(M732_CAMFIT *fit, M732_CAMERA *cam, M732_VECTOR *targets)
{
    s32 num = targets->size;
    s32 i;
    if (num <= 0) {
        return 0;
    }
    C_MTXLookAt(fit->view, &cam->pos, &cam->up, &cam->target);
    fn_1_16374(&fit->pts);
    fit->rad.size = 0;
    fn_1_16150(&fit->pts, num);
    fn_1_15A28(&fit->rad, num);
    for (i = 0; i < num; i++) {
        M732_FITTARGET *target = ((M732_FITTARGET **)targets->data)[i];
        float radius = target->radius;
        if (!(radius <= 0.0f)) {
            fn_1_15B5C(&fit->pts, (HuVecF *)fit->pts.data + fit->pts.size, 1, &target->pos);
            fn_1_4CC0(&fit->rad, (u32 *)fit->rad.data + fit->rad.size, 1, (u32 *)&radius);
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

void fn_1_14DF0(M732_CAMFIT *fit, M732_FITVIEW *view)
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
void fn_1_14F90(M732_CAMFIT *fit)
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

void fn_1_15268(M732_CAMFIT *fit)
{
    fit->halfW = (fit->maxX - fit->minX) * 0.5f / fit->scaleX;
    fit->halfH = (fit->maxY - fit->minY) * 0.5f / fit->scaleY;
    fit->dist = (fit->halfW > fit->halfH) ? fit->halfW : fit->halfH;
}

/* Widens the bounds to the view's aspect ratio and adds the margins. */
void fn_1_1533C(M732_CAMFIT *fit, M732_FITVIEW *view)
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
void fn_1_1564C(M732_CAMFIT *fit, M732_CAMERA *cam)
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

void fn_1_15714(M732_FITVIEW *view)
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
void fn_1_157A8(M732_FITVIEW *view, u16 bit)
{
    float fov;
    float near;
    float far;
    Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
    Hu3DCameraPerspectiveSet(bit, 57.29578f * view->fov, near, far, view->w / view->h);
}

/* Reads the fov of a Hu3D camera into the view (in radians). */
void fn_1_15820(M732_FITVIEW *view, u16 bit)
{
    float tmp;
    Hu3DCameraPerspectiveGet(bit, &view->fov, &tmp, &tmp);
    view->fov = 0.017453292f * view->fov;
}

M732_VECTOR *fn_1_15878(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_163D0(vec, 0);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

M732_VECTOR *fn_1_158D8(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_163D0(vec, 0);
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

void fn_1_15930(M732_VECTOR *vec, s32 num, void *value)
{
    if (num) {
        u32 *data;
        u32 n;
        if ((u32)num > 0x3FFFFFFF) {
            fprintf(M732_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_12EB0(num * 4);
        if (data == NULL) {
            fprintf(M732_STDERR, "Memory allocation failure");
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
void fn_1_15A28(M732_VECTOR *vec, u32 num)
{
    M732_VectorReserve(vec, num, 4, 0x3FFFFFFF);
}

void fn_1_15B5C(M732_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    M732_VectorInsert(vec, pos, num, value, sizeof(HuVecF), 0x15555555);
}

void fn_1_16150(M732_VECTOR *vec, u32 num)
{
    M732_VectorReserve(vec, num, sizeof(HuVecF), 0x15555555);
}

void fn_1_16374(M732_VECTOR *vec)
{
    vec->size = 0;
}

void *fn_1_163D0(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        vec->size = 0;
        if (vec->data) {
            fn_1_12FB0(vec->data);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}
/* from m756DLL lib fn_1_15498 */
extern void *lbl_1_data_888[8];
M732_CAMMOTION *fn_1_16474(M732_CAMMOTION *cam, u32 dataNum, u16 camBit)
{
    cam->model.id = -1;
    fn_1_1DDC0(&cam->listener, 1002);
    cam->vtbl = lbl_1_data_888;
    cam->listener.vtbl = &lbl_1_data_888[2];
    cam->motion = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_1659C(cam, camBit);
    fn_1_21F3C(&cam->model, 0x40000002);
    return cam;
}

/* from m756DLL lib fn_1_15530 */
M732_CAMMOTION *fn_1_1650C(M732_CAMMOTION *cam, s16 del)
{
    if (cam) {
        cam->vtbl = lbl_1_data_888;
        cam->listener.vtbl = &lbl_1_data_888[2];
        Hu3DMotionKill(cam->motion);
        fn_1_1DE9C(&cam->listener, 0);
        if (cam) {
            fn_1_21EF4(&cam->model, -1);
        }
        if (del > 0) {
            fn_1_12FB0(cam);
        }
    }
    return cam;
}

/* from m756DLL lib fn_1_155C0 */
void fn_1_1659C(M732_CAMMOTION *cam, u16 camBit)
{
    fn_1_21EF4(&cam->model, Hu3DModelCameraCreate(cam->motion, camBit));
    Hu3DCameraMotionStart(cam->model.id, camBit);
    fn_1_222D0(&cam->model, 0);
    fn_1_23098(&cam->model, 1.0f, 1);
}

/* from m756DLL lib fn_1_1564C */
void fn_1_16628(M732_CAMMOTION *cam, u16 camBit)
{
    if (fn_1_166D8(cam)) {
        Hu3DCameraMotionOn(cam->model.id, camBit);
    }
}

/* from m756DLL lib fn_1_156A8 */
void fn_1_16684(M732_CAMMOTION *cam)
{
    if (fn_1_166D8(cam)) {
        Hu3DCameraMotionOff(cam->model.id);
    }
}

/* from m756DLL lib fn_1_17CAC */
u8 fn_1_166D8(M732_CAMMOTION *cam)
{
    return cam->model.id != -1;
}

/* from m756DLL lib fn_1_15730 */
float fn_1_1670C(M732_CAMMOTION *cam)
{
    float max;
    if (cam->model.id == -1) {
        return 0.0f;
    }
    max = fn_1_22FFC(&cam->model);
    return fn_1_22F10(&cam->model) / max;
}

/* from m756DLL lib fn_1_157A8 */
void fn_1_16784(M732_CAMMOTION *cam)
{
    if (cam->model.id != -1 && fn_1_23240(&cam->model)) {
        fn_1_21EF4(&cam->model, -1);
    }
}

/* from m756DLL lib fn_1_15808 */
void fn_1_167E4(M732_LISTENER *listener)
{
    fn_1_16784((M732_CAMMOTION *)((u8 *)listener - 4));
}

/* from m756DLL lib fn_1_15810 */
M732_CAMMOTION *fn_1_167EC(M732_LISTENER *listener, s16 del)
{
    return fn_1_1650C((M732_CAMMOTION *)((u8 *)listener - 4), del);
}

/* from m756DLL lib fn_1_15818 */
M732_MODEL *fn_1_167F4(M732_MODEL *model, s16 del)
{
    if (model) {
        fn_1_21EF4(model, -1);
        if (del > 0) {
            fn_1_12FB0(model);
        }
    }
    return model;
}
/* camera motion vtable: rtti words, then dtor/event entries */
void *lbl_1_data_888[8] = { NULL, NULL, NULL, NULL, fn_1_167EC, fn_1_167E4, fn_1_1650C, fn_1_16784 };



/* ---- camera_ut1.cpp ---- */

static inline void M732_CamFromQuat(M732_CAMERA *cam, HuVecF *pos, Quaternion *rot)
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

/* Motion names by the low 16 bits of their data number, for the warning in fn_1_170D8. */
char *lbl_1_data_1114[196] = {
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

M732_CHARMODEL *fn_1_1684C(M732_CHARMODEL *chr, s32 charNo, s32 type)
{
    fn_1_21C7C(&chr->model, charNo, type);
    chr->charNo = charNo;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    CharMotionDataClose(chr->charNo);
    return chr;
}

M732_VECTOR *fn_1_168D8(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_1791C(vec, 0);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

M732_VECTOR *fn_1_16938(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1791C(vec, 0);
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

M732_CHARMODEL *fn_1_16990(M732_CHARMODEL *chr)
{
    chr->model.id = -1;
    chr->charNo = -1;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    return chr;
}

M732_CHARMODEL *fn_1_169E8(M732_CHARMODEL *chr, s16 del)
{
    if (chr) {
        M732_CHARMOTFUNC func;
        func.func = CharMotionKill;
        func.charNo = chr->charNo;
        fn_1_1726C(chr->motions.data, (M732_CHARMOT *)chr->motions.data + chr->motions.size, &func);
        CharMotionDataClose(chr->charNo);
        if (&chr->motions && &chr->motions) {
            fn_1_1791C(&chr->motions, 0);
        }
        if (chr && chr) {
            fn_1_21EF4(&chr->model, -1);
        }
        if (del > 0) {
            fn_1_12FB0(chr);
        }
    }
    return chr;
}

void fn_1_16AFC(M732_CHARMODEL *chr, s16 id, s32 charNo)
{
    fn_1_21EF4(&chr->model, id);
    chr->charNo = charNo;
}

static inline s16 M732_CharMotAdd(M732_CHARMODEL *chr, u32 dataNum)
{
    s16 motId = CharMotionCreate(chr->charNo, dataNum);
    M732_CHARMOT entry;
    entry.dataNum = dataNum;
    entry.motId = motId;
    fn_1_172E4(&chr->motions, (M732_CHARMOT *)chr->motions.data + chr->motions.size, 1, &entry);
    CharMotionDataClose(chr->charNo);
    return motId;
}

void fn_1_16B40(M732_CHARMODEL *chr, u32 dataNum)
{
    M732_CharMotAdd(chr, dataNum);
}

void fn_1_16BD0(M732_CHARMODEL *chr, u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    u32 *p;
    for (p = dataNum; p != end; p++) {
        M732_CharMotAdd(chr, *p);
    }
}

void fn_1_16C88(M732_CHARMODEL *chr, u32 dataNum, u32 attr)
{
    s16 cur;
    s16 motId;
    if (CharMotionEndCheck(chr->charNo)) {
        cur = -1;
    }
    else {
        cur = Hu3DMotionIDGet(chr->model.id);
    }
    motId = fn_1_170D8(chr, dataNum);
    if (motId != cur) {
        CharMotionSet(chr->charNo, motId);
        fn_1_21F74(&chr->model, (0x40000007 & ~attr) | 0x40000000);
        fn_1_21F3C(&chr->model, attr & 0x40000007);
    }
}

void fn_1_16D58(M732_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr)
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
    motId = fn_1_170D8(chr, dataNum);
    if (motId != cur) {
        CharModelAttrSet(chr->charNo, 0x40000002);
        CharMotionShiftSet(chr->charNo, motId, shift, start, attr);
    }
}

void fn_1_16E48(M732_CHARMODEL *chr, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_170D8(chr, dataNum), attr);
}

void fn_1_16E84(M732_CHARMODEL *chr, float time)
{
    CharMotionTimeSet(chr->charNo, time);
}

float fn_1_16EC0(M732_CHARMODEL *chr)
{
    if (CharMotionShiftIDGet(chr->charNo) >= 0) {
        return CharMotionShiftTimeGet(chr->charNo) - 1.0f;
    }
    return CharMotionTimeGet(chr->charNo);
}

float fn_1_16F2C(M732_CHARMODEL *chr)
{
    return CharMotionMaxTimeGet(chr->charNo);
}

u8 fn_1_16F60(M732_CHARMODEL *chr)
{
    return CharMotionEndCheck(chr->charNo) != 0;
}

u32 fn_1_16FA4(M732_CHARMODEL *chr)
{
    return (u32)(s32)(s16)CharMotionShiftIDGet(chr->charNo) >> 31;
}

void fn_1_16FE0(M732_CHARMODEL *chr, u32 dataNum)
{
    s16 id = chr->model.id;
    Hu3DMotionOverlaySet(id, fn_1_170D8(chr, dataNum));
}

void fn_1_17034(M732_CHARMODEL *chr)
{
    CharModelAttrReset(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 1);
}

void fn_1_1707C(M732_CHARMODEL *chr)
{
    CharModelAttrSet(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 0);
}

u8 fn_1_170C4(M732_CHARMOT *entry, u32 dataNum)
{
    return entry->dataNum == dataNum;
}

/* Motion id for a data number, loading it the first time it is asked for. */
s16 fn_1_170D8(M732_CHARMODEL *chr, u32 dataNum)
{
    M732_CHARMOT *begin = chr->motions.data;
    M732_CHARMOT *end = begin + chr->motions.size;
    M732_CHARMOT *it;
    for (it = begin; it != end; it++) {
        if (fn_1_170C4(it, dataNum)) {
            break;
        }
    }
    if (it == end) {
        printf("****** Requested %s is not registered.\n", lbl_1_data_1114[dataNum & 0xFFFF]);
        M732_CharMotAdd(chr, dataNum);
        return ((M732_CHARMOT *)chr->motions.data)[chr->motions.size - 1].motId;
    }
    return it->motId;
}

void fn_1_1726C(M732_CHARMOT *begin, M732_CHARMOT *end, M732_CHARMOTFUNC *func)
{
    for (; begin != end; begin++) {
        func->func(func->charNo, begin->motId);
    }
}

void fn_1_172E4(M732_VECTOR *vec, M732_CHARMOT *pos, s32 num, M732_CHARMOT *value)
{
    M732_VectorInsert(vec, pos, num, value, sizeof(M732_CHARMOT), 0x1FFFFFFF);
}

void *fn_1_1791C(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_179A8(vec);
        if (vec->data) {
            fn_1_12FB0(vec->data);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

void fn_1_179A8(M732_VECTOR *vec)
{
    vec->size = 0;
}

/* ---- debug.cpp ---- */

void fn_1_17A04(void) { }

void fn_1_17A08(void) { }

M732_DEBUGCAM *fn_1_17A0C(M732_DEBUGCAM *dbg)
{
    dbg->flag7 = 0;
    dbg->flag6 = 0;
    dbg->flag5 = 1;
    fn_1_14414(&dbg->cam);
    return dbg;
}

void fn_1_17A70(M732_DEBUGCAM *dbg, s32 a, s32 b) { }

M732_CAMERA *fn_1_17A74(M732_CAMERA *dst, M732_CAMERA *src)
{
    *dst = *src;
    return dst;
}

/* ---- event.cpp: CEventBroadcaster and its std::map / std::set / priority_queue code ---- */

M732_BROADCASTER *lbl_1_bss_90;
void *lbl_1_bss_20;

/* CEventReceiver vtables: slot 3 is OnEvent, pure in the base. */
void *lbl_1_data_14C0[4] = { NULL, NULL, fn_1_188A8, NULL };
extern void *lbl_1_data_124[];

#define M732_SET_END(set) ((M732_TREENODE *)&(set)->root)
#define M732_SET_PARENT(node, parent) ((node)->parentColor = (u32)(parent) | ((node)->parentColor & 1))

static inline M732_TREENODE *M732_TreeMin(M732_TREENODE *node)
{
    while (node->left) {
        node = node->left;
    }
    return node;
}

/* In-order successor; the header (end) follows the last node. */
static inline M732_TREENODE *M732_TreeNext(M732_TREENODE *node)
{
    M732_TREENODE *parent;
    if (node->right) {
        return M732_TreeMin(node->right);
    }
    while (node != (parent = M732_TREE_PARENT(node))->left) {
        node = parent;
    }
    return parent;
}

/* Links a new node under parent and rebalances. */
static inline void M732_TreeLink(u32 *size, M732_TREENODE **rootp, M732_TREENODE **leftmostp, M732_TREENODE *parent, u8 left,
    u8 leftmost, M732_TREENODE *node)
{
    node->right = NULL;
    node->left = NULL;
    M732_SET_PARENT(node, parent);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    (*size)++;
    fn_1_125B8(node, *rootp);
    if (leftmost) {
        *leftmostp = node;
    }
}

static inline void M732_BroadcasterInit(M732_BROADCASTER *bc)
{
    u8 comp;
    u8 alloc;
    u8 qcomp;
    M732_VECTOR empty;
    fn_1_19BF0(&bc->channels, &comp, &alloc);
    empty.cap = 0;
    empty.size = 0;
    empty.data = NULL;
    fn_1_1CB08(&bc->queue, &qcomp, &empty);
    fn_1_1C084(&empty, 0);
    lbl_1_bss_90 = bc;
    bc->frame = 0;
    bc->time = 0.0f;
}

M732_BROADCASTER *fn_1_17AD4(M732_BROADCASTER *bc)
{
    M732_BroadcasterInit(bc);
    return bc;
}

M732_EVQUEUE *fn_1_17B8C(M732_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue && queue) {
            fn_1_1C084(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_12FB0(queue);
        }
    }
    return queue;
}

M732_EVQUEUE *fn_1_17BF4(M732_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue) {
            fn_1_1C084(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_12FB0(queue);
        }
    }
    return queue;
}

M732_VECTOR *fn_1_17C54(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1C084(vec, 0);
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

M732_TREE *fn_1_17CAC(M732_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_192BC(map, (M732_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_12FB0(map);
        }
    }
    return map;
}

static inline void M732_BroadcasterKill(M732_BROADCASTER *bc)
{
    lbl_1_bss_90 = NULL;
    if (&bc->queue && &bc->queue && &bc->queue) {
        fn_1_1C084(&bc->queue.events, 0);
    }
    if (bc && bc && bc->channels.root) {
        fn_1_192BC(&bc->channels, (M732_CHNODE *)bc->channels.root);
    }
}

M732_BROADCASTER *fn_1_17D30(M732_BROADCASTER *bc, s16 del)
{
    if (bc) {
        M732_BroadcasterKill(bc);
        if (del > 0) {
            fn_1_12FB0(bc);
        }
    }
    return bc;
}

/* Subscribes value to channel ch, adding the channel the first time. */
void fn_1_17DFC(M732_TREE *map, s32 ch, void *value)
{
    M732_INSRESULT result;
    M732_CHNODE *it;
    fn_1_190F8(&it, map, &ch);
    if (it == (M732_CHNODE *)M732_TREE_END(map)) {
        M732_SET set;
        M732_CHPAIR pair;
        M732_CHPAIR copy;
        M732_INSRESULT ins;
        u8 comp;
        u8 alloc;
        fn_1_1A2D0(&set, &comp, &alloc);
        fn_1_1BD2C(&pair, ch, &set);
        copy.ch = pair.ch;
        fn_1_1A1CC(&copy.set, &pair.set);
        fn_1_19A9C(&ins, map, &copy);
        it = ins.node;
        if (copy.set.root) {
            fn_1_19C30(&copy.set, copy.set.root);
        }
        if (pair.set.root) {
            fn_1_19C30(&pair.set, pair.set.root);
        }
        if (set.root) {
            fn_1_19C30(&set, set.root);
        }
    }
    fn_1_1A090(&result, &it->set, &value);
}

M732_CHPAIR *fn_1_17FA8(M732_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_19C30(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_12FB0(pair);
        }
    }
    return pair;
}

M732_CHPAIR *fn_1_1803C(M732_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_19C30(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_12FB0(pair);
        }
    }
    return pair;
}

/* Unsubscribes value from every channel. */
void fn_1_180D0(M732_TREE *map, void *value)
{
    M732_TREENODE *it = map->leftmost;
    M732_TREENODE *end = M732_TREE_END(map);
    while (it != end) {
        fn_1_1905C(&((M732_CHNODE *)it)->set, &value);
        fn_1_19204(&it);
    }
}

void *fn_1_18160(void *owner)
{
    M732_BROADCASTER *bc;
    lbl_1_bss_20 = owner;
    bc = fn_1_12EB0(sizeof(M732_BROADCASTER));
    if (bc) {
        M732_BroadcasterInit(bc);
    }
    return owner;
}

void *fn_1_18234(void *owner, s16 del)
{
    if (owner) {
        M732_BROADCASTER *bc = lbl_1_bss_90;
        if (bc) {
            M732_BroadcasterKill(bc);
            fn_1_12FB0(bc);
        }
        if (owner) {
            lbl_1_bss_20 = NULL;
        }
        if (del > 0) {
            fn_1_12FB0(owner);
        }
    }
    return owner;
}

/* Advances the clock one frame and delivers the queued messages that are due. */
void fn_1_18338(void)
{
    M732_BROADCASTER *bc = lbl_1_bss_90;
    float time;
    if (bc) {
        bc->frame++;
        time = fn_1_1BE64(bc->frame);
        bc->time = time;
        while (bc->queue.events.size) {
            M732_EVENT *event = bc->queue.events.data;
            if (event->time > time) {
                break;
            }
            fn_1_18408(bc, (M732_EVMSG *)event);
            fn_1_1C9F0(&bc->queue);
        }
    }
}

static inline void M732_Dispatch(M732_BROADCASTER *bc, M732_EVMSG *msg)
{
    M732_CHNODE *it;
    fn_1_190F8(&it, &bc->channels, &msg->ch);
    if (it != (M732_CHNODE *)M732_TREE_END(&bc->channels) && it->set.size) {
        M732_EVFUNC func;
        M732_TREENODE *node;
        M732_TREENODE *end = M732_SET_END(&it->set);
        func.func = fn_1_185D0;
        func.msg = msg;
        for (node = it->set.leftmost; node != end; fn_1_19204(&node)) {
            func.func((M732_EVRECV *)node->key, func.msg);
        }
    }
    else {
        printf("CEventBroadcaster::WARNING\nlistener not found in ch.%d\n", msg->ch);
    }
}

void fn_1_18408(M732_BROADCASTER *bc, M732_EVMSG *msg)
{
    M732_Dispatch(bc, msg);
}

u8 fn_1_185D0(M732_EVRECV *recv, M732_EVMSG *msg)
{
    ((void (*)(M732_EVRECV *, M732_EVMSG *))recv->vtbl[3])(recv, msg);
    return 0;
}

static inline void M732_Send(M732_EVMSG *msg, float delay)
{
    M732_BROADCASTER *bc = lbl_1_bss_90;
    if (bc) {
        if (delay > 0.0f) {
            M732_EVENT event;
            float time = bc->time + delay;
            event.ch = msg->ch;
            event.p1 = msg->p1;
            event.p2 = msg->p2;
            event.time = time;
            fn_1_1CA74(&bc->queue, &event);
        }
        else {
            M732_Dispatch(bc, msg);
        }
    }
}

void fn_1_18610(M732_EVMSG *msg, float delay)
{
    M732_Send(msg, delay);
}

/* CEventReceiver ctor and dtor. */
M732_EVRECV *fn_1_1888C(M732_EVRECV *recv)
{
    recv->vtbl = lbl_1_data_124;
    recv->vtbl = lbl_1_data_14C0;
    return recv;
}

M732_EVRECV *fn_1_188A8(M732_EVRECV *recv, s16 del)
{
    if (recv) {
        M732_BROADCASTER *bc;
        recv->vtbl = lbl_1_data_14C0;
        bc = lbl_1_bss_90;
        if (bc) {
            fn_1_180D0(&bc->channels, recv);
        }
        if (recv) {
            recv->vtbl = lbl_1_data_124;
        }
        if (del > 0) {
            fn_1_12FB0(recv);
        }
    }
    return recv;
}

void fn_1_18994(M732_EVRECV *recv, s32 ch)
{
    fn_1_17DFC(&lbl_1_bss_90->channels, ch, recv);
}

void fn_1_189E8(s32 ch, s32 p1, s32 p2, float delay)
{
    M732_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = p2;
    M732_Send(&msg, delay);
}

void fn_1_18CAC(s32 ch, s32 p1, float delay)
{
    M732_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = 0;
    M732_Send(&msg, delay);
}

M732_TREE *fn_1_18F64(M732_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_192BC(map, (M732_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_12FB0(map);
        }
    }
    return map;
}

M732_SET *fn_1_18FE0(M732_SET *set, s16 del)
{
    if (set) {
        if (set->root) {
            fn_1_19C30(set, set->root);
        }
        if (del > 0) {
            fn_1_12FB0(set);
        }
    }
    return set;
}

/* set::erase(value): 1 if it was there. */
u8 fn_1_1905C(M732_SET *set, void **value)
{
    M732_TREENODE *it;
    fn_1_1A310(&it, set, value);
    if (it == M732_SET_END(set)) {
        return 0;
    }
    fn_1_1AE10(set, &it);
    return 1;
}

/* map::find (signed keys). */
void fn_1_190F8(M732_CHNODE **result, M732_TREE *map, s32 *ch)
{
    M732_CHNODE *node = (M732_CHNODE *)map->root;
    M732_CHNODE *lower = (M732_CHNODE *)M732_TREE_END(map);
    while (node) {
        if (!(node->ch < *ch)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == (M732_CHNODE *)M732_TREE_END(map) || *ch < lower->ch) {
        *result = (M732_CHNODE *)M732_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* iterator++ */
void fn_1_19204(M732_TREENODE **it)
{
    *it = M732_TreeNext(*it);
}

/* Destroys a channel subtree with its listener sets. */
void fn_1_192BC(M732_TREE *map, M732_CHNODE *node)
{
    if (node->left) {
        fn_1_192BC(map, node->left);
    }
    if (node->right) {
        fn_1_192BC(map, node->right);
    }
    fn_1_17FA8((M732_CHPAIR *)&node->ch, -1);
    fn_1_12FB0(node);
}

void *fn_1_19A84(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_19A8C(void *tree)
{
    return tree;
}

void *fn_1_19A90(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_19A98(void *tree)
{
    return tree;
}

/* map::insert(pair) */
void fn_1_19A9C(M732_INSRESULT *result, M732_TREE *map, void *pair)
{
    M732_CHPAIR *value = pair;
    M732_CHNODE *found = NULL;
    M732_CHNODE *parent = (M732_CHNODE *)M732_TREE_END(map);
    M732_CHNODE *node = (M732_CHNODE *)map->root;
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
        result->node = fn_1_1A3F8(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void *fn_1_19BF0(M732_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M732_TREE_END(map);
    return map;
}

void fn_1_19C30(M732_SET *set, M732_TREENODE *node)
{
    if (node->left) {
        fn_1_19C30(set, node->left);
    }
    if (node->right) {
        fn_1_19C30(set, node->right);
    }
    fn_1_12FB0(node);
}

/* set::insert(value) */
void fn_1_1A090(M732_INSRESULT *result, M732_SET *set, void **value)
{
    M732_TREENODE *found = NULL;
    M732_TREENODE *parent = M732_SET_END(set);
    M732_TREENODE *node = set->root;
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
        result->node = fn_1_1A538(set, parent, left, leftmost, value);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

/* set copy constructor */
M732_SET *fn_1_1A1CC(M732_SET *dst, M732_SET *src)
{
    dst->size = src->size;
    dst->root = src->root;
    dst->leftmost = src->leftmost;
    if (src->root) {
        dst->root = fn_1_1A684(dst, src->root);
        M732_SET_PARENT(dst->root, M732_SET_END(dst));
        dst->leftmost = M732_TreeMin(dst->root);
    }
    else {
        dst->leftmost = M732_SET_END(dst);
    }
    return dst;
}

void *fn_1_1A2D0(M732_SET *set, u8 *comp, u8 *alloc)
{
    set->size = 0;
    set->root = NULL;
    set->leftmost = M732_SET_END(set);
    return set;
}

/* set::find */
void fn_1_1A310(M732_TREENODE **result, M732_SET *set, void **value)
{
    M732_TREENODE *node = set->root;
    M732_TREENODE *lower = M732_SET_END(set);
    while (node) {
        if (!(node->key < (u32)*value)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M732_SET_END(set) || (u32)*value < lower->key) {
        *result = M732_SET_END(set);
    }
    else {
        *result = lower;
    }
}

M732_CHNODE *fn_1_1A3F8(M732_TREE *map, M732_CHNODE *parent, u8 left, u8 leftmost, void *pair)
{
    M732_CHNODE *node;
    if (map->size > (u32)-2) {
        fprintf(M732_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_12EB0(sizeof(M732_CHNODE));
    if (node == NULL) {
        fprintf(M732_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    fn_1_1BF10(&map->root, (M732_CHPAIR *)&node->ch, pair);
    M732_TreeLink(&map->size, &map->root, &map->leftmost, (M732_TREENODE *)parent, left, leftmost, (M732_TREENODE *)node);
    return node;
}

M732_TREENODE *fn_1_1A538(M732_SET *set, M732_TREENODE *parent, u8 left, u8 leftmost, void **value)
{
    M732_TREENODE *node;
    if (set->size > (u32)-2) {
        fprintf(M732_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_12EB0(0x10);
    if (node == NULL) {
        fprintf(M732_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = (u32)*value;
    }
    M732_TreeLink(&set->size, &set->root, &set->leftmost, parent, left, leftmost, node);
    return node;
}

/* Copies a listener subtree. */
M732_TREENODE *fn_1_1A684(M732_SET *set, M732_TREENODE *src)
{
    M732_TREENODE *node = fn_1_12EB0(0x10);
    if (node == NULL) {
        fprintf(M732_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    node->right = NULL;
    node->left = NULL;
    node->key = src->key;
    node->parentColor = (node->parentColor & ~1) | (src->parentColor & 1);
    if (src->left) {
        node->left = fn_1_1A684(set, src->left);
        M732_SET_PARENT(node->left, node);
    }
    if (src->right) {
        node->right = fn_1_1A684(set, src->right);
        M732_SET_PARENT(node->right, node);
    }
    return node;
}

void fn_1_1AD74(u32 *parentColor, u8 red)
{
    if (red) {
        *parentColor |= 1;
    }
    else {
        *parentColor &= ~1;
    }
}

void fn_1_1ADA0(M732_TREENODE *node, u8 red)
{
    if (red) {
        node->parentColor |= 1;
    }
    else {
        node->parentColor &= ~1;
    }
}

u8 fn_1_1ADCC(M732_TREENODE *node)
{
    return (node->parentColor & 1) != 0;
}

void fn_1_1ADFC(u32 *parentColor, M732_TREENODE *parent)
{
    *parentColor = (u32)parent | (*parentColor & 1);
}

/* set::erase(iterator) */
void fn_1_1AE10(M732_SET *set, M732_TREENODE **it)
{
    M732_TREENODE *node = *it;
    if (*it == set->leftmost) {
        *it = M732_TreeNext(*it);
        set->leftmost = *it;
    }
    fn_1_1AF4C(node, set->root);
    fn_1_12FB0(node);
    set->size--;
}

/* Unlinks z from the tree whose root is given and restores the red-black rules. */
void fn_1_1AF4C(M732_TREENODE *z, M732_TREENODE *root)
{
    M732_TREENODE *y = z;
    M732_TREENODE *x;
    M732_TREENODE *xParent;
    M732_TREENODE *w;
    M732_TREENODE *zParent;
    u32 color;

    if (y->left == NULL) {
        x = y->right;
    }
    else if (y->right == NULL) {
        x = y->left;
    }
    else {
        y = M732_TreeMin(y->right);
        x = y->right;
    }
    zParent = M732_TREE_PARENT(z);
    if (y != z) {
        M732_SET_PARENT(z->left, y);
        y->left = z->left;
        if (y != z->right) {
            xParent = M732_TREE_PARENT(y);
            if (x) {
                M732_SET_PARENT(x, xParent);
            }
            xParent->left = x;
            y->right = z->right;
            M732_SET_PARENT(z->right, y);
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
            M732_SET_PARENT(x, xParent);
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
    if (M732_TREE_RED(z)) {
        return;
    }
    while (x != root && (x == NULL || !M732_TREE_RED(x))) {
        if (x == xParent->left) {
            w = xParent->right;
            if (M732_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_12AC0(xParent, &root);
                w = xParent->right;
            }
            if ((w->left == NULL || !M732_TREE_RED(w->left)) && (w->right == NULL || !M732_TREE_RED(w->right))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M732_TREE_PARENT(xParent);
            }
            else {
                if (w->right == NULL || !M732_TREE_RED(w->right)) {
                    if (w->left) {
                        w->left->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_129F8(w, &root);
                    w = xParent->right;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->right) {
                    w->right->parentColor &= ~1;
                }
                fn_1_12AC0(xParent, &root);
                break;
            }
        }
        else {
            w = xParent->left;
            if (M732_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_129F8(xParent, &root);
                w = xParent->left;
            }
            if ((w->right == NULL || !M732_TREE_RED(w->right)) && (w->left == NULL || !M732_TREE_RED(w->left))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M732_TREE_PARENT(xParent);
            }
            else {
                if (w->left == NULL || !M732_TREE_RED(w->left)) {
                    if (w->right) {
                        w->right->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_12AC0(w, &root);
                    w = xParent->left;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->left) {
                    w->left->parentColor &= ~1;
                }
                fn_1_129F8(xParent, &root);
                break;
            }
        }
    }
    if (x) {
        x->parentColor &= ~1;
    }
}

void *fn_1_1BD2C(void *pair, s32 ch, M732_SET *set)
{
    M732_CHPAIR *p = pair;
    p->ch = ch;
    fn_1_1A1CC(&p->set, set);
    return p;
}

M732_SET *fn_1_1BD84(M732_SET *set, s16 del)
{
    if (set) {
        if (set && set->root) {
            fn_1_19C30(set, set->root);
        }
        if (del > 0) {
            fn_1_12FB0(set);
        }
    }
    return set;
}

void *fn_1_1BE08(void *owner, s16 del)
{
    if (owner) {
        lbl_1_bss_20 = NULL;
        if (del > 0) {
            fn_1_12FB0(owner);
        }
    }
    return owner;
}

/* Frames to seconds. */
float fn_1_1BE64(float frames)
{
    return 0.016666666666666666 * frames;
}

void fn_1_1BE7C(void *alloc) { }
void fn_1_1BE80(void *alloc) { }
void fn_1_1BE84(void *alloc) { }
void fn_1_1BE88(void *alloc) { }
void fn_1_1BE8C(void *alloc) { }

void fn_1_1BE90(void *alloc, void *ptr)
{
    fn_1_12FB0(ptr);
}

void fn_1_1BEB8(void *alloc) { }

void fn_1_1BEBC(void *alloc, void *ptr)
{
    fn_1_12FB0(ptr);
}

void fn_1_1BEE4(void *alloc, void *pair)
{
    fn_1_17FA8(pair, -1);
}

void fn_1_1BF10(void *alloc, M732_CHPAIR *dst, M732_CHPAIR *src)
{
    if (dst) {
        fn_1_1BF64(dst, src);
    }
}

void *fn_1_1BF64(M732_CHPAIR *dst, M732_CHPAIR *src)
{
    dst->ch = src->ch;
    fn_1_1BFB0(&dst->set, &src->set);
    return dst;
}

M732_SET *fn_1_1BFB0(M732_SET *dst, M732_SET *src)
{
    fn_1_1A1CC(dst, src);
    return dst;
}

void fn_1_1BFEC(void *alloc, u32 *ptr, u32 *value)
{
    if (ptr) {
        *ptr = *value;
    }
}

void *fn_1_1C020(void *alloc, u32 num)
{
    void *ptr = fn_1_12EB0(num * 16);
    if (ptr == NULL) {
        fprintf(M732_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    return ptr;
}

void *fn_1_1C084(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1C110(vec);
        if (vec->data) {
            fn_1_12FB0(vec->data);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

void fn_1_1C110(M732_VECTOR *vec)
{
    vec->size = 0;
}

/* vector::assign(first, last) into an empty vector */
void fn_1_1C16C(M732_VECTOR *vec, M732_EVENT *first, M732_EVENT *last, u8 *alloc)
{
    u32 num = last - first;
    if (num) {
        M732_EVENT *data;
        u32 i;
        if (num > 0x0FFFFFFF) {
            fprintf(M732_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_12EB0(num * sizeof(M732_EVENT));
        if (data == NULL) {
            fprintf(M732_STDERR, "Memory allocation failure");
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

void fn_1_1C2EC(M732_VECTOR *vec, M732_EVENT *pos, s32 num, M732_EVENT *value)
{
    M732_VectorInsert(vec, pos, num, value, sizeof(M732_EVENT), 0x0FFFFFFF);
}

/* priority_queue::pop */
void fn_1_1C9F0(M732_EVQUEUE *queue)
{
    u8 comp = queue->comp;
    M732_EVENT *data = queue->events.data;
    fn_1_1CD14(data, data + queue->events.size, &comp);
    queue->events.size--;
}

/* priority_queue::push */
void fn_1_1CA74(M732_EVQUEUE *queue, M732_EVENT *event)
{
    u8 comp;
    M732_EVENT *data;
    fn_1_1C2EC(&queue->events, (M732_EVENT *)queue->events.data + queue->events.size, 1, event);
    comp = queue->comp;
    data = queue->events.data;
    fn_1_1CBEC(data, data + queue->events.size, &comp);
}

M732_EVQUEUE *fn_1_1CB08(M732_EVQUEUE *queue, u8 *comp, M732_VECTOR *src)
{
    u8 alloc;
    u8 heapComp;
    M732_EVENT *data;
    queue->events.cap = 0;
    queue->events.size = 0;
    queue->events.data = NULL;
    data = src->data;
    fn_1_1C16C(&queue->events, data, data + src->size, &alloc);
    queue->comp = *comp;
    heapComp = queue->comp;
    data = queue->events.data;
    fn_1_1CE38(data, data + queue->events.size, &heapComp);
    return queue;
}

/* push_heap: the earliest time on top. */
void fn_1_1CBEC(M732_EVENT *first, M732_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 hole;
    s32 parent;
    M732_EVENT value;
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
void fn_1_1CD14(M732_EVENT *first, M732_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    M732_EVENT value;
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
        fn_1_1CFC0(first, num, 0, &value, comp);
    }
}

/* make_heap */
void fn_1_1CE38(M732_EVENT *first, M732_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 parent;
    if (num < 2) {
        return;
    }
    for (parent = (num - 2) / 2;; parent--) {
        s32 child = 2 * parent + 2;
        M732_EVENT value;
        if (child == num || first[child].time > first[child - 1].time) {
            child--;
        }
        if (first[parent].time > first[child].time) {
            value = first[parent];
            first[parent] = first[child];
            fn_1_1CFC0(first, num, child, &value, comp);
        }
        if (parent == 0) {
            break;
        }
    }
}

/* Sifts value down from hole. */
void fn_1_1CFC0(M732_EVENT *first, s32 len, s32 hole, M732_EVENT *value, u8 *comp)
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

M732_GOBJMAN *lbl_1_bss_1C;

void *lbl_1_data_1588[4] = { NULL, NULL, fn_1_1DE9C, NULL };

void *fn_1_1D0AC(void *a, void *b)
{
    return b;
}

void fn_1_1D0B4(char *msg)
{
    fprintf(M732_STDERR, msg);
    fn_800F6464();
}

/* ---- Event dispatcher: a receiver that passes each event on to the handlers registered for
 * its first parameter (a std::multimap<s32, handler *>). Not in m702. ---- */

void *lbl_1_data_1540[4] = { NULL, NULL, fn_1_1D184, fn_1_1D32C };

M732_EVDISPATCH *fn_1_1D0F0(M732_EVDISPATCH *disp, s32 ch)
{
    M732_TREE *tree;
    u8 comp;
    u8 alloc;

    fn_1_1888C(&disp->base);
    disp->base.vtbl = lbl_1_data_1540;
    tree = fn_1_12EB0(sizeof(M732_TREE));
    if (tree != NULL) {
        tree = fn_1_1DC10(tree, &comp, &alloc);
    }
    disp->handlers = tree;
    fn_1_18994(&disp->base, ch);
    return disp;
}

static inline void M732_HandlersKill(M732_TREE *tree)
{
    if (tree != NULL) {
        if (tree != NULL && tree != NULL && tree->root != NULL) {
            fn_1_1D6D0(tree, tree->root);
        }
        fn_1_12FB0(tree);
    }
}

M732_EVDISPATCH *fn_1_1D184(M732_EVDISPATCH *disp, s16 del)
{
    M732_TREE *tree;
    M732_TREENODE *it;
    M732_TREENODE *end;
    M732_EVHANDLER *handler;

    if (disp != NULL) {
        disp->base.vtbl = lbl_1_data_1540;
        tree = disp->handlers;
        it = tree->leftmost;
        end = M732_TREE_END(tree);
        while (it != end) {
            handler = it->value;
            if (handler != NULL) {
                handler = ((M732_EVHANDLER *(*)(M732_EVHANDLER *, s16))handler->vtbl[2])(handler, 1);
            }
            fn_1_19204(&it);
        }
        if (&disp->handlers != NULL) {
            M732_HandlersKill(disp->handlers);
        }
        fn_1_188A8(&disp->base, 0);
        if (del > 0) {
            fn_1_12FB0(disp);
        }
    }
    return disp;
}

/* Registers handler for events whose first parameter is key. */
void fn_1_1D2C4(M732_EVDISPATCH *disp, M732_EVHANDLER *handler, s32 key)
{
    M732_TREEPAIR pair;
    M732_TREENODE *result;

    pair.key = key;
    pair.value = handler;
    fn_1_1DB3C(&result, disp->handlers, &pair);
}

void fn_1_1D32C(M732_EVDISPATCH *disp, M732_EVMSG *msg)
{
    M732_TREE *tree = disp->handlers;
    M732_TREENODE *it;
    M732_TREENODE *last;
    M732_EVHANDLER *handler;

    fn_1_1D5A0(&it, tree, &msg->p1);
    fn_1_1D638(&last, tree, &msg->p1);
    while (it != last) {
        handler = it->value;
        ((void (*)(M732_EVHANDLER *, M732_EVMSG *))handler->vtbl[3])(handler, msg);
        fn_1_19204(&it);
    }
}

M732_TREE **fn_1_1D3D4(M732_TREE **owner, s16 del)
{
    if (owner != NULL) {
        M732_HandlersKill(*owner);
        if (del > 0) {
            fn_1_12FB0(owner);
        }
    }
    return owner;
}

M732_TREE *fn_1_1D474(M732_TREE *tree, s16 del)
{
    if (tree != NULL) {
        if (tree != NULL && tree->root != NULL) {
            fn_1_1D6D0(tree, tree->root);
        }
        if (del > 0) {
            fn_1_12FB0(tree);
        }
    }
    return tree;
}

void fn_1_1D4F8(void *alloc, M732_TREENODE *node)
{
    fn_1_12FB0(node);
}

void fn_1_1D520(void *alloc, M732_TREEPAIR *pair) { }

M732_TREE *fn_1_1D524(M732_TREE *tree, s16 del)
{
    if (tree != NULL) {
        if (tree->root != NULL) {
            fn_1_1D6D0(tree, tree->root);
        }
        if (del > 0) {
            fn_1_12FB0(tree);
        }
    }
    return tree;
}

/* lower_bound */
M732_TREENODE **fn_1_1D5A0(M732_TREENODE **result, M732_TREE *tree, s32 *key)
{
    M732_TREENODE *node = tree->root;
    M732_TREENODE *lower = M732_TREE_END(tree);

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
M732_TREENODE **fn_1_1D638(M732_TREENODE **result, M732_TREE *tree, s32 *key)
{
    M732_TREENODE *node = tree->root;
    M732_TREENODE *upper = M732_TREE_END(tree);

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
void fn_1_1D6D0(M732_TREE *tree, M732_TREENODE *node)
{
    if (node->left != NULL) {
        fn_1_1D6D0(tree, node->left);
    }
    if (node->right != NULL) {
        fn_1_1D6D0(tree, node->right);
    }
    fn_1_1D520(fn_1_1DB38(tree), (M732_TREEPAIR *)&node->key);
    fn_1_1D4F8(fn_1_1DB30(tree), node);
}

void *fn_1_1DB30(M732_TREE *tree)
{
    return &tree->root;
}

void *fn_1_1DB38(M732_TREE *tree)
{
    return tree;
}

/* insert (equal keys allowed) */
M732_TREENODE **fn_1_1DB3C(M732_TREENODE **result, M732_TREE *tree, M732_TREEPAIR *pair)
{
    M732_TREENODE *parent = M732_TREE_END(tree);
    M732_TREENODE *node = tree->root;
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
    *result = fn_1_1DC50(tree, parent, left, leftmost, pair);
    return result;
}

M732_TREE *fn_1_1DC10(M732_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M732_TREE_END(tree);
    return tree;
}

M732_TREENODE *fn_1_1DC50(M732_TREE *tree, M732_TREENODE *parent, u8 left, u8 leftmost, M732_TREEPAIR *pair)
{
    M732_TREENODE *node;

    if (tree->size > (u32)-2) {
        fprintf(M732_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_12EB0(sizeof(M732_TREENODE));
    if (node == NULL) {
        fprintf(M732_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M732_TreeLink(&tree->size, &tree->root, &tree->leftmost, parent, left, leftmost, node);
    return node;
}

void fn_1_1DDB8(void *alloc) { }

void fn_1_1DDBC(void *alloc) { }

/* CEventListener: a list node in the game object manager under its event id. */
M732_LISTENER *fn_1_1DDC0(M732_LISTENER *obj, s32 eventId)
{
    fn_1_20460(&obj->node);
    obj->vtbl = lbl_1_data_1588;
    obj->eventId = eventId;
    fn_1_1E244(lbl_1_bss_1C, obj);
    return obj;
}

M732_LISTENER *fn_1_1DE44(M732_LISTENER *obj, s16 del)
{
    if (obj) {
        fn_1_2046C(&obj->node, 0);
        if (del > 0) {
            fn_1_12FB0(obj);
        }
    }
    return obj;
}

M732_LISTENER *fn_1_1DE9C(M732_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_1588;
        if (obj) {
            fn_1_2046C(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_12FB0(obj);
        }
    }
    return obj;
}

M732_GOBJMAN *fn_1_1DF08(M732_GOBJMAN *man)
{
    u8 comp[6];
    lbl_1_bss_1C = man;
    fn_1_1F6FC(&man->lists, &comp[4], &comp[5]);
    fn_1_1FCFC(&man->pre, &comp[2], &comp[3]);
    fn_1_1FCFC(&man->post, &comp[0], &comp[1]);
    return man;
}

M732_TREE *fn_1_1DF94(M732_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1F73C(map, map->root);
        }
        if (del > 0) {
            fn_1_12FB0(map);
        }
    }
    return map;
}

/* Deletes every object still registered, then the lists and the hooks. */
M732_GOBJMAN *fn_1_1E018(M732_GOBJMAN *man, s16 del)
{
    if (man) {
        M732_TREENODE *it = man->lists.leftmost;
        M732_TREENODE *end = M732_TREE_END(&man->lists);
        while (it != end) {
            M732_LINKNODE *head = it->value;
            M732_LINKNODE *head2;
            while (!(head->next == head && head->next == head->prev)) {
                M732_LISTENER *obj = (M732_LISTENER *)head->prev;
                if (obj) {
                    ((void *(*)(M732_LISTENER *, s16))obj->vtbl[2])(obj, 1);
                }
            }
            head2 = it->value;
            if (head2) {
                fn_1_2046C(head2, 0);
                fn_1_12FB0(head2);
            }
            fn_1_19204(&it);
        }
        if (&man->post && &man->post && man->post.root) {
            fn_1_1F73C(&man->post, man->post.root);
        }
        if (&man->pre && &man->pre && man->pre.root) {
            fn_1_1F73C(&man->pre, man->pre.root);
        }
        if (man && man && man->lists.root) {
            fn_1_1F13C(&man->lists, man->lists.root);
        }
        if (man) {
            lbl_1_bss_1C = NULL;
        }
        if (del > 0) {
            fn_1_12FB0(man);
        }
    }
    return man;
}

/* Adds obj to the list of its event id, making the list the first time. */
void fn_1_1E244(M732_GOBJMAN *man, M732_LISTENER *obj)
{
    M732_TREENODE *it;
    s32 id = obj->eventId;
    fn_1_1ECB8(&it, &man->lists, &id);
    if (it == M732_TREE_END(&man->lists)) {
        M732_LINKNODE *head = fn_1_12EB0(sizeof(M732_LINKNODE));
        M732_TREEPAIR pair;
        M732_INSRESULT result;
        if (head) {
            fn_1_20460(head);
        }
        pair.key = obj->eventId;
        pair.value = head;
        fn_1_1F5A8(&result, &man->lists, &pair);
        it = result.node;
    }
    fn_1_20524(&obj->node, it->value);
}

void fn_1_1E32C(M732_LINKNODE *node)
{
    M732_LISTENER *obj = (M732_LISTENER *)node;
    ((void (*)(M732_LISTENER *))obj->vtbl[3])(obj);
}

/* Runs one event id: its pre hook, every object's update, its post hook. */
void fn_1_1E360(M732_GOBJMAN *man, M732_TREEPAIR *pair)
{
    s32 id = pair->key;
    M732_TREENODE *it;
    if (fn_1_1E918(id)) {
        fn_1_1F030(&it, &man->pre, &id);
        if (it != M732_TREE_END(&man->pre)) {
            ((void (*)(void))fn_1_1EDC4(&man->pre, &id)->value)();
        }
        fn_1_201A4(pair->value, fn_1_1E32C);
        fn_1_1F030(&it, &man->post, &id);
        if (it != M732_TREE_END(&man->post)) {
            ((void (*)(void))fn_1_1EDC4(&man->post, &id)->value)();
        }
    }
}

/* Runs every event id in order. */
void fn_1_1E4CC(void)
{
    M732_GOBJMAN *man = lbl_1_bss_1C;
    M732_TREENODE *it = man->lists.leftmost;
    M732_TREENODE *end = M732_TREE_END(&man->lists);
    while (it != end) {
        fn_1_1E360(man, (M732_TREEPAIR *)&it->key);
        fn_1_19204(&it);
    }
}

static inline void M732_HookSet(M732_TREE *map, s32 id, void (*func)(void))
{
    if (func == NULL) {
        fn_1_1EEEC(map, &id);
    }
    else {
        M732_TREENODE *it;
        fn_1_1F030(&it, map, &id);
        if (it == M732_TREE_END(map)) {
            M732_TREEPAIR pair;
            M732_INSRESULT result;
            pair.key = id;
            pair.value = func;
            fn_1_1FBA8(&result, map, &pair);
        }
        else {
            fn_1_1EDC4(map, &id)->value = func;
        }
    }
}

void fn_1_1E67C(s32 id, void (*func)(void))
{
    M732_HookSet(&lbl_1_bss_1C->pre, id, func);
}

void fn_1_1E784(s32 id, void (*func)(void))
{
    M732_HookSet(&lbl_1_bss_1C->post, id, func);
}

static inline M732_LINKNODE *M732_ListGet(s32 id)
{
    M732_GOBJMAN *man = lbl_1_bss_1C;
    M732_TREENODE *it;
    fn_1_1ECB8(&it, &man->lists, &id);
    if (it == M732_TREE_END(&man->lists)) {
        return NULL;
    }
    return it->value;
}

M732_LINKNODE *fn_1_1E88C(s32 id)
{
    return M732_ListGet(id);
}

/* Number of objects with the event id. */
s32 fn_1_1E918(s32 id)
{
    M732_LINKNODE *head = M732_ListGet(id);
    M732_LINKNODE *node;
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
void fn_1_1EA0C(s32 id, M732_VECTOR *out)
{
    M732_LINKNODE *head;
    M732_LINKNODE *node;
    out->size = 0;
    head = M732_ListGet(id);
    if (head) {
        for (node = head->next; node != head; node = node->next) {
            fn_1_4CC0(out, (u32 *)out->data + out->size, 1, (u32 *)&node);
        }
    }
}

M732_TREE *fn_1_1EB3C(M732_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1F73C(map, map->root);
        }
        if (del > 0) {
            fn_1_12FB0(map);
        }
    }
    return map;
}

M732_TREE *fn_1_1EBB8(M732_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1F13C(map, map->root);
        }
        if (del > 0) {
            fn_1_12FB0(map);
        }
    }
    return map;
}

M732_TREE *fn_1_1EC3C(M732_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1F13C(map, map->root);
        }
        if (del > 0) {
            fn_1_12FB0(map);
        }
    }
    return map;
}

/* map<s32, ...>::find */
static inline void M732_MapFindS32(M732_TREENODE **result, M732_TREE *map, s32 *key)
{
    M732_TREENODE *node = map->root;
    M732_TREENODE *lower = M732_TREE_END(map);
    while (node) {
        if (!((s32)node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M732_TREE_END(map) || *key < (s32)lower->key) {
        *result = M732_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* map<s32, ...>::insert: the parent for a new key, or the node holding it. */
static inline M732_TREENODE *M732_MapInsertPosS32(M732_TREE *map, s32 key, M732_TREENODE **parentp, u8 *leftp, u8 *leftmostp)
{
    M732_TREENODE *found = NULL;
    M732_TREENODE *parent = M732_TREE_END(map);
    M732_TREENODE *node = map->root;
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

void fn_1_1ECB8(M732_TREENODE **result, M732_TREE *map, s32 *key)
{
    M732_MapFindS32(result, map, key);
}

/* operator[] */
M732_TREEPAIR *fn_1_1EDC4(M732_TREE *map, s32 *key)
{
    M732_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M732_TREENODE *found = M732_MapInsertPosS32(map, *key, &parent, &left, &leftmost);
    if (found == NULL) {
        M732_TREEPAIR pair;
        pair.key = *key;
        pair.value = NULL;
        return (M732_TREEPAIR *)&fn_1_1FEA4(map, parent, left, leftmost, &pair)->key;
    }
    return (M732_TREEPAIR *)&found->key;
}

/* erase(key) */
u8 fn_1_1EEEC(M732_TREE *map, s32 *key)
{
    M732_TREENODE *it;
    M732_MapFindS32(&it, map, key);
    if (it == M732_TREE_END(map)) {
        return 0;
    }
    fn_1_2000C(map, &it);
    return 1;
}

void fn_1_1F030(M732_TREENODE **result, M732_TREE *map, s32 *key)
{
    M732_MapFindS32(result, map, key);
}

void fn_1_1F13C(M732_TREE *map, M732_TREENODE *node)
{
    if (node->left) {
        fn_1_1F13C(map, node->left);
    }
    if (node->right) {
        fn_1_1F13C(map, node->right);
    }
    fn_1_12FB0(node);
}

void *fn_1_1F59C(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1F5A4(void *tree)
{
    return tree;
}

void fn_1_1F5A8(M732_INSRESULT *result, M732_TREE *map, M732_TREEPAIR *pair)
{
    M732_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M732_TREENODE *found = M732_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1FD3C(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1F6FC(M732_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M732_TREE_END(map);
}

void fn_1_1F73C(M732_TREE *map, M732_TREENODE *node)
{
    if (node->left) {
        fn_1_1F73C(map, node->left);
    }
    if (node->right) {
        fn_1_1F73C(map, node->right);
    }
    fn_1_12FB0(node);
}

void *fn_1_1FB9C(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1FBA4(void *tree)
{
    return tree;
}

void fn_1_1FBA8(M732_INSRESULT *result, M732_TREE *map, M732_TREEPAIR *pair)
{
    M732_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M732_TREENODE *found = M732_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1FEA4(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1FCFC(M732_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M732_TREE_END(map);
}

static inline M732_TREENODE *M732_MapNodeNew(M732_TREE *map, M732_TREENODE *parent, u8 left, u8 leftmost, M732_TREEPAIR *pair)
{
    M732_TREENODE *node;
    if (map->size > (u32)-2) {
        fprintf(M732_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_12EB0(sizeof(M732_TREENODE));
    if (node == NULL) {
        fprintf(M732_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M732_TreeLink(&map->size, &map->root, &map->leftmost, parent, left, leftmost, node);
    return node;
}

M732_TREENODE *fn_1_1FD3C(M732_TREE *map, M732_TREENODE *parent, u8 left, u8 leftmost, M732_TREEPAIR *pair)
{
    return M732_MapNodeNew(map, parent, left, leftmost, pair);
}

M732_TREENODE *fn_1_1FEA4(M732_TREE *map, M732_TREENODE *parent, u8 left, u8 leftmost, M732_TREEPAIR *pair)
{
    return M732_MapNodeNew(map, parent, left, leftmost, pair);
}

/* erase(iterator) */
void fn_1_2000C(M732_TREE *map, M732_TREENODE **it)
{
    M732_TREENODE *node = *it;
    if (*it == map->leftmost) {
        *it = M732_TreeNext(*it);
        map->leftmost = *it;
    }
    fn_1_1AF4C(node, map->root);
    fn_1_12FB0(node);
    map->size--;
}

void *fn_1_20148(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_1C = NULL;
        if (del > 0) {
            fn_1_12FB0(obj);
        }
    }
    return obj;
}

/* Calls func on every node; each node is moved back to the list first, so func may unlink it. */
void fn_1_201A4(M732_LINKNODE *list, void (*func)(M732_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M732_LINKNODE tmp;
        fn_1_20460(&tmp);
        fn_1_20554(list, &tmp);
        while (!(tmp.next == &tmp && tmp.next == tmp.prev)) {
            M732_LINKNODE *node = tmp.next;
            fn_1_204D0(node);
            fn_1_20524(node, list);
            func(node);
        }
        fn_1_2046C(&tmp, 0);
    }
}

M732_LINKNODE *fn_1_20294(M732_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_2046C(node, 0);
        if (del > 0) {
            fn_1_12FB0(node);
        }
    }
    return node;
}

void fn_1_202EC(void *alloc) { }
void fn_1_202F0(void *alloc) { }
void fn_1_202F4(void *alloc) { }
void fn_1_202F8(void *alloc) { }

void fn_1_202FC(void *alloc, void *ptr)
{
    fn_1_12FB0(ptr);
}

void fn_1_20324(void *alloc) { }

void fn_1_20328(void *alloc, void *ptr)
{
    fn_1_12FB0(ptr);
}

void fn_1_20350(void *alloc) { }

M732_HOOKOBJ *fn_1_203A8(M732_HOOKOBJ *obj, s16 del);
void *lbl_1_data_1600[4] = { NULL, NULL, fn_1_203A8, NULL };

/* from m777DLL/lib:fn_1_1AAE0 */
M732_HOOKOBJ *fn_1_20354(M732_HOOKOBJ *obj)
{
    fn_1_21B74(&obj->model, fn_1_2041C);
    obj->vtbl = lbl_1_data_1600;
    fn_1_2247C(&obj->model, obj);
    return obj;
}

/* from m777DLL/lib:fn_1_1AB34 */
M732_HOOKOBJ *fn_1_203A8(M732_HOOKOBJ *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_1600;
        if (obj && obj) {
            fn_1_21EF4(&obj->model, -1);
        }
        if (del > 0) {
            fn_1_12FB0(obj);
        }
    }
    return obj;
}

/* from m777DLL/lib:fn_1_1ABA8 */
void fn_1_2041C(HU3D_MODEL *model, Mtx *mtx)
{
    M732_HOOKOBJ *obj = model->hookData;
    ((void (*)(M732_HOOKOBJ *, Mtx *))obj->vtbl[3])(obj, mtx);
}

void fn_1_20460(M732_LINKNODE *node)
{
    node->next = node;
    node->prev = node;
}

M732_LINKNODE *fn_1_2046C(M732_LINKNODE *node, s16 del)
{
    if (node) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        if (del > 0) {
            fn_1_12FB0(node);
        }
    }
    return node;
}

void fn_1_204D0(M732_LINKNODE *node)
{
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = node;
    node->prev = node;
}

/* Links node right after head. */
void fn_1_204F4(M732_LINKNODE *node, M732_LINKNODE *head)
{
    node->prev = head;
    node->next = head->next;
    head->next->prev = node;
    head->next = node;
}

/* Links node right before head (the end of the list). */
void fn_1_20524(M732_LINKNODE *node, M732_LINKNODE *head)
{
    node->next = head;
    node->prev = head->prev;
    head->prev->next = node;
    head->prev = node;
}

/* Moves every node of src to the end of dst. */
void fn_1_20554(M732_LINKNODE *src, M732_LINKNODE *dst)
{
    if (!(src->next == src && src->next == src->prev)) {
        M732_LINKNODE *first = src->next;
        M732_LINKNODE *last = src->prev;
        src->next = src;
        src->prev = src;
        first->prev = dst->prev;
        last->next = dst;
        dst->prev->next = first;
        dst->prev = last;
    }
}

/* list::sort(comp) */
void fn_1_205DC(M732_LINKNODE *list, u8 (*comp)(M732_LINKNODE *, M732_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M732_LINKNODE *node;
        M732_LINKNODE *prev;
        list->prev->next = NULL;
        node = fn_1_20694(comp, list->next);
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
M732_LINKNODE *fn_1_20694(u8 (*comp)(M732_LINKNODE *, M732_LINKNODE *), M732_LINKNODE *list)
{
    M732_LINKNODE *second;
    if (list == NULL) {
        return NULL;
    }
    if (list->next == NULL) {
        return list;
    }
    second = fn_1_20D3C(&list);
    list = fn_1_20694(comp, list);
    second = fn_1_20694(comp, second);
    return fn_1_20D90(comp, list, second);
}

/* Splits the chain in half and returns the second half. */
M732_LINKNODE *fn_1_20D3C(M732_LINKNODE **list)
{
    M732_LINKNODE *fast = *list;
    M732_LINKNODE *second;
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

M732_LINKNODE *fn_1_20D90(u8 (*comp)(M732_LINKNODE *, M732_LINKNODE *), M732_LINKNODE *a, M732_LINKNODE *b)
{
    M732_LINKNODE head;
    M732_LINKNODE *tail = &head;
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

M732_MGCORE *lbl_1_bss_C;
u8 lbl_1_bss_A4;
u8 lbl_1_bss_A5;
s32 lbl_1_bss_9C;

void *lbl_1_data_1610[6] = { NULL, NULL, fn_1_20EC0, NULL, fn_1_21974, NULL };

#define M732_GW_MGNO (*(u16 *)((u8 *)&GwSystem + 0x40))

M732_MGCORE *fn_1_20E3C(M732_MGCORE *core)
{
    s32 i;
    lbl_1_bss_C = core;
    core->vtbl = lbl_1_data_1610;
    core->timer = 0;
    core->retVal = 1;
    fn_1_271C4();
    for (i = 0; i < 8; i++) {
        core->players[i] = -1;
    }
    return core;
}

/* On a minigame that is not a 1-player one, the players listed as winners get unk32 = 10. */
M732_MGCORE *fn_1_20EC0(M732_MGCORE *core, s16 del)
{
    if (core) {
        core->vtbl = lbl_1_data_1610;
        if (MgDataTbl[M732_GW_MGNO].type != 3) {
            M732_MGCORE *cur = lbl_1_bss_C;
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
            fn_1_12FB0(core);
        }
    }
    return core;
}

void fn_1_20FC8(M732_MGCORE *core, s32 objMax, s32 prio)
{
    OMOBJMAN *objman = omInitObjMan(objMax, prio);
    omGameSysInit(objman);
    ((void (*)(M732_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_210C8);
}

void fn_1_2104C(M732_MGCORE *core)
{
    OMOBJMAN *objman = MgActorObjectSetup();
    ((void (*)(M732_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_210C8);
}

/* Leave the music playing on exit. */
void fn_1_210B4(void)
{
    lbl_1_bss_A5 = 1;
}

void fn_1_210C8(OMOBJ *obj)
{
    if (omSysExitReq && !WipeCheckEnd()) {
        fn_1_21784();
        if (!lbl_1_bss_A5) {
            HuAudFadeOut(1000);
        }
        obj->objFunc = fn_1_211D8;
    }
    else {
        fn_1_2116C(lbl_1_bss_C);
    }
}

static inline u8 M732_CoreUpdate(M732_MGCORE *core)
{
    u8 done;
    ((void (*)(M732_MGCORE *))core->vtbl[4])(core);
    done = FALSE;
    if (core->timer > 0 && --core->timer == 0) {
        done = TRUE;
    }
    return done;
}

u8 fn_1_2116C(M732_MGCORE *core)
{
    return M732_CoreUpdate(core);
}

void fn_1_211D8(OMOBJ *obj)
{
    M732_MGCORE *core = lbl_1_bss_C;
    if (WipeCheckEnd()) {
        M732_CoreUpdate(core);
    }
    else {
        s32 ret;
        ((void (*)(M732_MGCORE *))core->vtbl[5])(core);
        if (core) {
            ((void *(*)(M732_MGCORE *, s16))core->vtbl[2])(core, 1);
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
void fn_1_212D4(s32 player)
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

BOOL fn_1_21348(s32 player)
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

void fn_1_213BC(void)
{
    M732_MGCORE *core = lbl_1_bss_C;
    core->gmesId = GMesCreate(2, 0);
}

void fn_1_2141C(void)
{
    M732_MGCORE *core = lbl_1_bss_C;
    core->gmesId = GMesCreate(2, 1);
}

BOOL fn_1_2147C(void)
{
    M732_MGCORE *core = lbl_1_bss_C;
    BOOL done = FALSE;
    if (!GMesStatGet(-1) && core->timer == 0) {
        done = TRUE;
    }
    return done;
}

/* Shows the winners, sorted by team then by player. */
void fn_1_214F8(void)
{
    M732_MGCORE *core = lbl_1_bss_C;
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

void fn_1_216D8(s32 mes)
{
    if (!_CheckFlag(0x10010)) {
        M732_MGCORE *core = lbl_1_bss_C;
        core->gmesId = GMesCreate(14, mes);
        HuAudJinglePlay(0x67);
    }
}

void fn_1_21758(void)
{
    WipeCreate(1, 5, 60);
}

void fn_1_21784(void)
{
    WipeCreate(2, 0, 60);
}

void fn_1_217B0(void)
{
    lbl_1_bss_A4 = 1;
    omSysExitReq = 1;
}

void fn_1_217D4(void) { }

/* Fades out to black and waits on the thread. */
void fn_1_217D8(M732_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0, 60);
    while (WipeCheckEnd()) {
        fn_1_27398(thread, 0);
    }
}

void fn_1_21838(M732_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(1, 5, 60);
    while (WipeCheckEnd()) {
        fn_1_27398(thread, 0);
    }
}

void *fn_1_21898(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_C = NULL;
        if (del > 0) {
            fn_1_12FB0(obj);
        }
    }
    return obj;
}

s32 lbl_1_bss_98;
s32 lbl_1_bss_A0;

void fn_1_218F4(void)
{
    lbl_1_bss_98 = fn_1_2398(2);
    lbl_1_bss_9C = fn_1_2384(3.5);
    lbl_1_bss_A0 = fn_1_2384(3.5);
}

void fn_1_21974(M732_MGCORE *core) { }

u8 lbl_1_bss_A8;
u8 lbl_1_bss_A9;

/* Applies the global model attributes (no shadow, no fog) to a new model. */
static inline void M732_ModelAttrInit(M732_MODEL *model)
{
    if (lbl_1_bss_A8) {
        fn_1_21F3C(model, 0x4000);
    }
    if (lbl_1_bss_A9) {
        fn_1_21F3C(model, 0x40000040);
        fn_1_21F3C(model, 0x40000001);
    }
}

void fn_1_21978(M732_MODEL *model)
{
    M732_ModelAttrInit(model);
}

M732_MODEL *fn_1_219F4(M732_MODEL *model, void *data)
{
    model->id = Hu3DModelCreate(data);
    M732_ModelAttrInit(model);
    return model;
}

M732_MODEL *fn_1_21A90(M732_MODEL *model, u32 dataNum)
{
    model->id = -1;
    fn_1_21AD4(model, dataNum);
    return model;
}

void fn_1_21AD4(M732_MODEL *model, u32 dataNum)
{
    fn_1_21EF4(model, Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, 2)));
    M732_ModelAttrInit(model);
}

M732_MODEL *fn_1_21B74(M732_MODEL *model, HU3D_MODEL_HOOK func)
{
    model->id = Hu3DHookFuncCreate(func);
    M732_ModelAttrInit(model);
    return model;
}

/* Character model flag by model type. */
s32 fn_1_21C10(s32 type)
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

M732_MODEL *fn_1_21C7C(M732_MODEL *model, s32 charNo, s32 type)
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
    M732_ModelAttrInit(model);
    return model;
}

M732_MODEL *fn_1_21D90(M732_MODEL *model, M732_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M732_ModelAttrInit(model);
    return model;
}

M732_MODEL *fn_1_21E40(M732_MODEL *model, M732_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M732_ModelAttrInit(model);
    return model;
}

void fn_1_21EF4(M732_MODEL *model, s16 id)
{
    if (model->id >= 0) {
        Hu3DModelKill(model->id);
    }
    model->id = id;
}

void fn_1_21F3C(M732_MODEL *model, u32 attr)
{
    Hu3DModelAttrSet(model->id, attr);
}

void fn_1_21F74(M732_MODEL *model, u32 attr)
{
    Hu3DModelAttrReset(model->id, attr);
}

u32 fn_1_21FAC(M732_MODEL *model)
{
    return Hu3DModelAttrGet(model->id);
}

void fn_1_21FE0(M732_MODEL *model, M732_XFORMOBJ *obj)
{
    s16 id = model->id;
    Hu3DModelPosSet(id, obj->pos.x, obj->pos.y, obj->pos.z);
    Hu3DModelRotSet(id, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(id, obj->scale.x, obj->scale.y, obj->scale.z);
}

void fn_1_2205C(M732_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosSet(model->id, pos->x, pos->y, pos->z);
}

void fn_1_220A4(M732_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosGet(model->id, pos);
}

void fn_1_220EC(M732_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotSet(model->id, rot->x, rot->y, rot->z);
}

void fn_1_22134(M732_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotGet(model->id, rot);
}

void fn_1_2217C(M732_MODEL *model, float rotY)
{
    Hu3DModelRotSet(model->id, 0.0f, rotY, 0.0f);
}

float fn_1_221CC(M732_MODEL *model)
{
    HuVecF rot;
    Hu3DModelRotGet(model->id, &rot);
    return rot.y;
}

void fn_1_22208(M732_MODEL *model, HuVecF *scale)
{
    Hu3DModelScaleSet(model->id, scale->x, scale->y, scale->z);
}

void fn_1_22250(M732_MODEL *model, float scale)
{
    Hu3DModelScaleSet(model->id, scale, scale, scale);
}

void fn_1_22298(M732_MODEL *model, float tpLvl)
{
    Hu3DModelTPLvlSet(model->id, tpLvl);
}

void fn_1_222D0(M732_MODEL *model, s16 layer)
{
    Hu3DModelLayerSet(model->id, layer);
}

void fn_1_22308(M732_MODEL *model, u16 camBit)
{
    Hu3DModelCameraSet(model->id, camBit);
}

u8 fn_1_22340(M732_MODEL *model, u16 camBit)
{
    return Hu3DModelCameraInfoSet(model->id, camBit) != 0;
}

s16 fn_1_2238C(M732_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color)
{
    s16 lightId = Hu3DModelLightIdGet(model->id, objName);
    return Hu3DGLightParamGet(lightId, pos, dir, color);
}

void fn_1_223F4(M732_MODEL *model, u8 dynamic)
{
    Hu3DModelLightInfoSet(model->id, !dynamic);
}

void fn_1_22438(M732_MODEL *model, HuVecF *amb)
{
    HU3D_MODEL *data = &Hu3DData[model->id];
    data->ambR = amb->x;
    data->ambG = amb->y;
    data->ambB = amb->z;
}

void fn_1_2247C(M732_MODEL *model, void *hookData)
{
    Hu3DData[model->id].hookData = hookData;
}

MtxPtr fn_1_2249C(M732_MODEL *model)
{
    return Hu3DData[model->id].mtx;
}

void fn_1_224BC(M732_MODEL *model, Mtx mtx)
{
    MtxPtr src = Hu3DData[model->id].mtx;
    PSMTXCopy(mtx, src);
}

void fn_1_22524(M732_MODEL *model, char *objName, Mtx mtx)
{
    Hu3DModelObjMtxGet(model->id, objName, mtx);
}

HSF_OBJECT *fn_1_22568(M732_MODEL *model, char *objName)
{
    return Hu3DModelObjPtrGet(model->id, objName);
}

static inline void M732_ModelObjNames(M732_MODEL *model, M732_VECTOR *out)
{
    out->size = 0;
    if (model->id >= 0) {
        HSF_DATA *hsf = Hu3DData[model->id].hsf;
        HSF_OBJECT *obj = hsf->object;
        s32 i;
        for (i = 0; i < hsf->objectNum; i++, obj++) {
            fn_1_4CC0(out, (u32 *)out->data + out->size, 1, (u32 *)obj);
        }
    }
}

/* Lists the names of the model's objects. */
void fn_1_225B4(M732_MODEL *model, M732_VECTOR *out)
{
    M732_ModelObjNames(model, out);
}

/* Lists the names of the model's objects but one. */
void fn_1_22660(M732_MODEL *model, M732_VECTOR *out, char *exclude)
{
    M732_VECTOR names;
    names.cap = 0;
    names.size = 0;
    names.data = NULL;
    fn_1_15930(&names, 1, &exclude);
    fn_1_22818(model, out, &names);
    if (names.data) {
        fn_1_12FB0(names.data);
    }
}

M732_VECTOR *fn_1_226F8(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_12FB0(vec->data);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

M732_VECTOR *fn_1_2278C(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_12FB0(vec->data);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

/* Lists the names of the model's objects that are not in exclude. */
void fn_1_22818(M732_MODEL *model, M732_VECTOR *out, M732_VECTOR *exclude)
{
    u32 i;
    M732_ModelObjNames(model, out);
    if (out->size && exclude->size) {
        for (i = 0; i < exclude->size; i++) {
            char **it;
            for (it = out->data; it != (char **)out->data + out->size; it++) {
                if (strcmp(((char **)exclude->data)[i], *it) == 0) {
                    it = fn_1_91E4(out, it) - 1;
                }
            }
        }
    }
}

void fn_1_22994(M732_MODEL *model)
{
    Hu3DModelShadowSet(model->id);
}

#define M732_OBJ_SCALE(obj) ((HuVecF *)((u8 *)(obj) + 0x34))

void fn_1_229C4(M732_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData |= 0x400;
}

void fn_1_22A28(M732_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x400;
}

void fn_1_22A8C(M732_MODEL *model)
{
    Hu3DModelShadowReset(model->id);
}

void fn_1_22ABC(M732_MODEL *model)
{
    Hu3DModelShadowMapSet(model->id);
}

void fn_1_22AEC(M732_MODEL *model, char *objName)
{
    Hu3DModelShadowMapObjSet(model->id, objName);
}

void fn_1_22B24(M732_MODEL *model)
{
    Hu3DModelShadowMapReset(model->id);
}

void fn_1_22B54(M732_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x8;
}

void fn_1_22BB8(M732_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags |= 0x400;
}

void fn_1_22C18(M732_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags &= ~0x400;
}

/* Hides an object (flag 0x400 and scale 0). */
void fn_1_22C78(M732_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags |= 0x400;
    scale = M732_OBJ_SCALE(obj);
    scale->x = 0.0f;
    scale->y = 0.0f;
    scale->z = 0.0f;
}

void fn_1_22D0C(M732_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags &= ~0x400;
    scale = M732_OBJ_SCALE(obj);
    scale->x = 1.0f;
    scale->y = 1.0f;
    scale->z = 1.0f;
}

void fn_1_22DA0(M732_MODEL *model, char *objName, HuVecF *pos)
{
    Hu3DModelObjPosGet(model->id, objName, pos);
}

void fn_1_22DF0(M732_MODEL *model, float time)
{
    Hu3DMotionTimeSet(model->id, time);
}

void fn_1_22E28(M732_MODEL *model, float time)
{
    Hu3DMotionOverlayTimeSet(model->id, time);
}

void fn_1_22E60(M732_MODEL *model, float time)
{
    Hu3DMotionShapeTimeSet(model->id, time);
}

void fn_1_22E98(M732_MODEL *model, float start, float end)
{
    if (Hu3DMotionShiftIDGet(model->id) < 0) {
        Hu3DMotionStartEndSet(model->id, start, end);
    }
    else {
        Hu3DMotionShiftStartEndSet(model->id, start, end);
    }
}

float fn_1_22F10(M732_MODEL *model)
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

float fn_1_22F94(M732_MODEL *model)
{
    return Hu3DMotionOverlayTimeGet(model->id);
}

float fn_1_22FC8(M732_MODEL *model)
{
    return Hu3DMotionShapeTimeGet(model->id);
}

float fn_1_22FFC(M732_MODEL *model)
{
    return Hu3DMotionMaxTimeGet(model->id);
}

float fn_1_23030(M732_MODEL *model)
{
    return Hu3DMotionOverlayMaxTimeGet(model->id);
}

float fn_1_23064(M732_MODEL *model)
{
    return Hu3DMotionShapeMaxTimeGet(model->id);
}

/* Motion speed, in frames per frame or (perSecond) frames per second. */
void fn_1_23098(M732_MODEL *model, float speed, u8 perSecond)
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

void fn_1_231A0(M732_MODEL *model, float speed, u8 perSecond)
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

BOOL fn_1_23240(M732_MODEL *model)
{
    BOOL end = FALSE;
    if (Hu3DMotionShiftIDGet(model->id) < 0 && Hu3DMotionEndCheck(model->id)) {
        end = TRUE;
    }
    return end;
}

/* Shape motion end check (a looping shape motion never ends). */
u8 fn_1_232A8(M732_MODEL *model)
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

u8 fn_1_233D0(M732_MODEL *model)
{
    return Hu3DMotionOverlayEndCheck(model->id) != 0;
}

void fn_1_23414(M732_MODEL *model)
{
    Hu3DMotionCalc(model->id);
}

void fn_1_23444(M732_MODEL *model)
{
    Hu3DMotionOverlayReset(model->id);
}

void fn_1_23474(M732_MODEL *model, char *objName, u32 attr)
{
    Hu3DMotionNoMotSet(model->id, objName, attr);
}

void fn_1_234B4(M732_MODEL *model, char *objName, s16 hookId)
{
    Hu3DModelHookSet(model->id, objName, hookId);
}

void fn_1_234F4(M732_MODEL *model)
{
    Hu3DModelHookReset(model->id);
}

/* Moves model id to an object's position on this model. */
void fn_1_23524(M732_MODEL *model, char *objName, s16 id)
{
    HuVecF pos;
    Hu3DModelObjPosGet(model->id, objName, &pos);
    Hu3DModelPosSet(id, pos.x, pos.y, pos.z);
}

void fn_1_23578(void)
{
    lbl_1_bss_A8 = 1;
}

void fn_1_2358C(void)
{
    lbl_1_bss_A9 = 1;
}

/* vector<char *>::erase */
/* from m777DLL lib fn_1_1E758 */
M732_MOTMODEL *fn_1_235A0(M732_MOTMODEL *mm, u32 dataNum)
{
    fn_1_21A90(&mm->model, dataNum);
    mm->mots.cap = 0;
    mm->mots.size = 0;
    mm->mots.data = NULL;
    return mm;
}

/* from m777DLL lib fn_1_1E7C4 */
M732_VECTOR *fn_1_2360C(M732_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        if (vec != NULL) {
            fn_1_244B4(vec, 0);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

/* from m777DLL lib fn_1_1E824 */
M732_VECTOR *fn_1_2366C(M732_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        fn_1_244B4(vec, 0);
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

/* from m777DLL lib fn_1_1E87C */
M732_MOTMODEL *fn_1_236C4(M732_MOTMODEL *mm, M732_MODEL *src)
{
    fn_1_21E40(&mm->model, src);
    mm->mots.cap = 0;
    mm->mots.size = 0;
    mm->mots.data = NULL;
    return mm;
}

/* from m777DLL lib fn_1_1E8E8 */
M732_MOTMODEL *fn_1_23730(M732_MOTMODEL *mm, s16 del)
{
    if (mm != NULL) {
        if (&mm->mots != NULL) {
            fn_1_244B4(&mm->mots, 0);
        }
        if (mm != NULL) {
            fn_1_21EF4(&mm->model, -1);
        }
        if (del > 0) {
            fn_1_12FB0(mm);
        }
    }
    return mm;
}

/* from m777DLL lib fn_1_1E974 */
void fn_1_237BC(M732_MOTMODEL *mm, u32 dataNum)
{
    void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
    s16 motId = Hu3DJointMotion(mm->model.id, data);
    M732_MOTENT ent;
    ent.dataNum = dataNum;
    ent.motId = motId;
    fn_1_23E7C(&mm->mots, (M732_MOTENT *)mm->mots.data + mm->mots.size, 1, &ent);
}

/* from m777DLL lib fn_1_1EA10 */
void fn_1_23858(M732_MOTMODEL *mm, u32 *list, s32 num)
{
    u32 *end = list + num;
    u32 *p;
    for (p = list; p != end; p++) {
        u32 dataNum = *p;
        void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
        s16 motId = Hu3DJointMotion(mm->model.id, data);
        M732_MOTENT ent;
        ent.dataNum = dataNum;
        ent.motId = motId;
        fn_1_23E7C(&mm->mots, (M732_MOTENT *)mm->mots.data + mm->mots.size, 1, &ent);
    }
}

/* from m777DLL lib fn_1_1EAD4 */
void fn_1_2391C(M732_MOTMODEL *mm, u32 dataNum, u32 attr)
{
    s16 cur = Hu3DMotionEndCheck(mm->model.id) ? -1 : Hu3DMotionIDGet(mm->model.id);
    s16 motId = fn_1_23D00(mm, dataNum);
    if (motId != cur) {
        u32 set;
        u32 reset;
        Hu3DMotionSet(mm->model.id, motId);
        Hu3DMotionSpeedSet(mm->model.id, 1.0f);
        set = attr & (HU3D_MOTATTR | 7);
        reset = (~attr & (HU3D_MOTATTR | 7)) | HU3D_MOTATTR;
        fn_1_21F74(&mm->model, reset);
        fn_1_21F3C(&mm->model, set);
    }
}

/* from m777DLL lib fn_1_1EBC8 */
void fn_1_23A10(M732_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr)
{
    s16 cur = Hu3DMotionEndCheck(mm->model.id) ? -1 : Hu3DMotionIDGet(mm->model.id);
    s16 shift = Hu3DMotionShiftIDGet(mm->model.id);
    s16 target = shift > 0 ? shift : cur;
    s16 motId = fn_1_23D00(mm, dataNum);
    if (motId != target) {
        fn_1_21F3C(&mm->model, HU3D_MOTATTR | 2);
        Hu3DMotionShiftSet(mm->model.id, motId, end, start, attr);
        Hu3DMotionShiftSpeedSet(mm->model.id, 1.0f);
    }
}

/* from m777DLL lib fn_1_1ECDC */
void fn_1_23B24(M732_MOTMODEL *mm, u32 dataNum)
{
    Hu3DMotionOverlaySet(mm->model.id, fn_1_23D00(mm, dataNum));
    Hu3DMotionOverlaySpeedSet(mm->model.id, 1.0f);
}

/* from m777DLL lib fn_1_1ED54 */
void fn_1_23B9C(M732_MOTMODEL *mm, u32 dataNum, u32 attr)
{
    Hu3DMotionShapeSet(mm->model.id, fn_1_23D00(mm, dataNum));
    Hu3DMotionShapeSpeedSet(mm->model.id, 1.0f);
    fn_1_21F74(&mm->model, HU3D_MOTATTR | 0x1C0);
    fn_1_21F3C(&mm->model, attr & (HU3D_MOTATTR | 0x1C0));
    if ((attr & ~HU3D_MOTATTR) & (HU3D_MOTATTR | 0x100)) {
        fn_1_22E60(&mm->model, fn_1_23064(&mm->model));
    }
}

/* from m777DLL lib fn_1_1EE24 */
void fn_1_23C6C(M732_MOTMODEL *mm, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_23D00(mm, dataNum), attr);
}

/* from m777DLL lib fn_1_1EE60 */
u8 fn_1_23CA8(M732_MOTMODEL *mm)
{
    return Hu3DMotionShiftIDGet(mm->model.id) < 0;
}

/* from m777DLL lib fn_1_1EEA4 */
u8 fn_1_23CEC(M732_MOTENT *ent, u32 dataNum)
{
    return ent->dataNum == dataNum;
}

/* from m777DLL lib fn_1_1EEB8 */
s16 fn_1_23D00(M732_MOTMODEL *mm, u32 dataNum)
{
    M732_MOTENT *ent = mm->mots.data;
    M732_MOTENT *end = (M732_MOTENT *)mm->mots.data + mm->mots.size;
    u8 (*pred)(M732_MOTENT *, u32) = fn_1_23CEC;

    while (ent != end && !pred(ent, dataNum)) {
        ent++;
    }
    if (ent == end) {
        void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
        M732_MOTENT newEnt;
        newEnt.dataNum = dataNum;
        newEnt.motId = Hu3DJointMotion(mm->model.id, data);
        fn_1_23E7C(&mm->mots, (M732_MOTENT *)mm->mots.data + mm->mots.size, 1, &newEnt);
        return ((M732_MOTENT *)mm->mots.data)[mm->mots.size - 1].motId;
    }
    return ent->motId;
}

/* from m777DLL lib fn_1_1F034 */
void fn_1_23E7C(M732_VECTOR *vec, M732_MOTENT *pos, u32 num, M732_MOTENT *value)
{
    M732_VectorInsert(vec, pos, num, value, sizeof(M732_MOTENT), 0x1FFFFFFF);
}

/* from m756DLL lib fn_1_19F48 */
void *fn_1_244B4(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_24540(vec);
        if (vec->data) {
            fn_1_12FB0(vec->data);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}

/* from m756DLL lib fn_1_19FD4 */
void fn_1_24540(M732_VECTOR *vec)
{
    vec->size = 0;
}


/* ---- mt19937.cpp ---- */

static const u32 lbl_1_rodata_850[2] = { 0, 0x9908B0DF };

void fn_1_2459C(M732_MT *mt, u32 seed)
{
    mt->mt[0] = seed;
    for (mt->index = 1; mt->index < 624; mt->index++) {
        mt->mt[mt->index] = 1812433253 * (mt->mt[mt->index - 1] ^ (mt->mt[mt->index - 1] >> 30)) + mt->index;
    }
}

void fn_1_24610(M732_MT *mt, u32 *key, u32 keyLen)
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

static inline u32 M732_MTNext(M732_MT *mt)
{
    u32 y;
    if (mt->index >= 624) {
        u32 kk;
        for (kk = 0; kk < 624 - 397; kk++) {
            y = (mt->mt[kk] & 0x80000000) | (mt->mt[kk + 1] & 0x7FFFFFFF);
            mt->mt[kk] = mt->mt[kk + 397] ^ (y >> 1) ^ lbl_1_rodata_850[y & 1];
        }
        for (; kk < 623; kk++) {
            y = (mt->mt[kk] & 0x80000000) | (mt->mt[kk + 1] & 0x7FFFFFFF);
            mt->mt[kk] = mt->mt[kk + (397 - 624)] ^ (y >> 1) ^ lbl_1_rodata_850[y & 1];
        }
        y = (mt->mt[623] & 0x80000000) | (mt->mt[0] & 0x7FFFFFFF);
        mt->mt[623] = mt->mt[396] ^ (y >> 1) ^ lbl_1_rodata_850[y & 1];
        mt->index = 0;
    }
    y = mt->mt[mt->index++];
    y ^= (y >> 11);
    y ^= (y << 7) & 0x9D2C5680;
    y ^= (y << 15) & 0xEFC60000;
    y ^= (y >> 18);
    return y;
}

u32 fn_1_247D4(M732_MT *mt)
{
    return M732_MTNext(mt);
}

s32 fn_1_24960(M732_MT *mt)
{
    return M732_MTNext(mt) >> 1;
}

/* [0, 1] */
float fn_1_24AF8(M732_MT *mt)
{
    return 2.3283064e-10f * (float)M732_MTNext(mt);
}

/* [0, 1) */
float fn_1_24CBC(M732_MT *mt)
{
    return 2.3283064e-10f * (float)M732_MTNext(mt);
}

/* (0, 1) */
float fn_1_24E80(M732_MT *mt)
{
    return 2.3283064e-10f * (0.5f + (float)M732_MTNext(mt));
}

/* [0, 1) with 53-bit resolution */
double fn_1_25054(M732_MT *mt)
{
    u32 a = M732_MTNext(mt) >> 5;
    u32 b = M732_MTNext(mt) >> 6;
    return 1.1102230246251565e-16 * (67108864.0 * a + b);
}

/* [0, 1) with 23-bit resolution */
float fn_1_253CC(M732_MT *mt)
{
    return 1.1920929e-07f * (float)(M732_MTNext(mt) >> 9);
}

/* ---- the player object (random.cpp holds the rest) ---- */

M732_PLAYER *fn_1_2559C(M732_PLAYER *player, s32 playerNo, s32 type)
{
    fn_1_2565C(player, playerNo);
    fn_1_1684C(&player->chr, GwPlayerConf[playerNo].charNo, type);
    return player;
}

M732_PLAYER *fn_1_25604(M732_PLAYER *player, s16 del)
{
    if (player) {
        fn_1_169E8(&player->chr, 0);
        if (del > 0) {
            fn_1_12FB0(player);
        }
    }
    return player;
}

void fn_1_2565C(M732_PLAYER *player, s32 playerNo)
{
    player->playerNo = playerNo;
}

/* Pad number, or -1 for a computer player. */
static inline s32 M732_PlayerPad(M732_PLAYER *player)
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

s32 fn_1_25664(M732_PLAYER *player)
{
    s32 pad;
    if (fn_1_25704(player)) {
        pad = -1;
    }
    else {
        pad = GwPlayerConf[player->playerNo].padNo;
    }
    return pad;
}

s16 fn_1_256CC(M732_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].charNo;
}

s16 fn_1_256E8(M732_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].grpNo;
}

u8 fn_1_25704(M732_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].type != 0;
}

s16 fn_1_25730(M732_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].comDif;
}

u8 lbl_1_data_16B0 = TRUE;
s16 lbl_1_data_16B2 = 0;

void fn_1_2574C(M732_PLAYER *player, s32 kind, s16 time)
{
    if (lbl_1_data_16B0) {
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

static const u32 lbl_1_rodata_888[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };

/* TRUE when every human player's pad is unplugged or has rumble on. */
BOOL fn_1_2581C(void)
{
    M732_VECTOR pads;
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
    fn_1_26450(&pads, 4, (u16 *)&lbl_1_data_16B2);
    pads.size = 0;
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].type == 0) {
            fn_1_1D18(&pads, (s16 *)pads.data + pads.size, 1, &GwPlayerConf[i].padNo);
        }
    }
    num = pads.size;
    if (num <= 0) {
        if (pads.data) {
            fn_1_12FB0(pads.data);
        }
        return TRUE;
    }
    count = 0;
    for (i = 0; i < num; i++) {
        s16 pad = ((s16 *)pads.data)[i];
        if (HuPadStatGet(pad) != 0 || (HuPadRumbleGet() & lbl_1_rodata_888[pad])) {
            count++;
        }
    }
    result = (num == count);
    if (pads.data) {
        fn_1_12FB0(pads.data);
    }
    return result;
}

u16 fn_1_259D4(M732_PLAYER *player)
{
    s32 pad = M732_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtn[pad];
}

u16 fn_1_25A84(M732_PLAYER *player)
{
    s32 pad = M732_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtnDown[pad];
}

u16 fn_1_25B34(M732_PLAYER *player)
{
    s32 pad = M732_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtnRep[pad];
}

float fn_1_25BE4(M732_PLAYER *player)
{
    s32 pad = M732_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadStkXf[pad];
}

float fn_1_25CAC(M732_PLAYER *player)
{
    s32 pad = M732_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadStkYf[pad];
}

float fn_1_25D74(M732_PLAYER *player)
{
    s32 pad = M732_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadSubStkXf[pad];
}

float fn_1_25E3C(M732_PLAYER *player)
{
    s32 pad = M732_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadSubStkYf[pad];
}

float fn_1_25F04(M732_PLAYER *player)
{
    s32 pad = M732_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadTrigLf[pad];
}

float fn_1_25FCC(M732_PLAYER *player)
{
    s32 pad = M732_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadTrigRf[pad];
}

u8 fn_1_26094(M732_PLAYER *player)
{
    s32 pad = M732_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStk[pad];
}

u8 fn_1_26140(M732_PLAYER *player)
{
    s32 pad = M732_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStkRep[pad];
}

u8 fn_1_261EC(M732_PLAYER *player)
{
    s32 pad = M732_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStkDown[pad];
}

u16 fn_1_26298(M732_PLAYER *player)
{
    s32 pad = M732_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadStkDirGet(pad);
}

u16 fn_1_26344(M732_PLAYER *player)
{
    s32 pad = M732_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadSubStkDirGet(pad);
}

float fn_1_263F0(M732_PLAYER *player)
{
    return CharModelHeightGet(GwPlayerConf[player->playerNo].charNo);
}

void fn_1_26440(u8 on)
{
    lbl_1_data_16B0 = on;
}

/* vector<u16>(num, value) */
void fn_1_26450(M732_VECTOR *vec, u32 num, u16 *value)
{
    if (num) {
        u16 *data;
        if (num > 0x7FFFFFFF) {
            fprintf(M732_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_12EB0(num * 2);
        if (data == NULL) {
            fprintf(M732_STDERR, "Memory allocation failure");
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

M732_MT lbl_1_bss_B0;

void fn_1_2654C(u32 seed)
{
    fn_1_2459C(&lbl_1_bss_B0, seed);
}

s32 fn_1_2657C(void)
{
    return fn_1_24960(&lbl_1_bss_B0);
}

/* [0, max) */
s32 fn_1_265A4(s32 max)
{
    s32 value;
    if (max == 0) {
        value = 0;
    }
    else {
        value = fn_1_24960(&lbl_1_bss_B0) % max;
    }
    return value;
}

float fn_1_26600(void)
{
    return fn_1_253CC(&lbl_1_bss_B0);
}

float fn_1_26628(float max)
{
    return max * fn_1_25054(&lbl_1_bss_B0);
}

float fn_1_26660(float min, float max)
{
    return min + (max - min) * fn_1_24AF8(&lbl_1_bss_B0);
}

void fn_1_266B0(void)
{
    fn_1_2459C(&lbl_1_bss_B0, 5489);
}
