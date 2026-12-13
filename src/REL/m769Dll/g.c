#include "REL/nomath.h"
#include "REL/m769Dll.h"

s32 lbl_1_data_B40[3] = { 1, 0, 0 };
s32 lbl_1_data_B4C[3] = { 2, 2, 1 };
extern OMOBJ *lbl_1_bss_B40;

s32 fn_1_E914(M769_COL *a, M769_COL *b)
{
    HuVecF *posA;
    HuVecF *posB;
    float dx;
    float dz;
    float dy;
    float dist;
    float r;
    float nx;
    float nz;
    posA = a->u.actor.pos;
    posB = b->u.actor.pos;
    dx = posB->x - posA->x;
    dy = posB->y - posA->y;
    dz = posB->z - posA->z;
    dist = sqrtf(dx * dx + dy * dy + dz * dz);
    r = a->u.actor.radius + b->u.actor.radius;
    if (r > dist) {
        if (0.0 == dist) {
            nx = 0.0f;
            nz = -1.0f;
        }
        else {
            nx = dx / dist;
            nz = dz / dist;
        }
        if (a->u.actor.weight != 0.0 || b->u.actor.weight == 0.0) {
            a->u.actor.pos->x = a->u.actor.pos->x + (dx - nx * r);
            a->u.actor.pos->z += dz - nz * r;
        }
        if (b->u.actor.weight != 0.0 || a->u.actor.weight == 0.0) {
            b->u.actor.pos->x = b->u.actor.pos->x + (-dx + nx * r);
            b->u.actor.pos->z += -dz + nz * r;
        }
        if (a->u.actor.vel != NULL) {
            a->u.actor.oldVel = *a->u.actor.vel;
        }
        if (b->u.actor.vel != NULL) {
            b->u.actor.oldVel = *b->u.actor.vel;
        }
        if (a->u.actor.hook != NULL) {
            a->u.actor.hook(a, b);
        }
        if (b->u.actor.hook != NULL) {
            b->u.actor.hook(b, a);
        }
        return 1;
    }
    return 0;
}

s32 fn_1_ED1C(M769_COL *a, M769_COL *b)
{
    float dx;
    float dz;
    float dist;
    float r;
    float angle;
    dx = a->u.actor.pos->x - b->u.cyl.center.x;
    dz = a->u.actor.pos->z - b->u.cyl.center.z;
    dist = sqrtf(dx * dx + dz * dz);
    r = a->u.actor.radius + b->u.cyl.radius;
    if ((b->u.cyl.inside && dist >= r) || (!b->u.cyl.inside && dist <= r)) {
        angle = 180.0 * (atan2(dx, dz) / M_PI);
        a->u.actor.pos->x = b->u.cyl.center.x + r * sin(M_PI * angle / 180.0);
        a->u.actor.pos->z = b->u.cyl.center.z + r * cos(M_PI * angle / 180.0);
        if (a->u.actor.hook != NULL) {
            a->u.actor.hook(a, b);
        }
        return 1;
    }
    return 0;
}

s32 fn_1_EFFC(M769_COL *a, M769_COL *b)
{
    s32 hit;
    float vy;
    HuVecF save;
    hit = fn_1_F1D4(a, b);
    if (hit == 0 && a->u.actor.ground == NULL && b->u.poly.axis != 1) {
        vy = (a->u.actor.vel != NULL) ? a->u.actor.vel->y : 0.0;
        if (vy <= 0.0 && a->u.actor.oldGround != NULL) {
            save = *a->u.actor.pos;
            a->u.actor.pos->y -= 10.0;
            hit = fn_1_F1D4(a, b);
            if (hit == 0) {
                *a->u.actor.pos = save;
            }
        }
    }
    if (hit) {
        if (b->u.poly.axis != 1) {
            a->u.actor.ground = b->user;
        }
        else if (0.0 != b->u.poly.unk30 && a->u.actor.vel != NULL) {
            fn_1_5D88(a->u.actor.vel, &b->u.poly.unk54, b->u.poly.unk30, a->u.actor.vel);
        }
        if (a->u.actor.hook != NULL) {
            a->u.actor.hook(a, b);
        }
    }
    return hit;
}

