#include "REL/m747dll.h"

/* The ball class: eight balls that roll, bounce off walls, players and each other. */

void fn_800A7FB0(Quaternion *src, Quaternion *dst);

/* Collision group of each player. */
const s32 lbl_1_rodata_898[2] = { 1, 2 };
/* Collision group of each ball. */
const s32 lbl_1_rodata_8A0[7] = { 4, 8, 16, 32, 64, 128, 256 };

M747_PTMF lbl_1_data_1E0 = { 0, -1, fn_1_CB30 };
M747_PTMF lbl_1_data_1EC = { 0, -1, fn_1_CF08 };
M747_PTMF lbl_1_data_1F8 = { 0, -1, fn_1_D1EC };
M747_PTMF lbl_1_data_204 = { 0, -1, fn_1_D70C };
M747_PTMF lbl_1_data_210 = { 0, -1, fn_1_D70C };
M747_PTMF lbl_1_data_21C = { 0, -1, fn_1_DA88 };
M747_PTMF lbl_1_data_228 = { 0, -1, fn_1_D70C };
M747_PTMF lbl_1_data_234 = { 0, -1, fn_1_DA88 };
M747_PTMF lbl_1_data_240 = { 0, -1, fn_1_DA88 };

M747_COLOBJ *fn_1_C16C(M747_COLOBJ *this, s16 del)
{
    if (this) {
        if (del > 0) {
            fn_1_4154(this);
        }
    }
    return this;
}

/* Returns a copy of the ball's collision body. */
M747_COLOBJ fn_1_C1B8(M747_BALL *this)
{
    return this->a.col;
}

static inline void M747_ColDtor(M747_COLOBJ *col, s16 del)
{
    if (col) {
        if (del > 0) {
            fn_1_4154(col);
        }
    }
}

static inline void M747_BallAInit(M747_BALL *this)
{
    M747_BALLA *a = &this->a;

    memset(&a->col, 0, 4);
}

static inline void M747_BallADtor(M747_BALLA *this, s16 del)
{
    if (this) {
        M747_ColDtor(&this->col, 0);
        if (del > 0) {
            fn_1_4154(this);
        }
    }
}

static inline void M747_VecCopyP(HuVecF *dst, HuVecF *src)
{
    HuVecF *p = src;

    dst->x = p->x;
    dst->y = p->y;
    dst->z = p->z;
}

static inline void M747_PosInit(M747_BALL *this, HuVecF *src)
{
    M747_VecCopyP(&this->a.pos, src);
}

static inline void M747_VecCopyS(HuVecF *dst, HuVecF *src)
{
    HuVecF *p = src;

    *dst = *p;
}

M747_BALL *fn_1_C238(M747_BALL *this, s16 no, s16 *mdl, HuVecF *pos)
{
    s32 i;

    fn_1_288(&this->base, 0x66, 0, 0);
    this->base.vtbl = &lbl_1_data_24C;
    M747_BallAInit(this);
    memset(&this->a, 0, sizeof(M747_BALLA));
    this->a.no = no;
    for (i = 0; i < 1; i++) {
        this->a.mdl[i] = mdl[i];
    }
    this->a.prevPos.x = pos->x;
    this->a.prevPos.y = pos->y;
    this->a.prevPos.z = pos->z;
    M747_PosInit(this, &this->a.prevPos);
    fn_1_C47C(this);
    return this;
}

M747_BALLA *fn_1_C330(M747_BALLA *this, s16 del)
{
    if (this) {
        M747_ColDtor(&this->col, 0);
        if (del > 0) {
            fn_1_4154(this);
        }
    }
    return this;
}

M747_BALL *fn_1_C388(M747_BALL *this, s16 del)
{
    s32 i;

    if (this) {
        this->base.vtbl = &lbl_1_data_24C;
        MgPlayerColDisable(this->a.actor);
        for (i = 0; i < 2; i++) {
            Hu3DModelKill(this->a.mdlId[i]);
        }
        fn_1_7474(lbl_1_bss_0.colman, this->a.colNo);
        fn_1_7BB4(lbl_1_bss_0.wall[2], this->a.wallNo);
        lbl_1_bss_0.ball[this->a.no] = NULL;
        M747_BallADtor(&this->a, 0);
        fn_1_340(&this->base, 0);
        if (del > 0) {
            fn_1_4154(this);
        }
    }
    return this;
}

