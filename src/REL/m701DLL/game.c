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
#define M701_SETSTATE2(obj, field, lbl) \
    {                                   \
        M701_PTMF next = lbl;           \
        (obj)->field = next;            \
    }

/* MgActorColNormalSet copies the ground normal under the actor into its second argument. */
void MgActorColNormalSet(MGACTOR *actorP, HuVecF *normal);

/* Functions of later files. */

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

/* ---- particle effects (second file) ---- */

s32 lbl_1_bss_18;
float lbl_1_bss_1C;

double fn_1_2658(double sec)
{
    return 60.0 * sec;
}

float fn_1_266C(float sec)
{
    return 60.0f * sec;
}

s32 fn_1_2680(s32 sec)
{
    return sec * 60;
}

#ifdef __MWERKS__
asm void fn_1_2688(M701_EVRECV *recv, M701_EVMSG *msg)
{
    nofralloc
    subi r3, r3, 0x48
    b fn_1_2130
}
#else
void fn_1_2688(M701_EVRECV *recv, M701_EVMSG *msg)
{
    fn_1_2130((M701_EVRECV *)((u8 *)recv - 0x48), msg);
}
#endif

#ifdef __MWERKS__
asm M701_COMCTRL *fn_1_2690(M701_EVRECV *recv, s16 del)
{
    nofralloc
    subi r3, r3, 0x48
    b fn_1_21D4
}
#else
M701_COMCTRL *fn_1_2690(M701_EVRECV *recv, s16 del)
{
    return fn_1_21D4((M701_COMCTRL *)((u8 *)recv - 0x48), del);
}
#endif

extern void *lbl_1_data_154[];
extern void *lbl_1_data_16C[];

static inline void M701_EffectInit(M701_EFFECT *effect, ANIMDATA *anim, HuVecF *pos, s16 max)
{
    s16 model;

    fn_1_1B4D0(&effect->listener, 0);
    effect->listener.vtbl = lbl_1_data_16C;
    effect->unk28 = 0;
    model = Hu3DParticleCreate(anim, max);
    effect->part = Hu3DData[model].hookData;
    effect->part->work = effect;
    Hu3DParticleBlendModeSet(model, 1);
    Hu3DModelLayerSet(model, 4);
    Hu3DModelCameraSet(model, 1);
    Hu3DModelPosSet(model, pos->x, pos->y, pos->z);
    effect->model = model;
    effect->unk2C = 0.0f;
    effect->unk30 = 0;
    effect->frame = 0;
}

M701_EFFECT *fn_1_2698(M701_EFFECT *effect, ANIMDATA *anim, HuVecF *pos, s16 max)
{
    M701_EffectInit(effect, anim, pos, max);
    return effect;
}

M701_EFFECT *fn_1_279C(M701_EFFECT *effect, s16 del)
{
    if (effect) {
        effect->listener.vtbl = lbl_1_data_16C;
        effect->part->work = NULL;
        Hu3DModelKill(effect->model);
        fn_1_1B5AC(&effect->listener, 0);
        if (del > 0) {
            fn_1_1216C(effect);
        }
    }
    return effect;
}

void fn_1_2814(M701_SPARKLE *sparkle) { }

void fn_1_2818(M701_SPARKLE *sparkle) { }

M701_PTMF lbl_1_data_148 = { 0, -1, fn_1_2814 };

M701_SPARKLE *fn_1_281C(M701_SPARKLE *sparkle, ANIMDATA *anim, HuVecF *pos, s16 max, s32 layer, s32 unk7C, float life, s32 color, s32 kind)
{
    s16 model;
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *end;
    s32 i;
    float unused;

    M701_EffectInit(&sparkle->base, anim, pos, max);
    sparkle->base.listener.vtbl = lbl_1_data_154;
    sparkle->time = 0.0f;
    sparkle->life = life;
    sparkle->unk7C = unk7C;
    sparkle->left = max;
    sparkle->color = color;
    sparkle->kind = kind;
    sparkle->done = 0;
    model = sparkle->base.model;
    sparkle->base.part = Hu3DData[model].hookData;
    sparkle->base.part->work = sparkle;
    Hu3DParticleHookSet(model, fn_1_2FFC);
    Hu3DParticleBlendModeSet(model, 1);
    Hu3DModelAttrSet(model, 1);
    Hu3DModelLayerSet(model, layer);
    Hu3DModelPosSet(model, pos->x, pos->y, pos->z);
    unused = fn_1_21E54(0.0f, 360.0f);
    Hu3DModelCameraSet(model, 1);
    data = sparkle->base.part->data;
    end = sparkle->base.part->data + sparkle->base.part->maxCnt;
    for (i = 0; data != end; data++, i++) {
        fn_1_2AF4(sparkle, data, model, i, sparkle->color);
    }
    sparkle->base.unk1C.x = 0.0f;
    sparkle->base.unk1C.y = 0.0f;
    sparkle->base.unk1C.z = 0.0f;
    sparkle->base.unk2C = 0.0f;
    sparkle->base.unk30 = 0;
    sparkle->base.frame = 0;
    M701_SETSTATE(sparkle, lbl_1_data_148);
    return sparkle;
}

/* Colors by note color: the first four bytes for the inner ring, the last four for the outer one. */
const u8 lbl_1_rodata_128[5][8] = {
    { 0xCC, 0x00, 0x00, 0x16, 0xCC, 0x00, 0x00, 0x08 },
    { 0x00, 0x22, 0xCC, 0x16, 0x00, 0x22, 0xCC, 0x08 },
    { 0x00, 0xCC, 0x22, 0x16, 0x00, 0xCC, 0x22, 0x08 },
    { 0x00, 0xCC, 0xCC, 0x16, 0x00, 0xCC, 0xCC, 0x08 },
    { 0xCC, 0xCC, 0x22, 0x16, 0xCC, 0xCC, 0x88, 0x08 },
};
const u8 lbl_1_rodata_150[4] = { 0xFF, 0xFF, 0xFF, 0x16 };


/* Sets up particle i: the first 36 make an inner ring, the other 12 an outer one.
   accel.x is the radius, accel.y the angle in degrees, vel.z 1 once it has finished. */
void fn_1_2AF4(M701_SPARKLE *sparkle, HU3D_PARTICLE_DATA *data, s16 model, s32 i, s32 color)
{
    u8 idx = i;

    Hu3DModelAttrReset(model, 1);
    data->time = idx;
    data->parManId = 0;
    if (data->time <= 35) {
        data->accel.y = idx * 10;
        data->accel.x = 20.0f;
        data->pos.x = data->accel.x * cos(3.141592653589793 * data->accel.y / 180.0);
        data->pos.y = 0.0f;
        data->pos.z = data->accel.x * sin(3.141592653589793 * data->accel.y / 180.0);
        if (sparkle->kind == 0) {
            data->color.r = lbl_1_rodata_128[color - 1][0];
            data->color.g = lbl_1_rodata_128[color - 1][1];
            data->color.b = lbl_1_rodata_128[color - 1][2];
            data->color.a = lbl_1_rodata_128[color - 1][3];
        }
        else {
            data->color.r = lbl_1_rodata_150[0];
            data->color.g = lbl_1_rodata_150[1];
            data->color.b = lbl_1_rodata_150[2];
            data->color.a = lbl_1_rodata_150[3];
        }
        data->scale = 50.0f;
        data->zRot = 0.0f;
    }
    else {
        data->vel.x = 68.0f;
        data->vel.y = 0.0f;
        data->accel.x = 10.0f;
        data->accel.y = (idx - 36) * 30;
        data->pos.x = data->accel.x * cos(3.141592653589793 * data->accel.y / 180.0);
        data->pos.y = 0.0f;
        data->pos.z = data->accel.x * sin(3.141592653589793 * data->accel.y / 180.0);
        data->color.r = lbl_1_rodata_128[color - 1][4];
        data->color.g = lbl_1_rodata_128[color - 1][5];
        data->color.b = lbl_1_rodata_128[color - 1][6];
        data->color.a = lbl_1_rodata_128[color - 1][7];
        data->scale = 50.0f;
    }
    data->vel.z = 0.0f;
    idx++;
    if (idx >= 48) {
        idx = 0;
    }
}

M701_SPARKLE *fn_1_2EA0(M701_SPARKLE *sparkle, s16 del)
{
    if (sparkle) {
        sparkle->base.listener.vtbl = lbl_1_data_154;
        if (sparkle) {
            sparkle->base.listener.vtbl = lbl_1_data_16C;
            sparkle->base.part->work = NULL;
            Hu3DModelKill(sparkle->base.model);
            fn_1_1B5AC(&sparkle->base.listener, 0);
        }
        if (del > 0) {
            fn_1_1216C(sparkle);
        }
    }
    return sparkle;
}

void fn_1_2F2C(M701_SPARKLE *sparkle)
{
    if (fn_1_11F24(&sparkle->state)) {
        M701_CALLPTMF1(sparkle->state, sparkle);
    }
    if (sparkle->left == 0) {
        M701_SPARKLE *self = sparkle;
        if (self) {
            ((M701_SPARKLE *(*)(M701_SPARKLE *, s16))self->base.listener.vtbl[2])(self, 1);
        }
    }
    sparkle->base.frame++;
    sparkle->time = sparkle->time + 1.0 / 60.0;
    if (!(sparkle->life > sparkle->time)) {
        sparkle->done = TRUE;
        Hu3DModelAttrReset(sparkle->base.model, 1);
    }
}

void fn_1_2FFC(HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx)
{
    M701_SPARKLE *sparkle = part->work;
    ((void (*)(M701_SPARKLE *, HU3D_MODEL *, HU3D_PARTICLE *, Mtx))sparkle->base.listener.vtbl[5])(sparkle, model, part, mtx);
}

void fn_1_3058(M701_SPARKLE *sparkle, HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = part->data;
    HU3D_PARTICLE_DATA *end = part->data + part->maxCnt;

    if (sparkle->done == TRUE) {
        for (; data != end; data++) {
            if (data->time <= 35) {
                fn_1_3104(sparkle, data);
            }
            else {
                fn_1_32AC(sparkle, data);
            }
        }
    }
    DCStoreRangeNoSync(part->data, part->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

/* Inner ring: spreads to its radius and fades. */
void fn_1_3104(M701_SPARKLE *sparkle, HU3D_PARTICLE_DATA *data)
{
    float max = 0.0f;
    float step = 0.0f;

    if (1.0f == data->vel.z) {
        return;
    }
    if (sparkle->kind == 0) {
        max = 100.0f;
        step = 5.0f;
    }
    else {
        max = 200.0f;
        step = 10.0f;
    }
    if (data->color.a >= 1) {
        data->color.a--;
    }
    if (data->accel.x <= max) {
        data->accel.x += step;
    }
    else if (0.0f == data->vel.z) {
        data->color.a = 0;
        data->vel.z = 1.0f;
        sparkle->left--;
    }
    data->pos.x = data->accel.x * cos(3.141592653589793 * data->accel.y / 180.0);
    data->pos.z = data->accel.x * sin(3.141592653589793 * data->accel.y / 180.0);
}

/* Outer ring: fades in to vel.x, then out, pulsing in size as it spreads. */
void fn_1_32AC(M701_SPARKLE *sparkle, HU3D_PARTICLE_DATA *data)
{
    if (1.0f == data->vel.z) {
        return;
    }
    if (0.0f == data->vel.y) {
        data->color.a += 8;
        if ((float)data->color.a >= data->vel.x) {
            data->vel.y = 1.0f;
        }
    }
    else if (1.0f == data->vel.y) {
        data->color.a -= 2;
        if (data->color.a <= 2) {
            data->vel.z = 1.0f;
            data->color.a = 0;
            sparkle->left--;
        }
    }
    if (data->accel.x <= 400.0f) {
        data->accel.x += 5.0f;
    }
    if (data->parManId == 0) {
        data->scale += 20.0f;
        if (data->scale >= 100.0f) {
            data->parManId = 1;
        }
    }
    if (data->parManId == 1) {
        data->scale -= 20.0f;
        if (data->scale <= 50.0f) {
            data->parManId = 0;
        }
    }
    data->pos.x = data->accel.x * cos(3.141592653589793 * data->accel.y / 180.0);
    data->pos.z = data->accel.x * sin(3.141592653589793 * data->accel.y / 180.0);
}

void fn_1_34EC(M701_EFFECT *effect) { }

void fn_1_34F0(M701_EFFECT *effect) { }

void fn_1_34F4(M701_EFFECT *effect) { }

void fn_1_34F8(void)
{
    lbl_1_bss_18 = fn_1_2680(30);
    lbl_1_bss_1C = 0.27240694f;
}

void *lbl_1_data_154[6] = { NULL, NULL, fn_1_2EA0, fn_1_2F2C, fn_1_34EC, fn_1_3058 };
void *lbl_1_data_16C[7] = { NULL, NULL, fn_1_279C, fn_1_34F0, fn_1_34EC, fn_1_34F4, NULL };

/* ---- the stage and the sprite cache (third file) ---- */

M701_VECTOR *lbl_1_bss_20;
s32 lbl_1_bss_28;
float lbl_1_bss_2C;
struct M701_SCORE_s *lbl_1_bss_30;
struct M701_TIMEROBJ_s *lbl_1_bss_34;
M701_STAGE *lbl_1_bss_3C;

const u32 lbl_1_rodata_1B0[6] = { 0x50001B, 0x50001F, 0x50001D, 0x50001E, 0x50001C, 0x500020 };
const u32 lbl_1_rodata_1C8[12] = { 0x50000F, 0x500010, 0x500011, 0x500012, 0x500013, 0x500014,
    0x500015, 0x500016, 0x500017, 0x500018, 0x500019, 0x50001A };
const HuVecF lbl_1_rodata_1F8 = { 0.0f, 4500.0f, 0.0f };
const HuVecF lbl_1_rodata_204 = { 0.0f, 0.0f, -300.0f };
const s16 lbl_1_rodata_210[2] = { 0, 0 };

static inline void M701_VecInit(M701_VECTOR *vec)
{
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
}

static inline u32 *M701_VecEnd(M701_VECTOR *vec)
{
    u32 **p = (u32 **)&vec->data;
    return *p + vec->size;
}

ANIMDATA *fn_1_3540(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    HuSprAnimLock(anim);
    return anim;
}

M701_VECTOR *fn_1_358C(M701_VECTOR *cache)
{
    s32 i;
    lbl_1_bss_20 = cache;
    M701_VecInit(cache);
    for (i = 0; i < 6; i++) {
        u32 dataNum = lbl_1_rodata_1B0[i];
        ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
        HuSprAnimLock(anim);
        {
            ANIMDATA *item = anim;
            fn_1_3970(cache, M701_VecEnd(cache), 1, (u32 *)&item);
        }
    }
    return cache;
}

M701_VECTOR *fn_1_3668(M701_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M701_VecData(vec)) {
            M701_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1216C(vec);
        }
    }
    return vec;
}

