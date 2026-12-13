#include "REL/nomath.h"
#include "REL/m729dll.h"

static inline void fn_1_94D8_inl(M729_COM *com, float angle)
{
    s32 y;
    s32 x;

    y = -56.0 * cos(M_PI * angle / 180.0);
    x = 56.0 * sin(M_PI * angle / 180.0);
    com->stkX = x;
    com->stkY = y;
}

void fn_1_9328(M729_GAME *game, M729_COM *com)
{
    s32 time[4] = { 180, 120, 60, 30 };

    com->timer = time[com->dif];
}

void fn_1_9370(M729_GAME *game)
{
    M729_COM *com = game->unk1E4->com;
    s32 n;
    s32 time;
    s32 result;
    s32 timeTbl[4][2] = { { 180, 120 }, { 90, 120 }, { 60, 60 }, { 60, 30 } };
    s32 typeTbl[3] = { 3, 1, 2 };
    s32 randTbl[4] = { 3, 3, 4, 5 };

    com->timer--;
    if (com->timer == 0) {
        n = frandmod(randTbl[com->dif]);
        if (n > 2) {
            n = 2;
        }
        result = fn_1_6FE8(game, typeTbl[n]);
        if (result == 1) {
            time = frandmod(timeTbl[com->dif][0]) + timeTbl[com->dif][1];
        }
        else {
            time = 1;
        }
        com->timer = time;
    }
}

void fn_1_94CC(M729_COM *com, s32 stkX, s32 stkY)
{
    com->stkX = stkX;
    com->stkY = stkY;
}

void fn_1_94D8(M729_COM *com, float angle)
{
    s32 x;
    s32 y;

    y = -56.0 * cos(M_PI * angle / 180.0);
    x = 56.0 * sin(M_PI * angle / 180.0);
    com->stkX = x;
    com->stkY = y;
}

void fn_1_95A4(M729_COM *com, float angle)
{
    com->stkOn = 1;
    com->angle = angle;
}

void fn_1_95B4(M729_COM *com, HuVecF pos)
{
    HuVecF dir;
    float angle;
    float dist;

    VECSubtract(&pos, &com->player->mgp->actor->pos, &dir);
    dir.y = 0.0f;
    dist = VECMag(&dir);
    angle = fn_1_98C0(HuAtan(dir.x, dir.z));
    if (dist < 25.0f) {
        com->stkOn = 0;
    }
    else {
        com->stkOn = 1;
        com->angle = angle;
    }
}

void fn_1_969C(M729_COM *com)
{
    com->stkOn = 0;
}

void fn_1_96A8(M729_COM *com, s32 value)
{
    if (com->unk170 == 0) {
        com->unk170 = value;
    }
}

void fn_1_96BC(M729_COM *com)
{
    if (com->stkOn == 1) {
        fn_1_94D8_inl(com, com->angle);
    }
    else {
        fn_1_94CC(com, 0, 0);
    }
    switch (com->mode) {
        case 0:
            if (com->unk170 != 0) {
                if (com->player->mgp->motNo != 3) {
                    com->btnDown = 0x100;
                    if (com->unk170 == 2) {
                        fn_1_94CC(com, 0, 0);
                    }
                }
                else {
                    com->btnDown = 0;
                    com->unk170 = 0;
                    com->unk174 = 15;
                    com->mode = 0;
                }
                com->btn = 0x100;
            }
            break;
        case 1:
            com->unk174--;
            if (com->unk174 == 0) {
                com->btn = 0;
                com->mode++;
            }
            break;
        case 2:
            if (com->unk16C == 1) {
                com->mode = 0;
            }
            break;
    }
}

s32 fn_1_9890(M729_COM *com)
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

float fn_1_98C0(float angle)
{
    while (angle >= 180.0f) {
        angle -= 360.0f;
    }
    while (angle < -180.0f) {
        angle += 360.0f;
    }
    return angle;
}

