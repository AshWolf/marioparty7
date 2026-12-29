#include "REL/m737DLL.h"

/* sub1.cpp: a row of icons on a score box, num of them, value lit (a lives or stars meter). */

const double lbl_1_rodata_A88 = 4.0;
const char lbl_1_rodata_A90[0x38] = "$Id: startup.cpp,v 1.22 2005/09/05 12:04:36 shino Exp $";
const char lbl_1_rodata_AC8[0x40] = "$Id: subthread.cpp,v 1.22 2005/09/05 12:04:36 shino Exp $";

void *lbl_1_data_C08[7] = { NULL, NULL, fn_1_2B1D8, fn_1_2B840, NULL, NULL, fn_1_2C5FC };

/* The most icons a vector can hold (0xFFFFFFFF / sizeof(M737_ICON)). */
#define M737_ICON_MAX 0x1999999

static inline void M737_IconRowInit(M737_ICONROW *row, s32 num)
{
    M737_VECTOR *vec;
    row->listener.vtbl = lbl_1_data_C08;
    row->box.vtbl = lbl_1_data_C08 + 4;
    vec = &row->icons;
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
    row->num = num;
}

M737_ICONROW *fn_1_2AD4C(M737_ICONROW *row, s32 num, u32 *dataNums)
{
    fn_1_21CB4(&row->listener, 0x3EC);
    fn_1_2A3F4(&row->box, num * 24, 48);
    M737_IconRowInit(row, num);
    fn_1_2B044(row, num, dataNums);
    return row;
}

M737_VECTOR *fn_1_2AE04(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec) {
            fn_1_2C538(vec, 0);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

M737_VECTOR *fn_1_2AE64(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        fn_1_2C538(vec, 0);
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

M737_ICONROW *fn_1_2AEBC(M737_ICONROW *row, s32 num, s32 charNo, u32 *dataNums)
{
    fn_1_21CB4(&row->listener, 0x3EC);
    fn_1_2A4B0(&row->box, num * 24, 48, charNo);
    M737_IconRowInit(row, num);
    fn_1_2B044(row, num, dataNums);
    return row;
}

M737_ICONROW *fn_1_2AF7C(M737_ICONROW *row, s32 num, u8 *charTbl, s32 charNum, u32 *dataNums)
{
    fn_1_21CB4(&row->listener, 0x3EC);
    fn_1_2A564(&row->box, num * 24, 48, charTbl, charNum);
    M737_IconRowInit(row, num);
    fn_1_2B044(row, num, dataNums);
    return row;
}

/* Makes the num icons: each a dark back (dataNums[0]) and a lit front (dataNums[1]). */
void fn_1_2B044(M737_ICONROW *row, s32 num, u32 *dataNums)
{
    M737_ICON icon;
    M737_ICON *ip;
    s32 i;

    row->value = 0;
    ip = &icon;
    fn_1_2CD48(&ip->spr[0], dataNums == NULL ? 0xBA000E : dataNums[0], 0);
    fn_1_2CD48(&ip->spr[1], dataNums == NULL ? 0xBA000F : dataNums[1], 1);
    fn_1_2D404(&icon.spr[0], 4.0f);
    fn_1_2D41C(&icon.spr[0], 0.0f, 0.0f);
    fn_1_2C26C(&row->icons, num);
    fn_1_2C4B8(&row->icons);
    for (i = 0; i < num; i++) {
        M737_ICON *end = (M737_ICON *)row->icons.data + row->icons.size;
        fn_1_2B92C(&row->icons, end, 1, &icon);
    }
    fn_1_2D124(&icon.spr[1], -1);
    fn_1_2D124(&icon.spr[0], -1);
}

M737_ICON *fn_1_2B174(M737_ICON *icon, s16 del)
{
    if (icon) {
        fn_1_2D124(&icon->spr[1], -1);
        fn_1_2D124(&icon->spr[0], -1);
        if (del > 0) {
            fn_1_1812C(icon);
        }
    }
    return icon;
}

M737_ICONROW *fn_1_2B1D8(M737_ICONROW *row, s16 del)
{
    if (row) {
        row->listener.vtbl = lbl_1_data_C08;
        row->box.vtbl = lbl_1_data_C08 + 4;
        if (&row->icons && &row->icons) {
            fn_1_2C538(&row->icons, 0);
        }
        fn_1_2A6E0(&row->box, 0);
        fn_1_21D90(&row->listener, 0);
        if (del > 0) {
            fn_1_1812C(row);
        }
    }
    return row;
}

s32 fn_1_2B27C(M737_ICONROW *row)
{
    return row->value;
}

static inline M737_SPR2D *M737_IconFront(M737_ICONROW *row, s32 i)
{
    void **data = &row->icons.data;
    M737_ICON *icon = (M737_ICON *)*data + i;
    return &icon->spr[0];
}

/* Lights icons up to n (fading the changed ones), and returns the new count. */
static inline s32 M737_IconRowSet(M737_ICONROW *row, s32 n)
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
            fn_1_2D41C(M737_IconFront(row, row->value + i), 1.0f, 0.5f);
        }
    }
    else if (diff < 0) {
        for (i = 1; i <= -diff; i++) {
            fn_1_2D41C(M737_IconFront(row, row->value - i), 0.0f, 0.5f);
        }
    }
    row->value += diff;
    return row->value;
}

