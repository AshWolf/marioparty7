#include "math.h"
#include "REL/m754dll.h"

/* The player class (one per team) and the computer player's route AI. */

/* Tables read per computer difficulty. */
const s32 lbl_1_rodata_720[4] = { 30, 40, 50, 60 };
const float lbl_1_rodata_730[4] = { 2.5f, 2.0f, 1.5f, 1.0f };
const float lbl_1_rodata_740[4] = { 20.0f, 30.0f, 40.0f, 60.0f };

/* Computer routes: stage cell numbers (row * 4 + column), ending in -1. */
const s32 lbl_1_rodata_750[10] = { 3, 7, 6, 5, 9, 13, 17, 16, 20, -1 };
const s32 lbl_1_rodata_778[12] = { 3, 7, 6, 10, 14, 15, 14, 13, 17, 16, 20, -1 };
const s32 lbl_1_rodata_7A8[14] = { 3, 7, 11, 15, 14, 13, 9, 5, 4, 8, 12, 16, 20, -1 };
const s32 lbl_1_rodata_7E0[16] = { 3, 2, 6, 7, 11, 10, 14, 15, 19, 18, 17, 13, 12, 16, 20, -1 };
const s32 lbl_1_rodata_820[10] = { 3, 2, 6, 10, 14, 13, 12, 16, 20, -1 };
const s32 lbl_1_rodata_848[12] = { 3, 2, 1, 0, 4, 5, 9, 13, 12, 16, 20, -1 };
const s32 lbl_1_rodata_878[14] = { 3, 7, 6, 2, 1, 0, 4, 5, 9, 13, 12, 16, 20, -1 };
const s32 lbl_1_rodata_8B0[16] = { 3, 7, 11, 10, 6, 2, 1, 0, 4, 5, 9, 13, 12, 16, 20, -1 };
const s32 lbl_1_rodata_8F0[10] = { 3, 7, 11, 10, 14, 13, 12, 16, 20, -1 };
const s32 lbl_1_rodata_918[12] = { 3, 7, 11, 10, 14, 15, 19, 18, 17, 16, 20, -1 };
const s32 lbl_1_rodata_948[14] = { 3, 2, 6, 7, 11, 10, 14, 15, 19, 18, 17, 16, 20, -1 };
const s32 lbl_1_rodata_980[16] = { 3, 7, 6, 2, 1, 5, 9, 13, 14, 15, 19, 18, 17, 16, 20, -1 };
const s32 lbl_1_rodata_9C0[10] = { 3, 2, 1, 5, 9, 13, 12, 16, 20, -1 };
const s32 lbl_1_rodata_9E8[12] = { 3, 2, 1, 0, 4, 5, 9, 13, 12, 16, 20, -1 };
const s32 lbl_1_rodata_A18[14] = { 3, 7, 6, 2, 1, 0, 4, 5, 9, 13, 12, 16, 20, -1 };
const s32 lbl_1_rodata_A50[16] = { 3, 7, 11, 7, 6, 2, 1, 5, 9, 10, 14, 13, 12, 16, 20, -1 };
const s32 lbl_1_rodata_A90[10] = { 3, 2, 1, 5, 9, 8, 12, 16, 20, -1 };
const s32 lbl_1_rodata_AB8[12] = { 3, 7, 11, 10, 9, 8, 12, 13, 17, 16, 20, -1 };
const s32 lbl_1_rodata_AE8[14] = { 3, 7, 11, 10, 9, 5, 4, 8, 12, 13, 17, 16, 20, -1 };
const s32 lbl_1_rodata_B20[16] = { 3, 7, 11, 15, 19, 18, 14, 10, 9, 8, 12, 13, 17, 16, 20, -1 };
const s32 lbl_1_rodata_B60[10] = { 3, 7, 11, 10, 14, 13, 17, 16, 20, -1 };
const s32 lbl_1_rodata_B88[12] = { 3, 2, 1, 5, 9, 10, 14, 13, 17, 16, 20, -1 };
const s32 lbl_1_rodata_BB8[14] = { 3, 2, 1, 5, 4, 8, 9, 10, 14, 13, 17, 16, 20, -1 };
const s32 lbl_1_rodata_BF0[16] = { 3, 7, 6, 2, 1, 5, 4, 8, 9, 10, 14, 13, 17, 16, 20, -1 };
const s32 lbl_1_rodata_C30[10] = { 3, 2, 6, 10, 14, 13, 12, 16, 20, -1 };
const s32 lbl_1_rodata_C58[12] = { 3, 2, 6, 5, 4, 5, 9, 13, 12, 16, 20, -1 };
const s32 lbl_1_rodata_C88[14] = { 3, 7, 11, 15, 14, 10, 6, 5, 4, 8, 12, 16, 20, -1 };
const s32 lbl_1_rodata_CC0[16] = { 3, 7, 6, 2, 1, 0, 4, 5, 9, 8, 12, 13, 17, 16, 20, -1 };
const s32 lbl_1_rodata_D00[10] = { 3, 7, 6, 5, 9, 13, 17, 16, 20, -1 };
const s32 lbl_1_rodata_D28[12] = { 3, 7, 6, 10, 14, 15, 19, 18, 17, 16, 20, -1 };
const s32 lbl_1_rodata_D58[14] = { 3, 7, 6, 10, 14, 15, 19, 18, 17, 13, 12, 16, 20, -1 };
const s32 lbl_1_rodata_D90[16] = { 3, 7, 6, 10, 14, 15, 19, 18, 17, 13, 9, 8, 12, 16, 20, -1 };
const s32 lbl_1_rodata_DD0[10] = { 3, 7, 6, 5, 9, 8, 12, 16, 20, -1 };
const s32 lbl_1_rodata_DF8[12] = { 3, 2, 1, 0, 4, 5, 9, 8, 12, 16, 20, -1 };
const s32 lbl_1_rodata_E28[14] = { 3, 2, 1, 0, 4, 5, 9, 8, 12, 13, 17, 16, 20, -1 };
const s32 lbl_1_rodata_E60[16] = { 3, 2, 1, 0, 4, 5, 6, 10, 14, 18, 17, 13, 12, 16, 20, -1 };
const s32 lbl_1_rodata_EA0[10] = { 3, 7, 6, 10, 14, 18, 17, 16, 20, -1 };
const s32 lbl_1_rodata_EC8[12] = { 3, 7, 6, 10, 14, 15, 19, 18, 17, 16, 20, -1 };
const s32 lbl_1_rodata_EF8[14] = { 3, 7, 6, 10, 14, 15, 19, 18, 17, 13, 12, 16, 20, -1 };
const s32 lbl_1_rodata_F30[16] = { 3, 7, 6, 5, 9, 10, 14, 18, 17, 13, 12, 8, 12, 16, 20, -1 };
const s32 lbl_1_rodata_F70[10] = { 3, 7, 11, 10, 14, 18, 17, 16, 20, -1 };
const s32 lbl_1_rodata_F98[12] = { 3, 2, 6, 7, 11, 10, 9, 8, 12, 16, 20, -1 };
const s32 lbl_1_rodata_FC8[14] = { 3, 2, 6, 7, 11, 15, 14, 10, 9, 8, 12, 16, 20, -1 };
const s32 lbl_1_rodata_1000[16] = { 3, 2, 6, 7, 11, 10, 9, 5, 1, 0, 4, 8, 12, 16, 20, -1 };
const s32 lbl_1_rodata_1040[10] = { 3, 2, 6, 5, 9, 8, 12, 16, 20, -1 };
const s32 lbl_1_rodata_1068[12] = { 3, 2, 6, 5, 9, 10, 14, 18, 17, 16, 20, -1 };
const s32 lbl_1_rodata_1098[14] = { 3, 2, 6, 5, 9, 10, 11, 15, 14, 18, 17, 16, 20, -1 };
const s32 lbl_1_rodata_10D0[16] = { 3, 2, 6, 5, 9, 10, 11, 15, 14, 18, 17, 13, 12, 16, 20, -1 };

