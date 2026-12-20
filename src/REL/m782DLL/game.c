#include "REL/m782DLL.h"
#include "REL/m782DLL_vec.h"

/* ---- controllers.cpp: the pad and the computer ---- */

void *lbl_1_bss_0; /* the stage */

s32 fn_1_71E8(void *stage, s32 slot, s32 side);
void fn_1_7230(void *stage, s32 slot, s32 side, s32 *vals);
void fn_1_72A4(void *stage, s32 slot, s32 *wants);
s32 fn_1_72E8(void *stage, s32 slot, s32 side);

extern void *lbl_1_data_60[];
extern void *lbl_1_data_70[];
extern void *lbl_1_data_80[];
extern void *lbl_1_data_90[];
extern void *lbl_1_data_A0[];


M782_PTMF lbl_1_data_0 = { 0, -1, fn_1_7C0 };
M782_PTMF lbl_1_data_C = { 0, -1, fn_1_8D4 };
M782_PTMF lbl_1_data_18 = { 0, -1, fn_1_918 };
M782_PTMF lbl_1_data_24 = { 0, -1, fn_1_95C };
M782_PTMF lbl_1_data_30 = { 0, -1, fn_1_610 };
M782_PTMF lbl_1_data_3C = { 0, -1, fn_1_614 };
M782_PTMF lbl_1_data_48 = { 0, -1, fn_1_610 };
M782_PTMF lbl_1_data_54 = { 0, -1, fn_1_610 };

#define M782_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))

M782_CTRL *fn_1_0(M782_CTRL *ctrl, M782_GPLAYER *player)
{
    ctrl->vtbl = lbl_1_data_80;
    ctrl->player = player;
    return ctrl;
}

M782_CTRL *fn_1_14(M782_CTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->vtbl = lbl_1_data_80;
        if (del > 0) {
            fn_1_F210(ctrl);
        }
    }
    return ctrl;
}

void fn_1_6C(M782_CTRL *ctrl)
{
    ctrl->input[0] = 0;
    ctrl->input[1] = 0;
    ((void (*)(M782_CTRL *, u8 *))ctrl->vtbl[3])(ctrl, ctrl->input);
}

M782_CTRL *fn_1_BC(M782_CTRL *ctrl, M782_GPLAYER *player)
{
    ctrl->vtbl = lbl_1_data_80;
    ctrl->player = player;
    ctrl->vtbl = lbl_1_data_70;
    return ctrl;
}

M782_CTRL *fn_1_DC(M782_CTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->vtbl = lbl_1_data_70;
        if (ctrl) {
            ctrl->vtbl = lbl_1_data_80;
        }
        if (del > 0) {
            fn_1_F210(ctrl);
        }
    }
    return ctrl;
}

/* The pad: two buttons. */
void fn_1_148(M782_CTRL *ctrl, u8 *input)
{
    s32 stick = fn_1_1F9B8(&ctrl->player->player);

    input[0] = (fn_1_1FEF8(&ctrl->player->player) & 0x4000) ? TRUE : FALSE;
    input[1] = (fn_1_1FEF8(&ctrl->player->player) & 0x2000) ? TRUE : FALSE;
}

static inline void M782_Bind(M782_EVDISPATCH *disp, M782_PTMF *ptmf, void *obj, s32 key)
{
    M782_BOUND bound;

    bound.ptmf = *ptmf;
    bound.obj = obj;
    fn_1_1074(disp, &bound, key);
}

M782_COMCTRL *fn_1_1F4(M782_COMCTRL *ctrl, M782_GPLAYER *player, s32 comDif, s32 side)
{
    M782_PTMF ptmf;

    ctrl->base.vtbl = lbl_1_data_80;
    ctrl->base.player = player;
    ctrl->base.vtbl = lbl_1_data_60;
    ctrl->comDif = comDif;
    ctrl->side = side;
    ctrl->sel = 0;
    fn_1_184BC(&ctrl->disp0, 0);
    fn_1_184BC(&ctrl->disp1, 1);
    ptmf = lbl_1_data_0;
    M782_Bind(&ctrl->disp0, &ptmf, ctrl, 0);
    ptmf = lbl_1_data_C;
    M782_Bind(&ctrl->disp0, &ptmf, ctrl, 2);
    ptmf = lbl_1_data_18;
    M782_Bind(&ctrl->disp0, &ptmf, ctrl, 3);
    ptmf = lbl_1_data_24;
    M782_Bind(&ctrl->disp1, &ptmf, ctrl, 2);
    ctrl->timer = 60.0f * (1.0f + fn_1_20ED0(3.0f));
    fn_1_BD4(ctrl);
    ctrl->state = lbl_1_data_30;
    return ctrl;
}

