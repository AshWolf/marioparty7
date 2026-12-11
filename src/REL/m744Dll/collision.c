#include "REL/m744Dll.h"

s32 lbl_1_bss_67C;
M744_COL *lbl_1_bss_678;
M744_COL *lbl_1_bss_674;
s32 lbl_1_bss_670;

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

void fn_1_AC58(void)
{
    lbl_1_bss_678 = NULL;
    lbl_1_bss_670 = 0;
}

void fn_1_AC7C(void)
{
    M744_COL *a;
    M744_COL *b;
    s32 num;
    s32 i;
    s32 j;
    M744_COL *next;
    float distSq;
    float radius;
    float dx;
    float dz;
    float dist;
    num = 0;
    for (a = lbl_1_bss_678; a; a = a->next, num++) {
        a->prevPos = *a->pos;
        a->update(a->arg);
        a->delta.x = a->pos->x - a->prevPos.x;
        a->delta.z = a->pos->z - a->prevPos.z;
    }
    lbl_1_bss_670 = num;
    for (a = lbl_1_bss_678, i = 0; i < num - 1; i++, a = a->next) {
        if (!(a->flag & 1)) {
            for (b = a->next, j = i + 1; j < num; j++, b = b->next) {
                if (!(b->flag & 1)) {
                    if (a->group == -1 || a->group != b->group) {
                        radius = a->radius + b->radius;
                        dx = b->pos->x - a->pos->x;
                        dz = b->pos->z - a->pos->z;
                        distSq = dx * dx + dz * dz;
                        if (distSq < radius * radius) {
                            dist = fn_1_sqrtf(distSq);
                            a->hit(a, b, radius - dist);
                            b->hit(b, a, radius - dist);
                        }
                    }
                }
            }
        }
    }
    for (a = lbl_1_bss_678; a; a = next) {
        next = a->next;
        a->pos->x = a->prevPos.x + a->delta.x;
        a->pos->z = a->prevPos.z + a->delta.z;
        if (a->kill(a->arg)) {
            fn_1_B078(a);
        }
    }
}

void fn_1_AFB8(M744_COL *col, void *arg, M744_COLFUNC update, M744_COLFUNC kill, M744_HITFUNC hit, HuVecF *pos)
{
    col->next = lbl_1_bss_678;
    col->prev = NULL;
    lbl_1_bss_678 = col;
    if (col->next) {
        col->next->prev = col;
    }
    col->arg = arg;
    col->update = update;
    col->kill = kill;
    col->hit = hit;
    col->pos = pos;
    col->prevPos = *pos;
    col->flag = 0;
    col->unk30 = 0;
    col->delta.x = 0.0f;
    col->delta.y = 0.0f;
    col->delta.z = 0.0f;
    col->radius = 1.0f;
    col->group = -1;
}

void fn_1_B078(M744_COL *col)
{
    if (col->prev) {
        col->prev->next = col->next;
    }
    else {
        lbl_1_bss_678 = col->next;
    }
    if (col->next) {
        col->next->prev = col->prev;
    }
}

void fn_1_B0C0(M744_COL *col, float radius, s32 unk30)
{
    col->radius = radius;
    col->unk30 = unk30;
}

s32 fn_1_B0CC(M744_COL *col)
{
    M744_COL *p;
    for (p = lbl_1_bss_678; p; p = p->next) {
        if (p == col) {
            return 1;
        }
    }
    return 0;
}

M744_COL *fn_1_B110(void)
{
    lbl_1_bss_674 = lbl_1_bss_678;
    return lbl_1_bss_674;
}

M744_COL *fn_1_B138(void)
{
    lbl_1_bss_674 = lbl_1_bss_674->next;
    return lbl_1_bss_674;
}

void fn_1_B164(M744_COL *col, s32 group)
{
    col->group = group;
}
