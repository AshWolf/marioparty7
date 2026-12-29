#include "REL/m725DLL.h"
#include "REL/m725DLL_vec.h"


/* ---- 3D sound (no RCS Id: the end of the game's own files) ---- */

M725_PANINFO lbl_1_data_480[16] = { { 48, 80, 1.2f } };
M725_VOLINFO lbl_1_data_540 = { 32, 110, 20000.0f, 100.0f };

static inline HU3D_CAMERA *M725_CameraGet(u16 mask)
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

static inline M725_PANINFO *M725_PanInfoGet(u16 mask)
{
    s32 i;
    M725_PANINFO *info = lbl_1_data_480;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            return info;
        }
    }
    return lbl_1_data_480;
}

static inline s32 M725_VolumeCalc(float dist)
{
    M725_VOLINFO *vol = &lbl_1_data_540;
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

static inline void M725_PanSet(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    s32 i;
    M725_PANINFO *info = lbl_1_data_480;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            info->panMin = panMin;
            info->panMax = panMax;
            info->aspect = aspect;
        }
    }
}

static inline float M725_Project(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M725_PANINFO *info)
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

static inline s16 M725_PanCalc(HuVecF *screen, M725_PANINFO *info)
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

static inline float M725_CameraDist(u16 mask, HuVecF *pos)
{
    HU3D_CAMERA *cam = M725_CameraGet(mask);
    HuVecF dir;
    PSVECSubtract(&cam->pos, pos, &dir);
    return PSVECMag(&dir);
}

/* Pan of a 3D position as seen from the first camera in mask. */
static inline s16 M725_PanGet(u16 mask, HuVecF *pos)
{
    M725_PANINFO *info = M725_PanInfoGet(mask);
    HU3D_CAMERA *cam = M725_CameraGet(mask);
    HuVecF screen;
    M725_Project(pos, &screen, cam, info);
    return M725_PanCalc(&screen, info);
}

HU3D_CAMERA *fn_1_1746C(u16 mask)
{
    return M725_CameraGet(mask);
}

M725_PANINFO *fn_1_174D0(u16 mask)
{
    return M725_PanInfoGet(mask);
}

float fn_1_17534(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M725_PANINFO *info)
{
    return M725_Project(pos, out, cam, info);
}

s32 fn_1_17688(float dist)
{
    return M725_VolumeCalc(dist);
}

s16 fn_1_1777C(HuVecF *screen, M725_PANINFO *info)
{
    return M725_PanCalc(screen, info);
}

s32 fn_1_1786C(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_17894(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_178BC(s32 volMin, s32 volMax, float distNear, float distFar)
{
    M725_VOLINFO *vol = &lbl_1_data_540;
    vol->volMin = volMin;
    vol->volMax = volMax;
    vol->distNear = distNear;
    vol->distFar = distFar;
}

void fn_1_178E8(void) { }

void fn_1_178EC(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    M725_PanSet(mask, panMin, panMax, aspect);
}

void fn_1_1794C(s32 layout)
{
    switch (layout) {
        case 0:
            M725_PanSet(1, 48, 80, 1.2f);
            break;
        case 1:
            M725_PanSet(3, 48, 80, 2.4f);
            break;
        case 2:
            M725_PanSet(1, 48, 64, 0.6f);
            M725_PanSet(2, 64, 80, 0.6f);
            break;
        case 3:
            M725_PanSet(5, 48, 64, 1.2f);
            M725_PanSet(10, 64, 80, 1.2f);
            break;
        case 4:
            M725_PanSet(1, 48, 56, 0.3f);
            M725_PanSet(2, 56, 64, 0.3f);
            M725_PanSet(4, 64, 72, 0.3f);
            M725_PanSet(8, 72, 80, 0.3f);
            break;
    }
}

s32 fn_1_17D74(u16 camMask, HuVecF *pos)
{
    return M725_VolumeCalc(M725_CameraDist(camMask, pos));
}

s16 fn_1_17EF8(u16 mask, HuVecF *pos)
{
    return M725_PanGet(mask, pos);
}

void fn_1_18190(u16 mask, HuVecF *pos, s32 *vol, s32 *pan)
{
    M725_PANINFO *info = M725_PanInfoGet(mask);
    HU3D_CAMERA *cam = M725_CameraGet(mask);
    HuVecF screen;
    float dist = M725_Project(pos, &screen, cam, info);
    *vol = (s16)M725_VolumeCalc(dist);
    *pan = M725_PanCalc(&screen, info);
}

s32 fn_1_18570(u16 mask, s32 seId, HuVecF *pos)
{
    return HuAudFXPlayPan(seId, M725_PanGet(mask, pos));
}

void fn_1_18830(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    HuAudFXPlayDelayPan(seId, M725_PanGet(mask, pos), delay);
}

s32 fn_1_18AF8(u16 mask, s32 seId, HuVecF *pos)
{
    M725_PANINFO *info = M725_PanInfoGet(mask);
    HU3D_CAMERA *cam = M725_CameraGet(mask);
    HuVecF screen;
    float dist = M725_Project(pos, &screen, cam, info);
    s32 vol = M725_VolumeCalc(dist);
    return HuAudFXPlayVolPan(seId, vol, M725_PanCalc(&screen, info));
}

void fn_1_18EF0(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    M725_PANINFO *info = M725_PanInfoGet(mask);
    HU3D_CAMERA *cam = M725_CameraGet(mask);
    HuVecF screen;
    float dist = M725_Project(pos, &screen, cam, info);
    s32 vol = M725_VolumeCalc(dist);
    HuAudFXPlayDelayVolPan(seId, vol, M725_PanCalc(&screen, info), delay);
}

s16 fn_1_192F0(u16 mask, s32 seNo, HuVecF *pos)
{
    s16 pan = M725_PanGet(mask, pos);
    HuAudFXPanning(seNo, pan);
    return pan;
}

void fn_1_195C0(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M725_PanGet(mask, pos));
}

BOOL fn_1_19880(u16 mask, s32 seNo, HuVecF *pos)
{
    return HuAudFXVolSet(seNo, M725_VolumeCalc(M725_CameraDist(mask, pos))) == 0;
}

void fn_1_19A20(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoiceVolSet(charNo, M725_VolumeCalc(M725_CameraDist(mask, pos)));
}

void fn_1_19BB8(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M725_PanGet(mask, pos));
    CharModelVoiceVolSet(charNo, M725_VolumeCalc(M725_CameraDist(mask, pos)));
}

BOOL fn_1_1A004(s32 seNo, s16 pitch)
{
    return HuAudFXPitchSet(seNo, pitch) == 0;
}

/* ---- Sprite animation cache: std::map<u32 dataNum, ANIMDATA *> ---- */

M725_TREE *lbl_1_bss_1C8;


#define M725_TREE_PARENT(node) ((M725_TREENODE *)((node)->parentColor & ~1))
#define M725_TREE_RED(node) ((node)->parentColor & 1)
#define M725_TREE_END(tree) ((M725_TREENODE *)&(tree)->root)

static inline M725_TREE *M725_AnimCacheCreate(void)
{
    M725_TREE *tree = lbl_1_bss_1C8;
    if (tree == NULL) {
        tree = fn_1_1B910(sizeof(M725_TREE));
        if (tree) {
            u8 comp;
            u8 alloc;
            lbl_1_bss_1C8 = tree;
            fn_1_1ADE8(tree, &comp, &alloc);
        }
    }
    return tree;
}

static inline void M725_TreeClear(M725_TREE *tree)
{
    if (tree && tree->root) {
        fn_1_1A97C(tree, tree->root);
    }
}

