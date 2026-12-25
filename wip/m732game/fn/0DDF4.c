/* from m727DLL/game:fn_1_95C8 */
void fn_1_DDF4(s32 *out)
{
    s32 order[4];
    s32 i;

    M732_GroupOrder(order, 4);
    for (i = 0; i < 2; i++) {
        out[i] = order[i];
    }
}
