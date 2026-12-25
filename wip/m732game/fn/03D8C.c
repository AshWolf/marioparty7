/* from m716DLL/game:fn_1_654 */
M732_COMCTRL *fn_1_3D8C(M732_COMCTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.vtbl = lbl_1_data_1B0;
        fn_1_1D184(&ctrl->disp, -1);
        if (ctrl) {
            ctrl->base.vtbl = lbl_1_data_20C;
        }
        if (del > 0) {
            fn_1_12FB0(ctrl);
        }
    }
    return ctrl;
}