/* Collision group of each team. */
const u32 lbl_1_rodata_1110[2] = { 0x100000, 0x200000 };

u32 lbl_1_data_C0[4] = { 0x00B00000, 0x00B00001, 0x00B00006, 0x00AA0031 };
float lbl_1_data_D0 = 980.665f;
const s32 *lbl_1_data_D4[8] = { lbl_1_rodata_750, lbl_1_rodata_778, lbl_1_rodata_7A8, lbl_1_rodata_7E0, lbl_1_rodata_820, lbl_1_rodata_848, lbl_1_rodata_878, lbl_1_rodata_8B0 };
const s32 *lbl_1_data_F4[8] = { lbl_1_rodata_8F0, lbl_1_rodata_918, lbl_1_rodata_948, lbl_1_rodata_980, lbl_1_rodata_9C0, lbl_1_rodata_9E8, lbl_1_rodata_A18, lbl_1_rodata_A50 };
const s32 *lbl_1_data_114[8] = { lbl_1_rodata_A90, lbl_1_rodata_AB8, lbl_1_rodata_AE8, lbl_1_rodata_B20, lbl_1_rodata_B60, lbl_1_rodata_B88, lbl_1_rodata_BB8, lbl_1_rodata_BF0 };
const s32 *lbl_1_data_134[8] = { lbl_1_rodata_C30, lbl_1_rodata_C58, lbl_1_rodata_C88, lbl_1_rodata_CC0, lbl_1_rodata_D00, lbl_1_rodata_D28, lbl_1_rodata_D58, lbl_1_rodata_D90 };
const s32 *lbl_1_data_154[8] = { lbl_1_rodata_DD0, lbl_1_rodata_DF8, lbl_1_rodata_E28, lbl_1_rodata_E60, lbl_1_rodata_EA0, lbl_1_rodata_EC8, lbl_1_rodata_EF8, lbl_1_rodata_F30 };
const s32 *lbl_1_data_174[8] = { lbl_1_rodata_F70, lbl_1_rodata_F98, lbl_1_rodata_FC8, lbl_1_rodata_1000, lbl_1_rodata_1040, lbl_1_rodata_1068, lbl_1_rodata_1098, lbl_1_rodata_10D0 };
const s32 **lbl_1_data_194[6] = { lbl_1_data_D4, lbl_1_data_F4, lbl_1_data_114, lbl_1_data_134, lbl_1_data_154, lbl_1_data_174 };
M754_PTMF lbl_1_data_1AC = { 0, -1, fn_1_8EC8 };
M754_PTMF lbl_1_data_1B8 = { 0, -1, fn_1_9294 };
M754_PTMF lbl_1_data_1C4 = { 0, -1, fn_1_95EC };
void *lbl_1_data_1D0[4] = { NULL, NULL, fn_1_8D10, NULL };

static inline void M754_ColInit(M754_COLOBJ *col)
{
    memset(col, 0, 4);
}

static inline void M754_ColDtor(M754_COLOBJ *col, s16 del)
{
    if (col) {
        if (del > 0) {
            fn_1_37F8(col);
        }
    }
}

static inline void M754_PlayerAInit(M754_PLAYER *this)
{
    M754_PLAYERA *a = &this->a;

    memset(&a->col, 0, 4);
}

static inline void M754_PlayerBInit(M754_PLAYER *this)
{
    M754_PLAYERB *b = &this->b;

    memset(&b->col, 0, 4);
}

