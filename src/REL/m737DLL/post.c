#include "REL/m737DLL.h"

typedef void (*VoidFunc)(void);

/* ---- startup.cpp: runs a NULL-terminated table of functions (_ctors, _dtors) ---- */

void __exec_table(const VoidFunc *table)
{
    VoidFunc func;
    while ((func = *table++)) {
        func();
    }
}

/* ---- subthread.cpp ---- */

void fn_1_2C6A8(void) { }

/* ---- thread.cpp ---- */

void *fn_1_2C8DC(void *arg);

s32 fn_1_2C6AC(void)
{
    return OSGetThreadPriority(OSGetCurrentThread());
}

void *lbl_1_data_C80[4] = { NULL, NULL, fn_1_2C74C, NULL };

M737_THREAD *fn_1_2C6D0(M737_THREAD *th, u32 stackSize)
{
    s32 prio;
    th->vtbl = lbl_1_data_C80;
    prio = OSGetThreadPriority(OSGetCurrentThread());
    fn_1_2E7A4(&th->os, fn_1_2C8DC, th, stackSize, prio, 1);
    OSInitSemaphore(&th->sem, 0);
    return th;
}

M737_THREAD *fn_1_2C74C(M737_THREAD *th, s16 del)
{
    if (th) {
        th->vtbl = lbl_1_data_C80;
        fn_1_2E96C(&th->os, -1);
        if (del > 0) {
            fn_1_1812C(th);
        }
    }
    return th;
}

u8 fn_1_2C7B0(M737_THREAD *th)
{
    return OSIsThreadTerminated(&th->os.thread) != 0;
}

/* Runs the thread until it yields or ends; returns the value it yielded. */
s32 fn_1_2C7F8(M737_THREAD *th, s32 value)
{
    if (OSIsThreadTerminated(&th->os.thread)) {
        return th->value;
    }
    th->value = value;
    OSResumeThread(&th->os.thread);
    OSWaitSemaphore(&th->sem);
    return th->value;
}

/* Called on the thread: hands value back to whoever resumed it and sleeps. */
s32 fn_1_2C87C(M737_THREAD *th, s32 value)
{
    th->value = value;
    OSSignalSemaphore(&th->sem);
    OSSuspendThread(&th->os.thread);
    return th->value;
}

void *fn_1_2C8DC(void *arg)
{
    M737_THREAD *th = arg;
    ((void (*)(M737_THREAD *, s32))th->vtbl[3])(th, th->value);
    OSSignalSemaphore(&th->sem);
    return NULL;
}
