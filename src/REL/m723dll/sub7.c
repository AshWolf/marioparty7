#include "REL/m723dll.h"

/* The water-cannon shots (fn_1_11DCC), the river banks (fn_1_12AB0) and the scenery
   (fn_1_13754) that scroll past while the boat stays still. */

/* What scenery passes, and when. */
const M723_SCENEENTRY lbl_1_rodata_144C[12] = {
    { 1, -10000.0f, 0.0f, 0 },
    { 1, 0.0f, 10000.0f, 1 },
    { 1, 10000.0f, 20000.0f, 2 },
    { 1, 20000.0f, 30000.0f, 3 },
    { 1, 30000.0f, 40000.0f, 0 },
    { 1, 40000.0f, 50000.0f, 1 },
    { 1, 50000.0f, 60000.0f, 2 },
    { 0, 60000.0f, 70000.0f, 0 },
    { 0, 70000.0f, 80000.0f, 1 },
    { 0, 80000.0f, 90000.0f, 4 },
    { 0, 90000.0f, 100000.0f, 0 },
    { 0, 0.0f, 0.0f, 6 },
};

M723_PTMF lbl_1_data_3D0 = { 0, -1, fn_1_12AAC };
M723_PTMF lbl_1_data_3DC = { 0, -1, fn_1_127BC };
M723_PTMF lbl_1_data_3E8 = { 0, -1, fn_1_12AAC };
M723_VTBL lbl_1_data_3F4 = { NULL, NULL, { fn_1_1270C } };
M723_PTMF lbl_1_data_400 = { 0, -1, fn_1_1348C };
M723_PTMF lbl_1_data_40C = { 0, -1, fn_1_135A4 };
M723_PTMF lbl_1_data_418 = { 0, -1, fn_1_13618 };
M723_PTMF lbl_1_data_424 = { 0, -1, fn_1_14458 };
M723_PTMF lbl_1_data_430 = { 0, -1, fn_1_144CC };
M723_VTBL lbl_1_data_43C = { NULL, NULL, { fn_1_14410 } };
M723_VTBL lbl_1_data_448 = { NULL, NULL, { fn_1_13444 } };

/* Set once the splash and the bounce sounds have played this frame. */
u8 lbl_1_bss_100;
u8 lbl_1_bss_101;

static inline void M723_ShotStateSet(M723_SHOT *this, M723_PTMF state)
{
    this->state = state;
}

static inline void M723_BankStateSet(M723_BANK *this, M723_PTMF state)
{
    this->state = state;
}

static inline void M723_SceneStateSet(M723_SCENE *this, M723_PTMF state)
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
    return boat->w.pos;
}

static inline HuVecF M723_BoatRidePos(M723_BOAT *boat)
{
    return boat->w.ridePos;
}

static inline float M723_Fabs(float x)
{
    return fabs(x);
}

static inline void M723_ColObjDtor(M723_COLOBJ *col, s16 del)
{
    if (col) {
        if (del > 0) {
            fn_1_3AE4(col);
        }
    }
}

/* ---- The shots ---- */

void *fn_1_11D80(void *this, s16 del)
{
    if (this) {
        if (del > 0) {
            fn_1_3AE4(this);
        }
    }
    return this;
}

M723_SHOT *fn_1_11DCC(M723_SHOT *this, s16 grpNo, s16 no)
{
    fn_1_3A0(&this->base, 0x67, 0, 0);
    this->base.vtbl = &lbl_1_data_3F4;
    {
        M723_SHOTWORK *w = &this->w;

        memset(&w->col, 0, 4);
    }
    memset(&this->w, 0, sizeof(M723_SHOTWORK));
    this->w.grpNo = (s16)grpNo;
    this->w.no = (s16)no;
    fn_1_11F58(this);
    return this;
}

M723_SHOTWORK *fn_1_11E6C(M723_SHOTWORK *this, s16 del)
{
    if (this) {
        M723_ColObjDtor(&this->col, 0);
        if (del > 0) {
            fn_1_3AE4(this);
        }
    }
    return this;
}

