#include "REL/nomath.h"
#include "REL/m767dll.h"

#define M767_CLAMP(v, lo, hi) (((v) > (hi)) ? (hi) : (((v) < (lo)) ? (lo) : (v)))
#define M767_ABS(x) (((x) >= 0.0f) ? (x) : -(x))
#define M767_WRAP(a) (((a) > 180.0f) ? ((a) - 360.0f) : (((a) <= -180.0f) ? (360.0f + (a)) : (a)))


s32 fn_1_9638(M767_COM *com, M767_STAGEOBJ *obj, float *stkX, float *stkY);
void fn_1_9CD4(M767_COM *com);

void fn_1_8CC0(M767_COM *com)
{
    M767_PLAYER *player;
    M767_WORK *work;
    M767_STAGE *stage;
    M767_STAGESUB *sub;
    M767_STAGEOBJ *obj;
    s32 i;
    s16 idx;
    s32 wait;
    float dist;
    float rate;
    float minDist;
    float stkX;
    float stkY;
    HuVecF dir;

    player = com->player;
    work = player->work;
    stage = &work->stage;
    sub = &stage->sub;
    if (com->type == 0) {
        fn_1_9CD4(com);
        return;
    }
    com->stkX = 0;
    com->stkY = 0;
    com->btn = 0;
    com->unk44 = 0;
    stkX = stkY = 0.0f;
    switch (com->unk10) {
        case 0:
            if (sub->mode == 20) {
                VECSubtract(&sub->pos, &player->pos, &dir);
                dir.y = 0.0f;
                dist = VECMag(&dir);
                if (M767_ABS(dist) >= 30.0f) {
                    VECNormalize(&dir, &dir);
                    stkX = dir.x;
                    stkY = dir.z;
                }
            }
            else if (player->unkD8) {
                memset(com->unk20, 0, sizeof(com->unk20));
                com->unk10 = 10;
                com->unk14 = 0;
            }
            break;
        case 10:
            minDist = 99999.99f;
            idx = -1;
            for (i = 0; i < 5; i++) {
                if (com->unk20[i] == 0 && stage->obj[i].mode == 20) {
                    obj = &stage->obj[i];
                    VECSubtract(&player->pos, &obj->pos, &dir);
                    dir.y = 0.0f;
                    if (com->dif == 0) {
                        dir.x *= 0.75f;
                    }
                    if (com->dif == 3) {
                        dir.x *= (frand() % 65535) / 65535.0f;
                        dir.z *= (frand() % 65535) / 65535.0f;
                    }
                    dist = VECMag(&dir);
                    if (dist < minDist) {
                        idx = i;
                        minDist = dist;
                    }
                }
            }
            if (idx >= 0) {
                com->unk1E = idx;
                com->unk10++;
                com->unk14 = 0;
            }
            break;
        case 11:
            if (fn_1_9638(com, &stage->obj[com->unk1E], &stkX, &stkY)) {
                com->unk10++;
                com->unk14 = 0;
            }
            break;
        case 12:
            if (M767_ABS(M767_WRAP(180.0f - player->rot.y)) > 20.0f) {
                stkY = -1.0f;
            }
            else {
                com->unk10++;
                com->unk14 = 0;
            }
            break;
        case 13:
            com->btn |= 0x100;
            if (stage->obj[com->unk1E].mode == 30) {
                if (com->dif == 3) {
                    memset(com->unk20, 0, sizeof(com->unk20));
                }
                com->unk20[com->unk1E] = 1;
                if (com->dif == 3 || com->dif == 2) {
                    com->unk10++;
                }
                else {
                    com->unk10 = 10;
                }
                com->unk14 = 0;
            }
            if (stage->obj[com->unk1E].mode == 40 || stage->obj[com->unk1E].mode == 41) {
                memset(com->unk20, 0, sizeof(com->unk20));
                if (com->dif == 3 || com->dif == 2) {
                    com->unk10++;
                }
                else {
                    com->unk10 = 10;
                }
                com->unk14 = 0;
            }
            break;
        case 14:
            if (com->dif == 3) {
                wait = 30;
            }
            else {
                wait = 15;
            }
            if (com->unk14 > wait) {
                com->unk10 = 10;
                com->unk14 = 0;
            }
            break;
    }
    rate = 0.2f;
    com->unk34 += rate * (stkX - com->unk34);
    com->unk38 += rate * (stkY - com->unk38);
    com->unk34 = M767_CLAMP(com->unk34, -1.0f, 1.0f);
    com->unk38 = M767_CLAMP(com->unk38, -1.0f, 1.0f);
    com->stkX = (s8)(56.0f * com->unk34);
    com->stkY = (s8)(56.0f * -com->unk38);
    com->unk14++;
}

