#include "REL/m748DLL.h"

/* The source-control tags of the three engine files in this unit. */
const char lbl_1_rodata_CC8[0xB0] = "$Id: startup.cpp,v 1.22 2005/09/05 12:04:36 shino Exp $\0"
                                    "$Id: subthread.cpp,v 1.22 2005/09/05 12:04:36 shino Exp $\0\0\0\0\0\0"
                                    "$Id: thread.cpp,v 1.22 2005/09/05 12:04:36 shino Exp $";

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

void fn_1_23774(void) { }

/* ---- thread.cpp ---- */

u8 lbl_1_bss_E78;

void *fn_1_239A8(void *arg);

s32 fn_1_23778(void)
{
    return OSGetThreadPriority(OSGetCurrentThread());
}

void *lbl_1_data_588[4] = { NULL, NULL, fn_1_23818, NULL };

M748_THREAD *fn_1_2379C(M748_THREAD *th, u32 stackSize)
{
    s32 prio;
    th->vtbl = lbl_1_data_588;
    prio = OSGetThreadPriority(OSGetCurrentThread());
    fn_1_23A04(&th->os, fn_1_239A8, th, stackSize, prio, 1);
    OSInitSemaphore(&th->sem, 0);
    return th;
}

M748_THREAD *fn_1_23818(M748_THREAD *th, s16 del)
{
    if (th) {
        th->vtbl = lbl_1_data_588;
        fn_1_23BCC(&th->os, -1);
        if (del > 0) {
            fn_1_1371C(th);
        }
    }
    return th;
}

u8 fn_1_2387C(M748_THREAD *th)
{
    return OSIsThreadTerminated(&th->os.thread) != 0;
}

/* Runs the thread until it yields or ends; returns the value it yielded. */
s32 fn_1_238C4(M748_THREAD *th, s32 value)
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
s32 fn_1_23948(M748_THREAD *th, s32 value)
{
    th->value = value;
    OSSignalSemaphore(&th->sem);
    OSSuspendThread(&th->os.thread);
    return th->value;
}

void *fn_1_239A8(void *arg)
{
    M748_THREAD *th = arg;
    ((void (*)(M748_THREAD *, s32))th->vtbl[3])(th, th->value);
    OSSignalSemaphore(&th->sem);
    return NULL;
}

M748_OSTHREAD *fn_1_23A04(M748_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr)
{
    u32 words = stackSize / 4;
    u32 *stack = fn_1_1369C(words * 4);
    th->stack = stack;
    fn_1_23B08(th, func, arg, stack, words, prio, attr);
    return th;
}

M748_OSTHREAD *fn_1_23A8C(M748_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr)
{
    th->stack = NULL;
    fn_1_23B08(th, func, arg, stack, stackSize / 4, prio, attr);
    return th;
}

void fn_1_23B08(M748_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr)
{
    fn_1_23DF8(stack, words);
    fn_1_23D84(stack, 0);
    if (!OSCreateThread(&th->thread, func, arg, stack + words, words * 4, prio, attr)) {
        OSPanic("thread.cpp", 102, "OSCreateThread() failed.");
    }
}

M748_OSTHREAD *fn_1_23BCC(M748_OSTHREAD *th, s16 del)
{
    if (th) {
        if (!OSIsThreadTerminated(&th->thread)) {
            OSCancelThread(&th->thread);
        }
        if (lbl_1_bss_E78) {
            u32 total = (u32)th->thread.stackBase - (u32)th->thread.stackEnd;
            u32 remain = fn_1_23CE4(th);
            printf("delete CThread@%p\nstack remain/total = 0x%08x/0x%08x (%f%%)\n", th, remain, total, 100.0 * remain / total);
        }
        fn_1_13780(th->stack);
        if (del > 0) {
            fn_1_1371C(th);
        }
    }
    return th;
}

