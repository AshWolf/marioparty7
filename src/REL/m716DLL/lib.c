#include "REL/m716DLL.h"
#include "REL/m716DLL_vec.h"

/* ---- 3D sound (no RCS Id: the end of the game's own files) ---- */

M716_PANINFO lbl_1_data_808[16] = { { 48, 80, 1.2f } };
M716_VOLINFO lbl_1_data_8C8 = { 32, 110, 20000.0f, 100.0f };

static inline HU3D_CAMERA *M716_CameraGet(u16 mask)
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

static inline M716_PANINFO *M716_PanInfoGet(u16 mask)
{
    s32 i;
    M716_PANINFO *info = lbl_1_data_808;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            return info;
        }
    }
    return lbl_1_data_808;
}

static inline s32 M716_VolumeCalc(float dist)
{
    M716_VOLINFO *vol = &lbl_1_data_8C8;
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

static inline void M716_PanSet(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    s32 i;
    M716_PANINFO *info = lbl_1_data_808;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            info->panMin = panMin;
            info->panMax = panMax;
            info->aspect = aspect;
        }
    }
}

static inline float M716_Project(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M716_PANINFO *info)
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

static inline s16 M716_PanCalc(HuVecF *screen, M716_PANINFO *info)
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

static inline float M716_CameraDist(u16 mask, HuVecF *pos)
{
    HU3D_CAMERA *cam = M716_CameraGet(mask);
    HuVecF dir;
    PSVECSubtract(&cam->pos, pos, &dir);
    return PSVECMag(&dir);
}

/* Pan of a 3D position as seen from the first camera in mask. */
static inline s16 M716_PanGet(u16 mask, HuVecF *pos)
{
    M716_PANINFO *info = M716_PanInfoGet(mask);
    HU3D_CAMERA *cam = M716_CameraGet(mask);
    HuVecF screen;
    M716_Project(pos, &screen, cam, info);
    return M716_PanCalc(&screen, info);
}

HU3D_CAMERA *fn_1_CFA0(u16 mask)
{
    return M716_CameraGet(mask);
}

M716_PANINFO *fn_1_D004(u16 mask)
{
    return M716_PanInfoGet(mask);
}

float fn_1_D068(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M716_PANINFO *info)
{
    return M716_Project(pos, out, cam, info);
}

s32 fn_1_D1BC(float dist)
{
    return M716_VolumeCalc(dist);
}

s16 fn_1_D2B0(HuVecF *screen, M716_PANINFO *info)
{
    return M716_PanCalc(screen, info);
}

s32 fn_1_D3A0(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_D3C8(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_D3F0(s32 volMin, s32 volMax, float distNear, float distFar)
{
    M716_VOLINFO *vol = &lbl_1_data_8C8;
    vol->volMin = volMin;
    vol->volMax = volMax;
    vol->distNear = distNear;
    vol->distFar = distFar;
}

void fn_1_D41C(void) { }

void fn_1_D420(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    M716_PanSet(mask, panMin, panMax, aspect);
}

void fn_1_D480(s32 layout)
{
    switch (layout) {
        case 0:
            M716_PanSet(1, 48, 80, 1.2f);
            break;
        case 1:
            M716_PanSet(3, 48, 80, 2.4f);
            break;
        case 2:
            M716_PanSet(1, 48, 64, 0.6f);
            M716_PanSet(2, 64, 80, 0.6f);
            break;
        case 3:
            M716_PanSet(5, 48, 64, 1.2f);
            M716_PanSet(10, 64, 80, 1.2f);
            break;
        case 4:
            M716_PanSet(1, 48, 56, 0.3f);
            M716_PanSet(2, 56, 64, 0.3f);
            M716_PanSet(4, 64, 72, 0.3f);
            M716_PanSet(8, 72, 80, 0.3f);
            break;
    }
}

s32 fn_1_D8A8(u16 camMask, HuVecF *pos)
{
    return M716_VolumeCalc(M716_CameraDist(camMask, pos));
}

s16 fn_1_DA2C(u16 mask, HuVecF *pos)
{
    return M716_PanGet(mask, pos);
}

void fn_1_DCC4(u16 mask, HuVecF *pos, s32 *vol, s32 *pan)
{
    M716_PANINFO *info = M716_PanInfoGet(mask);
    HU3D_CAMERA *cam = M716_CameraGet(mask);
    HuVecF screen;
    float dist = M716_Project(pos, &screen, cam, info);
    *vol = (s16)M716_VolumeCalc(dist);
    *pan = M716_PanCalc(&screen, info);
}

s32 fn_1_E0A4(u16 mask, s32 seId, HuVecF *pos)
{
    return HuAudFXPlayPan(seId, M716_PanGet(mask, pos));
}

void fn_1_E364(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    HuAudFXPlayDelayPan(seId, M716_PanGet(mask, pos), delay);
}

s32 fn_1_E62C(u16 mask, s32 seId, HuVecF *pos)
{
    M716_PANINFO *info = M716_PanInfoGet(mask);
    HU3D_CAMERA *cam = M716_CameraGet(mask);
    HuVecF screen;
    float dist = M716_Project(pos, &screen, cam, info);
    s32 vol = M716_VolumeCalc(dist);
    return HuAudFXPlayVolPan(seId, vol, M716_PanCalc(&screen, info));
}

void fn_1_EA24(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    M716_PANINFO *info = M716_PanInfoGet(mask);
    HU3D_CAMERA *cam = M716_CameraGet(mask);
    HuVecF screen;
    float dist = M716_Project(pos, &screen, cam, info);
    s32 vol = M716_VolumeCalc(dist);
    HuAudFXPlayDelayVolPan(seId, vol, M716_PanCalc(&screen, info), delay);
}

s16 fn_1_EE24(u16 mask, s32 seNo, HuVecF *pos)
{
    s16 pan = M716_PanGet(mask, pos);
    HuAudFXPanning(seNo, pan);
    return pan;
}

void fn_1_F0F4(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M716_PanGet(mask, pos));
}

BOOL fn_1_F3B4(u16 mask, s32 seNo, HuVecF *pos)
{
    return HuAudFXVolSet(seNo, M716_VolumeCalc(M716_CameraDist(mask, pos))) == 0;
}

void fn_1_F554(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoiceVolSet(charNo, M716_VolumeCalc(M716_CameraDist(mask, pos)));
}

void fn_1_F6EC(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M716_PanGet(mask, pos));
    CharModelVoiceVolSet(charNo, M716_VolumeCalc(M716_CameraDist(mask, pos)));
}

BOOL fn_1_FB38(s32 seNo, s16 pitch)
{
    return HuAudFXPitchSet(seNo, pitch) == 0;
}

/* ---- Sprite animation cache: std::map<u32 dataNum, ANIMDATA *> ---- */

M716_TREE *lbl_1_bss_60;

#define M716_TREE_PARENT(node) ((M716_TREENODE *)((node)->parentColor & ~1))
#define M716_TREE_RED(node) ((node)->parentColor & 1)
#define M716_TREE_END(tree) ((M716_TREENODE *)&(tree)->root)

static inline M716_TREE *M716_AnimCacheCreate(void)
{
    M716_TREE *tree = lbl_1_bss_60;
    if (tree == NULL) {
        tree = fn_1_113BC(sizeof(M716_TREE));
        if (tree) {
            u8 comp;
            u8 alloc;
            lbl_1_bss_60 = tree;
            fn_1_1091C(tree, &comp, &alloc);
        }
    }
    return tree;
}

static inline void M716_TreeClear(M716_TREE *tree)
{
    if (tree && tree->root) {
        fn_1_104B0(tree, tree->root);
    }
}