M782_COMCTRL *fn_1_53C(M782_COMCTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.vtbl = lbl_1_data_60;
        fn_1_18550(&ctrl->disp1, -1);
        fn_1_18550(&ctrl->disp0, -1);
        if (ctrl) {
            ctrl->base.vtbl = lbl_1_data_80;
        }
        if (del > 0) {
            fn_1_F210(ctrl);
        }
    }
    return ctrl;
}

void fn_1_5C0(M782_COMCTRL *ctrl, u8 *input)
{
    if (fn_1_EFC8(&ctrl->state)) {
        M782_CALLPTMF2(ctrl->state, ctrl, input);
    }
}

void fn_1_610(M782_COMCTRL *ctrl, u8 *input) { }

/* Presses its button when the stage's pointer reaches the slot it wants. */
void fn_1_614(M782_COMCTRL *ctrl, u8 *input)
{
    s32 slot = ctrl->base.player->slot;
    s32 side = ctrl->side;
    u8 *press = side == 0 ? input : input + 1;
    void *stage = lbl_1_bss_0;
    s32 mode = fn_1_71E8(stage, slot, side);
    s32 at = fn_1_72E8(stage, slot, side);
    BOOL found;
    s32 i;

    switch (mode) {
        case 1:
            if (--ctrl->timer > 0) {
                break;
            }
            if (ctrl->count > 0) {
                if (at == ctrl->target) {
                    break;
                }
                *press = TRUE;
                ctrl->count--;
                found = FALSE;
                for (i = 0; i < 3; i++) {
                    if (ctrl->wants[i] == ctrl->vals[at]) {
                        found = TRUE;
                        break;
                    }
                }
                if (found) {
                    fn_1_ED0(ctrl);
                }
                else {
                    fn_1_D2C(ctrl);
                }
            }
            else if (at == ctrl->target) {
                *press = TRUE;
                fn_1_D2C(ctrl);
            }
            break;
        case 0:
            if (at != ctrl->target && --ctrl->timer <= 0) {
                *press = TRUE;
                fn_1_D2C(ctrl);
            }
            break;
    }
}

static inline s32 M782_TargetOf(M782_COMCTRL *ctrl, s32 want)
{
    s32 i;
    float n;

    for (i = 0; i < 5; i++) {
        if (ctrl->vals[i] == want) {
            break;
        }
    }
    if (ctrl->side == 0) {
        n = 5.0f;
    }
    else {
        n = 5.0f;
    }
    return (i + (s32)n) % 5;
}

/* Round start: reads the values and what it wants. */
void fn_1_7C0(M782_COMCTRL *ctrl, M782_EVMSG *msg)
{
    void *stage = lbl_1_bss_0;
    s32 slot = ctrl->base.player->slot;
    s32 side = ctrl->side;

    fn_1_7230(stage, slot, side, ctrl->vals);
    fn_1_72A4(stage, slot, ctrl->wants);
    ctrl->target = M782_TargetOf(ctrl, ctrl->wants[0]);
}

void fn_1_8D4(M782_COMCTRL *ctrl, M782_EVMSG *msg)
{
    ctrl->state = lbl_1_data_3C;
}

void fn_1_918(M782_COMCTRL *ctrl, M782_EVMSG *msg)
{
    ctrl->state = lbl_1_data_48;
}

