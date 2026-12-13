#include "REL/m786dll.h"
#pragma auto_inline on

float fn_1_12CE8(float angle);
void fn_1_13698(M786_WORK *game, M786_COM *com);
void fn_1_14518(M786_WORK *game, M786_COM *com);
void fn_1_15700(M786_WORK *game, M786_COM *com);
void fn_1_169F8(M786_WORK *game, M786_COM *com);
void fn_1_17104(M786_WORK *game, M786_COM *com);
void fn_1_18314(M786_WORK *game, M786_COM *com);
void fn_1_186D0(M786_WORK *game, M786_COM *com);
void fn_1_18EAC(M786_WORK *game, M786_COM *com);

void fn_1_128F4(M786_COM *com, s32 stkX, s32 stkY)
{
    com->stkX = stkX;
    com->stkY = stkY;
}

void fn_1_12900(M786_COM *com, float angle)
{
    s32 x;
    s32 y;

    y = -56.0 * cos(M_PI * angle / 180.0);
    x = 56.0 * sin(M_PI * angle / 180.0);
    com->stkX = x;
    com->stkY = y;
}

static inline void fn_1_12900_inl(M786_COM *com, float angle)
{
    s32 y;
    s32 x;

    y = -56.0 * cos(M_PI * angle / 180.0);
    x = 56.0 * sin(M_PI * angle / 180.0);
    com->stkX = x;
    com->stkY = y;
}

void fn_1_129CC(M786_COM *com, float angle)
{
    com->stkOn = 1;
    com->angle = angle;
}

void fn_1_129DC(M786_COM *com, HuVecF pos)
{
    HuVecF dir;
    float angle;
    float dist;

    VECSubtract(&pos, &com->player->mgp->actor->pos, &dir);
    dir.y = 0.0f;
    dist = VECMag(&dir);
    angle = fn_1_12CE8(HuAtan(dir.x, dir.z));
    if (dist < 25.0f) {
        com->stkOn = 0;
    }
    else {
        com->stkOn = 1;
        com->angle = angle;
    }
}

void fn_1_12AC4(M786_COM *com)
{
    com->stkOn = 0;
}

void fn_1_12AD0(M786_COM *com, s32 value)
{
    if (com->unk28 == 0) {
        com->unk28 = value;
    }
}

void fn_1_12AE4(M786_COM *com)
{
    if (com->stkOn == 1) {
        fn_1_12900_inl(com, com->angle);
    }
    else {
        fn_1_128F4(com, 0, 0);
    }
    switch (com->mode) {
        case 0:
            if (com->unk28 != 0) {
                if (com->player->mgp->motNo != 3) {
                    com->btnDown = 0x100;
                    if (com->unk28 == 2) {
                        fn_1_128F4(com, 0, 0);
                    }
                }
                else {
                    com->btnDown = 0;
                    com->unk28 = 0;
                    com->unk2C = 15;
                    com->mode = 0;
                }
                com->btn = 0x100;
            }
            break;
        case 1:
            com->unk2C--;
            if (com->unk2C == 0) {
                com->btn = 0;
                com->mode++;
            }
            break;
        case 2:
            if (com->ground == 1) {
                com->mode = 0;
            }
            break;
    }
}

s32 fn_1_12CB8(M786_COM *com)
{
    s32 result;

    if (com->mode == 2) {
        result = 1;
    }
    else {
        result = 0;
    }
    return result;
}

float fn_1_12CE8(float angle)
{
    while (angle >= 180.0f) {
        angle -= 360.0f;
    }
    while (angle < -180.0f) {
        angle += 360.0f;
    }
    return angle;
}

void fn_1_12D40(M786_COM *com)
{
    float angle;
    float oldAngle;
    float diff;

    angle = fn_1_12CE8(HuAtan(com->stkX, com->stkY));
    oldAngle = fn_1_12CE8(HuAtan(com->oldStkX, com->oldStkY));
    diff = fn_1_12CE8(oldAngle - angle);
    if (fabs(diff) > 90.0) {
        if (com->count < 8) {
            com->stkX = com->oldStkX;
            com->stkY = com->oldStkY;
        }
        else {
            com->count = 0;
            com->oldStkX = com->stkX;
            com->oldStkY = com->stkY;
        }
    }
    else {
        com->oldStkX = com->stkX;
        com->oldStkY = com->stkY;
    }
    com->count++;
}

