#include "REL/m723dll.h"

/* The water splashing round the boat (fn_1_145F8): spray off the bow during the
   intro and the game, and a ring of splashes at the end. */

/* How the particles fade, by kind. Only the first kind is listed, and the hook
   reads the kinds 1 and 2 from the tables after it, as the game does. */
const M723_SPLASHCOLOR lbl_1_rodata_1550[1] = {
    { { 255, 255, 255, 255 }, { 255, 255, 255, 0 }, 0.001f },
};
/* The spray points on the boat model, bow (0) and stern (1). */
const s32 lbl_1_rodata_155C[9] = { 0, 1, 2, 3, 4, 10, 11, 12, 13 };
const s32 lbl_1_rodata_1580[9] = { 5, 6, 7, 8, 9, 14, 15, 16, 17 };

float lbl_1_data_458 = 980.665f;
char lbl_1_data_45C[] = "Splash-null1";
char lbl_1_data_469[] = "Splash-null2";
char lbl_1_data_476[] = "Splash-null3";
char lbl_1_data_483[] = "Splash-null4";
char lbl_1_data_490[] = "Splash-null5";
char lbl_1_data_49D[] = "Splash-null6";
char lbl_1_data_4AA[] = "Splash-null7";
char lbl_1_data_4B7[] = "Splash-null8";
char lbl_1_data_4C4[] = "Splash-null9";
char lbl_1_data_4D1[] = "Splash-null10";
char lbl_1_data_4DF[] = "Splash-null11";
char lbl_1_data_4ED[] = "Splash-null12";
char lbl_1_data_4FB[] = "Splash-null13";
char lbl_1_data_509[] = "Splash-null14";
char lbl_1_data_517[] = "Splash-null15";
char lbl_1_data_525[] = "Splash-null16";
char lbl_1_data_533[] = "Splash-null17";
char lbl_1_data_541[] = "Splash-null18";
char *lbl_1_data_550[18] = {
    lbl_1_data_45C, lbl_1_data_469, lbl_1_data_476, lbl_1_data_483, lbl_1_data_490, lbl_1_data_49D,
    lbl_1_data_4AA, lbl_1_data_4B7, lbl_1_data_4C4, lbl_1_data_4D1, lbl_1_data_4DF, lbl_1_data_4ED,
    lbl_1_data_4FB, lbl_1_data_509, lbl_1_data_517, lbl_1_data_525, lbl_1_data_533, lbl_1_data_541,
};
char lbl_1_data_598[] = "Splash-goal-null1";
char lbl_1_data_5AA[] = "Splash-goal-null2";
char lbl_1_data_5BC[] = "Splash-goal-null3";
char lbl_1_data_5CE[] = "Splash-goal-null4";
char lbl_1_data_5E0[] = "Splash-goal-null5";
char lbl_1_data_5F2[] = "Splash-goal-null6";
char lbl_1_data_604[] = "Splash-goal-null7";
char lbl_1_data_616[] = "Splash-goal-null8";
char lbl_1_data_628[] = "Splash-goal-null9";
char lbl_1_data_63A[] = "Splash-goal-null10";
char lbl_1_data_64D[] = "Splash-goal-null11";
char lbl_1_data_660[] = "Splash-goal-null12";
char lbl_1_data_673[] = "Splash-goal-null13";
char lbl_1_data_686[] = "Splash-goal-null14";
char lbl_1_data_699[] = "Splash-goal-null15";
char lbl_1_data_6AC[] = "Splash-goal-null16";
char lbl_1_data_6BF[] = "Splash-goal-null17";
char lbl_1_data_6D2[] = "Splash-goal-null18";
char *lbl_1_data_6E8[18] = {
    lbl_1_data_598, lbl_1_data_5AA, lbl_1_data_5BC, lbl_1_data_5CE, lbl_1_data_5E0, lbl_1_data_5F2,
    lbl_1_data_604, lbl_1_data_616, lbl_1_data_628, lbl_1_data_63A, lbl_1_data_64D, lbl_1_data_660,
    lbl_1_data_673, lbl_1_data_686, lbl_1_data_699, lbl_1_data_6AC, lbl_1_data_6BF, lbl_1_data_6D2,
};
const s32 *lbl_1_data_730[2] = { lbl_1_rodata_155C, lbl_1_rodata_1580 };
M723_PTMF lbl_1_data_738 = { 0, -1, fn_1_155C0 };
M723_PTMF lbl_1_data_744 = { 0, -1, fn_1_156A0 };
M723_PTMF lbl_1_data_750 = { 0, -1, fn_1_15760 };
M723_PTMF lbl_1_data_75C = { 0, -1, fn_1_157A0 };
M723_VTBL lbl_1_data_768 = { NULL, NULL, { fn_1_15578 } };

