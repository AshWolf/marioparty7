#include "REL/nomath.h"
#include "REL/m717dll.h"

/* Collision module: the body manager and the wall outlines that push bodies back. */

/* Sphere a against cylinder b on the xz plane. */
u8 fn_1_D1CC(M717_COLOBJ *a, M717_COLOBJ *b)
{
    HuVecF posA = a->pos;
    HuVecF posB = b->pos;
    HuVecF dir;
    float radiusA;
    float radiusB;

    posA.y = 0.0f;
    posB.y = 0.0f;
    radiusA = a->end.x;
    radiusB = b->end.x;
    PSVECSubtract(&posA, &posB, &dir);
    if (PSVECMag(&dir) > radiusA + radiusB) {
        return 0;
    }
    return 1;
}

/* Sphere a against cylinder b on the xy plane. */
u8 fn_1_D2A8(M717_COLOBJ *a, M717_COLOBJ *b)
{
    HuVecF posA = a->pos;
    HuVecF posB = b->pos;
    HuVecF dir;
    float radiusA;
    float radiusB;

    posA.z = 0.0f;
    posB.z = 0.0f;
    radiusA = a->end.x;
    radiusB = b->end.x;
    PSVECSubtract(&posA, &posB, &dir);
    if (PSVECMag(&dir) > radiusA + radiusB) {
        return 0;
    }
    return 1;
}

/* Sphere a against sphere b. */
u8 fn_1_D384(M717_COLOBJ *a, M717_COLOBJ *b)
{
    HuVecF posA = a->pos;
    HuVecF posB = b->pos;
    HuVecF dir;
    float radiusA;
    float radiusB;

    radiusA = a->end.x;
    radiusB = b->end.x;
    PSVECSubtract(&posA, &posB, &dir);
    if (PSVECMag(&dir) > radiusA + radiusB) {
        return 0;
    }
    return 1;
}

/* Sphere a on top of box b. */
u8 fn_1_D440(M717_COLOBJ *a, M717_COLOBJ *b)
{
    float bottom;
    float diff;

    if (!fn_1_D564(a, b)) {
        return 0;
    }
    bottom = a->pos.y - a->end.x;
    diff = bottom - b->pos.y;
    if (0.0f < diff) {
        return 0;
    }
    return 1;
}

/* Is pos inside the circle of c (xz plane)? */
u8 fn_1_D4E8(HuVecF *pos, M717_COLOBJ *c)
{
    float dx = pos->x - c->pos.x;
    float dz = pos->z - c->pos.z;
    float radius = c->end.x;

    if (dx * dx + dz * dz > radius * radius) {
        return 0;
    }
    return 1;
}

static inline u8 M717_PointInCircle(HuVecF *pos, M717_COLOBJ *c)
{
    float dx = pos->x - c->pos.x;
    float dz = pos->z - c->pos.z;
    float radius = c->end.x;

    if (dx * dx + dz * dz > radius * radius) {
        return 0;
    }
    return 1;
}

static inline float M717_Fabsf(float x)
{
    return fabs(x);
}

/* Does circle a (xz plane) touch the box edge from b->pos to b->end? */
u8 fn_1_D564(M717_COLOBJ *a, M717_COLOBJ *b)
{
    float cross;
    HuVecF edge;
    HuVecF ofs;
    HuVecF normal;
    HuVecF dir;
    HuVecF diff;
    HuVecF near;
    float dist;

    if (M717_PointInCircle(&b->pos, a)) {
        return 1;
    }
    if (M717_PointInCircle(&b->end, a)) {
        return 1;
    }
    cross = 0.0f;
    edge.x = edge.y = edge.z = 0.0f;
    ofs.x = ofs.y = ofs.z = 0.0f;
    normal.x = normal.y = normal.z = 0.0f;
    dir.x = dir.y = dir.z = 0.0f;
    diff.x = diff.y = diff.z = 0.0f;
    near.x = near.y = near.z = 0.0f;
    edge.x = b->end.x - b->pos.x;
    edge.z = b->end.z - b->pos.z;
    ofs.x = a->pos.x - b->pos.x;
    ofs.z = a->pos.z - b->pos.z;
    cross = edge.x * ofs.z + edge.z * ofs.x;
    if (0.0f == cross) {
        near.x = a->pos.x;
        near.z = a->pos.z;
    }
    else {
        normal.x = edge.z * cross;
        normal.z = -(edge.x * cross);
        fn_1_2D88(&normal, &dir);
        diff.x = b->pos.x - a->pos.x;
        diff.z = b->pos.z - a->pos.z;
        dist = M717_Fabsf(dir.x * diff.x + dir.z * diff.z);
        if (dist > a->end.x) {
            return 0;
        }
        near.x = a->pos.x + dir.x * dist;
        near.z = a->pos.z + dir.z * dist;
    }
    if (b->pos.x < near.x && near.x < b->end.x) {
        return 1;
    }
    if (b->end.x < near.x && near.x < b->pos.x) {
        return 1;
    }
    if (b->pos.z < near.z && near.z < b->end.z) {
        return 1;
    }
    if (b->end.z < near.z && near.z < b->pos.z) {
        return 1;
    }
    return 0;
}

