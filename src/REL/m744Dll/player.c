#define fn_1_D250 fn_1_D250_hdr
#include "REL/m744Dll.h"
#undef fn_1_D250

void fn_1_525C(HuVecF pos, float rotY, s32 charNo);
void fn_1_D250(M744_EFFECT *eff, HuVecF pos, HuVecF vel);
void fn_1_43CC(M744_PLAYER *player);
void fn_1_857C(OMOBJ *obj);
void fn_1_8714(M744_PLAYER *player);
void fn_1_8A08(M744_PLAYER *player);
void fn_1_918C(void *arg);
s32 fn_1_9448(void *arg);
void fn_1_963C(M744_COL *self, M744_COL *other, float depth);
void fn_1_9978(M744_PLAYER *player);

s32 lbl_1_data_E8[6] = {
    DATA_MAKE_NUM(0xB0, 0x00),
    DATA_MAKE_NUM(0xAA, 0x89),
    DATA_MAKE_NUM(0xAA, 0x8A),
    DATA_MAKE_NUM(0xAA, 0x8B),
    DATA_MAKE_NUM(0xB0, 0x06),
    DATA_MAKE_NUM(0xB0, 0x07),
};

static inline float fn_1_sqrtf(float x)
{
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}

static inline float fn_1_atan2f(float x, float z)
{
    float atanVal;
    if (0.0f == z) {
        if (x >= 0.0f) {
            return 1.5707964f;
        }
        else {
            return -1.5707964f;
        }
    }
    else {
        atanVal = atan2(x, z);
        return atanVal;
    }
}

void fn_1_8378(OMOBJ *obj)
{
    M744_PLAYER *player;
    s32 i;

    player = obj->data;
    player->playerNo = obj->work[0];
    player->charNo = GwPlayerConf[player->playerNo].charNo;
    player->team = GwPlayerConf[player->playerNo].grpNo;
    player->unk6 = GwPlayerConf[player->playerNo].padNo;
    player->unk8 = GwPlayerConf[player->playerNo].type;
    player->unkA = GwPlayerConf[player->playerNo].comDif;
    player->unkC = 0;
    player->mode = 0;
    player->mdlId = CharModelCreate(player->charNo, 2);
    for (i = 0; i < 6; i++) {
        player->mot[i] = CharMotionCreate(player->charNo, lbl_1_data_E8[i]);
    }
    CharMotionSet(player->charNo, player->mot[1]);
    CharModelAttrReset(player->charNo, HU3D_MOTATTR_PAUSE);
    CharModelAttrSet(player->charNo, HU3D_MOTATTR_LOOP);
    CharModelAttrReset(player->charNo, HU3D_ATTR_DISPOFF);
    CharModelStepSet(player->charNo, 2);
    Hu3DModelLayerSet(player->mdlId, 4);
    CharEffectLayerSet(6);
    Hu3DModelShadowSet(player->mdlId);
    strcpy(player->hookName, CharModelItemHookGet(player->charNo, 2, 3));
    strcpy(player->hookName2, CharModelItemHookGet(player->charNo, 2, 2));
    CharMotionDataClose(player->charNo);
    player->comMode = 0;
    player->vel.x = 0.0f;
    player->vel.z = 0.0f;
    obj->objFunc = fn_1_857C;
}

void fn_1_857C(OMOBJ *obj)
{
    M744_PLAYER *player;
    s16 pan;
    s16 vol;
    float tx;
    float tz;

    player = obj->data;
    player->vel.x = 0.0f;
    player->vel.z = 0.0f;
    tx = player->pos.x / 450.0f;
    pan = 64.0f + 16.0f * tx;
    if (pan < 48) {
        pan = 48;
    }
    else if (pan > 80) {
        pan = 80;
    }
    tz = player->pos.z / 450.0f;
    vol = 116.0f + 12.0f * tz;
    if (vol < 104) {
        vol = 104;
    }
    else if (vol > 127) {
        vol = 127;
    }
    CharModelVoicePanSet(player->charNo, pan);
    CharModelVoiceVolSet(player->charNo, vol);
    if (player->unkC) {
        if (player->unk8) {
            fn_1_8A08(player);
        }
        else {
            fn_1_8714(player);
        }
    }
    fn_1_9978(player);
}

