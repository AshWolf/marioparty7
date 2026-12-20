#include "REL/m724dll.h"

/* The two crates that slide around the room. Players push them into each other and into
   the walls; each bump makes a spark and a sound. */

M724_PTMF lbl_1_data_2C8 = { 0, -1, fn_1_EB7C };
M724_PTMF lbl_1_data_2D4 = { 0, -1, fn_1_ED6C };
M724_PTMF lbl_1_data_2E0 = { 0, -1, fn_1_EDE8 };
M724_PTMF lbl_1_data_2EC = { 0, -1, fn_1_100B8 };
M724_PTMF lbl_1_data_2F8 = { 0, -1, fn_1_10308 };
M724_PTMF lbl_1_data_304 = { 0, -1, fn_1_103E8 };
M724_VTBL lbl_1_data_310 = { NULL, NULL, { fn_1_FF24 } };
M724_VTBL lbl_1_data_31C = { NULL, NULL, { fn_1_E9D8 } };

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

static inline void M724_BoxWorkCtor(M724_BOXWORK *w)
{
    M724_ColObjCtor(&w->col);
}

static inline void M724_BoxWorkDtor(M724_BOXWORK *w, s16 del)
{
    if (w) {
        M724_ColObjDtor(&w->col, 0);
        if (del > 0) {
            fn_1_3CBC(w);
        }
    }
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

static inline void M724_BoxStateSet(M724_BOX *this, M724_PTMF state)
{
    this->state = state;
}

static inline float M724_Fabs(float x)
{
    return fabs(x);
}

static inline s32 M724_BoxWallF(M724_BOX *box)
{
    u8 wallF = (box->w.wall.seg != -1) ? 1 : 0;

    return wallF;
}

static inline u8 M724_BoxPushF(M724_BOX *box)
{
    return box->w.pushF;
}

static inline HuVecF M724_BoxPos(M724_BOX *box)
{
    return box->w.pos;
}

static inline HuVecF M724_BoxVel(M724_BOX *box)
{
    return box->w.vel;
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

static inline u8 M724_TeamUnk66(M724_TEAM *team)
{
    return team->w.wallHitF;
}

static inline HuVecF M724_TeamPos(M724_TEAM *team)
{
    return team->w.pos;
}

/* The colobj destructor, kept as a function. */
M724_COLOBJ *fn_1_E258(M724_COLOBJ *this, s16 del)
{
    if (this && del > 0) {
        fn_1_3CBC(this);
    }
    return this;
}

/* Crate 1. */
M724_BOX *fn_1_E2A4(M724_BOX *this, s16 *mdl, HuVecF *pos)
{
    s32 i;

    fn_1_36C(&this->base, 0x67, 0, 0);
    this->base.vtbl = &lbl_1_data_31C;
    M724_BoxWorkCtor(&this->w);
    memset(&this->w, 0, sizeof(M724_BOXWORK));
    for (i = 0; i < 1; i++) {
        this->w.srcMdl[i] = mdl[i];
    }
    this->w.pos.x = pos->x;
    this->w.pos.y = pos->y;
    this->w.pos.z = pos->z;
    fn_1_E450(this);
    return this;
}

/* The crate work destructor, kept as a function. */
M724_BOXWORK *fn_1_E36C(M724_BOXWORK *this, s16 del)
{
    if (this) {
        M724_ColObjDtor(&this->col, 0);
        if (del > 0) {
            fn_1_3CBC(this);
        }
    }
    return this;
}

M724_BOX *fn_1_E3C4(M724_BOX *this, s16 del)
{
    if (this) {
        this->base.vtbl = &lbl_1_data_31C;
        MgPlayerColDisable(this->w.actor);
        Hu3DModelKill(this->w.mdlId);
        M724_BoxWorkDtor(&this->w, 0);
        fn_1_424(&this->base, 0);
        if (del > 0) {
            fn_1_3CBC(this);
        }
    }
    return this;
}

void fn_1_E450(M724_BOX *this)
{
    MGACTOR_PARAM param;

    this->w.mdlId = Hu3DModelLink(this->w.srcMdl[0]);
    Hu3DModelAttrReset(this->w.mdlId, 1);
    Hu3DModelAttrSet(this->w.mdlId, 0x40000001);
    Hu3DModelShadowSet(this->w.mdlId);
    param.height = 250.0f;
    param.radius = 150.0f;
    param.param = 4;
    param.type = 5;
    param.narrowHook = fn_1_E65C;
    param.correctHook = NULL;
    param.correctHookParam = 0;
    param.attr = 0;
    this->w.actor = MgActorCreate(&param, this->w.mdlId);
    MgActorPosSet(this->w.actor, &this->w.pos);
    MgActorGravitySet(this->w.actor, 1000.0f);
    this->w.col.active = 1;
    this->w.col.group = 0x100;
    this->w.col.type = 2;
    this->w.col.mask = 0;
    this->w.col.hit = 0;
    this->w.col.end.x = 150.0f;
    this->w.col.pos.x = this->w.pos.x;
    this->w.col.pos.y = this->w.pos.y;
    this->w.col.pos.z = this->w.pos.z;
    M724_ColmanAdd(&this->w.col);
    this->w.wall.radius = 100.0f;
    this->w.wall.active = 0;
    this->w.wall.seg = this->w.wall.prevSeg = -1;
    this->w.wall.pos = &this->w.pos;
    M724_WallAdd(&this->w.wall);
    this->w.seId = -1;
    M724_BoxStateSet(this, lbl_1_data_2C8);
}

/* Collision hook of crate 1: crate 2 pushes it out, players mark which one touched it. */
int fn_1_E65C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    HuVecF dir;
    HuVecF norm;
    HuVecF pos;
    float ofs;
    s32 i;
    s32 no;

    if (b->type == 6) {
        if (M724_BoxWallF(lbl_1_bss_0.box[1]) == 1 || M724_BoxPushF(lbl_1_bss_0.box[1]) == 1) {
            PSVECSubtract(&a->point, &b->point, &dir);
            dir.y = 0.0f;
            PSVECNormalize(&dir, &norm);
            ofs = 240.0f - PSVECMag(&dir);
            a->normPos.x = norm.x * ofs;
            a->normPos.z = norm.z * ofs;
            PSVECAdd(&a->point, &a->normPos, &pos);
            pos.y = 0.0f;
            {
                HuVecF p = pos;

                lbl_1_bss_0.box[0]->w.pos.x = p.x;
                lbl_1_bss_0.box[0]->w.pos.y = p.y;
                lbl_1_bss_0.box[0]->w.pos.z = p.z;
            }
            lbl_1_bss_0.box[0]->w.pushF = 1;
        }
        lbl_1_bss_0.box[0]->w.hitBits |= 0x200;
        return 1;
    }
    if (b->type == 0) {
        no = 0;
        for (i = 0; i < 3; i++) {
            if (b->paramB == M724_TeamPlayerNoGet(lbl_1_bss_0.team[i])) {
                break;
            }
        }
        no = i;
        if (M724_TeamWallF(lbl_1_bss_0.team[no]) == 1 || M724_TeamUnk66(lbl_1_bss_0.team[no]) == 1) {
            u16 bits[3] = { 2, 4, 8 };
            u16 bit = bits[no];

            lbl_1_bss_0.box[0]->w.hitBits |= bit;
            a->normPos.x = 0.0f;
            a->normPos.z = 0.0f;
        }
    }
    return 0;
}

void fn_1_E944(M724_BOX *this, HuVecF *add)
{
    HuVecF dir;

    PSVECAdd(&this->w.vel, add, &this->w.vel);
    if (PSVECMag(&this->w.vel) > 4.0f) {
        fn_1_250C(&this->w.vel, &dir);
        this->w.vel.x = 4.0f * dir.x;
        this->w.vel.z = 4.0f * dir.z;
    }
}

void fn_1_E9D8(M724_BOX *this)
{
    HuVecF rot;

    if (fn_1_10ED0(&this->state)) {
        ((void (*)(M724_BOX *))this->state.func)((M724_BOX *)((u8 *)this + this->state.thisOfs));
    }
    this->w.prevPushF = this->w.pushF;
    this->w.pushF = 0;
    this->w.hitBits = 0;
    PSVECAdd(&this->w.pos, &this->w.vel, &this->w.pos);
    MgActorPosSet(this->w.actor, &this->w.pos);
    this->w.col.pos.x = this->w.pos.x;
    this->w.col.pos.y = this->w.pos.y;
    this->w.col.pos.z = this->w.pos.z;
    Hu3DModelRotGet(this->w.mdlId, &rot);
    rot.x = 5.0f * this->w.vel.z * 0.25f;
    rot.y = rot.y;
    rot.z = -5.0f * this->w.vel.x * 0.25f;
    Hu3DModelRotSetV(this->w.mdlId, &rot);
    PSVECScale(&this->w.vel, &this->w.vel, 0.995f);
    if (this->w.seId != -1) {
        fn_1_3698(this->w.seId, this->w.pos, -1436.0f, -496.0f, 104.0f, 127.0f, 48.0f, 80.0f, 1);
    }
}

/* Crate 1 slides in during the intro, then waits for the game. */
void fn_1_EB7C(M724_BOX *this)
{
    s32 frame = MgSeqFrameNoGet();

    switch ((s32)MgSeqModeGet()) {
        case 2:
            switch (this->w.mode) {
                case 0:
                    if (frame >= 270) {
                        this->w.seId = HuAudFXPlay(0x5AB);
                        this->w.mode++;
                    }
                    break;
                case 1:
                    frame -= 270;
                    this->w.pos.z = fn_1_1980(-2000.0f, -370.0f, frame, 90);
                    if (frame >= 90) {
                        this->w.mode++;
                    }
                    break;
                case 2:
                    frame -= 360;
                    {
                        HuVecF path[2] = { { -200.0f, 0.0f, -150.0f }, { 0.0f, 0.0f, -370.0f } };
                        HuVecF pos = fn_1_1B9C(path[1], path[0], frame, 60);

                        this->w.pos.x = pos.x;
                        this->w.pos.y = pos.y;
                        this->w.pos.z = pos.z;
                    }
                    if (frame >= 60) {
                        this->w.mode++;
                    }
                    break;
            }
            break;
        case 5:
            this->w.wall.active = 1;
            M724_BoxStateSet(this, lbl_1_data_2D4);
            break;
    }
}

void fn_1_ED6C(M724_BOX *this)
{
    fn_1_EE54(this);
    fn_1_F3FC(this);
    if (MgSeqModeGet() != 5) {
        M724_BoxStateSet(this, lbl_1_data_2E0);
    }
}

void fn_1_EDE8(M724_BOX *this)
{
    this->w.vel.x *= 0.9f;
    this->w.vel.z *= 0.9f;
    fn_1_EE54(this);
    fn_1_F3FC(this);
}

void fn_1_EE50(M724_BOX *this) { }

/* Which way the crate bounces off the flat walls, where the spark goes and its angle. */
const float lbl_1_rodata_B00[4][2] = { { 1.0f, 0.0f }, { 0.0f, -1.0f }, { -1.0f, 0.0f }, { 0.0f, 1.0f } };
const float lbl_1_rodata_B20[4][2] = { { -1.0f, 0.0f }, { 0.0f, 0.7f }, { 1.0f, 0.0f }, { 0.0f, -0.7f } };
const float lbl_1_rodata_B40[4] = { 90.0f, 180.0f, 270.0f, 0.0f };

/* Bounces the crate off the wall it just touched. */
void fn_1_EE54(M724_BOX *this)
{
    s32 no;
    float speed;
    HuVecF tmp;
    HuVecF norm;
    HuVecF back;
    HuVecF dir;
    HuVecF ofs;
    HuVecF effPos;
    HuVecF effRot;

    if (this->w.wall.seg != -1 && this->w.wall.seg != this->w.wall.prevSeg) {
        switch (this->w.wall.seg) {
            case 4:
            case 5:
            case 6:
            case 7:
                no = this->w.wall.seg - 4;
                if (0.0f != lbl_1_rodata_B00[no][0]) {
                    this->w.vel.x = lbl_1_rodata_B00[no][0] * (4.0f + M724_Fabs(this->w.vel.x));
                }
                if (0.0f != lbl_1_rodata_B00[no][1]) {
                    this->w.vel.z = lbl_1_rodata_B00[no][1] * (4.0f + M724_Fabs(this->w.vel.z));
                }
                effPos.x = 140.0f * lbl_1_rodata_B20[no][0];
                effPos.y = 0.0f;
                effPos.z = 140.0f * lbl_1_rodata_B20[no][1];
                effRot.x = 0.0f;
                effRot.y = lbl_1_rodata_B40[no];
                effRot.z = 0.0f;
                PSVECAdd(&effPos, &this->w.pos, &effPos);
                CharEffectHitCreate(1, &effPos, &effRot);
                fn_1_303C(0x5AD, effPos, -1436.0f, -496.0f, 104.0f, 127.0f, 48.0f, 80.0f, 1);
                break;
            case 0:
            case 1:
            case 2:
            case 3:
                speed = fn_1_2934(this->w.vel.z, this->w.vel.x);
                tmp.x = this->w.wall.push.x;
                tmp.y = 0.0f;
                tmp.z = this->w.wall.push.z;
                fn_1_250C(&tmp, &norm);
                tmp.x = -this->w.vel.x;
                tmp.y = 0.0f;
                tmp.z = -this->w.vel.z;
                fn_1_250C(&tmp, &back);
                tmp.x = 2.0f * norm.x - back.x;
                tmp.y = 0.0f;
                tmp.z = 2.0f * norm.z - back.z;
                fn_1_250C(&tmp, &dir);
                PSVECScale(&dir, &this->w.vel, speed);
                PSVECScale(&norm, &ofs, 4.0f);
                PSVECAdd(&this->w.vel, &ofs, &this->w.vel);
                effPos.x = 140.0f * -norm.x;
                effPos.y = 0.0f;
                effPos.z = 140.0f * -norm.z;
                effRot.x = 0.0f;
                effRot.y = 57.29578f * atan2f(this->w.wall.push.x, this->w.wall.push.z);
                effRot.z = 0.0f;
                PSVECAdd(&effPos, &this->w.pos, &effPos);
                CharEffectHitCreate(1, &effPos, &effRot);
                fn_1_303C(0x5AD, effPos, -1436.0f, -496.0f, 104.0f, 127.0f, 48.0f, 80.0f, 1);
                break;
        }
    }
}

const u16 lbl_1_rodata_B5C[3] = { 2, 4, 8 };

/* Bumps from the other crate and from team players. */
void fn_1_F3FC(M724_BOX *this)
{
    s32 i;
    float speed;
    HuVecF otherPos;
    HuVecF otherVel;
    HuVecF tmp;
    HuVecF norm;
    HuVecF dir;
    HuVecF sum;
    HuVecF out;
    HuVecF add;
    HuVecF effPos;
    HuVecF effRot;

    if (this->w.hitBits & 0x200) {
        otherPos = M724_BoxPos(lbl_1_bss_0.box[1]);
        otherVel = M724_BoxVel(lbl_1_bss_0.box[1]);
        tmp.x = this->w.pos.x - otherPos.x;
        tmp.y = 0.0f;
        tmp.z = this->w.pos.z - otherPos.z;
        fn_1_250C(&tmp, &norm);
        if (this->w.pushF) {
            speed = fn_1_2934(otherVel.z, otherVel.x);
            fn_1_250C(&otherVel, &dir);
            PSVECAdd(&norm, &dir, &sum);
            fn_1_250C(&sum, &out);
            add.x = out.x * speed * 0.5f;
            add.y = 0.0f;
            add.z = out.z * speed * 0.5f;
            fn_1_250C(&this->w.vel, &dir);
            speed = 4.0f + fn_1_2934(this->w.vel.z, this->w.vel.x);
            PSVECAdd(&norm, &dir, &sum);
            fn_1_250C(&sum, &out);
            PSVECScale(&sum, &out, speed);
            PSVECAdd(&add, &out, &this->w.vel);
        }
        effPos.x = 140.0f * -norm.x;
        effPos.y = 0.0f;
        effPos.z = 140.0f * -norm.z;
        effRot.x = 0.0f;
        effRot.y = 57.29578f * atan2f(tmp.x, tmp.z);
        effRot.z = 0.0f;
        PSVECAdd(&effPos, &this->w.pos, &effPos);
        CharEffectHitCreate(1, &effPos, &effRot);
        fn_1_303C(0x5AD, effPos, -1436.0f, -496.0f, 104.0f, 127.0f, 48.0f, 80.0f, 1);
    }
    if (this->w.hitBits & 0xE) {
        for (i = 0; i < 3; i++) {
            if (this->w.hitBits & lbl_1_rodata_B5C[i]) {
                otherPos = M724_TeamPos(lbl_1_bss_0.team[i]);
                break;
            }
        }
        tmp.x = this->w.pos.x - otherPos.x;
        tmp.y = 0.0f;
        tmp.z = this->w.pos.z - otherPos.z;
        fn_1_250C(&tmp, &norm);
        fn_1_250C(&this->w.vel, &dir);
        sum.x = 2.0f * norm.x + dir.x;
        sum.y = 0.0f;
        sum.z = 2.0f * norm.z + dir.z;
        fn_1_250C(&sum, &out);
        speed = 1.0f + fn_1_2934(this->w.vel.z, this->w.vel.x);
        PSVECScale(&out, &this->w.vel, speed);
    }
}

/* Crate 2. */
M724_BOX *fn_1_F8D4(M724_BOX *this, s16 *mdl, HuVecF *pos)
{
    s32 i;

    fn_1_36C(&this->base, 0x67, 0, 0);
    this->base.vtbl = &lbl_1_data_310;
    M724_BoxWorkCtor(&this->w);
    memset(&this->w, 0, sizeof(M724_BOXWORK));
    for (i = 0; i < 1; i++) {
        this->w.srcMdl[i] = mdl[i];
    }
    this->w.pos.x = pos->x;
    this->w.pos.y = pos->y;
    this->w.pos.z = pos->z;
    fn_1_FA80(this);
    return this;
}

M724_BOXWORK *fn_1_F99C(M724_BOXWORK *this, s16 del)
{
    if (this) {
        M724_ColObjDtor(&this->col, 0);
        if (del > 0) {
            fn_1_3CBC(this);
        }
    }
    return this;
}

M724_BOX *fn_1_F9F4(M724_BOX *this, s16 del)
{
    if (this) {
        this->base.vtbl = &lbl_1_data_310;
        MgPlayerColDisable(this->w.actor);
        Hu3DModelKill(this->w.mdlId);
        M724_BoxWorkDtor(&this->w, 0);
        fn_1_424(&this->base, 0);
        if (del > 0) {
            fn_1_3CBC(this);
        }
    }
    return this;
}

void fn_1_FA80(M724_BOX *this)
{
    MGACTOR_PARAM param;

    this->w.mdlId = Hu3DModelLink(this->w.srcMdl[0]);
    Hu3DModelAttrReset(this->w.mdlId, 1);
    Hu3DModelAttrSet(this->w.mdlId, 0x40000001);
    Hu3DModelShadowSet(this->w.mdlId);
    param.height = 100.0f;
    param.radius = 90.0f;
    param.param = 5;
    param.type = 6;
    param.narrowHook = fn_1_FC8C;
    param.correctHook = NULL;
    param.correctHookParam = 0;
    param.attr = 0;
    this->w.actor = MgActorCreate(&param, this->w.mdlId);
    MgActorPosSet(this->w.actor, &this->w.pos);
    MgActorGravitySet(this->w.actor, 500.0f);
    this->w.col.active = 1;
    this->w.col.group = 0x200;
    this->w.col.type = 2;
    this->w.col.mask = 0;
    this->w.col.hit = 0;
    this->w.col.end.x = 90.0f;
    this->w.col.pos.x = this->w.pos.x;
    this->w.col.pos.y = this->w.pos.y;
    this->w.col.pos.z = this->w.pos.z;
    M724_ColmanAdd(&this->w.col);
    this->w.wall.radius = 10.0f;
    this->w.wall.active = 0;
    this->w.wall.seg = this->w.wall.prevSeg = -1;
    this->w.wall.pos = &this->w.pos;
    M724_WallAdd(&this->w.wall);
    this->w.seId = -1;
    M724_BoxStateSet(this, lbl_1_data_2EC);
}

/* Collision hook of crate 2: crate 1 marks it, players mark which one touched it. */
int fn_1_FC8C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    s32 i;
    s32 no;

    lbl_1_bss_0.box[1]->w.hitBits |= 0;
    if (b->type == 5) {
        if (!M724_BoxWallF(lbl_1_bss_0.box[1])) {
            lbl_1_bss_0.box[1]->w.hitBits |= 0x100;
        }
        a->normPos.x = 0.0f;
        a->normPos.z = 0.0f;
        return 1;
    }
    if (b->type == 0) {
        no = 0;
        for (i = 0; i < 3; i++) {
            if (b->paramB == M724_TeamPlayerNoGet(lbl_1_bss_0.team[i])) {
                break;
            }
        }
        no = i;
        if (M724_TeamWallF(lbl_1_bss_0.team[no]) == 1 || M724_TeamUnk66(lbl_1_bss_0.team[no]) == 1) {
            u16 bits[3] = { 2, 4, 8 };
            u16 bit = bits[no];

            lbl_1_bss_0.box[1]->w.hitBits |= bit;
            a->normPos.x = 0.0f;
            a->normPos.z = 0.0f;
        }
    }
    return 0;
}

