#include "REL/nomath.h"

#include "REL/m721dll.h"

void fn_1_72E0(M721_COM *com, s32 mode);
void fn_1_72F0(M721_COM *com, s32 btnDown, s32 btn);
void fn_1_72FC(M721_COM *com, s32 stkX, s32 stkY);
void fn_1_7308(M721_COM *com, float angle);
void fn_1_73D4(M721_WORK *work, M721_COM *com);
void fn_1_7800(M721_WORK *work, M721_COM *com);
void fn_1_7B28(M721_WORK *work, M721_COM *com);
void fn_1_7D44(M721_WORK *work, M721_COM *com);
void fn_1_8158(M721_WORK *work, M721_COM *com);
void fn_1_8580(M721_WORK *work, M721_COM *com);
s16 fn_1_871C(M721_WORK *work, M721_COM *com, s32 lane);
HuVecF fn_1_87F4(M721_WORK *work, M721_COM *com, s16 target);
float fn_1_89A0(M721_WORK *work, M721_COM *com, HuVecF *pos, float *angle);
s32 fn_1_8A60(M721_WORK *work, s16 target);
void fn_1_9104(M721_COM *com, s32 mode, s32 subMode);

static inline void fn_1_72E0_inl(M721_COM *com, s32 mode)
{
    com->mode = mode;
    com->subMode = 0;
}

static inline void fn_1_72F0_inl(M721_COM *com, s32 btnDown, s32 btn)
{
    com->btnDown = btnDown;
    com->btn = btn;
}

static inline void fn_1_72FC_inl(M721_COM *com, s32 stkX, s32 stkY)
{
    com->stkX = stkX;
    com->stkY = stkY;
}

static inline void fn_1_7308_inl(M721_COM *com, float angle)
{
    s32 y;
    s32 x;

    y = -56.0 * cos(M_PI * angle / 180.0);
    x = 56.0 * sin(M_PI * angle / 180.0);
    com->stkX = x;
    com->stkY = y;
}
void fn_1_9044(M721_COM *com, float angle);
s32 fn_1_9110(M721_WORK *work, M721_COM *com, float range);
s32 fn_1_9360(M721_WORK *work, M721_COM *com, float range);
s32 fn_1_9540(M721_WORK *work, M721_COM *com, float range);
u16 fn_1_96D0(M721_WORK *work, M721_COM *com);
s32 fn_1_979C(M721_WORK *work, M721_COM *com, float rot, float *out);
s32 fn_1_9BE0(M721_WORK *work, M721_COM *com, float rot, float *out);
s32 fn_1_9F8C(M721_WORK *work, M721_COM *com, float rot, float *angle);
s32 fn_1_A338(M721_WORK *work, M721_COM *com, float rot, float *angle);
s32 fn_1_A7CC(M721_WORK *work, M721_COM *com, float rot, float *angle);

void fn_1_71AC(M721_WORK *work, M721_COM *com)
{
    com->mode = 0;
    com->subMode = 0;
    com->wait = 0;
    com->count = 0;
    com->unk54 = 0;
    com->unk58 = 0;
    com->target = -1;
    com->stkX = 0;
    com->stkY = 0;
    com->btnDown = 0;
    com->btn = 0;
}

void fn_1_7208(M721_WORK *work, M721_COM *com)
{
    fn_1_8580(work, com);
    switch (com->mode) {
        case 0:
            fn_1_73D4(work, com);
            break;
        case 1:
            fn_1_7800(work, com);
            break;
        case 2:
            fn_1_7B28(work, com);
            break;
        case 3:
            fn_1_7D44(work, com);
            break;
        case 4:
            fn_1_8158(work, com);
            break;
    }
    MgPlayerPadSet(com->player->mgPlayer, com->stkX, com->stkY, com->btnDown, com->btn);
}

void fn_1_72E0(M721_COM *com, s32 mode)
{
    com->mode = mode;
    com->subMode = 0;
}

void fn_1_72F0(M721_COM *com, s32 btnDown, s32 btn)
{
    com->btnDown = btnDown;
    com->btn = btn;
}

void fn_1_72FC(M721_COM *com, s32 stkX, s32 stkY)
{
    com->stkX = stkX;
    com->stkY = stkY;
}

void fn_1_7308(M721_COM *com, float angle)
{
    s32 x;
    s32 y;

    y = -56.0 * cos(M_PI * angle / 180.0);
    x = 56.0 * sin(M_PI * angle / 180.0);
    com->stkX = x;
    com->stkY = y;
}