static inline void M754_PlayerBDtor(M754_PLAYERB *this, s16 del)
{
    if (this) {
        M754_ColDtor(&this->col, 0);
        if (del > 0) {
            fn_1_37F8(this);
        }
    }
}

static inline void M754_PlayerADtor(M754_PLAYERA *this, s16 del)
{
    if (this) {
        M754_ColDtor(&this->col, 0);
        if (del > 0) {
            fn_1_37F8(this);
        }
    }
}


M754_PLAYER *fn_1_7B68(M754_PLAYER *this, s32 no, s32 camNo)
{
    fn_1_2B8(&this->base, 0x65, 0, 0);
    this->base.vtbl = (M754_VTBL *)lbl_1_data_1D0;
    M754_PlayerAInit(this);
    M754_PlayerBInit(this);
    memset(&this->a, 0, sizeof(M754_PLAYERA));
    memset(&this->b, 0, sizeof(M754_PLAYERB));
    this->a.playerNo = no;
    this->a.camNo = camNo;
    this->a.padNo = GwPlayerConf[no].padNo;
    this->a.curMot = 4;
    fn_1_7DA8(this);
    return this;
}

M754_PLAYERB *fn_1_7C50(M754_PLAYERB *this, s16 del)
{
    if (this) {
        M754_ColDtor(&this->col, 0);
        if (del > 0) {
            fn_1_37F8(this);
        }
    }
    return this;
}

M754_PLAYERA *fn_1_7CA8(M754_PLAYERA *this, s16 del)
{
    if (this) {
        M754_ColDtor(&this->col, 0);
        if (del > 0) {
            fn_1_37F8(this);
        }
    }
    return this;
}

M754_PLAYER *fn_1_7D00(M754_PLAYER *this, s16 del)
{
    if (this) {
        this->base.vtbl = (M754_VTBL *)lbl_1_data_1D0;
        Hu3DLLightKill(this->a.mdlId, this->a.lightId);
        Hu3DModelKill(this->a.mdlId);
        M754_PlayerBDtor(&this->b, 0);
        M754_PlayerADtor(&this->a, 0);
        fn_1_370(&this->base, 0);
        if (del > 0) {
            fn_1_37F8(this);
        }
    }
    return this;
}

void fn_1_7DA8(M754_PLAYER *this)
{
    MGACTOR_PARAM param;
    s32 i;

    param.height = 150.0f;
    param.radius = 50.0f;
    param.param = this->a.camNo;
    param.type = 0;
    param.attr = 0;
    param.narrowHook = (COL_NARROW_HOOK)fn_1_9B7C;
    param.correctHook = NULL;
    this->a.mgPlayer = MgPlayerCreate(this->a.playerNo, &param, 0x10, 1, -0x1F, NULL);
    this->a.mdlId = this->a.mgPlayer->actor->mdlId;
    this->a.charNo = this->a.mgPlayer->charNo;
    MgPlayerVibrateCreate(this->a.mgPlayer);
    Hu3DModelCameraSet(this->a.mdlId, 1 << this->a.camNo);
    MgActorColMaskSet(this->a.mgPlayer->actor, 1 << this->a.camNo);
    this->a.pos.x = 1125.0f;
    this->a.pos.y = 0.0f;
    this->a.pos.z = -2525.0f;
    MgActorPosSet(this->a.mgPlayer->actor, &this->a.pos);
    this->a.prevPos.x = this->a.pos.x;
    this->a.prevPos.y = this->a.pos.y;
    this->a.prevPos.z = this->a.pos.z;
    Hu3DModelLayerSet(this->a.mdlId, 0);
    Hu3DModelShadowSet(this->a.mdlId);
    Hu3DModelAmbSet(this->a.mdlId, 0.5f, 0.5f, 0.5f);
    this->a.lightId = Hu3DLLightCreate(this->a.mdlId, 0.0f, 1000.0f, 100.0f, 0.0f, 0.0f, 1.0f, 0x88, 0x88, 0x88);
    Hu3DLLightInfinitytSet(this->a.mdlId, this->a.lightId);
    Hu3DLLightStaticSet(this->a.mdlId, this->a.lightId, TRUE);
    CharEffectLayerSet(4);
    this->a.col.active = TRUE;
    this->a.col.group = lbl_1_rodata_1110[this->a.camNo];
    this->a.col.type = 2;
    this->a.col.mask = 0;
    this->a.col.hit = 0;
    this->a.col.end.x = 50.0f;
    this->a.col.pos.x = this->a.pos.x;
    this->a.col.pos.y = this->a.pos.y;
    this->a.col.pos.z = this->a.pos.z;
    this->a.colNo = fn_1_6E74(lbl_1_bss_0.colman, &this->a.col);
    for (i = 0; i < 4; i++) {
        this->a.motId[i] = CharMotionCreate(this->a.charNo, lbl_1_data_C0[i]);
    }
    CharMotionDataClose(this->a.charNo);
    this->b.comF = FALSE;
    this->b.cell = this->b.prevCell = 3;
    this->b.col.active = TRUE;
    this->b.col.group = lbl_1_rodata_1110[this->a.camNo];
    this->b.col.type = 2;
    this->b.col.mask = 0xFFFFF;
    this->b.col.hit = 0;
    this->b.col.end.x = 70.0f;
    this->b.col.pos.x = this->a.pos.x;
    this->b.col.pos.y = this->a.pos.y;
    this->b.col.pos.z = this->a.pos.z;
    this->b.colNo = fn_1_6E74(lbl_1_bss_0.colman, &this->b.col);
    {
        M754_PTMF state;

        state = lbl_1_data_1AC;
        this->state = state;
    }
}

