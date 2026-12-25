/* from m727DLL/lib:fn_1_10200 */
M732_VECTOR *fn_1_4C3C(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec->data) {
            fn_1_12FB0(vec->data);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}