s32 fn_1_2B284(M737_ICONROW *row, s32 n)
{
    return M737_IconRowSet(row, n);
}

s32 fn_1_2B3B0(M737_ICONROW *row)
{
    return M737_IconRowSet(row, row->value + 1);
}

s32 fn_1_2B4E0(M737_ICONROW *row)
{
    return M737_IconRowSet(row, row->value - 1);
}

/* Places the box at x, y and centres the icons in it. */
void fn_1_2B610(M737_ICONROW *row, float x, float y)
{
    float iy;
    float ofs;
    float ix;
    M737_ICON *it;
    M737_ICON *end;

    fn_1_2A8E0(&row->box, x, y);
    iy = fn_1_2A744(&row->box);
    ofs = (fn_1_2A870(&row->box) - row->num * 24) * 0.5;
    it = (M737_ICON *)row->icons.data;
    end = (M737_ICON *)row->icons.data + row->icons.size;
    ix = 12.0f + (ofs + fn_1_2A74C(&row->box));
    for (; it != end; it++) {
        fn_1_2D3EC(&it->spr[0], ix, iy);
        fn_1_2D3EC(&it->spr[1], ix, iy);
        fn_1_2D3F8(&it->spr[0], 24.0f, 24.0f);
        fn_1_2D3F8(&it->spr[1], 24.0f, 24.0f);
        ix += 24.0f;
    }
}

BOOL fn_1_2B7A0(M737_ICONROW *row)
{
    return row->value >= row->num;
}

BOOL fn_1_2B7BC(M737_ICONROW *row)
{
    return row->value <= 0;
}

/* Shows every sprite. */
void fn_1_2B7D0(void)
{
    fn_1_2D4D4(1.0f, 0.2f);
}

/* Hides every sprite. */
void fn_1_2B808(void)
{
    fn_1_2D4D4(0.0f, 0.2f);
}

/* Follows the global fade, and pops each icon down to size as it lights. */
void fn_1_2B840(M737_ICONROW *row)
{
    s32 i;

    fn_1_2ACD8(&row->box, fn_1_2D588());
    for (i = 0; i < row->num; i++) {
        M737_SPR2D *spr = M737_IconFront(row, i);
        float t = fn_1_2D278(spr);
        float scale = (1.0 - t) * lbl_1_rodata_A88 + t * 1.0;
        fn_1_2D404(spr, scale);
    }
}

static inline void M737_IconCopy(M737_ICON *dst, M737_ICON *src)
{
    if (dst) {
        fn_1_2CF10(&dst->spr[0], &src->spr[0]);
        fn_1_2CF10(&dst->spr[1], &src->spr[1]);
    }
}

static inline void M737_IconDestroy(M737_ICON *icon)
{
    if (icon) {
        fn_1_2D124(&icon->spr[1], -1);
        fn_1_2D124(&icon->spr[0], -1);
    }
}

