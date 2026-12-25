/* from m727DLL/game:fn_1_9918 */
void fn_1_DF8C(s32 *first, s32 *last)
{
    s32 num;
    s32 *a;
    s32 *b;
    s32 *c;
    s32 *mid;
    s32 tmp;
    M732_PIVOT pred;

    for (;;) {
        num = last - first;
        if (num <= 1) {
            return;
        }
        if (num <= 20) {
            fn_1_E9F4(first, last);
            return;
        }
        if (!lbl_1_bss_7C) {
            lbl_1_bss_78 = -4;
            lbl_1_bss_7C = 1;
        }
        a = first + (num / 4 + lbl_1_bss_78 % 5);
        if (++lbl_1_bss_78 >= 5) {
            lbl_1_bss_78 = -4;
        }
        b = first + (num * 3 / 4 + lbl_1_bss_78 % 5);
        if (++lbl_1_bss_78 >= 5) {
            lbl_1_bss_78 = -4;
        }
        c = last - 1;
        fn_1_E1F0(a, b, c);
        pred.pivot = c;
        mid = fn_1_E2E0(first, c, &pred);
        if (mid == first) {
            tmp = *mid;
            *mid = *c;
            *c = tmp;
            mid++;
            pred.pivot = first;
            first = fn_1_E60C(mid, last, &pred);
            continue;
        }
        if (mid - first < last - mid) {
            fn_1_DF8C(first, mid);
            first = mid;
        }
        else {
            fn_1_DF8C(mid, last);
            last = mid;
        }
    }
}
