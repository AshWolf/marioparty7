#include "REL/nomath.h"
#include "REL/m768dll.h"

#define M768_CLAMP(v, lo, hi) (((v) > (hi)) ? (hi) : (((v) < (lo)) ? (lo) : (v)))

extern s16 lbl_1_data_1B4[6];

void fn_1_8D44(M768_COM *com);

void fn_1_87A4(M768_COM *com)
{
    M768_PLAYER *player;
    M768_WORK *work;
    M768_STAGE *stage;
    M768_OBJECT *object;
    M768_STAGESUB *sub;
    float stkX;
    float stkY;
    float rate;
    s16 v;

    player = com->player;
    work = player->work;
    stage = &work->stage;
    object = &work->object;
    sub = &stage->sub;
    if (com->type == 0) {
        fn_1_8D44(com);
        return;
    }
    com->stkX = 0;
    com->stkY = 0;
    com->btn = 0;
    com->unk34 = 0;
    stkX = stkY = 0.0f;
    if (work->mode != 4) {
        return;
    }
    switch (com->unk10) {
        case 0:
            if (com->unk14 < com->unk1C) {
                break;
            }
            com->unk1C = 0;
            com->unk20 = (com->unk1E == 0) ? 0 : ((com->unk1E == 1) ? 3 : 2);
            if (com->dif == 3) {
                com->unk20 = frand() & 3;
            }
            else if (com->dif == 2) {
                if (frand() % 10000 > 2000) {
                    com->unk20 = frand() & 3;
                }
            }
            else if (com->dif == 1) {
                if (frand() % 10000 > 6000) {
                    com->unk20 = frand() & 3;
                }
            }
            else if (frand() % 10000 > 8000) {
                com->unk20 = frand() & 3;
            }
            com->unk10 = 20;
            com->unk14 = 0;
            break;
        case 20:
            v = (object->unk20[com->unk1E] / ((lbl_1_data_1B4[com->unk1E] * 100) / 4)) % 4;
            if (v == com->unk20) {
                com->btn |= 0x100;
            }
            if ((object->unkC[com->unk1E] >= 100 && object->unkC[com->unk1E] < 120)
                || (object->unkC[com->unk1E] >= 80 && object->unkC[com->unk1E] < 100)) {
                if (object->unkC[com->unk1E] >= 100 && object->unkC[com->unk1E] < 120) {
                    com->unk1E++;
                }
                if (com->unk1E >= 3) {
                    com->unk10 = 40;
                    com->unk14 = 0;
                }
                else {
                    com->unk1C = (com->dif == 3) ? (frand() % 60) + 90 : (com->dif == 2) ? (frand() % 30) + 60 : (com->dif == 1) ? (frand() % 15) + 15 : 0;
                    com->unk10 = 0;
                    com->unk14 = 0;
                }
            }
            break;
        case 40:
            break;
    }
    rate = 0.2f;
    com->unk24 += rate * (stkX - com->unk24);
    com->unk28 += rate * (stkY - com->unk28);
    com->unk24 = M768_CLAMP(com->unk24, -1.0f, 1.0f);
    com->unk28 = M768_CLAMP(com->unk28, -1.0f, 1.0f);
    com->stkX = (s8)(56.0f * com->unk24);
    com->stkY = (s8)(56.0f * -com->unk28);
    com->unk14++;
}

void fn_1_8D44(M768_COM *com)
{
    com->unk34 = HuPadBtn[com->padNo];
    com->btn = HuPadBtnDown[com->padNo];
    com->stkX = HuPadStkX[com->padNo];
    com->stkX = (((com->stkX >= 0) ? com->stkX : -com->stkX) < 10) ? 0 : com->stkX;
    com->stkY = HuPadStkY[com->padNo];
    com->stkY = (((com->stkY >= 0) ? com->stkY : -com->stkY) < 10) ? 0 : com->stkY;
}
