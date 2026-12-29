#include "REL/m725DLL.h"

/* sub1.cpp: a row of icons on a score box, num of them, value lit (a lives or stars meter). */

const double lbl_1_rodata_C10 = 4.0;
const char lbl_1_rodata_C18[0x38] = "$Id: startup.cpp,v 1.22 2005/09/05 12:04:36 shino Exp $";
const char lbl_1_rodata_C50[0x40] = "$Id: subthread.cpp,v 1.22 2005/09/05 12:04:36 shino Exp $";

void *lbl_1_data_898[7] = { NULL, NULL, fn_1_2EAE4, fn_1_2F14C, NULL, NULL, fn_1_2FF08 };

/* The most icons a vector can hold (0xFFFFFFFF / sizeof(M725_ICON)). */
#define M725_ICON_MAX 0x1999999

static inline void M725_IconRowInit(M725_ICONROW *row, s32 num)
{
    M725_VECTOR *vec;
    row->listener.vtbl = lbl_1_data_898;
    row->box.vtbl = lbl_1_data_898 + 4;
    vec = &row->icons;
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
    row->num = num;
}

M725_ICONROW *fn_1_2E658(M725_ICONROW *row, s32 num, u32 *dataNums)
{
    fn_1_246BC(&row->listener, 0x3EC);
    fn_1_2DD00(&row->box, num * 24, 48);
    M725_IconRowInit(row, num);
    fn_1_2E950(row, num, dataNums);
    return row;
}

M725_VECTOR *fn_1_2E710(M725_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_2FE44(vec, 0);
        }
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

M725_VECTOR *fn_1_2E770(M725_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_2FE44(vec, 0);
        if (del > 0) {
            fn_1_1BA10(vec);
        }
    }
    return vec;
}

M725_ICONROW *fn_1_2E7C8(M725_ICONROW *row, s32 num, s32 charNo, u32 *dataNums)
{
    fn_1_246BC(&row->listener, 0x3EC);
    fn_1_2DDBC(&row->box, num * 24, 48, charNo);
    M725_IconRowInit(row, num);
    fn_1_2E950(row, num, dataNums);
    return row;
}

M725_ICONROW *fn_1_2E888(M725_ICONROW *row, s32 num, u8 *charTbl, s32 charNum, u32 *dataNums)
{
    fn_1_246BC(&row->listener, 0x3EC);
    fn_1_2DE70(&row->box, num * 24, 48, charTbl, charNum);
    M725_IconRowInit(row, num);
    fn_1_2E950(row, num, dataNums);
    return row;
}

/* Makes the num icons: each a dark back (dataNums[0]) and a lit front (dataNums[1]). */
void fn_1_2E950(M725_ICONROW *row, s32 num, u32 *dataNums)
{
    M725_ICON icon;
    M725_ICON *ip;
    s32 i;

    row->value = 0;
    ip = &icon;
    fn_1_30654(&ip->spr[0], dataNums == NULL ? 0xBA000E : dataNums[0], 0);
    fn_1_30654(&ip->spr[1], dataNums == NULL ? 0xBA000F : dataNums[1], 1);
    fn_1_30D10(&icon.spr[0], 4.0f);
    fn_1_30D28(&icon.spr[0], 0.0f, 0.0f);
    fn_1_2FB78(&row->icons, num);
    fn_1_2FDC4(&row->icons);
    for (i = 0; i < num; i++) {
        M725_ICON *end = (M725_ICON *)row->icons.data + row->icons.size;
        fn_1_2F238(&row->icons, end, 1, &icon);
    }
    fn_1_30A30(&icon.spr[1], -1);
    fn_1_30A30(&icon.spr[0], -1);
}

M725_ICON *fn_1_2EA80(M725_ICON *icon, s16 del)
{
    if (icon) {
        fn_1_30A30(&icon->spr[1], -1);
        fn_1_30A30(&icon->spr[0], -1);
        if (del > 0) {
            fn_1_1BA10(icon);
        }
    }
    return icon;
}

M725_ICONROW *fn_1_2EAE4(M725_ICONROW *row, s16 del)
{
    if (row) {
        row->listener.vtbl = lbl_1_data_898;
        row->box.vtbl = lbl_1_data_898 + 4;
        if (&row->icons && &row->icons) {
            fn_1_2FE44(&row->icons, 0);
        }
        fn_1_2DFEC(&row->box, 0);
        fn_1_24798(&row->listener, 0);
        if (del > 0) {
            fn_1_1BA10(row);
        }
    }
    return row;
}