void fn_1_73D4(M721_WORK *work, M721_COM *com)
{
    s32 list[3];
    HuVecF pos;
    s32 num;
    s32 i;

    switch (com->subMode) {
        case 0:
            if (com->count != 0) {
                com->count--;
                fn_1_72E0_inl(com, 2);
                break;
            }
            if (frandmod(3)) {
                if (com->dif == 0) {
                    com->wait = frandmod(30) + 30;
                    com->count = frandmod(2) + 1;
                    com->unk54 = 1;
                }
                else if (com->dif == 1) {
                    com->wait = frandmod(30) + 30;
                    com->count = frandmod(2) + 1;
                    com->unk54 = 1;
                }
                else if (com->dif == 2) {
                    com->wait = frandmod(30) + 30;
                    com->count = frandmod(2) + 1;
                    com->unk54 = 0;
                }
                else if (com->dif == 3) {
                    com->wait = 1;
                    com->count = frandmod(3) + 2;
                    com->unk54 = 0;
                }
                com->subMode = 1;
            }
            else {
                if (com->dif == 0) {
                    if (frandmod(6)) {
                        com->subMode = 3;
                    }
                    else {
                        com->subMode = 2;
                    }
                }
                else if (com->dif == 1) {
                    if (frandmod(4)) {
                        com->subMode = 3;
                    }
                    else {
                        com->subMode = 2;
                    }
                }
                else if (com->dif == 2) {
                    if (frandmod(2)) {
                        com->subMode = 3;
                    }
                    else {
                        com->subMode = 2;
                    }
                }
                else if (com->dif == 3) {
                    com->subMode = 2;
                }
            }
            break;
        case 1:
            if (--com->wait == 0) {
                fn_1_72E0_inl(com, 2);
            }
            break;
        case 2:
            for (num = 0, i = 0; i < 3; i++) {
                if (work->other[i]->unk24 == 0) {
                    list[num++] = work->other[i]->no;
                }
            }
            if (num != 0) {
                Hu3DModelPosGet(work->player[list[frandmod(num)]].model, &pos);
                com->pos[0] = pos;
                com->pos[0].y = 700.0f;
                com->wait = frandmod(2);
                fn_1_72E0_inl(com, 1);
            }
            else {
                fn_1_72E0_inl(com, 0);
            }
            break;
        case 3:
            com->pos[0].x = -600.0f + frandmod(980) + 110.0f;
            com->pos[0].z = 600.0f - frandmod(980) - 110.0f;
            com->pos[0].y = 700.0f;
            com->wait = frandmod(2);
            fn_1_72E0_inl(com, 1);
            break;
    }
    fn_1_72F0_inl(com, 0, 0);
    fn_1_72FC_inl(com, 0, 0);
}

void fn_1_7800(M721_WORK *work, M721_COM *com)
{
    s32 btnDown;
    float dist;

    if (com->pos[0].x < -490.0f) {
        fn_1_72E0_inl(com, 0);
        return;
    }
    if (com->pos[0].x > 490.0f) {
        fn_1_72E0_inl(com, 0);
        return;
    }
    if (com->wait == 0) {
        dist = fn_1_89A0(work, com, &com->pos[0], &com->angle[0]);
        fn_1_7308_inl(com, com->angle[0]);
        fn_1_72F0_inl(com, 0, 0);
    }
    else {
        dist = fn_1_89A0(work, com, &com->pos[0], &com->angle[0]);
        fn_1_7308_inl(com, com->angle[0]);
        btnDown = (com->player->mgPlayer->mode == 1) ? 0 : 0x100;
        fn_1_72F0_inl(com, btnDown, 0x100);
    }
    if (dist < 20.0f) {
        com->wait = 0;
        com->count = 0;
        if (com->dif == 0) {
            if (frandmod(5)) {
                fn_1_72E0_inl(com, 0);
            }
            else {
                com->unk54 = 1;
                fn_1_72E0_inl(com, 2);
            }
        }
        else if (com->dif == 1) {
            if (frandmod(3)) {
                fn_1_72E0_inl(com, 0);
            }
            else {
                com->unk54 = 1;
                fn_1_72E0_inl(com, 2);
            }
        }
        else {
            com->unk54 = 1;
            fn_1_72E0_inl(com, 2);
        }
    }
}

void fn_1_7B28(M721_WORK *work, M721_COM *com)
{
    s32 i;
    float dist;

    if (com->unk54 == 1) {
        com->target = fn_1_871C(work, com, 0);
        com->unk54 = 0;
    }
    else {
        for (i = 3; i >= 0; i--) {
            com->target = fn_1_871C(work, com, i);
            if (com->target != -1) {
                break;
            }
        }
    }
    if (com->dif == 0) {
        if (!frandmod(2) && com->unk58 < 3) {
            if (com->target != 0) {
                com->target--;
            }
            else {
                com->target++;
            }
            com->unk58++;
        }
        else {
            com->unk58 = 0;
        }
    }
    else if (com->dif == 1) {
        if (!frandmod(3) && com->unk58 < 3) {
            if (com->target != 0) {
                com->target--;
            }
            else {
                com->target++;
            }
            com->unk58++;
        }
        else {
            com->unk58 = 0;
        }
    }
    if (com->target != -1) {
        com->pos[0] = fn_1_87F4(work, com, com->target);
        dist = fn_1_89A0(work, com, &com->pos[0], &com->angle[0]);
        if (dist < 300.0f) {
            fn_1_72E0_inl(com, 4);
        }
        else {
            fn_1_72E0_inl(com, 3);
        }
    }
    else {
        fn_1_72E0_inl(com, 0);
    }
}