float lbl_1_bss_108;
/* Each spray point on the boat and the way its spray goes. */
HuVecF lbl_1_bss_10C[18];
HuVecF lbl_1_bss_1E4[18];

static inline void M723_SplashStateSet(M723_SPLASH *this, M723_PTMF state)
{
    this->state = state;
}

static inline s16 M723_GameMdlGet(M723_GAME *game, s32 no)
{
    return game->base.obj->mdlId[no];
}

static inline ANIMDATA *M723_GameAnimGet(M723_GAME *game)
{
    return game->anim;
}

static inline HuVecF M723_SoloPos(M723_SOLO *solo)
{
    return solo->pos;
}

/* Starts the next particle. */
static inline void M723_SplashEmit(M723_SPLASH *this, HuVecF *pos, HuVecF *vel, s32 kind, float scale, float alpha)
{
    HU3D_PARTICLE_DATA *data;
    s32 no;
    s32 n;

    data = this->particle->data;
    no = this->emitNo;
    for (n = no; n > 0; n--) {
        data++;
    }
    if (kind == 2) {
        data->accel.x = pos->x;
        data->accel.y = pos->y;
        data->accel.z = pos->z;
        data->pos.x = data->pos.y = data->pos.z = 0.0f;
    } else {
        data->pos.x = pos->x;
        data->pos.y = pos->y;
        data->pos.z = pos->z;
    }
    data->vel.x = vel->x;
    data->vel.y = vel->y;
    data->vel.z = vel->z;
    data->scale = 0.8f * scale + (1.2f * scale - 0.8f * scale) * frandf();
    data->time = kind;
    data->parManId = 0;
    data->color.r = lbl_1_rodata_1550[0].start.r;
    data->color.g = lbl_1_rodata_1550[0].start.g;
    data->color.b = lbl_1_rodata_1550[0].start.b;
    data->color.a = lbl_1_rodata_1550[0].start.a;
    alpha = data->color.a * alpha;
    data->color.a = data->color.a * (s32)alpha;
    data->speedDecay = alpha;
    data->scaleBase = data->scale;
    no++;
    no &= 0x7FF;
    this->emitNo = no;
}

void fn_1_145F4(M723_SPLASH *this)
{
}

M723_SPLASH *fn_1_145F8(M723_SPLASH *this)
{
    fn_1_3A0(&this->base, 0x69, 0, 0);
    this->base.vtbl = &lbl_1_data_768;
    memset(&this->anim, 0, 0x10);
    fn_1_146C8(this);
    return this;
}

M723_SPLASH *fn_1_1465C(M723_SPLASH *this, s16 del)
{
    if (this) {
        this->base.vtbl = &lbl_1_data_768;
        Hu3DModelKill(this->mdl);
        fn_1_458(&this->base, 0);
        if (del > 0) {
            fn_1_3AE4(this);
        }
    }
    return this;
}

/* Makes the particle model and reads the spray points off the boat model. */
void fn_1_146C8(M723_SPLASH *this)
{
    HuVecF pos;
    HuVecF goal;
    HuVecF dir;
    HU3D_PARTICLE *particle;
    s32 i;
    s16 mdl;

    this->anim = M723_GameAnimGet(lbl_1_bss_0.game);
    mdl = Hu3DParticleCreate(this->anim, 0x800);
    particle = Hu3DData[mdl].hookData;
    particle->work = this;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelCameraSet(mdl, 1);
    Hu3DParticleScaleSet(mdl, 0.0f);
    Hu3DParticleTPLvlSet(mdl, 0.0f);
    Hu3DParticleBlendModeSet(mdl, 0);
    Hu3DParticleHookSet(mdl, fn_1_157A4);
    this->mdl = mdl;
    this->particle = particle;
    mdl = M723_GameMdlGet(lbl_1_bss_0.game, 5);
    for (i = 0; i < 18; i++) {
        Hu3DModelObjPosGet(mdl, lbl_1_data_550[i], &pos);
        Hu3DModelObjPosGet(mdl, lbl_1_data_6E8[i], &goal);
        PSVECSubtract(&goal, &pos, &dir);
        PSVECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, 20.0f);
        lbl_1_bss_10C[i].x = pos.x;
        lbl_1_bss_10C[i].y = pos.y;
        lbl_1_bss_10C[i].z = pos.z;
        lbl_1_bss_1E4[i].x = dir.x;
        lbl_1_bss_1E4[i].y = dir.y;
        lbl_1_bss_1E4[i].z = dir.z;
    }
    M723_SplashStateSet(this, lbl_1_data_738);
}

