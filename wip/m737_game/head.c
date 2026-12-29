#include "REL/m737DLL.h"
#include "REL/m737DLL_vec.h"
#include "game/mg/score.h"
#include "game/mic.h"
#include "game/mg/colman.h"
void fn_800821B0(void);

/* m737: an engine REL (see lib.c). The game code below is the minigame itself. TODO describe */


void __construct_array(void *block, void *ctor, void *dtor, u32 size, u32 num);
void __destroy_arr(void *block, void *dtor, u32 size, u32 num);

static inline void *M737_VecData(M737_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M737_VecFree(M737_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_1812C(data);
}

static inline void M737_VecInit(M737_VECTOR *vec)
{
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
}


#define M737_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M737_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))
#define M737_SETSTATE(obj, lbl)      \
    {                                \
        M737_PTMF next = lbl;        \
        (obj)->state = next;         \
    }
/* Virtual deleting destructor of a listener (vtable at 0x8). */
#define M737_VDEL(obj, del) ((void *(*)(void *, s16))((M737_LISTENER *)(obj))->vtbl[2])((obj), (del))
/* An absolute value written as a macro: its argument is evaluated again for the result. */
#define M737_ABS(x) ((x) < 0 ? -(x) : (x))

/* A handler that calls a member function on an object (registered with an event dispatcher). */
typedef struct M737_PTMFHANDLER_s {
    void **vtbl; /* 0x00 */
    M737_PTMF ptmf; /* 0x04 */
    void *obj; /* 0x10 */
} M737_PTMFHANDLER;

typedef struct M737_BOUND_s {
    M737_PTMF ptmf;
    void *obj;
} M737_BOUND;

/* ---- The game (game.c) ---- */
/* MSL's fpclassify for a float: 1 NaN, 2 infinite, 3 zero, 4 normal, 5 subnormal. */
static inline int M737_FpClass(float x)
{
    switch ((*(s32 *)&x) & 0x7F800000) {
        case 0x7F800000:
            if ((*(s32 *)&x) & 0x007FFFFF) {
                return 1;
            }
            else {
                return 2;
            }
        case 0:
            if ((*(s32 *)&x) & 0x007FFFFF) {
                return 5;
            }
            else {
                return 3;
            }
    }
    return 4;