void fn_1_7D44(M721_WORK *work, M721_COM *com)
{
    s32 rate[4] = { 5, 4, 3, 2 };
    M721_BLOCK *block;
    s32 btnDown;
    float dist;

    switch (com->subMode) {
        case 0:
            block = &work->stage.block[com->target];
            if (block->lane->no == com->player->unk28) {
                dist = fn_1_89A0(work, com, &com->pos[0], &com->angle[0]);
                if (com->player->unk28 == 1) {
                    if (com->angle[0] < 0.0f) {
                        com->subMode = 10;
                    }
                    else {
                        com->subMode = 20;
                    }
                }
                else {
                    if (com->angle[0] > 0.0f) {
                        com->subMode = 10;
                    }
                    else {
                        com->subMode = 20;
                    }
                }
            }
            else {
                if (frandmod(rate[com->dif])) {
                    com->subMode = 10;
                }
                else {
                    com->subMode = 20;
                }
            }
            break;
        case 10:
            if (!fn_1_8A60(work, com->target)) {
                fn_1_72E0_inl(com, 0);
                break;
            }
            com->pos[0] = fn_1_87F4(work, com, com->target);
            dist = fn_1_89A0(work, com, &com->pos[0], &com->angle[0]);
            fn_1_72F0_inl(com, 0, 0);
            fn_1_7308_inl(com, com->angle[0]);
            if (dist < 300.0f) {
                fn_1_72E0_inl(com, 4);
            }
            break;
        case 20:
            if (!fn_1_8A60(work, com->target)) {
                fn_1_72E0_inl(com, 0);
                break;
            }
            com->pos[0] = fn_1_87F4(work, com, com->target);
            dist = fn_1_89A0(work, com, &com->pos[0], &com->angle[0]);
            fn_1_7308_inl(com, com->angle[0]);
            btnDown = (com->player->mgPlayer->mode == 1) ? 0 : 0x100;
        fn_1_72F0_inl(com, btnDown, 0x100);
            if (dist < 300.0f) {
                fn_1_72E0_inl(com, 4);
            }
            break;
    }
}

void fn_1_8158(M721_WORK *work, M721_COM *com)
{
    float dist;

    switch (com->subMode) {
        case 0:
            if (!fn_1_8A60(work, com->target)) {
                fn_1_72E0_inl(com, 0);
                break;
            }
            com->pos[0] = fn_1_87F4(work, com, com->target);
            dist = fn_1_89A0(work, com, &com->pos[0], &com->angle[0]);
            fn_1_7308_inl(com, com->angle[0]);
            if (com->player->mgPlayer->motNo != 3) {
                fn_1_72F0_inl(com, 0x100, 0x100);
                com->wait = 4;
                com->subMode++;
            }
            else {
                fn_1_72F0_inl(com, 0, 0x100);
                com->subMode = 10;
            }
            break;
        case 1:
            if (--com->wait == 0) {
                fn_1_72F0_inl(com, 0, 0x100);
                com->subMode = 10;
            }
            break;
        case 10:
            if (!fn_1_8A60(work, com->target)) {
                fn_1_72E0_inl(com, 0);
                break;
            }
            if (com->player->mgPlayer->mode != 1) {
                fn_1_72FC_inl(com, 0, 0);
                fn_1_72F0_inl(com, 0, 0);
                com->subMode = 0;
                break;
            }
            com->pos[0] = fn_1_87F4(work, com, com->target);
            dist = fn_1_89A0(work, com, &com->pos[0], &com->angle[0]);
            if (dist < 50.0f) {
                fn_1_72F0_inl(com, 0, 0);
                com->subMode++;
                break;
            }
            if (dist > 150.0f) {
                fn_1_72F0_inl(com, 0, 0x100);
            }
            else {
                fn_1_72F0_inl(com, 0, 0);
            }
            fn_1_7308_inl(com, com->angle[0]);
            break;
        case 11:
            fn_1_72F0_inl(com, 0x100, 0);
            com->subMode++;
            break;
        case 12:
            fn_1_72F0_inl(com, 0, 0);
            fn_1_72FC_inl(com, 0, 0);
            if (com->player->mgPlayer->motNo == 0) {
                fn_1_72E0_inl(com, 0);
            }
            break;
    }
}