M701_VECTOR *fn_1_36FC(M701_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M701_VecData(vec)) {
            M701_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1216C(vec);
        }
    }
    return vec;
}

M701_VECTOR *fn_1_3788(M701_VECTOR *cache, s16 del)
{
    if (cache) {
        if (cache && cache && cache && M701_VecData(cache)) {
            M701_VecFree(cache);
        }
        if (cache) {
            lbl_1_bss_20 = NULL;
        }
        if (del > 0) {
            fn_1_1216C(cache);
        }
    }
    return cache;
}

void fn_1_383C(M701_VECTOR *cache, HuVecF *pos, s32 max, s32 layer, s32 unk7C, float life, s32 color, s32 kind)
{
    M701_SPARKLE *sparkle = fn_1_1206C(sizeof(M701_SPARKLE));
    if (sparkle) {
        ANIMDATA **anims = (ANIMDATA **)cache->data;
        ANIMDATA **at = &anims[5];
        sparkle = fn_1_281C(sparkle, *at, pos, max, layer, unk7C, life, color, kind);
    }
}

M701_VECTOR *fn_1_38EC(M701_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M701_VecData(vec)) {
            M701_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1216C(vec);
        }
    }
    return vec;
}

void fn_1_3970(M701_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M701_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}

void *fn_1_3D28(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_20 = NULL;
        if (del > 0) {
            fn_1_1216C(obj);
        }
    }
    return obj;
}

ANIMDATA *fn_1_3D84(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    return anim;
}

M701_STAGE *fn_1_3DC8(M701_STAGE *stage)
{
    lbl_1_bss_3C = stage;
    M701_VecInit(&stage->a);
    M701_VecInit(&stage->models);
    fn_1_41AC(stage);
    return stage;
}

M701_VECTOR *fn_1_3E40(M701_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M701_VecData(vec)) {
            M701_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1216C(vec);
        }
    }
    return vec;
}

M701_VECTOR *fn_1_3ED4(M701_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M701_VecData(vec)) {
            M701_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1216C(vec);
        }
    }
    return vec;
}

M701_VECTOR *fn_1_3F60(M701_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M701_VecData(vec)) {
            M701_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1216C(vec);
        }
    }
    return vec;
}

M701_VECTOR *fn_1_3FF4(M701_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M701_VecData(vec)) {
            M701_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1216C(vec);
        }
    }
    return vec;
}

M701_STAGE *fn_1_4080(M701_STAGE *stage, s16 del)
{
    if (stage) {
        if (&stage->models && &stage->models && &stage->models && M701_VecData(&stage->models)) {
            M701_VecFree(&stage->models);
        }
        if (stage && stage && stage && M701_VecData(&stage->a)) {
            M701_VecFree(&stage->a);
        }
        if (stage) {
            lbl_1_bss_3C = NULL;
        }
        if (del > 0) {
            fn_1_1216C(stage);
        }
    }
    return stage;
}

void fn_1_4168(M701_STAGE *stage)
{
    void *obj = fn_1_1206C(0x9C);
    if (obj) {
        obj = fn_1_C9E4(obj);
    }
}

static inline M701_MODEL *M701_StageModel(u32 dataNum)
{
    M701_MODEL *model = fn_1_1206C(sizeof(M701_MODEL));
    if (model) {
        model = fn_1_1F1A0(model, dataNum);
    }
    return model;
}

void fn_1_41AC(M701_STAGE *stage)
{
    M701_MODEL *model0;
    M701_MODEL *model1;
    M701_MODEL *model2;
    M701_MODEL *model3;
    HuVecF target;
    HuVecF eye;
    HuVecF dir;
    HuVecF pos;
    HuVecF up;
    HU3D_MODELID mdlId[2];
    COL_ATTRPARAM param;

    model0 = M701_StageModel(0x500003);
    model1 = M701_StageModel(0x500004);
    model2 = M701_StageModel(0x500001);
    model3 = M701_StageModel(0x500002);
    fn_1_3970(&stage->models, M701_VecEnd(&stage->models), 1, (u32 *)&model0);
    fn_1_3970(&stage->models, M701_VecEnd(&stage->models), 1, (u32 *)&model1);
    fn_1_3970(&stage->models, M701_VecEnd(&stage->models), 1, (u32 *)&model2);
    fn_1_3970(&stage->models, M701_VecEnd(&stage->models), 1, (u32 *)&model3);
    fn_1_1F9E0(model0, 1);
    fn_1_1FA18(model0, 1);
    fn_1_201CC(model0);
    fn_1_1FB04(model0, 0);
    fn_1_1F9E0(model1, 1);
    fn_1_1FA18(model1, 1);
    fn_1_1FB04(model1, 0);
    fn_1_1F64C(model0, 0x40000041);
    fn_1_1F64C(model1, 0x40000041);
    fn_1_1F64C(model2, 1);
    fn_1_1F64C(model3, 1);
    fn_1_1F9A8(model2, 0.5f);
    fn_1_1F9E0(model2, 1);
    fn_1_1FA18(model2, 1);
    fn_1_1F9E0(model3, 3);
    target = lbl_1_rodata_1F8;
    eye = lbl_1_rodata_204;
    PSVECSubtract(&eye, &target, &dir);
    PSVECNormalize(&dir, &dir);
    Hu3DShadowCreate(30.0f, 1000.0f, 8000.0f);
    PSVECScale(&dir, &pos, -2500.0f);
    PSVECAdd(&pos, &eye, &pos);
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Hu3DShadowPosSet(&pos, &up, &eye);
    Hu3DShadowColSet(0, 0, 0x40);
    Hu3DShadowSizeSet(0x100);
    Hu3DShadowTPLvlSet(0.3f);
    {
        mdlId[0] = lbl_1_rodata_210[0];
        mdlId[1] = lbl_1_rodata_210[1];
        mdlId[0] = model2->id;
        mdlId[1] = model3->id;
    }
    MgActorColMapInit(mdlId, 2, 40);
    MgActorColMapMaskSet(0, 0x1111);
    MgActorColMapMaskSet(1, 0x11110000);
    param.type = 1;
    param.speed = 1.0f;
    param.yDeviate = 0.0f;
    param.maxDot = 1.0f;
    param.attr = 0;
    MgActorColMapAttrParamSet(&param, 1);
}

void fn_1_45CC(M701_STAGE *stage)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        void *obj = fn_1_1206C(0x88);
        if (obj) {
            obj = fn_1_B564(obj, i);
        }
    }
}

void fn_1_4630(M701_STAGE *stage)
{
    M701_VECTOR *cache = fn_1_1206C(sizeof(M701_VECTOR));
    if (cache) {
        cache = fn_1_358C(cache);
    }
}

static inline void M701_NewNote(s32 no, s32 kind, u32 mask)
{
    void *obj = fn_1_1206C(0x98);
    if (obj) {
        obj = fn_1_6F64(obj, no, kind, mask);
    }
}

void fn_1_4674(M701_STAGE *stage)
{
    s32 i;
    for (i = 0; i < 2; i++) {
        M701_NewNote(i * 5, 1, 1);
        M701_NewNote(i * 5 + 1, 2, 0x10);
        M701_NewNote(i * 5 + 2, 3, 0x100);
        M701_NewNote(i * 5 + 3, 4, 0x1000);
        M701_NewNote(i * 5 + 4, 5, 0x10000);
    }
}

void fn_1_47A0(M701_STAGE *stage)
{
    void *obj;
    void *obj2;
    obj = fn_1_1206C(0xC);
    if (obj) {
        obj = fn_1_CFC0(obj);
    }
    obj2 = fn_1_1206C(0x74);
    if (obj2) {
        obj2 = fn_1_D224(obj2);
    }
}

void fn_1_480C(M701_STAGE *stage)
{
    s32 i;
    void *obj;
    for (i = 0; i < 12; i++) {
        obj = fn_1_1206C(0x5C);
        if (obj) {
            obj = fn_1_9410(obj, i, lbl_1_rodata_1C8[i]);
        }
    }
    obj = fn_1_1206C(0x48);
    if (obj) {
        obj = fn_1_9F54(obj, 0, 0x50000D);
    }
    obj = fn_1_1206C(0x48);
    if (obj) {
        obj = fn_1_9F54(obj, 1, 0x50000E);
    }
    obj = fn_1_1206C(0x154);
    if (obj) {
        obj = fn_1_A744(obj, 0x50000A);
    }
}

void fn_1_4904(void)
{
    lbl_1_bss_28 = fn_1_2680(30);
    lbl_1_bss_2C = 0.27240694f;
}

void *fn_1_494C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_3C = NULL;
        if (del > 0) {
            fn_1_1216C(obj);
        }
    }
    return obj;
}

/* ---- the falling stars (fourth file) ---- */

extern void *lbl_1_data_270[];
extern void *lbl_1_data_294[];
void fn_1_75D8(void);
void fn_1_75E0(void);
M701_PTMF lbl_1_data_1F8 = { 0, -1, fn_1_5198 };
M701_PTMF lbl_1_data_204 = { 0, -1, fn_1_5198 };
M701_PTMF lbl_1_data_210 = { 0, -1, fn_1_55D8 };
M701_PTMF lbl_1_data_21C = { 0, -1, fn_1_54C4 };
M701_PTMF lbl_1_data_228 = { 0, -1, fn_1_5198 };
M701_PTMF lbl_1_data_234 = { 0, -1, fn_1_529C };
M701_PTMF lbl_1_data_240 = { 0, -1, fn_1_5198 };
M701_PTMF lbl_1_data_24C = { 0, -1, fn_1_54C4 };
M701_PTMF lbl_1_data_258 = { 0, -1, fn_1_5198 };
M701_PTMF lbl_1_data_264 = { 0, -1, fn_1_54C4 };

const HuVecF lbl_1_rodata_354 = { 0.5f, 0.5f, 0.5f };
const HuVecF lbl_1_rodata_360 = { -45.0f, 0.0f, 0.0f };
const GXColor lbl_1_rodata_36C = { 0x88, 0x88, 0x88, 0xAA };
const HuVecF lbl_1_rodata_3A0 = { 0.0f, 0.0f, 0.0f };

ANIMDATA *fn_1_49A8(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    HuSprAnimLock(anim);
    return anim;
}

static inline void M701_ModelSwap(M701_STAR *star, M701_MODEL *model)
{
    if (star->model != model) {
        M701_MODEL *old = star->model;
        if (old) {
            if (old) {
                fn_1_1F604(old, -1);
            }
            fn_1_1216C(old);
        }
        star->model = model;
    }
}

M701_STAR *fn_1_49F4(M701_STAR *star, u32 dataNum, s32 no, u32 mask)
{
    HuVecF scale;
    HuVecF rot;
    s16 model;

    fn_1_1B4D0(&star->listener, 3);
    fn_1_16C14(&star->recv);
    star->listener.vtbl = lbl_1_data_294;
    star->recv.vtbl = lbl_1_data_294 + 4;
    star->model = NULL;
    star->speed = 4.0f;
    star->delay = fn_1_266C(fn_1_21E54(0.2f, 0.5f));
    star->showTime = fn_1_266C(1.5f);
    star->unk48 = 80.0f;
    star->scale = 0.0f;
    star->startY = 0.0f;
    star->caught = 0;
    star->unk69 = 0;
    star->onFloor = 0;
    M701_VecInit(&star->vec);
    fn_1_16D1C(&star->recv, 0);
    scale = lbl_1_rodata_354;
    rot = lbl_1_rodata_360;
    {
        M701_MODEL *mdl = fn_1_1206C(sizeof(M701_MODEL));
        if (mdl) {
            mdl = fn_1_1F1A0(mdl, dataNum);
        }
        M701_ModelSwap(star, mdl);
    }
    star->mask = mask;
    fn_1_200A4(star->model);
    fn_1_1FA18(star->model, 1);
    fn_1_1F9E0(star->model, 5);
    star->no = no;
    star->unk64 = 0;
    star->floor.x = 0.0f;
    star->floor.y = 0.0f;
    star->floor.z = 0.0f;
    M701_SETSTATE(star, lbl_1_data_1F8);
    star->vel.x = 0.0f;
    star->vel.y = -3.0f;
    star->vel.z = 0.0f;
    fn_1_1F918(star->model, &scale);
    fn_1_1F76C(star->model, &star->pos);
    fn_1_1F7FC(star->model, &rot);
    fn_1_1F9A8(star->model, star->scale);
    star->prevPos = star->pos;
    fn_1_1F64C(star->model, 1);
    star->anim = fn_1_49A8(0x500021);
    model = Hu3DParticleCreate(star->anim, 1);
    Hu3DParticleBlendModeSet(model, 1);
    Hu3DModelLayerSet(model, 4);
    Hu3DModelCameraSet(model, 1);
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    star->part = Hu3DData[model].hookData;
    star->partModel = model;
    {
        HU3D_PARTICLE_DATA *data = star->part->data;
        data->pos.x = 0.0f;
        data->pos.y = 0.0f;
        data->pos.z = 0.0f;
    }
    {
        HU3D_PARTICLE_DATA *data = star->part->data;
        data->vel.x = 0.0f;
        data->vel.y = 0.0f;
        data->vel.z = 0.0f;
    }
    star->part->data->color = lbl_1_rodata_36C;
    star->part->data->scale = 150.0f;
    star->part->data->zRot = 0.017453292f * fn_1_21E1C(360.0f);
    star->fade = 0;
    return star;
}

M701_VECTOR *fn_1_4F0C(M701_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M701_VecData(vec)) {
            M701_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1216C(vec);
        }
    }
    return vec;
}

