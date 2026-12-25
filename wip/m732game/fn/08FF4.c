/* from m783DLL/game:fn_1_8CA0 */
M732_RACE *fn_1_8FF4(M732_RACE *race, s16 del)
{
    if (race) {
        race->recv.vtbl = lbl_1_data_3B8;
        race->listener.vtbl = lbl_1_data_3B8 + 4;
        fn_1_203A8(&race->listener, 0);
        fn_1_1DE9C(&race->recv, 0);
        if (del > 0) {
            fn_1_12FB0(race);
        }
    }
    return race;
}
