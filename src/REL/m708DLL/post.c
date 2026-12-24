#include "REL/m708DLL.h"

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

void fn_1_23AC8(void) { }

/* ---- thread.cpp ---- */

void *fn_1_23CFC(void *arg);

s32 fn_1_23ACC(void)
{
    return OSGetThreadPriority(OSGetCurrentThread());
}

void *lbl_1_data_14D8[4] = { NULL, NULL, fn_1_23B6C, NULL };

M708_THREAD *fn_1_23AF0(M708_THREAD *th, u32 stackSize)
{
    s32 prio;
    th->vtbl = lbl_1_data_14D8;
    prio = OSGetThreadPriority(OSGetCurrentThread());
    fn_1_25A6C(&th->os, fn_1_23CFC, th, stackSize, prio, 1);
    OSInitSemaphore(&th->sem, 0);
    return th;
}

M708_THREAD *fn_1_23B6C(M708_THREAD *th, s16 del)
{
    if (th) {
        th->vtbl = lbl_1_data_14D8;
        fn_1_25C34(&th->os, -1);
        if (del > 0) {
            fn_1_C444(th);
        }
    }
    return th;
}

u8 fn_1_23BD0(M708_THREAD *th)
{
    return OSIsThreadTerminated(&th->os.thread) != 0;
}

/* Runs the thread until it yields or ends; returns the value it yielded. */
s32 fn_1_23C18(M708_THREAD *th, s32 value)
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
s32 fn_1_23C9C(M708_THREAD *th, s32 value)
{
    th->value = value;
    OSSignalSemaphore(&th->sem);
    OSSuspendThread(&th->os.thread);
    return th->value;
}

void *fn_1_23CFC(void *arg)
{
    M708_THREAD *th = arg;
    ((void (*)(M708_THREAD *, s32))th->vtbl[3])(th, th->value);
    OSSignalSemaphore(&th->sem);
    return NULL;
}