/* vector<M737_ICON>::insert(pos, num, *value) */
void fn_1_2B92C(M737_VECTOR *vec, M737_ICON *pos, u32 num, M737_ICON *value)
{
    M737_ICON *data;
    M737_ICON *end;
    u32 index;
    u32 i;

    if (num == 0) {
        return;
    }
    if (num > M737_ICON_MAX || vec->size > M737_ICON_MAX - num) {
        fprintf(M737_STDERR, "vector::insert length error\n");
        fn_800F6464();
    }
    data = (M737_ICON *)vec->data;
    index = pos - data;
    if (vec->size + num <= vec->cap) {
        M737_ICON tmp = *value;
        end = data + vec->size;
        /* make room: copy-construct the tail past the end, then move the rest up */
        for (i = vec->size; i > index; i--) {
            if (i - 1 + num >= vec->size) {
                M737_IconCopy(&data[i - 1 + num], &data[i - 1]);
            }
            else {
                data[i - 1 + num] = data[i - 1];
            }
        }
        for (i = 0; i < num; i++) {
            if (index + i >= vec->size) {
                M737_IconCopy(&data[index + i], &tmp);
            }
            else {
                data[index + i] = tmp;
            }
        }
        vec->size += num;
    }
    else {
        u32 newCap = vec->cap ? vec->cap : 1;
        M737_ICON *newData;
        M737_ICON *it;
        while (vec->size + num > newCap) {
            if (newCap < M737_ICON_MAX / 2) {
                newCap *= 2;
            }
            else {
                newCap = M737_ICON_MAX;
            }
        }
        newData = fn_1_1802C(newCap * sizeof(M737_ICON));
        if (newData == NULL) {
            fprintf(M737_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        for (i = 0; i < index; i++) {
            M737_IconCopy(&newData[i], &data[i]);
        }
        for (i = 0; i < num; i++) {
            M737_IconCopy(&newData[index + i], value);
        }
        for (i = index; i < vec->size; i++) {
            M737_IconCopy(&newData[i + num], &data[i]);
        }
        end = data + vec->size;
        for (it = end; it > data;) {
            it--;
            M737_IconDestroy(it);
        }
        if (data) {
            fn_1_1812C(data);
        }
        vec->data = newData;
        vec->size += num;
        vec->cap = newCap;
    }
}

/* vector<M737_ICON>::reserve(num) */
void fn_1_2C26C(M737_VECTOR *vec, u32 num)
{
    if (num > vec->cap) {
        M737_ICON *newData;
        M737_ICON *it;
        M737_ICON *src;
        M737_ICON *end;
        u32 size = 0;
        if (num > M737_ICON_MAX) {
            fprintf(M737_STDERR, "vector::reserve length error\n");
            fn_800F6464();
        }
        newData = fn_1_1802C(num * sizeof(M737_ICON));
        if (newData == NULL) {
            fprintf(M737_STDERR, "Memory allocation failure");
            fn_800F6464();
        }
        it = newData;
        src = (M737_ICON *)vec->data;
        end = (M737_ICON *)vec->data + vec->size;
        for (; src < end; src++, it++) {
            M737_IconCopy(it, src);
            size++;
        }
        {
            void *oldData = vec->data;
            u32 oldSize = vec->size;
            vec->data = newData;
            vec->size = size;
            vec->cap = num;
            for (it = (M737_ICON *)oldData + oldSize; it > (M737_ICON *)oldData;) {
                it--;
                M737_IconDestroy(it);
            }
            if (oldData) {
                fn_1_1812C(oldData);
            }
        }
    }
}

/* vector<M737_ICON>::clear() */
void fn_1_2C4B8(M737_VECTOR *vec)
{
    M737_ICON *data = (M737_ICON *)vec->data;
    M737_ICON *it = data + vec->size;

    while (it > data) {
        it--;
        M737_IconDestroy(it);
    }
    vec->size = 0;
}

M737_VECTOR *fn_1_2C538(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        M737_ICON *data = (M737_ICON *)vec->data;
        M737_ICON *it = data + vec->size;
        while (it > data) {
            it--;
            M737_IconDestroy(it);
        }
        vec->size = 0;
        if (vec->data) {
            fn_1_1812C(vec->data);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

#ifdef __MWERKS__
asm void fn_1_2C5FC(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_2B1D8
}
#endif