/* Bytes of stack never written. */
u32 fn_1_23CE4(M748_OSTHREAD *th)
{
    u32 *end = th->thread.stackEnd;
    u32 *p;
    u32 *base;
    if (fn_1_23D84(end, 1)) {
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
BOOL fn_1_23D84(u32 *stack, s32 mode)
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

void fn_1_23DF8(u32 *stack, u32 words)
{
    if (lbl_1_bss_E78) {
        u32 *end = stack + words;
        while (stack != end) {
            *stack++ = 0xDEADBABE;
        }
    }
}

/* ---- timer.cpp ---- */

M748_TIMER *fn_1_23E44(M748_TIMER *timer, s32 type)
{
    switch (type) {
        case 0:
            timer->timer = MgTimerCreate(0);
            break;
        case 1:
            timer->timer = MgTimerCreate(1);
            break;
        case 2:
            timer->timer = MgTimerCreate(2);
            break;
    }
    fn_1_23FE8(timer, 2, 0);
    return timer;
}

M748_TIMER *fn_1_23EDC(M748_TIMER *timer, s16 del)
{
    if (timer) {
        MgTimerKill(timer->timer);
        if (del > 0) {
            fn_1_1371C(timer);
        }
    }
    return timer;
}

void fn_1_23F30(M748_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime)
{
    MgTimerParamSet(timer->timer, maxTime, endTime, recordTime);
}

s32 fn_1_23F78(M748_TIMER *timer)
{
    return MgTimerValueGet(timer->timer);
}

void fn_1_23FA8(M748_TIMER *timer, float x, float y)
{
    MgTimerPosSet(timer->timer, x, y);
}

/* Screen positions by timer type: x left, centre, right; y top, bottom. */
static const float lbl_1_rodata_DC0[3][3] = { { 50.0f, 526.0f, 288.0f }, { 100.0f, 493.0f, 296.75f }, { 100.0f, 493.0f, 296.75f } };
static const float lbl_1_rodata_DE4[3][2] = { { 61.0f, 419.0f }, { 75.0f, 421.0f }, { 75.0f, 421.0f } };

void fn_1_23FE8(M748_TIMER *timer, s32 x, s32 y)
{
    float posX = lbl_1_rodata_DC0[timer->timer->type][x];
    float posY = lbl_1_rodata_DE4[timer->timer->type][y];
    MgTimerPosSet(timer->timer, posX, posY);
}

void fn_1_24098(M748_TIMER *timer, float *x, float *y)
{
    MgTimerPosGet(timer->timer, x, y);
}

void fn_1_240D8(M748_TIMER *timer, s32 offType)
{
    switch (offType) {
        case 0:
            MgTimerModeOnSet(timer->timer, 0);
            break;
        case 1:
            MgTimerModeOnSet(timer->timer, 1);
            break;
        case 2:
            MgTimerModeOnSet(timer->timer, 2);
            break;
    }
}

void fn_1_2415C(M748_TIMER *timer)
{
    MgTimerModeOffSet(timer->timer);
}

void fn_1_2418C(M748_TIMER *timer)
{
    if (timer->timer->stopF == 0) {
        timer->timer->stopF = 1;
        timer->timer->mode = 1;
    }
}

void fn_1_241B8(M748_TIMER *timer)
{
    MgTimerRecordDispOn(timer->timer);
}

void fn_1_241E8(M748_TIMER *timer)
{
    MgTimerKill(timer->timer);
    timer->timer = MgTimerCreate(0);
}

u8 fn_1_24224(M748_TIMER *timer)
{
    return MgTimerDoneCheck(timer->timer) != 0;
}

void fn_1_24264(M748_TIMER *timer, s32 recordTime)
{
    if (!_CheckFlag(0x10010)) {
        MgTimerRecordSet(timer->timer, recordTime);
    }
}

void fn_1_242B0(M748_TIMER *timer, u8 r, u8 g, u8 b)
{
    MgTimerBackColorSet(timer->timer, r, g, b);
}
