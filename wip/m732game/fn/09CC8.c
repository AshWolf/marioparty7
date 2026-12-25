/* from m716DLL/game:fn_1_96D8 */
M732_CURTAIN *fn_1_9CC8(M732_CURTAIN *curtain, s16 del)
{
    if (curtain) {
        curtain->listener.vtbl = lbl_1_data_444;
        fn_1_1D184(&curtain->disp, -1);
        fn_1_1DE9C(&curtain->listener, 0);
        if (curtain) {
            lbl_1_bss_10 = NULL;
        }
        if (del > 0) {
            fn_1_12FB0(curtain);
        }
    }
    return curtain;
}