/* Plays motion motNo unless it is already playing (forceF restarts it). */
void fn_1_8154(M754_PLAYER *this, u32 motNo, u8 forceF, u8 noLoopF, float shift)
{
    if (this->a.curMot != motNo || forceF) {
        CharModelAttrSet(this->a.charNo, 0x40000002);
        CharMotionShiftSet(this->a.charNo, motNo, 0.0f, shift, (noLoopF == FALSE) ? 0x40000001 : 0);
        this->a.curMot = motNo;
    }
}

static inline void M754_MotSet(M754_PLAYER *this, u32 motNo, u8 forceF, u8 noLoopF, float shift)
{
    if (this->a.curMot != motNo || forceF) {
        CharModelAttrSet(this->a.charNo, 0x40000002);
        CharMotionShiftSet(this->a.charNo, motNo, 0.0f, shift, (noLoopF == FALSE) ? 0x40000001 : 0);
        this->a.curMot = motNo;
    }
}

static inline float M754_TileAngle(M754_STAGE *stage, s32 no)
{
    float angle = stage->w.tile[no].baseRot + stage->w.tile[no].rot;

    fn_1_2B80(&angle);
    return angle;
}

void fn_1_820C(M754_PLAYER *this)
{
    this->a.prevPos.x = this->a.pos.x;
    this->a.prevPos.y = this->a.pos.y;
    this->a.prevPos.z = this->a.pos.z;
    MgActorPosGet(this->a.mgPlayer->actor, &this->a.pos);
    this->a.col.pos.x = this->a.pos.x;
    this->a.col.pos.y = this->a.pos.y;
    this->a.col.pos.z = this->a.pos.z;
    fn_1_841C(this);
}

/* Reads the pad into the player's stick and buttons. */
void fn_1_827C(M754_PLAYER *this)
{
    memset(&this->a.stkX, 0, 0xC);
    this->a.btnDown = HuPadBtnDown[this->a.padNo];
    this->a.btn = HuPadBtn[this->a.padNo];
    this->a.stkX = HuPadStkX[this->a.padNo];
    this->a.stkY = HuPadStkY[this->a.padNo];
}

static inline void M754_PadRead(M754_PLAYER *this)
{
    memset(&this->a.stkX, 0, 0xC);
    this->a.btnDown = HuPadBtnDown[this->a.padNo];
    this->a.btn = HuPadBtn[this->a.padNo];
    this->a.stkX = HuPadStkX[this->a.padNo];
    this->a.stkY = HuPadStkY[this->a.padNo];
}

/* Feeds the stick and buttons to the player (A and B from the pad are dropped). */
void fn_1_836C(M754_PLAYER *this)
{
    MgPlayerPadSet(this->a.mgPlayer, (s8)this->a.stkX, (s8)this->a.stkY,
        this->a.btnDown | (HuPadBtnDown[this->a.mgPlayer->padNo] & ~(PAD_BUTTON_A | PAD_BUTTON_B)),
        this->a.btn | (HuPadBtn[this->a.mgPlayer->padNo] & ~(PAD_BUTTON_A | PAD_BUTTON_B)));
}

static inline void M754_PadSet(M754_PLAYER *this)
{
    MgPlayerPadSet(this->a.mgPlayer, (s8)this->a.stkX, (s8)this->a.stkY,
        this->a.btnDown | (HuPadBtnDown[this->a.mgPlayer->padNo] & ~(PAD_BUTTON_A | PAD_BUTTON_B)),
        this->a.btn | (HuPadBtn[this->a.mgPlayer->padNo] & ~(PAD_BUTTON_A | PAD_BUTTON_B)));
}

/* Turns the player with the stage tile under them. */
void fn_1_841C(M754_PLAYER *this)
{
    s16 cell;
    M754_STAGE *stage;
    float angle;
    float diff;
    float rotY;

    cell = this->a.mgPlayer->actor->colMesh;
    if (cell < 1 || cell >= 21) {
        this->a.cell = -1;
        return;
    }
    cell--;
    angle = M754_TileAngle(lbl_1_bss_0.stage, cell);
    if (cell != this->a.cell) {
        this->a.cell = cell;
        this->a.cellAngle = angle;
        return;
    }
    diff = angle - this->a.cellAngle;
    MgActorRotYGet(this->a.mgPlayer->actor, &rotY);
    rotY += diff;
    fn_1_2B80(&rotY);
    MgActorRotYSet(this->a.mgPlayer->actor, rotY);
    this->a.cell = cell;
    this->a.cellAngle = angle;
}

const HuVecF lbl_1_rodata_1148 = { 0.0f, 1.0f, 0.0f };

/* Moves the player's camera and shadow by how far the player moved. */
void fn_1_8570(M754_PLAYER *this)
{
    HuVecF move;
    HuVecF shadowPos;
    HuVecF shadowTarget;
    HuVecF up;

    PSVECSubtract(&this->a.pos, &this->a.prevPos, &move);
    move.y = 0.0f;
    fn_1_4958(move, move, this->a.camNo);
    shadowPos = this->a.shadowPos;
    shadowTarget = this->a.shadowTarget;
    up = lbl_1_rodata_1148;
    PSVECAdd(&shadowPos, &move, &shadowPos);
    PSVECAdd(&shadowTarget, &move, &shadowTarget);
    Hu3DShadowMultiPosSet(&shadowPos, &up, &shadowTarget, 1 << this->a.camNo);
    this->a.shadowPos.x = shadowPos.x;
    this->a.shadowPos.y = shadowPos.y;
    this->a.shadowPos.z = shadowPos.z;
    this->a.shadowTarget.x = shadowTarget.x;
    this->a.shadowTarget.y = shadowTarget.y;
    this->a.shadowTarget.z = shadowTarget.z;
}