M723_SHOT *fn_1_11EC4(M723_SHOT *this, s16 del)
{
    if (this) {
        this->base.vtbl = &lbl_1_data_3F4;
        Hu3DModelKill(this->w.mdl);
        Hu3DModelKill(this->w.shadowMdl);
        Hu3DModelKill(this->w.splashMdl);
        if (&this->w) {
            M723_ColObjDtor(&this->w.col, 0);
        }
        fn_1_458(&this->base, 0);
        if (del > 0) {
            fn_1_3AE4(this);
        }
    }
    return this;
}

/* Makes the shot's ball, shadow and splash and its collision body. */
void fn_1_11F58(M723_SHOT *this)
{
    u32 group[3] = { 8, 16, 32 };
    s16 mdl;
    s16 splash;

    mdl = Hu3DModelLink(M723_GameMdlGet(lbl_1_bss_0.game, 28));
    Hu3DModelAttrSet(mdl, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdl, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdl, 5);
    this->w.mdl = mdl;
    mdl = Hu3DModelLink(M723_GameMdlGet(lbl_1_bss_0.game, 29));
    Hu3DModelAttrSet(mdl, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdl, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdl, 1);
    this->w.shadowMdl = mdl;
    splash = Hu3DModelLink(M723_GameMdlGet(lbl_1_bss_0.game, 38));
    Hu3DModelAttrSet(splash, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(splash, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(splash, HU3D_MOTATTR_PAUSE);
    Hu3DMotionTimeSet(splash, 0.0f);
    Hu3DModelLayerSet(splash, 3);
    this->w.splashMdl = splash;
    this->w.col.active = FALSE;
    this->w.col.group = group[this->w.grpNo];
    this->w.col.type = 0;
    this->w.col.mask = 0x47;
    this->w.col.hit = 0;
    this->w.col.end.x = 40.0f;
    this->w.col.pos.x = this->w.pos.x;
    this->w.col.pos.y = this->w.pos.y;
    this->w.col.pos.z = this->w.pos.z;
    fn_1_6E64(lbl_1_bss_0.colman, &this->w.col);
    M723_ShotStateSet(this, lbl_1_data_3D0);
}

/* Fires the shot from start so it comes down at target. */
void fn_1_12180(M723_SHOT *this, HuVecF start, HuVecF target)
{
    HuVecF dir;
    HuVecF vel;
    float grav;

    Hu3DModelAttrReset(this->w.mdl, HU3D_ATTR_DISPOFF);
    Hu3DModelPosSetV(this->w.mdl, &start);
    Hu3DModelAttrReset(this->w.shadowMdl, HU3D_ATTR_DISPOFF);
    Hu3DModelPosSet(this->w.shadowMdl, start.x, -1.0f, start.z);
    vel.x = vel.y = vel.z = 0.0f;
    PSVECSubtract(&target, &start, &dir);
    grav = (2.0f * dir.y) / 870.0f;
    vel.x = dir.x / 30.0f;
    vel.z = dir.z / 30.0f;
    vel.y = 30.0f * grav;
    this->w.vel.x = vel.x;
    this->w.vel.y = vel.y;
    this->w.vel.z = vel.z;
    this->w.grav = grav;
    this->w.land.x = target.x;
    this->w.land.y = target.y;
    this->w.land.z = target.z;
    this->w.pos.x = start.x;
    this->w.pos.y = start.y;
    this->w.pos.z = start.z;
    this->w.col.pos.x = start.x;
    this->w.col.pos.y = start.y;
    this->w.col.pos.z = start.z;
    this->w.activeF = TRUE;
    this->w.splashF = FALSE;
    this->w.col.active = TRUE;
    M723_ShotStateSet(this, lbl_1_data_3DC);
}

/* A shot that hits the boat's hull bounces off it. */
void fn_1_12354(M723_SHOT *this)
{
    HuVecF oldPos;
    HuVecF up;
    HuVecF side;
    HuVecF flat;
    HuVecF dir;
    HuVecF boatPos;
    HuVecF tmp;
    HuVecF *tmpP;
    HuVecF vel;
    float speed;
    float signX;
    float signZ;
    volatile float sign;

    if (this->w.col.hit & 0x40) {
        oldPos = this->w.oldPos;
        {
            HuVecF horiz = { 0.0f, 0.0f, 0.0f };

            horiz.x = this->w.vel.x;
            horiz.z = this->w.vel.z;
            speed = PSVECMag(&horiz);
        }
        tmp = M723_BoatRidePos(lbl_1_bss_0.boat);
        tmpP = &tmp;
        boatPos = *tmpP;
        PSVECSubtract(&oldPos, &boatPos, &dir);
        PSVECNormalize(&dir, &up);
        dir.y = 0.0f;
        PSVECNormalize(&dir, &side);
        if (side.z > -0.8f && side.z < 0.8f) {
            signX = M723_Fabs(side.x);
            signZ = M723_Fabs(side.z);
            signX = side.x / signX;
            signZ = side.z / signZ;
            side.x = 0.36f * signX;
            side.z = 0.8f * signZ;
        }
        sign = M723_Fabs(up.y);
        up.y = up.y / sign;
        if (this->w.grav < 2.0f) {
            this->w.grav = 2.0f;
        }
        this->w.pos.x = this->w.oldPos.x;
        this->w.pos.y = this->w.oldPos.y;
        this->w.pos.z = this->w.oldPos.z;
        vel.x = side.x * speed;
        vel.y = this->w.vel.y + 20.0f * (up.y * this->w.grav);
        vel.z = side.z * speed;
        this->w.vel.x = vel.x;
        this->w.vel.y = vel.y;
        this->w.vel.z = vel.z;
        this->w.col.active = FALSE;
        if (!lbl_1_bss_101) {
            fn_1_36E4(0x5A3, this->w.pos, 127, 48.0f, 80.0f, 1);
            lbl_1_bss_101 = TRUE;
        }
    }
}

void fn_1_1270C(M723_SHOT *this)
{
    if (this->w.grpNo == 0 && this->w.no == 0) {
        lbl_1_bss_100 = lbl_1_bss_101 = FALSE;
    }
    if (fn_1_15CD4(&this->state)) {
        ((void (*)(M723_SHOT *))this->state.func)((M723_SHOT *)((u8 *)this + this->state.thisOfs));
    }
    if (this->w.activeF) {
        Hu3DModelPosSetV(this->w.mdl, &this->w.pos);
        Hu3DModelPosSet(this->w.shadowMdl, this->w.pos.x, -15.0f, this->w.pos.z);
    }
}

/* In flight: falls under gravity and splashes down in the water. */
void fn_1_127BC(M723_SHOT *this)
{
    HuVecF pos;
    HuVecF vel;
    HuVecF boatPos;
    HuVecF tmp;
    HuVecF *tmpP;
    HuVecF splashPos;

    pos = this->w.pos;
    vel = this->w.vel;
    PSVECAdd(&pos, &vel, &pos);
    vel.y -= this->w.grav;
    this->w.oldPos.x = this->w.pos.x;
    this->w.oldPos.y = this->w.pos.y;
    this->w.oldPos.z = this->w.pos.z;
    this->w.pos.x = pos.x;
    this->w.pos.y = pos.y;
    this->w.pos.z = pos.z;
    this->w.vel.x = vel.x;
    this->w.vel.y = vel.y;
    this->w.vel.z = vel.z;
    if (this->w.col.active) {
        tmp = M723_BoatPos(lbl_1_bss_0.boat);
        tmpP = &tmp;
        boatPos = *tmpP;
        if (pos.x > 500.0f + boatPos.x) {
            this->w.col.active = FALSE;
        } else {
            this->w.col.pos.x = pos.x;
            this->w.col.pos.y = pos.y;
            this->w.col.pos.z = pos.z;
        }
    }
    if (pos.y < -0.0f && !this->w.splashF) {
        Hu3DModelAttrSet(this->w.shadowMdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(this->w.splashMdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(this->w.splashMdl, HU3D_MOTATTR_PAUSE);
        Hu3DMotionTimeSet(this->w.splashMdl, 0.0f);
        Hu3DModelPosSet(this->w.splashMdl, this->w.pos.x, 0.0f, this->w.pos.z);
        Hu3DModelAttrSet(this->w.mdl, HU3D_ATTR_DISPOFF);
        fn_1_36E4(0x5A4, this->w.pos, 127, 48.0f, 80.0f, 1);
        this->w.splashF = TRUE;
    } else if (this->w.splashF) {
        /* The splash drifts downstream. */
        Hu3DModelPosGet(this->w.splashMdl, &splashPos);
        splashPos.z -= 20.0f;
        Hu3DModelPosSetV(this->w.splashMdl, &splashPos);
    }
    fn_1_12354(this);
    if (this->w.splashF && Hu3DMotionEndCheck(this->w.splashMdl)) {
        Hu3DModelAttrSet(this->w.splashMdl, HU3D_ATTR_DISPOFF);
        this->w.activeF = FALSE;
        M723_ShotStateSet(this, lbl_1_data_3E8);
    }
}

void fn_1_12AAC(M723_SHOT *this)
{
}

/* ---- The river banks ---- */

M723_BANK *fn_1_12AB0(M723_BANK *this, s16 *mdl)
{
    s32 i;

    fn_1_3A0(&this->base, 0x6B, 0, 0);
    this->base.vtbl = &lbl_1_data_448;
    memset(this->mdl, 0, 0x74);
    for (i = 0; i < 2; i++) {
        this->mdl[i] = (s16)mdl[i];
    }
    fn_1_12BF4(this);
    return this;
}

M723_BANK *fn_1_12B54(M723_BANK *this, s16 del)
{
    s32 i;

    if (this) {
        this->base.vtbl = &lbl_1_data_448;
        for (i = 0; i < 8; i++) {
            Hu3DModelKill(this->bankMdl[i]);
            Hu3DModelKill(this->shadowMdl[i]);
        }
        fn_1_458(&this->base, 0);
        if (del > 0) {
            fn_1_3AE4(this);
        }
    }
    return this;
}

void fn_1_12BF4(M723_BANK *this)
{
    M723_BANKSEG *seg;
    s32 i;
    s32 j;
    s16 mdl;

    for (i = 0; i < 8; i++) {
        mdl = Hu3DModelLink(this->mdl[0]);
        Hu3DModelAttrSet(mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdl, HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(mdl, 3);
        this->bankMdl[i] = mdl;
        mdl = Hu3DModelLink(this->mdl[1]);
        Hu3DModelAttrSet(mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdl, HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(mdl, 0);
        this->shadowMdl[i] = mdl;
    }
    seg = this->seg;
    for (j = 0; j < 3; j++, seg++) {
        fn_1_12D74(this, j, -60059.996f + 60059.996f * j);
    }
    this->segNo = j;
    this->speed = -10.0f;
    M723_BankStateSet(this, lbl_1_data_400);
}

/* Places stretch no of the banks at z. */
static inline void M723_BankSegSet(M723_BANK *this, s32 no, float z)
{
    M723_BANKSEG *seg;
    s16 mdl;

    if (no < 0 || no >= 4) {
        return;
    }
    {
        seg = &this->seg[no];
        seg->activeF = TRUE;
        seg->z = z;
        mdl = this->bankMdl[no * 2];
        Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelPosSet(mdl, 0.0f, 0.0f, seg->z);
        seg->mdl[0] = mdl;
        mdl = this->bankMdl[no * 2 + 1];
        if (!this->hideF) {
            Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
        }
        Hu3DModelPosSet(mdl, 0.0f, 0.0f, seg->z);
        Hu3DModelRotSet(mdl, 0.0f, 180.0f, 0.0f);
        seg->mdl[1] = mdl;
        mdl = this->shadowMdl[no * 2];
        Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelPosSet(mdl, 0.0f, 0.0f, seg->z);
        seg->mdl[2] = mdl;
        mdl = this->shadowMdl[no * 2 + 1];
        if (!this->hideF) {
            Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
        }
        Hu3DModelPosSet(mdl, 0.0f, 0.0f, seg->z);
        Hu3DModelRotSet(mdl, 0.0f, 180.0f, 0.0f);
        seg->mdl[3] = mdl;
    }
}

void fn_1_12D74(M723_BANK *this, s32 no, float z)
{
    M723_BankSegSet(this, no, z);
}

/* Scrolls the banks, moving the stretch that left behind to the front. */
void fn_1_12F74(M723_BANK *this)
{
    M723_BANKSEG *seg;
    float speed;
    float z;
    float lastZ;
    s32 no;
    s32 i;
    s32 j;
    s32 k;
    u8 moveF;

    speed = this->speed;
    moveF = FALSE;
    seg = this->seg;
    for (i = 0; i < 4; i++, seg++) {
        if (seg->activeF) {
            z = seg->z + speed;
            if (z >= -90089.99f) {
                for (j = 0; j < 4; j++) {
                    Hu3DModelPosSet(seg->mdl[j], 0.0f, 0.0f, z);
                }
                seg->z = z;
            } else {
                seg->activeF = FALSE;
                for (k = 0; k < 4; k++) {
                    Hu3DModelAttrSet(seg->mdl[k], HU3D_ATTR_DISPOFF);
                }
                moveF = TRUE;
                lastZ = z;
            }
        }
    }
    if (moveF) {
        no = this->segNo;
        M723_BankSegSet(this, no, 90089.99f + (lastZ - -90089.99f));
        no = (no + 1) % 4;
        this->segNo = no;
    }
}

/* Hides the far bank, which the camera looks through at the result. */
static inline void M723_BankHide(M723_BANK *this)
{
    u8 hide[4] = { 0, 1, 0, 1 };
    M723_BANKSEG *seg;
    s32 i;
    s32 j;

    seg = this->seg;
    for (i = 0; i < 4; i++, seg++) {
        if (seg->activeF) {
            for (j = 0; j < 4; j++) {
                if (hide[j]) {
                    Hu3DModelAttrSet(seg->mdl[j], HU3D_ATTR_DISPOFF);
                }
            }
        }
    }
    this->hideF = TRUE;
}

static inline void M723_BankShow(M723_BANK *this)
{
    u8 hide[4] = { 0, 1, 0, 1 };
    M723_BANKSEG *seg;
    s32 i;
    s32 j;

    seg = this->seg;
    for (i = 0; i < 4; i++, seg++) {
        if (seg->activeF) {
            for (j = 0; j < 4; j++) {
                if (hide[j]) {
                    Hu3DModelAttrReset(seg->mdl[j], HU3D_ATTR_DISPOFF);
                }
            }
        }
    }
    this->hideF = FALSE;
}

static inline void M723_BankFlag132AC(M723_BANK *this)
{
    u8 hide[4] = { 0, 1, 0, 1 };
    s32 i;
    s32 j;
    M723_BANKSEG *seg;

    seg = this->seg;
    for (i = 0; i < 4; i++, seg++) {
        if (seg->activeF) {
            for (j = 0; j < 4; j++) {
                if (hide[j]) {
                    Hu3DModelAttrSet(seg->mdl[j], HU3D_ATTR_DISPOFF);
                }
            }
        }
    }
    this->hideF = TRUE;
}

void fn_1_132AC(M723_BANK *this)
{
    M723_BankFlag132AC(this);
}

static inline void M723_BankFlag13378(M723_BANK *this)
{
    u8 hide[4] = { 0, 1, 0, 1 };
    s32 i;
    s32 j;
    M723_BANKSEG *seg;

    seg = this->seg;
    for (i = 0; i < 4; i++, seg++) {
        if (seg->activeF) {
            for (j = 0; j < 4; j++) {
                if (hide[j]) {
                    Hu3DModelAttrReset(seg->mdl[j], HU3D_ATTR_DISPOFF);
                }
            }
        }
    }
    this->hideF = FALSE;
}

void fn_1_13378(M723_BANK *this)
{
    M723_BankFlag13378(this);
}

void fn_1_13444(M723_BANK *this)
{
    if (fn_1_15CD4(&this->state)) {
        ((void (*)(M723_BANK *))this->state.func)((M723_BANK *)((u8 *)this + this->state.thisOfs));
    }
}

void fn_1_1348C(M723_BANK *this)
{
    fn_1_12F74(this);
    if (MgSeqModeGet() == 5) {
        M723_BankHide(this);
        M723_BankStateSet(this, lbl_1_data_40C);
    }
}

void fn_1_135A4(M723_BANK *this)
{
    fn_1_12F74(this);
    if (MgSeqModeGet() != 5) {
        M723_BankStateSet(this, lbl_1_data_418);
    }
}

/* The end: once the result shows, slows the river (when unk1D is 0) and shows both banks. */
void fn_1_13618(M723_BANK *this)
{
    switch (this->mode) {
        case 0:
            if (M723_GameUnk1E(lbl_1_bss_0.game) == 1) {
                if (M723_GameUnk1D(lbl_1_bss_0.game) == 0) {
                    this->speed /= 10.0f;
                }
                M723_BankShow(this);
                this->mode++;
            }
            break;
    }
    fn_1_12F74(this);
}

void fn_1_13750(M723_BANK *this)
{
}

/* ---- The scenery ---- */

M723_SCENE *fn_1_13754(M723_SCENE *this, s16 *mdl)
{
    s32 i;

    fn_1_3A0(&this->base, 0x6A, 0, 0);
    this->base.vtbl = &lbl_1_data_43C;
    memset(this->mdl, 0, 0x418);
    for (i = 0; i < 24; i++) {
        this->mdl[i] = (s16)mdl[i];
    }
    fn_1_13934(this);
    return this;
}

M723_SCENE *fn_1_137F8(M723_SCENE *this, s16 del)
{
    s32 i;
    s32 j;

    if (this) {
        this->base.vtbl = &lbl_1_data_43C;
        for (i = 0; i < 8; i++) {
            for (j = 0; j < 3; j++) {
                Hu3DModelKill(this->link[i][j]);
                if (this->link2[i][j] != -1) {
                    Hu3DModelKill(this->link2[i][j]);
                }
                if (this->link3[i][j] != -1) {
                    Hu3DModelKill(this->link3[i][j]);
                }
            }
            Hu3DModelKill(this->link4[i]);
            Hu3DModelKill(this->link5[i]);
        }
        fn_1_458(&this->base, 0);
        if (del > 0) {
            fn_1_3AE4(this);
        }
    }
    return this;
}

/* Makes eight copies of each kind of scenery and places the first stretch. */
void fn_1_13934(M723_SCENE *this)
{
    s32 layer[3] = { 3, 1, 3 };
    s16 mdlNo[3][3] = { { 0, 1, 8 }, { 2, -1, 9 }, { 4, -1, 10 } };
    const M723_SCENEENTRY *entry;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s16 mdl;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 3; j++) {
            mdl = Hu3DModelLink(this->mdl[mdlNo[0][j]]);
            Hu3DModelAttrSet(mdl, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(mdl, HU3D_MOTATTR_LOOP);
            Hu3DModelLayerSet(mdl, layer[j]);
            this->link[i][j] = mdl;
            if (mdlNo[1][j] != -1) {
                mdl = Hu3DModelLink(this->mdl[mdlNo[1][j]]);
                Hu3DModelAttrSet(mdl, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(mdl, HU3D_MOTATTR_LOOP);
                Hu3DModelLayerSet(mdl, layer[j]);
                this->link2[i][j] = mdl;
            } else {
                this->link2[i][j] = -1;
            }
            if (mdlNo[2][j] != -1) {
                mdl = Hu3DModelLink(this->mdl[mdlNo[2][j]]);
                Hu3DModelAttrSet(mdl, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(mdl, HU3D_MOTATTR_LOOP);
                Hu3DModelLayerSet(mdl, layer[j]);
                this->link3[i][j] = mdl;
            } else {
                this->link3[i][j] = -1;
            }
        }
        mdl = Hu3DModelLink(this->mdl[6]);
        Hu3DModelAttrSet(mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdl, HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(mdl, 3);
        this->link4[i] = mdl;
        mdl = Hu3DModelLink(this->mdl[7]);
        Hu3DModelAttrSet(mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdl, HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(mdl, 3);
        this->link5[i] = mdl;
    }
    for (k = 0; k < 13; k++) {
        mdl = this->mdl[k + 11];
        Hu3DModelAttrSet(mdl, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdl, HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(mdl, 3);
        this->goalMdl[k] = mdl;
    }
    entry = lbl_1_rodata_144C;
    for (n = 0; n < 32; n++, entry++) {
        if (entry->type == 6 || !entry->activeF) {
            break;
        }
        fn_1_13EF8(this, entry->type, entry->start);
    }
    this->entryNo = n;
    this->dist = 90089.99f - lbl_1_rodata_144C[0].start;
    this->speed = -20.0f;
    M723_SceneStateSet(this, lbl_1_data_424);
}

/* Scrolls the scenery and brings in what the timetable says is next. */
void fn_1_13D44(M723_SCENE *this)
{
    M723_SCENEOBJ *obj;
    const M723_SCENEENTRY *entry;
    float speed;
    float dist;
    s32 i;
    s32 j;
    s32 k;
    s16 no;

    speed = this->speed;
    obj = this->obj;
    for (i = 0; i < 32; i++, obj++) {
        if (obj->activeF) {
            obj->z += speed;
            if (obj->z < -15014.999f) {
                for (j = 0; j < 3; j++) {
                    if (obj->mdl[j] != -1) {
                        Hu3DModelAttrSet(obj->mdl[j], HU3D_ATTR_DISPOFF);
                    }
                }
                obj->activeF = FALSE;
            } else {
                obj->pos.z = obj->z;
                for (k = 0; k < 3; k++) {
                    if (obj->mdl[k] != -1) {
                        Hu3DModelPosSetV(obj->mdl[k], &obj->pos);
                    }
                }
            }
        }
    }
    no = this->entryNo;
    entry = &lbl_1_rodata_144C[no];
    dist = this->dist - speed;
    while (entry->type != 6 && dist >= entry->end) {
        fn_1_13EF8(this, entry->type, (60059.996f + entry->end) - dist);
        entry++;
        no++;
    }
    if (dist >= 120119.99f) {
        dist += -120119.99f;
        no = 0;
    }
    this->entryNo = no;
    this->dist = dist;
}

/* Brings in a piece of scenery of the given kind at z. */
void fn_1_13EF8(M723_SCENE *this, s32 type, float z)
{
    M723_SCENEOBJ *obj;
    s16 *linkNo;
    HuVecF pos;
    s32 no;
    s32 i;
    s32 j;
    s32 k;
    s16 mdl;

    no = this->objNo;
    for (i = 0; i < 32; i++) {
        if (!this->obj[no].activeF) {
            break;
        }
        no++;
        no %= 32;
    }
    if (i < 32) {
        obj = &this->obj[no];
        linkNo = this->linkNo;
        obj->activeF = TRUE;
        obj->z = z;
        switch (type) {
            case 0:
                obj->mdl[0] = this->link[linkNo[0]][0];
                obj->mdl[1] = this->link[linkNo[0]][1];
                obj->mdl[2] = this->link[linkNo[0]][2];
                linkNo[0]++;
                linkNo[0] = linkNo[0] % 8;
                obj->pos.x = 13000.0f;
                obj->pos.y = 0.0f;
                obj->pos.z = obj->z;
                break;
            case 1:
                obj->mdl[0] = this->link2[linkNo[1]][0];
                obj->mdl[1] = -1;
                obj->mdl[2] = this->link2[linkNo[0]][2];
                linkNo[1]++;
                linkNo[1] = linkNo[1] % 8;
                obj->pos.x = 20000.0f;
                obj->pos.y = 0.0f;
                obj->pos.z = obj->z;
                break;
            case 2:
                obj->mdl[0] = this->link3[linkNo[2]][0];
                obj->mdl[1] = -1;
                obj->mdl[2] = this->link3[linkNo[0]][2];
                linkNo[2]++;
                linkNo[2] = linkNo[2] % 8;
                obj->pos.x = 30000.0f;
                obj->pos.y = 0.0f;
                obj->pos.z = obj->z;
                break;
            case 3:
                obj->mdl[0] = this->link4[linkNo[3]];
                obj->mdl[1] = -1;
                obj->mdl[2] = -1;
                linkNo[3]++;
                linkNo[3] = linkNo[3] % 8;
                obj->pos.x = 40000.0f;
                obj->pos.y = 0.0f;
                obj->pos.z = obj->z;
                break;
            case 4:
                obj->mdl[0] = this->link5[linkNo[4]];
                obj->mdl[1] = -1;
                obj->mdl[2] = -1;
                linkNo[4]++;
                linkNo[4] = linkNo[4] % 8;
                obj->pos.x = 35000.0f;
                obj->pos.y = 0.0f;
                obj->pos.z = obj->z;
                break;
            case 5:
                /* The goal: its models stay in place rather than scrolling. */
                obj->activeF = FALSE;
                pos.x = 0.0f;
                pos.y = 0.0f;
                pos.z = obj->z;
                for (k = 0; k < 13; k++) {
                    mdl = this->goalMdl[k];
                    Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrSet(mdl, HU3D_MOTATTR_LOOP);
                    if (k == 12) {
                        Hu3DModelAttrSet(mdl, 8);
                    }
                    Hu3DModelPosSetV(mdl, &pos);
                }
                return;
        }
        for (j = 0; j < 3; j++) {
            if (obj->mdl[j] != -1) {
                Hu3DModelAttrReset(obj->mdl[j], HU3D_ATTR_DISPOFF);
                Hu3DModelPosSetV(obj->mdl[j], &obj->pos);
            }
        }
        no++;
        no %= 32;
        this->objNo = no;
    }
}

/* Clears all the scenery. */
static inline void M723_SceneClear(M723_SCENE *this)
{
    M723_SCENEOBJ *obj;
    s32 i;
    s32 j;

    obj = this->obj;
    for (i = 0; i < 32; i++, obj++) {
        if (obj->activeF) {
            for (j = 0; j < 3; j++) {
                if (obj->mdl[j] != -1) {
                    Hu3DModelAttrSet(obj->mdl[j], HU3D_ATTR_DISPOFF);
                }
            }
            obj->activeF = FALSE;
        }
    }
    this->objNo = 0;
}

void fn_1_14364(M723_SCENE *this)
{
    M723_SceneClear(this);
}

void fn_1_14410(M723_SCENE *this)
{
    if (fn_1_15CD4(&this->state)) {
        ((void (*)(M723_SCENE *))this->state.func)((M723_SCENE *)((u8 *)this + this->state.thisOfs));
    }
}

void fn_1_14458(M723_SCENE *this)
{
    fn_1_13D44(this);
    if (MgSeqModeGet() != 5) {
        M723_SceneStateSet(this, lbl_1_data_430);
    }
}

/* The end: once the result shows, stops the river and brings in the goal (when unk1D is 0). */
void fn_1_144CC(M723_SCENE *this)
{
    switch (this->mode) {
        case 0:
            if (M723_GameUnk1E(lbl_1_bss_0.game) == 1) {
                if (M723_GameUnk1D(lbl_1_bss_0.game) == 0) {
                    this->speed = 0.0f;
                    M723_SceneClear(this);
                    fn_1_13EF8(this, 5, 0.0f);
                }
                this->mode++;
            }
            break;
    }
    fn_1_13D44(this);
}
