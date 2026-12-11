#include "REL/m744Dll.h"

M744_CAMERA lbl_1_bss_684[4];
OMOBJ *lbl_1_bss_680;

static inline float fn_1_sqrtf(float x)
{
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}

void fn_1_B16C(OMOBJMAN *objman, s32 prio)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_684[i].flag = 0;
    }
    lbl_1_bss_680 = omAddObjEx(objman, prio, 0, 0, -1, fn_1_BB38);
}

s32 fn_1_B1F4(s32 no, HuVecF *pos, HuVecF *target)
{
    M744_CAMERA *cam = &lbl_1_bss_684[no];
    if (cam->flag & 4) {
        return -1;
    }
    memset(cam, 0, sizeof(M744_CAMERA));
    cam->bit = (u16)(1 << no);
    Hu3DCameraCreate(cam->bit);
    Hu3DCameraScissorSet(cam->bit, 0, 0, 640, 480);
    Hu3DCameraViewportSet(cam->bit, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    fn_1_B36C(no, *pos);
    fn_1_B488(no, *target);
    fn_1_B72C(no);
    fn_1_BA08(no);
    cam->flag = 0;
    fn_1_BAF8(no, 4);
    cam->func = NULL;
    cam->arg = NULL;
    return no;
}

void fn_1_B36C(s32 no, HuVecF pos)
{
    lbl_1_bss_684[no].pos = pos;
    fn_1_BAF8(no, 2);
}

void fn_1_B3D4(s32 no, float x, float y, float z)
{
    lbl_1_bss_684[no].pos.x = x;
    lbl_1_bss_684[no].pos.y = y;
    lbl_1_bss_684[no].pos.z = z;
    fn_1_BAF8(no, 2);
}

HuVecF fn_1_B45C(s32 no)
{
    return lbl_1_bss_684[no].pos;
}

void fn_1_B488(s32 no, HuVecF target)
{
    lbl_1_bss_684[no].target = target;
    fn_1_BAF8(no, 2);
}

void fn_1_B4F0(s32 no, float x, float y, float z)
{
    lbl_1_bss_684[no].target.x = x;
    lbl_1_bss_684[no].target.y = y;
    lbl_1_bss_684[no].target.z = z;
    fn_1_BAF8(no, 2);
}

HuVecF fn_1_B578(s32 no)
{
    return lbl_1_bss_684[no].target;
}

void fn_1_B5A4(s32 no)
{
    M744_CAMERA *cam = &lbl_1_bss_684[no];
    cam->pos.x = cam->target.x + cam->dist * cos(M_PI * cam->rotX / 180.0) * sin(M_PI * cam->rotY / 180.0);
    cam->pos.y = cam->target.y + cam->dist * sin(M_PI * cam->rotX / 180.0);
    cam->pos.z = cam->target.z + cam->dist * cos(M_PI * cam->rotX / 180.0) * cos(M_PI * cam->rotY / 180.0);
    fn_1_BB18(no, 1);
    fn_1_BAF8(no, 2);
}

void fn_1_B72C(s32 no)
{
    M744_CAMERA *cam = &lbl_1_bss_684[no];
    HuVecF dir;
    HuVecF axisX = { 1.0f, 0.0f, 0.0f };
    HuVecF axisY = { 0.0f, 1.0f, 0.0f };
    dir.x = cam->target.x - cam->pos.x;
    dir.y = cam->target.y - cam->pos.y;
    dir.z = cam->target.z - cam->pos.z;
    cam->dist = fn_1_sqrtf(dir.z * dir.z + (dir.x * dir.x + dir.y * dir.y));
    PSVECNormalize(&dir, &dir);
    cam->rotX = 180.0f * acosf(PSVECDotProduct(&axisY, &dir)) / M_PI - 90.0;
    cam->rotY = 180.0f * acosf(PSVECDotProduct(&axisX, &dir)) / M_PI - 90.0;
}

void fn_1_BA08(s32 no)
{
    M744_CAMERA *cam = &lbl_1_bss_684[no];
    HuVecF dir;
    HuVecF side;
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    PSVECSubtract(&cam->pos, &cam->target, &dir);
    PSVECNormalize(&dir, &dir);
    PSVECCrossProduct(&up, &dir, &side);
    PSVECNormalize(&side, &side);
    PSVECCrossProduct(&dir, &side, &cam->up);
    PSVECNormalize(&cam->up, &cam->up);
    Hu3DCameraPosSet(cam->bit, cam->pos.x, cam->pos.y, cam->pos.z, cam->up.x, cam->up.y, cam->up.z, cam->target.x, cam->target.y, cam->target.z);
    fn_1_BB18(no, 2);
}

void fn_1_BAF8(s32 no, u32 flag)
{
    lbl_1_bss_684[no].flag |= flag;
}

void fn_1_BB18(s32 no, u32 flag)
{
    lbl_1_bss_684[no].flag &= ~flag;
}

void fn_1_BB38(OMOBJ *obj)
{
    M744_CAMERA *cam = lbl_1_bss_684;
    s32 i;
    for (i = 0; i < 4; i++, cam++) {
        if (cam->flag & 4) {
            if (cam->flag & 8) {
                cam->time++;
                cam->func(i, cam->time, cam->maxTime, cam->arg);
                if (cam->time >= cam->maxTime) {
                    if (cam->flag & 0x10) {
                        cam->time = 0;
                    }
                    else {
                        fn_1_BB18(i, 8);
                    }
                }
            }
            if (cam->flag & 1) {
                fn_1_B5A4(i);
            }
            if (cam->flag & 2) {
                fn_1_BA08(i);
            }
        }
    }
}

float fn_1_BE8C(s32 no)
{
    return lbl_1_bss_684[no].dist;
}

void fn_1_BEA4(s32 no, float dist)
{
    lbl_1_bss_684[no].dist = dist;
    fn_1_BAF8(no, 1);
}

float fn_1_BED8(s32 no)
{
    return lbl_1_bss_684[no].rotX;
}

void fn_1_BEF0(s32 no, float rotX)
{
    lbl_1_bss_684[no].rotX = rotX;
    fn_1_BAF8(no, 1);
}

float fn_1_BF24(s32 no)
{
    return lbl_1_bss_684[no].rotY;
}

void fn_1_BF3C(s32 no, float rotY)
{
    lbl_1_bss_684[no].rotY = rotY;
    fn_1_BAF8(no, 1);
}

void fn_1_BF70(s32 no, float fov, float near, float far, float aspect)
{
    M744_CAMERA *cam = &lbl_1_bss_684[no];
    Hu3DCameraPerspectiveSet(cam->bit, fov, near, far, aspect);
}

s32 fn_1_BFD4(s32 no)
{
    M744_CAMERA *cam = &lbl_1_bss_684[no];
    return cam->bit;
}

void fn_1_BFFC(s32 no, s32 maxTime, M744_CAMFUNC func, void *arg)
{
    M744_CAMERA *cam = &lbl_1_bss_684[no];
    cam->func = func;
    cam->time = 0;
    cam->maxTime = maxTime;
    cam->arg = arg;
    cam->flag |= 8;
}

s32 fn_1_C040(s32 no)
{
    return !(lbl_1_bss_684[no].flag & 8);
}

void fn_1_C064(M744_POOL *pool, s32 num, s32 size)
{
    M744_POOLNODE *node;
    s32 i;
    node = HuMemDirectMallocNum(HEAP_HEAP, num * sizeof(M744_POOLNODE), HU_MEMNUM_OVL);
    pool->nodes = node;
    pool->free = node;
    pool->head = NULL;
    pool->num = num;
    for (i = 0; i < num - 1; i++, node++) {
        node->pool = pool;
        node->prev = NULL;
        node->next = node + 1;
        node->data = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
        node->func = NULL;
        node->id = i;
    }
    node->pool = pool;
    node->prev = NULL;
    node->next = NULL;
    node->data = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    node->func = NULL;
    node->id = i;
}

s32 fn_1_C148(M744_POOL *pool)
{
    M744_POOLNODE *node = pool->free;
    if (node == NULL) {
        return -1;
    }
    pool->free = node->next;
    node->next = pool->head;
    if (node->next) {
        node->next->prev = node;
    }
    node->func = NULL;
    pool->head = node;
    return node->id;
}

void fn_1_C1A8(M744_POOL *pool, s32 id)
{
    if (id != -1) {
        fn_1_C1F4(&pool->nodes[id]);
    }
}

void fn_1_C1F4(M744_POOLNODE *node)
{
    M744_POOL *pool = node->pool;
    if (node->prev) {
        node->prev->next = node->next;
    }
    else {
        pool->head = node->next;
    }
    if (node->next) {
        node->next->prev = node->prev;
    }
    node->prev = NULL;
    node->next = pool->free;
    pool->free = node;
}

void *fn_1_C25C(M744_POOL *pool, s32 id)
{
    if (id == -1) {
        return NULL;
    }
    return pool->nodes[id].data;
}

s32 fn_1_C280(M744_POOL *pool, s32 id)
{
    M744_POOLNODE *node;
    for (node = pool->head; node; node = node->next) {
        if (node->id == id) {
            return 1;
        }
    }
    return 0;
}

s32 fn_1_C2C0(M744_POOL *pool)
{
    M744_POOLNODE *node;
    s32 num;
    for (node = pool->head, num = 0; node; node = node->next) {
        num++;
    }
    return num;
}

void fn_1_C2FC(M744_POOL *pool)
{
    M744_POOLNODE *node;
    s32 i;
    node = pool->nodes;
    for (i = 0; i < pool->num; i++, node++) {
        HuMemDirectFree(node->data);
    }
    HuMemDirectFree(pool->nodes);
}

void fn_1_C364(M744_POOL *pool)
{
    M744_POOLNODE *node;
    M744_POOLNODE *next;
    for (node = pool->head; node; node = next) {
        next = node->next;
        if (node->func && node->func(node->data)) {
            fn_1_C1F4(node);
        }
    }
}

void fn_1_C434(M744_POOL *pool, s32 id, M744_POOLFUNC func)
{
    if (id != -1) {
        pool->nodes[id].func = func;
    }
}
