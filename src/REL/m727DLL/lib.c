#include "REL/m727DLL.h"
#include "REL/m727DLL_vec.h"


static inline s16 M727_CharMotAdd(M727_CHARMODEL *chr, u32 dataNum)
{
    s16 motId = CharMotionCreate(chr->charNo, dataNum);
    M727_CHARMOT entry;
    entry.dataNum = dataNum;
    entry.motId = motId;
    fn_1_12578(&chr->motions, (M727_CHARMOT *)chr->motions.data + chr->motions.size, 1, &entry);
    CharMotionDataClose(chr->charNo);
    return motId;
}

/* ---- 3D sound (no RCS Id: the end of the game's own files) ---- */

M727_PANINFO lbl_1_data_3E8[16] = { { 48, 80, 1.2f } };
M727_VOLINFO lbl_1_data_4A8 = { 32, 110, 20000.0f, 100.0f };

static inline HU3D_CAMERA *M727_CameraGet(u16 mask)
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

static inline M727_PANINFO *M727_PanInfoGet(u16 mask)
{
    s32 i;
    M727_PANINFO *info = lbl_1_data_3E8;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            return info;
        }
    }
    return lbl_1_data_3E8;
}

static inline s32 M727_VolumeCalc(float dist)
{
    M727_VOLINFO *vol = &lbl_1_data_4A8;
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

static inline void M727_PanSet(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    s32 i;
    M727_PANINFO *info = lbl_1_data_3E8;
    for (i = 0; i < 16; i++, info++) {
        if (mask & (1 << i)) {
            info->panMin = panMin;
            info->panMax = panMax;
            info->aspect = aspect;
        }
    }
}

static inline float M727_Project(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M727_PANINFO *info)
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

static inline s16 M727_PanCalc(HuVecF *screen, M727_PANINFO *info)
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

static inline float M727_CameraDist(u16 mask, HuVecF *pos)
{
    HU3D_CAMERA *cam = M727_CameraGet(mask);
    HuVecF dir;
    PSVECSubtract(&cam->pos, pos, &dir);
    return PSVECMag(&dir);
}

/* Pan of a 3D position as seen from the first camera in mask. */
static inline s16 M727_PanGet(u16 mask, HuVecF *pos)
{
    M727_PANINFO *info = M727_PanInfoGet(mask);
    HU3D_CAMERA *cam = M727_CameraGet(mask);
    HuVecF screen;
    M727_Project(pos, &screen, cam, info);
    return M727_PanCalc(&screen, info);
}

HU3D_CAMERA *fn_1_A420(u16 mask)
{
    return M727_CameraGet(mask);
}

M727_PANINFO *fn_1_A484(u16 mask)
{
    return M727_PanInfoGet(mask);
}

float fn_1_A4E8(HuVecF *pos, HuVecF *out, HU3D_CAMERA *cam, M727_PANINFO *info)
{
    return M727_Project(pos, out, cam, info);
}

s32 fn_1_A63C(float dist)
{
    return M727_VolumeCalc(dist);
}

s16 fn_1_A730(HuVecF *screen, M727_PANINFO *info)
{
    return M727_PanCalc(screen, info);
}

s32 fn_1_A820(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

void fn_1_A848(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_A870(s32 volMin, s32 volMax, float distNear, float distFar)
{
    M727_VOLINFO *vol = &lbl_1_data_4A8;
    vol->volMin = volMin;
    vol->volMax = volMax;
    vol->distNear = distNear;
    vol->distFar = distFar;
}

void fn_1_A89C(void) { }

void fn_1_A8A0(u16 mask, s32 panMin, s32 panMax, float aspect)
{
    M727_PanSet(mask, panMin, panMax, aspect);
}

void fn_1_A900(s32 layout)
{
    switch (layout) {
        case 0:
            M727_PanSet(1, 48, 80, 1.2f);
            break;
        case 1:
            M727_PanSet(3, 48, 80, 2.4f);
            break;
        case 2:
            M727_PanSet(1, 48, 64, 0.6f);
            M727_PanSet(2, 64, 80, 0.6f);
            break;
        case 3:
            M727_PanSet(5, 48, 64, 1.2f);
            M727_PanSet(10, 64, 80, 1.2f);
            break;
        case 4:
            M727_PanSet(1, 48, 56, 0.3f);
            M727_PanSet(2, 56, 64, 0.3f);
            M727_PanSet(4, 64, 72, 0.3f);
            M727_PanSet(8, 72, 80, 0.3f);
            break;
    }
}

s32 fn_1_AD28(u16 camMask, HuVecF *pos)
{
    return M727_VolumeCalc(M727_CameraDist(camMask, pos));
}

s16 fn_1_AEAC(u16 mask, HuVecF *pos)
{
    return M727_PanGet(mask, pos);
}

void fn_1_B144(u16 mask, HuVecF *pos, s32 *vol, s32 *pan)
{
    M727_PANINFO *info = M727_PanInfoGet(mask);
    HU3D_CAMERA *cam = M727_CameraGet(mask);
    HuVecF screen;
    float dist = M727_Project(pos, &screen, cam, info);
    *vol = (s16)M727_VolumeCalc(dist);
    *pan = M727_PanCalc(&screen, info);
}

s32 fn_1_B524(u16 mask, s32 seId, HuVecF *pos)
{
    return HuAudFXPlayPan(seId, M727_PanGet(mask, pos));
}

void fn_1_B7E4(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    HuAudFXPlayDelayPan(seId, M727_PanGet(mask, pos), delay);
}

s32 fn_1_BAAC(u16 mask, s32 seId, HuVecF *pos)
{
    M727_PANINFO *info = M727_PanInfoGet(mask);
    HU3D_CAMERA *cam = M727_CameraGet(mask);
    HuVecF screen;
    float dist = M727_Project(pos, &screen, cam, info);
    s32 vol = M727_VolumeCalc(dist);
    return HuAudFXPlayVolPan(seId, vol, M727_PanCalc(&screen, info));
}

void fn_1_BEA4(u16 mask, s32 seId, HuVecF *pos, u16 delay)
{
    M727_PANINFO *info = M727_PanInfoGet(mask);
    HU3D_CAMERA *cam = M727_CameraGet(mask);
    HuVecF screen;
    float dist = M727_Project(pos, &screen, cam, info);
    s32 vol = M727_VolumeCalc(dist);
    HuAudFXPlayDelayVolPan(seId, vol, M727_PanCalc(&screen, info), delay);
}

s16 fn_1_C2A4(u16 mask, s32 seNo, HuVecF *pos)
{
    s16 pan = M727_PanGet(mask, pos);
    HuAudFXPanning(seNo, pan);
    return pan;
}

void fn_1_C574(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M727_PanGet(mask, pos));
}

BOOL fn_1_C834(u16 mask, s32 seNo, HuVecF *pos)
{
    return HuAudFXVolSet(seNo, M727_VolumeCalc(M727_CameraDist(mask, pos))) == 0;
}

void fn_1_C9D4(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoiceVolSet(charNo, M727_VolumeCalc(M727_CameraDist(mask, pos)));
}

void fn_1_CB6C(u16 mask, s32 charNo, HuVecF *pos)
{
    CharModelVoicePanSet(charNo, M727_PanGet(mask, pos));
    CharModelVoiceVolSet(charNo, M727_VolumeCalc(M727_CameraDist(mask, pos)));
}

BOOL fn_1_CFB8(s32 seNo, s16 pitch)
{
    return HuAudFXPitchSet(seNo, pitch) == 0;
}

/* ---- Sprite animation cache: std::map<u32 dataNum, ANIMDATA *> ---- */

M727_TREE *lbl_1_bss_A0;


#define M727_TREE_PARENT(node) ((M727_TREENODE *)((node)->parentColor & ~1))
#define M727_TREE_RED(node) ((node)->parentColor & 1)
#define M727_TREE_END(tree) ((M727_TREENODE *)&(tree)->root)

static inline M727_TREE *M727_AnimCacheCreate(void)
{
    M727_TREE *tree = lbl_1_bss_A0;
    if (tree == NULL) {
        tree = fn_1_E2F4(sizeof(M727_TREE));
        if (tree) {
            u8 comp;
            u8 alloc;
            lbl_1_bss_A0 = tree;
            fn_1_DD9C(tree, &comp, &alloc);
        }
    }
    return tree;
}

static inline void M727_TreeClear(M727_TREE *tree)
{
    if (tree && tree->root) {
        fn_1_D930(tree, tree->root);
    }
}

static inline ANIMDATA *M727_AnimCacheGet(u32 dataNum)
{
    M727_TREE *tree = lbl_1_bss_A0;
    M727_TREENODE *it;
    ANIMDATA *anim;
    fn_1_D824(&it, tree, &dataNum);
    if (it != M727_TREE_END(tree)) {
        return it->value;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    fn_1_D6FC(tree, &dataNum)->value = anim;
    HuSprAnimLock(anim);
    return anim;
}

static const s32 lbl_1_rodata_38C = 0;

static const s32 lbl_1_rodata_388 = 0;

static const s32 lbl_1_rodata_384 = 0;

static const s32 lbl_1_rodata_380 = 0;























M727_TREE *fn_1_CFF0(void)
{
    return M727_AnimCacheCreate();
}

M727_TREE *fn_1_D070(M727_TREE *tree, s16 del)
{
    if (tree) {
        M727_TreeClear(tree);
        if (del > 0) {
            fn_1_E3F4(tree);
        }
    }
    return tree;
}

void fn_1_D0F4(void)
{
    M727_TREE *tree = lbl_1_bss_A0;
    if (tree) {
        M727_TreeClear(tree);
        if (tree) {
            lbl_1_bss_A0 = NULL;
        }
        fn_1_E3F4(tree);
    }
}

ANIMDATA *fn_1_D190(u32 dataNum)
{
    return M727_AnimCacheGet(dataNum);
}

M727_TREE *fn_1_D250(void)
{
    return M727_AnimCacheCreate();
}

void fn_1_D2D0(void)
{
    M727_TREE *tree = lbl_1_bss_A0;
    if (tree) {
        M727_TreeClear(tree);
        if (tree) {
            lbl_1_bss_A0 = NULL;
        }
        fn_1_E3F4(tree);
    }
}

void fn_1_D36C(u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    while (dataNum != end) {
        M727_AnimCacheGet(*dataNum++);
    }
}

ANIMDATA *fn_1_D45C(u32 dataNum)
{
    return M727_AnimCacheGet(dataNum);
}

void fn_1_D538(u32 dataNum, s32 bmpNo, s32 texMapId, s32 wrapS, s32 wrapT)
{
    ANIMDATA *anim = M727_AnimCacheGet(dataNum);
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

M727_TREE *fn_1_D680(M727_TREE *tree, s16 del)
{
    if (tree) {
        M727_TreeClear(tree);
        if (del > 0) {
            fn_1_E3F4(tree);
        }
    }
    return tree;
}

/* operator[]: find the key or insert it with a NULL value. */
M727_TREEPAIR *fn_1_D6FC(M727_TREE *tree, u32 *key)
{
    M727_TREENODE *found = NULL;
    M727_TREENODE *parent = M727_TREE_END(tree);
    M727_TREENODE *node = tree->root;
    u8 left = TRUE;
    u8 leftmost = TRUE;
    M727_TREEPAIR pair;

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
        return (M727_TREEPAIR *)&fn_1_DDDC(tree, parent, left, leftmost, &pair)->key;
    }
    return (M727_TREEPAIR *)&found->key;
}

/* find(): lower bound, then end() unless the keys are equal. */
void fn_1_D824(M727_TREENODE **result, M727_TREE *tree, u32 *key)
{
    M727_TREENODE *node = tree->root;
    M727_TREENODE *lower = M727_TREE_END(tree);
    while (node) {
        if (!(node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M727_TREE_END(tree) || *key < lower->key) {
        *result = M727_TREE_END(tree);
    }
    else {
        *result = lower;
    }
}

void fn_1_DFA4(M727_TREE *tree);

/* Destroys a subtree (the target inlines two levels of the recursion). */
void fn_1_D930(M727_TREE *tree, M727_TREENODE *node)
{
    if (node->left) {
        fn_1_D930(tree, node->left);
    }
    if (node->right) {
        fn_1_D930(tree, node->right);
    }
    fn_1_DFD0(fn_1_DD98(tree), &node->key);
    fn_1_DFA8(fn_1_DD90(tree), node, 1);
}

void *fn_1_DD90(M727_TREE *tree)
{
    return &tree->root;
}

void *fn_1_DD98(M727_TREE *tree)
{
    return tree;
}

M727_TREE *fn_1_DD9C(M727_TREE *tree, u8 *comp, u8 *alloc)
{
    tree->size = 0;
    tree->root = NULL;
    tree->comp = *comp;
    tree->leftmost = M727_TREE_END(tree);
    return tree;
}

M727_TREENODE *fn_1_DDDC(M727_TREE *tree, M727_TREENODE *parent, u8 left, u8 leftmost, M727_TREEPAIR *pair)
{
    M727_TREENODE *node;
    if (tree->size > (u32)-2) {
        fprintf(M727_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_E2F4(sizeof(M727_TREENODE));
    if (node == NULL) {
        fprintf(M727_STDERR, "Memory allocation failure");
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
    fn_1_3260(node, tree->root);
    if (leftmost) {
        tree->leftmost = node;
    }
    return node;
}




M727_TREE *fn_1_DF44(M727_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_A0 = NULL;
        if (del > 0) {
            fn_1_E3F4(tree);
        }
    }
    return tree;
}

void fn_1_DFA0(void *alloc) { }

void fn_1_DFA4(M727_TREE *tree) { }

void fn_1_DFA8(void *alloc, M727_TREENODE *node, s32 num)
{
    fn_1_E3F4(node);
}

void fn_1_DFD0(void *alloc, void *pair) { }

/* ---- heap.cpp ---- */

extern const s32 lbl_1_rodata_10; /* heap size (game.c) */
const s32 lbl_1_rodata_350 = 1; /* heap kind (the engine $Id strings follow it) */

M727_MEMMAN *lbl_1_bss_A8;


static inline void *M727_HeapAlloc(s32 size)
{
    void *ptr;
    switch (lbl_1_rodata_350) {
        case 0:
            ptr = HuMemDirectMallocNum(HEAP_HEAP, size, 0x10000000);
            break;
        default:
            ptr = HuMemDirectMallocNum(HEAP_MODEL, size, 0x10000000);
            break;
    }
    return ptr;
}


void *fn_1_DFD4(s32 size)
{
    return M727_HeapAlloc(size);
}

void fn_1_E058(void)
{
    if (lbl_1_bss_A8 == NULL) {
        s32 size = lbl_1_rodata_10;
        lbl_1_bss_A8 = fn_1_E550(M727_HeapAlloc(size), size);
    }
}

/* __register_global_object */
M727_DTORLINK *lbl_1_bss_B0;

void fn_1_E124(void *obj, void (*dtor)(void *, s32), M727_DTORLINK *link)
{
    link->next = lbl_1_bss_B0;
    link->dtor = dtor;
    link->obj = obj;
    lbl_1_bss_B0 = link;
}

/* __destroy_global_chain */
void fn_1_E14C(void)
{
    M727_DTORLINK *link;
    while ((link = lbl_1_bss_B0) != NULL) {
        lbl_1_bss_B0 = link->next;
        link->dtor(link->obj, -1);
    }
}

/* ---- MSL pointer-to-member runtime (ptmf), as in m717 sub6 ---- */
#ifdef __MWERKS__
/* __ptmf_test: nonzero if the member pointer is set. */
asm s32 fn_1_E1AC(register void *ptmf)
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
asm s32 fn_1_E1DC(register void *a, register void *b)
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
asm void fn_1_E218(void)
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
asm void fn_1_E24C(void)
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
asm void fn_1_E280(void)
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
asm void fn_1_E2A8(void)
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
asm void *fn_1_E2D0(register s32 offset, register void *src, register void *dst)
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

void *fn_1_E2F4(u32 size)
{
    void *ptr;
    if (lbl_1_bss_A8 == NULL) {
        fn_1_E058();
    }
    ptr = fn_1_E740(lbl_1_bss_A8, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void *fn_1_E374(u32 size)
{
    void *ptr;
    if (lbl_1_bss_A8 == NULL) {
        fn_1_E058();
    }
    ptr = fn_1_E740(lbl_1_bss_A8, size);
    if (!ptr) {
        __msl_assertion_failed("ptr != NULL", "new.cpp", 32);
    }
    return ptr;
}

void fn_1_E3F4(void *ptr)
{
    if (!lbl_1_bss_A8) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_E5A0(lbl_1_bss_A8, ptr);
}

void fn_1_E458(void *ptr)
{
    if (!lbl_1_bss_A8) {
        __msl_assertion_failed("g_memman != NULL", "new.cpp", 38);
    }
    fn_1_E5A0(lbl_1_bss_A8, ptr);
}

/* ---- heap.cpp: the block allocator ---- */

/* Takes size bytes from a free block, splitting it when 32 bytes or more are left. */
void *fn_1_E4BC(M727_MEMMAN *man, M727_MEMBLOCK *block, s32 size)
{
    M727_MEMBLOCK *rest;
    s32 restSize;
    if (block == NULL) {
        return NULL;
    }
    restSize = block->size - size;
    if (restSize < 32) {
        block->size = -block->size;
        return block + 1;
    }
    rest = (M727_MEMBLOCK *)((u8 *)block + size);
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

M727_MEMMAN *fn_1_E550(void *buf, s32 size)
{
    M727_MEMMAN *man = buf;
    fn_1_E6C8(man, man + 1, size - sizeof(M727_MEMMAN));
    return man;
}

void fn_1_E5A0(M727_MEMMAN *man, void *ptr)
{
    M727_MEMBLOCK *block;
    M727_MEMBLOCK *next;
    M727_MEMBLOCK *prev;
    if (ptr == NULL) {
        return;
    }
    block = (M727_MEMBLOCK *)ptr - 1;
    block->size = -block->size;
    block->freeNext = man->freeList;
    man->freeList = block;
    next = block->next;
    if (next->size > 0 && next > block) {
        block->size += next->size;
        block->next = next->next;
        next->next->prev = block;
        fn_1_E684(man, next);
    }
    prev = block->prev;
    if (prev->size > 0 && prev < block) {
        prev->size += block->size;
        prev->next = block->next;
        prev->next->prev = prev;
        fn_1_E684(man, block);
    }
}

/* Unlinks a block from the free list. */
void fn_1_E684(M727_MEMMAN *man, M727_MEMBLOCK *block)
{
    M727_MEMBLOCK **link;
    man->freeNum--;
    for (link = &man->freeList; *link != block; link = &(*link)->freeNext) { }
    *link = block->freeNext;
}

void fn_1_E6C8(M727_MEMMAN *man, void *start, s32 size)
{
    M727_MEMBLOCK *first = (M727_MEMBLOCK *)(((u32)start + 31) & ~31);
    size = (size - ((u32)first - (u32)start)) & ~31;
    man->freeList = first;
    man->freeNum = 1;
    man->first = first;
    first->next = first;
    first->prev = first;
    first->size = size;
    first->freeNext = NULL;
}

void *fn_1_E740(M727_MEMMAN *man, u32 size)
{
    size = ((size + 31) & ~31) + sizeof(M727_MEMBLOCK);
    return fn_1_E4BC(man, fn_1_E7A8(man, size), size);
}

/* First fit: removes and returns the first free block of at least size bytes. */
M727_MEMBLOCK *fn_1_E7A8(M727_MEMMAN *man, u32 size)
{
    M727_MEMBLOCK **link = &man->freeList;
    while (*link) {
        M727_MEMBLOCK *block = *link;
        if (block->size >= size) {
            *link = block->freeNext;
            return block;
        }
        link = &block->freeNext;
    }
    return NULL;
}

/* ---- computer pad: a stick that turns toward a direction relative to the camera ---- */

static const HuVecF M727_ZeroVec = { 0.0f, 0.0f, 0.0f }; /* unreferenced (m777 rodata_984) */

/* Turns the stick toward dir (seen from the pad's camera) at the given rate (0.1 to 1). */

/* Hands the stick and buttons to the minigame player, then lets the stick settle. */








/* The shortest signed step from one angle to another. */

/* ---- camera.cpp ---- */


/* Turns the view: pitch about the camera's right axis, then yaw about world Y. */
void fn_1_E800(M727_CAMERA *cam, float pitch, float yaw)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    Mtx pitchMtx;
    Mtx yawMtx;

    fn_1_EBE4(cam, &right, &up, &back);
    PSMTXRotAxisRad(pitchMtx, &right, 0.017453292f * pitch);
    PSMTXRotRad(yawMtx, 'Y', 0.017453292f * yaw);
    PSMTXConcat(pitchMtx, yawMtx, rot);
    PSMTXMultVecSR(rot, &back, &back);
    PSMTXMultVecSR(rot, &up, &cam->up);
    PSVECSubtract(&cam->pos, &back, &cam->target);
}

/* Sets the pitch (degrees) about the camera's right axis. */
void fn_1_E8C4(M727_CAMERA *cam, float pitch)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    Mtx rot;
    float xx, zz;
    float len;

    fn_1_EBE4(cam, &right, &up, &back);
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
void fn_1_EB1C(M727_CAMERA *cam, float roll)
{
    HuVecF dir;
    Mtx rot;
    PSVECSubtract(&cam->target, &cam->pos, &dir);
    PSMTXRotAxisRad(rot, &dir, 0.017453292f * roll);
    PSMTXMultVec(rot, &cam->up, &cam->up);
}

/* Levels the camera: up becomes perpendicular to the right axis in the horizontal plane. */
void fn_1_EB88(M727_CAMERA *cam)
{
    HuVecF right;
    HuVecF up;
    HuVecF back;
    fn_1_EBE4(cam, &right, &up, &back);
    right.y = 0.0f;
    PSVECCrossProduct(&back, &right, &cam->up);
}

void fn_1_EBE4(M727_CAMERA *cam, HuVecF *right, HuVecF *up, HuVecF *back)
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

void fn_1_EC8C(M727_CAMERA *cam, Mtx out)
{
    C_MTXLookAt(out, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(out, out);
}


/* Moves the camera by a vector given in view space. */
void fn_1_ECE0(M727_CAMERA *cam, HuVecF *ofs)
{
    Mtx m;
    HuVecF world;
    C_MTXLookAt(m, &cam->pos, &cam->up, &cam->target);
    PSMTXInverse(m, m);
    PSMTXMultVecSR(m, ofs, &world);
    fn_1_ED48(cam, &world);
}

void fn_1_ED48(M727_CAMERA *cam, HuVecF *ofs)
{
    PSVECAdd(ofs, &cam->target, &cam->target);
    PSVECAdd(ofs, &cam->pos, &cam->pos);
}

void fn_1_ED9C(M727_CAMERA *cam)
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
void fn_1_EE30(M727_CAMERA *cam, HuVecF *pos)
{
    HuVecF ofs;
    PSVECSubtract(pos, &cam->pos, &ofs);
    cam->pos.x = pos->x;
    cam->pos.y = pos->y;
    cam->pos.z = pos->z;
    PSVECAdd(&cam->target, &ofs, &cam->target);
}

/* Moves the camera to the point t of the way from a to b, keeping the view direction. */
void fn_1_EE9C(M727_CAMERA *cam, HuVecF *a, HuVecF *b, float t)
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

void fn_1_EF54(M727_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosSetV(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_EF94(M727_CAMERA *cam, u16 bit)
{
    Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
}

void fn_1_EFD4(M727_CAMERA *cam)
{
    Hu3DShadowPosSet(&cam->pos, &cam->up, &cam->target);
}

/* ---- camera_ut0.cpp ---- */


static inline void M727_CamFitInit(M727_CAMFIT *fit)
{
    fit->pts.cap = 0;
    fit->pts.size = 0;
    fit->pts.data = NULL;
    fit->rad.cap = 0;
    fit->rad.size = 0;
    fit->rad.data = NULL;
}

static inline void M727_CamFitKill(M727_CAMFIT *fit)
{
    if (fit->rad.data) {
        fn_1_E3F4(fit->rad.data);
    }
    fn_1_11194(&fit->pts, 0);
}

/* Moves cam so that every target sphere fits in the view; returns the distance. */
float fn_1_F00C(M727_CAMERA *cam, M727_FITVIEW *view, M727_VECTOR *targets)
{
    M727_CAMFIT fit;
    float dist;
    M727_CamFitInit(&fit);
    fn_1_F520(&fit, cam, view, targets);
    dist = fit.dist;
    M727_CamFitKill(&fit);
    return dist;
}

M727_CAMFIT *fn_1_F0D8(M727_CAMFIT *fit, s16 del)
{
    if (fit) {
        if (&fit->rad && &fit->rad && &fit->rad && fit->rad.data) {
            fn_1_E3F4(fit->rad.data);
        }
        if (&fit->pts && &fit->pts) {
            fn_1_11194(&fit->pts, 0);
        }
        if (del > 0) {
            fn_1_E3F4(fit);
        }
    }
    return fit;
}

M727_VECTOR *fn_1_F1A4(M727_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_E3F4(vec->data);
        }
        if (del > 0) {
            fn_1_E3F4(vec);
        }
    }
    return vec;
}

M727_VECTOR *fn_1_F238(M727_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_E3F4(vec->data);
        }
        if (del > 0) {
            fn_1_E3F4(vec);
        }
    }
    return vec;
}

/* As fn_1_F00C for one target. */
float fn_1_F2C4(M727_CAMERA *cam, M727_FITVIEW *view, M727_FITTARGET *target)
{
    M727_VECTOR targets;
    M727_CAMFIT fit;
    float dist;
    targets.cap = 0;
    targets.size = 0;
    targets.data = NULL;
    fn_1_1033C(&targets, 1, &target);
    M727_CamFitInit(&fit);
    fn_1_F520(&fit, cam, view, &targets);
    dist = fit.dist;
    M727_CamFitKill(&fit);
    if (targets.data) {
        fn_1_E3F4(targets.data);
    }
    return dist;
}




/* from m777DLL/lib:fn_1_F590 */
M727_VECTOR *fn_1_F400(M727_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_E3F4(vec->data);
        }
        if (del > 0) {
            fn_1_E3F4(vec);
        }
    }
    return vec;
}

/* from m777DLL/lib:fn_1_F624 */
M727_VECTOR *fn_1_F494(M727_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_E3F4(vec->data);
        }
        if (del > 0) {
            fn_1_E3F4(vec);
        }
    }
    return vec;
}

void fn_1_F520(M727_CAMFIT *fit, M727_CAMERA *cam, M727_FITVIEW *view, M727_VECTOR *targets)
{
    if (fn_1_F5B0(fit, cam, targets) > 0) {
        fn_1_F778(fit, view);
        fn_1_F918(fit);
        fn_1_FBF0(fit);
        fn_1_FCC4(fit, view);
        fn_1_FFD4(fit, cam);
    }
}

/* Collects the targets with a radius, in view space. */
s32 fn_1_F5B0(M727_CAMFIT *fit, M727_CAMERA *cam, M727_VECTOR *targets)
{
    s32 num = targets->size;
    s32 i;
    if (num <= 0) {
        return 0;
    }
    C_MTXLookAt(fit->view, &cam->pos, &cam->up, &cam->target);
    fn_1_11138(&fit->pts);
    fit->rad.size = 0;
    fn_1_10F14(&fit->pts, num);
    fn_1_107EC(&fit->rad, num);
    for (i = 0; i < num; i++) {
        M727_FITTARGET *target = ((M727_FITTARGET **)targets->data)[i];
        float radius = target->radius;
        if (!(radius <= 0.0f)) {
            fn_1_10920(&fit->pts, (HuVecF *)fit->pts.data + fit->pts.size, 1, &target->pos);
            fn_1_10434(&fit->rad, (u32 *)fit->rad.data + fit->rad.size, 1, (u32 *)&radius);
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

void fn_1_F778(M727_CAMFIT *fit, M727_FITVIEW *view)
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
void fn_1_F918(M727_CAMFIT *fit)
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

void fn_1_FBF0(M727_CAMFIT *fit)
{
    fit->halfW = (fit->maxX - fit->minX) * 0.5f / fit->scaleX;
    fit->halfH = (fit->maxY - fit->minY) * 0.5f / fit->scaleY;
    fit->dist = (fit->halfW > fit->halfH) ? fit->halfW : fit->halfH;
}

/* Widens the bounds to the view's aspect ratio and adds the margins. */
void fn_1_FCC4(M727_CAMFIT *fit, M727_FITVIEW *view)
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

void fn_1_FFD4(M727_CAMFIT *fit, M727_CAMERA *cam)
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

void fn_1_1009C(M727_FITVIEW *view)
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
void fn_1_10130(M727_FITVIEW *view, u16 bit)
{
    float fov;
    float near;
    float far;
    Hu3DCameraPerspectiveGet(bit, &fov, &near, &far);
    Hu3DCameraPerspectiveSet(bit, 57.29578f * view->fov, near, far, view->w / view->h);
}

/* Reads the fov of a Hu3D camera into the view (in radians). */
void fn_1_101A8(M727_FITVIEW *view, u16 bit)
{
    float tmp;
    Hu3DCameraPerspectiveGet(bit, &view->fov, &tmp, &tmp);
    view->fov = 0.017453292f * view->fov;
}

/* from m781DLL/lib:fn_1_22A64 */
M727_VECTOR *fn_1_10200(M727_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec->data) {
            fn_1_E3F4(vec->data);
        }
        if (del > 0) {
            fn_1_E3F4(vec);
        }
    }
    return vec;
}

M727_VECTOR *fn_1_10284(M727_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_11194(vec, 0);
        }
        if (del > 0) {
            fn_1_E3F4(vec);
        }
    }
    return vec;
}

M727_VECTOR *fn_1_102E4(M727_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_11194(vec, 0);
        if (del > 0) {
            fn_1_E3F4(vec);
        }
    }
    return vec;
}


/* from m781DLL/lib:fn_1_12E48 */
void fn_1_1033C(M727_VECTOR *vec, s32 num, void *value)
{
    u32 *data;
    u32 *p;
    u32 n;

    if (num == 0) {
        return;
    }
    if ((u32)num > 0x3FFFFFFF) {
        fprintf(M727_STDERR, "vector length error\n");
        fn_800F6464();
    }
    data = fn_1_E2F4(num * 4);
    if (data == NULL) {
        fprintf(M727_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    vec->data = data;
    vec->size = num;
    vec->cap = num;
    for (n = num, p = vec->data; n != 0; n--) {
        *p++ = *(u32 *)value;
    }
}

/* from m781DLL/game:fn_1_7058 */
void fn_1_10434(M727_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M727_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}

void fn_1_107EC(M727_VECTOR *vec, u32 num)
{
    M727_VectorReserve(vec, num, 4, 0x3FFFFFFF);
}

void fn_1_10920(M727_VECTOR *vec, HuVecF *pos, s32 num, HuVecF *value)
{
    M727_VectorInsert(vec, pos, num, value, sizeof(HuVecF), 0x15555555);
}

void fn_1_10F14(M727_VECTOR *vec, u32 num)
{
    M727_VectorReserve(vec, num, sizeof(HuVecF), 0x15555555);
}

void fn_1_11138(M727_VECTOR *vec)
{
    vec->size = 0;
}

void *fn_1_11194(M727_VECTOR *vec, s16 del)
{
    if (vec) {
        vec->size = 0;
        if (vec->data) {
            fn_1_E3F4(vec->data);
        }
        if (del > 0) {
            fn_1_E3F4(vec);
        }
    }
    return vec;
}

/* ---- camera_ut1.cpp ---- */

static inline void M727_CamFromQuat(M727_CAMERA *cam, HuVecF *pos, Quaternion *rot)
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

void fn_1_11238(M727_CAMERA *cam, M727_CAMQUAT *src)
{
    M727_CamFromQuat(cam, &src->pos, &src->rot);
}

void fn_1_112D8(M727_CAMERA *cam, M727_CAMQUAT *dst)
{
    Mtx m;
    fn_1_EC8C(cam, m);
    dst->pos.x = cam->pos.x;
    dst->pos.y = cam->pos.y;
    dst->pos.z = cam->pos.z;
    C_QUATMtx(&dst->rot, m);
}

/* Blends two cameras given as position and orientation. */
void fn_1_1133C(M727_CAMERA *cam, M727_CAMQUAT *a, M727_CAMQUAT *b, float t)
{
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    C_QUATSlerp(&a->rot, &b->rot, &rot, t);
    PSVECScale(&a->pos, &va, 1.0f - t);
    PSVECScale(&b->pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M727_CamFromQuat(cam, &pos, &rot);
}

/* Blends two look-at cameras. */
void fn_1_1144C(M727_CAMERA *cam, M727_CAMERA *a, M727_CAMERA *b, float t)
{
    Mtx m;
    M727_CAMQUAT qa;
    M727_CAMQUAT qb;
    Quaternion rot;
    HuVecF va;
    HuVecF vb;
    HuVecF pos;
    fn_1_EC8C(a, m);
    qa.pos.x = a->pos.x;
    qa.pos.y = a->pos.y;
    qa.pos.z = a->pos.z;
    C_QUATMtx(&qa.rot, m);
    fn_1_EC8C(b, m);
    qb.pos.x = b->pos.x;
    qb.pos.y = b->pos.y;
    qb.pos.z = b->pos.z;
    C_QUATMtx(&qb.rot, m);
    C_QUATSlerp(&qa.rot, &qb.rot, &rot, t);
    PSVECScale(&qa.pos, &va, 1.0f - t);
    PSVECScale(&qb.pos, &vb, t);
    PSVECAdd(&va, &vb, &pos);
    M727_CamFromQuat(cam, &pos, &rot);
}

/* ---- chara_motion.cpp ---- */


/* ---- tagged points (M727_TAGPT) ---- */
M727_TAGPT *lbl_1_bss_B8;

M727_TAGPT *fn_1_115BC(M727_TAGPT *pt, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    fn_1_11A24(pt);
    pt->v[3] = 1.0f;
    return pt;
}

M727_TAGPT *fn_1_11634(M727_TAGPT *pt, M727_TAGPT *src)
{
    fn_1_117A8(pt, src);
    fn_1_11A24(pt);
    return pt;
}

M727_TAGPT *fn_1_11678(M727_TAGPT *pt, float *v, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    pt->v[0] = v[0];
    pt->v[1] = v[1];
    pt->v[2] = v[2];
    pt->v[3] = v[3];
    fn_1_11A24(pt);
    return pt;
}

M727_TAGPT *fn_1_1170C(M727_TAGPT *pt, HuVecF *v, s32 id)
{
    pt->id = id;
    pt->flagA = 1;
    pt->flagB = 1;
    pt->v[0] = v->x;
    pt->v[1] = v->y;
    pt->v[2] = v->z;
    fn_1_11A24(pt);
    pt->v[3] = 1.0f;
    return pt;
}

void fn_1_117A8(M727_TAGPT *pt, M727_TAGPT *src)
{
    pt->v[0] = src->v[0];
    pt->v[1] = src->v[1];
    pt->v[2] = src->v[2];
    pt->v[3] = src->v[3];
    pt->id = src->id;
    pt->flagA = src->flagA;
    pt->flagB = src->flagB;
}

void fn_1_11810(M727_TAGPT *pt, float *v)
{
    pt->v[0] = v[0];
    pt->v[1] = v[1];
    pt->v[2] = v[2];
    pt->v[3] = v[3];
}

void fn_1_11834(M727_TAGPT *pt, HuVecF *v)
{
    pt->v[0] = v->x;
    pt->v[1] = v->y;
    pt->v[2] = v->z;
}

M727_TAGPT *fn_1_11850(M727_TAGPT *pt, s16 del)
{
    if (pt != NULL) {
        fn_1_11A44(pt);
        if (del > 0) {
            fn_1_E3F4(pt);
        }
    }
    return pt;
}

/* Every point with flag A and this id, appended to out. */
void fn_1_118A4(M727_VECTOR *out, s32 id)
{
    M727_TAGPT *pt;
    for (pt = lbl_1_bss_B8; pt != NULL; pt = pt->next) {
        if (pt->flagA && pt->id == id) {
            fn_1_10434(out, (u32 *)out->data + out->size, 1, (u32 *)&pt);
        }
    }
}

/* Every point with flag B and this id, appended to out. */
void fn_1_11964(M727_VECTOR *out, s32 id)
{
    M727_TAGPT *pt;
    for (pt = lbl_1_bss_B8; pt != NULL; pt = pt->next) {
        if (pt->flagB && pt->id == id) {
            fn_1_10434(out, (u32 *)out->data + out->size, 1, (u32 *)&pt);
        }
    }
}

void fn_1_11A24(M727_TAGPT *pt)
{
    pt->next = lbl_1_bss_B8;
    lbl_1_bss_B8 = pt;
}

void fn_1_11A44(M727_TAGPT *pt)
{
    M727_TAGPT **link = &lbl_1_bss_B8;
    while (*link != pt) {
        link = &(*link)->next;
    }
    *link = pt->next;
}

void fn_1_11A80(M727_TAGPT *pt, s32 id)
{
    pt->id = id;
}

void fn_1_11A90(M727_TAGPT *pt)
{
    pt->flagA = 0;
}

void fn_1_11AA4(M727_TAGPT *pt)
{
    pt->flagA = 1;
}

void fn_1_11AB8(M727_TAGPT *pt)
{
    pt->flagB = 0;
}

void fn_1_11ACC(M727_TAGPT *pt)
{
    pt->flagB = 1;
}










#ifdef __MWERKS__
#else
#endif

#ifdef __MWERKS__
#else
#endif



/* Motion id for a data number, loading it the first time it is asked for. */


/* ---- debug.cpp ---- */

char *lbl_1_data_E2C[196] = {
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

M727_CHARMODEL *fn_1_11AE0(M727_CHARMODEL *chr, s32 charNo, s32 type)
{
    fn_1_1C71C(&chr->model, charNo, type);
    chr->charNo = charNo;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    CharMotionDataClose(chr->charNo);
    return chr;
}

M727_VECTOR *fn_1_11B6C(M727_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_12BB0(vec, 0);
        }
        if (del > 0) {
            fn_1_E3F4(vec);
        }
    }
    return vec;
}

M727_VECTOR *fn_1_11BCC(M727_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_12BB0(vec, 0);
        if (del > 0) {
            fn_1_E3F4(vec);
        }
    }
    return vec;
}


M727_CHARMODEL *fn_1_11C24(M727_CHARMODEL *chr)
{
    chr->model.id = -1;
    chr->charNo = -1;
    chr->motions.cap = 0;
    chr->motions.size = 0;
    chr->motions.data = NULL;
    return chr;
}

M727_CHARMODEL *fn_1_11C7C(M727_CHARMODEL *chr, s16 del)
{
    if (chr) {
        M727_CHARMOTFUNC func;
        func.func = CharMotionKill;
        func.charNo = chr->charNo;
        fn_1_12500(chr->motions.data, (M727_CHARMOT *)chr->motions.data + chr->motions.size, &func);
        CharMotionDataClose(chr->charNo);
        if (&chr->motions && &chr->motions) {
            fn_1_12BB0(&chr->motions, 0);
        }
        if (chr && chr) {
            fn_1_1C994(&chr->model, -1);
        }
        if (del > 0) {
            fn_1_E3F4(chr);
        }
    }
    return chr;
}

void fn_1_11D90(M727_CHARMODEL *chr, s16 id, s32 charNo)
{
    fn_1_1C994(&chr->model, id);
    chr->charNo = charNo;
}

void fn_1_11DD4(M727_CHARMODEL *chr, u32 dataNum)
{
    M727_CharMotAdd(chr, dataNum);
}

void fn_1_11E64(M727_CHARMODEL *chr, u32 *dataNum, s32 num)
{
    u32 *end = dataNum + num;
    u32 *p;
    for (p = dataNum; p != end; p++) {
        M727_CharMotAdd(chr, *p);
    }
}

void fn_1_11F1C(M727_CHARMODEL *chr, u32 dataNum, u32 attr)
{
    s16 cur;
    s16 motId;
    if (CharMotionEndCheck(chr->charNo)) {
        cur = -1;
    }
    else {
        cur = Hu3DMotionIDGet(chr->model.id);
    }
    motId = fn_1_1236C(chr, dataNum);
    if (motId != cur) {
        CharMotionSet(chr->charNo, motId);
        fn_1_1CA14(&chr->model, (0x40000007 & ~attr) | 0x40000000);
        fn_1_1C9DC(&chr->model, attr & 0x40000007);
    }
}

void fn_1_11FEC(M727_CHARMODEL *chr, u32 dataNum, float start, float shift, u32 attr)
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
    motId = fn_1_1236C(chr, dataNum);
    if (motId != cur) {
        CharModelAttrSet(chr->charNo, 0x40000002);
        CharMotionShiftSet(chr->charNo, motId, shift, start, attr);
    }
}

void fn_1_120DC(M727_CHARMODEL *chr, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_1236C(chr, dataNum), attr);
}

void fn_1_12118(M727_CHARMODEL *chr, float time)
{
    CharMotionTimeSet(chr->charNo, time);
}

float fn_1_12154(M727_CHARMODEL *chr)
{
    if (CharMotionShiftIDGet(chr->charNo) >= 0) {
        return CharMotionShiftTimeGet(chr->charNo) - 1.0f;
    }
    return CharMotionTimeGet(chr->charNo);
}

float fn_1_121C0(M727_CHARMODEL *chr)
{
    return CharMotionMaxTimeGet(chr->charNo);
}

u8 fn_1_121F4(M727_CHARMODEL *chr)
{
    return CharMotionEndCheck(chr->charNo) != 0;
}

u32 fn_1_12238(M727_CHARMODEL *chr)
{
    return (u32)(s32)(s16)CharMotionShiftIDGet(chr->charNo) >> 31;
}

void fn_1_12274(M727_CHARMODEL *chr, u32 dataNum)
{
    s16 id = chr->model.id;
    Hu3DMotionOverlaySet(id, fn_1_1236C(chr, dataNum));
}

void fn_1_122C8(M727_CHARMODEL *chr)
{
    CharModelAttrReset(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 1);
}

void fn_1_12310(M727_CHARMODEL *chr)
{
    CharModelAttrSet(chr->charNo, 1);
    CharModelVoiceFlagSet(chr->charNo, 0);
}

u8 fn_1_12358(M727_CHARMOT *entry, u32 dataNum)
{
    return entry->dataNum == dataNum;
}

s16 fn_1_1236C(M727_CHARMODEL *chr, u32 dataNum)
{
    M727_CHARMOT *begin = chr->motions.data;
    M727_CHARMOT *end = begin + chr->motions.size;
    M727_CHARMOT *it;
    for (it = begin; it != end; it++) {
        if (fn_1_12358(it, dataNum)) {
            break;
        }
    }
    if (it == end) {
        printf("****** Requested %s is not registered.\n", lbl_1_data_E2C[dataNum & 0xFFFF]);
        M727_CharMotAdd(chr, dataNum);
        return ((M727_CHARMOT *)chr->motions.data)[chr->motions.size - 1].motId;
    }
    return it->motId;
}

void fn_1_12500(M727_CHARMOT *begin, M727_CHARMOT *end, M727_CHARMOTFUNC *func)
{
    for (; begin != end; begin++) {
        func->func(func->charNo, begin->motId);
    }
}

void fn_1_12578(M727_VECTOR *vec, M727_CHARMOT *pos, s32 num, M727_CHARMOT *value)
{
    M727_VectorInsert(vec, pos, num, value, sizeof(M727_CHARMOT), 0x1FFFFFFF);
}

void *fn_1_12BB0(M727_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_12C3C(vec);
        if (vec->data) {
            fn_1_E3F4(vec->data);
        }
        if (del > 0) {
            fn_1_E3F4(vec);
        }
    }
    return vec;
}