void fn_1_8580(M721_WORK *work, M721_COM *com)
{
    HuVecF pos;
    HuVecF dir;
    s32 i;
    s32 j;
    M721_STAGE *stage;
    MGACTOR *actor;

    actor = com->player->mgPlayer->actor;
    stage = &work->stage;
    com->num = 0;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 6; j++) {
            if ((stage->lane[i].block[j + 2]->flag & 4) && !(stage->lane[i].block[j + 2]->flag & 8)) {
                pos = stage->lane[i].block[j + 2]->pos;
                pos.x += stage->lane[i].ofs.x;
                pos.z += stage->lane[i].ofs.z;
                PSVECSubtract(&pos, &actor->pos, &dir);
                dir.y = 0.0f;
                com->dist[com->num] = PSVECMag(&dir);
                com->list[com->num] = stage->lane[i].block[j + 2]->no;
                com->num++;
            }
        }
    }
}

s16 fn_1_871C(M721_WORK *work, M721_COM *com, s32 kind)
{
    M721_STAGE *stage;
    M721_BLOCK *block;
    s32 target;
    float min;
    s32 i;

    stage = &work->stage;
    min = 0.0f;
    target = -1;
    for (i = 0; i < com->num; i++) {
        if (min > com->dist[i] || target == -1) {
            block = &work->stage.block[com->list[i]];
            if (!(block->flag & 8)) {
                if (kind == 0 || block->kind == kind) {
                    min = com->dist[i];
                    target = com->list[i];
                }
            }
        }
    }
    return target;
}

HuVecF fn_1_87F4(M721_WORK *work, M721_COM *com, s16 target)
{
    HuVecF pos;
    HuVecF dir;
    MGACTOR *actor;
    M721_BLOCK *block;
    float ofs;
    float dist;

    actor = com->player->mgPlayer->actor;
    block = &work->stage.block[target];
    pos = block->pos;
    pos.x += block->lane->ofs.x;
    pos.z += block->lane->ofs.z;
    ofs = 100.0f;
    pos.x += (block->lane->no == 1) ? -ofs : ofs;
    PSVECSubtract(&pos, &actor->pos, &dir);
    dir.y = 0.0f;
    dist = PSVECMag(&dir);
    ofs = 4.1666665f * (dist / 10.0f);
    pos.x += (block->lane->no == 1) ? -ofs : ofs;
    return pos;
}

float fn_1_89A0(M721_WORK *work, M721_COM *com, HuVecF *pos, float *angle)
{
    HuVecF dir;
    MGACTOR *actor;
    float dist;

    actor = com->player->mgPlayer->actor;
    PSVECSubtract(pos, &actor->pos, &dir);
    dir.y = 0.0f;
    dist = PSVECMag(&dir);
    *angle = 180.0 * (atan2(dir.x, dir.z) / M_PI);
    return dist;
}

s32 fn_1_8A60(M721_WORK *work, s16 target)
{
    M721_BLOCK *block;
    s32 result;

    block = &work->stage.block[target];
    result = 1;
    if (block->lane->no == 1) {
        if (block->pos.x < -400.0f) {
            result = 0;
        }
    }
    else if (block->pos.x > 400.0f) {
        result = 0;
    }
    return result;
}

void fn_1_8AE0(M721_WORK *work, M721_COM *com)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        com->wait = 0;
        com->pos[i] = (HuVecF) { 0.0f, 0.0f, 0.0f };
        com->angle[i] = 0.0f;
    }
    com->itemNum = 0;
    com->otherNum = 0;
    com->holeNum = 0;
    com->edge = 0;
    com->unk5C = 0;
    fn_1_9104(com, 0, 0);
}

