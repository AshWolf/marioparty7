#include "REL/m724dll.h"

/* The solo player: sits on a machine at the back of the room and pushes the two crates
   with the two sticks. The computer picks crates' targets near the team players. */

unsigned int lbl_1_data_160[6] = { 0xB00000, 0xB00001, 0xAA007E, 0xAA0031, 0xB0001F, 0 };
float lbl_1_data_178 = 980.665f;

/* Where the computer sends a crate in each quarter of the room. */
const float lbl_1_rodata_608[9][2] = {
    { 300.0f, 300.0f }, { 200.0f, 300.0f }, { 100.0f, 300.0f }, { 300.0f, 200.0f }, { 200.0f, 200.0f },
    { 100.0f, 200.0f }, { 300.0f, 100.0f }, { 200.0f, 100.0f }, { 100.0f, 100.0f },
};
const float lbl_1_rodata_650[9][2] = {
    { -100.0f, 300.0f }, { -200.0f, 300.0f }, { -300.0f, 300.0f }, { -100.0f, 200.0f }, { -200.0f, 200.0f },
    { -300.0f, 200.0f }, { -100.0f, 100.0f }, { -200.0f, 100.0f }, { -300.0f, 100.0f },
};
const float lbl_1_rodata_698[9][2] = {
    { 300.0f, -100.0f }, { 200.0f, -100.0f }, { 100.0f, -100.0f }, { 300.0f, -200.0f }, { 200.0f, -200.0f },
    { 100.0f, -200.0f }, { 300.0f, -300.0f }, { 200.0f, -300.0f }, { 100.0f, -300.0f },
};
const float lbl_1_rodata_6E0[9][2] = {
    { -100.0f, -100.0f }, { -200.0f, -100.0f }, { -300.0f, -100.0f }, { -100.0f, -200.0f }, { -200.0f, -200.0f },
    { -300.0f, -200.0f }, { -100.0f, -300.0f }, { -200.0f, -300.0f }, { -300.0f, -300.0f },
};
const s32 lbl_1_rodata_728[4] = { 9, 9, 9, 9 };
/* Chance in percent, by difficulty, that the computer goes after a player with crate 1 or
   crate 2, and how long it waits when it does not. */
const float lbl_1_rodata_738[4] = { 50.0f, 75.0f, 90.0f, 100.0f };
const float lbl_1_rodata_748[4] = { 40.0f, 60.0f, 80.0f, 100.0f };
const s32 lbl_1_rodata_758[4] = { 30, 20, 10, 0 };

float *lbl_1_data_17C[4] = { (float *)lbl_1_rodata_608, (float *)lbl_1_rodata_650, (float *)lbl_1_rodata_698, (float *)lbl_1_rodata_6E0 };

M724_PTMF lbl_1_data_18C = { 0, -1, fn_1_824C };
char lbl_1_data_198[] = "mg724-null3";
char lbl_1_data_1A4[] = "mg724-null4";
char lbl_1_data_1B0[] = "mg724-null5";
M724_PTMF lbl_1_data_1BC = { 0, -1, fn_1_8410 };
M724_PTMF lbl_1_data_1C8 = { 0, -1, fn_1_87E8 };
M724_PTMF lbl_1_data_1D4 = { 0, -1, fn_1_94BC };
M724_PTMF lbl_1_data_1E0 = { 0, -1, fn_1_925C };
M724_PTMF lbl_1_data_1EC = { 0, -1, fn_1_9224 };
M724_PTMF lbl_1_data_1F8 = { 0, -1, fn_1_98F0 };
M724_PTMF lbl_1_data_204 = { 0, -1, fn_1_97DC };
M724_VTBL lbl_1_data_210 = { NULL, NULL, { fn_1_8204 } };

float lbl_1_bss_C8;

static inline void M724_SoloStateSet(M724_SOLO *this, M724_PTMF state)
{
    this->state = state;
}

static inline void M724_SoloMotSet(M724_SOLO *this, s16 mot, u8 forceF, u8 loopF, float shift)
{
    u32 attr;

    if (this->curMot != mot || forceF) {
        CharModelAttrSet(this->charNo, 0x40000002);
        if (!loopF) {
            attr = 0x40000001;
        }
        else {
            attr = 0;
        }
        CharMotionShiftSet(this->charNo, mot, 0.0f, shift, attr);
        this->curMot = mot;
    }
}

