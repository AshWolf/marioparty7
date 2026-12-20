#include "REL/m747dll.h"

/* The player class (one per team) and the computer player. */

/* Collision group of each team. */
const s32 lbl_1_rodata_6A0[2] = { 1, 2 };
/* Collision group of each ball. */
const s32 lbl_1_rodata_6A8[7] = { 4, 8, 16, 32, 64, 128, 256 };
/* Computer wait between kicks per difficulty: longest, then shortest. */
const float lbl_1_rodata_6C4[4] = { 2.25f, 1.5f, 0.75f, 0.0f };
const float lbl_1_rodata_6D4[4] = { 2.0f, 1.25f, 0.5f, 0.0f };

unsigned int lbl_1_data_108[9] = { 0x00AA0040, 0x00AA0041, 0x00AA0042, 0x00AA0043, 0x00AA008C, 0x00AA008D, 0x00B0001B, 0x00B00004, 0 };
u32 lbl_1_data_12C[5] = { 0x00B00000, 0x00B00001, 0x00B00018, 0x00B0001F, 0x00AA0031 };
float lbl_1_data_140 = 980.665f;
M747_PTMF lbl_1_data_144 = { 0, -1, fn_1_91D8 };
char lbl_1_data_150[] = "f-itemhook-r";
M747_PTMF lbl_1_data_160 = { 0, -1, fn_1_9E2C };
M747_PTMF lbl_1_data_16C = { 0, -1, fn_1_9904 };
M747_PTMF lbl_1_data_178 = { 0, -1, fn_1_A180 };
M747_PTMF lbl_1_data_184 = { 0, -1, fn_1_A180 };
M747_PTMF lbl_1_data_190 = { 0, -1, fn_1_9904 };

static inline void M747_ColInit(M747_COLOBJ *col)
{
    memset(col, 0, 4);
}

static inline void M747_ColDtor(M747_COLOBJ *col, s16 del)
{
    if (col) {
        if (del > 0) {
            fn_1_4154(col);
        }
    }
}

static inline void M747_ColCopy(M747_COLOBJ *dst, M747_COLOBJ *src)
{
    dst->active = src->active;
    dst->group = src->group;
    dst->type = src->type;
    dst->mask = src->mask;
    dst->hit = src->hit;
    dst->checked = src->checked;
    *(M747_COLSHAPE *)&dst->pos = *(M747_COLSHAPE *)&src->pos;
}

static inline void M747_PlayerAInit(M747_PLAYER *this)
{
    M747_PLAYERA *a = &this->a;

    memset(&a->col, 0, 4);
}

static inline void M747_PlayerADtor(M747_PLAYERA *this, s16 del)
{
    if (this) {
        M747_ColDtor(&this->col, 0);
        if (del > 0) {
            fn_1_4154(this);
        }
    }
}

M747_PLAYER *fn_1_8124(M747_PLAYER *this, s32 no, s32 camNo)
{
    fn_1_288(&this->base, 0x65, 0, 0);
    this->base.vtbl = &lbl_1_data_1D4;
    M747_PlayerAInit(this);
    memset(&this->a, 0, sizeof(M747_PLAYERA));
    memset(&this->b, 0, sizeof(M747_PLAYERB));
    this->a.playerNo = no;
    this->a.camNo = camNo;
    this->a.padNo = GwPlayerConf[no].padNo;
    this->a.curMot = 5;
    fn_1_82E0(this);
    return this;
}

M747_PLAYERA *fn_1_81F0(M747_PLAYERA *this, s16 del)
{
    if (this) {
        M747_ColDtor(&this->col, 0);
        if (del > 0) {
            fn_1_4154(this);
        }
    }
    return this;
}

M747_PLAYER *fn_1_8248(M747_PLAYER *this, s16 del)
{
    if (this) {
        this->base.vtbl = &lbl_1_data_1D4;
        Hu3DLLightKill(this->a.mdlId, this->a.lightId);
        Hu3DModelKill(this->a.mdlId);
        Hu3DModelKill(this->a.hookMdl);
        M747_PlayerADtor(&this->a, 0);
        fn_1_340(&this->base, 0);
        if (del > 0) {
            fn_1_4154(this);
        }
    }
    return this;
}

static inline s16 M747_GameMdlGet(M747_GAME *game, s32 no)
{
    return game->base.obj->mdlId[no];
}

static inline void M747_HookLinkBody(M747_PLAYER *this, s16 mdlId)
{
    this->a.hookMdl = Hu3DModelLink(mdlId);
}

static inline void M747_HookLink(M747_PLAYER *this, s16 mdlId)
{
    M747_HookLinkBody(this, mdlId);
}

