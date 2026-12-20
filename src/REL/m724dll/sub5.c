#include "REL/m724dll.h"

/* The team players: three players run around the room and try not to be hit by the crates.
   A player hit by crate 1 flies out of the room; crate 2 only stuns. The computer circles
   away from whatever comes at it. */

unsigned int lbl_1_data_220[3] = { 0xB00013, 0xB0001F, 0xB00018 };
float lbl_1_data_22C = 980.665f;

/* Spots the computer wanders to, four in each quarter of the room. */
const float lbl_1_rodata_800[4][2] = { { 400.0f, 400.0f }, { 300.0f, 400.0f }, { 400.0f, 300.0f }, { 300.0f, 300.0f } };
const float lbl_1_rodata_820[4][2] = { { -300.0f, 400.0f }, { -400.0f, 400.0f }, { -300.0f, 300.0f }, { -400.0f, 300.0f } };
const float lbl_1_rodata_840[4][2] = { { 400.0f, -300.0f }, { 300.0f, -300.0f }, { 400.0f, -400.0f }, { 300.0f, -400.0f } };
const float lbl_1_rodata_860[4][2] = { { -300.0f, -300.0f }, { -400.0f, -300.0f }, { -300.0f, -400.0f }, { -400.0f, -400.0f } };
const s32 lbl_1_rodata_880[4] = { 4, 4, 4, 4 };
const s16 lbl_1_rodata_890[3] = { 30, 80, 100 };
const s16 lbl_1_rodata_896[3] = { 20, 50, 100 };
const s16 lbl_1_rodata_89C[4] = { 50, 70, 100, 0 };
/* Collision groups and masks of each team player's two look-out bodies. */
const u32 lbl_1_rodata_8A4[4] = { 1, 2, 4, 8 };
const u32 lbl_1_rodata_8B4[4] = { 16, 32, 64, 128 };
const u32 lbl_1_rodata_8C4[6] = { 0xE0, 0xD0, 0xB0, 0x70, 0x100, 0x200 };
/* Chance in percent, by difficulty, that the computer dodges crate 1, dodges crate 2 or
   jumps over crate 2, or helps a player, and how long it waits when it does not. */
const float lbl_1_rodata_8DC[4] = { 95.0f, 98.5f, 100.0f, 100.0f };
const float lbl_1_rodata_8EC[4] = { 80.0f, 87.0f, 90.0f, 100.0f };
const float lbl_1_rodata_8FC[4] = { 90.0f, 97.0f, 100.0f, 100.0f };
const s32 lbl_1_rodata_90C[4] = { 20, 13, 10, 0 };

float *lbl_1_data_230[7] = {
    (float *)lbl_1_rodata_800,
    (float *)lbl_1_rodata_820,
    (float *)lbl_1_rodata_840,
    (float *)lbl_1_rodata_860,
    (float *)lbl_1_rodata_890,
    (float *)lbl_1_rodata_896,
    (float *)lbl_1_rodata_89C,
};

M724_PTMF lbl_1_data_24C = { 0, -1, fn_1_B368 };
M724_PTMF lbl_1_data_258 = { 0, -1, fn_1_B7D0 };
M724_PTMF lbl_1_data_264 = { 0, -1, fn_1_BA80 };
M724_PTMF lbl_1_data_270 = { 0, -1, fn_1_BA7C };
M724_PTMF lbl_1_data_27C = { 0, -1, fn_1_B8D0 };
M724_PTMF lbl_1_data_288 = { 0, -1, fn_1_D9E8 };
M724_PTMF lbl_1_data_294 = { 0, -1, fn_1_DB44 };
M724_PTMF lbl_1_data_2A0 = { 0, -1, fn_1_D568 };
M724_PTMF lbl_1_data_2AC = { 0, -1, fn_1_C670 };
M724_VTBL lbl_1_data_2B8 = { NULL, NULL, { fn_1_B320 } };

float lbl_1_bss_D0;

static inline void M724_TeamStateSet(M724_TEAM *this, M724_PTMF state)
{
    this->state = state;
}

static inline void M724_TeamMotSet(M724_TEAM *this, u32 mot, u8 forceF, u8 noLoopF, float shift)
{
    u32 attr;

    if (this->w.curMot != mot || forceF) {
        CharModelAttrSet(this->w.charNo, 0x40000002);
        if (!noLoopF) {
            attr = 0x40000001;
        }
        else {
            attr = 0;
        }
        CharMotionShiftSet(this->w.charNo, mot, 0.0f, shift, attr);
        this->w.curMot = mot;
    }
}

static inline void M724_TeamPadSet(M724_TEAM *this)
{
    MgPlayerPadSet(this->w.mgPlayer, 0, 0, HuPadBtnDown[this->w.mgPlayer->padNo] & ~(PAD_BUTTON_A | PAD_BUTTON_B),
        HuPadBtn[this->w.mgPlayer->padNo] & ~(PAD_BUTTON_A | PAD_BUTTON_B));
}

static inline void M724_ColObjCtor(M724_COLOBJ *this)
{
    memset(this, 0, 4);
}

static inline void M724_ColObjDtor(M724_COLOBJ *this, s16 del)
{
    if (this) {
        if (del > 0) {
            fn_1_3CBC(this);
        }
    }
}

static inline void M724_TeamWorkCtor(M724_TEAMWORK *this)
{
    M724_ColObjCtor(&this->col);
}

