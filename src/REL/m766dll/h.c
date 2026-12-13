#include "REL/nomath.h"
#include "REL/m766dll.h"

#define M766_ABS(x) (((x) >= 0.0f) ? (x) : -(x))
#define M766_CLAMP(v, lo, hi) (((v) > (hi)) ? (hi) : (((v) < (lo)) ? (lo) : (v)))
#define M766_ANGLE(x, z) (180.0 * (atan2((x), (z)) / M_PI))
#define M766_WRAPD(x, z) ((M766_ANGLE(x, z) > 180.0) ? (M766_ANGLE(x, z) - 360.0) : ((M766_ANGLE(x, z) <= -180.0) ? (360.0 + M766_ANGLE(x, z)) : M766_ANGLE(x, z)))
#define M766_RANDF() ((frand() % 65535) / 65535.0f)
#define M766_WRAPF(a) (((a) > 180.0f) ? ((a) - 360.0f) : (((a) <= -180.0f) ? (360.0f + (a)) : (a)))
#define M766_RANDANGLE(base) M766_WRAPF((base) + (180.0f * M766_RANDF()) - 90.0f)

extern s16 lbl_1_bss_18[4];

void fn_1_D2CC(M766_PAD *pad)
{
    M766_PLAYER *player;
    M766_WORK *work;
    M766_EFFECT *effect;
    M766_EFFOBJ *obj;
    M766_EFFOBJ *near;
    s32 i;
    s32 flag;
    float dist;
    float minDist;
    float distObj;
    float distP;
    float angObj;
    float angP;
    float ang;
    float sx;
    float sz;
    float rate;
    HuVecF dir;

    player = pad->player;
    work = player->work;
    effect = &work->effect;
    near = 0;
    minDist = 99999.99f;
    for (i = 0; i < 16; i++) {
        obj = &effect->obj[i];
        if (obj->unk14 && (obj->mode != 40 || (u16)obj->unk10 != 40)) {
            VECSubtract(player->unk60, &obj->pos, &dir);
            dir.y = 0.0f;
            dist = VECMag(&dir);
            if (dist < minDist) {
                near = obj;
                minDist = dist;
            }
        }
    }
    if (near == 0) {
        return;
    }
    dir = near->pos;
    dir.y = 0.0f;
    distObj = VECMag(&dir);
    angObj = 0.0f;
    if (distObj != 0.0f) {
        VECNormalize(&dir, &dir);
        angObj = M766_WRAPD(dir.x, dir.z);
    }
    dir = *player->unk60;
    dir.y = 0.0f;
    distP = VECMag(&dir);
    if (distP != 0.0f) {
        VECNormalize(&dir, &dir);
        angP = M766_WRAPD(dir.x, dir.z);
    }
    pad->stkX = 0;
    pad->stkY = 0;
    pad->btnDown = 0;
    pad->btn = 0;
    sx = sz = 0.0f;
    flag = FALSE;
    switch (pad->mode) {
        case 0:
            lbl_1_bss_18[0] = frand() & 0xFFFF;
            pad->mode = 10;
            pad->time = 0;
            break;
        case 10:
            if (distObj > distP + 10.0f) {
                pad->mode = 11;
                pad->time = 0;
                pad->unk2C = 0;
                break;
            }
            flag = (pad->dif == 3) ? ((work->unkF50 >= 120) ? TRUE : FALSE) : ((pad->dif == 2) ? ((work->unkF50 >= 60) ? TRUE : FALSE) : ((pad->dif == 1) ? ((work->unkF50 >= 30) ? TRUE : FALSE) : TRUE));
            if (flag && near->bMode == 0 && near->b == 0) {
                pad->unk28 = 0;
                pad->unk2C = 0;
                VECSubtract(&near->pos, player->unk60, &dir);
                dir.y = 0.0f;
                dist = VECMag(&dir);
                if (M766_ABS(dist) >= 40.0f) {
                    VECNormalize(&dir, &dir);
                    sx = dir.x;
                    sz = dir.z;
                }
                if (dist < 300.0f) {
                    pad->mode = 20;
                    pad->time = 0;
                }
                break;
            }
            if (minDist < 250.0f) {
                pad->unk28 = 1;
            }
            else if (minDist > 400.0f) {
                pad->unk28 = 0;
            }
            if (pad->unk28) {
                pad->target.x = (M766_ABS(player->unk60->x) < 50.0f) ? ((lbl_1_bss_18[0] & 1) ? -550.0f : 550.0f) : ((player->unk60->x < 0.0f) ? -550.0f : 550.0f);
                pad->target.z = (M766_ABS(player->unk60->z) < 50.0f) ? ((lbl_1_bss_18[0] & 1) ? -550.0f : 550.0f) : ((player->unk60->z < 0.0f) ? -550.0f : 550.0f);
                VECSubtract(&pad->target, player->unk60, &dir);
                dir.y = 0.0f;
                dist = VECMag(&dir);
                if (M766_ABS(dist) >= 40.0f) {
                    VECNormalize(&dir, &dir);
                    sx = dir.x;
                    sz = dir.z;
                }
                pad->unk2C = 0;
                break;
            }
            if (!pad->unk2C) {
                ang = M766_RANDANGLE(angP);
                dist = 450.0f + (100.0f * M766_RANDF());
                pad->target.x = dist * sin((M_PI * ang) / 180.0);
                pad->target.z = dist * cos((M_PI * ang) / 180.0);
                pad->unk2C = 1;
            }
            VECSubtract(&pad->target, player->unk60, &dir);
            dir.y = 0.0f;
            dist = VECMag(&dir);
            if (M766_ABS(dist) >= 20.0f) {
                VECNormalize(&dir, &dir);
                sx = dir.x;
                sz = dir.z;
            }
            if (dist < 40.0f) {
                pad->unk2C = 0;
            }
            break;
        case 11:
            if (distObj < distP - 10.0f) {
                pad->mode = 10;
                pad->time = 0;
                pad->unk2C = 0;
                break;
            }
            if (near->bMode == 0 && near->b == 0) {
                pad->unk28 = 0;
                pad->unk2C = 0;
                VECSubtract(&near->pos, player->unk60, &dir);
                dir.y = 0.0f;
                dist = VECMag(&dir);
                if (M766_ABS(dist) >= 40.0f) {
                    VECNormalize(&dir, &dir);
                    sx = dir.x;
                    sz = dir.z;
                }
                if (dist < 300.0f) {
                    pad->mode = 20;
                    pad->time = 0;
                }
                break;
            }
            if (minDist < 150.0f) {
                pad->unk28 = 1;
            }
            else if (minDist > 300.0f) {
                pad->unk28 = 0;
            }
            if (pad->unk28) {
                pad->target = (HuVecF) { 0.0f, 0.0f, 0.0f };
                VECSubtract(&pad->target, player->unk60, &dir);
                dir.y = 0.0f;
                dist = VECMag(&dir);
                if (M766_ABS(dist) >= 40.0f) {
                    VECNormalize(&dir, &dir);
                    sx = dir.x;
                    sz = dir.z;
                }
                pad->unk2C = 0;
                break;
            }
            if (!pad->unk2C) {
                ang = M766_RANDANGLE(angP);
                dist = distObj - 100.0f - (50.0f * M766_RANDF());
                dist = M766_CLAMP(dist, 10.0f, 300.0f);
                pad->target.x = dist * sin((M_PI * ang) / 180.0);
                pad->target.z = dist * cos((M_PI * ang) / 180.0);
                pad->unk2C = 1;
            }
            VECSubtract(&pad->target, player->unk60, &dir);
            dir.y = 0.0f;
            dist = VECMag(&dir);
            if (M766_ABS(dist) >= 20.0f) {
                VECNormalize(&dir, &dir);
                sx = dir.x;
                sz = dir.z;
            }
            if (dist < 40.0f) {
                pad->unk2C = 0;
            }
            break;
        case 20:
            if (player->mgPlayer->mode != 1) {
                pad->btnDown |= 0x100;
                pad->btn |= 0x100;
            }
            else {
                pad->mode++;
                pad->time = 0;
            }
            break;
        case 21:
            pad->btn |= 0x100;
            if ((near->bMode == 0 && near->b == 0) || pad->dif == 3 || pad->dif == 2) {
                VECSubtract(&near->pos, player->unk60, &dir);
                dir.y = 0.0f;
                dist = VECMag(&dir);
                if (M766_ABS(dist) >= 20.0f) {
                    VECNormalize(&dir, &dir);
                    sx = dir.x;
                    sz = dir.z;
                }
                if (near->mode == 40 && (u16)near->unk10 != 40) {
                    if (pad->dif == 3) {
                        pad->mode++;
                        pad->time = 0;
                    }
                    else if (pad->dif == 2 && frand() % 1000 > 400) {
                        pad->mode++;
                        pad->time = 0;
                    }
                }
            }
            else {
                pad->mode++;
                pad->time = 0;
            }
            if (player->mgPlayer->mode == 1) {
                break;
            }
            pad->mode = 10;
            pad->time = 0;
            pad->unk28 = 0;
            pad->unk2C = 0;
        case 22:
            if (pad->dif == 3 || pad->dif == 2) {
                pad->target.x = (player->unk60->x < 0.0f) ? -550.0f : 550.0f;
                pad->target.z = (player->unk60->z < 0.0f) ? -550.0f : 550.0f;
            }
            else {
                pad->target = (HuVecF) { 0.0f, 0.0f, 0.0f };
                VECSubtract(&pad->target, player->unk60, &dir);
                dir.y = 0.0f;
                dist = VECMag(&dir);
                if (M766_ABS(dist) >= 20.0f) {
                    VECNormalize(&dir, &dir);
                    sx = dir.x;
                    sz = dir.z;
                }
            }
            VECSubtract(&pad->target, player->unk60, &dir);
            dir.y = 0.0f;
            dist = VECMag(&dir);
            if (M766_ABS(dist) >= 20.0f) {
                VECNormalize(&dir, &dir);
                sx = dir.x;
                sz = dir.z;
            }
            if (player->mgPlayer->mode != 1) {
                pad->mode = 10;
                pad->time = 0;
                pad->unk28 = 0;
                pad->unk2C = 0;
            }
            break;
    }
    rate = (player->mgPlayer->mode != 1) ? 0.1f : 0.2f;
    pad->stkFX = pad->stkFX + (rate * (sx - pad->stkFX));
    pad->stkFY = pad->stkFY + (rate * (sz - pad->stkFY));
    pad->stkFX = M766_CLAMP(pad->stkFX, -1.0f, 1.0f);
    pad->stkFY = M766_CLAMP(pad->stkFY, -1.0f, 1.0f);
    pad->stkX = (s8)(56.0f * pad->stkFX);
    pad->stkY = (s8)(56.0f * -pad->stkFY);
    pad->time++;
}


