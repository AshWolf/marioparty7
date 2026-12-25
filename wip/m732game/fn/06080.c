/* from m727DLL/lib:fn_1_F238 */
M732_VECTOR *fn_1_6080(M732_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec->data) {
            fn_1_12FB0(vec->data);
        }
        if (del > 0) {
            fn_1_12FB0(vec);
        }
    }
    return vec;
}
