/* from m716DLL/game:fn_1_ABC */
void fn_1_41D8(M732_EVDISPATCH *disp, M732_BOUND *bound, s32 key)
{
    M732_PTMFHANDLER *handler = fn_1_12EB0(sizeof(M732_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_124;
        handler->vtbl = lbl_1_data_22C;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_1D2C4(disp, (M732_EVHANDLER *)handler, key);
}
