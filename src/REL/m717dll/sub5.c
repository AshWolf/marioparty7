#include "REL/m717dll.h"

/* The host, who walks on at the start, holds up a sign of how many darts are left and
   cheers or sulks at the end; and the sparkle trail behind a flying dart. */

/* Model of each sign the host holds up (an index into the game's models). */
const s16 lbl_1_rodata_12F8[9] = { 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F };
/* The host's walk on at the start. */
const M717_ACTION lbl_1_rodata_130C[14] = {
    { 3, -1, 0.0f, 30, 0 },
    { 1, 0, 0.0f, 0, 1 },
    { 2, -1, 180.0f, 0, 1 },
    { 4, -1, 0.0f, 0, 0 },
    { 3, -1, 0.0f, 15, 0 },
    { 8, -1, 0.0f, 0, 0 },
    { 0, 1, 0.0f, 0, 2 },
    { 0, 2, 0.0f, 0, 2 },
    { 0, 3, 0.0f, 0, 2 },
    { 0, 4, 0.0f, 0, 2 },
    { 0, 5, 0.0f, 0, 2 },
    { 2, -1, 0.0f, 0, 1 },
    { 5, -1, 0.0f, 30, -1 },
    { 6, -1, 0.0f, 4, -1 },
};

char lbl_1_data_6C0[] = "m717-null24";
char lbl_1_data_6CC[] = "m717-null30";
char lbl_1_data_6D8[] = "m717-null31";
char lbl_1_data_6E4[] = "m717-null4";
/* Stage objects that mark the host's spots. */
char *lbl_1_data_6F0[6] = { NULL, NULL, lbl_1_data_6C0, lbl_1_data_6CC, lbl_1_data_6D8, lbl_1_data_6E4 };
/* The host's spots; those with an object above are read from the stage. */
HuVecF lbl_1_data_708[6] = {
    { 0.0f, 0.0f, 1550.0f },
    { 0.0f, 0.0f, 1200.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
M717_PTMF lbl_1_data_750 = { 0, -1, fn_1_1015C };
char lbl_1_data_75C[] = "itemhook_R";
M717_PTMF lbl_1_data_768 = { 0, -1, fn_1_F3D0 };
M717_PTMF lbl_1_data_774 = { 0, -1, fn_1_F788 };
M717_PTMF lbl_1_data_780 = { 0, -1, fn_1_FB40 };
M717_PTMF lbl_1_data_78C = { 0, -1, fn_1_FD00 };
M717_PTMF lbl_1_data_798 = { 0, -1, fn_1_FD28 };
M717_PTMF lbl_1_data_7A4 = { 0, -1, fn_1_FDA0 };
M717_PTMF lbl_1_data_7B0 = { 0, -1, fn_1_FE70 };
M717_PTMF lbl_1_data_7BC = { 0, -1, fn_1_FFA8 };
M717_PTMF lbl_1_data_7C8 = { 0, -1, fn_1_100E4 };
M717_PTMF lbl_1_data_7D4 = { 0, -1, fn_1_10494 };
M717_PTMF lbl_1_data_7E0 = { 0, -1, fn_1_108C8 };
M717_VTBL lbl_1_data_7EC = { NULL, NULL, { fn_1_10114 } };
M717_VTBL lbl_1_data_7F8 = { NULL, NULL, { fn_1_10F94 } };

static inline void M717_HostStateSet(M717_OBJ34 *this, M717_PTMF state)
{
    this->state = state;
}

static inline s16 M717_GameMdlGet(M717_GAME *game, s32 no)
{
    return game->base.obj->mdlId[no];
}

static inline s32 M717_GameMode(M717_GAME *game)
{
    return game->mode;
}

static inline s16 M717_TurnNo(M717_GAME *game)
{
    return game->turnNo;
}

static inline s32 M717_BoardPullNum(M717_BOARD *board)
{
    return board->w.pullNum;
}

static inline float M717_Fabs(float x)
{
    return fabs(x);
}

M717_OBJ34 *fn_1_E878(M717_OBJ34 *this, s32 mdl, s16 *motId)
{
    s32 i;

    fn_1_31C(&this->base, 0x67, 0, 0);
    this->base.vtbl = &lbl_1_data_7EC;
    memset(&this->w, 0, sizeof(M717_HOSTWORK));
    this->w.mdl = mdl;
    for (i = 0; i < 7; i++) {
        this->w.motId[i] = (s16)(s32)motId[i];
    }
    this->w.curMot = 7;
    fn_1_E998(this);
    return this;
}

M717_OBJ34 *fn_1_E934(M717_OBJ34 *this, s16 del)
{
    if (this) {
        this->base.vtbl = &lbl_1_data_7EC;
        fn_1_3D4(&this->base, 0);
        if (del > 0) {
            fn_1_3E84(this);
        }
    }
    return this;
}

/* Shows the host and reads the spots from the stage. */
void fn_1_E998(M717_OBJ34 *this)
{
    HuVecF pos;
    s16 stageMdl;
    s32 i;

    Hu3DModelAttrReset(this->w.mdl, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(this->w.mdl, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(this->w.mdl, 0);
    Hu3DModelShadowSet(this->w.mdl);
    Hu3DModelPosGet(this->w.mdl, &pos);
    this->w.pos.x = pos.x;
    this->w.pos.y = pos.y;
    this->w.pos.z = pos.z;
    this->w.itemMdl = -1;
    this->w.script.itemNo = -1;
    stageMdl = M717_GameMdlGet(lbl_1_bss_0.game, 1);
    for (i = 0; i < 6; i++) {
        if (lbl_1_data_6F0[i]) {
            Hu3DModelObjPosGet(stageMdl, lbl_1_data_6F0[i], &pos);
            lbl_1_data_708[i].x = pos.x;
            lbl_1_data_708[i].y = pos.y;
            lbl_1_data_708[i].z = pos.z;
        }
    }
    M717_HostStateSet(this, lbl_1_data_750);
}

static inline void M717_HostMotSet(M717_OBJ34 *this, u32 mot, u8 forceF, u8 noLoopF, float shift, u32 attr)
{
    if (this->w.curMot != mot || forceF) {
        Hu3DModelAttrSet(this->w.mdl, HU3D_MOTATTR_PAUSE);
        Hu3DMotionShiftSet(this->w.mdl, mot, 0.0f, shift, attr | (!noLoopF ? HU3D_MOTATTR_LOOP : 0));
        this->w.curMot = mot;
    }
}

void fn_1_EB1C(M717_OBJ34 *this, u32 mot, u8 forceF, u8 noLoopF, float shift, u32 attr)
{
    M717_HostMotSet(this, mot, forceF, noLoopF, shift, attr);
}

/* Walks toward target at speed; returns 1 once within radius. */
u8 fn_1_EBD8(M717_OBJ34 *this, HuVecF *target, float speed, float radius)
{
    HuVecF norm;
    HuVecF pos;
    HuVecF dir;
    float dist;
    float angle;
    float step;
    float limit = 0.001 + radius * radius;

    pos.x = this->w.pos.x;
    pos.y = this->w.pos.y;
    pos.z = this->w.pos.z;
    PSVECSubtract(target, &pos, &dir);
    dist = PSVECMag(&dir);
    if (dist < limit) {
        return 1;
    }
    PSVECNormalize(&dir, &norm);
    dir.y = 0.0f;
    fn_1_2D88(&dir, &dir);
    if (dir.z > 1.0f) {
        dir.z = 1.0f;
    } else if (dir.z < -1.0f) {
        dir.z = -1.0f;
    }
    angle = acos(dir.z);
    if (dir.x < 0.0f) {
        angle = -angle;
    }
    angle = (180.0f * angle) / 3.141592653589793;
    step = speed * (dist / speed);
    if (step > speed) {
        step = speed;
    }
    pos.x += norm.x * step;
    pos.y += norm.y * step;
    pos.z += norm.z * step;
    Hu3DModelPosSetV(this->w.mdl, &pos);
    fn_1_EE6C(this, angle, 0.2f);
    this->w.pos.x = pos.x;
    this->w.pos.y = pos.y;
    this->w.pos.z = pos.z;
    return 0;
}

/* Turns a part of the way toward angle. */
void fn_1_EE6C(M717_OBJ34 *this, float angle, float rate)
{
    float turn = angle - this->w.rotY;
    float absTurn = M717_Fabs(turn);

    if (absTurn > 180.0f) {
        absTurn = 360.0f - absTurn;
        if (turn > 0.0f) {
            absTurn *= -1.0f;
        }
        turn = absTurn;
    }
    turn *= rate;
    this->w.rotY += turn;
    fn_1_2F38(&this->w.rotY);
    Hu3DModelRotSet(this->w.mdl, 0.0f, this->w.rotY, 0.0f);
}

/* Holds up sign itemNo, dropping the one held. */
static inline void M717_HostItemSet(M717_OBJ34 *this, s32 itemNo)
{
    s16 itemMdl = this->w.itemMdl;

    if (itemNo != this->w.script.itemNo) {
        if (itemMdl != -1) {
            Hu3DModelHookReset(this->w.mdl);
            Hu3DModelAttrSet(itemMdl, HU3D_ATTR_DISPOFF);
            this->w.itemMdl = -1;
            this->w.script.itemNo = -1;
        }
        itemMdl = M717_GameMdlGet(lbl_1_bss_0.game, lbl_1_rodata_12F8[itemNo]);
        Hu3DModelAttrReset(itemMdl, HU3D_ATTR_DISPOFF);
        Hu3DModelHookSet(this->w.mdl, lbl_1_data_75C, itemMdl);
        this->w.itemMdl = itemMdl;
        this->w.script.itemNo = itemNo;
    }
}

void fn_1_EF80(M717_OBJ34 *this, s32 itemNo)
{
    M717_HostItemSet(this, itemNo);
}

/* Puts the sign away in a puff of smoke. */
static inline void M717_HostItemDrop(M717_OBJ34 *this)
{
    HuVecF pos;
    s16 itemMdl = this->w.itemMdl;

    if (itemMdl != -1) {
        Hu3DModelHookReset(this->w.mdl);
        Hu3DModelAttrSet(itemMdl, HU3D_ATTR_DISPOFF);
        this->w.itemMdl = -1;
        this->w.script.itemNo = -1;
    }
    Hu3DModelObjPosGet(this->w.mdl, lbl_1_data_75C, &pos);
    pos.z += 120.0f;
    pos.y += 60.0f;
    CharEffectSmokeCreateScale(1, &pos, 1.0f);
}

void fn_1_F054(M717_OBJ34 *this)
{
    M717_HostItemDrop(this);
}

static inline void M717_HostScriptReset(M717_OBJ34 *this)
{
    memset(&this->w.script, 0, sizeof(M717_HOSTSCRIPT));
}

void fn_1_F114(M717_OBJ34 *this)
{
    M717_HostScriptReset(this);
}

static inline u8 M717_HostScriptRun(M717_OBJ34 *this, const M717_ACTION *list, s32 num)
{
    M717_PTMF func[9] = { { 0 } };
    s32 step;
    const M717_ACTION *act;

    func[0] = lbl_1_data_768;
    func[1] = lbl_1_data_774;
    func[2] = lbl_1_data_780;
    func[3] = lbl_1_data_78C;
    func[4] = lbl_1_data_798;
    func[5] = lbl_1_data_7A4;
    func[6] = lbl_1_data_7B0;
    func[7] = lbl_1_data_7BC;
    func[8] = lbl_1_data_7C8;
    step = this->w.script.step;
    act = &list[step];
    if (step >= num) {
        return 1;
    }
    this->w.script.stepFunc = func[act->type];
    if (((u8 (*)(M717_OBJ34 *, const M717_ACTION *))this->w.script.stepFunc.func)(
            (M717_OBJ34 *)((u8 *)this + this->w.script.stepFunc.thisOfs), act)
        == 1) {
        this->w.script.stepTime = 0;
        step++;
    }
    this->w.script.step = step;
    if (act->motNo != -1) {
        M717_HostMotSet(this, this->w.motId[act->motNo], 0, 0, 4.0f, 0);
    }
    if (step >= num) {
        return 1;
    }
    return 0;
}

u8 fn_1_F148(M717_OBJ34 *this, const M717_ACTION *list, s32 num)
{
    M717_PTMF func[9] = { { 0 } };
    s32 step;
    const M717_ACTION *act;

    func[0] = lbl_1_data_768;
    func[1] = lbl_1_data_774;
    func[2] = lbl_1_data_780;
    func[3] = lbl_1_data_78C;
    func[4] = lbl_1_data_798;
    func[5] = lbl_1_data_7A4;
    func[6] = lbl_1_data_7B0;
    func[7] = lbl_1_data_7BC;
    func[8] = lbl_1_data_7C8;
    step = this->w.script.step;
    act = &list[step];
    if (step >= num) {
        return 1;
    }
    this->w.script.stepFunc = func[act->type];
    if (((u8 (*)(M717_OBJ34 *, const M717_ACTION *))this->w.script.stepFunc.func)(
            (M717_OBJ34 *)((u8 *)this + this->w.script.stepFunc.thisOfs), act)
        == 1) {
        this->w.script.stepTime = 0;
        step++;
    }
    this->w.script.step = step;
    if (act->motNo != -1) {
        M717_HostMotSet(this, this->w.motId[act->motNo], 0, 0, 4.0f, 0);
    }
    if (step >= num) {
        return 1;
    }
    return 0;
}

static inline u8 M717_HostWalk(M717_OBJ34 *this, HuVecF *target, float speed, float radius)
{
    HuVecF dir;
    HuVecF pos;
    HuVecF norm;
    float dist;
    float angle;
    float step;
    float turn;
    float absTurn;
    float limit = 0.001 + radius * radius;

    pos.x = this->w.pos.x;
    pos.y = this->w.pos.y;
    pos.z = this->w.pos.z;
    PSVECSubtract(target, &pos, &dir);
    dist = PSVECMag(&dir);
    if (dist < limit) {
        return 1;
    }
    PSVECNormalize(&dir, &norm);
    dir.y = 0.0f;
    fn_1_2D88(&dir, &dir);
    if (dir.z > 1.0f) {
        dir.z = 1.0f;
    } else if (dir.z < -1.0f) {
        dir.z = -1.0f;
    }
    angle = acos(dir.z);
    if (dir.x < 0.0f) {
        angle = -angle;
    }
    angle = (180.0f * angle) / 3.141592653589793;
    step = speed * (dist / speed);
    if (step > speed) {
        step = speed;
    }
    pos.x += norm.x * step;
    pos.y += norm.y * step;
    pos.z += norm.z * step;
    Hu3DModelPosSetV(this->w.mdl, &pos);
    turn = angle - this->w.rotY;
    absTurn = M717_Fabs(turn);
    if (absTurn > 180.0f) {
        absTurn = 360.0f - absTurn;
        if (turn > 0.0f) {
            absTurn *= -1.0f;
        }
        turn = absTurn;
    }
    turn *= 0.2f;
    this->w.rotY += turn;
    fn_1_2F38(&this->w.rotY);
    Hu3DModelRotSet(this->w.mdl, 0.0f, this->w.rotY, 0.0f);
    this->w.pos.x = pos.x;
    this->w.pos.y = pos.y;
    this->w.pos.z = pos.z;
    return 0;
}

/* Script step 0: walk to a spot. */
u8 fn_1_F3D0(M717_OBJ34 *this, const M717_ACTION *act)
{
    return M717_HostWalk(this, &lbl_1_data_708[act->spot], 10.0f, 1.0f);
}

/* Script step 1: walk slowly to a spot. */
u8 fn_1_F788(M717_OBJ34 *this, const M717_ACTION *act)
{
    return M717_HostWalk(this, &lbl_1_data_708[act->spot], 3.0f, 1.0f);
}

/* Script step 2: turn to an angle. */
u8 fn_1_FB40(M717_OBJ34 *this, const M717_ACTION *act)
{
    float speed = 3.0f;
    float rotY = this->w.rotY;
    float diff = act->angle - rotY;
    float absDiff = M717_Fabs(diff);
    u8 doneF = 0;

    if (absDiff > 180.0f) {
        absDiff = 360.0f - absDiff;
        if (diff > 0.0f) {
            absDiff *= -1.0f;
        }
        diff = absDiff;
    }
    if (diff > 0.0f) {
        if ((diff -= speed) < 0.0f) {
            rotY = act->angle;
            doneF = 1;
        } else {
            rotY += speed;
        }
    } else {
        if ((diff += speed) > 0.0f) {
            rotY = act->angle;
            doneF = 1;
        } else {
            rotY -= speed;
        }
    }
    fn_1_2F38(&rotY);
    Hu3DModelRotSet(this->w.mdl, 0.0f, rotY, 0.0f);
    this->w.rotY = rotY;
    return doneF;
}

/* Script step 3: wait. */
u8 fn_1_FD00(M717_OBJ34 *this, const M717_ACTION *act)
{
    if (++this->w.script.stepTime >= act->time) {
        return 1;
    }
    return 0;
}

/* Script step 4: open the door. */
u8 fn_1_FD28(M717_OBJ34 *this, const M717_ACTION *act)
{
    s16 mdl = M717_GameMdlGet(lbl_1_bss_0.game, 6);

    Hu3DModelAttrReset(mdl, HU3D_MOTATTR_PAUSE);
    HuAudFXPlay(0x57F);
    return 1;
}

/* Script step 5: bow. */
u8 fn_1_FDA0(M717_OBJ34 *this, const M717_ACTION *act)
{
    if (this->w.script.stepTime == 0) {
        Hu3DModelAttrReset(this->w.mdl, HU3D_MOTATTR_LOOP);
        M717_HostMotSet(this, this->w.motId[5], 1, 1, 4.0f, HU3D_MOTATTR_REV);
    }
    if (++this->w.script.stepTime >= act->time) {
        return 1;
    }
    return 0;
}

/* Script step 6: hold up a sign. */
u8 fn_1_FE70(M717_OBJ34 *this, const M717_ACTION *act)
{
    HuVecF pos;

    M717_HostItemSet(this, act->time);
    Hu3DModelObjPosGet(this->w.mdl, lbl_1_data_75C, &pos);
    pos.z += 120.0f;
    pos.y += 60.0f;
    CharEffectSmokeCreateScale(1, &pos, 1.0f);
    return 1;
}

/* Script step 7: once the bow is done, hold up the first player's sign. */
u8 fn_1_FFA8(M717_OBJ34 *this, const M717_ACTION *act)
{
    s16 itemNo;

    if (Hu3DMotionEndCheck(this->w.mdl)) {
        itemNo = M717_TurnNo(lbl_1_bss_0.game) + 5;
        M717_HostItemSet(this, itemNo);
        Hu3DModelAttrReset(this->w.mdl, HU3D_MOTATTR_REV);
        Hu3DModelAttrReset(this->w.mdl, HU3D_MOTATTR_PAUSE);
        HuAudFXPlay(0x582);
        return 1;
    }
    return 0;
}

static inline void M717_DoneSet(u16 bit)
{
    M717_GAME *game = lbl_1_bss_0.game;

    game->doneMask |= bit;
}

/* Script step 8: report that the host is in place. */
u8 fn_1_100E4(M717_OBJ34 *this, const M717_ACTION *act)
{
    M717_DoneSet(0x10);
    return 1;
}

void fn_1_10114(M717_OBJ34 *this)
{
    if (fn_1_11828(&this->state)) {
        ((void (*)(M717_OBJ34 *))this->state.func)((M717_OBJ34 *)((u8 *)this + this->state.thisOfs));
    }
}

/* The intro: walk on. */
void fn_1_1015C(M717_OBJ34 *this)
{
    switch (MgSeqModeGet()) {
        case 2:
            switch (this->w.mode) {
                case 0:
                    M717_HostScriptReset(this);
                    this->w.mode++;
                    break;
                case 1:
                    if (M717_HostScriptRun(this, lbl_1_rodata_130C, 14)) {
                        this->w.mode++;
                    }
                    break;
            }
            break;
        case 5:
            this->w.mode = 0;
            M717_HostStateSet(this, lbl_1_data_7D4);
            break;
    }
}

/* The game: holds up the number of darts left; pad 4 can try the motions. */
void fn_1_10494(M717_OBJ34 *this)
{
    s16 mdl = this->w.mdl;
    s16 motNo;
    s32 itemNo;

    switch (this->w.mode) {
        case 0:
            if (M717_GameMode(lbl_1_bss_0.game) == 3) {
                Hu3DMotionTimeSet(mdl, 0.0f);
                Hu3DModelAttrSet(mdl, HU3D_MOTATTR_REV);
                Hu3DModelAttrReset(mdl, HU3D_MOTATTR_PAUSE);
                this->w.mode++;
            }
            break;
        case 1:
            if (Hu3DMotionEndCheck(mdl)) {
                itemNo = 4 - M717_BoardPullNum(lbl_1_bss_0.board);
                if (itemNo >= 0) {
                    M717_HostItemSet(this, itemNo);
                    Hu3DModelAttrReset(mdl, HU3D_MOTATTR_REV);
                    Hu3DModelAttrReset(mdl, HU3D_MOTATTR_PAUSE);
                    HuAudFXPlay(0x582);
                    this->w.mode++;
                } else {
                    this->w.mode = 3;
                }
            }
            break;
        case 2:
            itemNo = 4 - M717_BoardPullNum(lbl_1_bss_0.board);
            if (itemNo >= 0) {
                if (this->w.script.itemNo != itemNo) {
                    Hu3DModelAttrSet(mdl, HU3D_MOTATTR_REV);
                    Hu3DModelAttrReset(mdl, HU3D_MOTATTR_PAUSE);
                    this->w.mode = 1;
                }
            } else {
                Hu3DModelAttrSet(mdl, HU3D_MOTATTR_REV);
                Hu3DModelAttrReset(mdl, HU3D_MOTATTR_PAUSE);
                this->w.mode++;
            }
            break;
        case 3:
            if (M717_GameMode(lbl_1_bss_0.game) == 5) {
                if (M717_TurnNo(lbl_1_bss_0.game) >= 4) {
                    this->w.mode++;
                } else {
                    this->w.mode = 0;
                }
            }
            break;
    }
    motNo = this->w.debugMot;
    motNo = ((HuPadBtnDown[3] & PAD_BUTTON_LEFT) ? 6 : 0) + motNo + ((HuPadBtnDown[3] & PAD_BUTTON_RIGHT) ? 1 : 0);
    motNo = motNo % 7;
    if (motNo != this->w.debugMot) {
        M717_HostMotSet(this, this->w.motId[motNo], 1, 0, 4.0f, 0);
        this->w.debugMot = motNo;
    }
    if (MgSeqModeGet() == 6) {
        this->w.mode = 0;
        M717_HostStateSet(this, lbl_1_data_7E0);
    }
}

static inline u8 M717_GameWinF(s32 no)
{
    M717_GAME *game = lbl_1_bss_0.game;

    return game->winF[no];
}

/* The end: puts the sign away, then cheers if anyone won or sulks on a draw. */
void fn_1_108C8(M717_OBJ34 *this)
{
    s32 frameNo = MgSeqFrameNoGet();
    s32 i;
    u8 drawF;

    switch (MgSeqModeGet()) {
        case 6:
        case 7:
            switch (this->w.mode) {
                case 0:
                    M717_HostItemDrop(this);
                    M717_HostMotSet(this, this->w.motId[0], 1, 0, 4.0f, 0);
                    this->w.mode++;
                    break;
            }
            break;
        case 8:
            if (frameNo == 0) {
                drawF = TRUE;
                for (i = 0; i < 4; i++) {
                    if (M717_GameWinF(i)) {
                        drawF = FALSE;
                        break;
                    }
                }
                if (!drawF) {
                    M717_HostMotSet(this, this->w.motId[3], 1, 1, 4.0f, 0);
                } else {
                    M717_HostMotSet(this, this->w.motId[4], 1, 1, 4.0f, 0);
                }
            }
            break;
    }
}

void fn_1_10B14(void)
{
}

M717_OBJ2C *fn_1_10B18(M717_OBJ2C *this)
{
    fn_1_31C(&this->base, 0x69, 0, 0);
    this->base.vtbl = &lbl_1_data_7F8;
    memset(&this->w, 0, sizeof(M717_TRAILWORK));
    fn_1_10C20(this);
    return this;
}

M717_OBJ2C *fn_1_10B7C(M717_OBJ2C *this, s16 del)
{
    s32 i;

    if (this) {
        this->base.vtbl = &lbl_1_data_7F8;
        for (i = 0; i < 2; i++) {
            this->w.set[i].particle->work = NULL;
            Hu3DModelKill(this->w.set[i].mdl);
        }
        fn_1_3D4(&this->base, 0);
        if (del > 0) {
            fn_1_3E84(this);
        }
    }
    return this;
}

static inline ANIMDATA *M717_GameAnim(M717_GAME *game)
{
    return game->anim[0];
}

/* Makes the two particle sets: one added on, one blended. */
void fn_1_10C20(M717_OBJ2C *this)
{
    HU3D_PARTICLE *particle;
    s32 i;
    s16 mdl;

    this->w.anim = M717_GameAnim(lbl_1_bss_0.game);
    for (i = 0; i < 2; i++) {
        mdl = Hu3DParticleCreate(this->w.anim, 0x400);
        particle = Hu3DData[mdl].hookData;
        particle->work = this;
        Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelLayerSet(mdl, 5);
        Hu3DModelCameraSet(mdl, 1);
        Hu3DParticleScaleSet(mdl, 0.0f);
        Hu3DParticleTPLvlSet(mdl, 0.0f);
        switch (i) {
            case 0:
                Hu3DParticleBlendModeSet(mdl, 1);
                Hu3DParticleHookSet(mdl, fn_1_10F98);
                break;
            case 1:
                Hu3DParticleBlendModeSet(mdl, 0);
                Hu3DParticleHookSet(mdl, fn_1_113E0);
                break;
        }
        this->w.set[i].mdl = mdl;
        this->w.set[i].particle = particle;
    }
}

/* Colour of each sparkle: from, to, and how fast it changes. */
typedef struct M717_SPARKCOLOR_s {
    GXColor from; // 0x0
    GXColor to; // 0x4
    float rate; // 0x8
} M717_SPARKCOLOR;

const M717_SPARKCOLOR lbl_1_rodata_14D8[6] = {
    { { 0xFF, 0x00, 0x00, 0xFF }, { 0xFF, 0x00, 0x00, 0xFF }, 0.02f },
    { { 0x00, 0xFF, 0x00, 0xFF }, { 0x00, 0xFF, 0x00, 0xFF }, 0.02f },
    { { 0x00, 0x00, 0xFF, 0xFF }, { 0x00, 0x00, 0xFF, 0xFF }, 0.02f },
    { { 0xFF, 0x80, 0x80, 0x80 }, { 0xFF, 0x00, 0x00, 0x80 }, 0.01f },
    { { 0x80, 0xFF, 0x80, 0x80 }, { 0x00, 0xFF, 0x00, 0x80 }, 0.01f },
    { { 0x80, 0x80, 0xFF, 0x80 }, { 0x00, 0x00, 0xFF, 0x80 }, 0.01f },
};

/* Lets off one sparkle of each set at pos. */
void fn_1_10D84(M717_OBJ2C *this, HuVecF pos, HuVecF vel, float size)
{
    float scale[2] = { 1.0f, 0.5f };
    s32 i;
    HU3D_PARTICLE_DATA *data;
    s16 next;
    s32 n;
    float s;

    for (i = 0; i < 2; i++) {
        data = this->w.set[i].particle->data;
        next = this->w.set[i].next;
        for (n = next; n > 0; n--) {
            data++;
        }
        s = size * scale[i];
        data->pos.x = pos.x;
        data->pos.y = pos.y;
        data->pos.z = pos.z;
        data->vel.x = vel.x;
        data->vel.y = vel.y;
        data->vel.z = vel.z;
        data->scale = 0.8f * s + (1.2f * s - 0.8f * s) * frandf();
        data->time = i * 3 + frand() % 3;
        data->parManId = 0;
        data->color.r = lbl_1_rodata_14D8[data->time].from.r;
        data->color.g = lbl_1_rodata_14D8[data->time].from.g;
        data->color.b = lbl_1_rodata_14D8[data->time].from.b;
        data->color.a = lbl_1_rodata_14D8[data->time].from.a;
        data->speedDecay = pos.x;
        data->scaleBase = data->scale;
        next = (next + 1) & 0x3FF;
        this->w.set[i].next = next;
    }
}

void fn_1_10F94(M717_OBJ2C *this)
{
}

/* Moves the sparkles, fades their colour toward the other end of the range and out. */
void fn_1_10F98(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;
    HU3D_PARTICLE_DATA *p;
    s16 c;

    if (particle->count == 0) {
        for (p = particle->data; p != end; p++) {
            p->scale = 0.0f;
        }
    }
    for (data = particle->data; data != end; data++) {
        if (data->scale <= 0.0f) {
            continue;
        }
        data->vel.x *= 0.95f;
        data->vel.y *= 0.95f;
        data->vel.z *= 0.95f;
        PSVECAdd(&data->vel, &data->pos, &data->pos);
        c = data->color.r + lbl_1_rodata_14D8[data->time].rate * (lbl_1_rodata_14D8[data->time].to.r - lbl_1_rodata_14D8[data->time].from.r);
        if (c < 0) {
            c = 0;
        } else if (c > 255) {
            c = 255;
        }
        data->color.r = c;
        c = data->color.g + lbl_1_rodata_14D8[data->time].rate * (lbl_1_rodata_14D8[data->time].to.g - lbl_1_rodata_14D8[data->time].from.g);
        if (c < 0) {
            c = 0;
        } else if (c > 255) {
            c = 255;
        }
        data->color.g = c;
        c = data->color.b + lbl_1_rodata_14D8[data->time].rate * (lbl_1_rodata_14D8[data->time].to.b - lbl_1_rodata_14D8[data->time].from.b);
        if (c < 0) {
            c = 0;
        } else if (c > 255) {
            c = 255;
        }
        data->color.b = c;
        c = fn_1_2260(255.0f, 0.0f, ++data->parManId, 60);
        if (c < 1) {
            data->scale = 0.0f;
        }
        data->color.a = c;
        if (data->scale != 0.0f) {
            data->scale = data->scaleBase;
            data->scaleBase += 0.01f;
            if (data->scaleBase <= 0.01f) {
                data->scale = 0.0f;
            }
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

/* As fn_1_10F98, fading the colour the other way. */
void fn_1_113E0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;
    HU3D_PARTICLE_DATA *p;
    s16 c;

    if (particle->count == 0) {
        for (p = particle->data; p != end; p++) {
            p->scale = 0.0f;
        }
    }
    for (data = particle->data; data != end; data++) {
        if (data->scale <= 0.0f) {
            continue;
        }
        data->vel.x *= 0.95f;
        data->vel.y *= 0.95f;
        data->vel.z *= 0.95f;
        PSVECAdd(&data->vel, &data->pos, &data->pos);
        c = data->color.r + lbl_1_rodata_14D8[data->time].rate * (lbl_1_rodata_14D8[data->time].from.r - lbl_1_rodata_14D8[data->time].to.r);
        if (c < 0) {
            c = 0;
        } else if (c > 255) {
            c = 255;
        }
        data->color.r = c;
        c = data->color.g + lbl_1_rodata_14D8[data->time].rate * (lbl_1_rodata_14D8[data->time].from.g - lbl_1_rodata_14D8[data->time].to.g);
        if (c < 0) {
            c = 0;
        } else if (c > 255) {
            c = 255;
        }
        data->color.g = c;
        c = data->color.b + lbl_1_rodata_14D8[data->time].rate * (lbl_1_rodata_14D8[data->time].from.b - lbl_1_rodata_14D8[data->time].to.b);
        if (c < 0) {
            c = 0;
        } else if (c > 255) {
            c = 255;
        }
        data->color.b = c;
        c = fn_1_2260(255.0f, 0.0f, ++data->parManId, 60);
        if (c < 1) {
            data->scale = 0.0f;
        }
        data->color.a = c;
        if (data->scale != 0.0f) {
            data->scale = data->scaleBase;
            data->scaleBase += 0.01f;
            if (data->scaleBase <= 0.01f) {
                data->scale = 0.0f;
            }
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}