void fn_1_82E0(M747_PLAYER *this)
{
    MGACTOR_PARAM param;
    s32 i;

    param.height = 150.0f;
    param.radius = 50.0f;
    param.param = this->a.camNo;
    param.type = 0;
    param.attr = 0;
    param.narrowHook = (COL_NARROW_HOOK)fn_1_AA08;
    param.correctHook = NULL;
    this->a.mgPlayer = MgPlayerCreate(this->a.playerNo, &param, 4, 1, 0x21, lbl_1_data_108);
    this->a.mdlId = this->a.mgPlayer->actor->mdlId;
    this->a.charNo = this->a.mgPlayer->charNo;
    MgPlayerVibrateCreate(this->a.mgPlayer);
    this->a.mgPlayer->omObj->work[3] = (u32)this;
    MgActorGravitySet(this->a.mgPlayer->actor, 80.0f);
    MgActorColMaskSet(this->a.mgPlayer->actor, 1 << this->a.camNo);
    M747_HookLink(this, M747_GameMdlGet(lbl_1_bss_0.game, 5));
    Hu3DModelHookSet(this->a.mdlId, lbl_1_data_150, this->a.hookMdl);
    Hu3DModelAttrReset(this->a.hookMdl, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowSet(this->a.hookMdl);
    {
        MGPLAYER_MODE_FUNC modeFunc[18] = { fn_1_BAB0, NULL, fn_1_BF6C, fn_1_BCA0, NULL, NULL, fn_1_BDFC };

        MgPlayerModeFuncSet(this->a.mgPlayer, modeFunc);
    }
    {
        float posX[2] = { -300.0f, 300.0f };
        float posZ[2] = { 150.0f, 50.0f };

        this->a.pos.x = posX[this->a.camNo];
        this->a.pos.y = 0.0f;
        this->a.pos.z = posZ[this->a.camNo];
    }
    MgActorPosSet(this->a.mgPlayer->actor, &this->a.pos);
    this->a.prevPos.x = this->a.pos.x;
    this->a.prevPos.y = this->a.pos.y;
    this->a.prevPos.z = this->a.pos.z;
    Hu3DModelLayerSet(this->a.mdlId, 3);
    Hu3DModelShadowSet(this->a.mdlId);
    Hu3DModelAmbSet(this->a.mdlId, 0.5f, 0.5f, 0.5f);
    this->a.lightId = Hu3DLLightCreate(this->a.mdlId, 0.0f, 1000.0f, 0.0f, 0.0f, -1.0f, -1.0f, 0xC0, 0xC0, 0xC0);
    Hu3DLLightInfinitytSet(this->a.mdlId, this->a.lightId);
    Hu3DLLightStaticSet(this->a.mdlId, this->a.lightId, TRUE);
    CharEffectLayerSet(7);
    MgPlayerDespawn(this->a.mgPlayer);
    Hu3DModelPosSetV(this->a.mdlId, &this->a.pos);
    Hu3DModelRotSet(this->a.mdlId, 0.0f, 0.0f, 0.0f);
    this->a.col.active = TRUE;
    this->a.col.group = lbl_1_rodata_6A0[this->a.camNo];
    this->a.col.type = 0;
    this->a.col.mask = 0;
    this->a.col.hit = 0;
    this->a.col.end.x = 40.0f;
    this->a.col.pos.x = this->a.pos.x;
    this->a.col.pos.y = this->a.pos.y;
    this->a.col.pos.z = this->a.pos.z;
    fn_1_7420(lbl_1_bss_0.colman, &this->a.col);
    for (i = 0; i < 5; i++) {
        this->a.motId[i] = CharMotionCreate(this->a.charNo, lbl_1_data_12C[i]);
    }
    CharMotionDataClose(this->a.charNo);
    this->a.wall.radius = 50.0f;
    this->a.wall.active = TRUE;
    this->a.wall.pos = &this->a.mgPlayer->actor->pos;
    fn_1_7B54(lbl_1_bss_0.wall[this->a.camNo], &this->a.wall);
    {
        float angle[2] = { 0.0f, 180.0f };

        this->b.comF = FALSE;
        this->b.angle = angle[this->a.camNo];
    }
    {
        M747_PTMF state;

        state = lbl_1_data_144;
        this->state = state;
    }
}

/* Plays motion motNo unless it is already playing (forceF restarts it). */
void fn_1_8788(M747_PLAYER *this, u32 motNo, u8 forceF, u8 noLoopF, float shift)
{
    if (this->a.curMot != motNo || forceF) {
        CharModelAttrSet(this->a.charNo, HU3D_MOTATTR_PAUSE);
        CharMotionShiftSet(this->a.charNo, motNo, 0.0f, shift, (noLoopF == FALSE) ? HU3D_MOTATTR_LOOP : HU3D_MOTATTR_NONE);
        this->a.curMot = motNo;
    }
}

static inline void M747_MotSet(M747_PLAYER *this, u32 motNo, u8 forceF, u8 noLoopF, float shift)
{
    if (this->a.curMot != motNo || forceF) {
        CharModelAttrSet(this->a.charNo, HU3D_MOTATTR_PAUSE);
        CharMotionShiftSet(this->a.charNo, motNo, 0.0f, shift, (noLoopF == FALSE) ? HU3D_MOTATTR_LOOP : HU3D_MOTATTR_NONE);
        this->a.curMot = motNo;
    }
}

/* Reads the player's position back from its actor. */
void fn_1_8840(M747_PLAYER *this)
{
    this->a.prevPos.x = this->a.pos.x;
    this->a.prevPos.y = this->a.pos.y;
    this->a.prevPos.z = this->a.pos.z;
    MgActorPosGet(this->a.mgPlayer->actor, &this->a.pos);
    this->a.col.pos.x = this->a.pos.x;
    this->a.col.pos.y = this->a.pos.y;
    this->a.col.pos.z = this->a.pos.z;
    this->a.modeAttr = MgPlayerModeAttrCheck(this->a.mgPlayer, 0x13);
    this->a.mode = this->a.mgPlayer->mode;
}

static inline void M747_PosUpdate(M747_PLAYER *this)
{
    this->a.prevPos.x = this->a.pos.x;
    this->a.prevPos.y = this->a.pos.y;
    this->a.prevPos.z = this->a.pos.z;
    MgActorPosGet(this->a.mgPlayer->actor, &this->a.pos);
    this->a.col.pos.x = this->a.pos.x;
    this->a.col.pos.y = this->a.pos.y;
    this->a.col.pos.z = this->a.pos.z;
    this->a.modeAttr = MgPlayerModeAttrCheck(this->a.mgPlayer, 0x13);
    this->a.mode = this->a.mgPlayer->mode;
}

/* Reads the player's pad. */
void fn_1_88C8(M747_PLAYER *this)
{
    memset(&this->a.stkX, 0, 0xC);
    this->a.btnDown = HuPadBtnDown[this->a.padNo];
    this->a.btn = HuPadBtn[this->a.padNo];
    this->a.stkX = HuPadStkX[this->a.padNo];
    this->a.stkY = HuPadStkY[this->a.padNo];
}

static inline void M747_PadRead(M747_PLAYER *this)
{
    memset(&this->a.stkX, 0, 0xC);
    this->a.btnDown = HuPadBtnDown[this->a.padNo];
    this->a.btn = HuPadBtn[this->a.padNo];
    this->a.stkX = HuPadStkX[this->a.padNo];
    this->a.stkY = HuPadStkY[this->a.padNo];
}

/* Hands the stick and buttons to the actor (A and B come only from the player's own choice). */
void fn_1_89B8(M747_PLAYER *this)
{
    MgPlayerPadSet(this->a.mgPlayer, (s8)this->a.stkX, (s8)this->a.stkY, this->a.btnDown | (HuPadBtnDown[this->a.mgPlayer->padNo] & ~(PAD_BUTTON_A | PAD_BUTTON_B)),
        this->a.btn | (HuPadBtn[this->a.mgPlayer->padNo] & ~(PAD_BUTTON_A | PAD_BUTTON_B)));
}

static inline void M747_PadSet(M747_PLAYER *this)
{
    MgPlayerPadSet(this->a.mgPlayer, (s8)this->a.stkX, (s8)this->a.stkY, this->a.btnDown | (HuPadBtnDown[this->a.mgPlayer->padNo] & ~(PAD_BUTTON_A | PAD_BUTTON_B)),
        this->a.btn | (HuPadBtn[this->a.mgPlayer->padNo] & ~(PAD_BUTTON_A | PAD_BUTTON_B)));
}

static inline HuVecF M747_BallPosGet(M747_BALL *ball)
{
    return ball->a.pos;
}

static inline HuVecF M747_BallVelGet(M747_BALL *ball)
{
    return ball->a.vel;
}

static inline void M747_VecCopy(HuVecF *dst, HuVecF *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline float M747_Fabsf(float x)
{
    return fabs(x);
}

/* Kick: every ball in front of the player flies off. */
void fn_1_8A68(M747_PLAYER *this)
{
    M747_COLOBJ col;
    M747_COLOBJ ballCol;
    M747_COLOBJ tmp;
    HuVecF pos;
    HuVecF kick;
    HuVecF effPos;
    HuVecF effRot;
    float rotY;
    u8 hitF;
    s32 i;

    M747_ColInit(&col);
    M747_ColInit(&ballCol);
    pos = this->a.pos;
    rotY = this->a.mgPlayer->actor->rotY;
    hitF = FALSE;
    pos.x += 60.0 * sin(M_PI * rotY / 180.0);
    pos.z += 60.0 * cos(M_PI * rotY / 180.0);
    kick.x = 30.0 * sin(M_PI * rotY / 180.0);
    kick.y = 0.0f;
    kick.z = 30.0 * cos(M_PI * rotY / 180.0);
    col.type = 0;
    col.end.x = 60.0f;
    col.pos.x = pos.x;
    col.pos.y = pos.y;
    col.pos.z = pos.z;
    for (i = 0; i < 7; i++) {
        tmp = fn_1_C1B8(lbl_1_bss_0.ball[i]);
        M747_ColCopy(&ballCol, &tmp);
        if (fn_1_6DE4(&col, &ballCol)) {
            fn_1_C70C(lbl_1_bss_0.ball[i], pos, kick);
            hitF = TRUE;
        }
    }
    if (hitF) {
        effPos = this->a.pos;
        effPos.x += 120.0 * sin(M_PI * rotY / 180.0);
        effPos.z += 120.0 * cos(M_PI * rotY / 180.0);
        effRot.x = effRot.y = effRot.z = 0.0f;
        effRot.y = rotY - 180.0f;
        CharEffectHitCreate(1, &effPos, &effRot);
        omVibrate(this->a.playerNo, 15, 7, 3);
        fn_1_34BC(0x665, effPos, 104.0f, 127.0f, 48.0f, 80.0f, 1);
    }
}

/* Stuns the player when a fast ball hits it. */
void fn_1_8E8C(M747_PLAYER *this)
{
    HuVecF vel;
    HuVecF tmp;
    s32 i;
    s32 hit;

    if (this->a.mgPlayer->stunType != 5) {
        hit = this->a.col.hit;
        for (i = 0; i < 7; i++) {
            if (hit & lbl_1_rodata_6A8[i]) {
                tmp = M747_BallVelGet(lbl_1_bss_0.ball[i]);
                M747_VecCopy(&vel, &tmp);
                if (PSVECMag(&vel) >= 10.0f) {
                    this->a.state = 0;
                    MgPlayerStunSet(this->a.mgPlayer, 1, 0.0f, -1);
                    {
                        M747_PTMF state;

                        state = lbl_1_data_160;
                        this->state = state;
                    }
                    omVibrate(this->a.playerNo, 30, 20, 0);
                    break;
                }
            }
        }
    }
}

static inline void M747_BallHitCheck(M747_PLAYER *this)
{
    HuVecF vel;
    HuVecF tmp;
    s32 i;
    s32 hit;

    if (this->a.mgPlayer->stunType != 5) {
        hit = this->a.col.hit;
        for (i = 0; i < 7; i++) {
            if (hit & lbl_1_rodata_6A8[i]) {
                tmp = M747_BallVelGet(lbl_1_bss_0.ball[i]);
                M747_VecCopy(&vel, &tmp);
                if (PSVECMag(&vel) >= 10.0f) {
                    this->a.state = 0;
                    MgPlayerStunSet(this->a.mgPlayer, 1, 0.0f, -1);
                    {
                        M747_PTMF state;

                        state = lbl_1_data_160;
                        this->state = state;
                    }
                    omVibrate(this->a.playerNo, 30, 20, 0);
                    break;
                }
            }
        }
    }
}

/* Pushes the player out of a ball it walked into. */
void fn_1_8FF4(M747_PLAYER *this)
{
    HuVecF pos;
    HuVecF ballPos;
    HuVecF dir;
    HuVecF norm;
    HuVecF push;
    HuVecF tmp;
    s32 i;
    s32 hit;
    float depth;

    hit = this->a.col.hit;
    MgActorPosGet(this->a.mgPlayer->actor, &pos);
    for (i = 0; i < 7; i++) {
        if (hit & lbl_1_rodata_6A8[i]) {
            break;
        }
    }
    if (i != 7) {
        tmp = M747_BallPosGet(lbl_1_bss_0.ball[i]);
        M747_VecCopy(&ballPos, &tmp);
        PSVECSubtract(&pos, &ballPos, &dir);
        depth = 100.0f - PSVECMag(&dir);
        depth = M747_Fabsf(depth);
        fn_1_26F4(&dir, &norm);
        PSVECScale(&norm, &push, 0.5 * depth);
        PSVECAdd(&pos, &push, &pos);
        this->a.pos.x = pos.x;
        this->a.pos.y = pos.y;
        this->a.pos.z = pos.z;
        MgActorPosSetRaw(this->a.mgPlayer->actor, &pos);
    }
}

static inline void M747_BallPush(M747_PLAYER *this)
{
    HuVecF pos;
    HuVecF ballPos;
    HuVecF dir;
    HuVecF norm;
    HuVecF push;
    HuVecF tmp;
    s32 i;
    s32 hit;
    float depth;

    hit = this->a.col.hit;
    MgActorPosGet(this->a.mgPlayer->actor, &pos);
    for (i = 0; i < 7; i++) {
        if (hit & lbl_1_rodata_6A8[i]) {
            break;
        }
    }
    if (i != 7) {
        tmp = M747_BallPosGet(lbl_1_bss_0.ball[i]);
        M747_VecCopy(&ballPos, &tmp);
        PSVECSubtract(&pos, &ballPos, &dir);
        depth = 100.0f - PSVECMag(&dir);
        depth = M747_Fabsf(depth);
        fn_1_26F4(&dir, &norm);
        PSVECScale(&norm, &push, 0.5 * depth);
        PSVECAdd(&pos, &push, &pos);
        this->a.pos.x = pos.x;
        this->a.pos.y = pos.y;
        this->a.pos.z = pos.z;
        MgActorPosSetRaw(this->a.mgPlayer->actor, &pos);
    }
}

/* Per-frame update: runs the current state. */
void fn_1_9190(M747_PLAYER *this)
{
    if (fn_1_EE44(&this->state)) {
        ((void (*)(M747_PLAYER *))this->state.func)((M747_PLAYER *)((u8 *)this + this->state.thisOfs));
    }
}

static inline void M747_StateSet(M747_PLAYER *this, M747_PTMF state)
{
    this->state = state;
}

/* State: the walk-in at the start. */
void fn_1_91D8(M747_PLAYER *this)
{
    s32 frame;

    frame = MgSeqFrameNoGet();
    MgPlayerPadSet(this->a.mgPlayer, 0, 0, HuPadBtnDown[this->a.mgPlayer->padNo] & ~(PAD_BUTTON_A | PAD_BUTTON_B), HuPadBtn[this->a.mgPlayer->padNo] & ~(PAD_BUTTON_A | PAD_BUTTON_B));
    switch (MgSeqModeGet()) {
        case 2:
            switch (this->a.state) {
                case 0:
                    if (this->a.camNo == 0) {
                        this->a.state++;
                    }
                    else {
                        this->a.state = 100;
                    }
                    break;
                case 1:
                    if (frame >= 60) {
                        this->a.state++;
                        M747_MotSet(this, this->a.mgPlayer->omObj->mtnId[1], TRUE, FALSE, 4.0f);
                    }
                    break;
                case 2:
                    frame -= 60;
                    this->a.mgPlayer->actor->rotY = fn_1_1B68(0.0f, 90.0f, frame, 60);
                    Hu3DModelRotSet(this->a.mdlId, 0.0f, this->a.mgPlayer->actor->rotY, 0.0f);
                    if (frame >= 60) {
                        this->a.state++;
                        M747_MotSet(this, this->a.mgPlayer->omObj->mtnId[0], FALSE, FALSE, 4.0f);
                    }
                    break;
                case 3:
                    if (frame >= 150) {
                        this->a.state++;
                        M747_MotSet(this, this->a.mgPlayer->omObj->mtnId[3], FALSE, TRUE, 4.0f);
                    }
                    break;
                case 4:
                    if (frame >= 168) {
                        HuVecF vel;
                        HuVecF effPos;
                        HuVecF effRot;

                        vel.x = vel.y = vel.z = 0.0f;
                        vel.x = 30.0f;
                        fn_1_C70C(lbl_1_bss_0.ball[7], this->a.pos, vel);
                        omVibrate(this->a.playerNo, 15, 7, 3);
                        effPos = this->a.pos;
                        effPos.x += 120.0f;
                        effRot.x = effRot.y = effRot.z = 0.0f;
                        effRot.y = 270.0f;
                        CharEffectHitCreate(1, &effPos, &effRot);
                        fn_1_34BC(0x665, effPos, 104.0f, 127.0f, 48.0f, 80.0f, 1);
                        this->a.state++;
                    }
                    break;
                case 5:
                    if (frame >= 186) {
                        M747_MotSet(this, this->a.mgPlayer->omObj->mtnId[0], FALSE, FALSE, 4.0f);
                        MgPlayerSpawn(this->a.mgPlayer, &this->a.pos);
                        MgPlayerComStkOn(this->a.mgPlayer);
                        this->a.state = 200;
                    }
                    break;
                case 100:
                    if (frame >= 171) {
                        this->a.state++;
                        this->a.time = 0;
                        M747_MotSet(this, this->a.mgPlayer->omObj->mtnId[4], FALSE, TRUE, 4.0f);
                    }
                    break;
                case 101:
                    if (Hu3DMotionEndCheck(this->a.mdlId)) {
                        M747_MotSet(this, this->a.mgPlayer->omObj->mtnId[0], FALSE, FALSE, 4.0f);
                        MgPlayerSpawn(this->a.mgPlayer, &this->a.pos);
                        MgPlayerComStkOn(this->a.mgPlayer);
                        this->a.state = 200;
                    }
                    break;
                case 200: {
                    float posX[4] = { -300.0f, 300.0f, 0.0f, 0.0f };
                    HuVecF target = { 0.0f, 0.0f, 0.0f };

                    target.x = posX[this->a.camNo];
                    if (MgActorVecChase(this->a.mgPlayer, &target, 6.0f, 5.0f) == TRUE) {
                        float rotY[2] = { 90.0f, -90.0f };

                        this->a.state++;
                        MgPlayerComStkOff(this->a.mgPlayer);
                        MgActorRotYSet(this->a.mgPlayer->actor, rotY[this->a.camNo]);
                    }
                    break;
                }
            }
            break;
        case 5:
            M747_StateSet(this, lbl_1_data_16C);
            break;
    }
}

/* State: playing. */
void fn_1_9904(M747_PLAYER *this)
{
    M747_PosUpdate(this);
    if (this->b.comF == TRUE) {
        fn_1_AA10(this);
    }
    else {
        M747_PadRead(this);
    }
    if (this->a.mode == 3) {
        if (++this->a.time == 18) {
            fn_1_8A68(this);
        }
    }
    else {
        this->a.time = 0;
    }
    M747_BallHitCheck(this);
    M747_BallPush(this);
    M747_PadSet(this);
    if (MgSeqModeGet() != 5) {
        M747_PTMF state;

        this->a.state = 0;
        state = lbl_1_data_178;
        this->state = state;
    }
}

void fn_1_9E28(M747_PLAYER *this) { }

/* State: knocked over by a ball. */
void fn_1_9E2C(M747_PLAYER *this)
{
    M747_PosUpdate(this);
    memset(&this->a.stkX, 0, 0xC);
    if (this->a.mode != 6) {
        if (MgSeqModeGet() != 5) {
            M747_PTMF state;

            this->a.state = 0;
            state = lbl_1_data_184;
            this->state = state;
        }
        else {
            M747_PTMF state;

            state = lbl_1_data_190;
            this->state = state;
        }
    }
    M747_BallPush(this);
    M747_PadSet(this);
}

void fn_1_A17C(M747_PLAYER *this) { }

static inline s16 M747_WinnerGet(M747_GAME *game)
{
    return game->winner;
}

/* State: the end of the game. */
void fn_1_A180(M747_PLAYER *this)
{
    s32 winner;
    float speed;

    M747_PosUpdate(this);
    memset(&this->a.stkX, 0, 0xC);
    M747_BallPush(this);
    M747_PadSet(this);
    switch (MgSeqModeGet()) {
        case 6:
            if (MgSeqFrameNoGet() == 65) {
                Hu3DModelHookReset(this->a.mdlId);
                Hu3DModelObjPosGet(this->a.mdlId, lbl_1_data_150, &this->a.smokePos);
                this->a.smokePos.z += 40.0f;
                this->a.smokePos.y += 60.0f;
                CharEffectSmokeCreateScale(1, &this->a.smokePos, 1.0f);
                CharEffectLayerSet(3);
                Hu3DModelAttrSet(this->a.hookMdl, HU3D_ATTR_DISPOFF);
                if (this->a.state == 3) {
                    M747_MotSet(this, this->a.motId[0], TRUE, FALSE, 4.0f);
                }
                else {
                    M747_MotSet(this, this->a.motId[1], TRUE, FALSE, 4.0f);
                    this->a.state = 12;
                }
            }
        case 7:
            switch (this->a.state) {
                case 0:
                    if (this->a.mgPlayer->mode == 0) {
                        MgPlayerDespawn(this->a.mgPlayer);
                        Hu3DModelAttrReset(this->a.mdlId, HU3D_ATTR_DISPOFF);
                        this->a.rotY = this->a.mgPlayer->actor->rotY;
                        this->a.time = this->a.time2 = 0;
                        this->a.state++;
                    }
                    break;
                case 1:
                    M747_MotSet(this, this->a.mgPlayer->omObj->mtnId[1], FALSE, FALSE, 4.0f);
                    this->a.state++;
                    break;
                case 2:
                case 12:
                    speed = 3.0f;
                    if (this->a.mgPlayer->actor->rotY > 0.0f) {
                        if ((this->a.mgPlayer->actor->rotY -= speed) <= 0.0f) {
                            this->a.mgPlayer->actor->rotY = 0.0f;
                            if (this->a.state == 2) {
                                M747_MotSet(this, this->a.mgPlayer->omObj->mtnId[0], TRUE, FALSE, 4.0f);
                            }
                            else {
                                M747_MotSet(this, this->a.motId[0], TRUE, FALSE, 4.0f);
                            }
                            this->a.state++;
                        }
                    }
                    else {
                        if ((this->a.mgPlayer->actor->rotY += speed) >= 0.0f) {
                            this->a.mgPlayer->actor->rotY = 0.0f;
                            if (this->a.state == 2) {
                                M747_MotSet(this, this->a.mgPlayer->omObj->mtnId[0], TRUE, FALSE, 4.0f);
                            }
                            else {
                                M747_MotSet(this, this->a.motId[0], TRUE, FALSE, 4.0f);
                            }
                            this->a.state++;
                        }
                    }
                    Hu3DModelRotSet(this->a.mdlId, 0.0f, this->a.mgPlayer->actor->rotY, 0.0f);
                    break;
            }
            break;
        case 8:
            if (MgSeqFrameNoGet() == 0) {
                winner = M747_WinnerGet(lbl_1_bss_0.game);
                MgPlayerDespawn(this->a.mgPlayer);
                this->a.state = 0;
                if (this->a.camNo == winner) {
                    M747_MotSet(this, this->a.motId[3], TRUE, TRUE, 4.0f);
                }
                else {
                    this->a.mgPlayer->stunType = 0;
                    MgPlayerSpawn(this->a.mgPlayer, &this->a.pos);
                    MgPlayerModeSet(this->a.mgPlayer, 2);
                    omVibrate(this->a.playerNo, 55, 7, 3);
                }
            }
            break;
    }
}

/* The actors' narrow collision hook: always collide. */
s32 fn_1_AA08(void)
{
    return 1;
}

/* The computer player's frame: pick a ball, walk to it and kick it. */
void fn_1_AA10(M747_PLAYER *this)
{
    fn_1_AFCC(this);
    this->b.targetF = FALSE;
    if (this->b.wait <= 0.0f && !this->b.targetF) {
        fn_1_AAAC(this);
        fn_1_B4E8(this);
    }
    else {
        this->b.wait -= 1.0f / 60.0f;
    }
    fn_1_B22C(this);
    fn_1_BA8C(this);
}

static inline float M747_Atan2f(float y, float x)
{
    return atan2(y, x);
}

/* Picks the nearest slow ball on the computer's own side (randomly among near ties). */
void fn_1_AAAC(M747_PLAYER *this)
{
    HuVecF targetPos[16];
    HuVecF targetDir[16];
    s32 targetNo[16];
    HuVecF tp;
    HuVecF td;
    s32 num = 0;
    float best = 10000.0f;
    HuVecF pos = this->a.pos;
    HuVecF ballPos;
    HuVecF dir;
    HuVecF vel;
    s32 n = 0;
    float range[2][2] = { { -825.0f, 0.0f }, { 0.0f, 825.0f } };
    s32 camNo = this->a.camNo;
    float min = range[camNo][0];
    float max = range[camNo][1];
    HuVecF tmp1;
    HuVecF tmp2;
    float angle;
    s32 i;
    s32 r;
    s32 no;
    float dist;

    pos.y = 0.0f;
    for (i = 0; i < 7; i++) {
        tmp1 = M747_BallVelGet(lbl_1_bss_0.ball[i]);
        M747_VecCopy(&vel, &tmp1);
        tmp2 = M747_BallPosGet(lbl_1_bss_0.ball[i]);
        M747_VecCopy(&ballPos, &tmp2);
        if (ballPos.x < min || ballPos.x > max) {
            continue;
        }
        num++;
        if (PSVECMag(&vel) >= 20.0f) {
            continue;
        }
        ballPos.y = 0.0f;
        PSVECSubtract(&ballPos, &pos, &dir);
        dist = PSVECMag(&dir);
        if (dist < 10.0f + best) {
            if (best - dist >= 100.0f) {
                n = 0;
                targetNo[n] = i;
                targetPos[n].x = ballPos.x;
                targetPos[n].y = ballPos.y;
                targetPos[n].z = ballPos.z;
                targetDir[n].x = dir.x;
                targetDir[n].y = dir.y;
                targetDir[n].z = dir.z;
                best = dist;
                n++;
            }
            else {
                targetNo[n] = i;
                targetPos[n].x = ballPos.x;
                targetPos[n].y = ballPos.y;
                targetPos[n].z = ballPos.z;
                targetDir[n].x = dir.x;
                targetDir[n].y = dir.y;
                targetDir[n].z = dir.z;
                best = dist;
                n++;
            }
        }
    }
    if (10000.0f != best) {
        r = frand() % n;
        no = targetNo[r];
        tp.x = targetPos[r].x;
        tp.y = targetPos[r].y;
        tp.z = targetPos[r].z;
        td.x = targetDir[r].x;
        td.y = targetDir[r].y;
        td.z = targetDir[r].z;
        angle = 90.0f + 57.29578f * M747_Atan2f(td.z, td.x);
        fn_1_28A4(&angle);
        tp.x += 50.0 * cos(M_PI * angle / 180.0);
        tp.z += 50.0 * sin(M_PI * angle / 180.0);
        this->b.targetNo = no;
        this->b.target.x = tp.x;
        this->b.target.y = tp.y;
        this->b.target.z = tp.z;
        this->b.dist = best;
        this->b.num = num;
        this->b.targetF = TRUE;
    }
}

/* Clears the computer's stick. */
void fn_1_AFCC(M747_PLAYER *this)
{
    memset(&this->b.stkX, 0, 0xC);
}

/* Turns the computer's stick a fifth of the way from its last angle to the new one. */
void fn_1_B000(M747_PLAYER *this)
{
    HuVecF stk = { 0.0f, 0.0f, 0.0f };
    float angle;
    float diff;
    float absDiff;
    float mag;
    float newAngle;

    stk.x = this->b.stkX;
    stk.z = this->b.stkY;
    angle = this->b.angle;
    newAngle = 57.29578f * M747_Atan2f(stk.z, stk.x);
    diff = newAngle - angle;
    absDiff = M747_Fabsf(diff);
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
    fn_1_28A4(&angle);
    this->b.angle = angle;
    this->b.stkX = mag * cos(M_PI * angle / 180.0);
    this->b.stkY = mag * sin(M_PI * angle / 180.0);
}

static inline void M747_ComTurn(M747_PLAYER *this)
{
    HuVecF stk = { 0.0f, 0.0f, 0.0f };
    float angle;
    float diff;
    float absDiff;
    float mag;
    float newAngle;

    stk.x = this->b.stkX;
    stk.z = this->b.stkY;
    angle = this->b.angle;
    newAngle = 57.29578f * M747_Atan2f(stk.z, stk.x);
    diff = newAngle - angle;
    absDiff = M747_Fabsf(diff);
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
    fn_1_28A4(&angle);
    this->b.angle = angle;
    this->b.stkX = mag * cos(M_PI * angle / 180.0);
    this->b.stkY = mag * sin(M_PI * angle / 180.0);
}

/* Walks the computer toward its target. */
void fn_1_B22C(M747_PLAYER *this)
{
    HuVecF dir;

    if (this->b.targetF) {
        PSVECSubtract(&this->b.target, &this->a.pos, &dir);
        this->b.stkX = 5.6f * dir.x;
        this->b.stkY = 5.6f * -dir.z;
        fn_1_2C50(&this->b.stkX, &this->b.stkY, 56.0f);
        M747_ComTurn(this);
    }
}

static inline BOOL M747_BallHeldCheck(M747_BALL *ball)
{
    return (ball->a.wall.seg != -1) ? TRUE : FALSE;
}

/* Decides whether the computer kicks now. */
void fn_1_B4E8(M747_PLAYER *this)
{
    M747_COLOBJ col;
    M747_COLOBJ ballCol;
    M747_COLOBJ tmp;
    HuVecF vel;
    HuVecF velTmp;
    HuVecF pos;
    HuVecF kick;
    HuVecF *p;
    M747_BALL *ball;
    float rotY;
    float diff;
    float absDiff;
    s32 i;
    s32 camNo;

    if (this->a.mode == 3) {
        return;
    }
    if (this->b.num >= 4 || M747_BallHeldCheck(lbl_1_bss_0.ball[this->b.targetNo]) == TRUE) {
        float angles[2][5] = {
            { 180.0f, 90.0f, 270.0f, 135.0f, 225.0f },
            { 0.0f, 90.0f, 270.0f, 45.0f, 315.0f },
        };

        camNo = this->a.camNo;
        for (i = 0; i < 5; i++) {
            diff = angles[camNo][i] - this->b.angle;
            absDiff = M747_Fabsf(diff);
            if (absDiff > 180.0f) {
                absDiff = 360.0f - absDiff;
            }
            if (absDiff < 20.0f) {
                return;
            }
        }
        this->b.timer = 0;
    }
    else {
        float angle[2] = { 0.0f, 180.0f };

        camNo = this->a.camNo;
        diff = angle[camNo] - this->b.angle;
        absDiff = M747_Fabsf(diff);
        if (absDiff > 180.0f) {
            absDiff = 360.0f - absDiff;
        }
        if (absDiff >= 80.0f && this->b.timer < 60) {
            this->b.timer++;
            return;
        }
    }
    ball = lbl_1_bss_0.ball[this->b.targetNo];
    velTmp = M747_BallVelGet(ball);
    p = &velTmp;
    vel = *p;
    if (PSVECMag(&vel) >= 2.0f) {
        return;
    }
    M747_ColInit(&col);
    M747_ColInit(&ballCol);
    pos = this->a.pos;
    rotY = this->a.mgPlayer->actor->rotY;
    pos.x += 60.0 * sin(M_PI * rotY / 180.0);
    pos.z += 60.0 * cos(M_PI * rotY / 180.0);
    kick.x = 30.0 * sin(M_PI * rotY / 180.0);
    kick.y = 0.0f;
    kick.z = 30.0 * cos(M_PI * rotY / 180.0);
    col.type = 0;
    col.end.x = 30.000002f;
    col.pos.x = pos.x;
    col.pos.y = pos.y;
    col.pos.z = pos.z;
    tmp = fn_1_C1B8(lbl_1_bss_0.ball[this->b.targetNo]);
    M747_ColCopy(&ballCol, &tmp);
    if (fn_1_6DE4(&col, &ballCol)) {
        this->b.btnDown |= PAD_BUTTON_A;
        this->b.wait = lbl_1_rodata_6D4[this->b.comDif] + (lbl_1_rodata_6C4[this->b.comDif] - lbl_1_rodata_6D4[this->b.comDif]) * frandf();
    }
}

/* Hands the computer's stick and buttons to the player. */
void fn_1_BA8C(M747_PLAYER *this)
{
    this->a.stkX = this->b.stkX;
    this->a.stkY = this->b.stkY;
    this->a.btnDown = this->b.btnDown;
    this->a.btn = this->b.btn;
}

static inline float M747_MotSpeedGet(M747_PLAYER *player)
{
    return player->a.motSpeed;
}

/* Player mode 0: walk, and kick on A. */
void fn_1_BAB0(MGPLAYER *player)
{
    M747_PLAYER *p = (M747_PLAYER *)player->omObj->work[3];
    float speed = M747_MotSpeedGet(p);
    float vel;
    s32 motNo;

    if (player->actor->colGroundAttr & 0x407F) {
        if (MgPlayerAttrCheck(player, MGPLAYER_ATTR_COMSTK) == 0 && (HuPadBtnDown[player->padNo] & PAD_BUTTON_A)) {
            MgPlayerModeSet(player, 3);
        }
        else if (player->actionFlag & 1) {
            vel = player->actor->push.x * player->actor->push.x + player->actor->push.z * player->actor->push.z;
            if (vel > 25.0f) {
                motNo = 2;
                speed = 1.0f;
            }
            else if (vel > 0.001) {
                motNo = 1;
                speed = 1.0f;
            }
            else {
                motNo = 0;
                speed = 1.0f;
            }
            if (player->motNo != (s16)motNo) {
                CharMotionShiftSet(player->charNo, player->omObj->mtnId[(s16)motNo], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
                player->motNo = motNo;
            }
        }
    }
    CharMotionSpeedSet(player->charNo, speed);
    Hu3DMotionSpeedSet(player->actor->mdlId, speed);
    p->a.motSpeed = speed;
}

/* Player mode 3: the kick. */
void fn_1_BCA0(MGPLAYER *player)
{
    switch (player->subMode) {
        case 0:
            if (player->motNo != 3) {
                CharMotionShiftSet(player->charNo, player->omObj->mtnId[3], 0.0f, 5.0f, HU3D_MOTATTR_NONE);
                player->motNo = 3;
            }
            player->timer = 36.0f;
            MgPlayerAttrSet(player, MGPLAYER_ATTR_ANGLELOCK | MGPLAYER_ATTR_MOVEOFF);
            player->subMode = 1;
            break;
        case 1:
            if (player->timer > 0.0f) {
                player->timer -= 1.0f;
            }
            else {
                MgPlayerAttrReset(player, MGPLAYER_ATTR_ANGLELOCK | MGPLAYER_ATTR_MOVEOFF);
                player->subMode = 2;
            }
            break;
        case 2:
            if (player->motNo != 0) {
                CharMotionShiftSet(player->charNo, player->omObj->mtnId[0], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
                player->motNo = 0;
            }
            MgPlayerModeSet(player, 0);
            break;
    }
}

/* Player mode 6: knocked over. */
void fn_1_BDFC(MGPLAYER *player)
{
    switch (player->subMode) {
        case 0:
            if (player->motNo != 5) {
                CharMotionShiftSet(player->charNo, player->omObj->mtnId[5], 0.0f, 5.0f, HU3D_MOTATTR_NONE);
                player->motNo = 5;
            }
            player->timer = 30.0f;
            MgPlayerAttrSet(player, MGPLAYER_ATTR_ANGLELOCK | MGPLAYER_ATTR_MOVEOFF);
            player->stunType = 6;
            player->subMode = 1;
            break;
        case 1:
            if (player->timer > 0.0f) {
                player->timer -= 1.0f;
            }
            else {
                player->subMode = 2;
            }
            break;
        case 2:
            player->stunType = 5;
            player->stunTime = 90.0f;
            MgPlayerAttrReset(player, MGPLAYER_ATTR_ANGLELOCK | MGPLAYER_ATTR_MOVEOFF);
            MgPlayerModeSet(player, 0);
            CharMotionShiftSet(player->charNo, player->omObj->mtnId[0], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
            player->motNo = 0;
            break;
    }
}

/* Player mode 2: celebrating or sulking at the end (stops when the stick is let go). */
void fn_1_BF6C(MGPLAYER *player)
{
    HuVecF stk;
    float mag;

    switch (player->subMode) {
        case 0:
            CharMotionShiftSet(player->charNo, player->omObj->mtnId[6], 0.0f, 20.0f, HU3D_MOTATTR_LOOP);
            MgPlayerModeAttrSet(player, MGPLAYER_MODEATTR_AIR);
            if (player->actor->colGroundAttr & 0x407F) {
                stk.x = HuPadStkX[player->padNo] / 5.6f;
                stk.y = 0.0f;
                stk.z = HuPadStkY[player->padNo] / 5.6f;
                mag = stk.z * stk.z + (stk.x * stk.x + stk.y * stk.y);
                if (mag < 25.0f) {
                    MgPlayerAttrSet(player, MGPLAYER_ATTR_ANGLELOCK | MGPLAYER_ATTR_MOVEOFF);
                    player->timer = 10.0f;
                    player->subMode = 1;
                }
            }
            break;
        case 1:
            break;
    }
}

M747_VTBL lbl_1_data_1D4 = { NULL, NULL, { fn_1_9190 } };

/* Static initializer: gravity per frame squared. */
void fn_1_C130(void)
{
    lbl_1_bss_E0 = (1.0f / 60.0f) * ((1.0f / 60.0f) * lbl_1_data_140);
}

__declspec(section ".ctors") static void (*const lbl_1_ctors_4)(void) = fn_1_C130;
