/* from m716DLL/game:fn_1_192C */
void fn_1_50D4(M732_VECTOR *vec)
{
    M732_MODEL **it = (M732_MODEL **)vec->data;
    M732_MODEL **end = (M732_MODEL **)vec->data + vec->size;
    M732_MODEL *model;

    while (it != end) {
        model = *it++;
        if (model) {
            if (model) {
                fn_1_21EF4(model, -1);
            }
            fn_1_12FB0(model);
        }
    }
    vec->size = 0;
}
