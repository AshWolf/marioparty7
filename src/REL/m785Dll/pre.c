#include "math.h"
#include "dolphin.h"

static inline float VecLen2D(float x, float z)
{
    return sqrtf(x * x + z * z);
}

/* Length of the 2D vector (x, z). */
float fn_1_0(float x, float z)
{
    return sqrtf(x * x + z * z);
}

/* Clamps the 2D vector (*x, *z) to at most max long. */
void fn_1_134(float *x, float *z, float max)
{
    float len = VecLen2D(*x, *z);
    if (len > max) {
        *x = max * (*x / len);
        *z = max * (*z / len);
    }
}

/* Clamps the integer 2D vector (*x, *z) to at most max long. */
void fn_1_2DC(s32 *x, s32 *z, float max)
{
    float len = VecLen2D(*x, *z);
    if (len > max) {
        *x = max * (*x / len);
        *z = max * (*z / len);
    }
}
