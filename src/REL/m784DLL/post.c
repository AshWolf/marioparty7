#include "REL/m784DLL.h"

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

void fn_1_23848(void) { }

/* ---- thread.cpp ---- */

u8 lbl_1_bss_AD0;

void *fn_1_23A7C(void *arg);

s32 fn_1_2384C(void)
{
    return OSGetThreadPriority(OSGetCurrentThread());
}

void *lbl_1_data_1648[4] = { NULL, NULL, fn_1_238EC, NULL };

M784_THREAD *fn_1_23870(M784_THREAD *th, u32 stackSize)
{
    s32 prio;
    th->vtbl = lbl_1_data_1648;
    prio = OSGetThreadPriority(OSGetCurrentThread());
    fn_1_23AD8(&th->os, fn_1_23A7C, th, stackSize, prio, 1);
    OSInitSemaphore(&th->sem, 0);
    return th;
}

M784_THREAD *fn_1_238EC(M784_THREAD *th, s16 del)
{
    if (th) {
        th->vtbl = lbl_1_data_1648;
        fn_1_23CA0(&th->os, -1);
        if (del > 0) {
            fn_1_1139C(th);
        }
    }
    return th;
}

u8 fn_1_23950(M784_THREAD *th)
{
    return OSIsThreadTerminated(&th->os.thread) != 0;
}

/* Runs the thread until it yields or ends; returns the value it yielded. */
s32 fn_1_23998(M784_THREAD *th, s32 value)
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
s32 fn_1_23A1C(M784_THREAD *th, s32 value)
{
    th->value = value;
    OSSignalSemaphore(&th->sem);
    OSSuspendThread(&th->os.thread);
    return th->value;
}

void *fn_1_23A7C(void *arg)
{
    M784_THREAD *th = arg;
    ((void (*)(M784_THREAD *, s32))th->vtbl[3])(th, th->value);
    OSSignalSemaphore(&th->sem);
    return NULL;
}

M784_OSTHREAD *fn_1_23AD8(M784_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr)
{
    u32 words = stackSize / 4;
    u32 *stack = fn_1_1131C(words * 4);
    th->stack = stack;
    fn_1_23BDC(th, func, arg, stack, words, prio, attr);
    return th;
}

M784_OSTHREAD *fn_1_23B60(M784_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr)
{
    th->stack = NULL;
    fn_1_23BDC(th, func, arg, stack, stackSize / 4, prio, attr);
    return th;
}

void fn_1_23BDC(M784_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr)
{
    fn_1_23ECC(stack, words);
    fn_1_23E58(stack, 0);
    if (!OSCreateThread(&th->thread, func, arg, stack + words, words * 4, prio, attr)) {
        OSPanic("thread.cpp", 102, "OSCreateThread() failed.");
    }
}

M784_OSTHREAD *fn_1_23CA0(M784_OSTHREAD *th, s16 del)
{
    if (th) {
        if (!OSIsThreadTerminated(&th->thread)) {
            OSCancelThread(&th->thread);
        }
        if (lbl_1_bss_AD0) {
            u32 total = (u32)th->thread.stackBase - (u32)th->thread.stackEnd;
            u32 remain = fn_1_23DB8(th);
            printf("delete CThread@%p\nstack remain/total = 0x%08x/0x%08x (%f%%)\n", th, remain, total, 100.0 * remain / total);
        }
        fn_1_11400(th->stack);
        if (del > 0) {
            fn_1_1139C(th);
        }
    }
    return th;
}

/* Bytes of stack never written. */
u32 fn_1_23DB8(M784_OSTHREAD *th)
{
    u32 *end = th->thread.stackEnd;
    u32 *p;
    u32 *base;
    if (fn_1_23E58(end, 1)) {
        OSPanic("thread.cpp", 133, "stack overflow\n");
    }
    p = end;
    base = (u32 *)th->thread.stackBase;
    while (p < base && *p == 0xDEADBABE) {
        p++;
    }
    return (u8 *)p - (u8 *)end;
}

/* Mode 0 writes the 32-byte guard at the stack's end, mode 1 checks it (TRUE if broken). */
BOOL fn_1_23E58(u32 *stack, s32 mode)
{
    u32 *end = (u32 *)((u8 *)stack + 0x20);
    switch (mode) {
        case 0:
            while (stack != end) {
                *stack++ = 0xDEADBABE;
            }
            break;
        case 1:
            while (stack != end) {
                if (*stack++ != 0xDEADBABE) {
                    return TRUE;
                }
            }
            break;
    }
    return FALSE;
}

void fn_1_23ECC(u32 *stack, u32 words)
{
    if (lbl_1_bss_AD0) {
        u32 *end = stack + words;
        while (stack != end) {
            *stack++ = 0xDEADBABE;
        }
    }
}

