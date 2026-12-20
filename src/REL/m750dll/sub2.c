#include "REL/m750dll.h"
#include "game/charman.h"
#include "game/pad.h"

/* The four players: each sits on a chair at its seat around the table, picks cards with the
 * stick and the A button, and the computer players pick by difficulty. */

/* The chair model of each seat. */
const s32 lbl_1_rodata_6D0[4] = { 2, 3, 4, 5 };
/* Which set of seat objects each character uses (Wario's is a little taller). */
const s32 lbl_1_rodata_6E0[12] = { 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0 };
/* How far each character's chair sinks when they sit down. */
const float lbl_1_rodata_710[12] = { -16.0f, -23.0f, -30.0f, -10.0f, -9.0f, -30.0f, -40.0f, 4.0f, 0.0f, 4.0f, -13.0f, -5.0f };
/* The computer's chances (out of 100) to aim at each card group, per difficulty. */
const float lbl_1_rodata_740[4] = { 40.0f, 70.0f, 90.0f, 100.0f };
const float lbl_1_rodata_750[4] = { 30.0f, 60.0f, 90.0f, 100.0f };
const float lbl_1_rodata_760[4] = { 20.0f, 50.0f, 85.0f, 100.0f };
const float lbl_1_rodata_770[4] = { 10.0f, 40.0f, 80.0f, 100.0f };
/* The card groups: a count, then the card numbers in the group. */
const s32 lbl_1_rodata_780[5] = { 4, 0, 1, 2, 3 };
const s32 lbl_1_rodata_794[5] = { 4, 4, 5, 6, 7 };
const s32 lbl_1_rodata_7A8[5] = { 4, 8, 9, 10, 11 };
const s32 lbl_1_rodata_7BC[2] = { 1, 12 };
/* The order in which the computer tries the other groups, per difficulty. */
const s32 lbl_1_rodata_7C4[4] = { 0, 1, 2, 3 };
const s32 lbl_1_rodata_7D4[4] = { 0, 1, 2, 3 };
const s32 lbl_1_rodata_7E4[4] = { 3, 2, 1, 0 };
const s32 lbl_1_rodata_7F4[4] = { 3, 2, 1, 0 };

unsigned int lbl_1_data_B8[6] = { 0xB00000, 0xB00001, 0xAA008E, 0xB00007, 0xB00006, 0 };
float lbl_1_data_D0 = 980.665f;
char lbl_1_data_D4[] = "null1";
char lbl_1_data_DA[] = "null2";
char lbl_1_data_E0[] = "null3";
char lbl_1_data_E6[] = "null4";
char lbl_1_data_EC[] = "null5";
char lbl_1_data_F2[] = "null6";
char lbl_1_data_F8[] = "null7";
char lbl_1_data_FE[] = "null8";
char lbl_1_data_104[] = "null9";
char lbl_1_data_10A[] = "null10";
char lbl_1_data_111[] = "null11";
char lbl_1_data_118[] = "null12";
/* The seat objects of the stage: three sets of four seats. */
char *lbl_1_data_120[12] = {
    lbl_1_data_D4, lbl_1_data_DA, lbl_1_data_E0, lbl_1_data_E6,
    lbl_1_data_EC, lbl_1_data_F2, lbl_1_data_F8, lbl_1_data_FE,
    lbl_1_data_104, lbl_1_data_10A, lbl_1_data_111, lbl_1_data_118,
};
const float *lbl_1_data_150[4] = { lbl_1_rodata_740, lbl_1_rodata_750, lbl_1_rodata_760, lbl_1_rodata_770 };
const s32 *lbl_1_data_160[4] = { lbl_1_rodata_780, lbl_1_rodata_794, lbl_1_rodata_7A8, lbl_1_rodata_7BC };
const s32 *lbl_1_data_170[4] = { lbl_1_rodata_7C4, lbl_1_rodata_7D4, lbl_1_rodata_7E4, lbl_1_rodata_7F4 };
M750_PTMF lbl_1_data_180 = { 0, -1, fn_1_84BC };
M750_PTMF lbl_1_data_18C = { 0, -1, fn_1_87D4 };
M750_PTMF lbl_1_data_198 = { 0, -1, fn_1_8D58 };
M750_PTMF lbl_1_data_1A4 = { 0, -1, fn_1_8C94 };
M750_PTMF lbl_1_data_1B0 = { 0, -1, fn_1_8DCC };
M750_PTMF lbl_1_data_1BC = { 0, -1, fn_1_8D58 };
M750_PTMF lbl_1_data_1C8 = { 0, -1, fn_1_8DCC };
M750_VTBL lbl_1_data_1D4 = { NULL, NULL, { fn_1_8474 } };