#pragma dont_inline on
void fn_1_13080(M786_WORK *game, M786_COM *com)
{
    com->avoidNum = 0;
    fn_1_13698(game, com);
    fn_1_14518(game, com);
    fn_1_15700(game, com);
    fn_1_169F8(game, com);
    fn_1_17104(game, com);
}
#pragma dont_inline reset

M786_AVOID *fn_1_130F8(M786_COM *com, s16 bit, float angle, float range)
{
    if (com->avoidNum < 32) {
        com->avoid[com->avoidNum].angle = angle;
        com->avoid[com->avoidNum].range = range;
        com->avoid[com->avoidNum].min = fn_1_12CE8(angle - range);
        com->avoid[com->avoidNum].max = fn_1_12CE8(angle + range);
        com->avoid[com->avoidNum].bit = 1 << bit;
        com->avoid[com->avoidNum].unk2 = 0;
        com->avoid[com->avoidNum].unk3 = 0;
        com->avoidNum++;
        return &com->avoid[com->avoidNum - 1];
    }
    return NULL;
}

M786_AVOID *fn_1_132B8(M786_COM *com, s16 bit, float angle, float range)
{
    M786_AVOID *avoid = fn_1_130F8(com, bit, angle, range);
    if (avoid != NULL) {
        avoid->unk3 = 1;
    }
    return avoid;
}

M786_AVOID *fn_1_134A4(M786_COM *com, s16 bit, float angle, float range)
{
    M786_AVOID *avoid = fn_1_130F8(com, bit, angle, range);
    if (avoid != NULL) {
        avoid->unk3 = 1;
        avoid->unk2 = 1;
    }
    return avoid;
}

void fn_1_13698(M786_WORK *game, M786_COM *com)
{
    HuVecF pos;

    pos = com->player->mgp->actor->pos;
    if (pos.x > 429.0f) {
        fn_1_130F8(com, 0, 90.0f, 90.0f);
        fn_1_132B8(com, 7, -90.0f, 90.0f);
    }
    if (pos.x < -429.0f) {
        fn_1_130F8(com, 0, -90.0f, 90.0f);
        fn_1_132B8(com, 7, 90.0f, 90.0f);
    }
    if (pos.z > 429.0f) {
        fn_1_130F8(com, 0, 0.0f, 90.0f);
        fn_1_132B8(com, 7, -180.0f, 90.0f);
    }
    if (pos.z < -429.0f) {
        fn_1_130F8(com, 0, -180.0f, 90.0f);
        fn_1_132B8(com, 7, 0.0f, 90.0f);
    }
}

void fn_1_14518(M786_WORK *game, M786_COM *com)
{
    s32 i;
    M786_OBJ *obj;
    float angle;
    float dist;
    float rot;
    float diff;
    float x;
    float z;
    float angleL;
    float angleR;
    HuVecF dir;

    for (i = 0; i < 12; i++) {
        obj = &game->obj[i];
        if (obj->type == 1 && obj->state == 1) {
            VECSubtract(&obj->pos, &com->player->mgp->actor->pos, &dir);
            dir.y = 0.0f;
            dist = VECMag(&dir);
            angle = fn_1_12CE8(HuAtan(dir.x, dir.z));
            rot = fn_1_12CE8(obj->rot.y);
            diff = fabs(fn_1_12CE8(180.0f + angle - rot));
            x = dist * HuSin(diff);
            z = dist * HuCos(diff);
            if (x < 170.0f && fabs(diff) < 90.0 && z < 230.0f) {
                angleL = fn_1_12CE8(rot - 67.5f);
                angleR = fn_1_12CE8(67.5f + rot);
                if (fabs(fn_1_12CE8(angle - angleL)) < fabs(fn_1_12CE8(angle - angleR))) {
                    fn_1_130F8(com, 1, angleL, 142.5f);
                }
                else {
                    fn_1_130F8(com, 1, angleR, 142.5f);
                }
                fn_1_132B8(com, 8, fn_1_12CE8(rot - 90.0f), 30.0f);
                fn_1_132B8(com, 8, fn_1_12CE8(90.0f + rot), 30.0f);
            }
            if (dist < 170.0f) {
                fn_1_130F8(com, 2, angle, 90.0f);
                fn_1_132B8(com, 8, fn_1_12CE8(180.0f + angle), 30.0f);
            }
        }
    }
}

