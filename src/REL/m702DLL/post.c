#include "REL/m702DLL.h"

typedef void (*VoidFunc)(void);

/* ---- startup.cpp: runs a NULL-terminated table of functions (_ctors, _dtors) ---- */

void __exec_table(const VoidFunc *table)
{
    VoidFunc func;
    while ((func = *table++) != NULL) {
        func();
    }
}

/* ---- subthread.cpp ---- */

void fn_1_21C58(void) { }

/* ---- thread.cpp ---- */

u8 lbl_1_bss_B00;

void *fn_1_21E8C(void *arg);

s32 fn_1_21C5C(void)
{
    return OSGetThreadPriority(OSGetCurrentThread());
}

void *lbl_1_data_13B0[4] = { NULL, NULL, fn_1_21CFC, NULL };

M702_THREAD *fn_1_21C80(M702_THREAD *th, u32 stackSize)
{
    s32 prio;
    th->vtbl = lbl_1_data_13B0;
    prio = OSGetThreadPriority(OSGetCurrentThread());
    fn_1_21EE8(&th->os, fn_1_21E8C, th, stackSize, prio, 1);
    OSInitSemaphore(&th->sem, 0);
    return th;
}

M702_THREAD *fn_1_21CFC(M702_THREAD *th, s16 del)
{
    if (th) {
        th->vtbl = lbl_1_data_13B0;
        fn_1_220B0(&th->os, -1);
        if (del > 0) {
            fn_1_F4B0(th);
        }
    }
    return th;
}

u8 fn_1_21D60(M702_THREAD *th)
{
    return OSIsThreadTerminated(&th->os.thread) != 0;
}

/* Runs the thread until it yields or ends; returns the value it yielded. */
s32 fn_1_21DA8(M702_THREAD *th, s32 value)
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
s32 fn_1_21E2C(M702_THREAD *th, s32 value)
{
    th->value = value;
    OSSignalSemaphore(&th->sem);
    OSSuspendThread(&th->os.thread);
    return th->value;
}

void *fn_1_21E8C(void *arg)
{
    M702_THREAD *th = arg;
    ((void (*)(M702_THREAD *, s32))th->vtbl[3])(th, th->value);
    OSSignalSemaphore(&th->sem);
    return NULL;
}

M702_OSTHREAD *fn_1_21EE8(M702_OSTHREAD *th, void *(*func)(void *), void *arg, u32 stackSize, s32 prio, u16 attr)
{
    u32 words = stackSize / 4;
    u32 *stack = fn_1_F430(words * 4);
    th->stack = stack;
    fn_1_21FEC(th, func, arg, stack, words, prio, attr);
    return th;
}

M702_OSTHREAD *fn_1_21F70(M702_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 stackSize, s32 prio, u16 attr)
{
    th->stack = NULL;
    fn_1_21FEC(th, func, arg, stack, stackSize / 4, prio, attr);
    return th;
}

void fn_1_21FEC(M702_OSTHREAD *th, void *(*func)(void *), void *arg, u32 *stack, u32 words, s32 prio, u16 attr)
{
    fn_1_222DC(stack, words);
    fn_1_22268(stack, 0);
    if (!OSCreateThread(&th->thread, func, arg, stack + words, words * 4, prio, attr)) {
        OSPanic("thread.cpp", 102, "OSCreateThread() failed.");
    }
}

M702_OSTHREAD *fn_1_220B0(M702_OSTHREAD *th, s16 del)
{
    if (th) {
        if (!OSIsThreadTerminated(&th->thread)) {
            OSCancelThread(&th->thread);
        }
        if (lbl_1_bss_B00) {
            u32 total = (u32)th->thread.stackBase - (u32)th->thread.stackEnd;
            u32 remain = fn_1_221C8(th);
            printf("delete CThread@%p\nstack remain/total = 0x%08x/0x%08x (%f%%)\n", th, remain, total, 100.0 * remain / total);
        }
        fn_1_F514(th->stack);
        if (del > 0) {
            fn_1_F4B0(th);
        }
    }
    return th;
}

/* Bytes of stack never written. */
u32 fn_1_221C8(M702_OSTHREAD *th)
{
    u32 *end = th->thread.stackEnd;
    u32 *p;
    u32 *base;
    if (fn_1_22268(end, 1)) {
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
BOOL fn_1_22268(u32 *stack, s32 mode)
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

void fn_1_222DC(u32 *stack, u32 words)
{
    if (lbl_1_bss_B00) {
        u32 *end = stack + words;
        while (stack != end) {
            *stack++ = 0xDEADBABE;
        }
    }
}

/* ---- timer.cpp ---- */

M702_TIMER *fn_1_22328(M702_TIMER *timer, s32 type)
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
    fn_1_224CC(timer, 2, 0);
    return timer;
}

M702_TIMER *fn_1_223C0(M702_TIMER *timer, s16 del)
{
    if (timer) {
        MgTimerKill(timer->timer);
        if (del > 0) {
            fn_1_F4B0(timer);
        }
    }
    return timer;
}

void fn_1_22414(M702_TIMER *timer, s32 maxTime, s32 endTime, s32 recordTime)
{
    MgTimerParamSet(timer->timer, maxTime, endTime, recordTime);
}

s32 fn_1_2245C(M702_TIMER *timer)
{
    return MgTimerValueGet(timer->timer);
}

void fn_1_2248C(M702_TIMER *timer, float x, float y)
{
    MgTimerPosSet(timer->timer, x, y);
}

/* Screen positions by timer type: x left, centre, right; y top, bottom. */
static const float lbl_1_rodata_E80[3][3] = { { 50.0f, 526.0f, 288.0f }, { 100.0f, 493.0f, 296.75f }, { 100.0f, 493.0f, 296.75f } };
static const float lbl_1_rodata_EA4[3][2] = { { 61.0f, 419.0f }, { 75.0f, 421.0f }, { 75.0f, 421.0f } };

void fn_1_224CC(M702_TIMER *timer, s32 x, s32 y)
{
    float posX = lbl_1_rodata_E80[timer->timer->type][x];
    float posY = lbl_1_rodata_EA4[timer->timer->type][y];
    MgTimerPosSet(timer->timer, posX, posY);
}

void fn_1_2257C(M702_TIMER *timer, float *x, float *y)
{
    MgTimerPosGet(timer->timer, x, y);
}

void fn_1_225BC(M702_TIMER *timer, s32 offType)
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

void fn_1_22640(M702_TIMER *timer)
{
    MgTimerModeOffSet(timer->timer);
}

void fn_1_22670(M702_TIMER *timer)
{
    if (timer->timer->stopF == 0) {
        timer->timer->stopF = 1;
        timer->timer->mode = 1;
    }
}

void fn_1_2269C(M702_TIMER *timer)
{
    MgTimerRecordDispOn(timer->timer);
}

void fn_1_226CC(M702_TIMER *timer)
{
    MgTimerKill(timer->timer);
    timer->timer = MgTimerCreate(0);
}

u8 fn_1_22708(M702_TIMER *timer)
{
    return MgTimerDoneCheck(timer->timer) != 0;
}

void fn_1_22748(M702_TIMER *timer, s32 recordTime)
{
    if (!_CheckFlag(0x10010)) {
        MgTimerRecordSet(timer->timer, recordTime);
    }
}

void fn_1_22794(M702_TIMER *timer, u8 r, u8 g, u8 b)
{
    MgTimerBackColorSet(timer->timer, r, g, b);
}