M701_VECTOR *fn_1_4FA0(M701_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M701_VecData(vec)) {
            M701_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1216C(vec);
        }
    }
    return vec;
}

M701_STAR *fn_1_502C(M701_STAR *star, s16 del)
{
    if (star) {
        star->listener.vtbl = lbl_1_data_294;
        star->recv.vtbl = lbl_1_data_294 + 4;
        if (&star->vec && &star->vec && &star->vec && M701_VecData(&star->vec)) {
            M701_VecFree(&star->vec);
        }
        if (&star->model) {
            M701_MODEL *model = star->model;
            if (model) {
                if (model) {
                    fn_1_1F604(model, -1);
                }
                fn_1_1216C(model);
            }
        }
        fn_1_16C30(&star->recv, 0);
        fn_1_1B5AC(&star->listener, 0);
        if (del > 0) {
            fn_1_1216C(star);
        }
    }
    return star;
}

void fn_1_512C(M701_STAR *star)
{
    M701_CALLPTMF1(star->state, star);
    fn_1_1F76C(star->model, &star->pos);
    fn_1_519C(star);
    if (star->caught) {
        fn_1_63C0(star);
    }
}

void fn_1_5198(M701_STAR *star) { }

void fn_1_519C(M701_STAR *star)
{
    float left = star->pos.y - star->floor.y;
    float fallen = star->startY - star->pos.y;
    float range = star->startY - (star->floor.y + 500.0f);
    if (left <= 500.0f) {
        star->scale = 1.0f;
    }
    else if (0.0f != range) {
        star->scale = fallen / range;
    }
    else {
        star->scale = 1.0f;
    }
    fn_1_1F9A8(star->model, star->scale);
}

static inline void M701_StarFall(M701_STAR *star, const HuVecF *zero)
{
    HuVecF pos;
    HuVecF step;
    pos = star->pos;
    step = *zero;
    star->prevPos = star->pos;
    PSVECScale(&star->vel, &step, star->speed);
    PSVECAdd(&star->pos, &step, &star->pos);
    switch (star->fade) {
        case 0:
            star->part->data->color.a -= 2;
            if (star->part->data->color.a <= 2) {
                star->fade = 1;
            }
            break;
        case 1:
            star->part->data->color.a += 2;
            if (star->part->data->color.a >= 0x88) {
                star->fade = 0;
            }
            break;
    }
    Hu3DModelPosSet(star->partModel, star->pos.x, star->pos.y, star->pos.z);
}

void fn_1_529C(M701_STAR *star)
{
    M701_VECTOR *cache = lbl_1_bss_20;
    s32 i;
    M701_StarFall(star, &lbl_1_rodata_3A0);
    if (star->pos.y <= star->floor.y) {
        for (i = 0; i < 3; i++) {
            fn_1_383C(cache, &star->pos, 0x24, 7, i, 2.0 * (0.016666666666666666 * i), star->no, 0);
        }
        fn_1_580C(star);
        fn_1_1F64C(star->model, 1);
        M701_SETSTATE(star, lbl_1_data_204);
    }
}

static inline u8 M701_CountDown(s32 *timer)
{
    u8 done = 0;
    if (*timer > 0 && --*timer == 0) {
        done = 1;
    }
    return done;
}

void fn_1_54C4(M701_STAR *star)
{
    if (!star->onFloor) {
        if (M701_CountDown(&star->delay)) {
            fn_1_580C(star);
        }
    }
    else if (M701_CountDown(&star->showTime)) {
        fn_1_1F684(star->model, 1);
        Hu3DModelAttrReset(star->partModel, 1);
        M701_SETSTATE(star, lbl_1_data_210);
    }
}

const HuVecF lbl_1_rodata_3C8 = { 0.0f, 0.0f, 0.0f };

void fn_1_55D8(M701_STAR *star)
{
    M701_VECTOR *cache = lbl_1_bss_20;
    s32 i;
    M701_StarFall(star, &lbl_1_rodata_3C8);
    if (star->pos.y <= star->floor.y) {
        for (i = 0; i < 3; i++) {
            fn_1_383C(cache, &star->pos, 0x24, 7, i, 2.0 * (0.016666666666666666 * i), star->no, 0);
        }
        fn_1_580C(star);
        fn_1_1F64C(star->model, 1);
        Hu3DModelAttrSet(star->partModel, 1);
        M701_SETSTATE(star, lbl_1_data_21C);
    }
}

const HuVecF lbl_1_rodata_3D4 = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_3E0 = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_3EC = { 0.0f, 0.0f, 0.0f };

const HuVecF lbl_1_rodata_2B4[10] = {
    { 540.0f, 700.0f, 0.0f }, { 520.0f, 1450.0f, -100.0f }, { 520.0f, 1800.0f, -220.0f },
    { 480.0f, 2550.0f, -275.0f }, { 440.0f, 2900.0f, -355.0f }, { 380.0f, 3250.0f, -415.0f },
    { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
};
const GXColor lbl_1_rodata_32C[5] = { { 0xCC, 0x00, 0x00, 0x88 }, { 0x66, 0x22, 0xCC, 0x88 },
    { 0x00, 0xCC, 0x22, 0x88 }, { 0x00, 0xCC, 0xCC, 0x88 }, { 0xCC, 0xCC, 0x22, 0x88 } };
const HuVecF lbl_1_rodata_44C = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_458 = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_464 = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_470 = { 0.0f, 0.0f, 0.0f };

static inline HuVecF M701_StarAim(M701_STAR *star)
{
    HuVecF out = lbl_1_rodata_458;
    HuVecF vel = star->vel;
    float h = 0.0f;
    float t = 0.0f;
    h = star->pos.y - 500.0f;
    t = h / vel.y;
    PSVECScale(&vel, &vel, t);
    PSVECSubtract(&star->pos, &vel, &out);
    return out;
}

static inline void M701_StarReset(M701_STAR *star)
{
    HuVecF pos;
    HuVecF to;
    HuVecF dir;
    HuVecF from;
    pos = star->pos;
    to = lbl_1_rodata_3D4;
    dir = lbl_1_rodata_3E0;
    from = lbl_1_rodata_3EC;
    star->pos.x = fn_1_21E54(-800.0f, 800.0f);
    star->pos.y = fn_1_21E54(1200.0f, 1500.0f);
    star->pos.z = fn_1_21E54(-500.0f, 300.0f);
    star->vel.x = fn_1_21E54(-3.0f, 3.0f);
    star->vel.y = fn_1_21E54(-1.5f, -1.0f);
    star->vel.z = fn_1_21E54(-1.0f, 1.0f);
    if (0.0f != star->vel.x && 0.0f != star->vel.y && 0.0f != star->vel.z) {
        PSVECNormalize(&star->vel, &dir);
        dir = star->vel;
        to = star->vel;
    }
    star->startY = star->pos.y;
    Hu3DModelPosSet(star->partModel, star->pos.x, star->pos.y, star->pos.z);
    from = fn_1_6E6C(star, star->pos);
    PSVECScale(&dir, &dir, 500.0f);
    PSVECAdd(&from, &dir, &to);
    star->showTime = fn_1_266C(1.0f);
    star->delay = fn_1_266C(fn_1_21E54(0.1f, 0.3f));
    if (ColMapPolyGet(&from, &to, 0x11110000, &star->floor, NULL, NULL, NULL, NULL)) {
        star->onFloor = 1;
        star->floor.y += 50.0f;
    }
    else {
        star->onFloor = 0;
        star->floor.x = 0.0f;
        star->floor.y = 300.0f;
        star->floor.z = 0.0f;
    }
}

void fn_1_580C(M701_STAR *star)
{
    M701_StarReset(star);
}

void fn_1_5B68(M701_STAR *star, M701_EVMSG *msg)
{
    switch (msg->p1) {
        case 0:
            if (star->unk64 >= 6) {
                M701_StarReset(star);
                M701_SETSTATE(star, lbl_1_data_228);
            }
            else {
                fn_1_1F684(star->model, 1);
                M701_SETSTATE(star, lbl_1_data_234);
            }
            break;
        case 1:
            fn_1_1F64C(star->model, 1);
            Hu3DModelAttrSet(star->partModel, 1);
            M701_StarReset(star);
            M701_SETSTATE(star, lbl_1_data_240);
            break;
        case 3:
            star->showTime = fn_1_2658(star->unk64);
            M701_SETSTATE(star, lbl_1_data_24C);
            star->caught = 1;
            break;
        case 4:
            fn_1_6A50(star);
            fn_1_1F64C(star->model, 1);
            M701_SETSTATE(star, lbl_1_data_258);
            break;
    }
}

u8 fn_1_63C0(M701_STAR *star)
{
    M701_WORLD *world = lbl_1_bss_8;
    M701_SCORE *score = lbl_1_bss_30;
    M701_VECTOR *cache = lbl_1_bss_20;
    s32 i;
    s32 k;
    for (i = 0; i < 4; i++) {
        float range = 60.000004f + star->unk48;
        u32 all = 0x11111111;
        M701_WPLAYER *wp = &world->players[i];
        float dist = sqrtf(PSVECSquareDistance(&wp->pos, &star->pos));
        if (dist <= range) {
            for (k = 0; k < 3; k++) {
                fn_1_383C(cache, &star->pos, 0x30, 7, k, 2.0 * (0.016666666666666666 * k), star->no, 1);
            }
            if (!(wp->mask & star->mask)) {
                fn_1_F2DC(1, 0x4E8, &star->pos);
                wp->mask |= star->mask;
                if (!wp->com) {
                    omVibrate(i, 30, 4, 4);
                }
            }
            fn_1_DA44(score, i, star->no + 5);
            M701_StarReset(star);
            fn_1_1F64C(star->model, 1);
            Hu3DModelAttrSet(star->partModel, 1);
            M701_SETSTATE(star, lbl_1_data_264);
            return 1;
        }
    }
    return 0;
}

void fn_1_6A50(M701_STAR *star)
{
    M701_VECTOR *cache = lbl_1_bss_20;
    fn_1_383C(cache, &star->pos, 0x30, 7, 2, 0.06666667f, star->no, 0);
    M701_StarReset(star);
}

static inline float M701_FloorY(HuVecF *from, HuVecF *to)
{
    HuVecF hit = lbl_1_rodata_44C;
    if (ColMapPolyGet(from, to, 0x11110000, &hit, NULL, NULL, NULL, NULL)) {
        return hit.y += 50.0f;
    }
    return hit.y;
}

float fn_1_6DDC(M701_STAR *star, HuVecF *from, HuVecF *to)
{
    return M701_FloorY(from, to);
}

HuVecF fn_1_6E6C(M701_STAR *star, HuVecF pos)
{
    return M701_StarAim(star);
}

const u32 lbl_1_rodata_340[5] = { 0x500005, 0x500006, 0x500007, 0x500008, 0x500009 };

M701_STAR *fn_1_6F64(M701_STAR *star, s32 no, s32 kind, u32 mask)
{
    HuVecF pos;
    HuVecF to;
    HuVecF dir;
    HuVecF from;
    fn_1_49F4(star, lbl_1_rodata_340[kind - 1], kind, mask);
    star->listener.vtbl = lbl_1_data_270;
    star->recv.vtbl = lbl_1_data_270 + 4;
    star->unk64 = no;
    pos = star->pos;
    to = lbl_1_rodata_464;
    dir = star->vel;
    from = lbl_1_rodata_470;
    fn_1_1F960(star->model, 0.6f);
    star->pos.x = lbl_1_rodata_2B4[no].x;
    star->pos.y = lbl_1_rodata_2B4[no].y;
    star->pos.z = lbl_1_rodata_2B4[no].z;
    if (0.0f != star->vel.x && 0.0f != star->vel.y && 0.0f != star->vel.z) {
        PSVECNormalize(&star->vel, &dir);
        to = star->vel;
        dir = star->vel;
    }
    {
        HuVecF p = star->pos;
        from = M701_StarAim(star);
    }
    PSVECScale(&dir, &dir, 500.0f);
    PSVECAdd(&from, &dir, &to);
    {
        HuVecF a = from;
        HuVecF b = to;
        star->floor.y = M701_FloorY(&a, &b);
    }
    star->part->data->color = lbl_1_rodata_32C[kind - 1];
    return star;
}

M701_STAR *fn_1_739C(M701_STAR *star, s16 del)
{
    if (star) {
        star->listener.vtbl = lbl_1_data_270;
        star->recv.vtbl = lbl_1_data_270 + 4;
        fn_1_502C(star, 0);
        if (del > 0) {
            fn_1_1216C(star);
        }
    }
    return star;
}

M701_MODEL **fn_1_74C0(M701_MODEL **slot, s16 del)
{
    if (slot) {
        M701_MODEL *model = *slot;
        if (model) {
            if (model) {
                fn_1_1F604(model, -1);
            }
            fn_1_1216C(model);
        }
        if (del > 0) {
            fn_1_1216C(slot);
        }
    }
    return slot;
}

s32 lbl_1_bss_40;
float lbl_1_bss_44;
s32 lbl_1_bss_48;
s32 lbl_1_bss_4C;
s32 lbl_1_bss_50;
float lbl_1_bss_54;

void fn_1_753C(void)
{
    lbl_1_bss_40 = fn_1_2680(30);
    lbl_1_bss_44 = 0.27240694f;
    lbl_1_bss_48 = fn_1_2680(2);
    lbl_1_bss_4C = 210;
    lbl_1_bss_50 = 210;
    lbl_1_bss_54 = 500.0f;
}

void *lbl_1_data_270[9] = { NULL, NULL, fn_1_739C, fn_1_512C, NULL, NULL, fn_1_75E0, fn_1_75D8, fn_1_5B68 };
void *lbl_1_data_294[9] = { NULL, NULL, fn_1_502C, fn_1_512C, NULL, NULL, fn_1_75D0, fn_1_75D8, fn_1_5B68 };

void fn_1_75D8(void);
void fn_1_75E0(void);

#ifdef __MWERKS__
asm void fn_1_75D0(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_502C
}

asm void fn_1_75D8(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_5B68
}

asm void fn_1_75E0(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_739C
}
#else
void fn_1_75D0(void) { }
void fn_1_75D8(void) { }
void fn_1_75E0(void) { }
#endif

/* ---- the minigame object and its script (fifth file) ---- */

extern void *lbl_1_data_2B8[];

M701_GAME *fn_1_75E8(M701_GAME *game)
{
    M701_SCENE *scene;
    M701_SCENE *made;

    fn_1_1E54C(&game->core);
    fn_1_23338(&game->thread, 0x8000);
    fn_1_16C14(&game->recv);
    game->core.vtbl = lbl_1_data_2B8;
    game->thread.vtbl = lbl_1_data_2B8 + 6;
    game->recv.vtbl = lbl_1_data_2B8 + 10;
    game->unk36C = 0;
    scene = fn_1_1206C(sizeof(M701_SCENE));
    if (scene) {
        made = scene;
        fn_1_164E8(made);
        fn_1_1B618((M701_GOBJMAN *)made->man);
        fn_1_3DC8(&made->stage);
        scene = made;
    }
    game->scene = scene;
    fn_1_16D1C(&game->recv, 0);
    fn_1_E0D0(1, 0x30, 0x50, 1.2f);
    fn_1_E0A0(0x68, 0x7F, 6000.0f, 1.0f);
    return game;
}

M701_GAME *fn_1_76FC(M701_GAME *game, s16 del)
{
    M701_SCENE *scene;

    if (game) {
        game->core.vtbl = lbl_1_data_2B8;
        game->thread.vtbl = lbl_1_data_2B8 + 6;
        game->recv.vtbl = lbl_1_data_2B8 + 10;
        if (&game->scene) {
            scene = game->scene;
            if (scene) {
                fn_1_4080(&scene->stage, -1);
                fn_1_1B728((M701_GOBJMAN *)scene->man, -1);
                fn_1_165BC(scene, -1);
                fn_1_1216C(scene);
            }
        }
        fn_1_16C30(&game->recv, 0);
        fn_1_233B4(&game->thread, 0);
        fn_1_1E5D0(&game->core, 0);
        if (del > 0) {
            fn_1_1216C(game);
        }
    }
    return game;
}

void fn_1_77E4(M701_GAME *game)
{
    M701_STAGE *stage;
    M701_WORLD *world;

    fn_1_21D40(OSGetTick());
    stage = lbl_1_bss_3C;
    fn_1_4168(stage);
    fn_1_4630(stage);
    fn_1_41AC(stage);
    fn_1_480C(stage);
    fn_1_47A0(stage);
    fn_1_45CC(stage);
    fn_1_4674(stage);
    world = fn_1_1206C(sizeof(M701_WORLD));
    if (world) {
        world = fn_1_7D80(world);
    }
}

void fn_1_7894(M701_GAME *game)
{
    fn_1_23460(&game->thread, 0);
    fn_1_166C0();
    fn_1_1BBDC();
    MgActorExec();
}

s32 lbl_1_bss_60;
s32 lbl_1_bss_64;
s32 lbl_1_bss_68;
s32 lbl_1_bss_6C;
float lbl_1_bss_70;

static inline M701_THREAD *M701_GameThread(M701_GAME *game)
{
    M701_GAME *g = game;
    return g ? &g->thread : NULL;
}

/* The script: event 0 with p1 0..7 marks each stage of the game. */
void fn_1_78D0(M701_GAME *game)
{
    M701_WORLD *world = lbl_1_bss_8;
    s32 i;
    s32 j;
    s32 stream;

    fn_1_1EE68();
    while (WipeStatGet()) {
        fn_1_234E4(&game->thread, 0);
    }
    fn_1_17034(0, 0, 0.0f);
    for (i = 0; i < fn_1_2658(4.5); i++) {
        fn_1_234E4(&game->thread, 0);
    }
    fn_1_1EEE8(M701_GameThread(game));
    fn_1_17034(0, 1, 0.0f);
    fn_1_1EF48(M701_GameThread(game));
    fn_1_17034(0, 2, 0.0f);
    fn_1_1EACC();
    stream = HuAudBGMPlay(0x33);
    while (!fn_1_1EB8C()) {
        fn_1_234E4(&game->thread, 0);
    }
    fn_1_17034(0, 3, 0.0f);
    while (!fn_1_7B7C(game)) {
        fn_1_234E4(&game->thread, 0);
    }
    fn_1_17034(0, 4, 0.0f);
    fn_1_17034(0, 5, 0.0f);
    HuAudSStreamFadeOut(stream, 1000);
    fn_1_1EB2C();
    while (!fn_1_1EB8C()) {
        fn_1_234E4(&game->thread, 0);
    }
    fn_1_1EEE8(M701_GameThread(game));
    fn_1_17034(0, 6, 0.0f);
    fn_1_1EF48(M701_GameThread(game));
    fn_1_17034(0, 7, 0.0f);
    if (world->winCount >= 1) {
        HuAudJinglePlay(0x68);
    }
    else {
        HuAudJinglePlay(0x6A);
    }
    fn_1_1EC08();
    for (j = 0; j < lbl_1_bss_68; j++) {
        fn_1_234E4(&game->thread, 0);
    }
    fn_1_1EEC0();
    while (TRUE) {
        fn_1_234E4(&game->thread, -1);
    }
}

/* TRUE when a player has all five notes, or time is up. */
u8 fn_1_7B7C(M701_GAME *game)
{
    M701_WORLD *world = lbl_1_bss_8;
    M701_TIMEROBJ *timer = lbl_1_bss_34;
    u8 found = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (world->players[i].mask == 0x11111) {
            world->done = 1;
            world->winner = i;
            world->winCount++;
            world->players[i].unk1A = 1;
            found = 1;
            fn_1_1E9E4(i);
        }
    }
    if (found) {
        return 1;
    }
    return fn_1_D128(timer);
}