void fn_1_8714(M744_PLAYER *player)
{
    float stkX;
    float stkY;
    float mag;
    float angle;

    player->mode = 0;
    stkX = HuPadStkX[player->unk6];
    stkY = -HuPadStkY[player->unk6];
    mag = stkX * stkX + stkY * stkY;
    if (mag > 0.010000001f) {
        angle = fn_1_atan2f(stkX, stkY);
        mag = fn_1_sqrtf(mag) / 56.0f;
        player->vel.x += 5.0f * mag * sin(angle);
        player->vel.z += 5.0f * mag * cos(angle);
        if (mag > 0.1f) {
            player->mode = 2;
        }
        else {
            player->mode = 1;
        }
    }
}

void fn_1_8A08(M744_PLAYER *player)
{
    fn_1_43CC(player);
}

void fn_1_8A30(M744_TEAM *team, s32 no)
{
    s32 i;
    float x;
    float radius[5] = { 70.0f, 50.0f, 50.0f, 60.0f, 60.0f };

    team->no = no;
    if (no == 0) {
        x = -300.0f;
    }
    else {
        x = 300.0f;
    }
    team->pos.x = x;
    team->pos.y = 0.0f;
    team->pos.z = 0.0f;
    team->rot.x = 0.0f;
    team->rot.y = 0.0f;
    team->rot.z = 0.0f;
    team->unk1C0 = 0;
    team->score = 0;
    for (i = 4; i >= 0; i--) {
        fn_1_AFB8(&team->col[i], team, (M744_COLFUNC)fn_1_918C, fn_1_9448, fn_1_963C, &team->colPos[i]);
        if (no == 0) {
            fn_1_B0C0(&team->col[i], radius[i], 1);
        }
        else {
            fn_1_B0C0(&team->col[i], radius[i], 2);
        }
        fn_1_B164(&team->col[i], no);
        team->colPos[i] = team->pos;
    }
}

s32 fn_1_8C0C(void *arg)
{
    M744_TEAM *team = arg;
    s32 i;
    float t;
    float dist;
    float angle;
    HuVecF posA;
    HuVecF posB;

    for (i = 0; i < 5; i++) {
        dist = team->colPos[i].x * team->colPos[i].x + team->colPos[i].z * team->colPos[i].z;
        if (dist > 202500.0f) {
            dist = fn_1_sqrtf(dist);
            angle = fn_1_atan2f(team->colPos[i].x, team->colPos[i].z);
            team->pos.x -= (dist - 450.0f) * sin(angle);
            team->pos.z -= (dist - 450.0f) * cos(angle);
            Hu3DModelPosSetV(team->mdlId, &team->pos);
        }
    }
    Hu3DModelObjPosGet(team->mdlId, "hook_a", &posA);
    Hu3DModelObjPosGet(team->mdlId, "hook_b", &posB);
    Hu3DModelPosSetV(team->player[0]->mdlId, &posA);
    Hu3DModelPosSetV(team->player[1]->mdlId, &posB);
    team->player[0]->pos = posA;
    team->player[1]->pos = posB;
    team->player[0]->unk1C = team->rot;
    team->player[1]->unk1C = team->rot;
    team->player[1]->unk1C.y += 180.0f;
    Hu3DModelRotSet(team->player[0]->mdlId, 0.0f, team->rot.y, 0.0f);
    Hu3DModelRotSet(team->player[1]->mdlId, 0.0f, 180.0f + team->rot.y, 0.0f);
    t = Hu3DMotionTimeGet(team->mdlId2);
    if (team->score >= 20) {
        if (t < 40.0f) {
            t += 1.0f;
            if (t > 40.0f) {
                t = 40.0f;
            }
            Hu3DMotionTimeSet(team->mdlId2, t);
        }
    }
    else if (team->score >= 15) {
        if (t < 30.0f) {
            t += 1.0f;
            if (t > 30.0f) {
                t = 30.0f;
            }
            Hu3DMotionTimeSet(team->mdlId2, t);
        }
    }
    else if (team->score >= 8) {
        if (t < 20.0f) {
            t += 1.0f;
            if (t > 20.0f) {
                t = 20.0f;
            }
            Hu3DMotionTimeSet(team->mdlId2, t);
        }
    }
    else if (team->score > 0) {
        if (t < 10.0f) {
            t += 1.0f;
            if (t > 10.0f) {
                t = 10.0f;
            }
            Hu3DMotionTimeSet(team->mdlId2, t);
        }
    }
    return 0;
}

