/* from m783DLL/game:fn_1_1C88 */
M732_PADINPUT *fn_1_9EA8(M732_PADINPUT *in, s16 del)
{
    if (in) {
        in->base.vtbl = lbl_1_data_474;
        if (in) {
            in->base.vtbl = lbl_1_data_124;
        }
        if (del > 0) {
            fn_1_12FB0(in);
        }
    }
    return in;
}