static inline void M754_CamFollow(M754_PLAYER *this)
{
    HuVecF move;
    HuVecF shadowPos;
    HuVecF shadowTarget;
    HuVecF up;

    PSVECSubtract(&this->a.pos, &this->a.prevPos, &move);
    move.y = 0.0f;
    fn_1_4958(move, move, this->a.camNo);
    shadowPos = this->a.shadowPos;
    shadowTarget = this->a.shadowTarget;
    up = lbl_1_rodata_1148;
    PSVECAdd(&shadowPos, &move, &shadowPos);
    PSVECAdd(&shadowTarget, &move, &shadowTarget);
    Hu3DShadowMultiPosSet(&shadowPos, &up, &shadowTarget, 1 << this->a.camNo);
    this->a.shadowPos.x = shadowPos.x;
    this->a.shadowPos.y = shadowPos.y;
    this->a.shadowPos.z = shadowPos.z;
    this->a.shadowTarget.x = shadowTarget.x;
    this->a.shadowTarget.y = shadowTarget.y;
    this->a.shadowTarget.z = shadowTarget.z;
}

/* Keeps the player behind the far wall of the course. */
void fn_1_86D0(M754_PLAYER *this)
{
    if (this->a.pos.z < -2030.0f) {
        this->a.pos.z = -2030.0f;
        MgActorPosSetRaw(this->a.mgPlayer->actor, &this->a.pos);
    }
}

static inline void M754_WallClamp(M754_PLAYER *this)
{
    if (this->a.pos.z < -2030.0f) {
        this->a.pos.z = -2030.0f;
        MgActorPosSetRaw(this->a.mgPlayer->actor, &this->a.pos);
    }
}

static inline HuVecF M754_TileCenter(M754_STAGE *stage, s32 no)
{
    return stage->w.tile[no].pos;
}

