#include "REL/m744Dll.h"

M744_TASK *lbl_1_bss_7BC;
M744_TASK *lbl_1_bss_7B8;
M744_TASK *lbl_1_bss_7B4;
M744_TASK *lbl_1_bss_7B0;
M744_TASK *lbl_1_bss_7AC;
M744_TASK *lbl_1_bss_7A8;

s32 fn_1_C450(M744_TASK *task)
{
    lbl_1_bss_7A8 = (M744_TASK *)task->func;
    if (lbl_1_bss_7A8 == NULL) {
        return 0;
    }
    return lbl_1_bss_7A8->id;
}

s32 fn_1_C494(void)
{
    lbl_1_bss_7A8 = (M744_TASK *)lbl_1_bss_7A8->func;
    if (lbl_1_bss_7A8 == NULL) {
        return 0;
    }
    return lbl_1_bss_7A8->id;
}

void fn_1_C4E4(s32 num)
{
    M744_TASK *task;
    s32 i;
    lbl_1_bss_7BC = HuMemDirectMallocNum(HEAP_HEAP, num * sizeof(M744_TASK), HU_MEMNUM_OVL);
    lbl_1_bss_7B0 = lbl_1_bss_7BC;
    lbl_1_bss_7B8 = NULL;
    lbl_1_bss_7B4 = NULL;
    task = lbl_1_bss_7BC;
    for (i = 0; i < num - 1; i++, task++) {
        task->prev = NULL;
        task->next = task + 1;
        task->func = NULL;
        task->arg = NULL;
        task->id = i;
    }
    task->prev = NULL;
    task->next = NULL;
    task->func = NULL;
    task->arg = NULL;
    task->id = i;
}

s32 fn_1_C5E0(M744_TASKFUNC func, void *arg)
{
    M744_TASK *task = lbl_1_bss_7B0;
    if (task == NULL) {
        return -1;
    }
    lbl_1_bss_7B0 = task->next;
    if (lbl_1_bss_7B8 == NULL) {
        lbl_1_bss_7B8 = task;
    }
    task->prev = lbl_1_bss_7B4;
    if (lbl_1_bss_7B4) {
        lbl_1_bss_7B4->next = task;
    }
    lbl_1_bss_7B4 = task;
    task->next = NULL;
    task->func = func;
    task->arg = arg;
    return task->id;
}

void fn_1_C69C(s32 id)
{
    if (id != -1) {
        fn_1_C6E4(&lbl_1_bss_7BC[id]);
    }
}

void fn_1_C6E4(M744_TASK *task)
{
    if (task->prev) {
        task->prev->next = task->next;
    }
    else {
        lbl_1_bss_7B8 = task->next;
    }
    if (task->next) {
        task->next->prev = task->prev;
    }
    else {
        lbl_1_bss_7B4 = task->prev;
    }
    task->prev = NULL;
    task->next = lbl_1_bss_7B0;
    lbl_1_bss_7B0 = task;
    task->func = NULL;
    task->arg = NULL;
}

void fn_1_C774(void)
{
    M744_TASK *task;
    M744_TASK *next;
    for (task = lbl_1_bss_7B8; task; task = next) {
        next = task->next;
        if (task->func && task->func(task->arg)) {
            if (task->prev) {
                task->prev->next = task->next;
            }
            else {
                lbl_1_bss_7B8 = task->next;
            }
            if (task->next) {
                task->next->prev = task->prev;
            }
            else {
                lbl_1_bss_7B4 = task->prev;
            }
            task->prev = NULL;
            task->next = lbl_1_bss_7B0;
            lbl_1_bss_7B0 = task;
            task->func = NULL;
            task->arg = NULL;
        }
    }
}

void fn_1_C870(void)
{
    HuMemDirectFree(lbl_1_bss_7BC);
}