/* Puts the player and the seat on the machine's seat object. */
static inline void M724_SoloAttach(M724_SOLO *this)
{
    Mtx mtx;
    HuVecF seatPos;
    HuVecF pos;
    HuVecF rot;

    Hu3DMotionCalc(this->baseMdl);
    Hu3DModelObjMtxGet(this->baseMdl, lbl_1_data_198, mtx);
    Hu3DMtxTransGet(mtx, &seatPos);
    PSVECAdd(&this->pos, &seatPos, &pos);
    Hu3DModelPosSetV(this->mdlId, &pos);
    Hu3DModelPosSetV(this->seatMdl, &seatPos);
    Hu3DMtxRotGet(mtx, &rot);
    rot.y += 180.0f;
    PSVECAdd(&this->rot, &rot, &pos);
    Hu3DModelRotSetV(this->mdlId, &pos);
    Hu3DModelRotSetV(this->seatMdl, &rot);
}

/* As M724_SoloAttach, but moves the player from the seat to the stand-up spot. */
static inline void M724_SoloAttachLerp(M724_SOLO *this, s32 time, s32 maxTime)
{
    Mtx mtx;
    Mtx mtx2;
    HuVecF seatPos;
    HuVecF standPos;
    HuVecF ofs;
    HuVecF pos;
    HuVecF rot;

    Hu3DMotionCalc(this->baseMdl);
    Hu3DModelObjMtxGet(this->baseMdl, lbl_1_data_198, mtx);
    if (this->charNo != 3) {
        Hu3DModelObjMtxGet(this->baseMdl, lbl_1_data_1A4, mtx2);
    }
    else {
        Hu3DModelObjMtxGet(this->baseMdl, lbl_1_data_1B0, mtx2);
    }
    Hu3DMtxTransGet(mtx, &seatPos);
    Hu3DMtxTransGet(mtx2, &standPos);
    ofs = fn_1_1B9C(seatPos, standPos, time, maxTime);
    PSVECAdd(&this->pos, &ofs, &pos);
    Hu3DModelPosSetV(this->mdlId, &pos);
    Hu3DModelPosSetV(this->seatMdl, &seatPos);
    Hu3DMtxRotGet(mtx, &rot);
    rot.y += 180.0f;
    PSVECAdd(&this->rot, &rot, &pos);
    Hu3DModelRotSetV(this->mdlId, &pos);
    Hu3DModelRotSetV(this->seatMdl, &rot);
}

M724_SOLO *fn_1_7B94(M724_SOLO *this, s16 playerNo, s16 grpNo)
{
    fn_1_36C(&this->base, 0x65, 0, 0);
    this->base.vtbl = &lbl_1_data_210;
    memset(&this->playerNo, 0, 0x54);
    memset(&this->com, 0, sizeof(M724_SOLOCOM));
    this->playerNo = playerNo;
    this->grpNo = grpNo;
    this->padNo = GwPlayerConf[playerNo].padNo;
    this->curMot = 5;
    fn_1_7CD4(this);
    lbl_1_bss_0.solo = this;
    return this;
}

M724_SOLO *fn_1_7C5C(M724_SOLO *this, s16 del)
{
    if (this) {
        this->base.vtbl = &lbl_1_data_210;
        Hu3DLLightKill(this->mdlId, this->lightId);
        Hu3DModelKill(this->mdlId);
        fn_1_424(&this->base, 0);
        if (del > 0) {
            fn_1_3CBC(this);
        }
    }
    return this;
}

static inline s16 M724_GameMdlGet(M724_GAME *game, s32 no)
{
    s16 mdl = game->base.obj->mdlId[no];

    return mdl;
}