void fn_1_FE90(M724_BOX *this, HuVecF *add)
{
    HuVecF dir;

    PSVECAdd(&this->w.vel, add, &this->w.vel);
    if (PSVECMag(&this->w.vel) > 16.0f) {
        fn_1_250C(&this->w.vel, &dir);
        this->w.vel.x = 16.0f * dir.x;
        this->w.vel.z = 16.0f * dir.z;
    }
}

void fn_1_FF24(M724_BOX *this)
{
    HuVecF rot;

    if (fn_1_10ED0(&this->state)) {
        ((void (*)(M724_BOX *))this->state.func)((M724_BOX *)((u8 *)this + this->state.thisOfs));
    }
    this->w.hitBits = 0;
    PSVECAdd(&this->w.pos, &this->w.vel, &this->w.pos);
    MgActorPosSet(this->w.actor, &this->w.pos);
    this->w.col.pos.x = this->w.pos.x;
    this->w.col.pos.y = this->w.pos.y;
    this->w.col.pos.z = this->w.pos.z;
    Hu3DModelRotGet(this->w.mdlId, &rot);
    rot.x = 10.0f * this->w.vel.z * 0.0625f;
    rot.y = rot.y;
    rot.z = -10.0f * this->w.vel.x * 0.0625f;
    Hu3DModelRotSetV(this->w.mdlId, &rot);
    PSVECScale(&this->w.vel, &this->w.vel, 0.98f);
    if (this->w.seId != -1) {
        fn_1_3698(this->w.seId, this->w.pos, -1436.0f, -496.0f, 104.0f, 127.0f, 48.0f, 80.0f, 1);
    }
}

