/* from m784DLL/game:fn_1_20D8 */
M732_SPOTDBG *fn_1_66B8(M732_SPOTDBG *dbg, s16 del)
{
    if (dbg) {
        dbg->listener.vtbl = lbl_1_data_394;
        dbg->hook.vtbl = lbl_1_data_394 + 4;
        if (dbg) {
            dbg->listener.vtbl = lbl_1_data_3B8;
            dbg->hook.vtbl = lbl_1_data_3B8 + 4;
            fn_1_203A8(&dbg->hook, 0);
        }
        fn_1_1DE9C(&dbg->listener, 0);
        if (del > 0) {
            fn_1_12FB0(dbg);
        }
    }
    return dbg;
}
