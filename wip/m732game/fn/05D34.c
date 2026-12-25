/* from m782DLL/game:fn_1_263C */
M732_ROSTER *fn_1_5D34(M732_ROSTER *obj, s16 del)
{
    if (obj) {
        obj->listener.vtbl = lbl_1_data_2B8;
        if (&obj->b && &obj->b && &obj->b && M732_VecData(&obj->b)) {
            M732_VecFree(&obj->b);
        }
        if (&obj->a && &obj->a && &obj->a && M732_VecData(&obj->a)) {
            M732_VecFree(&obj->a);
        }
        if (&obj->a) {
            lbl_1_bss_18 = NULL;
        }
        fn_1_1DE9C(&obj->listener, 0);
        if (del > 0) {
            fn_1_12FB0(obj);
        }
    }
    return obj;
}
