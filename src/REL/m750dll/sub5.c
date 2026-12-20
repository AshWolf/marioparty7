#include "REL/m750dll.h"

/* The card table: thirteen cards dealt face down in one of three layouts, then fanned out
 * in front of the player whose turn it is. The cursor lifts a card; the picked card flies
 * up, turns over and scores. Also the hand that points at the card under the cursor. */

/* The three ways to deal: a ring, a spinning ring from higher up, and a pile. */
const M750_LAYOUT lbl_1_rodata_8D0[3] = {
    { 1, { 0, 0, 0 }, -30.0f, -200.0f, -500.0f, 3.0f, 1200.0f, 360.0f, { 1, 1, 0, 0 }, 15.0f, 4.0f },
    { 1, { 0, 0, 0 }, -30.0f, -1000.0f, -700.0f, 10.0f, 2500.0f, 1080.0f, { 1, 1, 1, 1 }, 15.0f, 10.0f },
    { 0, { 0, 0, 0 }, -30.0f, -200.0f, -1100.0f, 3.0f, 3500.0f, 0.0f, { 1, 1, 0, 0 }, 15.0f, 4.0f },
};
/* The table's angle facing each seat, and the middle. */
const float lbl_1_rodata_948[5] = { 59.6f, 20.0f, -20.0f, -59.6f, 0.0f };
/* The points of each card. */
const s32 lbl_1_rodata_95C[13] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13 };

char lbl_1_data_238[] = "750_cards-null1";
char lbl_1_data_248[] = "750_cards-null2";
char lbl_1_data_258[] = "750_cards-null3";
char lbl_1_data_268[] = "750_cards-null4";
char lbl_1_data_278[] = "750_cards-null5";
char lbl_1_data_288[] = "750_cards-null6";
char lbl_1_data_298[] = "750_cards-null7";
char lbl_1_data_2A8[] = "750_cards-null8";
char lbl_1_data_2B8[] = "750_cards-null9";
char lbl_1_data_2C8[] = "750_cards-null10";
char lbl_1_data_2D9[] = "750_cards-null11";
char lbl_1_data_2EA[] = "750_cards-null12";
char lbl_1_data_2FB[] = "750_cards-null13";
char lbl_1_data_30C[] = "750_cards-null14";
char lbl_1_data_31D[] = "750_cards-null15";
char lbl_1_data_32E[] = "750_cards-null16";
char lbl_1_data_33F[] = "750_cards-null17";
char lbl_1_data_350[] = "750_cards-null18";
char lbl_1_data_361[] = "750_cards-null19";
char lbl_1_data_372[] = "750_cards-null20";
char lbl_1_data_383[] = "750_cards-null21";
char lbl_1_data_394[] = "750_cards-null22";
char lbl_1_data_3A5[] = "750_cards-null23";
char lbl_1_data_3B6[] = "750_cards-null24";
char lbl_1_data_3C7[] = "750_cards-null25";
char lbl_1_data_3D8[] = "750_cards-null26";
char lbl_1_data_3E9[] = "750_cards-null27";
char lbl_1_data_3FA[] = "750_cards-null28";
char lbl_1_data_40B[] = "750_cards-null29";
char lbl_1_data_41C[] = "750_cards-null30";
char lbl_1_data_42D[] = "750_cards-null31";
char lbl_1_data_43E[] = "750_cards-null32";
char lbl_1_data_44F[] = "750_cards-null33";
char lbl_1_data_460[] = "750_cards-null34";
char lbl_1_data_471[] = "750_cards-null35";
char lbl_1_data_482[] = "750_cards-null36";
char lbl_1_data_493[] = "750_cards-null37";
char lbl_1_data_4A4[] = "750_cards-null38";
char lbl_1_data_4B5[] = "750_cards-null39";
char lbl_1_data_4C6[] = "750_cards-null40";
char lbl_1_data_4D7[] = "750_cards-null41";
char lbl_1_data_4E8[] = "750_cards-null42";
char lbl_1_data_4F9[] = "750_cards-null43";
char lbl_1_data_50A[] = "750_cards-null44";
char lbl_1_data_51B[] = "750_cards-null45";
char lbl_1_data_52C[] = "750_cards-null46";
char lbl_1_data_53D[] = "750_cards-null47";
char lbl_1_data_54E[] = "750_cards-null48";
char lbl_1_data_55F[] = "750_cards-null49";
char lbl_1_data_570[] = "750_cards-null50";
char lbl_1_data_581[] = "750_cards-null51";
char lbl_1_data_592[] = "750_cards-null52";
/* The four corner objects of each card, for the sparkles. */
char *lbl_1_data_5A4[52] = {
    lbl_1_data_238, lbl_1_data_248, lbl_1_data_258, lbl_1_data_268,
    lbl_1_data_278, lbl_1_data_288, lbl_1_data_298, lbl_1_data_2A8,
    lbl_1_data_2B8, lbl_1_data_2C8, lbl_1_data_2D9, lbl_1_data_2EA,
    lbl_1_data_2FB, lbl_1_data_30C, lbl_1_data_31D, lbl_1_data_32E,
    lbl_1_data_33F, lbl_1_data_350, lbl_1_data_361, lbl_1_data_372,
    lbl_1_data_383, lbl_1_data_394, lbl_1_data_3A5, lbl_1_data_3B6,
    lbl_1_data_3C7, lbl_1_data_3D8, lbl_1_data_3E9, lbl_1_data_3FA,
    lbl_1_data_40B, lbl_1_data_41C, lbl_1_data_42D, lbl_1_data_43E,
    lbl_1_data_44F, lbl_1_data_460, lbl_1_data_471, lbl_1_data_482,
    lbl_1_data_493, lbl_1_data_4A4, lbl_1_data_4B5, lbl_1_data_4C6,
    lbl_1_data_4D7, lbl_1_data_4E8, lbl_1_data_4F9, lbl_1_data_50A,
    lbl_1_data_51B, lbl_1_data_52C, lbl_1_data_53D, lbl_1_data_54E,
    lbl_1_data_55F, lbl_1_data_570, lbl_1_data_581, lbl_1_data_592,
};
M750_PTMF lbl_1_data_674 = { 0, -1, fn_1_C300 };
M750_PTMF lbl_1_data_680 = { 0, -1, fn_1_CC84 };
M750_PTMF lbl_1_data_68C = { 0, -1, fn_1_E2E8 };
M750_PTMF lbl_1_data_698 = { 0, -1, fn_1_D1F4 };
M750_PTMF lbl_1_data_6A4 = { 0, -1, fn_1_DC38 };
M750_PTMF lbl_1_data_6B0 = { 0, -1, fn_1_E6A8 };
M750_PTMF lbl_1_data_6BC = { 0, -1, fn_1_D1F0 };
M750_PTMF lbl_1_data_6C8 = { 0, -1, fn_1_D1F0 };
M750_PTMF lbl_1_data_6D4 = { 0, -1, fn_1_D1F0 };
M750_PTMF lbl_1_data_6E0 = { 0, -1, fn_1_D1F0 };
M750_PTMF lbl_1_data_6EC = { 0, -1, fn_1_D1F0 };
M750_PTMF lbl_1_data_6F8 = { 0, -1, fn_1_D1F0 };
M750_PTMF lbl_1_data_704 = { 0, -1, fn_1_EE18 };
M750_PTMF lbl_1_data_710 = { 0, -1, fn_1_EC58 };
M750_PTMF lbl_1_data_71C = { 0, -1, fn_1_EE18 };
M750_VTBL lbl_1_data_728 = { NULL, NULL, { fn_1_EC10 } };
M750_VTBL lbl_1_data_734 = { NULL, NULL, { fn_1_C180 } };