M750_PLAYER *fn_1_7D90(M750_PLAYER *this, s16 playerNo, s16 seatNo)
{
    fn_1_2FC(&this->base, 0x65, 0, 0);
    this->base.vtbl = &lbl_1_data_1D4;
    memset(&this->a, 0, sizeof(M750_PLAYERA));
    memset(&this->b, 0, sizeof(M750_PLAYERB));
    this->a.playerNo = playerNo;
    this->a.seatNo = seatNo;
    this->a.padNo = GwPlayerConf[playerNo].padNo;
    this->a.curMot = 5;
    fn_1_7EC4(this);
    return this;
}

M750_PLAYER *fn_1_7E4C(M750_PLAYER *this, s16 del)
{
    if (this) {
        this->base.vtbl = &lbl_1_data_1D4;
        Hu3DLLightKill(this->a.mdlId, this->a.lightId);
        Hu3DModelKill(this->a.mdlId);
        fn_1_3B4(&this->base, 0);
        if (del > 0) {
            fn_1_4E58(this);
        }
    }
    return this;
}

static inline void M750_PlayerStateSet(M750_PLAYER *this, M750_PTMF state)
{
    this->state = state;
}

static inline s16 M750_GameMdlGet(M750_GAME *game, s32 no)
{
    return game->base.obj->mdlId[no];
}