void fn_1_ED54(M766_HITLIST *list, s16 max)
{
    memset(list, 0, sizeof(M766_HITLIST));
    list->num = 0;
    list->max = max;
    list->ent = HuMemDirectMallocNum(HEAP_HEAP, max * sizeof(M766_HITENT), HU_MEMNUM_OVL);
    memset(list->ent, 0, max * sizeof(M766_HITENT));
}

void fn_1_EDD0(M766_HITLIST *list)
{
    if (list->ent) {
        HuMemDirectFree(list->ent);
        list->num = 0;
    }
    memset(list, 0, sizeof(M766_HITLIST));
}

void fn_1_EE24(M766_HITLIST *list, void (*func)(M766_HITENT *a, M766_HITENT *b))
{
    list->func = func;
}

void fn_1_EE2C(M766_HITLIST *list)
{
    fn_1_EEDC(list, (M766_HITSET *)list, 2, 1, 0);
    list->num = 0;
}

void fn_1_EE74(M766_HITLIST *list, u16 type, s32 unk4, HuVecF *pos, float radius, void *ptr)
{
    M766_HITENT *ent;
    if (list->num < list->max) {
        ent = &list->ent[list->num];
        ent->type = type;
        ent->ptr = ptr;
        ent->pos = *pos;
        ent->radius = radius;
        ent->unk4 = unk4;
        list->num++;
    }
}