void fn_1_14940(M723_SPLASH *this, HuVecF *pos, HuVecF *vel, s32 kind, float scale, float alpha)
{
    M723_SplashEmit(this, pos, vel, kind, scale, alpha);
}

/* Sprays along the boat's sides: side picks the bow, the stern or both. */
void fn_1_14B38(M723_SPLASH *this, s32 side, s32 kind)
{
    u8 on[3][2] = { { 1, 1 }, { 1, 0 }, { 0, 1 } };
    HuVecF start;
    HuVecF end;
    HuVecF startDir;
    HuVecF endDir;
    HuVecF pos;
    HuVecF vel;
    float scale;
    float alpha;
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < 2; i++) {
        if (!on[side][i]) {
            continue;
        }
        for (j = 0; j < 8; j++) {
            start = lbl_1_bss_10C[lbl_1_data_730[i][j]];
            end = lbl_1_bss_10C[lbl_1_data_730[i][j + 1]];
            startDir = lbl_1_bss_1E4[lbl_1_data_730[i][j]];
            endDir = lbl_1_bss_1E4[lbl_1_data_730[i][j + 1]];
            scale = fn_1_1E70(200.0f, 20.0f, j, 8);
            alpha = fn_1_1D90(1.0f, 0.5f, j, 8);
            for (k = 0; k < 7; k++) {
                pos = fn_1_1FAC(start, end, k, 7);
                vel = fn_1_1FAC(startDir, endDir, k, 7);
                pos.x += -50.0f + 100.0f * frandf();
                pos.y += 50.0f * frandf();
                pos.z += -50.0f + 100.0f * frandf();
                vel.x += -1.0f + 2.0f * frandf();
                vel.y += -1.0f + 2.0f * frandf();
                vel.z += -1.0f + 2.0f * frandf();
                M723_SplashEmit(this, &pos, &vel, kind, scale, alpha);
            }
        }
    }
}

/* A ring of splashes round the solo player, every other frame. */
void fn_1_15160(M723_SPLASH *this)
{
    HU3D_PARTICLE_DATA *data;
    HuVecF pos;
    HuVecF vel;
    float angle;
    float c;
    float s;
    float alpha;
    s32 i;
    s32 no;
    s32 n;

    this->frame++;
    this->frame %= 2;
    if (this->frame == 0) {
        angle = 0.0f;
        for (i = 0; i < 24; i++) {
            c = cos(M_PI * angle / 180.0);
            s = sin(M_PI * angle / 180.0);
            pos.x = 40.0f * c + (-10.0f + 20.0f * frandf());
            pos.y = 1.0f + 10.0f * frandf();
            pos.z = 40.0f * s + (-10.0f + 20.0f * frandf());
            vel.x = 3.0f * c + (-1.0f + 2.0f * frandf());
            vel.y = 3.0f + (-1.0f + 2.0f * frandf());
            vel.z = 3.0f * s + (-1.0f + 2.0f * frandf());
            alpha = 1.0f;
            data = this->particle->data;
            no = this->emitNo;
            for (n = no; n > 0; n--) {
                data++;
            }
            data->accel.x = pos.x;
            data->accel.y = pos.y;
            data->accel.z = pos.z;
            data->pos.x = data->pos.y = data->pos.z = 0.0f;
            data->vel.x = vel.x;
            data->vel.y = vel.y;
            data->vel.z = vel.z;
            data->scale = 16.0f + 8.0f * frandf();
            data->time = 2;
            data->parManId = 0;
            data->color.r = lbl_1_rodata_1550[0].start.r;
            data->color.g = lbl_1_rodata_1550[0].start.g;
            data->color.b = lbl_1_rodata_1550[0].start.b;
            data->color.a = lbl_1_rodata_1550[0].start.a;
            alpha = data->color.a * alpha;
            data->color.a = data->color.a * (s32)alpha;
            data->speedDecay = alpha;
            data->scaleBase = data->scale;
            no++;
            no &= 0x7FF;
            this->emitNo = no;
            angle += 15.0f;
        }
    }
}