void fn_1_7C50(M701_GAME *game) { }

void fn_1_7C54(M701_GAME *game) { }

M701_SCENE **fn_1_7C58(M701_SCENE **slot, s16 del)
{
    if (slot) {
        M701_SCENE *scene = *slot;
        if (scene) {
            fn_1_4080(&scene->stage, -1);
            fn_1_1B728((M701_GOBJMAN *)scene->man, -1);
            fn_1_165BC(scene, -1);
            fn_1_1216C(scene);
        }
        if (del > 0) {
            fn_1_1216C(slot);
        }
    }
    return slot;
}

void fn_1_7CE4(void)
{
    lbl_1_bss_60 = fn_1_2680(2);
    lbl_1_bss_64 = 210;
    lbl_1_bss_68 = 210;
    lbl_1_bss_6C = fn_1_2680(30);
    lbl_1_bss_70 = 0.27240694f;
}

void fn_1_7D68(void);
void fn_1_7D70(void);
void fn_1_7D78(void);

#ifdef __MWERKS__
asm void fn_1_7D60(void)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_78D0
}

asm void fn_1_7D68(void)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_76FC
}

asm void fn_1_7D70(void)
{
    nofralloc
    subi r3, r3, 0x368
    b fn_1_7C54
}

asm void fn_1_7D78(void)
{
    nofralloc
    subi r3, r3, 0x368
    b fn_1_76FC
}
#else
void fn_1_7D60(void) { }
void fn_1_7D68(void) { }
void fn_1_7D70(void) { }
void fn_1_7D78(void) { }
#endif

void *lbl_1_data_2B8[16] = { NULL, NULL, fn_1_76FC, fn_1_77E4, fn_1_7894, fn_1_7C50, NULL, NULL, fn_1_7D68,
    fn_1_7D60, NULL, NULL, fn_1_7D78, fn_1_7D70, fn_1_7C54, fn_1_78D0 };

/* ---- the world: players and notes (sixth file) ---- */

extern void *lbl_1_data_31C[];
M701_PTMF lbl_1_data_2F8 = { 0, -1, fn_1_8960 };
M701_PTMF lbl_1_data_304 = { 0, -1, fn_1_895C };
M701_PTMF lbl_1_data_310 = { 0, -1, fn_1_8A70 };

M701_WORLD *fn_1_7D80(M701_WORLD *world)
{
    u8 *base;
    fn_1_1B4D0(&world->listener, 5);
    base = (u8 *)&world->recv;
    if (base) {
        base -= 0x10;
    }
    lbl_1_bss_8 = (M701_WORLD *)base;
    fn_1_16C14(&world->recv);
    world->listener.vtbl = lbl_1_data_31C;
    world->recv.vtbl = lbl_1_data_31C + 4;
    M701_VecInit(&world->a);
    M701_VecInit(&world->b);
    fn_1_16D1C(&world->recv, 0);
    fn_1_8168(world);
    fn_1_83DC(world);
    world->winner = 99;
    world->winner = 0;
    world->winCount = 0;
    world->time = 0.0f;
    world->done = 0;
    M701_SETSTATE(world, lbl_1_data_2F8);
    return world;
}

M701_VECTOR *fn_1_7EC4(M701_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M701_VecData(vec)) {
            M701_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1216C(vec);
        }
    }
    return vec;
}

M701_VECTOR *fn_1_7F58(M701_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M701_VecData(vec)) {
            M701_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1216C(vec);
        }
    }
    return vec;
}

M701_WORLD *fn_1_7FE4(M701_WORLD *world, s16 del)
{
    if (world) {
        world->listener.vtbl = lbl_1_data_31C;
        world->recv.vtbl = lbl_1_data_31C + 4;
        if (&world->b && &world->b && &world->b && M701_VecData(&world->b)) {
            M701_VecFree(&world->b);
        }
        if (&world->a && &world->a && &world->a && M701_VecData(&world->a)) {
            M701_VecFree(&world->a);
        }
        fn_1_16C30(&world->recv, 0);
        if (&world->recv) {
            lbl_1_bss_8 = NULL;
        }
        fn_1_1B5AC(&world->listener, 0);
        if (del > 0) {
            fn_1_1216C(world);
        }
    }
    return world;
}

void fn_1_8110(M701_WORLD *world)
{
    if (fn_1_11F24(&world->state)) {
        M701_CALLPTMF1(world->state, world);
    }
    fn_1_8558(world);
    fn_1_8644(world);
}

static inline void *M701_VecItem(M701_VECTOR *vec, s32 i)
{
    void **at = (void **)vec->data + i;
    return *at;
}

void fn_1_8168(M701_WORLD *world)
{
    M701_VECTOR found;
    s32 i;
    M701_VecInit(&found);
    fn_1_1C11C(1, &found);
    for (i = 0; i < 4; i++) {
        M701_WPLAYER *wp = &world->players[i];
        M701_GPLAYER *gp = M701_VecItem(&found, i);
        HuVecF pos = gp->pos;
        wp->pos = pos;
        wp->mask = 0;
        wp->dist = 3000.0f;
        wp->target = 0;
        wp->unk18 = 0;
        wp->done = gp->jumped;
        wp->unk1A = 0;
        {
            u8 com = gp->com;
            wp->com = com;
        }
        fn_1_3970(&world->a, M701_VecEnd(&world->a), 1, (u32 *)&gp);
    }
    if (found.data) {
        fn_1_1216C(found.data);
    }
}

M701_VECTOR *fn_1_82BC(M701_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M701_VecData(vec)) {
            M701_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1216C(vec);
        }
    }
    return vec;
}

M701_VECTOR *fn_1_8350(M701_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M701_VecData(vec)) {
            M701_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1216C(vec);
        }
    }
    return vec;
}

void fn_1_83DC(M701_WORLD *world)
{
    M701_VECTOR found;
    s32 i;
    M701_VecInit(&found);
    fn_1_1C11C(3, &found);
    for (i = 0; i < 10; i++) {
        M701_NOTE *note = &world->notes[i];
        M701_STAR *star = M701_VecItem(&found, i);
        HuVecF pos;
        {
            s32 no = star->no;
            note->no = no;
        }
        pos = star->pos;
        note->pos = pos;
        note->prevPos = note->pos;
        note->taken = 0;
        note->onFloor = 0;
        note->mask = star->mask;
        note->dest.x = 0.0f;
        note->dest.y = 0.0f;
        note->dest.z = 0.0f;
        fn_1_3970(&world->b, M701_VecEnd(&world->b), 1, (u32 *)&star);
    }
    if (found.data) {
        fn_1_1216C(found.data);
    }
}

void fn_1_8558(M701_WORLD *world)
{
    M701_VECTOR found;
    s32 i;
    M701_VecInit(&found);
    fn_1_1C11C(1, &found);
    for (i = 0; i < 4; i++) {
        M701_WPLAYER *wp = &world->players[i];
        M701_GPLAYER *gp = M701_VecItem(&found, i);
        HuVecF pos = gp->pos;
        wp->pos = pos;
        wp->done = gp->jumped;
        gp->jumped = 0;
    }
    if (found.data) {
        fn_1_1216C(found.data);
    }
}

void fn_1_8644(M701_WORLD *world)
{
    M701_VECTOR found;
    s32 i;
    M701_VecInit(&found);
    fn_1_1C11C(3, &found);
    for (i = 0; i < 10; i++) {
        M701_STAR *star = M701_VecItem(&found, i);
        M701_NOTE *note = &world->notes[i];
        HuVecF pos;
        HuVecF prev;
        HuVecF floor;
        note->no = star->no;
        pos = star->pos;
        note->pos = pos;
        prev = star->prevPos;
        note->prevPos = prev;
        note->onFloor = star->onFloor;
        floor = star->floor;
        note->dest = floor;
        if (sqrtf(PSVECSquareDistance(&note->pos, &note->prevPos)) >= 1000.0) {
            note->taken = 0;
        }
    }
    if (found.data) {
        fn_1_1216C(found.data);
    }
}

s32 fn_1_8914(M701_WORLD *world, s32 slot)
{
    return *fn_1_8AEC(&world->a, slot);
}

void fn_1_8958(M701_WORLD *world) { }

void fn_1_895C(M701_WORLD *world) { }

void fn_1_8960(M701_WORLD *world)
{
    M701_VECTOR found;
    s32 i;
    M701_VecInit(&found);
    fn_1_1C11C(1, &found);
    for (i = 0; i < 4; i++) {
        M701_WPLAYER *wp = &world->players[i];
        void *gp = M701_VecItem(&found, i);
        fn_1_3970(&world->a, M701_VecEnd(&world->a), 1, (u32 *)&gp);
    }
    M701_SETSTATE(world, lbl_1_data_304);
    if (found.data) {
        fn_1_1216C(found.data);
    }
}

void fn_1_8A70(M701_WORLD *world)
{
    world->time += 0.016666666666666666;
}