s32 fn_1_F1D4(M769_COL *a, M769_COL *b)
{
    M769_COLSEG *seg;
    s32 i;
    float *mid;
    s32 ax;
    s32 az;
    float *pos;
    float *vel;
    float *oldPos;
    float *push;
    float *ofs;
    s32 hit;
    HuVecF *move;
    float nx;
    float sz;
    float nz;
    float dz;
    float dx;
    float angle;
    float dist;
    HuVecF prev;
    HuVecF diff;
    ax = lbl_1_data_B40[b->u.poly.axis];
    az = lbl_1_data_B4C[b->u.poly.axis];
    hit = 0;
    if (!b->u.poly.init) {
        fn_1_F888(b);
        b->u.poly.init = 1;
    }
    pos = (float *)a->u.actor.pos;
    oldPos = (float *)&a->u.actor.oldPos;
    prev = *a->u.actor.pos;
    b->u.poly.unk48.x = 0.0f;
    b->u.poly.unk48.y = 0.0f;
    b->u.poly.unk48.z = 0.0f;
    move = &b->u.poly.unk48;
    vel = (float *)a->u.actor.vel;
    b->u.poly.unk54.x = 0.0f;
    b->u.poly.unk54.y = 0.0f;
    b->u.poly.unk54.z = 0.0f;
    push = (float *)&b->u.poly.unk54;
    b->u.poly.unk3C.x = 0.0f;
    b->u.poly.unk3C.y = 0.0f;
    b->u.poly.unk3C.z = 0.0f;
    ofs = (float *)&b->u.poly.unk3C;
    seg = b->u.poly.seg;
    if (!seg->valid) {
        return hit;
    }
    for (i = 0; i < b->u.poly.segNum; i++, seg++) {
        mid = (float *)&seg->mid;
        dx = oldPos[ax] - mid[ax];
        dz = oldPos[az] - mid[az];
        nx = dx * seg->cosA - dz * seg->sinA;
        nz = dx * seg->sinA + dz * seg->cosA;
        if (nx < 0.0) {
            continue;
        }
        dx = pos[ax] - mid[ax];
        dz = pos[az] - mid[az];
        nz = dx * seg->sinA + dz * seg->cosA;
        if (fabs(nz) > seg->len + a->u.actor.radius) {
            continue;
        }
        nx = dx * seg->cosA - dz * seg->sinA;
        if (fabs(nz) - seg->len <= 0.0) {
            if (nx > a->u.actor.radius) {
                continue;
            }
            nx = a->u.actor.radius;
        }
        else {
            dz = (nz >= 0.0) ? seg->len : -seg->len;
            sz = nz - dz;
            dist = sqrt(nx * nx + sz * sz);
            if (dist > a->u.actor.radius) {
                continue;
            }
            angle = atan2f(nx, sz);
            nx = a->u.actor.radius * sin(angle);
            nz = dz + a->u.actor.radius * cos(angle);
        }
        pos[ax] = mid[ax] + nx * seg->cosB - nz * seg->sinB;
        pos[az] = nz * seg->cosB + (mid[az] + nx * seg->sinB);
        ofs[ax] = mid[ax] - nz * seg->sinB;
        ofs[az] = mid[az] + nz * seg->cosB;
        VECSubtract(a->u.actor.pos, &prev, &diff);
        VECAdd(&b->u.poly.unk48, &diff, &b->u.poly.unk48);
        prev = *a->u.actor.pos;
        if (vel != NULL) {
            dx = vel[ax];
            dz = vel[az];
            nx = dx * seg->cosA - dz * seg->sinA;
            nz = dx * seg->sinA + dz * seg->cosA;
            nx = -nx;
            push[ax] = nx * seg->cosB - nz * seg->sinB;
            push[az] = nx * seg->sinB + nz * seg->cosB;
        }
        hit = 1;
    }
    return hit;
}