/* Creates the player's model and light and sits it on its chair. */
void fn_1_7EC4(M750_PLAYER *this)
{
    float rot;

    this->a.charNo = GwPlayerConf[this->a.playerNo].charNo;
    this->a.mdlId = CharModelMotListCreate(this->a.charNo, 1, lbl_1_data_B8, this->a.motId);
    this->a.chairMdl = M750_GameMdlGet(lbl_1_bss_0.game, lbl_1_rodata_6D0[this->a.seatNo]);
    this->a.nameNo = lbl_1_rodata_6E0[this->a.charNo];
    {
        float seatRot[4] = { -62.0f, -20.0f, 20.0f, 62.0f };

        rot = seatRot[this->a.seatNo];
    }
    {
        HuVecF pos;

        Hu3DModelObjPosGet(this->a.chairMdl, lbl_1_data_120[this->a.nameNo + this->a.seatNo * 3], &pos);
        Hu3DModelPosSetV(this->a.mdlId, &pos);
        Hu3DModelRotSet(this->a.mdlId, 0.0f, -rot, 0.0f);
        this->a.pos.x = pos.x;
        this->a.pos.y = pos.y;
        this->a.pos.z = pos.z;
    }
    this->a.rotY = -rot;
    this->a.lightId = Hu3DLLightCreate(this->a.mdlId, 0.0f, 100.0f, 0.0f, sin(M_PI * rot / 180.0), 0.0f, -cos(M_PI * rot / 180.0), 0, 0, 0);
    Hu3DLLightInfinitytSet(this->a.mdlId, this->a.lightId);
    Hu3DLLightStaticSet(this->a.mdlId, this->a.lightId, 1);
    fn_1_81DC(this, this->a.motId[0], TRUE, FALSE, 4.0f);
    Hu3DModelAttrSet(this->a.mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(this->a.mdlId, 2);
    Hu3DModelShadowSet(this->a.mdlId);
    Hu3DModelAmbSet(this->a.mdlId, 0.0f, 0.0f, 0.0f);
    CharEffectLayerSet(3);
    this->b.waitBase = 1.0f;
    M750_PlayerStateSet(this, lbl_1_data_180);
}

/* Plays motion motNo (restarting it if forceF), looping unless noLoopF. */
void fn_1_81DC(M750_PLAYER *this, u32 motNo, u8 forceF, u8 noLoopF, float shift)
{
    if (this->a.curMot != motNo || forceF) {
        CharModelAttrSet(this->a.charNo, HU3D_MOTATTR_PAUSE);
        CharMotionShiftSet(this->a.charNo, motNo, 0.0f, shift, (noLoopF == FALSE) ? HU3D_MOTATTR_LOOP : HU3D_MOTATTR_NONE);
        this->a.curMot = motNo;
    }
}

/* Reads the player's pad. */
void fn_1_8290(M750_PLAYER *this)
{
    memset(&this->a.stkX, 0, 0xC);
    this->a.btnDown = HuPadBtnDown[this->a.padNo];
    this->a.btn = HuPadBtn[this->a.padNo];
    this->a.stkX = HuPadStkX[this->a.padNo];
    this->a.stkY = HuPadStkY[this->a.padNo];
}

/* fn_1_8290 as inlined into fn_1_87D4. */
static inline void M750_PadRead(M750_PLAYER *this)
{
    memset(&this->a.stkX, 0, 0xC);
    this->a.btnDown = HuPadBtnDown[this->a.padNo];
    this->a.btn = HuPadBtn[this->a.padNo];
    this->a.stkX = HuPadStkX[this->a.padNo];
    this->a.stkY = HuPadStkY[this->a.padNo];
}

static inline void M750_MotSet(M750_PLAYER *this, u32 motNo, u8 forceF, u8 noLoopF, float shift)
{
    if (this->a.curMot != motNo || forceF) {
        CharModelAttrSet(this->a.charNo, HU3D_MOTATTR_PAUSE);
        CharMotionShiftSet(this->a.charNo, motNo, 0.0f, shift, (noLoopF == FALSE) ? HU3D_MOTATTR_LOOP : HU3D_MOTATTR_NONE);
        this->a.curMot = motNo;
    }
}

/* Starts the player's turn. */
void fn_1_8380(M750_PLAYER *this)
{
    if (this->b.comF) {
        this->b.comState = 0;
        this->b.wait = this->b.waitBase + frandf();
    }
    M750_MotSet(this, this->a.motId[2], TRUE, FALSE, 10.0f);
    omVibrate(this->a.playerNo, 20, 7, 3);
    M750_PlayerStateSet(this, lbl_1_data_18C);
}

/* Per-frame update: runs the current state. */
void fn_1_8474(M750_PLAYER *this)
{
    if (fn_1_FC4C(&this->state)) {
        ((void (*)(M750_PLAYER *))this->state.func)((M750_PLAYER *)((u8 *)this + this->state.thisOfs));
    }
}

/* State: the intro. The chair comes up from under the floor, then lights up. */
void fn_1_84BC(M750_PLAYER *this)
{
    s32 frame;
    s32 time;
    float amb;
    u8 color;
    float r;
    float b;
    HuVecF pos;

    switch (MgSeqModeGet()) {
        case 2:
        case 3:
            frame = MgSeqFrameNoGet();
            switch (this->a.mode) {
                case 0:
                    if (frame >= 60) {
                        Hu3DModelPosGet(this->a.chairMdl, &this->a.chairPos);
                        this->a.mode++;
                    }
                    break;
                case 1:
                    frame -= 60;
                    this->a.chairPos.y = fn_1_2668(-500.0f, 0.0f, frame, 180);
                    Hu3DModelPosSetV(this->a.chairMdl, &this->a.chairPos);
                    if (frame >= 60 && frame <= 120) {
                        time = frame - 60;
                        amb = fn_1_2588(0.0f, 0.7f, time, 60);
                        Hu3DModelAmbSet(this->a.mdlId, amb, amb, amb);
                        color = fn_1_2588(0.0f, 192.0f, time, 60);
                        Hu3DLLightColorSet(this->a.mdlId, this->a.lightId, color, color, color, color);
                        r = fn_1_2588(0.3f, 1.0f, time, 60);
                        b = fn_1_2588(0.5f, 1.0f, time, 60);
                        fn_1_3EDC(this->a.chairMdl, r, r, b);
                    }
                    if (frame >= 180) {
                        this->a.mode++;
                    }
                    break;
                case 2:
                    if (frame >= 352) {
                        this->a.chairPos.y = lbl_1_rodata_710[this->a.charNo];
                        Hu3DModelPosSetV(this->a.chairMdl, &this->a.chairPos);
                        Hu3DModelShadowReset(this->a.mdlId);
                        this->a.mode++;
                    }
                    break;
            }
            Hu3DModelObjPosGet(this->a.chairMdl, lbl_1_data_120[this->a.nameNo + this->a.seatNo * 3], &pos);
            Hu3DModelPosSetV(this->a.mdlId, &pos);
            this->a.pos.x = pos.x;
            this->a.pos.y = pos.y;
            this->a.pos.z = pos.z;
            break;
        case 5:
            this->a.mode = 0;
            M750_PlayerStateSet(this, lbl_1_data_198);
            break;
    }
}

static inline s32 M750_TableNumGet(M750_TABLE *table)
{
    return table->cardNum;
}

/* State: the player's turn. The stick moves the cursor over the cards (held, it repeats),
 * A picks the card. */
void fn_1_87D4(M750_PLAYER *this)
{
    s32 i;
    u8 decideF = FALSE;

    if (this->b.comF == TRUE) {
        fn_1_9060(this);
    }
    else {
        M750_PadRead(this);
    }
    this->a.prevDir = this->a.dir;
    this->a.dir = this->a.dirDown = this->a.dirRepeat = 0;
    if (this->a.stkX < -10.0f) {
        this->a.dir |= 1;
    }
    else if (this->a.stkX > 10.0f) {
        this->a.dir |= 2;
    }
    for (i = 0; i < 2; i++) {
        switch (this->a.rep[i].mode) {
            case 0:
                if ((this->a.dir & (1 << i)) && !(this->a.prevDir & (1 << i))) {
                    this->a.rep[i].time = 0;
                    this->a.dirDown |= 1 << i;
                    this->a.rep[i].mode++;
                }
                break;
            case 1:
                if (!(this->a.dir & (1 << i))) {
                    this->a.rep[i].mode = 0;
                }
                else if (++this->a.rep[i].time >= 20) {
                    this->a.rep[i].time = 0;
                    this->a.dirRepeat |= 1 << i;
                    this->a.rep[i].mode++;
                }
                break;
            case 2:
                if (!(this->a.dir & (1 << i))) {
                    this->a.rep[i].mode = 0;
                }
                else if (++this->a.rep[i].time >= 5) {
                    this->a.rep[i].time = 0;
                    this->a.dirRepeat |= 1 << i;
                }
                break;
        }
    }
    if ((this->a.dirDown & 1) || (this->a.dirRepeat & 1)) {
        fn_1_C100(lbl_1_bss_0.table, 1);
    }
    else if ((this->a.dirDown & 2) || (this->a.dirRepeat & 2)) {
        fn_1_C100(lbl_1_bss_0.table, M750_TableNumGet(lbl_1_bss_0.table) - 1);
    }
    if (this->a.btnDown & PAD_BUTTON_A) {
        omVibrate(this->a.playerNo, 20, 7, 3);
        decideF = TRUE;
    }
    if (lbl_1_bss_0.timer && MgTimerDoneCheck(lbl_1_bss_0.timer)) {
        decideF = TRUE;
    }
    if (decideF) {
        fn_1_B970(lbl_1_bss_0.table);
        this->a.mode = 0;
        HuAudFXPlay(0x27);
        M750_PlayerStateSet(this, lbl_1_data_1A4);
    }
    else if (MgSeqModeGet() != 5) {
        this->a.mode = 0;
        M750_PlayerStateSet(this, lbl_1_data_1B0);
    }
}

/* State: the card is picked; back to the idle motion. */
void fn_1_8C94(M750_PLAYER *this)
{
    this->a.mode = 0;
    M750_MotSet(this, this->a.motId[0], TRUE, FALSE, 10.0f);
    M750_PlayerStateSet(this, lbl_1_data_1BC);
}

/* State: waiting for the next turn. */
void fn_1_8D58(M750_PLAYER *this)
{
    if (MgSeqModeGet() != 5) {
        this->a.mode = 0;
        M750_PlayerStateSet(this, lbl_1_data_1C8);
    }
}

static inline u8 M750_GameWinGet(M750_GAME *game, s32 no)
{
    return game->winF[no];
}

/* State: the end of the game. The players stand up and turn round, then cheer or not. */
void fn_1_8DCC(M750_PLAYER *this)
{
    float rot;
    HuVecF pos;

    switch (MgSeqModeGet()) {
        case 7:
            if (MgSeqFrameNoGet() >= 57) {
                this->a.chairPos.y = 0.0f;
                Hu3DModelPosSetV(this->a.chairMdl, &this->a.chairPos);
                Hu3DModelObjPosGet(this->a.chairMdl, lbl_1_data_120[this->a.nameNo + this->a.seatNo * 3], &pos);
                Hu3DModelPosSetV(this->a.mdlId, &pos);
                this->a.pos.x = pos.x;
                this->a.pos.y = pos.y;
                this->a.pos.z = pos.z;
                rot = 180.0f;
                Hu3DModelRotSet(this->a.mdlId, 0.0f, rot, 0.0f);
                Hu3DLLightPosSet(this->a.mdlId, this->a.lightId, 0.0f, 100.0f, 0.0f, sin(M_PI * -rot / 180.0), 0.0f, -cos(M_PI * -rot / 180.0));
                this->a.rotY = rot;
                Hu3DModelShadowSet(this->a.mdlId);
            }
            break;
        case 8:
            if (MgSeqFrameNoGet() == 0) {
                if (M750_GameWinGet(lbl_1_bss_0.game, this->a.playerNo)) {
                    M750_MotSet(this, this->a.motId[4], TRUE, TRUE, 4.0f);
                }
                else {
                    M750_MotSet(this, this->a.motId[3], TRUE, TRUE, 4.0f);
                }
            }
            break;
    }
}

static inline s32 M750_TableCursorGet(M750_TABLE *table)
{
    return table->cursor;
}

static inline s32 M750_CardNoGet(M750_TABLE *table, s32 i)
{
    return table->card[i]->no;
}

static inline s32 M750_TableCurNoGet(M750_TABLE *table)
{
    return table->card[table->cursor]->no;
}

/* The computer's pad: wait, pick a card number, then push the stick until the cursor is on
 * it and press A. */
void fn_1_9060(M750_PLAYER *this)
{
    s32 dist;

    fn_1_959C(this);
    switch (this->b.comState) {
        case 0:
            if ((this->b.wait -= 1 / 60.0f) < 0.0f) {
                dist = M750_TableCursorGet(lbl_1_bss_0.table);
                fn_1_9254(this);
                dist -= this->b.targetIdx;
                if (dist < 0) {
                    this->b.stk = -20.0f;
                }
                else {
                    this->b.stk = 20.0f;
                }
                this->b.comState++;
            }
            break;
        case 1:
            if (this->b.target == M750_TableCurNoGet(lbl_1_bss_0.table)) {
                this->b.wait = 1.0f;
                this->b.comState = 10;
            }
            else {
                this->b.stkX = this->b.stk;
                this->b.wait = 1 / 6.0f;
                this->b.comState++;
            }
            break;
        case 2:
            if ((this->b.wait -= 1 / 60.0f) < 0.0f) {
                this->b.comState--;
            }
            break;
        case 10:
            if ((this->b.wait -= 1 / 60.0f) < 0.0f) {
                this->b.btnDown |= PAD_BUTTON_A;
                this->b.comState++;
            }
            break;
    }
    fn_1_95D0(this);
}

/* Picks the card number the computer aims at: a group by chance, then another group, then
 * any card on the table. */
void fn_1_9254(M750_PLAYER *this)
{
    s32 i;
    s32 no;
    s32 group;
    s32 dif;
    float r = 100.0f * frandf();

    dif = this->b.comDif;
    {
        u8 triedF[4] = { 0 };

        for (i = 0; i < 3; i++) {
            if (r < lbl_1_data_150[dif][i]) {
                break;
            }
        }
        no = fn_1_93F4(this, i);
        if (no != -1) {
            this->b.target = no;
            fn_1_9510(this);
            return;
        }
        triedF[i] = TRUE;
        for (i = 0; i < 4; i++) {
            group = lbl_1_data_170[dif][i];
            if (!triedF[group] && (no = fn_1_93F4(this, group)) != -1) {
                break;
            }
        }
    }
    if (no == -1) {
        i = frand() % M750_TableNumGet(lbl_1_bss_0.table);
        no = M750_CardNoGet(lbl_1_bss_0.table, i);
    }
    this->b.target = no;
    fn_1_9510(this);
}

/* A random number of the cards on the table that are in group, or -1. */
s32 fn_1_93F4(M750_PLAYER *this, s32 group)
{
    s32 list[11];
    s32 i;
    s32 j;
    s32 n = 0;
    s32 no;
    s32 num = M750_TableNumGet(lbl_1_bss_0.table);

    for (i = 0; i < num; i++) {
        no = M750_CardNoGet(lbl_1_bss_0.table, i);
        for (j = 0; j < lbl_1_data_160[group][0]; j++) {
            if (no == lbl_1_data_160[group][j + 1]) {
                list[n++] = no;
                break;
            }
        }
    }
    if (n > 0) {
        return list[frand() % n];
    }
    return -1;
}

/* Finds where the target card is on the table. */
void fn_1_9510(M750_PLAYER *this)
{
    s32 i;
    s32 num = M750_TableNumGet(lbl_1_bss_0.table);

    for (i = 0; i < num; i++) {
        if (this->b.target == M750_CardNoGet(lbl_1_bss_0.table, i)) {
            this->b.targetIdx = i;
            return;
        }
    }
}

void fn_1_959C(M750_PLAYER *this)
{
    memset(&this->b.stkX, 0, 0xC);
}

void fn_1_95D0(M750_PLAYER *this)
{
    this->a.stkX = this->b.stkX;
    this->a.stkY = this->b.stkY;
    this->a.btnDown = this->b.btnDown;
    this->a.btn = this->b.btn;
}

/* Static initializer: gravity per frame squared. */
void fn_1_95F4(void)
{
    lbl_1_bss_E8 = (1.0f / 60.0f) * ((1.0f / 60.0f) * lbl_1_data_D0);
}

__declspec(section ".ctors") static void (*const lbl_1_ctors_1)(void) = fn_1_95F4;