void fn_1_7CD4(M724_SOLO *this)
{
    this->charNo = GwPlayerConf[this->playerNo].charNo;
    this->mdlId = CharModelMotListCreate(this->charNo, 2, lbl_1_data_160, this->motId);
    this->seatMdl = M724_GameMdlGet(lbl_1_bss_0.game, 4);
    this->baseMdl = M724_GameMdlGet(lbl_1_bss_0.game, 7);
    this->pos.x = 0.0f;
    this->pos.y = 0.0f;
    this->pos.z = 0.0f;
    Hu3DModelPosSetV(this->mdlId, &this->pos);
    Hu3DModelRotSet(this->mdlId, 0.0f, 0.0f, 0.0f);
    CharMotionSet(this->charNo, this->motId[2]);
    Hu3DModelAttrSet(this->mdlId, 0x40000001);
    Hu3DModelAttrSet(this->mdlId, 0x40000002);
    Hu3DModelLayerSet(this->mdlId, 0);
    Hu3DModelShadowSet(this->mdlId);
    Hu3DModelAmbSet(this->mdlId, 0.5f, 0.5f, 0.5f);
    this->lightId = Hu3DLLightCreate(this->mdlId, 0.0f, 1000.0f, 100.0f, 0.0f, 0.0f, -1.0f, 0xC0, 0xC0, 0xC0);
    Hu3DLLightInfinitytSet(this->mdlId, this->lightId);
    CharEffectLayerSet(3);
    M724_SoloStateSet(this, lbl_1_data_18C);
}

void fn_1_7F04(M724_SOLO *this, s16 mot, u8 forceF, u8 loopF, float shift)
{
    u32 attr;

    if (this->curMot != mot || forceF) {
        CharModelAttrSet(this->charNo, 0x40000002);
        if (!loopF) {
            attr = 0x40000001;
        }
        else {
            attr = 0;
        }
        CharMotionShiftSet(this->charNo, mot, 0.0f, shift, attr);
        this->curMot = mot;
    }
}

void fn_1_7FB8(M724_SOLO *this)
{
    Mtx mtx;
    HuVecF seatPos;
    HuVecF pos;
    HuVecF rot;

    Hu3DMotionCalc(this->baseMdl);
    Hu3DModelObjMtxGet(this->baseMdl, lbl_1_data_198, mtx);
    Hu3DMtxTransGet(mtx, &seatPos);
    PSVECAdd(&this->pos, &seatPos, &pos);
    Hu3DModelPosSetV(this->mdlId, &pos);
    Hu3DModelPosSetV(this->seatMdl, &seatPos);
    Hu3DMtxRotGet(mtx, &rot);
    rot.y += 180.0f;
    PSVECAdd(&this->rot, &rot, &pos);
    Hu3DModelRotSetV(this->mdlId, &pos);
    Hu3DModelRotSetV(this->seatMdl, &rot);
}

void fn_1_807C(M724_SOLO *this, s32 time, s32 maxTime)
{
    Mtx mtx;
    Mtx mtx2;
    HuVecF seatPos;
    HuVecF standPos;
    HuVecF ofs;
    HuVecF pos;
    HuVecF rot;

    Hu3DMotionCalc(this->baseMdl);
    Hu3DModelObjMtxGet(this->baseMdl, lbl_1_data_198, mtx);
    if (this->charNo != 3) {
        Hu3DModelObjMtxGet(this->baseMdl, lbl_1_data_1A4, mtx2);
    }
    else {
        Hu3DModelObjMtxGet(this->baseMdl, lbl_1_data_1B0, mtx2);
    }
    Hu3DMtxTransGet(mtx, &seatPos);
    Hu3DMtxTransGet(mtx2, &standPos);
    ofs = fn_1_1B9C(seatPos, standPos, time, maxTime);
    PSVECAdd(&this->pos, &ofs, &pos);
    Hu3DModelPosSetV(this->mdlId, &pos);
    Hu3DModelPosSetV(this->seatMdl, &seatPos);
    Hu3DMtxRotGet(mtx, &rot);
    rot.y += 180.0f;
    PSVECAdd(&this->rot, &rot, &pos);
    Hu3DModelRotSetV(this->mdlId, &pos);
    Hu3DModelRotSetV(this->seatMdl, &rot);
}

void fn_1_8204(M724_SOLO *this)
{
    if (fn_1_10ED0(&this->state)) {
        ((void (*)(M724_SOLO *))this->state.func)((M724_SOLO *)((u8 *)this + this->state.thisOfs));
    }
}

