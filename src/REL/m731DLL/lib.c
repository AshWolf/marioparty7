#include "REL/m731DLL.h"
#include "REL/m731DLL_vec.h"

/* ---- 3D sound (no RCS Id: the end of the game's own files) ---- */

M731_PANINFO lbl_1_data_788[16] = { { 48, 80, 1.2f } };
M731_VOLINFO lbl_1_data_848 = { 32, 110, 20000.0f, 100.0f };

static inline HU3D_CAMERA *M731_CameraGet(u16 mask)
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

static inline M731_PANINFO *M731_PanInfoGet(u16 mask)
{
    s32 i;
    M731_PANINFO *info = lbl_1_data_788;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            return info;
        }
    }
    return lbl_1_data_788;
}

static inline s32 M731_VolumeCalc(float dist)
{
    M731_VOLINFO *vol = &lbl_1_data_848;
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

static inline void M731_PanSet(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    s32 i;
    M731_PANINFO *info = lbl_1_data_788;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            info->panMin = panMin;
            info->panMax = panMax;
            info->aspect = aspect;
        }
    }
}

static inline float M731_Project(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M731_PANINFO *info)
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

static inline s16 M731_PanCalc(HuVecF *screen, M731_PANINFO *info)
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

static inline float M731_CameraDist(u16 mask, HuVecF *pos)
{
    HU3D_CAMERA *cam = M731_CameraGet(mask);
    HuVecF dir;
    PSVECSubtract(&cam->pos, pos, &dir);
    return PSVECMag(&dir);
}

/* Pan of a 3D position as seen from the first camera in mask. */
static inline s16 M731_PanGet(u16 mask, HuVecF *pos)
{
    M731_PANINFO *info = M731_PanInfoGet(mask);
    HU3D_CAMERA *cam = M731_CameraGet(mask);
    HuVecF screen;
    M731_Project(pos, &screen, cam, info);
    return M731_PanCalc(&screen, info);
}

HU3D_CAMERA *fn_1_F398(u16 mask)
{
    return M731_CameraGet(mask);
}

M731_PANINFO *fn_1_F3FC(u16 mask)
{
    return M731_PanInfoGet(mask);
}

float fn_1_F460(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M731_PANINFO *info)
{
    return M731_Project(pos, out, cam, info);
}

s32 fn_1_F5B4(float dist)
{
    return M731_VolumeCalc(dist);
}

s16 fn_1_F6A8(HuVecF *screen, M731_PANINFO *info)
{
    return M731_PanCalc(screen, info);
}

s32 fn_1_F798(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_F7C0(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_F7E8(s32 volMin, s32 volMax, float distNear, float distFar)
{
    M731_VOLINFO *vol = &lbl_1_data_848;
    vol->volMin = volMin;
    vol->volMax = volMax;
    vol->distNear = distNear;
    vol->distFar = distFar;
}

void fn_1_F814(void) { }

void fn_1_F818(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    M731_PanSet(mask, panMin, panMax, aspect);
}

void fn_1_F878(s32 layout)
{
    switch (layout) {
        case 0:
            M731_PanSet(1, 48, 80, 1.2f);
            break;
        case 1:
            M731_PanSet(3, 48, 80, 2.4f);
            break;
        case 2:
            M731_PanSet(1, 48, 64, 0.6f);
            M731_PanSet(2, 64, 80, 0.6f);
            break;
        case 3:
            M731_PanSet(5, 48, 64, 1.2f);
            M731_PanSet(10, 64, 80, 1.2f);
            break;
        case 4:
            M731_PanSet(1, 48, 56, 0.3f);
            M731_PanSet(2, 56, 64, 0.3f);
            M731_PanSet(4, 64, 72, 0.3f);
            M731_PanSet(8, 72, 80, 0.3f);
            break;
    }
}

s32 fn_1_FCA0(u16 camMask, HuVecF *pos)
{
    return M731_VolumeCalc(M731_CameraDist(camMask, pos));
}

s16 fn_1_FE24(u16 mask, HuVecF *pos)
{
    return M731_PanGet(mask, pos);
}

void fn_1_100BC(u16 mask, HuVecF *pos, s32 *vol, s32 *pan)
{
    M731_PANINFO *info = M731_PanInfoGet(mask);
    HU3D_CAMERA *cam = M731_CameraGet(mask);
    HuVecF screen;
    float dist = M731_Project(pos, &screen, cam, info);
    *vol = (s16)M731_VolumeCalc(dist);
    *pan = M731_PanCalc(&screen, info);
}

s32 fn_1_1049C(u16 mask, s32 seId, HuVecF *pos)
{
    return HuAudFXPlayPan(seId, M731_PanGet(mask, pos));
}

void fn_1_1075C(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    HuAudFXPlayDelayPan(seId, M731_PanGet(mask, pos), delay);
}

s32 fn_1_10A24(u16 mask, s32 seId, HuVecF *pos)
{
    M731_PANINFO *info = M731_PanInfoGet(mask);
    HU3D_CAMERA *cam = M731_CameraGet(mask);
    HuVecF screen;
    float dist = M731_Project(pos, &screen, cam, info);
    s32 vol = M731_VolumeCalc(dist);
    return HuAudFXPlayVolPan(seId, vol, M731_PanCalc(&screen, info));
}

void fn_1_10E1C(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    M731_PANINFO *info = M731_PanInfoGet(mask);
    HU3D_CAMERA *cam = M731_CameraGet(mask);
    HuVecF screen;
    float dist = M731_Project(pos, &screen, cam, info);
    s32 vol = M731_VolumeCalc(dist);
    HuAudFXPlayDelayVolPan(seId, vol, M731_PanCalc(&screen, info), delay);
}

s16 fn_1_1121C(u16 mask, s32 seNo, HuVecF *pos)
{
    s16 pan = M731_PanGet(mask, pos);
    HuAudFXPanning(seNo, pan);
    return pan;
}

void fn_1_114EC(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M731_PanGet(mask, pos));
}

BOOL fn_1_117AC(u16 mask, s32 seNo, HuVecF *pos)
{
    return HuAudFXVolSet(seNo, M731_VolumeCalc(M731_CameraDist(mask, pos))) == 0;
}

void fn_1_1194C(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoiceVolSet(charNo, M731_VolumeCalc(M731_CameraDist(mask, pos)));
}

void fn_1_11AE4(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M731_PanGet(mask, pos));
    CharModelVoiceVolSet(charNo, M731_VolumeCalc(M731_CameraDist(mask, pos)));
}

BOOL fn_1_11F30(s32 seNo, s16 pitch)
{
    return HuAudFXPitchSet(seNo, pitch) == 0;
}

/* ---- Sprite animation cache: std::map<u32 dataNum, ANIMDATA *> ---- */

M731_TREE *lbl_1_bss_180;

#define M731_TREE_PARENT(node) ((M731_TREENODE *)((node)->parentColor & ~1))
#define M731_TREE_RED(node) ((node)->parentColor & 1)
#define M731_TREE_END(tree) ((M731_TREENODE *)&(tree)->root)

static inline M731_TREE *M731_AnimCacheCreate(void)
{
    M731_TREE *tree = lbl_1_bss_180;
    if (tree == NULL) {
        tree = fn_1_1383C(sizeof(M731_TREE));
        if (tree) {
            u8 comp;
            u8 alloc;
            lbl_1_bss_180 = tree;
            fn_1_12D14(tree, &comp, &alloc);
        }
    }
    return tree;
}

static inline void M731_TreeClear(M731_TREE *tree)
{
    if (tree && tree->root) {
        fn_1_128A8(tree, tree->root);
    }
}

