#include "REL/nomath.h"
#include "REL/m773Dll.h"

s32 lbl_1_data_540[3] = { 1, 0, 0 };
s32 lbl_1_data_54C[3] = { 2, 2, 1 };
OMOBJ *lbl_1_bss_560;

void fn_1_D164(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M773_COLWORK *work;
    obj = omAddObjEx(objman, 18, 0, 0, -1, fn_1_D1F0);
    lbl_1_bss_560 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M773_COLWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M773_COLWORK));
}

void fn_1_D1EC(void)
{
}

void fn_1_D1F0(OMOBJ *obj)
{
    fn_1_D22C(obj);
    obj->objFunc = fn_1_D3E4;
}

void fn_1_D22C(OMOBJ *obj)
{
    M773_COL *col;
    s32 i;
    M773_COLPARAM *param;
    M773_COLWORK *work;
    M773_COLBODY *body;
    s32 mdlNum;
    s32 actorNum;
    s16 mdlId[300];
    work = obj->data;
    mdlNum = 0;
    actorNum = 0;
    for (i = 0; i < 50; i++) {
        col = work->actor[i];
        if (col != NULL && col->type == 0 && col->u.actor.colOn) {
            col->u.actor.colNo = actorNum++;
        }
    }
    for (i = 0; i < 300; i++) {
        col = work->obj[i];
        if (col != NULL && col->type == 12) {
            mdlId[mdlNum] = col->u.map.mdlId;
            col->u.map.mdlNo = mdlNum++;
        }
    }
    ColMapInit(mdlId, mdlNum, actorNum);
    for (i = 0; i < 50; i++) {
        col = work->actor[i];
        if (col != NULL && col->type == 0 && col->u.actor.colOn) {
            body = (M773_COLBODY *)ColMapActorGetSafe(col->u.actor.colNo);
            param = &col->u.actor.param;
            param->unkC = body->unkC;
            param->unk1C = body->unk1C;
            param->unk20 = body->unk20;
            param->hook = fn_1_ED74;
            param->user = col;
            ColMapActorParamSet((COLBODY_PARAM *)param, col->u.actor.colNo);
        }
    }
    for (i = 0; i < 300; i++) {
        col = work->obj[i];
        if (col != NULL && col->type == 12) {
            ColMapMaskSet(col->u.map.mdlNo, col->u.map.mask);
        }
    }
}

void fn_1_D3E4(OMOBJ *obj)
{
    M773_COL *col;
    M773_COL *actor;
    M773_COL *col2;
    M773_COL *entry;
    s32 i;
    M773_COLWORK *work;
    s32 j;
    HuVecF *pos;
    M773_COL *entry2;
    u32 mask;
    work = obj->data;
    for (i = 0; i < 50; i++) {
        entry = work->actor[i];
        if (entry != NULL) {
            col = entry;
            col->hit = 0;
            if (entry->type == 0) {
                actor = entry;
                actor->u.actor.oldGround = entry->u.actor.ground;
                actor->u.actor.ground = NULL;
                actor->u.actor.unk58 = 0;
            }
        }
    }
    for (j = 0; j < 300; j++) {
        entry2 = work->obj[j];
        if (entry2 != NULL) {
            col2 = entry2;
            col2->hit = 0;
        }
    }
    fn_800821B0();
    for (i = 0; i < 50; i++) {
        entry = work->actor[i];
        if (entry != NULL && entry->type == 0) {
            actor = entry;
            if (actor->u.actor.colOn) {
                actor->u.actor.pos->y -= 5.0;
                ColMapActorPosSet(actor->u.actor.pos, actor->u.actor.colNo);
            }
        }
    }
    ColMapActorExec();
    for (i = 0; i < 50; i++) {
        entry = work->actor[i];
        if (entry != NULL && entry->type == 0) {
            actor = entry;
            if (actor->u.actor.colOn) {
                ColMapActorPosGet(actor->u.actor.pos, actor->u.actor.colNo);
                if (actor->u.actor.ground == NULL) {
                    actor->u.actor.pos->y += 5.0;
                }
            }
        }
    }
    for (i = 0; i < 50; i++) {
        entry = work->actor[i];
        if (entry == NULL) {
            continue;
        }
        col = entry;
        if (!(col->flags & 1) || col->type != 0) {
            continue;
        }
        for (j = i + 1; j < 50; j++) {
            entry2 = work->actor[j];
            if (entry2 == NULL) {
                continue;
            }
            col2 = entry2;
            if (!(col2->flags & 1)) {
                continue;
            }
            mask = col->mask & col2->mask;
            if (!(mask & 0xF) || !(mask & ~0xF)) {
                continue;
            }
            if (col->owner != NULL && col->owner == col2->user) {
                continue;
            }
            if (col2->owner != NULL && col2->owner == col->user) {
                continue;
            }
            if (col2->type == 0 && fn_1_DC28(entry, entry2)) {
                col->hit = 1;
                col2->hit = 1;
            }
        }
        if (col->flags & 2) {
            continue;
        }
        for (j = 0; j < 300; j++) {
            entry2 = work->obj[j];
            if (entry2 == NULL) {
                continue;
            }
            col2 = entry2;
            if (!(col2->flags & 1)) {
                continue;
            }
            mask = col->mask & col2->mask;
            if (!(mask & 0xF) || !(mask & ~0xF)) {
                continue;
            }
            if (col->owner != NULL && col->owner == col2->user) {
                continue;
            }
            if (col2->owner != NULL && col2->owner == col->user) {
                continue;
            }
            switch (col2->type) {
                case 10:
                    if (fn_1_E030(entry, entry2)) {
                        col2->hit = 1;
                    }
                    break;
                case 11:
                    if (fn_1_E310(entry, entry2)) {
                        col2->hit = 1;
                    }
                    break;
            }
        }
    }
    for (i = 0; i < 50; i++) {
        entry = work->actor[i];
        if (entry == NULL) {
            continue;
        }
        col = entry;
        if (col->type == 0) {
            actor = entry;
            pos = actor->u.actor.pos;
            if ((M773_ISNAN(pos->x) || M773_ISINF(pos->x) || M773_ISNAN(pos->y) || M773_ISINF(pos->y) || M773_ISNAN(pos->z) || M773_ISINF(pos->z)) != 0) {
                *actor->u.actor.pos = actor->u.actor.oldPos;
            }
        }
        if (col->func != NULL) {
            col->func(col->user);
        }
        if (col->type == 0) {
            actor = entry;
            actor->u.actor.oldPos = *actor->u.actor.pos;
        }
    }
}