void fn_1_EEDC(M766_HITLIST *list, M766_HITSET *set, u16 axis, u16 next1, u16 next2)
{
    s32 i;
    s32 j;
    M766_HITENT *a;
    M766_HITENT *b;
    float dist;
    M766_SORTENT *se;
    u16 open;
    u16 cnt0;
    u16 cnt1;
    u16 nextA;
    u16 nextB;
    u16 next3;
    s32 split;
    void (*func)(M766_HITENT *a, M766_HITENT *b);
    M766_SORT sort;
    M766_HITSET sub;
    HuVecF diff;
    if (set->num < 10 || axis == 3) {
        if (list->func) {
            for (i = 0; i < set->num; i++) {
                for (j = i + 1; j < set->num; j++) {
                    a = &set->ent[i];
                    b = &set->ent[j];
                    PSVECSubtract(&a->pos, &b->pos, &diff);
                    dist = PSVECMag(&diff);
                    if (dist <= a->radius + b->radius) {
                        func = list->func;
                        func(a, b);
                    }
                }
            }
        }
    }
    else {
        fn_1_F21C(axis, &sort, set);
        fn_1_F3D8(&sort);
        sub.num = 0;
        sub.ent = HuMemDirectMallocNum(HEAP_HEAP, set->num * sizeof(M766_HITENT), HU_MEMNUM_OVL);
        memset(sub.ent, 0, set->num * sizeof(M766_HITENT));
        open = 0;
        cnt0 = 0;
        cnt1 = 0;
        nextA = next1;
        nextB = next2;
        next3 = 3;
        split = 0;
        for (i = 0; i < sort.num; i++) {
            se = &sort.ent[i];
            if (se->type == 0) {
                open++;
                if (sub.num < set->num) {
                    sub.ent[sub.num] = *se->ent;
                    sub.num++;
                }
                if (se->ent->unk4) {
                    cnt1++;
                }
                else {
                    cnt0++;
                }
            }
            else {
                open--;
                if (cnt0 == 0) {
                    sub.num--;
                }
                if (se->ent->unk4) {
                    cnt1--;
                }
                else {
                    cnt0--;
                }
                if (open == 0) {
                    if (i < sort.num - 1) {
                        split = 1;
                    }
                    if (split) {
                        if (axis == 2) {
                            nextA = 1;
                            nextB = 0;
                        }
                        else if (axis == 1) {
                            nextA = 2;
                            nextB = 0;
                        }
                        else if (axis == 0) {
                            nextA = 2;
                            nextB = 1;
                        }
                    }
                    if (sub.num) {
                        fn_1_EEDC(list, &sub, nextA, nextB, 3);
                    }
                    sub.num = 0;
                }
            }
        }
        if (sub.ent) {
            HuMemDirectFree(sub.ent);
            sub.num = 0;
        }
        if (sort.ent) {
            HuMemDirectFree(sort.ent);
            sort.num = 0;
        }
    }
}

