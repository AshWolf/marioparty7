#include "REL/m741DLL.h"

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

void fn_1_27B2C(void) { }

/* ---- thread.cpp ---- */

void *fn_1_27D60(void *arg);

s32 fn_1_27B30(void)
{
    return OSGetThreadPriority(OSGetCurrentThread());
}

void *lbl_1_data_12A8[4] = { NULL, NULL, fn_1_27BD0, NULL };

M741_THREAD *fn_1_27B54(M741_THREAD *th, u32 stackSize)
{
    s32 prio;
    th->vtbl = lbl_1_data_12A8;
    prio = OSGetThreadPriority(OSGetCurrentThread());
    fn_1_27DBC(&th->os, fn_1_27D60, th, stackSize, prio, 1);
    OSInitSemaphore(&th->sem, 0);
    return th;
}

M741_THREAD *fn_1_27BD0(M741_THREAD *th, s16 del)
{
    if (th) {
        th->vtbl = lbl_1_data_12A8;
        fn_1_27F84(&th->os, -1);
        if (del > 0) {
            fn_1_10E5C(th);
        }
    }
    return th;
}

u8 fn_1_27C34(M741_THREAD *th)
{
    return OSIsThreadTerminated(&th->os.thread) != 0;
}

/* Runs the thread until it yields or ends; returns the value it yielded. */
s32 fn_1_27C7C(M741_THREAD *th, s32 value)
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
s32 fn_1_27D00(M741_THREAD *th, s32 value)
{
    th->value = value;
    OSSignalSemaphore(&th->sem);
    OSSuspendThread(&th->os.thread);
    return th->value;
}

void *fn_1_27D60(void *arg)
{
    M741_THREAD *th = arg;
    ((void (*)(M741_THREAD *, s32))th->vtbl[3])(th, th->value);
    OSSignalSemaphore(&th->sem);
    return NULL;
}
