#include "REL/m722DLL.h"
#include "REL/m722DLL_vec.h"


static inline s16 M722_CharMotAdd(M722_CHARMODEL *chr, u32 dataNum)
{
    s16 motId = CharMotionCreate(chr->charNo, dataNum);
    M722_CHARMOT entry;
    entry.dataNum = dataNum;
    entry.motId = motId;
    fn_1_174E0(&chr->motions, (M722_CHARMOT *)chr->motions.data + chr->motions.size, 1, &entry);
    CharMotionDataClose(chr->charNo);
    return motId;
}

/* ---- 3D sound (no RCS Id: the end of the game's own files) ---- */

M722_PANINFO lbl_1_data_378[16] = { { 48, 80, 1.2f } };
M722_VOLINFO lbl_1_data_438 = { 32, 110, 20000.0f, 100.0f };

static inline HU3D_CAMERA *M722_CameraGet(u16 mask)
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

static inline M722_PANINFO *M722_PanInfoGet(u16 mask)
{
    s32 i;
    M722_PANINFO *info = lbl_1_data_378;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            return info;
        }
    }
    return lbl_1_data_378;
}

static inline s32 M722_VolumeCalc(float dist)
{
    M722_VOLINFO *vol = &lbl_1_data_438;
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

static inline void M722_PanSet(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    s32 i;
    M722_PANINFO *info = lbl_1_data_378;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            info->panMin = panMin;
            info->panMax = panMax;
            info->aspect = aspect;
        }
    }
}

static inline float M722_Project(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M722_PANINFO *info)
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

static inline s16 M722_PanCalc(HuVecF *screen, M722_PANINFO *info)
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

static inline float M722_CameraDist(u16 mask, HuVecF *pos)
{
    HU3D_CAMERA *cam = M722_CameraGet(mask);
    HuVecF dir;
    PSVECSubtract(&cam->pos, pos, &dir);
    return PSVECMag(&dir);
}

/* Pan of a 3D position as seen from the first camera in mask. */
static inline s16 M722_PanGet(u16 mask, HuVecF *pos)
{
    M722_PANINFO *info = M722_PanInfoGet(mask);
    HU3D_CAMERA *cam = M722_CameraGet(mask);
    HuVecF screen;
    M722_Project(pos, &screen, cam, info);
    return M722_PanCalc(&screen, info);
}

HU3D_CAMERA *fn_1_F850(u16 mask)
{
    return M722_CameraGet(mask);
}

M722_PANINFO *fn_1_F8B4(u16 mask)
{
    return M722_PanInfoGet(mask);
}

float fn_1_F918(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M722_PANINFO *info)
{
    return M722_Project(pos, out, cam, info);
}

s32 fn_1_FA6C(float dist)
{
    return M722_VolumeCalc(dist);
}

s16 fn_1_FB60(HuVecF *screen, M722_PANINFO *info)
{
    return M722_PanCalc(screen, info);
}

s32 fn_1_FC50(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_FC78(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_FCA0(s32 volMin, s32 volMax, float distNear, float distFar)
{
    M722_VOLINFO *vol = &lbl_1_data_438;
    vol->volMin = volMin;
    vol->volMax = volMax;
    vol->distNear = distNear;
    vol->distFar = distFar;
}

void fn_1_FCCC(void) { }

void fn_1_FCD0(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    M722_PanSet(mask, panMin, panMax, aspect);
}

void fn_1_FD30(s32 layout)
{
    switch (layout) {
        case 0:
            M722_PanSet(1, 48, 80, 1.2f);
            break;
        case 1:
            M722_PanSet(3, 48, 80, 2.4f);
            break;
        case 2:
            M722_PanSet(1, 48, 64, 0.6f);
            M722_PanSet(2, 64, 80, 0.6f);
            break;
        case 3:
            M722_PanSet(5, 48, 64, 1.2f);
            M722_PanSet(10, 64, 80, 1.2f);
            break;
        case 4:
            M722_PanSet(1, 48, 56, 0.3f);
            M722_PanSet(2, 56, 64, 0.3f);
            M722_PanSet(4, 64, 72, 0.3f);
            M722_PanSet(8, 72, 80, 0.3f);
            break;
    }
}

s32 fn_1_10158(u16 camMask, HuVecF *pos)
{
    return M722_VolumeCalc(M722_CameraDist(camMask, pos));
}

s16 fn_1_102DC(u16 mask, HuVecF *pos)
{
    return M722_PanGet(mask, pos);
}

void fn_1_10574(u16 mask, HuVecF *pos, s32 *vol, s32 *pan)
{
    M722_PANINFO *info = M722_PanInfoGet(mask);
    HU3D_CAMERA *cam = M722_CameraGet(mask);
    HuVecF screen;
    float dist = M722_Project(pos, &screen, cam, info);
    *vol = (s16)M722_VolumeCalc(dist);
    *pan = M722_PanCalc(&screen, info);
}

s32 fn_1_10954(u16 mask, s32 seId, HuVecF *pos)
{
    return HuAudFXPlayPan(seId, M722_PanGet(mask, pos));
}

void fn_1_10C14(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    HuAudFXPlayDelayPan(seId, M722_PanGet(mask, pos), delay);
}

s32 fn_1_10EDC(u16 mask, s32 seId, HuVecF *pos)
{
    M722_PANINFO *info = M722_PanInfoGet(mask);
    HU3D_CAMERA *cam = M722_CameraGet(mask);
    HuVecF screen;
    float dist = M722_Project(pos, &screen, cam, info);
    s32 vol = M722_VolumeCalc(dist);
    return HuAudFXPlayVolPan(seId, vol, M722_PanCalc(&screen, info));
}

void fn_1_112D4(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    M722_PANINFO *info = M722_PanInfoGet(mask);
    HU3D_CAMERA *cam = M722_CameraGet(mask);
    HuVecF screen;
    float dist = M722_Project(pos, &screen, cam, info);
    s32 vol = M722_VolumeCalc(dist);
    HuAudFXPlayDelayVolPan(seId, vol, M722_PanCalc(&screen, info), delay);
}

s16 fn_1_116D4(u16 mask, s32 seNo, HuVecF *pos)
{
    s16 pan = M722_PanGet(mask, pos);
    HuAudFXPanning(seNo, pan);
    return pan;
}

void fn_1_119A4(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M722_PanGet(mask, pos));
}

BOOL fn_1_11C64(u16 mask, s32 seNo, HuVecF *pos)
{
    return HuAudFXVolSet(seNo, M722_VolumeCalc(M722_CameraDist(mask, pos))) == 0;
}

void fn_1_11E04(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoiceVolSet(charNo, M722_VolumeCalc(M722_CameraDist(mask, pos)));
}

void fn_1_11F9C(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M722_PanGet(mask, pos));
    CharModelVoiceVolSet(charNo, M722_VolumeCalc(M722_CameraDist(mask, pos)));
}

BOOL fn_1_123E8(s32 seNo, s16 pitch)
{
    return HuAudFXPitchSet(seNo, pitch) == 0;
}

/* ---- Sprite animation cache: std::map<u32 dataNum, ANIMDATA *> ---- */

M722_TREE *lbl_1_bss_120;


#define M722_TREE_PARENT(node) ((M722_TREENODE *)((node)->parentColor & ~1))
#define M722_TREE_RED(node) ((node)->parentColor & 1)
#define M722_TREE_END(tree) ((M722_TREENODE *)&(tree)->root)

static inline M722_TREE *M722_AnimCacheCreate(void)
{
    M722_TREE *tree = lbl_1_bss_120;
    if (tree == NULL) {
        tree = fn_1_1369C(sizeof(M722_TREE));
        if (tree) {
            u8 comp;
            u8 alloc;
            lbl_1_bss_120 = tree;
            fn_1_131CC(tree, &comp, &alloc);
        }
    }
    return tree;
}

static inline void M722_TreeClear(M722_TREE *tree)
{
    if (tree && tree->root) {
        fn_1_12D60(tree, tree->root);
    }
}

