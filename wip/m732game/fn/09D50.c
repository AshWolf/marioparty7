/* from m727DLL/game:fn_1_14FC */
M732_TREE *fn_1_9D50(M732_TREE *tree, s16 del)
{
    if (tree) {
        lbl_1_bss_10 = NULL;
        if (del > 0) {
            fn_1_12FB0(tree);
        }
    }
    return tree;
}
