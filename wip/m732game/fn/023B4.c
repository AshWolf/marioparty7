/* from m727DLL/lib:fn_1_170F8 */
M732_EVRECV *fn_1_23B4(M732_EVRECV *recv, s16 del)
{
    if (recv) {
        recv->vtbl = lbl_1_data_20C;
        if (del > 0) {
            fn_1_12FB0(recv);
        }
    }
    return recv;
}