/* Crate 2 slides in during the intro, then waits for the game. */
void fn_1_100B8(M724_BOX *this)
{
    s32 frame = MgSeqFrameNoGet();

    switch ((s32)MgSeqModeGet()) {
        case 2:
            switch (this->w.mode) {
                case 0:
                    if (frame >= 270) {
                        this->w.seId = HuAudFXPlay(0x5AC);
                        this->w.mode++;
                    }
                    break;
                case 1:
                    frame -= 270;
                    this->w.pos.x = fn_1_1980(300.0f, 0.0f, frame, 60);
                    if (frame >= 60) {
                        this->w.mode++;
                    }
                    break;
                case 2:
                    frame -= 330;
                    this->w.pos.z = fn_1_1980(-2000.0f, -370.0f, frame, 70);
                    if (frame >= 70) {
                        this->w.mode++;
                    }
                    break;
                case 3:
                    frame -= 400;
                    {
                        HuVecF path[2] = { { 200.0f, 0.0f, -150.0f }, { 0.0f, 0.0f, -370.0f } };
                        HuVecF pos = fn_1_1B9C(path[1], path[0], frame, 40);

                        this->w.pos.x = pos.x;
                        this->w.pos.y = pos.y;
                        this->w.pos.z = pos.z;
                    }
                    if (frame >= 40) {
                        this->w.mode++;
                    }
                    break;
            }
            break;
        case 5:
            this->w.wall.active = 1;
            M724_BoxStateSet(this, lbl_1_data_2F8);
            break;
    }
}

