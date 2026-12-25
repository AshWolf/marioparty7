/* from m727DLL/lib:fn_1_10434 */
void fn_1_4CC0(M732_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M732_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}
