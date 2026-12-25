/* from m716DLL/game:fn_1_6CC */
void fn_1_3E04(M732_COMCTRL *ctrl, M732_INPUT *input)
{
    if (fn_1_12D68(&ctrl->state)) {
        M732_CALLPTMF2(ctrl->state, ctrl, input);
    }
}