void fn_1_9918(M729_COM *com)
{
    float angle;
    float oldAngle;
    float diff;

    angle = fn_1_98C0(HuAtan(com->stkX, com->stkY));
    oldAngle = fn_1_98C0(HuAtan(com->oldStkX, com->oldStkY));
    diff = fn_1_98C0(oldAngle - angle);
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

void fn_1_9C58(M729_GAME *game, M729_COM *com)
{
    com->avoidNum = 0;
    fn_1_9E34(game, com);
    fn_1_A5DC(game, com);
    fn_1_A900(game, com);
    fn_1_B468(game, com);
}

void fn_1_9CC4(M729_COM *com, s16 bit, float angle, float range)
{
    com->avoid[com->avoidNum].angle = angle;
    com->avoid[com->avoidNum].range = range;
    com->avoid[com->avoidNum].min = fn_1_98C0(angle - range);
    com->avoid[com->avoidNum].max = fn_1_98C0(angle + range);
    com->avoid[com->avoidNum].bit = 1 << bit;
    com->avoidNum++;
}

void fn_1_9E34(M729_GAME *game, M729_COM *com)
{
    float angle;
    float minAngle;
    float dist;
    float minDist;
    s32 i;
    float centerDist;
    float centerAngle;
    HuVecF dir;
    Mtx rot;

    angle = 45.0f + game->stage.rot;
    while (angle >= 90.0f) {
        angle -= 90.0f;
    }
    while (angle < 0.0f) {
        angle += 90.0f;
    }
    minDist = 10000.0f;
    for (i = 0; i < 4; i++) {
        HuVecF pos = { 0.0f, 0.0f, 297.0f };

        MTXRotDeg(rot, 'Y', angle);
        MTXMultVec(rot, &pos, &pos);
        VECSubtract(&pos, &com->player->mgp->actor->pos, &dir);
        dir.y = 0.0f;
        dist = VECMag(&dir);
        if (dist < minDist) {
            minAngle = fn_1_98C0(HuAtan(dir.x, dir.z));
            minDist = dist;
        }
        angle += 90.0f;
    }
    if (minDist < 100.0f) {
        fn_1_9CC4(com, 1, minAngle, 80.0f);
    }
    dir = com->player->mgp->actor->pos;
    dir.y = 0.0f;
    centerDist = VECMag(&dir);
    if (centerDist > 429.0f) {
        centerAngle = fn_1_98C0(HuAtan(dir.x, dir.z));
        if (centerDist > 444.0f) {
            fn_1_9CC4(com, 0, centerAngle, 150.0f);
        }
        else {
            fn_1_9CC4(com, 0, centerAngle, 91.0f);
        }
    }
}

void fn_1_A5DC(M729_GAME *game, M729_COM *com)
{
    s32 i;
    M729_PLAYER *player;
    HuVecF dir;
    float dist;

    for (i = 0; i < 3; i++) {
        player = game->unk1E8[i];
        if (player->no == com->player->no) {
            continue;
        }
        if (player->unk48 == 1) {
            continue;
        }
        VECSubtract(&player->mgp->actor->pos, &com->player->mgp->actor->pos, &dir);
        dir.y = 0.0f;
        dist = VECMag(&dir);
        if (dist < 125.0f) {
            fn_1_9CC4(com, 2, fn_1_98C0(HuAtan(dir.x, dir.z)), 75.0f);
        }
    }
}

void fn_1_A900(M729_GAME *game, M729_COM *com)
{
    s32 i;
    M729_OBJ *obj;
    float angle;
    float dist;
    float rot;
    float diff;
    float x;
    float z;
    float angleL;
    float angleR;
    HuVecF dir;

    for (i = 0; i < 2; i++) {
        obj = &game->obj[i];
        if (obj->type != 4 && obj->type != 5) {
            continue;
        }
        VECSubtract(&obj->pos, &com->player->mgp->actor->pos, &dir);
        dir.y = 0.0f;
        dist = VECMag(&dir);
        angle = fn_1_98C0(HuAtan(dir.x, dir.z));
        if (obj->type == 4) {
            rot = fn_1_98C0(obj->rot + obj->rotOfs);
            diff = fabs(fn_1_98C0(180.0f + angle - rot));
            x = dist * HuSin(diff);
            z = dist * HuCos(diff);
            if (x < 145.0f && fabs(diff) < 90.0 && z < 320.0f) {
                angleL = fn_1_98C0(rot - 45.0f);
                angleR = fn_1_98C0(45.0f + rot);
                if (fabs(fn_1_98C0(angle - angleL)) < fabs(fn_1_98C0(angle - angleR))) {
                    fn_1_9CC4(com, 3, angleL, 90.0f);
                }
                else {
                    fn_1_9CC4(com, 3, angleR, 90.0f);
                }
            }
            if (dist < 170.0f) {
                fn_1_9CC4(com, 4, angle, 90.0f);
            }
        }
        else if (dist < 300.0f) {
            fn_1_9CC4(com, 5, angle, 90.0f);
        }
    }
}

void fn_1_B468(M729_GAME *game, M729_COM *com)
{
    s32 i;
    M729_OBJ2 *obj;
    float angle;
    float dist;
    float rot;
    float diff;
    float x;
    float z;
    float angleL;
    float angleR;
    HuVecF dir;

    for (i = 0; i < 2; i++) {
        obj = &game->obj2[i];
        if (obj->type != 3) {
            continue;
        }
        VECSubtract(&obj->pos, &com->player->mgp->actor->pos, &dir);
        dir.y = 0.0f;
        dist = VECMag(&dir);
        angle = fn_1_98C0(HuAtan(dir.x, dir.z));
        rot = obj->rot;
        diff = fabs(fn_1_98C0(180.0f + angle - rot));
        x = dist * HuSin(diff);
        z = dist * HuCos(diff);
        if (x < 200.0f && fabs(diff) < 90.0 && z < 425.0f) {
            angleL = fn_1_98C0(rot - 67.5);
            angleR = fn_1_98C0(67.5 + rot);
            if (fabs(fn_1_98C0(angle - angleL)) < fabs(fn_1_98C0(angle - angleR))) {
                fn_1_9CC4(com, 6, angleL, 142.5f);
            }
            else {
                fn_1_9CC4(com, 6, angleR, 142.5f);
            }
        }
        if (dist < 250.0f) {
            fn_1_9CC4(com, 7, angle, 90.0f);
        }
    }
}

s32 fn_1_BDA8(M729_COM *com, u16 mask)
{
    M729_AVOID *avoid;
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

void fn_1_BE10(M729_COM *com, u16 mask)
{
    M729_AVOID *avoid;
    s32 i;

    for (avoid = com->avoid, i = 0; i < com->avoidNum; avoid++, i++) {
        if (avoid->bit & mask) {
            avoid->bit = 0;
        }
    }
}

s32 fn_1_BE68(M729_COM *com, float angle, float *out, u16 mask)
{
    M729_AVOID *avoid;
    s32 i;
    M729_AVOID *avoid2;
    s32 num;
    s32 j;
    s32 okMin;
    s32 okMax;
    s32 hit;
    s32 best;
    float diff;
    float minDiff;
    float cand[32];

    hit = 0;
    for (avoid = com->avoid, i = 0; i < com->avoidNum; avoid++, i++) {
        if ((avoid->bit & mask) && fn_1_C140(angle, avoid->min, avoid->max) == 1) {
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
        if (avoid->bit & mask) {
            okMin = 1;
            okMax = 1;
            for (avoid2 = com->avoid, j = 0; j < com->avoidNum; avoid2++, j++) {
                if (avoid->bit & mask) {
                    if (okMin == 1 && fn_1_C140(avoid->min, avoid2->min, avoid2->max) == 1) {
                        okMin = 0;
                    }
                    if (okMax == 1 && fn_1_C140(avoid->max, avoid2->min, avoid2->max) == 1) {
                        okMax = 0;
                    }
                }
            }
            if (okMin == 1) {
                cand[num] = avoid->min;
                num++;
            }
            if (okMax == 1) {
                cand[num] = avoid->max;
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
        diff = fabs(fn_1_98C0(angle - cand[i]));
        if (diff < minDiff) {
            minDiff = diff;
            best = i;
        }
    }
    *out = cand[best];
    return 1;
}

s32 fn_1_C140(float angle, float min, float max)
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

s32 fn_1_C1AC(M729_GAME *game, M729_COM *com, HuVecF *out)
{
    s32 result;
    s32 num;
    M729_OBJ *obj;
    s32 i;
    HuVecF pos[2];
    HuVecF dir;
    float dist[2];

    result = 0;
    num = 0;
    for (i = 0; i < 2; i++) {
        obj = &game->obj[i];
        if (obj->type == 4) {
            VECScale(&obj->dir, &pos[num], 35.0f);
            VECAdd(&obj->pos, &pos[num], &pos[num]);
            VECSubtract(&pos[num], &com->player->mgp->actor->pos, &dir);
            dir.y = 0.0f;
            dist[num] = VECMag(&dir);
            num++;
        }
    }
    switch (num) {
        case 0:
            break;
        case 1:
            *out = pos[0];
            if (VECMag(out) < 454.0f) {
                result = 1;
            }
            break;
        case 2:
            if (dist[0] < dist[1]) {
                *out = pos[0];
            }
            else {
                *out = pos[1];
            }
            if (VECMag(out) < 454.0f) {
                result = 1;
            }
            break;
    }
    return result;
}

void fn_1_C36C(M729_GAME *game, M729_COM *com)
{
    com->stkX = 0;
    com->stkY = 0;
    com->oldStkX = 0;
    com->oldStkY = 0;
    com->btnDown = 0;
    com->btn = 0;
    com->count = 30;
    com->unk170 = 0;
    com->mode = 0;
    com->unk174 = 0;
    com->stkOn = 0;
    com->angle = 0.0f;
    com->unk198 = 0.0f;
    com->timer = 0;
    com->unk188 = 0;
}

void fn_1_C3F8(M729_GAME *game, M729_COM *com)
{
    if (com->player->unk48 == 1) {
        return;
    }
    com->unk16C = (com->player->mgp->actor->colGroundAttr & 0x407F) ? 1 : 0;
    fn_1_9C58(game, com);
    fn_1_CA34(game, com);
    switch (com->state) {
        case 1:
            fn_1_DB1C(game, com);
            break;
        case 0:
            fn_1_DC44(game, com);
            break;
        case 2:
            fn_1_D4F4(game, com);
            break;
    }
    fn_1_96BC(com);
    fn_1_9918(com);
    MgPlayerPadSet(com->player->mgp, com->stkX, com->stkY, com->btnDown, com->btn);
}

s32 fn_1_C9CC(M729_GAME *game)
{
    s32 num;
    s32 i;

    num = 0;
    for (i = 0; i < 2; i++) {
        if (game->obj[i].type == 4) {
            num++;
        }
        if (game->obj2[i].type == 3) {
            num++;
        }
    }
    return num;
}

void fn_1_CA34(M729_GAME *game, M729_COM *com)
{
    s32 hit;
    s32 block;
    s32 num;

    if (com->timer == 0) {
        hit = fn_1_BDA8(com, 3);
        block = fn_1_BDA8(com, 0xD8);
        switch (com->dif) {
            case 0:
            case 1:
                if (com->unk16C != 0) {
                    com->state = frandmod(2);
                    com->unk188 = 0;
                    com->timer = frandmod(90) + 60;
                }
                break;
            case 2:
                if ((com->state != 2 || com->unk188 != 1) && com->unk16C != 0) {
                    com->state = frandmod(3);
                    com->unk188 = 0;
                    com->timer = frandmod(90) + 60;
                }
                break;
            case 3:
                if ((com->state != 2 || com->unk188 != 1) && com->unk16C != 0) {
                    com->state = frandmod(3);
                    com->unk188 = 0;
                    com->timer = frandmod(120) + 60;
                }
                break;
        }
    }
    if (com->timer != 0) {
        com->timer--;
    }
    num = fn_1_C9CC(game);
    switch (com->dif) {
        case 0:
            fn_1_BE10(com, 8);
            fn_1_BE10(com, 0x40);
        case 1:
            if (num >= 3) {
                fn_1_BE10(com, 8);
                if (com->unk16C == 0) {
                    fn_1_BE10(com, 1);
                }
            }
            if (num >= 2) {
                fn_1_BE10(com, 0xC0);
                fn_1_BE10(com, 0x10);
            }
            if (com->unk16C == 0) {
                fn_1_BE10(com, 0x40);
                fn_1_BE10(com, 0x80);
                fn_1_BE10(com, 2);
            }
            break;
        case 2:
            if (num >= 4) {
                fn_1_BE10(com, 0x40);
                fn_1_BE10(com, 8);
                fn_1_BE10(com, 1);
            }
            if (num >= 3) {
                if (com->unk16C == 0) {
                    fn_1_BE10(com, 1);
                }
                fn_1_BE10(com, 0x80);
                fn_1_BE10(com, 0x10);
                fn_1_BE10(com, 2);
            }
            if (num >= 2 && com->unk16C == 0) {
                fn_1_BE10(com, 0x40);
                fn_1_BE10(com, 8);
            }
            break;
        case 3:
            if (num >= 4) {
                fn_1_BE10(com, 8);
                if (com->unk16C == 0) {
                    fn_1_BE10(com, 0x10);
                }
            }
            if (num >= 3) {
                fn_1_BE10(com, 0x40);
                if (com->unk16C == 0) {
                    fn_1_BE10(com, 2);
                }
            }
            if (num >= 2 && com->unk16C == 0) {
                fn_1_BE10(com, 0x80);
            }
            break;
    }
}

void fn_1_D4F4(M729_GAME *game, M729_COM *com)
{
    s32 hit;
    s32 block;
    HuVecF pos;

    switch (com->unk188) {
        case 0:
            hit = fn_1_BDA8(com, 8);
            block = fn_1_BDA8(com, 0xD0);
            if (hit == 1 && block == 0) {
                hit = fn_1_C1AC(game, com, &pos);
                if (hit == 1) {
                    fn_1_96A8(com, 2);
                    com->target = pos;
                    com->unk188++;
                }
                else {
                    fn_1_BE68(com, com->unk198, &com->unk198, 0xFF);
                    fn_1_95A4(com, com->unk198);
                }
            }
            else {
                hit = fn_1_BDA8(com, 0xD8);
                block = fn_1_BDA8(com, 3);
                if (hit == 1) {
                    fn_1_BE68(com, com->unk198, &com->unk198, 0xFF);
                    fn_1_96A8(com, 1);
                    fn_1_95A4(com, com->unk198);
                }
                else if (block == 1 && com->unk16C == 0) {
                    fn_1_BE68(com, com->unk198, &com->unk198, 0xFF);
                    fn_1_95A4(com, com->unk198);
                }
                else {
                    fn_1_969C(com);
                }
            }
            break;
        case 1:
            hit = fn_1_BDA8(com, 8);
            if (hit == 1) {
                fn_1_95B4(com, com->target);
            }
            else {
                fn_1_969C(com);
                com->unk188 = 0;
            }
            break;
    }
}

void fn_1_DB1C(M729_GAME *game, M729_COM *com)
{
    s32 result;
    float angle;

    result = fn_1_BDA8(com, 0xD8);
    if (result == 0) {
        if (com->unk16C == 0) {
            fn_1_BE68(com, com->unk198, &com->unk198, 0xFF);
            fn_1_95A4(com, com->unk198);
        }
        else {
            fn_1_969C(com);
        }
    }
    else {
        result = fn_1_BE68(com, com->unk198, &angle, 0xFF);
        if (result == 1) {
            com->unk198 = angle;
        }
        fn_1_96A8(com, 1);
        fn_1_95A4(com, com->unk198);
    }
}

void fn_1_DC44(M729_GAME *game, M729_COM *com)
{
    s32 result;
    float angle;
    s32 dummy = 0;
    s32 rnd;

    switch (com->unk188) {
        case 0:
            rnd = frandmod(360) - 180;
            com->unk198 = rnd;
            com->wanderTime = frandmod(60) + 60;
            com->unk188 = 1;
        case 1:
            result = fn_1_BE68(com, com->unk198, &angle, 0xFF);
            com->unk198 = angle;
            if (com->wanderTime != 0) {
                com->wanderTime--;
                if (com->wanderTime == 0) {
                    com->unk188 = 0;
                }
            }
            break;
    }
    result = fn_1_BDA8(com, 0xD8);
    if (result == 1) {
        fn_1_96A8(com, 1);
    }
    fn_1_95A4(com, com->unk198);
}