void fn_1_12C3C(M727_VECTOR *vec)
{
    vec->size = 0;
}

void fn_1_12C98(void) { }

void fn_1_12C9C(void) { }

M727_DEBUGCAM *fn_1_12CA0(M727_DEBUGCAM *dbg)
{
    dbg->flag7 = 0;
    dbg->flag6 = 0;
    dbg->flag5 = 1;
    fn_1_ED9C(&dbg->cam);
    return dbg;
}

void fn_1_12D04(M727_DEBUGCAM *dbg, s32 a, s32 b) { }

M727_CAMERA *fn_1_12D08(M727_CAMERA *dst, M727_CAMERA *src)
{
    *dst = *src;
    return dst;
}

/* ---- event.cpp: CEventBroadcaster and its std::map / std::set / priority_queue code ---- */

M727_BROADCASTER *lbl_1_bss_C0;
void *lbl_1_bss_C;

/* CEventReceiver vtables: slot 3 is OnEvent, pure in the base. */
void *lbl_1_data_11D8[4] = { NULL, NULL, fn_1_13B3C, NULL };
void *lbl_1_data_11E8[4] = { NULL, NULL, fn_1_170F8, NULL };


#define M727_SET_END(set) ((M727_TREENODE *)&(set)->root)
#define M727_SET_PARENT(node, parent) ((node)->parentColor = (u32)(parent) | ((node)->parentColor & 1))