void fn_1_8BCC(M721_WORK *work, M721_COM *com)
{
    MGACTOR *actor = com->player->mgPlayer->actor;
    s32 rate[4] = { 4, 3, 2, 2 };
    float angle;
    float angle2;

    fn_1_9110(work, com, 205.0f);
    fn_1_9360(work, com, 165.0f);
    fn_1_9540(work, com, 175.0f);
    fn_1_96D0(work, com);
    if (com->dif == 0) {
        com->itemNum = 0;
    }
    else if (com->dif == 1) {
        if (com->wait != 0) {
            com->itemNum = 0;
        }
        else if (frandmod(10) < 4) {
            com->itemNum = 0;
        }
    }
    else if (com->dif == 2) {
        if (com->itemNum > 5) {
            com->itemNum /= 2;
        }
    }
    if (com->unk5C != 0) {
        com->unk5C--;
    }
    if (com->wait == 0 || com->itemNum != 0) {
        if (com->itemNum != 0 || com->otherNum != 0 || com->holeNum != 0) {
            if (fn_1_A7CC(work, com, actor->rotY, &angle) == 1) {
                if (fn_1_A338(work, com, angle, &angle2) == 1 && angle != angle2) {
                    com->unk5C = 24;
                }
                if (com->unk5C == 0) {
                    fn_1_9044(com, angle);
                    com->wait = 10;
                    com->count = 0;
                    com->angle[0] = (frandmod(2) == 0) ? 1.0f : -1.0f;
                }
            }
            else if (com->count == 0) {
                fn_1_9044(com, 45.0f + actor->rotY);
                com->count = 30;
            }
            else {
                com->count--;
            }
        }
        else if (frandmod(rate[com->dif])) {
            fn_1_9104(com, 0, 0);
            com->angle[0] = 0.0f;
            if (com->dif < 2) {
                com->wait = 30;
            }
            else {
                com->wait = frandmod(60) + 30;
            }
        }
        else {
            fn_1_9044(com, actor->rotY + frandmod(90) - 45.0f);
            com->angle[0] = (frandmod(2) == 0) ? 1.0f : -1.0f;
            com->wait = frandmod(60) + 30;
        }
    }
    else {
        com->wait--;
        if (com->holeNum != 0) {
            if (fn_1_9F8C(work, com, actor->rotY, &angle) == 1) {
                fn_1_9044(com, angle);
            }
        }
        else if (com->otherNum != 0) {
            com->wait = 0;
        }
        else if (fn_1_A338(work, com, actor->rotY, &angle) == 1) {
            fn_1_9044(com, angle);
        }
        else if (0.0f != com->angle[0]) {
            actor->rotY += com->angle[0];
            fn_1_9044(com, actor->rotY);
        }
    }
    MgPlayerPadSet(com->player->mgPlayer, com->stkX, com->stkY, 0, 0);
}

void fn_1_9044(M721_COM *com, float angle)
{
    s32 y;

    y = -56.0 * cos(M_PI * angle / 180.0);
    fn_1_9104(com, 56.0 * sin(M_PI * angle / 180.0), y);
}

void fn_1_9104(M721_COM *com, s32 stkX, s32 stkY)
{
    com->stkX = stkX;
    com->stkY = stkY;
}

s32 fn_1_9110(M721_WORK *work, M721_COM *com, float range)
{
    HuVecF dir;
    HuVecF pos;
    float angle;
    float dist;
    float max;
    s32 i;
    M721_ITEM *item;
    MGACTOR *actor;

    actor = com->player->mgPlayer->actor;
    com->itemNum = 0;
    com->itemRange = range;
    for (i = 0; i < 24; i++) {
        item = &work->item[i];
        if (item->mode == 0) {
            continue;
        }
        if (item->mode != 1 && item->mode != 5) {
            PSVECSubtract(&item->unk4->pos, &actor->pos, &dir);
        }
        else {
            Hu3DModelPosGet(item->model[0], &pos);
            PSVECSubtract(&pos, &actor->pos, &dir);
        }
        dir.y = 0.0f;
        dist = PSVECMag(&dir);
        angle = 180.0 * (atan2(dir.x, dir.z) / M_PI);
        while (angle >= 180.0f) {
            angle -= 360.0f;
        }
        while (angle < -180.0f) {
            angle += 360.0f;
        }
        if (item->mode == 5) {
            max = 355.0f;
        }
        else if (item->mode == 4) {
            if (item->unk1A < 12) {
                max = 355.0f;
            }
        }
        else {
            max = range;
        }
        if (dist < max) {
            com->item[com->itemNum].dist = dist;
            com->item[com->itemNum].angle = angle;
            com->itemNo[com->itemNum] = item->no;
            com->itemNum++;
        }
    }
    return com->itemNum;
}

s32 fn_1_9360(M721_WORK *work, M721_COM *com, float range)
{
    HuVecF dir;
    float angle;
    float dist;
    s32 i;
    MGACTOR *actor;
    MGACTOR *other;

    actor = com->player->mgPlayer->actor;
    com->otherNum = 0;
    com->otherRange = range;
    for (i = 0; i < 4; i++) {
        if (com->player->no == work->player[i].no) {
            continue;
        }
        if (work->player[i].unk24 != 0) {
            continue;
        }
        if (work->mainPlayer->no == work->player[i].no) {
            continue;
        }
        other = work->player[i].mgPlayer->actor;
        PSVECSubtract(&other->pos, &actor->pos, &dir);
        dir.y = 0.0f;
        dist = PSVECMag(&dir);
        angle = 180.0 * (atan2(dir.x, dir.z) / M_PI);
        while (angle >= 180.0f) {
            angle -= 360.0f;
        }
        while (angle < -180.0f) {
            angle += 360.0f;
        }
        if (dist < range) {
            com->other[com->otherNum].dist = dist;
            com->other[com->otherNum].angle = angle;
            com->otherNum++;
        }
    }
    return com->otherNum;
}

