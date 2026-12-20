#include "REL/m723dll.h"

/* The players. The solo player steers the boat with the stick; the three team players
   (from fn_1_B224) chase it. Each class has a computer brain and a static init. */

/* Chance (out of 100) that the computer looks for a way out, by difficulty. */
const float lbl_1_rodata_1060[4] = { 30.0f, 60.0f, 90.0f, 100.0f };
/* Computer timing by difficulty: shortest wait, longest wait, time spent moving. */
const float lbl_1_rodata_1070[4][3] = {
    { 0.0f, 0.5f, 0.5f },
    { 0.5f, 1.0f, 0.5f },
    { 1.0f, 1.5000001f, 0.5f },
    { 30.000002f, 30.000002f, 0.0f },
};

/* The solo player's motions. */
unsigned int lbl_1_data_140[6] = { 0xB00000, 0xB00018, 0xAA009B, 0xB0001B, 0xB00006, 0 };
float lbl_1_data_158 = 980.665f;
/* Three routes round the pool, four points each (filled by fn_1_AD98). */
HuVecF lbl_1_data_15C[4] = { { 0.0f, 0.0f, 0.0f } };
HuVecF lbl_1_data_18C[4] = { { 0.0f, 0.0f, 0.0f } };
HuVecF lbl_1_data_1BC[4] = { { 0.0f, 0.0f, 0.0f } };
HuVecF *lbl_1_data_1EC[3] = { lbl_1_data_15C, lbl_1_data_18C, lbl_1_data_1BC };
M723_PTMF lbl_1_data_1F8 = { 0, -1, fn_1_9AD8 };
char lbl_1_data_204[] = "mg723-null_IN2";
M723_PTMF lbl_1_data_214 = { 0, -1, fn_1_9B94 };
M723_PTMF lbl_1_data_220 = { 0, -1, fn_1_9E1C };
char lbl_1_data_22C[] = "mg723-null-1p";
M723_VTBL lbl_1_data_23C = { NULL, NULL, { fn_1_9A60 } };

float lbl_1_bss_E0;
float lbl_1_bss_E4;
float lbl_1_bss_E8;

extern const float lbl_1_rodata_12C8[2];
extern const float lbl_1_rodata_12D0[2];

static inline void M723_SoloStateSet(M723_SOLO *this, M723_PTMF state)
{
    this->state = state;
}

static inline s16 M723_GameMdlGet(M723_GAME *game, s32 no)
{
    return game->base.obj->mdlId[no];
}

static inline u8 M723_GameUnk1D(M723_GAME *game)
{
    return game->unk1D;
}

static inline u8 M723_GameUnk1E(M723_GAME *game)
{
    return game->unk1E;
}

static inline HuVecF M723_BoatPos(M723_BOAT *boat)
{
    return boat->w.ridePos;
}

static inline HuVecF M723_BoatComPos(M723_BOAT *boat)
{
    return boat->w.pos;
}

static inline float M723_BoatVelY(M723_BOAT *boat)
{
    return boat->w.velY;
}

static inline float M723_BoatVelZ(M723_BOAT *boat)
{
    return boat->w.velZ;
}

M723_SOLO *fn_1_9420(M723_SOLO *this, s32 playerNo, s16 grpNo)
{
    fn_1_3A0(&this->base, 0x68, 0, 0);
    this->base.vtbl = &lbl_1_data_23C;
    memset(&this->playerNo, 0, 0x3C);
    memset(&this->com, 0, sizeof(M723_SOLOCOM));
    this->playerNo = playerNo;
    this->grpNo = (s16)grpNo;
    this->padNo = GwPlayerConf[(s16)playerNo].padNo;
    this->curMot = 5;
    fn_1_9554(this);
    return this;
}

M723_SOLO *fn_1_94DC(M723_SOLO *this, s16 del)
{
    if (this) {
        this->base.vtbl = &lbl_1_data_23C;
        Hu3DLLightKill(this->mdl, this->lightId);
        Hu3DModelKill(this->mdl);
        fn_1_458(&this->base, 0);
        if (del > 0) {
            fn_1_3AE4(this);
        }
    }
    return this;
}