s32 fn_1_2EB88(M725_ICONROW *row)
{
    return row->value;
}

static inline M725_SPR2D *M725_IconFront(M725_ICONROW *row, s32 i)
{
    void **data = &row->icons.data;
    M725_ICON *icon = (M725_ICON *)*data + i;
    return &icon->spr[0];
}

/* Lights icons up to n (fading the changed ones), and returns the new count. */
static inline s32 M725_IconRowSet(M725_ICONROW *row, s32 n)
{
    s32 num = row->num;
    s32 target;
    s32 diff;
    s32 i;

    if (n < 0) {
        target = 0;
    }
    else if (n > num) {
        target = num;
    }
    else {
        target = n;
    }
    diff = target - row->value;
    if (diff > 0) {
        for (i = 0; i < diff; i++) {
            fn_1_30D28(M725_IconFront(row, row->value + i), 1.0f, 0.5f);
        }
    }
    else if (diff < 0) {
        for (i = 1; i <= -diff; i++) {
            fn_1_30D28(M725_IconFront(row, row->value - i), 0.0f, 0.5f);
        }
    }
    row->value += diff;
    return row->value;
}

s32 fn_1_2EB90(M725_ICONROW *row, s32 n)
{
    return M725_IconRowSet(row, n);
}

s32 fn_1_2ECBC(M725_ICONROW *row)
{
    return M725_IconRowSet(row, row->value + 1);
}

s32 fn_1_2EDEC(M725_ICONROW *row)
{
    return M725_IconRowSet(row, row->value - 1);
}

/* Places the box at x, y and centres the icons in it. */
void fn_1_2EF1C(M725_ICONROW *row, float x, float y)
{
    float iy;
    float ofs;
    float ix;
    M725_ICON *it;
    M725_ICON *end;

    fn_1_2E1EC(&row->box, x, y);
    iy = fn_1_2E050(&row->box);
    ofs = (fn_1_2E17C(&row->box) - row->num * 24) * 0.5;
    it = (M725_ICON *)row->icons.data;
    end = (M725_ICON *)row->icons.data + row->icons.size;
    ix = 12.0f + (ofs + fn_1_2E058(&row->box));
    for (; it != end; it++) {
        fn_1_30CF8(&it->spr[0], ix, iy);
        fn_1_30CF8(&it->spr[1], ix, iy);
        fn_1_30D04(&it->spr[0], 24.0f, 24.0f);
        fn_1_30D04(&it->spr[1], 24.0f, 24.0f);
        ix += 24.0f;
    }
}

BOOL fn_1_2F0AC(M725_ICONROW *row)
{
    return row->value >= row->num;
}

BOOL fn_1_2F0C8(M725_ICONROW *row)
{
    return row->value <= 0;
}

/* Shows every sprite. */
void fn_1_2F0DC(void)
{
    fn_1_30DE0(1.0f, 0.2f);
}

/* Hides every sprite. */
void fn_1_2F114(void)
{
    fn_1_30DE0(0.0f, 0.2f);
}

/* Follows the global fade, and pops each icon down to size as it lights. */
void fn_1_2F14C(M725_ICONROW *row)
{
    s32 i;

    fn_1_2E5E4(&row->box, fn_1_30E94());
    for (i = 0; i < row->num; i++) {
        M725_SPR2D *spr = M725_IconFront(row, i);
        float t = fn_1_30B84(spr);
        float scale = (1.0 - t) * lbl_1_rodata_C10 + t * 1.0;
        fn_1_30D10(spr, scale);
    }
}

static inline void M725_IconCopy(M725_ICON *dst, M725_ICON *src)
{
    if (dst) {
        fn_1_3081C(&dst->spr[0], &src->spr[0]);
        fn_1_3081C(&dst->spr[1], &src->spr[1]);
    }
}

static inline void M725_IconDestroy(M725_ICON *icon)
{
    if (icon) {
        fn_1_30A30(&icon->spr[1], -1);
        fn_1_30A30(&icon->spr[0], -1);
    }
}