static inline void M724_TeamComCtor(M724_TEAMCOM *this)
{
    M724_ColObjCtor(&this->col1);
    M724_ColObjCtor(&this->col2);
}

static inline void M724_ColmanAdd(M724_COLOBJ *col)
{
    M724_COLMAN *colman = lbl_1_bss_0.colman;

    if (colman->num < 50) {
        colman->col[colman->num++] = col;
    }
}

static inline void M724_WallAdd(M724_WALLOBJ *obj)
{
    M724_WALL *wall = lbl_1_bss_0.wall;

    if (wall->objNum < 10) {
        wall->obj[wall->objNum++] = obj;
    }
}

static inline float M724_Fabs(float x)
{
    return fabs(x);
}

static inline float M724_Atan2(float y, float x)
{
    return atan2(y, x);
}

static inline HuVecF M724_BoxPosGet(M724_BOX *box)
{
    return box->w.pos;
}

static inline HuVecF M724_TeamPos(M724_TEAM *team)
{
    return team->w.pos;
}

static inline s32 M724_TeamPlayerNoGet(M724_TEAM *team)
{
    return team->w.playerNo;
}

static inline u8 M724_TeamWallF(M724_TEAM *team)
{
    u8 wallF = (team->w.wall.seg != -1) ? 1 : 0;

    return wallF;
}

static inline u8 M724_TeamWallHitF(M724_TEAM *team)
{
    return team->w.wallHitF;
}

/* Which quarter of the room pos is in. */
static inline s16 M724_QuadGet(HuVecF pos)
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

static inline u32 M724_GameMaskGet(M724_GAME *game)
{
    return game->unk28;
}

M724_TEAM *fn_1_A294(M724_TEAM *this, s32 playerNo, s32 teamNo)
{
    fn_1_36C(&this->base, 0x65, 0, 0);
    this->base.vtbl = &lbl_1_data_2B8;
    M724_TeamWorkCtor(&this->w);
    M724_TeamComCtor(&this->com);
    memset(&this->w, 0, sizeof(M724_TEAMWORK));
    memset(&this->com, 0, sizeof(M724_TEAMCOM));
    this->w.playerNo = playerNo;
    this->w.teamNo = teamNo;
    this->w.padNo = GwPlayerConf[playerNo].padNo;
    this->w.curMot = 3;
    fn_1_A500(this);
    return this;
}

/* The brain's destructor, kept as a function. */
M724_TEAMCOM *fn_1_A38C(M724_TEAMCOM *this, s16 del)
{
    if (this) {
        M724_ColObjDtor(&this->col2, 0);
        M724_ColObjDtor(&this->col1, 0);
        if (del > 0) {
            fn_1_3CBC(this);
        }
    }
    return this;
}

/* The body's destructor, kept as a function. */
M724_TEAMWORK *fn_1_A3F0(M724_TEAMWORK *this, s16 del)
{
    if (this) {
        M724_ColObjDtor(&this->col, 0);
        if (del > 0) {
            fn_1_3CBC(this);
        }
    }
    return this;
}

static inline void M724_TeamComDtor(M724_TEAMCOM *this, s16 del)
{
    if (this) {
        M724_ColObjDtor(&this->col2, 0);
        M724_ColObjDtor(&this->col1, 0);
        if (del > 0) {
            fn_1_3CBC(this);
        }
    }
}

static inline void M724_TeamWorkDtor(M724_TEAMWORK *this, s16 del)
{
    if (this) {
        M724_ColObjDtor(&this->col, 0);
        if (del > 0) {
            fn_1_3CBC(this);
        }
    }
}

M724_TEAM *fn_1_A448(M724_TEAM *this, s16 del)
{
    if (this) {
        this->base.vtbl = &lbl_1_data_2B8;
        Hu3DLLightKill(this->w.mdlId, this->w.lightId);
        MgPlayerColDisable(this->w.mgPlayer->actor);
        M724_TeamComDtor(&this->com, 0);
        M724_TeamWorkDtor(&this->w, 0);
        fn_1_424(&this->base, 0);
        if (del > 0) {
            fn_1_3CBC(this);
        }
    }
    return this;
}