M717_COLMAN *fn_1_D984(M717_COLMAN *this)
{
    memset(this, 0, sizeof(M717_COLMAN));
    return this;
}

s16 fn_1_D9C0(M717_COLMAN *this, M717_COLOBJ *obj)
{
    s32 i;

    for (i = 0; i < 30; i++) {
        if (!this->obj[i]) {
            break;
        }
    }
    if (i >= 30) {
        return -1;
    }
    this->obj[i] = obj;
    return i;
}

void fn_1_DA14(M717_COLMAN *this, s16 no)
{
    if (no < 0 || no >= 30) {
        return;
    }
    this->obj[no] = NULL;
}

static inline u8 M717_HitSphereCyl(M717_COLOBJ *a, M717_COLOBJ *b)
{
    HuVecF posA = a->pos;
    HuVecF posB = b->pos;
    HuVecF dir;
    float radiusA;
    float radiusB;

    posA.y = 0.0f;
    posB.y = 0.0f;
    radiusA = a->end.x;
    radiusB = b->end.x;
    PSVECSubtract(&posA, &posB, &dir);
    if (PSVECMag(&dir) > radiusA + radiusB) {
        return 0;
    }
    return 1;
}

static inline u8 M717_HitSphereCylXY(M717_COLOBJ *a, M717_COLOBJ *b)
{
    HuVecF posA = a->pos;
    HuVecF posB = b->pos;
    HuVecF dir;
    float radiusA;
    float radiusB;

    posA.z = 0.0f;
    posB.z = 0.0f;
    radiusA = a->end.x;
    radiusB = b->end.x;
    PSVECSubtract(&posA, &posB, &dir);
    if (PSVECMag(&dir) > radiusA + radiusB) {
        return 0;
    }
    return 1;
}

static inline u8 M717_HitSphere(M717_COLOBJ *a, M717_COLOBJ *b)
{
    HuVecF posA = a->pos;
    HuVecF posB = b->pos;
    HuVecF dir;
    float radiusA;
    float radiusB;

    radiusA = a->end.x;
    radiusB = b->end.x;
    PSVECSubtract(&posA, &posB, &dir);
    if (PSVECMag(&dir) > radiusA + radiusB) {
        return 0;
    }
    return 1;
}

static inline u8 M717_HitBoxTop(M717_COLOBJ *a, M717_COLOBJ *b)
{
    float bottom;
    float diff;

    if (!fn_1_D564(a, b)) {
        return 0;
    }
    bottom = a->pos.y - a->end.x;
    diff = bottom - b->pos.y;
    if (0.0f < diff) {
        return 0;
    }
    return 1;
}

/* Checks every pair of active bodies and sets their hit masks. */
void fn_1_DA44(M717_COLMAN *this)
{
    s32 i;
    s32 j;
    M717_COLOBJ *a;
    M717_COLOBJ *b;

    for (i = 0; i < 30; i++) {
        if (this->obj[i]) {
            this->obj[i]->checked = 0;
            this->obj[i]->hit = 0;
        }
    }
    for (i = 0; i < 30; i++) {
        a = this->obj[i];
        if (a && a->active && a->mask) {
            for (j = 0; j < 30; j++) {
                b = this->obj[j];
                if (b && !(a->checked & b->group) && b->active && i != j && (a->mask & b->group)) {
                    switch (a->type) {
                        case 0:
                            switch (b->type) {
                                case 0:
                                    if (M717_HitSphere(a, b) == 1) {
                                        a->hit |= b->group;
                                        b->hit |= a->group;
                                    }
                                    break;
                                case 1:
                                    if (M717_HitBoxTop(a, b) == 1) {
                                        a->hit |= b->group;
                                        b->hit |= a->group;
                                    }
                                    break;
                                case 2:
                                    if (M717_HitSphereCyl(a, b) == 1) {
                                        a->hit |= b->group;
                                        b->hit |= a->group;
                                    }
                                    break;
                                case 3:
                                    if (M717_HitSphereCylXY(a, b) == 1) {
                                        a->hit |= b->group;
                                        b->hit |= a->group;
                                    }
                                    break;
                            }
                            break;
                        case 1:
                            break;
                        case 2:
                            switch (b->type) {
                                case 2:
                                    if (M717_HitSphereCyl(a, b) == 1) {
                                        a->hit |= b->group;
                                        b->hit |= a->group;
                                    }
                                    break;
                            }
                            break;
                        case 3:
                            switch (b->type) {
                                case 3:
                                    if (M717_HitSphereCylXY(a, b) == 1) {
                                        a->hit |= b->group;
                                        b->hit |= a->group;
                                    }
                                    break;
                            }
                            break;
                    }
                    a->checked |= b->group;
                    b->checked |= a->group;
                }
            }
        }
    }
}

