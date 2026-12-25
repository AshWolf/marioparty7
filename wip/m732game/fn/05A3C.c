/* from m782DLL/game:fn_1_2344 */
M732_ROSTER *fn_1_5A3C(M732_ROSTER *obj)
{
    u8 *base;
    fn_1_1DDC0(&obj->listener, 5);
    base = (u8 *)&obj->a;
    if (base) {
        base -= 0x10;
    }
    lbl_1_bss_18 = (M732_ROSTER *)base;
    obj->listener.vtbl = lbl_1_data_2B8;
    M732_VecInit(&obj->a);
    M732_VecInit(&obj->b);
    fn_1_5E7C(obj);
    fn_1_610C(obj);
    return obj;
}
