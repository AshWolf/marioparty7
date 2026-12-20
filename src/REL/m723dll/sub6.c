#include "REL/m723dll.h"

/* The team players' water cannons (fn_1_DA54) and the boat with its three barrels
   (fn_1_ECC0). A cannon fires a shot at its player's aim ball; a shot that hits a
   barrel knocks it off the boat, and the boat sinks once all three are gone. */

/* The cannons' firing sounds, by team player. */
const s32 lbl_1_rodata_12B0[3] = { 0x5A2, 0x5A1, 0x5A0 };
/* How much each barrel starts swinging. */
const float lbl_1_rodata_12BC[3] = { 0.6f, 0.2f, -0.6f };
/* The pool area the boat stays in (y, then z). */
const float lbl_1_rodata_12C8[2] = { 800.0f, 1650.0f };
const float lbl_1_rodata_12D0[2] = { -165.0f, 1750.0f };

extern char lbl_1_data_2C0[];
extern char lbl_1_data_2D1[];
extern char lbl_1_data_2E2[];

/* The barrels' places on the boat model. */
char *lbl_1_data_2F4[3] = { lbl_1_data_2C0, lbl_1_data_2D1, lbl_1_data_2E2 };
M723_PTMF lbl_1_data_300 = { 0, -1, fn_1_E45C };
char lbl_1_data_30C[] = "mg723-null_EF";
char lbl_1_data_31A[] = "null_hou3";
M723_PTMF lbl_1_data_324 = { 0, -1, fn_1_E7A0 };
M723_PTMF lbl_1_data_330 = { 0, -1, fn_1_E9F8 };
M723_PTMF lbl_1_data_33C = { 0, -1, fn_1_10890 };
char lbl_1_data_348[] = "mg723-null_IN2";
M723_PTMF lbl_1_data_358 = { 0, -1, fn_1_10B74 };
char lbl_1_data_364[] = "mg723-null_taru";
M723_PTMF lbl_1_data_374 = { 0, -1, fn_1_11100 };
M723_PTMF lbl_1_data_380 = { 0, -1, fn_1_117A0 };
M723_PTMF lbl_1_data_38C = { 0, -1, fn_1_11404 };
M723_PTMF lbl_1_data_398 = { 0, -1, fn_1_116A8 };
char lbl_1_data_3A4[] = "mg723-null-taru2";
M723_VTBL lbl_1_data_3B8 = { NULL, NULL, { fn_1_102E0 } };
M723_VTBL lbl_1_data_3C4 = { NULL, NULL, { fn_1_E338 } };

/* Set once a cannon's firing sound has played this frame. */
u8 lbl_1_bss_F8;

static inline void M723_SwimStateSet(M723_SWIM *this, M723_PTMF state)
{
    this->state = state;
}

static inline void M723_BoatStateSet(M723_BOAT *this, M723_PTMF state)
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

static inline HuVecF M723_TeamBallPos(M723_TEAM *team)
{
    return team->ballPos;
}

static inline s16 M723_TeamPlayerNo(M723_TEAM *team)
{
    return team->playerNo;
}

static inline s16 M723_SoloPlayerNo(M723_SOLO *solo)
{
    return solo->playerNo;
}

static inline HuVecF M723_ShotPos(M723_SHOT *shot)
{
    return shot->w.pos;
}

static inline HuVecF M723_ShotLand(M723_SHOT *shot)
{
    return shot->w.land;
}

static inline float M723_Atan2(float y, float x)
{
    return atan2(y, x);
}

static inline float M723_Fabs(float x)
{
    return fabs(x);
}

static inline M723_SHOT *M723_ShotNew(s16 grpNo, s16 no)
{
    M723_SHOT *shot = fn_1_3A84(0xB0);

    if (shot) {
        shot = fn_1_11DCC(shot, grpNo, no);
    }
    return shot;
}

M723_SWIM *fn_1_DA54(M723_SWIM *this, s16 grpNo, s16 *mdl, HuVecF *pos)
{
    s32 i;

    fn_1_3A0(&this->base, 0x66, 0, 0);
    this->base.vtbl = &lbl_1_data_3C4;
    memset(this->mdl, 0, 0x6C);
    this->grpNo = (s16)grpNo;
    for (i = 0; i < 3; i++) {
        this->mdl[i] = (s16)mdl[i];
    }
    this->pos.x = pos->x;
    this->pos.y = pos->y;
    this->pos.z = pos->z;
    fn_1_DBC8(this);
    return this;
}

M723_SWIM *fn_1_DB2C(M723_SWIM *this, s16 del)
{
    s32 i;

    if (this) {
        this->base.vtbl = &lbl_1_data_3C4;
        for (i = 0; i < 16; i++) {
            fn_1_11EC4(this->shot[i], 1);
        }
        Hu3DModelKill(this->linkMdl);
        fn_1_458(&this->base, 0);
        if (del > 0) {
            fn_1_3AE4(this);
        }
    }
    return this;
}