void fn_1_15700(M786_WORK *game, M786_COM *com)
{
    s32 i;
    M786_OBJ *obj;
    float angle;
    float dist;
    float rot;
    float diff;
    float x;
    float z;
    HuVecF dir;

    for (i = 0; i < 12; i++) {
        obj = &game->obj[i];
        if (obj->type == 3 && obj->state < 2) {
            VECSubtract(&obj->pos, &com->player->mgp->actor->pos, &dir);
            dir.y = 0.0f;
            dist = VECMag(&dir);
            angle = fn_1_12CE8(HuAtan(dir.x, dir.z));
            rot = fn_1_12CE8(obj->rot.y);
            diff = fabs(fn_1_12CE8(180.0f + angle - rot));
            x = dist * HuSin(diff);
            z = dist * HuCos(diff);
            if (x < 110.0f && fabs(diff) < 90.0 && z < 320.0f) {
                fn_1_130F8(com, 3, rot, 75.0f);
                fn_1_130F8(com, 3, fn_1_12CE8(180.0f + rot), 75.0f);
                fn_1_132B8(com, 9, fn_1_12CE8(90.0f + rot), 10.0f);
                fn_1_132B8(com, 9, fn_1_12CE8(rot - 90.0f), 10.0f);
            }
            if (dist < 170.0f) {
                fn_1_130F8(com, 4, angle, 60.0f);
                if (com->ground == 1) {
                    fn_1_134A4(com, 9, fn_1_12CE8(180.0f + angle), 15.0f);
                }
            }
        }
        if (obj->type == 3 && obj->state == 2) {
            VECSubtract(&obj->pos, &com->player->mgp->actor->pos, &dir);
            dir.y = 0.0f;
            dist = VECMag(&dir);
            angle = fn_1_12CE8(HuAtan(dir.x, dir.z));
            if (dist < 180.0f) {
                fn_1_130F8(com, 5, angle, 90.0f);
            }
        }
    }
}

void fn_1_169F8(M786_WORK *game, M786_COM *com)
{
    HuVecF pos;
    s32 i;
    M786_OBJ *obj;
    M786_AVOID *avoid;

    pos = com->player->mgp->actor->pos;
    for (i = 0; i < 12; i++) {
        obj = &game->obj[i];
        if (obj->type == 2 && obj->state < 2 && fabs(pos.x - obj->pos.x) < 190.0) {
            fn_1_130F8(com, 6, (pos.x < obj->pos.x) ? 90.0f : -90.0f, 90.0f);
            fn_1_132B8(com, 11, (pos.x < obj->pos.x) ? -90.0f : 90.0f, 0.0f);
            avoid = fn_1_132B8(com, 11, (pos.x < obj->pos.x) ? 90.0f : -90.0f, 0.0f);
            if (avoid != NULL) {
                avoid->unk2 = 2;
            }
        }
    }
}

void fn_1_17104(M786_WORK *game, M786_COM *com)
{
    M786_OBJ2 *obj;
    s32 i;
    s32 best;
    float angle;
    float dist;
    float minDist;
    float bestAngle;
    HuVecF dir;
    M786_AVOID *avoid;

    best = -1;
    minDist = 10000.0f;
    for (i = 0; i < 4; i++) {
        obj = &game->obj2[i];
        if (obj->type == 2) {
            VECSubtract(&obj->pos, &com->player->mgp->actor->pos, &dir);
            dir.y = 0.0f;
            angle = fn_1_12CE8(HuAtan(dir.x, dir.z));
            dist = VECMag(&dir);
            if (dist < minDist) {
                minDist = dist;
                bestAngle = angle;
                best = i;
            }
        }
    }
    if (best != -1) {
        avoid = fn_1_130F8(com, 12, bestAngle, 0.0f);
        avoid->range = minDist;
    }
}