static inline void M754_VecCopy(HuVecF *dst, HuVecF *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline float M754_Atan2f(float y, float x)
{
    return atan2(y, x);
}

static inline float M754_Fabsf(float x)
{
    return fabs(x);
}

/* Carries the player along with the turning tile they stand on. */
void fn_1_8730(M754_PLAYER *this)
{
    HuVecF pos;
    HuVecF center;
    HuVecF dir;
    HuVecF norm;
    HuVecF ofs;
    HuVecF tmp;
    s32 i;
    float angle;
    float rot;
    float diff;
    float dist;

    if (this->a.col.hit & 0xFFFFF) {
        pos = this->a.pos;
        for (i = 0; i < 20; i++) {
            if (this->a.col.hit & lbl_1_rodata_1438[i]) {
                break;
            }
        }
        rot = M754_TileAngle(lbl_1_bss_0.stage, i);
        fn_1_2B80(&rot);
        tmp = M754_TileCenter(lbl_1_bss_0.stage, i);
        M754_VecCopy(&center, &tmp);
        PSVECSubtract(&pos, &center, &dir);
        dir.y = 0.0f;
        dist = PSVECMag(&dir);
        PSVECNormalize(&dir, &norm);
        angle = 57.29578f * M754_Atan2f(norm.x, norm.z);
        fn_1_2B80(&angle);
        diff = angle - rot;
        if (diff > 180.0f) {
            diff -= 360.0f;
        }
        else if (diff < -180.0f) {
            diff += 360.0f;
        }
        if (!(diff >= -22.0f && diff <= 22.0f)) {
            if (dist > 170.0f) {
                PSVECScale(&norm, &ofs, 250.0f);
                PSVECAdd(&center, &ofs, &pos);
                PSVECSubtract(&pos, &this->a.prevPos, &dir);
                dist = PSVECMag(&dir);
                if (dist > 5.6f) {
                    PSVECNormalize(&dir, &norm);
                    PSVECScale(&norm, &ofs, 5.6f);
                    PSVECAdd(&this->a.prevPos, &ofs, &pos);
                }
            }
            else if (dist > 2.0f && dist <= 170.0f) {
                PSVECScale(&norm, &ofs, 2.0f);
                PSVECAdd(&center, &ofs, &pos);
                PSVECSubtract(&pos, &this->a.prevPos, &dir);
                dist = PSVECMag(&dir);
                if (dist > 5.6f) {
                    PSVECNormalize(&dir, &norm);
                    PSVECScale(&norm, &ofs, 5.6f);
                    PSVECAdd(&this->a.prevPos, &ofs, &pos);
                }
            }
        }
        MgActorPosSetRaw(this->a.mgPlayer->actor, &pos);
        this->a.pos.x = pos.x;
        this->a.pos.y = pos.y;
        this->a.pos.z = pos.z;
    }
}

/* Turns the player model toward angle by speed a frame; TRUE once it gets there. */
u8 fn_1_8B5C(M754_PLAYER *this, float angle, float speed)
{
    u8 doneF;
    float rot;
    float diff;
    float absDiff;

    rot = this->a.rotY;
    diff = angle - rot;
    absDiff = M754_Fabsf(diff);
    doneF = FALSE;
    if (absDiff > 180.0f) {
        absDiff = 360.0f - absDiff;
        if (diff > 0.0f) {
            absDiff *= -1.0f;
        }
        diff = absDiff;
    }
    if (diff > 0.0f) {
        diff -= speed;
        if (diff < 0.0f) {
            rot = angle;
            doneF = TRUE;
        }
        else {
            rot += speed;
        }
    }
    else {
        diff += speed;
        if (diff > 0.0f) {
            rot = angle;
            doneF = TRUE;
        }
        else {
            rot -= speed;
        }
    }
    fn_1_2B80(&rot);
    Hu3DModelRotSet(this->a.mdlId, 0.0f, rot, 0.0f);
    this->a.rotY = rot;
    return doneF;
}

static inline u8 M754_TurnTo(M754_PLAYER *this, float angle, float speed)
{
    u8 doneF;
    float rot;
    float diff;
    float absDiff;

    rot = this->a.rotY;
    diff = angle - rot;
    absDiff = M754_Fabsf(diff);
    doneF = FALSE;
    if (absDiff > 180.0f) {
        absDiff = 360.0f - absDiff;
        if (diff > 0.0f) {
            absDiff *= -1.0f;
        }
        diff = absDiff;
    }
    if (diff > 0.0f) {
        diff -= speed;
        if (diff < 0.0f) {
            rot = angle;
            doneF = TRUE;
        }
        else {
            rot += speed;
        }
    }
    else {
        diff += speed;
        if (diff > 0.0f) {
            rot = angle;
            doneF = TRUE;
        }
        else {
            rot -= speed;
        }
    }
    fn_1_2B80(&rot);
    Hu3DModelRotSet(this->a.mdlId, 0.0f, rot, 0.0f);
    this->a.rotY = rot;
    return doneF;
}

static inline void M754_CellTurn(M754_PLAYER *this)
{
    s16 cell;
    M754_STAGE *stage;
    float angle;
    float diff;
    float rotY;

    cell = this->a.mgPlayer->actor->colMesh;
    if (cell < 1 || cell >= 21) {
        this->a.cell = -1;
        return;
    }
    cell--;
    angle = M754_TileAngle(lbl_1_bss_0.stage, cell);
    if (cell != this->a.cell) {
        this->a.cell = cell;
        this->a.cellAngle = angle;
        return;
    }
    diff = angle - this->a.cellAngle;
    MgActorRotYGet(this->a.mgPlayer->actor, &rotY);
    rotY += diff;
    fn_1_2B80(&rotY);
    MgActorRotYSet(this->a.mgPlayer->actor, rotY);
    this->a.cell = cell;
    this->a.cellAngle = angle;
}

/* The player's per-frame update: follows the actor, then runs the current state. */
void fn_1_8D10(M754_PLAYER *this)
{
    this->a.prevPos.x = this->a.pos.x;
    this->a.prevPos.y = this->a.pos.y;
    this->a.prevPos.z = this->a.pos.z;
    MgActorPosGet(this->a.mgPlayer->actor, &this->a.pos);
    this->a.col.pos.x = this->a.pos.x;
    this->a.col.pos.y = this->a.pos.y;
    this->a.col.pos.z = this->a.pos.z;
    M754_CellTurn(this);
    if (fn_1_C6A8(&this->state)) {
        ((void (*)(M754_PLAYER *))this->state.func)((M754_PLAYER *)((u8 *)this + this->state.thisOfs));
    }
}

static inline void M754_GameReadySet(M754_GAME *game, s32 camNo)
{
    game->unk27E |= 1 << camNo;
}

static inline s32 M754_GameRouteGet(M754_STAGE *stage)
{
    return stage->w.route;
}

/* State: the walk onto the course at the start. */
void fn_1_8EC8(M754_PLAYER *this)
{
    HuVecF camPos;
    HuVecF camUp;
    HuVecF camTarget;
    s32 frame;

    frame = MgSeqFrameNoGet();
    MgPlayerPadSet(this->a.mgPlayer, 0, 0, HuPadBtnDown[this->a.mgPlayer->padNo] & ~(PAD_BUTTON_A | PAD_BUTTON_B),
        HuPadBtn[this->a.mgPlayer->padNo] & ~(PAD_BUTTON_A | PAD_BUTTON_B));
    switch (MgSeqModeGet()) {
        case 2:
            switch (this->a.mode) {
                case 0:
                    if (frame > 270) {
                        Hu3DCameraPosGet(1 << this->a.camNo, &camPos, &camUp, &camTarget);
                        fn_1_4864(this->a.camNo);
                        MgPlayerComStkOn(this->a.mgPlayer);
                        this->a.shadowPos.x = 1125.0f;
                        this->a.shadowPos.y = 10000.0f;
                        this->a.shadowPos.z = -2525.0f;
                        this->a.shadowTarget.x = 1125.0f;
                        this->a.shadowTarget.y = 0.0f;
                        this->a.shadowTarget.z = -2525.1f;
                        this->a.mode++;
                    }
                    break;
                case 1: {
                    HuVecF goal = { 1125.0f, 0.0f, -2000.0f };

                    if (MgActorVecChase(this->a.mgPlayer, &goal, 6.0f, 5.0f) == TRUE) {
                        MgPlayerComStkOff(this->a.mgPlayer);
                        MgActorRotYSet(this->a.mgPlayer->actor, 0.0f);
                        M754_GameReadySet(lbl_1_bss_0.game, this->a.camNo);
                        this->a.mode++;
                    }
                    M754_CamFollow(this);
                    break;
                }
            }
            break;
        case 5:
            if (this->b.comF) {
                s32 variantOfs[2] = { 0, 4 };
                s32 ofs = variantOfs[this->b.slot];

                this->b.route = M754_GameRouteGet(lbl_1_bss_0.stage);
                this->b.variant = ofs + (3 - this->b.comDif);
            }
            {
                M754_PTMF state;

                state = lbl_1_data_1B8;
                this->state = state;
            }
            break;
    }
}

/* State: the race. */
void fn_1_9294(M754_PLAYER *this)
{
    if (this->b.comF == TRUE) {
        fn_1_9B84(this);
    }
    else {
        M754_PadRead(this);
    }
    M754_WallClamp(this);
    fn_1_8730(this);
    M754_CamFollow(this);
    M754_PadSet(this);
    if (MgSeqModeGet() != 5) {
        this->a.mode = 0;
        {
            M754_PTMF state;

            state = lbl_1_data_1C4;
            this->state = state;
        }
    }
}

void fn_1_95E8(M754_PLAYER *this) { }

static inline s16 M754_GameWinnerGet(M754_GAME *game)
{
    return game->winner;
}

static inline void M754_CamStop(s32 camNo)
{
    lbl_1_bss_28.cam[camNo].stopF = TRUE;
}

/* State: the finish and the win or lose pose. */
void fn_1_95EC(M754_PLAYER *this)
{
    memset(&this->a.stkX, 0, 0xC);
    M754_PadSet(this);
    switch (MgSeqModeGet()) {
        case 6:
        case 7:
            switch (this->a.mode) {
                case 0:
                    if (this->a.camNo == M754_GameWinnerGet(lbl_1_bss_0.game)) {
                        MgPlayerComStkOn(this->a.mgPlayer);
                        this->a.mode++;
                    }
                    else {
                        MgPlayerDespawn(this->a.mgPlayer);
                        M754_MotSet(this, this->a.motId[1], TRUE, FALSE, 4.0f);
                        this->a.rotY = this->a.mgPlayer->actor->rotY;
                        fn_1_2B80(&this->a.rotY);
                        this->a.mode = 0x100;
                        M754_CamStop(this->a.camNo);
                    }
                    break;
                case 1: {
                    HuVecF goal = { -1125.0f, 0.0f, 2268.0f };

                    if (MgActorVecChase(this->a.mgPlayer, &goal, 6.0f, 5.0f) == TRUE) {
                        MgPlayerComStkOff(this->a.mgPlayer);
                        MgActorRotYSet(this->a.mgPlayer->actor, 180.0f);
                        this->a.mode++;
                    }
                    break;
                }
                case 0x100:
                    if (M754_TurnTo(this, 180.0f, 3.0f)) {
                        M754_MotSet(this, this->a.motId[0], TRUE, FALSE, 4.0f);
                        this->a.mode++;
                    }
                    break;
            }
            break;
        case 8:
            if (MgSeqFrameNoGet() == 0) {
                MgPlayerDespawn(this->a.mgPlayer);
                if (this->a.camNo == M754_GameWinnerGet(lbl_1_bss_0.game)) {
                    M754_MotSet(this, this->a.motId[2], TRUE, TRUE, 4.0f);
                }
                else {
                    M754_MotSet(this, this->a.motId[3], TRUE, TRUE, 4.0f);
                }
            }
            break;
    }
}

/* Narrow-phase hook for the player's actor: always collides. */
s32 fn_1_9B7C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    return 1;
}

