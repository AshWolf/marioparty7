/* from m701DLL/game:fn_1_2330 */
M732_PADCTRL *fn_1_40F4(M732_PADCTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.vtbl = lbl_1_data_1D4;
        if (ctrl) {
            ctrl->base.vtbl = lbl_1_data_1F8;
            fn_1_13450(&ctrl->base.pad, -1);
        }
        if (del > 0) {
            fn_1_12FB0(ctrl);
        }
    }
    return ctrl;
}