static inline ANIMDATA *M722_AnimCacheGet(u32 dataNum)
{
    M722_TREE *tree = lbl_1_bss_120;
    M722_TREENODE *it;
    ANIMDATA *anim;
    fn_1_12C54(&it, tree, &dataNum);
    if (it != M722_TREE_END(tree)) {
        return it->value;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_12B2C(tree, &dataNum)->value = anim;
    HuSprAnimLock(anim);
    return anim;
}

static const s32 lbl_1_rodata_38C = 0;

static const s32 lbl_1_rodata_388 = 0;

static const s32 lbl_1_rodata_384 = 0;

static const s32 lbl_1_rodata_380 = 0;























M722_TREE *fn_1_12420(void)
{
    return M722_AnimCacheCreate();
}

M722_TREE *fn_1_124A0(M722_TREE *tree, s16 del)
{
    if (tree) {
        M722_TreeClear(tree);
        if (del > 0) {
            fn_1_1379C(tree);
        }
    }
    return tree;
}

void fn_1_12524(void)
{
    M722_TREE *tree = lbl_1_bss_120;
    if (tree) {
        M722_TreeClear(tree);
        if (tree) {
            lbl_1_bss_120 = NULL;
        }
        fn_1_1379C(tree);
    }
}

ANIMDATA *fn_1_125C0(u32 dataNum)
{
    return M722_AnimCacheGet(dataNum);
}

M722_TREE *fn_1_12680(void)
{
    return M722_AnimCacheCreate();
}

void fn_1_12700(void)
{
    M722_TREE *tree = lbl_1_bss_120;
    if (tree) {
        M722_TreeClear(tree);
        if (tree) {
            lbl_1_bss_120 = NULL;
        }
        fn_1_1379C(tree);
    }
}

void fn_1_1279C(u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    while (dataNum != end) {
        M722_AnimCacheGet(*dataNum++);
    }
}

ANIMDATA *fn_1_1288C(u32 dataNum)
{
    return M722_AnimCacheGet(dataNum);
}

void fn_1_12968(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT)
{
    ANIMDATA *anim = M722_AnimCacheGet(dataNum);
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

M722_TREE *fn_1_12AB0(M722_TREE *tree, s16 del)
{
    if (tree) {
        M722_TreeClear(tree);
        if (del > 0) {
            fn_1_1379C(tree);
        }
    }
    return tree;
}

/* operator[]: find the key or insert it with a NULL value. */
M722_TREEPAIR *fn_1_12B2C(M722_TREE *tree, u32 *key)
{
    M722_TREENODE *found = NULL;
    M722_TREENODE *parent = M722_TREE_END(tree);
    M722_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M722_TREEPAIR pair;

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
        return (M722_TREEPAIR *)&fn_1_1320C(tree, parent, left, leftmost, &pair)->key;
    }
    return (M722_TREEPAIR *)&found->key;
}

/* find(): lower bound, then end() unless the keys are equal. */
void fn_1_12C54(M722_TREENODE **result, M722_TREE *tree, u32 *key)
{
    M722_TREENODE *node = tree->root;
    M722_TREENODE *lower = M722_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M722_TREE_END(tree) || *key < lower->key) {
        *result = M722_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

void fn_1_133D4(M722_TREE *tree);

/* Destroys a subtree (the target inlines two levels of the recursion). */
void fn_1_12D60(M722_TREE *tree, M722_TREENODE *node)
{
    if (node->left) {
        fn_1_12D60(tree, node->left);
    }
    if (node->right) {
        fn_1_12D60(tree, node->right);
    }
    fn_1_13400(fn_1_131C8(tree), &node->key);
    fn_1_133D8(fn_1_131C0(tree), node, 1);
}

void *fn_1_131C0(M722_TREE *tree)
{
    return &tree->root;
}

void *fn_1_131C8(M722_TREE *tree)
{
    return tree;
}

M722_TREE *fn_1_131CC(M722_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M722_TREE_END(tree);
    return tree;
}

M722_TREENODE *fn_1_1320C(M722_TREE *tree, M722_TREENODE *parent, u8 left, u8 leftmost, M722_TREEPAIR *pair)
{
    M722_TREENODE *node;
    if (tree->size > (u32)-2) {
        fprintf(M722_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1369C(sizeof(M722_TREENODE));
    if (node == NULL) {
        fprintf(M722_STDERR, "Memory allocation failure");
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
    fn_1_4AD4(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* Red-black rebalance after an insert. */

/* Rotate right. */

/* Rotate left. */

M722_TREE *fn_1_13374(M722_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_120 = NULL;
        if (del > 0) {
            fn_1_1379C(tree);
        }
    }
    return tree;
}

void fn_1_133D0(void *alloc) { }

void fn_1_133D4(M722_TREE *tree) { }

void fn_1_133D8(void *alloc, M722_TREENODE *node, s32 num)
{
    fn_1_1379C(node);
}

void fn_1_13400(void *alloc, void *pair) { }

/* ---- heap.cpp ---- */

extern const s32 lbl_1_rodata_290; /* heap size (game.c) */
const s32 lbl_1_rodata_7D0 = 1; /* heap kind */

M722_MEMMAN *lbl_1_bss_128;


static inline void *M722_HeapAlloc(s32 size)
{
    void *ptr;
    switch (lbl_1_rodata_7D0) {
        case 0:
            ptr = HuMemDirectMallocNum(HEAP_HEAP, size, 0x10000000);
            break;
        default:
            ptr = HuMemDirectMallocNum(HEAP_MODEL, size, 0x10000000);
            break;
    }
    return ptr;
}

void *fn_1_13404(s32 size)
{
    return M722_HeapAlloc(size);
}

void fn_1_13488(void)
{
    if (lbl_1_bss_128 == NULL) {
        s32 size = lbl_1_rodata_290;
        lbl_1_bss_128 = fn_1_138F8(M722_HeapAlloc(size), size);
    }
}

/* __register_global_object */
M722_DTORLINK *lbl_1_bss_170;


/* __destroy_global_chain */

/* ---- MSL pointer-to-member runtime (ptmf), as in m717 sub6 ---- */
#ifdef __MWERKS__
/* __ptmf_test: nonzero if the member pointer is set. */
asm s32 fn_1_13554(register void *ptmf)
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
asm s32 fn_1_13584(register void *a, register void *b)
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
asm void fn_1_135C0(void)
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
asm void fn_1_135F4(void)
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
asm void fn_1_13628(void)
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
asm void fn_1_13650(void)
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
asm void *fn_1_13678(register s32 offset, register void *src, register void *dst)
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

void *fn_1_1369C(u32 size)
{
    void *ptr;
    if (lbl_1_bss_128 == NULL) {
        fn_1_13488();
    }
    ptr = fn_1_13AE8(lbl_1_bss_128, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void *fn_1_1371C(u32 size)
{
    void *ptr;
    if (lbl_1_bss_128 == NULL) {
        fn_1_13488();
    }
    ptr = fn_1_13AE8(lbl_1_bss_128, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void fn_1_1379C(void *ptr)
{
    if (!lbl_1_bss_128) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_13948(lbl_1_bss_128, ptr);
}

void fn_1_13800(void *ptr)
{
    if (!lbl_1_bss_128) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_13948(lbl_1_bss_128, ptr);
}

/* ---- heap.cpp: the block allocator ---- */

/* Takes size bytes from a free block, splitting it when 32 bytes or more are left. */
void *fn_1_13864(M722_MEMMAN *man, M722_MEMBLOCK *block, s32 size)
{
    M722_MEMBLOCK *rest;
    s32 restSize;
    if (block == NULL) {
        return NULL;
    }
    restSize = block->size - size;
    if (restSize < 32) {
        block->size = -block->size;
        return block + 1;
    }
    rest = (M722_MEMBLOCK *)((u8 *)block + size);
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

M722_MEMMAN *fn_1_138F8(void *buf, s32 size)
{
    M722_MEMMAN *man = buf;
    fn_1_13A70(man, man + 1, size - sizeof(M722_MEMMAN));
    return man;
}

void fn_1_13948(M722_MEMMAN *man, void *ptr)
{
    M722_MEMBLOCK *block;
    M722_MEMBLOCK *next;
    M722_MEMBLOCK *prev;
    if (ptr == NULL) {
        return;
    }
    block = (M722_MEMBLOCK *)ptr - 1;
    block->size = -block->size;
    block->freeNext = man->freeList;
    man->freeList = block;
    next = block->next;
    if (next->size > 0 && next > block) {
        block->size += next->size;
        block->next = next->next;
        next->next->prev = block;
        fn_1_13A2C(man, next);
    }
    prev = block->prev;
    if (prev->size > 0 && prev < block) {
        prev->size += block->size;
        prev->next = block->next;
        prev->next->prev = prev;
        fn_1_13A2C(man, block);
    }
}

/* Unlinks a block from the free list. */
void fn_1_13A2C(M722_MEMMAN *man, M722_MEMBLOCK *block)
{
    M722_MEMBLOCK **link;
    man->freeNum--;
    for (link = &man->freeList; *link != block; link = &(*link)->freeNext) { }
    *link = block->freeNext;
}

void fn_1_13A70(M722_MEMMAN *man, void *start, s32 size)
{
    M722_MEMBLOCK *first = (M722_MEMBLOCK *)(((u32)start + 31) & ~31);
    size = (size - ((u32)first - (u32)start)) & ~31;
    man->freeList = first;
    man->freeNum = 1;
    man->first = first;
    first->next = first;
    first->prev = first;
    first->size = size;
    first->freeNext = NULL;
}

void *fn_1_13AE8(M722_MEMMAN *man, u32 size)
{
    size = ((size + 31) & ~31) + sizeof(M722_MEMBLOCK);
    return fn_1_13864(man, fn_1_13B50(man, size), size);
}

/* First fit: removes and returns the first free block of at least size bytes. */
M722_MEMBLOCK *fn_1_13B50(M722_MEMMAN *man, u32 size)
{
    M722_MEMBLOCK **link = &man->freeList;
    while (*link) {
        M722_MEMBLOCK *block = *link;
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
void fn_1_13BA8(M722_CAMERA *cam, float pitch, float yaw)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    Mtx pitchMtx;
    Mtx yawMtx;

    fn_1_13F8C(cam, &right, &up, &back);
    PSMTXRotAxisRad(pitchMtx, &right, 0.017453292f * pitch);
    PSMTXRotRad(yawMtx, 'Y', 0.017453292f * yaw);
    PSMTXConcat(pitchMtx, yawMtx, rot);
    PSMTXMultVecSR(rot, &back, &back);
    PSMTXMultVecSR(rot, &up, &cam->up);
    PSVECSubtract(&cam->pos, &back, &cam->target);
}

/* Sets the pitch (degrees) about the camera's right axis. */
void fn_1_13C6C(M722_CAMERA *cam, float pitch)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    float xx, zz;
    float len;

    fn_1_13F8C(cam, &right, &up, &back);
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
void fn_1_13EC4(M722_CAMERA *cam, float roll)
{
    HuVecF dir;
    Mtx rot;
    PSVECSubtract(&cam->target, &cam->pos, &dir);
    PSMTXRotAxisRad(rot, &dir, 0.017453292f * roll);
    PSMTXMultVec(rot, &cam->up, &cam->up);
}

/* Levels the camera: up becomes perpendicular to the right axis in the horizontal plane. */
void fn_1_13F30(M722_CAMERA *cam)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    fn_1_13F8C(cam, &right, &up, &back);
    right.y = 0.0f;
    PSVECCrossProduct(&back, &right, &cam->up);
}

void fn_1_13F8C(M722_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back)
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

void fn_1_14034(M722_CAMERA *cam, Mtx out)
{
    C_MTXLookAt(out, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(out, out);
}


/* Moves the camera by a vector given in view space. */
void fn_1_14088(M722_CAMERA *cam, HuVecF *ofs)
{
    Mtx m;
    HuVecF world;
    C_MTXLookAt(m, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(m, m);
    PSMTXMultVecSR(m, ofs, &world);
    fn_1_140F0(cam, &world);
}

void fn_1_140F0(M722_CAMERA *cam, HuVecF *ofs)
{
    PSVECAdd(ofs, &cam->target, &cam->target);
    PSVECAdd(ofs, &cam->pos, &cam->pos);
}

void fn_1_14144(M722_CAMERA *cam)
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
void fn_1_141D8(M722_CAMERA *cam, HuVecF *pos)
{
    HuVecF ofs;
    PSVECSubtract(pos, &cam->pos, &ofs);
    cam->pos.x = pos->x;
    cam->pos.y = pos->y;
    cam->pos.z = pos->z;
    PSVECAdd(&cam->target, &ofs, &cam->target);
}

/* Moves the camera to the point t of the way from a to b, keeping the view direction. */
void fn_1_14244(M722_CAMERA *cam, HuVecF *a, HuVecF *b, float t)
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

void fn_1_142FC(M722_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosSetV(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_1433C(M722_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_1437C(M722_CAMERA *cam)
{
    Hu3DShadowPosSet(&cam->pos, &cam->up, &cam->target);
}

/* ---- camera_ut0.cpp ---- */


static inline void M722_CamFitInit(M722_CAMFIT *fit)
{
    fit->pts.cap = 0;
    fit->pts.size = 0;
    fit->pts.data = NULL;
    fit->rad.cap = 0;
    fit->rad.size = 0;
    fit->rad.data = NULL;
}

static inline void M722_CamFitKill(M722_CAMFIT *fit)
{
    if (fit->rad.data) {
        fn_1_1379C(fit->rad.data);
    }
    fn_1_16100(&fit->pts, 0);
}

/* Moves cam so that every target sphere fits in the view; returns the distance. */
float fn_1_143B4(M722_CAMERA *cam, M722_FITVIEW *view, M722_VECTOR *targets)
{
    M722_CAMFIT fit;
    float dist;
    M722_CamFitInit(&fit);
    fn_1_148C8(&fit, cam, view, targets);
    dist = fit.dist;
    M722_CamFitKill(&fit);
    return dist;
}

M722_CAMFIT *fn_1_14480(M722_CAMFIT *fit, s16 del)
{
    if (fit) {
        if (&fit->rad && &fit->rad && &fit->rad && fit->rad.data) {
            fn_1_1379C(fit->rad.data);
        }
        if (&fit->pts && &fit->pts) {
            fn_1_16100(&fit->pts, 0);
        }
        if (del > 0) {
            fn_1_1379C(fit);
        }
    }
    return fit;
}

M722_VECTOR *fn_1_1454C(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1379C(vec->data);
        }
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

M722_VECTOR *fn_1_145E0(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1379C(vec->data);
        }
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

/* As fn_1_143B4 for one target. */
float fn_1_1466C(M722_CAMERA *cam, M722_FITVIEW *view, M722_FITTARGET *target)
{
    M722_VECTOR targets;
    M722_CAMFIT fit;
    float dist;
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_15660(&targets, 1, &target);
    M722_CamFitInit(&fit);
    fn_1_148C8(&fit, cam, view, &targets);
    dist = fit.dist;
    M722_CamFitKill(&fit);
    if (targets.data) {
        fn_1_1379C(targets.data);
    }
    return dist;
}




/* from m708DLL/lib:fn_1_D450 */
M722_VECTOR *fn_1_147A8(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1379C(vec->data);
        }
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

/* from m708DLL/lib:fn_1_D4E4 */
M722_VECTOR *fn_1_1483C(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1379C(vec->data);
        }
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

void fn_1_148C8(M722_CAMFIT *fit, M722_CAMERA *cam, M722_FITVIEW *view, M722_VECTOR *targets)
{
    if (fn_1_14958(fit, cam, targets) > 0) {
        fn_1_14B20(fit, view);
        fn_1_14CC0(fit);
        fn_1_14F98(fit);
        fn_1_1506C(fit, view);
        fn_1_1537C(fit, cam);
    }
}

/* Collects the targets with a radius, in view space. */
s32 fn_1_14958(M722_CAMFIT *fit, M722_CAMERA *cam, M722_VECTOR *targets)
{
    s32 num = targets->size;
    s32 i;
    if (num <= 0) {
        return 0;
    }
    C_MTXLookAt(fit->view, &cam->pos, &cam->up, &cam->target);
    fn_1_160A4(&fit->pts);
    fit->rad.size = 0;
    fn_1_15E80(&fit->pts, num);
    fn_1_15758(&fit->rad, num);
    for (i = 0; i < num; i++) {
        M722_FITTARGET *target = ((M722_FITTARGET **)targets->data)[i];
        float radius = target->radius;
        if (!(radius <= 0.0f)) {
            fn_1_1588C(&fit->pts, (HuVecF *)fit->pts.data + fit->pts.size, 1, &target->pos);
            fn_1_785C(&fit->rad, (u32 *)fit->rad.data + fit->rad.size, 1, (u32 *)&radius);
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

void fn_1_14B20(M722_CAMFIT *fit, M722_FITVIEW *view)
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
void fn_1_14CC0(M722_CAMFIT *fit)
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

void fn_1_14F98(M722_CAMFIT *fit)
{
    fit->halfW = (fit->maxX - fit->minX) * 0.5f / fit->scaleX;
    fit->halfH = (fit->maxY - fit->minY) * 0.5f / fit->scaleY;
    fit->dist = (fit->halfW > fit->halfH) ? fit->halfW : fit->halfH;
}

/* Widens the bounds to the view's aspect ratio and adds the margins. */
void fn_1_1506C(M722_CAMFIT *fit, M722_FITVIEW *view)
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

void fn_1_1537C(M722_CAMFIT *fit, M722_CAMERA *cam)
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

void fn_1_15444(M722_FITVIEW *view)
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
void fn_1_154D8(M722_FITVIEW *view, u16 bit)
{
    float fov;
    float near;
    float far;
    Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
    Hu3DCameraPerspectiveSet(bit, 57.29578f * view->fov, near, far, view->w / view->h);
}

/* Reads the fov of a Hu3D camera into the view (in radians). */
void fn_1_15550(M722_FITVIEW *view, u16 bit)
{
    float tmp;
    Hu3DCameraPerspectiveGet(bit, &view->fov, &tmp, &tmp);
    view->fov = 0.017453292f * view->fov;
}

M722_VECTOR *fn_1_155A8(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_16100(vec, 0);
        }
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

M722_VECTOR *fn_1_15608(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_16100(vec, 0);
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}


/* from m741DLL/lib:fn_1_12C00 */
void fn_1_15660(M722_VECTOR *vec, s32 num, void *value)
{
    u32 *data;
    u32 *p;
    u32 n;

    if (num == 0) {
        return;
    }
    if ((u32)num > 0x3FFFFFFF) {
        fprintf(M722_STDERR, "vector length error\n");
        fn_800F6464();
    }
    data = fn_1_1369C(num * 4);
    if (data == NULL) {
        fprintf(M722_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    vec->data = data;
    vec->size = num;
    vec->cap = num;
    for (n = num, p = vec->data; n != 0; n--) {
        *p++ = *(u32 *)value;
    }
}

void fn_1_15758(M722_VECTOR *vec, u32 num)
{
    M722_VectorReserve(vec, num, 4, 0x3FFFFFFF);
}

void fn_1_1588C(M722_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    M722_VectorInsert(vec, pos, num, value, sizeof(HuVecF), 0x15555555);
}

void fn_1_15E80(M722_VECTOR *vec, u32 num)
{
    M722_VectorReserve(vec, num, sizeof(HuVecF), 0x15555555);
}

void fn_1_160A4(M722_VECTOR *vec)
{
    vec->size = 0;
}

void *fn_1_16100(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        vec->size = 0;
        if (vec->data) {
            fn_1_1379C(vec->data);
        }
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

/* ---- camera_ut1.cpp ---- */

static inline void M722_CamFromQuat(M722_CAMERA *cam, HuVecF *pos, Quaternion *rot)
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



/* Blends two cameras given as position and orientation. */

/* Blends two look-at cameras. */

/* ---- chara_motion.cpp ---- */


/* ---- tagged points (M722_TAGPT) ---- */
M722_TAGPT *lbl_1_bss_130;

M722_TAGPT *fn_1_161A4(M722_TAGPT *pt, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    fn_1_1660C(pt);
    pt->v[3] = 1.0f;
    return pt;
}

M722_TAGPT *fn_1_1621C(M722_TAGPT *pt, M722_TAGPT *src)
{
    fn_1_16390(pt, src);
    fn_1_1660C(pt);
    return pt;
}

M722_TAGPT *fn_1_16260(M722_TAGPT *pt, float *v, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    pt->v[0] = v[0];
    pt->v[1] = v[1];
    pt->v[2] = v[2];
    pt->v[3] = v[3];
    fn_1_1660C(pt);
    return pt;
}

M722_TAGPT *fn_1_162F4(M722_TAGPT *pt, HuVecF *v, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    pt->v[0] = v->x;
    pt->v[1] = v->y;
    pt->v[2] = v->z;
    fn_1_1660C(pt);
    pt->v[3] = 1.0f;
    return pt;
}

void fn_1_16390(M722_TAGPT *pt, M722_TAGPT *src)
{
    pt->v[0] = src->v[0];
    pt->v[1] = src->v[1];
    pt->v[2] = src->v[2];
    pt->v[3] = src->v[3];
    pt->id = src->id;
    pt->flagA = src->flagA;
    pt->flagB = src->flagB;
}

void fn_1_163F8(M722_TAGPT *pt, float *v)
{
    pt->v[0] = v[0];
    pt->v[1] = v[1];
    pt->v[2] = v[2];
    pt->v[3] = v[3];
}

void fn_1_1641C(M722_TAGPT *pt, HuVecF *v)
{
    pt->v[0] = v->x;
    pt->v[1] = v->y;
    pt->v[2] = v->z;
}

M722_TAGPT *fn_1_16438(M722_TAGPT *pt, s16 del)
{
    if (pt != NULL) {
        fn_1_1662C(pt);
        if (del > 0) {
            fn_1_1379C(pt);
        }
    }
    return pt;
}

/* Every point with flag A and this id, appended to out. */
void fn_1_1648C(M722_VECTOR *out, s32 id)
{
    M722_TAGPT *pt;
    for (pt = lbl_1_bss_130; pt != NULL; pt = pt->next) {
        if (pt->flagA && pt->id == id) {
            fn_1_785C(out, (u32 *)out->data + out->size, 1, (u32 *)&pt);
        }
    }
}

/* Every point with flag B and this id, appended to out. */
void fn_1_1654C(M722_VECTOR *out, s32 id)
{
    M722_TAGPT *pt;
    for (pt = lbl_1_bss_130; pt != NULL; pt = pt->next) {
        if (pt->flagB && pt->id == id) {
            fn_1_785C(out, (u32 *)out->data + out->size, 1, (u32 *)&pt);
        }
    }
}

void fn_1_1660C(M722_TAGPT *pt)
{
    pt->next = lbl_1_bss_130;
    lbl_1_bss_130 = pt;
}

void fn_1_1662C(M722_TAGPT *pt)
{
    M722_TAGPT **link = &lbl_1_bss_130;
    while (*link != pt) {
        link = &(*link)->next;
    }
    *link = pt->next;
}

void fn_1_16668(M722_TAGPT *pt, s32 id)
{
    pt->id = id;
}

void fn_1_16678(M722_TAGPT *pt)
{
    pt->flagA = 0;
}

void fn_1_1668C(M722_TAGPT *pt)
{
    pt->flagA = 1;
}

void fn_1_166A0(M722_TAGPT *pt)
{
    pt->flagB = 0;
}

void fn_1_166B4(M722_TAGPT *pt)
{
    pt->flagB = 1;
}

void *lbl_1_data_550[8] = { NULL, NULL, NULL, NULL, fn_1_16A40, fn_1_16A38, fn_1_16760, fn_1_169D8 };

M722_CAMMOTION *fn_1_166C8(M722_CAMMOTION *cam, u32 dataNum, u16 camBit)
{
    cam->model.id = -1;
    fn_1_1D32C(&cam->listener, 1002);
    cam->vtbl = lbl_1_data_550;
    cam->listener.vtbl = &lbl_1_data_550[2];
    cam->motion = Hu3DMotionCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_167F0(cam, camBit);
    fn_1_24944(&cam->model, 0x40000002);
    return cam;
}

M722_CAMMOTION *fn_1_16760(M722_CAMMOTION *cam, s16 del)
{
    if (cam) {
        cam->vtbl = lbl_1_data_550;
        cam->listener.vtbl = &lbl_1_data_550[2];
        Hu3DMotionKill(cam->motion);
        fn_1_1D408(&cam->listener, 0);
        if (cam) {
            fn_1_248FC(&cam->model, -1);
        }
        if (del > 0) {
            fn_1_1379C(cam);
        }
    }
    return cam;
}

void fn_1_167F0(M722_CAMMOTION *cam, u16 camBit)
{
    fn_1_248FC(&cam->model, Hu3DModelCameraCreate(cam->motion, camBit));
    Hu3DCameraMotionStart(cam->model.id, camBit);
    fn_1_24CD8(&cam->model, 0);
    fn_1_25AA0(&cam->model, 1.0f, 1);
}

void fn_1_1687C(M722_CAMMOTION *cam, u16 camBit)
{
    if (fn_1_1692C(cam)) {
        Hu3DCameraMotionOn(cam->model.id, camBit);
    }
}

void fn_1_168D8(M722_CAMMOTION *cam)
{
    if (fn_1_1692C(cam)) {
        Hu3DCameraMotionOff(cam->model.id);
    }
}

u8 fn_1_1692C(M722_CAMMOTION *cam)
{
    return cam->model.id != -1;
}

/* Playback position from 0 to 1. */
float fn_1_16960(M722_CAMMOTION *cam)
{
    float max;
    if (cam->model.id == -1) {
        return 0.0f;
    }
    max = fn_1_25A04(&cam->model);
    return fn_1_25918(&cam->model) / max;
}

/* Frees the camera model once the motion has ended. */
void fn_1_169D8(M722_CAMMOTION *cam)
{
    if (cam->model.id != -1 && fn_1_25C48(&cam->model)) {
        fn_1_248FC(&cam->model, -1);
    }
}

#ifdef __MWERKS__
asm void fn_1_16A38(M722_LISTENER *listener)
{
    nofralloc
    subi r3, r3, 4
    b fn_1_169D8
}
#else
void fn_1_16A38(M722_LISTENER *listener)
{
    fn_1_169D8((M722_CAMMOTION *)((u8 *)listener - 4));
}
#endif

#ifdef __MWERKS__
asm M722_CAMMOTION *fn_1_16A40(M722_LISTENER *listener, s16 del)
{
    nofralloc
    subi r3, r3, 4
    b fn_1_16760
}
#else
M722_CAMMOTION *fn_1_16A40(M722_LISTENER *listener, s16 del)
{
    return fn_1_16760((M722_CAMMOTION *)((u8 *)listener - 4), del);
}
#endif



/* Motion id for a data number, loading it the first time it is asked for. */


/* ---- debug.cpp ---- */

char *lbl_1_data_DDC[196] = {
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

M722_CHARMODEL *fn_1_16A48(M722_CHARMODEL *chr, s32 charNo, s32 type)
{
    fn_1_24684(&chr->model, charNo, type);
    chr->charNo = charNo;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    CharMotionDataClose(chr->charNo);
    return chr;
}

M722_VECTOR *fn_1_16AD4(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_17B18(vec, 0);
        }
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

M722_VECTOR *fn_1_16B34(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_17B18(vec, 0);
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}


M722_CHARMODEL *fn_1_16B8C(M722_CHARMODEL *chr)
{
    chr->model.id = -1;
    chr->charNo = -1;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    return chr;
}

M722_CHARMODEL *fn_1_16BE4(M722_CHARMODEL *chr, s16 del)
{
    if (chr) {
        M722_CHARMOTFUNC func;
        func.func = CharMotionKill;
        func.charNo = chr->charNo;
        fn_1_17468(chr->motions.data, (M722_CHARMOT *)chr->motions.data + chr->motions.size, &func);
        CharMotionDataClose(chr->charNo);
        if (&chr->motions && &chr->motions) {
            fn_1_17B18(&chr->motions, 0);
        }
        if (chr && chr) {
            fn_1_248FC(&chr->model, -1);
        }
        if (del > 0) {
            fn_1_1379C(chr);
        }
    }
    return chr;
}

void fn_1_16CF8(M722_CHARMODEL *chr, s16 id, s32 charNo)
{
    fn_1_248FC(&chr->model, id);
    chr->charNo = charNo;
}

void fn_1_16D3C(M722_CHARMODEL *chr, u32 dataNum)
{
    M722_CharMotAdd(chr, dataNum);
}

void fn_1_16DCC(M722_CHARMODEL *chr, u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    u32 *p;
    for (p = dataNum; p != end; p++) {
        M722_CharMotAdd(chr, *p);
    }
}

void fn_1_16E84(M722_CHARMODEL *chr, u32 dataNum, u32 attr)
{
    s16 cur;
    s16 motId;
    if (CharMotionEndCheck(chr->charNo)) {
        cur = -1;
    }
    else {
        cur = Hu3DMotionIDGet(chr->model.id);
    }
    motId = fn_1_172D4(chr, dataNum);
    if (motId != cur) {
        CharMotionSet(chr->charNo, motId);
        fn_1_2497C(&chr->model, (0x40000007 & ~attr) | 0x40000000);
        fn_1_24944(&chr->model, attr & 0x40000007);
    }
}

void fn_1_16F54(M722_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr)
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
    motId = fn_1_172D4(chr, dataNum);
    if (motId != cur) {
        CharModelAttrSet(chr->charNo, 0x40000002);
        CharMotionShiftSet(chr->charNo, motId, shift, start, attr);
    }
}

void fn_1_17044(M722_CHARMODEL *chr, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_172D4(chr, dataNum), attr);
}

void fn_1_17080(M722_CHARMODEL *chr, float time)
{
    CharMotionTimeSet(chr->charNo, time);
}

float fn_1_170BC(M722_CHARMODEL *chr)
{
    if (CharMotionShiftIDGet(chr->charNo) >= 0) {
        return CharMotionShiftTimeGet(chr->charNo) - 1.0f;
    }
    return CharMotionTimeGet(chr->charNo);
}

float fn_1_17128(M722_CHARMODEL *chr)
{
    return CharMotionMaxTimeGet(chr->charNo);
}

u8 fn_1_1715C(M722_CHARMODEL *chr)
{
    return CharMotionEndCheck(chr->charNo) != 0;
}

u32 fn_1_171A0(M722_CHARMODEL *chr)
{
    return (u32)(s32)(s16)CharMotionShiftIDGet(chr->charNo) >> 31;
}

void fn_1_171DC(M722_CHARMODEL *chr, u32 dataNum)
{
    s16 id = chr->model.id;
    Hu3DMotionOverlaySet(id, fn_1_172D4(chr, dataNum));
}

void fn_1_17230(M722_CHARMODEL *chr)
{
    CharModelAttrReset(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 1);
}

void fn_1_17278(M722_CHARMODEL *chr)
{
    CharModelAttrSet(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 0);
}

u8 fn_1_172C0(M722_CHARMOT *entry, u32 dataNum)
{
    return entry->dataNum == dataNum;
}

s16 fn_1_172D4(M722_CHARMODEL *chr, u32 dataNum)
{
    M722_CHARMOT *begin = chr->motions.data;
    M722_CHARMOT *end = begin + chr->motions.size;
    M722_CHARMOT *it;
    for (it = begin; it != end; it++) {
        if (fn_1_172C0(it, dataNum)) {
            break;
        }
    }
    if (it == end) {
        printf("****** Requested %s is not registered.\n", lbl_1_data_DDC[dataNum & 0xFFFF]);
        M722_CharMotAdd(chr, dataNum);
        return ((M722_CHARMOT *)chr->motions.data)[chr->motions.size - 1].motId;
    }
    return it->motId;
}

void fn_1_17468(M722_CHARMOT *begin, M722_CHARMOT *end, M722_CHARMOTFUNC *func)
{
    for (; begin != end; begin++) {
        func->func(func->charNo, begin->motId);
    }
}

void fn_1_174E0(M722_VECTOR *vec, M722_CHARMOT *pos, s32 num, M722_CHARMOT *value)
{
    M722_VectorInsert(vec, pos, num, value, sizeof(M722_CHARMOT), 0x1FFFFFFF);
}

void *fn_1_17B18(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_17BA4(vec);
        if (vec->data) {
            fn_1_1379C(vec->data);
        }
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

void fn_1_17BA4(M722_VECTOR *vec)
{
    vec->size = 0;
}

void fn_1_17C00(void) { }

void fn_1_17C04(void) { }

M722_DEBUGCAM *fn_1_17C08(M722_DEBUGCAM *dbg)
{
    dbg->flag7 = 0;
    dbg->flag6 = 0;
    dbg->flag5 = 1;
    fn_1_14144(&dbg->cam);
    return dbg;
}

void fn_1_17C6C(M722_DEBUGCAM *dbg, s32 a, s32 b) { }

M722_CAMERA *fn_1_17C70(M722_CAMERA *dst, M722_CAMERA *src)
{
    *dst = *src;
    return dst;
}

/* ---- event.cpp: CEventBroadcaster and its std::map / std::set / priority_queue code ---- */

M722_BROADCASTER *lbl_1_bss_138;
void *lbl_1_bss_13C;

/* CEventReceiver vtables: slot 3 is OnEvent, pure in the base. */
void *lbl_1_data_1188[4] = { NULL, NULL, fn_1_18AA4, NULL };
void *lbl_1_data_1198[4] = { NULL, NULL, fn_1_1C060, NULL };


#define M722_SET_END(set) ((M722_TREENODE *)&(set)->root)
#define M722_SET_PARENT(node, parent) ((node)->parentColor = (u32)(parent) | ((node)->parentColor & 1))

static inline M722_TREENODE *M722_TreeMin(M722_TREENODE *node)
{
    while (node->left) {
        node = node->left;
    }
    return node;
}

/* In-order successor; the header (end) follows the last node. */
static inline M722_TREENODE *M722_TreeNext(M722_TREENODE *node)
{
    M722_TREENODE *parent;
    if (node->right) {
        return M722_TreeMin(node->right);
    }
    while (node != (parent = M722_TREE_PARENT(node))->left) {
        node = parent;
    }
    return parent;
}

/* Links a new node under parent and rebalances. */
static inline void M722_TreeLink(u32 *size, M722_TREENODE **rootp, M722_TREENODE **leftmostp, M722_TREENODE *parent, u8 left,
    u8 leftmost, M722_TREENODE *node)
{
    node->right = NULL;
    node->left = NULL;
    M722_SET_PARENT(node, parent);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    (*size)++;
    fn_1_4AD4(node, *rootp);
    if (leftmost) {
        *leftmostp = node;
    }
}

static inline void M722_BroadcasterInit(M722_BROADCASTER *bc)
{
    u8 comp;
    u8 alloc;
    u8 qcomp;
    M722_VECTOR empty;
    fn_1_19DEC(&bc->channels, &comp, &alloc);
    empty.cap = 0;
    empty.size = 0;
    empty.data = NULL;
    fn_1_1CD44(&bc->queue, &qcomp, &empty);
    fn_1_1C2C0(&empty, 0);
    lbl_1_bss_138 = bc;
    bc->frame = 0;
    bc->time = 0.0f;
}

M722_BROADCASTER *fn_1_17CD0(M722_BROADCASTER *bc)
{
    M722_BroadcasterInit(bc);
    return bc;
}

M722_EVQUEUE *fn_1_17D88(M722_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue && queue) {
            fn_1_1C2C0(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_1379C(queue);
        }
    }
    return queue;
}

M722_EVQUEUE *fn_1_17DF0(M722_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue) {
            fn_1_1C2C0(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_1379C(queue);
        }
    }
    return queue;
}

M722_VECTOR *fn_1_17E50(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1C2C0(vec, 0);
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

M722_TREE *fn_1_17EA8(M722_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_194B8(map, (M722_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_1379C(map);
        }
    }
    return map;
}

static inline void M722_BroadcasterKill(M722_BROADCASTER *bc)
{
    lbl_1_bss_138 = NULL;
    if (&bc->queue && &bc->queue && &bc->queue) {
        fn_1_1C2C0(&bc->queue.events, 0);
    }
    if (bc && bc && bc->channels.root) {
        fn_1_194B8(&bc->channels, (M722_CHNODE *)bc->channels.root);
    }
}

M722_BROADCASTER *fn_1_17F2C(M722_BROADCASTER *bc, s16 del)
{
    if (bc) {
        M722_BroadcasterKill(bc);
        if (del > 0) {
            fn_1_1379C(bc);
        }
    }
    return bc;
}

/* Subscribes value to channel ch, adding the channel the first time. */
void fn_1_17FF8(M722_TREE *map, s32 ch, void *value)
{
    M722_INSRESULT result;
    M722_CHNODE *it;
    fn_1_192F4(&it, map, &ch);
    if (it == (M722_CHNODE *)M722_TREE_END(map)) {
        M722_SET set;
        M722_CHPAIR pair;
        M722_CHPAIR copy;
        M722_INSRESULT ins;
        u8 comp;
        u8 alloc;
        fn_1_1A4CC(&set, &comp, &alloc);
        fn_1_1BF28(&pair, ch, &set);
        copy.ch = pair.ch;
        fn_1_1A3C8(&copy.set, &pair.set);
        fn_1_19C98(&ins, map, &copy);
        it = ins.node;
        if (copy.set.root) {
            fn_1_19E2C(&copy.set, copy.set.root);
        }
        if (pair.set.root) {
            fn_1_19E2C(&pair.set, pair.set.root);
        }
        if (set.root) {
            fn_1_19E2C(&set, set.root);
        }
    }
    fn_1_1A28C(&result, &it->set, &value);
}

M722_CHPAIR *fn_1_181A4(M722_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_19E2C(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_1379C(pair);
        }
    }
    return pair;
}

M722_CHPAIR *fn_1_18238(M722_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_19E2C(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_1379C(pair);
        }
    }
    return pair;
}

/* Unsubscribes value from every channel. */
void fn_1_182CC(M722_TREE *map, void *value)
{
    M722_TREENODE *it = map->leftmost;
    M722_TREENODE *end = M722_TREE_END(map);
    while (it != end) {
        fn_1_19258(&((M722_CHNODE *)it)->set, &value);
        fn_1_19400(&it);
    }
}

void *fn_1_1835C(void *owner)
{
    M722_BROADCASTER *bc;
    lbl_1_bss_13C = owner;
    bc = fn_1_1369C(sizeof(M722_BROADCASTER));
    if (bc) {
        M722_BroadcasterInit(bc);
    }
    return owner;
}

void *fn_1_18430(void *owner, s16 del)
{
    if (owner) {
        M722_BROADCASTER *bc = lbl_1_bss_138;
        if (bc) {
            M722_BroadcasterKill(bc);
            fn_1_1379C(bc);
        }
        if (owner) {
            lbl_1_bss_13C = NULL;
        }
        if (del > 0) {
            fn_1_1379C(owner);
        }
    }
    return owner;
}

/* Advances the clock one frame and delivers the queued messages that are due. */
void fn_1_18534(void)
{
    M722_BROADCASTER *bc = lbl_1_bss_138;
    float time;
    if (bc) {
        bc->frame++;
        time = fn_1_1EB0(bc->frame);
        bc->time = time;
        while (bc->queue.events.size) {
            M722_EVENT *event = bc->queue.events.data;
            if (event->time > time) {
                break;
            }
            fn_1_18604(bc, (M722_EVMSG *)event);
            fn_1_1CC2C(&bc->queue);
        }
    }
}

static inline void M722_Dispatch(M722_BROADCASTER *bc, M722_EVMSG *msg)
{
    M722_CHNODE *it;
    fn_1_192F4(&it, &bc->channels, &msg->ch);
    if (it != (M722_CHNODE *)M722_TREE_END(&bc->channels) && it->set.size) {
        M722_EVFUNC func;
        M722_TREENODE *node;
        M722_TREENODE *end = M722_SET_END(&it->set);
        func.func = fn_1_187CC;
        func.msg = msg;
        for (node = it->set.leftmost; node != end; fn_1_19400(&node)) {
            func.func((M722_EVRECV *)node->key, func.msg);
        }
    }
    else {
        printf("CEventBroadcaster::WARNING\nlistener not found in ch.%d\n", msg->ch);
    }
}

void fn_1_18604(M722_BROADCASTER *bc, M722_EVMSG *msg)
{
    M722_Dispatch(bc, msg);
}

u8 fn_1_187CC(M722_EVRECV *recv, M722_EVMSG *msg)
{
    ((void (*)(M722_EVRECV *, M722_EVMSG *))recv->vtbl[3])(recv, msg);
    return 0;
}

static inline void M722_Send(M722_EVMSG *msg, float delay)
{
    M722_BROADCASTER *bc = lbl_1_bss_138;
    if (bc) {
        if (delay > 0.0f) {
            M722_EVENT event;
            float time = bc->time + delay;
            event.ch = msg->ch;
            event.p1 = msg->p1;
            event.p2 = msg->p2;
            event.time = time;
            fn_1_1CCB0(&bc->queue, &event);
        }
        else {
            M722_Dispatch(bc, msg);
        }
    }
}

void fn_1_1880C(M722_EVMSG *msg, float delay)
{
    M722_Send(msg, delay);
}

/* CEventReceiver ctor and dtor. */
M722_EVRECV *fn_1_18A88(M722_EVRECV *recv)
{
    recv->vtbl = lbl_1_data_1198;
    recv->vtbl = lbl_1_data_1188;
    return recv;
}

M722_EVRECV *fn_1_18AA4(M722_EVRECV *recv, s16 del)
{
    if (recv) {
        M722_BROADCASTER *bc;
        recv->vtbl = lbl_1_data_1188;
        bc = lbl_1_bss_138;
        if (bc) {
            fn_1_182CC(&bc->channels, recv);
        }
        if (recv) {
            recv->vtbl = lbl_1_data_1198;
        }
        if (del > 0) {
            fn_1_1379C(recv);
        }
    }
    return recv;
}

void fn_1_18B90(M722_EVRECV *recv, s32 ch)
{
    fn_1_17FF8(&lbl_1_bss_138->channels, ch, recv);
}

void fn_1_18BE4(s32 ch, s32 p1, s32 p2, float delay)
{
    M722_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = p2;
    M722_Send(&msg, delay);
}

void fn_1_18EA8(s32 ch, s32 p1, float delay)
{
    M722_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = 0;
    M722_Send(&msg, delay);
}

M722_TREE *fn_1_19160(M722_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_194B8(map, (M722_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_1379C(map);
        }
    }
    return map;
}

M722_SET *fn_1_191DC(M722_SET *set, s16 del)
{
    if (set) {
        if (set->root) {
            fn_1_19E2C(set, set->root);
        }
        if (del > 0) {
            fn_1_1379C(set);
        }
    }
    return set;
}

/* set::erase(value): 1 if it was there. */
u8 fn_1_19258(M722_SET *set, void **value)
{
    M722_TREENODE *it;
    fn_1_1A50C(&it, set, value);
    if (it == M722_SET_END(set)) {
        return 0;
    }
    fn_1_1B00C(set, &it);
    return 1;
}

/* map::find (signed keys). */
void fn_1_192F4(M722_CHNODE **result, M722_TREE *map, s32 *ch)
{
    M722_CHNODE *node = (M722_CHNODE *)map->root;
    M722_CHNODE *lower = (M722_CHNODE *)M722_TREE_END(map);
    while (node) {
        if (!(node->ch < *ch)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == (M722_CHNODE *)M722_TREE_END(map) || *ch < lower->ch) {
        *result = (M722_CHNODE *)M722_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* iterator++ */
void fn_1_19400(M722_TREENODE **it)
{
    *it = M722_TreeNext(*it);
}

/* Destroys a channel subtree with its listener sets. */
void fn_1_194B8(M722_TREE *map, M722_CHNODE *node)
{
    if (node->left) {
        fn_1_194B8(map, node->left);
    }
    if (node->right) {
        fn_1_194B8(map, node->right);
    }
    fn_1_181A4((M722_CHPAIR *)&node->ch, -1);
    fn_1_1379C(node);
}

void *fn_1_19C80(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_19C88(void *tree)
{
    return tree;
}

void *fn_1_19C8C(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_19C94(void *tree)
{
    return tree;
}

/* map::insert(pair) */
void fn_1_19C98(M722_INSRESULT *result, M722_TREE *map, void *pair)
{
    M722_CHPAIR *value = pair;
    M722_CHNODE *found = NULL;
    M722_CHNODE *parent = (M722_CHNODE *)M722_TREE_END(map);
    M722_CHNODE *node = (M722_CHNODE *)map->root;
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
        result->node = fn_1_1A5F4(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void *fn_1_19DEC(M722_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M722_TREE_END(map);
    return map;
}

void fn_1_19E2C(M722_SET *set, M722_TREENODE *node)
{
    if (node->left) {
        fn_1_19E2C(set, node->left);
    }
    if (node->right) {
        fn_1_19E2C(set, node->right);
    }
    fn_1_1379C(node);
}

/* set::insert(value) */
void fn_1_1A28C(M722_INSRESULT *result, M722_SET *set, void **value)
{
    M722_TREENODE *found = NULL;
    M722_TREENODE *parent = M722_SET_END(set);
    M722_TREENODE *node = set->root;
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
        result->node = fn_1_1A734(set, parent, left, leftmost, value);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

/* set copy constructor */
M722_SET *fn_1_1A3C8(M722_SET *dst, M722_SET *src)
{
    dst->size = src->size;
    dst->root = src->root;
    dst->leftmost = src->leftmost;
    if (src->root) {
        dst->root = fn_1_1A880(dst, src->root);
        M722_SET_PARENT(dst->root, M722_SET_END(dst));
        dst->leftmost = M722_TreeMin(dst->root);
    }
    else {
        dst->leftmost = M722_SET_END(dst);
    }
    return dst;
}

void *fn_1_1A4CC(M722_SET *set, u8 *comp, u8 *alloc)
{
    set->size = 0;
    set->root = NULL;
    set->leftmost = M722_SET_END(set);
    return set;
}

/* set::find */
void fn_1_1A50C(M722_TREENODE **result, M722_SET *set, void **value)
{
    M722_TREENODE *node = set->root;
    M722_TREENODE *lower = M722_SET_END(set);
    while (node) {
        if (!(node->key < (u32)*value)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M722_SET_END(set) || (u32)*value < lower->key) {
        *result = M722_SET_END(set);
    }
    else {
        *result = lower;
    }
}


M722_CHNODE *fn_1_1A5F4(M722_TREE *map, M722_CHNODE *parent, u8 left, u8 leftmost, void *pair)
{
    M722_CHNODE *node;
    if (map->size > (u32)-2) {
        fprintf(M722_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1369C(sizeof(M722_CHNODE));
    if (node == NULL) {
        fprintf(M722_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    fn_1_1C14C(&map->root, (M722_CHPAIR *)&node->ch, pair);
    M722_TreeLink(&map->size, &map->root, &map->leftmost, (M722_TREENODE *)parent, left, leftmost, (M722_TREENODE *)node);
    return node;
}

M722_TREENODE *fn_1_1A734(M722_SET *set, M722_TREENODE *parent, u8 left, u8 leftmost, void **value)
{
    M722_TREENODE *node;
    if (set->size > (u32)-2) {
        fprintf(M722_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1369C(0x10);
    if (node == NULL) {
        fprintf(M722_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = (u32)*value;
    }
    M722_TreeLink(&set->size, &set->root, &set->leftmost, parent, left, leftmost, node);
    return node;
}

/* Copies a listener subtree. */
M722_TREENODE *fn_1_1A880(M722_SET *set, M722_TREENODE *src)
{
    M722_TREENODE *node = fn_1_1369C(0x10);
    if (node == NULL) {
        fprintf(M722_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    node->right = NULL;
    node->left = NULL;
    node->key = src->key;
    node->parentColor = (node->parentColor & ~1) | (src->parentColor & 1);
    if (src->left) {
        node->left = fn_1_1A880(set, src->left);
        M722_SET_PARENT(node->left, node);
    }
    if (src->right) {
        node->right = fn_1_1A880(set, src->right);
        M722_SET_PARENT(node->right, node);
    }
    return node;
}

void fn_1_1AF70(u32 *parentColor, u8 red)
{
    if (red) {
        *parentColor |= 1;
    }
    else {
        *parentColor &= ~1;
    }
}

void fn_1_1AF9C(M722_TREENODE *node, u8 red)
{
    if (red) {
        node->parentColor |= 1;
    }
    else {
        node->parentColor &= ~1;
    }
}

u8 fn_1_1AFC8(M722_TREENODE *node)
{
    return (node->parentColor & 1) != 0;
}

void fn_1_1AFF8(u32 *parentColor, M722_TREENODE *parent)
{
    *parentColor = (u32)parent | (*parentColor & 1);
}

/* set::erase(iterator) */
void fn_1_1B00C(M722_SET *set, M722_TREENODE **it)
{
    M722_TREENODE *node = *it;
    if (*it == set->leftmost) {
        *it = M722_TreeNext(*it);
        set->leftmost = *it;
    }
    fn_1_1B148(node, set->root);
    fn_1_1379C(node);
    set->size--;
}

/* Unlinks z from the tree whose root is given and restores the red-black rules. */

/* The rotations fn_1_1B148 inlines (m741 lib 1081C and 108E4). */
static inline void M722_TreeRotR(M722_TREENODE *x, M722_TREENODE **root)
{
    M722_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M722_TREE_PARENT(x)->left) {
        M722_TREE_PARENT(x)->left = y;
    }
    else {
        M722_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

static inline void M722_TreeRotL(M722_TREENODE *x, M722_TREENODE **root)
{
    M722_TREENODE *y = x->right;
    if (*root == x) {
        *root = y;
    }
    x->right = y->left;
    if (y->left) {
        y->left->parentColor = (u32)x | (y->left->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M722_TREE_PARENT(x)->left) {
        M722_TREE_PARENT(x)->left = y;
    }
    else {
        M722_TREE_PARENT(x)->right = y;
    }
    y->left = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* from m741DLL/lib:fn_1_18E7C */
void fn_1_1B148(M722_TREENODE *z, M722_TREENODE *root)
{
    M722_TREENODE *y = z;
    M722_TREENODE *x;
    M722_TREENODE *xParent;
    M722_TREENODE *w;
    M722_TREENODE *zParent;
    u32 color;

    if (y->left == NULL) {
        x = y->right;
    }
    else if (y->right == NULL) {
        x = y->left;
    }
    else {
        y = M722_TreeMin(y->right);
        x = y->right;
    }
    zParent = M722_TREE_PARENT(z);
    if (y != z) {
        M722_SET_PARENT(z->left, y);
        y->left = z->left;
        if (y != z->right) {
            xParent = M722_TREE_PARENT(y);
            if (x) {
                M722_SET_PARENT(x, xParent);
            }
            xParent->left = x;
            y->right = z->right;
            M722_SET_PARENT(z->right, y);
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
            M722_SET_PARENT(x, xParent);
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
    if (M722_TREE_RED(z)) {
        return;
    }
    while (x != root && (x == NULL || !M722_TREE_RED(x))) {
        if (x == xParent->left) {
            w = xParent->right;
            if (M722_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                M722_TreeRotL(xParent, &root);
                w = xParent->right;
            }
            if ((w->left == NULL || !M722_TREE_RED(w->left)) && (w->right == NULL || !M722_TREE_RED(w->right))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M722_TREE_PARENT(xParent);
            }
            else {
                if (w->right == NULL || !M722_TREE_RED(w->right)) {
                    if (w->left) {
                        w->left->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    M722_TreeRotR(w, &root);
                    w = xParent->right;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->right) {
                    w->right->parentColor &= ~1;
                }
                M722_TreeRotL(xParent, &root);
                break;
            }
        }
        else {
            w = xParent->left;
            if (M722_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                M722_TreeRotR(xParent, &root);
                w = xParent->left;
            }
            if ((w->right == NULL || !M722_TREE_RED(w->right)) && (w->left == NULL || !M722_TREE_RED(w->left))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M722_TREE_PARENT(xParent);
            }
            else {
                if (w->left == NULL || !M722_TREE_RED(w->left)) {
                    if (w->right) {
                        w->right->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    M722_TreeRotL(w, &root);
                    w = xParent->left;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->left) {
                    w->left->parentColor &= ~1;
                }
                M722_TreeRotR(xParent, &root);
                break;
            }
        }
    }
    if (x) {
        x->parentColor &= ~1;
    }
}

void *fn_1_1BF28(void *pair, s32 ch, M722_SET *set)
{
    M722_CHPAIR *p = pair;
    p->ch = ch;
    fn_1_1A3C8(&p->set, set);
    return p;
}

M722_SET *fn_1_1BF80(M722_SET *set, s16 del)
{
    if (set) {
        if (set && set->root) {
            fn_1_19E2C(set, set->root);
        }
        if (del > 0) {
            fn_1_1379C(set);
        }
    }
    return set;
}

void *fn_1_1C004(void *owner, s16 del)
{
    if (owner) {
        lbl_1_bss_13C = NULL;
        if (del > 0) {
            fn_1_1379C(owner);
        }
    }
    return owner;
}

M722_EVRECV *fn_1_1C060(M722_EVRECV *recv, s16 del)
{
    if (recv) {
        recv->vtbl = lbl_1_data_1198;
        if (del > 0) {
            fn_1_1379C(recv);
        }
    }
    return recv;
}

/* Frames to seconds. */

void fn_1_1C0B8(void *alloc) { }
void fn_1_1C0BC(void *alloc) { }
void fn_1_1C0C0(void *alloc) { }
void fn_1_1C0C4(void *alloc) { }
void fn_1_1C0C8(void *alloc) { }

void fn_1_1C0CC(void *alloc, void *ptr)
{
    fn_1_1379C(ptr);
}

void fn_1_1C0F4(void *alloc) { }

void fn_1_1C0F8(void *alloc, void *ptr)
{
    fn_1_1379C(ptr);
}

void fn_1_1C120(void *alloc, void *pair)
{
    fn_1_181A4(pair, -1);
}


void fn_1_1C14C(void *alloc, M722_CHPAIR *dst, M722_CHPAIR *src)
{
    if (dst) {
        fn_1_1C1A0(dst, src);
    }
}


void *fn_1_1C1A0(M722_CHPAIR *dst, M722_CHPAIR *src)
{
    dst->ch = src->ch;
    fn_1_1C1EC(&dst->set, &src->set);
    return dst;
}

M722_SET *fn_1_1C1EC(M722_SET *dst, M722_SET *src)
{
    fn_1_1A3C8(dst, src);
    return dst;
}

void fn_1_1C228(void *alloc, u32 *ptr, u32 *value)
{
    if (ptr) {
        *ptr = *value;
    }
}

void *fn_1_1C25C(void *alloc, u32 num)
{
    void *ptr = fn_1_1369C(num * 16);
    if (ptr == NULL) {
        fprintf(M722_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    return ptr;
}


void *fn_1_1C2C0(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_1C34C(vec);
        if (vec->data) {
            fn_1_1379C(vec->data);
        }
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

void fn_1_1C34C(M722_VECTOR *vec)
{
    vec->size = 0;
}

/* vector::assign(first, last) into an empty vector */
void fn_1_1C3A8(M722_VECTOR *vec, M722_EVENT *first, M722_EVENT *last, u8 *alloc)
{
    u32 num = last - first;
    if (num) {
        M722_EVENT *data;
        u32 i;
        if (num > 0x0FFFFFFF) {
            fprintf(M722_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_1369C(num * sizeof(M722_EVENT));
        if (data == NULL) {
            fprintf(M722_STDERR, "Memory allocation failure");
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

void fn_1_1C528(M722_VECTOR *vec, M722_EVENT *pos, s32 num, M722_EVENT *value)
{
    M722_VectorInsert(vec, pos, num, value, sizeof(M722_EVENT), 0x0FFFFFFF);
}

/* priority_queue::pop */
void fn_1_1CC2C(M722_EVQUEUE *queue)
{
    u8 comp = queue->comp;
    M722_EVENT *data = queue->events.data;
    fn_1_1CF50(data, data + queue->events.size, &comp);
    queue->events.size--;
}

/* priority_queue::push */
void fn_1_1CCB0(M722_EVQUEUE *queue, M722_EVENT *event)
{
    u8 comp;
    M722_EVENT *data;
    fn_1_1C528(&queue->events, (M722_EVENT *)queue->events.data + queue->events.size, 1, event);
    comp = queue->comp;
    data = queue->events.data;
    fn_1_1CE28(data, data + queue->events.size, &comp);
}

M722_EVQUEUE *fn_1_1CD44(M722_EVQUEUE *queue, u8 *comp, M722_VECTOR *src)
{
    u8 alloc;
    u8 heapComp;
    M722_EVENT *data;
    queue->events.cap = 0;
    queue->events.size = 0;
    queue->events.data = NULL;
    data = src->data;
    fn_1_1C3A8(&queue->events, data, data + src->size, &alloc);
    queue->comp = *comp;
    heapComp = queue->comp;
    data = queue->events.data;
    fn_1_1D074(data, data + queue->events.size, &heapComp);
    return queue;
}

/* push_heap: the earliest time on top. */
void fn_1_1CE28(M722_EVENT *first, M722_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 hole;
    s32 parent;
    M722_EVENT value;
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
void fn_1_1CF50(M722_EVENT *first, M722_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    M722_EVENT value;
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
        fn_1_1D1FC(first, num, 0, &value, comp);
    }
}

/* make_heap */
void fn_1_1D074(M722_EVENT *first, M722_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 parent;
    if (num < 2) {
        return;
    }
    for (parent = (num - 2) / 2;; parent--) {
        s32 child = 2 * parent + 2;
        M722_EVENT value;
        if (child == num || first[child].time > first[child - 1].time) {
            child--;
        }
        if (first[parent].time > first[child].time) {
            value = first[parent];
            first[parent] = first[child];
            fn_1_1D1FC(first, num, child, &value, comp);
        }
        if (parent == 0) {
            break;
        }
    }
}

/* Sifts value down from hole. */
void fn_1_1D1FC(M722_EVENT *first, s32 len, s32 hole, M722_EVENT *value, u8 *comp)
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

M722_GOBJMAN *lbl_1_bss_78;


void *lbl_1_data_1218[4] = { NULL, NULL, fn_1_1D408, NULL };
void *lbl_1_data_1290[4] = { NULL, NULL, fn_1_1F914, NULL };

void *fn_1_1D2E8(void *a, void *b)
{
    return b;
}

void fn_1_1D2F0(char *msg)
{
    fprintf(M722_STDERR, msg);
    fn_800F6464();
}

/* CEventListener: a list node in the game object manager under its event id. */
M722_LISTENER *fn_1_1D32C(M722_LISTENER *obj, s32 eventId)
{
    fn_1_226BC(&obj->node);
    obj->vtbl = lbl_1_data_1218;
    obj->eventId = eventId;
    fn_1_1D7B0(lbl_1_bss_78, obj);
    return obj;
}

M722_LISTENER *fn_1_1D3B0(M722_LISTENER *obj, s16 del)
{
    if (obj) {
        fn_1_226C8(&obj->node, 0);
        if (del > 0) {
            fn_1_1379C(obj);
        }
    }
    return obj;
}

M722_LISTENER *fn_1_1D408(M722_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_1218;
        if (obj) {
            fn_1_226C8(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_1379C(obj);
        }
    }
    return obj;
}

M722_GOBJMAN *fn_1_1D474(M722_GOBJMAN *man)
{
    u8 comp[6];
    lbl_1_bss_78 = man;
    fn_1_1EC68(&man->lists, &comp[4], &comp[5]);
    fn_1_1F268(&man->pre, &comp[2], &comp[3]);
    fn_1_1F268(&man->post, &comp[0], &comp[1]);
    return man;
}

M722_TREE *fn_1_1D500(M722_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1ECA8(map, map->root);
        }
        if (del > 0) {
            fn_1_1379C(map);
        }
    }
    return map;
}

/* Deletes every object still registered, then the lists and the hooks. */
M722_GOBJMAN *fn_1_1D584(M722_GOBJMAN *man, s16 del)
{
    if (man) {
        M722_TREENODE *it = man->lists.leftmost;
        M722_TREENODE *end = M722_TREE_END(&man->lists);
        while (it != end) {
            M722_LINKNODE *head = it->value;
            M722_LINKNODE *head2;
            while (!(head->next == head && head->next == head->prev)) {
                M722_LISTENER *obj = (M722_LISTENER *)head->prev;
                if (obj) {
                    ((void *(*)(M722_LISTENER *, s16))obj->vtbl[2])(obj, 1);
                }
            }
            head2 = it->value;
            if (head2) {
                fn_1_226C8(head2, 0);
                fn_1_1379C(head2);
            }
            fn_1_19400(&it);
        }
        if (&man->post && &man->post && man->post.root) {
            fn_1_1ECA8(&man->post, man->post.root);
        }
        if (&man->pre && &man->pre && man->pre.root) {
            fn_1_1ECA8(&man->pre, man->pre.root);
        }
        if (man && man && man->lists.root) {
            fn_1_1E6A8(&man->lists, man->lists.root);
        }
        if (man) {
            lbl_1_bss_78 = NULL;
        }
        if (del > 0) {
            fn_1_1379C(man);
        }
    }
    return man;
}

/* Adds obj to the list of its event id, making the list the first time. */
void fn_1_1D7B0(M722_GOBJMAN *man, M722_LISTENER *obj)
{
    M722_TREENODE *it;
    s32 id = obj->eventId;
    fn_1_1E224(&it, &man->lists, &id);
    if (it == M722_TREE_END(&man->lists)) {
        M722_LINKNODE *head = fn_1_1369C(sizeof(M722_LINKNODE));
        M722_TREEPAIR pair;
        M722_INSRESULT result;
        if (head) {
            fn_1_226BC(head);
        }
        pair.key = obj->eventId;
        pair.value = head;
        fn_1_1EB14(&result, &man->lists, &pair);
        it = result.node;
    }
    fn_1_22780(&obj->node, it->value);
}

void fn_1_1D898(M722_LINKNODE *node)
{
    M722_LISTENER *obj = (M722_LISTENER *)node;
    ((void (*)(M722_LISTENER *))obj->vtbl[3])(obj);
}

/* Runs one event id: its pre hook, every object's update, its post hook. */
void fn_1_1D8CC(M722_GOBJMAN *man, M722_TREEPAIR *pair)
{
    s32 id = pair->key;
    M722_TREENODE *it;
    if (fn_1_1DE84(id)) {
        fn_1_1E59C(&it, &man->pre, &id);
        if (it != M722_TREE_END(&man->pre)) {
            ((void (*)(void))fn_1_1E330(&man->pre, &id)->value)();
        }
        fn_1_1F710(pair->value, fn_1_1D898);
        fn_1_1E59C(&it, &man->post, &id);
        if (it != M722_TREE_END(&man->post)) {
            ((void (*)(void))fn_1_1E330(&man->post, &id)->value)();
        }
    }
}

/* Runs every event id in order. */
void fn_1_1DA38(void)
{
    M722_GOBJMAN *man = lbl_1_bss_78;
    M722_TREENODE *it = man->lists.leftmost;
    M722_TREENODE *end = M722_TREE_END(&man->lists);
    while (it != end) {
        fn_1_1D8CC(man, (M722_TREEPAIR *)&it->key);
        fn_1_19400(&it);
    }
}

static inline void M722_HookSet(M722_TREE *map, s32 id, void (*func)(void))
{
    if (func == NULL) {
        fn_1_1E458(map, &id);
    }
    else {
        M722_TREENODE *it;
        fn_1_1E59C(&it, map, &id);
        if (it == M722_TREE_END(map)) {
            M722_TREEPAIR pair;
            M722_INSRESULT result;
            pair.key = id;
            pair.value = func;
            fn_1_1F114(&result, map, &pair);
        }
        else {
            fn_1_1E330(map, &id)->value = func;
        }
    }
}

void fn_1_1DBE8(s32 id, void (*func)(void))
{
    M722_HookSet(&lbl_1_bss_78->pre, id, func);
}

void fn_1_1DCF0(s32 id, void (*func)(void))
{
    M722_HookSet(&lbl_1_bss_78->post, id, func);
}

static inline M722_LINKNODE *M722_ListGet(s32 id)
{
    M722_GOBJMAN *man = lbl_1_bss_78;
    M722_TREENODE *it;
    fn_1_1E224(&it, &man->lists, &id);
    if (it == M722_TREE_END(&man->lists)) {
        return NULL;
    }
    return it->value;
}

M722_LINKNODE *fn_1_1DDF8(s32 id)
{
    return M722_ListGet(id);
}

/* Number of objects with the event id. */
s32 fn_1_1DE84(s32 id)
{
    M722_LINKNODE *head = M722_ListGet(id);
    M722_LINKNODE *node;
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
void fn_1_1DF78(s32 id, M722_VECTOR *out)
{
    M722_LINKNODE *head;
    M722_LINKNODE *node;
    out->size = 0;
    head = M722_ListGet(id);
    if (head) {
        for (node = head->next; node != head; node = node->next) {
            fn_1_785C(out, (u32 *)out->data + out->size, 1, (u32 *)&node);
        }
    }
}

M722_TREE *fn_1_1E0A8(M722_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1ECA8(map, map->root);
        }
        if (del > 0) {
            fn_1_1379C(map);
        }
    }
    return map;
}

M722_TREE *fn_1_1E124(M722_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_1E6A8(map, map->root);
        }
        if (del > 0) {
            fn_1_1379C(map);
        }
    }
    return map;
}

M722_TREE *fn_1_1E1A8(M722_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_1E6A8(map, map->root);
        }
        if (del > 0) {
            fn_1_1379C(map);
        }
    }
    return map;
}

/* map<s32, ...>::find */
static inline void M722_MapFindS32(M722_TREENODE **result, M722_TREE *map, s32 *key)
{
    M722_TREENODE *node = map->root;
    M722_TREENODE *lower = M722_TREE_END(map);
    while (node) {
        if (!((s32)node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M722_TREE_END(map) || *key < (s32)lower->key) {
        *result = M722_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* map<s32, ...>::insert: the parent for a new key, or the node holding it. */
static inline M722_TREENODE *M722_MapInsertPosS32(M722_TREE *map, s32 key, M722_TREENODE **parentp, u8 *leftp, u8 *leftmostp)
{
    M722_TREENODE *found = NULL;
    M722_TREENODE *parent = M722_TREE_END(map);
    M722_TREENODE *node = map->root;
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

void fn_1_1E224(M722_TREENODE **result, M722_TREE *map, s32 *key)
{
    M722_MapFindS32(result, map, key);
}

/* operator[] */
M722_TREEPAIR *fn_1_1E330(M722_TREE *map, s32 *key)
{
    M722_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M722_TREENODE *found = M722_MapInsertPosS32(map, *key, &parent, &left, &leftmost);
    if (found == NULL) {
        M722_TREEPAIR pair;
        pair.key = *key;
        pair.value = NULL;
        return (M722_TREEPAIR *)&fn_1_1F410(map, parent, left, leftmost, &pair)->key;
    }
    return (M722_TREEPAIR *)&found->key;
}

/* erase(key) */
u8 fn_1_1E458(M722_TREE *map, s32 *key)
{
    M722_TREENODE *it;
    M722_MapFindS32(&it, map, key);
    if (it == M722_TREE_END(map)) {
        return 0;
    }
    fn_1_1F578(map, &it);
    return 1;
}

void fn_1_1E59C(M722_TREENODE **result, M722_TREE *map, s32 *key)
{
    M722_MapFindS32(result, map, key);
}


void fn_1_1E6A8(M722_TREE *map, M722_TREENODE *node)
{
    if (node->left) {
        fn_1_1E6A8(map, node->left);
    }
    if (node->right) {
        fn_1_1E6A8(map, node->right);
    }
    fn_1_1379C(node);
}

void *fn_1_1EB08(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1EB10(void *tree)
{
    return tree;
}

void fn_1_1EB14(M722_INSRESULT *result, M722_TREE *map, M722_TREEPAIR *pair)
{
    M722_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M722_TREENODE *found = M722_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1F2A8(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1EC68(M722_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M722_TREE_END(map);
}

void fn_1_1ECA8(M722_TREE *map, M722_TREENODE *node)
{
    if (node->left) {
        fn_1_1ECA8(map, node->left);
    }
    if (node->right) {
        fn_1_1ECA8(map, node->right);
    }
    fn_1_1379C(node);
}

void *fn_1_1F108(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1F110(void *tree)
{
    return tree;
}

void fn_1_1F114(M722_INSRESULT *result, M722_TREE *map, M722_TREEPAIR *pair)
{
    M722_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M722_TREENODE *found = M722_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1F410(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1F268(M722_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M722_TREE_END(map);
}

static inline M722_TREENODE *M722_MapNodeNew(M722_TREE *map, M722_TREENODE *parent, u8 left, u8 leftmost, M722_TREEPAIR *pair)
{
    M722_TREENODE *node;
    if (map->size > (u32)-2) {
        fprintf(M722_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1369C(sizeof(M722_TREENODE));
    if (node == NULL) {
        fprintf(M722_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M722_TreeLink(&map->size, &map->root, &map->leftmost, parent, left, leftmost, node);
    return node;
}

M722_TREENODE *fn_1_1F2A8(M722_TREE *map, M722_TREENODE *parent, u8 left, u8 leftmost, M722_TREEPAIR *pair)
{
    return M722_MapNodeNew(map, parent, left, leftmost, pair);
}

M722_TREENODE *fn_1_1F410(M722_TREE *map, M722_TREENODE *parent, u8 left, u8 leftmost, M722_TREEPAIR *pair)
{
    return M722_MapNodeNew(map, parent, left, leftmost, pair);
}

/* erase(iterator) */
void fn_1_1F578(M722_TREE *map, M722_TREENODE **it)
{
    M722_TREENODE *node = *it;
    if (*it == map->leftmost) {
        *it = M722_TreeNext(*it);
        map->leftmost = *it;
    }
    fn_1_1B148(node, map->root);
    fn_1_1379C(node);
    map->size--;
}

void *fn_1_1F6B4(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_78 = NULL;
        if (del > 0) {
            fn_1_1379C(obj);
        }
    }
    return obj;
}

/* Calls func on every node; each node is moved back to the list first, so func may unlink it. */
void fn_1_1F710(M722_LINKNODE *list, void (*func)(M722_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M722_LINKNODE tmp;
        fn_1_226BC(&tmp);
        fn_1_227B0(list, &tmp);
        while (!(tmp.next == &tmp && tmp.next == tmp.prev)) {
            M722_LINKNODE *node = tmp.next;
            fn_1_2272C(node);
            fn_1_22780(node, list);
            func(node);
        }
        fn_1_226C8(&tmp, 0);
    }
}

M722_LINKNODE *fn_1_1F800(M722_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_226C8(node, 0);
        if (del > 0) {
            fn_1_1379C(node);
        }
    }
    return node;
}

void fn_1_1F858(void *alloc) { }
void fn_1_1F85C(void *alloc) { }
void fn_1_1F860(void *alloc) { }
void fn_1_1F864(void *alloc) { }

void fn_1_1F868(void *alloc, void *ptr)
{
    fn_1_1379C(ptr);
}

void fn_1_1F890(void *alloc) { }

void fn_1_1F894(void *alloc, void *ptr)
{
    fn_1_1379C(ptr);
}

void fn_1_1F8BC(void *alloc) { }

/* A model drawn by a hook function: vtbl[3](self, mtx) draws it. */
M722_HOOKOBJ *fn_1_1F8C0(M722_HOOKOBJ *obj)
{
    fn_1_2457C(&obj->model, fn_1_1F988);
    obj->vtbl = lbl_1_data_1290;
    fn_1_24E84(&obj->model, obj);
    return obj;
}

M722_HOOKOBJ *fn_1_1F914(M722_HOOKOBJ *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_1290;
        if (obj && obj) {
            fn_1_248FC(&obj->model, -1);
        }
        if (del > 0) {
            fn_1_1379C(obj);
        }
    }
    return obj;
}

void fn_1_1F988(HU3D_MODEL *model, Mtx *mtx)
{
    M722_HOOKOBJ *obj = model->hookData;
    ((void (*)(M722_HOOKOBJ *, Mtx *))obj->vtbl[3])(obj, mtx);
}

/* ---- texture helpers ---- */
void fn_1_1F9CC(GXTexObj *obj, void *image, u16 w, u16 h, GXTexFmt fmt, GXTexWrapMode wrapS, GXTexWrapMode wrapT, s32 mips, s32 aniso)
{
    GXBool mipmap = mips > 1;
    float maxLod;

    GXInitTexObj(obj, image, w, h, fmt, wrapS, wrapT, mipmap);
    if (mipmap) {
        maxLod = mips - 1;
        GXInitTexObjLOD(obj, GX_LIN_MIP_LIN, GX_LINEAR, 0.0f, maxLod, 0.0f, GX_FALSE, aniso != 0 ? GX_TRUE : GX_FALSE, aniso);
    } else {
        GXInitTexObjLOD(obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    }
}

void fn_1_1FB2C(GXTexObj *obj, GXTexMapID map)
{
    GXLoadTexObj(obj, map);
}

GXTexFmt fn_1_1FB5C(GXTexObj *obj)
{
    return GXGetTexObjFmt(obj);
}

void fn_1_1FB84(void) { }

s32 lbl_1_data_12A0 = 0;
u32 lbl_1_data_12A4 = 0;

#define M722_OBJ_INSERT(T, vec, pos, num, value, maxNum, clear)                \
    {                                                                          \
        T *end;                                                                \
        T *dst;                                                                \
        T *src;                                                                \
        T *v;                                                                  \
        u32 after;                                                             \
        if (num == 0) {                                                        \
            return;                                                            \
        }                                                                      \
        if (num > maxNum || vec->size > maxNum - num) {                        \
            fprintf(M722_STDERR, "vector::insert length error\n");             \
            fn_800F6464();                                                     \
        }                                                                      \
        if (vec->size + num <= vec->cap) {                                     \
            end = (T *)vec->data + vec->size;                                  \
            after = end - pos;                                                 \
            v = value;                                                         \
            if (num > after) {                                                 \
                dst = end;                                                     \
                for (; num > after; num--) {                                   \
                    M722_PLACE(T, dst, value);                                 \
                    dst++;                                                     \
                    vec->size++;                                               \
                }                                                              \
                for (src = pos; src < end; src++) {                            \
                    M722_PLACE(T, dst, src);                                   \
                    dst++;                                                     \
                    vec->size++;                                               \
                }                                                              \
            }                                                                  \
            else {                                                             \
                dst = end;                                                     \
                for (src = end - num; src < end; src++) {                      \
                    M722_PLACE(T, dst, src);                                   \
                    dst++;                                                     \
                    vec->size++;                                               \
                }                                                              \
                if (end - (after - num) <= v && v < end) {                     \
                    v += num;                                                  \
                }                                                              \
                dst = end;                                                     \
                src = pos + (after - num);                                     \
                while (src > pos) {                                            \
                    *--dst = *--src;                                           \
                }                                                              \
            }                                                                  \
            for (dst = pos; num != 0; num--) {                                 \
                *dst++ = *v;                                                   \
            }                                                                  \
        }                                                                      \
        else {                                                                 \
            M722_VECTOR tmp;                                                   \
            u32 newCap;                                                        \
            u32 need = vec->size + num;                                        \
            T *out;                                                            \
            newCap = vec->cap ? vec->cap : 1;                                  \
            while (need > newCap) {                                            \
                if (newCap < maxNum / 2) {                                     \
                    newCap *= 2;                                               \
                }                                                              \
                else {                                                         \
                    newCap = maxNum;                                           \
                }                                                              \
            }                                                                  \
            tmp.data = fn_1_1369C(newCap * sizeof(T));                         \
            if (tmp.data == NULL) {                                            \
                fprintf(M722_STDERR, "Memory allocation failure");             \
                fn_800F6464();                                                 \
            }                                                                  \
            tmp.cap = newCap;                                                  \
            tmp.size = 0;                                                      \
            out = tmp.data;                                                    \
            end = (T *)vec->data + vec->size;                                  \
            for (src = vec->data; src < pos; src++) {                          \
                M722_PLACE(T, out, src);                                       \
                out++;                                                         \
                tmp.size++;                                                    \
            }                                                                  \
            for (; num != 0; num--) {                                          \
                M722_PLACE(T, out, value);                                     \
                out++;                                                         \
                tmp.size++;                                                    \
            }                                                                  \
            for (src = pos; src < end; src++) {                                \
                M722_PLACE(T, out, src);                                       \
                out++;                                                         \
                tmp.size++;                                                    \
            }                                                                  \
            if (&tmp != vec) {                                                 \
                M722_VECTOR old = *vec;                                        \
                *vec = tmp;                                                    \
                tmp = old;                                                     \
            }                                                                  \
            clear(&tmp);                                                       \
            if (tmp.data) {                                                    \
                fn_1_1379C(tmp.data);                                          \
            }                                                                  \
        }                                                                      \
    }

/* Placement new of a copy (skipped for a null address). */
#define M722_PLACE(T, dst, src)  \
    {                            \
        T *p_ = (dst);           \
        if (p_) {                \
            *p_ = *(src);        \
        }                        \
    }

/* Display list cache: one buffer, carved into lists that are recorded once and replayed by key. */
M722_GXCACHE *fn_1_1FB88(M722_GXCACHE *cache, u32 size)
{
    M722_VECTOR *list;
    u8 *end;
    u8 *p;

    cache->base = fn_1_1371C(size);
    list = &cache->list;
    list->cap = 0;
    list->size = 0;
    list->data = NULL;
    cache->cur = cache->base;
    cache->remain = size;
    end = cache->cur + size;
    for (p = cache->cur; p != end; p++) {
        *p = lbl_1_data_12A0;
    }
    return cache;
}

/* from m735DLL/game:fn_1_3624 */
M722_VECTOR *fn_1_1FC2C(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_206AC(vec, 0);
        }
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

/* from m735DLL/game:fn_1_3684 */
M722_VECTOR *fn_1_1FC8C(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_206AC(vec, 0);
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

M722_GXCACHE *fn_1_1FCE4(M722_GXCACHE *cache, s16 del)
{
    if (cache) {
        if (&cache->list) {
            if (&cache->list) {
                fn_1_206AC(&cache->list, 0);
            }
        }
        if (cache) {
            fn_1_1379C(cache->base);
        }
        if (del > 0) {
            fn_1_1379C(cache);
        }
    }
    return cache;
}

/* Replays the list recorded under key, or starts recording a new one (TRUE: the caller draws it). */
BOOL fn_1_1FD64(M722_GXCACHE *cache, u32 key)
{
    M722_GXENTRY *it = cache->list.data;
    M722_GXENTRY *end = (M722_GXENTRY *)cache->list.data + cache->list.size;
    M722_GXLIST dl;
    M722_GXENTRY entry;

    for (; it != end; it++) {
        if (it->key == key) {
            fn_1_1FE5C(&it->dl);
            return FALSE;
        }
    }
    dl.buf = cache->cur;
    dl.size = lbl_1_data_12A4;
    entry.key = key;
    entry.dl = dl;
    fn_1_1FF60(&cache->list, (M722_GXENTRY *)cache->list.data + cache->list.size, 1, &entry);
    DCInvalidateRange(cache->cur, cache->remain);
    GXBeginDisplayList(cache->cur, cache->remain);
    GXResetWriteGatherPipe();
    return TRUE;
}

void fn_1_1FE5C(M722_GXLIST *dl)
{
    GXCallDisplayList(dl->buf, dl->size);
}

/* Ends the list being recorded, keeps it and draws it. */
void fn_1_1FE90(M722_GXCACHE *cache)
{
    u32 size = GXEndDisplayList();
    M722_GXLIST *dl = &((M722_GXENTRY *)cache->list.data + cache->list.size - 1)->dl;

    dl->size = size;
    cache->cur += size;
    cache->remain -= size;
    GXCallDisplayList(dl->buf, dl->size);
}

/* Owner of one heap block (the block is freed with it). */
void **fn_1_1FF0C(void **owner, s16 del)
{
    if (owner) {
        fn_1_1379C(*owner);
        if (del > 0) {
            fn_1_1379C(owner);
        }
    }
    return owner;
}

/* from m761DLL/game.c */
static inline void *M722_VecData(M722_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

/* from m735DLL/game.c */
static inline void M722_VecFree(M722_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_1379C(data);
}

/* vector<M722_GXENTRY>::insert(pos, num, value) */
void fn_1_1FF60(M722_VECTOR *vec, M722_GXENTRY *pos, u32 num, M722_GXENTRY *value)
{
    M722_OBJ_INSERT(M722_GXENTRY, vec, pos, num, value, 0x15555555, fn_1_20738);
}

/* from m761DLL/game:fn_1_777C */
M722_VECTOR *fn_1_206AC(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_20738(vec);
        if (M722_VecData(vec)) {
            M722_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

/* from m735DLL/game:fn_1_5B38 */
void fn_1_20738(M722_VECTOR *vec)
{
    HuVecF *begin = vec->data;
    HuVecF *p = begin + vec->size;
    HuVecF *q;

    while (p > begin) {
        p--;
        q = p;
    }
    vec->size = 0;
}

extern M722_TREE *lbl_1_bss_70; /* the camera hook manager; game.c owns it */
u8 lbl_1_bss_140;

/* from m735DLL/lib:fn_1_23398 */
void fn_1_20794(void)
{
    M722_TREE *mgr = fn_1_1369C(sizeof(M722_TREE));

    if (mgr) {
        mgr = fn_1_20EF0(mgr);
    }
}

/* from m735DLL/lib:fn_1_233DC */
void fn_1_207D8(void)
{
    fn_1_20FC8(lbl_1_bss_70, 1);
}

/* from m735DLL/lib:fn_1_23418 */
void fn_1_20814(s32 cam, s32 layer, void (*func)(s16 cam, s16 layer, void *data), void *data)
{
    M722_CAMHOOK *hook;

    Hu3DCameraLayerHookSet(1 << cam, layer, fn_1_20AFC);
    hook = fn_1_1369C(sizeof(M722_CAMHOOK));
    hook->func = func;
    hook->data = data;
    fn_1_208B0(lbl_1_bss_70, cam, layer, hook);
}

/* from m735DLL/lib:fn_1_234B4 */
void fn_1_208B0(M722_TREE *mgr, s32 cam, s32 layer, M722_CAMHOOK *hook)
{
    M722_TREENODE *it;
    M722_TREE *layers;
    M722_HOOKLIST *list;
    M722_HLNODE *end;
    M722_HLNODE *result;
    M722_TREEPAIR pair;
    M722_INSRESULT res;
    u8 comp;
    u8 alloc;

    fn_1_21478(&it, mgr, (u32 *)&cam);
    if (it == M722_TREE_END(mgr)) {
        layers = fn_1_1369C(sizeof(M722_TREE));
        if (layers) {
            layers = fn_1_22250(layers, &comp, &alloc);
        }
        pair.key = cam;
        pair.value = layers;
        fn_1_21AFC(&res, mgr, &pair);
    }
    else {
        layers = it->value;
    }
    fn_1_21584(&it, layers, (u32 *)&layer);
    if (it == M722_TREE_END(layers)) {
        list = fn_1_1369C(sizeof(M722_HOOKLIST));
        if (list) {
            list = fn_1_2134C(list);
        }
        pair.key = layer;
        pair.value = list;
        fn_1_220FC(&res, layers, &pair);
    }
    else {
        list = it->value;
    }
    end = &list->head;
    fn_1_211D8(&result, list, &end, &hook);
}

/* from m735DLL/lib:fn_1_23670 */
M722_HOOKLIST *fn_1_20A6C(M722_HOOKLIST *list, s16 del)
{
    M722_HLNODE *first;
    M722_HLNODE *last;
    M722_HLNODE *result;

    if (list) {
        if (list) {
            last = &list->head;
            first = list->head.next;
            fn_1_210FC(&result, list, &first, &last);
        }
        if (del > 0) {
            fn_1_1379C(list);
        }
    }
    return list;
}

/* from m735DLL/lib:fn_1_23700 */
void fn_1_20AFC(s16 layer)
{
    M722_TREE *mgr = lbl_1_bss_70;
    M722_TREENODE *it;
    M722_TREE *layers;
    M722_HOOKLIST *list;
    M722_HLNODE *node;
    M722_HLNODE *end;
    M722_CAMHOOK *hook;
    u32 key;

    key = Hu3DCameraNo;
    fn_1_21478(&it, mgr, &key);
    if (it == M722_TREE_END(mgr)) {
        return;
    }
    layers = it->value;
    key = layer;
    fn_1_21584(&it, layers, &key);
    if (it == M722_TREE_END(layers)) {
        return;
    }
    list = it->value;
    node = list->head.next;
    end = &list->head;
    while (node != end) {
        hook = ((M722_HOOKNODE *)node)->hook;
        hook->func(Hu3DCameraNo, layer, hook->data);
        node = node->next;
    }
}

/* from m735DLL/lib:fn_1_23870 */
void fn_1_20C6C(M722_TREE *mgr)
{
    M722_TREENODE *it = mgr->leftmost;
    M722_TREENODE *end = M722_TREE_END(mgr);
    M722_TREE *layers;

    while (it != end) {
        fn_1_20D50(it->value, 1 << it->key);
        layers = it->value;
        if (layers) {
            if (layers && layers->root) {
                fn_1_21C90(layers, layers->root);
            }
            fn_1_1379C(layers);
        }
        fn_1_19400(&it);
    }
}

/* from m735DLL/lib:fn_1_23954 */
void fn_1_20D50(M722_TREE *layers, s32 camBit)
{
    M722_TREENODE *it = layers->leftmost;
    M722_TREENODE *end = M722_TREE_END(layers);
    M722_HOOKLIST *list;
    M722_HLNODE *first;
    M722_HLNODE *last;
    M722_HLNODE *result;

    while (it != end) {
        fn_1_20E54(it->value);
        list = it->value;
        if (list) {
            if (list && list) {
                last = &list->head;
                first = list->head.next;
                fn_1_210FC(&result, list, &first, &last);
            }
            fn_1_1379C(list);
        }
        Hu3DCameraLayerHookReset(camBit, it->key);
        fn_1_19400(&it);
    }
}

/* from m735DLL/lib:fn_1_23A58 */
void fn_1_20E54(M722_HOOKLIST *list)
{
    M722_HLNODE *node = list->head.next;
    M722_HLNODE *end = &list->head;

    while (node != end) {
        fn_1_1379C(((M722_HOOKNODE *)node)->hook);
        node = node->next;
    }
}

/* from m735DLL/lib:fn_1_23AF4 */
M722_TREE *fn_1_20EF0(M722_TREE *mgr)
{
    u8 comp;
    u8 alloc;

    lbl_1_bss_70 = mgr;
    fn_1_21C50(mgr, &comp, &alloc);
    return mgr;
}

/* from m735DLL/lib:fn_1_23B48 */
M722_TREE *fn_1_20F44(M722_TREE *tree, s16 del)
{
    if (tree) {
        if (tree && tree->root) {
            fn_1_21690(tree, tree->root);
        }
        if (del > 0) {
            fn_1_1379C(tree);
        }
    }
    return tree;
}

/* from m735DLL/lib:fn_1_23BCC */
M722_TREE *fn_1_20FC8(M722_TREE *mgr, s16 del)
{
    if (mgr) {
        fn_1_20C6C(mgr);
        if (mgr && mgr && mgr->root) {
            fn_1_21690(mgr, mgr->root);
        }
        if (mgr) {
            lbl_1_bss_70 = NULL;
        }
        if (del > 0) {
            fn_1_1379C(mgr);
        }
    }
    return mgr;
}

/* from m735DLL/lib:fn_1_23C78 */
M722_HOOKLIST *fn_1_21074(M722_HOOKLIST *list, s16 del)
{
    M722_HLNODE *first;
    M722_HLNODE *last;
    M722_HLNODE *result;

    if (list) {
        last = &list->head;
        first = list->head.next;
        fn_1_210FC(&result, list, &first, &last);
        if (del > 0) {
            fn_1_1379C(list);
        }
    }
    return list;
}

/* from m735DLL/lib:fn_1_23D00 */
M722_HLNODE **fn_1_210FC(M722_HLNODE **result, M722_HOOKLIST *list, M722_HLNODE **first, M722_HLNODE **last)
{
    M722_HLNODE *tail;
    M722_HLNODE *head;
    M722_HLNODE *node;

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
        fn_1_1379C(node);
        list->size--;
    }
    *result = *last;
    return result;
}

/* from m735DLL/lib:fn_1_23DDC */
void fn_1_211D8(M722_HLNODE **result, M722_HOOKLIST *list, M722_HLNODE **pos, M722_CAMHOOK **hook)
{
    u8 alloc = lbl_1_bss_140;
    M722_HOOKNODE *hold = fn_1_1369C(sizeof(M722_HOOKNODE));
    M722_HOOKNODE *node;
    M722_HLNODE *at;

    if (hold == NULL) {
        fprintf(M722_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&hold->hook) {
        hold->hook = *hook;
    }
    /* the new node sits in a holder that frees it if the link step throws */
    node = hold;
    hold = NULL;
    at = *pos;
    at->prev->next = &node->link;
    node->link.prev = at->prev;
    at->prev = &node->link;
    node->link.next = at;
    list->size++;
    *result = &node->link;
    if (hold) {
        fn_1_1379C(hold);
    }
}

/* from m735DLL/lib:fn_1_23F50 */
M722_HOOKLIST *fn_1_2134C(M722_HOOKLIST *list)
{
    list->size = 0;
    list->head.next = &list->head;
    list->head.prev = &list->head;
    return list;
}

/* from m735DLL/lib:fn_1_23F84 */
M722_TREE *fn_1_21380(M722_TREE *tree, s16 del)
{
    if (tree) {
        if (tree->root) {
            fn_1_21C90(tree, tree->root);
        }
        if (del > 0) {
            fn_1_1379C(tree);
        }
    }
    return tree;
}

/* from m735DLL/lib:fn_1_24000 */
M722_TREE *fn_1_213FC(M722_TREE *tree, s16 del)
{
    if (tree) {
        if (tree->root) {
            fn_1_21690(tree, tree->root);
        }
        if (del > 0) {
            fn_1_1379C(tree);
        }
    }
    return tree;
}

/* from m735DLL/lib:fn_1_2407C */
void fn_1_21478(M722_TREENODE **result, M722_TREE *tree, u32 *key)
{
    M722_TREENODE *node = tree->root;
    M722_TREENODE *lower = M722_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M722_TREE_END(tree) || *key < lower->key) {
        *result = M722_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

/* from m735DLL/lib:fn_1_24188 */
void fn_1_21584(M722_TREENODE **result, M722_TREE *tree, u32 *key)
{
    M722_TREENODE *node = tree->root;
    M722_TREENODE *lower = M722_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M722_TREE_END(tree) || *key < lower->key) {
        *result = M722_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

/* from m735DLL/lib:fn_1_24294 */
void fn_1_21690(M722_TREE *tree, M722_TREENODE *node)
{
    if (node->left) {
        fn_1_21690(tree, node->left);
    }
    if (node->right) {
        fn_1_21690(tree, node->right);
    }
    fn_1_2268C(fn_1_21AF8(tree), &node->key);
    fn_1_22664(fn_1_21AF0(tree), node, 1);
}

/* from m735DLL/lib:fn_1_246F4 */
void *fn_1_21AF0(M722_TREE *tree)
{
    return &tree->root;
}

/* from m735DLL/lib:fn_1_246FC */
void *fn_1_21AF8(M722_TREE *tree)
{
    return tree;
}

/* from m735DLL/lib:fn_1_24700 */
void fn_1_21AFC(M722_INSRESULT *result, M722_TREE *map, M722_TREEPAIR *pair)
{
    M722_TREENODE *found = NULL;
    M722_TREENODE *parent = M722_TREE_END(map);
    M722_TREENODE *node = map->root;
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
        result->node = fn_1_22290(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

/* from m735DLL/lib:fn_1_24854 */
M722_TREE *fn_1_21C50(M722_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M722_TREE_END(tree);
    return tree;
}

/* from m735DLL/lib:fn_1_24894 */
void fn_1_21C90(M722_TREE *tree, M722_TREENODE *node)
{
    if (node->left) {
        fn_1_21C90(tree, node->left);
    }
    if (node->right) {
        fn_1_21C90(tree, node->right);
    }
    fn_1_226B8(fn_1_220F8(tree), &node->key);
    fn_1_22690(fn_1_220F0(tree), node, 1);
}

/* from m735DLL/lib:fn_1_24CF4 */
void *fn_1_220F0(M722_TREE *tree)
{
    return &tree->root;
}

/* from m735DLL/lib:fn_1_24CFC */
void *fn_1_220F8(M722_TREE *tree)
{
    return tree;
}

/* from m735DLL/lib:fn_1_24D00 */
void fn_1_220FC(M722_INSRESULT *result, M722_TREE *map, M722_TREEPAIR *pair)
{
    M722_TREENODE *found = NULL;
    M722_TREENODE *parent = M722_TREE_END(map);
    M722_TREENODE *node = map->root;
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
        result->node = fn_1_223F8(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

/* from m735DLL/lib:fn_1_24E54 */
M722_TREE *fn_1_22250(M722_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M722_TREE_END(tree);
    return tree;
}

/* from m735DLL/lib.c */
static inline M722_TREENODE *M722_HookTreeInsert(M722_TREE *tree, M722_TREENODE *parent, u8 left, u8 leftmost, M722_TREEPAIR *pair)
{
    M722_TREENODE *node;
    if (tree->size > (u32)-2) {
        fprintf(M722_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_1369C(sizeof(M722_TREENODE));
    if (node == NULL) {
        fprintf(M722_STDERR, "Memory allocation failure");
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
    fn_1_4AD4(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}

/* from m735DLL/lib:fn_1_24E94 */
M722_TREENODE *fn_1_22290(M722_TREE *tree, M722_TREENODE *parent, u8 left, u8 leftmost, M722_TREEPAIR *pair)
{
    return M722_HookTreeInsert(tree, parent, left, leftmost, pair);
}

/* from m735DLL/lib:fn_1_24FFC */
M722_TREENODE *fn_1_223F8(M722_TREE *tree, M722_TREENODE *parent, u8 left, u8 leftmost, M722_TREEPAIR *pair)
{
    return M722_HookTreeInsert(tree, parent, left, leftmost, pair);
}

/* from m735DLL/lib:fn_1_25164 */
M722_TREE *fn_1_22560(M722_TREE *mgr, s16 del)
{
    if (mgr) {
        lbl_1_bss_70 = NULL;
        if (del > 0) {
            fn_1_1379C(mgr);
        }
    }
    return mgr;
}

/* from m735DLL/lib:fn_1_251C0 */
M722_PTROWNER *fn_1_225BC(M722_PTROWNER *owner, s16 del)
{
    if (owner) {
        if (owner->ptr) {
            fn_1_1379C(owner->ptr);
        }
        if (del > 0) {
            fn_1_1379C(owner);
        }
    }
    return owner;
}

/* from m735DLL/lib:fn_1_25258 */
void fn_1_22654(void *alloc) { }

/* from m735DLL/lib:fn_1_2525C */
void fn_1_22658(void *alloc) { }

/* from m735DLL/lib:fn_1_25260 */
void fn_1_2265C(void *alloc) { }

/* from m735DLL/lib:fn_1_25264 */
void fn_1_22660(void *alloc) { }

/* from m735DLL/lib:fn_1_25268 */
void fn_1_22664(void *alloc, M722_TREENODE *node, s32 num)
{
    fn_1_1379C(node);
}

/* from m735DLL/lib:fn_1_25290 */
void fn_1_2268C(void *alloc, u32 *key) { }

/* from m735DLL/lib:fn_1_25294 */
void fn_1_22690(void *alloc, M722_TREENODE *node, s32 num)
{
    fn_1_1379C(node);
}

/* from m735DLL/lib:fn_1_252BC */
void fn_1_226B8(void *alloc, u32 *key) { }

void fn_1_226BC(M722_LINKNODE *node)
{
    node->next = node;
    node->prev = node;
}


M722_LINKNODE *fn_1_226C8(M722_LINKNODE *node, s16 del)
{
    if (node) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        if (del > 0) {
            fn_1_1379C(node);
        }
    }
    return node;
}

void fn_1_2272C(M722_LINKNODE *node)
{
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = node;
    node->prev = node;
}

/* Links node right after head. */
void fn_1_22750(M722_LINKNODE *node, M722_LINKNODE *head)
{
    node->prev = head;
    node->next = head->next;
    head->next->prev = node;
    head->next = node;
}

/* Links node right before head (the end of the list). */
void fn_1_22780(M722_LINKNODE *node, M722_LINKNODE *head)
{
    node->next = head;
    node->prev = head->prev;
    head->prev->next = node;
    head->prev = node;
}

/* Moves every node of src to the end of dst. */
void fn_1_227B0(M722_LINKNODE *src, M722_LINKNODE *dst)
{
    if (!(src->next == src && src->next == src->prev)) {
        M722_LINKNODE *first = src->next;
        M722_LINKNODE *last = src->prev;
        src->next = src;
        src->prev = src;
        first->prev = dst->prev;
        last->next = dst;
        dst->prev->next = first;
        dst->prev = last;
    }
}


/* list::sort(comp) */
void fn_1_22838(M722_LINKNODE *list, u8 (*comp)(M722_LINKNODE *, M722_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M722_LINKNODE *node;
        M722_LINKNODE *prev;
        list->prev->next = NULL;
        node = fn_1_228F0(comp, list->next);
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
M722_LINKNODE *fn_1_228F0(u8 (*comp)(M722_LINKNODE *, M722_LINKNODE *), M722_LINKNODE *list)
{
    M722_LINKNODE *second;
    if (list == NULL) {
        return NULL;
    }
    if (list->next == NULL) {
        return list;
    }
    second = fn_1_22F98(&list);
    list = fn_1_228F0(comp, list);
    second = fn_1_228F0(comp, second);
    return fn_1_22FEC(comp, list, second);
}

/* Splits the chain in half and returns the second half. */
M722_LINKNODE *fn_1_22F98(M722_LINKNODE **list)
{
    M722_LINKNODE *fast = *list;
    M722_LINKNODE *second;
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

M722_LINKNODE *fn_1_22FEC(u8 (*comp)(M722_LINKNODE *, M722_LINKNODE *), M722_LINKNODE *a, M722_LINKNODE *b)
{
    M722_LINKNODE head;
    M722_LINKNODE *tail = &head;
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

M722_MGCORE *lbl_1_bss_C;
u8 lbl_1_bss_154;
u8 lbl_1_bss_155;
s32 lbl_1_bss_14C;

void *lbl_1_data_1320[6] = { NULL, NULL, fn_1_2311C, NULL, fn_1_23BD0, NULL };


#define M722_GW_MGNO (*(u16 *)((u8 *)&GwSystem + 0x40))

M722_MGCORE *fn_1_23098(M722_MGCORE *core)
{
    s32 i;
    lbl_1_bss_C = core;
    core->vtbl = lbl_1_data_1320;
    core->timer = 0;
    core->retVal = 1;
    fn_1_2D948();
    for (i = 0; i < 8; i++) {
        core->players[i] = -1;
    }
    return core;
}

/* On a minigame that is not a 1-player one, the players listed as winners get unk32 = 10. */
M722_MGCORE *fn_1_2311C(M722_MGCORE *core, s16 del)
{
    if (core) {
        core->vtbl = lbl_1_data_1320;
        if (MgDataTbl[M722_GW_MGNO].type != 3) {
            M722_MGCORE *cur = lbl_1_bss_C;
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
            fn_1_1379C(core);
        }
    }
    return core;
}

void fn_1_23224(M722_MGCORE *core, s32 objMax, s32 prio)
{
    OMOBJMAN *objman = omInitObjMan(objMax, prio);
    omGameSysInit(objman);
    ((void (*)(M722_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_23324);
}

void fn_1_232A8(M722_MGCORE *core)
{
    OMOBJMAN *objman = MgActorObjectSetup();
    ((void (*)(M722_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_23324);
}

/* Leave the music playing on exit. */
void fn_1_23310(void)
{
    lbl_1_bss_155 = 1;
}

void fn_1_23324(OMOBJ *obj)
{
    if (omSysExitReq && !WipeCheckEnd()) {
        fn_1_239E0();
        if (!lbl_1_bss_155) {
            HuAudFadeOut(1000);
        }
        obj->objFunc = fn_1_23434;
    }
    else {
        fn_1_233C8(lbl_1_bss_C);
    }
}

static inline u8 M722_CoreUpdate(M722_MGCORE *core)
{
    u8 done;
    ((void (*)(M722_MGCORE *))core->vtbl[4])(core);
    done = FALSE;
    if (core->timer > 0 && --core->timer == 0) {
        done = TRUE;
    }
    return done;
}

u8 fn_1_233C8(M722_MGCORE *core)
{
    return M722_CoreUpdate(core);
}

void fn_1_23434(OMOBJ *obj)
{
    M722_MGCORE *core = lbl_1_bss_C;
    if (WipeCheckEnd()) {
        M722_CoreUpdate(core);
    }
    else {
        s32 ret;
        ((void (*)(M722_MGCORE *))core->vtbl[5])(core);
        if (core) {
            ((void *(*)(M722_MGCORE *, s16))core->vtbl[2])(core, 1);
        }
        CharModelKill(-1);
        if (!lbl_1_bss_154) {
            ret = 1;
        }
        else {
            ret = core->retVal;
        }
        omOvlReturnEx(ret, 1);
    }
}

/* Adds a winner. */
void fn_1_23530(s32 player)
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

BOOL fn_1_235A4(s32 player)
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

void fn_1_23618(void)
{
    M722_MGCORE *core = lbl_1_bss_C;
    core->gmesId = GMesCreate(2, 0);
}

void fn_1_23678(void)
{
    M722_MGCORE *core = lbl_1_bss_C;
    core->gmesId = GMesCreate(2, 1);
}

BOOL fn_1_236D8(void)
{
    M722_MGCORE *core = lbl_1_bss_C;
    BOOL done = FALSE;
    if (!GMesStatGet(-1) && core->timer == 0) {
        done = TRUE;
    }
    return done;
}

/* Shows the winners, sorted by team then by player. */
void fn_1_23754(void)
{
    M722_MGCORE *core = lbl_1_bss_C;
    s32 *players;
    s32 num;
    s32 i;
    s32 j;
    s32 charNo[8];
    core->timer = lbl_1_bss_14C;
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

void fn_1_23934(s32 mes)
{
    if (!_CheckFlag(0x10010)) {
        M722_MGCORE *core = lbl_1_bss_C;
        core->gmesId = GMesCreate(14, mes);
        HuAudJinglePlay(0x67);
    }
}

void fn_1_239B4(void)
{
    WipeCreate(1, 5, 60);
}

void fn_1_239E0(void)
{
    WipeCreate(2, 0, 60);
}

void fn_1_23A0C(void)
{
    lbl_1_bss_154 = 1;
    omSysExitReq = 1;
}

void fn_1_23A30(void) { }

/* Fades out to black and waits on the thread. */
void fn_1_23A34(M722_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0, 60);
    while (WipeCheckEnd()) {
        fn_1_2DB1C(thread, 0);
    }
}

void fn_1_23A94(M722_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(1, 5, 60);
    while (WipeCheckEnd()) {
        fn_1_2DB1C(thread, 0);
    }
}

void *fn_1_23AF4(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_C = NULL;
        if (del > 0) {
            fn_1_1379C(obj);
        }
    }
    return obj;
}


s32 lbl_1_bss_148;
s32 lbl_1_bss_150;

void fn_1_23B50(void)
{
    lbl_1_bss_148 = fn_1_F4(2);
    lbl_1_bss_14C = fn_1_E0(3.5);
    lbl_1_bss_150 = fn_1_E0(3.5);
}

void fn_1_23BD0(M722_MGCORE *core) { }

/* ---- textures built from an ANIMDATA's bitmaps (one bitmap per mip level) ---- */
/* Empty iterator-tag objects of the byte vector's range insert. */
u8 lbl_1_bss_198;
u8 lbl_1_bss_199;
u8 lbl_1_bss_19A;
u8 lbl_1_bss_19B;

/* ANIM_BMP_* format to GXTexFmt, -1 for the palette formats. */

/* Copies every bitmap of anim into buf as the levels of one mipmapped texture. */

/* vector<u8>::insert(pos, first, last) */

/* vector<u8>::reserve(num) */

u8 lbl_1_bss_158;
u8 lbl_1_bss_159;

/* Applies the global model attributes (no shadow, no fog) to a new model. */
static inline void M722_ModelAttrInit(M722_MODEL *model)
{
    if (lbl_1_bss_158) {
        fn_1_24944(model, 0x4000);
    }
    if (lbl_1_bss_159) {
        fn_1_24944(model, 0x40000040);
        fn_1_24944(model, 0x40000001);
    }
}

#define M722_DEG2ANG 182.04444444444445
#define M722_ANG2DEG 0.0054931640625

/* from m741DLL/lib.c */
static inline float M722_AngToDeg(s32 ang)
{
    return M722_ANG2DEG * ang;
}

/* from m741DLL/lib.c */
static inline s32 M722_AngWrap(s32 ang)
{
    return (s32)(u16)(ang - 0x8000) - 0x8000;
}

/* from m741DLL/lib.c */
static inline s32 M722_DegToAng(float rad)
{
    return (s32)(M722_DEG2ANG * rad);
}

/* from m741DLL/lib:fn_1_1EE98 */
float fn_1_23BD4(float a, float b)
{
    s32 angA = M722_DegToAng(a);
    s32 angB = M722_DegToAng(b);
    s32 diff = M722_AngWrap(angA - angB);
    return M722_AngToDeg(diff);
}

/* from m741DLL/lib:fn_1_1EF50 */
float fn_1_23C8C(float a, float b, float max)
{
    s32 angA = M722_DegToAng(a);
    s32 angB = M722_DegToAng(b);
    float diff = M722_AngToDeg(M722_AngWrap(angA - angB));
    float out;
    if (diff < -max) {
        out = -max;
    }
    else if (diff > max) {
        out = max;
    }
    else {
        out = diff;
    }
    return out;
}

/* from m749DLL/lib:fn_1_211E4 */
void fn_1_23DF0(HuVecF *out, M722_QUAT *q, s32 axis)
{
    float x = q->x;
    float y = q->y;
    float z = q->z;
    float w = q->w;
    u8 neg = (u32)axis >> 31;
    s32 c;
    double ox;
    double oy;
    double oz;

    if (neg) {
        c = -axis;
    } else {
        c = axis;
    }
    switch (c) {
        case 'X':
        case 'x':
            ox = w * w + x * x - y * y - z * z;
            oy = 2.0 * (x * y + w * z);
            oz = 2.0 * (x * z - w * y);
            break;
        case 'Y':
        case 'y':
            ox = 2.0 * (x * y - w * z);
            oy = y * y + (w * w - x * x) - z * z;
            oz = 2.0 * (y * z + w * x);
            break;
        case 'Z':
        case 'z':
            ox = 2.0 * (x * z + w * y);
            oy = 2.0 * (y * z - w * x);
            oz = z * z + (w * w - x * x - y * y);
            break;
        default:
            return;
    }
    if (neg) {
        ox = -ox;
        oy = -oy;
        oz = -oz;
    }
    out->x = ox;
    out->y = oy;
    out->z = oz;
}

extern int __float_nan[];
extern int __float_huge[];

/* from m781DLL/lib:fn_1_1E99C */
void fn_1_24024(M722_QUAT *q, HuVecF *from, HuVecF *to)
{
    HuVecF axis;
    HuVecF b;
    HuVecF a;
    float dot;
    double s;
    double inv;

    PSVECNormalize(from, &a);
    PSVECNormalize(to, &b);
    dot = PSVECDotProduct(&a, &b);
    if (2.0 + 2.0 * dot > 0.0) {
        double guess = __frsqrte(2.0 + 2.0 * dot);
        guess = 0.5 * guess * (3.0 - guess * guess * (2.0 + 2.0 * dot));
        guess = 0.5 * guess * (3.0 - guess * guess * (2.0 + 2.0 * dot));
        guess = 0.5 * guess * (3.0 - guess * guess * (2.0 + 2.0 * dot));
        guess = 0.5 * guess * (3.0 - guess * guess * (2.0 + 2.0 * dot));
        s = (2.0 + 2.0 * dot) * guess;
    }
    else if (0.0 == 2.0 + 2.0 * dot) {
        s = 0.0;
    }
    else if (2.0 + 2.0 * dot != 0.0) {
        s = *(float *)__float_nan;
    }
    else {
        s = *(float *)__float_huge;
    }
    q->w = s * 0.5;
    inv = 1.0 / s;
    PSVECCrossProduct(&a, &b, &axis);
    q->x = axis.x * inv;
    q->y = axis.y * inv;
    q->z = axis.z * inv;
}

void fn_1_24380(M722_MODEL *model)
{
    M722_ModelAttrInit(model);
}

M722_MODEL *fn_1_243FC(M722_MODEL *model, void *data)
{
    model->id = Hu3DModelCreate(data);
    M722_ModelAttrInit(model);
    return model;
}


M722_MODEL *fn_1_24498(M722_MODEL *model, u32 dataNum)
{
    model->id = -1;
    fn_1_244DC(model, dataNum);
    return model;
}

void fn_1_244DC(M722_MODEL *model, u32 dataNum)
{
    fn_1_248FC(model, Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, 2)));
    M722_ModelAttrInit(model);
}

M722_MODEL *fn_1_2457C(M722_MODEL *model, HU3D_MODEL_HOOK func)
{
    model->id = Hu3DHookFuncCreate(func);
    M722_ModelAttrInit(model);
    return model;
}

/* Character model flag by model type. */
s32 fn_1_24618(s32 type)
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

M722_MODEL *fn_1_24684(M722_MODEL *model, s32 charNo, s32 type)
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
    M722_ModelAttrInit(model);
    return model;
}

M722_MODEL *fn_1_24798(M722_MODEL *model, M722_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M722_ModelAttrInit(model);
    return model;
}

M722_MODEL *fn_1_24848(M722_MODEL *model, M722_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M722_ModelAttrInit(model);
    return model;
}

void fn_1_248FC(M722_MODEL *model, s16 id)
{
    if (model->id >= 0) {
        Hu3DModelKill(model->id);
    }
    model->id = id;
}

void fn_1_24944(M722_MODEL *model, u32 attr)
{
    Hu3DModelAttrSet(model->id, attr);
}

void fn_1_2497C(M722_MODEL *model, u32 attr)
{
    Hu3DModelAttrReset(model->id, attr);
}

u32 fn_1_249B4(M722_MODEL *model)
{
    return Hu3DModelAttrGet(model->id);
}

void fn_1_249E8(M722_MODEL *model, M722_XFORMOBJ *obj)
{
    s16 id = model->id;
    Hu3DModelPosSet(id, obj->pos.x, obj->pos.y, obj->pos.z);
    Hu3DModelRotSet(id, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(id, obj->scale.x, obj->scale.y, obj->scale.z);
}

void fn_1_24A64(M722_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosSet(model->id, pos->x, pos->y, pos->z);
}

void fn_1_24AAC(M722_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosGet(model->id, pos);
}

void fn_1_24AF4(M722_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotSet(model->id, rot->x, rot->y, rot->z);
}

void fn_1_24B3C(M722_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotGet(model->id, rot);
}

void fn_1_24B84(M722_MODEL *model, float rotY)
{
    Hu3DModelRotSet(model->id, 0.0f, rotY, 0.0f);
}

float fn_1_24BD4(M722_MODEL *model)
{
    HuVecF rot;
    Hu3DModelRotGet(model->id, &rot);
    return rot.y;
}

void fn_1_24C10(M722_MODEL *model, HuVecF *scale)
{
    Hu3DModelScaleSet(model->id, scale->x, scale->y, scale->z);
}

void fn_1_24C58(M722_MODEL *model, float scale)
{
    Hu3DModelScaleSet(model->id, scale, scale, scale);
}

void fn_1_24CA0(M722_MODEL *model, float tpLvl)
{
    Hu3DModelTPLvlSet(model->id, tpLvl);
}

void fn_1_24CD8(M722_MODEL *model, s16 layer)
{
    Hu3DModelLayerSet(model->id, layer);
}

void fn_1_24D10(M722_MODEL *model, u16 camBit)
{
    Hu3DModelCameraSet(model->id, camBit);
}

u8 fn_1_24D48(M722_MODEL *model, u16 camBit)
{
    return Hu3DModelCameraInfoSet(model->id, camBit) != 0;
}

s16 fn_1_24D94(M722_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color)
{
    s16 lightId = Hu3DModelLightIdGet(model->id, objName);
    return Hu3DGLightParamGet(lightId, pos, dir, color);
}

/* Returns the number of lights the model has. */
s32 fn_1_24DFC(M722_MODEL *model, u8 dynamic)
{
    return Hu3DModelLightInfoSet(model->id, !dynamic);
}

void fn_1_24E40(M722_MODEL *model, HuVecF *amb)
{
    HU3D_MODEL *data = &Hu3DData[model->id];
    data->ambR = amb->x;
    data->ambG = amb->y;
    data->ambB = amb->z;
}

void fn_1_24E84(M722_MODEL *model, void *hookData)
{
    Hu3DData[model->id].hookData = hookData;
}

MtxPtr fn_1_24EA4(M722_MODEL *model)
{
    return Hu3DData[model->id].mtx;
}

void fn_1_24EC4(M722_MODEL *model, Mtx mtx)
{
    MtxPtr src = Hu3DData[model->id].mtx;
    PSMTXCopy(mtx, src);
}

void fn_1_24F2C(M722_MODEL *model, char *objName, Mtx mtx)
{
    Hu3DModelObjMtxGet(model->id, objName, mtx);
}

HSF_OBJECT *fn_1_24F70(M722_MODEL *model, char *objName)
{
    return Hu3DModelObjPtrGet(model->id, objName);
}

static inline void M722_ModelObjNames(M722_MODEL *model, M722_VECTOR *out)
{
    out->size = 0;
    if (model->id >= 0) {
        HSF_DATA *hsf = Hu3DData[model->id].hsf;
        HSF_OBJECT *obj = hsf->object;
        s32 i;
        for (i = 0; i < hsf->objectNum; i++, obj++) {
            fn_1_785C(out, (u32 *)out->data + out->size, 1, (u32 *)obj);
        }
    }
}

/* Lists the names of the model's objects. */
void fn_1_24FBC(M722_MODEL *model, M722_VECTOR *out)
{
    M722_ModelObjNames(model, out);
}


/* Lists the names of the model's objects but one. */
void fn_1_25068(M722_MODEL *model, M722_VECTOR *out, char *exclude)
{
    M722_VECTOR names;
    names.cap = 0;
    names.size = 0;
    names.data = NULL;
    fn_1_15660(&names, 1, &exclude);
    fn_1_25220(model, out, &names);
    if (names.data) {
        fn_1_1379C(names.data);
    }
}

M722_VECTOR *fn_1_25100(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1379C(vec->data);
        }
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

M722_VECTOR *fn_1_25194(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1379C(vec->data);
        }
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}


/* Lists the names of the model's objects that are not in exclude. */
void fn_1_25220(M722_MODEL *model, M722_VECTOR *out, M722_VECTOR *exclude)
{
    u32 i;
    M722_ModelObjNames(model, out);
    if (out->size && exclude->size) {
        for (i = 0; i < exclude->size; i++) {
            char **it;
            for (it = out->data; it != (char **)out->data + out->size; it++) {
                if (strcmp(((char **)exclude->data)[i], *it) == 0) {
                    it = fn_1_25FA8(out, it) - 1;
                }
            }
        }
    }
}

void fn_1_2539C(M722_MODEL *model)
{
    Hu3DModelShadowSet(model->id);
}

#define M722_OBJ_SCALE(obj) ((HuVecF *)((u8 *)(obj) + 0x34))

void fn_1_253CC(M722_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData |= 0x400;
}

void fn_1_25430(M722_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x400;
}

void fn_1_25494(M722_MODEL *model)
{
    Hu3DModelShadowReset(model->id);
}


void fn_1_254C4(M722_MODEL *model)
{
    Hu3DModelShadowMapSet(model->id);
}

void fn_1_254F4(M722_MODEL *model, char *objName)
{
    Hu3DModelShadowMapObjSet(model->id, objName);
}

void fn_1_2552C(M722_MODEL *model)
{
    Hu3DModelShadowMapReset(model->id);
}

void fn_1_2555C(M722_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x8;
}

void fn_1_255C0(M722_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags |= 0x400;
}

void fn_1_25620(M722_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags &= ~0x400;
}

/* Hides an object (flag 0x400 and scale 0). */
void fn_1_25680(M722_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags |= 0x400;
    scale = M722_OBJ_SCALE(obj);
    scale->x = 0.0f;
    scale->y = 0.0f;
    scale->z = 0.0f;
}

void fn_1_25714(M722_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags &= ~0x400;
    scale = M722_OBJ_SCALE(obj);
    scale->x = 1.0f;
    scale->y = 1.0f;
    scale->z = 1.0f;
}

HuVecF *fn_1_257A8(M722_MODEL *model, char *objName, HuVecF *pos)
{
    Hu3DModelObjPosGet(model->id, objName, pos);
    return pos;
}

void fn_1_257F8(M722_MODEL *model, float time)
{
    Hu3DMotionTimeSet(model->id, time);
}

void fn_1_25830(M722_MODEL *model, float time)
{
    Hu3DMotionOverlayTimeSet(model->id, time);
}

void fn_1_25868(M722_MODEL *model, float time)
{
    Hu3DMotionShapeTimeSet(model->id, time);
}

void fn_1_258A0(M722_MODEL *model, float start, float end)
{
    if (Hu3DMotionShiftIDGet(model->id) < 0) {
        Hu3DMotionStartEndSet(model->id, start, end);
    }
    else {
        Hu3DMotionShiftStartEndSet(model->id, start, end);
    }
}

float fn_1_25918(M722_MODEL *model)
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

float fn_1_2599C(M722_MODEL *model)
{
    return Hu3DMotionOverlayTimeGet(model->id);
}

float fn_1_259D0(M722_MODEL *model)
{
    return Hu3DMotionShapeTimeGet(model->id);
}

float fn_1_25A04(M722_MODEL *model)
{
    return Hu3DMotionMaxTimeGet(model->id);
}

float fn_1_25A38(M722_MODEL *model)
{
    return Hu3DMotionOverlayMaxTimeGet(model->id);
}

float fn_1_25A6C(M722_MODEL *model)
{
    return Hu3DMotionShapeMaxTimeGet(model->id);
}

/* Motion speed, in frames per frame or (perSecond) frames per second. */
void fn_1_25AA0(M722_MODEL *model, float speed, u8 perSecond)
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

void fn_1_25BA8(M722_MODEL *model, float speed, u8 perSecond)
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

BOOL fn_1_25C48(M722_MODEL *model)
{
    BOOL end = FALSE;
    if (Hu3DMotionShiftIDGet(model->id) < 0 && Hu3DMotionEndCheck(model->id)) {
        end = TRUE;
    }
    return end;
}

/* Shape motion end check (a looping shape motion never ends). */
u8 fn_1_25CB0(M722_MODEL *model)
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

u8 fn_1_25DD8(M722_MODEL *model)
{
    return Hu3DMotionOverlayEndCheck(model->id) != 0;
}

void fn_1_25E1C(M722_MODEL *model)
{
    Hu3DMotionCalc(model->id);
}

void fn_1_25E4C(M722_MODEL *model)
{
    Hu3DMotionOverlayReset(model->id);
}

void fn_1_25E7C(M722_MODEL *model, char *objName, u32 attr)
{
    Hu3DMotionNoMotSet(model->id, objName, attr);
}

void fn_1_25EBC(M722_MODEL *model, char *objName, s16 hookId)
{
    Hu3DModelHookSet(model->id, objName, hookId);
}

void fn_1_25EFC(M722_MODEL *model)
{
    Hu3DModelHookReset(model->id);
}

/* Moves model id to an object's position on this model. */
void fn_1_25F2C(M722_MODEL *model, char *objName, s16 id)
{
    HuVecF pos;
    Hu3DModelObjPosGet(model->id, objName, &pos);
    Hu3DModelPosSet(id, pos.x, pos.y, pos.z);
}

void fn_1_25F80(void)
{
    lbl_1_bss_158 = 1;
}

void fn_1_25F94(void)
{
    lbl_1_bss_159 = 1;
}


/* from m741DLL/lib:fn_1_20CDC */
char **fn_1_25FA8(M722_VECTOR *vec, char **pos)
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

/* ---- a model with its own loaded motions (M722_MOTMODEL) ---- */
M722_MOTMODEL *fn_1_26038(M722_MOTMODEL *mm, u32 dataNum)
{
    fn_1_24498(&mm->model, dataNum);
    mm->mots.cap = 0;
    mm->mots.size = 0;
    mm->mots.data = NULL;
    return mm;
}

M722_VECTOR *fn_1_260A4(M722_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        if (vec != NULL) {
            fn_1_26F4C(vec, 0);
        }
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

M722_VECTOR *fn_1_26104(M722_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        fn_1_26F4C(vec, 0);
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

M722_MOTMODEL *fn_1_2615C(M722_MOTMODEL *mm, M722_MODEL *src)
{
    fn_1_24848(&mm->model, src);
    mm->mots.cap = 0;
    mm->mots.size = 0;
    mm->mots.data = NULL;
    return mm;
}

M722_MOTMODEL *fn_1_261C8(M722_MOTMODEL *mm, s16 del)
{
    if (mm != NULL) {
        if (&mm->mots != NULL) {
            fn_1_26F4C(&mm->mots, 0);
        }
        if (mm != NULL) {
            fn_1_248FC(&mm->model, -1);
        }
        if (del > 0) {
            fn_1_1379C(mm);
        }
    }
    return mm;
}

/* Loads a joint motion for the model and remembers it. */
void fn_1_26254(M722_MOTMODEL *mm, u32 dataNum)
{
    void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
    s16 motId = Hu3DJointMotion(mm->model.id, data);
    M722_MOTENT ent;
    ent.dataNum = dataNum;
    ent.motId = motId;
    fn_1_26914(&mm->mots, (M722_MOTENT *)mm->mots.data + mm->mots.size, 1, &ent);
}

void fn_1_262F0(M722_MOTMODEL *mm, u32 *list, s32 num)
{
    u32 *end = list + num;
    u32 *p;
    for (p = list; p != end; p++) {
        u32 dataNum = *p;
        void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
        s16 motId = Hu3DJointMotion(mm->model.id, data);
        M722_MOTENT ent;
        ent.dataNum = dataNum;
        ent.motId = motId;
        fn_1_26914(&mm->mots, (M722_MOTENT *)mm->mots.data + mm->mots.size, 1, &ent);
    }
}

/* Plays the motion (loading it first if needed) unless it is already playing. */
void fn_1_263B4(M722_MOTMODEL *mm, u32 dataNum, u32 attr)
{
    s16 cur = Hu3DMotionEndCheck(mm->model.id) ? -1 : Hu3DMotionIDGet(mm->model.id);
    s16 motId = fn_1_26798(mm, dataNum);
    if (motId != cur) {
        u32 set;
        u32 reset;
        Hu3DMotionSet(mm->model.id, motId);
        Hu3DMotionSpeedSet(mm->model.id, 1.0f);
        set = attr & (HU3D_MOTATTR | 7);
        reset = (~attr & (HU3D_MOTATTR | 7)) | HU3D_MOTATTR;
        fn_1_2497C(&mm->model, reset);
        fn_1_24944(&mm->model, set);
    }
}

/* Blends into the motion unless it is already playing or being blended to. */
void fn_1_264A8(M722_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr)
{
    s16 cur = Hu3DMotionEndCheck(mm->model.id) ? -1 : Hu3DMotionIDGet(mm->model.id);
    s16 shift = Hu3DMotionShiftIDGet(mm->model.id);
    s16 target = shift > 0 ? shift : cur;
    s16 motId = fn_1_26798(mm, dataNum);
    if (motId != target) {
        fn_1_24944(&mm->model, HU3D_MOTATTR | 2);
        Hu3DMotionShiftSet(mm->model.id, motId, end, start, attr);
        Hu3DMotionShiftSpeedSet(mm->model.id, 1.0f);
    }
}

void fn_1_265BC(M722_MOTMODEL *mm, u32 dataNum)
{
    Hu3DMotionOverlaySet(mm->model.id, fn_1_26798(mm, dataNum));
    Hu3DMotionOverlaySpeedSet(mm->model.id, 1.0f);
}

void fn_1_26634(M722_MOTMODEL *mm, u32 dataNum, u32 attr)
{
    Hu3DMotionShapeSet(mm->model.id, fn_1_26798(mm, dataNum));
    Hu3DMotionShapeSpeedSet(mm->model.id, 1.0f);
    fn_1_2497C(&mm->model, HU3D_MOTATTR | 0x1C0);
    fn_1_24944(&mm->model, attr & (HU3D_MOTATTR | 0x1C0));
    if ((attr & ~HU3D_MOTATTR) & (HU3D_MOTATTR | 0x100)) {
        fn_1_25868(&mm->model, fn_1_25A6C(&mm->model));
    }
}

void fn_1_26704(M722_MOTMODEL *mm, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_26798(mm, dataNum), attr);
}

u8 fn_1_26740(M722_MOTMODEL *mm)
{
    return Hu3DMotionShiftIDGet(mm->model.id) < 0;
}

/* find_if predicate: the entry for this data number. */
u8 fn_1_26784(M722_MOTENT *ent, u32 dataNum)
{
    return ent->dataNum == dataNum;
}

/* The motion id for a data number, loading the motion the first time. */
s16 fn_1_26798(M722_MOTMODEL *mm, u32 dataNum)
{
    M722_MOTENT *ent = mm->mots.data;
    M722_MOTENT *end = (M722_MOTENT *)mm->mots.data + mm->mots.size;
    u8 (*pred)(M722_MOTENT *, u32) = fn_1_26784;

    while (ent != end && !pred(ent, dataNum)) {
        ent++;
    }
    if (ent == end) {
        void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
        M722_MOTENT newEnt;
        newEnt.dataNum = dataNum;
        newEnt.motId = Hu3DJointMotion(mm->model.id, data);
        fn_1_26914(&mm->mots, (M722_MOTENT *)mm->mots.data + mm->mots.size, 1, &newEnt);
        return ((M722_MOTENT *)mm->mots.data)[mm->mots.size - 1].motId;
    }
    return ent->motId;
}

/* vector<M722_MOTENT>::insert(pos, num, value) */
void fn_1_26914(M722_VECTOR *vec, M722_MOTENT *pos, u32 num, M722_MOTENT *value)
{
    M722_VectorInsert(vec, pos, num, value, sizeof(M722_MOTENT), 0x1FFFFFFF);
}

M722_VECTOR *fn_1_26F4C(M722_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        fn_1_26FD8(vec);
        if (vec->data != NULL) {
            fn_1_1379C(vec->data);
        }
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

void fn_1_26FD8(M722_VECTOR *vec)
{
    vec->size = 0;
}

/* vector<char *>::erase */

/* ---- mt19937.cpp ---- */

static const u32 lbl_1_rodata_C88[2] = { 0, 0x9908B0DF };

/* from m727DLL/game.c */
static inline M722_TREENODE **M722_TreeRootRef(M722_TREENODE **p)
{
    return p;
}
#define M722_TreeRoot(tree) (*M722_TreeRootRef(&(tree)->root))

/* Model object matrix tracker: keeps the matrix of one object of a model and, for each
   matrix registered with it, the offset that carries the object's matrix onto it. */
M722_OBJMTX *fn_1_27034(M722_OBJMTX *obj, s16 model, char *name)
{
    u8 comp;
    u8 alloc;
    u8 salloc;

    obj->model = model;
    fn_1_27F84(&obj->name, name, &salloc);
    fn_1_27D00(&obj->mtxs, &comp, &alloc);
    return obj;
}

/* from m727DLL/game:fn_1_2890 */
M722_TREE *fn_1_2709C(M722_TREE *tree, s16 del)
{
    if (tree) {
        if (tree && M722_TreeRoot(tree)) {
            fn_1_2760C(tree, M722_TreeRoot(tree));
        }
        if (del > 0) {
            fn_1_1379C(tree);
        }
    }
    return tree;
}

M722_OBJMTX *fn_1_27120(M722_OBJMTX *obj, s16 del)
{
    M722_TREENODE *it;
    M722_TREENODE *end;

    if (obj) {
        it = obj->mtxs.leftmost;
        end = M722_TREE_END(&obj->mtxs);
        for (; it != end; fn_1_19400(&it)) {
            fn_1_1379C(((M722_TREEPAIR *)&it->key)->value);
        }
        if (&obj->mtxs) {
            if (&obj->mtxs && M722_TreeRoot(&obj->mtxs)) {
                fn_1_2760C(&obj->mtxs, M722_TreeRoot(&obj->mtxs));
            }
        }
        fn_1_27EA8(&obj->name, -1);
        if (del > 0) {
            fn_1_1379C(obj);
        }
    }
    return obj;
}

/* Registers dst: its offset from the object's matrix is kept so it can follow the object. */
void fn_1_27214(M722_OBJMTX *obj, Mtx *dst)
{
    Mtx *rel = fn_1_1369C(sizeof(Mtx));
    M722_TREEPAIR pair;
    M722_INSRESULT result;

    pair.key = (u32)dst;
    pair.value = rel;
    fn_1_27BB4(&result, &obj->mtxs, &pair);
    PSMTXInverse(obj->mtx, *rel);
    PSMTXConcat(*rel, *dst, *rel);
}

/* Unregisters dst, leaving it at the object's matrix times its offset. */
void fn_1_272A0(M722_OBJMTX *obj, Mtx *dst)
{
    M722_TREENODE *end = M722_TREE_END(&obj->mtxs);
    M722_TREENODE *it;
    M722_TREENODE *pos;

    fn_1_27508(&it, &obj->mtxs, (u32 *)&dst);
    if (it != end) {
        PSMTXConcat(obj->mtx, *(Mtx *)((M722_TREEPAIR *)&it->key)->value, *dst);
        pos = it;
        fn_1_27A78(&obj->mtxs, &pos);
    }
}

/* Reads the object's matrix from the model and its position from the matrix. */
void fn_1_27350(M722_OBJMTX *obj)
{
    Hu3DModelObjMtxGet(obj->model, M722_StrData(&obj->name), obj->mtx);
    obj->pos.x = obj->mtx[0][3];
    obj->pos.y = obj->mtx[1][3];
    obj->pos.z = obj->mtx[2][3];
}

/* As fn_1_27350, then moves every registered matrix with the object. */
void fn_1_273B8(M722_OBJMTX *obj)
{
    M722_TREENODE *it;
    M722_TREENODE *end;

    Hu3DModelObjMtxGet(obj->model, M722_StrData(&obj->name), obj->mtx);
    obj->pos.x = obj->mtx[0][3];
    obj->pos.y = obj->mtx[1][3];
    obj->pos.z = obj->mtx[2][3];
    it = obj->mtxs.leftmost;
    end = M722_TREE_END(&obj->mtxs);
    for (; it != end; fn_1_19400(&it)) {
        PSMTXConcat(obj->mtx, *(Mtx *)((M722_TREEPAIR *)&it->key)->value, *(Mtx *)((M722_TREEPAIR *)&it->key)->key);
    }
}

/* from m727DLL/game:fn_1_2914 */
M722_TREE *fn_1_2748C(M722_TREE *tree, s16 del)
{
    if (tree) {
        if (M722_TreeRoot(tree)) {
            fn_1_2760C(tree, M722_TreeRoot(tree));
        }
        if (del > 0) {
            fn_1_1379C(tree);
        }
    }
    return tree;
}

/* map<Mtx *, Mtx *>::find */
void fn_1_27508(M722_TREENODE **result, M722_TREE *tree, u32 *key)
{
    M722_TREENODE *node = tree->root;
    M722_TREENODE *lower = M722_TREE_END(tree);

    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M722_TREE_END(tree) || *key < lower->key) {
        *result = M722_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

/* from m727DLL/game:fn_1_2C04 */
void fn_1_2760C(M722_TREE *tree, M722_TREENODE *node)
{
    if (node->left) {
        fn_1_2760C(tree, node->left);
    }
    if (node->right) {
        fn_1_2760C(tree, node->right);
    }
    fn_1_281D0(fn_1_27A74(tree), &node->key);
    fn_1_281A8(fn_1_27A6C(tree), node, 1);
}

void *fn_1_27A6C(M722_TREE *tree)
{
    return &tree->root;
}

void *fn_1_27A74(M722_TREE *tree)
{
    return tree;
}

/* erase(iterator) */
void fn_1_27A78(M722_TREE *map, M722_TREENODE **it)
{
    M722_TREENODE *node = *it;

    if (*it == map->leftmost) {
        *it = M722_TreeNext(*it);
        map->leftmost = *it;
    }
    fn_1_1B148(node, map->root);
    fn_1_1379C(node);
    map->size--;
}

/* insert_unique(pair) */
void fn_1_27BB4(M722_INSRESULT *result, M722_TREE *map, M722_TREEPAIR *pair)
{
    M722_TREENODE *found = NULL;
    M722_TREENODE *parent = M722_TREE_END(map);
    M722_TREENODE *node = map->root;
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
        result->node = fn_1_27D40(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

/* from m727DLL/game:fn_1_3070 */
M722_TREE *fn_1_27D00(M722_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M722_TREE_END(tree);
    return tree;
}

M722_TREENODE *fn_1_27D40(M722_TREE *map, M722_TREENODE *parent, u8 left, u8 leftmost, M722_TREEPAIR *pair)
{
    return M722_MapNodeNew(map, parent, left, leftmost, pair);
}

/* string::~string: drops a reference to the shared text. */
M722_STRING *fn_1_27EA8(M722_STRING *str, s16 del)
{
    M722_STRREP *rep;
    M722_STRREP *p;

    if (str) {
        rep = str->rep;
        if (rep->refs == 0) {
            rep->refs = rep->refs ? rep->refs : 1;
        }
        str->rep = (--rep->refs == 0) ? rep : NULL;
        if (str->rep) {
            p = str->rep;
            if (p) {
                fn_1_1379C(p->data);
            }
            fn_1_1379C(str->rep);
        }
        if (del > 0) {
            fn_1_1379C(str);
        }
    }
    return str;
}

char lbl_1_data_13E4 = 0;

/* string::string(const char *) */
M722_STRING *fn_1_27F84(M722_STRING *str, char *s, u8 *alloc)
{
    u32 len;
    u8 tmp;
    u8 copy;

    str->rep = NULL;
    len = strlen(s);
    if (len > (u32)-1 - 1) {
        fprintf(M722_STDERR, "string constructor: n > max_size\n");
        fn_800F6464();
    }
    copy = tmp;
    fn_1_2802C(str, s, s + len, alloc, &copy);
    return str;
}

/* Gives str a new text of its own holding [first, last). */
M722_STRREP *fn_1_2802C(M722_STRING *str, char *first, char *last, u8 *alloc, u8 *alloc2)
{
    M722_STRREP *rep;
    M722_STRREP *p;
    u32 n;
    char *data;

    rep = fn_1_1369C(sizeof(M722_STRREP));
    if (rep == NULL) {
        fprintf(M722_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    str->rep = rep;
    n = last - first;
    p = str->rep;
    if (p) {
        p->cap = n + 3 - (n & 3);
        p->refs = 1;
        data = fn_1_1369C(p->cap + 1);
        if (data == NULL) {
            fprintf(M722_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        p->data = data;
    }
    memcpy(str->rep->data, first, n);
    str->rep->len = n;
    str->rep->data[n] = lbl_1_data_13E4;
    return str->rep;
}

void fn_1_281A0(void *a, void *b)
{
}

void fn_1_281A4(void *a, void *b)
{
}

void fn_1_281A8(void *alloc, void *p, s32 num)
{
    fn_1_1379C(p);
}

void fn_1_281D0(void *a, void *b)
{
}

void fn_1_281D4(M722_MT *mt, u32 seed)
{
    mt->mt[0] = seed;
    for (mt->index = 1; mt->index < 624; mt->index++) {
        mt->mt[mt->index] = 1812433253 * (mt->mt[mt->index - 1] ^ (mt->mt[mt->index - 1] >> 30)) + mt->index;
    }
}

void fn_1_28248(M722_MT *mt, u32 *key, u32 keyLen)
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

static inline u32 M722_MTNext(M722_MT *mt)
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

u32 fn_1_2840C(M722_MT *mt)
{
    return M722_MTNext(mt);
}

s32 fn_1_28598(M722_MT *mt)
{
    return M722_MTNext(mt) >> 1;
}

/* [0, 1] */
float fn_1_28730(M722_MT *mt)
{
    return 2.3283064e-10f * (float)M722_MTNext(mt);
}

/* [0, 1) */
float fn_1_288F4(M722_MT *mt)
{
    return 2.3283064e-10f * (float)M722_MTNext(mt);
}

/* (0, 1) */
float fn_1_28AB8(M722_MT *mt)
{
    return 2.3283064e-10f * (0.5f + (float)M722_MTNext(mt));
}

/* [0, 1) with 53-bit resolution */
double fn_1_28C8C(M722_MT *mt)
{
    u32 a = M722_MTNext(mt) >> 5;
    u32 b = M722_MTNext(mt) >> 6;
    return 1.1102230246251565e-16 * (67108864.0 * a + b);
}

/* [0, 1) with 23-bit resolution */
float fn_1_29004(M722_MT *mt)
{
    return 1.1920929e-07f * (float)(M722_MTNext(mt) >> 9);
}

/* ---- the player object (random.cpp holds the rest) ---- */


/* Pad number, or -1 for a computer player. */
static inline s32 M722_PlayerPad(M722_PLAYER *player)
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

M722_MT lbl_1_bss_160;

static const u32 lbl_1_rodata_7A8[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };

s16 lbl_1_data_1422 = 0;

u8 lbl_1_data_1420 = TRUE;

/* from m783DLL/lib:fn_1_247F8 */
void fn_1_291D4(M722_PLANE *plane, HuVecF *a, HuVecF *b, HuVecF *c)
{
    HuVecF ab;
    HuVecF bc;
    PSVECSubtract(a, b, &ab);
    PSVECSubtract(b, c, &bc);
    PSVECCrossProduct(&ab, &bc, &plane->n);
    fn_1_29258(plane, &plane->n, a);
}

/* from m783DLL/lib:fn_1_2487C */
void fn_1_29258(M722_PLANE *plane, HuVecF *normal, HuVecF *point)
{
    float d;
    PSVECNormalize(normal, &plane->n);
    d = PSVECDotProduct(&plane->n, point);
    plane->d = -d;
}

M722_PLAYER *fn_1_292B4(M722_PLAYER *player, s32 playerNo, s32 type)
{
    fn_1_29374(player, playerNo);
    fn_1_16A48(&player->chr, GwPlayerConf[playerNo].charNo, type);
    return player;
}

M722_PLAYER *fn_1_2931C(M722_PLAYER *player, s16 del)
{
    if (player) {
        fn_1_16BE4(&player->chr, 0);
        if (del > 0) {
            fn_1_1379C(player);
        }
    }
    return player;
}

void fn_1_29374(M722_PLAYER *player, s32 playerNo)
{
    player->playerNo = playerNo;
}

s32 fn_1_2937C(M722_PLAYER *player)
{
    s32 pad;
    if (fn_1_2941C(player)) {
        pad = -1;
    }
    else {
        pad = GwPlayerConf[player->playerNo].padNo;
    }
    return pad;
}

s16 fn_1_293E4(M722_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].charNo;
}

s16 fn_1_29400(M722_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].grpNo;
}

u8 fn_1_2941C(M722_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].type != 0;
}

s16 fn_1_29448(M722_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].comDif;
}

void fn_1_29464(M722_PLAYER *player, s32 kind, s16 time)
{
    if (lbl_1_data_1420) {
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

BOOL fn_1_29534(void)
{
    M722_VECTOR pads;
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
    fn_1_2A30C(&pads, 4, (u16 *)&lbl_1_data_1422);
    pads.size = 0;
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].type == 0) {
            fn_1_2A408(&pads, (s16 *)pads.data + pads.size, 1, &GwPlayerConf[i].padNo);
        }
    }
    num = pads.size;
    if (num <= 0) {
        if (pads.data) {
            fn_1_1379C(pads.data);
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
        fn_1_1379C(pads.data);
    }
    return result;
}

M722_VECTOR *fn_1_296EC(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_1379C(vec->data);
        }
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

M722_VECTOR *fn_1_29780(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_1379C(vec->data);
        }
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

u16 fn_1_2980C(M722_PLAYER *player)
{
    s32 pad = M722_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtn[pad];
}

u16 fn_1_298BC(M722_PLAYER *player)
{
    s32 pad = M722_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtnDown[pad];
}

u16 fn_1_2996C(M722_PLAYER *player)
{
    s32 pad = M722_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtnRep[pad];
}

float fn_1_29A1C(M722_PLAYER *player)
{
    s32 pad = M722_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadStkXf[pad];
}

float fn_1_29AE4(M722_PLAYER *player)
{
    s32 pad = M722_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadStkYf[pad];
}

float fn_1_29BAC(M722_PLAYER *player)
{
    s32 pad = M722_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadSubStkXf[pad];
}

float fn_1_29C74(M722_PLAYER *player)
{
    s32 pad = M722_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadSubStkYf[pad];
}

float fn_1_29D3C(M722_PLAYER *player)
{
    s32 pad = M722_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadTrigLf[pad];
}

float fn_1_29E04(M722_PLAYER *player)
{
    s32 pad = M722_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadTrigRf[pad];
}

u8 fn_1_29ECC(M722_PLAYER *player)
{
    s32 pad = M722_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStk[pad];
}

u8 fn_1_29F78(M722_PLAYER *player)
{
    s32 pad = M722_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStkRep[pad];
}

u8 fn_1_2A024(M722_PLAYER *player)
{
    s32 pad = M722_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStkDown[pad];
}

u16 fn_1_2A0D0(M722_PLAYER *player)
{
    s32 pad = M722_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadStkDirGet(pad);
}

u16 fn_1_2A17C(M722_PLAYER *player)
{
    s32 pad = M722_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadSubStkDirGet(pad);
}

float fn_1_2A228(M722_PLAYER *player)
{
    return CharModelHeightGet(GwPlayerConf[player->playerNo].charNo);
}

void fn_1_2A278(u8 on)
{
    lbl_1_data_1420 = on;
}

M722_VECTOR *fn_1_2A288(M722_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec->data) {
            fn_1_1379C(vec->data);
        }
        if (del > 0) {
            fn_1_1379C(vec);
        }
    }
    return vec;
}

void fn_1_2A30C(M722_VECTOR *vec, u32 num, u16 *value)
{
    if (num) {
        u16 *data;
        if (num > 0x7FFFFFFF) {
            fprintf(M722_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_1369C(num * 2);
        if (data == NULL) {
            fprintf(M722_STDERR, "Memory allocation failure");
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

void fn_1_2A408(M722_VECTOR *vec, s16 *pos, s32 num, s16 *value)
{
    M722_VectorInsert(vec, pos, num, value, sizeof(s16), 0x7FFFFFFF);
}

void fn_1_2A7B8(u32 seed)
{
    fn_1_281D4(&lbl_1_bss_160, seed);
}

s32 fn_1_2A7E8(void)
{
    return fn_1_28598(&lbl_1_bss_160);
}

/* [0, max) */
s32 fn_1_2A810(s32 max)
{
    s32 value;
    if (max == 0) {
        value = 0;
    }
    else {
        value = fn_1_28598(&lbl_1_bss_160) % max;
    }
    return value;
}

float fn_1_2A86C(void)
{
    return fn_1_29004(&lbl_1_bss_160);
}

float fn_1_2A894(float max)
{
    return max * fn_1_28C8C(&lbl_1_bss_160);
}

float fn_1_2A8CC(float min, float max)
{
    return min + (max - min) * fn_1_28730(&lbl_1_bss_160);
}

void fn_1_2A91C(void)
{
    fn_1_281D4(&lbl_1_bss_160, 5489);
}

/* The library's static initialisers and its one finaliser, in target order. */
__declspec(section ".ctors") static void (*const lbl_1_lib_ctors[])(void) = {
    fn_1_23B50, fn_1_2A91C,
};