s32 fn_1_1748C(M786_COM *com, u16 mask)
{
    M786_AVOID *avoid;
    s32 i;
    s32 result;

    result = 0;
    for (avoid = com->avoid, i = 0; i < com->avoidNum; avoid++, i++) {
        if (avoid->bit & mask) {
            result = 1;
            break;
        }
    }
    return result;
}

M786_AVOID *fn_1_174F4(M786_COM *com, u16 mask)
{
    M786_AVOID *result;
    s32 i;

    result = NULL;
    for (i = 0; i < com->avoidNum; i++) {
        if (com->avoid[i].bit & mask) {
            result = &com->avoid[i];
            break;
        }
    }
    return result;
}

s32 fn_1_1796C(float angle, float min, float max);

s32 fn_1_1755C(M786_COM *com, float angle, float *out, u16 mask)
{
    M786_AVOID *avoid;
    s32 i;
    M786_AVOID *avoid2;
    s32 num;
    s32 j;
    s32 okMin;
    s32 okMax;
    s32 okAngle;
    s32 best;
    s32 hit;
    float diff;
    float minDiff;
    struct {
        float angle;
        float value;
    } cand[32];

    hit = 0;
    for (avoid = com->avoid, i = 0; i < com->avoidNum; avoid++, i++) {
        if ((avoid->bit & mask) && avoid->unk3 == 0 && fn_1_1796C(angle, avoid->min, avoid->max) == 1) {
            hit = 1;
            break;
        }
    }
    if (!hit) {
        *out = angle;
        return 1;
    }
    num = 0;
    for (avoid = com->avoid, i = 0; i < com->avoidNum; avoid++, i++) {
        if ((avoid->bit & mask) && avoid->unk3 == 1) {
            okMin = 1;
            okMax = 1;
            okAngle = 1;
            avoid2 = com->avoid;
            if (avoid->unk2 == 0) {
                for (j = 0; j < com->avoidNum; avoid2++, j++) {
                    if ((avoid2->bit & mask) && avoid2->unk3 == 0) {
                        if (okMin == 1 && fn_1_1796C(avoid->min, avoid2->min, avoid2->max) == 1) {
                            okMin = 0;
                        }
                        if (okMax == 1 && fn_1_1796C(avoid->max, avoid2->min, avoid2->max) == 1) {
                            okMax = 0;
                        }
                        if (okAngle == 1 && fn_1_1796C(avoid->angle, avoid2->min, avoid2->max) == 1) {
                            okAngle = 0;
                        }
                    }
                }
            }
            if (okMin == 1) {
                cand[num].angle = avoid->min;
                cand[num].value = avoid->unk2;
                num++;
            }
            if (okMax == 1) {
                cand[num].angle = avoid->max;
                cand[num].value = avoid->unk2;
                num++;
            }
            if (okAngle == 1) {
                cand[num].angle = avoid->angle;
                cand[num].value = avoid->unk2;
                num++;
            }
        }
    }
    if (num == 0) {
        *out = angle;
        return 0;
    }
    minDiff = 10000.0f;
    for (i = 0; i < num; i++) {
        diff = fabs(fn_1_12CE8(angle - cand[i].angle));
        if (diff < minDiff) {
            minDiff = diff;
            best = i;
        }
    }
    *out = cand[best].angle;
    return 1.0f + cand[best].value;
}

s32 fn_1_1796C(float angle, float min, float max)
{
    s32 result;

    result = 0;
    if (min > max) {
        max += 360.0f;
    }
    if (min < angle && angle < max) {
        result = 1;
    }
    angle += 360.0f;
    if (min < angle && angle < max) {
        result = 1;
    }
    return result;
}

s32 fn_1_179D8(M786_WORK *game)
{
    s32 result;
    M786_KOOPA *sub;

    result = 0;
    sub = &game->koopa[0];
    if (sub->mode == 3 || sub->mode == 5 || sub->mode == 4) {
        result = 1;
    }
    return result;
}