static inline M727_TREENODE *M727_TreeMin(M727_TREENODE *node)
{
    while (node->left) {
        node = node->left;
    }
    return node;
}

/* In-order successor; the header (end) follows the last node. */
static inline M727_TREENODE *M727_TreeNext(M727_TREENODE *node)
{
    M727_TREENODE *parent;
    if (node->right) {
        return M727_TreeMin(node->right);
    }
    while (node != (parent = M727_TREE_PARENT(node))->left) {
        node = parent;
    }
    return parent;
}

/* Links a new node under parent and rebalances. */
static inline void M727_TreeLink(u32 *size, M727_TREENODE **rootp, M727_TREENODE **leftmostp, M727_TREENODE *parent, u8 left,
    u8 leftmost, M727_TREENODE *node)
{
    node->right = NULL;
    node->left = NULL;
    M727_SET_PARENT(node, parent);
    if (left) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    (*size)++;
    fn_1_3260(node, *rootp);
    if (leftmost) {
        *leftmostp = node;
    }
}

static inline void M727_BroadcasterInit(M727_BROADCASTER *bc)
{
    u8 comp;
    u8 alloc;
    u8 qcomp;
    M727_VECTOR empty;
    fn_1_14E84(&bc->channels, &comp, &alloc);
    empty.cap = 0;
    empty.size = 0;
    empty.data = NULL;
    fn_1_17DDC(&bc->queue, &qcomp, &empty);
    fn_1_17358(&empty, 0);
    lbl_1_bss_C0 = bc;
    bc->frame = 0;
    bc->time = 0.0f;
}

M727_BROADCASTER *fn_1_12D68(M727_BROADCASTER *bc)
{
    M727_BroadcasterInit(bc);
    return bc;
}

M727_EVQUEUE *fn_1_12E20(M727_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue && queue) {
            fn_1_17358(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_E3F4(queue);
        }
    }
    return queue;
}

M727_EVQUEUE *fn_1_12E88(M727_EVQUEUE *queue, s16 del)
{
    if (queue) {
        if (queue) {
            fn_1_17358(&queue->events, 0);
        }
        if (del > 0) {
            fn_1_E3F4(queue);
        }
    }
    return queue;
}

M727_VECTOR *fn_1_12EE8(M727_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_17358(vec, 0);
        if (del > 0) {
            fn_1_E3F4(vec);
        }
    }
    return vec;
}

M727_TREE *fn_1_12F40(M727_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_14550(map, (M727_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_E3F4(map);
        }
    }
    return map;
}

static inline void M727_BroadcasterKill(M727_BROADCASTER *bc)
{
    lbl_1_bss_C0 = NULL;
    if (&bc->queue && &bc->queue && &bc->queue) {
        fn_1_17358(&bc->queue.events, 0);
    }
    if (bc && bc && bc->channels.root) {
        fn_1_14550(&bc->channels, (M727_CHNODE *)bc->channels.root);
    }
}

M727_BROADCASTER *fn_1_12FC4(M727_BROADCASTER *bc, s16 del)
{
    if (bc) {
        M727_BroadcasterKill(bc);
        if (del > 0) {
            fn_1_E3F4(bc);
        }
    }
    return bc;
}

