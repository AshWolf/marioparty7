/* Variant of executor.c used by the RELs built on the shared C++ engine (m701, m702, m748, ...):
   _prolog and _epilog run their table through __exec_table, which comes right after them in
   the REL's own code. */
typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];
void ObjectSetup(void);
void __exec_table(const VoidFunc *table);

void _prolog(void)
{
    __exec_table(_ctors);
    ObjectSetup();
}

void _epilog(void)
{
    __exec_table(_dtors);
}
