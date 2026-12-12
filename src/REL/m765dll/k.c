#include "REL/nomath.h"
#include "REL/m765dll.h"
#include "game/frand.h"

extern s16 lbl_1_bss_1B8;

void fn_1_EA80(M765_PAD *pad);

void fn_1_E350(M765_PAD *pad, M765_PLAYER *player)
{
    M765_PLAYER *p = player;
    memset(pad, 0, sizeof(M765_PAD));
    pad->player = player;
    pad->type = GwPlayerConf[p->no].type;
    pad->dif = (GwPlayerConf[p->no].comDif == 3) ? 0 : (GwPlayerConf[p->no].comDif == 2) ? 1 : (GwPlayerConf[p->no].comDif == 1) ? 2 : 3;
    pad->target = 240.0f + 80.0f * ((frand() % 65535) / 65535.0f) - 40.0f;
    lbl_1_bss_1B8 = frand() & 0xFFFF;
}

void fn_1_E4E4(M765_PAD *pad)
{
    memset(pad, 0, sizeof(M765_PAD));
}

void fn_1_E514(M765_PAD *pad)
{
    M765_PLAYER *player = pad->player;
    M765_WORK *work = player->work;
    M765_EFFECT *effect = &work->effect;
    s32 i;
    M765_CPU *cpu;
    float dist;
    float limit;
    HuVecF dir;
    pad->near = 0;
    for (i = 0; i < 3; i++) {
        cpu = &effect->cpu[i];
        if (cpu->active) {
            VECSubtract(player->unk60, &cpu->pos2, &dir);
            dir.y = 0.0f;
            dist = VECMag(&dir);
            if (dist < 150.0f) {
                pad->near = 1;
                break;
            }
        }
    }
    pad->stkX = 0;
    pad->stkY = 0;
    pad->btnDown = 0;
    pad->btn = 0;
    switch (pad->mode) {
        case 0:
            if (player->nearest && player->nearDist < 300.0f && player->unk60->z < player->nearest->unk60->z) {
                pad->time = 0;
                pad->wait = 0;
                pad->mode = 10;
            }
            else if (pad->near) {
                pad->time = 0;
                pad->wait = 0;
                pad->mode = 10;
            }
            else if (pad->time > pad->wait) {
                limit = 480.0f * (1.0f - effect->unk13A0);
                pad->target = (pad->dif == 0) ? (192.0f + 50.0f * ((frand() % 65535) / 65535.0f) - 25.0f)
                    : (pad->dif == 1) ? (264.0f + 50.0f * ((frand() % 65535) / 65535.0f) - 25.0f)
                    : (pad->dif == 2) ? (312.0f + 50.0f * ((frand() % 65535) / 65535.0f) - 25.0f)
                                      : (360.0f + 50.0f * ((frand() % 65535) / 65535.0f) - 25.0f);
                if (pad->target > limit - 100.0f) {
                    pad->target = limit - 100.0f;
                }
                pad->time = 0;
                pad->wait = 0;
                pad->mode++;
            }
            break;
        case 1:
            if (player->nearest && player->nearDist < 300.0f && player->unk60->z < player->nearest->unk60->z) {
                pad->time = 0;
                pad->wait = 0;
                pad->mode = 10;
            }
            else if (pad->near) {
                pad->time = 0;
                pad->wait = 0;
                pad->mode = 10;
            }
            else if (player->unkD8.y > pad->target) {
                pad->time = 0;
                pad->wait = 0;
                pad->mode = 10;
            }
            break;
        case 10:
            fn_1_EA80(pad);
            break;
    }
    pad->time++;
}
