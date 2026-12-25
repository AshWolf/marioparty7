/* from m727DLL/lib:fn_1_21220 */
void fn_1_1D18(M732_VECTOR *vec, s16 *pos, s32 num, s16 *value)
{
    M732_VectorInsert(vec, pos, num, value, sizeof(s16), 0x7FFFFFFF);
}