void fn_1_15578(M723_SPLASH *this)
{
    if (fn_1_15CD4(&this->state)) {
        ((void (*)(M723_SPLASH *))this->state.func)((M723_SPLASH *)((u8 *)this + this->state.thisOfs));
    }
}

/* The intro: spray off the boat as it is lowered and slides out. */
void fn_1_155C0(M723_SPLASH *this)
{
    s32 frame;

    switch (MgSeqModeGet()) {
        case 2:
            frame = MgSeqFrameNoGet();
            if (frame <= 197) {
                fn_1_14B38(this, 1, 0);
            } else if (frame <= 365) {
                fn_1_14B38(this, 0, 0);
            } else if (frame <= 392) {
                fn_1_14B38(this, 2, 0);
            }
            break;
        case 3:
            M723_SplashStateSet(this, lbl_1_data_744);
            break;
    }
}

/* Waits for the result. */
void fn_1_156A0(M723_SPLASH *this)
{
    if (lbl_1_bss_0.game->unk1E) {
        if (lbl_1_bss_0.game->unk1D) {
            M723_SplashStateSet(this, lbl_1_data_750);
        } else {
            M723_SplashStateSet(this, lbl_1_data_75C);
        }
    }
}

void fn_1_15760(M723_SPLASH *this)
{
    fn_1_14B38(this, 1, 1);
    fn_1_15160(this);
}

void fn_1_157A0(M723_SPLASH *this)
{
}

/* The particle hook: moves the particles under gravity and fades them out. */
void fn_1_157A4(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *end;
    HuVecF center;
    HuVecF tmp;
    HuVecF *tmpP;
    const M723_SPLASHCOLOR *color;
    s16 c;

    end = &particle->data[particle->maxCnt];
    if (particle->count == 0) {
        for (data = particle->data; data != end; data++) {
            data->scale = 0.0f;
        }
    }
    for (data = particle->data; data != end; data++) {
        if (data->scale <= 0.0f) {
            continue;
        }
        data->vel.y -= lbl_1_bss_108;
        if (data->time == 2) {
            /* A ring splash follows the solo player. */
            tmp = M723_SoloPos(lbl_1_bss_0.solo);
            tmpP = &tmp;
            center = *tmpP;
            center.y = 0.0f;
            PSVECAdd(&data->vel, &data->accel, &data->accel);
            PSVECAdd(&center, &data->accel, &data->pos);
        } else {
            PSVECAdd(&data->vel, &data->pos, &data->pos);
        }
        color = &lbl_1_rodata_1550[data->time];
        c = data->color.r + color->rate * (color->end.r - color->start.r);
        if (c < 0) {
            c = 0;
        } else if (c > 255) {
            c = 255;
        }
        data->color.r = c;
        c = data->color.g + color->rate * (color->end.g - color->start.g);
        if (c < 0) {
            c = 0;
        } else if (c > 255) {
            c = 255;
        }
        data->color.g = c;
        c = data->color.b + color->rate * (color->end.b - color->start.b);
        if (c < 0) {
            c = 0;
        } else if (c > 255) {
            c = 255;
        }
        data->color.b = c;
        c = fn_1_1DF4(data->speedDecay, 0.0f, ++data->parManId, 60);
        if (c < 1) {
            data->scale = 0.0f;
        }
        data->color.a = c;
        if (data->pos.y < 0.0f) {
            switch (data->time) {
                case 0:
                case 2:
                    data->scale = 0.0f;
                    break;
                case 1:
                    data->pos.y = 0.0f;
                    break;
            }
        }
        if (data->scale != 0.0f) {
            data->scale = data->scaleBase;
            data->scaleBase += 0.01f;
            if (data->scaleBase <= 0.01f) {
                data->scale = 0.0f;
            }
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

/* Static init: gravity. */
void fn_1_15C98(void)
{
    lbl_1_bss_108 = (1.0f / 60.0f) * ((1.0f / 60.0f) * lbl_1_data_458);
}

__declspec(section ".ctors") static void (*const lbl_1_ctors_C)(void) = fn_1_15C98;