/* Intro: the player shows up on the machine, then hides until the game starts. */
void fn_1_824C(M724_SOLO *this)
{
    s32 frame;

    switch ((s32)MgSeqModeGet()) {
        case 2:
            frame = MgSeqFrameNoGet();
            switch (this->mode) {
                case 0:
                    if (frame >= 240) {
                        this->mode++;
                        Hu3DModelAttrReset(this->mdlId, 0x40000002);
                        Hu3DModelAttrReset(this->seatMdl, 0x40000002);
                    }
                    break;
                case 1:
                    if (frame >= 400) {
                        this->mode++;
                        Hu3DModelAttrSet(this->mdlId, 0x40000002);
                        Hu3DModelAttrSet(this->seatMdl, 0x40000002);
                    }
                    break;
            }
            break;
        case 5:
            this->time = 0;
            this->mode = 0;
            M724_SoloStateSet(this, lbl_1_data_1BC);
            break;
    }
    M724_SoloAttach(this);
}

/* Play: the sticks push the crates. */
void fn_1_8410(M724_SOLO *this)
{
    HuVecF stk;

    if (this->com.comF == 1) {
        fn_1_904C(this);
    }
    else {
        this->stkX = HuPadStkX[this->padNo];
        this->stkY = HuPadStkY[this->padNo];
        this->subStkX = HuPadSubStkX[this->padNo];
        this->subStkY = HuPadSubStkY[this->padNo];
    }
    stk.x = this->stkX;
    stk.y = 0.0f;
    stk.z = -this->stkY;
    fn_1_2E60(&stk.x, &stk.z, 56.0f, 0.2f);
    fn_1_E944(lbl_1_bss_0.box[0], &stk);
    stk.x = this->subStkX;
    stk.y = 0.0f;
    stk.z = -this->subStkY;
    fn_1_2E60(&stk.x, &stk.z, 44.0f, 0.4f);
    fn_1_FE90(lbl_1_bss_0.box[1], &stk);
    if (0.0f == this->stkX && 0.0f == this->stkY && 0.0f == this->subStkX && 0.0f == this->subStkY) {
        Hu3DModelAttrSet(this->mdlId, 0x40000002);
        Hu3DModelAttrSet(this->seatMdl, 0x40000002);
    }
    else {
        Hu3DModelAttrReset(this->mdlId, 0x40000002);
        Hu3DModelAttrReset(this->seatMdl, 0x40000002);
    }
    M724_SoloAttach(this);
    if (MgSeqModeGet() != 5) {
        Hu3DModelAttrSet(this->seatMdl, 0x40000002);
        M724_SoloStateSet(this, lbl_1_data_1C8);
    }
}

void fn_1_87E4(M724_SOLO *this) { }

static inline u8 M724_GameSoloWinF(M724_GAME *game)
{
    return game->soloWinF;
}

/* Results: the player stands up and cheers, or slumps. */
void fn_1_87E8(M724_SOLO *this)
{
    s32 frame;
    s16 time;

    switch ((s32)MgSeqModeGet()) {
        case 6:
        case 7:
            frame = MgSeqFrameNoGet();
            switch (this->mode) {
                case 0:
                    M724_SoloMotSet(this, this->motId[0], 1, 0, 10.0f);
                    this->time = 0;
                    M724_SoloAttach(this);
                    this->mode++;
                    break;
                case 1:
                    M724_SoloAttach(this);
                    if (++this->time >= 10) {
                        M724_SoloMotSet(this, this->motId[1], 1, 0, 4.0f);
                        this->time = 0;
                        if (M724_GameSoloWinF(lbl_1_bss_0.game) == 1) {
                            this->mode++;
                        }
                        else {
                            this->mode = 10;
                        }
                    }
                    break;
                case 2:
                    time = ++this->time;
                    M724_SoloAttachLerp(this, time, 60);
                    if (this->time >= 60) {
                        this->time = 0;
                        this->mode++;
                    }
                    break;
                case 3:
                    this->rot.y = fn_1_1980(0.0f, 90.0f, ++this->time, 40);
                    M724_SoloAttachLerp(this, 60, 60);
                    if (this->time >= 40) {
                        M724_SoloMotSet(this, this->motId[0], 1, 0, 4.0f);
                        this->mode++;
                    }
                    break;
                case 10:
                    this->rot.y = fn_1_1980(0.0f, 90.0f, ++this->time, 40);
                    M724_SoloAttach(this);
                    if (this->time >= 40) {
                        M724_SoloMotSet(this, this->motId[0], 1, 0, 4.0f);
                        this->mode++;
                    }
                    break;
            }
            break;
        case 8:
            if (this->playerNo == MgSeqFrameNoGet()) {
                if (M724_GameSoloWinF(lbl_1_bss_0.game) == 1) {
                    M724_SoloMotSet(this, this->motId[4], 1, 1, 4.0f);
                }
                else {
                    M724_SoloMotSet(this, this->motId[3], 1, 1, 4.0f);
                }
            }
            break;
    }
}

