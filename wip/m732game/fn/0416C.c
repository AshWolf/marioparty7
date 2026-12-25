/* from m783DLL/game:fn_1_1C88 */
M732_PADINPUT *fn_1_416C(M732_PADINPUT *in, s16 del)
{
    if (in) {
        in->base.vtbl = lbl_1_data_1E8;
        if (in) {
            in->base.vtbl = lbl_1_data_20C;
        }
        if (del > 0) {
            fn_1_12FB0(in);
        }
    }
    return in;
}