void fn_1_10308(M724_BOX *this)
{
    HuVecF dir;

    fn_1_10A54(this);
    fn_1_104AC(this);
    if (PSVECMag(&this->w.vel) > 16.0f) {
        fn_1_250C(&this->w.vel, &dir);
        this->w.vel.x = 16.0f * dir.x;
        this->w.vel.z = 16.0f * dir.z;
    }
    if (MgSeqModeGet() != 5) {
        MgActorColAttrSet(this->w.actor, 0x20);
        M724_BoxStateSet(this, lbl_1_data_304);
    }
}

void fn_1_103E8(M724_BOX *this)
{
    HuVecF dir;

    this->w.vel.x *= 0.9f;
    this->w.vel.z *= 0.9f;
    fn_1_10A54(this);
    fn_1_104AC(this);
    if (PSVECMag(&this->w.vel) > 16.0f) {
        fn_1_250C(&this->w.vel, &dir);
        this->w.vel.x = 16.0f * dir.x;
        this->w.vel.z = 16.0f * dir.z;
    }
}

void fn_1_104A8(M724_BOX *this) { }

const float lbl_1_rodata_BAC[4][2] = { { 1.0f, 0.0f }, { 0.0f, -1.0f }, { -1.0f, 0.0f }, { 0.0f, 1.0f } };
const float lbl_1_rodata_BCC[4][2] = { { -1.0f, 0.0f }, { 0.0f, 0.7f }, { 1.0f, 0.0f }, { 0.0f, -0.7f } };
const float lbl_1_rodata_BEC[4] = { 90.0f, 180.0f, 270.0f, 0.0f };