void fn_1_918C(void *arg)
{
    M744_TEAM *team = arg;
    M744_PLAYER *player1;
    M744_PLAYER *player2;
    float dx;
    float dz;
    float angle;
    HuVecF posA;
    HuVecF posB;

    if (team->unk1C0 == 0) {
        team->unk1C0 = 1;
        player1 = team->player[0];
        player2 = team->player[1];
        Hu3DModelObjPosGet(team->mdlId, "hook_a", &posA);
        Hu3DModelObjPosGet(team->mdlId, "hook_b", &posB);
        posA.x += player1->vel.x;
        posA.z += player1->vel.z;
        posB.x += player2->vel.x;
        posB.z += player2->vel.z;
        dz = posB.z - posA.z;
        dx = posB.x - posA.x;
        angle = fn_1_atan2f(dx, dz);
        team->rot.y = (180.0f * angle) / M_PI;
        team->pos.x = 0.5f * (posA.x + posB.x);
        team->pos.z = 0.5f * (posA.z + posB.z);
        team->colPos[0] = team->pos;
        team->colPos[1] = posA;
        team->colPos[2] = posB;
        team->colPos[3].x = 0.5f * (team->pos.x + posA.x);
        team->colPos[3].z = 0.5f * (team->pos.z + posA.z);
        team->colPos[4].x = 0.5f * (team->pos.x + posB.x);
        team->colPos[4].z = 0.5f * (team->pos.z + posB.z);
    }
}

s32 fn_1_9448(void *arg)
{
    M744_TEAM *team = arg;
    float mag;
    HuVecF vel;
    HuVecF posA;
    HuVecF posB;

    if (team->unk1C0 == 1) {
        team->pos = team->colPos[0];
        Hu3DModelRotSetV(team->mdlId, &team->rot);
        Hu3DModelPosSetV(team->mdlId, &team->pos);
        team->unk1C0 = 0;
        vel = team->col[0].delta;
        mag = vel.x * vel.x + vel.z * vel.z;
        team->player[0]->effOn = 0;
        team->player[1]->effOn = 0;
        if (mag > 0.0001f) {
            vel.x *= -0.3f;
            vel.z *= -0.3f;
            Hu3DModelObjPosGet(team->mdlId, "hook_a", &posA);
            Hu3DModelObjPosGet(team->mdlId, "hook_b", &posB);
            fn_1_D250(&team->player[0]->eff, posA, vel);
            fn_1_D250(&team->player[1]->eff, posB, vel);
            team->player[0]->effOn = 1;
            team->player[1]->effOn = 1;
        }
    }
    return 0;
}

void fn_1_963C(M744_COL *self, M744_COL *other, float depth)
{
    M744_TEAM *team;
    s32 i;
    float angle;

    team = self->arg;
    switch (other->unk30) {
        case 1:
            if ((u32)self->unk30 == 2) {
                float dx;
                float dz;
                dz = other->pos->z - self->pos->z;
                dx = other->pos->x - self->pos->x;
                angle = fn_1_atan2f(dx, dz);
                for (i = 0; i < 5; i++) {
                    team->col[i].delta.x -= 0.5f * depth * sin(angle);
                    team->col[i].delta.z -= 0.5f * depth * cos(angle);
                }
            }
            break;
        case 2:
            if ((u32)self->unk30 == 1) {
                float dx;
                float dz;
                dz = other->pos->z - self->pos->z;
                dx = other->pos->x - self->pos->x;
                angle = fn_1_atan2f(dx, dz);
                for (i = 0; i < 5; i++) {
                    team->col[i].delta.x -= 0.5f * depth * sin(angle);
                    team->col[i].delta.z -= 0.5f * depth * cos(angle);
                }
            }
            break;
        case 3:
            break;
    }
}