s32 fn_1_17A28(M786_WORK *game, M786_COM *com, float range)
{
    s32 result;
    s32 i;
    M786_OBJ *obj;
    HuVecF dir;

    result = 0;
    for (i = 0; i < 12; i++) {
        obj = &game->obj[i];
        if (obj->type == 2) {
            result = 1;
            break;
        }
        if (obj->type == 1 && obj->state == 1 && obj->pos.x < 550.0f && obj->pos.x > -550.0f && obj->pos.z < 550.0f
            && obj->pos.z > -550.0f) {
            VECSubtract(&obj->pos, &com->player->mgp->actor->pos, &dir);
            dir.y = 0.0f;
            if (VECMag(&dir) < range) {
                result = 1;
                break;
            }
        }
        if (obj->type == 3 && obj->pos.x < 550.0f && obj->pos.x > -550.0f && obj->pos.z < 550.0f && obj->pos.z > -550.0f) {
            VECSubtract(&obj->pos, &com->player->mgp->actor->pos, &dir);
            dir.y = 0.0f;
            if (VECMag(&dir) < range) {
                result = 1;
                break;
            }
        }
    }
    return result;
}

void fn_1_17C2C(M786_WORK *game, M786_COM *com)
{
    com->stkX = 0;
    com->stkY = 0;
    com->oldStkX = 0;
    com->oldStkY = 0;
    com->btnDown = 0;
    com->btn = 0;
    com->count = 30;
    com->unk28 = 0;
    com->mode = 0;
    com->unk2C = 0;
    com->stkOn = 0;
    com->angle = 0.0f;
    if (game->practice == 1) {
        com->state = (frandmod(10) < 5) ? 2 : 0;
    }
    else {
        com->state = 2;
    }
    com->unk2C8 = 0;
    com->unk2C4 = 0;
}

void fn_1_17D18(M786_WORK *game, M786_COM *com)
{
    if (com->player->com == 1) {
        return;
    }
    com->ground = (com->player->mgp->actor->colGroundAttr & 0x407F) ? 1 : 0;
    fn_1_13080(game, com);
    com->unk2E4 = 0;
    if ((game->practice == 1 || game->round == 0) && game->meter.count >= 60) {
        com->unk2E4 = 1;
    }
    switch (com->state) {
        case 0:
            fn_1_18314(game, com);
            break;
        case 1:
            fn_1_186D0(game, com);
            break;
        case 2:
            fn_1_18EAC(game, com);
            break;
    }
    fn_1_12AE4(com);
    fn_1_12D40(com);
    MgPlayerPadSet(com->player->mgp, com->stkX, com->stkY, com->btnDown, com->btn);
}

void fn_1_18314(M786_WORK *game, M786_COM *com)
{
    s32 flag;
    s32 hasX;
    float dist;
    float angle;

    flag = fn_1_179D8(game);
    hasX = fn_1_1748C(com, 0x7E);
    if ((hasX == 1 || flag == 1) && com->unk2E4 == 0) {
        com->state = 1;
        com->unk2C4 = 0;
    }
    else {
        switch (com->unk2C4) {
            case 0:
                dist = frandmod(10) * 30 + 100;
                angle = frandmod(360);
                com->target.x = dist * sin(M_PI * angle / 180.0);
                com->target.z = dist * cos(M_PI * angle / 180.0);
                com->target.y = 0.0f;
                com->unk2C4 = 1;
            case 1:
                fn_1_129DC(com, com->target);
                if (com->stkOn == 0) {
                    if (com->unk2E4 == 0) {
                        com->unk2C8 = frandmod(60) + 30;
                    }
                    else {
                        com->unk2C8 = 1;
                    }
                }
                break;
            case 2:
                if (com->unk2C8 != 0) {
                    com->unk2C8--;
                    if (com->unk2C8 == 0) {
                        if (com->unk2E4 == 0) {
                            com->state = 2;
                        }
                        com->unk2C4 = 0;
                    }
                }
                break;
        }
    }
}

