/* from m711DLL/game:fn_1_2670 */
s16 *fn_1_1CA0(M732_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M732_STDERR, "vector::at index out of range");
        fn_800F6464();
    }
    return (s16 *)vec->data + i;
}