void fn_1_104AC(M724_BOX *this)
{
    s32 no;
    float speed;
    HuVecF tmp;
    HuVecF norm;
    HuVecF back;
    HuVecF dir;
    HuVecF ofs;
    HuVecF effPos;
    HuVecF effRot;

    if (this->w.wall.seg != -1 && this->w.wall.seg != this->w.wall.prevSeg) {
        switch (this->w.wall.seg) {
            case 4:
            case 5:
            case 6:
            case 7:
                no = this->w.wall.seg - 4;
                if (0.0f != lbl_1_rodata_BAC[no][0]) {
                    this->w.vel.x = lbl_1_rodata_BAC[no][0] * (4.0f + M724_Fabs(this->w.vel.x));
                }
                if (0.0f != lbl_1_rodata_BAC[no][1]) {
                    this->w.vel.z = lbl_1_rodata_BAC[no][1] * (4.0f + M724_Fabs(this->w.vel.z));
                }
                effPos.x = 60.0f * lbl_1_rodata_BCC[no][0];
                effPos.y = 0.0f;
                effPos.z = 60.0f * lbl_1_rodata_BCC[no][1];
                effRot.x = 0.0f;
                effRot.y = lbl_1_rodata_BEC[no];
                effRot.z = 0.0f;
                PSVECAdd(&effPos, &this->w.pos, &effPos);
                CharEffectHitCreate(1, &effPos, &effRot);
                fn_1_303C(0x5AD, effPos, -1436.0f, -496.0f, 104.0f, 127.0f, 48.0f, 80.0f, 1);
                break;
            case 0:
            case 1:
            case 2:
            case 3:
                speed = fn_1_2934(this->w.vel.z, this->w.vel.x);
                tmp.x = this->w.wall.push.x;
                tmp.y = 0.0f;
                tmp.z = this->w.wall.push.z;
                fn_1_250C(&tmp, &norm);
                tmp.x = -this->w.vel.x;
                tmp.y = 0.0f;
                tmp.z = -this->w.vel.z;
                fn_1_250C(&tmp, &back);
                tmp.x = 2.0f * norm.x - back.x;
                tmp.y = 0.0f;
                tmp.z = 2.0f * norm.z - back.z;
                fn_1_250C(&tmp, &dir);
                PSVECScale(&dir, &this->w.vel, speed);
                PSVECScale(&norm, &ofs, 4.0f);
                PSVECAdd(&this->w.vel, &ofs, &this->w.vel);
                effPos.x = 45.0f * -norm.x;
                effPos.y = 0.0f;
                effPos.z = 45.0f * -norm.z;
                effRot.x = 0.0f;
                effRot.y = 57.29578f * atan2f(this->w.wall.push.x, this->w.wall.push.z);
                effRot.z = 0.0f;
                PSVECAdd(&effPos, &this->w.pos, &effPos);
                CharEffectHitCreate(1, &effPos, &effRot);
                fn_1_303C(0x5AD, effPos, -1436.0f, -496.0f, 104.0f, 127.0f, 48.0f, 80.0f, 1);
                break;
        }
    }
}