/* Subscribes value to channel ch, adding the channel the first time. */
void fn_1_13090(M727_TREE *map, s32 ch, void *value)
{
    M727_INSRESULT result;
    M727_CHNODE *it;
    fn_1_1438C(&it, map, &ch);
    if (it == (M727_CHNODE *)M727_TREE_END(map)) {
        M727_SET set;
        M727_CHPAIR pair;
        M727_CHPAIR copy;
        M727_INSRESULT ins;
        u8 comp;
        u8 alloc;
        fn_1_15564(&set, &comp, &alloc);
        fn_1_16FC0(&pair, ch, &set);
        copy.ch = pair.ch;
        fn_1_15460(&copy.set, &pair.set);
        fn_1_14D30(&ins, map, &copy);
        it = ins.node;
        if (copy.set.root) {
            fn_1_14EC4(&copy.set, copy.set.root);
        }
        if (pair.set.root) {
            fn_1_14EC4(&pair.set, pair.set.root);
        }
        if (set.root) {
            fn_1_14EC4(&set, set.root);
        }
    }
    fn_1_15324(&result, &it->set, &value);
}

M727_CHPAIR *fn_1_1323C(M727_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_14EC4(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_E3F4(pair);
        }
    }
    return pair;
}

M727_CHPAIR *fn_1_132D0(M727_CHPAIR *pair, s16 del)
{
    if (pair) {
        if (&pair->set && &pair->set && pair->set.root) {
            fn_1_14EC4(&pair->set, pair->set.root);
        }
        if (del > 0) {
            fn_1_E3F4(pair);
        }
    }
    return pair;
}

/* Unsubscribes value from every channel. */
void fn_1_13364(M727_TREE *map, void *value)
{
    M727_TREENODE *it = map->leftmost;
    M727_TREENODE *end = M727_TREE_END(map);
    while (it != end) {
        fn_1_142F0(&((M727_CHNODE *)it)->set, &value);
        fn_1_14498(&it);
    }
}

void *fn_1_133F4(void *owner)
{
    M727_BROADCASTER *bc;
    lbl_1_bss_C = owner;
    bc = fn_1_E2F4(sizeof(M727_BROADCASTER));
    if (bc) {
        M727_BroadcasterInit(bc);
    }
    return owner;
}

void *fn_1_134C8(void *owner, s16 del)
{
    if (owner) {
        M727_BROADCASTER *bc = lbl_1_bss_C0;
        if (bc) {
            M727_BroadcasterKill(bc);
            fn_1_E3F4(bc);
        }
        if (owner) {
            lbl_1_bss_C = NULL;
        }
        if (del > 0) {
            fn_1_E3F4(owner);
        }
    }
    return owner;
}

/* Advances the clock one frame and delivers the queued messages that are due. */
void fn_1_135CC(void)
{
    M727_BROADCASTER *bc = lbl_1_bss_C0;
    float time;
    if (bc) {
        bc->frame++;
        time = fn_1_1280(bc->frame);
        bc->time = time;
        while (bc->queue.events.size) {
            M727_EVENT *event = bc->queue.events.data;
            if (event->time > time) {
                break;
            }
            fn_1_1369C(bc, (M727_EVMSG *)event);
            fn_1_17CC4(&bc->queue);
        }
    }
}

static inline void M727_Dispatch(M727_BROADCASTER *bc, M727_EVMSG *msg)
{
    M727_CHNODE *it;
    fn_1_1438C(&it, &bc->channels, &msg->ch);
    if (it != (M727_CHNODE *)M727_TREE_END(&bc->channels) && it->set.size) {
        M727_EVFUNC func;
        M727_TREENODE *node;
        M727_TREENODE *end = M727_SET_END(&it->set);
        func.func = fn_1_13864;
        func.msg = msg;
        for (node = it->set.leftmost; node != end; fn_1_14498(&node)) {
            func.func((M727_EVRECV *)node->key, func.msg);
        }
    }
    else {
        printf("CEventBroadcaster::WARNING\nlistener not found in ch.%d\n", msg->ch);
    }
}

void fn_1_1369C(M727_BROADCASTER *bc, M727_EVMSG *msg)
{
    M727_Dispatch(bc, msg);
}

u8 fn_1_13864(M727_EVRECV *recv, M727_EVMSG *msg)
{
    ((void (*)(M727_EVRECV *, M727_EVMSG *))recv->vtbl[3])(recv, msg);
    return 0;
}

static inline void M727_Send(M727_EVMSG *msg, float delay)
{
    M727_BROADCASTER *bc = lbl_1_bss_C0;
    if (bc) {
        if (delay > 0.0f) {
            M727_EVENT event;
            float time = bc->time + delay;
            event.ch = msg->ch;
            event.p1 = msg->p1;
            event.p2 = msg->p2;
            event.time = time;
            fn_1_17D48(&bc->queue, &event);
        }
        else {
            M727_Dispatch(bc, msg);
        }
    }
}

void fn_1_138A4(M727_EVMSG *msg, float delay)
{
    M727_Send(msg, delay);
}

/* CEventReceiver ctor and dtor. */
M727_EVRECV *fn_1_13B20(M727_EVRECV *recv)
{
    recv->vtbl = lbl_1_data_11E8;
    recv->vtbl = lbl_1_data_11D8;
    return recv;
}

M727_EVRECV *fn_1_13B3C(M727_EVRECV *recv, s16 del)
{
    if (recv) {
        M727_BROADCASTER *bc;
        recv->vtbl = lbl_1_data_11D8;
        bc = lbl_1_bss_C0;
        if (bc) {
            fn_1_13364(&bc->channels, recv);
        }
        if (recv) {
            recv->vtbl = lbl_1_data_11E8;
        }
        if (del > 0) {
            fn_1_E3F4(recv);
        }
    }
    return recv;
}

void fn_1_13C28(M727_EVRECV *recv, s32 ch)
{
    fn_1_13090(&lbl_1_bss_C0->channels, ch, recv);
}

void fn_1_13C7C(s32 ch, s32 p1, s32 p2, float delay)
{
    M727_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = p2;
    M727_Send(&msg, delay);
}

void fn_1_13F40(s32 ch, s32 p1, float delay)
{
    M727_EVMSG msg;
    msg.ch = ch;
    msg.p1 = p1;
    msg.p2 = 0;
    M727_Send(&msg, delay);
}

M727_TREE *fn_1_141F8(M727_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_14550(map, (M727_CHNODE *)map->root);
        }
        if (del > 0) {
            fn_1_E3F4(map);
        }
    }
    return map;
}

M727_SET *fn_1_14274(M727_SET *set, s16 del)
{
    if (set) {
        if (set->root) {
            fn_1_14EC4(set, set->root);
        }
        if (del > 0) {
            fn_1_E3F4(set);
        }
    }
    return set;
}

/* set::erase(value): 1 if it was there. */
u8 fn_1_142F0(M727_SET *set, void **value)
{
    M727_TREENODE *it;
    fn_1_155A4(&it, set, value);
    if (it == M727_SET_END(set)) {
        return 0;
    }
    fn_1_160A4(set, &it);
    return 1;
}