s32 fn_1_9540(M721_WORK *work, M721_COM *com, float range)
{
    HuVecF dir;
    float angle;
    float dist;
    s32 i;
    MGACTOR *actor;

    actor = com->player->mgPlayer->actor;
    com->holeNum = 0;
    com->holeRange = range;
    for (i = 0; i < 3; i++) {
        PSVECSubtract(&work->stage.hole[i].pos, &actor->pos, &dir);
        dir.y = 0.0f;
        dist = PSVECMag(&dir);
        angle = 180.0 * (atan2(dir.x, dir.z) / M_PI);
        while (angle >= 180.0f) {
            angle -= 360.0f;
        }
        while (angle < -180.0f) {
            angle += 360.0f;
        }
        if (dist < range) {
            com->hole[com->holeNum].dist = dist;
            com->hole[com->holeNum].angle = angle;
            com->holeNum++;
        }
    }
    return com->holeNum;
}

u16 fn_1_96D0(M721_WORK *work, M721_COM *com)
{
    MGACTOR *actor;

    actor = com->player->mgPlayer->actor;
    com->edge = 0;
    if (actor->pos.x < -525.0f) {
        com->edge |= 1;
    }
    if (actor->pos.x > 525.0f) {
        com->edge |= 0x10;
    }
    if (actor->pos.z > 525.0f) {
        com->edge |= 0x100;
    }
    if (actor->pos.z < -525.0f) {
        com->edge |= 0x1000;
    }
    return com->edge;
}

s32 fn_1_979C(M721_WORK *work, M721_COM *com, float rot, float *out)
{
    float angle;
    float diff;
    float max;
    float dist;
    float range;
    s32 i;
    s32 j;
    s32 k;
    s32 ofs;

    for (i = 0; i < 180; i++) {
        angle = rot;
        angle -= i;
        while (angle >= 180.0f) {
            angle -= 360.0f;
        }
        while (angle < -180.0f) {
            angle += 360.0f;
        }
        for (k = 0; k < com->itemNum; k++) {
            diff = com->item[k].angle - angle;
            while (diff >= 180.0f) {
                diff -= 360.0f;
            }
            while (diff < -180.0f) {
                diff += 360.0f;
            }
            dist = com->item[k].dist - 105.0f;
            range = com->itemRange - 105.0f;
            max = 60.0f - (30.0f * dist) / range;
            if (fabs(diff) < max) {
                break;
            }
        }
        if (k == com->itemNum) {
            break;
        }
    }
    for (j = 0; j < 180; j++) {
        angle = rot;
        angle += j;
        while (angle >= 180.0f) {
            angle -= 360.0f;
        }
        while (angle < -180.0f) {
            angle += 360.0f;
        }
        for (k = 0; k < com->itemNum; k++) {
            diff = com->item[k].angle - angle;
            while (diff >= 180.0f) {
                diff -= 360.0f;
            }
            while (diff < -180.0f) {
                diff += 360.0f;
            }
            dist = com->item[k].dist - 105.0f;
            range = com->itemRange - 105.0f;
            max = 60.0f - (30.0f * dist) / range;
            if (fabs(diff) < max) {
                break;
            }
        }
        if (k == com->itemNum) {
            break;
        }
    }
    if (i != 180 || j != 180) {
        if (j < i) {
            ofs = j;
        }
        else {
            ofs = -i;
        }
        diff = ofs;
        angle = rot + diff;
        while (angle >= 180.0f) {
            angle -= 360.0f;
        }
        while (angle < -180.0f) {
            angle += 360.0f;
        }
        *out = angle;
        return 1;
    }
    return 0;
}

s32 fn_1_9BE0(M721_WORK *work, M721_COM *com, float rot, float *out)
{
    float diff;
    float angle;
    float max;
    float dist;
    float range;
    s32 i;
    s32 j;
    s32 k;
    s32 ofs;
    MGACTOR *actor;

    actor = com->player->mgPlayer->actor;
    for (i = 0; i < 180; i++) {
        angle = rot;
        angle -= i;
        for (k = 0; k < com->otherNum; k++) {
            diff = com->other[k].angle - angle;
            while (diff >= 180.0f) {
                diff -= 360.0f;
            }
            while (diff < -180.0f) {
                diff += 360.0f;
            }
            dist = com->other[k].dist - 110.0f;
            range = com->otherRange - 110.0f;
            max = 90.0f - (45.0f * dist) / range;
            if (fabs(diff) < max) {
                break;
            }
        }
        if (k == com->otherNum) {
            break;
        }
    }
    for (j = 0; j < 180; j++) {
        angle = rot;
        angle += j;
        for (k = 0; k < com->otherNum; k++) {
            diff = com->other[k].angle - angle;
            while (diff >= 180.0f) {
                diff -= 360.0f;
            }
            while (diff < -180.0f) {
                diff += 360.0f;
            }
            dist = com->other[k].dist - 110.0f;
            range = com->otherRange - 110.0f;
            max = 90.0f - (45.0f * dist) / range;
            if (fabs(diff) < max) {
                break;
            }
        }
        if (k == com->otherNum) {
            break;
        }
    }
    if (i != 180 || j != 180) {
        if (j < i) {
            ofs = j;
        }
        else {
            ofs = -i;
        }
        diff = ofs;
        angle = rot + diff;
        while (angle >= 180.0f) {
            angle -= 360.0f;
        }
        while (angle < -180.0f) {
            angle += 360.0f;
        }
        *out = angle;
        return 1;
    }
    return 0;
}