/* Makes the model on the boat. */
void fn_1_9554(M723_SOLO *this)
{
    Mtx mtx;
    HuVecF pos;
    s16 stageMdl;
    HuVecF *target;

    this->charNo = GwPlayerConf[this->playerNo].charNo;
    this->mdl = CharModelMotListCreate(this->charNo, 8, lbl_1_data_140, this->motId);
    stageMdl = M723_GameMdlGet(lbl_1_bss_0.game, 26);
    Hu3DModelObjMtxGet(stageMdl, lbl_1_data_204, mtx);
    Hu3DMtxTransGet(mtx, &pos);
    Hu3DModelPosSetV(this->mdl, &pos);
    Hu3DModelRotSet(this->mdl, 0.0f, 0.0f, 0.0f);
    this->stageMdl = stageMdl;
    this->pos.x = pos.x;
    this->pos.y = pos.y;
    this->pos.z = pos.z;
    fn_1_97A8(this, this->motId[2], 1, 0, 4.0f);
    Hu3DModelAttrSet(this->mdl, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(this->mdl, 3);
    Hu3DModelShadowSet(this->mdl);
    Hu3DModelAmbSet(this->mdl, 1.0f, 1.0f, 1.0f);
    this->lightId = Hu3DLLightCreate(this->mdl, 0.0f, 1000.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0xC0, 0xC0, 0xC0);
    Hu3DLLightInfinitytSet(this->mdl, this->lightId);
    Hu3DLLightStaticSet(this->mdl, this->lightId, TRUE);
    CharEffectLayerSet(6);
    target = lbl_1_data_1EC[0];
    this->com.target.x = target->x;
    this->com.target.y = target->y;
    this->com.target.z = target->z;
    this->com.activeF = FALSE;
    M723_SoloStateSet(this, lbl_1_data_1F8);
}

static inline void M723_SoloMotSet(M723_SOLO *this, u32 mot, u8 forceF, u8 noLoopF, float shift)
{
    u32 attr;

    if (this->curMot != mot || forceF) {
        CharModelAttrSet(this->charNo, HU3D_MOTATTR_PAUSE);
        if (!noLoopF) {
            attr = HU3D_MOTATTR_LOOP;
        } else {
            attr = 0;
        }
        CharMotionShiftSet(this->charNo, mot, 0.0f, shift, attr);
        this->curMot = mot;
    }
}

void fn_1_97A8(M723_SOLO *this, u32 mot, u8 forceF, u8 noLoopF, float shift)
{
    M723_SoloMotSet(this, mot, forceF, noLoopF, shift);
}

static inline void M723_SoloPadRead(M723_SOLO *this)
{
    memset(&this->pad, 0, sizeof(M723_PAD));
    this->pad.btnDown = HuPadBtnDown[this->padNo];
    this->pad.btn = HuPadBtn[this->padNo];
    this->pad.stkX = HuPadStkX[this->padNo];
    this->pad.stkY = HuPadStkY[this->padNo];
}

void fn_1_985C(M723_SOLO *this)
{
    M723_SoloPadRead(this);
}

/* Paddles: the stick turns, A pushes ahead. */
static inline void M723_SoloRow(M723_SOLO *this)
{
    float z = (0.7f * this->pad.stkX) / 56.0f;
    float y = 0.5f * (u8)((this->pad.btn & PAD_BUTTON_A) != 0);
    float x = 0.0f;
    HuVecF force;

    force.x = x;
    force.y = y;
    force.z = z;
    fn_1_F654(lbl_1_bss_0.boat, force);
}

void fn_1_994C(M723_SOLO *this)
{
    M723_SoloRow(this);
}

void fn_1_9A60(M723_SOLO *this)
{
    if (fn_1_15CD4(&this->state)) {
        ((void (*)(M723_SOLO *))this->state.func)((M723_SOLO *)((u8 *)this + this->state.thisOfs));
    }
    Hu3DModelRotSet(this->mdl, 0.0f, this->rotY, 0.0f);
    Hu3DModelPosSetV(this->mdl, &this->pos);
}

/* Waits for the start, riding the boat. */
void fn_1_9AD8(M723_SOLO *this)
{
    HuVecF pos;

    switch (MgSeqModeGet()) {
        case 5:
            this->mode = 0;
            M723_SoloStateSet(this, lbl_1_data_214);
            break;
    }
    pos = M723_BoatPos(lbl_1_bss_0.boat);
    this->pos.x = pos.x;
    this->pos.y = pos.y;
    this->pos.z = pos.z;
}

/* The game: steer by pad or by the computer brain. */
void fn_1_9B94(M723_SOLO *this)
{
    HuVecF pos;

    if (this->com.comF == 1) {
        fn_1_A1F4(this);
    } else {
        M723_SoloPadRead(this);
    }
    M723_SoloRow(this);
    pos = M723_BoatPos(lbl_1_bss_0.boat);
    this->pos.x = pos.x;
    this->pos.y = pos.y;
    this->pos.z = pos.z;
    if (MgSeqModeGet() != 5) {
        this->mode2 = 0;
        M723_SoloStateSet(this, lbl_1_data_220);
    }
}

void fn_1_9E18(M723_SOLO *this)
{
}

/* The end: climbs out on a win or falls in on a loss. */
void fn_1_9E1C(M723_SOLO *this)
{
    HuVecF pos;
    s16 stageMdl;

    switch (MgSeqModeGet()) {
        case 6:
            break;
        case 7:
            switch (this->mode2) {
                case 0:
                    if (M723_GameUnk1D(lbl_1_bss_0.game) == 0) {
                        this->mode2++;
                    } else {
                        this->mode2 = 0x100;
                    }
                    break;
                case 1:
                    if (M723_GameUnk1E(lbl_1_bss_0.game) == 1) {
                        stageMdl = M723_GameMdlGet(lbl_1_bss_0.game, 51);
                        Hu3DModelObjPosGet(stageMdl, lbl_1_data_22C, &pos);
                        M723_SoloMotSet(this, this->motId[0], 1, 0, 4.0f);
                        this->pos.x = pos.x;
                        this->pos.y = pos.y;
                        this->pos.z = pos.z;
                        this->rotY = -90.0f;
                        this->mode2++;
                    }
                    break;
                case 0x100:
                    if (M723_GameUnk1E(lbl_1_bss_0.game) == 1) {
                        M723_SoloMotSet(this, this->motId[3], 1, 0, 4.0f);
                        this->mode2++;
                    }
                    break;
            }
            break;
        case 8:
            if (MgSeqFrameNoGet() == 0 && M723_GameUnk1D(lbl_1_bss_0.game) == 0) {
                M723_SoloMotSet(this, this->motId[4], 1, 1, 4.0f);
            }
            break;
    }
    if (M723_GameUnk1E(lbl_1_bss_0.game) == 0) {
        pos = M723_BoatPos(lbl_1_bss_0.boat);
        this->pos.x = pos.x;
        this->pos.y = pos.y;
        this->pos.z = pos.z;
    } else if (M723_GameUnk1D(lbl_1_bss_0.game) == 1) {
        pos = M723_BoatPos(lbl_1_bss_0.boat);
        this->pos.x = pos.x;
        this->pos.y = pos.y;
        this->pos.z = pos.z;
        this->rotY += 6.0000005f;
        this->pos.x -= 200.0f;
        this->pos.y -= 80.0f;
        Hu3DModelLayerSet(this->mdl, 1);
    }
}

/* Computer: one frame. */
void fn_1_A1F4(M723_SOLO *this)
{
    fn_1_AD40(this);
    fn_1_A838(this);
    if (!fn_1_A258(this)) {
        fn_1_A684(this);
    }
    fn_1_A728(this);
    fn_1_AD74(this);
}

/* Computer: when a team player comes close, picks a spot away from them. */
u8 fn_1_A258(M723_SOLO *this)
{
    HuVecF away[3];
    HuVecF pos;
    HuVecF swimPos;
    HuVecF dir;
    HuVecF target;
    s32 num;
    s32 i;
    s32 j;
    float dist;
    float push;

    if (lbl_1_rodata_1060[this->com.comDif] < 100.0f * frandf()) {
        return 0;
    }
    pos = this->com.pos;
    num = 0;
    pos.y += 100.0f;
    pos.x = 0.0f;
    for (i = 0; i < 3; i++) {
        if (!lbl_1_bss_0.team[i]->outF && fn_1_E244(lbl_1_bss_0.swim[i], &swimPos)) {
            swimPos.x = 0.0f;
            PSVECSubtract(&pos, &swimPos, &dir);
            dist = PSVECMag(&dir);
            if (dist < 300.0f && this->com.speed >= 8.0f) {
                continue;
            }
            if (dist < 300.0f) {
                PSVECNormalize(&dir, &dir);
                push = 400.0f - dist;
                PSVECScale(&dir, &dir, push);
                away[num++] = dir;
            }
        }
    }
    if (num == 0) {
        this->com.fleeF = FALSE;
        return 0;
    }
    target.x = target.y = target.z = 0.0f;
    for (j = 0; j < num; j++) {
        PSVECAdd(&away[j], &target, &target);
    }
    PSVECNormalize(&target, &target);
    PSVECScale(&target, &target, 1200.0f);
    PSVECAdd(&pos, &target, &target);
    target.y -= 100.0f;
    if (target.y < 200.0f + lbl_1_rodata_12C8[0] || target.y > lbl_1_rodata_12C8[1] - 200.0f
        || target.z < 200.0f + lbl_1_rodata_12D0[0] || target.z > lbl_1_rodata_12D0[1] - 200.0f) {
        HuVecF center = { 0.0f, 0.0f, 0.0f };

        center.y = lbl_1_rodata_12C8[0] + lbl_1_bss_E4 * 0.5f;
        center.z = lbl_1_rodata_12D0[0] + lbl_1_bss_E8 * 0.5f;
        PSVECSubtract(&center, &pos, &dir);
        PSVECNormalize(&dir, &target);
        PSVECScale(&target, &target, 1600.0f);
        PSVECAdd(&pos, &target, &target);
    }
    this->com.fleeTarget.x = target.x;
    this->com.fleeTarget.y = target.y;
    this->com.fleeTarget.z = target.z;
    this->com.moveF = FALSE;
    this->com.fleeF = TRUE;
    return 1;
}

/* Computer: heads for the next point of its route. */
void fn_1_A684(M723_SOLO *this)
{
    s32 route;
    s32 point;
    HuVecF target;

    if (!this->com.moveF) {
        route = this->com.route;
        point = (this->com.point + this->com.step) % 4;
        target = lbl_1_data_1EC[route][point];
        this->com.moveF = TRUE;
        this->com.target.x = target.x;
        this->com.target.y = target.y;
        this->com.target.z = target.z;
        this->com.point = point;
    }
}

/* Computer: steers toward its target and pushes ahead. */
void fn_1_A728(M723_SOLO *this)
{
    HuVecF dir;
    HuVecF target;
    HuVecF pos;

    if (this->com.activeF) {
        pos = this->com.pos;
        pos.x = 0.0f;
        if (this->com.moveF) {
            target.x = this->com.target.x;
            target.y = this->com.target.y;
            target.z = this->com.target.z;
        } else {
            target.x = this->com.fleeTarget.x;
            target.y = this->com.fleeTarget.y;
            target.z = this->com.fleeTarget.z;
        }
        PSVECSubtract(&target, &pos, &dir);
        if (dir.z > 0.0f) {
            this->com.pad.stkX = 56.0f;
        } else {
            this->com.pad.stkX = -56.0f;
        }
        if (dir.y > 0.0f) {
            this->com.pad.btn |= PAD_BUTTON_A;
        }
    }
}

/* Computer: tracks the boat, times its pushes and sometimes changes route. */
void fn_1_A838(M723_SOLO *this)
{
    HuVecF pos;
    HuVecF target;
    HuVecF dir;
    HuVecF flee;
    HuVecF point;
    s32 step[2];
    float velY;
    float velZ;
    float best;
    float dist;
    s32 dif;
    s32 route;
    s32 i;
    s32 bestNo;
    u32 n;

    pos = M723_BoatComPos(lbl_1_bss_0.boat);
    this->com.pos.x = pos.x;
    this->com.pos.y = pos.y;
    this->com.pos.z = pos.z;
    velY = M723_BoatVelY(lbl_1_bss_0.boat);
    velZ = M723_BoatVelZ(lbl_1_bss_0.boat);
    this->com.speed = sqrtf(velY * velY + velZ * velZ);
    if (this->com.activeF) {
        if ((this->com.time -= 1.0f / 60.0f) < 0.0f) {
            this->com.time = lbl_1_rodata_1070[this->com.comDif][2];
            this->com.activeF = FALSE;
        }
    } else if ((this->com.time -= 1.0f / 60.0f) < 0.0f) {
        dif = this->com.comDif;
        this->com.time = lbl_1_rodata_1070[dif][0] + frandf() * (lbl_1_rodata_1070[dif][1] - lbl_1_rodata_1070[dif][0]);
        this->com.activeF = TRUE;
    }
    if (this->com.activeF) {
        if (this->com.moveF) {
            pos = this->com.pos;
            target = this->com.target;
            pos.x = 0.0f;
            PSVECSubtract(&target, &pos, &dir);
            if (400.0f > PSVECMag(&dir)) {
                n = frand() % 100;
                this->com.moveF = FALSE;
                if ((s32)n < 10) {
                    step[0] = 1;
                    step[1] = 3;
                    this->com.route = frand() % 3;
                    this->com.step = step[frand() & 1];
                }
            }
        }
        if (this->com.fleeF) {
            flee = this->com.fleeTarget;
            route = this->com.route;
            best = 0.0f;
            for (i = 0; i < 4; i++) {
                point.x = lbl_1_data_1EC[route][i].x;
                point.y = lbl_1_data_1EC[route][i].y;
                point.z = lbl_1_data_1EC[route][i].z;
                PSVECSubtract(&flee, &point, &dir);
                dist = PSVECMag(&dir);
                if (dist > best) {
                    best = dist;
                    bestNo = i;
                }
            }
            this->com.point = (bestNo + 3) % 4;
        }
    }
}

void fn_1_AD40(M723_SOLO *this)
{
    memset(&this->com.pad, 0, sizeof(M723_PAD));
}

void fn_1_AD74(M723_SOLO *this)
{
    this->pad.stkX = this->com.pad.stkX;
    this->pad.stkY = this->com.pad.stkY;
    this->pad.btnDown = this->com.pad.btnDown;
    this->pad.btn = this->com.pad.btn;
}

/* Static init: gravity, the pool's size and the three routes round it. */
void fn_1_AD98(void)
{
    lbl_1_bss_E0 = (1.0f / 60.0f) * ((1.0f / 60.0f) * lbl_1_data_158);
    lbl_1_bss_E4 = lbl_1_rodata_12C8[1] - lbl_1_rodata_12C8[0];
    lbl_1_bss_E8 = lbl_1_rodata_12D0[1] - lbl_1_rodata_12D0[0];
    lbl_1_data_15C[0].y = lbl_1_rodata_12C8[1] - 100.0f;
    lbl_1_data_15C[0].z = 100.0f + lbl_1_rodata_12D0[0];
    lbl_1_data_15C[1].y = 100.0f + lbl_1_rodata_12C8[0];
    lbl_1_data_15C[1].z = (lbl_1_rodata_12D0[0] + lbl_1_rodata_12D0[1]) * 0.5f;
    lbl_1_data_15C[2].y = lbl_1_rodata_12C8[1] - 100.0f;
    lbl_1_data_15C[2].z = lbl_1_rodata_12D0[1] - 100.0f;
    lbl_1_data_15C[3].y = 100.0f + lbl_1_rodata_12C8[0];
    lbl_1_data_15C[3].z = (lbl_1_rodata_12D0[0] + lbl_1_rodata_12D0[1]) * 0.5f;
    lbl_1_data_18C[0].y = 100.0f + lbl_1_rodata_12C8[0];
    lbl_1_data_18C[0].z = 100.0f + lbl_1_rodata_12D0[0];
    lbl_1_data_18C[1].y = lbl_1_rodata_12C8[1] - 100.0f;
    lbl_1_data_18C[1].z = (lbl_1_rodata_12D0[0] + lbl_1_rodata_12D0[1]) * 0.5f;
    lbl_1_data_18C[2].y = 100.0f + lbl_1_rodata_12C8[0];
    lbl_1_data_18C[2].z = lbl_1_rodata_12D0[1] - 100.0f;
    lbl_1_data_18C[3].y = lbl_1_rodata_12C8[1] - 100.0f;
    lbl_1_data_18C[3].z = (lbl_1_rodata_12D0[0] + lbl_1_rodata_12D0[1]) * 0.5f;
    lbl_1_data_1BC[0].y = lbl_1_rodata_12C8[1] - 100.0f;
    lbl_1_data_1BC[0].z = 100.0f + lbl_1_rodata_12D0[0];
    lbl_1_data_1BC[1].y = 100.0f + lbl_1_rodata_12C8[0];
    lbl_1_data_1BC[1].z = lbl_1_rodata_12D0[1] - 100.0f;
    lbl_1_data_1BC[2].y = lbl_1_rodata_12C8[1] - 100.0f;
    lbl_1_data_1BC[2].z = lbl_1_rodata_12D0[1] - 100.0f;
    lbl_1_data_1BC[3].y = 100.0f + lbl_1_rodata_12C8[0];
    lbl_1_data_1BC[3].z = 100.0f + lbl_1_rodata_12D0[0];
}

__declspec(section ".ctors") static void (*const lbl_1_ctors_4)(void) = fn_1_AD98;

/* ---- The team players ---- */

/* The pool area the aim ball stays in (y, then z). */
const float lbl_1_rodata_1128[2] = { 580.0f, 1737.0f };
const float lbl_1_rodata_1130[2] = { -180.0f, 1730.0f };
/* Computer, by difficulty: how close the ball must be to a spot to aim for it. */
const float lbl_1_rodata_1138[4] = { 150.0f, 200.0f, 450.0f, 650.0f };
/* How long it stays on a spot. */
const float lbl_1_rodata_1148[4] = { 1.0f, 1.5000001f, 3.0000002f, 4.0f };
/* How often it thinks of diving in at random, and the chance it does. */
const float lbl_1_rodata_1158[4] = { 1.0f, 1.5000001f, 2.0f, 30.000002f };
const float lbl_1_rodata_1168[4] = { 60.0f, 40.0f, 20.0f, 0.0f };
/* The chance it gives up on a spot after diving. */
const float lbl_1_rodata_1178[4] = { 90.0f, 80.0f, 50.0f, 20.0f };
/* How close it must be to dive, and the boat's top speed for a dive. */
const float lbl_1_rodata_1188[4] = { 140.0f, 120.00001f, 90.0f, 90.0f };
const float lbl_1_rodata_1198[4] = { 21.0f, 20.0f, 19.0f, 25.0f };
/* Whether it aims ahead of the boat and waits for it to slow. */
const u8 lbl_1_rodata_11A8[4] = { 0, 0, 1, 1 };

/* The team players' motions. */
unsigned int lbl_1_data_248[6] = { 0xB00000, 0xAA009B, 0xAA00B0, 0xB00007, 0xB00006, 0 };
float lbl_1_data_260 = 980.665f;
M723_PTMF lbl_1_data_264 = { 0, -1, fn_1_BE80 };
char lbl_1_data_270[] = "mg723-null_in";
M723_PTMF lbl_1_data_280 = { 0, -1, fn_1_C268 };
M723_PTMF lbl_1_data_28C = { 0, -1, fn_1_C5FC };
char lbl_1_data_298[] = "null-3p1";
char lbl_1_data_2A1[] = "null-3p2";
char lbl_1_data_2AA[] = "null-3p3";
M723_VTBL lbl_1_data_2B4 = { NULL, NULL, { fn_1_BE38 } };
char lbl_1_data_2C0[] = "mg723-null-BAL-A";
char lbl_1_data_2D1[] = "mg723-null-BAL-B";
char lbl_1_data_2E2[] = "mg723-null-BAL-C";

float lbl_1_bss_F0;
float lbl_1_bss_F4;

static inline void M723_TeamStateSet(M723_TEAM *this, M723_PTMF state)
{
    this->state = state;
}

static inline HuVecF M723_SwimRot(M723_SWIM *swim)
{
    return swim->rot;
}

static inline HuVecF M723_BoatSpotPos(M723_BOAT *boat, s32 no)
{
    return boat->w.spot[no].pos;
}

static inline u8 M723_BoatSpotActive(M723_BOAT *boat, s32 no)
{
    return boat->w.spot[no].activeF;
}

M723_TEAM *fn_1_B224(M723_TEAM *this, s32 playerNo, s16 grpNo)
{
    fn_1_3A0(&this->base, 0x68, 0, 0);
    this->base.vtbl = &lbl_1_data_2B4;
    memset(&this->playerNo, 0, 0x70);
    memset(&this->com, 0, sizeof(M723_TEAMCOM));
    this->playerNo = playerNo;
    this->grpNo = (s16)grpNo;
    this->padNo = GwPlayerConf[(s16)playerNo].padNo;
    this->curMot = 5;
    fn_1_B358(this);
    return this;
}

M723_TEAM *fn_1_B2E0(M723_TEAM *this, s16 del)
{
    if (this) {
        this->base.vtbl = &lbl_1_data_2B4;
        Hu3DLLightKill(this->mdl, this->lightId);
        Hu3DModelKill(this->mdl);
        fn_1_458(&this->base, 0);
        if (del > 0) {
            fn_1_3AE4(this);
        }
    }
    return this;
}

/* Makes the model on its stand and the aim ball. */
void fn_1_B358(M723_TEAM *this)
{
    s32 stageNo[3] = { 9, 10, 11 };
    s32 ballNo[4] = { 16, 17, 18, 19 };
    HuVecF ballPos[3] = { { 3000.0f, 580.0f, -200.0f }, { 3001.0f, 580.0f, -400.0f }, { 3002.0f, 580.0f, -1200.0f } };
    float lead[6] = { -0.7f, -0.5f, -0.3f, 0.3f, 0.5f, 0.7f };
    Mtx mtx;
    HuVecF pos;
    HuVecF goal;
    HuVecF comPos;
    HuVecF *start;
    HuVecF *src;
    s16 stageMdl;
    s16 ballMdl;

    this->charNo = GwPlayerConf[this->playerNo].charNo;
    this->mdl = CharModelMotListCreate(this->charNo, 8, lbl_1_data_248, this->motId);
    stageMdl = M723_GameMdlGet(lbl_1_bss_0.game, stageNo[this->grpNo]);
    Hu3DModelObjMtxGet(stageMdl, lbl_1_data_270, mtx);
    Hu3DMtxTransGet(mtx, &pos);
    Hu3DModelPosSetV(this->mdl, &pos);
    Hu3DModelRotSet(this->mdl, 0.0f, 90.0f, 0.0f);
    this->stageMdl = stageMdl;
    this->pos.x = pos.x;
    this->pos.y = pos.y;
    this->pos.z = pos.z;
    ballMdl = M723_GameMdlGet(lbl_1_bss_0.game, ballNo[this->playerNo]);
    goal = this->pos;
    comPos = M723_BoatComPos(lbl_1_bss_0.boat);
    goal.x = comPos.x - 200.0f;
    goal.y += 1000.0f;
    this->ballGoal = goal;
    src = &ballPos[this->grpNo];
    goal.x = src->x;
    goal.y = src->y;
    goal.z = src->z;
    Hu3DModelAttrReset(ballMdl, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(ballMdl, HU3D_MOTATTR_PAUSE);
    Hu3DModelPosSetV(ballMdl, &goal);
    Hu3DModelScaleSet(ballMdl, 10.0f, 10.0f, 10.0f);
    Hu3DModelTPLvlSet(ballMdl, 0.0f);
    this->ballMdl = ballMdl;
    this->ballStart.x = goal.x;
    this->ballStart.y = goal.y;
    this->ballStart.z = goal.z;
    start = &this->ballStart;
    this->ballPos.x = start->x;
    this->ballPos.y = start->y;
    this->ballPos.z = start->z;
    fn_1_B86C(this, this->motId[1], 1, 0, 4.0f);
    Hu3DModelAttrSet(this->mdl, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(this->mdl, 3);
    Hu3DModelShadowSet(this->mdl);
    Hu3DModelAmbSet(this->mdl, 1.0f, 1.0f, 1.0f);
    this->lightId = Hu3DLLightCreate(this->mdl, -100.0f, 1000.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0xC0, 0xC0, 0xC0);
    Hu3DLLightInfinitytSet(this->mdl, this->lightId);
    Hu3DLLightStaticSet(this->mdl, this->lightId, TRUE);
    CharEffectLayerSet(6);
    this->outF = TRUE;
    this->com.target = -1;
    this->com.lead = 400.0f + 100.0f * lead[frand() % 6];
    M723_TeamStateSet(this, lbl_1_data_264);
}

static inline void M723_TeamMotSet(M723_TEAM *this, u32 mot, u8 forceF, u8 noLoopF, float shift)
{
    u32 attr;

    if (this->curMot != mot || forceF) {
        CharModelAttrSet(this->charNo, HU3D_MOTATTR_PAUSE);
        if (!noLoopF) {
            attr = HU3D_MOTATTR_LOOP;
        } else {
            attr = 0;
        }
        CharMotionShiftSet(this->charNo, mot, 0.0f, shift, attr);
        this->curMot = mot;
    }
}

void fn_1_B86C(M723_TEAM *this, u32 mot, u8 forceF, u8 noLoopF, float shift)
{
    M723_TeamMotSet(this, mot, forceF, noLoopF, shift);
}

static inline void M723_TeamPadRead(M723_TEAM *this)
{
    memset(&this->pad, 0, sizeof(M723_PAD));
    this->pad.btnDown = HuPadBtnDown[this->padNo];
    this->pad.btn = HuPadBtn[this->padNo];
    this->pad.stkX = HuPadStkX[this->padNo];
    this->pad.stkY = HuPadStkY[this->padNo];
}

void fn_1_B920(M723_TEAM *this)
{
    M723_TeamPadRead(this);
}

/* Moves the aim ball with the stick; it drifts and slows, and plays its bounce. */
void fn_1_BA10(M723_TEAM *this)
{
    HuVecF pos;
    HuVecF vel;
    HuVecF dir;
    float forceZ;
    float forceY;
    float mag;

    forceZ = (2.5f * this->pad.stkX) / 56.0f;
    forceY = (2.5f * this->pad.stkY) / 56.0f;
    pos = this->ballPos;
    vel = this->ballVel;
    vel.y += forceY;
    vel.z += forceZ;
    PSVECNormalize(&vel, &dir);
    mag = PSVECMag(&vel);
    if (mag > 24.0f) {
        mag = 24.0f;
        PSVECScale(&dir, &vel, 24.0f);
    }
    PSVECAdd(&pos, &vel, &pos);
    if (pos.y < lbl_1_rodata_1128[0]) {
        pos.y = lbl_1_rodata_1128[0];
    } else if (pos.y > lbl_1_rodata_1128[1]) {
        pos.y = lbl_1_rodata_1128[1];
    }
    if (pos.z < lbl_1_rodata_1130[0]) {
        pos.z = lbl_1_rodata_1130[0];
    } else if (pos.z > lbl_1_rodata_1130[1]) {
        pos.z = lbl_1_rodata_1130[1];
    }
    Hu3DModelPosSetV(this->ballMdl, &pos);
    mag -= 0.4f;
    if (mag <= 0.0f) {
        vel.x = vel.y = vel.z = 0.0f;
    } else {
        PSVECScale(&dir, &vel, mag);
    }
    this->ballPos.x = pos.x;
    this->ballPos.y = pos.y;
    this->ballPos.z = pos.z;
    this->ballVel.x = vel.x;
    this->ballVel.y = vel.y;
    this->ballVel.z = vel.z;
    switch (this->ballMode) {
        case 0:
            break;
        case 1:
            Hu3DModelAttrReset(this->ballMdl, HU3D_MOTATTR_PAUSE);
            this->ballMode++;
            break;
        case 2:
            if (Hu3DMotionEndCheck(this->ballMdl)) {
                Hu3DModelAttrSet(this->ballMdl, HU3D_MOTATTR_REV);
                Hu3DModelAttrReset(this->ballMdl, HU3D_MOTATTR_PAUSE);
                this->ballMode++;
            }
            break;
        case 3:
            if (Hu3DMotionEndCheck(this->ballMdl)) {
                Hu3DModelAttrReset(this->ballMdl, HU3D_MOTATTR_REV);
                Hu3DModelAttrSet(this->ballMdl, HU3D_MOTATTR_PAUSE);
                this->ballMode = 0;
            }
            break;
    }
}

/* Keeps the model on its stand, facing its swimmer. */
static inline void M723_TeamPlace(M723_TEAM *this)
{
    HuVecF swimRot;
    HuVecF rot;
    HuVecF pos;

    Hu3DModelObjPosGet(this->stageMdl, lbl_1_data_270, &pos);
    Hu3DModelPosSetV(this->mdl, &pos);
    swimRot = M723_SwimRot(lbl_1_bss_0.swim[this->grpNo]);
    rot.x = swimRot.x;
    rot.y = swimRot.y;
    rot.z = swimRot.z;
    Hu3DModelRotSet(this->mdl, 0.0f, 90.0f + rot.y, 0.0f);
    this->pos.x = pos.x;
    this->pos.y = pos.y;
    this->pos.z = pos.z;
}

void fn_1_BD54(M723_TEAM *this)
{
    M723_TeamPlace(this);
}

void fn_1_BE38(M723_TEAM *this)
{
    if (fn_1_15CD4(&this->state)) {
        ((void (*)(M723_TEAM *))this->state.func)((M723_TEAM *)((u8 *)this + this->state.thisOfs));
    }
}

/* Dives in at the aim ball when it can; climbs back to the stand after. */
static inline void M723_TeamDive(M723_TEAM *this, u8 diveF)
{
    if (this->outF) {
        if (diveF && fn_1_DFD0(lbl_1_bss_0.swim[this->grpNo], this->ballPos)) {
            M723_TeamMotSet(this, this->motId[2], 1, 1, 4.0f);
            this->outF = FALSE;
            this->ballVel.x = this->ballVel.y = this->ballVel.z = 0.0f;
        }
    } else {
        this->outF = fn_1_E23C(lbl_1_bss_0.swim[this->grpNo]);
    }
}

/* The intro: each swimmer dives in turn, then the aim ball flies in and fades up. */
void fn_1_BE80(M723_TEAM *this)
{
    HuVecF pos;
    s32 frame;
    float tpLvl;
    float scale;

    switch (MgSeqModeGet()) {
        case 2:
            frame = MgSeqFrameNoGet();
            if (frame < 200) {
                if (MgSeqFrameNoGet() >= 60.0f + this->grpNo * 30) {
                    M723_TeamDive(this, TRUE);
                    if (this->curMot == this->motId[2] && Hu3DMotionEndCheck(this->mdl)) {
                        M723_TeamMotSet(this, this->motId[1], 1, 0, 4.0f);
                    }
                }
            } else {
                frame -= 200;
                if (frame <= 60) {
                    pos = fn_1_1FAC(this->ballStart, this->ballGoal, frame, 60);
                    Hu3DModelPosSetV(this->ballMdl, &pos);
                    this->ballPos.x = pos.x;
                    this->ballPos.y = pos.y;
                    this->ballPos.z = pos.z;
                }
            }
            break;
        case 3:
            if (this->mode == 0) {
                this->time++;
                tpLvl = fn_1_1E70(1.0f, 1.0f, this->time, 60);
                scale = fn_1_1E70(3.0f, 1.0f, this->time, 60);
                Hu3DModelTPLvlSet(this->ballMdl, tpLvl);
                Hu3DModelScaleSet(this->ballMdl, scale, scale, 1.0f);
                if (this->time >= 60) {
                    this->mode++;
                }
            }
            break;
        case 4:
            break;
        case 5:
            this->time = 0;
            M723_TeamStateSet(this, lbl_1_data_280);
            break;
    }
}

/* The game: pad or computer moves the ball, A dives at it. */
void fn_1_C268(M723_TEAM *this)
{
    if (this->com.comF == 1) {
        fn_1_CA84(this);
    } else {
        M723_TeamPadRead(this);
    }
    M723_TeamPlace(this);
    fn_1_BA10(this);
    if (this->outF) {
        if ((this->pad.btnDown & PAD_BUTTON_A) && fn_1_DFD0(lbl_1_bss_0.swim[this->grpNo], this->ballPos)) {
            M723_TeamMotSet(this, this->motId[2], 1, 1, 4.0f);
            this->outF = FALSE;
            this->ballVel.x = this->ballVel.y = this->ballVel.z = 0.0f;
            this->ballMode = 1;
        }
    } else {
        this->outF = fn_1_E23C(lbl_1_bss_0.swim[this->grpNo]);
    }
    if (this->curMot == this->motId[2] && Hu3DMotionEndCheck(this->mdl)) {
        M723_TeamMotSet(this, this->motId[1], 1, 0, 4.0f);
    }
    if (MgSeqModeGet() != 5) {
        this->mode = 0;
        M723_TeamStateSet(this, lbl_1_data_28C);
    }
}

void fn_1_C5F8(M723_TEAM *this)
{
}

/* The end: on a win the team stands on the podium, on a loss it is hidden. */
void fn_1_C5FC(M723_TEAM *this)
{
    char *names[3] = { lbl_1_data_298, lbl_1_data_2A1, lbl_1_data_2AA };
    HuVecF pos;
    s16 stageMdl;

    switch (MgSeqModeGet()) {
        case 6:
            M723_TeamPlace(this);
            break;
        case 7:
            switch (this->mode) {
                case 0:
                    if (M723_GameUnk1D(lbl_1_bss_0.game) == 1) {
                        this->mode++;
                    } else {
                        this->mode = 0x100;
                    }
                    break;
                case 1:
                    if (M723_GameUnk1E(lbl_1_bss_0.game) == 1) {
                        stageMdl = M723_GameMdlGet(lbl_1_bss_0.game, 48);
                        Hu3DModelObjPosGet(stageMdl, names[this->grpNo], &pos);
                        Hu3DModelPosSetV(this->mdl, &pos);
                        Hu3DModelRotSet(this->mdl, 0.0f, 120.0f, 0.0f);
                        M723_TeamMotSet(this, this->motId[0], 1, 0, 4.0f);
                        Hu3DLLightPosSet(this->mdl, this->lightId, -100.0f, 1000.0f, 0.0f, -1.0f, 0.0f, 0.0f);
                        Hu3DModelAttrSet(this->ballMdl, HU3D_ATTR_DISPOFF);
                        this->mode++;
                    }
                    break;
                case 0x100:
                    if (M723_GameUnk1E(lbl_1_bss_0.game) == 1) {
                        Hu3DModelAttrSet(this->mdl, HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrSet(this->ballMdl, HU3D_ATTR_DISPOFF);
                        this->mode++;
                    }
                    break;
            }
            if (this->mode != 2) {
                M723_TeamPlace(this);
            }
            break;
        case 8:
            if (MgSeqFrameNoGet() == 0 && M723_GameUnk1D(lbl_1_bss_0.game) == 1) {
                M723_TeamMotSet(this, this->motId[4], 1, 1, 4.0f);
            }
            break;
    }
}

/* Computer: one frame. */
void fn_1_CA84(M723_TEAM *this)
{
    fn_1_D8B8(this);
    fn_1_D51C(this);
    if (!fn_1_CAF0(this)) {
        fn_1_CDD0(this);
    }
    fn_1_CF8C(this);
    fn_1_D190(this);
    fn_1_D8EC(this);
}

/* Computer: keeps or picks a boat spot near the ball to aim for. */
u8 fn_1_CAF0(M723_TEAM *this)
{
    if (this->com.wanderF) {
        return 1;
    }
    if (this->com.target == -1 && this->com.prevTarget != -1) {
        return 0;
    }
    {
        s32 avail[3] = { 1, 1, 1 };
        s32 list[3];
        s32 num;
        s32 i;
        float time;

        if (this->com.target != -1) {
            if (fn_1_CCB4(this, this->com.target)) {
                return 1;
            }
            avail[this->com.target] = 0;
            this->com.target = -1;
        }
        num = 0;
        for (i = 0; i < 3; i++) {
            if (avail[i] && fn_1_CCB4(this, i)) {
                list[num++] = i;
            }
        }
        if (num == 0) {
            this->com.target = -1;
            return 0;
        }
        this->com.target = list[frand() % num];
        time = lbl_1_rodata_1148[this->com.comDif];
        this->com.time = 0.666f * time + (time - 0.666f * time) * frandf();
        return 1;
    }
}

/* Computer: is boat spot no active and close enough to the ball? */
u8 fn_1_CCB4(M723_TEAM *this, s32 no)
{
    HuVecF pos;
    HuVecF target;
    HuVecF dir;
    HuVecF spot;
    HuVecF *spotP;

    if (!M723_BoatSpotActive(lbl_1_bss_0.boat, no)) {
        return 0;
    }
    pos = this->ballPos;
    spot = M723_BoatSpotPos(lbl_1_bss_0.boat, no);
    spotP = &spot;
    target = *spotP;
    pos.x = target.x = 0.0f;
    PSVECSubtract(&pos, &target, &dir);
    if (lbl_1_rodata_1138[this->com.comDif] >= PSVECMag(&dir)) {
        return 1;
    }
    return 0;
}

/* Computer: picks a random spot near the boat to wander to. */
static inline void M723_TeamWanderSet(M723_TEAM *this)
{
    HuVecF comPos;
    HuVecF *comPosP;
    HuVecF pos;

    comPos = M723_BoatComPos(lbl_1_bss_0.boat);
    comPosP = &comPos;
    pos = *comPosP;
    pos.x = 0.0f;
    pos.y += -500.0f + 1000.0f * frandf();
    pos.z += -500.0f + 1000.0f * frandf();
    if (pos.y < lbl_1_rodata_1128[0]) {
        pos.y = lbl_1_rodata_1128[0];
    } else if (pos.y > lbl_1_rodata_1128[1]) {
        pos.y = lbl_1_rodata_1128[1];
    }
    if (pos.z < lbl_1_rodata_1130[0]) {
        pos.z = lbl_1_rodata_1130[0];
    } else if (pos.z > lbl_1_rodata_1130[1]) {
        pos.z = lbl_1_rodata_1130[1];
    }
    this->com.wanderF = TRUE;
    this->com.wanderPos.x = pos.x;
    this->com.wanderPos.y = pos.y;
    this->com.wanderPos.z = pos.z;
}

void fn_1_CDD0(M723_TEAM *this)
{
    if (!this->com.wanderF) {
        M723_TeamWanderSet(this);
    }
}

/* Computer: steers the ball toward its spot, leading the boat on higher levels. */
void fn_1_CF8C(M723_TEAM *this)
{
    HuVecF dir;
    HuVecF target;
    HuVecF pos;
    HuVecF vel;
    HuVecF spot;
    float lead;
    s32 no;

    pos = this->ballPos;
    pos.x = 0.0f;
    if (this->com.wanderF) {
        target.x = this->com.wanderPos.x;
        target.y = this->com.wanderPos.y;
        target.z = this->com.wanderPos.z;
    } else {
        no = this->com.target;
        spot = M723_BoatSpotPos(lbl_1_bss_0.boat, no);
        target.x = spot.x;
        target.y = spot.y;
        target.z = spot.z;
        target.x = 0.0f;
        if (lbl_1_rodata_11A8[this->com.comDif]) {
            lead = (this->com.lead * this->com.oldSpeed) / lbl_1_bss_F4;
            vel = this->com.vel;
            vel.x *= 0.66f;
            vel.y = 0.0f;
            fn_1_291C(&vel, &vel);
            target.y += vel.x * lead;
            target.z += vel.z * lead;
        }
    }
    PSVECSubtract(&target, &pos, &dir);
    this->com.pad.stkX = 2.5f * dir.z;
    this->com.pad.stkY = 2.5f * dir.y;
    fn_1_2E78(&this->com.pad.stkX, &this->com.pad.stkY, 56.0f);
    this->com.dist = PSVECMag(&dir);
}

/* Computer: decides when to dive. */
void fn_1_D190(M723_TEAM *this)
{
    float diff;

    if (!this->outF) {
        this->com.jumpTime = 0.0f;
        return;
    }
    this->com.jumpTime += 1.0f / 60.0f;
    if (this->com.jumpTime >= lbl_1_rodata_1158[this->com.comDif]) {
        this->com.jumpTime = 0.0f;
        if (100.0f * frandf() < lbl_1_rodata_1168[this->com.comDif]) {
            this->com.pad.btnDown |= PAD_BUTTON_A;
            return;
        }
    }
    if (this->com.target != -1 && this->com.dist <= lbl_1_rodata_1188[this->com.comDif]) {
        diff = this->com.oldSpeed - this->com.speed;
        if (lbl_1_rodata_11A8[this->com.comDif] && this->com.oldSpeed < 10.0f && diff < 0.0f) {
            return;
        }
        if (this->com.oldSpeed <= lbl_1_rodata_1198[this->com.comDif]) {
            this->com.pad.btnDown |= PAD_BUTTON_A;
            if (100.0f * frandf() <= lbl_1_rodata_1178[this->com.comDif]) {
                this->com.target = this->com.prevTarget = -1;
                this->com.time = 0.0f;
                if (!this->com.wanderF) {
                    M723_TeamWanderSet(this);
                }
            }
        }
    }
}

/* Computer: tracks the boat's speed and how long it stays on a spot. */
void fn_1_D51C(M723_TEAM *this)
{
    HuVecF pos;
    HuVecF wander;
    HuVecF dir;
    float velY;
    float velZ;
    float speed;

    this->com.prevTarget = this->com.target;
    if (this->com.target != -1) {
        this->com.wanderF = FALSE;
    }
    if (this->com.wanderF) {
        pos = this->ballPos;
        wander = this->com.wanderPos;
        pos.x = 0.0f;
        PSVECSubtract(&wander, &pos, &dir);
        if (10.0f > PSVECMag(&dir)) {
            this->com.wanderF = FALSE;
        }
    }
    if (this->com.time > 0.0f) {
        if ((this->com.time -= 1.0f / 60.0f) < 0.0f) {
            this->com.target = -1;
            this->com.time = 0.0f;
            if (100.0f * frandf() >= lbl_1_rodata_1168[this->com.comDif]) {
                this->com.prevTarget = -1;
            }
        }
    }
    velY = M723_BoatVelY(lbl_1_bss_0.boat);
    velZ = M723_BoatVelZ(lbl_1_bss_0.boat);
    speed = sqrtf(velY * velY + velZ * velZ);
    {
        HuVecF vel = { 0.0f, 0.0f, 0.0f };

        vel.x = velY;
        vel.z = velZ;
        this->com.oldSpeed = this->com.speed;
        this->com.speed = speed;
        this->com.oldVel.x = this->com.vel.x;
        this->com.oldVel.y = this->com.vel.y;
        this->com.oldVel.z = this->com.vel.z;
        this->com.vel.x = vel.x;
        this->com.vel.y = vel.y;
        this->com.vel.z = vel.z;
    }
}

void fn_1_D8B8(M723_TEAM *this)
{
    memset(&this->com.pad, 0, sizeof(M723_PAD));
}

void fn_1_D8EC(M723_TEAM *this)
{
    this->pad.stkX = this->com.pad.stkX;
    this->pad.stkY = this->com.pad.stkY;
    this->pad.btnDown = this->com.pad.btnDown;
    this->pad.btn = this->com.pad.btn;
}

/* Static init: gravity and the aim ball's top speed. */
void fn_1_D910(void)
{
    lbl_1_bss_F0 = (1.0f / 60.0f) * ((1.0f / 60.0f) * lbl_1_data_260);
    lbl_1_bss_F4 = sqrtf(512.0f);
}

__declspec(section ".ctors") static void (*const lbl_1_ctors_8)(void) = fn_1_D910;
