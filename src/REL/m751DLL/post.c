#include "REL/m751DLL.h"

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

void fn_1_2D4B8(void) { }

/* ---- thread.cpp ---- */

u8 lbl_1_bss_A70;

void *fn_1_2D6EC(void *arg);

s32 fn_1_2D4BC(void)
{
    return OSGetThreadPriority(OSGetCurrentThread());
}

void *lbl_1_data_16F0[4] = { NULL, NULL, fn_1_2D55C, NULL };

M751_THREAD *fn_1_2D4E0(M751_THREAD *th, u32 stackSize)
{
    s32 prio;
    th->vtbl = lbl_1_data_16F0;
    prio = OSGetThreadPriority(OSGetCurrentThread());
    fn_1_2D748(&th->os, fn_1_2D6EC, th, stackSize, prio, 1);
    OSInitSemaphore(&th->sem, 0);
    return th;
}

M751_THREAD *fn_1_2D55C(M751_THREAD *th, s16 del)
{
    if (th) {
        th->vtbl = lbl_1_data_16F0;
        fn_1_2D910(&th->os, -1);
        if (del > 0) {
            fn_1_19C9C(th);
        }
    }
    return th;
}

u8 fn_1_2D5C0(M751_THREAD *th)
{
    return OSIsThreadTerminated(&th->os.thread) != 0;
}

/* Runs the thread until it yields or ends; returns the value it yielded. */
s32 fn_1_2D608(M751_THREAD *th, s32 value)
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
s32 fn_1_2D68C(M751_THREAD *th, s32 value)
{
    th->value = value;
    OSSignalSemaphore(&th->sem);
    OSSuspendThread(&th->os.thread);
    return th->value;
}

void *fn_1_2D6EC(void *arg)
{
    M751_THREAD *th = arg;
    ((void (*)(M751_THREAD *, s32))th->vtbl[3])(th, th->value);
    OSSignalSemaphore(&th->sem);
    return NULL;
}

M751_OSTHREAD *fn_1_2D748(M751_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr)
{
    u32 words = stackSize / 4;
    u32 *stack = fn_1_19C1C(words * 4);
    th->stack = stack;
    fn_1_2D84C(th, func, arg, stack, words, prio, attr);
    return th;
}

M751_OSTHREAD *fn_1_2D7D0(M751_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr)
{
    th->stack = NULL;
    fn_1_2D84C(th, func, arg, stack, stackSize / 4, prio, attr);
    return th;
}

void fn_1_2D84C(M751_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr)
{
    fn_1_2DB3C(stack, words);
    fn_1_2DAC8(stack, 0);
    if (!OSCreateThread(&th->thread, func, arg, stack + words, words * 4, prio, attr)) {
        OSPanic("thread.cpp", 102, "OSCreateThread() failed.");
    }
}

M751_OSTHREAD *fn_1_2D910(M751_OSTHREAD *th, s16 del)
{
    if (th) {
        if (!OSIsThreadTerminated(&th->thread)) {
            OSCancelThread(&th->thread);
        }
        if (lbl_1_bss_A70) {
            u32 total = (u32)th->thread.stackBase - (u32)th->thread.stackEnd;
            u32 remain = fn_1_2DA28(th);
            printf("delete CThread@%p\nstack remain/total = 0x%08x/0x%08x (%f%%)\n", th, remain, total, 100.0 * remain / total);
        }
        fn_1_19D00(th->stack);
        if (del > 0) {
            fn_1_19C9C(th);
        }
    }
    return th;
}

/* Bytes of stack never written. */
u32 fn_1_2DA28(M751_OSTHREAD *th)
{
    u32 *end = th->thread.stackEnd;
    u32 *p;
    u32 *base;
    if (fn_1_2DAC8(end, 1)) {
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
BOOL fn_1_2DAC8(u32 *stack, s32 mode)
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

void fn_1_2DB3C(u32 *stack, u32 words)
{
    if (lbl_1_bss_A70) {
        u32 *end = stack + words;
        while (stack != end) {
            *stack++ = 0xDEADBABE;
        }
    }
}

/* ---- timer.cpp ---- */

M751_TIMER *fn_1_2DB88(M751_TIMER *timer, s32 type)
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
    fn_1_2DD2C(timer, 2, 0);
    return timer;
}

M751_TIMER *fn_1_2DC20(M751_TIMER *timer, s16 del)
{
    if (timer) {
        MgTimerKill(timer->timer);
        if (del > 0) {
            fn_1_19C9C(timer);
        }
    }
    return timer;
}

void fn_1_2DC74(M751_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime)
{
    MgTimerParamSet(timer->timer, maxTime, endTime, recordTime);
}

s32 fn_1_2DCBC(M751_TIMER *timer)
{
    return MgTimerValueGet(timer->timer);
}

void fn_1_2DCEC(M751_TIMER *timer, float x, float y)
{
    MgTimerPosSet(timer->timer, x, y);
}

/* The source-control tag of timer.cpp. */
static const char M751_TimerId[0x38] = "$Id: timer.cpp,v 1.22 2005/09/05 12:04:36 shino Exp $";

/* Screen positions by timer type: x left, centre, right; y top, bottom. */
static const float lbl_1_rodata_12D8[3][3] = { { 50.0f, 526.0f, 288.0f }, { 100.0f, 493.0f, 296.75f }, { 100.0f, 493.0f, 296.75f } };
static const float lbl_1_rodata_12FC[3][2] = { { 61.0f, 419.0f }, { 75.0f, 421.0f }, { 75.0f, 421.0f } };

void fn_1_2DD2C(M751_TIMER *timer, s32 x, s32 y)
{
    float posX = lbl_1_rodata_12D8[timer->timer->type][x];
    float posY = lbl_1_rodata_12FC[timer->timer->type][y];
    MgTimerPosSet(timer->timer, posX, posY);
}

void fn_1_2DDDC(M751_TIMER *timer, float *x, float *y)
{
    MgTimerPosGet(timer->timer, x, y);
}

void fn_1_2DE1C(M751_TIMER *timer, s32 offType)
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

void fn_1_2DEA0(M751_TIMER *timer)
{
    MgTimerModeOffSet(timer->timer);
}

void fn_1_2DED0(M751_TIMER *timer)
{
    if (timer->timer->stopF == 0) {
        timer->timer->stopF = 1;
        timer->timer->mode = 1;
    }
}

void fn_1_2DEFC(M751_TIMER *timer)
{
    MgTimerRecordDispOn(timer->timer);
}

void fn_1_2DF2C(M751_TIMER *timer)
{
    MgTimerKill(timer->timer);
    timer->timer = MgTimerCreate(0);
}

u8 fn_1_2DF68(M751_TIMER *timer)
{
    return MgTimerDoneCheck(timer->timer) != 0;
}

void fn_1_2DFA8(M751_TIMER *timer, s32 recordTime)
{
    if (!_CheckFlag(0x10010)) {
        MgTimerRecordSet(timer->timer, recordTime);
    }
}

void fn_1_2DFF4(M751_TIMER *timer, u8 r, u8 g, u8 b)
{
    MgTimerBackColorSet(timer->timer, r, g, b);
}