void fn_1_A500(M724_TEAM *this)
{
    s32 i;

    {
        MGACTOR_PARAM param;

        param.height = 150.0f;
        param.radius = 40.0f;
        param.param = this->w.playerNo;
        param.type = 0;
        param.attr = 0;
        param.narrowHook = (COL_NARROW_HOOK)fn_1_ABD4;
        param.correctHookParam = 0;
        this->w.mgPlayer = MgPlayerCreate(this->w.playerNo, &param, 4, 1, 0xFFFFFFE3, NULL);
    }
    this->w.mdlId = this->w.mgPlayer->actor->mdlId;
    this->w.charNo = this->w.mgPlayer->charNo;
    MgPlayerVibrateCreate(this->w.mgPlayer);
    {
        float posX[4] = { 0.0f, 0.0f, -300.0f, 300.0f };
        float posZ[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

        this->w.pos.x = posX[this->w.teamNo];
        this->w.pos.y = 0.0f;
        this->w.pos.z = posZ[this->w.teamNo];
    }
    MgActorPosSet(this->w.mgPlayer->actor, &this->w.pos);
    this->w.prevPos.x = this->w.pos.x;
    this->w.prevPos.y = this->w.pos.y;
    this->w.prevPos.z = this->w.pos.z;
    Hu3DModelLayerSet(this->w.mdlId, 0);
    Hu3DModelShadowSet(this->w.mdlId);
    Hu3DModelAmbSet(this->w.mdlId, 0.5f, 0.5f, 0.5f);
    this->w.lightId = Hu3DLLightCreate(this->w.mdlId, 0.0f, 1000.0f, 100.0f, 0.0f, 0.0f, -1.0f, 0x88, 0x88, 0x88);
    Hu3DLLightInfinitytSet(this->w.mdlId, this->w.lightId);
    Hu3DLLightStaticSet(this->w.mdlId, this->w.lightId, 1);
    CharEffectLayerSet(3);
    MgPlayerDespawn(this->w.mgPlayer);
    Hu3DModelPosSetV(this->w.mdlId, &this->w.pos);
    Hu3DModelRotSet(this->w.mdlId, 0.0f, 0.0f, 0.0f);
    for (i = 0; i < 3; i++) {
        this->w.motId[i] = (s16)CharMotionCreate(this->w.charNo, lbl_1_data_220[i]);
    }
    CharMotionDataClose(this->w.charNo);
    this->w.wall.radius = 40.0f;
    this->w.wall.active = 1;
    this->w.wall.pos = &this->w.mgPlayer->actor->pos;
    M724_WallAdd(&this->w.wall);
    {
        u8 dirF[4] = { 0 };

        this->com.comF = 0;
        this->com.area = frand() & 3;
        this->com.spot = frand() % lbl_1_rodata_880[this->com.area];
        this->com.dirF = dirF[this->w.teamNo];
    }
    this->com.target.x = lbl_1_data_230[this->com.area][this->com.spot * 2];
    this->com.target.y = 0.0f;
    this->com.target.z = lbl_1_data_230[this->com.area][this->com.spot * 2 + 1];
    this->com.wait = frand() % 120 + 60;
    this->com.radius = 100.0f * (3.0f + frandf());
    this->com.angleOfs = 120.0f;
    this->com.angle = 180.0f;
    this->com.col1.active = 1;
    this->com.col1.group = lbl_1_rodata_8A4[this->w.teamNo];
    this->com.col1.type = 2;
    this->com.col1.mask = 0x100;
    this->com.col1.hit = 0;
    this->com.col1.end.x = 100.0f * (3.5f + frandf());
    this->com.col1.pos.x = this->w.pos.x;
    this->com.col1.pos.y = this->w.pos.y;
    this->com.col1.pos.z = this->w.pos.z;
    M724_ColmanAdd(&this->com.col1);
    this->com.col2.active = 1;
    this->com.col2.group = lbl_1_rodata_8B4[this->w.teamNo];
    this->com.col2.type = 0;
    this->com.col2.mask = lbl_1_rodata_8C4[this->w.teamNo] | 0x200;
    this->com.col2.hit = 0;
    this->com.col2.end.x = 200.0f;
    this->com.col2.pos.x = this->w.pos.x;
    this->com.col2.pos.y = this->w.pos.y;
    this->com.col2.pos.z = this->w.pos.z;
    M724_ColmanAdd(&this->com.col2);
    M724_TeamStateSet(this, lbl_1_data_24C);
}

void fn_1_AB1C(M724_TEAM *this, u32 mot, u8 forceF, u8 noLoopF, float shift)
{
    u32 attr;

    if (this->w.curMot != mot || forceF) {
        CharModelAttrSet(this->w.charNo, 0x40000002);
        if (!noLoopF) {
            attr = 0x40000001;
        }
        else {
            attr = 0;
        }
        CharMotionShiftSet(this->w.charNo, mot, 0.0f, shift, attr);
        this->w.curMot = mot;
    }
}

/* Player body hits: notes what hit the player, and pushes a player away from a player
   who is pinned against the wall. */
s32 fn_1_ABD4(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    static const u16 crateBits[2] = { 0x100, 0x200 };
    s32 self = 0;
    s32 other;
    s32 i;

    for (i = 0; i < 3; i++) {
        if (a->paramB == M724_TeamPlayerNoGet(lbl_1_bss_0.team[i])) {
            break;
        }
    }
    self = i;
    lbl_1_bss_0.team[self]->com.hitF = 1;
    if (b->type == 5 || b->type == 6) {
        lbl_1_bss_0.team[self]->w.hitBits |= crateBits[b->type - 5];
    }
    else if (b->type == 0) {
        other = 0;
        for (i = 0; i < 3; i++) {
            if (b->paramB == M724_TeamPlayerNoGet(lbl_1_bss_0.team[i])) {
                break;
            }
        }
        other = i;
        if (M724_TeamWallF(lbl_1_bss_0.team[self]) == 1 && M724_TeamWallF(lbl_1_bss_0.team[other]) == 1) {
            return 1;
        }
        if (M724_TeamWallF(lbl_1_bss_0.team[self]) == 1 || M724_TeamWallHitF(lbl_1_bss_0.team[self]) == 1) {
            a->normPos.x = 0.0f;
            a->normPos.z = 0.0f;
            return 0;
        }
        if (M724_TeamWallF(lbl_1_bss_0.team[other]) == 1 || M724_TeamWallHitF(lbl_1_bss_0.team[other]) == 1) {
            u16 bits[3] = { 2, 4, 8 };

            lbl_1_bss_0.team[self]->w.hitBits |= bits[other];
            if ((M724_TeamWallF(lbl_1_bss_0.team[other]) == 1 && M724_TeamWallHitF(lbl_1_bss_0.team[self]) == 0)
                || (M724_TeamWallHitF(lbl_1_bss_0.team[other]) == 1 && M724_TeamWallHitF(lbl_1_bss_0.team[self]) == 0)) {
                float k = 0.3f;
                HuVecF push;
                HuVecF diff;

                push.x = push.y = push.z = 0.0f;
                PSVECSubtract(&b->point, &a->point, &diff);
                if (diff.x < 0.0f) {
                    push.x = k * (fabs(a->normPos.x) + M724_Fabs(b->normPos.x));
                }
                else {
                    push.x = k * -(fabs(a->normPos.x) + M724_Fabs(b->normPos.x));
                }
                if (diff.z < 0.0f) {
                    push.z = k * (fabs(a->normPos.z) + M724_Fabs(b->normPos.z));
                }
                else {
                    push.z = k * -(fabs(a->normPos.z) + M724_Fabs(b->normPos.z));
                }
                push.y = 0.0f;
                PSVECAdd(&a->point, &push, &a->point);
                a->normPos.x = 0.0f;
                a->normPos.z = 0.0f;
            }
        }
    }
    return 1;
}

void fn_1_B314(M724_TEAM *this)
{
    this->com.comF = 1;
}

void fn_1_B320(M724_TEAM *this)
{
    if (fn_1_10ED0(&this->state)) {
        ((void (*)(M724_TEAM *))this->state.func)((M724_TEAM *)((u8 *)this + this->state.thisOfs));
    }
}

/* Intro: the players turn round, cheer and then walk to their start spots. */
void fn_1_B368(M724_TEAM *this)
{
    s32 frame;

    this->w.prevPos.x = this->w.pos.x;
    this->w.prevPos.y = this->w.pos.y;
    this->w.prevPos.z = this->w.pos.z;
    MgActorPosGet(this->w.mgPlayer->actor, &this->w.pos);
    frame = MgSeqFrameNoGet();
    M724_TeamPadSet(this);
    switch (MgSeqModeGet()) {
        case 2:
            switch (this->w.mode) {
                case 0:
                    if (frame >= 120) {
                        this->w.mode++;
                        M724_TeamMotSet(this, this->w.mgPlayer->omObj->mtnId[1], 0, 0, 4.0f);
                    }
                    break;
                case 1:
                    frame -= 120;
                    this->w.mgPlayer->actor->rotY = fn_1_1980(0.0f, 180.0f, frame, 60);
                    Hu3DModelRotSet(this->w.mdlId, 0.0f, this->w.mgPlayer->actor->rotY, 0.0f);
                    if (frame >= 60) {
                        this->w.mode++;
                        M724_TeamMotSet(this, this->w.mgPlayer->omObj->mtnId[0], 0, 0, 4.0f);
                    }
                    break;
                case 2:
                    if (frame >= 300) {
                        this->w.mode++;
                        M724_TeamMotSet(this, this->w.motId[2], 0, 1, 4.0f);
                    }
                    break;
                case 3:
                    if (Hu3DMotionEndCheck(this->w.mdlId) == 1) {
                        this->w.mode++;
                        M724_TeamMotSet(this, this->w.mgPlayer->omObj->mtnId[0], 0, 0, 4.0f);
                        MgPlayerSpawn(this->w.mgPlayer, &this->w.pos);
                        MgPlayerComStkOn(this->w.mgPlayer);
                    }
                    break;
                case 4: {
                    float posX[4] = { 0.0f, 0.0f, -300.0f, 300.0f };
                    HuVecF target = { 0.0f, 0.0f, 300.0f };

                    target.x = posX[this->w.teamNo];
                    if (MgActorVecChase(this->w.mgPlayer, &target, 6.0f, 1.0f) == 1) {
                        this->w.mode++;
                        MgPlayerComStkOff(this->w.mgPlayer);
                        MgActorRotYSet(this->w.mgPlayer->actor, 180.0f);
                    }
                    break;
                }
            }
            break;
        case 5:
            this->w.mode = 0;
            M724_TeamStateSet(this, lbl_1_data_258);
            break;
    }
}

/* Play. */
void fn_1_B7D0(M724_TEAM *this)
{
    fn_1_DDA4(this);
    if (this->com.comF == 1) {
        fn_1_C424(this);
    }
    if (fn_1_BEDC(this) == 0) {
        fn_1_C200(this);
    }
    if (MgSeqModeGet() != 5 && this->w.outF == 0) {
        COLBODY_PARAM *param = (COLBODY_PARAM *)ColMapActorGetSafe(this->w.mgPlayer->actor->no);

        param->radius = 60.0f;
        ColMapActorParamSet(param, this->w.mgPlayer->actor->no);
        this->w.mode = 0;
        M724_TeamStateSet(this, lbl_1_data_264);
    }
}

/* Flying out of the room after crate 1 hit the player. */
void fn_1_B8D0(M724_TEAM *this)
{
    float velY = this->w.vel.y;

    this->w.vel.y += -lbl_1_bss_D0;
    velY = 0.5f * (velY + this->w.vel.y);
    this->w.pos.x += this->w.vel.x;
    this->w.pos.z += this->w.vel.z;
    this->w.pos.y += velY;
    Hu3DModelPosSetV(this->w.mdlId, &this->w.pos);
    MgActorPosSetRaw(this->w.mgPlayer->actor, &this->w.pos);
    MgActorColAttrSet(this->w.mgPlayer->actor, 0x10);
    this->w.fallTime += 1.0f / 60.0f;
    if (this->w.fallTime >= 2.0f) {
        Hu3DModelAttrSet(this->w.mdlId, HU3D_ATTR_DISPOFF);
        M724_TeamMotSet(this, this->w.mgPlayer->omObj->mtnId[0], 0, 0, 4.0f);
        M724_TeamStateSet(this, lbl_1_data_270);
    }
}

void fn_1_BA7C(M724_TEAM *this) { }

/* Results: the players still in the room line up, turn to the front and cheer or slump. */
void fn_1_BA80(M724_TEAM *this)
{
    u32 mask;
    u8 doneF;
    float speed;

    fn_1_DDA4(this);
    fn_1_C200(this);
    M724_TeamPadSet(this);
    switch (MgSeqModeGet()) {
        case 6:
        case 7:
            switch (this->w.mode) {
                case 0:
                    mask = M724_GameMaskGet(lbl_1_bss_0.game);
                    doneF = 0;
                    if (this->w.time >= 60) {
                        doneF = 1;
                    }
                    else {
                        this->w.time++;
                    }
                    if (this->w.mgPlayer->mode == 0 && this->w.pos.y < 10.0f) {
                        mask |= 1 << this->w.teamNo;
                    }
                    else {
                        mask &= ~(1 << this->w.teamNo);
                    }
                    if ((mask & 0xF) == (lbl_1_bss_0.game->winMask & 0xF) && doneF) {
                        this->w.rotY = this->w.mgPlayer->actor->rotY;
                        MgPlayerDespawn(this->w.mgPlayer);
                        M724_TeamMotSet(this, this->w.mgPlayer->omObj->mtnId[1], 0, 0, 4.0f);
                        Hu3DModelAttrReset(this->w.mdlId, HU3D_ATTR_DISPOFF);
                        this->com.action = 1;
                        this->w.mode++;
                    }
                    lbl_1_bss_0.game->unk28 = mask;
                    break;
                case 1:
                    speed = 3.0f;
                    doneF = 0;
                    if (this->w.rotY < 0.0f) {
                        if ((this->w.rotY += speed) >= 0.0f) {
                            this->w.rotY = 0.0f;
                            doneF = 1;
                        }
                    }
                    else {
                        if ((this->w.rotY -= speed) <= 0.0f) {
                            this->w.rotY = 0.0f;
                            doneF = 1;
                        }
                    }
                    Hu3DModelRotSet(this->w.mdlId, 0.0f, this->w.rotY, 0.0f);
                    if (doneF) {
                        /* The original builds the new mask in a register it never loaded; this
                           reads the game's mask first, which is what it means to do. */
                        mask = M724_GameMaskGet(lbl_1_bss_0.game);
                        mask |= 1 << (this->w.teamNo + 4);
                        lbl_1_bss_0.game->unk28 = mask;
                        M724_TeamMotSet(this, this->w.mgPlayer->omObj->mtnId[0], 0, 0, 4.0f);
                        this->w.mode++;
                    }
                    break;
            }
            break;
        case 8:
            if (this->w.mode != 0 && this->w.playerNo == MgSeqFrameNoGet()) {
                MgPlayerDespawn(this->w.mgPlayer);
                M724_TeamMotSet(this, this->w.motId[1], 1, 1, 4.0f);
            }
            break;
    }
}

/* Crate 1 hit the player: send them flying out of the room. */
static inline u8 M724_TeamFlyCheck(M724_TEAM *this)
{
    HuVecF boxPos;
    HuVecF diff;
    HuVecF dir;

    if (this->w.hitBits & 0x100) {
        this->w.hitBits = 0;
        this->w.outF = 1;
        this->w.fallTime = 0.0f;
        boxPos = M724_BoxPosGet(lbl_1_bss_0.box[0]);
        if (this->w.pos.x >= 200.0f && this->w.pos.z > 300.0f) {
            dir.x = 1.0f;
            dir.y = 0.0f;
            dir.z = 0.0f;
        }
        else {
            PSVECSubtract(&this->w.pos, &boxPos, &diff);
            fn_1_250C(&diff, &dir);
        }
        this->w.vel.x = (1.0f / 60.0f) * (100.0f * (12.0f * dir.x));
        this->w.vel.y = 100.0f * lbl_1_bss_D0;
        this->w.vel.z = (1.0f / 60.0f) * (100.0f * (12.0f * dir.z));
        MgPlayerDespawn(this->w.mgPlayer);
        Hu3DModelAttrReset(this->w.mdlId, HU3D_ATTR_DISPOFF);
        omVibrate(this->w.playerNo, 90, 4, 4);
        MgActorColAttrSet(this->w.mgPlayer->actor, 0x10);
        MgPlayerAttrSet(this->w.mgPlayer, 1);
        MgPlayerAttrSet(this->w.mgPlayer, 0x300);
        this->w.wall.active = 0;
        fn_1_303C(0x5AF, this->w.pos, -1436.0f, -496.0f, 104.0f, 127.0f, 48.0f, 80.0f, 1);
        M724_TeamMotSet(this, this->w.motId[0], 0, 0, 4.0f);
        M724_TeamStateSet(this, lbl_1_data_27C);
        return 1;
    }
    return 0;
}

u8 fn_1_BEDC(M724_TEAM *this)
{
    return M724_TeamFlyCheck(this);
}

/* Crate 2 hit the player: stun them. Also notes being pinned to the wall by a player. */
void fn_1_C200(M724_TEAM *this)
{
    if ((this->w.hitBits & 0x200) && this->w.mgPlayer->stunType != 5) {
        HuVecF boxPos = M724_BoxPosGet(lbl_1_bss_0.box[1]);
        HuVecF diff;
        float angle;

        PSVECSubtract(&this->w.pos, &boxPos, &diff);
        angle = 57.29578f * M724_Atan2(diff.x, diff.z);
        MgPlayerStunSet(this->w.mgPlayer, 1, angle, 0);
        if (this->w.mgPlayer->mode != 6) {
            omVibrate(this->w.playerNo, 45, 4, 4);
            fn_1_303C(0x5AE, this->w.pos, -1436.0f, -496.0f, 104.0f, 127.0f, 48.0f, 80.0f, 1);
        }
    }
    if (this->w.hitBits & 0xF0) {
        if (this->w.wall.seg == -1) {
            this->w.wallHitF = 0;
        }
        else {
            this->w.wallHitF = 1;
        }
    }
    else {
        this->w.wallHitF = 0;
    }
    this->w.hitBits = 0;
}

/* The computer's turn. */
void fn_1_C424(M724_TEAM *this)
{
    s32 i;
    s32 j;
    M724_PTMF think[4] = { { 0 } };

    think[0] = lbl_1_data_288;
    think[1] = lbl_1_data_294;
    think[2] = lbl_1_data_2A0;
    think[3] = lbl_1_data_2AC;
    fn_1_DD58(this);
    for (i = 0; i < 3; i++) {
        if (this->com.waitF[i] == 1) {
            if (--this->com.waitTime[i] < 0) {
                this->com.waitF[i] = 0;
                this->com.waitTime[i] = 0;
            }
        }
    }
    for (j = 0; j < 4; j++) {
        this->com.think = think[j];
        if (((u8 (*)(M724_TEAM *))this->com.think.func)((M724_TEAM *)((u8 *)this + this->com.think.thisOfs)) == 1) {
            break;
        }
    }
    fn_1_DCA0(this);
    fn_1_DE24(this);
    fn_1_DF40(this);
    this->com.hitF = 0;
}

/* Which quarter of the room pos is in. */
s16 fn_1_C61C(M724_TEAM *this, HuVecF *pos)
{
    s32 quad = 0;

    if (pos->x < 0.0f) {
        quad += 1;
    }
    if (pos->z < 0.0f) {
        quad += 2;
    }
    return quad;
}

/* Wander: after a while, go to a spot in the quarter facing crate 1. */
u8 fn_1_C670(M724_TEAM *this)
{
    s16 quad;
    s16 boxQuad;
    s16 num;
    s32 i;
    s16 list[8];

    if (this->com.busyF) {
        return 0;
    }
    if (this->com.action != 0) {
        return 0;
    }
    quad = M724_QuadGet(this->w.pos);
    boxQuad = M724_QuadGet(M724_BoxPosGet(lbl_1_bss_0.box[0]));
    if (--this->com.wait <= 0) {
        s16 area[4] = { 3, 2, 1, 0 };

        num = 0;
        this->com.area = area[boxQuad];
        num = 0;
        for (i = 0; i < lbl_1_rodata_880[this->com.area]; i++) {
            if (i != this->com.spot) {
                list[num++] = i;
            }
        }
        this->com.spot = list[frand() % num];
        this->com.target.x = lbl_1_data_230[this->com.area][this->com.spot * 2];
        this->com.target.y = 0.0f;
        this->com.target.z = lbl_1_data_230[this->com.area][this->com.spot * 2 + 1];
        this->com.action = 4;
        return 1;
    }
    return 0;
}

/* Sets a target on a circle round center, on the side away from it. Turns the other way
   when stuck at the wall. */
u8 fn_1_C92C(M724_TEAM *this, HuVecF *center, u8 checkF)
{
    u8 hitF;
    u8 ret;
    HuVecF pos;
    HuVecF diff;
    HuVecF ofs;
    float angle;
    float dist;

    hitF = !checkF ? 0 : (this->com.hitF ? 1 : 0);
    ret = 0;
    pos = this->w.pos;
    PSVECSubtract(center, &pos, &diff);
    diff.y = 0.0f;
    angle = 57.29578f * M724_Atan2(diff.z, diff.x);
    if (this->w.wall.seg != -1 || (hitF && MgSeqModeGet() == 5)) {
        if (++this->com.dirTime > 20 && !this->com.dirLockF) {
            this->com.dirF ^= 1;
            this->com.dirTime = 0;
        }
    }
    dist = PSVECMag(&diff);
    dist = (dist > 600.0f) ? 600.0f : ((dist < 0.0f) ? 0.0f : dist);
    this->com.angleOfs = (-90.0f * dist) / 600.0f;
    this->com.angleOfs += 180.0f;
    if (this->com.dirF == 0) {
        angle -= this->com.angleOfs;
    }
    else {
        angle += this->com.angleOfs;
    }
    fn_1_26BC(&angle);
    ofs.x = this->com.radius * cos(3.141592653589793 * angle / 180.0);
    ofs.z = this->com.radius * sin(3.141592653589793 * angle / 180.0);
    this->com.target.x = this->w.pos.x + ofs.x;
    this->com.target.z = this->w.pos.z + ofs.z;
    if (M724_Fabs(this->com.target.x) > 550.0f) {
        if (this->com.target.x < 0.0f) {
            this->com.target.x = -550.0f;
        }
        else {
            this->com.target.x = 550.0f;
        }
    }
    if (M724_Fabs(this->com.target.z) > 450.0f) {
        if (this->com.target.z < 0.0f) {
            this->com.target.z = -450.0f;
        }
        else {
            this->com.target.z = 450.0f;
        }
    }
    return ret;
}

/* As fn_1_C92C, but near a corner or a wall runs along the wall instead. */
u8 fn_1_CD74(M724_TEAM *this, HuVecF *center)
{
    u8 hitF;
    u8 ret;
    s32 side;
    HuVecF pos;
    HuVecF diff;
    HuVecF ofs;
    float angle;
    float dist;
    float absX;
    float absZ;

    hitF = 0;
    ret = 0;
    pos = this->w.pos;
    PSVECSubtract(center, &pos, &diff);
    diff.y = 0.0f;
    angle = 57.29578f * M724_Atan2(diff.z, diff.x);
    if (this->w.wall.seg != -1 || (hitF && MgSeqModeGet() == 5)) {
        if (++this->com.dirTime > 20 && !this->com.dirLockF) {
            this->com.dirF ^= 1;
            this->com.dirTime = 0;
        }
    }
    dist = PSVECMag(&diff);
    dist = (dist > 600.0f) ? 600.0f : ((dist < 0.0f) ? 0.0f : dist);
    this->com.angleOfs = (-90.0f * dist) / 600.0f;
    this->com.angleOfs += 180.0f;
    absX = M724_Fabs(this->w.pos.x);
    absZ = M724_Fabs(this->w.pos.z);
    if (absX < 480.00003f && absZ < 480.00003f) {
        if (this->com.dirF == 0) {
            angle -= this->com.angleOfs;
        }
        else {
            angle += this->com.angleOfs;
        }
        fn_1_26BC(&angle);
        ofs.x = this->com.radius * cos(3.141592653589793 * angle / 180.0);
        ofs.z = this->com.radius * sin(3.141592653589793 * angle / 180.0);
        this->com.target.x = this->w.pos.x + ofs.x;
        this->com.target.z = this->w.pos.z + ofs.z;
        return ret;
    }
    ofs.x = cos(3.141592653589793 * angle / 180.0);
    ofs.z = sin(3.141592653589793 * angle / 180.0);
    if (absX > 480.00003f && absZ > 400.0f) {
        if (M724_Fabs(center->z) > M724_Fabs(center->x)) {
            if (center->z < 0.0f) {
                ofs.z = 400.0f;
                side = 8;
            }
            else {
                ofs.z = -400.0f;
                side = 2;
            }
            if (M724_Fabs(this->w.pos.x) < 480.0) {
                ofs.x = this->w.pos.x;
            }
            else if (this->w.pos.x < 0.0f) {
                ofs.x = -480.0f;
            }
            else {
                ofs.x = 480.0f;
            }
        }
        else {
            if (center->x < 0.0f) {
                ofs.x = 480.00003f;
                side = 6;
            }
            else {
                ofs.x = -480.00003f;
                side = 4;
            }
            if (M724_Fabs(this->w.pos.z) < 400.0) {
                ofs.z = this->w.pos.z;
            }
            else if (this->w.pos.z < 0.0f) {
                ofs.z = -400.0f;
            }
            else {
                ofs.z = 400.0f;
            }
        }
        ret = 1;
    }
    else if (absX > 480.00003f) {
        if (diff.z < 0.0f) {
            ofs.z = 400.0f;
            side = 2;
        }
        else {
            ofs.z = -400.0f;
            side = 8;
        }
        if (M724_Fabs(this->w.pos.x) < 480.0) {
            ofs.x = this->w.pos.x;
        }
        else if (this->w.pos.x < 0.0f) {
            ofs.x = -480.0f;
        }
        else {
            ofs.x = 480.0f;
        }
    }
    else {
        if (diff.x < 0.0f) {
            ofs.x = 480.00003f;
            side = 6;
        }
        else {
            ofs.x = -480.00003f;
            side = 4;
        }
        if (M724_Fabs(this->w.pos.z) < 400.0) {
            ofs.z = this->w.pos.z;
        }
        else if (this->w.pos.z < 0.0f) {
            ofs.z = -400.0f;
        }
        else {
            ofs.z = 400.0f;
        }
    }
    this->com.target.x = ofs.x;
    this->com.target.z = ofs.z;
    return ret;
}

static inline void M724_TeamCircle(M724_TEAM *this, HuVecF center, u8 checkF)
{
    HuVecF *p = &center;

    fn_1_C92C(this, p, checkF);
}

/* Help: when crate 2's look-out sees another player who is still in, run round them. */
u8 fn_1_D568(M724_TEAM *this)
{
    s32 i;
    s32 no;
    M724_TEAM *team;

    if (this->com.waitF[2] == 1) {
        return 0;
    }
    for (i = 1; i < 4; i++) {
        no = i - 1;
        team = lbl_1_bss_0.team[no];
        if (no != this->w.teamNo) {
            if (M724_TeamFlyCheck(team) != 1 && (this->com.col2.hit & lbl_1_rodata_8B4[no])) {
                break;
            }
        }
    }
    if (i == 4) {
        return 0;
    }
    if (100.0f * frandf() >= lbl_1_rodata_8FC[this->com.comDif]) {
        this->com.waitF[2] = 1;
        this->com.waitTime[2] = lbl_1_rodata_90C[this->com.comDif];
        return 0;
    }
    {
        HuVecF pos = M724_TeamPos(team);

        M724_TeamCircle(this, pos, 1);
    }
    this->com.action = 3;
    return 1;
}

/* Dodge crate 1 when its look-out sees it. */
u8 fn_1_D9E8(M724_TEAM *this)
{
    if (this->com.busyF) {
        return 0;
    }
    if (this->com.waitF[0] == 1) {
        return 0;
    }
    if (!(this->com.col1.hit & 0x100)) {
        return 0;
    }
    if (100.0f * frandf() >= lbl_1_rodata_8DC[this->com.comDif]) {
        this->com.waitF[0] = 1;
        this->com.waitTime[0] = lbl_1_rodata_90C[this->com.comDif];
        return 0;
    }
    {
        HuVecF pos = M724_BoxPosGet(lbl_1_bss_0.box[0]);

        M724_TeamCircle(this, pos, 1);
    }
    this->com.action = 1;
    return 1;
}

/* Dodge crate 2 when its look-out sees it. */
u8 fn_1_DB44(M724_TEAM *this)
{
    if (this->com.busyF) {
        return 0;
    }
    if (this->com.waitF[1] == 1) {
        return 0;
    }
    if (!(this->com.col2.hit & 0x200)) {
        return 0;
    }
    if (100.0f * frandf() >= lbl_1_rodata_8EC[this->com.comDif]) {
        this->com.waitF[1] = 1;
        this->com.waitTime[1] = lbl_1_rodata_90C[this->com.comDif];
        return 0;
    }
    {
        HuVecF pos = M724_BoxPosGet(lbl_1_bss_0.box[1]);

        M724_TeamCircle(this, pos, 1);
    }
    this->com.action = 2;
    return 1;
}

/* Jump over crate 2 when it is close. */
u8 fn_1_DCA0(M724_TEAM *this)
{
    if (!(this->com.col2.hit & 0x200)) {
        return 0;
    }
    if (100.0f * frandf() >= lbl_1_rodata_8EC[this->com.comDif]) {
        return 0;
    }
    if (!(this->com.modeAttr & 0x10)) {
        this->com.btnDown |= PAD_BUTTON_A;
    }
    else {
        this->com.btn |= PAD_BUTTON_A;
    }
    return 1;
}

void fn_1_DD58(M724_TEAM *this)
{
    memset(&this->com.stkX, 0, 0xC);
    this->com.modeAttr = MgPlayerModeAttrCheck(this->w.mgPlayer, 0x13);
}

void fn_1_DDA4(M724_TEAM *this)
{
    this->w.prevPos.x = this->w.pos.x;
    this->w.prevPos.y = this->w.pos.y;
    this->w.prevPos.z = this->w.pos.z;
    MgActorPosGet(this->w.mgPlayer->actor, &this->w.pos);
    this->com.col1.pos.x = this->w.pos.x;
    this->com.col1.pos.y = this->w.pos.y;
    this->com.col1.pos.z = this->w.pos.z;
    this->com.col2.pos.x = this->w.pos.x;
    this->com.col2.pos.y = this->w.pos.y;
    this->com.col2.pos.z = this->w.pos.z;
}

/* Steers to the target. */
void fn_1_DE24(M724_TEAM *this)
{
    HuVecF diff;

    if (this->com.action != 0) {
        PSVECSubtract(&this->com.target, &this->w.pos, &diff);
        this->com.stkX = 5.6f * diff.x;
        this->com.stkY = 5.6f * -diff.z;
        fn_1_2A68(&this->com.stkX, &this->com.stkY, 56.0f);
        fn_1_DFF0(this);
        if (fn_1_2934(diff.x, diff.z) < 50.0f || this->w.wall.seg != -1) {
            switch (this->com.action) {
                case 1:
                case 2:
                    this->com.wait = 0;
                    break;
                default:
                    this->com.wait = frand() % 120 + 60;
                    break;
            }
            this->com.action = 0;
            this->com.busyF = 0;
        }
    }
}

void fn_1_DF40(M724_TEAM *this)
{
    MgPlayerPadSet(this->w.mgPlayer, (s8)this->com.stkX, (s8)this->com.stkY,
        this->com.btnDown | (HuPadBtnDown[this->w.mgPlayer->padNo] & ~(PAD_BUTTON_A | PAD_BUTTON_B)),
        this->com.btn | (HuPadBtn[this->w.mgPlayer->padNo] & ~(PAD_BUTTON_A | PAD_BUTTON_B)));
}

/* Turns the stick a fifth of the way toward where it should point, so the computer does not
   turn on the spot. */
void fn_1_DFF0(M724_TEAM *this)
{
    HuVecF stk = { 0.0f, 0.0f, 0.0f };
    float angle;
    float target;
    float diff;
    float absDiff;
    float mag;

    stk.x = this->com.stkX;
    stk.z = this->com.stkY;
    angle = this->com.angle;
    target = 57.29578f * M724_Atan2(stk.z, stk.x);
    diff = target - angle;
    absDiff = M724_Fabs(diff);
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
    fn_1_26BC(&angle);
    this->com.angle = angle;
    this->com.stkX = mag * cos(3.141592653589793 * angle / 180.0);
    this->com.stkY = mag * sin(3.141592653589793 * angle / 180.0);
}

/* Static initializer: gravity per frame squared. */
void fn_1_E21C(void)
{
    lbl_1_bss_D0 = (1.0f / 60.0f) * ((1.0f / 60.0f) * lbl_1_data_22C);
}

__declspec(section ".ctors") static void (*const lbl_1_ctors_8)(void) = fn_1_E21C;