void fn_1_F21C(u16 axis, M766_SORT *sort, M766_HITSET *set)
{
    u16 i;
    M766_HITENT *ent;
    float c;
    float r;
    sort->num = set->num * 2;
    sort->ent = HuMemDirectMallocNum(HEAP_HEAP, sort->num * sizeof(M766_SORTENT), HU_MEMNUM_OVL);
    memset(sort->ent, 0, sort->num * sizeof(M766_SORTENT));
    for (i = 0; i < set->num; i++) {
        ent = &set->ent[i];
        r = ent->radius;
        c = (axis == 0) ? ent->pos.x : (axis == 1) ? ent->pos.y : ent->pos.z;
        sort->ent[i * 2].type = 0;
        sort->ent[i * 2].val = c - r;
        sort->ent[i * 2].ent = ent;
        sort->ent[i * 2 + 1].type = 1;
        sort->ent[i * 2 + 1].val = c + r;
        sort->ent[i * 2 + 1].ent = ent;
    }
}

void fn_1_F3D8(M766_SORT *sort)
{
    fn_1_F41C(sort->ent, 0, (s16)sort->num - 1);
}

#pragma push
#pragma auto_inline on
void fn_1_F41C(M766_SORTENT *ent, s16 lo, s16 hi)
{
    s16 p;
    if (lo < hi) {
        p = fn_1_F8E4(ent, lo, hi);
        fn_1_F41C(ent, lo, p - 1);
        fn_1_F41C(ent, p + 1, hi);
    }
}
#pragma pop

u16 fn_1_F8E4(M766_SORTENT *ent, s16 lo, s16 hi)
{
    s16 i = lo - 1;
    s16 j = hi;
    float pivot = ent[hi].val;
    u16 type;
    float val;
    M766_HITENT *e;
    while (1) {
        while (ent[++i].val < pivot) { }
        while (i < --j && pivot < ent[j].val) { }
        if (i >= j) {
            break;
        }
        type = ent[i].type;
        val = ent[i].val;
        e = ent[i].ent;
        ent[i].type = ent[j].type;
        ent[i].val = ent[j].val;
        ent[i].ent = ent[j].ent;
        ent[j].type = type;
        ent[j].val = val;
        ent[j].ent = e;
    }
    type = ent[i].type;
    val = ent[i].val;
    e = ent[i].ent;
    ent[i].type = ent[hi].type;
    ent[i].val = ent[hi].val;
    ent[i].ent = ent[hi].ent;
    ent[hi].type = type;
    ent[hi].val = val;
    ent[hi].ent = e;
    return i;
}
