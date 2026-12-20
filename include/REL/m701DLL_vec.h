#ifndef M701DLL_VEC_H
#define M701DLL_VEC_H

#include "REL/m701DLL.h"

/* Generic std::vector<POD> helpers: the target instantiates one copy of each per element
 * type (fn_1_11374, fn_1_12EE0, fn_1_17F40, fn_1_20708, fn_1_1368, ...). */
static inline void M701_VectorGrow(M701_VECTOR *vec, u32 newCap, u32 elemSize)
{
    u8 *data;
    data = fn_1_1206C(newCap * elemSize);
    if (data == NULL) {
        fprintf(M701_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (vec->size) {
        memcpy(data, vec->data, vec->size * elemSize);
    }
    if (vec->data) {
        fn_1_1216C(vec->data);
    }
    vec->data = data;
    vec->cap = newCap;
}

static inline void M701_VectorReserve(M701_VECTOR *vec, u32 num, u32 elemSize, u32 maxNum)
{
    if (num > vec->cap) {
        if (num > maxNum) {
            fprintf(M701_STDERR, "vector::reserve length error\n");
            fn_800F6464();
        }
        M701_VectorGrow(vec, num, elemSize);
    }
}

/* insert(pos, num, value) */
static inline void M701_VectorInsert(M701_VECTOR *vec, void *pos, u32 num, void *value, u32 elemSize, u32 maxNum)
{
    u32 index;
    u32 i;
    u8 *at;
    if (num == 0) {
        return;
    }
    if (num > maxNum || vec->size > maxNum - num) {
        fprintf(M701_STDERR, "vector::insert length error\n");
        fn_800F6464();
    }
    index = ((u8 *)pos - (u8 *)vec->data) / elemSize;
    if (vec->size + num > vec->cap) {
        u32 newCap = vec->cap ? vec->cap : 1;
        while (vec->size + num > newCap) {
            if (newCap < maxNum / 2) {
                newCap *= 2;
            }
            else {
                newCap = maxNum;
            }
        }
        M701_VectorGrow(vec, newCap, elemSize);
    }
    at = (u8 *)vec->data + index * elemSize;
    memmove(at + num * elemSize, at, (vec->size - index) * elemSize);
    for (i = 0; i < num; i++) {
        memcpy(at + i * elemSize, value, elemSize);
    }
    vec->size += num;
}

#endif