s32 fn_1_9F8C(M721_WORK *work, M721_COM *com, float rot, float *out)
{
    float diff;
    float angle;
    float max;
    float dist;
    float range;
    s32 i;
    s32 j;
    s32 k;
    s32 ofs;
    MGACTOR *actor;

    actor = com->player->mgPlayer->actor;
    for (i = 0; i < 180; i++) {
        angle = rot;
        angle -= i;
        for (k = 0; k < com->holeNum; k++) {
            diff = com->hole[k].angle - angle;
            while (diff >= 180.0f) {
                diff -= 360.0f;
            }
            while (diff < -180.0f) {
                diff += 360.0f;
            }
            dist = com->hole[k].dist - 115.0f;
            range = com->holeRange - 115.0f;
            max = 90.0f - (45.0f * dist) / range;
            if (fabs(diff) < max) {
                break;
            }
        }
        if (k == com->holeNum) {
            break;
        }
    }
    for (j = 0; j < 180; j++) {
        angle = rot;
        angle += j;
        for (k = 0; k < com->holeNum; k++) {
            diff = com->hole[k].angle - angle;
            while (diff >= 180.0f) {
                diff -= 360.0f;
            }
            while (diff < -180.0f) {
                diff += 360.0f;
            }
            dist = com->hole[k].dist - 115.0f;
            range = com->holeRange - 115.0f;
            max = 90.0f - (45.0f * dist) / range;
            if (fabs(diff) < max) {
                break;
            }
        }
        if (k == com->holeNum) {
            break;
        }
    }
    if (i != 180 || j != 180) {
        if (j < i) {
            ofs = j;
        }
        else {
            ofs = -i;
        }
        diff = ofs;
        angle = rot + diff;
        while (angle >= 180.0f) {
            angle -= 360.0f;
        }
        while (angle < -180.0f) {
            angle += 360.0f;
        }
        *out = angle;
        return 1;
    }
    return 0;
}

s32 fn_1_A338(M721_WORK *work, M721_COM *com, float rot, float *out)
{
    float angle;
    float rnd;
    s32 quad;
    MGACTOR *actor;

    actor = com->player->mgPlayer->actor;
    while (rot >= 180.0f) {
        rot -= 360.0f;
    }
    while (rot < -180.0f) {
        rot += 360.0f;
    }
    if (rot < -90.0f) {
        quad = 2;
    }
    else if (rot >= 90.0f) {
        quad = 3;
    }
    else if (rot < 0.0f) {
        quad = 0;
    }
    else {
        quad = 1;
    }
    rnd = frandmod(45);
    switch (com->edge) {
        case 0:
            break;
        case 0x1:
            if (quad == 0) {
                angle = rnd;
            }
            else if (quad == 2) {
                angle = 180.0f - rnd;
            }
            else {
                angle = rot;
            }
            break;
        case 0x10:
            if (quad == 1) {
                angle = -rnd;
            }
            else if (quad == 3) {
                angle = -180.0f + rnd;
            }
            else {
                angle = rot;
            }
            break;
        case 0x100:
            if (quad == 0) {
                angle = -90.0f - rnd;
            }
            else if (quad == 1) {
                angle = 90.0f + rnd;
            }
            else {
                angle = rot;
            }
            break;
        case 0x1000:
            if (quad == 2) {
                angle = -90.0f + rnd;
            }
            else if (quad == 3) {
                angle = 90.0f - rnd;
            }
            else {
                angle = rot;
            }
            break;
        case 0x101:
            if (quad == 0) {
                if (rot < -45.0f) {
                    angle = -180.0f;
                }
                else {
                    angle = 90.0f;
                }
            }
            else if (quad == 1) {
                angle = 90.0f;
            }
            else if (quad == 2) {
                angle = -180.0f;
            }
            else {
                angle = rot;
            }
            break;
        case 0x1001:
            if (quad == 2) {
                if (rot < -135.0f) {
                    angle = 90.0f;
                }
                else {
                    angle = 0.0f;
                }
            }
            else if (quad == 0) {
                angle = 0.0f;
            }
            else if (quad == 3) {
                angle = 90.0f;
            }
            else {
                angle = rot;
            }
            break;
        case 0x110:
            if (quad == 1) {
                if (rot > 45.0f) {
                    angle = -180.0f;
                }
                else {
                    angle = -90.0f;
                }
            }
            else if (quad == 0) {
                angle = -90.0f;
            }
            else if (quad == 3) {
                angle = -180.0f;
            }
            else {
                angle = rot;
            }
            break;
        case 0x1010:
            if (quad == 3) {
                if (rot > 135.0f) {
                    angle = -90.0f;
                }
                else {
                    angle = 0.0f;
                }
            }
            else if (quad == 1) {
                angle = 0.0f;
            }
            else if (quad == 2) {
                angle = -90.0f;
            }
            else {
                angle = rot;
            }
            break;
    }
    if (com->edge != 0) {
        *out = angle;
        return 1;
    }
    return 0;
}


