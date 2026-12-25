/* from m716DLL/game:fn_1_E4 */
M732_CTRL *fn_1_25BC(M732_CTRL *ctrl, struct M732_GPLAYER_s *player)
{
    ctrl->vtbl = lbl_1_data_20C;
    ctrl->player = player;
    ctrl->vtbl = lbl_1_data_1E8;
    return ctrl;
}