const u16 lbl_1_rodata_C04[3] = { 2, 4, 8 };

void fn_1_10A54(M724_BOX *this)
{
    s32 i;
    float speed;
    HuVecF otherPos;
    HuVecF otherVel;
    HuVecF tmp;
    HuVecF norm;
    HuVecF dir;
    HuVecF sum;
    HuVecF out;
    HuVecF add;
    HuVecF effPos;
    HuVecF effRot;

    this->w.pushF = 0;
    if (this->w.hitBits & 0x100) {
        otherPos = M724_BoxPos(lbl_1_bss_0.box[0]);
        otherVel = M724_BoxVel(lbl_1_bss_0.box[0]);
        speed = fn_1_2934(otherVel.z, otherVel.x);
        tmp.x = this->w.pos.x - otherPos.x;
        tmp.y = 0.0f;
        tmp.z = this->w.pos.z - otherPos.z;
        fn_1_250C(&tmp, &norm);
        fn_1_250C(&otherVel, &dir);
        add.x = speed * (norm.x * dir.x);
        add.y = 0.0f;
        add.z = speed * (norm.z * dir.z);
        fn_1_250C(&this->w.vel, &dir);
        sum.x = 2.0f * norm.x + dir.x;
        sum.y = 0.0f;
        sum.z = 2.0f * norm.z + dir.z;
        fn_1_250C(&sum, &out);
        speed = 10.0f + fn_1_2934(this->w.vel.z, this->w.vel.x);
        PSVECScale(&out, &out, speed);
        PSVECAdd(&add, &out, &this->w.vel);
        effPos.x = 60.0f * -norm.x;
        effPos.y = 0.0f;
        effPos.z = 60.0f * -norm.z;
        effRot.x = 0.0f;
        effRot.y = 57.29578f * atan2f(tmp.x, tmp.z);
        effRot.z = 0.0f;
        PSVECAdd(&effPos, &this->w.pos, &effPos);
        CharEffectHitCreate(1, &effPos, &effRot);
    }
    if (this->w.hitBits & 0xE) {
        for (i = 0; i < 3; i++) {
            if (this->w.hitBits & lbl_1_rodata_C04[i]) {
                otherPos = M724_TeamPos(lbl_1_bss_0.team[i]);
                break;
            }
        }
        tmp.x = this->w.pos.x - otherPos.x;
        tmp.y = 0.0f;
        tmp.z = this->w.pos.z - otherPos.z;
        fn_1_250C(&tmp, &norm);
        fn_1_250C(&this->w.vel, &dir);
        sum.x = 2.0f * norm.x + dir.x;
        sum.y = 0.0f;
        sum.z = 2.0f * norm.z + dir.z;
        fn_1_250C(&sum, &out);
        speed = 1.0f + fn_1_2934(this->w.vel.z, this->w.vel.x);
        PSVECScale(&out, &this->w.vel, speed);
        this->w.pushF = 1;
    }
}