/* The computer's turn. */
void fn_1_904C(M724_SOLO *this)
{
    fn_1_9CB8(this);
    fn_1_9DC0(this);
    if (this->com.delay <= 0) {
        fn_1_90B8(this);
        fn_1_96A8(this);
    }
    else {
        this->com.delay--;
    }
    fn_1_9E08(this);
}

/* Crate 1: chase a player, or go somewhere in the other crate's quarter. */
void fn_1_90B8(M724_SOLO *this)
{
    s32 i;
    M724_PTMF think[3] = { { 0 } };

    think[0] = lbl_1_data_1D4;
    think[1] = lbl_1_data_1E0;
    think[2] = lbl_1_data_1EC;
    if (this->com.hand[0].waitF == 1) {
        if (--this->com.hand[0].waitTime < 0) {
            this->com.hand[0].waitF = 0;
            this->com.hand[0].waitTime = 0;
        }
    }
    for (i = 0; i < 3; i++) {
        this->com.think = think[i];
        if (((u8 (*)(M724_SOLO *))this->com.think.func)((M724_SOLO *)((u8 *)this + this->com.think.thisOfs)) == 1) {
            break;
        }
    }
    fn_1_95CC(this);
}

u8 fn_1_9224(M724_SOLO *this)
{
    return fn_1_A0B8(this, &this->com.hand[0], &this->com.hand[1]);
}

/* Sends crate 1 at the nearest team player in range. */
u8 fn_1_925C(M724_SOLO *this)
{
    HuVecF near[3];
    HuVecF cand[3];
    HuVecF diff;
    s32 i;
    s32 num;
    s32 candNum;
    s32 dist;
    float best;

    if (this->com.hand[0].waitF == 1) {
        return 0;
    }
    num = fn_1_9F8C(this, this->com.hand[0].pos, 1600.0f, near);
    if (num == 0) {
        return 0;
    }
    if (100.0f * frandf() >= lbl_1_rodata_738[this->com.comDif]) {
        this->com.hand[0].waitF = 1;
        this->com.hand[0].waitTime = lbl_1_rodata_758[this->com.comDif];
        return 0;
    }
    candNum = 0;
    best = 1000000.0f;
    for (i = 0; i < num; i++) {
        PSVECSubtract(&near[i], &this->com.hand[0].pos, &diff);
        dist = PSVECMag(&diff);
        if (best >= dist) {
            if (best > dist) {
                best = dist;
                candNum = 0;
            }
            cand[candNum++] = near[i];
        }
    }
    this->com.hand[0].target = cand[frand() % candNum];
    this->com.hand[0].arriveF = 0;
    return 1;
}

/* Sends crate 1 at a random team player who is stunned. */
u8 fn_1_94BC(M724_SOLO *this)
{
    HuVecF list[3];
    s32 num;

    if (this->com.hand[0].waitF == 1) {
        return 0;
    }
    num = fn_1_9E80(this, list);
    if (num == 0) {
        return 0;
    }
    if (100.0f * frandf() >= lbl_1_rodata_738[this->com.comDif]) {
        this->com.hand[0].waitF = 1;
        this->com.hand[0].waitTime = lbl_1_rodata_758[this->com.comDif];
        return 0;
    }
    this->com.hand[0].target = list[frand() % num];
    this->com.hand[0].arriveF = 0;
    return 1;
}

/* Steers crate 1 to its target. */
void fn_1_95CC(M724_SOLO *this)
{
    HuVecF diff;

    if (this->com.hand[0].arriveF != 1) {
        PSVECSubtract(&this->com.hand[0].target, &this->com.hand[0].pos, &diff);
        this->com.stk[0][0] = 5.6f * diff.x;
        this->com.stk[0][1] = 5.6f * -diff.z;
        fn_1_2A68(&this->com.stk[0][0], &this->com.stk[0][1], 56.0f);
        if (fn_1_2934(diff.x, diff.z) < 10.0f) {
            this->com.hand[0].timer = frand() % 120 + 60;
            this->com.hand[0].arriveF = 1;
        }
    }
}