void fn_1_9978(M744_PLAYER *player)
{
    float timeA[30] = {
        10.0f, 32.0f, 10.0f, 32.0f, 10.0f, 32.0f, 10.0f, 32.0f, 10.0f, 32.0f,
        10.0f, 32.0f, 10.0f, 32.0f, 10.0f, 32.0f, 10.0f, 32.0f, 10.0f, 32.0f,
        10.0f, 32.0f, 10.0f, 32.0f, 10.0f, 32.0f, 10.0f, 32.0f, 10.0f, 32.0f,
    };
    float timeB[30] = {
        15.0f, 31.0f, 15.0f, 31.0f, 15.0f, 31.0f, 15.0f, 31.0f, 15.0f, 31.0f,
        15.0f, 31.0f, 15.0f, 31.0f, 15.0f, 31.0f, 15.0f, 31.0f, 15.0f, 31.0f,
        15.0f, 31.0f, 15.0f, 31.0f, 15.0f, 31.0f, 15.0f, 31.0f, 15.0f, 31.0f,
    };
    HuVecF pos;
    s16 motId;
    s32 i;
    float t;

    motId = Hu3DMotionIDGet(player->mdlId);
    switch (player->mode) {
        case 0:
            if (motId != player->mot[1] && player->mot[1] != Hu3DMotionShiftIDGet(player->mdlId)) {
                CharMotionShiftSet(player->charNo, player->mot[1], 0.0f, 10.0f, HU3D_MOTATTR_LOOP);
            }
            break;
        case 1:
            if (motId != player->mot[2] && player->mot[2] != Hu3DMotionShiftIDGet(player->mdlId)) {
                CharMotionShiftSet(player->charNo, player->mot[2], 0.0f, 10.0f, HU3D_MOTATTR_LOOP);
            }
            break;
        case 2:
            if (motId != player->mot[3] && player->mot[3] != Hu3DMotionShiftIDGet(player->mdlId)) {
                CharMotionShiftSet(player->charNo, player->mot[3], 0.0f, 10.0f, HU3D_MOTATTR_LOOP);
            }
            break;
    }
    if (player->charNo == 8) {
        return;
    }
    if (motId == player->mot[2]) {
        t = Hu3DMotionTimeGet(player->mdlId);
        if (t >= timeA[player->charNo * 2] && t < 1.0f + timeA[player->charNo * 2]) {
            Hu3DModelObjPosGet(player->mdlId, player->hookName2, &pos);
            fn_1_525C(pos, player->unk1C.y, player->charNo);
        }
        if (t >= timeA[player->charNo * 2 + 1] && t < 1.0f + timeA[player->charNo * 2 + 1]) {
            Hu3DModelObjPosGet(player->mdlId, player->hookName, &pos);
            fn_1_525C(pos, player->unk1C.y, player->charNo);
        }
    }
    if (motId == player->mot[3]) {
        t = Hu3DMotionTimeGet(player->mdlId);
        if (t >= timeB[player->charNo * 2] && t < 1.0f + timeB[player->charNo * 2]) {
            Hu3DModelObjPosGet(player->mdlId, player->hookName2, &pos);
            fn_1_525C(pos, player->unk1C.y, player->charNo);
        }
        if (t >= timeB[player->charNo * 2 + 1] && t < 1.0f + timeB[player->charNo * 2 + 1]) {
            Hu3DModelObjPosGet(player->mdlId, player->hookName, &pos);
            fn_1_525C(pos, player->unk1C.y, player->charNo);
        }
    }
    if (motId == player->mot[1] && player->effOn != 0) {
        t = Hu3DMotionTimeGet(player->mdlId);
        for (i = 0; i < 6; i++) {
            if (t >= 10.0f * i && t < 1.0f + 10.0f * i) {
                Hu3DModelObjPosGet(player->mdlId, player->hookName2, &pos);
                fn_1_525C(pos, player->unk1C.y, player->charNo);
                Hu3DModelObjPosGet(player->mdlId, player->hookName, &pos);
                fn_1_525C(pos, player->unk1C.y, player->charNo);
                break;
            }
        }
    }
}