float lbl_1_data_4A4[3] = { -400.0f, 0.0f, 400.0f };
float lbl_1_data_4B0[2] = { -20.0f, 480.0f };

s32 fn_1_9638(M767_COM *com, M767_STAGEOBJ *obj, float *stkX, float *stkY)
{
    M767_PLAYER *player;
    M767_WORK *work;
    M767_STAGE *stage;
    M767_STAGESUB *sub;
    s32 i;
    s32 onX;
    s32 onZ;
    float goalX;
    float goalZ;
    float nearX;
    float nearZ;
    float dx;
    float dz;
    float dist;
    HuVecF dir;
    HuVecF goal;

    player = com->player;
    work = player->work;
    stage = &work->stage;
    sub = &stage->sub;
    *stkX = *stkY = 0.0f;
    goalX = obj->pos.x;
    goalZ = (obj->pos.z < 0.0f) ? -20.0f : 480.0f;
    goal = (HuVecF) { goalX, 0.0f, goalZ };
    VECSubtract(&goal, &player->pos, &dir);
    dir.y = 0.0f;
    dist = VECMag(&dir);
    if (dist < 40.0f) {
        return 1;
    }
    nearX = nearZ = 99999.99f;
    for (i = 0; i < 3; i++) {
        dx = player->pos.x - lbl_1_data_4A4[i];
        if (M767_ABS(dx) < M767_ABS(nearX)) {
            nearX = dx;
        }
    }
    for (i = 0; i < 2; i++) {
        dz = player->pos.z - lbl_1_data_4B0[i];
        if (M767_ABS(dz) < M767_ABS(nearZ)) {
            nearZ = dz;
        }
    }
    onX = M767_ABS(nearX) <= 20.0f;
    onZ = M767_ABS(nearZ) <= 20.0f;
    if (!onX && !onZ) {
        if (M767_ABS(nearX) < M767_ABS(nearZ)) {
            *stkX = (nearX < 0.0f) ? 1.0f : -1.0f;
        }
        else {
            *stkY = (nearZ < 0.0f) ? 1.0f : -1.0f;
        }
    }
    else if (onX && onZ) {
        if (M767_ABS(goalZ - player->pos.z) > 100.0f) {
            *stkY = (goalZ > player->pos.z) ? 1.0f : -1.0f;
        }
        else {
            *stkX = (goalX > player->pos.x) ? 1.0f : -1.0f;
        }
    }
    else if (onX && !onZ) {
        *stkY = (goalZ > player->pos.z) ? 1.0f : -1.0f;
    }
    else if (M767_ABS(goalZ - player->pos.z) > 100.0f) {
        *stkX = (nearX < 0.0f) ? 1.0f : -1.0f;
    }
    else {
        *stkX = (goalX > player->pos.x) ? 1.0f : -1.0f;
    }
    return 0;
}

void fn_1_9CD4(M767_COM *com)
{
    com->unk44 = HuPadBtn[com->padNo];
    com->btn = HuPadBtnDown[com->padNo];
    com->stkX = HuPadStkX[com->padNo];
    com->stkX = (((com->stkX >= 0) ? com->stkX : -com->stkX) < 10) ? 0 : com->stkX;
    com->stkY = HuPadStkY[com->padNo];
    com->stkY = (((com->stkY >= 0) ? com->stkY : -com->stkY) < 10) ? 0 : com->stkY;
}

void fn_1_9DD8(s16 mdlId, float alpha)
{
    HSF_MATERIAL *material = Hu3DData[mdlId].hsf->material;
    s32 num = Hu3DData[mdlId].hsf->materialNum;
    s32 i;
    for (i = 0; i < num; material++, i++) {
        material->color[0] = material->color[1] = material->color[2] = 255;
        material->invAlpha = alpha;
    }
}