/* vector<M725_ICON>::insert(pos, num, *value) */
void fn_1_2F238(M725_VECTOR *vec, M725_ICON *pos, u32 num, M725_ICON *value)
{
    M725_ICON *data;
    M725_ICON *end;
    u32 index;
    u32 i;

    if (num == 0) {
        return;
    }
    if (num > M725_ICON_MAX || vec->size > M725_ICON_MAX - num) {
        fprintf(M725_STDERR, "vector::insert length error\n");
        fn_800F6464();
    }
    data = (M725_ICON *)vec->data;
    index = pos - data;
    if (vec->size + num <= vec->cap) {
        M725_ICON tmp = *value;
        end = data + vec->size;
        /* make room: copy-construct the tail past the end, then move the rest up */
        for (i = vec->size; i > index; i--) {
            if (i - 1 + num >= vec->size) {
                M725_IconCopy(&data[i - 1 + num], &data[i - 1]);
            }
            else {
                data[i - 1 + num] = data[i - 1];
            }
        }
        for (i = 0; i < num; i++) {
            if (index + i >= vec->size) {
                M725_IconCopy(&data[index + i], &tmp);
            }
            else {
                data[index + i] = tmp;
            }
        }
        vec->size += num;
    }
    else {
        u32 newCap = vec->cap ? vec->cap : 1;
        M725_ICON *newData;
        M725_ICON *it;
        while (vec->size + num > newCap) {
            if (newCap < M725_ICON_MAX / 2) {
                newCap *= 2;
            }
            else {
                newCap = M725_ICON_MAX;
            }
        }
        newData = fn_1_1B910(newCap * sizeof(M725_ICON));
        if (newData == NULL) {
            fprintf(M725_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        for (i = 0; i < index; i++) {
            M725_IconCopy(&newData[i], &data[i]);
        }
        for (i = 0; i < num; i++) {
            M725_IconCopy(&newData[index + i], value);
        }
        for (i = index; i < vec->size; i++) {
            M725_IconCopy(&newData[i + num], &data[i]);
        }
        end = data + vec->size;
        for (it = end; it > data;) {
            it--;
            M725_IconDestroy(it);
        }
        if (data) {
            fn_1_1BA10(data);
        }
        vec->data = newData;
        vec->size += num;
        vec->cap = newCap;
    }
}

/* vector<M725_ICON>::reserve(num) */
void fn_1_2FB78(M725_VECTOR *vec, u32 num)
{
    if (num > vec->cap) {
        M725_ICON *newData;
        M725_ICON *it;
        M725_ICON *src;
        M725_ICON *end;
        u32 size = 0;
        if (num > M725_ICON_MAX) {
            fprintf(M725_STDERR, "vector::reserve length error\n");
            fn_800F6464();
        }
        newData = fn_1_1B910(num * sizeof(M725_ICON));
        if (newData == NULL) {
            fprintf(M725_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        it = newData;
        src = (M725_ICON *)vec->data;
        end = (M725_ICON *)vec->data + vec->size;
        for (; src < end; src++, it++) {
            M725_IconCopy(it, src);
            size++;
        }
        {
            void *oldData = vec->data;
            u32 oldSize = vec->size;
            vec->data = newData;
            vec->size = size;
            vec->cap = num;
            for (it = (M725_ICON *)oldData + oldSize; it > (M725_ICON *)oldData;) {
                it--;
                M725_IconDestroy(it);
            }
            if (oldData) {
                fn_1_1BA10(oldData);
            }
        }
    }
}

/* vector<M725_ICON>::clear() */
void fn_1_2FDC4(M725_VECTOR *vec)
{
    M725_ICON *data = (M725_ICON *)vec->data;
    M725_ICON *it = data + vec->size;

    while (it > data) {
        it--;
        M725_IconDestroy(it);
    }
    vec->size = 0;
}

M725_VECTOR *fn_1_2FE44(M725_VECTOR *vec, s16 del)
{
    if (vec) {
        M725_ICON *data = (M725_ICON *)vec->data;
        M725_ICON *it = data + vec->size;
        while (it > data) {
            it--;
            M725_IconDestroy(it);
        }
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

#ifdef __MWERKS__
asm void fn_1_2FF08(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_2EAE4
}
#endif
