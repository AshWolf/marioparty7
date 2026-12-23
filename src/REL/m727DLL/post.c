#include "REL/m727DLL.h"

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

void fn_1_24B90(void) { }

/* ---- thread.cpp ---- */

u8 lbl_1_bss_AD0;

void *fn_1_24DC4(void *arg);

s32 fn_1_24B94(void)
{
    return OSGetThreadPriority(OSGetCurrentThread());
}

void *lbl_1_data_1460[4] = { NULL, NULL, fn_1_24C34, NULL };

M727_THREAD *fn_1_24BB8(M727_THREAD *th, u32 stackSize)
{
    s32 prio;
    th->vtbl = lbl_1_data_1460;
    prio = OSGetThreadPriority(OSGetCurrentThread());
    fn_1_24E20(&th->os, fn_1_24DC4, th, stackSize, prio, 1);
    OSInitSemaphore(&th->sem, 0);
    return th;
}

M727_THREAD *fn_1_24C34(M727_THREAD *th, s16 del)
{
    if (th) {
        th->vtbl = lbl_1_data_1460;
        fn_1_24FE8(&th->os, -1);
        if (del > 0) {
            fn_1_E3F4(th);
        }
    }
    return th;
}

u8 fn_1_24C98(M727_THREAD *th)
{
    return OSIsThreadTerminated(&th->os.thread) != 0;
}

/* Runs the thread until it yields or ends; returns the value it yielded. */
s32 fn_1_24CE0(M727_THREAD *th, s32 value)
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
s32 fn_1_24D64(M727_THREAD *th, s32 value)
{
    th->value = value;
    OSSignalSemaphore(&th->sem);
    OSSuspendThread(&th->os.thread);
    return th->value;
}

void *fn_1_24DC4(void *arg)
{
    M727_THREAD *th = arg;
    ((void (*)(M727_THREAD *, s32))th->vtbl[3])(th, th->value);
    OSSignalSemaphore(&th->sem);
    return NULL;
}

M727_OSTHREAD *fn_1_24E20(M727_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr)
{
    u32 words = stackSize / 4;
    u32 *stack = fn_1_E374(words * 4);
    th->stack = stack;
    fn_1_24F24(th, func, arg, stack, words, prio, attr);
    return th;
}

M727_OSTHREAD *fn_1_24EA8(M727_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr)
{
    th->stack = NULL;
    fn_1_24F24(th, func, arg, stack, stackSize / 4, prio, attr);
    return th;
}

void fn_1_24F24(M727_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr)
{
    fn_1_25214(stack, words);
    fn_1_251A0(stack, 0);
    if (!OSCreateThread(&th->thread, func, arg, stack + words, words * 4, prio, attr)) {
        OSPanic("thread.cpp", 102, "OSCreateThread() failed.");
    }
}

M727_OSTHREAD *fn_1_24FE8(M727_OSTHREAD *th, s16 del)
{
    if (th) {
        if (!OSIsThreadTerminated(&th->thread)) {
            OSCancelThread(&th->thread);
        }
        if (lbl_1_bss_AD0) {
            u32 total = (u32)th->thread.stackBase - (u32)th->thread.stackEnd;
            u32 remain = fn_1_25100(th);
            printf("delete CThread@%p\nstack remain/total = 0x%08x/0x%08x (%f%%)\n", th, remain, total, 100.0 * remain / total);
        }
        fn_1_E458(th->stack);
        if (del > 0) {
            fn_1_E3F4(th);
        }
    }
    return th;
}

/* Bytes of stack never written. */
u32 fn_1_25100(M727_OSTHREAD *th)
{
    u32 *end = th->thread.stackEnd;
    u32 *p;
    u32 *base;
    if (fn_1_251A0(end, 1)) {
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
BOOL fn_1_251A0(u32 *stack, s32 mode)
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

void fn_1_25214(u32 *stack, u32 words)
{
    if (lbl_1_bss_AD0) {
        u32 *end = stack + words;
        while (stack != end) {
            *stack++ = 0xDEADBABE;
        }
    }
}

/* ---- timer.cpp ---- */

M727_TIMER *fn_1_25260(M727_TIMER *timer, s32 type)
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
    fn_1_25404(timer, 2, 0);
    return timer;
}

M727_TIMER *fn_1_252F8(M727_TIMER *timer, s16 del)
{
    if (timer) {
        MgTimerKill(timer->timer);
        if (del > 0) {
            fn_1_E3F4(timer);
        }
    }
    return timer;
}

void fn_1_2534C(M727_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime)
{
    MgTimerParamSet(timer->timer, maxTime, endTime, recordTime);
}

s32 fn_1_25394(M727_TIMER *timer)
{
    return MgTimerValueGet(timer->timer);
}

void fn_1_253C4(M727_TIMER *timer, float x, float y)
{
    MgTimerPosSet(timer->timer, x, y);
}

/* The source-control tag of timer.cpp. */
static const char M727_TimerId[0x38] = "$Id: timer.cpp,v 1.22 2005/09/05 12:04:36 shino Exp $";

/* Screen positions by timer type: x left, centre, right; y top, bottom. */
static const float lbl_1_rodata_988[3][3] = { { 50.0f, 526.0f, 288.0f }, { 100.0f, 493.0f, 296.75f }, { 100.0f, 493.0f, 296.75f } };
static const float lbl_1_rodata_9AC[3][2] = { { 61.0f, 419.0f }, { 75.0f, 421.0f }, { 75.0f, 421.0f } };

void fn_1_25404(M727_TIMER *timer, s32 x, s32 y)
{
    float posX = lbl_1_rodata_988[timer->timer->type][x];
    float posY = lbl_1_rodata_9AC[timer->timer->type][y];
    MgTimerPosSet(timer->timer, posX, posY);
}

void fn_1_254B4(M727_TIMER *timer, float *x, float *y)
{
    MgTimerPosGet(timer->timer, x, y);
}

void fn_1_254F4(M727_TIMER *timer, s32 offType)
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

void fn_1_25578(M727_TIMER *timer)
{
    MgTimerModeOffSet(timer->timer);
}

void fn_1_255A8(M727_TIMER *timer)
{
    if (timer->timer->stopF == 0) {
        timer->timer->stopF = 1;
        timer->timer->mode = 1;
    }
}

void fn_1_255D4(M727_TIMER *timer)
{
    MgTimerRecordDispOn(timer->timer);
}

void fn_1_25604(M727_TIMER *timer)
{
    MgTimerKill(timer->timer);
    timer->timer = MgTimerCreate(0);
}

u8 fn_1_25640(M727_TIMER *timer)
{
    return MgTimerDoneCheck(timer->timer) != 0;
}

void fn_1_25680(M727_TIMER *timer, s32 recordTime)
{
    if (!_CheckFlag(0x10010)) {
        MgTimerRecordSet(timer->timer, recordTime);
    }
}

void fn_1_256CC(M727_TIMER *timer, u8 r, u8 g, u8 b)
{
    MgTimerBackColorSet(timer->timer, r, g, b);
}