s32 fn_1_DC28(M773_COL *a, M773_COL *b)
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

s32 fn_1_E030(M773_COL *a, M773_COL *b)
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

s32 fn_1_E310(M773_COL *a, M773_COL *b)
{
    s32 hit;
    float vy;
    HuVecF save;
    hit = fn_1_E4E8(a, b);
    if (hit == 0 && a->u.actor.ground == NULL && b->u.poly.axis != 1) {
        vy = (a->u.actor.vel != NULL) ? a->u.actor.vel->y : 0.0;
        if (vy <= 0.0 && a->u.actor.oldGround != NULL) {
            save = *a->u.actor.pos;
            a->u.actor.pos->y -= 10.0;
            hit = fn_1_E4E8(a, b);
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
            fn_1_54E0(a->u.actor.vel, &b->u.poly.unk54, b->u.poly.unk30, a->u.actor.vel);
        }
        if (a->u.actor.hook != NULL) {
            a->u.actor.hook(a, b);
        }
    }
    return hit;
}

s32 fn_1_E4E8(M773_COL *a, M773_COL *b)
{
    M773_COLSEG *seg;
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
    ax = lbl_1_data_540[b->u.poly.axis];
    az = lbl_1_data_54C[b->u.poly.axis];
    hit = 0;
    if (!b->u.poly.init) {
        fn_1_EB9C(b);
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

void fn_1_EB9C(M773_COL *col)
{
    M773_COLSEG *seg;
    M773_COLSEG *next;
    float *pos;
    float *mid;
    s32 done;
    s32 ax;
    s32 az;
    s32 wrap;
    float angle;
    float dx;
    float dz;
    ax = lbl_1_data_540[col->u.poly.axis];
    az = lbl_1_data_54C[col->u.poly.axis];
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

void fn_1_ED74(M773_COLBODY *body, void *user)
{
    M773_COL *col;
    COLBODY_POINT *point;
    M773_COL *entry;
    s32 i;
    OMOBJ *obj;
    M773_COLWORK *work;
    col = user;
    if (col != NULL && col->type == 0 && (body->attr & 0x407F)) {
        obj = lbl_1_bss_560;
        work = obj->data;
        point = &body->point[body->pointNum];
        for (i = 0; i < 300; i++) {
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

s32 fn_1_EE80(M773_COL *col)
{
    M773_COL **p;
    s32 i;
    OMOBJ *obj;
    M773_COLWORK *work;
    obj = lbl_1_bss_560;
    work = obj->data;
    p = work->actor;
    for (i = 0; i < 50; i++, p++) {
        if (*p == NULL) {
            *p = col;
            return i;
        }
    }
    return -1;
}

s32 fn_1_EEF8(M773_COL *col)
{
    M773_COL **p;
    s32 i;
    OMOBJ *obj;
    M773_COLWORK *work;
    obj = lbl_1_bss_560;
    work = obj->data;
    p = work->obj;
    for (i = 0; i < 300; i++, p++) {
        if (*p == NULL) {
            *p = col;
            return i + 50;
        }
    }
    return -1;
}

void fn_1_EF70(s32 no)
{
    M773_COLWORK *work;
    OMOBJ *obj;
    obj = lbl_1_bss_560;
    work = obj->data;
    if (no >= 0) {
        if (no < 50) {
            work->actor[no] = NULL;
        }
        no -= 50;
        if (no < 300) {
            work->obj[no] = NULL;
        }
    }
}

M773_COL *fn_1_EFD4(s32 no)
{
    M773_COLWORK *work;
    OMOBJ *obj;
    obj = lbl_1_bss_560;
    work = obj->data;
    if (no < 0) {
        return NULL;
    }
    if (no < 50) {
        return work->actor[no];
    }
    no -= 50;
    if (no < 300) {
        return work->obj[no];
    }
    return NULL;
}

M773_COL *fn_1_F044(u32 id, s32 no)
{
    M773_COL *col;
    s32 i;
    M773_COL *entry;
    OMOBJ *obj;
    M773_COLWORK *work;
    if (lbl_1_bss_560 != NULL) {
        obj = lbl_1_bss_560;
        work = obj->data;
        for (i = 0; i < 300; i++) {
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
