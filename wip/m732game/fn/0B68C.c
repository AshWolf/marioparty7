/* from m727DLL/game:fn_1_55A4 */
M732_MODEL **fn_1_B68C(M732_MODEL **slot, s16 del)
{
    M732_MODEL *model;

    if (slot) {
        model = *slot;
        if (model) {
            if (model) {
                fn_1_21EF4(model, -1);
            }
            fn_1_12FB0(model);
        }
        if (del > 0) {
            fn_1_12FB0(slot);
        }
    }
    return slot;
}