/* map::find (signed keys). */
void fn_1_1438C(M727_CHNODE **result, M727_TREE *map, s32 *ch)
{
    M727_CHNODE *node = (M727_CHNODE *)map->root;
    M727_CHNODE *lower = (M727_CHNODE *)M727_TREE_END(map);
    while (node) {
        if (!(node->ch < *ch)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == (M727_CHNODE *)M727_TREE_END(map) || *ch < lower->ch) {
        *result = (M727_CHNODE *)M727_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* iterator++ */
void fn_1_14498(M727_TREENODE **it)
{
    *it = M727_TreeNext(*it);
}

/* Destroys a channel subtree with its listener sets. */
void fn_1_14550(M727_TREE *map, M727_CHNODE *node)
{
    if (node->left) {
        fn_1_14550(map, node->left);
    }
    if (node->right) {
        fn_1_14550(map, node->right);
    }
    fn_1_1323C((M727_CHPAIR *)&node->ch, -1);
    fn_1_E3F4(node);
}

void *fn_1_14D18(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_14D20(void *tree)
{
    return tree;
}

void *fn_1_14D24(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_14D2C(void *tree)
{
    return tree;
}

/* map::insert(pair) */
void fn_1_14D30(M727_INSRESULT *result, M727_TREE *map, void *pair)
{
    M727_CHPAIR *value = pair;
    M727_CHNODE *found = NULL;
    M727_CHNODE *parent = (M727_CHNODE *)M727_TREE_END(map);
    M727_CHNODE *node = (M727_CHNODE *)map->root;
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
        result->node = fn_1_1568C(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void *fn_1_14E84(M727_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M727_TREE_END(map);
    return map;
}

void fn_1_14EC4(M727_SET *set, M727_TREENODE *node)
{
    if (node->left) {
        fn_1_14EC4(set, node->left);
    }
    if (node->right) {
        fn_1_14EC4(set, node->right);
    }
    fn_1_E3F4(node);
}

/* set::insert(value) */
void fn_1_15324(M727_INSRESULT *result, M727_SET *set, void **value)
{
    M727_TREENODE *found = NULL;
    M727_TREENODE *parent = M727_SET_END(set);
    M727_TREENODE *node = set->root;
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
        result->node = fn_1_157CC(set, parent, left, leftmost, value);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

/* set copy constructor */
M727_SET *fn_1_15460(M727_SET *dst, M727_SET *src)
{
    dst->size = src->size;
    dst->root = src->root;
    dst->leftmost = src->leftmost;
    if (src->root) {
        dst->root = fn_1_15918(dst, src->root);
        M727_SET_PARENT(dst->root, M727_SET_END(dst));
        dst->leftmost = M727_TreeMin(dst->root);
    }
    else {
        dst->leftmost = M727_SET_END(dst);
    }
    return dst;
}

void *fn_1_15564(M727_SET *set, u8 *comp, u8 *alloc)
{
    set->size = 0;
    set->root = NULL;
    set->leftmost = M727_SET_END(set);
    return set;
}

/* set::find */
void fn_1_155A4(M727_TREENODE **result, M727_SET *set, void **value)
{
    M727_TREENODE *node = set->root;
    M727_TREENODE *lower = M727_SET_END(set);
    while (node) {
        if (!(node->key < (u32)*value)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M727_SET_END(set) || (u32)*value < lower->key) {
        *result = M727_SET_END(set);
    }
    else {
        *result = lower;
    }
}


M727_CHNODE *fn_1_1568C(M727_TREE *map, M727_CHNODE *parent, u8 left, u8 leftmost, void *pair)
{
    M727_CHNODE *node;
    if (map->size > (u32)-2) {
        fprintf(M727_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_E2F4(sizeof(M727_CHNODE));
    if (node == NULL) {
        fprintf(M727_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    fn_1_171E4(&map->root, (M727_CHPAIR *)&node->ch, pair);
    M727_TreeLink(&map->size, &map->root, &map->leftmost, (M727_TREENODE *)parent, left, leftmost, (M727_TREENODE *)node);
    return node;
}

M727_TREENODE *fn_1_157CC(M727_SET *set, M727_TREENODE *parent, u8 left, u8 leftmost, void **value)
{
    M727_TREENODE *node;
    if (set->size > (u32)-2) {
        fprintf(M727_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_E2F4(0x10);
    if (node == NULL) {
        fprintf(M727_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = (u32)*value;
    }
    M727_TreeLink(&set->size, &set->root, &set->leftmost, parent, left, leftmost, node);
    return node;
}

/* Copies a listener subtree. */
M727_TREENODE *fn_1_15918(M727_SET *set, M727_TREENODE *src)
{
    M727_TREENODE *node = fn_1_E2F4(0x10);
    if (node == NULL) {
        fprintf(M727_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    node->right = NULL;
    node->left = NULL;
    node->key = src->key;
    node->parentColor = (node->parentColor & ~1) | (src->parentColor & 1);
    if (src->left) {
        node->left = fn_1_15918(set, src->left);
        M727_SET_PARENT(node->left, node);
    }
    if (src->right) {
        node->right = fn_1_15918(set, src->right);
        M727_SET_PARENT(node->right, node);
    }
    return node;
}

void fn_1_16008(u32 *parentColor, u8 red)
{
    if (red) {
        *parentColor |= 1;
    }
    else {
        *parentColor &= ~1;
    }
}

void fn_1_16034(M727_TREENODE *node, u8 red)
{
    if (red) {
        node->parentColor |= 1;
    }
    else {
        node->parentColor &= ~1;
    }
}

u8 fn_1_16060(M727_TREENODE *node)
{
    return (node->parentColor & 1) != 0;
}

void fn_1_16090(u32 *parentColor, M727_TREENODE *parent)
{
    *parentColor = (u32)parent | (*parentColor & 1);
}

/* set::erase(iterator) */
void fn_1_160A4(M727_SET *set, M727_TREENODE **it)
{
    M727_TREENODE *node = *it;
    if (*it == set->leftmost) {
        *it = M727_TreeNext(*it);
        set->leftmost = *it;
    }
    fn_1_161E0(node, set->root);
    fn_1_E3F4(node);
    set->size--;
}

static inline void M727_TreeRotR(M727_TREENODE *x, M727_TREENODE **root)
{
    M727_TREENODE *y = x->left;
    if (*root == x) {
        *root = y;
    }
    x->left = y->right;
    if (y->right) {
        y->right->parentColor = (u32)x | (y->right->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M727_TREE_PARENT(x)->left) {
        M727_TREE_PARENT(x)->left = y;
    }
    else {
        M727_TREE_PARENT(x)->right = y;
    }
    y->right = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

static inline void M727_TreeRotL(M727_TREENODE *x, M727_TREENODE **root)
{
    M727_TREENODE *y = x->right;
    if (*root == x) {
        *root = y;
    }
    x->right = y->left;
    if (y->left) {
        y->left->parentColor = (u32)x | (y->left->parentColor & 1);
    }
    y->parentColor = (x->parentColor & ~1) | (y->parentColor & 1);
    if (x == M727_TREE_PARENT(x)->left) {
        M727_TREE_PARENT(x)->left = y;
    }
    else {
        M727_TREE_PARENT(x)->right = y;
    }
    y->left = x;
    x->parentColor = (u32)y | (x->parentColor & 1);
}

/* Unlinks z from the tree whose root is given and restores the red-black rules. */
void fn_1_161E0(M727_TREENODE *z, M727_TREENODE *root)
{
    M727_TREENODE *y = z;
    M727_TREENODE *x;
    M727_TREENODE *xParent;
    M727_TREENODE *w;
    M727_TREENODE *zParent;
    u32 color;

    if (y->left == NULL) {
        x = y->right;
    }
    else if (y->right == NULL) {
        x = y->left;
    }
    else {
        y = M727_TreeMin(y->right);
        x = y->right;
    }
    zParent = M727_TREE_PARENT(z);
    if (y != z) {
        M727_SET_PARENT(z->left, y);
        y->left = z->left;
        if (y != z->right) {
            xParent = M727_TREE_PARENT(y);
            if (x) {
                M727_SET_PARENT(x, xParent);
            }
            xParent->left = x;
            y->right = z->right;
            M727_SET_PARENT(z->right, y);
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
            M727_SET_PARENT(x, xParent);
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
    if (M727_TREE_RED(z)) {
        return;
    }
    while (x != root && (x == NULL || !M727_TREE_RED(x))) {
        if (x == xParent->left) {
            w = xParent->right;
            if (M727_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                M727_TreeRotL(xParent, &root);
                w = xParent->right;
            }
            if ((w->left == NULL || !M727_TREE_RED(w->left)) && (w->right == NULL || !M727_TREE_RED(w->right))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M727_TREE_PARENT(xParent);
            }
            else {
                if (w->right == NULL || !M727_TREE_RED(w->right)) {
                    if (w->left) {
                        w->left->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    M727_TreeRotR(w, &root);
                    w = xParent->right;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->right) {
                    w->right->parentColor &= ~1;
                }
                M727_TreeRotL(xParent, &root);
                break;
            }
        }
        else {
            w = xParent->left;
            if (M727_TREE_RED(w)) {
                w->parentColor &= ~1;
                xParent->parentColor |= 1;
                M727_TreeRotR(xParent, &root);
                w = xParent->left;
            }
            if ((w->right == NULL || !M727_TREE_RED(w->right)) && (w->left == NULL || !M727_TREE_RED(w->left))) {
                w->parentColor |= 1;
                x = xParent;
                xParent = M727_TREE_PARENT(xParent);
            }
            else {
                if (w->left == NULL || !M727_TREE_RED(w->left)) {
                    if (w->right) {
                        w->right->parentColor &= ~1;
                    }
                    w->parentColor |= 1;
                    M727_TreeRotL(w, &root);
                    w = xParent->left;
                }
                w->parentColor = (w->parentColor & ~1) | (xParent->parentColor & 1);
                xParent->parentColor &= ~1;
                if (w->left) {
                    w->left->parentColor &= ~1;
                }
                M727_TreeRotR(xParent, &root);
                break;
            }
        }
    }
    if (x) {
        x->parentColor &= ~1;
    }
}

void *fn_1_16FC0(void *pair, s32 ch, M727_SET *set)
{
    M727_CHPAIR *p = pair;
    p->ch = ch;
    fn_1_15460(&p->set, set);
    return p;
}

M727_SET *fn_1_17018(M727_SET *set, s16 del)
{
    if (set) {
        if (set && set->root) {
            fn_1_14EC4(set, set->root);
        }
        if (del > 0) {
            fn_1_E3F4(set);
        }
    }
    return set;
}

void *fn_1_1709C(void *owner, s16 del)
{
    if (owner) {
        lbl_1_bss_C = NULL;
        if (del > 0) {
            fn_1_E3F4(owner);
        }
    }
    return owner;
}

M727_EVRECV *fn_1_170F8(M727_EVRECV *recv, s16 del)
{
    if (recv) {
        recv->vtbl = lbl_1_data_11E8;
        if (del > 0) {
            fn_1_E3F4(recv);
        }
    }
    return recv;
}


void fn_1_17150(void *alloc) { }
void fn_1_17154(void *alloc) { }
void fn_1_17158(void *alloc) { }
void fn_1_1715C(void *alloc) { }
void fn_1_17160(void *alloc) { }

void fn_1_17164(void *alloc, void *ptr)
{
    fn_1_E3F4(ptr);
}

void fn_1_1718C(void *alloc) { }

void fn_1_17190(void *alloc, void *ptr)
{
    fn_1_E3F4(ptr);
}

void fn_1_171B8(void *alloc, void *pair)
{
    fn_1_1323C(pair, -1);
}


void fn_1_171E4(void *alloc, M727_CHPAIR *dst, M727_CHPAIR *src)
{
    if (dst) {
        fn_1_17238(dst, src);
    }
}


void *fn_1_17238(M727_CHPAIR *dst, M727_CHPAIR *src)
{
    dst->ch = src->ch;
    fn_1_17284(&dst->set, &src->set);
    return dst;
}

M727_SET *fn_1_17284(M727_SET *dst, M727_SET *src)
{
    fn_1_15460(dst, src);
    return dst;
}

void fn_1_172C0(void *alloc, u32 *ptr, u32 *value)
{
    if (ptr) {
        *ptr = *value;
    }
}

void *fn_1_172F4(void *alloc, u32 num)
{
    void *ptr = fn_1_E2F4(num * 16);
    if (ptr == NULL) {
        fprintf(M727_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    return ptr;
}


void *fn_1_17358(M727_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_173E4(vec);
        if (vec->data) {
            fn_1_E3F4(vec->data);
        }
        if (del > 0) {
            fn_1_E3F4(vec);
        }
    }
    return vec;
}

void fn_1_173E4(M727_VECTOR *vec)
{
    vec->size = 0;
}

/* vector::assign(first, last) into an empty vector */
void fn_1_17440(M727_VECTOR *vec, M727_EVENT *first, M727_EVENT *last, u8 *alloc)
{
    u32 num = last - first;
    if (num) {
        M727_EVENT *data;
        u32 i;
        if (num > 0x0FFFFFFF) {
            fprintf(M727_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_E2F4(num * sizeof(M727_EVENT));
        if (data == NULL) {
            fprintf(M727_STDERR, "Memory allocation failure");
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

void fn_1_175C0(M727_VECTOR *vec, M727_EVENT *pos, s32 num, M727_EVENT *value)
{
    M727_VectorInsert(vec, pos, num, value, sizeof(M727_EVENT), 0x0FFFFFFF);
}

/* priority_queue::pop */
void fn_1_17CC4(M727_EVQUEUE *queue)
{
    u8 comp = queue->comp;
    M727_EVENT *data = queue->events.data;
    fn_1_17FE8(data, data + queue->events.size, &comp);
    queue->events.size--;
}

/* priority_queue::push */
void fn_1_17D48(M727_EVQUEUE *queue, M727_EVENT *event)
{
    u8 comp;
    M727_EVENT *data;
    fn_1_175C0(&queue->events, (M727_EVENT *)queue->events.data + queue->events.size, 1, event);
    comp = queue->comp;
    data = queue->events.data;
    fn_1_17EC0(data, data + queue->events.size, &comp);
}

M727_EVQUEUE *fn_1_17DDC(M727_EVQUEUE *queue, u8 *comp, M727_VECTOR *src)
{
    u8 alloc;
    u8 heapComp;
    M727_EVENT *data;
    queue->events.cap = 0;
    queue->events.size = 0;
    queue->events.data = NULL;
    data = src->data;
    fn_1_17440(&queue->events, data, data + src->size, &alloc);
    queue->comp = *comp;
    heapComp = queue->comp;
    data = queue->events.data;
    fn_1_1810C(data, data + queue->events.size, &heapComp);
    return queue;
}

/* push_heap: the earliest time on top. */
void fn_1_17EC0(M727_EVENT *first, M727_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 hole;
    s32 parent;
    M727_EVENT value;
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
void fn_1_17FE8(M727_EVENT *first, M727_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    M727_EVENT value;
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
        fn_1_18294(first, num, 0, &value, comp);
    }
}

/* make_heap */
void fn_1_1810C(M727_EVENT *first, M727_EVENT *last, u8 *comp)
{
    s32 num = last - first;
    s32 parent;
    if (num < 2) {
        return;
    }
    for (parent = (num - 2) / 2;; parent--) {
        s32 child = 2 * parent + 2;
        M727_EVENT value;
        if (child == num || first[child].time > first[child - 1].time) {
            child--;
        }
        if (first[parent].time > first[child].time) {
            value = first[parent];
            first[parent] = first[child];
            fn_1_18294(first, num, child, &value, comp);
        }
        if (parent == 0) {
            break;
        }
    }
}

/* Sifts value down from hole. */
void fn_1_18294(M727_EVENT *first, s32 len, s32 hole, M727_EVENT *value, u8 *comp)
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

M727_GOBJMAN *lbl_1_bss_7C;


void *lbl_1_data_1268[4] = { NULL, NULL, fn_1_184A0, NULL };

void *fn_1_18380(void *a, void *b)
{
    return b;
}

void fn_1_18388(char *msg)
{
    fprintf(M727_STDERR, msg);
    fn_800F6464();
}

/* CEventListener: a list node in the game object manager under its event id. */
M727_LISTENER *fn_1_183C4(M727_LISTENER *obj, s32 eventId)
{
    fn_1_1A958(&obj->node);
    obj->vtbl = lbl_1_data_1268;
    obj->eventId = eventId;
    fn_1_18848(lbl_1_bss_7C, obj);
    return obj;
}

M727_LISTENER *fn_1_18448(M727_LISTENER *obj, s16 del)
{
    if (obj) {
        fn_1_1A964(&obj->node, 0);
        if (del > 0) {
            fn_1_E3F4(obj);
        }
    }
    return obj;
}

M727_LISTENER *fn_1_184A0(M727_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_1268;
        if (obj) {
            fn_1_1A964(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_E3F4(obj);
        }
    }
    return obj;
}

M727_GOBJMAN *fn_1_1850C(M727_GOBJMAN *man)
{
    u8 comp[6];
    lbl_1_bss_7C = man;
    fn_1_19D00(&man->lists, &comp[4], &comp[5]);
    fn_1_1A300(&man->pre, &comp[2], &comp[3]);
    fn_1_1A300(&man->post, &comp[0], &comp[1]);
    return man;
}

M727_TREE *fn_1_18598(M727_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_19D40(map, map->root);
        }
        if (del > 0) {
            fn_1_E3F4(map);
        }
    }
    return map;
}

/* Deletes every object still registered, then the lists and the hooks. */
M727_GOBJMAN *fn_1_1861C(M727_GOBJMAN *man, s16 del)
{
    if (man) {
        M727_TREENODE *it = man->lists.leftmost;
        M727_TREENODE *end = M727_TREE_END(&man->lists);
        while (it != end) {
            M727_LINKNODE *head = it->value;
            M727_LINKNODE *head2;
            while (!(head->next == head && head->next == head->prev)) {
                M727_LISTENER *obj = (M727_LISTENER *)head->prev;
                if (obj) {
                    ((void *(*)(M727_LISTENER *, s16))obj->vtbl[2])(obj, 1);
                }
            }
            head2 = it->value;
            if (head2) {
                fn_1_1A964(head2, 0);
                fn_1_E3F4(head2);
            }
            fn_1_14498(&it);
        }
        if (&man->post && &man->post && man->post.root) {
            fn_1_19D40(&man->post, man->post.root);
        }
        if (&man->pre && &man->pre && man->pre.root) {
            fn_1_19D40(&man->pre, man->pre.root);
        }
        if (man && man && man->lists.root) {
            fn_1_19740(&man->lists, man->lists.root);
        }
        if (man) {
            lbl_1_bss_7C = NULL;
        }
        if (del > 0) {
            fn_1_E3F4(man);
        }
    }
    return man;
}

/* Adds obj to the list of its event id, making the list the first time. */
void fn_1_18848(M727_GOBJMAN *man, M727_LISTENER *obj)
{
    M727_TREENODE *it;
    s32 id = obj->eventId;
    fn_1_192BC(&it, &man->lists, &id);
    if (it == M727_TREE_END(&man->lists)) {
        M727_LINKNODE *head = fn_1_E2F4(sizeof(M727_LINKNODE));
        M727_TREEPAIR pair;
        M727_INSRESULT result;
        if (head) {
            fn_1_1A958(head);
        }
        pair.key = obj->eventId;
        pair.value = head;
        fn_1_19BAC(&result, &man->lists, &pair);
        it = result.node;
    }
    fn_1_1AA1C(&obj->node, it->value);
}

void fn_1_18930(M727_LINKNODE *node)
{
    M727_LISTENER *obj = (M727_LISTENER *)node;
    ((void (*)(M727_LISTENER *))obj->vtbl[3])(obj);
}

/* Runs one event id: its pre hook, every object's update, its post hook. */
void fn_1_18964(M727_GOBJMAN *man, M727_TREEPAIR *pair)
{
    s32 id = pair->key;
    M727_TREENODE *it;
    if (fn_1_18F1C(id)) {
        fn_1_19634(&it, &man->pre, &id);
        if (it != M727_TREE_END(&man->pre)) {
            ((void (*)(void))fn_1_193C8(&man->pre, &id)->value)();
        }
        fn_1_1A7A8(pair->value, fn_1_18930);
        fn_1_19634(&it, &man->post, &id);
        if (it != M727_TREE_END(&man->post)) {
            ((void (*)(void))fn_1_193C8(&man->post, &id)->value)();
        }
    }
}

/* Runs every event id in order. */
void fn_1_18AD0(void)
{
    M727_GOBJMAN *man = lbl_1_bss_7C;
    M727_TREENODE *it = man->lists.leftmost;
    M727_TREENODE *end = M727_TREE_END(&man->lists);
    while (it != end) {
        fn_1_18964(man, (M727_TREEPAIR *)&it->key);
        fn_1_14498(&it);
    }
}

static inline void M727_HookSet(M727_TREE *map, s32 id, void (*func)(void))
{
    if (func == NULL) {
        fn_1_194F0(map, &id);
    }
    else {
        M727_TREENODE *it;
        fn_1_19634(&it, map, &id);
        if (it == M727_TREE_END(map)) {
            M727_TREEPAIR pair;
            M727_INSRESULT result;
            pair.key = id;
            pair.value = func;
            fn_1_1A1AC(&result, map, &pair);
        }
        else {
            fn_1_193C8(map, &id)->value = func;
        }
    }
}

void fn_1_18C80(s32 id, void (*func)(void))
{
    M727_HookSet(&lbl_1_bss_7C->pre, id, func);
}

void fn_1_18D88(s32 id, void (*func)(void))
{
    M727_HookSet(&lbl_1_bss_7C->post, id, func);
}

static inline M727_LINKNODE *M727_ListGet(s32 id)
{
    M727_GOBJMAN *man = lbl_1_bss_7C;
    M727_TREENODE *it;
    fn_1_192BC(&it, &man->lists, &id);
    if (it == M727_TREE_END(&man->lists)) {
        return NULL;
    }
    return it->value;
}

M727_LINKNODE *fn_1_18E90(s32 id)
{
    return M727_ListGet(id);
}

/* Number of objects with the event id. */
s32 fn_1_18F1C(s32 id)
{
    M727_LINKNODE *head = M727_ListGet(id);
    M727_LINKNODE *node;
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
void fn_1_19010(s32 id, M727_VECTOR *out)
{
    M727_LINKNODE *head;
    M727_LINKNODE *node;
    out->size = 0;
    head = M727_ListGet(id);
    if (head) {
        for (node = head->next; node != head; node = node->next) {
            fn_1_10434(out, (u32 *)out->data + out->size, 1, (u32 *)&node);
        }
    }
}

M727_TREE *fn_1_19140(M727_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_19D40(map, map->root);
        }
        if (del > 0) {
            fn_1_E3F4(map);
        }
    }
    return map;
}

M727_TREE *fn_1_191BC(M727_TREE *map, s16 del)
{
    if (map) {
        if (map && map->root) {
            fn_1_19740(map, map->root);
        }
        if (del > 0) {
            fn_1_E3F4(map);
        }
    }
    return map;
}

M727_TREE *fn_1_19240(M727_TREE *map, s16 del)
{
    if (map) {
        if (map->root) {
            fn_1_19740(map, map->root);
        }
        if (del > 0) {
            fn_1_E3F4(map);
        }
    }
    return map;
}

/* map<s32, ...>::find */
static inline void M727_MapFindS32(M727_TREENODE **result, M727_TREE *map, s32 *key)
{
    M727_TREENODE *node = map->root;
    M727_TREENODE *lower = M727_TREE_END(map);
    while (node) {
        if (!((s32)node->key < *key)) {
            lower = node;
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    if (lower == M727_TREE_END(map) || *key < (s32)lower->key) {
        *result = M727_TREE_END(map);
    }
    else {
        *result = lower;
    }
}

/* map<s32, ...>::insert: the parent for a new key, or the node holding it. */
static inline M727_TREENODE *M727_MapInsertPosS32(M727_TREE *map, s32 key, M727_TREENODE **parentp, u8 *leftp, u8 *leftmostp)
{
    M727_TREENODE *found = NULL;
    M727_TREENODE *parent = M727_TREE_END(map);
    M727_TREENODE *node = map->root;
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

void fn_1_192BC(M727_TREENODE **result, M727_TREE *map, s32 *key)
{
    M727_MapFindS32(result, map, key);
}

/* operator[] */
M727_TREEPAIR *fn_1_193C8(M727_TREE *map, s32 *key)
{
    M727_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M727_TREENODE *found = M727_MapInsertPosS32(map, *key, &parent, &left, &leftmost);
    if (found == NULL) {
        M727_TREEPAIR pair;
        pair.key = *key;
        pair.value = NULL;
        return (M727_TREEPAIR *)&fn_1_1A4A8(map, parent, left, leftmost, &pair)->key;
    }
    return (M727_TREEPAIR *)&found->key;
}

/* erase(key) */
u8 fn_1_194F0(M727_TREE *map, s32 *key)
{
    M727_TREENODE *it;
    M727_MapFindS32(&it, map, key);
    if (it == M727_TREE_END(map)) {
        return 0;
    }
    fn_1_1A610(map, &it);
    return 1;
}

void fn_1_19634(M727_TREENODE **result, M727_TREE *map, s32 *key)
{
    M727_MapFindS32(result, map, key);
}


void fn_1_19740(M727_TREE *map, M727_TREENODE *node)
{
    if (node->left) {
        fn_1_19740(map, node->left);
    }
    if (node->right) {
        fn_1_19740(map, node->right);
    }
    fn_1_E3F4(node);
}

void *fn_1_19BA0(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_19BA8(void *tree)
{
    return tree;
}

void fn_1_19BAC(M727_INSRESULT *result, M727_TREE *map, M727_TREEPAIR *pair)
{
    M727_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M727_TREENODE *found = M727_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1A340(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_19D00(M727_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M727_TREE_END(map);
}

void fn_1_19D40(M727_TREE *map, M727_TREENODE *node)
{
    if (node->left) {
        fn_1_19D40(map, node->left);
    }
    if (node->right) {
        fn_1_19D40(map, node->right);
    }
    fn_1_E3F4(node);
}

void *fn_1_1A1A0(void *tree)
{
    return (u8 *)tree + 4;
}

void *fn_1_1A1A8(void *tree)
{
    return tree;
}

void fn_1_1A1AC(M727_INSRESULT *result, M727_TREE *map, M727_TREEPAIR *pair)
{
    M727_TREENODE *parent;
    u8 left;
    u8 leftmost;
    M727_TREENODE *found = M727_MapInsertPosS32(map, pair->key, &parent, &left, &leftmost);
    if (found == NULL) {
        result->node = fn_1_1A4A8(map, parent, left, leftmost, pair);
        result->inserted = TRUE;
    }
    else {
        result->node = found;
        result->inserted = FALSE;
    }
}

void fn_1_1A300(M727_TREE *map, u8 *comp, u8 *alloc)
{
    map->size = 0;
    map->root = NULL;
    map->comp = *comp;
    map->leftmost = M727_TREE_END(map);
}

static inline M727_TREENODE *M727_MapNodeNew(M727_TREE *map, M727_TREENODE *parent, u8 left, u8 leftmost, M727_TREEPAIR *pair)
{
    M727_TREENODE *node;
    if (map->size > (u32)-2) {
        fprintf(M727_STDERR, "tree::insert length error\n");
        fn_800F6464();
    }
    node = fn_1_E2F4(sizeof(M727_TREENODE));
    if (node == NULL) {
        fprintf(M727_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (&node->key) {
        node->key = pair->key;
        node->value = pair->value;
    }
    M727_TreeLink(&map->size, &map->root, &map->leftmost, parent, left, leftmost, node);
    return node;
}

M727_TREENODE *fn_1_1A340(M727_TREE *map, M727_TREENODE *parent, u8 left, u8 leftmost, M727_TREEPAIR *pair)
{
    return M727_MapNodeNew(map, parent, left, leftmost, pair);
}

M727_TREENODE *fn_1_1A4A8(M727_TREE *map, M727_TREENODE *parent, u8 left, u8 leftmost, M727_TREEPAIR *pair)
{
    return M727_MapNodeNew(map, parent, left, leftmost, pair);
}

/* erase(iterator) */
void fn_1_1A610(M727_TREE *map, M727_TREENODE **it)
{
    M727_TREENODE *node = *it;
    if (*it == map->leftmost) {
        *it = M727_TreeNext(*it);
        map->leftmost = *it;
    }
    fn_1_161E0(node, map->root);
    fn_1_E3F4(node);
    map->size--;
}

void *fn_1_1A74C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_7C = NULL;
        if (del > 0) {
            fn_1_E3F4(obj);
        }
    }
    return obj;
}

/* Calls func on every node; each node is moved back to the list first, so func may unlink it. */
void fn_1_1A7A8(M727_LINKNODE *list, void (*func)(M727_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M727_LINKNODE tmp;
        fn_1_1A958(&tmp);
        fn_1_1AA4C(list, &tmp);
        while (!(tmp.next == &tmp && tmp.next == tmp.prev)) {
            M727_LINKNODE *node = tmp.next;
            fn_1_1A9C8(node);
            fn_1_1AA1C(node, list);
            func(node);
        }
        fn_1_1A964(&tmp, 0);
    }
}

M727_LINKNODE *fn_1_1A898(M727_LINKNODE *node, s16 del)
{
    if (node) {
        fn_1_1A964(node, 0);
        if (del > 0) {
            fn_1_E3F4(node);
        }
    }
    return node;
}

void fn_1_1A8F0(void *alloc) { }
void fn_1_1A8F4(void *alloc) { }
void fn_1_1A8F8(void *alloc) { }
void fn_1_1A8FC(void *alloc) { }

void fn_1_1A900(void *alloc, void *ptr)
{
    fn_1_E3F4(ptr);
}

void fn_1_1A928(void *alloc) { }

void fn_1_1A92C(void *alloc, void *ptr)
{
    fn_1_E3F4(ptr);
}

void fn_1_1A954(void *alloc) { }

/* linknode: an empty list points at itself */
void fn_1_1A958(M727_LINKNODE *node)
{
    node->prev = node;
    node->next = node;
}









M727_LINKNODE *fn_1_1A964(M727_LINKNODE *node, s16 del)
{
    if (node) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        if (del > 0) {
            fn_1_E3F4(node);
        }
    }
    return node;
}

void fn_1_1A9C8(M727_LINKNODE *node)
{
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = node;
    node->prev = node;
}

/* Links node right after head. */
void fn_1_1A9EC(M727_LINKNODE *node, M727_LINKNODE *head)
{
    node->prev = head;
    node->next = head->next;
    head->next->prev = node;
    head->next = node;
}

/* Links node right before head (the end of the list). */
void fn_1_1AA1C(M727_LINKNODE *node, M727_LINKNODE *head)
{
    node->next = head;
    node->prev = head->prev;
    head->prev->next = node;
    head->prev = node;
}

/* Moves every node of src to the end of dst. */
void fn_1_1AA4C(M727_LINKNODE *src, M727_LINKNODE *dst)
{
    if (!(src->next == src && src->next == src->prev)) {
        M727_LINKNODE *first = src->next;
        M727_LINKNODE *last = src->prev;
        src->next = src;
        src->prev = src;
        first->prev = dst->prev;
        last->next = dst;
        dst->prev->next = first;
        dst->prev = last;
    }
}


/* list::sort(comp) */
void fn_1_1AAD4(M727_LINKNODE *list, u8 (*comp)(M727_LINKNODE *, M727_LINKNODE *))
{
    if (!(list->next == list && list->next == list->prev)) {
        M727_LINKNODE *node;
        M727_LINKNODE *prev;
        list->prev->next = NULL;
        node = fn_1_1AB8C(comp, list->next);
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
M727_LINKNODE *fn_1_1AB8C(u8 (*comp)(M727_LINKNODE *, M727_LINKNODE *), M727_LINKNODE *list)
{
    M727_LINKNODE *second;
    if (list == NULL) {
        return NULL;
    }
    if (list->next == NULL) {
        return list;
    }
    second = fn_1_1B234(&list);
    list = fn_1_1AB8C(comp, list);
    second = fn_1_1AB8C(comp, second);
    return fn_1_1B288(comp, list, second);
}

/* Splits the chain in half and returns the second half. */
M727_LINKNODE *fn_1_1B234(M727_LINKNODE **list)
{
    M727_LINKNODE *fast = *list;
    M727_LINKNODE *second;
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

M727_LINKNODE *fn_1_1B288(u8 (*comp)(M727_LINKNODE *, M727_LINKNODE *), M727_LINKNODE *a, M727_LINKNODE *b)
{
    M727_LINKNODE head;
    M727_LINKNODE *tail = &head;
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

M727_MGCORE *lbl_1_bss_10;
u8 lbl_1_bss_EC;
u8 lbl_1_bss_ED;
s32 lbl_1_bss_E4;

void *lbl_1_data_12F8[6] = { NULL, NULL, fn_1_1B744, NULL, fn_1_1C1F8, NULL };


#define M727_GW_MGNO (*(u16 *)((u8 *)&GwSystem + 0x40))

/* The minigame_core event list (as m756/m748). */
M727_DTORLINK lbl_1_bss_C8;
M727_LINKNODE lbl_1_bss_D4;
s32 lbl_1_bss_DC;
M727_LINKNODE *fn_1_1B5F8(M727_LINKNODE *vec, s16 del);

static inline M727_LISTENER *M727_ListFirst(void)
{
    M727_LINKNODE *node = lbl_1_bss_D4.prev;
    M727_LINKNODE *n = node;
    return (M727_LISTENER *)n;
}

/* from m756DLL/lib:fn_1_1DF24 */
void fn_1_1B334(s32 ch)
{
    M727_LISTENER *it = M727_ListFirst();
    M727_LINKNODE *end = &lbl_1_bss_D4;

    lbl_1_bss_DC = ch;
    while ((M727_LINKNODE *)it != end) {
        it->eventId |= 1 << ch;
        ((void (*)(M727_LISTENER *, s32))it->vtbl[3])(it, ch);
        {
            M727_LINKNODE *next = it->node.prev;
            it = (M727_LISTENER *)next;
        }
    }
}

/* from m756DLL/lib:fn_1_1DFBC */
BOOL fn_1_1B3CC(void)
{
    M727_LISTENER *it = M727_ListFirst();
    M727_LINKNODE *end = &lbl_1_bss_D4;

    while ((M727_LINKNODE *)it != end) {
        s32 ch = lbl_1_bss_DC;
        if (it->eventId & (1 << ch)) {
            return FALSE;
        }
        {
            M727_LINKNODE *next = it->node.prev;
            it = (M727_LISTENER *)next;
        }
    }
    return TRUE;
}

/* from m756DLL/lib:fn_1_1E048 */
void fn_1_1B458(void)
{
    M727_LISTENER *it = M727_ListFirst();
    M727_LINKNODE *end = &lbl_1_bss_D4;

    while ((M727_LINKNODE *)it != end) {
        ((void (*)(M727_LISTENER *))it->vtbl[4])(it);
        {
            M727_LINKNODE *next = it->node.prev;
            it = (M727_LISTENER *)next;
        }
    }
}

/* from m756DLL/lib:fn_1_1E0B8 */
void fn_1_1B4C8(void)
{
    u8 empty;

    do {
        M727_LINKNODE *node = lbl_1_bss_D4.next;
        M727_LISTENER *last = (M727_LISTENER *)node;
        if (last) {
            last = ((M727_LISTENER * (*)(M727_LISTENER *, s16)) last->vtbl[2])(last, 1);
        }
        empty = 0;
        if (lbl_1_bss_D4.prev == &lbl_1_bss_D4 && lbl_1_bss_D4.prev == lbl_1_bss_D4.next) {
            empty = 1;
        }
    } while (!empty);
}

/* from m784DLL/lib:fn_1_F724 */
s32 fn_1_1B590(void)
{
    return lbl_1_bss_DC;
}

/* from m756DLL/lib:fn_1_1E190 */
void fn_1_1B5A0(void)
{
    M727_LINKNODE *head = &lbl_1_bss_D4;
    fn_1_1A958(head);
    fn_1_E124(head, (void (*)(void *, s32))fn_1_1B5F8, &lbl_1_bss_C8);
}

/* from m777DLL/lib:fn_1_1052C: the event list head's destructor */
M727_LINKNODE *fn_1_1B5F8(M727_LINKNODE *vec, s16 del)
{
    if (vec) {
        fn_1_1A964(vec, 0);
        if (del > 0) {
            fn_1_E3F4(vec);
        }
    }
    return vec;
}

/* from m777DLL/lib:fn_1_A6B8 */
void fn_1_1B650(void) { }

M727_LISTENER *fn_1_1B654(M727_LISTENER *obj, s16 del);
void *lbl_1_data_12E0[6] = { NULL, NULL, fn_1_1B654, NULL, fn_1_1B650, NULL };

/* from m781DLL/lib:fn_1_1AFCC */
M727_LISTENER *fn_1_1B654(M727_LISTENER *obj, s16 del)
{
    if (obj) {
        obj->vtbl = lbl_1_data_12E0;
        if (obj) {
            fn_1_1A964(&obj->node, 0);
        }
        if (del > 0) {
            fn_1_E3F4(obj);
        }
    }
    return obj;
}

M727_MGCORE *fn_1_1B6C0(M727_MGCORE *core)
{
    s32 i;
    lbl_1_bss_10 = core;
    core->vtbl = lbl_1_data_12F8;
    core->timer = 0;
    core->retVal = 1;
    fn_1_24B90();
    for (i = 0; i < 8; i++) {
        core->players[i] = -1;
    }
    return core;
}

/* On a minigame that is not a 1-player one, the players listed as winners get unk32 = 10. */
M727_MGCORE *fn_1_1B744(M727_MGCORE *core, s16 del)
{
    if (core) {
        core->vtbl = lbl_1_data_12F8;
        if (MgDataTbl[M727_GW_MGNO].type != 3) {
            M727_MGCORE *cur = lbl_1_bss_10;
            s32 i;
            for (i = 0; i < 8; i++) {
                s32 player = cur->players[i];
                if (player >= 0 && !_CheckFlag(0x10010)) {
                    GwPlayer[player].unk32 = 10;
                }
            }
        }
        if (core) {
            lbl_1_bss_10 = NULL;
        }
        if (del > 0) {
            fn_1_E3F4(core);
        }
    }
    return core;
}

void fn_1_1B84C(M727_MGCORE *core, s32 objMax, s32 prio)
{
    OMOBJMAN *objman = omInitObjMan(objMax, prio);
    omGameSysInit(objman);
    ((void (*)(M727_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_1B94C);
}

void fn_1_1B8D0(M727_MGCORE *core)
{
    OMOBJMAN *objman = MgActorObjectSetup();
    ((void (*)(M727_MGCORE *, OMOBJMAN *))core->vtbl[3])(core, objman);
    omAddObjEx(objman, 0, 0, 0, -1, fn_1_1B94C);
}

/* Leave the music playing on exit. */
void fn_1_1B938(void)
{
    lbl_1_bss_ED = 1;
}

void fn_1_1B94C(OMOBJ *obj)
{
    if (omSysExitReq && !WipeCheckEnd()) {
        fn_1_1C008();
        if (!lbl_1_bss_ED) {
            HuAudFadeOut(1000);
        }
        obj->objFunc = fn_1_1BA5C;
    }
    else {
        fn_1_1B9F0(lbl_1_bss_10);
    }
}

static inline u8 M727_CoreUpdate(M727_MGCORE *core)
{
    u8 done;
    ((void (*)(M727_MGCORE *))core->vtbl[4])(core);
    done = FALSE;
    if (core->timer > 0 && --core->timer == 0) {
        done = TRUE;
    }
    return done;
}

u8 fn_1_1B9F0(M727_MGCORE *core)
{
    return M727_CoreUpdate(core);
}

void fn_1_1BA5C(OMOBJ *obj)
{
    M727_MGCORE *core = lbl_1_bss_10;
    if (WipeCheckEnd()) {
        M727_CoreUpdate(core);
    }
    else {
        s32 ret;
        ((void (*)(M727_MGCORE *))core->vtbl[5])(core);
        if (core) {
            ((void *(*)(M727_MGCORE *, s16))core->vtbl[2])(core, 1);
        }
        CharModelKill(-1);
        if (!lbl_1_bss_EC) {
            ret = 1;
        }
        else {
            ret = core->retVal;
        }
        omOvlReturnEx(ret, 1);
    }
}

/* Adds a winner. */
void fn_1_1BB58(s32 player)
{
    s32 *players = lbl_1_bss_10->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (players[i] < 0) {
            players[i] = player;
            break;
        }
    }
}

BOOL fn_1_1BBCC(s32 player)
{
    s32 *players = lbl_1_bss_10->players;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (player == players[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_1BC40(void)
{
    M727_MGCORE *core = lbl_1_bss_10;
    core->gmesId = GMesCreate(2, 0);
}

void fn_1_1BCA0(void)
{
    M727_MGCORE *core = lbl_1_bss_10;
    core->gmesId = GMesCreate(2, 1);
}

BOOL fn_1_1BD00(void)
{
    M727_MGCORE *core = lbl_1_bss_10;
    BOOL done = FALSE;
    if (!GMesStatGet(-1) && core->timer == 0) {
        done = TRUE;
    }
    return done;
}

/* Shows the winners, sorted by team then by player. */
void fn_1_1BD7C(void)
{
    M727_MGCORE *core = lbl_1_bss_10;
    s32 *players;
    s32 num;
    s32 i;
    s32 j;
    s32 charNo[8];
    core->timer = lbl_1_bss_E4;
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

void fn_1_1BF5C(s32 mes)
{
    if (!_CheckFlag(0x10010)) {
        M727_MGCORE *core = lbl_1_bss_10;
        core->gmesId = GMesCreate(14, mes);
        HuAudJinglePlay(0x67);
    }
}

void fn_1_1BFDC(void)
{
    WipeCreate(1, 5, 60);
}

void fn_1_1C008(void)
{
    WipeCreate(2, 0, 60);
}

void fn_1_1C034(void)
{
    lbl_1_bss_EC = 1;
    omSysExitReq = 1;
}

void fn_1_1C058(void) { }

/* Fades out to black and waits on the thread. */
void fn_1_1C05C(M727_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0, 60);
    while (WipeCheckEnd()) {
        fn_1_24D64(thread, 0);
    }
}

void fn_1_1C0BC(M727_THREAD *thread)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(1, 5, 60);
    while (WipeCheckEnd()) {
        fn_1_24D64(thread, 0);
    }
}

void *fn_1_1C11C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_10 = NULL;
        if (del > 0) {
            fn_1_E3F4(obj);
        }
    }
    return obj;
}


s32 lbl_1_bss_E0;
s32 lbl_1_bss_E8;

void fn_1_1C178(void)
{
    lbl_1_bss_E0 = fn_1_F4(2);
    lbl_1_bss_E4 = fn_1_E0(3.5);
    lbl_1_bss_E8 = fn_1_E0(3.5);
}

void fn_1_1C1F8(M727_MGCORE *core) { }






u8 lbl_1_bss_F0;
u8 lbl_1_bss_F1;

/* Applies the global model attributes (no shadow, no fog) to a new model. */
static inline void M727_ModelAttrInit(M727_MODEL *model)
{
    if (lbl_1_bss_F0) {
        fn_1_1C9DC(model, 0x4000);
    }
    if (lbl_1_bss_F1) {
        fn_1_1C9DC(model, 0x40000040);
        fn_1_1C9DC(model, 0x40000001);
    }
}


/* Angles: degrees to and from 16-bit binary angles (m781's copies use radians). */
#define M727_DEG2ANG 182.04444444444445
#define M727_ANG2DEG 0.0054931640625
static inline s32 M727_DegToAng(float rad)
{
    return (s32)(M727_DEG2ANG * rad);
}

static inline s32 M727_AngWrap(s32 ang)
{
    return (s32)(u16)(ang - 0x8000) - 0x8000;
}

static inline float M727_AngToDeg(s32 ang)
{
    return M727_ANG2DEG * ang;
}

/* from m781DLL/game:fn_1_360C */
float fn_1_1C1FC(float a, float b)
{
    s32 angA = M727_DegToAng(a);
    s32 angB = M727_DegToAng(b);
    s32 diff = M727_AngWrap(angA - angB);
    return M727_AngToDeg(diff);
}

/* from m781DLL/game:fn_1_36C4 */
float fn_1_1C2B4(float a, float b, float max)
{
    s32 angA = M727_DegToAng(a);
    s32 angB = M727_DegToAng(b);
    float diff = M727_AngToDeg(M727_AngWrap(angA - angB));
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

void fn_1_1C418(M727_MODEL *model)
{
    M727_ModelAttrInit(model);
}

M727_MODEL *fn_1_1C494(M727_MODEL *model, void *data)
{
    model->id = Hu3DModelCreate(data);
    M727_ModelAttrInit(model);
    return model;
}


M727_MODEL *fn_1_1C530(M727_MODEL *model, u32 dataNum)
{
    model->id = -1;
    fn_1_1C574(model, dataNum);
    return model;
}

void fn_1_1C574(M727_MODEL *model, u32 dataNum)
{
    fn_1_1C994(model, Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, 2)));
    M727_ModelAttrInit(model);
}

M727_MODEL *fn_1_1C614(M727_MODEL *model, HU3D_MODEL_HOOK func)
{
    model->id = Hu3DHookFuncCreate(func);
    M727_ModelAttrInit(model);
    return model;
}

/* Character model flag by model type. */
s32 fn_1_1C6B0(s32 type)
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

M727_MODEL *fn_1_1C71C(M727_MODEL *model, s32 charNo, s32 type)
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
    M727_ModelAttrInit(model);
    return model;
}

M727_MODEL *fn_1_1C830(M727_MODEL *model, M727_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M727_ModelAttrInit(model);
    return model;
}

M727_MODEL *fn_1_1C8E0(M727_MODEL *model, M727_MODEL *src)
{
    model->id = Hu3DModelLink(src->id);
    M727_ModelAttrInit(model);
    return model;
}

void fn_1_1C994(M727_MODEL *model, s16 id)
{
    if (model->id >= 0) {
        Hu3DModelKill(model->id);
    }
    model->id = id;
}

void fn_1_1C9DC(M727_MODEL *model, u32 attr)
{
    Hu3DModelAttrSet(model->id, attr);
}

void fn_1_1CA14(M727_MODEL *model, u32 attr)
{
    Hu3DModelAttrReset(model->id, attr);
}

u32 fn_1_1CA4C(M727_MODEL *model)
{
    return Hu3DModelAttrGet(model->id);
}

void fn_1_1CA80(M727_MODEL *model, M727_XFORMOBJ *obj)
{
    s16 id = model->id;
    Hu3DModelPosSet(id, obj->pos.x, obj->pos.y, obj->pos.z);
    Hu3DModelRotSet(id, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(id, obj->scale.x, obj->scale.y, obj->scale.z);
}

void fn_1_1CAFC(M727_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosSet(model->id, pos->x, pos->y, pos->z);
}

void fn_1_1CB44(M727_MODEL *model, HuVecF *pos)
{
    Hu3DModelPosGet(model->id, pos);
}

void fn_1_1CB8C(M727_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotSet(model->id, rot->x, rot->y, rot->z);
}

void fn_1_1CBD4(M727_MODEL *model, HuVecF *rot)
{
    Hu3DModelRotGet(model->id, rot);
}

void fn_1_1CC1C(M727_MODEL *model, float rotY)
{
    Hu3DModelRotSet(model->id, 0.0f, rotY, 0.0f);
}

float fn_1_1CC6C(M727_MODEL *model)
{
    HuVecF rot;
    Hu3DModelRotGet(model->id, &rot);
    return rot.y;
}

void fn_1_1CCA8(M727_MODEL *model, HuVecF *scale)
{
    Hu3DModelScaleSet(model->id, scale->x, scale->y, scale->z);
}

void fn_1_1CCF0(M727_MODEL *model, float scale)
{
    Hu3DModelScaleSet(model->id, scale, scale, scale);
}

void fn_1_1CD38(M727_MODEL *model, float tpLvl)
{
    Hu3DModelTPLvlSet(model->id, tpLvl);
}

void fn_1_1CD70(M727_MODEL *model, s16 layer)
{
    Hu3DModelLayerSet(model->id, layer);
}

void fn_1_1CDA8(M727_MODEL *model, u16 camBit)
{
    Hu3DModelCameraSet(model->id, camBit);
}

u8 fn_1_1CDE0(M727_MODEL *model, u16 camBit)
{
    return Hu3DModelCameraInfoSet(model->id, camBit) != 0;
}

s16 fn_1_1CE2C(M727_MODEL *model, char *objName, Vec *pos, Vec *dir, GXColor *color)
{
    s16 lightId = Hu3DModelLightIdGet(model->id, objName);
    return Hu3DGLightParamGet(lightId, pos, dir, color);
}

/* Returns the number of lights the model has. */
s32 fn_1_1CE94(M727_MODEL *model, u8 dynamic)
{
    return Hu3DModelLightInfoSet(model->id, !dynamic);
}

void fn_1_1CED8(M727_MODEL *model, HuVecF *amb)
{
    HU3D_MODEL *data = &Hu3DData[model->id];
    data->ambR = amb->x;
    data->ambG = amb->y;
    data->ambB = amb->z;
}

void fn_1_1CF1C(M727_MODEL *model, void *hookData)
{
    Hu3DData[model->id].hookData = hookData;
}

MtxPtr fn_1_1CF3C(M727_MODEL *model)
{
    return Hu3DData[model->id].mtx;
}

void fn_1_1CF5C(M727_MODEL *model, Mtx mtx)
{
    MtxPtr src = Hu3DData[model->id].mtx;
    PSMTXCopy(mtx, src);
}

void fn_1_1CFC4(M727_MODEL *model, char *objName, Mtx mtx)
{
    Hu3DModelObjMtxGet(model->id, objName, mtx);
}

HSF_OBJECT *fn_1_1D008(M727_MODEL *model, char *objName)
{
    return Hu3DModelObjPtrGet(model->id, objName);
}

static inline void M727_ModelObjNames(M727_MODEL *model, M727_VECTOR *out)
{
    out->size = 0;
    if (model->id >= 0) {
        HSF_DATA *hsf = Hu3DData[model->id].hsf;
        HSF_OBJECT *obj = hsf->object;
        s32 i;
        for (i = 0; i < hsf->objectNum; i++, obj++) {
            fn_1_10434(out, (u32 *)out->data + out->size, 1, (u32 *)obj);
        }
    }
}

/* Lists the names of the model's objects. */
void fn_1_1D054(M727_MODEL *model, M727_VECTOR *out)
{
    M727_ModelObjNames(model, out);
}


/* Lists the names of the model's objects but one. */
void fn_1_1D100(M727_MODEL *model, M727_VECTOR *out, char *exclude)
{
    M727_VECTOR names;
    names.cap = 0;
    names.size = 0;
    names.data = NULL;
    fn_1_1033C(&names, 1, &exclude);
    fn_1_1D2B8(model, out, &names);
    if (names.data) {
        fn_1_E3F4(names.data);
    }
}

M727_VECTOR *fn_1_1D198(M727_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_E3F4(vec->data);
        }
        if (del > 0) {
            fn_1_E3F4(vec);
        }
    }
    return vec;
}

M727_VECTOR *fn_1_1D22C(M727_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_E3F4(vec->data);
        }
        if (del > 0) {
            fn_1_E3F4(vec);
        }
    }
    return vec;
}


/* Lists the names of the model's objects that are not in exclude. */
void fn_1_1D2B8(M727_MODEL *model, M727_VECTOR *out, M727_VECTOR *exclude)
{
    u32 i;
    M727_ModelObjNames(model, out);
    if (out->size && exclude->size) {
        for (i = 0; i < exclude->size; i++) {
            char **it;
            for (it = out->data; it != (char **)out->data + out->size; it++) {
                if (strcmp(((char **)exclude->data)[i], *it) == 0) {
                    it = fn_1_1E040(out, it) - 1;
                }
            }
        }
    }
}

void fn_1_1D434(M727_MODEL *model)
{
    Hu3DModelShadowSet(model->id);
}

#define M727_OBJ_SCALE(obj) ((HuVecF *)((u8 *)(obj) + 0x34))

void fn_1_1D464(M727_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData |= 0x400;
}

void fn_1_1D4C8(M727_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x400;
}

void fn_1_1D52C(M727_MODEL *model)
{
    Hu3DModelShadowReset(model->id);
}


void fn_1_1D55C(M727_MODEL *model)
{
    Hu3DModelShadowMapSet(model->id);
}

void fn_1_1D58C(M727_MODEL *model, char *objName)
{
    Hu3DModelShadowMapObjSet(model->id, objName);
}

void fn_1_1D5C4(M727_MODEL *model)
{
    Hu3DModelShadowMapReset(model->id);
}

void fn_1_1D5F4(M727_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    *(u32 *)obj->constData &= ~0x8;
}

void fn_1_1D658(M727_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags |= 0x400;
}

void fn_1_1D6B8(M727_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    obj->flags &= ~0x400;
}

/* Hides an object (flag 0x400 and scale 0). */
void fn_1_1D718(M727_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags |= 0x400;
    scale = M727_OBJ_SCALE(obj);
    scale->x = 0.0f;
    scale->y = 0.0f;
    scale->z = 0.0f;
}

void fn_1_1D7AC(M727_MODEL *model, char *objName)
{
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model->id, objName);
    HuVecF *scale;
    obj->flags &= ~0x400;
    scale = M727_OBJ_SCALE(obj);
    scale->x = 1.0f;
    scale->y = 1.0f;
    scale->z = 1.0f;
}

void fn_1_1D840(M727_MODEL *model, char *objName, HuVecF *pos)
{
    Hu3DModelObjPosGet(model->id, objName, pos);
}

void fn_1_1D890(M727_MODEL *model, float time)
{
    Hu3DMotionTimeSet(model->id, time);
}

void fn_1_1D8C8(M727_MODEL *model, float time)
{
    Hu3DMotionOverlayTimeSet(model->id, time);
}

void fn_1_1D900(M727_MODEL *model, float time)
{
    Hu3DMotionShapeTimeSet(model->id, time);
}

void fn_1_1D938(M727_MODEL *model, float start, float end)
{
    if (Hu3DMotionShiftIDGet(model->id) < 0) {
        Hu3DMotionStartEndSet(model->id, start, end);
    }
    else {
        Hu3DMotionShiftStartEndSet(model->id, start, end);
    }
}

float fn_1_1D9B0(M727_MODEL *model)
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

float fn_1_1DA34(M727_MODEL *model)
{
    return Hu3DMotionOverlayTimeGet(model->id);
}

float fn_1_1DA68(M727_MODEL *model)
{
    return Hu3DMotionShapeTimeGet(model->id);
}

float fn_1_1DA9C(M727_MODEL *model)
{
    return Hu3DMotionMaxTimeGet(model->id);
}

float fn_1_1DAD0(M727_MODEL *model)
{
    return Hu3DMotionOverlayMaxTimeGet(model->id);
}

float fn_1_1DB04(M727_MODEL *model)
{
    return Hu3DMotionShapeMaxTimeGet(model->id);
}

/* Motion speed, in frames per frame or (perSecond) frames per second. */
void fn_1_1DB38(M727_MODEL *model, float speed, u8 perSecond)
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

void fn_1_1DC40(M727_MODEL *model, float speed, u8 perSecond)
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

BOOL fn_1_1DCE0(M727_MODEL *model)
{
    BOOL end = FALSE;
    if (Hu3DMotionShiftIDGet(model->id) < 0 && Hu3DMotionEndCheck(model->id)) {
        end = TRUE;
    }
    return end;
}

/* Shape motion end check (a looping shape motion never ends). */
u8 fn_1_1DD48(M727_MODEL *model)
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

u8 fn_1_1DE70(M727_MODEL *model)
{
    return Hu3DMotionOverlayEndCheck(model->id) != 0;
}

void fn_1_1DEB4(M727_MODEL *model)
{
    Hu3DMotionCalc(model->id);
}

void fn_1_1DEE4(M727_MODEL *model)
{
    Hu3DMotionOverlayReset(model->id);
}

void fn_1_1DF14(M727_MODEL *model, char *objName, u32 attr)
{
    Hu3DMotionNoMotSet(model->id, objName, attr);
}

void fn_1_1DF54(M727_MODEL *model, char *objName, s16 hookId)
{
    Hu3DModelHookSet(model->id, objName, hookId);
}

void fn_1_1DF94(M727_MODEL *model)
{
    Hu3DModelHookReset(model->id);
}

/* Moves model id to an object's position on this model. */
void fn_1_1DFC4(M727_MODEL *model, char *objName, s16 id)
{
    HuVecF pos;
    Hu3DModelObjPosGet(model->id, objName, &pos);
    Hu3DModelPosSet(id, pos.x, pos.y, pos.z);
}

void fn_1_1E018(void)
{
    lbl_1_bss_F0 = 1;
}

void fn_1_1E02C(void)
{
    lbl_1_bss_F1 = 1;
}


/* from m781DLL/lib:fn_1_20920 */
char **fn_1_1E040(M727_VECTOR *vec, char **pos)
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

/* ---- a model with its own loaded motions (M727_MOTMODEL) ---- */
M727_MOTMODEL *fn_1_1E0D0(M727_MOTMODEL *mm, u32 dataNum)
{
    fn_1_1C530(&mm->model, dataNum);
    mm->mots.cap = 0;
    mm->mots.size = 0;
    mm->mots.data = NULL;
    return mm;
}

M727_VECTOR *fn_1_1E13C(M727_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        if (vec != NULL) {
            fn_1_1EFE4(vec, 0);
        }
        if (del > 0) {
            fn_1_E3F4(vec);
        }
    }
    return vec;
}

M727_VECTOR *fn_1_1E19C(M727_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        fn_1_1EFE4(vec, 0);
        if (del > 0) {
            fn_1_E3F4(vec);
        }
    }
    return vec;
}

M727_MOTMODEL *fn_1_1E1F4(M727_MOTMODEL *mm, M727_MODEL *src)
{
    fn_1_1C8E0(&mm->model, src);
    mm->mots.cap = 0;
    mm->mots.size = 0;
    mm->mots.data = NULL;
    return mm;
}

M727_MOTMODEL *fn_1_1E260(M727_MOTMODEL *mm, s16 del)
{
    if (mm != NULL) {
        if (&mm->mots != NULL) {
            fn_1_1EFE4(&mm->mots, 0);
        }
        if (mm != NULL) {
            fn_1_1C994(&mm->model, -1);
        }
        if (del > 0) {
            fn_1_E3F4(mm);
        }
    }
    return mm;
}

/* Loads a joint motion for the model and remembers it. */
void fn_1_1E2EC(M727_MOTMODEL *mm, u32 dataNum)
{
    void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
    s16 motId = Hu3DJointMotion(mm->model.id, data);
    M727_MOTENT ent;
    ent.dataNum = dataNum;
    ent.motId = motId;
    fn_1_1E9AC(&mm->mots, (M727_MOTENT *)mm->mots.data + mm->mots.size, 1, &ent);
}

void fn_1_1E388(M727_MOTMODEL *mm, u32 *list, s32 num)
{
    u32 *end = list + num;
    u32 *p;
    for (p = list; p != end; p++) {
        u32 dataNum = *p;
        void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
        s16 motId = Hu3DJointMotion(mm->model.id, data);
        M727_MOTENT ent;
        ent.dataNum = dataNum;
        ent.motId = motId;
        fn_1_1E9AC(&mm->mots, (M727_MOTENT *)mm->mots.data + mm->mots.size, 1, &ent);
    }
}

/* Plays the motion (loading it first if needed) unless it is already playing. */
void fn_1_1E44C(M727_MOTMODEL *mm, u32 dataNum, u32 attr)
{
    s16 cur = Hu3DMotionEndCheck(mm->model.id) ? -1 : Hu3DMotionIDGet(mm->model.id);
    s16 motId = fn_1_1E830(mm, dataNum);
    if (motId != cur) {
        u32 set;
        u32 reset;
        Hu3DMotionSet(mm->model.id, motId);
        Hu3DMotionSpeedSet(mm->model.id, 1.0f);
        set = attr & (HU3D_MOTATTR | 7);
        reset = (~attr & (HU3D_MOTATTR | 7)) | HU3D_MOTATTR;
        fn_1_1CA14(&mm->model, reset);
        fn_1_1C9DC(&mm->model, set);
    }
}

/* Blends into the motion unless it is already playing or being blended to. */
void fn_1_1E540(M727_MOTMODEL *mm, u32 dataNum, float start, float end, u32 attr)
{
    s16 cur = Hu3DMotionEndCheck(mm->model.id) ? -1 : Hu3DMotionIDGet(mm->model.id);
    s16 shift = Hu3DMotionShiftIDGet(mm->model.id);
    s16 target = shift > 0 ? shift : cur;
    s16 motId = fn_1_1E830(mm, dataNum);
    if (motId != target) {
        fn_1_1C9DC(&mm->model, HU3D_MOTATTR | 2);
        Hu3DMotionShiftSet(mm->model.id, motId, end, start, attr);
        Hu3DMotionShiftSpeedSet(mm->model.id, 1.0f);
    }
}

void fn_1_1E654(M727_MOTMODEL *mm, u32 dataNum)
{
    Hu3DMotionOverlaySet(mm->model.id, fn_1_1E830(mm, dataNum));
    Hu3DMotionOverlaySpeedSet(mm->model.id, 1.0f);
}

void fn_1_1E6CC(M727_MOTMODEL *mm, u32 dataNum, u32 attr)
{
    Hu3DMotionShapeSet(mm->model.id, fn_1_1E830(mm, dataNum));
    Hu3DMotionShapeSpeedSet(mm->model.id, 1.0f);
    fn_1_1CA14(&mm->model, HU3D_MOTATTR | 0x1C0);
    fn_1_1C9DC(&mm->model, attr & (HU3D_MOTATTR | 0x1C0));
    if ((attr & ~HU3D_MOTATTR) & (HU3D_MOTATTR | 0x100)) {
        fn_1_1D900(&mm->model, fn_1_1DB04(&mm->model));
    }
}

void fn_1_1E79C(M727_MOTMODEL *mm, u32 dataNum, u16 attr)
{
    Hu3DMotionAttrSet(fn_1_1E830(mm, dataNum), attr);
}

u8 fn_1_1E7D8(M727_MOTMODEL *mm)
{
    return Hu3DMotionShiftIDGet(mm->model.id) < 0;
}

/* find_if predicate: the entry for this data number. */
u8 fn_1_1E81C(M727_MOTENT *ent, u32 dataNum)
{
    return ent->dataNum == dataNum;
}

/* The motion id for a data number, loading the motion the first time. */
s16 fn_1_1E830(M727_MOTMODEL *mm, u32 dataNum)
{
    M727_MOTENT *ent = mm->mots.data;
    M727_MOTENT *end = (M727_MOTENT *)mm->mots.data + mm->mots.size;
    u8 (*pred)(M727_MOTENT *, u32) = fn_1_1E81C;

    while (ent != end && !pred(ent, dataNum)) {
        ent++;
    }
    if (ent == end) {
        void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
        M727_MOTENT newEnt;
        newEnt.dataNum = dataNum;
        newEnt.motId = Hu3DJointMotion(mm->model.id, data);
        fn_1_1E9AC(&mm->mots, (M727_MOTENT *)mm->mots.data + mm->mots.size, 1, &newEnt);
        return ((M727_MOTENT *)mm->mots.data)[mm->mots.size - 1].motId;
    }
    return ent->motId;
}

/* vector<M727_MOTENT>::insert(pos, num, value) */
void fn_1_1E9AC(M727_VECTOR *vec, M727_MOTENT *pos, u32 num, M727_MOTENT *value)
{
    M727_VectorInsert(vec, pos, num, value, sizeof(M727_MOTENT), 0x1FFFFFFF);
}

M727_VECTOR *fn_1_1EFE4(M727_VECTOR *vec, s16 del)
{
    if (vec != NULL) {
        fn_1_1F070(vec);
        if (vec->data != NULL) {
            fn_1_E3F4(vec->data);
        }
        if (del > 0) {
            fn_1_E3F4(vec);
        }
    }
    return vec;
}

void fn_1_1F070(M727_VECTOR *vec)
{
    vec->size = 0;
}

/* vector<char *>::erase */

/* ---- mt19937.cpp ---- */

static const u32 lbl_1_rodata_758[2] = { 0, 0x9908B0DF };

void fn_1_1F0CC(M727_MT *mt, u32 seed)
{
    mt->mt[0] = seed;
    for (mt->index = 1; mt->index < 624; mt->index++) {
        mt->mt[mt->index] = 1812433253 * (mt->mt[mt->index - 1] ^ (mt->mt[mt->index - 1] >> 30)) + mt->index;
    }
}

void fn_1_1F140(M727_MT *mt, u32 *key, u32 keyLen)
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

static inline u32 M727_MTNext(M727_MT *mt)
{
    u32 y;
    if (mt->index >= 624) {
        u32 kk;
        for (kk = 0; kk < 624 - 397; kk++) {
            y = (mt->mt[kk] & 0x80000000) | (mt->mt[kk + 1] & 0x7FFFFFFF);
            mt->mt[kk] = mt->mt[kk + 397] ^ (y >> 1) ^ lbl_1_rodata_758[y & 1];
        }
        for (; kk < 623; kk++) {
            y = (mt->mt[kk] & 0x80000000) | (mt->mt[kk + 1] & 0x7FFFFFFF);
            mt->mt[kk] = mt->mt[kk + (397 - 624)] ^ (y >> 1) ^ lbl_1_rodata_758[y & 1];
        }
        y = (mt->mt[623] & 0x80000000) | (mt->mt[0] & 0x7FFFFFFF);
        mt->mt[623] = mt->mt[396] ^ (y >> 1) ^ lbl_1_rodata_758[y & 1];
        mt->index = 0;
    }
    y = mt->mt[mt->index++];
    y ^= (y >> 11);
    y ^= (y << 7) & 0x9D2C5680;
    y ^= (y << 15) & 0xEFC60000;
    y ^= (y >> 18);
    return y;
}

u32 fn_1_1F304(M727_MT *mt)
{
    return M727_MTNext(mt);
}

s32 fn_1_1F490(M727_MT *mt)
{
    return M727_MTNext(mt) >> 1;
}

/* [0, 1] */
float fn_1_1F628(M727_MT *mt)
{
    return 2.3283064e-10f * (float)M727_MTNext(mt);
}

/* [0, 1) */
float fn_1_1F7EC(M727_MT *mt)
{
    return 2.3283064e-10f * (float)M727_MTNext(mt);
}

/* (0, 1) */
float fn_1_1F9B0(M727_MT *mt)
{
    return 2.3283064e-10f * (0.5f + (float)M727_MTNext(mt));
}

/* [0, 1) with 53-bit resolution */
double fn_1_1FB84(M727_MT *mt)
{
    u32 a = M727_MTNext(mt) >> 5;
    u32 b = M727_MTNext(mt) >> 6;
    return 1.1102230246251565e-16 * (67108864.0 * a + b);
}

/* [0, 1) with 23-bit resolution */
float fn_1_1FEFC(M727_MT *mt)
{
    return 1.1920929e-07f * (float)(M727_MTNext(mt) >> 9);
}

/* ---- the player object (random.cpp holds the rest) ---- */


/* Pad number, or -1 for a computer player. */
static inline s32 M727_PlayerPad(M727_PLAYER *player)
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

/* TRUE when every human player's pad is unplugged or has rumble on. */


/* vector<u16>(num, value) */


/* ---- random.cpp ---- */

M727_MT lbl_1_bss_F8;

static const u32 lbl_1_rodata_7A8[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };

s16 lbl_1_data_139A = 0;

u8 lbl_1_data_1398 = TRUE;

M727_PLAYER *fn_1_200CC(M727_PLAYER *player, s32 playerNo, s32 type)
{
    fn_1_2018C(player, playerNo);
    fn_1_11AE0(&player->chr, GwPlayerConf[playerNo].charNo, type);
    return player;
}

M727_PLAYER *fn_1_20134(M727_PLAYER *player, s16 del)
{
    if (player) {
        fn_1_11C7C(&player->chr, 0);
        if (del > 0) {
            fn_1_E3F4(player);
        }
    }
    return player;
}

void fn_1_2018C(M727_PLAYER *player, s32 playerNo)
{
    player->playerNo = playerNo;
}

s32 fn_1_20194(M727_PLAYER *player)
{
    s32 pad;
    if (fn_1_20234(player)) {
        pad = -1;
    }
    else {
        pad = GwPlayerConf[player->playerNo].padNo;
    }
    return pad;
}

s16 fn_1_201FC(M727_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].charNo;
}

s16 fn_1_20218(M727_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].grpNo;
}

u8 fn_1_20234(M727_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].type != 0;
}

s16 fn_1_20260(M727_PLAYER *player)
{
    return GwPlayerConf[player->playerNo].comDif;
}

void fn_1_2027C(M727_PLAYER *player, s32 kind, s16 time)
{
    if (lbl_1_data_1398) {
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

BOOL fn_1_2034C(void)
{
    M727_VECTOR pads;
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
    fn_1_21124(&pads, 4, (u16 *)&lbl_1_data_139A);
    pads.size = 0;
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].type == 0) {
            fn_1_21220(&pads, (s16 *)pads.data + pads.size, 1, &GwPlayerConf[i].padNo);
        }
    }
    num = pads.size;
    if (num <= 0) {
        if (pads.data) {
            fn_1_E3F4(pads.data);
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
        fn_1_E3F4(pads.data);
    }
    return result;
}

M727_VECTOR *fn_1_20504(M727_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && vec->data) {
            fn_1_E3F4(vec->data);
        }
        if (del > 0) {
            fn_1_E3F4(vec);
        }
    }
    return vec;
}

M727_VECTOR *fn_1_20598(M727_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_E3F4(vec->data);
        }
        if (del > 0) {
            fn_1_E3F4(vec);
        }
    }
    return vec;
}

u16 fn_1_20624(M727_PLAYER *player)
{
    s32 pad = M727_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtn[pad];
}

u16 fn_1_206D4(M727_PLAYER *player)
{
    s32 pad = M727_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtnDown[pad];
}

u16 fn_1_20784(M727_PLAYER *player)
{
    s32 pad = M727_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadBtnRep[pad];
}

float fn_1_20834(M727_PLAYER *player)
{
    s32 pad = M727_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadStkXf[pad];
}

float fn_1_208FC(M727_PLAYER *player)
{
    s32 pad = M727_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadStkYf[pad];
}

float fn_1_209C4(M727_PLAYER *player)
{
    s32 pad = M727_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadSubStkXf[pad];
}

float fn_1_20A8C(M727_PLAYER *player)
{
    s32 pad = M727_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadSubStkYf[pad];
}

float fn_1_20B54(M727_PLAYER *player)
{
    s32 pad = M727_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadTrigLf[pad];
}

float fn_1_20C1C(M727_PLAYER *player)
{
    s32 pad = M727_PlayerPad(player);
    return (pad < 0) ? 0.0f : HuPadTrigRf[pad];
}

u8 fn_1_20CE4(M727_PLAYER *player)
{
    s32 pad = M727_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStk[pad];
}

u8 fn_1_20D90(M727_PLAYER *player)
{
    s32 pad = M727_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStkRep[pad];
}

u8 fn_1_20E3C(M727_PLAYER *player)
{
    s32 pad = M727_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadDStkDown[pad];
}

u16 fn_1_20EE8(M727_PLAYER *player)
{
    s32 pad = M727_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadStkDirGet(pad);
}

u16 fn_1_20F94(M727_PLAYER *player)
{
    s32 pad = M727_PlayerPad(player);
    return (pad < 0) ? 0 : HuPadSubStkDirGet(pad);
}

float fn_1_21040(M727_PLAYER *player)
{
    return CharModelHeightGet(GwPlayerConf[player->playerNo].charNo);
}

void fn_1_21090(u8 on)
{
    lbl_1_data_1398 = on;
}

M727_VECTOR *fn_1_210A0(M727_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec->data) {
            fn_1_E3F4(vec->data);
        }
        if (del > 0) {
            fn_1_E3F4(vec);
        }
    }
    return vec;
}

void fn_1_21124(M727_VECTOR *vec, u32 num, u16 *value)
{
    if (num) {
        u16 *data;
        if (num > 0x7FFFFFFF) {
            fprintf(M727_STDERR, "vector length error\n");
            fn_800F6464();
        }
        data = fn_1_E2F4(num * 2);
        if (data == NULL) {
            fprintf(M727_STDERR, "Memory allocation failure");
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

void fn_1_21220(M727_VECTOR *vec, s16 *pos, s32 num, s16 *value)
{
    M727_VectorInsert(vec, pos, num, value, sizeof(s16), 0x7FFFFFFF);
}

void fn_1_215D0(u32 seed)
{
    fn_1_1F0CC(&lbl_1_bss_F8, seed);
}

s32 fn_1_21600(void)
{
    return fn_1_1F490(&lbl_1_bss_F8);
}

/* [0, max) */
s32 fn_1_21628(s32 max)
{
    s32 value;
    if (max == 0) {
        value = 0;
    }
    else {
        value = fn_1_1F490(&lbl_1_bss_F8) % max;
    }
    return value;
}

float fn_1_21684(void)
{
    return fn_1_1FEFC(&lbl_1_bss_F8);
}

float fn_1_216AC(float max)
{
    return max * fn_1_1FB84(&lbl_1_bss_F8);
}

float fn_1_216E4(float min, float max)
{
    return min + (max - min) * fn_1_1F628(&lbl_1_bss_F8);
}

void fn_1_21734(void)
{
    fn_1_1F0CC(&lbl_1_bss_F8, 5489);
}

/* The library's static initialisers and its one finaliser, in target order. */
__declspec(section ".ctors") static void (*const lbl_1_lib_ctors[])(void) = {
    fn_1_1B5A0, fn_1_1C178, fn_1_21734,
};
__declspec(section ".dtors") static void (*const lbl_1_lib_dtors[])(void) = {
    fn_1_E14C,
};