void fn_1_186D0(M786_WORK *game, M786_COM *com)
{
    s32 result;
    s32 flag;
    s32 near;
    M786_AVOID *avoid;
    float angle;

    result = 0;
    flag = 0;
    near = 0;
    flag = fn_1_179D8(game);
    near = fn_1_17A28(game, com, 500.0f);
    result = fn_1_1748C(com, 0x7E);
    avoid = fn_1_174F4(com, 0x1000);
    com->unk2D8 = com->stkOn;
    switch (com->unk2C4) {
        case 0:
        case 2:
        case 4:
            if (avoid != NULL && result == 0 && flag == 0 && near == 0) {
                if (frandmod(4) != 0 && com->unk2E4 == 0) {
                    com->state = 2;
                    com->unk2C4 = 0;
                }
                else {
                    com->state = 0;
                    com->unk2C4 = 0;
                }
                break;
            }
            fn_1_12AC4(com);
            if (result == 1) {
                result = fn_1_1755C(com, com->angle, &angle, 0xFFF);
                if (result != 0) {
                    if (result >= 2) {
                        fn_1_12AD0(com, result - 1);
                    }
                    com->angle = angle;
                }
                else {
                    result = fn_1_1755C(com, com->angle, &angle, 0x81);
                    if (result != 0) {
                        com->angle = angle;
                    }
                }
                fn_1_129CC(com, com->angle);
                com->unk2C4 = 0;
                com->unk2C8++;
            }
            else if (com->unk2C4 != 4 && near == 0) {
                com->target = (HuVecF) { 0.0f, 0.0f, 0.0f };
                com->target.x = frandmod(10) * 10 - 50.0f;
                com->target.z = frandmod(20) * 10 - 100.0f;
                if (game->koopa[0].mode != 4) {
                    if (com->unk2C4 == 0) {
                        com->target.x += 0.8 * game->koopa[0].pos.x;
                    }
                    else {
                        com->target.x -= 0.8 * game->koopa[0].pos.x;
                    }
                }
                com->unk2C4++;
                com->unk2C8 = 0;
            }
            else if (com->player->mgp->actor->pos.x < -293.4) {
                if (com->angle > -135.0f && com->angle < -45.0f) {
                    com->angle = fn_1_12CE8(180.0f + com->angle);
                }
            }
            else if (com->player->mgp->actor->pos.x > 293.4) {
                if (com->angle > 45.0f && com->angle < 135.0f) {
                    com->angle = fn_1_12CE8(180.0f + com->angle);
                }
            }
            break;
        case 1:
        case 3:
            if (result == 1) {
                com->unk2C4++;
            }
            else {
                fn_1_129DC(com, com->target);
                if (com->stkOn == 0) {
                    com->unk2C4++;
                }
            }
            break;
    }
    if (com->stkOn == 1) {
        if (com->unk2D8 == 0) {
            com->unk2DC = 0;
            com->unk2E0 = 0;
        }
        else {
            com->unk2DC++;
        }
    }
    if (com->stkOn == 0) {
        if (com->unk2E0 != 0) {
            com->unk2E0--;
            com->unk2DC++;
            fn_1_129CC(com, com->angle);
        }
        else if (com->unk2DC < 5) {
            com->unk2E0 = 15;
            com->unk2DC++;
            fn_1_129CC(com, com->angle);
        }
    }
}

void fn_1_18EAC(M786_WORK *game, M786_COM *com)
{
    M786_AVOID *avoid;
    s32 flag;
    s32 near;
    s32 hasX;

    flag = 0;
    near = 0;
    hasX = 0;
    avoid = fn_1_174F4(com, 0x1000);
    hasX = fn_1_1748C(com, 0x7E);
    flag = fn_1_179D8(game);
    near = fn_1_17A28(game, com, 300.0f);
    if (avoid == NULL || hasX == 1 || flag == 1) {
        if (avoid == NULL) {
            if (com->unk2E4 == 0) {
                com->state = 1;
                com->unk2C4 = 0;
            }
            else {
                com->state = 0;
                com->unk2C4 = 0;
            }
            return;
        }
        if (avoid->range > 360.0f) {
            com->state = 1;
            com->unk2C4 = 0;
            return;
        }
    }
    if (near == 1) {
        fn_1_12AC4(com);
        return;
    }
    switch (com->unk2C4) {
        case 0:
            fn_1_129CC(com, avoid->angle);
            if (avoid->range < 105.0f) {
                fn_1_12AD0(com, 1);
            }
            if (avoid->range < 37.5f) {
                fn_1_12AC4(com);
                com->unk2C4 = 1;
            }
            break;
        case 1:
            if (com->ground == 1) {
                if (frandmod(10) < 5) {
                    com->state = 0;
                    com->unk2C4 = 0;
                }
                else {
                    com->unk2C4 = 0;
                }
            }
            break;
    }
}