static inline ANIMDATA *M725_AnimCacheGet(u32 dataNum)
{
    M725_TREE *tree = lbl_1_bss_1C8;
    M725_TREENODE *it;
    ANIMDATA *anim;
    fn_1_1A870(&it, tree, &dataNum);
    if (it != M725_TREE_END(tree)) {
        return it->value;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_1A748(tree, &dataNum)->value = anim;
    HuSprAnimLock(anim);
    return anim;
}


static const s32 lbl_1_rodata_380 = 0;
static const s32 lbl_1_rodata_384 = 0;
static const s32 lbl_1_rodata_388 = 0;
static const s32 lbl_1_rodata_38C = 0;

static inline void M725_Clamp(float *a, float *b, float max, float min)
{
    float lo = *a;
    float hi = *b;
    float minv = min;
    float maxv = max - min;
    float under = lo < minv ? minv - lo : 0.0f;
    float over = hi > maxv ? hi - maxv : 0.0f;
    float shift = under > over ? under : over;
    float c;

    lo = (lo < minv ? minv : (lo > maxv ? maxv : lo)) - shift;
    c = hi < minv ? minv : (hi > maxv ? maxv : hi);
    hi = shift + c;
    *a = lo;
    *b = hi;
}

















































M725_TREE *fn_1_1A03C(void)
{
    return M725_AnimCacheCreate();
}

M725_TREE *fn_1_1A0BC(M725_TREE *tree, s16 del)
{
    if (tree) {
        M725_TreeClear(tree);
        if (del > 0) {
            fn_1_1BA10(tree);
        }
    }
    return tree;
}

void fn_1_1A140(void)
{
    M725_TREE *tree = lbl_1_bss_1C8;
    if (tree) {
        M725_TreeClear(tree);
        if (tree) {
            lbl_1_bss_1C8 = NULL;
        }
        fn_1_1BA10(tree);
    }
}

ANIMDATA *fn_1_1A1DC(u32 dataNum)
{
    return M725_AnimCacheGet(dataNum);
}

M725_TREE *fn_1_1A29C(void)
{
    return M725_AnimCacheCreate();
}

void fn_1_1A31C(void)
{
    M725_TREE *tree = lbl_1_bss_1C8;
    if (tree) {
        M725_TreeClear(tree);
        if (tree) {
            lbl_1_bss_1C8 = NULL;
        }
        fn_1_1BA10(tree);
    }
}

void fn_1_1A3B8(u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    while (dataNum != end) {
        M725_AnimCacheGet(*dataNum++);
    }
}

ANIMDATA *fn_1_1A4A8(u32 dataNum)
{
    return M725_AnimCacheGet(dataNum);
}

void fn_1_1A584(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT)
{
    ANIMDATA *anim = M725_AnimCacheGet(dataNum);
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

M725_TREE *fn_1_1A6CC(M725_TREE *tree, s16 del)
{
    if (tree) {
        M725_TreeClear(tree);
        if (del > 0) {
            fn_1_1BA10(tree);
        }
    }
    return tree;
}

/* operator[]: find the key or insert it with a NULL value. */
M725_TREEPAIR *fn_1_1A748(M725_TREE *tree, u32 *key)
{
    M725_TREENODE *found = NULL;
    M725_TREENODE *parent = M725_TREE_END(tree);
    M725_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M725_TREEPAIR pair;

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
        return (M725_TREEPAIR *)&fn_1_1AE28(tree, parent, left, leftmost, &pair)->key;
    }
    return (M725_TREEPAIR *)&found->key;
}

/* find(): lower bound, then end() unless the keys are equal. */
void fn_1_1A870(M725_TREENODE **result, M725_TREE *tree, u32 *key)
{
    M725_TREENODE *node = tree->root;
    M725_TREENODE *lower = M725_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M725_TREE_END(tree) || *key < lower->key) {
        *result = M725_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

void fn_1_1B5C0(M725_TREE *tree);

/* Destroys a subtree (the target inlines two levels of the recursion). */
void fn_1_1A97C(M725_TREE *tree, M725_TREENODE *node)
{
    if (node->left) {
        fn_1_1A97C(tree, node->left);
    }
    if (node->right) {
        fn_1_1A97C(tree, node->right);
    }
    fn_1_1B5EC(fn_1_1ADE4(tree), &node->key);
    fn_1_1B5C4(fn_1_1ADDC(tree), node, 1);
}

void *fn_1_1ADDC(M725_TREE *tree)
{
    return &tree->root;
}

void *fn_1_1ADE4(M725_TREE *tree)
{
    return tree;
}

M725_TREE *fn_1_1ADE8(M725_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M725_TREE_END(tree);
    return tree;
}

M725_TREENODE *fn_1_1AE28(M725_TREE *tree, M725_TREENODE *parent, u8 left, u8 leftmost, M725_TREEPAIR *pair)
{
    M725_TREENODE *node;
    if (tree->size > (u32)-2) {
        fprintf(M725_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1B910(sizeof(M725_TREENODE));
    if (node == NULL) {
        fprintf(M725_STDERR, "Memory allocation failure");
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
    fn_1_1AF90(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* Red-black rebalance after an insert. */
void fn_1_1AF90(M725_TREENODE *x, M725_TREENODE *root)
{
    M725_TREENODE *y;
    x->parentColor |= 1;
    while (x != root && M725_TREE_RED(M725_TREE_PARENT(x))) {
        M725_TREENODE *parent = M725_TREE_PARENT(x);
        M725_TREENODE *grand = M725_TREE_PARENT(parent);
        if (parent == grand->left) {
            y = grand->right;
            if (y && M725_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->right) {
                    x = parent;
                    fn_1_1B498(x, &root);
                }
                M725_TREE_PARENT(x)->parentColor &= ~1;
                M725_TREE_PARENT(M725_TREE_PARENT(x))->parentColor |= 1;
                fn_1_1B3D0(M725_TREE_PARENT(M725_TREE_PARENT(x)), &root);
            }
        }
        else {
            y = grand->left;
            if (y && M725_TREE_RED(y)) {
                parent->parentColor &= ~1;
                y->parentColor &= ~1;
                x = grand;
                x->parentColor |= 1;
            }
            else {
                if (x == parent->left) {
                    x = parent;
                    fn_1_1B3D0(x, &root);
                }
                M725_TREE_PARENT(x)->parentColor &= ~1;
                M725_TREE_PARENT(M725_TREE_PARENT(x))->parentColor |= 1;
                fn_1_1B498(M725_TREE_PARENT(M725_TREE_PARENT(x)), &root);
            }
        }
    }
    root->parentColor &= ~1;
}

/* Rotate right. */
void fn_1_1B3D0(M725_TREENODE *x, M725_TREENODE **root)
{
    M725_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M725_TREE_PARENT(x)->left) {
        M725_TREE_PARENT(x)->left = y;
    }
    else {
        M725_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* Rotate left. */
void fn_1_1B498(M725_TREENODE *x, M725_TREENODE **root)
{
    M725_TREENODE *y = x->right;
    if (*root == x) {
        *root = y;
    }
    x->right = y->left;
    if (y->left) {
        y->left->parentColor = (u32)x | (y->left->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M725_TREE_PARENT(x)->left) {
        M725_TREE_PARENT(x)->left = y;
    }
    else {
        M725_TREE_PARENT(x)->right = y;
    }
    y->left = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

M725_TREE *fn_1_1B560(M725_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_1C8 = NULL;
        if (del > 0) {
            fn_1_1BA10(tree);
        }
    }
    return tree;
}

void fn_1_1B5BC(void *alloc) { }

void fn_1_1B5C0(M725_TREE *tree) { }

void fn_1_1B5C4(void *alloc, M725_TREENODE *node, s32 num)
{
    fn_1_1BA10(node);
}

void fn_1_1B5EC(void *alloc, void *pair) { }

/* ---- heap.cpp ---- */

extern const s32 lbl_1_rodata_190; /* heap size (game rodata 0x190, 0x10000) */
const s32 lbl_1_rodata_3A0 = 1; /* heap kind */

M725_MEMMAN *lbl_1_bss_1D0;


static inline void *M725_HeapAlloc(s32 size)
{
    void *ptr;
    switch (lbl_1_rodata_3A0) {
        case 0:
            ptr = HuMemDirectMallocNum(HEAP_HEAP, size, 0x10000000);
            break;
        default:
            ptr = HuMemDirectMallocNum(HEAP_MODEL, size, 0x10000000);
            break;
    }
    return ptr;
}

void *fn_1_1B5F0(s32 size)
{
    return M725_HeapAlloc(size);
}

void fn_1_1B674(void)
{
    if (lbl_1_bss_1D0 == NULL) {
        s32 size = lbl_1_rodata_190;
        lbl_1_bss_1D0 = fn_1_1BB6C(M725_HeapAlloc(size), size);
    }
}

/* __register_global_object */
M725_DTORLINK *lbl_1_bss_1D8;

void fn_1_1B740(void *obj, void (*dtor)(void *, s32), M725_DTORLINK *link)
{
    link->next = lbl_1_bss_1D8;
    link->dtor = dtor;
    link->obj = obj;
    lbl_1_bss_1D8 = link;
}

/* __destroy_global_chain */
void fn_1_1B768(void)
{
    M725_DTORLINK *link;
    while ((link = lbl_1_bss_1D8) != NULL) {
        lbl_1_bss_1D8 = link->next;
        link->dtor(link->obj, -1);
    }
}

/* ---- MSL pointer-to-member runtime (ptmf), as in m717 sub6 ---- */
#ifdef __MWERKS__
/* __ptmf_test: nonzero if the member pointer is set. */
asm s32 fn_1_1B7C8(register void *ptmf)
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
asm s32 fn_1_1B7F8(register void *a, register void *b)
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
asm void fn_1_1B834(void)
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
asm void fn_1_1B868(void)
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
asm void fn_1_1B89C(void)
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
asm void fn_1_1B8C4(void)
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
asm void *fn_1_1B8EC(register s32 offset, register void *src, register void *dst)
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

void *fn_1_1B910(u32 size)
{
    void *ptr;
    if (lbl_1_bss_1D0 == NULL) {
        fn_1_1B674();
    }
    ptr = fn_1_1BD5C(lbl_1_bss_1D0, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void *fn_1_1B990(u32 size)
{
    void *ptr;
    if (lbl_1_bss_1D0 == NULL) {
        fn_1_1B674();
    }
    ptr = fn_1_1BD5C(lbl_1_bss_1D0, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void fn_1_1BA10(void *ptr)
{
    if (!lbl_1_bss_1D0) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_1BBBC(lbl_1_bss_1D0, ptr);
}

void fn_1_1BA74(void *ptr)
{
    if (!lbl_1_bss_1D0) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_1BBBC(lbl_1_bss_1D0, ptr);
}

/* ---- heap.cpp: the block allocator ---- */

/* Takes size bytes from a free block, splitting it when 32 bytes or more are left. */
void *fn_1_1BAD8(M725_MEMMAN *man, M725_MEMBLOCK *block, s32 size)
{
    M725_MEMBLOCK *rest;
    s32 restSize;
    if (block == NULL) {
        return NULL;
    }
    restSize = block->size - size;
    if (restSize < 32) {
        block->size = -block->size;
        return block + 1;
    }
    rest = (M725_MEMBLOCK *)((u8 *)block + size);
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

M725_MEMMAN *fn_1_1BB6C(void *buf, s32 size)
{
    M725_MEMMAN *man = buf;
    fn_1_1BCE4(man, man + 1, size - sizeof(M725_MEMMAN));
    return man;
}

void fn_1_1BBBC(M725_MEMMAN *man, void *ptr)
{
    M725_MEMBLOCK *block;
    M725_MEMBLOCK *next;
    M725_MEMBLOCK *prev;
    if (ptr == NULL) {
        return;
    }
    block = (M725_MEMBLOCK *)ptr - 1;
    block->size = -block->size;
    block->freeNext = man->freeList;
    man->freeList = block;
    next = block->next;
    if (next->size > 0 && next > block) {
        block->size += next->size;
        block->next = next->next;
        next->next->prev = block;
        fn_1_1BCA0(man, next);
    }
    prev = block->prev;
    if (prev->size > 0 && prev < block) {
        prev->size += block->size;
        prev->next = block->next;
        prev->next->prev = prev;
        fn_1_1BCA0(man, block);
    }
}

/* Unlinks a block from the free list. */
void fn_1_1BCA0(M725_MEMMAN *man, M725_MEMBLOCK *block)
{
    M725_MEMBLOCK **link;
    man->freeNum--;
    for (link = &man->freeList; *link != block; link = &(*link)->freeNext) { }
    *link = block->freeNext;
}

void fn_1_1BCE4(M725_MEMMAN *man, void *start, s32 size)
{
    M725_MEMBLOCK *first = (M725_MEMBLOCK *)(((u32)start + 31) & ~31);
    size = (size - ((u32)first - (u32)start)) & ~31;
    man->freeList = first;
    man->freeNum = 1;
    man->first = first;
    first->next = first;
    first->prev = first;
    first->size = size;
    first->freeNext = NULL;
}

void *fn_1_1BD5C(M725_MEMMAN *man, u32 size)
{
    size = ((size + 31) & ~31) + sizeof(M725_MEMBLOCK);
    return fn_1_1BAD8(man, fn_1_1BDC4(man, size), size);
}

/* First fit: removes and returns the first free block of at least size bytes. */
M725_MEMBLOCK *fn_1_1BDC4(M725_MEMMAN *man, u32 size)
{
    M725_MEMBLOCK **link = &man->freeList;
    while (*link) {
        M725_MEMBLOCK *block = *link;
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
void fn_1_1BE1C(M725_CAMERA *cam, float pitch, float yaw)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    Mtx pitchMtx;
    Mtx yawMtx;

    fn_1_1C200(cam, &right, &up, &back);
    PSMTXRotAxisRad(pitchMtx, &right, 0.017453292f * pitch);
    PSMTXRotRad(yawMtx, 'Y', 0.017453292f * yaw);
    PSMTXConcat(pitchMtx, yawMtx, rot);
    PSMTXMultVecSR(rot, &back, &back);
    PSMTXMultVecSR(rot, &up, &cam->up);
    PSVECSubtract(&cam->pos, &back, &cam->target);
}

/* Sets the pitch (degrees) about the camera's right axis. */
void fn_1_1BEE0(M725_CAMERA *cam, float pitch)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    float xx, zz;
    float len;

    fn_1_1C200(cam, &right, &up, &back);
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
void fn_1_1C138(M725_CAMERA *cam, float roll)
{
    HuVecF dir;
    Mtx rot;
    PSVECSubtract(&cam->target, &cam->pos, &dir);
    PSMTXRotAxisRad(rot, &dir, 0.017453292f * roll);
    PSMTXMultVec(rot, &cam->up, &cam->up);
}

/* Levels the camera: up becomes perpendicular to the right axis in the horizontal plane. */
void fn_1_1C1A4(M725_CAMERA *cam)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    fn_1_1C200(cam, &right, &up, &back);
    right.y = 0.0f;
    PSVECCrossProduct(&back, &right, &cam->up);
}

void fn_1_1C200(M725_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back)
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

void fn_1_1C2A8(M725_CAMERA *cam, Mtx out)
{
    C_MTXLookAt(out, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(out, out);
}


/* Moves the camera by a vector given in view space. */
void fn_1_1C2FC(M725_CAMERA *cam, HuVecF *ofs)
{
    Mtx m;
    HuVecF world;
    C_MTXLookAt(m, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(m, m);
    PSMTXMultVecSR(m, ofs, &world);
    fn_1_1C364(cam, &world);
}

void fn_1_1C364(M725_CAMERA *cam, HuVecF *ofs)
{
    PSVECAdd(ofs, &cam->target, &cam->target);
    PSVECAdd(ofs, &cam->pos, &cam->pos);
}

void fn_1_1C3B8(M725_CAMERA *cam)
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
void fn_1_1C44C(M725_CAMERA *cam, HuVecF *pos)
{
    HuVecF ofs;
    PSVECSubtract(pos, &cam->pos, &ofs);
    cam->pos.x = pos->x;
    cam->pos.y = pos->y;
    cam->pos.z = pos->z;
    PSVECAdd(&cam->target, &ofs, &cam->target);
}

/* Moves the camera to the point t of the way from a to b, keeping the view direction. */
void fn_1_1C4B8(M725_CAMERA *cam, HuVecF *a, HuVecF *b, float t)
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

void fn_1_1C570(M725_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosSetV(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_1C5B0(M725_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_1C5F0(M725_CAMERA *cam)
{
    Hu3DShadowPosSet(&cam->pos, &cam->up, &cam->target);
}

/* ---- camera_ut0.cpp ---- */


static inline void M725_CamFitInit(M725_CAMFIT *fit)
{
    fit->pts.cap = 0;
    fit->pts.size = 0;
    fit->pts.data = NULL;
    fit->rad.cap = 0;
    fit->rad.size = 0;
    fit->rad.data = NULL;
}

static inline void M725_CamFitKill(M725_CAMFIT *fit)
{
    if (fit->rad.data) {
        fn_1_1BA10(fit->rad.data);
    }
    fn_1_1E254(&fit->pts, 0);
}

/* Moves cam so that every target sphere fits in the view; returns the distance. */
float fn_1_1C628(M725_CAMERA *cam, M725_FITVIEW *view, M725_VECTOR *targets)
{
    M725_CAMFIT fit;
    float dist;
    M725_CamFitInit(&fit);
    fn_1_1CA1C(&fit, cam, view, targets);
    dist = fit.dist;
    M725_CamFitKill(&fit);
    return dist;
}

M725_CAMFIT *fn_1_1C6F4(M725_CAMFIT *fit, s16 del)
{
    if (fit) {
        if (&fit->rad && &fit->rad && &fit->rad && fit->rad.data) {
            fn_1_1BA10(fit->rad.data);
        }
        if (&fit->pts && &fit->pts) {
            fn_1_1E254(&fit->pts, 0);
        }
        if (del > 0) {
            fn_1_1BA10(fit);
        }
    }
    return fit;
}

M725_VECTOR *fn_1_1C7C0(M725_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1BA10(vec->data);
        }
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

M725_VECTOR *fn_1_1C854(M725_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1BA10(vec->data);
        }
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

/* As fn_1_1C628 for one target. */
float fn_1_1C8E0(M725_CAMERA *cam, M725_FITVIEW *view, M725_FITTARGET *target)
{
    M725_VECTOR targets;
    M725_CAMFIT fit;
    float dist;
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_1D7B4(&targets, 1, &target);
    M725_CamFitInit(&fit);
    fn_1_1CA1C(&fit, cam, view, &targets);
    dist = fit.dist;
    M725_CamFitKill(&fit);
    if (targets.data) {
        fn_1_1BA10(targets.data);
    }
    return dist;
}









void fn_1_1CA1C(M725_CAMFIT *fit, M725_CAMERA *cam, M725_FITVIEW *view, M725_VECTOR *targets)
{
    if (fn_1_1CAAC(fit, cam, targets) > 0) {
        fn_1_1CC74(fit, view);
        fn_1_1CE14(fit);
        fn_1_1D0EC(fit);
        fn_1_1D1C0(fit, view);
        fn_1_1D4D0(fit, cam);
    }
}

/* Collects the targets with a radius, in view space. */
s32 fn_1_1CAAC(M725_CAMFIT *fit, M725_CAMERA *cam, M725_VECTOR *targets)
{
    s32 num = targets->size;
    s32 i;
    if (num <= 0) {
        return 0;
    }
    C_MTXLookAt(fit->view, &cam->pos, &cam->up, &cam->target);
    fn_1_1E1F8(&fit->pts);
    fit->rad.size = 0;
    fn_1_1DFD4(&fit->pts, num);
    fn_1_1D8AC(&fit->rad, num);
    for (i = 0; i < num; i++) {
        M725_FITTARGET *target = ((M725_FITTARGET **)targets->data)[i];
        float radius = target->radius;
        if (!(radius <= 0.0f)) {
            fn_1_1D9E0(&fit->pts, (HuVecF *)fit->pts.data + fit->pts.size, 1, &target->pos);
            fn_1_353C(&fit->rad, (u32 *)fit->rad.data + fit->rad.size, 1, (u32 *)&radius);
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

void fn_1_1CC74(M725_CAMFIT *fit, M725_FITVIEW *view)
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
void fn_1_1CE14(M725_CAMFIT *fit)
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

void fn_1_1D0EC(M725_CAMFIT *fit)
{
    fit->halfW = (fit->maxX - fit->minX) * 0.5f / fit->scaleX;
    fit->halfH = (fit->maxY - fit->minY) * 0.5f / fit->scaleY;
    fit->dist = (fit->halfW > fit->halfH) ? fit->halfW : fit->halfH;
}

/* Widens the bounds to the view's aspect ratio and adds the margins. */
void fn_1_1D1C0(M725_CAMFIT *fit, M725_FITVIEW *view)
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

void fn_1_1D4D0(M725_CAMFIT *fit, M725_CAMERA *cam)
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

void fn_1_1D598(M725_FITVIEW *view)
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
void fn_1_1D62C(M725_FITVIEW *view, u16 bit)
{
    float fov;
    float near;
    float far;
    Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
    Hu3DCameraPerspectiveSet(bit, 57.29578f * view->fov, near, far, view->w / view->h);
}

/* Reads the fov of a Hu3D camera into the view (in radians). */
void fn_1_1D6A4(M725_FITVIEW *view, u16 bit)
{
    float tmp;
    Hu3DCameraPerspectiveGet(bit, &view->fov, &tmp, &tmp);
    view->fov = 0.017453292f * view->fov;
}

M725_VECTOR *fn_1_1D6FC(M725_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_1E254(vec, 0);
        }
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

M725_VECTOR *fn_1_1D75C(M725_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1E254(vec, 0);
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}



/* vector<u32>(num, value): from m708's game (fn_1_4AD4) */
void fn_1_1D7B4(M725_VECTOR *vec, s32 num, void *value)
{
    if (num) {
        u32 *data;
        u32 n;
        if ((u32)num > 0x3FFFFFFF) {
            fprintf(M725_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_1B910(num * 4);
        if (data == NULL) {
            fprintf(M725_STDERR, "Memory allocation failure");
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

/* vector<u32>::reserve: from m708's game (fn_1_6A48) */
void fn_1_1D8AC(M725_VECTOR *vec, u32 num)
{
    M725_VectorReserve(vec, num, 4, 0x3FFFFFFF);
}

void fn_1_1D9E0(M725_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    M725_VectorInsert(vec, pos, num, value, sizeof(HuVecF), 0x15555555);
}

void fn_1_1DFD4(M725_VECTOR *vec, u32 num)
{
    M725_VectorReserve(vec, num, sizeof(HuVecF), 0x15555555);
}

void fn_1_1E1F8(M725_VECTOR *vec)
{
    vec->size = 0;
}

void *fn_1_1E254(M725_VECTOR *vec, s16 del)
{
    if (vec) {
        vec->size = 0;
        if (vec->data) {
            fn_1_1BA10(vec->data);
        }
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

/* ---- camera_ut1.cpp ---- */

static inline void M725_CamFromQuat(M725_CAMERA *cam, HuVecF *pos, Quaternion *rot)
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

void fn_1_1E2F8(M725_CAMERA *cam, M725_CAMQUAT *src)
{
    M725_CamFromQuat(cam, &src->pos, &src->rot);
}

void fn_1_1E398(M725_CAMERA *cam, M725_CAMQUAT *dst)
{
    Mtx m;
    fn_1_1C2A8(cam, m);
    dst->pos.x = cam->pos.x;
    dst->pos.y = cam->pos.y;
    dst->pos.z = cam->pos.z;
    C_QUATMtx(&dst->rot, m);
}

/* Blends two cameras given as position and orientation. */
void fn_1_1E3FC(M725_CAMERA *cam, M725_CAMQUAT *a, M725_CAMQUAT *b, float t)
{
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    C_QUATSlerp(&a->rot, &b->rot, &rot, t);
    PSVECScale(&a->pos, &va, 1.0f - t);
    PSVECScale(&b->pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M725_CamFromQuat(cam, &pos, &rot);
}

/* Blends two look-at cameras. */
void fn_1_1E50C(M725_CAMERA *cam, M725_CAMERA *a, M725_CAMERA *b, float t)
{
    Mtx m;
    M725_CAMQUAT qa;
    M725_CAMQUAT qb;
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    fn_1_1C2A8(a, m);
    qa.pos.x = a->pos.x;
    qa.pos.y = a->pos.y;
    qa.pos.z = a->pos.z;
    C_QUATMtx(&qa.rot, m);
    fn_1_1C2A8(b, m);
    qb.pos.x = b->pos.x;
    qb.pos.y = b->pos.y;
    qb.pos.z = b->pos.z;
    C_QUATMtx(&qb.rot, m);
    C_QUATSlerp(&qa.rot, &qb.rot, &rot, t);
    PSVECScale(&qa.pos, &va, 1.0f - t);
    PSVECScale(&qb.pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M725_CamFromQuat(cam, &pos, &rot);
}

/* ---- chara_motion.cpp ---- */


/* ---- tagged points (M725_TAGPT) ---- */
M725_TAGPT *lbl_1_bss_1E0;

M725_TAGPT *fn_1_1E67C(M725_TAGPT *pt, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    fn_1_1EAE4(pt);
    pt->v[3] = 1.0f;
    return pt;
}

M725_TAGPT *fn_1_1E6F4(M725_TAGPT *pt, M725_TAGPT *src)
{
    fn_1_1E868(pt, src);
    fn_1_1EAE4(pt);
    return pt;
}

M725_TAGPT *fn_1_1E738(M725_TAGPT *pt, float *v, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    pt->v[0] = v[0];
    pt->v[1] = v[1];
    pt->v[2] = v[2];
    pt->v[3] = v[3];
    fn_1_1EAE4(pt);
    return pt;
}

M725_TAGPT *fn_1_1E7CC(M725_TAGPT *pt, HuVecF *v, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    pt->v[0] = v->x;
    pt->v[1] = v->y;
    pt->v[2] = v->z;
    fn_1_1EAE4(pt);
    pt->v[3] = 1.0f;
    return pt;
}

void fn_1_1E868(M725_TAGPT *pt, M725_TAGPT *src)
{
    pt->v[0] = src->v[0];
    pt->v[1] = src->v[1];
    pt->v[2] = src->v[2];
    pt->v[3] = src->v[3];
    pt->id = src->id;
    pt->flagA = src->flagA;
    pt->flagB = src->flagB;
}

void fn_1_1E8D0(M725_TAGPT *pt, float *v)
{
    pt->v[0] = v[0];
    pt->v[1] = v[1];
    pt->v[2] = v[2];
    pt->v[3] = v[3];
}

void fn_1_1E8F4(M725_TAGPT *pt, HuVecF *v)
{
    pt->v[0] = v->x;
    pt->v[1] = v->y;
    pt->v[2] = v->z;
}

M725_TAGPT *fn_1_1E910(M725_TAGPT *pt, s16 del)
{
    if (pt != NULL) {
        fn_1_1EB04(pt);
        if (del > 0) {
            fn_1_1BA10(pt);
        }
    }
    return pt;
}

/* Every point with flag A and this id, appended to out. */
void fn_1_1E964(M725_VECTOR *out, s32 id)
{
    M725_TAGPT *pt;
    for (pt = lbl_1_bss_1E0; pt != NULL; pt = pt->next) {
        if (pt->flagA && pt->id == id) {
            fn_1_353C(out, (u32 *)out->data + out->size, 1, (u32 *)&pt);
        }
    }
}

/* Every point with flag B and this id, appended to out. */
void fn_1_1EA24(M725_VECTOR *out, s32 id)
{
    M725_TAGPT *pt;
    for (pt = lbl_1_bss_1E0; pt != NULL; pt = pt->next) {
        if (pt->flagB && pt->id == id) {
            fn_1_353C(out, (u32 *)out->data + out->size, 1, (u32 *)&pt);
        }
    }
}

void fn_1_1EAE4(M725_TAGPT *pt)
{
    pt->next = lbl_1_bss_1E0;
    lbl_1_bss_1E0 = pt;
}

void fn_1_1EB04(M725_TAGPT *pt)
{
    M725_TAGPT **link = &lbl_1_bss_1E0;
    while (*link != pt) {
        link = &(*link)->next;
    }
    *link = pt->next;
}

void fn_1_1EB40(M725_TAGPT *pt, s32 id)
{
    pt->id = id;
}

void fn_1_1EB50(M725_TAGPT *pt)
{
    pt->flagA = 0;
}

void fn_1_1EB64(M725_TAGPT *pt)
{
    pt->flagA = 1;
}

void fn_1_1EB78(M725_TAGPT *pt)
{
    pt->flagB = 0;
}

void fn_1_1EB8C(M725_TAGPT *pt)
{
    pt->flagB = 1;
}

void *lbl_1_data_658[8] = { NULL, NULL, NULL, NULL, fn_1_1EF18, fn_1_1EF10, fn_1_1EC38, fn_1_1EEB0 };

M725_CAMMOTION *fn_1_1EBA0(M725_CAMMOTION *cam, u32 dataNum, u16 camBit)
{
    cam->model.id = -1;
    fn_1_246BC(&cam->listener, 1002);
    cam->vtbl = lbl_1_data_658;
    cam->listener.vtbl = &lbl_1_data_658[2];
    cam->motion = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_1ECC8(cam, camBit);
    fn_1_28A48(&cam->model, 0x40000002);
    return cam;
}

M725_CAMMOTION *fn_1_1EC38(M725_CAMMOTION *cam, s16 del)
{
    if (cam) {
        cam->vtbl = lbl_1_data_658;
        cam->listener.vtbl = &lbl_1_data_658[2];
        Hu3DMotionKill(cam->motion);
        fn_1_24798(&cam->listener, 0);
        if (cam) {
            fn_1_28A00(&cam->model, -1);
        }
        if (del > 0) {
            fn_1_1BA10(cam);
        }
    }
    return cam;
}

void fn_1_1ECC8(M725_CAMMOTION *cam, u16 camBit)
{
    fn_1_28A00(&cam->model, Hu3DModelCameraCreate(cam->motion, camBit));
    Hu3DCameraMotionStart(cam->model.id, camBit);
    fn_1_28DDC(&cam->model, 0);
    fn_1_29BA4(&cam->model, 1.0f, 1);
}

void fn_1_1ED54(M725_CAMMOTION *cam, u16 camBit)
{
    if (fn_1_1EE04(cam)) {
        Hu3DCameraMotionOn(cam->model.id, camBit);
    }
}

void fn_1_1EDB0(M725_CAMMOTION *cam)
{
    if (fn_1_1EE04(cam)) {
        Hu3DCameraMotionOff(cam->model.id);
    }
}

u8 fn_1_1EE04(M725_CAMMOTION *cam)
{
    return cam->model.id != -1;
}

/* Playback position from 0 to 1. */
float fn_1_1EE38(M725_CAMMOTION *cam)
{
    float max;
    if (cam->model.id == -1) {
        return 0.0f;
    }
    max = fn_1_29B08(&cam->model);
    return fn_1_29A1C(&cam->model) / max;
}

/* Frees the camera model once the motion has ended. */
void fn_1_1EEB0(M725_CAMMOTION *cam)
{
    if (cam->model.id != -1 && fn_1_29D4C(&cam->model)) {
        fn_1_28A00(&cam->model, -1);
    }
}

#ifdef __MWERKS__
asm void fn_1_1EF10(M725_LISTENER *listener)
{
    nofralloc
    subi r3, r3, 4
    b fn_1_1EEB0
}
#else
void fn_1_1EF10(M725_LISTENER *listener)
{
    fn_1_1EEB0((M725_CAMMOTION *)((u8 *)listener - 4));
}
#endif

#ifdef __MWERKS__
asm M725_CAMMOTION *fn_1_1EF18(M725_LISTENER *listener, s16 del)
{
    nofralloc
    subi r3, r3, 4
    b fn_1_1EC38
}
#else
M725_CAMMOTION *fn_1_1EF18(M725_LISTENER *listener, s16 del)
{
    return fn_1_1EC38((M725_CAMMOTION *)((u8 *)listener - 4), del);
}
#endif

M725_MODEL *fn_1_1EF20(M725_MODEL *model, s16 del)
{
    if (model) {
        fn_1_28A00(model, -1);
        if (del > 0) {
            fn_1_1BA10(model);
        }
    }
    return model;
}


























/* Motion id for a data number, loading it the first time it is asked for. */


/* ---- debug.cpp ---- */




void fn_1_1EF78(void) { }

void fn_1_1EF7C(void) { }

M725_DEBUGCAM *fn_1_1EF80(M725_DEBUGCAM *dbg)
{
    dbg->flag7 = 0;
    dbg->flag6 = 0;
    dbg->flag5 = 1;
    fn_1_1C3B8(&dbg->cam);
    return dbg;
}

void fn_1_1EFE4(M725_DEBUGCAM *dbg, s32 a, s32 b) { }

M725_CAMERA *fn_1_1EFE8(M725_CAMERA *dst, M725_CAMERA *src)
{
    *dst = *src;
    return dst;
}

/* ---- event.cpp: CEventBroadcaster and its std::map / std::set / priority_queue code ---- */

M725_BROADCASTER *lbl_1_bss_1E8;
void *lbl_1_bss_1EC;

/* CEventReceiver vtables: slot 3 is OnEvent, pure in the base. */
void *lbl_1_data_6B0[4] = { NULL, NULL, fn_1_1FE1C, NULL };
void *lbl_1_data_6C0[4] = { NULL, NULL, fn_1_233D8, NULL };


#define M725_SET_END(set) ((M725_TREENODE *)&(set)->root)
#define M725_SET_PARENT(node, parent) ((node)->parentColor = (u32)(parent) | ((node)->parentColor & 1))

static inline M725_TREENODE *M725_TreeMin(M725_TREENODE *node)
{
    while (node->left) {
        node = node->left;
    }
    return node;
}

/* In-order successor; the header (end) follows the last node. */
static inline M725_TREENODE *M725_TreeNext(M725_TREENODE *node)
{
    M725_TREENODE *parent;
    if (node->right) {
        return M725_TreeMin(node->right);
    }
    while (node != (parent = M725_TREE_PARENT(node))->left) {
        node = parent;
    }
    return parent;
}

/* Links a new node under parent and rebalances. */
static inline void M725_TreeLink(u32 *size, M725_TREENODE **rootp, M725_TREENODE **leftmostp, M725_TREENODE *parent, u8 left,
    u8 leftmost, M725_TREENODE *node)
{
    node->right = NULL;
    node->left = NULL;
    M725_SET_PARENT(node, parent);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    (*size)++;
    fn_1_1AF90(node, *rootp);
    if (leftmost) {
        *leftmostp = node;
    }
}

static inline void M725_BroadcasterInit(M725_BROADCASTER *bc)
{
    u8 comp;
    u8 alloc;
    u8 qcomp;
    M725_VECTOR empty;
    fn_1_21164(&bc->channels, &comp, &alloc);
    empty.cap = 0;
    empty.size = 0;
    empty.data = NULL;
    fn_1_240D4(&bc->queue, &qcomp, &empty);
    fn_1_23650(&empty, 0);
    lbl_1_bss_1E8 = bc;
    bc->frame = 0;
    bc->time = 0.0f;
}

M725_BROADCASTER *fn_1_1F048(M725_BROADCASTER *bc)
{
    M725_BroadcasterInit(bc);
    return bc;
}

M725_EVQUEUE *fn_1_1F100(M725_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue && queue) {
            fn_1_23650(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_1BA10(queue);
        }
    }
    return queue;
}

M725_EVQUEUE *fn_1_1F168(M725_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue) {
            fn_1_23650(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_1BA10(queue);
        }
    }
    return queue;
}

M725_VECTOR *fn_1_1F1C8(M725_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_23650(vec, 0);
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

M725_TREE *fn_1_1F220(M725_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_20830(map, (M725_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_1BA10(map);
        }
    }
    return map;
}

static inline void M725_BroadcasterKill(M725_BROADCASTER *bc)
{
    lbl_1_bss_1E8 = NULL;
    if (&bc->queue && &bc->queue && &bc->queue) {
        fn_1_23650(&bc->queue.events, 0);
    }
    if (bc && bc && bc->channels.root) {
        fn_1_20830(&bc->channels, (M725_CHNODE *)bc->channels.root);
    }
}

M725_BROADCASTER *fn_1_1F2A4(M725_BROADCASTER *bc, s16 del)
{
    if (bc) {
        M725_BroadcasterKill(bc);
        if (del > 0) {
            fn_1_1BA10(bc);
        }
    }
    return bc;
}

/* Subscribes value to channel ch, adding the channel the first time. */
void fn_1_1F370(M725_TREE *map, s32 ch, void *value)
{
    M725_INSRESULT result;
    M725_CHNODE *it;
    fn_1_2066C(&it, map, &ch);
    if (it == (M725_CHNODE *)M725_TREE_END(map)) {
        M725_SET set;
        M725_CHPAIR pair;
        M725_CHPAIR copy;
        M725_INSRESULT ins;
        u8 comp;
        u8 alloc;
        fn_1_21844(&set, &comp, &alloc);
        fn_1_232A0(&pair, ch, &set);
        copy.ch = pair.ch;
        fn_1_21740(&copy.set, &pair.set);
        fn_1_21010(&ins, map, &copy);
        it = ins.node;
        if (copy.set.root) {
            fn_1_211A4(&copy.set, copy.set.root);
        }
        if (pair.set.root) {
            fn_1_211A4(&pair.set, pair.set.root);
        }
        if (set.root) {
            fn_1_211A4(&set, set.root);
        }
    }
    fn_1_21604(&result, &it->set, &value);
}

M725_CHPAIR *fn_1_1F51C(M725_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_211A4(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_1BA10(pair);
        }
    }
    return pair;
}

M725_CHPAIR *fn_1_1F5B0(M725_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_211A4(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_1BA10(pair);
        }
    }
    return pair;
}

/* Unsubscribes value from every channel. */
void fn_1_1F644(M725_TREE *map, void *value)
{
    M725_TREENODE *it = map->leftmost;
    M725_TREENODE *end = M725_TREE_END(map);
    while (it != end) {
        fn_1_205D0(&((M725_CHNODE *)it)->set, &value);
        fn_1_20778(&it);
    }
}

void *fn_1_1F6D4(void *owner)
{
    M725_BROADCASTER *bc;
    lbl_1_bss_1EC = owner;
    bc = fn_1_1B910(sizeof(M725_BROADCASTER));
    if (bc) {
        M725_BroadcasterInit(bc);
    }
    return owner;
}

void *fn_1_1F7A8(void *owner, s16 del)
{
    if (owner) {
        M725_BROADCASTER *bc = lbl_1_bss_1E8;
        if (bc) {
            M725_BroadcasterKill(bc);
            fn_1_1BA10(bc);
        }
        if (owner) {
            lbl_1_bss_1EC = NULL;
        }
        if (del > 0) {
            fn_1_1BA10(owner);
        }
    }
    return owner;
}

/* Advances the clock one frame and delivers the queued messages that are due. */
void fn_1_1F8AC(void)
{
    M725_BROADCASTER *bc = lbl_1_bss_1E8;
    float time;
    if (bc) {
        bc->frame++;
        time = fn_1_23430(bc->frame);
        bc->time = time;
        while (bc->queue.events.size) {
            M725_EVENT *event = bc->queue.events.data;
            if (event->time > time) {
                break;
            }
            fn_1_1F97C(bc, (M725_EVMSG *)event);
            fn_1_23FBC(&bc->queue);
        }
    }
}

static inline void M725_Dispatch(M725_BROADCASTER *bc, M725_EVMSG *msg)
{
    M725_CHNODE *it;
    fn_1_2066C(&it, &bc->channels, &msg->ch);
    if (it != (M725_CHNODE *)M725_TREE_END(&bc->channels) && it->set.size) {
        M725_EVFUNC func;
        M725_TREENODE *node;
        M725_TREENODE *end = M725_SET_END(&it->set);
        func.func = fn_1_1FB44;
        func.msg = msg;
        for (node = it->set.leftmost; node != end; fn_1_20778(&node)) {
            func.func((M725_EVRECV *)node->key, func.msg);
        }
    }
    else {
        printf("CEventBroadcaster::WARNING\nlistener not found in ch.%d\n", msg->ch);
    }
}

void fn_1_1F97C(M725_BROADCASTER *bc, M725_EVMSG *msg)
{
    M725_Dispatch(bc, msg);
}

u8 fn_1_1FB44(M725_EVRECV *recv, M725_EVMSG *msg)
{
    ((void (*)(M725_EVRECV *, M725_EVMSG *))recv->vtbl[3])(recv, msg);
    return 0;
}

static inline void M725_Send(M725_EVMSG *msg, float delay)
{
    M725_BROADCASTER *bc = lbl_1_bss_1E8;
    if (bc) {
        if (delay > 0.0f) {
            M725_EVENT event;
            float time = bc->time + delay;
            event.ch = msg->ch;
            event.p1 = msg->p1;
            event.p2 = msg->p2;
            event.time = time;
            fn_1_24040(&bc->queue, &event);
        }
        else {
            M725_Dispatch(bc, msg);
        }
    }
}

void fn_1_1FB84(M725_EVMSG *msg, float delay)
{
    M725_Send(msg, delay);
}

/* CEventReceiver ctor and dtor. */
M725_EVRECV *fn_1_1FE00(M725_EVRECV *recv)
{
    recv->vtbl = lbl_1_data_6C0;
    recv->vtbl = lbl_1_data_6B0;
    return recv;
}

M725_EVRECV *fn_1_1FE1C(M725_EVRECV *recv, s16 del)
{
    if (recv) {
        M725_BROADCASTER *bc;
        recv->vtbl = lbl_1_data_6B0;
        bc = lbl_1_bss_1E8;
        if (bc) {
            fn_1_1F644(&bc->channels, recv);
        }
        if (recv) {
            recv->vtbl = lbl_1_data_6C0;
        }
        if (del > 0) {
            fn_1_1BA10(recv);
        }
    }
    return recv;
}

void fn_1_1FF08(M725_EVRECV *recv, s32 ch)
{
    fn_1_1F370(&lbl_1_bss_1E8->channels, ch, recv);
}

void fn_1_1FF5C(s32 ch, s32 p1, s32 p2, float delay)
{
    M725_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = p2;
    M725_Send(&msg, delay);
}

void fn_1_20220(s32 ch, s32 p1, float delay)
{
    M725_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = 0;
    M725_Send(&msg, delay);
}

M725_TREE *fn_1_204D8(M725_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_20830(map, (M725_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_1BA10(map);
        }
    }
    return map;
}

M725_SET *fn_1_20554(M725_SET *set, s16 del)
{
    if (set) {
        if (set->root) {
            fn_1_211A4(set, set->root);
        }
        if (del > 0) {
            fn_1_1BA10(set);
        }
    }
    return set;
}

/* set::erase(value): 1 if it was there. */
u8 fn_1_205D0(M725_SET *set, void **value)
{
    M725_TREENODE *it;
    fn_1_21884(&it, set, value);
    if (it == M725_SET_END(set)) {
        return 0;
    }
    fn_1_22384(set, &it);
    return 1;
}

/* map::find (signed keys). */
void fn_1_2066C(M725_CHNODE **result, M725_TREE *map, s32 *ch)
{
    M725_CHNODE *node = (M725_CHNODE *)map->root;
    M725_CHNODE *lower = (M725_CHNODE *)M725_TREE_END(map);
    while (node) {
        if (!(node->ch < *ch)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == (M725_CHNODE *)M725_TREE_END(map) || *ch < lower->ch) {
        *result = (M725_CHNODE *)M725_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* iterator++ */
void fn_1_20778(M725_TREENODE **it)
{
    *it = M725_TreeNext(*it);
}

/* Destroys a channel subtree with its listener sets. */
void fn_1_20830(M725_TREE *map, M725_CHNODE *node)
{
    if (node->left) {
        fn_1_20830(map, node->left);
    }
    if (node->right) {
        fn_1_20830(map, node->right);
    }
    fn_1_1F51C((M725_CHPAIR *)&node->ch, -1);
    fn_1_1BA10(node);
}

void *fn_1_20FF8(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_21000(void *tree)
{
    return tree;
}

void *fn_1_21004(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_2100C(void *tree)
{
    return tree;
}

/* map::insert(pair) */
void fn_1_21010(M725_INSRESULT *result, M725_TREE *map, void *pair)
{
    M725_CHPAIR *value = pair;
    M725_CHNODE *found = NULL;
    M725_CHNODE *parent = (M725_CHNODE *)M725_TREE_END(map);
    M725_CHNODE *node = (M725_CHNODE *)map->root;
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
        result->node = fn_1_2196C(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void *fn_1_21164(M725_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M725_TREE_END(map);
    return map;
}

void fn_1_211A4(M725_SET *set, M725_TREENODE *node)
{
    if (node->left) {
        fn_1_211A4(set, node->left);
    }
    if (node->right) {
        fn_1_211A4(set, node->right);
    }
    fn_1_1BA10(node);
}

/* set::insert(value) */
void fn_1_21604(M725_INSRESULT *result, M725_SET *set, void **value)
{
    M725_TREENODE *found = NULL;
    M725_TREENODE *parent = M725_SET_END(set);
    M725_TREENODE *node = set->root;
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
        result->node = fn_1_21AAC(set, parent, left, leftmost, value);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

/* set copy constructor */
M725_SET *fn_1_21740(M725_SET *dst, M725_SET *src)
{
    dst->size = src->size;
    dst->root = src->root;
    dst->leftmost = src->leftmost;
    if (src->root) {
        dst->root = fn_1_21BF8(dst, src->root);
        M725_SET_PARENT(dst->root, M725_SET_END(dst));
        dst->leftmost = M725_TreeMin(dst->root);
    }
    else {
        dst->leftmost = M725_SET_END(dst);
    }
    return dst;
}

void *fn_1_21844(M725_SET *set, u8 *comp, u8 *alloc)
{
    set->size = 0;
    set->root = NULL;
    set->leftmost = M725_SET_END(set);
    return set;
}

/* set::find */
void fn_1_21884(M725_TREENODE **result, M725_SET *set, void **value)
{
    M725_TREENODE *node = set->root;
    M725_TREENODE *lower = M725_SET_END(set);
    while (node) {
        if (!(node->key < (u32)*value)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M725_SET_END(set) || (u32)*value < lower->key) {
        *result = M725_SET_END(set);
    }
    else {
        *result = lower;
    }
}


M725_CHNODE *fn_1_2196C(M725_TREE *map, M725_CHNODE *parent, u8 left, u8 leftmost, void *pair)
{
    M725_CHNODE *node;
    if (map->size > (u32)-2) {
        fprintf(M725_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1B910(sizeof(M725_CHNODE));
    if (node == NULL) {
        fprintf(M725_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    fn_1_234DC(&map->root, (M725_CHPAIR *)&node->ch, pair);
    M725_TreeLink(&map->size, &map->root, &map->leftmost, (M725_TREENODE *)parent, left, leftmost, (M725_TREENODE *)node);
    return node;
}

M725_TREENODE *fn_1_21AAC(M725_SET *set, M725_TREENODE *parent, u8 left, u8 leftmost, void **value)
{
    M725_TREENODE *node;
    if (set->size > (u32)-2) {
        fprintf(M725_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1B910(0x10);
    if (node == NULL) {
        fprintf(M725_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = (u32)*value;
    }
    M725_TreeLink(&set->size, &set->root, &set->leftmost, parent, left, leftmost, node);
    return node;
}

/* Copies a listener subtree. */
M725_TREENODE *fn_1_21BF8(M725_SET *set, M725_TREENODE *src)
{
    M725_TREENODE *node = fn_1_1B910(0x10);
    if (node == NULL) {
        fprintf(M725_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    node->right = NULL;
    node->left = NULL;
    node->key = src->key;
    node->parentColor = (node->parentColor & ~1) | (src->parentColor & 1);
    if (src->left) {
        node->left = fn_1_21BF8(set, src->left);
        M725_SET_PARENT(node->left, node);
    }
    if (src->right) {
        node->right = fn_1_21BF8(set, src->right);
        M725_SET_PARENT(node->right, node);
    }
    return node;
}

void fn_1_222E8(u32 *parentColor, u8 red)
{
    if (red) {
        *parentColor |= 1;
    }
    else {
        *parentColor &= ~1;
    }
}

void fn_1_22314(M725_TREENODE *node, u8 red)
{
    if (red) {
        node->parentColor |= 1;
    }
    else {
        node->parentColor &= ~1;
    }
}

u8 fn_1_22340(M725_TREENODE *node)
{
    return (node->parentColor & 1) != 0;
}

void fn_1_22370(u32 *parentColor, M725_TREENODE *parent)
{
    *parentColor = (u32)parent | (*parentColor & 1);
}

/* set::erase(iterator) */
void fn_1_22384(M725_SET *set, M725_TREENODE **it)
{
    M725_TREENODE *node = *it;
    if (*it == set->leftmost) {
        *it = M725_TreeNext(*it);
        set->leftmost = *it;
    }
    fn_1_224C0(node, set->root);
    fn_1_1BA10(node);
    set->size--;
}

/* Unlinks z from the tree whose root is given and restores the red-black rules. */
void fn_1_224C0(M725_TREENODE *z, M725_TREENODE *root)
{
    M725_TREENODE *y = z;
    M725_TREENODE *x;
    M725_TREENODE *xParent;
    M725_TREENODE *w;
    M725_TREENODE *zParent;
    u32 color;

    if (y->left == NULL) {
        x = y->right;
    }
    else if (y->right == NULL) {
        x = y->left;
    }
    else {
        y = M725_TreeMin(y->right);
        x = y->right;
    }
    zParent = M725_TREE_PARENT(z);
    if (y != z) {
        M725_SET_PARENT(z->left, y);
        y->left = z->left;
        if (y != z->right) {
            xParent = M725_TREE_PARENT(y);
            if (x) {
                M725_SET_PARENT(x, xParent);
            }
            xParent->left = x;
            y->right = z->right;
            M725_SET_PARENT(z->right, y);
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
            M725_SET_PARENT(x, xParent);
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
    if (M725_TREE_RED(z)) {
        return;
    }
    while (x != root && (x == NULL || !M725_TREE_RED(x))) {
        if (x == xParent->left) {
            w = xParent->right;
            if (M725_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_1B498(xParent, &root);
                w = xParent->right;
            }
            if ((w->left == NULL || !M725_TREE_RED(w->left)) && (w->right == NULL || !M725_TREE_RED(w->right))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M725_TREE_PARENT(xParent);
            }
            else {
                if (w->right == NULL || !M725_TREE_RED(w->right)) {
                    if (w->left) {
                        w->left->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_1B3D0(w, &root);
                    w = xParent->right;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->right) {
                    w->right->parentColor &= ~1;
                }
                fn_1_1B498(xParent, &root);
                break;
            }
        }
        else {
            w = xParent->left;
            if (M725_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                fn_1_1B3D0(xParent, &root);
                w = xParent->left;
            }
            if ((w->right == NULL || !M725_TREE_RED(w->right)) && (w->left == NULL || !M725_TREE_RED(w->left))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M725_TREE_PARENT(xParent);
            }
            else {
                if (w->left == NULL || !M725_TREE_RED(w->left)) {
                    if (w->right) {
                        w->right->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    fn_1_1B498(w, &root);
                    w = xParent->left;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->left) {
                    w->left->parentColor &= ~1;
                }
                fn_1_1B3D0(xParent, &root);
                break;
            }
        }
    }
    if (x) {
        x->parentColor &= ~1;
    }
}

void *fn_1_232A0(void *pair, s32 ch, M725_SET *set)
{
    M725_CHPAIR *p = pair;
    p->ch = ch;
    fn_1_21740(&p->set, set);
    return p;
}

M725_SET *fn_1_232F8(M725_SET *set, s16 del)
{
    if (set) {
        if (set && set->root) {
            fn_1_211A4(set, set->root);
        }
        if (del > 0) {
            fn_1_1BA10(set);
        }
    }
    return set;
}

void *fn_1_2337C(void *owner, s16 del)
{
    if (owner) {
        lbl_1_bss_1EC = NULL;
        if (del > 0) {
            fn_1_1BA10(owner);
        }
    }
    return owner;
}

M725_EVRECV *fn_1_233D8(M725_EVRECV *recv, s16 del)
{
    if (recv) {
        recv->vtbl = lbl_1_data_6C0;
        if (del > 0) {
            fn_1_1BA10(recv);
        }
    }
    return recv;
}

/* Frames to seconds. */
float fn_1_23430(float frames)
{
    return 0.016666666666666666 * frames;
}

void fn_1_23448(void *alloc) { }
void fn_1_2344C(void *alloc) { }
void fn_1_23450(void *alloc) { }
void fn_1_23454(void *alloc) { }
void fn_1_23458(void *alloc) { }

void fn_1_2345C(void *alloc, void *ptr)
{
    fn_1_1BA10(ptr);
}

void fn_1_23484(void *alloc) { }

void fn_1_23488(void *alloc, void *ptr)
{
    fn_1_1BA10(ptr);
}

void fn_1_234B0(void *alloc, void *pair)
{
    fn_1_1F51C(pair, -1);
}


void fn_1_234DC(void *alloc, M725_CHPAIR *dst, M725_CHPAIR *src)
{
    if (dst) {
        fn_1_23530(dst, src);
    }
}


void *fn_1_23530(M725_CHPAIR *dst, M725_CHPAIR *src)
{
    dst->ch = src->ch;
    fn_1_2357C(&dst->set, &src->set);
    return dst;
}

M725_SET *fn_1_2357C(M725_SET *dst, M725_SET *src)
{
    fn_1_21740(dst, src);
    return dst;
}

void fn_1_235B8(void *alloc, u32 *ptr, u32 *value)
{
    if (ptr) {
        *ptr = *value;
    }
}

void *fn_1_235EC(void *alloc, u32 num)
{
    void *ptr = fn_1_1B910(num * 16);
    if (ptr == NULL) {
        fprintf(M725_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    return ptr;
}


void *fn_1_23650(M725_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_236DC(vec);
        if (vec->data) {
            fn_1_1BA10(vec->data);
        }
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

void fn_1_236DC(M725_VECTOR *vec)
{
    vec->size = 0;
}

/* vector::assign(first, last) into an empty vector */
void fn_1_23738(M725_VECTOR *vec, M725_EVENT *first, M725_EVENT *last, u8 *alloc)
{
    u32 num = last - first;
    if (num) {
        M725_EVENT *data;
        u32 i;
        if (num > 0x0FFFFFFF) {
            fprintf(M725_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_1B910(num * sizeof(M725_EVENT));
        if (data == NULL) {
            fprintf(M725_STDERR, "Memory allocation failure");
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

void fn_1_238B8(M725_VECTOR *vec, M725_EVENT *pos, s32 num, M725_EVENT *value)
{
    M725_VectorInsert(vec, pos, num, value, sizeof(M725_EVENT), 0x0FFFFFFF);
}

/* priority_queue::pop */
void fn_1_23FBC(M725_EVQUEUE *queue)
{
    u8 comp = queue->comp;
    M725_EVENT *data = queue->events.data;
    fn_1_242E0(data, data + queue->events.size, &comp);
    queue->events.size--;
}

/* priority_queue::push */
void fn_1_24040(M725_EVQUEUE *queue, M725_EVENT *event)
{
    u8 comp;
    M725_EVENT *data;
    fn_1_238B8(&queue->events, (M725_EVENT *)queue->events.data + queue->events.size, 1, event);
    comp = queue->comp;
    data = queue->events.data;
    fn_1_241B8(data, data + queue->events.size, &comp);
}

M725_EVQUEUE *fn_1_240D4(M725_EVQUEUE *queue, u8 *comp, M725_VECTOR *src)
{
    u8 alloc;
    u8 heapComp;
    M725_EVENT *data;
    queue->events.cap = 0;
    queue->events.size = 0;
    queue->events.data = NULL;
    data = src->data;
    fn_1_23738(&queue->events, data, data + src->size, &alloc);
    queue->comp = *comp;
    heapComp = queue->comp;
    data = queue->events.data;
    fn_1_24404(data, data + queue->events.size, &heapComp);
    return queue;
}

/* push_heap: the earliest time on top. */
void fn_1_241B8(M725_EVENT *first, M725_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 hole;
    s32 parent;
    M725_EVENT value;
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
void fn_1_242E0(M725_EVENT *first, M725_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    M725_EVENT value;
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
        fn_1_2458C(first, num, 0, &value, comp);
    }
}

/* make_heap */
void fn_1_24404(M725_EVENT *first, M725_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 parent;
    if (num < 2) {
        return;
    }
    for (parent = (num - 2) / 2;; parent--) {
        s32 child = 2 * parent + 2;
        M725_EVENT value;
        if (child == num || first[child].time > first[child - 1].time) {
            child--;
        }
        if (first[parent].time > first[child].time) {
            value = first[parent];
            first[parent] = first[child];
            fn_1_2458C(first, num, child, &value, comp);
        }
        if (parent == 0) {
            break;
        }
    }
}

/* Sifts value down from hole. */
void fn_1_2458C(M725_EVENT *first, s32 len, s32 hole, M725_EVENT *value, u8 *comp)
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

M725_GOBJMAN *lbl_1_bss_54;


void *lbl_1_data_740[4] = { NULL, NULL, fn_1_24798, NULL };

void *fn_1_24678(void *a, void *b)
{
    return b;
}

void fn_1_24680(char *msg)
{
    fprintf(M725_STDERR, msg);
    fn_800F6464();
}

/* CEventListener: a list node in the game object manager under its event id. */
M725_LISTENER *fn_1_246BC(M725_LISTENER *obj, s32 eventId)
{
    fn_1_26C50(&obj->node);
    obj->vtbl = lbl_1_data_740;
    obj->eventId = eventId;
    fn_1_24B40(lbl_1_bss_54, obj);
    return obj;
}

M725_LISTENER *fn_1_24740(M725_LISTENER *obj, s16 del)
{
    if (obj) {
        fn_1_26C5C(&obj->node, 0);
        if (del > 0) {
            fn_1_1BA10(obj);
        }
    }
    return obj;
}

M725_LISTENER *fn_1_24798(M725_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_740;
        if (obj) {
            fn_1_26C5C(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_1BA10(obj);
        }
    }
    return obj;
}

M725_GOBJMAN *fn_1_24804(M725_GOBJMAN *man)
{
    u8 comp[6];
    lbl_1_bss_54 = man;
    fn_1_25FF8(&man->lists, &comp[4], &comp[5]);
    fn_1_265F8(&man->pre, &comp[2], &comp[3]);
    fn_1_265F8(&man->post, &comp[0], &comp[1]);
    return man;
}

M725_TREE *fn_1_24890(M725_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_26038(map, map->root);
        }
        if (del > 0) {
            fn_1_1BA10(map);
        }
    }
    return map;
}

/* Deletes every object still registered, then the lists and the hooks. */
M725_GOBJMAN *fn_1_24914(M725_GOBJMAN *man, s16 del)
{
    if (man) {
        M725_TREENODE *it = man->lists.leftmost;
        M725_TREENODE *end = M725_TREE_END(&man->lists);
        while (it != end) {
            M725_LINKNODE *head = it->value;
            M725_LINKNODE *head2;
            while (!(head->next == head && head->next == head->prev)) {
                M725_LISTENER *obj = (M725_LISTENER *)head->prev;
                if (obj) {
                    ((void *(*)(M725_LISTENER *, s16))obj->vtbl[2])(obj, 1);
                }
            }
            head2 = it->value;
            if (head2) {
                fn_1_26C5C(head2, 0);
                fn_1_1BA10(head2);
            }
            fn_1_20778(&it);
        }
        if (&man->post && &man->post && man->post.root) {
            fn_1_26038(&man->post, man->post.root);
        }
        if (&man->pre && &man->pre && man->pre.root) {
            fn_1_26038(&man->pre, man->pre.root);
        }
        if (man && man && man->lists.root) {
            fn_1_25A38(&man->lists, man->lists.root);
        }
        if (man) {
            lbl_1_bss_54 = NULL;
        }
        if (del > 0) {
            fn_1_1BA10(man);
        }
    }
    return man;
}

/* Adds obj to the list of its event id, making the list the first time. */
void fn_1_24B40(M725_GOBJMAN *man, M725_LISTENER *obj)
{
    M725_TREENODE *it;
    s32 id = obj->eventId;
    fn_1_255B4(&it, &man->lists, &id);
    if (it == M725_TREE_END(&man->lists)) {
        M725_LINKNODE *head = fn_1_1B910(sizeof(M725_LINKNODE));
        M725_TREEPAIR pair;
        M725_INSRESULT result;
        if (head) {
            fn_1_26C50(head);
        }
        pair.key = obj->eventId;
        pair.value = head;
        fn_1_25EA4(&result, &man->lists, &pair);
        it = result.node;
    }
    fn_1_26D14(&obj->node, it->value);
}

void fn_1_24C28(M725_LINKNODE *node)
{
    M725_LISTENER *obj = (M725_LISTENER *)node;
    ((void (*)(M725_LISTENER *))obj->vtbl[3])(obj);
}

/* Runs one event id: its pre hook, every object's update, its post hook. */
void fn_1_24C5C(M725_GOBJMAN *man, M725_TREEPAIR *pair)
{
    s32 id = pair->key;
    M725_TREENODE *it;
    if (fn_1_25214(id)) {
        fn_1_2592C(&it, &man->pre, &id);
        if (it != M725_TREE_END(&man->pre)) {
            ((void (*)(void))fn_1_256C0(&man->pre, &id)->value)();
        }
        fn_1_26AA0(pair->value, fn_1_24C28);
        fn_1_2592C(&it, &man->post, &id);
        if (it != M725_TREE_END(&man->post)) {
            ((void (*)(void))fn_1_256C0(&man->post, &id)->value)();
        }
    }
}

/* Runs every event id in order. */
void fn_1_24DC8(void)
{
    M725_GOBJMAN *man = lbl_1_bss_54;
    M725_TREENODE *it = man->lists.leftmost;
    M725_TREENODE *end = M725_TREE_END(&man->lists);
    while (it != end) {
        fn_1_24C5C(man, (M725_TREEPAIR *)&it->key);
        fn_1_20778(&it);
    }
}

static inline void M725_HookSet(M725_TREE *map, s32 id, void (*func)(void))
{
    if (func == NULL) {
        fn_1_257E8(map, &id);
    }
    else {
        M725_TREENODE *it;
        fn_1_2592C(&it, map, &id);
        if (it == M725_TREE_END(map)) {
            M725_TREEPAIR pair;
            M725_INSRESULT result;
            pair.key = id;
            pair.value = func;
            fn_1_264A4(&result, map, &pair);
        }
        else {
            fn_1_256C0(map, &id)->value = func;
        }
    }
}

void fn_1_24F78(s32 id, void (*func)(void))
{
    M725_HookSet(&lbl_1_bss_54->pre, id, func);
}

void fn_1_25080(s32 id, void (*func)(void))
{
    M725_HookSet(&lbl_1_bss_54->post, id, func);
}

static inline M725_LINKNODE *M725_ListGet(s32 id)
{
    M725_GOBJMAN *man = lbl_1_bss_54;
    M725_TREENODE *it;
    fn_1_255B4(&it, &man->lists, &id);
    if (it == M725_TREE_END(&man->lists)) {
        return NULL;
    }
    return it->value;
}

M725_LINKNODE *fn_1_25188(s32 id)
{
    return M725_ListGet(id);
}

/* Number of objects with the event id. */
s32 fn_1_25214(s32 id)
{
    M725_LINKNODE *head = M725_ListGet(id);
    M725_LINKNODE *node;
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
void fn_1_25308(s32 id, M725_VECTOR *out)
{
    M725_LINKNODE *head;
    M725_LINKNODE *node;
    out->size = 0;
    head = M725_ListGet(id);
    if (head) {
        for (node = head->next; node != head; node = node->next) {
            fn_1_353C(out, (u32 *)out->data + out->size, 1, (u32 *)&node);
        }
    }
}

M725_TREE *fn_1_25438(M725_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_26038(map, map->root);
        }
        if (del > 0) {
            fn_1_1BA10(map);
        }
    }
    return map;
}

M725_TREE *fn_1_254B4(M725_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_25A38(map, map->root);
        }
        if (del > 0) {
            fn_1_1BA10(map);
        }
    }
    return map;
}

M725_TREE *fn_1_25538(M725_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_25A38(map, map->root);
        }
        if (del > 0) {
            fn_1_1BA10(map);
        }
    }
    return map;
}

/* map<s32, ...>::find */
static inline void M725_MapFindS32(M725_TREENODE **result, M725_TREE *map, s32 *key)
{
    M725_TREENODE *node = map->root;
    M725_TREENODE *lower = M725_TREE_END(map);
    while (node) {
        if (!((s32)node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M725_TREE_END(map) || *key < (s32)lower->key) {
        *result = M725_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* map<s32, ...>::insert: the parent for a new key, or the node holding it. */
static inline M725_TREENODE *M725_MapInsertPosS32(M725_TREE *map, s32 key, M725_TREENODE **parentp, u8 *leftp, u8 *leftmostp)
{
    M725_TREENODE *found = NULL;
    M725_TREENODE *parent = M725_TREE_END(map);
    M725_TREENODE *node = map->root;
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

void fn_1_255B4(M725_TREENODE **result, M725_TREE *map, s32 *key)
{
    M725_MapFindS32(result, map, key);
}

/* operator[] */
M725_TREEPAIR *fn_1_256C0(M725_TREE *map, s32 *key)
{
    M725_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M725_TREENODE *found = M725_MapInsertPosS32(map, *key, &parent, &left, &leftmost);
    if (found == NULL) {
        M725_TREEPAIR pair;
        pair.key = *key;
        pair.value = NULL;
        return (M725_TREEPAIR *)&fn_1_267A0(map, parent, left, leftmost, &pair)->key;
    }
    return (M725_TREEPAIR *)&found->key;
}

/* erase(key) */
u8 fn_1_257E8(M725_TREE *map, s32 *key)
{
    M725_TREENODE *it;
    M725_MapFindS32(&it, map, key);
    if (it == M725_TREE_END(map)) {
        return 0;
    }
    fn_1_26908(map, &it);
    return 1;
}

void fn_1_2592C(M725_TREENODE **result, M725_TREE *map, s32 *key)
{
    M725_MapFindS32(result, map, key);
}


void fn_1_25A38(M725_TREE *map, M725_TREENODE *node)
{
    if (node->left) {
        fn_1_25A38(map, node->left);
    }
    if (node->right) {
        fn_1_25A38(map, node->right);
    }
    fn_1_1BA10(node);
}

void *fn_1_25E98(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_25EA0(void *tree)
{
    return tree;
}

void fn_1_25EA4(M725_INSRESULT *result, M725_TREE *map, M725_TREEPAIR *pair)
{
    M725_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M725_TREENODE *found = M725_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_26638(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_25FF8(M725_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M725_TREE_END(map);
}

void fn_1_26038(M725_TREE *map, M725_TREENODE *node)
{
    if (node->left) {
        fn_1_26038(map, node->left);
    }
    if (node->right) {
        fn_1_26038(map, node->right);
    }
    fn_1_1BA10(node);
}

void *fn_1_26498(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_264A0(void *tree)
{
    return tree;
}

void fn_1_264A4(M725_INSRESULT *result, M725_TREE *map, M725_TREEPAIR *pair)
{
    M725_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M725_TREENODE *found = M725_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_267A0(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_265F8(M725_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M725_TREE_END(map);
}

static inline M725_TREENODE *M725_MapNodeNew(M725_TREE *map, M725_TREENODE *parent, u8 left, u8 leftmost, M725_TREEPAIR *pair)
{
    M725_TREENODE *node;
    if (map->size > (u32)-2) {
        fprintf(M725_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1B910(sizeof(M725_TREENODE));
    if (node == NULL) {
        fprintf(M725_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M725_TreeLink(&map->size, &map->root, &map->leftmost, parent, left, leftmost, node);
    return node;
}

M725_TREENODE *fn_1_26638(M725_TREE *map, M725_TREENODE *parent, u8 left, u8 leftmost, M725_TREEPAIR *pair)
{
    return M725_MapNodeNew(map, parent, left, leftmost, pair);
}

M725_TREENODE *fn_1_267A0(M725_TREE *map, M725_TREENODE *parent, u8 left, u8 leftmost, M725_TREEPAIR *pair)
{
    return M725_MapNodeNew(map, parent, left, leftmost, pair);
}

/* erase(iterator) */
void fn_1_26908(M725_TREE *map, M725_TREENODE **it)
{
    M725_TREENODE *node = *it;
    if (*it == map->leftmost) {
        *it = M725_TreeNext(*it);
        map->leftmost = *it;
    }
    fn_1_224C0(node, map->root);
    fn_1_1BA10(node);
    map->size--;
}

void *fn_1_26A44(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_54 = NULL;
        if (del > 0) {
            fn_1_1BA10(obj);
        }
    }
    return obj;
}

/* Calls func on every node; each node is moved back to the list first, so func may unlink it. */
void fn_1_26AA0(M725_LINKNODE *list, void (*func)(M725_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M725_LINKNODE tmp;
        fn_1_26C50(&tmp);
        fn_1_26D44(list, &tmp);
        while (!(tmp.next == &tmp && tmp.next == tmp.prev)) {
            M725_LINKNODE *node = tmp.next;
            fn_1_26CC0(node);
            fn_1_26D14(node, list);
            func(node);
        }
        fn_1_26C5C(&tmp, 0);
    }
}

M725_LINKNODE *fn_1_26B90(M725_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_26C5C(node, 0);
        if (del > 0) {
            fn_1_1BA10(node);
        }
    }
    return node;
}

void fn_1_26BE8(void *alloc) { }
void fn_1_26BEC(void *alloc) { }
void fn_1_26BF0(void *alloc) { }
void fn_1_26BF4(void *alloc) { }

void fn_1_26BF8(void *alloc, void *ptr)
{
    fn_1_1BA10(ptr);
}

void fn_1_26C20(void *alloc) { }

void fn_1_26C24(void *alloc, void *ptr)
{
    fn_1_1BA10(ptr);
}





void fn_1_26C4C(void *alloc) { }

void fn_1_26C50(M725_LINKNODE *node)
{
    node->next = node;
    node->prev = node;
}


M725_LINKNODE *fn_1_26C5C(M725_LINKNODE *node, s16 del)
{
    if (node) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        if (del > 0) {
            fn_1_1BA10(node);
        }
    }
    return node;
}

void fn_1_26CC0(M725_LINKNODE *node)
{
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = node;
    node->prev = node;
}

/* Links node right after head. */
void fn_1_26CE4(M725_LINKNODE *node, M725_LINKNODE *head)
{
    node->prev = head;
    node->next = head->next;
    head->next->prev = node;
    head->next = node;
}

/* Links node right before head (the end of the list). */
void fn_1_26D14(M725_LINKNODE *node, M725_LINKNODE *head)
{
    node->next = head;
    node->prev = head->prev;
    head->prev->next = node;
    head->prev = node;
}

/* Moves every node of src to the end of dst. */
void fn_1_26D44(M725_LINKNODE *src, M725_LINKNODE *dst)
{
    if (!(src->next == src && src->next == src->prev)) {
        M725_LINKNODE *first = src->next;
        M725_LINKNODE *last = src->prev;
        src->next = src;
        src->prev = src;
        first->prev = dst->prev;
        last->next = dst;
        dst->prev->next = first;
        dst->prev = last;
    }
}


/* list::sort(comp) */
void fn_1_26DCC(M725_LINKNODE *list, u8 (*comp)(M725_LINKNODE *, M725_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M725_LINKNODE *node;
        M725_LINKNODE *prev;
        list->prev->next = NULL;
        node = fn_1_26E84(comp, list->next);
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
M725_LINKNODE *fn_1_26E84(u8 (*comp)(M725_LINKNODE *, M725_LINKNODE *), M725_LINKNODE *list)
{
    M725_LINKNODE *second;
    if (list == NULL) {
        return NULL;
    }
    if (list->next == NULL) {
        return list;
    }
    second = fn_1_2752C(&list);
    list = fn_1_26E84(comp, list);
    second = fn_1_26E84(comp, second);
    return fn_1_27580(comp, list, second);
}

/* Splits the chain in half and returns the second half. */
M725_LINKNODE *fn_1_2752C(M725_LINKNODE **list)
{
    M725_LINKNODE *fast = *list;
    M725_LINKNODE *second;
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

M725_LINKNODE *fn_1_27580(u8 (*comp)(M725_LINKNODE *, M725_LINKNODE *), M725_LINKNODE *a, M725_LINKNODE *b)
{
    M725_LINKNODE head;
    M725_LINKNODE *tail = &head;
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

extern M725_MGCORE *lbl_1_bss_58; /* game.c */
u8 lbl_1_bss_214;
u8 lbl_1_bss_215;
s32 lbl_1_bss_20C;

void *lbl_1_data_7B8[6] = { NULL, NULL, fn_1_279CC, NULL, fn_1_28480, NULL };


#define M725_GW_MGNO (*(u16 *)((u8 *)&GwSystem + 0x40))

/* event.cpp (from m741's library, itself from m727): the listener list. */
M725_DTORLINK lbl_1_bss_1F0;
M725_LINKNODE lbl_1_bss_1FC;
s32 lbl_1_bss_204;

static inline M725_LISTENER *M725_ListFirst(void)
{
    M725_LINKNODE *node = lbl_1_bss_1FC.prev;
    M725_LINKNODE *n = node;
    return (M725_LISTENER *)n;
}

void fn_1_2762C(s32 ch)
{
    M725_LISTENER *it = M725_ListFirst();
    M725_LINKNODE *end = &lbl_1_bss_1FC;

    lbl_1_bss_204 = ch;
    while ((M725_LINKNODE *)it != end) {
        it->eventId |= 1 << ch;
        ((void (*)(M725_LISTENER *, s32))it->vtbl[3])(it, ch);
        {
            M725_LINKNODE *next = it->node.prev;
            it = (M725_LISTENER *)next;
        }
    }
}

BOOL fn_1_276C4(void)
{
    M725_LISTENER *it = M725_ListFirst();
    M725_LINKNODE *end = &lbl_1_bss_1FC;

    while ((M725_LINKNODE *)it != end) {
        s32 ch = lbl_1_bss_204;
        if (it->eventId & (1 << ch)) {
            return FALSE;
        }
        {
            M725_LINKNODE *next = it->node.prev;
            it = (M725_LISTENER *)next;
        }
    }
    return TRUE;
}

void fn_1_27750(void)
{
    M725_LISTENER *it = M725_ListFirst();
    M725_LINKNODE *end = &lbl_1_bss_1FC;

    while ((M725_LINKNODE *)it != end) {
        ((void (*)(M725_LISTENER *))it->vtbl[4])(it);
        {
            M725_LINKNODE *next = it->node.prev;
            it = (M725_LISTENER *)next;
        }
    }
}

void fn_1_277C0(void)
{
    while (!(lbl_1_bss_1FC.prev == &lbl_1_bss_1FC && lbl_1_bss_1FC.prev == lbl_1_bss_1FC.next)) {
        M725_LINKNODE *node = lbl_1_bss_1FC.next;
        M725_LISTENER *last = (M725_LISTENER *)node;
        if (last) {
            last = ((M725_LISTENER * (*)(M725_LISTENER *, s16)) last->vtbl[2])(last, 1);
        }
    }
}

s32 fn_1_27888(void)
{
    return lbl_1_bss_204;
}

M725_LINKNODE *fn_1_278F0(M725_LINKNODE *vec, s16 del);

void fn_1_27898(void)
{
    M725_LINKNODE *head = &lbl_1_bss_1FC;
    fn_1_26C50(head);
    fn_1_1B740(head, (void (*)(void *, s32))fn_1_278F0, &lbl_1_bss_1F0);
}

M725_LINKNODE *fn_1_278F0(M725_LINKNODE *vec, s16 del)
{
    if (vec) {
        fn_1_26C5C(vec, 0);
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

M725_MGCORE *fn_1_27948(M725_MGCORE *core)
{
    s32 i;
    lbl_1_bss_58 = core;
    core->vtbl = lbl_1_data_7B8;
    core->timer = 0;
    core->retVal = 1;
    fn_1_2FFB4();
    for (i = 0; i < 8; i++) {
        core->players[i] = -1;
    }
    return core;
}

/* On a minigame that is not a 1-player one, the players listed as winners get unk32 = 10. */
M725_MGCORE *fn_1_279CC(M725_MGCORE *core, s16 del)
{
    if (core) {
        core->vtbl = lbl_1_data_7B8;
        if (MgDataTbl[M725_GW_MGNO].type != 3) {
            M725_MGCORE *cur = lbl_1_bss_58;
            s32 i;
            for (i = 0; i < 8; i++) {
                s32 player = cur->players[i];
                if (player >= 0 && !_CheckFlag(0x10010)) {
                    GwPlayer[player].unk32 = 10;
                }
            }
        }
        if (core) {
            lbl_1_bss_58 = NULL;
        }
        if (del > 0) {
            fn_1_1BA10(core);
        }
    }
    return core;
}

void fn_1_27AD4(M725_MGCORE *core, s32 objMax, s32 prio)
{
    OMOBJMAN *objman = omInitObjMan(objMax, prio);
    omGameSysInit(objman);
    ((void (*)(M725_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_27BD4);
}

void fn_1_27B58(M725_MGCORE *core)
{
    OMOBJMAN *objman = MgActorObjectSetup();
    ((void (*)(M725_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_27BD4);
}

/* Leave the music playing on exit. */
void fn_1_27BC0(void)
{
    lbl_1_bss_215 = 1;
}

void fn_1_27BD4(OMOBJ *obj)
{
    if (omSysExitReq && !WipeCheckEnd()) {
        fn_1_28290();
        if (!lbl_1_bss_215) {
            HuAudFadeOut(1000);
        }
        obj->objFunc = fn_1_27CE4;
    }
    else {
        fn_1_27C78(lbl_1_bss_58);
    }
}

static inline u8 M725_CoreUpdate(M725_MGCORE *core)
{
    u8 done;
    ((void (*)(M725_MGCORE *))core->vtbl[4])(core);
    done = FALSE;
    if (core->timer > 0 && --core->timer == 0) {
        done = TRUE;
    }
    return done;
}

u8 fn_1_27C78(M725_MGCORE *core)
{
    return M725_CoreUpdate(core);
}

void fn_1_27CE4(OMOBJ *obj)
{
    M725_MGCORE *core = lbl_1_bss_58;
    if (WipeCheckEnd()) {
        M725_CoreUpdate(core);
    }
    else {
        s32 ret;
        ((void (*)(M725_MGCORE *))core->vtbl[5])(core);
        if (core) {
            ((void *(*)(M725_MGCORE *, s16))core->vtbl[2])(core, 1);
        }
        CharModelKill(-1);
        if (!lbl_1_bss_214) {
            ret = 1;
        }
        else {
            ret = core->retVal;
        }
        omOvlReturnEx(ret, 1);
    }
}

/* Adds a winner. */
void fn_1_27DE0(s32 player)
{
    s32 *players = lbl_1_bss_58->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (players[i] < 0) {
            players[i] = player;
            break;
        }
    }
}

BOOL fn_1_27E54(s32 player)
{
    s32 *players = lbl_1_bss_58->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (player == players[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_27EC8(void)
{
    M725_MGCORE *core = lbl_1_bss_58;
    core->gmesId = GMesCreate(2, 0);
}

void fn_1_27F28(void)
{
    M725_MGCORE *core = lbl_1_bss_58;
    core->gmesId = GMesCreate(2, 1);
}

u8 fn_1_27F88(void)
{
    M725_MGCORE *core = lbl_1_bss_58;
    BOOL done = FALSE;
    if (!GMesStatGet(-1) && core->timer == 0) {
        done = TRUE;
    }
    return done;
}

/* Shows the winners, sorted by team then by player. */
void fn_1_28004(void)
{
    M725_MGCORE *core = lbl_1_bss_58;
    s32 *players;
    s32 num;
    s32 i;
    s32 j;
    s32 charNo[8];
    core->timer = lbl_1_bss_20C;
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

void fn_1_281E4(s32 mes)
{
    if (!_CheckFlag(0x10010)) {
        M725_MGCORE *core = lbl_1_bss_58;
        core->gmesId = GMesCreate(14, mes);
        HuAudJinglePlay(0x67);
    }
}

void fn_1_28264(void)
{
    WipeCreate(1, 5, 60);
}

void fn_1_28290(void)
{
    WipeCreate(2, 0, 60);
}

void fn_1_282BC(void)
{
    lbl_1_bss_214 = 1;
    omSysExitReq = 1;
}

void fn_1_282E0(void) { }

/* Fades out to black and waits on the thread. */
void fn_1_282E4(M725_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0, 60);
    while (WipeCheckEnd()) {
        fn_1_30188(thread, 0);
    }
}

void fn_1_28344(M725_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(1, 5, 60);
    while (WipeCheckEnd()) {
        fn_1_30188(thread, 0);
    }
}

void *fn_1_283A4(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_58 = NULL;
        if (del > 0) {
            fn_1_1BA10(obj);
        }
    }
    return obj;
}


s32 lbl_1_bss_208;
s32 lbl_1_bss_210;

void fn_1_28400(void)
{
    lbl_1_bss_208 = fn_1_23F8(2);
    lbl_1_bss_20C = fn_1_247C(3.5);
    lbl_1_bss_210 = fn_1_247C(3.5);
}

void fn_1_28480(M725_MGCORE *core) { }

/* ---- textures built from an ANIMDATA's bitmaps (one bitmap per mip level) ---- */
/* Empty iterator-tag objects of the byte vector's range insert. */

u8 lbl_1_bss_218;
u8 lbl_1_bss_219;

/* Applies the global model attributes (no shadow, no fog) to a new model. */
static inline void M725_ModelAttrInit(M725_MODEL *model)
{
    if (lbl_1_bss_218) {
        fn_1_28A48(model, 0x4000);
    }
    if (lbl_1_bss_219) {
        fn_1_28A48(model, 0x40000040);
        fn_1_28A48(model, 0x40000001);
    }
}

void fn_1_28484(M725_MODEL *model)
{
    M725_ModelAttrInit(model);
}

M725_MODEL *fn_1_28500(M725_MODEL *model, void *data)
{
    model->id = Hu3DModelCreate(data);
    M725_ModelAttrInit(model);
    return model;
}


M725_MODEL *fn_1_2859C(M725_MODEL *model, u32 dataNum)
{
    model->id = -1;
    fn_1_285E0(model, dataNum);
    return model;
}

void fn_1_285E0(M725_MODEL *model, u32 dataNum)
{
    fn_1_28A00(model, Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, 2)));
    M725_ModelAttrInit(model);
}

M725_MODEL *fn_1_28680(M725_MODEL *model, HU3D_MODEL_HOOK func)
{
    model->id = Hu3DHookFuncCreate(func);
    M725_ModelAttrInit(model);
    return model;
}

/* Character model flag by model type. */
s32 fn_1_2871C(s32 type)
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

M725_MODEL *fn_1_28788(M725_MODEL *model, s32 charNo, s32 type)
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
    M725_ModelAttrInit(model);
    return model;
}

M725_MODEL *fn_1_2889C(M725_MODEL *model, M725_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M725_ModelAttrInit(model);
    return model;
}

M725_MODEL *fn_1_2894C(M725_MODEL *model, M725_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M725_ModelAttrInit(model);
    return model;
}

void fn_1_28A00(M725_MODEL *model, s16 id)
{
    if (model->id >= 0) {
        Hu3DModelKill(model->id);
    }
    model->id = id;
}

void fn_1_28A48(M725_MODEL *model, u32 attr)
{
    Hu3DModelAttrSet(model->id, attr);
}

void fn_1_28A80(M725_MODEL *model, u32 attr)
{
    Hu3DModelAttrReset(model->id, attr);
}

u32 fn_1_28AB8(M725_MODEL *model)
{
    return Hu3DModelAttrGet(model->id);
}

void fn_1_28AEC(M725_MODEL *model, M725_XFORMOBJ *obj)
{
    s16 id = model->id;
    Hu3DModelPosSet(id, obj->pos.x, obj->pos.y, obj->pos.z);
    Hu3DModelRotSet(id, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(id, obj->scale.x, obj->scale.y, obj->scale.z);
}

void fn_1_28B68(M725_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosSet(model->id, pos->x, pos->y, pos->z);
}

void fn_1_28BB0(M725_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosGet(model->id, pos);
}

void fn_1_28BF8(M725_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotSet(model->id, rot->x, rot->y, rot->z);
}

void fn_1_28C40(M725_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotGet(model->id, rot);
}

void fn_1_28C88(M725_MODEL *model, float rotY)
{
    Hu3DModelRotSet(model->id, 0.0f, rotY, 0.0f);
}

float fn_1_28CD8(M725_MODEL *model)
{
    HuVecF rot;
    Hu3DModelRotGet(model->id, &rot);
    return rot.y;
}

void fn_1_28D14(M725_MODEL *model, HuVecF *scale)
{
    Hu3DModelScaleSet(model->id, scale->x, scale->y, scale->z);
}

void fn_1_28D5C(M725_MODEL *model, float scale)
{
    Hu3DModelScaleSet(model->id, scale, scale, scale);
}

void fn_1_28DA4(M725_MODEL *model, float tpLvl)
{
    Hu3DModelTPLvlSet(model->id, tpLvl);
}

void fn_1_28DDC(M725_MODEL *model, s16 layer)
{
    Hu3DModelLayerSet(model->id, layer);
}

void fn_1_28E14(M725_MODEL *model, u16 camBit)
{
    Hu3DModelCameraSet(model->id, camBit);
}

u8 fn_1_28E4C(M725_MODEL *model, u16 camBit)
{
    return Hu3DModelCameraInfoSet(model->id, camBit) != 0;
}

s16 fn_1_28E98(M725_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color)
{
    s16 lightId = Hu3DModelLightIdGet(model->id, objName);
    return Hu3DGLightParamGet(lightId, pos, dir, color);
}

/* Returns the number of lights the model has. */
s32 fn_1_28F00(M725_MODEL *model, u8 dynamic)
{
    return Hu3DModelLightInfoSet(model->id, !dynamic);
}

void fn_1_28F44(M725_MODEL *model, HuVecF *amb)
{
    HU3D_MODEL *data = &Hu3DData[model->id];
    data->ambR = amb->x;
    data->ambG = amb->y;
    data->ambB = amb->z;
}

void fn_1_28F88(M725_MODEL *model, void *hookData)
{
    Hu3DData[model->id].hookData = hookData;
}

MtxPtr fn_1_28FA8(M725_MODEL *model)
{
    return Hu3DData[model->id].mtx;
}

void fn_1_28FC8(M725_MODEL *model, Mtx mtx)
{
    MtxPtr src = Hu3DData[model->id].mtx;
    PSMTXCopy(mtx, src);
}

void fn_1_29030(M725_MODEL *model, char *objName, Mtx mtx)
{
    Hu3DModelObjMtxGet(model->id, objName, mtx);
}

HSF_OBJECT *fn_1_29074(M725_MODEL *model, char *objName)
{
    return Hu3DModelObjPtrGet(model->id, objName);
}

static inline void M725_ModelObjNames(M725_MODEL *model, M725_VECTOR *out)
{
    out->size = 0;
    if (model->id >= 0) {
        HSF_DATA *hsf = Hu3DData[model->id].hsf;
        HSF_OBJECT *obj = hsf->object;
        s32 i;
        for (i = 0; i < hsf->objectNum; i++, obj++) {
            fn_1_353C(out, (u32 *)out->data + out->size, 1, (u32 *)obj);
        }
    }
}

/* Lists the names of the model's objects. */
void fn_1_290C0(M725_MODEL *model, M725_VECTOR *out)
{
    M725_ModelObjNames(model, out);
}


/* Lists the names of the model's objects but one. */
void fn_1_2916C(M725_MODEL *model, M725_VECTOR *out, char *exclude)
{
    M725_VECTOR names;
    names.cap = 0;
    names.size = 0;
    names.data = NULL;
    fn_1_1D7B4(&names, 1, &exclude);
    fn_1_29324(model, out, &names);
    if (names.data) {
        fn_1_1BA10(names.data);
    }
}

M725_VECTOR *fn_1_29204(M725_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1BA10(vec->data);
        }
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

M725_VECTOR *fn_1_29298(M725_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1BA10(vec->data);
        }
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}


/* Lists the names of the model's objects that are not in exclude. */
void fn_1_29324(M725_MODEL *model, M725_VECTOR *out, M725_VECTOR *exclude)
{
    u32 i;
    M725_ModelObjNames(model, out);
    if (out->size && exclude->size) {
        for (i = 0; i < exclude->size; i++) {
            char **it;
            for (it = out->data; it != (char **)out->data + out->size; it++) {
                if (strcmp(((char **)exclude->data)[i], *it) == 0) {
                    it = fn_1_2A0AC(out, it) - 1;
                }
            }
        }
    }
}

void fn_1_294A0(M725_MODEL *model)
{
    Hu3DModelShadowSet(model->id);
}

#define M725_OBJ_SCALE(obj) ((HuVecF *)((u8 *)(obj) + 0x34))

void fn_1_294D0(M725_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData |= 0x400;
}

void fn_1_29534(M725_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x400;
}

void fn_1_29598(M725_MODEL *model)
{
    Hu3DModelShadowReset(model->id);
}


void fn_1_295C8(M725_MODEL *model)
{
    Hu3DModelShadowMapSet(model->id);
}

void fn_1_295F8(M725_MODEL *model, char *objName)
{
    Hu3DModelShadowMapObjSet(model->id, objName);
}

void fn_1_29630(M725_MODEL *model)
{
    Hu3DModelShadowMapReset(model->id);
}

void fn_1_29660(M725_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x8;
}

void fn_1_296C4(M725_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags |= 0x400;
}

void fn_1_29724(M725_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags &= ~0x400;
}

/* Hides an object (flag 0x400 and scale 0). */
void fn_1_29784(M725_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags |= 0x400;
    scale = M725_OBJ_SCALE(obj);
    scale->x = 0.0f;
    scale->y = 0.0f;
    scale->z = 0.0f;
}

void fn_1_29818(M725_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags &= ~0x400;
    scale = M725_OBJ_SCALE(obj);
    scale->x = 1.0f;
    scale->y = 1.0f;
    scale->z = 1.0f;
}

HuVecF *fn_1_298AC(M725_MODEL *model, char *objName, HuVecF *pos)
{
    Hu3DModelObjPosGet(model->id, objName, pos);
    return pos;
}

void fn_1_298FC(M725_MODEL *model, float time)
{
    Hu3DMotionTimeSet(model->id, time);
}

void fn_1_29934(M725_MODEL *model, float time)
{
    Hu3DMotionOverlayTimeSet(model->id, time);
}

void fn_1_2996C(M725_MODEL *model, float time)
{
    Hu3DMotionShapeTimeSet(model->id, time);
}

void fn_1_299A4(M725_MODEL *model, float start, float end)
{
    if (Hu3DMotionShiftIDGet(model->id) < 0) {
        Hu3DMotionStartEndSet(model->id, start, end);
    }
    else {
        Hu3DMotionShiftStartEndSet(model->id, start, end);
    }
}

float fn_1_29A1C(M725_MODEL *model)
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

float fn_1_29AA0(M725_MODEL *model)
{
    return Hu3DMotionOverlayTimeGet(model->id);
}

float fn_1_29AD4(M725_MODEL *model)
{
    return Hu3DMotionShapeTimeGet(model->id);
}

float fn_1_29B08(M725_MODEL *model)
{
    return Hu3DMotionMaxTimeGet(model->id);
}

float fn_1_29B3C(M725_MODEL *model)
{
    return Hu3DMotionOverlayMaxTimeGet(model->id);
}

float fn_1_29B70(M725_MODEL *model)
{
    return Hu3DMotionShapeMaxTimeGet(model->id);
}

/* Motion speed, in frames per frame or (perSecond) frames per second. */
void fn_1_29BA4(M725_MODEL *model, float speed, u8 perSecond)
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

void fn_1_29CAC(M725_MODEL *model, float speed, u8 perSecond)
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

BOOL fn_1_29D4C(M725_MODEL *model)
{
    BOOL end = FALSE;
    if (Hu3DMotionShiftIDGet(model->id) < 0 && Hu3DMotionEndCheck(model->id)) {
        end = TRUE;
    }
    return end;
}

/* Shape motion end check (a looping shape motion never ends). */
u8 fn_1_29DB4(M725_MODEL *model)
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

u8 fn_1_29EDC(M725_MODEL *model)
{
    return Hu3DMotionOverlayEndCheck(model->id) != 0;
}

void fn_1_29F20(M725_MODEL *model)
{
    Hu3DMotionCalc(model->id);
}

void fn_1_29F50(M725_MODEL *model)
{
    Hu3DMotionOverlayReset(model->id);
}

void fn_1_29F80(M725_MODEL *model, char *objName, u32 attr)
{
    Hu3DMotionNoMotSet(model->id, objName, attr);
}

void fn_1_29FC0(M725_MODEL *model, char *objName, s16 hookId)
{
    Hu3DModelHookSet(model->id, objName, hookId);
}

void fn_1_2A000(M725_MODEL *model)
{
    Hu3DModelHookReset(model->id);
}

/* Moves model id to an object's position on this model. */
void fn_1_2A030(M725_MODEL *model, char *objName, s16 id)
{
    HuVecF pos;
    Hu3DModelObjPosGet(model->id, objName, &pos);
    Hu3DModelPosSet(id, pos.x, pos.y, pos.z);
}

void fn_1_2A084(void)
{
    lbl_1_bss_218 = 1;
}

void fn_1_2A098(void)
{
    lbl_1_bss_219 = 1;
}




















/* vector<char *>::erase */

/* ---- mt19937.cpp ---- */

static const u32 lbl_1_rodata_C88[2] = { 0, 0x9908B0DF };

/* vector<char *>::erase: from m708's game (fn_1_4BCC) */
char **fn_1_2A0AC(M725_VECTOR *vec, char **pos)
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

void fn_1_2A13C(M725_MT *mt, u32 seed)
{
    mt->mt[0] = seed;
    for (mt->index = 1; mt->index < 624; mt->index++) {
        mt->mt[mt->index] = 1812433253 * (mt->mt[mt->index - 1] ^ (mt->mt[mt->index - 1] >> 30)) + mt->index;
    }
}

void fn_1_2A1B0(M725_MT *mt, u32 *key, u32 keyLen)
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

static inline u32 M725_MTNext(M725_MT *mt)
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

u32 fn_1_2A374(M725_MT *mt)
{
    return M725_MTNext(mt);
}

s32 fn_1_2A500(M725_MT *mt)
{
    return M725_MTNext(mt) >> 1;
}

/* [0, 1] */
float fn_1_2A698(M725_MT *mt)
{
    return 2.3283064e-10f * (float)M725_MTNext(mt);
}

/* [0, 1) */
float fn_1_2A85C(M725_MT *mt)
{
    return 2.3283064e-10f * (float)M725_MTNext(mt);
}

/* (0, 1) */
float fn_1_2AA20(M725_MT *mt)
{
    return 2.3283064e-10f * (0.5f + (float)M725_MTNext(mt));
}

/* [0, 1) with 53-bit resolution */
double fn_1_2ABF4(M725_MT *mt)
{
    u32 a = M725_MTNext(mt) >> 5;
    u32 b = M725_MTNext(mt) >> 6;
    return 1.1102230246251565e-16 * (67108864.0 * a + b);
}

/* [0, 1) with 23-bit resolution */
float fn_1_2AF6C(M725_MT *mt)
{
    return 1.1920929e-07f * (float)(M725_MTNext(mt) >> 9);
}


/* Pad number, or -1 for a computer player. */
static inline s32 M725_PlayerPad(M725_PLAYER *player)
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










static const u32 lbl_1_rodata_790[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };






















/* ---- the player object (random.cpp holds the rest) ---- */


/* Pad number, or -1 for a computer player. */


static const u32 lbl_1_rodata_CC0[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };

/* TRUE when every human player's pad is unplugged or has rumble on. */


/* vector<u16>(num, value) */


/* ---- random.cpp ---- */

M725_MT lbl_1_bss_220;




void fn_1_2B13C(u32 seed)
{
    fn_1_2A13C(&lbl_1_bss_220, seed);
}

s32 fn_1_2B16C(void)
{
    return fn_1_2A500(&lbl_1_bss_220);
}

/* [0, max) */
s32 fn_1_2B194(s32 max)
{
    s32 value;
    if (max == 0) {
        value = 0;
    }
    else {
        value = fn_1_2A500(&lbl_1_bss_220) % max;
    }
    return value;
}

float fn_1_2B1F0(void)
{
    return fn_1_2AF6C(&lbl_1_bss_220);
}

float fn_1_2B218(float max)
{
    return max * fn_1_2ABF4(&lbl_1_bss_220);
}

float fn_1_2B250(float min, float max)
{
    return min + (max - min) * fn_1_2A698(&lbl_1_bss_220);
}

void fn_1_2B2A0(void)
{
    fn_1_2A13C(&lbl_1_bss_220, 5489);
}

/* The library's static initialisers and its one finaliser, in target order. */
__declspec(section ".ctors") static void (*const lbl_1_lib_ctors[])(void) = {
    fn_1_28400, fn_1_2B2A0,
};
__declspec(section ".dtors") static void (*const lbl_1_lib_dtors[])(void) = {
    fn_1_1B768,
};

