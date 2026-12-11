/* Variant of executor.c used by some RELs (bootDll, m701, m703, m789, ...): their
   _prolog/_epilog keep the table pointer in r0 before copying it to r31. */
typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];
void ObjectSetup(void);

int _prolog(void)
{
    const VoidFunc *ctor;
    for (ctor = _ctors; *ctor != 0; ctor++) {
        (*ctor)();
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    const VoidFunc *dtor;
    for (dtor = _dtors; *dtor != 0; dtor++) {
        (*dtor)();
    }
}