/* The computer player's turn. */
void fn_1_9B84(M754_PLAYER *this)
{
    fn_1_9D3C(this);
    fn_1_9D70(this);
    fn_1_9BDC(this);
    fn_1_A5CC(this);
    fn_1_A1AC(this);
    fn_1_AAE0(this);
}

/* Picks the next cell of the computer's route. */
void fn_1_9BDC(M754_PLAYER *this)
{
    s16 cell;

    if (!this->b.moveF) {
        cell = lbl_1_data_194[this->b.route][this->b.variant][this->b.step];
        if (cell != -1) {
            HuVecF target = { 0.0f, 0.0f, 0.0f };

            target.x = -1125.0f + 750.0f * (cell % 4);
            target.z = -1500.0f + 750.0f * (cell / 4);
            this->b.target.x = target.x;
            this->b.target.y = target.y;
            this->b.target.z = target.z;
            this->b.prevCell = this->b.cell;
            this->b.cell = cell;
            this->b.moveF = TRUE;
        }
    }
}

void fn_1_9D3C(M754_PLAYER *this)
{
    memset(&this->b.stkX, 0, 0xC);
}

/* Counts the computer's timers down and checks whether it reached its target cell. */
void fn_1_9D70(M754_PLAYER *this)
{
    this->b.col.pos.x = this->a.pos.x;
    this->b.col.pos.y = this->a.pos.y;
    this->b.col.pos.z = this->a.pos.z;
    if (this->b.time > 0.0f) {
        if ((this->b.time -= 1.0f / 60.0f) < 0.0f) {
            this->b.time = 0.0f;
        }
    }
    if (this->b.wait > 0.0f) {
        if ((this->b.wait -= 1.0f / 60.0f) < 0.0f) {
            this->b.wait = 0.0f;
        }
    }
    if (this->b.moveF) {
        HuVecF pos = this->a.pos;
        HuVecF target = this->b.target;
        HuVecF dir;

        pos.y = 0.0f;
        PSVECSubtract(&target, &pos, &dir);
        if (lbl_1_rodata_740[this->b.comDif] > PSVECMag(&dir)) {
            this->b.moveF = FALSE;
            this->b.step++;
            if (this->b.wait <= 0.0f && lbl_1_rodata_720[this->b.comDif] < frand() % 100) {
                this->b.wait += lbl_1_rodata_730[this->b.comDif] + frandf();
            }
            this->b.wait2F = this->b.waitF = FALSE;
        }
    }
}

/* Turns the computer's stick a fifth of the way toward where it points. */
void fn_1_9F80(M754_PLAYER *this)
{
    HuVecF stk = { 0.0f, 0.0f, 0.0f };
    float angle;
    float target;
    float diff;
    float absDiff;
    float mag;

    stk.x = this->b.stkX;
    stk.z = this->b.stkY;
    angle = this->b.angle;
    target = 57.29578f * M754_Atan2f(stk.z, stk.x);
    diff = target - angle;
    absDiff = M754_Fabsf(diff);
    mag = PSVECMag(&stk);
    if (absDiff > 180.0f) {
        absDiff = 360.0f - absDiff;
        if (diff > 0.0f) {
            absDiff *= -1.0f;
        }
        diff = absDiff;
    }
    diff *= 0.2f;
    angle += diff;
    fn_1_2B80(&angle);
    this->b.angle = angle;
    this->b.stkX = mag * HuCos(angle);
    this->b.stkY = mag * HuSin(angle);
}

