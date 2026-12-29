#ifndef M761DLL_VEC_H
#define M761DLL_VEC_H

#include "REL/m761DLL.h"

/* Generic std::vector<POD> helpers: the target instantiates one copy of each per element
 * type (fn_1_71CC, fn_1_1C35C, fn_1_21294, fn_1_2B728, ...). */
static inline void M761_VectorGrow(M761_VECTOR *vec, u32 newCap, u32 elemSize)
{
    u8 *data;
    data = fn_1_192B0(newCap * elemSize);
    if (data == NULL) {
        fprintf(M761_STDERR, "Memory allocation failure");
        fn_800F6464();
    }
    if (vec->size) {
        memcpy(data, vec->data, vec->size * elemSize);
    }
    if (vec->data) {
        fn_1_193B0(vec->data);
    }
    vec->data = data;
    vec->cap = newCap;
}

static inline void M761_VectorReserve(M761_VECTOR *vec, u32 num, u32 elemSize, u32 maxNum)
{
    if (num > vec->cap) {
        if (num > maxNum) {
            fprintf(M761_STDERR, "vector::reserve length error\n");
            fn_800F6464();
        }
        M761_VectorGrow(vec, num, elemSize);
    }
}

/* insert(pos, num, value) */
static inline void M761_VectorInsert(M761_VECTOR *vec, void *pos, u32 num, void *value, u32 elemSize, u32 maxNum)
{
    u32 index;
    u32 i;
    u8 *at;
    if (num == 0) {
        return;
    }
    if (num > maxNum || vec->size > maxNum - num) {
        fprintf(M761_STDERR, "vector::insert length error\n");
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
        M761_VectorGrow(vec, newCap, elemSize);
    }
    at = (u8 *)vec->data + index * elemSize;
    memmove(at + num * elemSize, at, (vec->size - index) * elemSize);
    for (i = 0; i < num; i++) {
        memcpy(at + i * elemSize, value, elemSize);
    }
    vec->size += num;
}

#endif