void fn_1_8A90(M701_WORLD *world, M701_EVMSG *msg)
{
    switch (msg->p1) {
        case 1:
            break;
        case 3:
            M701_SETSTATE(world, lbl_1_data_310);
            break;
    }
}

s32 *fn_1_8AEC(M701_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M701_STDERR, "vector::at index out of range");
        fn_800F6464();
    }
    return (s32 *)vec->data + i;
}

s32 lbl_1_bss_78;
float lbl_1_bss_7C;

void fn_1_8B64(void)
{
    lbl_1_bss_78 = fn_1_2680(30);
    lbl_1_bss_7C = 0.27240694f;
}

void fn_1_8C10(void);

void *lbl_1_data_31C[9] = { NULL, NULL, fn_1_7FE4, fn_1_8110, NULL, NULL, fn_1_8C10, fn_1_8C08, fn_1_8A90 };

void *fn_1_8BAC(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_8 = NULL;
        if (del > 0) {
            fn_1_1216C(obj);
        }
    }
    return obj;
}

#ifdef __MWERKS__
asm void fn_1_8C08(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_8A90
}

asm void fn_1_8C10(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_7FE4
}
#else
void fn_1_8C08(void) { }
void fn_1_8C10(void) { }
#endif

/* ---- a game object holding one model (seventh file) ---- */

extern void *lbl_1_data_398[];

M701_MODELOBJ *fn_1_8C18(M701_MODELOBJ *obj, M701_MODEL *src)
{
    M701_MODEL *model;
    fn_1_1B4D0(&obj->listener, 4);
    obj->listener.vtbl = lbl_1_data_398;
    model = fn_1_1206C(sizeof(M701_MODEL));
    if (model) {
        model = fn_1_1F4A0(model, src);
    }
    obj->model = model;
    return obj;
}

M701_MODELOBJ *fn_1_8C90(M701_MODELOBJ *obj, s16 del)
{
    if (obj) {
        obj->listener.vtbl = lbl_1_data_398;
        fn_1_1B5AC(&obj->listener, 0);
        if (del > 0) {
            fn_1_1216C(obj);
        }
    }
    return obj;
}

void fn_1_8CF4(M701_MODELOBJ *obj)
{
    M701_CALLPTMF1(obj->state, obj);
}

void fn_1_8D2C(M701_MODELOBJ *obj) { }

void fn_1_8D30(M701_MODELOBJ *obj) { }

s32 lbl_1_bss_80;
float lbl_1_bss_84;

void fn_1_8D34(void)
{
    lbl_1_bss_80 = fn_1_2680(30);
    lbl_1_bss_84 = 0.27240694f;
}

void *lbl_1_data_398[4] = { NULL, NULL, fn_1_8C90, fn_1_8CF4 };

/* ---- the entry point (eighth file) ---- */

void ObjectSetup(void)
{
    M701_GAME *game = fn_1_1206C(0x378);
    M701_GAME *made;
    if (game) {
        game = fn_1_75E8(game);
    }
    made = game;
    fn_1_1E75C(&made->core);
}

s32 lbl_1_bss_88;
s32 lbl_1_bss_8C;
s32 lbl_1_bss_90;

void fn_1_8DD4(void)
{
    lbl_1_bss_88 = fn_1_2680(2);
    lbl_1_bss_8C = fn_1_2658(3.5);
    lbl_1_bss_90 = fn_1_2658(3.5);
}

/* ---- the stage floor model (ninth file) ---- */

M701_MODEL *lbl_1_bss_38;

M701_MODEL *fn_1_8E54(M701_MODEL *model)
{
    lbl_1_bss_38 = model;
    fn_1_1F1A0(model, 0x500003);
    fn_1_1F9E0(model, 1);
    fn_1_1FB04(model, 0);
    return model;
}

M701_MODEL *fn_1_8EB4(M701_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            fn_1_1F604(model, -1);
        }
        if (del > 0) {
            fn_1_1216C(model);
        }
    }
    return model;
}

M701_MODEL *fn_1_8F14(M701_MODEL *model, s16 del)
{
    if (model) {
        if (model && model) {
            fn_1_1F604(model, -1);
        }
        if (model) {
            lbl_1_bss_38 = NULL;
        }
        if (del > 0) {
            fn_1_1216C(model);
        }
    }
    return model;
}

void *fn_1_8F94(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_38 = NULL;
        if (del > 0) {
            fn_1_1216C(obj);
        }
    }
    return obj;
}

s32 lbl_1_bss_98;
float lbl_1_bss_9C;

void fn_1_8FF0(void)
{
    lbl_1_bss_98 = fn_1_2680(30);
    lbl_1_bss_9C = 0.27240694f;
}

/* ---- the instruments (tenth file) ---- */

extern void *lbl_1_data_5D0[];
extern void *lbl_1_data_610[];
extern void *lbl_1_data_64C[];

s32 lbl_1_data_3A8 = 6;
float lbl_1_data_3AC[6] = { 1.5f, 2.5f, 3.0f, 4.0f, 4.5f, 5.0f };
s32 lbl_1_data_3C4[6] = { 6, 7, 8, 9, 10, 11 };
M701_PTMF lbl_1_data_434 = { 0, 0x30, (void *)8 };
M701_PTMF lbl_1_data_440 = { 0, 0x30, (void *)8 };
M701_PTMF lbl_1_data_44C = { 0, -1, fn_1_9324 };

const u32 lbl_1_rodata_5A8[6] = { 0x4D5, 0x4D6, 0x4D7, 0x4D8, 0x4D9, 0x4DA };
const u32 lbl_1_rodata_5C0[2] = { 0x4E6, 0x4E7 };
const u32 lbl_1_rodata_5C8[12] = { 0x4E9, 0x4EA, 0x4EB, 0x4EC, 0x4ED, 0x4EE, 0x4F4, 0x4F3, 0x4F2, 0x4F1, 0x4F0, 0x4EF };
const u32 lbl_1_rodata_5F8[11] = { 0x4DB, 0x4DD, 0x4DF, 0x4E1, 0x4E3, 0x4E5, 0x4DC, 0x4DE, 0x4E0, 0x4E2, 0x4E4 };

static inline void M701_InstrInit(M701_INSTR *instr, u32 dataNum)
{
    HuVecF zero;
    s32 i;
    fn_1_1B4D0(&instr->listener, 4);
    fn_1_1DA64(&instr->hook);
    instr->listener.vtbl = lbl_1_data_64C;
    instr->hook.vtbl = lbl_1_data_64C + 4;
    fn_1_16C14(&instr->recv);
    instr->listener.vtbl = lbl_1_data_610;
    instr->hook.vtbl = lbl_1_data_610 + 4;
    instr->recv.vtbl = lbl_1_data_610 + 8;
    fn_1_1F1A0(&instr->model, dataNum);
    instr->done = 0;
    fn_1_16D1C(&instr->recv, 0);
    fn_1_1FA18(&instr->model, 1);
    fn_1_1F64C(&instr->model, 0x40000082);
    fn_1_1F9E0(&instr->model, 3);
    fn_1_201CC(&instr->model);
    fn_1_1F9E0(&instr->hook.model, 3);
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    fn_1_1F76C(&instr->hook.model, &zero);
    for (i = 0; i < 4; i++) {
        instr->hit[i] = 0;
    }
    M701_SETSTATE(instr, lbl_1_data_434);
    fn_1_1F64C(&instr->hook.model, 1);
}

M701_INSTR *fn_1_9038(M701_INSTR *instr, u32 dataNum)
{
    M701_InstrInit(instr, dataNum);
    return instr;
}

static inline void M701_InstrPlay(M701_INSTR *instr)
{
    fn_1_1F684(&instr->model, 0x40000082);
    Hu3DMotionTimeSet(instr->model.id, 0.0f);
    Hu3DMotionShapeTimeSet(instr->model.id, 0.0f);
}

void fn_1_91DC(M701_INSTR *instr, s32 player, s32 kind, s32 sel)
{
    if (instr->hit[player] != 1) {
        switch (kind) {
            case 0:
                fn_1_E050(lbl_1_rodata_5C0[sel]);
                break;
            case 1:
                fn_1_E050(lbl_1_rodata_5C8[sel]);
                break;
        }
        M701_InstrPlay(instr);
        instr->hit[player] = 1;
    }
}

void fn_1_92CC(M701_INSTR *instr, s32 player)
{
    instr->hit[player] = 0;
}

void fn_1_92DC(M701_INSTR *instr)
{
    if (fn_1_11F24(&instr->state)) {
        M701_CALLPTMF1(instr->state, instr);
    }
}

void fn_1_9324(M701_INSTR *instr)
{
    M701_INSTR *self = instr;
    ((void (*)(M701_INSTR *))self->listener.vtbl[13])(self);
}

void fn_1_9358(M701_INSTR *instr, M701_EVMSG *msg)
{
    switch (msg->p1) {
        case 0:
            M701_SETSTATE(instr, lbl_1_data_440);
            break;
        case 1:
            M701_SETSTATE(instr, lbl_1_data_44C);
            break;
        case 3:
            instr->done = 1;
            break;
    }
}

M701_PTMF lbl_1_data_4CC = { 0, 0x30, (void *)8 };
M701_PTMF lbl_1_data_4D8 = { 0, -1, fn_1_9324 };

char *const lbl_1_rodata_628[12] = { "mokkin_a", "mokkin_b", "mokkin_c", "mokkin_d", "mokkin_e", "mokkin_f",
    "mokkin_xa", "mokkin_xb", "mokkin_xc", "mokkin_xd", "mokkin_xe", "mokkin_xf" };

M701_BAR *fn_1_9410(M701_BAR *bar, s32 no, u32 dataNum)
{
    char *names[12];
    HSF_OBJECT *obj;
    M701_InstrInit(&bar->base, dataNum);
    bar->base.listener.vtbl = lbl_1_data_5D0;
    bar->base.hook.vtbl = lbl_1_data_5D0 + 4;
    bar->base.recv.vtbl = lbl_1_data_5D0 + 8;
    bar->no = no;
    bar->time = 0.0f;
    bar->step = 0;
    memcpy(names, lbl_1_rodata_628, sizeof(names));
    obj = fn_1_1FC78(&bar->base.model, names[bar->no]);
    {
        float z = obj->mesh.base.pos.z;
        float y = obj->mesh.base.pos.y;
        float x = obj->mesh.base.pos.x;
        bar->pos.x = x;
        bar->pos.y = y;
        bar->pos.z = z;
    }
    M701_SETSTATE2(bar, demo, lbl_1_data_4CC);
    bar->rotY = obj->mesh.base.rot.y;
    return bar;
}

static inline void M701_InstrFini(M701_INSTR *instr)
{
    instr->listener.vtbl = lbl_1_data_610;
    instr->hook.vtbl = lbl_1_data_610 + 4;
    instr->recv.vtbl = lbl_1_data_610 + 8;
    if (&instr->model && &instr->model) {
        fn_1_1F604(&instr->model, -1);
    }
    fn_1_16C30(&instr->recv, 0);
    if (instr) {
        instr->listener.vtbl = lbl_1_data_64C;
        instr->hook.vtbl = lbl_1_data_64C + 4;
        fn_1_1DAB8(&instr->hook, 0);
    }
    fn_1_1B5AC(&instr->listener, 0);
}

M701_BAR *fn_1_9718(M701_BAR *bar, s16 del)
{
    if (bar) {
        bar->base.listener.vtbl = lbl_1_data_5D0;
        bar->base.hook.vtbl = lbl_1_data_5D0 + 4;
        bar->base.recv.vtbl = lbl_1_data_5D0 + 8;
        if (bar) {
            M701_InstrFini(&bar->base);
        }
        if (del > 0) {
            fn_1_1216C(bar);
        }
    }
    return bar;
}

void fn_1_9830(M701_BAR *bar) { }

/* The demo before the game: the bars play the opening phrase. */
void fn_1_9834(M701_BAR *bar)
{
    if (bar->step < lbl_1_data_3A8 && bar->time >= lbl_1_data_3AC[bar->step]) {
        if (bar->no == lbl_1_data_3C4[bar->step]) {
            fn_1_E050(lbl_1_rodata_5A8[bar->step]);
            M701_InstrPlay(&bar->base);
        }
        bar->step++;
    }
    if (bar->time >= lbl_1_data_3AC[lbl_1_data_3A8 - 1]) {
        M701_SETSTATE2(bar, demo, lbl_1_data_4D8);
    }
    bar->time += 0.016666666666666666;
}

static inline float M701_Abs(float x)
{
    return x < 0.0f ? -x : x;
}

/* Plays the bar for each player who steps on it. */
void fn_1_99C8(M701_BAR *bar)
{
    M701_WORLD *world = lbl_1_bss_8;
    s32 i;
    for (i = 0; i < 4; i++) {
        HuVecF ppos = world->players[i].pos;
        HuVecF d;
        Mtx rot;
        Mtx inv;
        PSVECSubtract(&bar->pos, &ppos, &d);
        if (M701_Abs(d.y) <= 40.0f) {
            PSMTXRotRad(rot, 'Y', 0.017453292f * bar->rotY);
            PSMTXTranspose(rot, inv);
            PSMTXMultVec(inv, &d, &d);
            if (M701_Abs(d.z) <= 35.5f && M701_Abs(d.x) <= 97.5f) {
                s32 no = bar->no;
                if (bar->base.hit[i] != 1) {
                    fn_1_E050(lbl_1_rodata_5C8[no]);
                    M701_InstrPlay(&bar->base);
                    bar->base.hit[i] = 1;
                }
            }
            else {
                bar->base.hit[i] = 0;
            }
        }
        else {
            bar->base.hit[i] = 0;
        }
    }
}

const GXColor lbl_1_rodata_670 = { 0xFF, 0x00, 0x00, 0x00 };

/* Draws the bar's hit box (a debug outline). */
void fn_1_9C44(M701_BAR *bar, Mtx *view)
{
    Mtx trans;
    Mtx mtx;
    GXColor color;
    PSMTXTrans(trans, bar->pos.x, bar->pos.y, bar->pos.z);
    PSMTXRotRad(mtx, 'y', 0.017453292f * bar->rotY);
    PSMTXConcat(trans, mtx, mtx);
    PSMTXConcat(*view, mtx, mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    color = lbl_1_rodata_670;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 5);
    GXPosition3f32(-97.5f, 0.0f, -35.5f);
    GXPosition3f32(97.5f, 0.0f, -35.5f);
    GXPosition3f32(97.5f, 0.0f, 35.5f);
    GXPosition3f32(-97.5f, 0.0f, 35.5f);
    GXPosition3f32(-97.5f, 0.0f, -35.5f);
}