M717_WALL *fn_1_E0A0(M717_WALL *this)
{
    memset(this, 0, sizeof(M717_WALL));
    return this;
}

M717_WALL *fn_1_E0DC(M717_WALL *this, s16 del)
{
    if (this && del > 0) {
        fn_1_3E84(this);
    }
    return this;
}

/* Sets the wall outline: num segments, each from pt[i * 2] to pt[i * 2 + 1]. */
void fn_1_E128(M717_WALL *this, HuVecF *pt, s32 num)
{
    M717_WALLSEG *seg = this->seg;
    HuVecF center;
    HuVecF mid;
    s32 i;

    center.x = center.y = center.z = 0.0f;
    this->pt = pt;
    this->num = num;
    for (i = 0; i < num && i < 20; i++, seg++, pt += 2) {
        seg->pt = pt;
        seg->dir.x = pt[0].x - pt[1].x;
        seg->dir.z = pt[0].z - pt[1].z;
        seg->lenSq = seg->dir.x * seg->dir.x + seg->dir.z * seg->dir.z;
        mid.x = (pt[0].x + pt[1].x) / 2.0f;
        mid.y = 0.0f;
        mid.z = (pt[0].z + pt[1].z) / 2.0f;
        center.x += mid.x;
        center.z += mid.z;
    }
    this->center.x = center.x / this->num;
    this->center.y = 0.0f;
    this->center.z = center.z / this->num;
}

s16 fn_1_E2B8(M717_WALL *this, M717_WALLOBJ *obj)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        if (!this->obj[i]) {
            break;
        }
    }
    if (i < 10) {
        this->obj[i] = obj;
    }
    else {
        return -1;
    }
    return i;
}

void fn_1_E318(M717_WALL *this, s16 no)
{
    if (no < 0 || no >= 10) {
        return;
    }
    this->obj[no] = NULL;
}

void fn_1_E34C(M717_WALL *this)
{
    s32 i;
    s32 j;

    for (i = 0; i < 10; i++) {
        if (this->obj[i]) {
            this->obj[i]->prevSeg = this->obj[i]->seg;
            this->obj[i]->seg = -1;
            if (this->obj[i]->active == 1) {
                for (j = 0; j < this->num; j++) {
                    fn_1_E420(this, i, j);
                }
            }
        }
    }
}

/* Pushes body objNo out of wall segment segNo. */
void fn_1_E420(M717_WALL *this, s32 objNo, s32 segNo)
{
    M717_WALLOBJ *obj = this->obj[objNo];
    M717_WALLSEG *seg = &this->seg[segNo];
    HuVecF *pt = seg->pt;
    HuVecF dir = seg->dir;
    HuVecF near;
    float lenSq;
    float dot;
    float t;
    float dist;
    HuVecF toObj;
    HuVecF toNear;
    float distObj;
    float distNear;
    HuVecF normal;

    near.x = near.y = near.z = 0.0f;
    lenSq = seg->lenSq;
    dot = -1.0f * (dir.x * (pt->x - obj->pos->x) + dir.z * (pt->z - obj->pos->z));
    t = (lenSq) ? dot / lenSq : 0.0f;
    near.x = pt->x + dir.x * t;
    near.z = pt->z + dir.z * t;
    dir.x = obj->pos->x - near.x;
    dir.z = obj->pos->z - near.z;
    dist = fn_1_31B0(dir.x, dir.z);
    if (dist < obj->radius) {
        HuVecF center = this->center;

        toObj.x = center.x - obj->pos->x;
        toObj.y = 0.0f;
        toObj.z = center.z - obj->pos->z;
        distObj = fn_1_31B0(toObj.x, toObj.z);
        toNear.x = center.x - near.x;
        toNear.y = 0.0f;
        toNear.z = center.z - near.z;
        distNear = fn_1_31B0(toNear.x, toNear.z);
        if (distObj < distNear) {
            obj->push.x = dir.x;
            obj->push.z = dir.z;
        }
        else if (distObj > distNear) {
            obj->push.x = dir.x = -dir.x;
            obj->push.z = dir.z = -dir.z;
        }
        else {
            if (toNear.x < 0.0f) {
                obj->push.x = dir.x = -M717_Fabsf(seg->dir.z);
            }
            else {
                obj->push.x = dir.x = M717_Fabsf(seg->dir.z);
            }
            if (toNear.z < 0.0f) {
                obj->push.z = dir.z = -M717_Fabsf(seg->dir.x);
            }
            else {
                obj->push.z = dir.z = M717_Fabsf(seg->dir.x);
            }
        }
        fn_1_2D88(&dir, &normal);
        obj->pos->x = near.x + normal.x * obj->radius;
        obj->pos->z = near.z + normal.z * obj->radius;
        obj->seg = segNo;
    }
}