M750_TABLE *fn_1_A6F0(M750_TABLE *this, s16 *mdlId)
{
    s32 i;

    fn_1_2FC(&this->base, 0x67, 0, 0);
    this->base.vtbl = &lbl_1_data_734;
    memset(&this->mode, 0, 0x6F4);
    for (i = 0; i < 13; i++) {
        this->cards[i].mdlId = (s16)mdlId[i];
    }
    fn_1_A828(this);
    return this;
}

M750_TABLE *fn_1_A794(M750_TABLE *this, s16 del)
{
    s32 i;

    if (this) {
        this->base.vtbl = &lbl_1_data_734;
        for (i = 0; i < 13; i++) {
            Hu3DLLightKill(this->cards[i].mdlId, this->lightId);
        }
        fn_1_3B4(&this->base, 0);
        if (del > 0) {
            fn_1_4E58(this);
        }
    }
    return this;
}

static inline void M750_TableStateSet(M750_TABLE *this, M750_PTMF state)
{
    this->state = state;
}

/* Shuffles the thirteen cards into a pile in the middle of the table, then deals them. */
void fn_1_A828(M750_TABLE *this)
{
    s16 deck[13] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
    Mtx mtx;
    HuVecF base;
    HuVecF pos;
    s16 num;
    s16 r;
    s16 no;
    s16 mdlId;
    s16 lightId;
    s32 i;
    s32 j;
    s32 k;
    s32 slot;
    s32 m;
    float rot;
    HU3D_MODEL *model;

    num = 13;
    rot = lbl_1_rodata_948[4];
    base.x = -180.0f * sin(M_PI * rot / 180.0);
    base.y = 49.0f;
    base.z = -180.0f * cos(M_PI * rot / 180.0);
    PSMTXRotRad(mtx, 'Y', MTXDegToRad(rot));
    for (i = 0; i < 13; i++) {
        r = frand() % num;
        no = deck[r];
        num--;
        for (j = r; j < num; j++) {
            deck[j] = deck[j + 1];
        }
        pos.x = base.x;
        pos.y = base.y;
        pos.z = base.z;
        pos.y += no;
        mdlId = this->cards[i].mdlId;
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(mdlId, 2);
        Hu3DModelPosSetV(mdlId, &pos);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
        Hu3DModelMtxSet(mdlId, &mtx);
        Hu3DModelShadowMapReset(mdlId);
        Hu3DModelShadowReset(mdlId);
        model = &Hu3DData[mdlId];
        if (i == 0) {
            lightId = Hu3DLLightCreate(mdlId, 0.0f, 100.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0xFF, 0xFF, 0xFF);
            Hu3DLLightInfinitytSet(mdlId, lightId);
            Hu3DLLightStaticSet(mdlId, lightId, 1);
            this->lightNo = model->LLightId[lightId];
            this->lightId = lightId;
        }
        else {
            for (k = 0; k < 8; k++) {
                if (model->LLightId[k] == -1) {
                    break;
                }
            }
            if (k < 8) {
                model->LLightId[k] = this->lightNo;
                model->attr |= HU3D_ATTR_LLIGHT;
            }
        }
        this->cards[i].mdlId = mdlId;
        this->cards[i].active = TRUE;
        this->cards[i].no = i;
        this->cards[i].slot = no;
        this->cards[i].pos.x = pos.x;
        this->cards[i].pos.y = pos.y;
        this->cards[i].pos.z = pos.z;
        this->cards[i].rot.x = 0.0f;
        this->cards[i].rot.y = rot;
        this->cards[i].rot.z = 0.0f;
        PSMTXCopy(mtx, this->cards[i].mtx);
    }
    for (slot = 0; slot < 13; slot++) {
        for (m = 0; m < 13; m++) {
            if (this->cards[m].slot == slot) {
                this->card[slot] = &this->cards[m];
                break;
            }
        }
    }
    this->rot = rot;
    base.x = -100.0f * sin(M_PI * rot / 180.0);
    base.y = 49.0f;
    base.z = -100.0f * cos(M_PI * rot / 180.0);
    this->center.x = base.x;
    this->center.y = base.y;
    this->center.z = base.z;
    this->cardNum = 13;
    fn_1_AE04(this);
    M750_TableStateSet(this, lbl_1_data_674);
}