extern void *lbl_1_data_550[];
extern void *lbl_1_data_590[];

char *const lbl_1_rodata_67C[2] = { "drum_a", "drum_b" };

M701_DRUM *fn_1_9F54(M701_DRUM *drum, s32 no, u32 dataNum)
{
    char *names[2];
    HSF_OBJECT *obj;
    M701_InstrInit(&drum->base, dataNum);
    drum->base.listener.vtbl = lbl_1_data_590;
    drum->base.hook.vtbl = lbl_1_data_590 + 4;
    drum->base.recv.vtbl = lbl_1_data_590 + 8;
    drum->radius = 100.0f;
    drum->no = no;
    memcpy(names, lbl_1_rodata_67C, sizeof(names));
    obj = fn_1_1FC78(&drum->base.model, names[drum->no]);
    {
        float z = obj->mesh.base.pos.z;
        float y = 100.0f + obj->mesh.base.pos.y;
        float x = obj->mesh.base.pos.x;
        drum->pos.x = x;
        drum->pos.y = y;
        drum->pos.z = z;
    }
    return drum;
}

M701_DRUM *fn_1_A1D4(M701_DRUM *drum, s16 del)
{
    if (drum) {
        drum->base.listener.vtbl = lbl_1_data_590;
        drum->base.hook.vtbl = lbl_1_data_590 + 4;
        drum->base.recv.vtbl = lbl_1_data_590 + 8;
        if (drum) {
            M701_InstrFini(&drum->base);
        }
        if (del > 0) {
            fn_1_1216C(drum);
        }
    }
    return drum;
}

/* Plays the drum for each player who lands on it. */
void fn_1_A2EC(M701_DRUM *drum)
{
    float radius = drum->radius;
    M701_WORLD *world = lbl_1_bss_8;
    s32 i;
    for (i = 0; i < 4; i++) {
        HuVecF ppos = world->players[i].pos;
        HuVecF d;
        PSVECSubtract(&drum->pos, &ppos, &d);
        if (M701_Abs(d.y) <= 100.0f) {
            if (PSVECMag(&d) <= radius) {
                s32 no = drum->no;
                if (drum->base.hit[i] != 1) {
                    fn_1_E050(lbl_1_rodata_5C0[no]);
                    M701_InstrPlay(&drum->base);
                    drum->base.hit[i] = 1;
                }
            }
            else {
                drum->base.hit[i] = 0;
            }
        }
        else {
            drum->base.hit[i] = 0;
        }
    }
}

const GXColor lbl_1_rodata_688 = { 0xFF, 0x00, 0x00, 0x00 };

static inline void M701_HitBoxSetup(Mtx mtx, GXColor color)
{
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
}

/* Draws the drum's hit box (a debug outline). */
void fn_1_A4B0(M701_DRUM *drum, Mtx *view)
{
    float r = drum->radius;
    Mtx mtx;
    PSMTXTrans(mtx, drum->pos.x, drum->pos.y, drum->pos.z);
    PSMTXConcat(*view, mtx, mtx);
    M701_HitBoxSetup(mtx, lbl_1_rodata_688);
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 5);
    GXPosition3f32(-r, 0.0f, -r);
    GXPosition3f32(r, 0.0f, -r);
    GXPosition3f32(r, 0.0f, r);
    GXPosition3f32(-r, 0.0f, r);
    GXPosition3f32(-r, 0.0f, -r);
}

char *const lbl_1_rodata_68C[11] = { "piano_a", "piano_b", "piano_c", "piano_d", "piano_e", "piano_f",
    "piano_xa", "piano_xb", "piano_xc", "piano_xd", "piano_xe" };

M701_PIANO *fn_1_A744(M701_PIANO *piano, u32 dataNum)
{
    char *names[11];
    s32 i;
    M701_InstrInit(&piano->base, dataNum);
    piano->base.listener.vtbl = lbl_1_data_550;
    piano->base.hook.vtbl = lbl_1_data_550 + 4;
    piano->base.recv.vtbl = lbl_1_data_550 + 8;
    memcpy(names, lbl_1_rodata_68C, sizeof(names));
    for (i = 0; i < 11; i++) {
        piano->keyObj[i] = fn_1_1FC78(&piano->base.model, names[i]);
        {
            float z = piano->keyObj[i]->mesh.base.pos.z;
            float y = piano->keyObj[i]->mesh.base.pos.y;
            float x = piano->keyObj[i]->mesh.base.pos.x;
            piano->keyPos[i].x = x;
            piano->keyPos[i].y = y;
            piano->keyPos[i].z = z;
        }
        piano->keyRot[i] = piano->keyObj[i]->mesh.base.rot.y;
        piano->keyDown[i] = 0;
        piano->played[i] = 0;
    }
    return piano;
}

M701_PIANO *fn_1_AA74(M701_PIANO *piano, s16 del)
{
    if (piano) {
        piano->base.listener.vtbl = lbl_1_data_550;
        piano->base.hook.vtbl = lbl_1_data_550 + 4;
        piano->base.recv.vtbl = lbl_1_data_550 + 8;
        if (piano) {
            M701_InstrFini(&piano->base);
        }
        if (del > 0) {
            fn_1_1216C(piano);
        }
    }
    return piano;
}

/* Each key's half width and half depth. */
float lbl_1_data_3DC[11][2] = { { 80.0f, 135.0f }, { 60.0f, 135.0f }, { 50.0f, 135.0f }, { 50.0f, 135.0f },
    { 60.0f, 135.0f }, { 80.0f, 135.0f }, { 55.0f, 105.0f }, { 55.0f, 105.0f }, { 45.0f, 95.0f },
    { 55.0f, 105.0f }, { 55.0f, 105.0f } };

const HuVecF lbl_1_rodata_6B8 = { 0.0f, 0.0f, 0.0f };

/* Presses the keys players stand on, and plays each once the game has started. */
void fn_1_AB8C(M701_PIANO *piano)
{
    M701_WORLD *world = lbl_1_bss_8;
    HuVecF d;
    u8 down[11];
    s32 i;
    s32 k;
    s32 p;
    d = lbl_1_rodata_6B8;
    for (i = 0; i < 11; i++) {
        down[i] = 0;
        piano->keyDown[i] = 1;
    }
    for (k = 0; k < 11; k++) {
        for (p = 0; p < 4; p++) {
            if (piano->keyDown[k] != 0) {
                float minX = piano->keyPos[k].x - lbl_1_data_3DC[k][0];
                float maxX = piano->keyPos[k].x + lbl_1_data_3DC[k][0];
                float minZ = piano->keyPos[k].z;
                float maxZ = piano->keyPos[k].z + 2.0f * lbl_1_data_3DC[k][1];
                PSVECSubtract(&piano->keyPos[k], &world->players[p].pos, &d);
                if (M701_Abs(d.y) <= 40.0 && world->players[p].pos.x >= minX && world->players[p].pos.x < maxX
                    && world->players[p].pos.z >= minZ && world->players[p].pos.z < maxZ) {
                    down[k] = 1;
                    piano->keyDown[k] = 0;
                    if (piano->base.done && !piano->played[k]) {
                        fn_1_E050(lbl_1_rodata_5F8[k]);
                        piano->played[k] = 1;
                    }
                }
            }
        }
    }
    for (i = 0; i < 11; i++) {
        if (!down[i]) {
            piano->played[i] = 0;
        }
    }
    fn_1_AE88(piano);
}

/* Moves each key: state 0 (stood on) brings it up to 10, state 1 lowers it to 0. */
void fn_1_AE88(M701_PIANO *piano)
{
    s32 i;
    for (i = 0; i < 11; i++) {
        switch (piano->keyDown[i]) {
            case 0:
                if (piano->keyObj[i]->mesh.base.pos.y < 10.0f) {
                    piano->keyObj[i]->mesh.base.pos.y += 1.0f;
                    if (piano->keyObj[i]->mesh.base.pos.y >= 10.0f) {
                        piano->keyObj[i]->mesh.base.pos.y = 10.0f;
                    }
                }
                break;
            case 1:
                if (piano->keyObj[i]->mesh.base.pos.y > 0.0f) {
                    piano->keyObj[i]->mesh.base.pos.y -= 1.0f;
                    if (piano->keyObj[i]->mesh.base.pos.y <= 0.0f) {
                        piano->keyObj[i]->mesh.base.pos.y = 0.0f;
                    }
                }
                break;
        }
    }
}

const GXColor lbl_1_rodata_6D8 = { 0xFF, 0x00, 0x00, 0x00 };

/* Draws each key's hit box (a debug outline). */
void fn_1_AFF0(M701_PIANO *piano, Mtx *view)
{
    s32 i;
    for (i = 0; i < 11; i++) {
        Mtx trans;
        Mtx mtx;
        float w;
        float h;
        PSMTXTrans(trans, piano->keyObj[i]->mesh.base.pos.x, piano->keyObj[i]->mesh.base.pos.y,
            piano->keyObj[i]->mesh.base.pos.z + lbl_1_data_3DC[i][1]);
        PSMTXRotRad(mtx, 'y', 0.017453292f * piano->keyRot[i]);
        PSMTXConcat(trans, mtx, mtx);
        PSMTXConcat(*view, mtx, mtx);
        M701_HitBoxSetup(mtx, lbl_1_rodata_6D8);
        w = lbl_1_data_3DC[i][0];
        h = lbl_1_data_3DC[i][1];
        GXBegin(GX_LINESTRIP, GX_VTXFMT0, 5);
        GXPosition3f32(-w, 0.0f, -h);
        GXPosition3f32(w, 0.0f, -h);
        GXPosition3f32(w, 0.0f, h);
        GXPosition3f32(-w, 0.0f, h);
        GXPosition3f32(-w, 0.0f, -h);
    }
}

M701_INSTR *fn_1_B348(M701_INSTR *instr, s16 del)
{
    if (instr) {
        instr->listener.vtbl = lbl_1_data_64C;
        instr->hook.vtbl = lbl_1_data_64C + 4;
        fn_1_1DAB8(&instr->hook, 0);
        fn_1_1B5AC(&instr->listener, 0);
        if (del > 0) {
            fn_1_1216C(instr);
        }
    }
    return instr;
}

void fn_1_B3C8(M701_INSTR *instr) { }

M701_INSTR *fn_1_B3CC(M701_INSTR *instr, s16 del)
{
    if (instr) {
        M701_InstrFini(instr);
        if (del > 0) {
            fn_1_1216C(instr);
        }
    }
    return instr;
}

void fn_1_B4B0(M701_INSTR *instr) { }

s32 lbl_1_bss_A0;
float lbl_1_bss_A4;

void fn_1_B4B4(void)
{
    lbl_1_bss_A0 = fn_1_2680(30);
    lbl_1_bss_A4 = 0.27240694f;
}

void fn_1_B504(void);
void fn_1_B50C(void);
void fn_1_B514(void);
void fn_1_B51C(void);
void fn_1_B524(void);
void fn_1_B52C(void);
void fn_1_B534(void);
void fn_1_B53C(void);
void fn_1_B544(void);
void fn_1_B54C(void);
void fn_1_B554(void);
void fn_1_B55C(void);

#ifdef __MWERKS__
asm void fn_1_B4FC(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_B348
}

asm void fn_1_B504(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_B3CC
}

asm void fn_1_B50C(void)
{
    nofralloc
    subi r3, r3, 0x18
    b fn_1_B3CC
}

asm void fn_1_B514(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_9C44
}

asm void fn_1_B51C(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_9718
}

asm void fn_1_B524(void)
{
    nofralloc
    subi r3, r3, 0x18
    b fn_1_9718
}

asm void fn_1_B52C(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_A4B0
}

asm void fn_1_B534(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_A1D4
}

asm void fn_1_B53C(void)
{
    nofralloc
    subi r3, r3, 0x18
    b fn_1_A1D4
}

asm void fn_1_B544(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_AFF0
}

asm void fn_1_B54C(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_AA74
}

asm void fn_1_B554(void)
{
    nofralloc
    subi r3, r3, 0x18
    b fn_1_9358
}

asm void fn_1_B55C(void)
{
    nofralloc
    subi r3, r3, 0x18
    b fn_1_AA74
}
#else
void fn_1_B4FC(void) { }
void fn_1_B504(void) { }
void fn_1_B50C(void) { }
void fn_1_B514(void) { }
void fn_1_B51C(void) { }
void fn_1_B524(void) { }
void fn_1_B52C(void) { }
void fn_1_B534(void) { }
void fn_1_B53C(void) { }
void fn_1_B544(void) { }
void fn_1_B54C(void) { }
void fn_1_B554(void) { }
void fn_1_B55C(void) { }
#endif

void *lbl_1_data_550[16] = { NULL, NULL, fn_1_AA74, fn_1_92DC, NULL, NULL, fn_1_B54C, fn_1_B544, NULL, NULL, fn_1_B55C,
    fn_1_B554, fn_1_B4B0, fn_1_AB8C, fn_1_9358, fn_1_AFF0 };
void *lbl_1_data_590[16] = { NULL, NULL, fn_1_A1D4, fn_1_92DC, NULL, NULL, fn_1_B534, fn_1_B52C, NULL, NULL, fn_1_B53C,
    fn_1_B554, fn_1_B4B0, fn_1_A2EC, fn_1_9358, fn_1_A4B0 };
void *lbl_1_data_5D0[16] = { NULL, NULL, fn_1_9718, fn_1_92DC, NULL, NULL, fn_1_B51C, fn_1_B514, NULL, NULL, fn_1_B524,
    fn_1_B554, fn_1_9834, fn_1_99C8, fn_1_9358, fn_1_9C44 };
void *lbl_1_data_610[15] = { NULL, NULL, fn_1_B3CC, fn_1_92DC, NULL, NULL, fn_1_B504, NULL, NULL, NULL, fn_1_B50C,
    fn_1_B554, fn_1_B4B0, fn_1_B3C8, fn_1_9358 };
