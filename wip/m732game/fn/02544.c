/* from m716DLL/game:fn_1_6C */
void fn_1_2544(M732_CTRL *ctrl)
{
    ctrl->input.x = 0.0f;
    ctrl->input.y = 0.0f;
    ctrl->input.btn = 0;
    ctrl->input.mag = 0.0f;
    ((void (*)(M732_CTRL *, M732_INPUT *))ctrl->vtbl[3])(ctrl, &ctrl->input);
}
