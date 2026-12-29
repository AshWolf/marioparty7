#include "REL/m752DLL.h"
#include "REL/m752DLL_vec.h"

/* ---- 3D sound (no RCS Id: the end of the game's own files) ---- */

M752_PANINFO lbl_1_data_F08[16] = { { 48, 80, 1.2f } };
M752_VOLINFO lbl_1_data_FC8 = { 32, 110, 20000.0f, 100.0f };

static inline HU3D_CAMERA *M752_CameraGet(u16 mask)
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

static inline M752_PANINFO *M752_PanInfoGet(u16 mask)
{
    s32 i;
    M752_PANINFO *info = lbl_1_data_F08;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            return info;
        }
    }
    return lbl_1_data_F08;
}

static inline s32 M752_VolumeCalc(float dist)
{
    M752_VOLINFO *vol = &lbl_1_data_FC8;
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

static inline void M752_PanSet(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    s32 i;
    M752_PANINFO *info = lbl_1_data_F08;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            info->panMin = panMin;
            info->panMax = panMax;
            info->aspect = aspect;
        }
    }
}

static inline float M752_Project(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M752_PANINFO *info)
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

static inline s16 M752_PanCalc(HuVecF *screen, M752_PANINFO *info)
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

static inline float M752_CameraDist(u16 mask, HuVecF *pos)
{
    HU3D_CAMERA *cam = M752_CameraGet(mask);
    HuVecF dir;
    PSVECSubtract(&cam->pos, pos, &dir);
    return PSVECMag(&dir);
}

/* Pan of a 3D position as seen from the first camera in mask. */
static inline s16 M752_PanGet(u16 mask, HuVecF *pos)
{
    M752_PANINFO *info = M752_PanInfoGet(mask);
    HU3D_CAMERA *cam = M752_CameraGet(mask);
    HuVecF screen;
    M752_Project(pos, &screen, cam, info);
    return M752_PanCalc(&screen, info);
}

HU3D_CAMERA *fn_1_1414C(u16 mask)
{
    return M752_CameraGet(mask);
}

M752_PANINFO *fn_1_141B0(u16 mask)
{
    return M752_PanInfoGet(mask);
}

float fn_1_14214(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M752_PANINFO *info)
{
    return M752_Project(pos, out, cam, info);
}

s32 fn_1_14368(float dist)
{
    return M752_VolumeCalc(dist);
}

s16 fn_1_1445C(HuVecF *screen, M752_PANINFO *info)
{
    return M752_PanCalc(screen, info);
}

s32 fn_1_1454C(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_14574(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_1459C(s32 volMin, s32 volMax, float distNear, float distFar)
{
    M752_VOLINFO *vol = &lbl_1_data_FC8;
    vol->volMin = volMin;
    vol->volMax = volMax;
    vol->distNear = distNear;
    vol->distFar = distFar;
}

void fn_1_145C8(void) { }

void fn_1_145CC(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    M752_PanSet(mask, panMin, panMax, aspect);
}

void fn_1_1462C(s32 layout)
{
    switch (layout) {
        case 0:
            M752_PanSet(1, 48, 80, 1.2f);
            break;
        case 1:
            M752_PanSet(3, 48, 80, 2.4f);
            break;
        case 2:
            M752_PanSet(1, 48, 64, 0.6f);
            M752_PanSet(2, 64, 80, 0.6f);
            break;
        case 3:
            M752_PanSet(5, 48, 64, 1.2f);
            M752_PanSet(10, 64, 80, 1.2f);
            break;
        case 4:
            M752_PanSet(1, 48, 56, 0.3f);
            M752_PanSet(2, 56, 64, 0.3f);
            M752_PanSet(4, 64, 72, 0.3f);
            M752_PanSet(8, 72, 80, 0.3f);
            break;
    }
}

s32 fn_1_14A54(u16 camMask, HuVecF *pos)
{
    return M752_VolumeCalc(M752_CameraDist(camMask, pos));
}

s16 fn_1_14BD8(u16 mask, HuVecF *pos)
{
    return M752_PanGet(mask, pos);
}

void fn_1_14E70(u16 mask, HuVecF *pos, s32 *vol, s32 *pan)
{
    M752_PANINFO *info = M752_PanInfoGet(mask);
    HU3D_CAMERA *cam = M752_CameraGet(mask);
    HuVecF screen;
    float dist = M752_Project(pos, &screen, cam, info);
    *vol = (s16)M752_VolumeCalc(dist);
    *pan = M752_PanCalc(&screen, info);
}

s32 fn_1_15250(u16 mask, s32 seId, HuVecF *pos)
{
    return HuAudFXPlayPan(seId, M752_PanGet(mask, pos));
}

void fn_1_15510(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    HuAudFXPlayDelayPan(seId, M752_PanGet(mask, pos), delay);
}

s32 fn_1_157D8(u16 mask, s32 seId, HuVecF *pos)
{
    M752_PANINFO *info = M752_PanInfoGet(mask);
    HU3D_CAMERA *cam = M752_CameraGet(mask);
    HuVecF screen;
    float dist = M752_Project(pos, &screen, cam, info);
    s32 vol = M752_VolumeCalc(dist);
    return HuAudFXPlayVolPan(seId, vol, M752_PanCalc(&screen, info));
}

void fn_1_15BD0(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    M752_PANINFO *info = M752_PanInfoGet(mask);
    HU3D_CAMERA *cam = M752_CameraGet(mask);
    HuVecF screen;
    float dist = M752_Project(pos, &screen, cam, info);
    s32 vol = M752_VolumeCalc(dist);
    HuAudFXPlayDelayVolPan(seId, vol, M752_PanCalc(&screen, info), delay);
}

s16 fn_1_15FD0(u16 mask, s32 seNo, HuVecF *pos)
{
    s16 pan = M752_PanGet(mask, pos);
    HuAudFXPanning(seNo, pan);
    return pan;
}

void fn_1_162A0(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M752_PanGet(mask, pos));
}

BOOL fn_1_16560(u16 mask, s32 seNo, HuVecF *pos)
{
    return HuAudFXVolSet(seNo, M752_VolumeCalc(M752_CameraDist(mask, pos))) == 0;
}

void fn_1_16700(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoiceVolSet(charNo, M752_VolumeCalc(M752_CameraDist(mask, pos)));
}

void fn_1_16898(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M752_PanGet(mask, pos));
    CharModelVoiceVolSet(charNo, M752_VolumeCalc(M752_CameraDist(mask, pos)));
}

BOOL fn_1_16CE4(s32 seNo, s16 pitch)
{
    return HuAudFXPitchSet(seNo, pitch) == 0;
}

/* ---- Sprite animation cache: std::map<u32 dataNum, ANIMDATA *> ---- */

M752_TREE *lbl_1_bss_D8;

#define M752_TREE_PARENT(node) ((M752_TREENODE *)((node)->parentColor & ~1))
#define M752_TREE_RED(node) ((node)->parentColor & 1)
#define M752_TREE_END(tree) ((M752_TREENODE *)&(tree)->root)

static inline M752_TREE *M752_AnimCacheCreate(void)
{
    M752_TREE *tree = lbl_1_bss_D8;
    if (tree == NULL) {
        tree = fn_1_185F0(sizeof(M752_TREE));
        if (tree) {
            u8 comp;
            u8 alloc;
            lbl_1_bss_D8 = tree;
            fn_1_17AC8(tree, &comp, &alloc);
        }
    }
    return tree;
}

static inline void M752_TreeClear(M752_TREE *tree)
{
    if (tree && tree->root) {
        fn_1_1765C(tree, tree->root);
    }
}