void *lbl_1_data_64C[13] = { NULL, NULL, fn_1_B348, NULL, NULL, NULL, fn_1_B4FC, NULL, NULL, (void *)0x00B00000,
    (void *)0x00B00001, (void *)0x00B0001F, (void *)0x00AA0031 };

/* ---- the players (eleventh file) ---- */

extern void *lbl_1_data_6C4[];
M701_PTMF lbl_1_data_680 = { 0, -1, fn_1_BC10 };
M701_PTMF lbl_1_data_68C = { 0, -1, fn_1_BDCC };
M701_PTMF lbl_1_data_6B8 = { 0, -1, fn_1_BC10 };

const HuVecF lbl_1_rodata_6E0[4] = { { -250.0f, 200.0f, -250.0f }, { 250.0f, 200.0f, -250.0f }, { -250.0f, 70.0f, 250.0f },
    { 250.0f, 70.0f, 250.0f } };
const HuVecF lbl_1_rodata_710[5] = { { -320.0f, 200.0f, -30.0f }, { -165.0f, 200.0f, -110.0f }, { 0.0f, 200.0f, -130.0f },
    { 165.0f, 200.0f, -110.0f }, { 320.0f, 200.0f, -30.0f } };
/* Where each winner stands, by the number of winners. */
const s32 lbl_1_rodata_74C[5][4] = { { 0, 0, 0, 0 }, { 2, 0, 0, 0 }, { 1, 3, 0, 0 }, { 1, 2, 3, 0 }, { 0, 1, 3, 4 } };

static inline void M701_CtrlDelete(void **ctrl)
{
    if (ctrl) {
        ((void *(*)(void *, s16))(*(void ***)ctrl)[2])(ctrl, 1);
    }
}

M701_GPLAYER *fn_1_B564(M701_GPLAYER *player, s32 playerNo)
{
    MGACTOR_PARAM param;
    void **ctrl;

    fn_1_1B4D0(&player->listener, 1);
    fn_1_16C14(&player->recv);
    player->listener.vtbl = lbl_1_data_6C4;
    player->recv.vtbl = lbl_1_data_6C4 + 4;
    player->playerNo = playerNo;
    player->jumpEvery = 10;
    player->jumped = 0;
    player->ctrl = NULL;
    player->motNo = -1;
    M701_VecInit(&player->mots);
    player->unk74 = 0;
    player->jumps = 0;
    player->grpNo = GwPlayerConf[player->playerNo].grpNo;
    fn_1_16D1C(&player->recv, 0);
    M701_SETSTATE(player, lbl_1_data_680);
    param.height = 150.0f;
    param.radius = 60.000004f;
    param.param = player->grpNo;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = (COL_NARROW_HOOK)fn_1_BB3C;
    param.correctHook = NULL;
    player->actor = MgPlayerCreate(playerNo, &param, 2, 1, 0x23, NULL);
    player->model = player->actor->actor->mdlId;
    player->charNo = player->actor->charNo;
    Hu3DModelShadowSet(player->model);
    Hu3DModelLayerSet(player->model, 2);
    CharEffectLayerSet(2);
    player->unk44.x = 0.0f;
    player->unk44.y = 0.0f;
    player->unk44.z = 0.0f;
    player->pos.x = 0.0f;
    player->pos.y = 0.0f;
    player->pos.z = 0.0f;
    player->unk44.x = 0.0f;
    player->unk44.y = 0.0f;
    player->unk44.z = 0.0f;
    player->pos.x = lbl_1_rodata_6E0[playerNo].x;
    player->pos.y = lbl_1_rodata_6E0[playerNo].y;
    player->pos.z = lbl_1_rodata_6E0[playerNo].z;
    player->rotY = 0.0f;
    MgActorPosSetHit(player->actor, &player->pos);
    Hu3DModelPosSetV(player->model, &player->pos);
    MgActorRotYSet(player->actor->actor, player->rotY);
    MgPlayerVibrateCreate(player->actor);
    MgPlayerAttrSet(player->actor, 1);
    MgActorColMaskSet(player->actor->actor, 0x1111);
    {
        M701_SCORE *score = lbl_1_bss_30;
        fn_1_D824(score, player->playerNo, player->charNo);
    }
    ctrl = fn_1_BA70(player, playerNo);
    if (player->ctrl != ctrl) {
        void **old = player->ctrl;
        M701_CtrlDelete(old);
        player->ctrl = ctrl;
    }
    Hu3DModelAttrSet(player->model, 1);
    player->mots.size = 0;
    fn_1_C26C(player, 0xB00000);
    fn_1_C26C(player, 0xB00001);
    fn_1_C26C(player, 0xB0001F);
    fn_1_C26C(player, 0xAA0031);
    CharMotionDataClose(player->charNo);
    MgPlayerDespawnSet(player->actor->actor);
    if (GwPlayerConf[player->playerNo].type != 0) {
        player->com = 1;
    }
    else {
        player->com = 0;
    }
    return player;
}

M701_GPLAYER *fn_1_B964(M701_GPLAYER *player, s16 del)
{
    if (player) {
        player->listener.vtbl = lbl_1_data_6C4;
        player->recv.vtbl = lbl_1_data_6C4 + 4;
        MgPlayerColDisable(player->actor->actor);
        if (&player->mots && &player->mots && &player->mots && M701_VecData(&player->mots)) {
            M701_VecFree(&player->mots);
        }
        if (&player->ctrl) {
            M701_CtrlDelete(player->ctrl);
        }
        fn_1_16C30(&player->recv, 0);
        fn_1_1B5AC(&player->listener, 0);
        if (del > 0) {
            fn_1_1216C(player);
        }
    }
    return player;
}

/* Makes the player's controller: the computer for a computer player, else the pad. */
void **fn_1_BA70(M701_GPLAYER *player, s32 playerNo)
{
    if (GwPlayerConf[playerNo].type != 0) {
        M701_COMCTRL *com = fn_1_1206C(sizeof(M701_COMCTRL));
        if (com) {
            com = fn_1_394(com, player, playerNo, GwPlayerConf[playerNo].comDif);
        }
        return (void **)com;
    }
    else {
        M701_PADCTRL *pad = fn_1_1206C(sizeof(M701_PADCTRL));
        if (pad) {
            pad = fn_1_70(pad, player);
        }
        return (void **)pad;
    }
}

/* The actor's narrow-phase hook: a player landing counts a jump. */
BOOL fn_1_BB3C(MGACTOR *actor, MGACTOR *other)
{
    if (other->attr != 0) {
        return 0;
    }
    else {
        M701_WORLD *world = lbl_1_bss_8;
        M701_GPLAYER *player = (M701_GPLAYER *)fn_1_8914(world, other->mdlId);
        fn_1_BBB0(player);
        return 1;
    }
}

void fn_1_BBB0(M701_GPLAYER *player)
{
    player->jumps++;
    if (player->jumps >= player->jumpEvery) {
        player->jumpEvery = fn_1_21D98(100);
        player->jumps = 0;
        player->jumped = 1;
    }
}

void fn_1_BC10(M701_GPLAYER *player) { }

void fn_1_BC14(M701_GPLAYER *player) { }

void fn_1_BC18(M701_GPLAYER *player) { }

void fn_1_BC1C(M701_GPLAYER *player) { }

void fn_1_BC20(M701_GPLAYER *player) { }

void fn_1_BC24(M701_GPLAYER *player)
{
    void **ctrl = player->ctrl;
    fn_1_0((M701_CTRL *)ctrl);
    M701_CALLPTMF1(player->state, player);
    MgActorPosGet(player->actor->actor, &player->pos);
}

void fn_1_BC8C(M701_GPLAYER *player, M701_EVMSG *msg)
{
    M701_WORLD *world = lbl_1_bss_8;
    switch (msg->p1) {
        case 1:
            Hu3DModelAttrReset(player->model, 1);
            MgPlayerSpawn(player->actor, &player->pos);
            break;
        case 3:
            MgPlayerAttrReset(player->actor, 1);
            break;
        case 4:
            MgPlayerAttrSet(player->actor, 1);
            break;
        case 6:
            M701_SETSTATE(player, lbl_1_data_68C);
            break;
        case 7:
            if (!world->players[player->playerNo].unk1A) {
                fn_1_C180(player, 3, 0, 1, 8.0f);
            }
            else {
                fn_1_C180(player, 2, 0, 1, 8.0f);
            }
            break;
    }
}

s32 lbl_1_bss_BC;
s32 lbl_1_bss_C0;

const HuVecF lbl_1_rodata_7AC = { 0.0f, 0.0f, 0.0f };
const HuVecF lbl_1_rodata_7B8 = { 0.0f, 0.0f, 0.0f };

/* Lines the players up for the results: the winners on the podium, the rest in a row. */
void fn_1_BDCC(M701_GPLAYER *player)
{
    M701_WORLD *world = lbl_1_bss_8;
    M701_WPLAYER *wp = &world->players[player->playerNo];
    s32 losers = 3 - world->winCount;
    HuVecF rot = lbl_1_rodata_7AC;
    HuVecF zero = lbl_1_rodata_7B8;
    if (wp->unk1A) {
        const HuVecF *at = &lbl_1_rodata_710[lbl_1_rodata_74C[world->winCount][lbl_1_bss_BC]];
        player->pos.x = at->x;
        player->pos.y = at->y;
        player->pos.z = at->z;
        lbl_1_bss_BC++;
    }
    else {
        player->pos.x = -90.0 * losers + 180.0 * lbl_1_bss_C0;
        player->pos.y = 210.0f;
        player->pos.z = -300.0f;
        lbl_1_bss_C0++;
    }
    MgPlayerDespawnSet(player->actor->actor);
    MgActorPosSetHit(player->actor, &player->pos);
    MgActorRotYSet(player->actor->actor, 0.0f);
    Hu3DModelPosSetV(player->model, &player->pos);
    Hu3DModelRotSetV(player->model, &rot);
    MgPlayerModeAttrReset(player->actor, 0x1F);
    MgPlayerAttrReset(player->actor, 0x304);
    Hu3DModelScaleSet(player->model, 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrReset(player->model, 1);
    player->actor->stunType = 0;
    player->actor->stunAngle = 0.0f;
    player->actor->stunTime = 0.0f;
    player->actor->actor->rotY = 0.0f;
    player->actor->actor->velY = 0.0f;
    player->actor->actor->terminalVelY = 0.0f;
    player->actor->actor->forceA = zero;
    player->actor->actor->forceB = zero;
    player->actor->actor->terminalVelY = 0.0f;
    fn_1_C180(player, 0, 1, 0, 0.0f);
    M701_SETSTATE(player, lbl_1_data_6B8);
}

/* Plays motion slot no: set it at once, or blend over the given frames. */
void fn_1_C180(M701_GPLAYER *player, s32 no, u8 mode, u8 once, float shift)
{
    if (player->motNo != no || mode) {
        s16 *mot = fn_1_C484(&player->mots, no);
        s16 motId = *mot;
        CharModelAttrSet(player->charNo, 0x40000002);
        if (mode == 1) {
            CharMotionSet(player->charNo, motId);
        }
        else {
            u32 attr;
            if (!once) {
                attr = 0x40000001;
            }
            else {
                attr = 0;
            }
            CharMotionShiftSet(player->charNo, motId, 0.0f, shift, attr);
        }
        CharMotionSpeedSet(player->charNo, 1.0f);
        player->motNo = no;
    }
}

static inline s16 *M701_VecEnd16(M701_VECTOR *vec)
{
    s16 **p = (s16 **)&vec->data;
    return *p + vec->size;
}

void fn_1_C26C(M701_GPLAYER *player, u32 dataNum)
{
    s16 motId = CharMotionCreate(player->charNo, dataNum);
    fn_1_C4FC(&player->mots, M701_VecEnd16(&player->mots), 1, &motId);
}

M701_VECTOR *fn_1_C2E0(M701_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M701_VecData(vec)) {
            M701_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1216C(vec);
        }
    }
    return vec;
}

M701_VECTOR *fn_1_C374(M701_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M701_VecData(vec)) {
            M701_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1216C(vec);
        }
    }
    return vec;
}

M701_VECTOR *fn_1_C400(M701_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M701_VecData(vec)) {
            M701_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1216C(vec);
        }
    }
    return vec;
}

s16 *fn_1_C484(M701_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M701_STDERR, "vector::at index out of range");
        fn_800F6464();
    }
    return (s16 *)vec->data + i;
}

void fn_1_C4FC(M701_VECTOR *vec, s16 *pos, u32 num, s16 *value)
{
    M701_VectorInsert(vec, pos, num, value, sizeof(s16), 0x7FFFFFFF);
}

s32 lbl_1_bss_A8;
float lbl_1_bss_AC;
s32 lbl_1_bss_B0;
s32 lbl_1_bss_B4;
s32 lbl_1_bss_B8;

void fn_1_C8AC(void)
{
    lbl_1_bss_A8 = fn_1_2680(30);
    lbl_1_bss_AC = 0.27240694f;
    lbl_1_bss_B0 = fn_1_2680(2);
    lbl_1_bss_B4 = fn_1_2658(3.5);
    lbl_1_bss_B8 = fn_1_2658(3.5);
}

void ***fn_1_C958(void ***slot, s16 del)
{
    if (slot) {
        M701_CtrlDelete(*slot);
        if (del > 0) {
            fn_1_1216C(slot);
        }
    }
    return slot;
}

void fn_1_C9DC(void);

#ifdef __MWERKS__
asm void fn_1_C9D4(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_BC8C
}

asm void fn_1_C9DC(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_B964
}
#else
void fn_1_C9D4(void) { }
void fn_1_C9DC(void) { }
#endif

void *lbl_1_data_6C4[9] = { NULL, NULL, fn_1_B964, fn_1_BC24, NULL, NULL, fn_1_C9DC, fn_1_C9D4, fn_1_BC8C };

/* ---- the camera (twelfth file) ---- */

extern void *lbl_1_data_794[];
M701_PTMF lbl_1_data_740 = { 0, -1, fn_1_CBDC };
M701_PTMF lbl_1_data_74C = { 0, -1, fn_1_CBD8 };
M701_PTMF lbl_1_data_758 = { 0, -1, fn_1_CBD8 };
M701_PTMF lbl_1_data_764 = { 0, -1, fn_1_CBD8 };
M701_PTMF lbl_1_data_770 = { 0, -1, fn_1_CC20 };
M701_PTMF lbl_1_data_77C = { 0, -1, fn_1_CCF4 };
M701_PTMF lbl_1_data_788 = { 0, -1, fn_1_CCF8 };