s32 fn_1_A7CC(M721_WORK *work, M721_COM *com, float rot, float *out)
{
    float otherDist;
    s32 num[2];
    float angle;
    float diff;
    float max;
    float dist;
    float range;
    s32 i;
    s32 k;
    M721_ITEM *item;
    s32 ofs;

    for (i = 0; i < 2; i++) {
        for (num[i] = 0; num[i] < 180; num[i]++) {
            angle = rot;
            if (i == 0) {
                angle -= num[0];
            }
            else {
                angle += num[1];
            }
            while (angle >= 180.0f) {
                angle -= 360.0f;
            }
            while (angle < -180.0f) {
                angle += 360.0f;
            }
            if (com->edge != 0) {
                if ((com->edge & 0x1) && angle < 0.0f && 180.0f != angle) {
                    continue;
                }
                if ((com->edge & 0x10) && angle > 0.0f) {
                    continue;
                }
                if ((com->edge & 0x100) && angle > -90.0f && angle < 90.0f) {
                    continue;
                }
                if ((com->edge & 0x1000) && (angle < -90.0f || angle > 90.0f)) {
                    continue;
                }
            }
            for (k = 0; k < com->itemNum; k++) {
                diff = com->item[k].angle - angle;
                while (diff >= 180.0f) {
                    diff -= 360.0f;
                }
                while (diff < -180.0f) {
                    diff += 360.0f;
                }
                item = &work->item[com->itemNo[k]];
                if (item->mode == 5 || (item->mode == 4 && item->unk1A < 12)) {
                    dist = com->item[k].dist - 155.0f;
                    range = com->itemRange - 155.0f;
                    max = 120.0f - (30.0f * dist) / range;
                    if (com->dif < 2) {
                        max = 0.0f;
                    }
                    else if (com->dif == 2) {
                        if (!frandmod(4)) {
                            max = 0.0f;
                        }
                    }
                    else if (com->itemNum > 3) {
                        max = 0.0f;
                    }
                }
                else {
                    dist = com->item[k].dist - 105.0f;
                    range = com->itemRange - 105.0f;
                    max = 60.0f - (30.0f * dist) / range;
                }
                if (fabs(diff) < max) {
                    break;
                }
            }
            if (k != com->itemNum) {
                continue;
            }
            for (k = 0; k < com->otherNum; k++) {
                diff = com->other[k].angle - angle;
                while (diff >= 180.0f) {
                    diff -= 360.0f;
                }
                while (diff < -180.0f) {
                    diff += 360.0f;
                }
                otherDist = com->other[k].dist;
                dist = com->other[k].dist - 110.0f;
                range = com->otherRange - 110.0f;
                max = 90.0f - (45.0f * dist) / range;
                if (fabs(diff) < max) {
                    break;
                }
            }
            if (k != com->otherNum) {
                continue;
            }
            for (k = 0; k < com->holeNum; k++) {
                diff = com->hole[k].angle - angle;
                while (diff >= 180.0f) {
                    diff -= 360.0f;
                }
                while (diff < -180.0f) {
                    diff += 360.0f;
                }
                dist = com->hole[k].dist - 115.0f;
                range = com->holeRange - 115.0f;
                max = 90.0f - (45.0f * dist) / range;
                if (fabs(diff) < max) {
                    break;
                }
            }
            if (k == com->holeNum) {
                break;
            }
        }
    }
    if (num[0] != 180 || num[1] != 180) {
        if (num[1] < num[0]) {
            ofs = num[1];
        }
        else {
            ofs = -num[0];
        }
        diff = ofs;
        angle = rot + diff;
        while (angle >= 180.0f) {
            angle -= 360.0f;
        }
        while (angle < -180.0f) {
            angle += 360.0f;
        }
        *out = angle;
        return 1;
    }
    return 0;
}
