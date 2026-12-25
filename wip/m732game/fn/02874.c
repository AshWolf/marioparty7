/* from m701DLL/game:fn_1_70 */
M732_PADCTRL *fn_1_2874(M732_PADCTRL *ctrl, M732_GPLAYER *player)
{
    M732_CtrlInit(&ctrl->base, player);
    ctrl->base.vtbl = lbl_1_data_1D4;
    ctrl->padNo = GwPlayerConf[player->playerNo].padNo;
    return ctrl;
}