/* Picks one of the three layouts and puts the cards at their starting places in it. */
void fn_1_AE04(M750_TABLE *this)
{
    Mtx mtx;
    Mtx rotZ;
    HuVecF base;
    HuVecF pos;
    s32 layout;
    s32 i;
    M750_CARD *card;
    float rot;
    float step;

    layout = frand() % 3;
    rot = lbl_1_rodata_948[4];
    if (lbl_1_rodata_8D0[layout].ringF) {
        step = 360.0f / this->cardNum;
    }
    else {
        step = 0.0f;
    }
    base.x = -180.0f * sin(M_PI * rot / 180.0);
    base.y = 0.0f;
    base.z = -180.0f * cos(M_PI * rot / 180.0) - lbl_1_rodata_8D0[layout].radius;
    for (i = 0; i < this->cardNum; i++, rot += step) {
        card = this->card[i];
        switch (layout) {
            case 0:
                pos.x = lbl_1_rodata_8D0[layout].dealRadius * sin(M_PI * rot / 180.0);
                pos.y = lbl_1_rodata_8D0[layout].y;
                pos.z = lbl_1_rodata_8D0[layout].z + lbl_1_rodata_8D0[layout].dealRadius * cos(M_PI * rot / 180.0);
                PSVECAdd(&pos, &base, &pos);
                card->wait = 0;
                break;
            case 1:
                pos.x = lbl_1_rodata_8D0[layout].dealRadius * sin(M_PI * rot / 180.0);
                pos.y = lbl_1_rodata_8D0[layout].y;
                pos.z = lbl_1_rodata_8D0[layout].z + lbl_1_rodata_8D0[layout].dealRadius * cos(M_PI * rot / 180.0);
                PSVECAdd(&pos, &base, &pos);
                card->wait = (this->cardNum - i) * 12;
                break;
            case 2:
                pos.x = lbl_1_rodata_8D0[layout].dealRadius * (-1.0f + 2.0f * frandf());
                pos.y = lbl_1_rodata_8D0[layout].y;
                pos.z = lbl_1_rodata_8D0[layout].z + lbl_1_rodata_8D0[layout].dealRadius * (-1.0f + 2.0f * frandf());
                PSVECAdd(&pos, &base, &pos);
                card->basePos.x = pos.x;
                card->basePos.y = pos.y;
                card->basePos.z = pos.z;
                card->wait = (this->cardNum - i) * 6;
                break;
        }
        PSMTXRotRad(mtx, 'Y', MTXDegToRad(rot));
        PSMTXRotRad(rotZ, 'Z', MTXDegToRad(2.0f));
        PSMTXConcat(mtx, rotZ, mtx);
        Hu3DModelPosSetV(card->mdlId, &pos);
        Hu3DModelMtxSet(card->mdlId, &mtx);
        card->pos.x = pos.x;
        card->pos.y = pos.y;
        card->pos.z = pos.z;
        PSMTXCopy(mtx, card->mtx);
        card->rot.y = rot;
    }
    this->layout = layout;
    switch (layout) {
        case 0:
        case 1:
            this->dealStart.x = base.x;
            this->dealStart.y = lbl_1_rodata_8D0[layout].y;
            this->dealStart.z = base.z + lbl_1_rodata_8D0[layout].z;
            break;
    }
    this->dealEnd.x = base.x;
    this->dealEnd.y = 49.0f;
    this->dealEnd.z = base.z;
}

/* Turns the table to playerNo's seat and starts fanning the cards out. */
void fn_1_B384(M750_TABLE *this, s32 playerNo)
{
    float rot = lbl_1_rodata_948[playerNo];
    HuVecF pos;

    this->rot = rot;
    pos.x = -100.0f * sin(M_PI * rot / 180.0);
    pos.y = 49.0f;
    pos.z = -100.0f * cos(M_PI * rot / 180.0);
    this->center.x = pos.x;
    this->center.y = pos.y;
    this->center.z = pos.z;
    this->mode = 1;
    this->step = 0;
    this->time = 0;
    M750_TableStateSet(this, lbl_1_data_680);
}

/* Gathers the cards back into a pile. */
void fn_1_B4CC(M750_TABLE *this)
{
    this->mode = 5;
    this->step = 0;
    this->time = 0;
    M750_TableStateSet(this, lbl_1_data_68C);
}

static inline void M750_HandSet(HuVecF pos)
{
    fn_1_EA1C(lbl_1_bss_0.hand, &pos);
}

/* Starts the player's pick: works out where each card lifts to and where it flies to. */
void fn_1_B528(M750_TABLE *this)
{
    s32 i;
    M750_CARD *card;
    float rotX;
    float rotY;
    HuVecF dir;
    float rotZ;

    for (i = 0; i < this->cardNum; i++) {
        card = this->card[i];
        card->wait = 0;
        card->openF = FALSE;
        card->basePos.x = card->pos.x;
        card->basePos.y = card->pos.y;
        card->basePos.z = card->pos.z;
        dir.x = -50.0f * sin(M_PI * card->rot.y / 180.0);
        dir.y = 0.0f;
        dir.z = -50.0f * cos(M_PI * card->rot.y / 180.0);
        PSVECAdd(&dir, &this->center, &card->frontPos);
        dir.x = -100.0f * sin(M_PI * card->rot.y / 180.0);
        dir.y = 0.0f;
        dir.z = -100.0f * cos(M_PI * card->rot.y / 180.0);
        PSVECAdd(&dir, &this->center, &card->handPos);
    }
    rotX = CRotM[0].x;
    rotY = CRotM[0].y;
    rotZ = CRotM[0].z;
    this->camPos.x = CenterM[0].x - 150.0 * (sin(M_PI * rotY / 180.0) * cos(M_PI * rotX / 180.0));
    this->camPos.y = -10.0 + (CenterM[0].y - 150.0 * -sin(M_PI * rotX / 180.0));
    this->camPos.z = CenterM[0].z - 150.0 * (cos(M_PI * rotY / 180.0) * cos(M_PI * rotX / 180.0));
    this->camRot.x = 90.0f + rotX;
    this->camRot.y = rotY;
    this->camRot.z = 0.0f;
    this->cursor = this->cardNum / 2;
    this->mode = 2;
    this->step = 0;
    this->time = 0;
    M750_HandSet(this->card[this->cursor]->handPos);
    this->moveF = TRUE;
    M750_TableStateSet(this, lbl_1_data_698);
}

/* The player has picked the card under the cursor. */
void fn_1_B970(M750_TABLE *this)
{
    this->mode = 3;
}

/* Turns the picked card over. */
void fn_1_B97C(M750_TABLE *this)
{
    this->mode = 4;
    M750_TableStateSet(this, lbl_1_data_6A4);
}