/* Sets up the cannon's models and its sixteen shots. */
void fn_1_DBC8(M723_SWIM *this)
{
    s32 i;
    s32 j;
    s16 mdl;
    s16 link;

    for (i = 0; i < 3; i++) {
        Hu3DModelAttrReset(this->mdl[i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(this->mdl[i], HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(this->mdl[i], 3);
        switch (i) {
            case 0:
                Hu3DModelPosSetV(this->mdl[i], &this->pos);
                Hu3DModelShadowMapSet(this->mdl[i]);
                break;
            case 1:
                Hu3DModelPosSetV(this->mdl[i], &this->pos);
            case 2:
                Hu3DModelShadowSet(this->mdl[i]);
                break;
        }
    }
    for (j = 0; j < 16; j++) {
        this->shot[j] = M723_ShotNew(this->grpNo, j);
    }
    mdl = M723_GameMdlGet(lbl_1_bss_0.game, 40);
    link = Hu3DModelLink(mdl);
    Hu3DModelAttrReset(link, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(link, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(link, HU3D_MOTATTR_PAUSE);
    Hu3DMotionTimeSet(link, 0.0f);
    Hu3DModelLayerSet(link, 3);
    this->linkMdl = link;
    this->readyF = TRUE;
    M723_SwimStateSet(this, lbl_1_data_300);
}

/* Turns the cannon toward its player's aim ball. */
static inline void M723_SwimAim(M723_SWIM *this)
{
    HuVecF pos;
    HuVecF ball;
    HuVecF dir;
    HuVecF rot;
    HuVecF tmp;
    HuVecF *tmpP;
    float rotY;
    float rotZ;

    pos = this->pos;
    tmp = M723_TeamBallPos(lbl_1_bss_0.team[this->grpNo]);
    tmpP = &tmp;
    ball = *tmpP;
    PSVECSubtract(&ball, &pos, &dir);
    rotY = -(57.29578f * M723_Atan2(dir.z, dir.x));
    rotZ = 57.29578f * M723_Atan2(dir.y, dir.x);
    rot.x = 0.0f;
    rot.y = rotY;
    rot.z = rotZ + (10.0f * (rotZ - 15.0f)) / 30.0f;
    this->rot.x = rot.x;
    this->rot.y = rot.y;
    this->rot.z = rot.z;
}

void fn_1_DDC4(M723_SWIM *this)
{
    M723_SwimAim(this);
}

/* Fires a shot at target if the cannon is ready and a shot is free. */
u8 fn_1_DFD0(M723_SWIM *this, HuVecF target)
{
    HuVecF pos;
    M723_SHOT *shot;
    s32 no;
    s32 i;

    if (!this->readyF) {
        return 0;
    }
    shot = NULL;
    no = this->shotNo;
    for (i = 0; i < 16; i++) {
        if (!this->shot[no]->w.activeF) {
            shot = this->shot[no];
            break;
        }
        no = (no + 1) % 16;
    }
    no = (no + 1) % 16;
    this->shotNo = no;
    if (shot == NULL) {
        return 0;
    }
    Hu3DModelObjPosGet(this->mdl[2], lbl_1_data_30C, &pos);
    fn_1_12180(shot, pos, target);
    Hu3DMotionTimeSet(this->mdl[2], 0.0f);
    Hu3DModelAttrReset(this->mdl[2], HU3D_MOTATTR_PAUSE);
    Hu3DMotionSpeedSet(this->mdl[2], 1.3333334f);
    Hu3DMotionTimeSet(this->linkMdl, 0.0f);
    Hu3DModelAttrReset(this->linkMdl, HU3D_MOTATTR_PAUSE);
    Hu3DModelPosSetV(this->linkMdl, &pos);
    Hu3DMotionSpeedSet(this->linkMdl, 1.3333334f);
    this->readyF = FALSE;
    omVibrate(M723_TeamPlayerNo(lbl_1_bss_0.team[this->grpNo]), 30, 20, 0);
    if (!lbl_1_bss_F8) {
        fn_1_36E4(lbl_1_rodata_12B0[this->grpNo], pos, 127, 48.0f, 80.0f, 1);
        lbl_1_bss_F8 = TRUE;
    }
    return 1;
}

u8 fn_1_E23C(M723_SWIM *this)
{
    return this->readyF;
}

/* Gets where a shot still in the air will land. */
u8 fn_1_E244(M723_SWIM *this, HuVecF *pos)
{
    HuVecF shotPos;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (this->shot[i]->w.activeF) {
            shotPos = M723_ShotPos(this->shot[i]);
            if (shotPos.x <= 2100.0f) {
                *pos = M723_ShotLand(this->shot[i]);
                return 1;
            }
        }
    }
    return 0;
}

void fn_1_E338(M723_SWIM *this)
{
    Mtx mtx;
    Mtx rotMtx;

    if (this->grpNo == 0) {
        lbl_1_bss_F8 = FALSE;
    }
    if (fn_1_15CD4(&this->state)) {
        ((void (*)(M723_SWIM *))this->state.func)((M723_SWIM *)((u8 *)this + this->state.thisOfs));
    }
    Hu3DModelRotSet(this->mdl[0], 0.0f, this->rot.y, 0.0f);
    Hu3DModelRotSet(this->mdl[1], 0.0f, this->rot.y, 0.0f);
    Hu3DModelObjMtxGet(this->mdl[1], lbl_1_data_31A, mtx);
    PSMTXRotRad(rotMtx, 'Z', 0.017453292f * this->rot.z);
    PSMTXConcat(mtx, rotMtx, mtx);
    Hu3DModelMtxSet(this->mdl[2], &mtx);
    if (Hu3DMotionEndCheck(this->linkMdl) && Hu3DMotionEndCheck(this->mdl[2])) {
        this->readyF = TRUE;
    }
}

/* The intro: colors the cannon for its player. */
void fn_1_E45C(M723_SWIM *this)
{
    HuVecF color[4] = {
        { 1.0f, 0.4f, 0.5f },
        { 0.5f, 0.75f, 1.0f },
        { 0.5f, 1.0f, 0.4f },
        { 1.0f, 0.9f, 0.15f },
    };
    s32 playerNo;
    s32 i;

    switch (MgSeqModeGet()) {
        case 2:
            if (MgSeqFrameNoGet() == 0) {
                playerNo = M723_TeamPlayerNo(lbl_1_bss_0.team[this->grpNo]);
                for (i = 1; i < 3; i++) {
                    fn_1_39B8(this->mdl[i], color[playerNo].x, color[playerNo].y, color[playerNo].z);
                }
            }
            break;
        case 5:
            M723_SwimStateSet(this, lbl_1_data_324);
            break;
    }
    M723_SwimAim(this);
}

/* The game. */
void fn_1_E7A0(M723_SWIM *this)
{
    M723_SwimAim(this);
    if (MgSeqModeGet() == 6) {
        this->mode = 0;
        M723_SwimStateSet(this, lbl_1_data_330);
    }
}

/* The end: points up in triumph, or hides on a loss. */
void fn_1_E9F8(M723_SWIM *this)
{
    s32 i;

    switch (this->mode) {
        case 0:
            if (M723_GameUnk1E(lbl_1_bss_0.game) == 1) {
                if (M723_GameUnk1D(lbl_1_bss_0.game) == 1) {
                    this->rot.x = this->rot.y = this->rot.z = 0.0f;
                    this->rot.z = -15.0f;
                    this->rot.y = -30.0f;
                } else {
                    for (i = 0; i < 3; i++) {
                        Hu3DModelAttrSet(this->mdl[i], HU3D_ATTR_DISPOFF);
                    }
                }
                this->mode++;
            } else {
                M723_SwimAim(this);
            }
            break;
    }
}

/* ---- The boat ---- */

static inline void M723_ColObjCtor(M723_COLOBJ *col)
{
    memset(col, 0, 4);
}

static inline void M723_ColObjDtor(M723_COLOBJ *col, s16 del)
{
    if (col) {
        if (del > 0) {
            fn_1_3AE4(col);
        }
    }
}

static inline void M723_BoatBodyDtor(M723_BOATBODY *body, s16 del)
{
    if (body) {
        M723_ColObjDtor(&body->col, 0);
        if (del > 0) {
            fn_1_3AE4(body);
        }
    }
}

static inline void M723_BoatBodyCtor(M723_BOATBODY *body)
{
    M723_ColObjCtor(&body->col);
}

M723_BOAT *fn_1_ECC0(M723_BOAT *this, s16 *mdl)
{
    s32 i;

    fn_1_3A0(&this->base, 0x65, 0, 0);
    this->base.vtbl = &lbl_1_data_3B8;
    {
        M723_BOATWORK *w = &this->w;

        M723_BoatBodyCtor(&w->body);
        __construct_array(w->spot, fn_1_EEDC, fn_1_EE84, sizeof(M723_BOATSPOT), 3);
    }
    memset(&this->w, 0, sizeof(M723_BOATWORK));
    for (i = 0; i < 10; i++) {
        this->w.mdl[i] = mdl[i];
    }
    fn_1_F048(this);
    return this;
}

M723_BOATWORK *fn_1_ED98(M723_BOATWORK *this, s16 del)
{
    if (this) {
        if (this->spot) {
            __destroy_arr(this->spot, fn_1_EE84, sizeof(M723_BOATSPOT), 3);
        }
        M723_BoatBodyDtor(&this->body, 0);
        if (del > 0) {
            fn_1_3AE4(this);
        }
    }
    return this;
}

M723_BOATSPOT *fn_1_EE20(M723_BOATSPOT *this, s16 del)
{
    if (this) {
        __destroy_arr(this, fn_1_EE84, sizeof(M723_BOATSPOT), 3);
        if (del > 0) {
            fn_1_3AE4(this);
        }
    }
    return this;
}

M723_BOATSPOT *fn_1_EE84(M723_BOATSPOT *this, s16 del)
{
    if (this) {
        M723_ColObjDtor(&this->col, 0);
        if (del > 0) {
            fn_1_3AE4(this);
        }
    }
    return this;
}

M723_BOATSPOT *fn_1_EEDC(M723_BOATSPOT *this)
{
    M723_ColObjCtor(&this->col);
    return this;
}

M723_BOATBODY *fn_1_EF18(M723_BOATBODY *this, s16 del)
{
    if (this) {
        M723_ColObjDtor(&this->col, 0);
        if (del > 0) {
            fn_1_3AE4(this);
        }
    }
    return this;
}

M723_BOAT *fn_1_EF70(M723_BOAT *this, s16 del)
{
    s32 i;

    if (this) {
        this->base.vtbl = &lbl_1_data_3B8;
        for (i = 0; i < 5; i++) {
            Hu3DModelKill(this->w.decor[i].mdl);
        }
        if (&this->w) {
            if (this->w.spot) {
                __destroy_arr(this->w.spot, fn_1_EE84, sizeof(M723_BOATSPOT), 3);
            }
            M723_BoatBodyDtor(&this->w.body, 0);
        }
        fn_1_458(&this->base, 0);
        if (del > 0) {
            fn_1_3AE4(this);
        }
    }
    return this;
}

/* Sets up the boat's models, the wreckage, the hull's body and the three barrels. */
void fn_1_F048(M723_BOAT *this)
{
    s32 group[3] = { 1, 2, 4 };
    HuVecF ofs;
    HuVecF pos;
    float angle;
    s32 i;
    s32 j;
    s32 k;
    s16 mdl;

    for (i = 0; i < 10; i++) {
        switch (i) {
            case 0:
                Hu3DModelAttrReset(this->w.mdl[i], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(this->w.mdl[i], HU3D_MOTATTR_LOOP);
                Hu3DModelShadowSet(this->w.mdl[i]);
                Hu3DModelLayerSet(this->w.mdl[i], 1);
                break;
            case 4:
                Hu3DModelLayerSet(this->w.mdl[i], 1);
                break;
            case 5:
            case 6:
            case 7:
                Hu3DModelAttrSet(this->w.mdl[i], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(this->w.mdl[i], HU3D_MOTATTR_LOOP);
                Hu3DMotionTimeSet(this->w.mdl[i], 0.0f);
                Hu3DModelLayerSet(this->w.mdl[i], 3);
                break;
            case 8:
                Hu3DModelAttrSet(this->w.mdl[i], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(this->w.mdl[i], HU3D_MOTATTR_LOOP);
                Hu3DModelLayerSet(this->w.mdl[i], 1);
                break;
            case 9:
                Hu3DModelAttrSet(this->w.mdl[i], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(this->w.mdl[i], HU3D_MOTATTR_LOOP);
                Hu3DMotionTimeSet(this->w.mdl[i], 0.0f);
                Hu3DModelTPLvlSet(this->w.mdl[i], 0.0f);
                break;
            default:
                Hu3DModelAttrReset(this->w.mdl[i], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(this->w.mdl[i], HU3D_MOTATTR_LOOP);
                Hu3DModelShadowSet(this->w.mdl[i]);
                Hu3DModelLayerSet(this->w.mdl[i], 3);
                break;
        }
    }
    for (j = 0; j < 5; j++) {
        mdl = Hu3DModelLink(this->w.mdl[8]);
        Hu3DModelAttrSet(mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdl, HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(mdl, 1);
        Hu3DMotionTimeSet(mdl, Hu3DMotionMaxTimeGet(mdl) * frandf());
        this->w.decor[j].mdl = mdl;
        ofs.x = -100.0f + 200.0f * frandf();
        ofs.y = 0.0f;
        ofs.z = -100.0f + 200.0f * frandf();
        this->w.decor[j].ofs.x = ofs.x;
        this->w.decor[j].ofs.y = ofs.y;
        this->w.decor[j].ofs.z = ofs.z;
    }
    Hu3DModelPosGet(this->w.mdl[0], &this->w.pos);
    this->w.body.roll = 1.0f;
    this->w.body.rollVel = 0.1f;
    this->w.body.col.active = FALSE;
    this->w.body.col.group = 0x40;
    this->w.body.col.type = 0;
    this->w.body.col.mask = 0;
    this->w.body.col.hit = 0;
    this->w.body.col.end.x = 100.0f;
    this->w.body.col.pos.x = this->w.pos.x;
    this->w.body.col.pos.y = this->w.pos.y;
    this->w.body.col.pos.z = this->w.pos.z;
    fn_1_6E64(lbl_1_bss_0.colman, &this->w.body.col);
    angle = 60.0f;
    for (k = 0; k < 3; k++) {
        this->w.spot[k].activeF = TRUE;
        this->w.spot[k].angle = angle;
        this->w.spot[k].vel = lbl_1_rodata_12BC[k];
        /* The places are read at the end of each pass, so each barrel starts where the
           one before it is (the first from an unset vector); the game sets them again
           every frame. */
        this->w.spot[k].col.pos.x = pos.x;
        this->w.spot[k].col.pos.y = pos.y;
        this->w.spot[k].col.pos.z = pos.z;
        this->w.spot[k].pos.x = pos.x;
        this->w.spot[k].pos.y = pos.y;
        this->w.spot[k].pos.z = pos.z;
        this->w.spot[k].col.active = FALSE;
        this->w.spot[k].col.group = group[k];
        this->w.spot[k].col.type = 0;
        this->w.spot[k].col.mask = 0;
        this->w.spot[k].col.hit = 0;
        this->w.spot[k].col.end.x = 80.0f;
        Hu3DModelObjPosGet(this->w.mdl[k + 1], lbl_1_data_2F4[k], &pos);
        fn_1_6E64(lbl_1_bss_0.colman, &this->w.spot[k].col);
        angle -= 60.0f;
    }
    this->w.spotMax = 80.0f;
    this->w.tiltBase = -15.0f;
    this->w.spotNum = 3;
    M723_BoatStateSet(this, lbl_1_data_33C);
}

/* The solo player's paddling: adds force to the boat, up to a top speed. */
void fn_1_F654(M723_BOAT *this, HuVecF force)
{
    float velY;
    float velZ;
    float mag;

    velY = this->w.velY + force.y;
    velZ = this->w.velZ + force.z;
    mag = M723_Fabs(velY);
    if (mag > 16.0f) {
        velY /= mag;
        velY *= 16.0f;
    }
    mag = M723_Fabs(velZ);
    if (mag > 16.0f) {
        velZ /= mag;
        velZ *= 16.0f;
    }
    this->w.velY = velY;
    this->w.velZ = velZ;
    this->w.body.push = force.y;
}

/* Slows the boat when nobody paddles; with flowF the current pushes it back. */
static inline void M723_BoatDrag(M723_BOAT *this, u8 flowF, float scale)
{
    float velY;
    float velZ;
    float mag;

    if (!(flowF && this->w.body.push > 0.0f)) {
        velY = this->w.velY;
        velZ = this->w.velZ;
        if (flowF) {
            if (this->w.pos.y > lbl_1_rodata_12C8[0]) {
                velY -= 0.5f;
            }
        } else {
            velY -= 0.5f * scale;
        }
        if (flowF) {
            mag = M723_Fabs(velY);
            velY /= mag;
            mag -= 0.1f;
            if (mag <= 0.0f) {
                velY = 0.0f;
            } else {
                velY *= mag;
            }
        }
        mag = M723_Fabs(velZ);
        velZ /= mag;
        mag -= 0.1f * scale;
        if (mag <= 0.0f) {
            velZ = 0.0f;
        } else {
            velZ *= mag;
        }
        this->w.velY = velY;
        this->w.velZ = velZ;
        this->w.body.push = 0.0f;
    }
}

void fn_1_F760(M723_BOAT *this, u8 flowF, float scale)
{
    float velY;
    float velZ;
    float mag;

    if (!(flowF && this->w.body.push > 0.0f)) {
        velY = this->w.velY;
        velZ = this->w.velZ;
        if (flowF) {
            if (this->w.pos.y > lbl_1_rodata_12C8[0]) {
                velY -= 0.5f;
            }
        } else {
            velY -= 0.5f * scale;
        }
        if (flowF) {
            mag = M723_Fabs(velY);
            velY /= mag;
            mag -= 0.1f;
            if (mag <= 0.0f) {
                velY = 0.0f;
            } else {
                velY *= mag;
            }
        }
        mag = M723_Fabs(velZ);
        velZ /= mag;
        mag -= 0.1f * scale;
        if (mag <= 0.0f) {
            velZ = 0.0f;
        } else {
            velZ *= mag;
        }
        this->w.velY = velY;
        this->w.velZ = velZ;
        this->w.body.push = 0.0f;
    }
}


/* Moves the boat, keeping it in the pool. */
static inline void M723_BoatMove(M723_BOAT *this)
{
    this->w.pos.y += this->w.velY;
    if (this->w.pos.y < lbl_1_rodata_12C8[0]) {
        this->w.pos.y = lbl_1_rodata_12C8[0];
        this->w.velY = 0.0f;
    } else if (this->w.pos.y > lbl_1_rodata_12C8[1]) {
        this->w.pos.y = lbl_1_rodata_12C8[1];
        this->w.velY = 0.0f;
    }
    this->w.pos.z += this->w.velZ;
    if (this->w.pos.z < lbl_1_rodata_12D0[0]) {
        this->w.pos.z = lbl_1_rodata_12D0[0];
    } else if (this->w.pos.z > lbl_1_rodata_12D0[1]) {
        this->w.pos.z = lbl_1_rodata_12D0[1];
    }
}

void fn_1_F914(M723_BOAT *this)
{
    M723_BoatMove(this);
}

/* Slows the barrels' swing. */
static inline void M723_BoatSpotSlow(M723_BOAT *this)
{
    float vel;
    float mag;
    s32 i;

    for (i = 0; i < 3; i++) {
        if (this->w.spot[i].activeF) {
            vel = this->w.spot[i].vel;
            mag = M723_Fabs(vel);
            vel /= mag;
            mag -= 1e-05f;
            if (mag < 0.0f) {
                vel = 0.0f;
            } else {
                vel *= mag;
            }
            this->w.spot[i].vel = vel;
        }
    }
}

void fn_1_FA00(M723_BOAT *this)
{
    M723_BoatSpotSlow(this);
}

/* Rocks the boat back and forth until the result. */
static inline void M723_BoatRoll(M723_BOAT *this)
{
    float roll;

    if (M723_GameUnk1E(lbl_1_bss_0.game) == 1) {
        this->w.body.roll = 0.0f;
    } else {
        roll = this->w.body.roll;
        if (roll < -90.0f) {
            roll = -90.0f;
        } else if (roll > 90.0f) {
            roll = 90.0f;
        }
        roll = (0.05f * -roll) / 90.0f;
        roll += this->w.body.rollVel;
        this->w.body.roll += roll;
        this->w.body.rollVel = roll;
    }
}

void fn_1_FADC(M723_BOAT *this)
{
    M723_BoatRoll(this);
}

/* Barrels that swing into each other bounce apart. */
void fn_1_FBC8(M723_BOAT *this)
{
    u32 checked[3] = { 0, 0, 0 };
    u32 hit;
    s32 i;
    s32 no;
    s32 other;
    s32 n;
    float diff;
    float mag;
    float vel;

    hit = 0;
    for (i = 0; i < 3; i++) {
        if (!this->w.spot[i].activeF) {
            continue;
        }
        other = i;
        no = other;
        for (n = 0; n < 2 && !(hit & (1 << no)); n++) {
            other = (other + 1) % 3;
            if (!this->w.spot[other].activeF) {
                continue;
            }
            if ((1 << other) & checked[no]) {
                continue;
            }
            diff = this->w.spot[no].angle - this->w.spot[other].angle;
            mag = M723_Fabs(diff);
            if (mag < 60.0f) {
                diff /= mag;
                if (!(hit & (1 << no))) {
                    vel = M723_Fabs(this->w.spot[other].vel2);
                    vel *= diff;
                    this->w.spot[no].vel = vel;
                    this->w.spot[no].angle = this->w.spot[no].oldAngle;
                }
                if (!(hit & (1 << other))) {
                    vel = M723_Fabs(this->w.spot[no].vel2);
                    vel *= -diff;
                    this->w.spot[other].vel = vel;
                    this->w.spot[other].angle = this->w.spot[other].oldAngle;
                }
                hit |= 1 << no;
                hit |= 1 << other;
            }
            checked[other] |= 1 << no;
        }
    }
}

/* Swings the barrels with the boat's speed and counts those left. */
void fn_1_FEBC(M723_BOAT *this)
{
    float accel;
    float max;
    float angle;
    float vel;
    s32 num;
    s32 i;

    this->w.tilt = (20.0f * -this->w.velZ) / 16.0f;
    accel = 0.0015f * (-this->w.velZ / 16.0f);
    max = this->w.spotMax;
    num = 0;
    for (i = 0; i < 3; i++) {
        if (this->w.spot[i].activeF) {
            this->w.spot[i].oldAngle = this->w.spot[i].angle;
            angle = this->w.spot[i].angle;
            if (angle < -90.0f) {
                angle = -90.0f;
            } else if (angle > 90.0f) {
                angle = 90.0f;
            }
            vel = (0.005f * -angle) / 90.0f + accel;
            vel += this->w.spot[i].vel;
            angle += vel;
            if (angle < -max) {
                angle = -max;
            } else if (angle > max) {
                angle = max;
            }
            this->w.spot[i].angle = angle;
            this->w.spot[i].vel2 = vel;
            this->w.spot[i].vel = vel;
            num++;
        }
    }
    this->w.spotNum = num;
    fn_1_FBC8(this);
}

/* Knocks off the barrels that shots hit. */
static inline void M723_BoatHitCheck(M723_BOAT *this)
{
    HuVecF pos;
    s32 i;
    u8 hitF;

    hitF = FALSE;
    for (i = 0; i < 3; i++) {
        if (this->w.spot[i].col.hit & 0x38) {
            this->w.spot[i].activeF = FALSE;
            this->w.spot[i].col.active = FALSE;
            Hu3DModelObjPosGet(this->w.mdl[i + 1], lbl_1_data_2F4[i], &pos);
            Hu3DModelAttrSet(this->w.mdl[i + 1], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(this->w.mdl[i + 5], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(this->w.mdl[i + 5], HU3D_MOTATTR_PAUSE);
            Hu3DModelPosSetV(this->w.mdl[i + 5], &pos);
            Hu3DModelRotSet(this->w.mdl[i + 5], this->w.spot[i].angle + (this->w.tilt + this->w.tiltBase), 0.0f, 0.0f);
            if (!hitF) {
                omVibrate(M723_SoloPlayerNo(lbl_1_bss_0.solo), 15, 20, 0);
                fn_1_36E4(0x5A5, pos, 127, 48.0f, 80.0f, 1);
                hitF = TRUE;
            }
        }
    }
    if ((this->w.body.col.hit & 0x38) && !hitF) {
        omVibrate(M723_SoloPlayerNo(lbl_1_bss_0.solo), 15, 7, 3);
    }
}

void fn_1_100B0(M723_BOAT *this)
{
    M723_BoatHitCheck(this);
}

void fn_1_102E0(M723_BOAT *this)
{
    HuVecF pos;
    HuVecF spotPos;
    HuVecF *colPos;
    float tilt;
    float x;
    s32 frame;
    s32 i;
    s32 j;

    if (fn_1_15CD4(&this->state)) {
        ((void (*)(M723_BOAT *))this->state.func)((M723_BOAT *)((u8 *)this + this->state.thisOfs));
    }
    M723_BoatRoll(this);
    fn_1_FEBC(this);
    for (i = 0; i < 10; i++) {
        switch (i) {
            case 4:
                /* The finish line comes in from the side during the intro. */
                if (MgSeqModeGet() == 2) {
                    frame = MgSeqFrameNoGet();
                    if (frame < 274) {
                        Hu3DModelPosSet(this->w.mdl[i], 200.0f + this->w.pos.x, -30.0f, this->w.pos.z);
                    } else if (frame < 414) {
                        frame -= 274;
                        x = fn_1_1D90(200.0f, (2000.0f * this->w.pos.y) / 2000.0f, frame, 140);
                        Hu3DModelPosSet(this->w.mdl[i], this->w.pos.x + x, -30.0f, this->w.pos.z);
                    } else {
                        Hu3DModelPosSet(this->w.mdl[i], this->w.pos.x + (2000.0f * this->w.pos.y) / 2000.0f, -30.0f, this->w.pos.z);
                    }
                } else {
                    Hu3DModelPosSet(this->w.mdl[i], this->w.pos.x + (2000.0f * this->w.pos.y) / 2000.0f, -30.0f, this->w.pos.z);
                }
                break;
            case 5:
            case 6:
            case 7:
            case 9:
                break;
            default:
                Hu3DModelPosSetV(this->w.mdl[i], &this->w.pos);
                break;
        }
    }
    if (MgSeqModeGet() != 8) {
        Hu3DModelObjPosGet(this->w.mdl[0], lbl_1_data_348, &pos);
        this->w.body.col.pos.x = pos.x;
        this->w.body.col.pos.y = pos.y;
        this->w.body.col.pos.z = pos.z;
        this->w.ridePos.x = pos.x;
        this->w.ridePos.y = pos.y;
        this->w.ridePos.z = pos.z;
    } else {
        this->w.ridePos.x = this->w.pos.x;
        this->w.ridePos.y = this->w.pos.y;
        this->w.ridePos.z = this->w.pos.z;
    }
    Hu3DModelRotSet(this->w.mdl[0], this->w.body.roll, 0.0f, 0.0f);
    tilt = this->w.tilt + this->w.tiltBase;
    for (j = 0; j < 3; j++) {
        if (this->w.spot[j].activeF) {
            Hu3DModelRotSet(this->w.mdl[j + 1], tilt + this->w.spot[j].angle, 0.0f, 0.0f);
            Hu3DModelObjPosGet(this->w.mdl[j + 1], lbl_1_data_2F4[j], &spotPos);
            this->w.spot[j].col.pos.x = spotPos.x;
            this->w.spot[j].col.pos.y = spotPos.y;
            this->w.spot[j].col.pos.z = spotPos.z;
            colPos = &this->w.spot[j].col.pos;
            this->w.spot[j].pos.x = colPos->x;
            this->w.spot[j].pos.y = colPos->y;
            this->w.spot[j].pos.z = colPos->z;
        }
    }
    M723_BoatSpotSlow(this);
}

/* The intro: the boat is lowered from the crane, then slides out to the middle. */
void fn_1_10890(M723_BOAT *this)
{
    HuVecF pos;
    HuVecF now;
    s32 i;
    s16 mdl;

    switch (MgSeqModeGet()) {
        case 2:
            switch (this->w.mode) {
                case 0:
                    mdl = this->w.mdl[9];
                    Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(mdl, HU3D_MOTATTR_LOOP);
                    Hu3DMotionTimeSet(mdl, 0.0f);
                    Hu3DModelAttrReset(mdl, HU3D_MOTATTR_PAUSE);
                    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
                    this->w.mode++;
                    break;
                case 1:
                    mdl = this->w.mdl[9];
                    Hu3DModelObjPosGet(mdl, lbl_1_data_364, &pos);
                    this->w.pos.x = pos.x;
                    this->w.pos.y = pos.y;
                    this->w.pos.z = pos.z;
                    if (Hu3DMotionEndCheck(mdl) == 1) {
                        this->w.start.x = pos.x;
                        this->w.start.y = pos.y;
                        this->w.start.z = pos.z;
                        pos.x = 2000.0f;
                        pos.y = (lbl_1_rodata_12C8[0] + lbl_1_rodata_12C8[1]) * 0.5f;
                        pos.z = (lbl_1_rodata_12D0[0] + lbl_1_rodata_12D0[1]) * 0.5f;
                        this->w.goal.x = pos.x;
                        this->w.goal.y = pos.y;
                        this->w.goal.z = pos.z;
                        Hu3DModelLayerSet(this->w.mdl[0], 3);
                        this->w.mode++;
                    }
                    break;
                case 2:
                    this->w.time++;
                    now = fn_1_242C(this->w.start, this->w.goal, this->w.time, 60);
                    this->w.pos.x = now.x;
                    this->w.pos.y = now.y;
                    this->w.pos.z = now.z;
                    if (this->w.time >= 60) {
                        this->w.mode++;
                    }
                    break;
            }
            break;
        case 5:
            this->w.body.col.active = TRUE;
            for (i = 0; i < 3; i++) {
                this->w.spot[i].col.active = TRUE;
            }
            M723_BoatStateSet(this, lbl_1_data_358);
            break;
    }
}

/* The game: the boat drifts and the barrels can be hit. */
void fn_1_10B74(M723_BOAT *this)
{
    M723_BoatMove(this);
    M723_BoatDrag(this, TRUE, 1.0f);
    M723_BoatHitCheck(this);
    if (MgSeqModeGet() != 5) {
        this->w.mode = 0;
        if (this->w.spotNum == 0) {
            if (this->w.velY > 0.0f) {
                this->w.velY = 0.0f;
            }
            M723_BoatStateSet(this, lbl_1_data_374);
        } else {
            M723_BoatStateSet(this, lbl_1_data_380);
        }
    }
}

/* Lost: the boat drifts back to the near end and over the falls. */
void fn_1_11100(M723_BOAT *this)
{
    HuVecF pos;
    float velY;
    float velZ;
    float mag;
    s16 mdl;

    this->w.pos.y += this->w.velY;
    this->w.pos.z += this->w.velZ;
    velY = this->w.velY;
    velZ = this->w.velZ;
    velY -= 1.0f;
    mag = M723_Fabs(velZ);
    velZ /= mag;
    mag -= 0.2f;
    if (mag <= 0.0f) {
        velZ = 0.0f;
    } else {
        velZ *= mag;
    }
    this->w.velY = velY;
    this->w.velZ = velZ;
    this->w.body.push = 0.0f;
    if (this->w.pos.y < 300.0f) {
        mdl = M723_GameMdlGet(lbl_1_bss_0.game, 39);
        pos = this->w.pos;
        Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(mdl, HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(mdl, 0.0f);
        Hu3DModelAttrReset(mdl, HU3D_MOTATTR_PAUSE);
        Hu3DModelPosSet(mdl, this->w.pos.x - 200.0f, 0.0f, this->w.pos.z);
        this->w.sinkMdl = mdl;
        omVibrate(M723_SoloPlayerNo(lbl_1_bss_0.solo), 30, 20, 0);
        pos.y -= 300.0f;
        fn_1_36E4(0x5A7, pos, 127, 48.0f, 80.0f, 1);
        M723_BoatStateSet(this, lbl_1_data_38C);
    }
}

/* Lost: going over the falls. */
void fn_1_11404(M723_BOAT *this)
{
    float velY;
    float velZ;
    float mag;

    if (this->w.pos.y < 300.0f) {
        this->w.velY += 0.5f;
    } else {
        this->w.velY -= 0.5f;
    }
    this->w.pos.y += this->w.velY;
    this->w.pos.z -= 20.0f;
    velY = this->w.velY;
    velZ = this->w.velZ;
    velY -= 5.0f;
    mag = M723_Fabs(velZ);
    velZ /= mag;
    mag -= 1.0f;
    if (mag <= 0.0f) {
        velZ = 0.0f;
    } else {
        velZ *= mag;
    }
    this->w.velY = velY;
    this->w.velZ = velZ;
    this->w.body.push = 0.0f;
    Hu3DModelPosSet(this->w.sinkMdl, this->w.pos.x - 200.0f, 0.0f, this->w.pos.z);
    if (MgSeqModeGet() == 8) {
        this->w.pos.x = 1000.0f;
        this->w.pos.y = 40.0f;
        this->w.pos.z = 2000.0f;
        this->w.velY = -2.5f;
        Hu3DModelAttrSet(this->w.mdl[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(this->w.mdl[4], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(this->w.mdl[8], HU3D_ATTR_DISPOFF);
        M723_BoatStateSet(this, lbl_1_data_398);
    }
}

/* Lost: the wreckage floats away. */
void fn_1_116A8(M723_BOAT *this)
{
    HuVecF pos;
    s32 i;

    if (this->w.pos.y < 40.0f) {
        this->w.velY += 0.5f;
    } else {
        this->w.velY -= 0.5f;
    }
    this->w.pos.y += this->w.velY;
    this->w.pos.z -= 20.0f;
    for (i = 0; i < 5; i++) {
        PSVECAdd(&this->w.pos, &this->w.decor[i].ofs, &pos);
        Hu3DModelPosSetV(this->w.decor[i].mdl, &pos);
        Hu3DModelAttrReset(this->w.decor[i].mdl, HU3D_ATTR_DISPOFF);
    }
}

/* Won: the boat comes to rest at the dock with the barrels left standing. */
void fn_1_117A0(M723_BOAT *this)
{
    HuVecF pos;
    float ofs;
    float angle;
    s32 i;
    s32 j;
    s16 mdl;

    switch (this->w.mode) {
        case 0:
            if (M723_GameUnk1E(lbl_1_bss_0.game) == 1) {
                mdl = M723_GameMdlGet(lbl_1_bss_0.game, 51);
                Hu3DModelObjPosGet(mdl, lbl_1_data_3A4, &pos);
                Hu3DModelAttrSet(this->w.mdl[0], HU3D_MOTATTR_PAUSE);
                Hu3DModelShadowSet(this->w.mdl[0]);
                this->w.tilt = 0.0f;
                this->w.tiltBase = 0.0f;
                ofs = 30.0f * (3 - this->w.spotNum);
                angle = 60.0f - ofs;
                for (i = 0, j = 0; i < 3; i++) {
                    if (this->w.spot[i].activeF) {
                        this->w.spot[i].angle = angle;
                        this->w.spot[i].vel = this->w.spotNum * (0.2f * lbl_1_rodata_12BC[j]);
                        Hu3DModelShadowSet(this->w.mdl[i + 1]);
                        angle -= 60.0f;
                        j++;
                    }
                }
                this->w.pos.x = pos.x;
                this->w.pos.y = pos.y;
                this->w.pos.z = pos.z;
                this->w.mode++;
            } else {
                this->w.velY *= 0.95f;
                this->w.velZ *= 0.95f;
                M723_BoatMove(this);
            }
            break;
    }
}

void fn_1_11AD4(M723_BOAT *this)
{
    M723_BoatMove(this);
    M723_BoatDrag(this, TRUE, 20.0f);
}
