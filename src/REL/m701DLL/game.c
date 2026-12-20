#include "REL/m701DLL.h"
#include "REL/m701DLL_vec.h"

static inline void *M701_VecData(M701_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M701_VecFree(M701_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_1216C(data);
}

#define M701_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M701_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))
#define M701_SETSTATE(obj, lbl)      \
    {                                \
        M701_PTMF next = lbl;        \
        (obj)->state = next;         \
    }

/* MgActorColNormalSet copies the ground normal under the actor into its second argument. */
void MgActorColNormalSet(MGACTOR *actorP, HuVecF *normal);

/* Functions of later files. */
double fn_1_2658(double sec);
float fn_1_266C(float sec);
s32 fn_1_2680(s32 sec);
void fn_1_2688(M701_EVRECV *recv, M701_EVMSG *msg);
M701_COMCTRL *fn_1_2690(M701_EVRECV *recv, s16 del);
s32 fn_1_8914(M701_WORLD *world, s32 slot);

/* ---- controllers (first file) ---- */

s32 lbl_1_bss_0;
float lbl_1_bss_4;
M701_WORLD *lbl_1_bss_8;

float lbl_1_data_0[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
float lbl_1_data_10[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

const float lbl_1_rodata_10[4] = { 15.0f, 30.0f, 60.0f, 100.0f };
const float lbl_1_rodata_20[4] = { 25.0f, 20.0f, 10.0f, 0.0f };

extern void *lbl_1_data_F4[];
extern void *lbl_1_data_11C[];
extern void *lbl_1_data_130[];

/* Reads the controller: the virtual read fills in. */
void fn_1_0(M701_CTRL *ctrl)
{
    ctrl->in.x = 0.0f;
    ctrl->in.y = 0.0f;
    ctrl->in.mag = 0.0f;
    ((void (*)(M701_CTRL *, M701_PADIN *))ctrl->vtbl[3])(ctrl, &ctrl->in);
}

static inline void M701_CtrlInit(M701_CTRL *ctrl, M701_GPLAYER *player)
{
    ctrl->vtbl = lbl_1_data_130;
    ctrl->player = player;
    fn_1_12578(&ctrl->pad, 1, 0.0f);
}

M701_PADCTRL *fn_1_70(M701_PADCTRL *ctrl, M701_GPLAYER *player)
{
    M701_CtrlInit(&ctrl->base, player);
    ctrl->base.vtbl = lbl_1_data_11C;
    ctrl->padNo = GwPlayerConf[player->playerNo].padNo;
    return ctrl;
}

void fn_1_10C(M701_PADCTRL *ctrl, M701_PADIN *in)
{
    s32 padNo = ctrl->padNo;
    float x = HuPadStkXf[padNo];
    float y = HuPadStkYf[padNo];
    M701_WORLD *world;

    in->x = x;
    in->y = y;
    in->mag = sqrtf(x * x + y * y);
    in->btnDown = HuPadBtnDown[padNo];
    in->btn = HuPadBtn[padNo];
    world = lbl_1_bss_8;
}

M701_PTMF lbl_1_data_20 = { 0, -1, fn_1_868 };

M701_COMCTRL *fn_1_394(M701_COMCTRL *ctrl, M701_GPLAYER *player, s32 slot, s32 level)
{
    M701_CtrlInit(&ctrl->base, player);
    fn_1_16C14(&ctrl->recv);
    ctrl->base.vtbl = lbl_1_data_F4;
    ctrl->recv.vtbl = lbl_1_data_F4 + 5;
    ctrl->unk64 = 1;
    ctrl->level = level;
    ctrl->timer = 0;
    fn_1_250C(&ctrl->list);
    fn_1_16D1C(&ctrl->recv, 0);
    printf("game_id = %d, com_level = %d\n", slot, level);
    ctrl->padNo = GwPlayerConf[player->playerNo].padNo;
    ctrl->slot = slot;
    ctrl->base.actor = player->actor;
    ctrl->move.x = 0.0f;
    ctrl->move.y = 0.0f;
    ctrl->move.z = 0.0f;
    ctrl->unk60 = 0;
    ctrl->range = lbl_1_data_0[level];
    ctrl->waitTime = lbl_1_data_10[level];
    ctrl->timer = ctrl->waitTime;
    ctrl->chance = lbl_1_rodata_10[ctrl->level];
    ctrl->boosted = 0;
    fn_1_768(ctrl);
    {
        double z = fn_1_21E54(-400.0f, 250.0f);
        double x = fn_1_21E54(-500.0f, 500.0f);
        ctrl->target.x = x;
        ctrl->target.y = 0.0f;
        ctrl->target.z = z;
    }
    M701_SETSTATE(ctrl, lbl_1_data_20);
    return ctrl;
}

static inline void M701_ListClear(M701_LIST *list)
{
    M701_LNODE *end = &list->head;
    M701_LNODE *first = list->head.next;
    M701_LNODE *result;
    fn_1_2430(&result, list, &first, &end);
}

M701_LIST *fn_1_5F4(M701_LIST *list, s16 del)
{
    if (list) {
        if (list && list) {
            M701_ListClear(list);
        }
        if (del > 0) {
            fn_1_1216C(list);
        }
    }
    return list;
}

M701_LIST *fn_1_68C(M701_LIST *list, s16 del)
{
    if (list) {
        if (list) {
            M701_ListClear(list);
        }
        if (del > 0) {
            fn_1_1216C(list);
        }
    }
    return list;
}

void fn_1_71C(M701_COMCTRL *ctrl)
{
    M701_WORLD *world = lbl_1_bss_8;
    fn_1_794(ctrl);
}

void fn_1_768(M701_COMCTRL *ctrl)
{
    ctrl->unkA4[0] = 0;
    ctrl->unkA4[1] = 0;
    ctrl->unkA4[2] = 0;
    ctrl->unkA4[3] = 0;
    ctrl->unkA4[4] = 0;
}

void fn_1_794(M701_COMCTRL *ctrl)
{
    M701_WORLD *world = lbl_1_bss_8;
    s32 unused = fn_1_8914(world, ctrl->slot);

    fn_1_12940(&ctrl->base.pad, ctrl->base.actor);
    M701_CALLPTMF1(ctrl->state, ctrl);
    if (fn_1_1E4C(ctrl)) {
        fn_1_126F0(&ctrl->base.pad);
    }
    if (!ctrl->boosted) {
        fn_1_2144(ctrl);
    }
    fn_1_12710(&ctrl->base.pad, &ctrl->move, 0.1f);
}

void fn_1_85C(M701_COMCTRL *ctrl) { }

void fn_1_860(M701_COMCTRL *ctrl) { }

void fn_1_864(M701_COMCTRL *ctrl) { }

static inline u8 M701_ComTimerDone(M701_COMCTRL *ctrl)
{
    u8 done = FALSE;
    if (ctrl->timer > 0 && --ctrl->timer == 0) {
        done = TRUE;
    }
    return done;
}

M701_PTMF lbl_1_data_4C = { 0, -1, fn_1_8E8 };
M701_PTMF lbl_1_data_58 = { 0, -1, fn_1_1158 };
M701_PTMF lbl_1_data_64 = { 0, -1, fn_1_D40 };
M701_PTMF lbl_1_data_70 = { 0, -1, fn_1_868 };
M701_PTMF lbl_1_data_7C = { 0, -1, fn_1_868 };
M701_PTMF lbl_1_data_88 = { 0, -1, fn_1_868 };
M701_PTMF lbl_1_data_94 = { 0, -1, fn_1_182C };
M701_PTMF lbl_1_data_A0 = { 0, -1, fn_1_868 };
M701_PTMF lbl_1_data_AC = { 0, -1, fn_1_868 };
M701_PTMF lbl_1_data_B8 = { 0, -1, fn_1_868 };
M701_PTMF lbl_1_data_C4 = { 0, -1, fn_1_868 };
M701_PTMF lbl_1_data_D0 = { 0, -1, fn_1_868 };
M701_PTMF lbl_1_data_DC = { 0, -1, fn_1_868 };
M701_PTMF lbl_1_data_E8 = { 0, -1, fn_1_868 };

/* Wait, then pick the next note. */
void fn_1_868(M701_COMCTRL *ctrl)
{
    if (M701_ComTimerDone(ctrl)) {
        M701_SETSTATE(ctrl, lbl_1_data_4C);
    }
}

const HuVecF lbl_1_rodata_64 = { 0.0f, 0.0f, 0.0f };

/* Picks the nearest free note in range (by chance and level), or a spot to wander to. */
void fn_1_8E8(M701_COMCTRL *ctrl)
{
    s32 slot = ctrl->slot;
    HuVecF unused = lbl_1_rodata_64;
    float best = 100000.0f;
    float roll = fn_1_21D70() % 100;
    s32 pick = -1;
    M701_WORLD *world = lbl_1_bss_8;
    M701_WPLAYER *me = &world->players[slot];
    s32 i;

    for (i = 0; i < 10; i++) {
        M701_NOTE *note = &world->notes[i];
        float dist = sqrtf(PSVECSquareDistance(&me->pos, &note->pos));
        if ((ctrl->level > 1 || note->taken != 1) && !(dist >= ctrl->range) && !(dist > best) && !(roll >= ctrl->chance)
            && !(note->pos.y >= 1000.0) && !(me->mask & note->mask)) {
            best = dist;
            pick = i;
        }
    }
    ctrl->timer = fn_1_2658(3.0);
    if (pick != -1) {
        me->target = pick;
        world->notes[me->target].taken = 1;
        ctrl->target = world->notes[me->target].dest;
        M701_SETSTATE(ctrl, lbl_1_data_58);
    }
    else {
        double z = fn_1_21E54(-450.0f, 250.0f);
        double x = fn_1_21E54(-500.0f, 500.0f);
        ctrl->target.x = x;
        ctrl->target.y = 0.0f;
        ctrl->target.z = z;
        M701_SETSTATE(ctrl, lbl_1_data_64);
    }
}

const HuVecF lbl_1_rodata_90 = { 0.0f, 0.0f, 0.0f };

/* Wander to a random spot. */
void fn_1_D40(M701_COMCTRL *ctrl)
{
    M701_WORLD *world = lbl_1_bss_8;
    s32 slot = ctrl->slot;
    HuVecF tgt = ctrl->target;
    HuVecF pos = world->players[slot].pos;
    HuVecF dir = lbl_1_rodata_90;
    float dist = 0.0f;

    tgt.y = 0.0f;
    pos.y = 0.0f;
    dist = sqrtf(PSVECSquareDistance(&tgt, &pos));
    PSVECSubtract(&tgt, &pos, &dir);
    PSVECNormalize(&dir, &dir);
    PSVECScale(&dir, &ctrl->move, 9.333333f);
    if (dist <= 120.0f) {
        ctrl->move.x = 0.0f;
        ctrl->move.y = 0.0f;
        ctrl->move.z = 0.0f;
        M701_SETSTATE(ctrl, lbl_1_data_70);
    }
    if (world->players[slot].done) {
        ctrl->move.x = 0.0f;
        ctrl->move.y = 0.0f;
        ctrl->move.z = 0.0f;
        M701_SETSTATE(ctrl, lbl_1_data_7C);
    }
    if (M701_ComTimerDone(ctrl)) {
        M701_SETSTATE(ctrl, lbl_1_data_88);
    }
    ctrl->timer = ctrl->waitTime + fn_1_21E54(0.0f, 1.0f);
}

const HuVecF lbl_1_rodata_A8 = { 0.0f, 0.0f, 0.0f };

/* Walk to the note's spot; press when close enough (a computer of level 2 or more goes on to jump for it). */
void fn_1_1158(M701_COMCTRL *ctrl)
{
    M701_WORLD *world = lbl_1_bss_8;
    s32 slot = ctrl->slot;
    HuVecF tgt = ctrl->target;
    HuVecF notePos = world->notes[world->players[slot].target].pos;
    HuVecF pos = world->players[slot].pos;
    HuVecF dir = lbl_1_rodata_A8;
    float noteDist = sqrtf(PSVECSquareDistance(&notePos, &pos));
    float dist = 0.0f;

    tgt.y = 0.0f;
    pos.y = 0.0f;
    dist = sqrtf(PSVECSquareDistance(&tgt, &pos));
    PSVECSubtract(&tgt, &pos, &dir);
    PSVECNormalize(&dir, &dir);
    PSVECScale(&dir, &ctrl->move, 9.333333f);
    if (dist <= 120.0f) {
        if (noteDist <= ctrl->level * 100) {
            fn_1_126F0(&ctrl->base.pad);
        }
        ctrl->move.x = 0.0f;
        ctrl->move.y = 0.0f;
        ctrl->move.z = 0.0f;
        if (ctrl->level >= 2) {
            M701_SETSTATE(ctrl, lbl_1_data_94);
        }
        else if (!world->notes[world->players[slot].target].taken) {
            ctrl->timer = ctrl->waitTime - fn_1_21E54(-0.4f, 0.4f);
            M701_SETSTATE(ctrl, lbl_1_data_A0);
        }
    }
    else if (M701_ComTimerDone(ctrl)) {
        M701_SETSTATE(ctrl, lbl_1_data_AC);
        ctrl->timer = ctrl->waitTime - fn_1_21E54(-0.4f, 0.4f);
    }
    if (world->players[slot].done) {
        ctrl->move.x = 0.0f;
        ctrl->move.y = 0.0f;
        ctrl->move.z = 0.0f;
        ctrl->timer = ctrl->waitTime - fn_1_21E54(-0.4f, 0.4f);
        M701_SETSTATE(ctrl, lbl_1_data_B8);
    }
}

const HuVecF lbl_1_rodata_BC = { 0.0f, 0.0f, 0.0f };

/* Close in under the note and press until it is taken. */
void fn_1_182C(M701_COMCTRL *ctrl)
{
    M701_WORLD *world = lbl_1_bss_8;
    s32 slot = ctrl->slot;
    HuVecF tgt = ctrl->target;
    HuVecF notePos = world->notes[world->players[slot].target].pos;
    HuVecF pos = world->players[slot].pos;
    HuVecF dir = lbl_1_rodata_BC;
    float noteDist = sqrtf(PSVECSquareDistance(&notePos, &pos));
    float dist = 0.0f;

    tgt.y = 0.0f;
    pos.y = 0.0f;
    dist = sqrtf(PSVECSquareDistance(&notePos, &pos));
    PSVECSubtract(&notePos, &pos, &dir);
    PSVECNormalize(&dir, &dir);
    PSVECScale(&dir, &ctrl->move, 9.333333f);
    if (noteDist <= 300.0) {
        fn_1_126F0(&ctrl->base.pad);
    }
    if (!world->notes[world->players[slot].target].taken) {
        ctrl->timer = ctrl->waitTime - fn_1_21E54(-0.4f, 0.4f);
        M701_SETSTATE(ctrl, lbl_1_data_C4);
    }
    if (M701_ComTimerDone(ctrl)) {
        M701_SETSTATE(ctrl, lbl_1_data_D0);
        ctrl->timer = ctrl->waitTime - fn_1_21E54(-0.4f, 0.4f);
    }
    if (world->players[slot].done) {
        ctrl->move.x = 0.0f;
        ctrl->move.y = 0.0f;
        ctrl->move.z = 0.0f;
        ctrl->timer = ctrl->waitTime - fn_1_21E54(-0.4f, 0.4f);
        M701_SETSTATE(ctrl, lbl_1_data_DC);
    }
}

const HuVecF lbl_1_rodata_D0 = { 0.0f, 0.0f, 0.0f };

/* TRUE when the computer should jump: on a slope, or close under its note. */
u8 fn_1_1E4C(M701_COMCTRL *ctrl)
{
    M701_WORLD *world = lbl_1_bss_8;
    HuVecF normal = lbl_1_rodata_D0;
    HuVecF notePos = world->notes[world->players[ctrl->slot].target].pos;
    HuVecF pos = world->players[ctrl->slot].pos;
    float dist = sqrtf(PSVECSquareDistance(&notePos, &pos));

    MgActorColNormalSet(ctrl->base.actor->actor, &normal);
    if (normal.y < cos(0.5235987755982988)) {
        return TRUE;
    }
    if (dist <= 400.0f && pos.y + 200.0f <= notePos.y) {
        return TRUE;
    }
    if (!fn_1_11F54(&ctrl->state, &lbl_1_data_E8)) {
        return FALSE;
    }
    return FALSE;
}

void fn_1_2130(M701_EVRECV *recv, M701_EVMSG *msg)
{
    switch (msg->p1) {
        case 3:
            break;
    }
}

/* Late in the game a computer gets bolder: it always tries, from twice as far. */
void fn_1_2144(M701_COMCTRL *ctrl)
{
    M701_WORLD *world = lbl_1_bss_8;

    if (lbl_1_rodata_20[ctrl->level] <= world->time) {
        ctrl->chance = 100.0f;
        ctrl->range = ctrl->range * 2.0f;
        ctrl->boosted = TRUE;
    }
}

M701_COMCTRL *fn_1_21D4(M701_COMCTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.vtbl = lbl_1_data_F4;
        ctrl->recv.vtbl = lbl_1_data_F4 + 5;
        if (&ctrl->list && &ctrl->list && &ctrl->list) {
            M701_LNODE *end = &ctrl->list.head;
            M701_LNODE *first = ctrl->list.head.next;
            M701_LNODE *result;
            fn_1_2430(&result, &ctrl->list, &first, &end);
        }
        fn_1_16C30(&ctrl->recv, 0);
        if (ctrl) {
            ctrl->base.vtbl = lbl_1_data_130;
            fn_1_1260C(&ctrl->base.pad, -1);
        }
        if (del > 0) {
            fn_1_1216C(ctrl);
        }
    }
    return ctrl;
}

M701_CTRL *fn_1_22C8(M701_CTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->vtbl = lbl_1_data_130;
        fn_1_1260C(&ctrl->pad, -1);
        if (del > 0) {
            fn_1_1216C(ctrl);
        }
    }
    return ctrl;
}

void fn_1_232C(M701_CTRL *ctrl) { }

M701_PADCTRL *fn_1_2330(M701_PADCTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.vtbl = lbl_1_data_11C;
        if (ctrl) {
            ctrl->base.vtbl = lbl_1_data_130;
            fn_1_1260C(&ctrl->base.pad, -1);
        }
        if (del > 0) {
            fn_1_1216C(ctrl);
        }
    }
    return ctrl;
}

