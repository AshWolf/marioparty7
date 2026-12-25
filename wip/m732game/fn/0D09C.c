/* from m727DLL/game:fn_1_FE0 */
void **fn_1_D09C(void **ptr, s16 del)
{
    void *obj;
    if (ptr) {
        obj = *ptr;
        if (obj) {
            obj = M732_VDEL(obj, 1);
        }
        if (del > 0) {
            fn_1_12FB0(ptr);
        }
    }
    return ptr;
}