static inline ANIMDATA *M752_AnimCacheGet(u32 dataNum)
{
    M752_TREE *tree = lbl_1_bss_D8;
    M752_TREENODE *it;
    ANIMDATA *anim;
    fn_1_17550(&it, tree, &dataNum);
    if (it != M752_TREE_END(tree)) {
        return it->value;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_17428(tree, &dataNum)->value = anim;
    HuSprAnimLock(anim);
    return anim;
}

M752_TREE *fn_1_16D1C(void)
{
    return M752_AnimCacheCreate();
}

M752_TREE *fn_1_16D9C(M752_TREE *tree, s16 del)
{
    if (tree) {
        M752_TreeClear(tree);
        if (del > 0) {
            fn_1_186F0(tree);
        }
    }
    return tree;
}

void fn_1_16E20(void)
{
    M752_TREE *tree = lbl_1_bss_D8;
    if (tree) {
        M752_TreeClear(tree);
        if (tree) {
            lbl_1_bss_D8 = NULL;
        }
        fn_1_186F0(tree);
    }
}

ANIMDATA *fn_1_16EBC(u32 dataNum)
{
    return M752_AnimCacheGet(dataNum);
}

M752_TREE *fn_1_16F7C(void)
{
    return M752_AnimCacheCreate();
}

void fn_1_16FFC(void)
{
    M752_TREE *tree = lbl_1_bss_D8;
    if (tree) {
        M752_TreeClear(tree);
        if (tree) {
            lbl_1_bss_D8 = NULL;
        }
        fn_1_186F0(tree);
    }
}

void fn_1_17098(u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    while (dataNum != end) {
        M752_AnimCacheGet(*dataNum++);
    }
}

ANIMDATA *fn_1_17188(u32 dataNum)
{
    return M752_AnimCacheGet(dataNum);
}

void fn_1_17264(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT)
{
    ANIMDATA *anim = M752_AnimCacheGet(dataNum);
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

M752_TREE *fn_1_173AC(M752_TREE *tree, s16 del)
{
    if (tree) {
        M752_TreeClear(tree);
        if (del > 0) {
            fn_1_186F0(tree);
        }
    }
    return tree;
}

/* operator[]: find the key or insert it with a NULL value. */
M752_TREEPAIR *fn_1_17428(M752_TREE *tree, u32 *key)
{
    M752_TREENODE *found = NULL;
    M752_TREENODE *parent = M752_TREE_END(tree);
    M752_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M752_TREEPAIR pair;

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
        return (M752_TREEPAIR *)&fn_1_17B08(tree, parent, left, leftmost, &pair)->key;
    }
    return (M752_TREEPAIR *)&found->key;
}

/* find(): lower bound, then end() unless the keys are equal. */
void fn_1_17550(M752_TREENODE **result, M752_TREE *tree, u32 *key)
{
    M752_TREENODE *node = tree->root;
    M752_TREENODE *lower = M752_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M752_TREE_END(tree) || *key < lower->key) {
        *result = M752_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

void fn_1_1829C(void *alloc);
void fn_1_182A0(M752_TREE *tree);
void fn_1_182CC(void *alloc, void *pair);

/* Destroys a subtree (the target inlines two levels of the recursion). */
void fn_1_1765C(M752_TREE *tree, M752_TREENODE *node)
{
    if (node->left) {
        fn_1_1765C(tree, node->left);
    }
    if (node->right) {
        fn_1_1765C(tree, node->right);
    }
    fn_1_182CC(fn_1_17AC4(tree), &node->key);
    fn_1_182A4(fn_1_17ABC(tree), node, 1);
}

void *fn_1_17ABC(M752_TREE *tree)
{
    return &tree->root;
}

void *fn_1_17AC4(M752_TREE *tree)
{
    return tree;
}

M752_TREE *fn_1_17AC8(M752_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M752_TREE_END(tree);
    return tree;
}

M752_TREENODE *fn_1_17B08(M752_TREE *tree, M752_TREENODE *parent, u8 left, u8 leftmost, M752_TREEPAIR *pair)
{
    M752_TREENODE *node;
    if (tree->size > (u32)-2) {
        fprintf(M752_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_185F0(sizeof(M752_TREENODE));
    if (node == NULL) {
        fprintf(M752_STDERR, "Memory allocation failure");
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
    fn_1_17C70(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* Red-black rebalance after an insert. */
void fn_1_17C70(M752_TREENODE *x, M752_TREENODE *root)
{
    M752_TREENODE *y;
    x->parentColor |= 1;
    while (x != root && M752_TREE_RED(M752_TREE_PARENT(x))) {
        M752_TREENODE *parent = M752_TREE_PARENT(x);
        M752_TREENODE *grand = M752_TREE_PARENT(parent);
        if (parent == grand->left) {
            y = grand->right;
            if (y && M752_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->right) {
                    x = parent;
                    fn_1_18178(x, &root);
                }
                M752_TREE_PARENT(x)->parentColor &= ~1;
                M752_TREE_PARENT(M752_TREE_PARENT(x))->parentColor |= 1;
                fn_1_180B0(M752_TREE_PARENT(M752_TREE_PARENT(x)), &root);
            }
        }
        else {
            y = grand->left;
            if (y && M752_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->left) {
                    x = parent;
                    fn_1_180B0(x, &root);
                }
                M752_TREE_PARENT(x)->parentColor &= ~1;
                M752_TREE_PARENT(M752_TREE_PARENT(x))->parentColor |= 1;
                fn_1_18178(M752_TREE_PARENT(M752_TREE_PARENT(x)), &root);
            }
        }
    }
    root->parentColor &= ~1;
}

/* Rotate right. */
void fn_1_180B0(M752_TREENODE *x, M752_TREENODE **root)
{
    M752_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M752_TREE_PARENT(x)->left) {
        M752_TREE_PARENT(x)->left = y;
    }
    else {
        M752_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* Rotate left. */
void fn_1_18178(M752_TREENODE *x, M752_TREENODE **root)
{
    M752_TREENODE *y = x->right;
    if (*root == x) {
        *root = y;
    }
    x->right = y->left;
    if (y->left) {
        y->left->parentColor = (u32)x | (y->left->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M752_TREE_PARENT(x)->left) {
        M752_TREE_PARENT(x)->left = y;
    }
    else {
        M752_TREE_PARENT(x)->right = y;
    }
    y->left = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

M752_TREE *fn_1_18240(M752_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_D8 = NULL;
        if (del > 0) {
            fn_1_186F0(tree);
        }
    }
    return tree;
}

void fn_1_1829C(void *alloc) { }

void fn_1_182A0(M752_TREE *tree) { }

void fn_1_182A4(void *alloc, M752_TREENODE *node, s32 num)
{
    fn_1_186F0(node);
}

void fn_1_182CC(void *alloc, void *pair) { }

/* ---- heap.cpp ---- */

extern const s32 lbl_1_rodata_C8; /* heap size (game.c) */
const s32 lbl_1_rodata_B00 = 1; /* heap kind */

M752_MEMMAN *lbl_1_bss_E0;

static inline void *M752_HeapAlloc(s32 size)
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

void *fn_1_182D0(s32 size)
{
    return M752_HeapAlloc(size);
}

void fn_1_18354(void)
{
    if (lbl_1_bss_E0 == NULL) {
        s32 size = lbl_1_rodata_C8;
        lbl_1_bss_E0 = fn_1_1884C(M752_HeapAlloc(size), size);
    }
}

M752_DTORLINK *lbl_1_bss_E8;

/* from m741DLL lib fn_1_10B8C */
void fn_1_18420(void *obj, void (*dtor)(void *, s32), M752_DTORLINK *link)
{
    link->next = lbl_1_bss_E8;
    link->dtor = dtor;
    link->obj = obj;
    lbl_1_bss_E8 = link;
}

/* from m741DLL lib fn_1_10BB4 */
void fn_1_18448(void)
{
    M752_DTORLINK *link;
    while ((link = lbl_1_bss_E8) != NULL) {
        lbl_1_bss_E8 = link->next;
        link->dtor(link->obj, -1);
    }
}


/* ---- MSL pointer-to-member runtime (ptmf), as in m717 sub6 ---- */
#ifdef __MWERKS__
/* __ptmf_test: nonzero if the member pointer is set. */
asm s32 fn_1_184A8(register void *ptmf)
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
asm s32 fn_1_184D8(register void *a, register void *b)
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
asm void fn_1_18514(void)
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
asm void fn_1_18548(void)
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
asm void fn_1_1857C(void)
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
asm void fn_1_185A4(void)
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
asm void *fn_1_185CC(register s32 offset, register void *src, register void *dst)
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

void *fn_1_185F0(u32 size)
{
    void *ptr;
    if (lbl_1_bss_E0 == NULL) {
        fn_1_18354();
    }
    ptr = fn_1_18A3C(lbl_1_bss_E0, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void *fn_1_18670(u32 size)
{
    void *ptr;
    if (lbl_1_bss_E0 == NULL) {
        fn_1_18354();
    }
    ptr = fn_1_18A3C(lbl_1_bss_E0, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void fn_1_186F0(void *ptr)
{
    if (!lbl_1_bss_E0) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_1889C(lbl_1_bss_E0, ptr);
}

void fn_1_18754(void *ptr)
{
    if (!lbl_1_bss_E0) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_1889C(lbl_1_bss_E0, ptr);
}

/* ---- heap.cpp: the block allocator ---- */

/* Takes size bytes from a free block, splitting it when 32 bytes or more are left. */
void *fn_1_187B8(M752_MEMMAN *man, M752_MEMBLOCK *block, s32 size)
{
    M752_MEMBLOCK *rest;
    s32 restSize;
    if (block == NULL) {
        return NULL;
    }
    restSize = block->size - size;
    if (restSize < 32) {
        block->size = -block->size;
        return block + 1;
    }
    rest = (M752_MEMBLOCK *)((u8 *)block + size);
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

M752_MEMMAN *fn_1_1884C(void *buf, s32 size)
{
    M752_MEMMAN *man = buf;
    fn_1_189C4(man, man + 1, size - sizeof(M752_MEMMAN));
    return man;
}

void fn_1_1889C(M752_MEMMAN *man, void *ptr)
{
    M752_MEMBLOCK *block;
    M752_MEMBLOCK *next;
    M752_MEMBLOCK *prev;
    if (ptr == NULL) {
        return;
    }
    block = (M752_MEMBLOCK *)ptr - 1;
    block->size = -block->size;
    block->freeNext = man->freeList;
    man->freeList = block;
    next = block->next;
    if (next->size > 0 && next > block) {
        block->size += next->size;
        block->next = next->next;
        next->next->prev = block;
        fn_1_18980(man, next);
    }
    prev = block->prev;
    if (prev->size > 0 && prev < block) {
        prev->size += block->size;
        prev->next = block->next;
        prev->next->prev = prev;
        fn_1_18980(man, block);
    }
}

/* Unlinks a block from the free list. */
void fn_1_18980(M752_MEMMAN *man, M752_MEMBLOCK *block)
{
    M752_MEMBLOCK **link;
    man->freeNum--;
    for (link = &man->freeList; *link != block; link = &(*link)->freeNext) { }
    *link = block->freeNext;
}

void fn_1_189C4(M752_MEMMAN *man, void *start, s32 size)
{
    M752_MEMBLOCK *first = (M752_MEMBLOCK *)(((u32)start + 31) & ~31);
    size = (size - ((u32)first - (u32)start)) & ~31;
    man->freeList = first;
    man->freeNum = 1;
    man->first = first;
    first->next = first;
    first->prev = first;
    first->size = size;
    first->freeNext = NULL;
}

void *fn_1_18A3C(M752_MEMMAN *man, u32 size)
{
    size = ((size + 31) & ~31) + sizeof(M752_MEMBLOCK);
    return fn_1_187B8(man, fn_1_18AA4(man, size), size);
}

/* First fit: removes and returns the first free block of at least size bytes. */
M752_MEMBLOCK *fn_1_18AA4(M752_MEMMAN *man, u32 size)
{
    M752_MEMBLOCK **link = &man->freeList;
    while (*link) {
        M752_MEMBLOCK *block = *link;
        if (block->size >= size) {
            *link = block->freeNext;
            return block;
        }
        link = &block->freeNext;
    }
    return NULL;
}

/* ---- camera.cpp ---- */

static inline float M752_AngleWrap(M752_WRAPANGLE *a, float x)
{
    if (x < a->min) {
        return a->max - fmod(a->min - x, a->range);
    }
    else if (x >= a->max) {
        return a->min + fmod(x - a->max, a->range);
    }
    return x;
}

static inline float M752_Clamp1(float x)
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
M752_COMPAD *fn_1_18AFC(M752_COMPAD *pad, u16 camBit, float dir)
{
    pad->camBit = camBit;
    fn_1_1923C(&pad->dir, -3.1415927f, 3.1415927f, dir);
    pad->stickX = 0.0f;
    pad->stickY = 0.0f;
    pad->btnDown = 0;
    pad->btn = 0;
    return pad;
}

/* from m701DLL/lib:fn_1_1260C */
M752_COMPAD *fn_1_18B90(M752_COMPAD *pad, s16 del)
{
    if (pad && del > 0) {
        fn_1_186F0(pad);
    }
    return pad;
}

/* from m701DLL/lib:fn_1_12658 */
void fn_1_18BDC(M752_COMPAD *pad, float dir)
{
    fn_1_190AC(&pad->dir, dir);
    pad->stickX = 0.0f;
    pad->stickY = 0.0f;
    pad->btnDown = 0;
    pad->btn = 0;
}

/* from m701DLL/lib:fn_1_126C0 */
void fn_1_18C44(M752_COMPAD *pad, u32 btn)
{
    pad->btn |= btn;
}

/* from m701DLL/lib:fn_1_126D0 */
void fn_1_18C54(M752_COMPAD *pad, u32 btn)
{
    pad->btnDown |= btn;
}

/* from m701DLL/lib:fn_1_126E0 */
void fn_1_18C64(M752_COMPAD *pad)
{
    pad->btnDown |= 0x200;
}

/* from m701DLL/lib:fn_1_126F0 */
void fn_1_18C74(M752_COMPAD *pad)
{
    pad->btnDown |= 0x100;
}

/* from m701DLL/lib:fn_1_12700 */
void fn_1_18C84(M752_COMPAD *pad)
{
    pad->btn |= 0x100;
}

/* from m701DLL/lib:fn_1_12710 */
void fn_1_18C94(M752_COMPAD *pad, HuVecF *dir, float rate)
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
    half = fn_1_190E8(&pad->dir, ang) * 0.5f;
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
    fn_1_19124(&pad->dir, ang, r);
    pad->stickX = mag * sin(fn_1_19234(&pad->dir));
    pad->stickY = -mag * cos(fn_1_19234(&pad->dir));
}

/* from m701DLL/lib:fn_1_12940 */
void fn_1_18EC4(M752_COMPAD *pad, MGPLAYER *player)
{
    s32 x = 56.0f * M752_Clamp1(pad->stickX / 10.0f);
    s32 y = 56.0f * M752_Clamp1(pad->stickY / 10.0f);

    MgPlayerPadSet(player, x, y, pad->btnDown, pad->btn | pad->btnDown);
    fn_1_19060(pad);
}

/* from m701DLL/lib:fn_1_12ADC */
void fn_1_19060(M752_COMPAD *pad)
{
    pad->stickX = pad->stickX * 0.9;
    pad->stickY = pad->stickY * 0.9;
    pad->btnDown = 0;
    pad->btn = 0;
}

/* from m701DLL/lib:fn_1_12B28 */
void fn_1_190AC(M752_WRAPANGLE *a, float x)
{
    a->value = fn_1_19198(a, x);
}

/* from m701DLL/lib:fn_1_12B64 */
float fn_1_190E8(M752_WRAPANGLE *a, float x)
{
    return fn_1_193A0(a, a->value, x);
}

/* from m701DLL/lib:fn_1_12BA0 */
void fn_1_19124(M752_WRAPANGLE *a, float x, double rate)
{
    float d = fn_1_193A0(a, a->value, x);
    a->value = fn_1_19198(a, a->value + rate * d);
}

/* from m701DLL/lib:fn_1_182CC */
float fn_1_19198(M752_WRAPANGLE *a, float x)
{
    return M752_AngleWrap(a, x);
}

/* from m701DLL/lib:fn_1_12CB0 */
float fn_1_19234(M752_WRAPANGLE *a)
{
    return a->value;
}

/* from m701DLL/lib:fn_1_162A0 */
M752_WRAPANGLE *fn_1_1923C(M752_WRAPANGLE *a, float lo, float hi, float x)
{
    a->min = lo < hi ? lo : hi;
    a->max = lo > hi ? lo : hi;
    a->range = a->max - a->min;
    a->value = M752_AngleWrap(a, x);
    return a;
}

/* from m701DLL/lib:fn_1_12E1C */
float fn_1_193A0(M752_WRAPANGLE *a, float from, float to)
{
    float t = M752_AngleWrap(a, to);
    float f = M752_AngleWrap(a, from);
    float d = t - f;
    float ad = d < 0.0f ? -d : d;

    if (ad < a->range * 0.5f) {
        return d;
    }
    return (a->range - ad) * (d < 0.0f ? 1 : -1);
}

/* Turns the view: pitch about the camera's right axis, then yaw about world Y. */
void fn_1_195B8(M752_CAMERA *cam, float pitch, float yaw)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    Mtx pitchMtx;
    Mtx yawMtx;

    fn_1_1999C(cam, &right, &up, &back);
    PSMTXRotAxisRad(pitchMtx, &right, 0.017453292f * pitch);
    PSMTXRotRad(yawMtx, 'Y', 0.017453292f * yaw);
    PSMTXConcat(pitchMtx, yawMtx, rot);
    PSMTXMultVecSR(rot, &back, &back);
    PSMTXMultVecSR(rot, &up, &cam->up);
    PSVECSubtract(&cam->pos, &back, &cam->target);
}

/* Sets the pitch (degrees) about the camera's right axis. */
void fn_1_1967C(M752_CAMERA *cam, float pitch)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    float xx, zz;
    float len;

    fn_1_1999C(cam, &right, &up, &back);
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
void fn_1_198D4(M752_CAMERA *cam, float roll)
{
    HuVecF dir;
    Mtx rot;
    PSVECSubtract(&cam->target, &cam->pos, &dir);
    PSMTXRotAxisRad(rot, &dir, 0.017453292f * roll);
    PSMTXMultVec(rot, &cam->up, &cam->up);
}

/* Levels the camera: up becomes perpendicular to the right axis in the horizontal plane. */
void fn_1_19940(M752_CAMERA *cam)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    fn_1_1999C(cam, &right, &up, &back);
    right.y = 0.0f;
    PSVECCrossProduct(&back, &right, &cam->up);
}

void fn_1_1999C(M752_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back)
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

void fn_1_19A44(M752_CAMERA *cam, Mtx out)
{
    C_MTXLookAt(out, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(out, out);
}

/* Moves the camera by a vector given in view space. */
void fn_1_19A98(M752_CAMERA *cam, HuVecF *ofs)
{
    Mtx m;
    HuVecF world;
    C_MTXLookAt(m, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(m, m);
    PSMTXMultVecSR(m, ofs, &world);
    fn_1_19B00(cam, &world);
}

void fn_1_19B00(M752_CAMERA *cam, HuVecF *ofs)
{
    PSVECAdd(ofs, &cam->target, &cam->target);
    PSVECAdd(ofs, &cam->pos, &cam->pos);
}

void fn_1_19B54(M752_CAMERA *cam)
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
void fn_1_19BE8(M752_CAMERA *cam, HuVecF *pos)
{
    HuVecF ofs;
    PSVECSubtract(pos, &cam->pos, &ofs);
    cam->pos.x = pos->x;
    cam->pos.y = pos->y;
    cam->pos.z = pos->z;
    PSVECAdd(&cam->target, &ofs, &cam->target);
}

/* Moves the camera to the point t of the way from a to b, keeping the view direction. */
void fn_1_19C54(M752_CAMERA *cam, HuVecF *a, HuVecF *b, float t)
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

void fn_1_19D0C(M752_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosSetV(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_19D4C(M752_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_19D8C(M752_CAMERA *cam)
{
    Hu3DShadowPosSet(&cam->pos, &cam->up, &cam->target);
}

/* ---- camera_ut0.cpp ---- */

static inline void M752_CamFitInit(M752_CAMFIT *fit)
{
    fit->pts.cap = 0;
    fit->pts.size = 0;
    fit->pts.data = NULL;
    fit->rad.cap = 0;
    fit->rad.size = 0;
    fit->rad.data = NULL;
}

static inline void M752_CamFitKill(M752_CAMFIT *fit)
{
    if (fit->rad.data) {
        fn_1_186F0(fit->rad.data);
    }
    fn_1_84C0(&fit->pts, 0);
}

/* Moves cam so that every target sphere fits in the view; returns the distance. */
float fn_1_19DC4(M752_CAMERA *cam, M752_FITVIEW *view, M752_VECTOR *targets)
{
    M752_CAMFIT fit;
    float dist;
    M752_CamFitInit(&fit);
    fn_1_1A1B8(&fit, cam, view, targets);
    dist = fit.dist;
    M752_CamFitKill(&fit);
    return dist;
}

M752_CAMFIT *fn_1_19E90(M752_CAMFIT *fit, s16 del)
{
    if (fit) {
        if (&fit->rad && &fit->rad && &fit->rad && fit->rad.data) {
            fn_1_186F0(fit->rad.data);
        }
        if (&fit->pts && &fit->pts) {
            fn_1_84C0(&fit->pts, 0);
        }
        if (del > 0) {
            fn_1_186F0(fit);
        }
    }
    return fit;
}

/* As fn_1_19DC4 for one target. */
float fn_1_19F5C(M752_CAMERA *cam, M752_FITVIEW *view, M752_FITTARGET *target)
{
    M752_VECTOR targets;
    M752_CAMFIT fit;
    float dist;
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_1AE98(&targets, 1, &target);
    M752_CamFitInit(&fit);
    fn_1_1A1B8(&fit, cam, view, &targets);
    dist = fit.dist;
    M752_CamFitKill(&fit);
    if (targets.data) {
        fn_1_186F0(targets.data);
    }
    return dist;
}

M752_VECTOR *fn_1_1A098(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_186F0(vec->data);
        }
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

M752_VECTOR *fn_1_1A12C(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_186F0(vec->data);
        }
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

void fn_1_1A1B8(M752_CAMFIT *fit, M752_CAMERA *cam, M752_FITVIEW *view, M752_VECTOR *targets)
{
    if (fn_1_1A248(fit, cam, targets) > 0) {
        fn_1_1A410(fit, view);
        fn_1_1A5B0(fit);
        fn_1_1A888(fit);
        fn_1_1A95C(fit, view);
        fn_1_1AC6C(fit, cam);
    }
}

/* Collects the targets with a radius, in view space. */
s32 fn_1_1A248(M752_CAMFIT *fit, M752_CAMERA *cam, M752_VECTOR *targets)
{
    s32 num = targets->size;
    s32 i;
    if (num <= 0) {
        return 0;
    }
    C_MTXLookAt(fit->view, &cam->pos, &cam->up, &cam->target);
    fn_1_854C(&fit->pts);
    fit->rad.size = 0;
    fn_1_1B0C4(&fit->pts, num);
    fn_1_1AF90(&fit->rad, num);
    for (i = 0; i < num; i++) {
        M752_FITTARGET *target = ((M752_FITTARGET **)targets->data)[i];
        float radius = target->radius;
        if (!(radius <= 0.0f)) {
            fn_1_7F10(&fit->pts, (HuVecF *)fit->pts.data + fit->pts.size, 1, &target->pos);
            fn_1_12CC(&fit->rad, (u32 *)fit->rad.data + fit->rad.size, 1, (u32 *)&radius);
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

void fn_1_1A410(M752_CAMFIT *fit, M752_FITVIEW *view)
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
void fn_1_1A5B0(M752_CAMFIT *fit)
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

void fn_1_1A888(M752_CAMFIT *fit)
{
    fit->halfW = (fit->maxX - fit->minX) * 0.5f / fit->scaleX;
    fit->halfH = (fit->maxY - fit->minY) * 0.5f / fit->scaleY;
    fit->dist = (fit->halfW > fit->halfH) ? fit->halfW : fit->halfH;
}

/* Widens the bounds to the view's aspect ratio and adds the margins. */
void fn_1_1A95C(M752_CAMFIT *fit, M752_FITVIEW *view)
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
void fn_1_1AC6C(M752_CAMFIT *fit, M752_CAMERA *cam)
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

void fn_1_1AD34(M752_FITVIEW *view)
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
void fn_1_1ADC8(M752_FITVIEW *view, u16 bit)
{
    float fov;
    float near;
    float far;
    Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
    Hu3DCameraPerspectiveSet(bit, 57.29578f * view->fov, near, far, view->w / view->h);
}

/* Reads the fov of a Hu3D camera into the view (in radians). */
void fn_1_1AE40(M752_FITVIEW *view, u16 bit)
{
    float tmp;
    Hu3DCameraPerspectiveGet(bit, &view->fov, &tmp, &tmp);
    view->fov = 0.017453292f * view->fov;
}

void fn_1_1AE98(M752_VECTOR *vec, s32 num, void *value)
{
    if (num) {
        u32 *data;
        u32 n;
        if ((u32)num > 0x3FFFFFFF) {
            fprintf(M752_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_185F0(num * 4);
        if (data == NULL) {
            fprintf(M752_STDERR, "Memory allocation failure");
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
void fn_1_1AF90(M752_VECTOR *vec, u32 num)
{
    M752_VectorReserve(vec, num, 4, 0x3FFFFFFF);
}

void fn_1_1B0C4(M752_VECTOR *vec, u32 num)
{
    M752_VectorReserve(vec, num, sizeof(HuVecF), 0x15555555);
}

static inline void M752_CamFromQuat(M752_CAMERA *cam, HuVecF *pos, Quaternion *rot)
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

void fn_1_1B2E8(M752_CAMERA *cam, M752_CAMQUAT *src)
{
    M752_CamFromQuat(cam, &src->pos, &src->rot);
}

/* from m741DLL lib fn_1_13B9C */
void fn_1_1B388(M752_CAMERA *cam, M752_CAMQUAT *dst)
{
    Mtx m;
    fn_1_19A44(cam, m);
    dst->pos.x = cam->pos.x;
    dst->pos.y = cam->pos.y;
    dst->pos.z = cam->pos.z;
    C_QUATMtx(&dst->rot, m);
}

/* from m741DLL lib fn_1_13C00 */
void fn_1_1B3EC(M752_CAMERA *cam, M752_CAMQUAT *a, M752_CAMQUAT *b, float t)
{
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    C_QUATSlerp(&a->rot, &b->rot, &rot, t);
    PSVECScale(&a->pos, &va, 1.0f - t);
    PSVECScale(&b->pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M752_CamFromQuat(cam, &pos, &rot);
}

/* from m741DLL lib fn_1_13D10 */
void fn_1_1B4FC(M752_CAMERA *cam, M752_CAMERA *a, M752_CAMERA *b, float t)
{
    Mtx m;
    M752_CAMQUAT qa;
    M752_CAMQUAT qb;
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    fn_1_19A44(a, m);
    qa.pos.x = a->pos.x;
    qa.pos.y = a->pos.y;
    qa.pos.z = a->pos.z;
    C_QUATMtx(&qa.rot, m);
    fn_1_19A44(b, m);
    qb.pos.x = b->pos.x;
    qb.pos.y = b->pos.y;
    qb.pos.z = b->pos.z;
    C_QUATMtx(&qb.rot, m);
    C_QUATSlerp(&qa.rot, &qb.rot, &rot, t);
    PSVECScale(&qa.pos, &va, 1.0f - t);
    PSVECScale(&qb.pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M752_CamFromQuat(cam, &pos, &rot);
}

/* from m756DLL lib fn_1_15498 */
extern void *lbl_1_data_10A8[8];
M752_CAMMOTION *fn_1_1B66C(M752_CAMMOTION *cam, u32 dataNum, u16 camBit)
{
    cam->model.id = -1;
    fn_1_21188(&cam->listener, 1002);
    cam->vtbl = lbl_1_data_10A8;
    cam->listener.vtbl = &lbl_1_data_10A8[2];
    cam->motion = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_1B794(cam, camBit);
    fn_1_25620(&cam->model, 0x40000002);
    return cam;
}

/* from m756DLL lib fn_1_15530 */
M752_CAMMOTION *fn_1_1B704(M752_CAMMOTION *cam, s16 del)
{
    if (cam) {
        cam->vtbl = lbl_1_data_10A8;
        cam->listener.vtbl = &lbl_1_data_10A8[2];
        Hu3DMotionKill(cam->motion);
        fn_1_21264(&cam->listener, 0);
        if (cam) {
            fn_1_255D8(&cam->model, -1);
        }
        if (del > 0) {
            fn_1_186F0(cam);
        }
    }
    return cam;
}

/* from m756DLL lib fn_1_155C0 */
void fn_1_1B794(M752_CAMMOTION *cam, u16 camBit)
{
    fn_1_255D8(&cam->model, Hu3DModelCameraCreate(cam->motion, camBit));
    Hu3DCameraMotionStart(cam->model.id, camBit);
    fn_1_259B4(&cam->model, 0);
    fn_1_2677C(&cam->model, 1.0f, 1);
}

/* from m756DLL lib fn_1_1AC6C */
void fn_1_1B820(M752_CAMMOTION *cam, u16 camBit)
{
    if (fn_1_1B8D0(cam)) {
        Hu3DCameraMotionOn(cam->model.id, camBit);
    }
}

/* from m756DLL lib fn_1_156A8 */
void fn_1_1B87C(M752_CAMMOTION *cam)
{
    if (fn_1_1B8D0(cam)) {
        Hu3DCameraMotionOff(cam->model.id);
    }
}

/* from m756DLL lib fn_1_1BCEC */
u8 fn_1_1B8D0(M752_CAMMOTION *cam)
{
    return cam->model.id != -1;
}

/* from m756DLL lib fn_1_15730 */
float fn_1_1B904(M752_CAMMOTION *cam)
{
    float max;
    if (cam->model.id == -1) {
        return 0.0f;
    }
    max = fn_1_266E0(&cam->model);
    return fn_1_265F4(&cam->model) / max;
}

/* from m756DLL lib fn_1_1ADC8 */
void fn_1_1B97C(M752_CAMMOTION *cam)
{
    if (cam->model.id != -1 && fn_1_26924(&cam->model)) {
        fn_1_255D8(&cam->model, -1);
    }
}

/* from m756DLL lib fn_1_15808 */
void fn_1_1B9DC(M752_LISTENER *listener)
{
    fn_1_1B97C((M752_CAMMOTION *)((u8 *)listener - 4));
}

/* from m756DLL lib fn_1_15810 */
M752_CAMMOTION *fn_1_1B9E4(M752_LISTENER *listener, s16 del)
{
    return fn_1_1B704((M752_CAMMOTION *)((u8 *)listener - 4), del);
}

/* from m756DLL lib fn_1_15818 */
M752_MODEL *fn_1_1B9EC(M752_MODEL *model, s16 del)
{
    if (model) {
        fn_1_255D8(model, -1);
        if (del > 0) {
            fn_1_186F0(model);
        }
    }
    return model;
}
/* camera motion vtable: rtti words, then dtor/event entries */
void *lbl_1_data_10A8[8] = { NULL, NULL, NULL, NULL, fn_1_1B9E4, fn_1_1B9DC, fn_1_1B704, fn_1_1B97C };

/* ---- camera_ut1.cpp ---- */


/* ---- chara_motion.cpp ---- */

/* Motion names by the low 16 bits of their data number, for the warning in fn_1_191A8. */

/* Motion id for a data number, loading it the first time it is asked for. */

/* ---- debug.cpp ---- */

void fn_1_1BA44(void) { }

void fn_1_1BA48(void) { }

M752_DEBUGCAM *fn_1_1BA4C(M752_DEBUGCAM *dbg)
{
    dbg->flag7 = 0;
    dbg->flag6 = 0;
    dbg->flag5 = 1;
    fn_1_19B54(&dbg->cam);
    return dbg;
}

void fn_1_1BAB0(M752_DEBUGCAM *dbg, s32 a, s32 b) { }

M752_CAMERA *fn_1_1BAB4(M752_CAMERA *dst, M752_CAMERA *src)
{
    *dst = *src;
    return dst;
}

/* ---- event.cpp: CEventBroadcaster and its std::map / std::set / priority_queue code ---- */

M752_BROADCASTER *lbl_1_bss_F0;
void *lbl_1_bss_24;

/* CEventReceiver vtables: slot 3 is OnEvent, pure in the base. */
void *lbl_1_data_1100[4] = { NULL, NULL, fn_1_1C8E8, NULL };
extern void *lbl_1_data_1110[];

#define M752_SET_END(set) ((M752_TREENODE *)&(set)->root)
#define M752_SET_PARENT(node, parent) ((node)->parentColor = (u32)(parent) | ((node)->parentColor & 1))

static inline M752_TREENODE *M752_TreeMin(M752_TREENODE *node)
{
    while (node->left) {
        node = node->left;
    }
    return node;
}

/* In-order successor; the header (end) follows the last node. */
static inline M752_TREENODE *M752_TreeNext(M752_TREENODE *node)
{
    M752_TREENODE *parent;
    if (node->right) {
        return M752_TreeMin(node->right);
    }
    while (node != (parent = M752_TREE_PARENT(node))->left) {
        node = parent;
    }
    return parent;
}

/* Links a new node under parent and rebalances. */
static inline void M752_TreeLink(u32 *size, M752_TREENODE **rootp, M752_TREENODE **leftmostp, M752_TREENODE *parent, u8 left,
    u8 leftmost, M752_TREENODE *node)
{
    node->right = NULL;
    node->left = NULL;
    M752_SET_PARENT(node, parent);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    (*size)++;
    fn_1_17C70(node, *rootp);
    if (leftmost) {
        *leftmostp = node;
    }
}

static inline void M752_BroadcasterInit(M752_BROADCASTER *bc)
{
    u8 comp;
    u8 alloc;
    u8 qcomp;
    M752_VECTOR empty;
    fn_1_1DC30(&bc->channels, &comp, &alloc);
    empty.cap = 0;
    empty.size = 0;
    empty.data = NULL;
    fn_1_20BA0(&bc->queue, &qcomp, &empty);
    fn_1_2011C(&empty, 0);
    lbl_1_bss_F0 = bc;
    bc->frame = 0;
    bc->time = 0.0f;
}

M752_BROADCASTER *fn_1_1BB14(M752_BROADCASTER *bc)
{
    M752_BroadcasterInit(bc);
    return bc;
}

M752_EVQUEUE *fn_1_1BBCC(M752_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue && queue) {
            fn_1_2011C(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_186F0(queue);
        }
    }
    return queue;
}

M752_EVQUEUE *fn_1_1BC34(M752_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue) {
            fn_1_2011C(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_186F0(queue);
        }
    }
    return queue;
}

M752_VECTOR *fn_1_1BC94(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_2011C(vec, 0);
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

M752_TREE *fn_1_1BCEC(M752_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1D2FC(map, (M752_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_186F0(map);
        }
    }
    return map;
}

static inline void M752_BroadcasterKill(M752_BROADCASTER *bc)
{
    lbl_1_bss_F0 = NULL;
    if (&bc->queue && &bc->queue && &bc->queue) {
        fn_1_2011C(&bc->queue.events, 0);
    }
    if (bc && bc && bc->channels.root) {
        fn_1_1D2FC(&bc->channels, (M752_CHNODE *)bc->channels.root);
    }
}

M752_BROADCASTER *fn_1_1BD70(M752_BROADCASTER *bc, s16 del)
{
    if (bc) {
        M752_BroadcasterKill(bc);
        if (del > 0) {
            fn_1_186F0(bc);
        }
    }
    return bc;
}

/* Subscribes value to channel ch, adding the channel the first time. */
void fn_1_1BE3C(M752_TREE *map, s32 ch, void *value)
{
    M752_INSRESULT result;
    M752_CHNODE *it;
    fn_1_1D138(&it, map, &ch);
    if (it == (M752_CHNODE *)M752_TREE_END(map)) {
        M752_SET set;
        M752_CHPAIR pair;
        M752_CHPAIR copy;
        M752_INSRESULT ins;
        u8 comp;
        u8 alloc;
        fn_1_1E310(&set, &comp, &alloc);
        fn_1_1FD6C(&pair, ch, &set);
        copy.ch = pair.ch;
        fn_1_1E20C(&copy.set, &pair.set);
        fn_1_1DADC(&ins, map, &copy);
        it = ins.node;
        if (copy.set.root) {
            fn_1_1DC70(&copy.set, copy.set.root);
        }
        if (pair.set.root) {
            fn_1_1DC70(&pair.set, pair.set.root);
        }
        if (set.root) {
            fn_1_1DC70(&set, set.root);
        }
    }
    fn_1_1E0D0(&result, &it->set, &value);
}

M752_CHPAIR *fn_1_1BFE8(M752_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_1DC70(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_186F0(pair);
        }
    }
    return pair;
}

M752_CHPAIR *fn_1_1C07C(M752_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_1DC70(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_186F0(pair);
        }
    }
    return pair;
}

/* Unsubscribes value from every channel. */
void fn_1_1C110(M752_TREE *map, void *value)
{
    M752_TREENODE *it = map->leftmost;
    M752_TREENODE *end = M752_TREE_END(map);
    while (it != end) {
        fn_1_1D09C(&((M752_CHNODE *)it)->set, &value);
        fn_1_1D244(&it);
    }
}

void *fn_1_1C1A0(void *owner)
{
    M752_BROADCASTER *bc;
    lbl_1_bss_24 = owner;
    bc = fn_1_185F0(sizeof(M752_BROADCASTER));
    if (bc) {
        M752_BroadcasterInit(bc);
    }
    return owner;
}

void *fn_1_1C274(void *owner, s16 del)
{
    if (owner) {
        M752_BROADCASTER *bc = lbl_1_bss_F0;
        if (bc) {
            M752_BroadcasterKill(bc);
            fn_1_186F0(bc);
        }
        if (owner) {
            lbl_1_bss_24 = NULL;
        }
        if (del > 0) {
            fn_1_186F0(owner);
        }
    }
    return owner;
}

/* Advances the clock one frame and delivers the queued messages that are due. */
void fn_1_1C378(void)
{
    M752_BROADCASTER *bc = lbl_1_bss_F0;
    float time;
    if (bc) {
        bc->frame++;
        time = fn_1_1FEFC(bc->frame);
        bc->time = time;
        while (bc->queue.events.size) {
            M752_EVENT *event = bc->queue.events.data;
            if (event->time > time) {
                break;
            }
            fn_1_1C448(bc, (M752_EVMSG *)event);
            fn_1_20A88(&bc->queue);
        }
    }
}

static inline void M752_Dispatch(M752_BROADCASTER *bc, M752_EVMSG *msg)
{
    M752_CHNODE *it;
    fn_1_1D138(&it, &bc->channels, &msg->ch);
    if (it != (M752_CHNODE *)M752_TREE_END(&bc->channels) && it->set.size) {
        M752_EVFUNC func;
        M752_TREENODE *node;
        M752_TREENODE *end = M752_SET_END(&it->set);
        func.func = fn_1_1C610;
        func.msg = msg;
        for (node = it->set.leftmost; node != end; fn_1_1D244(&node)) {
            func.func((M752_EVRECV *)node->key, func.msg);
        }
    }
    else {
        printf("CEventBroadcaster::WARNING\nlistener not found in ch.%d\n", msg->ch);
    }
}

void fn_1_1C448(M752_BROADCASTER *bc, M752_EVMSG *msg)
{
    M752_Dispatch(bc, msg);
}

u8 fn_1_1C610(M752_EVRECV *recv, M752_EVMSG *msg)
{
    ((void (*)(M752_EVRECV *, M752_EVMSG *))recv->vtbl[3])(recv, msg);
    return 0;
}

static inline void M752_Send(M752_EVMSG *msg, float delay)
{
    M752_BROADCASTER *bc = lbl_1_bss_F0;
    if (bc) {
        if (delay > 0.0f) {
            M752_EVENT event;
            float time = bc->time + delay;
            event.ch = msg->ch;
            event.p1 = msg->p1;
            event.p2 = msg->p2;
            event.time = time;
            fn_1_20B0C(&bc->queue, &event);
        }
        else {
            M752_Dispatch(bc, msg);
        }
    }
}

void fn_1_1C650(M752_EVMSG *msg, float delay)
{
    M752_Send(msg, delay);
}

/* CEventReceiver ctor and dtor. */
M752_EVRECV *fn_1_1C8CC(M752_EVRECV *recv)
{
    recv->vtbl = lbl_1_data_1110;
    recv->vtbl = lbl_1_data_1100;
    return recv;
}

M752_EVRECV *fn_1_1C8E8(M752_EVRECV *recv, s16 del)
{
    if (recv) {
        M752_BROADCASTER *bc;
        recv->vtbl = lbl_1_data_1100;
        bc = lbl_1_bss_F0;
        if (bc) {
            fn_1_1C110(&bc->channels, recv);
        }
        if (recv) {
            recv->vtbl = lbl_1_data_1110;
        }
        if (del > 0) {
            fn_1_186F0(recv);
        }
    }
    return recv;
}

void fn_1_1C9D4(M752_EVRECV *recv, s32 ch)
{
    fn_1_1BE3C(&lbl_1_bss_F0->channels, ch, recv);
}

void fn_1_1CA28(s32 ch, s32 p1, s32 p2, float delay)
{
    M752_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = p2;
    M752_Send(&msg, delay);
}

void fn_1_1CCEC(s32 ch, s32 p1, float delay)
{
    M752_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = 0;
    M752_Send(&msg, delay);
}

M752_TREE *fn_1_1CFA4(M752_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1D2FC(map, (M752_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_186F0(map);
        }
    }
    return map;
}

M752_SET *fn_1_1D020(M752_SET *set, s16 del)
{
    if (set) {
        if (set->root) {
            fn_1_1DC70(set, set->root);
        }
        if (del > 0) {
            fn_1_186F0(set);
        }
    }
    return set;
}

/* set::erase(value): 1 if it was there. */
u8 fn_1_1D09C(M752_SET *set, void **value)
{
    M752_TREENODE *it;
    fn_1_1E350(&it, set, value);
    if (it == M752_SET_END(set)) {
        return 0;
    }
    fn_1_1EE50(set, &it);
    return 1;
}

/* map::find (signed keys). */
void fn_1_1D138(M752_CHNODE **result, M752_TREE *map, s32 *ch)
{
    M752_CHNODE *node = (M752_CHNODE *)map->root;
    M752_CHNODE *lower = (M752_CHNODE *)M752_TREE_END(map);
    while (node) {
        if (!(node->ch < *ch)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == (M752_CHNODE *)M752_TREE_END(map) || *ch < lower->ch) {
        *result = (M752_CHNODE *)M752_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* iterator++ */
void fn_1_1D244(M752_TREENODE **it)
{
    *it = M752_TreeNext(*it);
}

/* Destroys a channel subtree with its listener sets. */
void fn_1_1D2FC(M752_TREE *map, M752_CHNODE *node)
{
    if (node->left) {
        fn_1_1D2FC(map, node->left);
    }
    if (node->right) {
        fn_1_1D2FC(map, node->right);
    }
    fn_1_1BFE8((M752_CHPAIR *)&node->ch, -1);
    fn_1_186F0(node);
}

void *fn_1_1DAC4(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1DACC(void *tree)
{
    return tree;
}

void *fn_1_1DAD0(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1DAD8(void *tree)
{
    return tree;
}

/* map::insert(pair) */
void fn_1_1DADC(M752_INSRESULT *result, M752_TREE *map, void *pair)
{
    M752_CHPAIR *value = pair;
    M752_CHNODE *found = NULL;
    M752_CHNODE *parent = (M752_CHNODE *)M752_TREE_END(map);
    M752_CHNODE *node = (M752_CHNODE *)map->root;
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
        result->node = fn_1_1E438(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void *fn_1_1DC30(M752_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M752_TREE_END(map);
    return map;
}

void fn_1_1DC70(M752_SET *set, M752_TREENODE *node)
{
    if (node->left) {
        fn_1_1DC70(set, node->left);
    }
    if (node->right) {
        fn_1_1DC70(set, node->right);
    }
    fn_1_186F0(node);
}

/* set::insert(value) */
void fn_1_1E0D0(M752_INSRESULT *result, M752_SET *set, void **value)
{
    M752_TREENODE *found = NULL;
    M752_TREENODE *parent = M752_SET_END(set);
    M752_TREENODE *node = set->root;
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
        result->node = fn_1_1E578(set, parent, left, leftmost, value);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

/* set copy constructor */
M752_SET *fn_1_1E20C(M752_SET *dst, M752_SET *src)
{
    dst->size = src->size;
    dst->root = src->root;
    dst->leftmost = src->leftmost;
    if (src->root) {
        dst->root = fn_1_1E6C4(dst, src->root);
        M752_SET_PARENT(dst->root, M752_SET_END(dst));
        dst->leftmost = M752_TreeMin(dst->root);
    }
    else {
        dst->leftmost = M752_SET_END(dst);
    }
    return dst;
}

void *fn_1_1E310(M752_SET *set, u8 *comp, u8 *alloc)
{
    set->size = 0;
    set->root = NULL;
    set->leftmost = M752_SET_END(set);
    return set;
}

/* set::find */
void fn_1_1E350(M752_TREENODE **result, M752_SET *set, void **value)
{
    M752_TREENODE *node = set->root;
    M752_TREENODE *lower = M752_SET_END(set);
    while (node) {
        if (!(node->key < (u32)*value)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M752_SET_END(set) || (u32)*value < lower->key) {
        *result = M752_SET_END(set);
    }
    else {
        *result = lower;
    }
}

M752_CHNODE *fn_1_1E438(M752_TREE *map, M752_CHNODE *parent, u8 left, u8 leftmost, void *pair)
{
    M752_CHNODE *node;
    if (map->size > (u32)-2) {
        fprintf(M752_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_185F0(sizeof(M752_CHNODE));
    if (node == NULL) {
        fprintf(M752_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    fn_1_1FFA8(&map->root, (M752_CHPAIR *)&node->ch, pair);
    M752_TreeLink(&map->size, &map->root, &map->leftmost, (M752_TREENODE *)parent, left, leftmost, (M752_TREENODE *)node);
    return node;
}

M752_TREENODE *fn_1_1E578(M752_SET *set, M752_TREENODE *parent, u8 left, u8 leftmost, void **value)
{
    M752_TREENODE *node;
    if (set->size > (u32)-2) {
        fprintf(M752_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_185F0(0x10);
    if (node == NULL) {
        fprintf(M752_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = (u32)*value;
    }
    M752_TreeLink(&set->size, &set->root, &set->leftmost, parent, left, leftmost, node);
    return node;
}

/* Copies a listener subtree. */
M752_TREENODE *fn_1_1E6C4(M752_SET *set, M752_TREENODE *src)
{
    M752_TREENODE *node = fn_1_185F0(0x10);
    if (node == NULL) {
        fprintf(M752_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    node->right = NULL;
    node->left = NULL;
    node->key = src->key;
    node->parentColor = (node->parentColor & ~1) | (src->parentColor & 1);
    if (src->left) {
        node->left = fn_1_1E6C4(set, src->left);
        M752_SET_PARENT(node->left, node);
    }
    if (src->right) {
        node->right = fn_1_1E6C4(set, src->right);
        M752_SET_PARENT(node->right, node);
    }
    return node;
}

void fn_1_1EDB4(u32 *parentColor, u8 red)
{
    if (red) {
        *parentColor |= 1;
    }
    else {
        *parentColor &= ~1;
    }
}

void fn_1_1EDE0(M752_TREENODE *node, u8 red)
{
    if (red) {
        node->parentColor |= 1;
    }
    else {
        node->parentColor &= ~1;
    }
}

u8 fn_1_1EE0C(M752_TREENODE *node)
{
    return (node->parentColor & 1) != 0;
}

void fn_1_1EE3C(u32 *parentColor, M752_TREENODE *parent)
{
    *parentColor = (u32)parent | (*parentColor & 1);
}

/* set::erase(iterator) */
void fn_1_1EE50(M752_SET *set, M752_TREENODE **it)
{
    M752_TREENODE *node = *it;
    if (*it == set->leftmost) {
        *it = M752_TreeNext(*it);
        set->leftmost = *it;
    }
    fn_1_1EF8C(node, set->root);
    fn_1_186F0(node);
    set->size--;
}

/* Unlinks z from the tree whose root is given and restores the red-black rules. */
void fn_1_1EF8C(M752_TREENODE *z, M752_TREENODE *root)
{
    M752_TREENODE *y = z;
    M752_TREENODE *x;
    M752_TREENODE *xParent;
    M752_TREENODE *w;
    M752_TREENODE *zParent;
    u32 color;

    if (y->left == NULL) {
        x = y->right;
    }
    else if (y->right == NULL) {
        x = y->left;
    }
    else {
        y = M752_TreeMin(y->right);
        x = y->right;
    }
    zParent = M752_TREE_PARENT(z);
    if (y != z) {
        M752_SET_PARENT(z->left, y);
        y->left = z->left;
        if (y != z->right) {
            xParent = M752_TREE_PARENT(y);
            if (x) {
                M752_SET_PARENT(x, xParent);
            }
            xParent->left = x;
            y->right = z->right;
            M752_SET_PARENT(z->right, y);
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
            M752_SET_PARENT(x, xParent);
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
    if (M752_TREE_RED(z)) {
        return;
    }
    while (x != root && (x == NULL || !M752_TREE_RED(x))) {
        if (x == xParent->left) {
            w = xParent->right;
            if (M752_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_18178(xParent, &root);
                w = xParent->right;
            }
            if ((w->left == NULL || !M752_TREE_RED(w->left)) && (w->right == NULL || !M752_TREE_RED(w->right))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M752_TREE_PARENT(xParent);
            }
            else {
                if (w->right == NULL || !M752_TREE_RED(w->right)) {
                    if (w->left) {
                        w->left->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_180B0(w, &root);
                    w = xParent->right;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->right) {
                    w->right->parentColor &= ~1;
                }
                fn_1_18178(xParent, &root);
                break;
            }
        }
        else {
            w = xParent->left;
            if (M752_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_180B0(xParent, &root);
                w = xParent->left;
            }
            if ((w->right == NULL || !M752_TREE_RED(w->right)) && (w->left == NULL || !M752_TREE_RED(w->left))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M752_TREE_PARENT(xParent);
            }
            else {
                if (w->left == NULL || !M752_TREE_RED(w->left)) {
                    if (w->right) {
                        w->right->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_18178(w, &root);
                    w = xParent->left;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->left) {
                    w->left->parentColor &= ~1;
                }
                fn_1_180B0(xParent, &root);
                break;
            }
        }
    }
    if (x) {
        x->parentColor &= ~1;
    }
}

void *fn_1_1FD6C(void *pair, s32 ch, M752_SET *set)
{
    M752_CHPAIR *p = pair;
    p->ch = ch;
    fn_1_1E20C(&p->set, set);
    return p;
}

M752_SET *fn_1_1FDC4(M752_SET *set, s16 del)
{
    if (set) {
        if (set && set->root) {
            fn_1_1DC70(set, set->root);
        }
        if (del > 0) {
            fn_1_186F0(set);
        }
    }
    return set;
}

void *fn_1_1FE48(void *owner, s16 del)
{
    if (owner) {
        lbl_1_bss_24 = NULL;
        if (del > 0) {
            fn_1_186F0(owner);
        }
    }
    return owner;
}

/* from m781DLL lib fn_1_19C24 */
M752_EVRECV *fn_1_1FEA4(M752_EVRECV *recv, s16 del)
{
    if (recv) {
        recv->vtbl = lbl_1_data_1110;
        if (del > 0) {
            fn_1_186F0(recv);
        }
    }
    return recv;
}


/* Frames to seconds. */
float fn_1_1FEFC(float frames)
{
    return 0.016666666666666666 * frames;
}

void fn_1_1FF14(void *alloc) { }
void fn_1_1FF18(void *alloc) { }
void fn_1_1FF1C(void *alloc) { }
void fn_1_1FF20(void *alloc) { }
void fn_1_1FF24(void *alloc) { }

void fn_1_1FF28(void *alloc, void *ptr)
{
    fn_1_186F0(ptr);
}

void fn_1_1FF50(void *alloc) { }

void fn_1_1FF54(void *alloc, void *ptr)
{
    fn_1_186F0(ptr);
}

void fn_1_1FF7C(void *alloc, void *pair)
{
    fn_1_1BFE8(pair, -1);
}

void fn_1_1FFA8(void *alloc, M752_CHPAIR *dst, M752_CHPAIR *src)
{
    if (dst) {
        fn_1_1FFFC(dst, src);
    }
}

void *fn_1_1FFFC(M752_CHPAIR *dst, M752_CHPAIR *src)
{
    dst->ch = src->ch;
    fn_1_20048(&dst->set, &src->set);
    return dst;
}

M752_SET *fn_1_20048(M752_SET *dst, M752_SET *src)
{
    fn_1_1E20C(dst, src);
    return dst;
}

void fn_1_20084(void *alloc, u32 *ptr, u32 *value)
{
    if (ptr) {
        *ptr = *value;
    }
}

void *fn_1_200B8(void *alloc, u32 num)
{
    void *ptr = fn_1_185F0(num * 16);
    if (ptr == NULL) {
        fprintf(M752_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    return ptr;
}

void *fn_1_2011C(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_201A8(vec);
        if (vec->data) {
            fn_1_186F0(vec->data);
        }
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

void fn_1_201A8(M752_VECTOR *vec)
{
    vec->size = 0;
}

/* vector::assign(first, last) into an empty vector */
void fn_1_20204(M752_VECTOR *vec, M752_EVENT *first, M752_EVENT *last, u8 *alloc)
{
    u32 num = last - first;
    if (num) {
        M752_EVENT *data;
        u32 i;
        if (num > 0x0FFFFFFF) {
            fprintf(M752_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_185F0(num * sizeof(M752_EVENT));
        if (data == NULL) {
            fprintf(M752_STDERR, "Memory allocation failure");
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

void fn_1_20384(M752_VECTOR *vec, M752_EVENT *pos, s32 num, M752_EVENT *value)
{
    M752_VectorInsert(vec, pos, num, value, sizeof(M752_EVENT), 0x0FFFFFFF);
}

/* priority_queue::pop */
void fn_1_20A88(M752_EVQUEUE *queue)
{
    u8 comp = queue->comp;
    M752_EVENT *data = queue->events.data;
    fn_1_20DAC(data, data + queue->events.size, &comp);
    queue->events.size--;
}

/* priority_queue::push */
void fn_1_20B0C(M752_EVQUEUE *queue, M752_EVENT *event)
{
    u8 comp;
    M752_EVENT *data;
    fn_1_20384(&queue->events, (M752_EVENT *)queue->events.data + queue->events.size, 1, event);
    comp = queue->comp;
    data = queue->events.data;
    fn_1_20C84(data, data + queue->events.size, &comp);
}

M752_EVQUEUE *fn_1_20BA0(M752_EVQUEUE *queue, u8 *comp, M752_VECTOR *src)
{
    u8 alloc;
    u8 heapComp;
    M752_EVENT *data;
    queue->events.cap = 0;
    queue->events.size = 0;
    queue->events.data = NULL;
    data = src->data;
    fn_1_20204(&queue->events, data, data + src->size, &alloc);
    queue->comp = *comp;
    heapComp = queue->comp;
    data = queue->events.data;
    fn_1_20ED0(data, data + queue->events.size, &heapComp);
    return queue;
}

/* push_heap: the earliest time on top. */
void fn_1_20C84(M752_EVENT *first, M752_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 hole;
    s32 parent;
    M752_EVENT value;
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
void fn_1_20DAC(M752_EVENT *first, M752_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    M752_EVENT value;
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
        fn_1_21058(first, num, 0, &value, comp);
    }
}

/* make_heap */
void fn_1_20ED0(M752_EVENT *first, M752_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 parent;
    if (num < 2) {
        return;
    }
    for (parent = (num - 2) / 2;; parent--) {
        s32 child = 2 * parent + 2;
        M752_EVENT value;
        if (child == num || first[child].time > first[child - 1].time) {
            child--;
        }
        if (first[parent].time > first[child].time) {
            value = first[parent];
            first[parent] = first[child];
            fn_1_21058(first, num, child, &value, comp);
        }
        if (parent == 0) {
            break;
        }
    }
}

/* Sifts value down from hole. */
void fn_1_21058(M752_EVENT *first, s32 len, s32 hole, M752_EVENT *value, u8 *comp)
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

M752_GOBJMAN *lbl_1_bss_18;

void *lbl_1_data_1190[4] = { NULL, NULL, fn_1_21264, NULL };

void *fn_1_21144(void *a, void *b)
{
    return b;
}

void fn_1_2114C(char *msg)
{
    fprintf(M752_STDERR, msg);
    fn_800F6464();
}

/* ---- Event dispatcher: a receiver that passes each event on to the handlers registered for
 * its first parameter (a std::multimap<s32, handler *>). Not in m702. ---- */

/* Deletes node and everything below it. */

/* insert (equal keys allowed) */

/* CEventListener: a list node in the game object manager under its event id. */
M752_LISTENER *fn_1_21188(M752_LISTENER *obj, s32 eventId)
{
    fn_1_23828(&obj->node);
    obj->vtbl = lbl_1_data_1190;
    obj->eventId = eventId;
    fn_1_2160C(lbl_1_bss_18, obj);
    return obj;
}

M752_LISTENER *fn_1_2120C(M752_LISTENER *obj, s16 del)
{
    if (obj) {
        fn_1_23834(&obj->node, 0);
        if (del > 0) {
            fn_1_186F0(obj);
        }
    }
    return obj;
}

M752_LISTENER *fn_1_21264(M752_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_1190;
        if (obj) {
            fn_1_23834(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_186F0(obj);
        }
    }
    return obj;
}

M752_GOBJMAN *fn_1_212D0(M752_GOBJMAN *man)
{
    u8 comp[6];
    lbl_1_bss_18 = man;
    fn_1_22AC4(&man->lists, &comp[4], &comp[5]);
    fn_1_230C4(&man->pre, &comp[2], &comp[3]);
    fn_1_230C4(&man->post, &comp[0], &comp[1]);
    return man;
}

M752_TREE *fn_1_2135C(M752_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_22B04(map, map->root);
        }
        if (del > 0) {
            fn_1_186F0(map);
        }
    }
    return map;
}

/* Deletes every object still registered, then the lists and the hooks. */
M752_GOBJMAN *fn_1_213E0(M752_GOBJMAN *man, s16 del)
{
    if (man) {
        M752_TREENODE *it = man->lists.leftmost;
        M752_TREENODE *end = M752_TREE_END(&man->lists);
        while (it != end) {
            M752_LINKNODE *head = it->value;
            M752_LINKNODE *head2;
            while (!(head->next == head && head->next == head->prev)) {
                M752_LISTENER *obj = (M752_LISTENER *)head->prev;
                if (obj) {
                    ((void *(*)(M752_LISTENER *, s16))obj->vtbl[2])(obj, 1);
                }
            }
            head2 = it->value;
            if (head2) {
                fn_1_23834(head2, 0);
                fn_1_186F0(head2);
            }
            fn_1_1D244(&it);
        }
        if (&man->post && &man->post && man->post.root) {
            fn_1_22B04(&man->post, man->post.root);
        }
        if (&man->pre && &man->pre && man->pre.root) {
            fn_1_22B04(&man->pre, man->pre.root);
        }
        if (man && man && man->lists.root) {
            fn_1_22504(&man->lists, man->lists.root);
        }
        if (man) {
            lbl_1_bss_18 = NULL;
        }
        if (del > 0) {
            fn_1_186F0(man);
        }
    }
    return man;
}

/* Adds obj to the list of its event id, making the list the first time. */
void fn_1_2160C(M752_GOBJMAN *man, M752_LISTENER *obj)
{
    M752_TREENODE *it;
    s32 id = obj->eventId;
    fn_1_22080(&it, &man->lists, &id);
    if (it == M752_TREE_END(&man->lists)) {
        M752_LINKNODE *head = fn_1_185F0(sizeof(M752_LINKNODE));
        M752_TREEPAIR pair;
        M752_INSRESULT result;
        if (head) {
            fn_1_23828(head);
        }
        pair.key = obj->eventId;
        pair.value = head;
        fn_1_22970(&result, &man->lists, &pair);
        it = result.node;
    }
    fn_1_238EC(&obj->node, it->value);
}

void fn_1_216F4(M752_LINKNODE *node)
{
    M752_LISTENER *obj = (M752_LISTENER *)node;
    ((void (*)(M752_LISTENER *))obj->vtbl[3])(obj);
}

/* Runs one event id: its pre hook, every object's update, its post hook. */
void fn_1_21728(M752_GOBJMAN *man, M752_TREEPAIR *pair)
{
    s32 id = pair->key;
    M752_TREENODE *it;
    if (fn_1_21CE0(id)) {
        fn_1_223F8(&it, &man->pre, &id);
        if (it != M752_TREE_END(&man->pre)) {
            ((void (*)(void))fn_1_2218C(&man->pre, &id)->value)();
        }
        fn_1_2356C(pair->value, fn_1_216F4);
        fn_1_223F8(&it, &man->post, &id);
        if (it != M752_TREE_END(&man->post)) {
            ((void (*)(void))fn_1_2218C(&man->post, &id)->value)();
        }
    }
}

/* Runs every event id in order. */
void fn_1_21894(void)
{
    M752_GOBJMAN *man = lbl_1_bss_18;
    M752_TREENODE *it = man->lists.leftmost;
    M752_TREENODE *end = M752_TREE_END(&man->lists);
    while (it != end) {
        fn_1_21728(man, (M752_TREEPAIR *)&it->key);
        fn_1_1D244(&it);
    }
}

static inline void M752_HookSet(M752_TREE *map, s32 id, void (*func)(void))
{
    if (func == NULL) {
        fn_1_222B4(map, &id);
    }
    else {
        M752_TREENODE *it;
        fn_1_223F8(&it, map, &id);
        if (it == M752_TREE_END(map)) {
            M752_TREEPAIR pair;
            M752_INSRESULT result;
            pair.key = id;
            pair.value = func;
            fn_1_22F70(&result, map, &pair);
        }
        else {
            fn_1_2218C(map, &id)->value = func;
        }
    }
}

void fn_1_21A44(s32 id, void (*func)(void))
{
    M752_HookSet(&lbl_1_bss_18->pre, id, func);
}

void fn_1_21B4C(s32 id, void (*func)(void))
{
    M752_HookSet(&lbl_1_bss_18->post, id, func);
}

static inline M752_LINKNODE *M752_ListGet(s32 id)
{
    M752_GOBJMAN *man = lbl_1_bss_18;
    M752_TREENODE *it;
    fn_1_22080(&it, &man->lists, &id);
    if (it == M752_TREE_END(&man->lists)) {
        return NULL;
    }
    return it->value;
}

M752_LINKNODE *fn_1_21C54(s32 id)
{
    return M752_ListGet(id);
}

/* Number of objects with the event id. */
s32 fn_1_21CE0(s32 id)
{
    M752_LINKNODE *head = M752_ListGet(id);
    M752_LINKNODE *node;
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
void fn_1_21DD4(s32 id, M752_VECTOR *out)
{
    M752_LINKNODE *head;
    M752_LINKNODE *node;
    out->size = 0;
    head = M752_ListGet(id);
    if (head) {
        for (node = head->next; node != head; node = node->next) {
            fn_1_12CC(out, (u32 *)out->data + out->size, 1, (u32 *)&node);
        }
    }
}

M752_TREE *fn_1_21F04(M752_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_22B04(map, map->root);
        }
        if (del > 0) {
            fn_1_186F0(map);
        }
    }
    return map;
}

M752_TREE *fn_1_21F80(M752_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_22504(map, map->root);
        }
        if (del > 0) {
            fn_1_186F0(map);
        }
    }
    return map;
}

M752_TREE *fn_1_22004(M752_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_22504(map, map->root);
        }
        if (del > 0) {
            fn_1_186F0(map);
        }
    }
    return map;
}

/* map<s32, ...>::find */
static inline void M752_MapFindS32(M752_TREENODE **result, M752_TREE *map, s32 *key)
{
    M752_TREENODE *node = map->root;
    M752_TREENODE *lower = M752_TREE_END(map);
    while (node) {
        if (!((s32)node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M752_TREE_END(map) || *key < (s32)lower->key) {
        *result = M752_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* map<s32, ...>::insert: the parent for a new key, or the node holding it. */
static inline M752_TREENODE *M752_MapInsertPosS32(M752_TREE *map, s32 key, M752_TREENODE **parentp, u8 *leftp, u8 *leftmostp)
{
    M752_TREENODE *found = NULL;
    M752_TREENODE *parent = M752_TREE_END(map);
    M752_TREENODE *node = map->root;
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

void fn_1_22080(M752_TREENODE **result, M752_TREE *map, s32 *key)
{
    M752_MapFindS32(result, map, key);
}

/* operator[] */
M752_TREEPAIR *fn_1_2218C(M752_TREE *map, s32 *key)
{
    M752_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M752_TREENODE *found = M752_MapInsertPosS32(map, *key, &parent, &left, &leftmost);
    if (found == NULL) {
        M752_TREEPAIR pair;
        pair.key = *key;
        pair.value = NULL;
        return (M752_TREEPAIR *)&fn_1_2326C(map, parent, left, leftmost, &pair)->key;
    }
    return (M752_TREEPAIR *)&found->key;
}

/* erase(key) */
u8 fn_1_222B4(M752_TREE *map, s32 *key)
{
    M752_TREENODE *it;
    M752_MapFindS32(&it, map, key);
    if (it == M752_TREE_END(map)) {
        return 0;
    }
    fn_1_233D4(map, &it);
    return 1;
}

void fn_1_223F8(M752_TREENODE **result, M752_TREE *map, s32 *key)
{
    M752_MapFindS32(result, map, key);
}

void fn_1_22504(M752_TREE *map, M752_TREENODE *node)
{
    if (node->left) {
        fn_1_22504(map, node->left);
    }
    if (node->right) {
        fn_1_22504(map, node->right);
    }
    fn_1_186F0(node);
}

void *fn_1_22964(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_2296C(void *tree)
{
    return tree;
}

void fn_1_22970(M752_INSRESULT *result, M752_TREE *map, M752_TREEPAIR *pair)
{
    M752_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M752_TREENODE *found = M752_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_23104(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_22AC4(M752_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M752_TREE_END(map);
}

void fn_1_22B04(M752_TREE *map, M752_TREENODE *node)
{
    if (node->left) {
        fn_1_22B04(map, node->left);
    }
    if (node->right) {
        fn_1_22B04(map, node->right);
    }
    fn_1_186F0(node);
}

void *fn_1_22F64(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_22F6C(void *tree)
{
    return tree;
}

void fn_1_22F70(M752_INSRESULT *result, M752_TREE *map, M752_TREEPAIR *pair)
{
    M752_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M752_TREENODE *found = M752_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_2326C(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_230C4(M752_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M752_TREE_END(map);
}

static inline M752_TREENODE *M752_MapNodeNew(M752_TREE *map, M752_TREENODE *parent, u8 left, u8 leftmost, M752_TREEPAIR *pair)
{
    M752_TREENODE *node;
    if (map->size > (u32)-2) {
        fprintf(M752_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_185F0(sizeof(M752_TREENODE));
    if (node == NULL) {
        fprintf(M752_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M752_TreeLink(&map->size, &map->root, &map->leftmost, parent, left, leftmost, node);
    return node;
}

M752_TREENODE *fn_1_23104(M752_TREE *map, M752_TREENODE *parent, u8 left, u8 leftmost, M752_TREEPAIR *pair)
{
    return M752_MapNodeNew(map, parent, left, leftmost, pair);
}

M752_TREENODE *fn_1_2326C(M752_TREE *map, M752_TREENODE *parent, u8 left, u8 leftmost, M752_TREEPAIR *pair)
{
    return M752_MapNodeNew(map, parent, left, leftmost, pair);
}

/* erase(iterator) */
void fn_1_233D4(M752_TREE *map, M752_TREENODE **it)
{
    M752_TREENODE *node = *it;
    if (*it == map->leftmost) {
        *it = M752_TreeNext(*it);
        map->leftmost = *it;
    }
    fn_1_1EF8C(node, map->root);
    fn_1_186F0(node);
    map->size--;
}

void *fn_1_23510(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_18 = NULL;
        if (del > 0) {
            fn_1_186F0(obj);
        }
    }
    return obj;
}

/* Calls func on every node; each node is moved back to the list first, so func may unlink it. */
void fn_1_2356C(M752_LINKNODE *list, void (*func)(M752_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M752_LINKNODE tmp;
        fn_1_23828(&tmp);
        fn_1_2391C(list, &tmp);
        while (!(tmp.next == &tmp && tmp.next == tmp.prev)) {
            M752_LINKNODE *node = tmp.next;
            fn_1_23898(node);
            fn_1_238EC(node, list);
            func(node);
        }
        fn_1_23834(&tmp, 0);
    }
}

M752_LINKNODE *fn_1_2365C(M752_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_23834(node, 0);
        if (del > 0) {
            fn_1_186F0(node);
        }
    }
    return node;
}

void fn_1_236B4(void *alloc) { }
void fn_1_236B8(void *alloc) { }
void fn_1_236BC(void *alloc) { }
void fn_1_236C0(void *alloc) { }

void fn_1_236C4(void *alloc, void *ptr)
{
    fn_1_186F0(ptr);
}

void fn_1_236EC(void *alloc) { }

void fn_1_236F0(void *alloc, void *ptr)
{
    fn_1_186F0(ptr);
}

void fn_1_23718(void *alloc) { }

M752_HOOKOBJ *fn_1_23770(M752_HOOKOBJ *obj, s16 del);
void *lbl_1_data_1208[4] = { NULL, NULL, fn_1_23770, NULL };

/* from m777DLL/lib:fn_1_1AAE0 */
M752_HOOKOBJ *fn_1_2371C(M752_HOOKOBJ *obj)
{
    fn_1_25258(&obj->model, fn_1_237E4);
    obj->vtbl = lbl_1_data_1208;
    fn_1_25B60(&obj->model, obj);
    return obj;
}

/* from m777DLL/lib:fn_1_1AB34 */
M752_HOOKOBJ *fn_1_23770(M752_HOOKOBJ *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_1208;
        if (obj && obj) {
            fn_1_255D8(&obj->model, -1);
        }
        if (del > 0) {
            fn_1_186F0(obj);
        }
    }
    return obj;
}

/* from m777DLL/lib:fn_1_1ABA8 */
void fn_1_237E4(HU3D_MODEL *model, Mtx *mtx)
{
    M752_HOOKOBJ *obj = model->hookData;
    ((void (*)(M752_HOOKOBJ *, Mtx *))obj->vtbl[3])(obj, mtx);
}

void fn_1_23828(M752_LINKNODE *node)
{
    node->next = node;
    node->prev = node;
}

M752_LINKNODE *fn_1_23834(M752_LINKNODE *node, s16 del)
{
    if (node) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        if (del > 0) {
            fn_1_186F0(node);
        }
    }
    return node;
}

void fn_1_23898(M752_LINKNODE *node)
{
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = node;
    node->prev = node;
}

/* Links node right after head. */
void fn_1_238BC(M752_LINKNODE *node, M752_LINKNODE *head)
{
    node->prev = head;
    node->next = head->next;
    head->next->prev = node;
    head->next = node;
}

/* Links node right before head (the end of the list). */
void fn_1_238EC(M752_LINKNODE *node, M752_LINKNODE *head)
{
    node->next = head;
    node->prev = head->prev;
    head->prev->next = node;
    head->prev = node;
}

/* Moves every node of src to the end of dst. */
void fn_1_2391C(M752_LINKNODE *src, M752_LINKNODE *dst)
{
    if (!(src->next == src && src->next == src->prev)) {
        M752_LINKNODE *first = src->next;
        M752_LINKNODE *last = src->prev;
        src->next = src;
        src->prev = src;
        first->prev = dst->prev;
        last->next = dst;
        dst->prev->next = first;
        dst->prev = last;
    }
}

/* list::sort(comp) */
void fn_1_239A4(M752_LINKNODE *list, u8 (*comp)(M752_LINKNODE *, M752_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M752_LINKNODE *node;
        M752_LINKNODE *prev;
        list->prev->next = NULL;
        node = fn_1_23A5C(comp, list->next);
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
M752_LINKNODE *fn_1_23A5C(u8 (*comp)(M752_LINKNODE *, M752_LINKNODE *), M752_LINKNODE *list)
{
    M752_LINKNODE *second;
    if (list == NULL) {
        return NULL;
    }
    if (list->next == NULL) {
        return list;
    }
    second = fn_1_24104(&list);
    list = fn_1_23A5C(comp, list);
    second = fn_1_23A5C(comp, second);
    return fn_1_24158(comp, list, second);
}

/* Splits the chain in half and returns the second half. */
M752_LINKNODE *fn_1_24104(M752_LINKNODE **list)
{
    M752_LINKNODE *fast = *list;
    M752_LINKNODE *second;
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

M752_LINKNODE *fn_1_24158(u8 (*comp)(M752_LINKNODE *, M752_LINKNODE *), M752_LINKNODE *a, M752_LINKNODE *b)
{
    M752_LINKNODE head;
    M752_LINKNODE *tail = &head;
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
M752_DTORLINK lbl_1_bss_F8;
M752_LINKNODE lbl_1_bss_104;
s32 lbl_1_bss_10C;

static inline M752_LISTENER *M752_ListFirst(void)
{
    M752_LINKNODE *node = lbl_1_bss_104.prev;
    M752_LINKNODE *n = node;
    return (M752_LISTENER *)n;
}

/* from m741DLL lib fn_1_1DFD0 */
void fn_1_24204(s32 ch)
{
    M752_LISTENER *it = M752_ListFirst();
    M752_LINKNODE *end = &lbl_1_bss_104;

    lbl_1_bss_10C = ch;
    while ((M752_LINKNODE *)it != end) {
        it->eventId |= 1 << ch;
        ((void (*)(M752_LISTENER *, s32))it->vtbl[3])(it, ch);
        {
            M752_LINKNODE *next = it->node.prev;
            it = (M752_LISTENER *)next;
        }
    }
}

/* from m741DLL lib fn_1_1E068 */
BOOL fn_1_2429C(void)
{
    M752_LISTENER *it = M752_ListFirst();
    M752_LINKNODE *end = &lbl_1_bss_104;

    while ((M752_LINKNODE *)it != end) {
        s32 ch = lbl_1_bss_10C;
        if (it->eventId & (1 << ch)) {
            return FALSE;
        }
        {
            M752_LINKNODE *next = it->node.prev;
            it = (M752_LISTENER *)next;
        }
    }
    return TRUE;
}

/* from m741DLL lib fn_1_1E0F4 */
void fn_1_24328(void)
{
    M752_LISTENER *it = M752_ListFirst();
    M752_LINKNODE *end = &lbl_1_bss_104;

    while ((M752_LINKNODE *)it != end) {
        ((void (*)(M752_LISTENER *))it->vtbl[4])(it);
        {
            M752_LINKNODE *next = it->node.prev;
            it = (M752_LISTENER *)next;
        }
    }
}

/* from m741DLL lib fn_1_1E164 */
void fn_1_24398(void)
{
    while (!(lbl_1_bss_104.prev == &lbl_1_bss_104 && lbl_1_bss_104.prev == lbl_1_bss_104.next)) {
        M752_LINKNODE *node = lbl_1_bss_104.next;
        M752_LISTENER *last = (M752_LISTENER *)node;
        if (last) {
            last = ((M752_LISTENER * (*)(M752_LISTENER *, s16)) last->vtbl[2])(last, 1);
        }
    }
}

/* from m741DLL lib fn_1_1E22C */
s32 fn_1_24460(void)
{
    return lbl_1_bss_10C;
}

/* from m731DLL lib fn_1_1F8B0 */
void fn_1_24470(void)
{
    M752_LINKNODE *head = &lbl_1_bss_104;
    fn_1_23828(head);
    fn_1_18420(head, (void (*)(void *, s32))fn_1_244C8, &lbl_1_bss_F8);
}

/* The listener list head's destructor (registered by fn_1_24470). */
M752_LINKNODE *fn_1_244C8(M752_LINKNODE *head, s16 del)
{
    if (head) {
        fn_1_23834(head, 0);
        if (del > 0) {
            fn_1_186F0(head);
        }
    }
    return head;
}


/* ---- minigame_core.cpp ---- */

M752_MGCORE *lbl_1_bss_28;
u8 lbl_1_bss_11C;
u8 lbl_1_bss_11D;
s32 lbl_1_bss_114;

void *lbl_1_data_1218[6] = { NULL, NULL, fn_1_245A4, NULL, fn_1_25058, NULL };

#define M752_GW_MGNO (*(u16 *)((u8 *)&GwSystem + 0x40))

M752_MGCORE *fn_1_24520(M752_MGCORE *core)
{
    s32 i;
    lbl_1_bss_28 = core;
    core->vtbl = lbl_1_data_1218;
    core->timer = 0;
    core->retVal = 1;
    fn_1_2A2E0();
    for (i = 0; i < 8; i++) {
        core->players[i] = -1;
    }
    return core;
}

/* On a minigame that is not a 1-player one, the players listed as winners get unk32 = 10. */
M752_MGCORE *fn_1_245A4(M752_MGCORE *core, s16 del)
{
    if (core) {
        core->vtbl = lbl_1_data_1218;
        if (MgDataTbl[M752_GW_MGNO].type != 3) {
            M752_MGCORE *cur = lbl_1_bss_28;
            s32 i;
            for (i = 0; i < 8; i++) {
                s32 player = cur->players[i];
                if (player >= 0 && !_CheckFlag(0x10010)) {
                    GwPlayer[player].unk32 = 10;
                }
            }
        }
        if (core) {
            lbl_1_bss_28 = NULL;
        }
        if (del > 0) {
            fn_1_186F0(core);
        }
    }
    return core;
}

void fn_1_246AC(M752_MGCORE *core, s32 objMax, s32 prio)
{
    OMOBJMAN *objman = omInitObjMan(objMax, prio);
    omGameSysInit(objman);
    ((void (*)(M752_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_247AC);
}

void fn_1_24730(M752_MGCORE *core)
{
    OMOBJMAN *objman = MgActorObjectSetup();
    ((void (*)(M752_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_247AC);
}

/* Leave the music playing on exit. */
void fn_1_24798(void)
{
    lbl_1_bss_11D = 1;
}

void fn_1_247AC(OMOBJ *obj)
{
    if (omSysExitReq && !WipeCheckEnd()) {
        fn_1_24E68();
        if (!lbl_1_bss_11D) {
            HuAudFadeOut(1000);
        }
        obj->objFunc = fn_1_248BC;
    }
    else {
        fn_1_24850(lbl_1_bss_28);
    }
}

static inline u8 M752_CoreUpdate(M752_MGCORE *core)
{
    u8 done;
    ((void (*)(M752_MGCORE *))core->vtbl[4])(core);
    done = FALSE;
    if (core->timer > 0 && --core->timer == 0) {
        done = TRUE;
    }
    return done;
}

u8 fn_1_24850(M752_MGCORE *core)
{
    return M752_CoreUpdate(core);
}

void fn_1_248BC(OMOBJ *obj)
{
    M752_MGCORE *core = lbl_1_bss_28;
    if (WipeCheckEnd()) {
        M752_CoreUpdate(core);
    }
    else {
        s32 ret;
        ((void (*)(M752_MGCORE *))core->vtbl[5])(core);
        if (core) {
            ((void *(*)(M752_MGCORE *, s16))core->vtbl[2])(core, 1);
        }
        CharModelKill(-1);
        if (!lbl_1_bss_11C) {
            ret = 1;
        }
        else {
            ret = core->retVal;
        }
        omOvlReturnEx(ret, 1);
    }
}

/* Adds a winner. */
void fn_1_249B8(s32 player)
{
    s32 *players = lbl_1_bss_28->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (players[i] < 0) {
            players[i] = player;
            break;
        }
    }
}

BOOL fn_1_24A2C(s32 player)
{
    s32 *players = lbl_1_bss_28->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (player == players[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_24AA0(void)
{
    M752_MGCORE *core = lbl_1_bss_28;
    core->gmesId = GMesCreate(2, 0);
}

void fn_1_24B00(void)
{
    M752_MGCORE *core = lbl_1_bss_28;
    core->gmesId = GMesCreate(2, 1);
}

u8 fn_1_24B60(void)
{
    M752_MGCORE *core = lbl_1_bss_28;
    u8 done = FALSE;
    if (!GMesStatGet(-1) && core->timer == 0) {
        done = TRUE;
    }
    return done;
}

/* Shows the winners, sorted by team then by player. */
void fn_1_24BDC(void)
{
    M752_MGCORE *core = lbl_1_bss_28;
    s32 *players;
    s32 num;
    s32 i;
    s32 j;
    s32 charNo[8];
    core->timer = lbl_1_bss_114;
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

void fn_1_24DBC(s32 mes)
{
    if (!_CheckFlag(0x10010)) {
        M752_MGCORE *core = lbl_1_bss_28;
        core->gmesId = GMesCreate(14, mes);
        HuAudJinglePlay(0x67);
    }
}

void fn_1_24E3C(void)
{
    WipeCreate(1, 5, 60);
}

void fn_1_24E68(void)
{
    WipeCreate(2, 0, 60);
}

void fn_1_24E94(void)
{
    lbl_1_bss_11C = 1;
    omSysExitReq = 1;
}

void fn_1_24EB8(void) { }

/* Fades out to black and waits on the thread. */
void fn_1_24EBC(M752_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0, 60);
    while (WipeCheckEnd()) {
        fn_1_2A4B4(thread, 0);
    }
}

void fn_1_24F1C(M752_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(1, 5, 60);
    while (WipeCheckEnd()) {
        fn_1_2A4B4(thread, 0);
    }
}

void *fn_1_24F7C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_28 = NULL;
        if (del > 0) {
            fn_1_186F0(obj);
        }
    }
    return obj;
}

s32 lbl_1_bss_110;
s32 lbl_1_bss_118;

void fn_1_24FD8(void)
{
    lbl_1_bss_110 = fn_1_A18(2);
    lbl_1_bss_114 = fn_1_A04(3.5);
    lbl_1_bss_118 = fn_1_A04(3.5);
}

void fn_1_25058(M752_MGCORE *core) { }

u8 lbl_1_bss_120;
u8 lbl_1_bss_121;

/* Applies the global model attributes (no shadow, no fog) to a new model. */
static inline void M752_ModelAttrInit(M752_MODEL *model)
{
    if (lbl_1_bss_120) {
        fn_1_25620(model, 0x4000);
    }
    if (lbl_1_bss_121) {
        fn_1_25620(model, 0x40000040);
        fn_1_25620(model, 0x40000001);
    }
}

void fn_1_2505C(M752_MODEL *model)
{
    M752_ModelAttrInit(model);
}

M752_MODEL *fn_1_250D8(M752_MODEL *model, void *data)
{
    model->id = Hu3DModelCreate(data);
    M752_ModelAttrInit(model);
    return model;
}

M752_MODEL *fn_1_25174(M752_MODEL *model, u32 dataNum)
{
    model->id = -1;
    fn_1_251B8(model, dataNum);
    return model;
}

void fn_1_251B8(M752_MODEL *model, u32 dataNum)
{
    fn_1_255D8(model, Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, 2)));
    M752_ModelAttrInit(model);
}

M752_MODEL *fn_1_25258(M752_MODEL *model, HU3D_MODEL_HOOK func)
{
    model->id = Hu3DHookFuncCreate(func);
    M752_ModelAttrInit(model);
    return model;
}

/* Character model flag by model type. */
s32 fn_1_252F4(s32 type)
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

M752_MODEL *fn_1_25360(M752_MODEL *model, s32 charNo, s32 type)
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
    M752_ModelAttrInit(model);
    return model;
}

M752_MODEL *fn_1_25474(M752_MODEL *model, M752_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M752_ModelAttrInit(model);
    return model;
}

M752_MODEL *fn_1_25524(M752_MODEL *model, M752_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M752_ModelAttrInit(model);
    return model;
}

void fn_1_255D8(M752_MODEL *model, s16 id)
{
    if (model->id >= 0) {
        Hu3DModelKill(model->id);
    }
    model->id = id;
}

void fn_1_25620(M752_MODEL *model, u32 attr)
{
    Hu3DModelAttrSet(model->id, attr);
}

void fn_1_25658(M752_MODEL *model, u32 attr)
{
    Hu3DModelAttrReset(model->id, attr);
}

u32 fn_1_25690(M752_MODEL *model)
{
    return Hu3DModelAttrGet(model->id);
}

void fn_1_256C4(M752_MODEL *model, M752_XFORMOBJ *obj)
{
    s16 id = model->id;
    Hu3DModelPosSet(id, obj->pos.x, obj->pos.y, obj->pos.z);
    Hu3DModelRotSet(id, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(id, obj->scale.x, obj->scale.y, obj->scale.z);
}

void fn_1_25740(M752_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosSet(model->id, pos->x, pos->y, pos->z);
}

void fn_1_25788(M752_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosGet(model->id, pos);
}

void fn_1_257D0(M752_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotSet(model->id, rot->x, rot->y, rot->z);
}

void fn_1_25818(M752_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotGet(model->id, rot);
}

void fn_1_25860(M752_MODEL *model, float rotY)
{
    Hu3DModelRotSet(model->id, 0.0f, rotY, 0.0f);
}

float fn_1_258B0(M752_MODEL *model)
{
    HuVecF rot;
    Hu3DModelRotGet(model->id, &rot);
    return rot.y;
}

void fn_1_258EC(M752_MODEL *model, HuVecF *scale)
{
    Hu3DModelScaleSet(model->id, scale->x, scale->y, scale->z);
}

void fn_1_25934(M752_MODEL *model, float scale)
{
    Hu3DModelScaleSet(model->id, scale, scale, scale);
}

void fn_1_2597C(M752_MODEL *model, float tpLvl)
{
    Hu3DModelTPLvlSet(model->id, tpLvl);
}

void fn_1_259B4(M752_MODEL *model, s16 layer)
{
    Hu3DModelLayerSet(model->id, layer);
}

void fn_1_259EC(M752_MODEL *model, u16 camBit)
{
    Hu3DModelCameraSet(model->id, camBit);
}

u8 fn_1_25A24(M752_MODEL *model, u16 camBit)
{
    return Hu3DModelCameraInfoSet(model->id, camBit) != 0;
}

s16 fn_1_25A70(M752_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color)
{
    s16 lightId = Hu3DModelLightIdGet(model->id, objName);
    return Hu3DGLightParamGet(lightId, pos, dir, color);
}

void fn_1_25AD8(M752_MODEL *model, u8 dynamic)
{
    Hu3DModelLightInfoSet(model->id, !dynamic);
}

void fn_1_25B1C(M752_MODEL *model, HuVecF *amb)
{
    HU3D_MODEL *data = &Hu3DData[model->id];
    data->ambR = amb->x;
    data->ambG = amb->y;
    data->ambB = amb->z;
}

void fn_1_25B60(M752_MODEL *model, void *hookData)
{
    Hu3DData[model->id].hookData = hookData;
}

MtxPtr fn_1_25B80(M752_MODEL *model)
{
    return Hu3DData[model->id].mtx;
}

void fn_1_25BA0(M752_MODEL *model, Mtx mtx)
{
    MtxPtr src = Hu3DData[model->id].mtx;
    PSMTXCopy(mtx, src);
}

void fn_1_25C08(M752_MODEL *model, char *objName, Mtx mtx)
{
    Hu3DModelObjMtxGet(model->id, objName, mtx);
}

HSF_OBJECT *fn_1_25C4C(M752_MODEL *model, char *objName)
{
    return Hu3DModelObjPtrGet(model->id, objName);
}

static inline void M752_ModelObjNames(M752_MODEL *model, M752_VECTOR *out)
{
    out->size = 0;
    if (model->id >= 0) {
        HSF_DATA *hsf = Hu3DData[model->id].hsf;
        HSF_OBJECT *obj = hsf->object;
        s32 i;
        for (i = 0; i < hsf->objectNum; i++, obj++) {
            fn_1_12CC(out, (u32 *)out->data + out->size, 1, (u32 *)obj);
        }
    }
}

/* Lists the names of the model's objects. */
void fn_1_25C98(M752_MODEL *model, M752_VECTOR *out)
{
    M752_ModelObjNames(model, out);
}

/* Lists the names of the model's objects but one. */
void fn_1_25D44(M752_MODEL *model, M752_VECTOR *out, char *exclude)
{
    M752_VECTOR names;
    names.cap = 0;
    names.size = 0;
    names.data = NULL;
    fn_1_1AE98(&names, 1, &exclude);
    fn_1_25EFC(model, out, &names);
    if (names.data) {
        fn_1_186F0(names.data);
    }
}

M752_VECTOR *fn_1_25DDC(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_186F0(vec->data);
        }
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

M752_VECTOR *fn_1_25E70(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_186F0(vec->data);
        }
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

/* Lists the names of the model's objects that are not in exclude. */
void fn_1_25EFC(M752_MODEL *model, M752_VECTOR *out, M752_VECTOR *exclude)
{
    u32 i;
    M752_ModelObjNames(model, out);
    if (out->size && exclude->size) {
        for (i = 0; i < exclude->size; i++) {
            char **it;
            for (it = out->data; it != (char **)out->data + out->size; it++) {
                if (strcmp(((char **)exclude->data)[i], *it) == 0) {
                    it = fn_1_26C84(out, it) - 1;
                }
            }
        }
    }
}

void fn_1_26078(M752_MODEL *model)
{
    Hu3DModelShadowSet(model->id);
}

#define M752_OBJ_SCALE(obj) ((HuVecF *)((u8 *)(obj) + 0x34))

void fn_1_260A8(M752_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData |= 0x400;
}

void fn_1_2610C(M752_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x400;
}

void fn_1_26170(M752_MODEL *model)
{
    Hu3DModelShadowReset(model->id);
}

void fn_1_261A0(M752_MODEL *model)
{
    Hu3DModelShadowMapSet(model->id);
}

void fn_1_261D0(M752_MODEL *model, char *objName)
{
    Hu3DModelShadowMapObjSet(model->id, objName);
}

void fn_1_26208(M752_MODEL *model)
{
    Hu3DModelShadowMapReset(model->id);
}

void fn_1_26238(M752_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x8;
}

void fn_1_2629C(M752_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags |= 0x400;
}

void fn_1_262FC(M752_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags &= ~0x400;
}

/* Hides an object (flag 0x400 and scale 0). */
void fn_1_2635C(M752_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags |= 0x400;
    scale = M752_OBJ_SCALE(obj);
    scale->x = 0.0f;
    scale->y = 0.0f;
    scale->z = 0.0f;
}

void fn_1_263F0(M752_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags &= ~0x400;
    scale = M752_OBJ_SCALE(obj);
    scale->x = 1.0f;
    scale->y = 1.0f;
    scale->z = 1.0f;
}

void fn_1_26484(M752_MODEL *model, char *objName, HuVecF *pos)
{
    Hu3DModelObjPosGet(model->id, objName, pos);
}

void fn_1_264D4(M752_MODEL *model, float time)
{
    Hu3DMotionTimeSet(model->id, time);
}

void fn_1_2650C(M752_MODEL *model, float time)
{
    Hu3DMotionOverlayTimeSet(model->id, time);
}

void fn_1_26544(M752_MODEL *model, float time)
{
    Hu3DMotionShapeTimeSet(model->id, time);
}

void fn_1_2657C(M752_MODEL *model, float start, float end)
{
    if (Hu3DMotionShiftIDGet(model->id) < 0) {
        Hu3DMotionStartEndSet(model->id, start, end);
    }
    else {
        Hu3DMotionShiftStartEndSet(model->id, start, end);
    }
}

float fn_1_265F4(M752_MODEL *model)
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

float fn_1_26678(M752_MODEL *model)
{
    return Hu3DMotionOverlayTimeGet(model->id);
}

float fn_1_266AC(M752_MODEL *model)
{
    return Hu3DMotionShapeTimeGet(model->id);
}

float fn_1_266E0(M752_MODEL *model)
{
    return Hu3DMotionMaxTimeGet(model->id);
}

float fn_1_26714(M752_MODEL *model)
{
    return Hu3DMotionOverlayMaxTimeGet(model->id);
}

float fn_1_26748(M752_MODEL *model)
{
    return Hu3DMotionShapeMaxTimeGet(model->id);
}

/* Motion speed, in frames per frame or (perSecond) frames per second. */
void fn_1_2677C(M752_MODEL *model, float speed, u8 perSecond)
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

void fn_1_26884(M752_MODEL *model, float speed, u8 perSecond)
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

BOOL fn_1_26924(M752_MODEL *model)
{
    BOOL end = FALSE;
    if (Hu3DMotionShiftIDGet(model->id) < 0 && Hu3DMotionEndCheck(model->id)) {
        end = TRUE;
    }
    return end;
}

/* Shape motion end check (a looping shape motion never ends). */
u8 fn_1_2698C(M752_MODEL *model)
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

u8 fn_1_26AB4(M752_MODEL *model)
{
    return Hu3DMotionOverlayEndCheck(model->id) != 0;
}

void fn_1_26AF8(M752_MODEL *model)
{
    Hu3DMotionCalc(model->id);
}

void fn_1_26B28(M752_MODEL *model)
{
    Hu3DMotionOverlayReset(model->id);
}

void fn_1_26B58(M752_MODEL *model, char *objName, u32 attr)
{
    Hu3DMotionNoMotSet(model->id, objName, attr);
}

void fn_1_26B98(M752_MODEL *model, char *objName, s16 hookId)
{
    Hu3DModelHookSet(model->id, objName, hookId);
}

void fn_1_26BD8(M752_MODEL *model)
{
    Hu3DModelHookReset(model->id);
}

/* Moves model id to an object's position on this model. */
void fn_1_26C08(M752_MODEL *model, char *objName, s16 id)
{
    HuVecF pos;
    Hu3DModelObjPosGet(model->id, objName, &pos);
    Hu3DModelPosSet(id, pos.x, pos.y, pos.z);
}

void fn_1_26C5C(void)
{
    lbl_1_bss_120 = 1;
}

void fn_1_26C70(void)
{
    lbl_1_bss_121 = 1;
}

/* vector<char *>::erase(pos) (in m732 this one is game code, fn_1_91E4) */
char **fn_1_26C84(M752_VECTOR *vec, char **pos)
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
M752_MOTMODEL *fn_1_26D14(M752_MOTMODEL *mm, u32 dataNum)
{
    fn_1_25174(&mm->model, dataNum);
    mm->mots.cap = 0;
    mm->mots.size = 0;
    mm->mots.data = NULL;
    return mm;
}

/* from m777DLL lib fn_1_1E7C4 */
M752_VECTOR *fn_1_26D80(M752_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        if (vec != NULL) {
            fn_1_27C28(vec, 0);
        }
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

/* from m777DLL lib fn_1_1E824 */
M752_VECTOR *fn_1_26DE0(M752_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        fn_1_27C28(vec, 0);
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

/* from m777DLL lib fn_1_1E87C */
M752_MOTMODEL *fn_1_26E38(M752_MOTMODEL *mm, M752_MODEL *src)
{
    fn_1_25524(&mm->model, src);
    mm->mots.cap = 0;
    mm->mots.size = 0;
    mm->mots.data = NULL;
    return mm;
}

/* from m777DLL lib fn_1_1E8E8 */
M752_MOTMODEL *fn_1_26EA4(M752_MOTMODEL *mm, s16 del)
{
    if (mm != NULL) {
        if (&mm->mots != NULL) {
            fn_1_27C28(&mm->mots, 0);
        }
        if (mm != NULL) {
            fn_1_255D8(&mm->model, -1);
        }
        if (del > 0) {
            fn_1_186F0(mm);
        }
    }
    return mm;
}

/* from m777DLL lib fn_1_1E974 */
void fn_1_26F30(M752_MOTMODEL *mm, u32 dataNum)
{
    void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
    s16 motId = Hu3DJointMotion(mm->model.id, data);
    M752_MOTENT ent;
    ent.dataNum = dataNum;
    ent.motId = motId;
    fn_1_275F0(&mm->mots, (M752_MOTENT *)mm->mots.data + mm->mots.size, 1, &ent);
}

/* from m777DLL lib fn_1_1EA10 */
void fn_1_26FCC(M752_MOTMODEL *mm, u32 *list, s32 num)
{
    u32 *end = list + num;
    u32 *p;
    for (p = list; p != end; p++) {
        u32 dataNum = *p;
        void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
        s16 motId = Hu3DJointMotion(mm->model.id, data);
        M752_MOTENT ent;
        ent.dataNum = dataNum;
        ent.motId = motId;
        fn_1_275F0(&mm->mots, (M752_MOTENT *)mm->mots.data + mm->mots.size, 1, &ent);
    }
}

/* from m777DLL lib fn_1_1EAD4 */
void fn_1_27090(M752_MOTMODEL *mm, u32 dataNum, u32 attr)
{
    s16 cur = Hu3DMotionEndCheck(mm->model.id) ? -1 : Hu3DMotionIDGet(mm->model.id);
    s16 motId = fn_1_27474(mm, dataNum);
    if (motId != cur) {
        u32 set;
        u32 reset;
        Hu3DMotionSet(mm->model.id, motId);
        Hu3DMotionSpeedSet(mm->model.id, 1.0f);
        set = attr & (HU3D_MOTATTR | 7);
        reset = (~attr & (HU3D_MOTATTR | 7)) | HU3D_MOTATTR;
        fn_1_25658(&mm->model, reset);
        fn_1_25620(&mm->model, set);
    }
}

/* from m777DLL lib fn_1_1EBC8 */
void fn_1_27184(M752_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr)
{
    s16 cur = Hu3DMotionEndCheck(mm->model.id) ? -1 : Hu3DMotionIDGet(mm->model.id);
    s16 shift = Hu3DMotionShiftIDGet(mm->model.id);
    s16 target = shift > 0 ? shift : cur;
    s16 motId = fn_1_27474(mm, dataNum);
    if (motId != target) {
        fn_1_25620(&mm->model, HU3D_MOTATTR | 2);
        Hu3DMotionShiftSet(mm->model.id, motId, end, start, attr);
        Hu3DMotionShiftSpeedSet(mm->model.id, 1.0f);
    }
}

/* from m777DLL lib fn_1_1ECDC */
void fn_1_27298(M752_MOTMODEL *mm, u32 dataNum)
{
    Hu3DMotionOverlaySet(mm->model.id, fn_1_27474(mm, dataNum));
    Hu3DMotionOverlaySpeedSet(mm->model.id, 1.0f);
}

/* from m777DLL lib fn_1_1ED54 */
void fn_1_27310(M752_MOTMODEL *mm, u32 dataNum, u32 attr)
{
    Hu3DMotionShapeSet(mm->model.id, fn_1_27474(mm, dataNum));
    Hu3DMotionShapeSpeedSet(mm->model.id, 1.0f);
    fn_1_25658(&mm->model, HU3D_MOTATTR | 0x1C0);
    fn_1_25620(&mm->model, attr & (HU3D_MOTATTR | 0x1C0));
    if ((attr & ~HU3D_MOTATTR) & (HU3D_MOTATTR | 0x100)) {
        fn_1_26544(&mm->model, fn_1_26748(&mm->model));
    }
}

/* from m777DLL lib fn_1_1EE24 */
void fn_1_273E0(M752_MOTMODEL *mm, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_27474(mm, dataNum), attr);
}

/* from m777DLL lib fn_1_1EE60 */
u8 fn_1_2741C(M752_MOTMODEL *mm)
{
    return Hu3DMotionShiftIDGet(mm->model.id) < 0;
}

/* from m777DLL lib fn_1_1EEA4 */
u8 fn_1_27460(M752_MOTENT *ent, u32 dataNum)
{
    return ent->dataNum == dataNum;
}

/* from m777DLL lib fn_1_1EEB8 */
s16 fn_1_27474(M752_MOTMODEL *mm, u32 dataNum)
{
    M752_MOTENT *ent = mm->mots.data;
    M752_MOTENT *end = (M752_MOTENT *)mm->mots.data + mm->mots.size;
    u8 (*pred)(M752_MOTENT *, u32) = fn_1_27460;

    while (ent != end && !pred(ent, dataNum)) {
        ent++;
    }
    if (ent == end) {
        void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
        M752_MOTENT newEnt;
        newEnt.dataNum = dataNum;
        newEnt.motId = Hu3DJointMotion(mm->model.id, data);
        fn_1_275F0(&mm->mots, (M752_MOTENT *)mm->mots.data + mm->mots.size, 1, &newEnt);
        return ((M752_MOTENT *)mm->mots.data)[mm->mots.size - 1].motId;
    }
    return ent->motId;
}

/* from m777DLL lib fn_1_1F034 */
void fn_1_275F0(M752_VECTOR *vec, M752_MOTENT *pos, u32 num, M752_MOTENT *value)
{
    M752_VectorInsert(vec, pos, num, value, sizeof(M752_MOTENT), 0x1FFFFFFF);
}

/* from m756DLL lib fn_1_19F48 */
void *fn_1_27C28(M752_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_27CB4(vec);
        if (vec->data) {
            fn_1_186F0(vec->data);
        }
        if (del > 0) {
            fn_1_186F0(vec);
        }
    }
    return vec;
}

/* from m756DLL lib fn_1_19FD4 */
void fn_1_27CB4(M752_VECTOR *vec)
{
    vec->size = 0;
}

/* ---- mt19937.cpp ---- */

static const u32 lbl_1_rodata_1140[2] = { 0, 0x9908B0DF };

void fn_1_27D10(M752_MT *mt, u32 seed)
{
    mt->mt[0] = seed;
    for (mt->index = 1; mt->index < 624; mt->index++) {
        mt->mt[mt->index] = 1812433253 * (mt->mt[mt->index - 1] ^ (mt->mt[mt->index - 1] >> 30)) + mt->index;
    }
}

void fn_1_27D84(M752_MT *mt, u32 *key, u32 keyLen)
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

static inline u32 M752_MTNext(M752_MT *mt)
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

u32 fn_1_27F48(M752_MT *mt)
{
    return M752_MTNext(mt);
}

s32 fn_1_280D4(M752_MT *mt)
{
    return M752_MTNext(mt) >> 1;
}

/* [0, 1] */
float fn_1_2826C(M752_MT *mt)
{
    return 2.3283064e-10f * (float)M752_MTNext(mt);
}

/* [0, 1) */
float fn_1_28430(M752_MT *mt)
{
    return 2.3283064e-10f * (float)M752_MTNext(mt);
}

/* (0, 1) */
float fn_1_285F4(M752_MT *mt)
{
    return 2.3283064e-10f * (0.5f + (float)M752_MTNext(mt));
}

/* [0, 1) with 53-bit resolution */
double fn_1_287C8(M752_MT *mt)
{
    u32 a = M752_MTNext(mt) >> 5;
    u32 b = M752_MTNext(mt) >> 6;
    return 1.1102230246251565e-16 * (67108864.0 * a + b);
}

/* [0, 1) with 23-bit resolution */
float fn_1_28B40(M752_MT *mt)
{
    return 1.1920929e-07f * (float)(M752_MTNext(mt) >> 9);
}

/* ---- the player object (random.cpp holds the rest) ---- */

/* Pad number, or -1 for a computer player. */
static inline s32 M752_PlayerPad(M752_PLAYER *player)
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

M752_MT lbl_1_bss_128;

void fn_1_28D10(u32 seed)
{
    fn_1_27D10(&lbl_1_bss_128, seed);
}

s32 fn_1_28D40(void)
{
    return fn_1_280D4(&lbl_1_bss_128);
}

/* [0, max) */
s32 fn_1_28D68(s32 max)
{
    s32 value;
    if (max == 0) {
        value = 0;
    }
    else {
        value = fn_1_280D4(&lbl_1_bss_128) % max;
    }
    return value;
}

float fn_1_28DC4(void)
{
    return fn_1_28B40(&lbl_1_bss_128);
}

float fn_1_28DEC(float max)
{
    return max * fn_1_287C8(&lbl_1_bss_128);
}

float fn_1_28E24(float min, float max)
{
    return min + (max - min) * fn_1_2826C(&lbl_1_bss_128);
}

void fn_1_28E74(void)
{
    fn_1_27D10(&lbl_1_bss_128, 5489);
}

/* The library's static initialisers and its one finaliser, in target order. */
__declspec(section ".ctors") static void (*const lbl_1_lib_ctors[])(void) = { fn_1_24470, fn_1_24FD8, fn_1_28E74, };
__declspec(section ".dtors") static void (*const lbl_1_lib_dtors[])(void) = { fn_1_18448, };