void fn_1_F888(M769_COL *col)
{
    M769_COLSEG *seg;
    M769_COLSEG *next;
    float *pos;
    float *mid;
    s32 done;
    s32 ax;
    s32 az;
    s32 wrap;
    float angle;
    float dx;
    float dz;
    ax = lbl_1_data_B40[col->u.poly.axis];
    az = lbl_1_data_B4C[col->u.poly.axis];
    done = 0;
    wrap = 0;
    col->u.poly.segNum = 0;
    seg = col->u.poly.seg;
    if (seg->valid) {
        next = seg + 1;
        while (!done) {
            done = wrap;
            VECAdd(&seg->pos, &next->pos, &seg->mid);
            VECScale(&seg->mid, &seg->mid, 0.5f);
            pos = (float *)&seg->pos;
            mid = (float *)&seg->mid;
            dx = pos[ax] - mid[ax];
            dz = pos[az] - mid[az];
            angle = atan2f(dx, dz);
            seg->sinA = sin(angle);
            seg->cosA = cos(angle);
            seg->sinB = sin(-angle);
            seg->cosB = cos(-angle);
            seg->len = dx * seg->sinA + dz * seg->cosA;
            if (next->valid) {
                next++;
            }
            else if (col->u.poly.closed) {
                next = col->u.poly.seg;
                wrap = 1;
            }
            else {
                done = 1;
            }
            seg++;
            col->u.poly.segNum++;
        }
    }
}

void fn_1_FA60(M769_COLBODY *body, void *user)
{
    M769_COL *col;
    COLBODY_POINT *point;
    M769_COL *entry;
    s32 i;
    OMOBJ *obj;
    M769_COLWORK *work;
    col = user;
    if (col != NULL && col->type == 0 && (body->attr & 0x407F)) {
        obj = lbl_1_bss_B40;
        work = obj->data;
        point = &body->point[body->pointNum];
        for (i = 0; i < 10; i++) {
            entry = work->obj[i];
            if (entry != NULL && entry->type == 12 && entry->u.map.mdlNo == point->meshNo) {
                col->u.actor.ground = entry->user;
                col->u.actor.attr = body->attr;
                col->u.actor.normal = point->normal;
                col->u.actor.meshNo = point->meshNo;
                col->u.actor.colOfs = point->colOfs;
                break;
            }
        }
    }
}

s32 fn_1_FB6C(M769_COL *col)
{
    M769_COL **p;
    s32 i;
    OMOBJ *obj;
    M769_COLWORK *work;
    obj = lbl_1_bss_B40;
    work = obj->data;
    p = work->actor;
    for (i = 0; i < 300; i++, p++) {
        if (*p == NULL) {
            *p = col;
            return i;
        }
    }
    return -1;
}

s32 fn_1_FBE4(M769_COL *col)
{
    M769_COL **p;
    s32 i;
    OMOBJ *obj;
    M769_COLWORK *work;
    obj = lbl_1_bss_B40;
    work = obj->data;
    p = work->obj;
    for (i = 0; i < 10; i++, p++) {
        if (*p == NULL) {
            *p = col;
            return i + 300;
        }
    }
    return -1;
}

void fn_1_FC5C(s32 no)
{
    M769_COLWORK *work;
    OMOBJ *obj;
    obj = lbl_1_bss_B40;
    work = obj->data;
    if (no >= 0) {
        if (no < 300) {
            work->actor[no] = NULL;
        }
        no -= 300;
        if (no < 10) {
            work->obj[no] = NULL;
        }
    }
}

M769_COL *fn_1_FCC0(s32 no)
{
    M769_COLWORK *work;
    OMOBJ *obj;
    obj = lbl_1_bss_B40;
    work = obj->data;
    if (no < 0) {
        return NULL;
    }
    if (no < 300) {
        return work->actor[no];
    }
    no -= 300;
    if (no < 10) {
        return work->obj[no];
    }
    return NULL;
}

M769_COL *fn_1_FD30(u32 id, s32 no)
{
    M769_COL *col;
    s32 i;
    M769_COL *entry;
    OMOBJ *obj;
    M769_COLWORK *work;
    if (lbl_1_bss_B40 != NULL) {
        obj = lbl_1_bss_B40;
        work = obj->data;
        for (i = 0; i < 10; i++) {
            entry = work->obj[i];
            if (entry != NULL) {
                col = entry;
                if (col->id == id && col->no == no) {
                    return entry;
                }
            }
        }
    }
    return NULL;
}
