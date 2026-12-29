#include "REL/m725DLL.h"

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

void fn_1_2FFB4(void) { }

/* ---- thread.cpp ---- */

void *fn_1_301E8(void *arg);

s32 fn_1_2FFB8(void)
{
    return OSGetThreadPriority(OSGetCurrentThread());
}

void *lbl_1_data_910[4] = { NULL, NULL, fn_1_30058, NULL };

M725_THREAD *fn_1_2FFDC(M725_THREAD *th, u32 stackSize)
{
    s32 prio;
    th->vtbl = lbl_1_data_910;
    prio = OSGetThreadPriority(OSGetCurrentThread());
    fn_1_320B0(&th->os, fn_1_301E8, th, stackSize, prio, 1);
    OSInitSemaphore(&th->sem, 0);
    return th;
}

M725_THREAD *fn_1_30058(M725_THREAD *th, s16 del)
{
    if (th) {
        th->vtbl = lbl_1_data_910;
        fn_1_32278(&th->os, -1);
        if (del > 0) {
            fn_1_1BA10(th);
        }
    }
    return th;
}

u8 fn_1_300BC(M725_THREAD *th)
{
    return OSIsThreadTerminated(&th->os.thread) != 0;
}

/* Runs the thread until it yields or ends; returns the value it yielded. */
s32 fn_1_30104(M725_THREAD *th, s32 value)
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
s32 fn_1_30188(M725_THREAD *th, s32 value)
{
    th->value = value;
    OSSignalSemaphore(&th->sem);
    OSSuspendThread(&th->os.thread);
    return th->value;
}

void *fn_1_301E8(void *arg)
{
    M725_THREAD *th = arg;
    ((void (*)(M725_THREAD *, s32))th->vtbl[3])(th, th->value);
    OSSignalSemaphore(&th->sem);
    return NULL;
}