static inline void M754_ComStkTurn(M754_PLAYER *this)
{
    HuVecF stk = { 0.0f, 0.0f, 0.0f };
    float angle;
    float target;
    float diff;
    float absDiff;
    float mag;

    stk.x = this->b.stkX;
    stk.z = this->b.stkY;
    angle = this->b.angle;
    target = 57.29578f * M754_Atan2f(stk.z, stk.x);
    diff = target - angle;
    absDiff = M754_Fabsf(diff);
    mag = PSVECMag(&stk);
    if (absDiff > 180.0f) {
        absDiff = 360.0f - absDiff;
        if (diff > 0.0f) {
            absDiff *= -1.0f;
        }
        diff = absDiff;
    }
    diff *= 0.2f;
    angle += diff;
    fn_1_2B80(&angle);
    this->b.angle = angle;
    this->b.stkX = mag * HuCos(angle);
    this->b.stkY = mag * HuSin(angle);
}

/* Steers the computer toward its target cell (stick relative to its camera). */
void fn_1_A1AC(M754_PLAYER *this)
{
    HuVecF dir;
    HuVecF norm;
    float angle;
    float mag;

    if (!this->b.moveF) {
        return;
    }
    if (this->b.time > 0.0f) {
        return;
    }
    PSVECSubtract(&this->b.target, &this->a.pos, &dir);
    dir.y = 0.0f;
    PSVECNormalize(&dir, &norm);
    angle = 57.29578f * M754_Atan2f(norm.x, norm.z);
    mag = PSVECMag(&dir);
    angle += CRotM[this->a.camNo].y;
    fn_1_2B80(&angle);
    dir.x = mag * HuCos(angle);
    dir.z = mag * HuSin(angle);
    this->b.stkX = 5.6f * dir.x;
    this->b.stkY = 5.6f * dir.z;
    if (this->b.wait > 0.0f) {
        fn_1_2F2C(&this->b.stkX, &this->b.stkY, 33.600002f);
    }
    else {
        fn_1_2F2C(&this->b.stkX, &this->b.stkY, 56.0f);
    }
    M754_ComStkTurn(this);
}

/* Makes the computer wait now and then when a turning tile is in its way. */
void fn_1_A5CC(M754_PLAYER *this)
{
    s32 i;
    HuVecF pos;
    HuVecF center;
    HuVecF dir;
    HuVecF norm;
    HuVecF tmp;
    float angle;
    float rot;
    float dist;
    float diff;

    if (!this->b.moveF) {
        return;
    }
    if (this->b.time > 0.0f) {
        return;
    }
    if (!(this->b.col.hit & 0xFFFFF)) {
        return;
    }
    for (i = 0; i < 20; i++) {
        if (this->b.col.hit & lbl_1_rodata_1438[i]) {
            break;
        }
    }
    tmp = M754_TileCenter(lbl_1_bss_0.stage, i);
    M754_VecCopy(&center, &tmp);
    PSVECSubtract(&this->b.target, &center, &dir);
    dist = PSVECMag(&dir);
    if (dist < 10.0f) {
        pos.x = this->a.pos.x;
        pos.y = this->a.pos.y;
        pos.z = this->a.pos.z;
        PSVECSubtract(&pos, &center, &dir);
        dir.y = 0.0f;
        if (PSVECMag(&dir) < 170.0f) {
            return;
        }
    }
    else {
        pos.x = this->a.pos.x;
        pos.y = this->a.pos.y;
        pos.z = this->a.pos.z;
        PSVECSubtract(&pos, &center, &dir);
        dir.y = 0.0f;
        if (PSVECMag(&dir) > 170.0f) {
            if (!this->b.waitF) {
                if (this->b.wait <= 0.0f && lbl_1_rodata_720[this->b.comDif] < 100.0f * frandf()) {
                    this->b.wait += lbl_1_rodata_730[this->b.comDif] + frandf();
                }
                this->b.waitF = TRUE;
            }
            return;
        }
    }
    pos.x = this->b.target.x;
    pos.y = this->b.target.y;
    pos.z = this->b.target.z;
    PSVECSubtract(&pos, &center, &dir);
    dir.y = 0.0f;
    PSVECNormalize(&dir, &norm);
    angle = 57.29578f * M754_Atan2f(norm.x, norm.z);
    fn_1_2B80(&angle);
    rot = M754_TileAngle(lbl_1_bss_0.stage, i);
    fn_1_2B80(&rot);
    diff = angle - rot;
    if (diff > 180.0f) {
        diff -= 360.0f;
    }
    else if (diff < -180.0f) {
        diff += 360.0f;
    }
    if (diff >= -50.0f && diff <= 50.0f) {
        return;
    }
    if (!this->b.wait2F) {
        if (this->b.wait <= 0.0f && lbl_1_rodata_720[this->b.comDif] < 100.0f * frandf()) {
            this->b.wait += lbl_1_rodata_730[this->b.comDif] + frandf();
        }
        this->b.wait2F = TRUE;
    }
    else {
        this->b.time += 1.0f / 60.0f;
    }
}

void fn_1_AAE0(M754_PLAYER *this)
{
    this->a.stkX = this->b.stkX;
    this->a.stkY = this->b.stkY;
    this->a.btnDown = this->b.btnDown;
    this->a.btn = this->b.btn;
}

/* Static initializer: gravity per frame squared. */
void fn_1_AB04(void)
{
    lbl_1_bss_160 = (1.0f / 60.0f) * ((1.0f / 60.0f) * lbl_1_data_D0);
}

__declspec(section ".ctors") static void (*const lbl_1_ctors_4)(void) = fn_1_AB04;
