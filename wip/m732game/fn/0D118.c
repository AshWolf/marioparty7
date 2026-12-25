/* from m716DLL/game:fn_1_21E0 */
struct M732_GTIMER_s **fn_1_D118(struct M732_GTIMER_s **owner, s16 del)
{
    if (owner) {
        fn_1_23730(*owner, 1);
        if (del > 0) {
            fn_1_12FB0(owner);
        }
    }
    return owner;
}