static inline ANIMDATA *M716_AnimCacheGet(u32 dataNum)
{
    M716_TREE *tree = lbl_1_bss_60;
    M716_TREENODE *it;
    ANIMDATA *anim;
    fn_1_103A4(&it, tree, &dataNum);
    if (it != M716_TREE_END(tree)) {
        return it->value;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_1027C(tree, &dataNum)->value = anim;
    HuSprAnimLock(anim);
    return anim;
}

M716_TREE *fn_1_FB70(void)
{
    return M716_AnimCacheCreate();
}

M716_TREE *fn_1_FBF0(M716_TREE *tree, s16 del)
{
    if (tree) {
        M716_TreeClear(tree);
        if (del > 0) {
            fn_1_114BC(tree);
        }
    }
    return tree;
}

void fn_1_FC74(void)
{
    M716_TREE *tree = lbl_1_bss_60;
    if (tree) {
        M716_TreeClear(tree);
        if (tree) {
            lbl_1_bss_60 = NULL;
        }
        fn_1_114BC(tree);
    }
}

ANIMDATA *fn_1_FD10(u32 dataNum)
{
    return M716_AnimCacheGet(dataNum);
}

M716_TREE *fn_1_FDD0(void)
{
    return M716_AnimCacheCreate();
}

void fn_1_FE50(void)
{
    M716_TREE *tree = lbl_1_bss_60;
    if (tree) {
        M716_TreeClear(tree);
        if (tree) {
            lbl_1_bss_60 = NULL;
        }
        fn_1_114BC(tree);
    }
}

void fn_1_FEEC(u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    while (dataNum != end) {
        M716_AnimCacheGet(*dataNum++);
    }
}

ANIMDATA *fn_1_FFDC(u32 dataNum)
{
    return M716_AnimCacheGet(dataNum);
}

void fn_1_100B8(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT)
{
    ANIMDATA *anim = M716_AnimCacheGet(dataNum);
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

M716_TREE *fn_1_10200(M716_TREE *tree, s16 del)
{
    if (tree) {
        M716_TreeClear(tree);
        if (del > 0) {
            fn_1_114BC(tree);
        }
    }
    return tree;
}

/* operator[]: find the key or insert it with a NULL value. */
M716_TREEPAIR *fn_1_1027C(M716_TREE *tree, u32 *key)
{
    M716_TREENODE *found = NULL;
    M716_TREENODE *parent = M716_TREE_END(tree);
    M716_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M716_TREEPAIR pair;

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
        return (M716_TREEPAIR *)&fn_1_1095C(tree, parent, left, leftmost, &pair)->key;
    }
    return (M716_TREEPAIR *)&found->key;
}

/* find(): lower bound, then end() unless the keys are equal. */
void fn_1_103A4(M716_TREENODE **result, M716_TREE *tree, u32 *key)
{
    M716_TREENODE *node = tree->root;
    M716_TREENODE *lower = M716_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M716_TREE_END(tree) || *key < lower->key) {
        *result = M716_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

void fn_1_110F0(void *alloc);
void fn_1_110F4(M716_TREE *tree);
void fn_1_11120(void *alloc, void *pair);

/* Destroys a subtree (the target inlines two levels of the recursion). */
void fn_1_104B0(M716_TREE *tree, M716_TREENODE *node)
{
    if (node->left) {
        fn_1_104B0(tree, node->left);
    }
    if (node->right) {
        fn_1_104B0(tree, node->right);
    }
    fn_1_11120(fn_1_10918(tree), &node->key);
    fn_1_110F8(fn_1_10910(tree), node, 1);
}

void *fn_1_10910(M716_TREE *tree)
{
    return &tree->root;
}

void *fn_1_10918(M716_TREE *tree)
{
    return tree;
}

M716_TREE *fn_1_1091C(M716_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M716_TREE_END(tree);
    return tree;
}

M716_TREENODE *fn_1_1095C(M716_TREE *tree, M716_TREENODE *parent, u8 left, u8 leftmost, M716_TREEPAIR *pair)
{
    M716_TREENODE *node;
    if (tree->size > (u32)-2) {
        fprintf(M716_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_113BC(sizeof(M716_TREENODE));
    if (node == NULL) {
        fprintf(M716_STDERR, "Memory allocation failure");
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
    fn_1_10AC4(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* Red-black rebalance after an insert. */
void fn_1_10AC4(M716_TREENODE *x, M716_TREENODE *root)
{
    M716_TREENODE *y;
    x->parentColor |= 1;
    while (x != root && M716_TREE_RED(M716_TREE_PARENT(x))) {
        M716_TREENODE *parent = M716_TREE_PARENT(x);
        M716_TREENODE *grand = M716_TREE_PARENT(parent);
        if (parent == grand->left) {
            y = grand->right;
            if (y && M716_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->right) {
                    x = parent;
                    fn_1_10FCC(x, &root);
                }
                M716_TREE_PARENT(x)->parentColor &= ~1;
                M716_TREE_PARENT(M716_TREE_PARENT(x))->parentColor |= 1;
                fn_1_10F04(M716_TREE_PARENT(M716_TREE_PARENT(x)), &root);
            }
        }
        else {
            y = grand->left;
            if (y && M716_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->left) {
                    x = parent;
                    fn_1_10F04(x, &root);
                }
                M716_TREE_PARENT(x)->parentColor &= ~1;
                M716_TREE_PARENT(M716_TREE_PARENT(x))->parentColor |= 1;
                fn_1_10FCC(M716_TREE_PARENT(M716_TREE_PARENT(x)), &root);
            }
        }
    }
    root->parentColor &= ~1;
}

/* Rotate right. */
void fn_1_10F04(M716_TREENODE *x, M716_TREENODE **root)
{
    M716_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M716_TREE_PARENT(x)->left) {
        M716_TREE_PARENT(x)->left = y;
    }
    else {
        M716_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* Rotate left. */
void fn_1_10FCC(M716_TREENODE *x, M716_TREENODE **root)
{
    M716_TREENODE *y = x->right;
    if (*root == x) {
        *root = y;
    }
    x->right = y->left;
    if (y->left) {
        y->left->parentColor = (u32)x | (y->left->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M716_TREE_PARENT(x)->left) {
        M716_TREE_PARENT(x)->left = y;
    }
    else {
        M716_TREE_PARENT(x)->right = y;
    }
    y->left = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

M716_TREE *fn_1_11094(M716_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_60 = NULL;
        if (del > 0) {
            fn_1_114BC(tree);
        }
    }
    return tree;
}

void fn_1_110F0(void *alloc) { }

void fn_1_110F4(M716_TREE *tree) { }

void fn_1_110F8(void *alloc, M716_TREENODE *node, s32 num)
{
    fn_1_114BC(node);
}

void fn_1_11120(void *alloc, void *pair) { }

/* ---- heap.cpp ---- */

extern const s32 lbl_1_rodata_1C8; /* heap size (game.c) */
const s32 lbl_1_rodata_4A0 = 1; /* heap kind */

M716_MEMMAN *lbl_1_bss_68;

static inline void *M716_HeapAlloc(s32 size)
{
    void *ptr;
    switch (lbl_1_rodata_4A0) {
        case 0:
            ptr = HuMemDirectMallocNum(HEAP_HEAP, size, 0x10000000);
            break;
        default:
            ptr = HuMemDirectMallocNum(HEAP_MODEL, size, 0x10000000);
            break;
    }
    return ptr;
}

void *fn_1_11124(s32 size)
{
    return M716_HeapAlloc(size);
}

void fn_1_111A8(void)
{
    if (lbl_1_bss_68 == NULL) {
        s32 size = lbl_1_rodata_1C8;
        lbl_1_bss_68 = fn_1_11618(M716_HeapAlloc(size), size);
    }
}

/* ---- MSL pointer-to-member runtime (ptmf), as in m717 sub6 ---- */
#ifdef __MWERKS__
/* __ptmf_test: nonzero if the member pointer is set. */
asm s32 fn_1_11274(register void *ptmf)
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
asm s32 fn_1_112A4(register void *a, register void *b)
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
asm void fn_1_112E0(void)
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
asm void fn_1_11314(void)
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
asm void fn_1_11348(void)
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
asm void fn_1_11370(void)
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
asm void *fn_1_11398(register s32 offset, register void *src, register void *dst)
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

void *fn_1_113BC(u32 size)
{
    void *ptr;
    if (lbl_1_bss_68 == NULL) {
        fn_1_111A8();
    }
    ptr = fn_1_11808(lbl_1_bss_68, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void *fn_1_1143C(u32 size)
{
    void *ptr;
    if (lbl_1_bss_68 == NULL) {
        fn_1_111A8();
    }
    ptr = fn_1_11808(lbl_1_bss_68, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void fn_1_114BC(void *ptr)
{
    if (!lbl_1_bss_68) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_11668(lbl_1_bss_68, ptr);
}

void fn_1_11520(void *ptr)
{
    if (!lbl_1_bss_68) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_11668(lbl_1_bss_68, ptr);
}

/* ---- heap.cpp: the block allocator ---- */

/* Takes size bytes from a free block, splitting it when 32 bytes or more are left. */
void *fn_1_11584(M716_MEMMAN *man, M716_MEMBLOCK *block, s32 size)
{
    M716_MEMBLOCK *rest;
    s32 restSize;
    if (block == NULL) {
        return NULL;
    }
    restSize = block->size - size;
    if (restSize < 32) {
        block->size = -block->size;
        return block + 1;
    }
    rest = (M716_MEMBLOCK *)((u8 *)block + size);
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

M716_MEMMAN *fn_1_11618(void *buf, s32 size)
{
    M716_MEMMAN *man = buf;
    fn_1_11790(man, man + 1, size - sizeof(M716_MEMMAN));
    return man;
}

void fn_1_11668(M716_MEMMAN *man, void *ptr)
{
    M716_MEMBLOCK *block;
    M716_MEMBLOCK *next;
    M716_MEMBLOCK *prev;
    if (ptr == NULL) {
        return;
    }
    block = (M716_MEMBLOCK *)ptr - 1;
    block->size = -block->size;
    block->freeNext = man->freeList;
    man->freeList = block;
    next = block->next;
    if (next->size > 0 && next > block) {
        block->size += next->size;
        block->next = next->next;
        next->next->prev = block;
        fn_1_1174C(man, next);
    }
    prev = block->prev;
    if (prev->size > 0 && prev < block) {
        prev->size += block->size;
        prev->next = block->next;
        prev->next->prev = prev;
        fn_1_1174C(man, block);
    }
}

/* Unlinks a block from the free list. */
void fn_1_1174C(M716_MEMMAN *man, M716_MEMBLOCK *block)
{
    M716_MEMBLOCK **link;
    man->freeNum--;
    for (link = &man->freeList; *link != block; link = &(*link)->freeNext) { }
    *link = block->freeNext;
}

void fn_1_11790(M716_MEMMAN *man, void *start, s32 size)
{
    M716_MEMBLOCK *first = (M716_MEMBLOCK *)(((u32)start + 31) & ~31);
    size = (size - ((u32)first - (u32)start)) & ~31;
    man->freeList = first;
    man->freeNum = 1;
    man->first = first;
    first->next = first;
    first->prev = first;
    first->size = size;
    first->freeNext = NULL;
}

void *fn_1_11808(M716_MEMMAN *man, u32 size)
{
    size = ((size + 31) & ~31) + sizeof(M716_MEMBLOCK);
    return fn_1_11584(man, fn_1_11870(man, size), size);
}

/* First fit: removes and returns the first free block of at least size bytes. */
M716_MEMBLOCK *fn_1_11870(M716_MEMMAN *man, u32 size)
{
    M716_MEMBLOCK **link = &man->freeList;
    while (*link) {
        M716_MEMBLOCK *block = *link;
        if (block->size >= size) {
            *link = block->freeNext;
            return block;
        }
        link = &block->freeNext;
    }
    return NULL;
}

/* ---- camera.cpp ---- */

/* Turns the view: pitch about the camera's right axis, then yaw about world Y. */
void fn_1_118C8(M716_CAMERA *cam, float pitch, float yaw)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    Mtx pitchMtx;
    Mtx yawMtx;

    fn_1_11CAC(cam, &right, &up, &back);
    PSMTXRotAxisRad(pitchMtx, &right, 0.017453292f * pitch);
    PSMTXRotRad(yawMtx, 'Y', 0.017453292f * yaw);
    PSMTXConcat(pitchMtx, yawMtx, rot);
    PSMTXMultVecSR(rot, &back, &back);
    PSMTXMultVecSR(rot, &up, &cam->up);
    PSVECSubtract(&cam->pos, &back, &cam->target);
}

/* Sets the pitch (degrees) about the camera's right axis. */
void fn_1_1198C(M716_CAMERA *cam, float pitch)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    float xx, zz;
    float len;

    fn_1_11CAC(cam, &right, &up, &back);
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
void fn_1_11BE4(M716_CAMERA *cam, float roll)
{
    HuVecF dir;
    Mtx rot;
    PSVECSubtract(&cam->target, &cam->pos, &dir);
    PSMTXRotAxisRad(rot, &dir, 0.017453292f * roll);
    PSMTXMultVec(rot, &cam->up, &cam->up);
}

/* Levels the camera: up becomes perpendicular to the right axis in the horizontal plane. */
void fn_1_11C50(M716_CAMERA *cam)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    fn_1_11CAC(cam, &right, &up, &back);
    right.y = 0.0f;
    PSVECCrossProduct(&back, &right, &cam->up);
}

void fn_1_11CAC(M716_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back)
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

void fn_1_11D54(M716_CAMERA *cam, Mtx out)
{
    C_MTXLookAt(out, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(out, out);
}

/* Moves the camera by a vector given in view space. */
void fn_1_11DA8(M716_CAMERA *cam, HuVecF *ofs)
{
    Mtx m;
    HuVecF world;
    C_MTXLookAt(m, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(m, m);
    PSMTXMultVecSR(m, ofs, &world);
    fn_1_11E10(cam, &world);
}

void fn_1_11E10(M716_CAMERA *cam, HuVecF *ofs)
{
    PSVECAdd(ofs, &cam->target, &cam->target);
    PSVECAdd(ofs, &cam->pos, &cam->pos);
}

void fn_1_11E64(M716_CAMERA *cam)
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
void fn_1_11EF8(M716_CAMERA *cam, HuVecF *pos)
{
    HuVecF ofs;
    PSVECSubtract(pos, &cam->pos, &ofs);
    cam->pos.x = pos->x;
    cam->pos.y = pos->y;
    cam->pos.z = pos->z;
    PSVECAdd(&cam->target, &ofs, &cam->target);
}

/* Moves the camera to the point t of the way from a to b, keeping the view direction. */
void fn_1_11F64(M716_CAMERA *cam, HuVecF *a, HuVecF *b, float t)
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

void fn_1_1201C(M716_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosSetV(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_1205C(M716_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_1209C(M716_CAMERA *cam)
{
    Hu3DShadowPosSet(&cam->pos, &cam->up, &cam->target);
}

/* ---- camera_ut0.cpp ---- */

static inline void M716_CamFitInit(M716_CAMFIT *fit)
{
    fit->pts.cap = 0;
    fit->pts.size = 0;
    fit->pts.data = NULL;
    fit->rad.cap = 0;
    fit->rad.size = 0;
    fit->rad.data = NULL;
}

static inline void M716_CamFitKill(M716_CAMFIT *fit)
{
    if (fit->rad.data) {
        fn_1_114BC(fit->rad.data);
    }
    fn_1_13E20(&fit->pts, 0);
}

/* Moves cam so that every target sphere fits in the view; returns the distance. */
float fn_1_120D4(M716_CAMERA *cam, M716_FITVIEW *view, M716_VECTOR *targets)
{
    M716_CAMFIT fit;
    float dist;
    M716_CamFitInit(&fit);
    fn_1_125E8(&fit, cam, view, targets);
    dist = fit.dist;
    M716_CamFitKill(&fit);
    return dist;
}

M716_CAMFIT *fn_1_121A0(M716_CAMFIT *fit, s16 del)
{
    if (fit) {
        if (&fit->rad && &fit->rad && &fit->rad && fit->rad.data) {
            fn_1_114BC(fit->rad.data);
        }
        if (&fit->pts && &fit->pts) {
            fn_1_13E20(&fit->pts, 0);
        }
        if (del > 0) {
            fn_1_114BC(fit);
        }
    }
    return fit;
}

M716_VECTOR *fn_1_1226C(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_114BC(vec->data);
        }
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

M716_VECTOR *fn_1_12300(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_114BC(vec->data);
        }
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

/* As fn_1_120D4 for one target. */
float fn_1_1238C(M716_CAMERA *cam, M716_FITVIEW *view, M716_FITTARGET *target)
{
    M716_VECTOR targets;
    M716_CAMFIT fit;
    float dist;
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_13380(&targets, 1, &target);
    M716_CamFitInit(&fit);
    fn_1_125E8(&fit, cam, view, &targets);
    dist = fit.dist;
    M716_CamFitKill(&fit);
    if (targets.data) {
        fn_1_114BC(targets.data);
    }
    return dist;
}

M716_VECTOR *fn_1_124C8(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_114BC(vec->data);
        }
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

M716_VECTOR *fn_1_1255C(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_114BC(vec->data);
        }
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

void fn_1_125E8(M716_CAMFIT *fit, M716_CAMERA *cam, M716_FITVIEW *view, M716_VECTOR *targets)
{
    if (fn_1_12678(fit, cam, targets) > 0) {
        fn_1_12840(fit, view);
        fn_1_129E0(fit);
        fn_1_12CB8(fit);
        fn_1_12D8C(fit, view);
        fn_1_1309C(fit, cam);
    }
}

/* Collects the targets with a radius, in view space. */
s32 fn_1_12678(M716_CAMFIT *fit, M716_CAMERA *cam, M716_VECTOR *targets)
{
    s32 num = targets->size;
    s32 i;
    if (num <= 0) {
        return 0;
    }
    C_MTXLookAt(fit->view, &cam->pos, &cam->up, &cam->target);
    fn_1_13DC4(&fit->pts);
    fit->rad.size = 0;
    fn_1_13BA0(&fit->pts, num);
    fn_1_13478(&fit->rad, num);
    for (i = 0; i < num; i++) {
        M716_FITTARGET *target = ((M716_FITTARGET **)targets->data)[i];
        float radius = target->radius;
        if (!(radius <= 0.0f)) {
            fn_1_135AC(&fit->pts, (HuVecF *)fit->pts.data + fit->pts.size, 1, &target->pos);
            fn_1_1518(&fit->rad, (u32 *)fit->rad.data + fit->rad.size, 1, (u32 *)&radius);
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

void fn_1_12840(M716_CAMFIT *fit, M716_FITVIEW *view)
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
void fn_1_129E0(M716_CAMFIT *fit)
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

void fn_1_12CB8(M716_CAMFIT *fit)
{
    fit->halfW = (fit->maxX - fit->minX) * 0.5f / fit->scaleX;
    fit->halfH = (fit->maxY - fit->minY) * 0.5f / fit->scaleY;
    fit->dist = (fit->halfW > fit->halfH) ? fit->halfW : fit->halfH;
}

/* Widens the bounds to the view's aspect ratio and adds the margins. */
void fn_1_12D8C(M716_CAMFIT *fit, M716_FITVIEW *view)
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

void fn_1_1309C(M716_CAMFIT *fit, M716_CAMERA *cam)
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

void fn_1_13164(M716_FITVIEW *view)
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
void fn_1_131F8(M716_FITVIEW *view, u16 bit)
{
    float fov;
    float near;
    float far;
    Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
    Hu3DCameraPerspectiveSet(bit, 57.29578f * view->fov, near, far, view->w / view->h);
}

/* Reads the fov of a Hu3D camera into the view (in radians). */
void fn_1_13270(M716_FITVIEW *view, u16 bit)
{
    float tmp;
    Hu3DCameraPerspectiveGet(bit, &view->fov, &tmp, &tmp);
    view->fov = 0.017453292f * view->fov;
}

M716_VECTOR *fn_1_132C8(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_13E20(vec, 0);
        }
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

M716_VECTOR *fn_1_13328(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_13E20(vec, 0);
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

void fn_1_13380(M716_VECTOR *vec, s32 num, void *value)
{
    if (num) {
        u32 *data;
        u32 n;
        if ((u32)num > 0x3FFFFFFF) {
            fprintf(M716_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_113BC(num * 4);
        if (data == NULL) {
            fprintf(M716_STDERR, "Memory allocation failure");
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
void fn_1_13478(M716_VECTOR *vec, u32 num)
{
    M716_VectorReserve(vec, num, 4, 0x3FFFFFFF);
}

void fn_1_135AC(M716_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    M716_VectorInsert(vec, pos, num, value, sizeof(HuVecF), 0x15555555);
}

void fn_1_13BA0(M716_VECTOR *vec, u32 num)
{
    M716_VectorReserve(vec, num, sizeof(HuVecF), 0x15555555);
}

void fn_1_13DC4(M716_VECTOR *vec)
{
    vec->size = 0;
}

void *fn_1_13E20(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        vec->size = 0;
        if (vec->data) {
            fn_1_114BC(vec->data);
        }
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}
/* from m756DLL lib fn_1_15498 */
extern void *lbl_1_data_9A8[8];
M716_CAMMOTION *fn_1_13EC4(M716_CAMMOTION *cam, u32 dataNum, u16 camBit)
{
    cam->model.id = -1;
    fn_1_1B810(&cam->listener, 1002);
    cam->vtbl = lbl_1_data_9A8;
    cam->listener.vtbl = &lbl_1_data_9A8[2];
    cam->motion = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_13FEC(cam, camBit);
    fn_1_1F880(&cam->model, 0x40000002);
    return cam;
}

/* from m756DLL lib fn_1_15530 */
M716_CAMMOTION *fn_1_13F5C(M716_CAMMOTION *cam, s16 del)
{
    if (cam) {
        cam->vtbl = lbl_1_data_9A8;
        cam->listener.vtbl = &lbl_1_data_9A8[2];
        Hu3DMotionKill(cam->motion);
        fn_1_1B8EC(&cam->listener, 0);
        if (cam) {
            fn_1_1F838(&cam->model, -1);
        }
        if (del > 0) {
            fn_1_114BC(cam);
        }
    }
    return cam;
}

/* from m756DLL lib fn_1_155C0 */
void fn_1_13FEC(M716_CAMMOTION *cam, u16 camBit)
{
    fn_1_1F838(&cam->model, Hu3DModelCameraCreate(cam->motion, camBit));
    Hu3DCameraMotionStart(cam->model.id, camBit);
    fn_1_1FC14(&cam->model, 0);
    fn_1_209DC(&cam->model, 1.0f, 1);
}

/* from m756DLL lib fn_1_1564C */
void fn_1_14078(M716_CAMMOTION *cam, u16 camBit)
{
    if (fn_1_14128(cam)) {
        Hu3DCameraMotionOn(cam->model.id, camBit);
    }
}

/* from m756DLL lib fn_1_156A8 */
void fn_1_140D4(M716_CAMMOTION *cam)
{
    if (fn_1_14128(cam)) {
        Hu3DCameraMotionOff(cam->model.id);
    }
}

/* from m756DLL lib fn_1_156FC */
u8 fn_1_14128(M716_CAMMOTION *cam)
{
    return cam->model.id != -1;
}

/* from m756DLL lib fn_1_15730 */
float fn_1_1415C(M716_CAMMOTION *cam)
{
    float max;
    if (cam->model.id == -1) {
        return 0.0f;
    }
    max = fn_1_20940(&cam->model);
    return fn_1_20854(&cam->model) / max;
}

/* from m756DLL lib fn_1_157A8 */
void fn_1_141D4(M716_CAMMOTION *cam)
{
    if (cam->model.id != -1 && fn_1_20B84(&cam->model)) {
        fn_1_1F838(&cam->model, -1);
    }
}

/* from m756DLL lib fn_1_15808 */
void fn_1_14234(M716_LISTENER *listener)
{
    fn_1_141D4((M716_CAMMOTION *)((u8 *)listener - 4));
}

/* from m756DLL lib fn_1_15810 */
M716_CAMMOTION *fn_1_1423C(M716_LISTENER *listener, s16 del)
{
    return fn_1_13F5C((M716_CAMMOTION *)((u8 *)listener - 4), del);
}

/* from m756DLL lib fn_1_15818 */
M716_MODEL *fn_1_14244(M716_MODEL *model, s16 del)
{
    if (model) {
        fn_1_1F838(model, -1);
        if (del > 0) {
            fn_1_114BC(model);
        }
    }
    return model;
}
/* camera motion vtable: rtti words, then dtor/event entries */
void *lbl_1_data_9A8[8] = { NULL, NULL, NULL, NULL, fn_1_1423C, fn_1_14234, fn_1_13F5C, fn_1_141D4 };



/* ---- camera_ut1.cpp ---- */

static inline void M716_CamFromQuat(M716_CAMERA *cam, HuVecF *pos, Quaternion *rot)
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

/* Motion names by the low 16 bits of their data number, for the warning in fn_1_14B28. */
char *lbl_1_data_1234[196] = {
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

M716_CHARMODEL *fn_1_1429C(M716_CHARMODEL *chr, s32 charNo, s32 type)
{
    fn_1_1F5C0(&chr->model, charNo, type);
    chr->charNo = charNo;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    CharMotionDataClose(chr->charNo);
    return chr;
}

M716_VECTOR *fn_1_14328(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_1536C(vec, 0);
        }
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

M716_VECTOR *fn_1_14388(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1536C(vec, 0);
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

M716_CHARMODEL *fn_1_143E0(M716_CHARMODEL *chr)
{
    chr->model.id = -1;
    chr->charNo = -1;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    return chr;
}

M716_CHARMODEL *fn_1_14438(M716_CHARMODEL *chr, s16 del)
{
    if (chr) {
        M716_CHARMOTFUNC func;
        func.func = CharMotionKill;
        func.charNo = chr->charNo;
        fn_1_14CBC(chr->motions.data, (M716_CHARMOT *)chr->motions.data + chr->motions.size, &func);
        CharMotionDataClose(chr->charNo);
        if (&chr->motions && &chr->motions) {
            fn_1_1536C(&chr->motions, 0);
        }
        if (chr && chr) {
            fn_1_1F838(&chr->model, -1);
        }
        if (del > 0) {
            fn_1_114BC(chr);
        }
    }
    return chr;
}

void fn_1_1454C(M716_CHARMODEL *chr, s16 id, s32 charNo)
{
    fn_1_1F838(&chr->model, id);
    chr->charNo = charNo;
}

static inline s16 M716_CharMotAdd(M716_CHARMODEL *chr, u32 dataNum)
{
    s16 motId = CharMotionCreate(chr->charNo, dataNum);
    M716_CHARMOT entry;
    entry.dataNum = dataNum;
    entry.motId = motId;
    fn_1_14D34(&chr->motions, (M716_CHARMOT *)chr->motions.data + chr->motions.size, 1, &entry);
    CharMotionDataClose(chr->charNo);
    return motId;
}

void fn_1_14590(M716_CHARMODEL *chr, u32 dataNum)
{
    M716_CharMotAdd(chr, dataNum);
}

void fn_1_14620(M716_CHARMODEL *chr, u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    u32 *p;
    for (p = dataNum; p != end; p++) {
        M716_CharMotAdd(chr, *p);
    }
}

void fn_1_146D8(M716_CHARMODEL *chr, u32 dataNum, u32 attr)
{
    s16 cur;
    s16 motId;
    if (CharMotionEndCheck(chr->charNo)) {
        cur = -1;
    }
    else {
        cur = Hu3DMotionIDGet(chr->model.id);
    }
    motId = fn_1_14B28(chr, dataNum);
    if (motId != cur) {
        CharMotionSet(chr->charNo, motId);
        fn_1_1F8B8(&chr->model, (0x40000007 & ~attr) | 0x40000000);
        fn_1_1F880(&chr->model, attr & 0x40000007);
    }
}

void fn_1_147A8(M716_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr)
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
    motId = fn_1_14B28(chr, dataNum);
    if (motId != cur) {
        CharModelAttrSet(chr->charNo, 0x40000002);
        CharMotionShiftSet(chr->charNo, motId, shift, start, attr);
    }
}

void fn_1_14898(M716_CHARMODEL *chr, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_14B28(chr, dataNum), attr);
}

void fn_1_148D4(M716_CHARMODEL *chr, float time)
{
    CharMotionTimeSet(chr->charNo, time);
}

float fn_1_14910(M716_CHARMODEL *chr)
{
    if (CharMotionShiftIDGet(chr->charNo) >= 0) {
        return CharMotionShiftTimeGet(chr->charNo) - 1.0f;
    }
    return CharMotionTimeGet(chr->charNo);
}

float fn_1_1497C(M716_CHARMODEL *chr)
{
    return CharMotionMaxTimeGet(chr->charNo);
}

u8 fn_1_149B0(M716_CHARMODEL *chr)
{
    return CharMotionEndCheck(chr->charNo) != 0;
}

u32 fn_1_149F4(M716_CHARMODEL *chr)
{
    return (u32)(s32)(s16)CharMotionShiftIDGet(chr->charNo) >> 31;
}

void fn_1_14A30(M716_CHARMODEL *chr, u32 dataNum)
{
    s16 id = chr->model.id;
    Hu3DMotionOverlaySet(id, fn_1_14B28(chr, dataNum));
}

void fn_1_14A84(M716_CHARMODEL *chr)
{
    CharModelAttrReset(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 1);
}

void fn_1_14ACC(M716_CHARMODEL *chr)
{
    CharModelAttrSet(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 0);
}

u8 fn_1_14B14(M716_CHARMOT *entry, u32 dataNum)
{
    return entry->dataNum == dataNum;
}

/* Motion id for a data number, loading it the first time it is asked for. */
s16 fn_1_14B28(M716_CHARMODEL *chr, u32 dataNum)
{
    M716_CHARMOT *begin = chr->motions.data;
    M716_CHARMOT *end = begin + chr->motions.size;
    M716_CHARMOT *it;
    for (it = begin; it != end; it++) {
        if (fn_1_14B14(it, dataNum)) {
            break;
        }
    }
    if (it == end) {
        printf("****** Requested %s is not registered.\n", lbl_1_data_1234[dataNum & 0xFFFF]);
        M716_CharMotAdd(chr, dataNum);
        return ((M716_CHARMOT *)chr->motions.data)[chr->motions.size - 1].motId;
    }
    return it->motId;
}

void fn_1_14CBC(M716_CHARMOT *begin, M716_CHARMOT *end, M716_CHARMOTFUNC *func)
{
    for (; begin != end; begin++) {
        func->func(func->charNo, begin->motId);
    }
}

void fn_1_14D34(M716_VECTOR *vec, M716_CHARMOT *pos, s32 num, M716_CHARMOT *value)
{
    M716_VectorInsert(vec, pos, num, value, sizeof(M716_CHARMOT), 0x1FFFFFFF);
}

void *fn_1_1536C(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_153F8(vec);
        if (vec->data) {
            fn_1_114BC(vec->data);
        }
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

void fn_1_153F8(M716_VECTOR *vec)
{
    vec->size = 0;
}

/* ---- debug.cpp ---- */

void fn_1_15454(void) { }

void fn_1_15458(void) { }

M716_DEBUGCAM *fn_1_1545C(M716_DEBUGCAM *dbg)
{
    dbg->flag7 = 0;
    dbg->flag6 = 0;
    dbg->flag5 = 1;
    fn_1_11E64(&dbg->cam);
    return dbg;
}

void fn_1_154C0(M716_DEBUGCAM *dbg, s32 a, s32 b) { }

M716_CAMERA *fn_1_154C4(M716_CAMERA *dst, M716_CAMERA *src)
{
    *dst = *src;
    return dst;
}

/* ---- event.cpp: CEventBroadcaster and its std::map / std::set / priority_queue code ---- */

M716_BROADCASTER *lbl_1_bss_70;
void *lbl_1_bss_14;

/* CEventReceiver vtables: slot 3 is OnEvent, pure in the base. */
void *lbl_1_data_15E0[4] = { NULL, NULL, fn_1_162F8, NULL };
extern void *lbl_1_data_AC[];

#define M716_SET_END(set) ((M716_TREENODE *)&(set)->root)
#define M716_SET_PARENT(node, parent) ((node)->parentColor = (u32)(parent) | ((node)->parentColor & 1))

static inline M716_TREENODE *M716_TreeMin(M716_TREENODE *node)
{
    while (node->left) {
        node = node->left;
    }
    return node;
}

/* In-order successor; the header (end) follows the last node. */
static inline M716_TREENODE *M716_TreeNext(M716_TREENODE *node)
{
    M716_TREENODE *parent;
    if (node->right) {
        return M716_TreeMin(node->right);
    }
    while (node != (parent = M716_TREE_PARENT(node))->left) {
        node = parent;
    }
    return parent;
}

/* Links a new node under parent and rebalances. */
static inline void M716_TreeLink(u32 *size, M716_TREENODE **rootp, M716_TREENODE **leftmostp, M716_TREENODE *parent, u8 left,
    u8 leftmost, M716_TREENODE *node)
{
    node->right = NULL;
    node->left = NULL;
    M716_SET_PARENT(node, parent);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    (*size)++;
    fn_1_10AC4(node, *rootp);
    if (leftmost) {
        *leftmostp = node;
    }
}

static inline void M716_BroadcasterInit(M716_BROADCASTER *bc)
{
    u8 comp;
    u8 alloc;
    u8 qcomp;
    M716_VECTOR empty;
    fn_1_17640(&bc->channels, &comp, &alloc);
    empty.cap = 0;
    empty.size = 0;
    empty.data = NULL;
    fn_1_1A558(&bc->queue, &qcomp, &empty);
    fn_1_19AD4(&empty, 0);
    lbl_1_bss_70 = bc;
    bc->frame = 0;
    bc->time = 0.0f;
}

M716_BROADCASTER *fn_1_15524(M716_BROADCASTER *bc)
{
    M716_BroadcasterInit(bc);
    return bc;
}

M716_EVQUEUE *fn_1_155DC(M716_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue && queue) {
            fn_1_19AD4(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_114BC(queue);
        }
    }
    return queue;
}

M716_EVQUEUE *fn_1_15644(M716_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue) {
            fn_1_19AD4(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_114BC(queue);
        }
    }
    return queue;
}

M716_VECTOR *fn_1_156A4(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_19AD4(vec, 0);
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

M716_TREE *fn_1_156FC(M716_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_16D0C(map, (M716_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_114BC(map);
        }
    }
    return map;
}

static inline void M716_BroadcasterKill(M716_BROADCASTER *bc)
{
    lbl_1_bss_70 = NULL;
    if (&bc->queue && &bc->queue && &bc->queue) {
        fn_1_19AD4(&bc->queue.events, 0);
    }
    if (bc && bc && bc->channels.root) {
        fn_1_16D0C(&bc->channels, (M716_CHNODE *)bc->channels.root);
    }
}

M716_BROADCASTER *fn_1_15780(M716_BROADCASTER *bc, s16 del)
{
    if (bc) {
        M716_BroadcasterKill(bc);
        if (del > 0) {
            fn_1_114BC(bc);
        }
    }
    return bc;
}

/* Subscribes value to channel ch, adding the channel the first time. */
void fn_1_1584C(M716_TREE *map, s32 ch, void *value)
{
    M716_INSRESULT result;
    M716_CHNODE *it;
    fn_1_16B48(&it, map, &ch);
    if (it == (M716_CHNODE *)M716_TREE_END(map)) {
        M716_SET set;
        M716_CHPAIR pair;
        M716_CHPAIR copy;
        M716_INSRESULT ins;
        u8 comp;
        u8 alloc;
        fn_1_17D20(&set, &comp, &alloc);
        fn_1_1977C(&pair, ch, &set);
        copy.ch = pair.ch;
        fn_1_17C1C(&copy.set, &pair.set);
        fn_1_174EC(&ins, map, &copy);
        it = ins.node;
        if (copy.set.root) {
            fn_1_17680(&copy.set, copy.set.root);
        }
        if (pair.set.root) {
            fn_1_17680(&pair.set, pair.set.root);
        }
        if (set.root) {
            fn_1_17680(&set, set.root);
        }
    }
    fn_1_17AE0(&result, &it->set, &value);
}

M716_CHPAIR *fn_1_159F8(M716_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_17680(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_114BC(pair);
        }
    }
    return pair;
}

M716_CHPAIR *fn_1_15A8C(M716_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_17680(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_114BC(pair);
        }
    }
    return pair;
}

/* Unsubscribes value from every channel. */
void fn_1_15B20(M716_TREE *map, void *value)
{
    M716_TREENODE *it = map->leftmost;
    M716_TREENODE *end = M716_TREE_END(map);
    while (it != end) {
        fn_1_16AAC(&((M716_CHNODE *)it)->set, &value);
        fn_1_16C54(&it);
    }
}

void *fn_1_15BB0(void *owner)
{
    M716_BROADCASTER *bc;
    lbl_1_bss_14 = owner;
    bc = fn_1_113BC(sizeof(M716_BROADCASTER));
    if (bc) {
        M716_BroadcasterInit(bc);
    }
    return owner;
}

void *fn_1_15C84(void *owner, s16 del)
{
    if (owner) {
        M716_BROADCASTER *bc = lbl_1_bss_70;
        if (bc) {
            M716_BroadcasterKill(bc);
            fn_1_114BC(bc);
        }
        if (owner) {
            lbl_1_bss_14 = NULL;
        }
        if (del > 0) {
            fn_1_114BC(owner);
        }
    }
    return owner;
}

/* Advances the clock one frame and delivers the queued messages that are due. */
void fn_1_15D88(void)
{
    M716_BROADCASTER *bc = lbl_1_bss_70;
    float time;
    if (bc) {
        bc->frame++;
        time = fn_1_198B4(bc->frame);
        bc->time = time;
        while (bc->queue.events.size) {
            M716_EVENT *event = bc->queue.events.data;
            if (event->time > time) {
                break;
            }
            fn_1_15E58(bc, (M716_EVMSG *)event);
            fn_1_1A440(&bc->queue);
        }
    }
}

static inline void M716_Dispatch(M716_BROADCASTER *bc, M716_EVMSG *msg)
{
    M716_CHNODE *it;
    fn_1_16B48(&it, &bc->channels, &msg->ch);
    if (it != (M716_CHNODE *)M716_TREE_END(&bc->channels) && it->set.size) {
        M716_EVFUNC func;
        M716_TREENODE *node;
        M716_TREENODE *end = M716_SET_END(&it->set);
        func.func = fn_1_16020;
        func.msg = msg;
        for (node = it->set.leftmost; node != end; fn_1_16C54(&node)) {
            func.func((M716_EVRECV *)node->key, func.msg);
        }
    }
    else {
        printf("CEventBroadcaster::WARNING\nlistener not found in ch.%d\n", msg->ch);
    }
}

void fn_1_15E58(M716_BROADCASTER *bc, M716_EVMSG *msg)
{
    M716_Dispatch(bc, msg);
}

u8 fn_1_16020(M716_EVRECV *recv, M716_EVMSG *msg)
{
    ((void (*)(M716_EVRECV *, M716_EVMSG *))recv->vtbl[3])(recv, msg);
    return 0;
}

static inline void M716_Send(M716_EVMSG *msg, float delay)
{
    M716_BROADCASTER *bc = lbl_1_bss_70;
    if (bc) {
        if (delay > 0.0f) {
            M716_EVENT event;
            float time = bc->time + delay;
            event.ch = msg->ch;
            event.p1 = msg->p1;
            event.p2 = msg->p2;
            event.time = time;
            fn_1_1A4C4(&bc->queue, &event);
        }
        else {
            M716_Dispatch(bc, msg);
        }
    }
}

void fn_1_16060(M716_EVMSG *msg, float delay)
{
    M716_Send(msg, delay);
}

/* CEventReceiver ctor and dtor. */
M716_EVRECV *fn_1_162DC(M716_EVRECV *recv)
{
    recv->vtbl = lbl_1_data_AC;
    recv->vtbl = lbl_1_data_15E0;
    return recv;
}

M716_EVRECV *fn_1_162F8(M716_EVRECV *recv, s16 del)
{
    if (recv) {
        M716_BROADCASTER *bc;
        recv->vtbl = lbl_1_data_15E0;
        bc = lbl_1_bss_70;
        if (bc) {
            fn_1_15B20(&bc->channels, recv);
        }
        if (recv) {
            recv->vtbl = lbl_1_data_AC;
        }
        if (del > 0) {
            fn_1_114BC(recv);
        }
    }
    return recv;
}

void fn_1_163E4(M716_EVRECV *recv, s32 ch)
{
    fn_1_1584C(&lbl_1_bss_70->channels, ch, recv);
}

void fn_1_16438(s32 ch, s32 p1, s32 p2, float delay)
{
    M716_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = p2;
    M716_Send(&msg, delay);
}

void fn_1_166FC(s32 ch, s32 p1, float delay)
{
    M716_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = 0;
    M716_Send(&msg, delay);
}

M716_TREE *fn_1_169B4(M716_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_16D0C(map, (M716_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_114BC(map);
        }
    }
    return map;
}

M716_SET *fn_1_16A30(M716_SET *set, s16 del)
{
    if (set) {
        if (set->root) {
            fn_1_17680(set, set->root);
        }
        if (del > 0) {
            fn_1_114BC(set);
        }
    }
    return set;
}

/* set::erase(value): 1 if it was there. */
u8 fn_1_16AAC(M716_SET *set, void **value)
{
    M716_TREENODE *it;
    fn_1_17D60(&it, set, value);
    if (it == M716_SET_END(set)) {
        return 0;
    }
    fn_1_18860(set, &it);
    return 1;
}

/* map::find (signed keys). */
void fn_1_16B48(M716_CHNODE **result, M716_TREE *map, s32 *ch)
{
    M716_CHNODE *node = (M716_CHNODE *)map->root;
    M716_CHNODE *lower = (M716_CHNODE *)M716_TREE_END(map);
    while (node) {
        if (!(node->ch < *ch)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == (M716_CHNODE *)M716_TREE_END(map) || *ch < lower->ch) {
        *result = (M716_CHNODE *)M716_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* iterator++ */
void fn_1_16C54(M716_TREENODE **it)
{
    *it = M716_TreeNext(*it);
}

/* Destroys a channel subtree with its listener sets. */
void fn_1_16D0C(M716_TREE *map, M716_CHNODE *node)
{
    if (node->left) {
        fn_1_16D0C(map, node->left);
    }
    if (node->right) {
        fn_1_16D0C(map, node->right);
    }
    fn_1_159F8((M716_CHPAIR *)&node->ch, -1);
    fn_1_114BC(node);
}

void *fn_1_174D4(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_174DC(void *tree)
{
    return tree;
}

void *fn_1_174E0(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_174E8(void *tree)
{
    return tree;
}

/* map::insert(pair) */
void fn_1_174EC(M716_INSRESULT *result, M716_TREE *map, void *pair)
{
    M716_CHPAIR *value = pair;
    M716_CHNODE *found = NULL;
    M716_CHNODE *parent = (M716_CHNODE *)M716_TREE_END(map);
    M716_CHNODE *node = (M716_CHNODE *)map->root;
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
        result->node = fn_1_17E48(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void *fn_1_17640(M716_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M716_TREE_END(map);
    return map;
}

void fn_1_17680(M716_SET *set, M716_TREENODE *node)
{
    if (node->left) {
        fn_1_17680(set, node->left);
    }
    if (node->right) {
        fn_1_17680(set, node->right);
    }
    fn_1_114BC(node);
}

/* set::insert(value) */
void fn_1_17AE0(M716_INSRESULT *result, M716_SET *set, void **value)
{
    M716_TREENODE *found = NULL;
    M716_TREENODE *parent = M716_SET_END(set);
    M716_TREENODE *node = set->root;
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
        result->node = fn_1_17F88(set, parent, left, leftmost, value);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

/* set copy constructor */
M716_SET *fn_1_17C1C(M716_SET *dst, M716_SET *src)
{
    dst->size = src->size;
    dst->root = src->root;
    dst->leftmost = src->leftmost;
    if (src->root) {
        dst->root = fn_1_180D4(dst, src->root);
        M716_SET_PARENT(dst->root, M716_SET_END(dst));
        dst->leftmost = M716_TreeMin(dst->root);
    }
    else {
        dst->leftmost = M716_SET_END(dst);
    }
    return dst;
}

void *fn_1_17D20(M716_SET *set, u8 *comp, u8 *alloc)
{
    set->size = 0;
    set->root = NULL;
    set->leftmost = M716_SET_END(set);
    return set;
}

/* set::find */
void fn_1_17D60(M716_TREENODE **result, M716_SET *set, void **value)
{
    M716_TREENODE *node = set->root;
    M716_TREENODE *lower = M716_SET_END(set);
    while (node) {
        if (!(node->key < (u32)*value)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M716_SET_END(set) || (u32)*value < lower->key) {
        *result = M716_SET_END(set);
    }
    else {
        *result = lower;
    }
}

M716_CHNODE *fn_1_17E48(M716_TREE *map, M716_CHNODE *parent, u8 left, u8 leftmost, void *pair)
{
    M716_CHNODE *node;
    if (map->size > (u32)-2) {
        fprintf(M716_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_113BC(sizeof(M716_CHNODE));
    if (node == NULL) {
        fprintf(M716_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    fn_1_19960(&map->root, (M716_CHPAIR *)&node->ch, pair);
    M716_TreeLink(&map->size, &map->root, &map->leftmost, (M716_TREENODE *)parent, left, leftmost, (M716_TREENODE *)node);
    return node;
}

M716_TREENODE *fn_1_17F88(M716_SET *set, M716_TREENODE *parent, u8 left, u8 leftmost, void **value)
{
    M716_TREENODE *node;
    if (set->size > (u32)-2) {
        fprintf(M716_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_113BC(0x10);
    if (node == NULL) {
        fprintf(M716_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = (u32)*value;
    }
    M716_TreeLink(&set->size, &set->root, &set->leftmost, parent, left, leftmost, node);
    return node;
}

/* Copies a listener subtree. */
M716_TREENODE *fn_1_180D4(M716_SET *set, M716_TREENODE *src)
{
    M716_TREENODE *node = fn_1_113BC(0x10);
    if (node == NULL) {
        fprintf(M716_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    node->right = NULL;
    node->left = NULL;
    node->key = src->key;
    node->parentColor = (node->parentColor & ~1) | (src->parentColor & 1);
    if (src->left) {
        node->left = fn_1_180D4(set, src->left);
        M716_SET_PARENT(node->left, node);
    }
    if (src->right) {
        node->right = fn_1_180D4(set, src->right);
        M716_SET_PARENT(node->right, node);
    }
    return node;
}

void fn_1_187C4(u32 *parentColor, u8 red)
{
    if (red) {
        *parentColor |= 1;
    }
    else {
        *parentColor &= ~1;
    }
}

void fn_1_187F0(M716_TREENODE *node, u8 red)
{
    if (red) {
        node->parentColor |= 1;
    }
    else {
        node->parentColor &= ~1;
    }
}

u8 fn_1_1881C(M716_TREENODE *node)
{
    return (node->parentColor & 1) != 0;
}

void fn_1_1884C(u32 *parentColor, M716_TREENODE *parent)
{
    *parentColor = (u32)parent | (*parentColor & 1);
}

/* set::erase(iterator) */
void fn_1_18860(M716_SET *set, M716_TREENODE **it)
{
    M716_TREENODE *node = *it;
    if (*it == set->leftmost) {
        *it = M716_TreeNext(*it);
        set->leftmost = *it;
    }
    fn_1_1899C(node, set->root);
    fn_1_114BC(node);
    set->size--;
}

/* Unlinks z from the tree whose root is given and restores the red-black rules. */
void fn_1_1899C(M716_TREENODE *z, M716_TREENODE *root)
{
    M716_TREENODE *y = z;
    M716_TREENODE *x;
    M716_TREENODE *xParent;
    M716_TREENODE *w;
    M716_TREENODE *zParent;
    u32 color;

    if (y->left == NULL) {
        x = y->right;
    }
    else if (y->right == NULL) {
        x = y->left;
    }
    else {
        y = M716_TreeMin(y->right);
        x = y->right;
    }
    zParent = M716_TREE_PARENT(z);
    if (y != z) {
        M716_SET_PARENT(z->left, y);
        y->left = z->left;
        if (y != z->right) {
            xParent = M716_TREE_PARENT(y);
            if (x) {
                M716_SET_PARENT(x, xParent);
            }
            xParent->left = x;
            y->right = z->right;
            M716_SET_PARENT(z->right, y);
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
            M716_SET_PARENT(x, xParent);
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
    if (M716_TREE_RED(z)) {
        return;
    }
    while (x != root && (x == NULL || !M716_TREE_RED(x))) {
        if (x == xParent->left) {
            w = xParent->right;
            if (M716_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_10FCC(xParent, &root);
                w = xParent->right;
            }
            if ((w->left == NULL || !M716_TREE_RED(w->left)) && (w->right == NULL || !M716_TREE_RED(w->right))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M716_TREE_PARENT(xParent);
            }
            else {
                if (w->right == NULL || !M716_TREE_RED(w->right)) {
                    if (w->left) {
                        w->left->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_10F04(w, &root);
                    w = xParent->right;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->right) {
                    w->right->parentColor &= ~1;
                }
                fn_1_10FCC(xParent, &root);
                break;
            }
        }
        else {
            w = xParent->left;
            if (M716_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_10F04(xParent, &root);
                w = xParent->left;
            }
            if ((w->right == NULL || !M716_TREE_RED(w->right)) && (w->left == NULL || !M716_TREE_RED(w->left))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M716_TREE_PARENT(xParent);
            }
            else {
                if (w->left == NULL || !M716_TREE_RED(w->left)) {
                    if (w->right) {
                        w->right->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_10FCC(w, &root);
                    w = xParent->left;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->left) {
                    w->left->parentColor &= ~1;
                }
                fn_1_10F04(xParent, &root);
                break;
            }
        }
    }
    if (x) {
        x->parentColor &= ~1;
    }
}

void *fn_1_1977C(void *pair, s32 ch, M716_SET *set)
{
    M716_CHPAIR *p = pair;
    p->ch = ch;
    fn_1_17C1C(&p->set, set);
    return p;
}

M716_SET *fn_1_197D4(M716_SET *set, s16 del)
{
    if (set) {
        if (set && set->root) {
            fn_1_17680(set, set->root);
        }
        if (del > 0) {
            fn_1_114BC(set);
        }
    }
    return set;
}

void *fn_1_19858(void *owner, s16 del)
{
    if (owner) {
        lbl_1_bss_14 = NULL;
        if (del > 0) {
            fn_1_114BC(owner);
        }
    }
    return owner;
}

/* Frames to seconds. */
float fn_1_198B4(float frames)
{
    return 0.016666666666666666 * frames;
}

void fn_1_198CC(void *alloc) { }
void fn_1_198D0(void *alloc) { }
void fn_1_198D4(void *alloc) { }
void fn_1_198D8(void *alloc) { }
void fn_1_198DC(void *alloc) { }

void fn_1_198E0(void *alloc, void *ptr)
{
    fn_1_114BC(ptr);
}

void fn_1_19908(void *alloc) { }

void fn_1_1990C(void *alloc, void *ptr)
{
    fn_1_114BC(ptr);
}

void fn_1_19934(void *alloc, void *pair)
{
    fn_1_159F8(pair, -1);
}

void fn_1_19960(void *alloc, M716_CHPAIR *dst, M716_CHPAIR *src)
{
    if (dst) {
        fn_1_199B4(dst, src);
    }
}

void *fn_1_199B4(M716_CHPAIR *dst, M716_CHPAIR *src)
{
    dst->ch = src->ch;
    fn_1_19A00(&dst->set, &src->set);
    return dst;
}

M716_SET *fn_1_19A00(M716_SET *dst, M716_SET *src)
{
    fn_1_17C1C(dst, src);
    return dst;
}

void fn_1_19A3C(void *alloc, u32 *ptr, u32 *value)
{
    if (ptr) {
        *ptr = *value;
    }
}

void *fn_1_19A70(void *alloc, u32 num)
{
    void *ptr = fn_1_113BC(num * 16);
    if (ptr == NULL) {
        fprintf(M716_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    return ptr;
}

void *fn_1_19AD4(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_19B60(vec);
        if (vec->data) {
            fn_1_114BC(vec->data);
        }
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

void fn_1_19B60(M716_VECTOR *vec)
{
    vec->size = 0;
}

/* vector::assign(first, last) into an empty vector */
void fn_1_19BBC(M716_VECTOR *vec, M716_EVENT *first, M716_EVENT *last, u8 *alloc)
{
    u32 num = last - first;
    if (num) {
        M716_EVENT *data;
        u32 i;
        if (num > 0x0FFFFFFF) {
            fprintf(M716_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_113BC(num * sizeof(M716_EVENT));
        if (data == NULL) {
            fprintf(M716_STDERR, "Memory allocation failure");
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

void fn_1_19D3C(M716_VECTOR *vec, M716_EVENT *pos, s32 num, M716_EVENT *value)
{
    M716_VectorInsert(vec, pos, num, value, sizeof(M716_EVENT), 0x0FFFFFFF);
}

/* priority_queue::pop */
void fn_1_1A440(M716_EVQUEUE *queue)
{
    u8 comp = queue->comp;
    M716_EVENT *data = queue->events.data;
    fn_1_1A764(data, data + queue->events.size, &comp);
    queue->events.size--;
}

/* priority_queue::push */
void fn_1_1A4C4(M716_EVQUEUE *queue, M716_EVENT *event)
{
    u8 comp;
    M716_EVENT *data;
    fn_1_19D3C(&queue->events, (M716_EVENT *)queue->events.data + queue->events.size, 1, event);
    comp = queue->comp;
    data = queue->events.data;
    fn_1_1A63C(data, data + queue->events.size, &comp);
}

M716_EVQUEUE *fn_1_1A558(M716_EVQUEUE *queue, u8 *comp, M716_VECTOR *src)
{
    u8 alloc;
    u8 heapComp;
    M716_EVENT *data;
    queue->events.cap = 0;
    queue->events.size = 0;
    queue->events.data = NULL;
    data = src->data;
    fn_1_19BBC(&queue->events, data, data + src->size, &alloc);
    queue->comp = *comp;
    heapComp = queue->comp;
    data = queue->events.data;
    fn_1_1A888(data, data + queue->events.size, &heapComp);
    return queue;
}

/* push_heap: the earliest time on top. */
void fn_1_1A63C(M716_EVENT *first, M716_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 hole;
    s32 parent;
    M716_EVENT value;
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
void fn_1_1A764(M716_EVENT *first, M716_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    M716_EVENT value;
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
        fn_1_1AA10(first, num, 0, &value, comp);
    }
}

/* make_heap */
void fn_1_1A888(M716_EVENT *first, M716_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 parent;
    if (num < 2) {
        return;
    }
    for (parent = (num - 2) / 2;; parent--) {
        s32 child = 2 * parent + 2;
        M716_EVENT value;
        if (child == num || first[child].time > first[child - 1].time) {
            child--;
        }
        if (first[parent].time > first[child].time) {
            value = first[parent];
            first[parent] = first[child];
            fn_1_1AA10(first, num, child, &value, comp);
        }
        if (parent == 0) {
            break;
        }
    }
}

/* Sifts value down from hole. */
void fn_1_1AA10(M716_EVENT *first, s32 len, s32 hole, M716_EVENT *value, u8 *comp)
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

M716_GOBJMAN *lbl_1_bss_30;

void *lbl_1_data_16A8[4] = { NULL, NULL, fn_1_1B8EC, NULL };

void *fn_1_1AAFC(void *a, void *b)
{
    return b;
}

void fn_1_1AB04(char *msg)
{
    fprintf(M716_STDERR, msg);
    fn_800F6464();
}

/* ---- Event dispatcher: a receiver that passes each event on to the handlers registered for
 * its first parameter (a std::multimap<s32, handler *>). Not in m702. ---- */

void *lbl_1_data_1660[4] = { NULL, NULL, fn_1_1ABD4, fn_1_1AD7C };

M716_EVDISPATCH *fn_1_1AB40(M716_EVDISPATCH *disp, s32 ch)
{
    M716_TREE *tree;
    u8 comp;
    u8 alloc;

    fn_1_162DC(&disp->base);
    disp->base.vtbl = lbl_1_data_1660;
    tree = fn_1_113BC(sizeof(M716_TREE));
    if (tree != NULL) {
        tree = fn_1_1B660(tree, &comp, &alloc);
    }
    disp->handlers = tree;
    fn_1_163E4(&disp->base, ch);
    return disp;
}

static inline void M716_HandlersKill(M716_TREE *tree)
{
    if (tree != NULL) {
        if (tree != NULL && tree != NULL && tree->root != NULL) {
            fn_1_1B120(tree, tree->root);
        }
        fn_1_114BC(tree);
    }
}

M716_EVDISPATCH *fn_1_1ABD4(M716_EVDISPATCH *disp, s16 del)
{
    M716_TREE *tree;
    M716_TREENODE *it;
    M716_TREENODE *end;
    M716_EVHANDLER *handler;

    if (disp != NULL) {
        disp->base.vtbl = lbl_1_data_1660;
        tree = disp->handlers;
        it = tree->leftmost;
        end = M716_TREE_END(tree);
        while (it != end) {
            handler = it->value;
            if (handler != NULL) {
                handler = ((M716_EVHANDLER *(*)(M716_EVHANDLER *, s16))handler->vtbl[2])(handler, 1);
            }
            fn_1_16C54(&it);
        }
        if (&disp->handlers != NULL) {
            M716_HandlersKill(disp->handlers);
        }
        fn_1_162F8(&disp->base, 0);
        if (del > 0) {
            fn_1_114BC(disp);
        }
    }
    return disp;
}

/* Registers handler for events whose first parameter is key. */
void fn_1_1AD14(M716_EVDISPATCH *disp, M716_EVHANDLER *handler, s32 key)
{
    M716_TREEPAIR pair;
    M716_TREENODE *result;

    pair.key = key;
    pair.value = handler;
    fn_1_1B58C(&result, disp->handlers, &pair);
}

void fn_1_1AD7C(M716_EVDISPATCH *disp, M716_EVMSG *msg)
{
    M716_TREE *tree = disp->handlers;
    M716_TREENODE *it;
    M716_TREENODE *last;
    M716_EVHANDLER *handler;

    fn_1_1AFF0(&it, tree, &msg->p1);
    fn_1_1B088(&last, tree, &msg->p1);
    while (it != last) {
        handler = it->value;
        ((void (*)(M716_EVHANDLER *, M716_EVMSG *))handler->vtbl[3])(handler, msg);
        fn_1_16C54(&it);
    }
}

M716_TREE **fn_1_1AE24(M716_TREE **owner, s16 del)
{
    if (owner != NULL) {
        M716_HandlersKill(*owner);
        if (del > 0) {
            fn_1_114BC(owner);
        }
    }
    return owner;
}

M716_TREE *fn_1_1AEC4(M716_TREE *tree, s16 del)
{
    if (tree != NULL) {
        if (tree != NULL && tree->root != NULL) {
            fn_1_1B120(tree, tree->root);
        }
        if (del > 0) {
            fn_1_114BC(tree);
        }
    }
    return tree;
}

void fn_1_1AF48(void *alloc, M716_TREENODE *node)
{
    fn_1_114BC(node);
}

void fn_1_1AF70(void *alloc, M716_TREEPAIR *pair) { }

M716_TREE *fn_1_1AF74(M716_TREE *tree, s16 del)
{
    if (tree != NULL) {
        if (tree->root != NULL) {
            fn_1_1B120(tree, tree->root);
        }
        if (del > 0) {
            fn_1_114BC(tree);
        }
    }
    return tree;
}

/* lower_bound */
M716_TREENODE **fn_1_1AFF0(M716_TREENODE **result, M716_TREE *tree, s32 *key)
{
    M716_TREENODE *node = tree->root;
    M716_TREENODE *lower = M716_TREE_END(tree);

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
M716_TREENODE **fn_1_1B088(M716_TREENODE **result, M716_TREE *tree, s32 *key)
{
    M716_TREENODE *node = tree->root;
    M716_TREENODE *upper = M716_TREE_END(tree);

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
void fn_1_1B120(M716_TREE *tree, M716_TREENODE *node)
{
    if (node->left != NULL) {
        fn_1_1B120(tree, node->left);
    }
    if (node->right != NULL) {
        fn_1_1B120(tree, node->right);
    }
    fn_1_1AF70(fn_1_1B588(tree), (M716_TREEPAIR *)&node->key);
    fn_1_1AF48(fn_1_1B580(tree), node);
}

void *fn_1_1B580(M716_TREE *tree)
{
    return &tree->root;
}

void *fn_1_1B588(M716_TREE *tree)
{
    return tree;
}

/* insert (equal keys allowed) */
M716_TREENODE **fn_1_1B58C(M716_TREENODE **result, M716_TREE *tree, M716_TREEPAIR *pair)
{
    M716_TREENODE *parent = M716_TREE_END(tree);
    M716_TREENODE *node = tree->root;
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
    *result = fn_1_1B6A0(tree, parent, left, leftmost, pair);
    return result;
}

M716_TREE *fn_1_1B660(M716_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M716_TREE_END(tree);
    return tree;
}

M716_TREENODE *fn_1_1B6A0(M716_TREE *tree, M716_TREENODE *parent, u8 left, u8 leftmost, M716_TREEPAIR *pair)
{
    M716_TREENODE *node;

    if (tree->size > (u32)-2) {
        fprintf(M716_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_113BC(sizeof(M716_TREENODE));
    if (node == NULL) {
        fprintf(M716_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M716_TreeLink(&tree->size, &tree->root, &tree->leftmost, parent, left, leftmost, node);
    return node;
}

void fn_1_1B808(void *alloc) { }

void fn_1_1B80C(void *alloc) { }

/* CEventListener: a list node in the game object manager under its event id. */
M716_LISTENER *fn_1_1B810(M716_LISTENER *obj, s32 eventId)
{
    fn_1_1DDA4(&obj->node);
    obj->vtbl = lbl_1_data_16A8;
    obj->eventId = eventId;
    fn_1_1BC94(lbl_1_bss_30, obj);
    return obj;
}

M716_LISTENER *fn_1_1B894(M716_LISTENER *obj, s16 del)
{
    if (obj) {
        fn_1_1DDB0(&obj->node, 0);
        if (del > 0) {
            fn_1_114BC(obj);
        }
    }
    return obj;
}

M716_LISTENER *fn_1_1B8EC(M716_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_16A8;
        if (obj) {
            fn_1_1DDB0(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_114BC(obj);
        }
    }
    return obj;
}

M716_GOBJMAN *fn_1_1B958(M716_GOBJMAN *man)
{
    u8 comp[6];
    lbl_1_bss_30 = man;
    fn_1_1D14C(&man->lists, &comp[4], &comp[5]);
    fn_1_1D74C(&man->pre, &comp[2], &comp[3]);
    fn_1_1D74C(&man->post, &comp[0], &comp[1]);
    return man;
}

M716_TREE *fn_1_1B9E4(M716_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1D18C(map, map->root);
        }
        if (del > 0) {
            fn_1_114BC(map);
        }
    }
    return map;
}

/* Deletes every object still registered, then the lists and the hooks. */
M716_GOBJMAN *fn_1_1BA68(M716_GOBJMAN *man, s16 del)
{
    if (man) {
        M716_TREENODE *it = man->lists.leftmost;
        M716_TREENODE *end = M716_TREE_END(&man->lists);
        while (it != end) {
            M716_LINKNODE *head = it->value;
            M716_LINKNODE *head2;
            while (!(head->next == head && head->next == head->prev)) {
                M716_LISTENER *obj = (M716_LISTENER *)head->prev;
                if (obj) {
                    ((void *(*)(M716_LISTENER *, s16))obj->vtbl[2])(obj, 1);
                }
            }
            head2 = it->value;
            if (head2) {
                fn_1_1DDB0(head2, 0);
                fn_1_114BC(head2);
            }
            fn_1_16C54(&it);
        }
        if (&man->post && &man->post && man->post.root) {
            fn_1_1D18C(&man->post, man->post.root);
        }
        if (&man->pre && &man->pre && man->pre.root) {
            fn_1_1D18C(&man->pre, man->pre.root);
        }
        if (man && man && man->lists.root) {
            fn_1_1CB8C(&man->lists, man->lists.root);
        }
        if (man) {
            lbl_1_bss_30 = NULL;
        }
        if (del > 0) {
            fn_1_114BC(man);
        }
    }
    return man;
}

/* Adds obj to the list of its event id, making the list the first time. */
void fn_1_1BC94(M716_GOBJMAN *man, M716_LISTENER *obj)
{
    M716_TREENODE *it;
    s32 id = obj->eventId;
    fn_1_1C708(&it, &man->lists, &id);
    if (it == M716_TREE_END(&man->lists)) {
        M716_LINKNODE *head = fn_1_113BC(sizeof(M716_LINKNODE));
        M716_TREEPAIR pair;
        M716_INSRESULT result;
        if (head) {
            fn_1_1DDA4(head);
        }
        pair.key = obj->eventId;
        pair.value = head;
        fn_1_1CFF8(&result, &man->lists, &pair);
        it = result.node;
    }
    fn_1_1DE68(&obj->node, it->value);
}

void fn_1_1BD7C(M716_LINKNODE *node)
{
    M716_LISTENER *obj = (M716_LISTENER *)node;
    ((void (*)(M716_LISTENER *))obj->vtbl[3])(obj);
}

/* Runs one event id: its pre hook, every object's update, its post hook. */
void fn_1_1BDB0(M716_GOBJMAN *man, M716_TREEPAIR *pair)
{
    s32 id = pair->key;
    M716_TREENODE *it;
    if (fn_1_1C368(id)) {
        fn_1_1CA80(&it, &man->pre, &id);
        if (it != M716_TREE_END(&man->pre)) {
            ((void (*)(void))fn_1_1C814(&man->pre, &id)->value)();
        }
        fn_1_1DBF4(pair->value, fn_1_1BD7C);
        fn_1_1CA80(&it, &man->post, &id);
        if (it != M716_TREE_END(&man->post)) {
            ((void (*)(void))fn_1_1C814(&man->post, &id)->value)();
        }
    }
}

/* Runs every event id in order. */
void fn_1_1BF1C(void)
{
    M716_GOBJMAN *man = lbl_1_bss_30;
    M716_TREENODE *it = man->lists.leftmost;
    M716_TREENODE *end = M716_TREE_END(&man->lists);
    while (it != end) {
        fn_1_1BDB0(man, (M716_TREEPAIR *)&it->key);
        fn_1_16C54(&it);
    }
}

static inline void M716_HookSet(M716_TREE *map, s32 id, void (*func)(void))
{
    if (func == NULL) {
        fn_1_1C93C(map, &id);
    }
    else {
        M716_TREENODE *it;
        fn_1_1CA80(&it, map, &id);
        if (it == M716_TREE_END(map)) {
            M716_TREEPAIR pair;
            M716_INSRESULT result;
            pair.key = id;
            pair.value = func;
            fn_1_1D5F8(&result, map, &pair);
        }
        else {
            fn_1_1C814(map, &id)->value = func;
        }
    }
}

void fn_1_1C0CC(s32 id, void (*func)(void))
{
    M716_HookSet(&lbl_1_bss_30->pre, id, func);
}

void fn_1_1C1D4(s32 id, void (*func)(void))
{
    M716_HookSet(&lbl_1_bss_30->post, id, func);
}

static inline M716_LINKNODE *M716_ListGet(s32 id)
{
    M716_GOBJMAN *man = lbl_1_bss_30;
    M716_TREENODE *it;
    fn_1_1C708(&it, &man->lists, &id);
    if (it == M716_TREE_END(&man->lists)) {
        return NULL;
    }
    return it->value;
}

M716_LINKNODE *fn_1_1C2DC(s32 id)
{
    return M716_ListGet(id);
}

/* Number of objects with the event id. */
s32 fn_1_1C368(s32 id)
{
    M716_LINKNODE *head = M716_ListGet(id);
    M716_LINKNODE *node;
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
void fn_1_1C45C(s32 id, M716_VECTOR *out)
{
    M716_LINKNODE *head;
    M716_LINKNODE *node;
    out->size = 0;
    head = M716_ListGet(id);
    if (head) {
        for (node = head->next; node != head; node = node->next) {
            fn_1_1518(out, (u32 *)out->data + out->size, 1, (u32 *)&node);
        }
    }
}

M716_TREE *fn_1_1C58C(M716_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1D18C(map, map->root);
        }
        if (del > 0) {
            fn_1_114BC(map);
        }
    }
    return map;
}

M716_TREE *fn_1_1C608(M716_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1CB8C(map, map->root);
        }
        if (del > 0) {
            fn_1_114BC(map);
        }
    }
    return map;
}

M716_TREE *fn_1_1C68C(M716_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1CB8C(map, map->root);
        }
        if (del > 0) {
            fn_1_114BC(map);
        }
    }
    return map;
}

/* map<s32, ...>::find */
static inline void M716_MapFindS32(M716_TREENODE **result, M716_TREE *map, s32 *key)
{
    M716_TREENODE *node = map->root;
    M716_TREENODE *lower = M716_TREE_END(map);
    while (node) {
        if (!((s32)node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M716_TREE_END(map) || *key < (s32)lower->key) {
        *result = M716_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* map<s32, ...>::insert: the parent for a new key, or the node holding it. */
static inline M716_TREENODE *M716_MapInsertPosS32(M716_TREE *map, s32 key, M716_TREENODE **parentp, u8 *leftp, u8 *leftmostp)
{
    M716_TREENODE *found = NULL;
    M716_TREENODE *parent = M716_TREE_END(map);
    M716_TREENODE *node = map->root;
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

void fn_1_1C708(M716_TREENODE **result, M716_TREE *map, s32 *key)
{
    M716_MapFindS32(result, map, key);
}

/* operator[] */
M716_TREEPAIR *fn_1_1C814(M716_TREE *map, s32 *key)
{
    M716_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M716_TREENODE *found = M716_MapInsertPosS32(map, *key, &parent, &left, &leftmost);
    if (found == NULL) {
        M716_TREEPAIR pair;
        pair.key = *key;
        pair.value = NULL;
        return (M716_TREEPAIR *)&fn_1_1D8F4(map, parent, left, leftmost, &pair)->key;
    }
    return (M716_TREEPAIR *)&found->key;
}

/* erase(key) */
u8 fn_1_1C93C(M716_TREE *map, s32 *key)
{
    M716_TREENODE *it;
    M716_MapFindS32(&it, map, key);
    if (it == M716_TREE_END(map)) {
        return 0;
    }
    fn_1_1DA5C(map, &it);
    return 1;
}

void fn_1_1CA80(M716_TREENODE **result, M716_TREE *map, s32 *key)
{
    M716_MapFindS32(result, map, key);
}

void fn_1_1CB8C(M716_TREE *map, M716_TREENODE *node)
{
    if (node->left) {
        fn_1_1CB8C(map, node->left);
    }
    if (node->right) {
        fn_1_1CB8C(map, node->right);
    }
    fn_1_114BC(node);
}

void *fn_1_1CFEC(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1CFF4(void *tree)
{
    return tree;
}

void fn_1_1CFF8(M716_INSRESULT *result, M716_TREE *map, M716_TREEPAIR *pair)
{
    M716_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M716_TREENODE *found = M716_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1D78C(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1D14C(M716_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M716_TREE_END(map);
}

void fn_1_1D18C(M716_TREE *map, M716_TREENODE *node)
{
    if (node->left) {
        fn_1_1D18C(map, node->left);
    }
    if (node->right) {
        fn_1_1D18C(map, node->right);
    }
    fn_1_114BC(node);
}

void *fn_1_1D5EC(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1D5F4(void *tree)
{
    return tree;
}

void fn_1_1D5F8(M716_INSRESULT *result, M716_TREE *map, M716_TREEPAIR *pair)
{
    M716_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M716_TREENODE *found = M716_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1D8F4(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1D74C(M716_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M716_TREE_END(map);
}

static inline M716_TREENODE *M716_MapNodeNew(M716_TREE *map, M716_TREENODE *parent, u8 left, u8 leftmost, M716_TREEPAIR *pair)
{
    M716_TREENODE *node;
    if (map->size > (u32)-2) {
        fprintf(M716_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_113BC(sizeof(M716_TREENODE));
    if (node == NULL) {
        fprintf(M716_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M716_TreeLink(&map->size, &map->root, &map->leftmost, parent, left, leftmost, node);
    return node;
}

M716_TREENODE *fn_1_1D78C(M716_TREE *map, M716_TREENODE *parent, u8 left, u8 leftmost, M716_TREEPAIR *pair)
{
    return M716_MapNodeNew(map, parent, left, leftmost, pair);
}

M716_TREENODE *fn_1_1D8F4(M716_TREE *map, M716_TREENODE *parent, u8 left, u8 leftmost, M716_TREEPAIR *pair)
{
    return M716_MapNodeNew(map, parent, left, leftmost, pair);
}

/* erase(iterator) */
void fn_1_1DA5C(M716_TREE *map, M716_TREENODE **it)
{
    M716_TREENODE *node = *it;
    if (*it == map->leftmost) {
        *it = M716_TreeNext(*it);
        map->leftmost = *it;
    }
    fn_1_1899C(node, map->root);
    fn_1_114BC(node);
    map->size--;
}

void *fn_1_1DB98(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_30 = NULL;
        if (del > 0) {
            fn_1_114BC(obj);
        }
    }
    return obj;
}

/* Calls func on every node; each node is moved back to the list first, so func may unlink it. */
void fn_1_1DBF4(M716_LINKNODE *list, void (*func)(M716_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M716_LINKNODE tmp;
        fn_1_1DDA4(&tmp);
        fn_1_1DE98(list, &tmp);
        while (!(tmp.next == &tmp && tmp.next == tmp.prev)) {
            M716_LINKNODE *node = tmp.next;
            fn_1_1DE14(node);
            fn_1_1DE68(node, list);
            func(node);
        }
        fn_1_1DDB0(&tmp, 0);
    }
}

M716_LINKNODE *fn_1_1DCE4(M716_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1DDB0(node, 0);
        if (del > 0) {
            fn_1_114BC(node);
        }
    }
    return node;
}

void fn_1_1DD3C(void *alloc) { }
void fn_1_1DD40(void *alloc) { }
void fn_1_1DD44(void *alloc) { }
void fn_1_1DD48(void *alloc) { }

void fn_1_1DD4C(void *alloc, void *ptr)
{
    fn_1_114BC(ptr);
}

void fn_1_1DD74(void *alloc) { }

void fn_1_1DD78(void *alloc, void *ptr)
{
    fn_1_114BC(ptr);
}

void fn_1_1DDA0(void *alloc) { }

void fn_1_1DDA4(M716_LINKNODE *node)
{
    node->next = node;
    node->prev = node;
}

M716_LINKNODE *fn_1_1DDB0(M716_LINKNODE *node, s16 del)
{
    if (node) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        if (del > 0) {
            fn_1_114BC(node);
        }
    }
    return node;
}

void fn_1_1DE14(M716_LINKNODE *node)
{
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = node;
    node->prev = node;
}

/* Links node right after head. */
void fn_1_1DE38(M716_LINKNODE *node, M716_LINKNODE *head)
{
    node->prev = head;
    node->next = head->next;
    head->next->prev = node;
    head->next = node;
}

/* Links node right before head (the end of the list). */
void fn_1_1DE68(M716_LINKNODE *node, M716_LINKNODE *head)
{
    node->next = head;
    node->prev = head->prev;
    head->prev->next = node;
    head->prev = node;
}

/* Moves every node of src to the end of dst. */
void fn_1_1DE98(M716_LINKNODE *src, M716_LINKNODE *dst)
{
    if (!(src->next == src && src->next == src->prev)) {
        M716_LINKNODE *first = src->next;
        M716_LINKNODE *last = src->prev;
        src->next = src;
        src->prev = src;
        first->prev = dst->prev;
        last->next = dst;
        dst->prev->next = first;
        dst->prev = last;
    }
}

/* list::sort(comp) */
void fn_1_1DF20(M716_LINKNODE *list, u8 (*comp)(M716_LINKNODE *, M716_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M716_LINKNODE *node;
        M716_LINKNODE *prev;
        list->prev->next = NULL;
        node = fn_1_1DFD8(comp, list->next);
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
M716_LINKNODE *fn_1_1DFD8(u8 (*comp)(M716_LINKNODE *, M716_LINKNODE *), M716_LINKNODE *list)
{
    M716_LINKNODE *second;
    if (list == NULL) {
        return NULL;
    }
    if (list->next == NULL) {
        return list;
    }
    second = fn_1_1E680(&list);
    list = fn_1_1DFD8(comp, list);
    second = fn_1_1DFD8(comp, second);
    return fn_1_1E6D4(comp, list, second);
}

/* Splits the chain in half and returns the second half. */
M716_LINKNODE *fn_1_1E680(M716_LINKNODE **list)
{
    M716_LINKNODE *fast = *list;
    M716_LINKNODE *second;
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

M716_LINKNODE *fn_1_1E6D4(u8 (*comp)(M716_LINKNODE *, M716_LINKNODE *), M716_LINKNODE *a, M716_LINKNODE *b)
{
    M716_LINKNODE head;
    M716_LINKNODE *tail = &head;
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

M716_MGCORE *lbl_1_bss_38;
u8 lbl_1_bss_84;
u8 lbl_1_bss_85;
s32 lbl_1_bss_7C;

void *lbl_1_data_1720[6] = { NULL, NULL, fn_1_1E804, NULL, fn_1_1F2B8, NULL };

#define M716_GW_MGNO (*(u16 *)((u8 *)&GwSystem + 0x40))

M716_MGCORE *fn_1_1E780(M716_MGCORE *core)
{
    s32 i;
    lbl_1_bss_38 = core;
    core->vtbl = lbl_1_data_1720;
    core->timer = 0;
    core->retVal = 1;
    fn_1_24B98();
    for (i = 0; i < 8; i++) {
        core->players[i] = -1;
    }
    return core;
}

/* On a minigame that is not a 1-player one, the players listed as winners get unk32 = 10. */
M716_MGCORE *fn_1_1E804(M716_MGCORE *core, s16 del)
{
    if (core) {
        core->vtbl = lbl_1_data_1720;
        if (MgDataTbl[M716_GW_MGNO].type != 3) {
            M716_MGCORE *cur = lbl_1_bss_38;
            s32 i;
            for (i = 0; i < 8; i++) {
                s32 player = cur->players[i];
                if (player >= 0 && !_CheckFlag(0x10010)) {
                    GwPlayer[player].unk32 = 10;
                }
            }
        }
        if (core) {
            lbl_1_bss_38 = NULL;
        }
        if (del > 0) {
            fn_1_114BC(core);
        }
    }
    return core;
}

void fn_1_1E90C(M716_MGCORE *core, s32 objMax, s32 prio)
{
    OMOBJMAN *objman = omInitObjMan(objMax, prio);
    omGameSysInit(objman);
    ((void (*)(M716_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_1EA0C);
}

void fn_1_1E990(M716_MGCORE *core)
{
    OMOBJMAN *objman = MgActorObjectSetup();
    ((void (*)(M716_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_1EA0C);
}

/* Leave the music playing on exit. */
void fn_1_1E9F8(void)
{
    lbl_1_bss_85 = 1;
}

void fn_1_1EA0C(OMOBJ *obj)
{
    if (omSysExitReq && !WipeCheckEnd()) {
        fn_1_1F0C8();
        if (!lbl_1_bss_85) {
            HuAudFadeOut(1000);
        }
        obj->objFunc = fn_1_1EB1C;
    }
    else {
        fn_1_1EAB0(lbl_1_bss_38);
    }
}

static inline u8 M716_CoreUpdate(M716_MGCORE *core)
{
    u8 done;
    ((void (*)(M716_MGCORE *))core->vtbl[4])(core);
    done = FALSE;
    if (core->timer > 0 && --core->timer == 0) {
        done = TRUE;
    }
    return done;
}

u8 fn_1_1EAB0(M716_MGCORE *core)
{
    return M716_CoreUpdate(core);
}

void fn_1_1EB1C(OMOBJ *obj)
{
    M716_MGCORE *core = lbl_1_bss_38;
    if (WipeCheckEnd()) {
        M716_CoreUpdate(core);
    }
    else {
        s32 ret;
        ((void (*)(M716_MGCORE *))core->vtbl[5])(core);
        if (core) {
            ((void *(*)(M716_MGCORE *, s16))core->vtbl[2])(core, 1);
        }
        CharModelKill(-1);
        if (!lbl_1_bss_84) {
            ret = 1;
        }
        else {
            ret = core->retVal;
        }
        omOvlReturnEx(ret, 1);
    }
}

/* Adds a winner. */
void fn_1_1EC18(s32 player)
{
    s32 *players = lbl_1_bss_38->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (players[i] < 0) {
            players[i] = player;
            break;
        }
    }
}

BOOL fn_1_1EC8C(s32 player)
{
    s32 *players = lbl_1_bss_38->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (player == players[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_1ED00(void)
{
    M716_MGCORE *core = lbl_1_bss_38;
    core->gmesId = GMesCreate(2, 0);
}

void fn_1_1ED60(void)
{
    M716_MGCORE *core = lbl_1_bss_38;
    core->gmesId = GMesCreate(2, 1);
}

BOOL fn_1_1EDC0(void)
{
    M716_MGCORE *core = lbl_1_bss_38;
    BOOL done = FALSE;
    if (!GMesStatGet(-1) && core->timer == 0) {
        done = TRUE;
    }
    return done;
}

/* Shows the winners, sorted by team then by player. */
void fn_1_1EE3C(void)
{
    M716_MGCORE *core = lbl_1_bss_38;
    s32 *players;
    s32 num;
    s32 i;
    s32 j;
    s32 charNo[8];
    core->timer = lbl_1_bss_7C;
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

void fn_1_1F01C(s32 mes)
{
    if (!_CheckFlag(0x10010)) {
        M716_MGCORE *core = lbl_1_bss_38;
        core->gmesId = GMesCreate(14, mes);
        HuAudJinglePlay(0x67);
    }
}

void fn_1_1F09C(void)
{
    WipeCreate(1, 5, 60);
}

void fn_1_1F0C8(void)
{
    WipeCreate(2, 0, 60);
}

void fn_1_1F0F4(void)
{
    lbl_1_bss_84 = 1;
    omSysExitReq = 1;
}

void fn_1_1F118(void) { }

/* Fades out to black and waits on the thread. */
void fn_1_1F11C(M716_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0, 60);
    while (WipeCheckEnd()) {
        fn_1_24D6C(thread, 0);
    }
}

void fn_1_1F17C(M716_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(1, 5, 60);
    while (WipeCheckEnd()) {
        fn_1_24D6C(thread, 0);
    }
}

void *fn_1_1F1DC(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_38 = NULL;
        if (del > 0) {
            fn_1_114BC(obj);
        }
    }
    return obj;
}

s32 lbl_1_bss_78;
s32 lbl_1_bss_80;

void fn_1_1F238(void)
{
    lbl_1_bss_78 = fn_1_2434(2);
    lbl_1_bss_7C = fn_1_2420(3.5);
    lbl_1_bss_80 = fn_1_2420(3.5);
}

void fn_1_1F2B8(M716_MGCORE *core) { }

u8 lbl_1_bss_88;
u8 lbl_1_bss_89;

/* Applies the global model attributes (no shadow, no fog) to a new model. */
static inline void M716_ModelAttrInit(M716_MODEL *model)
{
    if (lbl_1_bss_88) {
        fn_1_1F880(model, 0x4000);
    }
    if (lbl_1_bss_89) {
        fn_1_1F880(model, 0x40000040);
        fn_1_1F880(model, 0x40000001);
    }
}

void fn_1_1F2BC(M716_MODEL *model)
{
    M716_ModelAttrInit(model);
}

M716_MODEL *fn_1_1F338(M716_MODEL *model, void *data)
{
    model->id = Hu3DModelCreate(data);
    M716_ModelAttrInit(model);
    return model;
}

M716_MODEL *fn_1_1F3D4(M716_MODEL *model, u32 dataNum)
{
    model->id = -1;
    fn_1_1F418(model, dataNum);
    return model;
}

void fn_1_1F418(M716_MODEL *model, u32 dataNum)
{
    fn_1_1F838(model, Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, 2)));
    M716_ModelAttrInit(model);
}

M716_MODEL *fn_1_1F4B8(M716_MODEL *model, HU3D_MODEL_HOOK func)
{
    model->id = Hu3DHookFuncCreate(func);
    M716_ModelAttrInit(model);
    return model;
}

/* Character model flag by model type. */
s32 fn_1_1F554(s32 type)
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

M716_MODEL *fn_1_1F5C0(M716_MODEL *model, s32 charNo, s32 type)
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
    M716_ModelAttrInit(model);
    return model;
}

M716_MODEL *fn_1_1F6D4(M716_MODEL *model, M716_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M716_ModelAttrInit(model);
    return model;
}

M716_MODEL *fn_1_1F784(M716_MODEL *model, M716_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M716_ModelAttrInit(model);
    return model;
}

void fn_1_1F838(M716_MODEL *model, s16 id)
{
    if (model->id >= 0) {
        Hu3DModelKill(model->id);
    }
    model->id = id;
}

void fn_1_1F880(M716_MODEL *model, u32 attr)
{
    Hu3DModelAttrSet(model->id, attr);
}

void fn_1_1F8B8(M716_MODEL *model, u32 attr)
{
    Hu3DModelAttrReset(model->id, attr);
}

u32 fn_1_1F8F0(M716_MODEL *model)
{
    return Hu3DModelAttrGet(model->id);
}

void fn_1_1F924(M716_MODEL *model, M716_XFORMOBJ *obj)
{
    s16 id = model->id;
    Hu3DModelPosSet(id, obj->pos.x, obj->pos.y, obj->pos.z);
    Hu3DModelRotSet(id, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(id, obj->scale.x, obj->scale.y, obj->scale.z);
}

void fn_1_1F9A0(M716_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosSet(model->id, pos->x, pos->y, pos->z);
}

void fn_1_1F9E8(M716_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosGet(model->id, pos);
}

void fn_1_1FA30(M716_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotSet(model->id, rot->x, rot->y, rot->z);
}

void fn_1_1FA78(M716_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotGet(model->id, rot);
}

void fn_1_1FAC0(M716_MODEL *model, float rotY)
{
    Hu3DModelRotSet(model->id, 0.0f, rotY, 0.0f);
}

float fn_1_1FB10(M716_MODEL *model)
{
    HuVecF rot;
    Hu3DModelRotGet(model->id, &rot);
    return rot.y;
}

void fn_1_1FB4C(M716_MODEL *model, HuVecF *scale)
{
    Hu3DModelScaleSet(model->id, scale->x, scale->y, scale->z);
}

void fn_1_1FB94(M716_MODEL *model, float scale)
{
    Hu3DModelScaleSet(model->id, scale, scale, scale);
}

void fn_1_1FBDC(M716_MODEL *model, float tpLvl)
{
    Hu3DModelTPLvlSet(model->id, tpLvl);
}

void fn_1_1FC14(M716_MODEL *model, s16 layer)
{
    Hu3DModelLayerSet(model->id, layer);
}

void fn_1_1FC4C(M716_MODEL *model, u16 camBit)
{
    Hu3DModelCameraSet(model->id, camBit);
}

u8 fn_1_1FC84(M716_MODEL *model, u16 camBit)
{
    return Hu3DModelCameraInfoSet(model->id, camBit) != 0;
}

s16 fn_1_1FCD0(M716_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color)
{
    s16 lightId = Hu3DModelLightIdGet(model->id, objName);
    return Hu3DGLightParamGet(lightId, pos, dir, color);
}

void fn_1_1FD38(M716_MODEL *model, u8 dynamic)
{
    Hu3DModelLightInfoSet(model->id, !dynamic);
}

void fn_1_1FD7C(M716_MODEL *model, HuVecF *amb)
{
    HU3D_MODEL *data = &Hu3DData[model->id];
    data->ambR = amb->x;
    data->ambG = amb->y;
    data->ambB = amb->z;
}

void fn_1_1FDC0(M716_MODEL *model, void *hookData)
{
    Hu3DData[model->id].hookData = hookData;
}

MtxPtr fn_1_1FDE0(M716_MODEL *model)
{
    return Hu3DData[model->id].mtx;
}

void fn_1_1FE00(M716_MODEL *model, Mtx mtx)
{
    MtxPtr src = Hu3DData[model->id].mtx;
    PSMTXCopy(mtx, src);
}

void fn_1_1FE68(M716_MODEL *model, char *objName, Mtx mtx)
{
    Hu3DModelObjMtxGet(model->id, objName, mtx);
}

HSF_OBJECT *fn_1_1FEAC(M716_MODEL *model, char *objName)
{
    return Hu3DModelObjPtrGet(model->id, objName);
}

static inline void M716_ModelObjNames(M716_MODEL *model, M716_VECTOR *out)
{
    out->size = 0;
    if (model->id >= 0) {
        HSF_DATA *hsf = Hu3DData[model->id].hsf;
        HSF_OBJECT *obj = hsf->object;
        s32 i;
        for (i = 0; i < hsf->objectNum; i++, obj++) {
            fn_1_1518(out, (u32 *)out->data + out->size, 1, (u32 *)obj);
        }
    }
}

/* Lists the names of the model's objects. */
void fn_1_1FEF8(M716_MODEL *model, M716_VECTOR *out)
{
    M716_ModelObjNames(model, out);
}

/* Lists the names of the model's objects but one. */
void fn_1_1FFA4(M716_MODEL *model, M716_VECTOR *out, char *exclude)
{
    M716_VECTOR names;
    names.cap = 0;
    names.size = 0;
    names.data = NULL;
    fn_1_13380(&names, 1, &exclude);
    fn_1_2015C(model, out, &names);
    if (names.data) {
        fn_1_114BC(names.data);
    }
}

M716_VECTOR *fn_1_2003C(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_114BC(vec->data);
        }
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

M716_VECTOR *fn_1_200D0(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_114BC(vec->data);
        }
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

/* Lists the names of the model's objects that are not in exclude. */
void fn_1_2015C(M716_MODEL *model, M716_VECTOR *out, M716_VECTOR *exclude)
{
    u32 i;
    M716_ModelObjNames(model, out);
    if (out->size && exclude->size) {
        for (i = 0; i < exclude->size; i++) {
            char **it;
            for (it = out->data; it != (char **)out->data + out->size; it++) {
                if (strcmp(((char **)exclude->data)[i], *it) == 0) {
                    it = fn_1_20EE4(out, it) - 1;
                }
            }
        }
    }
}

void fn_1_202D8(M716_MODEL *model)
{
    Hu3DModelShadowSet(model->id);
}

#define M716_OBJ_SCALE(obj) ((HuVecF *)((u8 *)(obj) + 0x34))

void fn_1_20308(M716_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData |= 0x400;
}

void fn_1_2036C(M716_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x400;
}

void fn_1_203D0(M716_MODEL *model)
{
    Hu3DModelShadowReset(model->id);
}

void fn_1_20400(M716_MODEL *model)
{
    Hu3DModelShadowMapSet(model->id);
}

void fn_1_20430(M716_MODEL *model, char *objName)
{
    Hu3DModelShadowMapObjSet(model->id, objName);
}

void fn_1_20468(M716_MODEL *model)
{
    Hu3DModelShadowMapReset(model->id);
}

void fn_1_20498(M716_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x8;
}

void fn_1_204FC(M716_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags |= 0x400;
}

void fn_1_2055C(M716_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags &= ~0x400;
}

/* Hides an object (flag 0x400 and scale 0). */
void fn_1_205BC(M716_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags |= 0x400;
    scale = M716_OBJ_SCALE(obj);
    scale->x = 0.0f;
    scale->y = 0.0f;
    scale->z = 0.0f;
}

void fn_1_20650(M716_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags &= ~0x400;
    scale = M716_OBJ_SCALE(obj);
    scale->x = 1.0f;
    scale->y = 1.0f;
    scale->z = 1.0f;
}

void fn_1_206E4(M716_MODEL *model, char *objName, HuVecF *pos)
{
    Hu3DModelObjPosGet(model->id, objName, pos);
}

void fn_1_20734(M716_MODEL *model, float time)
{
    Hu3DMotionTimeSet(model->id, time);
}

void fn_1_2076C(M716_MODEL *model, float time)
{
    Hu3DMotionOverlayTimeSet(model->id, time);
}

void fn_1_207A4(M716_MODEL *model, float time)
{
    Hu3DMotionShapeTimeSet(model->id, time);
}

void fn_1_207DC(M716_MODEL *model, float start, float end)
{
    if (Hu3DMotionShiftIDGet(model->id) < 0) {
        Hu3DMotionStartEndSet(model->id, start, end);
    }
    else {
        Hu3DMotionShiftStartEndSet(model->id, start, end);
    }
}

float fn_1_20854(M716_MODEL *model)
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

float fn_1_208D8(M716_MODEL *model)
{
    return Hu3DMotionOverlayTimeGet(model->id);
}

float fn_1_2090C(M716_MODEL *model)
{
    return Hu3DMotionShapeTimeGet(model->id);
}

float fn_1_20940(M716_MODEL *model)
{
    return Hu3DMotionMaxTimeGet(model->id);
}

float fn_1_20974(M716_MODEL *model)
{
    return Hu3DMotionOverlayMaxTimeGet(model->id);
}

float fn_1_209A8(M716_MODEL *model)
{
    return Hu3DMotionShapeMaxTimeGet(model->id);
}

/* Motion speed, in frames per frame or (perSecond) frames per second. */
void fn_1_209DC(M716_MODEL *model, float speed, u8 perSecond)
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

void fn_1_20AE4(M716_MODEL *model, float speed, u8 perSecond)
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

BOOL fn_1_20B84(M716_MODEL *model)
{
    BOOL end = FALSE;
    if (Hu3DMotionShiftIDGet(model->id) < 0 && Hu3DMotionEndCheck(model->id)) {
        end = TRUE;
    }
    return end;
}

/* Shape motion end check (a looping shape motion never ends). */
u8 fn_1_20BEC(M716_MODEL *model)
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

u8 fn_1_20D14(M716_MODEL *model)
{
    return Hu3DMotionOverlayEndCheck(model->id) != 0;
}

void fn_1_20D58(M716_MODEL *model)
{
    Hu3DMotionCalc(model->id);
}

void fn_1_20D88(M716_MODEL *model)
{
    Hu3DMotionOverlayReset(model->id);
}

void fn_1_20DB8(M716_MODEL *model, char *objName, u32 attr)
{
    Hu3DMotionNoMotSet(model->id, objName, attr);
}

void fn_1_20DF8(M716_MODEL *model, char *objName, s16 hookId)
{
    Hu3DModelHookSet(model->id, objName, hookId);
}

void fn_1_20E38(M716_MODEL *model)
{
    Hu3DModelHookReset(model->id);
}

/* Moves model id to an object's position on this model. */
void fn_1_20E68(M716_MODEL *model, char *objName, s16 id)
{
    HuVecF pos;
    Hu3DModelObjPosGet(model->id, objName, &pos);
    Hu3DModelPosSet(id, pos.x, pos.y, pos.z);
}

void fn_1_20EBC(void)
{
    lbl_1_bss_88 = 1;
}

void fn_1_20ED0(void)
{
    lbl_1_bss_89 = 1;
}

/* vector<char *>::erase */
char **fn_1_20EE4(M716_VECTOR *vec, char **pos)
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
/* from m777DLL lib fn_1_1E758 */
M716_MOTMODEL *fn_1_20F74(M716_MOTMODEL *mm, u32 dataNum)
{
    fn_1_1F3D4(&mm->model, dataNum);
    mm->mots.cap = 0;
    mm->mots.size = 0;
    mm->mots.data = NULL;
    return mm;
}

/* from m777DLL lib fn_1_1E7C4 */
M716_VECTOR *fn_1_20FE0(M716_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        if (vec != NULL) {
            fn_1_21E88(vec, 0);
        }
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

/* from m777DLL lib fn_1_1E824 */
M716_VECTOR *fn_1_21040(M716_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        fn_1_21E88(vec, 0);
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

/* from m777DLL lib fn_1_1E87C */
M716_MOTMODEL *fn_1_21098(M716_MOTMODEL *mm, M716_MODEL *src)
{
    fn_1_1F784(&mm->model, src);
    mm->mots.cap = 0;
    mm->mots.size = 0;
    mm->mots.data = NULL;
    return mm;
}

/* from m777DLL lib fn_1_1E8E8 */
M716_MOTMODEL *fn_1_21104(M716_MOTMODEL *mm, s16 del)
{
    if (mm != NULL) {
        if (&mm->mots != NULL) {
            fn_1_21E88(&mm->mots, 0);
        }
        if (mm != NULL) {
            fn_1_1F838(&mm->model, -1);
        }
        if (del > 0) {
            fn_1_114BC(mm);
        }
    }
    return mm;
}

/* from m777DLL lib fn_1_1E974 */
void fn_1_21190(M716_MOTMODEL *mm, u32 dataNum)
{
    void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
    s16 motId = Hu3DJointMotion(mm->model.id, data);
    M716_MOTENT ent;
    ent.dataNum = dataNum;
    ent.motId = motId;
    fn_1_21850(&mm->mots, (M716_MOTENT *)mm->mots.data + mm->mots.size, 1, &ent);
}

/* from m777DLL lib fn_1_1EA10 */
void fn_1_2122C(M716_MOTMODEL *mm, u32 *list, s32 num)
{
    u32 *end = list + num;
    u32 *p;
    for (p = list; p != end; p++) {
        u32 dataNum = *p;
        void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
        s16 motId = Hu3DJointMotion(mm->model.id, data);
        M716_MOTENT ent;
        ent.dataNum = dataNum;
        ent.motId = motId;
        fn_1_21850(&mm->mots, (M716_MOTENT *)mm->mots.data + mm->mots.size, 1, &ent);
    }
}

/* from m777DLL lib fn_1_1EAD4 */
void fn_1_212F0(M716_MOTMODEL *mm, u32 dataNum, u32 attr)
{
    s16 cur = Hu3DMotionEndCheck(mm->model.id) ? -1 : Hu3DMotionIDGet(mm->model.id);
    s16 motId = fn_1_216D4(mm, dataNum);
    if (motId != cur) {
        u32 set;
        u32 reset;
        Hu3DMotionSet(mm->model.id, motId);
        Hu3DMotionSpeedSet(mm->model.id, 1.0f);
        set = attr & (HU3D_MOTATTR | 7);
        reset = (~attr & (HU3D_MOTATTR | 7)) | HU3D_MOTATTR;
        fn_1_1F8B8(&mm->model, reset);
        fn_1_1F880(&mm->model, set);
    }
}

/* from m777DLL lib fn_1_1EBC8 */
void fn_1_213E4(M716_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr)
{
    s16 cur = Hu3DMotionEndCheck(mm->model.id) ? -1 : Hu3DMotionIDGet(mm->model.id);
    s16 shift = Hu3DMotionShiftIDGet(mm->model.id);
    s16 target = shift > 0 ? shift : cur;
    s16 motId = fn_1_216D4(mm, dataNum);
    if (motId != target) {
        fn_1_1F880(&mm->model, HU3D_MOTATTR | 2);
        Hu3DMotionShiftSet(mm->model.id, motId, end, start, attr);
        Hu3DMotionShiftSpeedSet(mm->model.id, 1.0f);
    }
}

/* from m777DLL lib fn_1_1ECDC */
void fn_1_214F8(M716_MOTMODEL *mm, u32 dataNum)
{
    Hu3DMotionOverlaySet(mm->model.id, fn_1_216D4(mm, dataNum));
    Hu3DMotionOverlaySpeedSet(mm->model.id, 1.0f);
}

/* from m777DLL lib fn_1_1ED54 */
void fn_1_21570(M716_MOTMODEL *mm, u32 dataNum, u32 attr)
{
    Hu3DMotionShapeSet(mm->model.id, fn_1_216D4(mm, dataNum));
    Hu3DMotionShapeSpeedSet(mm->model.id, 1.0f);
    fn_1_1F8B8(&mm->model, HU3D_MOTATTR | 0x1C0);
    fn_1_1F880(&mm->model, attr & (HU3D_MOTATTR | 0x1C0));
    if ((attr & ~HU3D_MOTATTR) & (HU3D_MOTATTR | 0x100)) {
        fn_1_207A4(&mm->model, fn_1_209A8(&mm->model));
    }
}

/* from m777DLL lib fn_1_1EE24 */
void fn_1_21640(M716_MOTMODEL *mm, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_216D4(mm, dataNum), attr);
}

/* from m777DLL lib fn_1_1EE60 */
u8 fn_1_2167C(M716_MOTMODEL *mm)
{
    return Hu3DMotionShiftIDGet(mm->model.id) < 0;
}

/* from m777DLL lib fn_1_1EEA4 */
u8 fn_1_216C0(M716_MOTENT *ent, u32 dataNum)
{
    return ent->dataNum == dataNum;
}

/* from m777DLL lib fn_1_1EEB8 */
s16 fn_1_216D4(M716_MOTMODEL *mm, u32 dataNum)
{
    M716_MOTENT *ent = mm->mots.data;
    M716_MOTENT *end = (M716_MOTENT *)mm->mots.data + mm->mots.size;
    u8 (*pred)(M716_MOTENT *, u32) = fn_1_216C0;

    while (ent != end && !pred(ent, dataNum)) {
        ent++;
    }
    if (ent == end) {
        void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
        M716_MOTENT newEnt;
        newEnt.dataNum = dataNum;
        newEnt.motId = Hu3DJointMotion(mm->model.id, data);
        fn_1_21850(&mm->mots, (M716_MOTENT *)mm->mots.data + mm->mots.size, 1, &newEnt);
        return ((M716_MOTENT *)mm->mots.data)[mm->mots.size - 1].motId;
    }
    return ent->motId;
}

/* from m777DLL lib fn_1_1F034 */
void fn_1_21850(M716_VECTOR *vec, M716_MOTENT *pos, u32 num, M716_MOTENT *value)
{
    M716_VectorInsert(vec, pos, num, value, sizeof(M716_MOTENT), 0x1FFFFFFF);
}

/* from m756DLL lib fn_1_19F48 */
void *fn_1_21E88(M716_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_21F14(vec);
        if (vec->data) {
            fn_1_114BC(vec->data);
        }
        if (del > 0) {
            fn_1_114BC(vec);
        }
    }
    return vec;
}

/* from m756DLL lib fn_1_19FD4 */
void fn_1_21F14(M716_VECTOR *vec)
{
    vec->size = 0;
}


/* ---- mt19937.cpp ---- */

static const u32 lbl_1_rodata_850[2] = { 0, 0x9908B0DF };

void fn_1_21F70(M716_MT *mt, u32 seed)
{
    mt->mt[0] = seed;
    for (mt->index = 1; mt->index < 624; mt->index++) {
        mt->mt[mt->index] = 1812433253 * (mt->mt[mt->index - 1] ^ (mt->mt[mt->index - 1] >> 30)) + mt->index;
    }
}

void fn_1_21FE4(M716_MT *mt, u32 *key, u32 keyLen)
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

static inline u32 M716_MTNext(M716_MT *mt)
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

u32 fn_1_221A8(M716_MT *mt)
{
    return M716_MTNext(mt);
}

s32 fn_1_22334(M716_MT *mt)
{
    return M716_MTNext(mt) >> 1;
}

/* [0, 1] */
float fn_1_224CC(M716_MT *mt)
{
    return 2.3283064e-10f * (float)M716_MTNext(mt);
}

/* [0, 1) */
float fn_1_22690(M716_MT *mt)
{
    return 2.3283064e-10f * (float)M716_MTNext(mt);
}

/* (0, 1) */
float fn_1_22854(M716_MT *mt)
{
    return 2.3283064e-10f * (0.5f + (float)M716_MTNext(mt));
}

/* [0, 1) with 53-bit resolution */
double fn_1_22A28(M716_MT *mt)
{
    u32 a = M716_MTNext(mt) >> 5;
    u32 b = M716_MTNext(mt) >> 6;
    return 1.1102230246251565e-16 * (67108864.0 * a + b);
}

/* [0, 1) with 23-bit resolution */
float fn_1_22DA0(M716_MT *mt)
{
    return 1.1920929e-07f * (float)(M716_MTNext(mt) >> 9);
}

/* ---- the player object (random.cpp holds the rest) ---- */

M716_PLAYER *fn_1_22F70(M716_PLAYER *player, s32 playerNo, s32 type)
{
    fn_1_23030(player, playerNo);
    fn_1_1429C(&player->chr, GwPlayerConf[playerNo].charNo, type);
    return player;
}

M716_PLAYER *fn_1_22FD8(M716_PLAYER *player, s16 del)
{
    if (player) {
        fn_1_14438(&player->chr, 0);
        if (del > 0) {
            fn_1_114BC(player);
        }
    }
    return player;
}

void fn_1_23030(M716_PLAYER *player, s32 playerNo)
{
    player->playerNo = playerNo;
}

/* Pad number, or -1 for a computer player. */
static inline s32 M716_PlayerPad(M716_PLAYER *player)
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

s32 fn_1_23038(M716_PLAYER *player)
{
    s32 pad;
    if (fn_1_230D8(player)) {
        pad = -1;
    }
    else {
        pad = GwPlayerConf[player->playerNo].padNo;
    }
    return pad;
}

s16 fn_1_230A0(M716_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].charNo;
}

s16 fn_1_230BC(M716_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].grpNo;
}

u8 fn_1_230D8(M716_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].type != 0;
}

s16 fn_1_23104(M716_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].comDif;
}

u8 lbl_1_data_17C0 = TRUE;
s16 lbl_1_data_17C2 = 0;

void fn_1_23120(M716_PLAYER *player, s32 kind, s16 time)
{
    if (lbl_1_data_17C0) {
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
BOOL fn_1_231F0(void)
{
    M716_VECTOR pads;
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
    fn_1_23E24(&pads, 4, (u16 *)&lbl_1_data_17C2);
    pads.size = 0;
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].type == 0) {
            fn_1_6B38(&pads, (s16 *)pads.data + pads.size, 1, &GwPlayerConf[i].padNo);
        }
    }
    num = pads.size;
    if (num <= 0) {
        if (pads.data) {
            fn_1_114BC(pads.data);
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
        fn_1_114BC(pads.data);
    }
    return result;
}

u16 fn_1_233A8(M716_PLAYER *player)
{
    s32 pad = M716_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtn[pad];
}

u16 fn_1_23458(M716_PLAYER *player)
{
    s32 pad = M716_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtnDown[pad];
}

u16 fn_1_23508(M716_PLAYER *player)
{
    s32 pad = M716_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtnRep[pad];
}

float fn_1_235B8(M716_PLAYER *player)
{
    s32 pad = M716_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadStkXf[pad];
}

float fn_1_23680(M716_PLAYER *player)
{
    s32 pad = M716_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadStkYf[pad];
}

float fn_1_23748(M716_PLAYER *player)
{
    s32 pad = M716_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadSubStkXf[pad];
}

float fn_1_23810(M716_PLAYER *player)
{
    s32 pad = M716_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadSubStkYf[pad];
}

float fn_1_238D8(M716_PLAYER *player)
{
    s32 pad = M716_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadTrigLf[pad];
}

float fn_1_239A0(M716_PLAYER *player)
{
    s32 pad = M716_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadTrigRf[pad];
}

u8 fn_1_23A68(M716_PLAYER *player)
{
    s32 pad = M716_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStk[pad];
}

u8 fn_1_23B14(M716_PLAYER *player)
{
    s32 pad = M716_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStkRep[pad];
}

u8 fn_1_23BC0(M716_PLAYER *player)
{
    s32 pad = M716_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStkDown[pad];
}

u16 fn_1_23C6C(M716_PLAYER *player)
{
    s32 pad = M716_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadStkDirGet(pad);
}

u16 fn_1_23D18(M716_PLAYER *player)
{
    s32 pad = M716_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadSubStkDirGet(pad);
}

float fn_1_23DC4(M716_PLAYER *player)
{
    return CharModelHeightGet(GwPlayerConf[player->playerNo].charNo);
}

void fn_1_23E14(u8 on)
{
    lbl_1_data_17C0 = on;
}

/* vector<u16>(num, value) */
void fn_1_23E24(M716_VECTOR *vec, u32 num, u16 *value)
{
    if (num) {
        u16 *data;
        if (num > 0x7FFFFFFF) {
            fprintf(M716_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_113BC(num * 2);
        if (data == NULL) {
            fprintf(M716_STDERR, "Memory allocation failure");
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

M716_MT lbl_1_bss_90;

void fn_1_23F20(u32 seed)
{
    fn_1_21F70(&lbl_1_bss_90, seed);
}

s32 fn_1_23F50(void)
{
    return fn_1_22334(&lbl_1_bss_90);
}

/* [0, max) */
s32 fn_1_23F78(s32 max)
{
    s32 value;
    if (max == 0) {
        value = 0;
    }
    else {
        value = fn_1_22334(&lbl_1_bss_90) % max;
    }
    return value;
}

float fn_1_23FD4(void)
{
    return fn_1_22DA0(&lbl_1_bss_90);
}

float fn_1_23FFC(float max)
{
    return max * fn_1_22A28(&lbl_1_bss_90);
}

float fn_1_24034(float min, float max)
{
    return min + (max - min) * fn_1_224CC(&lbl_1_bss_90);
}

void fn_1_24084(void)
{
    fn_1_21F70(&lbl_1_bss_90, 5489);
}