static inline ANIMDATA *M731_AnimCacheGet(u32 dataNum)
{
    M731_TREE *tree = lbl_1_bss_180;
    M731_TREENODE *it;
    ANIMDATA *anim;
    fn_1_1279C(&it, tree, &dataNum);
    if (it != M731_TREE_END(tree)) {
        return it->value;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_12674(tree, &dataNum)->value = anim;
    HuSprAnimLock(anim);
    return anim;
}

static const s32 lbl_1_rodata_38C = 0;

static const s32 lbl_1_rodata_388 = 0;

static const s32 lbl_1_rodata_384 = 0;

static const s32 lbl_1_rodata_380 = 0;

M731_TREE *fn_1_11F68(void)
{
    return M731_AnimCacheCreate();
}

M731_TREE *fn_1_11FE8(M731_TREE *tree, s16 del)
{
    if (tree) {
        M731_TreeClear(tree);
        if (del > 0) {
            fn_1_1393C(tree);
        }
    }
    return tree;
}

void fn_1_1206C(void)
{
    M731_TREE *tree = lbl_1_bss_180;
    if (tree) {
        M731_TreeClear(tree);
        if (tree) {
            lbl_1_bss_180 = NULL;
        }
        fn_1_1393C(tree);
    }
}

ANIMDATA *fn_1_12108(u32 dataNum)
{
    return M731_AnimCacheGet(dataNum);
}

M731_TREE *fn_1_121C8(void)
{
    return M731_AnimCacheCreate();
}

void fn_1_12248(void)
{
    M731_TREE *tree = lbl_1_bss_180;
    if (tree) {
        M731_TreeClear(tree);
        if (tree) {
            lbl_1_bss_180 = NULL;
        }
        fn_1_1393C(tree);
    }
}

void fn_1_122E4(u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    while (dataNum != end) {
        M731_AnimCacheGet(*dataNum++);
    }
}

ANIMDATA *fn_1_123D4(u32 dataNum)
{
    return M731_AnimCacheGet(dataNum);
}

void fn_1_124B0(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT)
{
    ANIMDATA *anim = M731_AnimCacheGet(dataNum);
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

M731_TREE *fn_1_125F8(M731_TREE *tree, s16 del)
{
    if (tree) {
        M731_TreeClear(tree);
        if (del > 0) {
            fn_1_1393C(tree);
        }
    }
    return tree;
}

/* operator[]: find the key or insert it with a NULL value. */
M731_TREEPAIR *fn_1_12674(M731_TREE *tree, u32 *key)
{
    M731_TREENODE *found = NULL;
    M731_TREENODE *parent = M731_TREE_END(tree);
    M731_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M731_TREEPAIR pair;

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
        return (M731_TREEPAIR *)&fn_1_12D54(tree, parent, left, leftmost, &pair)->key;
    }
    return (M731_TREEPAIR *)&found->key;
}

/* find(): lower bound, then end() unless the keys are equal. */
void fn_1_1279C(M731_TREENODE **result, M731_TREE *tree, u32 *key)
{
    M731_TREENODE *node = tree->root;
    M731_TREENODE *lower = M731_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M731_TREE_END(tree) || *key < lower->key) {
        *result = M731_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

void fn_1_134EC(M731_TREE *tree);

/* Destroys a subtree (the target inlines two levels of the recursion). */
void fn_1_128A8(M731_TREE *tree, M731_TREENODE *node)
{
    if (node->left) {
        fn_1_128A8(tree, node->left);
    }
    if (node->right) {
        fn_1_128A8(tree, node->right);
    }
    fn_1_13518(fn_1_12D10(tree), &node->key);
    fn_1_134F0(fn_1_12D08(tree), node, 1);
}

void *fn_1_12D08(M731_TREE *tree)
{
    return &tree->root;
}

void *fn_1_12D10(M731_TREE *tree)
{
    return tree;
}

M731_TREE *fn_1_12D14(M731_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M731_TREE_END(tree);
    return tree;
}

M731_TREENODE *fn_1_12D54(M731_TREE *tree, M731_TREENODE *parent, u8 left, u8 leftmost, M731_TREEPAIR *pair)
{
    M731_TREENODE *node;
    if (tree->size > (u32)-2) {
        fprintf(M731_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1383C(sizeof(M731_TREENODE));
    if (node == NULL) {
        fprintf(M731_STDERR, "Memory allocation failure");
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
    fn_1_12EBC(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* Red-black rebalance after an insert. */
void fn_1_12EBC(M731_TREENODE *x, M731_TREENODE *root)
{
    M731_TREENODE *y;
    x->parentColor |= 1;
    while (x != root && M731_TREE_RED(M731_TREE_PARENT(x))) {
        M731_TREENODE *parent = M731_TREE_PARENT(x);
        M731_TREENODE *grand = M731_TREE_PARENT(parent);
        if (parent == grand->left) {
            y = grand->right;
            if (y && M731_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->right) {
                    x = parent;
                    fn_1_133C4(x, &root);
                }
                M731_TREE_PARENT(x)->parentColor &= ~1;
                M731_TREE_PARENT(M731_TREE_PARENT(x))->parentColor |= 1;
                fn_1_132FC(M731_TREE_PARENT(M731_TREE_PARENT(x)), &root);
            }
        }
        else {
            y = grand->left;
            if (y && M731_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->left) {
                    x = parent;
                    fn_1_132FC(x, &root);
                }
                M731_TREE_PARENT(x)->parentColor &= ~1;
                M731_TREE_PARENT(M731_TREE_PARENT(x))->parentColor |= 1;
                fn_1_133C4(M731_TREE_PARENT(M731_TREE_PARENT(x)), &root);
            }
        }
    }
    root->parentColor &= ~1;
}

/* Rotate right. */
void fn_1_132FC(M731_TREENODE *x, M731_TREENODE **root)
{
    M731_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M731_TREE_PARENT(x)->left) {
        M731_TREE_PARENT(x)->left = y;
    }
    else {
        M731_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* Rotate left. */
void fn_1_133C4(M731_TREENODE *x, M731_TREENODE **root)
{
    M731_TREENODE *y = x->right;
    if (*root == x) {
        *root = y;
    }
    x->right = y->left;
    if (y->left) {
        y->left->parentColor = (u32)x | (y->left->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M731_TREE_PARENT(x)->left) {
        M731_TREE_PARENT(x)->left = y;
    }
    else {
        M731_TREE_PARENT(x)->right = y;
    }
    y->left = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

M731_TREE *fn_1_1348C(M731_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_180 = NULL;
        if (del > 0) {
            fn_1_1393C(tree);
        }
    }
    return tree;
}

void fn_1_134E8(void *alloc) { }

void fn_1_134EC(M731_TREE *tree) { }

void fn_1_134F0(void *alloc, M731_TREENODE *node, s32 num)
{
    fn_1_1393C(node);
}

void fn_1_13518(void *alloc, void *pair) { }

/* ---- heap.cpp ---- */

extern const s32 lbl_1_rodata_3D0; /* heap size (game.c) */
const s32 lbl_1_rodata_828 = 1; /* heap kind */

M731_MEMMAN *lbl_1_bss_188;

static inline void *M731_HeapAlloc(s32 size)
{
    void *ptr;
    switch (lbl_1_rodata_828) {
        case 0:
            ptr = HuMemDirectMallocNum(HEAP_HEAP, size, 0x10000000);
            break;
        default:
            ptr = HuMemDirectMallocNum(HEAP_MODEL, size, 0x10000000);
            break;
    }
    return ptr;
}

void *fn_1_1351C(s32 size)
{
    return M731_HeapAlloc(size);
}

void fn_1_135A0(void)
{
    if (lbl_1_bss_188 == NULL) {
        s32 size = lbl_1_rodata_3D0;
        lbl_1_bss_188 = fn_1_13A98(M731_HeapAlloc(size), size);
    }
}

/* __register_global_object */
M731_DTORLINK *lbl_1_bss_190;

void fn_1_1366C(void *obj, void (*dtor)(void *, s32), M731_DTORLINK *link)
{
    link->next = lbl_1_bss_190;
    link->dtor = dtor;
    link->obj = obj;
    lbl_1_bss_190 = link;
}

/* __destroy_global_chain */
void fn_1_13694(void)
{
    M731_DTORLINK *link;
    while ((link = lbl_1_bss_190) != NULL) {
        lbl_1_bss_190 = link->next;
        link->dtor(link->obj, -1);
    }
}

/* ---- MSL pointer-to-member runtime (ptmf), as in m717 sub6 ---- */
#ifdef __MWERKS__
/* __ptmf_test: nonzero if the member pointer is set. */
asm s32 fn_1_136F4(register void *ptmf)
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
asm s32 fn_1_13724(register void *a, register void *b)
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
asm void fn_1_13760(void)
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
asm void fn_1_13794(void)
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
asm void fn_1_137C8(void)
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
asm void fn_1_137F0(void)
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
asm void *fn_1_13818(register s32 offset, register void *src, register void *dst)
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

void *fn_1_1383C(u32 size)
{
    void *ptr;
    if (lbl_1_bss_188 == NULL) {
        fn_1_135A0();
    }
    ptr = fn_1_13C88(lbl_1_bss_188, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void *fn_1_138BC(u32 size)
{
    void *ptr;
    if (lbl_1_bss_188 == NULL) {
        fn_1_135A0();
    }
    ptr = fn_1_13C88(lbl_1_bss_188, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void fn_1_1393C(void *ptr)
{
    if (!lbl_1_bss_188) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_13AE8(lbl_1_bss_188, ptr);
}

void fn_1_139A0(void *ptr)
{
    if (!lbl_1_bss_188) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_13AE8(lbl_1_bss_188, ptr);
}

/* ---- heap.cpp: the block allocator ---- */

/* Takes size bytes from a free block, splitting it when 32 bytes or more are left. */
void *fn_1_13A04(M731_MEMMAN *man, M731_MEMBLOCK *block, s32 size)
{
    M731_MEMBLOCK *rest;
    s32 restSize;
    if (block == NULL) {
        return NULL;
    }
    restSize = block->size - size;
    if (restSize < 32) {
        block->size = -block->size;
        return block + 1;
    }
    rest = (M731_MEMBLOCK *)((u8 *)block + size);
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

M731_MEMMAN *fn_1_13A98(void *buf, s32 size)
{
    M731_MEMMAN *man = buf;
    fn_1_13C10(man, man + 1, size - sizeof(M731_MEMMAN));
    return man;
}

void fn_1_13AE8(M731_MEMMAN *man, void *ptr)
{
    M731_MEMBLOCK *block;
    M731_MEMBLOCK *next;
    M731_MEMBLOCK *prev;
    if (ptr == NULL) {
        return;
    }
    block = (M731_MEMBLOCK *)ptr - 1;
    block->size = -block->size;
    block->freeNext = man->freeList;
    man->freeList = block;
    next = block->next;
    if (next->size > 0 && next > block) {
        block->size += next->size;
        block->next = next->next;
        next->next->prev = block;
        fn_1_13BCC(man, next);
    }
    prev = block->prev;
    if (prev->size > 0 && prev < block) {
        prev->size += block->size;
        prev->next = block->next;
        prev->next->prev = prev;
        fn_1_13BCC(man, block);
    }
}

/* Unlinks a block from the free list. */
void fn_1_13BCC(M731_MEMMAN *man, M731_MEMBLOCK *block)
{
    M731_MEMBLOCK **link;
    man->freeNum--;
    for (link = &man->freeList; *link != block; link = &(*link)->freeNext) { }
    *link = block->freeNext;
}

void fn_1_13C10(M731_MEMMAN *man, void *start, s32 size)
{
    M731_MEMBLOCK *first = (M731_MEMBLOCK *)(((u32)start + 31) & ~31);
    size = (size - ((u32)first - (u32)start)) & ~31;
    man->freeList = first;
    man->freeNum = 1;
    man->first = first;
    first->next = first;
    first->prev = first;
    first->size = size;
    first->freeNext = NULL;
}

void *fn_1_13C88(M731_MEMMAN *man, u32 size)
{
    size = ((size + 31) & ~31) + sizeof(M731_MEMBLOCK);
    return fn_1_13A04(man, fn_1_13CF0(man, size), size);
}

/* First fit: removes and returns the first free block of at least size bytes. */
M731_MEMBLOCK *fn_1_13CF0(M731_MEMMAN *man, u32 size)
{
    M731_MEMBLOCK **link = &man->freeList;
    while (*link) {
        M731_MEMBLOCK *block = *link;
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
void fn_1_13D48(M731_CAMERA *cam, float pitch, float yaw)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    Mtx pitchMtx;
    Mtx yawMtx;

    fn_1_1412C(cam, &right, &up, &back);
    PSMTXRotAxisRad(pitchMtx, &right, 0.017453292f * pitch);
    PSMTXRotRad(yawMtx, 'Y', 0.017453292f * yaw);
    PSMTXConcat(pitchMtx, yawMtx, rot);
    PSMTXMultVecSR(rot, &back, &back);
    PSMTXMultVecSR(rot, &up, &cam->up);
    PSVECSubtract(&cam->pos, &back, &cam->target);
}

/* Sets the pitch (degrees) about the camera's right axis. */
void fn_1_13E0C(M731_CAMERA *cam, float pitch)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    float xx, zz;
    float len;

    fn_1_1412C(cam, &right, &up, &back);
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
void fn_1_14064(M731_CAMERA *cam, float roll)
{
    HuVecF dir;
    Mtx rot;
    PSVECSubtract(&cam->target, &cam->pos, &dir);
    PSMTXRotAxisRad(rot, &dir, 0.017453292f * roll);
    PSMTXMultVec(rot, &cam->up, &cam->up);
}

/* Levels the camera: up becomes perpendicular to the right axis in the horizontal plane. */
void fn_1_140D0(M731_CAMERA *cam)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    fn_1_1412C(cam, &right, &up, &back);
    right.y = 0.0f;
    PSVECCrossProduct(&back, &right, &cam->up);
}

void fn_1_1412C(M731_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back)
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

void fn_1_141D4(M731_CAMERA *cam, Mtx out)
{
    C_MTXLookAt(out, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(out, out);
}

/* Moves the camera by a vector given in view space. */
void fn_1_14228(M731_CAMERA *cam, HuVecF *ofs)
{
    Mtx m;
    HuVecF world;
    C_MTXLookAt(m, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(m, m);
    PSMTXMultVecSR(m, ofs, &world);
    fn_1_14290(cam, &world);
}

void fn_1_14290(M731_CAMERA *cam, HuVecF *ofs)
{
    PSVECAdd(ofs, &cam->target, &cam->target);
    PSVECAdd(ofs, &cam->pos, &cam->pos);
}

void fn_1_142E4(M731_CAMERA *cam)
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
void fn_1_14378(M731_CAMERA *cam, HuVecF *pos)
{
    HuVecF ofs;
    PSVECSubtract(pos, &cam->pos, &ofs);
    cam->pos.x = pos->x;
    cam->pos.y = pos->y;
    cam->pos.z = pos->z;
    PSVECAdd(&cam->target, &ofs, &cam->target);
}

/* Moves the camera to the point t of the way from a to b, keeping the view direction. */
void fn_1_143E4(M731_CAMERA *cam, HuVecF *a, HuVecF *b, float t)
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

void fn_1_1449C(M731_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosSetV(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_144DC(M731_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_1451C(M731_CAMERA *cam)
{
    Hu3DShadowPosSet(&cam->pos, &cam->up, &cam->target);
}

/* ---- camera_ut0.cpp ---- */

static inline void M731_CamFitInit(M731_CAMFIT *fit)
{
    fit->pts.cap = 0;
    fit->pts.size = 0;
    fit->pts.data = NULL;
    fit->rad.cap = 0;
    fit->rad.size = 0;
    fit->rad.data = NULL;
}

static inline void M731_CamFitKill(M731_CAMFIT *fit)
{
    if (fit->rad.data) {
        fn_1_1393C(fit->rad.data);
    }
    fn_1_166DC(&fit->pts, 0);
}

/* Moves cam so that every target sphere fits in the view; returns the distance. */
float fn_1_14554(M731_CAMERA *cam, M731_FITVIEW *view, M731_VECTOR *targets)
{
    M731_CAMFIT fit;
    float dist;
    M731_CamFitInit(&fit);
    fn_1_14A68(&fit, cam, view, targets);
    dist = fit.dist;
    M731_CamFitKill(&fit);
    return dist;
}

M731_CAMFIT *fn_1_14620(M731_CAMFIT *fit, s16 del)
{
    if (fit) {
        if (&fit->rad && &fit->rad && &fit->rad && fit->rad.data) {
            fn_1_1393C(fit->rad.data);
        }
        if (&fit->pts && &fit->pts) {
            fn_1_166DC(&fit->pts, 0);
        }
        if (del > 0) {
            fn_1_1393C(fit);
        }
    }
    return fit;
}

M731_VECTOR *fn_1_146EC(M731_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1393C(vec->data);
        }
        if (del > 0) {
            fn_1_1393C(vec);
        }
    }
    return vec;
}

M731_VECTOR *fn_1_14780(M731_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1393C(vec->data);
        }
        if (del > 0) {
            fn_1_1393C(vec);
        }
    }
    return vec;
}

/* As fn_1_14554 for one target. */
float fn_1_1480C(M731_CAMERA *cam, M731_FITVIEW *view, M731_FITTARGET *target)
{
    M731_VECTOR targets;
    M731_CAMFIT fit;
    float dist;
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_15884(&targets, 1, &target);
    M731_CamFitInit(&fit);
    fn_1_14A68(&fit, cam, view, &targets);
    dist = fit.dist;
    M731_CamFitKill(&fit);
    if (targets.data) {
        fn_1_1393C(targets.data);
    }
    return dist;
}

M731_VECTOR *fn_1_14948(M731_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1393C(vec->data);
        }
        if (del > 0) {
            fn_1_1393C(vec);
        }
    }
    return vec;
}

M731_VECTOR *fn_1_149DC(M731_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1393C(vec->data);
        }
        if (del > 0) {
            fn_1_1393C(vec);
        }
    }
    return vec;
}



void fn_1_14A68(M731_CAMFIT *fit, M731_CAMERA *cam, M731_FITVIEW *view, M731_VECTOR *targets)
{
    if (fn_1_14AF8(fit, cam, targets) > 0) {
        fn_1_14CC0(fit, view);
        fn_1_14E60(fit);
        fn_1_15138(fit);
        fn_1_1520C(fit, view);
        fn_1_1551C(fit, cam);
    }
}

/* Collects the targets with a radius, in view space. */
s32 fn_1_14AF8(M731_CAMFIT *fit, M731_CAMERA *cam, M731_VECTOR *targets)
{
    s32 num = targets->size;
    s32 i;
    if (num <= 0) {
        return 0;
    }
    C_MTXLookAt(fit->view, &cam->pos, &cam->up, &cam->target);
    fn_1_16680(&fit->pts);
    fit->rad.size = 0;
    fn_1_1645C(&fit->pts, num);
    fn_1_15D34(&fit->rad, num);
    for (i = 0; i < num; i++) {
        M731_FITTARGET *target = ((M731_FITTARGET **)targets->data)[i];
        float radius = target->radius;
        if (!(radius <= 0.0f)) {
            fn_1_15E68(&fit->pts, (HuVecF *)fit->pts.data + fit->pts.size, 1, &target->pos);
            fn_1_1597C(&fit->rad, (u32 *)fit->rad.data + fit->rad.size, 1, (u32 *)&radius);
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

void fn_1_14CC0(M731_CAMFIT *fit, M731_FITVIEW *view)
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
void fn_1_14E60(M731_CAMFIT *fit)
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

void fn_1_15138(M731_CAMFIT *fit)
{
    fit->halfW = (fit->maxX - fit->minX) * 0.5f / fit->scaleX;
    fit->halfH = (fit->maxY - fit->minY) * 0.5f / fit->scaleY;
    fit->dist = (fit->halfW > fit->halfH) ? fit->halfW : fit->halfH;
}

/* Widens the bounds to the view's aspect ratio and adds the margins. */
void fn_1_1520C(M731_CAMFIT *fit, M731_FITVIEW *view)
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

void fn_1_1551C(M731_CAMFIT *fit, M731_CAMERA *cam)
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

void fn_1_155E4(M731_FITVIEW *view)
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
void fn_1_15678(M731_FITVIEW *view, u16 bit)
{
    float fov;
    float near;
    float far;
    Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
    Hu3DCameraPerspectiveSet(bit, 57.29578f * view->fov, near, far, view->w / view->h);
}

/* Reads the fov of a Hu3D camera into the view (in radians). */
void fn_1_156F0(M731_FITVIEW *view, u16 bit)
{
    float tmp;
    Hu3DCameraPerspectiveGet(bit, &view->fov, &tmp, &tmp);
    view->fov = 0.017453292f * view->fov;
}

M731_VECTOR *fn_1_15748(M731_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec->data) {
            fn_1_1393C(vec->data);
        }
        if (del > 0) {
            fn_1_1393C(vec);
        }
    }
    return vec;
}


M731_VECTOR *fn_1_157CC(M731_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_166DC(vec, 0);
        }
        if (del > 0) {
            fn_1_1393C(vec);
        }
    }
    return vec;
}

M731_VECTOR *fn_1_1582C(M731_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_166DC(vec, 0);
        if (del > 0) {
            fn_1_1393C(vec);
        }
    }
    return vec;
}

void fn_1_15884(M731_VECTOR *vec, s32 num, void *value)
{
    u32 *data;
    u32 *p;
    u32 n;

    if (num == 0) {
        return;
    }
    if ((u32)num > 0x3FFFFFFF) {
        fprintf(M731_STDERR, "vector length error\n");
        fn_800F6464();
    }
    data = fn_1_1383C(num * 4);
    if (data == NULL) {
        fprintf(M731_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    vec->data = data;
    vec->size = num;
    vec->cap = num;
    for (n = num, p = vec->data; n != 0; n--) {
        *p++ = *(u32 *)value;
    }
}

void fn_1_1597C(M731_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M731_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}



void fn_1_15D34(M731_VECTOR *vec, u32 num)
{
    M731_VectorReserve(vec, num, 4, 0x3FFFFFFF);
}

void fn_1_15E68(M731_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    M731_VectorInsert(vec, pos, num, value, sizeof(HuVecF), 0x15555555);
}

void fn_1_1645C(M731_VECTOR *vec, u32 num)
{
    M731_VectorReserve(vec, num, sizeof(HuVecF), 0x15555555);
}

void fn_1_16680(M731_VECTOR *vec)
{
    vec->size = 0;
}

void *fn_1_166DC(M731_VECTOR *vec, s16 del)
{
    if (vec) {
        vec->size = 0;
        if (vec->data) {
            fn_1_1393C(vec->data);
        }
        if (del > 0) {
            fn_1_1393C(vec);
        }
    }
    return vec;
}

/* ---- camera_ut1.cpp ---- */

static inline void M731_CamFromQuat(M731_CAMERA *cam, HuVecF *pos, Quaternion *rot)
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

void fn_1_16780(M731_CAMERA *cam, M731_CAMQUAT *src)
{
    M731_CamFromQuat(cam, &src->pos, &src->rot);
}

void fn_1_16820(M731_CAMERA *cam, M731_CAMQUAT *dst)
{
    Mtx m;
    fn_1_141D4(cam, m);
    dst->pos.x = cam->pos.x;
    dst->pos.y = cam->pos.y;
    dst->pos.z = cam->pos.z;
    C_QUATMtx(&dst->rot, m);
}

/* Blends two cameras given as position and orientation. */
void fn_1_16884(M731_CAMERA *cam, M731_CAMQUAT *a, M731_CAMQUAT *b, float t)
{
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    C_QUATSlerp(&a->rot, &b->rot, &rot, t);
    PSVECScale(&a->pos, &va, 1.0f - t);
    PSVECScale(&b->pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M731_CamFromQuat(cam, &pos, &rot);
}

/* Blends two look-at cameras. */
void fn_1_16994(M731_CAMERA *cam, M731_CAMERA *a, M731_CAMERA *b, float t)
{
    Mtx m;
    M731_CAMQUAT qa;
    M731_CAMQUAT qb;
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    fn_1_141D4(a, m);
    qa.pos.x = a->pos.x;
    qa.pos.y = a->pos.y;
    qa.pos.z = a->pos.z;
    C_QUATMtx(&qa.rot, m);
    fn_1_141D4(b, m);
    qb.pos.x = b->pos.x;
    qb.pos.y = b->pos.y;
    qb.pos.z = b->pos.z;
    C_QUATMtx(&qb.rot, m);
    C_QUATSlerp(&qa.rot, &qb.rot, &rot, t);
    PSVECScale(&qa.pos, &va, 1.0f - t);
    PSVECScale(&qb.pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M731_CamFromQuat(cam, &pos, &rot);
}

/* ---- chara_motion.cpp ---- */

/* ---- tagged points (M731_TAGPT) ---- */

/* Every point with flag A and this id, appended to out. */

/* Every point with flag B and this id, appended to out. */

void *lbl_1_data_928[8] = { NULL, NULL, NULL, NULL, fn_1_16E7C, fn_1_16E74, fn_1_16B9C, fn_1_16E14 };

M731_CAMMOTION *fn_1_16B04(M731_CAMMOTION *cam, u32 dataNum, u16 camBit)
{
    cam->model.id = -1;
    fn_1_1C5C8(&cam->listener, 1002);
    cam->vtbl = lbl_1_data_928;
    cam->listener.vtbl = &lbl_1_data_928[2];
    cam->motion = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_16C2C(cam, camBit);
    fn_1_20A60(&cam->model, 0x40000002);
    return cam;
}

M731_CAMMOTION *fn_1_16B9C(M731_CAMMOTION *cam, s16 del)
{
    if (cam) {
        cam->vtbl = lbl_1_data_928;
        cam->listener.vtbl = &lbl_1_data_928[2];
        Hu3DMotionKill(cam->motion);
        fn_1_1C6A4(&cam->listener, 0);
        if (cam) {
            fn_1_20A18(&cam->model, -1);
        }
        if (del > 0) {
            fn_1_1393C(cam);
        }
    }
    return cam;
}

void fn_1_16C2C(M731_CAMMOTION *cam, u16 camBit)
{
    fn_1_20A18(&cam->model, Hu3DModelCameraCreate(cam->motion, camBit));
    Hu3DCameraMotionStart(cam->model.id, camBit);
    fn_1_20DF4(&cam->model, 0);
    fn_1_21BBC(&cam->model, 1.0f, 1);
}

void fn_1_16CB8(M731_CAMMOTION *cam, u16 camBit)
{
    if (fn_1_16D68(cam)) {
        Hu3DCameraMotionOn(cam->model.id, camBit);
    }
}

void fn_1_16D14(M731_CAMMOTION *cam)
{
    if (fn_1_16D68(cam)) {
        Hu3DCameraMotionOff(cam->model.id);
    }
}

u8 fn_1_16D68(M731_CAMMOTION *cam)
{
    return cam->model.id != -1;
}

/* Playback position from 0 to 1. */
float fn_1_16D9C(M731_CAMMOTION *cam)
{
    float max;
    if (cam->model.id == -1) {
        return 0.0f;
    }
    max = fn_1_21B20(&cam->model);
    return fn_1_21A34(&cam->model) / max;
}

/* Frees the camera model once the motion has ended. */
void fn_1_16E14(M731_CAMMOTION *cam)
{
    if (cam->model.id != -1 && fn_1_21D64(&cam->model)) {
        fn_1_20A18(&cam->model, -1);
    }
}

#ifdef __MWERKS__
asm void fn_1_16E74(M731_LISTENER *listener)
{
    nofralloc
    subi r3, r3, 4
    b fn_1_16E14
}
#else
void fn_1_16E74(M731_LISTENER *listener)
{
    fn_1_16E14((M731_CAMMOTION *)((u8 *)listener - 4));
}
#endif

#ifdef __MWERKS__
asm M731_CAMMOTION *fn_1_16E7C(M731_LISTENER *listener, s16 del)
{
    nofralloc
    subi r3, r3, 4
    b fn_1_16B9C
}
#else
M731_CAMMOTION *fn_1_16E7C(M731_LISTENER *listener, s16 del)
{
    return fn_1_16B9C((M731_CAMMOTION *)((u8 *)listener - 4), del);
}
#endif

/* Motion id for a data number, loading it the first time it is asked for. */

/* ---- debug.cpp ---- */


void fn_1_16E84(void) { }

void fn_1_16E88(void) { }

M731_DEBUGCAM *fn_1_16E8C(M731_DEBUGCAM *dbg)
{
    dbg->flag7 = 0;
    dbg->flag6 = 0;
    dbg->flag5 = 1;
    fn_1_142E4(&dbg->cam);
    return dbg;
}

void fn_1_16EF0(M731_DEBUGCAM *dbg, s32 a, s32 b) { }

M731_CAMERA *fn_1_16EF4(M731_CAMERA *dst, M731_CAMERA *src)
{
    *dst = *src;
    return dst;
}

/* ---- event.cpp: CEventBroadcaster and its std::map / std::set / priority_queue code ---- */

M731_BROADCASTER *lbl_1_bss_198;
void *lbl_1_bss_19C;

/* CEventReceiver vtables: slot 3 is OnEvent, pure in the base. */
void *lbl_1_data_980[4] = { NULL, NULL, fn_1_17D28, NULL };
void *lbl_1_data_990[4] = { NULL, NULL, fn_1_1B2E4, NULL };

#define M731_SET_END(set) ((M731_TREENODE *)&(set)->root)
#define M731_SET_PARENT(node, parent) ((node)->parentColor = (u32)(parent) | ((node)->parentColor & 1))

static inline M731_TREENODE *M731_TreeMin(M731_TREENODE *node)
{
    while (node->left) {
        node = node->left;
    }
    return node;
}

/* In-order successor; the header (end) follows the last node. */
static inline M731_TREENODE *M731_TreeNext(M731_TREENODE *node)
{
    M731_TREENODE *parent;
    if (node->right) {
        return M731_TreeMin(node->right);
    }
    while (node != (parent = M731_TREE_PARENT(node))->left) {
        node = parent;
    }
    return parent;
}

/* Links a new node under parent and rebalances. */
static inline void M731_TreeLink(u32 *size, M731_TREENODE **rootp, M731_TREENODE **leftmostp, M731_TREENODE *parent, u8 left,
    u8 leftmost, M731_TREENODE *node)
{
    node->right = NULL;
    node->left = NULL;
    M731_SET_PARENT(node, parent);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    (*size)++;
    fn_1_12EBC(node, *rootp);
    if (leftmost) {
        *leftmostp = node;
    }
}

static inline void M731_BroadcasterInit(M731_BROADCASTER *bc)
{
    u8 comp;
    u8 alloc;
    u8 qcomp;
    M731_VECTOR empty;
    fn_1_19070(&bc->channels, &comp, &alloc);
    empty.cap = 0;
    empty.size = 0;
    empty.data = NULL;
    fn_1_1BFE0(&bc->queue, &qcomp, &empty);
    fn_1_1B55C(&empty, 0);
    lbl_1_bss_198 = bc;
    bc->frame = 0;
    bc->time = 0.0f;
}

M731_BROADCASTER *fn_1_16F54(M731_BROADCASTER *bc)
{
    M731_BroadcasterInit(bc);
    return bc;
}

M731_EVQUEUE *fn_1_1700C(M731_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue && queue) {
            fn_1_1B55C(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_1393C(queue);
        }
    }
    return queue;
}

M731_EVQUEUE *fn_1_17074(M731_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue) {
            fn_1_1B55C(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_1393C(queue);
        }
    }
    return queue;
}

M731_VECTOR *fn_1_170D4(M731_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1B55C(vec, 0);
        if (del > 0) {
            fn_1_1393C(vec);
        }
    }
    return vec;
}

M731_TREE *fn_1_1712C(M731_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1873C(map, (M731_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_1393C(map);
        }
    }
    return map;
}

static inline void M731_BroadcasterKill(M731_BROADCASTER *bc)
{
    lbl_1_bss_198 = NULL;
    if (&bc->queue && &bc->queue && &bc->queue) {
        fn_1_1B55C(&bc->queue.events, 0);
    }
    if (bc && bc && bc->channels.root) {
        fn_1_1873C(&bc->channels, (M731_CHNODE *)bc->channels.root);
    }
}

M731_BROADCASTER *fn_1_171B0(M731_BROADCASTER *bc, s16 del)
{
    if (bc) {
        M731_BroadcasterKill(bc);
        if (del > 0) {
            fn_1_1393C(bc);
        }
    }
    return bc;
}

/* Subscribes value to channel ch, adding the channel the first time. */
void fn_1_1727C(M731_TREE *map, s32 ch, void *value)
{
    M731_INSRESULT result;
    M731_CHNODE *it;
    fn_1_18578(&it, map, &ch);
    if (it == (M731_CHNODE *)M731_TREE_END(map)) {
        M731_SET set;
        M731_CHPAIR pair;
        M731_CHPAIR copy;
        M731_INSRESULT ins;
        u8 comp;
        u8 alloc;
        fn_1_19750(&set, &comp, &alloc);
        fn_1_1B1AC(&pair, ch, &set);
        copy.ch = pair.ch;
        fn_1_1964C(&copy.set, &pair.set);
        fn_1_18F1C(&ins, map, &copy);
        it = ins.node;
        if (copy.set.root) {
            fn_1_190B0(&copy.set, copy.set.root);
        }
        if (pair.set.root) {
            fn_1_190B0(&pair.set, pair.set.root);
        }
        if (set.root) {
            fn_1_190B0(&set, set.root);
        }
    }
    fn_1_19510(&result, &it->set, &value);
}

M731_CHPAIR *fn_1_17428(M731_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_190B0(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_1393C(pair);
        }
    }
    return pair;
}

M731_CHPAIR *fn_1_174BC(M731_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_190B0(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_1393C(pair);
        }
    }
    return pair;
}

/* Unsubscribes value from every channel. */
void fn_1_17550(M731_TREE *map, void *value)
{
    M731_TREENODE *it = map->leftmost;
    M731_TREENODE *end = M731_TREE_END(map);
    while (it != end) {
        fn_1_184DC(&((M731_CHNODE *)it)->set, &value);
        fn_1_18684(&it);
    }
}

void *fn_1_175E0(void *owner)
{
    M731_BROADCASTER *bc;
    lbl_1_bss_19C = owner;
    bc = fn_1_1383C(sizeof(M731_BROADCASTER));
    if (bc) {
        M731_BroadcasterInit(bc);
    }
    return owner;
}

void *fn_1_176B4(void *owner, s16 del)
{
    if (owner) {
        M731_BROADCASTER *bc = lbl_1_bss_198;
        if (bc) {
            M731_BroadcasterKill(bc);
            fn_1_1393C(bc);
        }
        if (owner) {
            lbl_1_bss_19C = NULL;
        }
        if (del > 0) {
            fn_1_1393C(owner);
        }
    }
    return owner;
}

/* Advances the clock one frame and delivers the queued messages that are due. */
void fn_1_177B8(void)
{
    M731_BROADCASTER *bc = lbl_1_bss_198;
    float time;
    if (bc) {
        bc->frame++;
        time = fn_1_1B33C(bc->frame);
        bc->time = time;
        while (bc->queue.events.size) {
            M731_EVENT *event = bc->queue.events.data;
            if (event->time > time) {
                break;
            }
            fn_1_17888(bc, (M731_EVMSG *)event);
            fn_1_1BEC8(&bc->queue);
        }
    }
}

static inline void M731_Dispatch(M731_BROADCASTER *bc, M731_EVMSG *msg)
{
    M731_CHNODE *it;
    fn_1_18578(&it, &bc->channels, &msg->ch);
    if (it != (M731_CHNODE *)M731_TREE_END(&bc->channels) && it->set.size) {
        M731_EVFUNC func;
        M731_TREENODE *node;
        M731_TREENODE *end = M731_SET_END(&it->set);
        func.func = fn_1_17A50;
        func.msg = msg;
        for (node = it->set.leftmost; node != end; fn_1_18684(&node)) {
            func.func((M731_EVRECV *)node->key, func.msg);
        }
    }
    else {
        printf("CEventBroadcaster::WARNING\nlistener not found in ch.%d\n", msg->ch);
    }
}

void fn_1_17888(M731_BROADCASTER *bc, M731_EVMSG *msg)
{
    M731_Dispatch(bc, msg);
}

u8 fn_1_17A50(M731_EVRECV *recv, M731_EVMSG *msg)
{
    ((void (*)(M731_EVRECV *, M731_EVMSG *))recv->vtbl[3])(recv, msg);
    return 0;
}

static inline void M731_Send(M731_EVMSG *msg, float delay)
{
    M731_BROADCASTER *bc = lbl_1_bss_198;
    if (bc) {
        if (delay > 0.0f) {
            M731_EVENT event;
            float time = bc->time + delay;
            event.ch = msg->ch;
            event.p1 = msg->p1;
            event.p2 = msg->p2;
            event.time = time;
            fn_1_1BF4C(&bc->queue, &event);
        }
        else {
            M731_Dispatch(bc, msg);
        }
    }
}

void fn_1_17A90(M731_EVMSG *msg, float delay)
{
    M731_Send(msg, delay);
}

/* CEventReceiver ctor and dtor. */
M731_EVRECV *fn_1_17D0C(M731_EVRECV *recv)
{
    recv->vtbl = lbl_1_data_990;
    recv->vtbl = lbl_1_data_980;
    return recv;
}

M731_EVRECV *fn_1_17D28(M731_EVRECV *recv, s16 del)
{
    if (recv) {
        M731_BROADCASTER *bc;
        recv->vtbl = lbl_1_data_980;
        bc = lbl_1_bss_198;
        if (bc) {
            fn_1_17550(&bc->channels, recv);
        }
        if (recv) {
            recv->vtbl = lbl_1_data_990;
        }
        if (del > 0) {
            fn_1_1393C(recv);
        }
    }
    return recv;
}

void fn_1_17E14(M731_EVRECV *recv, s32 ch)
{
    fn_1_1727C(&lbl_1_bss_198->channels, ch, recv);
}

void fn_1_17E68(s32 ch, s32 p1, s32 p2, float delay)
{
    M731_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = p2;
    M731_Send(&msg, delay);
}

void fn_1_1812C(s32 ch, s32 p1, float delay)
{
    M731_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = 0;
    M731_Send(&msg, delay);
}

M731_TREE *fn_1_183E4(M731_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1873C(map, (M731_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_1393C(map);
        }
    }
    return map;
}

M731_SET *fn_1_18460(M731_SET *set, s16 del)
{
    if (set) {
        if (set->root) {
            fn_1_190B0(set, set->root);
        }
        if (del > 0) {
            fn_1_1393C(set);
        }
    }
    return set;
}

/* set::erase(value): 1 if it was there. */
u8 fn_1_184DC(M731_SET *set, void **value)
{
    M731_TREENODE *it;
    fn_1_19790(&it, set, value);
    if (it == M731_SET_END(set)) {
        return 0;
    }
    fn_1_1A290(set, &it);
    return 1;
}

/* map::find (signed keys). */
void fn_1_18578(M731_CHNODE **result, M731_TREE *map, s32 *ch)
{
    M731_CHNODE *node = (M731_CHNODE *)map->root;
    M731_CHNODE *lower = (M731_CHNODE *)M731_TREE_END(map);
    while (node) {
        if (!(node->ch < *ch)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == (M731_CHNODE *)M731_TREE_END(map) || *ch < lower->ch) {
        *result = (M731_CHNODE *)M731_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* iterator++ */
void fn_1_18684(M731_TREENODE **it)
{
    *it = M731_TreeNext(*it);
}

/* Destroys a channel subtree with its listener sets. */
void fn_1_1873C(M731_TREE *map, M731_CHNODE *node)
{
    if (node->left) {
        fn_1_1873C(map, node->left);
    }
    if (node->right) {
        fn_1_1873C(map, node->right);
    }
    fn_1_17428((M731_CHPAIR *)&node->ch, -1);
    fn_1_1393C(node);
}

void *fn_1_18F04(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_18F0C(void *tree)
{
    return tree;
}

void *fn_1_18F10(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_18F18(void *tree)
{
    return tree;
}

/* map::insert(pair) */
void fn_1_18F1C(M731_INSRESULT *result, M731_TREE *map, void *pair)
{
    M731_CHPAIR *value = pair;
    M731_CHNODE *found = NULL;
    M731_CHNODE *parent = (M731_CHNODE *)M731_TREE_END(map);
    M731_CHNODE *node = (M731_CHNODE *)map->root;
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
        result->node = fn_1_19878(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void *fn_1_19070(M731_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M731_TREE_END(map);
    return map;
}

void fn_1_190B0(M731_SET *set, M731_TREENODE *node)
{
    if (node->left) {
        fn_1_190B0(set, node->left);
    }
    if (node->right) {
        fn_1_190B0(set, node->right);
    }
    fn_1_1393C(node);
}

/* set::insert(value) */
void fn_1_19510(M731_INSRESULT *result, M731_SET *set, void **value)
{
    M731_TREENODE *found = NULL;
    M731_TREENODE *parent = M731_SET_END(set);
    M731_TREENODE *node = set->root;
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
        result->node = fn_1_199B8(set, parent, left, leftmost, value);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

/* set copy constructor */
M731_SET *fn_1_1964C(M731_SET *dst, M731_SET *src)
{
    dst->size = src->size;
    dst->root = src->root;
    dst->leftmost = src->leftmost;
    if (src->root) {
        dst->root = fn_1_19B04(dst, src->root);
        M731_SET_PARENT(dst->root, M731_SET_END(dst));
        dst->leftmost = M731_TreeMin(dst->root);
    }
    else {
        dst->leftmost = M731_SET_END(dst);
    }
    return dst;
}

void *fn_1_19750(M731_SET *set, u8 *comp, u8 *alloc)
{
    set->size = 0;
    set->root = NULL;
    set->leftmost = M731_SET_END(set);
    return set;
}

/* set::find */
void fn_1_19790(M731_TREENODE **result, M731_SET *set, void **value)
{
    M731_TREENODE *node = set->root;
    M731_TREENODE *lower = M731_SET_END(set);
    while (node) {
        if (!(node->key < (u32)*value)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M731_SET_END(set) || (u32)*value < lower->key) {
        *result = M731_SET_END(set);
    }
    else {
        *result = lower;
    }
}

M731_CHNODE *fn_1_19878(M731_TREE *map, M731_CHNODE *parent, u8 left, u8 leftmost, void *pair)
{
    M731_CHNODE *node;
    if (map->size > (u32)-2) {
        fprintf(M731_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1383C(sizeof(M731_CHNODE));
    if (node == NULL) {
        fprintf(M731_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    fn_1_1B3E8(&map->root, (M731_CHPAIR *)&node->ch, pair);
    M731_TreeLink(&map->size, &map->root, &map->leftmost, (M731_TREENODE *)parent, left, leftmost, (M731_TREENODE *)node);
    return node;
}

M731_TREENODE *fn_1_199B8(M731_SET *set, M731_TREENODE *parent, u8 left, u8 leftmost, void **value)
{
    M731_TREENODE *node;
    if (set->size > (u32)-2) {
        fprintf(M731_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1383C(0x10);
    if (node == NULL) {
        fprintf(M731_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = (u32)*value;
    }
    M731_TreeLink(&set->size, &set->root, &set->leftmost, parent, left, leftmost, node);
    return node;
}

/* Copies a listener subtree. */
M731_TREENODE *fn_1_19B04(M731_SET *set, M731_TREENODE *src)
{
    M731_TREENODE *node = fn_1_1383C(0x10);
    if (node == NULL) {
        fprintf(M731_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    node->right = NULL;
    node->left = NULL;
    node->key = src->key;
    node->parentColor = (node->parentColor & ~1) | (src->parentColor & 1);
    if (src->left) {
        node->left = fn_1_19B04(set, src->left);
        M731_SET_PARENT(node->left, node);
    }
    if (src->right) {
        node->right = fn_1_19B04(set, src->right);
        M731_SET_PARENT(node->right, node);
    }
    return node;
}

void fn_1_1A1F4(u32 *parentColor, u8 red)
{
    if (red) {
        *parentColor |= 1;
    }
    else {
        *parentColor &= ~1;
    }
}

void fn_1_1A220(M731_TREENODE *node, u8 red)
{
    if (red) {
        node->parentColor |= 1;
    }
    else {
        node->parentColor &= ~1;
    }
}

u8 fn_1_1A24C(M731_TREENODE *node)
{
    return (node->parentColor & 1) != 0;
}

void fn_1_1A27C(u32 *parentColor, M731_TREENODE *parent)
{
    *parentColor = (u32)parent | (*parentColor & 1);
}

/* set::erase(iterator) */
void fn_1_1A290(M731_SET *set, M731_TREENODE **it)
{
    M731_TREENODE *node = *it;
    if (*it == set->leftmost) {
        *it = M731_TreeNext(*it);
        set->leftmost = *it;
    }
    fn_1_1A3CC(node, set->root);
    fn_1_1393C(node);
    set->size--;
}

/* Unlinks z from the tree whose root is given and restores the red-black rules. */
void fn_1_1A3CC(M731_TREENODE *z, M731_TREENODE *root)
{
    M731_TREENODE *y = z;
    M731_TREENODE *x;
    M731_TREENODE *xParent;
    M731_TREENODE *w;
    M731_TREENODE *zParent;
    u32 color;

    if (y->left == NULL) {
        x = y->right;
    }
    else if (y->right == NULL) {
        x = y->left;
    }
    else {
        y = M731_TreeMin(y->right);
        x = y->right;
    }
    zParent = M731_TREE_PARENT(z);
    if (y != z) {
        M731_SET_PARENT(z->left, y);
        y->left = z->left;
        if (y != z->right) {
            xParent = M731_TREE_PARENT(y);
            if (x) {
                M731_SET_PARENT(x, xParent);
            }
            xParent->left = x;
            y->right = z->right;
            M731_SET_PARENT(z->right, y);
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
            M731_SET_PARENT(x, xParent);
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
    if (M731_TREE_RED(z)) {
        return;
    }
    while (x != root && (x == NULL || !M731_TREE_RED(x))) {
        if (x == xParent->left) {
            w = xParent->right;
            if (M731_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_133C4(xParent, &root);
                w = xParent->right;
            }
            if ((w->left == NULL || !M731_TREE_RED(w->left)) && (w->right == NULL || !M731_TREE_RED(w->right))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M731_TREE_PARENT(xParent);
            }
            else {
                if (w->right == NULL || !M731_TREE_RED(w->right)) {
                    if (w->left) {
                        w->left->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_132FC(w, &root);
                    w = xParent->right;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->right) {
                    w->right->parentColor &= ~1;
                }
                fn_1_133C4(xParent, &root);
                break;
            }
        }
        else {
            w = xParent->left;
            if (M731_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_132FC(xParent, &root);
                w = xParent->left;
            }
            if ((w->right == NULL || !M731_TREE_RED(w->right)) && (w->left == NULL || !M731_TREE_RED(w->left))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M731_TREE_PARENT(xParent);
            }
            else {
                if (w->left == NULL || !M731_TREE_RED(w->left)) {
                    if (w->right) {
                        w->right->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_133C4(w, &root);
                    w = xParent->left;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->left) {
                    w->left->parentColor &= ~1;
                }
                fn_1_132FC(xParent, &root);
                break;
            }
        }
    }
    if (x) {
        x->parentColor &= ~1;
    }
}

void *fn_1_1B1AC(void *pair, s32 ch, M731_SET *set)
{
    M731_CHPAIR *p = pair;
    p->ch = ch;
    fn_1_1964C(&p->set, set);
    return p;
}

M731_SET *fn_1_1B204(M731_SET *set, s16 del)
{
    if (set) {
        if (set && set->root) {
            fn_1_190B0(set, set->root);
        }
        if (del > 0) {
            fn_1_1393C(set);
        }
    }
    return set;
}

void *fn_1_1B288(void *owner, s16 del)
{
    if (owner) {
        lbl_1_bss_19C = NULL;
        if (del > 0) {
            fn_1_1393C(owner);
        }
    }
    return owner;
}

M731_EVRECV *fn_1_1B2E4(M731_EVRECV *recv, s16 del)
{
    if (recv) {
        recv->vtbl = lbl_1_data_990;
        if (del > 0) {
            fn_1_1393C(recv);
        }
    }
    return recv;
}

/* Frames to seconds. */
float fn_1_1B33C(float frames)
{
    return 0.016666666666666666 * frames;
}

void fn_1_1B354(void *alloc) { }
void fn_1_1B358(void *alloc) { }
void fn_1_1B35C(void *alloc) { }
void fn_1_1B360(void *alloc) { }
void fn_1_1B364(void *alloc) { }

void fn_1_1B368(void *alloc, void *ptr)
{
    fn_1_1393C(ptr);
}

void fn_1_1B390(void *alloc) { }

void fn_1_1B394(void *alloc, void *ptr)
{
    fn_1_1393C(ptr);
}

void fn_1_1B3BC(void *alloc, void *pair)
{
    fn_1_17428(pair, -1);
}

void fn_1_1B3E8(void *alloc, M731_CHPAIR *dst, M731_CHPAIR *src)
{
    if (dst) {
        fn_1_1B43C(dst, src);
    }
}

void *fn_1_1B43C(M731_CHPAIR *dst, M731_CHPAIR *src)
{
    dst->ch = src->ch;
    fn_1_1B488(&dst->set, &src->set);
    return dst;
}

M731_SET *fn_1_1B488(M731_SET *dst, M731_SET *src)
{
    fn_1_1964C(dst, src);
    return dst;
}

void fn_1_1B4C4(void *alloc, u32 *ptr, u32 *value)
{
    if (ptr) {
        *ptr = *value;
    }
}

void *fn_1_1B4F8(void *alloc, u32 num)
{
    void *ptr = fn_1_1383C(num * 16);
    if (ptr == NULL) {
        fprintf(M731_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    return ptr;
}

void *fn_1_1B55C(M731_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1B5E8(vec);
        if (vec->data) {
            fn_1_1393C(vec->data);
        }
        if (del > 0) {
            fn_1_1393C(vec);
        }
    }
    return vec;
}

void fn_1_1B5E8(M731_VECTOR *vec)
{
    vec->size = 0;
}

/* vector::assign(first, last) into an empty vector */
void fn_1_1B644(M731_VECTOR *vec, M731_EVENT *first, M731_EVENT *last, u8 *alloc)
{
    u32 num = last - first;
    if (num) {
        M731_EVENT *data;
        u32 i;
        if (num > 0x0FFFFFFF) {
            fprintf(M731_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_1383C(num * sizeof(M731_EVENT));
        if (data == NULL) {
            fprintf(M731_STDERR, "Memory allocation failure");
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

void fn_1_1B7C4(M731_VECTOR *vec, M731_EVENT *pos, s32 num, M731_EVENT *value)
{
    M731_VectorInsert(vec, pos, num, value, sizeof(M731_EVENT), 0x0FFFFFFF);
}

/* priority_queue::pop */
void fn_1_1BEC8(M731_EVQUEUE *queue)
{
    u8 comp = queue->comp;
    M731_EVENT *data = queue->events.data;
    fn_1_1C1EC(data, data + queue->events.size, &comp);
    queue->events.size--;
}

/* priority_queue::push */
void fn_1_1BF4C(M731_EVQUEUE *queue, M731_EVENT *event)
{
    u8 comp;
    M731_EVENT *data;
    fn_1_1B7C4(&queue->events, (M731_EVENT *)queue->events.data + queue->events.size, 1, event);
    comp = queue->comp;
    data = queue->events.data;
    fn_1_1C0C4(data, data + queue->events.size, &comp);
}

M731_EVQUEUE *fn_1_1BFE0(M731_EVQUEUE *queue, u8 *comp, M731_VECTOR *src)
{
    u8 alloc;
    u8 heapComp;
    M731_EVENT *data;
    queue->events.cap = 0;
    queue->events.size = 0;
    queue->events.data = NULL;
    data = src->data;
    fn_1_1B644(&queue->events, data, data + src->size, &alloc);
    queue->comp = *comp;
    heapComp = queue->comp;
    data = queue->events.data;
    fn_1_1C310(data, data + queue->events.size, &heapComp);
    return queue;
}

/* push_heap: the earliest time on top. */
void fn_1_1C0C4(M731_EVENT *first, M731_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 hole;
    s32 parent;
    M731_EVENT value;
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
void fn_1_1C1EC(M731_EVENT *first, M731_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    M731_EVENT value;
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
        fn_1_1C498(first, num, 0, &value, comp);
    }
}

/* make_heap */
void fn_1_1C310(M731_EVENT *first, M731_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 parent;
    if (num < 2) {
        return;
    }
    for (parent = (num - 2) / 2;; parent--) {
        s32 child = 2 * parent + 2;
        M731_EVENT value;
        if (child == num || first[child].time > first[child - 1].time) {
            child--;
        }
        if (first[parent].time > first[child].time) {
            value = first[parent];
            first[parent] = first[child];
            fn_1_1C498(first, num, child, &value, comp);
        }
        if (parent == 0) {
            break;
        }
    }
}

/* Sifts value down from hole. */
void fn_1_1C498(M731_EVENT *first, s32 len, s32 hole, M731_EVENT *value, u8 *comp)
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

M731_GOBJMAN *lbl_1_bss_44;

void *lbl_1_data_A10[4] = { NULL, NULL, fn_1_1C6A4, NULL };
void *lbl_1_data_A88[4] = { NULL, NULL, fn_1_1EBB0, NULL };

void *fn_1_1C584(void *a, void *b)
{
    return b;
}

void fn_1_1C58C(char *msg)
{
    fprintf(M731_STDERR, msg);
    fn_800F6464();
}

/* CEventListener: a list node in the game object manager under its event id. */
M731_LISTENER *fn_1_1C5C8(M731_LISTENER *obj, s32 eventId)
{
    fn_1_1EC68(&obj->node);
    obj->vtbl = lbl_1_data_A10;
    obj->eventId = eventId;
    fn_1_1CA4C(lbl_1_bss_44, obj);
    return obj;
}

M731_LISTENER *fn_1_1C64C(M731_LISTENER *obj, s16 del)
{
    if (obj) {
        fn_1_1EC74(&obj->node, 0);
        if (del > 0) {
            fn_1_1393C(obj);
        }
    }
    return obj;
}

M731_LISTENER *fn_1_1C6A4(M731_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_A10;
        if (obj) {
            fn_1_1EC74(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_1393C(obj);
        }
    }
    return obj;
}

M731_GOBJMAN *fn_1_1C710(M731_GOBJMAN *man)
{
    u8 comp[6];
    lbl_1_bss_44 = man;
    fn_1_1DF04(&man->lists, &comp[4], &comp[5]);
    fn_1_1E504(&man->pre, &comp[2], &comp[3]);
    fn_1_1E504(&man->post, &comp[0], &comp[1]);
    return man;
}

M731_TREE *fn_1_1C79C(M731_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1DF44(map, map->root);
        }
        if (del > 0) {
            fn_1_1393C(map);
        }
    }
    return map;
}

/* Deletes every object still registered, then the lists and the hooks. */
M731_GOBJMAN *fn_1_1C820(M731_GOBJMAN *man, s16 del)
{
    if (man) {
        M731_TREENODE *it = man->lists.leftmost;
        M731_TREENODE *end = M731_TREE_END(&man->lists);
        while (it != end) {
            M731_LINKNODE *head = it->value;
            M731_LINKNODE *head2;
            while (!(head->next == head && head->next == head->prev)) {
                M731_LISTENER *obj = (M731_LISTENER *)head->prev;
                if (obj) {
                    ((void *(*)(M731_LISTENER *, s16))obj->vtbl[2])(obj, 1);
                }
            }
            head2 = it->value;
            if (head2) {
                fn_1_1EC74(head2, 0);
                fn_1_1393C(head2);
            }
            fn_1_18684(&it);
        }
        if (&man->post && &man->post && man->post.root) {
            fn_1_1DF44(&man->post, man->post.root);
        }
        if (&man->pre && &man->pre && man->pre.root) {
            fn_1_1DF44(&man->pre, man->pre.root);
        }
        if (man && man && man->lists.root) {
            fn_1_1D944(&man->lists, man->lists.root);
        }
        if (man) {
            lbl_1_bss_44 = NULL;
        }
        if (del > 0) {
            fn_1_1393C(man);
        }
    }
    return man;
}

/* Adds obj to the list of its event id, making the list the first time. */
void fn_1_1CA4C(M731_GOBJMAN *man, M731_LISTENER *obj)
{
    M731_TREENODE *it;
    s32 id = obj->eventId;
    fn_1_1D4C0(&it, &man->lists, &id);
    if (it == M731_TREE_END(&man->lists)) {
        M731_LINKNODE *head = fn_1_1383C(sizeof(M731_LINKNODE));
        M731_TREEPAIR pair;
        M731_INSRESULT result;
        if (head) {
            fn_1_1EC68(head);
        }
        pair.key = obj->eventId;
        pair.value = head;
        fn_1_1DDB0(&result, &man->lists, &pair);
        it = result.node;
    }
    fn_1_1ED2C(&obj->node, it->value);
}

void fn_1_1CB34(M731_LINKNODE *node)
{
    M731_LISTENER *obj = (M731_LISTENER *)node;
    ((void (*)(M731_LISTENER *))obj->vtbl[3])(obj);
}

/* Runs one event id: its pre hook, every object's update, its post hook. */
void fn_1_1CB68(M731_GOBJMAN *man, M731_TREEPAIR *pair)
{
    s32 id = pair->key;
    M731_TREENODE *it;
    if (fn_1_1D120(id)) {
        fn_1_1D838(&it, &man->pre, &id);
        if (it != M731_TREE_END(&man->pre)) {
            ((void (*)(void))fn_1_1D5CC(&man->pre, &id)->value)();
        }
        fn_1_1E9AC(pair->value, fn_1_1CB34);
        fn_1_1D838(&it, &man->post, &id);
        if (it != M731_TREE_END(&man->post)) {
            ((void (*)(void))fn_1_1D5CC(&man->post, &id)->value)();
        }
    }
}

/* Runs every event id in order. */
void fn_1_1CCD4(void)
{
    M731_GOBJMAN *man = lbl_1_bss_44;
    M731_TREENODE *it = man->lists.leftmost;
    M731_TREENODE *end = M731_TREE_END(&man->lists);
    while (it != end) {
        fn_1_1CB68(man, (M731_TREEPAIR *)&it->key);
        fn_1_18684(&it);
    }
}

static inline void M731_HookSet(M731_TREE *map, s32 id, void (*func)(void))
{
    if (func == NULL) {
        fn_1_1D6F4(map, &id);
    }
    else {
        M731_TREENODE *it;
        fn_1_1D838(&it, map, &id);
        if (it == M731_TREE_END(map)) {
            M731_TREEPAIR pair;
            M731_INSRESULT result;
            pair.key = id;
            pair.value = func;
            fn_1_1E3B0(&result, map, &pair);
        }
        else {
            fn_1_1D5CC(map, &id)->value = func;
        }
    }
}

void fn_1_1CE84(s32 id, void (*func)(void))
{
    M731_HookSet(&lbl_1_bss_44->pre, id, func);
}

void fn_1_1CF8C(s32 id, void (*func)(void))
{
    M731_HookSet(&lbl_1_bss_44->post, id, func);
}

static inline M731_LINKNODE *M731_ListGet(s32 id)
{
    M731_GOBJMAN *man = lbl_1_bss_44;
    M731_TREENODE *it;
    fn_1_1D4C0(&it, &man->lists, &id);
    if (it == M731_TREE_END(&man->lists)) {
        return NULL;
    }
    return it->value;
}

M731_LINKNODE *fn_1_1D094(s32 id)
{
    return M731_ListGet(id);
}

/* Number of objects with the event id. */
s32 fn_1_1D120(s32 id)
{
    M731_LINKNODE *head = M731_ListGet(id);
    M731_LINKNODE *node;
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
void fn_1_1D214(s32 id, M731_VECTOR *out)
{
    M731_LINKNODE *head;
    M731_LINKNODE *node;
    out->size = 0;
    head = M731_ListGet(id);
    if (head) {
        for (node = head->next; node != head; node = node->next) {
            fn_1_1597C(out, (u32 *)out->data + out->size, 1, (u32 *)&node);
        }
    }
}

M731_TREE *fn_1_1D344(M731_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1DF44(map, map->root);
        }
        if (del > 0) {
            fn_1_1393C(map);
        }
    }
    return map;
}

M731_TREE *fn_1_1D3C0(M731_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1D944(map, map->root);
        }
        if (del > 0) {
            fn_1_1393C(map);
        }
    }
    return map;
}

M731_TREE *fn_1_1D444(M731_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1D944(map, map->root);
        }
        if (del > 0) {
            fn_1_1393C(map);
        }
    }
    return map;
}

/* map<s32, ...>::find */
static inline void M731_MapFindS32(M731_TREENODE **result, M731_TREE *map, s32 *key)
{
    M731_TREENODE *node = map->root;
    M731_TREENODE *lower = M731_TREE_END(map);
    while (node) {
        if (!((s32)node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M731_TREE_END(map) || *key < (s32)lower->key) {
        *result = M731_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* map<s32, ...>::insert: the parent for a new key, or the node holding it. */
static inline M731_TREENODE *M731_MapInsertPosS32(M731_TREE *map, s32 key, M731_TREENODE **parentp, u8 *leftp, u8 *leftmostp)
{
    M731_TREENODE *found = NULL;
    M731_TREENODE *parent = M731_TREE_END(map);
    M731_TREENODE *node = map->root;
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

void fn_1_1D4C0(M731_TREENODE **result, M731_TREE *map, s32 *key)
{
    M731_MapFindS32(result, map, key);
}

/* operator[] */
M731_TREEPAIR *fn_1_1D5CC(M731_TREE *map, s32 *key)
{
    M731_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M731_TREENODE *found = M731_MapInsertPosS32(map, *key, &parent, &left, &leftmost);
    if (found == NULL) {
        M731_TREEPAIR pair;
        pair.key = *key;
        pair.value = NULL;
        return (M731_TREEPAIR *)&fn_1_1E6AC(map, parent, left, leftmost, &pair)->key;
    }
    return (M731_TREEPAIR *)&found->key;
}

/* erase(key) */
u8 fn_1_1D6F4(M731_TREE *map, s32 *key)
{
    M731_TREENODE *it;
    M731_MapFindS32(&it, map, key);
    if (it == M731_TREE_END(map)) {
        return 0;
    }
    fn_1_1E814(map, &it);
    return 1;
}

void fn_1_1D838(M731_TREENODE **result, M731_TREE *map, s32 *key)
{
    M731_MapFindS32(result, map, key);
}

void fn_1_1D944(M731_TREE *map, M731_TREENODE *node)
{
    if (node->left) {
        fn_1_1D944(map, node->left);
    }
    if (node->right) {
        fn_1_1D944(map, node->right);
    }
    fn_1_1393C(node);
}

void *fn_1_1DDA4(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1DDAC(void *tree)
{
    return tree;
}

void fn_1_1DDB0(M731_INSRESULT *result, M731_TREE *map, M731_TREEPAIR *pair)
{
    M731_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M731_TREENODE *found = M731_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1E544(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1DF04(M731_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M731_TREE_END(map);
}

void fn_1_1DF44(M731_TREE *map, M731_TREENODE *node)
{
    if (node->left) {
        fn_1_1DF44(map, node->left);
    }
    if (node->right) {
        fn_1_1DF44(map, node->right);
    }
    fn_1_1393C(node);
}

void *fn_1_1E3A4(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1E3AC(void *tree)
{
    return tree;
}

void fn_1_1E3B0(M731_INSRESULT *result, M731_TREE *map, M731_TREEPAIR *pair)
{
    M731_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M731_TREENODE *found = M731_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1E6AC(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1E504(M731_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M731_TREE_END(map);
}

static inline M731_TREENODE *M731_MapNodeNew(M731_TREE *map, M731_TREENODE *parent, u8 left, u8 leftmost, M731_TREEPAIR *pair)
{
    M731_TREENODE *node;
    if (map->size > (u32)-2) {
        fprintf(M731_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1383C(sizeof(M731_TREENODE));
    if (node == NULL) {
        fprintf(M731_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M731_TreeLink(&map->size, &map->root, &map->leftmost, parent, left, leftmost, node);
    return node;
}

M731_TREENODE *fn_1_1E544(M731_TREE *map, M731_TREENODE *parent, u8 left, u8 leftmost, M731_TREEPAIR *pair)
{
    return M731_MapNodeNew(map, parent, left, leftmost, pair);
}

M731_TREENODE *fn_1_1E6AC(M731_TREE *map, M731_TREENODE *parent, u8 left, u8 leftmost, M731_TREEPAIR *pair)
{
    return M731_MapNodeNew(map, parent, left, leftmost, pair);
}

/* erase(iterator) */
void fn_1_1E814(M731_TREE *map, M731_TREENODE **it)
{
    M731_TREENODE *node = *it;
    if (*it == map->leftmost) {
        *it = M731_TreeNext(*it);
        map->leftmost = *it;
    }
    fn_1_1A3CC(node, map->root);
    fn_1_1393C(node);
    map->size--;
}

void *fn_1_1E950(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_44 = NULL;
        if (del > 0) {
            fn_1_1393C(obj);
        }
    }
    return obj;
}

/* Calls func on every node; each node is moved back to the list first, so func may unlink it. */
void fn_1_1E9AC(M731_LINKNODE *list, void (*func)(M731_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M731_LINKNODE tmp;
        fn_1_1EC68(&tmp);
        fn_1_1ED5C(list, &tmp);
        while (!(tmp.next == &tmp && tmp.next == tmp.prev)) {
            M731_LINKNODE *node = tmp.next;
            fn_1_1ECD8(node);
            fn_1_1ED2C(node, list);
            func(node);
        }
        fn_1_1EC74(&tmp, 0);
    }
}

M731_LINKNODE *fn_1_1EA9C(M731_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EC74(node, 0);
        if (del > 0) {
            fn_1_1393C(node);
        }
    }
    return node;
}

void fn_1_1EAF4(void *alloc) { }
void fn_1_1EAF8(void *alloc) { }
void fn_1_1EAFC(void *alloc) { }
void fn_1_1EB00(void *alloc) { }

void fn_1_1EB04(void *alloc, void *ptr)
{
    fn_1_1393C(ptr);
}

void fn_1_1EB2C(void *alloc) { }

void fn_1_1EB30(void *alloc, void *ptr)
{
    fn_1_1393C(ptr);
}

void fn_1_1EB58(void *alloc) { }

/* A model drawn by a hook function: vtbl[3](self, mtx) draws it. */
M731_HOOKOBJ *fn_1_1EB5C(M731_HOOKOBJ *obj)
{
    fn_1_20698(&obj->model, fn_1_1EC24);
    obj->vtbl = lbl_1_data_A88;
    fn_1_20FA0(&obj->model, obj);
    return obj;
}

M731_HOOKOBJ *fn_1_1EBB0(M731_HOOKOBJ *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_A88;
        if (obj && obj) {
            fn_1_20A18(&obj->model, -1);
        }
        if (del > 0) {
            fn_1_1393C(obj);
        }
    }
    return obj;
}

void fn_1_1EC24(HU3D_MODEL *model, Mtx *mtx)
{
    M731_HOOKOBJ *obj = model->hookData;
    ((void (*)(M731_HOOKOBJ *, Mtx *))obj->vtbl[3])(obj, mtx);
}

/* ---- texture helpers ---- */

void fn_1_1EC68(M731_LINKNODE *node)
{
    node->next = node;
    node->prev = node;
}

M731_LINKNODE *fn_1_1EC74(M731_LINKNODE *node, s16 del)
{
    if (node) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        if (del > 0) {
            fn_1_1393C(node);
        }
    }
    return node;
}

void fn_1_1ECD8(M731_LINKNODE *node)
{
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = node;
    node->prev = node;
}

/* Links node right after head. */
void fn_1_1ECFC(M731_LINKNODE *node, M731_LINKNODE *head)
{
    node->prev = head;
    node->next = head->next;
    head->next->prev = node;
    head->next = node;
}

/* Links node right before head (the end of the list). */
void fn_1_1ED2C(M731_LINKNODE *node, M731_LINKNODE *head)
{
    node->next = head;
    node->prev = head->prev;
    head->prev->next = node;
    head->prev = node;
}

/* Moves every node of src to the end of dst. */
void fn_1_1ED5C(M731_LINKNODE *src, M731_LINKNODE *dst)
{
    if (!(src->next == src && src->next == src->prev)) {
        M731_LINKNODE *first = src->next;
        M731_LINKNODE *last = src->prev;
        src->next = src;
        src->prev = src;
        first->prev = dst->prev;
        last->next = dst;
        dst->prev->next = first;
        dst->prev = last;
    }
}

/* list::sort(comp) */
void fn_1_1EDE4(M731_LINKNODE *list, u8 (*comp)(M731_LINKNODE *, M731_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M731_LINKNODE *node;
        M731_LINKNODE *prev;
        list->prev->next = NULL;
        node = fn_1_1EE9C(comp, list->next);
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
M731_LINKNODE *fn_1_1EE9C(u8 (*comp)(M731_LINKNODE *, M731_LINKNODE *), M731_LINKNODE *list)
{
    M731_LINKNODE *second;
    if (list == NULL) {
        return NULL;
    }
    if (list->next == NULL) {
        return list;
    }
    second = fn_1_1F544(&list);
    list = fn_1_1EE9C(comp, list);
    second = fn_1_1EE9C(comp, second);
    return fn_1_1F598(comp, list, second);
}

/* Splits the chain in half and returns the second half. */
M731_LINKNODE *fn_1_1F544(M731_LINKNODE **list)
{
    M731_LINKNODE *fast = *list;
    M731_LINKNODE *second;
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

M731_LINKNODE *fn_1_1F598(u8 (*comp)(M731_LINKNODE *, M731_LINKNODE *), M731_LINKNODE *a, M731_LINKNODE *b)
{
    M731_LINKNODE head;
    M731_LINKNODE *tail = &head;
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

M731_DTORLINK lbl_1_bss_1A0;
M731_LINKNODE lbl_1_bss_1AC;
s32 lbl_1_bss_1B4;
static inline M731_LISTENER *M731_ListFirst(void)
{
    M731_LINKNODE *node = lbl_1_bss_1AC.prev;
    M731_LINKNODE *n = node;
    return (M731_LISTENER *)n;
}
void fn_1_1F644(s32 ch)
{
    M731_LISTENER *it = M731_ListFirst();
    M731_LINKNODE *end = &lbl_1_bss_1AC;

    lbl_1_bss_1B4 = ch;
    while ((M731_LINKNODE *)it != end) {
        it->eventId |= 1 << ch;
        ((void (*)(M731_LISTENER *, s32))it->vtbl[3])(it, ch);
        {
            M731_LINKNODE *next = it->node.prev;
            it = (M731_LISTENER *)next;
        }
    }
}

BOOL fn_1_1F6DC(void)
{
    M731_LISTENER *it = M731_ListFirst();
    M731_LINKNODE *end = &lbl_1_bss_1AC;

    while ((M731_LINKNODE *)it != end) {
        s32 ch = lbl_1_bss_1B4;
        if (it->eventId & (1 << ch)) {
            return FALSE;
        }
        {
            M731_LINKNODE *next = it->node.prev;
            it = (M731_LISTENER *)next;
        }
    }
    return TRUE;
}

void fn_1_1F768(void)
{
    M731_LISTENER *it = M731_ListFirst();
    M731_LINKNODE *end = &lbl_1_bss_1AC;

    while ((M731_LINKNODE *)it != end) {
        ((void (*)(M731_LISTENER *))it->vtbl[4])(it);
        {
            M731_LINKNODE *next = it->node.prev;
            it = (M731_LISTENER *)next;
        }
    }
}

void fn_1_1F7D8(void)
{
    u8 empty;

    do {
        M731_LINKNODE *node = lbl_1_bss_1AC.next;
        M731_LISTENER *last = (M731_LISTENER *)node;
        if (last) {
            last = ((M731_LISTENER * (*)(M731_LISTENER *, s16)) last->vtbl[2])(last, 1);
        }
        empty = 0;
        if (lbl_1_bss_1AC.prev == &lbl_1_bss_1AC && lbl_1_bss_1AC.prev == lbl_1_bss_1AC.next) {
            empty = 1;
        }
    } while (!empty);
}

s32 fn_1_1F8A0(void)
{
    return lbl_1_bss_1B4;
}

void fn_1_1F8B0(void)
{
    M731_LINKNODE *head = &lbl_1_bss_1AC;
    fn_1_1EC68(head);
    fn_1_1366C(head, (void (*)(void *, s32))fn_1_1F908, &lbl_1_bss_1A0);
}

M731_LINKNODE *fn_1_1F908(M731_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1EC74(node, 0);
        if (del > 0) {
            fn_1_1393C(node);
        }
    }
    return node;
}








/* ---- minigame_core.cpp ---- */

M731_MGCORE *lbl_1_bss_48;
u8 lbl_1_bss_1C4;
u8 lbl_1_bss_1C5;
s32 lbl_1_bss_1BC;

void *lbl_1_data_A98[6] = { NULL, NULL, fn_1_1F9E4, NULL, fn_1_20498, NULL };

#define M731_GW_MGNO (*(u16 *)((u8 *)&GwSystem + 0x40))

M731_MGCORE *fn_1_1F960(M731_MGCORE *core)
{
    s32 i;
    lbl_1_bss_48 = core;
    core->vtbl = lbl_1_data_A98;
    core->timer = 0;
    core->retVal = 1;
    fn_1_24CBC();
    for (i = 0; i < 8; i++) {
        core->players[i] = -1;
    }
    return core;
}

/* On a minigame that is not a 1-player one, the players listed as winners get unk32 = 10. */
M731_MGCORE *fn_1_1F9E4(M731_MGCORE *core, s16 del)
{
    if (core) {
        core->vtbl = lbl_1_data_A98;
        if (MgDataTbl[M731_GW_MGNO].type != 3) {
            M731_MGCORE *cur = lbl_1_bss_48;
            s32 i;
            for (i = 0; i < 8; i++) {
                s32 player = cur->players[i];
                if (player >= 0 && !_CheckFlag(0x10010)) {
                    GwPlayer[player].unk32 = 10;
                }
            }
        }
        if (core) {
            lbl_1_bss_48 = NULL;
        }
        if (del > 0) {
            fn_1_1393C(core);
        }
    }
    return core;
}

void fn_1_1FAEC(M731_MGCORE *core, s32 objMax, s32 prio)
{
    OMOBJMAN *objman = omInitObjMan(objMax, prio);
    omGameSysInit(objman);
    ((void (*)(M731_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_1FBEC);
}

void fn_1_1FB70(M731_MGCORE *core)
{
    OMOBJMAN *objman = MgActorObjectSetup();
    ((void (*)(M731_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_1FBEC);
}

/* Leave the music playing on exit. */
void fn_1_1FBD8(void)
{
    lbl_1_bss_1C5 = 1;
}

void fn_1_1FBEC(OMOBJ *obj)
{
    if (omSysExitReq && !WipeCheckEnd()) {
        fn_1_202A8();
        if (!lbl_1_bss_1C5) {
            HuAudFadeOut(1000);
        }
        obj->objFunc = fn_1_1FCFC;
    }
    else {
        fn_1_1FC90(lbl_1_bss_48);
    }
}

static inline u8 M731_CoreUpdate(M731_MGCORE *core)
{
    u8 done;
    ((void (*)(M731_MGCORE *))core->vtbl[4])(core);
    done = FALSE;
    if (core->timer > 0 && --core->timer == 0) {
        done = TRUE;
    }
    return done;
}

u8 fn_1_1FC90(M731_MGCORE *core)
{
    return M731_CoreUpdate(core);
}

void fn_1_1FCFC(OMOBJ *obj)
{
    M731_MGCORE *core = lbl_1_bss_48;
    if (WipeCheckEnd()) {
        M731_CoreUpdate(core);
    }
    else {
        s32 ret;
        ((void (*)(M731_MGCORE *))core->vtbl[5])(core);
        if (core) {
            ((void *(*)(M731_MGCORE *, s16))core->vtbl[2])(core, 1);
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
void fn_1_1FDF8(s32 player)
{
    s32 *players = lbl_1_bss_48->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (players[i] < 0) {
            players[i] = player;
            break;
        }
    }
}

BOOL fn_1_1FE6C(s32 player)
{
    s32 *players = lbl_1_bss_48->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (player == players[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_1FEE0(void)
{
    M731_MGCORE *core = lbl_1_bss_48;
    core->gmesId = GMesCreate(2, 0);
}

void fn_1_1FF40(void)
{
    M731_MGCORE *core = lbl_1_bss_48;
    core->gmesId = GMesCreate(2, 1);
}

BOOL fn_1_1FFA0(void)
{
    M731_MGCORE *core = lbl_1_bss_48;
    BOOL done = FALSE;
    if (!GMesStatGet(-1) && core->timer == 0) {
        done = TRUE;
    }
    return done;
}

/* Shows the winners, sorted by team then by player. */
void fn_1_2001C(void)
{
    M731_MGCORE *core = lbl_1_bss_48;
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

void fn_1_201FC(s32 mes)
{
    if (!_CheckFlag(0x10010)) {
        M731_MGCORE *core = lbl_1_bss_48;
        core->gmesId = GMesCreate(14, mes);
        HuAudJinglePlay(0x67);
    }
}

void fn_1_2027C(void)
{
    WipeCreate(1, 5, 60);
}

void fn_1_202A8(void)
{
    WipeCreate(2, 0, 60);
}

void fn_1_202D4(void)
{
    lbl_1_bss_1C4 = 1;
    omSysExitReq = 1;
}

void fn_1_202F8(void) { }

/* Fades out to black and waits on the thread. */
void fn_1_202FC(M731_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0, 60);
    while (WipeCheckEnd()) {
        fn_1_24E90(thread, 0);
    }
}

void fn_1_2035C(M731_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(1, 5, 60);
    while (WipeCheckEnd()) {
        fn_1_24E90(thread, 0);
    }
}

void *fn_1_203BC(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_48 = NULL;
        if (del > 0) {
            fn_1_1393C(obj);
        }
    }
    return obj;
}

s32 lbl_1_bss_1B8;
s32 lbl_1_bss_1C0;

void fn_1_20418(void)
{
    lbl_1_bss_1B8 = fn_1_28D4(2);
    lbl_1_bss_1BC = fn_1_2208(3.5);
    lbl_1_bss_1C0 = fn_1_2208(3.5);
}

void fn_1_20498(M731_MGCORE *core) { }

/* ---- textures built from an ANIMDATA's bitmaps (one bitmap per mip level) ---- */
/* Empty iterator-tag objects of the byte vector's range insert. */

/* ANIM_BMP_* format to GXTexFmt, -1 for the palette formats. */

/* Copies every bitmap of anim into buf as the levels of one mipmapped texture. */

/* vector<u8>::insert(pos, first, last) */

/* vector<u8>::reserve(num) */

u8 lbl_1_bss_1C8;
u8 lbl_1_bss_1C9;

/* Applies the global model attributes (no shadow, no fog) to a new model. */
static inline void M731_ModelAttrInit(M731_MODEL *model)
{
    if (lbl_1_bss_1C8) {
        fn_1_20A60(model, 0x4000);
    }
    if (lbl_1_bss_1C9) {
        fn_1_20A60(model, 0x40000040);
        fn_1_20A60(model, 0x40000001);
    }
}

void fn_1_2049C(M731_MODEL *model)
{
    M731_ModelAttrInit(model);
}

M731_MODEL *fn_1_20518(M731_MODEL *model, void *data)
{
    model->id = Hu3DModelCreate(data);
    M731_ModelAttrInit(model);
    return model;
}

M731_MODEL *fn_1_205B4(M731_MODEL *model, u32 dataNum)
{
    model->id = -1;
    fn_1_205F8(model, dataNum);
    return model;
}

void fn_1_205F8(M731_MODEL *model, u32 dataNum)
{
    fn_1_20A18(model, Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, 2)));
    M731_ModelAttrInit(model);
}

M731_MODEL *fn_1_20698(M731_MODEL *model, HU3D_MODEL_HOOK func)
{
    model->id = Hu3DHookFuncCreate(func);
    M731_ModelAttrInit(model);
    return model;
}

/* Character model flag by model type. */
s32 fn_1_20734(s32 type)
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

M731_MODEL *fn_1_207A0(M731_MODEL *model, s32 charNo, s32 type)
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
    M731_ModelAttrInit(model);
    return model;
}

M731_MODEL *fn_1_208B4(M731_MODEL *model, M731_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M731_ModelAttrInit(model);
    return model;
}

M731_MODEL *fn_1_20964(M731_MODEL *model, M731_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M731_ModelAttrInit(model);
    return model;
}

void fn_1_20A18(M731_MODEL *model, s16 id)
{
    if (model->id >= 0) {
        Hu3DModelKill(model->id);
    }
    model->id = id;
}

void fn_1_20A60(M731_MODEL *model, u32 attr)
{
    Hu3DModelAttrSet(model->id, attr);
}

void fn_1_20A98(M731_MODEL *model, u32 attr)
{
    Hu3DModelAttrReset(model->id, attr);
}

u32 fn_1_20AD0(M731_MODEL *model)
{
    return Hu3DModelAttrGet(model->id);
}

void fn_1_20B04(M731_MODEL *model, M731_XFORMOBJ *obj)
{
    s16 id = model->id;
    Hu3DModelPosSet(id, obj->pos.x, obj->pos.y, obj->pos.z);
    Hu3DModelRotSet(id, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(id, obj->scale.x, obj->scale.y, obj->scale.z);
}

void fn_1_20B80(M731_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosSet(model->id, pos->x, pos->y, pos->z);
}

void fn_1_20BC8(M731_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosGet(model->id, pos);
}

void fn_1_20C10(M731_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotSet(model->id, rot->x, rot->y, rot->z);
}

void fn_1_20C58(M731_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotGet(model->id, rot);
}

void fn_1_20CA0(M731_MODEL *model, float rotY)
{
    Hu3DModelRotSet(model->id, 0.0f, rotY, 0.0f);
}

float fn_1_20CF0(M731_MODEL *model)
{
    HuVecF rot;
    Hu3DModelRotGet(model->id, &rot);
    return rot.y;
}

void fn_1_20D2C(M731_MODEL *model, HuVecF *scale)
{
    Hu3DModelScaleSet(model->id, scale->x, scale->y, scale->z);
}

void fn_1_20D74(M731_MODEL *model, float scale)
{
    Hu3DModelScaleSet(model->id, scale, scale, scale);
}

void fn_1_20DBC(M731_MODEL *model, float tpLvl)
{
    Hu3DModelTPLvlSet(model->id, tpLvl);
}

void fn_1_20DF4(M731_MODEL *model, s16 layer)
{
    Hu3DModelLayerSet(model->id, layer);
}

void fn_1_20E2C(M731_MODEL *model, u16 camBit)
{
    Hu3DModelCameraSet(model->id, camBit);
}

u8 fn_1_20E64(M731_MODEL *model, u16 camBit)
{
    return Hu3DModelCameraInfoSet(model->id, camBit) != 0;
}

s16 fn_1_20EB0(M731_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color)
{
    s16 lightId = Hu3DModelLightIdGet(model->id, objName);
    return Hu3DGLightParamGet(lightId, pos, dir, color);
}

/* Returns the number of lights the model has. */
s32 fn_1_20F18(M731_MODEL *model, u8 dynamic)
{
    return Hu3DModelLightInfoSet(model->id, !dynamic);
}

void fn_1_20F5C(M731_MODEL *model, HuVecF *amb)
{
    HU3D_MODEL *data = &Hu3DData[model->id];
    data->ambR = amb->x;
    data->ambG = amb->y;
    data->ambB = amb->z;
}

void fn_1_20FA0(M731_MODEL *model, void *hookData)
{
    Hu3DData[model->id].hookData = hookData;
}

MtxPtr fn_1_20FC0(M731_MODEL *model)
{
    return Hu3DData[model->id].mtx;
}

void fn_1_20FE0(M731_MODEL *model, Mtx mtx)
{
    MtxPtr src = Hu3DData[model->id].mtx;
    PSMTXCopy(mtx, src);
}

void fn_1_21048(M731_MODEL *model, char *objName, Mtx mtx)
{
    Hu3DModelObjMtxGet(model->id, objName, mtx);
}

HSF_OBJECT *fn_1_2108C(M731_MODEL *model, char *objName)
{
    return Hu3DModelObjPtrGet(model->id, objName);
}

static inline void M731_ModelObjNames(M731_MODEL *model, M731_VECTOR *out)
{
    out->size = 0;
    if (model->id >= 0) {
        HSF_DATA *hsf = Hu3DData[model->id].hsf;
        HSF_OBJECT *obj = hsf->object;
        s32 i;
        for (i = 0; i < hsf->objectNum; i++, obj++) {
            fn_1_1597C(out, (u32 *)out->data + out->size, 1, (u32 *)obj);
        }
    }
}

/* Lists the names of the model's objects. */
void fn_1_210D8(M731_MODEL *model, M731_VECTOR *out)
{
    M731_ModelObjNames(model, out);
}

/* Lists the names of the model's objects but one. */
void fn_1_21184(M731_MODEL *model, M731_VECTOR *out, char *exclude)
{
    M731_VECTOR names;
    names.cap = 0;
    names.size = 0;
    names.data = NULL;
    fn_1_15884(&names, 1, &exclude);
    fn_1_2133C(model, out, &names);
    if (names.data) {
        fn_1_1393C(names.data);
    }
}

M731_VECTOR *fn_1_2121C(M731_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1393C(vec->data);
        }
        if (del > 0) {
            fn_1_1393C(vec);
        }
    }
    return vec;
}

M731_VECTOR *fn_1_212B0(M731_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1393C(vec->data);
        }
        if (del > 0) {
            fn_1_1393C(vec);
        }
    }
    return vec;
}

/* Lists the names of the model's objects that are not in exclude. */
void fn_1_2133C(M731_MODEL *model, M731_VECTOR *out, M731_VECTOR *exclude)
{
    u32 i;
    M731_ModelObjNames(model, out);
    if (out->size && exclude->size) {
        for (i = 0; i < exclude->size; i++) {
            char **it;
            for (it = out->data; it != (char **)out->data + out->size; it++) {
                if (strcmp(((char **)exclude->data)[i], *it) == 0) {
                    it = fn_1_220C4(out, it) - 1;
                }
            }
        }
    }
}

void fn_1_214B8(M731_MODEL *model)
{
    Hu3DModelShadowSet(model->id);
}

#define M731_OBJ_SCALE(obj) ((HuVecF *)((u8 *)(obj) + 0x34))

void fn_1_214E8(M731_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData |= 0x400;
}

void fn_1_2154C(M731_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x400;
}

void fn_1_215B0(M731_MODEL *model)
{
    Hu3DModelShadowReset(model->id);
}

void fn_1_215E0(M731_MODEL *model)
{
    Hu3DModelShadowMapSet(model->id);
}

void fn_1_21610(M731_MODEL *model, char *objName)
{
    Hu3DModelShadowMapObjSet(model->id, objName);
}

void fn_1_21648(M731_MODEL *model)
{
    Hu3DModelShadowMapReset(model->id);
}

void fn_1_21678(M731_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x8;
}

void fn_1_216DC(M731_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags |= 0x400;
}

void fn_1_2173C(M731_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags &= ~0x400;
}

/* Hides an object (flag 0x400 and scale 0). */
void fn_1_2179C(M731_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags |= 0x400;
    scale = M731_OBJ_SCALE(obj);
    scale->x = 0.0f;
    scale->y = 0.0f;
    scale->z = 0.0f;
}

void fn_1_21830(M731_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags &= ~0x400;
    scale = M731_OBJ_SCALE(obj);
    scale->x = 1.0f;
    scale->y = 1.0f;
    scale->z = 1.0f;
}

HuVecF *fn_1_218C4(M731_MODEL *model, char *objName, HuVecF *pos)
{
    Hu3DModelObjPosGet(model->id, objName, pos);
    return pos;
}

void fn_1_21914(M731_MODEL *model, float time)
{
    Hu3DMotionTimeSet(model->id, time);
}

void fn_1_2194C(M731_MODEL *model, float time)
{
    Hu3DMotionOverlayTimeSet(model->id, time);
}

void fn_1_21984(M731_MODEL *model, float time)
{
    Hu3DMotionShapeTimeSet(model->id, time);
}

void fn_1_219BC(M731_MODEL *model, float start, float end)
{
    if (Hu3DMotionShiftIDGet(model->id) < 0) {
        Hu3DMotionStartEndSet(model->id, start, end);
    }
    else {
        Hu3DMotionShiftStartEndSet(model->id, start, end);
    }
}

float fn_1_21A34(M731_MODEL *model)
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

float fn_1_21AB8(M731_MODEL *model)
{
    return Hu3DMotionOverlayTimeGet(model->id);
}

float fn_1_21AEC(M731_MODEL *model)
{
    return Hu3DMotionShapeTimeGet(model->id);
}

float fn_1_21B20(M731_MODEL *model)
{
    return Hu3DMotionMaxTimeGet(model->id);
}

float fn_1_21B54(M731_MODEL *model)
{
    return Hu3DMotionOverlayMaxTimeGet(model->id);
}

float fn_1_21B88(M731_MODEL *model)
{
    return Hu3DMotionShapeMaxTimeGet(model->id);
}

/* Motion speed, in frames per frame or (perSecond) frames per second. */
void fn_1_21BBC(M731_MODEL *model, float speed, u8 perSecond)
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

void fn_1_21CC4(M731_MODEL *model, float speed, u8 perSecond)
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

BOOL fn_1_21D64(M731_MODEL *model)
{
    BOOL end = FALSE;
    if (Hu3DMotionShiftIDGet(model->id) < 0 && Hu3DMotionEndCheck(model->id)) {
        end = TRUE;
    }
    return end;
}

/* Shape motion end check (a looping shape motion never ends). */
u8 fn_1_21DCC(M731_MODEL *model)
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

u8 fn_1_21EF4(M731_MODEL *model)
{
    return Hu3DMotionOverlayEndCheck(model->id) != 0;
}

void fn_1_21F38(M731_MODEL *model)
{
    Hu3DMotionCalc(model->id);
}

void fn_1_21F68(M731_MODEL *model)
{
    Hu3DMotionOverlayReset(model->id);
}

void fn_1_21F98(M731_MODEL *model, char *objName, u32 attr)
{
    Hu3DMotionNoMotSet(model->id, objName, attr);
}

void fn_1_21FD8(M731_MODEL *model, char *objName, s16 hookId)
{
    Hu3DModelHookSet(model->id, objName, hookId);
}

void fn_1_22018(M731_MODEL *model)
{
    Hu3DModelHookReset(model->id);
}

/* Moves model id to an object's position on this model. */
void fn_1_22048(M731_MODEL *model, char *objName, s16 id)
{
    HuVecF pos;
    Hu3DModelObjPosGet(model->id, objName, &pos);
    Hu3DModelPosSet(id, pos.x, pos.y, pos.z);
}

void fn_1_2209C(void)
{
    lbl_1_bss_1C8 = 1;
}

void fn_1_220B0(void)
{
    lbl_1_bss_1C9 = 1;
}

char **fn_1_220C4(M731_VECTOR *vec, char **pos)
{
    u32 *end = (u32 *)vec->data + vec->size;
    u32 *dst;
    u32 *src;
    if (end - (u32 *)pos - 1) {
        dst = (u32 *)pos;
        for (src = (u32 *)pos + 1; src < end; src++, dst++) {
            *dst = *src;
        }
    }
    vec->size--;
    return pos;
}


/* ---- a model with its own loaded motions (M731_MOTMODEL) ---- */

/* Loads a joint motion for the model and remembers it. */

/* Plays the motion (loading it first if needed) unless it is already playing. */

/* Blends into the motion unless it is already playing or being blended to. */

/* find_if predicate: the entry for this data number. */

/* The motion id for a data number, loading the motion the first time. */

/* vector<M731_MOTENT>::insert(pos, num, value) */

/* vector<char *>::erase */

/* ---- mt19937.cpp ---- */

static const u32 lbl_1_rodata_C88[2] = { 0, 0x9908B0DF };

void fn_1_22154(M731_MT *mt, u32 seed)
{
    mt->mt[0] = seed;
    for (mt->index = 1; mt->index < 624; mt->index++) {
        mt->mt[mt->index] = 1812433253 * (mt->mt[mt->index - 1] ^ (mt->mt[mt->index - 1] >> 30)) + mt->index;
    }
}

void fn_1_221C8(M731_MT *mt, u32 *key, u32 keyLen)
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

static inline u32 M731_MTNext(M731_MT *mt)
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

u32 fn_1_2238C(M731_MT *mt)
{
    return M731_MTNext(mt);
}

s32 fn_1_22518(M731_MT *mt)
{
    return M731_MTNext(mt) >> 1;
}

/* [0, 1] */
float fn_1_226B0(M731_MT *mt)
{
    return 2.3283064e-10f * (float)M731_MTNext(mt);
}

/* [0, 1) */
float fn_1_22874(M731_MT *mt)
{
    return 2.3283064e-10f * (float)M731_MTNext(mt);
}

/* (0, 1) */
float fn_1_22A38(M731_MT *mt)
{
    return 2.3283064e-10f * (0.5f + (float)M731_MTNext(mt));
}

/* [0, 1) with 53-bit resolution */
double fn_1_22C0C(M731_MT *mt)
{
    u32 a = M731_MTNext(mt) >> 5;
    u32 b = M731_MTNext(mt) >> 6;
    return 1.1102230246251565e-16 * (67108864.0 * a + b);
}

/* [0, 1) with 23-bit resolution */
float fn_1_22F84(M731_MT *mt)
{
    return 1.1920929e-07f * (float)(M731_MTNext(mt) >> 9);
}

/* ---- the player object (random.cpp holds the rest) ---- */

/* Pad number, or -1 for a computer player. */
static inline s32 M731_PlayerPad(M731_PLAYER *player)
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

M731_MT lbl_1_bss_1D0;

static const u32 lbl_1_rodata_7A8[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };

s16 lbl_1_data_B02 = 0;

u8 lbl_1_data_B00 = TRUE;

void fn_1_23154(M731_PLAYER *player, s32 playerNo)
{
    player->playerNo = playerNo;
}

s32 fn_1_2315C(M731_PLAYER *player)
{
    s32 pad;
    if (fn_1_231FC(player)) {
        pad = -1;
    }
    else {
        pad = GwPlayerConf[player->playerNo].padNo;
    }
    return pad;
}

s16 fn_1_231C4(M731_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].charNo;
}

s16 fn_1_231E0(M731_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].grpNo;
}

u8 fn_1_231FC(M731_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].type != 0;
}

s16 fn_1_23228(M731_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].comDif;
}

void fn_1_23244(M731_PLAYER *player, s32 kind, s16 time)
{
    if (lbl_1_data_B00) {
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

BOOL fn_1_23314(void)
{
    M731_VECTOR pads;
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
    fn_1_23F48(&pads, 4, (u16 *)&lbl_1_data_B02);
    pads.size = 0;
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].type == 0) {
            fn_1_40E0(&pads, (s16 *)pads.data + pads.size, 1, &GwPlayerConf[i].padNo);
        }
    }
    num = pads.size;
    if (num <= 0) {
        if (pads.data) {
            fn_1_1393C(pads.data);
        }
        return TRUE;
    }
    count = 0;
    for (i = 0; i < num; i++) {
        s16 pad = ((s16 *)pads.data)[i];
        if (HuPadStatGet(pad) != 0 || (HuPadRumbleGet() & lbl_1_rodata_7A8[pad])) {
            count++;
        }
    }
    result = (num == count);
    if (pads.data) {
        fn_1_1393C(pads.data);
    }
    return result;
}

u16 fn_1_234CC(M731_PLAYER *player)
{
    s32 pad = M731_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtn[pad];
}

u16 fn_1_2357C(M731_PLAYER *player)
{
    s32 pad = M731_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtnDown[pad];
}

u16 fn_1_2362C(M731_PLAYER *player)
{
    s32 pad = M731_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtnRep[pad];
}

float fn_1_236DC(M731_PLAYER *player)
{
    s32 pad = M731_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadStkXf[pad];
}

float fn_1_237A4(M731_PLAYER *player)
{
    s32 pad = M731_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadStkYf[pad];
}

float fn_1_2386C(M731_PLAYER *player)
{
    s32 pad = M731_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadSubStkXf[pad];
}

float fn_1_23934(M731_PLAYER *player)
{
    s32 pad = M731_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadSubStkYf[pad];
}

float fn_1_239FC(M731_PLAYER *player)
{
    s32 pad = M731_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadTrigLf[pad];
}

float fn_1_23AC4(M731_PLAYER *player)
{
    s32 pad = M731_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadTrigRf[pad];
}

u8 fn_1_23B8C(M731_PLAYER *player)
{
    s32 pad = M731_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStk[pad];
}

u8 fn_1_23C38(M731_PLAYER *player)
{
    s32 pad = M731_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStkRep[pad];
}

u8 fn_1_23CE4(M731_PLAYER *player)
{
    s32 pad = M731_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStkDown[pad];
}

u16 fn_1_23D90(M731_PLAYER *player)
{
    s32 pad = M731_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadStkDirGet(pad);
}

u16 fn_1_23E3C(M731_PLAYER *player)
{
    s32 pad = M731_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadSubStkDirGet(pad);
}

float fn_1_23EE8(M731_PLAYER *player)
{
    return CharModelHeightGet(GwPlayerConf[player->playerNo].charNo);
}

void fn_1_23F38(u8 on)
{
    lbl_1_data_B00 = on;
}

void fn_1_23F48(M731_VECTOR *vec, u32 num, u16 *value)
{
    if (num) {
        u16 *data;
        if (num > 0x7FFFFFFF) {
            fprintf(M731_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_1383C(num * 2);
        if (data == NULL) {
            fprintf(M731_STDERR, "Memory allocation failure");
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

void fn_1_24044(u32 seed)
{
    fn_1_22154(&lbl_1_bss_1D0, seed);
}

s32 fn_1_24074(void)
{
    return fn_1_22518(&lbl_1_bss_1D0);
}

/* [0, max) */
s32 fn_1_2409C(s32 max)
{
    s32 value;
    if (max == 0) {
        value = 0;
    }
    else {
        value = fn_1_22518(&lbl_1_bss_1D0) % max;
    }
    return value;
}

float fn_1_240F8(void)
{
    return fn_1_22F84(&lbl_1_bss_1D0);
}

float fn_1_24120(float max)
{
    return max * fn_1_22C0C(&lbl_1_bss_1D0);
}

float fn_1_24158(float min, float max)
{
    return min + (max - min) * fn_1_226B0(&lbl_1_bss_1D0);
}

void fn_1_241A8(void)
{
    fn_1_22154(&lbl_1_bss_1D0, 5489);
}

/* The library's static initialisers and its one finaliser, in target order. */
__declspec(section ".ctors") static void (*const lbl_1_lib_ctors[])(void) = {
    fn_1_1F8B0, fn_1_20418, fn_1_241A8,
};
__declspec(section ".dtors") static void (*const lbl_1_lib_dtors[])(void) = {
    fn_1_13694,
};
