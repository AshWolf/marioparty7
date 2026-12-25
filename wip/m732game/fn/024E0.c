/* from m727DLL/post:fn_1_24C34 */
M732_THREAD *fn_1_24E0(M732_THREAD *th, s16 del)
{
    if (th) {
        th->vtbl = lbl_1_data_1F8;
        fn_1_13450(&th->os, -1);
        if (del > 0) {
            fn_1_12FB0(th);
        }
    }
    return th;
}