/* Turns the table from seat from to seat to (4 is the middle). */
void fn_1_B9C8(M750_TABLE *this, s32 from, s32 to)
{
    this->rotFrom = lbl_1_rodata_948[from];
    this->rotTo = lbl_1_rodata_948[to];
    this->mode = 6;
    this->turn = to;
    this->step = 0;
    this->time = 0;
    M750_TableStateSet(this, lbl_1_data_6B0);
}

static inline void M750_VecCopy(HuVecF *dst, HuVecF *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

/* Builds a card's matrix from its rotation: x about the card's own side, then y, then z. */
static inline void M750_CardMtxBuild(M750_CARD *card, HuVecF rot)
{
    Mtx mtx;
    Mtx mtxY;
    Mtx mtxZ;
    HuVecF axis;

    if (0.0f != rot.x) {
        axis.x = cos(M_PI * rot.y / 180.0);
        axis.y = 0.0f;
        axis.z = -sin(M_PI * rot.y / 180.0);
        PSVECNormalize(&axis, &axis);
        PSMTXRotAxisRad(mtx, &axis, MTXDegToRad(rot.x));
    }
    else {
        PSMTXIdentity(mtx);
    }
    if (0.0f != rot.y) {
        PSMTXRotRad(mtxY, 'Y', MTXDegToRad(rot.y));
    }
    else {
        PSMTXIdentity(mtxY);
    }
    if (0.0f != rot.z) {
        PSMTXRotRad(mtxZ, 'Z', MTXDegToRad(rot.z));
    }
    else {
        PSMTXIdentity(mtxZ);
    }
    PSMTXConcat(mtx, mtxY, mtx);
    PSMTXConcat(mtx, mtxZ, mtx);
    PSMTXCopy(mtx, card->mtx);
}

static inline void M750_CardShadowSet(M750_CARD *card)
{
    if (card->wait <= 10) {
        Hu3DModelShadowMapSet(card->mdlId);
        Hu3DModelShadowReset(card->mdlId);
    }
    else {
        Hu3DModelShadowMapReset(card->mdlId);
        Hu3DModelShadowSet(card->mdlId);
    }
}

/* Lifts the card in slot towards the hand, by its wait (0 to 10). */
void fn_1_BA5C(M750_TABLE *this, s32 slot)
{
    M750_CARD *card = this->card[slot];
    s32 wait = card->wait;
    HuVecF pos;
    HuVecF rot;

    if (wait > 10) {
        wait = 10;
        card->wait = wait;
    }
    pos = fn_1_2C24(card->basePos, card->handPos, wait, 10);
    M750_VecCopy(&card->pos, &pos);
    M750_VecCopy(&rot, &card->rot);
    M750_CardShadowSet(card);
    M750_CardMtxBuild(card, rot);
}

/* fn_1_BA5C as inlined into fn_1_D1F4. */
static inline void M750_CardLift(M750_TABLE *this, s32 slot)
{
    M750_CARD *card = this->card[slot];
    s32 wait = card->wait;
    HuVecF pos;
    HuVecF rot;

    if (wait > 10) {
        wait = 10;
        card->wait = wait;
    }
    pos = fn_1_2C24(card->basePos, card->handPos, wait, 10);
    M750_VecCopy(&card->pos, &pos);
    M750_VecCopy(&rot, &card->rot);
    M750_CardShadowSet(card);
    M750_CardMtxBuild(card, rot);
}

/* Brings the picked card in slot up to the front of the table (wait 0 to 10), then up to the
 * camera (10 to 20). */
void fn_1_BCDC(M750_TABLE *this, s32 slot)
{
    M750_CARD *card = this->card[slot];
    s32 wait = card->wait;
    HuVecF pos;
    HuVecF rot;

    if (wait > 20) {
        wait = 20;
        card->wait = wait;
    }
    if (wait <= 10) {
        pos = fn_1_2C24(card->basePos, card->frontPos, wait, 10);
        card->pos.x = pos.x;
        card->pos.y = pos.y;
        card->pos.z = pos.z;
        rot.x = card->rot.x;
        rot.y = card->rot.y;
        rot.z = card->rot.z;
    }
    else {
        s32 time = wait - 10;
        s32 maxTime;

        time += 1;
        maxTime = 10;
        pos = fn_1_2C24(card->frontPos, this->camPos, time, maxTime);
        card->pos.x = pos.x;
        card->pos.y = pos.y;
        card->pos.z = pos.z;
        rot = fn_1_29C0(card->rot, this->camRot, time, maxTime);
    }
    M750_CardShadowSet(card);
    M750_CardMtxBuild(card, rot);
}

/* Takes the card in slot off the table. */
void fn_1_C044(M750_TABLE *this, s32 slot)
{
    M750_CARD *card = this->card[slot];
    s32 i;

    card->active = FALSE;
    Hu3DModelAttrSet(card->mdlId, HU3D_ATTR_DISPOFF);
    for (i = slot; i < this->cardNum - 1; i++) {
        this->card[i] = this->card[i + 1];
        this->card[i]->slot = i;
    }
    this->cardNum--;
}

/* fn_1_C044 as inlined into fn_1_DC38. */
static inline void M750_CardRemove(M750_TABLE *this, s32 slot)
{
    M750_CARD *card = this->card[slot];
    s32 i;

    card->active = FALSE;
    Hu3DModelAttrSet(card->mdlId, HU3D_ATTR_DISPOFF);
    for (i = slot; i < this->cardNum - 1; i++) {
        this->card[i] = this->card[i + 1];
        this->card[i]->slot = i;
    }
    this->cardNum--;
}

/* Moves the cursor by ofs, once no card is moving. */
void fn_1_C100(M750_TABLE *this, s32 ofs)
{
    s32 num = this->cardNum;
    s32 i;

    for (i = 0; i < num; i++) {
        if (this->card[i]->wait == 10) {
            break;
        }
    }
    if (i != num) {
        this->cursor += ofs;
        this->cursor %= this->cardNum;
        this->moveF = TRUE;
    }
}

/* Per-frame update: runs the current state, keeps the light facing the table and moves the
 * card models. */
void fn_1_C180(M750_TABLE *this)
{
    s32 i;
    M750_CARD *card;
    s16 mdlId;

    if (fn_1_FC4C(&this->state)) {
        ((void (*)(M750_TABLE *))this->state.func)((M750_TABLE *)((u8 *)this + this->state.thisOfs));
    }
    if (this->lightF) {
        float rot = this->rot;
        HuVecF pos = { 0.0f, 100.0f, 0.0f };
        HuVecF dir = { 0.0f, 0.0f, 0.0f };

        dir.x = -sin(M_PI * rot / 180.0);
        dir.z = -cos(M_PI * rot / 180.0);
        Hu3DLLightPosSetV(this->cards[0].mdlId, this->lightId, &pos, &dir);
    }
    for (i = 0; i < this->cardNum; i++) {
        card = this->card[i];
        if (card->active) {
            mdlId = card->mdlId;
            Hu3DModelPosSetV(mdlId, &card->pos);
            Hu3DModelMtxSet(mdlId, &card->mtx);
        }
    }
}

static inline void M750_SparkSet(M750_SPARK *spark, HuVecF pos, HuVecF vel, float scale)
{
    fn_1_F1A8(spark, &pos, &vel, scale);
}

/* State: the deal. The cards fly in along their layout with sparkles, then (for the rings)
 * close up into a stack. */
void fn_1_C300(M750_TABLE *this)
{
    s32 frame = MgSeqFrameNoGet();
    s32 layout;
    s32 i;
    s32 j;
    s32 k;
    M750_CARD *card;
    M750_CARD *card2;
    float angle;
    float step;
    float rot;
    float radius;
    float scale;
    float sparkScale;
    float rotEnd;
    float stackRot;
    Mtx mtx;
    Mtx mtxZ;
    HuVecF pos;
    HuVecF center;
    HuVecF objPos;
    HuVecF vel;
    HuVecF stackPos;
    Mtx stackMtx;

    switch (MgSeqModeGet()) {
        case 2:
            switch (this->step) {
                case 0:
                    layout = this->layout;
                    angle = 0.0f;
                    if (lbl_1_rodata_8D0[layout].ringF) {
                        step = 360.0f / this->cardNum;
                    }
                    else {
                        step = 0.0f;
                    }
                    for (i = 0; i < this->cardNum; i++, angle += step) {
                        card = this->card[i];
                        if (card->wait >= 240) {
                            continue;
                        }
                        card->wait++;
                        switch (layout) {
                            case 0:
                            case 1:
                                center = fn_1_2C24(this->dealStart, this->dealEnd, card->wait, 240);
                                radius = fn_1_2668(lbl_1_rodata_8D0[layout].dealRadius, lbl_1_rodata_8D0[layout].radius, card->wait, 240);
                                rot = angle + fn_1_2588(0.0f, lbl_1_rodata_8D0[layout].turn, card->wait, 240);
                                fn_1_32C4(&rot);
                                pos.x = radius * sin(M_PI * rot / 180.0);
                                pos.y = 0.0f;
                                pos.z = radius * cos(M_PI * rot / 180.0);
                                PSVECAdd(&pos, &center, &pos);
                                PSMTXRotRad(mtx, 'Y', MTXDegToRad(rot));
                                PSMTXRotRad(mtxZ, 'Z', MTXDegToRad(2.0f));
                                PSMTXConcat(mtx, mtxZ, mtx);
                                break;
                            case 2:
                                pos = fn_1_2C24(card->basePos, this->dealEnd, card->wait, 240);
                                pos.z += fn_1_2668(lbl_1_rodata_8D0[layout].dealRadius, lbl_1_rodata_8D0[layout].radius, card->wait, 240);
                                rot = 0.0f;
                                pos.y += i;
                                PSMTXRotRad(mtx, 'Y', MTXDegToRad(rot));
                                break;
                        }
                        card->pos.x = pos.x;
                        card->pos.y = pos.y;
                        card->pos.z = pos.z;
                        PSMTXCopy(mtx, card->mtx);
                        card->rot.y = rot;
                        scale = fn_1_2668(lbl_1_rodata_8D0[layout].scale, 1.0f, card->wait, 240);
                        Hu3DModelScaleSet(card->mdlId, scale, scale, scale);
                        if ((card->wait + i) % 4 == 0) {
                            vel.x = 0.0f;
                            vel.y = 0.0f;
                            vel.z = 0.0f;
                            sparkScale = fn_1_25EC(lbl_1_rodata_8D0[layout].sparkStart, lbl_1_rodata_8D0[layout].sparkEnd, card->wait, 240);
                            for (j = 0; j < 4; j++) {
                                if (lbl_1_rodata_8D0[layout].sparkF[j]) {
                                    Hu3DModelObjPosGet(card->mdlId, lbl_1_data_5A4[card->no * 4 + j], &objPos);
                                    vel.x = (-0.2f + 0.4f * frandf()) + sin(M_PI * rot / 180.0);
                                    vel.z = (-0.2f + 0.4f * frandf()) + cos(M_PI * rot / 180.0);
                                    M750_SparkSet(lbl_1_bss_0.spark, objPos, vel, sparkScale);
                                }
                            }
                        }
                    }
                    if (frame >= 240) {
                        this->time = 0;
                        switch (layout) {
                            case 0:
                            case 1:
                                this->step++;
                                break;
                            case 2:
                                this->step += 2;
                                break;
                        }
                    }
                    break;
                case 1:
                    step = 360.0f / this->cardNum;
                    rotEnd = step * (this->cardNum - 1);
                    stackRot = fn_1_2588(rotEnd, 0.0f, ++this->time, 30);
                    layout = this->layout;
                    stackPos.x = lbl_1_rodata_8D0[layout].radius * sin(M_PI * stackRot / 180.0);
                    stackPos.y = 49.0f;
                    stackPos.z = lbl_1_rodata_8D0[layout].radius * cos(M_PI * stackRot / 180.0);
                    stackPos.z += -180.0f - lbl_1_rodata_8D0[layout].radius;
                    PSMTXRotRad(stackMtx, 'Y', MTXDegToRad(stackRot));
                    for (k = 0; k < this->cardNum; k++) {
                        card2 = this->card[k];
                        if (stackRot <= card2->rot.y) {
                            card2->pos.x = stackPos.x;
                            card2->pos.y = stackPos.y;
                            card2->pos.z = stackPos.z;
                            PSMTXCopy(stackMtx, card2->mtx);
                            stackPos.y += 1.0f;
                        }
                    }
                    if (this->time >= 30) {
                        this->time = 0;
                        this->step++;
                    }
                    break;
            }
            break;
        case 5:
            this->lightF = TRUE;
            M750_TableStateSet(this, lbl_1_data_6BC);
            break;
    }
}

/* State: fans the cards out in front of the player. */
void fn_1_CC84(M750_TABLE *this)
{
    s32 i;
    s32 j;
    M750_CARD *card;
    M750_CARD *card2;
    float rot;
    float rot2;
    float step;
    float cardRot;
    Mtx mtx;
    Mtx mtx2;
    Mtx cardMtx;
    Mtx mtxZ;
    HuVecF pos;
    HuVecF pos2;
    HuVecF cardPos;

    switch (this->step) {
        case 0:
            HuAudFXPlay(0x67E);
            this->step++;
            break;
        case 1:
            rot = this->rot + fn_1_2668(0.0f, -55.0f, ++this->time, 30);
            pos.x = -80.0f * sin(M_PI * rot / 180.0);
            pos.y = 0.0f;
            pos.z = -80.0f * cos(M_PI * rot / 180.0);
            PSVECAdd(&pos, &this->center, &pos);
            PSMTXRotRad(mtx, 'Y', MTXDegToRad(rot));
            for (i = 0; i < this->cardNum; i++) {
                card = this->card[i];
                if (card->active) {
                    card->pos.x = pos.x;
                    card->pos.y = pos.y;
                    card->pos.z = pos.z;
                    card->rot.y = rot;
                    PSMTXCopy(mtx, card->mtx);
                    pos.y += 1.0f;
                }
            }
            if (this->time >= 30) {
                HuAudFXPlay(0x67A);
                this->time = 0;
                this->step++;
            }
            break;
        case 2:
            rot2 = this->rot + fn_1_2588(-55.0f, 55.0f, ++this->time, 30);
            step = 110.0f / this->cardNum;
            cardRot = (-55.0f + this->rot) + 0.5f * step;
            pos2.x = -80.0f * sin(M_PI * rot2 / 180.0);
            pos2.y = 0.0f;
            pos2.z = -80.0f * cos(M_PI * rot2 / 180.0);
            PSVECAdd(&pos2, &this->center, &pos2);
            PSMTXRotRad(mtx2, 'Y', MTXDegToRad(rot2));
            for (j = 0; j < this->cardNum; j++, cardRot += step) {
                card2 = this->card[j];
                if (card2->openF) {
                    continue;
                }
                if (rot2 >= cardRot) {
                    cardPos.x = -80.0f * sin(M_PI * cardRot / 180.0);
                    cardPos.y = 0.0f;
                    cardPos.z = -80.0f * cos(M_PI * cardRot / 180.0);
                    PSVECAdd(&cardPos, &this->center, &cardPos);
                    PSMTXRotRad(cardMtx, 'Y', MTXDegToRad(cardRot));
                    PSMTXRotRad(mtxZ, 'Z', MTXDegToRad(2.0f));
                    PSMTXConcat(cardMtx, mtxZ, cardMtx);
                    card2->openF = TRUE;
                    card2->pos.x = cardPos.x;
                    card2->pos.y = cardPos.y;
                    card2->pos.z = cardPos.z;
                    card2->rot.y = cardRot;
                    card2->rot.z = 2.0f;
                    PSMTXCopy(cardMtx, card2->mtx);
                }
                else {
                    card2->pos.x = pos2.x;
                    card2->pos.y = pos2.y;
                    card2->pos.z = pos2.z;
                    PSMTXCopy(mtx2, card2->mtx);
                    pos2.y += 1.0f;
                }
            }
            if (this->time >= 30) {
                this->time = 0;
                this->mode = 0;
                M750_TableStateSet(this, lbl_1_data_6C8);
            }
            break;
    }
}

/* State: idle. */
void fn_1_D1F0(M750_TABLE *this) { }

static inline void M750_SePlay(s32 seNo, HuVecF pos, float volMin, float volMax, float panMin, float panMax, s32 cameraBit)
{
    fn_1_3FA8(seNo, &pos, volMin, volMax, panMin, panMax, cameraBit);
}

static inline void M750_HandMove(M750_HAND *hand, HuVecF pos)
{
    fn_1_EBA4(hand, &pos);
}

/* State: the player's pick. Lowers every other card, lifts the one under the cursor and,
 * once a card is picked, brings it up to the camera. */
void fn_1_D1F4(M750_TABLE *this)
{
    s32 i;
    u8 endF = TRUE;
    u8 cursorF = TRUE;
    M750_CARD *card;

    for (i = 0; i < this->cardNum; i++) {
        card = this->card[i];
        if (card->slot != this->cursor && card->wait != 0) {
            if (this->moveF && card->wait == 10) {
                M750_SePlay(0x67C, card->pos, 104.0f, 127.0f, 48.0f, 80.0f, 1);
            }
            this->moveF = FALSE;
            if (--card->wait < 0) {
                card->wait = 0;
                Hu3DModelShadowMapSet(card->mdlId);
                Hu3DModelShadowReset(card->mdlId);
            }
            else {
                M750_CardLift(this, i);
                endF = FALSE;
                cursorF = FALSE;
            }
            break;
        }
    }
    if (cursorF) {
        card = this->card[this->cursor];
        if (this->mode != 3) {
            if (this->moveF && card->wait == 0) {
                M750_SePlay(0x67C, card->pos, 104.0f, 127.0f, 48.0f, 80.0f, 1);
                this->moveF = FALSE;
            }
            if (++card->wait > 10) {
                card->wait = 10;
            }
            else {
                M750_CardLift(this, this->cursor);
            }
            endF = FALSE;
        }
        else if (!this->lowerF) {
            if (--card->wait <= 0) {
                this->lowerF = TRUE;
                card->wait = 0;
            }
            M750_CardLift(this, this->cursor);
            endF = FALSE;
        }
        else if (++card->wait > 20) {
            card->wait = 20;
        }
        else {
            fn_1_BCDC(this, this->cursor);
            endF = FALSE;
        }
        M750_HandMove(lbl_1_bss_0.hand, card->handPos);
    }
    if (this->mode == 3 && endF) {
        this->time = 0;
        this->step = 0;
        this->lowerF = FALSE;
        this->mode = 0;
        M750_TableStateSet(this, lbl_1_data_6D4);
    }
}

/* State: turns the picked card over with sparkles, then sends it to the player's score box
 * and takes it off the table. */
void fn_1_DC38(M750_TABLE *this)
{
    M750_CARD *card = this->card[this->cursor];
    s32 i;
    s32 j;
    float rot;
    float tpLvl;
    float scale;
    Mtx mtx;
    HuVecF axis;
    HuVecF objPos;
    HuVecF vel;
    HuVecF pos2D;
    HuVecF pos3D;

    switch (this->step) {
        case 0:
            rot = 6.0000005f;
            axis.x = 0.0f;
            axis.y = 0.0f;
            axis.z = -1.0f;
            PSVECNormalize(&axis, &axis);
            PSMTXRotAxisRad(mtx, &axis, MTXDegToRad(rot));
            PSMTXConcat(card->mtx, mtx, mtx);
            PSMTXCopy(mtx, card->mtx);
            if (this->time % 6 == 0) {
                vel.x = 0.0f;
                vel.y = 0.0f;
                vel.z = 0.0f;
                for (i = 0; i < 4; i++) {
                    Hu3DModelObjPosGet(card->mdlId, lbl_1_data_5A4[card->no * 4 + i], &objPos);
                    vel.x = -0.2f + 0.4f * frandf();
                    vel.z = -0.2f + 0.4f * frandf();
                    M750_SparkSet(lbl_1_bss_0.spark, objPos, vel, 4.0f);
                }
            }
            if (++this->time >= 90) {
                this->time = 0;
                this->step++;
            }
            break;
        case 1:
            if (++this->time >= 60) {
                float ofs[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
                s32 turn = this->turn;
                M750_RESULT *result = lbl_1_bss_0.result;
                HuVecF boxPos;

                boxPos = result->player[turn].pos;
                pos2D.x = boxPos.x;
                pos2D.y = boxPos.y;
                pos2D.z = boxPos.z;
                pos2D.x += ofs[this->turn];
                pos2D.z = -card->pos.z;
                Hu3D2Dto3D(&pos2D, 1, &pos3D);
                card->basePos.x = card->pos.x;
                card->basePos.y = card->pos.y;
                card->basePos.z = card->pos.z;
                card->frontPos.x = pos3D.x;
                card->frontPos.y = pos3D.y;
                card->frontPos.z = pos3D.z;
                this->time = 0;
                this->step++;
            }
            break;
        case 2:
            {
                float endScale[4] = { 0.2f, 0.3f, 0.3f, 0.2f };
                HuVecF pos;

                this->time++;
                pos = fn_1_2C24(card->basePos, card->frontPos, this->time, 30);
                card->pos.x = pos.x;
                card->pos.y = pos.y;
                card->pos.z = pos.z;
                tpLvl = fn_1_2668(1.0f, 0.0f, this->time, 30);
                Hu3DModelTPLvlSet(card->mdlId, tpLvl);
                scale = fn_1_2668(1.0f, endScale[this->turn], this->time, 30);
                Hu3DModelScaleSet(card->mdlId, scale, scale, scale);
                if (this->time % 4 == 0) {
                    HuVecF vel2 = { 0.0f, 0.0f, 0.0f };
                    HuVecF objPos2;

                    for (j = 0; j < 4; j++) {
                        Hu3DModelObjPosGet(card->mdlId, lbl_1_data_5A4[card->no * 4 + j], &objPos2);
                        vel2.x = -0.1f + 0.2f * frandf();
                        vel2.z = -0.1f + 0.2f * frandf();
                        M750_SparkSet(lbl_1_bss_0.spark, objPos2, vel2, 2.0f);
                    }
                }
                if (this->time >= 30) {
                    this->score = lbl_1_rodata_95C[card->no];
                    M750_CardRemove(this, this->cursor);
                    this->mode = 0;
                    this->time = 0;
                    this->step = 0;
                    M750_TableStateSet(this, lbl_1_data_6E0);
                }
            }
            break;
    }
}

/* State: gathers the fanned cards back into a stack. */
void fn_1_E2E8(M750_TABLE *this)
{
    s32 i;
    s32 j;
    M750_CARD *card;
    M750_CARD *card2;
    float rot;
    float rot2;
    Mtx mtx;
    Mtx mtx2;
    HuVecF pos;
    HuVecF pos2;

    switch (this->step) {
        case 0:
            HuAudFXPlay(0x67B);
            this->step++;
            break;
        case 1:
            rot = this->rot + fn_1_2588(55.0f, -55.0f, ++this->time, 30);
            pos.x = -80.0f * sin(M_PI * rot / 180.0);
            pos.y = 0.0f;
            pos.z = -80.0f * cos(M_PI * rot / 180.0);
            PSVECAdd(&pos, &this->center, &pos);
            PSMTXRotRad(mtx, 'Y', MTXDegToRad(rot));
            for (i = 0; i < this->cardNum; i++) {
                card = this->card[i];
                if (rot <= card->rot.y) {
                    card->pos.x = pos.x;
                    card->pos.y = pos.y;
                    card->pos.z = pos.z;
                    PSMTXCopy(mtx, card->mtx);
                    pos.y += 1.0f;
                }
            }
            if (this->time >= 30) {
                this->time = 0;
                this->step++;
            }
            break;
        case 2:
            rot2 = this->rot + fn_1_2668(-55.0f, 0.0f, ++this->time, 30);
            pos2.x = -80.0f * sin(M_PI * rot2 / 180.0);
            pos2.y = 0.0f;
            pos2.z = -80.0f * cos(M_PI * rot2 / 180.0);
            PSVECAdd(&pos2, &this->center, &pos2);
            PSMTXRotRad(mtx2, 'Y', MTXDegToRad(rot2));
            for (j = 0; j < this->cardNum; j++) {
                card2 = this->card[j];
                if (card2->active) {
                    card2->pos.x = pos2.x;
                    card2->pos.y = pos2.y;
                    card2->pos.z = pos2.z;
                    card2->rot.y = rot2;
                    PSMTXCopy(mtx2, card2->mtx);
                    pos2.y += 1.0f;
                }
            }
            if (this->time >= 30) {
                this->time = 0;
                this->step = 0;
                this->mode = 0;
                M750_TableStateSet(this, lbl_1_data_6EC);
            }
            break;
    }
}

/* State: turns the stack round to the next seat. */
void fn_1_E6A8(M750_TABLE *this)
{
    s32 i;
    M750_CARD *card;
    float rot = fn_1_2668(this->rotFrom, this->rotTo, ++this->time, 30);
    Mtx mtx;
    HuVecF pos;

    pos.x = -180.0f * sin(M_PI * rot / 180.0);
    pos.y = 49.0f;
    pos.z = -180.0f * cos(M_PI * rot / 180.0);
    PSMTXRotRad(mtx, 'Y', MTXDegToRad(rot));
    for (i = 0; i < this->cardNum; i++) {
        card = this->card[i];
        if (card->active) {
            card->pos.x = pos.x;
            card->pos.y = pos.y;
            card->pos.z = pos.z;
            card->rot.y = rot;
            PSMTXCopy(mtx, card->mtx);
            pos.y += 1.0f;
        }
    }
    this->rot = rot;
    if (this->time >= 30) {
        this->center.x = pos.x;
        this->center.y = pos.y;
        this->center.z = pos.z;
        this->time = 0;
        this->step = 0;
        this->mode = 0;
        M750_TableStateSet(this, lbl_1_data_6F8);
    }
}

M750_HAND *fn_1_E89C(M750_HAND *this, s32 mdlId)
{
    fn_1_2FC(&this->base, 0x68, 0, 0);
    this->base.vtbl = &lbl_1_data_728;
    memset(&this->mdlId, 0, 0x30);
    this->mdlId = (s16)mdlId;
    fn_1_E974(this);
    return this;
}

M750_HAND *fn_1_E910(M750_HAND *this, s16 del)
{
    if (this) {
        this->base.vtbl = &lbl_1_data_728;
        fn_1_3B4(&this->base, 0);
        if (del > 0) {
            fn_1_4E58(this);
        }
    }
    return this;
}

static inline void M750_HandStateSet(M750_HAND *this, M750_PTMF state)
{
    this->state = state;
}

void fn_1_E974(M750_HAND *this)
{
    s16 mdlId = this->mdlId;

    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelTPLvlSet(mdlId, 0.0f);
    Hu3DModelLayerSet(mdlId, 2);
    M750_HandStateSet(this, lbl_1_data_704);
}

static inline void M750_VecCopyP(HuVecF *dst, HuVecF *src)
{
    HuVecF *p = src;

    dst->x = p->x;
    dst->y = p->y;
    dst->z = p->z;
}

static inline void M750_VecCopyPP(HuVecF *dst, HuVecF *src)
{
    HuVecF *p;
    HuVecF *b;
    HuVecF *a = src;

    b = a;
    p = b;
    dst->x = p->x;
    dst->y = p->y;
    dst->z = p->z;
}

/* Shows the hand at pos. */
void fn_1_EA1C(M750_HAND *this, HuVecF *pos)
{
    pos->y = 85.0f;
    this->pos.x = pos->x;
    this->pos.y = pos->y;
    this->pos.z = pos->z;
    M750_VecCopyPP(&this->target, &this->pos);
    M750_VecCopyPP(&this->start, &this->target);
    this->time = 10;
    this->time2 = 0;
    Hu3DMotionTimeSet(this->mdlId, 0.0f);
    Hu3DModelAttrSet(this->mdlId, HU3D_MOTATTR_LOOP);
    M750_HandStateSet(this, lbl_1_data_710);
}

/* Hides the hand. */
void fn_1_EB2C(M750_HAND *this)
{
    Hu3DModelAttrReset(this->mdlId, HU3D_MOTATTR_LOOP);
    this->time2 = 0;
    M750_HandStateSet(this, lbl_1_data_71C);
}

/* Moves the hand to pos, if it isn't there already. */
void fn_1_EBA4(M750_HAND *this, HuVecF *pos)
{
    if (pos->x != this->target.x || pos->z != this->target.z) {
        pos->y = 85.0f;
        this->target.x = pos->x;
        this->target.y = pos->y;
        this->target.z = pos->z;
        this->start.x = this->pos.x;
        this->start.y = this->pos.y;
        this->start.z = this->pos.z;
        this->time = 0;
    }
}

/* Per-frame update: runs the current state. */
void fn_1_EC10(M750_HAND *this)
{
    if (fn_1_FC4C(&this->state)) {
        ((void (*)(M750_HAND *))this->state.func)((M750_HAND *)((u8 *)this + this->state.thisOfs));
    }
}

static inline void M750_VecSet(HuVecF *dst, HuVecF src)
{
    dst->x = src.x;
    dst->y = src.y;
    dst->z = src.z;
}

/* State: shown. Slides to the target and grows in. */
void fn_1_EC58(M750_HAND *this)
{
    s16 mdlId = this->mdlId;
    s32 time;
    s32 time2;
    float scaleX;
    float scaleY;
    float tpLvl;

    if (this->time < 10) {
        time = ++this->time;
        M750_VecSet(&this->pos, fn_1_2C24(this->start, this->target, time, 10));
    }
    if (this->time2 < 15) {
        time2 = ++this->time2;
        scaleX = fn_1_2588(0.01f, 0.5f, time2, 15);
        scaleY = fn_1_2588(1.0f, 0.5f, time2, 15);
        tpLvl = fn_1_2588(0.0f, 1.0f, time2, 15);
        Hu3DModelScaleSet(mdlId, scaleX, scaleY, 1.0f);
        Hu3DModelTPLvlSet(mdlId, tpLvl);
    }
    Hu3DModelPosSetV(mdlId, &this->pos);
}

/* State: hidden. Shrinks out. */
void fn_1_EE18(M750_HAND *this)
{
    s32 time;
    float scaleX;
    float scaleY;
    float tpLvl;
    s16 mdlId;

    if (this->time2 < 15) {
        time = ++this->time2;
        scaleX = fn_1_2588(0.5f, 0.01f, time, 15);
        scaleY = fn_1_2588(0.5f, 1.0f, time, 15);
        tpLvl = fn_1_2588(1.0f, 0.0f, time, 15);
        mdlId = this->mdlId;
        Hu3DModelScaleSet(mdlId, scaleX, scaleY, 1.0f);
        Hu3DModelTPLvlSet(mdlId, tpLvl);
    }
}