/* The game camera and the results camera. */
const M701_CAMQUAT lbl_1_rodata_808[2] = {
    { { 326.91626f, 895.228882f, 615.031555f }, { -0.300449222f, -0.114567287f, -0.0363791063f, 0.946193039f } },
    { { 13.27001f, 793.181885f, 736.445129f }, { -0.228643253f, 0.00939308293f, 0.00220621214f, 0.973462522f } },
};

M701_CAMOBJ *fn_1_C9E4(M701_CAMOBJ *obj)
{
    fn_1_1B4D0(&obj->listener, 6);
    fn_1_16C14(&obj->recv);
    obj->listener.vtbl = lbl_1_data_794;
    obj->recv.vtbl = lbl_1_data_794 + 4;
    fn_1_15D94(&obj->dbg);
    obj->unk84 = 0;
    obj->motModel = -1;
    M701_SETSTATE(obj, lbl_1_data_740);
    fn_1_16D1C(&obj->recv, 0);
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 1.0f, 8000.0f, 1.2f);
    Hu3DBGColorSet(0, 0, 0);
    fn_1_135D0(&obj->cam);
    fn_1_15630(&obj->cam, (M701_CAMQUAT *)&lbl_1_rodata_808[0]);
    fn_1_15630((M701_CAMERA *)&obj->dbg, (M701_CAMQUAT *)&lbl_1_rodata_808[0]);
    return obj;
}

M701_CAMOBJ *fn_1_CB14(M701_CAMOBJ *obj, s16 del)
{
    if (obj) {
        obj->listener.vtbl = lbl_1_data_794;
        obj->recv.vtbl = lbl_1_data_794 + 4;
        fn_1_16C30(&obj->recv, 0);
        fn_1_1B5AC(&obj->listener, 0);
        if (del > 0) {
            fn_1_1216C(obj);
        }
    }
    return obj;
}

void fn_1_CB94(M701_CAMOBJ *obj)
{
    M701_CALLPTMF1(obj->state, obj);
    fn_1_13788(&obj->cam, 1);
}

void fn_1_CBD8(M701_CAMOBJ *obj) { }

void fn_1_CBDC(M701_CAMOBJ *obj)
{
    M701_SETSTATE(obj, lbl_1_data_74C);
}

/* Waits for the opening camera motion to end, then takes its view over. */
void fn_1_CC20(M701_CAMOBJ *obj)
{
    if (Hu3DMotionEndCheck(obj->motModel)) {
        HU3D_CAMERA *cam = Hu3DCamera;
        obj->cam.pos = cam->pos;
        obj->cam.up = cam->up;
        obj->cam.target = cam->target;
        fn_1_CEF0(obj);
        M701_SETSTATE(obj, lbl_1_data_758);
    }
}

void fn_1_CCF4(M701_CAMOBJ *obj) { }

void fn_1_CCF8(M701_CAMOBJ *obj)
{
    fn_1_15630(&obj->cam, (M701_CAMQUAT *)&lbl_1_rodata_808[1]);
    M701_SETSTATE(obj, lbl_1_data_764);
}

void fn_1_CD6C(M701_CAMOBJ *obj, M701_EVMSG *msg)
{
    switch (msg->p1) {
        case 1: {
            HU3D_MOTIONID mot = Hu3DMotionCreate(HuDataSelHeapReadNum(0x500000, 0x10000000, 2));
            obj->motModel = Hu3DModelCameraCreate(mot, 1);
            Hu3DCameraMotionOn(obj->motModel, 1);
            Hu3DCameraMotionStart(obj->motModel, 1);
            Hu3DModelLayerSet(obj->motModel, 0);
            M701_SETSTATE(obj, lbl_1_data_770);
            break;
        }
        case 5:
            M701_SETSTATE(obj, lbl_1_data_77C);
            break;
        case 6:
            M701_SETSTATE(obj, lbl_1_data_788);
            break;
    }
}

void fn_1_CEEC(M701_CAMOBJ *obj) { }

void fn_1_CEF0(M701_CAMOBJ *obj)
{
    Hu3DModelKill(obj->motModel);
}

s32 lbl_1_bss_C8;
float lbl_1_bss_CC;

void fn_1_CF24(void)
{
    lbl_1_bss_C8 = fn_1_2680(30);
    lbl_1_bss_CC = 0.27240694f;
}

#ifdef __MWERKS__
asm void fn_1_CF6C(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_CD6C
}

asm void fn_1_CF74(void)
{
    nofralloc
    subi r3, r3, 0x10
    b fn_1_CB14
}
#else
void fn_1_CF6C(void) { }
void fn_1_CF74(void) { }
#endif

void *lbl_1_data_794[9] = { NULL, NULL, fn_1_CB14, fn_1_CB94, NULL, NULL, fn_1_CF74, fn_1_CF6C, fn_1_CD6C };

/* ---- the timer and the score display (thirteenth file) ---- */

extern void *lbl_1_data_7B8[];
extern void *lbl_1_data_7C8[];
s32 lbl_1_bss_D0;
float lbl_1_bss_D4;

ANIMDATA *fn_1_CF7C(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    return anim;
}

M701_TIMEROBJ *fn_1_CFC0(M701_TIMEROBJ *obj)
{
    u8 *base;
    fn_1_16C14(&obj->recv);
    base = obj->timer;
    if (base) {
        base -= 4;
    }
    lbl_1_bss_34 = (M701_TIMEROBJ *)base;
    obj->recv.vtbl = lbl_1_data_7C8;
    fn_1_239E0((M701_TIMER *)obj->timer, 0);
    obj->started = 0;
    fn_1_16D1C(&obj->recv, 0);
    return obj;
}

M701_TIMEROBJ *fn_1_D044(M701_TIMEROBJ *obj, s16 del)
{
    if (obj) {
        obj->recv.vtbl = lbl_1_data_7C8;
        fn_1_23A78((M701_TIMER *)obj->timer, -1);
        if (obj->timer) {
            lbl_1_bss_34 = NULL;
        }
        fn_1_16C30(&obj->recv, 0);
        if (del > 0) {
            fn_1_1216C(obj);
        }
    }
    return obj;
}

void fn_1_D0D0(M701_TIMEROBJ *obj) { }

static inline void M701_TimerStart(M701_TIMEROBJ *obj)
{
    fn_1_23ACC((M701_TIMER *)obj->timer, lbl_1_bss_D0, 0, 0);
    fn_1_23D54((M701_TIMER *)obj->timer);
    obj->started = 1;
}

void fn_1_D0D4(M701_TIMEROBJ *obj)
{
    M701_TimerStart(obj);
}

/* TRUE once the started timer has run out. */
u8 fn_1_D128(M701_TIMEROBJ *obj)
{
    u8 done = 0;
    if (fn_1_23DC0((M701_TIMER *)obj->timer) && obj->started) {
        done = 1;
    }
    return done;
}

void fn_1_D184(M701_TIMEROBJ *obj, M701_EVMSG *msg)
{
    switch (msg->p1) {
        case 2:
            break;
        case 3:
            M701_TimerStart(obj);
            fn_1_23C74((M701_TIMER *)obj->timer, 1);
            break;
        case 4:
            fn_1_23D28((M701_TIMER *)obj->timer);
            break;
        case 6:
            break;
    }
}

/* Where each player's score display sits. */
const float lbl_1_rodata_870[4][2] = { { 0.0f, 0.0f }, { 576.0f, 0.0f }, { 0.0f, 480.0f }, { 576.0f, 480.0f } };


M701_SCORE *fn_1_D224(M701_SCORE *score)
{
    ANIMDATA *lit[5];
    ANIMDATA *dark[5];
    s32 i;
    s32 j;
    s32 k;
    u8 *base;

    fn_1_16C14(&score->recv);
    base = (u8 *)score->ent;
    if (base) {
        base -= 4;
    }
    lbl_1_bss_30 = (M701_SCORE *)base;
    score->recv.vtbl = lbl_1_data_7B8;
    __construct_array(score->ent, (void *)fn_1_D748, (void *)fn_1_D6C4, sizeof(M701_SCOREENT), 4);
    fn_1_16D1C(&score->recv, 0);
    lit[0] = fn_1_CF7C(0x500027);
    lit[1] = fn_1_CF7C(0x500029);
    lit[2] = fn_1_CF7C(0x50002B);
    lit[3] = fn_1_CF7C(0x50002D);
    lit[4] = fn_1_CF7C(0x50002F);
    dark[0] = fn_1_CF7C(0x500026);
    dark[1] = fn_1_CF7C(0x500028);
    dark[2] = fn_1_CF7C(0x50002A);
    dark[3] = fn_1_CF7C(0x50002C);
    dark[4] = fn_1_CF7C(0x50002E);
    for (i = 0; i < 4; i++) {
        M701_SCOREENT *ent = &score->ent[i];
        s16 grp;
        ent->x = lbl_1_rodata_870[i][0];
        ent->y = lbl_1_rodata_870[i][1];
        grp = ent->grp = HuSprGrpCreate(11);
        for (j = 0; j < 5; j++) {
            HuSprGrpMemberSet(grp, j + 1, HuSprCreate(dark[j], 3, 0));
            HuSprScaleSet(grp, j + 1, 0.5f, 0.5f);
            HuSprPosSet(grp, j + 1, 25.0f * (0.5f + j), 0.0f);
        }
        for (k = 0; k < 5; k++) {
            HuSprGrpMemberSet(grp, k + 6, HuSprCreate(lit[k], 1, 0));
            HuSprScaleSet(grp, k + 6, 0.5f, 0.5f);
            HuSprPosSet(grp, k + 6, 25.0f * (0.5f + k), 0.0f);
        }
        for (j = 0; j < 11; j++) {
            HuSprAttrSet(grp, j, 1);
            HuSprAttrSet(grp, j, 4);
        }
    }
    return score;
}

static inline void M701_BoxDelete(M701_SCOREBOX *box)
{
    if (box) {
        ((void *(*)(void *, s16))(*(void ***)box)[2])(box, 1);
    }
}

M701_SCOREENT *fn_1_D6C4(M701_SCOREENT *ent, s16 del)
{
    if (ent) {
        if (ent) {
            M701_BoxDelete(ent->box);
        }
        if (del > 0) {
            fn_1_1216C(ent);
        }
    }
    return ent;
}

M701_SCOREENT *fn_1_D748(M701_SCOREENT *ent)
{
    ent->box = NULL;
    return ent;
}

M701_SCORE *fn_1_D754(M701_SCORE *score, s16 del)
{
    s32 i;
    if (score) {
        score->recv.vtbl = lbl_1_data_7B8;
        for (i = 0; i < 4; i++) {
            M701_SCOREENT *ent = &score->ent[i];
            HuSprGrpKill(ent->grp);
        }
        __destroy_arr(score->ent, (void *)fn_1_D6C4, sizeof(M701_SCOREENT), 4);
        if (score->ent) {
            lbl_1_bss_30 = NULL;
        }
        fn_1_16C30(&score->recv, 0);
        if (del > 0) {
            fn_1_1216C(score);
        }
    }
    return score;
}

/* Puts up a player's score box with their character. */
void fn_1_D824(M701_SCORE *score, s32 playerNo, s32 charNo)
{
    M701_SCOREENT *ent = &score->ent[playerNo];
    M701_SCOREENT *slot = ent;
    M701_SCOREBOX *box = fn_1_1206C(0x2C);
    if (box) {
        box = fn_1_229D0(box, 0x7D, 0x30, charNo);
    }
    if (slot->box != box) {
        M701_BoxDelete(slot->box);
        slot->box = box;
    }
    fn_1_231B8(slot->box, playerNo);
    fn_1_231F8(slot->box, 0.0f);
    fn_1_22E00(slot->box, ent->x, ent->y);
    ent->playerNo = playerNo;
    ent->charNo = charNo;
    ent->unk10 = 0;
    HuSprPosSet(ent->grp, 0, -42.0f, 0.0f);
    HuSprAttrSet(ent->grp, 0, 4);
    {
        M701_SCOREBOX *a = slot->box;
        M701_SCOREBOX *b = slot->box;
        HuSprGrpPosSet(ent->grp, fn_1_22C6C(b), fn_1_22C64(a));
    }
}

void fn_1_D990(M701_SCORE *score)
{
    fn_1_DAD0(score);
}

void fn_1_D9B8(M701_SCORE *score, M701_EVMSG *msg)
{
    s32 i;
    s32 j;
    switch (msg->p1) {
        case 2:
            break;
        case 3:
            for (i = 0; i < 4; i++) {
                for (j = 0; j < 6; j++) {
                    fn_1_DA44(score, i, j);
                }
            }
            break;
    }
}

/* Lights a player's note sprite (member no) and shows their score box. */
void fn_1_DA44(M701_SCORE *score, s32 playerNo, s32 no)
{
    M701_SCOREENT *ent = &score->ent[playerNo];
    fn_1_231F8(ent->box, 1.0f);
    HuSprAttrReset(ent->grp, no, 1);
    HuSprAttrReset(ent->grp, no, 4);
}

void fn_1_DAD0(M701_SCORE *score) { }

void *fn_1_DAD4(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_34 = NULL;
        if (del > 0) {
            fn_1_1216C(obj);
        }
    }
    return obj;
}

void *fn_1_DB30(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_30 = NULL;
        if (del > 0) {
            fn_1_1216C(obj);
        }
    }
    return obj;
}

void fn_1_DB8C(void)
{
    lbl_1_bss_D0 = fn_1_2680(30);
    lbl_1_bss_D4 = 0.27240694f;
}

M701_SCOREBOX **fn_1_DBD4(M701_SCOREBOX **slot, s16 del)
{
    if (slot) {
        M701_BoxDelete(*slot);
        if (del > 0) {
            fn_1_1216C(slot);
        }
    }
    return slot;
}

void *lbl_1_data_7B8[4] = { NULL, NULL, fn_1_D754, fn_1_D9B8 };
void *lbl_1_data_7C8[4] = { NULL, NULL, fn_1_D044, fn_1_D184 };