M701_LIST *fn_1_23A8(M701_LIST *list, s16 del)
{
    if (list) {
        M701_ListClear(list);
        if (del > 0) {
            fn_1_1216C(list);
        }
    }
    return list;
}

/* list::erase(first, last) */
void fn_1_2430(M701_LNODE **result, M701_LIST *list, M701_LNODE **first, M701_LNODE **last)
{
    if (*first == *last) {
        *result = *last;
        return;
    }
    (*first)->prev->next = (*last)->prev->next;
    (*last)->prev->next->prev = (*first)->prev;
    while (*first != *last) {
        M701_LNODE *node = *first;
        *first = node->next;
        fn_1_1216C(node);
        list->size--;
    }
    *result = *last;
}

void fn_1_250C(M701_LIST *list)
{
    M701_LNODE *head;
    list->size = 0;
    head = &list->head;
    head->next = head;
    head->prev = head;
}

void fn_1_2540(void)
{
    lbl_1_bss_0 = fn_1_2680(30);
    lbl_1_bss_4 = 0.27240694f;
    lbl_1_data_0[0] = 600.0f;
    lbl_1_data_0[1] = 800.0f;
    lbl_1_data_0[2] = 1000.0f;
    lbl_1_data_0[3] = 2000.0f;
    lbl_1_data_10[0] = fn_1_266C(1.0f);
    lbl_1_data_10[1] = fn_1_266C(0.75f);
    lbl_1_data_10[2] = fn_1_266C(0.5f);
    lbl_1_data_10[3] = fn_1_266C(0.1f);
}

void *lbl_1_data_F4[10] = { NULL, NULL, fn_1_21D4, fn_1_71C, fn_1_232C, NULL, NULL, fn_1_2690, fn_1_2688, fn_1_2130 };
void *lbl_1_data_11C[5] = { NULL, NULL, fn_1_2330, fn_1_10C, fn_1_232C };
void *lbl_1_data_130[6] = { NULL, NULL, fn_1_22C8, NULL, fn_1_232C, NULL };