/* Crate 2: chase a player, or go somewhere in crate 1's quarter. */
void fn_1_96A8(M724_SOLO *this)
{
    s32 i;
    M724_PTMF think[2] = { { 0 } };

    think[0] = lbl_1_data_1F8;
    think[1] = lbl_1_data_204;
    if (this->com.hand[1].waitF == 1) {
        if (--this->com.hand[1].waitTime < 0) {
            this->com.hand[1].waitF = 0;
            this->com.hand[1].waitTime = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        this->com.think = think[i];
        if (((u8 (*)(M724_SOLO *))this->com.think.func)((M724_SOLO *)((u8 *)this + this->com.think.thisOfs)) == 1) {
            break;
        }
    }
    fn_1_9814(this);
}

u8 fn_1_97DC(M724_SOLO *this)
{
    return fn_1_A0B8(this, &this->com.hand[1], &this->com.hand[0]);
}

/* Steers crate 2 to its target. */
void fn_1_9814(M724_SOLO *this)
{
    HuVecF diff;

    if (this->com.hand[1].arriveF != 1) {
        PSVECSubtract(&this->com.hand[1].target, &this->com.hand[1].pos, &diff);
        this->com.stk[1][0] = 5.6f * diff.x;
        this->com.stk[1][1] = 5.6f * -diff.z;
        fn_1_2A68(&this->com.stk[1][0], &this->com.stk[1][1], 56.0f);
        if (fn_1_2934(diff.x, diff.z) < 10.0f) {
            this->com.hand[1].timer = frand() % 120 + 60;
            this->com.hand[1].arriveF = 1;
        }
    }
}

/* Sends crate 2 at the nearest team player in range who is not stunned, unless crate 1 is
   already on the way there. */
u8 fn_1_98F0(M724_SOLO *this)
{
    HuVecF near[3];
    HuVecF list[3];
    HuVecF cand[3];
    HuVecF diff;
    HuVecF dirA;
    HuVecF dir;
    s32 i;
    s32 j;
    s32 num;
    s32 listNum;
    s32 candNum;
    s32 dist;
    float best;
    float distA;
    float angle;
    u8 blockF;

    if (this->com.hand[1].waitF == 1) {
        return 0;
    }
    num = fn_1_9F8C(this, this->com.hand[1].pos, 1600.0f, near);
    blockF = 0;
    if (num == 0) {
        return 0;
    }
    candNum = 0;
    best = 1000000.0f;
    PSVECSubtract(&this->com.hand[0].pos, &this->com.hand[1].pos, &diff);
    diff.y = 0.0f;
    PSVECNormalize(&diff, &dirA);
    distA = PSVECMag(&diff);
    listNum = fn_1_9E80(this, list);
    for (i = 0; i < num; i++) {
        for (j = 0; j < listNum; j++) {
            PSVECSubtract(&near[i], &list[j], &diff);
            if (0.0f == PSVECMag(&diff)) {
                break;
            }
        }
        if (j == listNum) {
            PSVECSubtract(&near[i], &this->com.hand[1].pos, &diff);
            diff.y = 0.0f;
            PSVECNormalize(&diff, &dir);
            dist = PSVECMag(&diff);
            PSVECSubtract(&dirA, &dir, &dir);
            angle = PSVECMag(&dir);
            if (dist > distA && angle < 0.8f) {
                blockF = 1;
            }
            else if (best >= dist) {
                if (best > dist) {
                    best = dist;
                    candNum = 0;
                }
                cand[candNum++] = near[i];
            }
        }
    }
    if (candNum == 0) {
        if (blockF) {
            this->com.delay = 5;
        }
        return 0;
    }
    if (100.0f * frandf() >= lbl_1_rodata_748[this->com.comDif]) {
        this->com.hand[1].waitF = 1;
        this->com.hand[1].waitTime = lbl_1_rodata_758[this->com.comDif];
        return 0;
    }
    this->com.hand[1].target = cand[frand() % candNum];
    this->com.hand[1].arriveF = 0;
    return 1;
}

static inline HuVecF M724_BoxPosGet(M724_BOX *box)
{
    return box->w.pos;
}

/* Reads where the crates are. */
void fn_1_9CB8(M724_SOLO *this)
{
    HuVecF pos;

    pos = M724_BoxPosGet(lbl_1_bss_0.box[0]);
    this->com.hand[0].pos.x = pos.x;
    this->com.hand[0].pos.y = pos.y;
    this->com.hand[0].pos.z = pos.z;
    pos = M724_BoxPosGet(lbl_1_bss_0.box[1]);
    this->com.hand[1].pos.x = pos.x;
    this->com.hand[1].pos.y = pos.y;
    this->com.hand[1].pos.z = pos.z;
    this->com.hand[0].quad = fn_1_9E2C(this, this->com.hand[0].pos);
    this->com.hand[1].quad = fn_1_9E2C(this, this->com.hand[1].pos);
}

void fn_1_9DC0(M724_SOLO *this)
{
    memset(&this->stkX, 0, 0x10);
    memset(this->com.stk, 0, 0x10);
}

void fn_1_9E08(M724_SOLO *this)
{
    this->stkX = this->com.stk[0][0];
    this->stkY = this->com.stk[0][1];
    this->subStkX = this->com.stk[1][0];
    this->subStkY = this->com.stk[1][1];
}

/* Which quarter of the room pos is in. */
s16 fn_1_9E2C(M724_SOLO *this, HuVecF pos)
{
    s32 quad = 0;

    if (pos.x < 0.0f) {
        quad += 1;
    }
    if (pos.z < 0.0f) {
        quad += 2;
    }
    return quad;
}

static inline u8 M724_TeamOut(M724_TEAM *team)
{
    return team->w.outF;
}

static inline MGPLAYER *M724_TeamMgPlayer(M724_TEAM *team)
{
    return team->w.mgPlayer;
}

static inline HuVecF M724_TeamPosGet(M724_TEAM *team)
{
    return team->w.pos;
}

/* Lists the team players who are in and stunned. */
s32 fn_1_9E80(M724_SOLO *this, HuVecF *out)
{
    s32 num = 0;
    s32 i;

    for (i = 0; i < 3; i++) {
        if (M724_TeamOut(lbl_1_bss_0.team[i]) != 1 && M724_TeamMgPlayer(lbl_1_bss_0.team[i])->stunType) {
            HuVecF pos = M724_TeamPosGet(lbl_1_bss_0.team[i]);

            out[num] = pos;
            out[num].y = 0.0f;
            num++;
        }
    }
    return num;
}

/* Lists the team players within range of pos. */
s32 fn_1_9F8C(M724_SOLO *this, HuVecF pos, float range, HuVecF *out)
{
    s32 num = 0;
    s32 i;
    HuVecF p;
    HuVecF diff;

    pos.y = 0.0f;
    for (i = 0; i < 3; i++) {
        if (M724_TeamOut(lbl_1_bss_0.team[i]) != 1) {
            p = M724_TeamPosGet(lbl_1_bss_0.team[i]);
            p.y = 0.0f;
            PSVECSubtract(&p, &pos, &diff);
            if (PSVECMag(&diff) < range) {
                out[num++] = p;
            }
        }
    }
    return num;
}

/* After a while at a spot, picks a new spot in the quarter facing the other crate's. */
u8 fn_1_A0B8(M724_SOLO *this, M724_HAND *hand, M724_HAND *other)
{
    s16 quad;
    s32 i;
    s16 num;
    s16 list[9];

    if (!hand->arriveF) {
        return 0;
    }
    quad = other->quad;
    if (--hand->timer <= 0) {
        s16 area[4] = { 3, 2, 1, 0 };

        hand->area = area[quad];
        num = 0;
        for (i = 0; i < lbl_1_rodata_728[hand->area]; i++) {
            if (i != hand->spot) {
                list[num++] = i;
            }
        }
        hand->spot = list[frand() % num];
        hand->target.x = lbl_1_data_17C[hand->area][hand->spot * 2];
        hand->target.y = 0.0f;
        hand->target.z = lbl_1_data_17C[hand->area][hand->spot * 2 + 1];
        hand->arriveF = 0;
        return 1;
    }
    return 0;
}

/* Static initializer: gravity per frame squared. */
void fn_1_A258(void)
{
    lbl_1_bss_C8 = (1.0f / 60.0f) * ((1.0f / 60.0f) * lbl_1_data_178);
}

__declspec(section ".ctors") static void (*const lbl_1_ctors_4)(void) = fn_1_A258;