/* A slot stopped: crosses off what it got, then picks the next target. */
void fn_1_95C(M782_COMCTRL *ctrl, M782_EVMSG *msg)
{
    s32 slot = *(s32 *)msg->p2;
    s32 at;
    BOOL done;
    s32 i;

    if (slot != ctrl->base.player->slot) {
        return;
    }
    at = fn_1_72E8(lbl_1_bss_0, slot, ctrl->side);
    if (at == ctrl->target) {
        ctrl->wants[ctrl->sel] = -1;
        for (i = 0; i < 3; i++) {
            if (ctrl->wants[i] != -1) {
                ctrl->sel = i;
                break;
            }
        }
    }
    else {
        for (i = 0; i < 3; i++) {
            if (ctrl->vals[at] == ctrl->wants[i]) {
                ctrl->wants[i] = -1;
            }
        }
    }
    done = TRUE;
    for (i = 0; i < 3; i++) {
        if (ctrl->wants[i] >= 0) {
            done = FALSE;
        }
    }
    if (done) {
        ctrl->state = lbl_1_data_54;
        return;
    }
    ctrl->timer = 60.0f * (1.0f + fn_1_20ED0(2.0f));
    fn_1_BD4(ctrl);
    ctrl->target = M782_TargetOf(ctrl, ctrl->wants[ctrl->sel]);
}

/* How many wrong presses it makes before the right one. */
void fn_1_BD4(M782_COMCTRL *ctrl)
{
    switch (ctrl->comDif) {
        case 0:
            ctrl->count = fn_1_20E24() % 3 > 0 ? 3 : 2;
            break;
        case 1:
            ctrl->count = fn_1_20E24() % 2 + 2;
            break;
        case 2:
            ctrl->count = fn_1_20E24() % 3 > 0 ? 2 : 1;
            break;
        case 3:
            ctrl->count = fn_1_20E24() % 2;
            break;
        default:
            ctrl->count = fn_1_20E24() % 3 > 0 ? 3 : 2;
            break;
    }
}

void fn_1_D2C(M782_COMCTRL *ctrl)
{
    switch (ctrl->comDif) {
        case 0:
            ctrl->timer = 60.0f * (1.0f + fn_1_20ED0(3.0f));
            break;
        case 1:
            ctrl->timer = 60.0f * (1.0f + fn_1_20ED0(2.0f));
            break;
        case 2:
            ctrl->timer = 60.0f * (1.0f + fn_1_20ED0(2.0f));
            break;
        case 3:
            ctrl->timer = 60.0f * (1.0f + fn_1_20ED0(2.0f));
            break;
        default:
            ctrl->timer = 60.0f * (1.0f + fn_1_20ED0(3.0f));
            break;
    }
}

void fn_1_ED0(M782_COMCTRL *ctrl)
{
    switch (ctrl->comDif) {
        case 0:
            ctrl->timer = 60.0 * (2.5 + fn_1_20ED0(3.0f));
            break;
        case 1:
            ctrl->timer = 60.0 * (2.5 + fn_1_20ED0(2.0f));
            break;
        case 2:
            ctrl->timer = 60.0 * (2.5 + fn_1_20ED0(2.0f));
            break;
        case 3:
            ctrl->timer = 60.0 * (2.5 + fn_1_20ED0(2.0f));
            break;
        default:
            ctrl->timer = 60.0 * (2.5 + fn_1_20ED0(3.0f));
            break;
    }
}

/* Registers a member function of obj with the dispatcher for key. */
void fn_1_1074(M782_EVDISPATCH *disp, M782_BOUND *bound, s32 key)
{
    M782_PTMFHANDLER *handler = fn_1_F110(sizeof(M782_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_A0;
        handler->vtbl = lbl_1_data_90;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_18690(disp, (M782_EVHANDLER *)handler, key);
}

M782_PTMFHANDLER *fn_1_1124(M782_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_A0;
        if (del > 0) {
            fn_1_F210(handler);
        }
    }
    return handler;
}

M782_PTMFHANDLER *fn_1_117C(M782_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_90;
        if (handler) {
            handler->vtbl = lbl_1_data_A0;
        }
        if (del > 0) {
            fn_1_F210(handler);
        }
    }
    return handler;
}

void fn_1_11E8(M782_PTMFHANDLER *handler, M782_EVMSG *msg)
{
    M782_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

void *lbl_1_data_60[4] = { NULL, NULL, fn_1_53C, fn_1_5C0 };
void *lbl_1_data_70[4] = { NULL, NULL, fn_1_DC, fn_1_148 };
void *lbl_1_data_80[4] = { NULL, NULL, fn_1_14, NULL };
void *lbl_1_data_90[4] = { NULL, NULL, fn_1_117C, fn_1_11E8 };
void *lbl_1_data_A0[4] = { NULL, NULL, fn_1_1124, NULL };
