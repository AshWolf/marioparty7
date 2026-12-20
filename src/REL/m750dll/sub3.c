#include "REL/m750dll.h"

/* The card dealer: the model that shuffles and deals at the start and bows at the end. */

M750_PTMF lbl_1_data_1E0 = { 0, -1, fn_1_98DC };
M750_PTMF lbl_1_data_1EC = { 0, -1, fn_1_9B04 };
M750_PTMF lbl_1_data_1F8 = { 0, -1, fn_1_9B78 };
M750_VTBL lbl_1_data_204 = { NULL, NULL, { fn_1_9894 } };

M750_DECK *fn_1_9630(M750_DECK *this, s32 mdlId, s16 *mtnId)
{
    s32 i;

    fn_1_2FC(&this->base, 0x66, 0, 0);
    this->base.vtbl = &lbl_1_data_204;
    memset(&this->mdlId, 0, 0xE);
    this->mdlId = (s16)mdlId;
    for (i = 0; i < 4; i++) {
        this->mtnId[i] = (s16)mtnId[i];
    }
    this->curMot = 4;
    fn_1_9750(this);
    return this;
}

M750_DECK *fn_1_96EC(M750_DECK *this, s16 del)
{
    if (this) {
        this->base.vtbl = &lbl_1_data_204;
        fn_1_3B4(&this->base, 0);
        if (del > 0) {
            fn_1_4E58(this);
        }
    }
    return this;
}

static inline void M750_DeckStateSet(M750_DECK *this, M750_PTMF state)
{
    this->state = state;
}

void fn_1_9750(M750_DECK *this)
{
    Hu3DModelAttrReset(this->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(this->mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(this->mdlId, 2);
    Hu3DModelShadowSet(this->mdlId);
    M750_DeckStateSet(this, lbl_1_data_1E0);
}

/* Plays motion motNo (restarting it if forceF), looping unless noLoopF. */
void fn_1_97E0(M750_DECK *this, u32 motNo, u8 forceF, u8 noLoopF, float shift)
{
    if (this->curMot != motNo || forceF) {
        Hu3DModelAttrSet(this->mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DMotionShiftSet(this->mdlId, motNo, 0.0f, shift, (noLoopF == FALSE) ? HU3D_MOTATTR_LOOP : HU3D_MOTATTR_NONE);
        this->curMot = motNo;
    }
}

/* Per-frame update: runs the current state. */
void fn_1_9894(M750_DECK *this)
{
    if (fn_1_FC4C(&this->state)) {
        ((void (*)(M750_DECK *))this->state.func)((M750_DECK *)((u8 *)this + this->state.thisOfs));
    }
}

static inline void M750_DeckMotSet(M750_DECK *this, u32 motNo, u8 forceF, u8 noLoopF, float shift)
{
    if (this->curMot != motNo || forceF) {
        Hu3DModelAttrSet(this->mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DMotionShiftSet(this->mdlId, motNo, 0.0f, shift, (noLoopF == FALSE) ? HU3D_MOTATTR_LOOP : HU3D_MOTATTR_NONE);
        this->curMot = motNo;
    }
}

/* State: the intro. Shuffles, deals, then hides. */
void fn_1_98DC(M750_DECK *this)
{
    s32 frame;

    switch (MgSeqModeGet()) {
        case 2:
            frame = MgSeqFrameNoGet();
            switch (this->mode) {
                case 0:
                    M750_DeckMotSet(this, this->mtnId[2], TRUE, FALSE, 4.0f);
                    this->mode++;
                    break;
                case 1:
                    if (frame >= 220) {
                        M750_DeckMotSet(this, this->mtnId[3], TRUE, FALSE, 4.0f);
                        HuAudFXPlay(0x679);
                        this->mode++;
                    }
                    break;
                case 2:
                    if (frame >= 280) {
                        M750_DeckMotSet(this, this->mtnId[0], TRUE, FALSE, 4.0f);
                        this->mode++;
                    }
                    break;
                case 3:
                    if (frame == 352) {
                        Hu3DModelAttrSet(this->mdlId, HU3D_ATTR_DISPOFF);
                        this->mode++;
                    }
                    break;
            }
            break;
        case 5:
            this->mode = 0;
            M750_DeckStateSet(this, lbl_1_data_1EC);
            break;
    }
}

/* State: hidden during the game. */
void fn_1_9B04(M750_DECK *this)
{
    if (MgSeqModeGet() == 6) {
        this->mode = 0;
        M750_DeckStateSet(this, lbl_1_data_1F8);
    }
}

/* State: the end. Shows up again, then bows. */
void fn_1_9B78(M750_DECK *this)
{
    s32 frame = MgSeqFrameNoGet();

    switch (MgSeqModeGet()) {
        case 7:
            switch (this->mode) {
                case 0:
                    if (frame >= 57) {
                        Hu3DModelAttrReset(this->mdlId, HU3D_ATTR_DISPOFF);
                        M750_DeckMotSet(this, this->mtnId[0], TRUE, FALSE, 4.0f);
                        Hu3DModelShadowSet(this->mdlId);
                        this->mode++;
                    }
                    break;
            }
            break;
        case 8:
            if (frame == 0) {
                M750_DeckMotSet(this, this->mtnId[1], TRUE, TRUE, 4.0f);
            }
            break;
    }
}

void fn_1_9CC4(void) { }