static inline M747_BALL *M747_BallDelete(M747_BALL *this)
{
    s32 i;

    if (this) {
        this->base.vtbl = &lbl_1_data_24C;
        MgPlayerColDisable(this->a.actor);
        for (i = 0; i < 2; i++) {
            Hu3DModelKill(this->a.mdlId[i]);
        }
        fn_1_7474(lbl_1_bss_0.colman, this->a.colNo);
        fn_1_7BB4(lbl_1_bss_0.wall[2], this->a.wallNo);
        lbl_1_bss_0.ball[this->a.no] = NULL;
        M747_BallADtor(&this->a, 0);
        fn_1_340(&this->base, 0);
        fn_1_4154(this);
    }
    return this;
}

/* Makes the ball's models, actor, collision body and wall body. */
void fn_1_C47C(M747_BALL *this)
{
    MGACTOR_PARAM param;

    this->a.mdlId[0] = Hu3DModelLink(this->a.mdl[0]);
    Hu3DModelAttrReset(this->a.mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(this->a.mdlId[0], 3);
    Hu3DModelAttrSet(this->a.mdlId[0], HU3D_MOTATTR_LOOP);
    Hu3DModelShadowSet(this->a.mdlId[0]);
    Hu3DModelCameraSet(this->a.mdlId[0], 1);
    Hu3DModelRotSet(this->a.mdlId[0], 0.0f, 0.0f, 0.0f);
    this->a.mdlId[1] = Hu3DModelLink(this->a.mdl[0]);
    Hu3DModelAttrSet(this->a.mdlId[1], HU3D_ATTR_DISPOFF);
    param.height = 100.0f;
    param.radius = 1.0f;
    param.param = this->a.no;
    param.type = 6;
    param.narrowHook = NULL;
    param.correctHook = NULL;
    param.correctHookParam = 0;
    param.attr = 0;
    this->a.actor = MgActorCreate(&param, this->a.mdlId[1]);
    MgActorPosSet(this->a.actor, &this->a.pos);
    MgActorColAttrSet(this->a.actor, 4);
    MgActorGravitySet(this->a.actor, 80.0f);
    this->a.col.active = TRUE;
    this->a.col.group = lbl_1_rodata_8A0[this->a.no];
    this->a.col.type = 0;
    this->a.col.mask = 0x1FF;
    this->a.col.hit = 0;
    this->a.col.end.x = 50.0f;
    this->a.col.pos.x = this->a.pos.x;
    this->a.col.pos.y = this->a.pos.y;
    this->a.col.pos.z = this->a.pos.z;
    this->a.colNo = fn_1_7420(lbl_1_bss_0.colman, &this->a.col);
    this->a.wall.radius = 60.0f;
    this->a.wall.active = FALSE;
    this->a.wall.seg = this->a.wall.prevSeg = -1;
    this->a.wall.pos = &this->a.pos;
    this->a.wallNo = fn_1_7B54(lbl_1_bss_0.wall[2], &this->a.wall);
    this->a.quat.x = 0.0f;
    this->a.quat.y = 0.0f;
    this->a.quat.z = 0.0f;
    this->a.quat.w = 1.0f;
    if (this->a.no == 7) {
        this->a.wall.active = TRUE;
    }
    {
        M747_PTMF state;

        state = lbl_1_data_1E0;
        this->state = state;
    }
}

/* Gives the ball a kick: vel is added in its direction at the ball's current speed. */
void fn_1_C70C(M747_BALL *this, HuVecF pos, HuVecF vel)
{
    float speed;
    HuVecF dir;
    HuVecF add;

    speed = PSVECMag(&this->a.vel);
    fn_1_26F4(&vel, &dir);
    add.x = dir.x * speed;
    add.y = 0.0f;
    add.z = dir.z * speed;
    PSVECAdd(&add, &vel, &this->a.vel);
    if (PSVECMag(&this->a.vel) > 60.0f) {
        fn_1_26F4(&this->a.vel, &dir);
        this->a.vel.x = 60.0f * dir.x;
        this->a.vel.z = 60.0f * dir.z;
    }
}

/* Draws the ball turned by its rolling quaternion. */
void fn_1_C7F8(M747_BALL *this)
{
    Mtx mtx;

    PSMTXQuat(mtx, &this->a.quat);
    Hu3DModelMtxSet(this->a.mdlId[0], &mtx);
}

const HuVecF lbl_1_rodata_8D4 = { 0.0f, -50.0f, 0.0f };
const HuVecF lbl_1_rodata_8E0 = { 0.0f, -1.0f, 0.0f };

/* Moves and rolls the ball and slows it down. */
void fn_1_C838(M747_BALL *this)
{
    HuVecF actorPos;
    HuVecF mdlPos;
    HuVecF move;
    Quaternion quat;
    HuVecF axis;
    HuVecF down;
    HuVecF norm;
    HuVecF rotAxis;
    HuVecF dir;
    float dist;
    float angle;
    float speed;

    MgActorPosGet(this->a.actor, &actorPos);
    this->a.pos.y = actorPos.y;
    PSVECAdd(&this->a.pos, &this->a.vel, &this->a.pos);
    mdlPos = this->a.pos;
    mdlPos.y += 60.0f;
    Hu3DModelPosSetV(this->a.mdlId[0], &mdlPos);
    MgActorPosSetRaw(this->a.actor, &this->a.pos);
    this->a.col.pos.x = this->a.pos.x;
    this->a.col.pos.y = this->a.pos.y;
    this->a.col.pos.z = this->a.pos.z;
    PSVECSubtract(&this->a.pos, &this->a.prevPos, &move);
    move.y = 0.0f;
    dist = PSVECMag(&move);
    if (dist > 0.0f) {
        axis = lbl_1_rodata_8D4;
        axis.x = move.x;
        axis.z = move.z;
        down = lbl_1_rodata_8E0;
        angle = M_PI * (2.0 * (dist / 314.1592653589793));
        PSVECNormalize(&axis, &norm);
        PSVECCrossProduct(&norm, &down, &rotAxis);
        C_QUATRotAxisRad(&quat, &rotAxis, angle);
        PSQUATMultiply(&quat, &this->a.quat, &quat);
        fn_800A7FB0(&quat, &quat);
        this->a.quat.x = quat.x;
        this->a.quat.y = quat.y;
        this->a.quat.z = quat.z;
        this->a.quat.w = quat.w;
    }
    speed = PSVECMag(&this->a.vel);
    speed -= 0.15f;
    if (speed < 0.0f) {
        speed = 0.0f;
    }
    fn_1_26F4(&this->a.vel, &dir);
    this->a.vel.x = dir.x * speed;
    this->a.vel.y = 0.0f;
    this->a.vel.z = dir.z * speed;
    this->a.prevPos.x = this->a.pos.x;
    this->a.prevPos.y = this->a.pos.y;
    this->a.prevPos.z = this->a.pos.z;
}

static inline void M747_BallMove(M747_BALL *this)
{
    HuVecF actorPos;
    HuVecF mdlPos;
    HuVecF move;
    Quaternion quat;
    HuVecF axis;
    HuVecF down;
    HuVecF norm;
    HuVecF rotAxis;
    HuVecF dir;
    float dist;
    float angle;
    float speed;

    MgActorPosGet(this->a.actor, &actorPos);
    this->a.pos.y = actorPos.y;
    PSVECAdd(&this->a.pos, &this->a.vel, &this->a.pos);
    mdlPos = this->a.pos;
    mdlPos.y += 60.0f;
    Hu3DModelPosSetV(this->a.mdlId[0], &mdlPos);
    MgActorPosSetRaw(this->a.actor, &this->a.pos);
    this->a.col.pos.x = this->a.pos.x;
    this->a.col.pos.y = this->a.pos.y;
    this->a.col.pos.z = this->a.pos.z;
    PSVECSubtract(&this->a.pos, &this->a.prevPos, &move);
    move.y = 0.0f;
    dist = PSVECMag(&move);
    if (dist > 0.0f) {
        axis = lbl_1_rodata_8D4;
        axis.x = move.x;
        axis.z = move.z;
        down = lbl_1_rodata_8E0;
        angle = M_PI * (2.0 * (dist / 314.1592653589793));
        PSVECNormalize(&axis, &norm);
        PSVECCrossProduct(&norm, &down, &rotAxis);
        C_QUATRotAxisRad(&quat, &rotAxis, angle);
        PSQUATMultiply(&quat, &this->a.quat, &quat);
        fn_800A7FB0(&quat, &quat);
        this->a.quat.x = quat.x;
        this->a.quat.y = quat.y;
        this->a.quat.z = quat.z;
        this->a.quat.w = quat.w;
    }
    speed = PSVECMag(&this->a.vel);
    speed -= 0.15f;
    if (speed < 0.0f) {
        speed = 0.0f;
    }
    fn_1_26F4(&this->a.vel, &dir);
    this->a.vel.x = dir.x * speed;
    this->a.vel.y = 0.0f;
    this->a.vel.z = dir.z * speed;
    this->a.prevPos.x = this->a.pos.x;
    this->a.prevPos.y = this->a.pos.y;
    this->a.prevPos.z = this->a.pos.z;
}

/* Per-frame update: runs the current state. */
void fn_1_CAC8(M747_BALL *this)
{
    this->a.prevVel.x = this->a.vel.x;
    this->a.prevVel.y = this->a.vel.y;
    this->a.prevVel.z = this->a.vel.z;
    if (fn_1_EE44(&this->state)) {
        ((void (*)(M747_BALL *))this->state.func)((M747_BALL *)((u8 *)this + this->state.thisOfs));
    }
    this->a.unk74 = 0;
}

static inline void M747_StateSet(M747_BALL *this, M747_PTMF state)
{
    this->state = state;
}

/* State: waiting for the start (the kicked-in ball goes once it reaches a wall). */
void fn_1_CB30(M747_BALL *this)
{
    s32 frame = MgSeqFrameNoGet();

    switch (MgSeqModeGet()) {
        case 2:
            switch (this->a.mode) {
                case 0:
                    if (this->a.no == 7 && this->a.wall.seg != -1) {
                        M747_BallDelete(this);
                    }
                    break;
            }
            break;
        case 5: {
            M747_PTMF state;

            this->a.wall.active = TRUE;
            state = lbl_1_data_1EC;
            this->state = state;
            break;
        }
    }
    M747_BallMove(this);
}

/* State: playing. */
void fn_1_CF08(M747_BALL *this)
{
    fn_1_E9DC(this);
    fn_1_DA8C(this);
    M747_BallMove(this);
    if (MgSeqModeGet() != 5) {
        M747_PTMF state;

        state = lbl_1_data_1F8;
        this->state = state;
    }
}

static inline s16 M747_WinnerGet(M747_GAME *game)
{
    return game->winner;
}

/* State: time is up; at the result the balls on the losing side drop through the floor. */
void fn_1_D1EC(M747_BALL *this)
{
    s32 winner;

    this->a.vel.x *= 0.9f;
    this->a.vel.z *= 0.9f;
    fn_1_E9DC(this);
    fn_1_DA8C(this);
    M747_BallMove(this);
    if (MgSeqModeGet() == 8) {
        winner = M747_WinnerGet(lbl_1_bss_0.game);
        if (winner == -1) {
            M747_PTMF state;

            MgActorGravitySet(this->a.actor, 80.0f);
            this->a.actor->velY = 0.0f;
            this->a.actor->push.y = 0.0f;
            this->a.fallF = TRUE;
            state = lbl_1_data_204;
            this->state = state;
        }
        else if (winner == 0) {
            if (this->a.pos.x > 0.0f) {
                M747_PTMF state;

                MgActorGravitySet(this->a.actor, 80.0f);
                this->a.actor->velY = 0.0f;
                this->a.actor->push.y = 0.0f;
                state = lbl_1_data_210;
                this->state = state;
            }
            else {
                M747_PTMF state;

                state = lbl_1_data_21C;
                this->state = state;
            }
        }
        else {
            if (this->a.pos.x < 0.0f) {
                M747_PTMF state;

                MgActorGravitySet(this->a.actor, 80.0f);
                this->a.actor->velY = 0.0f;
                this->a.actor->push.y = 0.0f;
                state = lbl_1_data_228;
                this->state = state;
            }
            else {
                M747_PTMF state;

                state = lbl_1_data_234;
                this->state = state;
            }
        }
    }
}

static inline float M747_Fabsf(float x)
{
    return fabs(x);
}

/* State: falling through the floor. */
void fn_1_D70C(M747_BALL *this)
{
    MgActorPosGet(this->a.actor, &this->a.pos);
    M747_BallMove(this);
    if (!this->a.fallF && this->a.pos.y < -60.0f && M747_Fabsf(this->a.pos.x) < 80.0f) {
        Hu3DModelShadowReset(this->a.mdlId[0]);
    }
    if (this->a.pos.y < -5000.0f) {
        M747_PTMF state;

        state = lbl_1_data_240;
        this->state = state;
    }
}

void fn_1_DA88(M747_BALL *this) { }

const float lbl_1_rodata_918[8] = { -1.0f, 1.0f, 1.0f, -1.0f, -1.0f, 1.0f, 1.0f, -1.0f };
const float lbl_1_rodata_938[8] = { -1.0f, 0.0f, 0.0f, 0.7f, 1.0f, 0.0f, 0.0f, -0.7f };
const float lbl_1_rodata_958[4] = { 90.0f, 180.0f, 270.0f, 0.0f };

static inline float M747_Atan2f(float y, float x)
{
    return atan2(y, x);
}

/* Bounces the ball off the wall segment it touched this frame. */
void fn_1_DA8C(M747_BALL *this)
{
    HuVecF effPos;
    HuVecF effRot;
    HuVecF tmp;
    HuVecF norm;
    HuVecF back;
    HuVecF out;
    HuVecF effPos2;
    HuVecF effRot2;
    float speed;
    s32 no;

    if (this->a.wall.seg != -1 && this->a.wall.seg != this->a.wall.prevSeg) {
        switch (this->a.wall.seg) {
            case 4:
            case 5:
            case 6:
            case 7:
                no = this->a.wall.seg - 4;
                this->a.vel.x *= lbl_1_rodata_918[no * 2];
                this->a.vel.z *= lbl_1_rodata_918[no * 2 + 1];
                if (PSVECMag(&this->a.vel) >= 5.0f) {
                    effPos.x = 20.0f * lbl_1_rodata_938[no * 2];
                    effPos.y = 0.0f;
                    effPos.z = 20.0f * lbl_1_rodata_938[no * 2 + 1];
                    effRot.x = 0.0f;
                    effRot.y = lbl_1_rodata_958[no];
                    effRot.z = 0.0f;
                    PSVECAdd(&effPos, &this->a.pos, &effPos);
                    CharEffectHitCreate(1, &effPos, &effRot);
                    fn_1_34BC(0x666, effPos, 104.0f, 127.0f, 48.0f, 80.0f, 1);
                }
                break;
            case 0:
            case 1:
            case 2:
            case 3:
                speed = fn_1_2B1C(this->a.vel.z, this->a.vel.x);
                tmp.x = this->a.wall.push.x;
                tmp.y = 0.0f;
                tmp.z = this->a.wall.push.z;
                fn_1_26F4(&tmp, &norm);
                tmp.x = -this->a.vel.x;
                tmp.y = 0.0f;
                tmp.z = -this->a.vel.z;
                fn_1_26F4(&tmp, &back);
                tmp.x = 2.0f * norm.x - back.x;
                tmp.y = 0.0f;
                tmp.z = 2.0f * norm.z - back.z;
                fn_1_26F4(&tmp, &out);
                PSVECScale(&out, &this->a.vel, speed);
                if (PSVECMag(&this->a.vel) >= 5.0f) {
                    effPos2.x = 5.0f * -norm.x;
                    effPos2.y = 0.0f;
                    effPos2.z = 5.0f * -norm.z;
                    effRot2.x = 0.0f;
                    effRot2.y = 57.29578f * M747_Atan2f(this->a.wall.push.x, this->a.wall.push.z);
                    effRot2.z = 0.0f;
                    PSVECAdd(&effPos2, &this->a.pos, &effPos2);
                    CharEffectHitCreate(1, &effPos2, &effRot2);
                    fn_1_34BC(0x666, effPos2, 104.0f, 127.0f, 48.0f, 80.0f, 1);
                }
                break;
        }
    }
}

static inline HuVecF M747_BallPosGet(M747_BALL *ball)
{
    return ball->a.pos;
}

static inline HuVecF M747_BallPrevVelGet(M747_BALL *ball)
{
    return ball->a.prevVel;
}

/* Bounces this ball off ball no: both bounce off each other's line and are pushed apart. */
void fn_1_DF08(M747_BALL *this, s32 no)
{
    HuVecF pos;
    HuVecF otherPos;
    HuVecF vel;
    HuVecF otherVel;
    HuVecF newVel;
    HuVecF toOther;
    HuVecF toMe;
    HuVecF toOtherN;
    HuVecF toMeN;
    HuVecF push;
    HuVecF effPos;
    HuVecF effRot;
    HuVecF tmp1;
    HuVecF tmp2;
    float speed;
    float otherSpeed;
    float a1;
    float a2;
    float diff;
    float absDiff;
    float angle;
    float pushLen;

    pos = this->a.pos;
    tmp1 = M747_BallPosGet(lbl_1_bss_0.ball[no]);
    M747_VecCopyS(&otherPos, &tmp1);
    vel = this->a.vel;
    tmp2 = M747_BallPrevVelGet(lbl_1_bss_0.ball[no]);
    M747_VecCopyS(&otherVel, &tmp2);
    speed = PSVECMag(&vel);
    otherSpeed = PSVECMag(&otherVel);
    PSVECSubtract(&otherPos, &pos, &toOther);
    fn_1_26F4(&toOther, &toOtherN);
    PSVECSubtract(&pos, &otherPos, &toMe);
    fn_1_26F4(&toMe, &toMeN);
    if (0.0f != speed) {
        a1 = 57.29578f * M747_Atan2f(toOther.z, toOther.x);
        a2 = 57.29578f * M747_Atan2f(vel.z, vel.x);
        diff = a1 - a2;
        absDiff = M747_Fabsf(diff);
        if (absDiff > 180.0f) {
            absDiff = 360.0f - absDiff;
        }
        angle = a2 - diff;
        speed = absDiff * speed / 180.0f;
        vel.x = speed * cos(M_PI * angle / 180.0);
        vel.y = 0.0f;
        vel.z = speed * sin(M_PI * angle / 180.0);
    }
    else {
        vel.x = vel.y = vel.z = 0.0f;
    }
    if (0.0f != otherSpeed) {
        a1 = 57.29578f * M747_Atan2f(toMe.z, toMe.x);
        a2 = 57.29578f * M747_Atan2f(otherVel.z, otherVel.x);
        absDiff = M747_Fabsf(a1 - a2);
        if (absDiff > 180.0f) {
            absDiff = 360.0f - absDiff;
        }
        angle = a1;
        otherSpeed = (180.0f - absDiff) * otherSpeed / 180.0f;
        otherVel.x = otherSpeed * cos(M_PI * angle / 180.0);
        otherVel.y = 0.0f;
        otherVel.z = otherSpeed * sin(M_PI * angle / 180.0);
    }
    else {
        otherVel.x = otherVel.y = otherVel.z = 0.0f;
    }
    pushLen = 2.0f + M747_Fabsf(100.0f - PSVECMag(&toMe));
    PSVECScale(&toMeN, &push, pushLen);
    PSVECAdd(&pos, &push, &pos);
    if (PSVECMag(&this->a.vel) >= 5.0f) {
        effPos.x = 50.0f * toOtherN.x;
        effPos.y = 0.0f;
        effPos.z = 50.0f * toOtherN.z;
        effRot.x = 0.0f;
        effRot.y = 57.29578f * M747_Atan2f(toMe.x, toMe.z);
        effRot.z = 0.0f;
        PSVECAdd(&effPos, &this->a.pos, &effPos);
        CharEffectHitCreate(1, &effPos, &effRot);
        fn_1_34BC(0x666, effPos, 104.0f, 127.0f, 48.0f, 80.0f, 1);
    }
    newVel.x = vel.x;
    newVel.y = vel.y;
    newVel.z = vel.z;
    PSVECAdd(&newVel, &otherVel, &newVel);
    this->a.vel.x = newVel.x;
    this->a.vel.y = newVel.y;
    this->a.vel.z = newVel.z;
    this->a.pos.x = pos.x;
    this->a.pos.y = pos.y;
    this->a.pos.z = pos.z;
}

static inline HuVecF M747_PlayerPrevPosGet(M747_PLAYER *player)
{
    return player->a.prevPos;
}

/* Bounces the ball off player no and pushes it out of the player. */
void fn_1_E61C(M747_BALL *this, s32 no)
{
    HuVecF pos;
    HuVecF playerPos;
    HuVecF vel;
    HuVecF dir;
    HuVecF push;
    HuVecF away;
    HuVecF norm;
    HuVecF tmp;
    float speed;
    float a1;
    float a2;
    float diff;
    float absDiff;
    float angle;
    float pushLen;

    pos = this->a.pos;
    tmp = M747_PlayerPrevPosGet(lbl_1_bss_0.player[no]);
    M747_VecCopyS(&playerPos, &tmp);
    vel = this->a.vel;
    speed = PSVECMag(&vel);
    if (0.0f != speed) {
        PSVECSubtract(&playerPos, &pos, &dir);
        a1 = 57.29578f * M747_Atan2f(dir.z, dir.x);
        a2 = 57.29578f * M747_Atan2f(vel.z, vel.x);
        diff = a1 - a2;
        absDiff = M747_Fabsf(diff);
        if (absDiff > 180.0f) {
            absDiff = 360.0f - absDiff;
        }
        angle = a2 - diff;
        speed = absDiff * speed / 180.0f;
        vel.x = speed * cos(M_PI * angle / 180.0);
        vel.y = 0.0f;
        vel.z = speed * sin(M_PI * angle / 180.0);
    }
    else {
        vel.x = vel.y = vel.z = 0.0f;
    }
    PSVECSubtract(&pos, &playerPos, &away);
    pushLen = 2.0f + M747_Fabsf(100.0f - PSVECMag(&away));
    fn_1_26F4(&away, &norm);
    PSVECScale(&norm, &push, 0.3f * pushLen);
    PSVECAdd(&pos, &push, &pos);
    this->a.vel.x = vel.x;
    this->a.vel.y = vel.y;
    this->a.vel.z = vel.z;
    this->a.pos.x = pos.x;
    this->a.pos.y = pos.y;
    this->a.pos.z = pos.z;
}

static inline void M747_BallPlayerHit(M747_BALL *this, s32 no)
{
    HuVecF pos;
    HuVecF playerPos;
    HuVecF vel;
    HuVecF dir;
    HuVecF push;
    HuVecF away;
    HuVecF norm;
    HuVecF tmp;
    float speed;
    float a1;
    float a2;
    float diff;
    float absDiff;
    float angle;
    float pushLen;

    pos = this->a.pos;
    tmp = M747_PlayerPrevPosGet(lbl_1_bss_0.player[no]);
    M747_VecCopyS(&playerPos, &tmp);
    vel = this->a.vel;
    speed = PSVECMag(&vel);
    if (0.0f != speed) {
        PSVECSubtract(&playerPos, &pos, &dir);
        a1 = 57.29578f * M747_Atan2f(dir.z, dir.x);
        a2 = 57.29578f * M747_Atan2f(vel.z, vel.x);
        diff = a1 - a2;
        absDiff = M747_Fabsf(diff);
        if (absDiff > 180.0f) {
            absDiff = 360.0f - absDiff;
        }
        angle = a2 - diff;
        speed = absDiff * speed / 180.0f;
        vel.x = speed * cos(M_PI * angle / 180.0);
        vel.y = 0.0f;
        vel.z = speed * sin(M_PI * angle / 180.0);
    }
    else {
        vel.x = vel.y = vel.z = 0.0f;
    }
    PSVECSubtract(&pos, &playerPos, &away);
    pushLen = 2.0f + M747_Fabsf(100.0f - PSVECMag(&away));
    fn_1_26F4(&away, &norm);
    PSVECScale(&norm, &push, 0.3f * pushLen);
    PSVECAdd(&pos, &push, &pos);
    this->a.vel.x = vel.x;
    this->a.vel.y = vel.y;
    this->a.vel.z = vel.z;
    this->a.pos.x = pos.x;
    this->a.pos.y = pos.y;
    this->a.pos.z = pos.z;
}

/* Bounces the ball off the first player it touches, then off every other ball it touches. */
void fn_1_E9DC(M747_BALL *this)
{
    s32 i;
    s32 j;

    this->a.unk76 = 0;
    for (i = 0; i < 2; i++) {
        if (this->a.col.hit & lbl_1_rodata_898[i]) {
            M747_BallPlayerHit(this, i);
            break;
        }
    }
    for (j = 0; j < 7; j++) {
        if (j != this->a.no && (this->a.col.hit & lbl_1_rodata_8A0[j])) {
            fn_1_DF08(this, j);
        }
    }
}

M747_VTBL lbl_1_data_24C = { NULL, NULL, { fn_1_CAC8 } };
